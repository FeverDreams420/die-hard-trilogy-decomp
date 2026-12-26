#ifndef DH2_GFX_TRANSFORM_H
#define DH2_GFX_TRANSFORM_H

/* Vector and angle helpers, palette tints (src/dh2/gfx/transform.c). */

#include "common.h"
#include "dh2/vec.h"
#include "psyq/libgte.h"

void func_800247D0(SVECTOR *rot, SVECTOR *v, SVECTOR *base, SVECTOR *out);
void func_80024914(SVECTOR *a, SVECTOR *b, SVECTOR *c, SVECTOR *out);
void func_80024B8C(Unk8002A35C *from, Unk8002A35C *to, Unk8002A35C *out);
void func_80024C0C(VECTOR *from, VECTOR *to, SVECTOR *rot);
void func_80024C98(MATRIX *m);
s32 func_80024F08(s32 a, s32 b, s32 t);
s32 func_80024F4C(s32 base, s32 size);
s32 func_80024F60(s32 size);
void func_80024F70(SVECTOR *rot, SVECTOR *v, SVECTOR *base, SVECTOR *out);
void func_80025004(SVECTOR *rot, SVECTOR *v, SVECTOR *base, SVECTOR *out);
s32 func_80025254(Unk8002A35C *a, Unk8002A35C *b);
s32 func_800253D0(VECTOR *a, VECTOR *b);
s32 func_80025570(s32 value, s32 target, s32 step);
s32 func_800255BC(s32 value, s32 target, s32 step);
s32 func_80025634(SVECTOR *a, SVECTOR *b);
s32 func_8002576C(SVECTOR *a, SVECTOR *b);
void func_80025860(SVECTOR *v);
s32 func_80025998(SVECTOR *v);
s32 func_80025B40(s32 x);
void func_80025D44(s16 *a, s16 *b, s16 t, s16 *out);
void func_80025DC8(u8 *a, u8 *b, s16 t, u8 *out);
void func_80025E38(void);
void func_8002625C(void);
void func_80026464(void);

#endif /* DH2_GFX_TRANSFORM_H */
