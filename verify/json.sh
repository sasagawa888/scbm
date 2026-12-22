#!/bin/sh
# Run the documented conversions and check that encoded strings are ground before comparing values.
set -eu
cd "$(dirname "$0")/.."
export SCBM_HOME="$PWD"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
{
    echo 'use_module(json).'
    awk '/^test\(/ {sub(/^test\([a-z]+\) *:- */, ""); active=1}
         active {if (sub(/\.$/, ", !, write(json_pass), nl.")) {
                     print; active=0
                 } else printf "%s ", $0}' document/JSON.md
    cat <<'PL'
term_json("abc",J), !, ground(J), J = "abc", write(json_pass), nl.
term_json(["","日本語"],J), !, ground(J), J = ["","日本語"], write(json_pass), nl.
term_json(foo("日本語"),J), !, ground(J), J = {"predicate":"foo","argument":["日本語"]}, string_term(Text,J), string(Text), write(Text), nl, write(json_pass), nl.
halt.
PL
} | sed G | ./scbm -r > "$tmp/log"
if [ "$(grep -c 'json_pass$' "$tmp/log")" -ne 13 ] ||
   ! grep -Fq '{"predicate":"foo","argument":["日本語"]}' "$tmp/log"; then
    cat "$tmp/log"
    exit 1
fi
echo 'JSON: 13 passed'
