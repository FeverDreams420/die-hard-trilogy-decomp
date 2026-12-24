#ifndef DH1_UI_HIGH_SCORE_H
#define DH1_UI_HIGH_SCORE_H

/* High-score table and the title scene's characters (src/dh1/ui/high_score.c). */

#include "common.h"
#include "psyq/libgte.h"
#include "dh1/menu.h"
#include "dh1/object.h"

extern CheatCode gCheatCodes[];
extern s16 gSinTable[];
extern s16 gAsinTable[];

s16 insertScore(ScoreTable *t, u32 score, char *name);
void highScoreInitTask(void);
int getAnimEnd(short i);
s16 getSpotBrightness(SVECTOR *pos);
void createFallingLetter(s16 letter, s16 delay);
void createLeavingLetter(s32 letter, s16 dist, s16 angle);
void drawHeldLetter(SVECTOR *pos, s32 letter, s32 size, u16 depth, s16 selected);
void drawSpotlitFloor(void);

#endif /* DH1_UI_HIGH_SCORE_H */
