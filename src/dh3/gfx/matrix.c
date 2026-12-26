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

s16 randRange(s32);
extern s16 gSinTable[];
extern u8 *gRawFT4Start;
extern void *gNextPrim;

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

void sinkCityTask(void) {
    u16 *tbl = (u16 *)gCurTask->vals;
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
    n = randRange(0x80);
    tbl[n] = randRange(D_800B8528);
}

void sinkCityTask(void);

void sinkCityInitTask(void) {
    s16 *d = (s16 *)gCurTask->vals;
    s16 i = 0x7F;

    do {
        d[i] = randRange(D_800B8528);
    } while (i--);
    gCurTask->func = sinkCityTask;
}

void drawRotatedTile(s16 *pos, s16 tex, s16 z, s16 size, s16 ang) {
    s32 c = (gSinTable[(ang + 0x200) & 0xFFF] * size) >> 12;
    s32 s = (gSinTable[(ang + 0x600) & 0xFFF] * size) >> 12;
    POLY_FT4 *p = (POLY_FT4 *)gNextRawFT4;
    Unk8018CDD4 *t;

    if ((u8 *)p - gRawFT4Start > 0x12457U) {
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
    t = &gTexInfo[tex];
    *(u32 *)&p->u0 = *(u32 *)&t->u0;
    *(u32 *)&p->u1 = *(u32 *)&t->u1;
    *(u16 *)&p->u2 = *(u16 *)&t->u2;
    *(u16 *)&p->u3 = *(u16 *)&t->u3;
    gNextRawFT4 = (PackedFT4 *)(p + 1);
    AddPrim(gCurOt + z, p);
}

void drawRotatedSprite(s16 *pos, s16 tex, s16 z, s16 size, s16 ang) {
    s32 c = (gSinTable[(ang + 0x200) & 0xFFF] * size) >> 12;
    s32 s = (gSinTable[(ang + 0x600) & 0xFFF] * size) >> 12;
    POLY_FT4 *p = gNextPrim;
    POLY_FT4 *prim = p;
    u16 *t;

    if ((u8 *)p - gPrimStart > 0xD7D7U) {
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
    t = (u16 *)&gTexInfo[tex];
    *(u32 *)&p->u0 = *(u32 *)t;
    *(u32 *)&p->u1 = *(u32 *)(t + 8);
    *(u16 *)&p->u2 = t[4];
    *(u16 *)&p->u3 = t[5];
    SetPolyFT4(p);
    SetSemiTrans(p, 1);
    SetShadeTex(p, 1);
    p++;
    AddPrim(gCurOt + z, prim);
    gNextPrim = p;
}
