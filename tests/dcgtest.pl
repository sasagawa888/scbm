:- use_module(stdlib).

:- use_module(dcg).

t1 :- phrase(([a],[b]), [a,b]).
t2 :- phrase(([a];[b]), [b]).
t3 :- phrase(([a],!,[b];[a],[c]), [a,b]).
t4 :- phrase(([word(W)],{W='X'}), [word('X')]).

branch --> ([a] -> [b] ; [c]).
t5 :- phrase(branch, [a,b,d], [d]).
t6 :- phrase(branch, [c]).
% A failed Then must not retry Else or another solution of the condition.
t7 :- not(phrase(([a] -> [b] ; [a]), [a])).
first_choice --> (([a];[]) -> [a] ; []).
t8 :- not(phrase(first_choice, [a])).
% The condition's cut must leave the enclosing alternative available.
t9 :- phrase((([a] -> [b] ; [c]);[a]), [a]).
same_pair --> ([X] -> [X] ; []).
t10 :- phrase(same_pair, [a,a]).
then_choice --> ([a] -> ([b];[c]) ; []).
t11 :- phrase(then_choice, [a,c]).
