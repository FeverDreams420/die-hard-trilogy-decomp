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

extern s16 D_8007C3CC[];
extern u16 D_8007C6F0[];
extern s16 D_8007F528[][32];
extern u8 D_8007F9A8[];
extern u8 D_8007FB14[];
extern u8 D_8007FC48[];
extern u8 D_8007FDB4[];
extern u8 D_800A2A6C[];
extern u8 D_800A2A74[];
extern s16 D_800A2FC6;
extern s16 D_800A3214;
extern s16 D_800A342C;
extern SVECTOR D_800A354C;
extern u8 D_801FB888[];
extern SVECTOR D_801FBFC8[];

INCLUDE_SDATA("asm/dh1/nonmatchings/gfx/model", D_800A2A10);

INCLUDE_SDATA("asm/dh1/nonmatchings/gfx/model", D_800A2A18);

INCLUDE_SDATA("asm/dh1/nonmatchings/gfx/model", D_800A2A1C);

INCLUDE_SDATA("asm/dh1/nonmatchings/gfx/model", D_800A2A20);

INCLUDE_SDATA("asm/dh1/nonmatchings/gfx/model", D_800A2A24);

INCLUDE_SDATA("asm/dh1/nonmatchings/gfx/model", D_800A2A30);

INCLUDE_SDATA("asm/dh1/nonmatchings/gfx/model", D_800A2A34);

INCLUDE_SDATA("asm/dh1/nonmatchings/gfx/model", D_800A2A38);

INCLUDE_SDATA("asm/dh1/nonmatchings/gfx/model", D_800A2A3C);

INCLUDE_SDATA("asm/dh1/nonmatchings/gfx/model", D_800A2A40);

INCLUDE_SDATA("asm/dh1/nonmatchings/gfx/model", D_800A2A44);

INCLUDE_SDATA("asm/dh1/nonmatchings/gfx/model", D_800A2A48);

INCLUDE_SDATA("asm/dh1/nonmatchings/gfx/model", D_800A2A4C);

INCLUDE_SDATA("asm/dh1/nonmatchings/gfx/model", D_800A2A50);

INCLUDE_SDATA("asm/dh1/nonmatchings/gfx/model", D_800A2A54);

INCLUDE_SDATA("asm/dh1/nonmatchings/gfx/model", D_800A2A58);

INCLUDE_SDATA("asm/dh1/nonmatchings/gfx/model", D_800A2A5C);

INCLUDE_SDATA("asm/dh1/nonmatchings/gfx/model", D_800A2A60);

INCLUDE_SDATA("asm/dh1/nonmatchings/gfx/model", D_800A2A64);

INCLUDE_SDATA("asm/dh1/nonmatchings/gfx/model", D_800A2A68);
extern MATRIX *func_80023660(SVECTOR *r, MATRIX *m);

void func_800223C8(MATRIX *m, s16 scale) {
    m->m[2][0] = (m->m[2][0] * scale) >> 12;
    m->m[2][1] = (m->m[2][1] * scale) >> 12;
    m->m[2][2] = (m->m[2][2] * scale) >> 12;
}

s32 func_80022424(void) {
    return 0;
}

s32 func_8002242C(u32 *buf, char *name) {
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

void *func_80022600(void *p) {
    u32 v = (u32)p;
    v += 3;
    v &= ~3;
    return (void *)v;
}

typedef struct {
    s16 ang;
    s16 dx;
    s16 dz;
} Unk80022610_Step;

typedef struct {
    Unk80032344_Face *faces;
    s16 mode;
} Unk80022610_List;
extern Unk80022610_List D_801C0B84[];
extern Unk80022610_Step D_8007C730[];

void func_80022610(void) {
    GridCell *cell;
    Unk80032344_Face *f;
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

    D_800A2F3C = 0;
    D_800A2A22 = 0x480;
    ang = -D_800A2FC6;
    cx = D_800A79F0.x + (gCameraPos.vx >> 9);
    cz = D_800A79F0.z + (gCameraPos.vz >> 9);
    SetRotMatrix(&D_801C0B64);
    n = 0;
    SetTransMatrix(&D_801C0B64);
    if (cx < D_800A79F0.w && cz < D_800A79F0.h) {
        cell = D_800A79F0.cells + D_800A79F0.w * cz + cx;
        cell->unk8 = 0;
        if (D_801C1EE2 != 0 && cell->unk4 != NULL) {
            cell->unk4(cx, cz, cell);
        }
        if (cell->faces != NULL) {
            D_801C0B84[n].faces = cell->faces;
            D_801C0B84[n].mode = 1;
            n++;
        }
    }
    for (ray = 0; ray < 17; ray++) {
        far = ray >= 8;
        hi = (ang & 0xFFF) + D_8007C3CC[ray];
        lo = (ang & 0xFFF) - D_8007C3CC[ray];
        if (lo < 0) {
            lo += 0x1000;
            hi += 0x1000;
        }
        k = D_8007F528[ray][lo / 128];
        while (D_8007C730[k].ang < lo) {
            k++;
        }
        D_800A342C = 0;
        j = k - 1;
        if (j < D_8007F528[ray][0]) {
            j = D_8007F528[ray][31];
        }
        x = cx + D_8007C730[j].dx;
        z = cz + D_8007C730[j].dz;
        if (x < D_800A79F0.w && z < D_800A79F0.h) {
            cell = D_800A79F0.cells + D_800A79F0.w * z + x;
            cell->unk8 = far;
            if (D_801C1EE2 != 0 && cell->unk4 != NULL) {
                cell->unk4(x, z, cell);
            }
        }
        while (D_8007C730[k].ang <= hi) {
            x = cx + D_8007C730[k].dx;
            z = cz + D_8007C730[k++].dz;
            if (x < D_800A79F0.w && z < D_800A79F0.h) {
                cell = D_800A79F0.cells + D_800A79F0.w * z + x;
                cell->unk8 = far;
                if (D_801C1EE2 != 0 && cell->unk4 != NULL) {
                    cell->unk4(x, z, cell);
                }
                if (cell->faces != NULL && ray != 16) {
                    D_801C0B84[n].faces = cell->faces;
                    if (ray < 8) {
                        D_801C0B84[n].mode = 1;
                    } else {
                        D_801C0B84[n].mode = 0;
                    }
                    n++;
                }
            }
        }
        x = cx + D_8007C730[k].dx;
        z = cz + D_8007C730[k].dz;
        if (x < D_800A79F0.w && z < D_800A79F0.h) {
            cell = D_800A79F0.cells + D_800A79F0.w * z + x;
            cell->unk8 = far;
            if (D_801C1EE2 != 0 && cell->unk4 != NULL) {
                cell->unk4(x, z, cell);
            }
        }
    }
    while (n-- != 0) {
        f = D_801C0B84[n].faces;
        switch (D_801C0B84[n].mode) {
        case 0:
            do {
                D_8007FF9C[f->flags & 0x1F](f);
                D_800A3214++;
            } while (!((f++)->flags & 0x80));
            break;
        case 1:
            do {
                D_8008001C[f->flags & 0x1F](f);
                D_800A3214++;
            } while (!((f++)->flags & 0x80));
            break;
        }
    }
}

extern void *D_800A3154;

void func_80022D60(Unk80022D60_Face *f) {
    Unk80022D60_FT3 *ft;
    Unk8002CE64_Prim *p;
    u16 *tex;
    u32 *ot;
    u16 t;
    s16 c;

    if ((s32)gNextPrim > D_800AA8EC[gFrameIndex].end - 400) {
        return;
    }
    t = D_8007C6F0[*(u16 *)&f->type & 0x1F];
    if (t & 0x100) {
        return;
    }
    if (t & 2) {
        ft = gNextPrim;
        if (t & 1) {
            D_800A326C = RotTransPers3(f->v[2], f->v[1], f->v[0], &ft->xy0, &ft->xy1, &ft->xy2, &D_800A2EFC, &D_800A3394);
        } else if (RotNclip3(f->v[2], f->v[1], f->v[0], &ft->xy0, &ft->xy1, &ft->xy2, &D_800A2EFC, &D_800A326C, &D_800A3394) <= 0) {
            return;
        }
        D_800A326C = gteMaxSz3();
        if (D_800A3224 != 0 && D_800A326C < 8) {
            return;
        }
        if (D_800A326C > D_800A2A22) {
            c = (0x100 - (D_800A326C - D_800A2A22)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            tex = (u16 *)((u8 *)D_800A3154 + f->tex);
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
            ot = gCurOt + D_800A326C;
            if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                AddPrim(ot, ft);
            }
            ft++;
            gNextPrim = ft;
        }
    } else {
        p = gNextPrim;
        if (!(t & 4)) {
            p = D_800A30A4;
        }
        if (t & 1) {
            D_800A326C = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &p->xy0, &p->xy1, &p->xy3, &p->xy2, &D_800A2EFC, &D_800A3394);
        } else if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &p->xy0, &p->xy1, &p->xy3, &p->xy2, &D_800A2EFC, &D_800A326C, &D_800A3394) <= 0) {
            return;
        }
        D_800A326C = gteMaxSz4();
        if (D_800A326C > D_800A2A22) {
            c = (0x100 - (D_800A326C - D_800A2A22)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            tex = (u16 *)((u8 *)D_800A3154 + f->tex);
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
            ot = gCurOt + D_800A326C;
            if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                AddPrim(ot, p);
            }
            if (t & 4) {
                p++;
                gNextPrim = p;
            } else {
                D_800A30A4++;
            }
        }
    }
}

extern int lerp12(s32 a, s32 b, s32 t);

void func_80023270(unsigned short *src, s16 t, u8 r, u8 g, u8 b, s32 unused) {
    unsigned short *dst;
    u8 col[3];
    unsigned short i;
    int semi;
    unsigned short stp;

    SetFarColor(r, g, b);
    dst = D_801FC0D8;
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

void func_80023400(unsigned short *src) {
    unsigned short *dst = D_801FC0D8;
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

MATRIX *func_80023450(SVECTOR *r, MATRIX *m) {
    s16 cx, sx, cy, sy, cz, sz;
    s16 cxsy, sxsy;

    cx = D_800854C0[(-(u16)r->vx + 0x400) & 0xFFF];
    sy = D_800854C0[-(u16)r->vy & 0xFFF];
    sx = D_800854C0[-(u16)r->vx & 0xFFF];
    cxsy = (cx * sy) >> 12;
    sxsy = (sx * sy) >> 12;
    cy = D_800854C0[(-(u16)r->vy + 0x400) & 0xFFF];
    cz = D_800854C0[(-(u16)r->vz + 0x400) & 0xFFF];
    sz = D_800854C0[-(u16)r->vz & 0xFFF];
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

MATRIX *func_80023660(SVECTOR *r, MATRIX *m) {
    s16 cx, sx, cy, sy, cz, sz;
    u16 ax, ay, az;
    s32 cxsy, cxcy, sxsy, sxcy;

    ax = r->vx;
    ay = r->vy;
    cx = D_800854C0[(ax + 0x400) & 0xFFF];
    sy = D_800854C0[ay & 0xFFF];
    cxsy = cx * sy;
    cy = D_800854C0[(ay + 0x400) & 0xFFF];
    cxcy = cx * cy;
    sx = D_800854C0[ax & 0xFFF];
    sxsy = sx * sy;
    sxcy = sx * cy;
    az = r->vz;
    cz = D_800854C0[(az + 0x400) & 0xFFF];
    sz = D_800854C0[az & 0xFFF];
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

MATRIX *func_8002384C(SVECTOR *rot, MATRIX *m) {
    u16 ax, ay, az;
    s16 cx, sx, cy, sy, cz, sz;
    s32 sxsy, sxcy;

    ax = rot->vx;
    ay = rot->vy;
    sx = D_800854C0[ax & 0xFFF];
    sy = D_800854C0[ay & 0xFFF];
    sxsy = sx * sy;
    cy = D_800854C0[(ay + 0x400) & 0xFFF];
    sxcy = sx * cy;
    az = rot->vz;
    cz = D_800854C0[(az + 0x400) & 0xFFF];
    sz = D_800854C0[az & 0xFFF];
    cx = D_800854C0[(ax + 0x400) & 0xFFF];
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

MATRIX *func_80023A64(SVECTOR *rot, MATRIX *m) {
    u16 ax, ay, az;
    s16 cx, sx, cy, sy, cz, sz;
    s32 sxsy, sxcy;

    ax = rot->vx;
    ay = rot->vy;
    sx = D_800854C0[ax & 0xFFF];
    sy = D_800854C0[ay & 0xFFF];
    sxsy = sx * sy;
    cy = D_800854C0[(ay + 0x400) & 0xFFF];
    sxcy = sx * cy;
    az = rot->vz;
    cz = D_800854C0[(az + 0x400) & 0xFFF];
    sz = D_800854C0[az & 0xFFF];
    cx = D_800854C0[(ax + 0x400) & 0xFFF];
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

MATRIX *func_80023C7C(SVECTOR *r, MATRIX *m) {
    s16 cx, sx, sy, sz;
    s32 cy, cz;
    u16 ax, ay, az;
    s32 cxsy, sxsy;

    ax = r->vx;
    ay = r->vy;
    cx = D_800854C0[(ax + 0x400) & 0xFFF];
    sy = D_800854C0[ay & 0xFFF];
    cxsy = cx * sy;
    sx = D_800854C0[ax & 0xFFF];
    sxsy = sx * sy;
    az = r->vz;
    cy = D_800854C0[(ay + 0x400) & 0xFFF];
    cz = D_800854C0[(az + 0x400) & 0xFFF];
    sz = D_800854C0[az & 0xFFF];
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

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Unk80023E80;

s16 func_80023E80(void *obj, s32 *a, s32 *b) {
    Unk80023E80 *p = obj;
    s16 *out = (s16 *)a;
    s16 *side = (s16 *)b;
    s16 cx = (p->x >> 8) + D_800A79F2 * 2;
    s16 cz = (p->z >> 8) + D_800A79F4 * 2;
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
    c = &D_800A2F5C[(cx + D_800A79FE * cz) * 5];
    h0 = c[0];
    h1 = c[1];
    h2 = c[2];
    h3 = c[3];
    alt = 0;
    res = -1;
    *side = -1;
    if (h0 < 0) {
        fx = p->x & 0xFF;
        fz = p->z & 0xFF;
        alt = h2;
        inv = ~h0;
        *side = 0;
        res = inv;
        if (0xFF - fz < fx) {
            res = alt;
        }
    }
    if (h1 < 0) {
        fx = p->x & 0xFF;
        fz = p->z & 0xFF;
        alt = h3;
        inv = ~h1;
        *side = 1;
        res = inv;
        if (fx < fz) {
            res = alt;
        }
    }
    if (h2 < 0) {
        fx = p->x & 0xFF;
        fz = p->z & 0xFF;
        alt = h0;
        inv = ~h2;
        *side = 2;
        res = inv;
        if (fx < 0xFF - fz) {
            res = alt;
        }
    }
    if (h3 < 0) {
        fx = p->x & 0xFF;
        fz = p->z & 0xFF;
        alt = h1;
        inv = ~h3;
        *side = 3;
        res = inv;
        if (fz < fx) {
            res = alt;
        }
    }
    if (res == -1) {
        top = ((0x100 - (p->x & 0xFF)) * h0 + (p->x & 0xFF) * h1) >> 8;
        bot = ((0x100 - (p->x & 0xFF)) * h3 + (p->x & 0xFF) * h2) >> 8;
        res = ((0x100 - (p->z & 0xFF)) * top + (p->z & 0xFF) * bot) >> 8;
        *out = res;
        if ((c[4] & 0x800) && p->y < res - 0x200) {
            res -= (c[4] & 0x700) + 0x500;
            if (p->y < res - 0x80) {
                return 0;
            }
        }
    } else {
        *out = alt;
        if ((c[4] & 0x800) && p->y < res - 0x200) {
            if (res == alt) {
                v = alt - ((c[4] & 0x700) + 0x500);
                if (p->y < v - 0x80) {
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
    SVECTOR v[27];
} Unk80024240_Frame;

typedef struct {
    s32 unk0;
    u32 count;
    u8 pad8[0x10];
    Unk80024240_Frame frames[1];
} Unk80024240;

void func_80024240(s16 idx) {
    Unk80024240 *anim = (Unk80024240 *)D_800A353C[idx].p;
    Unk80024240_Frame *f;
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
    v = &D_800A3544;
    v->vx = dx;
    v->vz = dz;
    D_800A354C.vx = 0;
    D_800A354C.vz = 0;
    D_800A34B4.vy = a = 0x400 - angleXZ(v, &D_800A354C);
    D_800A34B4.vx = 0;
    D_800A34B4.vz = 0;
    switch (idx) {
    case 12:
        D_800A34B4.vy = a + 0x200;
        break;
    case 13:
        D_800A34B4.vy = a + 0x200;
        break;
    case 10:
        D_800A34B4.vy = a + 0x96;
        break;
    case 46:
        D_800A34B4.vy = a + 0x800;
        break;
    }
    func_80023C7C(&D_800A34B4, &D_801FB868);
    n = anim->count;
    while (n--) {
        f = &anim->frames[n];
        anim->frames[n].v[26].vx = 0;
        j = 25;
        do {
            ApplyMatrix(&D_801FB868, &f->v[j], &D_801F74C0);
            f->v[j].vx = (u32)(D_801F74C0.vx * 3) >> 1;
            f->v[j].vy = (u32)(D_801F74C0.vy * 3) >> 1;
            f->v[j].vz = (u32)(D_801F74C0.vz * 3) >> 1;
        } while (j--);
        anim->frames[n].v[26].vy = angleXZ(&f->v[4], &f->v[8]) + 0x400;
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
        anim->frames[n].v[26].vz = acc;
    }
}

typedef struct {
    s16 v[27][4];
} Unk800245B8_Frame;

typedef struct {
    s32 unk0;
    u16 count;
    u8 pad6[0x12];
    Unk800245B8_Frame frames[1];
} Unk800245B8;

void func_800245B8(s16 idx) {
    Unk800245B8 *anim = (Unk800245B8 *)D_800A353C[idx].p;
    Unk800245B8_Frame *f;
    s16 tmp[4];
    s16 n = anim->count;

    while (n--) {
        f = &anim->frames[n];
        lerpVec3(f->v[4], f->v[5], 0x800, tmp);
        lerpVec3(f->v[4], tmp, 0x100, f->v[4]);
        lerpVec3(f->v[5], tmp, 0x400, f->v[5]);
        lerpVec3(f->v[6], f->v[7], 0x800, tmp);
        lerpVec3(f->v[6], tmp, 0x400, f->v[6]);
        lerpVec3(f->v[7], tmp, 0x400, f->v[7]);
        lerpVec3(f->v[8], f->v[9], 0x800, tmp);
        lerpVec3(f->v[8], tmp, 0x100, f->v[8]);
        lerpVec3(f->v[9], tmp, 0x400, f->v[9]);
        lerpVec3(f->v[10], f->v[11], 0x800, tmp);
        lerpVec3(f->v[10], tmp, 0x400, f->v[10]);
        lerpVec3(f->v[11], tmp, 0x400, f->v[11]);
        lerpVec3(f->v[4], f->v[8], 0x800, tmp);
        lerpVec3(f->v[4], tmp, -0x7D0, f->v[4]);
        lerpVec3(f->v[8], tmp, -0x7D0, f->v[8]);
        lerpVec3(f->v[14], f->v[15], -0x200, f->v[14]);
        lerpVec3(f->v[20], f->v[21], -0x200, f->v[20]);
    }
}

typedef struct {
    s32 v[3];
    s16 unkC;
    s16 unkE;
    s16 unk10;
    u16 unk12;
    u16 unk14;
    u16 unk16;
    u16 unk18;
    u16 unk1A;
} Unk800247D4;

void func_800247D4(u8 *data) {
    Unk800247D4 *tris = (Unk800247D4 *)data;
    s16 i;
    s32 c, e, f;
    s32 t;

    for (i = 0; tris[i].v[0] != -1; i++) {
        t = tris[i].unk14;
        c = tris[i].unkC;
        e = tris[i].unkE;
        f = tris[i].unk10;
        tris[i].v[0] = (s32)&D_800A351C[tris[i].v[0]];
        tris[i].v[1] = (s32)&D_800A351C[tris[i].v[1]];
        tris[i].v[2] = (s32)&D_800A351C[tris[i].v[2]];
        tris[i].unk12 *= 44;
        tris[i].unkE = e;
        tris[i].unk10 = f;
        tris[i].unk16 = tris[i].unk16;
        tris[i].unk18 = tris[i].unk18;
        tris[i].unk1A = tris[i].unk1A;
        tris[i].unk14 = (u16)t * 44;
        tris[i].unkC = c;
    }
}

void func_800248D4(void) {
    s32 *file;
    s32 n;
    Entry16 *e;
    s16 i;

    D_800A351C = func_80022600(D_801FB888);
    func_800247D4(D_8007F9A8);
    func_800247D4(D_8007FC48);
    func_800247D4(D_8007FB14);
    func_800247D4(D_8007FDB4);
    file = getPackEntry(D_800A33E4, 0);
    n = *file;
    D_800A353C = (Entry16 *)(file + 1);
    while (n--) {
        e = D_800A353C++;
        e->p = (int *)((u8 *)file + (s32)e->p);
    }
    D_800A353C = (Entry16 *)(file + 1);
    D_800A33E4 = getPackEntry(D_800A33E4, 1);
    D_800A310C = func_80022600(D_800A33E4);
    i = *file;
    while (i--) {
        func_80024240(i);
    }
    i = *file;
    while (i--) {
        func_800245B8(i);
    }
}

void func_80024A2C(Obj80024D00 *src, Obj80024D00 *dst) {
    dst->unk0 = src->unk0;
    dst->unk2 = src->unk2;
    dst->unk4 = src->unk4;
    dst->unk6 = src->unk6;
    dst->unk8 = src->unk8;
    dst->unkC = src->unkC;
    dst->unk10 = src->unk10;
    dst->unk14 = src->unk14;
    dst->unk16 = src->unk16;
    dst->unk18 = src->unk18;
    dst->unk1A = src->unk1A;
    dst->unk1C = src->unk1C;
    dst->unk1E = src->unk1E;
    dst->unk20 = src->unk20;
    dst->unk22 = src->unk22;
    dst->unk24 = src->unk24;
    dst->unk26 = src->unk26;
    dst->unk28 = src->unk28;
    dst->unk2A = src->unk2A;
    dst->unk2C = src->unk2C;
    dst->unk2D = src->unk2D;
}

void func_80024B28(Obj80024D00 *obj, s16 idx) {
    obj->unk2D = D_800A30B4[idx].unkA;
    obj->unk20 = D_800A30B4[idx].unk0;
    obj->unk22 = D_800A30B4[idx].unk2;
    obj->unk24 = D_800A30B4[idx].unk4;
    obj->unk26 = D_800A30B4[idx].unk6;
    obj->unk28 = D_800A30B4[idx].unk8;
    obj->unk2A = 3500;
}

void func_80024BA8(Obj80024D00 *obj) {
    s16 idx;

    idx = randRange(D_800A324C);
    obj->unk2D = D_800A30B4[idx].unkA;
    obj->unk24 = D_800A30B4[idx].unk4;
    idx = randRange(D_800A324C);
    obj->unk20 = D_800A30B4[idx].unk0;
    idx = randRange(D_800A324C);
    obj->unk22 = D_800A30B4[idx].unk2;
    idx = randRange(D_800A324C);
    obj->unk26 = D_800A30B4[idx].unk6;
    idx = randRange(D_800A324C);
    obj->unk28 = D_800A30B4[idx].unk8;
    obj->unk2A = 3500;
}

void func_80024D00(Obj80024D00 *obj) {
    obj->unk0 = obj->unk2 = 0;
    obj->unk4 = 0;
    obj->unk6 = 0;
    obj->unk8 = 0;
    obj->unkC = 0;
    obj->unk10 = 0;
    obj->unk14 = 0;
    obj->unk16 = 0;
    obj->unk18 = 0;
    obj->unk1A = 0x1000;
    obj->unk1C = 0;
    obj->unk1E = 0;
    obj->unk2A = 3500;
    obj->unk2C = 100;
    func_80024BA8(obj);
}

int func_80024D64(int i) {
    return (s16)randRange(*D_800A353C[(s16)i].p);
}

void setAnim(anim, id, time, speed, blend)
Unk80024EA0_Anim *anim;
s16 id;
s16 time;
s16 speed;
s16 blend;

{
    if (anim->unk1E != 0) {
        blend = 0;
        anim->unk1E = 0;
    }
    anim->prevId = anim->id;
    anim->prevTime = anim->time;
    if (time != -1) {
        anim->time = time;
    }
    anim->time = anim->time / D_800A353C[id].p[2] * D_800A353C[id].p[2];
    anim->id = id;
    anim->speed = speed;
    if (blend != 0) {
        anim->blendState = 1;
        anim->blendStep = 0x1000 / blend;
    } else {
        anim->blendState = 0;
    }
}

void changeAnim(Unk80024EA0_Anim *anim, s16 id, s16 time, s16 speed, s16 blend) {
    if (anim->id != (u16)id) {
        setAnim(anim, id, time, speed, blend);
    }
}

s16 advanceAnim(Unk80024EA0_Anim *anim) {
    s16 ret = 0;
    int *info;
    s32 t;

    if (anim->blendState == 2) {
        anim->blend += anim->blendStep;
        if (anim->blend >= 0x1000) {
            anim->blendState = 0;
        }
    } else {
        info = D_800A353C[anim->id].p;
        t = anim->speed + anim->time;
        if (t >= info[0]) {
            anim->time = t - info[0];
        } else if (t < 0) {
            anim->time = t + info[0];
        } else {
            anim->time = t;
        }
        if (anim->unk14 & 1) {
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

s32 func_80024FFC(s16 a, s16 b) {
    return (a + b - 0x100) >> 5;
}

typedef struct {
    SVECTOR v[26];
    s16 heading;
    u8 padD2[6];
} Unk8002501C_Frame;

typedef struct {
    u32 period;
    u32 frames;
    u32 frameTime;
    u32 scale;
    u8 pad10[8];
    Unk8002501C_Frame frame[1];
} Unk8002501C_AnimData;

typedef struct {
    SVECTOR *a;
    SVECTOR *b;
    SVECTOR *c;
    s16 width;
    s16 unkE;
    s16 wobble;
    u16 tex;
    s16 tex2;
    s16 unk16;
    s16 unk18;
    s16 type;
} Unk8002501C_Bone;

typedef struct {
    u8 r, g, b, cd;
} Unk8002501C_Col;

typedef struct {
    s16 x, y;
} Unk8002501C_Center;
extern Unk8002501C_Col D_800A2A7C;
extern Vec32 D_801D2058;
extern Vec32 D_800A7FD4;
extern Vec32 D_801C0954;
extern s16 func_80028C78(Vec32 *a, Vec32 *b);

s16 func_8002501C(SVECTOR *pos, SVECTOR *rot, s16 fade, u16 shadow, Unk80024EA0_Anim *anim) {
    VECTOR a;
    VECTOR b;
    VECTOR c;
    u8 col[4];
    VECTOR unused = {0x1800, 0x1800, 0x1800};
    s16 ys[16];
    SVECTOR unused2;
    Unk8002501C_Col shcol;
    Unk8002501C_Center center;
    VECTOR unused3;
    VECTOR unused4;
    VECTOR unused5;
    s16 ret;
    s16 relyaw;
    u32 scale;
    Unk8002501C_Bone *bone;
    s16 n;
    u32 headZ2;
    u32 headZ;
    s16 sn, cs;
    s16 headTex;
    s16 mirror;
    s16 depth;
    s16 limb;
    Unk8002501C_AnimData *data;
    Unk8002501C_AnimData *prev;
    SVECTOR *pose;
    POLY_FT4 *p;
    POLY_FT4 *q;
    POLY_FT4 *sh;
    s32 *z;
    u8 *tex;
    u8 *tex2;
    u32 *ot;
    u32 t;
    Vec32 *vp;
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
    shcol = D_800A2A7C;
    if (anim->unk1E != 0) {
        return 2;
    }
    z = (s32 *)D_800A351C;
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
    data = (Unk8002501C_AnimData *)D_800A353C[anim->id].p;
    t = anim->time % data->period;
    frame = (t / data->frameTime) % data->frames;
    pose = data->frame[frame].v;
    next = (u32)(frame + 1) % data->frames;
    D_800A2EFC = ((t % data->frameTime) * data->scale) >> 12;
    if (anim->blendState == 1) {
        anim->blendState = 2;
        anim->unk18 = next;
        anim->blend = 0;
    }
    if (anim->blendState == 2) {
        prev = (Unk8002501C_AnimData *)D_800A353C[anim->prevId].p;
        t = anim->prevTime % prev->period;
        frame = (t / prev->frameTime) % prev->frames;
        next = (u32)(frame + 1) % prev->frames;
        D_800A2EFC = ((t % prev->frameTime) * prev->scale) >> 12;
        z = (s32 *)D_801FBFC8;
        i = 12;
        do {
            *z++ = 0;
            *z++ = 0;
            *z++ = 0;
            *z++ = 0;
        } while (i--);
        gteMIMefunc(D_801FBFC8, prev->frame[frame].v, 0x1A, 0x1000 - D_800A2EFC);
        gteMIMefunc(D_801FBFC8, prev->frame[next].v, 0x1A, D_800A2EFC);
        data = (Unk8002501C_AnimData *)D_800A353C[anim->id].p;
        pose = D_801FBFC8;
        D_800A2EFC = anim->blend;
        t = anim->time % data->period;
        next = (t / data->frameTime) % data->frames;
    }
    gteMIMefunc(D_800A351C, pose, 0x1A, 0x1000 - D_800A2EFC);
    gteMIMefunc(D_800A351C, data->frame[next].v, 0x1A, D_800A2EFC);
    D_800A349C.vx = pos->vx - gCameraPos.vx;
    D_800A349C.vy = pos->vy - gCameraPos.vy;
    D_800A349C.vz = pos->vz - gCameraPos.vz;
    ApplyMatrix(&D_801C0B64, &D_800A349C, &D_801C1EC4);
    D_800A30AC.vx = rot->vx;
    D_800A30AC.vz = rot->vz;
    D_800A30AC.vy = rot->vy + 0x800;
    func_80023660(&D_800A30AC, &D_801FB868);
    MulMatrix2(&D_801C0B64, &D_801FB868);
    SetRotMatrix(&D_801FB868);
    func_80070C9C(&D_801FB868, &D_801C1EC4);
    SetTransMatrix(&D_801FB868);
    RotTrans((SVECTOR *)&D_800A2A10, &a, &D_800A3394);
    if (a.vz < 0x100) {
        return 1;
    }
    if (a.vz > 0x3000) {
        return 6;
    }
    if (((a.vx < 0) ? -a.vx : a.vx) > ((a.vz * 0x2328) >> 12)) {
        return 3;
    }
    D_800A326C = (a.vz >> 4) - 8;
    depth = a.vz >> 3;
    if (depth - 30 < 8) {
        return 1;
    }
    RotTransPers((SVECTOR *)&D_800A2A10, (s32 *)&D_800A34B4, &D_800A2EFC, &D_800A3394);
    if (D_800A34B4.vy > 400) {
        return 4;
    }
    if (D_800A34B4.vy < -0x20) {
        return 5;
    }
    if (D_800A34B4.vx < -0x80) {
        return 2;
    }
    if (D_800A34B4.vx > D_800A3334 + 0x80) {
        return 2;
    }
    if (D_800A34B4.vx < 0 || D_800A34B4.vx > D_800A3334) {
        ret = 7;
    } else if (D_800A34B4.vx < 0x20 || D_800A34B4.vx > D_800A3334 - 0x20) {
        ret = 8;
    } else {
        ret = 9;
    }
    D_800A2FAC = gNextPrim;
    gNextPrim = (u32 *)gNextPrim + 7;
    ClearOTagR((u32 *)D_800A2FAC, 6);
    p = (POLY_FT4 *)D_800A30A4;
    if (D_800A30EC == 0) {
        if ((a.vz >> 3) > D_800A2A22) {
            fade = 0x100 - ((a.vz >> 3) - D_800A2A22);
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
    relyaw = rot->vy - D_800A2FC6;
    scale = (scale * D_800A33B4 + 0x80) >> 8;
    wy = (relyaw + 0x400) & 0x7FF;
    yaw = relyaw;
    heading = (data->frame + frame)->heading + 0x800;
    turn = anim->unk1C + 0x100;
    i = ((yaw + heading + turn) >> 9) & 7;
    headTex = D_800A2A6C[i] * 44;
    mirror = D_800A2A74[i];
    center.x = D_800A3334 >> 1;
    center.y = D_800A33C4 >> 1;
    center.x = D_800A2FE4;
    center.y = D_800A2FF4;
    sn = D_800854C0[(rot->vy + 0x400) & 0xFFF];
    cs = D_800854C0[(rot->vy + 0x800) & 0xFFF];
    bone = (Unk8002501C_Bone *)D_8007FC48;
    vp = &D_801D2058;
    if (anim->unk2D == 2) {
        bone = (Unk8002501C_Bone *)D_8007F9A8;
    }
    if (anim->unk2D == 4) {
        bone = (Unk8002501C_Bone *)D_8007FDB4;
    }
    shift = 16;
    D_800A326C = 0;
    if (D_801C1EF2 != 0) {
        limb = 200;
    } else {
        limb = anim->unk2C;
    }
    for (; bone->a != (SVECTOR *)-1; bone++) {
        switch ((s16)(bone->type - 1)) {
        case 1:
            RotTrans(&D_800A351C[4], &c, &D_800A3394);
            RotTrans(&D_800A351C[8], &a, &D_800A3394);
            dx2 = c.vx - a.vx;
            dy2 = c.vy - a.vy;
            RotTrans(&D_800A351C[0], &a, &D_800A3394);
            RotTrans(&D_800A351C[1], &b, &D_800A3394);
            lerpVec3(&D_800A351C[13].vx, &D_800A351C[12].vx, 0x125C, &D_800A34B4.vx);
            q = p++;
            RotTrans(&D_800A34B4, &b, &D_800A3394);
            if (b.vz == 0) {
                break;
            }
            a.vx = D_800A33B4 * b.vx / b.vz + center.x;
            a.vy = D_800A33B4 * b.vy / b.vz + center.y;
            lerpVec3(&D_800A351C[13].vx, &D_800A351C[12].vx, 0x658, &D_800A34B4.vx);
            RotTrans(&D_800A34B4, &b, &D_800A3394);
            if (b.vz == 0) {
                break;
            }
            b.vx = D_800A33B4 * b.vx / b.vz + center.x;
            b.vy = D_800A33B4 * b.vy / b.vz + center.y;
            lerpVec3(&D_800A351C[13].vx, &D_800A351C[12].vx, 0, &D_800A34B4.vx);
            RotTrans(&D_800A34B4, &c, &D_800A3394);
            if (c.vz == 0) {
                break;
            }
            dx = b.vx - a.vx;
            dy = b.vy - a.vy;
            c.vx = D_800A33B4 * c.vx / c.vz + center.x;
            c.vy = D_800A33B4 * c.vy / c.vz + center.y;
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
            tex = (u8 *)D_800A3154 + anim->unk22;
            *(u32 *)&q->u0 = *(u32 *)tex;
            *(u32 *)&q->u1 = *(u32 *)(tex + 0x14);
            *(u16 *)&q->u2 = *(u16 *)(tex + 8);
            *(u16 *)&q->u3 = *(u16 *)(tex + 0xC);
            tex2 = (u8 *)D_800A3154 + anim->unk24;
            *(u32 *)&p->u0 = *(u32 *)(tex2 + 0x58);
            *(u32 *)&p->u1 = *(u32 *)(tex2 + 0x6C);
            *(u16 *)&p->u2 = *(u16 *)(tex2 + 0x60);
            *(u16 *)&p->u3 = *(u16 *)(tex2 + 0x64);
            *(u32 *)&q->r0 = *(u32 *)col;
            SetPolyFT4(q);
            *(u32 *)&p->r0 = *(u32 *)col;
            SetPolyFT4(p);
            AddPrim(D_800A2FAC + 8, p++);
            relyaw &= 0xFFF;
            if (relyaw > 0x1A8 && relyaw < 0xE58) {
                if (anim->unk28 != 0) {
                    lo = relyaw - 0x258;
                    if (lo < 0x400) {
                        lo = 0x400;
                    }
                    t0 = (((D_800854C0[lo & 0xFFF] >> 1) * 0x7D) >> 8) + 0x800;
                    lo = relyaw + 0x258;
                    if (lo > 0xC00) {
                        lo = 0xC00;
                    }
                    t1 = (((D_800854C0[lo & 0xFFF] >> 1) * 0x7D) >> 8) + 0x800;
                    p->x0 = lerp12(q->x0, q->x1, t0);
                    p->y0 = lerp12(q->y0, q->y1, t0);
                    p->x1 = lerp12(q->x0, q->x1, t1);
                    p->y1 = lerp12(q->y0, q->y1, t1);
                    p->x2 = lerp12(q->x2, q->x3, t0);
                    p->y2 = lerp12(q->y2, q->y3, t0);
                    p->x3 = lerp12(q->x2, q->x3, t1);
                    p->y3 = lerp12(q->y2, q->y3, t1);
                    tex = (u8 *)D_800A3154 + anim->unk28;
                    *(u32 *)&p->u0 = *(u32 *)tex;
                    *(u32 *)&p->u1 = *(u32 *)(tex + 0x14);
                    *(u16 *)&p->u2 = *(u16 *)(tex + 8);
                    *(u16 *)&p->u3 = *(u16 *)(tex + 0xC);
                    *(u32 *)&p->r0 = *(u32 *)col;
                    SetPolyFT4(p);
                    AddPrim(D_800A2FAC + 8, p++);
                }
            }
            AddPrim(D_800A2FAC + 8, q);
            break;
        case 4:
            RotTrans(bone->a, &a, &D_800A3394);
            RotTrans(bone->b, &b, &D_800A3394);
            dx = b.vx - a.vx;
            dy = b.vy - a.vy;
            len = SquareRoot0(dx * dx + dy * dy);
            if (len == 0) {
                break;
            }
            w = ((bone->width + ((D_800854C0[wy] * bone->wobble) >> 12)) * scale + 0x8000) >> shift;
            if (w < 3) {
                w = 3;
            }
            if (a.vz == 0) {
                break;
            }
            ax = D_800A33B4 * a.vx / a.vz + center.x;
            ay = D_800A33B4 * a.vy / a.vz + center.y;
            if (b.vz == 0) {
                break;
            }
            bx = D_800A33B4 * b.vx / b.vz + center.x;
            by = D_800A33B4 * b.vy / b.vz + center.y;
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
            tex = (u8 *)D_800A3154 + bone->tex + anim->unk24;
            *(u32 *)&p->u0 = *(u32 *)tex;
            *(u32 *)&p->u1 = *(u32 *)(tex + 0x14);
            *(u16 *)&p->u2 = *(u16 *)(tex + 8);
            *(u16 *)&p->u3 = *(u16 *)(tex + 0xC);
            *(u32 *)&p->r0 = *(u32 *)col;
            setlen(p, 9);
            setcode(p, 0x2C);
            setaddr(p, getaddr((u32 *)D_800A2FAC + D_800A326C)), setaddr((u32 *)D_800A2FAC + D_800A326C, p);
            p++;
            break;
        case 5:
            RotTrans(bone->a, &a, &D_800A3394);
            RotTrans(bone->b, &b, &D_800A3394);
            dx = b.vx - a.vx;
            dy = b.vy - a.vy;
            len = SquareRoot0(dx * dx + dy * dy);
            if (len == 0) {
                break;
            }
            w = ((bone->width + ((D_800854C0[wy] * bone->wobble) >> 12)) * scale + 0x8000) >> shift;
            if (w < 3) {
                w = 3;
            }
            if (a.vz == 0) {
                break;
            }
            ax = D_800A33B4 * a.vx / a.vz + center.x;
            ay = D_800A33B4 * a.vy / a.vz + center.y;
            if (b.vz == 0) {
                break;
            }
            bx = D_800A33B4 * b.vx / b.vz + center.x;
            by = D_800A33B4 * b.vy / b.vz + center.y;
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
            tex = (u8 *)D_800A3154 + bone->tex + anim->unk24;
            *(u32 *)&p->u0 = *(u32 *)tex;
            *(u32 *)&p->u1 = *(u32 *)(tex + 0x14);
            *(u16 *)&p->u2 = *(u16 *)(tex + 8);
            *(u16 *)&p->u3 = *(u16 *)(tex + 0xC);
            *(u32 *)&p->r0 = *(u32 *)col;
            SetPolyFT4(p);
            D_800A326C = b.vz;
            if ((u32)b.vz < headZ) {
                D_800A326C = 3;
            } else {
                D_800A326C = 4;
            }
            AddPrim((u32 *)D_800A2FAC + D_800A326C, p++);
            break;
        case 12: {
            s32 ox0, ox1, ox2, ox3;

            RotTrans(bone->a, (VECTOR *)vp, &D_800A3394);
            RotTrans(bone->b, (VECTOR *)&D_800A7FD4, &D_800A3394);
            dx = D_800A7FD4.vx - D_801D2058.vx;
            dy = D_800A7FD4.vy - D_801D2058.vy;
            len = SquareRoot0(dx * dx + dy * dy);
            if (len == 0) {
                break;
            }
            w = ((bone->width + ((D_800854C0[wy] * bone->wobble) >> 12)) * scale + 0x8000) >> shift;
            if (w < 2) {
                w = 2;
            }
            if (D_801D2058.vz == 0) {
                break;
            }
            ax = D_800A33B4 * D_801D2058.vx / D_801D2058.vz + center.x;
            ay = D_800A33B4 * D_801D2058.vy / D_801D2058.vz + center.y;
            if (D_800A7FD4.vz == 0) {
                break;
            }
            ex = dx * w / len;
            ey = dy * w / len;
            RotTransPers(bone->b, (s32 *)&D_800A34B4, &D_800A3394, &D_800A2EFC);
            ox0 = ey - ex;
            p->x0 = ax + ox0;
            p->y0 = (ay - ex) - ey;
            ox1 = -ey - ex;
            p->x1 = ax + ox1;
            p->y1 = (ay + ex) - ey;
            ox2 = ey + ex;
            p->x2 = D_800A34B4.vx + ox2;
            p->y2 = ey + (D_800A34B4.vy - ex);
            ox3 = -ey + ex;
            p->x3 = D_800A34B4.vx + ox3;
            p->y3 = ey + (ex + D_800A34B4.vy);
            tex = (u8 *)D_800A3154 + bone->tex + anim->unk22;
            *(u32 *)&p->u0 = *(u32 *)tex;
            *(u32 *)&p->u1 = *(u32 *)(tex + 0x14);
            *(u16 *)&p->u2 = *(u16 *)(tex + 8);
            *(u16 *)&p->u3 = *(u16 *)(tex + 0xC);
            *(u32 *)&p->r0 = *(u32 *)col;
            SetPolyFT4(p);
            if (D_801D2058.vz < D_800A7FD4.vz) {
                D_800A326C = D_800A7FD4.vz;
            } else {
                D_800A326C = D_801D2058.vz;
            }
            if ((u32)D_800A326C >= headZ2) {
                D_800A326C = 5;
            } else {
                D_800A326C = 1;
            }
            AddPrim((u32 *)D_800A2FAC + D_800A326C, p++);
            break;
        }
        case 13: {
            s32 ox0, ox1, ox2, ox3;

            RotTrans(bone->a, (VECTOR *)vp, &D_800A3394);
            RotTrans(bone->b, (VECTOR *)&D_801C0954, &D_800A3394);
            dx = D_801C0954.vx - D_801D2058.vx;
            dy = D_801C0954.vy - D_801D2058.vy;
            len = SquareRoot0(dx * dx + dy * dy);
            if (len == 0) {
                break;
            }
            w = ((bone->width + ((D_800854C0[wy] * bone->wobble) >> 12)) * scale + 0x8000) >> shift;
            if (w < 2) {
                w = 2;
            }
            if (D_801D2058.vz == 0) {
                break;
            }
            ax = D_800A33B4 * D_801D2058.vx / D_801D2058.vz + center.x;
            ay = D_800A33B4 * D_801D2058.vy / D_801D2058.vz + center.y;
            if (D_801C0954.vz == 0) {
                break;
            }
            ex = dx * w / len;
            ey = dy * w / len;
            RotTransPers(bone->b, (s32 *)&D_800A34B4, &D_800A3394, &D_800A2EFC);
            ox0 = ey - ex;
            p->x0 = ax + ox0;
            p->y0 = (ay - ex) - ey;
            ox1 = -ey - ex;
            p->x1 = ax + ox1;
            p->y1 = (ay + ex) - ey;
            ox2 = ey + ex;
            p->x2 = D_800A34B4.vx + ox2;
            p->y2 = ey + (D_800A34B4.vy - ex);
            ox3 = -ey + ex;
            p->x3 = D_800A34B4.vx + ox3;
            p->y3 = ey + (ex + D_800A34B4.vy);
            tex = (u8 *)D_800A3154 + bone->tex + anim->unk22;
            *(u32 *)&p->u0 = *(u32 *)tex;
            *(u32 *)&p->u1 = *(u32 *)(tex + 0x14);
            *(u16 *)&p->u2 = *(u16 *)(tex + 8);
            *(u16 *)&p->u3 = *(u16 *)(tex + 0xC);
            *(u32 *)&p->r0 = *(u32 *)col;
            SetPolyFT4(p);
            if (D_801D2058.vz < D_801C0954.vz) {
                D_800A326C = D_801C0954.vz;
            } else {
                D_800A326C = D_801D2058.vz;
            }
            if ((u32)D_800A326C >= headZ2) {
                D_800A326C = 5;
            } else {
                D_800A326C = 1;
            }
            AddPrim((u32 *)D_800A2FAC + D_800A326C, p++);
            break;
        }
        case 2:
            RotTrans(bone->a, &a, &D_800A3394);
            RotTrans(bone->b, &b, &D_800A3394);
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
            ax = D_800A33B4 * a.vx / a.vz + center.x;
            ay = D_800A33B4 * a.vy / a.vz + center.y;
            if (b.vz == 0) {
                break;
            }
            bx = D_800A33B4 * b.vx / b.vz + center.x;
            by = D_800A33B4 * b.vy / b.vz + center.y;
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
            tex = (u8 *)D_800A3154 + anim->unk26;
            *(u32 *)&p->u0 = *(u32 *)tex;
            *(u32 *)&p->u1 = *(u32 *)(tex + 0x14);
            *(u16 *)&p->u2 = *(u16 *)(tex + 8);
            *(u16 *)&p->u3 = *(u16 *)(tex + 0xC);
            *(u32 *)&p->r0 = *(u32 *)col;
            SetPolyFT4(p);
            AddPrim((u32 *)D_800A2FAC + D_800A326C, p++);
            break;
        case 0:
            RotTrans(bone->a, &a, &D_800A3394);
            RotTrans(bone->b, &b, &D_800A3394);
            a.vz = a.vy;
            b.vz = b.vy;
            h = (func_80028C78((Vec32 *)&a, (Vec32 *)&b) & 0xFFF) + 0x200;
            lerpVec3(&D_800A351C[14].vx, &D_800A351C[20].vx, 0x800, &D_800A34B4.vx);
            RotTrans(&D_800A34B4, &b, &D_800A3394);
            headZ = b.vz;
            lerpVec3(&D_800A351C[13].vx, &D_800A351C[12].vx, 0x1130, &D_800A34B4.vx);
            RotTrans(&D_800A34B4, &b, &D_800A3394);
            headZ2 = b.vz + 0x20;
            if (b.vz == 0) {
                break;
            }
            bx = D_800A33B4 * b.vx / b.vz + center.x;
            by = D_800A33B4 * b.vy / b.vz + center.y;
            w = (bone->width * scale + 0x8000) >> shift;
            if (w < 2) {
                w = 2;
            }
            {
                s16 s = D_800854C0[h & 0xFFF];
                s16 cc = D_800854C0[(h + 0x400) & 0xFFF];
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
            tex = (u8 *)D_800A3154 + headTex + anim->unk20;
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
            AddPrim(D_800A2FAC + 4, p++);
            break;
        case 6: {
            s32 ox0, ox1, ox2, ox3;

            RotTrans(bone->a, &a, &D_800A3394);
            RotTrans(bone->b, &b, &D_800A3394);
            dx = b.vx - a.vx;
            dy = b.vy - a.vy;
            len = SquareRoot0(dx * dx + dy * dy);
            if (len == 0) {
                break;
            }
            w = ((bone->width + ((D_800854C0[wy] * bone->wobble) >> 12)) * scale + 0x8000) >> shift;
            if (w < 2) {
                w = 2;
            }
            if (a.vz == 0) {
                break;
            }
            ax = D_800A33B4 * a.vx / a.vz + center.x;
            ay = D_800A33B4 * a.vy / a.vz + center.y;
            if (b.vz == 0) {
                break;
            }
            bx = center.x + D_800A33B4 * b.vx / b.vz;
            by = center.y + D_800A33B4 * b.vy / b.vz;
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
            tex = (u8 *)D_800A3154 + bone->tex + anim->unk22;
            *(u32 *)&p->u0 = *(u32 *)tex;
            *(u32 *)&p->u1 = *(u32 *)(tex + 0x14);
            *(u16 *)&p->u2 = *(u16 *)(tex + 8);
            *(u16 *)&p->u3 = *(u16 *)(tex + 0xC);
            *(u32 *)&p->r0 = *(u32 *)col;
            SetPolyFT4(p);
            D_800A326C = (s16)func_80024FFC(a.vz, b.vz);
            if (a.vz < b.vz) {
                D_800A326C = b.vz;
            } else {
                D_800A326C = a.vz;
            }
            if ((u32)D_800A326C >= headZ2) {
                D_800A326C = 5;
            } else {
                D_800A326C = 1;
            }
            AddPrim((u32 *)D_800A2FAC + D_800A326C, p++);
            break;
        }
        case 9:
            RotTrans(bone->a, &a, &D_800A3394);
            RotTrans(bone->b, &b, &D_800A3394);
            dx = b.vx - a.vx;
            dy = b.vy - a.vy;
            len = SquareRoot0(dx * dx + dy * dy);
            if (len == 0) {
                break;
            }
            w = ((bone->width + ((D_800854C0[wy] * bone->wobble) >> 12)) * scale + 0x8000) >> shift;
            if (w < 3) {
                w = 3;
            }
            if (a.vz == 0) {
                break;
            }
            ax = D_800A33B4 * a.vx / a.vz + center.x;
            ay = D_800A33B4 * a.vy / a.vz + center.y;
            if (b.vz == 0) {
                break;
            }
            bx = D_800A33B4 * b.vx / b.vz + center.x;
            by = D_800A33B4 * b.vy / b.vz + center.y;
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
            tex = (u8 *)D_800A3154 + bone->tex + anim->unk24;
            *(u32 *)&p->u0 = *(u32 *)tex;
            *(u32 *)&p->u1 = *(u32 *)(tex + 0x14);
            *(u16 *)&p->u2 = *(u16 *)(tex + 8);
            *(u16 *)&p->u3 = *(u16 *)(tex + 0xC);
            *(u32 *)&p->r0 = *(u32 *)col;
            SetPolyFT4(p);
            D_800A326C = a.vz;
            if ((u32)a.vz < headZ) {
                D_800A326C = 3;
            } else {
                D_800A326C = 4;
            }
            AddPrim((u32 *)D_800A2FAC + D_800A326C, p++);
            break;
        case 10:
            RotTrans(bone->a, &a, &D_800A3394);
            RotTrans(bone->b, &b, &D_800A3394);
            dx = b.vx - a.vx;
            dy = b.vy - a.vy;
            len = SquareRoot0(dx * dx + dy * dy);
            if (len == 0) {
                break;
            }
            w = ((bone->width + ((D_800854C0[wy] * bone->wobble) >> 12)) * scale + 0x8000) >> shift;
            if (w < 3) {
                w = 3;
            }
            if (a.vz == 0) {
                break;
            }
            ax = D_800A33B4 * a.vx / a.vz + center.x;
            ay = D_800A33B4 * a.vy / a.vz + center.y;
            if (b.vz == 0) {
                break;
            }
            bx = D_800A33B4 * b.vx / b.vz + center.x;
            by = D_800A33B4 * b.vy / b.vz + center.y;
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
            tex = (u8 *)D_800A3154 + anim->unk24;
            *(u32 *)&p->u0 = *(u32 *)(tex + 0x2C);
            *(u32 *)&p->u1 = *(u32 *)(tex + 0x40);
            *(u16 *)&p->u2 = *(u16 *)(tex + 0x34);
            *(u16 *)&p->u3 = *(u16 *)(tex + 0x38);
            *(u32 *)&p->r0 = *(u32 *)col;
            SetPolyFT4(p);
            D_800A326C = a.vz;
            if ((u32)a.vz < headZ) {
                D_800A326C = 3;
            } else {
                D_800A326C = 4;
            }
            AddPrim((u32 *)D_800A2FAC + D_800A326C, p++);
            break;
        }
    }
    if (shadow != 0) {
        for (bone = (Unk8002501C_Bone *)D_8007FB14; bone->a != (SVECTOR *)-1; bone++) {
            s32 ox0, ox1, ox2, ox3;

            h = shadow + bone->a->vy;
            D_800A34B4.vx = bone->a->vx + ((h * sn) >> 12);
            sh = gNextPrim;
            D_800A34B4.vz = bone->a->vz + ((h * cs) >> 12);
            D_800A34B4.vy = -shadow;
            RotTrans(&D_800A34B4, &a, &D_800A3394);
            h = shadow + bone->b->vy;
            D_800A34B4.vx = bone->b->vx + ((h * sn) >> 12);
            D_800A34B4.vz = bone->b->vz + ((h * cs) >> 12);
            RotTrans(&D_800A34B4, &b, &D_800A3394);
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
            ax = D_800A33B4 * a.vx / a.vz + center.x;
            ay = D_800A33B4 * a.vy / a.vz + center.y;
            if (b.vz == 0) {
                break;
            }
            bx = D_800A33B4 * b.vx / b.vz + center.x;
            by = D_800A33B4 * b.vy / b.vz + center.y;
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
            *(u32 *)&sh->u0 = *(u32 *)((u8 *)D_800A3154 + 0xC08);
            *(u32 *)&sh->u1 = *(u32 *)((u8 *)D_800A3154 + 0xC18);
            *(u16 *)&sh->u2 = *(u16 *)((u8 *)D_800A3154 + 0xC10);
            *(u16 *)&sh->u3 = *(u16 *)((u8 *)D_800A3154 + 0xC14);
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
    D_800A30A4 = (Unk8002CE64_Prim *)p;
    D_800A326C = depth - 30;
    return ret;
}

INCLUDE_SDATA("asm/dh1/nonmatchings/gfx/model", D_800A2A6C);

INCLUDE_SDATA("asm/dh1/nonmatchings/gfx/model", D_800A2A74);

INCLUDE_SDATA("asm/dh1/nonmatchings/gfx/model", D_800A2A7C);

s32 angleXZ(Vec3s *a, Vec3s *b) {
    s32 dx = a->x - b->x;
    s32 adx = ABS(dx);
    s32 dz = a->z - b->z;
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
        ang = 0x400 - D_800874C0[c];
    } else {
        ang = D_800874C0[s];
    }
    if (dz < 0) {
        ang = 0x800 - ang;
    }
    if (dx < 0) {
        ang = 0x1000 - ang;
    }
    return (s16)(0x1000 - ang);
}

s16 func_80028C78(Vec32 *a, Vec32 *b) {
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
        ang = 0x400 - D_800874C0[c];
    } else {
        ang = D_800874C0[s];
    }
    if (dz < 0) {
        ang = 0x800 - ang;
    }
    if (dx < 0) {
        ang = 0x1000 - ang;
    }
    return (s16)(0x1000 - ang);
}

void func_80028E14(Vec3s *from, Vec3s *to, Vec3s *out) {
    Vec3s d;

    out->y = -angleXZ(from, to);
    d.z = distanceXZ(from, to);
    d.x = to->y - from->y;
    out->x = angleXZ(&D_800A2A10, &d) - 0x800;
    out->z = 0;
}

s32 distanceXZ32(Vec32 *a, Vec32 *b) {
    s32 dx = a->vx - b->vx;
    s32 dz;
    s32 sum;

    dx = (dx < 0) ? -dx : dx;
    sum = dx * dx;
    dz = a->vz - b->vz;
    dz = (dz < 0) ? -dz : dz;
    return SquareRoot0(sum + dz * dz);
}

extern Vec32 D_8007C3BC;

void func_80028F00(Vec32 *from, Vec32 *to, Vec16 *angle) {
    Vec32 d;

    angle->vy = -func_80028C78(from, to);
    d.vz = distanceXZ32(from, to);
    d.vx = to->vy - from->vy;
    angle->vx = func_80028C78(&D_8007C3BC, &d) - 0x800;
    angle->vz = 0;
}

void func_80028F80(Unk8002DB90_Face *f) {
    Unk8002CE64_Prim *prim = gNextPrim;
    u16 *tex;
    u32 *ot;

    D_800A326C = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &D_800A2EFC, &D_800A3394);
    D_800A326C = gteMaxSz4();
    if (D_800A326C < 0x9FF) {
        tex = (u16 *)((u8 *)D_800A3154 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 10);
        prim->uv2 = tex[4];
        prim->uv3 = tex[6];
        prim->clut = tex[f->clut + 14];
        setlen(prim, 9);
        setcode(prim, 0x2F);
        ot = gCurOt + D_800A326C;
        if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
            AddPrim(ot, prim);
        }
        prim++;
        gNextPrim = prim;
    }
}

s16 func_800290D4(s16 idx, s16 mode) {
    SVECTOR unused;
    SVECTOR rot;
    s16 models[7] = { 0, 0x43, 0x47, 0x46, 0x49, 0x48, 0x45 };
    Unk80032344_Face *f;

    if (idx <= 0) {
        return 0;
    }
    switch (idx) {
    case 1:
    case 3:
        func_80028F00(&D_801C0954, &D_801D2058, (Vec16 *)&rot);
        break;
    case 2:
    case 4:
    case 5:
    case 6:
        func_80028F00(&D_800A7FD4, &D_801C0954, (Vec16 *)&rot);
        break;
    }
    rot.vy += gCameraRot.vy;
    func_80023660(&rot, &D_801FB868);
    MulMatrix2(&D_801C0B64, &D_801FB868);
    SetRotMatrix(&D_801FB868);
    func_80070C9C(&D_801FB868, (VECTOR *)&D_801C0954);
    SetTransMatrix(&D_801FB868);
    f = (Unk80032344_Face *)(D_801D70F0[models[idx]] + 8);
    do {
        D_8007FF9C[f->flags & 0x1F](f);
    } while (!((f++)->flags & 0x80));
    if (mode != 0) {
        f = (Unk80032344_Face *)(D_801D723C[idx] + 8);
        mode = 0;
        do {
            func_80028F80((Unk8002DB90_Face *)f);
        } while (!((f++)->flags & 0x80));
    }
    return mode;
}

INCLUDE_DATA("asm/dh1/nonmatchings/gfx/model", D_8007C3BC);

INCLUDE_DATA("asm/dh1/nonmatchings/gfx/model", D_8007C3CC);

INCLUDE_DATA("asm/dh1/nonmatchings/gfx/model", D_8007C42C);

INCLUDE_DATA("asm/dh1/nonmatchings/gfx/model", D_8007C434);

INCLUDE_DATA("asm/dh1/nonmatchings/gfx/model", D_8007C450);

INCLUDE_DATA("asm/dh1/nonmatchings/gfx/model", D_8007C4FC);

INCLUDE_DATA("asm/dh1/nonmatchings/gfx/model", D_8007C500);

INCLUDE_DATA("asm/dh1/nonmatchings/gfx/model", D_8007C550);

INCLUDE_DATA("asm/dh1/nonmatchings/gfx/model", D_8007C560);

INCLUDE_DATA("asm/dh1/nonmatchings/gfx/model", D_8007C570);

INCLUDE_DATA("asm/dh1/nonmatchings/gfx/model", D_8007C580);

INCLUDE_DATA("asm/dh1/nonmatchings/gfx/model", D_8007C590);

INCLUDE_DATA("asm/dh1/nonmatchings/gfx/model", D_8007C6F0);

INCLUDE_DATA("asm/dh1/nonmatchings/gfx/model", D_8007C730);

INCLUDE_DATA("asm/dh1/nonmatchings/gfx/model", D_8007C734);

INCLUDE_DATA("asm/dh1/nonmatchings/gfx/model", D_8007F528);

INCLUDE_DATA("asm/dh1/nonmatchings/gfx/model", D_8007F9A8);

INCLUDE_DATA("asm/dh1/nonmatchings/gfx/model", D_8007FB14);

INCLUDE_DATA("asm/dh1/nonmatchings/gfx/model", D_8007FC48);

INCLUDE_DATA("asm/dh1/nonmatchings/gfx/model", D_8007FDB4);

INCLUDE_DATA("asm/dh1/nonmatchings/gfx/model", D_8007FF40);

INCLUDE_DATA("asm/dh1/nonmatchings/gfx/model", D_8007FF9C);

INCLUDE_DATA("asm/dh1/nonmatchings/gfx/model", D_8007FFB4);

INCLUDE_DATA("asm/dh1/nonmatchings/gfx/model", D_80080000);

INCLUDE_DATA("asm/dh1/nonmatchings/gfx/model", D_8008001C);

INCLUDE_DATA("asm/dh1/nonmatchings/gfx/model", D_8008008C);

INCLUDE_DATA("asm/dh1/nonmatchings/gfx/model", D_8008009C);

INCLUDE_DATA("asm/dh1/nonmatchings/gfx/model", D_8008011C);

INCLUDE_DATA("asm/dh1/nonmatchings/gfx/model", D_80080254);

INCLUDE_DATA("asm/dh1/nonmatchings/gfx/model", D_8008041C);

INCLUDE_DATA("asm/dh1/nonmatchings/gfx/model", D_80080420);

INCLUDE_DATA("asm/dh1/nonmatchings/gfx/model", D_80080424);

INCLUDE_DATA("asm/dh1/nonmatchings/gfx/model", D_800804BC);

INCLUDE_DATA("asm/dh1/nonmatchings/gfx/model", D_800804C0);

INCLUDE_DATA("asm/dh1/nonmatchings/gfx/model", D_800804C4);

INCLUDE_DATA("asm/dh1/nonmatchings/gfx/model", D_8008055C);

INCLUDE_DATA("asm/dh1/nonmatchings/gfx/model", D_80080574);
