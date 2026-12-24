#include "common.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "dh1/prim.h"
#include "dh1/psyq.h"
#include "dh1/vec.h"
#include "dh1/world.h"
#include "dh1/actor/boss.h"
#include "dh1/gfx/camera.h"
#include "dh1/gfx/draw.h"
#include "dh1/gfx/gte.h"
#include "dh1/gfx/model.h"
#include "dh1/level/floor_intro.h"
#include "dh1/main.h"
#include "dh1/object/level_object.h"
#include "dh1/object/scenery.h"
#include "dh1/ui/high_score.h"

/* This file reads the texture base as a struct field; the other files declare
 * it as a plain pointer. Each form is needed to match (docs/tu-map.md). */
extern TexBase D_800A3154;
extern int lerp12(s32 a, s32 b, s32 t);

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
    u16 uv0;
    u16 clut;
    u8 r1, g1, b1, p1;
    s32 xy1;
    u32 uv1;
    u8 r2, g2, b2, p2;
    s32 xy2;
    u16 uv2;
    u16 pad2;
    u8 r3, g3, b3, p3;
    s32 xy3;
    u16 uv3;
    u16 pad3;
} Unk8002B674_Prim;

void func_8002B674(Unk8002DB90_Face *f) {
    Unk8002CE64_Prim *ft = D_800A31C4;
    Unk8002B674_Prim *gt = gNextPrim;
    Unk8002B674_Prim *gt2 = gt + 1;
    u16 *tex;
    VECTOR v;
    s32 sz0, sz1, sz2, sz3;
    s32 c0, c1, c2, c3;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &ft->xy0, &ft->xy1, &ft->xy3, &ft->xy2, &D_800A2EFC, &D_800A326C, &D_800A3394) > 0 && !(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = gteMaxSz4();
        sz0 = gteMinSz4();
        if (sz0 < D_800A3264) {
            func_80070F7C(&sz0, &sz1, &sz2, &sz3);
            sz0 >>= 3;
            sz1 >>= 3;
            sz2 >>= 3;
            sz3 >>= 3;
            RotTrans(f->v[3], &v, &D_800A3394);
            c0 = abs(v.vx) >> 3;
            RotTrans(f->v[2], &v, &D_800A3394);
            c1 = abs(v.vx) >> 3;
            RotTrans(f->v[1], &v, &D_800A3394);
            c3 = abs(v.vx) >> 3;
            RotTrans(f->v[0], &v, &D_800A3394);
            c2 = abs(v.vx) >> 3;
            sz0 = 0x80 - (D_800A3264 - sz0) * 2;
            sz1 = 0x80 - (D_800A3264 - sz1) * 2;
            sz2 = 0x80 - (D_800A3264 - sz2) * 2;
            sz3 = 0x80 - (D_800A3264 - sz3) * 2;
            c0 += sz0;
            c1 += sz1;
            c2 += sz3;
            c3 += sz2;
            if (c0 > 0x80) {
                c0 = 0x80;
            } else if (c0 < 0) {
                c0 = 0;
            }
            if (c1 > 0x80) {
                c1 = 0x80;
            } else if (c1 < 0) {
                c1 = 0;
            }
            if (c2 > 0x80) {
                c2 = 0x80;
            } else if (c2 < 0) {
                c2 = 0;
            }
            if (c3 > 0x80) {
                c3 = 0x80;
            } else if (c3 < 0) {
                c3 = 0;
            }
            if (c0 + c1 + c2 + c3 == 0) {
                return;
            }
            if (c0 + c1 + c2 + c3 < 0x200) {
                tex = (u16 *)((u8 *)D_800A3154.p + f->tex);
                gt->xy3 = ft->xy3;
                gt->xy2 = ft->xy2;
                gt->xy1 = ft->xy1;
                gt->xy0 = ft->xy0;
                gt->uv0 = tex[0];
                gt->uv1 = *(u32 *)(tex + 8);
                gt->uv2 = tex[4];
                gt->uv3 = tex[6];
                gt->clut = tex[12];
                gt->r0 = c0;
                gt->g0 = c0;
                gt->b0 = c0;
                gt->r1 = c1;
                gt->g1 = c1;
                gt->b1 = c1;
                gt->r2 = c2;
                gt->g2 = c2;
                gt->b2 = c2;
                gt->r3 = c3;
                gt->g3 = c3;
                gt->b3 = c3;
                *(u32 *)&gt2->r0 = *(u32 *)&gt->r0;
                gt2->xy0 = gt->xy0;
                *(u32 *)&gt2->uv0 = *(u32 *)&gt->uv0;
                *(u32 *)&gt2->r1 = *(u32 *)&gt->r1;
                gt2->xy1 = gt->xy1;
                gt2->uv1 = *(u32 *)(tex + 10);
                *(u32 *)&gt2->r2 = *(u32 *)&gt->r2;
                gt2->xy2 = gt->xy2;
                *(u32 *)&gt2->uv2 = *(u32 *)&gt->uv2;
                *(u32 *)&gt2->r3 = *(u32 *)&gt->r3;
                gt2->xy3 = gt->xy3;
                *(u32 *)&gt2->uv3 = *(u32 *)&gt->uv3;
                gt2->clut = tex[f->clut + 14];
                setlen(gt, 12);
                setcode(gt, 0x3C);
                setlen(gt2, 12);
                setcode(gt2, 0x3C);
                setSemiTrans(gt, 1);
                setSemiTrans(gt2, 1);
                if (gCurOt + D_800A326C >= gCurOt && gCurOt + D_800A326C < gCurOt + 0x9FF) {
                    AddPrim(gCurOt + D_800A326C, gt2);
                }
                if (gCurOt + D_800A326C >= gCurOt && gCurOt + D_800A326C < gCurOt + 0x9FF) {
                    AddPrim(gCurOt + D_800A326C, gt);
                }
                gt2++;
                gNextPrim = gt2;
                return;
            }
        }
        tex = (u16 *)((u8 *)D_800A3154.p + f->tex);
        ft->uv0 = tex[0];
        *(u32 *)&ft->uv1 = *(u32 *)(tex + 2);
        ft->uv2 = tex[4];
        ft->uv3 = tex[6];
        ft->clut = tex[f->clut + 14];
        if (gCurOt + D_800A326C >= gCurOt && gCurOt + D_800A326C < gCurOt + 0x9FF) {
            AddPrim(gCurOt + D_800A326C, ft);
        }
        D_800A31C4++;
    }
}

void func_8002BC04(Unk8002DB90_Face *f) {
    Unk8002CE64_Prim *ft = gNextPrim;
    Unk8002B674_Prim *gt = gNextPrim;
    Unk8002B674_Prim *gt2 = gt + 1;
    u16 *tex;
    VECTOR v;
    s32 sz0, sz1, sz2, sz3;
    s32 c0, c1, c2, c3;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &ft->xy0, &ft->xy1, &ft->xy3, &ft->xy2, &D_800A2EFC, &D_800A326C, &D_800A3394) > 0 && !(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = gteMaxSz4();
        sz0 = gteMinSz4();
        if (sz0 < D_800A3264) {
            func_80070F7C(&sz0, &sz1, &sz2, &sz3);
            sz0 >>= 3;
            sz1 >>= 3;
            sz2 >>= 3;
            sz3 >>= 3;
            RotTrans(f->v[3], &v, &D_800A3394);
            c0 = abs(v.vx) >> 3;
            RotTrans(f->v[2], &v, &D_800A3394);
            c1 = abs(v.vx) >> 3;
            RotTrans(f->v[1], &v, &D_800A3394);
            c3 = abs(v.vx) >> 3;
            RotTrans(f->v[0], &v, &D_800A3394);
            c2 = abs(v.vx) >> 3;
            sz0 = 0x80 - (D_800A3264 - sz0) * 2;
            sz1 = 0x80 - (D_800A3264 - sz1) * 2;
            sz2 = 0x80 - (D_800A3264 - sz2) * 2;
            sz3 = 0x80 - (D_800A3264 - sz3) * 2;
            c0 += sz0;
            c1 += sz1;
            c2 += sz3;
            c3 += sz2;
            if (c0 > 0x40) {
                c0 = 0x40;
            } else if (c0 < 0) {
                c0 = 0;
            }
            if (c1 > 0x40) {
                c1 = 0x40;
            } else if (c1 < 0) {
                c1 = 0;
            }
            if (c2 > 0x40) {
                c2 = 0x40;
            } else if (c2 < 0) {
                c2 = 0;
            }
            if (c3 > 0x40) {
                c3 = 0x40;
            } else if (c3 < 0) {
                c3 = 0;
            }
            if (c0 + c1 + c2 + c3 == 0) {
                return;
            }
            if (c0 + c1 + c2 + c3 < 0x100) {
                tex = (u16 *)((u8 *)D_800A3154.p + f->tex);
                gt->xy3 = ft->xy3;
                gt->xy2 = ft->xy2;
                gt->xy1 = ft->xy1;
                gt->xy0 = ft->xy0;
                gt->uv0 = tex[0];
                gt->uv1 = *(u32 *)(tex + 8);
                gt->uv2 = tex[4];
                gt->uv3 = tex[6];
                gt->clut = tex[12];
                *(u32 *)&gt2->r0 = *(u32 *)&gt->r0;
                gt2->xy0 = gt->xy0;
                *(u32 *)&gt2->uv0 = *(u32 *)&gt->uv0;
                *(u32 *)&gt2->r1 = *(u32 *)&gt->r1;
                gt2->xy1 = gt->xy1;
                gt2->uv1 = *(u32 *)(tex + 10);
                *(u32 *)&gt2->r2 = *(u32 *)&gt->r2;
                gt2->xy2 = gt->xy2;
                *(u32 *)&gt2->uv2 = *(u32 *)&gt->uv2;
                *(u32 *)&gt2->r3 = *(u32 *)&gt->r3;
                gt2->xy3 = gt->xy3;
                *(u32 *)&gt2->uv3 = *(u32 *)&gt->uv3;
                gt2->clut = tex[f->clut + 14];
                gt2->r0 = c0;
                gt2->g0 = c0;
                gt2->b0 = c0;
                gt2->r1 = c1;
                gt2->g1 = c1;
                gt2->b1 = c1;
                gt2->r2 = c2;
                gt2->g2 = c2;
                gt2->b2 = c2;
                gt2->r3 = c3;
                gt2->g3 = c3;
                gt2->b3 = c3;
                c0 >>= 2;
                c1 >>= 2;
                c2 >>= 2;
                c3 >>= 2;
                gt->r0 = c0;
                gt->g0 = c0;
                gt->b0 = c0;
                gt->r1 = c1;
                gt->g1 = c1;
                gt->b1 = c1;
                gt->r2 = c2;
                gt->g2 = c2;
                gt->b2 = c2;
                gt->r3 = c3;
                gt->g3 = c3;
                gt->b3 = c3;
                setlen(gt, 12);
                setcode(gt, 0x3C);
                setlen(gt2, 12);
                setcode(gt2, 0x3C);
                setSemiTrans(gt, 1);
                setSemiTrans(gt2, 1);
                if (gCurOt + D_800A326C >= gCurOt && gCurOt + D_800A326C < gCurOt + 0x9FF) {
                    AddPrim(gCurOt + D_800A326C, gt2);
                }
                if (gCurOt + D_800A326C >= gCurOt && gCurOt + D_800A326C < gCurOt + 0x9FF) {
                    AddPrim(gCurOt + D_800A326C, gt);
                }
                gt2++;
                gNextPrim = gt2;
                return;
            }
        }
        tex = (u16 *)((u8 *)D_800A3154.p + f->tex);
        ft->uv0 = tex[0];
        *(u32 *)&ft->uv1 = *(u32 *)(tex + 2);
        ft->uv2 = tex[4];
        ft->uv3 = tex[6];
        ft->clut = tex[f->clut + 14];
        setlen(ft, 9);
        setcode(ft, 0x2F);
        if (gCurOt + D_800A326C >= gCurOt && gCurOt + D_800A326C < gCurOt + 0x9FF) {
            AddPrim(gCurOt + D_800A326C, ft);
        }
        ft++;
        gNextPrim = ft;
    }
}

void func_8002C1D4(Unk8002DB90_Face *f) {
    Unk8002CE64_Prim *ft = D_800A31C4;
    Unk8002B674_Prim *gt = gNextPrim;
    Unk8002B674_Prim *gt2 = gt + 1;
    u16 *tex;
    VECTOR v;
    s32 sz0, sz1, sz2, sz3;
    s32 c0, c1, c2, c3;

    D_800A326C = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &ft->xy0, &ft->xy1, &ft->xy3, &ft->xy2, &D_800A2EFC, &D_800A3394);
    if (!(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = gteMaxSz4();
        sz0 = gteMinSz4();
        if (sz0 < D_800A3264) {
            func_80070F7C(&sz0, &sz1, &sz2, &sz3);
            sz0 >>= 3;
            sz1 >>= 3;
            sz2 >>= 3;
            sz3 >>= 3;
            RotTrans(f->v[3], &v, &D_800A3394);
            c0 = abs(v.vx) >> 3;
            RotTrans(f->v[2], &v, &D_800A3394);
            c1 = abs(v.vx) >> 3;
            RotTrans(f->v[1], &v, &D_800A3394);
            c3 = abs(v.vx) >> 3;
            RotTrans(f->v[0], &v, &D_800A3394);
            c2 = abs(v.vx) >> 3;
            sz0 = 0x80 - (D_800A3264 - sz0) * 2;
            sz1 = 0x80 - (D_800A3264 - sz1) * 2;
            sz2 = 0x80 - (D_800A3264 - sz2) * 2;
            sz3 = 0x80 - (D_800A3264 - sz3) * 2;
            c0 += sz0;
            c1 += sz1;
            c2 += sz3;
            c3 += sz2;
            if (c0 > 0x80) {
                c0 = 0x80;
            } else if (c0 < 0) {
                c0 = 0;
            }
            if (c1 > 0x80) {
                c1 = 0x80;
            } else if (c1 < 0) {
                c1 = 0;
            }
            if (c2 > 0x80) {
                c2 = 0x80;
            } else if (c2 < 0) {
                c2 = 0;
            }
            if (c3 > 0x80) {
                c3 = 0x80;
            } else if (c3 < 0) {
                c3 = 0;
            }
            if (c0 + c1 + c2 + c3 == 0) {
                return;
            }
            if (c0 + c1 + c2 + c3 < 0x200) {
                tex = (u16 *)((u8 *)D_800A3154.p + f->tex);
                gt->xy3 = ft->xy3;
                gt->xy2 = ft->xy2;
                gt->xy1 = ft->xy1;
                gt->xy0 = ft->xy0;
                gt->uv0 = tex[0];
                gt->uv1 = *(u32 *)(tex + 8);
                gt->uv2 = tex[4];
                gt->uv3 = tex[6];
                gt->clut = tex[12];
                gt->r0 = c0;
                gt->g0 = c0;
                gt->b0 = c0;
                gt->r1 = c1;
                gt->g1 = c1;
                gt->b1 = c1;
                gt->r2 = c2;
                gt->g2 = c2;
                gt->b2 = c2;
                gt->r3 = c3;
                gt->g3 = c3;
                gt->b3 = c3;
                *(u32 *)&gt2->r0 = *(u32 *)&gt->r0;
                gt2->xy0 = gt->xy0;
                *(u32 *)&gt2->uv0 = *(u32 *)&gt->uv0;
                *(u32 *)&gt2->r1 = *(u32 *)&gt->r1;
                gt2->xy1 = gt->xy1;
                gt2->uv1 = *(u32 *)(tex + 10);
                *(u32 *)&gt2->r2 = *(u32 *)&gt->r2;
                gt2->xy2 = gt->xy2;
                *(u32 *)&gt2->uv2 = *(u32 *)&gt->uv2;
                *(u32 *)&gt2->r3 = *(u32 *)&gt->r3;
                gt2->xy3 = gt->xy3;
                *(u32 *)&gt2->uv3 = *(u32 *)&gt->uv3;
                gt2->clut = tex[f->clut + 14];
                setlen(gt, 12);
                setcode(gt, 0x3C);
                setlen(gt2, 12);
                setcode(gt2, 0x3C);
                setSemiTrans(gt, 1);
                setSemiTrans(gt2, 1);
                if (gCurOt + D_800A326C >= gCurOt && gCurOt + D_800A326C < gCurOt + 0x9FF) {
                    AddPrim(gCurOt + D_800A326C, gt2);
                }
                if (gCurOt + D_800A326C >= gCurOt && gCurOt + D_800A326C < gCurOt + 0x9FF) {
                    AddPrim(gCurOt + D_800A326C, gt);
                }
                gt2++;
                gNextPrim = gt2;
                return;
            }
        }
        tex = (u16 *)((u8 *)D_800A3154.p + f->tex);
        ft->uv0 = tex[0];
        *(u32 *)&ft->uv1 = *(u32 *)(tex + 2);
        ft->uv2 = tex[4];
        ft->uv3 = tex[6];
        ft->clut = tex[f->clut + 14];
        if (gCurOt + D_800A326C >= gCurOt && gCurOt + D_800A326C < gCurOt + 0x9FF) {
            AddPrim(gCurOt + D_800A326C, ft);
        }
        D_800A31C4++;
    }
}

void func_8002C758(Unk8002DB90_Face *f) {
    Unk8002CE64_Prim *ft = gNextPrim;
    Unk8002B674_Prim *gt = gNextPrim;
    Unk8002B674_Prim *gt2 = gt + 1;
    u16 *tex;
    VECTOR v;
    s32 sz0, sz1, sz2, sz3;
    s32 c0, c1, c2, c3;

    D_800A326C = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &ft->xy0, &ft->xy1, &ft->xy3, &ft->xy2, &D_800A2EFC, &D_800A3394);
    if (!(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = gteMaxSz4();
        sz0 = gteMinSz4();
        if (sz0 < D_800A3264) {
            func_80070F7C(&sz0, &sz1, &sz2, &sz3);
            sz0 >>= 3;
            sz1 >>= 3;
            sz2 >>= 3;
            sz3 >>= 3;
            RotTrans(f->v[3], &v, &D_800A3394);
            c0 = abs(v.vx) >> 3;
            RotTrans(f->v[2], &v, &D_800A3394);
            c1 = abs(v.vx) >> 3;
            RotTrans(f->v[1], &v, &D_800A3394);
            c3 = abs(v.vx) >> 3;
            RotTrans(f->v[0], &v, &D_800A3394);
            c2 = abs(v.vx) >> 3;
            sz0 = 0x80 - (D_800A3264 - sz0) * 2;
            sz1 = 0x80 - (D_800A3264 - sz1) * 2;
            sz2 = 0x80 - (D_800A3264 - sz2) * 2;
            sz3 = 0x80 - (D_800A3264 - sz3) * 2;
            c0 += sz0;
            c1 += sz1;
            c2 += sz3;
            c3 += sz2;
            if (c0 > 0x40) {
                c0 = 0x40;
            } else if (c0 < 0) {
                c0 = 0;
            }
            if (c1 > 0x40) {
                c1 = 0x40;
            } else if (c1 < 0) {
                c1 = 0;
            }
            if (c2 > 0x40) {
                c2 = 0x40;
            } else if (c2 < 0) {
                c2 = 0;
            }
            if (c3 > 0x40) {
                c3 = 0x40;
            } else if (c3 < 0) {
                c3 = 0;
            }
            if (c0 + c1 + c2 + c3 == 0) {
                return;
            }
            if (c0 + c1 + c2 + c3 < 0x100) {
                tex = (u16 *)((u8 *)D_800A3154.p + f->tex);
                gt->xy3 = ft->xy3;
                gt->xy2 = ft->xy2;
                gt->xy1 = ft->xy1;
                gt->xy0 = ft->xy0;
                gt->uv0 = tex[0];
                gt->uv1 = *(u32 *)(tex + 8);
                gt->uv2 = tex[4];
                gt->uv3 = tex[6];
                gt->clut = tex[12];
                *(u32 *)&gt2->r0 = *(u32 *)&gt->r0;
                gt2->xy0 = gt->xy0;
                *(u32 *)&gt2->uv0 = *(u32 *)&gt->uv0;
                *(u32 *)&gt2->r1 = *(u32 *)&gt->r1;
                gt2->xy1 = gt->xy1;
                gt2->uv1 = *(u32 *)(tex + 10);
                *(u32 *)&gt2->r2 = *(u32 *)&gt->r2;
                gt2->xy2 = gt->xy2;
                *(u32 *)&gt2->uv2 = *(u32 *)&gt->uv2;
                *(u32 *)&gt2->r3 = *(u32 *)&gt->r3;
                gt2->xy3 = gt->xy3;
                *(u32 *)&gt2->uv3 = *(u32 *)&gt->uv3;
                gt2->clut = tex[f->clut + 14];
                gt2->r0 = c0;
                gt2->g0 = c0;
                gt2->b0 = c0;
                gt2->r1 = c1;
                gt2->g1 = c1;
                gt2->b1 = c1;
                gt2->r2 = c2;
                gt2->g2 = c2;
                gt2->b2 = c2;
                gt2->r3 = c3;
                gt2->g3 = c3;
                gt2->b3 = c3;
                c0 >>= 2;
                c1 >>= 2;
                c2 >>= 2;
                c3 >>= 2;
                gt->r0 = c0;
                gt->g0 = c0;
                gt->b0 = c0;
                gt->r1 = c1;
                gt->g1 = c1;
                gt->b1 = c1;
                gt->r2 = c2;
                gt->g2 = c2;
                gt->b2 = c2;
                gt->r3 = c3;
                gt->g3 = c3;
                gt->b3 = c3;
                setlen(gt, 12);
                setcode(gt, 0x3C);
                setlen(gt2, 12);
                setcode(gt2, 0x3C);
                setSemiTrans(gt, 1);
                setSemiTrans(gt2, 1);
                if (gCurOt + D_800A326C >= gCurOt && gCurOt + D_800A326C < gCurOt + 0x9FF) {
                    AddPrim(gCurOt + D_800A326C, gt2);
                }
                if (gCurOt + D_800A326C >= gCurOt && gCurOt + D_800A326C < gCurOt + 0x9FF) {
                    AddPrim(gCurOt + D_800A326C, gt);
                }
                gt2++;
                gNextPrim = gt2;
                return;
            }
        }
        tex = (u16 *)((u8 *)D_800A3154.p + f->tex);
        ft->uv0 = tex[0];
        *(u32 *)&ft->uv1 = *(u32 *)(tex + 2);
        ft->uv2 = tex[4];
        ft->uv3 = tex[6];
        ft->clut = tex[f->clut + 14];
        setlen(ft, 9);
        setcode(ft, 0x2F);
        if (gCurOt + D_800A326C >= gCurOt && gCurOt + D_800A326C < gCurOt + 0x9FF) {
            AddPrim(gCurOt + D_800A326C, ft);
        }
        ft++;
        gNextPrim = ft;
    }
}

void func_8002CD18(Unk8002DB90_Face *f) {
    Unk8002CE64_Prim *prim = D_800A31C4;
    u16 *tex;
    u32 *ot;

    D_800A326C = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &D_800A2EFC, &D_800A3394);
    if (!(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = gteMaxSz4();
        tex = (u16 *)((u8 *)D_800A3154.p + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->uv3 = tex[6];
        prim->clut = tex[f->clut + 14];
        ot = gCurOt + D_800A326C;
        if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
            AddPrim(ot, prim);
        }
        D_800A31C4++;
    }
}

void func_8002CE64(Unk8002DB90_Face *f) {
    Unk8002CE64_Prim *prim = D_800A31C4;
    u16 *tex;
    u32 *ot;

    D_800A326C = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &D_800A2EFC, &D_800A3394);
    if (!(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = gteMaxSz4();
        tex = (u16 *)((u8 *)D_800A3154.p + f->tex);
        prim->uv1 = tex[0];
        prim->uv0 = tex[2];
        prim->uv3 = tex[4];
        prim->uv2 = tex[6];
        prim->clut = tex[f->clut + 14];
        prim->tpage = tex[3];
        ot = gCurOt + D_800A326C;
        if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
            AddPrim(ot, prim);
        }
        D_800A31C4++;
    }
}

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
    u16 uv0;
    u16 clut;
    u8 r1, g1, b1, p1;
    s32 xy1;
    u32 uv1;
    u8 r2, g2, b2, p2;
    s32 xy2;
    u16 uv2;
    u16 pad;
} Unk8002CFBC_Prim;

void func_8002CFBC(Unk8002DB90_Face *f) {
    Unk80022D60_FT3 *ft = gNextPrim;
    Unk8002CFBC_Prim *gt = gNextPrim;
    Unk8002CFBC_Prim *gt2 = gt + 1;
    u16 *tex;
    VECTOR v;
    s32 sz0, sz1, sz2;
    s32 c0, c1, c2;

    if (RotNclip3(f->v[2], f->v[1], f->v[0], &ft->xy0, &ft->xy1, &ft->xy2, &D_800A2EFC, &D_800A326C, &D_800A3394) > 0 && !(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = gteMaxSz3();
        sz0 = func_80029334();
        if (sz0 < D_800A3264) {
            func_80070F5C(&sz0, &sz1, &sz2);
            sz0 >>= 3;
            sz1 >>= 3;
            sz2 >>= 3;
            RotTrans(f->v[2], &v, &D_800A3394);
            c0 = abs(v.vx) >> 3;
            RotTrans(f->v[1], &v, &D_800A3394);
            c1 = abs(v.vx) >> 3;
            RotTrans(f->v[0], &v, &D_800A3394);
            c2 = abs(v.vx) >> 3;
            sz0 = 0x80 - (D_800A3264 - sz0) * 2;
            sz1 = 0x80 - (D_800A3264 - sz1) * 2;
            sz2 = 0x80 - (D_800A3264 - sz2) * 2;
            c0 += sz0;
            c1 += sz1;
            c2 += sz2;
            if (c0 > 0x80) {
                c0 = 0x80;
            } else if (c0 < 0) {
                c0 = 0;
            }
            if (c1 > 0x80) {
                c1 = 0x80;
            } else if (c1 < 0) {
                c1 = 0;
            }
            if (c2 > 0x80) {
                c2 = 0x80;
            } else if (c2 < 0) {
                c2 = 0;
            }
            if (c0 + c1 + c2 == 0) {
                return;
            }
            if (c0 + c1 + c2 < 0x180) {
                tex = (u16 *)((u8 *)D_800A3154.p + f->tex);
                gt->xy2 = ft->xy2;
                gt->xy1 = ft->xy1;
                gt->xy0 = ft->xy0;
                gt->uv0 = tex[0];
                gt->uv1 = *(u32 *)(tex + 8);
                gt->uv2 = tex[4];
                gt->clut = tex[12];
                gt->r0 = c0;
                gt->g0 = c0;
                gt->b0 = c0;
                gt->r1 = c1;
                gt->g1 = c1;
                gt->b1 = c1;
                gt->r2 = c2;
                gt->g2 = c2;
                gt->b2 = c2;
                *(u32 *)&gt2->r0 = *(u32 *)&gt->r0;
                gt2->xy0 = gt->xy0;
                *(u32 *)&gt2->uv0 = *(u32 *)&gt->uv0;
                *(u32 *)&gt2->r1 = *(u32 *)&gt->r1;
                gt2->xy1 = gt->xy1;
                gt2->uv1 = *(u32 *)(tex + 10);
                *(u32 *)&gt2->r2 = *(u32 *)&gt->r2;
                gt2->xy2 = gt->xy2;
                *(u32 *)&gt2->uv2 = *(u32 *)&gt->uv2;
                gt2->clut = tex[f->clut + 14];
                setlen(gt, 9);
                setcode(gt, 0x34);
                setlen(gt2, 9);
                setcode(gt2, 0x34);
                setSemiTrans(gt, 1);
                setSemiTrans(gt2, 1);
                if (gCurOt + D_800A326C >= gCurOt && gCurOt + D_800A326C < gCurOt + 0x9FF) {
                    AddPrim(gCurOt + D_800A326C, gt2);
                }
                if (gCurOt + D_800A326C >= gCurOt && gCurOt + D_800A326C < gCurOt + 0x9FF) {
                    AddPrim(gCurOt + D_800A326C, gt);
                }
                gt2++;
                gNextPrim = gt2;
                return;
            }
        }
        tex = (u16 *)((u8 *)D_800A3154.p + f->tex);
        ft->uv0 = tex[0];
        ft->uv1 = *(u32 *)(tex + 2);
        ft->uv2 = tex[4];
        ft->clut = tex[f->clut + 14];
        setlen(ft, 7);
        setcode(ft, 0x25);
        if (gCurOt + D_800A326C >= gCurOt && gCurOt + D_800A326C < gCurOt + 0x9FF) {
            AddPrim(gCurOt + D_800A326C, ft);
        }
        ft++;
        gNextPrim = ft;
    }
}

void func_8002D46C(Unk8002DB90_Face *f) {
    Unk80022D60_FT3 *prim = gNextPrim;
    u16 *tex;
    u32 *ot;

    if (RotNclip3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800A2EFC, &D_800A326C, &D_800A3394) > 0 && !(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = gteMaxSz3();
        tex = (u16 *)((u8 *)D_800A3154.p + f->tex);
        prim->uv0 = tex[0];
        prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->clut = tex[f->clut + 14];
        setlen(prim, 7);
        setcode(prim, 0x27);
        ot = gCurOt + D_800A326C;
        if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
            AddPrim(ot, prim);
        }
        prim++;
        gNextPrim = prim;
    }
}

void func_8002D5B4(Unk8002DB90_Face *f) {
    Unk80022D60_FT3 *ft = gNextPrim;
    Unk8002CFBC_Prim *gt = gNextPrim;
    Unk8002CFBC_Prim *gt2 = gt + 1;
    u16 *tex;
    VECTOR v;
    s32 sz0, sz1, sz2;
    s32 c0, c1, c2;

    D_800A326C = RotTransPers3(f->v[2], f->v[1], f->v[0], &ft->xy0, &ft->xy1, &ft->xy2, &D_800A2EFC, &D_800A3394);
    if (!(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = gteMaxSz3();
        sz0 = func_80029334();
        if (sz0 < D_800A3264) {
            func_80070F5C(&sz0, &sz1, &sz2);
            sz0 >>= 3;
            sz1 >>= 3;
            sz2 >>= 3;
            RotTrans(f->v[2], &v, &D_800A3394);
            c0 = abs(v.vx) >> 3;
            RotTrans(f->v[1], &v, &D_800A3394);
            c1 = abs(v.vx) >> 3;
            RotTrans(f->v[0], &v, &D_800A3394);
            c2 = abs(v.vx) >> 3;
            sz0 = 0x80 - (D_800A3264 - sz0) * 2;
            sz1 = 0x80 - (D_800A3264 - sz1) * 2;
            sz2 = 0x80 - (D_800A3264 - sz2) * 2;
            c0 += sz0;
            c1 += sz1;
            c2 += sz2;
            if (c0 > 0x80) {
                c0 = 0x80;
            } else if (c0 < 0) {
                c0 = 0;
            }
            if (c1 > 0x80) {
                c1 = 0x80;
            } else if (c1 < 0) {
                c1 = 0;
            }
            if (c2 > 0x80) {
                c2 = 0x80;
            } else if (c2 < 0) {
                c2 = 0;
            }
            if (c0 + c1 + c2 == 0) {
                return;
            }
            if (c0 + c1 + c2 < 0x180) {
                tex = (u16 *)((u8 *)D_800A3154.p + f->tex);
                gt->xy2 = ft->xy2;
                gt->xy1 = ft->xy1;
                gt->xy0 = ft->xy0;
                gt->uv0 = tex[0];
                gt->uv1 = *(u32 *)(tex + 8);
                gt->uv2 = tex[4];
                gt->clut = tex[12];
                gt->r0 = c0;
                gt->g0 = c0;
                gt->b0 = c0;
                gt->r1 = c1;
                gt->g1 = c1;
                gt->b1 = c1;
                gt->r2 = c2;
                gt->g2 = c2;
                gt->b2 = c2;
                *(u32 *)&gt2->r0 = *(u32 *)&gt->r0;
                gt2->xy0 = gt->xy0;
                *(u32 *)&gt2->uv0 = *(u32 *)&gt->uv0;
                *(u32 *)&gt2->r1 = *(u32 *)&gt->r1;
                gt2->xy1 = gt->xy1;
                gt2->uv1 = *(u32 *)(tex + 10);
                *(u32 *)&gt2->r2 = *(u32 *)&gt->r2;
                gt2->xy2 = gt->xy2;
                *(u32 *)&gt2->uv2 = *(u32 *)&gt->uv2;
                gt2->clut = tex[f->clut + 14];
                setlen(gt, 9);
                setcode(gt, 0x34);
                setlen(gt2, 9);
                setcode(gt2, 0x34);
                setSemiTrans(gt, 1);
                setSemiTrans(gt2, 1);
                if (gCurOt + D_800A326C >= gCurOt && gCurOt + D_800A326C < gCurOt + 0x9FF) {
                    AddPrim(gCurOt + D_800A326C, gt2);
                }
                if (gCurOt + D_800A326C >= gCurOt && gCurOt + D_800A326C < gCurOt + 0x9FF) {
                    AddPrim(gCurOt + D_800A326C, gt);
                }
                gt2++;
                gNextPrim = gt2;
                return;
            }
        }
        tex = (u16 *)((u8 *)D_800A3154.p + f->tex);
        ft->uv0 = tex[0];
        ft->uv1 = *(u32 *)(tex + 2);
        ft->uv2 = tex[4];
        ft->clut = tex[f->clut + 14];
        setlen(ft, 7);
        setcode(ft, 0x25);
        if (gCurOt + D_800A326C >= gCurOt && gCurOt + D_800A326C < gCurOt + 0x9FF) {
            AddPrim(gCurOt + D_800A326C, ft);
        }
        ft++;
        gNextPrim = ft;
    }
}

void func_8002DA54(Unk8002DB90_Face *f) {
    Unk80022D60_FT3 *prim = gNextPrim;
    u16 *tex;
    u32 *ot;

    D_800A326C = RotTransPers3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800A2EFC, &D_800A3394);
    if (!(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = gteMaxSz3();
        tex = (u16 *)((u8 *)D_800A3154.p + f->tex);
        prim->uv0 = tex[0];
        prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->clut = tex[f->clut + 14];
        setlen(prim, 7);
        setcode(prim, 0x27);
        ot = gCurOt + D_800A326C;
        if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
            AddPrim(ot, prim);
        }
        prim++;
        gNextPrim = prim;
    }
}

void func_8002DB90(Unk8002DB90_Face *f) {
    Unk80022D60_FT3 *prim = gNextPrim;
    u16 *tex;
    u32 *ot;

    D_800A326C = RotTransPers3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800A2EFC, &D_800A3394);
    if (!(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = gteMaxSz3();
        tex = (u16 *)((u8 *)D_800A3154.p + f->tex);
        prim->uv0 = tex[0];
        prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->clut = tex[f->clut + 14];
        setlen(prim, 7);
        setcode(prim, 0x25);
        ot = gCurOt + D_800A326C;
        if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
            AddPrim(ot, prim);
        }
        prim++;
        gNextPrim = prim;
    }
}

void func_8002DCCC(Unk8002DB90_Face *f) {
    Unk8002CE64_Prim *prim = D_800A30A4;
    u16 *tex;
    u32 *ot;
    s32 z;
    s16 c;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &D_800A2EFC, &D_800A326C, &D_800A3394) > 0 && !(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = z = gteMaxSz4();
        if (z > D_800A2A22) {
            c = (0x100 - (z - D_800A2A22)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            tex = (u16 *)((u8 *)D_800A3154.p + f->tex);
            prim->uv0 = tex[0];
            *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
            prim->uv2 = tex[4];
            prim->uv3 = tex[6];
            prim->clut = tex[f->clut + 14];
            prim->r0 = c;
            prim->g0 = c;
            prim->b0 = c;
            ot = gCurOt + D_800A326C;
            if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                AddPrim(ot, prim);
            }
            D_800A30A4++;
        }
    }
}

void func_8002DE8C(Unk8002DB90_Face *f) {
    Unk8002CE64_Prim *prim = gNextPrim;
    u16 *tex;
    u32 *ot;
    s32 z;
    s16 c;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &D_800A2EFC, &D_800A326C, &D_800A3394) > 0 && !(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = z = gteMaxSz4();
        if (z > D_800A2A22) {
            c = (0x100 - (z - D_800A2A22)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            tex = (u16 *)((u8 *)D_800A3154.p + f->tex);
            prim->uv0 = tex[0];
            *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
            prim->uv2 = tex[4];
            prim->uv3 = tex[6];
            prim->clut = tex[f->clut + 14];
            prim->r0 = c;
            prim->g0 = c;
            prim->b0 = c;
            setlen(prim, 9);
            setcode(prim, 0x2E);
            ot = gCurOt + D_800A326C;
            if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                AddPrim(ot, prim);
            }
            prim++;
            gNextPrim = prim;
        }
    }
}

void func_8002E050(Unk8002DB90_Face *f) {
    Unk8002CE64_Prim *prim = D_800A30A4;
    u16 *tex;
    u32 *ot;
    s32 z;
    s16 c;

    D_800A326C = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &D_800A2EFC, &D_800A3394);
    if (!(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = z = gteMaxSz4();
        if (z > D_800A2A22) {
            c = (0x100 - (z - D_800A2A22)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            tex = (u16 *)((u8 *)D_800A3154.p + f->tex);
            prim->uv0 = tex[0];
            *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
            prim->uv2 = tex[4];
            prim->uv3 = tex[6];
            prim->clut = tex[f->clut + 14];
            prim->r0 = c;
            prim->g0 = c;
            prim->b0 = c;
            ot = gCurOt + D_800A326C;
            if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                AddPrim(ot, prim);
            }
            D_800A30A4++;
        }
    }
}

void func_8002E204(Unk8002DB90_Face *f) {
    Unk8002CE64_Prim *prim = gNextPrim;
    u16 *tex;
    u32 *ot;
    s32 z;
    s16 c;

    D_800A326C = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &D_800A2EFC, &D_800A3394);
    if (!(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = z = gteMaxSz4();
        if (z > D_800A2A22) {
            c = (0x100 - (z - D_800A2A22)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            tex = (u16 *)((u8 *)D_800A3154.p + f->tex);
            prim->uv0 = tex[0];
            *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
            prim->uv2 = tex[4];
            prim->uv3 = tex[6];
            prim->clut = tex[f->clut + 14];
            prim->r0 = c;
            prim->g0 = c;
            prim->b0 = c;
            setlen(prim, 9);
            setcode(prim, 0x2E);
            ot = gCurOt + D_800A326C;
            if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                AddPrim(ot, prim);
            }
            prim++;
            gNextPrim = prim;
        }
    }
}

void func_8002E3BC(Unk8002DB90_Face *f) {
    Unk8002CE64_Prim *prim = D_800A30A4;
    u16 *tex;
    u32 *ot;
    s32 z;
    s16 c;

    D_800A326C = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &D_800A2EFC, &D_800A3394);
    if (!(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = z = gteMaxSz4();
        if (z > D_800A2A22) {
            c = (0x100 - (z - D_800A2A22)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            tex = (u16 *)((u8 *)D_800A3154.p + f->tex);
            prim->uv0 = tex[0];
            *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
            prim->uv2 = tex[4];
            prim->uv3 = tex[6];
            prim->clut = tex[f->clut + 14];
            prim->r0 = c;
            prim->g0 = c;
            prim->b0 = c;
            ot = gCurOt + D_800A326C;
            if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                AddPrim(ot, prim);
            }
            D_800A30A4++;
        }
    }
}

void func_8002E570(Unk8002DB90_Face *f) {
    Unk8002CE64_Prim *prim = D_800A30A4;
    u16 *tex;
    u32 *ot;
    s32 z;
    s16 c;

    D_800A326C = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &D_800A2EFC, &D_800A3394);
    if (!(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = z = gteMaxSz4();
        if (z > D_800A2A22) {
            c = (0x100 - (z - D_800A2A22)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            tex = (u16 *)((u8 *)D_800A3154.p + f->tex);
            prim->uv1 = tex[0];
            prim->uv0 = tex[2];
            prim->uv3 = tex[4];
            prim->uv2 = tex[6];
            prim->clut = tex[f->clut + 14];
            prim->tpage = tex[3];
            prim->r0 = c;
            prim->g0 = c;
            prim->b0 = c;
            ot = gCurOt + D_800A326C;
            if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                AddPrim(ot, prim);
            }
            D_800A30A4++;
        }
    }
}

void func_8002E730(Unk8002DB90_Face *f) {
    Unk80022D60_FT3 *prim = gNextPrim;
    u16 *tex;
    u32 *ot;
    s32 z;
    s16 c;

    if (RotNclip3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800A2EFC, &D_800A326C, &D_800A3394) > 0 && !(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = z = gteMaxSz3();
        if (z > D_800A2A22) {
            c = (0x100 - (z - D_800A2A22)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            tex = (u16 *)((u8 *)D_800A3154.p + f->tex);
            prim->uv0 = tex[0];
            prim->uv1 = *(u32 *)(tex + 2);
            prim->uv2 = tex[4];
            prim->clut = tex[f->clut + 14];
            prim->r0 = c;
            prim->g0 = c;
            prim->b0 = c;
            setlen(prim, 7);
            setcode(prim, 0x24);
            ot = gCurOt + D_800A326C;
            if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                AddPrim(ot, prim);
            }
            prim++;
            gNextPrim = prim;
        }
    }
}

void func_8002E8D4(Unk8002DB90_Face *f) {
    Unk80022D60_FT3 *prim = gNextPrim;
    u16 *tex;
    u32 *ot;
    s32 z;
    s16 c;

    if (RotNclip3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800A2EFC, &D_800A326C, &D_800A3394) > 0 && !(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = z = gteMaxSz3();
        if (z > D_800A2A22) {
            c = (0x100 - (z - D_800A2A22)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            tex = (u16 *)((u8 *)D_800A3154.p + f->tex);
            prim->uv0 = tex[0];
            prim->uv1 = *(u32 *)(tex + 2);
            prim->uv2 = tex[4];
            prim->clut = tex[f->clut + 14];
            prim->r0 = c;
            prim->g0 = c;
            prim->b0 = c;
            setlen(prim, 7);
            setcode(prim, 0x26);
            ot = gCurOt + D_800A326C;
            if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                AddPrim(ot, prim);
            }
            prim++;
            gNextPrim = prim;
        }
    }
}

void func_8002EA78(Unk8002DB90_Face *f) {
    Unk80022D60_FT3 *prim = gNextPrim;
    u16 *tex;
    u32 *ot;
    s32 z;
    s16 c;

    D_800A326C = RotTransPers3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800A2EFC, &D_800A3394);
    if (!(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = z = gteMaxSz3();
        if (z > D_800A2A22) {
            c = (0x100 - (z - D_800A2A22)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            tex = (u16 *)((u8 *)D_800A3154.p + f->tex);
            prim->uv0 = tex[0];
            prim->uv1 = *(u32 *)(tex + 2);
            prim->uv2 = tex[4];
            prim->clut = tex[f->clut + 14];
            prim->r0 = c;
            prim->g0 = c;
            prim->b0 = c;
            setlen(prim, 7);
            setcode(prim, 0x24);
            ot = gCurOt + D_800A326C;
            if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                AddPrim(ot, prim);
            }
            prim++;
            gNextPrim = prim;
        }
    }
}

void func_8002EC10(Unk8002DB90_Face *f) {
    Unk80022D60_FT3 *prim = gNextPrim;
    u16 *tex;
    u32 *ot;
    s32 z;
    s16 c;

    D_800A326C = RotTransPers3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800A2EFC, &D_800A3394);
    if (!(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = z = gteMaxSz3();
        if (z > D_800A2A22) {
            c = (0x100 - (z - D_800A2A22)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            tex = (u16 *)((u8 *)D_800A3154.p + f->tex);
            prim->uv0 = tex[0];
            prim->uv1 = *(u32 *)(tex + 2);
            prim->uv2 = tex[4];
            prim->clut = tex[f->clut + 14];
            prim->r0 = c;
            prim->g0 = c;
            prim->b0 = c;
            setlen(prim, 7);
            setcode(prim, 0x26);
            ot = gCurOt + D_800A326C;
            if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                AddPrim(ot, prim);
            }
            prim++;
            gNextPrim = prim;
        }
    }
}

void func_8002EDA8(Unk8002DB90_Face *f) {
    Unk80022D60_FT3 *prim = gNextPrim;
    u16 *tex;
    u32 *ot;
    s32 z;
    s16 c;

    D_800A326C = RotTransPers3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800A2EFC, &D_800A3394);
    if (!(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = z = gteMaxSz3();
        if (z > D_800A2A22) {
            c = (0x100 - (z - D_800A2A22)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            tex = (u16 *)((u8 *)D_800A3154.p + f->tex);
            prim->uv0 = tex[0];
            prim->uv1 = *(u32 *)(tex + 2);
            prim->uv2 = tex[4];
            prim->clut = tex[f->clut + 14];
            prim->r0 = c;
            prim->g0 = c;
            prim->b0 = c;
            setlen(prim, 7);
            setcode(prim, 0x24);
            ot = gCurOt + D_800A326C;
            if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                AddPrim(ot, prim);
            }
            prim++;
            gNextPrim = prim;
        }
    }
}

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
    u16 uv0;
    u16 clut;
    u8 r1, g1, b1, p1;
    s32 xy1;
    u16 uv1;
    u16 tpage;
    u8 r2, g2, b2, p2;
    s32 xy2;
    u16 uv2;
    u16 pad2;
    u8 r3, g3, b3, p3;
    s32 xy3;
    u16 uv3;
    u16 pad3;
} Unk8002EF40_Prim;

void func_8002EF40(Unk8002DB90_Face *f) {
    Unk8002CE64_Prim *ft = D_800A31C4;
    Unk8002EF40_Prim *gt = gNextPrim;
    Unk8002EF40_Prim *gt2 = gt + 1;
    u16 *tex;
    VECTOR v;
    s32 sz0, sz1, sz2, sz3;
    s32 c0, c1, c2, c3;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &ft->xy0, &ft->xy1, &ft->xy3, &ft->xy2, &D_800A2EFC, &D_800A326C, &D_800A3394) > 0 && !(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = gteMaxSz4();
        sz0 = gteMinSz4();
        if (sz0 < D_800A3264) {
            func_80070F7C(&sz0, &sz1, &sz2, &sz3);
            sz0 >>= 3;
            sz1 >>= 3;
            sz2 >>= 3;
            sz3 >>= 3;
            RotTrans(f->v[3], &v, &D_800A3394);
            c0 = abs(v.vx) >> 3;
            RotTrans(f->v[2], &v, &D_800A3394);
            c1 = abs(v.vx) >> 3;
            RotTrans(f->v[1], &v, &D_800A3394);
            c3 = abs(v.vx) >> 3;
            RotTrans(f->v[0], &v, &D_800A3394);
            c2 = abs(v.vx) >> 3;
            sz0 = 0x80 - (D_800A3264 - sz0) * 2;
            sz1 = 0x80 - (D_800A3264 - sz1) * 2;
            sz2 = 0x80 - (D_800A3264 - sz2) * 2;
            sz3 = 0x80 - (D_800A3264 - sz3) * 2;
            c0 += sz0;
            c1 += sz1;
            c2 += sz3;
            c3 += sz2;
            if (c0 > 0x80) {
                c0 = 0x80;
            } else if (c0 < 0) {
                c0 = 0;
            }
            if (c1 > 0x80) {
                c1 = 0x80;
            } else if (c1 < 0) {
                c1 = 0;
            }
            if (c2 > 0x80) {
                c2 = 0x80;
            } else if (c2 < 0) {
                c2 = 0;
            }
            if (c3 > 0x80) {
                c3 = 0x80;
            } else if (c3 < 0) {
                c3 = 0;
            }
            if (c0 + c1 + c2 + c3 == 0) {
                return;
            }
            if (c0 + c1 + c2 + c3 < 0x200) {
                tex = (u16 *)((u8 *)D_800A3154.p + f->tex);
                gt->xy3 = ft->xy3;
                gt->xy2 = ft->xy2;
                gt->xy1 = ft->xy1;
                gt->xy0 = ft->xy0;
                gt->uv1 = tex[0];
                gt->uv0 = tex[2];
                gt->uv3 = tex[4];
                gt->uv2 = tex[6];
                gt->tpage = tex[9];
                gt->clut = tex[12];
                gt->r0 = c0;
                gt->g0 = c0;
                gt->b0 = c0;
                gt->r1 = c1;
                gt->g1 = c1;
                gt->b1 = c1;
                gt->r2 = c2;
                gt->g2 = c2;
                gt->b2 = c2;
                gt->r3 = c3;
                gt->g3 = c3;
                gt->b3 = c3;
                *(u32 *)&gt2->r0 = *(u32 *)&gt->r0;
                gt2->xy0 = gt->xy0;
                *(u32 *)&gt2->uv0 = *(u32 *)&gt->uv0;
                *(u32 *)&gt2->r1 = *(u32 *)&gt->r1;
                gt2->xy1 = gt->xy1;
                *(u32 *)&gt2->uv1 = *(u32 *)&gt->uv1;
                *(u32 *)&gt2->r2 = *(u32 *)&gt->r2;
                gt2->xy2 = gt->xy2;
                *(u32 *)&gt2->uv2 = *(u32 *)&gt->uv2;
                *(u32 *)&gt2->r3 = *(u32 *)&gt->r3;
                gt2->xy3 = gt->xy3;
                *(u32 *)&gt2->uv3 = *(u32 *)&gt->uv3;
                gt2->tpage = tex[11];
                gt2->clut = tex[f->clut + 14];
                setlen(gt, 12);
                setcode(gt, 0x3C);
                setlen(gt2, 12);
                setcode(gt2, 0x3C);
                setSemiTrans(gt, 1);
                setSemiTrans(gt2, 1);
                if (gCurOt + D_800A326C >= gCurOt && gCurOt + D_800A326C < gCurOt + 0x9FF) {
                    AddPrim(gCurOt + D_800A326C, gt2);
                }
                if (gCurOt + D_800A326C >= gCurOt && gCurOt + D_800A326C < gCurOt + 0x9FF) {
                    AddPrim(gCurOt + D_800A326C, gt);
                }
                gt2++;
                gNextPrim = gt2;
                return;
            }
        }
        tex = (u16 *)((u8 *)D_800A3154.p + f->tex);
        ft->uv1 = tex[0];
        ft->uv0 = tex[2];
        ft->uv3 = tex[4];
        ft->uv2 = tex[6];
        ft->clut = tex[f->clut + 14];
        ft->tpage = tex[3];
        if (gCurOt + D_800A326C >= gCurOt && gCurOt + D_800A326C < gCurOt + 0x9FF) {
            AddPrim(gCurOt + D_800A326C, ft);
        }
        D_800A31C4++;
    }
}

void func_8002F4F4(Unk8002DB90_Face *f) {
    Unk8002CE64_Prim *prim = D_800A30A4;
    u16 *tex;
    u32 *ot;
    s32 z;
    s16 c;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &D_800A2EFC, &D_800A326C, &D_800A3394) > 0 && !(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = z = gteMaxSz4();
        if (z > D_800A2A22) {
            c = (0x100 - (z - D_800A2A22)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            tex = (u16 *)((u8 *)D_800A3154.p + f->tex);
            prim->uv1 = tex[0];
            prim->uv0 = tex[2];
            prim->uv3 = tex[4];
            prim->uv2 = tex[6];
            prim->clut = tex[f->clut + 14];
            prim->tpage = tex[3];
            prim->r0 = c;
            prim->g0 = c;
            prim->b0 = c;
            ot = gCurOt + D_800A326C;
            if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                AddPrim(ot, prim);
            }
            D_800A30A4++;
        }
    }
}

void func_8002F6C0(Unk8002DB90_Face *f) {
    Unk8002CE64_Prim *prim = D_800A30A4;
    u16 *tex;
    u32 *ot;
    s32 z;
    s16 c;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &D_800A2EFC, &D_800A326C, &D_800A3394) > 0 && !(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = z = gteMaxSz4();
        if (z > D_800A2A22) {
            c = (0x100 - (z - D_800A2A22)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            tex = (u16 *)((u8 *)D_800A3154.p + f->tex);
            prim->uv1 = tex[0];
            prim->uv0 = tex[2];
            prim->uv3 = tex[4];
            prim->uv2 = tex[6];
            prim->clut = tex[f->clut + 14];
            prim->tpage = tex[3];
            prim->r0 = c;
            prim->g0 = c;
            prim->b0 = c;
            SetSemiTrans(prim, 1);
            ot = gCurOt + D_800A326C;
            if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                AddPrim(ot, prim);
            }
            D_800A30A4++;
        }
    }
}

void func_8002F894(Unk8002DB90_Face *f) {
    Unk8002CE64_Prim *prim = D_800A30A4;
    u16 *tex;
    u32 *ot;
    s32 z;
    s16 c;
    s16 a;
    s32 r;
    s32 dx;
    s32 dz;
    SVECTOR p0;
    SVECTOR p1;
    SVECTOR p2;
    SVECTOR p3;
    SVECTOR unused;

    a = -angleXZ((Vec3s *)&gCameraPos, (Vec3s *)f->v[0]);
    r = f->v[1]->vx;
    dx = (D_800854C0[(a + 0x400) & 0xFFF] * r) >> 12;
    dz = (D_800854C0[a & 0xFFF] * r) >> 12;
    p0.vx = p3.vx = f->v[0]->vx - dx;
    p0.vz = p3.vz = f->v[0]->vz + dz;
    p1.vx = p2.vx = f->v[0]->vx + dx;
    p1.vz = p2.vz = f->v[0]->vz - dz;
    p0.vy = p1.vy = f->v[2]->vy;
    p2.vy = p3.vy = f->v[0]->vy;
    D_800A326C = RotTransPers4(&p0, &p1, &p2, &p3, &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &D_800A2EFC, &D_800A3394);
    if (!(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = z = gteMaxSz4();
        if (z > D_800A2A22) {
            c = (0x100 - (z - D_800A2A22)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            tex = (u16 *)((u8 *)D_800A3154.p + f->tex);
            prim->uv0 = tex[0];
            *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
            prim->uv2 = tex[4];
            prim->uv3 = tex[6];
            prim->clut = tex[f->clut + 14];
            prim->r0 = c;
            prim->g0 = c;
            prim->b0 = c;
            ot = gCurOt + D_800A326C;
            if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                AddPrim(ot, prim);
            }
            D_800A30A4++;
        }
    }
}

typedef struct {
    u8 addr[3];
    u8 len;
    u8 r0, g0, b0, code;
    s32 xy0;
    s32 uv0;
    s32 xy1;
    s32 uv1;
    s32 xy2;
    u8 u2, v2;
    u16 pad2;
    s32 xy3;
    u8 u3, v3;
    u16 pad3;
} Unk8002FB4C_Prim;

void func_8002FB4C(Unk8002DB90_Face *f) {
    u16 *tex;
    u32 *ot;
    s32 z;
    s16 c;
    s16 a;
    s32 r;
    s32 dx;
    s32 dz;
    u8 cr;
    u8 cg;
    u8 cb;
    s16 t;
    SVECTOR p0;
    SVECTOR p1;
    SVECTOR p2;
    SVECTOR p3;
    SVECTOR unused;
    Unk8002FB4C_Prim *prim;

    prim = gNextPrim;
    a = -angleXZ((Vec3s *)&gCameraPos, (Vec3s *)f->v[0]);
    r = f->v[1]->vx;
    dx = (D_800854C0[(a + 0x400) & 0xFFF] * r) >> 12;
    dz = (D_800854C0[a & 0xFFF] * r) >> 12;
    p0.vx = p3.vx = f->v[0]->vx - dx;
    p0.vz = p3.vz = f->v[0]->vz + dz;
    p1.vx = p2.vx = f->v[0]->vx + dx;
    p1.vz = p2.vz = f->v[0]->vz - dz;
    p0.vy = p1.vy = f->v[2]->vy;
    p2.vy = p3.vy = f->v[0]->vy;
    D_800A326C = RotTransPers4(&p0, &p1, &p2, &p3, &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &D_800A2EFC, &D_800A3394);
    D_800A326C = z = gteMaxSz4();
    if (z > D_800A2A22) {
        c = (0x100 - (z - D_800A2A22)) >> 1;
        if (c > 0x80) {
            c = 0x80;
        }
    } else {
        c = 0x80;
    }
    if (c > 0) {
        switch (f->tex / 44U) {
        case 0:
            cr = 0x40;
            cg = 0x40;
            cb = 0x40;
            break;
        case 1:
            cr = 0x40;
            cb = 0;
            cg = 0;
            break;
        case 2:
            cg = 0;
            cr = 0;
            cb = 0x40;
            break;
        case 3:
            cb = 0;
            cr = 0;
            cg = 0x40;
            break;
        default:
            cb = 0;
            cr = 0x80;
            cg = 0x40;
            cb = 0x20;
            break;
        }
        t = c << 5;
        cr = lerp12(0, cr, t);
        cg = lerp12(0, cg, t);
        cb = lerp12(0, cb, t);
        tex = (u16 *)((u8 *)D_800A3154.p + 0xC34);
        prim->uv0 = *(s32 *)&tex[0];
        prim->uv1 = *(s32 *)&tex[10];
        *(u16 *)&prim->u2 = tex[4];
        *(u16 *)&prim->u3 = tex[6];
        prim->code = 0x2C;
        prim->len = 9;
        prim->r0 = cr;
        prim->g0 = cg;
        prim->b0 = cb;
        prim->code = (prim->code & 0xFE) | 2;
        ot = gCurOt + D_800A326C;
        if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
            AddPrim(ot, prim);
        }
        prim++;
        gNextPrim = prim;
    }
}

void func_8002FEB8(void) {
}

typedef struct {
    s16 unk0;
    s16 unk2;
} Unk80030090Pt;

typedef struct {
    Unk80030090Pt *p[3];
} Unk80030090;

typedef struct {
    Unk80030090Pt *p[4];
} Unk8002FEC0;

void func_8002FEC0(Unk8002FEC0 *quad) {
    Unk80030090Pt *ref;
    s16 max;

    if (D_801F7D50.unk0 == NULL) {
        ref = (Unk80030090Pt *)D_801F7D44->vals;
    } else {
        ref = (Unk80030090Pt *)D_801F7D50.unk0->vals;
    }
    max = quad->p[0]->unk2;
    if (max < quad->p[1]->unk2) {
        max = quad->p[1]->unk2;
    }
    if (max < quad->p[2]->unk2) {
        max = quad->p[2]->unk2;
    }
    if (max < quad->p[3]->unk2) {
        max = quad->p[3]->unk2;
    }
    if (max - ref->unk2 > 0x200) {
        func_8002B674(quad);
    } else {
        func_8002E3BC((Unk8002DB90_Face *)quad);
    }
}

void func_8002FFA8(Unk8002FEC0 *quad) {
    Unk80030090Pt *ref;
    s16 max;

    if (D_801F7D50.unk0 == NULL) {
        ref = (Unk80030090Pt *)D_801F7D44->vals;
    } else {
        ref = (Unk80030090Pt *)D_801F7D50.unk0->vals;
    }
    max = quad->p[0]->unk2;
    if (max < quad->p[1]->unk2) {
        max = quad->p[1]->unk2;
    }
    if (max < quad->p[2]->unk2) {
        max = quad->p[2]->unk2;
    }
    if (max < quad->p[3]->unk2) {
        max = quad->p[3]->unk2;
    }
    if (max - ref->unk2 > 0x200) {
        func_8002EF40(quad);
    } else {
        func_8002E570((Unk8002DB90_Face *)quad);
    }
}

void func_80030090(Unk80030090 *tri) {
    Unk80030090Pt *ref;
    s16 max;

    if (D_801F7D50.unk0 == NULL) {
        ref = (Unk80030090Pt *)D_801F7D44->vals;
    } else {
        ref = (Unk80030090Pt *)D_801F7D50.unk0->vals;
    }
    max = tri->p[0]->unk2;
    if (max < tri->p[1]->unk2) {
        max = tri->p[1]->unk2;
    }
    if (max < tri->p[2]->unk2) {
        max = tri->p[2]->unk2;
    }
    if (max - ref->unk2 > 0x200) {
        func_8002CFBC((Unk8002DB90_Face *)tri);
    } else {
        func_8002EDA8((Unk8002DB90_Face *)tri);
    }
}

void func_80030154(Unk8002DB90_Face *f) {
    Unk8002CE64_Prim *ft = gNextPrim;
    Unk8002B674_Prim *gt = gNextPrim;
    Unk8002B674_Prim *gt2 = gt + 1;
    u16 *tex;
    VECTOR v;
    s32 sz0, sz1, sz2, sz3;
    s32 c0, c1, c2, c3;
    s32 z;

    D_800A326C = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &ft->xy0, &ft->xy1, &ft->xy3, &ft->xy2, &D_800A2EFC, &D_800A3394);
    if (!(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = gteMaxSz4();
        sz0 = gteMinSz4();
        z = (sz0 + D_800A326C) >> 1;
        sz0 = gteMinSz4();
        if (sz0 < D_800A3264) {
            func_80070F7C(&sz0, &sz1, &sz2, &sz3);
            sz0 >>= 3;
            sz1 >>= 3;
            sz2 >>= 3;
            sz3 >>= 3;
            RotTrans(f->v[3], &v, &D_800A3394);
            c0 = abs(v.vx) >> 3;
            RotTrans(f->v[2], &v, &D_800A3394);
            c1 = abs(v.vx) >> 3;
            RotTrans(f->v[1], &v, &D_800A3394);
            c3 = abs(v.vx) >> 3;
            RotTrans(f->v[0], &v, &D_800A3394);
            c2 = abs(v.vx) >> 3;
            sz0 = 0x80 - (D_800A3264 - sz0) * 2;
            sz1 = 0x80 - (D_800A3264 - sz1) * 2;
            sz2 = 0x80 - (D_800A3264 - sz2) * 2;
            sz3 = 0x80 - (D_800A3264 - sz3) * 2;
            c0 += sz0;
            c1 += sz1;
            c2 += sz3;
            c3 += sz2;
            if (c0 > 0x40) {
                c0 = 0x40;
            } else if (c0 < 0) {
                c0 = 0;
            }
            if (c1 > 0x40) {
                c1 = 0x40;
            } else if (c1 < 0) {
                c1 = 0;
            }
            if (c2 > 0x40) {
                c2 = 0x40;
            } else if (c2 < 0) {
                c2 = 0;
            }
            if (c3 > 0x40) {
                c3 = 0x40;
            } else if (c3 < 0) {
                c3 = 0;
            }
            if (c0 + c1 + c2 + c3 == 0) {
                return;
            }
            if (c0 + c1 + c2 + c3 < 0x100) {
                tex = (u16 *)((u8 *)D_800A3154.p + f->tex);
                gt->xy3 = ft->xy3;
                gt->xy2 = ft->xy2;
                gt->xy1 = ft->xy1;
                gt->xy0 = ft->xy0;
                gt->uv0 = tex[0];
                gt->uv1 = *(u32 *)(tex + 8);
                gt->uv2 = tex[4];
                gt->uv3 = tex[6];
                gt->clut = tex[12];
                *(u32 *)&gt2->r0 = *(u32 *)&gt->r0;
                gt2->xy0 = gt->xy0;
                *(u32 *)&gt2->uv0 = *(u32 *)&gt->uv0;
                *(u32 *)&gt2->r1 = *(u32 *)&gt->r1;
                gt2->xy1 = gt->xy1;
                gt2->uv1 = *(u32 *)(tex + 10);
                *(u32 *)&gt2->r2 = *(u32 *)&gt->r2;
                gt2->xy2 = gt->xy2;
                *(u32 *)&gt2->uv2 = *(u32 *)&gt->uv2;
                *(u32 *)&gt2->r3 = *(u32 *)&gt->r3;
                gt2->xy3 = gt->xy3;
                *(u32 *)&gt2->uv3 = *(u32 *)&gt->uv3;
                gt2->clut = tex[f->clut + 14];
                gt2->r0 = c0;
                gt2->g0 = c0;
                gt2->b0 = c0;
                gt2->r1 = c1;
                gt2->g1 = c1;
                gt2->b1 = c1;
                gt2->r2 = c2;
                gt2->g2 = c2;
                gt2->b2 = c2;
                gt2->r3 = c3;
                gt2->g3 = c3;
                gt2->b3 = c3;
                c0 >>= 2;
                c1 >>= 2;
                c2 >>= 2;
                c3 >>= 2;
                gt->r0 = c0;
                gt->g0 = c0;
                gt->b0 = c0;
                gt->r1 = c1;
                gt->g1 = c1;
                gt->b1 = c1;
                gt->r2 = c2;
                gt->g2 = c2;
                gt->b2 = c2;
                gt->r3 = c3;
                gt->g3 = c3;
                gt->b3 = c3;
                setlen(gt, 12);
                setcode(gt, 0x3C);
                setlen(gt2, 12);
                setcode(gt2, 0x3C);
                setSemiTrans(gt, 1);
                setSemiTrans(gt2, 1);
                if (gCurOt + D_800A326C >= gCurOt && gCurOt + D_800A326C < gCurOt + 0x9FF) {
                    AddPrim(gCurOt + D_800A326C, gt2);
                }
                if (gCurOt + D_800A326C >= gCurOt && gCurOt + D_800A326C < gCurOt + 0x9FF) {
                    AddPrim(gCurOt + D_800A326C, gt);
                }
                gt2++;
                gNextPrim = gt2;
                return;
            }
        }
        tex = (u16 *)((u8 *)D_800A3154.p + f->tex);
        ft->uv0 = tex[0];
        *(u32 *)&ft->uv1 = *(u32 *)(tex + 2);
        ft->uv2 = tex[4];
        ft->uv3 = tex[6];
        ft->clut = tex[f->clut + 14];
        setlen(ft, 9);
        setcode(ft, 0x2F);
        if (gCurOt + z >= gCurOt && gCurOt + z < gCurOt + 0x9FF) {
            AddPrim(gCurOt + z, ft);
        }
        ft++;
        gNextPrim = ft;
    }
}

void func_8003072C(Unk8002DB90_Face *f) {
    Unk8002CE64_Prim *prim = gNextPrim;
    u16 *tex;
    u32 *ot;
    s32 mid;
    s16 c;

    D_800A326C = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &D_800A2EFC, &D_800A3394);
    if (!(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = gteMaxSz4();
        mid = ((s16)gteMinSz4() + D_800A326C) >> 1;
        if (D_800A326C > D_800A2A22) {
            c = (0x100 - (D_800A326C - D_800A2A22)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            tex = (u16 *)((u8 *)D_800A3154.p + f->tex);
            prim->uv0 = tex[0];
            *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
            prim->uv2 = tex[4];
            prim->uv3 = tex[6];
            prim->clut = tex[f->clut + 14];
            prim->r0 = c;
            prim->g0 = c;
            prim->b0 = c;
            setlen(prim, 9);
            setcode(prim, 0x2E);
            ot = gCurOt + mid;
            if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                AddPrim(ot, prim);
            }
            prim++;
            gNextPrim = prim;
        }
    }
}

void func_800308F8(Unk8002DB90_Face *f) {
    Unk8002CE64_Prim *ft = D_800A31C4;
    Unk8002B674_Prim *gt = gNextPrim;
    Unk8002B674_Prim *gt2 = gt + 1;
    u16 *tex;
    VECTOR v;
    s32 sz0, sz1, sz2, sz3;
    s32 c0, c1, c2, c3;

    D_800A326C = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &ft->xy0, &ft->xy1, &ft->xy3, &ft->xy2, &D_800A2EFC, &D_800A3394);
    if (!(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = gteMaxSz4();
        sz0 = gteMinSz4();
        D_800A326C = (sz0 + D_800A326C) >> 1;
        sz0 = gteMinSz4();
        if (sz0 < D_800A3264) {
            func_80070F7C(&sz0, &sz1, &sz2, &sz3);
            sz0 >>= 3;
            sz1 >>= 3;
            sz2 >>= 3;
            sz3 >>= 3;
            RotTrans(f->v[3], &v, &D_800A3394);
            c0 = abs(v.vx) >> 3;
            RotTrans(f->v[2], &v, &D_800A3394);
            c1 = abs(v.vx) >> 3;
            RotTrans(f->v[1], &v, &D_800A3394);
            c3 = abs(v.vx) >> 3;
            RotTrans(f->v[0], &v, &D_800A3394);
            c2 = abs(v.vx) >> 3;
            sz0 = 0x80 - (D_800A3264 - sz0) * 2;
            sz1 = 0x80 - (D_800A3264 - sz1) * 2;
            sz2 = 0x80 - (D_800A3264 - sz2) * 2;
            sz3 = 0x80 - (D_800A3264 - sz3) * 2;
            c0 += sz0;
            c1 += sz1;
            c2 += sz3;
            c3 += sz2;
            if (c0 > 0x80) {
                c0 = 0x80;
            } else if (c0 < 0) {
                c0 = 0;
            }
            if (c1 > 0x80) {
                c1 = 0x80;
            } else if (c1 < 0) {
                c1 = 0;
            }
            if (c2 > 0x80) {
                c2 = 0x80;
            } else if (c2 < 0) {
                c2 = 0;
            }
            if (c3 > 0x80) {
                c3 = 0x80;
            } else if (c3 < 0) {
                c3 = 0;
            }
            if (c0 + c1 + c2 + c3 == 0) {
                return;
            }
            if (c0 + c1 + c2 + c3 < 0x200) {
                tex = (u16 *)((u8 *)D_800A3154.p + f->tex);
                gt->xy3 = ft->xy3;
                gt->xy2 = ft->xy2;
                gt->xy1 = ft->xy1;
                gt->xy0 = ft->xy0;
                gt->uv0 = tex[0];
                gt->uv1 = *(u32 *)(tex + 8);
                gt->uv2 = tex[4];
                gt->uv3 = tex[6];
                gt->clut = tex[12];
                gt->r0 = c0;
                gt->g0 = c0;
                gt->b0 = c0;
                gt->r1 = c1;
                gt->g1 = c1;
                gt->b1 = c1;
                gt->r2 = c2;
                gt->g2 = c2;
                gt->b2 = c2;
                gt->r3 = c3;
                gt->g3 = c3;
                gt->b3 = c3;
                *(u32 *)&gt2->r0 = *(u32 *)&gt->r0;
                gt2->xy0 = gt->xy0;
                *(u32 *)&gt2->uv0 = *(u32 *)&gt->uv0;
                *(u32 *)&gt2->r1 = *(u32 *)&gt->r1;
                gt2->xy1 = gt->xy1;
                gt2->uv1 = *(u32 *)(tex + 10);
                *(u32 *)&gt2->r2 = *(u32 *)&gt->r2;
                gt2->xy2 = gt->xy2;
                *(u32 *)&gt2->uv2 = *(u32 *)&gt->uv2;
                *(u32 *)&gt2->r3 = *(u32 *)&gt->r3;
                gt2->xy3 = gt->xy3;
                *(u32 *)&gt2->uv3 = *(u32 *)&gt->uv3;
                gt2->clut = tex[f->clut + 14];
                setlen(gt, 12);
                setcode(gt, 0x3C);
                setlen(gt2, 12);
                setcode(gt2, 0x3C);
                setSemiTrans(gt, 1);
                setSemiTrans(gt2, 1);
                if (gCurOt + D_800A326C >= gCurOt && gCurOt + D_800A326C < gCurOt + 0x9FF) {
                    AddPrim(gCurOt + D_800A326C, gt2);
                }
                if (gCurOt + D_800A326C >= gCurOt && gCurOt + D_800A326C < gCurOt + 0x9FF) {
                    AddPrim(gCurOt + D_800A326C, gt);
                }
                gt2++;
                gNextPrim = gt2;
                return;
            }
        }
        tex = (u16 *)((u8 *)D_800A3154.p + f->tex);
        ft->uv0 = tex[0];
        *(u32 *)&ft->uv1 = *(u32 *)(tex + 2);
        ft->uv2 = tex[4];
        ft->uv3 = tex[6];
        ft->clut = tex[f->clut + 14];
        if (gCurOt + D_800A326C + 20 >= gCurOt && gCurOt + D_800A326C + 20 < gCurOt + 0x9FF) {
            AddPrim(gCurOt + D_800A326C + 20, ft);
        }
        D_800A31C4++;
    }
}

void func_80030EA4(Unk8002DB90_Face *f) {
    Unk8002CE64_Prim *prim = D_800A30A4;
    u16 *tex;
    u32 *ot;
    s32 mid;
    s16 c;

    D_800A326C = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &D_800A2EFC, &D_800A3394);
    if (!(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = gteMaxSz4();
        mid = ((s16)gteMinSz4() + D_800A326C) >> 1;
        if (D_800A326C > D_800A2A22) {
            c = (0x100 - (D_800A326C - D_800A2A22)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            tex = (u16 *)((u8 *)D_800A3154.p + f->tex);
            prim->uv0 = tex[0];
            *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
            prim->uv2 = tex[4];
            prim->uv3 = tex[6];
            prim->clut = tex[f->clut + 14];
            prim->r0 = c;
            prim->g0 = c;
            prim->b0 = c;
            ot = gCurOt + mid + 20;
            if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                AddPrim(ot, prim);
            }
            D_800A30A4++;
        }
    }
}
