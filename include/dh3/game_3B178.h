#ifndef DH3_GAME_3B178_H
#define DH3_GAME_3B178_H

/* Code from 0x8003B178 (src/dh3/game_3B178.c). */

#include "common.h"
#include "dh3/game_types.h"
#include "psyq/libgte.h"

typedef struct {
    u8 pad0[8];
    u16 unk8;
} CitizenCell;

extern SVECTOR gSkyOffsets[];
extern s16 gLevelSkyHeights[];
extern u8 gSkyBottomColor[];
extern SVECTOR gSkyVerts[];
extern s16 gHorizonY;
extern u16 gMapOriginX[];
extern u16 gMapOriginZ;
extern u16 gRoadCellsWidth;
extern CitizenCell *gRoadCells;
extern u8 gPosedAnims[];
extern s32 gEnemyIds[];
extern s16 gEnemyIdVals[];
extern s16 gPathError;
extern s32 gModelsLoaded;
extern s32 D_800B660C;
extern s32 D_800B5ED4;
extern s32 gBinModel;
extern s32 D_800B6064;
extern s32 D_800B6624;
extern s32 D_800B6194;
extern SVECTOR gSteamQuad[];
extern s16 gArrowAngle;
extern u16 gPaperTexs[];
extern void *gRadarMesh;
extern void *gArrowMesh;

void skyInitTask(void);
void cloudsTask(void);
void createThrownCitizen(VECTOR *pos);
void citizenInitTask(void);
void createStandingCitizen(VECTOR *src);
void createPosedCitizen(s16 x, s16 z, u8 *owner, s16 kind);
void clearEnemyIds(void);
s16 countEnemyIds(void);
void loadPathsTask(void);
void initPaths(void);
void placeOnPath(Car *p);
void followPath(void);
void playPickupSpeech(void);
void startModelLoad(void *data);
void createFlames(s16 x, s16 z, u8 *owner, s32 unused);
s32 snapPlayerVelocity(void);
void createSkyFlyers(void);
void drawRadar(void);

#endif /* DH3_GAME_3B178_H */
