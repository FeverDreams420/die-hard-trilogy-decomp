#ifndef DH3_GAME_6DE04_H
#define DH3_GAME_6DE04_H

/* Shared by src/dh3/game_6DE04.c. */

#include "common.h"

extern s32 gScoreFlash;
extern u8 gSkyTopColorG;
extern u8 gSkyTopColorB;

void addPendingScore();
void scoreTask(void);
void showLives(void);

#endif /* DH3_GAME_6DE04_H */
