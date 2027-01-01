#ifndef DH1_LEVEL_LEVEL_LOAD_H
#define DH1_LEVEL_LEVEL_LOAD_H

/* Level loading (src/dh1/level/level_load.c). */

#include "common.h"
#include "psyq/libgpu.h"
#include "dh1/object.h"
#include "dh1/world.h"

typedef struct {
    s16 dx, dz;
    s16 w, d;
    s16 yaw;
} PanelBox;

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
extern s16 gMaxLevelObjects[];
extern volatile s16 gCdDoneDelay;
extern volatile s16 gCdFirstLoad;
extern s16 gCdLoadingFile;
extern u16 *gHeightFile;
extern u16 gSpawnRecordCount;
extern volatile s16 gCdFileIndex;
extern u32 *gCdDest;
extern volatile s16 gCdWaitFrames;
extern u16 gRouteCount;
extern volatile s16 gCdSeekWait;
extern volatile s16 gCdRetries;
/* LevelObject from 0x2C: a vertical quad, four corner pointers and the corners. */
extern PanelBox gPanelBoxes[];
extern PanelBox gPanelBoxes2[];

void resetCdDrive(void);
void *getPackEntry(void *, s16);
void cdInitStub(void);
void loadFileTask(void);
void startFileLoad(void *, s32);
void loadLevelTask(void);
void loadCommonTextures(void);
void LoadImage(RECT *rect, u32 *p);

#endif /* DH1_LEVEL_LEVEL_LOAD_H */
