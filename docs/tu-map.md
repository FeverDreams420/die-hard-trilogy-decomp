# Source file map

Each game's code (from 0x8001E470 to the PsyQ `start`) was several C files in the original, and a few functions can't match until their file boundaries are back in place. This page lists the boundaries found so far, the evidence for each, and how the build is split. Boundaries marked *provisional* are buildable anywhere inside their window. They can move later without affecting any match.

## How boundaries show in the binary

- **Block order.** DH2 and DH3 share code. Where a block of shared functions has moved between them, its edges are likely file boundaries, because a linker moves whole files.
- **`$gp` means "defined in this file".** GCC writes a `$gp` access only for a small variable defined in the same file (or a `static` one). A `lui` pair is used for an `extern`. So all `$gp` users of one variable share a file, and a function that loads that variable with a `lui` pair is in a different file. This is the only hard evidence.
- **Small data follows file order.** Each file's `.sdata` is one block, and blocks come in link order. GCC 2.x writes a file's unused-until-the-end statics after its other data. So a variable used by an early function can sit above the data of later functions *in the same file*. DH2's `.sdata` shows this.
- **String and jump-table stream.** Strings and jump tables (the start of each EXE's `.rodata`) rise with the code across the whole EXE, so they agree with any split and don't place one.
- **Initialised tables** are in file order in DH1: from 0x80080594 to 0x80085370 the tables used by one file form one block per file, in link order. In DH2 and DH3 only the later tables are; the ones before 0x80096F48 (DH2) and 0x8009386C (DH3) are mixed.
- **Call graph.** A helper called only by functions on one side of a window, or calling only into one side, was most likely written in that side's file. Used only inside windows already forced by `$gp`.
- **What gives nothing:** there is no padding between functions, no frame-pointer (`-O0`) code, and no source file names in the strings (the only `$Id:` strings are PsyQ's `bios.c`, `intr.c` and `sys.c`).

## DH2

| Boundary | Window | Evidence | Cut |
| --- | --- | --- | --- |
| map / main game | after 0x80022CA8, at or before 0x8003DBC4 | `gShownDispBuffer` (path nodes) is reached through `$gp` by 0x80022528, 0x80022974, 0x80022A10 and 0x80022CA8, and through `lui` by 0x80046498, 0x8004C5C4, 0x8004D31C, 0x8005D82C, 0x800645F8, 0x80069518, 0x8006D640 and 0x800720E4. | 0x800234D8 (`map.c`), *provisional*: 0x8002318C shares data with 0x80022CA8 (`gUnusedGame0`..`gSelectPressed`). The callers inside the window don't settle it. |
| main game / end module | after 0x80072B00, at or before 0x80078430 | `gCdFiles` is reached through `$gp` by 0x8007270C, 0x80072884 and 0x80072B00, and through `lui` by 0x80078430. Callers narrow it: up to 0x80077BB0 every function is called from, or calls, the main file (0x80077BB0 is called by 0x80075E28 and calls 0x80074950 and 0x800754C8). 0x80077D1C is called only by 0x80077E28 and calls only 0x8007870C and 0x800789FC. 0x80077CE0 is called from both sides. | 0x80077D1C (`movie.c`) |

The rest of the main game is several files too: see [Shared files](#files-dh2-and-dh3-share).

## DH3

| Boundary | Window | Evidence | Cut |
| --- | --- | --- | --- |
| main game / end module | after 0x80071F48, at or before 0x80077878 | `gCdFiles` is reached through `$gp` by 0x80071B54, 0x80071CCC and 0x80071F48, and through `lui` by 0x80077878. The end module is the same code as DH2's. From 0x800767E0 to 0x80077270 the function sizes and call shapes match DH2's 0x80077398 to 0x80077E28 one for one. | 0x80077164 (`movie.c`, DH2's 0x80077D1C) |

### Files DH2 and DH3 share

About 330 functions in DH2 have a near-identical twin in DH3. They come in blocks, and the blocks sit in a *different order* in the two games: in DH2 the level results (0x80062400) come before the high scores (0x80067200), in DH3 it's the other way round. A linker moves whole object files, so the edges of a block that moved are very likely file boundaries. Moving the code by hand could look the same.

Three other things agree with these cuts, and nothing contradicts them:

- **No `$gp` variable is split.** All `$gp` users of each variable are in one of these files.
- **The small data is in file order.** The variables used by only one of these files form one block per file in `.sdata`, in link order, in both games. After them come the zero-filled ones (from `gCdPos` in DH2), again in file order: `engine/cd_audio.c`, then 0x8003DE84. Those would be each file's `.sbss`.
- **Strings, jump tables and the later tables are in file order too** (`.rodata`, and `.data` from 0x80096F48 in DH2 and 0x8009386C in DH3).

The names describe the contents; the original names are unknown. *Exact* means that the functions on both sides of the start are far apart in the other game. The others can move by a few functions.

| File | DH2 | DH3 | Where the start comes from |
| --- | --- | --- | --- |
| `gfx/transform.c` | 0x800247D0 | 0x80027A18 | block order; the vector and angle helpers, *provisional* start |
| `gfx/matrix.c` | 0x80026E04 | 0x8002C658 | block order: follows the helpers directly in DH2, but DH3 has 0x26D4 bytes of its own code (`game_29F84.c`) in between |
| `gfx/draw.c` | 0x80027F18 | 0x8002D358 | subject only, *provisional* |
| `gfx/mesh.c` | 0x80031B9C | 0x8003A130 | subject only, *provisional* |
| `effect/effect.c` | 0x80032F1C | none | subject only, *provisional*; 0x80032F1C is called only by the next function |
| `gfx/anim.c` | 0x800341A4 | 0x80047CAC | block order |
| `level/level_setup.c` | 0x8003BE74 (exact) | 0x8004ED7C | block order: follows the animation block directly in DH2, 0x2554 bytes later in DH3 |
| `engine/volume.c` | 0x8003D750 | 0x80053AB0 | block order |
| `engine/cd_audio.c` | 0x8003D858 (exact) | 0x8005CD78 | block order |
| `gfx/backdrop.c` | 0x800466B4 | 0x8006DB6C (exact) | block order |
| `effect/particle.c` | 0x8005D24C | 0x8006D908 | block order |
| `gfx/flat_poly.c` | 0x8005D510 | 0x8005F790 | block order; the first function is a helper called only by the third |
| `ui/results.c` | 0x80062400 | 0x80063C4C (exact) | block order |
| `engine/sound.c` | 0x800652DC | 0x80066B1C | same order in both, but the data agrees: the tables from 0x800973EC (DH3 0x80093970) belong to the sound functions, and in DH3 only they reach 0x800B59A4 and 0x800B59A6 through `$gp`. DH3's 0x80066B1C is a helper called only by sound functions |
| `ui/high_score.c` | 0x80067200 (exact) | 0x800609F8 | block order; DH3's 0x800609F8 is called only by this file |
| `effect/debris.c` | 0x8006A538 (exact) | 0x8006007C | block order; DH3's 0x8006007C is a helper called only by the next function |
| `ui/cheat.c` | 0x8006AF40 | 0x8006E2F4 | block order; the first handler that the cheat table (0x800974B4, DH3 0x80093A14) points to |
| `effect/sprite.c` | 0x8006B2C4 (exact) | 0x8006AB3C | block order |
| `ui/menu.c` | 0x8006C298 | 0x80051410 | block order. In DH2 the title screen follows, and its tables are mixed with the menu's (0x80097540 to 0x80097C24), so they are one file there |
| `engine/memcard.c` | 0x80070C98 | 0x8006FBB0 | same order in both, but elsewhere in DH1 |
| `level/level_end.c` | 0x80071E20 | 0x80070C34 | same order in both; the last small data before `engine/system.c` (0x800B678C, DH3 0x800B5A30) is used only here, and no memory card table is |
| `engine/system.c` | 0x8007270C | 0x80071B54 | same order in both, but elsewhere in DH1 |
| `ui/text.c` | 0x8007583C | 0x80074C84 | same order in both. In DH1 the functions before it are in `gfx/model.c` and `actor/enemy.c`, and it starts at the twin of a `ui/title.c` function |
| `movie.c` | 0x80077D1C | 0x80077164 | the end module above |
| `engine/exe_load.c` | 0x80078988 | 0x80077DD0 | same order in both, but far from the movie code in DH1 |

A block's end is evidence as well. The code between one block's end and the next block's start belongs to one game only, and is kept in files named after their start (`game_46C30.c` starts at 0x80046C30). They still hold several subjects each. Nothing in the binary shows where those would divide, except for more of the same kind of evidence later.

One such case is DH2's `game_54F04.c`. `damageFacesNear` (0x800589F4) calls `getDamagedTex` (0x800482BC) as if it were undeclared: it sign-extends the argument for a `u16` parameter and uses the `s16` result without extending it. `shootFace` (0x80048414), right after `getDamagedTex`, has the prototype. So a file starts between 0x80048414 and 0x800589F4. The cut at `paneShardsTask` (0x80054F04) is *provisional*: it is where the shards, chips, sparks, bullet holes and pickups start, and the jump tables (0x800887E4), tables (0x80096FB4) and small data (0x800B6640) all divide there without overlapping.

## DH1

No variable forces a boundary: every `.sdata` and `.sbss` variable is reached either only through `$gp` or only through `lui`, and each of the 23 `$gp` variables has all its users close together. Two pairs of functions can't share a file, though, and they place two boundaries. The game code is split there:

| Boundary | Window | Evidence | Cut |
| --- | --- | --- | --- |
| main / game | after 0x80020F08, at or before 0x8002186C | 0x8002186C matches only with the pool counts at 0x801F759C declared as one struct; 0x80020F08 matches only with them as separate arrays. | 0x80021264, *provisional*: the fewest calls cross it (182 `jal`s, against 230 or more for the other seven starts in the window). |
| game / end file | after 0x80039858, at or before 0x8005CD6C | 0x8005CD6C and 0x80039858 have the same `s16 anims[5]` initializer, and GCC emits one copy per file. 0x80039858 uses the copy at 0x8007A9E0, 0x8005CD6C its own at `D_8007B2A8`, so they were compiled separately. | 0x8005CD64, *provisional*: the fewest calls cross it (357). |

The string, jump-table and initializer stream agrees with both cuts. It runs in code order, and each file's references form one block.

More boundaries follow from the same kind of evidence. Each cut is *provisional* within its window unless it is called exact:

| Boundary | Between | Evidence |
| --- | --- | --- |
| 0x800292FC, 0x80029728 | `gfx/model.c` / `gfx/gte` / `ui/radar.c` | the GTE helpers between them are hand-written assembly, a separate object in the link (`docs/non-matching.md`), so the C before and after them is in two files. Exact, if no other assembly function borders them. |
| 0x8002B674 | `ui/radar.c` / `gfx/draw.c` | 0x8002CFBC matches only with `gTexInfo` (the texture base) read as a struct field, while 0x8002B4C0, 0x8002A40C and six later functions (0x80040010, 0x8004A7E8, 0x8004AF54, 0x8004B63C, 0x8006057C, 0x800627B8) change when it is declared that way. So the drawing file declared it differently from its neighbours. 0x8002B4C0 ends at 0x8002B674, where the drawing functions start, so this cut is exact. |
| 0x80033918 | `object/scenery.c` / `object/breakable.c` | 0x80033918 matches only with `gTexInfo` declared as a plain pointer: read as a struct field, its load has to wait for the struct store before it, and it lands one instruction late. The last function that uses the struct form is 0x80032FD8, so the cut can be anywhere after it, up to 0x80033918. |
| 0x80039858 | `level/path.c` / `actor/hostage.c` | jump-table alignment changes between 0x80038B00 and 0x80039858 (all eleven starts in that window fit). 0x80039858's `anims[5]` initializer is the first item of its file's stream, `D_8007A9E0`. |
| 0x8003E3CC | `actor/spawn.c` / `level/level_load.c` | jump-table alignment, window 0x8003DB38..0x8003F9F8. 0x8003E3CC, 0x8003E414, 0x8003E490, 0x8003E4E8 and 0x8003E77C form a call chain ending in 0x8003F9F8. The two functions before 0x8003E3CC move a character. |
| 0x800403C8 | `level/level_load.c` / `level/floor_intro.c` | jump-table alignment, window 0x8003F9F8..0x80040620. 0x80040160 is the loader's palette step and works on its task data. |
| 0x80040C68 | `level/floor_intro.c` / `level/collision.c` | jump-table alignment, window 0x80040620..0x8004161C. |
| 0x80043770 | `level/collision.c` / `actor/enemy.c` | jump-table alignment, window 0x80042570..0x80043EA8. The functions from 0x80042DD0 to 0x800436E4 call the collision tests or each other. |
| 0x80053770 | `level/level_flow.c` / `ui/text.c` | jump-table alignment, window 0x800532BC..0x800572F4, where only 0x80053464..0x800540F4 and 0x800562CC..0x800572F4 fit. |
| 0x80059DB8 | `object/level_object.c` / `effect/particle.c` | jump-table alignment, window 0x80058C04..0x8005B6AC. 0x8005ABA8 (`player/player.c`) must sit in another file than 0x80041AB4: both print `"\r\n"`, and the original has a copy for each (`D_800A2AB8`, `D_800A2B58`), one per file. |
| 0x8005CD64 | `player/player.c` / `player/player_state.c` | the game / end file boundary above. |
| 0x80062A78 | `ui/high_score.c` / `ui/name_entry.c` | No hard evidence: both files match with the same declaration of `gNameEntryTask`. The cut lies after 0x800620A8, whose `gLetterScale` comes just before 0x800630D0's `gDidWellText` in the stream. 0x80062A78 is called only by 0x800630D0. *Provisional* between 0x80062700 and 0x80062A78. |
| 0x80064088 | `ui/name_entry.c` / `actor/boss.c` | jump-table alignment changes between 0x8005F98C and 0x80064088. 0x80063E0C is the only caller of 0x800630D0 and stays with it. |

### Files

The files between those boundaries still held several subjects each, so they are split further by what the code does. Those extra cuts have no evidence in the binary: the original may have had fewer files, or put the cuts elsewhere. File and folder names describe the contents; the original names are unknown. In the *Start* column, "evidence" means a boundary listed above and "subject" one of the extra cuts.

| File in `src/dh1/` | Contents | Code | `.rodata` | `.data` | `.sdata` | Start |
| --- | --- | --- | --- | --- | --- | --- |
| `main.c` | Start-up, main loop, frame, pads and CD audio | 0x8001E470 | 0x8007A6E4 | 0x8007C268 | 0x800A29EC | evidence |
| `tables.c` | Tables, settings and text colours shared by many files |  |  | 0x8007C3BC | 0x800A2A10 | provisional |
| `engine/task.c` | Task list and its memory pools | 0x80021264 | 0x8007A848 |  |  | evidence |
| `gfx/camera.c` | The camera | 0x80021BE4 |  |  |  | subject |
| `gfx/model.c` | Map cells and models: palettes, matrices, animated characters | 0x800223C8 | 0x8007A85C |  | 0x800A2A6C | subject |
| `gfx/gte.c` | GTE helpers, hand-written assembly in the original | 0x800292FC |  |  |  | evidence |
| `ui/radar.c` | Radar and aiming markers | 0x80029728 | 0x8007A8CC |  |  | evidence |
| `gfx/draw.c` | Textured and lit polygons | 0x8002B674 |  |  |  | evidence |
| `actor/character.c` | Player and character movement and drawing shared by all characters | 0x80031070 | 0x8007A8DC |  | 0x800A2A80 | subject |
| `object/scenery.c` | Objects placed on the map | 0x80031ED0 |  | 0x80080594 | 0x800A2A88 | subject |
| `object/breakable.c` | Breakable objects and their debris | 0x80033918 | 0x8007A8F4 | 0x800806BC |  | evidence |
| `object/item.c` | Dropped items, grenades, blasts and bullet hits | 0x800369FC | 0x8007A974 | 0x80080740 | 0x800A2A90 | subject |
| `level/path.c` | Path table between nodes, and steps along it | 0x800390B8 |  |  |  | subject |
| `actor/hostage.c` | Hostages | 0x80039858 | 0x8007A9E0 | 0x800807BC | 0x800A2AA0 | evidence |
| `actor/spawn.c` | Spawning of a level's characters, and the lifts | 0x8003BB9C | 0x8007AA48 | 0x800807C4 | 0x800A2AB0 | subject |
| `level/level_load.c` | Level loading | 0x8003E3CC | 0x8007ABFC | 0x800809E4 |  | evidence |
| `level/floor_intro.c` | Camera move to the level's floor before it starts | 0x800403C8 | 0x8007ACA0 | 0x80080B8C |  | evidence |
| `level/collision.c` | Collision | 0x80040C68 | 0x8007ACB4 | 0x80080CB8 | 0x800A2AB8 | evidence |
| `actor/enemy.c` | Enemies | 0x80043770 | 0x8007AD98 |  |  | evidence |
| `ui/hud.c` | Score and status display | 0x8004983C | 0x8007AEB0 | 0x80080CD8 | 0x800A2ACC | subject |
| `effect/effect.c` | Explosions, smoke, glass, sparks and screen fades | 0x8004A7C4 | 0x8007AED0 | 0x80080DA0 | 0x800A2ADC | subject |
| `engine/sound.c` | Sound effects and voices | 0x8004FB10 |  | 0x80080DB0 | 0x800A2AE0 | subject |
| `object/weapon.c` | Weapon pickups and the player's weapon display | 0x800509D0 | 0x8007AEE0 | 0x80080E30 | 0x800A2AE4 | subject |
| `engine/movie.c` | Movie playback | 0x80052234 |  | 0x80080E88 | 0x800A2B0C | subject |
| `level/level_flow.c` | Fades between levels and the end of a level or game | 0x80052E18 | 0x8007AFE0 | 0x80080EF4 | 0x800A2B14 | subject |
| `ui/text.c` | Text and numbers | 0x80053770 | 0x8007B04C | 0x80080F24 |  | evidence |
| `ui/menu.c` | Menus and the pause screen | 0x80054990 | 0x8007B060 | 0x80084B64 | 0x800A2B24 | subject |
| `object/level_object.c` | Doors, lifts and other objects with their own behaviour | 0x800569DC | 0x8007B0A4 | 0x800851C4 |  | subject |
| `effect/particle.c` | Particles | 0x80059DB8 |  | 0x800852B0 | 0x800A2B40 | evidence |
| `player/player.c` | The player's movement and actions | 0x8005ABA8 | 0x8007B290 |  | 0x800A2B58 | subject |
| `player/player_state.c` | The player's main update, damage and setup | 0x8005CD64 | 0x8007B2A8 |  |  | evidence |
| `level/bomb.c` | Bomb countdown | 0x8005D9D4 | 0x8007B3A4 |  | 0x800A2B5C | subject |
| `ui/results.c` | Level results | 0x8005E55C | 0x8007B41C |  | 0x800A2B64 | subject |
| `ui/high_score.c` | High-score table and the title scene's characters | 0x80060C3C | 0x8007B48C | 0x80085370 | 0x800A2BBC | subject |
| `ui/name_entry.c` | High-score name entry | 0x80062A78 | 0x8007B4AC |  | 0x800A2BC4 | evidence |
| `actor/boss.c` | Bosses | 0x80064088 | 0x8007B4D0 |  | 0x800A2BE8 | evidence |
| `ui/cheat.c` | Cheat codes | 0x80067D08 |  |  | 0x800A2C08 | subject |
| `ui/title.c` | Title screen, attract mode and the return to the game selection | 0x800680A4 | 0x8007B574 | 0x80087A88 | 0x800A2C0C | subject |
| `engine/memcard.c` | Memory card | 0x8006994C | 0x8007B5D4 | 0x8008A828 | 0x800A2C44 | subject |
| `actor/line_of_sight.c` | Which characters the player can see past the others | 0x8006AB40 |  |  |  | subject |
| `engine/exe_load.c` | Loading of the next EXE | 0x8006AD2C | 0x8007B684 |  | 0x800A2C94 | subject |

`.rodata` and `.sdata` cuts follow the items each file's own code emits. The `.data` cuts follow use: from 0x80080594 each file's tables form one block, in link order. Three blocks are *provisional*:

- 0x8007C3BC..0x80080594 and 0x800A2A10..0x800A2A6C are in `tables.c`, a file with no code, because many files use them (animation tables, handler tables, text colours). They can't be defined in `gfx/model.c`: `drawMapTask` and `drawFaceByMode` reach `gFogStart` (0x800A2A22) through `lui`/`%lo`, and a small variable defined in the same file would be reached through `$gp`. Where the cut before `gfx/model.c`'s own small data falls (0x800A2A6C, `gHeadFrames`) follows use.
- `ui/high_score.c` holds the sine and arcsine tables (0x800854C0, 0x800874C0), which are used everywhere.
- `ui/title.c` holds 0x800896A8 and 0x8008A708, used by `main.c`, and `engine/memcard.c` the strings from 0x8008B288, used by `main.c`'s table `gLevelInfo`.

The libraries' data follows: PsyQ's strings and jump tables at 0x8007B714 (`psyq.c`, `psyq_gpu.c`, `psyq_cd.c`), the pad library's data at 0x8007C208 (`gun`, a `data` segment), PsyQ's data at 0x8008B378 (`psyq.c`). Their small variables (PsyQ's from 0x800A2C9C, the pad library's from 0x800A2CAC) are uninitialised (`.sbss`), so no file holds them.

Other evidence:

- 0x80044470, 0x80044B74 and 0x80044E9C read `gPlayerTask` without `volatile`, while nine render functions need it `volatile`. Declaring `gPlayerTask` as a one-member struct settled that inside one file, so it places no boundary.
- `gteMinSz4` returns a full word (`sra $v0, $v0, 3` on a 32-bit minimum). Most drawing functions use the result as it is, while 0x8003072C and 0x80030EA4 narrow it themselves (`(s16)gteMinSz4()`), so both groups fit in one file and place no boundary.
- 0x80039858's jump table is 8-byte aligned within its own file.
- Jump-table alignment points at more files. GCC writes `.align 3` before each table, and the tables' addresses mod 8 run in groups: 4 in `main.c`; then 0 (0x80021554), 4 (0x8002501C..0x80038B00), 0 (0x80039858..0x8003DB38), 4 (0x8003F9F8), 0 (0x80040620), 4 (0x8004161C..0x80042570), 0 (0x80043EA8..0x800532BC), 4 (0x800572F4..0x80058C04), 0 (0x8005B6AC..0x8005D610), 4 (0x8005DB40..0x8005F98C), 0 (0x80064088..0x80066D40), 4 (0x800685FC). If the alignment counts from each file's rodata start and the linker placed those starts only 4-aligned, each change is a file boundary. The boundaries above follow these groups and keep the build matching. No `$gp` variable crosses one, and every `JTBL_PAD_dh1` entry is the padding `.align 3` would give in such a file. *Unconfirmed*: a matching build shows that a cut is possible, not that it was there.

## Data layout

In DH2 and DH3, the data between the code and `$gp` is two sections, in link order:

| Part | DH2 | DH3 | Section | File |
| --- | --- | --- | --- | --- |
| game strings and jump tables | 0x80087F7C | 0x80086BD4 | `.rodata` | each game file in turn |
| PsyQ library strings and jump tables | 0x80088B64 | 0x800870D8 | `.rodata` | `psyq.c`, `psyq_cd.c`, `psyq_gpu.c` |
| pad library data (`InitPAD`, `GUN_OBJ_*`) | 0x80089508 | 0x800879E0 | `.data` | `gun` (`data` segment) |
| game tables | 0x80089568 | 0x80087A40 | `.data` | each game file in turn |
| small data | 0x800B61E4 | 0x800B54E4 | `.sdata` | each game file in turn |

So the tables were writable data in the original (`.data`, not `const`): the pad library comes first in the link, and its data sits at the start of `.data`, after every file's `.rodata`. The tables are pulled in with `INCLUDE_DATA` (`tools/sdata_split.py` writes them, with pointers as symbols), and `tools/rodata_order.py` leaves them where they are.

## Current files

Each file has its own `c`, `.rodata`, `.data` and `.sdata` subsegments in `config/<exe>.yaml` where it owns any of that data:

| File | Code | Strings | Tables | Small data |
| --- | --- | --- | --- | --- |
| `src/dh2/map.c` (*provisional*) | 0x8001E470 | 0x80087F7C | 0x80089568 | 0x800B61E4 |
| `src/dh2/strings.c` (*provisional*) | none | none | 0x800935D8 | 0x800B621C |
| `src/dh2/dh2.c` | 0x800234D8 | 0x800880E0 | none | 0x800B637C |
| `src/dh2/tables.c` (*provisional*) | none | none | 0x80093A30 | 0x800B6384 |
| `src/dh2/gfx/transform.c` | 0x800247D0 | 0x800880F4 | none | none |
| `src/dh2/gfx/matrix.c` | 0x80026E04 | none | none | none |
| `src/dh2/gfx/draw.c` | 0x80027F18 | none | none | none |
| `src/dh2/gfx/mesh.c` | 0x80031B9C | none | none | none |
| `src/dh2/effect/effect.c` | 0x80032F1C | none | none | none |
| `src/dh2/gfx/anim.c` | 0x800341A4 | 0x80088100 | 0x80093EC0 | 0x800B6444 |
| `src/dh2/level/level_setup.c` | 0x8003BE74 | 0x80088154 | none | 0x800B645C |
| `src/dh2/engine/volume.c` | 0x8003D750 | none | none | none |
| `src/dh2/engine/cd_audio.c` | 0x8003D858 | none | none | none |
| `src/dh2/game_3DE84.c` | 0x8003DE84 | 0x8008817C | 0x80094BB0 | 0x800B6464 |
| `src/dh2/gfx/backdrop.c` | 0x800466B4 | none | 0x80096F48 | none |
| `src/dh2/game_46C30.c` | 0x80046C30 | 0x80088408 | 0x80096F78 | 0x800B6574 |
| `src/dh2/game_54F04.c` | 0x80054F04 | 0x800887E4 | 0x80096FB4 | 0x800B6640 |
| `src/dh2/effect/particle.c` | 0x8005D24C | none | none | none |
| `src/dh2/gfx/flat_poly.c` | 0x8005D510 | none | none | 0x800B6670 |
| `src/dh2/game_5E250.c` | 0x8005E250 | 0x80088824 | 0x800971B0 | 0x800B6674 |
| `src/dh2/ui/results.c` | 0x80062400 | 0x800889A0 | 0x800973AC | 0x800B66B4 |
| `src/dh2/engine/sound.c` | 0x800652DC | 0x800889B8 | 0x800973EC | none |
| `src/dh2/ui/high_score.c` | 0x80067200 | none | 0x8009748C | 0x800B6718 |
| `src/dh2/effect/debris.c` | 0x8006A538 | none | none | none |
| `src/dh2/ui/cheat.c` | 0x8006AF40 | none | 0x800974B4 | 0x800B6768 |
| `src/dh2/effect/sprite.c` | 0x8006B2C4 | none | none | none |
| `src/dh2/game_6BAC0.c` | 0x8006BAC0 | none | none | none |
| `src/dh2/ui/menu.c` | 0x8006C298 | none | 0x80097540 | 0x800B676C |
| `src/dh2/engine/memcard.c` | 0x80070C98 | 0x800889D0 | 0x80097C24 | 0x800B677C |
| `src/dh2/level/level_end.c` | 0x80071E20 | none | none | 0x800B678C |
| `src/dh2/engine/system.c` | 0x8007270C | 0x80088A2C | 0x800982E4 | 0x800B679C |
| `src/dh2/ui/text.c` | 0x8007583C | 0x80088AB8 | 0x8009B444 | 0x800B67A4 |
| `src/dh2/ui/font.c` (*provisional*) | none | none | 0x8009B464 | 0x800B67D0 |
| `src/dh2/movie.c` | 0x80077D1C | none | 0x800A1DEC | 0x800B67E8 |
| `src/dh2/engine/exe_load.c` | 0x80078988 | 0x80088AC8 | 0x800A1F0C | 0x800B67F0 |
| `src/dh3/dh3.c` | 0x8001E470 | 0x80086BD4 | 0x80087A40 | 0x800B54E4 |
| `src/dh3/strings.c` (*provisional*) | none | none | 0x80091800 | 0x800B5590 |
| `src/dh3/tables.c` (*provisional*) | none | none | 0x80091BA8 | 0x800B5694 |
| `src/dh3/gfx/transform.c` | 0x80027A18 | none | none | none |
| `src/dh3/game_29F84.c` | 0x80029F84 | 0x80086C58 | none | 0x800B5780 |
| `src/dh3/gfx/matrix.c` | 0x8002C658 | none | none | none |
| `src/dh3/gfx/draw.c` | 0x8002D358 | none | none | 0x800B5794 |
| `src/dh3/gfx/mesh.c` | 0x8003A130 | 0x80086C78 | none | none |
| `src/dh3/game_3B178.c` | 0x8003B178 | 0x80086CAC | 0x800923C4 | 0x800B57C8 |
| `src/dh3/gfx/anim.c` | 0x80047CAC | 0x80086D00 | 0x800929B0 | 0x800B586C |
| `src/dh3/game_4C828.c` | 0x8004C828 | 0x80086D58 | none | none |
| `src/dh3/level/level_setup.c` | 0x8004ED7C | 0x80086D8C | none | 0x800B5880 |
| `src/dh3/ui/menu.c` | 0x80051410 | 0x80086DB4 | 0x80093174 | 0x800B5898 |
| `src/dh3/engine/volume.c` | 0x80053AB0 | none | none | none |
| `src/dh3/game_53BB8.c` | 0x80053BB8 | 0x80086ECC | 0x8009386C | 0x800B58C0 |
| `src/dh3/engine/cd_audio.c` | 0x8005CD78 | none | none | none |
| `src/dh3/game_5D3DC.c` | 0x8005D3DC | none | 0x80093950 | 0x800B58F8 |
| `src/dh3/gfx/flat_poly.c` | 0x8005F790 | none | none | 0x800B5904 |
| `src/dh3/effect/debris.c` | 0x8006007C | none | none | none |
| `src/dh3/ui/high_score.c` | 0x800609F8 | 0x80086EDC | 0x80093960 | 0x800B5908 |
| `src/dh3/ui/results.c` | 0x80063C4C | 0x80086F04 | none | 0x800B5950 |
| `src/dh3/engine/sound.c` | 0x80066B1C | 0x80086F1C | 0x80093970 | 0x800B59A4 |
| `src/dh3/game_6995C.c` | 0x8006995C | none | none | 0x800B59D8 |
| `src/dh3/effect/sprite.c` | 0x8006AB3C | none | none | none |
| `src/dh3/game_6B424.c` | 0x8006B424 | none | 0x800939B0 | 0x800B59E4 |
| `src/dh3/effect/particle.c` | 0x8006D908 | none | none | none |
| `src/dh3/gfx/backdrop.c` | 0x8006DB6C | none | 0x800939F4 | none |
| `src/dh3/game_6DE04.c` | 0x8006DE04 | 0x80086F34 | none | none |
| `src/dh3/ui/cheat.c` | 0x8006E2F4 | none | 0x80093A14 | 0x800B5A0C |
| `src/dh3/game_6E984.c` | 0x8006E984 | none | none | none |
| `src/dh3/engine/memcard.c` | 0x8006FBB0 | 0x80086F44 | 0x80093B54 | 0x800B5A20 |
| `src/dh3/level/level_end.c` | 0x80070C34 | none | none | 0x800B5A30 |
| `src/dh3/engine/system.c` | 0x80071B54 | 0x80086FA0 | 0x80094174 | 0x800B5A40 |
| `src/dh3/ui/text.c` | 0x80074C84 | 0x8008702C | 0x800972D4 | 0x800B5A48 |
| `src/dh3/ui/font.c` (*provisional*) | none | none | 0x800972F4 | 0x800B5A74 |
| `src/dh3/movie.c` | 0x80077164 | none | 0x8009DC7C | 0x800B5A8C |
| `src/dh3/engine/exe_load.c` | 0x80077DD0 | 0x8008703C | 0x8009DD9C | 0x800B5A94 |

- **Shared strings and tables** are in `strings.c` and `tables.c`, two files with no code. They can't be in `dh2.c` or `dh3.c`: `initPrimBuffers`, `vblankHandler`, DH3's `gameTask` and others there reach `gFogR`, `gFrameStep`, `gLoadingScreen` and `gScreenShake` with a `lui` pair, and defining those in the same file turns them into `$gp` accesses. In DH2 the small data shows two blocks, with `quitTask`'s constant (0x800B637C) between them: strings from 0x800B621C, settings and colours from 0x800B6384. In DH3 the same two follow each other. **Guess:** the cuts in `.data` (0x800935D8 and 0x80093A30 in DH2, 0x80091800 and 0x80091BA8 in DH3) are where the text starts and ends, and the view tables before them belong to `map.c` and `dh3.c`, which use them.
- **One table, several labels.** splat labels every address the code reads, so a table of structs shows up as several short symbols a few bytes apart, with the same stride in each user. DH2's `gMoveKinds`, `gAnimKinds`, `gSpinKinds`, `gCameraKinds`, `gPathSpeeds`, `gPickupKinds`, `gLooks`, `gOpPages` and `gWeaponKinds` (0x80095620-0x8009715C) and DH3's `gWalkerAnims` (0x80091BC8) were split this way: each row starts with a name that only the path editor prints, or with fields only one function reads.
- **`ui/font.c`** has no code: the button masks (`gPadMasks`), the font, the arcsine table and the logo mesh, then `gZeroVec`, `gTextOt`, `gTextLeftAlign`, `gTextScaleX` and `gTextRot` (DH2 0x800B67D0 on). `drawText` in `ui/text.c` reaches all five with a `lui` pair, so another file defined them, and they follow the last constants that `ui/text.c`'s functions write. Where the cut falls in `.data` is a guess.
- **Tables placed by who uses them.** Read in address order, the tables that used to be in `tables.c` go through their users in link order. DH2: `gfx/anim.c` from 0x80093EC0 (bones), `game_3DE84.c` from 0x80094BB0 (the path editor's names and tables). DH3: `game_3B178.c` from 0x800923C4, `gfx/anim.c` from 0x800929B0, `ui/menu.c` from 0x80093174. In DH3 two string literals confirm it: `gExitSignTexts` points at one inside `game_3B178.c`'s small data (0x800B5848) and an unused menu at one inside `ui/menu.c`'s (0x800B589C). The exact first item of each block is a guess.
- **`gViewRowStart`** is one 32 by 32 table (DH2 0x80092AD4, DH3 0x80090DD4); `spawnTrafficRow` starts at row 18.
- **`.sbss` starts inside the EXE files.** The startup code (`start`) clears memory from 0x800A2C9C (DH1), 0x800B67F8 (DH2) and 0x800B5A9C (DH3) up to its end address, so everything from there on is uninitialised, and the zeros after it in the file only fill the last 2048-byte sector. The yaml files end the data there, and the Makefile adds the zeros.
- **Small data** used by several files, and the zero-filled variables at its end, can't be placed by the order alone. The zero-filled ones that a file reaches through `$gp` are `static` in that file (`gCdPos` in DH2's `engine/cd_audio.c`), and their bytes come from the last file with small data.
- **The map file's small data** ends before `gQuitRect` (0x800B621C), the first item whose users all lie after 0x8002318C. A short string written by 0x80023920 (`D_800B637C`) is in `dh2.c`'s small data, which agrees.
- **DH2 and DH3 declarations**: a file with functions that other files call has a header in `include/<exe>/`, in the same folder as in `src/<exe>/`. Variables are declared in headers only, never in a `.c` file: in the header of the file that owns them, or in `game.h` with what `dh2.c` or `dh3.c` shares. Shared types are in `game_types.h`. A function that a file calls before declaring it was called without a prototype in the original, so it stays declared in that file.
- **DH1 declarations**: each file has a header in `include/dh1/`, in the same folder as in `src/dh1/`, with the functions it defines and the variables it owns. Variables are declared in headers only, never in a `.c` file; a function that only one file uses is declared in that file. PsyQ functions are in `include/psyq/`, by library. The owner of an initialised variable comes from the section layout above; for the uninitialised ones (from 0x800A2E84) nothing in the binary shows it, so it is *provisional*: the file that writes the variable most. A function stays declared in its `.c` files when they declare it differently or call it without a prototype.
- **Variables with two declarations.** Three variables match only when one or two files declare them in another form, so each form has its own header: `gTexInfo` in DH1 (`gfx/tex_info.h`, and `gfx/tex_base.h` for `gfx/draw.c` and `object/scenery.c`), `gTaskCount` in DH2 (`engine/task_count.h`, and `game_46C30.h` for the debug view) and `gPadTypes` in DH3 (`engine/pad_types.h`, and `engine/pad_type.h` for `ui/high_score.c`).
- **Types** used by more than one file go in `include/` (`include/task.h` for `struct Task`, shared by DH2 and DH3). Types and function prototypes only one file needs stay in it.

`make check` runs after each cut.
