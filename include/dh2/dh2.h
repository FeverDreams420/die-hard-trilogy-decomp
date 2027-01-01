#ifndef DH2_DH2_H
#define DH2_DH2_H

/* Main game file: declared here for other files (src/dh2/dh2.c). */

#include "common.h"
#include "psyq/libgte.h"
#include "task.h"
#include "dh2/frame.h"

typedef struct {
    u8 disp[0x14];
    u8 draw[0x5C];
} BlankDispEnv;

extern s16 gSinTable[];
extern s16 gFrameStep;
extern s32 gGteP;
extern s16 gGameMode;
extern s16 gPadTypes;
extern s16 gTaskArgs[3];
extern s16 gHealth;
extern s32 gFrameCount;
extern struct Task *gCurTask;
extern SVECTOR gCameraPos;
extern SVECTOR gCameraRot;
extern u32 *gCurOt;
extern u8 *gPrimStart;
extern void *gNextPrim;
extern s32 gGteFlag;
extern s16 gProjDist;
extern volatile s32 gPadPressedMapped[];
extern SVECTOR gTempPos;
extern s16 gLoadedLevel;
extern MATRIX gViewMatrix;
extern FrameBuf gFrameBuffers[2];
extern VECTOR gTempVec;
extern struct Task *gTaskPtrs[]; /* tasks other code looks up, by slot */
extern MATRIX gTempMatrix;
extern volatile u8 gDebugView;
extern s32 gModels[];
extern s16 gDispOnDelay;
extern s16 gLoadProgressShown;
extern s16 gUnusedPrimInit0;
extern s16 gUnusedPrimInit1;
extern s16 gUnusedPrimInit2;
extern s16 gUnusedPrimInit3;
extern BlankDispEnv gBlankDispEnvs[];
extern s32 gVblankSavedSp;
extern s32 gVblankStackTop;
extern s16 gUnusedVblank;

struct Task *createPlainTask(void (*fn)(), s16 size);
void removeCurrentTask(void);

#endif /* DH2_DH2_H */
