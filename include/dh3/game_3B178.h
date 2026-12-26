#ifndef DH3_GAME_3B178_H
#define DH3_GAME_3B178_H

/* Code from 0x8003B178 (src/dh3/game_3B178.c). */

#include "common.h"
#include "dh3/game_types.h"
#include "psyq/libgte.h"

void skyInitTask(void);
void cloudsTask(void);
void createThrownCitizen(VECTOR *pos);
void citizenInitTask(void);
void createStandingCitizen(VECTOR *src);
void createPosedCitizen(s16 x, s16 z, u8 *owner, s16 kind);
void clearEnemyIds(void);
s16 countEnemyIds(void);
void loadPathsTask(void);
void initPaths(void);
void placeOnPath(Unk80040450 *p);
void followPath(void);
void playPickupSpeech(void);
void startModelLoad(void *data);
void createFlames(s16 x, s16 z, u8 *owner, s32 unused);
s32 snapPlayerVelocity(void);
void createSkyFlyers(void);
void drawRadar(void);

#endif /* DH3_GAME_3B178_H */
