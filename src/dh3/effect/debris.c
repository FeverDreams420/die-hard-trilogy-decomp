#include "common.h"
#include "psyq/libgte.h"
#include "dh3/game_types.h"
#include "dh3/game.h"
#include "dh3/effect/debris.h"
#include "dh3/engine/system.h"
#include "dh3/gfx/flat_poly.h"
#include "dh3/gfx/transform.h"

s16 func_80074910(s32);

int func_8006007C(int a, int b, int c) {
    int t;

    if (b <= 0) {
        t = (b * c) >> 12;
    } else {
        t = b >> 2;
    }
    return a + t;
}

typedef struct {
    u32 uv0;
    u32 uv1;
    u16 uv2;
    u16 uv3;
    u32 uv1b;
    u32 uv1c;
    u8 pad14[0x14];
} TexWords;

typedef struct {
    VECTOR pos;
    SVECTOR p[12];
    s32 unk70;
    s32 size[12];
    s32 stretch[12];
    s16 stretchSpeed[12];
    s16 angle[12];
    s16 spin[12];
    s16 life[12];
    s16 unk134[12];
    s16 rise[12];
    u8 type[12];
} Unk800600A0;

void func_800600A0(void) {
    Unk800600A0 *d = (Unk800600A0 *)D_800B604C->vals;
    SVECTOR unused;
    s16 sxy[2];
    POLY_FT4 *p;
    s32 dx;
    s32 dz;
    s16 done = -1;
    s16 i;

    if (D_800B613C == 7 || (u32)((u8 *)D_800B63AC - D_800B6334) > 0xD61F) {
        return;
    }
    PushMatrix();
    D_800B6574.vx = d->pos.vx - D_801981F4.vx;
    D_800B6574.vy = d->pos.vy - D_801981F4.vy;
    D_800B6574.vz = d->pos.vz - D_801981F4.vz;
    ApplyMatrix(&D_801981D4, &D_800B6574, &D_801CA274);
    SetRotMatrix(&D_801981D4);
    func_80084978(&D_801FA428, &D_801CA274);
    SetTransMatrix(&D_801FA428);
    p = D_800B63AC;
    i = 12;
    while (i--) {
        if (d->life[i] != 0) {
            done = 0;
            D_800B61CC = RotTransPers(&d->p[i], (s32 *)sxy, &D_800B5CFC, &D_800B642C);
            d->p[i].vy += d->rise[i];
            d->life[i]--;
            if (!(D_800B642C & ~0x1FFF) && D_800B61CC >= 0x100 && D_800B61CC <= 0x1770 && sxy[1] >= -100 && sxy[1] <= 300 && sxy[0] >= -160 && sxy[0] <= 480) {
                if (d->stretchSpeed[i] > 0) {
                    d->stretch[i] += d->stretchSpeed[i];
                    d->stretchSpeed[i] -= d->stretchSpeed[i] / 20;
                } else {
                    d->stretch[i] -= 0x20;
                }
                d->angle[i] += d->spin[i];
                dx = (D_80094174[d->angle[i] & 0xFFF] * d->size[i]) >> 12;
                dz = (D_80094174[(d->angle[i] + 0x400) & 0xFFF] * d->size[i]) >> 12;
                dx = dx * D_800B644C / D_800B61CC;
                dz = dz * D_800B644C / D_800B61CC;
                if (d->type[i] != 0) {
                    p->y0 = func_8006007C(sxy[1], dx, d->stretch[i]);
                    p->y1 = func_8006007C(sxy[1], dz, d->stretch[i]);
                    p->y2 = func_8006007C(sxy[1], -dz, d->stretch[i]);
                    p->y3 = func_8006007C(sxy[1], -dx, d->stretch[i]);
                    *(u32 *)&p->u0 = *(u32 *)&D_8018CDD4[629].u0;
                    *(u32 *)&p->u1 = ((TexWords *)D_8018CDD4)[629].uv1c;
                    *(u16 *)&p->u2 = ((TexWords *)D_8018CDD4)[629].uv2;
                    *(u16 *)&p->u3 = ((TexWords *)D_8018CDD4)[629].uv3;
                } else {
                    p->y0 = sxy[1] + ((dx * d->stretch[i]) >> 12);
                    p->y1 = sxy[1] + ((dz * d->stretch[i]) >> 12);
                    p->y2 = sxy[1] - ((dz * d->stretch[i]) >> 12);
                    p->y3 = sxy[1] - ((dx * d->stretch[i]) >> 12);
                    *(u32 *)&p->u0 = *(u32 *)&D_8018CDD4[631].u0;
                    *(u32 *)&p->u1 = ((TexWords *)D_8018CDD4)[631].uv1c;
                    *(u16 *)&p->u2 = ((TexWords *)D_8018CDD4)[631].uv2;
                    *(u16 *)&p->u3 = ((TexWords *)D_8018CDD4)[631].uv3;
                }
                p->x0 = sxy[0] - dz;
                p->x1 = sxy[0] + dx;
                p->x2 = sxy[0] - dx;
                p->x3 = sxy[0] + dz;
                SetPolyFT4(p);
                SetShadeTex(p, 1);
                SetSemiTrans(p, 1);
                if (d->life[i] < 0x20) {
                    SetShadeTex(p, 0);
                    p->b0 = p->g0 = p->r0 = d->life[i] * 4;
                }
                AddPrim(D_800B62CC + (D_800B61CC >> 3), p++);
                D_800B61CC -= 4;
            }
        }
    }
    D_800B63AC = p;
    PopMatrix();
    if (done) {
        func_800728A4();
    }
}

typedef struct {
    VECTOR base;
    SVECTOR pos[12];
    s16 unk70;
    s16 pad72;
    s32 unk74[12];
    s32 unkA4[12];
    s16 unkD4[12];
    s16 unkEC[12];
    s16 unk104[12];
    s16 unk11C[12];
    s16 unk134[12];
    s16 unk14C[12];
    u8 unk164[12];
} Unk800606D8;

extern void func_800600A0();

void func_800606D8(VECTOR *pos) {
    Unk8003BA6C_Task *task;
    Unk800606D8 *d;
    s16 i;
    s16 t;
    s16 r;
    s16 ang;

    task = func_800724C4(func_800600A0, 3, 0x174);
    if (task == NULL) {
        return;
    }
    d = (Unk800606D8 *)task->data;
    D_800B5732 = 0x4000;
    func_8005FFCC(pos);
    pos->vy = (s16)func_80028BF0(pos);
    i = 11;
    do {
        if (i < 4) {
            t = func_80074910(0x400);
        } else {
            t = func_80074910(3000) + 0x400;
        }
        ang = i * 0x155;
        r = func_80071B7C(0, 600, t);
        d->unkA4[i] = func_80071B7C(0x1000, 0x1000, t);
        if (t < 0x800) {
            d->unk74[i] = func_80071B7C(60, 200, t);
            d->unk14C[i] = 0;
            d->unkD4[i] = func_80071B7C(1000, 800, t) * 2;
            d->unk104[i] = func_80074910(8) + 16;
            d->unk164[i] = 0xFF;
            d->pos[i].vy = pos->vy;
        } else {
            d->unk74[i] = func_80071B7C(300, 300, t);
            d->unkA4[i] = 0x800;
            d->unkD4[i] = func_80071B7C(4, 8, t) * 2;
            d->unk14C[i] = func_80071B7C(0x12, 0x18, t) * 2;
            d->unk104[i] = func_80074910(8) + 32;
            d->unk164[i] = 0;
            d->pos[i].vy = pos->vy + 220;
        }
        d->unk11C[i] = func_80071B7C(0x50, 0x50, t);
        d->base.vx = pos->vx;
        d->base.vy = pos->vy;
        d->base.vz = pos->vz;
        d->pos[i].vx = (D_80094174[ang] * r) >> 12;
        d->pos[i].vz = (D_80094174[(ang + 0x400) & 0xFFF] * r) >> 12;
        d->pos[i].vy = 0;
        d->unkEC[i] = func_80074910(800) + 100;
        if ((s16)func_80074910(2)) {
            d->unk104[i] = -d->unk104[i];
        }
    } while (i--);
    d->unk70 = 0xFF;
}
