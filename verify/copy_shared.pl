% Run separately so an abnormal exit cannot interrupt all.pl.
copy_shared :-
    copy_term(f(X,X), Copy),
    Copy = f(A,B), var(A), A == B, X \== A,
    A = bound, var(X).

copy_variables :-
    copy_term(p(X,1), p(Y,1)), var(Y), X \== Y,
    copy_term(f(X,Y), f(A,B)), var(A), var(B), A \== B.

copy_nested :-
    X = g(Y),
    copy_term([X,Y], First),
    copy_term([X,Y], Second),
    First = [g(A),B], Second = [g(C),D],
    var(A), A == B, var(C), C == D, A \== C,
    A = bound, var(Y), var(C).
