#include "common.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "dh1/prim.h"
#include "dh1/psyq.h"
#include "dh1/state.h"
#include "dh1/actor/enemy.h"
#include "dh1/effect/effect.h"
#include "dh1/effect/particle.h"
#include "dh1/engine/task.h"
#include "dh1/gfx/draw.h"
#include "dh1/gfx/gte.h"
#include "dh1/gfx/model.h"
#include "dh1/level/floor_intro.h"
#include "dh1/main.h"
#include "dh1/object/scenery.h"
#include "dh1/ui/high_score.h"
#include "dh1/ui/menu.h"
#include "dh1/ui/radar.h"
#include "dh1/ui/text.h"
#include "dh1/ui/title.h"

extern u16 D_800852B0[][16];
extern SVECTOR D_800A2B50;
void func_8005A670();
void removeCurrentTask(void);
extern void *D_800A3154;
extern int lerp12(s32 a, s32 b, s32 t);

typedef struct {
    SVECTOR pos[4][4];
    SVECTOR vel[4][4];
    s16 unk100;
    s16 unk102;
    s16 unk104;
} Unk8005A22C;

INCLUDE_DATA("asm/dh1/nonmatchings/effect/particle", D_800852B0);

void func_80059DB8(void) {
    Unk8005A22C *d = (Unk8005A22C *)gCurTask->vals;
    SVECTOR v[4];
    s32 sxy;
    Unk80059DB8_Prim *p;
    u8 *tex;
    u32 *ot;
    s16 visible = 0;
    s16 scale;
    s16 n;
    s16 c;
    s16 far;
    s16 i;
    s16 j;

    SetRotMatrix(&D_801C0B64);
    SetTransMatrix(&D_801C0B64);
    n = lerp12(0, 4, D_800A350C->unk1788);
    scale = d->unk102;
    if (d->unk102 > 0x1000) {
        scale = 0x1000;
    }
    for (i = 0; i < n; i++) {
        for (j = 0; j < 4; j++) {
            v[j].vx = d->pos[j][i].vx + ((d->vel[j][i].vx * scale) >> 12);
            v[j].vz = d->pos[j][i].vz + ((d->vel[j][i].vz * scale) >> 12);
            v[j].vy = d->pos[j][i].vy;
            if (ABS(d->vel[j][i].vx) > 0x100 || d->vel[j][i].vz > 0x100) {
                d->vel[j][i].vx %= 0x100;
                d->vel[j][i].vz %= 0x100;
            }
        }
        D_800A326C = RotTransPers(&v[3], &sxy, &D_800A2EFC, &D_800A3394) >> 1;
        p = gNextPrim;
        far = D_800A2A22 < D_800A326C ? -1 : 0;
        RotTransPers4(&v[3], &v[2], &v[1], &v[0], (s32 *)&p->x0, (s32 *)&p->x1, (s32 *)&p->x2, (s32 *)&p->x3,
                      &D_800A2EFC, &D_800A3394);
        if ((D_800A3394 & ~0x1FFF) || p->x0 < -60 || p->x0 > 400) {
            continue;
        }
        D_800A326C = gteMaxSz4() - 32;
        if (D_800A326C < 32 || D_800A326C >= 32 + 0x9DE) {
            continue;
        }
        if (D_800A326C > D_800A2A22) {
            c = (0x100 - (D_800A326C - D_800A2A22)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            tex = D_800A3154;
            p->uv0 = *(u16 *)(tex + 0x1B8);
            p->uvt1 = *(u32 *)(tex + 0x1BC);
            p->uv2 = *(u16 *)(tex + 0x1C0);
            p->uv3 = *(u16 *)(tex + 0x1C4);
            p->clut = *(u16 *)(tex + 0x1DA);
            visible = -1;
            if (!far) {
                SetPolyFT4(p);
                p->code |= 3;
            } else {
                SetPolyFT4(p);
                p->r0 = c;
                p->g0 = c;
                p->b0 = c;
                p->code |= 2;
            }
            ot = gCurOt + D_800A326C;
            if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                AddPrim(ot, p++);
            }
            gNextPrim = p;
        }
    }
    if (d->unk104 != 0) {
        d->unk102 = stepTowards(d->unk102, 0, 4);
        if (d->unk102 == 0) {
            removeCurrentTask();
            return;
        }
    } else {
        d->unk102 = stepTowards(d->unk102, 0x1000, 25);
        if (d->unk102 == 0x1000) {
            d->unk104 = -1;
            d->unk102 = 0x2000;
        }
    }
    if (visible == 0) {
        removeCurrentTask();
    }
}

void func_8005A22C(SVECTOR *pos, s16 arg1) {
    s16 dx[4] = {-1, 1, -1, 1};
    s16 dz[4] = {-1, -1, 1, 1};
    Unk8003BA6C_Task *t;
    Unk8005A22C *p;
    s16 i;
    s16 j;

    if (D_800A350C->unk1788 == 0) {
        return;
    }
    t = createTask(func_80059DB8, 3, 0x106);
    if (t == NULL) {
        return;
    }
    p = (Unk8005A22C *)t->data;
    for (i = 0; i < 4; i++) {
        D_800A34B4.vx = pos->vx + randRange(0x100) - 0x80;
        D_800A34B4.vz = pos->vz + randRange(0x100) - 0x80;
        for (j = 0; j < 4; j++) {
            p->vel[j][i].vx = ((s16)randRange(0x80) + 0x80) * dx[j];
            p->vel[j][i].vz = ((s16)randRange(0x80) + 0x80) * dz[j];
            p->pos[j][i].vx = D_800A34B4.vx;
            p->pos[j][i].vy = pos->vy;
            p->pos[j][i].vz = D_800A34B4.vz;
        }
    }
    p->unk102 = arg1;
    p->unk100 = 0x4000;
    p->unk104 = 0;
}

typedef struct {
    SVECTOR pos;
    SVECTOR vel[16];
    SVECTOR out[16];
    s16 angle[16];
    s16 unk128[16];
    s16 unk148;
    u8 unk14A[16];
    u8 pad15A[0x10];
    s16 unk16A;
    s16 unk16C;
} Unk8005A42C;

INCLUDE_SDATA("asm/dh1/nonmatchings/effect/particle", D_800A2B50);

void func_8005A42C(SVECTOR *pos, s32 arg1, s16 arg2) {
    s32 y;
    SVECTOR v = D_800A2B50;
    Unk8005A42C *d;
    Unk8003BA6C_Task *task;
    s16 n;
    s16 i;

    y = arg1;
    n = lerp12(0, arg2, D_800A350C->unk1788);
    if (n == 0) {
        return;
    }
    task = createTask(func_8005A670, 3, 0x16E);
    if (task == NULL) {
        return;
    }
    d = (Unk8005A42C *)task->data;
    d->unk16C = lerp12(4, 0x10, n);
    d->unk148 = lerp12(30, 100, n);
    d->unk16A = 0x1000;
    d->pos.vx = pos->vx;
    d->pos.vy = pos->vy;
    d->pos.vz = pos->vz;
    d->unk16C = 1;
    i = 15;
    PushMatrix();
    do {
        D_800A34B4.vx = randRange(0x1000);
        D_800A34B4.vy = randRange(0x1000);
        D_800A34B4.vz = randRange(0x1000);
        func_80043E14(&D_800A34B4, &v, (SVECTOR *)&D_800A2A10, &d->out[i]);
        d->out[i].vx >>= 1;
        d->out[i].vz >>= 1;
        d->vel[i].vx = randRange(15) - 7;
        d->vel[i].vy = randRange(15) - 7 + y;
        d->vel[i].vz = randRange(15) - 7;
        d->angle[i] = randRange(0x1000);
        d->unk128[i] = lerp12((s16)(randRange(0x300) - 0x180), 0, n);
        if ((s16)randRange(2)) {
            d->unk14A[i] = 8;
        } else {
            d->unk14A[i] = 9;
        }
    } while (i--);
    PopMatrix();
}

void func_8005A670(void) {
    Unk8005A42C *d = (Unk8005A42C *)gCurTask->vals;
    s16 sxy[2];
    Unk80059DB8_Prim *p;
    u8 *tex;
    u32 *ot;
    s32 r;
    s32 s;
    s32 c;
    s16 far;
    s16 col;
    s16 i;

    PushMatrix();
    D_800A349C.vx = d->pos.vx - gCameraPos.vx;
    D_800A349C.vy = d->pos.vy - gCameraPos.vy;
    D_800A349C.vz = d->pos.vz - gCameraPos.vz;
    ApplyMatrix(&D_801C0B64, &D_800A349C, &D_801C1EC4);
    SetRotMatrix(&D_801C0B64);
    func_80070C9C(&D_801FB868, &D_801C1EC4);
    SetTransMatrix(&D_801FB868);
    i = d->unk16C;
    while (i-- != 0) {
        D_800A326C = RotTransPers(&d->vel[i], (s32 *)sxy, &D_800A2EFC, &D_800A3394) >> 1;
        if (!(D_800A3394 & ~0x1FFF)) {
            d->vel[i].vx += d->out[i].vx;
            d->vel[i].vy += d->out[i].vy;
            d->vel[i].vz += d->out[i].vz;
            p = gNextPrim;
            far = D_800A2A22 < D_800A326C ? -1 : 0;
            r = lerp12(D_800A33B4 * 10, d->unk148 * D_800A33B4, d->unk16A) / D_800A326C;
            d->angle[i] += d->unk128[i];
            s = (D_800854C0[d->angle[i] & 0xFFF] * (s16)r) >> 12;
            c = (D_800854C0[(d->angle[i] + 0x400) & 0xFFF] * (s16)r) >> 12;
            p->x1 = sxy[0] - s;
            p->y1 = c + sxy[1];
            p->x2 = s + sxy[0];
            p->y2 = sxy[1] - c;
            p->x3 = sxy[0] - c;
            p->y3 = sxy[1] - s;
            p->x0 = c + sxy[0];
            p->y0 = s + sxy[1];
            if (D_800A326C > D_800A2A22) {
                col = (0x100 - (D_800A326C - D_800A2A22)) >> 1;
                if (col > 0x80) {
                    col = 0x80;
                }
            } else {
                col = 0x80;
            }
            tex = (u8 *)D_800A3154 + d->unk14A[i] * 0x2C;
            p->uv0 = *(u16 *)(tex + 0);
            p->uvt1 = *(u32 *)(tex + 4);
            p->uv2 = *(u16 *)(tex + 8);
            p->uv3 = *(u16 *)(tex + 0xC);
            p->clut = *(u16 *)(tex + 0x22);
            if (!far) {
                SetPolyFT4(p);
                p->code |= 3;
            } else {
                SetPolyFT4(p);
                p->r0 = col;
                p->g0 = col;
                p->b0 = col;
                p->code |= 2;
            }
            if (d->vel[i].vy < 0) {
                d->vel[i].vy = 0;
            }
            d->out[i].vy -= 4;
            if (D_800A326C > 8 && col > 0) {
                ot = gCurOt + D_800A326C;
                if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                    AddPrim(ot, p++);
                }
                gNextPrim = p;
            }
        }
    }
    PopMatrix();
    d->unk16A -= 200;
    if (d->unk16A <= 0) {
        removeCurrentTask();
    }
}

u16 func_8005AB1C(buttons, config)
u16 buttons;
s16 config;

{
    u16 *map;
    u16 out;
    s16 i;

    if (D_801C1EFE != 0) {
        config += 3;
    }
    map = D_800852B0[config];
    out = 0;
    for (i = 0; i < 16; i++) {
        if ((buttons >> i) & 1) {
            out |= map[i];
        }
    }
    return out;
}
