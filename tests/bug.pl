:- use_module(stdlib).


test1 :-
    select(A,[1,2,3,4],R1),
    select(B,R1,R2),
    select(C,R2,X),
    write([A,B,C]),nl,
    fail.
test1.

test3 :-
    select(A,[1,2,3],R),
    select(B,R,S),
    write([A,B,R,S]),nl,
    fail.
test3.

test5 :-
    select(A,[1,2,3],R),
    member(B,R),
    write([A,B,R]),nl,
    fail.
test5.

test4(A,B,C) :-
    select(A,[1,2,3,4,5,6,7,8,9],L1),
    select(B,L1,L2),
    select(C,L2,L3).