:- use_module(stdlib).
% test call/1

a(1).
a(2).
a(3).

test1(X) :- call(a(X)).

test2 :- call(true).

test3 :- call(fail).

test4(X) :- call(a(X)), X > 1.

:- dynamic(call_fact/1).
call_fact(1).
call_fact(2).
call_fact(3).

:- dynamic(call_edge/2).
call_edge(1,2).
call_edge(3,4).

% Expected answers in order after compilation.
call_goal(G) :- call(G).
call_filtered(X) :- call(call_fact(X)), X > 1.  % 2, 3
call_match(X) :- call(call_edge(X,4)).          % 3
call_pair(X,Y) :- call(call_fact(X)), call(call_fact(Y)).  % 9 pairs
call_once_fail :- call(true), fail.             % terminates with no
call_either(X) :- (call(call_fact(X)), call(true) ; call(a(X))).  % 1,2,3,1,2,3
