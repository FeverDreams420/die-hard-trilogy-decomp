#include "common.h"
#include "dh2/game_types.h"

char gTextLanguage[] = "sLANGUAGE";

VECTOR gZeroVec32 = {0, 0, 0};

s16 gHeadTexs[] = {672, 688, 704, 720, 640, 656};

void drawAnimatedQuad(CollisionFace *f);
void drawAnimatedQuad2(CollisionFace *f);
void drawAxisBillboard(CollisionFace *f);
void drawGlintQuad(CollisionFace *f);
void drawMirrorQuad(CollisionFace *f);
void drawMirrorQuadTwoSidedBack(CollisionFace *f);
void drawQuad(CollisionFace *f);
void drawQuad2(CollisionFace *f);
void drawQuadSemi(CollisionFace *f);
void drawQuadSemi2(CollisionFace *f);
void drawQuadSemi3(CollisionFace *f);
void drawQuadSemiTwoSided(CollisionFace *f);
void drawQuadSemiTwoSided2(CollisionFace *f);
void drawQuadSemiTwoSided3(CollisionFace *f);
void drawQuadTwoSided(CollisionFace *f);
void drawQuadTwoSidedBack2(CollisionFace *f);
void drawScrollingQuad(CollisionFace *f);
void drawScrollingQuadBack(CollisionFace *f);
void drawScrollingQuadFar(CollisionFace *f);
void drawSplitQuadTwoSided2(CollisionFace *f);
void drawTri2(CollisionFace *f);
void drawTriTwoSided(CollisionFace *f);
void drawTriTwoSided2(CollisionFace *f);
void skipMapFace(void);

void (*gTopDownDrawFuncs[])(MapObj *o) = {
    drawQuad, drawQuadSemiTwoSided2, drawTri2, drawTri2, drawQuadTwoSided,
    drawQuadSemiTwoSided2, drawTriTwoSided2, drawSplitQuadTwoSided2,
    drawAnimatedQuad, drawAnimatedQuad2, drawQuad, drawQuad, drawQuad, drawQuad, drawMirrorQuad,
    drawQuad,
    drawQuadTwoSidedBack2, drawMirrorQuadTwoSidedBack, drawTriTwoSided, drawTriTwoSided,
    drawQuadTwoSidedBack2, drawQuadTwoSidedBack2, drawTriTwoSided, drawTriTwoSided,
    drawQuad, drawQuad, drawQuad, drawQuadSemiTwoSided2, drawScrollingQuad,
    drawScrollingQuadBack, drawAxisBillboard, drawQuadSemi,
    drawQuadSemi3, drawQuad, drawQuadSemi2, drawQuad, drawQuadSemiTwoSided3, drawQuad, drawQuad,
    drawGlintQuad,
    drawQuad, drawQuad, drawQuad2, drawQuadSemiTwoSided, skipMapFace, skipMapFace, skipMapFace,
    skipMapFace,
    skipMapFace, drawScrollingQuadFar, skipMapFace, skipMapFace, skipMapFace, skipMapFace,
    skipMapFace, skipMapFace,
    skipMapFace, skipMapFace, skipMapFace, skipMapFace, skipMapFace, skipMapFace, skipMapFace,
    skipMapFace,
    skipMapFace, skipMapFace, skipMapFace, skipMapFace, skipMapFace, skipMapFace, skipMapFace,
    skipMapFace,
    skipMapFace, skipMapFace,
};

void drawFadedQuadTwoSided2(CollisionFace *f);
void drawSplitFadedQuad(CollisionFace *f);
void drawSplitFadedQuadTwoSided(CollisionFace *f);
void drawSplitFadedQuadTwoSided2(CollisionFace *f);
void drawSplitFadedTri(CollisionFace *f);
void drawSplitFadedTriTwoSided(CollisionFace *f);
void drawSplitFadedTriTwoSided2(CollisionFace *f);

MapObjFunc gNearDrawFuncs[] = {
    drawSplitFadedQuad, drawSplitFadedQuadTwoSided2, drawSplitFadedTri, drawSplitFadedTri,
    drawSplitFadedQuadTwoSided2, drawSplitFadedQuadTwoSided2, drawSplitFadedTriTwoSided,
    drawFadedQuadTwoSided2,
    drawAnimatedQuad, drawAnimatedQuad2, drawSplitFadedQuad, drawSplitFadedQuad,
    drawSplitFadedQuad, drawSplitFadedQuad, drawMirrorQuad, drawSplitFadedTri,
    drawSplitFadedQuadTwoSided, drawSplitFadedQuadTwoSided, drawSplitFadedTriTwoSided2,
    drawSplitFadedTriTwoSided2, drawSplitFadedQuadTwoSided, drawSplitFadedQuadTwoSided,
    drawSplitFadedTriTwoSided2, drawSplitFadedTriTwoSided2,
    drawSplitFadedQuad, drawSplitFadedQuad, drawSplitFadedQuad, drawSplitFadedQuad,
    drawSplitFadedQuad, drawSplitFadedQuad, drawAxisBillboard, drawSplitFadedQuad,
    drawSplitFadedQuad, drawSplitFadedQuad, drawSplitFadedQuad, drawSplitFadedQuad,
    drawSplitFadedQuad, drawSplitFadedQuad, drawSplitFadedQuad, drawSplitFadedQuad,
    drawSplitFadedQuad, drawSplitFadedQuad, drawSplitFadedQuad, drawSplitFadedQuad,
    drawSplitFadedQuad, skipMapFace, drawSplitFadedQuad,
};

void drawFadedMirrorQuad(CollisionFace *f);
void drawFadedMirrorQuadTwoSidedBack(CollisionFace *f);
void drawFadedQuad(CollisionFace *f);
void drawFadedQuadTwoSided(CollisionFace *f);
void drawFadedQuadTwoSidedBack(CollisionFace *f);
void drawFadedTri(CollisionFace *f);
void drawFadedTriTwoSided(CollisionFace *f);
void drawFadedTriTwoSidedBack(CollisionFace *f);

MapObjFunc gFarDrawFuncs[] = {
    drawFadedQuad, drawFadedQuad, drawFadedTri, drawFadedTri, drawFadedQuadTwoSided,
    drawFadedQuadTwoSided, drawFadedTriTwoSided, drawFadedQuadTwoSided2,
    drawAnimatedQuad, drawAnimatedQuad2, drawFadedQuad, drawFadedQuad, drawFadedQuad,
    drawFadedQuad, drawFadedMirrorQuad, drawFadedQuad,
    drawFadedQuadTwoSidedBack, drawFadedMirrorQuadTwoSidedBack, drawFadedTriTwoSidedBack,
    drawFadedTriTwoSidedBack, drawFadedQuadTwoSidedBack, drawFadedQuadTwoSidedBack,
    drawFadedTriTwoSidedBack, drawFadedTriTwoSidedBack,
    drawFadedQuad, drawFadedQuad, drawFadedQuad, drawFadedQuad, drawFadedQuad, drawFadedQuad,
    drawAxisBillboard, drawFadedQuad,
    drawFadedQuad, drawFadedQuad, drawFadedQuad, drawFadedQuad, drawFadedQuad, drawFadedQuad,
    drawFadedQuad, drawGlintQuad,
    drawFadedQuad, drawFadedQuad, drawFadedQuad, drawFadedQuad, drawFadedTri, skipMapFace,
};

void drawPulsingQuad(CollisionFace *f);
void drawSplitMirrorQuadTwoSided(CollisionFace *f);
void drawSplitMirrorQuadTwoSided2(CollisionFace *f);
void drawSplitQuadTwoSided(CollisionFace *f);
void drawSplitQuadTwoSided3(CollisionFace *f);
void drawSplitTri(CollisionFace *f);
void drawSplitTriTwoSided(CollisionFace *f);
void drawSplitTriTwoSided2(CollisionFace *f);

MapObjFunc gTopDownNearDrawFuncs[] = {
    drawSplitQuadTwoSided3, drawSplitQuadTwoSided3, drawSplitTri, drawSplitTri,
    drawSplitQuadTwoSided2, drawSplitQuadTwoSided2, drawSplitTriTwoSided, drawSplitTriTwoSided,
    drawSplitQuadTwoSided3, drawSplitQuadTwoSided3, drawPulsingQuad, drawSplitQuadTwoSided3,
    drawSplitQuadTwoSided3, drawSplitQuadTwoSided3, drawSplitMirrorQuadTwoSided,
    drawSplitQuadTwoSided3,
    drawSplitQuadTwoSided, drawSplitMirrorQuadTwoSided2, drawSplitTriTwoSided2,
    drawSplitTriTwoSided2, drawSplitQuadTwoSided, drawSplitQuadTwoSided, drawSplitTriTwoSided2,
    drawSplitTriTwoSided2,
    drawSplitQuadTwoSided3, drawSplitQuadTwoSided3, drawSplitQuadTwoSided3,
    drawQuadSemiTwoSided2, drawScrollingQuad, drawScrollingQuadBack, drawAxisBillboard,
    drawQuadSemi,
    drawQuadSemi3, drawSplitQuadTwoSided3, drawQuadSemi2, drawSplitQuadTwoSided3,
    drawSplitQuadTwoSided3, drawSplitQuadTwoSided3, drawSplitQuadTwoSided3, drawGlintQuad,
    drawSplitQuadTwoSided3, drawSplitQuadTwoSided3, drawSplitQuadTwoSided3,
    drawQuadSemiTwoSided, skipMapFace, skipMapFace, skipMapFace, skipMapFace,
    skipMapFace, skipMapFace, skipMapFace, skipMapFace, skipMapFace, skipMapFace, skipMapFace,
    skipMapFace,
    skipMapFace, skipMapFace, skipMapFace, skipMapFace, skipMapFace, skipMapFace, skipMapFace,
    skipMapFace,
    skipMapFace, skipMapFace, skipMapFace, skipMapFace, skipMapFace,
};

void drawMirrorQuadFront(CollisionFace *f);
void drawQuadFront(CollisionFace *f);
void drawQuadTwoSidedFront(CollisionFace *f);
void drawTriFront(CollisionFace *f);
void drawTriTwoSidedFront(CollisionFace *f);
void skipModelFace(void);

void (*gModelDrawFuncs[])() = {
    drawQuadFront, drawQuadFront, drawTriFront, drawTriFront, drawQuadTwoSidedFront,
    drawQuadTwoSidedFront, drawTriTwoSidedFront, drawTriTwoSidedFront,
    drawQuadFront, drawQuadFront, drawQuadFront, drawMirrorQuadFront, drawQuadFront,
    drawQuadFront, drawQuadFront, drawQuadFront,
    skipModelFace, skipModelFace, skipModelFace, skipModelFace, skipModelFace, skipModelFace,
    skipModelFace, skipModelFace,
    skipModelFace, skipModelFace, skipModelFace, skipModelFace, drawQuadFront, drawQuadFront,
    skipModelFace, skipModelFace,
    skipModelFace, skipModelFace, skipModelFace, skipModelFace, skipModelFace, skipModelFace,
    skipModelFace, skipModelFace,
    skipModelFace, skipModelFace, skipModelFace, skipModelFace, skipModelFace, skipModelFace,
};

char gTextEnglish[] = "ENGLISH";

/* never read */
s32 gUnusedInit638C = 1;

s16 gUnusedGame0 = 0;

u8 gColorGrey[4] = {128, 128, 128, 0};

/* never read */
u8 gUnusedColor6398[4] = {255, 255, 255, 0};

/* never read */
s16 gUnusedInit639C = 0;

s16 gFrameStep = 1;

s32 gLastFrameCount = 1;

/* never read */
s16 gUnusedInit63A4 = 8;

s16 gSelectPressed = 0;

s32 gFlipCount = 0;

s32 gDebugFont2 = 0;

s32 gDebugFont = 0;

s16 gFogR = 0;

s16 gFogG = 0;

s16 gFogB = 32;

s16 gUnusedPrimInit4 = 0;

/* never read */
s32 gUnusedInit63BC = 0;

s32 gPrevFrameStep = 1;

s16 gUnusedEditReset = 0;

s16 gEditMode = 0;

s16 gEditSpawn = 0;

s16 gEditMenuOpen = 0;

s16 gEditHolding = 0;

/* never read */
s16 gUnusedInit63CE = 0;

s16 gEditWaitSpawns = -1;

SVECTOR gStageCenter = {0, 0, 0};

s16 gVblankEventOpen = 0;

u8 gColorWhite[4] = {255, 255, 255, 0};

u8 gColorGreen[4] = {0, 192, 0, 0};

u8 gColorRed[4] = {255, 0, 0, 0};

u8 gColorRedDim[4] = {182, 0, 0, 0};

u8 gColorDarkRed[4] = {128, 0, 0, 0};

u8 gColorBlue[4] = {0, 0, 255, 0};

u8 gColorNavy[4] = {0, 0, 64, 0};

/* never read */
u8 gUnusedColor63FC[4] = {255, 255, 0, 0};

u8 gColorPeach[4] = {255, 192, 128, 0};

u8 gColorBlack[4] = {0, 0, 0, 0};

/* never read */
u8 gUnusedColor6408[4] = {128, 128, 128, 0};

/* never read */
u8 gUnusedColor640C[4] = {255, 192, 128, 0};

/* never read */
u8 gUnusedColor6410[4] = {64, 32, 32, 0};

/* never read */
u8 gUnusedColor6414[4] = {128, 0, 0, 0};

s16 gAimStep = 1400;

s16 gAimScale = 2688;

s16 gCurAnimId = 0;

/* never read */
s16 gUnusedInit641E = 2048;

s16 gCdPollTimer = 0;

u8 gFallAnims[8] = {66, 40, 41, 42, 85, 66, 40, 41};

CollisionFace *gGrenadeFace = NULL;

s16 gLoadingScreen = -1;

s32 gScreenShake = 0;

s16 gNextLook = 0;

/* never read */
u8 gUnusedColor643C[4] = {224, 224, 200, 0};

/* never read */
s16 gUnusedScale[2] = {4096, 4096};
