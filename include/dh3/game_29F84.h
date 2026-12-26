#ifndef DH3_GAME_29F84_H
#define DH3_GAME_29F84_H

/* Code from 0x80029F84 (src/dh3/game_29F84.c). */

#include "common.h"

void updateBodyRoll(void);
void dentCar(s16 idx);
s16 getMapZone(s32 x, s32 z);
void carTask(void);
void initPlayerCar(void);
void initCar(s16 a, void *p);
void carHoldTask(void);
void resetSteerLoss(void);

#endif /* DH3_GAME_29F84_H */
