#ifndef DH3_GFX_TRANSFORM_H
#define DH3_GFX_TRANSFORM_H

/* Vector and angle helpers, palette tints (src/dh3/gfx/transform.c). */

#include "common.h"
#include "psyq/libgte.h"

void func_80027A18(u8 *a, u8 *b, s16 t, u8 *out);
void func_80027E5C(SVECTOR *v);
void func_80028028(MATRIX *m);
s32 func_80028258(s32 base, s32 size);
s32 func_8002826C(s32 size);
void func_8002827C(SVECTOR *rot, SVECTOR *v, SVECTOR *base, SVECTOR *out);
void func_80028310(SVECTOR *rot, SVECTOR *v, VECTOR *base, VECTOR *out);
void func_800283A4(SVECTOR *rot, SVECTOR *v, VECTOR *base, VECTOR *out);
s16 func_800284CC(SVECTOR *a, SVECTOR *b);
s32 func_80028648(VECTOR *a, VECTOR *b);
s32 func_8002881C(s32 value, s32 target, s32 step);
s32 func_80028868(s32 value, s32 target, s32 step);
s32 func_800288E0(SVECTOR *a, SVECTOR *b);
s32 func_80028A48(VECTOR *a, VECTOR *b);
s32 func_80028AF8(SVECTOR *v);
s32 func_80028B58(VECTOR *v);
s16 func_80028BB8(VECTOR *v);
s32 func_80028BF0(void *p);
s32 func_80028CEC(s32 x);
s32 func_80028E80(VECTOR *p, VECTOR *a, VECTOR *b);
s32 func_80028F4C(VECTOR *a, VECTOR *b, VECTOR *p);
void func_80029060(s16 *a, s16 *b, s16 t, s16 *out);
void func_800290E4(VECTOR *a, VECTOR *b, s16 t, VECTOR *out);
void func_8002924C(VECTOR *from, VECTOR *to, SVECTOR *rot);
void func_800292D8(void);
void func_80029648(void);
void func_80029854(void);

#endif /* DH3_GFX_TRANSFORM_H */
