#ifndef DH1_ACTOR_HOSTAGE_H
#define DH1_ACTOR_HOSTAGE_H

/* Hostages (src/dh1/actor/hostage.c). */

#include "common.h"

extern s16 gHostageTextTimer;
extern s16 gHostagesReached;
extern s32 gHostages[];

void dieTask(void);
s16 addHostage(void *);
void captiveTask(void);
void stunnedTask(void);
void delayedRemoveTask(void);
void hostageTextTask(void);

#endif /* DH1_ACTOR_HOSTAGE_H */
