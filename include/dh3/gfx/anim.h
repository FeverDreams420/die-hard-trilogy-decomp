#ifndef DH3_GFX_ANIM_H
#define DH3_GFX_ANIM_H

/* Animated characters (src/dh3/gfx/anim.c). */

#include "common.h"
#include "dh3/game_types.h"

void func_80047CAC(void);
void func_800484A4(void);
void func_8004896C(void *obj);
int randomAnimTime(int i);
void func_80048D08(Anim *anim, s16 id, s16 time, s16 arg3, s16 blend);
s32 func_80048D54(void *obj);

#endif /* DH3_GFX_ANIM_H */
