:- use_module(stdlib).

:- dynamic(foo/1).
foo(1).
foo(2).

test :- foo(X),write(X),fail.

