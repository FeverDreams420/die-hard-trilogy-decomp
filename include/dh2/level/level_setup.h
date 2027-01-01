#ifndef DH2_LEVEL_LEVEL_SETUP_H
#define DH2_LEVEL_LEVEL_SETUP_H

/* Level setup (src/dh2/level/level_setup.c). */

#include "common.h"

extern s32 *gMapData;
extern s32 *gCopySrc;
extern s32 gCopySize;
extern s32 *gMapFileBuf;

void unpackLevelTask(void);
void initLevel(s16 arg);
void showBonusText(s16 arg0);
void addPendingScore(s32 arg);
void addScore(s32 delta);
void scoreTask(void);

#endif /* DH2_LEVEL_LEVEL_SETUP_H */
