#!/usr/bin/env python3
"""Determinism check, run before a release (it needs the network and real projects).

For each project folder given, it installs from scratch, then reinstalls from the lockfile with
`--frozen-lockfile` and with a plain `install` (node_modules removed each time), and fails when
the three node_modules differ (paths and link targets) or the reinstall changes the lockfile.

usage: tests/determinism.py <bnpm binary> [--global-store] <project folder>...

The folders are copied first, so they are not modified. vlt's benchmark fixtures
(github.com/vltpkg/benchmarks, suite/fixtures/*) are the projects this was checked against.
"""
import os, shutil, subprocess, sys, tempfile

def tree(d):
    out = set()
    for root, dirs, files in os.walk(os.path.join(d, "node_modules")):
        for n in dirs + files:
            p = os.path.join(root, n)
            rel = os.path.relpath(p, d)
            if "/.bnpm/." in rel:
                continue
            out.add(rel + (" -> " + os.readlink(p) if os.path.islink(p) else ""))
    return out

def main():
    args = sys.argv[1:]
    if len(args) < 2:
        sys.exit(__doc__)
    b = os.path.abspath(args.pop(0))
    extra = []
    if args and args[0] == "--global-store":
        extra = [args.pop(0)]
    env = dict(os.environ, BNPM_RESOLUTION_MEMO="0")
    work = tempfile.mkdtemp(prefix="bnpm-determinism-")
    bad = 0
    try:
        for src in args:
            d = os.path.join(work, os.path.basename(os.path.abspath(src)))
            shutil.copytree(src, d, symlinks=True, ignore=shutil.ignore_patterns("node_modules", "bnpm-lock.json"))
            def install(*a):
                r = subprocess.run([b, "install", *extra, *a, "--ignore-scripts", "--silent"], cwd=d, env=env, capture_output=True, text=True)
                if r.returncode != 0:
                    raise SystemExit(f"{src}: install {' '.join(a)} failed:\n{r.stderr[-800:]}")
            install()
            fresh = tree(d)
            lock = open(os.path.join(d, "bnpm-lock.json")).read()
            shutil.rmtree(os.path.join(d, "node_modules"))
            install("--frozen-lockfile")
            frozen = tree(d)
            shutil.rmtree(os.path.join(d, "node_modules"))
            install()
            plain = tree(d)
            same_lock = open(os.path.join(d, "bnpm-lock.json")).read() == lock
            ok = fresh == frozen == plain and same_lock
            bad += not ok
            print(f"{'ok  ' if ok else 'FAIL'} {src}: {len(fresh)} entries; frozen differs in {len(fresh ^ frozen)}, reinstall in {len(fresh ^ plain)}; lockfile {'unchanged' if same_lock else 'CHANGED'}", flush=True)
            if not ok:
                for line in sorted(fresh ^ frozen)[:4]:
                    print("     ", line)
    finally:
        shutil.rmtree(work, ignore_errors=True)
    sys.exit(1 if bad else 0)

main()
