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
    s16 angle;
    s16 unk2;
    s16 radius;
    s16 centerX;
    s16 centerY;
} Unk8006C1B4;

s16 getRippleUv(u8 *uv, s16 x, s16 y, s16 u) {
    Unk8006C1B4 *p = (Unk8006C1B4 *)gCurTask->vals;
    s16 dx = x - p->centerX;
    s16 dy = y - p->centerY;
    s32 xx = dx * dx;
    s32 yy = dy * dy;
    s16 d = SquareRoot0(xx + yy);
    s16 k;

    if (d == 0) {
        return 0;
    }
    k = (d * 18 + p->angle) & 0xFFF;
    uv[0] = dx * (s16)((d * 4096 - gSinTable[k] * 8) >> 12) / d - u + p->centerX;
    uv[1] = dy * (s16)((d * 4096 - gSinTable[k] * 5) >> 12) / d + p->centerY;
    return SquareRoot0(xx + (yy * 8000 >> 12));
}

extern s16 gDrawClipX;

void rippleTask(void) {
    s16 phase = 0;
    s16 tpage;
    s16 done = -1;
    Unk8006C1B4 *p = (Unk8006C1B4 *)gCurTask->vals;
    POLY_FT4 *prim = gNextPrim;
    s16 x;
    s16 y;
    s16 u;
    s16 d;

    if ((u8 *)prim - gPrimStart > 0xAAFF) {
        removeCurrentTask();
        return;
    }
    for (x = gScreenWidth - gScreenWidth / 24; x >= 0; x -= gScreenWidth / 24) {
        u = (x - 32) / 64 * 64;
        if (gDrawClipX != 0) {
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
            getRippleUv(&prim->u0, x, y - gScreenHeight / 12, u);
            getRippleUv(&prim->u2, x - gScreenWidth / 24, y, u);
            getRippleUv(&prim->u1, x + gScreenWidth / 24, y, u);
            d = getRippleUv(&prim->u3, x, y + gScreenHeight / 12, u);
            SetPolyFT4(prim);
            if (d < p->radius + 32) {
                SetSemiTrans(prim, 1);
            }
            if (d >= p->radius) {
                SetShadeTex(prim, 1);
                done = 0;
                AddPrim(gCurOt + 8, prim++);
            }
        }
    }
    p->angle -= gFrameStep * 240;
    p->radius += gFrameStep * 12;
    gNextPrim = prim;
    if (done != 0) {
        removeCurrentTask();
    }
}

void rippleTask(void);

void createRipple(void) {
    Unk801F7548 *src = (Unk801F7548 *)gTaskPtrs[2]->vals;
    struct Task *t;
    Unk8006C1B4 *p;

    if (gTaskPtrs[2] != NULL) {
        t = createTask(rippleTask, 0x10, 0xA);
        if (t != NULL) {
            p = (Unk8006C1B4 *)t->vals;
            p->angle = 0;
            p->unk2 = 0x80;
            p->radius = 0;
            p->centerX = src->unk378.vx;
            p->centerY = src->unk378.vy;
            if (p->centerX > gScreenWidth || p->centerX < 0 || p->centerY < 0 || p->centerY > gScreenHeight) {
                p->centerX = gScreenWidth >> 1;
                p->centerY = gScreenHeight >> 1;
            }
        }
    }
}
