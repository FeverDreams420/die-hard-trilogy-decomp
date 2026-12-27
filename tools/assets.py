"""Write the images and meshes that sit inside an EXE as C initialisers.

They are game assets, so they stay out of the repo. config/assets.<exe>.txt lists
each one as `name type count`, and this writes asm/<exe>/assets/<name>.inc from
the EXE in disc/; the C file defines the array around an #include of it. Run by
`make split`.

usage: python tools/assets.py <exe>
"""
import os
import re
import struct
import sys

exe = sys.argv[1]
listing = f"config/assets.{exe}.txt"
if not os.path.exists(listing):
    sys.exit(0)
cfg = open(f"config/{exe}.yaml").read()
code = re.search(rf"name: {exe}\s*\n\s*type: code\s*\n\s*start: (0x[0-9A-Fa-f]+)\s*\n\s*vram: (0x[0-9A-Fa-f]+)", cfg)
base = int(code[2], 16) - int(code[1], 16)
data = open(re.search(r"target_path:\s*(\S+)", cfg)[1], "rb").read()
syms = dict(re.findall(r"^(\w+) = (0x[0-9A-Fa-f]+);", open(f"config/symbol_addrs.{exe}.txt").read(), re.M))
FORMAT = {"u8": "B", "u16": "H", "u32": "I", "s32": "i"}

os.makedirs(f"asm/{exe}/assets", exist_ok=True)
for line in open(listing):
    line = line.split("//")[0].split()
    if not line:
        continue
    name, typ, count = line[0], line[1], int(line[2], 0)
    vals = struct.unpack_from(f"<{count}{FORMAT[typ]}", data, int(syms[name], 16) - base)
    rows = [", ".join(map(str, vals[i:i + 16])) + "," for i in range(0, count, 16)]
    with open(f"asm/{exe}/assets/{name}.inc", "w", newline="\n") as fh:
        fh.write("\n".join(rows) + "\n")
