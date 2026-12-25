% SCBM-Prolog benchmarks
% ?- ['tests/benchmarks.pl'].
% ?- benchmarks.
% ?- benchmark(queens, 5).
% Each measurement includes the result checks for all repetitions.
:- use_module(stdlib).

benchmarks :-
    benchmark(nreverse, 100),
    benchmark(qsort, 100),
    benchmark(fib, 1),
    benchmark(ack, 1),
    benchmark(permutation, 1),
    benchmark(queens, 1).

benchmark(Name, N) :-
    atom(Name), integer(N), N > 0,
    write(Name), write(' x '), write(N), nl,
    measure(bm_repeat(N, Name)).

bm_repeat(0, _) :- !.
bm_repeat(N, Name) :-
    bm_case(Name), !,
    M is N - 1,
    bm_repeat(M, Name).
bm_repeat(_, Name) :-
    write('FAILED '), write(Name), nl, fail.

bm_case(nreverse) :-
    bm_reverse([1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,
                21,22,23,24,25,26,27,28,29,30], R),
    R == [30,29,28,27,26,25,24,23,22,21,20,19,18,17,16,15,14,13,12,11,
          10,9,8,7,6,5,4,3,2,1].
bm_case(qsort) :-
    bm_sort([14,3,8,1,19,9,4,12,20,6,17,15,2,11,5,18,7,10,16,13,8,3], R, []),
    R == [1,2,3,3,4,5,6,7,8,8,9,10,11,12,13,14,15,16,17,18,19,20].
bm_case(fib) :-
    bm_fib(20, R), R =:= 6765.
bm_case(ack) :-
    bm_ack(3, 4, R), R =:= 125.
bm_case(permutation) :-
    findall(1, bm_perm([1,2,3,4,5,6,7], _), Solutions),
    length(Solutions, 5040).
bm_case(queens) :-
    findall(1, bm_queens([1,2,3,4,5,6,7,8], []), Solutions),
    length(Solutions, 92).

bm_reverse([], []).
bm_reverse([X|Xs], R) :-
    bm_reverse(Xs, Ys),
    bm_append(Ys, [X], R).

bm_append([], Ys, Ys).
bm_append([X|Xs], Ys, [X|Zs]) :- bm_append(Xs, Ys, Zs).

% Quicksort with a difference list for the output.
bm_sort([], Tail, Tail).
bm_sort([P|Xs], R, Tail) :-
    bm_split(Xs, P, Small, Large),
    bm_sort(Small, R, [P|Rest]),
    bm_sort(Large, Rest, Tail).

bm_split([], _, [], []).
bm_split([X|Xs], P, [X|S], L) :- X < P, !, bm_split(Xs, P, S, L).
bm_split([X|Xs], P, S, [X|L]) :- bm_split(Xs, P, S, L).

bm_fib(0, 0) :- !.
bm_fib(1, 1) :- !.
bm_fib(N, R) :-
    A is N - 1, B is N - 2,
    bm_fib(A, X), bm_fib(B, Y),
    R is X + Y.

bm_ack(0, N, R) :- !, R is N + 1.
bm_ack(M, 0, R) :- !, A is M - 1, bm_ack(A, 1, R).
bm_ack(M, N, R) :-
    A is M - 1, B is N - 1,
    bm_ack(M, B, X),
    bm_ack(A, X, R).

bm_pick(X, [X|Xs], Xs).
bm_pick(X, [Y|Ys], [Y|Zs]) :- bm_pick(X, Ys, Zs).

bm_perm([], []).
bm_perm(Xs, [X|Ps]) :- bm_pick(X, Xs, Rest), bm_perm(Rest, Ps).

bm_queens([], _).
bm_queens([X|Xs], Placed) :-
    bm_pick(Q, [X|Xs], Rest),
    bm_safe(Placed, Q, 1),
    bm_queens(Rest, [Q|Placed]).

bm_safe([], _, _).
bm_safe([P|Ps], Q, D) :-
    abs(P - Q) =\= D,
    Next is D + 1,
    bm_safe(Ps, Q, Next).
