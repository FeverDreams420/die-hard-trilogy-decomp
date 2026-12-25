#include "common.h"
#include "psyq/libgte.h"
#include "task.h"
#include "dh3/game_types.h"
#include "dh3/game.h"
#include "dh3/engine/system.h"
#include "dh3/game_53BB8.h"
#include "dh3/game_6995C.h"
#include "dh3/ui/results.h"

s32 func_80074910(s32);
s32 func_80028648(VECTOR *a, VECTOR *b);
s32 func_80028A48(VECTOR *a, VECTOR *b);
void func_8004DCC4(s32 arg);

typedef struct {
    u8 pad0[0x6C];
    VECTOR unk6C;
    u8 pad7C[4];
    s32 unk80;
    u8 pad84[0x2C];
    s16 unkB0;
    s16 padB2;
    s16 unkB4;
    s16 unkB6;
} Unk8006995C_Cam;

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
} Unk8006995C_Obj;

typedef struct {
    u8 pad0[0x6C];
    s16 unk6C;
} Unk8006995C;

extern char D_80091B80[];
extern u8 D_800B56D4[];
extern s16 func_800758C0(s32 x, s32 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);
extern char *func_80077DC8(char *);
void func_8001F86C(void);

void func_8006995C(void) {
    Unk8006995C_Obj *o = (Unk8006995C_Obj *)D_801F80B0[20]->vals;
    Unk8006995C *d = (Unk8006995C *)D_800B604C->vals;
    Unk8006995C_Cam *c;
    VECTOR mid;
    s32 y;

    D_800B659C->unk196 = -1;
    if (D_801F80B0[9] == NULL) {
        D_800B604C->func = D_800B604C->saved;
        return;
    }
    y = 0xE6;
    if (D_800B6614->unk178A != 0) {
        y = 0xD0;
    }
    func_800758C0(200, y, func_80077DC8(D_80091B80), 0x708, 0x320, D_800B56D4, D_800B56D4);
    c = (Unk8006995C_Cam *)D_801F80B0[9]->vals;
    c->unkB0 = 0x1000;
    c->unk80 += D_800B56A2 * 2;
    D_801981F4.vx = c->unk6C.vx;
    D_801981F4.vy = c->unk6C.vy;
    D_801981F4.vz = c->unk6C.vz;
    mid.vx = (o->pos.vx + D_800B659C->pos.vx) >> 1;
    mid.vy = (o->pos.vy + D_800B659C->pos.vy) >> 1;
    mid.vz = (o->pos.vz + D_800B659C->pos.vz) >> 1;
    func_8002924C(&mid, &D_801981F4, &D_800B6124);
    d->unk6C += D_800B56A2;
    func_800221C8();
    func_8001F86C();
    if (d->unk6C > 0xB4) {
        c->unkB4 = -1;
        c->unkB6 = -1;
        D_800B659C->unk1AA = 0;
        D_800B604C->func = D_800B604C->saved;
    } else {
        c->unkB4 = 0;
    }
}

typedef struct {
    u8 pad0[0x10];
    VECTOR unk10;
    u8 pad20[0x2];
    s16 unk22;
    u8 pad24[0x34];
    s32 unk58;
    VECTOR unk5C;
    VECTOR unk6C;
    VECTOR unk7C;
    VECTOR unk8C;
    VECTOR unk9C;
    s16 unkAC;
    u8 padAE[0x2];
    s16 unkB0;
    s16 unkB2;
    s16 unkB4;
    s16 unkB6;
    s16 unkB8;
} Unk80069F1C;

extern s16 D_800B5730;
extern s16 D_800B619C;

void func_80069B48(void) {
    Unk80069F1C *p = (Unk80069F1C *)D_800B604C->vals;
    SVECTOR off = { 0, 500, 340 };
    SVECTOR rot;
    VECTOR v;
    VECTOR *c = &p->unk6C;
    s16 d;

    p->unk6C.vx = func_80071B7C(p->unk7C.vx, p->unk8C.vx, p->unkB0);
    p->unk6C.vy = func_80071B7C(p->unk7C.vy, p->unk8C.vy, p->unkB0);
    p->unk6C.vz = func_80071B7C(p->unk7C.vz, p->unk8C.vz, p->unkB0);
    p->unk6C.vx += (D_80094174[(p->unkAC * 25) & 0xFFF] >> 7);
    p->unk6C.vy += (D_80094174[(p->unkAC * 12) & 0xFFF] >> 6);
    p->unk6C.vy += (D_80094174[(p->unkAC * 22) & 0xFFF] >> 6);
    p->unk6C.vz += (D_80094174[(p->unkAC * 14) & 0xFFF] >> 7);
    func_80066730(c, p->unkB2, p->unkB8);
    d = func_80028A48(c, &p->unk7C);
    p->unkB2 = func_80028868(p->unkB2, (s16)func_80028648(c, &p->unk9C), D_800B56A2 * 16);
    rot.vy = p->unkB2 + (D_80094174[(p->unkAC * 17) & 0xFFF] >> 5);
    rot.vx = (D_80094174[(p->unkAC * 15) & 0xFFF] >> 6);
    rot.vz = (D_80094174[(p->unkAC * 13) & 0xFFF] >> 6);
    D_800B619C = (p->unk6C.vx + p->unk6C.vz) / 16;
    if (func_800210B8(D_801FAB78[20], c, &rot.vx) == 0) {
        if (p->unkB0 > 0x2000) {
            func_80054CE4(p->unkB8);
            func_800728A4();
            return;
        }
    } else {
        func_800283A4(&rot, &off, c, &v);
        func_8006A7A4(&v);
        func_80021854((Unk80021854_Prim *)D_801FAB78[21], &v, &D_800B6594);
        p->unk10.vx = v.vx;
        p->unk10.vy = v.vy;
        p->unk10.vz = v.vz;
        D_800B5730 = 0x6388;
        p->unk22 = rot.vy;
        func_80021AFC(p);
    }
    d >>= 7;
    if (d < 4) {
        d = 4;
    }
    if (d > 128) {
        d = 128;
    }
    p->unkB0 += d * D_800B56A2;
}

void func_80069F1C(void) {
    Unk80069F1C *p = (Unk80069F1C *)D_800B604C->vals;
    SVECTOR off = { 0, 500, 340 };
    SVECTOR rot;
    VECTOR v;
    VECTOR *c = &p->unk6C;
    s16 hit;
    s16 d;

    p->unk6C.vx = func_80071B7C(p->unk5C.vx, p->unk7C.vx, p->unkB0);
    p->unk6C.vy = func_80071B7C(p->unk5C.vy, p->unk7C.vy, p->unkB0);
    p->unk6C.vz = func_80071B7C(p->unk5C.vz, p->unk7C.vz, p->unkB0);
    p->unk6C.vx += (D_80094174[(p->unkAC * 25) & 0xFFF] >> 7);
    p->unk6C.vy += (D_80094174[(p->unkAC * 12) & 0xFFF] >> 6);
    p->unk6C.vy += (D_80094174[(p->unkAC * 22) & 0xFFF] >> 6);
    p->unk6C.vz += (D_80094174[(p->unkAC * 14) & 0xFFF] >> 7);
    func_80066730(c, p->unkB2, p->unkB8);
    d = func_80028A48(c, &p->unk7C);
    p->unkB2 = func_80028868(p->unkB2, (s16)func_80028648(c, &p->unk9C) + 0x800, D_800B56A2 * 16);
    rot.vy = p->unkB2 + (D_80094174[(p->unkAC * 17) & 0xFFF] >> 5);
    rot.vx = (D_80094174[(p->unkAC * 15) & 0xFFF] >> 6);
    rot.vz = (D_80094174[(p->unkAC * 13) & 0xFFF] >> 6);
    if (p->unkB4 != 0) {
        hit = func_800210B8(D_801FAB78[20], c, &rot.vx);
        if (hit) {
            func_800283A4(&rot, &off, c, &v);
            func_8006A7A4(&v);
            func_80021854((Unk80021854_Prim *)D_801FAB78[21], &v, &D_800B6594);
            p->unk10.vx = v.vx;
            p->unk10.vy = v.vy;
            p->unk10.vz = v.vz;
            D_800B5730 = 0x6388;
            p->unk22 = rot.vy;
            func_80021AFC(p);
        }
    } else {
        hit = -1;
    }
    p->unkB0 = func_8002881C(p->unkB0, 0x1000, (d >> 8) * D_800B56A2);
    p->unkAC += D_800B56A2;
    if (D_800B61DC != 0) {
        func_8004DCC4(p->unk58);
        p->unkB0 = 0;
        D_800B604C->func = func_80069B48;
        return;
    }
    if (p->unkB6 != 0) {
        func_8004DCC4(p->unk58);
        p->unkB0 = 0;
        D_800B604C->func = func_80069B48;
    }
    if (D_801F80B0[20] == NULL && hit == 0 && func_80028A48(&p->unk6C, &D_801981F4) > 0x2000) {
        func_80054CE4(p->unkB8);
        func_8004DCC4(p->unk58);
        func_800728A4();
    }
}

typedef struct {
    u8 pad0[0x58];
    s32 unk58;
    VECTOR p5C;
    u8 pad6C[0x10];
    VECTOR p7C;
    VECTOR p8C;
    VECTOR p9C;
    s16 unkAC;
    s16 padAE;
    s16 unkB0;
    s16 unkB2;
    s16 padB4;
    s16 unkB6;
    s16 unkB8;
} Unk8006A368;

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
} Unk8006A368_T;

void func_80069F1C(void);

void func_8006A368(void) {
    Unk8006A368 *o = (Unk8006A368 *)D_800B604C->vals;
    Unk8006A368_T *t;
    s32 dx;
    s32 dz;

    if (D_801F80B0[20] != NULL) {
        t = (Unk8006A368_T *)D_801F80B0[20]->vals;
        dx = o->p5C.vx - t->pos.vx;
        dz = o->p5C.vz - t->pos.vz;
        if ((dx < 0 ? -dx : dx) > (dz < 0 ? -dz : dz)) {
            o->p5C.vz = t->pos.vz;
            o->p7C.vz = t->pos.vz;
            o->p8C.vz = t->pos.vz;
            if (dx > 0) {
                o->p7C.vx = t->pos.vx - 0xBE8;
                o->p8C.vx = t->pos.vx - 0x2000;
                o->p5C.vx = t->pos.vx + 0x2000;
                o->unkB2 = 0x400;
            } else {
                o->p7C.vx = t->pos.vx + 0xBE8;
                o->p8C.vx = t->pos.vx + 0x2000;
                o->p5C.vx = t->pos.vx - 0x2000;
                o->unkB2 = 0xC00;
            }
        } else {
            o->p5C.vx = t->pos.vx;
            o->p8C.vx = t->pos.vx;
            o->p7C.vx = t->pos.vx;
            if (dz > 0) {
                o->p7C.vz = t->pos.vz - 0xBE8;
                o->p8C.vz = t->pos.vz - 0x2000;
                o->p5C.vz = t->pos.vz + 0x2000;
                o->unkB2 = 0;
            } else {
                o->p7C.vz = t->pos.vz + 0xBE8;
                o->p8C.vz = t->pos.vx + 0x2000;
                o->p5C.vz = t->pos.vz - 0x2000;
                o->unkB2 = 0x800;
            }
        }
        o->p7C.vy = t->pos.vy;
        o->p8C.vy = t->pos.vy + 0x800;
        o->unkB0 = 0;
        o->unkB6 = 0;
        o->p7C.vy += 0x190;
        o->p9C.vx = t->pos.vx;
        o->p9C.vy = t->pos.vy;
        o->p9C.vz = t->pos.vz;
        D_801F80B0[9] = D_800B604C;
        D_8018CC68.unk0 = 0;
        D_8018CC68.unk2 = 0;
        D_8018CC68.unk4 = 0;
        D_8018CC68.unk12 = 0x1000;
        D_8018CC68.unk6 = 0x1000;
        D_8018CC68.unk8 = 0x29;
        D_8018CC68.unk16 = 0;
        D_8018CC68.unk18 = 0;
        D_8018CC68.unk19 = 100;
        D_8018CC68.unk1A = 200;
        o->unkB8 = func_800691E8(&D_8018CC68, (s32)func_8006738C);
        D_800B604C->func = func_80069F1C;
    } else if (func_80028A48(&o->p5C, &D_800B659C->pos) > 0x3000 && ++o->unkAC >= 0x1F) {
        func_8004DCC4(o->unk58);
        func_800728A4();
    }
}

typedef struct {
    u8 pad0[0x28];
    s32 unk28;
    s32 pad2C;
    s32 unk30;
    u8 pad34[0x24];
    Unk800451B4Src *unk58;
    VECTOR unk5C;
    u8 pad6C[0x40];
    s16 unkAC;
    s16 unkAE;
    s16 unkB0;
    s16 padB2;
    s16 unkB4;
    s16 unkB6;
    s16 unkB8;
} Unk8006A638;

void func_8006A368(void);

void func_8006A638(s16 x, s16 z, Unk800451B4Src *src) {
    struct Task *t;
    Unk8006A638 *p;

    if (D_800B61DC == 0) {
        t = func_80072374(func_8006A368, 0xBC);
        if (t != NULL) {
            src->unk4 = 0;
            t->flags = 0x21;
            p = (Unk8006A638 *)t->vals;
            p->unkB8 = -1;
            p->unk58 = src;
            p->unk28 = 0x12C000;
            p->unk30 = 0x2BC000;
            p->unk5C.vx = x << 9;
            p->unk5C.vz = z << 9;
            p->unkAE = func_80028BF0(&p->unk5C);
            p->unk5C.vy = (s16)func_80028BF0(&p->unk5C) + 0xFD0;
            p->unkAC = 0;
            p->unkB4 = -1;
            p->unkB6 = 0;
            p->unkB0 = 0;
        }
    }
}

extern s16 D_8018CC90[];
extern s16 D_8018CB68[];

void func_8006A728(void) {
    s16 i = 0x7F;

    do {
        D_8018CC90[i] = func_80074910(0x200) + 0x100;
        D_8018CB68[i] = func_80074910(0xFFF);
    } while (i--);
}

extern CVECTOR D_800B59E0;

void func_8006A7A4(pos)
VECTOR *pos;
{
    SVECTOR v;
    CVECTOR unused = D_800B59E0;
    TILE_1 *start;
    TILE_1 *prim;
    s16 y;
    s16 h;
    s16 t;
    s16 i;

    if ((u32)((u8 *)D_800B63AC - D_800B6334) > 0xD1FF) {
        return;
    }
    PushMatrix();
    y = func_80028BF0(pos);
    D_800B6574.vx = pos->vx - D_801981F4.vx;
    D_800B6574.vz = pos->vz - D_801981F4.vz;
    D_800B6574.vy = y - D_801981F4.vy;
    ApplyMatrix(&D_801981D4, &D_800B6574, &D_801CA274);
    SetRotMatrix(&D_801981D4);
    func_80084978(&D_801981D4, &D_801CA274);
    SetTransMatrix(&D_801981D4);
    h = pos->vy - y;
    if (h >= 0 && h <= 0x1400) {
        t = (h - 0x400) * 4;
        if (t < 0) {
            t = 0;
        }
        if (t > 0x1000) {
            t = 0x1000;
        }
        i = func_80071B7C(0x80, 0, t);
        start = (TILE_1 *)D_800B63AC;
        prim = start;
        while (i--) {
            v.vx = D_80094174[D_8018CB68[i] & 0xFFF] * D_8018CC90[i] >> 12;
            v.vz = D_80094174[(D_8018CB68[i] + 0x400) & 0xFFF] * D_8018CC90[i] >> 12;
            v.vy = abs(D_80094174[(D_8018CC90[i] * 8) & 0xFF8] * D_8018CC90[i]) >> 16;
            D_800B61CC = RotTransPers(&v, (s32 *)&start->x0, &D_800B5CFC, &D_800B642C);
            if (D_800B61CC > 8 && !(D_800B642C & ~0x1FFF)) {
                prim->r0 = i + 0x40;
                prim->g0 = i + 0x40;
                prim->b0 = i + 0x20;
                SetTile1(start);
                AddPrim(D_800B62CC + (D_800B61CC >> 3), prim++);
                start++;
            }
            D_8018CC90[i] += 0x20;
            if (D_8018CC90[i] > 0x400) {
                D_8018CC90[i] = func_80074910(0x200) + 0x100;
                D_8018CB68[i] = func_80074910(0xFFF);
            }
        }
        D_800B63AC = (void *)start;
    }
    PopMatrix();
}

INCLUDE_SDATA("asm/dh3/nonmatchings/game_6995C", D_800B59E0);
