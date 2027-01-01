#ifndef DH2_UI_HIGH_SCORE_H
#define DH2_UI_HIGH_SCORE_H

/* High scores (src/dh2/ui/high_score.c). */

#include "common.h"
#include "psyq/libgte.h"
#include "dh2/game_types.h"

extern s16 gSpotX;
extern s16 gSpotZ;
extern s16 gStageCenterDepth;
extern SVECTOR gLetterVerts[];
extern u8 gLetterOrangeA[];
extern u8 gLetterOrangeB[];
extern u8 gLetterBlueA[];
extern u8 gLetterBlueB[];
extern s32 gOrbitCamZ;
extern s32 gOrbitCamY;
extern s32 gOrbitCamPitch;
extern s32 gNameCamZ;
extern s32 gNameCamY;
extern s32 gNameCamPitch;
extern struct Task *volatile gNameEntryTask;
extern s16 gLevelEndSpeech[];
extern s16 gSpotY;

void drawSpotlitFloor(void);
void setOrbitCamera(s16, s16);
void nameEntryInitTask(void);
void drawHeldLetter();
void createScoreWalker(void);
void initScoreWalker(Actor *obj);
void scoreWalkerTask(void);

#endif /* DH2_UI_HIGH_SCORE_H */
