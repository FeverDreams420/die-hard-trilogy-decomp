# DH1 names confirmed at runtime

These fields were named only after a change in RAM and the code that uses them agreed. The values come from a PS1 emulator running DH1's first level (Garage). It was advanced a few frames at a time with one button held, and RAM was read between steps.

To reproduce: start a new game, wait for the lift to open (`D_801F7D50.unk0` is NULL until then), and read the addresses below before and after each action. The player's object is `D_801F7D50.unk0->vals`, `PlayerObj` in `include/dh1/object.h`. Its address changes between runs, so its fields are given as offsets.

## Player and enemy objects

| Field | Offset | Action | Observed | Code |
| --- | --- | --- | --- | --- |
| `x`, `y`, `z` | 0x00, 0x02, 0x04 | hold Up | `x` 9062 -> 9141 -> 9268 -> 9441, steady when idle; `y` 1024 -> 1864 -> 1944 -> 1024 in a jump (Triangle) | passed as the position to `distanceXZ` and `func_8005A22C` |
| `yaw` | 0x12 | hold Right | 3402 -> 3426 -> 3482 -> 3552 -> 3630, steady when idle | the angle used for aiming and movement |
| `turnRate` | 0xCE | hold Right, then Left | 16 -> 32 -> 36, then -16 -> -32 -> -36; 0 when idle | stepped towards 0x20, then 0x40 (`func_8005B144`, `func_8005B0F0` for the other side) and added to `yaw` |
| `state` | 0x2C | one button at a time | 12 idle, 0 walking or firing, 1 L1, 2 R1, 5 L2, 7 Square (throw), 4 then 8 Triangle (jump, landing), 9 when shot | selects the action function in `func_8005D1B4`; `func_8005B5C0` sets 7 for a throw |
| `damage` | 0xBE | get shot, shoot an enemy | 0 -> 3 for one step, then 0 | subtracted from `health`, then cleared |
| `health` | 0xF2 | get shot | 12 -> 9 -> 6 -> 3, then death and back to 12 | `func_8005217C` adds to it and caps it at 12; zero or less kills |
| `health` (enemy) | 0xF2 | shoot an enemy | 2 -> 1 -> -2, the task then switches to its death function | same test in the enemy functions |
| `fireDelay` | 0xF0 | press Cross | 0 -> 10 on the shot, counting down (9 -> 7 with an empty clip), back to 0 once Cross is released | firing needs it to be 0 (`func_8005B6AC`) |
| `weapon` (player) | 0xF4 | walk over the weapon at -10480, -13344 | 1 -> 5, with `ammo` 15 -> 30 and the HUD icon changing from pistol to shotgun | `func_80050A98` sets it to 5 for this pickup (kind 13); it also indexes the weapon animation tables |
| `ammo` | 0xF6 | press Cross | one less per shot, the same number as on the HUD; 0 -> 15 on reload | `--ammo` per shot, set to 15 when empty |
| `grenades[0]` | 0xF8 | press Square | 2 -> 1 -> 0, the same number as on the HUD | `grenades[unkFE]--` on a throw; the other two types were not seen in play |

## Game state (`D_801D2068`)

| Field | Address | Action | Observed | Code |
| --- | --- | --- | --- | --- |
| `score` | 0x801D2068 | kill an enemy | 0 -> 2500 -> 4375 -> ... -> 5000, the same number as on the HUD | drawn by the HUD |
| `pendingScore` | 0x801D206C | kill an enemy | 2500 -> 625 -> 157 -> ... -> 0 while `score` rises by the same amounts | `func_80049820` adds points here (5000 for a kill, 5 for hitting a body, both seen); they are moved into `score` over the next frames |
| `unk2E.pulse`, `pulseStep` | 0x801D2098, 0x801D209A | none | moves between 0 and 0xFFF in steps of 0x40, and the step changes sign at each end | blends the colours of the score digits |
| `unk2E.lives` | 0x801D209C | die | 2 -> 1 -> 0, the same number as on the HUD | `func_8003BA6C` changes it, caps it at 15 and ends the game below 0 |

## Globals

| Name | Address | Action | Observed | Code |
| --- | --- | --- | --- | --- |
| `gPadHeld` | 0x800A3144 | press Cross (0x40), Right (0x2000), Up (0x1000) | the button's bit is set while it is held | the inverted pad data (`func_800207DC`) |
| `gPadPrev` | 0x800A316C | same | `gPadHeld` one step later | copied from `gPadHeld` before each read |
| `gPadPressed` | 0x800A343C | press Cross | 0x40 at the press only, 0 while held | `~gPadPrev & gPadHeld` |
| `gPadReleased` | 0x800A34CC | release Cross | 0x40 at the release only | `gPadPrev & ~gPadHeld` |
| `gCameraPos` | 0x800A3194 | hold Up | follows the player, then settles | subtracted from every drawn position (`func_80021BE4`) |
| `gCameraRot` | 0x800A2FC4 | hold Right | `vy` 3399 -> 3505 -> 3607, trailing the player's `yaw` | builds the view matrix (`func_80021BE4`) |
| `gEnemiesLeft` | 0x800A3054 | kill enemies | 14 -> 13 -> 12, the same number as on the HUD's card | counted up for each enemy spawned, drawn by the HUD |

The high-score name entry was also reached: its wheel of letters runs `func_800630D0`, which is in `name_entry.c`.

## Not confirmed, left as `unk`

- `PlayerObj.unk100` looks like armour (pickup kind 5 sets it to 5), but no such pickup was found.
- `EnemyObj.unkF4` indexes the same weapon tables as the player's `weapon`, but was not seen to change.
- `PlayerObj.unkFE` picks the grenade type in the code, but it stayed 0.
- `Unk801D2096.unk8`, `unkA`, `unkC` and `unk10`..`unk14` are where the code saves the weapon, ammo, health and grenades between levels. They held the starting values throughout, since no level was finished.
- `D_800A307C` indexes the level table and was 0 in the first level. No second level was loaded to see it change.
- `D_800A32F4` is counted next to `gEnemiesLeft`, but stayed 3.
