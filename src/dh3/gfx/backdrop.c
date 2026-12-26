#include "common.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "dh3/game.h"
#include "dh3/gfx/matrix.h"

void func_8006DB6C(DVECTOR *p) {
    s16 dx = 0xA0 - p->vx;
    s16 dy = 0x78 - p->vy;

    SquareRoot0(dx * dx + dy * dy);
    if (p->vy < -0x100) {
        p->vy = -0x100;
    }
    if (p->vx < -0x80) {
        p->vx = -0x80;
    }
    if (p->vx > 0x280) {
        p->vx = 0x280;
    }
}

extern SVECTOR D_800939F4[];

void func_8006DC1C(void) {
    POLY_G4 *p;
    SVECTOR v[4];
    s16 i;

    p = D_800B63AC;
    D_800B6594.vy = D_800B6126;
    D_800B6594.vx = 0;
    D_800B6594.vz = 0;
    i = 3;
    PushMatrix();
    setViewRotation(&D_800B6594, &D_801FA428);
    do {
        ApplyMatrix(&D_801FA428, &D_800939F4[i], &D_801CA274);
        v[i].vx = D_801CA274.vx;
        v[i].vy = D_801CA274.vy;
        v[i].vz = D_801CA274.vz;
    } while (i--);
    func_80084978(&D_801FA428, &D_80091BA8);
    SetRotMatrix(&D_801981D4);
    SetTransMatrix(&D_801FA428);
    RotTransPers4(&v[0], &v[1], &v[2], &v[3], (s32 *)&p->x0, (s32 *)&p->x1, (s32 *)&p->x3, (s32 *)&p->x2,
                  &D_800B5CFC, &D_800B642C);
    PopMatrix();
    func_8006DB6C((DVECTOR *)&p->x0);
    func_8006DB6C((DVECTOR *)&p->x1);
    func_8006DB6C((DVECTOR *)&p->x2);
    func_8006DB6C((DVECTOR *)&p->x3);
    p->r3 = 0;
    p->g3 = 0;
    p->b3 = 0;
    p->r2 = 0;
    p->g2 = 0;
    p->b2 = 0;
    p->r1 = 0x3E;
    p->g1 = 0;
    p->b1 = 0;
    p->r0 = 0x3E;
    p->g0 = 0;
    p->b0 = 0;
    SetPolyG4(p);
    AddPrim(D_800B62CC + 0x3FF, p++);
    D_800B63AC = p;
}

INCLUDE_DATA("asm/dh3/nonmatchings/gfx/backdrop", D_800939F4);
