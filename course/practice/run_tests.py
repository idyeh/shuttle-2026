#!/usr/bin/env python3
"""Compile and test all 36 C99 reference solutions under course/practice/solutions/."""

import os
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent
SOL_DIR = HERE / "solutions"


def find_compiler():
    clt_cc = Path("/Library/Developer/CommandLineTools/usr/bin/cc")
    env = os.environ.copy()
    if clt_cc.exists():
        env.setdefault("DEVELOPER_DIR", "/Library/Developer/CommandLineTools")
        sdk = Path("/Library/Developer/CommandLineTools/SDKs/MacOSX.sdk")
        if sdk.exists():
            env.setdefault("SDKROOT", str(sdk))
        return str(clt_cc), env
    for name in ("cc", "gcc", "clang"):
        found = shutil.which(name)
        if found:
            return found, env
    raise RuntimeError("No C99 compiler found on PATH.")


TESTS = {
    "L01-P1": [
        ("3665\n", "1:1:5\n"),
        ("0\n", "0:0:0\n"),
        ("59\n", "0:0:59\n"),
        ("3600\n", "1:0:0\n"),
        ("86399\n", "23:59:59\n"),
    ],
    "L01-P2": [
        ("10 3\n", "boxes=4 last=1\n"),
        ("9 3\n", "boxes=3 last=3\n"),
        ("1 5\n", "boxes=1 last=1\n"),
        ("7 1\n", "boxes=7 last=1\n"),
        ("100 10\n", "boxes=10 last=10\n"),
    ],
    "L01-P3": [
        ("1 3\n", "33%\n"),
        ("2 3\n", "67%\n"),
        ("1 2\n", "50%\n"),
        ("5 8\n", "63%\n"),
        ("49 80\n", "61%\n"),
        ("0 10\n", "0%\n"),
        ("10 10\n", "100%\n"),
    ],
    "L02-P1": [
        ("0\n", "0\n"),
        ("100\n", "500\n"),
        ("101\n", "506\n"),
        ("200\n", "1100\n"),
        ("250\n", "1500\n"),
        ("-5\n", "-1\n"),
    ],
    "L02-P2": [
        ("3 3 3\n", "1\n"),
        ("5 3 5\n", "2\n"),
        ("3 4 5\n", "3\n"),
        ("1 2 3\n", "0\n"),
        ("0 4 4\n", "0\n"),
        ("-3 4 5\n", "0\n"),
    ],
    "L02-P3": [
        ("10 30 20 50\n", "10\n"),
        ("10 50 20 30\n", "10\n"),
        ("10 20 20 40\n", "0\n"),
        ("30 40 10 20\n", "0\n"),
        ("15 15 10 20\n", "0\n"),
        ("20 50 10 30\n", "10\n"),
    ],
    "L03-P1": [
        ("5\nP P P P L\n", "LOW\nHIGH\nOFF\nLOW\nOFF\n"),
        ("4\nL P X P\n", "OFF\nLOW\nLOW\nHIGH\n"),
    ],
    "L03-P2": [
        ("6\n1 2 2 2 1 0\n", "WAIT 1\nDISPENSE 0\nWAIT 2\nDISPENSE 1\nWAIT 1\nREFUND 1\n"),
        ("4\n0 1 1 1\n", "REFUND 0\nWAIT 1\nWAIT 2\nDISPENSE 0\n"),
    ],
    "L03-P3": [
        ("110\n", "YES\n"),
        ("1001\n", "YES\n"),
        ("1010\n", "NO\n"),
        ("0\n", "YES\n"),
        ("111111111111111111111111111111111111\n", "YES\n"),
        ("1" * 999 + "\n", "NO\n"),
        ("1" * 1000 + "\n", "YES\n"),
    ],
    "L04-P1": [
        ("4\n10 10 8 6\n", "9\n"),
        ("5\n5 5 5 5 5\n", "5\n"),
        ("3\n100 0 50\n", "50\n"),
    ],
    "L04-P2": [
        ("5\n20 21 999 22 20\n", "21 22 22\n"),
        ("4\n5 5 1 9\n", "5 5\n"),
        ("3\n10 -5 3\n", "3\n"),
    ],
    "L04-P3": [
        ("5 2\n1 2 3 4 5\n", "4 5 1 2 3\n"),
        ("5 7\n1 2 3 4 5\n", "4 5 1 2 3\n"),
        ("5 0\n1 2 3 4 5\n", "1 2 3 4 5\n"),
        ("1 99\n42\n", "42\n"),
    ],
    "L05-P1": [
        ("3 5 2\n##..#\n.#.#.\n.....\n", "2\n"),
        ("2 4 4\n....\n...#\n", "1\n"),
        ("2 3 2\n###\n.#.\n", "0\n"),
    ],
    "L05-P2": [
        ("3 4\n*...\n..*.\n....\n", "*211\n12*1\n0111\n"),
        ("2 2\n**\n**\n", "**\n**\n"),
        ("1 3\n.*.\n", "1*1\n"),
    ],
    "L05-P3": [
        ("1\n", "  1\n"),
        ("3\n", "  1  2  3\n  8  9  4\n  7  6  5\n"),
        ("4\n", "  1  2  3  4\n 12 13 14  5\n 11 16 15  6\n 10  9  8  7\n"),
    ],
    "L06-P1": [
        ("5\n-3 7 0 12 -8\n", "min=-8 max=12\nafter_swap: 12 -8\n"),
        ("1\n42\n", "min=42 max=42\nafter_swap: 42 42\n"),
    ],
    "L06-P2": [
        (
            "500 300 5\nW 200\nW 150\nD 100\nF\nW 50\n",
            "OK 300\nFAIL 300\nOK 400\nFROZEN 400\nFAIL 400\n",
        ),
        (
            "100 500 3\nW 101\nD -5\nW 100\n",
            "FAIL 100\nFAIL 100\nOK 0\n",
        ),
    ],
    "L06-P3": [
        (
            "101 7\nR K K R J R K\n",
            "SEND 101\nCONFIRMED 101\nIGNORE\nSEND 102\nRETRY 102\nSEND 102\nCONFIRMED 102\nTOTAL 2\n",
        ),
        (
            "1 4\nR R J J\n",
            "SEND 1\nBUSY\nRETRY 1\nIGNORE\nTOTAL 0\n",
        ),
    ],
    "L07-P1": [
        ("0 0 N\nRFFLF\n", "2 -1 N\n"),
        ("1 1 E\nBF\n", "0 1 W\n"),
        ("3 5 S\nLLLL\n", "3 5 S\n"),
    ],
    "L07-P2": [
        ("3 N 10\n0 0\n1 0\n1 1\n", "4 RFRF\n"),
        ("3 N 3\n0 0\n1 0\n1 1\n", "-1\n"),
        ("2 N 10\n0 0\n1 1\n", "-2\n"),
        ("1 E 10\n5 5\n", "0\n"),
        ("2 N 10\n2 2\n2 3\n", "3 RRF\n"),
    ],
    "L07-P3": [
        ("FLRFRRRFL\n", "FFLFL\n"),
        ("LLLL\n", "EMPTY\n"),
        ("RRLFLLR\n", "RFL\n"),
        ("RRLR\n", "RR\n"),
    ],
    "L08-P1": [
        ("6 2\n+ 1\n- 2\n", "5 r-x\n"),
        ("0 3\n= 7\n- 7\n+ 4\n", "4 r--\n"),
    ],
    "L08-P2": [
        ("4\n0x05 0x10 0x20 0x35\n", "VALID\nOVERHEAT DOOR_OPEN\n"),
        ("3\n0x00 0x2A 0x2B\n", "CORRUPT\n"),
        ("2\n0x00 0x00\n", "VALID\nOK\n"),
        ("2\n0x0F 0x0F\n", "VALID\nOVERHEAT LOW_VOLT DOOR_OPEN OFFLINE\n"),
    ],
    "L08-P3": [
        ("5\n4 1 2 1 2\n16\n", "single=4 pow2=1\n"),
        ("5\n9 -3 7 9 -3\n0\n", "single=7 pow2=0\n"),
        ("1\n99\n1\n", "single=99 pow2=1\n"),
        ("3\n8 5 8\n12\n", "single=5 pow2=0\n"),
    ],
    "L09-P1": [
        (
            "7\nE 101 Lin\nE 102 Zhou\nE 103 Wu\nE 104 Chen\nE 105 Sun\nD\nS\n",
            "OK\nOK\nOK\nOK\nFULL\nCALL 101 Lin\nCOUNT 3\n",
        ),
        ("2\nD\nS\n", "EMPTY\nCOUNT 0\n"),
    ],
    "L09-P2": [
        (
            "8\nP 10\nP 20\nP 30\nG\nG\nP 40\nP 50\nG\n",
            "PUSH OK (head=0 count=1)\n"
            "PUSH OK (head=0 count=2)\n"
            "PUSH OK (head=0 count=3)\n"
            "POP 10 (head=1 count=2)\n"
            "POP 20 (head=2 count=1)\n"
            "PUSH OK (head=2 count=2)\n"
            "PUSH OK (head=2 count=3)\n"
            "POP 30 (head=3 count=2)\n",
        ),
        (
            "12\nP 1\nP 2\nP 3\nP 4\nP 5\nP 6\nG\nG\nP 7\nP 8\nG\nG\n",
            "PUSH OK (head=0 count=1)\n"
            "PUSH OK (head=0 count=2)\n"
            "PUSH OK (head=0 count=3)\n"
            "PUSH OK (head=0 count=4)\n"
            "PUSH OK (head=0 count=5)\n"
            "PUSH FULL (head=0 count=5)\n"
            "POP 1 (head=1 count=4)\n"
            "POP 2 (head=2 count=3)\n"
            "PUSH OK (head=2 count=4)\n"
            "PUSH OK (head=2 count=5)\n"
            "POP 3 (head=3 count=4)\n"
            "POP 4 (head=4 count=3)\n",
        ),
    ],
    "L09-P3": [
        (
            "10\nU 1\nU 2\nU 3\nN 10\nN 11\nC\nC\nC\nC\nC\n",
            "CALL 1\nCALL 2\nCALL 10\nCALL 3\nCALL 11\n",
        ),
        ("4\nC\nU 7\nC\nC\n", "EMPTY\nCALL 7\nEMPTY\n"),
    ],
    "L10-P1": [
        ("22 26 0 6\n24 26 25 22 23 26\n", "0 1 1 0 0 1\nswitches=3\n"),
        ("26 22 0 1\n25\n", "INVALID\n"),
    ],
    "L10-P2": [
        (
            "",
            "PASS: trigger_low_soc_only\n"
            "PASS: trigger_dist_home_only\n"
            "PASS: trigger_round_trip_only\n"
            "PASS: boundary_round_trip_exact_ok\n"
            "PASS: all_conditions_just_clear\n"
            "SUMMARY: 5/5 passed\n",
        ),
    ],
    "L10-P3": [
        ("20 30 2 8\n35 25 31 32 18 25 19 15\n", "0 0 0 1 1 1 1 0\n"),
        ("10 20 1 4\n20 15 10 15\n", "1 1 0 0\n"),
    ],
    "L11-P1": [
        ("20 1 1 2 1 F\n10 3 1 2 1 F\n", "W F\n"),
        ("1 1 1 2 1 F\n2 2 1 3 1 F\n", "W F\n"),
        ("1 1 1 2 1 F\n2 2 1 1 1 F\n", "W W\n"),
        ("1 1 1 2 1 F\n2 1 2 2 2 F\n", "F F\n"),
    ],
    "L11-P2": [
        ("4\n103 10 12\n101 9 11\n104 12 14\n102 11 13\n", "101 103\n102 103\n102 104\n"),
        ("2\n1 8 10\n2 10 12\n", "NO CONFLICT\n"),
    ],
    "L11-P3": [
        ("5 2\n00100\n", ".#.#.\n#...#\n"),
        ("3 1\n101\n", "...\n"),
    ],
    "L12-P1": [
        ("", "avg=70 above=2 pass_pct=60% flags=0x03\navg=77 above=1 pass_pct=50% flags=0x03\n"),
    ],
    "L12-P2": [
        (
            "3\n202 90 92 88\n201 95 95 50\n203 90 90 90\n",
            "id,avg,flags\n202,90,0x06\n201,80,0x01\n203,90,0x06\nSUMMARY,fail_students=1,top_id=202\n",
        ),
    ],
    "L12-P3": [
        (
            "2\n3 1\n",
            "tick,floor,target,action\n0,1,3,U\n1,2,3,U\n2,3,3,O\n3,3,1,D\n4,2,1,D\n5,1,1,O\n",
        ),
        (
            "2\n1 1\n",
            "tick,floor,target,action\n0,1,1,O\n1,1,1,O\n",
        ),
    ],
}


def main():
    cc, env = find_compiler()
    print(f"Using compiler: {cc}")
    total_programs = 0
    total_cases = 0
    failures = []

    with tempfile.TemporaryDirectory() as tmpdir:
        for pid in sorted(TESTS.keys()):
            src = SOL_DIR / f"{pid}.c"
            if not src.exists():
                failures.append((pid, "missing source file"))
                continue
            exe = Path(tmpdir) / pid
            comp = subprocess.run(
                [cc, "-std=c99", "-Wall", "-Wextra", "-Werror", str(src), "-o", str(exe)],
                capture_output=True,
                text=True,
                env=env,
            )
            if comp.returncode != 0:
                failures.append((pid, f"compile failed:\n{comp.stderr}"))
                print(f"[FAIL] {pid} compile error")
                continue

            total_programs += 1
            cases = TESTS[pid]
            prog_ok = True
            for idx, (inp, expected) in enumerate(cases, 1):
                run = subprocess.run(
                    [str(exe)],
                    input=inp,
                    capture_output=True,
                    text=True,
                    timeout=5,
                )
                total_cases += 1
                if run.returncode != 0 or run.stdout != expected:
                    prog_ok = False
                    failures.append(
                        (
                            f"{pid} case #{idx}",
                            f"rc={run.returncode}\nexpected={expected!r}\ngot     ={run.stdout!r}\nstderr  ={run.stderr!r}",
                        )
                    )
            if prog_ok:
                print(f"[PASS] {pid} ({len(cases)} cases)")
            else:
                print(f"[FAIL] {pid}")

    print("-" * 50)
    print(f"Programs compiled: {total_programs}/{len(TESTS)} | Test cases run: {total_cases}")
    if failures:
        print(f"FAILURES ({len(failures)}):")
        for name, detail in failures:
            print(f"  * {name}: {detail}")
        sys.exit(1)
    print("ALL 36 PROGRAMS COMPILED CLEANLY (-std=c99 -Wall -Wextra -Werror) AND PASSED ALL TESTS.")


if __name__ == "__main__":
    main()
