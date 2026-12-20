:- use_module(stdlib).
:- use_module(list).
:- use_module(graph).

:- dynamic(foo/1).
foo(1).
foo(2).

test :- foo(X),write(X),fail.

test1(X) :- length([1,2,3],X).

test2(X) :- reverse([2,3,1],X).


