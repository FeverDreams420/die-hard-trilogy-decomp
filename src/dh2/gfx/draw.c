#include "common.h"
#include "packed_prim.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "dh2/dh2.h"
#include "dh2/psyq.h"
#include "dh2/texture.h"
#include "dh2/game_types.h"
#include "dh2/game.h"
#include "dh2/engine/system.h"
#include "dh2/game_3DE84.h"
#include "dh2/gfx/draw.h"

extern s16 gTexAnimOffsets[];
extern s16 gTexAnimOffset;
extern s16 gScrollOffset;
extern u8 gDepthClutTable[];

Unk8002B728_Face *drawQuads(u8 n, Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    while (n--) {
        if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gOtz, &gGteFlag) > 0) {
            prim = gNextRawFT4;
            tex = (u16 *)((u8 *)gTexInfo + f->tex);
            prim->uv0 = tex[0];
            *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
            *(s16 *)&prim->uv2 = tex[4];
            *(s16 *)&prim->uv3 = tex[6];
            gNextRawFT4 = prim + 1;
            prim->clut = tex[(f->clut >> 8) + 22];
            AddPrim(gCurOt + (gOtz >> 3), prim);
        }
        f++;
    }
    return f;
}

Unk8002B728_Face *drawFlippedQuads(u8 n, Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    while (n--) {
        if (RotNclip4(f->v[0], f->v[1], f->v[2], f->v[3], &gNextRawFT4->xy2, &gNextRawFT4->xy3, &gNextRawFT4->xy1, &gNextRawFT4->xy0, &gGteP, &gOtz, &gGteFlag) > 0) {
            prim = gNextRawFT4;
            tex = (u16 *)((u8 *)gTexInfo + f->tex);
            prim->uv0 = tex[0];
            *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
            *(s16 *)&prim->uv2 = tex[4];
            *(s16 *)&prim->uv3 = tex[6];
            gNextRawFT4 = prim + 1;
            prim->clut = tex[(f->clut >> 8) + 22];
            AddPrim(gCurOt + (gOtz >> 3), prim);
        }
        f++;
    }
    return f;
}

Unk8002B728_Face *drawQuadsTwoSidedBack(u8 n, Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    while (n--) {
        gOtz = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gGteFlag);
        prim = gNextRawFT4;
        tex = (u16 *)((u8 *)gTexInfo + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[6];
        gNextRawFT4 = prim + 1;
        prim->clut = tex[(f->clut >> 8) + 22];
        AddPrim(gCurOt + ((gOtz + 0x200) >> 3), prim);
        f++;
    }
    return f;
}

void drawQuad(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gOtz, &gGteFlag) > 0) {
        prim = gNextRawFT4;
        tex = (u16 *)((u8 *)gTexInfo + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[6];
        gNextRawFT4 = prim + 1;
        prim->clut = tex[(f->clut >> 8) + 22];
        AddPrim(gCurOt + (gOtz >> 3), prim);
    }
}

extern s32 gSz0;
extern s32 gSz1;
extern s32 gSz2;

extern void ReadSZfifo3(s32 *sz0, s32 *sz1, s32 *sz2);

void drawTri(Unk8002B728_Face *f) {
    PackedFT3 *prim = gNextPrim;
    PackedFT3 *start = prim;
    u16 *tex;

    if ((u8 *)prim - gPrimStart > 0xD7DF) {
        return;
    }
    if (RotNclip3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &gGteP, &gOtz, &gGteFlag) > 0) {
        ReadSZfifo3(&gSz0, &gSz1, &gSz2);
        tex = (u16 *)((u8 *)gTexInfo + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->clut = tex[(f->clut >> 8) + 22];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        if (gSz1 < gSz0) {
            gSz0 = gSz1;
        }
        if (gSz2 < gSz0) {
            gSz0 = gSz2;
        }
        gOtz = (gSz0 >> 2) - 0x80;
        if (gOtz > 0) {
            prim++;
            AddPrim(gCurOt + (gOtz >> 3), start);
            gNextPrim = prim;
        }
    }
}

void drawFlippedTri(Unk8002B728_Face *f) {
    PackedFT3 *prim = gNextPrim;
    PackedFT3 *start = prim;
    u16 *tex;

    if ((u8 *)prim - gPrimStart > 0xD7DF) {
        return;
    }
    if (RotNclip3(f->v[0], f->v[1], f->v[2], &prim->xy0, &prim->xy1, &prim->xy2, &gGteP, &gOtz, &gGteFlag) > 0 && !(gGteFlag & ~0x1FFF)) {
        ReadSZfifo3(&gSz0, &gSz1, &gSz2);
        tex = (u16 *)((u8 *)gTexInfo + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->clut = tex[(f->clut >> 8) + 22];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        if (gSz1 < gSz0) {
            gSz0 = gSz1;
        }
        if (gSz2 < gSz0) {
            gSz0 = gSz2;
        }
        gOtz = (gSz0 >> 2) - 0x80;
        if (gOtz >= 0x80 && gOtz < 0x1771) {
            prim++;
            AddPrim(gCurOt + (gOtz >> 3), start);
            gNextPrim = prim;
        }
    }
}

extern s32 gSz3;

extern void ReadSZfifo4(s32 *sz0, s32 *sz1, s32 *sz2, s32 *sz3);

void drawQuad2(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gOtz, &gGteFlag) > 0) {
        ReadSZfifo4(&gSz0, &gSz1, &gSz2, &gSz3);
        prim = gNextRawFT4;
        tex = (u16 *)((u8 *)gTexInfo + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[6];
        prim->clut = tex[(f->clut >> 8) + 22];
        if (gSz1 < gSz0) {
            gSz0 = gSz1;
        }
        if (gSz2 < gSz0) {
            gSz0 = gSz2;
        }
        if (gSz3 < gSz0) {
            gSz0 = gSz3;
        }
        gOtz = (gSz0 >> 2) - 0x80;
        if (gOtz > 0) {
            gNextRawFT4 = prim + 1;
            AddPrim(gCurOt + (gOtz >> 3), prim);
        }
    }
}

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

void drawGlintQuad(Unk8002B728_Face *f) {
    u32 pos = (u16)f->v[0]->vx + (u16)f->v[0]->vz;
    s16 phase = (gFrameCount >> 3) & 7;
    POLY_FT4 *prim = gNextPrim;
    POLY_FT4 *start = prim;
    s32 cell;
    s16 c;
    s16 cx;
    s16 cy;
    s16 w;
    POLY_FT4 *q;
    u16 *tex;
    Unk8015EB78 *e;

    if ((u8 *)prim - gPrimStart > 0xD75F) {
        return;
    }
    cell = (pos >> 10) & 7;
    c = 0x81 - ((gFrameCount & 7) << 4);
    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gOtz, &gGteFlag) > 0 && !(gGteFlag & ~0x1FFF) && gOtz >= 0x80 && gOtz <= 6000) {
        q = (POLY_FT4 *)gNextRawFT4;
        e = gTexInfo;
        tex = (u16 *)(f->tex + (s32)e);
        *(u16 *)&q->u0 = tex[0];
        *(u32 *)&q->u1 = *(u32 *)(tex + 18);
        *(u16 *)&q->u2 = tex[4];
        *(u16 *)&q->u3 = tex[6];
        q->clut = tex[gDepthClutTable[(gOtz >> 7) + (f->clut & 0x700)]];
        cx = (q->x0 + q->x1 + q->x2 + q->x3) >> 2;
        cy = (q->y0 + q->y1 + q->y2 + q->y3) >> 2;
        AddPrim(gCurOt + (gOtz >> 3), gNextRawFT4++);
        if (phase == cell) {
            w = gProjDist * 128 / gOtz;
            if (w < 2) {
                w = 2;
            }
            prim->x0 = prim->x2 = cx - w;
            prim->x1 = prim->x3 = w + cx;
            prim->y0 = prim->y1 = cy - w;
            prim->y2 = prim->y3 = w + cy;
            tex = (u16 *)&gTexInfo[68];
            *(u32 *)&prim->u0 = *(u32 *)&tex[0];
            *(u32 *)&prim->u1 = *(u32 *)(tex + 18);
            *(u16 *)&prim->u2 = tex[4];
            *(u16 *)&prim->u3 = tex[6];
            SetPolyFT4(prim);
            SetSemiTrans(prim, 1);
            SetShadeTex(prim, 0);
            prim->r0 = c;
            prim->g0 = c;
            prim->b0 = c;
            gOtz -= 0x100;
            prim++;
            if (gOtz > 8) {
                AddPrim(gCurOt + (gOtz >> 3), start);
                gNextPrim = prim;
            }
        }
    }
}

void drawMirrorQuad(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gOtz, &gGteFlag) > 0 && !(gGteFlag & ~0x1FFF) && gOtz >= 0x80 && gOtz < 0x1771) {
        prim = gNextRawFT4;
        tex = (u16 *)((u8 *)gTexInfo + f->tex);
        prim->uv1 = tex[0];
        prim->uv0 = tex[2];
        *(s16 *)&prim->uv3 = tex[4];
        *(s16 *)&prim->uv2 = tex[6];
        prim->tpage = tex[3];
        gNextRawFT4 = prim + 1;
        prim->clut = tex[(f->clut >> 8) + 22];
        AddPrim(gCurOt + (gOtz >> 3), prim);
    }
}

void drawMirrorFlippedQuad(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    if (RotNclip4(f->v[0], f->v[1], f->v[2], f->v[3], &gNextRawFT4->xy2, &gNextRawFT4->xy3, &gNextRawFT4->xy1, &gNextRawFT4->xy0, &gGteP, &gOtz, &gGteFlag) > 0) {
        prim = gNextRawFT4;
        tex = (u16 *)((u8 *)gTexInfo + f->tex);
        prim->uv1 = tex[0];
        prim->uv0 = tex[2];
        *(s16 *)&prim->uv3 = tex[4];
        *(s16 *)&prim->uv2 = tex[6];
        prim->tpage = tex[3];
        gNextRawFT4 = prim + 1;
        prim->clut = tex[(f->clut >> 8) + 22];
        AddPrim(gCurOt + (gOtz >> 3), prim);
    }
}

void drawQuadTwoSided(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    gOtz = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gGteFlag);
    prim = gNextRawFT4;
    tex = (u16 *)((u8 *)gTexInfo + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[6];
    gNextRawFT4 = prim + 1;
    prim->clut = tex[(f->clut >> 8) + 22];
    AddPrim(gCurOt + (gOtz >> 3), prim);
}

void drawQuadSemiTwoSided(Unk8002B728_Face *f) {
    PackedFT4 *prim = gNextPrim;
    u16 *tex;

    if ((u8 *)prim - gPrimStart > 0xD75F) {
        return;
    }
    RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &gGteP, &gGteFlag);
    if (!(gGteFlag & ~0x1FFF)) {
        ReadSZfifo4(&gSz0, &gSz1, &gSz2, &gSz3);
        tex = (u16 *)((u8 *)gTexInfo + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->uv3 = tex[6];
        prim->clut = tex[(f->clut >> 8) + 22];
        SetPolyFT4(prim);
        SetShadeTex(prim, 1);
        SetSemiTrans(prim, 1);
        if (NormalClip(prim->xy0, prim->xy1, prim->xy3) < 0) {
            if (gSz1 > gSz0) {
                gSz0 = gSz1;
            }
            if (gSz2 > gSz0) {
                gSz0 = gSz2;
            }
            if (gSz3 > gSz0) {
                gSz0 = gSz3;
            }
            gOtz = (gSz0 >> 2) + 0x40;
        } else {
            if (gSz1 < gSz0) {
                gSz0 = gSz1;
            }
            if (gSz2 < gSz0) {
                gSz0 = gSz2;
            }
            if (gSz3 < gSz0) {
                gSz0 = gSz3;
            }
            gOtz = gSz0 >> 2;
        }
        if (gOtz > 0 && gOtz < 0x1771) {
            AddPrim(gCurOt + (gOtz >> 3), prim++);
            gNextPrim = prim;
        }
    }
}

void drawQuadSemiTwoSided2(Unk8002B728_Face *f) {
    PackedFT4 *prim = gNextPrim;
    PackedFT4 *start = prim;
    u16 *tex;

    if ((u8 *)prim - gPrimStart > 0xD75F) {
        return;
    }
    RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &gGteP, &gGteFlag);
    if (!(gGteFlag & ~0x1FFF)) {
        ReadSZfifo4(&gSz0, &gSz1, &gSz2, &gSz3);
        tex = (u16 *)((u8 *)gTexInfo + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->uv3 = tex[6];
        prim->clut = tex[(f->clut >> 8) + 22];
        SetPolyFT4(prim);
        SetShadeTex(prim, 1);
        SetSemiTrans(prim, 1);
        if (gSz1 < gSz0) {
            gSz0 = gSz1;
        }
        if (gSz2 < gSz0) {
            gSz0 = gSz2;
        }
        if (gSz3 < gSz0) {
            gSz0 = gSz3;
        }
        gOtz = gSz0 >> 2;
        if (gOtz > 0 && gOtz < 0x1771) {
            prim++;
            AddPrim(gCurOt + (gOtz >> 3), start);
            gNextPrim = prim;
        }
    }
}

extern void SetPolyGT4(void *p);

void drawPulsingQuad(Unk8002B728_Face *f) {
    POLY_GT4 *prim = (POLY_GT4 *)gNextPrim;
    u16 *tex;
    s16 c;

    if ((u8 *)prim - gPrimStart > 0xD7D7) {
        if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &prim->x0, &prim->x1, &prim->x3, &prim->x2, &gGteP, &gOtz, &gGteFlag) > 0 && !(gGteFlag & ~0x1FFF) && gOtz >= 0x80 && gOtz <= 6000) {
            tex = (u16 *)((u8 *)gTexInfo + f->tex);
            *(u16 *)&prim->u0 = tex[0];
            *(u32 *)&prim->u1 = *(u32 *)(tex + 2);
            *(u16 *)&prim->u2 = tex[4];
            *(u16 *)&prim->u3 = tex[6];
            prim->clut = tex[(f->clut >> 8) + 22];
            SetPolyGT4(prim);
            c = f->v[0]->pad;
            if (c < 0x80) {
                prim->r2 = (gSinTable[(gFrameCount << 6) & 0xFFF] >> 7) + 0x40;
                prim->g2 = c;
                prim->b2 = c;
            } else {
                prim->r2 = c;
                prim->g2 = c;
                prim->b2 = c;
            }
            c = f->v[1]->pad;
            if (c < 0x80) {
                prim->r3 = (gSinTable[(gFrameCount << 5) & 0xFFF] >> 7) + 0x40;
                prim->g3 = c;
                prim->b3 = c;
            } else {
                prim->r3 = c;
                prim->g3 = c;
                prim->b3 = c;
            }
            c = f->v[2]->pad;
            if (c < 0x80) {
                prim->r1 = (gSinTable[(gFrameCount << 4) & 0xFFF] >> 7) + 0x40;
                prim->g1 = c;
                prim->b1 = c;
            } else {
                prim->r1 = c;
                prim->g1 = c;
                prim->b1 = c;
            }
            c = f->v[3]->pad;
            if (c < 0x80) {
                prim->r0 = (gSinTable[(gFrameCount << 3) & 0xFFF] >> 7) + 0x40;
                prim->g0 = c;
                prim->b0 = c;
            } else {
                prim->r0 = c;
                prim->g0 = c;
                prim->b0 = c;
            }
            AddPrim(gCurOt + (gOtz >> 3), prim++);
            gNextPrim = (PackedFT4 *)prim;
        }
    }
}

void drawQuadTwoSidedBack(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gGteFlag);
    prim = gNextRawFT4;
    tex = (u16 *)((u8 *)gTexInfo + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[6];
    prim->clut = tex[(f->clut >> 8) + 22];
    gNextRawFT4 = prim + 1;
    AddPrim(gCurOt + 0x300, prim);
}

void drawQuadBack(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gOtz, &gGteFlag) > 0) {
        prim = gNextRawFT4;
        tex = (u16 *)((u8 *)gTexInfo + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[6];
        prim->clut = tex[(f->clut >> 8) + 22];
        gNextRawFT4 = prim + 1;
        AddPrim(gCurOt + 0x300, prim);
    }
}

void drawTurnedQuadTwoSided(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    gOtz = RotTransPers4(f->v[2], f->v[3], f->v[0], f->v[1], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gGteFlag);
    prim = gNextRawFT4;
    tex = (u16 *)((u8 *)gTexInfo + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[6];
    gNextRawFT4 = prim + 1;
    prim->clut = tex[(f->clut >> 8) + 22];
    AddPrim(gCurOt + (gOtz >> 3), prim);
}

void drawQuadTwoSidedBack2(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    gOtz = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gGteFlag);
    prim = gNextRawFT4;
    tex = (u16 *)((u8 *)gTexInfo + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[6];
    gNextRawFT4 = prim + 1;
    prim->clut = tex[(f->clut >> 8) + 22];
    AddPrim(gCurOt + ((gOtz + 0x200) >> 3), prim);
}

void drawMirrorQuadTwoSidedBack(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    gOtz = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gGteFlag);
    prim = gNextRawFT4;
    tex = (u16 *)((u8 *)gTexInfo + f->tex);
    prim->uv1 = tex[0];
    prim->uv0 = tex[2];
    *(s16 *)&prim->uv3 = tex[4];
    *(s16 *)&prim->uv2 = tex[6];
    prim->tpage = tex[3];
    gNextRawFT4 = prim + 1;
    prim->clut = tex[(f->clut >> 8) + 22];
    AddPrim(gCurOt + ((gOtz + 0x200) >> 3), prim);
}

extern s16 gScrollOffset;

void drawScrollingQuad(Unk8002B728_Face *f) {
    POLY_FT4 *prim;
    u16 *tex;
    u8 v;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gOtz, &gGteFlag) > 0) {
        ReadSZfifo4(&gSz0, &gSz1, &gSz2, &gSz3);
        prim = (POLY_FT4 *)gNextRawFT4;
        tex = (u16 *)((u8 *)gTexInfo + f->tex);
        *(u16 *)&prim->u0 = tex[0];
        *(u32 *)&prim->u1 = *(u32 *)(tex + 18);
        *(u16 *)&prim->u2 = tex[4];
        *(u16 *)&prim->u3 = tex[6];
        prim->clut = tex[(f->clut >> 8) + 22];
        v = prim->v1 | gScrollOffset;
        prim->v1 = v;
        prim->v0 = v;
        prim->v3 = v + 0x1F;
        prim->v2 = v + 0x1F;
        if (gSz1 < gSz0) {
            gSz0 = gSz1;
        }
        if (gSz2 < gSz0) {
            gSz0 = gSz2;
        }
        if (gSz3 < gSz0) {
            gSz0 = gSz3;
        }
        gOtz = gSz0 >> 2;
        if (!(gGteFlag & ~0x1FFF) && gOtz > 0 && gOtz < 0x1771) {
            AddPrim(gCurOt + (gOtz >> 3), gNextRawFT4++);
        }
    }
}

void drawScrollingQuadFar(Unk8002B728_Face *f) {
    POLY_FT4 *prim;
    u16 *tex;
    u8 v;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gOtz, &gGteFlag) > 0) {
        ReadSZfifo4(&gSz0, &gSz1, &gSz2, &gSz3);
        prim = (POLY_FT4 *)gNextRawFT4;
        tex = (u16 *)((u8 *)gTexInfo + f->tex);
        *(u16 *)&prim->u0 = tex[0];
        *(u32 *)&prim->u1 = *(u32 *)(tex + 18);
        *(u16 *)&prim->u2 = tex[4];
        *(u16 *)&prim->u3 = tex[6];
        prim->clut = tex[(f->clut >> 8) + 22];
        v = prim->v1 | gScrollOffset;
        prim->v1 = v;
        prim->v0 = v;
        prim->v3 = v + 0x1F;
        prim->v2 = v + 0x1F;
        if (gSz1 > gSz0) {
            gSz0 = gSz1;
        }
        if (gSz2 > gSz0) {
            gSz0 = gSz2;
        }
        if (gSz3 > gSz0) {
            gSz0 = gSz3;
        }
        gOtz = (gSz0 >> 2) + 0x80;
        if (!(gGteFlag & ~0x1FFF) && gOtz > 0 && gOtz < 0x1771) {
            AddPrim(gCurOt + (gOtz >> 3), gNextRawFT4++);
        }
    }
}

void drawScrollingQuadBack(Unk8002B728_Face *f) {
    POLY_FT4 *prim;
    u16 *tex;
    u8 v;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gOtz, &gGteFlag) > 0) {
        ReadSZfifo4(&gSz0, &gSz1, &gSz2, &gSz3);
        prim = (POLY_FT4 *)gNextRawFT4;
        tex = (u16 *)((u8 *)gTexInfo + f->tex);
        *(u16 *)&prim->u0 = tex[0];
        *(u32 *)&prim->u1 = *(u32 *)(tex + 18);
        *(u16 *)&prim->u2 = tex[4];
        *(u16 *)&prim->u3 = tex[6];
        prim->clut = tex[(f->clut >> 8) + 22];
        v = prim->v1 | (0x1F - gScrollOffset);
        prim->v1 = v;
        prim->v0 = v;
        prim->v3 = v + 0x1F;
        prim->v2 = v + 0x1F;
        if (gSz1 < gSz0) {
            gSz0 = gSz1;
        }
        if (gSz2 < gSz0) {
            gSz0 = gSz2;
        }
        if (gSz3 < gSz0) {
            gSz0 = gSz3;
        }
        gOtz = gSz0 >> 2;
        if (!(gGteFlag & ~0x1FFF) && gOtz > 0 && gOtz < 0x1771) {
            AddPrim(gCurOt + (gOtz >> 3), gNextRawFT4++);
        }
    }
}

void drawQuadSemi(Unk8002B728_Face *f) {
    POLY_G4 *prim = gNextPrim;
    POLY_G4 *start = prim;
    u16 *tex;
    s16 c;
    s16 c2;
    s16 w;

    if ((u8 *)prim - gPrimStart > 0xD76F) {
        return;
    }
    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gOtz, &gGteFlag) > 0 && !(gGteFlag & ~0x1FFF) && gOtz >= 0x100 && gOtz <= 6000) {
        tex = (u16 *)((u8 *)gTexInfo + f->tex);
        gNextRawFT4->uv0 = tex[0];
        *(u32 *)&gNextRawFT4->uv1 = *(u32 *)(tex + 18);
        gNextRawFT4->uv2 = tex[4];
        gNextRawFT4->uv3 = tex[6];
        gNextRawFT4->clut = tex[(f->clut >> 8) + 22];
        c = randRange(0x20) + 0xBE;
        c2 = randRange(0x20) + 0x64;
        gTempPos.vx = (((POLY_FT4 *)gNextRawFT4)->x0 + ((POLY_FT4 *)gNextRawFT4)->x3) >> 1;
        gTempPos.vy = (((POLY_FT4 *)gNextRawFT4)->y0 + ((POLY_FT4 *)gNextRawFT4)->y3) >> 1;
        w = gProjDist * 48 / gOtz;
        gTempPos.vy += w;
        prim->x0 = gTempPos.vx - (w >> 1);
        prim->x1 = gTempPos.vx;
        prim->x2 = gTempPos.vx - (w << 1);
        prim->x3 = gTempPos.vx;
        prim->y0 = gTempPos.vy - w;
        prim->y1 = gTempPos.vy - w;
        prim->y2 = gTempPos.vy + (w << 2);
        prim->y3 = gTempPos.vy + (w << 2);
        SetPolyG4(prim);
        SetSemiTrans(prim, 1);
        prim->r0 = 0;
        prim->g0 = 0;
        prim->b0 = 0;
        prim->r1 = c;
        prim->g1 = c;
        prim->b1 = c2;
        prim->r2 = 0;
        prim->g2 = 0;
        prim->b2 = 0;
        prim->r3 = 0;
        prim->g3 = 0;
        prim->b3 = 0;
        prim++;
        AddPrim(gCurOt + (gOtz >> 3) - 32, start);
        prim->x0 = gTempPos.vx + (w >> 1);
        prim->x1 = gTempPos.vx;
        prim->x2 = gTempPos.vx + (w << 1);
        prim->x3 = gTempPos.vx;
        prim->y0 = gTempPos.vy - w;
        prim->y1 = gTempPos.vy - w;
        prim->y2 = gTempPos.vy + (w << 2);
        prim->y3 = gTempPos.vy + (w << 2);
        SetPolyG4(prim);
        SetSemiTrans(prim, 1);
        prim->r0 = 0;
        prim->g0 = 0;
        prim->b0 = 0;
        prim->r1 = c;
        prim->g1 = c;
        prim->b1 = c2;
        prim->r2 = 0;
        prim->g2 = 0;
        prim->b2 = 0;
        prim->r3 = 0;
        prim->g3 = 0;
        prim->b3 = 0;
        AddPrim(gCurOt + (gOtz >> 3) - 32, prim++);
        SetDrawMode((DR_MODE *)prim, 1, 1, gTexInfo[0].tpage1, 0);
        AddPrim(gCurOt + (gOtz >> 3) - 32, prim);
        gNextPrim = (u8 *)prim + sizeof(DR_MODE);
        AddPrim(gCurOt + (gOtz >> 3), gNextRawFT4++);
    }
}

void drawQuadSemi2(Unk8002B728_Face *f) {
    POLY_G4 *prim = gNextPrim;
    POLY_G4 *start = prim;
    u16 *tex;
    s16 c;
    s16 w;

    if ((u8 *)prim - gPrimStart > 0xD76F) {
        return;
    }
    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gOtz, &gGteFlag) > 0 && !(gGteFlag & ~0x1FFF) && gOtz >= 0x80 && gOtz <= 6000) {
        tex = (u16 *)((u8 *)gTexInfo + f->tex);
        gNextRawFT4->uv0 = tex[0];
        *(u32 *)&gNextRawFT4->uv1 = *(u32 *)(tex + 18);
        gNextRawFT4->uv2 = tex[4];
        gNextRawFT4->uv3 = tex[6];
        gNextRawFT4->clut = tex[(f->clut >> 8) + 22];
        c = randRange(8) + 0x28;
        randRange(8);
        gTempPos.vx = (((POLY_FT4 *)gNextRawFT4)->x0 + ((POLY_FT4 *)gNextRawFT4)->x3) >> 1;
        gTempPos.vy = (((POLY_FT4 *)gNextRawFT4)->y0 + ((POLY_FT4 *)gNextRawFT4)->y3) >> 1;
        AddPrim(gCurOt + (gOtz >> 3), gNextRawFT4++);
        w = gProjDist * 48 / gOtz;
        prim->x0 = gTempPos.vx - (w >> 1);
        prim->x1 = gTempPos.vx;
        prim->x2 = gTempPos.vx - (w << 2);
        prim->x3 = gTempPos.vx;
        prim->y0 = gTempPos.vy;
        prim->y1 = gTempPos.vy;
        prim->y2 = gTempPos.vy + w * 4;
        prim->y3 = gTempPos.vy + w * 4;
        SetPolyG4(prim);
        SetSemiTrans(prim, 1);
        prim->r0 = 0;
        prim->g0 = 0;
        prim->b0 = 0;
        prim->r1 = c;
        prim->g1 = c;
        prim->b1 = c;
        prim->r2 = 0;
        prim->g2 = 0;
        prim->b2 = 0;
        prim->r3 = 0;
        prim->g3 = 0;
        prim->b3 = 0;
        prim++;
        AddPrim(gCurOt + (gOtz >> 3) - 8, start);
        prim->x0 = gTempPos.vx + (w >> 1);
        prim->x1 = gTempPos.vx;
        prim->x2 = gTempPos.vx + (w << 2);
        prim->x3 = gTempPos.vx;
        prim->y0 = gTempPos.vy;
        prim->y1 = gTempPos.vy;
        prim->y2 = gTempPos.vy + w * 4;
        prim->y3 = gTempPos.vy + w * 4;
        SetPolyG4(prim);
        SetSemiTrans(prim, 1);
        prim->r0 = 0;
        prim->g0 = 0;
        prim->b0 = 0;
        prim->r1 = c;
        prim->g1 = c;
        prim->b1 = c;
        prim->r2 = 0;
        prim->g2 = 0;
        prim->b2 = 0;
        prim->r3 = 0;
        prim->g3 = 0;
        prim->b3 = 0;
        AddPrim(gCurOt + (gOtz >> 3) - 8, prim++);
        SetDrawMode((DR_MODE *)prim, 1, 1, gTexInfo[0].tpage1, 0);
        AddPrim(gCurOt + (gOtz >> 3) - 8, prim);
        gNextPrim = (u8 *)prim + sizeof(DR_MODE);
    }
}

void drawQuadSemi3(Unk8002B728_Face *f) {
    POLY_G4 *prim = gNextPrim;
    POLY_G4 *start = prim;
    u16 *tex;
    s16 c;
    s16 c2;
    s16 w;

    if ((u8 *)prim - gPrimStart > 0xD76F) {
        return;
    }
    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gOtz, &gGteFlag) > 0 && !(gGteFlag & ~0x1FFF)) {
        if (gOtz > 6000) {
            return;
        }
        if (gOtz < 0x100) {
            return;
        }
        tex = (u16 *)((u8 *)gTexInfo + f->tex);
        gNextRawFT4->uv0 = tex[0];
        *(u32 *)&gNextRawFT4->uv1 = *(u32 *)(tex + 18);
        gNextRawFT4->uv2 = tex[4];
        gNextRawFT4->uv3 = tex[6];
        gNextRawFT4->clut = tex[(f->clut >> 8) + 22];
        if ((s16)randRange(2) == 0) {
            c = randRange(0x40) + 0x14;
            c2 = randRange(0xA) + 0xA;
            gTempPos.vx = (((POLY_FT4 *)gNextRawFT4)->x0 + ((POLY_FT4 *)gNextRawFT4)->x3) >> 1;
            gTempPos.vy = (((POLY_FT4 *)gNextRawFT4)->y0 + ((POLY_FT4 *)gNextRawFT4)->y3) >> 1;
            w = gProjDist * 48 / gOtz;
            gTempPos.vy += w;
            prim->x0 = gTempPos.vx - (w >> 1);
            prim->x1 = gTempPos.vx;
            prim->x2 = gTempPos.vx - (w << 1);
            prim->x3 = gTempPos.vx;
            prim->y0 = gTempPos.vy - w;
            prim->y1 = gTempPos.vy - w;
            prim->y2 = gTempPos.vy + (w << 2);
            prim->y3 = gTempPos.vy + (w << 2);
            SetPolyG4(prim);
            SetSemiTrans(prim, 1);
            prim->r0 = 0;
            prim->g0 = 0;
            prim->b0 = 0;
            prim->r1 = c;
            prim->g1 = c;
            prim->b1 = c2;
            prim->r2 = 0;
            prim->g2 = 0;
            prim->b2 = 0;
            prim->r3 = 0;
            prim->g3 = 0;
            prim->b3 = 0;
            prim++;
            AddPrim(gCurOt + (gOtz >> 3) - 32, start);
            prim->x0 = gTempPos.vx + (w >> 1);
            prim->x1 = gTempPos.vx;
            prim->x2 = gTempPos.vx + (w << 1);
            prim->x3 = gTempPos.vx;
            prim->y0 = gTempPos.vy - w;
            prim->y1 = gTempPos.vy - w;
            prim->y2 = gTempPos.vy + (w << 2);
            prim->y3 = gTempPos.vy + (w << 2);
            SetPolyG4(prim);
            SetSemiTrans(prim, 1);
            prim->r0 = 0;
            prim->g0 = 0;
            prim->b0 = 0;
            prim->r1 = c;
            prim->g1 = c;
            prim->b1 = c2;
            prim->r2 = 0;
            prim->g2 = 0;
            prim->b2 = 0;
            prim->r3 = 0;
            prim->g3 = 0;
            prim->b3 = 0;
            AddPrim(gCurOt + (gOtz >> 3) - 32, prim++);
            SetDrawMode((DR_MODE *)prim, 1, 1, gTexInfo[0].tpage1, 0);
            AddPrim(gCurOt + (gOtz >> 3) - 32, prim);
            gNextPrim = (u8 *)prim + sizeof(DR_MODE);
        }
        AddPrim(gCurOt + (gOtz >> 3), gNextRawFT4++);
    }
}

void drawQuadSemiTwoSided3(Unk8002B728_Face *f) {
    POLY_G4 *prim = gNextPrim;
    POLY_G4 *start = prim;
    u16 *tex;
    s16 c;
    s16 w;

    if ((u8 *)prim - gPrimStart > 0xD76F) {
        return;
    }
    RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gGteFlag);
    if (!(gGteFlag & ~0x1FFF) && gOtz >= 0x100 && gOtz <= 6000) {
        tex = (u16 *)((u8 *)gTexInfo + f->tex);
        gNextRawFT4->uv0 = tex[0];
        *(u32 *)&gNextRawFT4->uv1 = *(u32 *)(tex + 18);
        gNextRawFT4->uv2 = tex[4];
        gNextRawFT4->uv3 = tex[6];
        gNextRawFT4->clut = tex[(f->clut >> 8) + 22];
        c = randRange(0x20) + 0x78;
        w = gProjDist * 48 / gOtz;
        gTempPos.vx = (((POLY_FT4 *)gNextRawFT4)->x0 + ((POLY_FT4 *)gNextRawFT4)->x3) >> 1;
        gTempPos.vy = (((POLY_FT4 *)gNextRawFT4)->y0 + ((POLY_FT4 *)gNextRawFT4)->y3) >> 1;
        prim->x0 = gTempPos.vx - (w >> 1);
        prim->x1 = gTempPos.vx;
        prim->x2 = gTempPos.vx - (w << 1);
        prim->x3 = gTempPos.vx;
        prim->y0 = gTempPos.vy;
        prim->y1 = gTempPos.vy;
        prim->y2 = gTempPos.vy - w * 8;
        prim->y3 = gTempPos.vy - w * 9;
        if (prim->y2 < -0x100) {
            prim->y2 = -0x100;
        }
        if (prim->y3 < -0x100) {
            prim->y3 = -0x100;
        }
        SetPolyG4(prim);
        SetSemiTrans(prim, 1);
        prim->r0 = 0;
        prim->g0 = 0;
        prim->b0 = 0;
        prim->r1 = c;
        prim->g1 = c;
        prim->b1 = c;
        prim->r2 = 0;
        prim->g2 = 0;
        prim->b2 = 0;
        prim->r3 = 0;
        prim->g3 = 0;
        prim->b3 = 0;
        prim++;
        AddPrim(gCurOt + (gOtz >> 3) - 32, start);
        prim->x0 = gTempPos.vx + (w >> 1);
        prim->x1 = gTempPos.vx;
        prim->x2 = gTempPos.vx + (w << 1);
        prim->x3 = gTempPos.vx;
        prim->y0 = gTempPos.vy;
        prim->y1 = gTempPos.vy;
        prim->y2 = gTempPos.vy - w * 8;
        prim->y3 = gTempPos.vy - w * 9;
        if (prim->y2 < -0x100) {
            prim->y2 = -0x100;
        }
        if (prim->y3 < -0x100) {
            prim->y3 = -0x100;
        }
        SetPolyG4(prim);
        SetSemiTrans(prim, 1);
        prim->r0 = 0;
        prim->g0 = 0;
        prim->b0 = 0;
        prim->r1 = c;
        prim->g1 = c;
        prim->b1 = c;
        prim->r2 = 0;
        prim->g2 = 0;
        prim->b2 = 0;
        prim->r3 = 0;
        prim->g3 = 0;
        prim->b3 = 0;
        AddPrim(gCurOt + (gOtz >> 3) - 32, prim++);
        SetDrawMode((DR_MODE *)prim, 1, 1, gTexInfo[0].tpage1, 0);
        AddPrim(gCurOt + (gOtz >> 3) - 32, prim);
        gNextPrim = (u8 *)prim + sizeof(DR_MODE);
        AddPrim(gCurOt + (gOtz >> 3), gNextRawFT4++);
    }
}

void drawTriTwoSided(Unk8002B728_Face *f) {
    PackedFT3 *prim = gNextPrim;
    u16 *tex;

    gOtz = RotTransPers3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &gGteP, &gGteFlag);
    tex = (u16 *)((u8 *)gTexInfo + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    prim->uv2 = tex[4];
    prim->clut = tex[(f->clut >> 8) + 22];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    AddPrim(gCurOt + ((gOtz + 64) >> 3), prim++);
    gNextPrim = prim;
}

void drawQuadSemi4(Unk8002B728_Face *f) {
    PackedFT4 *prim = gNextPrim;
    PackedFT4 *q = gNextRawFT4;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &q->xy0, &q->xy1, &q->xy3, &q->xy2, &gGteP, &gOtz, &gGteFlag) > 0) {
        tex = (u16 *)((u8 *)gTexInfo + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
        prim->uv2 = tex[4];
        prim->uv3 = tex[6];
        prim->clut = tex[(f->clut >> 8) + 22];
        SetPolyFT4(prim);
        SetShadeTex(prim, 1);
        SetSemiTrans(prim, 1);
        AddPrim(gCurOt + (gOtz >> 3), prim++);
        gNextPrim = prim;
    }
}

void drawTriTwoSided2(Unk8002B728_Face *f) {
    PackedFT3 *prim = gNextPrim;
    u16 *tex;

    gOtz = RotTransPers3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &gGteP, &gGteFlag);
    tex = (u16 *)((u8 *)gTexInfo + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    prim->uv2 = tex[4];
    prim->clut = tex[(f->clut >> 8) + 22];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    AddPrim(gCurOt + (gOtz >> 3), prim++);
    gNextPrim = prim;
}

void drawTri2(Unk8002B728_Face *f) {
    PackedFT3 *prim = gNextPrim;
    u16 *tex;

    if (RotNclip3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &gGteP, &gOtz, &gGteFlag) > 0) {
        tex = (u16 *)((u8 *)gTexInfo + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->clut = tex[(f->clut >> 8) + 22];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        AddPrim(gCurOt + (gOtz >> 3), prim++);
        gNextPrim = prim;
    }
}

void drawTriSemiTwoSided(Unk8002B728_Face *f) {
    PackedFT3 *prim = gNextPrim;
    u16 *tex;

    gOtz = RotTransPers3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &gGteP, &gGteFlag);
    tex = (u16 *)((u8 *)gTexInfo + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    prim->uv2 = tex[4];
    prim->clut = tex[(f->clut >> 8) + 22];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    SetSemiTrans(prim, 1);
    AddPrim(gCurOt + (gOtz >> 3), prim++);
    gNextPrim = prim;
}

void drawTriSemi(Unk8002B728_Face *f) {
    PackedFT3 *prim = gNextPrim;
    u16 *tex;

    if (RotNclip3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &gGteP, &gOtz, &gGteFlag) > 0) {
        tex = (u16 *)((u8 *)gTexInfo + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->clut = tex[(f->clut >> 8) + 22];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        SetSemiTrans(prim, 1);
        AddPrim(gCurOt + (gOtz >> 3), prim++);
        gNextPrim = prim;
    }
}

void func_8002BCB4(void) {
}

extern s16 gTexAnimOffset;

void drawAnimatedQuad(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gOtz, &gGteFlag) > 0 && !(gGteFlag & ~0x1FFF)) {
        prim = gNextRawFT4;
        tex = (u16 *)((u8 *)gTexInfo + f->tex + gTexAnimOffset);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[6];
        gNextRawFT4 = prim + 1;
        prim->clut = tex[(f->clut >> 8) + 22];
        AddPrim(gCurOt + (gOtz >> 3), prim);
    }
}

void drawAnimatedQuad2(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gOtz, &gGteFlag) > 0) {
        prim = gNextRawFT4;
        tex = (u16 *)((u8 *)gTexInfo + f->tex + gTexAnimOffsets[f->tex & 7]);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[6];
        gNextRawFT4 = prim + 1;
        prim->clut = tex[(f->clut >> 8) + 22];
        AddPrim(gCurOt + (gOtz >> 3), prim);
    }
}

void drawQuadWithPuffs(Unk8002B728_Face *f) {
    POLY_FT4 *prim = gNextPrim;
    POLY_FT4 *q;
    u16 *tex;
    u16 cx;
    u16 cy;
    s32 size;
    s16 i;
    s32 phase;
    s32 a;
    s32 r;
    s32 t;
    s16 ang;
    s32 s;
    s32 c;
    s16 y;
    s32 b;

    if ((u8 *)prim - gPrimStart > 0xD7D7) {
        return;
    }
    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gOtz, &gGteFlag) > 0) {
        tex = (u16 *)(f->tex + (s32)gTexInfo);
        q = (POLY_FT4 *)gNextRawFT4;
        *(u16 *)&q->u0 = tex[0];
        *(u32 *)&q->u1 = *(u32 *)(tex + 18);
        *(u16 *)&q->u2 = tex[4];
        cx = (q->x0 + q->x1 + q->x2 + q->x3) >> 2;
        *(u16 *)&q->u3 = tex[6];
        cy = (q->y0 + q->y1 + q->y2 + q->y3) >> 2;
        q->clut = tex[(f->clut >> 8) + 22];
        AddPrim(gCurOt + (gOtz >> 3), gNextRawFT4++);
        size = (s16)(0x4000 / gOtz);
        phase = gFrameCount * 40;
        i = 2;
        do {
            a = phase & 0xFFF;
            t = size * a;
            r = t >> 12;
            ang = gSinTable[a] / 16 + (u16)(s32)f->v[0];
            t = gSinTable[ang & 0xFFF];
            s = (t * r) >> 12;
            c = (gSinTable[(ang + 0x400) & 0xFFF] * r) >> 12;
            y = cy - (r >> 1);
            prim->x1 = cx + s;
            prim->x2 = cx - s;
            prim->y3 = y - s;
            prim->y0 = y + s;
            prim->y1 = y + c;
            prim->y2 = y - c;
            prim->x3 = cx + c;
            prim->x0 = cx - c;
            tex = (u16 *)&gTexInfo[9];
            *(u32 *)&prim->u0 = *(u32 *)tex;
            *(u32 *)&prim->u1 = ((TexWords *)gTexInfo)[9].uv1c;
            *(u16 *)&prim->u2 = ((TexWords *)gTexInfo)[9].uv2;
            *(u16 *)&prim->u3 = ((TexWords *)gTexInfo)[9].uv3;
            b = ((0x1000 - a) * 255) >> 12;
            SetPolyFT4(prim);
            SetSemiTrans(prim, 1);
            SetShadeTex(prim, 0);
            prim->r0 = b;
            prim->g0 = b;
            prim->b0 = b;
            gOtz -= 0x40;
            if (gOtz > 8) {
                AddPrim(gCurOt + (gOtz >> 3), prim++);
                gNextPrim = prim;
            }
            phase += 0x555;
        } while (i--);
    }
}

void drawQuadWithBigPuffs(Unk8002B728_Face *f) {
    POLY_FT4 *prim = gNextPrim;
    POLY_FT4 *q;
    u16 *tex;
    u16 cx;
    u16 cy;
    s32 size;
    s16 i;
    s32 phase;
    s32 a;
    s32 r;
    s32 t;
    s16 ang;
    s32 s;
    s32 c;
    s16 y;
    s32 b;

    if ((u8 *)prim - gPrimStart > 0xD7D7) {
        return;
    }
    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gOtz, &gGteFlag) > 0) {
        tex = (u16 *)(f->tex + (s32)gTexInfo);
        q = (POLY_FT4 *)gNextRawFT4;
        *(u16 *)&q->u0 = tex[0];
        *(u32 *)&q->u1 = *(u32 *)(tex + 18);
        *(u16 *)&q->u2 = tex[4];
        cx = (q->x0 + q->x1 + q->x2 + q->x3) >> 2;
        *(u16 *)&q->u3 = tex[6];
        cy = (q->y0 + q->y1 + q->y2 + q->y3) >> 2;
        q->clut = tex[(f->clut >> 8) + 22];
        AddPrim(gCurOt + (gOtz >> 3), gNextRawFT4++);
        size = (s16)(0x8000 / gOtz);
        phase = gFrameCount * 30;
        i = 2;
        do {
            a = phase & 0xFFF;
            t = size * a;
            r = t >> 12;
            ang = gSinTable[a] / 16 + (u16)(s32)f->v[0];
            t = gSinTable[ang & 0xFFF];
            s = (t * r) >> 12;
            c = (gSinTable[(ang + 0x400) & 0xFFF] * r) >> 12;
            y = cy - (r >> 1);
            prim->x1 = cx + s;
            prim->x2 = cx - s;
            prim->y3 = y - s;
            prim->y0 = y + s;
            prim->y1 = y + c;
            prim->y2 = y - c;
            prim->x3 = cx + c;
            prim->x0 = cx - c;
            tex = (u16 *)&gTexInfo[9];
            *(u32 *)&prim->u0 = *(u32 *)tex;
            *(u32 *)&prim->u1 = ((TexWords *)gTexInfo)[9].uv1c;
            *(u16 *)&prim->u2 = ((TexWords *)gTexInfo)[9].uv2;
            *(u16 *)&prim->u3 = ((TexWords *)gTexInfo)[9].uv3;
            b = ((0x1000 - a) * 255) >> 12;
            SetPolyFT4(prim);
            SetSemiTrans(prim, 1);
            SetShadeTex(prim, 0);
            prim->r0 = b;
            prim->g0 = b;
            prim->b0 = b;
            gOtz -= 0x40;
            if (gOtz > 8) {
                AddPrim(gCurOt + (gOtz >> 3), prim++);
                gNextPrim = prim;
            }
            phase += 0x555;
        } while (i--);
    }
}

Unk8002B728_Face *drawFadedQuads(u8 n, Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    while (n--) {
        if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gOtz, &gGteFlag) > 0) {
            prim = gNextRawFT4;
            tex = (u16 *)((u8 *)gTexInfo + f->tex);
            prim->uv0 = tex[0];
            *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
            *(s16 *)&prim->uv2 = tex[4];
            *(s16 *)&prim->uv3 = tex[6];
            prim->clut = tex[gDepthClutTable[(gOtz >> 7) + (f->clut & 0x700)]];
            gNextRawFT4 = prim + 1;
            AddPrim(gCurOt + (gOtz >> 3), prim);
        }
        f++;
    }
    return f;
}

Unk8002B728_Face *drawFadedQuadsTwoSided(u8 n, Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    while (n--) {
        gOtz = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gGteFlag);
        prim = gNextRawFT4;
        tex = (u16 *)((u8 *)gTexInfo + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[6];
        prim->clut = tex[gDepthClutTable[(gOtz >> 7) + (f->clut & 0x700)]];
        gNextRawFT4 = prim + 1;
        AddPrim(gCurOt + (gOtz >> 3), prim);
        f++;
    }
    return f;
}

void drawFadedQuad(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gOtz, &gGteFlag) > 0) {
        prim = gNextRawFT4;
        tex = (u16 *)((u8 *)gTexInfo + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[6];
        prim->clut = tex[gDepthClutTable[(gOtz >> 7) + (f->clut & 0x700)]];
        gNextRawFT4 = prim + 1;
        AddPrim(gCurOt + (gOtz >> 3), prim);
    }
}

void drawFadedMirrorQuad(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gOtz, &gGteFlag) > 0) {
        prim = gNextRawFT4;
        tex = (u16 *)((u8 *)gTexInfo + f->tex);
        prim->uv1 = tex[0];
        prim->uv0 = tex[2];
        *(s16 *)&prim->uv3 = tex[4];
        *(s16 *)&prim->uv2 = tex[6];
        prim->tpage = tex[3];
        prim->clut = tex[gDepthClutTable[(gOtz >> 7) + (f->clut & 0x700)]];
        gNextRawFT4 = prim + 1;
        AddPrim(gCurOt + (gOtz >> 3), prim);
    }
}

void drawFadedQuadTwoSided(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    gOtz = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gGteFlag);
    prim = gNextRawFT4;
    tex = (u16 *)((u8 *)gTexInfo + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[6];
    prim->clut = tex[gDepthClutTable[(gOtz >> 7) + (f->clut & 0x700)]];
    gNextRawFT4 = prim + 1;
    AddPrim(gCurOt + (gOtz >> 3), prim);
}

void drawFadedQuadTwoSidedBack(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    gOtz = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gGteFlag);
    prim = gNextRawFT4;
    tex = (u16 *)((u8 *)gTexInfo + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[6];
    prim->clut = tex[gDepthClutTable[(gOtz >> 7) + (f->clut & 0x700)]];
    gNextRawFT4 = prim + 1;
    AddPrim(gCurOt + ((gOtz + 0x200) >> 3), prim);
}

void drawFadedMirrorQuadTwoSidedBack(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    gOtz = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gGteFlag);
    prim = gNextRawFT4;
    tex = (u16 *)((u8 *)gTexInfo + f->tex);
    prim->uv1 = tex[0];
    prim->uv0 = tex[2];
    *(s16 *)&prim->uv3 = tex[4];
    *(s16 *)&prim->uv2 = tex[6];
    prim->tpage = tex[3];
    prim->clut = tex[gDepthClutTable[(gOtz >> 7) + (f->clut & 0x700)]];
    gNextRawFT4 = prim + 1;
    AddPrim(gCurOt + ((gOtz + 0x200) >> 3), prim);
}

void drawFadedTri(Unk8002B728_Face *f) {
    PackedFT3 *prim = gNextPrim;
    PackedFT3 *start = prim;
    u16 *tex;

    if ((u8 *)prim - gPrimStart > 0xD7DF) {
        return;
    }
    if (RotNclip3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &gGteP, &gOtz, &gGteFlag) > 0) {
        tex = (u16 *)((u8 *)gTexInfo + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        *(s16 *)&prim->uv2 = tex[4];
        prim->clut = tex[gDepthClutTable[(gOtz >> 7) + (f->clut & 0x700)]];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        prim++;
        AddPrim(gCurOt + (gOtz >> 3), start);
        gNextPrim = prim;
    }
}

void drawFadedTriTwoSided(Unk8002B728_Face *f) {
    PackedFT3 *prim = gNextPrim;
    PackedFT3 *start = prim;
    u16 *tex;

    if ((u8 *)prim - gPrimStart > 0xD7DF) {
        return;
    }
    gOtz = RotTransPers3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &gGteP, &gGteFlag);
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

void drawFadedTriTwoSidedBack(Unk8002B728_Face *f) {
    PackedFT3 *prim = gNextPrim;
    PackedFT3 *start = prim;
    u16 *tex;

    if ((u8 *)prim - gPrimStart > 0xD7DF) {
        return;
    }
    gOtz = RotTransPers3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &gGteP, &gGteFlag);
    tex = (u16 *)((u8 *)gTexInfo + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    prim->uv2 = tex[4];
    prim->clut = tex[gDepthClutTable[(gOtz >> 7) + (f->clut & 0x700)]];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    prim++;
    AddPrim(gCurOt + ((gOtz + 0x200) >> 3), start);
    gNextPrim = prim;
}

s16 clipQuadFT4(PackedFT4 *p);

void drawSplitFadedQuadTwoSided(Unk8002B728_Face *f) {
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
        projectClamped((s16 *)&gNextRawFT4->xy0, &v3);
        projectClamped((s16 *)&gNextRawFT4->xy1, &v2);
        projectClamped((s16 *)&gNextRawFT4->xy3, &v1);
        projectClamped((s16 *)&gNextRawFT4->xy2, &v0);
        gOtz = 0x58;
    }
    prim = gNextRawFT4;
    tex = (u16 *)((u8 *)gTexInfo + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[6];
    prim->clut = tex[gDepthClutTable[(gOtz >> 7) + (f->clut & 0x700)]];
    splitQuadCenter((POLY_FT4 *)prim, (POLY_FT4 *)(prim + 1));
    gOtz += 0x40;
    if (gOtz < 0x58) {
        gOtz = 0x58;
    }
    AddPrim(gCurOt + (gOtz >> 3), gNextRawFT4++);
    AddPrim(gCurOt + (gOtz >> 3), gNextRawFT4++);
}

void drawSplitFadedQuadTwoSided2(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    PackedFT3 *t;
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
        projectClamped((s16 *)&gNextRawFT4->xy0, &v3);
        projectClamped((s16 *)&gNextRawFT4->xy1, &v2);
        projectClamped((s16 *)&gNextRawFT4->xy3, &v1);
        projectClamped((s16 *)&gNextRawFT4->xy2, &v0);
        gOtz = 0x58;
    }
    prim = gNextRawFT4;
    tex = (u16 *)((u8 *)gTexInfo + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[6];
    prim->clut = tex[gDepthClutTable[(gOtz >> 7) + (f->clut & 0x700)]];
    switch (clipQuadFT4(prim)) {
    case 1:
        t = gNextPrim;
        *(u32 *)&t->uv0 = *(u32 *)&gNextRawFT4->uv0;
        *(u32 *)&t->uv1 = *(u32 *)&gNextRawFT4->uv1;
        *(u32 *)&t->uv2 = *(u32 *)&gNextRawFT4->uv2;
        *(u32 *)&t->xy0 = *(u32 *)&gNextRawFT4->xy0;
        *(u32 *)&t->xy1 = *(u32 *)&gNextRawFT4->xy1;
        *(u32 *)&t->xy2 = *(u32 *)&gNextRawFT4->xy2;
        if (gOtz < 0x58) {
            gOtz = 0x58;
        }
        SetPolyFT3(t);
        SetShadeTex(t, 1);
        AddPrim(gCurOt + (gOtz >> 3), t++);
        gNextPrim = t;
        break;
    case 0:
        splitQuadCenter((POLY_FT4 *)gNextRawFT4, (POLY_FT4 *)(gNextRawFT4 + 1));
        if (gOtz < 0x58) {
            gOtz = 0x58;
        }
        AddPrim(gCurOt + (gOtz >> 3), gNextRawFT4++);
        AddPrim(gCurOt + (gOtz >> 3), gNextRawFT4++);
        break;
    }
}

void drawSplitFadedQuad(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    PackedFT3 *t;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gOtz, &gGteFlag) <= 0) {
        return;
    }
    if (gGteFlag & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &gGteFlag);
        RotTrans(f->v[1], &v1, &gGteFlag);
        RotTrans(f->v[2], &v2, &gGteFlag);
        RotTrans(f->v[3], &v3, &gGteFlag);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        projectClamped((s16 *)&gNextRawFT4->xy0, &v3);
        projectClamped((s16 *)&gNextRawFT4->xy1, &v2);
        projectClamped((s16 *)&gNextRawFT4->xy3, &v1);
        projectClamped((s16 *)&gNextRawFT4->xy2, &v0);
        gOtz = 0x58;
    }
    prim = gNextRawFT4;
    tex = (u16 *)((u8 *)gTexInfo + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[6];
    prim->clut = tex[gDepthClutTable[(gOtz >> 7) + (f->clut & 0x700)]];
    switch (clipQuadFT4(prim)) {
    case 1:
        t = gNextPrim;
        *(u32 *)&t->uv0 = *(u32 *)&gNextRawFT4->uv0;
        *(u32 *)&t->uv1 = *(u32 *)&gNextRawFT4->uv1;
        *(u32 *)&t->uv2 = *(u32 *)&gNextRawFT4->uv2;
        *(u32 *)&t->xy0 = *(u32 *)&gNextRawFT4->xy0;
        *(u32 *)&t->xy1 = *(u32 *)&gNextRawFT4->xy1;
        *(u32 *)&t->xy2 = *(u32 *)&gNextRawFT4->xy2;
        if (gOtz < 0x58) {
            gOtz = 0x58;
        }
        SetPolyFT3(t);
        SetShadeTex(t, 1);
        AddPrim(gCurOt + (gOtz >> 3), t++);
        gNextPrim = t;
        break;
    case 0:
        splitQuadCenter((POLY_FT4 *)gNextRawFT4, (POLY_FT4 *)(gNextRawFT4 + 1));
        if (gOtz < 0x58) {
            gOtz = 0x58;
        }
        AddPrim(gCurOt + (gOtz >> 3), gNextRawFT4++);
        AddPrim(gCurOt + (gOtz >> 3), gNextRawFT4++);
        break;
    }
}

void drawSplitFadedTurnedQuadTwoSided(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    gOtz = RotTransPers4(f->v[2], f->v[3], f->v[0], f->v[1], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gGteFlag);
    if (gGteFlag & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &gGteFlag);
        RotTrans(f->v[1], &v1, &gGteFlag);
        RotTrans(f->v[2], &v2, &gGteFlag);
        RotTrans(f->v[3], &v3, &gGteFlag);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        projectClamped((s16 *)&gNextRawFT4->xy0, &v3);
        projectClamped((s16 *)&gNextRawFT4->xy1, &v2);
        projectClamped((s16 *)&gNextRawFT4->xy3, &v1);
        projectClamped((s16 *)&gNextRawFT4->xy2, &v0);
        gOtz = 0x58;
    }
    prim = gNextRawFT4;
    tex = (u16 *)((u8 *)gTexInfo + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[6];
    prim->clut = tex[gDepthClutTable[(gOtz >> 7) + (f->clut & 0x700)]];
    splitQuadCenter((POLY_FT4 *)prim, (POLY_FT4 *)(prim + 1));
    gOtz += 0x40;
    if (gOtz < 0x58) {
        gOtz = 0x58;
    }
    AddPrim(gCurOt + (gOtz >> 3), gNextRawFT4++);
    AddPrim(gCurOt + (gOtz >> 3), gNextRawFT4++);
}

void drawSplitFadedTurnedQuadTwoSided2(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    PackedFT3 *t;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    gOtz = RotTransPers4(f->v[2], f->v[3], f->v[0], f->v[1], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gGteFlag);
    if (gGteFlag & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &gGteFlag);
        RotTrans(f->v[1], &v1, &gGteFlag);
        RotTrans(f->v[2], &v2, &gGteFlag);
        RotTrans(f->v[3], &v3, &gGteFlag);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        projectClamped((s16 *)&gNextRawFT4->xy0, &v3);
        projectClamped((s16 *)&gNextRawFT4->xy1, &v2);
        projectClamped((s16 *)&gNextRawFT4->xy3, &v1);
        projectClamped((s16 *)&gNextRawFT4->xy2, &v0);
        gOtz = 0x58;
    }
    prim = gNextRawFT4;
    tex = (u16 *)((u8 *)gTexInfo + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[6];
    prim->clut = tex[gDepthClutTable[(gOtz >> 7) + (f->clut & 0x700)]];
    switch (clipQuadFT4(prim)) {
    case 1:
        t = gNextPrim;
        *(u32 *)&t->uv0 = *(u32 *)&gNextRawFT4->uv0;
        *(u32 *)&t->uv1 = *(u32 *)&gNextRawFT4->uv1;
        *(u32 *)&t->uv2 = *(u32 *)&gNextRawFT4->uv2;
        *(u32 *)&t->xy0 = *(u32 *)&gNextRawFT4->xy0;
        *(u32 *)&t->xy1 = *(u32 *)&gNextRawFT4->xy1;
        *(u32 *)&t->xy2 = *(u32 *)&gNextRawFT4->xy2;
        if (gOtz < 0x58) {
            gOtz = 0x58;
        }
        SetPolyFT3(t);
        SetShadeTex(t, 1);
        AddPrim(gCurOt + (gOtz >> 3), t++);
        gNextPrim = t;
        break;
    case 0:
        splitQuadCenter((POLY_FT4 *)gNextRawFT4, (POLY_FT4 *)(gNextRawFT4 + 1));
        if (gOtz < 0x58) {
            gOtz = 0x58;
        }
        AddPrim(gCurOt + (gOtz >> 3), gNextRawFT4++);
        AddPrim(gCurOt + (gOtz >> 3), gNextRawFT4++);
        break;
    }
}

void drawFadedQuadTwoSided2(Unk8002B728_Face *f) {
    PackedGT4 *prim = gNextPrim;
    PackedGT4 *start = prim;
    u16 *tex;

    if ((u8 *)prim - gPrimStart > 0xD7CB) {
        return;
    }
    gOtz = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &gGteP, &gGteFlag);
    tex = (u16 *)((u8 *)gTexInfo + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
    prim->uv2 = tex[4];
    prim->uv3 = tex[6];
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

void drawSplitFadedTriTwoSided(Unk8002B728_Face *f) {
    HalfUvFT3 *prim = gNextPrim;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    if ((u8 *)prim - gPrimStart > 0xD7DF) {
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
        projectClamped(&prim->x0, &v2);
        projectClamped(&prim->x1, &v1);
        projectClamped(&prim->x2, &v0);
        gOtz = v0.vz >> 2;
        if (gOtz < 0) {
            gOtz = 0;
        }
    } else {
        if (prim->y0 > 0x154) {
            prim->y0 = 0x154;
        }
        if (prim->y0 < -0xfa) {
            prim->y0 = -0xfa;
        }
        if (prim->y1 > 0x154) {
            prim->y1 = 0x154;
        }
        if (prim->y1 < -0xfa) {
            prim->y1 = -0xfa;
        }
        if (prim->y2 > 0x154) {
            prim->y2 = 0x154;
        }
        if (prim->y2 < -0xfa) {
            prim->y2 = -0xfa;
        }
        if (prim->x0 > 0x320) {
            prim->x0 = 0x320;
        }
        if (prim->x0 < -0xc8) {
            prim->x0 = -0xc8;
        }
        if (prim->x1 > 0x320) {
            prim->x1 = 0x320;
        }
        if (prim->x1 < -0xc8) {
            prim->x1 = -0xc8;
        }
        if (prim->x2 > 0x320) {
            prim->x2 = 0x320;
        }
        if (prim->x2 < -0xc8) {
            prim->x2 = -0xc8;
        }
    }
    tex = (u16 *)((u8 *)gTexInfo + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    *(s16 *)&prim->uv2 = tex[4];
    prim->clut = tex[gDepthClutTable[(gOtz >> 7) + (f->clut & 0x700)]];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    AddPrim(gCurOt + (gOtz >> 3), prim++);
    gNextPrim = prim;
}

void drawSplitFadedTri(Unk8002B728_Face *f) {
    HalfUvFT3 *prim = gNextPrim;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    if ((u8 *)prim - gPrimStart > 0xD7DF) {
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
        projectClamped(&prim->x0, &v2);
        projectClamped(&prim->x1, &v1);
        projectClamped(&prim->x2, &v0);
        gOtz = v0.vz >> 2;
        if (gOtz < 0) {
            gOtz = 0;
        }
    } else {
        if (prim->y0 > 0x154) {
            prim->y0 = 0x154;
        }
        if (prim->y0 < -0xfa) {
            prim->y0 = -0xfa;
        }
        if (prim->y1 > 0x154) {
            prim->y1 = 0x154;
        }
        if (prim->y1 < -0xfa) {
            prim->y1 = -0xfa;
        }
        if (prim->y2 > 0x154) {
            prim->y2 = 0x154;
        }
        if (prim->y2 < -0xfa) {
            prim->y2 = -0xfa;
        }
        if (prim->x0 > 0x320) {
            prim->x0 = 0x320;
        }
        if (prim->x0 < -0xc8) {
            prim->x0 = -0xc8;
        }
        if (prim->x1 > 0x320) {
            prim->x1 = 0x320;
        }
        if (prim->x1 < -0xc8) {
            prim->x1 = -0xc8;
        }
        if (prim->x2 > 0x320) {
            prim->x2 = 0x320;
        }
        if (prim->x2 < -0xc8) {
            prim->x2 = -0xc8;
        }
    }
    tex = (u16 *)((u8 *)gTexInfo + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    *(s16 *)&prim->uv2 = tex[4];
    prim->clut = tex[gDepthClutTable[(gOtz >> 7) + (f->clut & 0x700)]];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    AddPrim(gCurOt + (gOtz >> 3), prim++);
    gNextPrim = prim;
}

void drawSplitFadedTriTwoSided2(Unk8002B728_Face *f) {
    HalfUvFT3 *prim = gNextPrim;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    if ((u8 *)prim - gPrimStart > 0xD7DF) {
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
        projectClamped(&prim->x0, &v2);
        projectClamped(&prim->x1, &v1);
        projectClamped(&prim->x2, &v0);
        gOtz = v0.vz >> 2;
        if (gOtz < 0) {
            gOtz = 0;
        }
    } else {
        if (prim->y0 > 0x154) {
            prim->y0 = 0x154;
        }
        if (prim->y0 < -0xfa) {
            prim->y0 = -0xfa;
        }
        if (prim->y1 > 0x154) {
            prim->y1 = 0x154;
        }
        if (prim->y1 < -0xfa) {
            prim->y1 = -0xfa;
        }
        if (prim->y2 > 0x154) {
            prim->y2 = 0x154;
        }
        if (prim->y2 < -0xfa) {
            prim->y2 = -0xfa;
        }
        if (prim->x0 > 0x320) {
            prim->x0 = 0x320;
        }
        if (prim->x0 < -0xc8) {
            prim->x0 = -0xc8;
        }
        if (prim->x1 > 0x320) {
            prim->x1 = 0x320;
        }
        if (prim->x1 < -0xc8) {
            prim->x1 = -0xc8;
        }
        if (prim->x2 > 0x320) {
            prim->x2 = 0x320;
        }
        if (prim->x2 < -0xc8) {
            prim->x2 = -0xc8;
        }
    }
    tex = (u16 *)((u8 *)gTexInfo + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    *(s16 *)&prim->uv2 = tex[4];
    prim->clut = tex[gDepthClutTable[(gOtz >> 7) + (f->clut & 0x700)]];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    gOtz += 0x40;
    AddPrim(gCurOt + (gOtz >> 3), prim++);
    gNextPrim = prim;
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

void projectClamped(s16 *out, VECTOR *v) {
    s32 x, y;

    if (v->vz < 16) {
        x = gScreenWidth / 2 + v->vx * 16;
        y = gScreenHeight / 2 + v->vy * 16;
        if (x > 800) {
            x = 800;
        }
        if (x < -300) {
            x = -300;
        }
        if (y > 511) {
            y = 511;
        }
        if (y < -250) {
            y = -250;
        }
        out[0] = x;
        out[1] = y;
    }
}

void drawSplitTriTwoSided(Unk8002B728_Face *f) {
    HalfUvFT3 *prim = gNextPrim;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    if ((u8 *)prim - gPrimStart > 0xD7DF) {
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
        projectClamped(&prim->x0, &v2);
        projectClamped(&prim->x1, &v1);
        projectClamped(&prim->x2, &v0);
        gOtz = v0.vz >> 2;
        if (gOtz < 0x58) {
            gOtz = 0x58;
        }
    } else {
        if (prim->y0 > 0x1ff) {
            prim->y0 = 0x1ff;
        }
        if (prim->y0 < -0xfa) {
            prim->y0 = -0xfa;
        }
        if (prim->y1 > 0x1ff) {
            prim->y1 = 0x1ff;
        }
        if (prim->y1 < -0xfa) {
            prim->y1 = -0xfa;
        }
        if (prim->y2 > 0x1ff) {
            prim->y2 = 0x1ff;
        }
        if (prim->y2 < -0xfa) {
            prim->y2 = -0xfa;
        }
        if (prim->x0 > 0x320) {
            prim->x0 = 0x320;
        }
        if (prim->x0 < -0x12c) {
            prim->x0 = -0x12c;
        }
        if (prim->x1 > 0x320) {
            prim->x1 = 0x320;
        }
        if (prim->x1 < -0x12c) {
            prim->x1 = -0x12c;
        }
        if (prim->x2 > 0x320) {
            prim->x2 = 0x320;
        }
        if (prim->x2 < -0x12c) {
            prim->x2 = -0x12c;
        }
    }
    tex = (u16 *)((u8 *)gTexInfo + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    prim->uv2 = tex[4];
    prim->clut = tex[(f->clut >> 8) + 22];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    if (gOtz < 0x58) {
        gOtz = 0x58;
    }
    AddPrim(gCurOt + (gOtz >> 3), prim++);
    gNextPrim = prim;
}

void drawSplitTri(Unk8002B728_Face *f) {
    HalfUvFT3 *prim = gNextPrim;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    if ((u8 *)prim - gPrimStart > 0xD7DF) {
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
        projectClamped(&prim->x0, &v2);
        projectClamped(&prim->x1, &v1);
        projectClamped(&prim->x2, &v0);
        gOtz = v0.vz >> 2;
    } else {
        if (prim->y0 > 0x1ff) {
            prim->y0 = 0x1ff;
        }
        if (prim->y0 < -0xfa) {
            prim->y0 = -0xfa;
        }
        if (prim->y1 > 0x1ff) {
            prim->y1 = 0x1ff;
        }
        if (prim->y1 < -0xfa) {
            prim->y1 = -0xfa;
        }
        if (prim->y2 > 0x1ff) {
            prim->y2 = 0x1ff;
        }
        if (prim->y2 < -0xfa) {
            prim->y2 = -0xfa;
        }
        if (prim->x0 > 0x320) {
            prim->x0 = 0x320;
        }
        if (prim->x0 < -0x12c) {
            prim->x0 = -0x12c;
        }
        if (prim->x1 > 0x320) {
            prim->x1 = 0x320;
        }
        if (prim->x1 < -0x12c) {
            prim->x1 = -0x12c;
        }
        if (prim->x2 > 0x320) {
            prim->x2 = 0x320;
        }
        if (prim->x2 < -0x12c) {
            prim->x2 = -0x12c;
        }
    }
    tex = (u16 *)((u8 *)gTexInfo + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    prim->uv2 = tex[4];
    prim->clut = tex[(f->clut >> 8) + 22];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    if (gOtz < 0x58) {
        gOtz = 0x58;
    }
    AddPrim(gCurOt + (gOtz >> 3), prim++);
    gNextPrim = prim;
}

void drawSplitTriTwoSided2(Unk8002B728_Face *f) {
    HalfUvFT3 *prim = gNextPrim;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    if ((u8 *)prim - gPrimStart > 0xD7DF) {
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
        projectClamped(&prim->x0, &v2);
        projectClamped(&prim->x1, &v1);
        projectClamped(&prim->x2, &v0);
        gOtz = v0.vz >> 2;
    } else {
        if (prim->y0 > 0x1ff) {
            prim->y0 = 0x1ff;
        }
        if (prim->y0 < -0xfa) {
            prim->y0 = -0xfa;
        }
        if (prim->y1 > 0x1ff) {
            prim->y1 = 0x1ff;
        }
        if (prim->y1 < -0xfa) {
            prim->y1 = -0xfa;
        }
        if (prim->y2 > 0x1ff) {
            prim->y2 = 0x1ff;
        }
        if (prim->y2 < -0xfa) {
            prim->y2 = -0xfa;
        }
        if (prim->x0 > 0x320) {
            prim->x0 = 0x320;
        }
        if (prim->x0 < -0x12c) {
            prim->x0 = -0x12c;
        }
        if (prim->x1 > 0x320) {
            prim->x1 = 0x320;
        }
        if (prim->x1 < -0x12c) {
            prim->x1 = -0x12c;
        }
        if (prim->x2 > 0x320) {
            prim->x2 = 0x320;
        }
        if (prim->x2 < -0x12c) {
            prim->x2 = -0x12c;
        }
    }
    tex = (u16 *)((u8 *)gTexInfo + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    prim->uv2 = tex[4];
    prim->clut = tex[(f->clut >> 8) + 22];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    gOtz += 0x40;
    if (gOtz < 0x58) {
        gOtz = 0x58;
    }
    AddPrim(gCurOt + (gOtz >> 3), prim++);
    gNextPrim = prim;
}

void drawSplitQuadTwoSided(Unk8002B728_Face *f) {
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
        projectClamped((s16 *)&gNextRawFT4->xy0, &v3);
        projectClamped((s16 *)&gNextRawFT4->xy1, &v2);
        projectClamped((s16 *)&gNextRawFT4->xy3, &v1);
        projectClamped((s16 *)&gNextRawFT4->xy2, &v0);
        gOtz = 0x58;
    }
    prim = gNextRawFT4;
    tex = (u16 *)((u8 *)gTexInfo + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[6];
    prim->clut = tex[(f->clut >> 8) + 22];
    splitQuadCenter((POLY_FT4 *)prim, (POLY_FT4 *)(prim + 1));
    gOtz += 0x40;
    if (gOtz < 0x58) {
        gOtz = 0x58;
    }
    AddPrim(gCurOt + (gOtz >> 3), gNextRawFT4++);
    AddPrim(gCurOt + (gOtz >> 3), gNextRawFT4++);
}

void drawSplitQuadTwoSided2(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    PackedFT3 *t;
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
        projectClamped((s16 *)&gNextRawFT4->xy0, &v3);
        projectClamped((s16 *)&gNextRawFT4->xy1, &v2);
        projectClamped((s16 *)&gNextRawFT4->xy3, &v1);
        projectClamped((s16 *)&gNextRawFT4->xy2, &v0);
        gOtz = 0x58;
    }
    prim = gNextRawFT4;
    tex = (u16 *)((u8 *)gTexInfo + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[6];
    prim->clut = tex[(f->clut >> 8) + 22];
    switch (clipQuadFT4(prim)) {
    case 1:
        t = gNextPrim;
        *(u32 *)&t->uv0 = *(u32 *)&gNextRawFT4->uv0;
        *(u32 *)&t->uv1 = *(u32 *)&gNextRawFT4->uv1;
        *(u32 *)&t->uv2 = *(u32 *)&gNextRawFT4->uv2;
        *(u32 *)&t->xy0 = *(u32 *)&gNextRawFT4->xy0;
        *(u32 *)&t->xy1 = *(u32 *)&gNextRawFT4->xy1;
        *(u32 *)&t->xy2 = *(u32 *)&gNextRawFT4->xy2;
        if (gOtz < 0x58) {
            gOtz = 0x58;
        }
        SetPolyFT3(t);
        SetShadeTex(t, 1);
        AddPrim(gCurOt + (gOtz >> 3), t++);
        gNextPrim = t;
        break;
    case 0:
        splitQuadCenter((POLY_FT4 *)gNextRawFT4, (POLY_FT4 *)(gNextRawFT4 + 1));
        if (gOtz < 0x58) {
            gOtz = 0x58;
        }
        AddPrim(gCurOt + (gOtz >> 3), gNextRawFT4++);
        AddPrim(gCurOt + (gOtz >> 3), gNextRawFT4++);
        break;
    }
}

s32 NormalClip(s32 xy0, s32 xy1, s32 xy2);

void drawSplitQuadTwoSided3(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    PackedFT3 *t;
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
        projectClamped((s16 *)&gNextRawFT4->xy0, &v3);
        projectClamped((s16 *)&gNextRawFT4->xy1, &v2);
        projectClamped((s16 *)&gNextRawFT4->xy3, &v1);
        projectClamped((s16 *)&gNextRawFT4->xy2, &v0);
        gOtz = v0.vz >> 2;
    }
    if (gOtz < 0x58) {
        gOtz = 0x58;
    }
    if (NormalClip(gNextRawFT4->xy0, gNextRawFT4->xy1, gNextRawFT4->xy3) < 0) {
        return;
    }
    prim = gNextRawFT4;
    tex = (u16 *)((u8 *)gTexInfo + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[6];
    prim->clut = tex[(f->clut >> 8) + 22];
    switch (clipQuadFT4(prim)) {
    case 1:
        t = gNextPrim;
        *(u32 *)&t->uv0 = *(u32 *)&gNextRawFT4->uv0;
        *(u32 *)&t->uv1 = *(u32 *)&gNextRawFT4->uv1;
        *(u32 *)&t->uv2 = *(u32 *)&gNextRawFT4->uv2;
        *(u32 *)&t->xy0 = *(u32 *)&gNextRawFT4->xy0;
        *(u32 *)&t->xy1 = *(u32 *)&gNextRawFT4->xy1;
        *(u32 *)&t->xy2 = *(u32 *)&gNextRawFT4->xy2;
        if (gOtz < 0x58) {
            gOtz = 0x58;
        }
        SetPolyFT3(t);
        SetShadeTex(t, 1);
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

void drawSplitMirrorQuadTwoSided(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    PackedFT3 *t;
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
        projectClamped((s16 *)&gNextRawFT4->xy0, &v3);
        projectClamped((s16 *)&gNextRawFT4->xy1, &v2);
        projectClamped((s16 *)&gNextRawFT4->xy3, &v1);
        projectClamped((s16 *)&gNextRawFT4->xy2, &v0);
        gOtz = v0.vz >> 2;
    }
    if (NormalClip(gNextRawFT4->xy0, gNextRawFT4->xy1, gNextRawFT4->xy3) < 0) {
        return;
    }
    prim = gNextRawFT4;
    tex = (u16 *)((u8 *)gTexInfo + f->tex);
    prim->uv1 = tex[0];
    prim->uv0 = tex[2];
    *(s16 *)&prim->uv3 = tex[4];
    *(s16 *)&prim->uv2 = tex[6];
    prim->tpage = tex[3];
    prim->clut = tex[(f->clut >> 8) + 22];
    switch (clipQuadFT4(prim)) {
    case 1:
        t = gNextPrim;
        *(u32 *)&t->uv0 = *(u32 *)&gNextRawFT4->uv0;
        *(u32 *)&t->uv1 = *(u32 *)&gNextRawFT4->uv1;
        *(u32 *)&t->uv2 = *(u32 *)&gNextRawFT4->uv2;
        *(u32 *)&t->xy0 = *(u32 *)&gNextRawFT4->xy0;
        *(u32 *)&t->xy1 = *(u32 *)&gNextRawFT4->xy1;
        *(u32 *)&t->xy2 = *(u32 *)&gNextRawFT4->xy2;
        if (gOtz < 0x58) {
            gOtz = 0x58;
        }
        SetPolyFT3(t);
        SetShadeTex(t, 1);
        AddPrim(gCurOt + (gOtz >> 3), t++);
        gNextPrim = t;
        break;
    case 0:
        splitQuadCenter((POLY_FT4 *)gNextRawFT4, (POLY_FT4 *)(gNextRawFT4 + 1));
        if (gOtz < 0x58) {
            gOtz = 0x58;
        }
        AddPrim(gCurOt + (gOtz >> 3), gNextRawFT4++);
        AddPrim(gCurOt + (gOtz >> 3), gNextRawFT4++);
        break;
    }
}

void drawSplitMirrorQuadTwoSided2(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    gOtz = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gGteFlag);
    if (gGteFlag & ~0x1FFF) {
        RotTrans(f->v[3], &v0, &gGteFlag);
        RotTrans(f->v[2], &v1, &gGteFlag);
        RotTrans(f->v[1], &v2, &gGteFlag);
        RotTrans(f->v[0], &v3, &gGteFlag);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        projectClamped((s16 *)&gNextRawFT4->xy0, &v3);
        projectClamped((s16 *)&gNextRawFT4->xy1, &v2);
        projectClamped((s16 *)&gNextRawFT4->xy3, &v1);
        projectClamped((s16 *)&gNextRawFT4->xy2, &v0);
        gOtz = 0x58;
    }
    prim = gNextRawFT4;
    tex = (u16 *)((u8 *)gTexInfo + f->tex);
    prim->uv1 = tex[0];
    prim->uv0 = tex[2];
    *(s16 *)&prim->uv3 = tex[4];
    *(s16 *)&prim->uv2 = tex[6];
    prim->tpage = tex[3];
    prim->clut = tex[(f->clut >> 8) + 22];
    splitQuadCenter((POLY_FT4 *)prim, (POLY_FT4 *)(prim + 1));
    gOtz += 0x40;
    if (gOtz < 0x58) {
        gOtz = 0x58;
    }
    AddPrim(gCurOt + (gOtz >> 3), gNextRawFT4++);
    AddPrim(gCurOt + (gOtz >> 3), gNextRawFT4++);
}

void drawSplitTurnedQuadTwoSided(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    PackedFT3 *t;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    gOtz = RotTransPers4(f->v[2], f->v[3], f->v[0], f->v[1], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gGteFlag);
    if (gGteFlag & ~0x1FFF) {
        RotTrans(f->v[3], &v0, &gGteFlag);
        RotTrans(f->v[2], &v1, &gGteFlag);
        RotTrans(f->v[1], &v2, &gGteFlag);
        RotTrans(f->v[0], &v3, &gGteFlag);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        projectClamped((s16 *)&gNextRawFT4->xy0, &v3);
        projectClamped((s16 *)&gNextRawFT4->xy1, &v2);
        projectClamped((s16 *)&gNextRawFT4->xy3, &v1);
        projectClamped((s16 *)&gNextRawFT4->xy2, &v0);
        gOtz = 0x58;
    }
    prim = gNextRawFT4;
    tex = (u16 *)((u8 *)gTexInfo + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[6];
    prim->clut = tex[(f->clut >> 8) + 22];
    switch (clipQuadFT4(prim)) {
    case 1:
        t = gNextPrim;
        *(u32 *)&t->uv0 = *(u32 *)&gNextRawFT4->uv0;
        *(u32 *)&t->uv1 = *(u32 *)&gNextRawFT4->uv1;
        *(u32 *)&t->uv2 = *(u32 *)&gNextRawFT4->uv2;
        *(u32 *)&t->xy0 = *(u32 *)&gNextRawFT4->xy0;
        *(u32 *)&t->xy1 = *(u32 *)&gNextRawFT4->xy1;
        *(u32 *)&t->xy2 = *(u32 *)&gNextRawFT4->xy2;
        if (gOtz < 0x58) {
            gOtz = 0x58;
        }
        SetPolyFT3(t);
        SetShadeTex(t, 1);
        AddPrim(gCurOt + (gOtz >> 3), t++);
        gNextPrim = t;
        break;
    case 0:
        splitQuadCenter((POLY_FT4 *)gNextRawFT4, (POLY_FT4 *)(gNextRawFT4 + 1));
        if (gOtz < 0x58) {
            gOtz = 0x58;
        }
        AddPrim(gCurOt + (gOtz >> 3), gNextRawFT4++);
        AddPrim(gCurOt + (gOtz >> 3), gNextRawFT4++);
        break;
    }
}

void drawModelQuadSemi(Unk80020030_Prim *f) {
    PackedFT4 *prim = gNextPrim;
    u16 *tex;

    RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &gGteP, &gGteFlag);
    if (!(gGteFlag & ~0x1FFF) && gOtz >= 0x40 && (u8 *)gNextPrim - gPrimStart <= 0xD7D7) {
        tex = (u16 *)((u8 *)gTexInfo + f->tex);
        *(u32 *)&prim->uv0 = *(u32 *)tex;
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->uv3 = tex[6];
        ReadSZfifo4(&gSz0, &gSz1, &gSz2, &gSz3);
        if (gSz1 > gSz0) {
            gSz0 = gSz1;
        }
        if (gSz2 > gSz0) {
            gSz0 = gSz2;
        }
        if (gSz3 > gSz0) {
            gSz0 = gSz3;
        }
        gOtz = gSz0 >> 2;
        SetPolyFT4(prim);
        SetShadeTex(prim, 1);
        SetSemiTrans(prim, 1);
        AddPrim(gCurOt + (gOtz >> 3), prim++);
        gNextPrim = prim;
    }
}

void drawQuadTwoSidedFront(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    gOtz = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gGteFlag);
    if (!(gGteFlag & ~0x1FFF) && gOtz > 0) {
        prim = gNextRawFT4;
        tex = (u16 *)((u8 *)gTexInfo + f->tex);
        *(u32 *)&prim->uv0 = *(u32 *)tex;
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
        prim->uv2 = tex[4];
        prim->uv3 = tex[6];
        if (gOtz > 0x40) {
            gNextRawFT4 = prim + 1;
            AddPrim(gCurOt + ((gOtz - 0x40) >> 3), prim);
        }
    }
}

void drawQuadFront(Unk8002B728_Face *f) {
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gOtz, &gGteFlag) > 0 && !(gGteFlag & ~0x1FFF) && gOtz > 0) {
        tex = (u16 *)((u8 *)gTexInfo + f->tex);
        *(u32 *)&gNextRawFT4->uv0 = *(u32 *)tex;
        *(u32 *)&gNextRawFT4->uv1 = *(u32 *)(tex + 18);
        gNextRawFT4->uv2 = tex[4];
        gNextRawFT4->uv3 = tex[6];
        SetPolyFT4(gNextRawFT4);
        SetShadeTex(gNextRawFT4, 1);
        if (gOtz > 0x40) {
            AddPrim(gCurOt + ((gOtz - 0x40) >> 3), gNextRawFT4++);
        }
    }
}

void drawMirrorQuadFront(Unk8002B728_Face *f) {
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gOtz, &gGteFlag) > 0 && !(gGteFlag & ~0x1FFF) && gOtz > 0) {
        tex = (u16 *)((u8 *)gTexInfo + f->tex);
        gNextRawFT4->uv1 = tex[0];
        gNextRawFT4->uv0 = tex[2];
        gNextRawFT4->uv3 = tex[4];
        gNextRawFT4->uv2 = tex[6];
        gNextRawFT4->tpage = tex[3];
        gNextRawFT4->clut = tex[1];
        SetPolyFT4(gNextRawFT4);
        SetShadeTex(gNextRawFT4, 1);
        if (gOtz > 0x40) {
            AddPrim(gCurOt + ((gOtz - 0x40) >> 3), gNextRawFT4++);
        }
    }
}

void drawQuadTwoSidedFront2(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    gOtz = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gGteFlag);
    if (!(gGteFlag & ~0x1FFF) && gOtz > 0) {
        prim = gNextRawFT4;
        tex = (u16 *)((u8 *)gTexInfo + f->tex);
        *(u32 *)&prim->uv0 = *(u32 *)tex;
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
        prim->uv2 = tex[4];
        prim->uv3 = tex[6];
        if (gOtz > 0x40) {
            gNextRawFT4 = prim + 1;
            AddPrim(gCurOt + ((gOtz - 0x40) >> 3), prim);
        }
    }
}

void drawTriTwoSidedFront(Unk8002B728_Face *f) {
    PackedFT3 *prim = gNextPrim;
    u16 *tex;

    gOtz = RotTransPers3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &gGteP, &gGteFlag);
    if (!(gGteFlag & ~0x1FFF) && gOtz > 0) {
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
        }
        gNextPrim = prim;
    }
}

void drawTriFront(Unk8002B728_Face *f) {
    PackedFT3 *prim = gNextPrim;
    u16 *tex;

    if (RotNclip3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &gGteP, &gOtz, &gGteFlag) > 0 && !(gGteFlag & ~0x1FFF) && gOtz > 0) {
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
        }
        gNextPrim = prim;
    }
}

void drawFlippedTriTwoSidedFront(Unk8002B728_Face *f) {
    PackedFT3 *prim = gNextPrim;
    u16 *tex;

    gOtz = RotTransPers3(f->v[0], f->v[1], f->v[2], &prim->xy0, &prim->xy1, &prim->xy2, &gGteP, &gGteFlag);
    if (!(gGteFlag & ~0x1FFF) && gOtz > 0) {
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
        }
        gNextPrim = prim;
    }
}

void drawFlippedTriFront(Unk8002B728_Face *f) {
    PackedFT3 *prim = gNextPrim;
    u16 *tex;

    if (RotNclip3(f->v[0], f->v[1], f->v[2], &prim->xy0, &prim->xy1, &prim->xy2, &gGteP, &gOtz, &gGteFlag) > 0 && !(gGteFlag & ~0x1FFF) && gOtz > 0) {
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
        }
        gNextPrim = prim;
    }
}

void func_80031B94(void) {
}
