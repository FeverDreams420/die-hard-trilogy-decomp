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

void clampBackdropPoint(DVECTOR *p) {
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

void drawBackdrop(void) {
    SVECTOR v[4];
    POLY_G4 *p = gNextPrim;
    s16 i;

    if ((u8 *)p - gPrimStart > 0xD7DB) {
        return;
    }
    gTempPos.vy = gCameraRot.vy;
    gTempPos.vx = 0;
    gTempPos.vz = 0;
    PushMatrix();
    setViewRotation(&gTempPos, &gTempMatrix);
    i = 3;
    do {
        ApplyMatrix(&gTempMatrix, &D_80096F48[i], &gTempVec);
        v[i].vx = gTempVec.vx;
        v[i].vy = gTempVec.vy;
        v[i].vz = gTempVec.vz;
    } while (i--);
    TransMatrix(&gTempMatrix, &gZeroVec32);
    SetRotMatrix(&gViewMatrix);
    SetTransMatrix(&gTempMatrix);
    RotTransPers4(&v[0], &v[1], &v[2], &v[3], (s32 *)&p->x0, (s32 *)&p->x1, (s32 *)&p->x3, (s32 *)&p->x2, &gGteP, &gGteFlag);
    PopMatrix();
    clampBackdropPoint((DVECTOR *)&p->x0);
    clampBackdropPoint((DVECTOR *)&p->x1);
    clampBackdropPoint((DVECTOR *)&p->x2);
    clampBackdropPoint((DVECTOR *)&p->x3);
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
    AddPrim(gCurOt + 0x3FE, p++);
    gNextPrim = p;
}

void func_800469A8(void) {
    SVECTOR v[4];
    POLY_G4 *prim = gNextPrim;
    s16 i;

    if ((u8 *)prim - gPrimStart < 0xD7DC) {
        if (gLoadedLevel == 6) {
            D_80096F68[0].vy = 0x400;
            D_80096F68[1].vy = 0x400;
        } else {
            D_80096F68[0].vy = -0x400;
            D_80096F68[1].vy = -0x400;
            D_80096F68[0].vy = 0x200;
            D_80096F68[1].vy = 0x200;
        }
        gTempPos.vy = gCameraRot.vy;
        gTempPos.vx = 0;
        gTempPos.vz = 0;
        PushMatrix();
        setViewRotation(&gTempPos, &gTempMatrix);
        i = 1;
        do {
            ApplyMatrix(&gTempMatrix, &D_80096F68[i], &gTempVec);
            v[i].vx = gTempVec.vx;
            v[i].vy = gTempVec.vy;
            v[i].vz = gTempVec.vz;
        } while (i--);
        TransMatrix(&gTempMatrix, &gZeroVec32);
        SetRotMatrix(&gViewMatrix);
        SetTransMatrix(&gTempMatrix);
        RotTransPers(&v[0], (s32 *)&prim->x0, &gGteP, &gGteFlag);
        RotTransPers(&v[1], (s32 *)&prim->x1, &gGteP, &gGteFlag);
        if (prim->y0 < 0) {
            prim->y0 = 0;
        }
        if (prim->y1 < 0) {
            prim->y1 = 0;
        }
        prim->x2 = 0;
        prim->y2 = gScreenHeight;
        prim->x3 = 0x200;
        prim->y3 = gScreenHeight;
        clampBackdropPoint((DVECTOR *)&prim->x0);
        clampBackdropPoint((DVECTOR *)&prim->x1);
        clampBackdropPoint((DVECTOR *)&prim->x2);
        clampBackdropPoint((DVECTOR *)&prim->x3);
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
        AddPrim(gCurOt + 0x3FF, prim);
        prim++;
        gNextPrim = prim;
    }
}

INCLUDE_DATA("asm/dh2/nonmatchings/gfx/backdrop", D_80096F48);

INCLUDE_DATA("asm/dh2/nonmatchings/gfx/backdrop", D_80096F68);
