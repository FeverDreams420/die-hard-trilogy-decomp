#ifndef DH1_UI_TITLE_H
#define DH1_UI_TITLE_H

/* Title screen, attract mode and the return to the game selection (src/dh1/ui/title.c). */

#include "common.h"

extern char gLogoMesh[];
extern u8 gTitlePixels[];
extern u16 gTitleCluts[][16];
extern u8 *gCdFiles;
extern s16 gBonusPlayed;
extern s16 gBonusLevel;
extern s16 gLogoState;
extern s16 gReuseLevel;
extern s16 gMovieFramesLeft;
extern s16 gDemoMode;
extern s16 gSwirlsDone;
extern s16 gDrawDynamicBoxes;
extern s16 gDrawActorBoxes;
extern s16 gDrawBlastBoxes;
extern s16 gDrawPathNodes;
extern s16 gCheatFat;
extern s16 gCheatSpinBodies;
extern s16 gCheatVoicePitch;
extern s16 gCheatWeapon;
extern s16 gCheatNoisyObjects;
extern s16 gCheatAltPad;
extern s16 gDrawSkeletons;

void createTitle(void);
void resetLevel(void);
void logoInitTask();
void initTitleTextures(void);

#endif /* DH1_UI_TITLE_H */
