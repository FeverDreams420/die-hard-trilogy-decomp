#include "common.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "dh2/dh2.h"
#include "dh2/game_types.h"
#include "dh2/game.h"
#include "dh2/texture.h"
#include "dh2/effect/effect.h"
#include "dh2/engine/sound.h"
#include "dh2/engine/system.h"
#include "dh2/ui/results.h"

extern Unk8003BA6C_Task *func_8007307C(void (*fn)(), s16 flags, s16 size);

typedef struct {
    u32 uv0;
    u32 uv1;
    u16 uv2;
    u16 unkA;
    u16 uv3;
    u16 unkE;
    u8 pad10[0x10];
    u32 uv1b;
    u32 uv1c;
    u8 pad28[0x14];
} TexWords;

typedef struct {
    SVECTOR p[12];
    s32 unk60;
    s32 size[12];
    s32 stretch[12];
    s16 stretchSpeed[12];
    s16 angle[12];
    s16 spin[12];
    s16 life[12];
    s16 unk124[12];
    s16 rise[12];
    u8 type[12];
} Unk8006A538;

void func_8006A538(void) {
    Unk8006A538 *d = (Unk8006A538 *)D_800B6DE0->vals;
    SVECTOR unused;
    s16 sxy[2];
    POLY_FT4 *p;
    s32 sx;
    s32 sz;
    s32 dx;
    s32 dz;
    s16 done = -1;
    s16 i;
    s32 n;

    if ((u8 *)D_800B7140 - D_800B70A8 > 0xD43F) {
        goto kill;
    }
    PushMatrix();
    SetRotMatrix(&D_80169F78);
    SetTransMatrix(&D_80169F78);
    p = (POLY_FT4 *)D_800B7140;
    n = func_8002470C(12, 3);
    i = n;
    while (i--) {
        if (d->life[i] != 0) {
            d->life[i]--;
            D_800B6F30 = RotTransPers(&d->p[i], (s32 *)sxy, &D_800B6A90, &D_800B7198) - 0x200;
            if (!(D_800B7198 & ~0x1FFF) && D_800B6F30 >= 0x20 && D_800B6F30 <= 0x1770 && sxy[1] >= -100 && sxy[1] <= 300 && sxy[0] >= -160 && sxy[0] <= 480) {
                d->p[i].vy += d->rise[i];
                done = 0;
                if (d->stretchSpeed[i] > 0) {
                    d->stretch[i] += d->stretchSpeed[i];
                    d->stretchSpeed[i] -= d->stretchSpeed[i] / 20;
                } else {
                    d->stretch[i] -= 0x20;
                }
                d->angle[i] += d->spin[i];
                sx = (D_800982E4[d->angle[i] & 0xFFF] * d->size[i]) >> 12;
                sz = (D_800982E4[(d->angle[i] + 0x400) & 0xFFF] * d->size[i]) >> 12;
                dx = func_80024790(sx * D_800B71C0 / D_800B6F30, 200);
                dz = func_80024790(sz * D_800B71C0 / D_800B6F30, 200);
                if (d->type[i] != 0) {
                    p->y0 = func_80032F1C(sxy[1], dx, d->stretch[i]);
                    p->y1 = func_80032F1C(sxy[1], dz, d->stretch[i]);
                    p->y2 = func_80032F1C(sxy[1], -dz, d->stretch[i]);
                    p->y3 = func_80032F1C(sxy[1], -dx, d->stretch[i]);
                } else {
                    p->y0 = sxy[1] + ((dx * d->stretch[i]) >> 12);
                    p->y1 = sxy[1] + ((dz * d->stretch[i]) >> 12);
                    p->y2 = sxy[1] - ((dz * d->stretch[i]) >> 12);
                    p->y3 = sxy[1] - ((dx * d->stretch[i]) >> 12);
                }
                dx = func_80024790(sx * D_800B71C0 / D_800B6F30, 0x40);
                dz = func_80024790(sz * D_800B71C0 / D_800B6F30, 0x40);
                p->x0 = sxy[0] - dz;
                p->x1 = sxy[0] + dx;
                p->x2 = sxy[0] - dx;
                p->x3 = sxy[0] + dz;
                SetPolyFT4(p);
                if ((i & 3) || i < 3) {
                    *(u32 *)&p->u0 = ((TexWords *)D_8015EB78)[7].uv0;
                    *(u32 *)&p->u1 = ((TexWords *)D_8015EB78)[7].uv1c;
                    *(u16 *)&p->u2 = ((TexWords *)D_8015EB78)[7].uv2;
                    *(u16 *)&p->u3 = ((TexWords *)D_8015EB78)[7].uv3;
                    SetSemiTrans(p, 1);
                    if (d->life[i] < 0x20) {
                        SetShadeTex(p, 0);
                        p->b0 = p->g0 = p->r0 = d->life[i] * 2;
                    } else {
                        SetShadeTex(p, 0);
                        p->b0 = p->g0 = p->r0 = 0x40;
                    }
                } else {
                    *(u32 *)&p->u0 = ((TexWords *)D_8015EB78)[65].uv0;
                    *(u32 *)&p->u1 = ((TexWords *)D_8015EB78)[65].uv1b;
                    *(u16 *)&p->u2 = ((TexWords *)D_8015EB78)[65].uv2;
                    *(u16 *)&p->u3 = ((TexWords *)D_8015EB78)[65].uv3;
                    SetShadeTex(p, 0);
                    if (d->life[i] < 0x20) {
                        p->b0 = p->g0 = p->r0 = d->life[i] * 3;
                    } else {
                        p->b0 = p->g0 = p->r0 = 0x60;
                    }
                    SetSemiTrans(p, 1);
                }
                AddPrim(D_800B7018 + (D_800B6F30 >> 3), p++);
            }
        }
    }
    D_800B7140 = p;
    PopMatrix();
    if (done) {
    kill:
        func_8007345C();
    }
}

typedef struct {
    SVECTOR pos[12];
    s16 unk60;
    s16 pad62;
    s32 unk64[12];
    s32 unk94[12];
    s16 unkC4[12];
    s16 unkDC[12];
    s16 unkF4[12];
    s16 unk10C[12];
    s16 unk124[12];
    s16 unk13C[12];
    u8 unk154[12];
} Unk8006AC48;

extern void func_8006A538();

void func_8006AC48(SVECTOR *pos) {
    Unk8003BA6C_Task *task;
    Unk8006AC48 *d;
    s16 i;
    s16 t;
    s16 r;
    s16 ang;

    task = func_8007307C(func_8006A538, 3, 0x164);
    if (task == NULL) {
        return;
    }
    D_800B6434 = 0x3FFF;
    i = 11;
    d = (Unk8006AC48 *)task->data;
    do {
        if (i < 4) {
            t = func_800754C8(0x400);
        } else {
            t = func_800754C8(3000) + 0x400;
        }
        ang = i * 0x155;
        r = func_80072734(0, 400, t);
        d->unk94[i] = func_80072734(0x1000, 0x1000, t);
        if (t < 0x800) {
            d->unk64[i] = func_80072734(30, 150, t);
            d->unk13C[i] = 0;
            d->unkC4[i] = func_80072734(0x5A8, 1000, t);
            d->unkF4[i] = func_800754C8(8) + 16;
            d->unk154[i] = 0xFF;
            d->pos[i].vy = pos->vy;
        } else {
            d->unk64[i] = func_80072734(200, 200, t);
            d->unk94[i] = 0x800;
            d->unkC4[i] = func_80072734(4, 8, t);
            d->unk13C[i] = func_80072734(0x28, 0x30, t);
            d->unkF4[i] = func_800754C8(8) + 32;
            d->unk154[i] = 0;
            d->pos[i].vy = pos->vy + 120;
        }
        d->unk10C[i] = func_80072734(0x30, 0x30, t);
        d->pos[i].vx = pos->vx + ((D_800982E4[ang] * r) >> 12);
        d->pos[i].vz = pos->vz + ((D_800982E4[(ang + 0x400) & 0xFFF] * r) >> 12);
        d->unkDC[i] = func_800754C8(800) + 100;
        if ((s16)func_800754C8(2)) {
            d->unkF4[i] = -d->unkF4[i];
        }
    } while (i--);
    d->unk60 = 0xFF;
    func_800658EC(0x40);
    func_80065C10(0x3F);
}
