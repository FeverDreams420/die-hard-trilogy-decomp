#ifndef DH1_UI_HIGH_SCORE_H
#define DH1_UI_HIGH_SCORE_H

/* High-score table and the title scene's characters (src/dh1/ui/high_score.c). */

#include "common.h"
#include "psyq/libgte.h"
#include "dh1/menu.h"
#include "dh1/object.h"

typedef struct {
    SVECTOR rot;
    u8 pad8[0x16C];
} ScoreWalkerModel;

typedef struct {
    SVECTOR pos;
    u8 pad8[0x24];
    ScoreWalkerModel model;
    Anim anim;
    SVECTOR spin;
    SVECTOR pad1D8;
    SVECTOR carryOffset;
    SVECTOR step;
    u8 pad1F0[0xC];
    struct Task *carrier;
    s32 carrierId;
} ScoreWalker;

extern CheatCode gCheatCodes[];
extern s16 gSinTable[];
extern s16 gAsinTable[];
extern SVECTOR gFacingTri[];
extern s16 gUnusedHighScore;

s16 insertScore(ScoreTable *t, u32 score, char *name);
void highScoreInitTask(void);
int getAnimEnd(short i);
s16 getSpotBrightness(SVECTOR *pos);
void createFallingLetter(s16 letter, s16 delay);
void createLeavingLetter(s32 letter, s16 dist, s16 angle);
void drawHeldLetter(SVECTOR *pos, s32 letter, s32 size, u16 depth, s16 selected);
void drawSpotlitFloor(void);
void nextWalkerAnim(ScoreWalker *obj);
void initScoreWalker(ScoreWalker *obj);
void moveScoreWalker(ScoreWalker *obj);

#endif /* DH1_UI_HIGH_SCORE_H */
