#include "common.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "task.h"
#include "dh2/dh2.h"
#include "dh2/unk_801F7548.h"
#include "dh2/game_types.h"
#include "dh2/game.h"

extern Unk8003BA6C_Task *createTask(void (*fn)(), s16 flags, s16 size);

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
} Unk8006C1B4;

s16 func_8006BAC0(u8 *uv, s16 x, s16 y, s16 u) {
    Unk8006C1B4 *p = (Unk8006C1B4 *)gCurTask->vals;
    s16 dx = x - p->unk6;
    s16 dy = y - p->unk8;
    s32 xx = dx * dx;
    s32 yy = dy * dy;
    s16 d = SquareRoot0(xx + yy);
    s16 k;

    if (d == 0) {
        return 0;
    }
    k = (d * 18 + p->unk0) & 0xFFF;
    uv[0] = dx * (s16)((d * 4096 - gSinTable[k] * 8) >> 12) / d - u + p->unk6;
    uv[1] = dy * (s16)((d * 4096 - gSinTable[k] * 5) >> 12) / d + p->unk8;
    return SquareRoot0(xx + (yy * 8000 >> 12));
}

extern s16 D_800B7308;

void func_8006BC98(void) {
    s16 phase = 0;
    s16 tpage;
    s16 done = -1;
    Unk8006C1B4 *p = (Unk8006C1B4 *)gCurTask->vals;
    POLY_FT4 *prim = gNextPrim;
    s16 x;
    s16 y;
    s16 u;
    s16 d;

    if ((u8 *)prim - D_800B70A8 > 0xAAFF) {
        removeCurrentTask();
        return;
    }
    for (x = gScreenWidth - gScreenWidth / 24; x >= 0; x -= gScreenWidth / 24) {
        u = (x - 32) / 64 * 64;
        if (D_800B7308 != 0) {
            tpage = GetTPage(2, 0, u + 512, 0);
        } else {
            tpage = GetTPage(2, 0, u, 0);
        }
        phase = (phase + gScreenHeight / 12) % (gScreenHeight / 12 * 2);
        for (y = gScreenHeight - gScreenHeight / 12 + phase; y >= 0; y -= gScreenHeight / 12) {
            prim->x0 = prim->x3 = x;
            prim->y1 = prim->y2 = y;
            prim->tpage = tpage;
            prim->x1 = x + gScreenWidth / 24;
            prim->x2 = x - gScreenWidth / 24;
            prim->y0 = y - gScreenHeight / 12;
            prim->y3 = y + gScreenHeight / 12;
            func_8006BAC0(&prim->u0, x, y - gScreenHeight / 12, u);
            func_8006BAC0(&prim->u2, x - gScreenWidth / 24, y, u);
            func_8006BAC0(&prim->u1, x + gScreenWidth / 24, y, u);
            d = func_8006BAC0(&prim->u3, x, y + gScreenHeight / 12, u);
            SetPolyFT4(prim);
            if (d < p->unk4 + 32) {
                SetSemiTrans(prim, 1);
            }
            if (d >= p->unk4) {
                SetShadeTex(prim, 1);
                done = 0;
                AddPrim(D_800B7018 + 8, prim++);
            }
        }
    }
    p->unk0 -= gFrameStep * 240;
    p->unk4 += gFrameStep * 12;
    gNextPrim = prim;
    if (done != 0) {
        removeCurrentTask();
    }
}

void func_8006BC98(void);

void func_8006C1B4(void) {
    Unk801F7548 *src = (Unk801F7548 *)gTaskPtrs[2]->vals;
    struct Task *t;
    Unk8006C1B4 *p;

    if (gTaskPtrs[2] != NULL) {
        t = createTask(func_8006BC98, 0x10, 0xA);
        if (t != NULL) {
            p = (Unk8006C1B4 *)t->vals;
            p->unk0 = 0;
            p->unk2 = 0x80;
            p->unk4 = 0;
            p->unk6 = src->unk378.vx;
            p->unk8 = src->unk378.vy;
            if (p->unk6 > gScreenWidth || p->unk6 < 0 || p->unk8 < 0 || p->unk8 > gScreenHeight) {
                p->unk6 = gScreenWidth >> 1;
                p->unk8 = gScreenHeight >> 1;
            }
        }
    }
}
