#ifndef DH1_LEVEL_LEVEL_FLOW_H
#define DH1_LEVEL_LEVEL_FLOW_H

/* Fades between levels and the end of a level or game (src/dh1/level/level_flow.c). */

#include "common.h"

extern s16 gGameMode;
extern s16 gRestoreScreen;
extern s16 gEndReason;
extern s16 gTransitionActive;
extern u8 gPlayerSavePercent;
extern void (*gTransitionFuncs[])(void);

void startTransition(s32 next);

#endif /* DH1_LEVEL_LEVEL_FLOW_H */
