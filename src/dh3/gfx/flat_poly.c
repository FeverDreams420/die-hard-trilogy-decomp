#include "common.h"
#include "psyq/libgte.h"
#include "dh3/game_types.h"
#include "dh3/game.h"
#include "dh3/engine/sound.h"
#include "dh3/gfx/flat_poly.h"
#include "dh3/gfx/matrix.h"
#include "dh3/gfx/transform.h"
#include "dh3/ui/results.h"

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

extern s16 D_800B5A7C;

void func_8005FA0C(Unk8005F7EC_Prim *p, s32 x, s32 y, SVECTOR *rot, s32 size, u8 *a, u8 *b) {
    VECTOR scale;
    POLY_F3 *f3;
    POLY_F4 *f4;
    DR_MODE *mode;

    D_800B6694;
    if ((u32)((u8 *)D_800B63AC - D_800B6334) >= 0xD800 - ((Unk8005F7EC *)p)->count * 24 || D_800B613C == 7) {
        D_800B5A7C = 0;
        return;
    }
    scale.vx = scale.vy = scale.vz = (s16)size;
    D_801CA274.vx = (s16)x - D_800B5E5C;
    D_801CA274.vy = (s16)y - (D_800B5E64 + D_800B6364);
    D_801CA274.vz = 0x100;
    PushMatrix();
    p = ((Unk8005F7EC *)p)->prims;
    func_80084978(&D_801FA428, &D_801CA274);
    SetTransMatrix(&D_801FA428);
    func_8002C880(rot, &D_801FA428);
    ScaleMatrix(&D_801FA428, &scale);
    SetRotMatrix(&D_801FA428);
    for (; p->unk14 != 0; p++) {
        if (p->pad12 & 2) {
            f3 = D_800B63AC;
            RotTransPers3(p->v[2], p->v[1], p->v[0], (s32 *)&f3->x0, (s32 *)&f3->x1, (s32 *)&f3->x2, &D_800B5CFC, &D_800B642C);
            *(u32 *)&f3->r0 = *(u32 *)a;
            SetPolyF3(f3);
            AddPrim(D_800B62CC + D_800B5A7C, f3++);
            D_800B63AC = f3;
        } else {
            f4 = D_800B63AC;
            RotTransPers4(p->v[3], p->v[2], p->v[1], p->v[0], (s32 *)&f4->x0, (s32 *)&f4->x1, (s32 *)&f4->x3, (s32 *)&f4->x2, &D_800B5CFC, &D_800B642C);
            *(u32 *)&f4->r0 = *(u32 *)a;
            SetPolyF4(f4);
            AddPrim(D_800B62CC + D_800B5A7C, f4++);
            D_800B63AC = f4;
        }
    }
    mode = D_800B63AC;
    SetDrawMode(mode, 1, 1, D_8018CDD4[16].tpage1, 0);
    AddPrim(D_800B62CC + D_800B5A7C, mode++);
    D_800B63AC = mode;
    D_800B5A7C = 0;
    PopMatrix();
}

extern s16 D_800B5A7C;

void func_8005FD10(Unk8005F7EC_Prim *p, s16 x, s16 y, s16 z, SVECTOR *rot, u8 *col) {
    VECTOR scale;
    POLY_F3 *f3;
    POLY_F4 *f4;
    DR_MODE *mode;

    if ((u32)((u8 *)D_800B63AC - D_800B6334) < 0xD800 - ((Unk8005F7EC *)p)->count * 24) {
        D_801CA274.vx = x - 0xA0;
        D_801CA274.vy = y - 0x78;
        D_801CA274.vz = z;
        func_80084978(&D_801FA428, &D_801CA274);
        p = ((Unk8005F7EC *)p)->prims;
        SetTransMatrix(&D_801FA428);
        func_8002C880(rot, &D_801FA428);
        SetRotMatrix(&D_801FA428);
        for (; p->unk14 != 0; p++) {
            if (p->pad12 & 2) {
                f3 = D_800B63AC;
                RotTransPers3(p->v[2], p->v[1], p->v[0], (s32 *)&f3->x0, (s32 *)&f3->x1, (s32 *)&f3->x2, &D_800B5CFC, &D_800B642C);
                f3->r0 = col[0];
                f3->g0 = col[1];
                f3->b0 = col[2];
                SetPolyF3(f3);
                AddPrim(D_800B62CC + D_800B5A7C, f3++);
                D_800B63AC = f3;
            } else {
                f4 = D_800B63AC;
                RotTransPers4(p->v[3], p->v[2], p->v[1], p->v[0], (s32 *)&f4->x0, (s32 *)&f4->x1, (s32 *)&f4->x3, (s32 *)&f4->x2, &D_800B5CFC, &D_800B642C);
                f4->r0 = col[0];
                f4->g0 = col[1];
                f4->b0 = col[2];
                SetPolyF4(f4);
                AddPrim(D_800B62CC + D_800B5A7C, f4++);
                D_800B63AC = f4;
            }
        }
        mode = D_800B63AC;
        SetDrawMode(mode, 1, 1, D_8018CDD4[16].tpage1, 0);
        AddPrim(D_800B62CC + D_800B5A7C, mode++);
        D_800B63AC = mode;
        D_800B5A7C = 0;
    }
}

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
