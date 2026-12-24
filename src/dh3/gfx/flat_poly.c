#include "common.h"
#include "psyq/libgte.h"
#include "dh3/game_types.h"
#include "dh3/game.h"
#include "dh3/gfx/flat_poly.h"
#include "dh3/ui/results.h"

void func_80067394(void *p, s16 arg);

s16 D_800B5904 = 0;

s16 D_800B5906 = 0x1000;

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

s16 func_8005F7BC(SVECTOR *v) {
    if (v == (SVECTOR *)-1) {
        return -1;
    }
    return func_80028AF8(v);
}

extern s16 D_800B5904;
extern s16 D_800B5906;

#define DEPTH_RANGE(vp)                 \
    n = func_8005F7BC(vp);              \
    if (n != -1) {                      \
        if (n < D_800B5906) {           \
            D_800B5906 = n;             \
        }                               \
        if (D_800B5904 < n) {           \
            D_800B5904 = n;             \
        }                               \
    }

void func_8005F7EC(Unk8005F7EC *m) {
    Unk8005F7EC_Prim *p;
    s16 n;

    D_800B5904 = 0;
    D_800B5906 = 0x1000;
    for (p = m->prims; p->unk14 != 0; p++) {
        DEPTH_RANGE(p->v[0]);
        DEPTH_RANGE(p->v[1]);
        DEPTH_RANGE(p->v[2]);
        DEPTH_RANGE(p->v[3]);
    }
    for (p = m->prims; p->unk14 != 0; p++) {
        func_8005F790(p->v[0], D_800B5904, D_800B5906);
        func_8005F790(p->v[1], D_800B5904, D_800B5906);
        func_8005F790(p->v[2], D_800B5904, D_800B5906);
        func_8005F790(p->v[3], D_800B5904, D_800B5906);
    }
}

INCLUDE_ASM("asm/dh3/nonmatchings/gfx/flat_poly", func_8005FA0C);

INCLUDE_ASM("asm/dh3/nonmatchings/gfx/flat_poly", func_8005FD10);

void func_8005FFCC(void *p) {
    func_80067394(p, 2);
    func_80068200(0x10, p);
    func_80068200(0x10, p);
    func_80068500(0x11);
    D_8018CC68.unk0 = 0x400;
    D_8018CC68.unk2 = 0;
    D_8018CC68.unk4 = 0xFFF;
    D_8018CC68.unk6 = 0x100;
    D_8018CC68.unk8 = 0x10;
    func_800691E8(&D_8018CC68, 0);
    D_8018CC68.unk0 = 0xC00;
    D_8018CC68.unk6 = 200;
    func_800691E8(&D_8018CC68, 0);
}
