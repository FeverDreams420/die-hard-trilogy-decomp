"""Jump-table alignment for the C files (stdin to stdout, between cc1 and maspsx).

GCC puts ".align 3" before each jump table. In the original EXEs most tables
are only word aligned in absolute terms (jtbl_8007ACA0 at 0 mod 8 is followed
directly by jtbl_8007ACB4 at 4 mod 8), because each original source file had
its own section base, and one big C file can't reproduce those bases. So the
".align 3" is dropped and GCC's ".align 2" kept; any padding the original has
usually belongs to the INCLUDE_RODATA item before the table.

That doesn't work when the item before the table is the function's own
compiler-written data (a local array initializer), as in DH1 0x80039858: the
original pads that data up to its 8-aligned table. ".align 3" can't give it
back, since the C file's .rodata doesn't start 8-aligned (DH1: 0x8007A6E4), so
a function named on the command line as <func>=<n> gets n bytes of padding
before its table instead, the original's padding.

usage: python jtbl_align.py [func=n ...]
"""
import re
import sys

pad = {a.split("=")[0]: int(a.split("=")[1]) for a in sys.argv[1:]}
func = None
lines = sys.stdin.read().split("\n")
out = []
i = 0
while i < len(lines):
    line = lines[i]
    m = re.match(r"\t\.ent\t(\w+)", line)
    if m:
        func = m.group(1)
    if line == "\t.align\t3" and i + 1 < len(lines) and lines[i + 1] == "\t.align\t2":
        out.append(lines[i + 1])
        if func in pad:
            out.append(f"\t.space\t{pad[func]}")
        i += 2
        continue
    out.append(line)
    i += 1
sys.stdout.write("\n".join(out))
