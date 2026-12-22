#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
export SCBM_HOME="$PWD"
# Send one command per prompt because the debugger flushes pending input.
timeout 20 python3 - <<'PY'
import subprocess

p = subprocess.Popen(["./scbm", "-r"], stdin=subprocess.PIPE, stdout=subprocess.PIPE)

def expect(marker):
    output = bytearray()
    while not output.endswith(marker):
        char = p.stdout.read(1)
        if not char or output.endswith((b"?> ", b"?- ")):
            raise RuntimeError(output)
        output.extend(char)
    return output

def send(line):
    p.stdin.write(line.encode() + b"\n")
    p.stdin.flush()

def query(goal, ports=(), result=b"yes"):
    send(goal)
    for depth, port in ports:
        out = expect(b"?> ")
        if f"** ({depth}) {port}: my_append(".encode() not in out:
            raise RuntimeError(out)
        send("")
    out = expect(b"?- ")
    if result + b"\n?- " not in out:
        raise RuntimeError(out)
    return out

try:
    expect(b"?- ")
    query("['tests/test.pl'].")
    query("trace.")
    query("spy(my_append/3).")
    if b"my_append/3" not in query("debug."):
        raise RuntimeError("Lost spy point")
    query("gc(full).")
    goal = "my_append([1,2,3],[4,5],[1,2,3,4,5])."
    ports = [(i, port) for i in range(3) for port in ("CALL", "REDO")]
    ports.append((3, "CALL"))
    ports.extend((i, "EXIT") for i in reversed(range(4)))
    query(goal, ports)
    query("my_append([1],[],[]).", [(0, "CALL"), (0, "REDO"), (0, "FAIL")], b"no")
    query("notrace.")
    query(goal)
    query("trace.")
    query("spy(my_append/2).")
    query("nospy(my_append/3).")
    query(goal)
    points = query("debug.")
    if b"my_append/2" not in points or b"my_append/3" in points:
        raise RuntimeError(points)
    query("spy(my_append/3).")
    query("nospy(my_append/2).")
    query(goal, ports)
    query("nospy(my_append/3).")
    query(goal)
    send("halt.")
    if p.wait() != 0:
        raise RuntimeError(p.returncode)
    print("PASS debugger")
finally:
    p.kill()
    p.wait()
PY
