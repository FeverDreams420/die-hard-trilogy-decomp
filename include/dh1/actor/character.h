#ifndef DH1_ACTOR_CHARACTER_H
#define DH1_ACTOR_CHARACTER_H

/* Player and character movement and drawing shared by all characters (src/dh1/actor/character.c). */

#include "common.h"
#include "dh1/object.h"

extern s32 D_800A2FBC;

void func_80031070(void);
void func_80031200(Actor *p);
void func_80031320(Actor *obj);
void func_8003146C(Actor *obj);
void func_80031500(Actor *obj);
s16 func_80031C58(Anim *anim);

#endif /* DH1_ACTOR_CHARACTER_H */
