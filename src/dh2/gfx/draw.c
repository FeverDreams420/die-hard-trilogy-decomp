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

extern s16 D_800BD974[];
extern s16 D_800B6E20;
extern s16 D_800B73E0;
extern u8 D_801F635C[];

Unk8002B728_Face *func_80027F18(u8 n, Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    while (n--) {
        if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0) {
            prim = D_800B6B90;
            tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
            prim->uv0 = tex[0];
            *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
            *(s16 *)&prim->uv2 = tex[4];
            *(s16 *)&prim->uv3 = tex[6];
            D_800B6B90 = prim + 1;
            prim->clut = tex[(f->clut >> 8) + 22];
            AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim);
        }
        f++;
    }
    return f;
}

Unk8002B728_Face *func_80028068(u8 n, Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    while (n--) {
        if (RotNclip4(f->v[0], f->v[1], f->v[2], f->v[3], &D_800B6B90->xy2, &D_800B6B90->xy3, &D_800B6B90->xy1, &D_800B6B90->xy0, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0) {
            prim = D_800B6B90;
            tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
            prim->uv0 = tex[0];
            *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
            *(s16 *)&prim->uv2 = tex[4];
            *(s16 *)&prim->uv3 = tex[6];
            D_800B6B90 = prim + 1;
            prim->clut = tex[(f->clut >> 8) + 22];
            AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim);
        }
        f++;
    }
    return f;
}

Unk8002B728_Face *func_800281B8(u8 n, Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    while (n--) {
        D_800B6F30 = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B7198);
        prim = D_800B6B90;
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[6];
        D_800B6B90 = prim + 1;
        prim->clut = tex[(f->clut >> 8) + 22];
        AddPrim(D_800B7018 + ((D_800B6F30 + 0x200) >> 3), prim);
        f++;
    }
    return f;
}

void func_800282F4(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0) {
        prim = D_800B6B90;
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[6];
        D_800B6B90 = prim + 1;
        prim->clut = tex[(f->clut >> 8) + 22];
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim);
    }
}

extern s32 D_800B6DA0;
extern s32 D_800B6DA8;
extern s32 D_800B6DB0;

extern void func_80085190(s32 *sz0, s32 *sz1, s32 *sz2);

void func_80028408(Unk8002B728_Face *f) {
    PackedFT3 *prim = D_800B7140;
    PackedFT3 *start = prim;
    u16 *tex;

    if ((u8 *)prim - D_800B70A8 > 0xD7DF) {
        return;
    }
    if (RotNclip3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0) {
        func_80085190(&D_800B6DA0, &D_800B6DA8, &D_800B6DB0);
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->clut = tex[(f->clut >> 8) + 22];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        if (D_800B6DA8 < D_800B6DA0) {
            D_800B6DA0 = D_800B6DA8;
        }
        if (D_800B6DB0 < D_800B6DA0) {
            D_800B6DA0 = D_800B6DB0;
        }
        D_800B6F30 = (D_800B6DA0 >> 2) - 0x80;
        if (D_800B6F30 > 0) {
            prim++;
            AddPrim(D_800B7018 + (D_800B6F30 >> 3), start);
            D_800B7140 = prim;
        }
    }
}

void func_800285C8(Unk8002B728_Face *f) {
    PackedFT3 *prim = D_800B7140;
    PackedFT3 *start = prim;
    u16 *tex;

    if ((u8 *)prim - D_800B70A8 > 0xD7DF) {
        return;
    }
    if (RotNclip3(f->v[0], f->v[1], f->v[2], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0 && !(D_800B7198 & ~0x1FFF)) {
        func_80085190(&D_800B6DA0, &D_800B6DA8, &D_800B6DB0);
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->clut = tex[(f->clut >> 8) + 22];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        if (D_800B6DA8 < D_800B6DA0) {
            D_800B6DA0 = D_800B6DA8;
        }
        if (D_800B6DB0 < D_800B6DA0) {
            D_800B6DA0 = D_800B6DB0;
        }
        D_800B6F30 = (D_800B6DA0 >> 2) - 0x80;
        if (D_800B6F30 >= 0x80 && D_800B6F30 < 0x1771) {
            prim++;
            AddPrim(D_800B7018 + (D_800B6F30 >> 3), start);
            D_800B7140 = prim;
        }
    }
}

extern s32 D_800B6DB8;

extern void func_800851B0(s32 *sz0, s32 *sz1, s32 *sz2, s32 *sz3);

void func_800287A8(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0) {
        func_800851B0(&D_800B6DA0, &D_800B6DA8, &D_800B6DB0, &D_800B6DB8);
        prim = D_800B6B90;
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[6];
        prim->clut = tex[(f->clut >> 8) + 22];
        if (D_800B6DA8 < D_800B6DA0) {
            D_800B6DA0 = D_800B6DA8;
        }
        if (D_800B6DB0 < D_800B6DA0) {
            D_800B6DA0 = D_800B6DB0;
        }
        if (D_800B6DB8 < D_800B6DA0) {
            D_800B6DA0 = D_800B6DB8;
        }
        D_800B6F30 = (D_800B6DA0 >> 2) - 0x80;
        if (D_800B6F30 > 0) {
            D_800B6B90 = prim + 1;
            AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim);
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

void func_80028978(Unk8002B728_Face *f) {
    u32 pos = (u16)f->v[0]->vx + (u16)f->v[0]->vz;
    s16 phase = (D_800B6CC8 >> 3) & 7;
    POLY_FT4 *prim = D_800B7140;
    POLY_FT4 *start = prim;
    s32 cell;
    s16 c;
    s16 cx;
    s16 cy;
    s16 w;
    POLY_FT4 *q;
    u16 *tex;
    Unk8015EB78 *e;

    if ((u8 *)prim - D_800B70A8 > 0xD75F) {
        return;
    }
    cell = (pos >> 10) & 7;
    c = 0x81 - ((D_800B6CC8 & 7) << 4);
    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0 && !(D_800B7198 & ~0x1FFF) && D_800B6F30 >= 0x80 && D_800B6F30 <= 6000) {
        q = (POLY_FT4 *)D_800B6B90;
        e = D_8015EB78;
        tex = (u16 *)(f->tex + (s32)e);
        *(u16 *)&q->u0 = tex[0];
        *(u32 *)&q->u1 = *(u32 *)(tex + 18);
        *(u16 *)&q->u2 = tex[4];
        *(u16 *)&q->u3 = tex[6];
        q->clut = tex[D_801F635C[(D_800B6F30 >> 7) + (f->clut & 0x700)]];
        cx = (q->x0 + q->x1 + q->x2 + q->x3) >> 2;
        cy = (q->y0 + q->y1 + q->y2 + q->y3) >> 2;
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
        if (phase == cell) {
            w = D_800B71C0 * 128 / D_800B6F30;
            if (w < 2) {
                w = 2;
            }
            prim->x0 = prim->x2 = cx - w;
            prim->x1 = prim->x3 = w + cx;
            prim->y0 = prim->y1 = cy - w;
            prim->y2 = prim->y3 = w + cy;
            tex = (u16 *)&D_8015EB78[68];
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
            D_800B6F30 -= 0x100;
            prim++;
            if (D_800B6F30 > 8) {
                AddPrim(D_800B7018 + (D_800B6F30 >> 3), start);
                D_800B7140 = prim;
            }
        }
    }
}

void func_80028CF0(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0 && !(D_800B7198 & ~0x1FFF) && D_800B6F30 >= 0x80 && D_800B6F30 < 0x1771) {
        prim = D_800B6B90;
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        prim->uv1 = tex[0];
        prim->uv0 = tex[2];
        *(s16 *)&prim->uv3 = tex[4];
        *(s16 *)&prim->uv2 = tex[6];
        prim->tpage = tex[3];
        D_800B6B90 = prim + 1;
        prim->clut = tex[(f->clut >> 8) + 22];
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim);
    }
}

void func_80028E40(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    if (RotNclip4(f->v[0], f->v[1], f->v[2], f->v[3], &D_800B6B90->xy2, &D_800B6B90->xy3, &D_800B6B90->xy1, &D_800B6B90->xy0, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0) {
        prim = D_800B6B90;
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        prim->uv1 = tex[0];
        prim->uv0 = tex[2];
        *(s16 *)&prim->uv3 = tex[4];
        *(s16 *)&prim->uv2 = tex[6];
        prim->tpage = tex[3];
        D_800B6B90 = prim + 1;
        prim->clut = tex[(f->clut >> 8) + 22];
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim);
    }
}

void func_80028F60(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    D_800B6F30 = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B7198);
    prim = D_800B6B90;
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[6];
    D_800B6B90 = prim + 1;
    prim->clut = tex[(f->clut >> 8) + 22];
    AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim);
}

void func_80029064(Unk8002B728_Face *f) {
    PackedFT4 *prim = D_800B7140;
    u16 *tex;

    if ((u8 *)prim - D_800B70A8 > 0xD75F) {
        return;
    }
    RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &D_800B6A90, &D_800B7198);
    if (!(D_800B7198 & ~0x1FFF)) {
        func_800851B0(&D_800B6DA0, &D_800B6DA8, &D_800B6DB0, &D_800B6DB8);
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->uv3 = tex[6];
        prim->clut = tex[(f->clut >> 8) + 22];
        SetPolyFT4(prim);
        SetShadeTex(prim, 1);
        SetSemiTrans(prim, 1);
        if (func_80086B40(prim->xy0, prim->xy1, prim->xy3) < 0) {
            if (D_800B6DA8 > D_800B6DA0) {
                D_800B6DA0 = D_800B6DA8;
            }
            if (D_800B6DB0 > D_800B6DA0) {
                D_800B6DA0 = D_800B6DB0;
            }
            if (D_800B6DB8 > D_800B6DA0) {
                D_800B6DA0 = D_800B6DB8;
            }
            D_800B6F30 = (D_800B6DA0 >> 2) + 0x40;
        } else {
            if (D_800B6DA8 < D_800B6DA0) {
                D_800B6DA0 = D_800B6DA8;
            }
            if (D_800B6DB0 < D_800B6DA0) {
                D_800B6DA0 = D_800B6DB0;
            }
            if (D_800B6DB8 < D_800B6DA0) {
                D_800B6DA0 = D_800B6DB8;
            }
            D_800B6F30 = D_800B6DA0 >> 2;
        }
        if (D_800B6F30 > 0 && D_800B6F30 < 0x1771) {
            AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim++);
            D_800B7140 = prim;
        }
    }
}

void func_80029334(Unk8002B728_Face *f) {
    PackedFT4 *prim = D_800B7140;
    PackedFT4 *start = prim;
    u16 *tex;

    if ((u8 *)prim - D_800B70A8 > 0xD75F) {
        return;
    }
    RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &D_800B6A90, &D_800B7198);
    if (!(D_800B7198 & ~0x1FFF)) {
        func_800851B0(&D_800B6DA0, &D_800B6DA8, &D_800B6DB0, &D_800B6DB8);
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->uv3 = tex[6];
        prim->clut = tex[(f->clut >> 8) + 22];
        SetPolyFT4(prim);
        SetShadeTex(prim, 1);
        SetSemiTrans(prim, 1);
        if (D_800B6DA8 < D_800B6DA0) {
            D_800B6DA0 = D_800B6DA8;
        }
        if (D_800B6DB0 < D_800B6DA0) {
            D_800B6DA0 = D_800B6DB0;
        }
        if (D_800B6DB8 < D_800B6DA0) {
            D_800B6DA0 = D_800B6DB8;
        }
        D_800B6F30 = D_800B6DA0 >> 2;
        if (D_800B6F30 > 0 && D_800B6F30 < 0x1771) {
            prim++;
            AddPrim(D_800B7018 + (D_800B6F30 >> 3), start);
            D_800B7140 = prim;
        }
    }
}

extern void SetPolyGT4(void *p);

void func_80029558(Unk8002B728_Face *f) {
    POLY_GT4 *prim = (POLY_GT4 *)D_800B7140;
    u16 *tex;
    s16 c;

    if ((u8 *)prim - D_800B70A8 > 0xD7D7) {
        if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &prim->x0, &prim->x1, &prim->x3, &prim->x2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0 && !(D_800B7198 & ~0x1FFF) && D_800B6F30 >= 0x80 && D_800B6F30 <= 6000) {
            tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
            *(u16 *)&prim->u0 = tex[0];
            *(u32 *)&prim->u1 = *(u32 *)(tex + 2);
            *(u16 *)&prim->u2 = tex[4];
            *(u16 *)&prim->u3 = tex[6];
            prim->clut = tex[(f->clut >> 8) + 22];
            SetPolyGT4(prim);
            c = f->v[0]->pad;
            if (c < 0x80) {
                prim->r2 = (D_800982E4[(D_800B6CC8 << 6) & 0xFFF] >> 7) + 0x40;
                prim->g2 = c;
                prim->b2 = c;
            } else {
                prim->r2 = c;
                prim->g2 = c;
                prim->b2 = c;
            }
            c = f->v[1]->pad;
            if (c < 0x80) {
                prim->r3 = (D_800982E4[(D_800B6CC8 << 5) & 0xFFF] >> 7) + 0x40;
                prim->g3 = c;
                prim->b3 = c;
            } else {
                prim->r3 = c;
                prim->g3 = c;
                prim->b3 = c;
            }
            c = f->v[2]->pad;
            if (c < 0x80) {
                prim->r1 = (D_800982E4[(D_800B6CC8 << 4) & 0xFFF] >> 7) + 0x40;
                prim->g1 = c;
                prim->b1 = c;
            } else {
                prim->r1 = c;
                prim->g1 = c;
                prim->b1 = c;
            }
            c = f->v[3]->pad;
            if (c < 0x80) {
                prim->r0 = (D_800982E4[(D_800B6CC8 << 3) & 0xFFF] >> 7) + 0x40;
                prim->g0 = c;
                prim->b0 = c;
            } else {
                prim->r0 = c;
                prim->g0 = c;
                prim->b0 = c;
            }
            AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim++);
            D_800B7140 = (PackedFT4 *)prim;
        }
    }
}

void func_80029868(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B7198);
    prim = D_800B6B90;
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[6];
    prim->clut = tex[(f->clut >> 8) + 22];
    D_800B6B90 = prim + 1;
    AddPrim(D_800B7018 + 0x300, prim);
}

void func_80029960(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0) {
        prim = D_800B6B90;
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[6];
        prim->clut = tex[(f->clut >> 8) + 22];
        D_800B6B90 = prim + 1;
        AddPrim(D_800B7018 + 0x300, prim);
    }
}

void func_80029A6C(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    D_800B6F30 = RotTransPers4(f->v[2], f->v[3], f->v[0], f->v[1], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B7198);
    prim = D_800B6B90;
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[6];
    D_800B6B90 = prim + 1;
    prim->clut = tex[(f->clut >> 8) + 22];
    AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim);
}

void func_80029B70(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    D_800B6F30 = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B7198);
    prim = D_800B6B90;
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[6];
    D_800B6B90 = prim + 1;
    prim->clut = tex[(f->clut >> 8) + 22];
    AddPrim(D_800B7018 + ((D_800B6F30 + 0x200) >> 3), prim);
}

void func_80029C74(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    D_800B6F30 = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B7198);
    prim = D_800B6B90;
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv1 = tex[0];
    prim->uv0 = tex[2];
    *(s16 *)&prim->uv3 = tex[4];
    *(s16 *)&prim->uv2 = tex[6];
    prim->tpage = tex[3];
    D_800B6B90 = prim + 1;
    prim->clut = tex[(f->clut >> 8) + 22];
    AddPrim(D_800B7018 + ((D_800B6F30 + 0x200) >> 3), prim);
}

extern s16 D_800B73E0;

void func_80029D84(Unk8002B728_Face *f) {
    POLY_FT4 *prim;
    u16 *tex;
    u8 v;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0) {
        func_800851B0(&D_800B6DA0, &D_800B6DA8, &D_800B6DB0, &D_800B6DB8);
        prim = (POLY_FT4 *)D_800B6B90;
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        *(u16 *)&prim->u0 = tex[0];
        *(u32 *)&prim->u1 = *(u32 *)(tex + 18);
        *(u16 *)&prim->u2 = tex[4];
        *(u16 *)&prim->u3 = tex[6];
        prim->clut = tex[(f->clut >> 8) + 22];
        v = prim->v1 | D_800B73E0;
        prim->v1 = v;
        prim->v0 = v;
        prim->v3 = v + 0x1F;
        prim->v2 = v + 0x1F;
        if (D_800B6DA8 < D_800B6DA0) {
            D_800B6DA0 = D_800B6DA8;
        }
        if (D_800B6DB0 < D_800B6DA0) {
            D_800B6DA0 = D_800B6DB0;
        }
        if (D_800B6DB8 < D_800B6DA0) {
            D_800B6DA0 = D_800B6DB8;
        }
        D_800B6F30 = D_800B6DA0 >> 2;
        if (!(D_800B7198 & ~0x1FFF) && D_800B6F30 > 0 && D_800B6F30 < 0x1771) {
            AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
        }
    }
}

void func_80029F98(Unk8002B728_Face *f) {
    POLY_FT4 *prim;
    u16 *tex;
    u8 v;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0) {
        func_800851B0(&D_800B6DA0, &D_800B6DA8, &D_800B6DB0, &D_800B6DB8);
        prim = (POLY_FT4 *)D_800B6B90;
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        *(u16 *)&prim->u0 = tex[0];
        *(u32 *)&prim->u1 = *(u32 *)(tex + 18);
        *(u16 *)&prim->u2 = tex[4];
        *(u16 *)&prim->u3 = tex[6];
        prim->clut = tex[(f->clut >> 8) + 22];
        v = prim->v1 | D_800B73E0;
        prim->v1 = v;
        prim->v0 = v;
        prim->v3 = v + 0x1F;
        prim->v2 = v + 0x1F;
        if (D_800B6DA8 > D_800B6DA0) {
            D_800B6DA0 = D_800B6DA8;
        }
        if (D_800B6DB0 > D_800B6DA0) {
            D_800B6DA0 = D_800B6DB0;
        }
        if (D_800B6DB8 > D_800B6DA0) {
            D_800B6DA0 = D_800B6DB8;
        }
        D_800B6F30 = (D_800B6DA0 >> 2) + 0x80;
        if (!(D_800B7198 & ~0x1FFF) && D_800B6F30 > 0 && D_800B6F30 < 0x1771) {
            AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
        }
    }
}

void func_8002A1B0(Unk8002B728_Face *f) {
    POLY_FT4 *prim;
    u16 *tex;
    u8 v;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0) {
        func_800851B0(&D_800B6DA0, &D_800B6DA8, &D_800B6DB0, &D_800B6DB8);
        prim = (POLY_FT4 *)D_800B6B90;
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        *(u16 *)&prim->u0 = tex[0];
        *(u32 *)&prim->u1 = *(u32 *)(tex + 18);
        *(u16 *)&prim->u2 = tex[4];
        *(u16 *)&prim->u3 = tex[6];
        prim->clut = tex[(f->clut >> 8) + 22];
        v = prim->v1 | (0x1F - D_800B73E0);
        prim->v1 = v;
        prim->v0 = v;
        prim->v3 = v + 0x1F;
        prim->v2 = v + 0x1F;
        if (D_800B6DA8 < D_800B6DA0) {
            D_800B6DA0 = D_800B6DA8;
        }
        if (D_800B6DB0 < D_800B6DA0) {
            D_800B6DA0 = D_800B6DB0;
        }
        if (D_800B6DB8 < D_800B6DA0) {
            D_800B6DA0 = D_800B6DB8;
        }
        D_800B6F30 = D_800B6DA0 >> 2;
        if (!(D_800B7198 & ~0x1FFF) && D_800B6F30 > 0 && D_800B6F30 < 0x1771) {
            AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
        }
    }
}

void func_8002A3CC(Unk8002B728_Face *f) {
    POLY_G4 *prim = D_800B7140;
    POLY_G4 *start = prim;
    u16 *tex;
    s16 c;
    s16 c2;
    s16 w;

    if ((u8 *)prim - D_800B70A8 > 0xD76F) {
        return;
    }
    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0 && !(D_800B7198 & ~0x1FFF) && D_800B6F30 >= 0x100 && D_800B6F30 <= 6000) {
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        D_800B6B90->uv0 = tex[0];
        *(u32 *)&D_800B6B90->uv1 = *(u32 *)(tex + 18);
        D_800B6B90->uv2 = tex[4];
        D_800B6B90->uv3 = tex[6];
        D_800B6B90->clut = tex[(f->clut >> 8) + 22];
        c = func_800754C8(0x20) + 0xBE;
        c2 = func_800754C8(0x20) + 0x64;
        D_800B72E8.vx = (((POLY_FT4 *)D_800B6B90)->x0 + ((POLY_FT4 *)D_800B6B90)->x3) >> 1;
        D_800B72E8.vy = (((POLY_FT4 *)D_800B6B90)->y0 + ((POLY_FT4 *)D_800B6B90)->y3) >> 1;
        w = D_800B71C0 * 48 / D_800B6F30;
        D_800B72E8.vy += w;
        prim->x0 = D_800B72E8.vx - (w >> 1);
        prim->x1 = D_800B72E8.vx;
        prim->x2 = D_800B72E8.vx - (w << 1);
        prim->x3 = D_800B72E8.vx;
        prim->y0 = D_800B72E8.vy - w;
        prim->y1 = D_800B72E8.vy - w;
        prim->y2 = D_800B72E8.vy + (w << 2);
        prim->y3 = D_800B72E8.vy + (w << 2);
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
        AddPrim(D_800B7018 + (D_800B6F30 >> 3) - 32, start);
        prim->x0 = D_800B72E8.vx + (w >> 1);
        prim->x1 = D_800B72E8.vx;
        prim->x2 = D_800B72E8.vx + (w << 1);
        prim->x3 = D_800B72E8.vx;
        prim->y0 = D_800B72E8.vy - w;
        prim->y1 = D_800B72E8.vy - w;
        prim->y2 = D_800B72E8.vy + (w << 2);
        prim->y3 = D_800B72E8.vy + (w << 2);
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
        AddPrim(D_800B7018 + (D_800B6F30 >> 3) - 32, prim++);
        SetDrawMode((DR_MODE *)prim, 1, 1, D_8015EB78[0].tpage1, 0);
        AddPrim(D_800B7018 + (D_800B6F30 >> 3) - 32, prim);
        D_800B7140 = (u8 *)prim + sizeof(DR_MODE);
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
    }
}

void func_8002A86C(Unk8002B728_Face *f) {
    POLY_G4 *prim = D_800B7140;
    POLY_G4 *start = prim;
    u16 *tex;
    s16 c;
    s16 w;

    if ((u8 *)prim - D_800B70A8 > 0xD76F) {
        return;
    }
    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0 && !(D_800B7198 & ~0x1FFF) && D_800B6F30 >= 0x80 && D_800B6F30 <= 6000) {
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        D_800B6B90->uv0 = tex[0];
        *(u32 *)&D_800B6B90->uv1 = *(u32 *)(tex + 18);
        D_800B6B90->uv2 = tex[4];
        D_800B6B90->uv3 = tex[6];
        D_800B6B90->clut = tex[(f->clut >> 8) + 22];
        c = func_800754C8(8) + 0x28;
        func_800754C8(8);
        D_800B72E8.vx = (((POLY_FT4 *)D_800B6B90)->x0 + ((POLY_FT4 *)D_800B6B90)->x3) >> 1;
        D_800B72E8.vy = (((POLY_FT4 *)D_800B6B90)->y0 + ((POLY_FT4 *)D_800B6B90)->y3) >> 1;
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
        w = D_800B71C0 * 48 / D_800B6F30;
        prim->x0 = D_800B72E8.vx - (w >> 1);
        prim->x1 = D_800B72E8.vx;
        prim->x2 = D_800B72E8.vx - (w << 2);
        prim->x3 = D_800B72E8.vx;
        prim->y0 = D_800B72E8.vy;
        prim->y1 = D_800B72E8.vy;
        prim->y2 = D_800B72E8.vy + w * 4;
        prim->y3 = D_800B72E8.vy + w * 4;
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
        AddPrim(D_800B7018 + (D_800B6F30 >> 3) - 8, start);
        prim->x0 = D_800B72E8.vx + (w >> 1);
        prim->x1 = D_800B72E8.vx;
        prim->x2 = D_800B72E8.vx + (w << 2);
        prim->x3 = D_800B72E8.vx;
        prim->y0 = D_800B72E8.vy;
        prim->y1 = D_800B72E8.vy;
        prim->y2 = D_800B72E8.vy + w * 4;
        prim->y3 = D_800B72E8.vy + w * 4;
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
        AddPrim(D_800B7018 + (D_800B6F30 >> 3) - 8, prim++);
        SetDrawMode((DR_MODE *)prim, 1, 1, D_8015EB78[0].tpage1, 0);
        AddPrim(D_800B7018 + (D_800B6F30 >> 3) - 8, prim);
        D_800B7140 = (u8 *)prim + sizeof(DR_MODE);
    }
}

void func_8002ACD0(Unk8002B728_Face *f) {
    POLY_G4 *prim = D_800B7140;
    POLY_G4 *start = prim;
    u16 *tex;
    s16 c;
    s16 c2;
    s16 w;

    if ((u8 *)prim - D_800B70A8 > 0xD76F) {
        return;
    }
    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0 && !(D_800B7198 & ~0x1FFF)) {
        if (D_800B6F30 > 6000) {
            return;
        }
        if (D_800B6F30 < 0x100) {
            return;
        }
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        D_800B6B90->uv0 = tex[0];
        *(u32 *)&D_800B6B90->uv1 = *(u32 *)(tex + 18);
        D_800B6B90->uv2 = tex[4];
        D_800B6B90->uv3 = tex[6];
        D_800B6B90->clut = tex[(f->clut >> 8) + 22];
        if ((s16)func_800754C8(2) == 0) {
            c = func_800754C8(0x40) + 0x14;
            c2 = func_800754C8(0xA) + 0xA;
            D_800B72E8.vx = (((POLY_FT4 *)D_800B6B90)->x0 + ((POLY_FT4 *)D_800B6B90)->x3) >> 1;
            D_800B72E8.vy = (((POLY_FT4 *)D_800B6B90)->y0 + ((POLY_FT4 *)D_800B6B90)->y3) >> 1;
            w = D_800B71C0 * 48 / D_800B6F30;
            D_800B72E8.vy += w;
            prim->x0 = D_800B72E8.vx - (w >> 1);
            prim->x1 = D_800B72E8.vx;
            prim->x2 = D_800B72E8.vx - (w << 1);
            prim->x3 = D_800B72E8.vx;
            prim->y0 = D_800B72E8.vy - w;
            prim->y1 = D_800B72E8.vy - w;
            prim->y2 = D_800B72E8.vy + (w << 2);
            prim->y3 = D_800B72E8.vy + (w << 2);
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
            AddPrim(D_800B7018 + (D_800B6F30 >> 3) - 32, start);
            prim->x0 = D_800B72E8.vx + (w >> 1);
            prim->x1 = D_800B72E8.vx;
            prim->x2 = D_800B72E8.vx + (w << 1);
            prim->x3 = D_800B72E8.vx;
            prim->y0 = D_800B72E8.vy - w;
            prim->y1 = D_800B72E8.vy - w;
            prim->y2 = D_800B72E8.vy + (w << 2);
            prim->y3 = D_800B72E8.vy + (w << 2);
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
            AddPrim(D_800B7018 + (D_800B6F30 >> 3) - 32, prim++);
            SetDrawMode((DR_MODE *)prim, 1, 1, D_8015EB78[0].tpage1, 0);
            AddPrim(D_800B7018 + (D_800B6F30 >> 3) - 32, prim);
            D_800B7140 = (u8 *)prim + sizeof(DR_MODE);
        }
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
    }
}

void func_8002B188(Unk8002B728_Face *f) {
    POLY_G4 *prim = D_800B7140;
    POLY_G4 *start = prim;
    u16 *tex;
    s16 c;
    s16 w;

    if ((u8 *)prim - D_800B70A8 > 0xD76F) {
        return;
    }
    RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B7198);
    if (!(D_800B7198 & ~0x1FFF) && D_800B6F30 >= 0x100 && D_800B6F30 <= 6000) {
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        D_800B6B90->uv0 = tex[0];
        *(u32 *)&D_800B6B90->uv1 = *(u32 *)(tex + 18);
        D_800B6B90->uv2 = tex[4];
        D_800B6B90->uv3 = tex[6];
        D_800B6B90->clut = tex[(f->clut >> 8) + 22];
        c = func_800754C8(0x20) + 0x78;
        w = D_800B71C0 * 48 / D_800B6F30;
        D_800B72E8.vx = (((POLY_FT4 *)D_800B6B90)->x0 + ((POLY_FT4 *)D_800B6B90)->x3) >> 1;
        D_800B72E8.vy = (((POLY_FT4 *)D_800B6B90)->y0 + ((POLY_FT4 *)D_800B6B90)->y3) >> 1;
        prim->x0 = D_800B72E8.vx - (w >> 1);
        prim->x1 = D_800B72E8.vx;
        prim->x2 = D_800B72E8.vx - (w << 1);
        prim->x3 = D_800B72E8.vx;
        prim->y0 = D_800B72E8.vy;
        prim->y1 = D_800B72E8.vy;
        prim->y2 = D_800B72E8.vy - w * 8;
        prim->y3 = D_800B72E8.vy - w * 9;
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
        AddPrim(D_800B7018 + (D_800B6F30 >> 3) - 32, start);
        prim->x0 = D_800B72E8.vx + (w >> 1);
        prim->x1 = D_800B72E8.vx;
        prim->x2 = D_800B72E8.vx + (w << 1);
        prim->x3 = D_800B72E8.vx;
        prim->y0 = D_800B72E8.vy;
        prim->y1 = D_800B72E8.vy;
        prim->y2 = D_800B72E8.vy - w * 8;
        prim->y3 = D_800B72E8.vy - w * 9;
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
        AddPrim(D_800B7018 + (D_800B6F30 >> 3) - 32, prim++);
        SetDrawMode((DR_MODE *)prim, 1, 1, D_8015EB78[0].tpage1, 0);
        AddPrim(D_800B7018 + (D_800B6F30 >> 3) - 32, prim);
        D_800B7140 = (u8 *)prim + sizeof(DR_MODE);
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
    }
}

void func_8002B61C(Unk8002B728_Face *f) {
    PackedFT3 *prim = D_800B7140;
    u16 *tex;

    D_800B6F30 = RotTransPers3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B6A90, &D_800B7198);
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    prim->uv2 = tex[4];
    prim->clut = tex[(f->clut >> 8) + 22];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    AddPrim(D_800B7018 + ((D_800B6F30 + 64) >> 3), prim++);
    D_800B7140 = prim;
}

void func_8002B728(Unk8002B728_Face *f) {
    PackedFT4 *prim = D_800B7140;
    PackedFT4 *q = D_800B6B90;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &q->xy0, &q->xy1, &q->xy3, &q->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0) {
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
        prim->uv2 = tex[4];
        prim->uv3 = tex[6];
        prim->clut = tex[(f->clut >> 8) + 22];
        SetPolyFT4(prim);
        SetShadeTex(prim, 1);
        SetSemiTrans(prim, 1);
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim++);
        D_800B7140 = prim;
    }
}

void func_8002B86C(Unk8002B728_Face *f) {
    PackedFT3 *prim = D_800B7140;
    u16 *tex;

    D_800B6F30 = RotTransPers3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B6A90, &D_800B7198);
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    prim->uv2 = tex[4];
    prim->clut = tex[(f->clut >> 8) + 22];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim++);
    D_800B7140 = prim;
}

void func_8002B974(Unk8002B728_Face *f) {
    PackedFT3 *prim = D_800B7140;
    u16 *tex;

    if (RotNclip3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0) {
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->clut = tex[(f->clut >> 8) + 22];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim++);
        D_800B7140 = prim;
    }
}

void func_8002BA84(Unk8002B728_Face *f) {
    PackedFT3 *prim = D_800B7140;
    u16 *tex;

    D_800B6F30 = RotTransPers3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B6A90, &D_800B7198);
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    prim->uv2 = tex[4];
    prim->clut = tex[(f->clut >> 8) + 22];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    SetSemiTrans(prim, 1);
    AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim++);
    D_800B7140 = prim;
}

void func_8002BB98(Unk8002B728_Face *f) {
    PackedFT3 *prim = D_800B7140;
    u16 *tex;

    if (RotNclip3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0) {
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->clut = tex[(f->clut >> 8) + 22];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        SetSemiTrans(prim, 1);
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim++);
        D_800B7140 = prim;
    }
}

void func_8002BCB4(void) {
}

extern s16 D_800B6E20;

void func_8002BCBC(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0 && !(D_800B7198 & ~0x1FFF)) {
        prim = D_800B6B90;
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex + D_800B6E20);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[6];
        D_800B6B90 = prim + 1;
        prim->clut = tex[(f->clut >> 8) + 22];
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim);
    }
}

void func_8002BDF4(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0) {
        prim = D_800B6B90;
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex + D_800BD974[f->tex & 7]);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[6];
        D_800B6B90 = prim + 1;
        prim->clut = tex[(f->clut >> 8) + 22];
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim);
    }
}

void func_8002BF28(Unk8002B728_Face *f) {
    POLY_FT4 *prim = D_800B7140;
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

    if ((u8 *)prim - D_800B70A8 > 0xD7D7) {
        return;
    }
    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0) {
        tex = (u16 *)(f->tex + (s32)D_8015EB78);
        q = (POLY_FT4 *)D_800B6B90;
        *(u16 *)&q->u0 = tex[0];
        *(u32 *)&q->u1 = *(u32 *)(tex + 18);
        *(u16 *)&q->u2 = tex[4];
        cx = (q->x0 + q->x1 + q->x2 + q->x3) >> 2;
        *(u16 *)&q->u3 = tex[6];
        cy = (q->y0 + q->y1 + q->y2 + q->y3) >> 2;
        q->clut = tex[(f->clut >> 8) + 22];
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
        size = (s16)(0x4000 / D_800B6F30);
        phase = D_800B6CC8 * 40;
        i = 2;
        do {
            a = phase & 0xFFF;
            t = size * a;
            r = t >> 12;
            ang = D_800982E4[a] / 16 + (u16)(s32)f->v[0];
            t = D_800982E4[ang & 0xFFF];
            s = (t * r) >> 12;
            c = (D_800982E4[(ang + 0x400) & 0xFFF] * r) >> 12;
            y = cy - (r >> 1);
            prim->x1 = cx + s;
            prim->x2 = cx - s;
            prim->y3 = y - s;
            prim->y0 = y + s;
            prim->y1 = y + c;
            prim->y2 = y - c;
            prim->x3 = cx + c;
            prim->x0 = cx - c;
            tex = (u16 *)&D_8015EB78[9];
            *(u32 *)&prim->u0 = *(u32 *)tex;
            *(u32 *)&prim->u1 = ((TexWords *)D_8015EB78)[9].uv1c;
            *(u16 *)&prim->u2 = ((TexWords *)D_8015EB78)[9].uv2;
            *(u16 *)&prim->u3 = ((TexWords *)D_8015EB78)[9].uv3;
            b = ((0x1000 - a) * 255) >> 12;
            SetPolyFT4(prim);
            SetSemiTrans(prim, 1);
            SetShadeTex(prim, 0);
            prim->r0 = b;
            prim->g0 = b;
            prim->b0 = b;
            D_800B6F30 -= 0x40;
            if (D_800B6F30 > 8) {
                AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim++);
                D_800B7140 = prim;
            }
            phase += 0x555;
        } while (i--);
    }
}

void func_8002C2E8(Unk8002B728_Face *f) {
    POLY_FT4 *prim = D_800B7140;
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

    if ((u8 *)prim - D_800B70A8 > 0xD7D7) {
        return;
    }
    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0) {
        tex = (u16 *)(f->tex + (s32)D_8015EB78);
        q = (POLY_FT4 *)D_800B6B90;
        *(u16 *)&q->u0 = tex[0];
        *(u32 *)&q->u1 = *(u32 *)(tex + 18);
        *(u16 *)&q->u2 = tex[4];
        cx = (q->x0 + q->x1 + q->x2 + q->x3) >> 2;
        *(u16 *)&q->u3 = tex[6];
        cy = (q->y0 + q->y1 + q->y2 + q->y3) >> 2;
        q->clut = tex[(f->clut >> 8) + 22];
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
        size = (s16)(0x8000 / D_800B6F30);
        phase = D_800B6CC8 * 30;
        i = 2;
        do {
            a = phase & 0xFFF;
            t = size * a;
            r = t >> 12;
            ang = D_800982E4[a] / 16 + (u16)(s32)f->v[0];
            t = D_800982E4[ang & 0xFFF];
            s = (t * r) >> 12;
            c = (D_800982E4[(ang + 0x400) & 0xFFF] * r) >> 12;
            y = cy - (r >> 1);
            prim->x1 = cx + s;
            prim->x2 = cx - s;
            prim->y3 = y - s;
            prim->y0 = y + s;
            prim->y1 = y + c;
            prim->y2 = y - c;
            prim->x3 = cx + c;
            prim->x0 = cx - c;
            tex = (u16 *)&D_8015EB78[9];
            *(u32 *)&prim->u0 = *(u32 *)tex;
            *(u32 *)&prim->u1 = ((TexWords *)D_8015EB78)[9].uv1c;
            *(u16 *)&prim->u2 = ((TexWords *)D_8015EB78)[9].uv2;
            *(u16 *)&prim->u3 = ((TexWords *)D_8015EB78)[9].uv3;
            b = ((0x1000 - a) * 255) >> 12;
            SetPolyFT4(prim);
            SetSemiTrans(prim, 1);
            SetShadeTex(prim, 0);
            prim->r0 = b;
            prim->g0 = b;
            prim->b0 = b;
            D_800B6F30 -= 0x40;
            if (D_800B6F30 > 8) {
                AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim++);
                D_800B7140 = prim;
            }
            phase += 0x555;
        } while (i--);
    }
}

Unk8002B728_Face *func_8002C6A8(u8 n, Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    while (n--) {
        if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0) {
            prim = D_800B6B90;
            tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
            prim->uv0 = tex[0];
            *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
            *(s16 *)&prim->uv2 = tex[4];
            *(s16 *)&prim->uv3 = tex[6];
            prim->clut = tex[D_801F635C[(D_800B6F30 >> 7) + (f->clut & 0x700)]];
            D_800B6B90 = prim + 1;
            AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim);
        }
        f++;
    }
    return f;
}

Unk8002B728_Face *func_8002C810(u8 n, Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    while (n--) {
        D_800B6F30 = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B7198);
        prim = D_800B6B90;
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[6];
        prim->clut = tex[D_801F635C[(D_800B6F30 >> 7) + (f->clut & 0x700)]];
        D_800B6B90 = prim + 1;
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim);
        f++;
    }
    return f;
}

void func_8002C964(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0) {
        prim = D_800B6B90;
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[6];
        prim->clut = tex[D_801F635C[(D_800B6F30 >> 7) + (f->clut & 0x700)]];
        D_800B6B90 = prim + 1;
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim);
    }
}

void func_8002CA94(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0) {
        prim = D_800B6B90;
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        prim->uv1 = tex[0];
        prim->uv0 = tex[2];
        *(s16 *)&prim->uv3 = tex[4];
        *(s16 *)&prim->uv2 = tex[6];
        prim->tpage = tex[3];
        prim->clut = tex[D_801F635C[(D_800B6F30 >> 7) + (f->clut & 0x700)]];
        D_800B6B90 = prim + 1;
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim);
    }
}

void func_8002CBCC(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    D_800B6F30 = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B7198);
    prim = D_800B6B90;
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[6];
    prim->clut = tex[D_801F635C[(D_800B6F30 >> 7) + (f->clut & 0x700)]];
    D_800B6B90 = prim + 1;
    AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim);
}

void func_8002CCE8(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    D_800B6F30 = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B7198);
    prim = D_800B6B90;
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[6];
    prim->clut = tex[D_801F635C[(D_800B6F30 >> 7) + (f->clut & 0x700)]];
    D_800B6B90 = prim + 1;
    AddPrim(D_800B7018 + ((D_800B6F30 + 0x200) >> 3), prim);
}

void func_8002CE08(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    D_800B6F30 = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B7198);
    prim = D_800B6B90;
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv1 = tex[0];
    prim->uv0 = tex[2];
    *(s16 *)&prim->uv3 = tex[4];
    *(s16 *)&prim->uv2 = tex[6];
    prim->tpage = tex[3];
    prim->clut = tex[D_801F635C[(D_800B6F30 >> 7) + (f->clut & 0x700)]];
    D_800B6B90 = prim + 1;
    AddPrim(D_800B7018 + ((D_800B6F30 + 0x200) >> 3), prim);
}

void func_8002CF34(Unk8002B728_Face *f) {
    PackedFT3 *prim = D_800B7140;
    PackedFT3 *start = prim;
    u16 *tex;

    if ((u8 *)prim - D_800B70A8 > 0xD7DF) {
        return;
    }
    if (RotNclip3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0) {
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        *(s16 *)&prim->uv2 = tex[4];
        prim->clut = tex[D_801F635C[(D_800B6F30 >> 7) + (f->clut & 0x700)]];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        prim++;
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), start);
        D_800B7140 = prim;
    }
}

void func_8002D08C(Unk8002B728_Face *f) {
    PackedFT3 *prim = D_800B7140;
    PackedFT3 *start = prim;
    u16 *tex;

    if ((u8 *)prim - D_800B70A8 > 0xD7DF) {
        return;
    }
    D_800B6F30 = RotTransPers3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B6A90, &D_800B7198);
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    prim->uv2 = tex[4];
    prim->clut = tex[D_801F635C[(D_800B6F30 >> 7) + (f->clut & 0x700)]];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    prim++;
    AddPrim(D_800B7018 + (D_800B6F30 >> 3), start);
    D_800B7140 = prim;
}

void func_8002D1D0(Unk8002B728_Face *f) {
    PackedFT3 *prim = D_800B7140;
    PackedFT3 *start = prim;
    u16 *tex;

    if ((u8 *)prim - D_800B70A8 > 0xD7DF) {
        return;
    }
    D_800B6F30 = RotTransPers3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B6A90, &D_800B7198);
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    prim->uv2 = tex[4];
    prim->clut = tex[D_801F635C[(D_800B6F30 >> 7) + (f->clut & 0x700)]];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    prim++;
    AddPrim(D_800B7018 + ((D_800B6F30 + 0x200) >> 3), start);
    D_800B7140 = prim;
}

s16 func_8003BE74(PackedFT4 *p);

void func_8002D318(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    D_800B6F30 = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B7198);
    if (D_800B7198 & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B7198);
        RotTrans(f->v[1], &v1, &D_800B7198);
        RotTrans(f->v[2], &v2, &D_800B7198);
        RotTrans(f->v[3], &v3, &D_800B7198);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        func_8002F144((s16 *)&D_800B6B90->xy0, &v3);
        func_8002F144((s16 *)&D_800B6B90->xy1, &v2);
        func_8002F144((s16 *)&D_800B6B90->xy3, &v1);
        func_8002F144((s16 *)&D_800B6B90->xy2, &v0);
        D_800B6F30 = 0x58;
    }
    prim = D_800B6B90;
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[6];
    prim->clut = tex[D_801F635C[(D_800B6F30 >> 7) + (f->clut & 0x700)]];
    func_8002EDC4((POLY_FT4 *)prim, (POLY_FT4 *)(prim + 1));
    D_800B6F30 += 0x40;
    if (D_800B6F30 < 0x58) {
        D_800B6F30 = 0x58;
    }
    AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
    AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
}

void func_8002D5AC(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    PackedFT3 *t;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    D_800B6F30 = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B7198);
    if (D_800B7198 & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B7198);
        RotTrans(f->v[1], &v1, &D_800B7198);
        RotTrans(f->v[2], &v2, &D_800B7198);
        RotTrans(f->v[3], &v3, &D_800B7198);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        func_8002F144((s16 *)&D_800B6B90->xy0, &v3);
        func_8002F144((s16 *)&D_800B6B90->xy1, &v2);
        func_8002F144((s16 *)&D_800B6B90->xy3, &v1);
        func_8002F144((s16 *)&D_800B6B90->xy2, &v0);
        D_800B6F30 = 0x58;
    }
    prim = D_800B6B90;
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[6];
    prim->clut = tex[D_801F635C[(D_800B6F30 >> 7) + (f->clut & 0x700)]];
    switch (func_8003BE74(prim)) {
    case 1:
        t = D_800B7140;
        *(u32 *)&t->uv0 = *(u32 *)&D_800B6B90->uv0;
        *(u32 *)&t->uv1 = *(u32 *)&D_800B6B90->uv1;
        *(u32 *)&t->uv2 = *(u32 *)&D_800B6B90->uv2;
        *(u32 *)&t->xy0 = *(u32 *)&D_800B6B90->xy0;
        *(u32 *)&t->xy1 = *(u32 *)&D_800B6B90->xy1;
        *(u32 *)&t->xy2 = *(u32 *)&D_800B6B90->xy2;
        if (D_800B6F30 < 0x58) {
            D_800B6F30 = 0x58;
        }
        SetPolyFT3(t);
        SetShadeTex(t, 1);
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), t++);
        D_800B7140 = t;
        break;
    case 0:
        func_8002EDC4((POLY_FT4 *)D_800B6B90, (POLY_FT4 *)(D_800B6B90 + 1));
        if (D_800B6F30 < 0x58) {
            D_800B6F30 = 0x58;
        }
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
        break;
    }
}

void func_8002D920(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    PackedFT3 *t;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) <= 0) {
        return;
    }
    if (D_800B7198 & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B7198);
        RotTrans(f->v[1], &v1, &D_800B7198);
        RotTrans(f->v[2], &v2, &D_800B7198);
        RotTrans(f->v[3], &v3, &D_800B7198);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        func_8002F144((s16 *)&D_800B6B90->xy0, &v3);
        func_8002F144((s16 *)&D_800B6B90->xy1, &v2);
        func_8002F144((s16 *)&D_800B6B90->xy3, &v1);
        func_8002F144((s16 *)&D_800B6B90->xy2, &v0);
        D_800B6F30 = 0x58;
    }
    prim = D_800B6B90;
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[6];
    prim->clut = tex[D_801F635C[(D_800B6F30 >> 7) + (f->clut & 0x700)]];
    switch (func_8003BE74(prim)) {
    case 1:
        t = D_800B7140;
        *(u32 *)&t->uv0 = *(u32 *)&D_800B6B90->uv0;
        *(u32 *)&t->uv1 = *(u32 *)&D_800B6B90->uv1;
        *(u32 *)&t->uv2 = *(u32 *)&D_800B6B90->uv2;
        *(u32 *)&t->xy0 = *(u32 *)&D_800B6B90->xy0;
        *(u32 *)&t->xy1 = *(u32 *)&D_800B6B90->xy1;
        *(u32 *)&t->xy2 = *(u32 *)&D_800B6B90->xy2;
        if (D_800B6F30 < 0x58) {
            D_800B6F30 = 0x58;
        }
        SetPolyFT3(t);
        SetShadeTex(t, 1);
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), t++);
        D_800B7140 = t;
        break;
    case 0:
        func_8002EDC4((POLY_FT4 *)D_800B6B90, (POLY_FT4 *)(D_800B6B90 + 1));
        if (D_800B6F30 < 0x58) {
            D_800B6F30 = 0x58;
        }
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
        break;
    }
}

void func_8002DCA0(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    D_800B6F30 = RotTransPers4(f->v[2], f->v[3], f->v[0], f->v[1], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B7198);
    if (D_800B7198 & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B7198);
        RotTrans(f->v[1], &v1, &D_800B7198);
        RotTrans(f->v[2], &v2, &D_800B7198);
        RotTrans(f->v[3], &v3, &D_800B7198);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        func_8002F144((s16 *)&D_800B6B90->xy0, &v3);
        func_8002F144((s16 *)&D_800B6B90->xy1, &v2);
        func_8002F144((s16 *)&D_800B6B90->xy3, &v1);
        func_8002F144((s16 *)&D_800B6B90->xy2, &v0);
        D_800B6F30 = 0x58;
    }
    prim = D_800B6B90;
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[6];
    prim->clut = tex[D_801F635C[(D_800B6F30 >> 7) + (f->clut & 0x700)]];
    func_8002EDC4((POLY_FT4 *)prim, (POLY_FT4 *)(prim + 1));
    D_800B6F30 += 0x40;
    if (D_800B6F30 < 0x58) {
        D_800B6F30 = 0x58;
    }
    AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
    AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
}

void func_8002DF34(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    PackedFT3 *t;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    D_800B6F30 = RotTransPers4(f->v[2], f->v[3], f->v[0], f->v[1], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B7198);
    if (D_800B7198 & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B7198);
        RotTrans(f->v[1], &v1, &D_800B7198);
        RotTrans(f->v[2], &v2, &D_800B7198);
        RotTrans(f->v[3], &v3, &D_800B7198);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        func_8002F144((s16 *)&D_800B6B90->xy0, &v3);
        func_8002F144((s16 *)&D_800B6B90->xy1, &v2);
        func_8002F144((s16 *)&D_800B6B90->xy3, &v1);
        func_8002F144((s16 *)&D_800B6B90->xy2, &v0);
        D_800B6F30 = 0x58;
    }
    prim = D_800B6B90;
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[6];
    prim->clut = tex[D_801F635C[(D_800B6F30 >> 7) + (f->clut & 0x700)]];
    switch (func_8003BE74(prim)) {
    case 1:
        t = D_800B7140;
        *(u32 *)&t->uv0 = *(u32 *)&D_800B6B90->uv0;
        *(u32 *)&t->uv1 = *(u32 *)&D_800B6B90->uv1;
        *(u32 *)&t->uv2 = *(u32 *)&D_800B6B90->uv2;
        *(u32 *)&t->xy0 = *(u32 *)&D_800B6B90->xy0;
        *(u32 *)&t->xy1 = *(u32 *)&D_800B6B90->xy1;
        *(u32 *)&t->xy2 = *(u32 *)&D_800B6B90->xy2;
        if (D_800B6F30 < 0x58) {
            D_800B6F30 = 0x58;
        }
        SetPolyFT3(t);
        SetShadeTex(t, 1);
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), t++);
        D_800B7140 = t;
        break;
    case 0:
        func_8002EDC4((POLY_FT4 *)D_800B6B90, (POLY_FT4 *)(D_800B6B90 + 1));
        if (D_800B6F30 < 0x58) {
            D_800B6F30 = 0x58;
        }
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
        break;
    }
}

void func_8002E2A8(Unk8002B728_Face *f) {
    PackedGT4 *prim = D_800B7140;
    PackedGT4 *start = prim;
    u16 *tex;

    if ((u8 *)prim - D_800B70A8 > 0xD7CB) {
        return;
    }
    D_800B6F30 = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &D_800B6A90, &D_800B7198);
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
    prim->uv2 = tex[4];
    prim->uv3 = tex[6];
    prim->clut = tex[D_801F635C[(D_800B6F30 >> 7) + (f->clut & 0x700)]];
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
    AddPrim(D_800B7018 + (D_800B6F30 >> 3), start);
    D_800B7140 = prim;
}

void func_8002E434(Unk8002B728_Face *f) {
    HalfUvFT3 *prim = D_800B7140;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    if ((u8 *)prim - D_800B70A8 > 0xD7DF) {
        return;
    }
    D_800B6F30 = RotTransPers3(f->v[2], f->v[1], f->v[0], (s32 *)&prim->x0, (s32 *)&prim->x1, (s32 *)&prim->x2, &D_800B6A90, &D_800B7198);
    if (D_800B7198 & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B7198);
        RotTrans(f->v[1], &v1, &D_800B7198);
        RotTrans(f->v[2], &v2, &D_800B7198);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0) {
            return;
        }
        func_8002F144(&prim->x0, &v2);
        func_8002F144(&prim->x1, &v1);
        func_8002F144(&prim->x2, &v0);
        D_800B6F30 = v0.vz >> 2;
        if (D_800B6F30 < 0) {
            D_800B6F30 = 0;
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
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    *(s16 *)&prim->uv2 = tex[4];
    prim->clut = tex[D_801F635C[(D_800B6F30 >> 7) + (f->clut & 0x700)]];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim++);
    D_800B7140 = prim;
}

void func_8002E75C(Unk8002B728_Face *f) {
    HalfUvFT3 *prim = D_800B7140;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    if ((u8 *)prim - D_800B70A8 > 0xD7DF) {
        return;
    }
    if (RotNclip3(f->v[2], f->v[1], f->v[0], (s32 *)&prim->x0, (s32 *)&prim->x1, (s32 *)&prim->x2, &D_800B6A90, &D_800B6F30, &D_800B7198) <= 0) {
        return;
    }
    if (D_800B7198 & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B7198);
        RotTrans(f->v[1], &v1, &D_800B7198);
        RotTrans(f->v[2], &v2, &D_800B7198);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0) {
            return;
        }
        func_8002F144(&prim->x0, &v2);
        func_8002F144(&prim->x1, &v1);
        func_8002F144(&prim->x2, &v0);
        D_800B6F30 = v0.vz >> 2;
        if (D_800B6F30 < 0) {
            D_800B6F30 = 0;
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
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    *(s16 *)&prim->uv2 = tex[4];
    prim->clut = tex[D_801F635C[(D_800B6F30 >> 7) + (f->clut & 0x700)]];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim++);
    D_800B7140 = prim;
}

void func_8002EA90(Unk8002B728_Face *f) {
    HalfUvFT3 *prim = D_800B7140;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    if ((u8 *)prim - D_800B70A8 > 0xD7DF) {
        return;
    }
    D_800B6F30 = RotTransPers3(f->v[2], f->v[1], f->v[0], (s32 *)&prim->x0, (s32 *)&prim->x1, (s32 *)&prim->x2, &D_800B6A90, &D_800B7198);
    if (D_800B7198 & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B7198);
        RotTrans(f->v[1], &v1, &D_800B7198);
        RotTrans(f->v[2], &v2, &D_800B7198);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0) {
            return;
        }
        func_8002F144(&prim->x0, &v2);
        func_8002F144(&prim->x1, &v1);
        func_8002F144(&prim->x2, &v0);
        D_800B6F30 = v0.vz >> 2;
        if (D_800B6F30 < 0) {
            D_800B6F30 = 0;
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
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    *(s16 *)&prim->uv2 = tex[4];
    prim->clut = tex[D_801F635C[(D_800B6F30 >> 7) + (f->clut & 0x700)]];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    D_800B6F30 += 0x40;
    AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim++);
    D_800B7140 = prim;
}

void func_8002EDC4(POLY_FT4 *p, POLY_FT4 *q) {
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

void func_8002EEBC(POLY_FT4 *p, POLY_FT4 *q) {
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

void func_8002EFF8(POLY_FT4 *p, POLY_FT4 *q) {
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

void func_8002F144(s16 *out, VECTOR *v) {
    s32 x, y;

    if (v->vz < 16) {
        x = D_800B70E8 / 2 + v->vx * 16;
        y = D_800B71C8 / 2 + v->vy * 16;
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

void func_8002F1E4(Unk8002B728_Face *f) {
    HalfUvFT3 *prim = D_800B7140;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    if ((u8 *)prim - D_800B70A8 > 0xD7DF) {
        return;
    }
    D_800B6F30 = RotTransPers3(f->v[2], f->v[1], f->v[0], (s32 *)&prim->x0, (s32 *)&prim->x1, (s32 *)&prim->x2, &D_800B6A90, &D_800B7198);
    if (D_800B7198 & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B7198);
        RotTrans(f->v[1], &v1, &D_800B7198);
        RotTrans(f->v[2], &v2, &D_800B7198);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0) {
            return;
        }
        func_8002F144(&prim->x0, &v2);
        func_8002F144(&prim->x1, &v1);
        func_8002F144(&prim->x2, &v0);
        D_800B6F30 = v0.vz >> 2;
        if (D_800B6F30 < 0x58) {
            D_800B6F30 = 0x58;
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
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    prim->uv2 = tex[4];
    prim->clut = tex[(f->clut >> 8) + 22];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    if (D_800B6F30 < 0x58) {
        D_800B6F30 = 0x58;
    }
    AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim++);
    D_800B7140 = prim;
}

void func_8002F510(Unk8002B728_Face *f) {
    HalfUvFT3 *prim = D_800B7140;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    if ((u8 *)prim - D_800B70A8 > 0xD7DF) {
        return;
    }
    if (RotNclip3(f->v[2], f->v[1], f->v[0], (s32 *)&prim->x0, (s32 *)&prim->x1, (s32 *)&prim->x2, &D_800B6A90, &D_800B6F30, &D_800B7198) <= 0) {
        return;
    }
    if (D_800B7198 & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B7198);
        RotTrans(f->v[1], &v1, &D_800B7198);
        RotTrans(f->v[2], &v2, &D_800B7198);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0) {
            return;
        }
        func_8002F144(&prim->x0, &v2);
        func_8002F144(&prim->x1, &v1);
        func_8002F144(&prim->x2, &v0);
        D_800B6F30 = v0.vz >> 2;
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
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    prim->uv2 = tex[4];
    prim->clut = tex[(f->clut >> 8) + 22];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    if (D_800B6F30 < 0x58) {
        D_800B6F30 = 0x58;
    }
    AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim++);
    D_800B7140 = prim;
}

void func_8002F834(Unk8002B728_Face *f) {
    HalfUvFT3 *prim = D_800B7140;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    if ((u8 *)prim - D_800B70A8 > 0xD7DF) {
        return;
    }
    D_800B6F30 = RotTransPers3(f->v[2], f->v[1], f->v[0], (s32 *)&prim->x0, (s32 *)&prim->x1, (s32 *)&prim->x2, &D_800B6A90, &D_800B7198);
    if (D_800B7198 & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B7198);
        RotTrans(f->v[1], &v1, &D_800B7198);
        RotTrans(f->v[2], &v2, &D_800B7198);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0) {
            return;
        }
        func_8002F144(&prim->x0, &v2);
        func_8002F144(&prim->x1, &v1);
        func_8002F144(&prim->x2, &v0);
        D_800B6F30 = v0.vz >> 2;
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
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    prim->uv2 = tex[4];
    prim->clut = tex[(f->clut >> 8) + 22];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    D_800B6F30 += 0x40;
    if (D_800B6F30 < 0x58) {
        D_800B6F30 = 0x58;
    }
    AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim++);
    D_800B7140 = prim;
}

void func_8002FB58(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    D_800B6F30 = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B7198);
    if (D_800B7198 & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B7198);
        RotTrans(f->v[1], &v1, &D_800B7198);
        RotTrans(f->v[2], &v2, &D_800B7198);
        RotTrans(f->v[3], &v3, &D_800B7198);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        func_8002F144((s16 *)&D_800B6B90->xy0, &v3);
        func_8002F144((s16 *)&D_800B6B90->xy1, &v2);
        func_8002F144((s16 *)&D_800B6B90->xy3, &v1);
        func_8002F144((s16 *)&D_800B6B90->xy2, &v0);
        D_800B6F30 = 0x58;
    }
    prim = D_800B6B90;
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[6];
    prim->clut = tex[(f->clut >> 8) + 22];
    func_8002EDC4((POLY_FT4 *)prim, (POLY_FT4 *)(prim + 1));
    D_800B6F30 += 0x40;
    if (D_800B6F30 < 0x58) {
        D_800B6F30 = 0x58;
    }
    AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
    AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
}

void func_8002FDCC(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    PackedFT3 *t;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    D_800B6F30 = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B7198);
    if (D_800B7198 & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B7198);
        RotTrans(f->v[1], &v1, &D_800B7198);
        RotTrans(f->v[2], &v2, &D_800B7198);
        RotTrans(f->v[3], &v3, &D_800B7198);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        func_8002F144((s16 *)&D_800B6B90->xy0, &v3);
        func_8002F144((s16 *)&D_800B6B90->xy1, &v2);
        func_8002F144((s16 *)&D_800B6B90->xy3, &v1);
        func_8002F144((s16 *)&D_800B6B90->xy2, &v0);
        D_800B6F30 = 0x58;
    }
    prim = D_800B6B90;
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[6];
    prim->clut = tex[(f->clut >> 8) + 22];
    switch (func_8003BE74(prim)) {
    case 1:
        t = D_800B7140;
        *(u32 *)&t->uv0 = *(u32 *)&D_800B6B90->uv0;
        *(u32 *)&t->uv1 = *(u32 *)&D_800B6B90->uv1;
        *(u32 *)&t->uv2 = *(u32 *)&D_800B6B90->uv2;
        *(u32 *)&t->xy0 = *(u32 *)&D_800B6B90->xy0;
        *(u32 *)&t->xy1 = *(u32 *)&D_800B6B90->xy1;
        *(u32 *)&t->xy2 = *(u32 *)&D_800B6B90->xy2;
        if (D_800B6F30 < 0x58) {
            D_800B6F30 = 0x58;
        }
        SetPolyFT3(t);
        SetShadeTex(t, 1);
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), t++);
        D_800B7140 = t;
        break;
    case 0:
        func_8002EDC4((POLY_FT4 *)D_800B6B90, (POLY_FT4 *)(D_800B6B90 + 1));
        if (D_800B6F30 < 0x58) {
            D_800B6F30 = 0x58;
        }
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
        break;
    }
}

s32 func_80086B40(s32 xy0, s32 xy1, s32 xy2);

void func_80030120(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    PackedFT3 *t;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    D_800B6F30 = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B7198);
    if (D_800B7198 & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B7198);
        RotTrans(f->v[1], &v1, &D_800B7198);
        RotTrans(f->v[2], &v2, &D_800B7198);
        RotTrans(f->v[3], &v3, &D_800B7198);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        func_8002F144((s16 *)&D_800B6B90->xy0, &v3);
        func_8002F144((s16 *)&D_800B6B90->xy1, &v2);
        func_8002F144((s16 *)&D_800B6B90->xy3, &v1);
        func_8002F144((s16 *)&D_800B6B90->xy2, &v0);
        D_800B6F30 = v0.vz >> 2;
    }
    if (D_800B6F30 < 0x58) {
        D_800B6F30 = 0x58;
    }
    if (func_80086B40(D_800B6B90->xy0, D_800B6B90->xy1, D_800B6B90->xy3) < 0) {
        return;
    }
    prim = D_800B6B90;
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[6];
    prim->clut = tex[(f->clut >> 8) + 22];
    switch (func_8003BE74(prim)) {
    case 1:
        t = D_800B7140;
        *(u32 *)&t->uv0 = *(u32 *)&D_800B6B90->uv0;
        *(u32 *)&t->uv1 = *(u32 *)&D_800B6B90->uv1;
        *(u32 *)&t->uv2 = *(u32 *)&D_800B6B90->uv2;
        *(u32 *)&t->xy0 = *(u32 *)&D_800B6B90->xy0;
        *(u32 *)&t->xy1 = *(u32 *)&D_800B6B90->xy1;
        *(u32 *)&t->xy2 = *(u32 *)&D_800B6B90->xy2;
        if (D_800B6F30 < 0x58) {
            D_800B6F30 = 0x58;
        }
        SetPolyFT3(t);
        SetShadeTex(t, 1);
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), t++);
        D_800B7140 = t;
        break;
    case 0:
        func_8002EDC4((POLY_FT4 *)D_800B6B90, (POLY_FT4 *)(D_800B6B90 + 1));
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
        break;
    }
}

void func_800304A4(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    PackedFT3 *t;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    D_800B6F30 = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B7198);
    if (D_800B7198 & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B7198);
        RotTrans(f->v[1], &v1, &D_800B7198);
        RotTrans(f->v[2], &v2, &D_800B7198);
        RotTrans(f->v[3], &v3, &D_800B7198);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        func_8002F144((s16 *)&D_800B6B90->xy0, &v3);
        func_8002F144((s16 *)&D_800B6B90->xy1, &v2);
        func_8002F144((s16 *)&D_800B6B90->xy3, &v1);
        func_8002F144((s16 *)&D_800B6B90->xy2, &v0);
        D_800B6F30 = v0.vz >> 2;
    }
    if (func_80086B40(D_800B6B90->xy0, D_800B6B90->xy1, D_800B6B90->xy3) < 0) {
        return;
    }
    prim = D_800B6B90;
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv1 = tex[0];
    prim->uv0 = tex[2];
    *(s16 *)&prim->uv3 = tex[4];
    *(s16 *)&prim->uv2 = tex[6];
    prim->tpage = tex[3];
    prim->clut = tex[(f->clut >> 8) + 22];
    switch (func_8003BE74(prim)) {
    case 1:
        t = D_800B7140;
        *(u32 *)&t->uv0 = *(u32 *)&D_800B6B90->uv0;
        *(u32 *)&t->uv1 = *(u32 *)&D_800B6B90->uv1;
        *(u32 *)&t->uv2 = *(u32 *)&D_800B6B90->uv2;
        *(u32 *)&t->xy0 = *(u32 *)&D_800B6B90->xy0;
        *(u32 *)&t->xy1 = *(u32 *)&D_800B6B90->xy1;
        *(u32 *)&t->xy2 = *(u32 *)&D_800B6B90->xy2;
        if (D_800B6F30 < 0x58) {
            D_800B6F30 = 0x58;
        }
        SetPolyFT3(t);
        SetShadeTex(t, 1);
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), t++);
        D_800B7140 = t;
        break;
    case 0:
        func_8002EDC4((POLY_FT4 *)D_800B6B90, (POLY_FT4 *)(D_800B6B90 + 1));
        if (D_800B6F30 < 0x58) {
            D_800B6F30 = 0x58;
        }
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
        break;
    }
}

void func_80030834(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    D_800B6F30 = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B7198);
    if (D_800B7198 & ~0x1FFF) {
        RotTrans(f->v[3], &v0, &D_800B7198);
        RotTrans(f->v[2], &v1, &D_800B7198);
        RotTrans(f->v[1], &v2, &D_800B7198);
        RotTrans(f->v[0], &v3, &D_800B7198);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        func_8002F144((s16 *)&D_800B6B90->xy0, &v3);
        func_8002F144((s16 *)&D_800B6B90->xy1, &v2);
        func_8002F144((s16 *)&D_800B6B90->xy3, &v1);
        func_8002F144((s16 *)&D_800B6B90->xy2, &v0);
        D_800B6F30 = 0x58;
    }
    prim = D_800B6B90;
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv1 = tex[0];
    prim->uv0 = tex[2];
    *(s16 *)&prim->uv3 = tex[4];
    *(s16 *)&prim->uv2 = tex[6];
    prim->tpage = tex[3];
    prim->clut = tex[(f->clut >> 8) + 22];
    func_8002EDC4((POLY_FT4 *)prim, (POLY_FT4 *)(prim + 1));
    D_800B6F30 += 0x40;
    if (D_800B6F30 < 0x58) {
        D_800B6F30 = 0x58;
    }
    AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
    AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
}

void func_80030AB4(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    PackedFT3 *t;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    D_800B6F30 = RotTransPers4(f->v[2], f->v[3], f->v[0], f->v[1], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B7198);
    if (D_800B7198 & ~0x1FFF) {
        RotTrans(f->v[3], &v0, &D_800B7198);
        RotTrans(f->v[2], &v1, &D_800B7198);
        RotTrans(f->v[1], &v2, &D_800B7198);
        RotTrans(f->v[0], &v3, &D_800B7198);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        func_8002F144((s16 *)&D_800B6B90->xy0, &v3);
        func_8002F144((s16 *)&D_800B6B90->xy1, &v2);
        func_8002F144((s16 *)&D_800B6B90->xy3, &v1);
        func_8002F144((s16 *)&D_800B6B90->xy2, &v0);
        D_800B6F30 = 0x58;
    }
    prim = D_800B6B90;
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[6];
    prim->clut = tex[(f->clut >> 8) + 22];
    switch (func_8003BE74(prim)) {
    case 1:
        t = D_800B7140;
        *(u32 *)&t->uv0 = *(u32 *)&D_800B6B90->uv0;
        *(u32 *)&t->uv1 = *(u32 *)&D_800B6B90->uv1;
        *(u32 *)&t->uv2 = *(u32 *)&D_800B6B90->uv2;
        *(u32 *)&t->xy0 = *(u32 *)&D_800B6B90->xy0;
        *(u32 *)&t->xy1 = *(u32 *)&D_800B6B90->xy1;
        *(u32 *)&t->xy2 = *(u32 *)&D_800B6B90->xy2;
        if (D_800B6F30 < 0x58) {
            D_800B6F30 = 0x58;
        }
        SetPolyFT3(t);
        SetShadeTex(t, 1);
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), t++);
        D_800B7140 = t;
        break;
    case 0:
        func_8002EDC4((POLY_FT4 *)D_800B6B90, (POLY_FT4 *)(D_800B6B90 + 1));
        if (D_800B6F30 < 0x58) {
            D_800B6F30 = 0x58;
        }
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
        break;
    }
}

void func_80030E08(Unk80020030_Prim *f) {
    PackedFT4 *prim = D_800B7140;
    u16 *tex;

    RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &D_800B6A90, &D_800B7198);
    if (!(D_800B7198 & ~0x1FFF) && D_800B6F30 >= 0x40 && (u8 *)D_800B7140 - D_800B70A8 <= 0xD7D7) {
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        *(u32 *)&prim->uv0 = *(u32 *)tex;
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->uv3 = tex[6];
        func_800851B0(&D_800B6DA0, &D_800B6DA8, &D_800B6DB0, &D_800B6DB8);
        if (D_800B6DA8 > D_800B6DA0) {
            D_800B6DA0 = D_800B6DA8;
        }
        if (D_800B6DB0 > D_800B6DA0) {
            D_800B6DA0 = D_800B6DB0;
        }
        if (D_800B6DB8 > D_800B6DA0) {
            D_800B6DA0 = D_800B6DB8;
        }
        D_800B6F30 = D_800B6DA0 >> 2;
        SetPolyFT4(prim);
        SetShadeTex(prim, 1);
        SetSemiTrans(prim, 1);
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim++);
        D_800B7140 = prim;
    }
}

void func_8003101C(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    D_800B6F30 = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B7198);
    if (!(D_800B7198 & ~0x1FFF) && D_800B6F30 > 0) {
        prim = D_800B6B90;
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        *(u32 *)&prim->uv0 = *(u32 *)tex;
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
        prim->uv2 = tex[4];
        prim->uv3 = tex[6];
        if (D_800B6F30 > 0x40) {
            D_800B6B90 = prim + 1;
            AddPrim(D_800B7018 + ((D_800B6F30 - 0x40) >> 3), prim);
        }
    }
}

void func_80031138(Unk8002B728_Face *f) {
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0 && !(D_800B7198 & ~0x1FFF) && D_800B6F30 > 0) {
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        *(u32 *)&D_800B6B90->uv0 = *(u32 *)tex;
        *(u32 *)&D_800B6B90->uv1 = *(u32 *)(tex + 18);
        D_800B6B90->uv2 = tex[4];
        D_800B6B90->uv3 = tex[6];
        SetPolyFT4(D_800B6B90);
        SetShadeTex(D_800B6B90, 1);
        if (D_800B6F30 > 0x40) {
            AddPrim(D_800B7018 + ((D_800B6F30 - 0x40) >> 3), D_800B6B90++);
        }
    }
}

void func_80031290(Unk8002B728_Face *f) {
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0 && !(D_800B7198 & ~0x1FFF) && D_800B6F30 > 0) {
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        D_800B6B90->uv1 = tex[0];
        D_800B6B90->uv0 = tex[2];
        D_800B6B90->uv3 = tex[4];
        D_800B6B90->uv2 = tex[6];
        D_800B6B90->tpage = tex[3];
        D_800B6B90->clut = tex[1];
        SetPolyFT4(D_800B6B90);
        SetShadeTex(D_800B6B90, 1);
        if (D_800B6F30 > 0x40) {
            AddPrim(D_800B7018 + ((D_800B6F30 - 0x40) >> 3), D_800B6B90++);
        }
    }
}

void func_80031400(Unk8002B728_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    D_800B6F30 = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B7198);
    if (!(D_800B7198 & ~0x1FFF) && D_800B6F30 > 0) {
        prim = D_800B6B90;
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        *(u32 *)&prim->uv0 = *(u32 *)tex;
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 18);
        prim->uv2 = tex[4];
        prim->uv3 = tex[6];
        if (D_800B6F30 > 0x40) {
            D_800B6B90 = prim + 1;
            AddPrim(D_800B7018 + ((D_800B6F30 - 0x40) >> 3), prim);
        }
    }
}

void func_8003151C(Unk8002B728_Face *f) {
    PackedFT3 *prim = D_800B7140;
    u16 *tex;

    D_800B6F30 = RotTransPers3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B6A90, &D_800B7198);
    if (!(D_800B7198 & ~0x1FFF) && D_800B6F30 > 0) {
        func_80085190(&D_800B6DA0, &D_800B6DA8, &D_800B6DB0);
        D_800B6F30 = (D_800B6DA0 + D_800B6DA8 + D_800B6DB0) / 12;
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        *(u32 *)&prim->uv0 = *(u32 *)tex;
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        if (D_800B6F30 > 0x40) {
            AddPrim(D_800B7018 + ((D_800B6F30 - 0x40) >> 3), prim++);
        }
        D_800B7140 = prim;
    }
}

void func_800316B0(Unk8002B728_Face *f) {
    PackedFT3 *prim = D_800B7140;
    u16 *tex;

    if (RotNclip3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0 && !(D_800B7198 & ~0x1FFF) && D_800B6F30 > 0) {
        func_80085190(&D_800B6DA0, &D_800B6DA8, &D_800B6DB0);
        D_800B6F30 = (D_800B6DA0 + D_800B6DA8 + D_800B6DB0) / 12;
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        *(u32 *)&prim->uv0 = *(u32 *)tex;
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        if (D_800B6F30 > 0x40) {
            AddPrim(D_800B7018 + ((D_800B6F30 - 0x40) >> 3), prim++);
        }
        D_800B7140 = prim;
    }
}

void func_80031858(Unk8002B728_Face *f) {
    PackedFT3 *prim = D_800B7140;
    u16 *tex;

    D_800B6F30 = RotTransPers3(f->v[0], f->v[1], f->v[2], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B6A90, &D_800B7198);
    if (!(D_800B7198 & ~0x1FFF) && D_800B6F30 > 0) {
        func_80085190(&D_800B6DA0, &D_800B6DA8, &D_800B6DB0);
        D_800B6F30 = (D_800B6DA0 + D_800B6DA8 + D_800B6DB0) / 12;
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        *(u32 *)&prim->uv0 = *(u32 *)tex;
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        if (D_800B6F30 > 0x40) {
            AddPrim(D_800B7018 + ((D_800B6F30 - 0x40) >> 3), prim++);
        }
        D_800B7140 = prim;
    }
}

void func_800319EC(Unk8002B728_Face *f) {
    PackedFT3 *prim = D_800B7140;
    u16 *tex;

    if (RotNclip3(f->v[0], f->v[1], f->v[2], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0 && !(D_800B7198 & ~0x1FFF) && D_800B6F30 > 0) {
        func_80085190(&D_800B6DA0, &D_800B6DA8, &D_800B6DB0);
        D_800B6F30 = (D_800B6DA0 + D_800B6DA8 + D_800B6DB0) / 12;
        tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
        *(u32 *)&prim->uv0 = *(u32 *)tex;
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        if (D_800B6F30 > 0x40) {
            AddPrim(D_800B7018 + ((D_800B6F30 - 0x40) >> 3), prim++);
        }
        D_800B7140 = prim;
    }
}

void func_80031B94(void) {
}
