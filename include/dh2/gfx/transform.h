#ifndef DH2_GFX_TRANSFORM_H
#define DH2_GFX_TRANSFORM_H

/* Vector and angle helpers, palette tints (src/dh2/gfx/transform.c). */

#include "common.h"
#include "dh2/vec.h"
#include "psyq/libgte.h"

void transformPointYZX(SVECTOR *rot, SVECTOR *v, SVECTOR *base, SVECTOR *out);
void func_80024914(SVECTOR *a, SVECTOR *b, SVECTOR *c, SVECTOR *out);
void lookAtAngles(Unk8002A35C *from, Unk8002A35C *to, Unk8002A35C *out);
void func_80024C0C(VECTOR *from, VECTOR *to, SVECTOR *rot);
void func_80024C98(MATRIX *m);
s32 func_80024F08(s32 a, s32 b, s32 t);
s32 func_80024F4C(s32 base, s32 size);
s32 func_80024F60(s32 size);
void transformPoint(SVECTOR *rot, SVECTOR *v, SVECTOR *base, SVECTOR *out);
void transformPointZYX(SVECTOR *rot, SVECTOR *v, SVECTOR *base, SVECTOR *out);
s32 func_80025254(Unk8002A35C *a, Unk8002A35C *b);
s32 angleXZ32(VECTOR *a, VECTOR *b);
s32 stepTowards(s32 value, s32 target, s32 step);
s32 func_800255BC(s32 value, s32 target, s32 step);
s32 distance3D(SVECTOR *a, SVECTOR *b);
s32 func_8002576C(SVECTOR *a, SVECTOR *b);
void normalizeVec(SVECTOR *v);
s32 vecLength(SVECTOR *v);
s32 func_80025B40(s32 x);
void lerpVec3(s16 *a, s16 *b, s16 t, s16 *out);
void lerpUv(u8 *a, u8 *b, s16 t, u8 *out);
void func_80025E38(void);
void func_8002625C(void);
void func_80026464(void);

#endif /* DH2_GFX_TRANSFORM_H */
