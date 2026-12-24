#include "common.h"
#include "psyq/libcd.h"
#include "psyq/libetc.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "dh1/object.h"
#include "dh1/prim.h"
#include "dh1/psyq.h"
#include "dh1/vec.h"
#include "dh1/world.h"
#include "dh1/effect/effect.h"
#include "dh1/gfx/draw.h"
#include "dh1/gfx/gte.h"
#include "dh1/gfx/model.h"
#include "dh1/level/collision.h"
#include "dh1/level/floor_intro.h"
#include "dh1/level/level_load.h"
#include "dh1/main.h"
#include "dh1/object/scenery.h"
#include "dh1/ui/high_score.h"
#include "dh1/ui/name_entry.h"
#include "dh1/ui/radar.h"
#include "dh1/ui/text.h"
#include "dh1/ui/title.h"

extern s16 gRayWidths[];
extern u16 gFaceModes[];
extern s16 gGridStepIndex[][32];
extern u8 gBonesType2[];
extern u8 gShadowBones[];
extern u8 gBones[];
extern u8 gBonesType4[];
extern u8 gHeadFrames[];
extern u8 gHeadMirror[];
extern s16 gCameraRotY;
extern s16 gFacesDrawn;
extern s16 D_800A342C;
extern SVECTOR gTempPos3;
extern u8 gJointMem[];
extern SVECTOR gBlendJoints[];

INCLUDE_SDATA("asm/dh1/nonmatchings/gfx/model", gZeroVec);

INCLUDE_SDATA("asm/dh1/nonmatchings/gfx/model", gCameraHeight);

INCLUDE_SDATA("asm/dh1/nonmatchings/gfx/model", gRadarDist);

INCLUDE_SDATA("asm/dh1/nonmatchings/gfx/model", gViewScale);

INCLUDE_SDATA("asm/dh1/nonmatchings/gfx/model", gActionActive);

INCLUDE_SDATA("asm/dh1/nonmatchings/gfx/model", gColorWhite);

INCLUDE_SDATA("asm/dh1/nonmatchings/gfx/model", gColorGrey);

INCLUDE_SDATA("asm/dh1/nonmatchings/gfx/model", gColorGreen);

INCLUDE_SDATA("asm/dh1/nonmatchings/gfx/model", gColorRed);

INCLUDE_SDATA("asm/dh1/nonmatchings/gfx/model", gColorDarkRed);

INCLUDE_SDATA("asm/dh1/nonmatchings/gfx/model", gColorBrown);

INCLUDE_SDATA("asm/dh1/nonmatchings/gfx/model", gColorBlue);

INCLUDE_SDATA("asm/dh1/nonmatchings/gfx/model", gColorYellow);

INCLUDE_SDATA("asm/dh1/nonmatchings/gfx/model", gColorOrange);

INCLUDE_SDATA("asm/dh1/nonmatchings/gfx/model", gColorPeach);

INCLUDE_SDATA("asm/dh1/nonmatchings/gfx/model", gColorBlack);

INCLUDE_SDATA("asm/dh1/nonmatchings/gfx/model", gMenuSelectedTop);

INCLUDE_SDATA("asm/dh1/nonmatchings/gfx/model", gMenuUnselected);

INCLUDE_SDATA("asm/dh1/nonmatchings/gfx/model", gMenuSelectedBottom);

INCLUDE_SDATA("asm/dh1/nonmatchings/gfx/model", gCdPollTimer);

void scaleMatrixDepth(MATRIX *m, s16 scale) {
    m->m[2][0] = (m->m[2][0] * scale) >> 12;
    m->m[2][1] = (m->m[2][1] * scale) >> 12;
    m->m[2][2] = (m->m[2][2] * scale) >> 12;
}

s32 func_80022424(void) {
    return 0;
}

s32 loadFileWithBar(u32 *buf, char *name) {
    CdlFILE file;
    TILE tile;
    s32 i;

    CdSetDebug(0);
    if (CdSearchFile(&file, name) == NULL) {
        for (i = 0; i < 201; i++) {
            VSync(0);
            LoadTPage(func_80022424, 0, 0, 0xFA, i & 0xFF, 0x100, 0x100);
        }
        return 0;
    }
    CdControlB(0x15, (unsigned char *)&file.pos, 0);
    CdRead((file.size + 0x7FF) >> 11, buf, 0x80);
    i = 0;
    tile.x0 = 0;
    tile.y0 = 200;
    tile.w = 320;
    tile.h = 15;
    tile.r0 = 0;
    tile.g0 = 0;
    tile.b0 = 0;
    SetTile(&tile);
    DrawPrim(&tile);
    tile.w = 1;
    tile.h = 5;
    tile.r0 = 0xFF;
    tile.g0 = 0xFF;
    tile.b0 = 0;
    while (CdReadSync(1, 0) > 0) {
        VSync(0);
        if (i++ > 300) {
            return 0;
        }
        switch (i % 10) {
        case 0:
            tile.h = 10;
            break;
        case 5:
            tile.h = 5;
            break;
        default:
            tile.h = 1;
            break;
        }
        tile.x0 = i;
        DrawPrim(&tile);
    }
    return file.size;
}

void *align4(void *p) {
    u32 v = (u32)p;
    v += 3;
    v &= ~3;
    return (void *)v;
}

typedef struct {
    s16 ang;
    s16 dx;
    s16 dz;
} GridStep;

typedef struct {
    ModelFace *faces;
    s16 mode;
} VisibleCell;
extern VisibleCell gVisibleCells[];
extern GridStep gGridSteps[];

void drawMapTask(void) {
    GridCell *cell;
    ModelFace *f;
    u16 cx;
    u16 cz;
    s16 ang;
    u16 x;
    u16 z;
    s16 n;
    s16 ray;
    s16 far;
    s16 lo;
    s16 hi;
    s16 k;
    s16 j;

    gDynamicColliderCount = 0;
    gFogStart = 0x480;
    ang = -gCameraRotY;
    cx = gGrid.x + (gCameraPos.vx >> 9);
    cz = gGrid.z + (gCameraPos.vz >> 9);
    SetRotMatrix(&gViewMatrix);
    n = 0;
    SetTransMatrix(&gViewMatrix);
    if (cx < gGrid.w && cz < gGrid.h) {
        cell = gGrid.cells + gGrid.w * cz + cx;
        cell->distant = 0;
        if (gObjectsOn != 0 && cell->handler != NULL) {
            cell->handler(cx, cz, cell);
        }
        if (cell->faces != NULL) {
            gVisibleCells[n].faces = cell->faces;
            gVisibleCells[n].mode = 1;
            n++;
        }
    }
    for (ray = 0; ray < 17; ray++) {
        far = ray >= 8;
        hi = (ang & 0xFFF) + gRayWidths[ray];
        lo = (ang & 0xFFF) - gRayWidths[ray];
        if (lo < 0) {
            lo += 0x1000;
            hi += 0x1000;
        }
        k = gGridStepIndex[ray][lo / 128];
        while (gGridSteps[k].ang < lo) {
            k++;
        }
        D_800A342C = 0;
        j = k - 1;
        if (j < gGridStepIndex[ray][0]) {
            j = gGridStepIndex[ray][31];
        }
        x = cx + gGridSteps[j].dx;
        z = cz + gGridSteps[j].dz;
        if (x < gGrid.w && z < gGrid.h) {
            cell = gGrid.cells + gGrid.w * z + x;
            cell->distant = far;
            if (gObjectsOn != 0 && cell->handler != NULL) {
                cell->handler(x, z, cell);
            }
        }
        while (gGridSteps[k].ang <= hi) {
            x = cx + gGridSteps[k].dx;
            z = cz + gGridSteps[k++].dz;
            if (x < gGrid.w && z < gGrid.h) {
                cell = gGrid.cells + gGrid.w * z + x;
                cell->distant = far;
                if (gObjectsOn != 0 && cell->handler != NULL) {
                    cell->handler(x, z, cell);
                }
                if (cell->faces != NULL && ray != 16) {
                    gVisibleCells[n].faces = cell->faces;
                    if (ray < 8) {
                        gVisibleCells[n].mode = 1;
                    } else {
                        gVisibleCells[n].mode = 0;
                    }
                    n++;
                }
            }
        }
        x = cx + gGridSteps[k].dx;
        z = cz + gGridSteps[k].dz;
        if (x < gGrid.w && z < gGrid.h) {
            cell = gGrid.cells + gGrid.w * z + x;
            cell->distant = far;
            if (gObjectsOn != 0 && cell->handler != NULL) {
                cell->handler(x, z, cell);
            }
        }
    }
    while (n-- != 0) {
        f = gVisibleCells[n].faces;
        switch (gVisibleCells[n].mode) {
        case 0:
            do {
                gFarFaceFuncs[f->flags & 0x1F](f);
                gFacesDrawn++;
            } while (!((f++)->flags & 0x80));
            break;
        case 1:
            do {
                gNearFaceFuncs[f->flags & 0x1F](f);
                gFacesDrawn++;
            } while (!((f++)->flags & 0x80));
            break;
        }
    }
}

extern void *gTexInfo;

void drawFaceByMode(Face *f) {
    PackedFT3Tp *ft;
    PackedFT4 *p;
    u16 *tex;
    u32 *ot;
    u16 t;
    s16 c;

    if ((s32)gNextPrim > gPrimLimits[gFrameIndex].end - 400) {
        return;
    }
    t = gFaceModes[*(u16 *)&f->type & 0x1F];
    if (t & 0x100) {
        return;
    }
    if (t & 2) {
        ft = gNextPrim;
        if (t & 1) {
            gOtz = RotTransPers3(f->v[2], f->v[1], f->v[0], &ft->xy0, &ft->xy1, &ft->xy2, &gGteP, &gGteFlag);
        } else if (RotNclip3(f->v[2], f->v[1], f->v[0], &ft->xy0, &ft->xy1, &ft->xy2, &gGteP, &gOtz, &gGteFlag) <= 0) {
            return;
        }
        gOtz = gteMaxSz3();
        if (gDrawOffscreen != 0 && gOtz < 8) {
            return;
        }
        if (gOtz > gFogStart) {
            c = (0x100 - (gOtz - gFogStart)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            tex = (u16 *)((u8 *)gTexInfo + f->tex);
            ft->uv0 = tex[0];
            ft->uv1 = *(u32 *)(tex + 2);
            ft->uv2 = tex[4];
            ft->clut = tex[f->clut + 14];
            ft->r0 = c;
            ft->g0 = c;
            ft->b0 = c;
            if (t & 4) {
                setSemiTrans(ft, 1);
            }
            setlen(ft, 7);
            setcode(ft, 0x24);
            ot = gCurOt + gOtz;
            if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                AddPrim(ot, ft);
            }
            ft++;
            gNextPrim = ft;
        }
    } else {
        p = gNextPrim;
        if (!(t & 4)) {
            p = gNextShadedFT4;
        }
        if (t & 1) {
            gOtz = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &p->xy0, &p->xy1, &p->xy3, &p->xy2, &gGteP, &gGteFlag);
        } else if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &p->xy0, &p->xy1, &p->xy3, &p->xy2, &gGteP, &gOtz, &gGteFlag) <= 0) {
            return;
        }
        gOtz = gteMaxSz4();
        if (gOtz > gFogStart) {
            c = (0x100 - (gOtz - gFogStart)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            tex = (u16 *)((u8 *)gTexInfo + f->tex);
            if (t & 8) {
                p->uv1 = tex[0];
                p->uv0 = tex[2];
                p->uv3 = tex[4];
                p->uv2 = tex[6];
                p->tpage = tex[3];
            } else {
                p->uv0 = tex[0];
                *(u32 *)&p->uv1 = *(u32 *)(tex + 2);
                p->uv2 = tex[4];
                p->uv3 = tex[6];
            }
            p->clut = tex[f->clut + 14];
            p->r0 = c;
            p->g0 = c;
            p->b0 = c;
            if (t & 4) {
                setlen(p, 9);
                setcode(p, 0x2E);
            }
            ot = gCurOt + gOtz;
            if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                AddPrim(ot, p);
            }
            if (t & 4) {
                p++;
                gNextPrim = p;
            } else {
                gNextShadedFT4++;
            }
        }
    }
}


void tintPalette(unsigned short *src, s16 t, u8 r, u8 g, u8 b, s32 unused) {
    unsigned short *dst;
    u8 col[3];
    unsigned short i;
    int semi;
    unsigned short stp;

    SetFarColor(r, g, b);
    dst = gTempPalette;
    i = 0;
    semi = 0;
    for (; i < 16; i++) {
        stp = 0;
        if (*src == 0) {
            col[0] = 0;
            col[1] = 0;
            col[2] = 0;
            src++;
        } else {
            if (semi) {
                stp = (i < 4) << 15;
            } else {
                stp = 0x8000;
            }
            col[0] = (*src & 0x1F) << 3;
            col[1] = ((*src >> 5) & 0x1F) << 3;
            col[2] = ((*src >> 10) & 0x1F) << 3;
            src++;
            col[0] = lerp12(col[0], r, t);
            col[1] = lerp12(col[1], g, t);
            col[2] = lerp12(col[2], b, t);
        }
        *dst++ = stp | (((col[0] >> 3) + ((col[1] >> 3) << 5) + ((col[2] >> 3) << 10)) & 0x7FFF);
    }
}

void whitenPalette(unsigned short *src) {
    unsigned short *dst = gTempPalette;
    unsigned short i;
    int unused[2];

    for (i = 0; i < 16; i++) {
        if (*src == 0) {
            *dst = 0;
        } else {
            *dst = 0xFFFF;
        }
        dst++;
        src++;
    }
}

MATRIX *rotMatrixZYX(SVECTOR *r, MATRIX *m) {
    s16 cx, sx, cy, sy, cz, sz;
    s16 cxsy, sxsy;

    cx = gSinTable[(-(u16)r->vx + 0x400) & 0xFFF];
    sy = gSinTable[-(u16)r->vy & 0xFFF];
    sx = gSinTable[-(u16)r->vx & 0xFFF];
    cxsy = (cx * sy) >> 12;
    sxsy = (sx * sy) >> 12;
    cy = gSinTable[(-(u16)r->vy + 0x400) & 0xFFF];
    cz = gSinTable[(-(u16)r->vz + 0x400) & 0xFFF];
    sz = gSinTable[-(u16)r->vz & 0xFFF];
    m->m[0][0] = (u32)(cy * cz) >> 12;
    m->m[0][1] = (u32)(-cx * sz - sxsy * cz) >> 12;
    m->m[0][2] = (u32)(sx * sz - cxsy * cz) >> 12;
    m->m[1][0] = (u32)(cy * sz) >> 12;
    m->m[1][1] = (u32)(cx * cz - sxsy * sz) >> 12;
    m->m[1][2] = (u32)(-sx * cz - cxsy * sz) >> 12;
    m->m[2][0] = sy;
    m->m[2][1] = (u32)(sx * cy) >> 12;
    m->m[2][2] = (u32)(cx * cy) >> 12;
    return m;
}

MATRIX *rotMatrixYZX(SVECTOR *r, MATRIX *m) {
    s16 cx, sx, cy, sy, cz, sz;
    u16 ax, ay, az;
    s32 cxsy, cxcy, sxsy, sxcy;

    ax = r->vx;
    ay = r->vy;
    cx = gSinTable[(ax + 0x400) & 0xFFF];
    sy = gSinTable[ay & 0xFFF];
    cxsy = cx * sy;
    cy = gSinTable[(ay + 0x400) & 0xFFF];
    cxcy = cx * cy;
    sx = gSinTable[ax & 0xFFF];
    sxsy = sx * sy;
    sxcy = sx * cy;
    az = r->vz;
    cz = gSinTable[(az + 0x400) & 0xFFF];
    sz = gSinTable[az & 0xFFF];
    m->m[0][0] = (u32)(cy * cz) >> 12;
    m->m[0][1] = (u32)(-(s16)(cxcy >> 12) * sz - sxsy) >> 12;
    m->m[0][2] = (u32)((s16)(sxcy >> 12) * sz - cxsy) >> 12;
    m->m[1][0] = sz;
    m->m[1][1] = (u32)(cx * cz) >> 12;
    m->m[1][2] = (u32)(-sx * cz) >> 12;
    m->m[2][0] = (u32)(sy * cz) >> 12;
    m->m[2][1] = (u32)(-(s16)(cxsy >> 12) * sz + sxcy) >> 12;
    m->m[2][2] = (u32)((s16)(sxsy >> 12) * sz + cxcy) >> 12;
    return m;
}

MATRIX *setViewRotation(SVECTOR *rot, MATRIX *m) {
    u16 ax, ay, az;
    s16 cx, sx, cy, sy, cz, sz;
    s32 sxsy, sxcy;

    ax = rot->vx;
    ay = rot->vy;
    sx = gSinTable[ax & 0xFFF];
    sy = gSinTable[ay & 0xFFF];
    sxsy = sx * sy;
    cy = gSinTable[(ay + 0x400) & 0xFFF];
    sxcy = sx * cy;
    az = rot->vz;
    cz = gSinTable[(az + 0x400) & 0xFFF];
    sz = gSinTable[az & 0xFFF];
    cx = gSinTable[(ax + 0x400) & 0xFFF];
    m->m[0][0] = -((cy * cz + (s16)(sxsy >> 12) * sz) >> 12);
    m->m[0][1] = -((-cx * sz) >> 12);
    m->m[0][2] = -((-sy * cz + (s16)(sxcy >> 12) * sz) >> 12);
    m->m[1][0] = -((cy * sz - (s16)(sxsy >> 12) * cz) >> 12);
    m->m[1][1] = -((cx * cz) >> 12);
    m->m[1][2] = -((-sy * sz - (s16)(sxcy >> 12) * cz) >> 12);
    m->m[2][1] = sx;
    m->m[2][0] = (u32)(cx * sy) >> 12;
    m->m[2][2] = (u32)(cx * cy) >> 12;
    return m;
}

MATRIX *setViewRotation2(SVECTOR *rot, MATRIX *m) {
    u16 ax, ay, az;
    s16 cx, sx, cy, sy, cz, sz;
    s32 sxsy, sxcy;

    ax = rot->vx;
    ay = rot->vy;
    sx = gSinTable[ax & 0xFFF];
    sy = gSinTable[ay & 0xFFF];
    sxsy = sx * sy;
    cy = gSinTable[(ay + 0x400) & 0xFFF];
    sxcy = sx * cy;
    az = rot->vz;
    cz = gSinTable[(az + 0x400) & 0xFFF];
    sz = gSinTable[az & 0xFFF];
    cx = gSinTable[(ax + 0x400) & 0xFFF];
    m->m[0][0] = -((cy * cz + (s16)(sxsy >> 12) * sz) >> 12);
    m->m[0][1] = -((-cx * sz) >> 12);
    m->m[0][2] = -((-sy * cz + (s16)(sxcy >> 12) * sz) >> 12);
    m->m[1][0] = -((cy * sz - (s16)(sxsy >> 12) * cz) >> 12);
    m->m[1][1] = -((cx * cz) >> 12);
    m->m[1][2] = -((-sy * sz - (s16)(sxcy >> 12) * cz) >> 12);
    m->m[2][1] = sx;
    m->m[2][0] = (u32)(cx * sy) >> 12;
    m->m[2][2] = (u32)(cx * cy) >> 12;
    return m;
}

MATRIX *rotMatrixXYZ(SVECTOR *r, MATRIX *m) {
    s16 cx, sx, sy, sz;
    s32 cy, cz;
    u16 ax, ay, az;
    s32 cxsy, sxsy;

    ax = r->vx;
    ay = r->vy;
    cx = gSinTable[(ax + 0x400) & 0xFFF];
    sy = gSinTable[ay & 0xFFF];
    cxsy = cx * sy;
    sx = gSinTable[ax & 0xFFF];
    sxsy = sx * sy;
    az = r->vz;
    cy = gSinTable[(ay + 0x400) & 0xFFF];
    cz = gSinTable[(az + 0x400) & 0xFFF];
    sz = gSinTable[az & 0xFFF];
    m->m[0][2] = -sy;
    m->m[0][0] = (u32)(cy * cz) >> 12;
    m->m[0][1] = (u32)(-cy * sz) >> 12;
    m->m[1][0] = (u32)(cx * sz - (s16)(sxsy >> 12) * cz) >> 12;
    m->m[1][1] = (u32)((s16)(sxsy >> 12) * sz + cx * cz) >> 12;
    m->m[1][2] = (u32)(-sx * cy) >> 12;
    m->m[2][0] = (u32)((s16)(cxsy >> 12) * cz + sx * sz) >> 12;
    m->m[2][1] = (u32)(sx * cz - (s16)(cxsy >> 12) * sz) >> 12;
    m->m[2][2] = (u32)(cx * cy) >> 12;
    return m;
}

s16 getFloorHeight(void *obj, s32 *a, s32 *b) {
    SVECTOR *p = obj;
    s16 *out = (s16 *)a;
    s16 *side = (s16 *)b;
    s16 cx = (p->vx >> 8) + gGridX * 2;
    s16 cz = (p->vz >> 8) + gGridZ * 2;
    u16 *c;
    s16 h0, h1, h2, h3;
    s16 alt;
    s16 inv;
    s16 res;
    s16 top, bot;
    s16 v;
    s16 fx;
    s16 fz;

    if ((u16)cx >= 0x7C || (u16)cz >= 0x7C) {
        *out = 0;
        *side = 0;
        return 0;
    }
    inv = 0;
    c = &gHeightCells[(cx + gGridHeightsPerRow * cz) * 5];
    h0 = c[0];
    h1 = c[1];
    h2 = c[2];
    h3 = c[3];
    alt = 0;
    res = -1;
    *side = -1;
    if (h0 < 0) {
        fx = p->vx & 0xFF;
        fz = p->vz & 0xFF;
        alt = h2;
        inv = ~h0;
        *side = 0;
        res = inv;
        if (0xFF - fz < fx) {
            res = alt;
        }
    }
    if (h1 < 0) {
        fx = p->vx & 0xFF;
        fz = p->vz & 0xFF;
        alt = h3;
        inv = ~h1;
        *side = 1;
        res = inv;
        if (fx < fz) {
            res = alt;
        }
    }
    if (h2 < 0) {
        fx = p->vx & 0xFF;
        fz = p->vz & 0xFF;
        alt = h0;
        inv = ~h2;
        *side = 2;
        res = inv;
        if (fx < 0xFF - fz) {
            res = alt;
        }
    }
    if (h3 < 0) {
        fx = p->vx & 0xFF;
        fz = p->vz & 0xFF;
        alt = h1;
        inv = ~h3;
        *side = 3;
        res = inv;
        if (fz < fx) {
            res = alt;
        }
    }
    if (res == -1) {
        top = ((0x100 - (p->vx & 0xFF)) * h0 + (p->vx & 0xFF) * h1) >> 8;
        bot = ((0x100 - (p->vx & 0xFF)) * h3 + (p->vx & 0xFF) * h2) >> 8;
        res = ((0x100 - (p->vz & 0xFF)) * top + (p->vz & 0xFF) * bot) >> 8;
        *out = res;
        if ((c[4] & 0x800) && p->vy < res - 0x200) {
            res -= (c[4] & 0x700) + 0x500;
            if (p->vy < res - 0x80) {
                return 0;
            }
        }
    } else {
        *out = alt;
        if ((c[4] & 0x800) && p->vy < res - 0x200) {
            if (res == alt) {
                v = alt - ((c[4] & 0x700) + 0x500);
                if (p->vy < v - 0x80) {
                    return 0;
                }
                return v;
            }
            v = alt - ((c[4] & 0x700) + 0x500);
            if (v != inv) {
                return 0;
            }
            return v;
        }
    }
    return res;
}

void lerpVec3(s16 *a, s16 *b, s16 t, s16 *out) {
    out[0] = lerp12(a[0], b[0], t);
    out[1] = lerp12(a[1], b[1], t);
    out[2] = lerp12(a[2], b[2], t);
}

typedef struct {
    SVECTOR v[26]; /* the joints */
    s16 heading;
    s16 yaw;
    s16 travel; /* distance walked so far */
    s16 padD6;
} AnimFrame;

typedef struct {
    u32 period;
    u32 count;
    u32 frameTime;
    u32 scale;
    u8 pad10[8];
    AnimFrame frames[1];
} AnimData;

void orientAnim(s16 idx) {
    AnimData *anim = (AnimData *)gAnims[idx].p;
    AnimFrame *f;
    SVECTOR *v;
    s32 dz;
    s32 dx;
    s16 acc;
    s16 n;
    s16 j;
    s16 a;
    s32 d;

    dx = 0;
    dz = 0;
    n = anim->count;
    acc = 0;
    while (n--) {
        f = &anim->frames[n];
        dx += f->v[20].vx - f->v[14].vx;
        dz += f->v[20].vz - f->v[14].vz;
    }
    v = &gTempPos2;
    v->vx = dx;
    v->vz = dz;
    gTempPos3.vx = 0;
    gTempPos3.vz = 0;
    gTempPos.vy = a = 0x400 - angleXZ(v, &gTempPos3);
    gTempPos.vx = 0;
    gTempPos.vz = 0;
    switch (idx) {
    case 12:
        gTempPos.vy = a + 0x200;
        break;
    case 13:
        gTempPos.vy = a + 0x200;
        break;
    case 10:
        gTempPos.vy = a + 0x96;
        break;
    case 46:
        gTempPos.vy = a + 0x800;
        break;
    }
    rotMatrixXYZ(&gTempPos, &gTempMatrix);
    n = anim->count;
    while (n--) {
        f = &anim->frames[n];
        anim->frames[n].heading = 0;
        j = 25;
        do {
            ApplyMatrix(&gTempMatrix, &f->v[j], &gTempVec2);
            f->v[j].vx = (u32)(gTempVec2.vx * 3) >> 1;
            f->v[j].vy = (u32)(gTempVec2.vy * 3) >> 1;
            f->v[j].vz = (u32)(gTempVec2.vz * 3) >> 1;
        } while (j--);
        anim->frames[n].yaw = angleXZ(&f->v[4], &f->v[8]) + 0x400;
    }
    for (n = 0; n < anim->count; n++) {
        f = &anim->frames[n];
        if (n != 0) {
            v = anim->frames[n - 1].v;
        } else {
            v = anim->frames[anim->count - 1].v;
        }
        d = v[19].vz - f->v[19].vz;
        dx = v[25].vz - f->v[25].vz;
        if (dx < d) {
            d = dx;
        }
        acc += d;
        anim->frames[n].travel = acc;
    }
}

void adjustAnimJoints(s16 idx) {
    AnimData *anim = (AnimData *)gAnims[idx].p;
    AnimFrame *f;
    s16 tmp[4];
    s16 n = anim->count;

    while (n--) {
        f = &anim->frames[n];
        lerpVec3(&f->v[4].vx, &f->v[5].vx, 0x800, tmp);
        lerpVec3(&f->v[4].vx, tmp, 0x100, &f->v[4].vx);
        lerpVec3(&f->v[5].vx, tmp, 0x400, &f->v[5].vx);
        lerpVec3(&f->v[6].vx, &f->v[7].vx, 0x800, tmp);
        lerpVec3(&f->v[6].vx, tmp, 0x400, &f->v[6].vx);
        lerpVec3(&f->v[7].vx, tmp, 0x400, &f->v[7].vx);
        lerpVec3(&f->v[8].vx, &f->v[9].vx, 0x800, tmp);
        lerpVec3(&f->v[8].vx, tmp, 0x100, &f->v[8].vx);
        lerpVec3(&f->v[9].vx, tmp, 0x400, &f->v[9].vx);
        lerpVec3(&f->v[10].vx, &f->v[11].vx, 0x800, tmp);
        lerpVec3(&f->v[10].vx, tmp, 0x400, &f->v[10].vx);
        lerpVec3(&f->v[11].vx, tmp, 0x400, &f->v[11].vx);
        lerpVec3(&f->v[4].vx, &f->v[8].vx, 0x800, tmp);
        lerpVec3(&f->v[4].vx, tmp, -0x7D0, &f->v[4].vx);
        lerpVec3(&f->v[8].vx, tmp, -0x7D0, &f->v[8].vx);
        lerpVec3(&f->v[14].vx, &f->v[15].vx, -0x200, &f->v[14].vx);
        lerpVec3(&f->v[20].vx, &f->v[21].vx, -0x200, &f->v[20].vx);
    }
}

/* A limb, drawn as a textured strip between two joints. */
typedef struct {
    SVECTOR *v[3];
    s16 width;
    s16 unkE;
    s16 wobble;
    u16 tex;
    s16 tex2;
    s16 unk16; /* only written */
    s16 unk18;
    s16 type;
} Bone;

void initBones(u8 *data) {
    Bone *tris = (Bone *)data;
    s16 i;
    s32 c, e, f;
    s32 t;

    for (i = 0; (s32)tris[i].v[0] != -1; i++) {
        t = (u16)tris[i].tex2;
        c = tris[i].width;
        e = tris[i].unkE;
        f = tris[i].wobble;
        tris[i].v[0] = &gJoints[(s32)tris[i].v[0]];
        tris[i].v[1] = &gJoints[(s32)tris[i].v[1]];
        tris[i].v[2] = &gJoints[(s32)tris[i].v[2]];
        tris[i].tex *= 44;
        tris[i].unkE = e;
        tris[i].wobble = f;
        tris[i].unk16 = tris[i].unk16;
        tris[i].unk18 = tris[i].unk18;
        tris[i].type = tris[i].type;
        tris[i].tex2 = (u16)t * 44;
        tris[i].width = c;
    }
}

void initAnims(void) {
    s32 *file;
    s32 n;
    Entry16 *e;
    s16 i;

    gJoints = align4(gJointMem);
    initBones(gBonesType2);
    initBones(gBones);
    initBones(gShadowBones);
    initBones(gBonesType4);
    file = getPackEntry(gLoadPtr, 0);
    n = *file;
    gAnims = (Entry16 *)(file + 1);
    while (n--) {
        e = gAnims++;
        e->p = (int *)((u8 *)file + (s32)e->p);
    }
    gAnims = (Entry16 *)(file + 1);
    gLoadPtr = getPackEntry(gLoadPtr, 1);
    gLevelMem = align4(gLoadPtr);
    i = *file;
    while (i--) {
        orientAnim(i);
    }
    i = *file;
    while (i--) {
        adjustAnimJoints(i);
    }
}

void copyAnim(Anim *src, Anim *dst) {
    dst->prevId = src->prevId;
    dst->id = src->id;
    dst->unk4 = src->unk4;
    dst->speed = src->speed;
    dst->prevTime = src->prevTime;
    dst->time = src->time;
    dst->blend = src->blend;
    dst->flags = src->flags;
    dst->blendState = src->blendState;
    dst->nextFrame = src->nextFrame;
    dst->blendStep = src->blendStep;
    dst->headTurn = src->headTurn;
    dst->noBlend = src->noBlend;
    dst->headTex = src->headTex;
    dst->shirtTex = src->shirtTex;
    dst->legsTex = src->legsTex;
    dst->shoesTex = src->shoesTex;
    dst->overlayTex = src->overlayTex;
    dst->unk2A = src->unk2A;
    dst->limbWidth = src->limbWidth;
    dst->bodyType = src->bodyType;
}

void setAnimLook(Anim *obj, s16 idx) {
    obj->bodyType = gLooks[idx].bodyType;
    obj->headTex = gLooks[idx].headTex;
    obj->shirtTex = gLooks[idx].shirtTex;
    obj->legsTex = gLooks[idx].legsTex;
    obj->shoesTex = gLooks[idx].shoesTex;
    obj->overlayTex = gLooks[idx].overlayTex;
    obj->unk2A = 3500;
}

void setRandomLook(Anim *obj) {
    s16 idx;

    idx = randRange(gLookCount);
    obj->bodyType = gLooks[idx].bodyType;
    obj->legsTex = gLooks[idx].legsTex;
    idx = randRange(gLookCount);
    obj->headTex = gLooks[idx].headTex;
    idx = randRange(gLookCount);
    obj->shirtTex = gLooks[idx].shirtTex;
    idx = randRange(gLookCount);
    obj->shoesTex = gLooks[idx].shoesTex;
    idx = randRange(gLookCount);
    obj->overlayTex = gLooks[idx].overlayTex;
    obj->unk2A = 3500;
}

void initAnim(Anim *obj) {
    obj->prevId = obj->id = 0;
    obj->unk4 = 0;
    obj->speed = 0;
    obj->prevTime = 0;
    obj->time = 0;
    obj->blend = 0;
    obj->flags = 0;
    obj->blendState = 0;
    obj->nextFrame = 0;
    obj->blendStep = 0x1000;
    obj->headTurn = 0;
    obj->noBlend = 0;
    obj->unk2A = 3500;
    obj->limbWidth = 100;
    setRandomLook(obj);
}

int randomAnimTime(int i) {
    return (s16)randRange(*gAnims[(s16)i].p);
}

void setAnim(anim, id, time, speed, blend)
Anim *anim;
s16 id;
s16 time;
s16 speed;
s16 blend;

{
    if (anim->noBlend != 0) {
        blend = 0;
        anim->noBlend = 0;
    }
    anim->prevId = anim->id;
    anim->prevTime = anim->time;
    if (time != -1) {
        anim->time = time;
    }
    anim->time = anim->time / gAnims[id].p[2] * gAnims[id].p[2];
    anim->id = id;
    anim->speed = speed;
    if (blend != 0) {
        anim->blendState = 1;
        anim->blendStep = 0x1000 / blend;
    } else {
        anim->blendState = 0;
    }
}

void changeAnim(Anim *anim, s16 id, s16 time, s16 speed, s16 blend) {
    if (anim->id != (u16)id) {
        setAnim(anim, id, time, speed, blend);
    }
}

s16 advanceAnim(Anim *anim) {
    s16 ret = 0;
    int *info;
    s32 t;

    if (anim->blendState == 2) {
        anim->blend += anim->blendStep;
        if (anim->blend >= 0x1000) {
            anim->blendState = 0;
        }
    } else {
        info = gAnims[anim->id].p;
        t = anim->speed + anim->time;
        if (t >= info[0]) {
            anim->time = t - info[0];
        } else if (t < 0) {
            anim->time = t + info[0];
        } else {
            anim->time = t;
        }
        if (anim->flags & 1) {
            if (info[2] * 2 + anim->time >= info[0]) {
                anim->speed = 0;
                ret = -1;
            }
        }
        if (anim->time >= info[0]) {
            ret = -1;
        }
        anim->time %= info[0];
    }
    return ret;
}

s32 averageDepth(s16 a, s16 b) {
    return (a + b - 0x100) >> 5;
}

extern CVECTOR gShadowColor;
extern VECTOR gElbowPos;
extern VECTOR gHandPos1;
extern VECTOR gHandPos2;
extern s16 angleXZ32(VECTOR *a, VECTOR *b);

s16 drawCharacter(SVECTOR *pos, SVECTOR *rot, s16 fade, u16 shadow, Anim *anim) {
    VECTOR a;
    VECTOR b;
    VECTOR c;
    u8 col[4];
    VECTOR unused = {0x1800, 0x1800, 0x1800};
    s16 ys[16];
    SVECTOR unused2;
    CVECTOR shcol;
    DVECTOR center;
    VECTOR unused3;
    VECTOR unused4;
    VECTOR unused5;
    s16 ret;
    s16 relyaw;
    u32 scale;
    Bone *bone;
    s16 n;
    u32 headZ2;
    u32 headZ;
    s16 sn, cs;
    s16 headTex;
    s16 mirror;
    s16 depth;
    s16 limb;
    AnimData *data;
    AnimData *prev;
    SVECTOR *pose;
    POLY_FT4 *p;
    POLY_FT4 *q;
    POLY_FT4 *sh;
    s32 *z;
    u8 *tex;
    u8 *tex2;
    u32 *ot;
    u32 t;
    VECTOR *vp;
    u16 shift;
    s32 yaw, heading, turn;
    s32 w, w2;
    s32 len;
    s32 kx, fy2, ey2;
    s16 t0, t1;
    s16 lo;
    s16 wy;
    s16 i;
    s16 frame, next;
    s16 dx, dy;
    s16 dx2, dy2;
    s16 ex, ey;
    s16 fx, fy;
    s16 ax, ay, bx, by;
    s16 k, m;
    s16 h;

    n = 0;
    headZ2 = 0x200;
    headZ = 0x200;
    shcol = gShadowColor;
    if (anim->noBlend != 0) {
        return 2;
    }
    z = (s32 *)gJoints;
    i = 12;
    do {
        *z++ = 0;
        *z++ = 0;
        *z++ = 0;
        *z++ = 0;
    } while (i--);
    if (anim->id >= 0x2F) {
        return 2;
    }
    data = (AnimData *)gAnims[anim->id].p;
    t = anim->time % data->period;
    frame = (t / data->frameTime) % data->count;
    pose = data->frames[frame].v;
    next = (u32)(frame + 1) % data->count;
    gGteP = ((t % data->frameTime) * data->scale) >> 12;
    if (anim->blendState == 1) {
        anim->blendState = 2;
        anim->nextFrame = next;
        anim->blend = 0;
    }
    if (anim->blendState == 2) {
        prev = (AnimData *)gAnims[anim->prevId].p;
        t = anim->prevTime % prev->period;
        frame = (t / prev->frameTime) % prev->count;
        next = (u32)(frame + 1) % prev->count;
        gGteP = ((t % prev->frameTime) * prev->scale) >> 12;
        z = (s32 *)gBlendJoints;
        i = 12;
        do {
            *z++ = 0;
            *z++ = 0;
            *z++ = 0;
            *z++ = 0;
        } while (i--);
        gteMIMefunc(gBlendJoints, prev->frames[frame].v, 0x1A, 0x1000 - gGteP);
        gteMIMefunc(gBlendJoints, prev->frames[next].v, 0x1A, gGteP);
        data = (AnimData *)gAnims[anim->id].p;
        pose = gBlendJoints;
        gGteP = anim->blend;
        t = anim->time % data->period;
        next = (t / data->frameTime) % data->count;
    }
    gteMIMefunc(gJoints, pose, 0x1A, 0x1000 - gGteP);
    gteMIMefunc(gJoints, data->frames[next].v, 0x1A, gGteP);
    gRelPos.vx = pos->vx - gCameraPos.vx;
    gRelPos.vy = pos->vy - gCameraPos.vy;
    gRelPos.vz = pos->vz - gCameraPos.vz;
    ApplyMatrix(&gViewMatrix, &gRelPos, &gTempVec);
    gModelRot.vx = rot->vx;
    gModelRot.vz = rot->vz;
    gModelRot.vy = rot->vy + 0x800;
    rotMatrixYZX(&gModelRot, &gTempMatrix);
    MulMatrix2(&gViewMatrix, &gTempMatrix);
    SetRotMatrix(&gTempMatrix);
    TransMatrix(&gTempMatrix, &gTempVec);
    SetTransMatrix(&gTempMatrix);
    RotTrans(&gZeroVec, &a, &gGteFlag);
    if (a.vz < 0x100) {
        return 1;
    }
    if (a.vz > 0x3000) {
        return 6;
    }
    if (((a.vx < 0) ? -a.vx : a.vx) > ((a.vz * 0x2328) >> 12)) {
        return 3;
    }
    gOtz = (a.vz >> 4) - 8;
    depth = a.vz >> 3;
    if (depth - 30 < 8) {
        return 1;
    }
    RotTransPers(&gZeroVec, (s32 *)&gTempPos, &gGteP, &gGteFlag);
    if (gTempPos.vy > 400) {
        return 4;
    }
    if (gTempPos.vy < -0x20) {
        return 5;
    }
    if (gTempPos.vx < -0x80) {
        return 2;
    }
    if (gTempPos.vx > gScreenWidth + 0x80) {
        return 2;
    }
    if (gTempPos.vx < 0 || gTempPos.vx > gScreenWidth) {
        ret = 7;
    } else if (gTempPos.vx < 0x20 || gTempPos.vx > gScreenWidth - 0x20) {
        ret = 8;
    } else {
        ret = 9;
    }
    gBodyOt = gNextPrim;
    gNextPrim = (u32 *)gNextPrim + 7;
    ClearOTagR((u32 *)gBodyOt, 6);
    p = (POLY_FT4 *)gNextShadedFT4;
    if (gFadeCharacters == 0) {
        if ((a.vz >> 3) > gFogStart) {
            fade = 0x100 - ((a.vz >> 3) - gFogStart);
            if (fade > 0x80) {
                fade = 0x80;
            }
            if (fade <= 0) {
                return 6;
            }
        } else {
            fade = 0x80;
        }
        col[0] = fade;
        col[1] = fade;
        col[2] = fade;
    } else {
        if (fade < 0x20) {
            return 6;
        }
        col[0] = fade >> 5;
        col[1] = fade >> 5;
        col[2] = fade >> 5;
    }
    scale = ((a.vz >> 1) + 0x1000000) / a.vz;
    relyaw = rot->vy - gCameraRotY;
    scale = (scale * gProjDist + 0x80) >> 8;
    wy = (relyaw + 0x400) & 0x7FF;
    yaw = relyaw;
    heading = (data->frames + frame)->heading + 0x800;
    turn = anim->headTurn + 0x100;
    i = ((yaw + heading + turn) >> 9) & 7;
    headTex = gHeadFrames[i] * 44;
    mirror = gHeadMirror[i];
    center.vx = gScreenWidth >> 1;
    center.vy = gScreenHeight >> 1;
    center.vx = gScreenCenterX;
    center.vy = gScreenCenterY;
    sn = gSinTable[(rot->vy + 0x400) & 0xFFF];
    cs = gSinTable[(rot->vy + 0x800) & 0xFFF];
    bone = (Bone *)gBones;
    vp = &gElbowPos;
    if (anim->bodyType == 2) {
        bone = (Bone *)gBonesType2;
    }
    if (anim->bodyType == 4) {
        bone = (Bone *)gBonesType4;
    }
    shift = 16;
    gOtz = 0;
    if (gCheatFat != 0) {
        limb = 200;
    } else {
        limb = anim->limbWidth;
    }
    for (; bone->v[0] != (SVECTOR *)-1; bone++) {
        switch ((s16)(bone->type - 1)) {
        case 1:
            RotTrans(&gJoints[4], &c, &gGteFlag);
            RotTrans(&gJoints[8], &a, &gGteFlag);
            dx2 = c.vx - a.vx;
            dy2 = c.vy - a.vy;
            RotTrans(&gJoints[0], &a, &gGteFlag);
            RotTrans(&gJoints[1], &b, &gGteFlag);
            lerpVec3(&gJoints[13].vx, &gJoints[12].vx, 0x125C, &gTempPos.vx);
            q = p++;
            RotTrans(&gTempPos, &b, &gGteFlag);
            if (b.vz == 0) {
                break;
            }
            a.vx = gProjDist * b.vx / b.vz + center.vx;
            a.vy = gProjDist * b.vy / b.vz + center.vy;
            lerpVec3(&gJoints[13].vx, &gJoints[12].vx, 0x658, &gTempPos.vx);
            RotTrans(&gTempPos, &b, &gGteFlag);
            if (b.vz == 0) {
                break;
            }
            b.vx = gProjDist * b.vx / b.vz + center.vx;
            b.vy = gProjDist * b.vy / b.vz + center.vy;
            lerpVec3(&gJoints[13].vx, &gJoints[12].vx, 0, &gTempPos.vx);
            RotTrans(&gTempPos, &c, &gGteFlag);
            if (c.vz == 0) {
                break;
            }
            dx = b.vx - a.vx;
            dy = b.vy - a.vy;
            c.vx = gProjDist * c.vx / c.vz + center.vx;
            c.vy = gProjDist * c.vy / c.vz + center.vy;
            len = SquareRoot0(dx * dx + dy * dy);
            if (len == 0) {
                break;
            }
            w = (limb * scale + 0x8000) >> shift;
            if (w < 3) {
                w = 3;
            }
            ex = dx * w / len;
            ey = dy * w / len;
            w2 = (SquareRoot0(dx2 * dx2 + dy2 * dy2) * 0xC00) >> 12;
            if (w2 < 100) {
                w2 = 100;
            }
            if (w2 > 160) {
                w2 = 160;
            }
            w = (w2 * scale + 0x8000) >> shift;
            if (w < 3) {
                w = 3;
            }
            fx = dx * w / len;
            fy = dy * w / len;
            fy2 = fy;
            q->x0 = a.vx - fy2;
            q->y0 = fx + a.vy;
            q->x1 = a.vx + fy2;
            q->y1 = a.vy - fx;
            ey2 = ey;
            p->x0 = (q->x2 = b.vx - ey2);
            p->y0 = (q->y2 = b.vy + ex);
            p->x1 = (q->x3 = b.vx + ey2);
            p->y1 = (q->y3 = b.vy - ex);
            kx = (fy2 * 0xDAC0) >> 16;
            p->x2 = c.vx - kx;
            m = (fx * 0x36B) >> 10;
            p->y2 = m + c.vy;
            p->x3 = c.vx + kx;
            p->y3 = c.vy - m;
            tex = (u8 *)gTexInfo + anim->shirtTex;
            *(u32 *)&q->u0 = *(u32 *)tex;
            *(u32 *)&q->u1 = *(u32 *)(tex + 0x14);
            *(u16 *)&q->u2 = *(u16 *)(tex + 8);
            *(u16 *)&q->u3 = *(u16 *)(tex + 0xC);
            tex2 = (u8 *)gTexInfo + anim->legsTex;
            *(u32 *)&p->u0 = *(u32 *)(tex2 + 0x58);
            *(u32 *)&p->u1 = *(u32 *)(tex2 + 0x6C);
            *(u16 *)&p->u2 = *(u16 *)(tex2 + 0x60);
            *(u16 *)&p->u3 = *(u16 *)(tex2 + 0x64);
            *(u32 *)&q->r0 = *(u32 *)col;
            SetPolyFT4(q);
            *(u32 *)&p->r0 = *(u32 *)col;
            SetPolyFT4(p);
            AddPrim(gBodyOt + 8, p++);
            relyaw &= 0xFFF;
            if (relyaw > 0x1A8 && relyaw < 0xE58) {
                if (anim->overlayTex != 0) {
                    lo = relyaw - 0x258;
                    if (lo < 0x400) {
                        lo = 0x400;
                    }
                    t0 = (((gSinTable[lo & 0xFFF] >> 1) * 0x7D) >> 8) + 0x800;
                    lo = relyaw + 0x258;
                    if (lo > 0xC00) {
                        lo = 0xC00;
                    }
                    t1 = (((gSinTable[lo & 0xFFF] >> 1) * 0x7D) >> 8) + 0x800;
                    p->x0 = lerp12(q->x0, q->x1, t0);
                    p->y0 = lerp12(q->y0, q->y1, t0);
                    p->x1 = lerp12(q->x0, q->x1, t1);
                    p->y1 = lerp12(q->y0, q->y1, t1);
                    p->x2 = lerp12(q->x2, q->x3, t0);
                    p->y2 = lerp12(q->y2, q->y3, t0);
                    p->x3 = lerp12(q->x2, q->x3, t1);
                    p->y3 = lerp12(q->y2, q->y3, t1);
                    tex = (u8 *)gTexInfo + anim->overlayTex;
                    *(u32 *)&p->u0 = *(u32 *)tex;
                    *(u32 *)&p->u1 = *(u32 *)(tex + 0x14);
                    *(u16 *)&p->u2 = *(u16 *)(tex + 8);
                    *(u16 *)&p->u3 = *(u16 *)(tex + 0xC);
                    *(u32 *)&p->r0 = *(u32 *)col;
                    SetPolyFT4(p);
                    AddPrim(gBodyOt + 8, p++);
                }
            }
            AddPrim(gBodyOt + 8, q);
            break;
        case 4:
            RotTrans(bone->v[0], &a, &gGteFlag);
            RotTrans(bone->v[1], &b, &gGteFlag);
            dx = b.vx - a.vx;
            dy = b.vy - a.vy;
            len = SquareRoot0(dx * dx + dy * dy);
            if (len == 0) {
                break;
            }
            w = ((bone->width + ((gSinTable[wy] * bone->wobble) >> 12)) * scale + 0x8000) >> shift;
            if (w < 3) {
                w = 3;
            }
            if (a.vz == 0) {
                break;
            }
            ax = gProjDist * a.vx / a.vz + center.vx;
            ay = gProjDist * a.vy / a.vz + center.vy;
            if (b.vz == 0) {
                break;
            }
            bx = gProjDist * b.vx / b.vz + center.vx;
            by = gProjDist * b.vy / b.vz + center.vy;
            ex = dx * w / len;
            ey = dy * w / len;
            p->y0 = ay + ex;
            p->y1 = ay - ex;
            p->y3 = by - ex;
            p->y2 = by + ex;
            p->x0 = ax - ey;
            p->x1 = ax + ey;
            p->x3 = bx + ey;
            p->x2 = bx - ey;
            tex = (u8 *)gTexInfo + bone->tex + anim->legsTex;
            *(u32 *)&p->u0 = *(u32 *)tex;
            *(u32 *)&p->u1 = *(u32 *)(tex + 0x14);
            *(u16 *)&p->u2 = *(u16 *)(tex + 8);
            *(u16 *)&p->u3 = *(u16 *)(tex + 0xC);
            *(u32 *)&p->r0 = *(u32 *)col;
            setlen(p, 9);
            setcode(p, 0x2C);
            setaddr(p, getaddr((u32 *)gBodyOt + gOtz)), setaddr((u32 *)gBodyOt + gOtz, p);
            p++;
            break;
        case 5:
            RotTrans(bone->v[0], &a, &gGteFlag);
            RotTrans(bone->v[1], &b, &gGteFlag);
            dx = b.vx - a.vx;
            dy = b.vy - a.vy;
            len = SquareRoot0(dx * dx + dy * dy);
            if (len == 0) {
                break;
            }
            w = ((bone->width + ((gSinTable[wy] * bone->wobble) >> 12)) * scale + 0x8000) >> shift;
            if (w < 3) {
                w = 3;
            }
            if (a.vz == 0) {
                break;
            }
            ax = gProjDist * a.vx / a.vz + center.vx;
            ay = gProjDist * a.vy / a.vz + center.vy;
            if (b.vz == 0) {
                break;
            }
            bx = gProjDist * b.vx / b.vz + center.vx;
            by = gProjDist * b.vy / b.vz + center.vy;
            ex = dx * w / len;
            ey = dy * w / len;
            p->y0 = ay + ex;
            p->y1 = ay - ex;
            k = (ex * 0x1CB) >> 9;
            p->y3 = by - k;
            p->y2 = by + k;
            p->x0 = ax - ey;
            p->x1 = ax + ey;
            m = (ey * 0x1CB) >> 9;
            p->x3 = bx + m;
            p->x2 = bx - m;
            tex = (u8 *)gTexInfo + bone->tex + anim->legsTex;
            *(u32 *)&p->u0 = *(u32 *)tex;
            *(u32 *)&p->u1 = *(u32 *)(tex + 0x14);
            *(u16 *)&p->u2 = *(u16 *)(tex + 8);
            *(u16 *)&p->u3 = *(u16 *)(tex + 0xC);
            *(u32 *)&p->r0 = *(u32 *)col;
            SetPolyFT4(p);
            gOtz = b.vz;
            if ((u32)b.vz < headZ) {
                gOtz = 3;
            } else {
                gOtz = 4;
            }
            AddPrim((u32 *)gBodyOt + gOtz, p++);
            break;
        case 12: {
            s32 ox0, ox1, ox2, ox3;

            RotTrans(bone->v[0], vp, &gGteFlag);
            RotTrans(bone->v[1], &gHandPos1, &gGteFlag);
            dx = gHandPos1.vx - gElbowPos.vx;
            dy = gHandPos1.vy - gElbowPos.vy;
            len = SquareRoot0(dx * dx + dy * dy);
            if (len == 0) {
                break;
            }
            w = ((bone->width + ((gSinTable[wy] * bone->wobble) >> 12)) * scale + 0x8000) >> shift;
            if (w < 2) {
                w = 2;
            }
            if (gElbowPos.vz == 0) {
                break;
            }
            ax = gProjDist * gElbowPos.vx / gElbowPos.vz + center.vx;
            ay = gProjDist * gElbowPos.vy / gElbowPos.vz + center.vy;
            if (gHandPos1.vz == 0) {
                break;
            }
            ex = dx * w / len;
            ey = dy * w / len;
            RotTransPers(bone->v[1], (s32 *)&gTempPos, &gGteFlag, &gGteP);
            ox0 = ey - ex;
            p->x0 = ax + ox0;
            p->y0 = (ay - ex) - ey;
            ox1 = -ey - ex;
            p->x1 = ax + ox1;
            p->y1 = (ay + ex) - ey;
            ox2 = ey + ex;
            p->x2 = gTempPos.vx + ox2;
            p->y2 = ey + (gTempPos.vy - ex);
            ox3 = -ey + ex;
            p->x3 = gTempPos.vx + ox3;
            p->y3 = ey + (ex + gTempPos.vy);
            tex = (u8 *)gTexInfo + bone->tex + anim->shirtTex;
            *(u32 *)&p->u0 = *(u32 *)tex;
            *(u32 *)&p->u1 = *(u32 *)(tex + 0x14);
            *(u16 *)&p->u2 = *(u16 *)(tex + 8);
            *(u16 *)&p->u3 = *(u16 *)(tex + 0xC);
            *(u32 *)&p->r0 = *(u32 *)col;
            SetPolyFT4(p);
            if (gElbowPos.vz < gHandPos1.vz) {
                gOtz = gHandPos1.vz;
            } else {
                gOtz = gElbowPos.vz;
            }
            if ((u32)gOtz >= headZ2) {
                gOtz = 5;
            } else {
                gOtz = 1;
            }
            AddPrim((u32 *)gBodyOt + gOtz, p++);
            break;
        }
        case 13: {
            s32 ox0, ox1, ox2, ox3;

            RotTrans(bone->v[0], vp, &gGteFlag);
            RotTrans(bone->v[1], &gHandPos2, &gGteFlag);
            dx = gHandPos2.vx - gElbowPos.vx;
            dy = gHandPos2.vy - gElbowPos.vy;
            len = SquareRoot0(dx * dx + dy * dy);
            if (len == 0) {
                break;
            }
            w = ((bone->width + ((gSinTable[wy] * bone->wobble) >> 12)) * scale + 0x8000) >> shift;
            if (w < 2) {
                w = 2;
            }
            if (gElbowPos.vz == 0) {
                break;
            }
            ax = gProjDist * gElbowPos.vx / gElbowPos.vz + center.vx;
            ay = gProjDist * gElbowPos.vy / gElbowPos.vz + center.vy;
            if (gHandPos2.vz == 0) {
                break;
            }
            ex = dx * w / len;
            ey = dy * w / len;
            RotTransPers(bone->v[1], (s32 *)&gTempPos, &gGteFlag, &gGteP);
            ox0 = ey - ex;
            p->x0 = ax + ox0;
            p->y0 = (ay - ex) - ey;
            ox1 = -ey - ex;
            p->x1 = ax + ox1;
            p->y1 = (ay + ex) - ey;
            ox2 = ey + ex;
            p->x2 = gTempPos.vx + ox2;
            p->y2 = ey + (gTempPos.vy - ex);
            ox3 = -ey + ex;
            p->x3 = gTempPos.vx + ox3;
            p->y3 = ey + (ex + gTempPos.vy);
            tex = (u8 *)gTexInfo + bone->tex + anim->shirtTex;
            *(u32 *)&p->u0 = *(u32 *)tex;
            *(u32 *)&p->u1 = *(u32 *)(tex + 0x14);
            *(u16 *)&p->u2 = *(u16 *)(tex + 8);
            *(u16 *)&p->u3 = *(u16 *)(tex + 0xC);
            *(u32 *)&p->r0 = *(u32 *)col;
            SetPolyFT4(p);
            if (gElbowPos.vz < gHandPos2.vz) {
                gOtz = gHandPos2.vz;
            } else {
                gOtz = gElbowPos.vz;
            }
            if ((u32)gOtz >= headZ2) {
                gOtz = 5;
            } else {
                gOtz = 1;
            }
            AddPrim((u32 *)gBodyOt + gOtz, p++);
            break;
        }
        case 2:
            RotTrans(bone->v[0], &a, &gGteFlag);
            RotTrans(bone->v[1], &b, &gGteFlag);
            dx = b.vx - a.vx;
            dy = b.vy - a.vy;
            len = SquareRoot0(dx * dx + dy * dy);
            if (len == 0) {
                break;
            }
            w = (bone->width * scale + 0x8000) >> shift;
            if (w < 2) {
                w = 2;
            }
            if (a.vz == 0) {
                break;
            }
            ax = gProjDist * a.vx / a.vz + center.vx;
            ay = gProjDist * a.vy / a.vz + center.vy;
            if (b.vz == 0) {
                break;
            }
            bx = gProjDist * b.vx / b.vz + center.vx;
            by = gProjDist * b.vy / b.vz + center.vy;
            ex = dx * w / len;
            ey = dy * w / len;
            k = (ex * 3) >> 2;
            bx += k;
            p->x0 = (ax - ey) - ex;
            p->y0 = (ay + ex) - ey;
            p->x1 = ey + (ax - ex);
            p->y1 = (ay - ey) - ex;
            m = (ey * 3) >> 2;
            p->x3 = m + bx;
            by += m;
            p->y3 = by - k;
            p->x2 = bx - m;
            p->y2 = k + by;
            tex = (u8 *)gTexInfo + anim->shoesTex;
            *(u32 *)&p->u0 = *(u32 *)tex;
            *(u32 *)&p->u1 = *(u32 *)(tex + 0x14);
            *(u16 *)&p->u2 = *(u16 *)(tex + 8);
            *(u16 *)&p->u3 = *(u16 *)(tex + 0xC);
            *(u32 *)&p->r0 = *(u32 *)col;
            SetPolyFT4(p);
            AddPrim((u32 *)gBodyOt + gOtz, p++);
            break;
        case 0:
            RotTrans(bone->v[0], &a, &gGteFlag);
            RotTrans(bone->v[1], &b, &gGteFlag);
            a.vz = a.vy;
            b.vz = b.vy;
            h = (angleXZ32(&a, &b) & 0xFFF) + 0x200;
            lerpVec3(&gJoints[14].vx, &gJoints[20].vx, 0x800, &gTempPos.vx);
            RotTrans(&gTempPos, &b, &gGteFlag);
            headZ = b.vz;
            lerpVec3(&gJoints[13].vx, &gJoints[12].vx, 0x1130, &gTempPos.vx);
            RotTrans(&gTempPos, &b, &gGteFlag);
            headZ2 = b.vz + 0x20;
            if (b.vz == 0) {
                break;
            }
            bx = gProjDist * b.vx / b.vz + center.vx;
            by = gProjDist * b.vy / b.vz + center.vy;
            w = (bone->width * scale + 0x8000) >> shift;
            if (w < 2) {
                w = 2;
            }
            {
                s16 s = gSinTable[h & 0xFFF];
                s16 cc = gSinTable[(h + 0x400) & 0xFFF];
                s16 r = (scale * 0x6E) >> shift;
                bx -= ((s - cc) * r) >> 13;
                by += ((s + cc) * r) >> 13;
                k = (s * r) >> 12;
                p->x1 = bx - k;
                p->x2 = bx + k;
                p->y3 = by - k;
                p->y0 = by + k;
                m = (cc * r) >> 12;
                p->y1 = by + m;
                p->y2 = by - m;
                p->x3 = bx - m;
                p->x0 = bx + m;
            }
            tex = (u8 *)gTexInfo + headTex + anim->headTex;
            *(u32 *)&p->u0 = *(u32 *)tex;
            *(u32 *)&p->u1 = *(u32 *)(tex + 0x14);
            *(u16 *)&p->u2 = *(u16 *)(tex + 8);
            *(u16 *)&p->u3 = *(u16 *)(tex + 0xC);
            *(u32 *)&p->r0 = *(u32 *)col;
            SetPolyFT4(p);
            if (mirror != 0) {
                p->u0 ^= 0x1F;
                p->u1 ^= 0x1F;
                p->u2 ^= 0x1F;
                p->u3 ^= 0x1F;
            }
            AddPrim(gBodyOt + 4, p++);
            break;
        case 6: {
            s32 ox0, ox1, ox2, ox3;

            RotTrans(bone->v[0], &a, &gGteFlag);
            RotTrans(bone->v[1], &b, &gGteFlag);
            dx = b.vx - a.vx;
            dy = b.vy - a.vy;
            len = SquareRoot0(dx * dx + dy * dy);
            if (len == 0) {
                break;
            }
            w = ((bone->width + ((gSinTable[wy] * bone->wobble) >> 12)) * scale + 0x8000) >> shift;
            if (w < 2) {
                w = 2;
            }
            if (a.vz == 0) {
                break;
            }
            ax = gProjDist * a.vx / a.vz + center.vx;
            ay = gProjDist * a.vy / a.vz + center.vy;
            if (b.vz == 0) {
                break;
            }
            bx = center.vx + gProjDist * b.vx / b.vz;
            by = center.vy + gProjDist * b.vy / b.vz;
            ex = dx * w / len;
            ey = dy * w / len;
            ox0 = ey - ex;
            p->x0 = ax + ox0;
            p->y0 = (ay - ex) - ey;
            ox1 = -ey - ex;
            p->x1 = ax + ox1;
            p->y1 = (ay + ex) - ey;
            if (p->y0 < p->y1) {
                ys[n++] = p->y0;
            } else {
                ys[n++] = p->y1;
            }
            k = (ex * 0x177) >> 9;
            m = (ey * 0x177) >> 9;
            ox2 = m + k;
            p->x2 = bx + ox2;
            p->y2 = m + (by - k);
            ox3 = k - m;
            p->x3 = bx + ox3;
            p->y3 = m + (by + k);
            tex = (u8 *)gTexInfo + bone->tex + anim->shirtTex;
            *(u32 *)&p->u0 = *(u32 *)tex;
            *(u32 *)&p->u1 = *(u32 *)(tex + 0x14);
            *(u16 *)&p->u2 = *(u16 *)(tex + 8);
            *(u16 *)&p->u3 = *(u16 *)(tex + 0xC);
            *(u32 *)&p->r0 = *(u32 *)col;
            SetPolyFT4(p);
            gOtz = (s16)averageDepth(a.vz, b.vz);
            if (a.vz < b.vz) {
                gOtz = b.vz;
            } else {
                gOtz = a.vz;
            }
            if ((u32)gOtz >= headZ2) {
                gOtz = 5;
            } else {
                gOtz = 1;
            }
            AddPrim((u32 *)gBodyOt + gOtz, p++);
            break;
        }
        case 9:
            RotTrans(bone->v[0], &a, &gGteFlag);
            RotTrans(bone->v[1], &b, &gGteFlag);
            dx = b.vx - a.vx;
            dy = b.vy - a.vy;
            len = SquareRoot0(dx * dx + dy * dy);
            if (len == 0) {
                break;
            }
            w = ((bone->width + ((gSinTable[wy] * bone->wobble) >> 12)) * scale + 0x8000) >> shift;
            if (w < 3) {
                w = 3;
            }
            if (a.vz == 0) {
                break;
            }
            ax = gProjDist * a.vx / a.vz + center.vx;
            ay = gProjDist * a.vy / a.vz + center.vy;
            if (b.vz == 0) {
                break;
            }
            bx = gProjDist * b.vx / b.vz + center.vx;
            by = gProjDist * b.vy / b.vz + center.vy;
            ex = dx * w / len;
            ey = dy * w / len;
            p->y0 = ay + ex;
            p->y1 = ay - ex;
            k = (ex * 0x465) >> 9;
            p->y3 = by - k;
            p->y2 = by + k;
            p->x0 = ax - ey;
            p->x1 = ax + ey;
            m = (ey * 0x465) >> 9;
            p->x3 = bx + m;
            p->x2 = bx - m;
            tex = (u8 *)gTexInfo + bone->tex + anim->legsTex;
            *(u32 *)&p->u0 = *(u32 *)tex;
            *(u32 *)&p->u1 = *(u32 *)(tex + 0x14);
            *(u16 *)&p->u2 = *(u16 *)(tex + 8);
            *(u16 *)&p->u3 = *(u16 *)(tex + 0xC);
            *(u32 *)&p->r0 = *(u32 *)col;
            SetPolyFT4(p);
            gOtz = a.vz;
            if ((u32)a.vz < headZ) {
                gOtz = 3;
            } else {
                gOtz = 4;
            }
            AddPrim((u32 *)gBodyOt + gOtz, p++);
            break;
        case 10:
            RotTrans(bone->v[0], &a, &gGteFlag);
            RotTrans(bone->v[1], &b, &gGteFlag);
            dx = b.vx - a.vx;
            dy = b.vy - a.vy;
            len = SquareRoot0(dx * dx + dy * dy);
            if (len == 0) {
                break;
            }
            w = ((bone->width + ((gSinTable[wy] * bone->wobble) >> 12)) * scale + 0x8000) >> shift;
            if (w < 3) {
                w = 3;
            }
            if (a.vz == 0) {
                break;
            }
            ax = gProjDist * a.vx / a.vz + center.vx;
            ay = gProjDist * a.vy / a.vz + center.vy;
            if (b.vz == 0) {
                break;
            }
            bx = gProjDist * b.vx / b.vz + center.vx;
            by = gProjDist * b.vy / b.vz + center.vy;
            ex = dx * w / len;
            ey = dy * w / len;
            p->y0 = ay + ex;
            p->y1 = ay - ex;
            k = (ex * 0x177) >> 8;
            p->y3 = by - k;
            p->y2 = by + k;
            p->x0 = ax - ey;
            p->x1 = ax + ey;
            m = (ey * 0x177) >> 8;
            p->x3 = bx + m;
            p->x2 = bx - m;
            tex = (u8 *)gTexInfo + anim->legsTex;
            *(u32 *)&p->u0 = *(u32 *)(tex + 0x2C);
            *(u32 *)&p->u1 = *(u32 *)(tex + 0x40);
            *(u16 *)&p->u2 = *(u16 *)(tex + 0x34);
            *(u16 *)&p->u3 = *(u16 *)(tex + 0x38);
            *(u32 *)&p->r0 = *(u32 *)col;
            SetPolyFT4(p);
            gOtz = a.vz;
            if ((u32)a.vz < headZ) {
                gOtz = 3;
            } else {
                gOtz = 4;
            }
            AddPrim((u32 *)gBodyOt + gOtz, p++);
            break;
        }
    }
    if (shadow != 0) {
        for (bone = (Bone *)gShadowBones; bone->v[0] != (SVECTOR *)-1; bone++) {
            s32 ox0, ox1, ox2, ox3;

            h = shadow + bone->v[0]->vy;
            gTempPos.vx = bone->v[0]->vx + ((h * sn) >> 12);
            sh = gNextPrim;
            gTempPos.vz = bone->v[0]->vz + ((h * cs) >> 12);
            gTempPos.vy = -shadow;
            RotTrans(&gTempPos, &a, &gGteFlag);
            h = shadow + bone->v[1]->vy;
            gTempPos.vx = bone->v[1]->vx + ((h * sn) >> 12);
            gTempPos.vz = bone->v[1]->vz + ((h * cs) >> 12);
            RotTrans(&gTempPos, &b, &gGteFlag);
            dx = b.vx - a.vx;
            dy = b.vy - a.vy;
            len = SquareRoot0(dx * dx + dy * dy);
            if (len == 0) {
                break;
            }
            w = (bone->width * scale + 0x80) >> 16;
            if (a.vz == 0) {
                break;
            }
            ax = gProjDist * a.vx / a.vz + center.vx;
            ay = gProjDist * a.vy / a.vz + center.vy;
            if (b.vz == 0) {
                break;
            }
            bx = gProjDist * b.vx / b.vz + center.vx;
            by = gProjDist * b.vy / b.vz + center.vy;
            ex = dx * w / len;
            ey = dy * w / len;
            ox0 = ey - ex;
            sh->x0 = ax + ox0;
            sh->y0 = (ay - ex) - ey;
            ox1 = -ey - ex;
            sh->x1 = ax + ox1;
            sh->y1 = (ay + ex) - ey;
            ox2 = ey + ex;
            sh->x2 = bx + ox2;
            sh->y2 = ey + (by - ex);
            ox3 = -ey + ex;
            sh->x3 = bx + ox3;
            sh->y3 = ey + (by + ex);
            *(u32 *)&sh->u0 = *(u32 *)((u8 *)gTexInfo + 0xC08);
            *(u32 *)&sh->u1 = *(u32 *)((u8 *)gTexInfo + 0xC18);
            *(u16 *)&sh->u2 = *(u16 *)((u8 *)gTexInfo + 0xC10);
            *(u16 *)&sh->u3 = *(u16 *)((u8 *)gTexInfo + 0xC14);
            *(u32 *)&sh->r0 = *(u32 *)&shcol;
            SetPolyFT4(sh);
            SetSemiTrans(sh, 1);
            a.vz = (a.vz >> 3) - 20;
            if (a.vz > 8) {
                ot = gCurOt + a.vz;
                if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                    AddPrim(ot, sh++);
                }
            }
            gNextPrim = sh;
        }
    }
    gNextShadedFT4 = (PackedFT4 *)p;
    gOtz = depth - 30;
    return ret;
}

INCLUDE_SDATA("asm/dh1/nonmatchings/gfx/model", gHeadFrames);

INCLUDE_SDATA("asm/dh1/nonmatchings/gfx/model", gHeadMirror);

INCLUDE_SDATA("asm/dh1/nonmatchings/gfx/model", gShadowColor);

s32 angleXZ(SVECTOR *a, SVECTOR *b) {
    s32 dx = a->vx - b->vx;
    s32 adx = ABS(dx);
    s32 dz = a->vz - b->vz;
    s32 adz = ABS(dz);
    s32 dist;
    s32 s;
    s32 c;
    s32 ang;

    dist = (SquareRoot0((adx * adx + adz * adz) >> 4) + 2) << 2;
    if (dist < 2) {
        return -1;
    }
    s = (adx << 10) / dist;
    c = (adz << 10) / dist;
    if (c >= 0x400) {
        c = 0x3FF;
    }
    if (s >= 0x2D5) {
        ang = 0x400 - gAsinTable[c];
    } else {
        ang = gAsinTable[s];
    }
    if (dz < 0) {
        ang = 0x800 - ang;
    }
    if (dx < 0) {
        ang = 0x1000 - ang;
    }
    return (s16)(0x1000 - ang);
}

s16 angleXZ32(VECTOR *a, VECTOR *b) {
    s32 dx = a->vx - b->vx;
    s32 adx = ABS(dx);
    s32 dz = a->vz - b->vz;
    s32 adz = ABS(dz);
    s32 dist;
    s32 s;
    s32 c;
    s32 ang;

    if (adx > 0x8000 || adz > 0x8000) {
        adx >>= 8;
        adz >>= 8;
    }
    dist = (SquareRoot0((adx * adx + adz * adz) >> 4) + 2) << 2;
    if (dist < 2) {
        return -1;
    }
    s = (adx << 10) / dist;
    c = (adz << 10) / dist;
    if (s >= 0x400) {
        s = 0x3FF;
    }
    if (c >= 0x400) {
        c = 0x3FF;
    }
    if (s >= 0x2D5) {
        ang = 0x400 - gAsinTable[c];
    } else {
        ang = gAsinTable[s];
    }
    if (dz < 0) {
        ang = 0x800 - ang;
    }
    if (dx < 0) {
        ang = 0x1000 - ang;
    }
    return (s16)(0x1000 - ang);
}

void lookAtAngles(SVECTOR *from, SVECTOR *to, SVECTOR *out) {
    SVECTOR d;

    out->vy = -angleXZ(from, to);
    d.vz = distanceXZ(from, to);
    d.vx = to->vy - from->vy;
    out->vx = angleXZ(&gZeroVec, &d) - 0x800;
    out->vz = 0;
}

s32 distanceXZ32(VECTOR *a, VECTOR *b) {
    s32 dx = a->vx - b->vx;
    s32 dz;
    s32 sum;

    dx = (dx < 0) ? -dx : dx;
    sum = dx * dx;
    dz = a->vz - b->vz;
    dz = (dz < 0) ? -dz : dz;
    return SquareRoot0(sum + dz * dz);
}

extern VECTOR gZeroVec32;

void lookAtAngles32(VECTOR *from, VECTOR *to, SVECTOR *angle) {
    VECTOR d;

    angle->vy = -angleXZ32(from, to);
    d.vz = distanceXZ32(from, to);
    d.vx = to->vy - from->vy;
    angle->vx = angleXZ32(&gZeroVec32, &d) - 0x800;
    angle->vz = 0;
}

void drawFlashFace(Face *f) {
    PackedFT4 *prim = gNextPrim;
    u16 *tex;
    u32 *ot;

    gOtz = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &gGteP, &gGteFlag);
    gOtz = gteMaxSz4();
    if (gOtz < 0x9FF) {
        tex = (u16 *)((u8 *)gTexInfo + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 10);
        prim->uv2 = tex[4];
        prim->uv3 = tex[6];
        prim->clut = tex[f->clut + 14];
        setlen(prim, 9);
        setcode(prim, 0x2F);
        ot = gCurOt + gOtz;
        if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
            AddPrim(ot, prim);
        }
        prim++;
        gNextPrim = prim;
    }
}

s16 drawHeldWeapon(s16 idx, s16 mode) {
    SVECTOR unused;
    SVECTOR rot;
    s16 models[7] = { 0, 0x43, 0x47, 0x46, 0x49, 0x48, 0x45 };
    ModelFace *f;

    if (idx <= 0) {
        return 0;
    }
    switch (idx) {
    case 1:
    case 3:
        lookAtAngles32(&gHandPos2, &gElbowPos, &rot);
        break;
    case 2:
    case 4:
    case 5:
    case 6:
        lookAtAngles32(&gHandPos1, &gHandPos2, &rot);
        break;
    }
    rot.vy += gCameraRot.vy;
    rotMatrixYZX(&rot, &gTempMatrix);
    MulMatrix2(&gViewMatrix, &gTempMatrix);
    SetRotMatrix(&gTempMatrix);
    TransMatrix(&gTempMatrix, &gHandPos2);
    SetTransMatrix(&gTempMatrix);
    f = ((Model *)gModels[models[idx]])->faces;
    do {
        gFarFaceFuncs[f->flags & 0x1F](f);
    } while (!((f++)->flags & 0x80));
    if (mode != 0) {
        f = ((Model *)gMuzzleFlashModels[idx])->faces;
        mode = 0;
        do {
            drawFlashFace((Face *)f);
        } while (!((f++)->flags & 0x80));
    }
    return mode;
}

INCLUDE_DATA("asm/dh1/nonmatchings/gfx/model", gZeroVec32);

INCLUDE_DATA("asm/dh1/nonmatchings/gfx/model", gRayWidths);

INCLUDE_DATA("asm/dh1/nonmatchings/gfx/model", gActions);

INCLUDE_DATA("asm/dh1/nonmatchings/gfx/model", gActionTurnRight);

INCLUDE_DATA("asm/dh1/nonmatchings/gfx/model", gBlastInnerCell);

INCLUDE_DATA("asm/dh1/nonmatchings/gfx/model", gAimSlots);

INCLUDE_DATA("asm/dh1/nonmatchings/gfx/model", gAimSlotY);

INCLUDE_DATA("asm/dh1/nonmatchings/gfx/model", gStandAnims);

INCLUDE_DATA("asm/dh1/nonmatchings/gfx/model", gWalkAnims);

INCLUDE_DATA("asm/dh1/nonmatchings/gfx/model", gRunAnims);

INCLUDE_DATA("asm/dh1/nonmatchings/gfx/model", gAimAnims);

INCLUDE_DATA("asm/dh1/nonmatchings/gfx/model", gStepAnims);

INCLUDE_DATA("asm/dh1/nonmatchings/gfx/model", gFaceModes);

INCLUDE_DATA("asm/dh1/nonmatchings/gfx/model", gGridSteps);

INCLUDE_DATA("asm/dh1/nonmatchings/gfx/model", D_8007C734);

INCLUDE_DATA("asm/dh1/nonmatchings/gfx/model", gGridStepIndex);

INCLUDE_DATA("asm/dh1/nonmatchings/gfx/model", gBonesType2);

INCLUDE_DATA("asm/dh1/nonmatchings/gfx/model", gShadowBones);

INCLUDE_DATA("asm/dh1/nonmatchings/gfx/model", gBones);

INCLUDE_DATA("asm/dh1/nonmatchings/gfx/model", gBonesType4);

INCLUDE_DATA("asm/dh1/nonmatchings/gfx/model", gRadarColors);

INCLUDE_DATA("asm/dh1/nonmatchings/gfx/model", gFarFaceFuncs);

INCLUDE_DATA("asm/dh1/nonmatchings/gfx/model", gFarFaceFunc6);

INCLUDE_DATA("asm/dh1/nonmatchings/gfx/model", D_80080000);

INCLUDE_DATA("asm/dh1/nonmatchings/gfx/model", gNearFaceFuncs);

INCLUDE_DATA("asm/dh1/nonmatchings/gfx/model", gObjectInitFuncs);

INCLUDE_DATA("asm/dh1/nonmatchings/gfx/model", gSemiFaceFuncs);

INCLUDE_DATA("asm/dh1/nonmatchings/gfx/model", gDefaultControls);

INCLUDE_DATA("asm/dh1/nonmatchings/gfx/model", gObjectUpdateFuncs);

INCLUDE_DATA("asm/dh1/nonmatchings/gfx/model", gPanelShapes);

INCLUDE_DATA("asm/dh1/nonmatchings/gfx/model", D_80080420);

INCLUDE_DATA("asm/dh1/nonmatchings/gfx/model", D_80080424);

INCLUDE_DATA("asm/dh1/nonmatchings/gfx/model", gPanelShapes2);

INCLUDE_DATA("asm/dh1/nonmatchings/gfx/model", D_800804C0);

INCLUDE_DATA("asm/dh1/nonmatchings/gfx/model", D_800804C4);

INCLUDE_DATA("asm/dh1/nonmatchings/gfx/model", gPanelTextures);

INCLUDE_DATA("asm/dh1/nonmatchings/gfx/model", gPanelHeights);
