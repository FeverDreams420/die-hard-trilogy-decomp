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

extern char gTextEms[];
extern char gTextExtraLife[];
extern char gTextLaunch[];
extern char gTextNitro[];
extern char gTextPoints[];
extern char gTextTurbo[];

char *gPickupTexts[] = {
    gTextTurbo, gTextPoints, gTextLaunch, gTextEms, gTextNitro, gTextLaunch, gTextExtraLife,
};

INCLUDE_DATA("asm/dh3/nonmatchings/tables", gExitSignTexts);

char gRadarMessage[][2] = {
    "H",
    "E",
    "L",
    "L",
    "O",
    "",
};

CarStats gCarStats[] = {
    {
        {{-150, 0, 216}, {-159, 0, -478}, {151, 0, -477}, {150, 0, 216}, {90, 90, 70, 40}},
        {384, 1280, 2240},
        {0, 10, 2, 0, 110, 0, 88, 2, 160, 10},
        1600,
        {32, 0, 32, 0, 2, 0, 60, 0, 4},
        128,
        {0, 0, 0, 2},
        0,
        {208, 161, 2, 128, 97, 2},
        200,
        {140, 0, 0, 0, 44, 1, 0, 0, 200},
    },
    {
        {{-150, 0, 216}, {-159, 0, -478}, {151, 0, -477}, {150, 0, 216}, {160, 90, 60, 40}},
        {320, 640, 1088},
        {160, 10, 2, 0, 80, 0, 0, 2, 192, 9},
        1280,
        {32, 0, 32, 0, 2, 0, 64, 0, 2},
        128,
        {0, 0, 0, 2},
        0,
        {208, 161, 2, 128, 97, 2},
        200,
        {140, 0, 0, 0, 44, 1, 0, 0, 200},
    },
    {
        {{-150, 0, 216}, {-159, 0, -478}, {151, 0, -477}, {150, 0, 216}, {160, 50, 30, 20}},
        {512, 960, 1600},
        {128, 7, 2, 0, 55, 0, 0, 2, 0, 8},
        1536,
        {32, 0, 32, 0, 3, 0, 60, 0, 2},
        128,
        {0, 0, 0, 2},
        0,
        {208, 161, 2, 128, 97, 2},
        200,
        {140, 0, 0, 0, 44, 1, 0, 0, 200},
    },
    {
        {{-150, 0, 216}, {-159, 0, -478}, {151, 0, -477}, {150, 0, 216}, {140, 40, 25, 15}},
        {320, 640, 960},
        {0, 5, 2, 0, 55, 0, 0, 2, 0, 8},
        1024,
        {32, 0, 32, 0, 2, 0, 48, 0, 3},
        128,
        {0, 0, 0, 2},
        0,
        {208, 161, 2, 128, 97, 2},
        400,
        {140, 0, 0, 0, 44, 1, 0, 0, 200},
    },
    {
        {{-150, 0, 216}, {-159, 0, -478}, {151, 0, -477}, {150, 0, 216}, {140, 45, 25, 12}},
        {512, 640, 960},
        {0, 5, 1, 0, 55, 0, 0, 1, 0, 8},
        1024,
        {32, 0, 32, 0, 2, 0, 40, 0, 2},
        128,
        {0, 0, 0, 2},
        0,
        {208, 161, 2, 128, 97, 2},
        400,
        {140, 0, 0, 0, 44, 1, 0, 0, 200},
    },
    {
        {{-150, 0, 216}, {-159, 0, -478}, {151, 0, -477}, {150, 0, 216}, {160, 80, 60, 50}},
        {192, 640, 1440},
        {128, 7, 2, 0, 80, 0, 200, 0, 0, 10},
        1024,
        {32, 0, 32, 0, 1, 0, 48, 0, 3},
        128,
        {0, 0, 0, 2},
        0,
        {208, 161, 2, 128, 97, 2},
        200,
        {140, 0, 0, 0, 44, 1, 0, 0, 200},
    },
    {
        {{-150, 0, 216}, {-159, 0, -478}, {151, 0, -477}, {150, 0, 216}, {20, 20, 20, 20}},
        {192, 640, 1440},
        {64, 6, 2, 0, 44, 1, 0, 2, 128, 7},
        960,
        {32, 0, 32, 0, 2, 0, 64, 0, 3},
        128,
        {0, 0, 0, 2},
        0,
        {208, 161, 2, 128, 97, 2},
        200,
        {140, 0, 0, 0, 44, 1, 0, 0, 200},
    },
    {
        {{-150, 0, 216}, {-159, 0, -478}, {151, 0, -477}, {150, 0, 216}, {140, 40, 25, 15}},
        {320, 640, 960},
        {0, 5, 2, 0, 55, 0, 0, 2, 224, 6},
        1024,
        {32, 0, 32, 0, 2, 0, 48, 0, 3},
        128,
        {0, 0, 0, 2},
        0,
        {208, 161, 2, 128, 97, 2},
        200,
        {140, 0, 0, 0, 44, 1, 0, 0, 200},
    },
    {
        {{-150, 0, 216}, {-159, 0, -478}, {151, 0, -477}, {150, 0, 216}, {160, 50, 30, 20}},
        {512, 960, 1600},
        {128, 7, 2, 0, 55, 0, 0, 2, 0, 8},
        1536,
        {32, 0, 32, 0, 3, 0, 60, 0, 2},
        128,
        {0, 0, 0, 2},
        0,
        {208, 161, 2, 128, 97, 2},
        200,
        {140, 0, 0, 0, 44, 1, 0, 0, 200},
    },
    {
        {{-150, 0, 216}, {-159, 0, -478}, {151, 0, -477}, {150, 0, 216}, {160, 90, 60, 40}},
        {320, 640, 1088},
        {160, 10, 2, 0, 80, 0, 0, 2, 192, 9},
        1024,
        {32, 0, 32, 0, 2, 0, 64, 0, 2},
        128,
        {0, 0, 0, 2},
        0,
        {208, 161, 2, 128, 97, 2},
        200,
        {140, 0, 0, 0, 44, 1, 0, 0, 200},
    },
    {
        {{-150, 0, 216}, {-159, 0, -478}, {151, 0, -477}, {150, 0, 216}, {160, 50, 30, 20}},
        {512, 960, 1600},
        {128, 7, 2, 0, 244, 1, 88, 2, 64, 11},
        1024,
        {32, 0, 32, 0, 2, 0, 60, 0, 4},
        128,
        {0, 0, 0, 2},
        0,
        {208, 161, 2, 128, 97, 2},
        200,
        {140, 0, 0, 0, 44, 1, 0, 0, 200},
    },
};

Look gLooks[] = {
    {516, 564, 521, 533, 534, 0},
    {568, 560, 573, 533, 535, 0},
    {568, 564, 521, 533, 534, 0},
    {704, 672, 736, 763, 670, 0},
    {709, 676, 739, 763, 600, 0},
    {714, 680, 754, 763, 766, 2},
    {719, 684, 760, 763, 735, 2},
    {724, 688, 757, 763, 734, 2},
    {729, 692, 736, 763, 767, 0},
    {516, 696, 739, 763, 601, 0},
    {568, 700, 742, 763, 736, 0},
    {640, 548, 745, 763, 671, 0},
    {645, 564, 748, 763, 734, 0},
    {650, 672, 751, 763, 735, 0},
    {655, 676, 754, 763, 535, 0},
    {660, 680, 757, 763, 534, 0},
    {665, 684, 760, 763, 535, 0},
    {704, 688, 521, 763, 600, 0},
    {709, 692, 573, 763, 601, 0},
};

BoneDef gBones1[] = {
    {0, 1, 0, 60, 0, 0, 0, 0, 0, 471, 1},
    {14, 15, 0, 40, 0, -5, 1, 0, 3, 2, 6},
    {16, 17, 0, 30, 0, -5, 0, 0, 3, 2, 5},
    {18, 19, 0, 20, 12, 12, 0, 0, 3, 2, 3},
    {20, 21, 0, 40, 0, -7, 1, 0, 3, 2, 6},
    {22, 23, 0, 30, 0, -5, 0, 0, 3, 2, 5},
    {24, 25, 9, 20, 12, 12, 0, 0, 2, 3, 3},
    {6, 7, 0, 22, 16, 0, 1, 0, 0, 4, 0},
    {4, 5, 0, 30, 16, 0, 3, 0, 0, 4, 7},
    {10, 11, 0, 22, 16, 0, 2, 0, 0, 4, 0},
    {8, 9, 0, 30, 16, 0, 3, 0, 0, 4, 7},
    {12, 13, 0, 35, 0, -24, 0, 0, 1, 1, 2},
    {-1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
};

BoneDef gBones2[] = {
    {12, 0, 0, 60, 0, 0, 0, 0, 0, 4, 17},
    {14, 15, 0, 55, 0, -5, 1, 0, 3, 2, 15},
    {16, 17, 0, 55, 0, -5, 0, 0, 3, 2, 15},
    {20, 21, 0, 55, 0, -5, 1, 0, 3, 2, 15},
    {22, 23, 0, 55, 0, -5, 0, 0, 3, 2, 15},
    {18, 19, 0, 30, 12, 12, 0, 0, 3, 2, 15},
    {24, 25, 9, 30, 12, 12, 0, 0, 2, 3, 15},
    {10, 11, 0, 30, 16, 0, 1, 0, 0, 4, 15},
    {8, 9, 0, 40, 16, 0, 3, 0, 0, 4, 15},
    {6, 7, 0, 30, 16, 0, 2, 0, 0, 4, 15},
    {4, 5, 0, 40, 16, 0, 3, 0, 0, 4, 15},
    {12, 13, 0, 35, 0, -24, 0, 0, 1, 1, 15},
    {-1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
};

BoneDef gBones4[] = {
    {0, 1, 0, 44, 0, 0, 0, 0, 0, 4, 1},
    {14, 15, 0, 40, 0, -5, 1, 0, 3, 2, 10},
    {16, 17, 0, 40, 0, -5, 0, 0, 3, 2, 5},
    {18, 19, 0, 20, 12, 12, 0, 0, 3, 2, 3},
    {20, 21, 0, 40, 0, -7, 1, 0, 3, 2, 10},
    {22, 23, 0, 35, 0, -2, 0, 0, 3, 2, 5},
    {24, 25, 9, 20, 12, 12, 0, 0, 2, 3, 3},
    {6, 7, 0, 22, 16, 0, 1, 0, 0, 4, 0},
    {4, 5, 0, 30, 16, 0, 3, 0, 0, 4, 7},
    {10, 11, 0, 22, 16, 0, 2, 0, 0, 4, 0},
    {8, 9, 0, 30, 16, 0, 3, 0, 0, 4, 7},
    {12, 13, 0, 35, 0, -24, 0, 0, 1, 1, 2},
    {-1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
};

BoneDef gBones5[] = {
    {0, 1, 0, 44, 0, 0, 0, 0, 0, 4, 1},
    {14, 15, 0, 40, 0, -5, 1, 0, 3, 2, 6},
    {16, 17, 0, 30, 0, -5, 0, 0, 3, 2, 5},
    {18, 19, 0, 20, 12, 12, 0, 0, 3, 2, 3},
    {20, 21, 0, 40, 0, -7, 1, 0, 3, 2, 6},
    {22, 23, 0, 30, 0, -5, 0, 0, 3, 2, 5},
    {24, 25, 9, 20, 12, 12, 0, 0, 2, 3, 3},
    {6, 7, 0, 22, 16, 0, 1, 0, 0, 4, 0},
    {4, 5, 0, 30, 16, 0, 3, 0, 0, 4, 7},
    {10, 11, 0, 22, 16, 0, 2, 0, 0, 4, 0},
    {8, 9, 0, 30, 16, 0, 3, 0, 0, 4, 7},
    {12, 13, 0, 35, 0, -24, 0, 0, 1, 1, 2},
    {-1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
};

BoneDef gBones6[] = {
    {0, 1, 0, 44, 0, 0, 0, 0, 0, 4, 1},
    {6, 7, 0, 22, 16, 0, 1, 0, 0, 4, 0},
    {4, 5, 0, 30, 16, 0, 3, 0, 0, 4, 7},
    {10, 11, 0, 22, 16, 0, 2, 0, 0, 4, 0},
    {8, 9, 0, 30, 16, 0, 3, 0, 0, 4, 7},
    {12, 13, 0, 35, 0, -24, 0, 0, 1, 1, 2},
    {-1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
};

BoneDef gBones7[] = {
    {20, 23, 0, 40, 0, -7, 1, 0, 3, 2, 14},
    {12, 13, 0, 35, 0, -24, 0, 0, 1, 1, 13},
    {-1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
};

INCLUDE_DATA("asm/dh3/nonmatchings/tables", gBones3);

INCLUDE_DATA("asm/dh3/nonmatchings/tables", gBodyBones);

void closeMenu2(MenuState *obj);
extern char gTextContinue[];
extern char gTextOptions[];
extern char gTextPauseMode[];
extern char gTextQuit[];
void openMenuPage(MenuState *obj, s16 i);

MenuPage gPauseMenu = {
    160,
    58,
    2048,
    1024,
    gTextPauseMode,
    0,
    0,
    {
        {gTextContinue, 6, closeMenu2, 0, 0},
        {gTextQuit, 6, openMenuPage, 3, 0},
        {gTextOptions, 6, openMenuPage, 4, 0},
    },
};

extern char gTextNo[];
extern char gTextNotReallySure[];
extern char gTextQuit2[];
extern char gTextYes[];
void quitToTitle(MenuState *obj, s32 unused);

MenuPage gQuitMenu = {
    160,
    58,
    2048,
    1024,
    gTextQuit2,
    0,
    1,
    {
        {gTextNo, 6, closeMenu2, 0, 0},
        {gTextYes, 6, quitToTitle, 0, 0},
        {gTextNotReallySure, 6, openMenuPage, 5, 0},
    },
};

extern char gTextBlood[];
extern char gTextMusic[];
extern char gTextSaveToSlot[];
extern char gTextSound[];
void updateSlider();

MenuPage gOptionsMenu = {
    60,
    50,
    2048,
    768,
    gTextOptions,
    -1,
    1,
    {
        {gTextMusic, 0, updateSlider, 0, 0},
        {gTextSound, 0, updateSlider, 1, 0},
        {gTextSaveToSlot, 6, openMenuPage, 7, 0},
        {gTextBlood, 0, updateSlider, 3, 0},
    },
};

extern char gTextAnalog[];
void updatePedalRange(void);

MenuPage gPedalMenu = {
    60,
    42,
    2048,
    768,
    gTextOptions,
    -1,
    1,
    {
        {gTextMusic, 0, updateSlider, 0, 0},
        {gTextSound, 0, updateSlider, 1, 0},
        {gTextSaveToSlot, 6, openMenuPage, 7, 0},
        {gTextBlood, 0, updateSlider, 3, 0},
        {gTextAnalog, -2, updatePedalRange, 3, 0},
    },
};

extern char gTextAskAFriend[];
extern char gTextDoYouWantTo[];
extern char gTextThinkAboutIt[];
extern char gTextTryAgain[];

MenuPage gThinkMenu = {
    160,
    58,
    2048,
    1024,
    gTextDoYouWantTo,
    0,
    3,
    {
        {gTextThinkAboutIt, 6, openMenuPage, 2, 0},
        {gTextAskAFriend, 6, openMenuPage, 6, 0},
        {gTextTryAgain, 6, openMenuPage, 3, 0},
    },
};

extern char gTextBlank[];
extern char gTextGetALife[];

MenuPage gGetALifeMenu = {160, 80, 2048, 1024, gTextGetALife, 0, 5, {{gTextBlank, 6, closeMenu2, 0, 0}}};

void changePlayer(void);
extern char gTextSaveGame[];
extern char gTextUseSlot0[];
void saveGame(s32 menu, s16 mode);

MenuPage gSaveMenu = {
    160,
    50,
    2048,
    1024,
    gTextSaveGame,
    0,
    4,
    {
        {gTextNo, 6, closeMenu2, 0, 0},
        {gTextYes, 6, saveGame, 0, 0},
        {gTextUseSlot0, -1, changePlayer, 0, 0},
    },
};

void exitGame(void);
extern char gTextExit[];
extern char gTextPlayGame[];
void startNewGame(void);

MenuPage gTitleMenu = {
    160,
    130,
    1536,
    512,
    gTextBlank,
    0,
    0,
    {{gTextPlayGame, 16, startNewGame, 0, 0}, {gTextExit, 16, exitGame, 0, 0}},
};

void continueGame(void);
extern char gTextContinueGame[];
extern char gTextNewGame[];

MenuPage gTitleContinueMenu = {
    160,
    122,
    1536,
    512,
    gTextBlank,
    0,
    0,
    {
        {gTextContinueGame, 16, continueGame, 0, 0},
        {gTextNewGame, 16, startNewGame, 0, 0},
        {gTextExit, 16, exitGame, 0, 0},
    },
};

StageInfo gStageInfo[] = {
    {0, 0, 0, 0, 1, 0},
    {5, 0, 1, 5, 0, -1},
    {3, 0, 0, 1, 2, 0},
    {5, 1, 1, 5, 0, -1},
    {8, 0, 0, 2, 2, 0},
    {5, 2, 1, 5, 0, -1},
    {7, 0, 0, 3, 2, 0},
    {9, 0, 0, 1, 2, 0},
    {2, 0, 0, 2, 1, 0},
    {5, 3, 1, 5, 0, -1},
    {6, 0, 0, 0, 2, 0},
    {1, 0, 0, 3, 3, 0},
    {12, 0, 1, 6, 0, -1},
    {4, 0, 0, 4, 3, 0},
    {12, 1, 1, 6, 0, -1},
    {10, 0, 0, 4, 4, 0},
};

StageBackColor gStageBackColors[] = {
    {90, 90, 90},
    {0, 0, 0},
    {84, 99, 48},
    {0, 0, 0},
    {32, 32, 32},
    {0, 0, 0},
    {80, 80, 80},
    {84, 99, 48},
    {32, 32, 32},
    {0, 0, 0},
    {70, 70, 70},
    {80, 80, 80},
    {0, 0, 0},
    {30, 36, 38},
    {0, 0, 0},
    {30, 36, 38},
};

ColorPair gSkyColors[] = {
    {58, 89, 219, 0, 198, 198, 255},
    {38, 38, 204, 0, 198, 198, 255},
    {38, 38, 204, 0, 198, 198, 255},
    {25, 25, 219, 0, 198, 198, 255},
    {25, 25, 219, 0, 198, 198, 255},
    {8, 8, 196, 0, 196, 196, 255},
    {8, 8, 196, 0, 196, 196, 255},
    {0, 0, 186, 0, 204, 204, 255},
    {35, 48, 168, 0, 196, 198, 247},
    {68, 84, 150, 0, 186, 192, 242},
    {68, 84, 150, 0, 186, 192, 242},
    {91, 104, 135, 0, 178, 191, 229},
    {0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 12},
    {0, 4, 0, 0, 0, 0, 0, 8},
    {0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0},
};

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
