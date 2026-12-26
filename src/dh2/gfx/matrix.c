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

MATRIX *func_80026E04(SVECTOR *r, MATRIX *m) {
    s16 cx, sx, cy, sy, cz, sz;
    s16 cxsy, sxsy;

    cx = D_800982E4[(-(u16)r->vx + 0x400) & 0xFFF];
    sy = D_800982E4[-(u16)r->vy & 0xFFF];
    sx = D_800982E4[-(u16)r->vx & 0xFFF];
    cxsy = (cx * sy) >> 12;
    sxsy = (sx * sy) >> 12;
    cy = D_800982E4[(-(u16)r->vy + 0x400) & 0xFFF];
    cz = D_800982E4[(-(u16)r->vz + 0x400) & 0xFFF];
    sz = D_800982E4[-(u16)r->vz & 0xFFF];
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

MATRIX *func_8002702C(SVECTOR *r, MATRIX *m) {
    s16 cx, sx, cy, sy, cz, sz;
    u16 ax, ay, az;
    s32 cxsy, cxcy, sxsy, sxcy;

    ax = r->vx;
    ay = r->vy;
    cx = D_800982E4[(ax + 0x400) & 0xFFF];
    sy = D_800982E4[ay & 0xFFF];
    cxsy = cx * sy;
    cy = D_800982E4[(ay + 0x400) & 0xFFF];
    cxcy = cx * cy;
    sx = D_800982E4[ax & 0xFFF];
    sxsy = sx * sy;
    sxcy = sx * cy;
    az = r->vz;
    cz = D_800982E4[(az + 0x400) & 0xFFF];
    sz = D_800982E4[az & 0xFFF];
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
    cx = D_800982E4[(ax + 0x400) & 0xFFF];
    sy = D_800982E4[-ay & 0xFFF];
    cxsy = cx * sy;
    cy = D_800982E4[(-ay + 0x400) & 0xFFF];
    cxcy = cx * cy;
    sx = D_800982E4[ax & 0xFFF];
    sxsy = sx * sy;
    sxcy = sx * cy;
    az = r->vz;
    cz = D_800982E4[(az + 0x400) & 0xFFF];
    sz = D_800982E4[az & 0xFFF];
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

MATRIX *func_80027444(SVECTOR *rot, MATRIX *m) {
    u16 ax, ay, az;
    s16 cx, sx, cy, sy, cz, sz;
    s32 sxsy, sxcy;

    ax = rot->vx;
    ay = rot->vy;
    sx = D_800982E4[ax & 0xFFF];
    sy = D_800982E4[ay & 0xFFF];
    sxsy = sx * sy;
    cy = D_800982E4[(ay + 0x400) & 0xFFF];
    sxcy = sx * cy;
    az = rot->vz;
    cz = D_800982E4[(az + 0x400) & 0xFFF];
    sz = D_800982E4[az & 0xFFF];
    cx = D_800982E4[(ax + 0x400) & 0xFFF];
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

MATRIX *func_80027674(SVECTOR *rot, MATRIX *m) {
    u16 ax, ay, az;
    s16 cx, sx, cy, sy, cz, sz;
    s32 sxsy, sxcy;

    ax = rot->vx;
    ay = rot->vy;
    sx = D_800982E4[ax & 0xFFF];
    sy = D_800982E4[ay & 0xFFF];
    sxsy = sx * sy;
    cy = D_800982E4[(ay + 0x400) & 0xFFF];
    sxcy = sx * cy;
    az = rot->vz;
    cz = D_800982E4[(az + 0x400) & 0xFFF];
    sz = D_800982E4[az & 0xFFF];
    cx = D_800982E4[(ax + 0x400) & 0xFFF];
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

MATRIX *func_80027898(SVECTOR *r, MATRIX *m) {
    s16 cx, sx, sy, sz;
    s32 cy, cz;
    u16 ax, ay, az;
    s32 cxsy, sxsy;

    ax = r->vx;
    ay = r->vy;
    cx = D_800982E4[(ax + 0x400) & 0xFFF];
    sy = D_800982E4[ay & 0xFFF];
    cxsy = cx * sy;
    sx = D_800982E4[ax & 0xFFF];
    sxsy = sx * sy;
    az = r->vz;
    cy = D_800982E4[(ay + 0x400) & 0xFFF];
    cz = D_800982E4[(az + 0x400) & 0xFFF];
    sz = D_800982E4[az & 0xFFF];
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

void func_80027AB4(Unk8002B728_Face *f) {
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

    RotTrans(f->v[0], &a, &D_800B7198);
    RotTrans(f->v[3], &b, &D_800B7198);
    half = func_80025634(f->v[0], f->v[1]) >> 1;
    if (D_800B7198 & ~0x1FFF) {
        return;
    }
    if (a.vz < 0x80 || b.vz < 0x80) {
        return;
    }
    if (a.vz < func_80025B40(a.vx / 2)) {
        return;
    }
    x = D_800B71C0 * a.vx / a.vz + D_800B6BD8;
    if (x > 0x3C0) {
        return;
    }
    if (x < -0x140) {
        return;
    }
    s0.vx = x;
    x = D_800B71C0 * a.vy / a.vz + D_800B6BE0;
    s0.vy = x;
    x = D_800B71C0 * b.vx / b.vz + D_800B6BD8;
    s1.vx = x;
    if (x > 0x3C0) {
        return;
    }
    if (x < -0x140) {
        return;
    }
    x = D_800B71C0 * b.vy / b.vz + D_800B6BE0;
    s1.vy = x;
    dx = b.vx - a.vx;
    dy = b.vy - a.vy;
    D_800B6F30 = a.vz >> 2;
    len = SquareRoot0(dx * dx + dy * dy);
    if (len == 0 || D_800B6F30 == 0) {
        return;
    }
    nx = dx * D_800B71C0 * half / (len * D_800B6F30);
    ny = dy * D_800B71C0 * half / (len * D_800B6F30);
    prim = (POLY_FT4 *)D_800B6B90;
    prim->x0 = s1.vx + ny;
    prim->y0 = s1.vy - nx;
    prim->x1 = s1.vx - ny;
    prim->y1 = s1.vy + nx;
    prim->x2 = s0.vx + ny;
    prim->y2 = s0.vy - nx;
    prim->x3 = s0.vx - ny;
    prim->y3 = s0.vy + nx;
    tex = (u16 *)((u8 *)D_8015EB78 + f->tex);
    *(u32 *)&prim->u0 = *(u32 *)tex;
    *(u32 *)&prim->u1 = *(u32 *)(tex + 18);
    *(u16 *)&prim->u2 = tex[4];
    *(u16 *)&prim->u3 = tex[6];
    if (D_800B6F30 < 0x58) {
        D_800B6F30 = 0x58;
    }
    AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
}
