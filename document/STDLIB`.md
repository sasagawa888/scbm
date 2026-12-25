# SCBM-Prolog Standard Library (`stdlib`)

## Overview

The `stdlib` module provides a small collection of commonly used predicates written in Prolog rather than implemented as built-ins. This keeps the SCBM-Prolog core lightweight and makes the library's behavior easy to inspect, modify, and compile together with user programs.

The documentation below describes **the supplied implementation**, including its operational limitations. It does not imply full ISO Prolog compatibility.

For `forall/2`, `maplist/2` and `maplist/3`, load the [extension library](SUPERSET.md#extension-library).

## Importing the Library

```prolog
?- use_module(stdlib).
yes
```

The module exports the following predicates:

```prolog
:- module(stdlib, [append/3, between/3, member/2,
                  select/3, repeat/0, length/2, not/1, \+ / 1,
                  ifthen/2, ifthenelse/3]).
```

### Predicate Summary

| Predicate | Purpose | Backtracking |
| --- | --- | --- |
| `append/3` | Concatenate lists or relate a list to its prefix and suffix | Enumerates possible splits |
| `between/3` | Enumerate integers in an inclusive range | Enumerates integers in ascending order |
| `member/2` | Relate an element to a list | Enumerates matching elements |
| `select/3` | Remove one occurrence of an element from a list | Enumerates possible removals |
| `repeat/0` | Succeed indefinitely on backtracking | Unbounded |
| `length/2` | Measure a proper list or construct a list of a given length | Deterministic for an instantiated finite list |
| `not/1`, `\+/1` | Succeed when a goal fails | At most one success |
| `ifthen/2` | Run the second goal if the condition succeeds | Enumerates solutions of the second goal |
| `ifthenelse/3` | Choose a goal according to the condition | Enumerates solutions of the selected goal |

## Predicate Reference

### `append(?Prefix, ?Suffix, ?List)`

**Description:** `List` is the concatenation of `Prefix` and `Suffix`. It can also enumerate all prefix/suffix splits of a given proper list.

**Examples:**

```prolog
?- append([a,b], [c], X).
X = [a,b,c].

?- append(X, Y, [a,b]).
X = [],    Y = [a,b] ;
X = [a],   Y = [b] ;
X = [a,b], Y = [].
```

**Definition:**

```prolog
append([], Ys, Ys).
append([X|Xs], Ys, [X|Zs]) :-
    append(Xs, Ys, Zs).
```

### `between(+Low, +High, ?Value)`

**Description:** Relates `Value` to an integer between `Low` and `High`, inclusive. With an unbound `Value`, solutions are produced in ascending order. If `Low > High`, the predicate fails.

**Arguments:** `Low` and `High` must be instantiated to suitable integers before the call. `Value` may be instantiated or unbound.

**Examples:**

```prolog
?- between(1, 3, X).
X = 1 ;
X = 2 ;
X = 3.

?- between(3, 1, X).
no

?- between(1, 5, 4).
yes
```

**Definition:**

```prolog
between(L, H, L) :-
    L =< H.
between(L, H, X) :-
    L < H,
    L1 is L + 1,
    between(L1, H, X).
```

**Note:** This implementation advances one integer at a time. A bound `Value` does not enable a direct jump to that integer.

### `member(?Element, ?List)`

**Description:** Succeeds if `Element` is a member of `List`. On backtracking, it visits list positions from left to right. Duplicate elements may therefore produce duplicate solutions.

**Examples:**

```prolog
?- member(X, [red, green, blue]).
X = red ;
X = green ;
X = blue.

?- member(a, [a, b, a]).
yes ;
yes.
```

**Definition:**

```prolog
member(X, [X|_]).
member(X, [_|Xs]) :-
    member(X, Xs).
```

### `select(?Element, ?List, ?Rest)`

**Description:** `Rest` is obtained by removing exactly one occurrence of `Element` from `List`. On backtracking, each possible removal is considered from left to right.

**Examples:**

```prolog
?- select(X, [a,b,c], Rest).
X = a, Rest = [b,c] ;
X = b, Rest = [a,c] ;
X = c, Rest = [a,b].

?- select(b, [a,b,c], Rest).
Rest = [a,c].
```

**Definition:**

```prolog
select(X, [X|Xs], Xs).
select(X, [Y|Ys], [Y|Zs]) :-
    select(X, Ys, Zs).
```

**Note:** When a list contains repeated elements, different removal positions can yield identical results.

### `repeat`

**Description:** Succeeds once immediately and provides another success whenever execution backtracks into it. The sequence of successes has no natural end.

**Example:**

```prolog
?- repeat.
yes ;
yes ;
yes ;
...
```

**Definition:**

```prolog
repeat.
repeat :- repeat.
```

**Caution:** A query that keeps requesting more answers from `repeat/0` does not terminate on its own. Use it only when the surrounding program supplies an appropriate stopping condition or control mechanism.

### `length(?List, ?Length)`

Given a finite proper list, `length/2` unifies `Length` with its number of elements.
Given a nonnegative integer and a free `List`, it constructs a list of that many fresh variables.
A negative integer fails.

**Examples:**

```prolog
?- length([a,b,c], N).
N = 3.

?- length([], N).
N = 0.

?- length([a,b], 2).
yes

?- length([a,b], 3).
no
```

With a fixed length, the list can be constructed before its elements are bound.

```prolog
?- length(List, 3), List = [a,b,c].
List = [a,b,c].
```

With both arguments free, backtracking generates progressively longer lists.
The search has no finite end.

### `not(+Goal)` and `\+(+Goal)`

**Description:** Implements **negation as failure**. The predicate succeeds if `Goal` finitely fails and fails if `Goal` succeeds at least once.

This is an operational form of negation, not classical logical negation.

**Arguments:** `Goal` must be callable. Use parentheses for conjunctions and disjunctions, e.g. `not((true,fail))`.

**Examples:**

```prolog
?- \+(true).
no

?- \+(fail).
yes

?- not(true).
no

?- not(fail).
yes

?- not(integer(1)).
no

?- not(integer(a)).
yes
```

**Semantics:**

- If `Goal` succeeds at least once, `not(Goal)` fails.
- If `Goal` finitely fails, `not(Goal)` succeeds exactly once.
- Bindings produced while evaluating `Goal` do not escape into the surrounding computation.
- If evaluation of `Goal` does not terminate, `not(Goal)` may also fail to terminate.

**Definition:**

For compatibility with other Prolog systems, `stdlib` defines `\+/1` in terms of `not/1`.

```prolog
\+(X) :- not(X).
```

**Important limitations:**

1. **Non-classical negation:** `not/1` tests whether a goal can be proven by the current program. Failure to prove a goal is not equivalent to proving its classical negation.
2. **Instantiation sensitivity:** Results may depend on whether variables are instantiated before the call.
3. **No solution enumeration:** `not/1` produces at most one success and does not enumerate solutions of its argument.

For example:

```prolog
?- not(member(a, [b,c])).
yes

?- not(member(a, [a,b])).
no
```

The predicate is most useful when the variables involved in the tested goal are sufficiently instantiated.

### `ifthen(+Condition, +Then)`

If `Condition` fails, the call fails. Otherwise, `Then` runs with the bindings from the first solution of `Condition`.
In the example below, `member/2` binds `X` to `1`. When `X=2` fails, `ifthen/2` does not retry `member/2`.

```prolog
?- ifthen(member(X,[1,2]),X=2).
no
```

### `ifthenelse(+Condition, +Then, +Else)`

The first success of `Condition` selects `Then`. If `Condition` fails, `Else` runs with the bindings that existed before the condition was called.
Failure of `Then` never transfers control to `Else`.

```prolog
?- ifthenelse(true,fail,true).
no
?- findall(X,ifthenelse(fail,X=a,member(X,[b,c])),[b,c]).
yes
```

Both predicates take callable goals. The cut commits to the first solution of the condition and leaves the selected branch free to produce multiple solutions.

```prolog
ifthen(Cond, Then) :-
    call(Cond), !, call(Then).

ifthenelse(Cond, Then, _) :-
    call(Cond), !, call(Then).
ifthenelse(_, _, Else) :-
    call(Else).
```

## Operational Notes

- These predicates are provided through the standard library rather than requiring user programs to define them individually.
- Backtracking behavior follows the order of the clauses and goals shown above.
- `not/1` and `\+/1` use negation as failure and do not perform classical logical negation.
- The examples show logical answers in a conventional Prolog style. Exact prompts, continuation characters, and variable formatting may differ in the SCBM-Prolog REPL.
- List-processing predicates are primarily intended for proper lists; calls with free or partially instantiated lists can create unbounded search spaces.
- The library intentionally favors small, readable definitions over specialized optimizations or full compatibility with every ISO Prolog library predicate.

## Complete Source

See [stdlib.pl](../library/stdlib.pl).
