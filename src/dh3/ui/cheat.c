#include "common.h"
#include "pad_masks.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "task.h"
#include "dh3/game_3B178.h"
#include "dh3/game_types.h"
#include "dh3/game.h"
#include "dh3/engine/memcard.h"
#include "dh3/engine/system.h"
#include "dh3/gfx/matrix.h"
#include "dh3/level/level_end.h"
#include "dh3/ui/text.h"

s16 randRange(s32);

u8 gCheatKeyPos = 0;

/* never read */
RECT gUnusedFullTexWindow = {0, 0, 255, 255};

/* never read */
RECT gUnusedTexWindow = {32, 0, 31, 31};

void cheatSecretLevel(void) {
    gOptions->secretLevel = gOptions->secretLevel == 0;
    if (gOptions->secretLevel) {
        gLoadedLevel = -1;
        gLevel = gStageInfo[2].level;
        removeCurrentTask();
        gEndReason = 3;
    }
}

void cheatClouds(void) {
    if (gOptions->clouds == 0) {
        createPlainTask(cloudsTask, 0);
    }
    gOptions->clouds = gOptions->clouds == 0;
}

void cheatJump(void) {
    gOptions->jumpCheat = gOptions->jumpCheat == 0;
}

void cheatSmoothFrames(void) {
    gMaxFrameStep = 1;
}

void cheatDice(void) {
    if (gOptions->dice == 0) {
        gTaskArgs[0] = 0x20;
        gTaskArgs[1] = 4;
        gTaskArgs[2] = 5;
        createPlainTask(hangingDiceInitTask, 0x20);
        gTaskArgs[0] = -0x20;
        gTaskArgs[1] = 6;
        gTaskArgs[2] = 6;
        createPlainTask(hangingDiceInitTask, 0x20);
    }
    gOptions->dice = !gOptions->dice;
}

void cheatSinkCity(void) {
    createPlainTask(sinkCityInitTask, 0x100);
}

void cheatExtraView(void) {
    gOptions->extraView = 1;
}

void cheatSkyFlyers(void) {
    gOptions->skyFlyers = gOptions->skyFlyers == 0;
}

void cheatInfiniteLives(void) {
    gOptions->infiniteLives = gOptions->infiniteLives == 0;
}

void cheatBigSprites(void) {
    gOptions->bigSprites = gOptions->bigSprites == 0;
}

void cheatRandomScale(void) {
    gViewScale[0].vx = randRange(0x2000) + 0x1000;
    gViewScale[0].vy = randRange(0x3000);
    gViewScale[0].vz = randRange(0x2000);
}

void cheatTurbos(void) {
    gTurbos = 999;
}

void cheatDebugView(void) {
    gDebugView = !gDebugView;
}

void cheatAltSprites(void) {
    gOptions->altSprites = gOptions->altSprites == 0;
}

void cheatFlatTextures(void) {
    s16 i;
    s16 u;
    s16 v;

    i = 0x2FF;
    do {
        u = (i & 7) << 5;
        v = ((i >> 3) & 7) << 5;
        gTexInfo[i].u0 = u;
        gTexInfo[i].v0 = v;
        gTexInfo[i].u1c = gTexInfo[i].u1b = gTexInfo[i].u1 = u + 1;
        gTexInfo[i].v1c = gTexInfo[i].v1b = gTexInfo[i].v1 = v;
        gTexInfo[i].u2 = u;
        gTexInfo[i].v2 = v + 1;
        gTexInfo[i].u3 = u + 1;
        gTexInfo[i].v3 = v + 1;
    } while (i--);
}

extern u8 gCheatKeyPos;
extern u8 gCheatKeys[];

void addCheatKey(u8 c) {
    gCheatKeyPos = (gCheatKeyPos + 1) % 16;
    gCheatKeys[gCheatKeyPos] = c;
}

typedef struct {
    u8 code[16];
    void (*func)(void);
} CheatCode;

extern CheatCode gCheatCodes[];

s32 readCheatKeys(void) {
    s16 pad = gPadPressed[0];
    s16 hit = 0;
    s16 i, j, k;

    if (!(gPadMasks.r2 & *(volatile u32 *)gPadHeld)) {
        return 0;
    }
    if (pad & 0xF0) {
        if (pad & gPadMasks.triangle) {
            addCheatKey('A');
        } else if (pad & gPadMasks.square) {
            addCheatKey('E');
        } else if (pad & gPadMasks.circle) {
            addCheatKey('O');
        } else if (pad & gPadMasks.cross) {
            addCheatKey('X');
        }
        hit = -1;
    }
    if (pad & 0xF000) {
        if (pad & gPadMasks.up) {
            addCheatKey('U');
        } else if (pad & gPadMasks.down) {
            addCheatKey('D');
        } else if (pad & gPadMasks.left) {
            addCheatKey('L');
        } else if (pad & gPadMasks.right) {
            addCheatKey('R');
        }
        hit = -1;
    }
    if (hit == 0) {
        return 0;
    }
    for (i = 0; ; i++) {
        k = gCheatKeyPos;
        if (gCheatCodes[i].code[0] == 0) {
            return 0;
        }
        for (j = 0; j < 16; j++) {
            if (gCheatCodes[i].code[j] == 0) {
                gCheatCodes[i].func();
                return -1;
            }
            if (gCheatCodes[i].code[j] != gCheatKeys[k]) {
                break;
            }
            k = (k - 1) % 16;
        }
    }
}

void cheatAltSprites(void);
void cheatBigSprites(void);
void cheatClouds(void);
void cheatDebugView(void);
void cheatDice(void);
void cheatExtraView(void);
void cheatFlatTextures(void);
void cheatInfiniteLives(void);
void cheatJump(void);
void cheatRandomScale(void);
void cheatSecretLevel(void);
void cheatSinkCity(void);
void cheatSkyFlyers(void);
void cheatSmoothFrames(void);
void cheatTurbos(void);

CheatCode gCheatCodes[] = {
    {"EDUR", cheatDebugView},
    {"DRAL", cheatBigSprites},
    {"ODOD", cheatExtraView},
    {"EXADDO", cheatAltSprites},
    {"DEXALER", cheatSinkCity},
    {"LLUDLLUDLLUD", cheatFlatTextures},
    {"DELLUL", cheatSmoothFrames},
    {"REDAEL", cheatSkyFlyers},
    {"LAEDRO", cheatJump},
    {"DELLOR", cheatDice},
    {"REDDO", cheatRandomScale},
    {"XXDDEEOO", cheatTurbos},
    {"RAEDRAED", cheatClouds},
    {"XXXDAER", cheatSecretLevel},
    {"REDUOL", cheatInfiniteLives},
    {{0}, NULL},
};

