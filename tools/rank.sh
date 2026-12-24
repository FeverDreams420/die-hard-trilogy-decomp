#!/usr/bin/env bash
# Rank one EXE's NON_MATCHING functions by how close their C is.
#
#   bash tools/rank.sh [exe] [count]     default: dh1, top 15
#
# Builds build/nm once, diffs every function whose INCLUDE_ASM sits under
# #ifndef NON_MATCHING in src/<exe>/*.c, prints the closest <count> and writes
# the full list to build/rank_<exe>.txt. Columns: real differing lines
# (lines that differ only in an immediate are left out), all diff lines,
# function, then counts per diff.py marker (r register, i immediate,
# | changed, < > only on one side).
cd "$(dirname "$0")/.." || exit 1
e=${1:-dh1} top=${2:-15}
PY=.venv/bin/python
make -s nonmatching >/dev/null 2>&1 || { echo "make nonmatching failed"; exit 1; }
funcs=$(grep -rh --include='*.c' -A1 '^#ifndef NON_MATCHING' src/"$e" | grep -oP 'INCLUDE_ASM\("asm/[^"]+", \K\w+')
addr() { awk -v f="$2" '$2 == f && $1 ~ /^0x/ { print $1; exit }' "$1"; }
mkdir -p build/nm/rank
for f in $funcs; do
    delta=$(( $(addr "build/$e.map" "$f") - $(addr "build/nm/$e.map" "$f") ))
    n=$(grep -cE '^\s*/\* [0-9A-F]+ ' $(find asm/"$e"/nonmatchings -name "$f.s"))
    DIFF_EXE="$e" DIFF_BUILD=build/nm $PY tools/asm-differ/diff.py --no-pager --format plain \
        --max-size="$n" --base-shift="$delta" "$f" > "build/nm/rank/$f.diff" 2>&1
done
python3 - "$e" $funcs > "build/rank_$e.txt" <<'PY'
import collections, sys
rows = []
for f in sys.argv[2:]:
    lines = open(f"build/nm/rank/{f}.diff").read().splitlines()[1:]
    c = collections.Counter(l[50:51] if len(l) > 50 else " " for l in lines)
    real = sum(v for k, v in c.items() if k not in " i")
    rows.append((real, len(lines), f, " ".join(f"{k}:{v}" for k, v in sorted(c.items()) if k != " ")))
for real, n, f, k in sorted(rows):
    print(f"{real:5d} {n:6d}  {f}  {k}")
PY
echo "$(wc -l < "build/rank_$e.txt") NON_MATCHING functions in $e, closest first (full list: build/rank_$e.txt)"
head -n "$top" "build/rank_$e.txt"
