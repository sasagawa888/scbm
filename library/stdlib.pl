% standard library 
:- module(stdlib,[append/3,between/3,member/2,select/3,repeat/0,length/2,not/1,
          \+ / 1,ifthen/2, ifthenelse/3]).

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

\+(X) :- not(X).

ifthen(Cond, Then) :-
    call(Cond), !, call(Then).

ifthenelse(Cond, Then, _) :-
    call(Cond), !, call(Then).
ifthenelse(_, _, Else) :-
    call(Else).