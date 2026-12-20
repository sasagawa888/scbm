% Strong-connected-component

% ?- find([[5,6,7],[1,2,3,4]]).
% yes
% ?- find([[1,2,3,4,5,6,7]]).
% no
% ?- tops([1,4,3,2]).
% yes
% ?- tops([1,3,4,2]).
% no
% ?- find1.
% yes
% ?- generate_graph([1,2,3],[ed(1,2),ed(2,3),ed(3,1)],G),dag(G).
% no

:- use_module(graph).
:- use_module(list).

find(C) :-
    generate_graph([1,2,3,4,5,6,7],[ed(1,2),ed(2,3),ed(3,1),ed(3,4),ed(4,1),
                            ed(4,5),ed(5,6),ed(6,7),ed(7,5)],G),
    scc(G,C).

tops(X) :-
    generate_graph([1,2,3,4],[ed(1,2),ed(1,3),ed(1,4),ed(3,2),ed(4,2),ed(4,3)],G),
    topsort(G,X).


find1 :-
    generate_graph([1,2,3,4],[ed(1,2),ed(1,3),ed(1,4),ed(3,2),ed(4,2),ed(4,3)],G),
    dag(G).
