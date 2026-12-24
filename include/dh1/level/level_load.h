#ifndef DH1_LEVEL_LEVEL_LOAD_H
#define DH1_LEVEL_LEVEL_LOAD_H

/* Level loading (src/dh1/level/level_load.c). */

#include "common.h"
#include "psyq/libgpu.h"
#include "dh1/object.h"
#include "dh1/world.h"

extern u16 gLevelFloorY[];
extern u8 *gSpawnRecords;
extern s16 gLoadState;
extern u16 *gHeightCells;
extern s16 gSpawnTriggerCount;
extern s32 gColliderLists;
extern CharacterLook *gLooks;
extern s16 *gCellNodes;
extern s16 gPathNodeCount;
extern s16 gLookCount;
extern u8 *gRoutes;
extern s32 gLevelSoundMem;
extern void *gLoadPtr;
extern u8 *gSpawnTriggers;
extern void (*gLoadDoneFunc)(void);
extern struct LevelObject *gLevelObjects;
extern Grid gGrid;
extern u16 gGridHeightsPerRow;
extern s16 gRadarClut[];
extern u8 *gModels[];
extern s16 gFaceTypeCounts[];
extern unsigned short gTempPalette[16];

void resetCdDrive(void);
void *getPackEntry(void *, s16);
void func_8003E474(void);
void loadFileTask(void);
void startFileLoad(void *, s32);
void loadLevelTask(void);
void loadCommonTextures(void);
void LoadImage(RECT *rect, u32 *p);

#endif /* DH1_LEVEL_LEVEL_LOAD_H */
