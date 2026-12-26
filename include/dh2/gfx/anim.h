#ifndef DH2_GFX_ANIM_H
#define DH2_GFX_ANIM_H

/* Animated characters (src/dh2/gfx/anim.c). */

#include "common.h"
#include "dh2/anim.h"
#include "dh2/game_types.h"

void func_80034A18(void);
void setAnimLook(void *anim, s16 arg);
void func_80034FD8(void *anim, s16 arg);
void setRandomLook(Unk80035384 *obj);
void initAnim(Unk80035384 *obj);
int randomAnimTime(int i);
void setAnim();
void changeAnim(Anim *anim, u16 id, s16 time, s16 arg3, s16 blend);
s16 animStepDistance(Anim *anim);
s16 advanceAnim(Anim *a);
s32 drawCharacter();

#endif /* DH2_GFX_ANIM_H */
