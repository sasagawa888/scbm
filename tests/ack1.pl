% Ackermann function using cinline/1. Run ./scbm from the project root.
% ?- use_module(compiler).
% ?- compile_file('./tests/ack1.pl').
% ?- ['./tests/ack1.o'].
% ?- ack(3,4,X).
% X = 125
% ?- ack(2,3,10).
% no
%
% Use small non-negative integers for M and N. Larger inputs can
% exhaust the C stack or overflow int.

ack(M,N,X) :-
cinline(" int a(int m, int n){
              if(m==0) return(n+1);
              else if(n==0) return(a(m-1,1));
              else return(a(m-1,a(m,n-1)));
          }
          int m = Jget_int(Jderef(varM,th));
          int n = Jget_int(Jderef(varN,th));
          int res = a(m,n);
          if(Junify(varX,Jmakeint(res),th) != YES) return(NO);
          return(Jprove_all(rest,Jget_sp(th),th)); ").
