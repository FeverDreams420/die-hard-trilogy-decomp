#ifndef DH1_ACTOR_CHARACTER_H
#define DH1_ACTOR_CHARACTER_H

/* Player and character movement and drawing shared by all characters (src/dh1/actor/character.c). */

#include "common.h"
#include "dh1/object.h"

extern s32 gAimTargetDist;
extern volatile u16 gPad2Held;
extern volatile u16 gPad2Mapped;

void padTask(void);
void updateActorCell(Actor *p);
void drawActor(Actor *obj);
void collideActor(Actor *obj);
void collideActorAndSlow(Actor *obj);
s16 animStepDistance(Anim *anim);

#endif /* DH1_ACTOR_CHARACTER_H */
