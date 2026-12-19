% ./scbm -r -c verify/func.pl
% ?- alltest.
% ?- test10.

alltest :-
    check(test0),
    check(test1),
    check(test2),
    check(test3),
    check(test4),
    check(test5),
    check(test6),
    check(test7),
    check(test8),
    check(test9),
    check(test10),
    check(test11),
    check(test12),
    check(test13),
    check(test14),
    check(test15),
    check(test16),
    check(test17),
    check(test18),
    check(test19),
    check(test20),
    check(test21),
    check(test22),
    check(test23),
    check(test24).

check(Test) :- call(Test), !.
check(Test) :- write('FAILED: '), write(Test), nl, fail.

test0 :- X is 12 + 7, X =:= 19.
test1 :- X is 3 << 4, X =:= 48.
test2 :- X is 45 >> 2, X =:= 11.
test3 :- X is randi(10), integer(X), X >= 0, X =< 10.
test4 :- X is random, float(X), X >= 0.0, X =< 1.0.
test5 :- X is 17 / 5, close_to(X, 3.4).
test6 :- X is 17 // 5, X =:= 3.
test7 :- X is 6 * 7 + 1 - 3, X =:= 40.
test8 :- X is 17 mod 5, X =:= 2.
test9 :- X is 2 ^ 10, X =:= 1024.
test10 :- X is sin(0.5), close_to(X, 0.479425538604).
test11 :- X is cos(0.5), close_to(X, 0.87758256189).
test12 :- X is tan(0.5), close_to(X, 0.546302489844).
test13 :- X is integer(3.8), X =:= 3.
test14 :- X is abs(-17), X =:= 17.
test15 :- X is sqrt(2), close_to(X, 1.414213562373).
test16 :- X is log(100), close_to(X, 2.0).
test17 :- X is ln(2), close_to(X, 0.69314718056).
test18 :- X is asin(0.5), close_to(X, 0.523598775598).
test19 :- X is acos(0.5), close_to(X, 1.047197551197).
test20 :- X is atan(1), close_to(X, 0.785398163397).
test21 :- X is \5, X =:= -6.
test22 :- X is 12 /\ 10, X =:= 8.
test23 :- X is 12 \/ 10, X =:= 14.
test24 :- X is 12 xor 10, X =:= 6.

% Allow for floating-point rounding.
close_to(X, Expected) :-
    abs(X - Expected) =< 0.0000000001.
