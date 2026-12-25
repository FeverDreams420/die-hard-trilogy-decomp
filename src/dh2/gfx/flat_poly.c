#include "common.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "dh2/game_types.h"
#include "dh2/game.h"
#include "dh2/texture.h"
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

void func_8005DF50(Unk80020030_Prim *p, s16 x, s16 y, s16 z, SVECTOR *rot, u8 *col) {
    VECTOR scale;
    POLY_F3 *f3;
    POLY_F4 *f4;
    DR_MODE *mode;

    if ((u8 *)D_800B7140 - D_800B70A8 < 0xD804 - ((Unk8005D608 *)p)->count * 24) {
        D_801C9980.vx = x - 0xA0;
        D_801C9980.vy = y - 0x8F;
        D_801C9980.vz = z;
        func_80085EA0(&D_801F9644, &D_801C9980);
        p = ((Unk8005D608 *)p)->prims;
        SetTransMatrix(&D_801F9644);
        func_8002702C(rot, &D_801F9644);
        func_80024C98(&D_801F9644);
        SetRotMatrix(&D_801F9644);
        for (; p->unk14 != 0; p++) {
            if (p->pad12 & 2) {
                f3 = D_800B7140;
                RotTransPers3(p->v[2], p->v[1], p->v[0], (s32 *)&f3->x0, (s32 *)&f3->x1, (s32 *)&f3->x2, &D_800B6A90, &D_800B7198);
                if (!(D_800B7198 & 0xFFFE0000)) {
                    f3->r0 = col[0];
                    f3->g0 = col[1];
                    f3->b0 = col[2];
                    SetPolyF3(f3);
                    AddPrim(D_800B7018 + 2, f3++);
                    D_800B7140 = f3;
                }
            } else {
                f4 = D_800B7140;
                RotTransPers4(p->v[3], p->v[2], p->v[1], p->v[0], (s32 *)&f4->x0, (s32 *)&f4->x1, (s32 *)&f4->x3, (s32 *)&f4->x2, &D_800B6A90, &D_800B7198);
                if (!(D_800B7198 & 0xFFFE0000)) {
                    f4->r0 = col[0];
                    f4->g0 = col[1];
                    f4->b0 = col[2];
                    SetPolyF4(f4);
                    AddPrim(D_800B7018 + 2, f4++);
                    D_800B7140 = f4;
                }
            }
        }
        mode = D_800B7140;
        SetDrawMode(mode, 1, 1, D_8015EB78[16].tpage1, 0);
        setaddr(mode, getaddr(D_800B7018 + 2));
        setaddr(D_800B7018 + 2, mode);
        mode++;
        D_800B7140 = mode;
    }
}
