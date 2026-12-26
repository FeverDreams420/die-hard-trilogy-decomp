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

s16 func_80074910(s32);

u8 D_800B5A0C = 0;

INCLUDE_SDATA("asm/dh3/nonmatchings/ui/cheat", D_800B5A10);

extern s16 D_800936DC;

void func_8006E2F4(void) {
    D_800B61A4->unk1A = D_800B61A4->unk1A == 0;
    if (D_800B61A4->unk1A) {
        D_800B66DC = -1;
        D_800B6504 = D_800936DC;
        func_800728A4();
        D_800B6554 = 3;
    }
}

void func_8006E358(void) {
    if (D_800B61A4->unk18 == 0) {
        func_80072374(func_8003C214, 0);
    }
    D_800B61A4->unk18 = D_800B61A4->unk18 == 0;
}

void func_8006E3B0(void) {
    D_800B61A4->unk14 = D_800B61A4->unk14 == 0;
}

void func_8006E3D0(void) {
    D_800B5FFC = 1;
}

void func_8006E3E4(void) {
    if (D_800B61A4->unk16 == 0) {
        D_800B5EFC[0] = 0x20;
        D_800B5EFC[1] = 4;
        D_800B5EFC[2] = 5;
        func_80072374(func_80071A98, 0x20);
        D_800B5EFC[0] = -0x20;
        D_800B5EFC[1] = 6;
        D_800B5EFC[2] = 6;
        func_80072374(func_80071A98, 0x20);
    }
    D_800B61A4->unk16 = !D_800B61A4->unk16;
}

void func_8006E494(void) {
    func_80072374(func_8002CF80, 0x100);
}

void func_8006E4BC(void) {
    D_800B61A4->unkC = 1;
}

void func_8006E4D0(void) {
    D_800B61A4->unk12 = D_800B61A4->unk12 == 0;
}

void func_8006E4F0(void) {
    D_800B61A4->unk2 = D_800B61A4->unk2 == 0;
}

void func_8006E510(void) {
    D_800B61A4->unkA = D_800B61A4->unkA == 0;
}

void func_8006E530(void) {
    D_80091DE4[0].vx = func_80074910(0x2000) + 0x1000;
    D_80091DE4[0].vy = func_80074910(0x3000);
    D_80091DE4[0].vz = func_80074910(0x2000);
}

void func_8006E57C(void) {
    D_800B61AC = 999;
}

void func_8006E590(void) {
    D_800B571A = !D_800B571A;
}

void func_8006E5B0(void) {
    D_800B61A4->unkE = D_800B61A4->unkE == 0;
}

void func_8006E5D0(void) {
    s16 i;
    s16 u;
    s16 v;

    i = 0x2FF;
    do {
        u = (i & 7) << 5;
        v = ((i >> 3) & 7) << 5;
        D_8018CDD4[i].u0 = u;
        D_8018CDD4[i].v0 = v;
        D_8018CDD4[i].u1c = D_8018CDD4[i].u1b = D_8018CDD4[i].u1 = u + 1;
        D_8018CDD4[i].v1c = D_8018CDD4[i].v1b = D_8018CDD4[i].v1 = v;
        D_8018CDD4[i].u2 = u;
        D_8018CDD4[i].v2 = v + 1;
        D_8018CDD4[i].u3 = u + 1;
        D_8018CDD4[i].v3 = v + 1;
    } while (i--);
}

extern u8 D_800B5A0C;
extern u8 D_800BA1F8[];

void func_8006E6B4(u8 c) {
    D_800B5A0C = (D_800B5A0C + 1) % 16;
    D_800BA1F8[D_800B5A0C] = c;
}

typedef struct {
    u8 code[16];
    void (*func)(void);
} Unk80093A14;

extern Unk80093A14 D_80093A14[];
extern u16 D_800972F6;

s32 func_8006E6F8(void) {
    s16 pad = D_800B6284[0];
    s16 hit = 0;
    s16 i, j, k;

    if (!(D_80097306 & *(volatile u32 *)D_800B5FC4)) {
        return 0;
    }
    if (pad & 0xF0) {
        if (pad & D_800972FC) {
            func_8006E6B4('A');
        } else if (pad & D_80097302) {
            func_8006E6B4('E');
        } else if (pad & D_800972FE) {
            func_8006E6B4('O');
        } else if (pad & D_80097300) {
            func_8006E6B4('X');
        }
        hit = -1;
    }
    if (pad & 0xF000) {
        if (pad & D_800972F4[0]) {
            func_8006E6B4('U');
        } else if (pad & D_800972F6) {
            func_8006E6B4('D');
        } else if (pad & D_800972F8) {
            func_8006E6B4('L');
        } else if (pad & D_800972FA) {
            func_8006E6B4('R');
        }
        hit = -1;
    }
    if (hit == 0) {
        return 0;
    }
    for (i = 0; ; i++) {
        k = D_800B5A0C;
        if (D_80093A14[i].code[0] == 0) {
            return 0;
        }
        for (j = 0; j < 16; j++) {
            if (D_80093A14[i].code[j] == 0) {
                D_80093A14[i].func();
                return -1;
            }
            if (D_80093A14[i].code[j] != D_800BA1F8[k]) {
                break;
            }
            k = (k - 1) % 16;
        }
    }
}

INCLUDE_DATA("asm/dh3/nonmatchings/ui/cheat", D_80093A14);

INCLUDE_DATA("asm/dh3/nonmatchings/ui/cheat", D_80093A24);
