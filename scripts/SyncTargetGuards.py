import pathlib
import re
import sys
from collections import deque

ROOT = pathlib.Path(__file__).resolve().parent.parent

CORE_ENTRIES = (
    "include/raze/vx/Simd.h",
    "include/raze/vx/DynamicSimd.h",
    "include/raze/vx/Algorithm.h",
    "include/raze/vx/EvalExpr.h",
    "src/raze/algorithm/UncheckedAlgorithms.h",
    "src/raze/algorithm/RangesSize.h",
    "src/raze/algorithm/EqualTo.h",
)

SCAN_ROOTS = ("src/raze", "include/raze", "include")
TARGET_DIRS = ("meta", "options", "math", "vx", "algorithm")

SKIP_NAMES = {
    "ForEachTarget.h",
    "TargetDispatchCore.h",
    "AutoMultiTarget.h",
    "ResetTargetGuards.h",
    "RazeNamespace.h",
    "Types.h",
    "Expr.h",
    "CompressTables.h",
}

INCLUDE_RX = re.compile(r'^[ \t]*#[ \t]*include[ \t]*[<"]([^>"]+)[>"]', re.M)
PRAGMA_ONCE_RX = re.compile(r"^[ \t]*#[ \t]*pragma[ \t]+once[^\n]*\n?", re.M)

SIMPLE_TOP_RX = re.compile(
    r"^\s*#ifndef\s+(RAZE_GUARD_[A-Za-z0-9_]+)\s*\n#\s*define\s+\1[^\n]*\n?",
    re.S,
)
SIMPLE_BOT_RX = re.compile(r"\n?#endif[^\n]*\s*$", re.S)

DUAL_TOP_RX = re.compile(
    r"^\s*(?:#if\s+!defined\(RAZE_PASS_[A-Za-z0-9_]+\)\s*\n#\s*define\s+RAZE_PASS_[A-Za-z0-9_]+\s+0\s*\n#endif\s*\n\s*)?"
    r"#if\s+defined\(RAZE_TARGET_NAMESPACE\).*?"
    r"#if\s+__(?:RAZE_HDR_ENTER|RAZE_CONFIG_ENTER)__\s*\n"
    r"#\s*undef\s+__(?:RAZE_HDR_ENTER|RAZE_CONFIG_ENTER)__\s*\n?",
    re.S,
)
DUAL_BOT_RX = re.compile(
    r"\n?#else\s*\n#\s*undef\s+__(?:RAZE_HDR_ENTER|RAZE_CONFIG_ENTER)__\s*\n#endif[^\n]*\s*$",
    re.S,
)

DUAL_HEAD_TPL = """\
#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_{u}_)
#    define RAZE_P10_{u}_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_{u}_)
#    define RAZE_P20_{u}_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_{u}_)
#    define RAZE_P30_{u}_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_{u}_)
#    define RAZE_P40_{u}_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_{u}_)
#    define RAZE_P50_{u}_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_{u}_)
#  define RAZE_GUARD_{u}_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__
"""

DUAL_TAIL = "\n#else\n#  undef __RAZE_HDR_ENTER__\n#endif\n"


def make_uid(rel_posix: str) -> str:
    return re.sub(r"[^A-Za-z0-9]", "_", rel_posix).upper()


def is_target_file(rp: pathlib.Path) -> bool:
    try:
        rel = rp.relative_to(ROOT).as_posix()
    except ValueError:
        return False
    if rp.name in SKIP_NAMES:
        return False
    parts = pathlib.PurePosixPath(rel).parts
    if len(parts) < 2:
        return False
    if parts[0] == "src" and len(parts) >= 3 and parts[1] == "raze":
        return parts[2] in TARGET_DIRS
    if parts[0] == "include":
        if len(parts) >= 3 and parts[1] == "raze":
            return parts[2] in TARGET_DIRS
        return parts[1] in TARGET_DIRS
    return False


def resolve_include(inc: str) -> pathlib.Path | None:
    for base in (ROOT, ROOT / "include"):
        cand = (base / inc).resolve()
        if cand.is_file():
            return cand
    return None


def compute_core_closure() -> set[pathlib.Path]:
    closure: set[pathlib.Path] = set()
    q: deque[pathlib.Path] = deque()
    for entry in CORE_ENTRIES:
        p = (ROOT / entry).resolve()
        if p.is_file() and p not in closure:
            closure.add(p)
            q.append(p)

    while q:
        cur = q.popleft()
        text = cur.read_text(encoding="utf-8-sig")
        for m in INCLUDE_RX.finditer(text):
            nxt = resolve_include(m.group(1))
            if nxt is not None and nxt not in closure:
                closure.add(nxt)
                q.append(nxt)

    return {p for p in closure if is_target_file(p)}


def strip_guard(text: str) -> tuple[str, str]:
    if DUAL_TOP_RX.search(text) and DUAL_BOT_RX.search(text):
        body = DUAL_TOP_RX.sub("", text, count=1)
        body = DUAL_BOT_RX.sub("", body, count=1)
        return body, "dual"
    if SIMPLE_TOP_RX.search(text) and SIMPLE_BOT_RX.search(text):
        body = SIMPLE_TOP_RX.sub("", text, count=1)
        body = SIMPLE_BOT_RX.sub("", body, count=1)
        return body, "simple"
    if PRAGMA_ONCE_RX.search(text):
        body = PRAGMA_ONCE_RX.sub("", text, count=1)
        return body, "pragma"
    return text, "none"


def main() -> int:
    core_closure = compute_core_closure()

    all_files = sorted({
        p.resolve()
        for r in SCAN_ROOTS
        for d in TARGET_DIRS
        if (ROOT / r / d).is_dir()
        for p in (ROOT / r / d).rglob("*")
        if p.is_file() and p.suffix in {".h", ".hpp"} and is_target_file(p.resolve())
    })

    guards: list[str] = []
    unrecognized_core: list[str] = []
    changed = 0

    for rp in all_files:
        rel = rp.relative_to(ROOT).as_posix()
        uid = make_uid(rel)
        guard = f"RAZE_GUARD_{uid}_"
        text = rp.read_text(encoding="utf-8-sig")

        if rp in core_closure:
            body, kind = strip_guard(text)
            if kind == "none":
                if text.strip():  
                    unrecognized_core.append(rel)
                continue
            guards.append(guard)
            new_text = f"#ifndef {guard}\n#define {guard}\n" + body.lstrip("\n").rstrip() + "\n#endif\n"
            if new_text != text:
                rp.write_text(new_text, encoding="utf-8")
                changed += 1
        else:
            if "RAZE_P10_" in text:
                continue
            body, kind = strip_guard(text)
            if kind == "none":
                continue
            new_text = DUAL_HEAD_TPL.format(u=uid) + body.lstrip("\n").rstrip() + DUAL_TAIL
            if new_text != text:
                rp.write_text(new_text, encoding="utf-8")
                changed += 1

    out_path = ROOT / "src/raze/arch/ResetTargetGuards.h"
    new_reset = "// Auto-generated by scripts/sync_target_guards.py. Do not edit manually.\n" + "".join(
        f"#undef {g}\n" for g in sorted(set(guards))
    )
    if not out_path.exists() or out_path.read_text(encoding="utf-8") != new_reset:
        out_path.write_text(new_reset, encoding="utf-8")

    print(f"[raze] Core guards: {len(set(guards))}, updated files: {changed}, unrecognized core: {len(unrecognized_core)}")
    for u in unrecognized_core:
        print(f"  [WARN] Unrecognized core file: {u}")

    return 0


if __name__ == "__main__":
    sys.exit(main())