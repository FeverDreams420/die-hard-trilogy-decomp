#ifndef DH1_ACTOR_SPAWN_H
#define DH1_ACTOR_SPAWN_H

/* Spawning of a level's characters, and the lifts (src/dh1/actor/spawn.c). */

#include "common.h"
#include "dh1/object.h"

extern s16 gEnemiesLeft;
extern s16 gFloorHostagesFreed;
extern s16 gLastEnemyTime;
extern s16 gHostagesLeft;
extern s16 gLiftsMoving;
extern s16 gFloorHostages;
extern s16 gEvents[];
extern Actor *gActors[];
extern void (*gSpawnFuncs[])();
extern SVECTOR gFormations[][8];
extern void (*gKindTasks[])();
extern s16 gEnemiesKilled;
extern s16 gFloorHostagesKilled;
extern s16 gActorCount;
extern s16 gHostageAimersLeft;
extern s16 gUnusedSpawner;
extern s16 gHostageAimersKilled;
extern struct Task *gBodyListTask;

void createBodyList(void);
void addBody();
void createSpawner(void);
void spawnGroup(void);
s16 addActor(Actor *obj);
void removeActor(Actor *obj, s16 killed);
void widenBox(Actor *obj);

#endif /* DH1_ACTOR_SPAWN_H */
