#include "common.h"
#include "psyq/libgte.h"
#include "dh3/game_types.h"
#include "dh3/game.h"
#include "dh3/effect/debris.h"
#include "dh3/engine/system.h"
#include "dh3/gfx/flat_poly.h"
#include "dh3/gfx/transform.h"

s16 randRange(s32);

int stretchY(int a, int b, int c) {
    int t;

    if (b <= 0) {
        t = (b * c) >> 12;
    } else {
        t = b >> 2;
    }
    return a + t;
}

typedef struct {
    u32 uv0;
    u32 uv1;
    u16 uv2;
    u16 uv3;
    u32 uv1b;
    u32 uv1c;
    u8 pad14[0x14];
} TexWords;

/* DebrisBurst as some functions read it: field types differ from DebrisBurst. */
typedef struct {
    VECTOR pos;
    SVECTOR p[12];
    s32 unk70;
    s32 size[12];
    s32 stretch[12];
    s16 stretchSpeed[12];
    s16 angle[12];
    s16 spin[12];
    s16 life[12];
    s16 unk134[12];
    s16 rise[12];
    u8 type[12];
} DebrisParticles;

void debrisTask(void) {
    DebrisParticles *d = (DebrisParticles *)gCurTask->vals;
    SVECTOR unused;
    s16 sxy[2];
    POLY_FT4 *p;
    s32 dx;
    s32 dz;
    s16 done = -1;
    s16 i;

    if (gDrawView == 7 || (u32)((u8 *)gNextPrim - gPrimStart) > 0xD61F) {
        return;
    }
    PushMatrix();
    gRelPos.vx = d->pos.vx - gCameraPos.vx;
    gRelPos.vy = d->pos.vy - gCameraPos.vy;
    gRelPos.vz = d->pos.vz - gCameraPos.vz;
    ApplyMatrix(&gViewMatrix, &gRelPos, &gTempVec);
    SetRotMatrix(&gViewMatrix);
    TransMatrix(&gTempMatrix, &gTempVec);
    SetTransMatrix(&gTempMatrix);
    p = gNextPrim;
    i = 12;
    while (i--) {
        if (d->life[i] != 0) {
            done = 0;
            gOtz = RotTransPers(&d->p[i], (s32 *)sxy, &gGteP, &gGteFlag);
            d->p[i].vy += d->rise[i];
            d->life[i]--;
            if (!(gGteFlag & ~0x1FFF) && gOtz >= 0x100 && gOtz <= 0x1770 && sxy[1] >= -100 && sxy[1] <= 300 && sxy[0] >= -160 && sxy[0] <= 480) {
                if (d->stretchSpeed[i] > 0) {
                    d->stretch[i] += d->stretchSpeed[i];
                    d->stretchSpeed[i] -= d->stretchSpeed[i] / 20;
                } else {
                    d->stretch[i] -= 0x20;
                }
                d->angle[i] += d->spin[i];
                dx = (gSinTable[d->angle[i] & 0xFFF] * d->size[i]) >> 12;
                dz = (gSinTable[(d->angle[i] + 0x400) & 0xFFF] * d->size[i]) >> 12;
                dx = dx * gProjDist / gOtz;
                dz = dz * gProjDist / gOtz;
                if (d->type[i] != 0) {
                    p->y0 = stretchY(sxy[1], dx, d->stretch[i]);
                    p->y1 = stretchY(sxy[1], dz, d->stretch[i]);
                    p->y2 = stretchY(sxy[1], -dz, d->stretch[i]);
                    p->y3 = stretchY(sxy[1], -dx, d->stretch[i]);
                    *(u32 *)&p->u0 = *(u32 *)&gTexInfo[629].u0;
                    *(u32 *)&p->u1 = ((TexWords *)gTexInfo)[629].uv1c;
                    *(u16 *)&p->u2 = ((TexWords *)gTexInfo)[629].uv2;
                    *(u16 *)&p->u3 = ((TexWords *)gTexInfo)[629].uv3;
                } else {
                    p->y0 = sxy[1] + ((dx * d->stretch[i]) >> 12);
                    p->y1 = sxy[1] + ((dz * d->stretch[i]) >> 12);
                    p->y2 = sxy[1] - ((dz * d->stretch[i]) >> 12);
                    p->y3 = sxy[1] - ((dx * d->stretch[i]) >> 12);
                    *(u32 *)&p->u0 = *(u32 *)&gTexInfo[631].u0;
                    *(u32 *)&p->u1 = ((TexWords *)gTexInfo)[631].uv1c;
                    *(u16 *)&p->u2 = ((TexWords *)gTexInfo)[631].uv2;
                    *(u16 *)&p->u3 = ((TexWords *)gTexInfo)[631].uv3;
                }
                p->x0 = sxy[0] - dz;
                p->x1 = sxy[0] + dx;
                p->x2 = sxy[0] - dx;
                p->x3 = sxy[0] + dz;
                SetPolyFT4(p);
                SetShadeTex(p, 1);
                SetSemiTrans(p, 1);
                if (d->life[i] < 0x20) {
                    SetShadeTex(p, 0);
                    p->b0 = p->g0 = p->r0 = d->life[i] * 4;
                }
                AddPrim(gCurOt + (gOtz >> 3), p++);
                gOtz -= 4;
            }
        }
    }
    gNextPrim = p;
    PopMatrix();
    if (done) {
        removeCurrentTask();
    }
}

typedef struct {
    VECTOR base;
    SVECTOR pos[12];
    s16 brightness;
    s16 pad72;
    s32 sizes[12];
    s32 unkA4[12];
    s16 unkD4[12];
    s16 unkEC[12];
    s16 spins[12];
    s16 unk11C[12];
    s16 unk134[12];
    s16 unk14C[12];
    u8 unk164[12];
} DebrisBurst;

extern void debrisTask();

void createDebris(VECTOR *pos) {
    TaskData *task;
    DebrisBurst *d;
    s16 i;
    s16 t;
    s16 r;
    s16 ang;

    task = createTask(debrisTask, 3, 0x174);
    if (task == NULL) {
        return;
    }
    d = (DebrisBurst *)task->data;
    gScreenShake = 0x4000;
    playBigCrash(pos);
    pos->vy = (s16)getGroundHeight(pos);
    i = 11;
    do {
        if (i < 4) {
            t = randRange(0x400);
        } else {
            t = randRange(3000) + 0x400;
        }
        ang = i * 0x155;
        r = lerp12(0, 600, t);
        d->unkA4[i] = lerp12(0x1000, 0x1000, t);
        if (t < 0x800) {
            d->sizes[i] = lerp12(60, 200, t);
            d->unk14C[i] = 0;
            d->unkD4[i] = lerp12(1000, 800, t) * 2;
            d->spins[i] = randRange(8) + 16;
            d->unk164[i] = 0xFF;
            d->pos[i].vy = pos->vy;
        } else {
            d->sizes[i] = lerp12(300, 300, t);
            d->unkA4[i] = 0x800;
            d->unkD4[i] = lerp12(4, 8, t) * 2;
            d->unk14C[i] = lerp12(0x12, 0x18, t) * 2;
            d->spins[i] = randRange(8) + 32;
            d->unk164[i] = 0;
            d->pos[i].vy = pos->vy + 220;
        }
        d->unk11C[i] = lerp12(0x50, 0x50, t);
        d->base.vx = pos->vx;
        d->base.vy = pos->vy;
        d->base.vz = pos->vz;
        d->pos[i].vx = (gSinTable[ang] * r) >> 12;
        d->pos[i].vz = (gSinTable[(ang + 0x400) & 0xFFF] * r) >> 12;
        d->pos[i].vy = 0;
        d->unkEC[i] = randRange(800) + 100;
        if ((s16)randRange(2)) {
            d->spins[i] = -d->spins[i];
        }
    } while (i--);
    d->brightness = 0xFF;
}
