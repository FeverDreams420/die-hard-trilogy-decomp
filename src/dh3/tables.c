#include "common.h"
#include "dh3/game.h"

VECTOR gZeroVec32 = {0, 0, 0};

INCLUDE_DATA("asm/dh3/nonmatchings/tables", gStageCenter);

INCLUDE_DATA("asm/dh3/nonmatchings/tables", D_80091BBC);

INCLUDE_DATA("asm/dh3/nonmatchings/tables", D_80091BC0);

INCLUDE_DATA("asm/dh3/nonmatchings/tables", gWalkerAnims);

INCLUDE_DATA("asm/dh3/nonmatchings/tables", gAnimSteps);

INCLUDE_DATA("asm/dh3/nonmatchings/tables", D_80091CAC);

INCLUDE_DATA("asm/dh3/nonmatchings/tables", D_80091CB0);

INCLUDE_DATA("asm/dh3/nonmatchings/tables", D_80091CB4);

s16 gPigeonTexs[] = {630, 631, 630, 631, 629, 0};

INCLUDE_DATA("asm/dh3/nonmatchings/tables", gViewScale);

INCLUDE_DATA("asm/dh3/nonmatchings/tables", D_80091DE8);

INCLUDE_DATA("asm/dh3/nonmatchings/tables", gRivalSpeeds);

u8 gWalkableCells[] = {
    0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0,
    0, 0, 0, 0,
};

u8 gRoadCellKinds[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0,
    0, 0, 0, 0, 10, 0, 20, 0, 30, 0, 40, 0, 50, 0, 60, 0,
    70, 0, 80, 0, 90, 0, 100, 0, 110, 0, 120, 0, 140, 0, 180, 0,
    120, 0, 60, 0,
};

s16 gLevelKeepOnRoad[] = {
    1, 1, 1, 0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0,
};

INCLUDE_DATA("asm/dh3/nonmatchings/tables", gCarStartStates);

void drawQuadBack(MapFaceUv *f);
void drawQuadTwoSidedBack(MapFaceUv *f);
void drawQuadTwoSidedBack2(MapFaceUv *f);
void drawQuadTwoSidedBack3(MapFaceUv *f);
void drawTriBack(MapFaceUv *f);
void drawTriBack2(MapFaceUv *f);
void drawTriBack3(MapFaceUv *f);
void drawTriTwoSidedBack(MapFaceUv *f);
void drawUprightSprite(MapFaceUv *f);

void (*gFarDrawFuncs[])(void *) = {
    drawQuadBack, drawQuadBack, drawTriBack, drawTriBack, drawQuadTwoSidedBack,
    drawQuadTwoSidedBack, drawTriTwoSidedBack, drawTriTwoSidedBack,
    drawQuadBack, drawQuadBack, drawQuadBack, drawQuadBack, drawQuadBack, drawQuadBack,
    drawQuadBack, drawQuadBack,
    drawQuadTwoSidedBack2, drawQuadTwoSidedBack2, drawTriBack2, drawTriBack2,
    drawQuadTwoSidedBack3, drawQuadTwoSidedBack3, drawTriBack3, drawTriBack3,
    drawQuadBack, drawUprightSprite, drawQuadBack, drawQuadBack,
};

INCLUDE_DATA("asm/dh3/nonmatchings/tables", gDrawFuncs);

void drawFadedMirrorQuadTwoSided2(MapFaceUv *f);
void drawGlowQuad();
void drawSplitFadedMirrorQuadTwoSided(MapFaceUv *f);
void drawSplitFadedQuadTwoSided(MapFaceUv *f);
void drawSplitFadedQuadTwoSided2(MapFaceUv *f);
void drawSplitFadedQuadTwoSided3(MapFaceUv *f);
void drawSplitFadedTri(MapFaceUv *f);
void drawSplitFadedTriTwoSided(MapFaceUv *f);
void drawSplitFadedTriTwoSided2(MapFaceUv *f);
void drawSplitMirrorFlippedQuadTwoSided(MapFaceUv *f);

MapFaceUv *(*gNearDrawFuncsFaded[])() = {
    drawSplitFadedQuadTwoSided3, drawSplitFadedQuadTwoSided3, drawSplitFadedTri,
    drawSplitFadedTri, drawSplitFadedQuadTwoSided2, drawSplitFadedQuadTwoSided2,
    drawSplitFadedTriTwoSided, drawFadedMirrorQuadTwoSided2,
    drawSplitFadedQuadTwoSided3, drawSplitFadedQuadTwoSided3, drawSplitFadedQuadTwoSided3,
    drawSplitFadedQuadTwoSided3, drawSplitFadedQuadTwoSided3, drawSplitFadedQuadTwoSided3,
    drawSplitMirrorFlippedQuadTwoSided, drawSplitFadedQuadTwoSided3,
    drawSplitFadedQuadTwoSided, drawSplitFadedMirrorQuadTwoSided, drawSplitFadedTriTwoSided2,
    drawSplitFadedTriTwoSided2, drawSplitFadedQuadTwoSided, drawSplitFadedQuadTwoSided,
    drawSplitFadedTriTwoSided2, drawSplitFadedTriTwoSided2,
    drawSplitFadedQuadTwoSided, drawSplitFadedQuadTwoSided, drawSplitFadedQuadTwoSided,
    drawSplitFadedQuadTwoSided, drawSplitFadedQuadTwoSided, drawSplitFadedQuadTwoSided,
    drawSplitFadedQuadTwoSided, drawSplitFadedQuadTwoSided,
    drawSplitFadedQuadTwoSided, drawSplitFadedQuadTwoSided, drawSplitFadedQuadTwoSided,
    drawSplitFadedQuadTwoSided, drawSplitFadedQuadTwoSided, drawSplitFadedQuadTwoSided,
    drawSplitFadedQuadTwoSided, drawSplitFadedQuadTwoSided,
    drawSplitFadedQuadTwoSided, drawSplitFadedQuadTwoSided, drawSplitFadedQuadTwoSided,
    drawSplitFadedQuadTwoSided, drawSplitFadedQuadTwoSided, drawSplitFadedQuadTwoSided,
    drawSplitFadedQuadTwoSided, drawSplitFadedQuadTwoSided,
    drawGlowQuad,
};

INCLUDE_DATA("asm/dh3/nonmatchings/tables", gDrawFuncsFaded);

INCLUDE_DATA("asm/dh3/nonmatchings/tables", gNearDrawFuncs);

u16 gUprightTexTable[] = {
    18520, 18520, 18520, 18480, 18480, 18480, 18480, 18480,
    18480, 18440, 18440, 18440, 18440, 18440, 18440, 18440,
    18400, 18400, 18400, 18400, 18400, 18400, 18360, 18360,
    18360, 18360, 18360, 18320, 18320, 18320, 18320, 18320,
    18320, 18280, 18280, 18280, 18280, 18280, 18240, 18240,
    18240, 18240, 18240, 18200, 18200, 18200, 18200, 18160,
    18160, 18160, 18160, 18120, 18120, 18120, 18120, 18080,
    18080, 18080, 18040, 18040, 18000, 18000, 17960, 17920,
};

INCLUDE_DATA("asm/dh3/nonmatchings/tables", gModelDrawFuncs);

INCLUDE_DATA("asm/dh3/nonmatchings/tables", gScreenDrawFuncs);

s16 gLevelHasBombTimer[] = {
    0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 1, 0,
};

s16 gLevelSkyHeights[] = {
    -450, -650, -450, -450, 0, 0, -450, -650, -450, -650, 0, 0, 0, 0,
};

INCLUDE_DATA("asm/dh3/nonmatchings/tables", gSkyBottomOffset);

INCLUDE_DATA("asm/dh3/nonmatchings/tables", gSkyTopOffset);

SVECTOR gSkyVerts[] = {
    {-2000, 128, 8000},
    {2000, 128, 8000},
};

INCLUDE_DATA("asm/dh3/nonmatchings/tables", gPosedAnims);

SVECTOR gSteamQuad[] = {
    {-100, 0, 100},
    {100, 0, 100},
    {-100, 0, -100},
    {100, 0, -100},
};

u8 gPickupColors[][4] = {
    {255, 0, 255, 0},
    {0, 0, 255, 0},
    {255, 196, 128, 0},
    {128, 128, 255, 0},
    {255, 64, 32, 0},
    {255, 196, 128, 0},
    {255, 80, 32, 0},
};

INCLUDE_DATA("asm/dh3/nonmatchings/tables", gPickupTexts);

INCLUDE_DATA("asm/dh3/nonmatchings/tables", gExitSignTexts);

char gRadarMessage[][2] = {
    "H",
    "E",
    "L",
    "L",
    "O",
    "",
};

INCLUDE_DATA("asm/dh3/nonmatchings/tables", gCarStats);

INCLUDE_DATA("asm/dh3/nonmatchings/tables", D_80092484);

INCLUDE_DATA("asm/dh3/nonmatchings/tables", D_800924CC);

INCLUDE_DATA("asm/dh3/nonmatchings/tables", D_800924D0);

INCLUDE_DATA("asm/dh3/nonmatchings/tables", D_80092530);

INCLUDE_DATA("asm/dh3/nonmatchings/tables", D_80092594);

INCLUDE_DATA("asm/dh3/nonmatchings/tables", D_800925F8);

INCLUDE_DATA("asm/dh3/nonmatchings/tables", D_8009265C);

INCLUDE_DATA("asm/dh3/nonmatchings/tables", D_800926C0);

INCLUDE_DATA("asm/dh3/nonmatchings/tables", gLooks);

INCLUDE_DATA("asm/dh3/nonmatchings/tables", D_800928D0);

INCLUDE_DATA("asm/dh3/nonmatchings/tables", D_800928D4);

INCLUDE_DATA("asm/dh3/nonmatchings/tables", gBones1);

INCLUDE_DATA("asm/dh3/nonmatchings/tables", gBones2);

INCLUDE_DATA("asm/dh3/nonmatchings/tables", gBones4);

INCLUDE_DATA("asm/dh3/nonmatchings/tables", gBones5);

INCLUDE_DATA("asm/dh3/nonmatchings/tables", gBones6);

INCLUDE_DATA("asm/dh3/nonmatchings/tables", gBones7);

INCLUDE_DATA("asm/dh3/nonmatchings/tables", gBones3);

INCLUDE_DATA("asm/dh3/nonmatchings/tables", gBodyBones);

INCLUDE_DATA("asm/dh3/nonmatchings/tables", gPauseMenu);

INCLUDE_DATA("asm/dh3/nonmatchings/tables", gQuitMenu);

INCLUDE_DATA("asm/dh3/nonmatchings/tables", gOptionsMenu);

INCLUDE_DATA("asm/dh3/nonmatchings/tables", D_8009332C);

INCLUDE_DATA("asm/dh3/nonmatchings/tables", D_80093340);

INCLUDE_DATA("asm/dh3/nonmatchings/tables", D_80093368);

INCLUDE_DATA("asm/dh3/nonmatchings/tables", gPedalMenu);

INCLUDE_DATA("asm/dh3/nonmatchings/tables", D_800933B4);

INCLUDE_DATA("asm/dh3/nonmatchings/tables", D_800933C8);

INCLUDE_DATA("asm/dh3/nonmatchings/tables", D_800933F0);

INCLUDE_DATA("asm/dh3/nonmatchings/tables", gThinkMenu);

INCLUDE_DATA("asm/dh3/nonmatchings/tables", gGetALifeMenu);

INCLUDE_DATA("asm/dh3/nonmatchings/tables", gSaveMenu);

INCLUDE_DATA("asm/dh3/nonmatchings/tables", gTitleMenu);

INCLUDE_DATA("asm/dh3/nonmatchings/tables", gTitleContinueMenu);

INCLUDE_DATA("asm/dh3/nonmatchings/tables", gStageInfo);

INCLUDE_DATA("asm/dh3/nonmatchings/tables", D_800936C8);

INCLUDE_DATA("asm/dh3/nonmatchings/tables", D_800936CC);

INCLUDE_DATA("asm/dh3/nonmatchings/tables", D_800936DC);

INCLUDE_DATA("asm/dh3/nonmatchings/tables", gStageBackColors);

INCLUDE_DATA("asm/dh3/nonmatchings/tables", gSkyColors);

INCLUDE_DATA("asm/dh3/nonmatchings/tables", D_800937C8);

INCLUDE_SDATA("asm/dh3/nonmatchings/tables", gTrafficLightA);

s16 gUnusedMapView = 0;

s16 gFrameStep = 1;

INCLUDE_SDATA("asm/dh3/nonmatchings/tables", gLastFrameCount);

s32 gFlipCount = 0;

s16 gUnusedPrimInit4 = 0;

/* never read */
s16 gUnusedInit56B2 = 0;

INCLUDE_SDATA("asm/dh3/nonmatchings/tables", gTrafficDelay);

s32 gPrevFrameStep = 1;

SVECTOR gModelCentre = {0, 100, 0};

SVECTOR gBodyCentre = {0, 400, 0};

u8 gColorWhite[4] = {255, 255, 255, 0};

u8 gColorGreen[4] = {0, 192, 0, 0};

u8 gColorRed[4] = {255, 32, 32, 0};

u8 gScoreColor[4] = {100, 120, 190, 0};

u8 gColorRedDim[4] = {182, 0, 0, 0};

u8 gColorDarkRed[4] = {128, 0, 0, 0};

u8 gColorGold[4] = {255, 200, 0, 0};

u8 gColorBlue[4] = {0, 0, 255, 0};

u8 gColorLightBlue[4] = {128, 128, 255, 0};

u8 gColorPeach[4] = {255, 192, 128, 0};

u8 gColorBlack[4] = {0, 0, 0, 0};

u8 gColorBrick[4] = {200, 32, 32, 0};

/* never read */
u8 gUnusedColor5700[4] = {128, 128, 128, 0};

u8 gMenuColorTop[4] = {255, 192, 128, 0};

u8 gMenuColorOff[4] = {64, 32, 32, 0};

u8 gMenuColorBottom[4] = {128, 0, 0, 0};

DVECTOR gUprightUp = {0, 1024};

DVECTOR gUprightSide = {400, 0};

s16 gDebugAngle = 4096;

s16 gDebugView = 0;

/* never read */
s32 gUnusedInit571C = 0;

u8 gDebrisVel[8] = {0, 0, 16, 0, 0, 0, 0, 0};

s16 gLoadingScreen = -1;

DrawStep *gNextDrawSteps = gDrawStepsNormal;

u16 gShadowTex = 21880;

s16 gScreenShake = 0;

s16 gUnusedCarInit = 0;

s16 gEngineState = 0;

s16 gEngineRev = 1024;

s16 gEngineVolume = 0;

INCLUDE_SDATA("asm/dh3/nonmatchings/tables", gLastSpeed);

s16 gEngineKind = 1;

s16 gEngineSounds[4] = {55, 56, 57, 58};

s16 gEngineLeftSounds[4] = {62, 60, 61, 62};

s16 gEngineRightSounds[4] = {66, 64, 65, 62};

u16 gGearSounds[4] = {67, 68, 69, 70};

INCLUDE_SDATA("asm/dh3/nonmatchings/tables", gEngineStartSounds);
