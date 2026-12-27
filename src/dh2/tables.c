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

BoneDef gBones1[] = {
    {0, 1, 0, 40, 0, 0, 67, 0, 0, 4, 17},
    {14, 15, 0, 40, 0, 0, 67, 0, 3, 2, 17},
    {16, 17, 0, 40, 0, 0, 67, 0, 3, 2, 17},
    {20, 21, 0, 40, 0, 0, 67, 0, 3, 2, 17},
    {22, 23, 0, 40, 0, 0, 67, 0, 3, 2, 17},
    {18, 19, 0, 40, 0, 0, 67, 0, 3, 2, 17},
    {24, 25, 9, 40, 0, 0, 67, 0, 2, 3, 17},
    {10, 11, 0, 40, 16, 0, 67, 0, 0, 4, 17},
    {8, 9, 0, 40, 16, 0, 67, 0, 0, 4, 17},
    {6, 7, 0, 40, 16, 0, 67, 0, 0, 4, 17},
    {4, 5, 0, 40, 16, 0, 67, 0, 0, 4, 17},
    {12, 13, 0, 60, 0, -24, 67, 0, 1, 1, 17},
    {-1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
};

BoneDef gBones2[] = {
    {0, 1, 0, 40, 0, 0, 60, 0, 0, 4, 17},
    {14, 15, 0, 20, 0, 0, 156, 0, 3, 2, 17},
    {16, 17, 0, 20, 0, 0, 156, 0, 3, 2, 17},
    {20, 21, 0, 20, 0, 0, 156, 0, 3, 2, 17},
    {22, 23, 0, 20, 0, 0, 156, 0, 3, 2, 17},
    {18, 19, 0, 20, 0, 0, 61, 0, 3, 2, 17},
    {24, 25, 9, 20, 0, 0, 61, 0, 2, 3, 17},
    {10, 11, 0, 20, 16, 0, 156, 0, 0, 4, 17},
    {8, 9, 0, 20, 16, 0, 156, 0, 0, 4, 17},
    {6, 7, 0, 20, 16, 0, 156, 0, 0, 4, 17},
    {4, 5, 0, 20, 16, 0, 156, 0, 0, 4, 17},
    {12, 13, 0, 60, 0, -24, 61, 0, 1, 1, 17},
    {-1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
};

BoneDef gBones3[] = {
    {0, 1, 0, 60, 0, 0, 0, 0, 0, 4, 15},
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
    {12, 13, 0, 60, 0, -24, 0, 0, 1, 1, 15},
    {-1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
};

BoneDef gBones4[] = {
    {0, 1, 0, 60, 0, 0, 0, 0, 0, 4, 16},
    {14, 15, 0, 55, 0, -5, 1, 0, 3, 2, 16},
    {16, 17, 0, 55, 0, -5, 0, 0, 3, 2, 16},
    {20, 21, 0, 55, 0, -5, 1, 0, 3, 2, 16},
    {22, 23, 0, 55, 0, -5, 0, 0, 3, 2, 16},
    {18, 19, 0, 30, 12, 12, 0, 0, 3, 2, 16},
    {24, 25, 9, 30, 12, 12, 0, 0, 2, 3, 16},
    {10, 11, 0, 30, 16, 0, 1, 0, 0, 4, 16},
    {8, 9, 0, 40, 16, 0, 3, 0, 0, 4, 16},
    {6, 7, 0, 30, 16, 0, 2, 0, 0, 4, 16},
    {4, 5, 0, 40, 16, 0, 3, 0, 0, 4, 16},
    {12, 13, 0, 60, 0, -24, 0, 0, 1, 1, 16},
    {-1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
};

BoneDef gBones5[] = {
    {12, 13, 0, 44, 0, 0, 0, 0, 0, 4, 1},
    {14, 15, 0, 42, 0, -2, 1, 0, 3, 2, 10},
    {16, 17, 0, 42, 0, -2, 0, 0, 3, 2, 5},
    {18, 19, 0, 20, 12, 12, 0, 0, 3, 2, 3},
    {20, 21, 0, 42, 0, -2, 1, 0, 3, 2, 10},
    {22, 23, 0, 42, 0, -2, 0, 0, 3, 2, 5},
    {24, 25, 9, 20, 12, 12, 0, 0, 2, 3, 3},
    {10, 11, 0, 24, 16, 0, 1, 0, 0, 4, 13},
    {8, 9, 0, 24, 16, 0, 3, 0, 0, 4, 7},
    {6, 7, 0, 24, 16, 0, 2, 0, 0, 4, 14},
    {4, 5, 0, 24, 16, 0, 3, 0, 0, 4, 7},
    {12, 13, 0, 48, 0, -24, 0, 0, 1, 1, 2},
    {-1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
};

BoneDef gShadowBones[] = {
    {14, 15, 0, 24, 0, 0, 1, 0, 3, 2, 8},
    {16, 17, 0, 24, 0, 0, 0, 0, 3, 2, 8},
    {20, 21, 0, 24, 0, 0, 1, 0, 3, 2, 8},
    {22, 23, 0, 24, 0, 0, 0, 0, 3, 2, 8},
    {12, 13, 38, 38, 0, -24, 0, 0, 1, 1, 8},
    {0, 1, 0, 28, 0, 0, 0, 0, 0, 4, 8},
    {4, 5, 0, 24, 16, 0, 3, 0, 0, 4, 8},
    {6, 7, 0, 22, 16, 0, 1, 0, 0, 4, 8},
    {8, 9, 0, 24, 16, 0, 3, 0, 0, 4, 8},
    {10, 11, 0, 22, 16, 0, 2, 0, 0, 4, 8},
    {-1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
};

BoneDef gBones6[] = {
    {12, 13, 0, 44, 0, 0, 0, 0, 0, 4, 1},
    {14, 15, 0, 42, 0, -2, 1, 0, 3, 2, 11},
    {16, 17, 0, 42, 0, -2, 0, 0, 3, 2, 5},
    {18, 19, 0, 20, 12, 12, 0, 0, 3, 2, 3},
    {20, 21, 0, 42, 0, -2, 1, 0, 3, 2, 11},
    {22, 23, 0, 42, 0, -2, 0, 0, 3, 2, 5},
    {24, 25, 9, 20, 12, 12, 0, 0, 2, 3, 3},
    {10, 11, 0, 24, 16, 0, 1, 0, 0, 4, 13},
    {8, 9, 0, 24, 16, 0, 3, 0, 0, 4, 7},
    {6, 7, 0, 24, 16, 0, 2, 0, 0, 4, 14},
    {4, 5, 0, 24, 16, 0, 3, 0, 0, 4, 7},
    {12, 13, 0, 48, 0, -24, 0, 0, 1, 1, 9},
    {-1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
};

BoneDef gBones7[] = {
    {12, 13, 0, 44, 0, 0, 0, 0, 0, 4, 1},
    {14, 15, 0, 42, 0, -2, 1, 0, 3, 2, 6},
    {16, 17, 0, 42, 0, -2, 0, 0, 3, 2, 5},
    {18, 19, 0, 20, 12, 12, 0, 0, 3, 2, 3},
    {20, 21, 0, 42, 0, -2, 1, 0, 3, 2, 6},
    {22, 23, 0, 42, 0, -2, 0, 0, 3, 2, 5},
    {24, 25, 9, 20, 12, 12, 0, 0, 2, 3, 3},
    {10, 11, 0, 22, 16, 0, 1, 0, 0, 4, 13},
    {8, 9, 0, 22, 16, 0, 3, 0, 0, 4, 7},
    {6, 7, 0, 22, 16, 0, 2, 0, 0, 4, 14},
    {4, 5, 0, 22, 16, 0, 3, 0, 0, 4, 7},
    {12, 13, 0, 48, 0, -24, 0, 0, 1, 1, 2},
    {-1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
};

BoneDef gBones8[] = {
    {12, 13, 0, 44, 0, 0, 0, 0, 0, 4, 1},
    {14, 15, 0, 42, 0, -2, 1, 0, 3, 2, 6},
    {16, 17, 0, 42, 0, -2, 0, 0, 3, 2, 5},
    {18, 19, 0, 20, 12, 12, 0, 0, 3, 2, 3},
    {20, 21, 0, 42, 0, -2, 1, 0, 3, 2, 6},
    {22, 23, 0, 42, 0, -2, 0, 0, 3, 2, 5},
    {24, 25, 9, 20, 12, 12, 0, 0, 2, 3, 3},
    {10, 11, 0, 24, 16, 0, 1, 0, 0, 4, 13},
    {8, 9, 0, 24, 16, 0, 3, 0, 0, 4, 7},
    {6, 7, 0, 24, 16, 0, 2, 0, 0, 4, 14},
    {4, 5, 0, 24, 16, 0, 3, 0, 0, 4, 7},
    {12, 13, 0, 48, 0, -24, 0, 0, 1, 1, 12},
    {-1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
};

u8 gHeadFrames[] = {
    0, 1, 2, 3, 4, 5, 6, 7, 8, 7, 6, 5, 4, 3, 2, 1,
};

u8 gHeadMirror[] = {
    1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0,
};

SVECTOR gBodyShadowVerts[4] = {
    {-400, 0, 400},
    {400, 0, 400},
    {-400, 0, -400},
    {400, 0, -400},
};

extern BoneDef gBones3[];
extern BoneDef gBones4[];
extern BoneDef gBones5[];
extern BoneDef gBones6[];
extern BoneDef gBones7[];
extern BoneDef gBones8[];

Bone *gBodyBones[] = {gBones7, gBones6, gBones5, gBones8, gBones3, gBones4};

INCLUDE_DATA("asm/dh2/nonmatchings/tables", D_80094BAC);

s32 gBonusScores[] = {
    250, 500, 750, 1000, 2000, 5000, 7500, 10000, 25000, 50000, -5000, -2500, -1000,
};

char gUnusedTeamNames[8][5] = {"FREE", "PLAY", "NME"};

char gLevelNames[][16] = {
    "AIRPORT",
    "ANNEX",
    "TUNNEL",
    "RUNWAY",
    "PLANE",
    "CHURCH",
    "SCOOTER",
    "CHASE",
    "",
    "",
};

RouteOpParam gRouteOps[] = {
    {0, 0, 0},
    {512, 0, 32},
    {32, 512, 8},
    {32, -512, 8},
    {0, 0, 256},
    {0, 0, 0},
    {0, 0, 0},
    {0, 0, 0},
    {0, 0, 128},
    {0, 0, 0},
    {0, 0, 0},
    {0, 0, 0},
    {0, 0, 0},
};

VehicleKind gVehicleKinds[] = {
    {"OFF", {{{0, 0, 0}, {0, 0, 0}}, {{0, 0, 0}, {0, 0, 0}}}, 0},
    {"LORRY", {{{200, 240, -400}, {0, 0, 0}}, {{-200, 240, -400}, {0, 0, 0}}}, 2},
    {"HELI", {{{0, 200, -1200}, {-200, 0, 0}}, {{0, 0, 0}, {0, 0, 0}}}, 1},
    {"TORCH", {{{0, 250, -60}, {-200, 0, 0}}, {{0, 0, 0}, {0, 0, 0}}}, 1},
    {"SNOW SCOO", {{{0, 60, -80}, {0, 0, 0}}, {{0, 0, 0}, {0, 0, 0}}}, 1},
};

char gAttackNames[][16] = {
    "GUN",
    "GRENADE",
    "TRACER",
    "MGUN",
    "ROCKET",
    "KNIFE",
};

char gRouteOpNames[][16] = {
    " END OF CODE",
    " PICKUP",
    ">FLAT",
    " GRAPHICS",
    ">FALL",
    " MOVE",
    " PROG",
    " PATH",
    " IF FLAG",
    " IF NOT FLAG",
    " SET FLAG",
    " GO TO",
    ">VEHICLE",
    " GENERATE",
    " IF HIT GOTO",
    " FINISH",
    ">DIE",
    " PUT",
    " INTO CNT",
    " DEC CNT",
    " IF NOT 0 CNT",
    " START",
    " MODEL",
    " MOTION",
    ">DOANIM",
    ">ONCE",
    " SCORE",
    " SHOTS",
    " ANIM RATE",
    " FIRE REP",
    ">JUMP",
    " ENABLE",
    " DISABLE",
    " TURN",
    ">MANPATH",
    " TEXT",
    " OFFSETX",
    " OFFSETY",
    " OFFSETZ",
    " SFX",
    " CLOTHES",
    " DO DAMAGE",
    " PAUSE",
    ">SLEEP",
    " HOTSPOT",
    " SHOOT",
    " ABSPATH",
    ">OBJECT",
    " GOSUB",
    " RETURN",
    " TIME",
    " IF ALARMED",
    " SHOUT!",
    ">HOLD",
    " ATTACKER",
    " ATTACK AT",
    " UNIMPORTANT",
    " LIGHTS",
    " GIVE GUN",
    " GIVE BULLET",
    " END TIME",
    " GEN LINKED",
    " KILL LINKED",
    " WAIST",
    " LOCKON",
    " TRIGGER",
    " CUR INERTIA",
    " CUR SPEED",
    " HURT BRUCE",
    " IF FAR GOTO",
    " SET PROXIMITY",
    " ROCKET TO",
    " UNLINK ME",
    " SPLATTER",
    "",
};

char gModelNames[][16] = {
    "EMPTY",
    "GUN",
    "AIDCASE",
    "GRENADE",
    "ROCKET",
    "KNIFE",
    "COLA",
    "BEER",
    "HOTDOG",
    "MONITOR",
    "TARGET1",
    "TARGET2",
    "TARGET3",
    "ARROW",
    "PARACHUTE",
    "POLICECAR",
    "TAXI",
    "HOLLYPLANE",
    "TARGET",
    "TARGET",
    "DISH1",
    "DISH2",
    "BOTTOM",
    "HELIPOLE",
    "TOPDISH",
    "LUGGAGE",
    "CAR WRECK",
    "EMPTY",
    "EMPTY",
    "EMPTY",
    "BAD BARREL",
    "BARREL",
    "BIGGESTBOX",
    "BIGBOX",
    "ARMYBOX",
    "BOX",
    "BOX2",
    "GENERATOR",
    "HELI",
    "JEEP",
    "STAIRS",
    "PISTOL",
    "AK47",
    "M16",
    "MP5",
    "STEYR",
    "BAZOOKA",
    "M60",
    "EMPTY",
};

OpPage gOpPages[] = {
    {
        "CAMERA",
        {
            {"PATH", 7},
            {"IF FLAG", 8},
            {"GO TO", 11},
            {"IF NOT FLAG", 9},
            {"TIME", 50},
            {"ATTACK END", 55},
            {"SET FLAG", 10},
            {"END TIME", 60},
        },
    },
    {
        "VEHICLES",
        {
            {"PATH", 7},
            {"VEHICLE", 12},
            {"FALL", 4},
            {"USE MODEL", 22},
            {"ABSPATH", 46},
            {"OBJECT", 47},
            {"LIGHTS", 57},
            {"START", 21},
        },
    },
    {
        "PEOPLE",
        {
            {"MOTI5ON", 23},
            {"DO ANIM", 24},
            {"ONCE", 25},
            {"DIE", 16},
            {"JUMP", 30},
            {"MAN PATH", 34},
            {"WAIST", 63},
            {"CLOTHES", 40},
            {"SPLATTER", 73},
        },
    },
    {
        "BRANCHING",
        {
            {"IF HIT GOTO", 14},
            {"GO TO", 11},
            {"PROG", 6},
            {"GOSUB", 48},
            {"RETURN", 49},
            {"GENERATE", 13},
            {"GEN LINKED", 61},
            {"KILL LINKED", 62},
            {"UNLINK ME", 72},
        },
    },
    {
        "CONTROL",
        {
            {"IF FLAG", 8},
            {"IF NOT FLAG", 9},
            {"SET FLAG", 10},
            {"IF HIT GOTO", 14},
            {"FINISH", 15},
            {"PROG", 6},
            {"GO TO", 11},
            {"PAUSE", 42},
        },
    },
    {
        "COUNTERS",
        {
            {"PUT", 17},
            {"INTO CNT", 18},
            {"DEC CNT", 19},
            {"SLEEP", 43},
            {"CUR INERTIA", 66},
            {"CUR SPEED", 67},
            {"IF NOT 0 CNT", 20},
        },
    },
    {
        "MODIFIERS",
        {
            {"ENABLE", 31},
            {"DISABLE", 32},
            {"SHOTS", 27},
            {"TURN", 33},
            {"MOVE", 5},
            {"ANIM RATE", 28},
            {"HURT BRUCE ", 68},
            {"SET PROXIM ", 70},
            {"IF FAR GOTO ", 69},
        },
    },
    {
        "ODDS N SODS",
        {
            {"PICKUP", 1},
            {"SCORE", 26},
            {"TEXT", 35},
            {"SFX", 39},
            {"OFFSET X", 36},
            {"OFFSET Y", 37},
            {"OFFSET Z", 38},
            {"TRIGGER ", 65},
            {"GENERATE", 13},
        },
    },
    {
        "ODDS N SODS",
        {
            {"FLAT", 2},
            {"GRAPHICS", 3},
            {"SHOUT", 52},
            {"IF ALARMED", 51},
            {"HOLD", 53},
            {"ATTACKER", 54},
            {"UNIMPORTANT", 56},
            {"ROCKET TO", 71},
        },
    },
    {
        "SHOOTING",
        {
            {"SHOOT", 45},
            {"HOTSPOT", 44},
            {"FIRE REP", 29},
            {"DO DAMAGE", 41},
            {"GIVE GUN", 58},
            {"GIVE BULLET", 59},
            {"IF HIT GOTO", 14},
            {"LOCKON", 64},
        },
    },
};

char gGunNames[][12] = {
    "NONE",
    "PISTOL",
    "PISTOLUP",
    "SUBMG",
    "SHOTGUN",
    "M16",
    "STEYR",
    "AK47",
    "M-GUN",
};

char gBulletNames[][16] = {
    "NORMAL",
    "TRACER",
    "PELLET",
    "EXPLOSIVE",
    "ARMOUR",
};

INCLUDE_DATA("asm/dh2/nonmatchings/tables", gCheatNames);

INCLUDE_DATA("asm/dh2/nonmatchings/tables", gStandAnims);

MoveKind gMoveKinds[] = {
    {"RANDOM", 0, 0, 0, 0, 0, 0, 0},
    {"STILL", 0, 0, 0, 0, 0, 0, 0},
    {"FORWARD", 0, 0, 8, 0, 0, 0, 0},
    {"FORFAST", 0, 0, 16, 0, 0, 0, 0},
    {"SIDE", -6, 0, 0, 0, 0, 0, 0},
    {"TURN", 0, 0, 0, 0, 0, 32, 0},
    {"BACK", 0, 0, -8, 0, 0, 0, 0},
    {"LIMP", 0, 0, 4, 0, 0, 0, 0},
    {"SIDE", 6, 0, 0, 0, 0, 0, 0},
    {"BACKFAST", 0, 0, -24, 0, 0, 0, 0},
    {"SIDEL", 12, 0, 0, 0, 0, 0, 0},
    {"SIDER", -12, 0, 0, 0, 0, 0, 0},
};

AnimKind gAnimKinds[] = {
    {"WALK ROCKL", 0, 2, 0},
    {"W+FIRE ROCK", 1, 2, 0},
    {"WALK MGUN", 2, 2, 0},
    {"W+SGUN FIRE", 3, 2, 0},
    {"WALK SGUN", 4, 2, 0},
    {"WALK PIST", 5, 2, 0},
    {"W+FIRE PIST", 6, 2, 0},
    {"WALK NORM", 7, 2, 0},
    {"WALK 95", 8, 2, 0},
    {"WALK 96", 9, 2, 0},
    {"WALK+RLR", 10, 2, 0},
    {"RUN GUNUP", 11, 3, 0},
    {"RUN GUNAIM", 12, 3, 0},
    {"RUN PISTUP", 13, 3, 0},
    {"RUN RUN", 14, 3, 0},
    {"R+PIST FIRE", 15, 3, 0},
    {"RUN SGUN", 16, 3, 0},
    {"R+SGU FIRE", 17, 3, 0},
    {"R SIDE+PIST", 18, 3, 0},
    {"R SIDE+PIST2", 19, 3, 0},
    {"RUN 94", 20, 3, 0},
    {"RUN MGUNDOWN", 21, 3, 0},
    {"STEP OUT*", 22, 1, 0},
    {"RISE *", 23, 1, 0},
    {"EXECUTION", 24, 1, 0},
    {"GRENADE", 25, 1, 0},
    {"ROCKET STND*", 26, 1, 0},
    {"m60 STND*", 27, 1, 0},
    {"SIT MGUN *", 28, 1, 0},
    {"STAND PIST*", 29, 1, 0},
    {"SIT PIST*", 30, 1, 0},
    {"STND SUBMG*", 31, 1, 0},
    {"SNTD SGUN*", 32, 1, 0},
    {"FIRE 81", 33, 1, 0},
    {"HOST STRUG", 34, 1, 0},
    {"HOST FREE", 35, 1, 0},
    {"HOST KNEESUP", 36, 1, 0},
    {"HOST WALK", 37, 2, 0},
    {"HOST RUN1", 38, 3, 0},
    {"HOST RUN2", 39, 2, 0},
    {"HIT 1", 40, 1, 1},
    {"HIT 2", 41, 1, 1},
    {"HIT 3", 42, 1, 1},
    {"WALK+BAD ARM", 43, 2, 0},
    {"HURT LIMP", 44, 7, 0},
    {"SIDE 30", 45, 4, 0},
    {"SIDE 31", 46, 4, 0},
    {"SIDE 51", 47, 4, 0},
    {"SIDE 52", 48, 4, 0},
    {"SIDE 64", 49, 4, 0},
    {"SIDE 65", 50, 8, 0},
    {"SIDE 89", 51, 4, 0},
    {"SIDE 90 L", 52, 4, 0},
    {"JUMP (WALK)", 53, 2, 0},
    {"JUMP (STILL)", 54, 2, 0},
    {"ARGUE 04", 55, 1, 0},
    {"BOSS 05", 56, 1, 0},
    {"SALUTE 45", 57, 1, 0},
    {"BACK+SGUN", 58, 6, 0},
    {"BACK", 59, 6, 0},
    {"BACKROCK", 60, 6, 0},
    {"BACKFIREROCK", 61, 6, 0},
    {"BACKM60", 62, 6, 0},
    {"BUTT", 63, 1, 0},
    {"THUMP", 64, 1, 0},
    {"KNIFE", 65, 1, 0},
    {"DIE 1", 66, 1, 0},
    {"BOARD", 67, 1, 0},
    {"CALLHELP", 68, 1, 0},
    {"CONFUSED", 69, 1, 0},
    {"HAPPY", 70, 1, 0},
    {"GUIDE", 71, 1, 0},
    {"DRIVE J", 72, 1, 0},
    {"DEAD IN J", 73, 1, 0},
    {"SKI PUSH", 74, 1, 0},
    {"SKI GLIDE", 75, 1, 0},
    {"SKI SHOOT", 76, 1, 0},
    {"SBIKE DRIVE", 77, 1, 0},
    {"SBIKE SHOOTR", 78, 1, 0},
    {"SBIKE STAND", 79, 1, 0},
    {"SBIKE SHOOTL", 80, 1, 0},
    {"SBIKE GREN", 81, 1, 0},
    {"WAITING", 82, 1, 0},
    {"PUSH THINGY", 83, 1, 0},
    {"TUMBLE", 84, 1, 1},
    {"SPIN DIE", 85, 1, 1},
    {"DIVE L", 86, 11, 1},
    {"DIVE R", 87, 10, 1},
};

SpinKind gSpinKinds[] = {
    {"RANDOM", 0, -32, 0},
    {"SLOW R", 0, -32, 0},
    {"SLOW L", 0, 32, 0},
    {"FAST R", 0, -64, 0},
    {"FAST L", 0, 64, 0},
    {"ALL SLOW", 64, 70, 30},
    {"ALL FAST", 164, 170, 130},
    {"STILL", 0, 0, 0},
};

extern char gTextAk47[];
extern char gTextBeretta[];
extern char gTextCool[];
extern char gTextGoodCopBonus[];
extern char gTextGoodShooting[];
extern char gTextGratuitousViolence[];
extern char gTextHeadHoncho[];
extern char gTextLookOut[];
extern char gTextM16[];
extern char gTextMajorDisaster[];
extern char gTextMercyShot[];
extern char gTextMerryChristmas[];
extern char gTextMp5[];
extern char gTextNoOneEscapes[];
extern char gTextReload[];
extern char gTextSecretRoute[];
extern char gTextShortCut[];
extern char gTextShotgun[];
extern char gTextStreyr[];
extern char gTextThatsGottaHurt[];
extern char gTextTooClose[];
extern char gTextUhOh[];
extern char gTextWhoops[];
extern char gTextYippieKiYay[];

char *gBonusNames[] = {
    gTextGoodCopBonus, gTextAk47, gTextMp5, gTextShotgun, gTextM16, gTextStreyr, gTextBeretta,
    gTextShortCut,
    gTextGoodShooting, gTextCool, gTextMajorDisaster, gTextHeadHoncho, gTextWhoops,
    gTextMercyShot, gTextSecretRoute, gTextNoOneEscapes,
    gTextMerryChristmas, gTextYippieKiYay, gTextLookOut, gTextUhOh, gTextThatsGottaHurt,
    gTextTooClose, gTextReload, gTextGratuitousViolence,
};

char gEffectNames[][16] = {
    "EXPLOSION*",
    "SMOKE",
    "FIRE",
    "SHATTER",
    "SNOW",
    "SMALL EXP*",
    "FIREBALL",
    "NOHARM EXP",
    "DAMAGE",
    "SMOKE RING",
    "FIRE RING",
    "CLOUDS",
};

void cameraSlowSmooth(void);
void cameraJump(void);
void cameraWalk(void);
void cameraCreep(void);
void cameraCrawl(void);
void cameraVehicle(void);
void cameraJog(void);

CameraKind gCameraKinds[] = {
    {"CREEP", 4, 0, cameraCreep},
    {"CRAWL", 8, 0, cameraCrawl},
    {"WALK", 12, 0, cameraWalk},
    {"JUMP", 16, 0, cameraJump},
    {"SLOW SMOOTH", 8, 0, cameraSlowSmooth},
    {"FAST SMOOTH", 32, 0, cameraSlowSmooth},
    {"JOG", 32, 0, cameraJog},
    {"SNOW SKI", 64, 0, cameraVehicle},
    {"VERY FAST SKI", 96, 0, cameraVehicle},
};

PathSpeed gPathSpeeds[] = {
    {"STOP", 0},
    {"CRAWL", 4},
    {"WALK", 12},
    {"RUN", 20},
    {"SLOWSMOOTH", 20},
    {"FASTSMOOTH", 32},
    {"SNOWBIKE", 64},
    {"FASTSNOW", 96},
};

PickupKind gPickupKinds[] = {
    {"GRENADE", 3, 0, 0, 3},
    {"ROCKET", 4, 0, 0, 4},
    {"HEALTH", 2, 0, 0, 5},
    {"PISTOL2", 50, 2, 0, 0},
    {"SUB MG", 51, 3, 0, 0},
    {"SHOT GUN", 52, 4, 0, 0},
    {"M16", 53, 5, 0, 0},
    {"MSteyr", 54, 6, 0, 0},
    {"AK47", 55, 7, 0, 0},
    {"RELOAD SAME", 56, 0, -1, 1},
    {"RELOAD NORM", 56, 0, 0, 1},
    {"RELOAD HEAVY", 56, 0, 4, 1},
    {"RELOAD TRACE", 57, 0, 1, 1},
    {"SG PELLET", 52, 4, 2, 2},
    {"AMMO EXPLODE", 52, 4, 3, 2},
    {"SHIELD 5", 2, 5, 0, 6},
    {"SHIELD 10", 2, 10, 0, 6},
    {"HOTDOG", 8, 0, 0, 5},
    {"FIRST AID", 2, 0, 0, 5},
    {"AIDBOX", 2, 0, 0, 5},
    {"COLA", 6, 0, 0, 5},
    {"FOOD BOX", 7, 0, 0, 5},
    {"PISTOL2+TR", 50, 2, 1, 0},
    {"SUB MG+TR", 51, 3, 1, 0},
    {"M16+TR", 53, 5, 1, 0},
    {"MSteyr+TR", 54, 6, 1, 0},
    {"AK47+TR", 55, 7, 1, 0},
    {"EXPSG", 52, 5, 0, 7},
};

Look gLooks[] = {
    {0, 682, 748, 687, 686, 0, "TERR1"},
    {608, 618, 736, 623, 622, 0, "HOST1"},
    {0, 698, 748, 703, 702, 0, "TERR2"},
    {624, 634, 739, 639, 638, 0, "HOST2"},
    {0, 714, 748, 719, 718, 0, "TERR3"},
    {576, 586, 742, 591, 590, 0, "HOST3"},
    {592, 602, 745, 607, 606, 0, "HOST4"},
    {0, 730, 748, 735, 734, 0, "TERR4"},
    {608, 618, 736, 623, 622, 0, "HOST1"},
    {0, 650, 748, 655, 654, 0, "TERR5"},
    {624, 634, 739, 639, 638, 0, "HOST2"},
    {0, 666, 748, 671, 670, 0, "TERR6"},
    {0, 682, 748, 687, 686, 0, "TERR1"},
    {0, 698, 748, 703, 702, 0, "TERR2"},
    {0, 714, 748, 719, 718, 0, "TERR3"},
    {0, 730, 748, 735, 734, 0, "TERR4"},
    {576, 586, 742, 591, 590, 0, "HOST3"},
    {592, 602, 745, 607, 606, 0, "HOST4"},
    {608, 618, 736, 623, 622, 0, "HOST1"},
    {601, 628, 681, 104, 0, 4, "BURNING"},
    {601, 628, 681, 104, 0, 6, "SKELLETON"},
    {96, 106, 48, 111, 0, 0, "BONUSHOST"},
    {112, 122, 56, 127, 126, 0, "BONUSTERR"},
    {96, 106, 56, 111, 0, 0, "BONUSHOST"},
};

u8 gNameChars[] = " 012345679ABCDEFGHIJKLMNOPQRSTUVWXYZ ";

INCLUDE_SDATA("asm/dh2/nonmatchings/tables", gTextEnglish);

s16 gUnusedGame0 = 0;

INCLUDE_SDATA("asm/dh2/nonmatchings/tables", gColorGrey);

INCLUDE_SDATA("asm/dh2/nonmatchings/tables", gLastFrameCount);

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

INCLUDE_SDATA("asm/dh2/nonmatchings/tables", gColorBlack);

s16 gAimStep = 1400;

s16 gAimScale = 2688;

INCLUDE_SDATA("asm/dh2/nonmatchings/tables", gCurAnimId);

s16 gCdPollTimer = 0;

u8 gFallAnims[8] = {66, 40, 41, 42, 85, 66, 40, 41};

CollisionFace *gGrenadeFace = NULL;

s16 gLoadingScreen = -1;

s32 gScreenShake = 0;

