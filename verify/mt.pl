spin(X) :- spin(X).
pair :- mt_and([X=1,Y=2]), X==1,Y==2.
conflict :- mt_and([X=1,X=2]).
race :- mt_or([X=1,X=2]), (X==1;X==2).
value :- mt_prove(2,X=3),X==3.
zero :- true.
nested_value :- mt_and([X=[1,2],Y=f(3)]), X==[1,2], Y==f(3).
winner_value :- mt_or([(X=1,spin(1)),X=2]), X==2.
