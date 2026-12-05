:- use_module(stdlib).

:- use_module(stdlib).

test4(A,B,C) :-
    select(A,[1,2,3,4,5,6,7,8,9],L1),
    select(B,L1,L2),
    select(C,L2,L3),
    7 =:= A+B+C.

