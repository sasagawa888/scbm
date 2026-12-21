# SCBM-Prolog extensions

SCBM-Prolog extends the ARITY/PROLOG dialect with selected features from
ISO Prolog and other Prolog systems. See [ISO differences](ISO-Differences.md)
for the scope of compatibility.

## Built-in predicates and directives

The following extensions are available without loading a library.

| Category | Predicates and directives |
| --- | --- |
| Terms | `compound/1`, `ground/1`, `copy_term/2`, `subsumes_term/2` |
| Integers | `succ/2` |
| Atoms and characters | `atom_concat/3`, `atom_length/2`, `atom_codes/2`, `atom_chars/2`, `char_code/2` |
| Number conversion | `number_codes/2`, `number_chars/2` |
| Solution collection | `bagof/3`, `setof/3`, `findall/3` |
| Exceptions | `catch/3`, `throw/1` |
| Term output | `write_canonical/1`, `write_canonical/2` |
| Input | `get_code/1,2`, `get_char/1,2`, `get_byte/1,2` |
| Output | `put_code/1,2`, `put_char/1,2`, `put_byte/1,2`, `flush_output/0,1` |
| Lookahead | `peek_code/1,2`, `peek_char/1,2`, `peek_byte/1,2` |
| Streams | `current_input/1`, `current_output/1`, `set_input/1`, `set_output/1`, `at_end_of_stream/1`, `stream_property/2` |
| Modules and startup | `use_module/1`, `module/2`, `initialization/1` |
| Predicate properties and updates | `predicate_property/2`, `dynamic/1`, `retractall/1` |
| Distributed execution | `version/1` checks the version of a child machine |

`atom_concat/3` concatenates its first two arguments and unifies the result
with the third. Decomposition such as `atom_concat(X,b,ab)` is unsupported.

A declaration such as `dynamic(foo/1)` applies to the entire predicate.
Only simple predicates can be declared dynamic. Individual clauses cannot
be designated as dynamic separately.

## Library predicates

Load the relevant library in the calling program. For example, a program
using both `once/1` and `maplist/2` needs both directives.

```prolog
:- use_module(iso).
:- use_module(stdlib).
```

### ISO library

[iso.pl](../library/iso.pl) exports the following predicates.

- `once/1`
- `unify_with_occurs_check/2`
- `sub_atom/5`
- `numbervars/3`
- `'$VAR'/1`
- `term_variables/2`

```prolog
?- use_module(iso).
yes
?- unify_with_occurs_check(X,f(X)).
no
```

### Standard library

[stdlib.pl](../library/stdlib.pl) exports the following predicates.

- List operations — `append/3`, `member/2`, `select/3`, `length/2`
- Integer enumeration — `between/3`
- Control and negation as failure — `repeat/0`, `not/1`
- Higher-order predicates — `forall/2`, `maplist/2`, `maplist/3`

```prolog
?- use_module(stdlib).
yes
?- forall(member(X,[1,2]),integer(X)).
yes
?- maplist(succ,[1,2],Ys).
Ys = [2,3].
```

## Differences from ISO Prolog

SCBM-Prolog omits or handles the following features differently.

- `open/3` follows the ARITY/PROLOG calling convention.
- `multifile/1`, `include/1`, `ensure_loaded/1`, `current_prolog_flag/2` and `set_prolog_flag/2` are unsupported.
- Backslash continuation of long atoms is unsupported.
- For character codes, use `char_code(X,0x23)` to obtain `X = '#'` instead of the escape notation `'\0x23\'`.
- Conditional constructs such as `P -> Q` and `(P -> Q ; R)` are outside the SCBM-Prolog specification.

## Modules

Save the following module as `library/asdf.pl`. The first argument of
`module/2` names the module and the second lists the exported predicates.

```prolog
:- module(asdf,[bar/1]).

bar(X) :- boo(X).
boo(X) :- write(X).
```

Load it with `use_module(asdf).` in the REPL. The exported predicate
`bar/1` keeps its name. The private predicate `boo/1` becomes
`asdf_boo/1` internally. The loader looks for a compiled module first
and falls back to its Prolog source.

A file declaring a module cannot contain `use_module/1`. Load multiple
modules in the calling program instead. See [Modules](MODULE.md).

## Arithmetic

SCBM-Prolog accepts both `^` and `**` for exponentiation and both
`div` and `//` for integer division.

```prolog
?- X is 2**3.
X = 8.
?- X is 7 div 2.
X = 3.
```
