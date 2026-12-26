# Port to-do

Places where the matching C has something a native port has to rewrite.

## Probable original inline asm

Plain C under GCC 2.5.7 does not produce these instructions, so the original
source most likely had inline asm here too. That is inferred from the compiled
code, not confirmed by any source; the macro names are guesses.

| Macro | Where | What the port does |
| --- | --- | --- |
| `GET_RA(var)` (`include/common.h`): `sw $31` into a global | DH3 `removeTasksByFlags`, `func_800724C4`; DH2 `removeTasksByFlags`, `func_8007307C` | Remove the line. It records the caller's return address, probably for debugging; nothing reads it for game logic as far as known. |
| `TRAP()` (`include/common.h`): bare `break 7` debug trap | DH2 (46): `func_8001E6EC`, `func_8001E890`, `func_80020444`, `func_80020560`, `func_8002087C`, `func_8002318C`, `func_8002359C`, `func_8002378C`, `func_80023858`, `func_80023A68`, `func_80023AC0`, `func_80023DA0`, `func_80024124`, `func_80033F74`, `func_80034154`, `func_80034A18`, `func_80034BA0`, `func_8003CCC0`, `func_8003CD9C`, `func_8003CE70`, `func_8003CF4C`, `func_8003D10C`, `func_8003D8D4`, `func_8003DAC4`, `func_8004265C`, `func_80046224`, `func_80046498`, `func_8004F9B4`, `func_80051820`, `func_80051B9C`, `func_8005472C`, `func_80056DD4`, `func_80057220`, `func_80057660`, `func_80059440`, `func_8005A9B0`, `func_8005D474`, `func_80062BD0`, `func_800643F0`, `func_800645A8`, `func_80069474`, `func_8006A474`, `func_8006DD40`, `func_8006E740`, `func_80070C08`, `func_800720E4`; also in the `NON_MATCHING` C of DH2 `func_800775BC` and DH3 `func_80076A04` | Replace with `abort()` (or a logged assertion). It fires when a task's next-step pointer is already the value in `D_800B7350`, which looks like a sanity check that never triggers in normal play. In `func_800775BC` and `func_80076A04` it guards an ordering-table index above 0xFA instead. |

## Reconstructed dead code

Code with an unused result that explains the original's registers. The compiled
code shows that a value was still read there, but not what was done with it, so
the wording is a guess.

| Code | Where | What the port does |
| --- | --- | --- |
| `else if (target == NULL) target = gCurTask->vals;` when there are no dots to draw | DH1 `radarTask` | Drop the `else if`. Nothing reads `target` afterwards. |
| Two identical arms on `D_800B72A0 == 4` | DH2 `func_800645F8` | Keep one arm. The original has a join there, but the condition is a guess. |

## Fakes

Constructs that are only there to make the compiler's output match. Each one
carries a `// FAKE:` comment in the source.

| Fake | Where | What the port does |
| --- | --- | --- |
| One-pass `while (1) { ... break; }` around the ten-row `goto` loop | DH1 `drawScores`; DH2 `func_800699F4`; DH3 `func_800631A8` | Drop the outer loop, or write the rows as `for (n = 0; n < 10; n++)`. It runs once and changes nothing; it only makes GCC 2.5.7 rank the registers as the original did. |
| `if (variant != bits) type = 0;` after the handler call and `if (bits == 0) type = 0;` after the `if`/`else` | DH1 `loadObjectsTask` | Drop both. `type` is set again before it is next read; they only keep `variant` and `bits` in saved registers. |
