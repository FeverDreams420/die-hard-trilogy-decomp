#include "common.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "dh1/prim.h"
#include "dh1/psyq.h"
#include "dh1/state.h"
#include "dh1/actor/enemy.h"
#include "dh1/effect/effect.h"
#include "dh1/effect/particle.h"
#include "dh1/engine/task.h"
#include "dh1/gfx/draw.h"
#include "dh1/gfx/gte.h"
#include "dh1/gfx/model.h"
#include "dh1/gfx/tex_info.h"
#include "dh1/level/floor_intro.h"
#include "dh1/main.h"
#include "dh1/object/scenery.h"
#include "dh1/ui/high_score.h"
#include "dh1/ui/menu.h"
#include "dh1/ui/radar.h"
#include "dh1/ui/text.h"
#include "dh1/ui/title.h"

extern u16 gButtonMaps[][16];
void bloodSprayTask();

/* Four quads on the floor that spread out from a body, then shrink away. */
typedef struct {
    SVECTOR pos[4][4];
    SVECTOR vel[4][4];
    s16 unk100; /* only set to 0x4000 */
    s16 size;
    s16 shrinking;
} BloodPool;

u16 gButtonMaps[6][16] = {
    {1, 2, 4, 8, 16, 32, 64, 128, 256, 0, 0, 2048, 4096, 8192, 16384, 32768},
    {4, 8, 1, 2, 32, 128, 64, 16, 256, 0, 0, 2048, 4096, 8192, 16384, 32768},
    {4, 8, 1, 2, 64, 16, 32, 128, 256, 0, 0, 2048, 4096, 8192, 16384, 32768},
    {2, 1, 8, 4, 64, 128, 16, 32, 256, 0, 0, 2048, 16384, 32768, 4096, 8192},
    {4, 8, 1, 2, 128, 32, 16384, 16, 256, 0, 0, 2048, 64, 32768, 4096, 8192},
    {1, 2, 4, 8, 16, 32, 64, 128, 256, 0, 0, 2048, 4096, 8192, 16384, 32768},
};

void bloodPoolTask(void) {
    BloodPool *d = (BloodPool *)gCurTask->vals;
    SVECTOR v[4];
    s32 sxy;
    HalfUvFT4Tp *p;
    PackedTex *tex;
    u32 *ot;
    s16 visible = 0;
    s16 scale;
    s16 n;
    s16 c;
    s16 far;
    s16 i;
    s16 j;

    SetRotMatrix(&gViewMatrix);
    SetTransMatrix(&gViewMatrix);
    n = lerp12(0, 4, gSaveData->gore);
    scale = d->size;
    if (d->size > 0x1000) {
        scale = 0x1000;
    }
    for (i = 0; i < n; i++) {
        for (j = 0; j < 4; j++) {
            v[j].vx = d->pos[j][i].vx + ((d->vel[j][i].vx * scale) >> 12);
            v[j].vz = d->pos[j][i].vz + ((d->vel[j][i].vz * scale) >> 12);
            v[j].vy = d->pos[j][i].vy;
            if (ABS(d->vel[j][i].vx) > 0x100 || d->vel[j][i].vz > 0x100) {
                d->vel[j][i].vx %= 0x100;
                d->vel[j][i].vz %= 0x100;
            }
        }
        gOtz = RotTransPers(&v[3], &sxy, &gGteP, &gGteFlag) >> 1;
        p = gNextPrim;
        far = gFogStart < gOtz ? -1 : 0;
        RotTransPers4(&v[3], &v[2], &v[1], &v[0], (s32 *)&p->x0, (s32 *)&p->x1, (s32 *)&p->x2, (s32 *)&p->x3,
                      &gGteP, &gGteFlag);
        if ((gGteFlag & ~0x1FFF) || p->x0 < -60 || p->x0 > 400) {
            continue;
        }
        gOtz = gteMaxSz4() - 32;
        if (gOtz < 32 || gOtz >= 32 + 0x9DE) {
            continue;
        }
        if (gOtz > gFogStart) {
            c = (0x100 - (gOtz - gFogStart)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            tex = gTexInfo;
            p->uv0 = tex[TEX_BLOOD].uv0;
            p->uvt1 = *(u32 *)&tex[TEX_BLOOD].uv1;
            p->uv2 = tex[TEX_BLOOD].uv2;
            p->uv3 = tex[TEX_BLOOD].uv3;
            p->clut = tex[TEX_BLOOD].cluts[3];
            visible = -1;
            if (!far) {
                SetPolyFT4(p);
                p->code |= 3;
            } else {
                SetPolyFT4(p);
                p->r0 = c;
                p->g0 = c;
                p->b0 = c;
                p->code |= 2;
            }
            ot = gCurOt + gOtz;
            if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                AddPrim(ot, p++);
            }
            gNextPrim = p;
        }
    }
    if (d->shrinking != 0) {
        d->size = stepTowards(d->size, 0, 4);
        if (d->size == 0) {
            removeCurrentTask();
            return;
        }
    } else {
        d->size = stepTowards(d->size, 0x1000, 25);
        if (d->size == 0x1000) {
            d->shrinking = -1;
            d->size = 0x2000;
        }
    }
    if (visible == 0) {
        removeCurrentTask();
    }
}

void createBloodPool(SVECTOR *pos, s16 size) {
    s16 dx[4] = {-1, 1, -1, 1};
    s16 dz[4] = {-1, -1, 1, 1};
    struct Task *t;
    BloodPool *p;
    s16 i;
    s16 j;

    if (gSaveData->gore == 0) {
        return;
    }
    t = createTask(bloodPoolTask, 3, 0x106);
    if (t == NULL) {
        return;
    }
    p = (BloodPool *)t->vals;
    for (i = 0; i < 4; i++) {
        gTempPos.vx = pos->vx + randRange(0x100) - 0x80;
        gTempPos.vz = pos->vz + randRange(0x100) - 0x80;
        for (j = 0; j < 4; j++) {
            p->vel[j][i].vx = ((s16)randRange(0x80) + 0x80) * dx[j];
            p->vel[j][i].vz = ((s16)randRange(0x80) + 0x80) * dz[j];
            p->pos[j][i].vx = gTempPos.vx;
            p->pos[j][i].vy = pos->vy;
            p->pos[j][i].vz = gTempPos.vz;
        }
    }
    p->size = size;
    p->unk100 = 0x4000;
    p->shrinking = 0;
}

typedef struct {
    SVECTOR pos;
    SVECTOR offset[16];
    SVECTOR vel[16];
    s16 angle[16];
    s16 spin[16];
    s16 size;
    u8 tex[16];
    u8 pad15A[0x10];
    s16 life;
    s16 count;
} ParticleBurst;

void createBloodSpray(SVECTOR *pos, s32 height, s16 amount) {
    s32 y;
    SVECTOR v = {0, 0, 52};
    ParticleBurst *d;
    struct Task *task;
    s16 n;
    s16 i;

    y = height;
    n = lerp12(0, amount, gSaveData->gore);
    if (n == 0) {
        return;
    }
    task = createTask(bloodSprayTask, 3, 0x16E);
    if (task == NULL) {
        return;
    }
    d = (ParticleBurst *)task->vals;
    d->count = lerp12(4, 0x10, n);
    d->size = lerp12(30, 100, n);
    d->life = 0x1000;
    d->pos.vx = pos->vx;
    d->pos.vy = pos->vy;
    d->pos.vz = pos->vz;
    d->count = 1;
    i = 15;
    PushMatrix();
    do {
        gTempPos.vx = randRange(0x1000);
        gTempPos.vy = randRange(0x1000);
        gTempPos.vz = randRange(0x1000);
        transformPoint(&gTempPos, &v, &gZeroVec, &d->vel[i]);
        d->vel[i].vx >>= 1;
        d->vel[i].vz >>= 1;
        d->offset[i].vx = randRange(15) - 7;
        d->offset[i].vy = randRange(15) - 7 + y;
        d->offset[i].vz = randRange(15) - 7;
        d->angle[i] = randRange(0x1000);
        d->spin[i] = lerp12((s16)(randRange(0x300) - 0x180), 0, n);
        if ((s16)randRange(2)) {
            d->tex[i] = 8;
        } else {
            d->tex[i] = 9;
        }
    } while (i--);
    PopMatrix();
}

void bloodSprayTask(void) {
    ParticleBurst *d = (ParticleBurst *)gCurTask->vals;
    s16 sxy[2];
    HalfUvFT4Tp *p;
    PackedTex *tex;
    u32 *ot;
    s32 r;
    s32 s;
    s32 c;
    s16 far;
    s16 col;
    s16 i;

    PushMatrix();
    gRelPos.vx = d->pos.vx - gCameraPos.vx;
    gRelPos.vy = d->pos.vy - gCameraPos.vy;
    gRelPos.vz = d->pos.vz - gCameraPos.vz;
    ApplyMatrix(&gViewMatrix, &gRelPos, &gTempVec);
    SetRotMatrix(&gViewMatrix);
    TransMatrix(&gTempMatrix, &gTempVec);
    SetTransMatrix(&gTempMatrix);
    i = d->count;
    while (i-- != 0) {
        gOtz = RotTransPers(&d->offset[i], (s32 *)sxy, &gGteP, &gGteFlag) >> 1;
        if (!(gGteFlag & ~0x1FFF)) {
            d->offset[i].vx += d->vel[i].vx;
            d->offset[i].vy += d->vel[i].vy;
            d->offset[i].vz += d->vel[i].vz;
            p = gNextPrim;
            far = gFogStart < gOtz ? -1 : 0;
            r = lerp12(gProjDist * 10, d->size * gProjDist, d->life) / gOtz;
            d->angle[i] += d->spin[i];
            s = (gSinTable[d->angle[i] & 0xFFF] * (s16)r) >> 12;
            c = (gSinTable[(d->angle[i] + 0x400) & 0xFFF] * (s16)r) >> 12;
            p->x1 = sxy[0] - s;
            p->y1 = c + sxy[1];
            p->x2 = s + sxy[0];
            p->y2 = sxy[1] - c;
            p->x3 = sxy[0] - c;
            p->y3 = sxy[1] - s;
            p->x0 = c + sxy[0];
            p->y0 = s + sxy[1];
            if (gOtz > gFogStart) {
                col = (0x100 - (gOtz - gFogStart)) >> 1;
                if (col > 0x80) {
                    col = 0x80;
                }
            } else {
                col = 0x80;
            }
            tex = &gTexInfo[d->tex[i]];
            p->uv0 = tex->uv0;
            p->uvt1 = *(u32 *)&tex->uv1;
            p->uv2 = tex->uv2;
            p->uv3 = tex->uv3;
            p->clut = tex->cluts[3];
            if (!far) {
                SetPolyFT4(p);
                p->code |= 3;
            } else {
                SetPolyFT4(p);
                p->r0 = col;
                p->g0 = col;
                p->b0 = col;
                p->code |= 2;
            }
            if (d->offset[i].vy < 0) {
                d->offset[i].vy = 0;
            }
            d->vel[i].vy -= 4;
            if (gOtz > 8 && col > 0) {
                ot = gCurOt + gOtz;
                if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                    AddPrim(ot, p++);
                }
                gNextPrim = p;
            }
        }
    }
    PopMatrix();
    d->life -= 200;
    if (d->life <= 0) {
        removeCurrentTask();
    }
}

u16 remapButtons(buttons, config)
u16 buttons;
s16 config;

{
    u16 *map;
    u16 out;
    s16 i;

    if (gCheatAltPad != 0) {
        config += 3;
    }
    map = gButtonMaps[config];
    out = 0;
    for (i = 0; i < 16; i++) {
        if ((buttons >> i) & 1) {
            out |= map[i];
        }
    }
    return out;
}
