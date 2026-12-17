# Compiler notes (Phase 2)

Status: **Phase 4 settled (Oct 25, 2026): GCC 2.5.7 (`gcc-2.5.7-psx`), `-O2 -G8`, ASPSX 2.34 for DH1 and 2.21 for LOADER; DH2 and DH3 turned out to use 2.21 as well (Phase 7).** Details under run 4.

## Step 1: PsyQ SDK version

Every one of the seven EXEs carries the same three `$Id` stamps from Sony's `libapi`/`libetc` sources:

| String | SLUS_001.19 | BOOT | DH1 |
| --- | --- | --- | --- |
| `$Id: bios.c,v 1.77 1996/05/13 06:58:16 suzu Exp $` | 0x8002B048 | 0x80013244 | 0x8007BD18 |
| `$Id: intr.c,v 1.73 1995/11/10 05:29:40 suzu Exp $` | 0x8002B2BC | 0x800132B4 | 0x8007B724 |
| `$Id: sys.c,v 1.120 1996/05/01 12:09:07 noda Exp $` | 0x8002B364 | 0x8001335C | 0x8007B88C |

(LOADER, SLIDE, DH2 and DH3 have the same three strings; `python -I` string scan, Oct 25, 2026.)

- **Finding:** all seven programs were linked against the same library build, with sources dated up to **May 13, 1996**.
- **Confirmed: PsyQ 3.5.0 in all seven EXEs.** The ghidra_psx_ldr extension (release 2026.10.03, Ghidra 12.1.4) detects the version from the binary and stores it as `Program Information.PsyQ Version = 3.5.0`. It then applied its 3.5.0 signatures. Read headless with `tools/ghidra/PrintOptions.java` (Oct 25, 2026).
- Signature-named functions per EXE, written to `config/symbol_addrs.<exe>.txt` by `tools/ghidra/tsv2symbols.py`:

  | EXE | Functions found | Named (library) | Unnamed |
  | --- | --- | --- | --- |
  | SLUS_001.19 | 465 | 426 | 39 |
  | BOOT | 230 | 222 | 8 |
  | LOADER | 700 | 522 | 178 |
  | SLIDE | 492 | 412 | 80 |
  | DH1 | 1032 | 655 | 377 |
  | DH2 | 1160 | 653 | 507 |
  | DH3 | 1125 | 638 | 487 |

  Function counts exclude the 153 GTE macro labels the loader adds at 0x20000000. **Guess:** the unnamed functions are mostly the game's own code, but some may be library functions the signatures missed.
- Ghidra's decompiler fails on SLUS_001.19 at 0x800215DC ("Unable to resolve constructor"), probably a GTE or coprocessor instruction it doesn't know. This only affects Ghidra's C view, not the function list.
- The other library strings (`ResetGraph:jtb=%08x,env=%08x`, `CD_newmedia: sarching dir..`, `GPU timeout:que=%d,...`) carry no version number.

## Step 2: `$gp` and `-G`

`gp0` is 0 in every EXE header, so each program's startup code sets `$gp` itself, with a `lui`/`addiu` pair about 0x70 bytes after the entry point:

| EXE | Instructions | `$gp` | File ends |
| --- | --- | --- | --- |
| SLUS_001.19 | 0x800215B0 `lui gp,0x800B` / 0x800215B4 `addiu gp,0xF95C` | 0x800AF95C | 0x800AFD00 |
| BOOT.EXE | 0x800139CC / 0x800139D0 | 0x8001B1C4 | 0x8001B800 |
| LOADER.EXE | 0x80036638 / 0x8003663C | 0x800514A4 | 0x80051D00 |
| SLIDE.EXE | 0x8002A288 / 0x8002A28C | 0x8004158C | 0x80041D00 |
| DH1.EXE | 0x8006B23C / 0x8006B240 | 0x800A29EC | 0x800A2D00 |
| DH2.EXE | 0x80078F4C / 0x80078F50 | 0x800B61E4 | 0x800B6D00 |
| DH3.EXE | 0x80078394 / 0x80078398 | 0x800B54E4 | 0x800B5D00 |

How the game code reads globals:

- **`$gp` is really used.** For example DH1 0x8001E9DC `lhu a1, 0x0(gp)` and 0x8001EA44 `sh a2, 0x2(gp)`; DH2 0x80022578 `lw v1, 0x18(gp)`. Every gp-relative access is at a small positive offset (DH1: 23 distinct addresses from 0x800A29EC to 0x800A2E82). So the game code was **not** built with `-G0`.
- **Only a few small variables go through `$gp`:** 4 (SLIDE) to 23 (DH1) distinct addresses per EXE. All accesses are 1, 2 or 4 bytes wide, none 8. Most globals (arrays, structs) are reached with `lui` pairs, as expected for anything larger than the `-G` limit.
- **Guess:** `-G8` (PsyQ's usual setting) or `-G4`. The Phase 4 bake-off decides between them. BOOT has no gp-relative accesses at all, so it may be built differently, or simply have no small globals.
- A handful of gp-area addresses are also reached through `lui` pairs (DH2 0x800B61FC via 0x800464C0; DH3 0x800B5788 via 0x8002B7E8). This may mean some files were built with a different `-G`, or it may be address-of (`&var`) code. Check these in Ghidra.

## Step 3: candidate compilers (first guess)

With a mid-1996 SDK:

| GCC | Released | On this machine | Verdict |
| --- | --- | --- | --- |
| 2.6.3 | Nov 1994 | no | candidate; shipped with earlier PsyQ releases |
| 2.7.2 | Nov 1995 | yes (`tools/gcc-2.7.2-psx`) | **main candidate** |
| 2.8.1 | 1998 | yes (`tools/gcc-2.8.1-psx`) | too new for a 1996 game; use only as a control |

Which GCC PsyQ 3.5 actually shipped is not yet confirmed. Supporting evidence: the psyz project (in the Parasite Eve port, `third_party/psyz/decomp`) rebuilds PsyQ 3.5.0 libraries with GCC 2.7.2 and maspsx `--aspsx-version=2.56`, so those are the starting settings in our `Makefile`. The prologue and epilogue shapes in Phase 4 will settle it.

## Steps 4–5: cross-references and leaf functions

Both come from `python -I tools/recon.py`, which reads the Ghidra tables in `build/ghidra/*.funcs.tsv` and the EXEs in `disc/` (Oct 25, 2026). Full lists are in `docs/phase2/`.

How it compares functions: the same C linked into two EXEs gives the same instructions except where the linker filled in an address. The script blanks those spots (`jal`/`j` targets, `lui` immediates, the low half of a `lui` address pair, `$gp` offsets) and hashes what is left. **Limitation:** two tiny functions with the same shape but different globals also hash equal. For example the 6-instruction `CdReadCallback` body matches several other library stubs in SLUS.

### Step 4: code shared between the games

There are no overlays, so the original question ("which main-EXE functions does each overlay call") doesn't apply. The useful version is: which of the game's own (unnamed) functions appear in more than one EXE.

- 1676 unnamed functions across the seven EXEs collapse to 1319 distinct bodies.
- **Very little game code is shared.** Leaving out bodies also found in SLUS or BOOT (probably library code), only **26 bodies (703 instructions)** are in all three games and **97 bodies (7320 instructions)** are in two of them. DH1, DH2 and DH3 each have 330–365 functions found in no other EXE.
- The biggest body in all three games is 163 instructions and makes 13 calls: LOADER 0x800361D0, SLIDE 0x80029E20, DH1 0x8006ADB0, DH2 0x80078AE4, DH3 0x80077F2C. It sits just before each EXE's startup code. **Guess:** a shared init or main-loop helper.
- LOADER and SLIDE share most of their unnamed code with the games (only 95 of LOADER's 178, and 14 of SLIDE's 80, are unique).
- Four unnamed bodies match a signature-named function in another EXE (`CdReadCallback`, `_check_gun_flag`, `COUNTER_OBJ_170`, `MEMMOVE_OBJ_64`). These are all 2–6 instruction stubs, so they are probably shape collisions, not missed library functions.
- Consequence for later phases: shared priority functions are few, so each game will be mostly its own matching job (Phase 7). The `shared-functions.tsv` list says which matches carry over to other EXEs.

### Step 5: leaf functions

- **121 distinct unnamed leaf bodies** (2–20 instructions, no calls). 13 are in all three games, 57 read globals through `lui` pairs, 4 use `$gp`, and 5 set up a stack frame. 8 also appear in SLUS or BOOT and are flagged as probable library code.
- `docs/phase2/bakeoff-leaves.tsv` picks 25 for the Phase 4 bake-off: every `$gp` and stack-frame leaf, then the most widely shared. The `$gp` ones (LOADER 0x800307EC, DH2 0x8007270C, DH1 0x80067E20, DH1 0x80067E60) are the ones that will decide `-G8` versus `-G4`.
- **Compiler clue:** some leaves allocate a stack frame they never use. DH2 0x80031F90 is just `addiu sp,sp,-16` / `jr ra` / `addiu sp,sp,16`, and LOADER 0x8001E984 adds one `sh zero,88(a0)`. An optimizing GCC normally drops an unused frame, so this is a fingerprint for the bake-off: the right compiler and flags must reproduce it. **Guess:** these functions had a local variable that was optimized away after its stack slot was assigned.

## Phase 4: bake-off (in progress)

Harness: `.venv/bin/python tools/bakeoff.py` compiles every `src/bakeoff/<exe>_<ADDR>.c` under each GCC in `tools/gcc-*` × `-O1`/`-O2` × `-G0`/`-G4`/`-G8` × maspsx `--aspsx-version` 2.08/2.21/2.34/2.56/2.67/2.79 (72 settings with two compilers, about 3 minutes). It compares each result with the original bytes, ignoring words the linker fills in. `--show <leaf> <gcc> <opt> <G> <aspsx>` disassembles one compile next to the original.

### Run 1 (Oct 25, 2026): 23 leaves, GCC 2.7.2 and 2.8.1

The 25 picked leaves minus two that can't be C: DH1 0x8006B3E0 writes `$sp` directly, and LOADER 0x8003ACF8 is GTE code (`mtc2`).

- **Only 3 of 23 match under any setting:** DH2 0x8003456C and LOADER 0x80026268 under all 72 settings, LOADER 0x80026278 only with GCC 2.7.2 (any `-O`, `-G` and ASPSX). Best setting: 3/23.
- **The 20 failures have the right shape and length but differ in register choice and operand order, consistently.** Examples:
  - LOADER 0x80030AA8 has `addu a0,a0,a1` / `lw v0,8(a0)`; ours has `addu a1,a1,a0` / `lw v0,8(a1)`.
  - LOADER 0x80026254 has `addu v0,a0,a1` … `li v1,-4`; ours computes in `a0` and uses `v0` for the constant.
  - The original keeps the first operand as the destination and uses `v0`/`v1` for temporaries, where GCC 2.7.2 and 2.8.1 reuse the argument registers. That pattern is too regular to come from how the C is worded, which points at the compiler.
- Five more leaves allocate a stack frame they never use (DH1 0x80023400 and 0x80042538, DH2 0x80031F90, DH3 0x80055648, LOADER 0x8001E984). Neither compiler does that for this C.
- **ASPSX hint:** LOADER 0x800307EC and DH1 0x80067E60 are the same function, but the indexed byte store is expanded differently:
  - LOADER: `lui at` / `addiu at,at,lo` / `addu at,at,v0` / `sb a0,0(at)`;
  - DH1: `lui at` / `addu at,at,v0` / `sb a0,lo(at)`.
  
  maspsx's version table gives the `addiu` form to ASPSX 2.21 and earlier. **Guess:** LOADER was assembled with an older ASPSX than DH1.

### Run 2 (Oct 25, 2026): GCC 2.6.3 added (108 settings)

- **GCC 2.6.3 matches the same 3 leaves and fails the same 20.** For these leaves 2.6.3, 2.7.2 and 2.8.1 produce identical code, and so does every flag tried on four representative leaves. The flags were `-O0`, `-O3`, `-fno-schedule-insns(2)`, `-fno-expensive-optimizations`, `-fno-strength-reduce`, `-fno-omit-frame-pointer`, `-fno-defer-pop`, `-fforce-mem`, `-fno-peephole`, `-fno-function-cse`, `-fcaller-saves`, `-g`, `-fno-cse-follow-jumps`, and `-mno-gas`/`-mmips-as`/`-mno-abicalls`.
- **The unused stack frames are explained:** a call that the compiler later throws away still reserves the 16-byte argument area. `void f(void) { if (0) printf(...); }` gives exactly DH2 0x80031F90's 16-byte frame, and adding an unused `int x[2]` gives DH3 0x80055648's 24-byte frame. **Guess:** debug prints compiled out with a macro. To check: the dead string (`"debug
"` in our test) stays in `.rdata`, so the original data should contain unused debug strings near these functions.
- **What remains is three patterns none of our compiler builds reproduces:**
  1. the result is computed in `v0`/`v1`, not in a dead argument register;
  2. the first operand stays the destination (`addu a0,a0,a1` where ours has `addu a1,a1,a0`);
  3. a frame with no saved registers is restored in the `jr ra` delay slot. GCC prints that epilogue as text after its delay-slot pass, so it can't fill the slot, and maspsx (like ASPSX) never fills slots.
- **Conclusion so far:** the game was probably not built with these decompals/old-gcc rebuilds (GNU GCC plus PSX patches). **Guess:** Sony's own `cc1psx` from the PsyQ SDK differs in register allocation and in its epilogue. Next ways to find out:
  1. decomp.me, whose PS1 presets run Sony's PsyQ compilers. This means uploading a few leaves' asm to a public site.
  2. A local copy of the PsyQ SDK, if one is available: `cc1psx.exe` run through Wine/DOSBox in place of `cc1`.

### Run 3 (Oct 25, 2026): decomp.me, every PS1 compiler

Three leaves uploaded to decomp.me and compiled under all 24 PS1 compilers there with `-O2 -G0`. Score 0 means an exact match; scratches `UmS5u`, `8uRbX` and `MNFBs` on decomp.me.

| Compiler | LOADER 0x80026254 | LOADER 0x80030AA8 | DH1 0x8004A7C4 |
| --- | --- | --- | --- |
| **gcc2.5.7-psx** | **0** | 20 (**0** with `Entry16 *e = &base[i]; return e->c;`) | **0** |
| gcc2.6.0-psx, gcc2.6.3-psx | 30 | 20 | 100 |
| gcc2.7.x (psx, cdk, mipsel), gcc2.8.x | 30 | 20 | 125 |
| gcc2.91.66-psx, gcc2.95.2-psx | 30 | 20 | 100 |
| psyq3.3, psyq3.5, psyq4.5, psyq4.6, psyq_263_221 | 30 | 20 | 100 |
| psyq3.6, psyq4.0–4.4 | 30 | 20 | 125 |

- **Finding: GCC 2.5.7 (PSX patches) reproduces all three, including the `v0` register choice and DH1 0x8004A7C4's `mflo v0` / `nop` / jump-over shape. No other compiler matches any of the three, Sony's PsyQ presets included.**
- So the game's own code was compiled with a GCC older than the PsyQ 3.5 libraries it links against. **Guess:** the developers kept an older compiler while updating the libraries.
- `0x80030AA8` shows that wording still matters: `return base[i].c;` scores 20 even under 2.5.7, while taking `&base[i]` first matches.

### Run 4 (Oct 25, 2026): GCC 2.5.7 locally, 144 settings

`gcc-2.5.7-psx` from decompals/old-gcc 0.17 is in `tools/gcc-2.5.7-psx/`. Changes to the leaf set since run 1:
- LOADER 0x8003A818 dropped: it writes three words through `t0`–`t2` to offset 20, the `t[3]` field of a PsyQ `MATRIX`. **Guess:** it's libgte's `TransMatrix`, hand-written asm the signatures missed.
- C reworded where needed:
  - table getters take `&base[i]` first;
  - small globals are *defined* in the file, so GCC knows their size and uses `$gp`;
  - LOADER 0x80036008's loop is written as `while (1) { if (digit) return s; s++; }`;
  - DH1 0x80023400 walks with pointers;
  - frame leaves contain `if (0) printf(...)` (see run 2).

**Winner: GCC 2.5.7, `-O2 -G8`, ASPSX 2.34 matches 20 of 22 leaves.** The next best settings reach 18, and the old-gcc 2.6.3/2.7.2/2.8.1 builds stay at 3 or fewer.

| GCC 2.5.7 `-O2 -G8`, matches per EXE | 2.08 | 2.21 | 2.34 | 2.56 | 2.67 | 2.79 |
| --- | --- | --- | --- | --- | --- | --- |
| LOADER (10 leaves) | 9 | **10** | 9 | 8 | 8 | 8 |
| DH1 (6) | 3 | 3 | **6** | **6** | **6** | **6** |
| DH2 (5) | 3 | **4** | **4** | 3 | 3 | 3 |
| DH3 (1) | 1 | 1 | 1 | 1 | 1 | 1 |

- **`-O2`** beats `-O1` (108 against 96 leaf matches summed over ASPSX versions).
- **`-G8`:** under `-G0` and `-G4` the `$gp` leaves fail (DH1 0x80067E20 and 0x80067E60, DH2 0x8007270C, LOADER 0x800307EC).
- **ASPSX differs between EXEs.** LOADER 0x800307EC matches only with 2.21: its indexed store is `lui at` / `addiu at` / `addu at` / `sb a0,0(at)`, the expansion of ASPSX 2.21 and earlier. DH1 0x80067E60, the same function, matches only with 2.34 or later. DH2 rules out 2.56 and later, so the games use **2.34**.
- **Still failing:** DH2 0x80077CE0 (`while (n--)` sum, also in DH3). The original tests the old value of `n`; ours compares with -1. Three wordings tried; it goes to Phase 5.
- **In the real build:** DH1 0x80023400, 0x80042538, 0x8004A7C4 and 0x80061A30 are now C in `src/dh1/`, and `make check` matches.
- **`$gp` globals (solved Nov 20, 2026):** under `-G8`, a plain `extern` comes out as a `lui` pair; maspsx writes `%gp_rel` only for variables defined in the file. Define the variable in place of its `INCLUDE_RODATA` line, with its value from the `.s` file (`Entry18 *D_800B679C = (Entry18 *)0x80010000;`), and keep an `extern` above the users. It stays at its address, and `tools/sdata.py` keeps it in `.sdata` until after maspsx. First match: DH2 0x8007270C.
- **`$gp` variables past the end of the file (`.sbss`, Nov 20, 2026):** declare them in C without a value. GCC emits `.lcomm` (for `static`) or `.comm`, maspsx counts either as small data and writes `%gp_rel`, and `tools/sdata.py post` removes the `.sbss` label maspsx adds at the end of the file, so the reference resolves to the address in `undefined_syms_auto.txt`. First match: DH1 0x800201A0 (`static u8 D_800A2E7C[8];`).
- **`$gp` at an offset into a symbol** (splat names `D_800A2E7C+5` as `D_800A2E81`): write it as an element or field of the base symbol. maspsx under ASPSX 2.34/2.21 gives an offset `$gp` access only for symbols that are not `.comm`. That means a variable defined with a value, or a `static` one without. A global without a value (`.comm`) gets a `lui` pair for `sym+off`, so a `$gp` offset access to an uninitialised variable shows that the original was `static`.
- **DH1 compiler constants through `$gp`:** DH1 (ASPSX 2.34) loads small `$LC` constants through `$gp` (DH1 0x80041AB4 copies `"\r\n"` with `lb`/`sb` from `%gp_rel`), while DH2 and DH3 use `lui` pairs. So `tools/sdata.py` hides `$LC` from maspsx only outside DH1 (`SDATA_LC_GP` in the Makefile). Taking a constant's address (`la`, a string passed to a function) is still a `lui` pair under 2.34.
- **`$v0` live at the exit:** a branch delay slot left as `nop` while GCC fills it with a `$v0` load in our build (DH1 0x800201A0: `li v0,20` in the `bgez` slot) means the original function returned `int` without returning a value (implicit `int`), so `$v0` was live at the epilogue.
- **Data layout (Nov 20, 2026):** each game's data is two sections, `.rodata` (constants and `.data`, from the end of the code) and `.sdata` (from `$gp` to the end of the file), and each rises with function order on its own. Before the split, short strings of early functions (`"LOADING"`, DH2 0x800B6384) were written before the jump tables of later ones (0x80088154), which blocked 13 DH2 and 7 DH3 table functions. How it fits together:
  - `config/<exe>.yaml` has a `.sdata` subsegment at `$gp`. splat writes no files for it; `tools/sdata_split.py` (run by `make split`) writes one per `INCLUDE_SDATA` line from the EXE.
  - Data that matched C writes itself (`$LC` literals of 8 bytes or less: strings, and the initialisers of small local structs such as `SVECTOR v = {0, 0, -8}`) is tagged `// in C, written by <func>` in `config/symbol_addrs.<exe>.txt`, so the item before it stops there.
  - Every `INCLUDE_RODATA` item is `force_not_migration`, so splat never moves one into a function file (pinning only the ones that moved was a cascade). A clean `make split` rebuilds all four EXEs matching.
  - `tools/sdata.py` hides `$LC` small constants from maspsx (the original reaches them with `lui` pairs) and keeps named small variables visible (`$gp`).
  - `tools/rodata_order.py <exe> <cc1 output>` puts every data line right after the function that owns its address range; `--write` applies it. Run it after adding data lines. It lists anchors it had to drop; the remaining ones are guessed `.sdata` strings, not tables.
  - First table match after the split: DH2 0x8003CF4C, unchanged from its parked draft.
- **To confirm later:** the frame leaves suggest debug prints compiled out with `if (0)`, which would leave their format strings in `.rodata`. Look for unused debug strings near those functions.

## Jump tables and rodata order

A `switch` compiled to a jump table puts the table in `.rodata` right after the function in the compiler's output. Each C file is one translation unit, so its `.rodata` comes out in file order: every `INCLUDE_RODATA` line, plus anything the C functions emit, in the order they appear. For a C function's table to land at its original address, every rodata item of that file below that address has to come before the function, and every item above it after.

- **No rodata in function `.s` files.** splat's `migrate_rodata_to_functions` had moved rodata into nine functions' `.s` files (InitPAD's strings at 0x8007C254, small `.sdata` items at 0x800A29FC, 0x800A2B3C and others). Those can't be moved apart from their function, so they blocked every table before them. They are marked `force_not_migration:True` in `config/symbol_addrs.dh1.txt`, together with 14 jump tables that would migrate once those were out of the way. Every rodata item is now its own `INCLUDE_RODATA` line.
- **Each game jump table sits right after its function** in `dh1.c`, followed by the rodata up to the next table. Table addresses rise with function addresses (all 47 game tables, `main` to 0x800685F0), so this order holds. Matching a jump-table function is then a plain swap: replace the `INCLUDE_ASM` line and delete the table's `INCLUDE_RODATA` line below it.
- **No `.align 3`.** GCC 2.5.7 writes `.align 3` then `.align 2` before each table. The original tables are only word aligned in absolute terms: `jtbl_8007ACA0` (0 mod 8) is followed directly by `jtbl_8007ACB4` (4 mod 8), and the rodata itself starts at 0x8007A6E4. One C file also can't reproduce the section start of each original source file. The Makefile (`JTBL_ALIGN`, `tools/jtbl_align.py`) drops the `.align 3`; any padding in the original belongs to the symbol before the table. The exception is a table right after the function's own initializer data (`s16 anims[5] = {...}`), whose padding the compiler has to write: `JTBL_PAD_<exe>` gives those functions the original's padding in bytes (0x80039858 and 0x8005D1B4: 4; 0x8005D170: 4, its table right after 0x8005CD6C's initializer). `<func>=<before>+<after>` also pads after the table, when the original's trailing padding up to the next 8-aligned table has no `INCLUDE_RODATA` item left to carry it (0x800514D8: `4+4`, a 10-byte initializer, its table at 0x8007AF48 and `jtbl_8007AF60` next). Look at this again when `dh1.c` is split into files (Phase 8).
- First table match: 0x8005D610 (`jtbl_8007B348`).

## DH2 and DH3 settings check (Phase 7)

DH2 and DH3 use the same compiler settings as DH1: GCC 2.5.7 `-O2 -G8`. The check is the
111 functions (53 DH2, 58 DH3) whose DH1 twin's C rebuilds them to the original bytes with
only symbol names changed, or with a constant, field offset or type changed where the games
differ. None needed a different compiler or flag.

The assembler is older, though: **ASPSX 2.21 for DH2 and DH3.** Every symbol+register load or
store in their game code is the 2.21 expansion `lui at` / `addiu at,at,%lo(sym)` / `addu at,at,reg`
/ `op rd,0(at)` (155 functions in DH2, 179 in DH3), and none uses the 2.34 form `lui at` /
`addu at,at,reg` / `op rd,%lo(sym)(at)`; DH1 is the reverse (DH2 0x80065328 reads two volume
tables this way). In maspsx 2.21 and 2.34 differ only in this expansion, so the twins that
matched with 2.34 still match. The Makefile sets `ASPSX_VER := 2.21` for `build/src/dh2/` and
`build/src/dh3/`.

## Phase 5: matching idioms for GCC 2.5.7

Patterns that turned a near-miss into a match. Each names the DH1 function where it was found.

| What the original shows | C that produces it |
| --- | --- |
| A count-down loop that copies `n` and tests the old value (`move v0,a1` / `addiu a1,a1,-1` / `bnez v0`) | `n = i--; if (n == 0) break;` (plain `while (i--)` compares the new value with -1) |
| A field load kept after a store to a scalar global | Read the field through a raw cast, `*(T **)((u8 *)task + 0x1C)` (0x8004BDD0). The scheduler assumes struct fields and scalar globals never alias and hoists the load otherwise; array indexing doesn't help. |
| A bare `break 7` (`0x0007000D`) with no `div` before it, in DH2 task functions | `TRAP()` from `include/common.h` (inline asm; see `docs/port-todo.md`). maspsx splits a single `break` operand into two 10-bit fields, so the macro writes `break 0x1C00` (7 << 10) to get the ASPSX word. |
| Loads of the task check (`t->func`, `D_800B7350`) stay below a run of global pointer stores instead of being hoisted above them | Make the stored-to globals an array (`u8 *D_800BDA74[7]`, DH2 0x8006E740). Array and struct-field stores count as possibly aliasing the field load; separate scalar globals don't, and the scheduler moves the loads up. The same goes for a store through `p` that must stay after argument loads: write it as a struct field (`p->unk0 = 0`), not `*(s16 *)p = 0` (0x80034BA0). |
| A pointer argument kept in `a0` across a call | The callee takes it: `func_8003EB60(p)` (DH2 0x8005A9B0). |
| Two values swap registers around an `a || b` test that assigns the same thing | Write it as `if (a) x = y; else if (b) x = y;` (0x8005C6F0). Each branch then has its own copy, which changes how GCC allocates the registers for the compared values. |
| A pointer global loaded again after a store through it (`sw zero,0(v0)`, then `lw v1,%lo(D_800A317C)`) | Store through a plain pointer, `*(s32 *)D_800A317C->vals = 0;` (0x8001ECC8). A store to a struct field (`->vals->f = 0`) is assumed not to touch a scalar global, so GCC reuses the first load. |
| Two neighbouring globals re-read on every loop pass through one base register (`addiu t0,%lo(D_800A79F2)`, then `lhu 0(t0)` / `lhu 2(t0)`) | Declare them as one array, `extern u16 D_800A79F2[2];` (0x8003EEA8). As separate scalars GCC hoists both loads out of the loop. |
| A frame 8 bytes larger than the saved registers need | An unused 8-byte local, for example `SVECTOR unused;` (0x800433F4) |
| A global's address kept in an `$s` register across a call | Read it through a local pointer, `s16 *count = &D_801D209C;` (0x8003BA6C) |
| A constant reloaded on every pass (`li v0,-1`) instead of kept in an `$s` register | Write the loop with a label and `if (++i < n) goto top;` (0x8006AD2C). Loop-invariant motion only runs on `for`/`while`/`do` loops. |
| A table base rebuilt with `lui tN`/`addiu tN` inside the loop (a spill register, more than once per pass) and `&buf` stack addresses computed inside the branches, where ours hoists them into `$s` registers or uses `lui at` per access | A `goto` loop plus a local pointer set before it, `tbl = D_800982E4;` then `tbl[...]`: the pointer gets no hard register and reload rebuilds it from its constant at each use (DH2 0x800699F4, NON_MATCHING) |
| A global loaded as `lui` + `addiu`, then `lhu 0(reg)` (the low half not folded into the load) | Declare it `volatile` (0x8005C244, `D_800A32AC`, probably pad input). Volatile shared arrays also stop delay slots from being filled (0x8002076C). |
| `if (g == NULL) ... else g->f` reloads `g` in the `else` branch instead of reusing the tested value | Declare `g` `volatile` (0x80030090, `D_801F7D50`). |
| `$a1`-`$a3` look like call arguments but the callee never reads them | They may be leftovers from earlier code; try the call with fewer arguments (0x80030090). |
| A call stores `0` at `0x14(sp)`, a sixth argument the callee never reads | Give the callee an unused sixth parameter and pass it; the callee's own code does not change (0x80040160 calling 0x80023270) |
| A local filled from an 8-byte constant with `lwl`/`lwr` pairs (`la` of a constant, then four unaligned loads and stores) | A struct of `char` initialized from a string, `struct { char str[8]; } name = { "d" };`. A plain `char buf[8] = "d"` copies two bytes and calls `memset` instead. The constant goes to `.sdata`, which the Makefile renames to `.rdata` (0x80069728). |
| A pointer increment sits in the delay slot of the `jal` that receives it | Increment in the argument: `AddPrim(ot, prim++)` (0x800691F0). |
| An array walked with two `$s` pointers a field apart (base and base+6), both stepped by the element size | Step a pointer with `p++` (0x80050844). A `short` index needs a sign extension every pass, which blocks strength reduction. |
| A byte load (`lbu`) from a field that other code reads as 16 bits | `u16` field read as `field & 0xFF`; combine narrows the load (0x80050358, `VoiceState.id`) |
| Several fields set to one value, stored in reverse field order | A chained assignment `a = b = c = 0;`: GCC stores the rightmost name first (0x8002A194, 0x800523AC) |
| A global read hoisted to the top in our build, but read late (after stores to a struct) in the original | Declare the global as a one-field struct (`extern struct { s32 unk0; } D_...;`). GCC 2.5.7 assumes a plain scalar can't overlap a struct field, so it moves the read early; a struct read has to wait behind the stores (0x800360C8, 0x800584A4). Neighbouring globals read together can instead be one array (`D_800A305C[3]`, 0x80021264) |
| A load through one pointer scheduled above stores through another | The read comes first in the source; the scheduler then sinks the store (`movie->unk40 = info->mode;` first, 0x800523AC) |
| A struct copy comes out as `lwl`/`lwr` pairs, but the original uses `lhu`/`sh` per field | Copy field by field (`RECT`, 0x800523AC) |
| A value just stored is loaded again (`lhu`) instead of reused | Another store through the same `s16 *` between the write and the read; CSE drops the remembered value (`speed[9] = 0;` between, 0x800665E8) |
| `lhu` where you expect `lh` (or `sltu`), and nothing extends the value | The field is unsigned: `u16`/`u32`, or cast both sides of an `==` to `(u16)` (0x80049744, 0x80031264, 0x8005F880) |
| An unused stack frame | A call removed as dead code, probably `if (0) printf(...)` |
| A global stored twice in a row, the first store dead (`sh a1` then `sh a3` to the same address) | GCC's flow pass deletes a dead store only when no memory read sits between the two stores in source order. Interleave the statements so another variable is read in between (DH1 0x8001E9DC random seed: rotate `A` in two steps around the update of `B`) |
| One volatile read too few after `x++`/`x--` | Write the update as its own statement, `x++;`, then test `x`: a volatile post-increment statement re-reads the variable, `++x` in the test does not (DH2 0x80072884) |
| Two `$gp` globals loaded in the opposite order | Read them into locals at the top of the function (DH2 0x8006851C) |
| A variable reached through `$gp` in some functions and with `lui` pairs in others of the same C file | It was defined in a different source file from the `lui` users. maspsx decides per symbol for the whole file, so it waits for the Phase 8 split (DH2 `D_800B61FC`) |
| A value stored to two globals straight from its register, with no extra `move`, then sign-extended for an index | Store it once and read the global back: `D_800A3234 = n + 2; D_800A3024 = D_800A3234;`, then index with `D_800A3024`. An `s16` local holding `n + 2` adds a copy (0x80020380) |
| A frame larger than the saved registers need, but no unused local fits | Try no local at all first: 0x8002FEC0 has a 0x38 frame and matches without one. Otherwise size the local to the gap (`u8 unused[56]`, 0x80020380) |
| An `int` argument passed without the `sll`/`sra` that a `short` parameter would add | The callee's prototype takes `int` (`func_800296F8(s32, s32, s32)`, 0x800473CC) |
| `abs` done in place (`bgez v0` / `nop` / `negu v0,v0`) after the element address is already computed | `a[i] = ABS(i + -6);` with `ABS` from `common.h`. `ABS(i - 6)` doesn't work: GCC folds `-(i - 6)` into `6 - i` before it can see the abs. A separate `d = i - 6;` statement computes the value before the address (0x8005E478) |
| One error path reached by `beqz` over a `j`, shared by two checks | Write the error block out twice (`if (fail) { cleanup(); return 0; }` after each loop); GCC merges the copies (0x80052234) |
| A loop whose exit test sits at the bottom with a `move` in the delay slot, where `do`/`while` or `for` comes out rotated | `while (1) { ...; if (++i >= n) return ...; }` (0x800439A4) |
| `lhu` of a stack argument and `sll`/`sra` of register arguments, while callers pass plain `int` | An old-style definition with `s16` parameters (`void f(a, b) Anim *a; s16 b; {`); drop any later `int` prototype (0x80024DA8) |
| Two `mult`s issued back to back before either result is used | Compute both products into `s32` temporaries first, then use them; put the shifted product first in the sum (`(dx >> 12) + p->pos.x`, 0x80057918) |
| Argument copies to saved registers placed after the first global loads, not at the top | Declare a parameter that only ever goes into byte stores as `u8` instead of `s32` (0x80040D98) |
| A global reloaded on every pass of a loop, where ours hoists it out | Read the loop bound straight from its global in the `for` test (`i < D_800A3074`) instead of a local copy; GCC 2.5.7 hoists only one load per loop (0x80058788) |
| Stores through pointers don't force a reload of a scalar global (struct field stores are assumed not to alias plain scalars) | Make the global a struct (`History D_801D2078` with `idx`, `log[5][2]`); struct-to-struct accesses can alias, so the field gets reloaded (0x8003A790) |
| Field accesses off one base register at the wrong offsets (`-2`, `0x18`) | GCC uses the address of the first field named in the source as the base; reorder statements so the original base field comes first (0x80058788) |
| The compared bound loaded before the negate of an absolute value | `if (ABS(x) < p->limit)` instead of `if (x < 0) x = -x;` then compare (0x800493D0) |
| An early `return 0` adding a `j` the original lacks | One exit: `if (ok) { ... } else { r = 0; } return r;` (0x80045EF4) |
| A lerp result used without `sll`/`sra` sign extension | `func_800296F8` returns `int`, not `s16` (0x80050158) |
| A store scheduled after a global load the original has before it (or the reverse) | Store through a struct field (`data->unk0 = 0`) instead of `*(s16 *)p`; struct fields are assumed not to alias plain scalars, so loads can move past them (0x8003E85C) |
| An early `addiu sN, s0, off` kept for one late field store | Take the field's address in a local at the top (`s16 *state = &obj->unk2C;`) (0x80033820) |
| A `u8` argument copied with `move` (no `andi`) before `~x` | Widen it through an `s16` local: `s16 c = shade; g0 = ~c;` (0x80040FF4) |
| A struct copied to the stack and never used (`lwl`/`lwr` into `0x10(sp)`) | An unused local `Struct v = global;`; its declaration order against other locals sets which load comes first (0x80031070) |
| Caller sign-extends a `u16` argument the callee declares `u16` | The original caller saw another prototype; use a K&R definition plus `extern T f();` and cast at the call (`(s16)x`) (0x80031070, 0x8005AB1C) |
| Per-field stores in the wrong order around a global `++` | Reorder the source statements; GCC 2.5.7 keeps scalar-global order but moves struct-field stores freely (0x80036DE8) |
| `setcode`, then `lbu`/`ori 2` reload of the code byte | `setcode(p, c); setlen(p, n); setSemiTrans(p, 1);` in that order: the `setlen` store between them stops the fold (0x80040E94) |
| Constant stores to a struct hoisted above table loads | Declare the table without `const`; GCC 2.5.7 then keeps stores after loads that might alias (0x80033490) |
| Chained `a = b = x` stores in the wrong order | The rightmost target is stored first; swap the chain (0x80033490) |
| `x >> 1` as `srl` instead of `sll`/`sra 17` | Use `(shade >> 1)` in each expression, not `shade >>= 1` (0x80040E94) |
| Three identical tails, one using a saved pointer | Write the tail out in each branch; GCC cross-jumps them (0x800495F8) |
| `lhu` from a signed field, then `sll`/`sra` at each use | Copy the field into an `s16` local; using the field directly gives `lh` (0x80055298, 0x800585D4) |
| Sign test `s16 a = f < 0` comes out as `lhu`/`srl 15`, original has `lh`/`srl 31` | Read the field into an `s32` first (`x = p->f; a = x < 0;`); storing the test straight into an `s16` lets combine narrow the shift to 16 bits (0x8005963C) |
| `sra v1,v0,17` into a new register, not `v0` | `c >>= 1` on the `s16` variable, not a new `half` local (0x800550D8) |
| Parameter used before a late `move` to a saved register | The early uses read the parameter and the later ones a copy: `s32 y2 = y;` after the other initializers (0x800550D8) |
| Value kept out of `a0` before a call | Keep the stores in source order so the argument setup overlaps it: `tpage`, colours, then the call (0x8002F6C0) |
| `* 2` of an `s16` call result comes out as `sll 16`/`sra 15` | Use `<< 1` (0x8005B1CC) |
| A quotient lands in its own register and is then copied with `move` | Declare the quotient variable `s16` (`s16 frame = t / step;`) (0x80031C58) |
| `-(x - K)` comes out as `li`/`subu` where the original has `addiu -K`/`negu` | Two statements: `x -= K; x = -x;` (0x80031ED0) |
| `p + i + 1` adds the base first, then 8 | Write `p + (i + 1)` (0x80031ED0) |
| Two pointers stepped together in a loop, one of them only for colours and `AddPrim` | Post-increment in the argument: `AddPrim(ot, line++);` (0x80031ED0) |
| A global store stays above the `D_800B7350` load of a trap check, while other stores sink below it | Both globals are `volatile`; GCC 2.5.7's scheduler keeps two volatile accesses in order. `D_800B7350` is `volatile` in `dh2.c` (DH2 0x80046498 with `D_801F7548` and `D_801F9A56`) |
| A global store stays above a later load through a struct pointer | Write the global as an array element (`D_801F7540[4]`, not `D_801F7550`). A store to a plain fixed scalar may be reordered past a varying struct access; a store to an array element may not (DH2 0x80046498) |
| `li v1,0xffff` where the C gives `li v1,-1` | The global is `u16`, not `s16` (DH2 0x8003D8D4, `D_800B6C30`) |
| A global's address loaded once (`addiu v1`) and used for both `lbu 0(v1)` and `sb zero,0(v1)` | A local pointer: `flag = &G; if (*flag) { *flag = 0; ... }` (DH2 0x8002318C) |
| Rodata (strings, tables) inside a function's `.s` file | Write it as `const` data right above the function, in address order; write a backslash as `\\`, since `"\ "` silently drops the backslash (DH2 0x8001E6EC, credit tables at 0x80089568) |
| An index stored to a field and then reused from the register (`andi v0,3` / `sh v0` / `sll v1,v0,2` / `or v1,v1,v0`), with no reload | Put the assignment inside the index: `q = &d->piece[d->frame = (d->frame + 1) & 3];`. Assigning first and indexing with `d->frame` reloads it (DH2 0x80057E50) |
| The last statements of a loop body recompute the element address into a scratch register (`addu v1,s3,v1`) while the pointer local stays in `s0` | Index the array directly there (`d->piece[k].vy -= ...`) instead of reusing the pointer local (DH2 0x80057E50) |
| Short strings (8 bytes or less) inside a function's `.s` file | Plain string literals in the call land at the right address (DH2 0x80041168 `"FREE
"`, 0x8004F8B8, 0x80023920) |
| Aligned `lw`/`lh` (or `lw`/`sw` pairs) copying a short constant string to the stack, from `%gp_rel` | `strcpy(buf, "GROUP");` with builtins on: GCC 2.x turns `strcpy` of a constant into an aligned block move of the string and its terminator. A `char buf[] = "GROUP"` initializer gives unaligned `lwl`/`lwr`. the game files build without `-fno-builtin`, and `strcpy` must be declared `char *strcpy(char *, const char *)` (any other prototype drops the builtin) (DH2 0x80044844) |
| Two separate tests `slti x,2` / `bltz x` where ours has one `sltiu` | GCC folds `n < 2 && n >= 0` into an unsigned compare; nest them as `if (n < 2) { if (n >= 0) ...` (DH2 0x8005F4E4) |
| `addu v0,v0,a0` (field first) where ours has `addu v0,a0,v0` | For `+` GCC puts a register before a memory operand; load the field into a local first, `base = d->base; d->base = base + delta;` (DH3 0x8002BFF4) |
| Leaf function with a stack frame (`addiu sp,-0x18`) and no stores | The frame is unused spill slots, so its size tracks how many temporaries the C creates; try shapes until it matches, e.g. `if (m < h3) return h3; return m;` instead of a ternary (DH3 0x80028D04) |
| Inline block-move loop with an `or`/`andi 3` alignment test | The copied type has no 4-byte fields; copy through a `u8 data[N]` struct (DH3 0x8002BFF4) |
| A call result promoted with `andi 0xFF` and kept in one register | Callee returns `u8` and the local is `s32` (DH3 0x8002DA20) |
| Two loads of the same global pointer around a NULL test | Declare it `struct Task *volatile` (DH2 0x80061F6C `D_801F7548`, 0x80067298 `D_801F758C`) |
| A short-lived value lands in `a0` where ours uses `v1` | It shares a variable with a later value that ends up in `a0` (the colour and the depth `z`, DH2 0x80033F74) |
| `move a3,v1` of a constant address before a loop's entry test, where ours puts it after | Assign the base to a named local after the code that also uses the address (DH2 0x80034A18) |
| Pool slot found, then `ptr` loaded before the two byte stores | Assign `t->vals = ptr[i]` before `t->unk2E`/`t->unk2F`; the scheduler can't hoist the load above possibly aliasing stores (DH2 0x80074304) |
| Two addresses CSE'd from one base (`addiu a3,a1,0x386`) though splat names them separately | They are fields of one object: the pool free counts, used flags and pointer tables at 0x801F6DB8 are one struct (DH2 0x80074304, DH3 0x8007374C) |
| Running sum comes out as `addu v0,v1,v0` then `addiu v1,v0,1` | One expression, `sum = sum + *p++ + 1;`, not `+=` or a separate `sum++` (0x8006994C) |
| `addu a0,a0,s0` (integer first) where pointer arithmetic gives `addu a0,s0,a0` | Hold the old pointer as an integer: `s32 old = (s32)G; f((void *)(size + old));` (0x8001FE84) |
| Looked-up index should stay in `v0` as the return value | `if (match) return voice; return -1;` rather than assigning `-1` to the variable (0x800504B8) |
| `sll 16`/`sra 16` at a call that passes a parameter straight on | The parameter is `s16`; an `s32` parameter passed to an `s16` callee gets no extension (0x8006B188) |
| Global loaded again right after `G++` | Plain `G++; return G;` with a `u16` global already reloads; no `volatile` needed (0x8004FB10) |
| Empty function that still makes a stack frame | An unused local array sized to the frame: `u8 unused[24];` (0x80055EE0) |
| Load of the spawned task's data hoisted above the store of the task pointer | Read the data pointer through a cast, `*(T **)((u8 *)task + 0x1C)`, so it isn't a struct-field load (0x800411E4, as 0x80051960) |
| Stack slot stored, reloaded and decremented (`sh`/`lhu`/`addiu`/`sh`) | A `volatile s16` local counter (0x800391E0) |
| Global pointer copied into a `t` register before a loop | Use the global directly in the loop; GCC hoists the load itself. A local copy changes the registers (0x800391E0) |
| Saved registers numbered in the wrong order for parameters and locals | Assign locals with statements after the parameter-using call instead of initialisers, e.g. `i = 0; flag = 0;` before the loop (0x80023270) |
| Index-to-pointer fixups all load into one register | One reused `idx` temporary: `idx = (s32)f->v[0]; f->v[0] = &verts[idx];` (0x8003219C/0x80054C70 pattern) |
| `bne a1,v0` instead of `bne v0,a1` | Swap the comparison operands (`dec->w != sector->width`, 0x800525F8) |
| `li v0,0` / `li v0,-1` pair in delay slots at the end | `if (a != 'M' \|\| b != 'C') return 0; return -1;` (0x8006A920) |
| Pointer increment scheduled before the counter increment | `for (...; v++, i++)` rather than `i++, v++` (0x8004FB38) |
| `j join` with the value set in the delay slot, store at the join | Identical stores in both branches (`if (c) p->f = 2; else p->f = -2;`); GCC cross-jumps the tails. A preset variable gives `li` before the branch instead (0x8003516C, 0x800403C8) |
| A field compared and then used is reloaded (`lh` twice) | Put a store to the same struct between them in the source (`obj->a = 1; n = obj->b * 18;`); the scheduler moves the store down (0x8005F1F0) |
| `lhu` + `sll 16`/`sra 16` on a global, or two reloads after `x--` | The global is `volatile`; `x--;` as a statement then `if (x == 0)` gives the double reload (0x8003E4E8) |
| `lwl`/`lwr` copy of 8 bytes into a local | `RECT r = D_800A2B14;` / `SVECTOR v = D_800A2B50;` from a `.data` global (2-byte alignment); from rodata (0x8007..., 0x8008...) it is an initializer and needs the rodata split (0x80052E88, 0x8005A42C) |
| Parameter copied to its saved register late, after other stores | Copy it into a local just before first use (`file = arg1;`) (0x8003E77C, 0x8005A42C) |
| `(u16)v >> 8` as `sll 16`/`srl 24` from the sign-extended value | `s16 v = p->f; hi = (v >> 8) & 0xFF;` (0x800689BC) |
| Store order wrong in a block of independent stores | Try every order of the few statements involved; a small script finds it in minutes (0x8006937C, 0x80052E88) |
| Loop over a global pointer's elements with the pointer and other globals loaded once before the loop, no extra address register | Index the global directly, `for (i = 0; i < n; i++) G[i].x += dx;` with `u32 i`. An indexed reference counts as a structure access, so GCC hoists the scalar globals out of the loop; a local pointer copy changes the loop (0x800418DC) |
| Global's full address kept in a saved register (`lui`/`addiu` then `lh 0(s0)`) for a later load and store | Declare it as an array and use `G[0]` (0x8001F0F8, `D_801C1F04`) |
| `lui`/`addiu` then `lhu 0(v0)` for a pad word | `volatile u16` array element, `D_800A32AC[1]`; a `volatile u16` scalar loads `lhu %lo(sym)` directly (0x8001F0F8) |
| Jump table entry for a case below the lowest real value (`addiu +1` before the range check) | An explicit empty `case -1: break;` (0x80021554) |
| Both tests' values computed before the first branch (second subtraction in a delay slot) | Compute both locals first, then one `if (a > N \|\| b > N) return;` (0x8004161C) |
| Unused 8 bytes below the locals in the frame | An unused local `SVECTOR unused;` declared first (0x800290D4) |
| Local array copied from rodata with `lwl`/`lwr` | Works now: write the initializer and delete the rodata symbol's `INCLUDE_RODATA` line, as long as it sits right before the function with nothing emitting rodata in between (0x800418DC, 0x800290D4). The same goes for a small initializer in `.sdata`: delete its `INCLUDE_SDATA` line (0x80036FAC). Don't run `tools/rodata_order.py --write` on `dh1.c` for this: it currently splits `#ifndef NON_MATCHING` wrappers |
| A loop variable shares the register of an incoming parameter (`li a1,3` after the parameter's last use) | Set the variable only after the first test of the parameter: `if (n != 0) { i = 3; do { ... } while (n != 0); }` instead of `i = 3; while (n != 0)`, so the two never live at the same time (0x8005217C) |
| A pointer parameter copied into two more registers before a loop (two extra `move`s) | Advance the parameter itself and derive the other pointers from it: `out = dst; dst = (u8 *)dst + 8; v = (SVECTOR *)((Face *)dst + n); f = dst;` (0x8003219C) |
| Two loops' temporaries in one register where ours splits them | Give each loop its own locals; a local set in two loops is no longer block-local, so local-alloc treats it differently (0x800627B8) |
| The pointer increment before the `jal AddPrim`, the other one in its delay slot | `t = q; q++; p++; AddPrim(ot, t);` instead of `p++; AddPrim(ot, q++);` (0x800627B8, 0x8004D650) |
| A copy into the delay slot of a branch inside a short count-down loop | `k = 4; while (k--) { ... }` instead of `k = 3; do { ... } while (k--);`: same iterations, but the delay-slot filler predicts the inner branch the other way (0x8004D650) |
| A store address kept in its own register that steps by the element size | Store the field in both arms of the `if` instead of through a temporary; GCC merges the two stores at the join and strength-reduces the address (0x800504F0) |
| The next index load not hoisted above the previous address store in a run of vertex fixups | Reuse one `s32 j` index variable for each fixup (`j = (s32)f->v[0]; f->v[0] = &verts[j];`, ...) (0x8003EAE0) |
| A separate register copy of a width value used by several switch cases | Declare it and the derived offsets `s16` (only the low 16 bits are stored); the case order also sets the block order (0x8005704C) |
| No `nop` after an `mflo` | GCC 2.5.7 always writes at least one `nop` after `mflo` unless a code label follows it (`mips_fill_delay_slot`), so the original has control flow there (0x800296F8, unsolved) |
| Count-down loop `addiu a0,s3,-1` / `beq a0,-1` with the `-1` shared with an earlier `== -1` test, `count` kept intact | `for (i = count - 1; i != -1; i--)` (DH3 0x800697A8, 0x800781F8); `while (count--)` decrements `count` itself and `for (i = 0; i < n; i++)` counts up |
| Error path returns the saved value (`move v0,s2`) instead of `li v0,-1` | Put the success path in an `else` and keep one `return addr;` at the end (DH3 0x800697A8) |
| `sw $ra` to a global (caller tracking, DH3 0x80072A40, 0x800724C4, DH2 0x800735F8, 0x8007307C) | Not C: `__builtin_return_address(0)` under GCC 2.5.7 loads from the stack frame instead. `GET_RA(global);` in `include/common.h` (a marked fake, one `sw $31` through an `"=m"` operand) at the point of the store; ASPSX expands it to `lui $at` / `sw $ra` |
| Globals next to each other stay below struct stores (not hoisted above them) | Declare them as one array (`D_800B5EFC[3]`, `D_801DA432[3]` in DH3), like DH1 `D_800A305C` (DH3 0x80072374) |
| Caller passes an `s16` argument computed in a wider type | GCC 2.5.7 does not truncate to the prototype's `s16`; the original writes `(s16)` casts at the call (DH2 0x80062B38, DH3 0x80064308) |
| `u16` field set with `ori 0xFFFF` | Write `0xFFFF` into a `u16` field; `-1` gives `addiu` (DH2 0x80035384, DH3 0x80048B74) |
| Unused 8 bytes in the frame | `s32 unused[2];` (DH2 0x80065430, DH3 0x80028648) |
| Two task pointers 0xC apart, second one reloaded after a store | One array `struct Task *D_801F80B0[]`, elements `[0]` and `[3]` (DH3 0x80024088) |
| `lhu` of the low half of an `s32` global | GCC narrows the load when the result is truncated to `s16`: declare the global `VECTOR` (DH3 `D_801FAE04`, 0x80060A20) |
| Array element loaded once through `$at` (`lui at`/`addiu at`/`addu at,at,reg`/`lw`) and both stored and compared | Read it into a local first: `p = table[i]; obj->f = p; if (p == X)`. Reading `table[i]` twice gives two loads (DH3 0x80051864) |
| Call result compared with a field loaded after the call | Put the call on the left: `if (f(...) > d->unkC)`; `d->unkC < f(...)` loads the field first (DH3 0x80044DE8) |
| `addiu 0x40` on the depth before `sra 3` for the OT index | `ot + ((otz + 64) >> 3)`, not `ot + 16 + (otz >> 3)` (DH2 0x8002B61C, DH3 0x80030B00) |
| Task pointer reloaded after its own `NULL` test | Declare it `volatile` (DH2 `D_801F7548`, 0x800532A4) |
| A global (`otz`, the prim pointer, the `ReadSZfifo` results) is loaded only after a store to a prim field, not hoisted above it | GCC 2.5.7 assumes a struct field store through a pointer cannot alias a plain global, so it hoists the load. Make that store a cast store of a different type, which is not a struct reference: `*(s16 *)&prim->uv2 = tex[4];`. Same for loads (`*(u32 *)&prim->xy0`). A cast to the field's own type is folded back to the field and does not help (DH3 0x8002D5DC, 0x800382A8, 0x8002DFB4; DH2 0x8002CF34). This fits the original using PsyQ `POLY_FT4` (`u8 u0, v0`) and `*(u16 *)&p->u0` stores |
| A copy of the prim pointer is kept in `s2` (set in the delay slot of the buffer-full check) and passed to `AddPrim` | `prim *start = prim;` then `prim++; AddPrim(ot, start); D_800B63AC = prim;` (DH3 0x8002E864, DH2 0x8006C9F4) |
| `prim++` lands in the delay slot of the `otz > 0` test | Put `prim++` inside the `if`, before `AddPrim(ot, start)` (DH2 0x80028408) |
| `tex = base + f->tex + offset` with the offset term added last | Write it in that order; `base + offset + f->tex` reassociates differently (DH3 0x80031548, 0x80031674) |
| A scalar global read as `lui`/`addiu`/`lw 0(v0)` instead of `lui`/`lw %lo` | Declare it as an array and read `*(volatile s32 *)D_X` (DH3 0x80024428, DH2 0x80046658) |
| An 8-byte `lwl`/`lwr` copy from a rodata label that disassembles as the string `"d"` | A local `SVECTOR pos = {100, 0, 0};` (0x64 is `'d'`; DH2 0x80075E28, DH3 0x80075270). A `char` array initializer emits `memset` instead |
| A countdown loop the compiler turns into a pointer compare (`bne a3,t0` against the end address) | `for (i = N; i != -1; i--)`; `i >= 0` keeps the counter and branches with `bgez` (DH2 0x800462F0, DH3 0x80027744) |
| `p->x = p->x + dx` comes out as `addu v0,v0,t2` but the original has `addu v0,t2,v0` | Write `dx + p->x` (DH2 0x800462F0) |
| A 16-bit copy loaded with `lh` and stored with `sh` from an address 2 past an `s32` global | Read the upper half: `D_80169FE4 = D_800B6A6C >> 16;` (DH2 0x80070CFC). A plain `s16` copy always loads with `lhu` |
| `lhu` + `sll`/`sra` for an index read once, and stores after a call kept in source order | `volatile u16` index, `volatile` destinations (DH2 0x80024274). `(s16)` of a plain `u16` folds into `lh` |
| The next pointer stored back after `AddPrim` is computed before the `jal` | `AddPrim(ot, p++); G = p;` (DH2 0x80075900, 0x80041064) |
| A field read once through `arr[i].f` and again through a pointer to the same element | Keep both forms: first test `D_801D9DAC[v].state`, later `p->state` with `p = &D_801D9DAC[v]`; CSE doesn't merge them (DH2 0x80065CB0) |
| An `s32` global returned as `s16` with `lw` + `sll`/`sra` instead of `lh` | Declare it `volatile` (DH2 `D_800B725C`, 0x80046658) |
| A leaf with an 8-byte frame and no call | An unused `u8 unused[8];`, parameter `s32` when it isn't sign-extended (DH3 0x8006899C) |
| `move v0,a0` / `slt` / `bnez` / `move v0,a1` (min or max) | `if (a < b) return a; return b;`, not a ternary or a result variable (DH3 0x80026748, 0x80026764) |
| `abs(v)` copied into `v0` before the `negu` | `s32 m = ABS(v);` then `lim = ABS(lim);` (DH2 0x80024790) |
| A count-down loop over an `s16` that tests `n` first and then the old value | `while (n--)` with `s16 n` (DH2 0x80032D24) |
| A field read again (`lw s1`) after the stores that follow the `+=` | Read it after the first of those stores, not right after the `+=` (DH2 0x800219EC) |
| `xor` into a new register then `move` back | Declare the accumulator `u8` (DH2 0x8005F40C) |
| A range check `addiu +1` / `andi 0xFFFF` / `sltiu` on an `s16` | `i >= -1 && i <= 0x1000` (GCC folds it) (DH3 0x8004DC84); `(u16)i < 24` comes from `i < 0 \|\| i >= 0x18` (DH3 0x80054CE4) |
| A volatile global read without the volatile `lhu`/`sll`/`sra` form | Read it through `*(s16 *)&D_X` (DH3 0x80066B1C) |
| `sll`/`sra` on a call result before it is added or stored to a 32-bit field | The callee returns `s32`; cast at the call, `(s16)f(p)`. A callee declared `s16` is trusted to be extended already (DH3 `func_80028BF0`, 0x8004C828, 0x80059744) |
| A frame larger than the saved registers, nothing stored in it | Unused `VECTOR`/`SVECTOR` locals of the right total size (DH3 0x80022604, 0x8004C828). A leaf with a bare 16-byte frame matched with no local at all (0x80054A04); `if (0) call()` and `u8 unused[16]` gave 32 |
| A global pointer reloaded on every loop pass from an address hoisted into a register | Wrap it in a struct (`D_800B853C.ent[...]`); struct-to-struct accesses can alias the loop's field stores (DH3 0x8002CED0) |
| A frame 8 bytes larger than the original | `(SVECTOR *)&scalar` makes the scalar addressable; some nested `if`s also cost 8. Use real locals and early returns (DH3 0x8003E25C) |
| An `s16` argument passed on without `sll`/`sra` where the original extends it | Cast at the call, `f((s16)(k * 85))` (DH2 0x8004FC84) |
| `lhu` of a constant table scheduled after unrelated struct stores | A plain (non-`const`) `u16` array, read as `[2]` and `[0]`; `const` scalars are hoisted above the stores (DH3 0x8002C58C) |
| `bnez` to the body, fall-through `j` to the epilogue with `v0 = 0` in the delay slot | `if (t != NULL) { ...; return -1; } return 0;` rather than an early `return 0` (DH3 0x80059744, DH2 0x800256A4) |
| A sum kept in `v0` instead of overwriting the argument's saved register | Split it: `k = f(n); k += n;` (DH2 0x80057734) |
| `lh` of the upper half of an `s32` global | `x >> 16` (DH3 0x8006FC14) |
| A struct global's address CSE'd (`la s1, sym+off`) and used at other offsets for neighbouring "globals" | They are elements of one struct array (`Unk8005A018 D_801F77E8[2]`, DH2 0x8004D264, 0x8003D1F8) |
| Two equality tests (`x == 12`, `x == 13`) instead of one unsigned range check | Two separate `else if` statements; an `\|\|` chain or a `switch` both give `x - 12 < 2` (DH3 0x8002AF48) |
| `addu` operand order and registers differ in a loop over a struct array | Index directly, `f[i].field`, rather than `e = &f[i]; e->field` (DH2 0x800348D4, DH3 0x80048360) |
| A pointer copied to a saved register and incremented before a call that takes the old value | A second pointer, `prim = p; p++; AddPrim(ot, prim);` (`AddPrim(ot, p++)` increments after the call) (DH2 0x800493CC) |
| Store order of `a = b = v` | The inner target `b` is stored first; write the chain in the order the stores appear (DH3 0x80046084) |
| A store to a struct field moved below a following load of a plain global (and taken into a branch delay slot) | GCC 2.5.7 assumes an in-struct store can't alias a scalar global; the original wrote it through a cast, `*(u32 *)&t->xy2 = ...` or `*(s16 *)&prim->uv2 = tex[4]`, so the load stays after it (DH2 0x8002D5AC, 0x8002E75C, DH3 0x80034AC8) |
| A load from one pointer scheduled before a store through another (`lw v0,28(s0)` before `sw s0,44(a2)`) | Load into a temporary first: `void *v = owner->vals; d->unk2C = owner; d->unk28 = v;` (DH2 0x80060AEC) |
| A local held in `a0` at a call that seems to take no arguments | The callee takes it: check its first instructions for `a0` (`func_8003BE74`, `func_8004ED7C` take the prim; DH2 0x8002D5AC, DH3 0x80034E24) |
| A timeout counter tested before the decrement (`move v0,s1` / test / `addiu s1,s1,-1` in the delay slot) | `if (n-- == 0)` (DH2 0x80074138) |
| An `s16` copy kept sign-extended in a saved register across a call | The destination is `s32`: `s32 idx = j;` (DH2 0x8003FA60) |
| `lhu` where an `s16` field is subtracted | `(u16)p->unk22` (DH3 0x8003FA90) |
| One shared load hoisted above a sign test that picks a call argument | Two calls, one per sign, instead of `d < 0 ? -k : k` (DH3 0x8003FA90) |
| A branch delay slot left empty although the target's first instruction writes `v0` | The function returns a value (old-style implicit `int`) and falls off the end, so `v0` is live at exit (DH3 0x80026A74 family) |
| Frame 8 or 16 bytes larger than the original with nothing stored there | An unused local of that size, declared where its slot falls (`SVECTOR unused;`, `VECTOR unused;`; DH3 0x8006D988, 0x800224B4) |
| Each field of a global table read through its own `lui`/`addiu sym+off` plus the index | The table is a global array of structs (`extern VECTOR D_801984F0[]`, `D_801984F0[n - 1].vx`); a pointer cast or `&scalar` indexing shares one base register (DH3 0x800504A4) |
| An error path placed after the success path's `return 0` | `goto error;` with the error code at the end; GCC 2.5.7 keeps source order and threads each failing branch to the right block (DH2 0x80071A08) |
| `move s1,v0` after a computed value that is compared right away | The variable is `s16` (DH2 0x8006684C, DH3 0x80045B60) |
| A store placed between a call and the read-modify-write that uses its result | Keep the result in an `s32` temporary: `d = f() - 0x40; x.a = r; x.b += d;` (DH3 0x800669C0) |
| `divu` on a `u16` field | `p->tile / 60U`; a plain `/ 60` divides the promoted `int` signed (DH2 0x8004816C) |
| A wait loop that reloads a scalar global with `lw %lo(sym)` | Declare the global `volatile` file-wide (`D_800A31F4` in `dh1.c`, 0x8001F37C); the `*(volatile s32 *)&x` cast gives `addiu`/`lw 0` |
| A global read again for its last uses although a copy was taken earlier | Use the global directly there; a local that only copies a global can be replaced by the memory read (DH1 0x8001F37C) |
| `sll 7`/`sra 13` kept instead of one `sra 6` | GCC drops the pair when it knows the value is sign-extended; `x -= k; ABS(x) << 7 >> 13` on an `s32 x = (s16)z` keeps it (DH3 0x8002D98C) |
| `$gp` stores to a small global and `lui`/`addiu` for its address in one function | Normal: ASPSX expands `la` to `lui`/`addiu` even for `.sdata` (DH3 0x80027794 `SVECTOR D_800B5588`) |
| `lh` then `sra 5` from the sine table, where `s >> 5` gives `lhu`, `sll 16`, `sra 21` | Write the scale as a fixed-point product: `x -= (s * 128) >> 12` (DH1 0x800358F0) |
| `lui`/`lw %lo(sym)` and `lui at`/`sw %lo(sym)` for a read-modify-write of a global that was declared an array | Declare it a scalar; `D_800B6FEC[0] \|= m` keeps the address in a register (DH2 0x8006DE18). The array form is right only for loads that must stay below struct-field stores |
| A global load kept below a store through a pointer although it reads a different symbol | The global is an element of an array (`D_801D70F0[59]`, not `D_801D71DC`), so it counts as possibly aliasing (DH1 0x800358F0) |
| `addiu` of a field offset in a register that is used for one store after a branch | A local pointer to an embedded struct (`s = &obj->a.sub; ... s->type = k;`); its uses in the first block fold into the base register (DH1 0x800358F0) |
| An 8-byte `lwl`/`lwr` copy from a `.sdata` item that another function also reads | A struct assignment from a global (`Tbl tbl = D_800A2A88;`), not a local array initializer (DH1 0x800358F0) |
| Original serialises a run of index loads through one register (`lw a0` ... `lw a0`) | One local reused for every load (`idx = f->v[0]; f->v[0] = &verts[idx]; idx = f->v[1]; ...`; DH2 0x8007608C) |
| An absolute value computed in `v0` (`mfhi v0; bgez; negu v0,v0`) where an `if (r < 0) r = -r;` copies it to another register first | Write it as `?:` inside the expression: `r = x % 6; return (r < 0 ? -r : r) + 10;` (DH3 0x800672F8, 0x8003ABF0) |
| `(g + 1)` kept as its own `addiu` before adding a call result, where GCC otherwise gives `(f() + g) + 1` | Cast the inner sum: `g = f() + (s16)(g + 1);` blocks the reassociation (DH3 0x800672F8) |
| A value set in a register in both arms of an `if` and used by a call after the join | Both arms ended with the same call in the source; cross-jumping merged the identical tails (`o->x = d * 180; f(o, d); o->y = 0;` and the same with 260; DH3 0x8002A1D0) |
| `lh` kept for a `s16` global shifted left and added to a field, where `g << 5` gives `lhu` | Write the scale as a product: `o->f += g * 32;` (DH3 0x80064CD8) |
| A call argument taken from the register just stored to a global instead of reloading the global | A local holds the value: `x = tbl[i]; G = x; f(o, o->f, x);` (DH2 0x80051048) |
| A volatile counter read back after its increment and the value unused | Normal for `volatile`: `D_800A31F4++;` stores then reloads (DH1 0x8001FE30) |
| Every field of a global table element gets its own `lui`/`addiu %lo(sym+off)` and `addu` of the index, where a cast gives one hoisted base register | Declare the global as an array of the element struct (`extern Unk8018CDD4 D_8018CDD4[];`) and index it directly; keep byte-offset users as `(u8 *)D_8018CDD4 + off` (DH3 0x80063C4C, DH2 0x80062400) |
| A global's load kept after a store through a pointer, in source order, where ours is hoisted above the store | The global is a field of a struct: two scalars 8 apart are `VECTOR` `.vx`/`.vz` (`D_800BA208`), and GCC 2.x won't move a struct-field load past a struct-field store (DH3 0x800558FC) |
| `lh` then `sra 1` from a sine table where ours gives `lhu`/`sll 16`/`sra 17` | Write the radius out: `(D_80094174[a] * 0x800) >> 12`, not `>> 1` (DH3 0x8004D70C) |
| The value before a post-increment kept in another register (`move s1,s2` early), then the increment | `AddPrim(ot, t++)`, or save the first prim: `TILE *p = t; ... t++; AddPrim(ot, p);` (DH2 0x8005D2DC, DH3 0x8002B404) |
| A tail call setup duplicated per branch with only the `jal` shared | Separate calls in each branch; GCC cross-jumps only the identical tail (DH3 0x8006E128, 0x80044C38) |
| A function returns whatever is in `v0` on one path (an `sltiu` result) | The original falls off the end without `return` on that path (DH3 0x800564EC) |
| One word tested with `lw` while its two halves are read and written with `lh`/`lhu`/`sh` | A union of an `s32` and two `s16` (the voice fade speeds: `fade.any`, `fade.d.pan`, `fade.d.vol`; DH2 0x800669A0, DH3 0x8006902C) |
| A task pointer global (`D_801F80BC`, `D_801F8104`) reloaded after its null test, its address hoisted into a saved register, or its load kept after a struct store | Read it as an element of the task table: `D_801F80B0[3]`, `D_801F80B0[21]` (DH3 0x8004D2D0, 0x8005AB70) |
| `lh` of a global where ours gives `lhu`, in `x += g << 5` | Write the multiply, `g * 32`: with the shift, GCC sees only the low 16 bits are needed and narrows the load (DH2 0x800634FC, 0x80063004) |
| Both tests computed (`xor`/`sltiu`, `srl 31`) and joined with `and`, then one branch | A non-short-circuit `&`: `if ((best == 0x3FFFFFFF) & (v->unk15C < 0))`; `&&` branches twice (DH2 0x80054C68) |
| `srl` where the original has `sra` in `((i >> 3) & 7) * 4` | Write the folded form, `(i >> 1) & 0x1C` (DH2 0x8004AE48) |
| `a = b = x` stores in the wrong order | GCC stores the inner target first: swap the two (DH2 0x8004AE48) |
| An `int` argument sign-extended (`sll`/`sra`) at each signed use but stored with plain `sh`, and `x++` kept in a second register | An old-style definition with `s16` parameters (DH3 0x8004DF04) |
| The parameter register itself advanced in place (`addiu a1,a1,8`) and a copy kept for the header (`move v1,a1`) | Reassign the parameter: `dst = (Model *)f; f = dst->faces;` with `f` the parameter, or `f = (Face *)((u8 *)f + 8)` (DH2 0x80031DA8, 0x80031FBC) |
| A loop's strength-reduced pointer built from the source pointer (`t2 + 0x12`) where ours folds it into the original argument (`a0 + 0x26`) | Advance a word pointer parameter: `n = src[3]; nv = src[4]; src += 5;` (DH2 0x80031FBC, DH3 0x8003A440) |
| A second loop counter copied from a count that stays live (`beqz t6` / `addiu a3,t6,-1`) | `i = nv; while (i-- != 0)` instead of `while (nv-- != 0)` |
| A clear loop's counter (`addiu`/`andi 0xffff`/`sltiu`) in the same odd register (`t0`) as a later `s16` loop counter, ours in `a0` | Reuse the later counter for the clear: `j = 0; do { *p++ = 0; j++; } while ((u16)j < 0x59);` instead of a separate `u16 t` (DH1 0x8003D280) |
| Several indices loaded through one register (`v1` or `s0`) across a face loop | One `s32 k` reused for every index: `k = f->v[0]; f->v[0] = &verts[k]; k = f->v[1]; ...` (DH3 0x8003A440, DH2 0x8003239C) |
| `lh` then `sra` where ours narrows to `lhu`/`sll 16`/`sra 16+n` for a value stored to 16 bits | Write the shift as a product: `(v.vx * 0x800) >> 12`, `(tbl[a] * 16) >> 8` (DH2 0x8004EB78, 0x80024EBC, DH1 0x800328C0, DH3 0x8006D6A4) |
| `ori` versus `addiu` for a `+ 0x1F` on a value whose low bits are zero | The original wrote `v | 0x1F` |
| A range test folded to `addiu`/`sltiu` where the original has two compares | Separate statements: `if (x == 0xC) continue; if (x == 0xD) continue;`; a `switch` folds too (DH3 0x8005D3DC); for `a >= lo && a <= hi` use two early returns (DH2 0x80051FD0) |
| `bgez`/`nop`/`negu` for an absolute value, where ours fills the delay slot | A ternary: `(k < 0 ? -k : k)`; `if (k < 0) k = -k;` schedules differently (DH3 0x80042D10) |
| An argument loaded into `a0` early and the callee called with no visible use of it | The original passed a leftover argument to a function defined without parameters: `void f() {...}` called as `f(p->data)` (DH3 0x8004234C) |
| A call's string argument reaching `a2` straight from `v0` in each case of a `switch`, with only the rest of the call shared | Write the whole call in every case; GCC cross-jumps the identical tail (DH3 0x80064884) |
| `jal` result tested with `beqz v0` and no `sll 16` although the callee returns `s16` | The caller saw an `int` declaration: make the prototype (and the definition, when its body is unchanged) return `s32` (DH3 0x80048D54) |
| Two stores of the same small array (`s16 dx[4] = {...}`) copied from `.sdata` with `lwl`/`lwr` right after the function | Local initializers: write them in C and delete their `INCLUDE_SDATA` lines (DH2 0x8004DB64, 0x80040054) |
| A 16-byte gap below the locals that nothing uses | An unused local, `VECTOR unused;` or `SVECTOR unused;`, declared before the others (DH3 0x80021518, DH2 0x8004EB78) |
| `sll 16` before `beqz`, or `sll`/`sra` before a compare, on the result of a callee the file declares as returning `s16` | Cast at the call anyway: `if ((s16)func_8003C838(p))`; the cast is not dropped (DH3 0x8003E92C) |
| A caller declares `T f(void)` and calls with no argument, but the definition takes one | Write the definition old-style, `u8 func_80024864(v) SVECTOR *v; {`, and give the caller `T f();` (DH2 0x80024864) |
| Loads for a test scheduled before a local initializer's `lwl`/`lwr` copy | Put those locals' initializers first in the declarations: `s16 dx = ...; s16 dz = ...; SVECTOR sv = {0, 0, 0, 0};` (DH3 0x80058D48) |
| A task's `func = saved` tail shared through a jump with a register reused from the top | The original wrote the statement in both places; GCC cross-jumps them (DH3 0x8006995C, not yet matched) |
| `lhu` and `sll 20`/`sra 20` for a 12-bit angle difference | `((s16)(a - b) << 20) >> 20` (DH3 0x8003E67C) |
| A value read with `lhu` into a saved register across a call, then sign-extended after it, and the same register reused for a later result | One `s32` variable for both, the first read as `(u16)p->pos.vy` (DH3 0x8003D9F8) |
| `D_801F7D50` load hoisted above a struct-field store (`obj->unkD4 = 0`, `obj->unkE2--`) in ours, kept after it in the original | `D_801F7D50` is now a one-field struct (`D_801F7D50.unk0`); a plain scalar may move past struct stores, a struct read may not (0x80047F7C, 0x800483C8) |
| Callee returns `s16`, but the caller sign-extends the result right after the call | Store it in an `s32` local (`s32 step = func_80045EF4(...)`): the conversion to `int` needs the `sll`/`sra`, an `s16` local doesn't (0x80047F7C, 0x800483C8) |
| A global load moved above `t[0] = 0` in the original but not in ours | `t` is a pointer to a small struct (`t->unk0 = 0`), not `s16 *`: pointer-indexed stores may alias globals, struct-field stores don't (0x80047F7C) |
| 32 bytes of unused stack after the locals | An unused `MATRIX` local (0x800369FC); 24 bytes: `SVECTOR unused[3]` (0x800483C8) |
| Inner loop entered with `j` to the test at the bottom, loop-invariant sign-extensions left inside | The original wasn't seen as a loop by GCC: a `goto` loop (`goto check; loop: ... next: j++; check: if (j < n) goto loop;`) gets this shape (0x8004121C, not yet matched) |
| Registers only: an outer search loop's index and its entry pointer swap registers (`t0`/`a3`); the C uses `next:` / `goto next` and `goto found` | Write the outer loop as `while (1) { ... i++; }` and do the found case (`call; return -1;`) inside the inner loop. A label loop isn't a loop to GCC's loop pass, so its registers get different priorities (0x80067EA0) |
| Sum of two `abs` values: both sign-extensions (`sll`/`sra` 16) come after the second `abs` branch, all four loads first | Assign each `abs` to an `s16` local and return the sum (`s16 dx = abs(...); s16 dz = abs(...); return dx + dz;`). Casts inside one expression, `(s16)abs(..) + (s16)abs(..)`, extend the first value before the second difference (0x8002A3C4) |
| Angle step: `andi v0,a1,0xfff` in the delay slot of the range test's `beqz` and a second `andi` after the `subu`/`addu` pair; the parameters are used without `sll`/`sra` | `int` parameters (fix the prototypes too), an early `if (ABS(d) <= (s16)step) return to & 0xFFF;`, then a separate result variable `r = from -/+ step; return r & 0xFFF;`. Assigning back to `to` merges both paths into one `andi` (0x80043814) |
| `sll v0,v0,16` (no `sra`) after a call to an `s16` function, right before `beqz v0` | The result went through an `s16` local: `s16 found = f(...); if (found)`. Testing `if (f(...))` directly skips the shift (0x80063E0C) |
| `return -1` fall-through with `j` to the epilogue in the middle, the work after it | `if (dist <= 200) { ...; return 0; } return -1;` with the distance in an `s16` local. `if (dist > 200) return -1;` first puts the `-1` block at the end (0x8004C104) |
| A copied field's store sits in a later call's delay slot, its load with the other copies | Keep the copy in natural field order (`rot.vx`, `rot.vy`, `rot.vz`); the scheduler sinks the last store by itself. Moving the assignment down to the call puts the load there too (0x80039778) |
| `0x400 - (ad - 0x400)` kept unfolded (`addiu a2,a1,-0x400` in the delay slot of the range test, then `subu`), where ours folds it to `0x800 - ad` | Compute the inner part before the `if` in its own variable (`s32 over = ad - 0x400; if (d > 0x400) r = 0x400 - over;`). Combine folds constants only within one basic block; the delay-slot filler moves it down afterwards. The wrapped angle was an `s16` (`s16 d = ang << 20 >> 20`) (0x800508F0) |
| Unused 16-byte stack copy from rodata at the top of a function | A local initializer, `s32 unused[4] = {0x2000, 0x2000, 0x2000, 0};`; delete the rodata item's `INCLUDE_RODATA` if nothing else lies between it and the function (0x8004D650, not yet matched) |
| `addiu v0,v0,0xff` before an `sb` of a `u8` counter | The source adds 255, `c += 0xFF;`. `c--` gives `addiu v0,v0,-1` (0x80032FD8) |
| Two `s16` values stored to fixed stack slots 4 bytes apart and reloaded with `lh`, never address-taken | They are fields of a struct local (`SVECTOR mid; mid.vx = ...; mid.vz = ...;`). GCC 2.5.7 keeps struct locals in memory, plain `s16` locals go to registers (0x800385F4) |
| Loop end `move v0,sN` / `bnez v0` with `addiu sN,sN,-1` in the delay slot | `do { ... } while (i--);`: the old value is tested, so the body also runs for 0. m2c prints it as `i -= 1; while (i != 0)` (0x8005A670; 0x8004AF54, 0x8004CCE8) |
| 8 bytes of unused stack after `s32 params[6]` | An unused `SVECTOR` declared after `params` (0x80048BD4) |
| Case bodies of a `switch` laid out out of order (1, 3, 2, ...) | Write the cases in that order in the source (0x80048BD4) |
| Sound parameters: `params[3] = 0x400` stored, then overwritten with `D_801C1EF6 + 0x400` | `params[3] = 0x400; ... params[3] += D_801C1EF0.unk6;` (0x80039F98, 0x80039B80) |
| A global load kept after struct-field stores in the original, hoisted above them in ours | The global is a field of a struct or an element of an array, not a scalar: 0x801C1EF0 is a struct of `s16` settings (`.unk6`, `.unk8`, `.unkA`), 0x800A61B0 is `s16 D_800A61B0[]` (0x80039F98, 0x80046030) |
| A global's address kept in a saved register (`lui sN; addiu sN`, then `lh 0(sN)`) | Several reads of one struct field (`D_801C1EF0.unk8`), not a scalar (0x8005D1B4) |
| `func_80023E80(obj, &x, &x)` with `x` at a stack slot that other code also stores to | The out-pointer is a real `s16` local (`tmp`, `next`) used elsewhere, not a separate dummy (0x800666C4, 0x80039B80) |
| An out-pointer local sits 8 bytes higher than in the original, above an unused local declared after it | A scalar whose address is taken gets its stack slot only when GCC reaches the `&x`, so every local declared earlier is placed first. An array gets its slot at the declaration: `s32 tmp[2]` passed as `tmp` (0x8003A8A4) |
| `x = f(); x = ((x - (a + b)) << 20) >> 20` with `lhu` of `a`, `b` and no `sll`/`sra` on `f()` | Two statements: `x -= a + b; x = (x << 20) >> 20;`, or an `s16` temporary for the difference (0x800666C4, 0x8004566C) |
| `obj->unk10A` loaded before an `abs` branch | `if (obj->unk10A > ABS(d))` (0x8004566C) |
| `addu v1,v0,v1` operand order with a `- 2` folded the wrong way | `func_8001E9DC(4) + (s16)(obj->unkE6 - 2)` stops GCC reassociating the constant (0x8004566C) |
| Fields of `obj+0x114` (or `+0x2C`) read through a saved register | A sub-struct pointer set at the top, `route = (T *)&obj->unk114;`; keep the fields the original reads off `obj` as `obj->...` (0x8004566C, 0x80046030, 0x8003614C, 0x8005B6AC) |
| Two `func_80042538` calls where ours has three | Each case ends `f(...); break;` and the shared case comes last in the `switch`, so GCC cross-jumps the tails (0x8003614C) |
| `move a0,s0` in an empty callee's delay slot | The callee takes the object: `void func_8005CA3C(Unk8005B554 *obj) {}` (0x8005D1B4) |
| `step = (a << 12) / b` result in a saved register, then moved to `a2` | `step = ...; step = func_800296F8(x, 1, step);`, one `s32` variable (0x8003A8A4) |
| A 16-byte gap between two stack locals | The first one is a `VECTOR` (passed with a cast) or an unused `VECTOR` follows it (0x8003B04C, 0x8004566C) |
| A function whose table comes from C after a C-owned initializer lands 4 bytes early | The original pads the table to 8 bytes; needs the file split (NON_MATCHING 0x8005D1B4) |
| `j` to the instruction right after its own delay slot, which holds a copy of that instruction | The tail after the `if` is written out in both arms; GCC cross-jumps them and fills the slot from the target (0x8003A8A4) |
| Two `jal`s to the same function at the end of an `if`/`else`, where ours has one after the join | The call is written in each arm; the stores before it differ, so nothing merges (0x80050A98) |
| `sll sN,sN,8` in a branch delay slot before an `if`/`else`, `or` with the shifted value inside a loop | An `s32` local shifted once before the `if`: `glow <<= 8;`, then `f->flags = glow \| (u8)f->flags;` (0x80050A98) |
| A constant compared in an `if` and passed later is kept in an `$s` register in ours, reloaded with `li` in the original | An extra `else if` arm identical to the `else` (`else if (obj->unkF4 == 3) speed = 0x50; else speed = 0x50;`): it merges away but ends CSE's block (0x8004475C) |
| A loop whose test stays at the top, with the exit test at the bottom jumping back to it | `do { if (!(cond)) break; ... } while (!(x & 0x80));`; a `while (cond)` gets rotated (0x80050A98) |
| A store narrower than the field's declared type (`sb` where the struct says `s16`), with the instructions around it scheduled differently | The field really is that narrow: split it (`u8 unk0; u8 unk1;` in place of `s16 unk0;`) when nothing reads it as the wider type. 0x8005CA44 was filed as a scheduling problem until the width was fixed |
| `main` starts with a `jal` to a short PsyQ function that runs a constructor list once | Leave the call out: GCC 2.x inserts `jal __main` itself at the top of any function named `main`, so writing the call adds a second one (0x8001E470; the callee is named `__main` in `config/symbol_addrs.<exe>.txt`) |
| A jump table in the original where ours compiles the `switch` to compares; the table's first entry shares the default's target | List that value with the default, `case 1: default:`. GCC 2.5.7 builds a table only from five case values (a range counts two), so the extra label tips it over (0x80044E9C) |
| A frame 8 bytes larger than ours, nothing stored in the gap, an address-taken `s16` local at the bottom | One unused `s32` local declared before it; arrays and structs (`SVECTOR`) push the other local up instead (0x80044E9C) |
| A sign-extended argument's `sll`/`sra` keeps the delay slot of the next argument's load, where the original fills it with an `addu aN,zero,zero` | Make the other `s32` argument local `s16` (`s16 speed`), so it needs no conversion at the call (0x80044E9C) |
| A prim's halfword UV store sinks below later global loads (into a branch delay slot), where the original keeps it with the other prim stores | Split the field into `u8 u3, v3` and store through `*(u16 *)&prim->u3`: a cast pointer store is not marked as a struct access, so the scheduler can't move it past scalar global loads (0x8002FB4C). The same raw store `*(s16 *)((u8 *)d + 0x320) = v` keeps a field store above a following global store (0x80063E0C) |
| A `u16` field multiplied in place (`f *= 44`) is loaded first in the target but last in ours, and a `u16` local adds an `andi 0xFFFF` | Read it first into an `s32` local and store `(u16)t * 44`: the local moves the load up, the cast drops the extra zero-extension (0x800247D4) |
| A function from an action table reads its index from `a2` and loads into `a1` freely | It takes the table's common signature with an unused middle argument (`obj, s16 idx, s16 type`, like its neighbours in `D_8008011C`); then try the order of the trailing field copies (0x80059540) |
| An address-taken `s16` local sits 8 bytes lower than ours with the frame size equal; extra unused aggregates only move it up | Aggregates get their slot at their declaration, an address-taken scalar only when `&x` is first expanded. Declare the unused aggregate in an inner block (`if (...) { SVECTOR unused2; ...}`) so it is placed after the scalar (0x8003A48C) |
| Every local sits a fixed amount higher than ours (frame larger by the same amount), nothing stored in the gap | An unused aggregate of that size declared first, below the others (`SVECTOR unused[5];` for 40 bytes, 0x800620A8; `SVECTOR unused[3];` after a struct local for 24, 0x80042DD0) |
| A leaf function's unused `char` arrays give a frame 8 bytes too big | Char arrays after the first are word-aligned, so size the padding array to land on the original frame (`char nl[2]; char pad[0x98];` for 0xA0 of locals, 0x80041AB4) |
| A `short` stack argument is loaded only where it is used, the original loads it into a saved register in the prologue | Declare that parameter `s16` (and the callers' prototype with it); GCC then promotes it at entry (0x800620A8) |
| Two field loads per case come before a store through an argument pointer in the target, after it in ours | Read them into `s16` locals at the top of each case (`fx = p->x & 0xFF; fz = p->z & 0xFF;`) and test the locals; the load order then follows the source and the pointer store can't move above them (0x80023E80) |
| A `return 0` in a nested `if` becomes a branch to the end with `v0 = 0` in the delay slot, where the original falls through to `j end` and branches to a shared `return res` | The two halves are one `if`/`else` that both fall through to a single `return res;` at the bottom (0x80023E80) |
| `x = a + b - ABS(x)` puts a `move` of `x` in the `bgez` delay slot, where the original negates in place (`bgez`/`nop`/`negu`) with `a + b` computed before the branch | Store the result in a new variable, `ox = xr + e->w - ABS(dx);` (0x80041AB4) |
| Grid fields addressed from `%lo(D_800A79F2)` (the `x` field) in the original, from `D_800A79F0+0x1C` (`cells`) in ours | Compute the indices into locals first, `gx = (probe.x >> 9) + D_800A79F0.x; gz = ...; cell = D_800A79F0.cells + D_800A79F0.w * gz + gx;`: the first field referenced becomes the base (0x80042DD0, 0x80041AB4) |
| An `int` flag parameter's copy to a saved register (`move s7,a2`) sits among the first loads where the original has it a few slots later | Copy it into an `s16` local at the top (`st = strict;`) and test `st == 0`, not `(s16)strict == 0` (0x80042DD0) |
| A `s32` flag local tested against -1 without `sll`/`sra`, and a pointer computed before the test that the original computes in each branch | `s16` flag, and repeat the pointer computation inside both branches (`tex = ...` in each, 0x80051DF8) |
| The prim pointer is bumped in its own register (`addiu s0,s0,40`) and then stored to `D_800A3374`, where ours computes `s0 + 40` into a temporary | `p++; D_800A3374 = p;` rather than `D_800A3374 = p + 1;` (0x80051DF8; 0x8002B4C0 is the other way round) |
| A table row's address (`(side - 1) & 3`, `sll`, `addu sp`) computed after the first stores that use the row before it, where ours computes both row pointers up front | Index the table inline (`off.v[(side - 1) & 3][0]`) instead of keeping `s16 *` row locals (0x80056C94, 47 to 11 lines) |
| One counter reused for several `while (n--)` loops over different arrays, with registers off throughout | A second counter for the later loops (`k = m->nverts; while (k--)`, 0x80054C70) |
| Table base `D` read twice (path pointer and a count) gets the wrong register, and a store scheduled before an earlier one | Compute the pointer first through a copy (`path = D; path += ((s32 *)D)[ofs];`), then the count read; keep a constant store after the loads it follows in the source (0x80047B68) |
| A flag parameter tested once after a long loop (`sll v0,a1,16` / `beqz`) stays in its argument register in the original, while ours copies it to `s0` and gives `a1` to a constant hoisted out of the loop (`li a1,-1`); results computed from min/max locals land in those locals' registers | Narrow the parameter in a statement of its own, `center = (s16)center; if (!center) return 0;`: the extra set and use raise its allocation priority above the hoisted constant, and combine still folds it to `sll`/`beqz`. Reuse the min/max locals for the results (`minx = (minx + maxx) >> 1;`), and type the pointer parameter directly (`ModelHdr *m`) so its copy is scheduled first (0x80054C70) |
| A `switch` with cases 1 to 4 comes out as a compare chain, where the original has a jump table indexed from 0 (`sltiu 4 < v` to the default) whose entry 0 is the function's return | Add `case 0: return;` (0x800514D8) |
| A loop reads `0($s2)` every pass and never adds to `$s2`, while ours fills the branch delay slot with `addiu s2,s2,12` | The original never advances the pointer (a bug in the game): drop the `v++` from the loop (0x8004FB78) |
| A zero-initialised counter's `move` comes after an array initializer's `lb`/`sb` copy | Declare it before the array: `s16 n = 0;` above `char nl[2] = "\r\n";` (0x80041AB4) |
| A global pointer tested and then dereferenced lands in an argument register (`lw a1`) where the original uses `v0` | Drop the named local and read the global twice, `if (G.p != NULL) { x = G.p->f; ...`; CSE reuses the first load as a short-lived temporary (0x800583AC) |
| Several `s16` globals at neighbouring addresses (DH1 0x801D2096..0x801D20AB) with diffs all through the functions that use them, and one of them reaching the block through a base register | Declare them as one struct (`Unk801D2096`, 11 halfwords) and rewrite every use, matched functions included; `make check` shows whether the matched users still agree. It took 29 to 142 lines off five DH1 functions at once; the last differences in func_800685FC were then the order of its stores (0x800685FC) |
| `bgez v / nop / negu v,v` on an already sign-extended `s16` field with no `sll`/`sra` after it, and one more spill slot in ours | No `s16` temporary for the absolute value: pass `x < 0 ? -x : x` straight to the call (with an `s16 a` the negation is re-extended). A call result that the original narrows with `sll 16` / `sra 16` before adding to it: cast the call, `(s16)func_8001E9DC(0x100) + 0x380` (0x80057A10) |
| A short-lived pointer (loaded, read a few times, no call in between) sits in a saved register that an earlier pointer of the same struct type used, and the two functions-wide registers are swapped | It is the same variable reassigned, not a second local: `obj = (Unk8005B554 *)D_801F7D50.unk0->vals;` for the player whose stats are copied. Before that the two locals had different struct types for the same object (one with `pos`/`rot`, one with the stat fields); one type for both made the merge possible (54 lines to 1, 0x8005DB40) |
| A result assigned to an address-taken local (`&tmp` passed later) is stored to its stack slot in ours, not in the original | Only the first of the two dead calls assigns `tmp`; the second is a plain call statement (0x8005DB40) |
| The function itself scores 0, but its local array initializer (`s16 anims[5] = {...}`) is read from an earlier address than the original's | Another function in the same C file has an identical initializer, and GCC emits one copy per file and shares it. The original functions were in different files, so the two belong in separate files: 0x8005CD6C, which shares with 0x80039858, matched once `src/dh1/end.c` was split off |
| Several globals that one function reaches as offsets of one register (`addiu v1,s1,-0x2c` where `s1` holds the address of another global) | They are fields of one symbol: GCC only derives one address from another when both are offsets from the same symbol. DH1 0x801D2068..0x801D20AB is one record (`Unk801D2068`: totals, four counters, `History`, the stats) |
| A loaded byte compared through a copy (`move v1,a0`, then `beq v1,..`/`slti v1,..`) while the original register is used once more for a table index, and ours reloads the byte or keeps the copy alive too long | Compare the local itself and change it in place before the index: `if (c != ' ' && c <= '9') { c -= '0'; u = digits[c][0]; }` (DH1 0x800540F4). The in-place update gives `c` a second value, so GCC splits the compare into a copy. Same symptom on an `n * 2 + 1` / `n * 2` index pair: compute `ofs = n << 1; cnt = ofs + 1;` (DH1 0x8003A48C) |
| An absolute value computed as `move vX,x` in a `bgez` delay slot and `negu vX` on the copy | That is GCC's built-in `abs()`, which `dh1.c`, `dh2.c` and `dh3.c` allow (they build without `-fno-builtin`); the `ABS()` macro and `if (x < 0) x = -x` negate in place. Beware `ABS(a - b[i % 4])`: the macro evaluates its argument twice (DH1 0x80042570, 0x80041C48) |
| A type test as a compare tree (`slti 16`, `slti 14`, `beq 11`) where ours has `addiu -14` / `sltiu 2` | The source is a `switch` with fall-through cases (`case 0xB: case 0xE: case 0xF: case 0x11:`); an `\|\|` chain of `==` folds neighbouring values into a range test (DH1 0x8004E570) |
| Elements of a global array stored as `lui`/`sh %lo(D_X+N)` per use where ours keeps the base in a register | The source indexes the array by name with a constant (`D_800A61B0[11] = -1`), not through a local pointer `flags = D_800A61B0` (DH1 0x8003C1C4) |
| A flag store reuses the register just loaded with -1 (`li s0,-1` / `sh s0,flag`) | Set the local first and store it: `fire = -1; D_800A61B0[11] = fire;` (DH1 0x8003C1C4) |
| A search loop entered with `j` to its test, the array base hoisted out of it | A `while (!found(n))` loop with the test at the top; `while (1) { if (found(n)) break; ... }` keeps the test in the body (DH1 0x8003C1C4) |
| A texture entry address recomputed from `D_800A3154` at each group of uses | The source repeats `(u8 *)D_800A3154 + idx * 0x2C` instead of keeping a `tex` pointer (DH1 0x8004E570) |
| An array of bullets read as `lui`/`%lo(D_X+field)` with the index in a register at each use | The source writes `D_800A7A20[i].field` throughout instead of a pointer `b = &D_800A7A20[i]` (DH1 0x80037D64) |
| A pointer into an array tested for NULL before its first field (`addu v0,base,off` / `beqz v0`) | The source tests the address too: `if (&def->items[i] == NULL \|\| def->items[i].text[0] == 0)` (DH1 0x8005543C) |
| A flags argument held in `a2` for the first tests and copied to another register later, ours copies it at once | Declare the parameter `u16` (`u16 flags`): GCC narrows it once at entry instead of masking a `u32` at each use (DH1 0x80056C94) |
| A then-block ends with `j` to the very next label, and the branch before it takes its delay slot from the code after that label | The original has an `else` there: `if (a == b) { ... } else { step = 0; }` instead of `step = 0;` before the `if` (DH1 0x80065110) |
| A sub-struct pointer `addiu s1,s0,0x114` lands in the delay slot of the second of two tests (`beqz e` / `bnez e->f`) | Set the pointer between the two tests: `if (e != NULL) { es = &e->sub; if (e->unk12C == 0) {` (DH1 0x80065F10) |
| A flag variable gets an earlier saved register than longer-lived values | Initialise it at its declaration (`s16 landed = 0;`): the longer live range lowers its allocation priority (DH1 0x8005ABA8) |
| Table entries loaded before two constant stores into the struct the result goes to | Read them into temporaries first (`ox = dx[dir]; oz = dz[dir];`); GCC won't move the loads above stores that may alias (DH1 0x80047B68) |
| A store fills a load delay slot in the original but is hoisted earlier in ours | Write the store after the statement whose load it follows: `r.vx = 0; r.vy = p->angle; r.vz = 0;` (DH1 0x8004B63C) |
| A search loop tests the element first and the bound after, with no test before the first pass | `for (i = 0; i < 32; i++) { if (a[i].life == 0) break; }`; putting both tests in the `for` condition checks the element twice (DH1 0x8004B63C) |
| A skip test at the top of a loop body takes the counter's `addiu v0,sN,1` from the loop end into its delay slot, where ours leaves a `nop` | `for (i = 0; i < 32; i++) { if (p->life != 0) { ... } }` instead of `i = 0; do { ... i++; } while (i < 32);`: same iterations, but (probably through the `for` loop's notes) the delay-slot filler then fills the skip branch from its target (DH1 0x8004B63C) |
| A local array 24 bytes higher than ours with 8 more bytes after it | Unused locals both before and after it: `VECTOR unused; SVECTOR unused2; s16 sxy[2]; SVECTOR unused3;` (DH1 0x8004B63C) |
| `obj + 0x114` computed once at the top and copied to a second saved register | Two pointer locals initialised at their declarations, one for the stores and calls, one for a later read (DH1 0x8003DB38) |
| Loop counter copied before the decrement and the copy tested (`move v0,s6` ... `addiu s6,s6,-1` in the delay slot) | `do { ... } while (i-- != 0);`, which runs one more pass than `--i` (DH1 0x8005E55C) |
| Two 8-byte constants copied to the stack with `lwl`/`lwr` and never read | Unused initialised locals before the used ones, `SVECTOR offset = { 0, 0, -3200, 0 }; SVECTOR zero = { 0, 0, 0, 0 };`; tag both constants `// in C` and remove their `INCLUDE_SDATA` lines (DH1 0x8005E55C) |
| A global loaded before three constant stores, its store sunk into the call's delay slot | Assign that field first: `obj->unk20 = D_801D7184.unk0;` before the constant stores (DH1 0x8005963C) |
| Frame short by 8 or 16 bytes above a local array | An unused `SVECTOR`/`VECTOR` declared after the array (DH1 0x8005963C, 0x8004667C) |
| Several cases jump to one copy of a call sequence placed at the last jump-table label | Give each case its own copy of the tail (`calls; break;`) and put the case that is only that tail last; GCC's cross-jumping merges the copies into the last one (DH1 0x80035B38) |
| Two address computations off one base (`addiu t2,base,44`, `addiu t3,base,180`) in swapped order | Swap the statements that set the two pointers; GCC keeps their source order (DH1 0x80056C94) |
| `(k + 1) % 4` expanded (`bgez`, `addiu 3`, `sra 2`, `sll 2`, `subu`) once per use instead of once per iteration | The source indexes `pt[(k + 1) % 4]` at every use; the branch inside the signed modulo splits the block, so CSE cannot share it (DH1 0x80042570, 0x80041C48) |
| A whole block of the original missing from ours, computing values into a stack local that is never read afterwards | Stores into a local whose address is taken elsewhere in the function are not removed by GCC 2.5.7, so the original really has that code: add it back (DH1 0x80065110 builds the circle target `pos` in state 2 as well as state 1) |
| Fields of two different objects read through `addiu sX,base,0x114` in only some branches | Each object type has a sub-struct at 0x114 and the source used `sub->field` in those branches and `obj->field` elsewhere; switch case blocks also stay in source order, so match the order the original lays them out (DH1 0x80065110: 215 → 2 lines) |
| Deleting a function's `INCLUDE_RODATA` line moves later data out of order (the line sat in a group listed before several functions) | Move the group's later lines (those owned by functions after it, found with the owners' `lui`/`%lo` pairs) to just after the newly matched function, so the compiler's copy lands between them (DH1 0x800540F4) |
| A global `SVECTOR` filled then passed by address is reached through `la s0, sym+2` (`sh zero,-2(s0)`, `sh v0,0(s0)`, then `addiu s0,s0,-2` for the argument) | The field whose address lands in the register is the one stored first in the source: write `v.vy = ...;` before `v.vx = 0; v.vz = 0;` (DH3 0x8006DC1C) |
| Frame 8 bytes larger than ours, with an unused 8-byte gap below a local array that is copied from rodata | An unused `RECT rect;` declared before the array; it takes the lower slot. Its rodata needed the 0x800540F4 move (the next item, `D_80088AB8`, read by a later function); `tools/rodata_order.py --write` misses this case and also reshuffles unrelated `.sdata` lines in `dh2.c`, so move the line by hand (DH2 0x80073F3C) |
| In a loop storing two derived values into a global array indexed by a `u16` counter, the original computes both values before the `i * 40` index, and ours computes the index first and sinks the second value below the first store | Make the value temporaries `u16` (or `s16`), not `int`/`u32`: `u = (i & 7) << 5; v = ((i >> 3) & 7) << 5;`. `v + 31` still comes out as `ori` (DH3 0x80029648) |
| Indexed field load `sll v1,i,3; addu v1,s1,v1; lhu 0x10a(v1)` where ours has `addu v1,v1,s1` (base and index swapped) | Declare the fields as an array member of the struct (`SVECTOR unk108[2]`) and write `p->unk108[i].vy`. Pointer arithmetic (`((SVECTOR *)&p->unk108)[i].vy`, `(&p->unk10A)[i * 4]`) puts the index first; a struct member array puts the base first (DH3 0x8004C998) |
| `andi; addiu 0x20; addu sN` with a constant held in a saved register (`li s8,0x2c0` after the loop test), where ours folds both constants (`li a2,0x2e0; addu`) | Keep the constant in a variable set at the top of the outer loop (loop.c hoists it), and put the `+ 0x20` part in its own statement: `off = (... & 0xF0) + 0x20; t->cx = (base + off) / 16;` (DH3 0x80029854) |
| A spilled `u16` counter's `sh` to the stack comes after the first load it indexes (`lh v1,0x88(a2)` then `sh v0,0x60(sp)`), where ours stores right after the `andi` | Compute the new value into an `s32` temporary, index with the temporary and copy it back: `n = (k + 1) & 0xF; k = n;` then `d->a[n]`. The copy is a separate insn that sched1 sinks below the load, and reload puts the spill store after it (DH3 0x80076A04) |
| A shift-and-add multiply by a constant (`k * 0x249`) builds every step in one saved register (`sll s1,s0,3; addu s1,s1,s0; sll v0,s1,6; addu s1,s1,v0`), where ours builds the first steps in a temporary and only the last add in the saved register | Don't assign the product to a variable (`t = k * 0x249;`): write `k * 0x249` in each call argument and let CSE share it. With a variable as target, the final add goes there and the steps go to a scratch register (DH2 0x800676BC) |
| A stack argument loaded with `lhu` at entry and stored to a spill slot with `sh`, where ours loads it with `lw` and sign-extends it before the loop | Declare it `u16` in an old-style definition (`u16 arg4;`); an `s16` one keeps the `int` and converts it at the use (DH2 0x800676BC) |
| `addu s0,v0,a2` (scaled index first) for a `u16` element of a buffer kept on the stack, where `&data[n]`, `data + n` and `(u8 *)` forms all give `addu s0,a2,v0` | Hold the buffer as an `s32` address and index it by hand: `p = (u16 *)(n * 2 + data);` (DH3 0x80029854) |
| A spilled `s16` is loaded with `lhu` into a saved register before an unrelated call and only sign-extended as the next call's argument, and the same saved register held another `s16` earlier in the function; ours reloads it into `t0` right at the argument | Copy it into that other local before the earlier call and pass the copy: `dist = fade; func_80034FD8(...); func_80035A18(&p2, &rot, dist, 0, a);` (DH2 0x80068104) |
| A random-face search loop reads the face fields from the model base (`lhu v1,0x1a(a2)` with `a2 = model + idx*28`) and builds the face pointer (`addiu v0,a3,8` / `addu s0,v0,a0`) only after the loop, where a pointer set inside the loop gives `lhu v1,0x12(a0)` | Keep the index `s32` with `(s16)` casts, test `m->faces[(s16)idx].flags` in the `while`, and take `f = &m->faces[(s16)idx]` after the loop; with an `s16` index the copy from `v0` lands in the load delay slot instead (DH2 0x8003E210) |
| A call result cast to `s16` and stored, then halved from that register (`sra v0,v0,16; sw v0,..; sra t2,v0,1`), where ours halves the shifted value (`sra v0,v0,17`) | Halve it in fixed point, `(h * 0x800) >> 12`, not `h >> 1` (DH3 0x800631A8) |
| A spilled counter's `addiu`/`sh` sits at the end of a call's argument set-up (the `sh` in the `jal` delay slot), where ours updates it between the two calls of a block | Put the increment after the call (`func(..., prev, ...); rank++;`) (DH3 0x800631A8) |
| Two `sh zero` stores at the end of both arms of an `if`/`else`, but the arms' last store (`sh v0,x.vz`, after a `div` or a load) sits once at the join | Write `x.vx = ..; x.vz = ..; y.vx = 0; y.vz = 0;` in both arms. The second scheduling pass moves the slow `x.vz` store last, and cross-jumping (after scheduling) then merges only that store; putting the zero stores after the `if` or before `x.vz` doesn't (DH2 0x800341A4) |
| Products and shifts that the original keeps in `v0`/`v1` (`mflo v0; sll v0,v0,2; sra v0,v0,16`) land in `t0`/`a3` in ours, with the shift writing a new register | One variable per value: a local assigned twice or used for two jobs (`s` for the screen offset, then for the rotation offset) becomes a global allocno and outranks the short temporaries; give each its own local (`dx`/`dy`, `s`/`c`, `a` for one angle and `b` for the other) (DH2 0x80061A44) |
| `addu v0,v1,v0` (offset first) for vertex sums where ours gives `addu v0,v0,v1` | Write the offset first: `p->x1 = s + p->x0;` (DH2 0x80061A44) |
| A word of a texture table (`lw v0,%lo(D_8015ED40)`) loaded after a run of `sh` stores to a primitive, where ours hoists it above them | Read it as an array element, `((u32 *)tex)[9]`: `*(u32 *)(tex + 18)` or a scalar `extern` is not marked as an aggregate access, and the scheduler assumes it can't alias struct-field stores (DH2 0x80061A44) |
| Call arguments `t * 2` (`s16 t`) passed without a `sll 16`/`sra 16` | The callee's prototype takes `s32`, not `s16` (DH2 `func_80048B34`, 0x80061A44) |
| A run of `if`s that each reload a stack value (`lh a0,0x1a(sp)`): the reload sits at the end of the `then` block in the original but at the join in ours, one block out of phase, and the first block's registers are swapped | Swap the comparison operands: `if (p->y0 > g[1])`, not `if (g[1] < p->y0)` (DH2 0x8005CB50) |
| A skip branch inside a count-down loop carries the loop test's `move v0,sN` in its delay slot (ours fills it from the fall-through instead), with the frame 8 bytes too big | `i = 8; while (i--) { ... }`, not `i = 7; do { ... } while (i--);`: the `while` test copied to the bottom gets a loop-test note, so reorg predicts jumps to it as taken and steals from the target (DH2 0x800337B4) |
| An `s16` random index sign-extended straight after the call into the register a loop's `s32` depth used, where ours extends it later at its first use | Reuse the depth variable: `z = (s16)func_800754C8(8);` (DH2 0x800337B4) |
| A loop limit loaded straight into a saved register and adjusted in place (`addiu s6,s6,-0x320`) in a `jal` delay slot between two calls, where ours computes it into a new register at the load | Load it plainly and adjust the variable between the calls: `end = ...; SetRotMatrix(m); end -= 0x320; SetTransMatrix(m);`. GCC never moves arithmetic across a call, so the slot shows where the C put it (DH1 0x8006057C) |
| An address argument (`addiu a1,s4,8`) computed straight into the argument register for the first of several calls and kept in a saved register only from the second on, with two saved registers swapped in the same block | Spell it out in the first call and give the later calls a pointer set after it: `f(obj, &obj->unk8, ...); pos = &obj->unk8; f(obj, pos, ...);`. The shorter live range reorders allocation priorities (DH1 0x80035B38) |
| Two fields of one table entry indexed differently: one reuses the index already shifted for the loop test, the other recomputes it from a copy (`move v1,s1` / `sll` / `sra`), with the increment (`addiu s1,s1,1`) later in a delay slot | Post-increment inside the second lookup instead of a separate `k++;`: `x = cx + t[k].dx; z = cz + t[k++].dz;` (DH1 0x80022610) |
| In a run of field copies and constant stores, a loaded byte is stored straight after its `lbu` (with a `nop`) in the original, while ours sinks that store below the constant stores | Move the statement whose value is loaded last up next to the other copies, and put a later copy from another pointer (`obj->unkD6 = d->node;`) right after the table copy instead of at the end: the order of the loaded-value statements decides which stores the scheduler keeps in place | DH1 0x8003D280 |
| A byte-indexed store into a halfword field array comes out as `addu v0,v0,s1` (index first), where the original has `addu v0,s1,v0` | Index the real array with an offset instead of taking the address of the field before it: `obj->unkF8[spawn->unkA - 1] = ...` instead of `(&obj->unkF6)[spawn->unkA] = ...` | DH1 0x8003D280 |
| Two sine-table products computed before either is divided and stored, where ours stores `x0` before starting `y0` | Compute both into temporaries first (`x = ...; y = ...; x = x * k / z; y = y * k / z;`), then store (DH1 0x8006057C) |
| Two primitive pointers stepping together (`move s0,s2` before the loop, both `addiu 0x28`), where ours adds a third register offset into the primitive (`addiu s0,s2,6`) and spills a local | Increment the field pointer inside the call, `AddPrim(ot, p++); prim++;`; `AddPrim(ot, p); p++; prim++;` makes loop strength reduction add the extra pointer (DH3 0x80066030) |
| `x = p->unk0 + 1` placed after the abs operand instead of right after the preceding store, `lh` where the original has `lhu`, and four registers rotated (`v1`/`v0`/`a1`/`a0` for y/c/x/constant) | Three separate fixes. Build the sum in an `s32` set twice (`x = (u16)p->unk0 + 1; dy = y - p->unk2; dy >>= 1; x += ABS(dy); p->unk0 = x;`); the `(u16)` gives the `lhu`. Don't reuse `y` later in the function (`y = p->unk6;` in another block): a variable set in several blocks is allocated by global-alloc after the block-local ones, which rotates the registers (DH2 0x80069DC4) |
| An independent global load (`lui s1; lw s1,D_800A3374`) scheduled before the last arithmetic step of a value the block's branch tests (`sll; lui; lw; subu; sra; bltz`), where the original keeps the arithmetic together (`sll; subu; lui; lw; sra`); reordering the source and splitting the expression change nothing | Assign the clamped copy before the early return: `c = t; if (t < 0) return; if (t > 255) c = 255;`. Probably the extra value live at the end of the block raises register pressure, and the scheduler then places the load (which starts a live range) as late as it can (DH1 0x8004C19C) |
| A `continue` path with its own copy of `i++` before `j`, and the loop branch's delay slot filled from the loop top, where ours shares one `i++` with the main path | End the two paths in opposite orders (`n--; i++; continue;` and `... i++; n--;`); identical tails are cross-jumped into one copy (DH1 0x8004E04C) |
| A later parameter's copy to a saved register (`move s0,a2`) is scheduled first, ahead of the first parameter's copy and the local stores, where the original has it last (in the first call's delay slot) | The first parameter is cast to a local pointer on entry (`Face *f = (Face *)model;`): give the parameter that type instead and cast at the call sites. A parameter used directly keeps its entry copy in order; the extra local's copy is placed after the other entry copies (DH1 0x80051DF8) |
| Two saved registers swapped between a short-lived pointer (a task returned by a call, used once for `->vals`) and a parameter used once near the top: the pointer outranks the parameter in ours (3 refs) and no reordering of the C flips it | The pointer was a later loop variable reused: store the call result in that variable (`v = (SVECTOR **)func_80021358(...); if (v == NULL) return; d = ((struct Task *)v)->vals;`), so the merged variable is allocated early and the parameter takes the register the task had (DH1 0x8004DA48, which also needed the first parameter typed directly as above) |
| Two parameters' saved registers swapped (`move s6,a1` / `move s7,a3` reversed), and the original reuses the first one's register for a later 16-bit loop counter (`lhu s6,...`, tested with `sll 16`) | The parameter is the counter: drop the local and count with the parameter (`arg1 = mesh->count; while (arg1-- != 0)`), declared `s16` in an old-style definition (`void f(pos, arg1, ...) SVECTOR *pos; s16 arg1; ...`) so it stays compatible with the `s32` prototype the callers see; a `(u16)` cast on an `s32` parameter gets within 3 lines but not all the way (DH1 0x800620A8) |
| A dead `sll vN,dist,1` left in a delay slot, and every saved register (four parameters/locals) assigned differently | The original computed an unused value from `dist` after the range test: a dead `t = dist * 2; if (t > 400) t = 400;` gets all registers right; declare `t` as `u16`, not `s16`. With `s16`, cse folds the sign extension of `t` into `dist << 17`, flow deletes `t`'s set, and jump2 later deletes the whole unused clamp (`sll; sra; slt; beqz`). With `u16`, combine merges the multiply into `t`'s set, which becomes `(set (subreg:SI t) ...)`; when jump2 deletes the clamp's branch (its `t = 400` is gone, so it jumps to the next label), its chain deletion (`delete_computation`) removes the `sltu` and `andi` but stops at a set whose destination is a `subreg` rather than the dying register, so the `sll` stays, dead, and dbr moves it into the delay slot (DH1 0x8004C104) |
| A field compared with `lh vN` / `beq vN,-1`, then copied into another register (`move a0,vN` in the delay slot) before index math on it (`sll v0,a0,1`, `sll v1,a0,17; sra v1,v1,14`), with no `andi` | Write the index math with shifts on the `s16` local: `e = sub->unk0; n = (e << 1) + 1; k = e << 1;`. `e * 2` promotes `e` to `int`, so cse folds its sign extension into the compared value and the copy disappears; `u16 e` keeps the copy but adds `andi 0xffff`. A left shift stored into a `short` is narrowed to a 16-bit shift, done on the low half of `e` with no extension, so `e` stays a separate 16-bit register set before the branch. Two side effects: combine leaves the 32-bit temporary between the load and the copy with a nonzero use count, and reload gives it an unused 8-byte stack slot, so the frame gets 8 bytes bigger (drop 8 bytes of unused locals to compensate); and the copy only gets `a0` if the `hdr = (s32 *)D_800A32EC` copy comes after the `[k]` read (`src = D_800A32EC; src += ((s32 *)D_800A32EC)[k]; hdr = (s32 *)D_800A32EC;`), because sched1 breaks ties between such copies by source order (DH1 0x8003A8A4) |
| A clamp `lh v0; move v1,v0; slti v0,v0,N+1; bnez; sll v1,v1,K` (shift in the delay slot, then `li v1,MAX` on the fall-through) where yours has `sll v1,v0,K` before the `slti` and a `nop` in the slot | Copy first and shift in the `else`, with a `short` local: `s16 c; c = p->f; if (p->f > N) c = MAX; else c <<= K;`. cse makes the compare reuse the 16-bit load of `c`; combine turns that load into one `lh` into a 32-bit temporary and leaves `c` as a SUBREG copy of it (the `move`), which it cannot merge with a shift in another block. The in-place shift doesn't read the `slti` result, so delay-slot filling takes it from the branch target (the fall-through overwrites `v1` anyway). `c = p->f * 4` puts the shift in the load's block, where combine folds the copy into `sll v1,v0,K`; an `s8`/`u8` `c` reads the field a second time with `lbu`; `s32 c` loses the copy. Same 8-byte frame growth as the row above: drop 8 bytes of unused locals (DH1 0x8004B63C) |
| Two sign-extension copies in a nested compare swapped (`a0`/`a1`): the copy of the outer value (used three times) outranks the inner `if`'s copy (used twice) because a statement between the inner copy's two uses (`landed = -1;` before the inner `if`) lengthens its live range | Move the flag assignment after the inner `if` (`if (floor > ground) { if (y < ground) floor = ground; landed = -1; }`): delay-slot filling still puts the `li` in the inner branch's slot, and the inner copy's live range shrinks by one insn, enough to outrank the other (0x8005ABA8) |
| A call result's copy (`move v1,v0`) right after the `jal`, where the original stores other values first and puts the copy last, in the next branch's delay slot | Give the result its own variable instead of reusing one set elsewhere (`off = f(...)`, not `d = f(...)` when `d` already holds another call's result): the first scheduling pass moves an insn that makes a register live to the top priority only when that register is set exactly once, so the single-set copy is scheduled last (DH1 0x8004FB78) |
| The frame is 8 bytes larger than the original, with one stack slot that is written but never needed, next to an `if (b < 0) b = -b` on `s16` locals | The `b << 16` sign-extension temp gets no register and is spilled. Make the compared locals `s32` and keep only the stored sum `s16` (DH1 0x80034194) |
| `abs(dx)` expanded as `bgez t0 / move v0,t0 / negu v0,v0` (result in a new register, input kept) where ours negates in place, and the rotated branch uses other registers for its `>> 12` results | Two blocks used one variable in the original: name the rotated block's temporaries the same as the axis-aligned block's `dx`/`dz`, so the pseudo lives across blocks and no longer ties to the abs result. Also `b->y + b->h <= bot` instead of `bot >= ...` stops loop hoisting of the `s16` sign-extension (and its spill) (DH1 0x80042570) |
| The original leaves a `nop` in a branch delay slot where ours steals the next fall-through instruction (here `li v1,0x8000` after the first `beqz`), and the register it sets is free at the branch target | The original had a dead conditional assignment on the path the branch target is reached from (`if (v->unk0 == 0) voice = i;` in the else arm, `voice` overwritten later). Flow sees the loaded value live into that block, flow then deletes the dead store and jump2 deletes the empty `if`, but the block's live-at-start set is never updated, so delayed-branch scheduling still treats the register as live at the target and won't steal the instruction (0x8004FB78) |
| `bgez rX` / `nop` / `negu rX` with the slot left empty, where `if (x < 0) x = -x;` lets reorg pull the next statement's first insn (`addu a1,v1,v0`) into the `bgez` slot | Use `abs()`: GCC expands it inline as the single `abssi2` insn (`bgez %1,1f%#` / `subu`), so the slot is part of the pattern and nothing can be scheduled into it (0x80034194) |
| `addu v0,v0,a0` (field first) for `d->f += step` with `step = d->g += 2` held in a local | Drop the local and add the field itself, `d->g += 2; d->f += d->g;`: both operands are memory at expand time so the source order stays, and CSE then substitutes the stored register in place (0x80034194) |
| A struct-field store (`sh`) sinks below later loads of scalar globals (fills their load delay) where the original keeps it before them | sched only orders a store before a global load if they may alias; a store to a struct field (MEM_IN_STRUCT, varying address) never aliases a scalar global unless it is a byte store. Write the store through a cast so it is not a struct-field MEM: `*(s16 *)&p->uv3 = x;` (a same-type cast `*(u16 *)&p->uv3` folds back to the field and does nothing) | DH1 0x8006057C |
| Call delay slot holds the increment that follows the call (`jal f` / `addiu s4,..`) and the other pointer's increment sits before the `jal`, where `f(ot, p++); prim++;` puts `p++` in the slot | both increments were before the call: `q = p++; prim++; f(ot, q);` (reorg fills the slot from the nearest insn before the call) | DH1 0x8006057C |
| Recomputed `(k + 1) % 4` index (bgez/addiu/sra/sll/subu per use) and both pt[k] fields loaded together at the loop top, where pointer locals give a shorter, differently ordered block | Load the four corner fields into s32 locals first (`x0 = pt[k].x; z0 = pt[k].z; x1 = pt[(k + 1) % 4].x; z1 = pt[(k + 1) % 4].z;`), then write the cross-product test over the locals. The signed `%` expands with a branch, so each use sits in its own block and CSE never merges the index; the locals fix the load order | 0x80042570 |
| The `sra` of a divide lands in a different register when two divided coordinates are combined into a grid index (`cell = gx / 1024 + gz / 1024 * 32`) | Divide each in place first, then combine: `gx /= 1024; gz /= 1024; cell = gx + gz * 32;` (DH1 0x80041C48) |
| Two values (a box id and a corner counter) share one saved register in the original, with extra moves or a spill in ours | They were one `s16` variable reused for both; merge them (DH1 0x80041C48) |
| table read comes out lhu + sll 16 + sra 16+n even though it is read into an s32 local first (`c = tbl[i]; ... c >> 3`) | cse, not combine: fold_rtx merges `c >> 3` with c's known value `(x << 16) >> 16` into one `>> 19` before flow, leaving the load as a plain HImode move. Write the scale as `(c << 9) >> 12` (no ASHIFTRT-of-ASHIFTRT for cse to fold; combine then reduces it to lh + sra 3 using the sign-bit count) and read every table value into its own s32 local | 0x8003DB38 |
| if/else constant (`li 0xA4` / `li 0x100`, the first one in the branch delay slot) lands in a0/a1 instead of the register the compare constant just used (v0) | The original stored each constant directly in each branch: `if (c) p->f = 0x100; else p->f = 0xA4;`, not through a local stored once after the if. With a register local, the first jump pass rewrites `if (c) x = a; else x = b;` into `x = b; if (c) x = a;`, which sets x before the branch, so x conflicts with the compare operands. A store to memory is not rewritten; jump2 cross-jumps the two `sh` and reorg moves the else-branch `li` into the delay slot (DH1 0x80064088) |
| A global's load (`lui`/`lw` of `D_800A3154`) sits early, before struct stores, in a different register (`v1`, not `v0`); ours loads it late next to its use | The file declared the global as a struct (`extern TexBase D_800A3154;`, read as `D_800A3154.p`): a struct-field read keeps an anti-dependence with the later struct stores, so the scheduler leaves the load early. Other files declared it `void *`, so this also marks a file boundary (DH1 0x8002CFBC, `src/dh1/draw.c`) |
| Two identical OT range checks in a row; the original's first lower-bound failure jumps past the second check, ours falls into it | Don't put the OT pointer in a user variable: write the expression inline (if (D_800A32E4 + D_800A326C >= D_800A32E4 && ... ) AddPrim(D_800A32E4 + D_800A326C, p)). jump.c thread_jumps refuses to treat a user variable re-assigned between the checks as equal, but threads CSE temporaries | 0x8002CFBC |
| Loads of call arguments (f->v[i]) scheduled after stores to a local array that had its address taken; the original loads them first | Use separate scalars (s32 sz0, sz1, sz2) instead of s32 sz[3]: a fixed-address scalar never aliases a struct-field load, an array element (in-struct) can | 0x8002CFBC |
| One saved register too many, abs-style bgez/nop/negu, |x| >> 3 in a different register from the value it is later added to | c = abs(v.vx) >> 3; ...; c += k; (one variable, abs() builtin) instead of d = v.vx; if (d < 0) d = -d; d >>= 3; c = d + k | 0x8002CFBC |
| Two s-registers swapped between a pointer and a color value (global-alloc priority within a few %) | Statement order inside the block changes live lengths: storing gt->clut before the color bytes shortened the colors' lives enough to put the pointer first | 0x8002CFBC |
| Two a-registers swapped between a constant and a global loaded once for several `k - (G - x) * 2` lines (local-alloc; ralloc shows nothing) | Local-alloc ties each line's result to the register of the operand that dies in it, so the constant's register lives until the last `c += sz` that reads it. Order the `c += sz` lines so the one using the last sz line comes earlier: one insn less of life made the constant outrank the global and take a0 (`c2 += sz3;` before `c3 += sz2;`) | 0x8002B674 |
| Switch cases of the form `x = N; if (c) y = -1;` share one `j`/`sll` tail in ours, while the original keeps a copy per case | Assign `x = N;` after the `if`: the cases then end differently and cross-jumping leaves each its own tail (DH1 0x8003C1C4) |
| `if (!(t & 0x80) && (t & 0x40))` comes out as one `(t & 0xc0) == 0x40` test | Write it nested: `if (!(t & 0x80)) { if (t & 0x40) ... }` (DH1 0x8003C1C4) |
| Two loop counters in swapped registers (a0/a1) | Reuse the counter that should rank higher for the other short loops too: more references raise its allocation priority (DH1 0x8003C1C4) |
| `c ? 0x40 : 0` argument computed branch-free (`slti`/`sll 6`) where the original branches with two calls and a different register order | Write `if (x < K) f(a, 0x40, 2); else f(a, 0, 2);` (and t = u16 / 44U kept as u32 with `(u8)t` compares, u16 reads of the flag word) (DH1 0x80040620) |
| switch of 1/2/999 tests 2 first (`slti 3`) where the original tests 1, then `slti 2`; fields at +0x2c.. use a second base register; `lhu`/`addiu -0x100` after a call hoisted | add an empty `case 0: break;`; take a sub-struct pointer at `&obj->unk2C` for the later fields; keep sums in two s32 temps (`k = f(); m = (u16)q->f - 0x100; (s16)(k + m)`); load a trailing half-word into a local before the `code` store (DH1 0x80058E74) |
| A struct array element's address (`sll/sra/addu`) computed a second time right before the store to its last field, only for index `k` (not for `k + 1`, `k + 2`) | Post-increment in that last store's subscript: `v[k].vx = a; v[k].vy = b; v[k++].vz = c;` in place of a separate `k++;` statement (DH1 0x80032A68) |
| A call result's `addiu sN,v0,-10` placed after the element-address instructions instead of right after the `jal` | Chained assignment `e->d[k].vx = dx = func(20) - 10;`: GCC expands the call first, then the left side's address, so the add isn't glued to the call (DH1 0x80032A68) |
| Loop-invariant differences (`x1 - cx`, `z1 - cz`) in the wrong registers (a1..t0 instead of a2/a3 and t2/t3) and subtracted in a different order before the loop | Subtract in place before the loop in the original's order (`x1 -= cx; z1 -= cz; x0 -= cx; z0 -= cz;`) and store `x1`, `z1` in the loop; this also moves `e->pos.vy = obj->unk2;` up next to `e->pos.vx` (DH1 0x80032A68) |

## PsyQ library settings

The library code linked into DH1, DH2 and DH3 was built with a different compiler from the game code. A bake-off on 14 DH2 library leaves (`src/bakeoff/dh2_8007D0EC.c` to `dh2_80087F04.c`: the primitive helpers, `GetClut`, `SetPriority`, `SetDefDispEnv`, `DumpClut`, `CdPosToInt`, `CdIntToPos`, `memmove`) gives:

| Leaf | 2.5.7 | 2.6.3 | 2.7.2 | 2.8.1 |
| --- | --- | --- | --- | --- |
| `AddPrim`, `AddPrims`, `CatPrim`, `TermPrim`, `NextPrim`, `IsEndPrim` (P_TAG bitfields) | no | yes | yes | yes |
| `CdPosToInt` | no | yes | yes | yes |
| `DumpClut` | no | yes | yes | no |
| `SetPriority` | yes | yes | no | yes |
| `GetClut`, `SetPolyF3`, `SetDefDispEnv` | yes | yes | yes | yes |
| `CdIntToPos`, `memmove` | yes under 2.6.3 after rewriting (below) | | | |

- **Confirmed: GCC 2.6.3 at `-O2`**, the only version that matches every leaf. The game's GCC 2.5.7 misses all the `P_TAG` bitfield helpers, so library files need their own compiler setting.
- `-G` and ASPSX 2.08 to 2.34 make no difference on these leaves (2.56 and later do). **Guess:** `-G0`, since only one DH2 library function touches `$gp`.
- **Confirmed: ASPSX 2.34 for the library code in all three EXEs.** Symbol loads use the 2.34 form (`lui`/`lbu %lo`, for example `CdStatus`, DH2 0x8007CAFC), even in DH2 and DH3, whose game code uses 2.21. The bake-off can't see this because it masks relocations.
- Hardware register pointers are `volatile` (`StartRCnt`, DH2 0x8007FE74, keeps `sw; jr ra; nop`). Without it GCC moves the store into the delay slot.
- The library files are `src/<exe>/gun.c` and `src/<exe>/psyq.c`; the Makefile sets their compiler, `-G0` and ASPSX 2.34.
- `CdIntToPos` keeps `i / 75` in its own variable and does `sec %= 60` after taking the minutes; with `i / 75 / 60` GCC folds the divisions into one by 4500. `memmove` copies backwards with `dst[n] = src[n]`, so the end pointers come from strength reduction after `n--`. Ghidra's length for `memmove` stops before its shared `jr ra` tail, so the bake-off script reports it as a miss.
- Splat had split many library functions at the signature labels named `*_OBJ_*`. Those reached only by `j`, fall-through or jump tables are labels inside the previous function and have been removed from the symbol files; the remaining `*_OBJ_*` names are real static functions (`jal` targets).
- GCC 2.6.3 moves an `if` whose body is only `return <constant or load>` to the end of the function, so the code after the `if` falls through. To get the return as the fall-through, write the other branch as the `if` body (`if (num > 0) { ...; return num; } return 0;`, `SpuInitMalloc`), or test the opposite condition (`if (i >= 3) return 0; return count;`, `GetRCnt`).
- A function that returns `int` keeps `$v0` live at its exit even without a `return` value, so reorg won't copy a loop's first `$v0` instruction into the loop branch's delay slot. The original's `nop` there (`init_ring_status`, DH2 0x8007F95C) means the function was declared `int`.
- Old GCC alias rule: a load from a plain global can move above a store through a pointer only if the store is to a struct field. `SpuInitMalloc` needs `top->addr` (a struct) for `D_800A21BC` to load before it.
- `x++` on a `volatile` global as a statement loads, adds, stores, then loads again (`trapIntrVSync`, `_spu_reset` loop counter).
- Repeated use of one struct field's address (`sym+offset`) is CSE'd into a register (`la` then `0(reg)`); a plain global or a field at offset 0 is not. So `SetGraphDebug`'s `la` form means the libgpu globals are one struct.
- A retry written with `goto` keeps its constants inside the loop (no `loop.c` hoisting into saved registers); a `for`/`do` loop hoists them (`CdInit`, DH2 0x8007E970).
- A value masked in place (`c &= 0xFFCF;`) keeps its register, so reorg can't use the masked copy to fill a delay slot (`_spu_reset`).
- About 45 library functions per EXE are BIOS call stubs (`li $t2, 0xA0/0xB0/0xC0; jr $t2`) and about 60 are libgte routines built on GTE instructions. Both were written in assembly and stay as assembly. That leaves about 290 library functions per EXE (about 14,500 instructions) to write in C.
- A field of a global struct that is read and written several times gets its address in a saved register (`la s1, D_800A3F40+5`, then `lbu`/`sb 0(s1)`); separate `extern u8` variables never do. The libgpu state at 0x800A3F40 (`printf` pointer, `type`, `queue`, `debug`, `reverse`, `DISPENV` at +0x70) is declared as one struct in DH2 `psyq.c` for this (`SetGraphDebug`, `SetGraphQueue`, `SetDispMask`).
- A `u16` status read through a `volatile` pointer keeps a redundant `andi 0xFFFF` after the `lhu` (`StGetNext`).
- `while (i--)` with `i = 16` gives the `li 15 ... addiu -1; bne -1` count-down loop; `for (i = 0; i < 16; i++)` stays a count-up `slt` loop (`DecDCTPutEnv`).
- `i == 0 || i == 1` folds to an unsigned `sltiu 2` (`SetRCnt`).
- A function pointer as a struct's first member makes GCC keep the struct's address in a saved register across several calls. The libgpu print function at 0x800A3F40 (DH2) is therefore its own global, and the libgpu state struct starts at 0x800A3F44 (`DumpDispEnv`, DH2 0x8008437C). DH1 and DH3 are laid out the same way.
- `(~st >> 31) & 1` gives `nor`/`srl 31`; `!(st & 0x80000000)` gives `srl 31`/`xori 1` (MDEC `timeout`, DH2 0x80087150).
- A command packet filled field by field and then passed by address: write the fields in packet order, so GCC keeps `&packet[2]` in a register and passes it minus 8 (`MoveImage`, DH2 0x800815AC).
- Unresolved: in `CdRead` (DH2 0x8007C910) and the SPU quit routine (0x8007BC3C) the next call's argument is set before the previous result is stored, with the `jal` delay slot left empty. GCC 2.5.7 to 2.8.1, ASPSX 2.08 to 2.79, `-O3` and `-fschedule-insns(2)` all fill the slot instead, so these objects may have been built with other settings.
- Unresolved: `get_cs`/`get_ce`/`get_dx`/`get_mode`/`get_ofs` load libgpu fields through an unfolded `lui`/`addiu` address, then `lhu` plus `sll`/`sra`. Only a `volatile` struct reproduces that, and it breaks `GetGraphType`.
- A do/while loop over an `s16 i` whose index the original keeps sign-extended in a saved register (and reuses for `i << 8`): copy it into an `s32 j = i` after the first call in the body and index with `j` (DH3 0x8006B170, DH2 0x8006F110).
- Two plain loads of the same global in one block mean it was declared `volatile` (DH2 `D_801F7544`, 0x8006F110); a `*(T volatile *)&x` cast gives an `addiu`/`lw 0` pair instead.
- A `const` extern table lets GCC keep an element in a register across stores; the original reloads it after each store, so declare such tables without `const` (DH1 0x80032A68, `D_80080594`).
- `divu` by a constant: the dividend is `u16` and the divisor is written unsigned (`x / 44U`); `x / 44` promotes to `int` and gives `div` (DH1 0x80040620).
- Byte stores into a local `u32 grad[8]` through `(u8 *)&grad[k]` address it as locals base + k*4 + offset (`addiu v1,sp,0x28` then `sb 0x60(s0)`); the original forms `sp+0x88` + k*4 directly: declare it `u8 grad[8][4]`, write `grad[k][0]`, read `*(u32 *)grad[i]` (DH1 0x800620A8).
- Registers swapped between a pointer cast from an `s32` parameter and a counter: do the cast in a statement just before the pointer is first needed (`obj = (T *)arg0;`) instead of in the declaration. The shorter live range raises the pointer's allocation priority (DH1 0x8006A290).
- DH1 task pointers `D_801F7D44` and `D_801F7D64` are elements `[2]` and `[10]` of the task table `D_801F7D3C[]`: storing the new task as `D_801F7D3C[10] = task;` and reading `D_801F7D3C[2]->data` gives the original store position and the reload after the store (DH1 0x80052930, 0x8002214C).
- Settings check on the 87 DH1 NON_MATCHING functions (Dec 11, 2026): each one's current C scored under GCC 2.5.7 `-O1`/`-O2`/`-O3`, GCC 2.6.3 and 2.7.2 `-O2`, and ASPSX 2.21. 2.5.7 `-O2` is best or tied for 84; the other three gain only through C differences (func_8006A4C4 keeps values in `$s` registers across calls the original does not make), so the tail is about the C, not the settings.
