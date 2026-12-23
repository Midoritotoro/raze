import pathlib
import re
import sys
from collections import deque

ROOT = pathlib.Path(__file__).resolve().parent.parent

CORE_ENTRIES = (
    "include/raze/vx/Simd.h",
    "include/raze/vx/DynamicSimd.h",
    "include/raze/vx/Algorithm.h",
    "include/raze/meta/EvalExpr.h",
)

SCAN_ROOTS = ("src/raze", "include/raze", "include")
TARGET_DIRS = ("meta", "options", "math", "vx", "algorithm")

SKIP_NAMES = {
    "ForEachTarget.h",
    "TargetDispatchCore.h",
    "AutoMultiTarget.h",
    "ResetTargetGuards.h",
    "CoreAlgorithmIncludes.h",
    "RazeNamespace.h",
    "Types.h",
    "Expr.h",
    "CompressTables.h",
    "OptionKeys.h",
    "ReduceParallel.h",
}

SKIP_DIR_PREFIXES = (
    "src/raze/meta/expr/ast/",
)

SKIP_REL_PATHS = {

}

INCLUDE_RX = re.compile(r'^[ \t]*#[ \t]*include[ \t]*[<"]([^>"]+)[>"]', re.M)
PRAGMA_ONCE_RX = re.compile(r"^[ \t]*#[ \t]*pragma[ \t]+once[^\n]*\n?", re.M)
LEADING_COMMENTS_RX = re.compile(r"^(?:[ \t]*//[^\n]*\n|[ \t]*/\*.*?\*/[ \t]*\n|[ \t]*\n)*", re.S)

MT_TAIL_RX = re.compile(
    r"\n(#if\s+(?:RAZE_AUTO_MULTITARGET_ENABLED|!defined\(raze_cpp_msvc_only\)).*?AutoMultiTarget\.h.*)\Z",
    re.S,
)

SIMPLE_TOP_RX = re.compile(
    r"^\s*#ifndef\s+(RAZE_GUARD_[A-Za-z0-9_]+)\s*\n#\s*define\s+\1[^\n]*\n?",
    re.S,
)
SIMPLE_BOT_RX = re.compile(r"\n?#endif[^\n]*\s*$", re.S)

SHORT_ALGO_TOP_RX = re.compile(
    r"^\s*#if\s+\(!defined\(__RAZE_IN_FOREACH_PASS\)\s*&&\s*!defined\((RAZE_GUARD_[A-Za-z0-9_]+)\)\)\s*\|\|\s*\\\s*\n"
    r"\s*\(\s*defined\(__RAZE_IN_FOREACH_PASS\)\s*&&\s*!defined\((RAZE_MT_[A-Za-z0-9_]+)\)\)\s*\n"
    r"(?:#\s*if\s+!defined\(__RAZE_IN_FOREACH_PASS\)\s*\n#\s*define\s+\1[^\n]*\n#\s*endif[^\n]*\n?|#\s*define\s+\1[^\n]*\n?)",
    re.S,
)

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


def make_uid(rel_posix: str) -> str:
    return re.sub(r"[^A-Za-z0-9]", "_", rel_posix).upper()


def is_target_file(rp: pathlib.Path) -> bool:
    try:
        rel = rp.relative_to(ROOT).as_posix()
    except ValueError:
        return False
    if rel in SKIP_REL_PATHS or rp.name in SKIP_NAMES or any(rel.startswith(p) for p in SKIP_DIR_PREFIXES):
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


def collect_src_algorithm_headers() -> list[pathlib.Path]:
    algo_dir = ROOT / "src/raze/algorithm"
    if not algo_dir.is_dir():
        return []
    return sorted({
        p.resolve()
        for p in algo_dir.rglob("*")
        if p.is_file() and p.suffix in {".h", ".hpp"} and is_target_file(p.resolve())
    })


def compute_core_closure(src_algo_headers: list[pathlib.Path]) -> set[pathlib.Path]:
    closure: set[pathlib.Path] = set()
    q: deque[pathlib.Path] = deque()

    seed = [ROOT / e for e in CORE_ENTRIES] + src_algo_headers
    for p in seed:
        rp = p.resolve()
        if rp.is_file() and rp not in closure:
            closure.add(rp)
            q.append(rp)

    while q:
        cur = q.popleft()
        text = cur.read_text(encoding="utf-8-sig")
        for m in INCLUDE_RX.finditer(text):
            nxt = resolve_include(m.group(1))
            if nxt is not None and nxt not in closure:
                closure.add(nxt)
                q.append(nxt)

    return {p for p in closure if is_target_file(p)}


def strip_guard(text: str) -> tuple[str, str, str]:
    m = LEADING_COMMENTS_RX.match(text)
    prefix = m.group(0) if m else ""
    rest = text[len(prefix):]

    if DUAL_TOP_RX.search(rest) and DUAL_BOT_RX.search(rest):
        body = DUAL_TOP_RX.sub("", rest, count=1)
        body = DUAL_BOT_RX.sub("", body, count=1)
        return prefix, body, "dual"
    if SHORT_ALGO_TOP_RX.search(rest) and SIMPLE_BOT_RX.search(rest):
        body = SHORT_ALGO_TOP_RX.sub("", rest, count=1)
        body = SIMPLE_BOT_RX.sub("", body, count=1)
        return prefix, body, "short_algo"
    if SIMPLE_TOP_RX.search(rest) and SIMPLE_BOT_RX.search(rest):
        body = SIMPLE_TOP_RX.sub("", rest, count=1)
        body = SIMPLE_BOT_RX.sub("", body, count=1)
        return prefix, body, "simple"
    if PRAGMA_ONCE_RX.search(rest):
        body = PRAGMA_ONCE_RX.sub("", rest, count=1)
        return prefix, body, "pragma"
    return "", text, "none"


def fix_mt_tail_define_order(mt_tail: str) -> tuple[str, str | None]:
    m = re.search(r"#\s*if\b[^\n]*!defined\((RAZE_MT_[A-Za-z0-9_]+)\)", mt_tail)
    if not m:
        return mt_tail, None
    mt_macro = m.group(1)

    def_rx = re.compile(rf"^[ \t]*#[ \t]*define[ \t]+{re.escape(mt_macro)}\b[^\n]*\n?", re.M)
    inc_rx = re.compile(r"(^[ \t]*#([ \t]*)include[ \t]*<src/raze/arch/AutoMultiTarget\.h>[^\n]*\n)", re.M)

    if def_rx.search(mt_tail):
        inc_m = inc_rx.search(mt_tail)
        if inc_m:
            after_hash = inc_m.group(2)
            mt_tail_no_def = def_rx.sub("", mt_tail, count=1)
            mt_tail = inc_rx.sub(rf"\1#{after_hash}define {mt_macro} 1\n", mt_tail_no_def, count=1)

    return mt_tail, mt_macro


def write_if_changed(path: pathlib.Path, content: str) -> bool:
    if path.exists() and path.read_text(encoding="utf-8") == content:
        return False
    path.write_text(content, encoding="utf-8")
    return True


def main() -> int:
    src_algo_headers = collect_src_algorithm_headers()
    core_closure = compute_core_closure(src_algo_headers)

    core_algo_inc_path = ROOT / "src/raze/arch/CoreAlgorithmIncludes.h"
    core_algo_content = "// Auto-generated by scripts/SyncTargetGuards.py. Do not edit manually.\n" + "".join(
        f"#include <{p.relative_to(ROOT).as_posix()}>\n" for p in src_algo_headers
    )
    if write_if_changed(core_algo_inc_path, core_algo_content):
        print(f"[raze] Updated CoreAlgorithmIncludes.h ({len(src_algo_headers)} headers).")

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
            prefix, body, kind = strip_guard(text)
            if kind == "none":
                if text.strip():
                    unrecognized_core.append(rel)
                continue
            guards.append(guard)
            new_text = prefix + f"#ifndef {guard}\n#define {guard}\n" + body.lstrip("\n").rstrip() + "\n#endif\n"
            if new_text != text:
                rp.write_text(new_text, encoding="utf-8")
                changed += 1
        else:
            mt_match = MT_TAIL_RX.search(text)
            if mt_match:
                main_part = text[:mt_match.start()]
                mt_tail, mt_macro = fix_mt_tail_define_order(mt_match.group(1))
                prefix, body, kind = strip_guard(main_part)
                if kind == "none" or mt_macro is None:
                    continue
                new_main = (
                    prefix
                    + f"#if (!defined(__RAZE_IN_FOREACH_PASS) && !defined({guard})) || \\\n"
                    f"    ( defined(__RAZE_IN_FOREACH_PASS) && !defined({mt_macro}))\n"
                    f"#if !defined(__RAZE_IN_FOREACH_PASS)\n"
                    f"#  define {guard} 1\n"
                    f"#endif\n"
                    + body.lstrip("\n").rstrip()
                    + "\n#endif\n"
                )
                new_text = new_main + "\n" + mt_tail.rstrip() + "\n"
            else:
                prefix, body, kind = strip_guard(text)
                if kind == "none":
                    continue
                new_text = prefix + f"#ifndef {guard}\n#define {guard}\n" + body.lstrip("\n").rstrip() + "\n#endif\n"

            if new_text != text:
                rp.write_text(new_text, encoding="utf-8")
                changed += 1

    reset_path = ROOT / "src/raze/arch/ResetTargetGuards.h"
    common_guards: list[str] = []
    arch_buckets: dict[str, list[str]] = {
        "x86": [],
        "arm": [],
        "ppc": [],
        "riscv": [],
        "wasm": [],
    }
    for g in sorted(set(guards)):
        if "_HW_X86_" in g:
            arch_buckets["x86"].append(g)
        elif "_HW_ARM_" in g:
            arch_buckets["arm"].append(g)
        elif "_HW_PPC_" in g:
            arch_buckets["ppc"].append(g)
        elif "_HW_RISCV_" in g:
            arch_buckets["riscv"].append(g)
        elif "_HW_WASM_" in g:
            arch_buckets["wasm"].append(g)
        else:
            common_guards.append(g)

    arch_conds = {
        "x86": "defined(raze_processor_x86)",
        "arm": "defined(raze_processor_arm) || defined(raze_processor_arm_64)",
        "ppc": "defined(raze_processor_power)",
        "riscv": "defined(raze_processor_riscv)",
        "wasm": "defined(raze_processor_wasm)",
    }
    reset_lines = ["// Auto-generated by scripts/SyncTargetGuards.py. Do not edit manually.\n"]
    reset_lines.extend(f"#undef {g}\n" for g in common_guards)
    for arch, cond in arch_conds.items():
        if arch_buckets[arch]:
            reset_lines.append(f"#if {cond}\n")
            reset_lines.extend(f"#undef {g}\n" for g in arch_buckets[arch])
            reset_lines.append("#endif\n")
    new_reset = "".join(reset_lines)
    if write_if_changed(reset_path, new_reset):
        print(f"[raze] Updated ResetTargetGuards.h ({len(set(guards))} core guards, {len(common_guards)} common).")

    print(f"[raze] Sync complete: {changed} files updated, unrecognized core: {len(unrecognized_core)}.")
    for u in unrecognized_core:
        print(f"  [WARN] Unrecognized core file: {u}")

    return 0


if __name__ == "__main__":
    sys.exit(main())