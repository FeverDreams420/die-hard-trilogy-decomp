#ifndef DH1_ACTOR_SPAWN_H
#define DH1_ACTOR_SPAWN_H

/* Spawning of a level's characters, and the lifts (src/dh1/actor/spawn.c). */

#include "common.h"
#include "dh1/object.h"

extern s16 gEnemiesLeft;
extern s16 D_800A2EE8;
extern s16 D_800A3274;
extern s16 D_800A32F4;
extern s16 D_800A344C;
extern s16 D_800A34AC;
extern s16 D_800A61B0[];
extern Actor *D_801FBDC8[];

void func_8003BB9C(void);
void func_8003BE8C();
void func_8003BFA8(void);
void func_8003D280(void);
s16 func_8003D890(Actor *obj);
void func_8003D8EC(Actor *obj, s16 arg1);
void func_8003E384(Actor *obj);

#endif /* DH1_ACTOR_SPAWN_H */
