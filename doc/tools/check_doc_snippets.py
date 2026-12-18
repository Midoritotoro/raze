#!/usr/bin/env python3
"""Extract, compile, and optionally run standalone C++23 examples from RAZE docs."""

from __future__ import annotations

import argparse
import concurrent.futures
import glob
import os
import re
import shutil
import subprocess
import sys
import tempfile
from dataclasses import dataclass
from pathlib import Path


@dataclass(frozen=True)
class Snippet:
    source_path: Path
    start_line: int
    index_in_file: int
    code: str


FENCE_RE = re.compile(r"```cpp[ \t]*\r?\n(.*?)```", re.S)


def clean_comment_line(line: str, strip_doxygen_prefix: bool) -> str:
    if not strip_doxygen_prefix:
        return line
    stripped = re.sub(r"^[ \t]*\* ?", "", line)
    stripped = re.sub(r"^[ \t]*/// ?", "", stripped)
    return stripped


def extract_snippets(root: Path, include_headers: bool) -> list[Snippet]:
    paths: list[Path] = []
    for candidate in [root / "README.md", root / "doc" / "index.md"]:
        if candidate.is_file():
            paths.append(candidate)
    paths.extend(sorted(Path(p) for p in glob.glob(str(root / "doc" / "*.dox"))))

    if include_headers:
        for tree in ("include", "src"):
            paths.extend(sorted(Path(p) for p in glob.glob(str(root / tree / "**" / "*.h"), recursive=True)))

    snippets: list[Snippet] = []
    for path in paths:
        text = path.read_text(encoding="utf-8", errors="ignore")
        strip_prefix = path.suffix in {".dox", ".h", ".hpp"}
        idx = 0
        for match in FENCE_RE.finditer(text):
            raw_body = match.group(1)
            lines = [clean_comment_line(ln, strip_prefix) for ln in raw_body.splitlines()]
            code = "\n".join(lines).strip() + "\n"
            if "int main" not in code:
                continue
            idx += 1
            start_line = text[: match.start()].count("\n") + 1
            snippets.append(Snippet(path.relative_to(root), start_line, idx, code))
    return snippets


def detect_compiler(explicit: str | None) -> str:
    if explicit:
        return explicit
    for candidate in ("g++", "clang++", "g++-14", "clang++-18"):
        found = shutil.which(candidate)
        if found:
            return found
    raise RuntimeError("No C++ compiler found; pass --cxx explicitly.")


def test_snippet(
    snippet: Snippet,
    idx: int,
    root: Path,
    tmpdir: Path,
    cxx: str,
    run_bin: bool,
) -> tuple[bool, Snippet, str]:
    src_file = tmpdir / f"snippet_{idx}.cpp"
    exe_suffix = ".exe" if os.name == "nt" else ""
    bin_file = tmpdir / f"snippet_{idx}{exe_suffix}"
    src_file.write_text(snippet.code, encoding="utf-8")

    cmd = [
        cxx,
        "-std=c++23",
        "-O2",
        "-DRAZE_NO_AUTO_MULTITARGET",
        f"-I{root}",
        f"-I{root / 'include'}",
        f"-I{root / 'src'}",
        str(src_file),
        "-o",
        str(bin_file),
    ]
    comp = subprocess.run(cmd, capture_output=True, text=True)
    if comp.returncode != 0:
        detail = (comp.stderr or comp.stdout).strip()
        return False, snippet, f"compile failed:\n{detail}"

    if run_bin:
        run_res = subprocess.run([str(bin_file)], capture_output=True, text=True)
        if run_res.returncode != 0:
            detail = (run_res.stderr or run_res.stdout).strip()
            return False, snippet, f"runtime exit {run_res.returncode}:\n{detail}"

    return True, snippet, "ok"


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--cxx", default=None, help="C++ compiler executable")
    parser.add_argument("--run", action="store_true", help="Execute compiled binaries")
    parser.add_argument("--include-headers", action="store_true", help="Also test examples inside include/ and src/ headers")
    parser.add_argument("--jobs", type=int, default=min(8, os.cpu_count() or 4), help="Parallel compile workers")
    args = parser.parse_args()

    root = Path(__file__).resolve().parents[2]
    cxx = detect_compiler(args.cxx)
    snippets = extract_snippets(root, args.include_headers)
    if not snippets:
        print("No C++ snippets with int main() found.", file=sys.stderr)
        return 1

    print(f"Checking {len(snippets)} documentation snippets with {cxx} (run={args.run})...")
    failures: list[tuple[Snippet, str]] = []

    with tempfile.TemporaryDirectory(prefix="raze_doc_snippets_") as tmp:
        tmpdir = Path(tmp)
        with concurrent.futures.ThreadPoolExecutor(max_workers=args.jobs) as pool:
            futures = [
                pool.submit(test_snippet, snip, i, root, tmpdir, cxx, args.run)
                for i, snip in enumerate(snippets)
            ]
            for fut in concurrent.futures.as_completed(futures):
                ok, snip, msg = fut.result()
                loc = f"{snip.source_path.as_posix()}:{snip.start_line}"
                if ok:
                    print(f"  [PASS] {loc} (#{snip.index_in_file})")
                else:
                    print(f"  [FAIL] {loc} (#{snip.index_in_file})")
                    failures.append((snip, msg))

    if failures:
        print("\n--- Failure Details ---", file=sys.stderr)
        for snip, msg in failures:
            print(f"\n[{snip.source_path.as_posix()}:{snip.start_line}]\n{msg}", file=sys.stderr)
        return 1

    print(f"All {len(snippets)} snippets passed.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

