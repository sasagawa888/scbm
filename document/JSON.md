# JSON

The JSON library converts between Prolog terms and a Prolog representation
of JSON. It does not call the ChatGPT API.

## Usage

Start SCBM from the repository root with `./scbm`. Double-quoted strings
are enabled by default.

```prolog
?- use_module(json).
yes
?- term_json(foo(1),J).
J = {"predicate":"foo","argument":[1]} .
yes
```

## Conversion

In `term_json(Term,Json)`, leave Json unbound to encode a Prolog term,
or leave Term unbound to decode a JSON-shaped Prolog term. Json is a
structured value. For example, the object above is a Prolog term with
string keys and a list of arguments.

## Strings and Unicode

SCBM uses double quotes for strings. Encoding now preserves strings,
including empty strings and Unicode, at the top level and inside compound
terms and lists. Previously the output could remain unbound.

```prolog
?- term_json("abc",J).
J = "abc" .
yes
?- term_json(foo("日本語"),J).
J = {"predicate":"foo","argument":["日本語"]} .
yes
```

Decoding retains the existing conventions. Ordinary nonempty strings
become atoms, "true" and "null" become `'@true'` and `'@null'`, and
the empty string remains a string. The original distinction between an
atom and a string is therefore lost on a round trip.

## Getting text

For simple values like the example below, use `string_term(Text,J)` with
a fresh Text variable. Use `write(Text)` to print its contents.

```prolog
?- term_json(foo("日本語"),J), string_term(Text,J), write(Text), nl.
{"predicate":"foo","argument":["日本語"]}
```

This uses SCBM's Prolog printer. Unicode is printed directly. The printer
does not reliably produce JSON escapes for embedded double quotes,
backslashes or control characters such as newlines. Use a JSON serializer
for arbitrary API payloads. Likewise, passing raw JSON text to
`term_json/2` treats it as a string and does not parse an object.

## Examples for regression testing

```prolog
test(predicate) :-
    term_json(foo(1),J),
    J = {"predicate":"foo","argument":[1]}.
test(rpredicate) :-
    J = {"predicate":"foo","argument":[1]},
    term_json(T,J),
    T = foo(1).

test(clause) :- 
    term_json((foo(1):-bar(2)),J),
    J = {"head":{"predicate":"foo","argument":[1]},"body":{"predicate":"bar","argument":[2]}}.
test(rclause) :- 
    J = {"head":{"predicate":"foo","argument":[1]},"body":{"predicate":"bar","argument":[2]}},
    term_json(T,J),
    T = ((foo(1):-bar(2))).


test(true) :-
    term_json(T,"true"),
    T = '@true'.
test(rtrue) :-
    term_json('@true',J),
    J = "true".

test(null) :-
    term_json(T,"null"),
    T = '@null'.

test(rnull) :-
    term_json('@null',J),
    J = "null".
    

test(basic) :-
    term_json([id=1,id=2],J),
    J = [{"id":1},{"id":2}].

test(rbasic) :-
    J = [{"id":1},{"id":2}],
    term_json(T,J),
    T = [id=1,id=2].
```
