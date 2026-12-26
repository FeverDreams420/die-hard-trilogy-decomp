#include "common.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "dh2/dh2.h"
#include "dh2/psyq.h"
#include "dh2/game.h"
#include "dh2/effect/particle.h"
#include "dh2/engine/system.h"
#include "dh2/gfx/transform.h"

typedef struct {
    SVECTOR origin;
    SVECTOR pts[32];
    s16 unk108;
} Unk8005D2DC;

void func_8005D24C(s16 i) {
    Unk8005D2DC *d = (Unk8005D2DC *)gCurTask->vals;

    d->pts[i].vy = randRange(240) + 50;
    d->pts[i].vy = randRange(160);
    d->pts[i].vx = randRange(0x800) - 0x400;
    d->pts[i].vz = randRange(0x800) - 0x400;
    normalizeVec(&d->pts[i]);
}

extern void SetTile1(TILE_1 *p);
void func_8005D24C(s16);

void func_8005D2DC(void) {
    Unk8005D2DC *d = (Unk8005D2DC *)gCurTask->vals;
    TILE_1 *t = gNextPrim;
    s32 sxy;
    s16 i;

    if ((u8 *)t - D_800B70A8 > 0xD67F) {
        return;
    }
    SetRotMatrix(&gViewMatrix);
    func_80085EA0(&gTempMatrix, &gZeroVec32);
    SetTransMatrix(&gTempMatrix);
    RotTransPers(&d->origin, &sxy, &gGteP, &gGteFlag);
    i = 31;
    do {
        RotTransPers(&d->pts[i], (s32 *)&t->x0, &gGteP, &gGteFlag);
        if (gGteFlag & ~0x1FFF) {
            func_8005D24C(i);
        } else {
            SetTile1(t);
            t->r0 = 0x40;
            t->g0 = 0x40;
            t->b0 = 0x80;
            AddPrim(D_800B7018 + 0x3FE, t++);
        }
    } while (i--);
    gNextPrim = t;
    if (--d->unk108 < 0) {
        d->unk108 = 20;
        func_8005D24C((s16)randRange(0x20));
    }
}

void func_8005D2DC(void);

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 pad6[0x102];
    s16 unk108;
} Unk8005D474;

void func_8005D474(void) {
    Unk8005D474 *p = (Unk8005D474 *)gCurTask->vals;
    s16 i = 31;

    p->unk0 = 0x1002;
    p->unk2 = 0xD90;
    p->unk4 = -0x2000;
    p->unk108 = 0;
    do {
        func_8005D24C(i);
    } while (i--);
    if (gCurTask->func == D_800B7350) {
        TRAP();
    } else {
        gCurTask->func = func_8005D2DC;
    }
}
