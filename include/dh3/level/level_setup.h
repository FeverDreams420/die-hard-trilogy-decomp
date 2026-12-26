#ifndef DH3_LEVEL_LEVEL_SETUP_H
#define DH3_LEVEL_LEVEL_SETUP_H

/* Level setup (src/dh3/level/level_setup.c). */

#include "common.h"

void unpackLevelTask(void);
void copyDataTask(void);
void initLevel(s16 a);
void func_80050274(void);
void nextBomb(void);
void resetBombTimer(void);
void resumeBombTimer(void);
void bombFlashInitTask(void);
void updateWobble(s16 *angle, s16 *speed);
void bombTimerInitTask(void);
void placePlayer(void);
void loseLife(void);

#endif /* DH3_LEVEL_LEVEL_SETUP_H */
