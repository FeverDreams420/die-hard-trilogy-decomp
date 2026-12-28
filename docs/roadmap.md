# Roadmap

Matching every function is not the same as a finished decompilation. This page says what "finished" means here, in two milestones:

- **1.0: the three games are decompiled.** DH1, DH2 and DH3 build from readable C, code and data, with nothing left unnamed or untyped.
- **2.0: the whole disc is decompiled.** All seven EXEs are built, the PsyQ libraries are accounted for, and the code can grow or move without breaking.

The rules in [CONTRIBUTING.md](../CONTRIBUTING.md) don't change along the way. Every commit keeps `make check` at `OK`, and a milestone is never reached by allowing register pins, empty barriers or inline asm.

Counts are from Dec 28, 2026. [Counting](#counting) has the commands to refresh them.

## Where things stand

Game code only, without the PsyQ libraries:

| | DH1 | DH2 | DH3 | Total |
| --- | --- | --- | --- | --- |
| Functions matched | 666 / 666 | 836 / 841 | 909 / 912 | 2,411 / 2,419 |
| Code bytes matched | 100% | 99.4% | 99.6% | |
| Marked fakes (including one per game in PsyQ code) | 4 | 2 | 2 | 8 |
| Unnamed `D_` globals (including PsyQ's) | 186 | 312 | 220 | 718 |
| `extern` lines in `.c` files | 332 | 942 | 1,018 | 2,292 |
| Uses of `unk` fields | 65 | 185 | 202 | 452 |
| Raw offset casts (approximate) | 1 | 1 | 10 | 12 |
| Files still named after an address | 0 | 5 | 9 | 14 |

With the PsyQ libraries included:

| | DH1 | DH2 | DH3 | Total |
| --- | --- | --- | --- | --- |
| Functions matched | 924 / 1,063 | 1,094 / 1,227 | 1,165 / 1,289 | 3,183 / 3,579 |
| Code bytes matched | 97.4% | 97.5% | 97.5% | |
| Data items still in assembly | 319 | 430 | 344 | 1,093 |
| Symbols at a fixed address | 706 | 715 | 839 | 2,260 |

Most of the data still in assembly belongs to PsyQ. About 165 items are used by game code: 9 in DH1, about 111 in DH2 and about 44 in DH3. Another 34 or so have no user found yet.

## 1.0: the three games are decompiled

### Code

- [x] DH1: every game function matches
- [ ] DH2: match the last 5: `saveGame`, `drawPointNumber`, `addHeart`, `createPickup`, `orientAnim`
- [ ] DH3: match the last 3: `saveGame`, `findPathPos`, `pushCar`
- [ ] Replace the fakes in game code with plausible C: `drawScores` (all three games) and `loadObjectsTask` (DH1)

These functions have had many attempts already; [stuck.md](stuck.md) has the leads. They need a new idea rather than more tries, so the rest of 1.0 doesn't wait for them.

### Data

- [ ] DH1: the 9 pad variables in `engine/exe_load.c`
- [ ] DH2: the items used by game code, nearly all in `engine/exe_load.c`
- [ ] DH3: the same; many of the DH2 types should carry over
- [ ] Find the owner of the items with no known user, or note that they are unused

An item is done when it is a typed definition in the file that owns it: an array, struct or string, not a block of words.

### Names and types

- [ ] Name the `D_` globals used by game code
- [ ] Declare each global once, in its owner's header, and remove the `extern` lines from the `.c` files
- [ ] Replace `unk` fields with real names where the code shows what they are for
- [ ] Replace the raw offset casts with struct fields. A few in DH1 are needed for the match; those keep a comment saying so

Keep an address-based name when there is no evidence for a better one. A wrong name is worse than none.

### Files

- [ ] Give the `game_*.c` files in DH2 and DH3 names that describe their contents
- [ ] Settle the boundaries marked *provisional* in [tu-map.md](tu-map.md), or record that the evidence can't settle them

### Project

- [ ] README: add the build steps (`make split`, `make`, `make check`) and remove the link to `tools/README.md`, which doesn't exist
- [ ] Choose a licence
- [ ] CI: run the checks that need no game files on every push, such as no game data, no pins or barriers, and no new `extern` lines in `.c` files

`make check` needs the original EXEs, so it can't run in public CI without a private copy of them. It stays a local step until that is solved.

**1.0 is done when** every box above is ticked and a fresh clone builds all three games by following the README alone.

## 2.0: the whole disc is decompiled

### The other EXEs

The disc has four more programs. Many of their functions are PsyQ code or shared code that already matches in the games, so the new work is mostly the last column.

| EXE | Role | State | Functions found | Not recognised as library code |
| --- | --- | --- | --- | --- |
| `SLUS_001.19` | First boot | not in the build | 465 | 39 |
| `BOOT.EXE` | Starts the other EXEs | builds from assembly | 230 | 8 |
| `LOADER.EXE` | Game-select menu | not in the build | 700 | 178 |
| `SLIDE.EXE` | Slideshow | not in the build | 492 | 80 |

- [ ] `BOOT.EXE` in C. It is the smallest, so it goes first
- [ ] `SLUS_001.19`: build from assembly, then in C
- [ ] `LOADER.EXE`: build from assembly, then in C
- [ ] `SLIDE.EXE`: build from assembly, then in C
- [ ] Bring each one to the 1.0 standard for data, names and headers

### PsyQ libraries

388 `INCLUDE_ASM` lines are left in the three games' `psyq*.c` files. Most are BIOS call stubs and GTE routines that look like assembly in Sony's source too, so there is no C to recover.

- [ ] Sort them into original assembly and C that hasn't matched yet
- [ ] Mark the original assembly as such in the build, so progress counts it separately
- [ ] Match the rest, or record why not. `get_alarm` is one: the only match so far needs a fake
- [ ] Replace the `StCdInterrupt` fake (all three games) with plausible C
- [ ] Turn the library data into typed C

### Shiftability

A shiftable build still works when code or data changes size. This one doesn't: 2,260 symbols are pinned to fixed addresses in the linker inputs. It matters for two reasons: mods need it, and it shows that no address is hidden in the code as a plain number.

- [ ] Let the linker place each game's variables, instead of listing their addresses
- [ ] Find addresses written as plain numbers in code and data, and replace them with symbols
- [ ] List the addresses that have to stay fixed, such as hardware registers and the shared block at 0x80012800
- [ ] Add a test build with padding inserted, and play each game from it

**2.0 is done when** all seven EXEs match, every function is either C or marked as original assembly, and the padded builds play correctly.

## Later

Useful, but not part of either milestone:

- Other releases of the game, built from the same sources
- Documentation for the level, model and sound formats
- Tools that extract the assets and build them back into identical files

## Suggested order

1. README fixes and the licence: small, and they help everyone who arrives.
2. The DH2 and DH3 game data. Typing it also names many `D_` globals and shows which file owns them.
3. Headers and `extern` lines, one file at a time, with field names as they become clear.
4. File names and boundaries, once the data has an owner.
5. CI, so the finished parts stay finished.
6. `BOOT.EXE`, as the start of 2.0.

The last 8 functions fit in whenever there is a new idea.

## Counting

Run these from the repo root in WSL after `make`. Change `dh2` for the other games.

| Count | Command |
| --- | --- |
| Functions and bytes | `python3 tools/progress.py`, and with `--psyq` to include the libraries |
| Data items in assembly | `grep -rhE '^INCLUDE_(DATA\|RODATA\|SDATA)\(' src/dh2 \| wc -l` |
| Assembly left in PsyQ | `cat src/dh?/psyq*.c \| grep -c '^INCLUDE_ASM('` |
| Unnamed globals | `grep -c '^D_' config/symbol_addrs.dh2.txt` |
| `extern` lines in game code | `grep -rh '^extern ' src/dh2 --include=*.c --exclude='psyq*.c' \| wc -l` |
| `unk` fields used in game code | `grep -rhoE '\bunk_?[0-9A-F]+\b' src/dh2 --include=*.c --exclude='psyq*.c' \| wc -l` |
| Marked fakes | `grep -rh 'FAKE:' src/dh2 \| wc -l` |
| Files named after an address | `ls src/dh?/game_*.c \| wc -l` |
| Fixed-address symbols | `grep -c = build/dh2.undefined_syms_auto.txt` |

In a terminal, type `\|` as a plain `|`; the backslash is only there for the table.

The function counts for the other four EXEs come from Ghidra's library signatures ([compiler-notes.md](compiler-notes.md)). Some of the functions not recognised as library code may still belong to it.
