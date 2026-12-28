#include "common.h"
#include "pad_masks.h"
#include "dh2/game_types.h"
#include "dh2/game.h"
#include "dh2/ui/text.h"

extern u8 gCheatKeys[];

u8 gCheatKeyPos = 0;

void cheatAltHeads(void) {
    gOptions->altHeads = gOptions->altHeads == 0;
}

void cheatDebugMode(void) {
    gOptions->debugMode ^= 1;
}

void cheatInfiniteHealth(void) {
    gOptions->infiniteHealth ^= 1;
}

void cheatRandomSizes(void) {
    gOptions->randomSizes = gOptions->randomSizes == 0;
}

void cheatAltBodies(void) {
    gOptions->altBodies = gOptions->altBodies == 0;
}

void cheatFullAmmo(void) {
    gRockets = 99;
    gGrenades = 99;
}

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

    if (!(*(volatile s32 *)&gPadHeld & 2)) {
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

void cheatAltBodies(void);
void cheatAltHeads(void);
void cheatDebugMode(void);
void cheatFullAmmo(void);
void cheatInfiniteHealth(void);
void cheatRandomSizes(void);

CheatCode gCheatCodes[] = {
    {"EDUR", cheatDebugMode},
    {"ERAD", cheatInfiniteHealth},
    {"DRAL", cheatRandomSizes},
    {"DAED", cheatAltBodies},
    {"DAOLER", cheatFullAmmo},
    {"EXEDDO", cheatAltHeads},
    {{0}, NULL},
};

