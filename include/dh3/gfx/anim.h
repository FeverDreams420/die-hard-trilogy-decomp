#ifndef DH3_GFX_ANIM_H
#define DH3_GFX_ANIM_H

/* Animated characters (src/dh3/gfx/anim.c). */

#include "common.h"
#include "dh3/game_types.h"

extern u8 gJointMem[];
extern BoneDef gBones4[];
extern BoneDef gBones2[];
extern BoneDef gBones5[];
extern BoneDef gBones3[];
extern BoneDef gBones7[];
extern BoneDef gBones6[];
extern BoneDef gBones1[];
extern u32 *gBodyOt;
extern Bone *gBodyBones[];
extern SVECTOR gBlendJoints[];
extern u32 gTexWord533;

void radarInitTask(void);
void initAnims(void);
void setRandomLook(void *obj);
int randomAnimTime(int i);
void changeAnim(Anim *anim, s16 id, s16 time, s16 arg3, s16 blend);
s32 advanceAnim(void *obj);
void setAnimLook(void *anim, s16 idx);

#endif /* DH3_GFX_ANIM_H */
