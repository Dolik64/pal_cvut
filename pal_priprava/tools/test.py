#!/usr/bin/env python3
"""Prelozi samostatna C++ reseni a porovna jejich vystupy s priklady ze zadani."""
import argparse
import json
import os
from pathlib import Path
import subprocess
import time

ROOT = Path(__file__).resolve().parents[1]

def compile_solution(slug, sanitize=False):
    build = ROOT / "build"
    build.mkdir(exist_ok=True)
    target = build / (slug + ("_sanitize" if sanitize else ""))
    flags = ["-std=c++17", "-Wall", "-Wextra", "-Wshadow"]
    flags += ["-O1", "-g", "-fsanitize=address,undefined", "-fno-omit-frame-pointer", "-fno-pie", "-no-pie"] if sanitize else ["-O2"]
    subprocess.run([os.environ.get("CXX", "g++"), *flags, str(ROOT / "reseni" / f"{slug}.cpp"), "-o", str(target)], check=True)
    return target

def run(executable, data, timeout=10):
    env = os.environ.copy()
    if str(executable).endswith('_sanitize'):
        # LSan nefunguje pod ptrace v tomto sandboxu. ASan a UBSan zustavaji aktivni.
        env['ASAN_OPTIONS'] = env.get('ASAN_OPTIONS', '') + ':detect_leaks=0'
        env['UBSAN_OPTIONS'] = env.get('UBSAN_OPTIONS', '') + ':halt_on_error=1'
    result = subprocess.run([str(executable)], input=data, text=True, capture_output=True, timeout=timeout, env=env)
    if result.returncode:
        raise RuntimeError(f"Navratovy kod {result.returncode}: {result.stderr}")
    return result.stdout

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("task", nargs="?", help="ID ulohy, napriklad minibus; bez ID testuje vsechna reseni")
    parser.add_argument("--sanitize", action="store_true")
    args = parser.parse_args()
    slugs = [p.stem for p in sorted((ROOT / "reseni").glob("*.cpp"))]
    if args.task:
        if args.task not in slugs: parser.error("Nezname reseni: " + args.task)
        slugs = [args.task]
    report = []
    for slug in slugs:
        exe = compile_solution(slug, args.sanitize)
        samples = sorted((ROOT / "tests" / slug).glob("sample*.in"))
        assert samples, "Chybi priklady pro " + slug
        started = time.perf_counter()
        for sample in samples:
            expected = sample.with_suffix(".out").read_text()
            actual = run(exe, sample.read_text())
            if actual.split() != expected.split():
                raise AssertionError(f"{slug}/{sample.name}\nOcekavano: {expected}\nVysledek: {actual}")
        print(f"OK {slug}: {len(samples)} priklady")
        report.append(dict(task=slug, samples=len(samples), elapsed_seconds=round(time.perf_counter()-started, 3)))
    path = ROOT / "build" / ("samples_sanitize.json" if args.sanitize else "samples.json")
    path.write_text(json.dumps(report, indent=2) + "\n")
    print(f"CELKEM: {sum(x['samples'] for x in report)} testu, {len(report)} programu")

if __name__ == "__main__":
    main()
