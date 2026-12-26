#include "common.h"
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

INCLUDE_SDATA("asm/dh3/nonmatchings/ui/cheat", D_800B5A10);

extern s16 D_800936DC;

void func_8006E2F4(void) {
    gOptions->unk1A = gOptions->unk1A == 0;
    if (gOptions->unk1A) {
        D_800B66DC = -1;
        D_800B6504 = D_800936DC;
        removeCurrentTask();
        gEndReason = 3;
    }
}

void func_8006E358(void) {
    if (gOptions->unk18 == 0) {
        func_80072374(func_8003C214, 0);
    }
    gOptions->unk18 = gOptions->unk18 == 0;
}

void func_8006E3B0(void) {
    gOptions->unk14 = gOptions->unk14 == 0;
}

void func_8006E3D0(void) {
    D_800B5FFC = 1;
}

void func_8006E3E4(void) {
    if (gOptions->unk16 == 0) {
        gTaskArgs[0] = 0x20;
        gTaskArgs[1] = 4;
        gTaskArgs[2] = 5;
        func_80072374(func_80071A98, 0x20);
        gTaskArgs[0] = -0x20;
        gTaskArgs[1] = 6;
        gTaskArgs[2] = 6;
        func_80072374(func_80071A98, 0x20);
    }
    gOptions->unk16 = !gOptions->unk16;
}

void func_8006E494(void) {
    func_80072374(func_8002CF80, 0x100);
}

void func_8006E4BC(void) {
    gOptions->unkC = 1;
}

void func_8006E4D0(void) {
    gOptions->unk12 = gOptions->unk12 == 0;
}

void func_8006E4F0(void) {
    gOptions->unk2 = gOptions->unk2 == 0;
}

void func_8006E510(void) {
    gOptions->unkA = gOptions->unkA == 0;
}

void func_8006E530(void) {
    D_80091DE4[0].vx = randRange(0x2000) + 0x1000;
    D_80091DE4[0].vy = randRange(0x3000);
    D_80091DE4[0].vz = randRange(0x2000);
}

void func_8006E57C(void) {
    D_800B61AC = 999;
}

void func_8006E590(void) {
    D_800B571A = !D_800B571A;
}

void func_8006E5B0(void) {
    gOptions->unkE = gOptions->unkE == 0;
}

void func_8006E5D0(void) {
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
} Unk80093A14;

extern Unk80093A14 gCheatCodes[];
extern u16 D_800972F6;

s32 readCheatKeys(void) {
    s16 pad = gPadPressed[0];
    s16 hit = 0;
    s16 i, j, k;

    if (!(D_80097306 & *(volatile u32 *)D_800B5FC4)) {
        return 0;
    }
    if (pad & 0xF0) {
        if (pad & D_800972FC) {
            addCheatKey('A');
        } else if (pad & D_80097302) {
            addCheatKey('E');
        } else if (pad & D_800972FE) {
            addCheatKey('O');
        } else if (pad & D_80097300) {
            addCheatKey('X');
        }
        hit = -1;
    }
    if (pad & 0xF000) {
        if (pad & D_800972F4[0]) {
            addCheatKey('U');
        } else if (pad & D_800972F6) {
            addCheatKey('D');
        } else if (pad & D_800972F8) {
            addCheatKey('L');
        } else if (pad & D_800972FA) {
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

INCLUDE_DATA("asm/dh3/nonmatchings/ui/cheat", gCheatCodes);

INCLUDE_DATA("asm/dh3/nonmatchings/ui/cheat", D_80093A24);
