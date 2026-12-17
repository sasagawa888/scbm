

length(L, N) :-
    integer(N), !,
    N >= 0,
    length_n(L, N).
length([], 0).
length([_|T], N) :-
    length(T, M),
    N is M + 1.

length_n([], 0) :- !.
length_n([_|T], N) :-
    N > 0,
    M is N - 1,
    length_n(T, M).