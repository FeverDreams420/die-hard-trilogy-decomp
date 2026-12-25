#include "common.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "dh2/dh2.h"
#include "dh2/game_types.h"
#include "dh2/game.h"
#include "dh2/texture.h"
#include "dh2/engine/system.h"
#include "dh2/ui/results.h"

extern Unk8003BA6C_Task *func_8007307C(void (*fn)(), s16 flags, s16 size);

typedef struct {
    u8 pad0[0x60];
    SVECTOR pos;
    u8 pad68[4];
    s32 unk6C[12];
    s16 unk9C[12];
    s16 unkB4[12];
    s16 unkCC[12];
    s16 unkE4[12];
    s16 unkFC[12];
    s16 unk114[12];
    s16 unk12C[12];
    s16 unk144[12];
    s16 unk15C;
    s16 unk15E;
    s16 unk160;
    s16 unk162;
    s16 unk164;
} Unk8006B800;

INCLUDE_ASM("asm/dh2/nonmatchings/effect/sprite", func_8006B2C4);

void func_8006B2C4(void);

void func_8006B800(SVECTOR *pos) {
    Unk8003BA6C_Task *t = func_8007307C(func_8006B2C4, 3, 0x168);
    Unk8006B800 *d;
    s16 i;
    s16 r;
    s32 j;
    s32 x;

    if (t != NULL) {
        d = (Unk8006B800 *)t->data;
        d->pos.vx = pos->vx;
        d->pos.vy = pos->vy;
        d->pos.vz = pos->vz;
        i = 11;
        do {
            r = func_800754C8(0x1000);
            x = func_80072734(0x32, 0x32, r);
            j = i;
            d->unk6C[j] = x;
            d->unk114[j] = func_80072734(2, 2, r);
            d->unkFC[j] = func_80072734(6, 10, r);
            d->unk9C[j] = j * 341;
            d->unkCC[j] = 0xF0;
            d->unkB4[j] = 0x80;
            d->unk12C[j] = func_800754C8(0x1000);
            d->unk144[j] = func_800754C8(10) + 10;
            d->unk15C = 9;
            d->unk162 = 0x1E;
            d->unk164 = 2;
        } while (i--);
    }
}

void func_8006B95C(SVECTOR *pos) {
    Unk8003BA6C_Task *t = func_8007307C(func_8006B2C4, 3, 0x168);
    Unk8006B800 *d;
    s16 i;
    s16 r;
    s32 j;
    s32 x;

    if (t != NULL) {
        d = (Unk8006B800 *)t->data;
        func_800658EC(0x3E);
        d->pos.vx = pos->vx;
        d->pos.vy = pos->vy;
        d->pos.vz = pos->vz;
        i = 11;
        do {
            r = func_800754C8(0x1000);
            x = func_80072734(6, 8, r);
            j = i;
            d->unk114[j] = x;
            d->unk164 = 6;
            d->unk6C[j] = func_80072734(0x28, 0x28, r);
            d->unkFC[j] = func_80072734(0xF, 0x1E, r);
            d->unk9C[j] = j * 341;
            d->unkCC[j] = 0xF0;
            d->unkB4[j] = 0x80;
            d->unk12C[j] = func_800754C8(0x1000);
            d->unk144[j] = func_800754C8(10) + 10;
            d->unk15C = 7;
            d->unk162 = 0x28;
        } while (i--);
    }
}
