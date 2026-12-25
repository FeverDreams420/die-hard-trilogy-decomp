#include "common.h"
#include "psyq/libgte.h"
#include "task.h"
#include "dh3/game_types.h"
#include "dh3/game.h"
#include "dh3/effect/sprite.h"
#include "dh3/engine/system.h"
#include "dh3/game_4C828.h"
#include "dh3/game_53BB8.h"
#include "dh3/game_5D3DC.h"
#include "dh3/game_6B424.h"
#include "dh3/game_6DE04.h"
#include "dh3/gfx/anim.h"
#include "dh3/gfx/flat_poly.h"
#include "dh3/level/level_setup.h"
#include "dh3/ui/results.h"
#include "dh3/ui/text.h"

void func_8001F86C(void);
s16 func_80074910(s32);
extern char *func_80077DC8(char *);
extern s16 func_800758C0(s32 x, s32 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);
s32 func_80028648(VECTOR *a, VECTOR *b);
void *func_80071BB0(void *data, s16 i);
s32 func_80028A48(VECTOR *a, VECTOR *b);
s16 func_80048E70(VECTOR *v, SVECTOR *rot, int a, int b, void *obj);
void func_8004DCC4(s32 arg);
extern void func_8004DC84(s16 i, s32 v);

typedef struct {
    u8 pad0[0x1C];
    SVECTOR rot;
    SVECTOR v;
    u8 pad2C[0x46];
    s16 unk72;
    u8 pad74[0x14];
    VECTOR base;
} Unk8004C828;

void func_8004C828(void) {
    VECTOR unused;
    Unk8004C828 *p = (Unk8004C828 *)D_800B604C->vals;

    func_80028310(&p->rot, &p->v, &p->base, &D_801981F4);
    p->rot.vy += D_800B56A2 * 3;
    D_801981F4.vy = (s16)func_80028BF0(&D_801981F4) + p->unk72;
    func_8002924C(&p->base, &D_801981F4, &D_800B6124);
    func_800221C8();
    func_8001F86C();
}

typedef struct {
    u8 pad0[0x1C];
    SVECTOR rot;
    SVECTOR v;
    struct Task *parent;
    u8 pad30[0x3A];
    s16 unk6A;
    u8 pad6C[2];
    s16 unk6E;
    s16 unk70;
    s16 unk72;
    u8 pad74[0x14];
    VECTOR base;
} Unk8004C8DC;

void func_8004C8DC(VECTOR *pos) {
    Unk8004C8DC *p = (Unk8004C8DC *)D_801F80B0[0]->vals;

    D_801F80B0[0]->saved = D_801F80B0[0]->func;
    D_801F80B0[0]->func = func_8004C828;
    p->unk6A = 0x20;
    p->rot.vx = 0;
    p->rot.vz = 0;
    func_80074910(0x1000);
    p->rot.vy = 0x400;
    p->base.vx = pos->vx;
    p->base.vy = pos->vy;
    p->base.vz = pos->vz;
    p->unk70 = 0;
    p->unk72 = 800;
    p->v.vx = 0;
    p->v.vy = 0;
    p->v.vz = -0x800;
    p->parent = D_800B604C;
    p->unk6E = 60;
}

s16 func_8004C998(void) {
    Unk80024150 *p = (Unk80024150 *)D_800B604C->vals;
    VECTOR v;
    SVECTOR rot;
    SVECTOR ofs;
    s16 i;
    s16 n;

    if (p->unk190-- < 0) {
        return -1;
    }
    i = 1;
    do {
        func_80048D54(p->anim[i]);
    } while (i--);
    p->unk118 = func_8002881C(p->unk118, 0x1000, 0x80);
    n = D_800B56A2;
    while (n--) {
        i = 1;
        do {
            func_800290E4(&p->v198[i], &p->vC0[i], p->unk118, &v);
            ofs.vy = 0;
            ofs.vz = 0;
            rot.vx = 0;
            rot.vz = 0;
            ofs.vx = (D_80094174[p->unk118 / 2] * 5) >> 7;
            if (i == 0) {
                ofs.vx = -ofs.vx;
                rot.vy = p->unk108[i].vy + func_80071B7C(-0x100, 0x384, p->unk118);
            } else {
                rot.vy = p->unk108[i].vy - func_80071B7C(-0x100, 0x384, p->unk118);
            }
            func_80028310(&p->unk108[i], &ofs, &v, &v);
            v.vy = (s16)func_80028BF0(&v);
            func_80048E70(&v, &rot, 0x1000, 0, p->anim[i]);
        } while (i--);
    }
    return -(p->unk118 == 0x1000);
}

extern u8 D_800B5684[];

void func_8004CBB0(VECTOR *pos) {
    u8 col[4];
    s16 sxy[2];
    s16 s;
    s16 h;

    D_800B6574.vx = pos->vx - D_801981F4.vx;
    D_800B6574.vy = pos->vy - D_801981F4.vy + 0x200;
    D_800B6574.vz = pos->vz - D_801981F4.vz;
    ApplyMatrix(&D_801981D4, &D_800B6574, &D_801CA274);
    SetRotMatrix(&D_801981D4);
    func_80084978(&D_801981D4, &D_801CA274);
    SetTransMatrix(&D_801981D4);
    D_800B61CC = RotTransPers(&D_800B5A74, (s32 *)sxy, &D_800B5CFC, &D_800B642C);
    if (D_800B61CC > 8 && D_800B61CC < 0x1770 && !(D_800B642C & ~0x1FFF)) {
        s = abs(D_80094174[(D_800B5F64 * 32) & 0xFFF]);
        col[0] = func_80071B7C(0xFF, 0, s);
        col[1] = func_80071B7C(0xFF, 0, s);
        col[2] = func_80071B7C(0xFF, 0xFF, s);
        s = 0x100000 / D_800B61CC;
        h = (s * abs(D_80094174[(D_800B5F64 * 32 + 0x400) & 0xFFF])) >> 12;
        D_800B5A7C = D_800B61CC >> 3;
        func_800758C0(sxy[0], sxy[1], func_80077DC8(D_800B5684), h, s / 2, D_800B56D0, col);
    }
}

void func_8004CE18(void) {
    struct Task *t = D_800B604C;
    Unk800B659C *pl = D_800B659C;
    Unk800B659C *v = (Unk800B659C *)t->vals;
    s16 tmp;

    D_801F76D0.vx = pl->pos.vx;
    D_801F76D0.vy = pl->pos.vy;
    D_801F76D0.vz = pl->pos.vz;
    pl->pos.vx = v->pos.vx;
    pl->pos.vy = v->pos.vy;
    pl->pos.vz = v->pos.vz;
    v->pos.vx = D_801F76D0.vx;
    v->pos.vy = D_801F76D0.vy;
    v->pos.vz = D_801F76D0.vz;
    pl->unk50.vx = pl->pos.vx << 5;
    pl->unk50.vy = pl->pos.vy << 5;
    pl->unk50.vz = pl->pos.vz << 5;
    tmp = v->unk8;
    v->unk8 = pl->unk8;
    pl->unk8 = tmp;
    D_800B604C = D_801F80B0[3];
    func_8006B48C(pl->unk8 + 0x14, pl->unk28);
    func_8002C234(D_800B659C->unk8, D_800B659C);
    func_8002BFF4(D_801FAB78[D_800B659C->unk8], (void *)D_800B8730);
    D_800B604C = t;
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
    u8 unk28[0xFC];
    s32 unk124;
    s16 unk128;
    u8 pad12A[0x62];
    s16 unk18C;
} Unk8004CF74;

void func_8004DB54();

void func_8004CF74(void) {
    u8 unused[16];
    Unk8004CF74 *p = (Unk8004CF74 *)D_800B604C->vals;

    func_80028A48(&D_800B659C->pos, &p->pos);
    p->unkE = 4;
    D_800B5DE4 = 0;
    D_800B5DEC = 0;
    if (func_800210B8(D_801FAB78[p->unk8], &p->pos, &p->unk20)) {
        func_80021AFC(p);
        func_800564EC(D_800B61F4, p);
    } else {
        D_800B615C[p->unk128].unk6 = p->unk8 + 0x14;
        D_800B615C[p->unk128].func = func_8004DB54;
        func_8004DCC4(p->unk124);
        D_800B604C->func = func_80054D3C;
    }
}

typedef struct {
    s32 unk0;
    u8 pad4[0xC];
} Unk801FA450;

typedef struct {
    u8 pad0[8];
    s16 unk8;
    u8 padA[6];
    VECTOR pos;
    s16 unk20;
    s16 unk22;
    u8 pad24[0x5C];
    VECTOR unk80;
    VECTOR unk90;
    u8 padA0[0xF4];
    s16 unk194;
} Unk8004D07C;

extern Unk801FA450 D_801FA450[];

void func_8004CF74(void);

void func_8004D07C(void) {
    Unk8004D07C *p = (Unk8004D07C *)D_800B604C->vals;
    VECTOR unused;
    VECTOR v = { 0, 0, 0x800 };
    u8 id;

    func_80028A48(&D_800B659C->pos, &p->pos);
    id = D_800B62C4[((D_800B659C->pos.vx >> 12) & 0x3F) + ((D_800B659C->pos.vz >> 6) & 0x1FC0)].unk5;
    D_800B5DE4 = 0;
    D_800B5DEC = 0;
    if (func_800210B8(D_801FAB78[p->unk8], &p->pos, &p->unk20)) {
        func_80021AFC(p);
    }
    func_800290E4(&p->unk90, &p->unk80, p->unk194, &D_800B659C->pos);
    D_800B659C->unk22 = func_80028868((s16)D_800B659C->unk22, p->unk22, D_800B56A2 << 6);
    p->unk194 = func_8002881C(p->unk194, 0x1000, (s16)func_80071B7C(0, 60, p->unk194) * D_800B56A2);
    if (p->unk194 == 0x1000) {
        if (id != 0xFF) {
            D_801FA450[id].unk0 = 0;
        }
        D_801F80B0[3]->func = D_801F80B0[3]->saved;
        D_800B659C->unk50.vx = D_800B659C->pos.vx << 5;
        D_800B659C->unk50.vy = D_800B659C->pos.vy << 5;
        D_800B659C->unk50.vz = D_800B659C->pos.vz << 5;
        D_801F80B0[0]->func = D_801F80B0[0]->saved;
        func_80050758();
        D_800B659C->unk1AA = 0;
        func_80028310((SVECTOR *)&D_800B659C->unk22, (SVECTOR *)&D_80091BA8, &v, (VECTOR *)&D_800B659C->unkA4);
        D_800B659C->unk60 = 0x800;
        D_800B604C->func = func_8004CF74;
    }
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
    u8 unk28[0x58];
    VECTOR unk80;
    VECTOR unk90;
    u8 padA0[0x80];
    s16 unk120;
    u8 pad122[2];
    s32 unk124;
    s16 unk128;
    u8 pad12A[0x62];
    s16 unk18C;
    u8 pad18E[4];
    s16 unk192;
    s16 unk194;
} Unk8004D9A4;

void func_8004CE18(void);
void func_80067F3C(void);
void func_8004D07C(void);

void func_8004D2D0(void) {
    Unk8004D9A4 *p = (Unk8004D9A4 *)D_800B604C->vals;
    u8 unused[16];

    func_80028A48(&D_800B659C->pos, &p->pos);
    D_800B5DE4 = 0;
    D_800B5DEC = 0;
    if (func_800210B8(D_801FAB78[p->unk8], &p->pos, &p->unk20)) {
        func_80021AFC(p);
    }
    func_800290E4(&p->unk90, &p->unk80, p->unk194, &D_800B659C->pos);
    D_800B659C->unk22 = func_80028868((s16)D_800B659C->unk22, p->unk22, D_800B56A2 << 6);
    p->unk194 = func_8002881C(p->unk194, 0x400, (s16)func_80071B7C(0x50, 8, p->unk194 << 2) * D_800B56A2);
    if (p->unk194 == 0x400) {
        func_80043560(D_800B659C->pos.vx >> 9, D_800B659C->pos.vz >> 9, 0, 0);
        func_8006B2B4(&D_800B659C->pos, 0xF0, 0x32);
        func_8005FFCC(&D_800B659C->pos);
        func_8004CE18();
        func_8006CD18(D_801F80B0[3], 0x20);
        func_8006CB7C(D_801F80B0[3], 0x20);
        func_80067F3C();
        D_800B61AC = 3;
        p->unk194 = 0x800;
        D_800B604C->func = func_8004D07C;
    }
}

void func_8004D4A4(VECTOR *pos) {
    func_8006CD18(D_801F80B0[3], 0x10);
    func_8006CB7C(D_801F80B0[3], 0x20);
    func_800669C0(&D_800B659C->pos, 0);
    D_800B622C = 0;
    func_80050730();
    func_8004C8DC(pos);
    D_800B659C->unk1AA = -1;
    D_801F80B0[3]->saved = D_801F80B0[3]->func;
    D_801F80B0[3]->func = func_8002C58C;
}

void func_8004CBB0(VECTOR *pos);
void func_8004D2D0(void);

void func_8004D554(void) {
    Unk8004D9A4 *p = (Unk8004D9A4 *)D_800B604C->vals;
    s32 d = func_80028A48(&D_800B659C->pos, &p->pos);
    VECTOR tmp;

    D_800B5DE4 = 0;
    D_800B5DEC = 0;
    if (func_800210B8(D_801FAB78[p->unk8], &p->pos, &p->unk20)) {
        func_80021AFC(p);
        func_8004CBB0(&p->pos);
    } else if ((s16)d > 0x1000) {
        func_8004DCC4(p->unk124);
        D_800B604C->func = func_80054D3C;
        return;
    }
    if (func_80028A48(&D_800B659C->pos, &p->unk80) < 0x200) {
        tmp.vx = p->unk80.vx;
        tmp.vy = p->unk80.vy;
        tmp.vz = p->unk80.vz;
        p->unk80.vx = p->unk90.vx;
        p->unk80.vy = p->unk90.vy;
        p->unk80.vz = p->unk90.vz;
        p->unk90.vx = tmp.vx;
        p->unk90.vy = tmp.vy;
        p->unk90.vz = tmp.vz;
        p->unk22 += 0x800;
        func_8004D4A4(&p->pos);
        p->unk194 = 0;
    } else {
        if (func_80028A48(&D_800B659C->pos, &p->unk90) >= 0x200) {
            return;
        }
        func_8004D4A4(&p->pos);
        p->unk194 = 0;
    }
    func_8006DE04(0x124F8);
    D_800B604C->func = func_8004D2D0;
}

void func_8004D70C(void) {
    Unk8004D9A4 *p = (Unk8004D9A4 *)D_800B604C->vals;
    s32 d = func_80028A48(&D_800B659C->pos, &p->pos);
    s16 ang = -func_80028648(&D_800B659C->pos, &p->pos);
    VECTOR tmp;

    p->unk80.vx = ((D_80094174[ang & 0xFFF] * 0x800) >> 12) + p->pos.vx;
    p->unk80.vz = ((D_80094174[(ang + 0x400) & 0xFFF] * 0x800) >> 12) + p->pos.vz;
    p->unk80.vy = (s16)func_80028BF0(&p->unk80);
    p->unk90.vx = p->pos.vx - ((D_80094174[ang & 0xFFF] * 0x800) >> 12);
    p->unk90.vz = p->pos.vz - ((D_80094174[(ang + 0x400) & 0xFFF] * 0x800) >> 12);
    p->unk90.vy = (s16)func_80028BF0(&p->unk90);
    func_8004CBB0(&p->pos);
    D_800B5DE4 = 0;
    D_800B5DEC = 0;
    if (func_800210B8(D_801FAB78[p->unk8], &p->pos, &p->unk20)) {
        func_80021AFC(p);
    } else if ((s16)d > 0x1000) {
        func_8004DCC4(p->unk124);
        D_800B604C->func = func_80054D3C;
        return;
    }
    if (func_80028A48(&D_800B659C->pos, &p->unk80) < 0x200) {
        tmp.vx = p->unk80.vx;
        tmp.vy = p->unk80.vy;
        tmp.vz = p->unk80.vz;
        p->unk80.vx = p->unk90.vx;
        p->unk80.vy = p->unk90.vy;
        p->unk80.vz = p->unk90.vz;
        p->unk90.vx = tmp.vx;
        p->unk90.vy = tmp.vy;
        p->unk90.vz = tmp.vz;
        p->unk22 = -ang + 0x800;
        func_8004D4A4(&p->pos);
        p->unk194 = 0;
    } else {
        if (func_80028A48(&D_800B659C->pos, &p->unk90) >= 0x200) {
            return;
        }
        func_8004D4A4(&p->pos);
        p->unk22 = -ang + 0x800;
        p->unk194 = 0;
    }
    func_8006DE04(0x124F8);
    D_800B604C->func = func_8004D2D0;
}

void func_8004D70C(void);
void func_8004D554(void);

void func_8004D9A4(x, z, obj, h, k)
s16 x;
s16 z;
u8 *obj;
s16 h;
s16 k;
{
    struct Task *t;
    Unk8004D9A4 *p;
    void (*fn)(void);

    if (D_800B66DC == 3 || D_800B66DC == 9 || D_800B66DC == 4 || D_800B66DC == 10) {
        fn = func_8004D70C;
    } else {
        fn = func_8004D554;
    }
    t = func_80072374(fn, 0x1C0);
    if (t != NULL) {
        t->flags |= 0x21;
        p = (Unk8004D9A4 *)t->vals;
        p->unk18C = 0;
        p->pos.vx = (x << 9) + 0x80;
        p->pos.vz = (z << 9) + 0x100;
        p->pos.vx = ((p->pos.vx >> 12) << 12) + 0x800;
        p->pos.vz = ((p->pos.vz >> 12) << 12) + 0xA80;
        p->pos.vy = (s16)func_80028BF0(&p->pos);
        p->unk8 = h - 20;
        p->unk192 = h;
        p->unk20 = 0;
        p->unk22 = 0x400;
        p->unk24 = 0;
        p->unk124 = (s32)obj;
        p->unk128 = k;
        p->unkE = -1;
        p->unk120 = 0;
        p->unk128 = k;
        p->unk80.vx = p->pos.vx;
        p->unk80.vy = p->pos.vy;
        p->unk80.vz = p->pos.vz;
        p->unk90.vx = p->pos.vx;
        p->unk90.vy = p->pos.vy;
        p->unk90.vz = p->pos.vz;
        p->unk80.vx = p->pos.vx - 0x800;
        p->unk90.vx = p->pos.vx + 0x800;
        func_8006B48C(p->unk8 + 20, p->unk28);
        obj[4] = 0;
    }
}

void func_8004DB54(x, z, obj, d, e)
s16 x;
s16 z;
u8 *obj;
s16 d;
s16 e;
{
    struct Task *t;
    Unk8004CF74 *p;

    t = func_80072374(func_8004CF74, 0x1C0);
    if (t != NULL) {
        t->flags |= 0x21;
        p = (Unk8004CF74 *)t->vals;
        p->unk18C = 0;
        p->pos.vx = (x << 9) + 0x80;
        p->pos.vz = (z << 9) + 0x100;
        p->pos.vx = ((p->pos.vx >> 12) << 12) + 0x800;
        p->pos.vz = ((p->pos.vz >> 12) << 12) + 0xA80;
        p->pos.vy = (s16)func_80028BF0(&p->pos);
        p->unk8 = d - 20;
        p->unk20 = 0;
        p->unk22 = 0x400;
        p->unk24 = 0;
        p->unk124 = (s32)obj;
        p->unk128 = e;
        func_8006B48C(p->unk8 + 20, p->unk28);
        obj[4] = 0;
        func_80043560(x, z, 0, 0);
    }
}

void func_8004DC84(s16 i, s32 v) {
    if (i != -1 && i >= -1 && i <= 0x1000) {
        D_800B615C[i].unk4 = v;
    }
}

extern u8 *D_800B8530;

void func_8004DCC4(s32 arg) {
    u8 *p = (u8 *)arg;

    if (p != NULL && ((u32)p & 3) == 0 && p >= D_800B8530 && p <= D_800B8530 + 0x38E00) {
        p[4] = 0xFF;
    }
}

extern u16 D_801F82AC[];

void func_8004DD0C(s16 x, s16 z, void *arg) {
    void (*fn)();
    s16 i;
    s16 cell;

    i = D_801F82AC[((z & 7) << 3) + (x & 7)];
    cell = ((x >> 3) & 0x3F) + ((z & 0x3F8) << 3);
    if (D_800B61DC != 0) {
        return;
    }
    while ((fn = D_800B615C[i].func) != NULL) {
        if (D_800B615C[i].unk4 == cell) {
            PushMatrix();
            fn(x, z, arg, D_800B615C[i].unk6, i);
            PopMatrix();
        }
        i++;
    }
}

extern s32 *D_800B65AC;

s32 func_8002826C(s32 size);

void func_8004DE58(void) {
    D_800B6464 = (s32 *)func_8002826C((s32)D_800B6464);
    D_800B5D3C = func_80071BB0(D_800B5E4C, 1);
    D_800B6544 = 0;
    D_800B62EC = D_800B6464;
    D_800B5D04 = func_80071BC8(D_800B5E4C, 1);
    D_800B65AC = D_800B6464;
    D_800B6464 = (s32 *)((u8 *)D_800B6464 + D_800B5D04);
    D_800B604C->saved = D_800B604C->func;
    D_800B604C->func = func_8004FF54;
}

extern s16 D_800B648C;

void func_800464FC();

void func_8004DF04(type, id, sub, x, z)
s16 type;
s16 id;
s16 sub;
s32 x;
s32 z;
{
    SVECTOR unused;

    switch (type) {
    case 0:
        D_800B615C[D_800B648C].unk6 = sub + (id << 8);
        D_800B615C[D_800B648C].func = func_8005DB00;
        D_800B648C++;
        break;
    case 1:
        D_800B615C[D_800B648C].unk6 = sub + (id << 8);
        D_800B615C[D_800B648C].func = func_80058418;
        D_800B648C++;
        break;
    case 2:
        D_800B615C[D_800B648C].unk6 = sub + (id << 8);
        D_800B615C[D_800B648C].func = func_8003F254;
        D_800B648C++;
        break;
    case 3:
        func_80072374(func_8006B454, 4);
        break;
    case 6:
        if (sub >= 10) {
            func_80072374(func_8006B464, 4);
            break;
        }
        D_800B615C[D_800B648C].unk6 = sub;
        D_800B615C[D_800B648C].func = func_80059DC0;
        D_800B648C++;
        sub++;
        D_801984F0[sub].vx = (x & ~0x1FF) + 0x80;
        D_801984F0[sub].vz = (z & ~0x1FF) + 0x80;
        D_801984F0[sub].vy = 0;
        if (D_800B6294 < sub) {
            D_800B6294 = sub;
        }
        break;
    case 7:
        if (sub < 20 || sub > 30) {
            func_80072374(func_8006B46C, 4);
            break;
        }
        D_800B615C[D_800B648C].unk6 = sub;
        D_800B615C[D_800B648C].func = func_8004D9A4;
        D_800B648C++;
        D_801FA448[D_800B63EC].vx = x;
        D_801FA448[D_800B63EC++].vz = z;
        break;
    case 4:
    case 8:
        D_800B615C[D_800B648C].unk6 = sub + (id << 8);
        D_800B615C[D_800B648C].func = func_800464FC;
        D_800B648C++;
        break;
    }
}

void func_8004E1B0(void) {
    s16 i = 0xB;

    do {
        D_801984F4[i].unk0 = 0;
    } while (i--);
}

typedef struct {
    s32 x0;
    s32 z0;
    s32 x1;
    s32 z1;
} Unk8002AD34;

typedef struct {
    s32 x;
    s32 z;
} Unk8004E1E4_Point;

typedef struct {
    u8 pad0[0x8C];
    s32 unk8C;
    Unk8004E1E4_Point unk90[1];
} Unk8004E1E4;

typedef struct {
    u8 pad0[4];
    u8 unk4;
    u8 pad5[7];
} Unk8004E1E4_Cell;

extern Unk8002AD34 D_801F7724[];
extern Unk8002AD34 D_8018C780[];
extern s16 D_800B6414;
extern s16 D_800B5F74;
extern s16 D_800B6024;
extern s16 D_800B64C4;
extern s16 D_800B653C;
extern u16 D_801F82AC[];
extern VECTOR D_8018CD94[];
extern VECTOR D_801CA284;
extern VECTOR D_800B86D0[];
void func_800452A4();
void func_80046084();
void func_80045CB4();
void func_8006A638();
void func_80041AE0();
void func_80042D10();
void func_80044218();
void func_8003B40C();
void func_80044C38();
void func_8005F694();
void func_80046CFC();
void func_8003EEE4();
void func_800461D0();

void func_8004E1E4(void) {
    s32 *data = D_800B65AC;
    s32 *start;
    Unk8004E1E4 *obj = NULL;
    s32 n;
    s32 k;
    s16 i;
    s16 cell;
    s32 x;
    s32 z;
    s32 type;
    s32 idx;
    Unk8004E1E4_Cell *c;

    D_800B6414 = 0;
    D_800B5F74 = 0;
    if (D_801F80B0[12] != NULL) {
        obj = (Unk8004E1E4 *)D_801F80B0[12]->vals;
        obj->unk8C = 0;
    }
    n = *data++;
    if (n > 0x6D6) {
        n = 0x6D6;
    }
    D_800B648C = 0;
    start = data;
    D_800B63EC = 0;
    D_800B6294 = 0;
    D_801984F0[0].pad = -1;
    i = 31;
    do {
        D_801F7724[i].x0 = -1;
        D_801F7724[i].x1 = -1;
        D_8018C780[i].x0 = -1;
        D_8018C780[i].x1 = -1;
    } while (i--);
    D_800B6024 = 0;
    D_800B64C4 = 0;
    cell = 63;
    do {
        data = start;
        D_801F82AC[cell] = D_800B648C;
        k = n;
        while (k--) {
            x = *data++;
            z = *data++;
            type = *data++;
            if (cell != ((z >> 6) & 0x38) + ((x >> 9) & 7)) {
                continue;
            }
            idx = ((x >> 12) & 0x3F) + ((z >> 6) & 0x1FC0);
            c = &((Unk8004E1E4_Cell *)D_800B62C4[idx].block)[((z >> 6) & 0x38)];
            c += ((x >> 9) & 7);
            c->unk4 = 0xFF;
            D_800B615C[D_800B648C].unk4 = idx;
            if (type >= 10000) {
                func_8004DF04(type / 1000 % 10, type / 100 % 10, type % 100, x, z);
                continue;
            }
            if (type < 100) {
                if (type < 10) {
                    if (D_800B5D74 != 0) {
                        D_8018CD94[type].vx = x;
                        D_8018CD94[type].vz = z;
                        D_8018CD94[type].vy = (s16)func_80028BF0(&D_8018CD94[type]);
                    }
                    D_801984F0[0].vx = x;
                    D_801984F0[0].vz = z;
                    D_801984F0[0].vy = (s16)func_80028BF0(&D_801984F0[type]);
                    if (D_800B650C == 1) {
                        D_800B653C = 2;
                        D_801CA284.vx = x;
                        D_801CA284.vz = z;
                        D_801CA284.vy = (s16)func_80028BF0(&D_801CA284);
                        D_800B6134 = type * 1024 + 0x800;
                    }
                }
            }
            if (type >= 200 && type < 300) {
                D_800B615C[D_800B648C].unk6 = ((type - 200) << 8) + 0x400;
                D_800B615C[D_800B648C].func = func_800464FC;
                D_800B648C++;
            }
            if (type > 700 && type < 750) {
                D_800B615C[D_800B648C].unk6 = type - 700;
                D_800B615C[D_800B648C].func = func_800452A4;
                D_800B648C++;
            }
            if (type >= 750 && type < 756) {
                D_800B615C[D_800B648C].unk6 = type - 750;
                D_800B615C[D_800B648C].func = func_80046084;
                D_800B648C++;
            }
            if (type == 756) {
                D_800B615C[D_800B648C].func = func_80045CB4;
                D_800B648C++;
            }
            if (type == 800) {
                D_800B615C[D_800B648C].func = func_8006A638;
                D_800B648C++;
            }
            if (type > 800 && type < 900) {
                D_800B615C[D_800B648C].unk6 = ((type - 800) << 8) + 3;
                D_800B615C[D_800B648C].func = func_80046084;
                D_800B648C++;
            }
            if (type > 900 && type < 1000) {
                D_800B615C[D_800B648C].unk6 = type - 900;
                D_800B615C[D_800B648C].func = func_80041AE0;
                D_800B648C++;
            }
            if (type == 400) {
                D_800B615C[D_800B648C].func = func_80042D10;
                D_800B648C++;
            }
            if (type == 401) {
                D_800B615C[D_800B648C].func = func_80044218;
                D_800B648C++;
            }
            if (type == 402) {
                D_800B615C[D_800B648C].func = func_80043560;
                D_800B648C++;
            }
            if (type == 403) {
                if (D_800B61A4->unk1A != 0) {
                    D_800B615C[D_800B648C].func = func_8003B40C;
                    D_800B648C++;
                } else {
                    D_800B615C[D_800B648C].func = func_80044C38;
                    D_800B648C++;
                }
            }
            if (type == 404) {
                D_800B615C[D_800B648C].func = func_8005F694;
                D_800B648C++;
            }
            if (type == 405) {
                D_800B615C[D_800B648C].func = func_80046CFC;
                D_800B648C++;
            }
            if (type == 406) {
                D_800B615C[D_800B648C].unk6 = 6;
                D_800B615C[D_800B648C].func = func_80046084;
                D_800B648C++;
            }
            if (type >= 500 && type < 599) {
                D_800B615C[D_800B648C].unk6 = type - 500;
                D_800B615C[D_800B648C].func = func_8003EEE4;
                D_800B648C++;
                D_800B615C[D_800B648C].unk6 = ((type - 500) << 8) + 0x12;
                D_800B615C[D_800B648C].func = func_8005DB00;
                D_800B648C++;
            }
            if (type >= 600 && type < 699) {
                D_800B615C[D_800B648C].unk6 = type - 500;
                D_800B615C[D_800B648C].func = func_8003EEE4;
                D_800B648C++;
                D_800B615C[D_800B648C].unk6 = ((type - 500) << 8) + 0x11;
                D_800B615C[D_800B648C].func = func_8005DB00;
                D_800B648C++;
            }
            if (type >= 2000 && type < 2900) {
                type -= 2000;
                if (type % 10 == 0) {
                    D_8018C780[type / 10].x0 = x;
                    D_8018C780[type / 10].z0 = z;
                } else {
                    D_8018C780[type / 10].x1 = x;
                    D_8018C780[type / 10].z1 = z;
                }
                if (D_800B64C4 < type / 10 + 1) {
                    D_800B64C4 = type / 10 + 1;
                }
            } else if (type >= 3000 && type < 3900) {
                type -= 3000;
                if (type / 10 > 32) {
                    D_800B6414 = -1;
                    continue;
                }
                if (type % 10 == 0) {
                    D_801F7724[type / 10].x0 = x;
                    D_801F7724[type / 10].z0 = z;
                } else {
                    D_801F7724[type / 10].x1 = x;
                    D_801F7724[type / 10].z1 = z;
                }
                if (D_800B6024 < type / 10 + 1) {
                    D_800B6024 = type / 10 + 1;
                }
            } else {
                if (type >= 1000 && type < 1100 && obj != NULL) {
                    obj->unk90[obj->unk8C].z = z;
                    obj->unk90[obj->unk8C].x = x;
                    obj->unk8C++;
                }
                if (type >= 4000 && type < 4004) {
                    D_800B615C[D_800B648C].unk6 = type - 4000;
                    D_800B615C[D_800B648C].func = func_800461D0;
                    D_800B648C++;
                    D_800B86D0[type - 4000].vx = x;
                    D_800B86D0[type - 4000].vz = z;
                }
            }
        }
        D_800B615C[D_800B648C].func = NULL;
        D_800B648C++;
    } while (cell--);
}
