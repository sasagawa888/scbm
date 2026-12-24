% partition1(+Numbers,+Pivot,-Less,-GreaterOrEqual) for compiled quicksort.
% ?- partition1([1,4,2,5,3],3,A,B).
% A = [1,2], B = [4,5,3]
partition1(X,Y,L1,L2) :-
cinline(" int x = Jderef(varX,th);
          int y = Jderef(varY,th);
          int head[2] = {NIL,NIL}, tail[2] = {NIL,NIL};
          while(x != NIL){
              if(!Jlistp(x)) return(NO);
              Jinc_proof(th);
              int item = Jderef(Jcar(x),th);
              int side = Jsmallerp(item,y) ? 0 : 1;
              if(side == 0) Jinc_proof(th);
              int node = Jwlistcons(item,NIL,th);
              if(head[side] == NIL) head[side] = node;
              else Jset_cdr(tail[side],node);
              tail[side] = node;
              x = Jderef(Jcdr(x),th);
          }
          Jinc_proof(th);
          int sp = Jget_sp(th);
          if(Junify(varL1,head[0],th) != YES ||
             Junify(varL2,head[1],th) != YES){
              Junbind(sp,th);
              return(NO);
          }
          return(Jprove_all(rest,Jget_sp(th),th)); ").
