#include <setjmp.h>
#include <stdio.h>
#include "scbm.h"

#define INT_FLAG    1073741824 //#b1000000000000000000000000000000
#define INT_MASK    1073741823 //#b0111111111111111111111111111111

typedef int (*fn0)();
typedef int (*fn1)(int);
typedef int (*fn2)(int , int);
typedef int (*fn3)(int , int , int);
typedef int (*fn4)(char*);
typedef int (*fn5)(int , int , int, int);
typedef char* (*fn6)(int);
typedef double (*fn7)(int);
typedef int (*fn8)(int , int , int , int , int);
typedef void (*tpred)(char*, int(*pred)(int , int, int), int, int);
typedef void (*tuser)(char*, int(*user)(int , int), int weight, int spec);

static fn0 f0[NUM_FN0S];
static fn1 f1[NUM_FN1S];
static fn2 f2[NUM_FN2S];
static fn3 f3[NUM_FN3S];
static fn4 f4[NUM_FN4S];
static fn5 f5[NUM_FN5S];
static fn6 f6[NUM_FN6S];
static fn7 f7[NUM_FN7S];
static fn8 f8[NUM_FN7S];
tpred deftpred;
tuser deftinfix;
tpred deftsys;

static int dynamic_clause;

void init0(int n, tpred x){
    f0[n] = (fn0)x;
}

void init1(int n, tpred x){
    f1[n] = (fn1)x;
}

void init2(int n, tpred x){
    f2[n] = (fn2)x;
}

void init3(int n, tpred x){
    f3[n] = (fn3)x;
}

void init4(int n, tpred x){
    f4[n] = (fn4)x;
}

void init5(int n, tpred x){
    f5[n] = (fn5)x;
}

void init6(int n, tpred x){
    f6[n] = (fn6)x;
}

void init7(int n, tpred x){
    f7[n] = (fn7)x;
}


//for define compiled builtin predicate
void init_deftpred(tpred x){
    deftpred = (tpred)x;
}

//for define infix compiled builtin predicate
void init_deftinfix(tuser x){
    deftinfix = (tuser)x;
}


static inline int Jcheckgbc(void)
{
    return f0[CHECKGBC_IDX]();
}

static inline int Jgbc(void)
{
    return f0[GBC_IDX]();
}

static inline int Jfreshcell(void)
{
    return f0[FRESHCELL_IDX]();
}



static inline int Jemergency_stop(void) {
    return f0[EMERGENCY_STOP_IDX]();
}


/* Older loaders leave this unset and use the function tables. */
static cell *Jheap;

void init_heap(cell *base) {
    Jheap = base;
}

static inline int Jcar(int x) {
    if (Jheap) return Jheap[x].val.car.intnum;
    return f1[CAR_IDX](x);
}

static inline int Jcdr(int x) {
    if (Jheap) return Jheap[x].val.cdr.intnum;
    return f1[CDR_IDX](x);
}

static inline int Jcadr(int x) {
    return Jcar(Jcdr(x));
}

static inline int Jcaddr(int x) {
    return Jcar(Jcdr(Jcdr(x)));
}

static inline int Jcaar(int x) {
    return Jcar(Jcar(x));
}

static inline int Jcadar(int x) {
    return Jcar(Jcdr(Jcar(x)));
}

static inline int Jprint(int x) {
    return f1[PRINT_IDX](x);
}


static int Jmakeint(int num)
{
    if (num >= 0)
	return (INT_FLAG | num);
    else
	return (num);
}

static inline int Jlength(int x) {
    return f1[LENGTH_IDX](x);
}


static inline int Jget_int(int x) {
    return x >= 0 ? (x & INT_MASK) : x;
}

static inline int Jlist1(int x) {
    return f1[LIST1_IDX](x);
}

static inline int Jrandom(int th) {
    return f1[RANDOM_IDX](th);
}



/* Optional bounds for loaders that support inline term classification. */
static int Jcell_size, Jvariant_max;

void init_term_bounds(int cells, int variants) {
    Jcell_size = cells;
    Jvariant_max = variants;
}

static inline int Jincell(int x) {
    return x >= 0 && x < Jcell_size;
}

static inline int Jstructurep(int x) {
    if (!Jcell_size) return f1[STRUCTUREP_IDX](x);
    return Jincell(x) && (x == NIL || Jheap[x].tag == STRUCT);
}

static inline int Jlistp(int x) {
    if (!Jcell_size) return f1[LISTP_IDX](x);
    return x == NIL || (Jstructurep(x) && Jheap[x].aux == LIST);
}

static inline int Jvariablep(int x) {
    if (!Jcell_size) return f1[VARIABLEP_IDX](x);
    return (x > Jcell_size && x < Jvariant_max) ||
        (Jincell(x) && Jheap[x].tag == SINGLE && Jheap[x].aux == VAR);
}

static inline int Jatomp(int x) {
    return x == NIL || (Jincell(x) && Jheap[x].tag == SINGLE &&
        Jheap[x].aux != VAR && Jheap[x].aux != ANONY);
}

/* Keep the runtime proof counter separate from the module's proof[]. */
static const int *Jsp;
static int *Jwp, *Jac, *Jruntime_proof;

void init_thread_state(const int *stack, int *work, int *alpha, int *counter) {
    Jsp = stack;
    Jwp = work;
    Jac = alpha;
    Jruntime_proof = counter;
}

static inline int Jget_sp(int th) {
    return Jsp ? Jsp[th] : f1[GET_SP_IDX](th);
}

static inline int Jget_wp(int th) {
    return Jwp ? Jwp[th] : f1[GET_WP_IDX](th);
}

static inline int Jget_ac(int th) {
    return Jac ? Jac[th] : f1[GET_AC_IDX](th);
}

static inline int Jinc_proof(int th) {
    if (!Jruntime_proof) return f1[INC_PROOF_IDX](th);
    Jruntime_proof[th]++;
    return YES;
}

static int (*Jvariant)[THREADSIZE];

void init_variant_table(int (*table)[THREADSIZE]) {
    if (Jac && Jcell_size) Jvariant = table;
}

static inline int Jmakevariant(int th) {
    if (!Jvariant) return f1[MAKEVARIANT_IDX](th);
    int addr = Jac[th];
    /* The runtime raises RESOURCE_ERR when the increment reaches the limit. */
    if (addr >= Jvariant_max - 1) return f1[MAKEVARIANT_IDX](th);
    Jvariant[addr - Jcell_size][th] = UNBIND;
    Jac[th] = addr + 1;
    return addr;
}


static inline int Jadd_dynamic(int x) {
    return f1[ADD_DYNAMIC_IDX](x);
}

static inline int Jbigx_to_parmanent(int x) {
    return f1[BIGX_TO_PARMANENT_IDX](x);
}

static inline int Jarity_count(int x) {
    if (Jheap && Jheap[x].arity != UNBIND) return Jheap[x].arity;
    return f1[ARITY_COUNT_IDX](x);
}


static inline int Jdebug(x) {
    return f1[DEBUG_IDX](x);
}

static inline int Jget_prop(x) {
    return f1[GET_PROP_IDX](x);
}

static inline int Jget_pred(int x) {
    if (Jcell_size) return Jatomp(x) ? x : Jcar(x);
    return f1[GET_PRED_IDX](x);
}

static inline int Jget_arg(int x) {
    if (Jcell_size) return Jatomp(x) ? NIL : Jcdr(x);
    return f1[GET_ARG_IDX](x);
}




static inline int Jcons(int x, int y) {
    return f2[CONS_IDX](x, y);
}


static inline int Jeqp(int x, int y) {
    if (x == y) return 1;
    return f2[EQP_IDX](x, y);
}

static inline int Jequalp(int x, int y) {
    return f2[EQUALP_IDX](x, y);
}


static inline int Jnumeqp(int x, int y) {
    return f2[NUMEQP_IDX](x, y);
}

static inline int Jsmallerp(int x, int y) {
    return f2[SMALLERP_IDX](x, y);
}

static inline int Jeqsmallerp(int x, int y) {
    return f2[EQSMALLERP_IDX](x, y);
}

static inline int Jgreaterp(int x, int y) {
    return f2[GREATERP_IDX](x, y);
}

static inline int Jeqgreaterp(int x, int y) {
    return f2[EQGREATERP_IDX](x, y);
}


static inline int Jlistcons(int x, int y) {
    return f2[LISTCONS_IDX](x, y);
}

static inline int Jlist2(int x, int y) {
    return f2[LIST2_IDX](x, y);
}

static inline int Jset_car(int x, int y) {
    if (!Jheap) return f2[SET_CAR_IDX](x, y);
    Jheap[x].val.car.intnum = y;
    return x;
}

static inline int Jset_cdr(int x, int y) {
    if (!Jheap) return f2[SET_CDR_IDX](x, y);
    Jheap[x].val.cdr.intnum = y;
    return x;
}


static inline int Jset_aux(int x, int y) {
    if (!Jheap) return f2[SET_AUX_IDX](x, y);
    Jheap[x].aux = y;
    return x;
}

static inline int Jnot_numeqp(int x, int y) {
    return f2[NOT_NUMEQP_IDX](x, y);
}


static inline int Jset_var(int x, int y) {
    if (!Jheap) return f2[SET_VAR_IDX](x, y);
    Jheap[x].var = y;
    return x;
}


static inline int Jnth(int x, int y) {
    if (!Jheap) return f2[NTH_IDX](x, y);
    while (x != NIL) {
        if (y == 1) return Jcar(x);
        x = Jcdr(x);
        y--;
    }
    return NIL;
}

static inline int Junbind(int x, int th) {
    return f2[UNBIND_IDX](x, th);
}

static inline int Jset_wp(int x, int th) {
    if (!Jwp) return f2[SET_WP_IDX](x, th);
    Jwp[th] = x;
    return 0;
}

static inline int Jset_ac(int x, int th) {
    if (!Jac) return f2[SET_AC_IDX](x, th);
    Jac[th] = x;
    return 0;
}

static fn2 tail_deref;

void init_deref_tail(fn2 fn) {
    tail_deref = fn;
}

static inline int Jderef_tail(int x, int th) {
    return (tail_deref ? tail_deref : f2[DEREF_IDX])(x, th);
}

static inline int Jalpha(int x) {
    return x > Jcell_size && x < Jvariant_max;
}

static inline int Jderef(int x, int th) {
    /* Follow variant links locally. Leave structure copying to deref. */
    if (Jvariant) {
        while (Jalpha(x)) {
            int value = Jvariant[x - Jcell_size][th];
            if (value == UNBIND) return x;
            x = value;
        }
    }
    /* Only bindings and nonempty structures need runtime dereferencing. */
    if (x == NIL) return NIL;
    if (Jcell_size && !Jstructurep(x) && !Jvariablep(x)) return x;
    return f2[DEREF_IDX](x, th);
}

static const int *Jwp_max;

void init_work_limits(const int *limits) {
    if (Jheap && Jwp) Jwp_max = limits;
}

/* wcons raises an exception when the incremented wp reaches wp_max.
   Let the runtime handle the entire call if any cell would hit the limit. */
static inline int Jwork_available(int th, int count) {
    return Jwp_max && Jwp[th] + count < Jwp_max[th];
}

static inline int Jwork_cell(int x, int y, int aux, int th) {
    int addr = Jwp[th]++;
    cell *c = &Jheap[addr];
    c->tag = STRUCT;
    c->val.car.intnum = x;
    c->val.cdr.intnum = y;
    c->aux = aux;
    c->arity = UNBIND;
    return addr;
}

static inline int Jwlist1(int x, int th) {
    if (!Jwork_available(th, 1))
        return f2[WLIST1_IDX](x,th);
    return Jwork_cell(x, NIL, 0, th);
}


static inline int Jsin(int x, int th) {
    return f2[SIN_IDX](x, th);
}

static inline int Jasin(int x, int th) {
    return f2[ASIN_IDX](x, th);
}

static inline int Jcos(int x, int th) {
    return f2[COS_IDX](x, th);
}

static inline int Jacos(int x, int th) {
    return f2[ACOS_IDX](x, th);
}

static inline int Jtan(int x, int th) {
    return f2[TAN_IDX](x, th);
}

static inline int Jatan(int x, int th) {
    return f2[ATAN_IDX](x, th);
}

static inline int Jexp(int x, int th) {
    return f2[EXP_IDX](x, th);
}

static inline int Jlog(int x, int th) {
    return f2[LOG_IDX](x, th);
}

static inline int Jln(int x, int th) {
    return f2[LN_IDX](x, th);
}

static inline int Jrandi(int x, int th) {
    return f2[RANDI_IDX](x, th);
}


static inline int Jsqrt(int x, int th) {
    return f2[SQRT_IDX](x, th);
}


static inline int Jinteger(int x, int th) {
    return f2[INTEGER_IDX](x, th);
}

static inline int Jabs(int x, int th) {
    return f2[ABS_IDX](x, th);
}

static inline int Jcomplement(int x, int th) {
    return f2[COMPLEMENT_IDX](x, th);
}

/* Optional writable trail. Older loaders keep using the typed unifiers. */
static int *Jtrail_top;
static int (*Jtrail)[THREADSIZE];

void init_unify_trail(int *top, int (*trail)[THREADSIZE]) {
    Jtrail_top = top;
    Jtrail = trail;
}

/* Mirror push_stack, leaving both writes to the runtime on overflow. */
static inline int Jtry_bind(int x, int value, int th) {
    if (!Jtrail || !Jvariant || !Jalpha(x)) return 0;
    int *slot = &Jvariant[x - Jcell_size][th];
    if (*slot != UNBIND || Jtrail_top[th] >= STACKSIZE - 1) return 0;
    *slot = value;
    Jtrail[Jtrail_top[th]++][th] = x;
    return 1;
}

static inline int Junify_nil(int x, int th) {
    if (x == NIL || Jtry_bind(x, NIL, th)) return YES;
    return f2[UNIFY_NIL_IDX](x, th);
}


static inline int Jcopy_work(int x, int th) {
    return f2[COPY_WORK_IDX](x, th);
}


static inline int Jset_proof(int x, int th) {
    if (!Jruntime_proof) return f2[SET_PROOF_IDX](x, th);
    Jruntime_proof[th] = x;
    return 1;
}


static inline int Jclause_with_arity(int x, int n) {
    return f2[CLAUSE_WITH_ARITY_IDX](x, n);
}




static inline int Jlist3(int x, int y, int z) {
    return f3[LIST3_IDX](x, y, z);
}

static inline int Jerrorcomp(int x, int y, int z) {
    return f3[ERRORCOMP_IDX](x, y, z);
}


static inline int Jwlistcons(int x, int y, int th) {
    if (!Jwork_available(th, 1))
        return f3[WLISTCONS_IDX](x, y, th);
    return Jwork_cell(x, y, LIST, th);
}

static inline int Junify(int x, int y, int th) {
    return f3[UNIFY_IDX](x, y, th);
}

static inline int Junify_pair(int x, int y, int th) {
    return f3[UNIFY_PAIR_IDX](x, y, th);
}


static inline int Junify_var(int x, int y, int th) {
    /* Preserve unify_var's binding direction for two fresh variables. */
    if (Jvariant && Jalpha(y) && Jvariant[y - Jcell_size][th] == UNBIND) {
        if (Jalpha(x)) {
            if (x != y && Jtry_bind(x, y, th)) return YES;
        } else if ((!Jincell(x) || Jheap[x].tag != SINGLE ||
                    (Jheap[x].aux != VAR && Jheap[x].aux != ANONY)) &&
                   Jtry_bind(y, x, th)) {
            return YES;
        }
    }
    return f3[UNIFY_VAR_IDX](x, y, th);
}

static inline int Junify_int(int x, int y, int th) {
    if (Jtry_bind(x, y, th)) return YES;
    return f3[UNIFY_INT_IDX](x, y, th);
}

static inline int Junify_long(int x, int y, int th) {
    return f3[UNIFY_LONG_IDX](x, y, th);
}

static inline int Junify_big(int x, int y, int th) {
    return f3[UNIFY_BIG_IDX](x, y, th);
}

static inline int Junify_str(int x, int y, int th) {
    return f3[UNIFY_STR_IDX](x, y, th);
}

static inline int Junify_atom(int x, int y, int th) {
    if (Jtry_bind(x, y, th)) return YES;
    return f3[UNIFY_ATOM_IDX](x, y, th);
}

static inline int Jprove_all(int x, int y, int th) {
    return f3[PROVE_ALL_IDX](x, y, th);
}


static inline int Jwcons(int x, int y, int th) {
    if (!Jwork_available(th, 1))
        return f3[WCONS_IDX](x, y, th);
    return Jwork_cell(x, y, 0, th);
}

static inline int Jwlist2(int x, int y, int th) {
    if (!Jwork_available(th, 2))
        return f3[WLIST2_IDX](x, y,th);
    int tail = Jwork_cell(y, NIL, 0, th);
    return Jwork_cell(x, tail, 0, th);
}


static inline int Jaddtail_body(int x, int y, int th) {
    return f3[ADDTAIL_BODY_IDX](x, y, th);
}

static inline int Jplus(int x, int y, int th) {
    return f3[PLUS_IDX](x, y, th);
}

static inline int Jminus(int x, int y, int th) {
    return f3[MINUS_IDX](x, y, th);
}

static inline int Jmult(int x, int y, int th) {
    return f3[MULT_IDX](x, y, th);
}

static inline int Jdivide(int x, int y, int th) {
    return f3[DIVIDE_IDX](x, y, th);
}

static inline int Jremainder(int x, int y, int th) {
    return f3[REMAINDER_IDX](x, y, th);
}

static inline int Jquotient(int x, int y, int th) {
    return f3[QUOTIENT_IDX](x, y, th);
}


static inline int Jmod(int x, int y, int th) {
    return f3[MOD_IDX](x, y, th);
}

static inline int Jexpt(int x, int y, int th) {
    return f3[EXPT_IDX](x, y, th);
}

static inline int Jleftshift(int x, int y, int th) {
    return f3[LEFTSHIFT_IDX](x, y, th);
}

static inline int Jrightshift(int x, int y, int th) {
    return f3[RIGHTSHIFT_IDX](x, y, th);
}

static inline int Jlogicaland(int x, int y, int th) {
    return f3[LOGICALAND_IDX](x, y, th);
}

static inline int Jlogicalor(int x, int y, int th) {
    return f3[LOGICALOR_IDX](x, y, th);
}


static inline int Jxor(int x, int y, int th) {
    return f3[XOR_IDX](x, y, th);
}


static inline int Jround(int x, int y, int th) {
    return f3[ROUND_IDX](x, y, th);
}

static inline int Jdiv(int x, int y, int th) {
    return f3[DIV_IDX](x, y, th);
}

static inline int Jcall_nondet(int x, int y, int th) {
    return f3[CALL_NONDET_IDX](x, y, th);
}


static inline int Jcall_det(int x, int y, int th) {
    return f3[CALL_DET_IDX](x, y, th);
}



static inline int Jmakeconst(char* x) {
    return f4[MAKECONST_IDX](x);
}

static inline int Jmakepred(char* x) {
    return f4[MAKEPRED_IDX](x);
}

static inline int Jmakevar(char* x) {
    return f4[MAKEVAR_IDX](x);
}

static inline int Jmakeanony(char* x) {
    return f4[MAKEANONY_IDX](x);
}


static inline int Jmakestrflt(char* x) {
    return f4[MAKESTRFLT_IDX](x);
}

static inline int Jmakecomp(char* x) {
    return f4[MAKECOMP_IDX](x);
}

static inline int Jmakesys(char* x) {
    return f4[MAKESYS_IDX](x);
}

static inline int Jmakeope(char* x) {
    return f4[MAKEOPE_IDX](x);
}

static inline int Jmakeuser(char* x) {
    return f4[MAKEUSER_IDX](x);
}

static inline int Jmakestrlong(char* x) {
    return f4[MAKESTRLONG_IDX](x);
}

static inline int Jmakebig(char* x) {
    return f4[MAKEBIGX_IDX](x);
}

static inline int Jmakestr(char* x) {
    return f4[MAKESTR_IDX](x);
}

static inline int Jmakefun(char* x) {
    return f4[MAKEFUNC_IDX](x);
}



static inline int Jcallsubr(int x, int y, int z, int th) {
    return f5[CALLSUBR_IDX](x, y, z, th);
}

static inline int Jwlist3(int x, int y, int z, int th) {
    if (!Jwork_available(th, 3))
        return f5[WLIST3_IDX](x, y, z, th);
    int tail = Jwork_cell(z, NIL, 0, th);
    tail = Jwork_cell(y, tail, 0, th);
    return Jwork_cell(x, tail, 0, th);
}



static inline char *Jgetname(int x)
{
    if (Jheap) return Jheap[x].name;
    return f6[GETNAME_IDX] (x);
}

static inline double Jget_flt(int x)
{
    if (Jheap) return Jheap[x].val.fltnum;
    return f7[GET_FLT_IDX](x);
}


//-------------SCBM--------------------------

enum {
    DATA_SIZE = 64, 
    SP_SCBM, CHOICE_SCBM, WP_SCBM, AC_SCBM,
    ARGLIST_SCBM, LABEL_SCBM, PROP_SCBM, FIRST_SCBM,
    LP_SCBM, OP_SCBM, PROTECT_SCBM, RETRY_LP_SCBM, RETRY_OP_SCBM,
    SCBM_ELT_SIZE,
};



// for bidirectional list 
typedef struct bidirectional {
    int back;
    int original_back;
    int front;
    int entity;
} bidirectional;

#define LISTSIZE 50000
#define OBJSIZE 50000
#define BUILTIN 0
#define NONDET  1
#define DET 2
#define TAIL 3
#define DYN 4
#define PROTECT 11

static bidirectional blist[LISTSIZE][THREADSIZE];
static int proof_obj[OBJSIZE][SCBM_ELT_SIZE][THREADSIZE];
static void* proof_goto[OBJSIZE][THREADSIZE];
int lp[THREADSIZE];  //list pointer
int op[THREADSIZE];  //object pointer
int pc[THREADSIZE];  //proof pointer 
int proof[THREADSIZE]; // proof counter
int call_flag[THREADSIZE];

static inline int Sconc(int x, int y, int th)
{
    if(x == NIL && y == NIL)
        return(NIL);
    else if(x==NIL)
        blist[y][th].front = x;
    else if(y==NIL)
        blist[x][th].back = y;
    else{
        blist[x][th].back = y;
        blist[y][th].front = x;
    }
    return(y);
}

static inline int Scons(int x,int y,int th)
{
    int addr;
    if (lp[th] >= LISTSIZE - 1)
	Jerrorcomp(RESOURCE_ERR, Jmakestr("overflow SCBM list size"), NIL);

    lp[th]++;
    addr = lp[th];
    blist[addr][th].entity = x;
    blist[addr][th].original_back = blist[addr][th].back = y;
    blist[addr][th].front = NIL;
    if(y != NIL)
        blist[y][th].front = addr;

    return(addr);
}

static inline int Sback(int x, int th)
{
    return(blist[x][th].back);
}


static inline int Sfront(int x, int th)
{
    return(blist[x][th].front);
}


static inline int Sentity(int x, int th)
{
    return(blist[x][th].entity);
}



static inline int Sfirst(int x, int th)
{   
    if(proof_obj[Sentity(x,th)][FIRST_SCBM][th] != NIL)
        return(1);
    else 
        return(0);
}

static inline int Sprotect(int x, int th)
{   
    if(proof_obj[Sentity(x,th)][PROTECT_SCBM][th] == PROTECT)
        return(1);
    else 
        return(0);
}


static inline int Sget_first(int x, int th)
{
    return(proof_obj[Sentity(x,th)][FIRST_SCBM][th]);
}

static inline void Sset_protect(int x, int th)
{
    proof_obj[x][PROTECT_SCBM][th] = PROTECT;
}



static inline int Snondet(int x, int th)
{
    if(proof_obj[Sentity(x,th)][PROP_SCBM][th] == NONDET)
        return(1);
    else 
        return(0);
}

// for call/1
static inline int Sreplace(int x,int y,int th)
{
    int addr,front,back;

    if (lp[th] >= LISTSIZE - 1)
	Jerrorcomp(RESOURCE_ERR, Jmakestr("overflow SCBM list size"), NIL);

    lp[th]++;
    addr = lp[th];
    front = Sfront(x,th);
    back = Sback(x,th);

    blist[addr][th].entity = y;
    blist[addr][th].front = front;
    if (front != NIL)
        blist[front][th].back = addr;
    blist[addr][th].original_back = blist[addr][th].back = back;
    if (back != NIL)
        blist[back][th].front = addr;
    return(addr);
}



// for cut operator
static inline int Scut(int x, int th)
{
    int e = Sentity(x,th);
    int owner = proof_obj[e][LABEL_SCBM][th];
    // Retain the enclosing retry link, dropping only choices inside this call.
    proof_obj[e][FIRST_SCBM][th] = Sget_first(owner,th);
    proof_obj[e][PROP_SCBM][th] = DET;
    Sconc(Sfront(owner,th),x,th);
    return Sback(x,th);
}



    
//for force backtrack when success
static inline int Sbacktrack1(int x, int th)
{
    int front,first;

    while(x != NIL){
        
        if(Snondet(x,th))
            return(x);

        if(Sfirst(x,th)){
            if(!Sprotect(x,th)){
                lp[th] = proof_obj[Sentity(x,th)][LP_SCBM][th];
                op[th] = proof_obj[Sentity(x,th)][OP_SCBM][th];
            }
            front = Sfront(x,th);
            first = Sget_first(x,th);
            Sconc(front,first,th);
            return(first);
        }
 
        x = Sfront(x,th);
    }

    return(x);
}


//for allfail
static inline int Sbacktrack2(int x, int th)
{
    int front,first;
    
   if(Sfirst(x,th)){
        if(!Sprotect(x,th)){
            lp[th] = proof_obj[Sentity(x,th)][LP_SCBM][th];
            op[th] = proof_obj[Sentity(x,th)][OP_SCBM][th];
        }
        front = Sfront(x,th);
        first = Sget_first(x,th);
        Sconc(front,first,th);
        return(first);
    } else {
        x = Sfront(x,th);
        while(x != NIL){
            
            if(Snondet(x,th))
                return(x);
            if(Sfirst(x,th)){
                if(!Sprotect(x,th)){
                    lp[th] = proof_obj[Sentity(x,th)][LP_SCBM][th];
                    op[th] = proof_obj[Sentity(x,th)][OP_SCBM][th];
                }
                front = Sfront(x,th);
                first = Sget_first(x,th);
                Sconc(front,first,th);
                return(first);
            }
             
            x = Sfront(x,th);
        }
    return(x);
    }
}


static inline int Smake_nondet(void* x, int n, int th)
{
    if (op[th] >= OBJSIZE - 1)
	Jerrorcomp(RESOURCE_ERR, Jmakestr("overflow SCBM object size"), NIL);

    op[th]++;
    proof_goto[op[th]][th] = x;
    proof_obj[op[th]][CHOICE_SCBM][th] = 0;
    proof_obj[op[th]][PROP_SCBM][th] = NONDET;
    proof_obj[op[th]][PROTECT_SCBM][th] = NIL;

    if(call_flag[th]){
        proof_obj[op[th]][FIRST_SCBM][th] = 
            proof_obj[blist[pc[th]][th].entity][FIRST_SCBM][th];
        proof_obj[op[th]][LP_SCBM][th] = lp[th] + n;
    } else if(n == -1){
        proof_obj[op[th]][FIRST_SCBM][th] = NIL;
    } else if(n == 0){
        proof_obj[op[th]][FIRST_SCBM][th] = pc[th];
        proof_obj[op[th]][LP_SCBM][th] = lp[th] + n;
    } else {
        proof_obj[op[th]][FIRST_SCBM][th] = NIL;
    }

    proof_obj[op[th]][OP_SCBM][th] = op[th];

    return(op[th]);
}


static inline int Smake_det(void* x, int n, int th)
{
    if (op[th] >= OBJSIZE - 1)
	Jerrorcomp(RESOURCE_ERR, Jmakestr("overflow SCBM object size"), NIL);

    op[th]++;
    proof_goto[op[th]][th] = x;
    proof_obj[op[th]][PROP_SCBM][th] = DET;
    proof_obj[op[th]][PROTECT_SCBM][th] = NIL;

    if(n == 0)
        proof_obj[op[th]][FIRST_SCBM][th] = pc[th];
    else 
        proof_obj[op[th]][FIRST_SCBM][th] = NIL;
    
    proof_obj[op[th]][LP_SCBM][th] = lp[th] + n;
    proof_obj[op[th]][OP_SCBM][th] = op[th];

    
    return(op[th]);
}




static inline void Srelease(int th)
{
    // A cut can splice out later goals. Restore them on clause retry.
    int x = pc[th];
    int e = Sentity(x,th);
    if (proof_obj[e][CHOICE_SCBM][th] != 0) {
        lp[th] = proof_obj[e][RETRY_LP_SCBM][th];
        op[th] = proof_obj[e][RETRY_OP_SCBM][th];
        while (x != NIL) {
            int next = blist[x][th].original_back;
            Sconc(x,next,th);
            if (next != NIL && Snondet(next,th))
                proof_obj[Sentity(next,th)][CHOICE_SCBM][th] = 0;
            x = next;
        }
    }
    Junbind(proof_obj[blist[pc[th]][th].entity][SP_SCBM][th], th);
    Jset_ac(proof_obj[blist[pc[th]][th].entity][AC_SCBM][th] ,th);
    Jset_wp(proof_obj[blist[pc[th]][th].entity][WP_SCBM][th] ,th);
   
}


static inline int Sget_choice(int th)
{
	return(proof_obj[blist[pc[th]][th].entity][CHOICE_SCBM][th]);
}


static inline void Sinc_choice(int th)
{
    proof_obj[blist[pc[th]][th].entity][CHOICE_SCBM][th]++;
}


static inline void Sreset_choice(int th)
{
    proof_obj[blist[pc[th]][th].entity][CHOICE_SCBM][th] = 0;
}


static inline void Ssave_arg(int x, int th)
{
    proof_obj[op[th]][ARGLIST_SCBM][th] = x;
}


static inline int Sget_arg(int th)
{
	return(proof_obj[blist[pc[th]][th].entity][ARGLIST_SCBM][th]);
}

static inline void Sset_state(int th)
{
    int e = Sentity(pc[th],th);
    proof_obj[e][RETRY_LP_SCBM][th] = lp[th];
    proof_obj[e][RETRY_OP_SCBM][th] = op[th];
    proof_obj[blist[pc[th]][th].entity][SP_SCBM][th] = Jget_sp(th);
    proof_obj[blist[pc[th]][th].entity][AC_SCBM][th] = Jget_ac(th);
    proof_obj[blist[pc[th]][th].entity][WP_SCBM][th] = Jget_wp(th);
}


static inline int Sinc_proof(int th)
{
    proof[th]++;
    return(YES);
}




static void Sdump(int th)
{
    int pt,entity;

    printf("pc = %d\n", pc[th]);

    pt = pc[th];
    /* 証明列の先頭を探す */
    while(Sfront(pt,th) != NIL)
        pt = Sfront(pt,th);

    while(pt != NIL){
        entity = blist[pt][th].entity;
        printf("label = %p \n", proof_goto[entity]);
        printf("choice = %d \n", proof_obj[entity][CHOICE_SCBM][th]);
        if(proof_obj[entity][PROP_SCBM][th] == NONDET)
            printf("prop = nondet\n");
        else 
            printf("prop = det\n");
        printf("sp = %d \n", proof_obj[entity][SP_SCBM][th]);
        printf("ac = %d \n", proof_obj[entity][AC_SCBM][th]);
        printf("wp = %d \n", proof_obj[entity][WP_SCBM][th]);
        printf("first = %d \n", proof_obj[entity][FIRST_SCBM][th]);
        printf("arglist = ");
        Jprint(Jderef(proof_obj[entity][ARGLIST_SCBM][th],th));printf("\n");
        printf("pt = %d entity = %d\n", pt, entity);
        printf("back = %d front = %d\n",Sback(pt,th), Sfront(pt,th));
        printf("current = %s\n", pt == pc[th] ? "YES" : "NO");
        printf("-----------------\n");

        pt = Sback(pt,th);
    }
}

static inline void Sdump_chain(int x, int th)
{
    int p;

    // Move to the head.
    p = x;
    while(Sfront(p,th) != NIL)
        p = Sfront(p,th);

    printf("forward: ");
    while(p != NIL){
        printf("%d ", Sentity(p,th));
        p = Sback(p,th);
    }
    printf("\n");

    // Move to the end.
    p = x;
    while(Sback(p,th) != NIL)
        p = Sback(p,th);

    printf("reverse: ");
    while(p != NIL){
        printf("%d ", Sentity(p,th));
        p = Sfront(p,th);
    }
    printf("\n");
}

static inline void Srepair(int x, int th)
{
    int y;

    while(x != NIL){
        y = Sback(x,th);
        if(y != NIL)
            blist[y][th].front = x;
        x = y;
    }
}