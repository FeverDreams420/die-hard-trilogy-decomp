#include "common.h"
#include "packed_prim.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "dh3/game_types.h"
#include "dh3/game.h"
#include "dh3/engine/system.h"
#include "dh3/gfx/flat_poly.h"
#include "dh3/gfx/matrix.h"
#include "dh3/ui/text.h"

s16 func_80074910(s32);
extern s16 D_80094174[];
extern u8 *D_800B5D6C;
extern void *D_800B63AC;

MATRIX *func_8002C658(SVECTOR *r, MATRIX *m) {
    s16 cx, sx, cy, sy, cz, sz;
    s16 cxsy, sxsy;

    cx = D_80094174[(-(u16)r->vx + 0x400) & 0xFFF];
    sy = D_80094174[-(u16)r->vy & 0xFFF];
    sx = D_80094174[-(u16)r->vx & 0xFFF];
    cxsy = (cx * sy) >> 12;
    sxsy = (sx * sy) >> 12;
    cy = D_80094174[(-(u16)r->vy + 0x400) & 0xFFF];
    cz = D_80094174[(-(u16)r->vz + 0x400) & 0xFFF];
    sz = D_80094174[-(u16)r->vz & 0xFFF];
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

MATRIX *func_8002C880(SVECTOR *r, MATRIX *m) {
    s16 cx, sx, cy, sy, cz, sz;
    u16 ax, ay, az;
    s32 cxsy, cxcy, sxsy, sxcy;

    ax = r->vx;
    ay = r->vy;
    cx = D_80094174[(ax + 0x400) & 0xFFF];
    sy = D_80094174[ay & 0xFFF];
    cxsy = cx * sy;
    cy = D_80094174[(ay + 0x400) & 0xFFF];
    cxcy = cx * cy;
    sx = D_80094174[ax & 0xFFF];
    sxsy = sx * sy;
    sxcy = sx * cy;
    az = r->vz;
    cz = D_80094174[(az + 0x400) & 0xFFF];
    sz = D_80094174[az & 0xFFF];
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

MATRIX *func_8002CA84(SVECTOR *rot, MATRIX *m) {
    u16 ax, ay, az;
    s16 cx, sx, cy, sy, cz, sz;
    s32 sxsy, sxcy;

    ax = rot->vx;
    ay = rot->vy;
    sx = D_80094174[ax & 0xFFF];
    sy = D_80094174[ay & 0xFFF];
    sxsy = sx * sy;
    cy = D_80094174[(ay + 0x400) & 0xFFF];
    sxcy = sx * cy;
    az = rot->vz;
    cz = D_80094174[(az + 0x400) & 0xFFF];
    sz = D_80094174[az & 0xFFF];
    cx = D_80094174[(ax + 0x400) & 0xFFF];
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

MATRIX *func_8002CCB4(SVECTOR *r, MATRIX *m) {
    s16 cx, sx, sy, sz;
    s32 cy, cz;
    u16 ax, ay, az;
    s32 cxsy, sxsy;

    ax = r->vx;
    ay = r->vy;
    cx = D_80094174[(ax + 0x400) & 0xFFF];
    sy = D_80094174[ay & 0xFFF];
    cxsy = cx * sy;
    sx = D_80094174[ax & 0xFFF];
    sxsy = sx * sy;
    az = r->vz;
    cy = D_80094174[(ay + 0x400) & 0xFFF];
    cz = D_80094174[(az + 0x400) & 0xFFF];
    sz = D_80094174[az & 0xFFF];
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
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Unk800B853C_Ent;

typedef struct {
    Unk800B853C_Ent *ent;
} Unk800B853C;

extern Unk800B853C D_800B853C;
extern s32 D_800B8528;

void func_8002CED0(void) {
    u16 *tbl = (u16 *)D_800B604C->vals;
    s16 i;
    Unk800B853C_Ent *e;
    s16 n;

    i = 0x7F;
    do {
        e = &D_800B853C.ent[tbl[i]];
        if (e->unk2 > 0x200) {
            e->unk2 -= 2;
        }
    } while (i--);
    n = func_80074910(0x80);
    tbl[n] = func_80074910(D_800B8528);
}

void func_8002CED0(void);

void func_8002CF80(void) {
    s16 *d = (s16 *)D_800B604C->vals;
    s16 i = 0x7F;

    do {
        d[i] = func_80074910(D_800B8528);
    } while (i--);
    D_800B604C->func = func_8002CED0;
}

void func_8002CFF8(s16 *pos, s16 tex, s16 z, s16 size, s16 ang) {
    s32 c = (D_80094174[(ang + 0x200) & 0xFFF] * size) >> 12;
    s32 s = (D_80094174[(ang + 0x600) & 0xFFF] * size) >> 12;
    POLY_FT4 *p = (POLY_FT4 *)D_800B5E0C;
    Unk8018CDD4 *t;

    if ((u8 *)p - D_800B5D6C > 0x12457U) {
        return;
    }
    p->x1 = pos[0] - c;
    p->y1 = s + pos[1];
    p->x2 = c + pos[0];
    p->y2 = pos[1] - s;
    p->x3 = pos[0] - s;
    p->y3 = pos[1] - c;
    p->x0 = s + pos[0];
    p->y0 = c + pos[1];
    t = &D_8018CDD4[tex];
    *(u32 *)&p->u0 = *(u32 *)&t->u0;
    *(u32 *)&p->u1 = *(u32 *)&t->u1;
    *(u16 *)&p->u2 = *(u16 *)&t->u2;
    *(u16 *)&p->u3 = *(u16 *)&t->u3;
    D_800B5E0C = (PackedFT4 *)(p + 1);
    AddPrim(D_800B62CC + z, p);
}

void func_8002D190(s16 *pos, s16 tex, s16 z, s16 size, s16 ang) {
    s32 c = (D_80094174[(ang + 0x200) & 0xFFF] * size) >> 12;
    s32 s = (D_80094174[(ang + 0x600) & 0xFFF] * size) >> 12;
    POLY_FT4 *p = D_800B63AC;
    POLY_FT4 *prim = p;
    u16 *t;

    if ((u8 *)p - D_800B6334 > 0xD7D7U) {
        return;
    }
    p->x1 = pos[0] - c;
    p->y1 = s + pos[1];
    p->x2 = c + pos[0];
    p->y2 = pos[1] - s;
    p->x3 = pos[0] - s;
    p->y3 = pos[1] - c;
    p->x0 = s + pos[0];
    p->y0 = c + pos[1];
    t = (u16 *)&D_8018CDD4[tex];
    *(u32 *)&p->u0 = *(u32 *)t;
    *(u32 *)&p->u1 = *(u32 *)(t + 8);
    *(u16 *)&p->u2 = t[4];
    *(u16 *)&p->u3 = t[5];
    SetPolyFT4(p);
    SetSemiTrans(p, 1);
    SetShadeTex(p, 1);
    p++;
    AddPrim(D_800B62CC + z, prim);
    D_800B63AC = p;
}
