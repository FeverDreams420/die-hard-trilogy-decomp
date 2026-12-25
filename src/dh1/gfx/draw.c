#include "common.h"
#include "packed_prim.h"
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
extern TexBase gTexInfo;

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
} PackedGT4Tp;

void drawNearQuad(Face *f) {
    PackedFT4 *ft = gNextRawFT4;
    PackedGT4Tp *gt = gNextPrim;
    PackedGT4Tp *gt2 = gt + 1;
    PackedTex *tex;
    VECTOR v;
    s32 sz0, sz1, sz2, sz3;
    s32 c0, c1, c2, c3;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &ft->xy0, &ft->xy1, &ft->xy3, &ft->xy2, &gGteP, &gOtz, &gGteFlag) > 0 && !(gGteFlag & 0xFFFFE000)) {
        gOtz = gteMaxSz4();
        sz0 = gteMinSz4();
        if (sz0 < gNearFadeZ) {
            ReadSZfifo4(&sz0, &sz1, &sz2, &sz3);
            sz0 >>= 3;
            sz1 >>= 3;
            sz2 >>= 3;
            sz3 >>= 3;
            RotTrans(f->v[3], &v, &gGteFlag);
            c0 = abs(v.vx) >> 3;
            RotTrans(f->v[2], &v, &gGteFlag);
            c1 = abs(v.vx) >> 3;
            RotTrans(f->v[1], &v, &gGteFlag);
            c3 = abs(v.vx) >> 3;
            RotTrans(f->v[0], &v, &gGteFlag);
            c2 = abs(v.vx) >> 3;
            sz0 = 0x80 - (gNearFadeZ - sz0) * 2;
            sz1 = 0x80 - (gNearFadeZ - sz1) * 2;
            sz2 = 0x80 - (gNearFadeZ - sz2) * 2;
            sz3 = 0x80 - (gNearFadeZ - sz3) * 2;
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
                tex = TEX_AT(gTexInfo.p, f->tex);
                gt->xy3 = ft->xy3;
                gt->xy2 = ft->xy2;
                gt->xy1 = ft->xy1;
                gt->xy0 = ft->xy0;
                gt->uv0 = tex->uv0;
                gt->uv1 = *(u32 *)&tex->uv4;
                gt->uv2 = tex->uv2;
                gt->uv3 = tex->uv3;
                gt->clut = tex->clut2;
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
                gt2->uv1 = *(u32 *)&tex->uv5;
                *(u32 *)&gt2->r2 = *(u32 *)&gt->r2;
                gt2->xy2 = gt->xy2;
                *(u32 *)&gt2->uv2 = *(u32 *)&gt->uv2;
                *(u32 *)&gt2->r3 = *(u32 *)&gt->r3;
                gt2->xy3 = gt->xy3;
                *(u32 *)&gt2->uv3 = *(u32 *)&gt->uv3;
                gt2->clut = tex->cluts[f->clut];
                setlen(gt, 12);
                setcode(gt, 0x3C);
                setlen(gt2, 12);
                setcode(gt2, 0x3C);
                setSemiTrans(gt, 1);
                setSemiTrans(gt2, 1);
                if (gCurOt + gOtz >= gCurOt && gCurOt + gOtz < gCurOt + 0x9FF) {
                    AddPrim(gCurOt + gOtz, gt2);
                }
                if (gCurOt + gOtz >= gCurOt && gCurOt + gOtz < gCurOt + 0x9FF) {
                    AddPrim(gCurOt + gOtz, gt);
                }
                gt2++;
                gNextPrim = gt2;
                return;
            }
        }
        tex = TEX_AT(gTexInfo.p, f->tex);
        ft->uv0 = tex->uv0;
        *(u32 *)&ft->uv1 = *(u32 *)&tex->uv1;
        ft->uv2 = tex->uv2;
        ft->uv3 = tex->uv3;
        ft->clut = tex->cluts[f->clut];
        if (gCurOt + gOtz >= gCurOt && gCurOt + gOtz < gCurOt + 0x9FF) {
            AddPrim(gCurOt + gOtz, ft);
        }
        gNextRawFT4++;
    }
}

void drawNearQuadSemi(Face *f) {
    PackedFT4 *ft = gNextPrim;
    PackedGT4Tp *gt = gNextPrim;
    PackedGT4Tp *gt2 = gt + 1;
    PackedTex *tex;
    VECTOR v;
    s32 sz0, sz1, sz2, sz3;
    s32 c0, c1, c2, c3;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &ft->xy0, &ft->xy1, &ft->xy3, &ft->xy2, &gGteP, &gOtz, &gGteFlag) > 0 && !(gGteFlag & 0xFFFFE000)) {
        gOtz = gteMaxSz4();
        sz0 = gteMinSz4();
        if (sz0 < gNearFadeZ) {
            ReadSZfifo4(&sz0, &sz1, &sz2, &sz3);
            sz0 >>= 3;
            sz1 >>= 3;
            sz2 >>= 3;
            sz3 >>= 3;
            RotTrans(f->v[3], &v, &gGteFlag);
            c0 = abs(v.vx) >> 3;
            RotTrans(f->v[2], &v, &gGteFlag);
            c1 = abs(v.vx) >> 3;
            RotTrans(f->v[1], &v, &gGteFlag);
            c3 = abs(v.vx) >> 3;
            RotTrans(f->v[0], &v, &gGteFlag);
            c2 = abs(v.vx) >> 3;
            sz0 = 0x80 - (gNearFadeZ - sz0) * 2;
            sz1 = 0x80 - (gNearFadeZ - sz1) * 2;
            sz2 = 0x80 - (gNearFadeZ - sz2) * 2;
            sz3 = 0x80 - (gNearFadeZ - sz3) * 2;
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
                tex = TEX_AT(gTexInfo.p, f->tex);
                gt->xy3 = ft->xy3;
                gt->xy2 = ft->xy2;
                gt->xy1 = ft->xy1;
                gt->xy0 = ft->xy0;
                gt->uv0 = tex->uv0;
                gt->uv1 = *(u32 *)&tex->uv4;
                gt->uv2 = tex->uv2;
                gt->uv3 = tex->uv3;
                gt->clut = tex->clut2;
                *(u32 *)&gt2->r0 = *(u32 *)&gt->r0;
                gt2->xy0 = gt->xy0;
                *(u32 *)&gt2->uv0 = *(u32 *)&gt->uv0;
                *(u32 *)&gt2->r1 = *(u32 *)&gt->r1;
                gt2->xy1 = gt->xy1;
                gt2->uv1 = *(u32 *)&tex->uv5;
                *(u32 *)&gt2->r2 = *(u32 *)&gt->r2;
                gt2->xy2 = gt->xy2;
                *(u32 *)&gt2->uv2 = *(u32 *)&gt->uv2;
                *(u32 *)&gt2->r3 = *(u32 *)&gt->r3;
                gt2->xy3 = gt->xy3;
                *(u32 *)&gt2->uv3 = *(u32 *)&gt->uv3;
                gt2->clut = tex->cluts[f->clut];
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
                if (gCurOt + gOtz >= gCurOt && gCurOt + gOtz < gCurOt + 0x9FF) {
                    AddPrim(gCurOt + gOtz, gt2);
                }
                if (gCurOt + gOtz >= gCurOt && gCurOt + gOtz < gCurOt + 0x9FF) {
                    AddPrim(gCurOt + gOtz, gt);
                }
                gt2++;
                gNextPrim = gt2;
                return;
            }
        }
        tex = TEX_AT(gTexInfo.p, f->tex);
        ft->uv0 = tex->uv0;
        *(u32 *)&ft->uv1 = *(u32 *)&tex->uv1;
        ft->uv2 = tex->uv2;
        ft->uv3 = tex->uv3;
        ft->clut = tex->cluts[f->clut];
        setlen(ft, 9);
        setcode(ft, 0x2F);
        if (gCurOt + gOtz >= gCurOt && gCurOt + gOtz < gCurOt + 0x9FF) {
            AddPrim(gCurOt + gOtz, ft);
        }
        ft++;
        gNextPrim = ft;
    }
}

void drawNearQuadTwoSided(Face *f) {
    PackedFT4 *ft = gNextRawFT4;
    PackedGT4Tp *gt = gNextPrim;
    PackedGT4Tp *gt2 = gt + 1;
    PackedTex *tex;
    VECTOR v;
    s32 sz0, sz1, sz2, sz3;
    s32 c0, c1, c2, c3;

    gOtz = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &ft->xy0, &ft->xy1, &ft->xy3, &ft->xy2, &gGteP, &gGteFlag);
    if (!(gGteFlag & 0xFFFFE000)) {
        gOtz = gteMaxSz4();
        sz0 = gteMinSz4();
        if (sz0 < gNearFadeZ) {
            ReadSZfifo4(&sz0, &sz1, &sz2, &sz3);
            sz0 >>= 3;
            sz1 >>= 3;
            sz2 >>= 3;
            sz3 >>= 3;
            RotTrans(f->v[3], &v, &gGteFlag);
            c0 = abs(v.vx) >> 3;
            RotTrans(f->v[2], &v, &gGteFlag);
            c1 = abs(v.vx) >> 3;
            RotTrans(f->v[1], &v, &gGteFlag);
            c3 = abs(v.vx) >> 3;
            RotTrans(f->v[0], &v, &gGteFlag);
            c2 = abs(v.vx) >> 3;
            sz0 = 0x80 - (gNearFadeZ - sz0) * 2;
            sz1 = 0x80 - (gNearFadeZ - sz1) * 2;
            sz2 = 0x80 - (gNearFadeZ - sz2) * 2;
            sz3 = 0x80 - (gNearFadeZ - sz3) * 2;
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
                tex = TEX_AT(gTexInfo.p, f->tex);
                gt->xy3 = ft->xy3;
                gt->xy2 = ft->xy2;
                gt->xy1 = ft->xy1;
                gt->xy0 = ft->xy0;
                gt->uv0 = tex->uv0;
                gt->uv1 = *(u32 *)&tex->uv4;
                gt->uv2 = tex->uv2;
                gt->uv3 = tex->uv3;
                gt->clut = tex->clut2;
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
                gt2->uv1 = *(u32 *)&tex->uv5;
                *(u32 *)&gt2->r2 = *(u32 *)&gt->r2;
                gt2->xy2 = gt->xy2;
                *(u32 *)&gt2->uv2 = *(u32 *)&gt->uv2;
                *(u32 *)&gt2->r3 = *(u32 *)&gt->r3;
                gt2->xy3 = gt->xy3;
                *(u32 *)&gt2->uv3 = *(u32 *)&gt->uv3;
                gt2->clut = tex->cluts[f->clut];
                setlen(gt, 12);
                setcode(gt, 0x3C);
                setlen(gt2, 12);
                setcode(gt2, 0x3C);
                setSemiTrans(gt, 1);
                setSemiTrans(gt2, 1);
                if (gCurOt + gOtz >= gCurOt && gCurOt + gOtz < gCurOt + 0x9FF) {
                    AddPrim(gCurOt + gOtz, gt2);
                }
                if (gCurOt + gOtz >= gCurOt && gCurOt + gOtz < gCurOt + 0x9FF) {
                    AddPrim(gCurOt + gOtz, gt);
                }
                gt2++;
                gNextPrim = gt2;
                return;
            }
        }
        tex = TEX_AT(gTexInfo.p, f->tex);
        ft->uv0 = tex->uv0;
        *(u32 *)&ft->uv1 = *(u32 *)&tex->uv1;
        ft->uv2 = tex->uv2;
        ft->uv3 = tex->uv3;
        ft->clut = tex->cluts[f->clut];
        if (gCurOt + gOtz >= gCurOt && gCurOt + gOtz < gCurOt + 0x9FF) {
            AddPrim(gCurOt + gOtz, ft);
        }
        gNextRawFT4++;
    }
}

void drawNearQuadSemiTwoSided(Face *f) {
    PackedFT4 *ft = gNextPrim;
    PackedGT4Tp *gt = gNextPrim;
    PackedGT4Tp *gt2 = gt + 1;
    PackedTex *tex;
    VECTOR v;
    s32 sz0, sz1, sz2, sz3;
    s32 c0, c1, c2, c3;

    gOtz = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &ft->xy0, &ft->xy1, &ft->xy3, &ft->xy2, &gGteP, &gGteFlag);
    if (!(gGteFlag & 0xFFFFE000)) {
        gOtz = gteMaxSz4();
        sz0 = gteMinSz4();
        if (sz0 < gNearFadeZ) {
            ReadSZfifo4(&sz0, &sz1, &sz2, &sz3);
            sz0 >>= 3;
            sz1 >>= 3;
            sz2 >>= 3;
            sz3 >>= 3;
            RotTrans(f->v[3], &v, &gGteFlag);
            c0 = abs(v.vx) >> 3;
            RotTrans(f->v[2], &v, &gGteFlag);
            c1 = abs(v.vx) >> 3;
            RotTrans(f->v[1], &v, &gGteFlag);
            c3 = abs(v.vx) >> 3;
            RotTrans(f->v[0], &v, &gGteFlag);
            c2 = abs(v.vx) >> 3;
            sz0 = 0x80 - (gNearFadeZ - sz0) * 2;
            sz1 = 0x80 - (gNearFadeZ - sz1) * 2;
            sz2 = 0x80 - (gNearFadeZ - sz2) * 2;
            sz3 = 0x80 - (gNearFadeZ - sz3) * 2;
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
                tex = TEX_AT(gTexInfo.p, f->tex);
                gt->xy3 = ft->xy3;
                gt->xy2 = ft->xy2;
                gt->xy1 = ft->xy1;
                gt->xy0 = ft->xy0;
                gt->uv0 = tex->uv0;
                gt->uv1 = *(u32 *)&tex->uv4;
                gt->uv2 = tex->uv2;
                gt->uv3 = tex->uv3;
                gt->clut = tex->clut2;
                *(u32 *)&gt2->r0 = *(u32 *)&gt->r0;
                gt2->xy0 = gt->xy0;
                *(u32 *)&gt2->uv0 = *(u32 *)&gt->uv0;
                *(u32 *)&gt2->r1 = *(u32 *)&gt->r1;
                gt2->xy1 = gt->xy1;
                gt2->uv1 = *(u32 *)&tex->uv5;
                *(u32 *)&gt2->r2 = *(u32 *)&gt->r2;
                gt2->xy2 = gt->xy2;
                *(u32 *)&gt2->uv2 = *(u32 *)&gt->uv2;
                *(u32 *)&gt2->r3 = *(u32 *)&gt->r3;
                gt2->xy3 = gt->xy3;
                *(u32 *)&gt2->uv3 = *(u32 *)&gt->uv3;
                gt2->clut = tex->cluts[f->clut];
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
                if (gCurOt + gOtz >= gCurOt && gCurOt + gOtz < gCurOt + 0x9FF) {
                    AddPrim(gCurOt + gOtz, gt2);
                }
                if (gCurOt + gOtz >= gCurOt && gCurOt + gOtz < gCurOt + 0x9FF) {
                    AddPrim(gCurOt + gOtz, gt);
                }
                gt2++;
                gNextPrim = gt2;
                return;
            }
        }
        tex = TEX_AT(gTexInfo.p, f->tex);
        ft->uv0 = tex->uv0;
        *(u32 *)&ft->uv1 = *(u32 *)&tex->uv1;
        ft->uv2 = tex->uv2;
        ft->uv3 = tex->uv3;
        ft->clut = tex->cluts[f->clut];
        setlen(ft, 9);
        setcode(ft, 0x2F);
        if (gCurOt + gOtz >= gCurOt && gCurOt + gOtz < gCurOt + 0x9FF) {
            AddPrim(gCurOt + gOtz, ft);
        }
        ft++;
        gNextPrim = ft;
    }
}

void drawRawQuadTwoSided(Face *f) {
    PackedFT4 *prim = gNextRawFT4;
    PackedTex *tex;
    u32 *ot;

    gOtz = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &gGteP, &gGteFlag);
    if (!(gGteFlag & 0xFFFFE000)) {
        gOtz = gteMaxSz4();
        tex = TEX_AT(gTexInfo.p, f->tex);
        prim->uv0 = *(u16 *)&tex->uv0;
        *(u32 *)&prim->uv1 = *(u32 *)&tex->uv1;
        prim->uv2 = tex->uv2;
        prim->uv3 = tex->uv3;
        prim->clut = tex->cluts[f->clut];
        ot = gCurOt + gOtz;
        if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
            AddPrim(ot, prim);
        }
        gNextRawFT4++;
    }
}

void drawRawMirrorQuadTwoSided(Face *f) {
    PackedFT4 *prim = gNextRawFT4;
    PackedTex *tex;
    u32 *ot;

    gOtz = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &gGteP, &gGteFlag);
    if (!(gGteFlag & 0xFFFFE000)) {
        gOtz = gteMaxSz4();
        tex = TEX_AT(gTexInfo.p, f->tex);
        prim->uv1 = *(u16 *)&tex->uv0;
        prim->uv0 = tex->uv1;
        prim->uv3 = tex->uv2;
        prim->uv2 = tex->uv3;
        prim->clut = tex->cluts[f->clut];
        prim->tpage = tex->tpage;
        ot = gCurOt + gOtz;
        if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
            AddPrim(ot, prim);
        }
        gNextRawFT4++;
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
} PackedGT3Tp;

void drawNearTri(Face *f) {
    PackedFT3Tp *ft = gNextPrim;
    PackedGT3Tp *gt = gNextPrim;
    PackedGT3Tp *gt2 = gt + 1;
    PackedTex *tex;
    VECTOR v;
    s32 sz0, sz1, sz2;
    s32 c0, c1, c2;

    if (RotNclip3(f->v[2], f->v[1], f->v[0], &ft->xy0, &ft->xy1, &ft->xy2, &gGteP, &gOtz, &gGteFlag) > 0 && !(gGteFlag & 0xFFFFE000)) {
        gOtz = gteMaxSz3();
        sz0 = gteMinSz3();
        if (sz0 < gNearFadeZ) {
            ReadSZfifo3(&sz0, &sz1, &sz2);
            sz0 >>= 3;
            sz1 >>= 3;
            sz2 >>= 3;
            RotTrans(f->v[2], &v, &gGteFlag);
            c0 = abs(v.vx) >> 3;
            RotTrans(f->v[1], &v, &gGteFlag);
            c1 = abs(v.vx) >> 3;
            RotTrans(f->v[0], &v, &gGteFlag);
            c2 = abs(v.vx) >> 3;
            sz0 = 0x80 - (gNearFadeZ - sz0) * 2;
            sz1 = 0x80 - (gNearFadeZ - sz1) * 2;
            sz2 = 0x80 - (gNearFadeZ - sz2) * 2;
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
                tex = TEX_AT(gTexInfo.p, f->tex);
                gt->xy2 = ft->xy2;
                gt->xy1 = ft->xy1;
                gt->xy0 = ft->xy0;
                gt->uv0 = tex->uv0;
                gt->uv1 = *(u32 *)&tex->uv4;
                gt->uv2 = tex->uv2;
                gt->clut = tex->clut2;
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
                gt2->uv1 = *(u32 *)&tex->uv5;
                *(u32 *)&gt2->r2 = *(u32 *)&gt->r2;
                gt2->xy2 = gt->xy2;
                *(u32 *)&gt2->uv2 = *(u32 *)&gt->uv2;
                gt2->clut = tex->cluts[f->clut];
                setlen(gt, 9);
                setcode(gt, 0x34);
                setlen(gt2, 9);
                setcode(gt2, 0x34);
                setSemiTrans(gt, 1);
                setSemiTrans(gt2, 1);
                if (gCurOt + gOtz >= gCurOt && gCurOt + gOtz < gCurOt + 0x9FF) {
                    AddPrim(gCurOt + gOtz, gt2);
                }
                if (gCurOt + gOtz >= gCurOt && gCurOt + gOtz < gCurOt + 0x9FF) {
                    AddPrim(gCurOt + gOtz, gt);
                }
                gt2++;
                gNextPrim = gt2;
                return;
            }
        }
        tex = TEX_AT(gTexInfo.p, f->tex);
        ft->uv0 = tex->uv0;
        ft->uv1 = *(u32 *)&tex->uv1;
        ft->uv2 = tex->uv2;
        ft->clut = tex->cluts[f->clut];
        setlen(ft, 7);
        setcode(ft, 0x25);
        if (gCurOt + gOtz >= gCurOt && gCurOt + gOtz < gCurOt + 0x9FF) {
            AddPrim(gCurOt + gOtz, ft);
        }
        ft++;
        gNextPrim = ft;
    }
}

void drawRawTriSemi(Face *f) {
    PackedFT3Tp *prim = gNextPrim;
    PackedTex *tex;
    u32 *ot;

    if (RotNclip3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &gGteP, &gOtz, &gGteFlag) > 0 && !(gGteFlag & 0xFFFFE000)) {
        gOtz = gteMaxSz3();
        tex = TEX_AT(gTexInfo.p, f->tex);
        prim->uv0 = *(u16 *)&tex->uv0;
        prim->uv1 = *(u32 *)&tex->uv1;
        prim->uv2 = tex->uv2;
        prim->clut = tex->cluts[f->clut];
        setlen(prim, 7);
        setcode(prim, 0x27);
        ot = gCurOt + gOtz;
        if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
            AddPrim(ot, prim);
        }
        prim++;
        gNextPrim = prim;
    }
}

void drawNearTriTwoSided(Face *f) {
    PackedFT3Tp *ft = gNextPrim;
    PackedGT3Tp *gt = gNextPrim;
    PackedGT3Tp *gt2 = gt + 1;
    PackedTex *tex;
    VECTOR v;
    s32 sz0, sz1, sz2;
    s32 c0, c1, c2;

    gOtz = RotTransPers3(f->v[2], f->v[1], f->v[0], &ft->xy0, &ft->xy1, &ft->xy2, &gGteP, &gGteFlag);
    if (!(gGteFlag & 0xFFFFE000)) {
        gOtz = gteMaxSz3();
        sz0 = gteMinSz3();
        if (sz0 < gNearFadeZ) {
            ReadSZfifo3(&sz0, &sz1, &sz2);
            sz0 >>= 3;
            sz1 >>= 3;
            sz2 >>= 3;
            RotTrans(f->v[2], &v, &gGteFlag);
            c0 = abs(v.vx) >> 3;
            RotTrans(f->v[1], &v, &gGteFlag);
            c1 = abs(v.vx) >> 3;
            RotTrans(f->v[0], &v, &gGteFlag);
            c2 = abs(v.vx) >> 3;
            sz0 = 0x80 - (gNearFadeZ - sz0) * 2;
            sz1 = 0x80 - (gNearFadeZ - sz1) * 2;
            sz2 = 0x80 - (gNearFadeZ - sz2) * 2;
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
                tex = TEX_AT(gTexInfo.p, f->tex);
                gt->xy2 = ft->xy2;
                gt->xy1 = ft->xy1;
                gt->xy0 = ft->xy0;
                gt->uv0 = tex->uv0;
                gt->uv1 = *(u32 *)&tex->uv4;
                gt->uv2 = tex->uv2;
                gt->clut = tex->clut2;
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
                gt2->uv1 = *(u32 *)&tex->uv5;
                *(u32 *)&gt2->r2 = *(u32 *)&gt->r2;
                gt2->xy2 = gt->xy2;
                *(u32 *)&gt2->uv2 = *(u32 *)&gt->uv2;
                gt2->clut = tex->cluts[f->clut];
                setlen(gt, 9);
                setcode(gt, 0x34);
                setlen(gt2, 9);
                setcode(gt2, 0x34);
                setSemiTrans(gt, 1);
                setSemiTrans(gt2, 1);
                if (gCurOt + gOtz >= gCurOt && gCurOt + gOtz < gCurOt + 0x9FF) {
                    AddPrim(gCurOt + gOtz, gt2);
                }
                if (gCurOt + gOtz >= gCurOt && gCurOt + gOtz < gCurOt + 0x9FF) {
                    AddPrim(gCurOt + gOtz, gt);
                }
                gt2++;
                gNextPrim = gt2;
                return;
            }
        }
        tex = TEX_AT(gTexInfo.p, f->tex);
        ft->uv0 = tex->uv0;
        ft->uv1 = *(u32 *)&tex->uv1;
        ft->uv2 = tex->uv2;
        ft->clut = tex->cluts[f->clut];
        setlen(ft, 7);
        setcode(ft, 0x25);
        if (gCurOt + gOtz >= gCurOt && gCurOt + gOtz < gCurOt + 0x9FF) {
            AddPrim(gCurOt + gOtz, ft);
        }
        ft++;
        gNextPrim = ft;
    }
}

void drawRawTriSemiTwoSided(Face *f) {
    PackedFT3Tp *prim = gNextPrim;
    PackedTex *tex;
    u32 *ot;

    gOtz = RotTransPers3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &gGteP, &gGteFlag);
    if (!(gGteFlag & 0xFFFFE000)) {
        gOtz = gteMaxSz3();
        tex = TEX_AT(gTexInfo.p, f->tex);
        prim->uv0 = *(u16 *)&tex->uv0;
        prim->uv1 = *(u32 *)&tex->uv1;
        prim->uv2 = tex->uv2;
        prim->clut = tex->cluts[f->clut];
        setlen(prim, 7);
        setcode(prim, 0x27);
        ot = gCurOt + gOtz;
        if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
            AddPrim(ot, prim);
        }
        prim++;
        gNextPrim = prim;
    }
}

void drawRawTriTwoSided(Face *f) {
    PackedFT3Tp *prim = gNextPrim;
    PackedTex *tex;
    u32 *ot;

    gOtz = RotTransPers3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &gGteP, &gGteFlag);
    if (!(gGteFlag & 0xFFFFE000)) {
        gOtz = gteMaxSz3();
        tex = TEX_AT(gTexInfo.p, f->tex);
        prim->uv0 = *(u16 *)&tex->uv0;
        prim->uv1 = *(u32 *)&tex->uv1;
        prim->uv2 = tex->uv2;
        prim->clut = tex->cluts[f->clut];
        setlen(prim, 7);
        setcode(prim, 0x25);
        ot = gCurOt + gOtz;
        if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
            AddPrim(ot, prim);
        }
        prim++;
        gNextPrim = prim;
    }
}

void drawFarQuad(Face *f) {
    PackedFT4 *prim = gNextShadedFT4;
    PackedTex *tex;
    u32 *ot;
    s32 z;
    s16 c;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &gGteP, &gOtz, &gGteFlag) > 0 && !(gGteFlag & 0xFFFFE000)) {
        gOtz = z = gteMaxSz4();
        if (z > gFogStart) {
            c = (0x100 - (z - gFogStart)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            tex = TEX_AT(gTexInfo.p, f->tex);
            prim->uv0 = tex->uv0;
            *(u32 *)&prim->uv1 = *(u32 *)&tex->uv1;
            prim->uv2 = tex->uv2;
            prim->uv3 = tex->uv3;
            prim->clut = tex->cluts[f->clut];
            prim->r0 = c;
            prim->g0 = c;
            prim->b0 = c;
            ot = gCurOt + gOtz;
            if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                AddPrim(ot, prim);
            }
            gNextShadedFT4++;
        }
    }
}

void drawFarQuadSemi(Face *f) {
    PackedFT4 *prim = gNextPrim;
    PackedTex *tex;
    u32 *ot;
    s32 z;
    s16 c;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &gGteP, &gOtz, &gGteFlag) > 0 && !(gGteFlag & 0xFFFFE000)) {
        gOtz = z = gteMaxSz4();
        if (z > gFogStart) {
            c = (0x100 - (z - gFogStart)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            tex = TEX_AT(gTexInfo.p, f->tex);
            prim->uv0 = tex->uv0;
            *(u32 *)&prim->uv1 = *(u32 *)&tex->uv1;
            prim->uv2 = tex->uv2;
            prim->uv3 = tex->uv3;
            prim->clut = tex->cluts[f->clut];
            prim->r0 = c;
            prim->g0 = c;
            prim->b0 = c;
            setlen(prim, 9);
            setcode(prim, 0x2E);
            ot = gCurOt + gOtz;
            if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                AddPrim(ot, prim);
            }
            prim++;
            gNextPrim = prim;
        }
    }
}

void drawFarQuadTwoSided(Face *f) {
    PackedFT4 *prim = gNextShadedFT4;
    PackedTex *tex;
    u32 *ot;
    s32 z;
    s16 c;

    gOtz = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &gGteP, &gGteFlag);
    if (!(gGteFlag & 0xFFFFE000)) {
        gOtz = z = gteMaxSz4();
        if (z > gFogStart) {
            c = (0x100 - (z - gFogStart)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            tex = TEX_AT(gTexInfo.p, f->tex);
            prim->uv0 = tex->uv0;
            *(u32 *)&prim->uv1 = *(u32 *)&tex->uv1;
            prim->uv2 = tex->uv2;
            prim->uv3 = tex->uv3;
            prim->clut = tex->cluts[f->clut];
            prim->r0 = c;
            prim->g0 = c;
            prim->b0 = c;
            ot = gCurOt + gOtz;
            if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                AddPrim(ot, prim);
            }
            gNextShadedFT4++;
        }
    }
}

void drawFarQuadSemiTwoSided(Face *f) {
    PackedFT4 *prim = gNextPrim;
    PackedTex *tex;
    u32 *ot;
    s32 z;
    s16 c;

    gOtz = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &gGteP, &gGteFlag);
    if (!(gGteFlag & 0xFFFFE000)) {
        gOtz = z = gteMaxSz4();
        if (z > gFogStart) {
            c = (0x100 - (z - gFogStart)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            tex = TEX_AT(gTexInfo.p, f->tex);
            prim->uv0 = tex->uv0;
            *(u32 *)&prim->uv1 = *(u32 *)&tex->uv1;
            prim->uv2 = tex->uv2;
            prim->uv3 = tex->uv3;
            prim->clut = tex->cluts[f->clut];
            prim->r0 = c;
            prim->g0 = c;
            prim->b0 = c;
            setlen(prim, 9);
            setcode(prim, 0x2E);
            ot = gCurOt + gOtz;
            if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                AddPrim(ot, prim);
            }
            prim++;
            gNextPrim = prim;
        }
    }
}

void drawFarQuadTwoSided2(Face *f) {
    PackedFT4 *prim = gNextShadedFT4;
    PackedTex *tex;
    u32 *ot;
    s32 z;
    s16 c;

    gOtz = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &gGteP, &gGteFlag);
    if (!(gGteFlag & 0xFFFFE000)) {
        gOtz = z = gteMaxSz4();
        if (z > gFogStart) {
            c = (0x100 - (z - gFogStart)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            tex = TEX_AT(gTexInfo.p, f->tex);
            prim->uv0 = tex->uv0;
            *(u32 *)&prim->uv1 = *(u32 *)&tex->uv1;
            prim->uv2 = tex->uv2;
            prim->uv3 = tex->uv3;
            prim->clut = tex->cluts[f->clut];
            prim->r0 = c;
            prim->g0 = c;
            prim->b0 = c;
            ot = gCurOt + gOtz;
            if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                AddPrim(ot, prim);
            }
            gNextShadedFT4++;
        }
    }
}

void drawFarMirrorQuadTwoSided(Face *f) {
    PackedFT4 *prim = gNextShadedFT4;
    PackedTex *tex;
    u32 *ot;
    s32 z;
    s16 c;

    gOtz = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &gGteP, &gGteFlag);
    if (!(gGteFlag & 0xFFFFE000)) {
        gOtz = z = gteMaxSz4();
        if (z > gFogStart) {
            c = (0x100 - (z - gFogStart)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            tex = TEX_AT(gTexInfo.p, f->tex);
            prim->uv1 = tex->uv0;
            prim->uv0 = tex->uv1;
            prim->uv3 = tex->uv2;
            prim->uv2 = tex->uv3;
            prim->clut = tex->cluts[f->clut];
            prim->tpage = tex->tpage;
            prim->r0 = c;
            prim->g0 = c;
            prim->b0 = c;
            ot = gCurOt + gOtz;
            if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                AddPrim(ot, prim);
            }
            gNextShadedFT4++;
        }
    }
}

void drawFarTri(Face *f) {
    PackedFT3Tp *prim = gNextPrim;
    PackedTex *tex;
    u32 *ot;
    s32 z;
    s16 c;

    if (RotNclip3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &gGteP, &gOtz, &gGteFlag) > 0 && !(gGteFlag & 0xFFFFE000)) {
        gOtz = z = gteMaxSz3();
        if (z > gFogStart) {
            c = (0x100 - (z - gFogStart)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            tex = TEX_AT(gTexInfo.p, f->tex);
            prim->uv0 = tex->uv0;
            prim->uv1 = *(u32 *)&tex->uv1;
            prim->uv2 = tex->uv2;
            prim->clut = tex->cluts[f->clut];
            prim->r0 = c;
            prim->g0 = c;
            prim->b0 = c;
            setlen(prim, 7);
            setcode(prim, 0x24);
            ot = gCurOt + gOtz;
            if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                AddPrim(ot, prim);
            }
            prim++;
            gNextPrim = prim;
        }
    }
}

void drawFarTriSemi(Face *f) {
    PackedFT3Tp *prim = gNextPrim;
    PackedTex *tex;
    u32 *ot;
    s32 z;
    s16 c;

    if (RotNclip3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &gGteP, &gOtz, &gGteFlag) > 0 && !(gGteFlag & 0xFFFFE000)) {
        gOtz = z = gteMaxSz3();
        if (z > gFogStart) {
            c = (0x100 - (z - gFogStart)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            tex = TEX_AT(gTexInfo.p, f->tex);
            prim->uv0 = tex->uv0;
            prim->uv1 = *(u32 *)&tex->uv1;
            prim->uv2 = tex->uv2;
            prim->clut = tex->cluts[f->clut];
            prim->r0 = c;
            prim->g0 = c;
            prim->b0 = c;
            setlen(prim, 7);
            setcode(prim, 0x26);
            ot = gCurOt + gOtz;
            if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                AddPrim(ot, prim);
            }
            prim++;
            gNextPrim = prim;
        }
    }
}

void drawFarTriTwoSided(Face *f) {
    PackedFT3Tp *prim = gNextPrim;
    PackedTex *tex;
    u32 *ot;
    s32 z;
    s16 c;

    gOtz = RotTransPers3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &gGteP, &gGteFlag);
    if (!(gGteFlag & 0xFFFFE000)) {
        gOtz = z = gteMaxSz3();
        if (z > gFogStart) {
            c = (0x100 - (z - gFogStart)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            tex = TEX_AT(gTexInfo.p, f->tex);
            prim->uv0 = tex->uv0;
            prim->uv1 = *(u32 *)&tex->uv1;
            prim->uv2 = tex->uv2;
            prim->clut = tex->cluts[f->clut];
            prim->r0 = c;
            prim->g0 = c;
            prim->b0 = c;
            setlen(prim, 7);
            setcode(prim, 0x24);
            ot = gCurOt + gOtz;
            if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                AddPrim(ot, prim);
            }
            prim++;
            gNextPrim = prim;
        }
    }
}

void drawFarTriSemiTwoSided(Face *f) {
    PackedFT3Tp *prim = gNextPrim;
    PackedTex *tex;
    u32 *ot;
    s32 z;
    s16 c;

    gOtz = RotTransPers3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &gGteP, &gGteFlag);
    if (!(gGteFlag & 0xFFFFE000)) {
        gOtz = z = gteMaxSz3();
        if (z > gFogStart) {
            c = (0x100 - (z - gFogStart)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            tex = TEX_AT(gTexInfo.p, f->tex);
            prim->uv0 = tex->uv0;
            prim->uv1 = *(u32 *)&tex->uv1;
            prim->uv2 = tex->uv2;
            prim->clut = tex->cluts[f->clut];
            prim->r0 = c;
            prim->g0 = c;
            prim->b0 = c;
            setlen(prim, 7);
            setcode(prim, 0x26);
            ot = gCurOt + gOtz;
            if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                AddPrim(ot, prim);
            }
            prim++;
            gNextPrim = prim;
        }
    }
}

void drawFarTriTwoSided2(Face *f) {
    PackedFT3Tp *prim = gNextPrim;
    PackedTex *tex;
    u32 *ot;
    s32 z;
    s16 c;

    gOtz = RotTransPers3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &gGteP, &gGteFlag);
    if (!(gGteFlag & 0xFFFFE000)) {
        gOtz = z = gteMaxSz3();
        if (z > gFogStart) {
            c = (0x100 - (z - gFogStart)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            tex = TEX_AT(gTexInfo.p, f->tex);
            prim->uv0 = tex->uv0;
            prim->uv1 = *(u32 *)&tex->uv1;
            prim->uv2 = tex->uv2;
            prim->clut = tex->cluts[f->clut];
            prim->r0 = c;
            prim->g0 = c;
            prim->b0 = c;
            setlen(prim, 7);
            setcode(prim, 0x24);
            ot = gCurOt + gOtz;
            if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                AddPrim(ot, prim);
            }
            prim++;
            gNextPrim = prim;
        }
    }
}

void drawNearMirrorQuad(Face *f) {
    PackedFT4 *ft = gNextRawFT4;
    PackedGT4 *gt = gNextPrim;
    PackedGT4 *gt2 = gt + 1;
    PackedTex *tex;
    VECTOR v;
    s32 sz0, sz1, sz2, sz3;
    s32 c0, c1, c2, c3;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &ft->xy0, &ft->xy1, &ft->xy3, &ft->xy2, &gGteP, &gOtz, &gGteFlag) > 0 && !(gGteFlag & 0xFFFFE000)) {
        gOtz = gteMaxSz4();
        sz0 = gteMinSz4();
        if (sz0 < gNearFadeZ) {
            ReadSZfifo4(&sz0, &sz1, &sz2, &sz3);
            sz0 >>= 3;
            sz1 >>= 3;
            sz2 >>= 3;
            sz3 >>= 3;
            RotTrans(f->v[3], &v, &gGteFlag);
            c0 = abs(v.vx) >> 3;
            RotTrans(f->v[2], &v, &gGteFlag);
            c1 = abs(v.vx) >> 3;
            RotTrans(f->v[1], &v, &gGteFlag);
            c3 = abs(v.vx) >> 3;
            RotTrans(f->v[0], &v, &gGteFlag);
            c2 = abs(v.vx) >> 3;
            sz0 = 0x80 - (gNearFadeZ - sz0) * 2;
            sz1 = 0x80 - (gNearFadeZ - sz1) * 2;
            sz2 = 0x80 - (gNearFadeZ - sz2) * 2;
            sz3 = 0x80 - (gNearFadeZ - sz3) * 2;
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
                tex = TEX_AT(gTexInfo.p, f->tex);
                gt->xy3 = ft->xy3;
                gt->xy2 = ft->xy2;
                gt->xy1 = ft->xy1;
                gt->xy0 = ft->xy0;
                gt->uv1 = tex->uv0;
                gt->uv0 = tex->uv1;
                gt->uv3 = tex->uv2;
                gt->uv2 = tex->uv3;
                gt->tpage = tex->tpage2;
                gt->clut = tex->clut2;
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
                gt2->tpage = tex->tpage1;
                gt2->clut = tex->cluts[f->clut];
                setlen(gt, 12);
                setcode(gt, 0x3C);
                setlen(gt2, 12);
                setcode(gt2, 0x3C);
                setSemiTrans(gt, 1);
                setSemiTrans(gt2, 1);
                if (gCurOt + gOtz >= gCurOt && gCurOt + gOtz < gCurOt + 0x9FF) {
                    AddPrim(gCurOt + gOtz, gt2);
                }
                if (gCurOt + gOtz >= gCurOt && gCurOt + gOtz < gCurOt + 0x9FF) {
                    AddPrim(gCurOt + gOtz, gt);
                }
                gt2++;
                gNextPrim = gt2;
                return;
            }
        }
        tex = TEX_AT(gTexInfo.p, f->tex);
        ft->uv1 = tex->uv0;
        ft->uv0 = tex->uv1;
        ft->uv3 = tex->uv2;
        ft->uv2 = tex->uv3;
        ft->clut = tex->cluts[f->clut];
        ft->tpage = tex->tpage;
        if (gCurOt + gOtz >= gCurOt && gCurOt + gOtz < gCurOt + 0x9FF) {
            AddPrim(gCurOt + gOtz, ft);
        }
        gNextRawFT4++;
    }
}

void drawFarMirrorQuad(Face *f) {
    PackedFT4 *prim = gNextShadedFT4;
    PackedTex *tex;
    u32 *ot;
    s32 z;
    s16 c;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &gGteP, &gOtz, &gGteFlag) > 0 && !(gGteFlag & 0xFFFFE000)) {
        gOtz = z = gteMaxSz4();
        if (z > gFogStart) {
            c = (0x100 - (z - gFogStart)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            tex = TEX_AT(gTexInfo.p, f->tex);
            prim->uv1 = tex->uv0;
            prim->uv0 = tex->uv1;
            prim->uv3 = tex->uv2;
            prim->uv2 = tex->uv3;
            prim->clut = tex->cluts[f->clut];
            prim->tpage = tex->tpage;
            prim->r0 = c;
            prim->g0 = c;
            prim->b0 = c;
            ot = gCurOt + gOtz;
            if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                AddPrim(ot, prim);
            }
            gNextShadedFT4++;
        }
    }
}

void drawFarMirrorQuadSemi(Face *f) {
    PackedFT4 *prim = gNextShadedFT4;
    PackedTex *tex;
    u32 *ot;
    s32 z;
    s16 c;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &gGteP, &gOtz, &gGteFlag) > 0 && !(gGteFlag & 0xFFFFE000)) {
        gOtz = z = gteMaxSz4();
        if (z > gFogStart) {
            c = (0x100 - (z - gFogStart)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            tex = TEX_AT(gTexInfo.p, f->tex);
            prim->uv1 = tex->uv0;
            prim->uv0 = tex->uv1;
            prim->uv3 = tex->uv2;
            prim->uv2 = tex->uv3;
            prim->clut = tex->cluts[f->clut];
            prim->tpage = tex->tpage;
            prim->r0 = c;
            prim->g0 = c;
            prim->b0 = c;
            SetSemiTrans(prim, 1);
            ot = gCurOt + gOtz;
            if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                AddPrim(ot, prim);
            }
            gNextShadedFT4++;
        }
    }
}

void drawBillboard(Face *f) {
    PackedFT4 *prim = gNextShadedFT4;
    PackedTex *tex;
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

    a = -angleXZ(&gCameraPos, f->v[0]);
    r = f->v[1]->vx;
    dx = (gSinTable[(a + 0x400) & 0xFFF] * r) >> 12;
    dz = (gSinTable[a & 0xFFF] * r) >> 12;
    p0.vx = p3.vx = f->v[0]->vx - dx;
    p0.vz = p3.vz = f->v[0]->vz + dz;
    p1.vx = p2.vx = f->v[0]->vx + dx;
    p1.vz = p2.vz = f->v[0]->vz - dz;
    p0.vy = p1.vy = f->v[2]->vy;
    p2.vy = p3.vy = f->v[0]->vy;
    gOtz = RotTransPers4(&p0, &p1, &p2, &p3, &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &gGteP, &gGteFlag);
    if (!(gGteFlag & 0xFFFFE000)) {
        gOtz = z = gteMaxSz4();
        if (z > gFogStart) {
            c = (0x100 - (z - gFogStart)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            tex = TEX_AT(gTexInfo.p, f->tex);
            prim->uv0 = tex->uv0;
            *(u32 *)&prim->uv1 = *(u32 *)&tex->uv1;
            prim->uv2 = tex->uv2;
            prim->uv3 = tex->uv3;
            prim->clut = tex->cluts[f->clut];
            prim->r0 = c;
            prim->g0 = c;
            prim->b0 = c;
            ot = gCurOt + gOtz;
            if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                AddPrim(ot, prim);
            }
            gNextShadedFT4++;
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
} PackedFT4Tp;

void drawGlowBillboard(Face *f) {
    PackedTex *tex;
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
    PackedFT4Tp *prim;

    prim = gNextPrim;
    a = -angleXZ(&gCameraPos, f->v[0]);
    r = f->v[1]->vx;
    dx = (gSinTable[(a + 0x400) & 0xFFF] * r) >> 12;
    dz = (gSinTable[a & 0xFFF] * r) >> 12;
    p0.vx = p3.vx = f->v[0]->vx - dx;
    p0.vz = p3.vz = f->v[0]->vz + dz;
    p1.vx = p2.vx = f->v[0]->vx + dx;
    p1.vz = p2.vz = f->v[0]->vz - dz;
    p0.vy = p1.vy = f->v[2]->vy;
    p2.vy = p3.vy = f->v[0]->vy;
    gOtz = RotTransPers4(&p0, &p1, &p2, &p3, &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &gGteP, &gGteFlag);
    gOtz = z = gteMaxSz4();
    if (z > gFogStart) {
        c = (0x100 - (z - gFogStart)) >> 1;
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
        tex = &gTexInfo.p[TEX_GLOW];
        prim->uv0 = *(s32 *)&tex->uv0;
        prim->uv1 = *(s32 *)&tex->uv5;
        *(u16 *)&prim->u2 = tex->uv2;
        *(u16 *)&prim->u3 = tex->uv3;
        prim->code = 0x2C;
        prim->len = 9;
        prim->r0 = cr;
        prim->g0 = cg;
        prim->b0 = cb;
        prim->code = (prim->code & 0xFE) | 2;
        ot = gCurOt + gOtz;
        if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
            AddPrim(ot, prim);
        }
        prim++;
        gNextPrim = prim;
    }
}

void drawNothing(void) {
}

void drawQuadByHeight(Face *quad) {
    SVECTOR *ref;
    s16 max;

    if (gPlayerTask.task == NULL) {
        ref = (SVECTOR *)gCameraTask->vals;
    } else {
        ref = (SVECTOR *)gPlayerTask.task->vals;
    }
    max = quad->v[0]->vy;
    if (max < quad->v[1]->vy) {
        max = quad->v[1]->vy;
    }
    if (max < quad->v[2]->vy) {
        max = quad->v[2]->vy;
    }
    if (max < quad->v[3]->vy) {
        max = quad->v[3]->vy;
    }
    if (max - ref->vy > 0x200) {
        drawNearQuad(quad);
    } else {
        drawFarQuadTwoSided2(quad);
    }
}

void drawMirrorQuadByHeight(Face *quad) {
    SVECTOR *ref;
    s16 max;

    if (gPlayerTask.task == NULL) {
        ref = (SVECTOR *)gCameraTask->vals;
    } else {
        ref = (SVECTOR *)gPlayerTask.task->vals;
    }
    max = quad->v[0]->vy;
    if (max < quad->v[1]->vy) {
        max = quad->v[1]->vy;
    }
    if (max < quad->v[2]->vy) {
        max = quad->v[2]->vy;
    }
    if (max < quad->v[3]->vy) {
        max = quad->v[3]->vy;
    }
    if (max - ref->vy > 0x200) {
        drawNearMirrorQuad(quad);
    } else {
        drawFarMirrorQuadTwoSided(quad);
    }
}

void drawTriByHeight(Face *tri) {
    SVECTOR *ref;
    s16 max;

    if (gPlayerTask.task == NULL) {
        ref = (SVECTOR *)gCameraTask->vals;
    } else {
        ref = (SVECTOR *)gPlayerTask.task->vals;
    }
    max = tri->v[0]->vy;
    if (max < tri->v[1]->vy) {
        max = tri->v[1]->vy;
    }
    if (max < tri->v[2]->vy) {
        max = tri->v[2]->vy;
    }
    if (max - ref->vy > 0x200) {
        drawNearTri(tri);
    } else {
        drawFarTriTwoSided2(tri);
    }
}

void drawNearPanelSemi(Face *f) {
    PackedFT4 *ft = gNextPrim;
    PackedGT4Tp *gt = gNextPrim;
    PackedGT4Tp *gt2 = gt + 1;
    PackedTex *tex;
    VECTOR v;
    s32 sz0, sz1, sz2, sz3;
    s32 c0, c1, c2, c3;
    s32 z;

    gOtz = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &ft->xy0, &ft->xy1, &ft->xy3, &ft->xy2, &gGteP, &gGteFlag);
    if (!(gGteFlag & 0xFFFFE000)) {
        gOtz = gteMaxSz4();
        sz0 = gteMinSz4();
        z = (sz0 + gOtz) >> 1;
        sz0 = gteMinSz4();
        if (sz0 < gNearFadeZ) {
            ReadSZfifo4(&sz0, &sz1, &sz2, &sz3);
            sz0 >>= 3;
            sz1 >>= 3;
            sz2 >>= 3;
            sz3 >>= 3;
            RotTrans(f->v[3], &v, &gGteFlag);
            c0 = abs(v.vx) >> 3;
            RotTrans(f->v[2], &v, &gGteFlag);
            c1 = abs(v.vx) >> 3;
            RotTrans(f->v[1], &v, &gGteFlag);
            c3 = abs(v.vx) >> 3;
            RotTrans(f->v[0], &v, &gGteFlag);
            c2 = abs(v.vx) >> 3;
            sz0 = 0x80 - (gNearFadeZ - sz0) * 2;
            sz1 = 0x80 - (gNearFadeZ - sz1) * 2;
            sz2 = 0x80 - (gNearFadeZ - sz2) * 2;
            sz3 = 0x80 - (gNearFadeZ - sz3) * 2;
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
                tex = TEX_AT(gTexInfo.p, f->tex);
                gt->xy3 = ft->xy3;
                gt->xy2 = ft->xy2;
                gt->xy1 = ft->xy1;
                gt->xy0 = ft->xy0;
                gt->uv0 = tex->uv0;
                gt->uv1 = *(u32 *)&tex->uv4;
                gt->uv2 = tex->uv2;
                gt->uv3 = tex->uv3;
                gt->clut = tex->clut2;
                *(u32 *)&gt2->r0 = *(u32 *)&gt->r0;
                gt2->xy0 = gt->xy0;
                *(u32 *)&gt2->uv0 = *(u32 *)&gt->uv0;
                *(u32 *)&gt2->r1 = *(u32 *)&gt->r1;
                gt2->xy1 = gt->xy1;
                gt2->uv1 = *(u32 *)&tex->uv5;
                *(u32 *)&gt2->r2 = *(u32 *)&gt->r2;
                gt2->xy2 = gt->xy2;
                *(u32 *)&gt2->uv2 = *(u32 *)&gt->uv2;
                *(u32 *)&gt2->r3 = *(u32 *)&gt->r3;
                gt2->xy3 = gt->xy3;
                *(u32 *)&gt2->uv3 = *(u32 *)&gt->uv3;
                gt2->clut = tex->cluts[f->clut];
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
                if (gCurOt + gOtz >= gCurOt && gCurOt + gOtz < gCurOt + 0x9FF) {
                    AddPrim(gCurOt + gOtz, gt2);
                }
                if (gCurOt + gOtz >= gCurOt && gCurOt + gOtz < gCurOt + 0x9FF) {
                    AddPrim(gCurOt + gOtz, gt);
                }
                gt2++;
                gNextPrim = gt2;
                return;
            }
        }
        tex = TEX_AT(gTexInfo.p, f->tex);
        ft->uv0 = tex->uv0;
        *(u32 *)&ft->uv1 = *(u32 *)&tex->uv1;
        ft->uv2 = tex->uv2;
        ft->uv3 = tex->uv3;
        ft->clut = tex->cluts[f->clut];
        setlen(ft, 9);
        setcode(ft, 0x2F);
        if (gCurOt + z >= gCurOt && gCurOt + z < gCurOt + 0x9FF) {
            AddPrim(gCurOt + z, ft);
        }
        ft++;
        gNextPrim = ft;
    }
}

void drawFarPanelSemi(Face *f) {
    PackedFT4 *prim = gNextPrim;
    PackedTex *tex;
    u32 *ot;
    s32 mid;
    s16 c;

    gOtz = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &gGteP, &gGteFlag);
    if (!(gGteFlag & 0xFFFFE000)) {
        gOtz = gteMaxSz4();
        mid = ((s16)gteMinSz4() + gOtz) >> 1;
        if (gOtz > gFogStart) {
            c = (0x100 - (gOtz - gFogStart)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            tex = TEX_AT(gTexInfo.p, f->tex);
            prim->uv0 = tex->uv0;
            *(u32 *)&prim->uv1 = *(u32 *)&tex->uv1;
            prim->uv2 = tex->uv2;
            prim->uv3 = tex->uv3;
            prim->clut = tex->cluts[f->clut];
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

void drawNearPanel(Face *f) {
    PackedFT4 *ft = gNextRawFT4;
    PackedGT4Tp *gt = gNextPrim;
    PackedGT4Tp *gt2 = gt + 1;
    PackedTex *tex;
    VECTOR v;
    s32 sz0, sz1, sz2, sz3;
    s32 c0, c1, c2, c3;

    gOtz = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &ft->xy0, &ft->xy1, &ft->xy3, &ft->xy2, &gGteP, &gGteFlag);
    if (!(gGteFlag & 0xFFFFE000)) {
        gOtz = gteMaxSz4();
        sz0 = gteMinSz4();
        gOtz = (sz0 + gOtz) >> 1;
        sz0 = gteMinSz4();
        if (sz0 < gNearFadeZ) {
            ReadSZfifo4(&sz0, &sz1, &sz2, &sz3);
            sz0 >>= 3;
            sz1 >>= 3;
            sz2 >>= 3;
            sz3 >>= 3;
            RotTrans(f->v[3], &v, &gGteFlag);
            c0 = abs(v.vx) >> 3;
            RotTrans(f->v[2], &v, &gGteFlag);
            c1 = abs(v.vx) >> 3;
            RotTrans(f->v[1], &v, &gGteFlag);
            c3 = abs(v.vx) >> 3;
            RotTrans(f->v[0], &v, &gGteFlag);
            c2 = abs(v.vx) >> 3;
            sz0 = 0x80 - (gNearFadeZ - sz0) * 2;
            sz1 = 0x80 - (gNearFadeZ - sz1) * 2;
            sz2 = 0x80 - (gNearFadeZ - sz2) * 2;
            sz3 = 0x80 - (gNearFadeZ - sz3) * 2;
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
                tex = TEX_AT(gTexInfo.p, f->tex);
                gt->xy3 = ft->xy3;
                gt->xy2 = ft->xy2;
                gt->xy1 = ft->xy1;
                gt->xy0 = ft->xy0;
                gt->uv0 = tex->uv0;
                gt->uv1 = *(u32 *)&tex->uv4;
                gt->uv2 = tex->uv2;
                gt->uv3 = tex->uv3;
                gt->clut = tex->clut2;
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
                gt2->uv1 = *(u32 *)&tex->uv5;
                *(u32 *)&gt2->r2 = *(u32 *)&gt->r2;
                gt2->xy2 = gt->xy2;
                *(u32 *)&gt2->uv2 = *(u32 *)&gt->uv2;
                *(u32 *)&gt2->r3 = *(u32 *)&gt->r3;
                gt2->xy3 = gt->xy3;
                *(u32 *)&gt2->uv3 = *(u32 *)&gt->uv3;
                gt2->clut = tex->cluts[f->clut];
                setlen(gt, 12);
                setcode(gt, 0x3C);
                setlen(gt2, 12);
                setcode(gt2, 0x3C);
                setSemiTrans(gt, 1);
                setSemiTrans(gt2, 1);
                if (gCurOt + gOtz >= gCurOt && gCurOt + gOtz < gCurOt + 0x9FF) {
                    AddPrim(gCurOt + gOtz, gt2);
                }
                if (gCurOt + gOtz >= gCurOt && gCurOt + gOtz < gCurOt + 0x9FF) {
                    AddPrim(gCurOt + gOtz, gt);
                }
                gt2++;
                gNextPrim = gt2;
                return;
            }
        }
        tex = TEX_AT(gTexInfo.p, f->tex);
        ft->uv0 = tex->uv0;
        *(u32 *)&ft->uv1 = *(u32 *)&tex->uv1;
        ft->uv2 = tex->uv2;
        ft->uv3 = tex->uv3;
        ft->clut = tex->cluts[f->clut];
        if (gCurOt + gOtz + 20 >= gCurOt && gCurOt + gOtz + 20 < gCurOt + 0x9FF) {
            AddPrim(gCurOt + gOtz + 20, ft);
        }
        gNextRawFT4++;
    }
}

void drawFarPanel(Face *f) {
    PackedFT4 *prim = gNextShadedFT4;
    PackedTex *tex;
    u32 *ot;
    s32 mid;
    s16 c;

    gOtz = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &gGteP, &gGteFlag);
    if (!(gGteFlag & 0xFFFFE000)) {
        gOtz = gteMaxSz4();
        mid = ((s16)gteMinSz4() + gOtz) >> 1;
        if (gOtz > gFogStart) {
            c = (0x100 - (gOtz - gFogStart)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            tex = TEX_AT(gTexInfo.p, f->tex);
            prim->uv0 = tex->uv0;
            *(u32 *)&prim->uv1 = *(u32 *)&tex->uv1;
            prim->uv2 = tex->uv2;
            prim->uv3 = tex->uv3;
            prim->clut = tex->cluts[f->clut];
            prim->r0 = c;
            prim->g0 = c;
            prim->b0 = c;
            ot = gCurOt + mid + 20;
            if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                AddPrim(ot, prim);
            }
            gNextShadedFT4++;
        }
    }
}
