#include "common.h"
#include "task.h"
#include "dh3/game_types.h"
#include "dh3/game.h"
#include "dh3/engine/system.h"
#include "dh3/game_6DE04.h"

extern char *func_80077DC8(char *);
extern s16 func_800758C0(s32 x, s32 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);

INCLUDE_RODATA("asm/dh3/nonmatchings/game_6DE04", D_80086F34);

extern s32 D_800B6274;

void func_8006DE04(s32 n) {
    D_800B6274 = 0x1000;
    D_800B5EDC += n;
}

void func_8006DE2C(s32 delta) {
    delta += D_800B5CD0;
    if (delta < 0) {
        D_800B5CD0 = 0;
    } else {
        D_800B5CD0 = delta;
    }
}

extern u8 D_800B63FC;
extern u8 D_800B63FD;
extern u8 D_800B63FE;
extern s32 D_800B6228;
extern s16 D_800B6254[];
extern u16 D_800972F4;
extern u16 D_800972F6;
extern u16 D_800972F8;
extern u16 D_800972FA;
extern u16 D_800972FC;
extern u8 D_800B56DC[];
extern s32 func_8002881C(s32 value, s32 target, s32 step);
extern void func_80076270(short x, short y, unsigned int value, int d, int a, u8 *b, u8 *c, short len);

void func_8006DE64(void) {
    u8 dark[4];
    s32 step;

    dark[0] = D_800B63FC >> 1;
    dark[1] = D_800B63FD >> 1;
    dark[2] = D_800B63FE >> 1;
    if (D_800B5D0C != 5) {
        if (D_800972FC & *(volatile s32 *)&D_800B6228) {
            if (D_800972FA & *(volatile s32 *)&D_800B6228) {
                if (D_800B6254[0] < 0xED8) {
                    D_800B6254[0] += 0x80;
                }
            }
            if (D_800972F8 & *(volatile s32 *)&D_800B6228) {
                if (D_800B6254[0] > 0x320) {
                    D_800B6254[0] -= 0x80;
                }
            }
            if (D_800972F4 & *(volatile s32 *)&D_800B6228) {
                if (D_800B6254[1] < 0xC80) {
                    D_800B6254[1] += 0x80;
                }
            }
            if (D_800972F6 & *(volatile s32 *)&D_800B6228) {
                if (D_800B6254[1] > 0x320) {
                    D_800B6254[1] -= 0x80;
                }
            }
        }
        func_80076270(0xA0, (D_800B6254[1] * 5 >> 9) + 10, D_800B5CD0, D_800B6254[0], D_800B6254[1], D_800B56D0, D_800B56DC, 10);
        func_80076270(0xA0, (D_800B6254[1] * 5 >> 9) + 13, D_800B5CD0, D_800B6254[0], D_800B6254[1], dark, dark, 10);
        if (D_800B5EDC != 0) {
            step = D_800B5EDC / 2;
            if (step == 0) {
                step = D_800B5EDC > 0 ? 1 : -1;
            }
            D_800B6274 = func_8002881C(D_800B6274, 0, 200);
            if (step + D_800B5CD0 < 0) {
                D_800B5CD0 = 0;
            } else {
                D_800B5CD0 = step + D_800B5CD0;
            }
            D_800B5EDC -= step;
        }
    }
}

extern u16 D_8009730C;
extern char D_80086F34[];
extern char D_80091A84[];
extern char D_80091A90[];

extern char *func_80077D64(char *s);

void func_8006E128(void) {
    struct Task *t = D_800B604C;
    s16 y = 100;

    if (t->args[0]++ > 0x32 || (D_8009730C & ((volatile s32 *)D_800B64FC)[0]) || D_800B5D0C == 5) {
        func_800728A4();
        return;
    }
    if (D_800B613C == 7) {
        return;
    }
    if (D_800B66DC == 5) {
        y = 140;
    }
    if (D_800B61A4->unk2 != 0) {
        func_800758C0(0xA0, y, D_80086F34, 0x800, 0x400, D_800B56D8, D_800B56E4);
    } else {
    
        if (D_800B5F4C >= 2) {
            func_80077D64(func_80077DC8(D_80091A90))[0] = D_800B5F4C + '0';
            func_800758C0(0xA0, y, func_80077DC8(D_80091A90), 0x800, 0x400, D_800B56D8, D_800B56E4);
        } else {
            func_800758C0(0xA0, y, func_80077DC8(D_80091A84), 0x800, 0x400, D_800B56D8, D_800B56E4);
        }
    }
}

void func_8006E128(void);

void func_8006E2C4(void) {
    D_800B5EFC[0] = 0;
    func_80072374(func_8006E128, 4);
}
