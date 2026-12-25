# Module
SCBM-Prolog has several modularized libraries.

## Standard and extension libraries

| Directive in the calling program | Public predicates |
| --- | --- |
| `:- use_module(stdlib).` | `append/3`, `between/3`, `member/2`, `select/3`, `repeat/0`, `length/2`, `not/1`, `\+/1`, `ifthen/2`, `ifthenelse/3` |
| `:- use_module(extlib).` | `sub_atom/5`, `numbervars/3`, `'$VAR'/1`, `term_variables/2`, `unify_with_occurs_check/2`, `once/1`, `forall/2`, `maplist/2`, `maplist/3` |

When updating older programs, replace `:- use_module(iso).` with
`:- use_module(extlib).` The predicates `forall/2`, `maplist/2` and `maplist/3`
moved from `stdlib` to `extlib`. Keep the `stdlib` directive if the
program uses any of its ten predicates.

Each library defines its own private helpers. For example, a program that
calls only `maplist(succ, Xs, Ys)` needs only `extlib`. The following caller
also uses `member/2`, so it loads both libraries.

```prolog
:- use_module(stdlib).
:- use_module(extlib).

all_integers(Xs) :- forall(member(X, Xs), integer(X)).
```

See [Library predicates](SUPERSET.md#library-predicates) for examples.

## Other libraries

- Compiler 
 use_module(compiler).
 Until version 3.89, the compiler was loaded at startup. However, as the compiler grew larger, it began to occupy the heap area. Therefore, starting from version 3.9, it has been changed to be called as a module only when needed.

 - Checker
 use_module(checker).
 The checker is a library that performs static analysis of Prolog code to detect ARITY errors ,singleton variable issues and single clause issues.
 see CHECKER.md


- [Mode inference](MODE.md)
  Load `use_module(mode).` and run `infer(File).` to estimate argument directions. Query `mode(Name, Arity, Modes)` for the results.

- DCG
 use_module(dcg).
 Starting from version 3.9, DCG must be loaded from a module when used.

- Multiple world system
 use_module(mpworld).
 Starting from version 3.9, mpworld must be loaded from a module when used.
 see https://www.ipsj.or.jp/10jigyo/taikai/67kai/67program/html/event/ts10.pdf

- List
 use_module(list).
 It includes basic predicates for list processing. Please refer to the following.

```
 last/2,butlast/2,second/2,cons/3,nth/3,nth0/3,iota/3,take/3,drop/3,make_list/3,reverse/2,
 remove_at/3,insert_at/4,qsort/2,permutation/2,flatten/2
```

- tcltk
see TCLTK.md

# module/2
SCBM does not support `use_module/1` inside a file that declares a module with `module/2`. This rule applies to both interpreted and compiled code. Define private helpers in the module itself. To combine predicates from several modules, load each module in the calling program and call its exported predicates there.

For example, a calling program can use `reverse/2` from `list` and `member/2` from `stdlib` together.

```prolog
:- use_module(list).
:- use_module(stdlib).

probe(X,Y) :- reverse(X,Y), member(b,Y).
```

module/2 is a predicate used to create a module. The first argument is the module name, and the second argument is a list of predicate names with arities to be exported to the outside. Modules are defined on a per-file basis. Specifically, predicates not included in the list given as the second argument are prefixed with the module name followed by an underscore. This mechanism hides internal predicates and prevents name collisions.

In directives such as :-op/3 or :-dynamic, atoms are executed as-is. When referring to hidden predicates, you need to explicitly add the module name prefix to their names.

## example
```
:- module(test,[foo/1]).
:- dynamic(test_bar/1).

foo(X) :- bar(X).

bar(X) :- write(X).
```
