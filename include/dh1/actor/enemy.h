#ifndef DH1_ACTOR_ENEMY_H
#define DH1_ACTOR_ENEMY_H

/* Enemies (src/dh1/actor/enemy.c). */

#include "common.h"
#include "psyq/libgte.h"
#include "task.h"
#include "dh1/object.h"
#include "dh1/vec.h"

extern struct Task *gCurTask;
extern s16 D_800A304C;
extern s16 D_800A322C;

s16 func_80043770(s16 x, s16 z);
void getPathNodePos(short id, SVECTOR *out);
s32 stepTowards(s32 value, s32 target, s32 step);
s16 stepAngleTowards(s32 from, s32 to, s32 step);
s32 func_80043930(SVECTOR *a, SVECTOR *b, SVECTOR *c);
s16 func_800439A4(s16 exclude);
s32 distance3D(SVECTOR *a, SVECTOR *b);
s32 func_80043B0C(SVECTOR *v);
s32 func_80043B6C();
s16 randomPathNode(s16 exclude);
s16 func_80043CC4(s16 id);
void func_80043E14(SVECTOR *rot, SVECTOR *v, SVECTOR *base, SVECTOR *out);
void func_80044E9C(void);
s16 func_80045EF4();
void func_80046030(void);
void func_80047F7C(void);
void func_80049064(Actor *obj, s16 flag);
void func_800495F8(void);
s16 func_80043D68(s16 from, s16 to, s16 arg2);
void func_80049820(u32);

#endif /* DH1_ACTOR_ENEMY_H */
