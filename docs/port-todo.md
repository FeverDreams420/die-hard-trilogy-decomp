# Port to-do

Places where the matching C has something a native port has to rewrite.

## Probable original inline asm

Plain C under GCC 2.5.7 does not produce these instructions, so the original
source most likely had inline asm here too. That is inferred from the compiled
code, not confirmed by any source; the macro names are guesses.

| Macro | Where | What the port does |
| --- | --- | --- |
| `GET_RA(var)` (`include/common.h`): `sw $31` into a global | DH3 `removeTasksByFlags`, `createTask`; DH2 `removeTasksByFlags`, `createTask` | Remove the line. It records the caller's return address, probably for debugging; nothing reads it for game logic as far as known. |
| `TRAP()` (`include/common.h`): bare `break 7` debug trap | DH2 (46): `creditsTask`, `initGameTask`, `loadModelsTask`, `startModelLoad`, `initFixedCameraTask`, `gameTask`, `resultsFrameTask`, `waitLogoTask`, `startQuit`, `waitBootLoadTask`, `startBootLoadTask`, `startLoadingTask`, `startLevel`, `imageZoomTask`, `imageZoomInitTask`, `initAnims`, `initAnimsTask`, `copyPaths`, `copyRoutes`, `copySpawns`, `unpackLevelTask`, `copyDataTask`, `loadSoundsTask`, `loadLevelTask`, `playTask`, `routeEditorInitTask`, `startPlayTask`, `crashedTextInitTask`, `killActor`, `startCorpse`, `actorStartTask`, `sparksInitTask`, `bulletHolesInitTask`, `bloodSplatsInitTask`, `grenadeTask`, `pickupDelayTask`, `motesInitTask`, `resultsEndTask`, `fadeInInitTask`, `wipeInitTask`, `spotlightInitTask`, `highScoreInitTask`, `titleMenuInitTask`, `pauseInitTask`, `threatInitTask`, `titleTask`; also in the `NON_MATCHING` C of DH2 `swirlTask` and DH3 `swirlTask` | Replace with `abort()` (or a logged assertion). It fires when a task's next-step pointer is already the value in `gDeadTaskFunc`, which looks like a sanity check that never triggers in normal play. In `swirlTask` and `swirlTask` it guards an ordering-table index above 0xFA instead. |

## Reconstructed dead code

Code with an unused result that explains the original's registers. The compiled
code shows that a value was still read there, but not what was done with it, so
the wording is a guess.

| Code | Where | What the port does |
| --- | --- | --- |
| `else if (target == NULL) target = gCurTask->vals;` when there are no dots to draw | DH1 `radarTask` | Drop the `else if`. Nothing reads `target` afterwards. |
| Two identical arms on `gEndReason == 4` | DH2 `resultsInitTask` | Keep one arm. The original has a join there, but the condition is a guess. |
| `if (gCurWeapon == 2) max = 5;` after `max = 5;` | DH2 `addHeart` | Drop the `if`. The limit is 5 either way. |
| `if (gCurWeapon == 2) max = 5;` after `max = 5;` | DH2 `createPickup` | Drop the `if`. The limit is 5 either way. |
| `if (gSaveData == NULL) ok = 0;` before the `writeCardFile` call | DH2 `saveGame` | Drop the `if`, or return early. `ok` is set again by the call. |
| `if (value > 9999) value = 9999;` after `value` was copied to `v` | DH2 `drawPointNumber` | Drop the `if`. Only `v` is drawn. |
| `if (f->v[26].vy > 0x1000) j = 0;` in the last loop | DH2 `orientAnim` | Drop the `if`. Nothing reads `j` afterwards. |
| `if (gSaveData == NULL) ok = 0;` before the `writeCardFile` call | DH3 `saveGame` | Drop the `if`, or return early. `ok` is set again by the call. |
| `if (p->speed < 0) speed = 0;` for the player car | DH3 `pushCar` | Drop the `if`. `speed` is set again before it is read. |

## Fakes

Constructs that are only there to make the compiler's output match. Each one
carries a `// FAKE:` comment in the source.

| Fake | Where | What the port does |
| --- | --- | --- |
| One-pass `while (1) { ... break; }` around the ten-row `goto` loop | DH1 `drawScores`; DH2 `drawScores`; DH3 `drawScores` | Drop the outer loop, or write the rows as `for (n = 0; n < 10; n++)`. It runs once and changes nothing; it only makes GCC 2.5.7 rank the registers as the original did. |
| `if (variant != bits) type = 0;` after the handler call and `if (bits == 0) type = 0;` after the `if`/`else` | DH1 `loadObjectsTask` | Drop both. `type` is set again before it is next read; they only keep `variant` and `bits` in saved registers. |
| `else { *gStreamHeader; }`, a read of the sector header whose value is dropped, when the sector is not a movie sector of the selected channel | DH1, DH2, DH3 `StCdInterrupt` | Drop the `else`. The original does the read and overwrites the result, and the header is ordinary RAM, so nothing depends on it. |
