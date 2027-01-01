#ifndef DH2_GFX_ANIM_H
#define DH2_GFX_ANIM_H

/* Animated characters (src/dh2/gfx/anim.c). */

#include "common.h"
#include "dh2/anim.h"
#include "dh2/game_types.h"

extern BoneDef gBones1[];
extern BoneDef gBones2[];
extern BoneDef gBones5[];
extern BoneDef gBones3[];
extern BoneDef gBones4[];
extern BoneDef gBones7[];
extern BoneDef gBones6[];
extern BoneDef gShadowBones[];
extern BoneDef gBones8[];
extern u32 *gBodyOt;
extern u8 gHeadFrames[];
extern u8 gHeadMirror[];
extern SVECTOR gBodyShadowVerts[4];
extern Bone *gBodyBones[];
extern SVECTOR gAnimFrameVerts[];
extern SVECTOR gBlendJoints[];

void initAnims(void);
void setAnimLook(void *anim, s16 arg);
void setLookByIndex(void *anim, s16 arg);
void setRandomLook(CharAnim *obj);
void initAnim(CharAnim *obj);
int randomAnimTime(int i);
void setAnim();
void changeAnim(Anim *anim, u16 id, s16 time, s16 arg3, s16 blend);
s16 animStepDistance(Anim *anim);
s16 advanceAnim(Anim *a);
s32 drawCharacter();

#endif /* DH2_GFX_ANIM_H */
