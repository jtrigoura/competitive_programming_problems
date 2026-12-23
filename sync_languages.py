"""Copy the solutions in uva, leetcode and codeforces into the c, cpp and java folders.

The platform folders are the originals. Edit a solution there, then run this script.

Usage: python sync_languages.py [--check]
"""
import re
import shutil
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent
PLATFORMS = {"uva": "UVa", "leetcode": "LeetCode", "codeforces": "Codeforces"}
LANGUAGES = {
    "c": ("C", {".c", ".h"}, "The files directly in this folder are separate solutions with their own tests."),
    "cpp": ("C++", {".cpp", ".hpp"}, ""),
    "java": ("Java", {".java"}, "The [`src`](src) folder has separate solutions written as reusable methods, with their own tests."),
}


def solutions(platform, extensions):
    for path in sorted((ROOT / platform).rglob("*")):
        if path.suffix in extensions and path.stem.lower() != "tests":
            yield path.relative_to(ROOT)


def index(name, extensions, note, files):
    """Build the language README from the problem tables in the main one."""
    lines = [f"# {name} solutions", "", "Every UVa, LeetCode and Codeforces solution in this repository, in " + name + "."]
    if note:
        lines += ["", note]
    lines += ["", "These are copies of the files in the platform folders, made by `sync_languages.py`."]
    heading = None
    for line in (ROOT / "README.md").read_text(encoding="utf-8").splitlines():
        if line.startswith("#"):
            heading = line.lstrip("# ")
        match = re.match(r"\| \[(.+?)\]\(((uva|leetcode|codeforces)/[^)]+)\)", line)
        if not match:
            continue
        title, target, platform = match.groups()
        stem = Path(target).with_suffix("") if platform != "uva" else None
        path = next(f for f in files if (f.parent == Path(target) if stem is None else f.with_suffix("") == stem))
        section = PLATFORMS[platform] + (f": {heading.lower()}" if platform == "uva" else "")
        if f"## {section}" not in lines:
            lines += ["", f"## {section}", ""]
        lines.append(f"- [{title}]({path.as_posix()})")
    return "\n".join(lines) + "\n"


def main():
    wanted = {}
    for folder, (name, extensions, note) in LANGUAGES.items():
        files = [f for platform in PLATFORMS for f in solutions(platform, extensions)]
        for f in files:
            wanted[Path(folder) / f] = (ROOT / f).read_text(encoding="utf-8")
        wanted[Path(folder) / "README.md"] = index(name, extensions, note, files)

    if "--check" in sys.argv:
        stale = [p for p, text in wanted.items()
                 if not (ROOT / p).exists() or (ROOT / p).read_text(encoding="utf-8") != text]
        for folder in LANGUAGES:
            for platform in PLATFORMS:
                stale += [p.relative_to(ROOT) for p in (ROOT / folder / platform).rglob("*")
                          if p.is_file() and p.relative_to(ROOT) not in wanted]
        for path in stale:
            print(f"out of date: {path.as_posix()}")
        sys.exit(bool(stale))

    for folder in LANGUAGES:
        for platform in PLATFORMS:
            shutil.rmtree(ROOT / folder / platform, ignore_errors=True)
    for path, text in wanted.items():
        (ROOT / path).parent.mkdir(parents=True, exist_ok=True)
        (ROOT / path).write_text(text, encoding="utf-8", newline="\n")
    print(f"{len(wanted)} files written")


if __name__ == "__main__":
    main()
