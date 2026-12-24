#include "common.h"
#include "dh2/game_types.h"
#include "dh2/game.h"
#include "dh2/ui/text.h"

extern u8 D_800BD984[];

u8 D_800B6768 = 0;

void func_8006AF40(void) {
    D_800B6F00->unk10 = D_800B6F00->unk10 == 0;
}

void func_8006AF60(void) {
    D_800B6F00->unk0 ^= 1;
}

void func_8006AF80(void) {
    D_800B6F00->unk2 ^= 1;
}

void func_8006AFA0(void) {
    D_800B6F00->unkC = D_800B6F00->unkC == 0;
}

void func_8006AFC0(void) {
    D_800B6F00->unkE = D_800B6F00->unkE == 0;
}

void func_8006AFE0(void) {
    D_800B6CC0 = 99;
    D_800B6E58 = 99;
}

void func_8006AFFC(u8 c) {
    D_800B6768 = (D_800B6768 + 1) % 16;
    D_800BD984[D_800B6768] = c;
}

typedef struct {
    u8 code[16];
    void (*func)(void);
} Unk800974B4;

extern Unk800974B4 D_800974B4[];

s32 func_8006B040(void) {
    s16 pad = D_800B6FE8[0];
    s16 hit = 0;
    s16 i, j, k;

    if (!(*(volatile s32 *)&D_800B6D60 & 2)) {
        return 0;
    }
    if (pad & 0xF0) {
        if (pad & D_8009B46C) {
            func_8006AFFC('A');
        } else if (pad & D_8009B472) {
            func_8006AFFC('E');
        } else if (pad & D_8009B46E) {
            func_8006AFFC('O');
        } else if (pad & D_8009B470) {
            func_8006AFFC('X');
        }
        hit = -1;
    }
    if (pad & 0xF000) {
        if (pad & D_8009B464) {
            func_8006AFFC('U');
        } else if (pad & D_8009B466) {
            func_8006AFFC('D');
        } else if (pad & D_8009B468[0]) {
            func_8006AFFC('L');
        } else if (pad & D_8009B46A) {
            func_8006AFFC('R');
        }
        hit = -1;
    }
    if (hit == 0) {
        return 0;
    }
    for (i = 0; ; i++) {
        k = D_800B6768;
        if (D_800974B4[i].code[0] == 0) {
            return 0;
        }
        for (j = 0; j < 16; j++) {
            if (D_800974B4[i].code[j] == 0) {
                D_800974B4[i].func();
                return -1;
            }
            if (D_800974B4[i].code[j] != D_800BD984[k]) {
                break;
            }
            k = (k - 1) % 16;
        }
    }
}

INCLUDE_DATA("asm/dh2/nonmatchings/ui/cheat", D_800974B4);

INCLUDE_DATA("asm/dh2/nonmatchings/ui/cheat", D_800974C4);
