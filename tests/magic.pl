:- use_module(stdlib).

magic([A,B,C,D,E,F,G,H,I]) :-
    select(A,[1,2,3,4,5,6,7,8,9],L1),
    select(B,L1,L2),
    select(C,L2,L3),
    15 =:= A+B+C,
    select(D,L3,L4),
    select(E,L4,L5),
    select(F,L5,L6),
    15 =:= D+E+F,
    select(G,L6,L7),
    15 =:= A+D+G,
    select(H,L7,L8),
    15 =:= B+E+H,
    select(I,L8,[]),
    15 =:= G+H+I,
    15 =:= C+F+I,
    15 =:= A+E+I,
    15 =:= C+E+G.

% Find solutions
test1(X) :-
    magic(X).

% Exhaustive search for benchmarking
test16 :-
    between(1,16,_),
    magic(_),
    fail.

