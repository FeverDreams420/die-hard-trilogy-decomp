#ifndef DH1_ACTOR_BOSS_H
#define DH1_ACTOR_BOSS_H

/* Bosses (src/dh1/actor/boss.c). */

#include "common.h"
#include "task.h"

extern s16 gFlybyActive;
extern s16 gBossAlive;
extern struct Task *gCameraTask;
extern struct Task *volatile gBossTask;

void bossTask(void);
void guardTask(void);
void hostageAimerTask(void);
void createHelicopter();

#endif /* DH1_ACTOR_BOSS_H */
