#ifndef DH2_DH2_H
#define DH2_DH2_H

/* Main game file: declared here for other files (src/dh2/dh2.c). */

#include "common.h"
#include "psyq/libgte.h"
#include "task.h"
#include "dh2/frame.h"

extern s16 gSinTable[];
extern s16 gFrameStep;
extern s32 gGteP;
extern s16 D_800B6AA0;
extern s16 D_800B6B70;
extern s16 gTaskArgs[3];
extern s16 D_800B6CB0;
extern s32 gFrameCount;
extern struct Task *gCurTask;
extern SVECTOR gCameraPos;
extern SVECTOR gCameraRot;
extern u32 *D_800B7018;
extern u8 *D_800B70A8;
extern void *gNextPrim;
extern s32 gGteFlag;
extern s16 gProjDist;
extern volatile s32 D_800B7258[];
extern SVECTOR gTempPos;
extern s16 D_800B7430;
extern MATRIX gViewMatrix;
extern FrameBuf D_8016A2F8[2];
extern VECTOR gTempVec;
extern struct Task *gTaskPtrs[]; /* tasks other code looks up, by slot */
extern MATRIX gTempMatrix;
extern volatile u8 D_801F9A56;
extern s32 D_801F9A5C[];

struct Task *func_80072F2C(void (*fn)(), s16 size);
void removeCurrentTask(void);

#endif /* DH2_DH2_H */
