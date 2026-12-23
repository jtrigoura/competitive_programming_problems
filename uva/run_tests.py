"""Compile every solution and compare its output with test.out.

Usage: python run_tests.py [c|cpp|java] [problem id ...]
"""
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent
LANGS = ["c", "cpp", "java"]


def run(lang, folder):
    with tempfile.TemporaryDirectory() as tmp:
        if lang == "c":
            build = ["gcc", "-std=c11", "-O2", "-o", f"{tmp}/main", str(folder / "main.c"), "-lm"]
            command = [f"{tmp}/main"]
        elif lang == "cpp":
            build = ["g++", "-std=c++17", "-O2", "-o", f"{tmp}/main", str(folder / "main.cpp")]
            command = [f"{tmp}/main"]
        else:
            build = ["javac", "-d", tmp, str(folder / "Main.java")]
            command = ["java", "-cp", tmp, "Main"]
        if subprocess.run(build, capture_output=True).returncode != 0:
            return "does not compile"
        with open(folder / "test.in") as stdin:
            result = subprocess.run(command, stdin=stdin, capture_output=True, text=True, timeout=20)
        if result.returncode != 0:
            return "runtime error"
        return "ok" if result.stdout == (folder / "test.out").read_text() else "wrong answer"


def main():
    args = sys.argv[1:]
    langs = [a for a in args if a in LANGS] or LANGS
    ids = {a for a in args if a.isdigit()}
    folders = [f.parent for f in sorted(ROOT.glob("*/*/test.in"))]
    jobs = [(lang, f) for lang in langs for f in folders if not ids or f.name.split("-")[0] in ids]
    with ThreadPoolExecutor(4) as pool:
        results = list(pool.map(lambda job: run(*job), jobs))
    for (lang, folder), result in zip(jobs, results):
        if result != "ok":
            print(f"{lang:4} {folder.relative_to(ROOT).as_posix()}: {result}")
    passed = results.count("ok")
    print(f"{passed}/{len(jobs)} passed")
    sys.exit(passed != len(jobs))


if __name__ == "__main__":
    main()
