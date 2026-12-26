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
extern SVECTOR gZeroVec;
extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);
Unk80030328_Face *drawFadedQuads(u8 n, Unk80030328_Face *f);
Unk80030328_Face *drawQuads(u8 n, Unk80030328_Face *f);
Unk80030328_Face *drawQuadsTwoSidedBack(u8 n, Unk80030328_Face *f);
#ifdef NON_MATCHING
Unk80030328_Face *drawFadedQuadsTwoSided(u8 n, Unk80030328_Face *f);
#endif
extern s16 gUprightAxesSet;
extern s32 gSz0;
extern void ReadSZfifo4(s32 *sz0, s32 *sz1, s32 *sz2, s32 *sz3);
extern VECTOR gTempVec2;
extern s16 gDrawView;
extern s16 gLoadedLevel;
extern VECTOR gTempPos3;
s16 randRange(s32);
extern s32 gFlipCount;
extern s16 gModelLight1;
extern s16 gModelLight2;
extern void *gNextPrim;
extern s16 gTrafficLightA;
extern s16 gTrafficLightB;
extern u8 gSkyMidColor[];
extern s16 gTexAnimOffsets[];
extern s16 gTexAnimFrame;
extern u8 gDepthClutTable[];
extern s16 gTextOt;

Unk80030328_Face *drawQuads(u8 n, Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    while (n--) {
        if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gOtz, &gGteFlag) > 0) {
            prim = gNextRawFT4;
            tex = (u16 *)((u8 *)gTexInfo + f->tex);
            prim->uv0 = tex[0];
            *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
            *(s16 *)&prim->uv2 = tex[4];
            *(s16 *)&prim->uv3 = tex[5];
            prim->clut = tex[(f->clut >> 8) + 12];
            gNextRawFT4 = prim + 1;
            AddPrim(gCurOt + (gOtz >> 3), prim);
        }
        f++;
    }
    return f;
}

Unk80030328_Face *drawQuadsTwoSidedBack(u8 n, Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    while (n--) {
        gOtz = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gGteFlag);
        prim = gNextRawFT4;
        tex = (u16 *)((u8 *)gTexInfo + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[5];
        prim->clut = tex[(f->clut >> 8) + 12];
        gNextRawFT4 = prim + 1;
        AddPrim(gCurOt + 0x3FB, prim);
        f++;
    }
    return f;
}

void drawQuad(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gOtz, &gGteFlag) > 0) {
        prim = gNextRawFT4;
        tex = (u16 *)((u8 *)gTexInfo + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[5];
        gNextRawFT4 = prim + 1;
        prim->clut = tex[(f->clut >> 8) + 12];
        AddPrim(gCurOt + (gOtz >> 3), prim);
    }
}

void drawQuad2(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gOtz, &gGteFlag) > 0 && !(gGteFlag & ~0x1FFF)) {
        prim = gNextRawFT4;
        tex = (u16 *)((u8 *)gTexInfo + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
        prim->uv2 = tex[4];
        prim->uv3 = tex[5];
        prim->clut = tex[(f->clut >> 8) + 12];
        gOtz -= 0x40;
        if (gOtz < 0x58) {
            gOtz = 0x58;
        }
        gNextRawFT4 = prim + 1;
        AddPrim(gCurOt + (gOtz >> 3), prim);
    }
}

void drawQuadTwoSided(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    gOtz = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gGteFlag);
    if (!(gGteFlag & ~0x1FFF)) {
        gOtz -= 0x40;
        if (gOtz < 0x58) {
            gOtz = 0x58;
        }
        prim = gNextRawFT4;
        tex = (u16 *)((u8 *)gTexInfo + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[5];
        gNextRawFT4 = prim + 1;
        prim->clut = tex[(f->clut >> 8) + 12];
        AddPrim(gCurOt + (gOtz >> 3), prim);
    }
}

u8 getGlowShade(s32 z) {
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

extern s32 gSz0;

extern void ReadSZfifo4(s32 *sz0, s32 *sz1, s32 *sz2, s32 *sz3);
extern u8 getGlowShade(s32 z);

void drawGlowQuad(Unk8002DA20_Face *f) {
    POLY_G4 *prim = gNextPrim;
    POLY_G4 *start = prim;
    s32 c;
    s16 sum;

    if ((u8 *)prim - gPrimStart > 0xD7D7U) {
        return;
    }
    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], (s32 *)&prim->x0, (s32 *)&prim->x1, (s32 *)&prim->x3, (s32 *)&prim->x2, &gGteP, &gOtz, &gGteFlag) <= 0) {
        return;
    }
    if (gGteFlag & ~0x1FFF) {
        return;
    }
    ReadSZfifo4(&gSz0, &gSz1, &gSz2, &gSz3);
    c = getGlowShade(gSz1);
    prim->g1 = prim->r1 = c >> 1;
    prim->b1 = c;
    sum = c;
    c = getGlowShade(gSz2);
    prim->g3 = prim->r3 = c >> 1;
    prim->b3 = c;
    sum += c;
    c = getGlowShade(gSz0);
    prim->g0 = prim->r0 = c >> 1;
    prim->b0 = c;
    sum += c;
    c = getGlowShade(gSz3);
    prim->g2 = prim->r2 = c >> 1;
    prim->b2 = c;
    sum += c;
    if (sum == 0) {
        return;
    }
    SetPolyG4(prim);
    if (gSz1 < gSz0) {
        gSz0 = gSz1;
    }
    if (gSz2 < gSz0) {
        gSz0 = gSz2;
    }
    if (gSz3 < gSz0) {
        gSz0 = gSz3;
    }
    prim++;
    gOtz = (gSz0 >> 2) + 0x10C;
    AddPrim(gCurOt + (gOtz >> 3), start);
    gNextPrim = prim;
}

void drawMirrorQuad(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gOtz, &gGteFlag) > 0) {
        prim = gNextRawFT4;
        tex = (u16 *)((u8 *)gTexInfo + f->tex);
        prim->uv1 = tex[0];
        prim->uv0 = tex[2];
        *(s16 *)&prim->uv3 = tex[4];
        *(s16 *)&prim->uv2 = tex[5];
        prim->tpage = tex[3];
        gNextRawFT4 = prim + 1;
        prim->clut = tex[(f->clut >> 8) + 12];
        AddPrim(gCurOt + (gOtz >> 3), prim);
    }
}

void drawMirrorFlippedQuad(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    if (RotNclip4(f->v[0], f->v[1], f->v[2], f->v[3], &gNextRawFT4->xy2, &gNextRawFT4->xy3, &gNextRawFT4->xy1, &gNextRawFT4->xy0, &gGteP, &gOtz, &gGteFlag) > 0) {
        prim = gNextRawFT4;
        tex = (u16 *)((u8 *)gTexInfo + f->tex);
        prim->uv1 = tex[0];
        prim->uv0 = tex[2];
        *(s16 *)&prim->uv3 = tex[4];
        *(s16 *)&prim->uv2 = tex[5];
        prim->tpage = tex[3];
        gNextRawFT4 = prim + 1;
        prim->clut = tex[(f->clut >> 8) + 12];
        AddPrim(gCurOt + (gOtz >> 3), prim);
    }
}

void drawQuadTwoSided2(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    gOtz = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gGteFlag);
    prim = gNextRawFT4;
    tex = (u16 *)((u8 *)gTexInfo + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[5];
    gNextRawFT4 = prim + 1;
    prim->clut = tex[(f->clut >> 8) + 12];
    AddPrim(gCurOt + (gOtz >> 3), prim);
}

extern s32 func_800857A8(s32 sxy0, s32 sxy1, s32 sxy2);
extern s32 gOtz;

void drawMirrorQuadTwoSided(Unk80030328_Face *f) {
    u16 *tex;

    gOtz = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gGteFlag);
    if (func_800857A8(*(u32 *)&gNextRawFT4->xy0, *(u32 *)&gNextRawFT4->xy1, *(u32 *)&gNextRawFT4->xy2) < 0) {
        tex = (u16 *)((u8 *)gTexInfo + f->tex);
        gNextRawFT4->uv1 = tex[0];
        gNextRawFT4->uv0 = tex[2];
        *(s16 *)&gNextRawFT4->uv3 = tex[4];
        *(s16 *)&gNextRawFT4->uv2 = tex[5];
        gNextRawFT4->tpage = tex[3];
        gNextRawFT4->clut = tex[(f->clut >> 8) + 12];
    } else {
        tex = (u16 *)((u8 *)gTexInfo + f->tex);
        gNextRawFT4->uv0 = tex[0];
        *(u32 *)&gNextRawFT4->uv1 = *(u32 *)(tex + 8);
        *(s16 *)&gNextRawFT4->uv2 = tex[4];
        *(s16 *)&gNextRawFT4->uv3 = tex[5];
        gNextRawFT4->clut = tex[(f->clut >> 8) + 12];
    }
    gOtz -= 0x80;
    if (gOtz < 0x58) {
        gOtz = 0x58;
    }
    AddPrim(gCurOt + (gOtz >> 3), gNextRawFT4++);
}

void drawQuadTwoSidedBack(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gGteFlag);
    prim = gNextRawFT4;
    tex = (u16 *)((u8 *)gTexInfo + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[5];
    prim->clut = tex[(f->clut >> 8) + 12];
    gNextRawFT4 = prim + 1;
    AddPrim(gCurOt + 0x3FC, prim);
}

void drawQuad3(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gOtz, &gGteFlag) > 0) {
        prim = gNextRawFT4;
        tex = (u16 *)((u8 *)gTexInfo + f->tex);
        *(u32 *)&prim->uv0 = *(u32 *)tex;
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[5];
        gNextRawFT4 = prim + 1;
        AddPrim(gCurOt + gTextOt, prim);
    }
}

void drawTri(Unk80030328_Face *f) {
    PackedFT3 *prim = gNextPrim;
    u16 *tex;

    if (RotNclip3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &gGteP, &gOtz, &gGteFlag) > 0) {
        tex = (u16 *)((u8 *)gTexInfo + f->tex);
        *(u32 *)&prim->uv0 = *(u32 *)tex;
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        AddPrim(gCurOt + gTextOt, prim++);
        gNextPrim = prim;
    }
}

void drawQuadTwoSidedBack2(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gGteFlag);
    prim = gNextRawFT4;
    tex = (u16 *)((u8 *)gTexInfo + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[5];
    prim->clut = tex[(f->clut >> 8) + 12];
    gNextRawFT4 = prim + 1;
    AddPrim(gCurOt + 0x3FB, prim);
}

void drawQuadTwoSidedBack3(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gGteFlag);
    prim = gNextRawFT4;
    tex = (u16 *)((u8 *)gTexInfo + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[5];
    prim->clut = tex[(f->clut >> 8) + 12];
    gNextRawFT4 = prim + 1;
    AddPrim(gCurOt + 0x3FC, prim);
}

void drawQuadBack(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gOtz, &gGteFlag) > 0) {
        prim = gNextRawFT4;
        tex = (u16 *)((u8 *)gTexInfo + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[5];
        prim->clut = tex[(f->clut >> 8) + 12];
        gNextRawFT4 = prim + 1;
        AddPrim(gCurOt + 0x3FC, prim);
    }
}

void drawTriTwoSidedBack(Unk80030328_Face *f) {
    PackedFT3 *prim = gNextPrim;
    PackedFT3 *start = prim;
    u16 *tex;

    if ((u8 *)prim - gPrimStart > 0xD7DFU) {
        return;
    }
    RotTransPers3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &gGteP, &gGteFlag);
    tex = (u16 *)((u8 *)gTexInfo + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    prim->uv2 = tex[4];
    prim->clut = tex[(f->clut >> 8) + 12];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    prim++;
    AddPrim(gCurOt + 0x3FC, start);
    gNextPrim = prim;
}

void drawTriBack(Unk80030328_Face *f) {
    PackedFT3 *prim = gNextPrim;
    PackedFT3 *start = prim;
    u16 *tex;

    if ((u8 *)prim - gPrimStart > 0xD7DFU) {
        return;
    }
    if (RotNclip3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &gGteP, &gOtz, &gGteFlag) > 0) {
        tex = (u16 *)((u8 *)gTexInfo + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->clut = tex[(f->clut >> 8) + 12];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        prim++;
        AddPrim(gCurOt + 0x3FC, start);
        gNextPrim = prim;
    }
}

void drawTriBack2(Unk80030328_Face *f) {
    PackedFT3 *prim = gNextPrim;
    PackedFT3 *start = prim;
    u16 *tex;

    if ((u8 *)prim - gPrimStart > 0xD7DFU) {
        return;
    }
    if (RotNclip3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &gGteP, &gOtz, &gGteFlag) > 0) {
        tex = (u16 *)((u8 *)gTexInfo + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->clut = tex[(f->clut >> 8) + 12];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        prim++;
        AddPrim(gCurOt + 0x3FB, start);
        gNextPrim = prim;
    }
}

void drawTriBack3(Unk80030328_Face *f) {
    PackedFT3 *prim = gNextPrim;
    PackedFT3 *start = prim;
    u16 *tex;

    if ((u8 *)prim - gPrimStart > 0xD7DFU) {
        return;
    }
    if (RotNclip3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &gGteP, &gOtz, &gGteFlag) > 0) {
        tex = (u16 *)((u8 *)gTexInfo + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->clut = tex[(f->clut >> 8) + 12];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        prim++;
        AddPrim(gCurOt + 0x3FC, start);
        gNextPrim = prim;
    }
}

void drawFlippedQuadTwoSided(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    gOtz = RotTransPers4(f->v[0], f->v[1], f->v[2], f->v[3], &gNextRawFT4->xy2, &gNextRawFT4->xy3, &gNextRawFT4->xy1, &gNextRawFT4->xy0, &gGteP, &gGteFlag);
    prim = gNextRawFT4;
    tex = (u16 *)((u8 *)gTexInfo + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[5];
    gNextRawFT4 = prim + 1;
    prim->clut = tex[(f->clut >> 8) + 12];
    AddPrim(gCurOt + (gOtz >> 3), prim);
}

extern s32 gUprightFrame;
extern DVECTOR gUprightUp;
extern DVECTOR gUprightSide;

void updateUprightAxes(void) {
    SVECTOR v;

    v.vx = 0;
    v.vy = -0x400;
    v.vz = 0;
    gUprightFrame = gFlipCount;
    RotTrans(&v, &gTempVec2, &gGteFlag);
    RotTrans(&gZeroVec, &gTempPos3, &gGteFlag);
    gUprightUp.vx = gTempVec2.vx - gTempPos3.vx;
    gUprightUp.vy = gTempVec2.vy - gTempPos3.vy;
    gUprightSide.vx = -((gTempVec2.vy - gTempPos3.vy) * 400) >> 10;
    gUprightSide.vy = ((gTempVec2.vx - gTempPos3.vx) * 25U) >> 6;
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

void drawUprightSprite(Unk80030328_Face *f) {
    u8 unused[8];
    s16 sxy[2];
    Unk8002EDE4_Prim *p;
    u16 *tex;
    s32 x, y, a, b;

    gOtz = RotTransPers(f->v[0], (s32 *)sxy, &gGteP, &gGteFlag);
    if (gOtz == 0) {
        return;
    }
    if (gUprightFrame != gFlipCount) {
        updateUprightAxes();
    }
    x = (gUprightSide.vx << 6) / gOtz;
    y = (gUprightSide.vy << 6) / gOtz;
    p = (Unk8002EDE4_Prim *)gNextRawFT4;
    p->x2 = sxy[0] - x;
    p->y2 = sxy[1] - y;
    p->x3 = x + sxy[0];
    p->y3 = y + sxy[1];
    a = (gUprightUp.vx << 6) / gOtz;
    b = (gUprightUp.vy << 6) / gOtz;
    sxy[0] -= a;
    sxy[1] -= b;
    p->x0 = sxy[0] - x;
    p->y0 = sxy[1] - y;
    p->x1 = x + sxy[0];
    p->y1 = y + sxy[1];
    tex = (u16 *)((u8 *)gTexInfo + f->tex);
    p->uv0 = *(u32 *)&tex[0];
    p->uv1 = *(u32 *)&tex[2];
    p->uv2 = tex[4];
    p->uv3 = tex[5];
    gNextRawFT4 = (PackedFT4 *)(p + 1);
    AddPrim(gCurOt + 0x3FC, p);
}

void updateUprightAxes(void);
void shakePlayerCar(void);

typedef struct {
    u8 pad0[0x118];
    s16 spin;
    u8 pad11A[0xC2];
    s16 wallHitTimer;
} Unk8002F038_Car;

void drawUprightObstacle(Unk80030328_Face *f) {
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

    gOtz = RotTransPers(f->v[0], (s32 *)&pt, &gGteP, &gGteFlag);
    if (gOtz < 0x80 && pt.vx > 0 && pt.vx < 0x140) {
        if (((Unk8002F038_Car *)gPlayerCar)->wallHitTimer == 0) {
            ((Unk8002F038_Car *)gPlayerCar)->wallHitTimer = 8;
            shakePlayerCar();
            ((Unk8002F038_Car *)gPlayerCar)->spin = randRange(0x40) - 0x20;
        }
    }
    if (gOtz == 0) {
        return;
    }
    if (gUprightFrame != gFlipCount) {
        updateUprightAxes();
    }
    if (gOtz > 0x720) {
        w = gUprightSide.vx;
        w <<= 6;
        w /= gOtz;
        h = gUprightSide.vy;
        h <<= 6;
        h /= gOtz;
        ((POLY_FT4 *)gNextRawFT4)->x2 = pt.vx - w;
        ((POLY_FT4 *)gNextRawFT4)->y2 = pt.vy - h;
        ((POLY_FT4 *)gNextRawFT4)->x3 = w + pt.vx;
        ((POLY_FT4 *)gNextRawFT4)->y3 = h + pt.vy;
        pt.vx -= (gUprightUp.vx << 6) / gOtz;
        pt.vy -= (gUprightUp.vy << 6) / gOtz;
        ((POLY_FT4 *)gNextRawFT4)->x0 = pt.vx - w;
        ((POLY_FT4 *)gNextRawFT4)->y0 = pt.vy - h;
        ((POLY_FT4 *)gNextRawFT4)->x1 = w + pt.vx;
        ((POLY_FT4 *)gNextRawFT4)->y1 = h + pt.vy;
        tex = (u16 *)((u8 *)&gTexInfo[4] + tile);
        *(u32 *)&((POLY_FT4 *)gNextRawFT4)->u0 = ((u32 *)tex)[0];
        *(u32 *)&((POLY_FT4 *)gNextRawFT4)->u1 = ((u32 *)tex)[1];
        *(u16 *)&((POLY_FT4 *)gNextRawFT4)->u2 = tex[4];
        *(u16 *)&((POLY_FT4 *)gNextRawFT4)->u3 = tex[5];
        AddPrim(gCurOt + (gOtz >> 3), gNextRawFT4++);
    } else {
        w2 = gUprightSide.vx;
        w2 <<= 6;
        w2 /= gOtz;
        h2 = gUprightSide.vy;
        h2 <<= 6;
        h2 /= gOtz;
        prim = (POLY_FT4 *)gNextRawFT4;
        prim[3].x3 = w2 + pt.vx;
        prim[3].y3 = h2 + pt.vy;
        prim[2].x3 = prim[3].x2 = pt.vx;
        prim[2].y3 = prim[3].y2 = pt.vy;
        prim[2].x2 = pt.vx - w2;
        prim[2].y2 = pt.vy - h2;
        pt.vx -= (gUprightUp.vx << 5) / gOtz;
        pt.vy -= (gUprightUp.vy << 5) / gOtz;
        prim[1].x3 = prim[3].x1 = w2 + pt.vx;
        prim[1].y3 = prim[3].y1 = pt.vy + h2;
        prim[0].x3 = prim[1].x2 = prim[2].x1 = prim[3].x0 = pt.vx;
        prim[0].y3 = prim[1].y2 = prim[2].y1 = prim[3].y0 = pt.vy;
        prim[0].x2 = prim[2].x0 = pt.vx - w2;
        prim[0].y2 = prim[2].y0 = pt.vy - h2;
        pt.vx -= (gUprightUp.vx << 5) / gOtz;
        pt.vy -= (gUprightUp.vy << 5) / gOtz;
        prim[1].x1 = w2 + pt.vx;
        prim[1].y1 = h2 + pt.vy;
        prim[0].x1 = prim[1].x0 = pt.vx;
        prim[0].y1 = prim[1].y0 = pt.vy;
        prim[0].x0 = pt.vx - w2;
        prim[0].y0 = pt.vy - h2;
        tex = (u16 *)((u8 *)gTexInfo + tile);
        *(u32 *)&prim[0].u0 = ((u32 *)tex)[0];
        *(u32 *)&prim[0].u1 = ((u32 *)tex)[1];
        *(u16 *)&prim[0].u2 = tex[4];
        *(u16 *)&prim[0].u3 = tex[5];
        tex = (u16 *)((u8 *)&gTexInfo[1] + tile);
        *(u32 *)&prim[1].u0 = ((u32 *)tex)[0];
        *(u32 *)&prim[1].u1 = ((u32 *)tex)[1];
        *(u16 *)&prim[1].u2 = tex[4];
        *(u16 *)&prim[1].u3 = tex[5];
        tex = (u16 *)((u8 *)&gTexInfo[2] + tile);
        *(u32 *)&prim[2].u0 = ((u32 *)tex)[0];
        *(u32 *)&prim[2].u1 = ((u32 *)tex)[1];
        *(u16 *)&prim[2].u2 = tex[4];
        *(u16 *)&prim[2].u3 = tex[5];
        tex = (u16 *)((u8 *)&gTexInfo[3] + tile);
        *(u32 *)&prim[3].u0 = ((u32 *)tex)[0];
        *(u32 *)&prim[3].u1 = ((u32 *)tex)[1];
        *(u16 *)&prim[3].u2 = tex[4];
        *(u16 *)&prim[3].u3 = tex[5];
        AddPrim(gCurOt + (gOtz >> 3), &prim[0]);
        AddPrim(gCurOt + (gOtz >> 3), &prim[1]);
        AddPrim(gCurOt + (gOtz >> 3), &prim[2]);
        AddPrim(gCurOt + (gOtz >> 3), &prim[3]);
        gNextRawFT4 = (PackedFT4 *)(prim + 4);
    }
}

void drawSmallUprightSprite(Unk80030328_Face *f) {
    u8 unused[8];
    s16 sxy[2];
    Unk8002EDE4_Prim *p;
    u16 *tex;
    s32 x, y, a, b;

    gOtz = RotTransPers(f->v[0], (s32 *)sxy, &gGteP, &gGteFlag);
    if (gOtz <= 0x40) {
        return;
    }
    gOtz -= 0x40;
    if (gUprightFrame != gFlipCount) {
        updateUprightAxes();
    }
    x = (gUprightSide.vx << 4) / gOtz;
    y = (gUprightSide.vy << 4) / gOtz;
    p = (Unk8002EDE4_Prim *)gNextRawFT4;
    p->x2 = sxy[0] - x;
    p->y2 = sxy[1] - y;
    p->x3 = x + sxy[0];
    p->y3 = y + sxy[1];
    a = (gUprightUp.vx << 4) / gOtz;
    b = (gUprightUp.vy << 4) / gOtz;
    sxy[0] -= a;
    sxy[1] -= b;
    p->x0 = sxy[0] - x;
    p->y0 = sxy[1] - y;
    p->x1 = x + sxy[0];
    p->y1 = y + sxy[1];
    tex = (u16 *)((u8 *)gTexInfo + f->tex);
    p->uv0 = *(u32 *)&tex[0];
    p->uv1 = *(u32 *)&tex[2];
    p->uv2 = tex[4];
    p->uv3 = tex[5];
    gNextRawFT4 = (PackedFT4 *)(p + 1);
    AddPrim(gCurOt + (gOtz >> 3), p);
}

void drawQuadTwoSidedBack4(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    gOtz = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gGteFlag);
    prim = gNextRawFT4;
    tex = (u16 *)((u8 *)gTexInfo + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[5];
    prim->clut = tex[(f->clut >> 8) + 12];
    gNextRawFT4 = prim + 1;
    AddPrim(gCurOt + 0x3FB, prim);
}

void drawQuadTwoSidedBack5(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gGteFlag);
    prim = gNextRawFT4;
    tex = (u16 *)((u8 *)gTexInfo + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[5];
    prim->clut = tex[(f->clut >> 8) + 12];
    gNextRawFT4 = prim + 1;
    AddPrim(gCurOt + 0x3FC, prim);
}

void drawQuadTwoSidedBack6(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    gOtz = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gGteFlag);
    prim = gNextRawFT4;
    tex = (u16 *)((u8 *)gTexInfo + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[5];
    prim->clut = tex[(f->clut >> 8) + 12];
    gNextRawFT4 = prim + 1;
    AddPrim(gCurOt + 0x3FC, prim);
}

void drawTriTwoSidedBack2(Unk80030328_Face *f) {
    PackedFT3 *prim = gNextPrim;
    PackedFT3 *start = prim;
    u16 *tex;

    if ((u8 *)prim - gPrimStart > 0xD7DFU) {
        return;
    }
    RotTransPers3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &gGteP, &gGteFlag);
    tex = (u16 *)((u8 *)gTexInfo + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    prim->uv2 = tex[4];
    prim->clut = tex[(f->clut >> 8) + 12];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    prim++;
    AddPrim(gCurOt + 0x3FC, start);
    gNextPrim = prim;
}

void drawQuadTwoSidedBack7(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gGteFlag);
    prim = gNextRawFT4;
    tex = (u16 *)((u8 *)gTexInfo + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[5];
    prim->clut = tex[(f->clut >> 8) + 12];
    gNextRawFT4 = prim + 1;
    AddPrim(gCurOt + 0x3FC, prim);
}

void drawTriBack4(Unk80030328_Face *f) {
    PackedFT3 *prim = gNextPrim;
    PackedFT3 *start = prim;
    u16 *tex;

    if ((u8 *)prim - gPrimStart > 0xD7DFU) {
        return;
    }
    if (RotNclip3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &gGteP, &gOtz, &gGteFlag) > 0) {
        tex = (u16 *)((u8 *)gTexInfo + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->clut = tex[(f->clut >> 8) + 12];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        prim++;
        AddPrim(gCurOt + 0x3FC, start);
        gNextPrim = prim;
    }
}

void drawTriBack5(Unk80030328_Face *f) {
    PackedFT3 *prim = gNextPrim;
    PackedFT3 *start = prim;
    u16 *tex;

    if ((u8 *)prim - gPrimStart > 0xD7DFU) {
        return;
    }
    if (RotNclip3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &gGteP, &gOtz, &gGteFlag) > 0) {
        tex = (u16 *)((u8 *)gTexInfo + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->clut = tex[(f->clut >> 8) + 12];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        prim++;
        AddPrim(gCurOt + 0x3FC, start);
        gNextPrim = prim;
    }
}

void drawTriBack6(Unk80030328_Face *f) {
    PackedFT3 *prim = gNextPrim;
    PackedFT3 *start = prim;
    u16 *tex;

    if ((u8 *)prim - gPrimStart > 0xD7DFU) {
        return;
    }
    if (RotNclip3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &gGteP, &gOtz, &gGteFlag) > 0) {
        tex = (u16 *)((u8 *)gTexInfo + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->clut = tex[(f->clut >> 8) + 12];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        prim++;
        AddPrim(gCurOt + 0x3FB, start);
        gNextPrim = prim;
    }
}

void drawMirrorQuadTwoSidedBack(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    gOtz = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gGteFlag);
    prim = gNextRawFT4;
    tex = (u16 *)((u8 *)gTexInfo + f->tex);
    prim->uv1 = tex[0];
    prim->uv0 = tex[2];
    *(s16 *)&prim->uv3 = tex[4];
    *(s16 *)&prim->uv2 = tex[5];
    prim->tpage = tex[3];
    prim->clut = tex[(f->clut >> 8) + 12];
    gNextRawFT4 = prim + 1;
    AddPrim(gCurOt + 0x3FB, prim);
}

void drawQuadSemiTwoSided(Unk80030328_Face *f) {
    PackedFT4 *prim = gNextPrim;
    PackedFT4 *q = gNextRawFT4;
    u16 *tex;

    gOtz = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &q->xy0, &q->xy1, &q->xy3, &q->xy2, &gGteP, &gGteFlag);
    tex = (u16 *)((u8 *)gTexInfo + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
    prim->uv2 = tex[4];
    prim->uv3 = tex[5];
    prim->clut = tex[(f->clut >> 8) + 12];
    SetPolyFT4(prim);
    SetShadeTex(prim, 1);
    SetSemiTrans(prim, 1);
    AddPrim(gCurOt + (gOtz >> 3), prim++);
    gNextPrim = prim;
}

void drawQuadSemi(Unk80030328_Face *f) {
    PackedFT4 *prim = gNextPrim;
    PackedFT4 *q = gNextRawFT4;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &q->xy0, &q->xy1, &q->xy3, &q->xy2, &gGteP, &gOtz, &gGteFlag) > 0) {
        tex = (u16 *)((u8 *)gTexInfo + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
        prim->uv2 = tex[4];
        prim->uv3 = tex[5];
        prim->clut = tex[(f->clut >> 8) + 12];
        SetPolyFT4(prim);
        SetShadeTex(prim, 1);
        SetSemiTrans(prim, 1);
        AddPrim(gCurOt + (gOtz >> 3), prim++);
        gNextPrim = prim;
    }
}

void drawTriTwoSided(Unk80030328_Face *f) {
    PackedFT3 *prim = gNextPrim;
    u16 *tex;

    gOtz = RotTransPers3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &gGteP, &gGteFlag);
    tex = (u16 *)((u8 *)gTexInfo + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    prim->uv2 = tex[4];
    prim->clut = tex[(f->clut >> 8) + 12];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    AddPrim(gCurOt + (gOtz >> 3), prim++);
    gNextPrim = prim;
}

void drawTri2(Unk80030328_Face *f) {
    PackedFT3 *prim = gNextPrim;
    u16 *tex;

    if (RotNclip3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &gGteP, &gOtz, &gGteFlag) > 0) {
        tex = (u16 *)((u8 *)gTexInfo + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->clut = tex[(f->clut >> 8) + 12];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        AddPrim(gCurOt + (gOtz >> 3), prim++);
        gNextPrim = prim;
    }
}

void drawTriSemiTwoSided(Unk80030328_Face *f) {
    PackedFT3 *prim = gNextPrim;
    u16 *tex;

    gOtz = RotTransPers3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &gGteP, &gGteFlag);
    tex = (u16 *)((u8 *)gTexInfo + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    prim->uv2 = tex[4];
    prim->clut = tex[(f->clut >> 8) + 12];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    SetSemiTrans(prim, 1);
    AddPrim(gCurOt + (gOtz >> 3), prim++);
    gNextPrim = prim;
}

void drawTriSemi(Unk80030328_Face *f) {
    PackedFT3 *prim = gNextPrim;
    u16 *tex;

    if (RotNclip3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &gGteP, &gOtz, &gGteFlag) > 0) {
        tex = (u16 *)((u8 *)gTexInfo + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->clut = tex[(f->clut >> 8) + 12];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        SetSemiTrans(prim, 1);
        AddPrim(gCurOt + (gOtz >> 3), prim++);
        gNextPrim = prim;
    }
}

void drawTri3(Unk80030328_Face *f) {
    PackedFT3 *prim = gNextPrim;
    u16 *tex;

    if (RotNclip3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &gGteP, &gOtz, &gGteFlag) > 0) {
        tex = (u16 *)((u8 *)gTexInfo + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->clut = tex[(f->clut >> 8) + 12];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        AddPrim(gCurOt + (gOtz >> 3), prim++);
        gNextPrim = prim;
    }
}

void drawFlippedTriTwoSided(Unk80030328_Face *f) {
    PackedFT3 *prim = gNextPrim;
    u16 *tex;

    gOtz = RotTransPers3(f->v[0], f->v[1], f->v[2], &prim->xy0, &prim->xy1, &prim->xy2, &gGteP, &gGteFlag);
    tex = (u16 *)((u8 *)gTexInfo + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    prim->uv2 = tex[4];
    prim->clut = tex[(f->clut >> 8) + 12];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    AddPrim(gCurOt + ((gOtz + 64) >> 3), prim++);
    gNextPrim = prim;
}

void drawFlippedQuadTwoSided2(Unk80030328_Face *f) {
    PackedFT4 *prim = gNextPrim;
    PackedFT4 *q = gNextRawFT4;
    u16 *tex;

    gOtz = RotTransPers4(f->v[0], f->v[1], f->v[2], f->v[3], &q->xy2, &q->xy3, &q->xy1, &q->xy0, &gGteP, &gGteFlag);
    tex = (u16 *)((u8 *)gTexInfo + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
    prim->uv2 = tex[4];
    prim->uv3 = tex[5];
    prim->clut = tex[(f->clut >> 8) + 12];
    SetPolyFT4(prim);
    SetShadeTex(prim, 1);
    AddPrim(gCurOt + ((gOtz + 0x40) >> 3), prim++);
    gNextPrim = prim;
}

void drawFlippedQuad(Unk80030328_Face *f) {
    PackedFT4 *prim = gNextPrim;
    PackedFT4 *q = gNextRawFT4;
    u16 *tex;

    if (RotNclip4(f->v[0], f->v[1], f->v[2], f->v[3], &q->xy2, &q->xy3, &q->xy1, &q->xy0, &gGteP, &gOtz, &gGteFlag) > 0) {
        tex = (u16 *)((u8 *)gTexInfo + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
        prim->uv2 = tex[4];
        prim->uv3 = tex[5];
        prim->clut = tex[(f->clut >> 8) + 12];
        SetPolyFT4(prim);
        SetShadeTex(prim, 1);
        AddPrim(gCurOt + (gOtz >> 3), prim++);
        gNextPrim = prim;
    }
}

void drawFlippedQuadSemiTwoSided(Unk80030328_Face *f) {
    PackedFT4 *prim = gNextPrim;
    PackedFT4 *q = gNextRawFT4;
    u16 *tex;

    gOtz = RotTransPers4(f->v[0], f->v[1], f->v[2], f->v[3], &q->xy2, &q->xy3, &q->xy1, &q->xy0, &gGteP, &gGteFlag);
    tex = (u16 *)((u8 *)gTexInfo + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
    prim->uv2 = tex[4];
    prim->uv3 = tex[5];
    prim->clut = tex[(f->clut >> 8) + 12];
    SetPolyFT4(prim);
    SetShadeTex(prim, 1);
    SetSemiTrans(prim, 1);
    AddPrim(gCurOt + (gOtz >> 3), prim++);
    gNextPrim = prim;
}

void drawFlippedQuadSemi(Unk80030328_Face *f) {
    PackedFT4 *prim = gNextPrim;
    PackedFT4 *q = gNextRawFT4;
    u16 *tex;

    if (RotNclip4(f->v[0], f->v[1], f->v[2], f->v[3], &q->xy2, &q->xy3, &q->xy1, &q->xy0, &gGteP, &gOtz, &gGteFlag) > 0) {
        tex = (u16 *)((u8 *)gTexInfo + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
        prim->uv2 = tex[4];
        prim->uv3 = tex[5];
        prim->clut = tex[(f->clut >> 8) + 12];
        SetPolyFT4(prim);
        SetShadeTex(prim, 1);
        SetSemiTrans(prim, 1);
        AddPrim(gCurOt + (gOtz >> 3), prim++);
        gNextPrim = prim;
    }
}

void drawFlippedTriTwoSided2(Unk80030328_Face *f) {
    PackedFT3 *prim = gNextPrim;
    u16 *tex;

    gOtz = RotTransPers3(f->v[0], f->v[1], f->v[2], &prim->xy0, &prim->xy1, &prim->xy2, &gGteP, &gGteFlag);
    tex = (u16 *)((u8 *)gTexInfo + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    prim->uv2 = tex[4];
    prim->clut = tex[(f->clut >> 8) + 12];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    AddPrim(gCurOt + (gOtz >> 3), prim++);
    gNextPrim = prim;
}

void drawFlippedTri(Unk80030328_Face *f) {
    PackedFT3 *prim = gNextPrim;
    u16 *tex;

    if (RotNclip3(f->v[0], f->v[1], f->v[2], &prim->xy0, &prim->xy1, &prim->xy2, &gGteP, &gOtz, &gGteFlag) > 0) {
        tex = (u16 *)((u8 *)gTexInfo + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->clut = tex[(f->clut >> 8) + 12];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        AddPrim(gCurOt + (gOtz >> 3), prim++);
        gNextPrim = prim;
    }
}

void drawFlippedTriSemiTwoSided(Unk80030328_Face *f) {
    PackedFT3 *prim = gNextPrim;
    u16 *tex;

    gOtz = RotTransPers3(f->v[0], f->v[1], f->v[2], &prim->xy0, &prim->xy1, &prim->xy2, &gGteP, &gGteFlag);
    tex = (u16 *)((u8 *)gTexInfo + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    prim->uv2 = tex[4];
    prim->clut = tex[(f->clut >> 8) + 12];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    SetSemiTrans(prim, 1);
    AddPrim(gCurOt + (gOtz >> 3), prim++);
    gNextPrim = prim;
}

void drawFlippedTriSemi(Unk80030328_Face *f) {
    PackedFT3 *prim = gNextPrim;
    u16 *tex;

    if (RotNclip3(f->v[0], f->v[1], f->v[2], &prim->xy0, &prim->xy1, &prim->xy2, &gGteP, &gOtz, &gGteFlag) > 0) {
        tex = (u16 *)((u8 *)gTexInfo + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->clut = tex[(f->clut >> 8) + 12];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        SetSemiTrans(prim, 1);
        AddPrim(gCurOt + (gOtz >> 3), prim++);
        gNextPrim = prim;
    }
}

void func_80031540(void) {
}

extern s16 gTexAnimFrame;
extern s16 gTrafficLightB;
extern s16 gTrafficLightA;

void drawAnimatedQuad(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gOtz, &gGteFlag) > 0) {
        prim = gNextRawFT4;
        tex = (u16 *)((u8 *)gTexInfo + f->tex + gTexAnimFrame * 40);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[5];
        gNextRawFT4 = prim + 1;
        prim->clut = tex[(f->clut >> 8) + 12];
        AddPrim(gCurOt + (gOtz >> 3), prim);
    }
}

void drawAnimatedQuad2(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gOtz, &gGteFlag) > 0) {
        prim = gNextRawFT4;
        tex = (u16 *)((u8 *)gTexInfo + f->tex + gTexAnimOffsets[f->tex & 7]);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[5];
        gNextRawFT4 = prim + 1;
        prim->clut = tex[(f->clut >> 8) + 12];
        AddPrim(gCurOt + (gOtz >> 3), prim);
    }
}

void drawAnimatedQuad3(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gOtz, &gGteFlag) > 0) {
        prim = gNextRawFT4;
        tex = (u16 *)((u8 *)gTexInfo + f->tex + gTrafficLightA * 40);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[5];
        gNextRawFT4 = prim + 1;
        prim->clut = tex[(f->clut >> 8) + 12];
        AddPrim(gCurOt + (gOtz >> 3), prim);
    }
}

void drawAnimatedQuad4(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gOtz, &gGteFlag) > 0) {
        prim = gNextRawFT4;
        tex = (u16 *)((u8 *)gTexInfo + f->tex + gTrafficLightB * 40);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[5];
        gNextRawFT4 = prim + 1;
        prim->clut = tex[(f->clut >> 8) + 12];
        AddPrim(gCurOt + (gOtz >> 3), prim);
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

void drawTrafficLight(Unk80030328_Face *f) {
    POLY_FT4 *prim = gNextPrim;
    u16 *tex;
    Unk8018CDD4 *e;
    POLY_FT4 *q;
    s16 cx;
    s32 cy;
    s32 dy;
    s16 y;
    s16 w;

    if ((u32)((u8 *)prim - gPrimStart) <= 0xD7D7 && RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gOtz, &gGteFlag) > 0) {
        e = &gTexInfo[gTrafficLightA];
        tex = (u16 *)(f->tex + (s32)e);
        q = (POLY_FT4 *)gNextRawFT4;
        *(u16 *)&q->u0 = tex[0];
        *(u32 *)&q->u1 = *(u32 *)(tex + 8);
        *(u16 *)&q->u2 = tex[4];
        *(u16 *)&q->u3 = tex[5];
        q->clut = tex[(f->clut >> 8) + 12];
        cx = (q->x0 + q->x1 + q->x2 + q->x3) >> 2;
        cy = (q->y0 + q->y1 + q->y2 + q->y3) >> 2;
        dy = ((q->y0 - q->y2) * 3) >> 3;
        AddPrim(gCurOt + (gOtz >> 3), gNextRawFT4++);
        if (gTrafficLightA != 0) {
            y = cy - dy;
        } else {
            y = cy + dy;
        }
        w = 0x8000 / gOtz;
        if (w < 0x10) {
            w = 0x10;
        }
        prim->x0 = prim->x2 = cx - w;
        prim->x1 = prim->x3 = cx + w;
        prim->y0 = prim->y1 = y - w;
        prim->y2 = prim->y3 = y + w;
        tex = (u16 *)&gTexInfo[582];
        *(u16 *)&prim->u0 = tex[0];
        *(u32 *)&prim->u1 = *(u32 *)(tex + 8);
        *(u16 *)&prim->u2 = tex[4];
        *(u16 *)&prim->u3 = tex[5];
        prim->clut = tex[(f->clut >> 8) + 12];
        SetPolyFT4(prim);
        SetSemiTrans(prim, 1);
        if (gTrafficLightA != 0) {
            prim->r0 = 0;
            prim->g0 = 0x40;
        } else {
            prim->r0 = 0x40;
            prim->g0 = 0;
        }
        prim->b0 = 0;
        gOtz -= 0x40;
        if (gOtz > 8) {
            AddPrim(gCurOt + (gOtz >> 3), prim++);
            gNextPrim = prim;
        }
    }
}

void drawTrafficLightAcross(Unk80030328_Face *f) {
    POLY_FT4 *prim = gNextPrim;
    u16 *tex;
    Unk8018CDD4 *e;
    POLY_FT4 *q;
    s16 cx;
    s32 cy;
    s32 dy;
    s16 y;
    s16 w;

    if ((u32)((u8 *)prim - gPrimStart) <= 0xD7D7 && RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gOtz, &gGteFlag) > 0) {
        e = &gTexInfo[gTrafficLightB];
        tex = (u16 *)(f->tex + (s32)e);
        q = (POLY_FT4 *)gNextRawFT4;
        *(u16 *)&q->u0 = tex[0];
        *(u32 *)&q->u1 = *(u32 *)(tex + 8);
        *(u16 *)&q->u2 = tex[4];
        *(u16 *)&q->u3 = tex[5];
        q->clut = tex[(f->clut >> 8) + 12];
        cx = (q->x0 + q->x1 + q->x2 + q->x3) >> 2;
        cy = (q->y0 + q->y1 + q->y2 + q->y3) >> 2;
        dy = ((q->y0 - q->y2) * 3) >> 3;
        AddPrim(gCurOt + (gOtz >> 3), gNextRawFT4++);
        if (gTrafficLightA != 0) {
            y = cy + dy;
        } else {
            y = cy - dy;
        }
        w = 0x8000 / gOtz;
        if (w < 0x10) {
            w = 0x10;
        }
        prim->x0 = prim->x2 = cx - w;
        prim->x1 = prim->x3 = cx + w;
        prim->y0 = prim->y1 = y - w;
        prim->y2 = prim->y3 = y + w;
        tex = (u16 *)&gTexInfo[582];
        *(u16 *)&prim->u0 = tex[0];
        *(u32 *)&prim->u1 = *(u32 *)(tex + 8);
        *(u16 *)&prim->u2 = tex[4];
        *(u16 *)&prim->u3 = tex[5];
        prim->clut = tex[(f->clut >> 8) + 12];
        SetPolyFT4(prim);
        SetSemiTrans(prim, 1);
        if (gTrafficLightB != 0) {
            prim->r0 = 0;
            prim->g0 = 0x40;
        } else {
            prim->r0 = 0x40;
            prim->g0 = 0;
        }
        prim->b0 = 0;
        gOtz -= 0x80;
        if (gOtz > 8) {
            AddPrim(gCurOt + (gOtz >> 3), prim++);
            gNextPrim = prim;
        }
    }
}

extern s16 gModelLight1;

void drawQuadSemiFront(Unk80030328_Face *f) {
    POLY_FT4 *p = (POLY_FT4 *)gNextPrim;
    PackedFT4 *prim;
    u16 *tex;
    s16 x;
    s16 y;
    s16 size;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gOtz, &gGteFlag) > 0) {
        prim = gNextRawFT4;
        tex = (u16 *)((u8 *)gTexInfo + f->tex);
        *(u32 *)&prim->uv0 = *(u32 *)tex;
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[5];
        if (!(gGteFlag & ~0x1FFF) && gOtz >= 0x20) {
            x = (((POLY_FT4 *)prim)->x0 + ((POLY_FT4 *)prim)->x1 + ((POLY_FT4 *)prim)->x2 + ((POLY_FT4 *)prim)->x3) >> 2;
            y = (((POLY_FT4 *)prim)->y0 + ((POLY_FT4 *)prim)->y1 + ((POLY_FT4 *)prim)->y2 + ((POLY_FT4 *)prim)->y3) >> 2;
            if (gOtz > 0x40) {
                gNextRawFT4 = prim + 1;
                AddPrim(gCurOt + ((gOtz - 0x40) >> 3), prim);
            } else {
                gNextRawFT4 = prim + 1;
                AddPrim(gCurOt + 3, prim);
            }
            if (gModelLight1 != 0) {
                size = 0x4000 / gOtz;
                if (size < 2) {
                    size = 2;
                }
                p->x0 = p->x2 = x - size;
                p->x1 = p->x3 = x + size;
                p->y0 = p->y1 = y - size;
                *(u32 *)&p->u0 = ((TexWords *)gTexInfo)[581].uv0;
                p->y2 = p->y3 = y + size;
                *(u32 *)&p->u1 = ((TexWords *)gTexInfo)[581].uv1c;
                *(u16 *)&p->u2 = ((TexWords *)gTexInfo)[581].uv2;
                *(u16 *)&p->u3 = ((TexWords *)gTexInfo)[581].uv3;
                SetPolyFT4(p);
                SetSemiTrans(p, 1);
                gOtz -= 0x100;
                if (gOtz > 8) {
                    AddPrim(gCurOt + (gOtz >> 3), p++);
                    gNextPrim = p;
                }
            }
        }
    }
}

extern s16 gModelLight2;

void drawQuadSemiFront2(Unk80030328_Face *f) {
    POLY_FT4 *p = (POLY_FT4 *)gNextPrim;
    PackedFT4 *prim;
    u16 *tex;
    s16 x;
    s16 y;
    s16 size;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gOtz, &gGteFlag) > 0) {
        prim = gNextRawFT4;
        tex = (u16 *)((u8 *)gTexInfo + f->tex);
        *(u32 *)&prim->uv0 = *(u32 *)tex;
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[5];
        if (!(gGteFlag & ~0x1FFF) && gOtz >= 0x20) {
            x = (((POLY_FT4 *)prim)->x0 + ((POLY_FT4 *)prim)->x1 + ((POLY_FT4 *)prim)->x2 + ((POLY_FT4 *)prim)->x3) >> 2;
            y = (((POLY_FT4 *)prim)->y0 + ((POLY_FT4 *)prim)->y1 + ((POLY_FT4 *)prim)->y2 + ((POLY_FT4 *)prim)->y3) >> 2;
            if (gOtz > 0x40) {
                gNextRawFT4 = prim + 1;
                AddPrim(gCurOt + ((gOtz - 0x40) >> 3), prim);
            } else {
                gNextRawFT4 = prim + 1;
                AddPrim(gCurOt + 3, prim);
            }
            if (gModelLight2 != 0) {
                size = 0x4000 / gOtz;
                if (size < 2) {
                    size = 2;
                }
                p->x0 = p->x2 = x - size;
                p->x1 = p->x3 = x + size;
                p->y0 = p->y1 = y - size;
                *(u32 *)&p->u0 = ((TexWords *)gTexInfo)[580].uv0;
                p->y2 = p->y3 = y + size;
                *(u32 *)&p->u1 = ((TexWords *)gTexInfo)[580].uv1c;
                *(u16 *)&p->u2 = ((TexWords *)gTexInfo)[580].uv2;
                *(u16 *)&p->u3 = ((TexWords *)gTexInfo)[580].uv3;
                SetPolyFT4(p);
                SetSemiTrans(p, 1);
                gOtz -= 0x100;
                if (gOtz > 8) {
                    AddPrim(gCurOt + (gOtz >> 3), p++);
                    gNextPrim = p;
                }
            }
        }
    }
}

Unk80030328_Face *drawFadedQuads(u8 n, Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    while (n--) {
        if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gOtz, &gGteFlag) > 0 && gOtz >= 0x21 && gOtz < 0x1770 && !(gGteFlag & ~0x1FFF)) {
            prim = gNextRawFT4;
            tex = (u16 *)((u8 *)gTexInfo + f->tex);
            prim->uv0 = tex[0];
            *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
            *(s16 *)&prim->uv2 = tex[4];
            *(s16 *)&prim->uv3 = tex[5];
            prim->clut = tex[gDepthClutTable[(gOtz >> 7) + (f->clut & 0x700)]];
            gNextRawFT4 = prim + 1;
            AddPrim(gCurOt + (gOtz >> 3), prim);
        }
        f++;
    }
    return f;
}

Unk80030328_Face *drawFadedQuadsTwoSided(u8 n, Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    while (n--) {
        gOtz = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gGteFlag);
        if (gOtz < 0x21 || gOtz >= 0x1770 || (gGteFlag & ~0x1FFF)) {
            continue;
        }
        gOtz += 0x12C;
        prim = gNextRawFT4;
        tex = (u16 *)((u8 *)gTexInfo + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[5];
        prim->clut = tex[gDepthClutTable[(gOtz >> 7) + (f->clut & 0x700)]];
        gNextRawFT4 = prim + 1;
        AddPrim(gCurOt + (gOtz >> 3), prim);
        f++;
    }
    return f;
}

void drawFadedQuad(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gOtz, &gGteFlag) > 0 && gOtz >= 0x20 && gOtz < 0x1771 && !(gGteFlag & ~0x1FFF)) {
        prim = gNextRawFT4;
        tex = (u16 *)((u8 *)gTexInfo + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[5];
        prim->clut = tex[gDepthClutTable[(gOtz >> 7) + (f->clut & 0x700)]];
        gNextRawFT4 = prim + 1;
        AddPrim(gCurOt + (gOtz >> 3), prim);
    }
}

void func_80032AB8(void) {
}

void drawFadedMirrorQuad(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gOtz, &gGteFlag) > 0 && gOtz >= 0x20 && gOtz < 0x1771 && !(gGteFlag & ~0x1FFF)) {
        prim = gNextRawFT4;
        tex = (u16 *)((u8 *)gTexInfo + f->tex);
        prim->uv1 = tex[0];
        prim->uv0 = tex[2];
        *(s16 *)&prim->uv3 = tex[4];
        *(s16 *)&prim->uv2 = tex[5];
        prim->tpage = tex[3];
        prim->clut = tex[gDepthClutTable[(gOtz >> 7) + (f->clut & 0x700)]];
        gNextRawFT4 = prim + 1;
        AddPrim(gCurOt + (gOtz >> 3), prim);
    }
}

void drawFadedQuadTwoSided(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    gOtz = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gGteFlag);
    if (gOtz >= 0x20 && gOtz < 0x1771 && !(gGteFlag & ~0x1FFF)) {
        prim = gNextRawFT4;
        tex = (u16 *)((u8 *)gTexInfo + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[5];
        prim->clut = tex[gDepthClutTable[(gOtz >> 7) + (f->clut & 0x700)]];
        gNextRawFT4 = prim + 1;
        AddPrim(gCurOt + (gOtz >> 3), prim);
    }
}

void drawFadedQuadTwoSided2(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    gOtz = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gGteFlag) + 0x12C;
    if (gOtz >= 0x20 && gOtz < 0x1771 && !(gGteFlag & ~0x1FFF)) {
        prim = gNextRawFT4;
        tex = (u16 *)((u8 *)gTexInfo + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[5];
        prim->clut = tex[gDepthClutTable[(gOtz >> 7) + (f->clut & 0x700)]];
        gNextRawFT4 = prim + 1;
        AddPrim(gCurOt + (gOtz >> 3), prim);
    }
}

void drawFadedMirrorQuadTwoSided(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    gOtz = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gGteFlag) + 0x12C;
    if (gOtz >= 0x20 && gOtz < 0x1771 && !(gGteFlag & ~0x1FFF)) {
        prim = gNextRawFT4;
        tex = (u16 *)((u8 *)gTexInfo + f->tex);
        prim->uv1 = tex[0];
        prim->uv0 = tex[2];
        *(s16 *)&prim->uv3 = tex[4];
        *(s16 *)&prim->uv2 = tex[5];
        prim->tpage = tex[3];
        prim->clut = tex[gDepthClutTable[(gOtz >> 7) + (f->clut & 0x700)]];
        gNextRawFT4 = prim + 1;
        AddPrim(gCurOt + (gOtz >> 3), prim);
    }
}

void drawFadedTri(Unk80030328_Face *f) {
    PackedFT3 *prim = gNextPrim;
    PackedFT3 *start = prim;
    u16 *tex;

    if ((u8 *)prim - gPrimStart > 0xD7DFU) {
        return;
    }
    if (RotNclip3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &gGteP, &gOtz, &gGteFlag) > 0 && gOtz >= 0x20 && gOtz < 0x1771 && !(gGteFlag & ~0x1FFF)) {
        tex = (u16 *)((u8 *)gTexInfo + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->clut = tex[gDepthClutTable[(gOtz >> 7) + (f->clut & 0x700)]];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        prim++;
        AddPrim(gCurOt + (gOtz >> 3), start);
        gNextPrim = prim;
    }
}

void drawFadedTriTwoSided(Unk80030328_Face *f) {
    PackedFT3 *prim = gNextPrim;
    PackedFT3 *start = prim;
    u16 *tex;

    if ((u8 *)prim - gPrimStart > 0xD7DFU) {
        return;
    }
    gOtz = RotTransPers3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &gGteP, &gGteFlag);
    if (gOtz >= 0x20 && gOtz < 0x1771 && !(gGteFlag & ~0x1FFF)) {
        tex = (u16 *)((u8 *)gTexInfo + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->clut = tex[gDepthClutTable[(gOtz >> 7) + (f->clut & 0x700)]];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        prim++;
        AddPrim(gCurOt + (gOtz >> 3), start);
        gNextPrim = prim;
    }
}

void drawFadedTriTwoSided2(Unk80030328_Face *f) {
    PackedFT3 *prim = gNextPrim;
    PackedFT3 *start = prim;
    u16 *tex;

    if ((u8 *)prim - gPrimStart > 0xD7DFU) {
        return;
    }
    gOtz = RotTransPers3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &gGteP, &gGteFlag) + 0x12C;
    if (gOtz >= 0x20 && gOtz < 0x1771 && !(gGteFlag & ~0x1FFF)) {
        tex = (u16 *)((u8 *)gTexInfo + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->clut = tex[gDepthClutTable[(gOtz >> 7) + (f->clut & 0x700)]];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        prim++;
        AddPrim(gCurOt + (gOtz >> 3), start);
        gNextPrim = prim;
    }
}

void projectClamped(s32 *xy, VECTOR *v);
s16 clipQuadFT4(PackedFT4 *p);
void splitQuadCenter(POLY_FT4 *p, POLY_FT4 *q);

void drawSplitFadedQuadTwoSided(Unk80030328_Face *f) {
    PackedFT4 *prim;
    HalfUvFT3 *t;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    gOtz = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gGteFlag);
    if (gGteFlag & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &gGteFlag);
        RotTrans(f->v[1], &v1, &gGteFlag);
        RotTrans(f->v[2], &v2, &gGteFlag);
        RotTrans(f->v[3], &v3, &gGteFlag);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        projectClamped(&gNextRawFT4->xy0, &v3);
        projectClamped(&gNextRawFT4->xy1, &v2);
        projectClamped(&gNextRawFT4->xy3, &v1);
        projectClamped(&gNextRawFT4->xy2, &v0);
        gOtz = v0.vz >> 2;
        if (gOtz < 0x58) {
            gOtz = 0x58;
        }
    }
    prim = gNextRawFT4;
    tex = (u16 *)((u8 *)gTexInfo + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[5];
    prim->clut = tex[gDepthClutTable[(gOtz >> 7) + (f->clut & 0x700)]];
    gOtz += 0x12C;
    switch (clipQuadFT4(prim)) {
    case 1:
        t = gNextPrim;
        *(u32 *)&t->uv0 = *(u32 *)&gNextRawFT4->uv0;
        *(u32 *)&t->uv1 = *(u32 *)&gNextRawFT4->uv1;
        *(u32 *)&t->uv2 = *(u32 *)&gNextRawFT4->uv2;
        *(s32 *)&t->x0 = gNextRawFT4->xy0;
        *(s32 *)&t->x1 = gNextRawFT4->xy1;
        *(s32 *)&t->x2 = gNextRawFT4->xy2;
        SetPolyFT3(t);
        SetShadeTex(t, 1);
        if (gOtz < 0x58) {
            gOtz = 0x58;
        }
        AddPrim(gCurOt + (gOtz >> 3), t++);
        gNextPrim = t;
        break;
    case 0:
        splitQuadCenter((POLY_FT4 *)gNextRawFT4, (POLY_FT4 *)(gNextRawFT4 + 1));
        AddPrim(gCurOt + (gOtz >> 3), gNextRawFT4++);
        AddPrim(gCurOt + (gOtz >> 3), gNextRawFT4++);
        break;
    }
}

void drawSplitFadedQuadTwoSided2(Unk80030328_Face *f) {
    PackedFT4 *prim;
    HalfUvFT3 *t;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    gOtz = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gGteFlag);
    if (gGteFlag & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &gGteFlag);
        RotTrans(f->v[1], &v1, &gGteFlag);
        RotTrans(f->v[2], &v2, &gGteFlag);
        RotTrans(f->v[3], &v3, &gGteFlag);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        projectClamped(&gNextRawFT4->xy0, &v3);
        projectClamped(&gNextRawFT4->xy1, &v2);
        projectClamped(&gNextRawFT4->xy3, &v1);
        projectClamped(&gNextRawFT4->xy2, &v0);
        gOtz = v0.vz >> 2;
        if (gOtz < 0x58) {
            gOtz = 0x58;
        }
    }
    prim = gNextRawFT4;
    tex = (u16 *)((u8 *)gTexInfo + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[5];
    prim->clut = tex[gDepthClutTable[(gOtz >> 7) + (f->clut & 0x700)]];
    switch (clipQuadFT4(prim)) {
    case 1:
        t = gNextPrim;
        *(u32 *)&t->uv0 = *(u32 *)&gNextRawFT4->uv0;
        *(u32 *)&t->uv1 = *(u32 *)&gNextRawFT4->uv1;
        *(u32 *)&t->uv2 = *(u32 *)&gNextRawFT4->uv2;
        *(s32 *)&t->x0 = gNextRawFT4->xy0;
        *(s32 *)&t->x1 = gNextRawFT4->xy1;
        *(s32 *)&t->x2 = gNextRawFT4->xy2;
        SetPolyFT3(t);
        SetShadeTex(t, 1);
        if (gOtz < 0x58) {
            gOtz = 0x58;
        }
        AddPrim(gCurOt + (gOtz >> 3), t++);
        gNextPrim = t;
        break;
    case 0:
        splitQuadCenter((POLY_FT4 *)gNextRawFT4, (POLY_FT4 *)(gNextRawFT4 + 1));
        AddPrim(gCurOt + (gOtz >> 3), gNextRawFT4++);
        AddPrim(gCurOt + (gOtz >> 3), gNextRawFT4++);
        break;
    }
}

void drawSplitFadedMirrorQuadTwoSided(Unk80030328_Face *f) {
    PackedFT4 *prim;
    HalfUvFT3 *t;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    gOtz = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gGteFlag);
    if (gGteFlag & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &gGteFlag);
        RotTrans(f->v[1], &v1, &gGteFlag);
        RotTrans(f->v[2], &v2, &gGteFlag);
        RotTrans(f->v[3], &v3, &gGteFlag);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        projectClamped(&gNextRawFT4->xy0, &v3);
        projectClamped(&gNextRawFT4->xy1, &v2);
        projectClamped(&gNextRawFT4->xy3, &v1);
        projectClamped(&gNextRawFT4->xy2, &v0);
        gOtz = v0.vz >> 2;
        if (gOtz < 0x58) {
            gOtz = 0x58;
        }
    }
    prim = gNextRawFT4;
    tex = (u16 *)((u8 *)gTexInfo + f->tex);
    prim->uv1 = tex[0];
    prim->uv0 = tex[2];
    *(s16 *)&prim->uv3 = tex[4];
    *(s16 *)&prim->uv2 = tex[5];
    prim->tpage = tex[3];
    prim->clut = tex[gDepthClutTable[(gOtz >> 7) + (f->clut & 0x700)]];
    gOtz += 0x12C;
    switch (clipQuadFT4(prim)) {
    case 1:
        t = gNextPrim;
        *(u32 *)&t->uv0 = *(u32 *)&gNextRawFT4->uv0;
        *(u32 *)&t->uv1 = *(u32 *)&gNextRawFT4->uv1;
        *(u32 *)&t->uv2 = *(u32 *)&gNextRawFT4->uv2;
        *(s32 *)&t->x0 = gNextRawFT4->xy0;
        *(s32 *)&t->x1 = gNextRawFT4->xy1;
        *(s32 *)&t->x2 = gNextRawFT4->xy2;
        SetPolyFT3(t);
        SetShadeTex(t, 1);
        if (gOtz < 0x58) {
            gOtz = 0x58;
        }
        AddPrim(gCurOt + (gOtz >> 3), t++);
        gNextPrim = t;
        break;
    case 0:
        splitQuadCenter((POLY_FT4 *)gNextRawFT4, (POLY_FT4 *)(gNextRawFT4 + 1));
        AddPrim(gCurOt + (gOtz >> 3), gNextRawFT4++);
        AddPrim(gCurOt + (gOtz >> 3), gNextRawFT4++);
        break;
    }
}

void drawSplitFadedMirrorQuadTwoSided2(Unk80030328_Face *f) {
    PackedFT4 *prim;
    HalfUvFT3 *t;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    gOtz = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gGteFlag);
    if (gGteFlag & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &gGteFlag);
        RotTrans(f->v[1], &v1, &gGteFlag);
        RotTrans(f->v[2], &v2, &gGteFlag);
        RotTrans(f->v[3], &v3, &gGteFlag);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        projectClamped(&gNextRawFT4->xy0, &v3);
        projectClamped(&gNextRawFT4->xy1, &v2);
        projectClamped(&gNextRawFT4->xy3, &v1);
        projectClamped(&gNextRawFT4->xy2, &v0);
        gOtz = v0.vz >> 2;
        if (gOtz < 0x58) {
            gOtz = 0x58;
        }
    }
    prim = gNextRawFT4;
    tex = (u16 *)((u8 *)gTexInfo + f->tex);
    prim->uv1 = tex[0];
    prim->uv0 = tex[2];
    *(s16 *)&prim->uv3 = tex[4];
    *(s16 *)&prim->uv2 = tex[5];
    prim->tpage = tex[3];
    prim->clut = tex[gDepthClutTable[(gOtz >> 7) + (f->clut & 0x700)]];
    switch (clipQuadFT4(prim)) {
    case 1:
        t = gNextPrim;
        *(u32 *)&t->uv0 = *(u32 *)&gNextRawFT4->uv0;
        *(u32 *)&t->uv1 = *(u32 *)&gNextRawFT4->uv1;
        *(u32 *)&t->uv2 = *(u32 *)&gNextRawFT4->uv2;
        *(s32 *)&t->x0 = gNextRawFT4->xy0;
        *(s32 *)&t->x1 = gNextRawFT4->xy1;
        *(s32 *)&t->x2 = gNextRawFT4->xy2;
        SetPolyFT3(t);
        SetShadeTex(t, 1);
        if (gOtz < 0x58) {
            gOtz = 0x58;
        }
        AddPrim(gCurOt + (gOtz >> 3), t++);
        gNextPrim = t;
        break;
    case 0:
        splitQuadCenter((POLY_FT4 *)gNextRawFT4, (POLY_FT4 *)(gNextRawFT4 + 1));
        AddPrim(gCurOt + (gOtz >> 3), gNextRawFT4++);
        AddPrim(gCurOt + (gOtz >> 3), gNextRawFT4++);
        break;
    }
}

extern void SetPolyGT4(void *p);

void drawFadedMirrorQuadTwoSided2(Unk80030328_Face *f) {
    PackedGT4 *prim = gNextPrim;
    PackedGT4 *start = prim;
    u16 *tex;

    if ((u8 *)prim - gPrimStart > 0xD7CBU) {
        return;
    }
    if (gDrawView == 7) {
        return;
    }
    gOtz = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &gGteP, &gGteFlag);
    if (gOtz >= 0x20 && gOtz < 0x1771 && !(gGteFlag & ~0x1FFF)) {
        tex = (u16 *)((u8 *)gTexInfo + f->tex);
        prim->uv0 = tex[0];
        prim->uv1 = tex[0x12];
        prim->uv2 = tex[4];
        prim->uv3 = tex[6];
        prim->tpage = tex[3];
        prim->clut = tex[gDepthClutTable[(gOtz >> 7) + (f->clut & 0x700)]];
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
        AddPrim(gCurOt + (gOtz >> 3), start);
        gNextPrim = prim;
    }
}

void drawSplitFadedTriTwoSided(Unk80030328_Face *f) {
    HalfUvFT3 *prim = gNextPrim;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    if ((u32)((u8 *)prim - gPrimStart) > 0xD7DF) {
        return;
    }
    gOtz = RotTransPers3(f->v[2], f->v[1], f->v[0], (s32 *)&prim->x0, (s32 *)&prim->x1, (s32 *)&prim->x2, &gGteP, &gGteFlag);
    if (gGteFlag & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &gGteFlag);
        RotTrans(f->v[1], &v1, &gGteFlag);
        RotTrans(f->v[2], &v2, &gGteFlag);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0) {
            return;
        }
        projectClamped((s32 *)&prim->x0, &v2);
        projectClamped((s32 *)&prim->x1, &v1);
        projectClamped((s32 *)&prim->x2, &v0);
        gOtz = v0.vz >> 2;
        if (gOtz < 0) {
            gOtz = 0;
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
    if (gOtz < 0x20 || gOtz > 0x1770 || (gGteFlag & ~0x1FFF)) {
        return;
    }
    tex = (u16 *)((u8 *)gTexInfo + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    prim->uv2 = tex[4];
    prim->clut = tex[gDepthClutTable[(gOtz >> 7) + (f->clut & 0x700)]];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    AddPrim(gCurOt + (gOtz >> 3), prim++);
    gNextPrim = prim;
}

void drawSplitFadedTri(Unk80030328_Face *f) {
    HalfUvFT3 *prim = gNextPrim;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    if ((u32)((u8 *)prim - gPrimStart) > 0xD7DF) {
        return;
    }
    if (RotNclip3(f->v[2], f->v[1], f->v[0], (s32 *)&prim->x0, (s32 *)&prim->x1, (s32 *)&prim->x2, &gGteP, &gOtz, &gGteFlag) <= 0) {
        return;
    }
    if (gGteFlag & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &gGteFlag);
        RotTrans(f->v[1], &v1, &gGteFlag);
        RotTrans(f->v[2], &v2, &gGteFlag);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0) {
            return;
        }
        projectClamped((s32 *)&prim->x0, &v2);
        projectClamped((s32 *)&prim->x1, &v1);
        projectClamped((s32 *)&prim->x2, &v0);
        gOtz = v0.vz >> 2;
        if (gOtz < 0) {
            gOtz = 0;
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
    if (gOtz < 0x20 || gOtz > 0x1770 || (gGteFlag & ~0x1FFF)) {
        return;
    }
    tex = (u16 *)((u8 *)gTexInfo + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    prim->uv2 = tex[4];
    prim->clut = tex[gDepthClutTable[(gOtz >> 7) + (f->clut & 0x700)]];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    AddPrim(gCurOt + (gOtz >> 3), prim++);
    gNextPrim = prim;
}

void drawSplitFadedTriTwoSided2(Unk80030328_Face *f) {
    HalfUvFT3 *prim = gNextPrim;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    if ((u32)((u8 *)prim - gPrimStart) > 0xD7DF) {
        return;
    }
    gOtz = RotTransPers3(f->v[2], f->v[1], f->v[0], (s32 *)&prim->x0, (s32 *)&prim->x1, (s32 *)&prim->x2, &gGteP, &gGteFlag);
    if (gGteFlag & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &gGteFlag);
        RotTrans(f->v[1], &v1, &gGteFlag);
        RotTrans(f->v[2], &v2, &gGteFlag);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0) {
            return;
        }
        projectClamped((s32 *)&prim->x0, &v2);
        projectClamped((s32 *)&prim->x1, &v1);
        projectClamped((s32 *)&prim->x2, &v0);
        gOtz = v0.vz >> 2;
        if (gOtz < 0) {
            gOtz = 0;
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
    tex = (u16 *)((u8 *)gTexInfo + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    *(s16 *)&prim->uv2 = tex[4];
    prim->clut = tex[gDepthClutTable[(gOtz >> 7) + (f->clut & 0x700)]];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    gOtz += 0x12C;
    if (gOtz < 0x20 || gOtz > 0x1770 || (gGteFlag & ~0x1FFF)) {
        return;
    }
    AddPrim(gCurOt + (gOtz >> 3), prim++);
    gNextPrim = prim;
}

s32 func_800857A8(s32 xy0, s32 xy1, s32 xy2);

void drawSplitFadedQuadTwoSided3(Unk80030328_Face *f) {
    PackedFT4 *prim;
    HalfUvFT3 *t;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    gOtz = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gGteFlag);
    if (gGteFlag & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &gGteFlag);
        RotTrans(f->v[1], &v1, &gGteFlag);
        RotTrans(f->v[2], &v2, &gGteFlag);
        RotTrans(f->v[3], &v3, &gGteFlag);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        projectClamped(&gNextRawFT4->xy0, &v3);
        projectClamped(&gNextRawFT4->xy1, &v2);
        projectClamped(&gNextRawFT4->xy3, &v1);
        projectClamped(&gNextRawFT4->xy2, &v0);
        gOtz = v0.vz >> 2;
        if (gOtz < 0) {
            gOtz = 0;
        }
    }
    if (gOtz < 0x20 || gOtz > 0x1770 || (gGteFlag & ~0x1FFF)) {
        return;
    }
    if (func_800857A8(gNextRawFT4->xy0, gNextRawFT4->xy1, gNextRawFT4->xy3) <= 0) {
        return;
    }
    prim = gNextRawFT4;
    tex = (u16 *)((u8 *)gTexInfo + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[5];
    prim->clut = tex[gDepthClutTable[(gOtz >> 7) + (f->clut & 0x700)]];
    switch (clipQuadFT4(prim)) {
    case 1:
        t = gNextPrim;
        *(u32 *)&t->uv0 = *(u32 *)&gNextRawFT4->uv0;
        *(u32 *)&t->uv1 = *(u32 *)&gNextRawFT4->uv1;
        *(u32 *)&t->uv2 = *(u32 *)&gNextRawFT4->uv2;
        *(s32 *)&t->x0 = gNextRawFT4->xy0;
        *(s32 *)&t->x1 = gNextRawFT4->xy1;
        *(s32 *)&t->x2 = gNextRawFT4->xy2;
        SetPolyFT3(t);
        SetShadeTex(t, 1);
        if (gOtz < 0x58) {
            gOtz = 0x58;
        }
        AddPrim(gCurOt + (gOtz >> 3), t++);
        gNextPrim = t;
        break;
    case 0:
        splitQuadCenter((POLY_FT4 *)gNextRawFT4, (POLY_FT4 *)(gNextRawFT4 + 1));
        AddPrim(gCurOt + (gOtz >> 3), gNextRawFT4++);
        AddPrim(gCurOt + (gOtz >> 3), gNextRawFT4++);
        break;
    }
}

void drawSplitMirrorFlippedQuadTwoSided(Unk80030328_Face *f) {
    PackedFT4 *prim;
    HalfUvFT3 *t;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    gOtz = RotTransPers4(f->v[0], f->v[1], f->v[2], f->v[3], &gNextRawFT4->xy2, &gNextRawFT4->xy3, &gNextRawFT4->xy1, &gNextRawFT4->xy0, &gGteP, &gGteFlag);
    if (gGteFlag & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &gGteFlag);
        RotTrans(f->v[1], &v1, &gGteFlag);
        RotTrans(f->v[2], &v2, &gGteFlag);
        RotTrans(f->v[3], &v3, &gGteFlag);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        projectClamped(&gNextRawFT4->xy0, &v3);
        projectClamped(&gNextRawFT4->xy1, &v2);
        projectClamped(&gNextRawFT4->xy3, &v1);
        projectClamped(&gNextRawFT4->xy2, &v0);
        gOtz = v0.vz >> 2;
        if (gOtz < 0x58) {
            gOtz = 0x58;
        }
    }
    prim = gNextRawFT4;
    tex = (u16 *)((u8 *)gTexInfo + f->tex);
    prim->uv1 = tex[0];
    prim->uv0 = tex[2];
    *(s16 *)&prim->uv3 = tex[4];
    *(s16 *)&prim->uv2 = tex[5];
    prim->tpage = tex[3];
    prim->clut = tex[(f->clut >> 8) + 12];
    switch (clipQuadFT4(prim)) {
    case 1:
        t = gNextPrim;
        *(u32 *)&t->uv0 = *(u32 *)&gNextRawFT4->uv0;
        *(u32 *)&t->uv1 = *(u32 *)&gNextRawFT4->uv1;
        *(u32 *)&t->uv2 = *(u32 *)&gNextRawFT4->uv2;
        *(s32 *)&t->x0 = gNextRawFT4->xy0;
        *(s32 *)&t->x1 = gNextRawFT4->xy1;
        *(s32 *)&t->x2 = gNextRawFT4->xy2;
        SetPolyFT3(t);
        SetShadeTex(t, 1);
        if (gOtz < 0x58) {
            gOtz = 0x58;
        }
        AddPrim(gCurOt + (gOtz >> 3), t++);
        gNextPrim = t;
        break;
    case 0:
        splitQuadCenter((POLY_FT4 *)gNextRawFT4, (POLY_FT4 *)(gNextRawFT4 + 1));
        AddPrim(gCurOt + (gOtz >> 3), gNextRawFT4++);
        AddPrim(gCurOt + (gOtz >> 3), gNextRawFT4++);
        break;
    }
}

void splitQuadCenter(POLY_FT4 *p, POLY_FT4 *q) {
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

void splitQuadRows(POLY_FT4 *p, POLY_FT4 *q) {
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

void splitQuadColumns(POLY_FT4 *p, POLY_FT4 *q) {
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

void projectClamped(s32 *xy, VECTOR *v) {
    s16 *p = (s16 *)xy;
    s32 x;
    s32 y;

    if (v->vz < 16) {
        x = gScreenCenterX + v->vx * 16;
        y = gScreenCenterY + v->vy * 16 + gScreenOffsetY;
    } else {
        x = gScreenCenterX + (v->vx << 8) / v->vz;
        y = gScreenCenterY + (v->vy << 8) / v->vz + gScreenOffsetY;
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

void drawSplitTriTwoSided(Unk80030328_Face *f) {
    HalfUvFT3 *prim = gNextPrim;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    if ((u32)((u8 *)prim - gPrimStart) > 0xD7DF) {
        return;
    }
    gOtz = RotTransPers3(f->v[2], f->v[1], f->v[0], (s32 *)&prim->x0, (s32 *)&prim->x1, (s32 *)&prim->x2, &gGteP, &gGteFlag);
    if (gGteFlag & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &gGteFlag);
        RotTrans(f->v[1], &v1, &gGteFlag);
        RotTrans(f->v[2], &v2, &gGteFlag);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0) {
            return;
        }
        projectClamped((s32 *)&prim->x0, &v2);
        projectClamped((s32 *)&prim->x1, &v1);
        projectClamped((s32 *)&prim->x2, &v0);
        gOtz = v0.vz >> 2;
        if (gOtz < 0x58) {
            gOtz = 0x58;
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
    tex = (u16 *)((u8 *)gTexInfo + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    prim->uv2 = tex[4];
    prim->clut = tex[(f->clut >> 8) + 12];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    AddPrim(gCurOt + (gOtz >> 3), prim++);
    gNextPrim = prim;
}

void drawSplitTri(Unk80030328_Face *f) {
    HalfUvFT3 *prim = gNextPrim;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    if ((u32)((u8 *)prim - gPrimStart) > 0xD7DF) {
        return;
    }
    if (RotNclip3(f->v[2], f->v[1], f->v[0], (s32 *)&prim->x0, (s32 *)&prim->x1, (s32 *)&prim->x2, &gGteP, &gOtz, &gGteFlag) <= 0) {
        return;
    }
    if (gGteFlag & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &gGteFlag);
        RotTrans(f->v[1], &v1, &gGteFlag);
        RotTrans(f->v[2], &v2, &gGteFlag);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0) {
            return;
        }
        projectClamped((s32 *)&prim->x0, &v2);
        projectClamped((s32 *)&prim->x1, &v1);
        projectClamped((s32 *)&prim->x2, &v0);
        gOtz = v0.vz >> 2;
        if (gOtz < 0x58) {
            gOtz = 0x58;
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
    tex = (u16 *)((u8 *)gTexInfo + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    prim->uv2 = tex[4];
    prim->clut = tex[(f->clut >> 8) + 12];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    AddPrim(gCurOt + (gOtz >> 3), prim++);
    gNextPrim = prim;
}

void drawSplitTriTwoSidedBack(Unk80030328_Face *f) {
    HalfUvFT3 *prim = gNextPrim;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    if ((u32)((u8 *)prim - gPrimStart) > 0xD7DF) {
        return;
    }
    RotTransPers3(f->v[2], f->v[1], f->v[0], (s32 *)&prim->x0, (s32 *)&prim->x1, (s32 *)&prim->x2, &gGteP, &gGteFlag);
    if (gGteFlag & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &gGteFlag);
        RotTrans(f->v[1], &v1, &gGteFlag);
        RotTrans(f->v[2], &v2, &gGteFlag);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0) {
            return;
        }
        projectClamped((s32 *)&prim->x0, &v2);
        projectClamped((s32 *)&prim->x1, &v1);
        projectClamped((s32 *)&prim->x2, &v0);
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
    tex = (u16 *)((u8 *)gTexInfo + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    prim->uv2 = tex[4];
    prim->clut = tex[(f->clut >> 8) + 12];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    AddPrim(gCurOt + 0x3FB, prim++);
    gNextPrim = prim;
}

void drawSplitTriTwoSidedBack2(Unk80030328_Face *f) {
    HalfUvFT3 *prim = gNextPrim;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    if ((u32)((u8 *)prim - gPrimStart) > 0xD7DF) {
        return;
    }
    RotTransPers3(f->v[2], f->v[1], f->v[0], (s32 *)&prim->x0, (s32 *)&prim->x1, (s32 *)&prim->x2, &gGteP, &gGteFlag);
    if (gGteFlag & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &gGteFlag);
        RotTrans(f->v[1], &v1, &gGteFlag);
        RotTrans(f->v[2], &v2, &gGteFlag);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0) {
            return;
        }
        projectClamped((s32 *)&prim->x0, &v2);
        projectClamped((s32 *)&prim->x1, &v1);
        projectClamped((s32 *)&prim->x2, &v0);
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
    tex = (u16 *)((u8 *)gTexInfo + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    prim->uv2 = tex[4];
    prim->clut = tex[(f->clut >> 8) + 12];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    AddPrim(gCurOt + 0x3FC, prim++);
    gNextPrim = prim;
}

void drawSplitQuadTwoSided(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    gOtz = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gGteFlag);
    if (gGteFlag & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &gGteFlag);
        RotTrans(f->v[1], &v1, &gGteFlag);
        RotTrans(f->v[2], &v2, &gGteFlag);
        RotTrans(f->v[3], &v3, &gGteFlag);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        projectClamped(&gNextRawFT4->xy0, &v3);
        projectClamped(&gNextRawFT4->xy1, &v2);
        projectClamped(&gNextRawFT4->xy3, &v1);
        projectClamped(&gNextRawFT4->xy2, &v0);
        gOtz = v0.vz >> 2;
        if (gOtz < 0x58) {
            gOtz = 0x58;
        }
    }
    prim = gNextRawFT4;
    tex = (u16 *)((u8 *)gTexInfo + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[5];
    gOtz = 0x1FD8;
    prim->clut = tex[(f->clut >> 8) + 12];
    splitQuadCenter((POLY_FT4 *)prim, (POLY_FT4 *)(prim + 1));
    AddPrim(gCurOt + (gOtz >> 3), gNextRawFT4++);
    AddPrim(gCurOt + (gOtz >> 3), gNextRawFT4++);
}

void drawSplitQuadTwoSided2(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    gOtz = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gGteFlag);
    if (gGteFlag & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &gGteFlag);
        RotTrans(f->v[1], &v1, &gGteFlag);
        RotTrans(f->v[2], &v2, &gGteFlag);
        RotTrans(f->v[3], &v3, &gGteFlag);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        projectClamped(&gNextRawFT4->xy0, &v3);
        projectClamped(&gNextRawFT4->xy1, &v2);
        projectClamped(&gNextRawFT4->xy3, &v1);
        projectClamped(&gNextRawFT4->xy2, &v0);
        gOtz = v0.vz >> 2;
        if (gOtz < 0x58) {
            gOtz = 0x58;
        }
    }
    prim = gNextRawFT4;
    tex = (u16 *)((u8 *)gTexInfo + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[5];
    gOtz = 0x1FE0;
    prim->clut = tex[(f->clut >> 8) + 12];
    splitQuadCenter((POLY_FT4 *)prim, (POLY_FT4 *)(prim + 1));
    AddPrim(gCurOt + (gOtz >> 3), gNextRawFT4++);
    AddPrim(gCurOt + (gOtz >> 3), gNextRawFT4++);
}

void drawSplitMirrorQuadTwoSided(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    gOtz = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gGteFlag);
    if (gGteFlag & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &gGteFlag);
        RotTrans(f->v[1], &v1, &gGteFlag);
        RotTrans(f->v[2], &v2, &gGteFlag);
        RotTrans(f->v[3], &v3, &gGteFlag);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        projectClamped(&gNextRawFT4->xy0, &v3);
        projectClamped(&gNextRawFT4->xy1, &v2);
        projectClamped(&gNextRawFT4->xy3, &v1);
        projectClamped(&gNextRawFT4->xy2, &v0);
        gOtz = v0.vz >> 2;
        if (gOtz < 0x58) {
            gOtz = 0x58;
        }
    }
    prim = gNextRawFT4;
    tex = (u16 *)((u8 *)gTexInfo + f->tex);
    prim->uv1 = tex[0];
    prim->uv0 = tex[2];
    *(s16 *)&prim->uv3 = tex[4];
    *(s16 *)&prim->uv2 = tex[5];
    prim->tpage = tex[3];
    gOtz = 0x1FD8;
    prim->clut = tex[(f->clut >> 8) + 12];
    splitQuadCenter((POLY_FT4 *)prim, (POLY_FT4 *)(prim + 1));
    AddPrim(gCurOt + (gOtz >> 3), gNextRawFT4++);
    AddPrim(gCurOt + (gOtz >> 3), gNextRawFT4++);
}

void drawSplitQuadTwoSided3(Unk80030328_Face *f) {
    PackedFT4 *prim;
    HalfUvFT3 *t;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    gOtz = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gGteFlag);
    if (gGteFlag & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &gGteFlag);
        RotTrans(f->v[1], &v1, &gGteFlag);
        RotTrans(f->v[2], &v2, &gGteFlag);
        RotTrans(f->v[3], &v3, &gGteFlag);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        projectClamped(&gNextRawFT4->xy0, &v3);
        projectClamped(&gNextRawFT4->xy1, &v2);
        projectClamped(&gNextRawFT4->xy3, &v1);
        projectClamped(&gNextRawFT4->xy2, &v0);
        gOtz = v0.vz >> 2;
        if (gOtz < 0x58) {
            gOtz = 0x58;
        }
    }
    prim = gNextRawFT4;
    tex = (u16 *)((u8 *)gTexInfo + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[5];
    prim->clut = tex[(f->clut >> 8) + 12];
    switch (clipQuadFT4(prim)) {
    case 1:
        t = gNextPrim;
        *(u32 *)&t->uv0 = *(u32 *)&gNextRawFT4->uv0;
        *(u32 *)&t->uv1 = *(u32 *)&gNextRawFT4->uv1;
        *(u32 *)&t->uv2 = *(u32 *)&gNextRawFT4->uv2;
        *(s32 *)&t->x0 = gNextRawFT4->xy0;
        *(s32 *)&t->x1 = gNextRawFT4->xy1;
        *(s32 *)&t->x2 = gNextRawFT4->xy2;
        SetPolyFT3(t);
        SetShadeTex(t, 1);
        if (gOtz < 0x58) {
            gOtz = 0x58;
        }
        AddPrim(gCurOt + (gOtz >> 3), t++);
        gNextPrim = t;
        break;
    case 0:
        splitQuadCenter((POLY_FT4 *)gNextRawFT4, (POLY_FT4 *)(gNextRawFT4 + 1));
        AddPrim(gCurOt + (gOtz >> 3), gNextRawFT4++);
        AddPrim(gCurOt + (gOtz >> 3), gNextRawFT4++);
        break;
    }
}

void drawSplitMirrorQuadTwoSided2(Unk80030328_Face *f) {
    PackedFT4 *prim;
    HalfUvFT3 *t;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    gOtz = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gGteFlag);
    if (gGteFlag & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &gGteFlag);
        RotTrans(f->v[1], &v1, &gGteFlag);
        RotTrans(f->v[2], &v2, &gGteFlag);
        RotTrans(f->v[3], &v3, &gGteFlag);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        projectClamped(&gNextRawFT4->xy0, &v3);
        projectClamped(&gNextRawFT4->xy1, &v2);
        projectClamped(&gNextRawFT4->xy3, &v1);
        projectClamped(&gNextRawFT4->xy2, &v0);
        gOtz = v0.vz >> 2;
        if (gOtz < 0x58) {
            gOtz = 0x58;
        }
    }
    prim = gNextRawFT4;
    tex = (u16 *)((u8 *)gTexInfo + f->tex);
    prim->uv1 = tex[0];
    prim->uv0 = tex[2];
    *(s16 *)&prim->uv3 = tex[4];
    *(s16 *)&prim->uv2 = tex[5];
    prim->tpage = tex[3];
    prim->clut = tex[(f->clut >> 8) + 12];
    switch (clipQuadFT4(prim)) {
    case 1:
        t = gNextPrim;
        *(u32 *)&t->uv0 = *(u32 *)&gNextRawFT4->uv0;
        *(u32 *)&t->uv1 = *(u32 *)&gNextRawFT4->uv1;
        *(u32 *)&t->uv2 = *(u32 *)&gNextRawFT4->uv2;
        *(s32 *)&t->x0 = gNextRawFT4->xy0;
        *(s32 *)&t->x1 = gNextRawFT4->xy1;
        *(s32 *)&t->x2 = gNextRawFT4->xy2;
        SetPolyFT3(t);
        SetShadeTex(t, 1);
        if (gOtz < 0x58) {
            gOtz = 0x58;
        }
        AddPrim(gCurOt + (gOtz >> 3), t++);
        gNextPrim = t;
        break;
    case 0:
        splitQuadCenter((POLY_FT4 *)gNextRawFT4, (POLY_FT4 *)(gNextRawFT4 + 1));
        AddPrim(gCurOt + (gOtz >> 3), gNextRawFT4++);
        AddPrim(gCurOt + (gOtz >> 3), gNextRawFT4++);
        break;
    }
}

void drawSplitQuadTwoSided4(Unk80030328_Face *f) {
    PackedFT4 *prim;
    HalfUvFT3 *t;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    gOtz = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gGteFlag);
    if (gGteFlag & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &gGteFlag);
        RotTrans(f->v[1], &v1, &gGteFlag);
        RotTrans(f->v[2], &v2, &gGteFlag);
        RotTrans(f->v[3], &v3, &gGteFlag);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        projectClamped(&gNextRawFT4->xy0, &v3);
        projectClamped(&gNextRawFT4->xy1, &v2);
        projectClamped(&gNextRawFT4->xy3, &v1);
        projectClamped(&gNextRawFT4->xy2, &v0);
        gOtz = v0.vz >> 2;
        if (gOtz < 0x58) {
            gOtz = 0x58;
        }
    }
    if (func_800857A8(gNextRawFT4->xy0, gNextRawFT4->xy1, gNextRawFT4->xy3) <= 0) {
        return;
    }
    prim = gNextRawFT4;
    tex = (u16 *)((u8 *)gTexInfo + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[5];
    prim->clut = tex[(f->clut >> 8) + 12];
    switch (clipQuadFT4(prim)) {
    case 1:
        t = gNextPrim;
        *(u32 *)&t->uv0 = *(u32 *)&gNextRawFT4->uv0;
        *(u32 *)&t->uv1 = *(u32 *)&gNextRawFT4->uv1;
        *(u32 *)&t->uv2 = *(u32 *)&gNextRawFT4->uv2;
        *(s32 *)&t->x0 = gNextRawFT4->xy0;
        *(s32 *)&t->x1 = gNextRawFT4->xy1;
        *(s32 *)&t->x2 = gNextRawFT4->xy2;
        SetPolyFT3(t);
        SetShadeTex(t, 1);
        if (gOtz < 0x58) {
            gOtz = 0x58;
        }
        AddPrim(gCurOt + (gOtz >> 3), t++);
        gNextPrim = t;
        break;
    case 0:
        splitQuadCenter((POLY_FT4 *)gNextRawFT4, (POLY_FT4 *)(gNextRawFT4 + 1));
        AddPrim(gCurOt + (gOtz >> 3), gNextRawFT4++);
        AddPrim(gCurOt + (gOtz >> 3), gNextRawFT4++);
        break;
    }
}

void drawSplitFlippedQuadTwoSided(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    gOtz = RotTransPers4(f->v[0], f->v[1], f->v[2], f->v[3], &gNextRawFT4->xy2, &gNextRawFT4->xy3, &gNextRawFT4->xy1, &gNextRawFT4->xy0, &gGteP, &gGteFlag);
    if (gGteFlag & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &gGteFlag);
        RotTrans(f->v[1], &v1, &gGteFlag);
        RotTrans(f->v[2], &v2, &gGteFlag);
        RotTrans(f->v[3], &v3, &gGteFlag);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        projectClamped(&gNextRawFT4->xy0, &v3);
        projectClamped(&gNextRawFT4->xy1, &v2);
        projectClamped(&gNextRawFT4->xy3, &v1);
        projectClamped(&gNextRawFT4->xy2, &v0);
        gOtz = v0.vz >> 2;
        if (gOtz < 0x58) {
            gOtz = 0x58;
        }
    }
    prim = gNextRawFT4;
    tex = (u16 *)((u8 *)gTexInfo + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[5];
    gOtz = 0x1FD8;
    prim->clut = tex[(f->clut >> 8) + 12];
    splitQuadCenter((POLY_FT4 *)prim, (POLY_FT4 *)(prim + 1));
    AddPrim(gCurOt + (gOtz >> 3), gNextRawFT4++);
    AddPrim(gCurOt + (gOtz >> 3), gNextRawFT4++);
}

void drawSplitFlippedQuadTwoSided2(Unk80030328_Face *f) {
    PackedFT4 *prim;
    HalfUvFT3 *t;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    gOtz = RotTransPers4(f->v[0], f->v[1], f->v[2], f->v[3], &gNextRawFT4->xy2, &gNextRawFT4->xy3, &gNextRawFT4->xy1, &gNextRawFT4->xy0, &gGteP, &gGteFlag);
    if (gGteFlag & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &gGteFlag);
        RotTrans(f->v[1], &v1, &gGteFlag);
        RotTrans(f->v[2], &v2, &gGteFlag);
        RotTrans(f->v[3], &v3, &gGteFlag);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        projectClamped(&gNextRawFT4->xy0, &v3);
        projectClamped(&gNextRawFT4->xy1, &v2);
        projectClamped(&gNextRawFT4->xy3, &v1);
        projectClamped(&gNextRawFT4->xy2, &v0);
        gOtz = v0.vz >> 2;
        if (gOtz < 0x58) {
            gOtz = 0x58;
        }
    }
    prim = gNextRawFT4;
    tex = (u16 *)((u8 *)gTexInfo + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[5];
    prim->clut = tex[(f->clut >> 8) + 12];
    switch (clipQuadFT4(prim)) {
    case 1:
        t = gNextPrim;
        *(u32 *)&t->uv0 = *(u32 *)&gNextRawFT4->uv0;
        *(u32 *)&t->uv1 = *(u32 *)&gNextRawFT4->uv1;
        *(u32 *)&t->uv2 = *(u32 *)&gNextRawFT4->uv2;
        *(s32 *)&t->x0 = gNextRawFT4->xy0;
        *(s32 *)&t->x1 = gNextRawFT4->xy1;
        *(s32 *)&t->x2 = gNextRawFT4->xy2;
        SetPolyFT3(t);
        SetShadeTex(t, 1);
        if (gOtz < 0x58) {
            gOtz = 0x58;
        }
        AddPrim(gCurOt + (gOtz >> 3), t++);
        gNextPrim = t;
        break;
    case 0:
        splitQuadCenter((POLY_FT4 *)gNextRawFT4, (POLY_FT4 *)(gNextRawFT4 + 1));
        AddPrim(gCurOt + (gOtz >> 3), gNextRawFT4++);
        AddPrim(gCurOt + (gOtz >> 3), gNextRawFT4++);
        break;
    }
}

void drawQuadClamped(Unk80030328_Face *f) {
    VECTOR v[4];
    PackedFT4 *p;

    if (f->v[3] == (SVECTOR *)-1) {
        return;
    }
    RotTrans(f->v[0], &v[0], &gGteFlag);
    RotTrans(f->v[1], &v[1], &gGteFlag);
    RotTrans(f->v[2], &v[2], &gGteFlag);
    RotTrans(f->v[3], &v[3], &gGteFlag);
    if (v[0].vz < 0 && v[1].vz < 0 && v[2].vz < 0 && v[3].vz < 0) {
        return;
    }
    projectClamped(&gNextRawFT4->xy0, &v[3]);
    projectClamped(&gNextRawFT4->xy1, &v[2]);
    projectClamped(&gNextRawFT4->xy3, &v[1]);
    projectClamped(&gNextRawFT4->xy2, &v[0]);
    if (func_800857A8(gNextRawFT4->xy0, gNextRawFT4->xy1, gNextRawFT4->xy2) <= 0) {
        return;
    }
    gOtz = v[0].vz >> 2;
    if (gOtz < 0x58) {
        gOtz = 0x58;
    }
    if (gOtz > 0x2000) {
        return;
    }
    p = gNextRawFT4;
    gNextRawFT4 = p + 1;
    AddPrim(gCurOt + (gOtz >> 3), p);
}

void drawTriClamped(Unk80030328_Face *f, PackedFT3 *prim) {
    VECTOR a;
    VECTOR b;
    VECTOR c;

    RotTrans(f->v[0], &a, &gGteFlag);
    RotTrans(f->v[1], &b, &gGteFlag);
    RotTrans(f->v[2], &c, &gGteFlag);
    if (a.vz < 0 && b.vz < 0 && c.vz < 0) {
        return;
    }
    projectClamped(&prim->xy0, &c);
    projectClamped(&prim->xy1, &b);
    projectClamped(&prim->xy2, &a);
    if (func_800857A8(prim->xy0, prim->xy1, prim->xy2) > 0) {
        gOtz = a.vz >> 2;
        if (gOtz < 0x58) {
            gOtz = 0x58;
        }
        if (gOtz <= 0x2000) {
            SetPolyFT3(prim);
            SetShadeTex(prim, 1);
            AddPrim(gCurOt + (gOtz >> 3), prim++);
            gNextPrim = prim;
        }
    }
}

void drawQuadClampedTwoSided(Unk80030328_Face *f) {
    VECTOR a;
    VECTOR b;
    VECTOR c;
    VECTOR d;

    if (f->v[3] == (SVECTOR *)-1) {
        return;
    }
    RotTrans(f->v[0], &a, &gGteFlag);
    RotTrans(f->v[1], &b, &gGteFlag);
    RotTrans(f->v[2], &c, &gGteFlag);
    RotTrans(f->v[3], &d, &gGteFlag);
    if (a.vz < 0 && b.vz < 0 && c.vz < 0 && d.vz < 0) {
        return;
    }
    projectClamped(&gNextRawFT4->xy0, &d);
    projectClamped(&gNextRawFT4->xy1, &c);
    projectClamped(&gNextRawFT4->xy3, &b);
    projectClamped(&gNextRawFT4->xy2, &a);
    gOtz = a.vz >> 2;
    if (gOtz < 0x58) {
        gOtz = 0x58;
    }
    if (gOtz <= 0x2000) {
        AddPrim(gCurOt + (gOtz >> 3), gNextRawFT4++);
    }
}

void drawShadowQuad(Unk80021854_Prim *q, s16 z) {
    PackedFT4 *prim = gNextPrim;
    SVECTOR **f = (SVECTOR **)q;
    u16 *tex;
    u8 c;
    u32 uv;

    RotTransPers4(f[3], f[2], f[1], f[0], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &gGteP, &gGteFlag);
    tex = (u16 *)((u8 *)gTexInfo + *(u16 *)&f[4]);
    *(u32 *)&prim->uv0 = *(u32 *)tex;
    SetPolyFT4(prim);
    if (gStage < 12) {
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
    if (gGteFlag & ~0x1FFF) {
        drawQuadClamped((Unk80030328_Face *)q);
        return;
    }
    AddPrim(gCurOt + z, prim++);
    gNextPrim = prim;
}

extern void drawQuadClamped(Unk80030328_Face *f);

void drawQuadTwoSidedFront(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    gOtz = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gGteFlag);
    prim = gNextRawFT4;
    tex = (u16 *)((u8 *)gTexInfo + f->tex);
    *(u32 *)&prim->uv0 = *(u32 *)tex;
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[5];
    if (gGteFlag & ~0x1FFF) {
        drawQuadClamped(f);
    } else if (gOtz > 0x40) {
        gNextRawFT4 = prim + 1;
        AddPrim(gCurOt + ((gOtz - 0x40) >> 3), prim);
    } else {
        gNextRawFT4 = prim + 1;
        AddPrim(gCurOt + 3, prim);
    }
}

void drawQuadFront(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gOtz, &gGteFlag) > 0) {
        prim = gNextRawFT4;
        tex = (u16 *)((u8 *)gTexInfo + f->tex);
        *(u32 *)&prim->uv0 = *(u32 *)tex;
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[5];
        if (gGteFlag & ~0x1FFF) {
            drawQuadClamped(f);
        } else if (gOtz > 0x40) {
            gNextRawFT4 = prim + 1;
            AddPrim(gCurOt + ((gOtz - 0x40) >> 3), prim);
        } else {
            gNextRawFT4 = prim + 1;
            AddPrim(gCurOt + 3, prim);
        }
    } else if (gGteFlag & ~0x1FFF) {
        tex = (u16 *)((u8 *)gTexInfo + f->tex);
        *(u32 *)&gNextRawFT4->uv0 = *(u32 *)tex;
        *(u32 *)&gNextRawFT4->uv1 = *(u32 *)(tex + 2);
        *(s16 *)&gNextRawFT4->uv2 = tex[4];
        *(s16 *)&gNextRawFT4->uv3 = tex[5];
        drawQuadClamped(f);
    }
}

void drawQuadFront2(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy1, &gNextRawFT4->xy0, &gNextRawFT4->xy2, &gNextRawFT4->xy3, &gGteP, &gOtz, &gGteFlag) > 0) {
        prim = gNextRawFT4;
        tex = (u16 *)((u8 *)gTexInfo + f->tex);
        *(u32 *)&prim->uv0 = *(u32 *)tex;
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[5];
        if (gGteFlag & ~0x1FFF) {
            drawQuadClamped(f);
        } else if (gOtz > 0x40) {
            gNextRawFT4 = prim + 1;
            AddPrim(gCurOt + ((gOtz - 0x40) >> 3), prim);
        } else {
            gNextRawFT4 = prim + 1;
            AddPrim(gCurOt + 3, prim);
        }
    } else if (gGteFlag & ~0x1FFF) {
        RotTransPers4(f->v[0], f->v[1], f->v[2], f->v[3], &gNextRawFT4->xy2, &gNextRawFT4->xy3, &gNextRawFT4->xy1, &gNextRawFT4->xy0, &gGteP, &gGteFlag);
        tex = (u16 *)((u8 *)gTexInfo + f->tex);
        *(u32 *)&gNextRawFT4->uv0 = *(u32 *)tex;
        *(u32 *)&gNextRawFT4->uv1 = *(u32 *)(tex + 2);
        *(s16 *)&gNextRawFT4->uv2 = tex[4];
        *(s16 *)&gNextRawFT4->uv3 = tex[5];
        drawQuadClamped(f);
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

void drawSplitQuadSemiFront(Unk80030328_Face *f) {
    PackedFT4 *prim;
    PackedFT4 *base = gNextRawFT4;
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

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gOtz, &gGteFlag) > 0) {
        if (gGteFlag & ~0x1FFF) {
            return;
        }
    } else {
        if (!(gGteFlag & ~0x1FFF)) {
            return;
        }
        RotTrans(f->v[0], &v0, &gGteFlag);
        RotTrans(f->v[1], &v1, &gGteFlag);
        RotTrans(f->v[2], &v2, &gGteFlag);
        RotTrans(f->v[3], &v3, &gGteFlag);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        projectClamped(&gNextRawFT4->xy0, &v3);
        projectClamped(&gNextRawFT4->xy1, &v2);
        projectClamped(&gNextRawFT4->xy3, &v1);
        projectClamped(&gNextRawFT4->xy2, &v0);
        if (func_800857A8(gNextRawFT4->xy0, gNextRawFT4->xy1, gNextRawFT4->xy2) <= 0) {
            return;
        }
    }
    if (gOtz > 0x2000) {
        return;
    }
    tex = (u16 *)((u8 *)gTexInfo + f->tex);
    prim = gNextRawFT4;
    *(u32 *)&prim->uv0 = *(u32 *)tex;
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[5];
    if (gOtz > 0x40) {
        gNextRawFT4 = prim + 1;
        AddPrim(gCurOt + ((gOtz - 0x40) >> 3), prim);
    } else {
        gNextRawFT4 = prim + 1;
        AddPrim(gCurOt + 3, prim);
    }
    tw = gNextPrim;
    SetTexWindow(tw, &D_800B5794);
    if (gOtz > 0x40) {
        AddPrim(gCurOt + ((gOtz - 0x40) >> 3), tw++);
    } else {
        AddPrim(gCurOt + 3, tw++);
    }
    ft = (POLY_FT4 *)tw;
    *(s32 *)&ft->x0 = base->xy2;
    *(s32 *)&ft->x1 = base->xy0;
    *(s32 *)&ft->x2 = base->xy3;
    *(s32 *)&ft->x3 = base->xy1;
    *(u32 *)&ft->u0 = *(u32 *)&gTexInfo[632].u0;
    *(u32 *)&ft->u1 = *(u32 *)&gTexInfo[632].u1c;
    *(u16 *)&ft->u2 = *(u16 *)&gTexInfo[632].u2;
    *(u16 *)&ft->u3 = *(u16 *)&gTexInfo[632].u3;
    PushMatrix();
    SetRotMatrix(&gScreenModelMatrix);
    SetTransMatrix(&gScreenModelMatrix);
    RotTrans(f->v[0], &gTempVec2, &gGteFlag);
    u = ((gTempVec2.vx >> 3) & ~0x3F) - 0x80;
    v = ((gTempVec2.vz >> 3) & ~0x3F) - 0x80;
    ft->u0 = (gTempVec2.vx >> 3) - u;
    ft->v0 = (gTempVec2.vz >> 3) - v;
    RotTrans(f->v[3], &gTempVec2, &gGteFlag);
    ft->u1 = (gTempVec2.vx >> 3) - u;
    ft->v1 = (gTempVec2.vz >> 3) - v;
    RotTrans(f->v[2], &gTempVec2, &gGteFlag);
    ft->u3 = (gTempVec2.vx >> 3) - u;
    ft->v3 = (gTempVec2.vz >> 3) - v;
    RotTrans(f->v[1], &gTempVec2, &gGteFlag);
    ft->u2 = (gTempVec2.vx >> 3) - u;
    ft->v2 = (gTempVec2.vz >> 3) - v;
    SetPolyFT4(ft);
    SetShadeTex(ft, 0);
    ft->r0 = 0x40;
    ft->g0 = 0x40;
    ft->b0 = 0x40;
    SetSemiTrans(ft, 1);
    if (gOtz > 0x40) {
        AddPrim(gCurOt + ((gOtz - 0x40) >> 3), ft++);
    } else {
        AddPrim(gCurOt + 3, ft++);
    }
    PopMatrix();
    tw = (Unk800387C8_Twin *)ft;
    SetTexWindow(tw, &D_800B579C);
    if (gOtz > 0x40) {
        AddPrim(gCurOt + ((gOtz - 0x40) >> 3), tw++);
    } else {
        AddPrim(gCurOt + 3, tw++);
    }
    f4 = (POLY_F4 *)tw;
    SetPolyF4(f4);
    f4->r0 = gSkyMidColor[0];
    f4->g0 = gSkyMidColor[1];
    f4->b0 = gSkyMidColor[2];
    *(s32 *)&f4->x0 = base->xy0;
    *(s32 *)&f4->x1 = base->xy1;
    *(s32 *)&f4->x2 = base->xy2;
    *(s32 *)&f4->x3 = base->xy3;
    if (gOtz > 0x40) {
        AddPrim(gCurOt + ((gOtz - 0x40) >> 3), f4++);
    } else {
        AddPrim(gCurOt + 3, f4++);
    }
    gNextPrim = f4;
}

INCLUDE_SDATA("asm/dh3/nonmatchings/gfx/draw", D_800B5794);

INCLUDE_SDATA("asm/dh3/nonmatchings/gfx/draw", D_800B579C);

INCLUDE_SDATA("asm/dh3/nonmatchings/gfx/draw", D_800B57A4);

INCLUDE_SDATA("asm/dh3/nonmatchings/gfx/draw", gTileQuadTex);

INCLUDE_SDATA("asm/dh3/nonmatchings/gfx/draw", gTileQuadX);

INCLUDE_SDATA("asm/dh3/nonmatchings/gfx/draw", gTileQuadY);

extern void ReadSZfifo3(s32 *sz0, s32 *sz1, s32 *sz2);
extern void drawTriClamped(Unk80030328_Face *f, PackedFT3 *prim);

void drawTriTwoSidedFront(Unk80030328_Face *f) {
    PackedFT3 *prim = gNextPrim;
    u16 *tex;

    gOtz = RotTransPers3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &gGteP, &gGteFlag);
    if (gGteFlag & ~0x1FFF) {
        drawTriClamped(f, prim);
        return;
    }
    ReadSZfifo3(&gSz0, &gSz1, &gSz2);
    gOtz = (gSz0 + gSz1 + gSz2) / 12;
    tex = (u16 *)((u8 *)gTexInfo + f->tex);
    *(u32 *)&prim->uv0 = *(u32 *)tex;
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    prim->uv2 = tex[4];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    if (gOtz > 0x40) {
        AddPrim(gCurOt + ((gOtz - 0x40) >> 3), prim++);
    } else {
        AddPrim(gCurOt + 3, prim++);
    }
    gNextPrim = prim;
}

void drawTriFront(Unk80030328_Face *f) {
    PackedFT3 *prim = gNextPrim;
    u16 *tex;

    if (RotNclip3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &gGteP, &gOtz, &gGteFlag) > 0) {
        if (gGteFlag & ~0x1FFF) {
            drawTriClamped(f, prim);
            return;
        }
        ReadSZfifo3(&gSz0, &gSz1, &gSz2);
        gOtz = (gSz0 + gSz1 + gSz2) / 12;
        tex = (u16 *)((u8 *)gTexInfo + f->tex);
        *(u32 *)&prim->uv0 = *(u32 *)tex;
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        if (gOtz > 0x40) {
            AddPrim(gCurOt + ((gOtz - 0x40) >> 3), prim++);
        } else {
            AddPrim(gCurOt + 3, prim++);
        }
        gNextPrim = prim;
    }
}

void skipModelFace(void) {
}

void drawUprightModelQuad();

void func_800391D4(void) {
    drawUprightModelQuad();
}

extern s16 gUprightDy;
extern s16 gUprightDx;
extern s16 D_800B6444;
extern s16 gUprightAxesSet;
extern u16 D_80092238[];

typedef struct {
    SVECTOR *v[3];
} Unk800391F4;

void drawUprightModelQuad(Unk800391F4 *f) {
    POLY_FT4 *prim;
    u16 *tex;
    s32 dx;
    s32 dy;
    s32 len;
    s32 scale;
    s32 a;
    s32 b;

    if (gDrawView == 7) {
        return;
    }
    gOtz = RotTransPers(f->v[0], (s32 *)&gNextRawFT4->xy0, &gGteP, &gGteFlag);
    gSz0 = gOtz * 4;
    if (gGteFlag & ~0x1FFF) {
        return;
    }
    if (gSz0 < 0x40) {
        return;
    }
    if (gSz0 > 0x1770) {
        return;
    }
    if (gUprightAxesSet == 0) {
        if (gSz0 > 0x1000) {
            gUprightAxesSet = -1;
            gSz0 = RotTransPers(&gZeroVec, (s32 *)&gNextRawFT4->xy1, &gGteP, &gGteFlag) * 4;
        }
        PushMatrix();
        SetRotMatrix(&gModelMatrix);
        RotTrans(f->v[1], &gTempVec2, &gGteFlag);
        RotTrans(f->v[2], &gTempPos3, &gGteFlag);
        PopMatrix();
        dx = gTempVec2.vx - gTempPos3.vx;
        dy = gTempVec2.vy - gTempPos3.vy;
        len = SquareRoot0(dx * dx + dy * dy);
        if (len == 0) {
            return;
        }
        scale = (u16)f->v[0]->pad / gSz0;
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
        if (gTempVec2.vz - gTempPos3.vz > 0) {
            gUprightDy = -b - a;
            gUprightDx = b - a;
        } else {
            gUprightDy = b + a;
            gUprightDx = a - b;
        }
        if (gOptions->bigSprites != 0) {
            gUprightDx <<= 2;
            gUprightDy <<= 2;
        }
    }
    prim = (POLY_FT4 *)gNextRawFT4;
    prim->x1 = prim->x0 + gUprightDx;
    prim->y1 = prim->y0 + gUprightDy;
    prim->x2 = prim->x0 - gUprightDx;
    prim->y2 = prim->y0 - gUprightDy;
    prim->x3 = prim->x0 + gUprightDy;
    prim->y3 = prim->y0 - gUprightDx;
    prim->x0 -= gUprightDy;
    prim->y0 += gUprightDx;
    tex = (u16 *)((u8 *)gTexInfo + D_800B6444);
    *(u32 *)&prim->u0 = *(u32 *)tex;
    *(u32 *)&prim->u1 = *(u32 *)(tex + 2);
    *(u16 *)&prim->u2 = tex[4];
    *(u16 *)&prim->u3 = tex[5];
    gOtz += 0x40;
    if (gOtz > 0x40) {
        gNextRawFT4 = (PackedFT4 *)(prim + 1);
        AddPrim(gCurOt + ((gOtz - 0x40) >> 3), prim);
    } else {
        gNextRawFT4 = (PackedFT4 *)(prim + 1);
        AddPrim(gCurOt + 3, prim);
    }
}

extern s16 gTileQuadTex[];
extern u16 gTileQuadX[];
extern u16 gTileQuadY[];

void drawFourTilesSemi(s32 size, s32 x, s32 y, s32 col) {
    POLY_FT4 *prim = gNextPrim;
    Unk8018CDD4 *tex;
    s16 i = 1;
    s16 j;

    do {
        j = 3;
        do {
            prim->x2 = prim->x0 = x + size * gTileQuadX[j];
            prim->y1 = prim->y0 = y + size * gTileQuadY[j];
            prim->x3 = prim->x1 = x + size + size * gTileQuadX[j];
            prim->y3 = prim->y2 = y + size + size * gTileQuadY[j];
            if (i != 0) {
                tex = &gTexInfo[gTileQuadTex[j]];
                *(u32 *)&prim->u0 = *(u32 *)&tex->u0;
                *(u32 *)&prim->u1 = *(u32 *)&tex->u1c;
                *(u16 *)&prim->u2 = *(u16 *)&tex->u2;
                *(u16 *)&prim->u3 = *(u16 *)&tex->u3;
                prim->r0 = col;
                prim->g0 = col;
                prim->b0 = col;
            } else {
                tex = &gTexInfo[gTileQuadTex[j]];
                *(u32 *)&prim->u0 = *(u32 *)&tex->u0;
                *(u32 *)&prim->u1 = *(u32 *)&tex->u1b;
                *(u16 *)&prim->u2 = *(u16 *)&tex->u2;
                *(u16 *)&prim->u3 = *(u16 *)&tex->u3;
                prim->clut = gTexInfo[gTileQuadTex[j]].clut2;
                prim->r0 = col;
                prim->g0 = col;
                prim->b0 = col;
            }
            SetPolyFT4(prim);
            SetShadeTex(prim, 0);
            SetSemiTrans(prim, 1);
            AddPrim(gCurOt + 2, prim++);
        } while (j--);
    } while (i--);
    gNextPrim = prim;
}

extern s16 gTileQuadTex[];
extern u16 gTileQuadX[];
extern u16 gTileQuadY[];

void drawFourTiles(size, x, y)
u16 size;
s16 x;
s16 y;
{
    s16 i = 3;
    POLY_FT4 *p;
    u16 *tex;

    do {
        p = (POLY_FT4 *)gNextRawFT4;
        p->x2 = p->x0 = x + size * gTileQuadX[i];
        p->y1 = p->y0 = y + size * gTileQuadY[i];
        p->x3 = p->x1 = x + size + size * gTileQuadX[i];
        p->y3 = p->y2 = y + size + size * gTileQuadY[i];
        tex = (u16 *)&gTexInfo[gTileQuadTex[i]];
        *(u32 *)&p->u0 = *(u32 *)tex;
        *(u32 *)&p->u1 = *(u32 *)(tex + 8);
        *(u16 *)&p->u2 = tex[4];
        *(u16 *)&p->u3 = tex[5];
        gNextRawFT4 = (PackedFT4 *)(p + 1);
        AddPrim(gCurOt + 2, p);
    } while (i--);
}

extern s16 D_800923A8[];

typedef struct {
    SVECTOR v[4];
    u16 dialSeconds;
    u16 dialMinutes;
    u8 pad24[8];
    u16 dialSize;
    s16 dialX;
    s16 dialY;
    s16 drawn;
    u8 pad34[0xBE];
    s16 zoom;
    s16 unkF4;
    u16 needleAngle;
} Unk80039A78;

void drawFourTilesSemi(s32 size, s32 x, s32 y, s32 col);
void drawFourTiles();

s32 drawBombTimer(s16 ang, s16 alpha) {
    Unk80039A78 *p = (Unk80039A78 *)gCurTask->vals;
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

    if (gDrawView == 7 || (u8 *)gNextPrim - gPrimStart > 0xD66FU) {
        return 0;
    }
    p->drawn = 1;
    x = lerp12(p->dialSize, 0x1E0, p->zoom);
    y = lerp12(p->dialX, 0xA0, p->zoom);
    z = lerp12(p->dialY, 0x15C, p->zoom);
    prim = gNextPrim;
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
    t.vx = y - gScreenCenterX;
    t.vy = z - (gScreenCenterY + gScreenOffsetY);
    t.vz = 0x100;
    TransMatrix(&gTempMatrix, &t);
    c = lerp12(0x80, alpha, p->zoom);
    r.vx = 0;
    r.vy = 0;
    r.vz = (ang << 12) / (p->dialSeconds * p->dialMinutes);
    r.vz = r.vz / p->dialMinutes;
    r.vz = r.vz * p->dialMinutes;
    RotMatrix(&r, &gTempMatrix);
    SetRotMatrix(&gTempMatrix);
    SetTransMatrix(&gTempMatrix);
    RotTransPers4(&p->v[0], &p->v[1], &p->v[2], &p->v[3], (s32 *)&prim->x0, (s32 *)&prim->x1, (s32 *)&prim->x3, (s32 *)&prim->x2, &gGteP, &gGteFlag);
    SetPolyFT4(prim);
    if (p->zoom != 0 && D_800923A8[gLoadedLevel] != 0) {
        *(u32 *)&prim->u0 = *(u32 *)&gTexInfo[583].u0;
        *(u32 *)&prim->u1 = *(u32 *)&gTexInfo[583].u1;
        *(u16 *)&prim->u2 = *(u16 *)&gTexInfo[583].u2;
        *(u16 *)&prim->u3 = *(u16 *)&gTexInfo[583].u3;
    } else {
        *(u32 *)&prim->u0 = *(u32 *)&gTexInfo[583].u0;
        *(u32 *)&prim->u1 = *(u32 *)&gTexInfo[583].u1b;
        *(u16 *)&prim->u2 = *(u16 *)&gTexInfo[583].u2;
        *(u16 *)&prim->u3 = *(u16 *)&gTexInfo[583].u3;
    }
    SetShadeTex(prim, 0);
    SetSemiTrans(prim, 1);
    prim->r0 = c;
    prim->g0 = c;
    prim->b0 = c;
    AddPrim(gCurOt + 2, prim++);
    p->v[0].vx = -x >> 7;
    p->v[1].vx = x >> 7;
    p->v[2].vx = x >> 7;
    p->v[3].vx = -x >> 7;
    r.vx = 0;
    r.vy = 0;
    a = (ang % p->dialSeconds << 12) / p->dialSeconds;
    d = ((p->needleAngle - a) << 20) >> 22;
    p->needleAngle = (a - d) & 0xFFF;
    if (p->zoom != 0x1000) {
        p->needleAngle = a;
        p->unkF4 = 0;
    }
    r.vz = p->needleAngle;
    RotMatrix(&r, &gTempMatrix);
    SetRotMatrix(&gTempMatrix);
    SetTransMatrix(&gTempMatrix);
    RotTransPers4(&p->v[0], &p->v[1], &p->v[2], &p->v[3], (s32 *)&prim->x0, (s32 *)&prim->x1, (s32 *)&prim->x3, (s32 *)&prim->x2, &gGteP, &gGteFlag);
    SetPolyFT4(prim);
    if (p->zoom != 0 && D_800923A8[gLoadedLevel] != 0) {
        *(u32 *)&prim->u0 = *(u32 *)&gTexInfo[583].u0;
        *(u32 *)&prim->u1 = *(u32 *)&gTexInfo[583].u1;
        *(u16 *)&prim->u2 = *(u16 *)&gTexInfo[583].u2;
        *(u16 *)&prim->u3 = *(u16 *)&gTexInfo[583].u3;
    } else {
        *(u32 *)&prim->u0 = *(u32 *)&gTexInfo[583].u0;
        *(u32 *)&prim->u1 = *(u32 *)&gTexInfo[583].u1b;
        *(u16 *)&prim->u2 = *(u16 *)&gTexInfo[583].u2;
        *(u16 *)&prim->u3 = *(u16 *)&gTexInfo[583].u3;
    }
    SetShadeTex(prim, 0);
    SetSemiTrans(prim, 1);
    prim->r0 = c;
    prim->g0 = c;
    prim->b0 = c;
    AddPrim(gCurOt + 2, prim++);
    gNextPrim = prim;
    y -= x;
    z -= x;
    c = lerp12(0x80, -0x40, p->zoom);
    if (c < 0) {
        c = 0;
    }
    if (p->zoom == 0) {
        drawFourTiles(x, y, z);
    } else if (p->zoom != 0x1000) {
        drawFourTilesSemi(x, y, z, c);
    }
    return -(ang == 0);
}
