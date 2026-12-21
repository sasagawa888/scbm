% standard library 
:- module(stdlib,[append/3,between/3,member/2,select/3,repeat/0,length/2,not/1,forall/2,
                  maplist/2,maplist/3]).


append([], Ys, Ys).
append([X|Xs], Ys, [X|Zs]) :-
    append(Xs, Ys, Zs).


between(L, H, L) :-
    L =< H.
between(L, H, X) :-
    L < H,
    L1 is L + 1,
    between(L1, H, X).


member(X,[X|_]).
member(X,[_|Xs]) :-
    member(X,Xs).


select(X,[X|Xs],Xs).
select(X,[Y|Ys],[Y|Zs]) :-
    select(X,Ys,Zs).

repeat.
repeat :- repeat.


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



not(X) :- call(X), !, fail.
not(_).

forall(P, Q) :-
    not(forall_counterexample(P, Q)).

forall_counterexample(P, Q) :-
    call(P),
    not(Q).

% Resolve names read before the corresponding predicate was defined.
maplist_pred(P, Arity, Name) :-
    current_predicate(Indicator),
    Indicator = Name/Arity,
    Name = P, !.
maplist_pred(P, _, P).

maplist(P, Xs) :-
    atom(P),
    maplist_pred(P, 1, Name),
    maplist_(Name, Xs).

maplist(P, Xs, Ys) :-
    atom(P),
    maplist_pred(P, 2, Name),
    maplist_(Name, Xs, Ys).

maplist_(_, []).
maplist_(P, [X|Xs]) :-
    Goal =.. [P,X],
    call(Goal),
    maplist_(P, Xs).

maplist_(_, [], []).
maplist_(P, [X|Xs], [Y|Ys]) :-
    Goal =.. [P,X,Y],
    call(Goal),
    maplist_(P, Xs, Ys).
