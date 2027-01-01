#ifndef DH3_UI_HIGH_SCORE_H
#define DH3_UI_HIGH_SCORE_H

/* High scores (src/dh3/ui/high_score.c). */

#include "common.h"
#include "psyq/libgte.h"
#include "dh3/game_types.h"

typedef struct {
    u8 pad0[0x34];
    SVECTOR rot;
    u8 pad3C[0x108];
    Anim anim;
    u8 pad164[0x10];
    u16 spinX;
    u16 spinY;
    u16 spinZ;
    u8 pad17A[0x12];
    u16 velX;
    u16 velY;
    u16 velZ;
    u8 pad192[0xE];
    s32 carrier;
} ScoreWalker;

extern VECTOR gSpotPos;
extern s16 gStageCenterDepth;
extern u8 *gJoints;
extern VECTOR gHeldLetterScale;
extern u8 gLetterBlueA[];
extern u8 gLetterBlueB[];
extern s32 gOrbitCamZ;
extern s32 gOrbitCamY;
extern s32 gOrbitCamPitch;
extern s32 gStageCamZ;
extern s32 gStageCamY;
extern s32 gStageCamPitch;

extern void drawSpotlitFloor(void);
extern void setOrbitCamera(s16, s16);

void spotlightTask(void);
void createScoreWalker(void);
void initScoreWalker(ScoreWalker *obj);
void scoreWalkerTask(void);
void nameEntryInitTask(void);

#endif /* DH3_UI_HIGH_SCORE_H */
