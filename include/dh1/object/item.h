#ifndef DH1_OBJECT_ITEM_H
#define DH1_OBJECT_ITEM_H

/* Dropped items, grenades, blasts and bullet hits (src/dh1/object/item.c). */

#include "common.h"
#include "dh1/object.h"

extern PairOffsets gExplosiveWrecks;
extern Shot gShots[50];
extern s16 gShotCount;
extern s16 gRocketCount;
extern void *gShotTask;

void fireShot(Actor *obj, s16 damage, s16 spread, s16 flag, s16 pitch);
void initShots(void);
void throwGrenade(Actor *obj, s16 i);
void createBlast(SVECTOR *pos, s16 stun);

#endif /* DH1_OBJECT_ITEM_H */
