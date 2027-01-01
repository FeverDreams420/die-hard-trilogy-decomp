#ifndef DH1_ACTOR_BOSS_H
#define DH1_ACTOR_BOSS_H

/* Bosses (src/dh1/actor/boss.c). */

#include "common.h"
#include "task.h"
#include "dh1/object.h"

extern s16 gFlybyActive;
extern s16 gBossAlive;
extern struct Task *gCameraTask;
extern struct Task *volatile gBossTask;
extern s16 gCameraOffsetZ;
extern u8 *gModel78;
extern struct Task *gHelicopterActorTask;
extern Actor *gGuards[];
extern Collider gRotorBox;

void bossTask(void);
void guardTask(void);
void hostageAimerTask(void);
void createHelicopter();
void updateGuards(Actor *leader, s16 circle);
void createGuards(Actor *parent, s16 anim, s16 f2, s16 f4, s16 f102);

#endif /* DH1_ACTOR_BOSS_H */
