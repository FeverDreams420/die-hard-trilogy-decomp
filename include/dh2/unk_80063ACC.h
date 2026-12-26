#ifndef DH2_UNK_80063ACC_H
#define DH2_UNK_80063ACC_H

#include "psyq/libgte.h"
#include "dh2/anim.h"

typedef struct {
    Anim anim;
    u8 pad20[0xC];
} Unk800628E4_Anim;

/* Data of the task resultsRowTask: a row of figures, of which createResultsRow
 * sets up four. */
typedef struct {
    SVECTOR pos[6];
    SVECTOR vel[6];
    SVECTOR rot[6];
    SVECTOR out[6];
    Unk800628E4_Anim anim[6];
    s16 walk[6];
    s16 state[6];
    s16 knockPhase[6];
    s16 unk1EC;
    s16 unk1EE;
    u8 pad1F0[2];
    s16 z;
    s16 kind[6];
} Unk800628E4;

/* Data of the task resultsTask. */
typedef struct {
    s16 camAngle;
    s16 camHeight;
    Unk800628E4 *rows[4];
    u8 pad14[8];
    s16 knocked;
    s16 knockDelay;
    u8 pad20[2];
    s16 count;
    s16 killPercent;
    s16 innocentPercent;
    s16 healthPercent;
    s16 percentLeft;
    s16 tally;
    s16 unk2E;
    s16 timer;
    u8 pad32[2];
    s16 slot;
    u8 pad36[2];
    u32 bonus;
    u32 bonusStep;
    s16 noneKnocked;
    s16 state;
    s16 target;
    s16 perPercent;
    s16 multiplierZoom;
    s16 percentZoom;
    s16 prevTally;
    u8 pad4E[2];
    s32 finalScore;
    u32 fullBonus;
} Unk80063ACC;

#endif /* DH2_UNK_80063ACC_H */
