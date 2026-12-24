#include "common.h"
#include "dh1/gfx/model.h"
#include "dh1/ui/cheat.h"
#include "dh1/ui/high_score.h"
#include "dh1/ui/menu.h"
#include "dh1/ui/title.h"

extern u8 gCheatKeys[];

u8 gCheatKeyPos = 0;

void setSwitch(s16 i) {
    gSwitches[i] = -1;
}

void toggleSwitch(s16 i) {
    gSwitches[i] = gSwitches[i] == 0;
}

void toggleAltAnims(void) {
    s16 *p = &gPistolAimAnim;

    if (*p == 11) {
        *p = 0x2E;
        gPistolStandAnim = 0x29;
    } else {
        *p = 11;
        gPistolStandAnim = 0;
    }
}

void nextVoicePitch(void) {
    s16 *p = &gCheatVoicePitch;

    if (*p == 0) {
        *p = 0x400;
    } else if (*p == 0x400) {
        *p = -0x180;
    } else {
        *p = 0;
    }
}

void nextCheatWeapon(void) {
    s16 *p = &gCheatWeapon;
    s16 v = ++*p;

    if (v >= 7) {
        *p = 1;
    } else if (v == 1) {
        *p = 2;
    }
}

void clearCheatKeys(void) {
    s16 i;

    for (i = 0; i < 16; i++) {
        gCheatKeys[i] = 0;
    }
    gCheatKeyPos = 0;
}

void addCheatKey(u8 c) {
    gCheatKeyPos = (gCheatKeyPos + 1) % 16;
    gCheatKeys[gCheatKeyPos] = c;
}

s32 readCheatKeys(void) {
    s16 pad = gPadPressed[0];
    s16 hit = 0;
    s16 i, j, k;

    if (!(gPadMapped[0] & 2)) {
        return 0;
    }
    if (pad & 0xF0) {
        if (pad & 0x10) {
            addCheatKey('A');
        } else if (pad & 0x80) {
            addCheatKey('E');
        } else if (pad & 0x20) {
            addCheatKey('O');
        } else if (pad & 0x40) {
            addCheatKey('X');
        }
        hit = -1;
    }
    if (pad & 0xF000) {
        if (pad & 0x1000) {
            addCheatKey('U');
        } else if (pad & 0x4000) {
            addCheatKey('D');
        } else if (pad & 0x8000) {
            addCheatKey('L');
        } else if (pad & 0x2000) {
            addCheatKey('R');
        }
        hit = -1;
    }
    if (hit == 0) {
        return 0;
    }
    i = 0;
    while (1) {
        k = gCheatKeyPos;
        if (gCheatCodes[i].code[0] == 0) {
            return 0;
        }
        for (j = 0; j < 16; j++) {
            if (gCheatCodes[i].code[j] == 0) {
                gCheatCodes[i].func(gCheatCodes[i].arg);
                return -1;
            }
            if (gCheatCodes[i].code[j] != gCheatKeys[k]) {
                break;
            }
            k = (k - 1) % 16;
        }
        i++;
    }
}
