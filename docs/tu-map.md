# Source file map

Each game's code (from 0x8001E470 to the PsyQ `start`) was several C files in the original, and a few functions can't match until their file boundaries are back in place. This page lists the boundaries found so far, the evidence for each, and how the build is split. Boundaries marked *provisional* are buildable anywhere inside their window. They can move later without affecting any match.

## How boundaries show in the binary

- **`$gp` means "defined in this file".** GCC writes a `$gp` access only for a small variable defined in the same file (or a `static` one). A `lui` pair is used for an `extern`. So all `$gp` users of one variable share a file, and a function that loads that variable with a `lui` pair is in a different file. This is the only hard evidence so far.
- **Small data follows file order.** Each file's `.sdata` is one block, and blocks come in link order. GCC 2.x writes a file's unused-until-the-end statics after its other data. So a variable used by an early function can sit above the data of later functions *in the same file*. DH2's `.sdata` shows this.
- **String and jump-table stream.** Strings and jump tables (the start of each EXE's `.rodata`) rise with the code across the whole EXE, so they agree with any split and don't place one.
- **Initialised tables** are in file order in DH1: from 0x80080594 to 0x80085370 the tables used by one file form one block per file, in link order. DH2's (from 0x80089568) and DH3's (from 0x80087A40) are not split yet.
- **Call graph.** A helper called only by functions on one side of a window, or calling only into one side, was most likely written in that side's file. Used only inside windows already forced by `$gp`.
- **What gives nothing:** there is no padding between functions, no frame-pointer (`-O0`) code, and no source file names in the strings (the only `$Id:` strings are PsyQ's `bios.c`, `intr.c` and `sys.c`).

## DH2

| Boundary | Window | Evidence | Cut |
| --- | --- | --- | --- |
| map / main game | after 0x80022CA8, at or before 0x8003DBC4 | `D_800B61FC` (path nodes) is reached through `$gp` by 0x80022528, 0x80022974, 0x80022A10 and 0x80022CA8, and through `lui` by 0x80046498, 0x8004C5C4, 0x8004D31C, 0x8005D82C, 0x800645F8, 0x80069518, 0x8006D640 and 0x800720E4. | 0x800234D8 (`map.c`), *provisional*: 0x8002318C shares data with 0x80022CA8 (`D_800B6390`..`D_800B63A6`). The callers inside the window don't settle it. |
| main game / end module | after 0x80072B00, at or before 0x80078430 | `D_800B679C` is reached through `$gp` by 0x8007270C, 0x80072884 and 0x80072B00, and through `lui` by 0x80078430. Callers narrow it: up to 0x80077BB0 every function is called from, or calls, the main file (0x80077BB0 is called by 0x80075E28 and calls 0x80074950 and 0x800754C8). 0x80077D1C is called only by 0x80077E28 and calls only 0x8007870C and 0x800789FC. 0x80077CE0 is called from both sides. | 0x80077D1C (`movie.c`) |

The main file is probably one large file from at least 0x8003DBC4 to 0x80072B00. Its `.sdata` users run in code order from `D_800B6568` (0x80044844) to `D_800B679C` (0x8007270C). Then come `D_800B69E5`..`D_800B69F0`, used by 0x8003DBC4, 0x8003FC9C and 0x80042728, which looks like the end-of-file statics. Nothing yet says where its start lies between 0x800234D8 and 0x8003DBC4, or whether the code before 0x80022528 is one file or several.

## DH3

| Boundary | Window | Evidence | Cut |
| --- | --- | --- | --- |
| main game / end module | after 0x80071F48, at or before 0x80077878 | `D_800B5A40` is reached through `$gp` by 0x80071B54, 0x80071CCC and 0x80071F48, and through `lui` by 0x80077878. The end module is the same code as DH2's. From 0x800767E0 to 0x80077270 the function sizes and call shapes match DH2's 0x80077398 to 0x80077E28 one for one. | 0x80077164 (`movie.c`, DH2's 0x80077D1C) |

The `.sdata` users run in code order across the whole game (0x800B54FE at 0x800229C4 up to 0x800B5A40 at 0x80071B54), so no other boundary is visible.

## DH1

No variable forces a boundary: every `.sdata` and `.sbss` variable is reached either only through `$gp` or only through `lui`, and each of the 23 `$gp` variables has all its users close together. Two pairs of functions can't share a file, though, and they place two boundaries. The game code is split there into three files:

| Boundary | Window | Evidence | Cut |
| --- | --- | --- | --- |
| main / game | after 0x80020F08, at or before 0x8002186C | 0x8002186C matches only with the pool counts at 0x801F759C declared as one struct; 0x80020F08 matches only with them as separate arrays. | 0x80021264, *provisional*: the fewest calls cross it (182 `jal`s, against 230 or more for the other seven starts in the window). |
| game / end file | after 0x80039858, at or before 0x8005CD6C | 0x8005CD6C and 0x80039858 have the same `s16 anims[5]` initializer, and GCC emits one copy per file. 0x80039858 uses the copy at 0x8007A9E0, 0x8005CD6C its own at `D_8007B2A8`, so they were compiled separately. | 0x8005CD64, *provisional*: the fewest calls cross it (357). |

The string, jump-table and initializer stream agrees with both cuts. It runs in code order, and each file's references form one block:

| File | Code | Functions | Stream references | `.sdata` |
| --- | --- | --- | --- | --- |
| `src/dh1/main.c` | 0x8001E470 | 37 | 0x8007A734..0x8007A83C | 0x800A29EC..0x800A2A10 |
| `src/dh1/dh1.c` | 0x80021264 | 459 | 0x8007A848..0x8007B290 | 0x800A2A10..0x800A2B5C |
| `src/dh1/end.c` (name provisional) | 0x8005CD64 | 133 | 0x8007B2A8..0x8007B708 | 0x800A2B5C..0x800A2D00 |

The game file is now split further, into four files (the rows below replace the `dh1.c` row above):

| File | Code | Stream (`.rodata`) | `.sdata` | Start evidence |
| --- | --- | --- | --- | --- |
| `src/dh1/dh1.c` | 0x80021264 | 0x8007A848 | 0x800A2A10 | the main / game boundary above |
| `src/dh1/draw.c` (name provisional) | 0x8002B674 | 0x8007A8DC | 0x800A2A80 | 0x8002CFBC matches only with `D_800A3154` (the texture base) read as a struct field, while 0x8002B4C0, 0x8002A40C and six later functions (0x80040010, 0x8004A7E8, 0x8004AF54, 0x8004B63C, 0x8006057C, 0x800627B8) change when it is declared that way. So the drawing file declared it differently from its neighbours. 0x8002B4C0 ends at 0x8002B674, where the drawing functions start, so this cut is exact. |
| `src/dh1/draw_2.c` (name provisional) | 0x80033918 | 0x8007A8F4 | 0x800A2A90 | 0x80033918 matches only with `D_800A3154` declared as a plain pointer: read as a struct field, its load has to wait for the struct store before it, and it lands one instruction late. The last function that uses the struct form is 0x80032FD8, so the cut can be anywhere after it, up to 0x80033918. |
| `src/dh1/dh1_2.c` (name provisional) | 0x80039858 | 0x8007A9E0 | 0x800A2AA8 | jump-table alignment changes between 0x80038B00 and 0x80039858 (all eleven starts in that window fit). 0x80039858's `anims[5]` initializer is the first item of this file's stream, `D_8007A9E0`. *Provisional* within the window. |
| `src/dh1/dh1_3.c` (name provisional) | 0x80058E74 | 0x8007B250 | 0x800A2B50 | jump-table alignment changes between 0x80058C04 and 0x8005B6AC; the earliest start that fits is used. 0x8005ABA8 must sit in another file than 0x80041AB4: both print `"\r\n"`, and the original has a copy for each (`D_800A2AB8`, `D_800A2B58`), one per file. *Provisional* within the window. |

Each file's stream references form one block in address order (the last reference before each cut: 0x8007A8CC, 0x8007A984, 0x8007B19C). The `.sdata` cuts are placed by the items the C code itself emits: `D_800A2A98` (written by 0x80036FAC) in `draw_2.c` and the second `"\r\n"`, `D_800A2B58`, in `dh1_3.c`. The other `.sdata` and `.data` items are reached by several files, so their owners are *provisional*. The `.data` tables are listed below.

`dh1_2.c` is split further at its jump-table alignment changes (the groups listed under "Other evidence" below), into six files (these rows replace the `dh1_2.c` row above). Each new file's `.rodata` starts at the parity its jump tables need: 0x8007ABFC, 0x8007ACB4 and 0x8007B04C are 4 mod 8, 0x8007AC90 and 0x8007AD98 are 0 mod 8. All six cuts are *provisional* within their windows; the calls named below only narrow them.

| File | Code | Stream (`.rodata`) | `.sdata` | Start evidence |
| --- | --- | --- | --- | --- |
| `src/dh1/dh1_2.c` | 0x80039858 | 0x8007A9E0 | 0x800A2AA8 | as above |
| `src/dh1/level_load.c` | 0x8003E1D0 | 0x8007ABFC | none | window 0x8003DB38..0x8003F9F8. 0x8003E3CC, 0x8003E414, 0x8003E490, 0x8003E4E8 and 0x8003E77C form a call chain ending in 0x8003F9F8 (the next jump table), and 0x8003E4E8's data (`D_8007AC20`) is 0 mod 8, so a cut between 0x8003E4E8 and 0x8003E77C would not fit; the earliest start is used. |
| `src/dh1/dh1_2c.c` | 0x80040160 | 0x8007AC90 | none | window 0x8003F9F8..0x80040620. 0x80040010 is called by 0x8003F9F8, so it stays in `level_load.c`. Three functions: 0x80040160, 0x800403C8, 0x80040620. |
| `src/dh1/collision.c` | 0x80040C68 | 0x8007ACB4 | 0x800A2AB8 | window 0x80040620..0x8004161C; no calls narrow it, the earliest start is used. |
| `src/dh1/dh1_2e.c` | 0x80043770 | 0x8007AD98 | 0x800A2ACC | window 0x80042570..0x80043EA8. 0x80042DD0, 0x800430AC, 0x80043308, 0x800433F4, 0x80043498 and 0x800436E4 call 0x80041C48, 0x80042570 or 0x8004161C, or each other, so they stay in `collision.c`; 0x80043770..0x80043E14 are small helpers called from everywhere. |
| `src/dh1/dh1_2f.c` | 0x80053710 | 0x8007B04C | 0x800A2B24 | window 0x800532BC..0x800572F4, where only 0x80053464..0x800540F4 and 0x800562CC..0x800572F4 fit. 0x8005366C shares `D_800A2B1C` with 0x800531B0, so it stays in `dh1_2e.c`; 0x80053770 calls 0x80054C70 and 0x80053864 shares `D_800A2B24` with 0x80054990, so they start `dh1_2f.c`. |

`gteMinSz4` returns a full word, and `draw.c` declares it `s32`. The drawing functions use the result as it is, while 0x8003072C and 0x80030EA4 narrow it themselves (`(s16)gteMinSz4()`), so both groups fit in one file and the note on them below places no boundary.

The end file's stream starts with `D_8007B2A8`, the initializer copy 0x8005CD6C needs. The `.sdata` blocks follow the `$gp` users: 0x800A29EC..0x800A2A0A are reached only from `main.c`, 0x800A2AB8..0x800A2B59 only from `dh1.c`, and 0x800A2B8D..0x800A2C08 only from the end file; the other items in each block are reached through `lui` pairs.

The end file is split into three (these rows replace the `end.c` row above):

| File | Code | Stream (`.rodata`) | `.sdata` | Start evidence |
| --- | --- | --- | --- | --- |
| `src/dh1/end.c` (name provisional) | 0x8005CD64 | 0x8007B2A8 | 0x800A2B5C | the game / end boundary above |
| `src/dh1/name_entry.c` (name provisional) | 0x80062A78 | 0x8007B4AC | 0x800A2BC4 | 0x800630D0 matches only with `D_801F7D74` declared without `volatile`, while 0x80061AF0 needs it `volatile`, so they sat in different files. The cut lies after 0x800620A8, whose `D_8007B49C` comes just before 0x800630D0's `D_8007B4AC` in the stream. 0x80062A78 is called only by 0x800630D0, and its small data (`D_800A2BC4`, `D_800A2BCC`) sits right before 0x800630D0's (`D_800A2BD4`..`D_800A2BE0`), so it is placed with it. 0x800627B8 is also called from 0x8005EC74, 0x8005F98C and 0x80061174, and stays in `end.c` with 0x80062700, which only it calls. *Provisional* between 0x80062700 and 0x80062A78. |
| `src/dh1/end_3.c` (name provisional) | 0x80064088 | 0x8007B4D0 | 0x800A2BE8 | jump-table alignment changes between 0x8005F98C and 0x80064088. 0x80063E0C is the only caller of 0x800630D0 and stays with it. 0x80064088's jump table `D_8007B4D0` and its small item `D_800A2BE8` start this file's blocks. *Provisional* between 0x80063E0C and 0x80064088. |

Three of these files are named after what they hold. Their names describe the contents; the original names are unknown, and their boundaries stay *provisional* as listed above:

- `level_load.c`: reads a level's file from the CD with retries (0x8003E4E8, 0x8003E77C, started by 0x8003E85C from the level number `D_800A307C`), then unpacks its models, map grid and path nodes (0x8003E970, 0x8003EAE0, 0x8003EEA8). The first two functions, 0x8003E1D0 and 0x8003E384, handle a character, so the file probably starts after them.
- `collision.c`: pushes overlapping objects apart (0x8004121C), loads the level's collision boxes and sorts them into a 32 x 32 grid (0x800418DC, 0x80041AB4), and tests positions and lines against them (0x80041C48, 0x80042570, 0x80042DD0). The four functions at its start draw flat quads and outlines.
- `name_entry.c`: the high-score name entry, with its wheel of letters (0x80062A78, 0x800630D0) and its setup (0x80063E0C).

The other numbered files mix several subjects (`dh1_2f.c` has text, menus and level objects; `dh1_3.c` has effects and the player's actions), so they keep their numbers.

After the game stream, the data up to `$gp` belongs to the libraries and to the game's initialised tables:

| Range | Section | File | Evidence |
| --- | --- | --- | --- |
| 0x8007B714..0x8007C208 | `.rodata` | `psyq.c` | PsyQ's strings and jump tables, used only by the PsyQ code |
| 0x8007C208..0x8007C268 | `.data` | `gun.c` | the pad library's data, used only by the gun code |
| 0x8007C268..0x8007C3BC | `.data` | `main.c` | `D_8007C268` (used by all three game files), then `D_8007C270`/`D_8007C394`, used only by `main.c` |
| 0x8007C3BC..0x80080594 | `.data` | `dh1.c` | *provisional* end: 0x8008008C..0x80080594 is used by `level_load.c`, `end_3.c`, `dh1_2e.c`, `draw.c` and `dh1_2.c` |
| 0x80080594..0x800806BC | `.data` | `draw.c` | used only by this file |
| 0x800806BC..0x800807BC | `.data` | `draw_2.c` | used only by this file |
| 0x800807BC..0x800809E4 | `.data` | `dh1_2.c` | used only by this file |
| 0x800809E4..0x80080B8C | `.data` | `level_load.c` | used only by this file, except `D_80080A18` (also three later files) |
| 0x80080B8C..0x80080CB8 | `.data` | `dh1_2c.c` | used only by this file |
| 0x80080CB8..0x80080CD8 | `.data` | `collision.c` | used only by this file |
| 0x80080CD8..0x80080F24 | `.data` | `dh1_2e.c` | used only by this file |
| 0x80080F24..0x80085250 | `.data` | `dh1_2f.c` | used only by this file, except `D_80080F24` (also `end.c`) |
| 0x80085250..0x80085370 | `.data` | `dh1_3.c` | used only by this file |
| 0x80085370..0x80087A88 | `.data` | `end.c` | *provisional*: starts with a table only this file uses; holds the sine and arcsine tables, used everywhere |
| 0x80087A88..0x8008B378 | `.data` | `end_3.c` | *provisional*: mostly used only by this file; 0x800896A8 and 0x8008A708 are used by `main.c`, and the strings from 0x8008B288 by its table `D_8007C270` |
| 0x8008B378..0x800A29EC | `.data` | `psyq.c` | PsyQ's data, starting with the section table at 0x8008B384 (0x8001D500, 0x8007C208, ...) |

The small data after the end file's own items stays in `end.c` for now: PsyQ's item at 0x800A2C9C and the pad library's from 0x800A2CAC. In `.sdata` the pad items come after PsyQ's, while in `.data` the pad block comes first, so one link order can't make them `gun.c`'s own small data.

Other evidence:

- 0x80044470, 0x80044B74 and 0x80044E9C read `D_801F7D50` without `volatile`, while nine render functions need it `volatile`. Declaring `D_801F7D50` as a one-member struct settled that inside one file, so it places no boundary.
- `gteMinSz4` returns a full word (`sra $v0, $v0, 3` on a 32-bit minimum). None of its callers among 0x8002B674, 0x8002BC04, 0x8002C1D4, 0x8002C758, 0x8002EF40, 0x80030154 and 0x800308F8 sign-extends the result, but the matched 0x8003072C and 0x80030EA4 need an `s16` prototype. Those two groups probably sat in different files too. They interleave (0x80030154 < 0x8003072C < 0x800308F8), so this needs more than a cut between neighbours; the first group could also have called it without a prototype.
- 0x80039858's jump table is 8-byte aligned within its own file.
- Jump-table alignment points at more files. GCC writes `.align 3` before each table, and the tables' addresses mod 8 run in groups: 4 in `main.c`; then 0 (0x80021554), 4 (0x8002501C..0x80038B00), 0 (0x80039858..0x8003DB38), 4 (0x8003F9F8), 0 (0x80040620), 4 (0x8004161C..0x80042570), 0 (0x80043EA8..0x800532BC), 4 (0x800572F4..0x80058C04), 0 (0x8005B6AC..0x8005D610), 4 (0x8005DB40..0x8005F98C), 0 (0x80064088..0x80066D40), 4 (0x800685FC). If the alignment counts from each file's rodata start and the linker placed those starts only 4-aligned, each change is a file boundary. The `dh1_2.c` and `end.c` splits follow these groups and keep the build matching. No `$gp` variable crosses one, and every `JTBL_PAD_dh1` entry is the padding `.align 3` would give in such a file. Keeping `.align 3` for the current `dh1.c` fails at the table at 0x8007A8B4, as this predicts. *Unconfirmed* until the files are split along these groups.

## Data layout

In DH2 and DH3, the data between the code and `$gp` is two sections, in link order:

| Part | DH2 | DH3 | Section | File |
| --- | --- | --- | --- | --- |
| game strings and jump tables | 0x80087F7C | 0x80086BD4 | `.rodata` | each game file in turn |
| PsyQ library strings and jump tables | 0x80088B64 | 0x800870D8 | `.rodata` | `psyq.c` |
| pad library data (`InitPAD`, `GUN_OBJ_*`) | 0x80089508 | 0x800879E0 | `.data` | `gun.c` |
| game tables | 0x80089568 | 0x80087A40 | `.data` | each game file in turn |
| small data | 0x800B61E4 | 0x800B54E4 | `.sdata` | each game file in turn |

So the tables were writable data in the original (`.data`, not `const`): `gun.c` comes first in the link, and its data sits at the start of `.data`, after every file's `.rodata`. The tables are pulled in with `INCLUDE_DATA` (`tools/sdata_split.py` writes them, with pointers as symbols), and `tools/rodata_order.py` leaves them where they are.

## Current files

Each file has its own `c`, `.rodata`, `.data` and `.sdata` subsegments in `config/<exe>.yaml` where it owns any of that data:

| File | Code | Strings | Tables | Small data |
| --- | --- | --- | --- | --- |
| `src/dh2/map.c` (*provisional*) | 0x8001E470 | 0x80087F7C | 0x80089568 (the credits tables, and those only its code uses) | 0x800B61E4, with `D_800B61FC` |
| `src/dh2/dh2.c` | 0x800234D8 | 0x800880E0 | 0x80089804 | 0x800B621C |
| `src/dh2/movie.c` | 0x80077D1C | 0x80088AC8 | none | none |
| `src/dh3/dh3.c` | 0x8001E470 | 0x80086BD4 | 0x80087A40 | 0x800B54E4 |
| `src/dh3/movie.c` | 0x80077164 | 0x8008703C | none | none |

- **The movie file** (MDEC movie playback, then the loader for the next EXE) never uses `$gp`. The small items only it uses, `D_800B67E8` and the `"Loaded\n"` string `D_800B67F0` (DH3: `D_800B5A8C`, `D_800B5A94`), lie inside the main file's small data, so the main file defines them and the movie code names them through `extern`s.
- **The map file's small data** ends before `D_800B621C`, the first item whose users all lie after 0x8002318C. A short string written by 0x80023920 (`D_800B637C`) is in the main file's small data, which agrees.
- **DH1 declarations**: each file has a header in `include/dh1/` with the functions it defines and the variables it owns that other files use. What only one file uses is declared in that file. PsyQ functions are in `include/psyq/`, by library. The owner of an initialised variable comes from the section layout above; for the uninitialised ones (from 0x800A2E84) nothing in the binary shows it, so it is *provisional*: the file that writes the variable most. A name stays declared in its `.c` files when they declare it differently or call it without a prototype.
- **Types** used by more than one file go in `include/` (`include/task.h` for `struct Task`, shared by DH2 and DH3). Declarations only one file needs stay in it.

`make check` runs after each cut.
