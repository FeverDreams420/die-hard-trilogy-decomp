#ifndef DH1_TABLES_H
#define DH1_TABLES_H

/* Tables and settings shared by many files (src/dh1/tables.c). */

#include "common.h"
#include "psyq/libgte.h"
#include "dh1/object.h"
#include "dh1/prim.h"
#include "dh1/vec.h"
#include "dh1/world.h"

/* The four places on screen for the view of an aiming enemy. */
typedef struct {
    s16 used;
    s16 x;
    s16 y;
} AimSlot;

typedef struct {
    s16 ang;
    s16 dx;
    s16 dz;
} GridStep;

/* A limb, drawn as a textured strip between two joints. */
typedef struct {
    SVECTOR *v[3];
    s16 width;
    s16 unkE; /* never used. A length: DH2 scales it with width and wobble. 40 on arms, 12 on feet */
    s16 wobble;
    u16 tex;
    s16 tex2;
    s16 unk16; /* never used; 0 to 3, together with unk18 */
    s16 unk18; /* never used; 1 to 4 */
    s16 type;
} Bone;

/* A joint number, before initBones. */
#define JOINT(n) ((SVECTOR *)(n))

extern SVECTOR gZeroVec;
extern s16 gCameraHeight;
extern u16 gRadarDist;
extern s16 gViewScale;
extern u16 gActionActive;
extern u8 gColorWhite[];
extern u8 gColorGrey[];
extern u8 gColorGreen[];
extern u8 gColorRed[];
extern u8 gColorDarkRed[];
extern u8 gColorBrown[];
extern u8 gColorBlue[];
extern u8 gColorYellow[];
extern u8 gColorOrange[];
extern u8 gColorPeach[];
extern u8 gColorBlack[];
extern u8 gMenuSelectedTop[];
extern u8 gMenuUnselected[];
extern u8 gMenuSelectedBottom[];
extern s16 gCdPollTimer;
extern s16 gCameraShake;
extern s16 gRadarFixed;
extern s16 gFogStart;
extern s16 gUnusedLevelStart;
extern VECTOR gZeroVec32;
extern s16 gRayWidths[];
extern u16 gActions[];
extern u8 gBlastInnerCell[];
extern AimSlot gAimSlots[];
extern s16 gStandAnims[];
extern s16 gWalkAnims[];
extern s16 gRunAnims[];
extern s16 gAimAnims[];
extern s16 gStepAnims[];
extern u16 gFaceModes[];
extern GridStep gGridSteps[];
extern s16 gGridStepIndex[][32];
extern Bone gBonesType2[];
extern Bone gShadowBones[];
extern Bone gBones[];
extern Bone gBonesType4[];
extern u8 gRadarColors[][4];
extern void (*gFarFaceFuncs[])(ModelFace *f);
extern void (*gNearFaceFuncs[])(ModelFace *f);
extern void (*gSemiFaceFuncs[])(ModelFace *f);
extern Control gDefaultControls[];
extern void (*gObjectInitFuncs[])(LevelObject *obj, s32 type, s32 variant); /* from type 0x30 up */
/* Per-type cell handler, stored in the cell the piece stands in. */
extern void (*gObjectUpdateFuncs[])();
extern PanelShape gPanelShapes[];
extern PanelShape gPanelShapes2[];
extern s16 gPanelTextures[][3];
extern u16 gPanelHeights[];

#endif /* DH1_TABLES_H */
