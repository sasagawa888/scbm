:- use_module(stdlib).

unionset(A,U) :-
    union1(A,Flat),
    sort(Flat,U).

union1([], []).
union1([Set|Sets], Result) :-
    append(Set, Rest, Result),
    union1(Sets, Rest).

emptyset([]).

test(X) :-
    append([1,2], R, X),
    write(R), nl,
    emptyset(R),
    write(R), nl.
