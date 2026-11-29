color(red).
color(blue).
color(green).
color(yellow).

different(X,Y) :- X \= Y.

coloring([A,B,C,D,E,F,G,H,I,J,K,L]) :-
    color(A),
    color(B),
    different(A,B),
    color(C),
    different(A,C),
    different(B,C),
    color(D),
    different(B,D),
    different(C,D),
    color(E),
    different(C,E),
    different(D,E),
    color(F),
    different(D,F),
    different(E,F),
    color(G),
    different(E,G),
    different(F,G),
    color(H),
    different(F,H),
    different(G,H),
    color(I),
    different(G,I),
    different(H,I),
    color(J),
    different(H,J),
    different(I,J),
    color(K),
    different(I,K),
    different(J,K),
    color(L),
    different(J,L),
    different(K,L),
    different(L,A),
    different(L,B).

test1(X) :- coloring(X).


test2 :-
    coloring(_),
    fail.
test2.


/*
?- ['./tests/color.o'].
yes
?- test1(X).
X = [red,blue,green,red,blue,green,red,blue,green,red,blue,green] .
yes
?- test2.
yes
?- measure(test2).
Elapsed Time=0.016959 (second)  14498014(LIPS)
yes
*/