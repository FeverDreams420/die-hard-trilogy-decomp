#include "common.h"
#include "gte.h"
#include "psyq/libgpu.h"
#include "dh1/prim.h"
#include "dh1/psyq.h"
#include "dh1/gfx/draw.h"
#include "dh1/gfx/gte.h"
#include "dh1/gfx/model.h"
#include "dh1/object/scenery.h"

/*
 * The C for the port. In the original these functions are hand-written
 * assembly; the matching build links splat's copy (the hasm segment in
 * config/dh1.yaml).
 */

extern void *D_800A3154;
extern int lerp12(s32 a, s32 b, s32 t);

s32 gteMaxSz3(void) {
    s32 z, z1, z2;

    gte_read_sz1(z);
    gte_read_sz2(z1);
    gte_read_sz3(z2);
    if (z < z1) {
        z = z1;
    }
    if (z < z2) {
        z = z2;
    }
    return z >> 3;
}

s32 func_80029334(void) {
    s32 z, z1, z2;

    gte_read_sz1(z);
    gte_read_sz2(z1);
    gte_read_sz3(z2);
    if (z1 < z) {
        z = z1;
    }
    if (z2 < z) {
        z = z2;
    }
    return z >> 3;
}

s32 func_8002936C(void) {
    s32 z, z1, z2;

    gte_read_sz1(z);
    gte_read_sz2(z1);
    gte_read_sz3(z2);
    if (z < z1) {
        z = z1;
    }
    if (z < z2) {
        z = z2;
    }
    return z >> 2;
}

s32 gteMaxSz4(void) {
    s32 z, z1, z2, z3;

    gte_read_sz0(z);
    gte_read_sz1(z1);
    gte_read_sz2(z2);
    gte_read_sz3(z3);
    if (z < z1) {
        z = z1;
    }
    if (z < z2) {
        z = z2;
    }
    if (z < z3) {
        z = z3;
    }
    return z >> 3;
}

s32 gteMinSz4(void) {
    s32 z, z1, z2, z3;

    gte_read_sz0(z);
    gte_read_sz1(z1);
    gte_read_sz2(z2);
    gte_read_sz3(z3);
    if (z1 < z) {
        z = z1;
    }
    if (z2 < z) {
        z = z2;
    }
    if (z3 < z) {
        z = z3;
    }
    return z >> 3;
}

s32 func_8002943C(void) {
    s32 z, z1, z2, z3;

    gte_read_sz0(z);
    gte_read_sz1(z1);
    gte_read_sz2(z2);
    gte_read_sz3(z3);
    if (z < z1) {
        z = z1;
    }
    if (z < z2) {
        z = z2;
    }
    if (z < z3) {
        z = z3;
    }
    return z >> 2;
}

void func_80029488(Unk80022D60_Face *f) {
    Unk8002CE64_Prim *p;
    u32 *ot;
    u32 *tex;
    s32 xy0;
    s32 z, z1, z2, z3;

    gte_ldv3(f->v[3], f->v[2], f->v[1]);
    gte_rtpt();
    gte_read_sxy0(xy0);
    gte_ldv0(f->v[0]);
    gte_rtps();
    p = D_800A30A4;
    p->xy0 = xy0;
    gte_read_sxy0(p->xy1);
    gte_read_sxy1(p->xy3);
    gte_read_sxy2(p->xy2);
    gte_read_sz0(z);
    gte_read_sz1(z1);
    gte_read_sz2(z2);
    gte_read_sz3(z3);
    if (z < z1) {
        z = z1;
    }
    if (z < z2) {
        z = z2;
    }
    if (z < z3) {
        z = z3;
    }
    ot = gCurOt + (z >> 3);
    tex = (u32 *)((u8 *)D_800A3154 + (s16)f->tex);
    p->tag = *ot;
    *ot = (u32)p;
    *(u32 *)&p->r0 = *(u32 *)D_800A2A34;
    ((u8 *)ot)[3] = 9;
    setlen(p, 9);
    setcode(p, 0x2C);
    *(u32 *)&p->uv0 = tex[0];
    *(u32 *)&p->uv1 = tex[1];
    *(u32 *)&p->uv2 = tex[2];
    *(u32 *)&p->uv3 = tex[3];
    D_800A30A4 = p + 1;
}

void func_800295B8(Unk80022D60_Face *f) {
    Unk8002CE64_Prim *p;
    u32 *ot;
    u32 *tex;
    s32 xy0;
    s32 z, z1, z2, z3;

    gte_ldv3(f->v[3], f->v[2], f->v[1]);
    gte_rtpt();
    gte_read_sxy0(xy0);
    gte_ldv0(f->v[0]);
    gte_rtps();
    if (func_800711DC() <= 0) {
        return;
    }
    p = D_800A30A4;
    p->xy0 = xy0;
    gte_read_sxy0(p->xy1);
    gte_read_sxy1(p->xy3);
    gte_read_sxy2(p->xy2);
    gte_read_sz0(z);
    gte_read_sz1(z1);
    gte_read_sz2(z2);
    gte_read_sz3(z3);
    if (z < z1) {
        z = z1;
    }
    if (z < z2) {
        z = z2;
    }
    if (z < z3) {
        z = z3;
    }
    ot = gCurOt + (z >> 3);
    tex = (u32 *)((u8 *)D_800A3154 + (s16)f->tex);
    p->tag = *ot;
    *ot = (u32)p;
    *(u32 *)&p->r0 = *(u32 *)D_800A2A34;
    ((u8 *)ot)[3] = 9;
    setlen(p, 9);
    setcode(p, 0x2C);
    *(u32 *)&p->uv0 = tex[0];
    *(u32 *)&p->uv1 = tex[1];
    *(u32 *)&p->uv2 = tex[2];
    *(u32 *)&p->uv3 = tex[3];
    D_800A30A4 = p + 1;
}

int lerp12(s32 a, s32 b, s32 t) {
    return (t * b + a * (0x1000 - t)) >> 12;
}
