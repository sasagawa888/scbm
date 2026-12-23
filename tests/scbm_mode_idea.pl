% ack/3 専用の det コード生成実験。リポジトリ直下で実行する。
% ?- use_module(mode).
% ?- ['./tests/scbm_mode_idea.pl'].
% ?- ack_generate('./tests/ack_det.c').
% $ gcc -O2 -shared -fPIC -I. -o ./tests/ack_det.o ./tests/ack_det.c
% 別の ./scbm で
% ?- ['./tests/ack_det.o'].
% ?- ack(3,4,X).                 % X = 125
%
% mode は入出力の候補。元の節は重なるので、ここでは自然数上の
% Ackermann 関数として最初に頭部が一致した節に確定する。
% 深い再帰は C スタックを使い切るので、小さな例に限る。

ack_generate(File) :-
    infer('./tests/ack.pl'),
    mode(P,3,Modes), P = ack,
    Modes = ['+','+','-'], !,
    n_clause_with_arity(P,3,Clauses), Clauses = [_|_],
    tell(File),
    (ack_det_pred(Clauses), !, told ; told, fail).

% compiler.pl の gen_det_pred に相当。入力2個を C の int にし、
% 出力1個は戻り値にする。再帰の途中では単一化も継続も不要。
ack_det_pred(Clauses) :-
    write('#include "jump.h"'), nl,
    write('static int ack_value(int m, int n, int th){'), nl,
    write('  Sinc_proof(th);'), nl,
    write('  if (n > SMALL_INT_MAX || m > SMALL_INT_MAX) return -1;'), nl,
    ack_det_clauses(Clauses),
    write('  return -1;'), nl,
    write('}'), nl,
    ack_det_entry,
    write('void init_tpredicate(void){ (deftpred)("ack",c_ack,3,2); }'), nl,
    write('void init_declare(void){}'), nl.

% gen_det_clause1 と同じく節ごとに変数名を変換する。
% ブロックを分ければ、別の節で同じ変数名を再利用できる。
ack_det_clauses([]).
ack_det_clauses([C|Cs]) :-
    n_variable_convert(C,X), X = (ack(M,N,A) :- Body),
    write('  if ('), ack_test(M,m), write(' && '), ack_test(N,n),
    write(') {'), nl,
    ack_input(M,m), ack_input(N,n),
    ack_det_body(Body),
    write('    return '), write(A), write(';'), nl,
    write('  }'), nl,
    ack_det_clauses(Cs).

% gen_head の代わりに入力の定数だけを比較する。
ack_test(0,X) :- !, write(X), write(' == 0').
ack_test(_,_) :- write(1).

ack_input(0,_) :- !.
ack_input(V,X) :-
    write('    int '), write(V), write(' = '), write(X), write(';'), nl.

% gen_det_body と同じ順序で、各ゴールの出力を局所変数に束縛する。
% tests/ack.pl では各出力は必ず新しい変数。
ack_det_body((G,Gs)) :- !, ack_goal(G), ack_det_body(Gs).
ack_det_body(G) :- ack_goal(G).

ack_goal(V is E) :-
    write('    int '), write(V), write(' = '), ack_expr(E), write(';'), nl.
ack_goal(ack(M,N,V)) :-
    write('    int '), write(V), write(' = ack_value('),
    write(M), write(', '), write(N), write(', th);'), nl,
    write('    if ('), write(V), write(' < 0) return -1;'), nl.

ack_expr(X+1) :- write(X), write(' + 1').
ack_expr(X-1) :- write(X), write(' - 1').

% SCBM との境界。非負の即値整数だけを受け付け、最後に一度だけ
% 出力を単一化する。既に値のある第3引数もここで照合できる。
ack_det_entry :-
    write('static int c_ack(int arglist, int rest, int th){'), nl,
    write('  if (Jarity_count(arglist) != 3) return NO;'), nl,
    write('  int m = Jderef(Jcar(arglist),th);'), nl,
    write('  int n = Jderef(Jcadr(arglist),th);'), nl,
    write('  if (m < INT_FLAG || n < INT_FLAG) return NO;'), nl,
    write('  int a = ack_value(Jget_int(m),Jget_int(n),th);'), nl,
    write('  if (a < 0 || a > SMALL_INT_MAX) return NO;'), nl,
    write('  if (Junify(Jcaddr(arglist),Jmakeint(a),th) != YES) return NO;'), nl,
    write('  return Jprove_all(rest,Jget_sp(th),th);'), nl,
    write('}'), nl.
