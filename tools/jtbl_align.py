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

<func>=<n>+<m> also pads m bytes after the table, for a table whose own
trailing padding in the original (up to the next 8-aligned table) has no
INCLUDE_RODATA item left to carry it (DH1 0x800514D8).

A function with several tables that need different padding lists one n+m per
table, in order, separated by "/" (DH1 0x80057A10: 0+4/0, padding after its
first table only). A single n+m applies to every table of the function.

GCC 2.6.3 (the PsyQ library files) writes ".align 3" alone. It is kept there,
because most tables fit it; a function named as <func>=0 has a table that is
only word aligned in its file (DH2 0x80084AE8, FntPrint).

usage: python jtbl_align.py [func=n[+m][/n[+m]...] ...]
"""
import re
import sys

pad = {}
for a in sys.argv[1:]:
    name, spec = a.split("=")
    pad[name] = []
    for n in spec.split("/"):
        before, _, after = n.partition("+")
        pad[name].append((int(before), int(after or 0)))
func = None
lines = sys.stdin.read().split("\n")
out = []
after = 0
i = 0
while i < len(lines):
    line = lines[i]
    m = re.match(r"\t\.ent\t(\w+)", line)
    if m:
        func = m.group(1)
        table = 0
    if line == "\t.align\t3" and i + 1 < len(lines) and lines[i + 1] == "\t.align\t2":
        out.append(lines[i + 1])
        if func in pad:
            p = pad[func]
            before, after = p[table] if len(p) > 1 else p[0]
            if before:
                out.append(f"\t.space\t{before}")
            table += 1
        i += 2
        continue
    if line == "\t.align\t3" and func in pad:
        lines[i : i + 1] = [line, "\t.align\t2"]
        continue
    if after and not line.startswith("\t.word\t") and not line.endswith(":"):
        out.append(f"\t.space\t{after}")
        after = 0
    out.append(line)
    i += 1
sys.stdout.write("\n".join(out))
