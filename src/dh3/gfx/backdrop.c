#include "common.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "dh3/game.h"
#include "dh3/gfx/matrix.h"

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

extern SVECTOR gBackdropVerts[];

void drawBackdrop(void) {
    POLY_G4 *p;
    SVECTOR v[4];
    s16 i;

    p = gNextPrim;
    gTempPos.vy = gCameraRotY;
    gTempPos.vx = 0;
    gTempPos.vz = 0;
    i = 3;
    PushMatrix();
    setViewRotation(&gTempPos, &gTempMatrix);
    do {
        ApplyMatrix(&gTempMatrix, &gBackdropVerts[i], &gTempVec);
        v[i].vx = gTempVec.vx;
        v[i].vy = gTempVec.vy;
        v[i].vz = gTempVec.vz;
    } while (i--);
    TransMatrix(&gTempMatrix, &gZeroVec32);
    SetRotMatrix(&gViewMatrix);
    SetTransMatrix(&gTempMatrix);
    RotTransPers4(&v[0], &v[1], &v[2], &v[3], (s32 *)&p->x0, (s32 *)&p->x1, (s32 *)&p->x3, (s32 *)&p->x2,
                  &gGteP, &gGteFlag);
    PopMatrix();
    clampBackdropPoint((DVECTOR *)&p->x0);
    clampBackdropPoint((DVECTOR *)&p->x1);
    clampBackdropPoint((DVECTOR *)&p->x2);
    clampBackdropPoint((DVECTOR *)&p->x3);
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
    AddPrim(gCurOt + 0x3FF, p++);
    gNextPrim = p;
}

SVECTOR gBackdropVerts[] = {
    {-8000, 0, 8000},
    {8000, 0, 8000},
    {8000, -2000, 8000},
    {-8000, -2000, 8000},
};

