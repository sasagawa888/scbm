"""Run with python3 verify/mt.py after make."""
from pathlib import Path
import re
import subprocess


def check(source, cases):
    queries = "".join(q + ".\n" for q, _ in cases) + "halt.\n"
    proc = subprocess.run(["./scbm", "-r", "-c", source],
                          cwd=Path(__file__).resolve().parents[1],
                          input=queries, capture_output=True, text=True,
                          timeout=45, check=True)
    log = re.sub(r"\x1b\[[0-9;]*m", "", proc.stdout)
    answers = re.findall(r"^\?- (yes|no)$", log, re.M)
    for i, (query, expected) in enumerate(cases):
        if i >= len(answers) or answers[i] != expected:
            raise SystemExit(f"Query {i+1} {query} expected {expected}\n{log[-800:]}")
    if len(answers) != len(cases) or "good bye" not in log:
        raise SystemExit(log[-800:])
    print(f"{source} {len(cases)} checks passed")


create = ("mt_create(2)", "yes")
close = ("mt_close", "yes")
check("verify/mt.pl", [
    create,
    ("mt_and([true])", "yes"), ("mt_and([fail])", "no"),
    ("mt_and([fail])", "no"), ("mt_and([true])", "yes"),
    ("mt_or([true])", "yes"), ("mt_or([fail])", "no"),
    ("mt_and([true,fail])", "no"), ("mt_or([fail,fail])", "no"),
    ("mt_and([])", "yes"), ("mt_or([])", "no"),
    ("mt_prove(1,true),fail", "no"), ("mt_prove(2,fail)", "no"),
    ("mt_and([zero])", "yes"), ("pair", "yes"), ("conflict", "no"),
    ("value", "yes"), ("nested_value", "yes"),
    ("mt_or([spin(1),true])", "yes"), ("winner_value", "yes"),
] + [("race", "yes"), ("mt_and([true,true])", "yes")] * 500
  + [close] + [create, ("mt_or([fail,true])", "yes"), close] * 20)
check("example/fib.pl", [create, ("foo(10,55)", "yes"),
                         ("foo(10,54)", "no"), close])
