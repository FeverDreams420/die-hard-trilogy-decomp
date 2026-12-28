#include "common.h"
#include "dh3/game.h"

VECTOR gZeroVec32 = {0, 0, 0};

VECTOR gStageCenter = {0, 0, 0};

WalkerAnim gWalkerAnims[] = {
    {"WALK ROCKL", 0, 2, 0, 82},
    {"W+FIRE ROCK", 1, 2, 0, 82},
    {"WALK MGUN", 2, 2, 0, 82},
    {"W+SGUN FIRE", 3, 2, 0, 82},
    {"WALK SGUN", 4, 2, 0, 82},
    {"WALK PIST", 5, 2, 0, 82},
    {"W+FIRE PIST", 6, 2, 0, 82},
    {"W+FIRE PIST", 6, 2, 0, 82},
};

AnimStep gAnimSteps[] = {
    {0, 0, -48, 0, 0, 0, 0},
    {0, 0, -16, 0, 0, 0, 0},
    {0, 0, -16, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 32, 0},
    {0, 0, -16, 0, 0, 0, 0},
    {0, 0, -16, 0, 0, 0, 0},
    {0, 0, -16, 0, 0, 0, 0},
    {0, 0, -12, 0, 0, 0, 0},
    {0, 0, -12, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0},
};

s16 gPigeonTexs[] = {630, 631, 630, 631, 629, 0};

SVECTOR gViewScale[] = {
    {4096, 4096, 6500},
    {4096, 2048, 6500},
    {2048, 2048, 6500},
    {2048, 2048, 6500},
};

s16 gRivalSpeeds[] = {1024, 1024, 1024};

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

CarFloor gCarStartStates[] = {
    {2, 0},
    {2, 0},
    {2, 0},
    {4, 0},
    {4, 0},
    {2, 0},
    {2, 0},
    {4, 0},
    {2, 0},
    {2, 0},
};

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

void drawAnimatedQuad(MapFaceUv *f);
void drawAnimatedQuad2(MapFaceUv *f);
void drawAnimatedQuad3(MapFaceUv *f);
void drawAnimatedQuad4(MapFaceUv *f);
void drawGlowQuad();
void drawMirrorQuad(MapFaceUv *f);
void drawMirrorQuadTwoSided(MapFaceUv *f);
void drawMirrorQuadTwoSidedBack(MapFaceUv *f);
void drawQuad(MapFaceUv *f);
void drawQuad2(MapFaceUv *f);
void drawQuadSemi(MapFaceUv *f);
void drawQuadSemiTwoSided(MapFaceUv *f);
void drawQuadTwoSided(MapFaceUv *f);
void drawQuadTwoSided2(MapFaceUv *f);
void drawQuadTwoSidedBack4(MapFaceUv *f);
void drawQuadTwoSidedBack5(MapFaceUv *f);
void drawQuadTwoSidedBack6(MapFaceUv *f);
void drawQuadTwoSidedBack7(MapFaceUv *f);
void drawSmallUprightSprite(MapFaceUv *f);
void drawSplitQuadTwoSided3(MapFaceUv *f);
void drawTrafficLight(MapFaceUv *f);
void drawTrafficLightAcross(MapFaceUv *f);
void drawTri2(MapFaceUv *f);
void drawTriBack4(MapFaceUv *f);
void drawTriBack5(MapFaceUv *f);
void drawTriBack6(MapFaceUv *f);
void drawTriSemi(MapFaceUv *f);
void drawTriTwoSided(MapFaceUv *f);
void drawUprightObstacle(MapFaceUv *f);
void skipMapFace(void);

MapFaceUv *(*gDrawFuncs[])() = {
    drawQuad, drawQuadSemi, drawTri2, drawTriSemi, drawQuadTwoSided2, drawQuadSemiTwoSided,
    drawTriTwoSided, drawSplitQuadTwoSided3,
    drawAnimatedQuad, drawAnimatedQuad2, drawAnimatedQuad3, drawAnimatedQuad4, drawTrafficLight,
    drawTrafficLightAcross, drawMirrorQuad, drawQuad,
    drawQuadTwoSidedBack4, drawMirrorQuadTwoSidedBack, drawTriBack6, drawTriBack6,
    drawQuadTwoSidedBack7, drawQuadTwoSidedBack5, drawTriBack4, drawTriBack6,
    drawSmallUprightSprite, drawUprightObstacle, drawQuadTwoSidedBack4, drawQuadTwoSidedBack4,
    drawQuadTwoSidedBack4, drawQuadTwoSidedBack4, drawQuadTwoSidedBack4, drawQuadTwoSidedBack4,
    drawQuadTwoSidedBack4, drawQuadTwoSidedBack4, drawQuadTwoSidedBack4, drawQuadTwoSidedBack4,
    drawQuadTwoSidedBack4, drawQuadTwoSidedBack4, drawQuadTwoSidedBack4, drawQuadTwoSidedBack4,
    drawQuadTwoSidedBack4, drawQuadTwoSidedBack4, drawQuad2, drawQuadTwoSided,
    drawQuadTwoSidedBack4, drawMirrorQuadTwoSided, drawQuadTwoSidedBack4, skipMapFace,
    drawGlowQuad, drawQuadTwoSidedBack4, drawTriBack5, drawMirrorQuadTwoSidedBack,
    drawQuadTwoSidedBack6,
};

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

void drawFadedMirrorQuad(MapFaceUv *f);
void drawFadedMirrorQuadTwoSided(MapFaceUv *f);
void drawFadedQuad(MapFaceUv *f);
void drawFadedQuadTwoSided(MapFaceUv *f);
void drawFadedQuadTwoSided2(MapFaceUv *f);
void drawFadedTri(MapFaceUv *f);
void drawFadedTriTwoSided(MapFaceUv *f);
void drawFadedTriTwoSided2(MapFaceUv *f);

MapFaceUv *(*gDrawFuncsFaded[])() = {
    drawFadedQuad, drawFadedQuad, drawFadedTri, drawFadedTri, drawFadedQuadTwoSided,
    drawFadedQuadTwoSided, drawFadedTriTwoSided, drawFadedMirrorQuadTwoSided2,
    drawFadedQuad, drawFadedQuad, drawFadedQuad, drawFadedQuad, drawFadedQuad, drawFadedQuad,
    drawFadedMirrorQuad, drawFadedTri,
    drawFadedQuadTwoSided2, drawFadedMirrorQuadTwoSided, drawFadedTriTwoSided2,
    drawFadedTriTwoSided2, drawFadedQuadTwoSided2, drawFadedQuadTwoSided2,
    drawFadedTriTwoSided2, drawFadedTriTwoSided2,
    drawFadedQuadTwoSided2, drawFadedQuadTwoSided2, drawFadedQuadTwoSided2,
    drawFadedQuadTwoSided2, drawFadedQuadTwoSided2, drawFadedQuadTwoSided2,
    drawFadedQuadTwoSided2, drawFadedQuadTwoSided2,
    drawFadedQuadTwoSided2, drawFadedQuadTwoSided2, drawFadedQuadTwoSided2,
    drawFadedQuadTwoSided2, drawFadedQuadTwoSided2, drawFadedQuadTwoSided2,
    drawFadedQuadTwoSided2, drawFadedQuadTwoSided2,
    drawAnimatedQuad, drawAnimatedQuad2, drawAnimatedQuad, drawAnimatedQuad2, drawAnimatedQuad2,
    drawFadedQuadTwoSided2, drawFadedQuadTwoSided2, skipMapFace,
    drawGlowQuad,
};

void drawSplitMirrorQuadTwoSided(MapFaceUv *f);
void drawSplitMirrorQuadTwoSided2(MapFaceUv *f);
void drawSplitQuadTwoSided(MapFaceUv *f);
void drawSplitQuadTwoSided2(MapFaceUv *f);
void drawSplitQuadTwoSided4(MapFaceUv *f);
void drawSplitTri(MapFaceUv *f);
void drawSplitTriTwoSided(MapFaceUv *f);
void drawSplitTriTwoSidedBack(MapFaceUv *f);
void drawSplitTriTwoSidedBack2(MapFaceUv *f);
void drawTri3(MapFaceUv *f);

MapFaceUv *(*gNearDrawFuncs[])() = {
    drawSplitQuadTwoSided4, drawSplitQuadTwoSided4, drawSplitTri, drawSplitTri,
    drawSplitQuadTwoSided3, drawSplitQuadTwoSided3, drawSplitTriTwoSided,
    drawSplitQuadTwoSided3,
    drawAnimatedQuad, drawAnimatedQuad2, drawAnimatedQuad3, drawAnimatedQuad4, drawTrafficLight,
    drawTrafficLightAcross, drawSplitMirrorQuadTwoSided2, drawTri3,
    drawSplitQuadTwoSided, drawSplitMirrorQuadTwoSided, drawSplitTriTwoSidedBack,
    drawSplitTriTwoSidedBack, drawSplitQuadTwoSided2, drawSplitQuadTwoSided,
    drawSplitTriTwoSidedBack2, drawSplitTriTwoSidedBack,
    drawSmallUprightSprite, drawUprightObstacle, drawSplitQuadTwoSided, drawSplitQuadTwoSided,
    drawSplitQuadTwoSided, drawSplitQuadTwoSided, drawSplitQuadTwoSided, drawSplitQuadTwoSided,
    drawSplitQuadTwoSided, drawSplitQuadTwoSided, drawSplitQuadTwoSided, drawSplitQuadTwoSided,
    drawSplitQuadTwoSided, drawSplitQuadTwoSided, drawSplitQuadTwoSided, drawSplitQuadTwoSided,
    drawSplitQuadTwoSided, drawSplitQuadTwoSided, drawQuad2, drawQuadTwoSided,
    drawSplitQuadTwoSided, drawSplitQuadTwoSided, drawSplitQuadTwoSided, skipMapFace,
    drawGlowQuad, drawSplitQuadTwoSided, drawSplitTriTwoSidedBack2,
    drawSplitMirrorQuadTwoSided2, drawSplitQuadTwoSided2,
};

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

void drawQuadFront(MapFaceUv *f);
void drawQuadFront2(MapFaceUv *f);
void drawQuadSemiFront(MapFaceUv *f);
void drawQuadSemiFront2(MapFaceUv *f);
void drawQuadTwoSidedFront(MapFaceUv *f);
void drawSplitQuadSemiFront(MapFaceUv *f);
void drawTriFront(MapFaceUv *f);
void drawTriTwoSidedFront(MapFaceUv *f);
void drawUprightModelQuad();
void drawUprightModelQuad2(void);
void skipModelFace(void);

void (*gModelDrawFuncs[])() = {
    drawQuadFront, drawQuadFront, drawTriFront, drawTriFront, drawQuadTwoSidedFront,
    drawQuadTwoSidedFront, drawTriTwoSidedFront, drawTriTwoSidedFront,
    drawSplitQuadSemiFront, drawSplitQuadSemiFront, drawSplitQuadSemiFront, drawQuadFront2,
    drawUprightModelQuad, drawUprightModelQuad2, drawQuadSemiFront, drawQuadSemiFront2,
    skipModelFace, skipModelFace, skipModelFace, skipModelFace, skipModelFace, skipModelFace,
    skipModelFace, skipModelFace,
    skipModelFace, skipModelFace, skipModelFace, skipModelFace, drawUprightModelQuad,
    drawUprightModelQuad2,
};

void drawQuad3(MapFaceUv *f);
void drawTri(MapFaceUv *f);

void (*gScreenDrawFuncs[])(ScreenFace *f) = {
    drawQuad3, drawQuad3, drawTri, drawTri, drawQuad3, drawQuad3, drawTri, drawTri,
    drawQuad3, drawQuad3, drawQuad3, drawQuad3, drawQuad3, drawQuad3, drawQuad3, drawQuad3,
    skipModelFace, skipModelFace, skipModelFace, skipModelFace, skipModelFace, skipModelFace,
    skipModelFace, skipModelFace,
    skipModelFace, skipModelFace, skipModelFace, skipModelFace, drawQuad3, drawQuad3,
};

s16 gLevelHasBombTimer[] = {
    0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 1, 0,
};

s16 gTrafficLightA = 1;

s16 gTrafficLightB = 0;

/* never read */
u8 gUnusedColor5698[4] = {128, 128, 128, 0};

/* never read */
u8 gUnusedColor569C[4] = {255, 255, 255, 0};

s16 gUnusedMapView = 0;

s16 gFrameStep = 1;

s32 gLastFrameCount = 1;

/* never read */
s16 gUnusedInit56A8 = 8;

s16 gAnyPressed = 0;

s32 gFlipCount = 0;

s16 gUnusedPrimInit4 = 0;

/* never read */
s16 gUnusedInit56B2 = 0;

s16 gTrafficDelay = 10;

/* never read */
s16 gUnusedInit56B6 = 5;

/* never read */
s32 gUnusedInit56B8 = 0;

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

s16 gLastSpeed = 0;

/* never read */
s32 gUnusedInit5740 = 4096;

/* never read */
s32 gUnusedInit5744 = 0;

s16 gEngineKind = 1;

s16 gEngineSounds[4] = {55, 56, 57, 58};

s16 gEngineLeftSounds[4] = {62, 60, 61, 62};

s16 gEngineRightSounds[4] = {66, 64, 65, 62};

u16 gGearSounds[4] = {67, 68, 69, 70};

s16 gEngineStartSounds[4] = {19, 19, 19, 19};

/* never read */
s16 gUnusedScale[2] = {2048, 2048};

/* never read */
s32 gUnusedInit5778 = 0;

/* never read */
s32 gUnusedInit577C = 1;

