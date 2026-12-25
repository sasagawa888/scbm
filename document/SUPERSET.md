# SCBM-Prolog extensions

SCBM-Prolog extends the ARITY/PROLOG dialect with selected features from
ISO Prolog and other Prolog systems. See [ISO differences](ISO-Differences.md)
for the scope of compatibility.

## Built-in predicates and directives

The following extensions are available without loading a library.

| Category | Predicates and directives |
| --- | --- |
| Terms | `compound/1`, `ground/1`, `copy_term/2`, `subsumes_term/2` |
| Integers | `succ/2` |
| Atoms and characters | `atom_concat/3`, `atom_length/2`, `atom_codes/2`, `atom_chars/2`, `char_code/2` |
| Number conversion | `number_codes/2`, `number_chars/2` |
| Solution collection | `bagof/3`, `setof/3`, `findall/3` |
| Exceptions | `catch/3`, `throw/1` |
| Term output | `write_canonical/1`, `write_canonical/2` |
| Input | `get_code/1,2`, `get_char/1,2`, `get_byte/1,2` |
| Output | `put_code/1,2`, `put_char/1,2`, `put_byte/1,2`, `flush_output/0,1` |
| Lookahead | `peek_code/1,2`, `peek_char/1,2`, `peek_byte/1,2` |
| Streams | `current_input/1`, `current_output/1`, `set_input/1`, `set_output/1`, `at_end_of_stream/1`, `stream_property/2` |
| Modules and startup | `use_module/1`, `module/2`, `initialization/1` |
| Predicate properties and updates | `predicate_property/2`, `dynamic/1`, `retractall/1` |
| Distributed execution | `version/1` checks the version of a child machine |

`atom_concat/3` concatenates its first two arguments and unifies the result
with the third. Decomposition such as `atom_concat(X,b,ab)` is unsupported.

A declaration such as `dynamic(foo/1)` applies to the entire predicate.
Only simple predicates can be declared dynamic. Individual clauses cannot
be designated as dynamic separately.

## Library predicates

Each library works independently. Load both in the calling program when
using `forall/2` from `extlib` with `member/2` from `stdlib`.
See [Modules](MODULE.md#standard-and-extension-libraries) for migration instructions.

```prolog
:- use_module(extlib).
:- use_module(stdlib).
```

### Extension library

[extlib.pl](../library/extlib.pl) exports the following predicates.

- `once/1`
- `unify_with_occurs_check/2`
- `sub_atom/5`
- `numbervars/3`
- `'$VAR'/1`
- `term_variables/2`
- Higher-order predicates — `forall/2`, `maplist/2`, `maplist/3`

```prolog
?- use_module(extlib).
yes
?- unify_with_occurs_check(X,f(X)).
no
```

#### `forall(Generator, Test)`

Succeeds if `Test` succeeds at least once for every solution of `Generator`.
An empty generator succeeds vacuously. Bindings made inside the check do
not escape. Pass single callable goals, using helpers for conjunctions
or disjunctions.

```prolog
?- use_module(extlib).
yes
?- use_module(stdlib).
yes
?- forall(member(X, [1,2]), integer(X)).
yes

?- forall(member(X, [1,a]), integer(X)).
no
```

#### `maplist(P, Xs)` and `maplist(P, Xs, Ys)`

Pass the predicate name as an atom. The two-argument form calls `P(X)`
for each element of `Xs`. The three-argument form calls `P(X,Y)` for each
pair of corresponding elements. Both lists must have the same length.

```prolog
?- use_module(extlib).
yes
?- maplist(integer, [1,2]).
yes

?- maplist(succ, [1,2], Ys).
Ys = [2,3].
```

### Standard library

[stdlib.pl](../library/stdlib.pl) exports the following predicates.

- List operations — `append/3`, `member/2`, `select/3`, `length/2`
- Integer enumeration — `between/3`
- Conditional execution — `ifthen/2`, `ifthenelse/3`
- Control and negation as failure — `repeat/0`, `not/1`, `\+/1`

```prolog
?- use_module(stdlib).
yes
?- member(b,[a,b]).
yes
```

## Differences from ISO Prolog

SCBM-Prolog omits or handles the following features differently.

- `open/3` follows the ARITY/PROLOG calling convention.
- `multifile/1`, `include/1`, `ensure_loaded/1`, `current_prolog_flag/2` and `set_prolog_flag/2` are unsupported.
- Backslash continuation of long atoms is unsupported.
- For character codes, use `char_code(X,0x23)` to obtain `X = '#'` instead of the escape notation `'\0x23\'`.
- Conditional constructs such as `P -> Q` and `(P -> Q ; R)` are outside the SCBM-Prolog specification.

## Modules

Save the following module as `library/asdf.pl`. The first argument of
`module/2` names the module and the second lists the exported predicates.

```prolog
:- module(asdf,[bar/1]).

bar(X) :- boo(X).
boo(X) :- write(X).
```

Load it with `use_module(asdf).` in the REPL. The exported predicate
`bar/1` keeps its name. The private predicate `boo/1` becomes
`asdf_boo/1` internally. The loader looks for a compiled module first
and falls back to its Prolog source.

A file declaring a module cannot contain `use_module/1`. Load multiple
modules in the calling program instead. See [Modules](MODULE.md).

## Arithmetic

SCBM-Prolog accepts both `^` and `**` for exponentiation and both
`div` and `//` for integer division.

```prolog
?- X is 2**3.
X = 8.
?- X is 7 div 2.
X = 3.
```
