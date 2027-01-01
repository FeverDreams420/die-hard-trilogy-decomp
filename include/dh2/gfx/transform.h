#ifndef DH2_GFX_TRANSFORM_H
#define DH2_GFX_TRANSFORM_H

/* Vector and angle helpers, palette tints (src/dh2/gfx/transform.c). */

#include "common.h"
#include "dh2/vec.h"
#include "psyq/libgte.h"

extern VECTOR gLookDir;
extern unsigned short gTempPalette[16];
extern s16 gTexPageCount;

void transformPointYZX(SVECTOR *rot, SVECTOR *v, SVECTOR *base, SVECTOR *out);
void getFaceNormal(SVECTOR *a, SVECTOR *b, SVECTOR *c, SVECTOR *out);
void lookAtAngles(Point3 *from, Point3 *to, Point3 *out);
void lookAtAngles32(VECTOR *from, VECTOR *to, SVECTOR *rot);
void scaleViewMatrix(MATRIX *m);
s32 lerpAngle(s32 a, s32 b, s32 t);
s32 alignEnd(s32 base, s32 size);
s32 align4(s32 size);
void transformPoint(SVECTOR *rot, SVECTOR *v, SVECTOR *base, SVECTOR *out);
void transformPointZYX(SVECTOR *rot, SVECTOR *v, SVECTOR *base, SVECTOR *out);
s32 angleXZ(Point3 *a, Point3 *b);
s32 angleXZ32(VECTOR *a, VECTOR *b);
s32 stepTowards(s32 value, s32 target, s32 step);
s32 stepAngleTowards(s32 value, s32 target, s32 step);
s32 distance3D(SVECTOR *a, SVECTOR *b);
s32 distanceXZNear(SVECTOR *a, SVECTOR *b);
void normalizeVec(SVECTOR *v);
s32 vecLength(SVECTOR *v);
s32 absInt(s32 x);
void lerpVec3(s16 *a, s16 *b, s16 t, s16 *out);
void lerpUv(u8 *a, u8 *b, s16 t, u8 *out);
void buildDepthClutTable(void);
void initTexInfo(void);
void startTextureLoad(void);

#endif /* DH2_GFX_TRANSFORM_H */
