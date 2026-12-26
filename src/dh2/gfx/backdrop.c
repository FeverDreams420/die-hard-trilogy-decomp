#include "common.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "dh2/dh2.h"
#include "dh2/psyq.h"
#include "dh2/game.h"
#include "dh2/gfx/backdrop.h"
#include "dh2/gfx/matrix.h"

extern SVECTOR D_80096F48[4];
extern SVECTOR D_80096F68[2];

void func_800466B4(DVECTOR *p) {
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

extern SVECTOR D_80096F48[];

void func_80046764(void) {
    SVECTOR v[4];
    POLY_G4 *p = D_800B7140;
    s16 i;

    if ((u8 *)p - D_800B70A8 > 0xD7DB) {
        return;
    }
    D_800B72E8.vy = D_800B6E90.vy;
    D_800B72E8.vx = 0;
    D_800B72E8.vz = 0;
    PushMatrix();
    setViewRotation(&D_800B72E8, &D_801F9644);
    i = 3;
    do {
        ApplyMatrix(&D_801F9644, &D_80096F48[i], &D_801C9980);
        v[i].vx = D_801C9980.vx;
        v[i].vy = D_801C9980.vy;
        v[i].vz = D_801C9980.vz;
    } while (i--);
    func_80085EA0(&D_801F9644, &D_80093A3C);
    SetRotMatrix(&D_80169F78);
    SetTransMatrix(&D_801F9644);
    RotTransPers4(&v[0], &v[1], &v[2], &v[3], (s32 *)&p->x0, (s32 *)&p->x1, (s32 *)&p->x3, (s32 *)&p->x2, &D_800B6A90, &D_800B7198);
    PopMatrix();
    func_800466B4((DVECTOR *)&p->x0);
    func_800466B4((DVECTOR *)&p->x1);
    func_800466B4((DVECTOR *)&p->x2);
    func_800466B4((DVECTOR *)&p->x3);
    p->r3 = D_800B63B4;
    p->g3 = D_800B63B6;
    p->b3 = D_800B63B8;
    p->r2 = D_800B63B4;
    p->g2 = D_800B63B6;
    p->b2 = D_800B63B8;
    p->r1 = 0x50;
    p->g1 = 0x20;
    p->b1 = 0x32;
    p->r0 = 0x50;
    p->g0 = 0x20;
    p->b0 = 0x32;
    SetPolyG4(p);
    AddPrim(D_800B7018 + 0x3FE, p++);
    D_800B7140 = p;
}

void func_800469A8(void) {
    SVECTOR v[4];
    POLY_G4 *prim = D_800B7140;
    s16 i;

    if ((u8 *)prim - D_800B70A8 < 0xD7DC) {
        if (D_800B7430 == 6) {
            D_80096F68[0].vy = 0x400;
            D_80096F68[1].vy = 0x400;
        } else {
            D_80096F68[0].vy = -0x400;
            D_80096F68[1].vy = -0x400;
            D_80096F68[0].vy = 0x200;
            D_80096F68[1].vy = 0x200;
        }
        D_800B72E8.vy = D_800B6E90.vy;
        D_800B72E8.vx = 0;
        D_800B72E8.vz = 0;
        PushMatrix();
        setViewRotation(&D_800B72E8, &D_801F9644);
        i = 1;
        do {
            ApplyMatrix(&D_801F9644, &D_80096F68[i], &D_801C9980);
            v[i].vx = D_801C9980.vx;
            v[i].vy = D_801C9980.vy;
            v[i].vz = D_801C9980.vz;
        } while (i--);
        func_80085EA0(&D_801F9644, &D_80093A3C);
        SetRotMatrix(&D_80169F78);
        SetTransMatrix(&D_801F9644);
        RotTransPers(&v[0], (s32 *)&prim->x0, &D_800B6A90, &D_800B7198);
        RotTransPers(&v[1], (s32 *)&prim->x1, &D_800B6A90, &D_800B7198);
        if (prim->y0 < 0) {
            prim->y0 = 0;
        }
        if (prim->y1 < 0) {
            prim->y1 = 0;
        }
        prim->x2 = 0;
        prim->y2 = D_800B71C8;
        prim->x3 = 0x200;
        prim->y3 = D_800B71C8;
        func_800466B4((DVECTOR *)&prim->x0);
        func_800466B4((DVECTOR *)&prim->x1);
        func_800466B4((DVECTOR *)&prim->x2);
        func_800466B4((DVECTOR *)&prim->x3);
        PopMatrix();
        prim->r3 = 0xFF;
        prim->g3 = 0xFF;
        prim->b3 = 0xFF;
        prim->r2 = 0xFF;
        prim->g2 = 0xFF;
        prim->b2 = 0xFF;
        prim->r1 = 0x3C;
        prim->g1 = 0x3C;
        prim->b1 = 0x3C;
        prim->r0 = 0x3C;
        prim->g0 = 0x3C;
        prim->b0 = 0x3C;
        SetPolyG4(prim);
        AddPrim(D_800B7018 + 0x3FF, prim);
        prim++;
        D_800B7140 = prim;
    }
}

INCLUDE_DATA("asm/dh2/nonmatchings/gfx/backdrop", D_80096F48);

INCLUDE_DATA("asm/dh2/nonmatchings/gfx/backdrop", D_80096F68);
