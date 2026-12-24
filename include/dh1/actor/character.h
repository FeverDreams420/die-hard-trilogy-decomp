#ifndef DH1_ACTOR_CHARACTER_H
#define DH1_ACTOR_CHARACTER_H

/* Player and character movement and drawing shared by all characters (src/dh1/actor/character.c). */

#include "common.h"
#include "dh1/object.h"

extern s32 D_800A2FBC;

void func_80031070(void);
void func_80031200(Unk80031200 *p);
void func_80031320(Unk80045164 *obj);
void func_8003146C(Unk8003146C *obj);
void func_80031500(Unk80031500 *obj);
s16 func_80031C58(Anim *anim);

#endif /* DH1_ACTOR_CHARACTER_H */
