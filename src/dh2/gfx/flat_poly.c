#include "common.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "dh2/game_types.h"
#include "dh2/game.h"
#include "dh2/texture.h"
#include "dh2/gfx/flat_poly.h"
#include "dh2/gfx/matrix.h"
#include "dh2/gfx/transform.h"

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

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 pad4[6];
} Unk800B61FC;

typedef struct {
    s16 w;
    s16 h;
    u8 pad4[0x6C];
} Unk801F9888;

typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 pad;
} Unk800B74E8;

extern Unk800B74E8 D_800B74E8[];
extern Unk801F9888 D_801F9888[];
extern volatile s16 D_800B73D8;
extern s16 D_800B71C0;
extern s16 D_800B7250;

void func_8005D82C(prim, x, y, pos, scale, c0, c1, otz)
    Unk80020030_Prim *prim;
    s16 x;
    s16 y;
    SVECTOR *pos;
    s16 scale;
    u8 *c0;
    u8 *c1;
    s16 otz;
{
    VECTOR sv;
    POLY_G3 *g3;
    POLY_G4 *g4;
    DR_MODE *mode;
    s16 k = D_800B73D8 + 1;
    s16 i;
    s16 t;
    s16 w;
    s16 h;
    s32 n;

    if ((u8 *)D_800B7140 - D_800B70A8 < 0xD804 - ((Unk8005D608 *)prim)->count * 36) {
        i = 3;
        do {
            t = i * 0x555;
            D_800B74E8[i].r = func_80072734(c0[0], c1[0], t);
            D_800B74E8[i].g = func_80072734(c0[1], c1[1], t);
            D_800B74E8[i].b = func_80072734(c0[2], c1[2], t);
        } while (i--);
        if (((Unk800B61FC *)D_800B61FC)[k].unk0 == -1) {
            k = 0;
        }
        w = D_801F9888[((Unk800B61FC *)D_800B61FC)[k].unk2].w;
        h = D_801F9888[((Unk800B61FC *)D_800B61FC)[k].unk2].h;
        sv.vx = sv.vy = sv.vz = scale;
        D_801C9980.vx = x - (w >> 1);
        D_801C9980.vy = y - (h >> 1);
        D_801C9980.vz = D_800B71C0;
        prim = ((Unk8005D608 *)prim)->prims;
        PushMatrix();
        func_80085EA0(&D_801F9644, &D_801C9980);
        SetTransMatrix(&D_801F9644);
        func_8002702C(pos, &D_801F9644);
        func_80024C98(&D_801F9644);
        ScaleMatrix(&D_801F9644, &sv);
        SetRotMatrix(&D_801F9644);
        for (; prim->unk14 != 0; prim++) {
            if (prim->pad12 & 2) {
                g3 = D_800B7140;
                RotTransPers3(prim->v[2], prim->v[1], prim->v[0], (s32 *)&g3->x0, (s32 *)&g3->x1, (s32 *)&g3->x2, &D_800B6A90, &D_800B7198);
                if (!(D_800B7198 & 0xFFFE0000)) {
                    n = prim->v[2]->pad;
                    g3->r0 = D_800B74E8[n].r;
                    g3->g0 = D_800B74E8[n].g;
                    g3->b0 = D_800B74E8[n].b;
                    n = prim->v[1]->pad;
                    g3->r1 = D_800B74E8[n].r;
                    g3->g1 = D_800B74E8[n].g;
                    g3->b1 = D_800B74E8[n].b;
                    n = prim->v[0]->pad;
                    g3->r2 = D_800B74E8[n].r;
                    g3->g2 = D_800B74E8[n].g;
                    g3->b2 = D_800B74E8[n].b;
                    SetPolyG3(g3);
                    SetSemiTrans(g3, D_800B7250);
                    AddPrim(D_800B7018 + (otz >> 3), g3++);
                    D_800B7140 = g3;
                }
            } else {
                g4 = D_800B7140;
                RotTransPers4(prim->v[3], prim->v[2], prim->v[1], prim->v[0], (s32 *)&g4->x0, (s32 *)&g4->x1, (s32 *)&g4->x3, (s32 *)&g4->x2, &D_800B6A90, &D_800B7198);
                if (!(D_800B7198 & 0xFFFE0000)) {
                    n = prim->v[3]->pad;
                    g4->r0 = D_800B74E8[n].r;
                    g4->g0 = D_800B74E8[n].g;
                    g4->b0 = D_800B74E8[n].b;
                    n = prim->v[2]->pad;
                    g4->r1 = D_800B74E8[n].r;
                    g4->g1 = D_800B74E8[n].g;
                    g4->b1 = D_800B74E8[n].b;
                    n = prim->v[0]->pad;
                    g4->r2 = D_800B74E8[n].r;
                    g4->g2 = D_800B74E8[n].g;
                    g4->b2 = D_800B74E8[n].b;
                    n = prim->v[1]->pad;
                    g4->r3 = D_800B74E8[n].r;
                    g4->g3 = D_800B74E8[n].g;
                    g4->b3 = D_800B74E8[n].b;
                    SetPolyG4(g4);
                    SetSemiTrans(g4, D_800B7250);
                    AddPrim(D_800B7018 + (otz >> 3), g4++);
                    D_800B7140 = g4;
                }
            }
        }
        mode = D_800B7140;
        SetDrawMode(mode, 1, 1, D_8015EB78[16].tpage1, 0);
        setaddr(mode, getaddr(D_800B7018 + (otz >> 3)));
        setaddr(D_800B7018 + (otz >> 3), mode);
        mode++;
        D_800B7140 = mode;
        PopMatrix();
        D_800B7250 = 1;
    }
}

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
