#include "common.h"
#include "dh2/player.h"

INCLUDE_DATA("asm/dh2/nonmatchings/tables", gTextLanguage);

VECTOR gZeroVec32 = {0, 0, 0};

s16 gHeadTexs[] = {672, 688, 704, 720, 640, 656};

INCLUDE_DATA("asm/dh2/nonmatchings/tables", gTopDownDrawFuncs);

INCLUDE_DATA("asm/dh2/nonmatchings/tables", gNearDrawFuncs);

INCLUDE_DATA("asm/dh2/nonmatchings/tables", gFarDrawFuncs);

INCLUDE_DATA("asm/dh2/nonmatchings/tables", gTopDownNearDrawFuncs);

INCLUDE_DATA("asm/dh2/nonmatchings/tables", gModelDrawFuncs);

INCLUDE_DATA("asm/dh2/nonmatchings/tables", gBones1);

INCLUDE_DATA("asm/dh2/nonmatchings/tables", gBones2);

INCLUDE_DATA("asm/dh2/nonmatchings/tables", gBones3);

INCLUDE_DATA("asm/dh2/nonmatchings/tables", gBones4);

INCLUDE_DATA("asm/dh2/nonmatchings/tables", gBones5);

INCLUDE_DATA("asm/dh2/nonmatchings/tables", gShadowBones);

INCLUDE_DATA("asm/dh2/nonmatchings/tables", gBones6);

INCLUDE_DATA("asm/dh2/nonmatchings/tables", gBones7);

INCLUDE_DATA("asm/dh2/nonmatchings/tables", gBones8);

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

INCLUDE_DATA("asm/dh2/nonmatchings/tables", gBodyBones);

INCLUDE_DATA("asm/dh2/nonmatchings/tables", D_80094BAC);

INCLUDE_DATA("asm/dh2/nonmatchings/tables", gBonusScores);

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

INCLUDE_DATA("asm/dh2/nonmatchings/tables", gRouteOps);

INCLUDE_DATA("asm/dh2/nonmatchings/tables", D_80094CB0);

INCLUDE_DATA("asm/dh2/nonmatchings/tables", gVehicleNames);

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

INCLUDE_DATA("asm/dh2/nonmatchings/tables", gOpPages);

INCLUDE_DATA("asm/dh2/nonmatchings/tables", D_80095630);

INCLUDE_DATA("asm/dh2/nonmatchings/tables", gOpPageItems);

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

INCLUDE_DATA("asm/dh2/nonmatchings/tables", gMoveKinds);

INCLUDE_DATA("asm/dh2/nonmatchings/tables", gAnimSteps);

INCLUDE_DATA("asm/dh2/nonmatchings/tables", D_80095F8C);

INCLUDE_DATA("asm/dh2/nonmatchings/tables", D_80095F90);

INCLUDE_DATA("asm/dh2/nonmatchings/tables", D_80095F94);

INCLUDE_DATA("asm/dh2/nonmatchings/tables", gAnimNames);

INCLUDE_DATA("asm/dh2/nonmatchings/tables", gScriptAnims);

INCLUDE_DATA("asm/dh2/nonmatchings/tables", gAnimTurned);

INCLUDE_DATA("asm/dh2/nonmatchings/tables", gSpinKinds);

INCLUDE_DATA("asm/dh2/nonmatchings/tables", D_80096734);

INCLUDE_DATA("asm/dh2/nonmatchings/tables", D_80096738);

INCLUDE_DATA("asm/dh2/nonmatchings/tables", gBonusNames);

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

INCLUDE_DATA("asm/dh2/nonmatchings/tables", gCameraKinds);

INCLUDE_DATA("asm/dh2/nonmatchings/tables", gCameraPathFuncs);

INCLUDE_DATA("asm/dh2/nonmatchings/tables", D_800968FC);

INCLUDE_DATA("asm/dh2/nonmatchings/tables", gPathSpeeds);

INCLUDE_DATA("asm/dh2/nonmatchings/tables", D_800969D0);

INCLUDE_DATA("asm/dh2/nonmatchings/tables", gPickupNames);

INCLUDE_DATA("asm/dh2/nonmatchings/tables", gPickupInfo);

INCLUDE_DATA("asm/dh2/nonmatchings/tables", D_80096A90);

INCLUDE_DATA("asm/dh2/nonmatchings/tables", gLooks);

INCLUDE_DATA("asm/dh2/nonmatchings/tables", D_80096CB4);

INCLUDE_DATA("asm/dh2/nonmatchings/tables", D_80096CB8);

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

