#ifndef DH3_GFX_TRANSFORM_H
#define DH3_GFX_TRANSFORM_H

/* Vector and angle helpers, palette tints (src/dh3/gfx/transform.c). */

#include "common.h"
#include "psyq/libgte.h"

extern unsigned short gTempPalette[16];
extern s16 gTexPageCount;

void lerpUv(u8 *a, u8 *b, s16 t, u8 *out);
void normalizeVec(SVECTOR *v);
void scaleViewMatrix(MATRIX *m);
s32 alignEnd(s32 base, s32 size);
s32 align4(s32 size);
void transformPoint(SVECTOR *rot, SVECTOR *v, SVECTOR *base, SVECTOR *out);
void transformPoint32(SVECTOR *rot, SVECTOR *v, VECTOR *base, VECTOR *out);
void transformPointYZX32(SVECTOR *rot, SVECTOR *v, VECTOR *base, VECTOR *out);
s16 angleXZ(SVECTOR *a, SVECTOR *b);
s32 angleXZ32(VECTOR *a, VECTOR *b);
s32 stepTowards(s32 value, s32 target, s32 step);
s32 stepAngleTowards(s32 value, s32 target, s32 step);
s32 distance3D(SVECTOR *a, SVECTOR *b);
s32 distanceXZ32(VECTOR *a, VECTOR *b);
s32 vecLength(SVECTOR *v);
s32 vecLength32(VECTOR *v);
s16 getMapBlockId(VECTOR *v);
s32 getGroundHeight(void *p);
s32 absInt(s32 x);
s32 projectOnSegment(VECTOR *p, VECTOR *a, VECTOR *b);
s32 lineDistance(VECTOR *a, VECTOR *b, VECTOR *p);
void lerpVec3(s16 *a, s16 *b, s16 t, s16 *out);
void lerpVec32(VECTOR *a, VECTOR *b, s16 t, VECTOR *out);
void lookAtAngles32(VECTOR *from, VECTOR *to, SVECTOR *rot);
void buildDepthClutTable(void);
void initTexInfo(void);
void startTextureLoad(void);

#endif /* DH3_GFX_TRANSFORM_H */
