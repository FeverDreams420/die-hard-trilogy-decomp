#ifndef DH2_UI_RESULTS_H
#define DH2_UI_RESULTS_H

/* Level results (src/dh2/ui/results.c). */

#include "common.h"
#include "dh2/vec.h"
#include "dh2/game_types.h"

extern char gMultiplierText[];
extern s32 gLevelEnemyCounts[];
extern s32 gLevelInnocentCounts[];

extern void drawSkipHelp(void);
void fadeInInitTask(void);
void resultsInitTask(void);
void resultsRowTask();
void drawWhiteFade(u8 shade);

#endif /* DH2_UI_RESULTS_H */
