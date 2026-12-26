#include "common.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "task.h"
#include "dh3/game.h"
#include "dh3/effect/particle.h"
#include "dh3/gfx/transform.h"

s16 randRange(s32);

typedef struct {
    u8 pad0[8];
    SVECTOR pts[32];
    s16 unk108;
} Unk8006D988;

void func_8006D908(s16 i) {
    Unk8006D988 *v = (Unk8006D988 *)gCurTask->vals;

    v->pts[i].vy = randRange(300);
    v->pts[i].vx = randRange(0x800) - 0x400;
    v->pts[i].vz = randRange(0x800) - 0x400;
    normalizeVec(&v->pts[i]);
}

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
} Unk8006D988_Tile;

void func_8006D908(s16 i);
extern void SetTile1(void *p);

void func_8006D988(void) {
    Unk8006D988 *v = (Unk8006D988 *)gCurTask->vals;
    Unk8006D988_Tile *prim = gNextPrim;
    Unk8006D988_Tile *t;
    s16 i = 0x1F;
    SVECTOR unused;

    SetRotMatrix(&gViewMatrix);
    t = prim;
    func_80084978(&gTempMatrix, &gZeroVec32);
    SetTransMatrix(&gTempMatrix);
    do {
        RotTransPers(&v->pts[i], &prim->xy0, &gGteP, &gGteFlag);
        if (gGteFlag & ~0x1FFF) {
            func_8006D908(i);
        } else {
            SetTile1(prim);
            t->r0 = randRange(0x40);
            t->g0 = randRange(0x40);
            t->b0 = randRange(0x40);
            AddPrim(D_800B62CC + 0x3FE, t++);
            prim++;
        }
    } while (i--);
    gNextPrim = prim;
    if (--v->unk108 < 0) {
        v->unk108 = 20;
        func_8006D908((s16)randRange(0x20));
    }
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 pad6[0x102];
    s16 unk108;
} Unk8006DAF4;

void func_8006D988(void);

void func_8006DAF4(void) {
    Unk8006DAF4 *d = (Unk8006DAF4 *)gCurTask->vals;
    s16 i = 0x1F;

    d->unk0 = 0x1002;
    d->unk2 = 0xD90;
    d->unk4 = -0x2000;
    d->unk108 = 0;
    do {
        func_8006D908(i);
    } while (i--);
    gCurTask->func = func_8006D988;
}
