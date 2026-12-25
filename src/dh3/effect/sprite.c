#include "common.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "task.h"
#include "dh3/game.h"
#include "dh3/effect/sprite.h"
#include "dh3/engine/system.h"

s32 func_80074910(s32);
void func_8006B170();

typedef struct {
    u8 pad0[0x80];
    s32 unk80;
    s32 unk84;
    s32 unk88;
    u8 pad8C[8];
    s32 unk94[16];
    s16 unkD4[16];
    s16 unkF4[16];
    s16 unk114[16];
    s16 unk134[16];
    s16 unk154[16];
    s16 unk174[16];
    s16 unk194[16];
    s16 unk1B4[16];
    s16 unk1D4;
    s16 unk1D6;
    s16 unk1D8;
    s16 unk1DA;
    s16 unk1DC;
} Unk8006B170;

extern s16 D_800B66F4;
extern SVECTOR D_800B5A74;

typedef struct {
    u32 uv0;
    u32 uv1;
    u16 uv2;
    u16 uv3;
    u32 uv1b;
    u32 uv1c;
    u8 pad14[0x14];
} TexWords;

void func_8006AB3C(void) {
    Unk8006B170 *d = (Unk8006B170 *)D_800B604C->vals;
    SVECTOR unused;
    s16 center[2];
    SVECTOR v;
    s16 sxy[2];
    POLY_FT4 *p;
    TexWords *tex;
    s32 s;
    s32 c;
    s32 dx;
    s32 dz;
    s16 a;
    s16 r;
    s16 turn;
    s16 done = -1;
    s16 i;

    if (D_800B613C == 7) {
        return;
    }
    if ((u32)((u8 *)D_800B63AC - (u8 *)D_800B6334) > 0xD57F) {
        func_800728A4();
        return;
    }
    PushMatrix();
    D_800B6574.vx = d->unk80 - D_801981F4.vx;
    D_800B6574.vy = d->unk84 - D_801981F4.vy;
    D_800B6574.vz = d->unk88 - D_801981F4.vz;
    if (D_800B605C < d->unk114[0] + 300) {
        D_801FA648.vx = d->unk80;
        D_801FA648.vy = d->unk84;
        D_801FA648.vz = d->unk88;
        D_800B66F4 = 2;
        D_800B605C = d->unk114[0] + 300;
    }
    ApplyMatrix(&D_801981D4, &D_800B6574, &D_801CA274);
    SetRotMatrix(&D_801981D4);
    func_80084978(&D_801FA428, &D_801CA274);
    SetTransMatrix(&D_801FA428);
    p = (POLY_FT4 *)D_800B63AC;
    d->unk84 += d->unk1DC;
    RotTransPers(&D_800B5A74, (s32 *)center, &D_800B5CFC, &D_800B642C);
    if (D_800B642C & ~0x1FFF) {
        D_800B605C = 0;
        PopMatrix();
        func_800728A4();
        return;
    }
    i = 16;
    while (i--) {
        d->unkF4[i] -= D_800B56A2;
        if (d->unkF4[i] > 0) {
            a = d->unkD4[i];
            r = d->unk114[i];
            v.vx = (D_80094174[a] * r) >> 12;
            v.vz = (D_80094174[(a + 0x400) & 0xFFF] * r) >> 12;
            v.vy = 0;
            D_800B61CC = RotTransPers(&v, (s32 *)sxy, &D_800B5CFC, &D_800B642C);
            d->unk114[i] += d->unk1DA * D_800B56A2;
            d->unk94[i] += d->unk174[i] * D_800B56A2;
            done = 0;
            if (!(D_800B642C & ~0x1FFF) && D_800B61CC >= 0x40 && D_800B61CC <= 0x1770) {
                turn = (sxy[0] - center[0]) << 4;
                if (turn > 0x40) {
                    turn = 0x40;
                } else if (turn < -0x40) {
                    turn = -0x40;
                }
                d->unk194[i] += turn * D_800B56A2;
                s = (D_80094174[d->unk194[i] & 0xFFF] * d->unk94[i]) >> 12;
                c = (D_80094174[(d->unk194[i] + 0x400) & 0xFFF] * d->unk94[i]) >> 12;
                dx = s * D_800B644C / D_800B61CC;
                dz = c * D_800B644C / D_800B61CC;
                p->y0 = sxy[1] + dx;
                p->y1 = sxy[1] + dz;
                p->y2 = sxy[1] - dz;
                p->y3 = sxy[1] - dx;
                p->x0 = sxy[0] - dz * 2;
                p->x1 = sxy[0] + dx * 2;
                p->x2 = sxy[0] - dx * 2;
                p->x3 = sxy[0] + dz * 2;
                tex = &((TexWords *)D_8018CDD4)[d->unk1D4];
                *(u32 *)&p->u0 = tex->uv0;
                *(u32 *)&p->u1 = tex->uv1c;
                *(u16 *)&p->u2 = tex->uv2;
                *(u16 *)&p->u3 = tex->uv3;
                SetPolyFT4(p);
                SetShadeTex(p, 1);
                SetSemiTrans(p, 1);
                SetShadeTex(p, 0);
                turn = d->unkF4[i];
                p->r0 = turn;
                p->g0 = turn;
                p->b0 = turn;
                AddPrim(D_800B62CC + (D_800B61CC >> 3), p++);
            }
        }
    }
    D_800B63AC = p;
    PopMatrix();
    if (done) {
        func_800728A4();
        D_800B605C = 0;
    }
}

void func_8006AB3C();

void func_8006B170(SVECTOR *pos) {
    struct Task *t = func_80072768(D_801F80B0[0], func_8006AB3C, 0x1E0);
    Unk8006B170 *d;
    s16 i;
    s16 r;
    s32 j;
    s32 x;

    if (t != NULL) {
        t->flags = 3;
        d = (Unk8006B170 *)t->vals;
        d->unk80 = pos->vx;
        d->unk84 = pos->vy;
        d->unk88 = pos->vz;
        i = 15;
        do {
            r = func_80074910(0x1000);
            x = func_80071B7C(0x32, 0x32, r);
            j = i;
            d->unk94[j] = x;
            d->unk174[j] = 1;
            d->unk1DA = 0xC;
            d->unkF4[j] = 0x100;
            d->unk154[j] = func_80071B7C(6, 10, r);
            d->unkD4[j] = j << 8;
            d->unk114[j] = 0xF0;
            d->unk194[j] = func_80074910(0x1000);
            d->unk1B4[j] = func_80074910(10) + 10;
            d->unk1D4 = 9;
            d->unk1DC = 2;
        } while (i--);
    }
}

void func_8006B2B4(VECTOR *pos, s16 c, s16 size) {
    struct Task *t = func_80072768(D_801F80B0[0], func_8006AB3C, 0x1E0);
    Unk8006B170 *d;
    s16 i;
    s16 r;
    s32 j;
    s32 x;

    if (t != NULL) {
        t->flags = 3;
        d = (Unk8006B170 *)t->vals;
        d->unk80 = pos->vx;
        d->unk84 = pos->vy;
        d->unk88 = pos->vz;
        i = 15;
        do {
            r = func_80074910(0x1000);
            x = func_80071B7C(1, 2, r);
            j = i;
            d->unk174[j] = x;
            d->unk1DA = size / 2;
            d->unkF4[j] = 0xA0;
            d->unk1B4[j] = func_80074910(10) + 10;
            d->unk1DC = 6;
            d->unk94[j] = func_80071B7C(0x28, 0x28, r);
            d->unk154[j] = func_80071B7C(0xF, 0x1E, r);
            d->unkD4[j] = j << 8;
            d->unk114[j] = c;
            d->unk194[j] = func_80074910(0x1000);
            d->unk1D4 = 0x261;
        } while (i--);
    }
}
