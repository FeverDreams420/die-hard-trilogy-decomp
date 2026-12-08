# Non-matching C

Matching a large function byte for byte is slow. The logic usually comes out quickly, but the last register-allocation and scheduling differences can take hours of permuter runs. The PC port only needs C that behaves like the original. So a function that doesn't match yet can carry a working C version next to its assembly:

```c
// NON_MATCHING: register allocation in the loop (12 lines)
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1", func_8004D650);
#else
void func_8004D650(void) {
    ...
}
#endif
```

The normal build (`make`, `make check`) still assembles the original instructions, so the EXEs keep matching. `make nonmatching` builds a second tree in `build/nm/` with `NON_MATCHING` defined, which compiles the C versions instead.

## Rules

- **Same standard of C as a match.** Use the original compiler's view of the world: the real types, no register pins, no asm, no `// FAKE`. The C should be something the original programmer could have written, so that the match can be finished from it later.
- **Behaviour must be the same.** Only add a version whose output, under `bash tools/match.sh nmdiff <exe> <func>`, differs from the original in ways that don't change behaviour: register numbers, instruction order, which of two equal branches comes first. If a difference might change behaviour (a missing store, a different constant, a signed/unsigned load), fix it first.
- **Say what is left.** The `// NON_MATCHING:` line above the block names what still differs and roughly how many diff lines. That's where to start when you come back to the function.
- **Leave the data alone.** The function's `INCLUDE_RODATA`, `INCLUDE_SDATA` and `INCLUDE_DATA` lines stay where they are, because the matching build needs them. The C version gets its own string literals and jump tables. Declare the globals it uses `extern`; don't define them in C, or the `build/nm` link has the symbol twice.
- **Except jump tables.** A `jtbl_` item holds addresses of labels inside the function's assembly, so with `NON_MATCHING` defined it can't link. Wrap its `INCLUDE_RODATA` line in its own `#ifndef NON_MATCHING` / `#endif`.
- **Keep it compiling.** Run `make nonmatching` before committing a `NON_MATCHING` block, next to `make check`.

## When it matches

Delete the `// NON_MATCHING:` line, the `#ifndef NON_MATCHING`, the `INCLUDE_ASM` line, the `#else` and the `#endif`, then handle the data as for any match (jump tables, `$gp` variables; see `docs/compiler-notes.md`).

## Hand-written functions

Some functions were written in assembly in the original, so no C compiled with GCC and ASPSX can match them. Splat marks them `/* Handwritten function */` when it finds instructions the compiler never produces. The usual signs are `mfc2` reads with no load-delay `nop` between them, direct use of `$at`, and dead or unfinished work such as a `mult` whose result is never read. Such a function counts as done once its assembly is kept as source:

1. Copy splat's file to `src/<exe>/asm/<name>.s` without the address and byte comments, the `/* handwritten instruction */` notes and the `nonmatching` line. Without that line the function counts as matched. Add a header comment saying what the function does and why it can't be C.
2. Point the `INCLUDE_ASM` line at the new folder and mark the block `// HANDWRITTEN:` instead of `// NON_MATCHING:`. Keep the C version under `#else`, because the port still needs C:

```c
// HANDWRITTEN: the original is assembly (src/dh1/asm/func_800292FC.s); the C is for the port
#ifndef NON_MATCHING
INCLUDE_ASM("src/dh1/asm", func_800292FC);
#else
s32 func_800292FC(void) {
    ...
}
#endif
```

The C version follows the same rules as any `NON_MATCHING` block, so it has to behave like the assembly, odd parts included. For example, `func_80029488` uses its texture offset unscaled because the original never reads the `mult` result.

`python3 tools/progress.py` counts these functions as matched and also lists them on a line of their own. Only functions in the games' own code belong here. The hand-written PsyQ functions stay in `psyq.c`, which the progress numbers leave out.

### Library code from another compiler

DH1's light-gun and pad library (the `GUN_OBJ_*`, `*PAD` and `*Gun` functions in `src/dh1/gun.c`) was linked in already compiled, and not with GCC. Its temporaries start at `$t6` (GCC starts at `$v0`), it keeps arguments in the caller's home slots at `0($sp)` instead of opening a frame (`GUN_OBJ_8C`), and it fills branch delay slots by copying the first instruction of the branch target, as the MIPS assembler does (`check_machine`). No GCC version produces that, so these functions are kept as assembly source the same way, in `src/<exe>/lib/`, and marked `// OTHER_COMPILER:`:

```c
// OTHER_COMPILER: built with another compiler (src/dh1/lib/StartGun.s); the C is for the port
#ifndef NON_MATCHING
INCLUDE_ASM("src/dh1/lib", StartGun);
#else
void StartGun(void) {
    D_800A2D7E = 1;
}
#endif
```

They count as matched, and `progress.py` lists them on a line of their own. The `NEWGUN_OBJ_*`, `_InitGun`, `read_gun_*` and `*_gun_flag` pieces in the same file belong to a hand-written assembly module (interrupt code that is copied to the exception vector), so they go in `src/<exe>/asm/` as `// HANDWRITTEN:`. Some of them are data words rather than code; their C version under `#else` is a variable definition.

## What the build/nm EXEs are for

They only check that the C versions compile and link, and they feed `match.sh nmdiff`. They don't run: code after a longer function moves to new addresses, but the EXE header and some data tables still hold the original ones.

`python3 tools/progress.py` lists the `NON_MATCHING` functions on a separate line. They don't count towards the matched percentage, or towards the progress report.
