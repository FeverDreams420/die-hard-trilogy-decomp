#ifndef DH1_ACTOR_HOSTAGE_H
#define DH1_ACTOR_HOSTAGE_H

/* Hostages (src/dh1/actor/hostage.c). */

#include "common.h"
#include "dh1/object.h"

extern s16 gHostageTextTimer;
extern s16 gHostagesReached;
extern s32 gHostages[];
extern Control gHostageControls[];

void dieTask(void);
s16 addHostage(void *);
void captiveTask(void);
void stunnedTask(void);
void delayedRemoveTask(void);
void hostageTextTask(void);
void logHostage(struct Actor *obj, s16 type);

#endif /* DH1_ACTOR_HOSTAGE_H */
