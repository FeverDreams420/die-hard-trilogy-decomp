#include "common.h"
#include "psyq/libgte.h"
#include "dh2/game_types.h"
#include "dh2/game.h"
#include "dh2/gfx/flat_poly.h"

s16 D_800B6670 = 0;

s16 D_800B6672 = 0x1000;

INCLUDE_SDATA("asm/dh2/nonmatchings/gfx/flat_poly", D_800B6674);

INCLUDE_SDATA("asm/dh2/nonmatchings/gfx/flat_poly", D_800B667C);

INCLUDE_SDATA("asm/dh2/nonmatchings/gfx/flat_poly", D_800B6684);

void func_8005D510(SVECTOR *v, s16 a, s16 b) {
    s16 n;

    if (v != (SVECTOR *)-1) {
        n = ((s16)(func_80025998(v) - b) << 2) / (a - b);
        if (n < 0) {
            n = 0;
        }
        if (n >= 4) {
            n = 3;
        }
        v->pad = n;
    }
}

s16 func_8005D5D8(SVECTOR *v) {
    if (v == (SVECTOR *)-1) {
        return -1;
    }
    return func_80025998(v);
}

extern s16 D_800B6670;
extern s16 D_800B6672;

#define DEPTH_RANGE(vp)                 \
    n = func_8005D5D8(vp);              \
    if (n != -1) {                      \
        if (n < D_800B6672) {           \
            D_800B6672 = n;             \
        }                               \
        if (D_800B6670 < n) {           \
            D_800B6670 = n;             \
        }                               \
    }

void func_8005D608(Unk8005D608 *m) {
    Unk80020030_Prim *p;
    s16 n;

    if (m != NULL) {
        D_800B6670 = 0;
        D_800B6672 = 0x1000;
        for (p = m->prims; p->unk14 != 0; p++) {
            DEPTH_RANGE(p->v[0]);
            DEPTH_RANGE(p->v[1]);
            DEPTH_RANGE(p->v[2]);
            DEPTH_RANGE(p->v[3]);
        }
        for (p = m->prims; p->unk14 != 0; p++) {
            func_8005D510(p->v[0], D_800B6670, D_800B6672);
            func_8005D510(p->v[1], D_800B6670, D_800B6672);
            func_8005D510(p->v[2], D_800B6670, D_800B6672);
            func_8005D510(p->v[3], D_800B6670, D_800B6672);
        }
    }
}

INCLUDE_ASM("asm/dh2/nonmatchings/gfx/flat_poly", func_8005D82C);

INCLUDE_ASM("asm/dh2/nonmatchings/gfx/flat_poly", func_8005DF50);
