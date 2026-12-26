#include "common.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "dh2/dh2.h"
#include "dh2/game_types.h"
#include "dh2/game.h"
#include "dh2/texture.h"
#include "dh2/effect/effect.h"
#include "dh2/engine/sound.h"
#include "dh2/engine/system.h"
#include "dh2/ui/results.h"

extern TaskData *createTask(void (*fn)(), s16 flags, s16 size);

typedef struct {
    u32 uv0;
    u32 uv1;
    u16 uv2;
    u16 unkA;
    u16 uv3;
    u16 unkE;
    u8 pad10[0x10];
    u32 uv1b;
    u32 uv1c;
    u8 pad28[0x14];
} TexWords;

/* Explosion as some functions read it: field types differ from Explosion. */
typedef struct {
    SVECTOR p[12];
    s32 unk60;
    s32 size[12];
    s32 stretch[12];
    s16 stretchSpeed[12];
    s16 angle[12];
    s16 spin[12];
    s16 life[12];
    s16 unk124[12];
    s16 rise[12];
    u8 type[12];
} ExplosionParticles;

void explosionTask(void) {
    ExplosionParticles *d = (ExplosionParticles *)gCurTask->vals;
    SVECTOR unused;
    s16 sxy[2];
    POLY_FT4 *p;
    s32 sx;
    s32 sz;
    s32 dx;
    s32 dz;
    s16 done = -1;
    s16 i;
    s32 n;

    if ((u8 *)gNextPrim - gPrimStart > 0xD43F) {
        goto kill;
    }
    PushMatrix();
    SetRotMatrix(&gViewMatrix);
    SetTransMatrix(&gViewMatrix);
    p = (POLY_FT4 *)gNextPrim;
    n = lerpByFrameStep(12, 3);
    i = n;
    while (i--) {
        if (d->life[i] != 0) {
            d->life[i]--;
            gOtz = RotTransPers(&d->p[i], (s32 *)sxy, &gGteP, &gGteFlag) - 0x200;
            if (!(gGteFlag & ~0x1FFF) && gOtz >= 0x20 && gOtz <= 0x1770 && sxy[1] >= -100 && sxy[1] <= 300 && sxy[0] >= -160 && sxy[0] <= 480) {
                d->p[i].vy += d->rise[i];
                done = 0;
                if (d->stretchSpeed[i] > 0) {
                    d->stretch[i] += d->stretchSpeed[i];
                    d->stretchSpeed[i] -= d->stretchSpeed[i] / 20;
                } else {
                    d->stretch[i] -= 0x20;
                }
                d->angle[i] += d->spin[i];
                sx = (gSinTable[d->angle[i] & 0xFFF] * d->size[i]) >> 12;
                sz = (gSinTable[(d->angle[i] + 0x400) & 0xFFF] * d->size[i]) >> 12;
                dx = clampAbs(sx * gProjDist / gOtz, 200);
                dz = clampAbs(sz * gProjDist / gOtz, 200);
                if (d->type[i] != 0) {
                    p->y0 = stretchUp(sxy[1], dx, d->stretch[i]);
                    p->y1 = stretchUp(sxy[1], dz, d->stretch[i]);
                    p->y2 = stretchUp(sxy[1], -dz, d->stretch[i]);
                    p->y3 = stretchUp(sxy[1], -dx, d->stretch[i]);
                } else {
                    p->y0 = sxy[1] + ((dx * d->stretch[i]) >> 12);
                    p->y1 = sxy[1] + ((dz * d->stretch[i]) >> 12);
                    p->y2 = sxy[1] - ((dz * d->stretch[i]) >> 12);
                    p->y3 = sxy[1] - ((dx * d->stretch[i]) >> 12);
                }
                dx = clampAbs(sx * gProjDist / gOtz, 0x40);
                dz = clampAbs(sz * gProjDist / gOtz, 0x40);
                p->x0 = sxy[0] - dz;
                p->x1 = sxy[0] + dx;
                p->x2 = sxy[0] - dx;
                p->x3 = sxy[0] + dz;
                SetPolyFT4(p);
                if ((i & 3) || i < 3) {
                    *(u32 *)&p->u0 = ((TexWords *)gTexInfo)[7].uv0;
                    *(u32 *)&p->u1 = ((TexWords *)gTexInfo)[7].uv1c;
                    *(u16 *)&p->u2 = ((TexWords *)gTexInfo)[7].uv2;
                    *(u16 *)&p->u3 = ((TexWords *)gTexInfo)[7].uv3;
                    SetSemiTrans(p, 1);
                    if (d->life[i] < 0x20) {
                        SetShadeTex(p, 0);
                        p->b0 = p->g0 = p->r0 = d->life[i] * 2;
                    } else {
                        SetShadeTex(p, 0);
                        p->b0 = p->g0 = p->r0 = 0x40;
                    }
                } else {
                    *(u32 *)&p->u0 = ((TexWords *)gTexInfo)[65].uv0;
                    *(u32 *)&p->u1 = ((TexWords *)gTexInfo)[65].uv1b;
                    *(u16 *)&p->u2 = ((TexWords *)gTexInfo)[65].uv2;
                    *(u16 *)&p->u3 = ((TexWords *)gTexInfo)[65].uv3;
                    SetShadeTex(p, 0);
                    if (d->life[i] < 0x20) {
                        p->b0 = p->g0 = p->r0 = d->life[i] * 3;
                    } else {
                        p->b0 = p->g0 = p->r0 = 0x60;
                    }
                    SetSemiTrans(p, 1);
                }
                AddPrim(gCurOt + (gOtz >> 3), p++);
            }
        }
    }
    gNextPrim = p;
    PopMatrix();
    if (done) {
    kill:
        removeCurrentTask();
    }
}

typedef struct {
    SVECTOR pos[12];
    s16 unk60;
    s16 pad62;
    s32 size[12];
    s32 stretch[12];
    s16 stretchSpeed[12];
    s16 angle[12];
    s16 spin[12];
    s16 life[12];
    s16 unk124[12];
    s16 rise[12];
    u8 type[12];
} Explosion;

extern void explosionTask();

void createExplosion(SVECTOR *pos) {
    TaskData *task;
    Explosion *d;
    s16 i;
    s16 t;
    s16 r;
    s16 ang;

    task = createTask(explosionTask, 3, 0x164);
    if (task == NULL) {
        return;
    }
    gScreenShake = 0x3FFF;
    i = 11;
    d = (Explosion *)task->data;
    do {
        if (i < 4) {
            t = randRange(0x400);
        } else {
            t = randRange(3000) + 0x400;
        }
        ang = i * 0x155;
        r = lerp12(0, 400, t);
        d->stretch[i] = lerp12(0x1000, 0x1000, t);
        if (t < 0x800) {
            d->size[i] = lerp12(30, 150, t);
            d->rise[i] = 0;
            d->stretchSpeed[i] = lerp12(0x5A8, 1000, t);
            d->spin[i] = randRange(8) + 16;
            d->type[i] = 0xFF;
            d->pos[i].vy = pos->vy;
        } else {
            d->size[i] = lerp12(200, 200, t);
            d->stretch[i] = 0x800;
            d->stretchSpeed[i] = lerp12(4, 8, t);
            d->rise[i] = lerp12(0x28, 0x30, t);
            d->spin[i] = randRange(8) + 32;
            d->type[i] = 0;
            d->pos[i].vy = pos->vy + 120;
        }
        d->life[i] = lerp12(0x30, 0x30, t);
        d->pos[i].vx = pos->vx + ((gSinTable[ang] * r) >> 12);
        d->pos[i].vz = pos->vz + ((gSinTable[(ang + 0x400) & 0xFFF] * r) >> 12);
        d->angle[i] = randRange(800) + 100;
        if ((s16)randRange(2)) {
            d->spin[i] = -d->spin[i];
        }
    } while (i--);
    d->unk60 = 0xFF;
    playSweepSound(0x40);
    playSoundStereo(0x3F);
}
