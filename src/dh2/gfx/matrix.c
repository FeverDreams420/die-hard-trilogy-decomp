#include "common.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "dh2/dh2.h"
#include "dh2/map.h"
#include "dh2/psyq.h"
#include "dh2/texture.h"
#include "dh2/unk_801F7548.h"
#include "dh2/game_types.h"
#include "dh2/game.h"
#include "dh2/engine/system.h"
#include "dh2/game_3DE84.h"
#include "dh2/gfx/matrix.h"
#include "dh2/gfx/transform.h"
#include "dh2/ui/menu.h"
#include "dh2/ui/text.h"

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

MATRIX *func_80027230(SVECTOR *r, MATRIX *m) {
    s16 cx, sx, cy, sy, cz, sz;
    u16 ax, ay, az;
    s32 cxsy, cxcy, sxsy, sxcy;

    ax = r->vx;
    ay = r->vy;
    cx = gSinTable[(ax + 0x400) & 0xFFF];
    sy = gSinTable[-ay & 0xFFF];
    cxsy = cx * sy;
    cy = gSinTable[(-ay + 0x400) & 0xFFF];
    cxcy = cx * cy;
    sx = gSinTable[ax & 0xFFF];
    sxsy = sx * sy;
    sxcy = sx * cy;
    az = r->vz;
    cz = gSinTable[(az + 0x400) & 0xFFF];
    sz = gSinTable[az & 0xFFF];
    m->m[0][0] = -(cy * cz >> 12);
    m->m[0][1] = -((-(s16)(cxcy >> 12) * sz - sxsy) >> 12);
    m->m[0][2] = -(((s16)(sxcy >> 12) * sz - cxsy) >> 12);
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

MATRIX *setViewRotationRolled(SVECTOR *rot, MATRIX *m) {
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
    m->m[0][0] = (u32)(cy * cz + (s16)(sxsy >> 12) * sz) >> 12;
    m->m[0][1] = (u32)(-cx * sz) >> 12;
    m->m[0][2] = (u32)(-sy * cz + (s16)(sxcy >> 12) * sz) >> 12;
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

void drawAxisBillboard(Unk8002B728_Face *f) {
    SVECTOR s0;
    SVECTOR s1;
    VECTOR a;
    VECTOR b;
    s32 half;
    s32 x;
    s32 dx;
    s32 dy;
    s32 len;
    s32 nx;
    s32 ny;
    POLY_FT4 *prim;
    u16 *tex;

    RotTrans(f->v[0], &a, &gGteFlag);
    RotTrans(f->v[3], &b, &gGteFlag);
    half = distance3D(f->v[0], f->v[1]) >> 1;
    if (gGteFlag & ~0x1FFF) {
        return;
    }
    if (a.vz < 0x80 || b.vz < 0x80) {
        return;
    }
    if (a.vz < absInt(a.vx / 2)) {
        return;
    }
    x = gProjDist * a.vx / a.vz + gScreenCenterX;
    if (x > 0x3C0) {
        return;
    }
    if (x < -0x140) {
        return;
    }
    s0.vx = x;
    x = gProjDist * a.vy / a.vz + gScreenCenterY;
    s0.vy = x;
    x = gProjDist * b.vx / b.vz + gScreenCenterX;
    s1.vx = x;
    if (x > 0x3C0) {
        return;
    }
    if (x < -0x140) {
        return;
    }
    x = gProjDist * b.vy / b.vz + gScreenCenterY;
    s1.vy = x;
    dx = b.vx - a.vx;
    dy = b.vy - a.vy;
    gOtz = a.vz >> 2;
    len = SquareRoot0(dx * dx + dy * dy);
    if (len == 0 || gOtz == 0) {
        return;
    }
    nx = dx * gProjDist * half / (len * gOtz);
    ny = dy * gProjDist * half / (len * gOtz);
    prim = (POLY_FT4 *)gNextRawFT4;
    prim->x0 = s1.vx + ny;
    prim->y0 = s1.vy - nx;
    prim->x1 = s1.vx - ny;
    prim->y1 = s1.vy + nx;
    prim->x2 = s0.vx + ny;
    prim->y2 = s0.vy - nx;
    prim->x3 = s0.vx - ny;
    prim->y3 = s0.vy + nx;
    tex = (u16 *)((u8 *)gTexInfo + f->tex);
    *(u32 *)&prim->u0 = *(u32 *)tex;
    *(u32 *)&prim->u1 = *(u32 *)(tex + 18);
    *(u16 *)&prim->u2 = tex[4];
    *(u16 *)&prim->u3 = tex[6];
    if (gOtz < 0x58) {
        gOtz = 0x58;
    }
    AddPrim(gCurOt + (gOtz >> 3), gNextRawFT4++);
}
