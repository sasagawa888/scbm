:- use_module(stdlib).



test1(A) :-
    between(1,9,A),
    3 =:= A.

test2(A) :-
    between(1,9,A),
    5 =:= A+2.

test3(A,B) :-
    between(1,9,A),
    between(1,9,B),
    5 =:= A+B.
