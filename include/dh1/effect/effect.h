#ifndef DH1_EFFECT_EFFECT_H
#define DH1_EFFECT_EFFECT_H

/* Explosions, smoke, glass, sparks and screen fades (src/dh1/effect/effect.c). */

#include "common.h"
#include "psyq/libgte.h"
#include "dh1/object.h"
#include "dh1/world.h"

extern s16 D_800A33B4;
extern FrameLimit D_800AA8EC[];
extern VECTOR D_801C1EC4;
extern VECTOR D_801F74C0;

void func_8004B3C8(SVECTOR *pos);
void func_8004BBF8(SVECTOR *pos);
void func_8004BDD0(void);
void func_8004BFB8(void);
void func_8004C19C(s32 level);
void func_8004C97C(s16 *);
void func_8004D1D8(SVECTOR *pos, SVECTOR *dir, s16 arg2);
void func_8004DE24(ModelInst *obj, s16 arg1);
void func_8004DFD0(void);
s32 func_8004BF0C(SVECTOR *pos);
void func_8004ACD4(SVECTOR *pos);

#endif /* DH1_EFFECT_EFFECT_H */
