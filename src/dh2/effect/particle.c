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
    Unk8005D2DC *d = (Unk8005D2DC *)D_800B6DE0->vals;

    d->pts[i].vy = func_800754C8(240) + 50;
    d->pts[i].vy = func_800754C8(160);
    d->pts[i].vx = func_800754C8(0x800) - 0x400;
    d->pts[i].vz = func_800754C8(0x800) - 0x400;
    func_80025860(&d->pts[i]);
}

extern void SetTile1(TILE_1 *p);
void func_8005D24C(s16);

void func_8005D2DC(void) {
    Unk8005D2DC *d = (Unk8005D2DC *)D_800B6DE0->vals;
    TILE_1 *t = D_800B7140;
    s32 sxy;
    s16 i;

    if ((u8 *)t - D_800B70A8 > 0xD67F) {
        return;
    }
    SetRotMatrix(&D_80169F78);
    func_80085EA0(&D_801F9644, &D_80093A3C);
    SetTransMatrix(&D_801F9644);
    RotTransPers(&d->origin, &sxy, &D_800B6A90, &D_800B7198);
    i = 31;
    do {
        RotTransPers(&d->pts[i], (s32 *)&t->x0, &D_800B6A90, &D_800B7198);
        if (D_800B7198 & ~0x1FFF) {
            func_8005D24C(i);
        } else {
            SetTile1(t);
            t->r0 = 0x40;
            t->g0 = 0x40;
            t->b0 = 0x80;
            AddPrim(D_800B7018 + 0x3FE, t++);
        }
    } while (i--);
    D_800B7140 = t;
    if (--d->unk108 < 0) {
        d->unk108 = 20;
        func_8005D24C((s16)func_800754C8(0x20));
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
    Unk8005D474 *p = (Unk8005D474 *)D_800B6DE0->vals;
    s16 i = 31;

    p->unk0 = 0x1002;
    p->unk2 = 0xD90;
    p->unk4 = -0x2000;
    p->unk108 = 0;
    do {
        func_8005D24C(i);
    } while (i--);
    if (D_800B6DE0->func == D_800B7350) {
        TRAP();
    } else {
        D_800B6DE0->func = func_8005D2DC;
    }
}
