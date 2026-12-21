:- use_module(stdlib).

:- use_module(dcg).

t1 :- phrase(([a],[b]), [a,b]).
t2 :- phrase(([a];[b]), [b]).
t3 :- phrase(([a],!,[b];[a],[c]), [a,b]).
t4 :- phrase(([word(W)],{W='X'}), [word('X')]).

branch([a|Rest], S) :- !, Rest = [b|S].
branch([c|S], S).
t5 :- phrase(branch, [a,b,d], [d]).
t6 :- phrase(branch, [c]).
% Failure after the cut must not retry the other alternative.
t7 :- not(first_choice([a], [])).
first_choice([a|Rest], S) :- !, Rest = [b|S].
first_choice([a|S], S).
t8 :- phrase(first_choice, [a,b]).
% A cut inside branch must leave the caller's alternative available.
t9 :- phrase((branch;[a]), [a]).
same_pair --> [X], [X].
t10 :- phrase(same_pair, [a,a]).
then_choice --> [a], ([b];[c]).
t11 :- phrase(then_choice, [a,c]).
