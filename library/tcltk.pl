% tcl/tk library

clibrary($-ltcl -ltk$).
cdeclare($#ifdef __linux__
          #include <tcl/tcl.h>
          #else
          #include <tcl.h>
          #endif$).
cdeclare($extern int Tk_Init(Tcl_Interp *interp);
          extern void Tk_MainLoop(void);$).
cdeclare($#include <stdio.h>$).

cdeclare($#define BUFFSIZE 1024
         Tcl_Interp *interp;
         char buff[BUFFSIZE];
         char subbuff[BUFFSIZE];$).

tk_interp :-
    cinline($if (interp == NULL) return NO;
             strcat(buff,"\n");
             if (Tcl_Eval(interp,buff) != TCL_OK) {
                 fprintf(stderr, "Tcl_Eval: %s\n", Tcl_GetStringResult(interp));
                 return NO;
             }
             return(Jprove_all(rest,Jget_sp(th),th));$).

tk_clear :-
    cinline($buff[0] = '\0';
             return(Jprove_all(rest,Jget_sp(th),th));$).

tk_addatom(Atom) :-
    cinline($strcat(buff,Jgetname(Jderef(varAtom,th)));
             return(Jprove_all(rest,Jget_sp(th),th));$).

tk_addhex(Hex) :-
    cinline($sprintf(subbuff,"%x",Jget_int(Jderef(varHex,th)));
             strcat(buff,subbuff);
             return(Jprove_all(rest,Jget_sp(th),th));$).

tk_addint(Int) :-
    cinline($sprintf(subbuff," %d",Jget_int(Jderef(varInt,th)));
             strcat(buff,subbuff);
             return(Jprove_all(rest,Jget_sp(th),th));$).


tk_init :-
    cinline($Tcl_Interp *next_interp = Tcl_CreateInterp();
             if (next_interp == NULL) return NO;
             if (Tcl_Init(next_interp) != TCL_OK || Tk_Init(next_interp) != TCL_OK) {
                 fprintf(stderr, "tk_init: %s\n", Tcl_GetStringResult(next_interp));
                 Tcl_DeleteInterp(next_interp);
                 return NO;
             }
             if (interp != NULL) Tcl_DeleteInterp(interp);
             interp = next_interp;
             return(Jprove_all(rest,Jget_sp(th),th));$).

tk_exit :-
    cinline($if (interp == NULL) return NO;
             Tcl_DeleteInterp(interp);
             interp = NULL;
             return(Jprove_all(rest,Jget_sp(th),th));$).

tk_error(Msg,Obj) :-
    n_format(user_output,$error ~A ~O$, [Msg,Obj]).

tk_canvas(Obj) :-
    tk_canvas(Obj,[]).
tk_canvas(Obj,Opt) :-
    tk_clear,
    tk_addatom(' canvas .'),
    tk_addatom(Obj),
    tk_option(Opt),
    tk_interp.

tk_label(Obj) :-
    tk_clear,
    tk_addatom(' label .'),
    tk_addatom(Obj),
    tk_interp.
tk_label(Obj,Opt) :-
    tk_clear,
    tk_addatom(' label .'),
    tk_addatom(Obj),
    tk_option(Opt),
    tk_interp.

tk_button(Obj) :-
    tk_clear,
    tk_addatom(' button .'),
    tk_addatom(Obj),
    tk_interp.
tk_button(Obj,Opt) :-
    tk_clear,
    tk_addatom(' button .'),
    tk_addatom(Obj),
    tk_option(Opt),
    tk_interp.


tk_radiobutton(Obj) :-
    tk_clear,
    tk_addatom(' radiobutton .'),
    tk_addatom(Obj),
    tk_interp.
tk_radiobutton(Obj,Opt) :-
    tk_clear,
    tk_addatom(' radiobutton .'),
    tk_addatom(Obj),
    tk_option(Opt),
    tk_interp.

tk_checkbutton(Obj) :-
    tk_clear,
    tk_addatom(' checkbutton .'),
    tk_addatom(Obj),
    tk_interp.
tk_checkbutton(Obj,Opt) :-
    tk_clear,
    tk_addatom(' checkbutton .'),
    tk_addatom(Obj),
    tk_option(Opt),
    tk_interp.

tk_listbox(Obj) :-
    tk_clear,
    tk_addatom(' listbox .'),
    tk_addatom(Obj),
    tk_interp.
tk_listbox(Obj,Opt) :-
    tk_clear,
    tk_addatom(' listbox .'),
    tk_addatom(Obj),
    tk_option(Opt),
    tk_interp.

tk_scrollbar(Obj) :-
    tk_clear,
    tk_addatom(' scrollbar .'),
    tk_addatom(Obj),
    tk_interp.
tk_scrollbar(Obj,Opt) :-
    tk_clear,
    tk_addatom(' scrollbar .'),
    tk_addatom(Obj),
    tk_option(Opt),
    tk_interp.

tk_command(Cmd) :-
    tk_clear,
    tk_addatom(Cmd),
    tk_interp.


tk_mainloop :-
    cinline($if (interp == NULL) return NO;
             Tk_MainLoop();
            return(Jprove_all(rest,Jget_sp(th),th));$).

tk_pack(Obj,Opt) :-
    tk_clear,
    tk_addatom(' pack .'),
    tk_addatom(Obj),
    tk_option(Opt),
    tk_interp.

tk_pack(Obj) :-
    atom(Obj),
    tk_clear,
    tk_addatom(' pack .'),
    tk_addatom(Obj),
    tk_interp.
tk_pack(Obj) :-
    list(Obj),
    tk_clear,
    tk_addatom(' pack '),
    tk_atomlist(Obj),
    tk_interp.

tk_update :-
    tk_clear,
    tk_addatom(update),
    tk_interp.
            


tk_rgb([R,G,B]) :-
    tk_addatom(' #'),
    tk_addint(R),
    tk_addint(G),
    tk_addint(B).
    

tk_create(Obj,Class,Option) :-
    tk_clear,
    tk_addatom(' .'),
    tk_addatom(Obj),
    tk_addatom(' create '),
    tk_class(Class),
    tk_option(Option),
    tk_interp.

tk_class(line(X)) :-
    tk_addatom(' line'),
    tk_intlist(X).
tk_class(oval(X)) :-
    tk_addatom(' oval'),
    tk_intlist(X).
tk_class(arc(X)) :-
    tk_addatom(' arc'),
    tk_intlist(X).
tk_class(rectangle(X)) :-
    tk_addatom(' rectangle'),
    tk_intlist(X).
tk_class(polygon(X)) :-
    tk_addatom(' polygon'),
    tk_intlist(X).

tk_intlist([]).
tk_intlist([X|Xs]) :-
    integer(X),
    tk_addint(X),
    tk_intlist(Xs).
tk_intlist([X|Xs]) :-
    tk_error('not integer',X).

tk_atomlist([]).
tk_atomlist([X|Xs]) :-
    atom(X),
    tk_addatom(' .'),
    tk_addatom(X),
    tk_atomlist(Xs).
tk_atomlist([X|Xs]) :-
    tk_error('not atom',X).


tk_option([]).
tk_option([rgb(R,G,B)|Xs]) :-
    tk_rgb([R,G,B]),
    tk_option(Xs).
tk_option([width(X)|Xs]) :-
    tk_addatom(' -width'),
    tk_addint(X),
    tk_option(Xs).
tk_option([height(X)|Xs]) :-
    tk_addatom(' -height'),
    tk_addint(X),
    tk_option(Xs).
tk_option([fill(X)|Xs]) :-
    tk_addatom(' -fill '),
    tk_addatom(X),
    tk_option(Xs).
tk_option([text(X)|Xs]) :-
    tk_addatom(' -text '),
    tk_addatom('\"'),
    tk_addatom(X),
    tk_addatom('\"'),
    tk_option(Xs).
tk_option([font(X)|Xs]) :-
    tk_addatom(' -font '),
    tk_addatom('\"'),
    tk_addatom(X),
    tk_addatom('\"'),
    tk_option(Xs).
tk_option([background(X)|Xs]) :-
    tk_addatom(' -bg '),
    tk_addatom(X),
    tk_option(Xs).
tk_option([foreground(X)|Xs]) :-
    tk_addatom(' -fg '),
    tk_addatom(X),
    tk_option(Xs).
