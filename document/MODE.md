# Mode inference in SCBM-Prolog

The [mode module](../library/mode.pl) estimates which arguments a predicate uses as inputs (`+`) and outputs (`-`). It runs independently of the [compiler](COMPILER.md). A candidate describes a possible calling pattern. It does not guarantee that a call will succeed or terminate.

## Running the example

Start `./scbm` from the repository root. The [sample file](../tests/scbm_mode_sample.pl) defines six predicates, including a difference-list quicksort.

```text
SCBM-Prolog Ver 1.88 [30M cells]

?- use_module(mode).
yes

?- infer('./tests/scbm_mode_sample.pl').
inference1
inference2
yes

?- listing(mode).
mode(dummy,0,[]).
mode(partition,4,['+','+','-','-']).
mode(partition,4,['-','+','+','+']).
mode(foo,2,['-','+']).
mode(fact,2,['+','-']).
mode(bar,1,['+']).
mode(qsort,3,['+','-','+']).
yes
?-
```

The module exports two predicates.

- `infer(File)` clears earlier results, loads the file with `reconsult/1`, and runs two passes. Loading the file can replace predicate definitions in your session.
- `mode(Name, Arity, Modes)` returns one candidate per solution. Positions in `Modes` follow the argument order in the head. The module uses `mode(dummy,0,[])` to initialize the table. Ignore this entry when collecting results.

To retrieve both candidates for `partition/4`, run the following query after `infer/1`.

```prolog
?- findall(M,mode(partition,4,M),Ms).
Ms = [['+','+','-','-'],['-','+','+','+']] .
yes
```

The first candidate takes a list and a pivot as inputs and produces two lists. The second treats the pivot and both partitioned lists as inputs and the original list as output.

## How the sample is analyzed

### Two passes

In the sample, `qsort/3` appears before `partition/4`. On the first pass, the analyzer defers `qsort/3` because it has no mode for `partition/4` yet. On the second pass, it can use the first pass's results. Analysis stops after two passes, so longer dependency chains may remain unresolved.

### Structural correspondence in `partition/4`

```prolog
partition([X|L], Y, [X|L1], L2) :-
    X < Y,
    !,
    partition(L, Y, L1, L2).
```

The first and third arguments share the element `X`. The analyzer assigns them opposite roles in its two candidates. The next clause gives a similar relationship between the first and fourth arguments. The comparison marks `X` and `Y` as inputs. Structural relationships take precedence over variable marks, so the analyzer retains both candidates. A caller must still ensure that the comparison can evaluate both operands when it runs.

### Recursive calls in `qsort/3`

```prolog
qsort([X|L], R, R0) :-
    partition(L, X, L1, L2),
    qsort(L2, R1, R0),
    qsort(L1, R, [X|R1]).
```

1. The new variables `L1` and `L2` match the outputs of the first candidate for `partition/4`. This identifies `L` and `X` as inputs.
2. The first recursive call introduces `R1` in position 2, marking that position as an output.
3. The last call uses the earlier output `R1` inside `[X|R1]`. The analyzer marks position 3 as an input.

Together these rules yield `mode(qsort,3,['+','-','+'])`.

### Arithmetic, output and facts

| Sample predicate | Evidence | Inferred modes |
| --- | --- | --- |
| `foo/2` | In `X is Y`, the left side receives the result and the right side supplies the value. | `[-,+]` |
| `fact/2` | In `M is N * M1`, the expression uses `N` and `M1` to produce `M`. | `[+,-]` |
| `bar/1` | The module declares `write/1` to be an input operation for inference. SCBM can also print an unbound variable. | `[+]` |
| `boo/2` | The fact `boo(1,2).` gives no evidence for either argument's direction. | No entry |

An unknown position is represented internally by `?`. The module stores a pair of candidates only when every position in both candidates is resolved. Identical candidates produce a single entry.

## Internal representation

The analyzer converts source variables to identifiers with `n_variable_convert/2`. For example, the clause `foo(X,Y) :- true, X is Y.` produces the following state.

```prolog
[s(varY,'+'),s(varX,'-'),c(2,varY),c(1,varX)]
```

| State term | Meaning |
| --- | --- |
| `c(N,Term)` | Head argument at position `N` (counting from 1) |
| `e(N,M)` | Structural evidence for opposite roles at positions `N` and `M` |
| `s(Var,Mode)` | Input or output mark for a variable |
| `a(N,Mode)` | Direct input or output mark for an argument position |

When choosing a mode for a position, the analyzer checks direct argument marks first, then structural relationships, then variable marks and list elements.

## Regression test

After building SCBM, run `sh verify/mode.sh` from the repository root. The [test](../verify/mode.sh) compares the complete table with the expected entries twice in one session to check that repeated inference clears old results.
