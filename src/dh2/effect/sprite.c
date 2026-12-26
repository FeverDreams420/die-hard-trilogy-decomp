#include "common.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "dh2/dh2.h"
#include "dh2/game_types.h"
#include "dh2/game.h"
#include "dh2/texture.h"
#include "dh2/engine/sound.h"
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

void func_8006B2C4(void) {
    Unk8006B800 *d = (Unk8006B800 *)D_800B6DE0->vals;
    SVECTOR unused;
    s16 center[2];
    SVECTOR v;
    s16 sxy[2];
    POLY_FT4 *p;
    Unk8015EB78 *tex;
    s32 z;
    s32 s;
    s32 c;
    s32 dx;
    s32 dz;
    s16 a;
    s16 r;
    s16 turn;
    s16 done = -1;
    s16 i;

    if ((u8 *)D_800B7140 - D_800B70A8 > 0xD61F) {
        goto kill;
    }
    PushMatrix();
    i = 11;
    SetRotMatrix(&D_80169F78);
    SetTransMatrix(&D_80169F78);
    p = (POLY_FT4 *)D_800B7140;
    d->pos.vy += d->unk164;
    RotTransPers(&d->pos, (s32 *)center, &D_800B6A90, &D_800B7198);
    do {
        if (d->unkB4[i] > 0) {
            d->unkB4[i] -= 4;
            r = d->unkCC[i] += d->unk162;
            a = d->unk9C[i];
            v.vx = d->pos.vx + ((D_800982E4[a] * r) >> 12);
            v.vz = d->pos.vz + ((D_800982E4[(a + 0x400) & 0xFFF] * r) >> 12);
            v.vy = d->pos.vy;
            D_800B6F30 = RotTransPers(&v, (s32 *)sxy, &D_800B6A90, &D_800B7198) - 0x80;
            z = D_800B6F30;
            if (z < 0x400) {
                z = 0x400;
            }
            if (!(D_800B7198 & ~0x1FFF) && D_800B6F30 >= 0x20 && D_800B6F30 <= 0x1770 && sxy[1] >= -100 && sxy[1] <= 300 && sxy[0] >= -160 && sxy[0] <= 480) {
                turn = (sxy[0] - center[0]) << 4;
                if (turn > 0x80) {
                    turn = 0x80;
                } else if (turn < -0x80) {
                    turn = -0x80;
                }
                d->unk12C[i] += turn;
                d->unk6C[i] += d->unk114[i];
                s = (D_800982E4[d->unk12C[i] & 0xFFF] * d->unk6C[i]) >> 12;
                c = (D_800982E4[(d->unk12C[i] + 0x400) & 0xFFF] * d->unk6C[i]) >> 12;
                dx = s * D_800B71C0 / z;
                dz = c * D_800B71C0 / z;
                p->y0 = sxy[1] + dx / 3;
                p->y1 = sxy[1] + dz / 3;
                p->y2 = sxy[1] - dz / 3;
                p->y3 = sxy[1] - dx / 3;
                p->x0 = sxy[0] - dz * 2;
                p->x1 = sxy[0] + dx * 2;
                p->x2 = sxy[0] - dx * 2;
                p->x3 = sxy[0] + dz * 2;
                tex = &D_8015EB78[d->unk15C];
                *(u32 *)&p->u0 = *(u32 *)&tex->u0;
                *(u32 *)&p->u1 = ((u32 *)tex)[9];
                *(u16 *)&p->u2 = *(u16 *)&tex->u2;
                *(u16 *)&p->u3 = *(u16 *)&tex->u3;
                done = 0;
                SetPolyFT4(p);
                SetShadeTex(p, 1);
                SetSemiTrans(p, 1);
                SetShadeTex(p, 0);
                turn = d->unkB4[i];
                p->r0 = turn;
                p->g0 = turn;
                p->b0 = turn;
                AddPrim(D_800B7018 + (D_800B6F30 >> 3), p++);
            }
        }
    } while (i--);
    D_800B7140 = p;
    PopMatrix();
    if (done) {
    kill:
        func_8007345C();
    }
}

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
