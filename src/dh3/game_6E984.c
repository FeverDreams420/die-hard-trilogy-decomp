#include "common.h"
#include "psyq/libgpu.h"
#include "task.h"
#include "dh3/game_types.h"
#include "dh3/game.h"
#include "dh3/engine/system.h"
#include "dh3/game_4C828.h"
#include "dh3/game_53BB8.h"
#include "dh3/game_6E984.h"
#include "dh3/level/level_setup.h"
#include "dh3/ui/results.h"
#include "dh3/ui/text.h"

void func_8001F86C(void);
s32 func_80074910(s32);
extern char *func_80077DC8(char *);
extern void func_800758C0(s32 x, s32 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);
void func_80072A40(s16 mask);

void func_8006E984(void) {
    D_800B6454 = 0;
    D_800B5E84 = 0;
    D_800B62A4 = 0;
    func_80072A40(0x20);
    func_800555EC();
    func_80068C70();
    func_8004E1E4();
    func_80050DFC();
    func_800221C8();
    func_8001F86C();
}

INCLUDE_ASM("asm/dh3/nonmatchings/game_6E984", func_8006E9EC);

void func_8006EC34(s16 shade) {
    TILE *t = D_800B63AC;
    POLY_FT3 *f;

    if (shade > 255) {
        shade = 255;
    }
    if (shade < 0) {
        shade = 0;
    }
    t->x0 = 0;
    t->y0 = 0;
    t->w = 320;
    t->h = D_800B645C;
    SetTile(t);
    SetSemiTrans(t, 1);
    SetShadeTex(t, 0);
    t->r0 = shade;
    t->g0 = shade;
    t->b0 = shade;
    AddPrim(D_800B62CC + 4, t++);
    f = (POLY_FT3 *)t;
    SetPolyFT3(f);
    f->y0 = 0;
    f->y1 = 0;
    f->y2 = 0;
    f->tpage = D_8018CDD4[0].tpage1;
    AddPrim(D_800B62CC + 4, f);
    D_800B63AC = f + 1;
}

typedef struct {
    u8 pad0[0xF8];
    s16 unkF8;
} Unk8006ED28;

void func_8006EC34(s16);

void func_8006ED28(void) {
    Unk8006ED28 *obj = (Unk8006ED28 *)D_800B604C->vals;

    D_800B5DD4 = 0;
    func_8006EC34(obj->unkF8);
    obj->unkF8 -= 8;
    if (obj->unkF8 < 0) {
        func_800728A4();
    }
}

INCLUDE_ASM("asm/dh3/nonmatchings/game_6E984", func_8006ED8C);

typedef struct {
    u8 pad0[0xAA];
    u8 unkAA[10];
    s16 unkB4[10];
    s16 unkC8[10];
    s16 unkDC[10];
    s16 unkF0;
    s16 unkF2;
    s16 unkF4;
    s16 unkF6;
    s16 unkF8;
    s16 unkFA;
    s16 unkFC;
} Unk8006F7DC;

void func_8006ED8C(void);

s16 func_8006F7DC(s32 a, s32 b, s32 c) {
    struct Task *t = func_80072374(func_8006ED8C, 0xFE);
    Unk8006F7DC *p;
    s16 i;
    s16 r;
    s16 v;

    if (t == NULL) {
        return 0;
    }
    t->flags = 3;
    p = (Unk8006F7DC *)t->vals;
    p->unkF0 = b;
    p->unkF2 = 0;
    p->unkF4 = a;
    p->unkF6 = c;
    p->unkFA = func_80074910(0x1000);
    p->unkFC = func_80074910(0x10) - 8;
    i = 9;
    do {
        p->unkAA[i] = func_80074910(0x10);
        p->unkB4[i] = i * 160 - 800;
        r = func_80074910(0x50);
        v = p->unkB4[i] - 40;
        r += v;
        p->unkB4[i] = r;
        p->unkC8[i] = func_80074910(0x1000);
        p->unkDC[i] = func_80074910(0x200) + 100;
    } while (i--);
    return -1;
}

extern s16 D_800B6304;

void func_8006F8FC(char *text) {
    if (D_800B571A != 0) {
        func_800758C0(160, D_800B6304, text, 0x400, 0x200, D_800B56D0, D_800B56D8);
        D_800B6304 += 20;
    }
}

void func_8006F970(s32 value) {
    if (D_800B571A != 0) {
        func_8007633C(160, D_800B6304, value, 0x400, 0x200, D_800B56D0, D_800B56D8);
        D_800B6304 += 20;
    }
}

void func_8006F9E4(void) {
}

extern s16 D_800B5F44;

void func_8006F9EC(void) {
    D_800B5F44 = 270;
}

extern char D_80091A48[];
extern char D_80091A70[];
extern u8 D_800B56E0[];

void func_8006FA00(void) {
    if (--D_800B5F44 < 0) {
        func_800231A8();
        D_800B5F44 = func_80074910(90) + 60;
    }
    if (D_800B5F64 & 0x100) {
        D_800B5A7C = 0;
        func_800758C0(0xA0, 0x78, func_80077DC8(D_80091A48), 0x600, 0x5E8, D_800B56E0, D_800B56E4);
    } else {
        D_800B5A7C = 0;
        func_800758C0(0xA0, 0x5A, func_80077DC8(D_80091A3C), 0x400, 0x200, D_800B56E4, D_800B56E0);
        D_800B5A7C = 0;
        func_800758C0(0xA0, 0x78, func_80077DC8(D_80091A5C), 0x600, 0x5E8, D_800B56E0, D_800B56E4);
    }
    D_800B6224[0] |= D_8009730A;
    if (D_800B5F64 & 0x10) {
        func_800758C0(0xA0, 0xD3, func_80077DC8(D_80091A70), 0x400, 0x200, D_800B56D8, D_800B56D0);
    }
}
