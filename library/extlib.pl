:- module(extlib,[sub_atom/5,numbervars/3,'$VAR'/1,term_variables/2,
               unify_with_occurs_check/2,once/1,
               forall/2,maplist/2,maplist/3]).

once(Goal) :-
    call(Goal),
    !.


% sub_atom(+Atom, ?Before, ?Length, ?After, ?SubAtom)

sub_atom(Atom, Before, Length, After, SubAtom) :-
    atom(Atom),
    atom_chars(Atom, Chars),
    ext_append(Front, Rest, Chars),
    ext_append(Middle, Back, Rest),
    ext_length(Front, Before),
    ext_length(Middle, Length),
    ext_length(Back, After),
    atom_chars(SubAtom, Middle).


numbervars(Term, Start, End) :-
    numbervars_(Term, Start, End).
numbervars_(Var, N, N1) :-
    var(Var),
    !,
    Var = '$VAR'(N),
    N1 is N + 1.
numbervars_(Term, N0, N) :-
    atomic(Term),
    !,
    N = N0.
numbervars_(Term, N0, N) :-
    Term =.. [_|Args],
    numbervars_list(Args, N0, N).
numbervars_list([], N, N).
numbervars_list([H|T], N0, N) :-
    numbervars_(H, N0, N1),
    numbervars_list(T, N1, N).


term_variables(Term, Vars) :-
    term_variables_(Term, [], Vars).
term_variables_(Var, Acc, Vars) :-
    var(Var),
    !,
    add_variable(Var, Acc, Vars).
term_variables_(Term, Acc, Vars) :-
    atomic(Term),
    !,
    Vars = Acc.
term_variables_(Term, Acc, Vars) :-
    Term =.. [_|Args],
    term_variables_list(Args, Acc, Vars).
term_variables_list([], Vars, Vars).
term_variables_list([H|T], Acc, Vars) :-
    term_variables_(H, Acc, Acc1),
    term_variables_list(T, Acc1, Vars).


add_variable(Var, Acc, Vars) :-
    contains_variable(Var, Acc),
    !,
    Vars = Acc.
add_variable(Var, Acc, [Var|Acc]).

contains_variable(Var, [Head|_]) :-
    Var == Head.
contains_variable(Var, [_|Tail]) :-
    contains_variable(Var, Tail).

ext_append([], Ys, Ys).
ext_append([X|Xs], Ys, [X|Zs]) :-
    ext_append(Xs, Ys, Zs).


ext_length([], 0).
ext_length([_|Xs], N) :-
    ext_length(Xs, M),
    N is M + 1.

% Check each variable before binding it, including inside compound terms.
unify_with_occurs_check(X, Y) :-
    X == Y, !.
unify_with_occurs_check(X, Y) :-
    var(X), !,
    occurs_safe(X, Y),
    call(X = Y).
unify_with_occurs_check(X, Y) :-
    var(Y), !,
    occurs_safe(Y, X),
    call(Y = X).
unify_with_occurs_check([H|T], [A|B]) :- !,
    unify_with_occurs_check(H, A),
    unify_with_occurs_check(T, B).
unify_with_occurs_check(X, Y) :-
    compound(X),
    compound(Y),
    X =.. [F|A],
    Y =.. [F|B],
    unify_args(A, B).

unify_args([], []).
unify_args([X|Xs], [Y|Ys]) :-
    unify_with_occurs_check(X, Y),
    unify_args(Xs, Ys).

occurs_safe(X, Y) :-
    var(Y), !,
    X \== Y.
occurs_safe(X, [H|T]) :- !,
    occurs_safe(X, H),
    occurs_safe(X, T).
occurs_safe(_, Y) :-
    atomic(Y), !.
occurs_safe(X, Y) :-
    Y =.. [_|A],
    occurs_safe(X, A).

ext_not(X) :- call(X), !, fail.
ext_not(_).

forall(P, Q) :-
    ext_not(forall_counterexample(P, Q)).

forall_counterexample(P, Q) :-
    call(P),
    ext_not(Q).

% Resolve names read before the corresponding predicate was defined.
maplist_pred(P, Arity, Name) :-
    current_predicate(Indicator),
    Indicator = Name/Arity,
    Name = P, !.
maplist_pred(P, _, P).

maplist(P, Xs) :-
    atom(P),
    maplist_pred(P, 1, Name),
    maplist_(Name, Xs).

maplist(P, Xs, Ys) :-
    atom(P),
    maplist_pred(P, 2, Name),
    maplist_(Name, Xs, Ys).

maplist_(_, []).
maplist_(P, [X|Xs]) :-
    Goal =.. [P,X],
    call(Goal),
    maplist_(P, Xs).

maplist_(_, [], []).
maplist_(P, [X|Xs], [Y|Ys]) :-
    Goal =.. [P,X,Y],
    call(Goal),
    maplist_(P, Xs, Ys).
