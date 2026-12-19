# ISO Differences

SCBM-Prolog intentionally differs from ISO Prolog in several respects. These differences are design decisions rather than implementation limitations.

## If-Then-Else Construct (`->` and `;`)

The procedural control construct `(Condition -> Then ; Else)` is intentionally excluded from SCBM-Prolog.

## `ifthenelse/3`

The procedural predicate `ifthenelse/3` is also intentionally excluded from SCBM-Prolog.

These constructs are outside the scope of the SCBM-Prolog specification and should not be implemented.

## `!` (Cut)

SCBM-Prolog allows at most one cut in the body of a clause. Multiple cuts within the same clause body are not permitted.

## `call/1`

The argument of `call/1` must be a single simple goal. Conjunctions and disjunctions are not permitted.

## `not/1`

The argument of `not/1` must be a single simple goal. Conjunctions and disjunctions are not permitted.
