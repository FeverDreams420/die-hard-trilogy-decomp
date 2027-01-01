#ifndef DH1_UI_RESULTS_H
#define DH1_UI_RESULTS_H

/* Level results (src/dh1/ui/results.c). */

#include "common.h"
#include "psyq/libgte.h"
#include "dh1/object.h"
#include "dh1/vec.h"

/* A row of six characters on the results screen. They walk in from start to
 * pos, then get knocked down or walk away. */
typedef struct {
    SVECTOR pos[6];
    SVECTOR vel[6];
    SVECTOR rot[6];
    SVECTOR start[6];
    Anim anim[6];
    s16 walk[6];
    s16 state[6];
    s16 knockPhase[6]; /* only written */
    s16 unk204; /* only cleared */
    s16 unk206; /* only cleared */
    u8 pad208[2];
    s16 z;
    s16 kind[6];
} ResultsRow;

/* Task data of the results screen. It turns into HighScoreScreen or NameEntry
 * when the screen ends, so the three start with the same camera fields. */
typedef struct {
    s16 camAngle;
    s16 camHeight;
    ResultsRow *rows[3];
    u8 pad10[0xC];
    s16 knocked;
    s16 knockDelay;
    u8 pad20[2];
    s16 count;
    u8 pad24[2];
    s16 killPercent;
    s16 percent2; /* second tally; always 0 */
    s16 percentLeft;
    s16 tally;
    s16 unk2E; /* only set to 1, with tally */
    s16 timer;
    u8 pad32[2];
    s16 slot;
    u8 pad36[2];
    u32 bonus;
    u32 bonusStep;
    s16 noneKnocked; /* only written: -1 until the first one falls */
    s16 state;
    s16 target;
    s16 perPercent;
    s16 multiplierZoom;
    s16 percentZoom;
    s16 prevTally;
    u8 pad4E[2];
    s32 finalScore;
} ResultsScreen;

extern s16 gScoreScreenOn;
extern char gMultiplierText[];

void drawSkipHelp(void);
void resultsInitTask();
void createSmokePuff(SVECTOR *, s16, s16);

#endif /* DH1_UI_RESULTS_H */
