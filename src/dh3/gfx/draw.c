#include "common.h"
#include "packed_prim.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "dh3/game_types.h"
#include "dh3/game.h"
#include "dh3/engine/system.h"
#include "dh3/game_53BB8.h"
#include "dh3/gfx/draw.h"
#include "dh3/gfx/flat_poly.h"
#include "dh3/ui/text.h"

s32 SquareRoot0(s32 a);
extern SVECTOR D_800B5A74;
extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);
Unk80030328_Face *func_80032638(u8 n, Unk80030328_Face *f);
Unk80030328_Face *func_8002D358(u8 n, Unk80030328_Face *f);
Unk80030328_Face *func_8002D4A8(u8 n, Unk80030328_Face *f);
#ifdef NON_MATCHING
Unk80030328_Face *func_800327CC(u8 n, Unk80030328_Face *f);
#endif
extern s16 D_800B669C;
extern s32 D_800B6014;
extern void func_80083C88(s32 *sz0, s32 *sz1, s32 *sz2, s32 *sz3);
extern VECTOR D_801F76D0;
extern s16 D_800B613C;
extern s16 D_800B66DC;
extern VECTOR D_801F83D4;
s16 func_80074910(s32);
extern s32 D_800B56AC;
extern s16 D_800B5DE4;
extern s16 D_800B5DEC;
extern void *D_800B63AC;
extern s16 D_800B5694;
extern s16 D_800B5696;
extern u8 D_800B61BC[];
extern s16 D_800BA1E8[];
extern s16 D_800B60CC;
extern u8 D_801F6C20[];
extern s16 D_800B5A7C;

Unk80030328_Face *func_8002D358(u8 n, Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    while (n--) {
        if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B61CC, &D_800B642C) > 0) {
            prim = D_800B5E0C;
            tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
            prim->uv0 = tex[0];
            *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
            *(s16 *)&prim->uv2 = tex[4];
            *(s16 *)&prim->uv3 = tex[5];
            prim->clut = tex[(f->clut >> 8) + 12];
            D_800B5E0C = prim + 1;
            AddPrim(D_800B62CC + (D_800B61CC >> 3), prim);
        }
        f++;
    }
    return f;
}

Unk80030328_Face *func_8002D4A8(u8 n, Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    while (n--) {
        D_800B61CC = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B642C);
        prim = D_800B5E0C;
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[5];
        prim->clut = tex[(f->clut >> 8) + 12];
        D_800B5E0C = prim + 1;
        AddPrim(D_800B62CC + 0x3FB, prim);
        f++;
    }
    return f;
}

void func_8002D5DC(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B61CC, &D_800B642C) > 0) {
        prim = D_800B5E0C;
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[5];
        D_800B5E0C = prim + 1;
        prim->clut = tex[(f->clut >> 8) + 12];
        AddPrim(D_800B62CC + (D_800B61CC >> 3), prim);
    }
}

void func_8002D6F0(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B61CC, &D_800B642C) > 0 && !(D_800B642C & ~0x1FFF)) {
        prim = D_800B5E0C;
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
        prim->uv2 = tex[4];
        prim->uv3 = tex[5];
        prim->clut = tex[(f->clut >> 8) + 12];
        D_800B61CC -= 0x40;
        if (D_800B61CC < 0x58) {
            D_800B61CC = 0x58;
        }
        D_800B5E0C = prim + 1;
        AddPrim(D_800B62CC + (D_800B61CC >> 3), prim);
    }
}

void func_8002D84C(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    D_800B61CC = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B642C);
    if (!(D_800B642C & ~0x1FFF)) {
        D_800B61CC -= 0x40;
        if (D_800B61CC < 0x58) {
            D_800B61CC = 0x58;
        }
        prim = D_800B5E0C;
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[5];
        D_800B5E0C = prim + 1;
        prim->clut = tex[(f->clut >> 8) + 12];
        AddPrim(D_800B62CC + (D_800B61CC >> 3), prim);
    }
}

u8 func_8002D98C(s32 z) {
    s32 x = (s16)z;

    if (x < 0x400) {
        return 0;
    }
    if (x < 0x1000) {
        return (x - 0x400) / 24;
    }
    if (x < 0x3000) {
        x -= 0x1000;
        return 0x80 - ((ABS(x) << 7) >> 13);
    }
    return 0;
}

typedef struct {
    SVECTOR *v[4];
} Unk8002DA20_Face;

extern s32 D_800B6014;

extern void func_80083C88(s32 *sz0, s32 *sz1, s32 *sz2, s32 *sz3);
extern u8 func_8002D98C(s32 z);

void func_8002DA20(Unk8002DA20_Face *f) {
    POLY_G4 *prim = D_800B63AC;
    POLY_G4 *start = prim;
    s32 c;
    s16 sum;

    if ((u8 *)prim - D_800B6334 > 0xD7D7U) {
        return;
    }
    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], (s32 *)&prim->x0, (s32 *)&prim->x1, (s32 *)&prim->x3, (s32 *)&prim->x2, &D_800B5CFC, &D_800B61CC, &D_800B642C) <= 0) {
        return;
    }
    if (D_800B642C & ~0x1FFF) {
        return;
    }
    func_80083C88(&D_800B6014, &D_800B601C, &D_800B602C, &D_800B6034);
    c = func_8002D98C(D_800B601C);
    prim->g1 = prim->r1 = c >> 1;
    prim->b1 = c;
    sum = c;
    c = func_8002D98C(D_800B602C);
    prim->g3 = prim->r3 = c >> 1;
    prim->b3 = c;
    sum += c;
    c = func_8002D98C(D_800B6014);
    prim->g0 = prim->r0 = c >> 1;
    prim->b0 = c;
    sum += c;
    c = func_8002D98C(D_800B6034);
    prim->g2 = prim->r2 = c >> 1;
    prim->b2 = c;
    sum += c;
    if (sum == 0) {
        return;
    }
    SetPolyG4(prim);
    if (D_800B601C < D_800B6014) {
        D_800B6014 = D_800B601C;
    }
    if (D_800B602C < D_800B6014) {
        D_800B6014 = D_800B602C;
    }
    if (D_800B6034 < D_800B6014) {
        D_800B6014 = D_800B6034;
    }
    prim++;
    D_800B61CC = (D_800B6014 >> 2) + 0x10C;
    AddPrim(D_800B62CC + (D_800B61CC >> 3), start);
    D_800B63AC = prim;
}

void func_8002DC70(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B61CC, &D_800B642C) > 0) {
        prim = D_800B5E0C;
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        prim->uv1 = tex[0];
        prim->uv0 = tex[2];
        *(s16 *)&prim->uv3 = tex[4];
        *(s16 *)&prim->uv2 = tex[5];
        prim->tpage = tex[3];
        D_800B5E0C = prim + 1;
        prim->clut = tex[(f->clut >> 8) + 12];
        AddPrim(D_800B62CC + (D_800B61CC >> 3), prim);
    }
}

void func_8002DD90(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    if (RotNclip4(f->v[0], f->v[1], f->v[2], f->v[3], &D_800B5E0C->xy2, &D_800B5E0C->xy3, &D_800B5E0C->xy1, &D_800B5E0C->xy0, &D_800B5CFC, &D_800B61CC, &D_800B642C) > 0) {
        prim = D_800B5E0C;
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        prim->uv1 = tex[0];
        prim->uv0 = tex[2];
        *(s16 *)&prim->uv3 = tex[4];
        *(s16 *)&prim->uv2 = tex[5];
        prim->tpage = tex[3];
        D_800B5E0C = prim + 1;
        prim->clut = tex[(f->clut >> 8) + 12];
        AddPrim(D_800B62CC + (D_800B61CC >> 3), prim);
    }
}

void func_8002DEB0(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    D_800B61CC = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B642C);
    prim = D_800B5E0C;
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[5];
    D_800B5E0C = prim + 1;
    prim->clut = tex[(f->clut >> 8) + 12];
    AddPrim(D_800B62CC + (D_800B61CC >> 3), prim);
}

extern s32 func_800857A8(s32 sxy0, s32 sxy1, s32 sxy2);
extern s32 D_800B61CC;

void func_8002DFB4(Unk80030328_Face *f) {
    u16 *tex;

    D_800B61CC = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B642C);
    if (func_800857A8(*(u32 *)&D_800B5E0C->xy0, *(u32 *)&D_800B5E0C->xy1, *(u32 *)&D_800B5E0C->xy2) < 0) {
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        D_800B5E0C->uv1 = tex[0];
        D_800B5E0C->uv0 = tex[2];
        *(s16 *)&D_800B5E0C->uv3 = tex[4];
        *(s16 *)&D_800B5E0C->uv2 = tex[5];
        D_800B5E0C->tpage = tex[3];
        D_800B5E0C->clut = tex[(f->clut >> 8) + 12];
    } else {
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        D_800B5E0C->uv0 = tex[0];
        *(u32 *)&D_800B5E0C->uv1 = *(u32 *)(tex + 8);
        *(s16 *)&D_800B5E0C->uv2 = tex[4];
        *(s16 *)&D_800B5E0C->uv3 = tex[5];
        D_800B5E0C->clut = tex[(f->clut >> 8) + 12];
    }
    D_800B61CC -= 0x80;
    if (D_800B61CC < 0x58) {
        D_800B61CC = 0x58;
    }
    AddPrim(D_800B62CC + (D_800B61CC >> 3), D_800B5E0C++);
}

void func_8002E174(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B642C);
    prim = D_800B5E0C;
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[5];
    prim->clut = tex[(f->clut >> 8) + 12];
    D_800B5E0C = prim + 1;
    AddPrim(D_800B62CC + 0x3FC, prim);
}

void func_8002E26C(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B61CC, &D_800B642C) > 0) {
        prim = D_800B5E0C;
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        *(u32 *)&prim->uv0 = *(u32 *)tex;
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[5];
        D_800B5E0C = prim + 1;
        AddPrim(D_800B62CC + D_800B5A7C, prim);
    }
}

void func_8002E368(Unk80030328_Face *f) {
    PackedFT3 *prim = D_800B63AC;
    u16 *tex;

    if (RotNclip3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B5CFC, &D_800B61CC, &D_800B642C) > 0) {
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        *(u32 *)&prim->uv0 = *(u32 *)tex;
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        AddPrim(D_800B62CC + D_800B5A7C, prim++);
        D_800B63AC = prim;
    }
}

void func_8002E454(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B642C);
    prim = D_800B5E0C;
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[5];
    prim->clut = tex[(f->clut >> 8) + 12];
    D_800B5E0C = prim + 1;
    AddPrim(D_800B62CC + 0x3FB, prim);
}

void func_8002E54C(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B642C);
    prim = D_800B5E0C;
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[5];
    prim->clut = tex[(f->clut >> 8) + 12];
    D_800B5E0C = prim + 1;
    AddPrim(D_800B62CC + 0x3FC, prim);
}

void func_8002E644(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B61CC, &D_800B642C) > 0) {
        prim = D_800B5E0C;
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[5];
        prim->clut = tex[(f->clut >> 8) + 12];
        D_800B5E0C = prim + 1;
        AddPrim(D_800B62CC + 0x3FC, prim);
    }
}

void func_8002E750(Unk80030328_Face *f) {
    PackedFT3 *prim = D_800B63AC;
    PackedFT3 *start = prim;
    u16 *tex;

    if ((u8 *)prim - D_800B6334 > 0xD7DFU) {
        return;
    }
    RotTransPers3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B5CFC, &D_800B642C);
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    prim->uv2 = tex[4];
    prim->clut = tex[(f->clut >> 8) + 12];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    prim++;
    AddPrim(D_800B62CC + 0x3FC, start);
    D_800B63AC = prim;
}

void func_8002E864(Unk80030328_Face *f) {
    PackedFT3 *prim = D_800B63AC;
    PackedFT3 *start = prim;
    u16 *tex;

    if ((u8 *)prim - D_800B6334 > 0xD7DFU) {
        return;
    }
    if (RotNclip3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B5CFC, &D_800B61CC, &D_800B642C) > 0) {
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->clut = tex[(f->clut >> 8) + 12];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        prim++;
        AddPrim(D_800B62CC + 0x3FC, start);
        D_800B63AC = prim;
    }
}

void func_8002E988(Unk80030328_Face *f) {
    PackedFT3 *prim = D_800B63AC;
    PackedFT3 *start = prim;
    u16 *tex;

    if ((u8 *)prim - D_800B6334 > 0xD7DFU) {
        return;
    }
    if (RotNclip3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B5CFC, &D_800B61CC, &D_800B642C) > 0) {
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->clut = tex[(f->clut >> 8) + 12];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        prim++;
        AddPrim(D_800B62CC + 0x3FB, start);
        D_800B63AC = prim;
    }
}

void func_8002EAAC(Unk80030328_Face *f) {
    PackedFT3 *prim = D_800B63AC;
    PackedFT3 *start = prim;
    u16 *tex;

    if ((u8 *)prim - D_800B6334 > 0xD7DFU) {
        return;
    }
    if (RotNclip3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B5CFC, &D_800B61CC, &D_800B642C) > 0) {
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->clut = tex[(f->clut >> 8) + 12];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        prim++;
        AddPrim(D_800B62CC + 0x3FC, start);
        D_800B63AC = prim;
    }
}

void func_8002EBD0(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    D_800B61CC = RotTransPers4(f->v[0], f->v[1], f->v[2], f->v[3], &D_800B5E0C->xy2, &D_800B5E0C->xy3, &D_800B5E0C->xy1, &D_800B5E0C->xy0, &D_800B5CFC, &D_800B642C);
    prim = D_800B5E0C;
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[5];
    D_800B5E0C = prim + 1;
    prim->clut = tex[(f->clut >> 8) + 12];
    AddPrim(D_800B62CC + (D_800B61CC >> 3), prim);
}

extern s32 D_800B64F4;
extern DVECTOR D_800B5710;
extern DVECTOR D_800B5714;

void func_8002ECD4(void) {
    SVECTOR v;

    v.vx = 0;
    v.vy = -0x400;
    v.vz = 0;
    D_800B64F4 = D_800B56AC;
    RotTrans(&v, &D_801F76D0, &D_800B642C);
    RotTrans(&D_800B5A74, &D_801F83D4, &D_800B642C);
    D_800B5710.vx = D_801F76D0.vx - D_801F83D4.vx;
    D_800B5710.vy = D_801F76D0.vy - D_801F83D4.vy;
    D_800B5714.vx = -((D_801F76D0.vy - D_801F83D4.vy) * 400) >> 10;
    D_800B5714.vy = ((D_801F76D0.vx - D_801F83D4.vx) * 25U) >> 6;
}

typedef struct {
    u32 tag;
    u32 code;
    s16 x0, y0;
    u32 uv0;
    s16 x1, y1;
    u32 uv1;
    s16 x2, y2;
    u16 uv2;
    u16 pad1;
    s16 x3, y3;
    u16 uv3;
    u16 pad2;
} Unk8002EDE4_Prim;

void func_8002EDE4(Unk80030328_Face *f) {
    u8 unused[8];
    s16 sxy[2];
    Unk8002EDE4_Prim *p;
    u16 *tex;
    s32 x, y, a, b;

    D_800B61CC = RotTransPers(f->v[0], (s32 *)sxy, &D_800B5CFC, &D_800B642C);
    if (D_800B61CC == 0) {
        return;
    }
    if (D_800B64F4 != D_800B56AC) {
        func_8002ECD4();
    }
    x = (D_800B5714.vx << 6) / D_800B61CC;
    y = (D_800B5714.vy << 6) / D_800B61CC;
    p = (Unk8002EDE4_Prim *)D_800B5E0C;
    p->x2 = sxy[0] - x;
    p->y2 = sxy[1] - y;
    p->x3 = x + sxy[0];
    p->y3 = y + sxy[1];
    a = (D_800B5710.vx << 6) / D_800B61CC;
    b = (D_800B5710.vy << 6) / D_800B61CC;
    sxy[0] -= a;
    sxy[1] -= b;
    p->x0 = sxy[0] - x;
    p->y0 = sxy[1] - y;
    p->x1 = x + sxy[0];
    p->y1 = y + sxy[1];
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    p->uv0 = *(u32 *)&tex[0];
    p->uv1 = *(u32 *)&tex[2];
    p->uv2 = tex[4];
    p->uv3 = tex[5];
    D_800B5E0C = (PackedFT4 *)(p + 1);
    AddPrim(D_800B62CC + 0x3FC, p);
}

void func_8002ECD4(void);
void func_80055868(void);

typedef struct {
    u8 pad0[0x118];
    s16 unk118;
    u8 pad11A[0xC2];
    s16 unk1DC;
} Unk8002F038_Car;

void func_8002F038(Unk80030328_Face *f) {
    u16 tile = f->tex;
    SVECTOR unused;
    DVECTOR pt;
    VECTOR unused2;
    POLY_FT4 *prim;
    u16 *tex;
    s32 w;
    s32 h;
    s32 w2;
    s32 h2;

    D_800B61CC = RotTransPers(f->v[0], (s32 *)&pt, &D_800B5CFC, &D_800B642C);
    if (D_800B61CC < 0x80 && pt.vx > 0 && pt.vx < 0x140) {
        if (((Unk8002F038_Car *)D_800B659C)->unk1DC == 0) {
            ((Unk8002F038_Car *)D_800B659C)->unk1DC = 8;
            func_80055868();
            ((Unk8002F038_Car *)D_800B659C)->unk118 = func_80074910(0x40) - 0x20;
        }
    }
    if (D_800B61CC == 0) {
        return;
    }
    if (D_800B64F4 != D_800B56AC) {
        func_8002ECD4();
    }
    if (D_800B61CC > 0x720) {
        w = D_800B5714.vx;
        w <<= 6;
        w /= D_800B61CC;
        h = D_800B5714.vy;
        h <<= 6;
        h /= D_800B61CC;
        ((POLY_FT4 *)D_800B5E0C)->x2 = pt.vx - w;
        ((POLY_FT4 *)D_800B5E0C)->y2 = pt.vy - h;
        ((POLY_FT4 *)D_800B5E0C)->x3 = w + pt.vx;
        ((POLY_FT4 *)D_800B5E0C)->y3 = h + pt.vy;
        pt.vx -= (D_800B5710.vx << 6) / D_800B61CC;
        pt.vy -= (D_800B5710.vy << 6) / D_800B61CC;
        ((POLY_FT4 *)D_800B5E0C)->x0 = pt.vx - w;
        ((POLY_FT4 *)D_800B5E0C)->y0 = pt.vy - h;
        ((POLY_FT4 *)D_800B5E0C)->x1 = w + pt.vx;
        ((POLY_FT4 *)D_800B5E0C)->y1 = h + pt.vy;
        tex = (u16 *)((u8 *)&D_8018CDD4[4] + tile);
        *(u32 *)&((POLY_FT4 *)D_800B5E0C)->u0 = ((u32 *)tex)[0];
        *(u32 *)&((POLY_FT4 *)D_800B5E0C)->u1 = ((u32 *)tex)[1];
        *(u16 *)&((POLY_FT4 *)D_800B5E0C)->u2 = tex[4];
        *(u16 *)&((POLY_FT4 *)D_800B5E0C)->u3 = tex[5];
        AddPrim(D_800B62CC + (D_800B61CC >> 3), D_800B5E0C++);
    } else {
        w2 = D_800B5714.vx;
        w2 <<= 6;
        w2 /= D_800B61CC;
        h2 = D_800B5714.vy;
        h2 <<= 6;
        h2 /= D_800B61CC;
        prim = (POLY_FT4 *)D_800B5E0C;
        prim[3].x3 = w2 + pt.vx;
        prim[3].y3 = h2 + pt.vy;
        prim[2].x3 = prim[3].x2 = pt.vx;
        prim[2].y3 = prim[3].y2 = pt.vy;
        prim[2].x2 = pt.vx - w2;
        prim[2].y2 = pt.vy - h2;
        pt.vx -= (D_800B5710.vx << 5) / D_800B61CC;
        pt.vy -= (D_800B5710.vy << 5) / D_800B61CC;
        prim[1].x3 = prim[3].x1 = w2 + pt.vx;
        prim[1].y3 = prim[3].y1 = pt.vy + h2;
        prim[0].x3 = prim[1].x2 = prim[2].x1 = prim[3].x0 = pt.vx;
        prim[0].y3 = prim[1].y2 = prim[2].y1 = prim[3].y0 = pt.vy;
        prim[0].x2 = prim[2].x0 = pt.vx - w2;
        prim[0].y2 = prim[2].y0 = pt.vy - h2;
        pt.vx -= (D_800B5710.vx << 5) / D_800B61CC;
        pt.vy -= (D_800B5710.vy << 5) / D_800B61CC;
        prim[1].x1 = w2 + pt.vx;
        prim[1].y1 = h2 + pt.vy;
        prim[0].x1 = prim[1].x0 = pt.vx;
        prim[0].y1 = prim[1].y0 = pt.vy;
        prim[0].x0 = pt.vx - w2;
        prim[0].y0 = pt.vy - h2;
        tex = (u16 *)((u8 *)D_8018CDD4 + tile);
        *(u32 *)&prim[0].u0 = ((u32 *)tex)[0];
        *(u32 *)&prim[0].u1 = ((u32 *)tex)[1];
        *(u16 *)&prim[0].u2 = tex[4];
        *(u16 *)&prim[0].u3 = tex[5];
        tex = (u16 *)((u8 *)&D_8018CDD4[1] + tile);
        *(u32 *)&prim[1].u0 = ((u32 *)tex)[0];
        *(u32 *)&prim[1].u1 = ((u32 *)tex)[1];
        *(u16 *)&prim[1].u2 = tex[4];
        *(u16 *)&prim[1].u3 = tex[5];
        tex = (u16 *)((u8 *)&D_8018CDD4[2] + tile);
        *(u32 *)&prim[2].u0 = ((u32 *)tex)[0];
        *(u32 *)&prim[2].u1 = ((u32 *)tex)[1];
        *(u16 *)&prim[2].u2 = tex[4];
        *(u16 *)&prim[2].u3 = tex[5];
        tex = (u16 *)((u8 *)&D_8018CDD4[3] + tile);
        *(u32 *)&prim[3].u0 = ((u32 *)tex)[0];
        *(u32 *)&prim[3].u1 = ((u32 *)tex)[1];
        *(u16 *)&prim[3].u2 = tex[4];
        *(u16 *)&prim[3].u3 = tex[5];
        AddPrim(D_800B62CC + (D_800B61CC >> 3), &prim[0]);
        AddPrim(D_800B62CC + (D_800B61CC >> 3), &prim[1]);
        AddPrim(D_800B62CC + (D_800B61CC >> 3), &prim[2]);
        AddPrim(D_800B62CC + (D_800B61CC >> 3), &prim[3]);
        D_800B5E0C = (PackedFT4 *)(prim + 4);
    }
}

void func_8002F748(Unk80030328_Face *f) {
    u8 unused[8];
    s16 sxy[2];
    Unk8002EDE4_Prim *p;
    u16 *tex;
    s32 x, y, a, b;

    D_800B61CC = RotTransPers(f->v[0], (s32 *)sxy, &D_800B5CFC, &D_800B642C);
    if (D_800B61CC <= 0x40) {
        return;
    }
    D_800B61CC -= 0x40;
    if (D_800B64F4 != D_800B56AC) {
        func_8002ECD4();
    }
    x = (D_800B5714.vx << 4) / D_800B61CC;
    y = (D_800B5714.vy << 4) / D_800B61CC;
    p = (Unk8002EDE4_Prim *)D_800B5E0C;
    p->x2 = sxy[0] - x;
    p->y2 = sxy[1] - y;
    p->x3 = x + sxy[0];
    p->y3 = y + sxy[1];
    a = (D_800B5710.vx << 4) / D_800B61CC;
    b = (D_800B5710.vy << 4) / D_800B61CC;
    sxy[0] -= a;
    sxy[1] -= b;
    p->x0 = sxy[0] - x;
    p->y0 = sxy[1] - y;
    p->x1 = x + sxy[0];
    p->y1 = y + sxy[1];
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    p->uv0 = *(u32 *)&tex[0];
    p->uv1 = *(u32 *)&tex[2];
    p->uv2 = tex[4];
    p->uv3 = tex[5];
    D_800B5E0C = (PackedFT4 *)(p + 1);
    AddPrim(D_800B62CC + (D_800B61CC >> 3), p);
}

void func_8002F9B0(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    D_800B61CC = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B642C);
    prim = D_800B5E0C;
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[5];
    prim->clut = tex[(f->clut >> 8) + 12];
    D_800B5E0C = prim + 1;
    AddPrim(D_800B62CC + 0x3FB, prim);
}

void func_8002FAB0(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B642C);
    prim = D_800B5E0C;
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[5];
    prim->clut = tex[(f->clut >> 8) + 12];
    D_800B5E0C = prim + 1;
    AddPrim(D_800B62CC + 0x3FC, prim);
}

void func_8002FBA8(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    D_800B61CC = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B642C);
    prim = D_800B5E0C;
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[5];
    prim->clut = tex[(f->clut >> 8) + 12];
    D_800B5E0C = prim + 1;
    AddPrim(D_800B62CC + 0x3FC, prim);
}

void func_8002FCA8(Unk80030328_Face *f) {
    PackedFT3 *prim = D_800B63AC;
    PackedFT3 *start = prim;
    u16 *tex;

    if ((u8 *)prim - D_800B6334 > 0xD7DFU) {
        return;
    }
    RotTransPers3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B5CFC, &D_800B642C);
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    prim->uv2 = tex[4];
    prim->clut = tex[(f->clut >> 8) + 12];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    prim++;
    AddPrim(D_800B62CC + 0x3FC, start);
    D_800B63AC = prim;
}

void func_8002FDBC(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B642C);
    prim = D_800B5E0C;
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[5];
    prim->clut = tex[(f->clut >> 8) + 12];
    D_800B5E0C = prim + 1;
    AddPrim(D_800B62CC + 0x3FC, prim);
}

void func_8002FEB4(Unk80030328_Face *f) {
    PackedFT3 *prim = D_800B63AC;
    PackedFT3 *start = prim;
    u16 *tex;

    if ((u8 *)prim - D_800B6334 > 0xD7DFU) {
        return;
    }
    if (RotNclip3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B5CFC, &D_800B61CC, &D_800B642C) > 0) {
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->clut = tex[(f->clut >> 8) + 12];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        prim++;
        AddPrim(D_800B62CC + 0x3FC, start);
        D_800B63AC = prim;
    }
}

void func_8002FFD8(Unk80030328_Face *f) {
    PackedFT3 *prim = D_800B63AC;
    PackedFT3 *start = prim;
    u16 *tex;

    if ((u8 *)prim - D_800B6334 > 0xD7DFU) {
        return;
    }
    if (RotNclip3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B5CFC, &D_800B61CC, &D_800B642C) > 0) {
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->clut = tex[(f->clut >> 8) + 12];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        prim++;
        AddPrim(D_800B62CC + 0x3FC, start);
        D_800B63AC = prim;
    }
}

void func_800300FC(Unk80030328_Face *f) {
    PackedFT3 *prim = D_800B63AC;
    PackedFT3 *start = prim;
    u16 *tex;

    if ((u8 *)prim - D_800B6334 > 0xD7DFU) {
        return;
    }
    if (RotNclip3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B5CFC, &D_800B61CC, &D_800B642C) > 0) {
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->clut = tex[(f->clut >> 8) + 12];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        prim++;
        AddPrim(D_800B62CC + 0x3FB, start);
        D_800B63AC = prim;
    }
}

void func_80030220(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    D_800B61CC = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B642C);
    prim = D_800B5E0C;
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv1 = tex[0];
    prim->uv0 = tex[2];
    *(s16 *)&prim->uv3 = tex[4];
    *(s16 *)&prim->uv2 = tex[5];
    prim->tpage = tex[3];
    prim->clut = tex[(f->clut >> 8) + 12];
    D_800B5E0C = prim + 1;
    AddPrim(D_800B62CC + 0x3FB, prim);
}

void func_80030328(Unk80030328_Face *f) {
    PackedFT4 *prim = D_800B63AC;
    PackedFT4 *q = D_800B5E0C;
    u16 *tex;

    D_800B61CC = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &q->xy0, &q->xy1, &q->xy3, &q->xy2, &D_800B5CFC, &D_800B642C);
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
    prim->uv2 = tex[4];
    prim->uv3 = tex[5];
    prim->clut = tex[(f->clut >> 8) + 12];
    SetPolyFT4(prim);
    SetShadeTex(prim, 1);
    SetSemiTrans(prim, 1);
    AddPrim(D_800B62CC + (D_800B61CC >> 3), prim++);
    D_800B63AC = prim;
}

void func_80030464(Unk80030328_Face *f) {
    PackedFT4 *prim = D_800B63AC;
    PackedFT4 *q = D_800B5E0C;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &q->xy0, &q->xy1, &q->xy3, &q->xy2, &D_800B5CFC, &D_800B61CC, &D_800B642C) > 0) {
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
        prim->uv2 = tex[4];
        prim->uv3 = tex[5];
        prim->clut = tex[(f->clut >> 8) + 12];
        SetPolyFT4(prim);
        SetShadeTex(prim, 1);
        SetSemiTrans(prim, 1);
        AddPrim(D_800B62CC + (D_800B61CC >> 3), prim++);
        D_800B63AC = prim;
    }
}

void func_800305A8(Unk80030328_Face *f) {
    PackedFT3 *prim = D_800B63AC;
    u16 *tex;

    D_800B61CC = RotTransPers3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B5CFC, &D_800B642C);
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    prim->uv2 = tex[4];
    prim->clut = tex[(f->clut >> 8) + 12];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    AddPrim(D_800B62CC + (D_800B61CC >> 3), prim++);
    D_800B63AC = prim;
}

void func_800306B0(Unk80030328_Face *f) {
    PackedFT3 *prim = D_800B63AC;
    u16 *tex;

    if (RotNclip3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B5CFC, &D_800B61CC, &D_800B642C) > 0) {
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->clut = tex[(f->clut >> 8) + 12];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        AddPrim(D_800B62CC + (D_800B61CC >> 3), prim++);
        D_800B63AC = prim;
    }
}

void func_800307C0(Unk80030328_Face *f) {
    PackedFT3 *prim = D_800B63AC;
    u16 *tex;

    D_800B61CC = RotTransPers3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B5CFC, &D_800B642C);
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    prim->uv2 = tex[4];
    prim->clut = tex[(f->clut >> 8) + 12];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    SetSemiTrans(prim, 1);
    AddPrim(D_800B62CC + (D_800B61CC >> 3), prim++);
    D_800B63AC = prim;
}

void func_800308D4(Unk80030328_Face *f) {
    PackedFT3 *prim = D_800B63AC;
    u16 *tex;

    if (RotNclip3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B5CFC, &D_800B61CC, &D_800B642C) > 0) {
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->clut = tex[(f->clut >> 8) + 12];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        SetSemiTrans(prim, 1);
        AddPrim(D_800B62CC + (D_800B61CC >> 3), prim++);
        D_800B63AC = prim;
    }
}

void func_800309F0(Unk80030328_Face *f) {
    PackedFT3 *prim = D_800B63AC;
    u16 *tex;

    if (RotNclip3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B5CFC, &D_800B61CC, &D_800B642C) > 0) {
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->clut = tex[(f->clut >> 8) + 12];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        AddPrim(D_800B62CC + (D_800B61CC >> 3), prim++);
        D_800B63AC = prim;
    }
}

void func_80030B00(Unk80030328_Face *f) {
    PackedFT3 *prim = D_800B63AC;
    u16 *tex;

    D_800B61CC = RotTransPers3(f->v[0], f->v[1], f->v[2], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B5CFC, &D_800B642C);
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    prim->uv2 = tex[4];
    prim->clut = tex[(f->clut >> 8) + 12];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    AddPrim(D_800B62CC + ((D_800B61CC + 64) >> 3), prim++);
    D_800B63AC = prim;
}

void func_80030C0C(Unk80030328_Face *f) {
    PackedFT4 *prim = D_800B63AC;
    PackedFT4 *q = D_800B5E0C;
    u16 *tex;

    D_800B61CC = RotTransPers4(f->v[0], f->v[1], f->v[2], f->v[3], &q->xy2, &q->xy3, &q->xy1, &q->xy0, &D_800B5CFC, &D_800B642C);
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
    prim->uv2 = tex[4];
    prim->uv3 = tex[5];
    prim->clut = tex[(f->clut >> 8) + 12];
    SetPolyFT4(prim);
    SetShadeTex(prim, 1);
    AddPrim(D_800B62CC + ((D_800B61CC + 0x40) >> 3), prim++);
    D_800B63AC = prim;
}

void func_80030D40(Unk80030328_Face *f) {
    PackedFT4 *prim = D_800B63AC;
    PackedFT4 *q = D_800B5E0C;
    u16 *tex;

    if (RotNclip4(f->v[0], f->v[1], f->v[2], f->v[3], &q->xy2, &q->xy3, &q->xy1, &q->xy0, &D_800B5CFC, &D_800B61CC, &D_800B642C) > 0) {
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
        prim->uv2 = tex[4];
        prim->uv3 = tex[5];
        prim->clut = tex[(f->clut >> 8) + 12];
        SetPolyFT4(prim);
        SetShadeTex(prim, 1);
        AddPrim(D_800B62CC + (D_800B61CC >> 3), prim++);
        D_800B63AC = prim;
    }
}

void func_80030E78(Unk80030328_Face *f) {
    PackedFT4 *prim = D_800B63AC;
    PackedFT4 *q = D_800B5E0C;
    u16 *tex;

    D_800B61CC = RotTransPers4(f->v[0], f->v[1], f->v[2], f->v[3], &q->xy2, &q->xy3, &q->xy1, &q->xy0, &D_800B5CFC, &D_800B642C);
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
    prim->uv2 = tex[4];
    prim->uv3 = tex[5];
    prim->clut = tex[(f->clut >> 8) + 12];
    SetPolyFT4(prim);
    SetShadeTex(prim, 1);
    SetSemiTrans(prim, 1);
    AddPrim(D_800B62CC + (D_800B61CC >> 3), prim++);
    D_800B63AC = prim;
}

void func_80030FB4(Unk80030328_Face *f) {
    PackedFT4 *prim = D_800B63AC;
    PackedFT4 *q = D_800B5E0C;
    u16 *tex;

    if (RotNclip4(f->v[0], f->v[1], f->v[2], f->v[3], &q->xy2, &q->xy3, &q->xy1, &q->xy0, &D_800B5CFC, &D_800B61CC, &D_800B642C) > 0) {
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
        prim->uv2 = tex[4];
        prim->uv3 = tex[5];
        prim->clut = tex[(f->clut >> 8) + 12];
        SetPolyFT4(prim);
        SetShadeTex(prim, 1);
        SetSemiTrans(prim, 1);
        AddPrim(D_800B62CC + (D_800B61CC >> 3), prim++);
        D_800B63AC = prim;
    }
}

void func_800310F8(Unk80030328_Face *f) {
    PackedFT3 *prim = D_800B63AC;
    u16 *tex;

    D_800B61CC = RotTransPers3(f->v[0], f->v[1], f->v[2], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B5CFC, &D_800B642C);
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    prim->uv2 = tex[4];
    prim->clut = tex[(f->clut >> 8) + 12];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    AddPrim(D_800B62CC + (D_800B61CC >> 3), prim++);
    D_800B63AC = prim;
}

void func_80031200(Unk80030328_Face *f) {
    PackedFT3 *prim = D_800B63AC;
    u16 *tex;

    if (RotNclip3(f->v[0], f->v[1], f->v[2], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B5CFC, &D_800B61CC, &D_800B642C) > 0) {
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->clut = tex[(f->clut >> 8) + 12];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        AddPrim(D_800B62CC + (D_800B61CC >> 3), prim++);
        D_800B63AC = prim;
    }
}

void func_80031310(Unk80030328_Face *f) {
    PackedFT3 *prim = D_800B63AC;
    u16 *tex;

    D_800B61CC = RotTransPers3(f->v[0], f->v[1], f->v[2], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B5CFC, &D_800B642C);
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    prim->uv2 = tex[4];
    prim->clut = tex[(f->clut >> 8) + 12];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    SetSemiTrans(prim, 1);
    AddPrim(D_800B62CC + (D_800B61CC >> 3), prim++);
    D_800B63AC = prim;
}

void func_80031424(Unk80030328_Face *f) {
    PackedFT3 *prim = D_800B63AC;
    u16 *tex;

    if (RotNclip3(f->v[0], f->v[1], f->v[2], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B5CFC, &D_800B61CC, &D_800B642C) > 0) {
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->clut = tex[(f->clut >> 8) + 12];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        SetSemiTrans(prim, 1);
        AddPrim(D_800B62CC + (D_800B61CC >> 3), prim++);
        D_800B63AC = prim;
    }
}

void func_80031540(void) {
}

extern s16 D_800B60CC;
extern s16 D_800B5696;
extern s16 D_800B5694;

void func_80031548(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B61CC, &D_800B642C) > 0) {
        prim = D_800B5E0C;
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex + D_800B60CC * 40);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[5];
        D_800B5E0C = prim + 1;
        prim->clut = tex[(f->clut >> 8) + 12];
        AddPrim(D_800B62CC + (D_800B61CC >> 3), prim);
    }
}

void func_80031674(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B61CC, &D_800B642C) > 0) {
        prim = D_800B5E0C;
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex + D_800BA1E8[f->tex & 7]);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[5];
        D_800B5E0C = prim + 1;
        prim->clut = tex[(f->clut >> 8) + 12];
        AddPrim(D_800B62CC + (D_800B61CC >> 3), prim);
    }
}

void func_800317A8(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B61CC, &D_800B642C) > 0) {
        prim = D_800B5E0C;
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex + D_800B5694 * 40);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[5];
        D_800B5E0C = prim + 1;
        prim->clut = tex[(f->clut >> 8) + 12];
        AddPrim(D_800B62CC + (D_800B61CC >> 3), prim);
    }
}

void func_800318D4(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B61CC, &D_800B642C) > 0) {
        prim = D_800B5E0C;
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex + D_800B5696 * 40);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[5];
        D_800B5E0C = prim + 1;
        prim->clut = tex[(f->clut >> 8) + 12];
        AddPrim(D_800B62CC + (D_800B61CC >> 3), prim);
    }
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

void func_80031A00(Unk80030328_Face *f) {
    POLY_FT4 *prim = D_800B63AC;
    u16 *tex;
    Unk8018CDD4 *e;
    POLY_FT4 *q;
    s16 cx;
    s32 cy;
    s32 dy;
    s16 y;
    s16 w;

    if ((u32)((u8 *)prim - D_800B6334) <= 0xD7D7 && RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B61CC, &D_800B642C) > 0) {
        e = &D_8018CDD4[D_800B5694];
        tex = (u16 *)(f->tex + (s32)e);
        q = (POLY_FT4 *)D_800B5E0C;
        *(u16 *)&q->u0 = tex[0];
        *(u32 *)&q->u1 = *(u32 *)(tex + 8);
        *(u16 *)&q->u2 = tex[4];
        *(u16 *)&q->u3 = tex[5];
        q->clut = tex[(f->clut >> 8) + 12];
        cx = (q->x0 + q->x1 + q->x2 + q->x3) >> 2;
        cy = (q->y0 + q->y1 + q->y2 + q->y3) >> 2;
        dy = ((q->y0 - q->y2) * 3) >> 3;
        AddPrim(D_800B62CC + (D_800B61CC >> 3), D_800B5E0C++);
        if (D_800B5694 != 0) {
            y = cy - dy;
        } else {
            y = cy + dy;
        }
        w = 0x8000 / D_800B61CC;
        if (w < 0x10) {
            w = 0x10;
        }
        prim->x0 = prim->x2 = cx - w;
        prim->x1 = prim->x3 = cx + w;
        prim->y0 = prim->y1 = y - w;
        prim->y2 = prim->y3 = y + w;
        tex = (u16 *)&D_8018CDD4[582];
        *(u16 *)&prim->u0 = tex[0];
        *(u32 *)&prim->u1 = *(u32 *)(tex + 8);
        *(u16 *)&prim->u2 = tex[4];
        *(u16 *)&prim->u3 = tex[5];
        prim->clut = tex[(f->clut >> 8) + 12];
        SetPolyFT4(prim);
        SetSemiTrans(prim, 1);
        if (D_800B5694 != 0) {
            prim->r0 = 0;
            prim->g0 = 0x40;
        } else {
            prim->r0 = 0x40;
            prim->g0 = 0;
        }
        prim->b0 = 0;
        D_800B61CC -= 0x40;
        if (D_800B61CC > 8) {
            AddPrim(D_800B62CC + (D_800B61CC >> 3), prim++);
            D_800B63AC = prim;
        }
    }
}

void func_80031D38(Unk80030328_Face *f) {
    POLY_FT4 *prim = D_800B63AC;
    u16 *tex;
    Unk8018CDD4 *e;
    POLY_FT4 *q;
    s16 cx;
    s32 cy;
    s32 dy;
    s16 y;
    s16 w;

    if ((u32)((u8 *)prim - D_800B6334) <= 0xD7D7 && RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B61CC, &D_800B642C) > 0) {
        e = &D_8018CDD4[D_800B5696];
        tex = (u16 *)(f->tex + (s32)e);
        q = (POLY_FT4 *)D_800B5E0C;
        *(u16 *)&q->u0 = tex[0];
        *(u32 *)&q->u1 = *(u32 *)(tex + 8);
        *(u16 *)&q->u2 = tex[4];
        *(u16 *)&q->u3 = tex[5];
        q->clut = tex[(f->clut >> 8) + 12];
        cx = (q->x0 + q->x1 + q->x2 + q->x3) >> 2;
        cy = (q->y0 + q->y1 + q->y2 + q->y3) >> 2;
        dy = ((q->y0 - q->y2) * 3) >> 3;
        AddPrim(D_800B62CC + (D_800B61CC >> 3), D_800B5E0C++);
        if (D_800B5694 != 0) {
            y = cy + dy;
        } else {
            y = cy - dy;
        }
        w = 0x8000 / D_800B61CC;
        if (w < 0x10) {
            w = 0x10;
        }
        prim->x0 = prim->x2 = cx - w;
        prim->x1 = prim->x3 = cx + w;
        prim->y0 = prim->y1 = y - w;
        prim->y2 = prim->y3 = y + w;
        tex = (u16 *)&D_8018CDD4[582];
        *(u16 *)&prim->u0 = tex[0];
        *(u32 *)&prim->u1 = *(u32 *)(tex + 8);
        *(u16 *)&prim->u2 = tex[4];
        *(u16 *)&prim->u3 = tex[5];
        prim->clut = tex[(f->clut >> 8) + 12];
        SetPolyFT4(prim);
        SetSemiTrans(prim, 1);
        if (D_800B5696 != 0) {
            prim->r0 = 0;
            prim->g0 = 0x40;
        } else {
            prim->r0 = 0x40;
            prim->g0 = 0;
        }
        prim->b0 = 0;
        D_800B61CC -= 0x80;
        if (D_800B61CC > 8) {
            AddPrim(D_800B62CC + (D_800B61CC >> 3), prim++);
            D_800B63AC = prim;
        }
    }
}

extern s16 D_800B5DE4;

void func_80032070(Unk80030328_Face *f) {
    POLY_FT4 *p = (POLY_FT4 *)D_800B63AC;
    PackedFT4 *prim;
    u16 *tex;
    s16 x;
    s16 y;
    s16 size;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B61CC, &D_800B642C) > 0) {
        prim = D_800B5E0C;
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        *(u32 *)&prim->uv0 = *(u32 *)tex;
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[5];
        if (!(D_800B642C & ~0x1FFF) && D_800B61CC >= 0x20) {
            x = (((POLY_FT4 *)prim)->x0 + ((POLY_FT4 *)prim)->x1 + ((POLY_FT4 *)prim)->x2 + ((POLY_FT4 *)prim)->x3) >> 2;
            y = (((POLY_FT4 *)prim)->y0 + ((POLY_FT4 *)prim)->y1 + ((POLY_FT4 *)prim)->y2 + ((POLY_FT4 *)prim)->y3) >> 2;
            if (D_800B61CC > 0x40) {
                D_800B5E0C = prim + 1;
                AddPrim(D_800B62CC + ((D_800B61CC - 0x40) >> 3), prim);
            } else {
                D_800B5E0C = prim + 1;
                AddPrim(D_800B62CC + 3, prim);
            }
            if (D_800B5DE4 != 0) {
                size = 0x4000 / D_800B61CC;
                if (size < 2) {
                    size = 2;
                }
                p->x0 = p->x2 = x - size;
                p->x1 = p->x3 = x + size;
                p->y0 = p->y1 = y - size;
                *(u32 *)&p->u0 = ((TexWords *)D_8018CDD4)[581].uv0;
                p->y2 = p->y3 = y + size;
                *(u32 *)&p->u1 = ((TexWords *)D_8018CDD4)[581].uv1c;
                *(u16 *)&p->u2 = ((TexWords *)D_8018CDD4)[581].uv2;
                *(u16 *)&p->u3 = ((TexWords *)D_8018CDD4)[581].uv3;
                SetPolyFT4(p);
                SetSemiTrans(p, 1);
                D_800B61CC -= 0x100;
                if (D_800B61CC > 8) {
                    AddPrim(D_800B62CC + (D_800B61CC >> 3), p++);
                    D_800B63AC = p;
                }
            }
        }
    }
}

extern s16 D_800B5DEC;

void func_80032354(Unk80030328_Face *f) {
    POLY_FT4 *p = (POLY_FT4 *)D_800B63AC;
    PackedFT4 *prim;
    u16 *tex;
    s16 x;
    s16 y;
    s16 size;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B61CC, &D_800B642C) > 0) {
        prim = D_800B5E0C;
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        *(u32 *)&prim->uv0 = *(u32 *)tex;
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[5];
        if (!(D_800B642C & ~0x1FFF) && D_800B61CC >= 0x20) {
            x = (((POLY_FT4 *)prim)->x0 + ((POLY_FT4 *)prim)->x1 + ((POLY_FT4 *)prim)->x2 + ((POLY_FT4 *)prim)->x3) >> 2;
            y = (((POLY_FT4 *)prim)->y0 + ((POLY_FT4 *)prim)->y1 + ((POLY_FT4 *)prim)->y2 + ((POLY_FT4 *)prim)->y3) >> 2;
            if (D_800B61CC > 0x40) {
                D_800B5E0C = prim + 1;
                AddPrim(D_800B62CC + ((D_800B61CC - 0x40) >> 3), prim);
            } else {
                D_800B5E0C = prim + 1;
                AddPrim(D_800B62CC + 3, prim);
            }
            if (D_800B5DEC != 0) {
                size = 0x4000 / D_800B61CC;
                if (size < 2) {
                    size = 2;
                }
                p->x0 = p->x2 = x - size;
                p->x1 = p->x3 = x + size;
                p->y0 = p->y1 = y - size;
                *(u32 *)&p->u0 = ((TexWords *)D_8018CDD4)[580].uv0;
                p->y2 = p->y3 = y + size;
                *(u32 *)&p->u1 = ((TexWords *)D_8018CDD4)[580].uv1c;
                *(u16 *)&p->u2 = ((TexWords *)D_8018CDD4)[580].uv2;
                *(u16 *)&p->u3 = ((TexWords *)D_8018CDD4)[580].uv3;
                SetPolyFT4(p);
                SetSemiTrans(p, 1);
                D_800B61CC -= 0x100;
                if (D_800B61CC > 8) {
                    AddPrim(D_800B62CC + (D_800B61CC >> 3), p++);
                    D_800B63AC = p;
                }
            }
        }
    }
}

Unk80030328_Face *func_80032638(u8 n, Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    while (n--) {
        if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B61CC, &D_800B642C) > 0 && D_800B61CC >= 0x21 && D_800B61CC < 0x1770 && !(D_800B642C & ~0x1FFF)) {
            prim = D_800B5E0C;
            tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
            prim->uv0 = tex[0];
            *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
            *(s16 *)&prim->uv2 = tex[4];
            *(s16 *)&prim->uv3 = tex[5];
            prim->clut = tex[D_801F6C20[(D_800B61CC >> 7) + (f->clut & 0x700)]];
            D_800B5E0C = prim + 1;
            AddPrim(D_800B62CC + (D_800B61CC >> 3), prim);
        }
        f++;
    }
    return f;
}

Unk80030328_Face *func_800327CC(u8 n, Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    while (n--) {
        D_800B61CC = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B642C);
        if (D_800B61CC < 0x21 || D_800B61CC >= 0x1770 || (D_800B642C & ~0x1FFF)) {
            continue;
        }
        D_800B61CC += 0x12C;
        prim = D_800B5E0C;
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[5];
        prim->clut = tex[D_801F6C20[(D_800B61CC >> 7) + (f->clut & 0x700)]];
        D_800B5E0C = prim + 1;
        AddPrim(D_800B62CC + (D_800B61CC >> 3), prim);
        f++;
    }
    return f;
}

void func_8003295C(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B61CC, &D_800B642C) > 0 && D_800B61CC >= 0x20 && D_800B61CC < 0x1771 && !(D_800B642C & ~0x1FFF)) {
        prim = D_800B5E0C;
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[5];
        prim->clut = tex[D_801F6C20[(D_800B61CC >> 7) + (f->clut & 0x700)]];
        D_800B5E0C = prim + 1;
        AddPrim(D_800B62CC + (D_800B61CC >> 3), prim);
    }
}

void func_80032AB8(void) {
}

void func_80032AC0(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B61CC, &D_800B642C) > 0 && D_800B61CC >= 0x20 && D_800B61CC < 0x1771 && !(D_800B642C & ~0x1FFF)) {
        prim = D_800B5E0C;
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        prim->uv1 = tex[0];
        prim->uv0 = tex[2];
        *(s16 *)&prim->uv3 = tex[4];
        *(s16 *)&prim->uv2 = tex[5];
        prim->tpage = tex[3];
        prim->clut = tex[D_801F6C20[(D_800B61CC >> 7) + (f->clut & 0x700)]];
        D_800B5E0C = prim + 1;
        AddPrim(D_800B62CC + (D_800B61CC >> 3), prim);
    }
}

void func_80032C28(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    D_800B61CC = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B642C);
    if (D_800B61CC >= 0x20 && D_800B61CC < 0x1771 && !(D_800B642C & ~0x1FFF)) {
        prim = D_800B5E0C;
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[5];
        prim->clut = tex[D_801F6C20[(D_800B61CC >> 7) + (f->clut & 0x700)]];
        D_800B5E0C = prim + 1;
        AddPrim(D_800B62CC + (D_800B61CC >> 3), prim);
    }
}

void func_80032D70(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    D_800B61CC = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B642C) + 0x12C;
    if (D_800B61CC >= 0x20 && D_800B61CC < 0x1771 && !(D_800B642C & ~0x1FFF)) {
        prim = D_800B5E0C;
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[5];
        prim->clut = tex[D_801F6C20[(D_800B61CC >> 7) + (f->clut & 0x700)]];
        D_800B5E0C = prim + 1;
        AddPrim(D_800B62CC + (D_800B61CC >> 3), prim);
    }
}

void func_80032EB8(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    D_800B61CC = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B642C) + 0x12C;
    if (D_800B61CC >= 0x20 && D_800B61CC < 0x1771 && !(D_800B642C & ~0x1FFF)) {
        prim = D_800B5E0C;
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        prim->uv1 = tex[0];
        prim->uv0 = tex[2];
        *(s16 *)&prim->uv3 = tex[4];
        *(s16 *)&prim->uv2 = tex[5];
        prim->tpage = tex[3];
        prim->clut = tex[D_801F6C20[(D_800B61CC >> 7) + (f->clut & 0x700)]];
        D_800B5E0C = prim + 1;
        AddPrim(D_800B62CC + (D_800B61CC >> 3), prim);
    }
}

void func_8003300C(Unk80030328_Face *f) {
    PackedFT3 *prim = D_800B63AC;
    PackedFT3 *start = prim;
    u16 *tex;

    if ((u8 *)prim - D_800B6334 > 0xD7DFU) {
        return;
    }
    if (RotNclip3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B5CFC, &D_800B61CC, &D_800B642C) > 0 && D_800B61CC >= 0x20 && D_800B61CC < 0x1771 && !(D_800B642C & ~0x1FFF)) {
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->clut = tex[D_801F6C20[(D_800B61CC >> 7) + (f->clut & 0x700)]];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        prim++;
        AddPrim(D_800B62CC + (D_800B61CC >> 3), start);
        D_800B63AC = prim;
    }
}

void func_80033190(Unk80030328_Face *f) {
    PackedFT3 *prim = D_800B63AC;
    PackedFT3 *start = prim;
    u16 *tex;

    if ((u8 *)prim - D_800B6334 > 0xD7DFU) {
        return;
    }
    D_800B61CC = RotTransPers3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B5CFC, &D_800B642C);
    if (D_800B61CC >= 0x20 && D_800B61CC < 0x1771 && !(D_800B642C & ~0x1FFF)) {
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->clut = tex[D_801F6C20[(D_800B61CC >> 7) + (f->clut & 0x700)]];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        prim++;
        AddPrim(D_800B62CC + (D_800B61CC >> 3), start);
        D_800B63AC = prim;
    }
}

void func_80033300(Unk80030328_Face *f) {
    PackedFT3 *prim = D_800B63AC;
    PackedFT3 *start = prim;
    u16 *tex;

    if ((u8 *)prim - D_800B6334 > 0xD7DFU) {
        return;
    }
    D_800B61CC = RotTransPers3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B5CFC, &D_800B642C) + 0x12C;
    if (D_800B61CC >= 0x20 && D_800B61CC < 0x1771 && !(D_800B642C & ~0x1FFF)) {
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->clut = tex[D_801F6C20[(D_800B61CC >> 7) + (f->clut & 0x700)]];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        prim++;
        AddPrim(D_800B62CC + (D_800B61CC >> 3), start);
        D_800B63AC = prim;
    }
}

void func_800358C0(s32 *xy, VECTOR *v);
s16 func_8004ED7C(PackedFT4 *p);
void func_80035540(POLY_FT4 *p, POLY_FT4 *q);

void func_80033470(Unk80030328_Face *f) {
    PackedFT4 *prim;
    HalfUvFT3 *t;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    D_800B61CC = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B642C);
    if (D_800B642C & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B642C);
        RotTrans(f->v[1], &v1, &D_800B642C);
        RotTrans(f->v[2], &v2, &D_800B642C);
        RotTrans(f->v[3], &v3, &D_800B642C);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        func_800358C0(&D_800B5E0C->xy0, &v3);
        func_800358C0(&D_800B5E0C->xy1, &v2);
        func_800358C0(&D_800B5E0C->xy3, &v1);
        func_800358C0(&D_800B5E0C->xy2, &v0);
        D_800B61CC = v0.vz >> 2;
        if (D_800B61CC < 0x58) {
            D_800B61CC = 0x58;
        }
    }
    prim = D_800B5E0C;
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[5];
    prim->clut = tex[D_801F6C20[(D_800B61CC >> 7) + (f->clut & 0x700)]];
    D_800B61CC += 0x12C;
    switch (func_8004ED7C(prim)) {
    case 1:
        t = D_800B63AC;
        *(u32 *)&t->uv0 = *(u32 *)&D_800B5E0C->uv0;
        *(u32 *)&t->uv1 = *(u32 *)&D_800B5E0C->uv1;
        *(u32 *)&t->uv2 = *(u32 *)&D_800B5E0C->uv2;
        *(s32 *)&t->x0 = D_800B5E0C->xy0;
        *(s32 *)&t->x1 = D_800B5E0C->xy1;
        *(s32 *)&t->x2 = D_800B5E0C->xy2;
        SetPolyFT3(t);
        SetShadeTex(t, 1);
        if (D_800B61CC < 0x58) {
            D_800B61CC = 0x58;
        }
        AddPrim(D_800B62CC + (D_800B61CC >> 3), t++);
        D_800B63AC = t;
        break;
    case 0:
        func_80035540((POLY_FT4 *)D_800B5E0C, (POLY_FT4 *)(D_800B5E0C + 1));
        AddPrim(D_800B62CC + (D_800B61CC >> 3), D_800B5E0C++);
        AddPrim(D_800B62CC + (D_800B61CC >> 3), D_800B5E0C++);
        break;
    }
}

void func_800337E4(Unk80030328_Face *f) {
    PackedFT4 *prim;
    HalfUvFT3 *t;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    D_800B61CC = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B642C);
    if (D_800B642C & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B642C);
        RotTrans(f->v[1], &v1, &D_800B642C);
        RotTrans(f->v[2], &v2, &D_800B642C);
        RotTrans(f->v[3], &v3, &D_800B642C);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        func_800358C0(&D_800B5E0C->xy0, &v3);
        func_800358C0(&D_800B5E0C->xy1, &v2);
        func_800358C0(&D_800B5E0C->xy3, &v1);
        func_800358C0(&D_800B5E0C->xy2, &v0);
        D_800B61CC = v0.vz >> 2;
        if (D_800B61CC < 0x58) {
            D_800B61CC = 0x58;
        }
    }
    prim = D_800B5E0C;
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[5];
    prim->clut = tex[D_801F6C20[(D_800B61CC >> 7) + (f->clut & 0x700)]];
    switch (func_8004ED7C(prim)) {
    case 1:
        t = D_800B63AC;
        *(u32 *)&t->uv0 = *(u32 *)&D_800B5E0C->uv0;
        *(u32 *)&t->uv1 = *(u32 *)&D_800B5E0C->uv1;
        *(u32 *)&t->uv2 = *(u32 *)&D_800B5E0C->uv2;
        *(s32 *)&t->x0 = D_800B5E0C->xy0;
        *(s32 *)&t->x1 = D_800B5E0C->xy1;
        *(s32 *)&t->x2 = D_800B5E0C->xy2;
        SetPolyFT3(t);
        SetShadeTex(t, 1);
        if (D_800B61CC < 0x58) {
            D_800B61CC = 0x58;
        }
        AddPrim(D_800B62CC + (D_800B61CC >> 3), t++);
        D_800B63AC = t;
        break;
    case 0:
        func_80035540((POLY_FT4 *)D_800B5E0C, (POLY_FT4 *)(D_800B5E0C + 1));
        AddPrim(D_800B62CC + (D_800B61CC >> 3), D_800B5E0C++);
        AddPrim(D_800B62CC + (D_800B61CC >> 3), D_800B5E0C++);
        break;
    }
}

void func_80033B50(Unk80030328_Face *f) {
    PackedFT4 *prim;
    HalfUvFT3 *t;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    D_800B61CC = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B642C);
    if (D_800B642C & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B642C);
        RotTrans(f->v[1], &v1, &D_800B642C);
        RotTrans(f->v[2], &v2, &D_800B642C);
        RotTrans(f->v[3], &v3, &D_800B642C);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        func_800358C0(&D_800B5E0C->xy0, &v3);
        func_800358C0(&D_800B5E0C->xy1, &v2);
        func_800358C0(&D_800B5E0C->xy3, &v1);
        func_800358C0(&D_800B5E0C->xy2, &v0);
        D_800B61CC = v0.vz >> 2;
        if (D_800B61CC < 0x58) {
            D_800B61CC = 0x58;
        }
    }
    prim = D_800B5E0C;
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv1 = tex[0];
    prim->uv0 = tex[2];
    *(s16 *)&prim->uv3 = tex[4];
    *(s16 *)&prim->uv2 = tex[5];
    prim->tpage = tex[3];
    prim->clut = tex[D_801F6C20[(D_800B61CC >> 7) + (f->clut & 0x700)]];
    D_800B61CC += 0x12C;
    switch (func_8004ED7C(prim)) {
    case 1:
        t = D_800B63AC;
        *(u32 *)&t->uv0 = *(u32 *)&D_800B5E0C->uv0;
        *(u32 *)&t->uv1 = *(u32 *)&D_800B5E0C->uv1;
        *(u32 *)&t->uv2 = *(u32 *)&D_800B5E0C->uv2;
        *(s32 *)&t->x0 = D_800B5E0C->xy0;
        *(s32 *)&t->x1 = D_800B5E0C->xy1;
        *(s32 *)&t->x2 = D_800B5E0C->xy2;
        SetPolyFT3(t);
        SetShadeTex(t, 1);
        if (D_800B61CC < 0x58) {
            D_800B61CC = 0x58;
        }
        AddPrim(D_800B62CC + (D_800B61CC >> 3), t++);
        D_800B63AC = t;
        break;
    case 0:
        func_80035540((POLY_FT4 *)D_800B5E0C, (POLY_FT4 *)(D_800B5E0C + 1));
        AddPrim(D_800B62CC + (D_800B61CC >> 3), D_800B5E0C++);
        AddPrim(D_800B62CC + (D_800B61CC >> 3), D_800B5E0C++);
        break;
    }
}

void func_80033ECC(Unk80030328_Face *f) {
    PackedFT4 *prim;
    HalfUvFT3 *t;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    D_800B61CC = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B642C);
    if (D_800B642C & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B642C);
        RotTrans(f->v[1], &v1, &D_800B642C);
        RotTrans(f->v[2], &v2, &D_800B642C);
        RotTrans(f->v[3], &v3, &D_800B642C);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        func_800358C0(&D_800B5E0C->xy0, &v3);
        func_800358C0(&D_800B5E0C->xy1, &v2);
        func_800358C0(&D_800B5E0C->xy3, &v1);
        func_800358C0(&D_800B5E0C->xy2, &v0);
        D_800B61CC = v0.vz >> 2;
        if (D_800B61CC < 0x58) {
            D_800B61CC = 0x58;
        }
    }
    prim = D_800B5E0C;
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv1 = tex[0];
    prim->uv0 = tex[2];
    *(s16 *)&prim->uv3 = tex[4];
    *(s16 *)&prim->uv2 = tex[5];
    prim->tpage = tex[3];
    prim->clut = tex[D_801F6C20[(D_800B61CC >> 7) + (f->clut & 0x700)]];
    switch (func_8004ED7C(prim)) {
    case 1:
        t = D_800B63AC;
        *(u32 *)&t->uv0 = *(u32 *)&D_800B5E0C->uv0;
        *(u32 *)&t->uv1 = *(u32 *)&D_800B5E0C->uv1;
        *(u32 *)&t->uv2 = *(u32 *)&D_800B5E0C->uv2;
        *(s32 *)&t->x0 = D_800B5E0C->xy0;
        *(s32 *)&t->x1 = D_800B5E0C->xy1;
        *(s32 *)&t->x2 = D_800B5E0C->xy2;
        SetPolyFT3(t);
        SetShadeTex(t, 1);
        if (D_800B61CC < 0x58) {
            D_800B61CC = 0x58;
        }
        AddPrim(D_800B62CC + (D_800B61CC >> 3), t++);
        D_800B63AC = t;
        break;
    case 0:
        func_80035540((POLY_FT4 *)D_800B5E0C, (POLY_FT4 *)(D_800B5E0C + 1));
        AddPrim(D_800B62CC + (D_800B61CC >> 3), D_800B5E0C++);
        AddPrim(D_800B62CC + (D_800B61CC >> 3), D_800B5E0C++);
        break;
    }
}

extern void SetPolyGT4(void *p);

void func_80034240(Unk80030328_Face *f) {
    PackedGT4 *prim = D_800B63AC;
    PackedGT4 *start = prim;
    u16 *tex;

    if ((u8 *)prim - D_800B6334 > 0xD7CBU) {
        return;
    }
    if (D_800B613C == 7) {
        return;
    }
    D_800B61CC = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &D_800B5CFC, &D_800B642C);
    if (D_800B61CC >= 0x20 && D_800B61CC < 0x1771 && !(D_800B642C & ~0x1FFF)) {
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        prim->uv0 = tex[0];
        prim->uv1 = tex[0x12];
        prim->uv2 = tex[4];
        prim->uv3 = tex[6];
        prim->tpage = tex[3];
        prim->clut = tex[D_801F6C20[(D_800B61CC >> 7) + (f->clut & 0x700)]];
        prim->r0 = 0;
        prim->g0 = 0;
        prim->b0 = 0;
        prim->r1 = 0;
        prim->g1 = 0;
        prim->b1 = 0;
        prim->r2 = 0x80;
        prim->g2 = 0x80;
        prim->b2 = 0x80;
        prim->r3 = 0x80;
        prim->g3 = 0x80;
        prim->b3 = 0x80;
        SetPolyGT4(prim);
        prim++;
        AddPrim(D_800B62CC + (D_800B61CC >> 3), start);
        D_800B63AC = prim;
    }
}

void func_80034414(Unk80030328_Face *f) {
    HalfUvFT3 *prim = D_800B63AC;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    if ((u32)((u8 *)prim - D_800B6334) > 0xD7DF) {
        return;
    }
    D_800B61CC = RotTransPers3(f->v[2], f->v[1], f->v[0], (s32 *)&prim->x0, (s32 *)&prim->x1, (s32 *)&prim->x2, &D_800B5CFC, &D_800B642C);
    if (D_800B642C & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B642C);
        RotTrans(f->v[1], &v1, &D_800B642C);
        RotTrans(f->v[2], &v2, &D_800B642C);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0) {
            return;
        }
        func_800358C0((s32 *)&prim->x0, &v2);
        func_800358C0((s32 *)&prim->x1, &v1);
        func_800358C0((s32 *)&prim->x2, &v0);
        D_800B61CC = v0.vz >> 2;
        if (D_800B61CC < 0) {
            D_800B61CC = 0;
        }
    } else {
        if (prim->y0 > 0x1FE) {
            prim->y0 = 0x1FE;
        }
        if (prim->y0 < -0x1F4) {
            prim->y0 = -0x1F4;
        }
        if (prim->y1 > 0x1FE) {
            prim->y1 = 0x1FE;
        }
        if (prim->y1 < -0x1F4) {
            prim->y1 = -0x1F4;
        }
        if (prim->y2 > 0x1FE) {
            prim->y2 = 0x1FE;
        }
        if (prim->y2 < -0x1F4) {
            prim->y2 = -0x1F4;
        }
        if (prim->x0 > 0x26C) {
            prim->x0 = 0x26C;
        }
        if (prim->x0 < -0x12C) {
            prim->x0 = -0x12C;
        }
        if (prim->x1 > 0x26C) {
            prim->x1 = 0x26C;
        }
        if (prim->x1 < -0x12C) {
            prim->x1 = -0x12C;
        }
        if (prim->x2 > 0x26C) {
            prim->x2 = 0x26C;
        }
        if (prim->x2 < -0x12C) {
            prim->x2 = -0x12C;
        }
    }
    if (D_800B61CC < 0x20 || D_800B61CC > 0x1770 || (D_800B642C & ~0x1FFF)) {
        return;
    }
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    prim->uv2 = tex[4];
    prim->clut = tex[D_801F6C20[(D_800B61CC >> 7) + (f->clut & 0x700)]];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    AddPrim(D_800B62CC + (D_800B61CC >> 3), prim++);
    D_800B63AC = prim;
}

void func_80034768(Unk80030328_Face *f) {
    HalfUvFT3 *prim = D_800B63AC;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    if ((u32)((u8 *)prim - D_800B6334) > 0xD7DF) {
        return;
    }
    if (RotNclip3(f->v[2], f->v[1], f->v[0], (s32 *)&prim->x0, (s32 *)&prim->x1, (s32 *)&prim->x2, &D_800B5CFC, &D_800B61CC, &D_800B642C) <= 0) {
        return;
    }
    if (D_800B642C & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B642C);
        RotTrans(f->v[1], &v1, &D_800B642C);
        RotTrans(f->v[2], &v2, &D_800B642C);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0) {
            return;
        }
        func_800358C0((s32 *)&prim->x0, &v2);
        func_800358C0((s32 *)&prim->x1, &v1);
        func_800358C0((s32 *)&prim->x2, &v0);
        D_800B61CC = v0.vz >> 2;
        if (D_800B61CC < 0) {
            D_800B61CC = 0;
        }
    } else {
        if (prim->y0 > 0x1FE) {
            prim->y0 = 0x1FE;
        }
        if (prim->y0 < -0x1F4) {
            prim->y0 = -0x1F4;
        }
        if (prim->y1 > 0x1FE) {
            prim->y1 = 0x1FE;
        }
        if (prim->y1 < -0x1F4) {
            prim->y1 = -0x1F4;
        }
        if (prim->y2 > 0x1FE) {
            prim->y2 = 0x1FE;
        }
        if (prim->y2 < -0x1F4) {
            prim->y2 = -0x1F4;
        }
        if (prim->x0 > 0x26C) {
            prim->x0 = 0x26C;
        }
        if (prim->x0 < -0x12C) {
            prim->x0 = -0x12C;
        }
        if (prim->x1 > 0x26C) {
            prim->x1 = 0x26C;
        }
        if (prim->x1 < -0x12C) {
            prim->x1 = -0x12C;
        }
        if (prim->x2 > 0x26C) {
            prim->x2 = 0x26C;
        }
        if (prim->x2 < -0x12C) {
            prim->x2 = -0x12C;
        }
    }
    if (D_800B61CC < 0x20 || D_800B61CC > 0x1770 || (D_800B642C & ~0x1FFF)) {
        return;
    }
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    prim->uv2 = tex[4];
    prim->clut = tex[D_801F6C20[(D_800B61CC >> 7) + (f->clut & 0x700)]];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    AddPrim(D_800B62CC + (D_800B61CC >> 3), prim++);
    D_800B63AC = prim;
}

void func_80034AC8(Unk80030328_Face *f) {
    HalfUvFT3 *prim = D_800B63AC;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    if ((u32)((u8 *)prim - D_800B6334) > 0xD7DF) {
        return;
    }
    D_800B61CC = RotTransPers3(f->v[2], f->v[1], f->v[0], (s32 *)&prim->x0, (s32 *)&prim->x1, (s32 *)&prim->x2, &D_800B5CFC, &D_800B642C);
    if (D_800B642C & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B642C);
        RotTrans(f->v[1], &v1, &D_800B642C);
        RotTrans(f->v[2], &v2, &D_800B642C);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0) {
            return;
        }
        func_800358C0((s32 *)&prim->x0, &v2);
        func_800358C0((s32 *)&prim->x1, &v1);
        func_800358C0((s32 *)&prim->x2, &v0);
        D_800B61CC = v0.vz >> 2;
        if (D_800B61CC < 0) {
            D_800B61CC = 0;
        }
    } else {
        if (prim->y0 > 0x1FE) {
            prim->y0 = 0x1FE;
        }
        if (prim->y0 < -0x1F4) {
            prim->y0 = -0x1F4;
        }
        if (prim->y1 > 0x1FE) {
            prim->y1 = 0x1FE;
        }
        if (prim->y1 < -0x1F4) {
            prim->y1 = -0x1F4;
        }
        if (prim->y2 > 0x1FE) {
            prim->y2 = 0x1FE;
        }
        if (prim->y2 < -0x1F4) {
            prim->y2 = -0x1F4;
        }
        if (prim->x0 > 0x26C) {
            prim->x0 = 0x26C;
        }
        if (prim->x0 < -0x12C) {
            prim->x0 = -0x12C;
        }
        if (prim->x1 > 0x26C) {
            prim->x1 = 0x26C;
        }
        if (prim->x1 < -0x12C) {
            prim->x1 = -0x12C;
        }
        if (prim->x2 > 0x26C) {
            prim->x2 = 0x26C;
        }
        if (prim->x2 < -0x12C) {
            prim->x2 = -0x12C;
        }
    }
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    *(s16 *)&prim->uv2 = tex[4];
    prim->clut = tex[D_801F6C20[(D_800B61CC >> 7) + (f->clut & 0x700)]];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    D_800B61CC += 0x12C;
    if (D_800B61CC < 0x20 || D_800B61CC > 0x1770 || (D_800B642C & ~0x1FFF)) {
        return;
    }
    AddPrim(D_800B62CC + (D_800B61CC >> 3), prim++);
    D_800B63AC = prim;
}

s32 func_800857A8(s32 xy0, s32 xy1, s32 xy2);

void func_80034E24(Unk80030328_Face *f) {
    PackedFT4 *prim;
    HalfUvFT3 *t;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    D_800B61CC = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B642C);
    if (D_800B642C & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B642C);
        RotTrans(f->v[1], &v1, &D_800B642C);
        RotTrans(f->v[2], &v2, &D_800B642C);
        RotTrans(f->v[3], &v3, &D_800B642C);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        func_800358C0(&D_800B5E0C->xy0, &v3);
        func_800358C0(&D_800B5E0C->xy1, &v2);
        func_800358C0(&D_800B5E0C->xy3, &v1);
        func_800358C0(&D_800B5E0C->xy2, &v0);
        D_800B61CC = v0.vz >> 2;
        if (D_800B61CC < 0) {
            D_800B61CC = 0;
        }
    }
    if (D_800B61CC < 0x20 || D_800B61CC > 0x1770 || (D_800B642C & ~0x1FFF)) {
        return;
    }
    if (func_800857A8(D_800B5E0C->xy0, D_800B5E0C->xy1, D_800B5E0C->xy3) <= 0) {
        return;
    }
    prim = D_800B5E0C;
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[5];
    prim->clut = tex[D_801F6C20[(D_800B61CC >> 7) + (f->clut & 0x700)]];
    switch (func_8004ED7C(prim)) {
    case 1:
        t = D_800B63AC;
        *(u32 *)&t->uv0 = *(u32 *)&D_800B5E0C->uv0;
        *(u32 *)&t->uv1 = *(u32 *)&D_800B5E0C->uv1;
        *(u32 *)&t->uv2 = *(u32 *)&D_800B5E0C->uv2;
        *(s32 *)&t->x0 = D_800B5E0C->xy0;
        *(s32 *)&t->x1 = D_800B5E0C->xy1;
        *(s32 *)&t->x2 = D_800B5E0C->xy2;
        SetPolyFT3(t);
        SetShadeTex(t, 1);
        if (D_800B61CC < 0x58) {
            D_800B61CC = 0x58;
        }
        AddPrim(D_800B62CC + (D_800B61CC >> 3), t++);
        D_800B63AC = t;
        break;
    case 0:
        func_80035540((POLY_FT4 *)D_800B5E0C, (POLY_FT4 *)(D_800B5E0C + 1));
        AddPrim(D_800B62CC + (D_800B61CC >> 3), D_800B5E0C++);
        AddPrim(D_800B62CC + (D_800B61CC >> 3), D_800B5E0C++);
        break;
    }
}

void func_800351E8(Unk80030328_Face *f) {
    PackedFT4 *prim;
    HalfUvFT3 *t;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    D_800B61CC = RotTransPers4(f->v[0], f->v[1], f->v[2], f->v[3], &D_800B5E0C->xy2, &D_800B5E0C->xy3, &D_800B5E0C->xy1, &D_800B5E0C->xy0, &D_800B5CFC, &D_800B642C);
    if (D_800B642C & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B642C);
        RotTrans(f->v[1], &v1, &D_800B642C);
        RotTrans(f->v[2], &v2, &D_800B642C);
        RotTrans(f->v[3], &v3, &D_800B642C);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        func_800358C0(&D_800B5E0C->xy0, &v3);
        func_800358C0(&D_800B5E0C->xy1, &v2);
        func_800358C0(&D_800B5E0C->xy3, &v1);
        func_800358C0(&D_800B5E0C->xy2, &v0);
        D_800B61CC = v0.vz >> 2;
        if (D_800B61CC < 0x58) {
            D_800B61CC = 0x58;
        }
    }
    prim = D_800B5E0C;
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv1 = tex[0];
    prim->uv0 = tex[2];
    *(s16 *)&prim->uv3 = tex[4];
    *(s16 *)&prim->uv2 = tex[5];
    prim->tpage = tex[3];
    prim->clut = tex[(f->clut >> 8) + 12];
    switch (func_8004ED7C(prim)) {
    case 1:
        t = D_800B63AC;
        *(u32 *)&t->uv0 = *(u32 *)&D_800B5E0C->uv0;
        *(u32 *)&t->uv1 = *(u32 *)&D_800B5E0C->uv1;
        *(u32 *)&t->uv2 = *(u32 *)&D_800B5E0C->uv2;
        *(s32 *)&t->x0 = D_800B5E0C->xy0;
        *(s32 *)&t->x1 = D_800B5E0C->xy1;
        *(s32 *)&t->x2 = D_800B5E0C->xy2;
        SetPolyFT3(t);
        SetShadeTex(t, 1);
        if (D_800B61CC < 0x58) {
            D_800B61CC = 0x58;
        }
        AddPrim(D_800B62CC + (D_800B61CC >> 3), t++);
        D_800B63AC = t;
        break;
    case 0:
        func_80035540((POLY_FT4 *)D_800B5E0C, (POLY_FT4 *)(D_800B5E0C + 1));
        AddPrim(D_800B62CC + (D_800B61CC >> 3), D_800B5E0C++);
        AddPrim(D_800B62CC + (D_800B61CC >> 3), D_800B5E0C++);
        break;
    }
}

void func_80035540(POLY_FT4 *p, POLY_FT4 *q) {
    *(u32 *)&q->u0 = *(u32 *)&p->u0;
    *(u32 *)&q->u1 = *(u32 *)&p->u1;
    *(u16 *)&q->u3 = *(u16 *)&p->u3;
    *(u32 *)&q->x0 = *(u32 *)&p->x0;
    *(u32 *)&q->x3 = *(u32 *)&p->x3;
    *(u32 *)&q->x1 = *(u32 *)&p->x2;
    q->x2 = p->x2 = (p->x0 + p->x1 + p->x2 + p->x3) >> 2;
    q->y2 = p->y2 = (p->y0 + p->y1 + p->y2 + p->y3) >> 2;
    *(u16 *)&q->u1 = *(u16 *)&p->u2;
    q->u2 = p->u2 = (p->u0 + p->u1 + p->u2 + p->u3) >> 2;
    q->v2 = p->v2 = (p->v0 + p->v1 + p->v2 + p->v3) >> 2;
}

void func_80035638(POLY_FT4 *p, POLY_FT4 *q) {
    *(u32 *)&q->u2 = *(u32 *)&p->u2;
    *(u32 *)&q->u3 = *(u32 *)&p->u3;
    q->clut = p->clut;
    q->tpage = p->tpage;
    *(u32 *)&q->x2 = *(u32 *)&p->x2;
    *(u32 *)&q->x3 = *(u32 *)&p->x3;
    q->x0 = p->x2 = (p->x0 + p->x2 + 1) >> 1;
    q->y0 = p->y2 = (p->y0 + p->y2 + 1) >> 1;
    q->x1 = p->x3 = (p->x1 + p->x3 + 1) >> 1;
    q->y1 = p->y3 = (p->y1 + p->y3 + 1) >> 1;
    q->u0 = p->u2 = (p->u0 + p->u2) >> 1;
    q->v0 = p->v2 = (p->v0 + p->v2) >> 1;
    q->u1 = p->u3 = (p->u1 + p->u3) >> 1;
    q->v1 = p->v3 = (p->v1 + p->v3) >> 1;
}

void func_80035774(POLY_FT4 *p, POLY_FT4 *q) {
    *(u32 *)&q->u1 = *(u32 *)&p->u1;
    *(u32 *)&q->u3 = *(u32 *)&p->u3;
    q->clut = p->clut;
    q->tpage = p->tpage;
    *(u32 *)&q->x1 = *(u32 *)&p->x1;
    *(u32 *)&q->x3 = *(u32 *)&p->x3;
    q->x0 = p->x1 = (p->x0 + p->x1 + 1) >> 1;
    q->y0 = p->y1 = (p->y0 + p->y1 + 1) >> 1;
    q->x2 = p->x3 = (p->x3 + p->x2 + 1) >> 1;
    q->y2 = p->y3 = (p->y3 + p->y2 + 1) >> 1;
    q->u0 = p->u1 = (p->u0 + p->u1 + 1) >> 1;
    q->v0 = p->v1 = (p->v0 + p->v1 + 1) >> 1;
    q->u2 = p->u3 = (p->u3 + p->u2 + 1) >> 1;
    q->v2 = p->v3 = (p->v3 + p->v2 + 1) >> 1;
}

void func_800358C0(s32 *xy, VECTOR *v) {
    s16 *p = (s16 *)xy;
    s32 x;
    s32 y;

    if (v->vz < 16) {
        x = D_800B5E5C + v->vx * 16;
        y = D_800B5E64 + v->vy * 16 + D_800B6364;
    } else {
        x = D_800B5E5C + (v->vx << 8) / v->vz;
        y = D_800B5E64 + (v->vy << 8) / v->vz + D_800B6364;
    }
    if (x > 620) {
        x = 620;
    }
    if (x < -300) {
        x = -300;
    }
    if (y > 510) {
        y = 510;
    }
    if (y < -500) {
        y = -500;
    }
    p[0] = x;
    p[1] = y;
}

void func_800359E4(Unk80030328_Face *f) {
    HalfUvFT3 *prim = D_800B63AC;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    if ((u32)((u8 *)prim - D_800B6334) > 0xD7DF) {
        return;
    }
    D_800B61CC = RotTransPers3(f->v[2], f->v[1], f->v[0], (s32 *)&prim->x0, (s32 *)&prim->x1, (s32 *)&prim->x2, &D_800B5CFC, &D_800B642C);
    if (D_800B642C & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B642C);
        RotTrans(f->v[1], &v1, &D_800B642C);
        RotTrans(f->v[2], &v2, &D_800B642C);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0) {
            return;
        }
        func_800358C0((s32 *)&prim->x0, &v2);
        func_800358C0((s32 *)&prim->x1, &v1);
        func_800358C0((s32 *)&prim->x2, &v0);
        D_800B61CC = v0.vz >> 2;
        if (D_800B61CC < 0x58) {
            D_800B61CC = 0x58;
        }
    } else {
        if (prim->y0 > 0x1FE) {
            prim->y0 = 0x1FE;
        }
        if (prim->y0 < -0x1F4) {
            prim->y0 = -0x1F4;
        }
        if (prim->y1 > 0x1FE) {
            prim->y1 = 0x1FE;
        }
        if (prim->y1 < -0x1F4) {
            prim->y1 = -0x1F4;
        }
        if (prim->y2 > 0x1FE) {
            prim->y2 = 0x1FE;
        }
        if (prim->y2 < -0x1F4) {
            prim->y2 = -0x1F4;
        }
        if (prim->x0 > 0x26C) {
            prim->x0 = 0x26C;
        }
        if (prim->x0 < -0x12C) {
            prim->x0 = -0x12C;
        }
        if (prim->x1 > 0x26C) {
            prim->x1 = 0x26C;
        }
        if (prim->x1 < -0x12C) {
            prim->x1 = -0x12C;
        }
        if (prim->x2 > 0x26C) {
            prim->x2 = 0x26C;
        }
        if (prim->x2 < -0x12C) {
            prim->x2 = -0x12C;
        }
    }
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    prim->uv2 = tex[4];
    prim->clut = tex[(f->clut >> 8) + 12];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    AddPrim(D_800B62CC + (D_800B61CC >> 3), prim++);
    D_800B63AC = prim;
}

void func_80035CF0(Unk80030328_Face *f) {
    HalfUvFT3 *prim = D_800B63AC;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    if ((u32)((u8 *)prim - D_800B6334) > 0xD7DF) {
        return;
    }
    if (RotNclip3(f->v[2], f->v[1], f->v[0], (s32 *)&prim->x0, (s32 *)&prim->x1, (s32 *)&prim->x2, &D_800B5CFC, &D_800B61CC, &D_800B642C) <= 0) {
        return;
    }
    if (D_800B642C & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B642C);
        RotTrans(f->v[1], &v1, &D_800B642C);
        RotTrans(f->v[2], &v2, &D_800B642C);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0) {
            return;
        }
        func_800358C0((s32 *)&prim->x0, &v2);
        func_800358C0((s32 *)&prim->x1, &v1);
        func_800358C0((s32 *)&prim->x2, &v0);
        D_800B61CC = v0.vz >> 2;
        if (D_800B61CC < 0x58) {
            D_800B61CC = 0x58;
        }
    } else {
        if (prim->y0 > 0x1FE) {
            prim->y0 = 0x1FE;
        }
        if (prim->y0 < -0x1F4) {
            prim->y0 = -0x1F4;
        }
        if (prim->y1 > 0x1FE) {
            prim->y1 = 0x1FE;
        }
        if (prim->y1 < -0x1F4) {
            prim->y1 = -0x1F4;
        }
        if (prim->y2 > 0x1FE) {
            prim->y2 = 0x1FE;
        }
        if (prim->y2 < -0x1F4) {
            prim->y2 = -0x1F4;
        }
        if (prim->x0 > 0x26C) {
            prim->x0 = 0x26C;
        }
        if (prim->x0 < -0x12C) {
            prim->x0 = -0x12C;
        }
        if (prim->x1 > 0x26C) {
            prim->x1 = 0x26C;
        }
        if (prim->x1 < -0x12C) {
            prim->x1 = -0x12C;
        }
        if (prim->x2 > 0x26C) {
            prim->x2 = 0x26C;
        }
        if (prim->x2 < -0x12C) {
            prim->x2 = -0x12C;
        }
    }
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    prim->uv2 = tex[4];
    prim->clut = tex[(f->clut >> 8) + 12];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    AddPrim(D_800B62CC + (D_800B61CC >> 3), prim++);
    D_800B63AC = prim;
}

void func_80036008(Unk80030328_Face *f) {
    HalfUvFT3 *prim = D_800B63AC;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    if ((u32)((u8 *)prim - D_800B6334) > 0xD7DF) {
        return;
    }
    RotTransPers3(f->v[2], f->v[1], f->v[0], (s32 *)&prim->x0, (s32 *)&prim->x1, (s32 *)&prim->x2, &D_800B5CFC, &D_800B642C);
    if (D_800B642C & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B642C);
        RotTrans(f->v[1], &v1, &D_800B642C);
        RotTrans(f->v[2], &v2, &D_800B642C);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0) {
            return;
        }
        func_800358C0((s32 *)&prim->x0, &v2);
        func_800358C0((s32 *)&prim->x1, &v1);
        func_800358C0((s32 *)&prim->x2, &v0);
    } else {
        if (prim->y0 > 0x1FE) {
            prim->y0 = 0x1FE;
        }
        if (prim->y0 < -0x1F4) {
            prim->y0 = -0x1F4;
        }
        if (prim->y1 > 0x1FE) {
            prim->y1 = 0x1FE;
        }
        if (prim->y1 < -0x1F4) {
            prim->y1 = -0x1F4;
        }
        if (prim->y2 > 0x1FE) {
            prim->y2 = 0x1FE;
        }
        if (prim->y2 < -0x1F4) {
            prim->y2 = -0x1F4;
        }
        if (prim->x0 > 0x26C) {
            prim->x0 = 0x26C;
        }
        if (prim->x0 < -0x12C) {
            prim->x0 = -0x12C;
        }
        if (prim->x1 > 0x26C) {
            prim->x1 = 0x26C;
        }
        if (prim->x1 < -0x12C) {
            prim->x1 = -0x12C;
        }
        if (prim->x2 > 0x26C) {
            prim->x2 = 0x26C;
        }
        if (prim->x2 < -0x12C) {
            prim->x2 = -0x12C;
        }
    }
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    prim->uv2 = tex[4];
    prim->clut = tex[(f->clut >> 8) + 12];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    AddPrim(D_800B62CC + 0x3FB, prim++);
    D_800B63AC = prim;
}

void func_800362D4(Unk80030328_Face *f) {
    HalfUvFT3 *prim = D_800B63AC;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    if ((u32)((u8 *)prim - D_800B6334) > 0xD7DF) {
        return;
    }
    RotTransPers3(f->v[2], f->v[1], f->v[0], (s32 *)&prim->x0, (s32 *)&prim->x1, (s32 *)&prim->x2, &D_800B5CFC, &D_800B642C);
    if (D_800B642C & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B642C);
        RotTrans(f->v[1], &v1, &D_800B642C);
        RotTrans(f->v[2], &v2, &D_800B642C);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0) {
            return;
        }
        func_800358C0((s32 *)&prim->x0, &v2);
        func_800358C0((s32 *)&prim->x1, &v1);
        func_800358C0((s32 *)&prim->x2, &v0);
    } else {
        if (prim->y0 > 0x1FE) {
            prim->y0 = 0x1FE;
        }
        if (prim->y0 < -0x1F4) {
            prim->y0 = -0x1F4;
        }
        if (prim->y1 > 0x1FE) {
            prim->y1 = 0x1FE;
        }
        if (prim->y1 < -0x1F4) {
            prim->y1 = -0x1F4;
        }
        if (prim->y2 > 0x1FE) {
            prim->y2 = 0x1FE;
        }
        if (prim->y2 < -0x1F4) {
            prim->y2 = -0x1F4;
        }
        if (prim->x0 > 0x26C) {
            prim->x0 = 0x26C;
        }
        if (prim->x0 < -0x12C) {
            prim->x0 = -0x12C;
        }
        if (prim->x1 > 0x26C) {
            prim->x1 = 0x26C;
        }
        if (prim->x1 < -0x12C) {
            prim->x1 = -0x12C;
        }
        if (prim->x2 > 0x26C) {
            prim->x2 = 0x26C;
        }
        if (prim->x2 < -0x12C) {
            prim->x2 = -0x12C;
        }
    }
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    prim->uv2 = tex[4];
    prim->clut = tex[(f->clut >> 8) + 12];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    AddPrim(D_800B62CC + 0x3FC, prim++);
    D_800B63AC = prim;
}

void func_800365A0(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    D_800B61CC = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B642C);
    if (D_800B642C & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B642C);
        RotTrans(f->v[1], &v1, &D_800B642C);
        RotTrans(f->v[2], &v2, &D_800B642C);
        RotTrans(f->v[3], &v3, &D_800B642C);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        func_800358C0(&D_800B5E0C->xy0, &v3);
        func_800358C0(&D_800B5E0C->xy1, &v2);
        func_800358C0(&D_800B5E0C->xy3, &v1);
        func_800358C0(&D_800B5E0C->xy2, &v0);
        D_800B61CC = v0.vz >> 2;
        if (D_800B61CC < 0x58) {
            D_800B61CC = 0x58;
        }
    }
    prim = D_800B5E0C;
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[5];
    D_800B61CC = 0x1FD8;
    prim->clut = tex[(f->clut >> 8) + 12];
    func_80035540((POLY_FT4 *)prim, (POLY_FT4 *)(prim + 1));
    AddPrim(D_800B62CC + (D_800B61CC >> 3), D_800B5E0C++);
    AddPrim(D_800B62CC + (D_800B61CC >> 3), D_800B5E0C++);
}

void func_80036810(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    D_800B61CC = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B642C);
    if (D_800B642C & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B642C);
        RotTrans(f->v[1], &v1, &D_800B642C);
        RotTrans(f->v[2], &v2, &D_800B642C);
        RotTrans(f->v[3], &v3, &D_800B642C);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        func_800358C0(&D_800B5E0C->xy0, &v3);
        func_800358C0(&D_800B5E0C->xy1, &v2);
        func_800358C0(&D_800B5E0C->xy3, &v1);
        func_800358C0(&D_800B5E0C->xy2, &v0);
        D_800B61CC = v0.vz >> 2;
        if (D_800B61CC < 0x58) {
            D_800B61CC = 0x58;
        }
    }
    prim = D_800B5E0C;
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[5];
    D_800B61CC = 0x1FE0;
    prim->clut = tex[(f->clut >> 8) + 12];
    func_80035540((POLY_FT4 *)prim, (POLY_FT4 *)(prim + 1));
    AddPrim(D_800B62CC + (D_800B61CC >> 3), D_800B5E0C++);
    AddPrim(D_800B62CC + (D_800B61CC >> 3), D_800B5E0C++);
}

void func_80036A80(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    D_800B61CC = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B642C);
    if (D_800B642C & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B642C);
        RotTrans(f->v[1], &v1, &D_800B642C);
        RotTrans(f->v[2], &v2, &D_800B642C);
        RotTrans(f->v[3], &v3, &D_800B642C);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        func_800358C0(&D_800B5E0C->xy0, &v3);
        func_800358C0(&D_800B5E0C->xy1, &v2);
        func_800358C0(&D_800B5E0C->xy3, &v1);
        func_800358C0(&D_800B5E0C->xy2, &v0);
        D_800B61CC = v0.vz >> 2;
        if (D_800B61CC < 0x58) {
            D_800B61CC = 0x58;
        }
    }
    prim = D_800B5E0C;
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv1 = tex[0];
    prim->uv0 = tex[2];
    *(s16 *)&prim->uv3 = tex[4];
    *(s16 *)&prim->uv2 = tex[5];
    prim->tpage = tex[3];
    D_800B61CC = 0x1FD8;
    prim->clut = tex[(f->clut >> 8) + 12];
    func_80035540((POLY_FT4 *)prim, (POLY_FT4 *)(prim + 1));
    AddPrim(D_800B62CC + (D_800B61CC >> 3), D_800B5E0C++);
    AddPrim(D_800B62CC + (D_800B61CC >> 3), D_800B5E0C++);
}

void func_80036CFC(Unk80030328_Face *f) {
    PackedFT4 *prim;
    HalfUvFT3 *t;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    D_800B61CC = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B642C);
    if (D_800B642C & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B642C);
        RotTrans(f->v[1], &v1, &D_800B642C);
        RotTrans(f->v[2], &v2, &D_800B642C);
        RotTrans(f->v[3], &v3, &D_800B642C);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        func_800358C0(&D_800B5E0C->xy0, &v3);
        func_800358C0(&D_800B5E0C->xy1, &v2);
        func_800358C0(&D_800B5E0C->xy3, &v1);
        func_800358C0(&D_800B5E0C->xy2, &v0);
        D_800B61CC = v0.vz >> 2;
        if (D_800B61CC < 0x58) {
            D_800B61CC = 0x58;
        }
    }
    prim = D_800B5E0C;
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[5];
    prim->clut = tex[(f->clut >> 8) + 12];
    switch (func_8004ED7C(prim)) {
    case 1:
        t = D_800B63AC;
        *(u32 *)&t->uv0 = *(u32 *)&D_800B5E0C->uv0;
        *(u32 *)&t->uv1 = *(u32 *)&D_800B5E0C->uv1;
        *(u32 *)&t->uv2 = *(u32 *)&D_800B5E0C->uv2;
        *(s32 *)&t->x0 = D_800B5E0C->xy0;
        *(s32 *)&t->x1 = D_800B5E0C->xy1;
        *(s32 *)&t->x2 = D_800B5E0C->xy2;
        SetPolyFT3(t);
        SetShadeTex(t, 1);
        if (D_800B61CC < 0x58) {
            D_800B61CC = 0x58;
        }
        AddPrim(D_800B62CC + (D_800B61CC >> 3), t++);
        D_800B63AC = t;
        break;
    case 0:
        func_80035540((POLY_FT4 *)D_800B5E0C, (POLY_FT4 *)(D_800B5E0C + 1));
        AddPrim(D_800B62CC + (D_800B61CC >> 3), D_800B5E0C++);
        AddPrim(D_800B62CC + (D_800B61CC >> 3), D_800B5E0C++);
        break;
    }
}

void func_80037048(Unk80030328_Face *f) {
    PackedFT4 *prim;
    HalfUvFT3 *t;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    D_800B61CC = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B642C);
    if (D_800B642C & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B642C);
        RotTrans(f->v[1], &v1, &D_800B642C);
        RotTrans(f->v[2], &v2, &D_800B642C);
        RotTrans(f->v[3], &v3, &D_800B642C);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        func_800358C0(&D_800B5E0C->xy0, &v3);
        func_800358C0(&D_800B5E0C->xy1, &v2);
        func_800358C0(&D_800B5E0C->xy3, &v1);
        func_800358C0(&D_800B5E0C->xy2, &v0);
        D_800B61CC = v0.vz >> 2;
        if (D_800B61CC < 0x58) {
            D_800B61CC = 0x58;
        }
    }
    prim = D_800B5E0C;
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv1 = tex[0];
    prim->uv0 = tex[2];
    *(s16 *)&prim->uv3 = tex[4];
    *(s16 *)&prim->uv2 = tex[5];
    prim->tpage = tex[3];
    prim->clut = tex[(f->clut >> 8) + 12];
    switch (func_8004ED7C(prim)) {
    case 1:
        t = D_800B63AC;
        *(u32 *)&t->uv0 = *(u32 *)&D_800B5E0C->uv0;
        *(u32 *)&t->uv1 = *(u32 *)&D_800B5E0C->uv1;
        *(u32 *)&t->uv2 = *(u32 *)&D_800B5E0C->uv2;
        *(s32 *)&t->x0 = D_800B5E0C->xy0;
        *(s32 *)&t->x1 = D_800B5E0C->xy1;
        *(s32 *)&t->x2 = D_800B5E0C->xy2;
        SetPolyFT3(t);
        SetShadeTex(t, 1);
        if (D_800B61CC < 0x58) {
            D_800B61CC = 0x58;
        }
        AddPrim(D_800B62CC + (D_800B61CC >> 3), t++);
        D_800B63AC = t;
        break;
    case 0:
        func_80035540((POLY_FT4 *)D_800B5E0C, (POLY_FT4 *)(D_800B5E0C + 1));
        AddPrim(D_800B62CC + (D_800B61CC >> 3), D_800B5E0C++);
        AddPrim(D_800B62CC + (D_800B61CC >> 3), D_800B5E0C++);
        break;
    }
}

void func_800373A0(Unk80030328_Face *f) {
    PackedFT4 *prim;
    HalfUvFT3 *t;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    D_800B61CC = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B642C);
    if (D_800B642C & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B642C);
        RotTrans(f->v[1], &v1, &D_800B642C);
        RotTrans(f->v[2], &v2, &D_800B642C);
        RotTrans(f->v[3], &v3, &D_800B642C);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        func_800358C0(&D_800B5E0C->xy0, &v3);
        func_800358C0(&D_800B5E0C->xy1, &v2);
        func_800358C0(&D_800B5E0C->xy3, &v1);
        func_800358C0(&D_800B5E0C->xy2, &v0);
        D_800B61CC = v0.vz >> 2;
        if (D_800B61CC < 0x58) {
            D_800B61CC = 0x58;
        }
    }
    if (func_800857A8(D_800B5E0C->xy0, D_800B5E0C->xy1, D_800B5E0C->xy3) <= 0) {
        return;
    }
    prim = D_800B5E0C;
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[5];
    prim->clut = tex[(f->clut >> 8) + 12];
    switch (func_8004ED7C(prim)) {
    case 1:
        t = D_800B63AC;
        *(u32 *)&t->uv0 = *(u32 *)&D_800B5E0C->uv0;
        *(u32 *)&t->uv1 = *(u32 *)&D_800B5E0C->uv1;
        *(u32 *)&t->uv2 = *(u32 *)&D_800B5E0C->uv2;
        *(s32 *)&t->x0 = D_800B5E0C->xy0;
        *(s32 *)&t->x1 = D_800B5E0C->xy1;
        *(s32 *)&t->x2 = D_800B5E0C->xy2;
        SetPolyFT3(t);
        SetShadeTex(t, 1);
        if (D_800B61CC < 0x58) {
            D_800B61CC = 0x58;
        }
        AddPrim(D_800B62CC + (D_800B61CC >> 3), t++);
        D_800B63AC = t;
        break;
    case 0:
        func_80035540((POLY_FT4 *)D_800B5E0C, (POLY_FT4 *)(D_800B5E0C + 1));
        AddPrim(D_800B62CC + (D_800B61CC >> 3), D_800B5E0C++);
        AddPrim(D_800B62CC + (D_800B61CC >> 3), D_800B5E0C++);
        break;
    }
}

void func_80037714(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    D_800B61CC = RotTransPers4(f->v[0], f->v[1], f->v[2], f->v[3], &D_800B5E0C->xy2, &D_800B5E0C->xy3, &D_800B5E0C->xy1, &D_800B5E0C->xy0, &D_800B5CFC, &D_800B642C);
    if (D_800B642C & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B642C);
        RotTrans(f->v[1], &v1, &D_800B642C);
        RotTrans(f->v[2], &v2, &D_800B642C);
        RotTrans(f->v[3], &v3, &D_800B642C);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        func_800358C0(&D_800B5E0C->xy0, &v3);
        func_800358C0(&D_800B5E0C->xy1, &v2);
        func_800358C0(&D_800B5E0C->xy3, &v1);
        func_800358C0(&D_800B5E0C->xy2, &v0);
        D_800B61CC = v0.vz >> 2;
        if (D_800B61CC < 0x58) {
            D_800B61CC = 0x58;
        }
    }
    prim = D_800B5E0C;
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[5];
    D_800B61CC = 0x1FD8;
    prim->clut = tex[(f->clut >> 8) + 12];
    func_80035540((POLY_FT4 *)prim, (POLY_FT4 *)(prim + 1));
    AddPrim(D_800B62CC + (D_800B61CC >> 3), D_800B5E0C++);
    AddPrim(D_800B62CC + (D_800B61CC >> 3), D_800B5E0C++);
}

void func_80037984(Unk80030328_Face *f) {
    PackedFT4 *prim;
    HalfUvFT3 *t;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    D_800B61CC = RotTransPers4(f->v[0], f->v[1], f->v[2], f->v[3], &D_800B5E0C->xy2, &D_800B5E0C->xy3, &D_800B5E0C->xy1, &D_800B5E0C->xy0, &D_800B5CFC, &D_800B642C);
    if (D_800B642C & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B642C);
        RotTrans(f->v[1], &v1, &D_800B642C);
        RotTrans(f->v[2], &v2, &D_800B642C);
        RotTrans(f->v[3], &v3, &D_800B642C);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        func_800358C0(&D_800B5E0C->xy0, &v3);
        func_800358C0(&D_800B5E0C->xy1, &v2);
        func_800358C0(&D_800B5E0C->xy3, &v1);
        func_800358C0(&D_800B5E0C->xy2, &v0);
        D_800B61CC = v0.vz >> 2;
        if (D_800B61CC < 0x58) {
            D_800B61CC = 0x58;
        }
    }
    prim = D_800B5E0C;
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[5];
    prim->clut = tex[(f->clut >> 8) + 12];
    switch (func_8004ED7C(prim)) {
    case 1:
        t = D_800B63AC;
        *(u32 *)&t->uv0 = *(u32 *)&D_800B5E0C->uv0;
        *(u32 *)&t->uv1 = *(u32 *)&D_800B5E0C->uv1;
        *(u32 *)&t->uv2 = *(u32 *)&D_800B5E0C->uv2;
        *(s32 *)&t->x0 = D_800B5E0C->xy0;
        *(s32 *)&t->x1 = D_800B5E0C->xy1;
        *(s32 *)&t->x2 = D_800B5E0C->xy2;
        SetPolyFT3(t);
        SetShadeTex(t, 1);
        if (D_800B61CC < 0x58) {
            D_800B61CC = 0x58;
        }
        AddPrim(D_800B62CC + (D_800B61CC >> 3), t++);
        D_800B63AC = t;
        break;
    case 0:
        func_80035540((POLY_FT4 *)D_800B5E0C, (POLY_FT4 *)(D_800B5E0C + 1));
        AddPrim(D_800B62CC + (D_800B61CC >> 3), D_800B5E0C++);
        AddPrim(D_800B62CC + (D_800B61CC >> 3), D_800B5E0C++);
        break;
    }
}

void func_80037CD0(Unk80030328_Face *f) {
    VECTOR v[4];
    PackedFT4 *p;

    if (f->v[3] == (SVECTOR *)-1) {
        return;
    }
    RotTrans(f->v[0], &v[0], &D_800B642C);
    RotTrans(f->v[1], &v[1], &D_800B642C);
    RotTrans(f->v[2], &v[2], &D_800B642C);
    RotTrans(f->v[3], &v[3], &D_800B642C);
    if (v[0].vz < 0 && v[1].vz < 0 && v[2].vz < 0 && v[3].vz < 0) {
        return;
    }
    func_800358C0(&D_800B5E0C->xy0, &v[3]);
    func_800358C0(&D_800B5E0C->xy1, &v[2]);
    func_800358C0(&D_800B5E0C->xy3, &v[1]);
    func_800358C0(&D_800B5E0C->xy2, &v[0]);
    if (func_800857A8(D_800B5E0C->xy0, D_800B5E0C->xy1, D_800B5E0C->xy2) <= 0) {
        return;
    }
    D_800B61CC = v[0].vz >> 2;
    if (D_800B61CC < 0x58) {
        D_800B61CC = 0x58;
    }
    if (D_800B61CC > 0x2000) {
        return;
    }
    p = D_800B5E0C;
    D_800B5E0C = p + 1;
    AddPrim(D_800B62CC + (D_800B61CC >> 3), p);
}

void func_80037E70(Unk80030328_Face *f, PackedFT3 *prim) {
    VECTOR a;
    VECTOR b;
    VECTOR c;

    RotTrans(f->v[0], &a, &D_800B642C);
    RotTrans(f->v[1], &b, &D_800B642C);
    RotTrans(f->v[2], &c, &D_800B642C);
    if (a.vz < 0 && b.vz < 0 && c.vz < 0) {
        return;
    }
    func_800358C0(&prim->xy0, &c);
    func_800358C0(&prim->xy1, &b);
    func_800358C0(&prim->xy2, &a);
    if (func_800857A8(prim->xy0, prim->xy1, prim->xy2) > 0) {
        D_800B61CC = a.vz >> 2;
        if (D_800B61CC < 0x58) {
            D_800B61CC = 0x58;
        }
        if (D_800B61CC <= 0x2000) {
            SetPolyFT3(prim);
            SetShadeTex(prim, 1);
            AddPrim(D_800B62CC + (D_800B61CC >> 3), prim++);
            D_800B63AC = prim;
        }
    }
}

void func_80037FC8(Unk80030328_Face *f) {
    VECTOR a;
    VECTOR b;
    VECTOR c;
    VECTOR d;

    if (f->v[3] == (SVECTOR *)-1) {
        return;
    }
    RotTrans(f->v[0], &a, &D_800B642C);
    RotTrans(f->v[1], &b, &D_800B642C);
    RotTrans(f->v[2], &c, &D_800B642C);
    RotTrans(f->v[3], &d, &D_800B642C);
    if (a.vz < 0 && b.vz < 0 && c.vz < 0 && d.vz < 0) {
        return;
    }
    func_800358C0(&D_800B5E0C->xy0, &d);
    func_800358C0(&D_800B5E0C->xy1, &c);
    func_800358C0(&D_800B5E0C->xy3, &b);
    func_800358C0(&D_800B5E0C->xy2, &a);
    D_800B61CC = a.vz >> 2;
    if (D_800B61CC < 0x58) {
        D_800B61CC = 0x58;
    }
    if (D_800B61CC <= 0x2000) {
        AddPrim(D_800B62CC + (D_800B61CC >> 3), D_800B5E0C++);
    }
}

void func_80038140(Unk80021854_Prim *q, s16 z) {
    PackedFT4 *prim = D_800B63AC;
    SVECTOR **f = (SVECTOR **)q;
    u16 *tex;
    u8 c;
    u32 uv;

    RotTransPers4(f[3], f[2], f[1], f[0], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &D_800B5CFC, &D_800B642C);
    tex = (u16 *)((u8 *)D_8018CDD4 + *(u16 *)&f[4]);
    *(u32 *)&prim->uv0 = *(u32 *)tex;
    SetPolyFT4(prim);
    if (D_800B640C < 12) {
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 6);
        prim->r0 = 0x20;
        prim->g0 = 0x20;
        prim->b0 = 0x20;
        SetShadeTex(prim, 0);
    } else {
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->r0 = 0x40;
        prim->g0 = 0x40;
        prim->b0 = 0x40;
        SetShadeTex(prim, 0);
    }
    prim->uv2 = tex[4];
    prim->uv3 = tex[6];
    SetSemiTrans(prim, 1);
    if (D_800B642C & ~0x1FFF) {
        func_80037CD0((Unk80030328_Face *)q);
        return;
    }
    AddPrim(D_800B62CC + z, prim++);
    D_800B63AC = prim;
}

extern void func_80037CD0(Unk80030328_Face *f);

void func_800382A8(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    D_800B61CC = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B642C);
    prim = D_800B5E0C;
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    *(u32 *)&prim->uv0 = *(u32 *)tex;
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[5];
    if (D_800B642C & ~0x1FFF) {
        func_80037CD0(f);
    } else if (D_800B61CC > 0x40) {
        D_800B5E0C = prim + 1;
        AddPrim(D_800B62CC + ((D_800B61CC - 0x40) >> 3), prim);
    } else {
        D_800B5E0C = prim + 1;
        AddPrim(D_800B62CC + 3, prim);
    }
}

void func_800383E8(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B61CC, &D_800B642C) > 0) {
        prim = D_800B5E0C;
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        *(u32 *)&prim->uv0 = *(u32 *)tex;
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[5];
        if (D_800B642C & ~0x1FFF) {
            func_80037CD0(f);
        } else if (D_800B61CC > 0x40) {
            D_800B5E0C = prim + 1;
            AddPrim(D_800B62CC + ((D_800B61CC - 0x40) >> 3), prim);
        } else {
            D_800B5E0C = prim + 1;
            AddPrim(D_800B62CC + 3, prim);
        }
    } else if (D_800B642C & ~0x1FFF) {
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        *(u32 *)&D_800B5E0C->uv0 = *(u32 *)tex;
        *(u32 *)&D_800B5E0C->uv1 = *(u32 *)(tex + 2);
        *(s16 *)&D_800B5E0C->uv2 = tex[4];
        *(s16 *)&D_800B5E0C->uv3 = tex[5];
        func_80037CD0(f);
    }
}

void func_800385AC(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy1, &D_800B5E0C->xy0, &D_800B5E0C->xy2, &D_800B5E0C->xy3, &D_800B5CFC, &D_800B61CC, &D_800B642C) > 0) {
        prim = D_800B5E0C;
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        *(u32 *)&prim->uv0 = *(u32 *)tex;
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[5];
        if (D_800B642C & ~0x1FFF) {
            func_80037CD0(f);
        } else if (D_800B61CC > 0x40) {
            D_800B5E0C = prim + 1;
            AddPrim(D_800B62CC + ((D_800B61CC - 0x40) >> 3), prim);
        } else {
            D_800B5E0C = prim + 1;
            AddPrim(D_800B62CC + 3, prim);
        }
    } else if (D_800B642C & ~0x1FFF) {
        RotTransPers4(f->v[0], f->v[1], f->v[2], f->v[3], &D_800B5E0C->xy2, &D_800B5E0C->xy3, &D_800B5E0C->xy1, &D_800B5E0C->xy0, &D_800B5CFC, &D_800B642C);
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        *(u32 *)&D_800B5E0C->uv0 = *(u32 *)tex;
        *(u32 *)&D_800B5E0C->uv1 = *(u32 *)(tex + 2);
        *(s16 *)&D_800B5E0C->uv2 = tex[4];
        *(s16 *)&D_800B5E0C->uv3 = tex[5];
        func_80037CD0(f);
    }
}

typedef struct {
    u8 r, g, b, pad;
} Unk800B57A4;

typedef struct {
    u32 tag;
    u32 code[2];
} Unk800387C8_Twin;

extern Unk800B57A4 D_800B57A4;
extern RECT D_800B5794;
extern RECT D_800B579C;

void func_800387C8(Unk80030328_Face *f) {
    PackedFT4 *prim;
    PackedFT4 *base = D_800B5E0C;
    Unk800B57A4 unused = D_800B57A4;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;
    Unk800387C8_Twin *tw;
    POLY_FT4 *ft;
    POLY_F4 *f4;
    u16 *tex;
    s32 u;
    s32 v;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B61CC, &D_800B642C) > 0) {
        if (D_800B642C & ~0x1FFF) {
            return;
        }
    } else {
        if (!(D_800B642C & ~0x1FFF)) {
            return;
        }
        RotTrans(f->v[0], &v0, &D_800B642C);
        RotTrans(f->v[1], &v1, &D_800B642C);
        RotTrans(f->v[2], &v2, &D_800B642C);
        RotTrans(f->v[3], &v3, &D_800B642C);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        func_800358C0(&D_800B5E0C->xy0, &v3);
        func_800358C0(&D_800B5E0C->xy1, &v2);
        func_800358C0(&D_800B5E0C->xy3, &v1);
        func_800358C0(&D_800B5E0C->xy2, &v0);
        if (func_800857A8(D_800B5E0C->xy0, D_800B5E0C->xy1, D_800B5E0C->xy2) <= 0) {
            return;
        }
    }
    if (D_800B61CC > 0x2000) {
        return;
    }
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim = D_800B5E0C;
    *(u32 *)&prim->uv0 = *(u32 *)tex;
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[5];
    if (D_800B61CC > 0x40) {
        D_800B5E0C = prim + 1;
        AddPrim(D_800B62CC + ((D_800B61CC - 0x40) >> 3), prim);
    } else {
        D_800B5E0C = prim + 1;
        AddPrim(D_800B62CC + 3, prim);
    }
    tw = D_800B63AC;
    SetTexWindow(tw, &D_800B5794);
    if (D_800B61CC > 0x40) {
        AddPrim(D_800B62CC + ((D_800B61CC - 0x40) >> 3), tw++);
    } else {
        AddPrim(D_800B62CC + 3, tw++);
    }
    ft = (POLY_FT4 *)tw;
    *(s32 *)&ft->x0 = base->xy2;
    *(s32 *)&ft->x1 = base->xy0;
    *(s32 *)&ft->x2 = base->xy3;
    *(s32 *)&ft->x3 = base->xy1;
    *(u32 *)&ft->u0 = *(u32 *)&D_8018CDD4[632].u0;
    *(u32 *)&ft->u1 = *(u32 *)&D_8018CDD4[632].u1c;
    *(u16 *)&ft->u2 = *(u16 *)&D_8018CDD4[632].u2;
    *(u16 *)&ft->u3 = *(u16 *)&D_8018CDD4[632].u3;
    PushMatrix();
    SetRotMatrix(&D_801F832C);
    SetTransMatrix(&D_801F832C);
    RotTrans(f->v[0], &D_801F76D0, &D_800B642C);
    u = ((D_801F76D0.vx >> 3) & ~0x3F) - 0x80;
    v = ((D_801F76D0.vz >> 3) & ~0x3F) - 0x80;
    ft->u0 = (D_801F76D0.vx >> 3) - u;
    ft->v0 = (D_801F76D0.vz >> 3) - v;
    RotTrans(f->v[3], &D_801F76D0, &D_800B642C);
    ft->u1 = (D_801F76D0.vx >> 3) - u;
    ft->v1 = (D_801F76D0.vz >> 3) - v;
    RotTrans(f->v[2], &D_801F76D0, &D_800B642C);
    ft->u3 = (D_801F76D0.vx >> 3) - u;
    ft->v3 = (D_801F76D0.vz >> 3) - v;
    RotTrans(f->v[1], &D_801F76D0, &D_800B642C);
    ft->u2 = (D_801F76D0.vx >> 3) - u;
    ft->v2 = (D_801F76D0.vz >> 3) - v;
    SetPolyFT4(ft);
    SetShadeTex(ft, 0);
    ft->r0 = 0x40;
    ft->g0 = 0x40;
    ft->b0 = 0x40;
    SetSemiTrans(ft, 1);
    if (D_800B61CC > 0x40) {
        AddPrim(D_800B62CC + ((D_800B61CC - 0x40) >> 3), ft++);
    } else {
        AddPrim(D_800B62CC + 3, ft++);
    }
    PopMatrix();
    tw = (Unk800387C8_Twin *)ft;
    SetTexWindow(tw, &D_800B579C);
    if (D_800B61CC > 0x40) {
        AddPrim(D_800B62CC + ((D_800B61CC - 0x40) >> 3), tw++);
    } else {
        AddPrim(D_800B62CC + 3, tw++);
    }
    f4 = (POLY_F4 *)tw;
    SetPolyF4(f4);
    f4->r0 = D_800B61BC[0];
    f4->g0 = D_800B61BC[1];
    f4->b0 = D_800B61BC[2];
    *(s32 *)&f4->x0 = base->xy0;
    *(s32 *)&f4->x1 = base->xy1;
    *(s32 *)&f4->x2 = base->xy2;
    *(s32 *)&f4->x3 = base->xy3;
    if (D_800B61CC > 0x40) {
        AddPrim(D_800B62CC + ((D_800B61CC - 0x40) >> 3), f4++);
    } else {
        AddPrim(D_800B62CC + 3, f4++);
    }
    D_800B63AC = f4;
}

INCLUDE_SDATA("asm/dh3/nonmatchings/gfx/draw", D_800B5794);

INCLUDE_SDATA("asm/dh3/nonmatchings/gfx/draw", D_800B579C);

INCLUDE_SDATA("asm/dh3/nonmatchings/gfx/draw", D_800B57A4);

INCLUDE_SDATA("asm/dh3/nonmatchings/gfx/draw", D_800B57A8);

INCLUDE_SDATA("asm/dh3/nonmatchings/gfx/draw", D_800B57B0);

INCLUDE_SDATA("asm/dh3/nonmatchings/gfx/draw", D_800B57B8);

extern void func_80083C68(s32 *sz0, s32 *sz1, s32 *sz2);
extern void func_80037E70(Unk80030328_Face *f, PackedFT3 *prim);

void func_80038E58(Unk80030328_Face *f) {
    PackedFT3 *prim = D_800B63AC;
    u16 *tex;

    D_800B61CC = RotTransPers3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B5CFC, &D_800B642C);
    if (D_800B642C & ~0x1FFF) {
        func_80037E70(f, prim);
        return;
    }
    func_80083C68(&D_800B6014, &D_800B601C, &D_800B602C);
    D_800B61CC = (D_800B6014 + D_800B601C + D_800B602C) / 12;
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    *(u32 *)&prim->uv0 = *(u32 *)tex;
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    prim->uv2 = tex[4];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    if (D_800B61CC > 0x40) {
        AddPrim(D_800B62CC + ((D_800B61CC - 0x40) >> 3), prim++);
    } else {
        AddPrim(D_800B62CC + 3, prim++);
    }
    D_800B63AC = prim;
}

void func_8003900C(Unk80030328_Face *f) {
    PackedFT3 *prim = D_800B63AC;
    u16 *tex;

    if (RotNclip3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B5CFC, &D_800B61CC, &D_800B642C) > 0) {
        if (D_800B642C & ~0x1FFF) {
            func_80037E70(f, prim);
            return;
        }
        func_80083C68(&D_800B6014, &D_800B601C, &D_800B602C);
        D_800B61CC = (D_800B6014 + D_800B601C + D_800B602C) / 12;
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        *(u32 *)&prim->uv0 = *(u32 *)tex;
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        if (D_800B61CC > 0x40) {
            AddPrim(D_800B62CC + ((D_800B61CC - 0x40) >> 3), prim++);
        } else {
            AddPrim(D_800B62CC + 3, prim++);
        }
        D_800B63AC = prim;
    }
}

void func_800391CC(void) {
}

void func_800391F4();

void func_800391D4(void) {
    func_800391F4();
}

extern s16 D_800B600C;
extern s16 D_800B5FF4;
extern s16 D_800B6444;
extern s16 D_800B669C;
extern u16 D_80092238[];

typedef struct {
    SVECTOR *v[3];
} Unk800391F4;

void func_800391F4(Unk800391F4 *f) {
    POLY_FT4 *prim;
    u16 *tex;
    s32 dx;
    s32 dy;
    s32 len;
    s32 scale;
    s32 a;
    s32 b;

    if (D_800B613C == 7) {
        return;
    }
    D_800B61CC = RotTransPers(f->v[0], (s32 *)&D_800B5E0C->xy0, &D_800B5CFC, &D_800B642C);
    D_800B6014 = D_800B61CC * 4;
    if (D_800B642C & ~0x1FFF) {
        return;
    }
    if (D_800B6014 < 0x40) {
        return;
    }
    if (D_800B6014 > 0x1770) {
        return;
    }
    if (D_800B669C == 0) {
        if (D_800B6014 > 0x1000) {
            D_800B669C = -1;
            D_800B6014 = RotTransPers(&D_800B5A74, (s32 *)&D_800B5E0C->xy1, &D_800B5CFC, &D_800B642C) * 4;
        }
        PushMatrix();
        SetRotMatrix(&D_8018CB20);
        RotTrans(f->v[1], &D_801F76D0, &D_800B642C);
        RotTrans(f->v[2], &D_801F83D4, &D_800B642C);
        PopMatrix();
        dx = D_801F76D0.vx - D_801F83D4.vx;
        dy = D_801F76D0.vy - D_801F83D4.vy;
        len = SquareRoot0(dx * dx + dy * dy);
        if (len == 0) {
            return;
        }
        scale = (u16)f->v[0]->pad / D_800B6014;
        a = dx * scale / len;
        b = dy * scale / len;
        len = len * 63 >> 12;
        if (len > 63) {
            len = 63;
        }
        if (len < 0) {
            len = 0;
        }
        D_800B6444 = D_80092238[len];
        if (D_801F76D0.vz - D_801F83D4.vz > 0) {
            D_800B600C = -b - a;
            D_800B5FF4 = b - a;
        } else {
            D_800B600C = b + a;
            D_800B5FF4 = a - b;
        }
        if (D_800B61A4->unkA != 0) {
            D_800B5FF4 <<= 2;
            D_800B600C <<= 2;
        }
    }
    prim = (POLY_FT4 *)D_800B5E0C;
    prim->x1 = prim->x0 + D_800B5FF4;
    prim->y1 = prim->y0 + D_800B600C;
    prim->x2 = prim->x0 - D_800B5FF4;
    prim->y2 = prim->y0 - D_800B600C;
    prim->x3 = prim->x0 + D_800B600C;
    prim->y3 = prim->y0 - D_800B5FF4;
    prim->x0 -= D_800B600C;
    prim->y0 += D_800B5FF4;
    tex = (u16 *)((u8 *)D_8018CDD4 + D_800B6444);
    *(u32 *)&prim->u0 = *(u32 *)tex;
    *(u32 *)&prim->u1 = *(u32 *)(tex + 2);
    *(u16 *)&prim->u2 = tex[4];
    *(u16 *)&prim->u3 = tex[5];
    D_800B61CC += 0x40;
    if (D_800B61CC > 0x40) {
        D_800B5E0C = (PackedFT4 *)(prim + 1);
        AddPrim(D_800B62CC + ((D_800B61CC - 0x40) >> 3), prim);
    } else {
        D_800B5E0C = (PackedFT4 *)(prim + 1);
        AddPrim(D_800B62CC + 3, prim);
    }
}

extern s16 D_800B57A8[];
extern u16 D_800B57B0[];
extern u16 D_800B57B8[];

void func_80039654(s32 size, s32 x, s32 y, s32 col) {
    POLY_FT4 *prim = D_800B63AC;
    Unk8018CDD4 *tex;
    s16 i = 1;
    s16 j;

    do {
        j = 3;
        do {
            prim->x2 = prim->x0 = x + size * D_800B57B0[j];
            prim->y1 = prim->y0 = y + size * D_800B57B8[j];
            prim->x3 = prim->x1 = x + size + size * D_800B57B0[j];
            prim->y3 = prim->y2 = y + size + size * D_800B57B8[j];
            if (i != 0) {
                tex = &D_8018CDD4[D_800B57A8[j]];
                *(u32 *)&prim->u0 = *(u32 *)&tex->u0;
                *(u32 *)&prim->u1 = *(u32 *)&tex->u1c;
                *(u16 *)&prim->u2 = *(u16 *)&tex->u2;
                *(u16 *)&prim->u3 = *(u16 *)&tex->u3;
                prim->r0 = col;
                prim->g0 = col;
                prim->b0 = col;
            } else {
                tex = &D_8018CDD4[D_800B57A8[j]];
                *(u32 *)&prim->u0 = *(u32 *)&tex->u0;
                *(u32 *)&prim->u1 = *(u32 *)&tex->u1b;
                *(u16 *)&prim->u2 = *(u16 *)&tex->u2;
                *(u16 *)&prim->u3 = *(u16 *)&tex->u3;
                prim->clut = D_8018CDD4[D_800B57A8[j]].clut2;
                prim->r0 = col;
                prim->g0 = col;
                prim->b0 = col;
            }
            SetPolyFT4(prim);
            SetShadeTex(prim, 0);
            SetSemiTrans(prim, 1);
            AddPrim(D_800B62CC + 2, prim++);
        } while (j--);
    } while (i--);
    D_800B63AC = prim;
}

extern s16 D_800B57A8[];
extern u16 D_800B57B0[];
extern u16 D_800B57B8[];

void func_800398E0(size, x, y)
u16 size;
s16 x;
s16 y;
{
    s16 i = 3;
    POLY_FT4 *p;
    u16 *tex;

    do {
        p = (POLY_FT4 *)D_800B5E0C;
        p->x2 = p->x0 = x + size * D_800B57B0[i];
        p->y1 = p->y0 = y + size * D_800B57B8[i];
        p->x3 = p->x1 = x + size + size * D_800B57B0[i];
        p->y3 = p->y2 = y + size + size * D_800B57B8[i];
        tex = (u16 *)&D_8018CDD4[D_800B57A8[i]];
        *(u32 *)&p->u0 = *(u32 *)tex;
        *(u32 *)&p->u1 = *(u32 *)(tex + 8);
        *(u16 *)&p->u2 = tex[4];
        *(u16 *)&p->u3 = tex[5];
        D_800B5E0C = (PackedFT4 *)(p + 1);
        AddPrim(D_800B62CC + 2, p);
    } while (i--);
}

extern s16 D_800923A8[];

typedef struct {
    SVECTOR v[4];
    u16 unk20;
    u16 unk22;
    u8 pad24[8];
    u16 unk2C;
    s16 unk2E;
    s16 unk30;
    s16 unk32;
    u8 pad34[0xBE];
    s16 unkF2;
    s16 unkF4;
    u16 unkF6;
} Unk80039A78;

void func_80039654(s32 size, s32 x, s32 y, s32 col);
void func_800398E0();

s32 func_80039A78(s16 ang, s16 alpha) {
    Unk80039A78 *p = (Unk80039A78 *)D_800B604C->vals;
    VECTOR t;
    SVECTOR r;
    POLY_FT4 *prim;
    s16 x;
    s16 y;
    s16 z;
    s16 h;
    s16 c;
    s32 a;
    s16 d;

    if (D_800B613C == 7 || (u8 *)D_800B63AC - D_800B6334 > 0xD66FU) {
        return 0;
    }
    p->unk32 = 1;
    x = func_80071B7C(p->unk2C, 0x1E0, p->unkF2);
    y = func_80071B7C(p->unk2E, 0xA0, p->unkF2);
    z = func_80071B7C(p->unk30, 0x15C, p->unkF2);
    prim = D_800B63AC;
    h = x * 2 / 3;
    p->v[0].vx = -x >> 5;
    p->v[0].vy = -h;
    p->v[0].vz = 0;
    p->v[1].vx = x >> 5;
    p->v[1].vy = -h;
    p->v[1].vz = 0;
    p->v[2].vx = x >> 5;
    p->v[2].vy = h >> 3;
    p->v[2].vz = 0;
    p->v[3].vx = -x >> 5;
    p->v[3].vy = h >> 3;
    p->v[3].vz = 0;
    t.vx = y - D_800B5E5C;
    t.vy = z - (D_800B5E64 + D_800B6364);
    t.vz = 0x100;
    func_80084978(&D_801FA428, &t);
    c = func_80071B7C(0x80, alpha, p->unkF2);
    r.vx = 0;
    r.vy = 0;
    r.vz = (ang << 12) / (p->unk20 * p->unk22);
    r.vz = r.vz / p->unk22;
    r.vz = r.vz * p->unk22;
    RotMatrix(&r, &D_801FA428);
    SetRotMatrix(&D_801FA428);
    SetTransMatrix(&D_801FA428);
    RotTransPers4(&p->v[0], &p->v[1], &p->v[2], &p->v[3], (s32 *)&prim->x0, (s32 *)&prim->x1, (s32 *)&prim->x3, (s32 *)&prim->x2, &D_800B5CFC, &D_800B642C);
    SetPolyFT4(prim);
    if (p->unkF2 != 0 && D_800923A8[D_800B66DC] != 0) {
        *(u32 *)&prim->u0 = *(u32 *)&D_8018CDD4[583].u0;
        *(u32 *)&prim->u1 = *(u32 *)&D_8018CDD4[583].u1;
        *(u16 *)&prim->u2 = *(u16 *)&D_8018CDD4[583].u2;
        *(u16 *)&prim->u3 = *(u16 *)&D_8018CDD4[583].u3;
    } else {
        *(u32 *)&prim->u0 = *(u32 *)&D_8018CDD4[583].u0;
        *(u32 *)&prim->u1 = *(u32 *)&D_8018CDD4[583].u1b;
        *(u16 *)&prim->u2 = *(u16 *)&D_8018CDD4[583].u2;
        *(u16 *)&prim->u3 = *(u16 *)&D_8018CDD4[583].u3;
    }
    SetShadeTex(prim, 0);
    SetSemiTrans(prim, 1);
    prim->r0 = c;
    prim->g0 = c;
    prim->b0 = c;
    AddPrim(D_800B62CC + 2, prim++);
    p->v[0].vx = -x >> 7;
    p->v[1].vx = x >> 7;
    p->v[2].vx = x >> 7;
    p->v[3].vx = -x >> 7;
    r.vx = 0;
    r.vy = 0;
    a = (ang % p->unk20 << 12) / p->unk20;
    d = ((p->unkF6 - a) << 20) >> 22;
    p->unkF6 = (a - d) & 0xFFF;
    if (p->unkF2 != 0x1000) {
        p->unkF6 = a;
        p->unkF4 = 0;
    }
    r.vz = p->unkF6;
    RotMatrix(&r, &D_801FA428);
    SetRotMatrix(&D_801FA428);
    SetTransMatrix(&D_801FA428);
    RotTransPers4(&p->v[0], &p->v[1], &p->v[2], &p->v[3], (s32 *)&prim->x0, (s32 *)&prim->x1, (s32 *)&prim->x3, (s32 *)&prim->x2, &D_800B5CFC, &D_800B642C);
    SetPolyFT4(prim);
    if (p->unkF2 != 0 && D_800923A8[D_800B66DC] != 0) {
        *(u32 *)&prim->u0 = *(u32 *)&D_8018CDD4[583].u0;
        *(u32 *)&prim->u1 = *(u32 *)&D_8018CDD4[583].u1;
        *(u16 *)&prim->u2 = *(u16 *)&D_8018CDD4[583].u2;
        *(u16 *)&prim->u3 = *(u16 *)&D_8018CDD4[583].u3;
    } else {
        *(u32 *)&prim->u0 = *(u32 *)&D_8018CDD4[583].u0;
        *(u32 *)&prim->u1 = *(u32 *)&D_8018CDD4[583].u1b;
        *(u16 *)&prim->u2 = *(u16 *)&D_8018CDD4[583].u2;
        *(u16 *)&prim->u3 = *(u16 *)&D_8018CDD4[583].u3;
    }
    SetShadeTex(prim, 0);
    SetSemiTrans(prim, 1);
    prim->r0 = c;
    prim->g0 = c;
    prim->b0 = c;
    AddPrim(D_800B62CC + 2, prim++);
    D_800B63AC = prim;
    y -= x;
    z -= x;
    c = func_80071B7C(0x80, -0x40, p->unkF2);
    if (c < 0) {
        c = 0;
    }
    if (p->unkF2 == 0) {
        func_800398E0(x, y, z);
    } else if (p->unkF2 != 0x1000) {
        func_80039654(x, y, z, c);
    }
    return -(ang == 0);
}
