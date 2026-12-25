#ifndef DH1_GFX_MODEL_H
#define DH1_GFX_MODEL_H

/* Map cells and models: palettes, matrices, animated characters (src/dh1/gfx/model.c). */

#include "common.h"
#include "psyq/libgte.h"
#include "dh1/object.h"
#include "dh1/prim.h"
#include "dh1/vec.h"
#include "dh1/world.h"

extern VECTOR gRadarScale;
extern u16 gActions[];
extern u16 gActionTurnLeft;
extern u16 gActionTurnRight;
extern u8 gBlastInnerCell[];
/* The four places on screen for the view of an aiming enemy. */
typedef struct {
    s16 used;
    s16 x;
    s16 y;
} AimSlot;
extern AimSlot gAimSlots[];
extern s16 gAimSlotX[];
extern s16 gAimSlotY[];
extern const s16 gStandAnims[];
extern s16 gPistolStandAnim;
extern const s16 gWalkAnims[];
extern const s16 gRunAnims[];
extern const s16 gAimAnims[];
extern s16 gPistolAimAnim;
extern const s16 gStepAnims[];
extern u8 gRadarColors[][4];
extern void (*gFarFaceFuncs[])(ModelFace *f);
extern void (*gFarFaceFunc6)(ModelFace *tri);
extern void (*gNearFaceFuncs[])(ModelFace *f);
extern u8 gDefaultControls[];
/* Per-type cell handler, stored in the cell the piece stands in. */
extern void (*gObjectUpdateFuncs[])();
extern PanelShape gPanelShapes[], gPanelShapes2[];
extern s16 gPanelTextures[][3];
extern u16 gPanelHeights[];
extern SVECTOR gZeroVec;
extern s16 gCameraHeight;
extern s16 gCameraShake;
extern u16 gRadarDist;
extern s16 gRadarFixed;
extern s16 gViewScale;
extern s16 gFogStart;
extern u16 gActionActive;
extern s16 gUnusedLevelStart;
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
extern s32 gGteP;
extern u8 *gBodyOt;
extern SVECTOR gModelRot;
extern void *gLevelMem;
extern SVECTOR gTempPos;
extern SVECTOR *gJoints;
extern Entry16 *gAnims;
extern u16 gGridX;
extern u16 gGridZ;
extern u8 *gMuzzleFlashModels[];

void scaleMatrixDepth(MATRIX *m, s16 scale);
void *align4(void *);
void drawMapTask(void);
void drawFaceByMode(Face *f);
void tintPalette(unsigned short *src, s16 t, u8 r, u8 g, u8 b, s32 unused);
void whitenPalette(unsigned short *src);
MATRIX *rotMatrixZYX(SVECTOR *r, MATRIX *m);
MATRIX *setViewRotation(SVECTOR *rot, MATRIX *m);
MATRIX *rotMatrixXYZ(SVECTOR *r, MATRIX *m);
s16 getFloorHeight(void *obj, s32 *a, s32 *b);
void lerpVec3(s16 *a, s16 *b, s16 t, s16 *out);
void initAnims(void);
void copyAnim(Anim *src, Anim *dst);
void setAnimLook(Anim *obj, s16 idx);
void initAnim(Anim *obj);
int randomAnimTime(int);
void setAnim();
s32 angleXZ(SVECTOR *a, SVECTOR *b);
void lookAtAngles(SVECTOR *from, SVECTOR *to, SVECTOR *out);
void lookAtAngles32(VECTOR *from, VECTOR *to, SVECTOR *angle);
s16 drawHeldWeapon(s16 a, s16 b);
s16 advanceAnim(Anim *anim);
void changeAnim(Anim *anim, s16 id, s16 time, s16 speed, s16 blend);
MATRIX *rotMatrixYZX(SVECTOR *r, MATRIX *m);

#endif /* DH1_GFX_MODEL_H */
