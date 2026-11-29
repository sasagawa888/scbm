:- use_module(stdlib).

unionset(A,U) :-
    union1(A,Flat),
    sort(Flat,U).

union1([], []).
union1([Set|Sets], Result) :-
    append(Set, Rest, Result),
    union1(Sets, Rest).
