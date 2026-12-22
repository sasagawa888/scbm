# ISO Differences

SCBM-Prolog intentionally differs from ISO Prolog in several respects. These differences are design decisions rather than implementation limitations.
SCBM is based on the design philosophy of returning to the fundamental principles of SLD refutation and minimizing deviations from pure logic programming. This approach is intended to make the system easier to understand and its implementation simpler.

## REPL

REPL conjunctions and disjunctions can combine interpreted and compiled predicates. Pass a conjunction or disjunction as one argument using parentheses, as in `call((true,true))` or `not((fail;fail))` (with `stdlib` loaded for `not/1`).

## If-Then-Else Construct (`->` and `;`)

The procedural control construct `(Condition -> Then ; Else)` is intentionally excluded from SCBM-Prolog.

## `ifthenelse/3`

The procedural predicate `ifthenelse/3` is also intentionally excluded from SCBM-Prolog.

These constructs are outside the scope of the SCBM-Prolog specification and should not be implemented.

## `!` (Cut)

SCBM-Prolog allows at most one cut in the body of a clause. Multiple cuts within the same clause body are not permitted.

## `not/1`

Note that `not/1` differs from negation in classical logic.

`\+` is not permitted.

## Nested Disjunctions

SCBM-Prolog does not permit nested disjunctions. In a disjunction `(A ; B)`, neither `A` nor `B` may contain another disjunction.

## `bagof/3` and `setof/3` inside `findall/3`

SCBM-Prolog does not support calls to `bagof/3` or `setof/3` within the goal of `findall/3`. The result of the outer `findall/3` is unspecified in these cases.

## module

A module cannot reference other modules. Each module must be independent.

# dynamic

Only simple predicates can be declared dynamic. Predicates containing rules cannot be declared dynamic.