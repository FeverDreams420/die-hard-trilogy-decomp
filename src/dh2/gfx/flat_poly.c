#include "common.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "dh2/game_types.h"
#include "dh2/game.h"
#include "dh2/texture.h"
#include "dh2/gfx/flat_poly.h"
#include "dh2/gfx/matrix.h"
#include "dh2/gfx/transform.h"

s16 gMaxVertexDist = 0;

s16 gMinVertexDist = 0x1000;

INCLUDE_SDATA("asm/dh2/nonmatchings/gfx/flat_poly", D_800B6674);

INCLUDE_SDATA("asm/dh2/nonmatchings/gfx/flat_poly", D_800B667C);

INCLUDE_SDATA("asm/dh2/nonmatchings/gfx/flat_poly", D_800B6684);

void setVertexBand(SVECTOR *v, s16 a, s16 b) {
    s16 n;

    if (v != (SVECTOR *)-1) {
        n = ((s16)(vecLength(v) - b) << 2) / (a - b);
        if (n < 0) {
            n = 0;
        }
        if (n >= 4) {
            n = 3;
        }
        v->pad = n;
    }
}

s16 getVertexDist(SVECTOR *v) {
    if (v == (SVECTOR *)-1) {
        return -1;
    }
    return vecLength(v);
}

extern s16 gMaxVertexDist;
extern s16 gMinVertexDist;

#define DEPTH_RANGE(vp)                 \
    n = getVertexDist(vp);              \
    if (n != -1) {                      \
        if (n < gMinVertexDist) {           \
            gMinVertexDist = n;             \
        }                               \
        if (gMaxVertexDist < n) {           \
            gMaxVertexDist = n;             \
        }                               \
    }

void shadeFlatMesh(Unk8005D608 *m) {
    Unk80020030_Prim *p;
    s16 n;

    if (m != NULL) {
        gMaxVertexDist = 0;
        gMinVertexDist = 0x1000;
        for (p = m->prims; p->drawFunc != 0; p++) {
            DEPTH_RANGE(p->v[0]);
            DEPTH_RANGE(p->v[1]);
            DEPTH_RANGE(p->v[2]);
            DEPTH_RANGE(p->v[3]);
        }
        for (p = m->prims; p->drawFunc != 0; p++) {
            setVertexBand(p->v[0], gMaxVertexDist, gMinVertexDist);
            setVertexBand(p->v[1], gMaxVertexDist, gMinVertexDist);
            setVertexBand(p->v[2], gMaxVertexDist, gMinVertexDist);
            setVertexBand(p->v[3], gMaxVertexDist, gMinVertexDist);
        }
    }
}

typedef struct {
    s16 dispBuffer;
    s16 drawEnv;
    s16 pad4[6];
} Unk800B61FC;

typedef struct {
    s16 w;
    s16 h;
    u8 pad4[0x6C];
} Unk801F9888;

typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 pad;
} Unk800B74E8;

extern Unk800B74E8 gGradient[];
extern Unk801F9888 D_801F9888[];
extern volatile s16 gDrawStep;
extern s16 gProjDist;
extern s16 gCrosshairSemi;

void drawFlatMeshGradient(prim, x, y, pos, scale, c0, c1, otz)
    Unk80020030_Prim *prim;
    s16 x;
    s16 y;
    SVECTOR *pos;
    s16 scale;
    u8 *c0;
    u8 *c1;
    s16 otz;
{
    VECTOR sv;
    POLY_G3 *g3;
    POLY_G4 *g4;
    DR_MODE *mode;
    s16 k = gDrawStep + 1;
    s16 i;
    s16 t;
    s16 w;
    s16 h;
    s32 n;

    if ((u8 *)gNextPrim - gPrimStart < 0xD804 - ((Unk8005D608 *)prim)->count * 36) {
        i = 3;
        do {
            t = i * 0x555;
            gGradient[i].r = lerp12(c0[0], c1[0], t);
            gGradient[i].g = lerp12(c0[1], c1[1], t);
            gGradient[i].b = lerp12(c0[2], c1[2], t);
        } while (i--);
        if (((Unk800B61FC *)gDrawSteps)[k].dispBuffer == -1) {
            k = 0;
        }
        w = D_801F9888[((Unk800B61FC *)gDrawSteps)[k].drawEnv].w;
        h = D_801F9888[((Unk800B61FC *)gDrawSteps)[k].drawEnv].h;
        sv.vx = sv.vy = sv.vz = scale;
        gTempVec.vx = x - (w >> 1);
        gTempVec.vy = y - (h >> 1);
        gTempVec.vz = gProjDist;
        prim = ((Unk8005D608 *)prim)->prims;
        PushMatrix();
        TransMatrix(&gTempMatrix, &gTempVec);
        SetTransMatrix(&gTempMatrix);
        rotMatrixYZX(pos, &gTempMatrix);
        scaleViewMatrix(&gTempMatrix);
        ScaleMatrix(&gTempMatrix, &sv);
        SetRotMatrix(&gTempMatrix);
        for (; prim->drawFunc != 0; prim++) {
            if (prim->pad12 & 2) {
                g3 = gNextPrim;
                RotTransPers3(prim->v[2], prim->v[1], prim->v[0], (s32 *)&g3->x0, (s32 *)&g3->x1, (s32 *)&g3->x2, &gGteP, &gGteFlag);
                if (!(gGteFlag & 0xFFFE0000)) {
                    n = prim->v[2]->pad;
                    g3->r0 = gGradient[n].r;
                    g3->g0 = gGradient[n].g;
                    g3->b0 = gGradient[n].b;
                    n = prim->v[1]->pad;
                    g3->r1 = gGradient[n].r;
                    g3->g1 = gGradient[n].g;
                    g3->b1 = gGradient[n].b;
                    n = prim->v[0]->pad;
                    g3->r2 = gGradient[n].r;
                    g3->g2 = gGradient[n].g;
                    g3->b2 = gGradient[n].b;
                    SetPolyG3(g3);
                    SetSemiTrans(g3, gCrosshairSemi);
                    AddPrim(gCurOt + (otz >> 3), g3++);
                    gNextPrim = g3;
                }
            } else {
                g4 = gNextPrim;
                RotTransPers4(prim->v[3], prim->v[2], prim->v[1], prim->v[0], (s32 *)&g4->x0, (s32 *)&g4->x1, (s32 *)&g4->x3, (s32 *)&g4->x2, &gGteP, &gGteFlag);
                if (!(gGteFlag & 0xFFFE0000)) {
                    n = prim->v[3]->pad;
                    g4->r0 = gGradient[n].r;
                    g4->g0 = gGradient[n].g;
                    g4->b0 = gGradient[n].b;
                    n = prim->v[2]->pad;
                    g4->r1 = gGradient[n].r;
                    g4->g1 = gGradient[n].g;
                    g4->b1 = gGradient[n].b;
                    n = prim->v[0]->pad;
                    g4->r2 = gGradient[n].r;
                    g4->g2 = gGradient[n].g;
                    g4->b2 = gGradient[n].b;
                    n = prim->v[1]->pad;
                    g4->r3 = gGradient[n].r;
                    g4->g3 = gGradient[n].g;
                    g4->b3 = gGradient[n].b;
                    SetPolyG4(g4);
                    SetSemiTrans(g4, gCrosshairSemi);
                    AddPrim(gCurOt + (otz >> 3), g4++);
                    gNextPrim = g4;
                }
            }
        }
        mode = gNextPrim;
        SetDrawMode(mode, 1, 1, gTexInfo[16].tpage1, 0);
        setaddr(mode, getaddr(gCurOt + (otz >> 3)));
        setaddr(gCurOt + (otz >> 3), mode);
        mode++;
        gNextPrim = mode;
        PopMatrix();
        gCrosshairSemi = 1;
    }
}

void drawFlatMeshAt(Unk80020030_Prim *p, s16 x, s16 y, s16 z, SVECTOR *rot, u8 *col) {
    VECTOR scale;
    POLY_F3 *f3;
    POLY_F4 *f4;
    DR_MODE *mode;

    if ((u8 *)gNextPrim - gPrimStart < 0xD804 - ((Unk8005D608 *)p)->count * 24) {
        gTempVec.vx = x - 0xA0;
        gTempVec.vy = y - 0x8F;
        gTempVec.vz = z;
        TransMatrix(&gTempMatrix, &gTempVec);
        p = ((Unk8005D608 *)p)->prims;
        SetTransMatrix(&gTempMatrix);
        rotMatrixYZX(rot, &gTempMatrix);
        scaleViewMatrix(&gTempMatrix);
        SetRotMatrix(&gTempMatrix);
        for (; p->drawFunc != 0; p++) {
            if (p->pad12 & 2) {
                f3 = gNextPrim;
                RotTransPers3(p->v[2], p->v[1], p->v[0], (s32 *)&f3->x0, (s32 *)&f3->x1, (s32 *)&f3->x2, &gGteP, &gGteFlag);
                if (!(gGteFlag & 0xFFFE0000)) {
                    f3->r0 = col[0];
                    f3->g0 = col[1];
                    f3->b0 = col[2];
                    SetPolyF3(f3);
                    AddPrim(gCurOt + 2, f3++);
                    gNextPrim = f3;
                }
            } else {
                f4 = gNextPrim;
                RotTransPers4(p->v[3], p->v[2], p->v[1], p->v[0], (s32 *)&f4->x0, (s32 *)&f4->x1, (s32 *)&f4->x3, (s32 *)&f4->x2, &gGteP, &gGteFlag);
                if (!(gGteFlag & 0xFFFE0000)) {
                    f4->r0 = col[0];
                    f4->g0 = col[1];
                    f4->b0 = col[2];
                    SetPolyF4(f4);
                    AddPrim(gCurOt + 2, f4++);
                    gNextPrim = f4;
                }
            }
        }
        mode = gNextPrim;
        SetDrawMode(mode, 1, 1, gTexInfo[16].tpage1, 0);
        setaddr(mode, getaddr(gCurOt + 2));
        setaddr(gCurOt + 2, mode);
        mode++;
        gNextPrim = mode;
    }
}
