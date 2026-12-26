#include "common.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "task.h"
#include "dh3/game.h"
#include "dh3/effect/particle.h"
#include "dh3/gfx/transform.h"

s16 func_80074910(s32);

typedef struct {
    u8 pad0[8];
    SVECTOR pts[32];
    s16 unk108;
} Unk8006D988;

void func_8006D908(s16 i) {
    Unk8006D988 *v = (Unk8006D988 *)D_800B604C->vals;

    v->pts[i].vy = func_80074910(300);
    v->pts[i].vx = func_80074910(0x800) - 0x400;
    v->pts[i].vz = func_80074910(0x800) - 0x400;
    func_80027E5C(&v->pts[i]);
}

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
} Unk8006D988_Tile;

void func_8006D908(s16 i);
extern void SetTile1(void *p);

void func_8006D988(void) {
    Unk8006D988 *v = (Unk8006D988 *)D_800B604C->vals;
    Unk8006D988_Tile *prim = D_800B63AC;
    Unk8006D988_Tile *t;
    s16 i = 0x1F;
    SVECTOR unused;

    SetRotMatrix(&D_801981D4);
    t = prim;
    func_80084978(&D_801FA428, &D_80091BA8);
    SetTransMatrix(&D_801FA428);
    do {
        RotTransPers(&v->pts[i], &prim->xy0, &D_800B5CFC, &D_800B642C);
        if (D_800B642C & ~0x1FFF) {
            func_8006D908(i);
        } else {
            SetTile1(prim);
            t->r0 = func_80074910(0x40);
            t->g0 = func_80074910(0x40);
            t->b0 = func_80074910(0x40);
            AddPrim(D_800B62CC + 0x3FE, t++);
            prim++;
        }
    } while (i--);
    D_800B63AC = prim;
    if (--v->unk108 < 0) {
        v->unk108 = 20;
        func_8006D908((s16)func_80074910(0x20));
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
    Unk8006DAF4 *d = (Unk8006DAF4 *)D_800B604C->vals;
    s16 i = 0x1F;

    d->unk0 = 0x1002;
    d->unk2 = 0xD90;
    d->unk4 = -0x2000;
    d->unk108 = 0;
    do {
        func_8006D908(i);
    } while (i--);
    D_800B604C->func = func_8006D988;
}
