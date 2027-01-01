#ifndef DH3_GFX_ANIM_H
#define DH3_GFX_ANIM_H

/* Animated characters (src/dh3/gfx/anim.c). */

#include "common.h"
#include "dh3/game_types.h"

void radarInitTask(void);
void initAnims(void);
void setRandomLook(void *obj);
int randomAnimTime(int i);
void changeAnim(Anim *anim, s16 id, s16 time, s16 arg3, s16 blend);
s32 advanceAnim(void *obj);
void setAnimLook(void *anim, s16 idx);

#endif /* DH3_GFX_ANIM_H */
