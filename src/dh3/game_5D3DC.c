#include "common.h"
#include "packed_prim.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "task.h"
#include "dh3/game_types.h"
#include "dh3/game.h"
#include "dh3/engine/system.h"
#include "dh3/game_53BB8.h"
#include "dh3/game_5D3DC.h"
#include "dh3/game_6B424.h"
#include "dh3/ui/results.h"
#include "dh3/ui/text.h"

s16 func_80074910(s32);
s32 func_80028A48(VECTOR *a, VECTOR *b);
void func_8004DCC4(s32 arg);

void func_8005E0E8(VECTOR *a, VECTOR *b, VECTOR *c, VECTOR *d, s32 col, s32 e, s32 f);

void func_8005D3DC(VECTOR *pos, SVECTOR *rot, s32 idx, s32 arg3) {
    Unk8005D3DC *q;
    VECTOR p0;
    VECTOR p1;
    VECTOR p2;
    VECTOR p3;

    q = (Unk8005D3DC *)D_801FAB28[(s16)idx];
    if (q == NULL) {
        return;
    }
    D_801CA274.vx = pos->vx;
    D_801CA274.vy = pos->vy;
    D_801CA274.vz = pos->vz;
    PushMatrix();
    q = (Unk8005D3DC *)((u8 *)q + 8);
    func_8002C880(rot, &D_801FA428);
    SetRotMatrix(&D_801FA428);
    func_80084978(&D_801FA428, &D_801CA274);
    SetTransMatrix(&D_801FA428);
    for (; q->unk14 != 0; q++) {
        if ((q->flags & 0x1F) == 0xC) {
            continue;
        }
        if ((q->flags & 0x1F) == 0xD) {
            continue;
        }
        if (q->v[3] == (SVECTOR *)-1) {
            continue;
        }
        RotTrans(q->v[0], &p0, &D_800B642C);
        RotTrans(q->v[1], &p1, &D_800B642C);
        RotTrans(q->v[2], &p2, &D_800B642C);
        RotTrans(q->v[3], &p3, &D_800B642C);
        func_8005E0E8(&p0, &p1, &p2, &p3, q->col, arg3, 1);
    }
    PopMatrix();
}

void func_8005D5A0(VECTOR *pos, SVECTOR *rot, s32 idx, s32 arg3) {
    Unk8005D3DC *q;
    Unk8005D3DC *base;
    s16 n;
    s16 i;
    VECTOR p0;
    VECTOR p1;
    VECTOR p2;
    VECTOR p3;

    q = (Unk8005D3DC *)D_801FAB28[(s16)idx];
    if (q == NULL) {
        return;
    }
    D_801CA274.vx = pos->vx;
    D_801CA274.vy = pos->vy;
    D_801CA274.vz = pos->vz;
    PushMatrix();
    q = (Unk8005D3DC *)((u8 *)q + 8);
    func_8002C880(rot, &D_801FA428);
    n = 0;
    SetRotMatrix(&D_801FA428);
    func_80084978(&D_801FA428, &D_801CA274);
    base = q;
    SetTransMatrix(&D_801FA428);
    while (q->unk14 != 0) {
        q++;
        n++;
    }
    i = 4;
    while (i--) {
        q = &base[(s16)func_80074910(n)];
        if ((q->flags & 0x1F) == 0xC) {
            continue;
        }
        if ((q->flags & 0x1F) == 0xD) {
            continue;
        }
        if (q->v[3] == (SVECTOR *)-1) {
            continue;
        }
        RotTrans(q->v[0], &p0, &D_800B642C);
        RotTrans(q->v[1], &p1, &D_800B642C);
        RotTrans(q->v[2], &p2, &D_800B642C);
        RotTrans(q->v[3], &p3, &D_800B642C);
        func_8005E0E8(&p0, &p1, &p2, &p3, q->col, arg3, 2);
    }
    PopMatrix();
}

typedef struct {
    u8 pad0[0x10];
    VECTOR unk10;
    u8 pad20[0x78];
    s32 unk98;
    u8 pad9C[0x22];
    s16 unkBE;
    s16 unkC0;
} Unk8005D7AC;

extern void func_8004DC84(s16 i, s32 v);

void func_8005D7AC(void) {
    Unk8005D7AC *p = (Unk8005D7AC *)D_800B604C->vals;

    if ((s16)func_80020EEC(&p->unk10) == 0 && func_80028A48(&p->unk10, &D_801981F4) > 0x2000) {
        func_8004DCC4(p->unk98);
        func_8004DC84(p->unkBE, p->unkC0);
        func_800728A4();
    }
}

typedef struct {
    u8 pad0[8];
    s16 model;
    u8 padA[6];
    VECTOR pos;
    SVECTOR rot;
    u8 pad28[0x70];
    s32 unk98;
    u8 pad9C[0x22];
    s16 unkBE;
    s16 unkC0;
} Unk8005D838;

typedef struct {
    u8 pad0[0xA4];
    s16 unkA4;
    s16 padA6;
    s16 unkA8;
} Unk8005D838_Q;

void func_8005D7AC(void);

void func_8005D838(void) {
    Unk8005D838 *o = (Unk8005D838 *)D_800B604C->vals;
    Unk8005D838_Q *q = (Unk8005D838_Q *)D_801F80B0[3]->vals;
    s16 dx;
    s16 dz;
    SVECTOR sv;

    if (!(s16)func_800210B8((void *)D_801FAB28[o->model], &o->pos, (s16 *)&o->rot)) {
        if (D_800B604C->unk2C++ >= 3) {
            func_8004DCC4(o->unk98);
            func_8004DC84(o->unkBE, o->unkC0);
            D_800B604C->func = func_80054D3C;
        }
        return;
    }
    D_800B604C->unk2C = 0;
    func_800564EC(D_800B61F4, o);
    dx = ((q->unkA4 >> 5) * 1025) >> 10;
    dz = ((q->unkA8 >> 5) * 1025) >> 10;
    if (o->model >= 100) {
        func_8007633C(100, 0x6A, o->pos.vx / 4096, 0x400, 0x400, D_800B56D8, D_800B56D0);
        func_8007633C(200, 0x6A, o->pos.vz / 4096, 0x400, 0x400, D_800B56D8, D_800B56D0);
    } else if (D_800B5DD4 != 0 && func_80028A48(&o->pos, &D_801981F4) > D_800B5DD4) {
        D_800B64E4 = -1;
        dx = func_80074910(0x20) - 0x10;
        dz = func_80074910(0x20) - 0x10;
    }
    if (D_800B64E4 == 0) {
        return;
    }
    if ((s16)func_80074910(4)) {
        func_800672BC();
    }
    if (D_800B61A4->unk0 == 5) {
        func_80068500(10);
    } else {
        func_800683FC(10, &o->pos);
        func_800683FC(11, &o->pos);
    }
    sv.vx = dx;
    sv.vy = 0;
    sv.vz = dz;
    func_8005D3DC(&o->pos, &o->rot, o->model, &sv);
    D_800B604C->func = func_8005D7AC;
}

typedef struct {
    u8 pad0[8];
    s16 unk8;
    u8 padA[4];
    s16 unkE;
    VECTOR pos;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    u8 pad26[2];
    u8 unk28[0x10];
    s16 unk38;
    s16 unk3A;
    s16 unk3C;
    u8 pad3E[0x5A];
    u8 *obj;
    u8 pad9C[0x22];
    s16 unkBE;
    s16 unkC0;
} Unk8005DB00;

void func_8005D838(void);

void func_8005DB00(s16 x, s16 z, u8 *obj, s32 type, s16 slot) {
    s16 ang = (((s16)type >> 8) << 9) + 0x400;
    struct Task *t = func_80072768(D_801F80B0[3], func_8005D838, 0xC4);
    Unk8005DB00 *p;

    if (t != NULL) {
        p = (Unk8005DB00 *)t->vals;
        p->obj = obj;
        t->flags = 0x21;
        if (obj != NULL) {
            obj[4] = 0;
        }
        p->unkBE = slot;
        if (slot != -1) {
            p->unkC0 = D_800B615C[slot].unk4;
            D_800B615C[slot].unk4 = -1;
        }
        p->pos.vx = (x << 9) + 0x80;
        p->pos.vz = (z << 9) + 0x80;
        p->pos.vy = (s16)func_80028BF0(&p->pos);
        p->unk20 = 0;
        p->unk22 = ang;
        p->unk24 = 0;
        p->unkE = 0;
        p->unk38 = 0;
        p->unk3A = 0;
        p->unk3C = 0;
        p->unk8 = type & 0xFF;
        func_8006B48C(p->unk8, p->unk28);
    }
}

typedef struct {
    VECTOR pos;
    SVECTOR v[4];
    u8 u0, v0;
    u8 u1, v1;
    u8 u3, v3;
    u8 u2, v2;
    u16 tpage;
    u16 clut;
    SVECTOR rot;
    s16 drx, dry, drz;
    s16 pad4A;
    s16 vx, vy, vz;
    s16 pad52;
    s16 bounces;
    s16 floor;
    s32 pad58;
} Unk8005DC4C_Piece;

typedef struct {
    Unk8005DC4C_Piece piece[4];
    u16 frame;
    s16 timer;
} Unk8005DC4C;

void func_8005DC4C(void) {
    Unk8005DC4C *d = (Unk8005DC4C *)D_800B604C->vals;
    Unk8005DC4C_Piece *p;
    s16 visible = 0;
    s16 k;
    MATRIX m[2];

    if ((u8 *)D_800B5E0C - D_800B5D6C > 0x123DFU) {
        goto kill;
    }
    if (d->timer < 0 && ++d->timer == 0) {
        goto kill;
    }
    PushMatrix();
    k = 4;
    d->frame = (d->frame + 1) & 3;
    while (k--) {
        p = &d->piece[k];
        if (p->bounces < 2) {
            D_800B6574.vx = p->pos.vx - D_801981F4.vx;
            D_800B6574.vy = p->pos.vy - D_801981F4.vy;
            D_800B6574.vz = p->pos.vz - D_801981F4.vz;
            ApplyMatrix(&D_801981D4, &D_800B6574, &D_801CA274);
            func_8002C880(&p->rot, &D_801FA428);
            MulMatrix2(&D_801981D4, &D_801FA428);
            SetRotMatrix(&D_801FA428);
            func_80084978(&D_801FA428, &D_801CA274);
            SetTransMatrix(&D_801FA428);
            D_800B61CC = RotTransPers4(&p->v[0], &p->v[1], &p->v[2], &p->v[3], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B642C) - 0x20;
            if (D_800B61CC > 0xC8 && D_800B61CC < 0x1770 && !(D_800B642C & ~0x1FFF)) {
                ((POLY_FT4 *)D_800B5E0C)->u0 = p->u0;
                ((POLY_FT4 *)D_800B5E0C)->v0 = p->v0;
                ((POLY_FT4 *)D_800B5E0C)->u1 = p->u1;
                ((POLY_FT4 *)D_800B5E0C)->v1 = p->v1;
                ((POLY_FT4 *)D_800B5E0C)->u3 = p->u3;
                ((POLY_FT4 *)D_800B5E0C)->v3 = p->v3;
                ((POLY_FT4 *)D_800B5E0C)->u2 = p->u2;
                ((POLY_FT4 *)D_800B5E0C)->v2 = p->v2;
                D_800B5E0C->clut = p->clut;
                visible = -1;
                D_800B5E0C->tpage = p->tpage;
                D_800B61CC -= 0x80;
                AddPrim(D_800B62CC + (D_800B61CC >> 3), D_800B5E0C++);
            }
            p = &d->piece[k];
        p->pos.vy += p->vy * D_800B56A2;
        p->pos.vx += p->vx * D_800B56A2;
        p->pos.vz += p->vz * D_800B56A2;
        if (p->pos.vy < p->floor) {
            p->vy = -p->vy >> 1;
            p->vx >>= 1;
            p->vz >>= 1;
            p->pos.vy = p->floor;
            p->drx = func_80074910(0x100) - 0x80;
            p->dry = func_80074910(0x100) - 0x80;
            p->drz = func_80074910(0x100) - 0x80;
            p->bounces++;
        }
        p->vy -= D_800B56A2 * 2;
        p->rot.vx += p->drx;
        p->rot.vy += p->dry;
        p->rot.vz += p->drz;
        }
    }
    PopMatrix();
    if (visible) {
        return;
    }
kill:
    func_800728A4();
}

INCLUDE_ASM("asm/dh3/nonmatchings/game_5D3DC", func_8005E0E8);

INCLUDE_SDATA("asm/dh3/nonmatchings/game_5D3DC", D_800B58F8);

INCLUDE_ASM("asm/dh3/nonmatchings/game_5D3DC", func_8005E75C);

typedef struct {
    SVECTOR vel[16];
    s16 ang[16];
    s16 unkA0[16];
    s16 unkC0;
    s16 unkC2[16];
    s16 unkE2[16];
    u8 pad102[2];
    s32 x;
    s32 y;
    s32 z;
} Unk8005EBB8;

void func_8005E75C();

void func_8005EBB8(VECTOR *pos) {
    struct Task *t = func_80072374(func_8005E75C, 0x114);
    Unk8005EBB8 *d;
    s16 i;

    if (t != NULL) {
        t->flags = 0x31;
        d = (Unk8005EBB8 *)t->vals;
        d->x = pos->vx;
        d->y = pos->vy + 0x300;
        d->z = pos->vz;
        d->unkC0 = -0x300;
        i = 15;
        do {
            d->vel[i].vx = func_80074910(0x200) - 0x100;
            d->vel[i].vy = func_80074910(100) - 50;
            d->vel[i].vz = func_80074910(0x200) - 0x100;
            d->ang[i] = func_80074910(0x1000) - 0x800;
            d->unkA0[i] = 0;
            d->unkC2[i] = func_80074910(20) - 10;
            d->unkE2[i] = func_80074910(20) - 10;
        } while (i--);
    }
}

INCLUDE_ASM("asm/dh3/nonmatchings/game_5D3DC", func_8005ECD0);

INCLUDE_SDATA("asm/dh3/nonmatchings/game_5D3DC", D_800B58FC);

typedef struct {
    u8 pad0[4];
    u8 unk4;
} Unk8005F694Src;

typedef struct {
    u8 pad0[8];
    s16 unk8;
    u8 padA[2];
    s16 unkC;
    s16 unkE;
    VECTOR unk10;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    u8 pad26[2];
    s32 unk28;
    u8 pad2C[4];
    s32 unk30;
    u8 pad34[4];
    s16 unk38;
    u8 pad3A[2];
    s16 unk3C;
    u8 pad3E[0x4A];
    s16 unk88;
    u8 pad8A[4];
    s16 unk8E;
    u8 pad90[8];
    Unk8005F694Src *unk98;
    u8 pad9C[0x1A];
    s16 unkB6;
    u8 unkB8;
    u8 padB9[9];
    s16 unkC2;
} Unk8005F694;

void func_8005ECD0(void);

void func_8005F694(s16 x, s16 z, Unk8005F694Src *src) {
    struct Task *t;
    Unk8005F694 *p;

    if (D_800B61A4->unk6 >= 0x800) {
        t = func_80072768(D_801F80B0[3], func_8005ECD0, 0xC4);
        if (t != NULL) {
            src->unk4 = 0;
            p = (Unk8005F694 *)t->vals;
            p->unk98 = src;
            p->unk10.vx = (x << 9) + 0x100;
            p->unk10.vz = (z << 9) + 0x100;
            p->unk10.vy = (s16)func_80028BF0(&p->unk10);
            p->unk22 = 0;
            p->unk20 = 0;
            p->unk24 = 0;
            p->unk28 = 0x1E000;
            p->unk30 = 0x1E000;
            p->unk38 = 0;
            p->unk3C = 0;
            p->unk8 = 0;
            p->unkC = 0;
            p->unkE = 4;
            p->unk88 = 0;
            p->unk8E = 0;
            p->unkC2 = 0;
            p->unkB8 = 0;
            p->unkB6 = 0;
        }
    }
}

INCLUDE_DATA("asm/dh3/nonmatchings/game_5D3DC", D_80093950);
