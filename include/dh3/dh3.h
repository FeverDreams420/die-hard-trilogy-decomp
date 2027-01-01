#ifndef DH3_DH3_H
#define DH3_DH3_H

/* Main game file (src/dh3/dh3.c). */

#include "common.h"
#include "psyq/libgte.h"
#include "dh3/game_types.h"

typedef struct {
    u8 data[0x28];
} RawBufPoly;

typedef struct {
    u32 unk0;
    RawBufPoly polys[2000];
    u8 pad[0x1020];
} RawBufs;

typedef struct {
    s16 x, y, w, h;
    s16 ofs[2];
    s16 tx, ty, tw, th;
} BufferEnvs;

typedef struct {
    s16 w;
    s16 h;
    u8 pad4[0x6C];
} DrawEnvSize;

extern s16 gIntroFlyPast;
extern s16 gUnusedGameInit0;
extern s16 gDispOnDelay;
extern u8 *gWallLineGrid;
extern s32 *gWallLines;
extern s16 gWallLineCount;
extern long gVblankEvent;
extern s16 gVblankEventOpen;
extern SVECTOR gMapViewPos;
extern MATRIX gBlockOrigins[];
extern RingCell gViewCells[];
extern s16 gViewRowStart[][32];
extern u16 gViewRingAngles[];
extern s16 gMapPerspective;
extern MapFaceUv *(*gDrawFuncsFaded[])();
extern MapFaceUv *(*gDrawFuncs[])();
extern u16 gViewHalfAnglesNormal[];
extern u16 *gViewHalfAngles;
extern s16 gCurMapBlockId;
extern s16 gBlockCell;
extern MapFaceUv *(*gNearDrawFuncsFaded[])();
extern MapFaceUv *(*gNearDrawFuncs[])();
extern s32 gMapSavedSp;
extern SVECTOR gMapViewOffset;
extern VECTOR gModelScale;
extern VECTOR gBigModelScale;
extern void (*gScreenDrawFuncs[])(ScreenFace *f);
extern void (*gFarDrawFuncs[])(void *);
extern VECTOR gLastCameraPos;
extern s16 gOrbitCamTime;
extern s32 gCameraTargetTask;
extern char *gViewNames[];
extern SVECTOR gSlopeAccel;
extern RawBufs gRawFT4Bufs[2];
extern BufferEnvs gBufferEnvsUs[];
extern BufferEnvs gBufferEnvsEu[];
extern volatile s16 gVblanksSinceFlip;
extern DrawEnvSize gDrawEnvSizes[];
extern s16 gUnusedFrame3;
extern u32 *gCurOt2;
extern DrawStep gDrawStepsResults[];
extern s16 gUnusedGame2;
extern s16 gUnusedGame0;
extern s16 gUnusedGame1;
extern s16 gLoadProgressShown;
extern s16 gUnusedPrimInit1;
extern s16 gUnusedPrimInit2;
extern s16 gUnusedPrimInit3;
extern s16 gUnusedVblank;
extern s16 gBlink2;
extern s16 gBlink3;
extern s16 gBlink5;
extern s16 gPulseShade;
extern s16 gBlinkDown;
extern s16 gPulseLevels[];
extern s16 gWallBounce;
extern DrawStep gDrawStepsChase[];
extern s16 gDepthFades[];
extern s16 gDepthFadesSubway[];

s16 isLineClear(VECTOR *a, VECTOR *b);
void initGameTask(void);

#endif /* DH3_DH3_H */
