#ifndef DH2_MAP_H
#define DH2_MAP_H

/* Map drawing and credits: declared here for other files (src/dh2/map.c). */

#include "common.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "dh2/game_types.h"

void openVblankEvent(void);
void closeVblankEvent(void);
void saveCamera(void);
s16 drawModel(void *a, SVECTOR *b, SVECTOR *c, s32 d);
void updateViewMatrix(void);

/* One draw environment per map view, picked by DrawStep.drawEnv. */
typedef struct {
    DRAWENV env;
    u8 pad5C[0x14];
} MapScreen;

typedef struct {
    char text[32];
    u8 r, g, b, pad;
    u8 r2, g2, b2, pad2;
    s16 x;
    s16 y;
} CreditLine;

typedef struct {
    s16 unk0;
    s16 y0;
    u8 pad4[6];
    s16 y1;
    u8 padC[6];
    s16 unk12;
    u8 pad14[0xEC];
    s32 len;
    u8 pad104[0xA4];
    s16 kind;
} CameraPathView;

extern MapScreen gDrawEnvs[];
extern s32 gModelsLoaded;
extern CreditLine gCreditsPage1[];
extern CreditLine gCreditsPage2[];
extern s16 gGunStarted;
extern s16 gUnusedGameInit0;
extern s16 gUnusedGameInit1;
extern u8 gUnusedGameInit2;
extern long gVblankEvent;
extern SVECTOR gSavedCameraRot;
extern SVECTOR gSavedCameraPos;
extern s16 gViewReset;
extern void (*gTopDownDrawFuncs[])(MapObj *o);
extern RingCell gViewCells[];
extern s16 gViewRowStart[][32];
extern s16 gLevelIsDark[];
extern s16 gLevelRingCounts[];
extern u16 gViewRingAngles[];
extern s32 gMapSavedSp;
extern s16 gModelDepth;
extern SVECTOR gMapViewPos;
extern s16 gUseRolledView;
extern CameraPathView *gCurCameraPath;
extern SVECTOR gCameraLean;
extern SVECTOR gCameraBob;
extern s16 gCameraRotZ[];
extern DISPENV gDispEnvsUs[];
extern DISPENV gDispEnvsEu[];
extern TILE gClearTile;
extern s16 gUnusedFrame0;
extern s16 gUnusedFrame1;
extern s16 gUnusedFrame2;
extern s16 gUnusedFrame3;
extern s16 gUnusedGame1;
extern u8 gStageWonFlag;
extern DrawStep gDrawStepsResults[];
extern VECTOR gViewScale[];
extern s16 gDepthFades[];
extern s16 gDepthFadesDark[];
extern s16 gLevelTexColumns[];

#endif /* DH2_MAP_H */
