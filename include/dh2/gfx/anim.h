#ifndef DH2_GFX_ANIM_H
#define DH2_GFX_ANIM_H

/* Animated characters (src/dh2/gfx/anim.c). */

#include "common.h"
#include "dh2/anim.h"
#include "dh2/game_types.h"

void func_80034A18(void);
void func_80034DF4(void *anim, s16 arg);
void func_80034FD8(void *anim, s16 arg);
void func_800351A4(Unk80035384 *obj);
void func_80035384(Unk80035384 *obj);
int func_800353DC(int i);
void func_80035448();
void func_8003553C(Anim *anim, u16 id, s16 time, s16 arg3, s16 blend);
s16 func_80035584(Anim *anim);
s16 func_8003580C(Anim *a);
s32 func_80035A18();

#endif /* DH2_GFX_ANIM_H */
