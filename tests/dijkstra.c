#include "jump.h"
static int c_graph_member(int arglist, int rest, int th);
static int c_generate_graph(int arglist, int rest, int th);
static int c_vertex(int arglist, int rest, int th);
static int c_edge(int arglist, int rest, int th);
static int c_graph_type(int arglist, int rest, int th);
static int c_adjacent(int arglist, int rest, int th);
static int c_graph_path(int arglist, int rest, int th);
static int c_connected(int arglist, int rest, int th);
static int c_strongly_connected(int arglist, int rest, int th);
static int c_graph_not(int arglist, int rest, int th);
static int c_graph_forall(int arglist, int rest, int th);
static int c_graph_counterexample(int arglist, int rest, int th);
static int c_graph_vertex_pair(int arglist, int rest, int th);
static int c_graph_distinct_vertices(int arglist, int rest, int th);
static int c_graph_mutual_path(int arglist, int rest, int th);
static int c_complete(int arglist, int rest, int th);
static int c_generate_kn(int arglist, int rest, int th);
static int c_graph_numlist(int arglist, int rest, int th);
static int c_reverse_graph(int arglist, int rest, int th);
static int c_graph_reverse_graph1(int arglist, int rest, int th);
static int c_dijkstra(int arglist, int rest, int th);
static int c_graph_dijkstra1(int arglist, int rest, int th);
static int c_graph_dijkstra2(int arglist, int rest, int th);
static int c_graph_dijkstra3(int arglist, int rest, int th);
static int c_graph_init(int arglist, int rest, int th);
static int c_graph_new(int arglist, int rest, int th);
static int c_graph_get_shortest(int arglist, int rest, int th);
static int c_graph_add_candidate(int arglist, int rest, int th);
static int c_graph_add_candidate1(int arglist, int rest, int th);
static int c_graph_member1(int arglist, int rest, int th);
static int c_graph_same_set(int arglist, int rest, int th);
static int c_graph_subset(int arglist, int rest, int th);
static int c_scc(int arglist, int rest, int th);
static int c_graph_scc1(int arglist, int rest, int th);
static int c_graph_regist(int arglist, int rest, int th);
static int c_graph_regist1(int arglist, int rest, int th);
static int c_graph_compile(int arglist, int rest, int th);
static int c_graph_compile1(int arglist, int rest, int th);
static int c_graph_compile2(int arglist, int rest, int th);
static int c_topsort(int arglist, int rest, int th);
static int c_graph_topsort1(int arglist, int rest, int th);
static int c_graph_assemble(int arglist, int rest, int th);
static int c_graph_assemble1(int arglist, int rest, int th);
static int c_graph_reverse(int arglist, int rest, int th);
static int c_dag(int arglist, int rest, int th);
static int user_scbm(int pred, int arity, int clause, int arglist, int rest, int th);
static int c_graph_member(int arglist, int rest, int th){
int n;
n = Jlength(arglist);
return(user_scbm(0,n,0,arglist,rest,th));
}

static int c_generate_graph(int arglist, int rest, int th){
int arg1,arg2,arg3,varVs,varEs,varG,n,body,save1,save2,save3,goal,cont,clause,res;
Sinc_proof(th);
n = Jarity_count(arglist);
save1 = Jget_wp(th);
save2 = Jget_sp(th);
save3 = Jget_ac(th);
if(n == 3){
arg1 = Jcar(arglist);
arg2 = Jnth(arglist,2);
arg3 = Jnth(arglist,3);
varVs = Jmakevariant(th);
varEs = Jmakevariant(th);
varG = Jmakevariant(th);
arg1 = Jcar(arglist);
arg2 = Jnth(arglist,2);
arg3 = Jnth(arglist,3);
if(Junify_var(arg1,varVs,th) == YES && Junify_var(arg2,varEs,th) == YES && Junify_var(arg3,varG,th) == YES)
if(Junify(varG,Jwcons(Jmakepred("graph"),Jwcons(varVs,Jwcons(varEs,NIL,th),th),th),th)==YES && Sinc_proof(th)==YES)

return(Jprove_all(rest,Jget_sp(th),th));
Jset_ac(save3,th);
Junbind(save2,th);
Jset_wp(save1,th);
return(NO);}
}
static int c_vertex(int arglist, int rest, int th){
int n;
n = Jlength(arglist);
return(user_scbm(1,n,0,arglist,rest,th));
}

static int c_edge(int arglist, int rest, int th){
int n;
n = Jlength(arglist);
return(user_scbm(2,n,0,arglist,rest,th));
}

static int c_graph_type(int arglist, int rest, int th){
int n;
n = Jlength(arglist);
return(user_scbm(3,n,0,arglist,rest,th));
}

static int c_adjacent(int arglist, int rest, int th){
int n;
n = Jlength(arglist);
return(user_scbm(4,n,0,arglist,rest,th));
}

static int c_graph_path(int arglist, int rest, int th){
int n;
n = Jlength(arglist);
return(user_scbm(5,n,0,arglist,rest,th));
}

static int c_connected(int arglist, int rest, int th){
int n;
n = Jlength(arglist);
return(user_scbm(6,n,0,arglist,rest,th));
}

static int c_strongly_connected(int arglist, int rest, int th){
int n;
n = Jlength(arglist);
return(user_scbm(7,n,0,arglist,rest,th));
}

static int c_graph_not(int arglist, int rest, int th){
int n;
n = Jlength(arglist);
return(user_scbm(8,n,0,arglist,rest,th));
}

static int c_graph_forall(int arglist, int rest, int th){
int n;
n = Jlength(arglist);
return(user_scbm(9,n,0,arglist,rest,th));
}

static int c_graph_counterexample(int arglist, int rest, int th){
int n;
n = Jlength(arglist);
return(user_scbm(10,n,0,arglist,rest,th));
}

static int c_graph_vertex_pair(int arglist, int rest, int th){
int n;
n = Jlength(arglist);
return(user_scbm(11,n,0,arglist,rest,th));
}

static int c_graph_distinct_vertices(int arglist, int rest, int th){
int n;
n = Jlength(arglist);
return(user_scbm(12,n,0,arglist,rest,th));
}

static int c_graph_mutual_path(int arglist, int rest, int th){
int n;
n = Jlength(arglist);
return(user_scbm(13,n,0,arglist,rest,th));
}

static int c_complete(int arglist, int rest, int th){
int n;
n = Jlength(arglist);
return(user_scbm(14,n,0,arglist,rest,th));
}

static int c_generate_kn(int arglist, int rest, int th){
int n;
n = Jlength(arglist);
return(user_scbm(15,n,0,arglist,rest,th));
}

static int c_graph_numlist(int arglist, int rest, int th){
int n;
n = Jlength(arglist);
return(user_scbm(16,n,0,arglist,rest,th));
}

static int c_reverse_graph(int arglist, int rest, int th){
int n;
n = Jlength(arglist);
return(user_scbm(17,n,0,arglist,rest,th));
}

static int c_graph_reverse_graph1(int arglist, int rest, int th){
int n;
n = Jlength(arglist);
return(user_scbm(18,n,0,arglist,rest,th));
}

static int c_dijkstra(int arglist, int rest, int th){
int n;
n = Jlength(arglist);
return(user_scbm(19,n,0,arglist,rest,th));
}

static int c_graph_dijkstra1(int arglist, int rest, int th){
int n;
n = Jlength(arglist);
return(user_scbm(20,n,0,arglist,rest,th));
}

static int c_graph_dijkstra2(int arglist, int rest, int th){
int n;
n = Jlength(arglist);
return(user_scbm(21,n,0,arglist,rest,th));
}

static int c_graph_dijkstra3(int arglist, int rest, int th){
int n;
n = Jlength(arglist);
return(user_scbm(22,n,0,arglist,rest,th));
}

static int c_graph_init(int arglist, int rest, int th){
int n;
n = Jlength(arglist);
return(user_scbm(23,n,0,arglist,rest,th));
}

static int c_graph_new(int arglist, int rest, int th){
int n;
n = Jlength(arglist);
return(user_scbm(24,n,0,arglist,rest,th));
}

static int c_graph_get_shortest(int arglist, int rest, int th){
int n;
n = Jlength(arglist);
return(user_scbm(25,n,0,arglist,rest,th));
}

static int c_graph_add_candidate(int arglist, int rest, int th){
int n;
n = Jlength(arglist);
return(user_scbm(26,n,0,arglist,rest,th));
}

static int c_graph_add_candidate1(int arglist, int rest, int th){
int n;
n = Jlength(arglist);
return(user_scbm(27,n,0,arglist,rest,th));
}

static int c_graph_member1(int arglist, int rest, int th){
int n;
n = Jlength(arglist);
return(user_scbm(28,n,0,arglist,rest,th));
}

static int c_graph_same_set(int arglist, int rest, int th){
int arg1,arg2,varX1,varY1,varX,varY,n,body,save1,save2,save3,goal,cont,clause,res;
Sinc_proof(th);
n = Jarity_count(arglist);
save1 = Jget_wp(th);
save2 = Jget_sp(th);
save3 = Jget_ac(th);
if(n == 2){
arg1 = Jcar(arglist);
arg2 = Jnth(arglist,2);
varX1 = Jmakevariant(th);
varY1 = Jmakevariant(th);
varX = Jmakevariant(th);
varY = Jmakevariant(th);
arg1 = Jcar(arglist);
arg2 = Jnth(arglist,2);
if(Junify_var(arg1,varX,th) == YES && Junify_var(arg2,varY,th) == YES)
if (Jcall_det(Jmakesys("sort"),Jwcons(varX,Jwcons(varX1,NIL,th),th),th) == YES)

if (Jcall_det(Jmakesys("sort"),Jwcons(varY,Jwcons(varY1,NIL,th),th),th) == YES)

if(Junify(varX1,varY1,th)==YES && Sinc_proof(th)==YES)

return(Jprove_all(rest,Jget_sp(th),th));
Jset_ac(save3,th);
Junbind(save2,th);
Jset_wp(save1,th);
return(NO);}
}
static int c_graph_subset(int arglist, int rest, int th){
int n;
n = Jlength(arglist);
return(user_scbm(29,n,0,arglist,rest,th));
}

static int c_scc(int arglist, int rest, int th){
int n;
n = Jlength(arglist);
return(user_scbm(30,n,0,arglist,rest,th));
}

static int c_graph_scc1(int arglist, int rest, int th){
int n;
n = Jlength(arglist);
return(user_scbm(31,n,0,arglist,rest,th));
}

static int c_graph_regist(int arglist, int rest, int th){
int n;
n = Jlength(arglist);
return(user_scbm(32,n,0,arglist,rest,th));
}

static int c_graph_regist1(int arglist, int rest, int th){
int n;
n = Jlength(arglist);
return(user_scbm(33,n,0,arglist,rest,th));
}

static int c_graph_compile(int arglist, int rest, int th){
int n;
n = Jlength(arglist);
return(user_scbm(34,n,0,arglist,rest,th));
}

static int c_graph_compile1(int arglist, int rest, int th){
int n;
n = Jlength(arglist);
return(user_scbm(35,n,0,arglist,rest,th));
}

static int c_graph_compile2(int arglist, int rest, int th){
int n;
n = Jlength(arglist);
return(user_scbm(36,n,0,arglist,rest,th));
}

static int c_topsort(int arglist, int rest, int th){
int n;
n = Jlength(arglist);
return(user_scbm(37,n,0,arglist,rest,th));
}

static int c_graph_topsort1(int arglist, int rest, int th){
int n;
n = Jlength(arglist);
return(user_scbm(38,n,0,arglist,rest,th));
}

static int c_graph_assemble(int arglist, int rest, int th){
int n;
n = Jlength(arglist);
return(user_scbm(39,n,0,arglist,rest,th));
}

static int c_graph_assemble1(int arglist, int rest, int th){
int n;
n = Jlength(arglist);
return(user_scbm(40,n,0,arglist,rest,th));
}

static int c_graph_reverse(int arglist, int rest, int th){
int n;
n = Jlength(arglist);
return(user_scbm(41,n,0,arglist,rest,th));
}

static int c_dag(int arglist, int rest, int th){
int n;
n = Jlength(arglist);
return(user_scbm(42,n,0,arglist,rest,th));
}

void init_tpredicate(void){
(deftpred)("graph_member",c_graph_member,2,1);
(deftpred)("generate_graph",c_generate_graph,3,2);
(deftpred)("vertex",c_vertex,2,1);
(deftpred)("edge",c_edge,3,1);
(deftpred)("graph_type",c_graph_type,2,1);
(deftpred)("adjacent",c_adjacent,3,1);
(deftpred)("graph_path",c_graph_path,4,1);
(deftpred)("connected",c_connected,1,1);
(deftpred)("strongly_connected",c_strongly_connected,1,1);
(deftpred)("graph_not",c_graph_not,1,1);
(deftpred)("graph_forall",c_graph_forall,2,1);
(deftpred)("graph_counterexample",c_graph_counterexample,2,1);
(deftpred)("graph_vertex_pair",c_graph_vertex_pair,3,1);
(deftpred)("graph_distinct_vertices",c_graph_distinct_vertices,3,1);
(deftpred)("graph_mutual_path",c_graph_mutual_path,3,1);
(deftpred)("complete",c_complete,1,1);
(deftpred)("generate_kn",c_generate_kn,2,1);
(deftpred)("graph_numlist",c_graph_numlist,3,1);
(deftpred)("reverse_graph",c_reverse_graph,2,1);
(deftpred)("graph_reverse_graph1",c_graph_reverse_graph1,2,1);
(deftpred)("dijkstra",c_dijkstra,4,1);
(deftpred)("graph_dijkstra1",c_graph_dijkstra1,5,1);
(deftpred)("graph_dijkstra2",c_graph_dijkstra2,4,1);
(deftpred)("graph_dijkstra3",c_graph_dijkstra3,3,1);
(deftpred)("graph_init",c_graph_init,2,1);
(deftpred)("graph_new",c_graph_new,2,1);
(deftpred)("graph_get_shortest",c_graph_get_shortest,3,1);
(deftpred)("graph_add_candidate",c_graph_add_candidate,3,1);
(deftpred)("graph_add_candidate1",c_graph_add_candidate1,5,1);
(deftpred)("graph_member1",c_graph_member1,2,1);
(deftpred)("graph_same_set",c_graph_same_set,2,2);
(deftpred)("graph_subset",c_graph_subset,2,1);
(deftpred)("scc",c_scc,2,1);
(deftpred)("graph_scc1",c_graph_scc1,4,1);
(deftpred)("graph_regist",c_graph_regist,3,1);
(deftpred)("graph_regist1",c_graph_regist1,3,1);
(deftpred)("graph_compile",c_graph_compile,1,1);
(deftpred)("graph_compile1",c_graph_compile1,2,1);
(deftpred)("graph_compile2",c_graph_compile2,2,1);
(deftpred)("topsort",c_topsort,2,1);
(deftpred)("graph_topsort1",c_graph_topsort1,4,1);
(deftpred)("graph_assemble",c_graph_assemble,1,1);
(deftpred)("graph_assemble1",c_graph_assemble1,2,1);
(deftpred)("graph_reverse",c_graph_reverse,2,1);
(deftpred)("dag",c_dag,1,1);
}
void init_declare(void){
int body,th; th=0;
}
static int user_scbm(int pred, int arity, int clause, int arglist, int rest, int th){
void *next;
int arg1,arg2,arg3,arg4,arg5,aeg6,arg7,arg8,arg9,arg10,subr_number,front,back,i,callpred,callprop,dyn_pred,anoV,varA,varC,varC1,varCs,varD,varD1,varD2,varEs,varG,varGoal,varL,varL1,varL2,varLs,varM,varM1,varN,varNs,varP,varPath,varPrev,varPs,varQ,varQ1,varQ2,varQs,varRs,varS,varStart,varU,varV,varV1,varVs,varW,varX,varXs,varY,varY1,varYs;
int body[50][THREADSIZE], body1[50][THREADSIZE];
pc[th] = 0; lp[th] = 0; op[th] = 0;
if(!call_flag[th]) proof[th] = 0;
switch(pred){
case 0: goto graph_member;
case 1: goto vertex;
case 2: goto edge;
case 3: goto graph_type;
case 4: goto adjacent;
case 5: goto graph_path;
case 6: goto connected;
case 7: goto strongly_connected;
case 8: goto graph_not;
case 9: goto graph_forall;
case 10: goto graph_counterexample;
case 11: goto graph_vertex_pair;
case 12: goto graph_distinct_vertices;
case 13: goto graph_mutual_path;
case 14: goto complete;
case 15: goto generate_kn;
case 16: goto graph_numlist;
case 17: goto reverse_graph;
case 18: goto graph_reverse_graph1;
case 19: goto dijkstra;
case 20: goto graph_dijkstra1;
case 21: goto graph_dijkstra2;
case 22: goto graph_dijkstra3;
case 23: goto graph_init;
case 24: goto graph_new;
case 25: goto graph_get_shortest;
case 26: goto graph_add_candidate;
case 27: goto graph_add_candidate1;
case 28: goto graph_member1;
case 29: goto graph_subset;
case 30: goto scc;
case 31: goto graph_scc1;
case 32: goto graph_regist;
case 33: goto graph_regist1;
case 34: goto graph_compile;
case 35: goto graph_compile1;
case 36: goto graph_compile2;
case 37: goto topsort;
case 38: goto graph_topsort1;
case 39: goto graph_assemble;
case 40: goto graph_assemble1;
case 41: goto graph_reverse;
case 42: goto dag;
}
loop:
if(pc[th] == NIL) goto success;
next = proof_goto[blist[pc[th]][th].entity][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto *next;
graph_member:
switch(arity){
case 2: goto graph_member_2entry;
default: goto allfail;
}
vertex:
switch(arity){
case 2: goto vertex_2entry;
default: goto allfail;
}
edge:
switch(arity){
case 3: goto edge_3entry;
default: goto allfail;
}
graph_type:
switch(arity){
case 2: goto graph_type_2entry;
default: goto allfail;
}
adjacent:
switch(arity){
case 3: goto adjacent_3entry;
default: goto allfail;
}
graph_path:
switch(arity){
case 4: goto graph_path_4entry;
default: goto allfail;
}
connected:
switch(arity){
case 1: goto connected_1entry;
default: goto allfail;
}
strongly_connected:
switch(arity){
case 1: goto strongly_connected_1entry;
default: goto allfail;
}
graph_not:
switch(arity){
case 1: goto graph_not_1entry;
default: goto allfail;
}
graph_forall:
switch(arity){
case 2: goto graph_forall_2entry;
default: goto allfail;
}
graph_counterexample:
switch(arity){
case 2: goto graph_counterexample_2entry;
default: goto allfail;
}
graph_vertex_pair:
switch(arity){
case 3: goto graph_vertex_pair_3entry;
default: goto allfail;
}
graph_distinct_vertices:
switch(arity){
case 3: goto graph_distinct_vertices_3entry;
default: goto allfail;
}
graph_mutual_path:
switch(arity){
case 3: goto graph_mutual_path_3entry;
default: goto allfail;
}
complete:
switch(arity){
case 1: goto complete_1entry;
default: goto allfail;
}
generate_kn:
switch(arity){
case 2: goto generate_kn_2entry;
default: goto allfail;
}
graph_numlist:
switch(arity){
case 3: goto graph_numlist_3entry;
default: goto allfail;
}
reverse_graph:
switch(arity){
case 2: goto reverse_graph_2entry;
default: goto allfail;
}
graph_reverse_graph1:
switch(arity){
case 2: goto graph_reverse_graph1_2entry;
default: goto allfail;
}
dijkstra:
switch(arity){
case 4: goto dijkstra_4entry;
default: goto allfail;
}
graph_dijkstra1:
switch(arity){
case 5: goto graph_dijkstra1_5entry;
default: goto allfail;
}
graph_dijkstra2:
switch(arity){
case 4: goto graph_dijkstra2_4entry;
default: goto allfail;
}
graph_dijkstra3:
switch(arity){
case 3: goto graph_dijkstra3_3entry;
default: goto allfail;
}
graph_init:
switch(arity){
case 2: goto graph_init_2entry;
default: goto allfail;
}
graph_new:
switch(arity){
case 2: goto graph_new_2entry;
default: goto allfail;
}
graph_get_shortest:
switch(arity){
case 3: goto graph_get_shortest_3entry;
default: goto allfail;
}
graph_add_candidate:
switch(arity){
case 3: goto graph_add_candidate_3entry;
default: goto allfail;
}
graph_add_candidate1:
switch(arity){
case 5: goto graph_add_candidate1_5entry;
default: goto allfail;
}
graph_member1:
switch(arity){
case 2: goto graph_member1_2entry;
default: goto allfail;
}
graph_subset:
switch(arity){
case 2: goto graph_subset_2entry;
default: goto allfail;
}
scc:
switch(arity){
case 2: goto scc_2entry;
default: goto allfail;
}
graph_scc1:
switch(arity){
case 4: goto graph_scc1_4entry;
default: goto allfail;
}
graph_regist:
switch(arity){
case 3: goto graph_regist_3entry;
default: goto allfail;
}
graph_regist1:
switch(arity){
case 3: goto graph_regist1_3entry;
default: goto allfail;
}
graph_compile:
switch(arity){
case 1: goto graph_compile_1entry;
default: goto allfail;
}
graph_compile1:
switch(arity){
case 2: goto graph_compile1_2entry;
default: goto allfail;
}
graph_compile2:
switch(arity){
case 2: goto graph_compile2_2entry;
default: goto allfail;
}
topsort:
switch(arity){
case 2: goto topsort_2entry;
default: goto allfail;
}
graph_topsort1:
switch(arity){
case 4: goto graph_topsort1_4entry;
default: goto allfail;
}
graph_assemble:
switch(arity){
case 1: goto graph_assemble_1entry;
default: goto allfail;
}
graph_assemble1:
switch(arity){
case 2: goto graph_assemble1_2entry;
default: goto allfail;
}
graph_reverse:
switch(arity){
case 2: goto graph_reverse_2entry;
default: goto allfail;
}
dag:
switch(arity){
case 1: goto dag_1entry;
default: goto allfail;
}
graph_member_2entry:
if(!call_flag[th]){pc[th] = Scons(Smake_nondet(&&graph_member_2,-1,th),NIL,th);
Ssave_arg(arglist,th);
} else {
i = pc[th] = Sreplace(pc[th],Smake_nondet(&&graph_member_2,-1,th),th);
Ssave_arg(arglist,th);
return(i);
}
graph_member_2:
Sinc_proof(th);
switch(clause){
case 0:Sset_state(th);goto graph_member_2_0;
case 1:goto graph_member_2_1;
case 2:goto graph_member_2_2;
default: goto allfail;
}
vertex_2entry:
if(!call_flag[th]){pc[th] = Scons(Smake_nondet(&&vertex_2,-1,th),NIL,th);
Ssave_arg(arglist,th);
} else {
i = pc[th] = Sreplace(pc[th],Smake_nondet(&&vertex_2,-1,th),th);
Ssave_arg(arglist,th);
return(i);
}
vertex_2:
Sinc_proof(th);
switch(clause){
case 0:Sset_state(th);goto vertex_2_0;
case 1:goto vertex_2_1;
default: goto allfail;
}
edge_3entry:
if(!call_flag[th]){pc[th] = Scons(Smake_nondet(&&edge_3,-1,th),NIL,th);
Ssave_arg(arglist,th);
} else {
i = pc[th] = Sreplace(pc[th],Smake_nondet(&&edge_3,-1,th),th);
Ssave_arg(arglist,th);
return(i);
}
edge_3:
Sinc_proof(th);
switch(clause){
case 0:Sset_state(th);goto edge_3_0;
case 1:goto edge_3_1;
case 2:goto edge_3_2;
case 3:goto edge_3_3;
case 4:goto edge_3_4;
default: goto allfail;
}
graph_type_2entry:
if(!call_flag[th]){pc[th] = Scons(Smake_nondet(&&graph_type_2,-1,th),NIL,th);
Ssave_arg(arglist,th);
} else {
i = pc[th] = Sreplace(pc[th],Smake_nondet(&&graph_type_2,-1,th),th);
Ssave_arg(arglist,th);
return(i);
}
graph_type_2:
Sinc_proof(th);
switch(clause){
case 0:Sset_state(th);goto graph_type_2_0;
case 1:goto graph_type_2_1;
case 2:goto graph_type_2_2;
case 3:goto graph_type_2_3;
case 4:goto graph_type_2_4;
default: goto allfail;
}
adjacent_3entry:
if(!call_flag[th]){pc[th] = Scons(Smake_nondet(&&adjacent_3,-1,th),NIL,th);
Ssave_arg(arglist,th);
} else {
i = pc[th] = Sreplace(pc[th],Smake_nondet(&&adjacent_3,-1,th),th);
Ssave_arg(arglist,th);
return(i);
}
adjacent_3:
Sinc_proof(th);
switch(clause){
case 0:Sset_state(th);goto adjacent_3_0;
case 1:goto adjacent_3_1;
case 2:goto adjacent_3_2;
default: goto allfail;
}
graph_path_4entry:
if(!call_flag[th]){pc[th] = Scons(Smake_nondet(&&graph_path_4,-1,th),NIL,th);
Ssave_arg(arglist,th);
} else {
i = pc[th] = Sreplace(pc[th],Smake_nondet(&&graph_path_4,-1,th),th);
Ssave_arg(arglist,th);
return(i);
}
graph_path_4:
Sinc_proof(th);
switch(clause){
case 0:Sset_state(th);goto graph_path_4_0;
case 1:goto graph_path_4_1;
case 2:goto graph_path_4_2;
default: goto allfail;
}
connected_1entry:
if(!call_flag[th]){pc[th] = Scons(Smake_nondet(&&connected_1,-1,th),NIL,th);
Ssave_arg(arglist,th);
} else {
i = pc[th] = Sreplace(pc[th],Smake_nondet(&&connected_1,-1,th),th);
Ssave_arg(arglist,th);
return(i);
}
connected_1:
Sinc_proof(th);
switch(clause){
case 0:Sset_state(th);goto connected_1_0;
case 1:goto connected_1_1;
default: goto allfail;
}
strongly_connected_1entry:
if(!call_flag[th]){pc[th] = Scons(Smake_nondet(&&strongly_connected_1,-1,th),NIL,th);
Ssave_arg(arglist,th);
} else {
i = pc[th] = Sreplace(pc[th],Smake_nondet(&&strongly_connected_1,-1,th),th);
Ssave_arg(arglist,th);
return(i);
}
strongly_connected_1:
Sinc_proof(th);
switch(clause){
case 0:Sset_state(th);goto strongly_connected_1_0;
case 1:goto strongly_connected_1_1;
default: goto allfail;
}
graph_not_1entry:
if(!call_flag[th]){pc[th] = Scons(Smake_nondet(&&graph_not_1,-1,th),NIL,th);
Ssave_arg(arglist,th);
} else {
i = pc[th] = Sreplace(pc[th],Smake_nondet(&&graph_not_1,-1,th),th);
Ssave_arg(arglist,th);
return(i);
}
graph_not_1:
Sinc_proof(th);
switch(clause){
case 0:Sset_state(th);goto graph_not_1_0;
case 1:goto graph_not_1_1;
case 2:goto graph_not_1_2;
default: goto allfail;
}
graph_forall_2entry:
if(!call_flag[th]){pc[th] = Scons(Smake_nondet(&&graph_forall_2,-1,th),NIL,th);
Ssave_arg(arglist,th);
} else {
i = pc[th] = Sreplace(pc[th],Smake_nondet(&&graph_forall_2,-1,th),th);
Ssave_arg(arglist,th);
return(i);
}
graph_forall_2:
Sinc_proof(th);
switch(clause){
case 0:Sset_state(th);goto graph_forall_2_0;
case 1:goto graph_forall_2_1;
default: goto allfail;
}
graph_counterexample_2entry:
if(!call_flag[th]){pc[th] = Scons(Smake_nondet(&&graph_counterexample_2,-1,th),NIL,th);
Ssave_arg(arglist,th);
} else {
i = pc[th] = Sreplace(pc[th],Smake_nondet(&&graph_counterexample_2,-1,th),th);
Ssave_arg(arglist,th);
return(i);
}
graph_counterexample_2:
Sinc_proof(th);
switch(clause){
case 0:Sset_state(th);goto graph_counterexample_2_0;
case 1:goto graph_counterexample_2_1;
default: goto allfail;
}
graph_vertex_pair_3entry:
if(!call_flag[th]){pc[th] = Scons(Smake_nondet(&&graph_vertex_pair_3,-1,th),NIL,th);
Ssave_arg(arglist,th);
} else {
i = pc[th] = Sreplace(pc[th],Smake_nondet(&&graph_vertex_pair_3,-1,th),th);
Ssave_arg(arglist,th);
return(i);
}
graph_vertex_pair_3:
Sinc_proof(th);
switch(clause){
case 0:Sset_state(th);goto graph_vertex_pair_3_0;
case 1:goto graph_vertex_pair_3_1;
default: goto allfail;
}
graph_distinct_vertices_3entry:
if(!call_flag[th]){pc[th] = Scons(Smake_nondet(&&graph_distinct_vertices_3,-1,th),NIL,th);
Ssave_arg(arglist,th);
} else {
i = pc[th] = Sreplace(pc[th],Smake_nondet(&&graph_distinct_vertices_3,-1,th),th);
Ssave_arg(arglist,th);
return(i);
}
graph_distinct_vertices_3:
Sinc_proof(th);
switch(clause){
case 0:Sset_state(th);goto graph_distinct_vertices_3_0;
case 1:goto graph_distinct_vertices_3_1;
default: goto allfail;
}
graph_mutual_path_3entry:
if(!call_flag[th]){pc[th] = Scons(Smake_nondet(&&graph_mutual_path_3,-1,th),NIL,th);
Ssave_arg(arglist,th);
} else {
i = pc[th] = Sreplace(pc[th],Smake_nondet(&&graph_mutual_path_3,-1,th),th);
Ssave_arg(arglist,th);
return(i);
}
graph_mutual_path_3:
Sinc_proof(th);
switch(clause){
case 0:Sset_state(th);goto graph_mutual_path_3_0;
case 1:goto graph_mutual_path_3_1;
default: goto allfail;
}
complete_1entry:
if(!call_flag[th]){pc[th] = Scons(Smake_nondet(&&complete_1,-1,th),NIL,th);
Ssave_arg(arglist,th);
} else {
i = pc[th] = Sreplace(pc[th],Smake_nondet(&&complete_1,-1,th),th);
Ssave_arg(arglist,th);
return(i);
}
complete_1:
Sinc_proof(th);
switch(clause){
case 0:Sset_state(th);goto complete_1_0;
case 1:goto complete_1_1;
default: goto allfail;
}
generate_kn_2entry:
if(!call_flag[th]){pc[th] = Scons(Smake_nondet(&&generate_kn_2,-1,th),NIL,th);
Ssave_arg(arglist,th);
} else {
i = pc[th] = Sreplace(pc[th],Smake_nondet(&&generate_kn_2,-1,th),th);
Ssave_arg(arglist,th);
return(i);
}
generate_kn_2:
Sinc_proof(th);
switch(clause){
case 0:Sset_state(th);goto generate_kn_2_0;
case 1:goto generate_kn_2_1;
default: goto allfail;
}
graph_numlist_3entry:
if(!call_flag[th]){pc[th] = Scons(Smake_nondet(&&graph_numlist_3,-1,th),NIL,th);
Ssave_arg(arglist,th);
} else {
i = pc[th] = Sreplace(pc[th],Smake_nondet(&&graph_numlist_3,-1,th),th);
Ssave_arg(arglist,th);
return(i);
}
graph_numlist_3:
Sinc_proof(th);
switch(clause){
case 0:Sset_state(th);goto graph_numlist_3_0;
case 1:goto graph_numlist_3_1;
case 2:goto graph_numlist_3_2;
default: goto allfail;
}
reverse_graph_2entry:
if(!call_flag[th]){pc[th] = Scons(Smake_nondet(&&reverse_graph_2,-1,th),NIL,th);
Ssave_arg(arglist,th);
} else {
i = pc[th] = Sreplace(pc[th],Smake_nondet(&&reverse_graph_2,-1,th),th);
Ssave_arg(arglist,th);
return(i);
}
reverse_graph_2:
Sinc_proof(th);
switch(clause){
case 0:Sset_state(th);goto reverse_graph_2_0;
case 1:goto reverse_graph_2_1;
default: goto allfail;
}
graph_reverse_graph1_2entry:
if(!call_flag[th]){pc[th] = Scons(Smake_nondet(&&graph_reverse_graph1_2,-1,th),NIL,th);
Ssave_arg(arglist,th);
} else {
i = pc[th] = Sreplace(pc[th],Smake_nondet(&&graph_reverse_graph1_2,-1,th),th);
Ssave_arg(arglist,th);
return(i);
}
graph_reverse_graph1_2:
Sinc_proof(th);
switch(clause){
case 0:Sset_state(th);goto graph_reverse_graph1_2_0;
case 1:goto graph_reverse_graph1_2_1;
case 2:goto graph_reverse_graph1_2_2;
default: goto allfail;
}
dijkstra_4entry:
if(!call_flag[th]){pc[th] = Scons(Smake_nondet(&&dijkstra_4,-1,th),NIL,th);
Ssave_arg(arglist,th);
} else {
i = pc[th] = Sreplace(pc[th],Smake_nondet(&&dijkstra_4,-1,th),th);
Ssave_arg(arglist,th);
return(i);
}
dijkstra_4:
Sinc_proof(th);
switch(clause){
case 0:Sset_state(th);goto dijkstra_4_0;
case 1:goto dijkstra_4_1;
default: goto allfail;
}
graph_dijkstra1_5entry:
if(!call_flag[th]){pc[th] = Scons(Smake_nondet(&&graph_dijkstra1_5,-1,th),NIL,th);
Ssave_arg(arglist,th);
} else {
i = pc[th] = Sreplace(pc[th],Smake_nondet(&&graph_dijkstra1_5,-1,th),th);
Ssave_arg(arglist,th);
return(i);
}
graph_dijkstra1_5:
Sinc_proof(th);
switch(clause){
case 0:Sset_state(th);goto graph_dijkstra1_5_0;
case 1:goto graph_dijkstra1_5_1;
case 2:goto graph_dijkstra1_5_2;
default: goto allfail;
}
graph_dijkstra2_4entry:
if(!call_flag[th]){pc[th] = Scons(Smake_nondet(&&graph_dijkstra2_4,-1,th),NIL,th);
Ssave_arg(arglist,th);
} else {
i = pc[th] = Sreplace(pc[th],Smake_nondet(&&graph_dijkstra2_4,-1,th),th);
Ssave_arg(arglist,th);
return(i);
}
graph_dijkstra2_4:
Sinc_proof(th);
switch(clause){
case 0:Sset_state(th);goto graph_dijkstra2_4_0;
case 1:goto graph_dijkstra2_4_1;
case 2:goto graph_dijkstra2_4_2;
case 3:goto graph_dijkstra2_4_3;
default: goto allfail;
}
graph_dijkstra3_3entry:
if(!call_flag[th]){pc[th] = Scons(Smake_nondet(&&graph_dijkstra3_3,-1,th),NIL,th);
Ssave_arg(arglist,th);
} else {
i = pc[th] = Sreplace(pc[th],Smake_nondet(&&graph_dijkstra3_3,-1,th),th);
Ssave_arg(arglist,th);
return(i);
}
graph_dijkstra3_3:
Sinc_proof(th);
switch(clause){
case 0:Sset_state(th);goto graph_dijkstra3_3_0;
case 1:goto graph_dijkstra3_3_1;
case 2:goto graph_dijkstra3_3_2;
case 3:goto graph_dijkstra3_3_3;
case 4:goto graph_dijkstra3_3_4;
case 5:goto graph_dijkstra3_3_5;
default: goto allfail;
}
graph_init_2entry:
if(!call_flag[th]){pc[th] = Scons(Smake_nondet(&&graph_init_2,-1,th),NIL,th);
Ssave_arg(arglist,th);
} else {
i = pc[th] = Sreplace(pc[th],Smake_nondet(&&graph_init_2,-1,th),th);
Ssave_arg(arglist,th);
return(i);
}
graph_init_2:
Sinc_proof(th);
switch(clause){
case 0:Sset_state(th);goto graph_init_2_0;
case 1:goto graph_init_2_1;
default: goto allfail;
}
graph_new_2entry:
if(!call_flag[th]){pc[th] = Scons(Smake_nondet(&&graph_new_2,-1,th),NIL,th);
Ssave_arg(arglist,th);
} else {
i = pc[th] = Sreplace(pc[th],Smake_nondet(&&graph_new_2,-1,th),th);
Ssave_arg(arglist,th);
return(i);
}
graph_new_2:
Sinc_proof(th);
switch(clause){
case 0:Sset_state(th);goto graph_new_2_0;
case 1:goto graph_new_2_1;
case 2:goto graph_new_2_2;
case 3:goto graph_new_2_3;
default: goto allfail;
}
graph_get_shortest_3entry:
if(!call_flag[th]){pc[th] = Scons(Smake_nondet(&&graph_get_shortest_3,-1,th),NIL,th);
Ssave_arg(arglist,th);
} else {
i = pc[th] = Sreplace(pc[th],Smake_nondet(&&graph_get_shortest_3,-1,th),th);
Ssave_arg(arglist,th);
return(i);
}
graph_get_shortest_3:
Sinc_proof(th);
switch(clause){
case 0:Sset_state(th);goto graph_get_shortest_3_0;
case 1:goto graph_get_shortest_3_1;
case 2:goto graph_get_shortest_3_2;
case 3:goto graph_get_shortest_3_3;
case 4:goto graph_get_shortest_3_4;
default: goto allfail;
}
graph_add_candidate_3entry:
if(!call_flag[th]){pc[th] = Scons(Smake_nondet(&&graph_add_candidate_3,-1,th),NIL,th);
Ssave_arg(arglist,th);
} else {
i = pc[th] = Sreplace(pc[th],Smake_nondet(&&graph_add_candidate_3,-1,th),th);
Ssave_arg(arglist,th);
return(i);
}
graph_add_candidate_3:
Sinc_proof(th);
switch(clause){
case 0:Sset_state(th);goto graph_add_candidate_3_0;
case 1:goto graph_add_candidate_3_1;
default: goto allfail;
}
graph_add_candidate1_5entry:
if(!call_flag[th]){pc[th] = Scons(Smake_nondet(&&graph_add_candidate1_5,-1,th),NIL,th);
Ssave_arg(arglist,th);
} else {
i = pc[th] = Sreplace(pc[th],Smake_nondet(&&graph_add_candidate1_5,-1,th),th);
Ssave_arg(arglist,th);
return(i);
}
graph_add_candidate1_5:
Sinc_proof(th);
switch(clause){
case 0:Sset_state(th);goto graph_add_candidate1_5_0;
case 1:goto graph_add_candidate1_5_1;
case 2:goto graph_add_candidate1_5_2;
case 3:goto graph_add_candidate1_5_3;
default: goto allfail;
}
graph_member1_2entry:
if(!call_flag[th]){pc[th] = Scons(Smake_nondet(&&graph_member1_2,-1,th),NIL,th);
Ssave_arg(arglist,th);
} else {
i = pc[th] = Sreplace(pc[th],Smake_nondet(&&graph_member1_2,-1,th),th);
Ssave_arg(arglist,th);
return(i);
}
graph_member1_2:
Sinc_proof(th);
switch(clause){
case 0:Sset_state(th);goto graph_member1_2_0;
case 1:goto graph_member1_2_1;
default: goto allfail;
}
graph_subset_2entry:
if(!call_flag[th]){pc[th] = Scons(Smake_nondet(&&graph_subset_2,-1,th),NIL,th);
Ssave_arg(arglist,th);
} else {
i = pc[th] = Sreplace(pc[th],Smake_nondet(&&graph_subset_2,-1,th),th);
Ssave_arg(arglist,th);
return(i);
}
graph_subset_2:
Sinc_proof(th);
switch(clause){
case 0:Sset_state(th);goto graph_subset_2_0;
case 1:goto graph_subset_2_1;
case 2:goto graph_subset_2_2;
case 3:goto graph_subset_2_3;
default: goto allfail;
}
scc_2entry:
if(!call_flag[th]){pc[th] = Scons(Smake_nondet(&&scc_2,-1,th),NIL,th);
Ssave_arg(arglist,th);
} else {
i = pc[th] = Sreplace(pc[th],Smake_nondet(&&scc_2,-1,th),th);
Ssave_arg(arglist,th);
return(i);
}
scc_2:
Sinc_proof(th);
switch(clause){
case 0:Sset_state(th);goto scc_2_0;
case 1:goto scc_2_1;
case 2:goto scc_2_2;
default: goto allfail;
}
graph_scc1_4entry:
if(!call_flag[th]){pc[th] = Scons(Smake_nondet(&&graph_scc1_4,-1,th),NIL,th);
Ssave_arg(arglist,th);
} else {
i = pc[th] = Sreplace(pc[th],Smake_nondet(&&graph_scc1_4,-1,th),th);
Ssave_arg(arglist,th);
return(i);
}
graph_scc1_4:
Sinc_proof(th);
switch(clause){
case 0:Sset_state(th);goto graph_scc1_4_0;
case 1:goto graph_scc1_4_1;
case 2:goto graph_scc1_4_2;
case 3:goto graph_scc1_4_3;
default: goto allfail;
}
graph_regist_3entry:
if(!call_flag[th]){pc[th] = Scons(Smake_nondet(&&graph_regist_3,-1,th),NIL,th);
Ssave_arg(arglist,th);
} else {
i = pc[th] = Sreplace(pc[th],Smake_nondet(&&graph_regist_3,-1,th),th);
Ssave_arg(arglist,th);
return(i);
}
graph_regist_3:
Sinc_proof(th);
switch(clause){
case 0:Sset_state(th);goto graph_regist_3_0;
case 1:goto graph_regist_3_1;
default: goto allfail;
}
graph_regist1_3entry:
if(!call_flag[th]){pc[th] = Scons(Smake_nondet(&&graph_regist1_3,-1,th),NIL,th);
Ssave_arg(arglist,th);
} else {
i = pc[th] = Sreplace(pc[th],Smake_nondet(&&graph_regist1_3,-1,th),th);
Ssave_arg(arglist,th);
return(i);
}
graph_regist1_3:
Sinc_proof(th);
switch(clause){
case 0:Sset_state(th);goto graph_regist1_3_0;
case 1:goto graph_regist1_3_1;
case 2:goto graph_regist1_3_2;
default: goto allfail;
}
graph_compile_1entry:
if(!call_flag[th]){pc[th] = Scons(Smake_nondet(&&graph_compile_1,-1,th),NIL,th);
Ssave_arg(arglist,th);
} else {
i = pc[th] = Sreplace(pc[th],Smake_nondet(&&graph_compile_1,-1,th),th);
Ssave_arg(arglist,th);
return(i);
}
graph_compile_1:
Sinc_proof(th);
switch(clause){
case 0:Sset_state(th);goto graph_compile_1_0;
case 1:goto graph_compile_1_1;
default: goto allfail;
}
graph_compile1_2entry:
if(!call_flag[th]){pc[th] = Scons(Smake_nondet(&&graph_compile1_2,-1,th),NIL,th);
Ssave_arg(arglist,th);
} else {
i = pc[th] = Sreplace(pc[th],Smake_nondet(&&graph_compile1_2,-1,th),th);
Ssave_arg(arglist,th);
return(i);
}
graph_compile1_2:
Sinc_proof(th);
switch(clause){
case 0:Sset_state(th);goto graph_compile1_2_0;
case 1:goto graph_compile1_2_1;
case 2:goto graph_compile1_2_2;
case 3:goto graph_compile1_2_3;
default: goto allfail;
}
graph_compile2_2entry:
if(!call_flag[th]){pc[th] = Scons(Smake_nondet(&&graph_compile2_2,-1,th),NIL,th);
Ssave_arg(arglist,th);
} else {
i = pc[th] = Sreplace(pc[th],Smake_nondet(&&graph_compile2_2,-1,th),th);
Ssave_arg(arglist,th);
return(i);
}
graph_compile2_2:
Sinc_proof(th);
switch(clause){
case 0:Sset_state(th);goto graph_compile2_2_0;
case 1:goto graph_compile2_2_1;
case 2:goto graph_compile2_2_2;
case 3:goto graph_compile2_2_3;
default: goto allfail;
}
topsort_2entry:
if(!call_flag[th]){pc[th] = Scons(Smake_nondet(&&topsort_2,-1,th),NIL,th);
Ssave_arg(arglist,th);
} else {
i = pc[th] = Sreplace(pc[th],Smake_nondet(&&topsort_2,-1,th),th);
Ssave_arg(arglist,th);
return(i);
}
topsort_2:
Sinc_proof(th);
switch(clause){
case 0:Sset_state(th);goto topsort_2_0;
case 1:goto topsort_2_1;
case 2:goto topsort_2_2;
default: goto allfail;
}
graph_topsort1_4entry:
if(!call_flag[th]){pc[th] = Scons(Smake_nondet(&&graph_topsort1_4,-1,th),NIL,th);
Ssave_arg(arglist,th);
} else {
i = pc[th] = Sreplace(pc[th],Smake_nondet(&&graph_topsort1_4,-1,th),th);
Ssave_arg(arglist,th);
return(i);
}
graph_topsort1_4:
Sinc_proof(th);
switch(clause){
case 0:Sset_state(th);goto graph_topsort1_4_0;
case 1:goto graph_topsort1_4_1;
case 2:goto graph_topsort1_4_2;
default: goto allfail;
}
graph_assemble_1entry:
if(!call_flag[th]){pc[th] = Scons(Smake_nondet(&&graph_assemble_1,-1,th),NIL,th);
Ssave_arg(arglist,th);
} else {
i = pc[th] = Sreplace(pc[th],Smake_nondet(&&graph_assemble_1,-1,th),th);
Ssave_arg(arglist,th);
return(i);
}
graph_assemble_1:
Sinc_proof(th);
switch(clause){
case 0:Sset_state(th);goto graph_assemble_1_0;
case 1:goto graph_assemble_1_1;
default: goto allfail;
}
graph_assemble1_2entry:
if(!call_flag[th]){pc[th] = Scons(Smake_nondet(&&graph_assemble1_2,-1,th),NIL,th);
Ssave_arg(arglist,th);
} else {
i = pc[th] = Sreplace(pc[th],Smake_nondet(&&graph_assemble1_2,-1,th),th);
Ssave_arg(arglist,th);
return(i);
}
graph_assemble1_2:
Sinc_proof(th);
switch(clause){
case 0:Sset_state(th);goto graph_assemble1_2_0;
case 1:goto graph_assemble1_2_1;
case 2:goto graph_assemble1_2_2;
case 3:goto graph_assemble1_2_3;
default: goto allfail;
}
graph_reverse_2entry:
if(!call_flag[th]){pc[th] = Scons(Smake_nondet(&&graph_reverse_2,-1,th),NIL,th);
Ssave_arg(arglist,th);
} else {
i = pc[th] = Sreplace(pc[th],Smake_nondet(&&graph_reverse_2,-1,th),th);
Ssave_arg(arglist,th);
return(i);
}
graph_reverse_2:
Sinc_proof(th);
switch(clause){
case 0:Sset_state(th);goto graph_reverse_2_0;
case 1:goto graph_reverse_2_1;
case 2:goto graph_reverse_2_2;
default: goto allfail;
}
dag_1entry:
if(!call_flag[th]){pc[th] = Scons(Smake_nondet(&&dag_1,-1,th),NIL,th);
Ssave_arg(arglist,th);
} else {
i = pc[th] = Sreplace(pc[th],Smake_nondet(&&dag_1,-1,th),th);
Ssave_arg(arglist,th);
return(i);
}
dag_1:
Sinc_proof(th);
switch(clause){
case 0:Sset_state(th);goto dag_1_0;
case 1:goto dag_1_1;
default: goto allfail;
}
graph_member_2_0:
arg1 = Jcar(arglist);
arg2 = Jnth(arglist,2);
Srelease(th);
varX = Jmakevariant(th);
anoV = Jmakevariant(th);
Sinc_choice(th);
if(Junify_var(arg1,varX,th) == YES && Junify_pair(arg2,Jwlistcons(varX,Jmakevariant(th),th),th) == YES)
{
goto success;
}
graph_member_2_1:
arg1 = Jcar(arglist);
arg2 = Jnth(arglist,2);
Srelease(th);
varX = Jmakevariant(th);
anoV = Jmakevariant(th);
varXs = Jmakevariant(th);
Sinc_choice(th);
if(Junify_var(arg1,varX,th) == YES && Junify_pair(arg2,Jwlistcons(Jmakevariant(th),varXs,th),th) == YES)
{
graph_member_2_1_0_join:
arglist = Jwlistcons(varX,Jwlistcons(varXs,NIL,th),th);
body[0][th] = Smake_nondet(&&graph_member_2_1_0,0,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = varX;
proof_obj[op[th]][1][th] = anoV;
proof_obj[op[th]][2][th] = varXs;
goto graph_member_2_1_1_join;
graph_member_2_1_0:
varX= proof_obj[Sentity(pc[th],th)][0][th];
anoV= proof_obj[Sentity(pc[th],th)][1][th];
varXs= proof_obj[Sentity(pc[th],th)][2][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto graph_member_2;

graph_member_2_1_1_join:
front = Sfront(pc[th],th);
back = Sback(pc[th],th);
for(i=0;i>=0;i--){if(Sprotect(pc[th],th)) Sset_protect(body[i][th],th);
back = Scons(body[i][th],back,th);}
Sconc(front,back,th);
pc[th] = back; Srepair(pc[th],th);
goto loop;
}
graph_member_2_2:
Srelease(th);
goto allfail;

vertex_2_0:
arg1 = Jcar(arglist);
arg2 = Jnth(arglist,2);
Srelease(th);
varVs = Jmakevariant(th);
varG = Jmakevariant(th);
varV = Jmakevariant(th);
Sinc_choice(th);
if(Junify_var(arg1,varG,th) == YES && Junify_var(arg2,varV,th) == YES)
{
vertex_2_0_0_join:
arglist = Jwlistcons(1073741825,Jwlistcons(varG,Jwlistcons(varVs,NIL,th),th),th);
body[0][th] = Smake_det(&&vertex_2_0_0,0,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = varVs;
proof_obj[op[th]][1][th] = varG;
proof_obj[op[th]][2][th] = varV;
goto vertex_2_0_1_join;
vertex_2_0_0:
varVs= proof_obj[Sentity(pc[th],th)][0][th];
varG= proof_obj[Sentity(pc[th],th)][1][th];
varV= proof_obj[Sentity(pc[th],th)][2][th];
arglist = Sget_arg(th);
subr_number = 337;
if(Jcallsubr(subr_number,Jderef(arglist,th),NIL,th) == YES){
goto success;}
else goto failse;
vertex_2_0_1_join:
arglist = Jwlistcons(varV,Jwlistcons(varVs,NIL,th),th);
body[1][th] = Smake_nondet(&&vertex_2_0_1,1,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = varVs;
proof_obj[op[th]][1][th] = varG;
proof_obj[op[th]][2][th] = varV;
goto vertex_2_0_2_join;
vertex_2_0_1:
varVs= proof_obj[Sentity(pc[th],th)][0][th];
varG= proof_obj[Sentity(pc[th],th)][1][th];
varV= proof_obj[Sentity(pc[th],th)][2][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto graph_member_2;

vertex_2_0_2_join:
front = Sfront(pc[th],th);
back = Sback(pc[th],th);
for(i=1;i>=0;i--){if(Sprotect(pc[th],th)) Sset_protect(body[i][th],th);
back = Scons(body[i][th],back,th);}
Sconc(front,back,th);
pc[th] = back; Srepair(pc[th],th);
goto loop;
}
vertex_2_1:
Srelease(th);
goto allfail;

edge_3_0:
arg1 = Jcar(arglist);
arg2 = Jnth(arglist,2);
arg3 = Jnth(arglist,3);
Srelease(th);
varEs = Jmakevariant(th);
varG = Jmakevariant(th);
varU = Jmakevariant(th);
varV = Jmakevariant(th);
Sinc_choice(th);
if(Junify_var(arg1,varG,th) == YES && Junify_var(arg2,varU,th) == YES && Junify_var(arg3,varV,th) == YES)
{
edge_3_0_0_join:
arglist = Jwlistcons(1073741826,Jwlistcons(varG,Jwlistcons(varEs,NIL,th),th),th);
body[0][th] = Smake_det(&&edge_3_0_0,0,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = varEs;
proof_obj[op[th]][1][th] = varG;
proof_obj[op[th]][2][th] = varU;
proof_obj[op[th]][3][th] = varV;
goto edge_3_0_1_join;
edge_3_0_0:
varEs= proof_obj[Sentity(pc[th],th)][0][th];
varG= proof_obj[Sentity(pc[th],th)][1][th];
varU= proof_obj[Sentity(pc[th],th)][2][th];
varV= proof_obj[Sentity(pc[th],th)][3][th];
arglist = Sget_arg(th);
subr_number = 337;
if(Jcallsubr(subr_number,Jderef(arglist,th),NIL,th) == YES){
goto success;}
else goto failse;
edge_3_0_1_join:
arglist = Jwlistcons(varG,Jwlistcons(Jmakeconst("undirected"),NIL,th),th);
body[1][th] = Smake_nondet(&&edge_3_0_1,1,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = varEs;
proof_obj[op[th]][1][th] = varG;
proof_obj[op[th]][2][th] = varU;
proof_obj[op[th]][3][th] = varV;
goto edge_3_0_2_join;
edge_3_0_1:
varEs= proof_obj[Sentity(pc[th],th)][0][th];
varG= proof_obj[Sentity(pc[th],th)][1][th];
varU= proof_obj[Sentity(pc[th],th)][2][th];
varV= proof_obj[Sentity(pc[th],th)][3][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto graph_type_2;

edge_3_0_2_join:
arglist = Jwlistcons(Jwcons(Jmakepred("e"),Jwcons(varU,Jwcons(varV,NIL,th),th),th),Jwlistcons(varEs,NIL,th),th);
body[2][th] = Smake_nondet(&&edge_3_0_2,2,th);
Ssave_arg(arglist,th);
Sset_protect(body[2][th],th);
proof_obj[op[th]][0][th] = varEs;
proof_obj[op[th]][1][th] = varG;
proof_obj[op[th]][2][th] = varU;
proof_obj[op[th]][3][th] = varV;
goto edge_3_0_3_join;
edge_3_0_2:
varEs= proof_obj[Sentity(pc[th],th)][0][th];
varG= proof_obj[Sentity(pc[th],th)][1][th];
varU= proof_obj[Sentity(pc[th],th)][2][th];
varV= proof_obj[Sentity(pc[th],th)][3][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto graph_member_2;

edge_3_0_3_join:
front = Sfront(pc[th],th);
back = Sback(pc[th],th);
for(i=2;i>=0;i--){if(Sprotect(pc[th],th)) Sset_protect(body[i][th],th);
back = Scons(body[i][th],back,th);}
Sconc(front,back,th);
pc[th] = back; Srepair(pc[th],th);
goto loop;
}
edge_3_1:
arg1 = Jcar(arglist);
arg2 = Jnth(arglist,2);
arg3 = Jnth(arglist,3);
Srelease(th);
varEs = Jmakevariant(th);
varG = Jmakevariant(th);
varU = Jmakevariant(th);
varV = Jmakevariant(th);
Sinc_choice(th);
if(Junify_var(arg1,varG,th) == YES && Junify_var(arg2,varU,th) == YES && Junify_var(arg3,varV,th) == YES)
{
edge_3_1_0_join:
arglist = Jwlistcons(1073741826,Jwlistcons(varG,Jwlistcons(varEs,NIL,th),th),th);
body[0][th] = Smake_det(&&edge_3_1_0,0,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = varEs;
proof_obj[op[th]][1][th] = varG;
proof_obj[op[th]][2][th] = varU;
proof_obj[op[th]][3][th] = varV;
goto edge_3_1_1_join;
edge_3_1_0:
varEs= proof_obj[Sentity(pc[th],th)][0][th];
varG= proof_obj[Sentity(pc[th],th)][1][th];
varU= proof_obj[Sentity(pc[th],th)][2][th];
varV= proof_obj[Sentity(pc[th],th)][3][th];
arglist = Sget_arg(th);
subr_number = 337;
if(Jcallsubr(subr_number,Jderef(arglist,th),NIL,th) == YES){
goto success;}
else goto failse;
edge_3_1_1_join:
arglist = Jwlistcons(varG,Jwlistcons(Jmakeconst("directed"),NIL,th),th);
body[1][th] = Smake_nondet(&&edge_3_1_1,1,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = varEs;
proof_obj[op[th]][1][th] = varG;
proof_obj[op[th]][2][th] = varU;
proof_obj[op[th]][3][th] = varV;
goto edge_3_1_2_join;
edge_3_1_1:
varEs= proof_obj[Sentity(pc[th],th)][0][th];
varG= proof_obj[Sentity(pc[th],th)][1][th];
varU= proof_obj[Sentity(pc[th],th)][2][th];
varV= proof_obj[Sentity(pc[th],th)][3][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto graph_type_2;

edge_3_1_2_join:
arglist = Jwlistcons(Jwcons(Jmakepred("ed"),Jwcons(varU,Jwcons(varV,NIL,th),th),th),Jwlistcons(varEs,NIL,th),th);
body[2][th] = Smake_nondet(&&edge_3_1_2,2,th);
Ssave_arg(arglist,th);
Sset_protect(body[2][th],th);
proof_obj[op[th]][0][th] = varEs;
proof_obj[op[th]][1][th] = varG;
proof_obj[op[th]][2][th] = varU;
proof_obj[op[th]][3][th] = varV;
goto edge_3_1_3_join;
edge_3_1_2:
varEs= proof_obj[Sentity(pc[th],th)][0][th];
varG= proof_obj[Sentity(pc[th],th)][1][th];
varU= proof_obj[Sentity(pc[th],th)][2][th];
varV= proof_obj[Sentity(pc[th],th)][3][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto graph_member_2;

edge_3_1_3_join:
front = Sfront(pc[th],th);
back = Sback(pc[th],th);
for(i=2;i>=0;i--){if(Sprotect(pc[th],th)) Sset_protect(body[i][th],th);
back = Scons(body[i][th],back,th);}
Sconc(front,back,th);
pc[th] = back; Srepair(pc[th],th);
goto loop;
}
edge_3_2:
arg1 = Jcar(arglist);
arg2 = Jnth(arglist,2);
arg3 = Jnth(arglist,3);
Srelease(th);
anoV = Jmakevariant(th);
varEs = Jmakevariant(th);
varG = Jmakevariant(th);
varU = Jmakevariant(th);
varV = Jmakevariant(th);
Sinc_choice(th);
if(Junify_var(arg1,varG,th) == YES && Junify_var(arg2,varU,th) == YES && Junify_var(arg3,varV,th) == YES)
{
edge_3_2_0_join:
arglist = Jwlistcons(1073741826,Jwlistcons(varG,Jwlistcons(varEs,NIL,th),th),th);
body[0][th] = Smake_det(&&edge_3_2_0,0,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = anoV;
proof_obj[op[th]][1][th] = varEs;
proof_obj[op[th]][2][th] = varG;
proof_obj[op[th]][3][th] = varU;
proof_obj[op[th]][4][th] = varV;
goto edge_3_2_1_join;
edge_3_2_0:
anoV= proof_obj[Sentity(pc[th],th)][0][th];
varEs= proof_obj[Sentity(pc[th],th)][1][th];
varG= proof_obj[Sentity(pc[th],th)][2][th];
varU= proof_obj[Sentity(pc[th],th)][3][th];
varV= proof_obj[Sentity(pc[th],th)][4][th];
arglist = Sget_arg(th);
subr_number = 337;
if(Jcallsubr(subr_number,Jderef(arglist,th),NIL,th) == YES){
goto success;}
else goto failse;
edge_3_2_1_join:
arglist = Jwlistcons(varG,Jwlistcons(Jmakeconst("undirected_weight"),NIL,th),th);
body[1][th] = Smake_nondet(&&edge_3_2_1,1,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = anoV;
proof_obj[op[th]][1][th] = varEs;
proof_obj[op[th]][2][th] = varG;
proof_obj[op[th]][3][th] = varU;
proof_obj[op[th]][4][th] = varV;
goto edge_3_2_2_join;
edge_3_2_1:
anoV= proof_obj[Sentity(pc[th],th)][0][th];
varEs= proof_obj[Sentity(pc[th],th)][1][th];
varG= proof_obj[Sentity(pc[th],th)][2][th];
varU= proof_obj[Sentity(pc[th],th)][3][th];
varV= proof_obj[Sentity(pc[th],th)][4][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto graph_type_2;

edge_3_2_2_join:
arglist = Jwlistcons(Jwcons(Jmakepred("ew"),Jwcons(varU,Jwcons(varV,Jwcons(Jmakevariant(th),NIL,th),th),th),th),Jwlistcons(varEs,NIL,th),th);
body[2][th] = Smake_nondet(&&edge_3_2_2,2,th);
Ssave_arg(arglist,th);
Sset_protect(body[2][th],th);
proof_obj[op[th]][0][th] = anoV;
proof_obj[op[th]][1][th] = varEs;
proof_obj[op[th]][2][th] = varG;
proof_obj[op[th]][3][th] = varU;
proof_obj[op[th]][4][th] = varV;
goto edge_3_2_3_join;
edge_3_2_2:
anoV= proof_obj[Sentity(pc[th],th)][0][th];
varEs= proof_obj[Sentity(pc[th],th)][1][th];
varG= proof_obj[Sentity(pc[th],th)][2][th];
varU= proof_obj[Sentity(pc[th],th)][3][th];
varV= proof_obj[Sentity(pc[th],th)][4][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto graph_member_2;

edge_3_2_3_join:
front = Sfront(pc[th],th);
back = Sback(pc[th],th);
for(i=2;i>=0;i--){if(Sprotect(pc[th],th)) Sset_protect(body[i][th],th);
back = Scons(body[i][th],back,th);}
Sconc(front,back,th);
pc[th] = back; Srepair(pc[th],th);
goto loop;
}
edge_3_3:
arg1 = Jcar(arglist);
arg2 = Jnth(arglist,2);
arg3 = Jnth(arglist,3);
Srelease(th);
anoV = Jmakevariant(th);
varEs = Jmakevariant(th);
varG = Jmakevariant(th);
varU = Jmakevariant(th);
varV = Jmakevariant(th);
Sinc_choice(th);
if(Junify_var(arg1,varG,th) == YES && Junify_var(arg2,varU,th) == YES && Junify_var(arg3,varV,th) == YES)
{
edge_3_3_0_join:
arglist = Jwlistcons(1073741826,Jwlistcons(varG,Jwlistcons(varEs,NIL,th),th),th);
body[0][th] = Smake_det(&&edge_3_3_0,0,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = anoV;
proof_obj[op[th]][1][th] = varEs;
proof_obj[op[th]][2][th] = varG;
proof_obj[op[th]][3][th] = varU;
proof_obj[op[th]][4][th] = varV;
goto edge_3_3_1_join;
edge_3_3_0:
anoV= proof_obj[Sentity(pc[th],th)][0][th];
varEs= proof_obj[Sentity(pc[th],th)][1][th];
varG= proof_obj[Sentity(pc[th],th)][2][th];
varU= proof_obj[Sentity(pc[th],th)][3][th];
varV= proof_obj[Sentity(pc[th],th)][4][th];
arglist = Sget_arg(th);
subr_number = 337;
if(Jcallsubr(subr_number,Jderef(arglist,th),NIL,th) == YES){
goto success;}
else goto failse;
edge_3_3_1_join:
arglist = Jwlistcons(varG,Jwlistcons(Jmakeconst("directed_weight"),NIL,th),th);
body[1][th] = Smake_nondet(&&edge_3_3_1,1,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = anoV;
proof_obj[op[th]][1][th] = varEs;
proof_obj[op[th]][2][th] = varG;
proof_obj[op[th]][3][th] = varU;
proof_obj[op[th]][4][th] = varV;
goto edge_3_3_2_join;
edge_3_3_1:
anoV= proof_obj[Sentity(pc[th],th)][0][th];
varEs= proof_obj[Sentity(pc[th],th)][1][th];
varG= proof_obj[Sentity(pc[th],th)][2][th];
varU= proof_obj[Sentity(pc[th],th)][3][th];
varV= proof_obj[Sentity(pc[th],th)][4][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto graph_type_2;

edge_3_3_2_join:
arglist = Jwlistcons(Jwcons(Jmakepred("edw"),Jwcons(varU,Jwcons(varV,Jwcons(Jmakevariant(th),NIL,th),th),th),th),Jwlistcons(varEs,NIL,th),th);
body[2][th] = Smake_nondet(&&edge_3_3_2,2,th);
Ssave_arg(arglist,th);
Sset_protect(body[2][th],th);
proof_obj[op[th]][0][th] = anoV;
proof_obj[op[th]][1][th] = varEs;
proof_obj[op[th]][2][th] = varG;
proof_obj[op[th]][3][th] = varU;
proof_obj[op[th]][4][th] = varV;
goto edge_3_3_3_join;
edge_3_3_2:
anoV= proof_obj[Sentity(pc[th],th)][0][th];
varEs= proof_obj[Sentity(pc[th],th)][1][th];
varG= proof_obj[Sentity(pc[th],th)][2][th];
varU= proof_obj[Sentity(pc[th],th)][3][th];
varV= proof_obj[Sentity(pc[th],th)][4][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto graph_member_2;

edge_3_3_3_join:
front = Sfront(pc[th],th);
back = Sback(pc[th],th);
for(i=2;i>=0;i--){if(Sprotect(pc[th],th)) Sset_protect(body[i][th],th);
back = Scons(body[i][th],back,th);}
Sconc(front,back,th);
pc[th] = back; Srepair(pc[th],th);
goto loop;
}
edge_3_4:
Srelease(th);
goto allfail;

graph_type_2_0:
arg1 = Jcar(arglist);
arg2 = Jnth(arglist,2);
Srelease(th);
anoV = Jmakevariant(th);
varEs = Jmakevariant(th);
varG = Jmakevariant(th);
Sinc_choice(th);
if(Junify_var(arg1,varG,th) == YES && Junify_atom(arg2,Jmakeconst("undirected"),th) == YES)
{
graph_type_2_0_0_join:
arglist = Jwlistcons(1073741826,Jwlistcons(varG,Jwlistcons(Jwlistcons(Jwcons(Jmakepred("e"),Jwcons(Jmakevariant(th),Jwcons(Jmakevariant(th),NIL,th),th),th),varEs,th),NIL,th),th),th);
body[0][th] = Smake_det(&&graph_type_2_0_0,0,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = anoV;
proof_obj[op[th]][1][th] = varEs;
proof_obj[op[th]][2][th] = varG;
goto graph_type_2_0_1_join;
graph_type_2_0_0:
anoV= proof_obj[Sentity(pc[th],th)][0][th];
varEs= proof_obj[Sentity(pc[th],th)][1][th];
varG= proof_obj[Sentity(pc[th],th)][2][th];
arglist = Sget_arg(th);
subr_number = 337;
if(Jcallsubr(subr_number,Jderef(arglist,th),NIL,th) == YES){
goto success;}
else goto failse;
graph_type_2_0_1_join:
front = Sfront(pc[th],th);
back = Sback(pc[th],th);
for(i=0;i>=0;i--){if(Sprotect(pc[th],th)) Sset_protect(body[i][th],th);
back = Scons(body[i][th],back,th);}
Sconc(front,back,th);
pc[th] = back; Srepair(pc[th],th);
goto loop;
}
graph_type_2_1:
arg1 = Jcar(arglist);
arg2 = Jnth(arglist,2);
Srelease(th);
anoV = Jmakevariant(th);
varEs = Jmakevariant(th);
varG = Jmakevariant(th);
Sinc_choice(th);
if(Junify_var(arg1,varG,th) == YES && Junify_atom(arg2,Jmakeconst("undirected_weight"),th) == YES)
{
graph_type_2_1_0_join:
arglist = Jwlistcons(1073741826,Jwlistcons(varG,Jwlistcons(Jwlistcons(Jwcons(Jmakepred("ew"),Jwcons(Jmakevariant(th),Jwcons(Jmakevariant(th),Jwcons(Jmakevariant(th),NIL,th),th),th),th),varEs,th),NIL,th),th),th);
body[0][th] = Smake_det(&&graph_type_2_1_0,0,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = anoV;
proof_obj[op[th]][1][th] = varEs;
proof_obj[op[th]][2][th] = varG;
goto graph_type_2_1_1_join;
graph_type_2_1_0:
anoV= proof_obj[Sentity(pc[th],th)][0][th];
varEs= proof_obj[Sentity(pc[th],th)][1][th];
varG= proof_obj[Sentity(pc[th],th)][2][th];
arglist = Sget_arg(th);
subr_number = 337;
if(Jcallsubr(subr_number,Jderef(arglist,th),NIL,th) == YES){
goto success;}
else goto failse;
graph_type_2_1_1_join:
front = Sfront(pc[th],th);
back = Sback(pc[th],th);
for(i=0;i>=0;i--){if(Sprotect(pc[th],th)) Sset_protect(body[i][th],th);
back = Scons(body[i][th],back,th);}
Sconc(front,back,th);
pc[th] = back; Srepair(pc[th],th);
goto loop;
}
graph_type_2_2:
arg1 = Jcar(arglist);
arg2 = Jnth(arglist,2);
Srelease(th);
anoV = Jmakevariant(th);
varEs = Jmakevariant(th);
varG = Jmakevariant(th);
Sinc_choice(th);
if(Junify_var(arg1,varG,th) == YES && Junify_atom(arg2,Jmakeconst("directed"),th) == YES)
{
graph_type_2_2_0_join:
arglist = Jwlistcons(1073741826,Jwlistcons(varG,Jwlistcons(Jwlistcons(Jwcons(Jmakepred("ed"),Jwcons(Jmakevariant(th),Jwcons(Jmakevariant(th),NIL,th),th),th),varEs,th),NIL,th),th),th);
body[0][th] = Smake_det(&&graph_type_2_2_0,0,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = anoV;
proof_obj[op[th]][1][th] = varEs;
proof_obj[op[th]][2][th] = varG;
goto graph_type_2_2_1_join;
graph_type_2_2_0:
anoV= proof_obj[Sentity(pc[th],th)][0][th];
varEs= proof_obj[Sentity(pc[th],th)][1][th];
varG= proof_obj[Sentity(pc[th],th)][2][th];
arglist = Sget_arg(th);
subr_number = 337;
if(Jcallsubr(subr_number,Jderef(arglist,th),NIL,th) == YES){
goto success;}
else goto failse;
graph_type_2_2_1_join:
front = Sfront(pc[th],th);
back = Sback(pc[th],th);
for(i=0;i>=0;i--){if(Sprotect(pc[th],th)) Sset_protect(body[i][th],th);
back = Scons(body[i][th],back,th);}
Sconc(front,back,th);
pc[th] = back; Srepair(pc[th],th);
goto loop;
}
graph_type_2_3:
arg1 = Jcar(arglist);
arg2 = Jnth(arglist,2);
Srelease(th);
anoV = Jmakevariant(th);
varEs = Jmakevariant(th);
varG = Jmakevariant(th);
Sinc_choice(th);
if(Junify_var(arg1,varG,th) == YES && Junify_atom(arg2,Jmakeconst("directed_weight"),th) == YES)
{
graph_type_2_3_0_join:
arglist = Jwlistcons(1073741826,Jwlistcons(varG,Jwlistcons(Jwlistcons(Jwcons(Jmakepred("edw"),Jwcons(Jmakevariant(th),Jwcons(Jmakevariant(th),Jwcons(Jmakevariant(th),NIL,th),th),th),th),varEs,th),NIL,th),th),th);
body[0][th] = Smake_det(&&graph_type_2_3_0,0,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = anoV;
proof_obj[op[th]][1][th] = varEs;
proof_obj[op[th]][2][th] = varG;
goto graph_type_2_3_1_join;
graph_type_2_3_0:
anoV= proof_obj[Sentity(pc[th],th)][0][th];
varEs= proof_obj[Sentity(pc[th],th)][1][th];
varG= proof_obj[Sentity(pc[th],th)][2][th];
arglist = Sget_arg(th);
subr_number = 337;
if(Jcallsubr(subr_number,Jderef(arglist,th),NIL,th) == YES){
goto success;}
else goto failse;
graph_type_2_3_1_join:
front = Sfront(pc[th],th);
back = Sback(pc[th],th);
for(i=0;i>=0;i--){if(Sprotect(pc[th],th)) Sset_protect(body[i][th],th);
back = Scons(body[i][th],back,th);}
Sconc(front,back,th);
pc[th] = back; Srepair(pc[th],th);
goto loop;
}
graph_type_2_4:
Srelease(th);
goto allfail;

adjacent_3_0:
arg1 = Jcar(arglist);
arg2 = Jnth(arglist,2);
arg3 = Jnth(arglist,3);
Srelease(th);
varG = Jmakevariant(th);
varU = Jmakevariant(th);
varV = Jmakevariant(th);
Sinc_choice(th);
if(Junify_var(arg1,varG,th) == YES && Junify_var(arg2,varU,th) == YES && Junify_var(arg3,varV,th) == YES)
{
adjacent_3_0_0_join:
arglist = Jwlistcons(varG,Jwlistcons(varU,Jwlistcons(varV,NIL,th),th),th);
body[0][th] = Smake_nondet(&&adjacent_3_0_0,0,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = varG;
proof_obj[op[th]][1][th] = varU;
proof_obj[op[th]][2][th] = varV;
goto adjacent_3_0_1_join;
adjacent_3_0_0:
varG= proof_obj[Sentity(pc[th],th)][0][th];
varU= proof_obj[Sentity(pc[th],th)][1][th];
varV= proof_obj[Sentity(pc[th],th)][2][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto edge_3;

adjacent_3_0_1_join:
front = Sfront(pc[th],th);
back = Sback(pc[th],th);
for(i=0;i>=0;i--){if(Sprotect(pc[th],th)) Sset_protect(body[i][th],th);
back = Scons(body[i][th],back,th);}
Sconc(front,back,th);
pc[th] = back; Srepair(pc[th],th);
goto loop;
}
adjacent_3_1:
arg1 = Jcar(arglist);
arg2 = Jnth(arglist,2);
arg3 = Jnth(arglist,3);
Srelease(th);
varG = Jmakevariant(th);
varU = Jmakevariant(th);
varV = Jmakevariant(th);
Sinc_choice(th);
if(Junify_var(arg1,varG,th) == YES && Junify_var(arg2,varU,th) == YES && Junify_var(arg3,varV,th) == YES)
{
adjacent_3_1_0_join:
arglist = Jwlistcons(varG,Jwlistcons(varV,Jwlistcons(varU,NIL,th),th),th);
body[0][th] = Smake_nondet(&&adjacent_3_1_0,0,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = varG;
proof_obj[op[th]][1][th] = varU;
proof_obj[op[th]][2][th] = varV;
goto adjacent_3_1_1_join;
adjacent_3_1_0:
varG= proof_obj[Sentity(pc[th],th)][0][th];
varU= proof_obj[Sentity(pc[th],th)][1][th];
varV= proof_obj[Sentity(pc[th],th)][2][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto edge_3;

adjacent_3_1_1_join:
front = Sfront(pc[th],th);
back = Sback(pc[th],th);
for(i=0;i>=0;i--){if(Sprotect(pc[th],th)) Sset_protect(body[i][th],th);
back = Scons(body[i][th],back,th);}
Sconc(front,back,th);
pc[th] = back; Srepair(pc[th],th);
goto loop;
}
adjacent_3_2:
Srelease(th);
goto allfail;

graph_path_4_0:
arg1 = Jcar(arglist);
arg2 = Jnth(arglist,2);
arg3 = Jnth(arglist,3);
arg4 = Jnth(arglist,4);
Srelease(th);
varG = Jmakevariant(th);
varU = Jmakevariant(th);
varV = Jmakevariant(th);
Sinc_choice(th);
if(Junify_var(arg1,varG,th) == YES && Junify_var(arg2,varU,th) == YES && Junify_var(arg3,varV,th) == YES && Junify(arg4,Jwlistcons(varU,Jwlistcons(varV,NIL,th),th),th) == YES)
{
graph_path_4_0_0_join:
arglist = Jwlistcons(varG,Jwlistcons(varU,Jwlistcons(varV,NIL,th),th),th);
body[0][th] = Smake_nondet(&&graph_path_4_0_0,0,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = varG;
proof_obj[op[th]][1][th] = varU;
proof_obj[op[th]][2][th] = varV;
goto graph_path_4_0_1_join;
graph_path_4_0_0:
varG= proof_obj[Sentity(pc[th],th)][0][th];
varU= proof_obj[Sentity(pc[th],th)][1][th];
varV= proof_obj[Sentity(pc[th],th)][2][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto adjacent_3;

graph_path_4_0_1_join:
front = Sfront(pc[th],th);
back = Sback(pc[th],th);
for(i=0;i>=0;i--){if(Sprotect(pc[th],th)) Sset_protect(body[i][th],th);
back = Scons(body[i][th],back,th);}
Sconc(front,back,th);
pc[th] = back; Srepair(pc[th],th);
goto loop;
}
graph_path_4_1:
arg1 = Jcar(arglist);
arg2 = Jnth(arglist,2);
arg3 = Jnth(arglist,3);
arg4 = Jnth(arglist,4);
Srelease(th);
varW = Jmakevariant(th);
varG = Jmakevariant(th);
varV = Jmakevariant(th);
varU = Jmakevariant(th);
varP = Jmakevariant(th);
Sinc_choice(th);
if(Junify_var(arg1,varG,th) == YES && Junify_var(arg2,varU,th) == YES && Junify_var(arg3,varV,th) == YES && Junify_pair(arg4,Jwlistcons(varU,varP,th),th) == YES)
{
graph_path_4_1_0_join:
arglist = Jwlistcons(varG,Jwlistcons(varU,Jwlistcons(varW,NIL,th),th),th);
body[0][th] = Smake_nondet(&&graph_path_4_1_0,0,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = varW;
proof_obj[op[th]][1][th] = varG;
proof_obj[op[th]][2][th] = varV;
proof_obj[op[th]][3][th] = varU;
proof_obj[op[th]][4][th] = varP;
goto graph_path_4_1_1_join;
graph_path_4_1_0:
varW= proof_obj[Sentity(pc[th],th)][0][th];
varG= proof_obj[Sentity(pc[th],th)][1][th];
varV= proof_obj[Sentity(pc[th],th)][2][th];
varU= proof_obj[Sentity(pc[th],th)][3][th];
varP= proof_obj[Sentity(pc[th],th)][4][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto adjacent_3;

graph_path_4_1_1_join:
arglist = Jwlistcons(varU,Jwlistcons(varW,NIL,th),th);
body[1][th] = Smake_det(&&graph_path_4_1_1,1,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = varW;
proof_obj[op[th]][1][th] = varG;
proof_obj[op[th]][2][th] = varV;
proof_obj[op[th]][3][th] = varU;
proof_obj[op[th]][4][th] = varP;
goto graph_path_4_1_2_join;
graph_path_4_1_1:
varW= proof_obj[Sentity(pc[th],th)][0][th];
varG= proof_obj[Sentity(pc[th],th)][1][th];
varV= proof_obj[Sentity(pc[th],th)][2][th];
varU= proof_obj[Sentity(pc[th],th)][3][th];
varP= proof_obj[Sentity(pc[th],th)][4][th];
arglist = Sget_arg(th);
subr_number = 231;
if(Jcallsubr(subr_number,Jderef(arglist,th),NIL,th) == YES){
goto success;}
else goto failse;
graph_path_4_1_2_join:
arglist = Jwlistcons(varG,Jwlistcons(varW,Jwlistcons(varV,Jwlistcons(varP,NIL,th),th),th),th);
body[2][th] = Smake_nondet(&&graph_path_4_1_2,2,th);
Ssave_arg(arglist,th);
Sset_protect(body[2][th],th);
proof_obj[op[th]][0][th] = varW;
proof_obj[op[th]][1][th] = varG;
proof_obj[op[th]][2][th] = varV;
proof_obj[op[th]][3][th] = varU;
proof_obj[op[th]][4][th] = varP;
goto graph_path_4_1_3_join;
graph_path_4_1_2:
varW= proof_obj[Sentity(pc[th],th)][0][th];
varG= proof_obj[Sentity(pc[th],th)][1][th];
varV= proof_obj[Sentity(pc[th],th)][2][th];
varU= proof_obj[Sentity(pc[th],th)][3][th];
varP= proof_obj[Sentity(pc[th],th)][4][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto graph_path_4;

graph_path_4_1_3_join:
front = Sfront(pc[th],th);
back = Sback(pc[th],th);
for(i=2;i>=0;i--){if(Sprotect(pc[th],th)) Sset_protect(body[i][th],th);
back = Scons(body[i][th],back,th);}
Sconc(front,back,th);
pc[th] = back; Srepair(pc[th],th);
goto loop;
}
graph_path_4_2:
Srelease(th);
goto allfail;

connected_1_0:
arg1 = Jcar(arglist);
Srelease(th);
varU = Jmakevariant(th);
varV = Jmakevariant(th);
anoV = Jmakevariant(th);
varG = Jmakevariant(th);
Sinc_choice(th);
if(Junify_var(arg1,varG,th) == YES)
{
connected_1_0_0_join:
arglist = Jwlistcons(Jwcons(Jmakecomp("graph_vertex_pair"),Jwcons(varG,Jwcons(varU,Jwcons(varV,NIL,th),th),th),th),Jwlistcons(Jwcons(Jmakecomp("graph_path"),Jwcons(varG,Jwcons(varU,Jwcons(varV,Jwcons(Jmakevariant(th),NIL,th),th),th),th),th),NIL,th),th);
body[0][th] = Smake_nondet(&&connected_1_0_0,0,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = varU;
proof_obj[op[th]][1][th] = varV;
proof_obj[op[th]][2][th] = anoV;
proof_obj[op[th]][3][th] = varG;
goto connected_1_0_1_join;
connected_1_0_0:
varU= proof_obj[Sentity(pc[th],th)][0][th];
varV= proof_obj[Sentity(pc[th],th)][1][th];
anoV= proof_obj[Sentity(pc[th],th)][2][th];
varG= proof_obj[Sentity(pc[th],th)][3][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto graph_forall_2;

connected_1_0_1_join:
front = Sfront(pc[th],th);
back = Sback(pc[th],th);
for(i=0;i>=0;i--){if(Sprotect(pc[th],th)) Sset_protect(body[i][th],th);
back = Scons(body[i][th],back,th);}
Sconc(front,back,th);
pc[th] = back; Srepair(pc[th],th);
goto loop;
}
connected_1_1:
Srelease(th);
goto allfail;

strongly_connected_1_0:
arg1 = Jcar(arglist);
Srelease(th);
varU = Jmakevariant(th);
varV = Jmakevariant(th);
varG = Jmakevariant(th);
Sinc_choice(th);
if(Junify_var(arg1,varG,th) == YES)
{
strongly_connected_1_0_0_join:
arglist = Jwlistcons(Jwcons(Jmakecomp("graph_vertex_pair"),Jwcons(varG,Jwcons(varU,Jwcons(varV,NIL,th),th),th),th),Jwlistcons(Jwcons(Jmakecomp("graph_mutual_path"),Jwcons(varG,Jwcons(varU,Jwcons(varV,NIL,th),th),th),th),NIL,th),th);
body[0][th] = Smake_nondet(&&strongly_connected_1_0_0,0,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = varU;
proof_obj[op[th]][1][th] = varV;
proof_obj[op[th]][2][th] = varG;
goto strongly_connected_1_0_1_join;
strongly_connected_1_0_0:
varU= proof_obj[Sentity(pc[th],th)][0][th];
varV= proof_obj[Sentity(pc[th],th)][1][th];
varG= proof_obj[Sentity(pc[th],th)][2][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto graph_forall_2;

strongly_connected_1_0_1_join:
front = Sfront(pc[th],th);
back = Sback(pc[th],th);
for(i=0;i>=0;i--){if(Sprotect(pc[th],th)) Sset_protect(body[i][th],th);
back = Scons(body[i][th],back,th);}
Sconc(front,back,th);
pc[th] = back; Srepair(pc[th],th);
goto loop;
}
strongly_connected_1_1:
Srelease(th);
goto allfail;

graph_not_1_0:
arg1 = Jcar(arglist);
Srelease(th);
varX = Jmakevariant(th);
Sinc_choice(th);
if(Junify_var(arg1,varX,th) == YES)
{
graph_not_1_0_0_join:
arglist = varX;
body[0][th] = Smake_det(&&graph_not_1_0_0,0,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = varX;
goto graph_not_1_0_1_join;
graph_not_1_0_0:
varX= proof_obj[Sentity(pc[th],th)][0][th];
callpred = Jderef(arglist,th);
callprop = Jget_prop(callpred);
switch(callprop){
case(NONDET):
call_flag[th] = 1;
pc[th] = Jcallsubr(Jget_pred(callpred),Jget_arg(callpred),NIL,th);
call_flag[th] = 0;
goto loop;
case(BUILTIN):
case(DET):
case(TAIL):
if(Jcallsubr(Jget_pred(callpred),Jget_arg(callpred),NIL,th)==YES) goto success;
else goto failse;
}
graph_not_1_0_1_join:
body[1][th] = Smake_det(&&graph_not_1_0_1,1,th);
Ssave_arg(arglist,th);
goto graph_not_1_0_2_join;
graph_not_1_0_1:
varX= proof_obj[Sentity(pc[th],th)][0][th];
pc[th] = Scut(pc[th],th); goto loop;
graph_not_1_0_2_join:
body[2][th] = Smake_det(&&graph_not_1_0_2,2,th);
Ssave_arg(arglist,th);
goto graph_not_1_0_3_join;
graph_not_1_0_2:
goto failse;
graph_not_1_0_3_join:
front = Sfront(pc[th],th);
back = Sback(pc[th],th);
for(i=2;i>=0;i--){if(Sprotect(pc[th],th)) Sset_protect(body[i][th],th);
back = Scons(body[i][th],back,th);}
Sconc(front,back,th);
pc[th] = back; Srepair(pc[th],th);
goto loop;
}
graph_not_1_1:
arg1 = Jcar(arglist);
Srelease(th);
anoV = Jmakevariant(th);
Sinc_choice(th);
if(1)
{
goto success;
}
graph_not_1_2:
Srelease(th);
goto allfail;

graph_forall_2_0:
arg1 = Jcar(arglist);
arg2 = Jnth(arglist,2);
Srelease(th);
varP = Jmakevariant(th);
varQ = Jmakevariant(th);
Sinc_choice(th);
if(Junify_var(arg1,varP,th) == YES && Junify_var(arg2,varQ,th) == YES)
{
graph_forall_2_0_0_join:
arglist = Jwlistcons(Jwcons(Jmakecomp("graph_counterexample"),Jwcons(varP,Jwcons(varQ,NIL,th),th),th),NIL,th);
body[0][th] = Smake_nondet(&&graph_forall_2_0_0,0,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = varP;
proof_obj[op[th]][1][th] = varQ;
goto graph_forall_2_0_1_join;
graph_forall_2_0_0:
varP= proof_obj[Sentity(pc[th],th)][0][th];
varQ= proof_obj[Sentity(pc[th],th)][1][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto graph_not_1;

graph_forall_2_0_1_join:
front = Sfront(pc[th],th);
back = Sback(pc[th],th);
for(i=0;i>=0;i--){if(Sprotect(pc[th],th)) Sset_protect(body[i][th],th);
back = Scons(body[i][th],back,th);}
Sconc(front,back,th);
pc[th] = back; Srepair(pc[th],th);
goto loop;
}
graph_forall_2_1:
Srelease(th);
goto allfail;

graph_counterexample_2_0:
arg1 = Jcar(arglist);
arg2 = Jnth(arglist,2);
Srelease(th);
varP = Jmakevariant(th);
varQ = Jmakevariant(th);
Sinc_choice(th);
if(Junify_var(arg1,varP,th) == YES && Junify_var(arg2,varQ,th) == YES)
{
graph_counterexample_2_0_0_join:
arglist = varP;
body[0][th] = Smake_det(&&graph_counterexample_2_0_0,0,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = varP;
proof_obj[op[th]][1][th] = varQ;
goto graph_counterexample_2_0_1_join;
graph_counterexample_2_0_0:
varP= proof_obj[Sentity(pc[th],th)][0][th];
varQ= proof_obj[Sentity(pc[th],th)][1][th];
callpred = Jderef(arglist,th);
callprop = Jget_prop(callpred);
switch(callprop){
case(NONDET):
call_flag[th] = 1;
pc[th] = Jcallsubr(Jget_pred(callpred),Jget_arg(callpred),NIL,th);
call_flag[th] = 0;
goto loop;
case(BUILTIN):
case(DET):
case(TAIL):
if(Jcallsubr(Jget_pred(callpred),Jget_arg(callpred),NIL,th)==YES) goto success;
else goto failse;
}
graph_counterexample_2_0_1_join:
arglist = Jwlistcons(varQ,NIL,th);
body[1][th] = Smake_nondet(&&graph_counterexample_2_0_1,1,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = varP;
proof_obj[op[th]][1][th] = varQ;
goto graph_counterexample_2_0_2_join;
graph_counterexample_2_0_1:
varP= proof_obj[Sentity(pc[th],th)][0][th];
varQ= proof_obj[Sentity(pc[th],th)][1][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto graph_not_1;

graph_counterexample_2_0_2_join:
front = Sfront(pc[th],th);
back = Sback(pc[th],th);
for(i=1;i>=0;i--){if(Sprotect(pc[th],th)) Sset_protect(body[i][th],th);
back = Scons(body[i][th],back,th);}
Sconc(front,back,th);
pc[th] = back; Srepair(pc[th],th);
goto loop;
}
graph_counterexample_2_1:
Srelease(th);
goto allfail;

graph_vertex_pair_3_0:
arg1 = Jcar(arglist);
arg2 = Jnth(arglist,2);
arg3 = Jnth(arglist,3);
Srelease(th);
varG = Jmakevariant(th);
varU = Jmakevariant(th);
varV = Jmakevariant(th);
Sinc_choice(th);
if(Junify_var(arg1,varG,th) == YES && Junify_var(arg2,varU,th) == YES && Junify_var(arg3,varV,th) == YES)
{
graph_vertex_pair_3_0_0_join:
arglist = Jwlistcons(varG,Jwlistcons(varU,NIL,th),th);
body[0][th] = Smake_nondet(&&graph_vertex_pair_3_0_0,0,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = varG;
proof_obj[op[th]][1][th] = varU;
proof_obj[op[th]][2][th] = varV;
goto graph_vertex_pair_3_0_1_join;
graph_vertex_pair_3_0_0:
varG= proof_obj[Sentity(pc[th],th)][0][th];
varU= proof_obj[Sentity(pc[th],th)][1][th];
varV= proof_obj[Sentity(pc[th],th)][2][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto vertex_2;

graph_vertex_pair_3_0_1_join:
arglist = Jwlistcons(varG,Jwlistcons(varV,NIL,th),th);
body[1][th] = Smake_nondet(&&graph_vertex_pair_3_0_1,1,th);
Ssave_arg(arglist,th);
Sset_protect(body[1][th],th);
proof_obj[op[th]][0][th] = varG;
proof_obj[op[th]][1][th] = varU;
proof_obj[op[th]][2][th] = varV;
goto graph_vertex_pair_3_0_2_join;
graph_vertex_pair_3_0_1:
varG= proof_obj[Sentity(pc[th],th)][0][th];
varU= proof_obj[Sentity(pc[th],th)][1][th];
varV= proof_obj[Sentity(pc[th],th)][2][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto vertex_2;

graph_vertex_pair_3_0_2_join:
front = Sfront(pc[th],th);
back = Sback(pc[th],th);
for(i=1;i>=0;i--){if(Sprotect(pc[th],th)) Sset_protect(body[i][th],th);
back = Scons(body[i][th],back,th);}
Sconc(front,back,th);
pc[th] = back; Srepair(pc[th],th);
goto loop;
}
graph_vertex_pair_3_1:
Srelease(th);
goto allfail;

graph_distinct_vertices_3_0:
arg1 = Jcar(arglist);
arg2 = Jnth(arglist,2);
arg3 = Jnth(arglist,3);
Srelease(th);
varG = Jmakevariant(th);
varU = Jmakevariant(th);
varV = Jmakevariant(th);
Sinc_choice(th);
if(Junify_var(arg1,varG,th) == YES && Junify_var(arg2,varU,th) == YES && Junify_var(arg3,varV,th) == YES)
{
graph_distinct_vertices_3_0_0_join:
arglist = Jwlistcons(varG,Jwlistcons(varU,Jwlistcons(varV,NIL,th),th),th);
body[0][th] = Smake_nondet(&&graph_distinct_vertices_3_0_0,0,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = varG;
proof_obj[op[th]][1][th] = varU;
proof_obj[op[th]][2][th] = varV;
goto graph_distinct_vertices_3_0_1_join;
graph_distinct_vertices_3_0_0:
varG= proof_obj[Sentity(pc[th],th)][0][th];
varU= proof_obj[Sentity(pc[th],th)][1][th];
varV= proof_obj[Sentity(pc[th],th)][2][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto graph_vertex_pair_3;

graph_distinct_vertices_3_0_1_join:
arglist = Jwlistcons(varU,Jwlistcons(varV,NIL,th),th);
body[1][th] = Smake_det(&&graph_distinct_vertices_3_0_1,1,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = varG;
proof_obj[op[th]][1][th] = varU;
proof_obj[op[th]][2][th] = varV;
goto graph_distinct_vertices_3_0_2_join;
graph_distinct_vertices_3_0_1:
varG= proof_obj[Sentity(pc[th],th)][0][th];
varU= proof_obj[Sentity(pc[th],th)][1][th];
varV= proof_obj[Sentity(pc[th],th)][2][th];
arglist = Sget_arg(th);
subr_number = 231;
if(Jcallsubr(subr_number,Jderef(arglist,th),NIL,th) == YES){
goto success;}
else goto failse;
graph_distinct_vertices_3_0_2_join:
front = Sfront(pc[th],th);
back = Sback(pc[th],th);
for(i=1;i>=0;i--){if(Sprotect(pc[th],th)) Sset_protect(body[i][th],th);
back = Scons(body[i][th],back,th);}
Sconc(front,back,th);
pc[th] = back; Srepair(pc[th],th);
goto loop;
}
graph_distinct_vertices_3_1:
Srelease(th);
goto allfail;

graph_mutual_path_3_0:
arg1 = Jcar(arglist);
arg2 = Jnth(arglist,2);
arg3 = Jnth(arglist,3);
Srelease(th);
anoV = Jmakevariant(th);
varG = Jmakevariant(th);
varU = Jmakevariant(th);
varV = Jmakevariant(th);
Sinc_choice(th);
if(Junify_var(arg1,varG,th) == YES && Junify_var(arg2,varU,th) == YES && Junify_var(arg3,varV,th) == YES)
{
graph_mutual_path_3_0_0_join:
arglist = Jwlistcons(varG,Jwlistcons(varU,Jwlistcons(varV,Jwlistcons(Jmakevariant(th),NIL,th),th),th),th);
body[0][th] = Smake_nondet(&&graph_mutual_path_3_0_0,0,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = anoV;
proof_obj[op[th]][1][th] = varG;
proof_obj[op[th]][2][th] = varU;
proof_obj[op[th]][3][th] = varV;
goto graph_mutual_path_3_0_1_join;
graph_mutual_path_3_0_0:
anoV= proof_obj[Sentity(pc[th],th)][0][th];
varG= proof_obj[Sentity(pc[th],th)][1][th];
varU= proof_obj[Sentity(pc[th],th)][2][th];
varV= proof_obj[Sentity(pc[th],th)][3][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto graph_path_4;

graph_mutual_path_3_0_1_join:
arglist = Jwlistcons(varG,Jwlistcons(varV,Jwlistcons(varU,Jwlistcons(Jmakevariant(th),NIL,th),th),th),th);
body[1][th] = Smake_nondet(&&graph_mutual_path_3_0_1,1,th);
Ssave_arg(arglist,th);
Sset_protect(body[1][th],th);
proof_obj[op[th]][0][th] = anoV;
proof_obj[op[th]][1][th] = varG;
proof_obj[op[th]][2][th] = varU;
proof_obj[op[th]][3][th] = varV;
goto graph_mutual_path_3_0_2_join;
graph_mutual_path_3_0_1:
anoV= proof_obj[Sentity(pc[th],th)][0][th];
varG= proof_obj[Sentity(pc[th],th)][1][th];
varU= proof_obj[Sentity(pc[th],th)][2][th];
varV= proof_obj[Sentity(pc[th],th)][3][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto graph_path_4;

graph_mutual_path_3_0_2_join:
front = Sfront(pc[th],th);
back = Sback(pc[th],th);
for(i=1;i>=0;i--){if(Sprotect(pc[th],th)) Sset_protect(body[i][th],th);
back = Scons(body[i][th],back,th);}
Sconc(front,back,th);
pc[th] = back; Srepair(pc[th],th);
goto loop;
}
graph_mutual_path_3_1:
Srelease(th);
goto allfail;

complete_1_0:
arg1 = Jcar(arglist);
Srelease(th);
varU = Jmakevariant(th);
varV = Jmakevariant(th);
varG = Jmakevariant(th);
Sinc_choice(th);
if(Junify_var(arg1,varG,th) == YES)
{
complete_1_0_0_join:
arglist = Jwlistcons(Jwcons(Jmakecomp("graph_distinct_vertices"),Jwcons(varG,Jwcons(varU,Jwcons(varV,NIL,th),th),th),th),Jwlistcons(Jwcons(Jmakecomp("adjacent"),Jwcons(varG,Jwcons(varU,Jwcons(varV,NIL,th),th),th),th),NIL,th),th);
body[0][th] = Smake_nondet(&&complete_1_0_0,0,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = varU;
proof_obj[op[th]][1][th] = varV;
proof_obj[op[th]][2][th] = varG;
goto complete_1_0_1_join;
complete_1_0_0:
varU= proof_obj[Sentity(pc[th],th)][0][th];
varV= proof_obj[Sentity(pc[th],th)][1][th];
varG= proof_obj[Sentity(pc[th],th)][2][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto graph_forall_2;

complete_1_0_1_join:
front = Sfront(pc[th],th);
back = Sback(pc[th],th);
for(i=0;i>=0;i--){if(Sprotect(pc[th],th)) Sset_protect(body[i][th],th);
back = Scons(body[i][th],back,th);}
Sconc(front,back,th);
pc[th] = back; Srepair(pc[th],th);
goto loop;
}
complete_1_1:
Srelease(th);
goto allfail;

generate_kn_2_0:
arg1 = Jcar(arglist);
arg2 = Jnth(arglist,2);
Srelease(th);
varU = Jmakevariant(th);
varV = Jmakevariant(th);
varVs = Jmakevariant(th);
varEs = Jmakevariant(th);
varN = Jmakevariant(th);
varG = Jmakevariant(th);
Sinc_choice(th);
if(Junify_var(arg1,varN,th) == YES && Junify_var(arg2,varG,th) == YES)
{
generate_kn_2_0_0_join:
arglist = Jwlistcons(1073741825,Jwlistcons(varN,Jwlistcons(varVs,NIL,th),th),th);
body[0][th] = Smake_nondet(&&generate_kn_2_0_0,0,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = varU;
proof_obj[op[th]][1][th] = varV;
proof_obj[op[th]][2][th] = varVs;
proof_obj[op[th]][3][th] = varEs;
proof_obj[op[th]][4][th] = varN;
proof_obj[op[th]][5][th] = varG;
goto generate_kn_2_0_1_join;
generate_kn_2_0_0:
varU= proof_obj[Sentity(pc[th],th)][0][th];
varV= proof_obj[Sentity(pc[th],th)][1][th];
varVs= proof_obj[Sentity(pc[th],th)][2][th];
varEs= proof_obj[Sentity(pc[th],th)][3][th];
varN= proof_obj[Sentity(pc[th],th)][4][th];
varG= proof_obj[Sentity(pc[th],th)][5][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto graph_numlist_3;

generate_kn_2_0_1_join:
arglist = Jwlistcons(Jwcons(Jmakepred("e"),Jwcons(varU,Jwcons(varV,NIL,th),th),th),Jwlistcons(Jwcons(12,Jwcons(Jwcons(Jmakecomp("graph_member"),Jwcons(varU,Jwcons(varVs,NIL,th),th),th),Jwcons(Jwcons(12,Jwcons(Jwcons(Jmakecomp("graph_member"),Jwcons(varV,Jwcons(varVs,NIL,th),th),th),Jwcons(Jwcons(77,Jwcons(varU,Jwcons(varV,NIL,th),th),th),NIL,th),th),th),NIL,th),th),th),Jwlistcons(varEs,NIL,th),th),th);
body[1][th] = Smake_det(&&generate_kn_2_0_1,1,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = varU;
proof_obj[op[th]][1][th] = varV;
proof_obj[op[th]][2][th] = varVs;
proof_obj[op[th]][3][th] = varEs;
proof_obj[op[th]][4][th] = varN;
proof_obj[op[th]][5][th] = varG;
goto generate_kn_2_0_2_join;
generate_kn_2_0_1:
varU= proof_obj[Sentity(pc[th],th)][0][th];
varV= proof_obj[Sentity(pc[th],th)][1][th];
varVs= proof_obj[Sentity(pc[th],th)][2][th];
varEs= proof_obj[Sentity(pc[th],th)][3][th];
varN= proof_obj[Sentity(pc[th],th)][4][th];
varG= proof_obj[Sentity(pc[th],th)][5][th];
arglist = Sget_arg(th);
subr_number = 581;
if(Jcallsubr(subr_number,Jderef(arglist,th),NIL,th) == YES){
goto success;}
else goto failse;
generate_kn_2_0_2_join:
arglist = Jwlistcons(varVs,Jwlistcons(varEs,Jwlistcons(varG,NIL,th),th),th);
body[2][th] = Smake_det(&&generate_kn_2_0_2,2,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = varU;
proof_obj[op[th]][1][th] = varV;
proof_obj[op[th]][2][th] = varVs;
proof_obj[op[th]][3][th] = varEs;
proof_obj[op[th]][4][th] = varN;
proof_obj[op[th]][5][th] = varG;
goto generate_kn_2_0_3_join;
generate_kn_2_0_2:
varU= proof_obj[Sentity(pc[th],th)][0][th];
varV= proof_obj[Sentity(pc[th],th)][1][th];
varVs= proof_obj[Sentity(pc[th],th)][2][th];
varEs= proof_obj[Sentity(pc[th],th)][3][th];
varN= proof_obj[Sentity(pc[th],th)][4][th];
varG= proof_obj[Sentity(pc[th],th)][5][th];
arglist = Sget_arg(th);
subr_number = Jmakecomp("generate_graph");
if(Jcallsubr(subr_number,Jderef(arglist,th),NIL,th) == YES)
goto success;
else goto failse;
generate_kn_2_0_3_join:
front = Sfront(pc[th],th);
back = Sback(pc[th],th);
for(i=2;i>=0;i--){if(Sprotect(pc[th],th)) Sset_protect(body[i][th],th);
back = Scons(body[i][th],back,th);}
Sconc(front,back,th);
pc[th] = back; Srepair(pc[th],th);
goto loop;
}
generate_kn_2_1:
Srelease(th);
goto allfail;

graph_numlist_3_0:
arg1 = Jcar(arglist);
arg2 = Jnth(arglist,2);
arg3 = Jnth(arglist,3);
Srelease(th);
varN = Jmakevariant(th);
Sinc_choice(th);
if(Junify_var(arg1,varN,th) == YES && Junify_var(arg2,varN,th) == YES && Junify(arg3,Jwlistcons(varN,NIL,th),th) == YES)
{
goto success;
}
graph_numlist_3_1:
arg1 = Jcar(arglist);
arg2 = Jnth(arglist,2);
arg3 = Jnth(arglist,3);
Srelease(th);
varM1 = Jmakevariant(th);
varN = Jmakevariant(th);
varM = Jmakevariant(th);
varNs = Jmakevariant(th);
Sinc_choice(th);
if(Junify_var(arg1,varM,th) == YES && Junify_var(arg2,varN,th) == YES && Junify_pair(arg3,Jwlistcons(varM,varNs,th),th) == YES)
{
graph_numlist_3_1_0_join:
arglist = Jwlistcons(varM1,Jwlistcons(Jwcons(2096,Jwcons(varM,Jwcons(1073741825,NIL,th),th),th),NIL,th),th);
body[0][th] = Smake_det(&&graph_numlist_3_1_0,0,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = varM1;
proof_obj[op[th]][1][th] = varN;
proof_obj[op[th]][2][th] = varM;
proof_obj[op[th]][3][th] = varNs;
goto graph_numlist_3_1_1_join;
graph_numlist_3_1_0:
varM1= proof_obj[Sentity(pc[th],th)][0][th];
varN= proof_obj[Sentity(pc[th],th)][1][th];
varM= proof_obj[Sentity(pc[th],th)][2][th];
varNs= proof_obj[Sentity(pc[th],th)][3][th];
arglist = Sget_arg(th);
subr_number = 187;
if(Jcallsubr(subr_number,Jderef(arglist,th),NIL,th) == YES){
goto success;}
else goto failse;
graph_numlist_3_1_1_join:
arglist = Jwlistcons(varM1,Jwlistcons(varN,Jwlistcons(varNs,NIL,th),th),th);
body[1][th] = Smake_nondet(&&graph_numlist_3_1_1,1,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = varM1;
proof_obj[op[th]][1][th] = varN;
proof_obj[op[th]][2][th] = varM;
proof_obj[op[th]][3][th] = varNs;
goto graph_numlist_3_1_2_join;
graph_numlist_3_1_1:
varM1= proof_obj[Sentity(pc[th],th)][0][th];
varN= proof_obj[Sentity(pc[th],th)][1][th];
varM= proof_obj[Sentity(pc[th],th)][2][th];
varNs= proof_obj[Sentity(pc[th],th)][3][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto graph_numlist_3;

graph_numlist_3_1_2_join:
front = Sfront(pc[th],th);
back = Sback(pc[th],th);
for(i=1;i>=0;i--){if(Sprotect(pc[th],th)) Sset_protect(body[i][th],th);
back = Scons(body[i][th],back,th);}
Sconc(front,back,th);
pc[th] = back; Srepair(pc[th],th);
goto loop;
}
graph_numlist_3_2:
Srelease(th);
goto allfail;

reverse_graph_2_0:
arg1 = Jcar(arglist);
arg2 = Jnth(arglist,2);
Srelease(th);
varEs = Jmakevariant(th);
varG = Jmakevariant(th);
varVs = Jmakevariant(th);
varRs = Jmakevariant(th);
Sinc_choice(th);
if(Junify_var(arg1,varG,th) == YES && Junify(arg2,Jwcons(Jmakepred("graph"),Jwcons(varVs,Jwcons(varRs,NIL,th),th),th),th) == YES)
{
reverse_graph_2_0_0_join:
arglist = Jwlistcons(1073741825,Jwlistcons(varG,Jwlistcons(varVs,NIL,th),th),th);
body[0][th] = Smake_det(&&reverse_graph_2_0_0,0,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = varEs;
proof_obj[op[th]][1][th] = varG;
proof_obj[op[th]][2][th] = varVs;
proof_obj[op[th]][3][th] = varRs;
goto reverse_graph_2_0_1_join;
reverse_graph_2_0_0:
varEs= proof_obj[Sentity(pc[th],th)][0][th];
varG= proof_obj[Sentity(pc[th],th)][1][th];
varVs= proof_obj[Sentity(pc[th],th)][2][th];
varRs= proof_obj[Sentity(pc[th],th)][3][th];
arglist = Sget_arg(th);
subr_number = 337;
if(Jcallsubr(subr_number,Jderef(arglist,th),NIL,th) == YES){
goto success;}
else goto failse;
reverse_graph_2_0_1_join:
arglist = Jwlistcons(1073741826,Jwlistcons(varG,Jwlistcons(varEs,NIL,th),th),th);
body[1][th] = Smake_det(&&reverse_graph_2_0_1,1,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = varEs;
proof_obj[op[th]][1][th] = varG;
proof_obj[op[th]][2][th] = varVs;
proof_obj[op[th]][3][th] = varRs;
goto reverse_graph_2_0_2_join;
reverse_graph_2_0_1:
varEs= proof_obj[Sentity(pc[th],th)][0][th];
varG= proof_obj[Sentity(pc[th],th)][1][th];
varVs= proof_obj[Sentity(pc[th],th)][2][th];
varRs= proof_obj[Sentity(pc[th],th)][3][th];
arglist = Sget_arg(th);
subr_number = 337;
if(Jcallsubr(subr_number,Jderef(arglist,th),NIL,th) == YES){
goto success;}
else goto failse;
reverse_graph_2_0_2_join:
arglist = Jwlistcons(varEs,Jwlistcons(varRs,NIL,th),th);
body[2][th] = Smake_nondet(&&reverse_graph_2_0_2,2,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = varEs;
proof_obj[op[th]][1][th] = varG;
proof_obj[op[th]][2][th] = varVs;
proof_obj[op[th]][3][th] = varRs;
goto reverse_graph_2_0_3_join;
reverse_graph_2_0_2:
varEs= proof_obj[Sentity(pc[th],th)][0][th];
varG= proof_obj[Sentity(pc[th],th)][1][th];
varVs= proof_obj[Sentity(pc[th],th)][2][th];
varRs= proof_obj[Sentity(pc[th],th)][3][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto graph_reverse_graph1_2;

reverse_graph_2_0_3_join:
front = Sfront(pc[th],th);
back = Sback(pc[th],th);
for(i=2;i>=0;i--){if(Sprotect(pc[th],th)) Sset_protect(body[i][th],th);
back = Scons(body[i][th],back,th);}
Sconc(front,back,th);
pc[th] = back; Srepair(pc[th],th);
goto loop;
}
reverse_graph_2_1:
Srelease(th);
goto allfail;

graph_reverse_graph1_2_0:
arg1 = Jcar(arglist);
arg2 = Jnth(arglist,2);
Srelease(th);
Sinc_choice(th);
if(Junify_nil(arg1,th) == YES && Junify_nil(arg2,th) == YES)
{
goto success;
}
graph_reverse_graph1_2_1:
arg1 = Jcar(arglist);
arg2 = Jnth(arglist,2);
Srelease(th);
varEs = Jmakevariant(th);
varX = Jmakevariant(th);
varV = Jmakevariant(th);
varRs = Jmakevariant(th);
Sinc_choice(th);
if(Junify(arg1,Jwlistcons(Jwcons(Jmakepred("ed"),Jwcons(varV,Jwcons(varX,NIL,th),th),th),varEs,th),th) == YES && Junify(arg2,Jwlistcons(Jwcons(Jmakepred("ed"),Jwcons(varX,Jwcons(varV,NIL,th),th),th),varRs,th),th) == YES)
{
graph_reverse_graph1_2_1_0_join:
arglist = Jwlistcons(varEs,Jwlistcons(varRs,NIL,th),th);
body[0][th] = Smake_nondet(&&graph_reverse_graph1_2_1_0,0,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = varEs;
proof_obj[op[th]][1][th] = varX;
proof_obj[op[th]][2][th] = varV;
proof_obj[op[th]][3][th] = varRs;
goto graph_reverse_graph1_2_1_1_join;
graph_reverse_graph1_2_1_0:
varEs= proof_obj[Sentity(pc[th],th)][0][th];
varX= proof_obj[Sentity(pc[th],th)][1][th];
varV= proof_obj[Sentity(pc[th],th)][2][th];
varRs= proof_obj[Sentity(pc[th],th)][3][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto graph_reverse_graph1_2;

graph_reverse_graph1_2_1_1_join:
front = Sfront(pc[th],th);
back = Sback(pc[th],th);
for(i=0;i>=0;i--){if(Sprotect(pc[th],th)) Sset_protect(body[i][th],th);
back = Scons(body[i][th],back,th);}
Sconc(front,back,th);
pc[th] = back; Srepair(pc[th],th);
goto loop;
}
graph_reverse_graph1_2_2:
Srelease(th);
goto allfail;

dijkstra_4_0:
arg1 = Jcar(arglist);
arg2 = Jnth(arglist,2);
arg3 = Jnth(arglist,3);
arg4 = Jnth(arglist,4);
Srelease(th);
anoV = Jmakevariant(th);
varQ = Jmakevariant(th);
varQ1 = Jmakevariant(th);
varV = Jmakevariant(th);
varQ2 = Jmakevariant(th);
varG = Jmakevariant(th);
varStart = Jmakevariant(th);
varGoal = Jmakevariant(th);
varPath = Jmakevariant(th);
Sinc_choice(th);
if(Junify_var(arg1,varG,th) == YES && Junify_var(arg2,varStart,th) == YES && Junify_var(arg3,varGoal,th) == YES && Junify_var(arg4,varPath,th) == YES)
{
dijkstra_4_0_0_join:
arglist = Jwlistcons(varStart,Jwlistcons(varQ,NIL,th),th);
body[0][th] = Smake_nondet(&&dijkstra_4_0_0,0,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = anoV;
proof_obj[op[th]][1][th] = varQ;
proof_obj[op[th]][2][th] = varQ1;
proof_obj[op[th]][3][th] = varV;
proof_obj[op[th]][4][th] = varQ2;
proof_obj[op[th]][5][th] = varG;
proof_obj[op[th]][6][th] = varStart;
proof_obj[op[th]][7][th] = varGoal;
proof_obj[op[th]][8][th] = varPath;
goto dijkstra_4_0_1_join;
dijkstra_4_0_0:
anoV= proof_obj[Sentity(pc[th],th)][0][th];
varQ= proof_obj[Sentity(pc[th],th)][1][th];
varQ1= proof_obj[Sentity(pc[th],th)][2][th];
varV= proof_obj[Sentity(pc[th],th)][3][th];
varQ2= proof_obj[Sentity(pc[th],th)][4][th];
varG= proof_obj[Sentity(pc[th],th)][5][th];
varStart= proof_obj[Sentity(pc[th],th)][6][th];
varGoal= proof_obj[Sentity(pc[th],th)][7][th];
varPath= proof_obj[Sentity(pc[th],th)][8][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto graph_init_2;

dijkstra_4_0_1_join:
arglist = Jwlistcons(varQ,Jwlistcons(varQ,Jwlistcons(Jwlistcons(varV,Jwlistcons(Jmakevariant(th),NIL,th),th),NIL,th),th),th);
body[1][th] = Smake_nondet(&&dijkstra_4_0_1,1,th);
Ssave_arg(arglist,th);
Sset_protect(body[1][th],th);
proof_obj[op[th]][0][th] = anoV;
proof_obj[op[th]][1][th] = varQ;
proof_obj[op[th]][2][th] = varQ1;
proof_obj[op[th]][3][th] = varV;
proof_obj[op[th]][4][th] = varQ2;
proof_obj[op[th]][5][th] = varG;
proof_obj[op[th]][6][th] = varStart;
proof_obj[op[th]][7][th] = varGoal;
proof_obj[op[th]][8][th] = varPath;
goto dijkstra_4_0_2_join;
dijkstra_4_0_1:
anoV= proof_obj[Sentity(pc[th],th)][0][th];
varQ= proof_obj[Sentity(pc[th],th)][1][th];
varQ1= proof_obj[Sentity(pc[th],th)][2][th];
varV= proof_obj[Sentity(pc[th],th)][3][th];
varQ2= proof_obj[Sentity(pc[th],th)][4][th];
varG= proof_obj[Sentity(pc[th],th)][5][th];
varStart= proof_obj[Sentity(pc[th],th)][6][th];
varGoal= proof_obj[Sentity(pc[th],th)][7][th];
varPath= proof_obj[Sentity(pc[th],th)][8][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto graph_get_shortest_3;

dijkstra_4_0_2_join:
arglist = Jwlistcons(varG,Jwlistcons(varQ,Jwlistcons(varQ1,NIL,th),th),th);
body[2][th] = Smake_nondet(&&dijkstra_4_0_2,2,th);
Ssave_arg(arglist,th);
Sset_protect(body[2][th],th);
proof_obj[op[th]][0][th] = anoV;
proof_obj[op[th]][1][th] = varQ;
proof_obj[op[th]][2][th] = varQ1;
proof_obj[op[th]][3][th] = varV;
proof_obj[op[th]][4][th] = varQ2;
proof_obj[op[th]][5][th] = varG;
proof_obj[op[th]][6][th] = varStart;
proof_obj[op[th]][7][th] = varGoal;
proof_obj[op[th]][8][th] = varPath;
goto dijkstra_4_0_3_join;
dijkstra_4_0_2:
anoV= proof_obj[Sentity(pc[th],th)][0][th];
varQ= proof_obj[Sentity(pc[th],th)][1][th];
varQ1= proof_obj[Sentity(pc[th],th)][2][th];
varV= proof_obj[Sentity(pc[th],th)][3][th];
varQ2= proof_obj[Sentity(pc[th],th)][4][th];
varG= proof_obj[Sentity(pc[th],th)][5][th];
varStart= proof_obj[Sentity(pc[th],th)][6][th];
varGoal= proof_obj[Sentity(pc[th],th)][7][th];
varPath= proof_obj[Sentity(pc[th],th)][8][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto graph_add_candidate_3;

dijkstra_4_0_3_join:
arglist = Jwlistcons(varG,Jwlistcons(varQ1,Jwlistcons(varV,Jwlistcons(varGoal,Jwlistcons(varQ2,NIL,th),th),th),th),th);
body[3][th] = Smake_nondet(&&dijkstra_4_0_3,3,th);
Ssave_arg(arglist,th);
Sset_protect(body[3][th],th);
proof_obj[op[th]][0][th] = anoV;
proof_obj[op[th]][1][th] = varQ;
proof_obj[op[th]][2][th] = varQ1;
proof_obj[op[th]][3][th] = varV;
proof_obj[op[th]][4][th] = varQ2;
proof_obj[op[th]][5][th] = varG;
proof_obj[op[th]][6][th] = varStart;
proof_obj[op[th]][7][th] = varGoal;
proof_obj[op[th]][8][th] = varPath;
goto dijkstra_4_0_4_join;
dijkstra_4_0_3:
anoV= proof_obj[Sentity(pc[th],th)][0][th];
varQ= proof_obj[Sentity(pc[th],th)][1][th];
varQ1= proof_obj[Sentity(pc[th],th)][2][th];
varV= proof_obj[Sentity(pc[th],th)][3][th];
varQ2= proof_obj[Sentity(pc[th],th)][4][th];
varG= proof_obj[Sentity(pc[th],th)][5][th];
varStart= proof_obj[Sentity(pc[th],th)][6][th];
varGoal= proof_obj[Sentity(pc[th],th)][7][th];
varPath= proof_obj[Sentity(pc[th],th)][8][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto graph_dijkstra1_5;

dijkstra_4_0_4_join:
arglist = Jwlistcons(varQ2,Jwlistcons(varStart,Jwlistcons(varGoal,Jwlistcons(varPath,NIL,th),th),th),th);
body[4][th] = Smake_nondet(&&dijkstra_4_0_4,4,th);
Ssave_arg(arglist,th);
Sset_protect(body[4][th],th);
proof_obj[op[th]][0][th] = anoV;
proof_obj[op[th]][1][th] = varQ;
proof_obj[op[th]][2][th] = varQ1;
proof_obj[op[th]][3][th] = varV;
proof_obj[op[th]][4][th] = varQ2;
proof_obj[op[th]][5][th] = varG;
proof_obj[op[th]][6][th] = varStart;
proof_obj[op[th]][7][th] = varGoal;
proof_obj[op[th]][8][th] = varPath;
goto dijkstra_4_0_5_join;
dijkstra_4_0_4:
anoV= proof_obj[Sentity(pc[th],th)][0][th];
varQ= proof_obj[Sentity(pc[th],th)][1][th];
varQ1= proof_obj[Sentity(pc[th],th)][2][th];
varV= proof_obj[Sentity(pc[th],th)][3][th];
varQ2= proof_obj[Sentity(pc[th],th)][4][th];
varG= proof_obj[Sentity(pc[th],th)][5][th];
varStart= proof_obj[Sentity(pc[th],th)][6][th];
varGoal= proof_obj[Sentity(pc[th],th)][7][th];
varPath= proof_obj[Sentity(pc[th],th)][8][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto graph_dijkstra2_4;

dijkstra_4_0_5_join:
front = Sfront(pc[th],th);
back = Sback(pc[th],th);
for(i=4;i>=0;i--){if(Sprotect(pc[th],th)) Sset_protect(body[i][th],th);
back = Scons(body[i][th],back,th);}
Sconc(front,back,th);
pc[th] = back; Srepair(pc[th],th);
goto loop;
}
dijkstra_4_1:
Srelease(th);
goto allfail;

graph_dijkstra1_5_0:
arg1 = Jcar(arglist);
arg2 = Jnth(arglist,2);
arg3 = Jnth(arglist,3);
arg4 = Jnth(arglist,4);
arg5 = Jnth(arglist,5);
Srelease(th);
varG = Jmakevariant(th);
varGoal = Jmakevariant(th);
varQ = Jmakevariant(th);
Sinc_choice(th);
if(Junify_var(arg1,varG,th) == YES && Junify_var(arg2,varQ,th) == YES && Junify_var(arg3,varGoal,th) == YES && Junify_var(arg4,varGoal,th) == YES && Junify_var(arg5,varQ,th) == YES)
{
goto success;
}
graph_dijkstra1_5_1:
arg1 = Jcar(arglist);
arg2 = Jnth(arglist,2);
arg3 = Jnth(arglist,3);
arg4 = Jnth(arglist,4);
arg5 = Jnth(arglist,5);
Srelease(th);
anoV = Jmakevariant(th);
varQ1 = Jmakevariant(th);
varV1 = Jmakevariant(th);
varG = Jmakevariant(th);
varQ = Jmakevariant(th);
varV = Jmakevariant(th);
varGoal = Jmakevariant(th);
varQ2 = Jmakevariant(th);
Sinc_choice(th);
if(Junify_var(arg1,varG,th) == YES && Junify_var(arg2,varQ,th) == YES && Junify_var(arg3,varV,th) == YES && Junify_var(arg4,varGoal,th) == YES && Junify_var(arg5,varQ2,th) == YES)
{
graph_dijkstra1_5_1_0_join:
arglist = Jwlistcons(varQ,Jwlistcons(varQ,Jwlistcons(Jwlistcons(varV1,Jwlistcons(Jmakevariant(th),NIL,th),th),NIL,th),th),th);
body[0][th] = Smake_nondet(&&graph_dijkstra1_5_1_0,0,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = anoV;
proof_obj[op[th]][1][th] = varQ1;
proof_obj[op[th]][2][th] = varV1;
proof_obj[op[th]][3][th] = varG;
proof_obj[op[th]][4][th] = varQ;
proof_obj[op[th]][5][th] = varV;
proof_obj[op[th]][6][th] = varGoal;
proof_obj[op[th]][7][th] = varQ2;
goto graph_dijkstra1_5_1_1_join;
graph_dijkstra1_5_1_0:
anoV= proof_obj[Sentity(pc[th],th)][0][th];
varQ1= proof_obj[Sentity(pc[th],th)][1][th];
varV1= proof_obj[Sentity(pc[th],th)][2][th];
varG= proof_obj[Sentity(pc[th],th)][3][th];
varQ= proof_obj[Sentity(pc[th],th)][4][th];
varV= proof_obj[Sentity(pc[th],th)][5][th];
varGoal= proof_obj[Sentity(pc[th],th)][6][th];
varQ2= proof_obj[Sentity(pc[th],th)][7][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto graph_get_shortest_3;

graph_dijkstra1_5_1_1_join:
arglist = Jwlistcons(varG,Jwlistcons(varQ,Jwlistcons(varQ1,NIL,th),th),th);
body[1][th] = Smake_nondet(&&graph_dijkstra1_5_1_1,1,th);
Ssave_arg(arglist,th);
Sset_protect(body[1][th],th);
proof_obj[op[th]][0][th] = anoV;
proof_obj[op[th]][1][th] = varQ1;
proof_obj[op[th]][2][th] = varV1;
proof_obj[op[th]][3][th] = varG;
proof_obj[op[th]][4][th] = varQ;
proof_obj[op[th]][5][th] = varV;
proof_obj[op[th]][6][th] = varGoal;
proof_obj[op[th]][7][th] = varQ2;
goto graph_dijkstra1_5_1_2_join;
graph_dijkstra1_5_1_1:
anoV= proof_obj[Sentity(pc[th],th)][0][th];
varQ1= proof_obj[Sentity(pc[th],th)][1][th];
varV1= proof_obj[Sentity(pc[th],th)][2][th];
varG= proof_obj[Sentity(pc[th],th)][3][th];
varQ= proof_obj[Sentity(pc[th],th)][4][th];
varV= proof_obj[Sentity(pc[th],th)][5][th];
varGoal= proof_obj[Sentity(pc[th],th)][6][th];
varQ2= proof_obj[Sentity(pc[th],th)][7][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto graph_add_candidate_3;

graph_dijkstra1_5_1_2_join:
arglist = Jwlistcons(varG,Jwlistcons(varQ1,Jwlistcons(varV1,Jwlistcons(varGoal,Jwlistcons(varQ2,NIL,th),th),th),th),th);
body[2][th] = Smake_nondet(&&graph_dijkstra1_5_1_2,2,th);
Ssave_arg(arglist,th);
Sset_protect(body[2][th],th);
proof_obj[op[th]][0][th] = anoV;
proof_obj[op[th]][1][th] = varQ1;
proof_obj[op[th]][2][th] = varV1;
proof_obj[op[th]][3][th] = varG;
proof_obj[op[th]][4][th] = varQ;
proof_obj[op[th]][5][th] = varV;
proof_obj[op[th]][6][th] = varGoal;
proof_obj[op[th]][7][th] = varQ2;
goto graph_dijkstra1_5_1_3_join;
graph_dijkstra1_5_1_2:
anoV= proof_obj[Sentity(pc[th],th)][0][th];
varQ1= proof_obj[Sentity(pc[th],th)][1][th];
varV1= proof_obj[Sentity(pc[th],th)][2][th];
varG= proof_obj[Sentity(pc[th],th)][3][th];
varQ= proof_obj[Sentity(pc[th],th)][4][th];
varV= proof_obj[Sentity(pc[th],th)][5][th];
varGoal= proof_obj[Sentity(pc[th],th)][6][th];
varQ2= proof_obj[Sentity(pc[th],th)][7][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto graph_dijkstra1_5;

graph_dijkstra1_5_1_3_join:
front = Sfront(pc[th],th);
back = Sback(pc[th],th);
for(i=2;i>=0;i--){if(Sprotect(pc[th],th)) Sset_protect(body[i][th],th);
back = Scons(body[i][th],back,th);}
Sconc(front,back,th);
pc[th] = back; Srepair(pc[th],th);
goto loop;
}
graph_dijkstra1_5_2:
Srelease(th);
goto allfail;

graph_dijkstra2_4_0:
arg1 = Jcar(arglist);
arg2 = Jnth(arglist,2);
arg3 = Jnth(arglist,3);
arg4 = Jnth(arglist,4);
Srelease(th);
anoV = Jmakevariant(th);
varStart = Jmakevariant(th);
varGoal = Jmakevariant(th);
Sinc_choice(th);
if(Junify(arg1,Jwlistcons(Jwlistcons(varStart,Jwlistcons(Jmakevariant(th),Jwlistcons(Jmakevariant(th),NIL,th),th),th),Jmakevariant(th),th),th) == YES && Junify_var(arg2,varStart,th) == YES && Junify_var(arg3,varGoal,th) == YES && Junify_nil(arg4,th) == YES)
{
goto success;
}
graph_dijkstra2_4_1:
arg1 = Jcar(arglist);
arg2 = Jnth(arglist,2);
arg3 = Jnth(arglist,3);
arg4 = Jnth(arglist,4);
Srelease(th);
varP = Jmakevariant(th);
anoV = Jmakevariant(th);
varQs = Jmakevariant(th);
varStart = Jmakevariant(th);
varGoal = Jmakevariant(th);
varPrev = Jmakevariant(th);
varPath = Jmakevariant(th);
Sinc_choice(th);
if(Junify(arg1,Jwlistcons(Jwlistcons(varGoal,Jwlistcons(Jmakevariant(th),Jwlistcons(varPrev,NIL,th),th),th),varQs,th),th) == YES && Junify_var(arg2,varStart,th) == YES && Junify_var(arg3,varGoal,th) == YES && Junify(arg4,Jwlistcons(varGoal,Jwlistcons(varPrev,varPath,th),th),th) == YES)
{
graph_dijkstra2_4_1_0_join:
arglist = Jwlistcons(varQs,Jwlistcons(varPrev,Jwlistcons(Jwlistcons(varPrev,Jwlistcons(Jmakevariant(th),Jwlistcons(varP,NIL,th),th),th),NIL,th),th),th);
body[0][th] = Smake_nondet(&&graph_dijkstra2_4_1_0,0,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = varP;
proof_obj[op[th]][1][th] = anoV;
proof_obj[op[th]][2][th] = varQs;
proof_obj[op[th]][3][th] = varStart;
proof_obj[op[th]][4][th] = varGoal;
proof_obj[op[th]][5][th] = varPrev;
proof_obj[op[th]][6][th] = varPath;
goto graph_dijkstra2_4_1_1_join;
graph_dijkstra2_4_1_0:
varP= proof_obj[Sentity(pc[th],th)][0][th];
anoV= proof_obj[Sentity(pc[th],th)][1][th];
varQs= proof_obj[Sentity(pc[th],th)][2][th];
varStart= proof_obj[Sentity(pc[th],th)][3][th];
varGoal= proof_obj[Sentity(pc[th],th)][4][th];
varPrev= proof_obj[Sentity(pc[th],th)][5][th];
varPath= proof_obj[Sentity(pc[th],th)][6][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto graph_dijkstra3_3;

graph_dijkstra2_4_1_1_join:
arglist = Jwlistcons(varQs,Jwlistcons(varStart,Jwlistcons(varP,Jwlistcons(varPath,NIL,th),th),th),th);
body[1][th] = Smake_nondet(&&graph_dijkstra2_4_1_1,1,th);
Ssave_arg(arglist,th);
Sset_protect(body[1][th],th);
proof_obj[op[th]][0][th] = varP;
proof_obj[op[th]][1][th] = anoV;
proof_obj[op[th]][2][th] = varQs;
proof_obj[op[th]][3][th] = varStart;
proof_obj[op[th]][4][th] = varGoal;
proof_obj[op[th]][5][th] = varPrev;
proof_obj[op[th]][6][th] = varPath;
goto graph_dijkstra2_4_1_2_join;
graph_dijkstra2_4_1_1:
varP= proof_obj[Sentity(pc[th],th)][0][th];
anoV= proof_obj[Sentity(pc[th],th)][1][th];
varQs= proof_obj[Sentity(pc[th],th)][2][th];
varStart= proof_obj[Sentity(pc[th],th)][3][th];
varGoal= proof_obj[Sentity(pc[th],th)][4][th];
varPrev= proof_obj[Sentity(pc[th],th)][5][th];
varPath= proof_obj[Sentity(pc[th],th)][6][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto graph_dijkstra2_4;

graph_dijkstra2_4_1_2_join:
front = Sfront(pc[th],th);
back = Sback(pc[th],th);
for(i=1;i>=0;i--){if(Sprotect(pc[th],th)) Sset_protect(body[i][th],th);
back = Scons(body[i][th],back,th);}
Sconc(front,back,th);
pc[th] = back; Srepair(pc[th],th);
goto loop;
}
graph_dijkstra2_4_2:
arg1 = Jcar(arglist);
arg2 = Jnth(arglist,2);
arg3 = Jnth(arglist,3);
arg4 = Jnth(arglist,4);
Srelease(th);
varQ = Jmakevariant(th);
varQs = Jmakevariant(th);
varStart = Jmakevariant(th);
varGoal = Jmakevariant(th);
varPath = Jmakevariant(th);
Sinc_choice(th);
if(Junify_pair(arg1,Jwlistcons(varQ,varQs,th),th) == YES && Junify_var(arg2,varStart,th) == YES && Junify_var(arg3,varGoal,th) == YES && Junify_var(arg4,varPath,th) == YES)
{
graph_dijkstra2_4_2_0_join:
arglist = Jwlistcons(varQs,Jwlistcons(varStart,Jwlistcons(varGoal,Jwlistcons(varPath,NIL,th),th),th),th);
body[0][th] = Smake_nondet(&&graph_dijkstra2_4_2_0,0,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = varQ;
proof_obj[op[th]][1][th] = varQs;
proof_obj[op[th]][2][th] = varStart;
proof_obj[op[th]][3][th] = varGoal;
proof_obj[op[th]][4][th] = varPath;
goto graph_dijkstra2_4_2_1_join;
graph_dijkstra2_4_2_0:
varQ= proof_obj[Sentity(pc[th],th)][0][th];
varQs= proof_obj[Sentity(pc[th],th)][1][th];
varStart= proof_obj[Sentity(pc[th],th)][2][th];
varGoal= proof_obj[Sentity(pc[th],th)][3][th];
varPath= proof_obj[Sentity(pc[th],th)][4][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto graph_dijkstra2_4;

graph_dijkstra2_4_2_1_join:
front = Sfront(pc[th],th);
back = Sback(pc[th],th);
for(i=0;i>=0;i--){if(Sprotect(pc[th],th)) Sset_protect(body[i][th],th);
back = Scons(body[i][th],back,th);}
Sconc(front,back,th);
pc[th] = back; Srepair(pc[th],th);
goto loop;
}
graph_dijkstra2_4_3:
Srelease(th);
goto allfail;

graph_dijkstra3_3_0:
arg1 = Jcar(arglist);
arg2 = Jnth(arglist,2);
arg3 = Jnth(arglist,3);
Srelease(th);
varPrev = Jmakevariant(th);
anoV = Jmakevariant(th);
Sinc_choice(th);
if(Junify_nil(arg1,th) == YES && Junify_var(arg2,varPrev,th) == YES && Junify(arg3,Jwlistcons(Jmakeconst("none"),Jwlistcons(1073741924,Jwlistcons(Jmakevariant(th),NIL,th),th),th),th) == YES)
{
goto success;
}
graph_dijkstra3_3_1:
arg1 = Jcar(arglist);
arg2 = Jnth(arglist,2);
arg3 = Jnth(arglist,3);
Srelease(th);
anoV = Jmakevariant(th);
varD1 = Jmakevariant(th);
varQs = Jmakevariant(th);
varPrev = Jmakevariant(th);
varD = Jmakevariant(th);
varPath = Jmakevariant(th);
Sinc_choice(th);
if(Junify(arg1,Jwlistcons(Jwlistcons(varPrev,Jwlistcons(varD,Jwlistcons(varPath,NIL,th),th),th),varQs,th),th) == YES && Junify_var(arg2,varPrev,th) == YES && Junify(arg3,Jwlistcons(varPrev,Jwlistcons(varD,Jwlistcons(varPath,NIL,th),th),th),th) == YES)
{
graph_dijkstra3_3_1_0_join:
arglist = Jwlistcons(varQs,Jwlistcons(varPrev,Jwlistcons(Jwlistcons(varPrev,Jwlistcons(varD1,Jwlistcons(Jmakevariant(th),NIL,th),th),th),NIL,th),th),th);
body[0][th] = Smake_nondet(&&graph_dijkstra3_3_1_0,0,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = anoV;
proof_obj[op[th]][1][th] = varD1;
proof_obj[op[th]][2][th] = varQs;
proof_obj[op[th]][3][th] = varPrev;
proof_obj[op[th]][4][th] = varD;
proof_obj[op[th]][5][th] = varPath;
goto graph_dijkstra3_3_1_1_join;
graph_dijkstra3_3_1_0:
anoV= proof_obj[Sentity(pc[th],th)][0][th];
varD1= proof_obj[Sentity(pc[th],th)][1][th];
varQs= proof_obj[Sentity(pc[th],th)][2][th];
varPrev= proof_obj[Sentity(pc[th],th)][3][th];
varD= proof_obj[Sentity(pc[th],th)][4][th];
varPath= proof_obj[Sentity(pc[th],th)][5][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto graph_dijkstra3_3;

graph_dijkstra3_3_1_1_join:
arglist = Jwlistcons(varD,Jwlistcons(varD1,NIL,th),th);
body[1][th] = Smake_det(&&graph_dijkstra3_3_1_1,1,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = anoV;
proof_obj[op[th]][1][th] = varD1;
proof_obj[op[th]][2][th] = varQs;
proof_obj[op[th]][3][th] = varPrev;
proof_obj[op[th]][4][th] = varD;
proof_obj[op[th]][5][th] = varPath;
goto graph_dijkstra3_3_1_2_join;
graph_dijkstra3_3_1_1:
anoV= proof_obj[Sentity(pc[th],th)][0][th];
varD1= proof_obj[Sentity(pc[th],th)][1][th];
varQs= proof_obj[Sentity(pc[th],th)][2][th];
varPrev= proof_obj[Sentity(pc[th],th)][3][th];
varD= proof_obj[Sentity(pc[th],th)][4][th];
varPath= proof_obj[Sentity(pc[th],th)][5][th];
arglist = Sget_arg(th);
subr_number = 77;
{
const int lhs = Jderef(Jcar(arglist),th);
const int rhs = Jderef(Jcadr(arglist),th);
if ((lhs < 0 || lhs >= INT_FLAG) && (rhs < 0 || rhs >= INT_FLAG)) {
Jinc_proof(th);
if (lhs < rhs) goto success;
goto failse;
}
if (Jcallsubr(subr_number,Jwlistcons(lhs,Jwlistcons(rhs,NIL,th),th),NIL,th) == YES) goto success;
goto failse;
}
graph_dijkstra3_3_1_2_join:
body[2][th] = Smake_det(&&graph_dijkstra3_3_1_2,2,th);
Ssave_arg(arglist,th);
goto graph_dijkstra3_3_1_3_join;
graph_dijkstra3_3_1_2:
anoV= proof_obj[Sentity(pc[th],th)][0][th];
varD1= proof_obj[Sentity(pc[th],th)][1][th];
varQs= proof_obj[Sentity(pc[th],th)][2][th];
varPrev= proof_obj[Sentity(pc[th],th)][3][th];
varD= proof_obj[Sentity(pc[th],th)][4][th];
varPath= proof_obj[Sentity(pc[th],th)][5][th];
pc[th] = Scut(pc[th],th); goto loop;
graph_dijkstra3_3_1_3_join:
front = Sfront(pc[th],th);
back = Sback(pc[th],th);
for(i=2;i>=0;i--){if(Sprotect(pc[th],th)) Sset_protect(body[i][th],th);
back = Scons(body[i][th],back,th);}
Sconc(front,back,th);
pc[th] = back; Srepair(pc[th],th);
goto loop;
}
graph_dijkstra3_3_2:
arg1 = Jcar(arglist);
arg2 = Jnth(arglist,2);
arg3 = Jnth(arglist,3);
Srelease(th);
varD = Jmakevariant(th);
varPath = Jmakevariant(th);
varQs = Jmakevariant(th);
varPrev = Jmakevariant(th);
varD1 = Jmakevariant(th);
varP = Jmakevariant(th);
Sinc_choice(th);
if(Junify(arg1,Jwlistcons(Jwlistcons(varPrev,Jwlistcons(varD,Jwlistcons(varPath,NIL,th),th),th),varQs,th),th) == YES && Junify_var(arg2,varPrev,th) == YES && Junify(arg3,Jwlistcons(varPrev,Jwlistcons(varD1,Jwlistcons(varP,NIL,th),th),th),th) == YES)
{
graph_dijkstra3_3_2_0_join:
arglist = Jwlistcons(varQs,Jwlistcons(varPrev,Jwlistcons(Jwlistcons(varPrev,Jwlistcons(varD1,Jwlistcons(varP,NIL,th),th),th),NIL,th),th),th);
body[0][th] = Smake_nondet(&&graph_dijkstra3_3_2_0,0,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = varD;
proof_obj[op[th]][1][th] = varPath;
proof_obj[op[th]][2][th] = varQs;
proof_obj[op[th]][3][th] = varPrev;
proof_obj[op[th]][4][th] = varD1;
proof_obj[op[th]][5][th] = varP;
goto graph_dijkstra3_3_2_1_join;
graph_dijkstra3_3_2_0:
varD= proof_obj[Sentity(pc[th],th)][0][th];
varPath= proof_obj[Sentity(pc[th],th)][1][th];
varQs= proof_obj[Sentity(pc[th],th)][2][th];
varPrev= proof_obj[Sentity(pc[th],th)][3][th];
varD1= proof_obj[Sentity(pc[th],th)][4][th];
varP= proof_obj[Sentity(pc[th],th)][5][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto graph_dijkstra3_3;

graph_dijkstra3_3_2_1_join:
arglist = Jwlistcons(varD,Jwlistcons(varD1,NIL,th),th);
body[1][th] = Smake_det(&&graph_dijkstra3_3_2_1,1,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = varD;
proof_obj[op[th]][1][th] = varPath;
proof_obj[op[th]][2][th] = varQs;
proof_obj[op[th]][3][th] = varPrev;
proof_obj[op[th]][4][th] = varD1;
proof_obj[op[th]][5][th] = varP;
goto graph_dijkstra3_3_2_2_join;
graph_dijkstra3_3_2_1:
varD= proof_obj[Sentity(pc[th],th)][0][th];
varPath= proof_obj[Sentity(pc[th],th)][1][th];
varQs= proof_obj[Sentity(pc[th],th)][2][th];
varPrev= proof_obj[Sentity(pc[th],th)][3][th];
varD1= proof_obj[Sentity(pc[th],th)][4][th];
varP= proof_obj[Sentity(pc[th],th)][5][th];
arglist = Sget_arg(th);
subr_number = 99;
{
const int lhs = Jderef(Jcar(arglist),th);
const int rhs = Jderef(Jcadr(arglist),th);
if ((lhs < 0 || lhs >= INT_FLAG) && (rhs < 0 || rhs >= INT_FLAG)) {
Jinc_proof(th);
if (lhs >= rhs) goto success;
goto failse;
}
if (Jcallsubr(subr_number,Jwlistcons(lhs,Jwlistcons(rhs,NIL,th),th),NIL,th) == YES) goto success;
goto failse;
}
graph_dijkstra3_3_2_2_join:
body[2][th] = Smake_det(&&graph_dijkstra3_3_2_2,2,th);
Ssave_arg(arglist,th);
goto graph_dijkstra3_3_2_3_join;
graph_dijkstra3_3_2_2:
varD= proof_obj[Sentity(pc[th],th)][0][th];
varPath= proof_obj[Sentity(pc[th],th)][1][th];
varQs= proof_obj[Sentity(pc[th],th)][2][th];
varPrev= proof_obj[Sentity(pc[th],th)][3][th];
varD1= proof_obj[Sentity(pc[th],th)][4][th];
varP= proof_obj[Sentity(pc[th],th)][5][th];
pc[th] = Scut(pc[th],th); goto loop;
graph_dijkstra3_3_2_3_join:
front = Sfront(pc[th],th);
back = Sback(pc[th],th);
for(i=2;i>=0;i--){if(Sprotect(pc[th],th)) Sset_protect(body[i][th],th);
back = Scons(body[i][th],back,th);}
Sconc(front,back,th);
pc[th] = back; Srepair(pc[th],th);
goto loop;
}
graph_dijkstra3_3_3:
arg1 = Jcar(arglist);
arg2 = Jnth(arglist,2);
arg3 = Jnth(arglist,3);
Srelease(th);
varQs = Jmakevariant(th);
varPrev = Jmakevariant(th);
varD = Jmakevariant(th);
varPath = Jmakevariant(th);
Sinc_choice(th);
if(Junify(arg1,Jwlistcons(Jwlistcons(varPrev,Jwlistcons(varD,Jwlistcons(varPath,NIL,th),th),th),varQs,th),th) == YES && Junify_var(arg2,varPrev,th) == YES && Junify(arg3,Jwlistcons(varPrev,Jwlistcons(varD,Jwlistcons(varPath,NIL,th),th),th),th) == YES)
{
goto success;
}
graph_dijkstra3_3_4:
arg1 = Jcar(arglist);
arg2 = Jnth(arglist,2);
arg3 = Jnth(arglist,3);
Srelease(th);
anoV = Jmakevariant(th);
varQs = Jmakevariant(th);
varPrev = Jmakevariant(th);
varD1 = Jmakevariant(th);
varP = Jmakevariant(th);
Sinc_choice(th);
if(Junify_pair(arg1,Jwlistcons(Jmakevariant(th),varQs,th),th) == YES && Junify_var(arg2,varPrev,th) == YES && Junify(arg3,Jwlistcons(varPrev,Jwlistcons(varD1,Jwlistcons(varP,NIL,th),th),th),th) == YES)
{
graph_dijkstra3_3_4_0_join:
arglist = Jwlistcons(varQs,Jwlistcons(varPrev,Jwlistcons(Jwlistcons(varPrev,Jwlistcons(varD1,Jwlistcons(varP,NIL,th),th),th),NIL,th),th),th);
body[0][th] = Smake_nondet(&&graph_dijkstra3_3_4_0,0,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = anoV;
proof_obj[op[th]][1][th] = varQs;
proof_obj[op[th]][2][th] = varPrev;
proof_obj[op[th]][3][th] = varD1;
proof_obj[op[th]][4][th] = varP;
goto graph_dijkstra3_3_4_1_join;
graph_dijkstra3_3_4_0:
anoV= proof_obj[Sentity(pc[th],th)][0][th];
varQs= proof_obj[Sentity(pc[th],th)][1][th];
varPrev= proof_obj[Sentity(pc[th],th)][2][th];
varD1= proof_obj[Sentity(pc[th],th)][3][th];
varP= proof_obj[Sentity(pc[th],th)][4][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto graph_dijkstra3_3;

graph_dijkstra3_3_4_1_join:
front = Sfront(pc[th],th);
back = Sback(pc[th],th);
for(i=0;i>=0;i--){if(Sprotect(pc[th],th)) Sset_protect(body[i][th],th);
back = Scons(body[i][th],back,th);}
Sconc(front,back,th);
pc[th] = back; Srepair(pc[th],th);
goto loop;
}
graph_dijkstra3_3_5:
Srelease(th);
goto allfail;

graph_init_2_0:
arg1 = Jcar(arglist);
arg2 = Jnth(arglist,2);
Srelease(th);
varStart = Jmakevariant(th);
Sinc_choice(th);
if(Junify_var(arg1,varStart,th) == YES && Junify(arg2,Jwlistcons(Jwlistcons(varStart,Jwlistcons(1073741824,Jwlistcons(Jmakeconst("none"),NIL,th),th),th),Jwlistcons(Jwlistcons(Jmakeconst("none"),Jwlistcons(1073741924,Jwlistcons(1073741824,NIL,th),th),th),NIL,th),th),th) == YES)
{
goto success;
}
graph_init_2_1:
Srelease(th);
goto allfail;

graph_new_2_0:
arg1 = Jcar(arglist);
arg2 = Jnth(arglist,2);
Srelease(th);
varV = Jmakevariant(th);
anoV = Jmakevariant(th);
varP = Jmakevariant(th);
Sinc_choice(th);
if(Junify(arg1,Jwlistcons(varV,Jwlistcons(Jmakevariant(th),Jwlistcons(varP,NIL,th),th),th),th) == YES && Junify_nil(arg2,th) == YES)
{
goto success;
}
graph_new_2_1:
arg1 = Jcar(arglist);
arg2 = Jnth(arglist,2);
Srelease(th);
varP = Jmakevariant(th);
anoV = Jmakevariant(th);
varV = Jmakevariant(th);
varQs = Jmakevariant(th);
Sinc_choice(th);
if(Junify(arg1,Jwlistcons(varV,Jwlistcons(Jmakevariant(th),Jwlistcons(varP,NIL,th),th),th),th) == YES && Junify(arg2,Jwlistcons(Jwlistcons(Jmakevariant(th),Jwlistcons(Jmakevariant(th),Jwlistcons(varV,NIL,th),th),th),varQs,th),th) == YES)
{
graph_new_2_1_0_join:
body[0][th] = Smake_det(&&graph_new_2_1_0,0,th);
Ssave_arg(arglist,th);
goto graph_new_2_1_1_join;
graph_new_2_1_0:
varP= proof_obj[Sentity(pc[th],th)][0][th];
anoV= proof_obj[Sentity(pc[th],th)][1][th];
varV= proof_obj[Sentity(pc[th],th)][2][th];
varQs= proof_obj[Sentity(pc[th],th)][3][th];
pc[th] = Scut(pc[th],th); goto loop;
graph_new_2_1_1_join:
body[1][th] = Smake_det(&&graph_new_2_1_1,1,th);
Ssave_arg(arglist,th);
goto graph_new_2_1_2_join;
graph_new_2_1_1:
goto failse;
graph_new_2_1_2_join:
front = Sfront(pc[th],th);
back = Sback(pc[th],th);
for(i=1;i>=0;i--){if(Sprotect(pc[th],th)) Sset_protect(body[i][th],th);
back = Scons(body[i][th],back,th);}
Sconc(front,back,th);
pc[th] = back; Srepair(pc[th],th);
goto loop;
}
graph_new_2_2:
arg1 = Jcar(arglist);
arg2 = Jnth(arglist,2);
Srelease(th);
varV = Jmakevariant(th);
varP = Jmakevariant(th);
anoV = Jmakevariant(th);
varQs = Jmakevariant(th);
Sinc_choice(th);
if(Junify(arg1,Jwlistcons(varV,Jwlistcons(Jmakevariant(th),Jwlistcons(varP,NIL,th),th),th),th) == YES && Junify_pair(arg2,Jwlistcons(Jmakevariant(th),varQs,th),th) == YES)
{
graph_new_2_2_0_join:
arglist = Jwlistcons(Jwlistcons(varV,Jwlistcons(Jmakevariant(th),Jwlistcons(varP,NIL,th),th),th),Jwlistcons(varQs,NIL,th),th);
body[0][th] = Smake_nondet(&&graph_new_2_2_0,0,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = varV;
proof_obj[op[th]][1][th] = varP;
proof_obj[op[th]][2][th] = anoV;
proof_obj[op[th]][3][th] = varQs;
goto graph_new_2_2_1_join;
graph_new_2_2_0:
varV= proof_obj[Sentity(pc[th],th)][0][th];
varP= proof_obj[Sentity(pc[th],th)][1][th];
anoV= proof_obj[Sentity(pc[th],th)][2][th];
varQs= proof_obj[Sentity(pc[th],th)][3][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto graph_new_2;

graph_new_2_2_1_join:
front = Sfront(pc[th],th);
back = Sback(pc[th],th);
for(i=0;i>=0;i--){if(Sprotect(pc[th],th)) Sset_protect(body[i][th],th);
back = Scons(body[i][th],back,th);}
Sconc(front,back,th);
pc[th] = back; Srepair(pc[th],th);
goto loop;
}
graph_new_2_3:
Srelease(th);
goto allfail;

graph_get_shortest_3_0:
arg1 = Jcar(arglist);
arg2 = Jnth(arglist,2);
arg3 = Jnth(arglist,3);
Srelease(th);
anoV = Jmakevariant(th);
varV = Jmakevariant(th);
varD = Jmakevariant(th);
Sinc_choice(th);
if(Junify(arg1,Jwlistcons(Jwlistcons(varV,Jwlistcons(varD,Jwlistcons(Jmakevariant(th),NIL,th),th),th),NIL,th),th) == YES && 1 && Junify(arg3,Jwlistcons(varV,Jwlistcons(varD,NIL,th),th),th) == YES)
{
goto success;
}
graph_get_shortest_3_1:
arg1 = Jcar(arglist);
arg2 = Jnth(arglist,2);
arg3 = Jnth(arglist,3);
Srelease(th);
anoV = Jmakevariant(th);
varV1 = Jmakevariant(th);
varD1 = Jmakevariant(th);
varQ = Jmakevariant(th);
varQs = Jmakevariant(th);
varA = Jmakevariant(th);
varV = Jmakevariant(th);
varD = Jmakevariant(th);
Sinc_choice(th);
if(Junify_pair(arg1,Jwlistcons(varQ,varQs,th),th) == YES && Junify_var(arg2,varA,th) == YES && Junify(arg3,Jwlistcons(varV,Jwlistcons(varD,NIL,th),th),th) == YES)
{
graph_get_shortest_3_1_0_join:
arglist = Jwlistcons(varQ,Jwlistcons(varA,NIL,th),th);
body[0][th] = Smake_nondet(&&graph_get_shortest_3_1_0,0,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = anoV;
proof_obj[op[th]][1][th] = varV1;
proof_obj[op[th]][2][th] = varD1;
proof_obj[op[th]][3][th] = varQ;
proof_obj[op[th]][4][th] = varQs;
proof_obj[op[th]][5][th] = varA;
proof_obj[op[th]][6][th] = varV;
proof_obj[op[th]][7][th] = varD;
goto graph_get_shortest_3_1_1_join;
graph_get_shortest_3_1_0:
anoV= proof_obj[Sentity(pc[th],th)][0][th];
varV1= proof_obj[Sentity(pc[th],th)][1][th];
varD1= proof_obj[Sentity(pc[th],th)][2][th];
varQ= proof_obj[Sentity(pc[th],th)][3][th];
varQs= proof_obj[Sentity(pc[th],th)][4][th];
varA= proof_obj[Sentity(pc[th],th)][5][th];
varV= proof_obj[Sentity(pc[th],th)][6][th];
varD= proof_obj[Sentity(pc[th],th)][7][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto graph_new_2;

graph_get_shortest_3_1_1_join:
arglist = Jwlistcons(Jwlistcons(varV,Jwlistcons(varD,Jwlistcons(Jmakevariant(th),NIL,th),th),th),Jwlistcons(varQ,NIL,th),th);
body[1][th] = Smake_det(&&graph_get_shortest_3_1_1,1,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = anoV;
proof_obj[op[th]][1][th] = varV1;
proof_obj[op[th]][2][th] = varD1;
proof_obj[op[th]][3][th] = varQ;
proof_obj[op[th]][4][th] = varQs;
proof_obj[op[th]][5][th] = varA;
proof_obj[op[th]][6][th] = varV;
proof_obj[op[th]][7][th] = varD;
goto graph_get_shortest_3_1_2_join;
graph_get_shortest_3_1_1:
anoV= proof_obj[Sentity(pc[th],th)][0][th];
varV1= proof_obj[Sentity(pc[th],th)][1][th];
varD1= proof_obj[Sentity(pc[th],th)][2][th];
varQ= proof_obj[Sentity(pc[th],th)][3][th];
varQs= proof_obj[Sentity(pc[th],th)][4][th];
varA= proof_obj[Sentity(pc[th],th)][5][th];
varV= proof_obj[Sentity(pc[th],th)][6][th];
varD= proof_obj[Sentity(pc[th],th)][7][th];
arglist = Sget_arg(th);
subr_number = 198;
if(Jcallsubr(subr_number,Jderef(arglist,th),NIL,th) == YES){
goto success;}
else goto failse;
graph_get_shortest_3_1_2_join:
arglist = Jwlistcons(varQs,Jwlistcons(varA,Jwlistcons(Jwlistcons(varV1,Jwlistcons(varD1,NIL,th),th),NIL,th),th),th);
body[2][th] = Smake_nondet(&&graph_get_shortest_3_1_2,2,th);
Ssave_arg(arglist,th);
Sset_protect(body[2][th],th);
proof_obj[op[th]][0][th] = anoV;
proof_obj[op[th]][1][th] = varV1;
proof_obj[op[th]][2][th] = varD1;
proof_obj[op[th]][3][th] = varQ;
proof_obj[op[th]][4][th] = varQs;
proof_obj[op[th]][5][th] = varA;
proof_obj[op[th]][6][th] = varV;
proof_obj[op[th]][7][th] = varD;
goto graph_get_shortest_3_1_3_join;
graph_get_shortest_3_1_2:
anoV= proof_obj[Sentity(pc[th],th)][0][th];
varV1= proof_obj[Sentity(pc[th],th)][1][th];
varD1= proof_obj[Sentity(pc[th],th)][2][th];
varQ= proof_obj[Sentity(pc[th],th)][3][th];
varQs= proof_obj[Sentity(pc[th],th)][4][th];
varA= proof_obj[Sentity(pc[th],th)][5][th];
varV= proof_obj[Sentity(pc[th],th)][6][th];
varD= proof_obj[Sentity(pc[th],th)][7][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto graph_get_shortest_3;

graph_get_shortest_3_1_3_join:
arglist = Jwlistcons(varD,Jwlistcons(varD1,NIL,th),th);
body[3][th] = Smake_det(&&graph_get_shortest_3_1_3,3,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = anoV;
proof_obj[op[th]][1][th] = varV1;
proof_obj[op[th]][2][th] = varD1;
proof_obj[op[th]][3][th] = varQ;
proof_obj[op[th]][4][th] = varQs;
proof_obj[op[th]][5][th] = varA;
proof_obj[op[th]][6][th] = varV;
proof_obj[op[th]][7][th] = varD;
goto graph_get_shortest_3_1_4_join;
graph_get_shortest_3_1_3:
anoV= proof_obj[Sentity(pc[th],th)][0][th];
varV1= proof_obj[Sentity(pc[th],th)][1][th];
varD1= proof_obj[Sentity(pc[th],th)][2][th];
varQ= proof_obj[Sentity(pc[th],th)][3][th];
varQs= proof_obj[Sentity(pc[th],th)][4][th];
varA= proof_obj[Sentity(pc[th],th)][5][th];
varV= proof_obj[Sentity(pc[th],th)][6][th];
varD= proof_obj[Sentity(pc[th],th)][7][th];
arglist = Sget_arg(th);
subr_number = 77;
{
const int lhs = Jderef(Jcar(arglist),th);
const int rhs = Jderef(Jcadr(arglist),th);
if ((lhs < 0 || lhs >= INT_FLAG) && (rhs < 0 || rhs >= INT_FLAG)) {
Jinc_proof(th);
if (lhs < rhs) goto success;
goto failse;
}
if (Jcallsubr(subr_number,Jwlistcons(lhs,Jwlistcons(rhs,NIL,th),th),NIL,th) == YES) goto success;
goto failse;
}
graph_get_shortest_3_1_4_join:
body[4][th] = Smake_det(&&graph_get_shortest_3_1_4,4,th);
Ssave_arg(arglist,th);
goto graph_get_shortest_3_1_5_join;
graph_get_shortest_3_1_4:
anoV= proof_obj[Sentity(pc[th],th)][0][th];
varV1= proof_obj[Sentity(pc[th],th)][1][th];
varD1= proof_obj[Sentity(pc[th],th)][2][th];
varQ= proof_obj[Sentity(pc[th],th)][3][th];
varQs= proof_obj[Sentity(pc[th],th)][4][th];
varA= proof_obj[Sentity(pc[th],th)][5][th];
varV= proof_obj[Sentity(pc[th],th)][6][th];
varD= proof_obj[Sentity(pc[th],th)][7][th];
pc[th] = Scut(pc[th],th); goto loop;
graph_get_shortest_3_1_5_join:
front = Sfront(pc[th],th);
back = Sback(pc[th],th);
for(i=4;i>=0;i--){if(Sprotect(pc[th],th)) Sset_protect(body[i][th],th);
back = Scons(body[i][th],back,th);}
Sconc(front,back,th);
pc[th] = back; Srepair(pc[th],th);
goto loop;
}
graph_get_shortest_3_2:
arg1 = Jcar(arglist);
arg2 = Jnth(arglist,2);
arg3 = Jnth(arglist,3);
Srelease(th);
varV = Jmakevariant(th);
anoV = Jmakevariant(th);
varD = Jmakevariant(th);
varQ = Jmakevariant(th);
varQs = Jmakevariant(th);
varA = Jmakevariant(th);
varV1 = Jmakevariant(th);
varD1 = Jmakevariant(th);
Sinc_choice(th);
if(Junify_pair(arg1,Jwlistcons(varQ,varQs,th),th) == YES && Junify_var(arg2,varA,th) == YES && Junify(arg3,Jwlistcons(varV1,Jwlistcons(varD1,NIL,th),th),th) == YES)
{
graph_get_shortest_3_2_0_join:
arglist = Jwlistcons(varQ,Jwlistcons(varA,NIL,th),th);
body[0][th] = Smake_nondet(&&graph_get_shortest_3_2_0,0,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = varV;
proof_obj[op[th]][1][th] = anoV;
proof_obj[op[th]][2][th] = varD;
proof_obj[op[th]][3][th] = varQ;
proof_obj[op[th]][4][th] = varQs;
proof_obj[op[th]][5][th] = varA;
proof_obj[op[th]][6][th] = varV1;
proof_obj[op[th]][7][th] = varD1;
goto graph_get_shortest_3_2_1_join;
graph_get_shortest_3_2_0:
varV= proof_obj[Sentity(pc[th],th)][0][th];
anoV= proof_obj[Sentity(pc[th],th)][1][th];
varD= proof_obj[Sentity(pc[th],th)][2][th];
varQ= proof_obj[Sentity(pc[th],th)][3][th];
varQs= proof_obj[Sentity(pc[th],th)][4][th];
varA= proof_obj[Sentity(pc[th],th)][5][th];
varV1= proof_obj[Sentity(pc[th],th)][6][th];
varD1= proof_obj[Sentity(pc[th],th)][7][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto graph_new_2;

graph_get_shortest_3_2_1_join:
arglist = Jwlistcons(Jwlistcons(varV,Jwlistcons(varD,Jwlistcons(Jmakevariant(th),NIL,th),th),th),Jwlistcons(varQ,NIL,th),th);
body[1][th] = Smake_det(&&graph_get_shortest_3_2_1,1,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = varV;
proof_obj[op[th]][1][th] = anoV;
proof_obj[op[th]][2][th] = varD;
proof_obj[op[th]][3][th] = varQ;
proof_obj[op[th]][4][th] = varQs;
proof_obj[op[th]][5][th] = varA;
proof_obj[op[th]][6][th] = varV1;
proof_obj[op[th]][7][th] = varD1;
goto graph_get_shortest_3_2_2_join;
graph_get_shortest_3_2_1:
varV= proof_obj[Sentity(pc[th],th)][0][th];
anoV= proof_obj[Sentity(pc[th],th)][1][th];
varD= proof_obj[Sentity(pc[th],th)][2][th];
varQ= proof_obj[Sentity(pc[th],th)][3][th];
varQs= proof_obj[Sentity(pc[th],th)][4][th];
varA= proof_obj[Sentity(pc[th],th)][5][th];
varV1= proof_obj[Sentity(pc[th],th)][6][th];
varD1= proof_obj[Sentity(pc[th],th)][7][th];
arglist = Sget_arg(th);
subr_number = 198;
if(Jcallsubr(subr_number,Jderef(arglist,th),NIL,th) == YES){
goto success;}
else goto failse;
graph_get_shortest_3_2_2_join:
arglist = Jwlistcons(varQs,Jwlistcons(varA,Jwlistcons(Jwlistcons(varV1,Jwlistcons(varD1,NIL,th),th),NIL,th),th),th);
body[2][th] = Smake_nondet(&&graph_get_shortest_3_2_2,2,th);
Ssave_arg(arglist,th);
Sset_protect(body[2][th],th);
proof_obj[op[th]][0][th] = varV;
proof_obj[op[th]][1][th] = anoV;
proof_obj[op[th]][2][th] = varD;
proof_obj[op[th]][3][th] = varQ;
proof_obj[op[th]][4][th] = varQs;
proof_obj[op[th]][5][th] = varA;
proof_obj[op[th]][6][th] = varV1;
proof_obj[op[th]][7][th] = varD1;
goto graph_get_shortest_3_2_3_join;
graph_get_shortest_3_2_2:
varV= proof_obj[Sentity(pc[th],th)][0][th];
anoV= proof_obj[Sentity(pc[th],th)][1][th];
varD= proof_obj[Sentity(pc[th],th)][2][th];
varQ= proof_obj[Sentity(pc[th],th)][3][th];
varQs= proof_obj[Sentity(pc[th],th)][4][th];
varA= proof_obj[Sentity(pc[th],th)][5][th];
varV1= proof_obj[Sentity(pc[th],th)][6][th];
varD1= proof_obj[Sentity(pc[th],th)][7][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto graph_get_shortest_3;

graph_get_shortest_3_2_3_join:
arglist = Jwlistcons(varD,Jwlistcons(varD1,NIL,th),th);
body[3][th] = Smake_det(&&graph_get_shortest_3_2_3,3,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = varV;
proof_obj[op[th]][1][th] = anoV;
proof_obj[op[th]][2][th] = varD;
proof_obj[op[th]][3][th] = varQ;
proof_obj[op[th]][4][th] = varQs;
proof_obj[op[th]][5][th] = varA;
proof_obj[op[th]][6][th] = varV1;
proof_obj[op[th]][7][th] = varD1;
goto graph_get_shortest_3_2_4_join;
graph_get_shortest_3_2_3:
varV= proof_obj[Sentity(pc[th],th)][0][th];
anoV= proof_obj[Sentity(pc[th],th)][1][th];
varD= proof_obj[Sentity(pc[th],th)][2][th];
varQ= proof_obj[Sentity(pc[th],th)][3][th];
varQs= proof_obj[Sentity(pc[th],th)][4][th];
varA= proof_obj[Sentity(pc[th],th)][5][th];
varV1= proof_obj[Sentity(pc[th],th)][6][th];
varD1= proof_obj[Sentity(pc[th],th)][7][th];
arglist = Sget_arg(th);
subr_number = 99;
{
const int lhs = Jderef(Jcar(arglist),th);
const int rhs = Jderef(Jcadr(arglist),th);
if ((lhs < 0 || lhs >= INT_FLAG) && (rhs < 0 || rhs >= INT_FLAG)) {
Jinc_proof(th);
if (lhs >= rhs) goto success;
goto failse;
}
if (Jcallsubr(subr_number,Jwlistcons(lhs,Jwlistcons(rhs,NIL,th),th),NIL,th) == YES) goto success;
goto failse;
}
graph_get_shortest_3_2_4_join:
body[4][th] = Smake_det(&&graph_get_shortest_3_2_4,4,th);
Ssave_arg(arglist,th);
goto graph_get_shortest_3_2_5_join;
graph_get_shortest_3_2_4:
varV= proof_obj[Sentity(pc[th],th)][0][th];
anoV= proof_obj[Sentity(pc[th],th)][1][th];
varD= proof_obj[Sentity(pc[th],th)][2][th];
varQ= proof_obj[Sentity(pc[th],th)][3][th];
varQs= proof_obj[Sentity(pc[th],th)][4][th];
varA= proof_obj[Sentity(pc[th],th)][5][th];
varV1= proof_obj[Sentity(pc[th],th)][6][th];
varD1= proof_obj[Sentity(pc[th],th)][7][th];
pc[th] = Scut(pc[th],th); goto loop;
graph_get_shortest_3_2_5_join:
front = Sfront(pc[th],th);
back = Sback(pc[th],th);
for(i=4;i>=0;i--){if(Sprotect(pc[th],th)) Sset_protect(body[i][th],th);
back = Scons(body[i][th],back,th);}
Sconc(front,back,th);
pc[th] = back; Srepair(pc[th],th);
goto loop;
}
graph_get_shortest_3_3:
arg1 = Jcar(arglist);
arg2 = Jnth(arglist,2);
arg3 = Jnth(arglist,3);
Srelease(th);
varQ = Jmakevariant(th);
varQs = Jmakevariant(th);
varA = Jmakevariant(th);
varV = Jmakevariant(th);
Sinc_choice(th);
if(Junify_pair(arg1,Jwlistcons(varQ,varQs,th),th) == YES && Junify_var(arg2,varA,th) == YES && Junify_var(arg3,varV,th) == YES)
{
graph_get_shortest_3_3_0_join:
arglist = Jwlistcons(varQs,Jwlistcons(varA,Jwlistcons(varV,NIL,th),th),th);
body[0][th] = Smake_nondet(&&graph_get_shortest_3_3_0,0,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = varQ;
proof_obj[op[th]][1][th] = varQs;
proof_obj[op[th]][2][th] = varA;
proof_obj[op[th]][3][th] = varV;
goto graph_get_shortest_3_3_1_join;
graph_get_shortest_3_3_0:
varQ= proof_obj[Sentity(pc[th],th)][0][th];
varQs= proof_obj[Sentity(pc[th],th)][1][th];
varA= proof_obj[Sentity(pc[th],th)][2][th];
varV= proof_obj[Sentity(pc[th],th)][3][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto graph_get_shortest_3;

graph_get_shortest_3_3_1_join:
front = Sfront(pc[th],th);
back = Sback(pc[th],th);
for(i=0;i>=0;i--){if(Sprotect(pc[th],th)) Sset_protect(body[i][th],th);
back = Scons(body[i][th],back,th);}
Sconc(front,back,th);
pc[th] = back; Srepair(pc[th],th);
goto loop;
}
graph_get_shortest_3_4:
Srelease(th);
goto allfail;

graph_add_candidate_3_0:
arg1 = Jcar(arglist);
arg2 = Jnth(arglist,2);
arg3 = Jnth(arglist,3);
Srelease(th);
varEs = Jmakevariant(th);
varV = Jmakevariant(th);
varD = Jmakevariant(th);
varG = Jmakevariant(th);
varQ = Jmakevariant(th);
varQ1 = Jmakevariant(th);
Sinc_choice(th);
if(Junify_var(arg1,varG,th) == YES && Junify_var(arg2,varQ,th) == YES && Junify_var(arg3,varQ1,th) == YES)
{
graph_add_candidate_3_0_0_join:
arglist = Jwlistcons(1073741826,Jwlistcons(varG,Jwlistcons(varEs,NIL,th),th),th);
body[0][th] = Smake_det(&&graph_add_candidate_3_0_0,0,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = varEs;
proof_obj[op[th]][1][th] = varV;
proof_obj[op[th]][2][th] = varD;
proof_obj[op[th]][3][th] = varG;
proof_obj[op[th]][4][th] = varQ;
proof_obj[op[th]][5][th] = varQ1;
goto graph_add_candidate_3_0_1_join;
graph_add_candidate_3_0_0:
varEs= proof_obj[Sentity(pc[th],th)][0][th];
varV= proof_obj[Sentity(pc[th],th)][1][th];
varD= proof_obj[Sentity(pc[th],th)][2][th];
varG= proof_obj[Sentity(pc[th],th)][3][th];
varQ= proof_obj[Sentity(pc[th],th)][4][th];
varQ1= proof_obj[Sentity(pc[th],th)][5][th];
arglist = Sget_arg(th);
subr_number = 337;
if(Jcallsubr(subr_number,Jderef(arglist,th),NIL,th) == YES){
goto success;}
else goto failse;
graph_add_candidate_3_0_1_join:
arglist = Jwlistcons(varQ,Jwlistcons(varQ,Jwlistcons(Jwlistcons(varV,Jwlistcons(varD,NIL,th),th),NIL,th),th),th);
body[1][th] = Smake_nondet(&&graph_add_candidate_3_0_1,1,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = varEs;
proof_obj[op[th]][1][th] = varV;
proof_obj[op[th]][2][th] = varD;
proof_obj[op[th]][3][th] = varG;
proof_obj[op[th]][4][th] = varQ;
proof_obj[op[th]][5][th] = varQ1;
goto graph_add_candidate_3_0_2_join;
graph_add_candidate_3_0_1:
varEs= proof_obj[Sentity(pc[th],th)][0][th];
varV= proof_obj[Sentity(pc[th],th)][1][th];
varD= proof_obj[Sentity(pc[th],th)][2][th];
varG= proof_obj[Sentity(pc[th],th)][3][th];
varQ= proof_obj[Sentity(pc[th],th)][4][th];
varQ1= proof_obj[Sentity(pc[th],th)][5][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto graph_get_shortest_3;

graph_add_candidate_3_0_2_join:
arglist = Jwlistcons(varQ,Jwlistcons(varEs,Jwlistcons(varV,Jwlistcons(varD,Jwlistcons(varQ1,NIL,th),th),th),th),th);
body[2][th] = Smake_nondet(&&graph_add_candidate_3_0_2,2,th);
Ssave_arg(arglist,th);
Sset_protect(body[2][th],th);
proof_obj[op[th]][0][th] = varEs;
proof_obj[op[th]][1][th] = varV;
proof_obj[op[th]][2][th] = varD;
proof_obj[op[th]][3][th] = varG;
proof_obj[op[th]][4][th] = varQ;
proof_obj[op[th]][5][th] = varQ1;
goto graph_add_candidate_3_0_3_join;
graph_add_candidate_3_0_2:
varEs= proof_obj[Sentity(pc[th],th)][0][th];
varV= proof_obj[Sentity(pc[th],th)][1][th];
varD= proof_obj[Sentity(pc[th],th)][2][th];
varG= proof_obj[Sentity(pc[th],th)][3][th];
varQ= proof_obj[Sentity(pc[th],th)][4][th];
varQ1= proof_obj[Sentity(pc[th],th)][5][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto graph_add_candidate1_5;

graph_add_candidate_3_0_3_join:
front = Sfront(pc[th],th);
back = Sback(pc[th],th);
for(i=2;i>=0;i--){if(Sprotect(pc[th],th)) Sset_protect(body[i][th],th);
back = Scons(body[i][th],back,th);}
Sconc(front,back,th);
pc[th] = back; Srepair(pc[th],th);
goto loop;
}
graph_add_candidate_3_1:
Srelease(th);
goto allfail;

graph_add_candidate1_5_0:
arg1 = Jcar(arglist);
arg2 = Jnth(arglist,2);
arg3 = Jnth(arglist,3);
arg4 = Jnth(arglist,4);
arg5 = Jnth(arglist,5);
Srelease(th);
varV = Jmakevariant(th);
varD = Jmakevariant(th);
varQ = Jmakevariant(th);
Sinc_choice(th);
if(Junify_var(arg1,varQ,th) == YES && Junify_nil(arg2,th) == YES && Junify_var(arg3,varV,th) == YES && Junify_var(arg4,varD,th) == YES && Junify_var(arg5,varQ,th) == YES)
{
goto success;
}
graph_add_candidate1_5_1:
arg1 = Jcar(arglist);
arg2 = Jnth(arglist,2);
arg3 = Jnth(arglist,3);
arg4 = Jnth(arglist,4);
arg5 = Jnth(arglist,5);
Srelease(th);
varQ = Jmakevariant(th);
varD1 = Jmakevariant(th);
varEs = Jmakevariant(th);
varD = Jmakevariant(th);
varP = Jmakevariant(th);
varD2 = Jmakevariant(th);
varV = Jmakevariant(th);
varQs = Jmakevariant(th);
Sinc_choice(th);
if(Junify_var(arg1,varQ,th) == YES && Junify(arg2,Jwlistcons(Jwcons(Jmakepred("ew"),Jwcons(varV,Jwcons(varP,Jwcons(varD1,NIL,th),th),th),th),varEs,th),th) == YES && Junify_var(arg3,varV,th) == YES && Junify_var(arg4,varD,th) == YES && Junify(arg5,Jwlistcons(Jwlistcons(varP,Jwlistcons(varD2,Jwlistcons(varV,NIL,th),th),th),varQs,th),th) == YES)
{
graph_add_candidate1_5_1_0_join:
arglist = Jwlistcons(varD2,Jwlistcons(Jwcons(2096,Jwcons(varD,Jwcons(varD1,NIL,th),th),th),NIL,th),th);
body[0][th] = Smake_det(&&graph_add_candidate1_5_1_0,0,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = varQ;
proof_obj[op[th]][1][th] = varD1;
proof_obj[op[th]][2][th] = varEs;
proof_obj[op[th]][3][th] = varD;
proof_obj[op[th]][4][th] = varP;
proof_obj[op[th]][5][th] = varD2;
proof_obj[op[th]][6][th] = varV;
proof_obj[op[th]][7][th] = varQs;
goto graph_add_candidate1_5_1_1_join;
graph_add_candidate1_5_1_0:
varQ= proof_obj[Sentity(pc[th],th)][0][th];
varD1= proof_obj[Sentity(pc[th],th)][1][th];
varEs= proof_obj[Sentity(pc[th],th)][2][th];
varD= proof_obj[Sentity(pc[th],th)][3][th];
varP= proof_obj[Sentity(pc[th],th)][4][th];
varD2= proof_obj[Sentity(pc[th],th)][5][th];
varV= proof_obj[Sentity(pc[th],th)][6][th];
varQs= proof_obj[Sentity(pc[th],th)][7][th];
arglist = Sget_arg(th);
subr_number = 187;
if(Jcallsubr(subr_number,Jderef(arglist,th),NIL,th) == YES){
goto success;}
else goto failse;
graph_add_candidate1_5_1_1_join:
arglist = Jwlistcons(varQ,Jwlistcons(varEs,Jwlistcons(varV,Jwlistcons(varD,Jwlistcons(varQs,NIL,th),th),th),th),th);
body[1][th] = Smake_nondet(&&graph_add_candidate1_5_1_1,1,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = varQ;
proof_obj[op[th]][1][th] = varD1;
proof_obj[op[th]][2][th] = varEs;
proof_obj[op[th]][3][th] = varD;
proof_obj[op[th]][4][th] = varP;
proof_obj[op[th]][5][th] = varD2;
proof_obj[op[th]][6][th] = varV;
proof_obj[op[th]][7][th] = varQs;
goto graph_add_candidate1_5_1_2_join;
graph_add_candidate1_5_1_1:
varQ= proof_obj[Sentity(pc[th],th)][0][th];
varD1= proof_obj[Sentity(pc[th],th)][1][th];
varEs= proof_obj[Sentity(pc[th],th)][2][th];
varD= proof_obj[Sentity(pc[th],th)][3][th];
varP= proof_obj[Sentity(pc[th],th)][4][th];
varD2= proof_obj[Sentity(pc[th],th)][5][th];
varV= proof_obj[Sentity(pc[th],th)][6][th];
varQs= proof_obj[Sentity(pc[th],th)][7][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto graph_add_candidate1_5;

graph_add_candidate1_5_1_2_join:
front = Sfront(pc[th],th);
back = Sback(pc[th],th);
for(i=1;i>=0;i--){if(Sprotect(pc[th],th)) Sset_protect(body[i][th],th);
back = Scons(body[i][th],back,th);}
Sconc(front,back,th);
pc[th] = back; Srepair(pc[th],th);
goto loop;
}
graph_add_candidate1_5_2:
arg1 = Jcar(arglist);
arg2 = Jnth(arglist,2);
arg3 = Jnth(arglist,3);
arg4 = Jnth(arglist,4);
arg5 = Jnth(arglist,5);
Srelease(th);
varQ = Jmakevariant(th);
anoV = Jmakevariant(th);
varEs = Jmakevariant(th);
varV = Jmakevariant(th);
varD = Jmakevariant(th);
varQs = Jmakevariant(th);
Sinc_choice(th);
if(Junify_var(arg1,varQ,th) == YES && Junify_pair(arg2,Jwlistcons(Jmakevariant(th),varEs,th),th) == YES && Junify_var(arg3,varV,th) == YES && Junify_var(arg4,varD,th) == YES && Junify_var(arg5,varQs,th) == YES)
{
graph_add_candidate1_5_2_0_join:
arglist = Jwlistcons(varQ,Jwlistcons(varEs,Jwlistcons(varV,Jwlistcons(varD,Jwlistcons(varQs,NIL,th),th),th),th),th);
body[0][th] = Smake_nondet(&&graph_add_candidate1_5_2_0,0,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = varQ;
proof_obj[op[th]][1][th] = anoV;
proof_obj[op[th]][2][th] = varEs;
proof_obj[op[th]][3][th] = varV;
proof_obj[op[th]][4][th] = varD;
proof_obj[op[th]][5][th] = varQs;
goto graph_add_candidate1_5_2_1_join;
graph_add_candidate1_5_2_0:
varQ= proof_obj[Sentity(pc[th],th)][0][th];
anoV= proof_obj[Sentity(pc[th],th)][1][th];
varEs= proof_obj[Sentity(pc[th],th)][2][th];
varV= proof_obj[Sentity(pc[th],th)][3][th];
varD= proof_obj[Sentity(pc[th],th)][4][th];
varQs= proof_obj[Sentity(pc[th],th)][5][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto graph_add_candidate1_5;

graph_add_candidate1_5_2_1_join:
front = Sfront(pc[th],th);
back = Sback(pc[th],th);
for(i=0;i>=0;i--){if(Sprotect(pc[th],th)) Sset_protect(body[i][th],th);
back = Scons(body[i][th],back,th);}
Sconc(front,back,th);
pc[th] = back; Srepair(pc[th],th);
goto loop;
}
graph_add_candidate1_5_3:
Srelease(th);
goto allfail;

graph_member1_2_0:
arg1 = Jcar(arglist);
arg2 = Jnth(arglist,2);
Srelease(th);
varX = Jmakevariant(th);
anoV = Jmakevariant(th);
Sinc_choice(th);
if(Junify_var(arg1,varX,th) == YES && Junify_pair(arg2,Jwlistcons(varX,Jmakevariant(th),th),th) == YES)
{
goto success;
}
graph_member1_2_1:
Srelease(th);
goto allfail;

graph_subset_2_0:
arg1 = Jcar(arglist);
arg2 = Jnth(arglist,2);
Srelease(th);
Sinc_choice(th);
if(Junify_nil(arg1,th) == YES && Junify_nil(arg2,th) == YES)
{
goto success;
}
graph_subset_2_1:
arg1 = Jcar(arglist);
arg2 = Jnth(arglist,2);
Srelease(th);
varL = Jmakevariant(th);
varX = Jmakevariant(th);
varS = Jmakevariant(th);
Sinc_choice(th);
if(Junify_pair(arg1,Jwlistcons(varX,varL,th),th) == YES && Junify_pair(arg2,Jwlistcons(varX,varS,th),th) == YES)
{
graph_subset_2_1_0_join:
arglist = Jwlistcons(varL,Jwlistcons(varS,NIL,th),th);
body[0][th] = Smake_nondet(&&graph_subset_2_1_0,0,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = varL;
proof_obj[op[th]][1][th] = varX;
proof_obj[op[th]][2][th] = varS;
goto graph_subset_2_1_1_join;
graph_subset_2_1_0:
varL= proof_obj[Sentity(pc[th],th)][0][th];
varX= proof_obj[Sentity(pc[th],th)][1][th];
varS= proof_obj[Sentity(pc[th],th)][2][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto graph_subset_2;

graph_subset_2_1_1_join:
front = Sfront(pc[th],th);
back = Sback(pc[th],th);
for(i=0;i>=0;i--){if(Sprotect(pc[th],th)) Sset_protect(body[i][th],th);
back = Scons(body[i][th],back,th);}
Sconc(front,back,th);
pc[th] = back; Srepair(pc[th],th);
goto loop;
}
graph_subset_2_2:
arg1 = Jcar(arglist);
arg2 = Jnth(arglist,2);
Srelease(th);
varL = Jmakevariant(th);
anoV = Jmakevariant(th);
varS = Jmakevariant(th);
Sinc_choice(th);
if(Junify_var(arg1,varL,th) == YES && Junify_pair(arg2,Jwlistcons(Jmakevariant(th),varS,th),th) == YES)
{
graph_subset_2_2_0_join:
arglist = Jwlistcons(varL,Jwlistcons(varS,NIL,th),th);
body[0][th] = Smake_nondet(&&graph_subset_2_2_0,0,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = varL;
proof_obj[op[th]][1][th] = anoV;
proof_obj[op[th]][2][th] = varS;
goto graph_subset_2_2_1_join;
graph_subset_2_2_0:
varL= proof_obj[Sentity(pc[th],th)][0][th];
anoV= proof_obj[Sentity(pc[th],th)][1][th];
varS= proof_obj[Sentity(pc[th],th)][2][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto graph_subset_2;

graph_subset_2_2_1_join:
front = Sfront(pc[th],th);
back = Sback(pc[th],th);
for(i=0;i>=0;i--){if(Sprotect(pc[th],th)) Sset_protect(body[i][th],th);
back = Scons(body[i][th],back,th);}
Sconc(front,back,th);
pc[th] = back; Srepair(pc[th],th);
goto loop;
}
graph_subset_2_3:
Srelease(th);
goto allfail;

scc_2_0:
arg1 = Jcar(arglist);
arg2 = Jnth(arglist,2);
Srelease(th);
varV = Jmakevariant(th);
varVs = Jmakevariant(th);
varEs = Jmakevariant(th);
varG = Jmakevariant(th);
varC = Jmakevariant(th);
Sinc_choice(th);
if(Junify_var(arg1,varG,th) == YES && Junify_var(arg2,varC,th) == YES)
{
scc_2_0_0_join:
arglist = Jwlistcons(Jwcons(52,Jwcons(Jmakepred("component"),Jwcons(1073741825,NIL,th),th),th),NIL,th);
body[0][th] = Smake_det(&&scc_2_0_0,0,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = varV;
proof_obj[op[th]][1][th] = varVs;
proof_obj[op[th]][2][th] = varEs;
proof_obj[op[th]][3][th] = varG;
proof_obj[op[th]][4][th] = varC;
goto scc_2_0_1_join;
scc_2_0_0:
varV= proof_obj[Sentity(pc[th],th)][0][th];
varVs= proof_obj[Sentity(pc[th],th)][1][th];
varEs= proof_obj[Sentity(pc[th],th)][2][th];
varG= proof_obj[Sentity(pc[th],th)][3][th];
varC= proof_obj[Sentity(pc[th],th)][4][th];
arglist = Sget_arg(th);
subr_number = 259;
if(Jcallsubr(subr_number,Jderef(arglist,th),NIL,th) == YES){
goto success;}
else goto failse;
scc_2_0_1_join:
arglist = Jwlistcons(Jwcons(Jmakepred("graph_component"),Jwcons(NIL,NIL,th),th),NIL,th);
body[1][th] = Smake_det(&&scc_2_0_1,1,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = varV;
proof_obj[op[th]][1][th] = varVs;
proof_obj[op[th]][2][th] = varEs;
proof_obj[op[th]][3][th] = varG;
proof_obj[op[th]][4][th] = varC;
goto scc_2_0_2_join;
scc_2_0_1:
varV= proof_obj[Sentity(pc[th],th)][0][th];
varVs= proof_obj[Sentity(pc[th],th)][1][th];
varEs= proof_obj[Sentity(pc[th],th)][2][th];
varG= proof_obj[Sentity(pc[th],th)][3][th];
varC= proof_obj[Sentity(pc[th],th)][4][th];
arglist = Sget_arg(th);
subr_number = 349;
if(Jcallsubr(subr_number,Jderef(arglist,th),NIL,th) == YES){
goto success;}
else goto failse;
scc_2_0_2_join:
arglist = Jwlistcons(1073741825,Jwlistcons(varG,Jwlistcons(varVs,NIL,th),th),th);
body[2][th] = Smake_det(&&scc_2_0_2,2,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = varV;
proof_obj[op[th]][1][th] = varVs;
proof_obj[op[th]][2][th] = varEs;
proof_obj[op[th]][3][th] = varG;
proof_obj[op[th]][4][th] = varC;
goto scc_2_0_3_join;
scc_2_0_2:
varV= proof_obj[Sentity(pc[th],th)][0][th];
varVs= proof_obj[Sentity(pc[th],th)][1][th];
varEs= proof_obj[Sentity(pc[th],th)][2][th];
varG= proof_obj[Sentity(pc[th],th)][3][th];
varC= proof_obj[Sentity(pc[th],th)][4][th];
arglist = Sget_arg(th);
subr_number = 337;
if(Jcallsubr(subr_number,Jderef(arglist,th),NIL,th) == YES){
goto success;}
else goto failse;
scc_2_0_3_join:
arglist = Jwlistcons(1073741826,Jwlistcons(varG,Jwlistcons(varEs,NIL,th),th),th);
body[3][th] = Smake_det(&&scc_2_0_3,3,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = varV;
proof_obj[op[th]][1][th] = varVs;
proof_obj[op[th]][2][th] = varEs;
proof_obj[op[th]][3][th] = varG;
proof_obj[op[th]][4][th] = varC;
goto scc_2_0_4_join;
scc_2_0_3:
varV= proof_obj[Sentity(pc[th],th)][0][th];
varVs= proof_obj[Sentity(pc[th],th)][1][th];
varEs= proof_obj[Sentity(pc[th],th)][2][th];
varG= proof_obj[Sentity(pc[th],th)][3][th];
varC= proof_obj[Sentity(pc[th],th)][4][th];
arglist = Sget_arg(th);
subr_number = 337;
if(Jcallsubr(subr_number,Jderef(arglist,th),NIL,th) == YES){
goto success;}
else goto failse;
scc_2_0_4_join:
arglist = Jwlistcons(varV,Jwlistcons(varVs,NIL,th),th);
body[4][th] = Smake_nondet(&&scc_2_0_4,4,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = varV;
proof_obj[op[th]][1][th] = varVs;
proof_obj[op[th]][2][th] = varEs;
proof_obj[op[th]][3][th] = varG;
proof_obj[op[th]][4][th] = varC;
goto scc_2_0_5_join;
scc_2_0_4:
varV= proof_obj[Sentity(pc[th],th)][0][th];
varVs= proof_obj[Sentity(pc[th],th)][1][th];
varEs= proof_obj[Sentity(pc[th],th)][2][th];
varG= proof_obj[Sentity(pc[th],th)][3][th];
varC= proof_obj[Sentity(pc[th],th)][4][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto graph_member1_2;

scc_2_0_5_join:
arglist = Jwlistcons(varV,Jwlistcons(varVs,Jwlistcons(varEs,Jwlistcons(NIL,NIL,th),th),th),th);
body[5][th] = Smake_nondet(&&scc_2_0_5,5,th);
Ssave_arg(arglist,th);
Sset_protect(body[5][th],th);
proof_obj[op[th]][0][th] = varV;
proof_obj[op[th]][1][th] = varVs;
proof_obj[op[th]][2][th] = varEs;
proof_obj[op[th]][3][th] = varG;
proof_obj[op[th]][4][th] = varC;
goto scc_2_0_6_join;
scc_2_0_5:
varV= proof_obj[Sentity(pc[th],th)][0][th];
varVs= proof_obj[Sentity(pc[th],th)][1][th];
varEs= proof_obj[Sentity(pc[th],th)][2][th];
varG= proof_obj[Sentity(pc[th],th)][3][th];
varC= proof_obj[Sentity(pc[th],th)][4][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto graph_scc1_4;

scc_2_0_6_join:
body[6][th] = Smake_det(&&scc_2_0_6,6,th);
Ssave_arg(arglist,th);
goto scc_2_0_7_join;
scc_2_0_6:
goto failse;
scc_2_0_7_join:
front = Sfront(pc[th],th);
back = Sback(pc[th],th);
for(i=6;i>=0;i--){if(Sprotect(pc[th],th)) Sset_protect(body[i][th],th);
back = Scons(body[i][th],back,th);}
Sconc(front,back,th);
pc[th] = back; Srepair(pc[th],th);
goto loop;
}
scc_2_1:
arg1 = Jcar(arglist);
arg2 = Jnth(arglist,2);
Srelease(th);
anoV = Jmakevariant(th);
varC = Jmakevariant(th);
Sinc_choice(th);
if(1 && Junify_var(arg2,varC,th) == YES)
{
scc_2_1_0_join:
arglist = Jwlistcons(varC,NIL,th);
body[0][th] = Smake_nondet(&&scc_2_1_0,0,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = anoV;
proof_obj[op[th]][1][th] = varC;
goto scc_2_1_1_join;
scc_2_1_0:
anoV= proof_obj[Sentity(pc[th],th)][0][th];
varC= proof_obj[Sentity(pc[th],th)][1][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto graph_compile_1;

scc_2_1_1_join:
front = Sfront(pc[th],th);
back = Sback(pc[th],th);
for(i=0;i>=0;i--){if(Sprotect(pc[th],th)) Sset_protect(body[i][th],th);
back = Scons(body[i][th],back,th);}
Sconc(front,back,th);
pc[th] = back; Srepair(pc[th],th);
goto loop;
}
scc_2_2:
Srelease(th);
goto allfail;

graph_scc1_4_0:
arg1 = Jcar(arglist);
arg2 = Jnth(arglist,2);
arg3 = Jnth(arglist,3);
arg4 = Jnth(arglist,4);
Srelease(th);
varS = Jmakevariant(th);
varVs = Jmakevariant(th);
varEs = Jmakevariant(th);
varP = Jmakevariant(th);
Sinc_choice(th);
if(Junify_var(arg1,varS,th) == YES && Junify_var(arg2,varVs,th) == YES && Junify_var(arg3,varEs,th) == YES && Junify_var(arg4,varP,th) == YES)
{
graph_scc1_4_0_0_join:
arglist = Jwlistcons(varVs,Jwlistcons(varP,NIL,th),th);
body[0][th] = Smake_det(&&graph_scc1_4_0_0,0,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = varS;
proof_obj[op[th]][1][th] = varVs;
proof_obj[op[th]][2][th] = varEs;
proof_obj[op[th]][3][th] = varP;
goto graph_scc1_4_0_1_join;
graph_scc1_4_0_0:
varS= proof_obj[Sentity(pc[th],th)][0][th];
varVs= proof_obj[Sentity(pc[th],th)][1][th];
varEs= proof_obj[Sentity(pc[th],th)][2][th];
varP= proof_obj[Sentity(pc[th],th)][3][th];
arglist = Sget_arg(th);
subr_number = Jmakecomp("graph_same_set");
if(Jcallsubr(subr_number,Jderef(arglist,th),NIL,th) == YES)
goto success;
else goto failse;
graph_scc1_4_0_1_join:
front = Sfront(pc[th],th);
back = Sback(pc[th],th);
for(i=0;i>=0;i--){if(Sprotect(pc[th],th)) Sset_protect(body[i][th],th);
back = Scons(body[i][th],back,th);}
Sconc(front,back,th);
pc[th] = back; Srepair(pc[th],th);
goto loop;
}
graph_scc1_4_1:
arg1 = Jcar(arglist);
arg2 = Jnth(arglist,2);
arg3 = Jnth(arglist,3);
arg4 = Jnth(arglist,4);
Srelease(th);
varX = Jmakevariant(th);
varV = Jmakevariant(th);
varVs = Jmakevariant(th);
varEs = Jmakevariant(th);
varP = Jmakevariant(th);
Sinc_choice(th);
if(Junify_var(arg1,varV,th) == YES && Junify_var(arg2,varVs,th) == YES && Junify_var(arg3,varEs,th) == YES && Junify_var(arg4,varP,th) == YES)
{
graph_scc1_4_1_0_join:
arglist = Jwlistcons(Jwcons(Jmakepred("ed"),Jwcons(varV,Jwcons(varX,NIL,th),th),th),Jwlistcons(varEs,NIL,th),th);
body[0][th] = Smake_nondet(&&graph_scc1_4_1_0,0,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = varX;
proof_obj[op[th]][1][th] = varV;
proof_obj[op[th]][2][th] = varVs;
proof_obj[op[th]][3][th] = varEs;
proof_obj[op[th]][4][th] = varP;
goto graph_scc1_4_1_1_join;
graph_scc1_4_1_0:
varX= proof_obj[Sentity(pc[th],th)][0][th];
varV= proof_obj[Sentity(pc[th],th)][1][th];
varVs= proof_obj[Sentity(pc[th],th)][2][th];
varEs= proof_obj[Sentity(pc[th],th)][3][th];
varP= proof_obj[Sentity(pc[th],th)][4][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto graph_member_2;

graph_scc1_4_1_1_join:
arglist = Jwlistcons(varX,Jwlistcons(varP,NIL,th),th);
body[1][th] = Smake_nondet(&&graph_scc1_4_1_1,1,th);
Ssave_arg(arglist,th);
Sset_protect(body[1][th],th);
proof_obj[op[th]][0][th] = varX;
proof_obj[op[th]][1][th] = varV;
proof_obj[op[th]][2][th] = varVs;
proof_obj[op[th]][3][th] = varEs;
proof_obj[op[th]][4][th] = varP;
goto graph_scc1_4_1_2_join;
graph_scc1_4_1_1:
varX= proof_obj[Sentity(pc[th],th)][0][th];
varV= proof_obj[Sentity(pc[th],th)][1][th];
varVs= proof_obj[Sentity(pc[th],th)][2][th];
varEs= proof_obj[Sentity(pc[th],th)][3][th];
varP= proof_obj[Sentity(pc[th],th)][4][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto graph_member_2;

graph_scc1_4_1_2_join:
arglist = Jwlistcons(varV,Jwlistcons(varX,Jwlistcons(varP,NIL,th),th),th);
body[2][th] = Smake_nondet(&&graph_scc1_4_1_2,2,th);
Ssave_arg(arglist,th);
Sset_protect(body[2][th],th);
proof_obj[op[th]][0][th] = varX;
proof_obj[op[th]][1][th] = varV;
proof_obj[op[th]][2][th] = varVs;
proof_obj[op[th]][3][th] = varEs;
proof_obj[op[th]][4][th] = varP;
goto graph_scc1_4_1_3_join;
graph_scc1_4_1_2:
varX= proof_obj[Sentity(pc[th],th)][0][th];
varV= proof_obj[Sentity(pc[th],th)][1][th];
varVs= proof_obj[Sentity(pc[th],th)][2][th];
varEs= proof_obj[Sentity(pc[th],th)][3][th];
varP= proof_obj[Sentity(pc[th],th)][4][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto graph_regist_3;

graph_scc1_4_1_3_join:
front = Sfront(pc[th],th);
back = Sback(pc[th],th);
for(i=2;i>=0;i--){if(Sprotect(pc[th],th)) Sset_protect(body[i][th],th);
back = Scons(body[i][th],back,th);}
Sconc(front,back,th);
pc[th] = back; Srepair(pc[th],th);
goto loop;
}
graph_scc1_4_2:
arg1 = Jcar(arglist);
arg2 = Jnth(arglist,2);
arg3 = Jnth(arglist,3);
arg4 = Jnth(arglist,4);
Srelease(th);
varX = Jmakevariant(th);
varV = Jmakevariant(th);
varVs = Jmakevariant(th);
varEs = Jmakevariant(th);
varP = Jmakevariant(th);
Sinc_choice(th);
if(Junify_var(arg1,varV,th) == YES && Junify_var(arg2,varVs,th) == YES && Junify_var(arg3,varEs,th) == YES && Junify_var(arg4,varP,th) == YES)
{
graph_scc1_4_2_0_join:
arglist = Jwlistcons(Jwcons(Jmakepred("ed"),Jwcons(varV,Jwcons(varX,NIL,th),th),th),Jwlistcons(varEs,NIL,th),th);
body[0][th] = Smake_nondet(&&graph_scc1_4_2_0,0,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = varX;
proof_obj[op[th]][1][th] = varV;
proof_obj[op[th]][2][th] = varVs;
proof_obj[op[th]][3][th] = varEs;
proof_obj[op[th]][4][th] = varP;
goto graph_scc1_4_2_1_join;
graph_scc1_4_2_0:
varX= proof_obj[Sentity(pc[th],th)][0][th];
varV= proof_obj[Sentity(pc[th],th)][1][th];
varVs= proof_obj[Sentity(pc[th],th)][2][th];
varEs= proof_obj[Sentity(pc[th],th)][3][th];
varP= proof_obj[Sentity(pc[th],th)][4][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto graph_member_2;

graph_scc1_4_2_1_join:
arglist = Jwlistcons(Jwcons(Jmakecomp("graph_member"),Jwcons(varX,Jwcons(varP,NIL,th),th),th),NIL,th);
body[1][th] = Smake_nondet(&&graph_scc1_4_2_1,1,th);
Ssave_arg(arglist,th);
Sset_protect(body[1][th],th);
proof_obj[op[th]][0][th] = varX;
proof_obj[op[th]][1][th] = varV;
proof_obj[op[th]][2][th] = varVs;
proof_obj[op[th]][3][th] = varEs;
proof_obj[op[th]][4][th] = varP;
goto graph_scc1_4_2_2_join;
graph_scc1_4_2_1:
varX= proof_obj[Sentity(pc[th],th)][0][th];
varV= proof_obj[Sentity(pc[th],th)][1][th];
varVs= proof_obj[Sentity(pc[th],th)][2][th];
varEs= proof_obj[Sentity(pc[th],th)][3][th];
varP= proof_obj[Sentity(pc[th],th)][4][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto graph_not_1;

graph_scc1_4_2_2_join:
arglist = Jwlistcons(varX,Jwlistcons(varVs,Jwlistcons(varEs,Jwlistcons(Jwlistcons(varV,varP,th),NIL,th),th),th),th);
body[2][th] = Smake_nondet(&&graph_scc1_4_2_2,2,th);
Ssave_arg(arglist,th);
Sset_protect(body[2][th],th);
proof_obj[op[th]][0][th] = varX;
proof_obj[op[th]][1][th] = varV;
proof_obj[op[th]][2][th] = varVs;
proof_obj[op[th]][3][th] = varEs;
proof_obj[op[th]][4][th] = varP;
goto graph_scc1_4_2_3_join;
graph_scc1_4_2_2:
varX= proof_obj[Sentity(pc[th],th)][0][th];
varV= proof_obj[Sentity(pc[th],th)][1][th];
varVs= proof_obj[Sentity(pc[th],th)][2][th];
varEs= proof_obj[Sentity(pc[th],th)][3][th];
varP= proof_obj[Sentity(pc[th],th)][4][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto graph_scc1_4;

graph_scc1_4_2_3_join:
front = Sfront(pc[th],th);
back = Sback(pc[th],th);
for(i=2;i>=0;i--){if(Sprotect(pc[th],th)) Sset_protect(body[i][th],th);
back = Scons(body[i][th],back,th);}
Sconc(front,back,th);
pc[th] = back; Srepair(pc[th],th);
goto loop;
}
graph_scc1_4_3:
Srelease(th);
goto allfail;

graph_regist_3_0:
arg1 = Jcar(arglist);
arg2 = Jnth(arglist,2);
arg3 = Jnth(arglist,3);
Srelease(th);
varC = Jmakevariant(th);
varC1 = Jmakevariant(th);
varV = Jmakevariant(th);
varX = Jmakevariant(th);
varP = Jmakevariant(th);
Sinc_choice(th);
if(Junify_var(arg1,varV,th) == YES && Junify_var(arg2,varX,th) == YES && Junify_var(arg3,varP,th) == YES)
{
graph_regist_3_0_0_join:
arglist = Jwlistcons(varX,Jwlistcons(varP,Jwlistcons(varC,NIL,th),th),th);
body[0][th] = Smake_nondet(&&graph_regist_3_0_0,0,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = varC;
proof_obj[op[th]][1][th] = varC1;
proof_obj[op[th]][2][th] = varV;
proof_obj[op[th]][3][th] = varX;
proof_obj[op[th]][4][th] = varP;
goto graph_regist_3_0_1_join;
graph_regist_3_0_0:
varC= proof_obj[Sentity(pc[th],th)][0][th];
varC1= proof_obj[Sentity(pc[th],th)][1][th];
varV= proof_obj[Sentity(pc[th],th)][2][th];
varX= proof_obj[Sentity(pc[th],th)][3][th];
varP= proof_obj[Sentity(pc[th],th)][4][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto graph_regist1_3;

graph_regist_3_0_1_join:
arglist = Jwlistcons(Jwlistcons(varV,varC,th),Jwlistcons(varC1,NIL,th),th);
body[1][th] = Smake_det(&&graph_regist_3_0_1,1,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = varC;
proof_obj[op[th]][1][th] = varC1;
proof_obj[op[th]][2][th] = varV;
proof_obj[op[th]][3][th] = varX;
proof_obj[op[th]][4][th] = varP;
goto graph_regist_3_0_2_join;
graph_regist_3_0_1:
varC= proof_obj[Sentity(pc[th],th)][0][th];
varC1= proof_obj[Sentity(pc[th],th)][1][th];
varV= proof_obj[Sentity(pc[th],th)][2][th];
varX= proof_obj[Sentity(pc[th],th)][3][th];
varP= proof_obj[Sentity(pc[th],th)][4][th];
arglist = Sget_arg(th);
subr_number = 1030;
if(Jcallsubr(subr_number,Jderef(arglist,th),NIL,th) == YES){
goto success;}
else goto failse;
graph_regist_3_0_2_join:
arglist = Jwlistcons(Jwcons(Jmakepred("graph_component"),Jwcons(varC1,NIL,th),th),NIL,th);
body[2][th] = Smake_det(&&graph_regist_3_0_2,2,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = varC;
proof_obj[op[th]][1][th] = varC1;
proof_obj[op[th]][2][th] = varV;
proof_obj[op[th]][3][th] = varX;
proof_obj[op[th]][4][th] = varP;
goto graph_regist_3_0_3_join;
graph_regist_3_0_2:
varC= proof_obj[Sentity(pc[th],th)][0][th];
varC1= proof_obj[Sentity(pc[th],th)][1][th];
varV= proof_obj[Sentity(pc[th],th)][2][th];
varX= proof_obj[Sentity(pc[th],th)][3][th];
varP= proof_obj[Sentity(pc[th],th)][4][th];
arglist = Sget_arg(th);
subr_number = 349;
if(Jcallsubr(subr_number,Jderef(arglist,th),NIL,th) == YES){
goto success;}
else goto failse;
graph_regist_3_0_3_join:
front = Sfront(pc[th],th);
back = Sback(pc[th],th);
for(i=2;i>=0;i--){if(Sprotect(pc[th],th)) Sset_protect(body[i][th],th);
back = Scons(body[i][th],back,th);}
Sconc(front,back,th);
pc[th] = back; Srepair(pc[th],th);
goto loop;
}
graph_regist_3_1:
Srelease(th);
goto allfail;

graph_regist1_3_0:
arg1 = Jcar(arglist);
arg2 = Jnth(arglist,2);
arg3 = Jnth(arglist,3);
Srelease(th);
anoV = Jmakevariant(th);
varX = Jmakevariant(th);
Sinc_choice(th);
if(Junify_var(arg1,varX,th) == YES && Junify_pair(arg2,Jwlistcons(varX,Jmakevariant(th),th),th) == YES && Junify(arg3,Jwlistcons(varX,NIL,th),th) == YES)
{
goto success;
}
graph_regist1_3_1:
arg1 = Jcar(arglist);
arg2 = Jnth(arglist,2);
arg3 = Jnth(arglist,3);
Srelease(th);
varX = Jmakevariant(th);
varPs = Jmakevariant(th);
varP = Jmakevariant(th);
varYs = Jmakevariant(th);
Sinc_choice(th);
if(Junify_var(arg1,varX,th) == YES && Junify_pair(arg2,Jwlistcons(varP,varPs,th),th) == YES && Junify_pair(arg3,Jwlistcons(varP,varYs,th),th) == YES)
{
graph_regist1_3_1_0_join:
arglist = Jwlistcons(varX,Jwlistcons(varPs,Jwlistcons(varYs,NIL,th),th),th);
body[0][th] = Smake_nondet(&&graph_regist1_3_1_0,0,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = varX;
proof_obj[op[th]][1][th] = varPs;
proof_obj[op[th]][2][th] = varP;
proof_obj[op[th]][3][th] = varYs;
goto graph_regist1_3_1_1_join;
graph_regist1_3_1_0:
varX= proof_obj[Sentity(pc[th],th)][0][th];
varPs= proof_obj[Sentity(pc[th],th)][1][th];
varP= proof_obj[Sentity(pc[th],th)][2][th];
varYs= proof_obj[Sentity(pc[th],th)][3][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto graph_regist1_3;

graph_regist1_3_1_1_join:
front = Sfront(pc[th],th);
back = Sback(pc[th],th);
for(i=0;i>=0;i--){if(Sprotect(pc[th],th)) Sset_protect(body[i][th],th);
back = Scons(body[i][th],back,th);}
Sconc(front,back,th);
pc[th] = back; Srepair(pc[th],th);
goto loop;
}
graph_regist1_3_2:
Srelease(th);
goto allfail;

graph_compile_1_0:
arg1 = Jcar(arglist);
Srelease(th);
varX = Jmakevariant(th);
varY = Jmakevariant(th);
varC = Jmakevariant(th);
Sinc_choice(th);
if(Junify_var(arg1,varC,th) == YES)
{
graph_compile_1_0_0_join:
arglist = Jwlistcons(varX,Jwlistcons(Jwcons(12,Jwcons(Jwcons(Jmakepred("graph_component"),Jwcons(varX,NIL,th),th),Jwcons(Jwcons(231,Jwcons(varX,Jwcons(NIL,NIL,th),th),th),NIL,th),th),th),Jwlistcons(varY,NIL,th),th),th);
body[0][th] = Smake_det(&&graph_compile_1_0_0,0,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = varX;
proof_obj[op[th]][1][th] = varY;
proof_obj[op[th]][2][th] = varC;
goto graph_compile_1_0_1_join;
graph_compile_1_0_0:
varX= proof_obj[Sentity(pc[th],th)][0][th];
varY= proof_obj[Sentity(pc[th],th)][1][th];
varC= proof_obj[Sentity(pc[th],th)][2][th];
arglist = Sget_arg(th);
subr_number = 1012;
if(Jcallsubr(subr_number,Jderef(arglist,th),NIL,th) == YES){
goto success;}
else goto failse;
graph_compile_1_0_1_join:
arglist = Jwlistcons(varY,Jwlistcons(varC,NIL,th),th);
body[1][th] = Smake_nondet(&&graph_compile_1_0_1,1,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = varX;
proof_obj[op[th]][1][th] = varY;
proof_obj[op[th]][2][th] = varC;
goto graph_compile_1_0_2_join;
graph_compile_1_0_1:
varX= proof_obj[Sentity(pc[th],th)][0][th];
varY= proof_obj[Sentity(pc[th],th)][1][th];
varC= proof_obj[Sentity(pc[th],th)][2][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto graph_compile1_2;

graph_compile_1_0_2_join:
front = Sfront(pc[th],th);
back = Sback(pc[th],th);
for(i=1;i>=0;i--){if(Sprotect(pc[th],th)) Sset_protect(body[i][th],th);
back = Scons(body[i][th],back,th);}
Sconc(front,back,th);
pc[th] = back; Srepair(pc[th],th);
goto loop;
}
graph_compile_1_1:
Srelease(th);
goto allfail;

graph_compile1_2_0:
arg1 = Jcar(arglist);
arg2 = Jnth(arglist,2);
Srelease(th);
varC = Jmakevariant(th);
Sinc_choice(th);
if(Junify(arg1,Jwlistcons(varC,NIL,th),th) == YES && Junify(arg2,Jwlistcons(varC,NIL,th),th) == YES)
{
goto success;
}
graph_compile1_2_1:
arg1 = Jcar(arglist);
arg2 = Jnth(arglist,2);
Srelease(th);
varC = Jmakevariant(th);
varCs = Jmakevariant(th);
varX = Jmakevariant(th);
Sinc_choice(th);
if(Junify_pair(arg1,Jwlistcons(varC,varCs,th),th) == YES && Junify_var(arg2,varX,th) == YES)
{
graph_compile1_2_1_0_join:
arglist = Jwlistcons(varC,Jwlistcons(varCs,NIL,th),th);
body[0][th] = Smake_nondet(&&graph_compile1_2_1_0,0,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = varC;
proof_obj[op[th]][1][th] = varCs;
proof_obj[op[th]][2][th] = varX;
goto graph_compile1_2_1_1_join;
graph_compile1_2_1_0:
varC= proof_obj[Sentity(pc[th],th)][0][th];
varCs= proof_obj[Sentity(pc[th],th)][1][th];
varX= proof_obj[Sentity(pc[th],th)][2][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto graph_compile2_2;

graph_compile1_2_1_1_join:
arglist = Jwlistcons(varCs,Jwlistcons(varX,NIL,th),th);
body[1][th] = Smake_nondet(&&graph_compile1_2_1_1,1,th);
Ssave_arg(arglist,th);
Sset_protect(body[1][th],th);
proof_obj[op[th]][0][th] = varC;
proof_obj[op[th]][1][th] = varCs;
proof_obj[op[th]][2][th] = varX;
goto graph_compile1_2_1_2_join;
graph_compile1_2_1_1:
varC= proof_obj[Sentity(pc[th],th)][0][th];
varCs= proof_obj[Sentity(pc[th],th)][1][th];
varX= proof_obj[Sentity(pc[th],th)][2][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto graph_compile1_2;

graph_compile1_2_1_2_join:
front = Sfront(pc[th],th);
back = Sback(pc[th],th);
for(i=1;i>=0;i--){if(Sprotect(pc[th],th)) Sset_protect(body[i][th],th);
back = Scons(body[i][th],back,th);}
Sconc(front,back,th);
pc[th] = back; Srepair(pc[th],th);
goto loop;
}
graph_compile1_2_2:
arg1 = Jcar(arglist);
arg2 = Jnth(arglist,2);
Srelease(th);
varCs = Jmakevariant(th);
varC = Jmakevariant(th);
varX = Jmakevariant(th);
Sinc_choice(th);
if(Junify_pair(arg1,Jwlistcons(varC,varCs,th),th) == YES && Junify_pair(arg2,Jwlistcons(varC,varX,th),th) == YES)
{
graph_compile1_2_2_0_join:
arglist = Jwlistcons(varCs,Jwlistcons(varX,NIL,th),th);
body[0][th] = Smake_nondet(&&graph_compile1_2_2_0,0,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = varCs;
proof_obj[op[th]][1][th] = varC;
proof_obj[op[th]][2][th] = varX;
goto graph_compile1_2_2_1_join;
graph_compile1_2_2_0:
varCs= proof_obj[Sentity(pc[th],th)][0][th];
varC= proof_obj[Sentity(pc[th],th)][1][th];
varX= proof_obj[Sentity(pc[th],th)][2][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto graph_compile1_2;

graph_compile1_2_2_1_join:
front = Sfront(pc[th],th);
back = Sback(pc[th],th);
for(i=0;i>=0;i--){if(Sprotect(pc[th],th)) Sset_protect(body[i][th],th);
back = Scons(body[i][th],back,th);}
Sconc(front,back,th);
pc[th] = back; Srepair(pc[th],th);
goto loop;
}
graph_compile1_2_3:
Srelease(th);
goto allfail;

graph_compile2_2_0:
arg1 = Jcar(arglist);
arg2 = Jnth(arglist,2);
Srelease(th);
varX = Jmakevariant(th);
Sinc_choice(th);
if(Junify_var(arg1,varX,th) == YES && Junify_nil(arg2,th) == YES)
{
graph_compile2_2_0_0_join:
body[0][th] = Smake_det(&&graph_compile2_2_0_0,0,th);
Ssave_arg(arglist,th);
goto graph_compile2_2_0_1_join;
graph_compile2_2_0_0:
goto failse;
graph_compile2_2_0_1_join:
front = Sfront(pc[th],th);
back = Sback(pc[th],th);
for(i=0;i>=0;i--){if(Sprotect(pc[th],th)) Sset_protect(body[i][th],th);
back = Scons(body[i][th],back,th);}
Sconc(front,back,th);
pc[th] = back; Srepair(pc[th],th);
goto loop;
}
graph_compile2_2_1:
arg1 = Jcar(arglist);
arg2 = Jnth(arglist,2);
Srelease(th);
varX = Jmakevariant(th);
varY = Jmakevariant(th);
varYs = Jmakevariant(th);
Sinc_choice(th);
if(Junify_var(arg1,varX,th) == YES && Junify_pair(arg2,Jwlistcons(varY,varYs,th),th) == YES)
{
graph_compile2_2_1_0_join:
arglist = Jwlistcons(varX,Jwlistcons(varY,NIL,th),th);
body[0][th] = Smake_nondet(&&graph_compile2_2_1_0,0,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = varX;
proof_obj[op[th]][1][th] = varY;
proof_obj[op[th]][2][th] = varYs;
goto graph_compile2_2_1_1_join;
graph_compile2_2_1_0:
varX= proof_obj[Sentity(pc[th],th)][0][th];
varY= proof_obj[Sentity(pc[th],th)][1][th];
varYs= proof_obj[Sentity(pc[th],th)][2][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto graph_subset_2;

graph_compile2_2_1_1_join:
front = Sfront(pc[th],th);
back = Sback(pc[th],th);
for(i=0;i>=0;i--){if(Sprotect(pc[th],th)) Sset_protect(body[i][th],th);
back = Scons(body[i][th],back,th);}
Sconc(front,back,th);
pc[th] = back; Srepair(pc[th],th);
goto loop;
}
graph_compile2_2_2:
arg1 = Jcar(arglist);
arg2 = Jnth(arglist,2);
Srelease(th);
varX = Jmakevariant(th);
varY = Jmakevariant(th);
varYs = Jmakevariant(th);
Sinc_choice(th);
if(Junify_var(arg1,varX,th) == YES && Junify_pair(arg2,Jwlistcons(varY,varYs,th),th) == YES)
{
graph_compile2_2_2_0_join:
arglist = Jwlistcons(Jwcons(Jmakecomp("graph_subset"),Jwcons(varX,Jwcons(varY,NIL,th),th),th),NIL,th);
body[0][th] = Smake_nondet(&&graph_compile2_2_2_0,0,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = varX;
proof_obj[op[th]][1][th] = varY;
proof_obj[op[th]][2][th] = varYs;
goto graph_compile2_2_2_1_join;
graph_compile2_2_2_0:
varX= proof_obj[Sentity(pc[th],th)][0][th];
varY= proof_obj[Sentity(pc[th],th)][1][th];
varYs= proof_obj[Sentity(pc[th],th)][2][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto graph_not_1;

graph_compile2_2_2_1_join:
arglist = Jwlistcons(varX,Jwlistcons(varYs,NIL,th),th);
body[1][th] = Smake_nondet(&&graph_compile2_2_2_1,1,th);
Ssave_arg(arglist,th);
Sset_protect(body[1][th],th);
proof_obj[op[th]][0][th] = varX;
proof_obj[op[th]][1][th] = varY;
proof_obj[op[th]][2][th] = varYs;
goto graph_compile2_2_2_2_join;
graph_compile2_2_2_1:
varX= proof_obj[Sentity(pc[th],th)][0][th];
varY= proof_obj[Sentity(pc[th],th)][1][th];
varYs= proof_obj[Sentity(pc[th],th)][2][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto graph_compile2_2;

graph_compile2_2_2_2_join:
front = Sfront(pc[th],th);
back = Sback(pc[th],th);
for(i=1;i>=0;i--){if(Sprotect(pc[th],th)) Sset_protect(body[i][th],th);
back = Scons(body[i][th],back,th);}
Sconc(front,back,th);
pc[th] = back; Srepair(pc[th],th);
goto loop;
}
graph_compile2_2_3:
Srelease(th);
goto allfail;

topsort_2_0:
arg1 = Jcar(arglist);
arg2 = Jnth(arglist,2);
Srelease(th);
varV = Jmakevariant(th);
varVs = Jmakevariant(th);
varEs = Jmakevariant(th);
varG = Jmakevariant(th);
varX = Jmakevariant(th);
Sinc_choice(th);
if(Junify_var(arg1,varG,th) == YES && Junify_var(arg2,varX,th) == YES)
{
topsort_2_0_0_join:
arglist = Jwlistcons(Jwcons(52,Jwcons(Jmakepred("groupe"),Jwcons(1073741825,NIL,th),th),th),NIL,th);
body[0][th] = Smake_det(&&topsort_2_0_0,0,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = varV;
proof_obj[op[th]][1][th] = varVs;
proof_obj[op[th]][2][th] = varEs;
proof_obj[op[th]][3][th] = varG;
proof_obj[op[th]][4][th] = varX;
goto topsort_2_0_1_join;
topsort_2_0_0:
varV= proof_obj[Sentity(pc[th],th)][0][th];
varVs= proof_obj[Sentity(pc[th],th)][1][th];
varEs= proof_obj[Sentity(pc[th],th)][2][th];
varG= proof_obj[Sentity(pc[th],th)][3][th];
varX= proof_obj[Sentity(pc[th],th)][4][th];
arglist = Sget_arg(th);
subr_number = 259;
if(Jcallsubr(subr_number,Jderef(arglist,th),NIL,th) == YES){
goto success;}
else goto failse;
topsort_2_0_1_join:
arglist = Jwlistcons(Jwcons(Jmakepred("graph_groupe"),Jwcons(NIL,NIL,th),th),NIL,th);
body[1][th] = Smake_det(&&topsort_2_0_1,1,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = varV;
proof_obj[op[th]][1][th] = varVs;
proof_obj[op[th]][2][th] = varEs;
proof_obj[op[th]][3][th] = varG;
proof_obj[op[th]][4][th] = varX;
goto topsort_2_0_2_join;
topsort_2_0_1:
varV= proof_obj[Sentity(pc[th],th)][0][th];
varVs= proof_obj[Sentity(pc[th],th)][1][th];
varEs= proof_obj[Sentity(pc[th],th)][2][th];
varG= proof_obj[Sentity(pc[th],th)][3][th];
varX= proof_obj[Sentity(pc[th],th)][4][th];
arglist = Sget_arg(th);
subr_number = 349;
if(Jcallsubr(subr_number,Jderef(arglist,th),NIL,th) == YES){
goto success;}
else goto failse;
topsort_2_0_2_join:
arglist = Jwlistcons(1073741825,Jwlistcons(varG,Jwlistcons(varVs,NIL,th),th),th);
body[2][th] = Smake_det(&&topsort_2_0_2,2,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = varV;
proof_obj[op[th]][1][th] = varVs;
proof_obj[op[th]][2][th] = varEs;
proof_obj[op[th]][3][th] = varG;
proof_obj[op[th]][4][th] = varX;
goto topsort_2_0_3_join;
topsort_2_0_2:
varV= proof_obj[Sentity(pc[th],th)][0][th];
varVs= proof_obj[Sentity(pc[th],th)][1][th];
varEs= proof_obj[Sentity(pc[th],th)][2][th];
varG= proof_obj[Sentity(pc[th],th)][3][th];
varX= proof_obj[Sentity(pc[th],th)][4][th];
arglist = Sget_arg(th);
subr_number = 337;
if(Jcallsubr(subr_number,Jderef(arglist,th),NIL,th) == YES){
goto success;}
else goto failse;
topsort_2_0_3_join:
arglist = Jwlistcons(1073741826,Jwlistcons(varG,Jwlistcons(varEs,NIL,th),th),th);
body[3][th] = Smake_det(&&topsort_2_0_3,3,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = varV;
proof_obj[op[th]][1][th] = varVs;
proof_obj[op[th]][2][th] = varEs;
proof_obj[op[th]][3][th] = varG;
proof_obj[op[th]][4][th] = varX;
goto topsort_2_0_4_join;
topsort_2_0_3:
varV= proof_obj[Sentity(pc[th],th)][0][th];
varVs= proof_obj[Sentity(pc[th],th)][1][th];
varEs= proof_obj[Sentity(pc[th],th)][2][th];
varG= proof_obj[Sentity(pc[th],th)][3][th];
varX= proof_obj[Sentity(pc[th],th)][4][th];
arglist = Sget_arg(th);
subr_number = 337;
if(Jcallsubr(subr_number,Jderef(arglist,th),NIL,th) == YES){
goto success;}
else goto failse;
topsort_2_0_4_join:
arglist = Jwlistcons(varV,Jwlistcons(varVs,NIL,th),th);
body[4][th] = Smake_nondet(&&topsort_2_0_4,4,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = varV;
proof_obj[op[th]][1][th] = varVs;
proof_obj[op[th]][2][th] = varEs;
proof_obj[op[th]][3][th] = varG;
proof_obj[op[th]][4][th] = varX;
goto topsort_2_0_5_join;
topsort_2_0_4:
varV= proof_obj[Sentity(pc[th],th)][0][th];
varVs= proof_obj[Sentity(pc[th],th)][1][th];
varEs= proof_obj[Sentity(pc[th],th)][2][th];
varG= proof_obj[Sentity(pc[th],th)][3][th];
varX= proof_obj[Sentity(pc[th],th)][4][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto graph_member_2;

topsort_2_0_5_join:
arglist = Jwlistcons(varV,Jwlistcons(varVs,Jwlistcons(varEs,Jwlistcons(NIL,NIL,th),th),th),th);
body[5][th] = Smake_nondet(&&topsort_2_0_5,5,th);
Ssave_arg(arglist,th);
Sset_protect(body[5][th],th);
proof_obj[op[th]][0][th] = varV;
proof_obj[op[th]][1][th] = varVs;
proof_obj[op[th]][2][th] = varEs;
proof_obj[op[th]][3][th] = varG;
proof_obj[op[th]][4][th] = varX;
goto topsort_2_0_6_join;
topsort_2_0_5:
varV= proof_obj[Sentity(pc[th],th)][0][th];
varVs= proof_obj[Sentity(pc[th],th)][1][th];
varEs= proof_obj[Sentity(pc[th],th)][2][th];
varG= proof_obj[Sentity(pc[th],th)][3][th];
varX= proof_obj[Sentity(pc[th],th)][4][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto graph_topsort1_4;

topsort_2_0_6_join:
body[6][th] = Smake_det(&&topsort_2_0_6,6,th);
Ssave_arg(arglist,th);
goto topsort_2_0_7_join;
topsort_2_0_6:
goto failse;
topsort_2_0_7_join:
front = Sfront(pc[th],th);
back = Sback(pc[th],th);
for(i=6;i>=0;i--){if(Sprotect(pc[th],th)) Sset_protect(body[i][th],th);
back = Scons(body[i][th],back,th);}
Sconc(front,back,th);
pc[th] = back; Srepair(pc[th],th);
goto loop;
}
topsort_2_1:
arg1 = Jcar(arglist);
arg2 = Jnth(arglist,2);
Srelease(th);
anoV = Jmakevariant(th);
varX = Jmakevariant(th);
Sinc_choice(th);
if(1 && Junify_var(arg2,varX,th) == YES)
{
topsort_2_1_0_join:
arglist = Jwlistcons(varX,NIL,th);
body[0][th] = Smake_nondet(&&topsort_2_1_0,0,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = anoV;
proof_obj[op[th]][1][th] = varX;
goto topsort_2_1_1_join;
topsort_2_1_0:
anoV= proof_obj[Sentity(pc[th],th)][0][th];
varX= proof_obj[Sentity(pc[th],th)][1][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto graph_assemble_1;

topsort_2_1_1_join:
front = Sfront(pc[th],th);
back = Sback(pc[th],th);
for(i=0;i>=0;i--){if(Sprotect(pc[th],th)) Sset_protect(body[i][th],th);
back = Scons(body[i][th],back,th);}
Sconc(front,back,th);
pc[th] = back; Srepair(pc[th],th);
goto loop;
}
topsort_2_2:
Srelease(th);
goto allfail;

graph_topsort1_4_0:
arg1 = Jcar(arglist);
arg2 = Jnth(arglist,2);
arg3 = Jnth(arglist,3);
arg4 = Jnth(arglist,4);
Srelease(th);
varX = Jmakevariant(th);
varV = Jmakevariant(th);
varVs = Jmakevariant(th);
varEs = Jmakevariant(th);
varP = Jmakevariant(th);
Sinc_choice(th);
if(Junify_var(arg1,varV,th) == YES && Junify_var(arg2,varVs,th) == YES && Junify_var(arg3,varEs,th) == YES && Junify_var(arg4,varP,th) == YES)
{
graph_topsort1_4_0_0_join:
arglist = Jwlistcons(Jwcons(Jmakepred("ed"),Jwcons(varV,Jwcons(varX,NIL,th),th),th),Jwlistcons(varEs,NIL,th),th);
body[0][th] = Smake_nondet(&&graph_topsort1_4_0_0,0,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = varX;
proof_obj[op[th]][1][th] = varV;
proof_obj[op[th]][2][th] = varVs;
proof_obj[op[th]][3][th] = varEs;
proof_obj[op[th]][4][th] = varP;
goto graph_topsort1_4_0_1_join;
graph_topsort1_4_0_0:
varX= proof_obj[Sentity(pc[th],th)][0][th];
varV= proof_obj[Sentity(pc[th],th)][1][th];
varVs= proof_obj[Sentity(pc[th],th)][2][th];
varEs= proof_obj[Sentity(pc[th],th)][3][th];
varP= proof_obj[Sentity(pc[th],th)][4][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto graph_member_2;

graph_topsort1_4_0_1_join:
arglist = Jwlistcons(varX,Jwlistcons(varVs,Jwlistcons(varEs,Jwlistcons(Jwlistcons(varV,varP,th),NIL,th),th),th),th);
body[1][th] = Smake_nondet(&&graph_topsort1_4_0_1,1,th);
Ssave_arg(arglist,th);
Sset_protect(body[1][th],th);
proof_obj[op[th]][0][th] = varX;
proof_obj[op[th]][1][th] = varV;
proof_obj[op[th]][2][th] = varVs;
proof_obj[op[th]][3][th] = varEs;
proof_obj[op[th]][4][th] = varP;
goto graph_topsort1_4_0_2_join;
graph_topsort1_4_0_1:
varX= proof_obj[Sentity(pc[th],th)][0][th];
varV= proof_obj[Sentity(pc[th],th)][1][th];
varVs= proof_obj[Sentity(pc[th],th)][2][th];
varEs= proof_obj[Sentity(pc[th],th)][3][th];
varP= proof_obj[Sentity(pc[th],th)][4][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto graph_topsort1_4;

graph_topsort1_4_0_2_join:
front = Sfront(pc[th],th);
back = Sback(pc[th],th);
for(i=1;i>=0;i--){if(Sprotect(pc[th],th)) Sset_protect(body[i][th],th);
back = Scons(body[i][th],back,th);}
Sconc(front,back,th);
pc[th] = back; Srepair(pc[th],th);
goto loop;
}
graph_topsort1_4_1:
arg1 = Jcar(arglist);
arg2 = Jnth(arglist,2);
arg3 = Jnth(arglist,3);
arg4 = Jnth(arglist,4);
Srelease(th);
varX = Jmakevariant(th);
varV = Jmakevariant(th);
varVs = Jmakevariant(th);
varEs = Jmakevariant(th);
varP = Jmakevariant(th);
Sinc_choice(th);
if(Junify_var(arg1,varV,th) == YES && Junify_var(arg2,varVs,th) == YES && Junify_var(arg3,varEs,th) == YES && Junify_var(arg4,varP,th) == YES)
{
graph_topsort1_4_1_0_join:
arglist = Jwlistcons(Jwcons(Jmakecomp("graph_member"),Jwcons(Jwcons(Jmakepred("ed"),Jwcons(varV,Jwcons(varX,NIL,th),th),th),Jwcons(varEs,NIL,th),th),th),NIL,th);
body[0][th] = Smake_nondet(&&graph_topsort1_4_1_0,0,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = varX;
proof_obj[op[th]][1][th] = varV;
proof_obj[op[th]][2][th] = varVs;
proof_obj[op[th]][3][th] = varEs;
proof_obj[op[th]][4][th] = varP;
goto graph_topsort1_4_1_1_join;
graph_topsort1_4_1_0:
varX= proof_obj[Sentity(pc[th],th)][0][th];
varV= proof_obj[Sentity(pc[th],th)][1][th];
varVs= proof_obj[Sentity(pc[th],th)][2][th];
varEs= proof_obj[Sentity(pc[th],th)][3][th];
varP= proof_obj[Sentity(pc[th],th)][4][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto graph_not_1;

graph_topsort1_4_1_1_join:
arglist = Jwlistcons(Jwcons(Jmakepred("graph_groupe"),Jwcons(Jwlistcons(varV,varP,th),NIL,th),th),NIL,th);
body[1][th] = Smake_det(&&graph_topsort1_4_1_1,1,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = varX;
proof_obj[op[th]][1][th] = varV;
proof_obj[op[th]][2][th] = varVs;
proof_obj[op[th]][3][th] = varEs;
proof_obj[op[th]][4][th] = varP;
goto graph_topsort1_4_1_2_join;
graph_topsort1_4_1_1:
varX= proof_obj[Sentity(pc[th],th)][0][th];
varV= proof_obj[Sentity(pc[th],th)][1][th];
varVs= proof_obj[Sentity(pc[th],th)][2][th];
varEs= proof_obj[Sentity(pc[th],th)][3][th];
varP= proof_obj[Sentity(pc[th],th)][4][th];
arglist = Sget_arg(th);
subr_number = 349;
if(Jcallsubr(subr_number,Jderef(arglist,th),NIL,th) == YES){
goto success;}
else goto failse;
graph_topsort1_4_1_2_join:
front = Sfront(pc[th],th);
back = Sback(pc[th],th);
for(i=1;i>=0;i--){if(Sprotect(pc[th],th)) Sset_protect(body[i][th],th);
back = Scons(body[i][th],back,th);}
Sconc(front,back,th);
pc[th] = back; Srepair(pc[th],th);
goto loop;
}
graph_topsort1_4_2:
Srelease(th);
goto allfail;

graph_assemble_1_0:
arg1 = Jcar(arglist);
Srelease(th);
varX = Jmakevariant(th);
varL = Jmakevariant(th);
varL1 = Jmakevariant(th);
varL2 = Jmakevariant(th);
Sinc_choice(th);
if(Junify_var(arg1,varL2,th) == YES)
{
graph_assemble_1_0_0_join:
arglist = Jwlistcons(varX,Jwlistcons(Jwcons(12,Jwcons(Jwcons(Jmakepred("graph_groupe"),Jwcons(varX,NIL,th),th),Jwcons(Jwcons(231,Jwcons(varX,Jwcons(NIL,NIL,th),th),th),NIL,th),th),th),Jwlistcons(varL,NIL,th),th),th);
body[0][th] = Smake_det(&&graph_assemble_1_0_0,0,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = varX;
proof_obj[op[th]][1][th] = varL;
proof_obj[op[th]][2][th] = varL1;
proof_obj[op[th]][3][th] = varL2;
goto graph_assemble_1_0_1_join;
graph_assemble_1_0_0:
varX= proof_obj[Sentity(pc[th],th)][0][th];
varL= proof_obj[Sentity(pc[th],th)][1][th];
varL1= proof_obj[Sentity(pc[th],th)][2][th];
varL2= proof_obj[Sentity(pc[th],th)][3][th];
arglist = Sget_arg(th);
subr_number = 385;
if(Jcallsubr(subr_number,Jderef(arglist,th),NIL,th) == YES){
goto success;}
else goto failse;
graph_assemble_1_0_1_join:
arglist = Jwlistcons(varL,Jwlistcons(varL1,NIL,th),th);
body[1][th] = Smake_nondet(&&graph_assemble_1_0_1,1,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = varX;
proof_obj[op[th]][1][th] = varL;
proof_obj[op[th]][2][th] = varL1;
proof_obj[op[th]][3][th] = varL2;
goto graph_assemble_1_0_2_join;
graph_assemble_1_0_1:
varX= proof_obj[Sentity(pc[th],th)][0][th];
varL= proof_obj[Sentity(pc[th],th)][1][th];
varL1= proof_obj[Sentity(pc[th],th)][2][th];
varL2= proof_obj[Sentity(pc[th],th)][3][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto graph_assemble1_2;

graph_assemble_1_0_2_join:
arglist = Jwlistcons(varL1,Jwlistcons(varL2,NIL,th),th);
body[2][th] = Smake_nondet(&&graph_assemble_1_0_2,2,th);
Ssave_arg(arglist,th);
Sset_protect(body[2][th],th);
proof_obj[op[th]][0][th] = varX;
proof_obj[op[th]][1][th] = varL;
proof_obj[op[th]][2][th] = varL1;
proof_obj[op[th]][3][th] = varL2;
goto graph_assemble_1_0_3_join;
graph_assemble_1_0_2:
varX= proof_obj[Sentity(pc[th],th)][0][th];
varL= proof_obj[Sentity(pc[th],th)][1][th];
varL1= proof_obj[Sentity(pc[th],th)][2][th];
varL2= proof_obj[Sentity(pc[th],th)][3][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto graph_reverse_2;

graph_assemble_1_0_3_join:
front = Sfront(pc[th],th);
back = Sback(pc[th],th);
for(i=2;i>=0;i--){if(Sprotect(pc[th],th)) Sset_protect(body[i][th],th);
back = Scons(body[i][th],back,th);}
Sconc(front,back,th);
pc[th] = back; Srepair(pc[th],th);
goto loop;
}
graph_assemble_1_1:
Srelease(th);
goto allfail;

graph_assemble1_2_0:
arg1 = Jcar(arglist);
arg2 = Jnth(arglist,2);
Srelease(th);
varL = Jmakevariant(th);
Sinc_choice(th);
if(Junify(arg1,Jwlistcons(varL,NIL,th),th) == YES && Junify_var(arg2,varL,th) == YES)
{
goto success;
}
graph_assemble1_2_1:
arg1 = Jcar(arglist);
arg2 = Jnth(arglist,2);
Srelease(th);
varL1 = Jmakevariant(th);
varX = Jmakevariant(th);
varY = Jmakevariant(th);
varLs = Jmakevariant(th);
varL = Jmakevariant(th);
Sinc_choice(th);
if(Junify_pair(arg1,Jwlistcons(varL,varLs,th),th) == YES && Junify_var(arg2,varL,th) == YES)
{
graph_assemble1_2_1_0_join:
arglist = Jwlistcons(varLs,Jwlistcons(varL1,NIL,th),th);
body[0][th] = Smake_nondet(&&graph_assemble1_2_1_0,0,th);
Ssave_arg(arglist,th);
proof_obj[op[th]][0][th] = varL1;
proof_obj[op[th]][1][th] = varX;
proof_obj[op[th]][2][th] = varY;
proof_obj[op[th]][3][th] = varLs;
proof_obj[op[th]][4][th] = varL;
goto graph_assemble1_2_1_1_join;
graph_assemble1_2_1_0:
varL1= proof_obj[Sentity(pc[th],th)][0][th];
varX= proof_obj[Sentity(pc[th],th)][1][th];
varY= proof_obj[Sentity(pc[th],th)][2][th];
varLs= proof_obj[Sentity(pc[th],th)][3][th];
varL= proof_obj[Sentity(pc[th],th)][4][th];
clause = Sget_choice(th);
arglist = Sget_arg(th);
goto graph_assemble1_2;

