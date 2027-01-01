#ifndef DH1_ACTOR_ENEMY_H
#define DH1_ACTOR_ENEMY_H

/* Enemies (src/dh1/actor/enemy.c). */

#include "common.h"
#include "psyq/libgte.h"
#include "task.h"
#include "dh1/object.h"
#include "dh1/vec.h"

extern struct Task *gCurTask;
extern s16 gAimShoutCount;
extern s16 gAlertShoutCount;

s16 nextPathNode(s16 x, s16 z);
void getPathNodePos(short id, SVECTOR *out);
s32 stepTowards(s32 value, s32 target, s32 step);
s16 stepAngleTowards(s32 from, s32 to, s32 step);
s32 lineDistance(SVECTOR *a, SVECTOR *b, SVECTOR *c);
s16 randomExitNode(s16 exclude);
s32 distance3D(SVECTOR *a, SVECTOR *b);
s32 vecLength(SVECTOR *v);
s32 getPathPos();
s16 randomPathNode(s16 exclude);
s16 randomLink(s16 id);
void transformPoint(SVECTOR *rot, SVECTOR *v, SVECTOR *base, SVECTOR *out);
void enemyStartAimTask(void);
s16 walkAlongPath();
void wanderTask(void);
void huntTask(void);
void checkDamage(Actor *obj, s16 flag);
void restTask(void);
s16 getPathStep(s16 from, s16 to, s16 speed);
void addScore(u32);
void checkStuck(Actor *obj, s32 dist);

#endif /* DH1_ACTOR_ENEMY_H */
