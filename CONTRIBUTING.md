# Contributing

Thanks for helping. The goal is C that rebuilds DH1, DH2 and DH3 byte for byte, written the way the original programmers could have written it. These rules keep every contribution easy to check and merge.

## A match is not the finish line

The aim is the source code the developers wrote, or as close to it as the evidence allows. Matching bytes don't prove that. Many different pieces of C compile to the same instructions, and most of them are code nobody would have written in 1996.

So there are two tests, and a function has to pass both:

1. **Does it match?** `make check` answers this.
2. **Would the developers have written it this way?** Only a person reading the code can answer this. Look at the types, the structs, the loops, the file it sits in, and how similar functions in the game are written.

The original names and comments are gone, so some of it will always be a best guess. When two versions both match, choose the one that fits the surrounding code. The rules below all come from this.

## What to work on

- **Wanted now:** unmatched DH2 and DH3 game functions. Each one is an `INCLUDE_ASM` line in `src/dh2/` or `src/dh3/`.
- **Good starting points:** `python3 tools/twins.py` lists functions with a close relative elsewhere in this repo, and `docs/stuck.md` lists the ones that need a fresh idea.
- **Not wanted for now:** `SLUS_001.19`, `BOOT.EXE`, `LOADER.EXE` and `SLIDE.EXE`.
- **Ask first:** open an issue before renaming, moving or restructuring files, changing the build, or taking on a large batch. It avoids two people doing the same work.

## Rules

1. **`make check` prints `OK` for every EXE, on every commit.** A match reported by another tool or website doesn't count until it builds here.
2. **Your own work only.** Don't copy C from other decompilations, leaked source or SDK source, even with the names changed. This includes PsyQ library functions. Reusing matched C from this repo is fine.
3. **Plausible C only.** Use real types, struct fields and natural loops. Raw m2c output is a starting point, not a submission: see [Cleaning up an m2c draft](#cleaning-up-an-m2c-draft).
4. **No tricks to force a match.** No inline assembly outside the GTE macros in `include/gte.h`, no register pins, no empty barriers such as `do {} while (0)`. If you think one is unavoidable, open an issue with the diff and wait for a yes.
5. **Use the project's compiler settings.** They are in the `Makefile`: GCC 2.5.7 `-O2 -G8` for game code, GCC 2.6.3 `-O2` for the PsyQ libraries. Never change them for one function; see [Fitting into the build](#fitting-into-the-build).
6. **No game data.** No executables, assets, disc images or generated assembly. Use your own dump in `disc/`.
7. **Keep comments useful.** Explain the code where it needs it. Remove everything a tool added.
8. **Know what you submit.** Use any tools you like, but check the result yourself and be ready to explain it in review.

## Cleaning up an m2c draft

m2c works out what the instructions do. It can't know what the data means, so its output has the right logic but not the right source. A draft that matches the bytes is still not finished.

A typical draft:

```c
/* machine draft, score 0 */
void func_80012345(void *arg0) {
    s16 temp_v0;

    temp_v0 = M2C_FIELD(arg0, s16 *, 8) - 1;
    M2C_FIELD(arg0, s16 *, 8) = temp_v0;
    if (temp_v0 == 0) {
        func_80012400(M2C_FIELD(arg0, s32 *, 0xC));
    }
}
```

The same function, ready to submit:

```c
/* in the header */
typedef struct {
    SVECTOR pos;
    s16 timer;
    u8 padA[2];
    struct Task *target;
} Unk80012345;

/* in the C file */
void func_80012345(Unk80012345 *obj) {
    obj->timer--;
    if (obj->timer == 0) {
        func_80012400(obj->target);
    }
}
```

What to change:

- **Offsets become struct fields.** `*(s16 *)((u8 *)p + 8)` says where a value is, not what it is. Look for an existing struct in `include/` first: compare the offsets and sizes, and the other functions that take the same pointer. Extend that struct instead of adding a second one for the same data.
- **Unknown fields are fine.** Name them by offset (`unk14`) and fill gaps with `pad` arrays (`u8 pad8[8]`), as the existing headers do. Give a field a real name only when the code shows what it's for.
- **Repeated offsets become arrays.** `p + i * 0x24` is usually `arr[i]`, where the element is a 0x24-byte struct.
- **Use the library's types.** If it looks like an `SVECTOR`, `MATRIX` or `POLY_FT4`, use the one in `include/psyq/`.
- **Give every pointer its real type.** No `void *` or `s32` arguments that are cast on every use, no `M2C_UNK`, and a proper prototype for each function you call.
- **Rename the temporaries.** `temp_v0`, `var_s1` and `arg0` describe registers. Use names that describe the value, and drop temporaries that aren't needed.
- **Restore the control flow.** Turn `goto` and `do`/`while` with a guard into the `for`, `while` or `switch` they came from. Keep a `goto` only if nothing else matches.
- **Delete what the tool added.** That means the `M2C_` macros and their `#ifndef` block, `/* extern */` notes, score or attempt comments, and lines about where a draft came from.

This isn't only about looks. The compiler can produce different instructions for a struct field, an array element and a cast with an offset, so the right types often fix the last differences. They also let the next function that uses the same data start from a known struct.

**Score again after each change.** If cleaning up breaks the match, find out which step did it. That usually shows that a type or the order of two statements is wrong. Don't go back to the cast to keep the match; if you can't solve it, say so in the pull request.

## Fitting into the build

A function here isn't compiled on its own. It has to match as part of its source file, with that file's settings.

### One file per module, not per function

The original was built from source files that each held many functions, and the C here is laid out the same way. For example, `src/dh1/gfx/camera.c` holds the camera code, and `docs/tu-map.md` lists the DH1 files. This affects the match as well as the layout:

- **Order matters.** The compiler writes functions in the order they appear in the file, so each one has to stay in address order. Its `INCLUDE_ASM` line already marks the right place.
- **Data is shared.** Strings, constants and jump tables are written in file order too. A function can match on its own and still move another function's data when it's added to its file.
- **Small globals depend on the file.** With `-G8`, a small global that's defined in the file is reached through `$gp`. A plain `extern` is not.
- **Declarations are shared.** The whole file uses the same types and prototypes, so they have to agree. A private copy of a struct, or a prototype that contradicts the header, breaks the other functions.

So put your C where the `INCLUDE_ASM` line was, and:

- don't add a file for one function
- don't add your own `common.h` or a second set of types; use `include/types.h` and the headers that are there
- don't repeat a declaration that a header already has
- put a type or prototype in a header under `include/` if more than one file needs it

Function and global names live in `config/symbol_addrs.<exe>.txt`. Keep `func_XXXXXXXX` until you have evidence for a better name.

### One set of compiler settings

| Code | Compiler | Flags | ASPSX |
| --- | --- | --- | --- |
| DH1 game code | GCC 2.5.7 | `-O2 -G8` | 2.34 |
| DH2 and DH3 game code | GCC 2.5.7 | `-O2 -G8` | 2.21 |
| PsyQ libraries (`psyq.c`) | GCC 2.6.3 | `-O2`, with maspsx at `-G0` (no `$gp` access) | 2.34 |

`docs/compiler-notes.md` explains how these were found. The `Makefile` applies them to whole files, because one file is one run of the compiler. Two functions in the same file can't use different versions or flags.

- **Test with these settings from the start.** Very short functions often match under several compilers, so a match somewhere else proves little.
- **Don't switch compilers to get a match.** If a function matches only with another version, or with an extra flag such as `-fno-strength-reduce`, the C is still wrong. Treat it as unmatched and keep working on the source.
- **A compiler newer than the game is never the answer.** Die Hard Trilogy came out in 1996.
- **If you think a setting is wrong,** open an issue. It takes several functions from the same file that all point to the same setting, not one.

If you worked in another tool or on a site such as decomp.me, use the settings above there. Then move the C into its real file here and run `make check` before you call it a match.

## Matching a function

Set up the build with the [README](README.md), then work from the repo root in WSL or Linux. `func_80012345` stands for your function:

1. Read the assembly: `bash tools/match.sh asm dh2 func_80012345`
2. Get a rough draft: `bash tools/match.sh m2c dh2 func_80012345`
3. Rewrite the draft as clean C and put it in place of the `INCLUDE_ASM` line. If the function uses strings, constants or a jump table, see "Data layout" in `docs/compiler-notes.md`.
4. Score it: `bash tools/match.sh score dh2 func_80012345` prints `MATCH` or how many instructions differ.
5. Look at what's left: `bash tools/match.sh diff dh2 func_80012345`. Search the idioms in `docs/compiler-notes.md` for the symptom.
6. Check everything: `make check`. If you changed anything in `config/` or any data lines, run `make split` first.

If it won't match, put the `INCLUDE_ASM` line back and add a row to `docs/stuck.md` saying what's left and what you tried. If only registers or instruction order differ, you can keep the C as a `NON_MATCHING` block; follow `docs/non-matching.md`.

## Commits and pull requests

- **One function per commit**, named like `Match func_80012345 (DH2)`. Matching twins of the same function can share a commit.
- **Keep pull requests small:** about ten functions or fewer, one game or topic at a time, based on the current `main`.
- **Don't mix** matches with cleanup, renames or formatting.
- **Send a pull request,** not a zip or an export from another tool.

Before you open it, check that:

- [ ] `make check` prints `OK` for every EXE
- [ ] `make nonmatching` builds, if you added or changed a `NON_MATCHING` block
- [ ] the C is your own work, uses real types, and has no leftover tool comments or `M2C_` macros
- [ ] each function is in its existing file, and the compiler settings are unchanged
- [ ] no game data or generated files are included
- [ ] the description lists the functions, and anything you're unsure about
