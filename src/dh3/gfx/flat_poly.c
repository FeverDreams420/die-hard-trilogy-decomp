#include "common.h"
#include "psyq/libgte.h"
#include "dh3/game_types.h"
#include "dh3/game.h"
#include "dh3/engine/sound.h"
#include "dh3/gfx/flat_poly.h"
#include "dh3/gfx/matrix.h"
#include "dh3/gfx/transform.h"
#include "dh3/ui/results.h"

s16 gMaxVertexDist = 0;

s16 gMinVertexDist = 0x1000;

typedef struct {
    u16 unk0;
    u16 unk2;
    s16 unk4;
    s16 unk6;
} Unk8005F790;

void func_8005F790(p)
Unk8005F790 *p;
{
    if (p != (Unk8005F790 *)-1) {
        p->unk6 = (p->unk0 + p->unk2) & 3;
    }
}

s16 getVertexLength(SVECTOR *v) {
    if (v == (SVECTOR *)-1) {
        return -1;
    }
    return vecLength(v);
}

extern s16 gMaxVertexDist;
extern s16 gMinVertexDist;

#define DEPTH_RANGE(vp)                 \
    n = getVertexLength(vp);              \
    if (n != -1) {                      \
        if (n < gMinVertexDist) {           \
            gMinVertexDist = n;             \
        }                               \
        if (gMaxVertexDist < n) {           \
            gMaxVertexDist = n;             \
        }                               \
    }

void shadeFlatMesh(Unk8005F7EC *m) {
    Unk8005F7EC_Prim *p;
    s16 n;

    gMaxVertexDist = 0;
    gMinVertexDist = 0x1000;
    for (p = m->prims; p->drawFunc != 0; p++) {
        DEPTH_RANGE(p->v[0]);
        DEPTH_RANGE(p->v[1]);
        DEPTH_RANGE(p->v[2]);
        DEPTH_RANGE(p->v[3]);
    }
    for (p = m->prims; p->drawFunc != 0; p++) {
        func_8005F790(p->v[0], gMaxVertexDist, gMinVertexDist);
        func_8005F790(p->v[1], gMaxVertexDist, gMinVertexDist);
        func_8005F790(p->v[2], gMaxVertexDist, gMinVertexDist);
        func_8005F790(p->v[3], gMaxVertexDist, gMinVertexDist);
    }
}

extern s16 gTextOt;

void drawFlatMeshGradient(Unk8005F7EC_Prim *p, s32 x, s32 y, SVECTOR *rot, s32 size, u8 *a, u8 *b) {
    VECTOR scale;
    POLY_F3 *f3;
    POLY_F4 *f4;
    DR_MODE *mode;

    gDrawStep;
    if ((u32)((u8 *)gNextPrim - gPrimStart) >= 0xD800 - ((Unk8005F7EC *)p)->count * 24 || gDrawView == 7) {
        gTextOt = 0;
        return;
    }
    scale.vx = scale.vy = scale.vz = (s16)size;
    gTempVec.vx = (s16)x - gScreenCenterX;
    gTempVec.vy = (s16)y - (gScreenCenterY + gScreenOffsetY);
    gTempVec.vz = 0x100;
    PushMatrix();
    p = ((Unk8005F7EC *)p)->prims;
    TransMatrix(&gTempMatrix, &gTempVec);
    SetTransMatrix(&gTempMatrix);
    rotMatrixYZX(rot, &gTempMatrix);
    ScaleMatrix(&gTempMatrix, &scale);
    SetRotMatrix(&gTempMatrix);
    for (; p->drawFunc != 0; p++) {
        if (p->pad12 & 2) {
            f3 = gNextPrim;
            RotTransPers3(p->v[2], p->v[1], p->v[0], (s32 *)&f3->x0, (s32 *)&f3->x1, (s32 *)&f3->x2, &gGteP, &gGteFlag);
            *(u32 *)&f3->r0 = *(u32 *)a;
            SetPolyF3(f3);
            AddPrim(gCurOt + gTextOt, f3++);
            gNextPrim = f3;
        } else {
            f4 = gNextPrim;
            RotTransPers4(p->v[3], p->v[2], p->v[1], p->v[0], (s32 *)&f4->x0, (s32 *)&f4->x1, (s32 *)&f4->x3, (s32 *)&f4->x2, &gGteP, &gGteFlag);
            *(u32 *)&f4->r0 = *(u32 *)a;
            SetPolyF4(f4);
            AddPrim(gCurOt + gTextOt, f4++);
            gNextPrim = f4;
        }
    }
    mode = gNextPrim;
    SetDrawMode(mode, 1, 1, gTexInfo[16].tpage1, 0);
    AddPrim(gCurOt + gTextOt, mode++);
    gNextPrim = mode;
    gTextOt = 0;
    PopMatrix();
}

extern s16 gTextOt;

void drawFlatMeshAt(Unk8005F7EC_Prim *p, s16 x, s16 y, s16 z, SVECTOR *rot, u8 *col) {
    VECTOR scale;
    POLY_F3 *f3;
    POLY_F4 *f4;
    DR_MODE *mode;

    if ((u32)((u8 *)gNextPrim - gPrimStart) < 0xD800 - ((Unk8005F7EC *)p)->count * 24) {
        gTempVec.vx = x - 0xA0;
        gTempVec.vy = y - 0x78;
        gTempVec.vz = z;
        TransMatrix(&gTempMatrix, &gTempVec);
        p = ((Unk8005F7EC *)p)->prims;
        SetTransMatrix(&gTempMatrix);
        rotMatrixYZX(rot, &gTempMatrix);
        SetRotMatrix(&gTempMatrix);
        for (; p->drawFunc != 0; p++) {
            if (p->pad12 & 2) {
                f3 = gNextPrim;
                RotTransPers3(p->v[2], p->v[1], p->v[0], (s32 *)&f3->x0, (s32 *)&f3->x1, (s32 *)&f3->x2, &gGteP, &gGteFlag);
                f3->r0 = col[0];
                f3->g0 = col[1];
                f3->b0 = col[2];
                SetPolyF3(f3);
                AddPrim(gCurOt + gTextOt, f3++);
                gNextPrim = f3;
            } else {
                f4 = gNextPrim;
                RotTransPers4(p->v[3], p->v[2], p->v[1], p->v[0], (s32 *)&f4->x0, (s32 *)&f4->x1, (s32 *)&f4->x3, (s32 *)&f4->x2, &gGteP, &gGteFlag);
                f4->r0 = col[0];
                f4->g0 = col[1];
                f4->b0 = col[2];
                SetPolyF4(f4);
                AddPrim(gCurOt + gTextOt, f4++);
                gNextPrim = f4;
            }
        }
        mode = gNextPrim;
        SetDrawMode(mode, 1, 1, gTexInfo[16].tpage1, 0);
        AddPrim(gCurOt + gTextOt, mode++);
        gNextPrim = mode;
        gTextOt = 0;
    }
}

void playBigCrash(void *p) {
    playCrashSound(p, 2);
    playSoundAtPos(0x10, p);
    playSoundAtPos(0x10, p);
    playSoundWide(0x11);
    gSoundReq.pan = 0x400;
    gSoundReq.pitchExtra = 0;
    gSoundReq.volume = 0xFFF;
    gSoundReq.pitch = 0x100;
    gSoundReq.sound = 0x10;
    playSound(&gSoundReq, 0);
    gSoundReq.pan = 0xC00;
    gSoundReq.pitch = 200;
    playSound(&gSoundReq, 0);
}
