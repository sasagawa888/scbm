
:- module(jump,[compile_file/1,compile_file/2]).


not(X) :- call(X), !, fail.
not(_).

append([], Ys, Ys).
append([X|Xs], Ys, [X|Zs]) :-
    append(Xs, Ys, Zs).


reverse([],[]).
reverse([X|Xs],Y) :-
    reverse(Xs,Y1),
    append(Y1,[X],Y).


member(X,[X|_]).
member(X,[_|Xs]) :-
    member(X,Xs).


length([], 0).
length([_|Xs], N) :-
    length(Xs, M),
    N is M + 1.

%type(f,a,t).  (functor,arity,type) nondet det tail dyn mut
%mode(f,1,[+]).  (functor,arity,modelist)

option(non,non). % for GCC option 

% main
compile_file(X) :-
    pass1(X),
    pass2(X),
    pass3(X), !, % Do not regenerate C on a failed compiler invocation.
    invoke_gcc(X).

compile_file(X,c) :-
    compile_file1(X).
    
compile_file(X,o) :-
    compile_file2(X).

compile_file(X,a) :-
    compile_file3(X).

compile_file(X,p) :-
    compile_file4(X).



% genrate only c code 
compile_file1(X) :-
    pass1(X),
    pass2(X),
    pass3(X).

% generate object from c code
compile_file2(X) :-
    invoke_gcc_not_remove(X).

% only analize
compile_file3(X) :-
    pass1(X),
    pass2(X).

% generate object from c code for perf
compile_file4(X) :-
    invoke_gcc_perf(X).


pass1(X) :-
    retractall(type(_,_,_)),
    assertz((type(dummy,dummy,dummy))),
	write(user_output,'phase pass1'),
    nl(user_output),
    reconsult(X,compiler),
    analize.

pass2(_) :-
    write(user_output,'phase pass2'),
    nl(user_output),
    analize.
    

pass3(X) :-
	write(user_output,'phase pass3'),nl(user_output),
	n_filename(X,F),
    atom_concat(F,'.c',Cfile),
	tell(Cfile),
	write('#include "jump.h"'),nl,
    gen_prototype,
    gen_predicate,
    gen_definition,
    gen_execution,
    gen_SCBM_function,
    n_reconsult_abolish,
    told.

/*
when OS is Linux
system builtin predicate invoke GCC
gcc -O3 -w -shared -fPIC -o <filenam>.c <filename>.o <option>
*/
invoke_gcc(X) :-
	write(user_output,'invoke GCC'),nl(user_output),
	n_filename(X,F),
    atom_concat(F,'.c ',Cfile),
    atom_concat(F,'.o ',Ofile),
    atom_concat(Ofile,Cfile,Files),
    atom_concat('gcc -O3 -w -flto -shared -fPIC -I$HOME/scbm -o ',Files,Gen1),
    (option(library,Opt1),atom_string(Opt,Opt1),atom_concat(Gen1,Opt,Gen) ; Gen = Gen1),
    !, % Do not retry without the selected library options.
    shell(Gen),
    atom_concat('rm ',Cfile,Del),
    shell(Del).

invoke_gcc_not_remove(X) :-
	write(user_output,'invoke GCC'),
    nl(user_output),
	n_filename(X,F),
    atom_concat(F,'.c ',Cfile),
    atom_concat(F,'.o ',Ofile),
    atom_concat(Ofile,Cfile,Files),
    atom_concat('gcc -O3 -w -flto -shared -fPIC -I$HOME/scbm -o ',Files,Gen),
    shell(Gen).


invoke_gcc_perf(X) :-
	write(user_output,'invoke GCC for perf'),
    nl(user_output),
	n_filename(X,F),
    atom_concat(F,'.c ',Cfile),
    atom_concat(F,'.o ',Ofile),
    atom_concat(Ofile,Cfile,Files),
    atom_concat('gcc -O3 -g -fno-omit-frame-pointer -w -flto -shared -fPIC -I$HOME/scbm -o ',Files,Gen),
    shell(Gen).



/*
void init_tpredicate(void){
(deftpred)("p",c_p,1,1);
(deftpred)("foo",c_foo,0,1);
}
*/
% define compiled predicate
gen_definition :-
	write('void init_tpredicate(void){'),nl,
    gen_definition1,
    write('}'),nl.

gen_definition1 :-
    compilable_predicate(P),
    not(n_dynamic_predicate(P)),
	gen_pred_def(P),
    fail.
gen_definition1.


% generate deftpred for normal predicate
gen_pred_def(P) :-
    n_defined_predicate(P),
    n_atom_convert(P,P1),
    type(P,A,T),
    pred_type(T,T1),
	write('(deftpred)("'),write(P),write('",'),write('c_'),write(P1),
    write(','),write(A),write(','),write(T1),write(');'),nl.

pred_type(nondet,1).
pred_type(halt,1).
pred_type(det,2).
pred_type(tail,3).
pred_type(dyn,4).


% generate deftinfix for user op
gen_def(P) :-
    n_defined_userop(P),
    n_atom_convert(P,P1),
    current_op(W,S,P),
    spec_to_c(S,S1),
	write('(deftinfix)("'),write(P),write('",'),write('c_'),write(P1),write(','),
    write(W),write(','),write(S1),write(');'),nl,!.

/*
last C code to make direct execute
void init_declare(void){
    execute code...
}
*/
gen_execution :-
	write('void init_declare(void){'),nl,
    gen_dyn_exec,
    gen_det_exec,
    write('}'),nl.


/* generate execute definition of dynamic clause*/
gen_dyn_exec :-
    write('int body,th; th=0;'),nl,
    n_get_dynamic(X),
    gen_dyn_exec1(X).

gen_dyn_exec1([]).
gen_dyn_exec1([L|Ls]) :-
    write(L),
    write('();'),nl,
    gen_dyn_exec1(Ls).



/*
e.g. :- op(...)
generate execution 
*/
gen_det_exec :-
    n_get_execute(X),
    gen_det_exec1(X).

gen_det_exec1([]).
gen_det_exec1([L|Ls]) :-
    gen_det_exec2(L),
    nl,
    gen_det_exec1(Ls).


gen_det_exec2(X) :-
    write('body = '),gen_init_goal(X),write(';'),nl,
    write('Jprove_all(body,Jget_sp(th),th);'),!.



% op/3 requires a constant specifier, not a predicate atom.
gen_init_goal(op(Weight,Spec,Names)) :- !,
    write('Jcons(Jmakesys("op"),Jlist3(Jmakeint('),write(Weight),
    write('),Jmakeconst("'),write(Spec),write('"),'),
    gen_op_names(Names),write('))').
gen_init_goal(X) :- gen_dyn_elt(X).

% Creating a predicate with the operator name masks it in the parser.
gen_op_names([]) :- !, write('NIL').
gen_op_names([Name|Rest]) :- !,
    write('Jlistcons('),gen_op_names(Name),write(','),
    gen_op_names(Rest),write(')').
gen_op_names(Name) :-
    n_atom_convert(Name,Literal,c_string),
    write('Jmakeconst("'),write(Literal),write('")').

spec_to_c(fx,'FX').
spec_to_c(fy,'FY').
spec_to_c(xfx,'XFX').
spec_to_c(xfy,'XFY').
spec_to_c(yfx,'YFX').
spec_to_c(xf,'XF').
spec_to_c(yf,'YF').
spec_to_c(fx_xfx,'FX_XFX').
spec_to_c(fy_xfx,'FY_XFX').
spec_to_c(fx_yfx,'FX_YFX').
spec_to_c(fy_yfx,'FY_YFX').
spec_to_c(fx_xf,'FX_XF').
spec_to_c(fx_yf,'FX_YF').
spec_to_c(fy_xf,'FY_XF').
spec_to_c(fy_yf,'FY_YF').

% C declarations and linker options are handled separately by gen_predicate.
compilable_predicate(P) :-
    n_reconsult_predicate(P),
    P \= cdeclare,
    P \= clibrary.

% generate all function prototype
gen_prototype :-
    compilable_predicate(P),
    gen_type_declare(P),
    fail.
gen_prototype :-
    % Keep saved label addresses and computed gotos in the same function body.
    write('__attribute__((noinline,noclone))'),nl,
    write('static int user_scbm(int pred, int arity, int clause, int arglist, int rest, int th);'),nl.

% generate all predicate code
gen_predicate :-
    n_reconsult_predicate(P),
    P = cdeclare,
    gen_cdeclare(P),
    fail.
gen_predicate :-
    n_reconsult_predicate(P),
    P = clibrary,
    gen_clibrary(P),
    fail.
gen_predicate :-
    ctr_set(0,0),%pred number
    compilable_predicate(P),
    gen_a_pred(P),
    fail.
gen_predicate.

% generate predicate P
gen_a_pred(P) :- 
    scbm_pred(P),!,gen_nondet_pred(P).
gen_a_pred(P) :- 
    type(P,_,det),gen_det_pred(P).
gen_a_pred(P) :- 
    type(P,_,tail),gen_tail_pred(P).
gen_a_pred(P) :- 
    type(P,_,dyn),gen_dyn_pred(P).
gen_a_pred(P) :- 
    type(P,_,mut),gen_mut_pred(P).


/*
parts for gen_predicate
C type declare.
static int c_foo(int arglist, int rest);
*/
gen_type_declare(P) :-
    n_atom_convert(P,P1),
	write('static int c_'),write(P1),write('(int arglist, int rest, int th);'),nl.
/*
C variable declare.
generate following code
int(int arg1,arg2,...,argN){
int arg1,arg2 ... argN,body,save1,save2...;

*/
gen_var_declare(P) :-
    n_arity_count(P,L),
    max_list(L,E),
    n_generate_all_variable(P,V),
    write('int '),
    gen_var_declare1(1,E),
    gen_all_var(V),
    write('n,body,save1,save2,save3,goal,cont,clause,res;'),nl,!.

max_list([N],N).
max_list([X|Xs],X) :-
    max_list(Xs,Y),
    X >= Y.
max_list([X|Xs],Y) :-
    max_list(Xs,Y),
    X < Y.

% arg1,arg2,...argN
gen_var_declare1(S,E) :-
	S > E.
gen_var_declare1(S,E) :-
	write(arg),write(S),write(','),
    S1 is S+1,
    gen_var_declare1(S1,E).


% arg1 = Jcar(arglist);
% arg2 = Jnth(arglist,2);
% argn = Jnth(artglist,n);
gen_var_assign(S,E) :-
    S > E,!.
gen_var_assign(1,E) :-
    !,
    write('arg1 = Jcar(arglist);'),nl,
    S1 is 2,
    gen_var_assign(S1,E).
gen_var_assign(S,E) :-
	write(arg),
    write(S),
    write(' = Jnth(arglist,'),
    write(S),
    write(');'),nl,
    S1 is S+1,
    gen_var_assign(S1,E).


gen_jump_switch(P,A):-
    n_clause_count_with_arity(P,A,M),
    write('clause = Sget_choice(th);'),nl,
    write('switch(clause){'),nl,
    gen_jump_switch1(A,0,M),
    write('}'),nl.

gen_jump_switch1(A,M,M) :-
    write('default: goto allfail;'),nl.
gen_jump_switch1(A,M,N) :-
    write('case '),write(M),write(': '),
    write('goto '),write('clause_'),write(A),write('_'),write(M),write(';'),nl,
    M1 is M+1,
    gen_jump_switch1(A,M1,N).



/* --------------------nondet-----------------------------------
*/

% varA,varB,...
gen_all_var([]).
gen_all_var([L|Ls]) :-
    n_atom_convert(L,L1),
	write(L1),
    write(','),
    gen_all_var(Ls).

% varA = Jmakevariant(th), varB = Jmakevariant(th);
gen_var([]).
gen_var([L|Ls]) :-
    n_atom_convert(L,L1),
    write(L1),
    write(' = Jmakevariant(th);'),nl,
    gen_var(Ls).

/*
generate_unify of head
e.g.  foo(X) -> if(Junify(arg1,varX,th) == YES)
anonymous variable generate 1 as true.
e.g   foo(_) -> if(1)
*/

gen_head(X) :-
    functor(X,_,0).
gen_head(X) :-
    X =.. [_|Y],
    write('if('),
    gen_head1(Y,1),
    write(')\n').

gen_head_and(Xs) :-
    Xs \= [],
    !,
    write(' && ').
gen_head_and(_).

gen_head1([],_).

gen_head1([[]|Xs],N) :-
    write('Junify_nil('),
    write('arg'),
    write(N),
    write(','),
    write(th),
    write(') == YES'),
    gen_head_and(Xs),
    N1 is N + 1,
    gen_head1(Xs,N1).

gen_head1([X|Xs],N) :-
    n_compiler_anonymous(X),
    write('1'),
    gen_head_and(Xs),
    N1 is N + 1,
    gen_head1(Xs,N1).  

gen_head1([X|Xs],N) :-
    n_compiler_variable(X),
    write('Junify_var(arg'),
    write(N),
    write(','),
    gen_a_argument(X),
    write(',th) == YES'),
    gen_head_and(Xs),
    N1 is N + 1,
    gen_head1(Xs,N1). 


gen_head1([X|Xs],N) :-
    n_pair_list(X),
    write('Junify_pair(arg'),
    write(N),
    write(','),
    gen_a_argument(X),
    write(',th) == YES'),
    gen_head_and(Xs),
    N1 is N + 1,
    gen_head1(Xs,N1). 


gen_head1([X|Xs],N) :-
    atom(X),
    write('Junify_atom(arg'),
    write(N),
    write(','),
    gen_a_argument(X),
    write(',th) == YES'),
    gen_head_and(Xs),
    N1 is N + 1,
    gen_head1(Xs,N1). 



gen_head1([X|Xs],N) :-
    n_longnum(X),
    write('Junify_long(arg'),
    write(N),
    write(','),
    gen_a_argument(X),
    write(',th) == YES'),
    gen_head_and(Xs),
    N1 is N + 1,
    gen_head1(Xs,N1). 


gen_head1([X|Xs],N) :-
    n_bignum(X),
    write('Junify_big(arg'),
    write(N),
    write(','),
    gen_a_argument(X),
    write(',th) == YES'),
    gen_head_and(Xs),
    N1 is N + 1,
    gen_head1(Xs,N1). 


gen_head1([X|Xs],N) :-
    integer(X),
    write('Junify_int(arg'),
    write(N),
    write(','),
    gen_a_argument(X),
    write(',th) == YES'),
    gen_head_and(Xs),
    N1 is N + 1,
    gen_head1(Xs,N1). 


gen_head1([X|Xs],N) :-
    string(X),
    write('Junify_str(arg'),
    write(N),
    write(','),
    gen_a_argument(X),
    write(',th) == YES'),
    gen_head_and(Xs),
    N1 is N + 1,
    gen_head1(Xs,N1). 

gen_head1([X|Xs],N) :-
    write('Junify(arg'),
    write(N),
    write(','),
    gen_a_argument(X),
    write(',th) == YES'),
    gen_head_and(Xs),
    N1 is N + 1,
    gen_head1(Xs,N1).


% --------- generate big SCBM function-----------

gen_SCBM_function :-
    write('static int user_scbm(int pred, int arity, int clause, int arglist, int rest, int th){'),nl,
    write('void *next;'),nl,
    write('int arg1,arg2,arg3,arg4,arg5,arg6,arg7,arg8,arg9,arg10,subr_number,front,back,i,callpred,callprop,dyn_pred'),
    gen_all_variable,write(';'),nl,
    write('int body[50][THREADSIZE], body1[50][THREADSIZE];'),nl,
    % Independent proofs allocate above the caller's live lists and objects.
    % call/1 instead replaces a goal in the current sequence (return(i)).
    write('int proof_result, saved_pc = pc[th], saved_lp = lp[th], saved_op = op[th];'),nl,
    write('if(!call_flag[th]){pc[th] = NIL; if(saved_pc == NIL) proof[th] = 0;}'),nl,
    gen_pred_switch,
    write('loop:'),nl,
    write('if(pc[th] == NIL) goto success;'),nl,
    write('next = proof_goto[blist[pc[th]][th].entity][th];'),nl,
    write('clause = Sget_choice(th);'),nl,
    write("arglist = Sget_arg(th);"),nl,
    write('goto *next;'),nl,
    gen_SCBM_function1,
    gen_SCBM_function2,
    gen_SCBM_function3,
    gen_meta_call,
    gen_SCBM_function4,
    gen_SCBM_function5,
    write('finish_proof:'),nl,
    write('pc[th] = saved_pc; lp[th] = saved_lp; op[th] = saved_op;'),nl,
    write('return(proof_result);'),nl,
    write('}'),nl.

gen_all_variable :-
    findall(P,type(P,_,nondet),L),
    gen_all_variable1(L,V),
    sort(V,V1),
    gen_all_variable2(V1).
gen_all_variable.

gen_all_variable1([],[]).
gen_all_variable1([P|Ps],Vars) :-
    n_generate_all_variable(P,V),
    gen_all_variable1(Ps,Vs),
    append(V,Vs,Vars).

gen_all_variable2([]).
gen_all_variable2([V|Vs]) :-
    n_atom_convert(V,V1),
    write(','),write(V1),
    gen_all_variable2(Vs).

% One entry point per name, with a separate clause dispatch per arity.
scbm_pred(P) :- type(P,_,nondet),!.
scbm_pred(P) :- type(P,_,halt),!.

gen_SCBM_function1 :-
    compilable_predicate(P),
    scbm_pred(P),
    n_atom_convert(P,P1),
    write('L_'),write(P1),write(':'),nl,
    write('switch(arity){'),nl,
    n_arity_count(P,L),
    gen_arity_switch(P,L),
    write('default: goto allfail;'),nl,
    write('}'),nl,
    fail.
gen_SCBM_function1.


gen_pred_switch :-
    write('switch(pred){'),nl,
    ctr_set(0,0),
    gen_pred_switch1,
    write('}'),nl.

gen_pred_switch1 :-
    compilable_predicate(P),
    scbm_pred(P),
    ctr_is(0,N),
    ctr_inc(0,_),
    n_atom_convert(P,P1),
    write('case '),write(N),write(': goto L_'),write(P1),write(';'),nl,
    fail.
gen_pred_switch1.


gen_arity_switch(P,[]).
gen_arity_switch(P,[L|Ls]) :-
    n_atom_convert(P,P1),
    write('case '),write(L),write(': goto '),write(P1),write('_'),write(L),write('entry;'),nl,
    gen_arity_switch(P,Ls).

gen_SCBM_function2 :-
    (type(P,A,nondet);type(P,A,halt)),
    n_atom_convert(P,P1),
    write(P1),write('_'),write(A),write('entry:'),nl,
    write('if(!call_flag[th]){'),
    gen_nondet_init(P1,A),
    write('} else {'),nl,
    gen_nondet_call(P1,A),write('}'),nl,
    write(P1),write('_'),write(A),write(':'),nl,
    %write('printf("'),write(P),write(A),write('");'),
    %write('Jprint(Jderef(arglist,th));printf("  ");'),
    write('Sinc_proof(th);'),nl,
    write('switch(clause){'),nl,
    n_clause_count_with_arity(P,A,M),
    M1 is M+1,
    gen_clause_switch(P,A,0,M1),
    write('default: goto allfail;'),nl,
    write('}'),nl,
    fail.
gen_SCBM_function2.

gen_initial_state(N) :-
    N == 0,
    !,
    write('Sset_state(th);').
gen_initial_state(_).

% Clause zero just saved the current state. Only retries need restoration.
gen_clause_release(0) :- !.
gen_clause_release(_) :- write('Srelease(th);'),nl.

gen_clause_switch(P,A,M,M) :- !.
gen_clause_switch(P,A,N,M) :-
    n_atom_convert(P,P1),
    write('case '),write(N),write(':'),
    gen_initial_state(N),
    write('goto '),write(P1),write('_'),write(A),write('_'),write(N),write(';'),nl,
    N1 is N+1,
    gen_clause_switch(P,A,N1,M).

gen_SCBM_function3 :-
    (type(P,A,nondet);type(P,A,halt)),
    n_clause_with_arity(P,A,C),
    gen_SCBM_function31(P,A,C,0),
    fail.
gen_SCBM_function3.

gen_SCBM_function31(P,A,[],N) :- 
    n_atom_convert(P,P1),
    write(P1),write('_'),write(A),write('_'),write(N),write(':'),nl,
    write('Srelease(th);'),nl,
    write('goto allfail;'),nl,nl,!.
gen_SCBM_function31(P,A,[C|Cs],N) :-
    n_atom_convert(P,P1),
    write(P1),write('_'),write(A),write('_'),write(N),write(':'),nl,
    N1 is N+1,
    gen_var_assign(1,A),!,
    gen_clause_release(N),
    n_variable_convert(C,X),
    n_generate_variable(X,V),
    gen_list_prefix(N,X,Cs,P,A),!,
    gen_a_nondet_clause(X,A,N,P,V),
    gen_SCBM_function31(P,A,Cs,N1).

% Consume a deterministic prefix without changing the caller's saved goal.
% Only compare already known integers. Otherwise use the normal clause order.
gen_list_prefix(0,(Head :- Test,!,Call),Cs,P,A) :-
    inline_order_call(Test,Call,Head,Op,_,X,Y),
    list_step(Head,Call,X,Y,Step),!,
    write('{ int advanced = 0;'),nl,
    write('for (;;) {'),nl,
    write('int pair = Jvariablep(arg1) ? Jderef_tail(arg1,th) : arg1;'),nl,
    write('if (pair == NIL || !Jlistp(pair)) break;'),nl,
    write('int lhs = Jcar(pair), rhs = arg2;'),nl,
    write('if (Jvariablep(lhs)) lhs = Jderef_tail(lhs,th);'),nl,
    write('if (Jvariablep(rhs)) rhs = Jderef_tail(rhs,th);'),nl,
    write('if ((lhs >= 0 && lhs < INT_FLAG) || (rhs >= 0 && rhs < INT_FLAG)) break;'),nl,
    write('int sp0 = Jget_sp(th), ac0 = Jget_ac(th), wp0 = Jget_wp(th);'),nl,
    write('if (lhs '),write(Op),write(' rhs) {'),nl,
    gen_list_step(Step),
    gen_list_alternative(Cs),
    % A failed output pattern can still allow a later clause. Retry this
    % iteration normally, retaining bindings from the committed prefix.
    write('Junbind(sp0,th); Jset_ac(ac0,th); Jset_wp(wp0,th); break;'),nl,
    write('}'),nl,
    write('if (advanced) {'),nl,
    write('arglist = '),gen_prefix_args(1,A),write(';'),nl,
    gen_committed_goal(P,A),
    write('}}'),nl.
gen_list_prefix(_,_,_,_,_).

% The input was a nonempty list before any head bindings. The remaining
% empty-list fact therefore cannot succeed even after undoing this step.
gen_list_alternative([C,Base]) :-
    n_variable_convert(Base,Fact), n_property(Fact,predicate),
    Fact =.. [_,[]|_],
    n_variable_convert(C,Clause), Clause = (Head :- Call),
    recursive_body(Call,Head), n_property(Call,predicate),
    list_step(Head,Call,_,_,Step),!,
    write('} else {'),nl,
    gen_list_step(Step),
    write('}'),nl.
gen_list_alternative(_) :- write('} else break;'),nl.

list_step(Head,Call,H,Y,step(Args,V,H,T,Next)) :-
    Head =.. [_|Args], Args = [Pair,Y|_], n_pair_list(Pair), Pair = [H|T],
    n_compiler_variable(Y), not(n_compiler_anonymous(Y)),
    n_compiler_variable(H), n_compiler_variable(T), H \== T,
    not(n_compiler_anonymous(H)), not(n_compiler_anonymous(T)),
    Args = [_|Rest], not(member(H,Rest)), not(member(T,Rest)),
    Call =.. [_|Next], Next = [T|_],
    n_generate_variable((Head :- Call),V).

gen_list_step(step(Args,V,H,T,Next)) :-
    direct_args(Args,[],1,V,V1,[_|Checks]),
    remove_component(H,V1,V2), remove_component(T,V2,Remaining),
    gen_var(Remaining),
    gen_a_argument(H),write(' = Jcar(pair);'),nl,
    gen_a_argument(T),write(' = Jcdr(pair);'),nl,
    write('if ('),gen_head1(Checks,2),write(') {'),nl,
    gen_prefix_update(Next,1),
    write('Jinc_proof(th); if (advanced) Sinc_proof(th);'),nl,
    write('advanced = 1; continue; }'),nl.

gen_prefix_update([],_).
gen_prefix_update([X|Xs],N) :-
    write('arg'),write(N),write(' = '),gen_a_argument(X),write(';'),nl,
    N1 is N+1, gen_prefix_update(Xs,N1).

gen_prefix_args(N,A) :- N > A,!,write('NIL').
gen_prefix_args(N,A) :-
    write('Jwlistcons(arg'),write(N),write(','),
    N1 is N+1,gen_prefix_args(N1,A),write(',th)').

gen_SCBM_function4 :-
    write('success:'),nl,
    write('if(Sback(pc[th],th) == NIL){'),nl,
    write('if(Jprove_all(rest,Jget_sp(th),th) == YES) {Jset_proof(proof[th],th); proof_result = YES; goto finish_proof;}'),nl,
    write('pc[th] = Sbacktrack1(pc[th],th);'),nl,
    write('if (pc[th] == NIL) {proof_result = NO; goto finish_proof;}'),nl,
    write('else goto loop;}'),nl,
    write('else{pc[th]=Sback(pc[th],th);goto loop;}'),nl,nl.


gen_SCBM_function5 :-
    write('allfail:'),nl,
    write('Sreset_choice(th);'),nl,
    write('pc[th] = Sbacktrack2(pc[th],th);'),nl,
    write('if(pc[th] == NIL) {Jset_proof(proof[th],th); proof_result = NO; goto finish_proof;}'),nl,
    write('else goto loop;'),nl,
    write('failse:'),nl,
    % Check FIRST_SCBM on the failed goal before moving to its predecessor.
    write('pc[th] = Sbacktrack2(pc[th],th);'),nl,
    write('if (pc[th] == NIL) {Jset_proof(proof[th],th); proof_result = NO; goto finish_proof;}'),nl,
    write('else goto loop;'),nl.
   


%---------- each predicate ----------------
gen_nondet_pred(P) :-
	atom_concat('compiling ',P,M),
    write(user_output,M),
    n_arity_count(P,[A|_]),
    write(user_output,$/$),write(user_output,A),
    write(user_output,' nondet'),nl(user_output),
    ctr_is(0,N),
    ctr_inc(0,_),
	write('static int c_'),
    n_atom_convert(P,P1),
    write(P1),
    write('(int arglist, int rest, int th){'),nl,
    write('int n;'),nl,
    write('n = Jlength(arglist);'),nl,
    write('return(user_scbm('),write(N),write(',n,0,arglist,rest,th));'),nl,
    write('}'),nl,nl.


% A variable appearing once in the head as a whole argument can use
% the caller's term directly. Keep V intact for saving continuations.
% Only forward arguments to a single self-call, optionally guarded by
% the inline comparison and cut. Other bodies may save intermediate goals.
direct_body(Head,Body) :- recursive_body(Body,Head).
direct_body(Head,(Test,!,Tail)) :-
    inline_order_call(Test,Tail,Head,_,_,_,_).

gen_nondet_head(Head,Body,V) :-
    functor(Head,_,Arity), Arity > 0,
    direct_body(Head,Body),
    Head =.. [_|Args],
    direct_args(Args,[],1,V,Remaining,Checks),!,
    gen_direct_checks(Checks,Remaining).
gen_nondet_head(Head,_,V) :-
    gen_var(V),!,
    write('Sinc_choice(th);'),nl,
    gen_head(Head).

% The first pattern has no earlier bindings. Junify_var in later positions
% needs a variable, so exclude components repeated as whole arguments.
gen_direct_checks([Pair|Rest],V) :-
    n_pair_list(Pair), Pair = [H|T],
    n_compiler_variable(H), n_compiler_variable(T), H \== T,
    not(n_compiler_anonymous(H)), not(n_compiler_anonymous(T)),
    not(member(H,Rest)), not(member(T,Rest)),
    remove_component(H,V,V1), remove_component(T,V1,Remaining),!,
    gen_var(Remaining),
    write('Sinc_choice(th);'),nl,
    write('i = Jvariablep(arg1) ? Jderef_tail(arg1,th) : arg1;'),nl,
    write('if((i != NIL && Jlistp(i) ? ('),nl,
    gen_a_argument(H),write(' = Jcar(i), '),
    gen_a_argument(T),write(' = Jcdr(i), 1) : ('),nl,
    gen_a_argument(H),write(' = Jmakevariant(th), '),
    gen_a_argument(T),write(' = Jmakevariant(th),'),nl,
    write('Junify_pair(arg1,'),gen_a_argument(Pair),write(',th) == YES))'),
    gen_head_and(Rest),gen_head1(Rest,2),write(')'),nl.
gen_direct_checks(Checks,V) :-
    gen_var(V),
    write('Sinc_choice(th);'),nl,
    write('if('),gen_head1(Checks,1),write(')'),nl.

remove_component(X,V,R) :-
    append(Before,[X|After],V),!,
    append(Before,After,R).

% Skip assigned positions only in the generated head checks.
direct_args([],_,_,V,V,[]).
direct_args([X|Xs],Prev,N,V,R,[anoV|Checks]) :-
    n_compiler_variable(X),
    not(n_compiler_anonymous(X)),
    n_generate_variable([Prev,Xs],Others),
    not(member(X,Others)),
    remove_component(X,V,V1),!,
    gen_a_argument(X),write(' = arg'),write(N),write(';'),nl,
    N1 is N+1,
    direct_args(Xs,[X|Prev],N1,V1,R,Checks).
direct_args([X|Xs],Prev,N,V,R,[X|Checks]) :-
    N1 is N+1,
    direct_args(Xs,[X|Prev],N1,V,R,Checks).

% N is arity , M is Mth clause from 0.
% clause
gen_a_nondet_clause((Head :- Body),A,M,P,V) :-
    gen_nondet_head(Head,Body,V),write('{'),nl,
    gen_nondet_body(Body,A,M,Head,P,V),
    write('}'),nl,!.

% nondet predicate
gen_a_nondet_clause(P,A,M,_,V) :-
	n_property(P,predicate),
    gen_var(V),!,
    write('Sinc_choice(th);'),nl,
    gen_head(P),
    write('{'),nl,
    write('goto success;'),nl,
    write('}'),nl,!.

% varA,varB,...
gen_all_var([]).
gen_all_var([L|Ls]) :-
    n_atom_convert(L,L1),
	write(L1),
    write(','),
    gen_all_var(Ls).

% varA = Jmakevariant(th), varB = Jmakevariant(th);
gen_var([]).
gen_var([L|Ls]) :-
    n_atom_convert(L,L1),
    write(L1),
    write(' = Jmakevariant(th);'),nl,
    gen_var(Ls).

recursive_body(X,H) :-
    functor(X,P,A),
    functor(H,P,A).

next_cut(H,C,_) :-
    C > 0,
    invoke_error('multiple cuts ',H).
next_cut(_,C,C1) :-
    C1 is C+1.

% Deterministic and tail clauses bypass the nondeterministic generator.
check_cuts((X,Y),H,C) :- !,
    check_cuts(X,H,C,C1),
    check_cuts(Y,H,C1).
check_cuts((X;Y),H,C) :- !,
    check_cuts(X,H,C),
    check_cuts(Y,H,C).
check_cuts(X,H,C) :-
    check_cuts(X,H,C,_).

check_cuts(!,H,C,C1) :- !, next_cut(H,C,C1).
check_cuts(_,_,C,C).

% X=body A=arity Mth clause H=Head P=predname V=variant T=count nondet of before, C=cuts on the current path
% A leading comparison cannot bind variables. On failure the current goal
% already holds the next clause number. On success only the self-call remains.
inline_order_call(Test,Tail,H,Op,Num,L,R) :-
    recursive_body(Tail,H),
    n_property(Tail,predicate),
    n_property(Test,builtin),
    integer_order_op(Test,Op),
    Test =.. [Pred,L,R],
    n_compiler_variable(L), n_compiler_variable(R),
    n_findatom(Pred,builtin,Num).

gen_nondet_body((Test,!,Tail),A,_,H,P,_) :-
    inline_order_call(Test,Tail,H,Op,Num,L,R),!,
    write('const int lhs = Jderef('),gen_a_argument(L),write(',th);'),nl,
    write('const int rhs = Jderef('),gen_a_argument(R),write(',th);'),nl,
    gen_order_guard(Op,Num,loop),
    gen_committed_call(Tail,P,A).
gen_nondet_body(X,A,M,H,P,V) :-
    gen_nondet_body1(X,A,M,0,H,P,V,0,0).

% No choice precedes this cut inside the clause. Give the new goal the
% owner's enclosing retry link, as Scut would, but keep its own choices.
gen_committed_call(Tail,P,A) :-
    Tail =.. [_|Args],
    gen_nondet_body_argument(Args,[]),
    gen_committed_goal(P,A).

gen_committed_goal(P,A) :-
    n_atom_convert(P,P1),
    write('i = Smake_nondet(&&'),write(P1),write('_'),write(A),write(',0,th);'),nl,
    write('Ssave_arg(arglist,th);'),nl,
    write('proof_obj[i][FIRST_SCBM][th] = Sget_first(pc[th],th);'),nl,
    write('if(Sprotect(pc[th],th)) Sset_protect(i,th);'),nl,
    write('back = Sback(pc[th],th);'),nl,
    write('Srepair(back,th);'),nl,
    write('back = Scons(i,back,th);'),nl,
    write('Sconc(Sfront(pc[th],th),back,th);'),nl,
    write('pc[th] = back;'),nl,
    write('goto loop;'),nl.

% DCG actions can put a conjunction before the remaining goals.
gen_nondet_body1(((X,Y),Rest),A,M,N,H,P,V,T,C) :- !,
    gen_nondet_body1((X,Y,Rest),A,M,N,H,P,V,T,C).

gen_nondet_body1(end_of_body,A,M,N,H,P,V,T,C) :-
    gen_label([P,A,M,N,join]),
    write('front = Sfront(pc[th],th);'),nl,
    write('back = Sback(pc[th],th);'),nl,
    % Scons and Sconc set the new links. Only the old continuation needs repair.
    write('Srepair(back,th);'),nl,
    N1 is N-1,
    write('for(i='),write(N1),write(';i>=0;i--){'),
    write('if(Sprotect(pc[th],th)) Sset_protect(body[i][th],th);'),nl,
    write('back = Scons(body[i][th],back,th);}'),nl,
    write('Sconc(front,back,th);'),nl,
    write('pc[th] = back;'),nl,
    write('goto loop;'),nl.

% disjunction
gen_nondet_body1((X;Y),A,M,N,H,P,V,T,C) :-
    gen_nondet_body1(((X;Y),end_of_body),A,M,N,H,P,V,T,C).

gen_nondet_body1(((X;Y),Rest),A,M,N,H,P,V,T,C) :-
    gen_label([P,A,M,N,join]),
    gen_nondet_obj(P,A,M,N,T),
    write('proof_obj[op[th]][LABEL_SCBM][th] = pc[th];'),nl,
    gen_pack_pointer(V,0),
    N1 is N+1,
    write('goto '),gen_goto([P,A,M,N1,join]),
    gen_label([P,A,M,N]),
    gen_unpack_pointer(V,0),
    write('clause = Sget_choice(th);'),nl,
    write('if(clause == 0) Sset_state(th); else Srelease(th);'),nl,
    write('switch(clause){'),nl,
    write('case(0):'),nl,
    write('Sinc_choice(th);'),nl,
    gen_disj_body(X,A,M,N,H,P,V,0,C),
    write('case(1):'),nl,
    write('Sinc_choice(th);'),nl,
    N2 is N+100,
    gen_disj_body(Y,A,M,N2,H,P,V,0,C),
    write('default: goto allfail;'),nl,
    write('}'),nl,
    T1 is T+1,
    gen_nondet_body1(Rest,A,M,N1,H,P,V,T1,C).


% nondet predicate
gen_nondet_body1((X,Y),A,M,N,H,P,V,T,C) :-
    n_property(X,predicate),
    X =.. [Pred|Args],
    functor(X,_,Arity),
    (type(Pred,Arity,nondet);type(Pred,Arity,halt)),
    gen_label([P,A,M,N,join]),
    gen_nondet_body_argument(Args,V),
    gen_nondet_obj(P,A,M,N,T),
    gen_pack_pointer(V,0),
    N1 is N+1,
    T1 is T+1,
    write('goto '),gen_goto([P,A,M,N1,join]),
    gen_label([P,A,M,N]),
    gen_unpack_pointer(V,0),
    write('clause = Sget_choice(th);'),nl,
    write('arglist = Sget_arg(th);'),nl,
    write('goto '),gen_goto([Pred,Arity]),nl,
    gen_nondet_body1(Y,A,M,N1,H,P,V,T1,C).

% fail
gen_nondet_body1((fail,Y),A,M,N,H,P,V,T,C) :-
    gen_label([P,A,M,N,join]),
    gen_det_obj(P,A,M,N),
    N1 is N+1,
    write('goto '),gen_goto([P,A,M,N1,join]),
    gen_label([P,A,M,N]),
    write('goto failse;'),nl,
    gen_nondet_body1(Y,A,M,N1,H,P,V,T,C).

% Keep pc on the cut so success can retry the caller even at sequence end.
gen_nondet_body1((!,Y),A,M,N,H,P,V,T,C) :-
    next_cut(H,C,C1),
    gen_label([P,A,M,N,join]),
    gen_det_obj(P,A,M,N),
    write('proof_obj[op[th]][LABEL_SCBM][th] = pc[th];'),nl,
    N1 is N+1,
    write('goto '),gen_goto([P,A,M,N1,join]),
    gen_label([P,A,M,N]),
    gen_unpack_pointer(V,0),
    write('Scut(pc[th],th); goto success;'),nl,
    gen_nondet_body1(Y,A,M,N1,H,P,V,T,C1).


% call 
gen_nondet_body1((call(X),Y),A,M,N,H,P,V,T,C) :-
    gen_label([P,A,M,N,join]),
    gen_nondet_body_argument(X,V),
    gen_nondet_obj(P,A,M,N,T),
    gen_pack_pointer(V,0),
    N1 is N+1,
    write('goto '),gen_goto([P,A,M,N1,join]),
    gen_label([P,A,M,N]),
    gen_unpack_pointer(V,0),
    gen_call_dispatch,
    T1 is T+1,
    gen_nondet_body1(Y,A,M,N1,H,P,V,T1,C).

gen_call_dispatch :-
    write('proof_obj[Sentity(pc[th],th)][LABEL_SCBM][th] = pc[th];'),nl,
    write('goto scbm_meta_call;'),nl.

% Expand control goals on the current proof sequence so nested compiled
% predicates keep the caller's alternatives and bindings.
gen_meta_call :-
    write('scbm_meta_call:'),nl,
    write('if(Sget_choice(th) == 0) Sset_state(th); else Srelease(th);'),nl,
    write('callpred = Jderef(arglist,th);'),nl,
    write('if(Jget_pred(callpred)==AND || Jget_pred(callpred)==OR){'),nl,
    write('int both = Jget_pred(callpred)==AND;'),nl,
    write('if(Sget_choice(th) >= (both ? 1 : 2)) goto allfail;'),nl,
    write('front = Sfront(pc[th],th); back = Sback(pc[th],th);'),nl,
    write('body[0][th] = Smake_nondet(&&scbm_meta_call,0,th);'),nl,
    write('proof_obj[op[th]][LABEL_SCBM][th] = proof_obj[Sentity(pc[th],th)][LABEL_SCBM][th];'),nl,
    write('Ssave_arg(Sget_choice(th) ? Jcaddr(callpred) : Jcadr(callpred),th);'),nl,
    write('Sinc_choice(th);'),nl,
    write('if(both){'),nl,
    write('body[1][th] = Smake_nondet(&&scbm_meta_call,1,th);'),nl,
    write('proof_obj[op[th]][LABEL_SCBM][th] = proof_obj[Sentity(pc[th],th)][LABEL_SCBM][th];'),nl,
    write('Ssave_arg(Jcaddr(callpred),th);'),nl,
    write('back = Scons(body[1][th],back,th);}'),nl,
    write('pc[th] = Scons(body[0][th],back,th);'),nl,
    write('Sconc(front,pc[th],th); goto loop;}'),nl,
    write('if(callpred==CUT){Scut(pc[th],th); goto success;}'),nl,
    write('callprop = Jget_prop(callpred);'),nl,
    write('switch(callprop){'),nl,
    write('case(NONDET):'),nl,
    write('call_flag[th] = 1;'),nl,
    write('pc[th] = Jcallsubr(Jget_pred(callpred),Jget_arg(callpred),NIL,th);'),nl,
    write('call_flag[th] = 0;'),nl,
    write('goto loop;'),nl,
    write('case(BUILTIN):'),nl,
    write('case(DET):'),nl,
    write('case(TAIL):'),nl,
    write('if(Sget_choice(th) != 0) goto allfail;'),nl,
    write('Sinc_choice(th);'),nl,
    write('if(Jcallsubr(Jget_pred(callpred),Jget_arg(callpred),NIL,th)==YES) goto success;'),nl,
    write('goto allfail;'),nl,
    write('case(DYN):'),nl,
    write('arglist = Jget_arg(callpred);'),nl,
    write('dyn_pred = Jclause_with_arity(Jget_pred(callpred),Jlength(arglist));'),nl,
    write('for(i=Sget_choice(th); i>0 && dyn_pred!=NIL; --i) dyn_pred=Jcdr(dyn_pred);'),nl,
    write('while(dyn_pred != NIL){'),nl,
    write('Sinc_choice(th);'),nl,
    write('if(Junify(arglist,Jget_arg(Jcar(dyn_pred)),th) == YES) goto success;'),nl,
    write('Srelease(th);'),nl,
    write('dyn_pred = Jcdr(dyn_pred);'),nl,
    write('arglist = Jget_arg(Jderef(Sget_arg(th),th));'),nl,
    write('}'),nl,
    write('default: goto allfail;'),nl,
    write('}'),nl.


% builtin
gen_nondet_body1((X,Y),A,M,N,H,P,V,T,C) :-
    n_property(X,builtin),
    X =.. [Pred|Args],
    gen_label([P,A,M,N,join]),
    gen_nondet_body_argument(Args,V),
    gen_det_obj(P,A,M,N),
    gen_pack_pointer(V,0),
    N1 is N+1,
    write('goto '),gen_goto([P,A,M,N1,join]),
    gen_label([P,A,M,N]),
    gen_unpack_pointer(V,0),
    write('arglist = Sget_arg(th);'),nl,
    n_findatom(Pred,builtin,Num),
    write('subr_number = '),write(Num),write(';'),nl,
    gen_nondet_builtin_call(X),
    gen_nondet_body1(Y,A,M,N1,H,P,V,T,C).

% det tail
gen_nondet_body1((X,Y),A,M,N,H,P,V,T,C) :-
    functor(X,Pred,Arity),
    (type(Pred,Arity,det);type(Pred,Arity,tail)),
    X =.. [Pred|Args],
    gen_label([P,A,M,N,join]),
    gen_nondet_body_argument(Args,V),
    gen_det_obj(P,A,M,N),
    gen_pack_pointer(V,0),
    N1 is N+1,
    write('goto '),gen_goto([P,A,M,N1,join]),
    gen_label([P,A,M,N]),
    gen_unpack_pointer(V,0),
    write('arglist = Sget_arg(th);'),nl,
    write('subr_number = Jmakecomp("'),write(Pred),write('");'),nl,
    write('if(Jcallsubr(subr_number,Jderef(arglist,th),NIL,th) == YES)'),nl,
    write('goto success;'),nl,
    write('else goto failse;'),nl,
    gen_nondet_body1(Y,A,M,N1,H,P,V,T,C).


% dyn dynamic
gen_nondet_body1((X,Y),A,M,N,H,P,V,T,C) :-
    functor(X,Pred,Arity),
    % Declared predicates without initial clauses have no type/3 entry.
    n_dynamic_predicate(Pred),
    X =.. [Pred|Args],
    gen_label([P,A,M,N,join]),
    % Match the argument cells in the dynamic fact's cdr.
    write('arglist = '),gen_argument(Args),write(';'),nl,
    gen_nondet_obj(P,A,M,N,T),
    gen_pack_pointer(V,0),
    N1 is N+1,
    write('goto '),gen_goto([P,A,M,N1,join]),
    gen_label([P,A,M,N]),
    gen_unpack_pointer(V,0),
    write('arglist = Sget_arg(th);'),nl,
    write('if(Sget_choice(th) == 0) Sset_state(th);'),nl,
    write('dyn_pred = Jclause_with_arity(Jmakepred("'),write(Pred),write('"),'),write(Arity),write(');'),nl,
    gen_label([P,A,M,N,backtrack]),
    write('Srelease(th);'),nl,
    write('Sinc_choice(th);'),nl,
    write('if(Jlength(dyn_pred) < Sget_choice(th))'),nl,
    write('goto allfail;'),nl,
    write('if(Junify(arglist,Jcdr(Jnth(dyn_pred,Sget_choice(th))),th) == YES)'),nl,
    write('goto success;'),nl,
    write('goto '),gen_goto([P,A,M,N,backtrack]),
    gen_nondet_body1(Y,A,M,N1,H,P,V,T,C).

gen_nondet_body1((X,Y),A,M,N,H,P,V,T,C) :-
    invoke_error('undefined predicate ',X).

gen_nondet_body1(X,A,M,N,H,P,V,T,C) :-
    gen_nondet_body1((X,end_of_body),A,M,N,H,P,V,T,C).

gen_label([P|Xs]) :-
    n_atom_convert(P,P1),
    gen_label_raw([P1|Xs]).

gen_label_raw([X]) :-
    write(X),write(':'),nl.
gen_label_raw([X|Xs]) :-
    write(X),write('_'),
    gen_label_raw(Xs).

gen_goto([P|Xs]) :-
    n_atom_convert(P,P1),
    gen_goto_raw([P1|Xs]).

gen_goto_raw([X]) :-
    write(X),write(';'),nl.
gen_goto_raw([X|Xs]) :-
    write(X),write('_'),
    gen_goto_raw(Xs).

% Signed tagged integers retain their order: negatives are unchanged,
% nonnegatives have INT_FLAG added. Other terms need arithmetic evaluation.
gen_nondet_builtin_call(X) :-
    integer_order_op(X,Op),!,
    write('{'),nl,
    write('const int lhs = Jderef(Jcar(arglist),th);'),nl,
    write('const int rhs = Jderef(Jcadr(arglist),th);'),nl,
    gen_order_guard(Op,subr_number,failse),
    write('goto success;'),nl,
    write('}'),nl.
gen_nondet_builtin_call(_) :-
    write('if(Jcallsubr(subr_number,Jderef(arglist,th),NIL,th) == YES){'),nl,
    write('goto success;}'),nl,
    write('else goto failse;'),nl.

% A failed inline guard retries its owner. A separate goal backtracks first.
gen_order_guard(Op,Num,Failure) :-
    write('if ((lhs < 0 || lhs >= INT_FLAG) && (rhs < 0 || rhs >= INT_FLAG)) {'),nl,
    write('Jinc_proof(th);'),nl,
    write('if (!(lhs '),write(Op),write(' rhs)) goto '),write(Failure),write(';'),nl,
    write('} else if (Jcallsubr('),write(Num),
    write(',Jwlistcons(lhs,Jwlistcons(rhs,NIL,th),th),NIL,th) != YES) goto '),
    write(Failure),write(';'),nl.

integer_order_op(_ < _, '<').
integer_order_op(_ > _, '>').
integer_order_op(_ =< _, '<=').
integer_order_op(_ >= _, '>=').

gen_nondet_body_argument(Args,Vars) :-
    write('arglist = '),gen_a_argument(Args),write(';'),nl.


gen_pack_pointer([],_).
gen_pack_pointer([L|Ls],N) :-
    n_atom_convert(L,L1),
    write('proof_obj[op[th]]['),write(N),write('][th] = '),
    write(L1),write(';'),nl,
    N1 is N+1,
    gen_pack_pointer(Ls,N1).


gen_unpack_pointer([],_).
gen_unpack_pointer([L|Ls],N) :-
    n_atom_convert(L,L1),
    write(L1),
    write('= proof_obj[Sentity(pc[th],th)]['),
    write(N),write('][th];'),nl,
    N1 is N+1,
    gen_unpack_pointer(Ls,N1).


   
gen_nondet_init(P,A) :-
    write('pc[th] = Scons(Smake_nondet(&&'),
    write(P),write('_'),write(A),
    write(',-1,th),NIL,th);'),nl,
    write('Ssave_arg(arglist,th);'),nl.

gen_nondet_call(P,A) :-
    write('i = pc[th] = Sreplace(pc[th],Smake_nondet(&&'),
    write(P),write('_'),write(A),
    write(',-1,th),th);'),nl,
    write('Ssave_arg(arglist,th);'),nl,
    write('return(i);'),nl.

gen_nondet_obj(P,A,M,N,T) :-
    n_atom_convert(P,P1),
    write('body['),write(N),write('][th] = Smake_nondet(&&'),
    write(P1),write('_'),write(A),write('_'),write(M),write('_'),write(N),
    write(','),write(N),write(',th);'),nl,
    write('Ssave_arg(arglist,th);'),nl,
    gen_set_protect(N,T).

gen_set_protect(N,T) :-
    T > 0,
    !,
    gen_set_protect(N).
gen_set_protect(_,_).

gen_set_protect(N) :-
    write('Sset_protect(body['),write(N),write(('][th],th);')),nl.


gen_det_obj(P,A,M,N) :-
    n_atom_convert(P,P1),
    write('body['),write(N),write('][th] = Smake_det(&&'),
    write(P1),write('_'),write(A),write('_'),write(M),write('_'),write(N),
    write(','),write(N),write(',th);'),nl,
    write('Ssave_arg(arglist,th);'),nl.

%--------disjunction---------------------------------------

gen_disj_obj(P,A,M,N) :-
    n_atom_convert(P,P1),
    write('body1['),write(N),write('][th] = Smake_nondet(&&'),
    write(P1),write('_'),write(A),write('_'),write(M),write('_'),write(N),
    write(','),write(N),write(',th);'),nl,
    write('Ssave_arg(arglist,th);'),nl.


gen_disj_nondet_obj(P,A,M,N,D) :-
    n_atom_convert(P,P1),
    write('body1['),write(D),write('][th] = Smake_nondet(&&'),
    write(P1),write('_'),write(A),write('_'),write(M),write('_'),write(N),write('_'),write(D),
    write(','),write(D),write(',th);'),nl,
    write('Ssave_arg(arglist,th);'),nl.


gen_disj_det_obj(P,A,M,N,D) :-
    n_atom_convert(P,P1),
    write('body1['),write(D),write('][th] = Smake_det(&&'),
    write(P1),write('_'),write(A),write('_'),write(M),write('_'),write(N),write('_'),write(D),
    write(','),write(D),write(',th);'),nl,
    write('Ssave_arg(arglist,th);'),nl.



% DCG actions can put a conjunction before the remaining goals.
gen_disj_body(((X,Y),Rest),A,M,N,H,P,V,D,C) :- !,
    gen_disj_body((X,Y,Rest),A,M,N,H,P,V,D,C).

gen_disj_body(end_of_body,A,M,N,H,P,V,D,C) :-
    gen_label([P,A,M,N,D,join]),
    write('front = Sfront(pc[th],th);'),nl,
    write('back = Sback(pc[th],th);'),nl,
    D1 is D-1,
    write('for(i='),write(D1),write(';i>=0;i--)'),
    write('back = Scons(body1[i][th],back,th);'),nl,
    write('Sconc(front,back,th);'),nl,
    write('pc[th] = back;'),nl,
    write('goto loop;'),nl.

% nondet predicate
gen_disj_body((X,Y),A,M,N,H,P,V,D,C) :-
    n_property(X,predicate),
    X =.. [Pred|Args],
    functor(X,_,Arity),
    (type(Pred,Arity,nondet);type(Pred,Arity,halt)),
    gen_label([P,A,M,N,D,join]),
    gen_nondet_body_argument(Args,V),
    gen_disj_nondet_obj(P,A,M,N,D),
    gen_pack_pointer(V,0),
    D1 is D+1,
    write('goto '),gen_goto([P,A,M,N,D1,join]),
    gen_label([P,A,M,N,D]),
    gen_unpack_pointer(V,0),
    write('clause = Sget_choice(th);'),nl,
    write('arglist = Sget_arg(th);'),nl,
    write('goto '),gen_goto([Pred,Arity]),nl,
    gen_disj_body(Y,A,M,N,H,P,V,D1,C).

% fail
gen_disj_body((fail,Y),A,M,N,H,P,V,D,C) :-
    gen_label([P,A,M,N,D,join]),
    gen_disj_det_obj(P,A,M,N,D),
    D1 is D+1,
    write('goto '),gen_goto([P,A,M,N,D1,join]),
    gen_label([P,A,M,N,D]),
    write('goto failse;'),nl,
    gen_disj_body(Y,A,M,N,H,P,V,D1,C).

% cut
gen_disj_body((!,Y),A,M,N,H,P,V,D,C) :-
    next_cut(H,C,C1),
    gen_label([P,A,M,N,D,join]),
    gen_disj_det_obj(P,A,M,N,D),
    write('proof_obj[op[th]][LABEL_SCBM][th] = proof_obj[Sentity(pc[th],th)][LABEL_SCBM][th];'),nl,
    D1 is D+1,
    write('goto '),gen_goto([P,A,M,N,D1,join]),
    gen_label([P,A,M,N,D]),
    gen_unpack_pointer(V,0),
    write('Scut(pc[th],th); goto success;'),nl,
    gen_disj_body(Y,A,M,N,H,P,V,D1,C1).


% call  
gen_disj_body((call(X),Y),A,M,N,H,P,V,D,C) :-
    gen_label([P,A,M,N,D,join]),
    gen_nondet_body_argument(X,V),
    gen_disj_nondet_obj(P,A,M,N,D),
    gen_pack_pointer(V,0),
    D1 is D+1,
    write('goto '),gen_goto([P,A,M,N,D1,join]),
    gen_label([P,A,M,N,D]),
    gen_unpack_pointer(V,0),
    gen_call_dispatch,
    gen_disj_body(Y,A,M,N,H,P,V,D1,C).



% builtin
gen_disj_body((X,Y),A,M,N,H,P,V,D,C) :-
    n_property(X,builtin),
    X =.. [Pred|Args],
    gen_label([P,A,M,N,D,join]),
    gen_nondet_body_argument(Args,V),
    gen_disj_det_obj(P,A,M,N,D),
    gen_pack_pointer(V,0),
    D1 is D+1,
    write('goto '),gen_goto([P,A,M,N,D1,join]),
    gen_label([P,A,M,N,D]),
    gen_unpack_pointer(V,0),
    n_findatom(Pred,builtin,Num),
    write('subr_number = '),write(Num),write(';'),nl,
    write('if(Jcallsubr(subr_number,Jderef(arglist,th),NIL,th) == YES){'),nl,
    write('goto success;}'),nl,
    write('else goto failse;'),nl,
    gen_disj_body(Y,A,M,N,H,P,V,D1,C).

% det tail
gen_disj_body((X,Y),A,M,N,H,P,V,D,C) :-
    functor(X,Pred,Arity),
    (type(Pred,Arity,det);type(Pred,Arity,tail)),
    X =.. [Pred|Args],
    gen_label([P,A,M,N,D,join]),
    gen_nondet_body_argument(Args,V),
    gen_disj_det_obj(P,A,M,N,D),
    gen_pack_pointer(V,0),
    D1 is D+1,
    write('goto '),gen_goto([P,A,M,N,D1,join]),
    gen_label([P,A,M,N,D]),
    gen_unpack_pointer(V,0),
    n_findatom(Pred,builtin,Num),
    write('subr_number = Jmakecomp("'),write(Pred),write('");'),nl,
    write('if(Jcallsubr(subr_number,Jderef(arglist,th),NIL,th) == YES)'),nl,
    write('goto success;'),nl,
    write('else goto failse;'),nl,
    gen_disj_body(Y,A,M,N,H,P,V,D1,C).


gen_disj_body((X,_),_,_,_,_,_,_,_,_) :-
    invoke_error('undefined predicate ',X).

gen_disj_body(X,A,M,N,H,P,V,D,C) :-
    gen_disj_body((X,end_of_body),A,M,N,H,P,V,D,C).



%---------------det determinant predicate-------------------
gen_det_pred(P) :-
	atom_concat('compiling ',P,M),
    write(user_output,M),
	write('static int c_'),
    n_atom_convert(P,P1),
    write(P1),
    write('(int arglist, int rest, int th){'),nl,
    gen_var_declare(P),
    write('Sinc_proof(th);'),nl,
    write('n = Jarity_count(arglist);'),nl,
    write('save1 = Jget_wp(th);'),nl,
    write('save2 = Jget_sp(th);'),nl,
    write('save3 = Jget_ac(th);'),nl,
    n_arity_count(P,L),
    gen_det_pred1(P,L),
    write('}'),nl.

gen_det_pred1(P,[]).
gen_det_pred1(P,[A|As]) :-
    write(user_output,$/$),write(user_output,A),
    write(user_output,' '),write(user_output,det),nl(user_output),
	gen_det_arity(P,A),
    gen_det_pred1(P,As).

gen_det_arity(P,A) :-
	write('if(n == '),write(A),write('){'),nl,
    gen_det_clause(P,A),
    write('return(NO);}'),nl,!.

gen_det_clause(P,A) :-
    gen_var_assign(1,A),
	n_clause_with_arity(P,A,C),
    gen_det_clause1(C,A,0).

gen_det_clause1([],_,_).
gen_det_clause1([C|Cs],A,M) :-
	n_variable_convert(C,X),
    n_generate_variable(X,V),
    gen_var(V),
    gen_var_assign(1,A),
    gen_a_det_clause(X,A,M),
    M1 is M+1,
    gen_det_clause1(Cs,A,M1).


gen_a_det_clause((Head :- Body),A,M) :-
    check_cuts(Body,Head,0),
	gen_head(Head),
    gen_det_body(Body).

gen_a_det_clause(P,_,M) :-
	n_property(P,predicate),
    functor(P,_,0),
    write('if(rest!=NIL){'),nl,
    write('return(Jprove_all(rest,Jget_sp(th),th));'),nl,
    write('else return(YES);}'),nl.


/*
generate evauation code
e.g.  X is 1+2.  X == 3*4.
*/
eval_form([]) :-
	write('NIL').
eval_form([X]) :-
	write('Jmakeconst("'),
    write(X),
    write('")').
eval_form(pi) :-
	write('Jmakestrflt("3.14159265358979")').
eval_form(random) :-
	write('Jrandom(th)').    
eval_form(X) :-
	n_bignum(X),
    write('Jmakebig("'),
    write(X),
    write('")').
eval_form(X) :-
	n_longnum(X),
    write('Jmakestrlong("'),
    write(X),
    write('")').
eval_form(X) :-
	integer(X),
    X >= 0,
    X1 is X+1073741824,
    write(X1).
eval_form(X) :-
	integer(X),
    X < 0,
    write(X).
eval_form(X) :-
	float(X),
    write('Jmakestrflt("'),
    write(X),
    write('")').
eval_form(X) :-
	atom(X),
    n_compiler_variable(X),
    n_atom_convert(X,X1),
    write('Jderef('),
    write(X1),
    write(','),
    write(th),
    write(')').
eval_form(X) :-
	atom(X),
    write('Jmakeconst("'),
    write(X),
    write('")').
eval_form(X) :-
    list(X),
    gen_a_argument(X).
eval_form(-X) :-
	write('Jminus('),
    eval_form(0),
    write(','),
    eval_form(X),
    write(',th)').
eval_form(X + Y) :-
	write('Jplus('),
    eval_form(X),
    write(','),
    eval_form(Y),
    write(',th)').
eval_form(X - Y) :-
	write('Jminus('),
    eval_form(X),
    write(','),
    eval_form(Y),
    write(',th)').
eval_form(X * Y) :-
	write('Jmult('),
    eval_form(X),
    write(','),
    eval_form(Y),
    write(',th)').
eval_form(X / Y) :-
	write('Jdivide('),
    eval_form(X),
    write(','),
    eval_form(Y),
    write(',th)').
eval_form(X//Y) :-
	write('Jdiv('),
    eval_form(X),
    write(','),
    eval_form(Y),
    write(',th)').
eval_form(X div Y) :-
	write('Jdiv('),
    eval_form(X),
    write(','),
    eval_form(Y),
    write(',th)').
eval_form(X ^ Y) :-
	write('Jexpt('),
    eval_form(X),
    write(','),
    eval_form(Y),
    write(',th)').
eval_form(X mod Y) :-
	write('Jmod('),
    eval_form(X),
    write(','),
    eval_form(Y),
    write(',th)').
eval_form(sqrt(X)) :-
	write('Jsqrt('),
    eval_form(X),
    write(',th)').
eval_form(sin(X)) :-
	write('Jsin('),
    eval_form(X),
    write(',th)').
eval_form(asin(X)) :-
	write('Jasin('),
    eval_form(X),
    write(',th)').
eval_form(cos(X)) :-
	write('Jcos('),
    eval_form(X),
    write(',th)').
eval_form(acos(X)) :-
	write('Jacos('),
    eval_form(X),
    write(',th)').
eval_form(tan(X)) :-
	write('Jtan('),
    eval_form(X),
    write(',th)').
eval_form(atan(X)) :-
	write('Jatan('),
    eval_form(X),
    write(',th)').
eval_form(exp(X)) :-
	write('Jexp('),
    eval_form(X),
    write(',th)').
eval_form(log(X)) :-
	write('Jlog('),
    eval_form(X),
    write(',th)').
eval_form(ln(X)) :-
	write('Jln('),
    eval_form(X),
    write(',th)').
eval_form(integer(X)) :-
	write('Jinteger('),
    eval_form(X),
    write(',th)').
eval_form(abs(X)) :-
	write('Jabs('),
    eval_form(X),
    write(',th)').
eval_form(X << Y) :-
	write('Jleftshift('),
    eval_form(X),
    write(','),
    eval_form(Y),
    write(',th)').
eval_form(X >> Y) :-
	write('Jrightshift('),
    eval_form(X),
    write(','),
    eval_form(Y),
    write(',th)').
eval_form(X xor Y) :-
	write('Jxor('),
    eval_form(X),
    write(','),
    eval_form(Y),
    write(',th)').
eval_form(X /\ Y) :-
	write('Jlogicaland('),
    eval_form(X),
    write(','),
    eval_form(Y),
    write(',th)').
eval_form(X \/ Y) :-
	write('Jlogicalor('),
    eval_form(X),
    write(','),
    eval_form(Y),
    write(',th)').
eval_form(\ X) :-
	write('Jcomplement('),
    eval_form(X),
    write(',th)').
eval_form(randi(X)) :-
	write('Jrandi('),
    eval_form(X),
    write(',th)').
eval_form(round(X,Y)) :-
	  write('Jround('),
    eval_form(X),
    write(','),
    eval_form(Y),
    write(',th)').


/*
generate evauation code
e.g.  X is 1+2.  X == 3*4.
*/
gen_form([]) :-
	write('NIL').
gen_form([X]) :-
	write('Jmakeconst("'),
    write(X),
    write('")').
gen_form(pi) :-
	write('Jmakestrflt("3.14159265358979")').
gen_form(random) :-
	write('Jrandom(th)').    
gen_form(X) :-
	n_bignum(X),
    write('Jmakebig("'),
    write(X),
    write('")').
gen_form(X) :-
	n_longnum(X),
    write('Jmakestrlong("'),
    write(X),
    write('")').
gen_form(X) :-
	integer(X),
    X >= 0,
    X1 is X+1073741824,
    write(X1).
gen_form(X) :-
	integer(X),
    X < 0,
    write(X).
gen_form(X) :-
	float(X),
    write('Jmakestrflt("'),
    write(X),
    write('")').
gen_form(X) :-
	atom(X),
    n_compiler_variable(X),
    n_atom_convert(X,X1),
    write(X1).
gen_form(X) :-
	atom(X),
    write('Jmakeconst("'),
    write(X),
    write('")').
gen_form(X) :-
    list(X),
    gen_a_argument(X).
gen_form(-X) :-
	write('Jwlist2(Jmakeope("-"),'),
    gen_form(X),
    write(',th)').
gen_form(X + Y) :-
	write('Jwlist3(Jmakeope("+"),'),
    gen_form(X),
    write(','),
    gen_form(Y),
    write(',th)').
gen_form(X - Y) :-
	write('Jwlist3(Jmakeope("-"),'),
    gen_form(X),
    write(','),
    gen_form(Y),
    write(',th)').
gen_form(X * Y) :-
	write('Jwlist3(Jmakeope("*"),'),
    gen_form(X),
    write(','),
    gen_form(Y),
    write(',th)').
gen_form(X / Y) :-
	write('Jwlist3(Jmakeope("/"),'),
    gen_form(X),
    write(','),
    gen_form(Y),
    write(',th)').
gen_form(X//Y) :-
	write('Jwlist3(Jmakeope("//"),'),
    gen_form(X),
    write(','),
    gen_form(Y),
    write(',th)').
gen_form(X div Y) :-
	write('Jwlist3(Jmakeope("div"),'),
    gen_form(X),
    write(','),
    gen_form(Y),
    write(',th)').
gen_form(X ^ Y) :-
	write('Jwlist3(Jmakeope("^"),'),
    gen_form(X),
    write(','),
    gen_form(Y),
    write(',th)').
gen_form(X mod Y) :-
	write('Jwlist3(Jmakeope("mod"),'),
    gen_form(X),
    write(','),
    gen_form(Y),
    write(',th)').
gen_form(sqrt(X)) :-
	write('Jwlist2(Jmakefun("sqrt"),'),
    gen_form(X),
    write(',th)').
gen_form(sin(X)) :-
	write('Jwlist2(Jmakefun("sin"),'),
    gen_form(X),
    write(',th)').
gen_form(asin(X)) :-
	write('Jwlist2(Jmakefun("asin"),'),
    gen_form(X),
    write(',th)').
gen_form(cos(X)) :-
	write('Jwlist2(Jmakefun("cos),'),
    gen_form(X),
    write(',th)').
gen_form(acos(X)) :-
	write('Jwlist2(Jmakefun("acos"),'),
    gen_form(X),
    write(',th)').
gen_form(tan(X)) :-
	write('Jwlist2(Jmakefun("tan"),'),
    gen_form(X),
    write(',th)').
gen_form(atan(X)) :-
	write('Jwlist2(Jmakefun("atan"),'),
    gen_form(X),
    write(',th)').
gen_form(exp(X)) :-
	write('Jwlist2(Jmakefun("exp"),'),
    gen_form(X),
    write(',th)').
gen_form(log(X)) :-
	write('Jwlist2(Jmakefun("log"),',),
    gen_form(X),
    write(',th)').
gen_form(ln(X)) :-
	write('Jwlist2(Jmakefun("ln"),'),
    gen_form(X),
    write(',th)').
gen_form(integer(X)) :-
	write('Jwlist2(Jmakesys("integer"),'),
    gen_form(X),
    write(',th)').
gen_form(abs(X)) :-
	write('Jwlist2(Jmakefun("abs"),'),
    gen_form(X),
    write(',th)').
gen_form(X << Y) :-
	write('Jwlist3(Jmakeope("<<"),'),
    gen_form(X),
    write(','),
    gen_form(Y),
    write(',th)').
gen_form(X >> Y) :-
	write('Jwlist3(Jmakeope(">>"),'),
    gen_form(X),
    write(','),
    gen_form(Y),
    write(',th)').
gen_form(X xor Y) :-
	write('Jwlist3(Jmakeope("xor"),'),
    gen_form(X),
    write(','),
    gen_form(Y),
    write(',th)').
gen_form(X /\ Y) :-
	write('Jwlist3(Jmakeope("/\\"),'),
    gen_form(X),
    write(','),
    gen_form(Y),
    write(',th)').
gen_form(X \/ Y) :-
	write('Jwlist3(Jmakeope("\\/"),'),
    gen_form(X),
    write(','),
    gen_form(Y),
    write(',th)').
gen_form(\ X) :-
	write('Jwlist2(Jmakeope("\"),'),
    gen_form(X),
    write(',th)').
gen_form(randi(X)) :-
	write('Jwlist2(Jmakefun("randi"),'),
    gen_form(X),
    write(',th)').
gen_form(round(X,Y)) :-
	write('Jwlist3(Jmakefun("round"),'),
    gen_form(X),
    write(','),
    gen_form(Y),
    write(',th)').



/*
generate arguments for pred ope fun.
arguments are provided by list.
e.g. [3,14,A,foo(2)]
*/
gen_argument([]) :-
    write('NIL').
gen_argument([X|Xs]) :-
	write('Jwcons('),
    gen_a_argument(X),
    write(','),
    gen_argument(Xs),
    write(',th)').
/*
generate one argument
there are all type of prolog object
*/
gen_a_argument([]) :-
	write('NIL').
gen_a_argument(X) :-
    n_compiler_anonymous(X),
    write('Jmakevariant(th)').
gen_a_argument(X) :-
	n_compiler_variable(X),
    n_atom_convert(X,X1),
    write(X1).
gen_a_argument(pi) :-
	write('Jmakestrflt("3.14159265358979")').
gen_a_argument(X) :-
	n_bignum(X),
    write('Jmakebig("'),
    write(X),
    write('")').
gen_a_argument(X) :-
	n_longnum(X),
    write('Jmakestrlong("'),
    write(X),
    write('")').
gen_a_argument(X) :-
	integer(X),
    X >= 0,
    X1 is X+1073741824,
    write(X1).
gen_a_argument(X) :-
	integer(X),
    X < 0,
    write(X).
gen_a_argument(X) :-
	float(X),
    write('Jmakestrflt("'),
    write(X),
    write('")').
gen_a_argument(X) :-
	string(X),
    write('Jmakestr("'),
    write(X),
    write('")').
gen_a_argument(X) :-
    n_defined_predicate(X),
    functor(X,Y,0),
    n_dynamic_predicate(Y),
    write('Jmakepred("'),
    write(Y),
    write('")').
gen_a_argument(X) :-
    n_defined_predicate(X),
    functor(X,Y,0),
    n_imported_predicate(Y),
    write('Jmakepred("'),
    write(Y),
    write('")').
gen_a_argument(X) :-
    n_defined_predicate(X),
    functor(X,Y,0),
    write('Jmakecomp("'),
    write(Y),
    write('")').
gen_a_argument(X) :-
    n_defined_predicate(X),
    X =.. [Y|Z],
    n_dynamic_predicate(Y),
    write('Jwcons(Jmakepred("'),
    write(Y),
    write('"),'),
    gen_argument(Z),
    write(',th)').
gen_a_argument(X) :-
    n_defined_predicate(X),
    X =.. [Y|Z],
    n_imported_predicate(Y),
    write('Jwcons(Jmakepred("'),
    write(Y),
    write('"),'),
    gen_argument(Z),
    write(',th)').
gen_a_argument(X) :-
    n_defined_predicate(X),
    X =.. [Y|Z],
    write('Jwcons(Jmakecomp("'),
    write(Y),
    write('"),'),
    gen_argument(Z),
    write(',th)').
gen_a_argument(X) :-
    n_property(X,predicate),
    functor(X,Y,0),
    write('Jmakepred("'),
    write(Y),
    write('")').
gen_a_argument(X) :-
    n_property(X,predicate),
    X =.. [Y|Z],
    write('Jwcons(Jmakepred("'),
    write(Y),
    write('"),'),
    gen_argument(Z),
    write(',th)').
gen_a_argument(X) :-
    n_property(X,builtin),
    functor(X,Y,0),
    n_findatom(Y,builtin,A),
    write(A).
gen_a_argument(X) :-
    n_property(X,builtin),
    X =.. [Y|Z],
    n_findatom(Y,builtin,A),
	write('Jwcons('),
    write(A),
    write(','),
    gen_argument(Z),
    write(',th)').
gen_a_argument(X) :-
    n_property(X,compiled),
    functor(X,Y,0),
    n_findatom(Y,compiled,A),
    write(A).
gen_a_argument(X) :-
    n_property(X,compiled),
    X =.. [Y|Z],
    n_findatom(Y,compiled,A),
    write('Jwcons('),
    write(A),
    write(','),
    gen_argument(Z),
    write(',th)').
gen_a_argument(X) :-
    n_property(X,operation),
    functor(X,Y,0),
    n_findatom(Y,operator,A),
    write(A).
gen_a_argument(X) :-
    n_property(X,operation),
    X =.. [Y|Z],
    n_findatom(Y,operator,A),
	write('Jwcons('),
    write(A),
    write(','),
    gen_argument(Z),
    write(',th)').
%predicate indicator  e.g. foo/1
gen_a_argument(A/B) :-
    atom(A),
    integer(B),
    write('Jwlist3(Jmakefun("/"),Jmakepred("'),
    write(A),
    write('"),'),
    gen_a_argument(B),
    write(',th)').
gen_a_argument(X) :-
    n_property(X,function),
    functor(X,F,0),
    write('Jmakefun("'),
    write(F),
    write('")').
gen_a_argument(X) :-
    n_property(X,function),
    X =.. [F|Z],
	write('Jwcons(Jmakefun("'),
    write(F),
    write('"),'),
    gen_argument(Z),
    write(',th)').
gen_a_argument(X) :-
    n_defined_userop(X),
    X =.. [Y|Z],
    write('Jwcons(Jmakecomp("'),
    write(Y),
    write('"),'),
    gen_argument(Z),
    write(',th)').
gen_a_argument(X) :-
    n_property(X,userop),
    functor(X,_,0),
    write('Jmakeuser("'),
    write(X),
    write('")').
gen_a_argument(X) :-
    n_property(X,userop),
    X =.. [Y|Z],
	write('Jwcons(Jmakeuser("'),
    write(Y),
    write('"),'),
    gen_argument(Z),
    write(',th)').
gen_a_argument(X) :-
	atom(X),
    write('Jmakeconst("'),
    write(X),
    write('")').
gen_a_argument(X) :-
	list(X),
    gen_argument_list(X).
gen_a_argument(X) :-
    invoke_error('illegal argument ',X).

gen_argument_list([X|Xs]) :-
	write('Jwlistcons('),
    gen_a_argument(X),
    write(','),
    gen_a_argument(Xs),
    write(','),
    write(th),
    write(')').

/*----------------------tail TCO--------------------------------------
generate predicate for not tail recursive
static int c_<name>(int arglist, int rest){
int varX,varY,...
save2 = Jget_sp(th);
save3 = Jget_ac(th);
if(n == N){
    ...main code...
}
return(NO);
}

*/

gen_tail_pred(P) :-
	atom_concat('compiling ',P,M),
    write(user_output,M),
    n_atom_convert(P,P1),
	write('static int c_'),write(P1),write('(int arglist, int rest, int th){'),nl,
    gen_var_declare(P),
    write('save1 = Jget_wp(th);'),nl,
    write('save2 = Jget_sp(th);'),nl,
    write('save3 = Jget_ac(th);'),nl,
    write('Sinc_proof(th);'),nl,
    write('n = Jarity_count(arglist);'),nl,
    n_arity_count(P,L),
    gen_tail_pred1(P,L),
    write('return(NO);'),nl,
    write('}'),nl.

gen_tail_pred1(P,[]).
gen_tail_pred1(P,[A|As]) :-
    write(user_output,$/$),write(user_output,A),
    write(user_output,' '),write(user_output,tail),nl(user_output),
	gen_tail_arity(P,A),
    gen_tail_pred1(P,As).

gen_tail_arity(P,A) :-
	write('if(n == '),write(A),write('){'),nl,
    gen_tail_clause(P,A),
    write('Junbind(save2,th);'),nl,
    write('Jset_ac(save3,th);'),nl,
    write('Jset_wp(save1,th);'),nl,
    write('return(NO);}'),nl,!.

gen_tail_clause(P,A) :-
    gen_var_assign(1,A),
    write('int loop_sp,loop_ac,loop_wp;'),nl,
    write(loop),write(A),write(':'),nl,
    write('loop_sp = Jget_sp(th);'),nl,
    write('loop_ac = Jget_ac(th);'),nl,
    write('loop_wp = Jget_wp(th);'),nl,
	n_clause_with_arity(P,A,C),
    gen_tail_clause1(C,A,0).

gen_tail_clause1([],_,_).
gen_tail_clause1([C|Cs],A,M) :-
	n_variable_convert(C,X),
    n_generate_variable(X,V),
    gen_var(V),
    gen_a_tail_clause(X,A,M),!,
    % Undo partial unification before trying the next clause.
    write('Junbind(loop_sp,th);'),nl,
    write('Jset_ac(loop_ac,th);'),nl,
    write('Jset_wp(loop_wp,th);'),nl,
    M1 is M+1,
    gen_tail_clause1(Cs,A,M1).

gen_a_tail_clause((Head :- Body),A,_) :-
    !,
    check_cuts(Body,Head,0),
    gen_head(Head),
    gen_tail_clause_body(Head,Body,A).
gen_a_tail_clause(Head,_,_) :-
    n_property(Head,predicate),
    gen_head(Head),
    % An unbound argument can match both [] and a later list pattern.
    % Retry only on ordinary failure, preserving cut and success results.
    gen_tail_success(retry).

gen_tail_clause_body(Head,Body,A) :-
    tail_body(Head,Body),
    !,
    gen_tail_body(Body,A).
gen_tail_clause_body(_,Body,_) :-
    gen_tail_body(Body,base).

gen_tail_success(retry) :-
    write('{int r = Jprove_all(rest,Jget_sp(th),th); if(r != NO) return(r);}'),nl.

gen_tail_success(commit) :-
    write('{return(Jprove_all(rest,Jget_sp(th),th));}'),nl.

gen_tail_body((!,Y),N) :-
    !,
    write('{'),nl,
    gen_tail_body(Y,N),
    write('return(NO);}'),nl.
gen_tail_body((X,Y),N) :-
    !,
    gen_a_det_body(X),
    gen_tail_body(Y,N).
gen_tail_body(!,base) :-
    !,
    gen_tail_success(commit).
gen_tail_body(X,base) :-
    !,
    gen_a_det_body(X),
    gen_tail_success(commit).
gen_tail_body(X,N) :-
    X =.. [_|A],
    write('{'),nl,
    gen_tail_args(A,1),
    % The jump bypasses both runtime dispatch and predicate entry.
    write('Jinc_proof(th); Sinc_proof(th);'),nl,
    % Keep bindings reachable from the caller and the next iteration.
    write('goto loop'),write(N),write(';'),nl,
    write('}'),nl.

gen_tail_args([],_).
gen_tail_args([A|As],N) :-
    write('arg'),write(N),write(' = '),
    write('Jderef_tail('),gen_a_argument(A),write(',th);'),nl,
    N1 is N+1,
    gen_tail_args(As,N1).

    



/*-----------------------dynamic predicate----------------------------
assert dynamic predicate
:- dynamic(foo/1)
foo(X) :- ...
dynamic_clause = Jcons(Jmakesys(":-"),...;
Jadd_dynamic(dyn); 
*/

gen_dyn_pred(P) :-
    n_atom_convert(P,P1),
    n_arity_count(P,L),
    write('void '),write(P1),write('(void){'),nl,
    gen_dyn_pred1(P,L),
    write('}'),!.

gen_dyn_pred1(_,[]).
gen_dyn_pred1(P,[L|Ls]) :-
    atom_concat('compiling ',P,M),
    write(user_output,M),write(user_output,$/$),write(user_output,L),
    write(user_output,' dyn'),nl(user_output),
    gen_dyn_arity(P,L),
    gen_dyn_pred1(P,Ls).

gen_dyn_arity(P,A) :-
    n_clause_with_arity(P,A,C),
    n_variable_convert(C,X),
    gen_dyn_clause(X).


gen_dyn_clause([]).
gen_dyn_clause([X|Xs]) :-
    gen_a_dyn_clause(X),
    gen_dyn_clause(Xs).

gen_a_dyn_clause([]) :-
    write('NIL').
gen_a_dyn_clause(X) :-
    n_property(X,predicate),
    write('dynamic_clause = '),gen_dyn_elt(X),write(';'),nl,
    write('Jadd_dynamic(dynamic_clause);'),nl.
gen_a_dyn_clause(X) :-
    n_property(X,operation),
    write('dynamic_clause = '),gen_dyn_elt(X),write(';'),nl,
    write('Jadd_dynamic(dynamic_clause);'),nl.
gen_a_dyn_clause((X :- Y)) :-
    write('Jlist3(Jmakeope(":-"),'),
    gen_dyn_head(X),write(','),gen_dyn_body(Y),write(')').

gen_dyn_head(X) :- gen_dyn_elt(X).
gen_dyn_body(X) :- gen_dyn_elt(X).
gen_dyn_elt((X,Y)) :-
    write('Jlist3(Jmakeope(","),'),
    gen_dyn_elt(X),
    write(','),
    gen_dyn_elt(Y),
    write(')').

gen_dyn_elt((X;Y)) :-
    write('Jlist3(Jmakeope(";")),'),gen_dyn_elt(X),write(','),gen_dyn_elt(Y),write(')').

gen_dyn_elt(X) :-
    compound(X),
    n_property(X,compiled),
    X =.. [P|L],
    write('Jcons(Jmakecomp("'),write(P),write('"),'),
    gen_dyn_argument(L),
    write(')').
    
gen_dyn_elt(X) :-
    compound(X),
    n_property(X,predicate),
    X =.. [P|L],
    write('Jcons(Jmakepred("'),write(P),write('"),'),
    gen_dyn_argument(L),
    write(')').

gen_dyn_elt(X) :-
    atom(X),
    n_property(X,compiled),
    write('Jmakecomp("'),write(X),write('")').

gen_dyn_elt(X) :-
    atom(X),
    n_property(X,predicate),
    write('Jmakepred("'),write(X),write('")').

gen_dyn_elt(X) :-
    atom(X),
    n_dynamic_predicate(X),
    write('Jmakepred("'),write(X),write('")').

gen_dyn_elt(X) :-
    n_property(X,builtin),
    functor(X,P,0),
    n_findatom(P,builtin,A),
    write(A).
gen_dyn_elt(X) :-
    n_property(X,builtin),
    X =.. [P|L],
    n_findatom(P,builtin,A),
    write('Jcons('),write(A),write(','),
    gen_dyn_argument(L),
    write(')').
gen_dyn_elt(X) :-
    n_property(X,operation),
    X =.. [P|L],
    n_findatom(P,operator,A),
    write('Jcons('),write(A),write(','),
    gen_dyn_argument(L),
    write(')').
gen_dyn_elt(X) :-
    n_property(X,userop),
    functor(X,P,0),
    write('Jmakeuser("'),write(P),
    write('")').
gen_dyn_elt(X) :-
    n_property(X,userop),
    X =.. [P|L],
    write('Jcons(Jmakeuser("'),write(P),write('"),'),
    gen_dyn_argument(L),
    write(')').
gen_dyn_elt(X) :-
    n_compiler_anonymous(X),
    write('Jmakeanony("'),write(X),write('")').
gen_dyn_elt(X) :-
    n_compiler_variable(X),
    write('Jmakevar("'),write(X),write('")').
gen_dyn_elt(X) :-
    n_bignum(X),
    write('Jbigx_to_parmanent(Jmakebig("'),write(X),write('"))').
gen_dyn_elt(X) :-
    n_longnum(X),
    write('Jmakestrlong("'),write(X),write('")').
gen_dyn_elt(X) :-
	integer(X),
    X >= 0,
    X1 is X+1073741824,
    write(X1).
gen_dyn_elt(X) :-
	integer(X),
    X < 0,
    write(X).
gen_dyn_elt(X) :-
    float(X),
    write('Jmakestrflt("'),write(X),write('")').
gen_dyn_elt(X) :-
    list(X),
    gen_dyn_list(X).
gen_dyn_elt(X) :-
    atom(X),
	write('Jmakepred("'),write(X),write('")').
gen_dyn_elt(X) :-
    string(X),
	write('Jmakestr("'),write(X),write('")').
gen_dyn_elt(X) :-
    invoke_error('illegal clause ',X).

gen_dyn_argument([]) :-
    write('NIL').
gen_dyn_argument([X|Xs]) :-
    write('Jcons('),gen_dyn_elt(X),write(','),
    gen_dyn_argument(Xs),
    write(')').

gen_dyn_list([]) :-
    write('NIL').
gen_dyn_list(X) :-
    atom(X),
    gen_dyn_elt(X).
gen_dyn_list([L|Ls]) :-
    write('Jlistcons('),gen_dyn_elt(L),write(','),
    gen_dyn_list(Ls),
    write(')').

%---------------------------------------------


gen_cdeclare(P) :-
    n_clause_with_arity(P,1,X),
    gen_cdeclare1(X),!.

gen_cdeclare1([]).
gen_cdeclare1([X|Cs]) :-
    X =.. [_,Y],
    write(Y),nl,
    gen_cdeclare1(Cs).
    
gen_clibrary(P) :-
    n_clause_with_arity(P,1,X),
    gen_clibrary1(X),!.
    
gen_clibrary1([]).
gen_clibrary1([X|Cs]) :-
    X =.. [_,Y],
    assertz(option(library,Y)),
    gen_clibrary1(Cs).

/*
invoke error
display error message and error code.
and close output file, finaly abort to REPL
*/
invoke_error(Message,Code) :-
	write(user_output,Message),
    write(user_output,Code),nl(user_output),
    told,
    abort.

% deterministic body case. Each has cut or each is builtin or each is tail-recur 
% G is gournd_variable
det_body(_,(_;_),_) :- !,fail.
det_body(_,((_;_),_),_) :- !,fail.
det_body(_,call(_),_) :- !,fail.
det_body(_,(call(_),_),_) :- !,fail.
det_body(Head,(V is _,Y),G) :-
    det_body(Head,Y,[V|G]).
det_body(Head,(X,Y),G) :-
    det_builtin(X,G),
    det_body(Head,Y,G).
det_body(Head,(X,Y),G) :-
    det_pass1(X),
    det_body(Head,Y,G).
det_body(Head,(X,Y),G) :-
    functor(Head,Pred1,Arity1),
    functor(X,Pred2,Arity2),
    Pred1 == Pred2,
    Arity1 == Arity2,
    type(Pred1,Arity1,halt),
    P =.. [type,Pred1,_,_],
    (retract(P);true),
    assertz(type(Pred1,Arity1,det)),
    det_body(Head,Y,G).
det_body(_,X,G) :-
    det_builtin(X,G).
det_body(_,X,_) :-
    det_pass1(X).
det_body(Head,X,_) :-
    functor(Head,Pred1,Arity1),
    functor(X,Pred2,Arity2),
    Pred1 == Pred2,
    Arity1 == Arity2,
    type(Pred1,Arity1,halt),
    P =.. [type,Pred1,_,_],
    (retract(P);true),
    assertz(type(Pred1,Arity1,det)).
det_pass1(X) :-
    functor(X,P,A),
    type(P,A,det).
det_pass1(X) :-
    functor(X,P,A),
    type(P,A,tail).


det_builtin(X,_) :-
    n_property(X,builtin).



% tail recursive
tail_body(Head,Body) :-
    last_body(Body,Last),
    functor(Head,Pred1,Arity1),
    functor(Last,Pred2,Arity2),
    Pred1 == Pred2,
    Arity1 == Arity2.

last_body((_,Body),Last) :-
    last_body(Body,Last).
last_body(Body,Body).

butlast_body((Body,Bs),Body) :-
    n_property(Bs,predicate).
butlast_body((Body,Bs),Body) :-
    n_property(Bs,builtin).
butlast_body((Body,Bs),(Body,Butlast)) :-
    butlast_body(Bs,Butlast).


/*
 a,b,c ->  if(a==YES) if(b==YES) if(c==YES) return(Jprove_all(rest,Jget_sp(th),th));
 /*
generate one operation,user,builtin or compiled predicate.
when except of above type, invoke error.
*/

gen_det_body((X,Y)) :-
    gen_a_det_body(X),
    nl,
    gen_det_body(Y).

gen_a_det_body((X;Y)) :-
	write('Jwlist3(Jmakeope(";"),'),
	gen_det_body(X),
    write(','),
    gen_det_body(Y),
    write(',th)').

gen_det_body(X) :-
    gen_a_det_body(X),
    nl,
    write('return(Jprove_all(rest,Jget_sp(th),th));'),nl,
    write('Jset_ac(save3,th);'),nl,
    write('Junbind(save2,th);'),nl,
    write('Jset_wp(save1,th);'),nl.

gen_a_det_body(!).

% inline C language
gen_a_det_body(cinline(X)) :-
    write('{'),
    write(X),
    write('}'),
    nl.

gen_a_det_body(X is Y) :-
    gen_inline_test,
    write('Junify('),
    gen_a_argument(X),
    write(','),
    eval_form(Y),
    write(','),
    write(th),
    write(')==YES)'),nl.

gen_a_det_body(X = Y) :-
    gen_inline_test,
    write('Junify('),
    gen_a_argument(X),
    write(','),
    gen_a_argument(Y),
    write(','),
    write(th),
    write(')==YES)'),nl.


gen_a_det_body(X \= Y) :-
    gen_inline_test,
    write('Junify('),
    gen_a_argument(X),
    write(','),
    gen_a_argument(Y),
    write(','),
    write(th),
    write(')==NO)'),nl.

gen_a_det_body(X =:= Y) :-
    gen_inline_test,
    write('Jnumeqp('),
    eval_form(X),
    write(','),
    eval_form(Y),
    write('))'),nl.

gen_a_det_body(X =\= Y) :-
    gen_inline_test,
    write('!Jnumeqp('),
    eval_form(X),
    write(','),
    eval_form(Y),
    write('))'),nl.

gen_a_det_body(X < Y) :-
    gen_inline_test,
    write('Jsmallerp('),
    eval_form(X),
    write(','),
    eval_form(Y),
    write('))'),nl.

gen_a_det_body(X =< Y) :-
    gen_inline_test,
    write('Jeqsmallerp('),
    eval_form(X),
    write(','),
    eval_form(Y),
    write('))'),nl.

gen_a_det_body(X > Y) :-
    gen_inline_test,
    write('Jgreaterp('),
    eval_form(X),
    write(','),
    eval_form(Y),
    write('))'),nl.

gen_a_det_body(X >= Y) :-
    gen_inline_test,
    write('Jeqgreaterp('),
    eval_form(X),
    write(','),
    eval_form(Y),
    write('))'),nl.


% use_module
gen_a_det_body(use_module(X)) :-
    n_findatom(use_module,builtin,A),
    write('Jwlist2('),
    write(A),
    write(','),
    write('Jmakeconst("'),
    write(X),
    write('"),th)'),nl.


% for FCG {} compile
gen_a_det_body(',') :-
    write('Jmakesys("n_exec_no_operation")'),nl.

gen_a_det_body(X) :-
    n_property(X,builtin),
    X =.. [P|A],
    % Jcall_det counts the runtime call. Keep the module count in sync.
    write('if (Sinc_proof(th), Jcall_det(Jmakesys("'),
    write_builtin_name(P),
    write('"),'),
    gen_argument(A),
    write(',th) == YES)'),nl.


gen_a_det_body(X) :-
    n_property(X,predicate),
    X =.. [P|A],
    write('if (Jcall_det(Jmakecomp("'),
    write(P),
    write('"),'),
    gen_argument(A),
    write(',th) == YES)'),nl.

gen_a_det_body(X) :-
    invoke_error('illegal body ',X).

% Escape the backslash in the generated C string literal.
write_builtin_name((\==)) :- !, write('\\==').
write_builtin_name(P) :- write(P).




% Inline tests bypass dispatch. Count each attempt, including failures,
% only when control reaches this condition in the nested if chain.
gen_inline_test :-
    write('if(Jinc_proof(th), Sinc_proof(th), ').

%------------------------analizer-------------------------

analize :-
    compilable_predicate(P),
    analize_pred(P),
    fail.
analize.


% A compiled atom has one calling convention shared by all its arities.
analize_pred(P) :-
    n_arity_count(P,[A,B|Rest]),!,
    not(n_dynamic_predicate(P)),
    member(N,[A,B|Rest]),
    retractall(type(P,N,_)),
    assertz(type(P,N,nondet)),
    fail.
analize_pred(P) :-
    n_arity_count(P,[N]),
	n_clause_with_arity(P,N,C),
    n_variable_convert(C,C1),
    analize_pred1(P,N,C1),!,
    fail.

analize_pred1(P,N,C) :-
    n_dynamic_predicate(P),
    length(C,M),
    P1 =.. [type,P,_,_],
    (retract(P1);true),
    assertz(type(P,N,dyn)),!.
analize_pred1(P,N,C) :-
    not(n_dynamic_predicate(P)),
    length(C,M),
    tail_recursive(C,0,0,0,M,N),
    P1 =.. [type,P,_,_],
    (retract(P1);true),
    assertz(type(P,N,tail)),!.
analize_pred1(P,N,C) :-
    not(n_dynamic_predicate(P)),
    length(C,M),
    deterministic(C,0,0,0,M),
    P1 =.. [type,P,_,_],
    (retract(P1);true),
    assertz(type(P,N,det)),!.
analize_pred1(P,N,C) :-
    not(n_dynamic_predicate(P)),
    nondet_recursive(C,0),
    P1 =.. [type,P,_,_],
    (retract(P1);true),
    assertz(type(P,N,nondet)),!.
analize_pred1(P,N,C) :-
    not(n_dynamic_predicate(P)),
    length(C,M),
    halt_check(C,0,0,M),
    P1 =.. [type,P,_,_],
    (retract(P1);true),
    assertz(type(P,N,halt)),!.
analize_pred1(P,N,C) :-
    not(n_dynamic_predicate(P)),
    P1 =.. [type,P,_,_],
    (retract(P1);true),
    assertz(type(P,N,nondet)),!.


% arguments = [clauses],det_count,pred_count,halt_count,all_count
deterministic([],D,P,H,A) :-
    %write(user_output,D),write(user_output,P),write(user_output,H),write(user_output,A),
    P =< 1,
    H == 1,
    A =:= D+P+H,!.
deterministic([],D,P,H,A) :-
    %write(user_output,D),write(user_output,P),write(user_output,H),write(user_output,A),nl,
    P == 0,
    D == 1,
    A =:= D+P+H,!.
deterministic(_,_,P,_,_) :-
    %write(user_output,P),
    P > 1,
    !,fail.
deterministic([(_ :- !)|Cs],D,P,H,A) :-
    H1 is H+1,!,
    deterministic(Cs,D,P,H1,A).
deterministic([(Head :- Body)|Cs],D,P,H,A) :-
    det_body(Head,Body,[]),
    D1 is D+1,!,
    deterministic(Cs,D1,P,H,A).
deterministic([X|Cs],D,P,H,A) :-
    n_property(X,predicate),
    P1 is P+1,!,
    deterministic(Cs,D,P1,H,A).
deterministic([_|Cs],D,P,H,A) :-
    deterministic(Cs,D,P,H,A).

% arguments = [clauses],tail_count,pred_count, halt_base_count,all_count, arity
tail_recursive([],T,P,H,A,_) :-
    %write(user_output,T),write(user_output,P),write(user_output,H),write(user_output,A),nl,
    T >= 1,
    H >= 1,
    A =:= T+H,!.
tail_recursive(_,_,P,_,_,_) :-
    %write(user_output,P),nl,
    P > 1,
    !,fail.
tail_recursive([(_ :- !)|Cs],T,P,H,A,N) :-
    H1 is H+1,!,
    tail_recursive(Cs,T,P,H1,A,N).
tail_recursive([(Head :- Body)|Cs],T,P,H,A,N) :-
    not(tail_body(Head,Body)),
    safe_tail_exit(Cs,Head,Body),
    det_body(Head,Body,[]),
    H1 is H+1,!,
    tail_recursive(Cs,T,P,H1,A,N).
tail_recursive([(Head :- Body)|Cs],T,P,H,A,N) :-
    %write(user_output,Head),nl,write(user_output,Body),nl,
    butlast_body(Body,Body1),
    safe_tail_exit(Cs,Head,Body1),
    independ_body(Head,Body1),
    det_body(Head,Body1,[]),
    tail_body(Head,Body),
    not(tail_body(Head,Body1)), % ...,qsort(),qsort(). not tco
    T1 is T+1,!,
    tail_recursive(Cs,T1,P,H,A,N).
tail_recursive([X|Cs],D,P,H,A,N) :-
    n_property(X,predicate),
    X =.. [_|Args],
    member([],Args),
    disjoint_tail_facts(Args,Cs),
    H1 is H+1,!,
    tail_recursive(Cs,D,P,H1,A,N).
tail_recursive([X|Cs],D,P,H,A,N) :-
    n_property(X,predicate),
    independ_head(X),
    P1 is P+1,!,
    tail_recursive(Cs,D,P1,H,A,N).
tail_recursive([_|Cs],D,P,H,A,N) :-
    tail_recursive(Cs,D,P,H,A,N).

% A base return and a recursive jump both discard later alternatives.
safe_tail_exit([],Head,Body) :-
    safe_tail_head(Head,Body).
safe_tail_exit([_|_],_,Body) :-
    committed_body(Body).

% An empty-list fact must be distinguishable from every later head.
disjoint_tail_facts(_,[]).
disjoint_tail_facts(Args,[(Head :- _)|Cs]) :-
    Head =.. [_|Other],
    distinct_list_args(Args,Other),
    disjoint_tail_facts(Args,Cs).

distinct_list_args([[]|_],[[_|_]|_]) :- !.
distinct_list_args([_|Xs],[_|Ys]) :-
    distinct_list_args(Xs,Ys).

% A cut in the clause prefix commits before the tail jump or base return.
safe_tail_head(Head,_) :-
    independ_head(Head), !.
safe_tail_head(_,Body) :-
    committed_body(Body).

committed_body(!).
committed_body((!,_)) :- !.
committed_body((_,Rest)) :-
    committed_body(Rest).

independ_head(Head) :-
    extract_variable(Head,Args),
    independ_head1(Args).

independ_head1([]).
independ_head1([_]).
independ_head1([A|As]) :-
    member(A,As),!,fail.
independ_head1([_|As]) :-
    independ_head1(As).

extract_variable(Term,X) :-
    Term =.. [_|A],
    extract_variable1(A,X).

extract_variable1([],[]).

extract_variable1([L|Ls],[L|Y]) :-
    n_compiler_variable(L), !,
    extract_variable1(Ls,Y).
extract_variable1([L|Ls],Y) :-
    atomic(L), !,
    extract_variable1(Ls,Y).
extract_variable1([L|Ls],Z) :-
    list(L), !,
    extract_variable1(L,Y1),
    extract_variable1(Ls,Y2),
    append(Y1,Y2,Z).
extract_variable1([L|Ls],Z) :-
    n_property(L,predicate), !,
    L =.. [_|Args],
    extract_variable1(Args,Y1),
    extract_variable1(Ls,Y2),
    append(Y1,Y2,Z).
extract_variable1(L,[L]) :-
    n_compiler_variable(L), !.
extract_variable1(L,[]) :-
    atomic(L).

generated_variable((X,Y),L) :-
    generated_variable(X,L1),
    generated_variable(Y,L2),
    append(L1,L2,L),!.
generated_variable(M is _,[M]) :-
    n_compiler_variable(M), !.
generated_variable(Term,V) :-
    n_property(Term,predicate),
    Term =.. [_|A],
    generated_variable1(A,V).
generated_variable(_,[]) :- !.

generated_variable1([],[]).
generated_variable1([V|Vs],[V|L]) :-
    n_compiler_variable(V),
    generated_variable1(Vs,L).
generated_variable1([V|Vs],L) :-
    list(V),
    generated_variable1(V,L1),
    generated_variable1(Vs,L2),
    append(L1,L2,L).
generated_variable1([V|Vs],L) :-
    n_property(V,predicate),
    V =.. [_|V1],
    generated_variable1(V1,L1),
    generated_variable1(Vs,L2),
    append(L1,L2,L).    
generated_variable1([_|Vs],L) :-
    generated_variable1(Vs,L).


independ_body(Head,Body) :-
    extract_variable(Head,A1),
    generated_variable(Body,V),!,
    independ_body1(A1,V).
independ_body1(A,[]) :- !.
independ_body1(A,[V|Vs]) :-
    not(member(V,A)),
    independ_body1(A,Vs).
independ_body1(A,[V|Vs]) :-
    member(V,A),!,fail.
    
% arguments = [clauses],det_count,pred_count,all_count
halt_check([],H,P,_) :-
    %write(user_output,H),write(user_output,P),write(user_output,A),
    P == 0,
    H == 1,!.
halt_check(_,_,P,_) :-
    P > 1,
    !,fail.
halt_check([(_ :- !)|Cs],H,P,A) :-
    H1 is H+1,!,
    halt_check(Cs,H1,P,A).
halt_check([(_ :- _)|Cs],H,P,A) :-
    halt_check(Cs,H,P,A).
halt_check([X|Cs],H,P,A) :-
    X =.. [_|Args],
    member([],Args),
    H1 is H+1,!,
    halt_check(Cs,H1,P,A).
halt_check([X|Cs],D,P,A) :-
    n_property(X,predicate),
    P1 is P+1,!,
    halt_check(Cs,D,P1,A).
halt_check([_|Cs],D,P,A) :-
    halt_check(Cs,D,P,A).


nondet_recursive([],R) :-
    %write(user_output,R),
    R >= 1,!.
nondet_recursive([],R) :-
    %write(user_output,R),
    R == 0,!,fail.    
nondet_recursive([(Head :- Body)|Cs],R) :-
    tail_body(Head,Body),
    R1 is R + 1,
    nondet_recursive(Cs,R1).
nondet_recursive([(Head :- Body)|Cs],R) :-
    nondet_recur_body(Head,Body),
    R1 is R + 1,
    nondet_recursive(Cs,R1).
nondet_recursive([_|Cs],R) :-
    nondet_recursive(Cs,R).

nondet_recur_body(Head,(B1,B2)) :-
    functor(Head,P,A),
    functor(B1,P,A).
nondet_recur_body(Head,(B1,B2)) :-
    functor(B1,P,A),
    type(P,A,nondet).
nondet_recur_body(Head,(B1,B2)) :-
    nondet_recur_body(Head,B2).
nondet_recur_body(Head,Body) :-
    functor(Head,P,A),
    functor(Body,P,A).
nondet_recur_body(Head,Body) :-
    functor(Body,P,A),
    type(P,A,nondet).

%---------------------------------------------------------
