#ifndef DH1_GFX_MODEL_H
#define DH1_GFX_MODEL_H

/* Map cells and models: palettes, matrices, animated characters (src/dh1/gfx/model.c). */

#include "common.h"
#include "psyq/libgte.h"
#include "dh1/object.h"
#include "dh1/prim.h"
#include "dh1/tables.h"
#include "dh1/vec.h"
#include "dh1/world.h"

typedef struct {
    ModelFace *faces;
    s16 mode;
} VisibleCell;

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
extern u8 gHeadFrames[];
extern u8 gHeadMirror[];
extern s16 gCameraRotY;
extern s16 gFacesDrawn;
extern s16 gUnusedRay;
extern SVECTOR gTempPos3;
extern u8 gJointMem[];
extern SVECTOR gBlendJoints[];
extern VisibleCell gVisibleCells[];
extern CVECTOR gShadowColor;
extern VECTOR gElbowPos;
extern VECTOR gHandPos1;
extern VECTOR gHandPos2;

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
s16 drawCharacter(SVECTOR *pos, SVECTOR *rot, s16 fade, u16 shadow, Anim *anim);
s16 angleXZ32(VECTOR *a, VECTOR *b);

#endif /* DH1_GFX_MODEL_H */
