#!/usr/bin/env python3
"""Find functions that are still assembly but have a twin in C elsewhere.

DH1, DH2 and DH3 share a lot of code. When a function that is still
INCLUDE_ASM (untried, or NON_MATCHING) has the same body as a function that is
already C in any EXE, its C is a ready-made draft: copy it and rename the
callees and globals.

How bodies are compared: each instruction from the splat asm is reduced to its
mnemonic and operands, with every symbol replaced by a placeholder and every
branch label by its offset from the function start. Two functions are "exact"
twins when those sequences are equal; then the symbol operands line up one to
one, and the rename list (theirs -> ours) is printed. Otherwise they are "near"
twins when difflib's similarity is at least --near (default 0.90). DH1 is
assembled with ASPSX 2.34 and DH2/DH3 with 2.21, and the same global can be
$gp-relative in one EXE and not in another, so true twins can land in "near".

Usage (WSL or Windows, from the repo root):
    python3 tools/twins.py              # summary; full list in build/twins.txt
    python3 tools/twins.py --near 0.8   # looser near-twin threshold
    python3 tools/twins.py --psyq       # include the PsyQ segments

Status of a function: C (written in C, matching), NM (C under NON_MATCHING),
ASM (untried INCLUDE_ASM), HAND (hand-written asm in src/<exe>/asm/),
OTHER (another compiler's asm in src/<exe>/lib/, with C kept for the port).
An OTHER twin means: give ours the same treatment (asm in src/<exe>/lib/,
C under NON_MATCHING). Twins among the still-asm functions themselves are
listed too: match one, and the others follow.
"""
import argparse
import collections
import difflib
import glob
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
EXES = ("dh1", "dh2", "dh3")
INSN = re.compile(r"^\s*/\* [0-9A-F]+ ([0-9A-F]{8}) [0-9A-F]{8} \*/\s+(\S+)\s*(.*)$")
LABEL = re.compile(r"\.L([0-9A-F]{8})")
SYM = re.compile(r"(?<![$.%\w])([A-Za-z_]\w*)")
INC = re.compile(r'INCLUDE_ASM\("([^"]+)", (\w+)\);')


def parse_asm(path):
    start, toks, syms = None, [], []
    for line in open(path):
        m = INSN.match(line)
        if not m:
            continue
        addr = int(m.group(1), 16)
        if start is None:
            start = addr
        ops = LABEL.sub(lambda l: f".L+{int(l.group(1), 16) - start:X}", m.group(3))
        syms += SYM.findall(ops)
        toks.append(m.group(2) + " " + SYM.sub("S", ops))
    return start, toks, syms


def statuses(exe):
    st = {}
    for c in glob.glob(os.path.join(ROOT, "src", exe, "*.c")):
        prev = ""
        for line in open(c):
            m = INC.search(line)
            if m:
                if m.group(1).startswith("src/"):
                    st[m.group(2)] = "OTHER"  # another compiler's bytes; the C is for the port
                else:
                    st[m.group(2)] = "NM" if prev.startswith("#ifndef NON_MATCHING") else "ASM"
            if line.strip():
                prev = line
    for s in glob.glob(os.path.join(ROOT, "src", exe, "asm", "*.s")):
        st[os.path.splitext(os.path.basename(s))[0]] = "HAND"
    return st


def c_location(exe, name):
    pat = re.compile(r"^[A-Za-z_][\w\s\*]*\b" + re.escape(name) + r"\s*\([^;]*$")
    for c in sorted(glob.glob(os.path.join(ROOT, "src", exe, "*.c"))):
        for i, line in enumerate(open(c), 1):
            if pat.match(line):
                return f"{os.path.relpath(c, ROOT)}:{i}".replace(os.sep, "/")
    return f"src/{exe}/?"


def load(psyq):
    funcs = []
    for exe in EXES:
        st = statuses(exe)
        for path in glob.glob(os.path.join(ROOT, "asm", exe, "nonmatchings", "*", "*.s")):
            seg = os.path.basename(os.path.dirname(path))
            if seg == "psyq" and not psyq:
                continue
            name = os.path.splitext(os.path.basename(path))[0]
            start, toks, syms = parse_asm(path)
            if not toks:
                continue  # rodata
            funcs.append({"exe": exe, "seg": seg, "name": name, "addr": start,
                          "status": st.get(name, "C"), "toks": toks, "syms": syms})
    return funcs


def renames(src, dst):
    pairs = collections.OrderedDict()
    for a, b in zip(src["syms"], dst["syms"]):
        if a != b:
            pairs.setdefault(a, b)
    return pairs


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--near", type=float, default=0.90)
    ap.add_argument("--psyq", action="store_true")
    ap.add_argument("--min", type=int, default=4, help="skip functions shorter than this")
    args = ap.parse_args()

    funcs = [f for f in load(args.psyq) if len(f["toks"]) >= args.min]
    sources = [f for f in funcs if f["status"] in ("C", "OTHER")]
    targets = [f for f in funcs if f["status"] in ("ASM", "NM")]
    by_body = collections.defaultdict(list)
    for f in sources:
        by_body[tuple(f["toks"])].append(f)
    by_len = collections.defaultdict(list)
    for f in sources:
        by_len[len(f["toks"])].append(f)

    exact, near = [], []
    for t in targets:
        hit = by_body.get(tuple(t["toks"]))
        if hit:
            exact.append((t, min(hit, key=lambda s: s["status"] != "C")))
            continue
        n, best, best_r = len(t["toks"]), None, args.near
        for L in range(int(n * 0.9), int(n / 0.9) + 1):
            for s in by_len.get(L, ()):
                sm = difflib.SequenceMatcher(None, s["toks"], t["toks"], autojunk=False)
                if sm.real_quick_ratio() < best_r or sm.quick_ratio() < best_r:
                    continue
                r = sm.ratio()
                if r >= best_r:
                    best, best_r = s, r
        if best:
            near.append((t, best, best_r))

    same = collections.defaultdict(list)
    for t in targets:
        same[tuple(t["toks"])].append(t)
    groups = sorted((g for g in same.values() if len({x["exe"] for x in g}) > 1),
                    key=lambda g: -len(g[0]["toks"]))
    grouped = {(x["exe"], x["name"]) for g in groups for x in g}

    out = os.path.join(ROOT, "build", "twins.txt")
    os.makedirs(os.path.dirname(out), exist_ok=True)
    with open(out, "w") as f:
        f.write("# exact twins: copy the C, apply the renames (theirs -> ours)\n")
        for t, s in sorted(exact, key=lambda p: (p[0]["exe"], p[0]["status"], p[0]["name"])):
            f.write(f"{t['exe']} {t['status']:3} {t['name']} ({len(t['toks'])}) <= "
                    f"{s['exe']} {s['status']} {s['name']} at {c_location(s['exe'], s['name'])}\n")
            for a, b in renames(s, t).items():
                f.write(f"    {a} -> {b}\n")
        f.write(f"\n# near twins (similarity >= {args.near}): a draft, expect edits\n")
        for t, s, r in sorted(near, key=lambda p: (p[0]["exe"], -p[2])):
            f.write(f"{t['exe']} {t['status']:3} {t['name']} ({len(t['toks'])}) ~ "
                    f"{s['exe']} {s['status']} {s['name']} {r:.3f} at {c_location(s['exe'], s['name'])}\n")

        f.write("\n# still-asm twins of each other: match the first, the rest follow\n")
        for grp in groups:
            f.write("  ".join(f"{g['exe']} {g['status']} {g['name']}" for g in grp)
                    + f"  ({len(grp[0]['toks'])})\n")

    count = collections.Counter
    ex, nr = count((t["exe"], t["status"]) for t, _ in exact), count((t["exe"], t["status"]) for t, _, _ in near)
    tot = count((t["exe"], t["status"]) for t in targets)
    tw = count((t["exe"], t["status"]) for t in targets if (t["exe"], t["name"]) in grouped)
    print("exe  status  still-asm  exact  near  twin-of-asm")
    for key in sorted(tot):
        print(f"{key[0]:4} {key[1]:6}  {tot[key]:9}  {ex[key]:5}  {nr[key]:4}  {tw[key]:11}")
    print(f"{len(groups)} groups of still-asm twins across EXEs")
    print(f"full list: {os.path.relpath(out, ROOT)}")


if __name__ == "__main__":
    sys.exit(main())
