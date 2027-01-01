#ifndef DH1_UI_TITLE_H
#define DH1_UI_TITLE_H

/* Title screen, attract mode and the return to the game selection (src/dh1/ui/title.c). */

#include "common.h"
#include "dh1/menu.h"

typedef struct {
    s16 clipX;
    u8 pad[0xDC26];
} FrameClip;

typedef struct {
    u8 u0, v0;
    u16 clut;
    u8 u1, v1;
    u16 tpage;
    u8 u2, v2;
    u16 pad0;
    u8 u3, v3;
    u16 pad1;
    u8 pad10[0x10];
    u8 u4, v4;
    u16 tpage2;
    u8 u5, v5;
    u16 tpage3;
    u8 pad28[0x14];
} EnvMapTex;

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
extern MenuPage gTitleMenu;
extern MenuPage gTitleMenuContinue;
extern u16 gTitleClutRows[];
extern s16 gUnusedSwitch8;
extern s16 gUnusedSwitch9;
extern s16 gSoundTestId;
extern s16 gUnusedSwitch11;
extern s16 gCheatGrenades;
extern s16 gUnusedSwitch23;
extern s16 gUnusedTitle;
extern FrameClip gFrameClips[];
extern EnvMapTex gTitleTextures[8];

void createTitle(void);
void resetLevel(void);
void logoInitTask();
void initTitleTextures(void);

#endif /* DH1_UI_TITLE_H */
