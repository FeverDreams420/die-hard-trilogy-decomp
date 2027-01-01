#ifndef DH3_GAME_4C828_H
#define DH3_GAME_4C828_H

/* Shared by src/dh3/game_4C828.c. */

#include "common.h"

extern u8 *gMapObjs;
extern u16 gSpawnerCellStart[];
extern s32 *gSpawnerData;
extern s16 gSpawnerCount;
extern s16 gSpawnerError;

void swapCameraTask(void);
s16 updateWalkers(void);
void loadSpawnersTask(void);
void clearBombPoints(void);
void initSpawners(void);
void setSpawnerObj(s16 i, s32 v);

#endif /* DH3_GAME_4C828_H */
