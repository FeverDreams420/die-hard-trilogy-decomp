#include "common.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "task.h"
#include "dh3/game.h"
#include "dh3/effect/particle.h"
#include "dh3/gfx/transform.h"

s16 randRange(s32);

typedef struct {
    s16 posX;
    s16 posY;
    s16 posZ;
    u8 pad6[2];
    SVECTOR pts[32];
    s16 time;
} Motes;

void initMote(s16 i) {
    Motes *v = (Motes *)gCurTask->vals;

    v->pts[i].vy = randRange(300);
    v->pts[i].vx = randRange(0x800) - 0x400;
    v->pts[i].vz = randRange(0x800) - 0x400;
    normalizeVec(&v->pts[i]);
}

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
} MoteTile;

void initMote(s16 i);
extern void SetTile1(void *p);

void motesTask(void) {
    Motes *v = (Motes *)gCurTask->vals;
    MoteTile *prim = gNextPrim;
    MoteTile *t;
    s16 i = 0x1F;
    SVECTOR unused;

    SetRotMatrix(&gViewMatrix);
    t = prim;
    TransMatrix(&gTempMatrix, &gZeroVec32);
    SetTransMatrix(&gTempMatrix);
    do {
        RotTransPers(&v->pts[i], &prim->xy0, &gGteP, &gGteFlag);
        if (gGteFlag & ~0x1FFF) {
            initMote(i);
        } else {
            SetTile1(prim);
            t->r0 = randRange(0x40);
            t->g0 = randRange(0x40);
            t->b0 = randRange(0x40);
            AddPrim(gCurOt + 0x3FE, t++);
            prim++;
        }
    } while (i--);
    gNextPrim = prim;
    if (--v->time < 0) {
        v->time = 20;
        initMote((s16)randRange(0x20));
    }
}

void motesTask(void);

void motesInitTask(void) {
    Motes *d = (Motes *)gCurTask->vals;
    s16 i = 0x1F;

    d->posX = 0x1002;
    d->posY = 0xD90;
    d->posZ = -0x2000;
    d->time = 0;
    do {
        initMote(i);
    } while (i--);
    gCurTask->func = motesTask;
}
