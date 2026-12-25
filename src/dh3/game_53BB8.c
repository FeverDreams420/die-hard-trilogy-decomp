#include "common.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "task.h"
#include "dh3/game_types.h"
#include "dh3/game.h"
#include "dh3/effect/debris.h"
#include "dh3/effect/sprite.h"
#include "dh3/engine/system.h"
#include "dh3/game_53BB8.h"
#include "dh3/game_5D3DC.h"
#include "dh3/game_6B424.h"
#include "dh3/game_6DE04.h"
#include "dh3/gfx/flat_poly.h"
#include "dh3/level/level_setup.h"
#include "dh3/ui/results.h"
#include "dh3/ui/text.h"

s16 func_80074910(s32);
void func_80072A40(s16 mask);
s32 func_80028648(VECTOR *a, VECTOR *b);
s32 func_80028A48(VECTOR *a, VECTOR *b);
void func_8004DCC4(s32 arg);

INCLUDE_SDATA("asm/dh3/nonmatchings/game_53BB8", D_800B58C0);

typedef struct {
    u8 pad0[0x32];
    s16 unk32;
    s16 unk34;
    s16 unk36;
    u8 pad38[4];
    s16 unk3C;
    u8 pad3E[0x26];
} Unk80053BB8_Stats;

typedef struct {
    u8 pad0[8];
    s16 type;
    u8 padA[0x16];
    SVECTOR rot;
    u8 pad28[0x38];
    s16 unk60;
    u8 pad62[0x42];
    SVECTOR vel;
    u8 padAC[0x78];
    s16 unk124;
    u8 pad126[0x26];
    s16 unk14C;
    u16 unk14E;
    u8 pad150[0x76];
    s16 unk1C6;
    u8 pad1C8[0x16];
    s16 unk1DE;
} Unk80053BB8;

extern s16 D_800B5DC4;
extern s16 D_801F7528;
extern u16 D_800972F6;
void func_8006CC48(struct Task *parent, s32 arg1);
MATRIX *func_8002C658(SVECTOR *r, MATRIX *m);

void func_80053BB8(p)
Unk80053BB8 *p;
{
    Unk80053BB8_Stats *c = (Unk80053BB8_Stats *)&D_80092480[p->type];
    s32 max = c->unk36;
    s16 brake = p->unk14E & D_80097302;
    s16 mode;
    s16 slow;
    s16 accel;
    s16 speed;
    s16 grip;
    s16 step;
    s32 top;

    mode = p == (Unk80053BB8 *)D_800B659C && D_800B5D0C != 5 ? (s32)*(u16 *)&D_800B5DC4 : 1;
    slow = func_80071B7C(c->unk3C, c->unk3C >> 1, 0);
    accel = func_80071B7C(c->unk34, c->unk34 >> 1, 0);
    if ((p->unk14E & D_800972F6) && p->unk60 > 0) {
        brake = -1;
    }
    D_800B6594.vx = 0;
    D_800B6594.vz = 0;
    D_800B6594.vy = -p->rot.vy;
    func_8002C658(&p->rot, &D_801FA428);
    ApplyMatrix(&D_801FA428, &p->vel, &D_801F76D0);
    speed = (func_80028AF8(&p->vel) << 12) / max;
    grip = func_80071B7C(c->unk32, c->unk32 * 381 >> 9, speed);
    if (p->unk124 != 0) {
        grip = grip * 125 >> 6;
    }
    if (mode == 1 && !(D_80097300 & D_800B6224[0])) {
        grip = grip * 375 >> 9;
    }
    if (D_800B5D0C == 5) {
        grip = 200;
    }
    D_800B66BC.vx = func_8002881C(D_801F76D0.vx, 0, grip);
    if (p->unk14C < 8 && ABS(D_801F76D0.vx) > 0x100 && p->unk1DE == 0 && p->unk1C6 != 10) {
        func_800669C0((Unk800B659C *)p, D_801F76D0.vx);
        func_8006CD18(D_800B604C, 0xF);
        func_8006CC48(D_800B604C, 0x10);
        p->unk1DE = 0x20;
    }
    if (mode == 3) {
        top = c->unk3C * 10;
        mode = D_801F7528 * top >> 12;
        if (speed > 4000 && D_801F7528 > 200 && p->unk1DE == 0) {
            func_800669C0((Unk800B659C *)p, D_801F76D0.vx);
            func_8006CD18(D_800B604C, 0xF);
            func_8006CC48(D_800B604C, 0x10);
            p->unk1DE = 0x20;
        }
        step = func_80028CEC(p->unk60 * 16) / accel;
        if (step < 16) {
            step = 16;
        }
        D_801F76D0.vz = func_8002881C(D_801F76D0.vz, 0, mode);
        if (p->unk124 != 0) {
            D_800B66BC.vz = func_8002881C(D_801F76D0.vz, p->unk60 * 125 >> 6, step * 125 >> 6);
        } else {
            D_800B66BC.vz = func_8002881C(D_801F76D0.vz, p->unk60, step);
        }
    } else if (mode == 1) {
        if (brake != 0) {
            D_800B66BC.vz = func_8002881C(D_801F76D0.vz, 0, slow);
            if (speed > 4000 && p->unk1DE == 0) {
                func_800669C0((Unk800B659C *)p, D_801F76D0.vx);
                func_8006CD18(D_800B604C, 0xF);
                func_8006CC48(D_800B604C, 0x10);
                p->unk1DE = 0x20;
            }
        } else {
            step = func_80028CEC(p->unk60 * 16) / accel;
            if (step < 16) {
                step = 16;
            }
            if (p->unk124 != 0) {
                D_800B66BC.vz = func_8002881C(D_801F76D0.vz, p->unk60 * 125 >> 6, step * 125 >> 6);
            } else {
                D_800B66BC.vz = func_8002881C(D_801F76D0.vz, p->unk60, step);
            }
        }
    }
    D_800B6594.vx = 0;
    D_800B6594.vz = 0;
    D_800B6594.vy = p->rot.vy;
    func_8002CCB4(&p->rot, &D_801FA428);
    ApplyMatrix(&D_801FA428, &D_800B66BC, &D_801F76D0);
    p->vel.vz = D_801F76D0.vz;
    p->vel.vx = D_801F76D0.vx;
}

typedef struct {
    u8 pad0[0x3A];
    s16 unk3A;
    u8 pad3C[4];
    s16 unk40;
    s16 unk42;
    u8 pad44[4];
    s16 unk48;
    u8 pad4A[0x1A];
} Unk8005420C_Stats;

typedef struct {
    u8 pad0[8];
    s16 type;
    u8 padA[0x56];
    s16 unk60;
    u8 pad62[0xB2];
    s16 unk114;
    u8 pad116[0x38];
    u16 unk14E;
    u8 pad150[0x10];
    s16 unk160;
    u8 pad162[0x30];
    s16 unk192;
} Unk8005420C;

extern s16 D_801F7520;
extern u16 D_800972F8;
extern u16 D_800972FA;

extern s16 D_800B5DC4;

void func_8005420C(p)
Unk8005420C *p;
{
    Unk8005420C_Stats *c;
    s16 mode;
    s16 a;
    s16 turn;
    s16 back;
    s16 x;
    s16 k;

    c = (Unk8005420C_Stats *)&D_80092480[p->type];
    mode = (p == (Unk8005420C *)D_800B659C && D_800B5D0C != 5) ? (s32)*(u16 *)&D_800B5DC4 : 1;
    if (p->unk14E & D_80097300) {
        a = c->unk42;
    } else {
        a = c->unk42 * 2;
    }
    turn = func_80071B7C(c->unk40, c->unk40 >> 1, p->unk160);
    back = func_80071B7C(0, p->unk192, p->unk160);
    if (mode == 3) {
        x = (D_801F7520 << 20) >> 16;
        if (D_800B61A4->unk1C < x) {
            if (D_800B61A4->unk1C == D_800B61A4->unk10) {
                D_800B61A4->unk10 = 0xC00;
                D_800B61A4->unk1C = 0x800;
                D_800B61A4->unk8 = 0x400;
            }
            a = ((x - D_800B61A4->unk1C) << 12) / (D_800B61A4->unk10 - D_800B61A4->unk1C);
        } else {
            if (D_800B61A4->unk1C == D_800B61A4->unk8) {
                D_800B61A4->unk10 = 0xC00;
                D_800B61A4->unk1C = 0x800;
                D_800B61A4->unk8 = 0x400;
            }
            a = ((x - D_800B61A4->unk1C) << 12) / (D_800B61A4->unk1C - D_800B61A4->unk8);
        }
        if (a > 0) {
            a -= 0x400;
            if (a < 0) {
                a = 0;
            }
        } else {
            a += 0x400;
            if (a > 0) {
                a = 0;
            }
        }
        a = (a << 12) / 0xC00;
        if (a > 0x1000) {
            a = 0x1000;
        }
        if (a < -0x1000) {
            a = -0x1000;
        }
        if (p->unk60 >= 0) {
            p->unk114 = a * c->unk40 >> 11;
        } else {
            p->unk114 = a * c->unk40 >> 11;
        }
    } else if (mode == 1) {
        if (p->unk14E & D_800972F8) {
            if (func_80028CEC(p->unk60) < c->unk48) {
                p->unk60 = func_8002881C(p->unk60, c->unk48, c->unk3A);
            } else if (p->unk60 > 0) {
                p->unk114 = func_8002881C(p->unk114, -turn, a);
            } else {
                p->unk114 = func_8002881C(p->unk114, turn, a);
            }
        } else if (p->unk14E & D_800972FA) {
            if (func_80028CEC(p->unk60) < c->unk48) {
                p->unk60 = func_8002881C(p->unk60, c->unk48, c->unk3A);
            } else if (p->unk60 > 0) {
                p->unk114 = func_8002881C(p->unk114, c->unk40, a);
            } else {
                p->unk114 = func_8002881C(p->unk114, -c->unk40, a);
            }
        } else {
            p->unk114 = func_8002881C(p->unk114, back, a);
        }
    }
}

typedef struct {
    u8 pad0[0x20];
    s16 limit[3];
    u8 pad26[0x10];
    s16 unk36;
    s16 unk38;
    s16 unk3A;
    s16 unk3C;
    s16 unk3E;
    u8 pad40[8];
    s16 unk48;
    u8 pad4A[0x1A];
} Unk800545F8_Stats;

typedef struct {
    u8 pad0[8];
    s16 type;
    u8 padA[0x56];
    s16 unk60;
    u8 pad62[0xB4];
    s16 level;
    u8 pad118[0x36];
    u16 unk14E;
    u8 pad150[0x8C];
    s16 unk1DC;
} Unk800545F8;

extern s16 D_801F7524[];
extern u16 D_800972F6;
extern u16 D_800972F8;
extern u16 D_800972FA;

extern s16 D_800B5DC4;

void func_800545F8(p)
Unk800545F8 *p;
{
    Unk800545F8_Stats *c = (Unk800545F8_Stats *)&D_80092480[p->type];
    s32 max = c->unk36;
    s16 brake = p->unk14E & D_80097302;
    s16 mode;
    s32 top;

    mode = (p == (Unk800545F8 *)D_800B659C && D_800B5D0C != 5) ? (s32)*(u16 *)&D_800B5DC4 : 1;
    if (mode == 3) {
        D_801F7524[0] -= 0x40;
        D_801F7524[2] -= 0x40;
        if (D_801F7524[0] < 0) {
            D_801F7524[0] = 0;
        }
        if (D_801F7524[2] < 0) {
            D_801F7524[2] = 0;
        }
        if (D_801F7524[2] > 100) {
            D_801F7524[2] = 100;
        }
        if (D_801F7524[0] > 100) {
            D_801F7524[0] = 100;
        }
        D_801F7524[0] = D_801F7524[0] * 255 / 100;
        D_801F7524[2] = D_801F7524[2] * 255 / 100;
        p->unk60 = func_8002881C(p->unk60, 0, (s16)(D_801F7524[2] * c->unk3C >> 8));
        if (D_800972F6 & D_800B6224[0]) {
            if (p->unk1DC != 0 && p->unk60 > 0) {
                p->unk60 = 0;
            }
            p->unk60 = func_8002881C(p->unk60, -c->unk38, c->unk3A);
        } else {
            top = max * 16;
            p->unk60 = func_8002881C(p->unk60, (s16)(D_801F7524[0] * top >> 12), c->limit[p->level]);
        }
    } else if (mode == 1) {
        if ((p->unk14E & D_800972F6) && p->unk60 > 0) {
            brake = -1;
        }
        if (p->unk14E & D_80097300) {
            p->unk60 = func_8002881C(p->unk60, max, c->limit[p->level]);
        } else if (brake != 0) {
            if (p->unk1DC != 0 && p->unk60 > 0) {
                p->unk60 = 0;
            }
            p->unk60 = func_8002881C(p->unk60, 0, c->unk3C);
        } else if (p->unk14E & D_800972F4[0]) {
            p->unk60 = func_8002881C(p->unk60, c->unk48, c->unk3A);
        } else if (p->unk14E & D_800972F6) {
            if (p->unk1DC != 0 && p->unk60 > 0) {
                p->unk60 = 0;
            }
            p->unk60 = func_8002881C(p->unk60, -c->unk38, c->unk3A);
        } else if (!(p->unk14E & D_800972F8) && !(p->unk14E & D_800972FA)) {
            p->unk60 = func_8002881C(p->unk60, 0, c->unk3E * 4);
        }
    }
}

typedef struct {
    u8 pad0[8];
    s16 type;
    u8 padA[0x56];
    s16 unk60;
    u8 pad62[0xB4];
    s16 level;
} Unk80054A04;

void func_80054A04(Unk80054A04 *p) {
    Unk80092480 *e = &D_80092480[p->type];

    if (p->level < 3 && p->unk60 > e->limit[p->level]) {
        p->level++;
        p->unk60 -= e->step;
    }
    if (p->level != 0 && p->unk60 < e->limit[p->level - 1] - e->step - 1) {
        p->level--;
    }
}

typedef struct {
    u8 pad0[0x22];
    s16 unk22;
    u8 pad24[0xF4];
    s16 unk118;
} Unk80054ABC;

void func_80054ABC(Unk80054ABC *obj) {
    obj->unk22 += obj->unk118 >> 2;
    obj->unk118 = func_8002881C(obj->unk118, 0, 4);
}

typedef struct {
    u8 pad0[0x22];
    s16 unk22;
    u8 pad24[0x2C];
    VECTOR pos;
    u8 pad60[0x44];
    SVECTOR vel;
    u8 padAC[0x68];
    s16 unk114;
    u8 pad116[0x36];
    s16 unk14C;
} Unk80054B08;

void func_80053BB8();
void func_8005420C();
void func_800545F8();

void func_80054B08() {
    Unk80054B08 *p = (Unk80054B08 *)D_800B604C->vals;
    s16 d;

    if (p->unk14C < 8 || func_80028AF8(&p->vel) < 0x80) {
        func_80053BB8(p);
        func_8005420C(p);
        func_80054ABC((Unk80054ABC *)p);
        func_800545F8(p);
        func_80054A04((Unk80054A04 *)p);
    }
    p->pos.vx += p->vel.vx;
    p->pos.vz += p->vel.vz;
    d = func_80028AF8(&p->vel);
    if (d >= 0x40) {
        if (d < 0x400) {
            p->unk22 += (p->unk114 * (s16)func_80071B7C(0x800, 0x400, d * 4)) >> 12;
        } else {
            p->unk22 += p->unk114 >> 2;
        }
    }
}

void func_80054C10(s16 i) {
    s16 v;

    D_8018CC68.unk0 = 0;
    D_8018CC68.unk2 = 0;
    D_8018CC68.unk4 = 0;
    D_8018CC68.unk6 = 0x400;
    D_8018CC68.unk16 = 0;
    if (D_800B6C50[i] == 4) {
        D_8018CC68.unk12 = 0x3FFF;
        v = 0x3A;
    } else if (D_800B6C50[i] == 6) {
        D_8018CC68.unk12 = 0x3FFF;
        v = 0x29;
    } else if (D_800B6C50[i] == 5) {
        D_8018CC68.unk12 = 0x3FFF;
        v = 0x47;
    } else if (D_800B6C50[i] == 1) {
        D_8018CC68.unk12 = 0x2EDF;
        v = 0x28;
    } else {
        D_8018CC68.unk12 = 0x3FFF;
        v = 0x34;
    }
    D_8018CC68.unk8 = v;
}

void func_80054CE4(s16 i) {
    if (i != -1) {
        if (i < 0 || i >= 0x18) {
            func_80072374(func_8006B42C, 0);
        }
        func_80068BD4(i);
    }
}

void func_80054D3C(void) {
    func_800728A4();
}

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
    u8 pad20[0x30];
    s16 unk50;
    s16 unk52;
    s16 unk54;
    u8 pad56[0x1C];
    s16 unk72;
    u8 pad74[0x16];
    s16 unk8A;
    s16 unk8C;
} Unk80054D5C;

void func_80057400(void);

void func_80054D5C(Unk80054D5C *p) {
    if (D_800B605C != 0 && func_80028A48(&p->pos, &D_801FA648) < D_800B605C) {
        func_800606D8(&p->pos);
        p->unk72 = 0x60;
        p->unk8A = func_80074910(0x20) + 0x40;
        p->unk8C = 0x40;
        p->unk50 = func_80074910(0x10) - 8;
        p->unk54 = func_80074910(0x10) - 8;
        func_8003C6B8(&p->pos);
        D_800B604C->flags = 0x21;
        D_800B604C->func = func_80057400;
    }
    if (D_800B5DD4 != 0 && func_80028A48(&p->pos, &D_801981F4) > D_800B5DD4) {
        p->unk72 = 0x60;
        p->unk8A = func_80074910(0x20) + 0x40;
        p->unk8C = 0x40;
        p->unk50 = D_800B5D54.vx;
        p->unk54 = D_800B5D54.vz;
        p->unk52 = 0;
        D_800B604C->func = func_80057400;
    }
}

typedef struct Unk80054EB0_Node {
    s32 unk0;
    struct Unk80054EB0_Node *next;
    u8 pad8[8];
    VECTOR pos;
    u8 pad20[2];
    s16 unk22;
} Unk80054EB0_Node;

typedef struct {
    u8 pad0[0x24];
    Unk80054EB0_Node *list;
    u8 pad28[0xF8];
    s16 unk120;
    s16 unk122;
} Unk80054EB0;

extern s16 D_800B5EE4;

s16 func_80054EB0(VECTOR *pos, s16 angle) {
    Unk80054EB0 *d = (Unk80054EB0 *)D_801F80B0[11]->vals;
    Unk80054EB0_Node *n;
    Unk80054EB0_Node *o;
    s16 i;
    s32 diff;
    s32 lim;
    s32 max;
    s32 d2;

    max = 0x1C;
    i = 0x7F;
    d->unk120 = 0;
    d->unk122 = 0;
    n = d->list;
    do {
        if (n->unk0 == 0) {
            o = n;
            if (abs(((s32)(((u16)n->unk22 - (u16)D_800B659C->unk22) << 20) >> 20)) < 0x200) {
                d->unk120++;
            } else {
                d->unk122++;
            }
            lim = 0x800;
            if (D_800B5EE4 == 2) {
                lim = 0x400;
            }
            if (func_80028A48(&o->pos, pos) < lim) {
                d2 = o->unk22 == angle;
                if (d2 < 0x200) {
                    return -1;
                }
            }
        }
        n = n->next;
        if (n->unk0 > max) {
            break;
        }
    } while (i--);
    return 0;
}

typedef struct {
    u8 pad0[0xC];
    s32 unkC;
    u8 pad10[4];
    s32 unk14;
    u8 pad18[4];
    s16 unk1C;
} Unk80055018;

s16 func_80054EB0(VECTOR *pos, s16 angle);
void func_80058154(void);
extern s32 func_8005648C(s32 size, struct Task *t);

s16 func_80055018(u16 type, u16 x, u16 z) {
    char buf[200];
    VECTOR v;
    Unk80055018 *d = (Unk80055018 *)D_801F80B0[11]->vals;
    VECTOR *pl = (VECTOR *)((u8 *)D_801F80B0[3]->vals + 0x10);
    struct Task *t;
    VECTOR *q;
    s32 vx;
    s32 vz;

    if ((type >> 12) != 0xD) {
        return 0;
    }
    if (D_800B5E84 >= 0x15) {
        return 0;
    }
    vx = x << 8;
    v.vx = vx + 0x80;
    vz = z << 8;
    v.vz = vz + 0x80;
    if (func_8002AD34(v.vx, v.vz) == 1) {
        return 0;
    }
    if (func_80054EB0(&v, -1) != 0) {
        return 0;
    }
    t = func_80072768(D_801F80B0[3], func_80058154, 0xC4);
    if (t == NULL) {
        return 0;
    }
    q = (VECTOR *)((u8 *)t->vals + 0x10);
    t->flags = 0x21;
    q->vx = vx;
    q->vz = vz;
    q->vy = (s16)func_80028BF0(q);
    func_8005648C(0x100, t);
    d->unkC = pl->vx;
    d->unk14 = pl->vz;
    d->unk1C = func_80074910(100) + 0x200;
    D_800B5E84++;
    return -1;
}

typedef struct {
    u8 pad0[0x10];
    VECTOR unk10;
    u8 pad20[0x2];
    s16 unk22;
    u8 pad24[0x4];
    s32 unk28;
    u8 pad2C[0x44];
    s32 unk70;
    u8 pad74[0x44];
    s16 unkB8;
} Unk80055180;

typedef struct {
    u8 pad0[0x10];
    VECTOR unk10;
    u8 pad20[0x2];
    s16 unk22;
    u8 pad24[0x4];
    s32 unk28;
    u8 pad2C[0x8C];
    u8 unkB8;
} Unk80055180_Q;

typedef struct {
    u8 pad0[0x6];
    s16 unk6;
    u8 pad8[0x118];
    s16 unk120;
    s16 unk122;
} Unk80055180_Ctl;

extern s16 D_80093894[];
extern s16 D_8009386C[];
extern s16 D_800B56B4;

void func_80057CE4(void);

s32 func_80055180(a, x, z, k)
u16 a;
u16 x;
u16 z;
s16 k;
{
    u8 unused[200];
    VECTOR pos;
    Unk80055180_Ctl *ctl = (Unk80055180_Ctl *)D_801F80B0[11]->vals;
    s32 i = a >> 12;
    u16 t = i;
    struct Task *task;
    s16 r;
    s32 n;
    s32 c;
    s16 d;

    if (D_80093894[i] != 0) {
        if (t == 14) {
            Unk80055180 *p;

            if (D_800B62A4 < func_80071B7C(0, 15, D_800B61A4->unk6)) {
                if (k != 0) {
                    return 0;
                }
                if (D_800B5EE4 == 1) {
                    return -1;
                }
                if (D_800B56B4 != 0) {
                    return 0;
                }
                if (D_801F80B0[20] != NULL) {
                    return -1;
                }
                task = func_80072768(D_801F80B0[3], func_8003D580, 0xD0);
                if (task != NULL) {
                    D_800B56B4 = 1;
                    task->flags = 0x31;
                    p = (Unk80055180 *)task->vals;
                    p->unk10.vx = (x << 8) + 0x80;
                    p->unk10.vz = (z << 8) + 0x80;
                    p->unk10.vy = (s16)func_80028BF0(&p->unk10);
                    p->unkB8 = -1;
                    p->unk70 = 0;
                    D_800B62A4++;
                }
                return -1;
            }
        } else {
            Unk80055180_Q *q;

            if (D_800B6454 < 10) {
                d = (((u16)D_8009386C[t] - D_800B659C->unk22) << 20) >> 20;
                if (k == 0) {
                    if (abs(d) > 0x200 && abs(d) < 0x5DC) {
                        return 0;
                    }
                }
                D_800B5EFC[0] = x;
                D_800B5EFC[2] = z;
                D_800B5EFC[1] = t;
                pos.vx = (x << 8) + 0x80;
                pos.vz = (z << 8) + 0x80;
                r = func_8002AD34(pos.vx, pos.vz);
                if (r == 1) {
                    return -1;
                }
                if (func_8003F5B0()) {
                    return -1;
                }
                if (D_801F80B0[20] != NULL) {
                    return -1;
                }
                if (D_801F80B0[9] != NULL) {
                    return -1;
                }
                if (func_80054EB0(&pos, D_8009386C[t])) {
                    return 0;
                }
                if (r != 2) {
                    if (abs(d) < 0x200) {
                        if (ctl->unk122 <= 0) {
                            return 0;
                        }
                        if (ctl->unk120 > 4) {
                            return 0;
                        }
                    } else {
                        if (ctl->unk122 > 2) {
                            return 0;
                        }
                        if (ctl->unk120 <= 0) {
                            return 0;
                        }
                    }
                    task = func_80072768(D_801F80B0[3], func_80057CE4, 0xC4);
                } else {
                    task = func_80072768(D_801F80B0[3], func_80058154, 0xC4);
                }
                if (task != NULL) {
                    q = (Unk80055180_Q *)task->vals;
                    task->flags = 0x21;
                    func_8006B48C(0x14, &q->unk28);
                    n = func_80074910(0x100);
                    c = x << 8;
                    n = (s16)n + 0x40;
                    c += n;
                    q->unk10.vx = c;
                    n = func_80074910(0x100);
                    c = z << 8;
                    n = (s16)n + 0x40;
                    c += n;
                    q->unk10.vz = c;
                    if (r == 2) {
                        D_800B5E84++;
                        q->unk22 = D_8009386C[t] + 0x400;
                    } else {
                        D_800B6454++;
                        q->unk22 = D_8009386C[t];
                    }
                    q->unkB8 = k;
                    func_8005648C(0x100, (struct Task *)q);
                    ctl->unk6 = 3;
                }
                return -1;
            }
        }
    }
    return 0;
}

typedef struct Unk800555EC_Node {
    s32 id;
    struct Unk800555EC_Node *next;
} Unk800555EC_Node;

typedef struct {
    u8 pad0[0x20];
    Unk800555EC_Node n[32];
} Unk800555EC;

void func_800555EC(void) {
    Unk800555EC *p = (Unk800555EC *)D_801F80B0[11]->vals;
    s16 i;

    for (i = 0; i < 32; i++) {
        p->n[i].next = &p->n[i + 1];
        p->n[i].id = i;
    }
    p->n[31].id = 0xFFFF;
    p->n[0].id = 1;
}

void func_80055648(void) {
    u8 unused[24];
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 padA;
    s32 unkC;
    s32 pad10;
    s32 unk14;
    s32 pad18;
    s16 unk1C;
} Unk80055654;

void func_800556D8(void);

void func_80055654(void) {
    Unk80055654 *p = (Unk80055654 *)D_800B604C->vals;

    D_800B6454 = 0;
    D_800B62A4 = 0;
    D_800B5E84 = 0;
    D_800B56B4 = 10;
    p->unk6 = 1;
    p->unk0 = 0;
    p->unk2 = 0;
    p->unk8 = 0;
    p->unkC = 0;
    p->unk14 = 0;
    p->unk1C = 0;
    func_800555EC();
    func_80055648();
    D_800B604C->func = func_800556D8;
}

void func_80056B08();
void func_8005676C();

void func_800556D8(void) {
    Unk80055654 *p = (Unk80055654 *)D_800B604C->vals;
    s16 diff;
    s16 n;

    if (D_800B5D74 == 0) {
        if (p->unk6 != 0) {
            p->unk6--;
        }
        if (D_800B56B4 != 0) {
            D_800B56B4--;
        }
        if (p->unk6 == 0) {
            diff = ((s16)(D_800B6126 - p->unk4) << 20) >> 20;
            if (D_800B5EE4 == 2 && (D_800B5F64 & 4)) {
                n = 3;
            } else {
                n = 2;
            }
            if (diff > 0x20) {
                func_80056B08(p->unk4 + 0x100, D_800B6126 + 0x200, 1, p->unk8, n);
            } else if (diff < -0x20) {
                func_80056B08(D_800B6126 - 0x200, p->unk4 - 0x100, 0, p->unk8, n);
            } else {
                func_8005676C(p->unk2, p->unk8);
            }
            p->unk4 = D_800B6126;
        }
    }
    func_800555EC();
    p->unk2 = (p->unk2 + 1) & 1;
    if (p->unk2 != 0) {
        p->unk8 = (p->unk8 + 1) & 3;
    }
}

void func_80055868(void) {
    s16 i = 3;

    D_800B659C->unk174 = D_800B659C->unk176 = 0xA00;
    do {
        if (D_800B659C->unkF4[i] == 0) {
            D_800B659C->unkF4[i] = -(s16)func_80074910(0x4B);
        }
    } while (i--);
}

// NON_MATCHING: a load lands after the prologue instead of before it
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh3/nonmatchings/game_53BB8", func_800558FC);
#else
typedef struct {
    u8 pad0[0xE];
    s16 unkE;
    u8 pad10[0x40];
    s32 unk50;
    s32 unk54;
    s32 unk58;
    s32 pad5C;
    s16 unk60;
    u8 pad62[0x42];
    s16 unkA4;
    s16 padA6;
    s16 unkA8;
} Unk800558FC;

extern VECTOR D_800BA208;
extern VECTOR D_800BA1A4;
extern void *D_800B6144;
extern s16 D_800B63BC;
extern s16 D_800B5D74;
void func_8006772C(void);

void func_800558FC(Unk800558FC *p, s16 back) {
    D_800B6144 = p;
    if (p == (Unk800558FC *)D_800B659C) {
        D_800B64E4 = -1;
        D_800B63BC++;
        func_80055868();
        D_800B61EC = 2;
        func_8006772C();
    }
    if (p->unkE != 4) {
        if (D_800B5D74 != 0) {
            p->unk60 = D_800B659C->unk60 * 475 >> 9;
        }
        if (back) {
            p->unk50 -= D_800BA208.vx << 7;
            p->unk58 -= D_800BA208.vz << 7;
            p->unkA4 -= D_800BA1A4.vx << 5;
            p->unkA8 -= D_800BA1A4.vz << 5;
        } else {
            p->unk50 += D_800BA208.vx << 7;
            p->unk58 += D_800BA208.vz << 7;
            p->unkA4 += D_800BA1A4.vx << 5;
            p->unkA8 += D_800BA1A4.vz << 5;
        }
    }
}
#endif

typedef struct {
    u8 pad0[0xA];
    s16 unkA;
    s16 padC;
    s16 state;
    VECTOR pos;
    SVECTOR rot;
    u8 pad28[0x10];
    SVECTOR unk38;
    u8 pad40[0x10];
    union {
        struct {
            s16 vx;
            s16 vy;
            s16 vz;
        } s;
        VECTOR l;
    } vel;
    s16 unk60;
    u8 pad62[0x10];
    s16 unk72;
    s16 unk74;
    u8 pad76[0x18];
    s16 unk8E;
    s16 pad90;
    s16 unk92;
    u8 pad94[0x10];
    s16 unkA4;
    s16 padA6;
    s16 unkA8;
    u8 padAA[0x6E];
    s16 unk118;
} Unk80055A9C;

extern VECTOR D_800BA084;
extern VECTOR D_800BA094;
extern VECTOR D_800BA1A4;
extern VECTOR D_800BA208;
void func_80027E5C(SVECTOR *v);
void func_800558FC();

void func_80055A9C(a, b, arg2, amount)
    Unk80055A9C *a;
    Unk80055A9C *b;
    s32 arg2;
    s16 amount;
{
    VECTOR unused;
    SVECTOR n;
    s32 d;

    d = func_80028A48(&a->pos, &b->pos) * 2;
    if (d == 0) {
        d = 2;
    }
    if (a->state >= 2) {
        D_800BA084.vx = a->unkA4 >> 5;
        D_800BA084.vz = a->unkA8 >> 5;
    } else {
        func_80028310(&a->rot, &a->unk38, &D_80091BA8, &D_800BA084);
    }
    if (b->state >= 2) {
        D_800BA094.vx = b->unkA4 >> 5;
        D_800BA094.vz = b->unkA8 >> 5;
    } else {
        func_80028310(&b->rot, &b->unk38, &D_80091BA8, &D_800BA094);
    }
    n.vy = 0;
    n.vx = D_800BA084.vx - D_800BA094.vx;
    n.vz = D_800BA084.vz - D_800BA094.vz;
    func_80027E5C(&n);
    amount = amount * 625 >> 9;
    D_800BA1A4.vx = n.vx * 32 >> 12;
    D_800BA1A4.vz = n.vz * 32 >> 12;
    if (amount > 0x100) {
        amount = 0x100;
    }
    D_800BA208.vx = (b->pos.vx - a->pos.vx) * amount / d;
    D_800BA208.vz = (b->pos.vz - a->pos.vz) * amount / d;
    if (a->state >= 2) {
        func_800558FC(a, -1, b->state);
        if (b->state == 4) {
            D_800BA1A4.vx = n.vx * 128 >> 12;
            D_800BA1A4.vz = n.vz * 128 >> 12;
            a->vel.l.vx -= D_800BA208.vx << 6;
            a->vel.l.vz -= D_800BA208.vz << 6;
            a->unkA4 = -D_800BA1A4.vx * 2;
            a->unkA8 = -D_800BA1A4.vz * 2;
            a->unk60 = 0;
            a->unk118 = func_80074910(d / 16);
        }
    }
    if (b->state >= 2) {
        func_800558FC(b, 0, a->state);
        if (a->state == 4) {
            D_800BA1A4.vx = n.vx * 128 >> 12;
            D_800BA1A4.vz = n.vz * 128 >> 12;
            b->vel.l.vx += D_800BA208.vx << 6;
            b->vel.l.vz += D_800BA208.vz << 6;
            b->unkA4 = D_800BA1A4.vx * 2;
            b->unkA8 = D_800BA1A4.vz * 2;
            b->unk60 = 0;
            b->unk118 = func_80074910(d / 16);
        }
    }
    if (a->state == 0) {
        a->pos.vx -= D_800BA208.vx;
        a->pos.vz -= D_800BA208.vz;
        if (b->state >= 2) {
            if (b->state == 4) {
                a->vel.s.vx = -n.vx / 48;
                a->vel.s.vz = -n.vz / 48;
                a->vel.s.vy = 0;
                a->unk72 = 20;
            } else {
                a->vel.s.vx = -D_800BA1A4.vx * 3 + D_800BA094.vx;
                a->vel.s.vz = -D_800BA1A4.vz * 3 + D_800BA094.vz;
                a->vel.s.vy = 0;
                a->unk72 = 0x20;
            }
        }
        a->unk74 = a->unkA >> 2;
        a->unk92 = func_80074910(200) - 100;
        if (a->unk8E == 0) {
            a->unk8E = -func_80074910(0x40) + 0x20;
        }
    } else if (a->state == 1) {
        a->pos.vx -= D_800BA208.vx;
        a->pos.vz -= D_800BA208.vz;
        if (b->state >= 2) {
            a->vel.s.vx = -D_800BA1A4.vx * 3 + D_800BA094.vx / 2;
            a->vel.s.vz = -D_800BA1A4.vz * 3 + D_800BA094.vz / 2;
            a->vel.s.vy = 0;
        }
        a->unk72 = 0x10;
        a->unk74 = a->unkA >> 4;
    }
    if (b->state == 0) {
        b->pos.vx += D_800BA208.vx;
        b->pos.vz += D_800BA208.vz;
        if (a->state >= 2) {
            if (b->state == 4) {
                b->vel.s.vx = n.vx / 48;
                b->vel.s.vz = n.vz / 48;
                b->vel.s.vy = 0;
                b->unk72 = 20;
            } else {
                b->vel.s.vx = D_800BA1A4.vx * 2 + D_800BA084.vx;
                b->vel.s.vz = D_800BA1A4.vz * 2 + D_800BA084.vz;
                b->vel.s.vy = 0;
                b->unk72 = 0x20;
            }
        }
        b->unk74 = b->unkA >> 2;
        b->unk92 = func_80074910(200) - 100;
        if (b->unk8E == 0) {
            b->unk8E = -func_80074910(0x40) + 0x20;
        }
    } else if (b->state == 1) {
        b->pos.vx += D_800BA208.vx;
        b->pos.vz += D_800BA208.vz;
        if (a->state >= 2) {
            b->vel.s.vx = D_800BA1A4.vx * 2 + D_800BA084.vx / 2;
            b->vel.s.vz = D_800BA1A4.vz * 2 + D_800BA084.vz / 2;
            b->vel.s.vy = 0;
            b->unk72 = 0x10;
        }
        b->unk74 = a->unkA >> 4;
    }
}

typedef struct {
    u8 pad0[0xA];
    s16 unkA;
    s16 unkC;
    s16 unkE;
    VECTOR pos;
    u8 pad20[2];
    s16 unk22;
    u8 pad24[4];
    u32 unk28;
    u8 pad2C[4];
    u32 unk30;
    u8 pad34[8];
    s16 unk3C;
    u8 pad3E[0x2A];
    s16 unk68;
    s16 unk6A;
    u8 pad6C[2];
    s16 unk6E;
} Unk800562F8;

extern s32 D_800B5D94;

s16 func_80056C24(Unk800562F8 *a, Unk800562F8 *b, s32 c);
void func_80055A9C();

s32 func_800562F8(Unk800562F8 *a, Unk800562F8 *b) {
    s16 hit;
    s16 ang;
    s16 rel;
    s16 r;
    s32 dy;

    dy = a->pos.vy - b->pos.vy;
    if (ABS(dy) >= 0xFB) {
        return 0;
    }
    hit = func_80056C24(a, b, -1);
    if (hit != 0) {
        func_80055A9C(a, b, 0, hit);
        ang = (s16)(a->unk22 - b->unk22);
        if (a->unkE != 2) {
            a->unk6A = 2;
        }
        return (ang << 20) >> 20;
    }
    ang = ((s16)(func_80028648(&b->pos, &a->pos) - a->unk22) << 20) >> 20;
    rel = ang;
    if (a->unkC < D_800B5D94) {
        return 0;
    }
    if (a->unk6E != 0) {
        rel = 0x1000 - ang;
    }
    r = rel;
    if (func_80028CEC(r) >= 0x3FD) {
        return 0;
    }
    if (a->unkE != 0) {
        return 0;
    }
    a->unk6A = 2;
    if (func_80028CEC(r) > 0x100 && D_800B5D94 > 0x3E8) {
        return 0;
    }
    if (a->unk3C > 0x20) {
        a->unk68 = -8;
    } else {
        a->unk68 = 0;
    }
    if (D_800B5D94 <= 0x300) {
        a->unk68 = -16;
    }
    return 0;
}

typedef struct {
    struct Node *next;
    struct Node *prev;
} Unk8005648C_Node;

typedef struct {
    u8 pad0[0x24];
    Unk8005648C_Node list[29];
} Unk8005648C;

s32 func_8005648C(s32 size, struct Task *t) {
    Unk8005648C_Node *node = (Unk8005648C_Node *)t;
    Unk8005648C *p = (Unk8005648C *)D_801F80B0[11]->vals;
    s16 k;

    if ((s16)size < 0) {
        return 0;
    }
    k = (s16)size >> 7;
    if (k > 28) {
        k = 28;
    }
    node->prev = p->list[k].next;
    node->next = NULL;
    p->list[k].next = (struct Node *)node;
    return -1;
}

typedef struct Unk800564EC_Node {
    s32 key;
    struct Unk800564EC_Node *next;
} Unk800564EC_Node;

typedef struct {
    Unk800564EC_Node *head;
    s32 pad;
} Unk800564EC_Bucket;

typedef struct {
    u8 pad0[2];
    s16 unk2;
    u8 pad4[0x20];
    Unk800564EC_Bucket b[31];
} Unk800564EC_Grid;

extern void *D_800B6144;

s16 func_800564EC(s16 id, void *p) {
    Unk800564EC_Grid *g = (Unk800564EC_Grid *)D_801F80B0[11]->vals;
    Unk800564EC_Node *n;
    s16 hit = 0;
    u16 i = 0;
    u16 r;
    s16 row;
    s32 last;

    if (id < 0) {
        return 0;
    }
    row = id >> 7;
    if (D_800B613C == 7) {
        row = 10;
    }
    D_800B64E4 = 0;
    D_800B6144 = NULL;
    if (row > 26) {
        row = 26;
    }
    last = row + 4;
    if (last > 30) {
        last = 30;
    }
    if (row < 4) {
        n = g->b[0].head;
    } else {
        n = g->b[row - 4].head;
    }
    while (i++ < 100) {
        if (n->key == 0) {
            if (g->unk2 != 0) {
                r = func_800562F8((Unk800562F8 *)n, p);
            } else {
                r = func_800562F8(p, (Unk800562F8 *)n);
            }
            if (r != 0) {
                hit = r;
            }
        }
        n = n->next;
        if (n->key > last) {
            break;
        }
    }
    if (i < 100) {
        ((Unk800564EC_Node *)p)->next = g->b[row].head;
        ((Unk800564EC_Node *)p)->key = 0;
        g->b[row].head = p;
        return hit;
    }
}

extern s16 D_800938BC[];
extern s16 D_800938C4[];

u16 func_80056B74();

s32 func_80056690(x, z, arg2, arg3, k)
s32 x;
s32 z;
s32 arg2;
s32 arg3;
s16 k;
{
    s16 i;
    s16 tx;
    s16 tz;

    i = 4;
    while (i--) {
        tx = x * 2 + D_800938BC[i];
        tz = z * 2 + D_800938C4[i];
        if ((s16)func_80055180(func_80056B74(tx, tz), tx, tz, k)) {
            return -1;
        }
    }
    return 0;
}

// NON_MATCHING: register choice, 34 instructions
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh3/nonmatchings/game_53BB8", func_8005676C);
#else
typedef struct {
    s16 angle;
    u16 dx;
    u16 dz;
} Unk80087B04;

extern Unk80087B04 D_80087B04[];
extern s16 D_80091254[];

void func_8005676C(forward, a, b)
s16 forward;
s16 a;
s16 b;
{
    s16 cellX = D_801981F4.vx >> 9;
    s16 cellZ = D_801981F4.vz >> 9;
    s16 lo = (D_800B6126 & 0xFFF) - 0x80;
    s16 hi = (D_800B6126 & 0xFFF) + 0x80;
    s16 k;
    s16 x;
    s16 z;
    s16 *tbl;

    if (lo < 0) {
        lo += 0x1000;
        hi += 0x1000;
    }
    if (forward) {
        tbl = D_80091254;
        k = tbl[lo / 128];
        while (D_80087B04[k].angle < lo) {
            k++;
        }
        for (; hi >= D_80087B04[k].angle; k++) {
            x = cellX + D_80087B04[k].dx;
            z = cellZ + D_80087B04[k].dz;
            func_80056690(x, z, a, b, 0);
        }
    } else {
        tbl = D_80091254;
        k = tbl[lo / 128];
        while (D_80087B04[k].angle < hi) {
            k++;
        }
        for (; lo < D_80087B04[k].angle; k--) {
            x = cellX + D_80087B04[k].dx;
            z = cellZ + D_80087B04[k].dz;
            func_80056690(x, z, a, b, 0);
        }
    }
}
#endif

void func_80056B08(void) {
    u8 unused[24];
}

s32 func_80056B14(VECTOR *pos) {
    return (u16)(D_800B62C4[((pos->vx >> 12) & 0x3F) + ((pos->vz >> 6) & 0x1FC0)].block->cells + (((u32)(pos->vx & 0xFFF) >> 8) + (((u32)(pos->vz & 0xFFF) >> 8) << 4)))->unk8;
}

u16 func_80056B74(u32 x, u32 z) {
    VECTOR unused;

    return (D_800B62C4[((x >> 4) & 0x3F) + ((z << 2) & 0x1FC0)].block->cells + ((x & 0xF) + ((z & 0xF) << 4)))->unk8;
}

u16 func_80056BCC(s32 x, s32 z) {
    return (D_800B62C4[((x >> 12) & 0x3F) + ((z >> 6) & 0x1FC0)].block->cells + (((u32)(x & 0xFFF) >> 8) + (((u32)(z & 0xFFF) >> 8) << 4)))->unk8;
}

extern s16 D_800B62D4;
extern s16 D_800B6324;

s16 func_80056C24(Unk800562F8 *a, Unk800562F8 *b, s32 c) {
    s16 d;
    s16 s;
    u32 ra, rb, r, sum;
    VECTOR unused;

    D_800B5D94 = func_80028A48(&a->pos, &b->pos);
    if (D_800B5D94 > 0xC00) {
        return 0;
    }
    D_800B62D4 = func_80028648(&a->pos, &b->pos);
    d = D_800B62D4 - a->unk22;
    s = D_80094174[d & 0x7FF];
    ra = s != 0 ? a->unk28 / s : 0x200;
    s = D_80094174[(d + 0x400) & 0x7FF];
    r = s != 0 ? a->unk30 / s : 0x200;
    if (r < ra) {
        ra = r;
        a->unkA = ((d + 0x400) & 0x7FF) - 0x400;
    } else {
        a->unkA = (d & 0x7FF) - 0x400;
    }
    d = D_800B62D4 - b->unk22;
    s = D_80094174[d & 0x7FF];
    rb = s != 0 ? b->unk28 / s : 0x4000;
    s = D_80094174[(d + 0x400) & 0x7FF];
    r = s != 0 ? b->unk30 / s : 0x4000;
    if (r < rb) {
        rb = r;
        b->unkA = ((d + 0x400) & 0x7FF) - 0x400;
    } else {
        b->unkA = (d & 0x7FF) - 0x400;
    }
    sum = ra + rb;
    if (D_800B5D94 < sum) {
        return sum - D_800B5D94;
    }
    D_800B6324 = sum;
    return 0;
}

typedef struct {
    u8 pad0[0x9E];
    s16 unk9E;
    s16 unkA0;
    s16 unkA2;
    s16 unkA4;
    s16 unkA6;
    s16 unkA8;
} Unk80056E84;

void func_80056E84(void) {
    Unk80056E84 *p = (Unk80056E84 *)D_800B604C->vals;

    p->unk9E -= p->unkA0;
    if (p->unk9E < 0) {
        p->unk9E = 64;
        p->unkA2 ^= 3;
        D_800B5DE4 = p->unkA2;
    } else {
        D_800B5DE4 = 0;
    }
    p->unkA4 -= p->unkA6;
    if (p->unkA4 < 0) {
        p->unkA4 = 64;
        p->unkA8 ^= 3;
        D_800B5DEC = p->unkA8;
    } else {
        D_800B5DEC = 0;
    }
}

s32 func_80056F30(void) {
    Unk800462E4 *p = (Unk800462E4 *)D_800B604C->vals;

    func_80056E84();
    D_800B6594.vx = p->unk20;
    D_800B6594.vy = p->unk22;
    D_800B6594.vz = p->unk24;
    if (func_800210B8((void *)D_801FAB28[p->unk8], &p->pos, &D_800B6594.vx) == 0) {
        p->unk70++;
        if (p->unk88 < 20) {
            return 0;
        }
        if ((s16)func_80028A48(&p->pos, &D_801981F4) <= 0x800 && p->unk70 <= 60) {
            return 0;
        }
        if (p->unk70 <= 30) {
            return 0;
        }
        p->pos.vx = -0x2000;
        p->pos.vz = -0x2000;
        D_800B604C->func = func_80054D3C;
        return -1;
    }
    func_80021AFC(p);
    p->unk70 = 0;
    return 0;
}

typedef struct {
    u8 pad0[0xC2];
    s16 unkC2;
} Unk80057064;

void func_80057064(Unk80057064 *obj) {
    if (obj->unkC2 != 0) {
        obj->unkC2 = func_8002881C(obj->unkC2, 0, D_800B56A2);
    }
}

void func_80067394(void *p, s16 arg);

void func_800570A8(Unk800570A8 *obj) {
    if (obj->unkC2 == 0) {
        func_80067394(obj->unk10, obj->unkE);
        obj->unkC2 = func_80074910(30) + 30;
    }
}

typedef struct {
    u8 pad0[0xA];
    s16 unkA;
    u8 padC[4];
    VECTOR pos;
    s16 unk20;
    s16 unk22;
    u8 pad24[8];
    s32 unk2C;
    u8 pad30[0x20];
    s16 unk50;
    u8 pad52[2];
    s16 unk54;
    u8 pad56[0x1C];
    s16 unk72;
    s16 unk74;
    u8 pad76[0x14];
    s16 unk8A;
} Unk800570F4;

void func_800576E8();

void func_800570F4(void) {
    Unk800570F4 *p = (Unk800570F4 *)D_800B604C->vals;

    func_80057064((Unk80057064 *)p);
    func_800576E8(p);
    if ((s16)func_80056F30() != 0) {
        return;
    }
    p->unk22 += p->unk8A >> 2;
    p->unk8A = func_8002881C(p->unk8A, 0, 2);
    if (func_800564EC(D_800B61F4, p) != 0) {
        func_800570A8(p);
        p->unk74 = p->unkA >> 2;
    }
    if (p->unk72 != 0) {
        p->unk72--;
        p->pos.vx += (p->unk50 * p->unk72) >> 5;
        p->pos.vz += (p->unk54 * p->unk72) >> 5;
        p->pos.vy = (s16)func_80028BF0(&p->pos) + (p->unk2C >> 12);
        p->unk22 += (p->unk74 * p->unk72) >> 5;
    }
    p->unk22 += p->unk74;
    p->unk74 = func_8002881C(p->unk74, 0, 1);
    func_80054D5C((Unk80054D5C *)p);
}

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
    s16 unk20;
    u8 pad22[2];
    s16 unk24;
    u8 pad26[2];
    s32 unk28;
    u8 pad2C[4];
    s32 unk30;
    u8 pad34[8];
    s16 unk3C;
    u8 pad3E[0x12];
    s16 unk50;
    u8 pad52[2];
    s16 unk54;
    u8 pad56[0x22];
    VECTOR unk78;
    u8 pad88[6];
    s16 unk8E;
    u8 pad90[2];
    s16 unk92;
    u8 pad94[0x1A];
    s16 unkAE;
} Unk8005727C_Obj;

void func_8005727C(Unk8005727C_Obj *o) {
    s32 h;

    o->unk24 += o->unk92;
    if (o->unk24 > 0) {
        o->unk92 -= 10;
    } else {
        o->unk92 += 10;
    }
    o->unk24 = func_8002881C(o->unk24, 0, 16);
    o->unk20 += o->unk8E;
    if (o->unk20 > 0) {
        o->unk8E -= 10;
    } else {
        o->unk8E += 10;
    }
    o->unk20 = func_8002881C(o->unk20, 0, 16);
    h = func_80028BF0(&o->pos);
    if ((s16)h - o->unkAE > 0x20) {
        h = (u16)o->unkAE;
        o->unk50 = 0;
        o->unk54 = 0;
        o->unk3C = 0;
        o->pos.vx = o->unk78.vx;
        o->pos.vz = o->unk78.vz;
    }
    o->unkAE = h;
    o->pos.vy = (s16)h + ((D_80094174[o->unk24 & 0x7FF] * (o->unk28 >> 12)) >> 12) +
                ((D_80094174[o->unk20 & 0x7FF] * (o->unk30 >> 12)) >> 12);
}

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
    s16 rotX;
    s16 rotY;
    u8 pad24[8];
    s32 unk2C;
    u8 pad30[0x20];
    s16 velX;
    s16 unk52;
    s16 velZ;
    u8 pad56[0x1E];
    s16 unk74;
    u8 pad76[0x12];
    s16 unk88;
    s16 velY;
    s16 spin;
    u8 pad8E[0x2E];
    s16 unkBC;
} Unk80057400;

void func_80057400(void) {
    Unk80057400 *p = (Unk80057400 *)D_800B604C->vals;
    VECTOR unused;

    p->unk88++;
    func_80057064((void *)p);
    func_800576E8(p);
    p->pos.vy += p->velY * D_800B56A2;
    p->velY -= D_800B56A2 * 2;
    if (p->velY < 0 && p->pos.vy < (s16)func_80028BF0(&p->pos) + (p->unk2C >> 12)) {
        p->pos.vy = (s16)func_80028BF0(&p->pos) + 200;
        p->velY = -p->velY / 2;
        if (p->spin == 0) {
            p->unk74 = 0x40;
            p->velY = 0x100;
            p->rotX = 0x800;
            func_80054CE4(p->unkBC);
            p->unkBC = -1;
            D_800B6454--;
            D_800B604C->func = func_800570F4;
        } else {
            p->velX = 0;
            p->velZ = 0;
            p->rotX = 0x800;
            p->spin = -p->spin / 4;
        }
    }
    if (func_80028A48(&p->pos, &D_801981F4) > 0x3000) {
        if (D_800B604C->unk2C++ > 2) {
            func_80054CE4(p->unkBC);
            p->unkBC = -1;
            D_800B6454--;
            D_800B604C->func = func_80054D3C;
        }
        return;
    }
    D_800B604C->unk2C = 0;
    if ((s16)func_80056F30()) {
        func_8005648C(D_800B61F4, (void *)p);
        func_80054CE4(p->unkBC);
        p->unkBC = -1;
        D_800B6454--;
        return;
    }
    if (func_800564EC(D_800B61F4, p)) {
        func_800570A8(p);
    }
    p->pos.vx += p->velX * D_800B56A2;
    p->pos.vz += p->velZ * D_800B56A2;
    p->rotY += 0x40;
    p->rotX -= p->spin;
}

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
    SVECTOR rot;
    u8 pad28[0x14];
    s16 unk3C;
    u8 pad3E[0x12];
    s16 unk50;
    u8 pad52[2];
    s16 unk54;
    u8 pad56[0x1C];
    s16 unk72;
    u8 pad74[4];
    VECTOR prev;
} Unk800576E8;

extern SVECTOR D_800B58C0;

void func_800576E8(Unk800576E8 *p) {
    SVECTOR v = D_800B58C0;

    if (p->unk72 != 0) {
        D_801F76D0.vx = p->unk50 * 8 + p->pos.vx;
        D_801F76D0.vz = p->unk54 * 8 + p->pos.vz;
    } else {
        func_80028310(&p->rot, &v, &p->pos, &D_801F76D0);
    }
    if ((s16)func_80028BF0(&D_801F76D0) - p->pos.vy > 0x30) {
        p->unk50 = 0;
        p->unk54 = 0;
        p->unk3C = 0;
        p->pos.vx = p->prev.vx;
        p->pos.vz = p->prev.vz;
    }
    p->prev.vx = p->pos.vx;
    p->prev.vz = p->pos.vz;
}

void func_800577E4(void) {
    struct Task *t = D_800B604C;
    s16 *d = (s16 *)t->vals;

    d[0x39] = 0x60;
    d[0x45] = 0x40;
    d[0x46] = 0x40;
    t->func = func_80057400;
}

typedef struct {
    u8 pad0[0xE];
    s16 unkE;
    VECTOR pos;
    SVECTOR rot;
    u8 pad28[0x14];
    s16 unk3C;
    u8 pad3E[0x12];
    s16 unk50;
    s16 pad52;
    s16 unk54;
    u8 pad56[8];
    s16 unk5E;
    u8 pad60[8];
    s16 unk68;
    u8 pad6A[8];
    s16 unk72;
    s16 unk74;
    s16 unk76;
    VECTOR prev;
    s16 unk88;
    u8 pad8A[0xE];
    s32 unk98;
    u8 pad9C[0x12];
    s16 unkAE;
    u8 padB0[4];
    s16 unkB4;
    s16 unkB6;
    s16 padB8;
    s16 unkBA;
    s16 unkBC;
} Unk80057818;

typedef struct {
    u8 pad0[0x60];
    u16 unk60;
} Unk80057818_Car;

extern SVECTOR D_800B58C8;
extern SVECTOR D_800B58D0;
extern s16 D_80094174[];
void func_80057F88(void);
void func_800576E8();

void func_80057818(void) {
    Unk80057818 *p = (Unk80057818 *)D_800B604C->vals;
    VECTOR unused;
    SVECTOR v;
    VECTOR pt;
    s16 speed;

    func_80057064(p);
    func_80066730(&p->pos, p->rot.vy, p->unkBC);
    if (p->unk5E != -1) {
        p->rot.vy = func_80028868(p->rot.vy, p->unk5E, D_800B56A2 * 32);
        if (p->rot.vy == p->unk5E) {
            p->unk5E = -1;
        }
    } else {
        func_80028310(&p->rot, &D_800B58C8, &p->pos, &pt);
        if (abs((s16)func_80028BF0(&pt) - p->unkAE) > 200) {
            p->unk5E = p->rot.vy - 0x400;
        }
    }
    func_80028310(&p->rot, &D_800B58D0, &p->pos, &pt);
    if (abs((s16)func_80028BF0(&pt) - p->unkAE) > 200) {
        p->unkBA = 60;
    }
    if (p->unk72 != 0) {
        p->unk76 = 0;
        p->unk3C = 0;
        p->unk68 = 0;
        p->unk72--;
        p->pos.vx += p->unk50 * p->unk72 >> 5;
        p->pos.vz += p->unk54 * p->unk72 >> 5;
        p->rot.vy += p->unk74 * p->unk72 >> 5;
        if (p->unk72 == 0) {
            func_80054CE4(p->unkBC);
            p->unkBC = -1;
            p->unk98 = 0;
            p->unkE = 0;
            D_800B6454--;
            D_800B5E84++;
            D_800B604C->func = func_80057F88;
        }
    } else if (p->unkBA != 0) {
        p->unkBA--;
        p->prev.vx = p->pos.vx;
        p->prev.vz = p->pos.vz;
        v.vx = 0;
        v.vy = 0;
        v.vz = -(D_800B56A2 * 8);
        func_80028310(&p->rot, &v, &p->pos, &p->pos);
    } else {
        v.vx = 0;
        v.vy = 0;
        speed = ((Unk80057818_Car *)D_800B659C)->unk60;
        if (speed < 0x640) {
            v.vz = (D_80094174[p->unkB4] * 5 >> 12) + 0x12;
        } else {
            v.vz = (speed >> 5) + (D_80094174[p->unkB4] * 5 >> 12) - 0x20;
        }
        p->unkB4 = (p->unkB4 + p->unkB6) & 0xFFF;
        p->prev.vx = p->pos.vx;
        p->prev.vz = p->pos.vz;
        v.vz *= D_800B56A2;
        func_80028310(&p->rot, &v, &p->pos, &p->pos);
    }
    func_800576E8(p);
    p->unk88++;
    func_8005727C(p);
    if (func_80028A48(&p->pos, &D_801981F4) > 15000) {
        if (D_800B604C->unk2C++ > 2) {
            func_80054CE4(p->unkBC);
            p->unkBC = -1;
            D_800B6454--;
            D_800B604C->func = func_80054D3C;
        }
    } else {
        D_800B604C->unk2C = 0;
        if ((s16)func_80056F30() != 0) {
            func_80054CE4(p->unkBC);
            p->unkBC = -1;
            D_800B6454--;
            func_8005648C(0xD80, (struct Task *)p);
        } else {
            if (func_800564EC(D_800B61F4, p) != 0) {
                func_800570A8(p);
            }
            func_80054D5C(p);
        }
    }
}

INCLUDE_SDATA("asm/dh3/nonmatchings/game_53BB8", D_800B58C8);

INCLUDE_SDATA("asm/dh3/nonmatchings/game_53BB8", D_800B58D0);

typedef struct {
    u8 pad0[8];
    s16 unk8;
    s16 padA[2];
    s16 unkE;
    VECTOR pos;
    SVECTOR rot;
    s32 unk28[4];
    s16 unk38;
    s16 unk3A;
    s16 unk3C;
    u8 pad3E[0x1A];
    u16 unk58;
    s16 unk5A;
    s16 pad5C;
    s16 unk5E;
    s16 unk60;
    s16 unk62;
    s16 pad64[2];
    s16 unk68;
    s16 unk6A;
    s16 pad6C;
    s16 unk6E;
    s16 unk70;
    s16 unk72;
    s16 unk74;
    s16 unk76;
    VECTOR prev;
    s16 unk88;
    s16 pad8A[2];
    s16 unk8E;
    s16 unk90;
    s16 unk92;
    s16 pad94[2];
    s32 unk98;
    s16 pad9C;
    s16 unk9E;
    s16 unkA0;
    s16 unkA2;
    s16 unkA4;
    s16 unkA6;
    s16 unkA8;
    s16 unkAA;
    s16 padAC;
    s16 unkAE;
    s16 padB0[2];
    s16 unkB4;
    s16 unkB6;
    u8 unkB8;
    u8 padB9;
    s16 unkBA;
    s16 unkBC;
    s16 padBE[2];
    s16 unkC2;
} Unk80057CE4;

int abs(int);
void func_80057818(void);

void func_80057CE4(void) {
    Unk80057CE4 *p = (Unk80057CE4 *)D_800B604C->vals;
    s16 a;

    p->unkBA = 0;
    p->unk5E = -1;
    p->unkB4 = func_80074910(0x1000);
    p->unkB6 = func_80074910(0x40) + 0x20;
    p->unkAE = p->pos.vy = (s16)func_80028BF0(&p->pos);
    p->unk98 = 0;
    p->unk5A = D_800B604C->args[1];
    p->rot.vy = D_8009386C[D_800B604C->args[1]];
    p->rot.vx = 0;
    p->rot.vz = 0;
    if (D_800B5EE4 == 2) {
        p->rot.vy = func_80074910(0x200) - 0x100 + p->rot.vy;
        p->pos.vx += (s16)func_80074910(0x800) - 0x400;
        p->pos.vz += (s16)func_80074910(0x800) - 0x400;
    }
    p->prev.vx = p->pos.vx;
    p->prev.vz = p->pos.vz;
    p->prev.vy = p->pos.vy;
    a = abs(((s16)(p->rot.vy - D_800B659C->unk22) << 20) >> 20);
    if (p->unkB8 == 0 && a > 0x200 && a < 0x600) {
        D_800B6454--;
        D_800B604C->func = func_80054D3C;
        return;
    }
    p->unkBC = func_800691E8(&D_8018CC68, (s32)func_8006738C);
    p->unk3A = 0;
    p->unk38 = 0;
    if (D_800B5EE4 == 2) {
        p->unk58 = 0x10;
    } else {
        p->unk58 = 0x40;
    }
    p->unk60 = 0;
    p->unk3C = p->unk58;
    p->unk76 = -1;
    p->unkC2 = 0;
    p->unk62 = 0;
    p->unk6A = 0;
    p->unk68 = 0;
    p->unk6E = 0;
    p->unk8 = func_80074910(10) + 30;
    p->unk70 = 0;
    p->unk72 = 0;
    p->unk74 = 0;
    p->unk88 = 0;
    p->unkE = 0;
    p->unk8E = 0;
    p->unk90 = 0;
    p->unk92 = 0;
    func_8006B48C(p->unk8, p->unk28);
    p->unk9E = func_80074910(0x40);
    p->unkA4 = func_80074910(0x40);
    p->unkA0 = 6;
    p->unkA6 = 7;
    p->unkA2 = 1;
    p->unkA8 = 2;
    p->unkAA = 0;
    func_80054C10(p->unk8);
    func_80057818();
    D_800B604C->func = func_80057818;
}

typedef struct {
    u8 pad0[8];
    s16 unk8;
    u8 padA[6];
    VECTOR pos;
    s16 unk20;
    s16 unk22;
    u8 pad24[0x2C];
    s16 unk50;
    u8 pad52[2];
    s16 unk54;
    u8 pad56[0x1A];
    s16 unk70;
    s16 unk72;
    s16 unk74;
    u8 pad76[0x22];
    u8 *unk98;
} Unk80057F88;

void func_80057F88(void) {
    Unk80057F88 *p = (Unk80057F88 *)D_800B604C->vals;

    func_800576E8(p);
    func_8005727C(p);
    func_80057064((Unk80057064 *)p);
    if (!func_800210B8((void *)D_801FAB28[p->unk8], &p->pos, &p->unk20)) {
        if (p->unk70 > 0xF0) {
            if (p->unk98 != NULL) {
                p->unk98[4] = 0xFF;
            } else {
                D_800B5E84--;
            }
            D_800B604C->func = func_80054D3C;
        }
        p->unk70 += D_800B56A2;
        return;
    }
    p->unk70 = 0;
    func_80021AFC(p);
    if (func_800564EC(D_800B61F4, p)) {
        func_800570A8(p);
    }
    if (p->unk72 != 0) {
        p->unk72--;
        p->pos.vx += (p->unk50 * p->unk72) >> 5;
        p->pos.vz += (p->unk54 * p->unk72) >> 5;
        p->pos.vy = (s16)func_80028BF0(&p->pos);
        p->unk22 += (p->unk74 * p->unk72) >> 5;
    }
    func_80054D5C((Unk80054D5C *)p);
}

typedef struct {
    u8 pad0[8];
    s16 unk8;
    s16 padA[2];
    s16 unkE;
    VECTOR pos;
    SVECTOR rot;
    s32 unk28[4];
    s16 unk38;
    s16 unk3A;
    s16 unk3C;
    u8 pad3E[0x1A];
    u16 unk58;
    s16 unk5A;
    s16 pad5C;
    s16 unk5E;
    s16 unk60;
    s16 unk62;
    s16 pad64[2];
    s16 unk68;
    s16 unk6A;
    s16 pad6C;
    s16 unk6E;
    s16 unk70;
    s16 unk72;
    s16 unk74;
    s16 unk76;
    VECTOR prev;
    s16 unk88;
    s16 pad8A[2];
    s16 unk8E;
    s16 unk90;
    s16 unk92;
    s16 pad94[2];
    s32 unk98;
    s16 pad9C;
    s16 unk9E;
    s16 unkA0;
    s16 unkA2;
    s16 unkA4;
    s16 unkA6;
    s16 unkA8;
    s16 unkAA;
    s16 padAC;
    s16 unkAE;
    s16 padB0[2];
    s16 unkB4;
    s16 unkB6;
    u8 unkB8;
    u8 padB9;
    s16 unkBA;
    s16 unkBC;
    s16 padBE[2];
    s16 unkC2;
} Unk80058154;

int abs(int);
extern s32 D_801FAB28[];
u16 func_80056BCC(s32 x, s32 z);
void func_80057F88(void);

void func_80058154(void) {
    Unk80058154 *p = (Unk80058154 *)D_800B604C->vals;
    s16 a;

    p->unkC2 = 0;
    p->unk98 = 0;
    p->rot.vx = 0;
    p->rot.vz = 0;
    p->unkE = 0;
    p->unk72 = 0;
    p->unk74 = 0;
    p->unk70 = 0;
    p->unk88 = 0;
    p->unk8 = func_80074910(10) + 30;
    p->unkBC = -1;
    func_8006B48C(p->unk8, p->unk28);
    p->unk3A = 0;
    p->unk38 = 0;
    p->unk3C = 0;
    p->unk58 = 0;
    p->unkAE = p->pos.vy = (s16)func_80028BF0(&p->pos);
    p->unk8E = 0;
    p->unk90 = 0;
    p->unk92 = 0;
    p->prev.vx = p->pos.vx;
    p->prev.vz = p->pos.vz;
    p->prev.vy = p->pos.vy;
    p->rot.vy = D_8009386C[func_80056BCC(p->pos.vx + 0x200, p->pos.vz) >> 12];
    if (p->rot.vy == 0) {
        p->rot.vy = D_8009386C[func_80056BCC(p->pos.vx - 0x200, p->pos.vz) >> 12];
        if (p->rot.vy == 0) {
            p->rot.vy = D_8009386C[func_80056BCC(p->pos.vx, p->pos.vz - 0x200) >> 12];
            if (p->rot.vy == 0) {
                p->rot.vy = D_8009386C[func_80056BCC(p->pos.vx, p->pos.vz + 0x200) >> 12];
                if (p->rot.vy == 0) {
                    p->rot.vy = func_80074910(0x1000);
                }
            }
        }
    }
    if (D_800B5EE4 == 2) {
        p->rot.vy = func_80074910(0x200) - 0x100 + p->rot.vy;
        p->pos.vx += (s16)func_80074910(0x800) - 0x400;
        p->pos.vz += (s16)func_80074910(0x800) - 0x400;
    } else {
        p->rot.vy = func_80074910(0x80) - 0x40 + p->rot.vy;
    }
    a = abs(((s16)(p->rot.vy - D_800B659C->unk22) << 20) >> 20);
    if (a > 0x200 && a < 0x600) {
        D_800B5E84--;
        D_800B604C->func = func_80054D3C;
        return;
    }
    func_800210B8((void *)D_801FAB28[p->unk8], &p->pos, &p->rot.vx);
    func_80021AFC(p);
    D_800B604C->func = func_80057F88;
}

typedef struct {
    u8 pad0[8];
    s16 unk8;
    u8 padA[2];
    s16 unkC;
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
    u8 pad3E[0x1A];
    s16 unk58;
    u8 pad5A[0x16];
    s16 unk70;
    s16 unk72;
    s16 unk74;
    u8 pad76[2];
    VECTOR prev;
    s16 unk88;
    u8 pad8A[4];
    s16 unk8E;
    s16 unk90;
    s16 unk92;
    u8 pad94[4];
    u8 *obj;
    u8 pad9C[0x10];
    s16 unkAC;
    s16 unkAE;
    u8 padB0[0xC];
    s16 unkBC;
    u8 padBE[4];
    s16 unkC2;
} Unk80058418;

struct Task *func_80058418(s16 x, s16 z, u8 *obj, s32 type, s16 slot) {
    s16 ang = (((s16)type >> 8) << 9) + 0x400;
    struct Task *t = func_80072768(D_801F80B0[3], func_80057F88, 0xC4);
    Unk80058418 *p;

    if (t != NULL) {
        p = (Unk80058418 *)t->vals;
        t->flags = 0x21;
        if (obj != NULL) {
            obj[4] = 0;
        }
        p->obj = obj;
        p->unkC2 = 0;
        p->unk8 = type & 0xFF;
        p->unkAC = slot;
        p->prev.vx = p->pos.vx = (x << 9) + 0x80;
        p->prev.vz = p->pos.vz = (z << 9) + 0x80;
        p->prev.vy = p->pos.vy = (s16)func_80028BF0(&p->pos);
        p->unk22 = ang;
        p->unk20 = 0;
        p->unk24 = 0;
        p->unkC = 0;
        p->unkE = 0;
        p->unk38 = 0;
        p->unk3A = 0;
        p->unk3C = 0;
        p->unk70 = 0;
        p->unk88 = 0;
        p->unk58 = 0;
        p->unkAE = p->pos.vy = (s16)func_80028BF0(&p->pos);
        p->unk8E = 0;
        p->unk90 = 0;
        p->unk92 = 0;
        p->unk72 = 0;
        p->unk74 = 0;
        p->unkBC = -1;
        p->prev.vx = p->pos.vx;
        p->prev.vz = p->pos.vz;
        p->prev.vy = p->pos.vy;
        func_8006B48C(p->unk8, p->unk28);
    }
    return t;
}

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u32 uv0clut;
    s16 x1, y1;
    u32 uv1tpage;
    s16 x2, y2;
    u16 uv2;
    u16 pad1;
    s16 x3, y3;
    u16 uv3;
    u16 pad2;
} Unk800585A4_Prim;

typedef struct {
    u32 uv0clut;
    u8 pad4[4];
    u16 uv2;
    u16 uv3;
    u8 padC[4];
    u32 uv1tpage;
    u8 pad14[0x14];
} Unk800585A4_Tex;

void func_800585A4(s16 *xy, s16 z, s16 tex, s16 shade, s32 size, u8 *col) {
    POLY_FT4 *p = D_800B63AC;
    Unk8018CDD4 *e = &D_8018CDD4[tex];

    p->x2 = p->x0 = xy[0] - size;
    p->x1 = p->x3 = xy[0] + size;
    p->y0 = p->y1 = xy[1] - size;
    p->y2 = p->y3 = xy[1] + size;
    *(u32 *)&p->u0 = *(u32 *)&e->u0;
    *(u32 *)&p->u1 = *(u32 *)&e->u1c;
    *(u16 *)&p->u2 = *(u16 *)&e->u2;
    *(u16 *)&p->u3 = *(u16 *)&e->u3;
    SetPolyFT4(p);
    SetShadeTex(p, 0);
    SetSemiTrans(p, 1);
    p->r0 = (col[0] * shade) >> 8;
    p->g0 = (col[1] * shade) >> 8;
    p->b0 = (col[2] * shade) >> 8;
    AddPrim(D_800B62CC + z, p++);
    D_800B63AC = p;
}

extern CVECTOR D_800B58D8;
extern s16 D_8009390C[];
extern s16 D_80093918[];

void func_80058724(xy, size)
s16 *xy;
s16 size;
{
    CVECTOR col = D_800B58D8;
    s32 shade;
    s32 dx;
    s32 dy;
    s32 dist;
    s32 r;
    s32 s;
    s32 d;
    s32 i;
    s32 py;
    s32 cx;
    s32 cy;

    if (xy[0] < -0x20) {
        return;
    }
    if (xy[0] > 0x160) {
        return;
    }
    if (xy[0] < 0x20) {
        shade = (xy[0] + 0x20) * 4;
    } else if (xy[0] > 0x120) {
        shade = (0x160 - xy[0]) * 4;
    } else {
        shade = 0x100;
    }
    dx = xy[0] - 160;
    dy = xy[1] - 120;
    dist = SquareRoot0(dx * dx + dy * dy);
    if (dist == 0) {
        return;
    }
    cx = 160;
    cy = 120;
    i = 5;
    do {
        py = dy * 3;
        r = func_80028CEC(dx * 2 + py + D_8009390C[i]) % 400 - 200;
        xy[0] = cx + dx * r / dist;
        xy[1] = cy + dy * r / dist;
        s = func_80028CEC((r - dist) * D_80094174[(r * 9 + D_8009390C[i]) & 0xFFF]) >> 13;
        if (s < 16) {
            s = 16;
        }
        d = 16;
        if (s > 16) {
            d = s;
        }
        shade = shade * size / d;
        col.r = (D_80094174[(r * 10 + D_8009390C[i]) & 0xFFF] >> 5) + 32;
        col.g = (D_80094174[(r * 17 + D_8009390C[i]) & 0xFFF] >> 5) + 32;
        col.b = (D_80094174[(r * 29 + D_8009390C[i]) & 0xFFF] >> 5) + 32;
        if (shade > size * 2) {
            shade = size * 2;
        }
        if (s != 0) {
            func_800585A4(xy, 4, D_80093918[i], shade, s, &col);
        }
    } while (i--);
}

INCLUDE_SDATA("asm/dh3/nonmatchings/game_53BB8", D_800B58D8);

extern void func_80058724(s16 *sxy, s32 a);

void func_80058AEC(void) {
    SVECTOR v = {0xFA0, 0x7D0, 0xFA0, 0};
    s16 sxy[2];
    CVECTOR col = {0x78, 0x78, 0x78, 0};

    if ((u8 *)D_800B63AC - D_800B6334 > 0xD70FU) {
        return;
    }
    PushMatrix();
    func_80084978(&D_801FA428, &D_80091BA8);
    SetRotMatrix(&D_801981D4);
    SetTransMatrix(&D_801FA428);
    RotTransPers(&v, (s32 *)sxy, &D_800B5CFC, &D_800B642C);
    PopMatrix();
    if (D_800B659C->unk196 != 0 && (u16)(sxy[0] + 0x20) <= 0x180) {
        func_800585A4(sxy, 0x3FE, 0x254, 0x100, 0x10, &col);
        func_80058724(sxy, 0x20);
    }
}

typedef struct {
    u8 pad0[0x88];
    s16 unk88;
    u8 pad8A[0x12];
    s16 unk9C;
} Unk80058C44;

void func_80058C44(void) {
    Unk80058C44 *p = (Unk80058C44 *)D_800B604C->vals;

    p->unk88 += D_800B56A2;
    if (p->unk88++ >= 0x8D && p->unk9C != 0) {
        if (D_800B5D74 != 0) {
            D_800B6554 = 0;
            D_800B66DC = -1;
            D_800B640C++;
            D_800B6504 = D_800936C4[D_800B640C].unk0;
            p->unk9C = 0;
            return;
        }
        func_8005027C();
        p->unk9C = 0;
    }
    if (p->unk88 > 0xF0) {
        func_800728A4();
    }
}

typedef struct {
    VECTOR pos;
    u8 pad10[0xC8];
    s16 timer;
    u8 padDA[6];
    VECTOR pos2;
    SVECTOR rot;
    SVECTOR drot;
    s16 vel;
    s16 model;
} Unk80058D48;

void func_80058D48(void) {
    Unk80058D48 *o = (Unk80058D48 *)D_800B604C->vals;
    s16 dx = o->pos.vx - D_801981F4.vx;
    s16 dz = o->pos.vz - D_801981F4.vz;
    SVECTOR sv = {0, 0, 0, 0};
    s16 i;

    if (func_80028CEC(dx) > 0x4000 || func_80028CEC(dz) > 0x4000 || o->timer-- < 0) {
        if (D_800B604C->unk2C++ >= 3) {
            func_800728A4();
        }
        return;
    }
    D_800B604C->unk2C = 0;
    func_800210B8((void *)D_801FAB28[o->model], &o->pos2, (s16 *)&o->rot);
    o->pos2.vy += o->vel;
    o->vel -= 6;
    o->rot.vx += o->drot.vx;
    o->rot.vy += o->drot.vy;
    o->rot.vz += o->drot.vz;
    if (o->pos2.vy < (s16)func_80028BF0(&o->pos2)) {
        i = 3;
        do {
            sv.vy = func_80074910(0x40);
            sv.vx = func_80074910(0x80) - 0x40;
            sv.vz = func_80074910(0x80) - 0x40;
            func_8005D3DC(&o->pos2, &o->rot, o->model, &sv);
        } while (i--);
        func_80068200(10, &o->pos2);
        func_800728A4();
    }
}

typedef struct {
    VECTOR pos;
    SVECTOR unk10[10];
    SVECTOR unk60[10];
    u8 unkB0[10][4];
    s16 timer;
    u8 padDA[6];
    VECTOR pos2;
    SVECTOR rot;
    SVECTOR drot;
    s16 vel;
    s16 model;
} Unk80058F44;

typedef struct {
    u8 pad0[0x54];
    VECTOR pos;
} Unk80058F44_B;

extern VECTOR D_800BA228[];

void func_8005919C(void);

void func_80058F44(s32 x, s32 z, s32 arg2, s16 model) {
    u8 col[4][4] = { { 0xF0, 0, 0, 0 }, { 0xF0, 0xF0, 0xF0, 0 }, { 0, 0, 0xF0, 0 }, { 0, 0, 0, 0 } };
    struct Task *t;
    s32 i;

    t = func_80072374(func_80058D48, 0x104);
    if (t != NULL) {
        Unk80058F44 *o = (Unk80058F44 *)t->vals;

        o->model = model;
        o->pos2.vx = o->pos.vx = x;
        o->pos2.vz = o->pos.vz = z;
        o->pos2.vy = o->pos.vy = (s16)func_80028BF0(&o->pos) + 0x80;
        o->rot.vx = 0;
        o->rot.vy = 0;
        o->rot.vz = 0;
        o->drot.vx = 0x40;
        o->drot.vy = func_80074910(0x40);
        o->drot.vz = 0x80;
        o->vel = 0xA4;
        for (i = 9; i != -1; i--) {
            o->unk10[i].vx = func_80074910(100);
            o->unk10[i].vz = func_80074910(100);
            o->unk10[i].vy = func_80074910(100);
            func_80074910(4);
            o->unkB0[i][0] = func_80074910(0x40);
            o->unkB0[i][1] = func_80074910(0x20);
            o->unkB0[i][2] = func_80074910(0x20);
            o->unk60[i].vx = func_80074910(50) - 80;
            o->unk60[i].vy = func_80074910(160) + 100;
            o->unk60[i].vz = func_80074910(80);
        }
        o->timer = 0xA0;
        for (i = 63; i != -1; i--) {
            D_800BA228[i].vx = 0x1000;
            D_800BA228[i].vz = 0x1000;
            D_800BA228[i].vy = (s16)func_80074910(2000) + 3000;
        }
    }
    t = func_80072374(func_8005919C, 0x68);
    if (t != NULL) {
        Unk80058F44_B *q = (Unk80058F44_B *)t->vals;

        q->pos.vx = x;
        q->pos.vz = z;
        q->pos.vy = (s16)func_80028BF0(&q->pos) + 200;
    }
}

typedef struct {
    u8 pad0[8];
    s16 unk8[16];
    s16 unk28[16];
    s32 unk48;
    s32 unk4C;
    s16 pad50;
    s16 unk52;
    u8 pad54[0x10];
    s16 unk64;
    s16 unk66;
} Unk8005919C;

extern void func_8005923C(void);

void func_8005919C(void) {
    Unk8005919C *p = (Unk8005919C *)D_800B604C->vals;
    s16 i;

    i = 15;
    do {
        p->unk8[i] = func_80074910(180);
        p->unk28[i] = 0;
    } while (i--);
    p->unk52 = 25;
    p->unk48 = 0x2000;
    p->unk4C = 0x200;
    p->unk64 = 0x400;
    p->unk66 = func_80074910(0x1000);
    D_800B604C->func = func_8005923C;
}

typedef struct {
    u8 pad0[8];
    s16 unk8;
    u8 padA[0x1E];
    s16 unk28;
    u8 pad2A[0x1E];
    s32 unk48;
    u8 pad4C[8];
    VECTOR pos;
    s16 unk64;
    s16 unk66;
} Unk8005923C;

void func_8005923C(void) {
    Unk8005923C *p = (Unk8005923C *)D_800B604C->vals;
    s16 sxy[2];
    s32 z;
    u8 unused[8];

    PushMatrix();
    D_800B6574.vx = p->pos.vx - D_801981F4.vx;
    D_800B6574.vy = p->pos.vy - D_801981F4.vy;
    D_800B6574.vz = p->pos.vz - D_801981F4.vz;
    ApplyMatrix(&D_801981D4, &D_800B6574, &D_801CA274);
    SetRotMatrix(&D_801981D4);
    func_80084978(&D_801981D4, &D_801CA274);
    SetTransMatrix(&D_801981D4);
    z = RotTransPers(&D_800B5A74, (s32 *)sxy, &D_800B5CFC, &D_800B642C) << 2;
    p->unk66 += 0x20;
    p->unk48 += 0x320;
    p->unk64 -= 0x19;
    if (p->unk64 < 0x10) {
        if (D_800B604C->unk2C++ >= 3) {
            func_800728A4();
        }
        PopMatrix();
        return;
    }
    D_800B604C->unk2C = 0;
    if (z < 0x20 || (u16)(sxy[1] + 100) > 0x190) {
        PopMatrix();
        return;
    }
    PopMatrix();
    if (D_800B56A2 != 0) {
        func_80050D40(&p->unk8, &p->unk28);
    }
}

typedef struct {
    u8 pad0[8];
    s16 unk8;
    s16 padA[3];
    VECTOR pos;
    SVECTOR rot;
    s32 unk28;
    s32 unk2C;
    u8 pad30[0x58];
    s16 unk88;
    s16 unk8A;
    u8 pad8C[0x10];
    s16 unk9C;
} Unk8005940C;

extern VECTOR D_801CA284;
extern s16 D_800B653C;

void func_8005940C(void) {
    Unk8005940C *p = (Unk8005940C *)D_800B604C->vals;
    s16 y;

    func_800210B8((void *)D_801FAB28[p->unk8], &p->pos, &p->rot.vx);
    p->rot.vx += D_800B56A2 * 20;
    p->rot.vy += D_800B56A2 * 8;
    p->rot.vz += D_800B56A2 * 3;
    p->pos.vy += p->unk8A * D_800B56A2;
    p->unk8A -= D_800B56A2;
    y = func_80028BF0(&p->pos) + (p->unk2C >> 12);
    if (y < D_800B659C->pos.vy) {
        y = D_800B659C->pos.vy;
    }
    if (p->pos.vy < y && p->unk8A < 0x14) {
        p->pos.vy = (s16)func_80028BF0(&p->pos);
        func_8006DE04(100000);
        func_80059F74(800, 100, &p->pos);
        func_80059F74(800, 50, &p->pos);
        func_800606D8(&p->pos);
        func_800606D8(&p->pos);
        func_8006B2B4(&p->pos, 240, 50);
        func_8006B2B4(&p->pos, 200, 30);
        func_80058F44(p->pos.vx, p->pos.vz, 0, p->unk8);
        p->unk88 = 0;
        if (*(s32 *)&D_801984F4[D_800B650C] != 0) {
            func_8003C6B8(&p->pos);
            func_8003C6B8(&p->pos);
            if (func_8003F5B0() == 0) {
                D_801CA284.vx = p->pos.vx;
                D_801CA284.vz = p->pos.vz;
                D_801CA284.vy = (s16)func_80028BF0(&D_801CA284);
                D_800B6134 = D_800B659C->unk22;
                D_800B653C = D_800B659C->unk8;
                p->unk9C = -1;
                D_800B604C->func = func_80058C44;
            } else {
                func_800728A4();
            }
        } else {
            p->unk9C = -1;
            D_800B604C->func = func_80058C44;
        }
    }
}

typedef struct {
    u8 pad0[0x24];
    s32 unk24;
} Unk800596B8;

void func_800596B8(void) {
    if (D_801F80B0[8] != NULL) {
        D_800B64EC += D_801FACB6[D_800B650C];
        D_800B5CE8 += ((Unk800596B8 *)D_801F80B0[8]->vals)->unk24 / 64;
        D_800B649C += 100;
    }
}

typedef struct {
    u8 pad0[8];
    s16 unk8;
    u8 padA[6];
    VECTOR pos;
    u8 pad20[8];
    u8 unk28[0x60];
    s16 unk88;
    s16 unk8A;
    u8 pad8C[0xC];
    s32 unk98;
} Unk80059744;

void func_800596B8(void);
void func_8005940C(void);

s32 func_80059744(VECTOR *pos, s16 id) {
    struct Task *t;
    Unk80059744 *p;

    func_800596B8();
    t = func_80072768(D_801F80B0[3], func_8005940C, 0xC4);
    if (t != NULL) {
        p = (Unk80059744 *)t->vals;
        p->unk98 = 0;
        p->unk8 = id;
        p->pos.vx = pos->vx;
        p->pos.vz = pos->vz;
        p->pos.vy = (s16)func_80028BF0(&p->pos);
        p->unk88 = 0;
        p->unk8A = 60;
        func_8006B48C(p->unk8, p->unk28);
        return -1;
    }
    return 0;
}

typedef struct {
    u8 pad0[0xC];
    s16 unkC;
    u8 padE[2];
    VECTOR pos;
} Unk800597F8;

void func_800597F8(void) {
    Unk800597F8 *p = (Unk800597F8 *)D_800B604C->vals;
    s16 s;
    s16 v;
    s32 dt = D_800B56A2;

    p->unkC += dt << 5;
    if (p->unkC >= 0x1000) {
        p->unkC = 0x1000;
        D_801F76D0.vx = p->pos.vx;
        D_801F76D0.vy = p->pos.vy + 0x100;
        D_801F76D0.vz = p->pos.vz;
        func_8005A7A4(&D_801F76D0, &D_801981F4, 0x1000);
    } else {
        for (s = 0x400; s >= 0; s -= 0x200) {
            v = s + p->unkC;
            if (v > 0x1000) {
                v = 0x1000;
            }
            D_801F76D0.vx = p->pos.vx;
            D_801F76D0.vy = p->pos.vy + 0x100;
            D_801F76D0.vz = p->pos.vz;
            func_8005A7A4(&D_801F76D0, &D_801981F4, v);
        }
    }
}

typedef struct {
    u8 pad0[8];
    s16 unk8;
    u8 padA[6];
    VECTOR pos;
    SVECTOR rot;
    u8 pad28[0x50];
    VECTOR unk78;
    s16 unk88;
    s16 unk8A;
    u8 pad8C[0xC];
    u8 *unk98;
    s16 unk9C;
} Unk80059924;

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
    s16 unk20;
    s16 unk22;
    u8 pad24[0x80];
    SVECTOR unkA4;
    u8 padAC[0x48];
    s32 unkF4;
    s32 unkF8;
    s32 unkFC;
    s32 unk100;
    u8 pad104[0x14];
    s16 unk118;
    u8 pad11A[0x34];
    u16 unk14E;
    u8 pad150[0x20];
    s16 unk170;
    s16 unk172;
    s16 unk174;
    s16 unk176;
    u8 pad178[0x32];
    s16 unk1AA;
} Unk80059924_Car;

typedef struct {
    u8 pad0[0x6C];
    s16 unk6C;
} Unk80059924_Cam;

extern s16 D_800B61DC;
extern s16 D_80094174[];
extern VECTOR D_801CA284;
extern s16 D_800B653C;
void func_8006995C(void);
void func_8005A520(void);
void func_8006723C(void);
void func_80067210(void);
void func_80067394(void *p, s16 arg);

void func_80059924(void) {
    Unk80059924 *p = (Unk80059924 *)D_800B604C->vals;
    Unk80059924_Car *q = (Unk80059924_Car *)D_801F80B0[3]->vals;
    Unk80059924_Cam *cam = (Unk80059924_Cam *)D_801F80B0[0]->vals;
    VECTOR unused;

    p->pos.vx = p->unk78.vx;
    p->pos.vy = p->unk78.vy;
    p->pos.vz = p->unk78.vz;
    if (p->unk9C == D_800B650C) {
        func_800597F8();
        if (p->unk88 < 0x2000) {
            p->unk88 += 0x20;
        }
    }
    if ((s16)func_800210B8((void *)D_801FAB28[p->unk8], &p->pos, &p->rot.vx) == 0) {
        if (func_80028A48(&p->pos, &D_801981F4) > 0x5FA) {
            if (D_800B604C->unk2C++ >= 3) {
                func_8004DCC4((s32)p->unk98);
                func_800728A4();
            }
            return;
        }
        D_800B64E4 = 0;
        D_800B604C->unk2C = 0;
    } else {
        D_800B604C->unk2C = 0;
        func_800564EC(D_800B61F4, p);
    }
    if (D_800B61DC != 0) {
        func_80059F74(800, 100, &p->pos);
        func_80059F74(800, 50, &p->pos);
        func_800606D8(&p->pos);
        func_800606D8(&p->pos);
        func_8006B2B4(&p->pos, 240, 50);
        func_8006B2B4(&p->pos, 200, 30);
        func_800728A4();
        return;
    }
    if (D_800B64E4 == 0) {
        return;
    }
    func_8006723C();
    func_80067210();
    func_80067394(&p->pos, 0);
    if (D_800B66DC == 12) {
        D_801F80B0[23] = D_800B604C;
        D_801F80B0[0]->func = func_80022604;
    }
    if (p->unk9C == D_800B650C) {
        p->unk88 = 0;
        p->unk8A = 0x28;
        if (p->unk98 != NULL) {
            p->unk98[4] = 0;
        }
        func_80050730();
        func_800596B8();
        D_801CA284.vx = D_800B659C->pos.vx;
        D_801CA284.vz = D_800B659C->pos.vz;
        D_801CA284.vy = (s16)func_80028BF0(&D_801CA284);
        D_800B6134 = D_800B659C->unk22;
        D_800B653C = D_800B659C->unk8;
        D_800B604C->func = func_8005940C;
        func_80028A48(&p->unk78, &q->pos);
        q->unk14E = (q->unk22 + 0x200) & 0xC00;
        q->unk118 = -0x40;
        q->unkA4.vx = D_80094174[-q->unk14E & 0xFFF] * 25 >> 5;
        q->unkA4.vz = D_80094174[(-q->unk14E + 0x400) & 0xFFF] * 25 >> 5;
        q->unk174 = q->unk176 = 0xA00;
        q->unk170 = -0xC18;
        q->unkF8 = -func_80074910(0x80) - 300;
        q->unk100 = -func_80074910(0x80) - 800;
        q->unkF4 = -func_80074910(0x80) - 800;
        q->unkFC = -func_80074910(0x80) - 300;
        if (D_801F80B0[9] != NULL) {
            D_801F80B0[3]->saved = D_801F80B0[3]->func;
            D_801F80B0[3]->func = func_8005A520;
            ((Unk80059924_Car *)D_800B659C)->unk1AA = -1;
            D_801F80B0[0]->saved = D_801F80B0[0]->func;
            D_801F80B0[0]->func = func_8006995C;
            cam->unk6C = 0;
        }
    }
}

typedef struct {
    u8 pad0[8];
    s16 unk8;
    u8 padA[2];
    s16 unkC;
    s16 unkE;
    VECTOR pos;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    u8 pad26[2];
    s32 unk28;
    u8 pad2C[4];
    s32 unk30;
    u8 pad34[4];
    s16 unk38;
    s16 unk3A;
    s16 unk3C;
    u8 pad3E[0x3A];
    VECTOR home;
    u8 pad88[0x10];
    u8 *unk98;
    s16 unk9C;
    u8 pad9E[0xE];
    s16 unkAC;
} Unk80059DC0;

void func_80059924(void);

void func_80059DC0(x, z, obj, n, k)
s16 x;
s16 z;
u8 *obj;
s16 n;
s16 k;
{
    struct Task *t;
    Unk80059DC0 *p;

    if (n + 1 != D_800B650C) {
        return;
    }
    if (D_800B61DC != 0) {
        return;
    }
    t = func_80072768(D_801F80B0[3], func_80059924, 0xC4);
    if (t == NULL) {
        return;
    }
    if (obj != NULL) {
        obj[4] = 0;
    }
    p = (Unk80059DC0 *)t->vals;
    p->unk98 = obj;
    p->unk9C = n + 1;
    p->unk8 = n;
    p->unkAC = k;
    p->home.vx = p->pos.vx = (x << 9) + 0x80;
    p->home.vz = p->pos.vz = (z << 9) + 0x80;
    p->home.vy = p->pos.vy = (s16)func_80028BF0(&p->pos);
    p->unk22 = 0;
    p->unk20 = 0;
    p->unk24 = 0;
    p->unk28 = 0x8C000;
    p->unk30 = 0x12C000;
    p->unkC = 0;
    p->unkE = -1;
    p->unk38 = 0;
    p->unk3A = 0;
    p->unk3C = 0;
    D_801F8100 = t;
    func_8003EAA4(&p->pos);
    if ((s16)func_80074910(2)) {
        D_800B64CC = func_80074910(2) + 24;
    } else {
        D_800B6374 = func_80074910(2) + 26;
    }
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    u8 pad10[4];
    s16 unk14;
    s16 unk16;
    s16 unk18;
} Unk80059F74;

void func_8005A03C();

void func_80059F74(s16 a, s16 b, VECTOR *pos) {
    Unk8003BA6C_Task *t = func_800724C4(func_8005A03C, 0x10, 0x1C);
    Unk80059F74 *d;

    if (t != NULL) {
        d = (Unk80059F74 *)t->data;
        d->unk2 = a;
        d->unk0 = a + 200;
        d->unk4 = pos->vx;
        d->unkC = pos->vz;
        d->unk8 = (s16)func_80028BF0(pos);
        d->unk14 = 0xFF;
        d->unk16 = 0;
        d->unk18 = b / 2;
    }
}

void func_8005A034() {
}

typedef struct {
    s16 in;
    s16 out;
    s32 x;
    s32 y;
    s32 z;
    u8 pad10[4];
    s16 col;
    u8 pad16[2];
    s16 speed;
} Unk8005A03C;

extern s32 D_800B61CC;
extern s16 D_80094174[];

void func_8005A03C(void) {
    Unk8005A03C *p = (Unk8005A03C *)D_800B604C->vals;
    POLY_FT4 *prim = D_800B63AC;
    SVECTOR v[4];
    s16 i;
    s16 a;
    s16 h;
    s16 c;

    if ((u8 *)prim - D_800B6334 > 0xD2FFU) {
        func_800728A4();
        return;
    }
    PushMatrix();
    D_800B6574.vx = p->x - D_801981F4.vx;
    D_800B6574.vy = p->y - D_801981F4.vy;
    D_800B6574.vz = p->z - D_801981F4.vz;
    ApplyMatrix(&D_801981D4, &D_800B6574, &D_801CA274);
    h = 50;
    i = 31;
    SetRotMatrix(&D_801981D4);
    func_80084978(&D_801981D4, &D_801CA274);
    SetTransMatrix(&D_801981D4);
    c = p->col;
    a = (p->in << 1) & 0xFFF;
    do {
        v[0].vy = h;
        v[1].vy = h;
        v[2].vy = h;
        v[3].vy = h;
        v[2].vx = D_80094174[a] * p->out >> 12;
        v[3].vx = D_80094174[(a + 0x80) & 0xFFF] * p->out >> 12;
        v[0].vx = D_80094174[a] * p->in >> 12;
        v[1].vx = D_80094174[(a + 0x80) & 0xFFF] * p->in >> 12;
        v[2].vz = D_80094174[(a + 0x400) & 0xFFF] * p->out >> 12;
        v[3].vz = D_80094174[(a + 0x480) & 0xFFF] * p->out >> 12;
        v[0].vz = D_80094174[(a + 0x400) & 0xFFF] * p->in >> 12;
        v[1].vz = D_80094174[(a + 0x480) & 0xFFF] * p->in >> 12;
        D_800B61CC = RotTransPers4(&v[0], &v[1], &v[2], &v[3], (s32 *)&prim->x2, (s32 *)&prim->x3, (s32 *)&prim->x0, (s32 *)&prim->x1, &D_800B5CFC, &D_800B642C);
        if (!(D_800B642C & ~0x1FFF)) {
            if (prim->y2 > 500) {
                prim->y2 = 500;
            }
            if (prim->y3 > 500) {
                prim->y3 = 500;
            }
            if (prim->x2 < -100) {
                prim->x2 = -100;
            }
            if (prim->x3 < -100) {
                prim->x3 = -100;
            }
            if (prim->x2 > 400) {
                prim->x2 = 400;
            }
            if (prim->x3 > 400) {
                prim->x3 = 400;
            }
            *(u32 *)&prim->u0 = *(u32 *)&D_8018CDD4[611].u0;
            *(u32 *)&prim->u1 = *(u32 *)&D_8018CDD4[611].u1c;
            *(u16 *)&prim->u2 = *(u16 *)&D_8018CDD4[611].u2;
            *(u16 *)&prim->u3 = *(u16 *)&D_8018CDD4[611].u3;
            prim->r0 = c;
            prim->g0 = c;
            prim->b0 = c;
            SetPolyFT4(prim);
            SetSemiTrans(prim, 1);
            if (D_800B61CC > 0x82 && D_800B61CC < 0x1770) {
                D_800B61CC -= 0x80;
                AddPrim(D_800B62CC + (D_800B61CC >> 3), prim++);
            }
        }
        a = (a + 0x80) & 0xFFF;
    } while (i--);
    PopMatrix();
    p->in += p->speed * D_800B56A2;
    p->out += p->speed * D_800B56A2;
    func_8005A034(p);
    D_800B63AC = prim;
    p->col -= D_800B56A2 * 3;
    if (p->col <= 0) {
        func_800728A4();
    }
}

typedef struct {
    u8 pad0[0xC];
    s16 unkC;
    s16 unkE;
    VECTOR pos;
    s16 unk20;
    s16 unk22;
    u8 pad24[0x2C];
    VECTOR unk50;
    s16 unk60;
    u8 pad62[0x42];
    s16 unkA4;
    s16 padA6;
    s16 unkA8;
    s16 padAA;
    s16 unkAC;
    s16 unkAE;
    s16 unkB0;
    u8 padB2[0x66];
    s16 unk118;
    u8 pad11A[0x32];
    s16 unk14C;
    u16 unk14E;
    s16 unk150;
    s16 unk152;
    u8 pad154[0x1C];
    s16 unk170;
    u8 pad172[0x38];
    s16 unk1AA;
} Unk8005A520;

void func_8002AC94();
void func_80026D44();
void func_800272DC();
void func_8002A340();
void func_8001F1DC();
void func_8002A81C(void);

void func_8005A520(void) {
    Unk8005A520 *p = (Unk8005A520 *)D_800B604C->vals;
    s16 save = p->unkB0;
    s32 speed;

    p->unkC = (p->unk60 >> 5) * 16 + 0x200;
    p->unkB0 = save - p->unk118;
    p->pos.vy += D_80094174[p->unkB0 & 0x7FF] * 35 >> 10;
    func_8002AC94(p);
    func_800210B8(D_800B8730, &p->pos, &p->unkAC);
    func_80021AFC(p);
    p->unkB0 = save;
    speed = p->unk170;
    p->unk152 = (D_800B62C4[((p->pos.vx >> 12) & 0x1F) + ((p->pos.vz >> 7) & 0x1FE0)].block->cells + (((p->pos.vx & 0xFFF) >> 8) + ((p->pos.vz & 0xFFF) >> 8) * 16))->unk8;
    p->unk14C = 0;
    if (speed > 0x1000) {
        speed = 0x1000;
    }
    p->unk50.vx += p->unkA4 * speed * D_800B56A2 >> 13;
    p->unk50.vz += p->unkA8 * speed * D_800B56A2 >> 13;
    p->unk22 += p->unk118;
    if ((s16)(p->unk22 - p->unk14E) << 20 > 0) {
        if (p->unk118 > -0x40) {
            p->unk118 -= 4;
        }
    } else {
        if (p->unk118 < 0x40) {
            p->unk118 += 4;
        }
    }
    p->unk22 = func_80028868(p->unk22, p->unk14E, 8);
    p->unk170 += D_800B56A2 * 45;
    if (p->unk1AA == 0) {
        D_800B604C->func = D_800B604C->saved;
    } else {
        func_80026D44(p);
        func_8001F1DC(p);
        func_800272DC(p);
        func_8002A340();
        p->unk14C = 0;
        func_8002A81C();
        func_80027744((void *)p);
    }
}

void func_8005A7A4(VECTOR *to, VECTOR *from, s16 t) {
    s16 sxy[2];
    SVECTOR rot;

    PushMatrix();
    D_800B6574.vx = func_80071B7C(from->vx, to->vx, t) - D_801981F4.vx;
    D_800B6574.vy = func_80071B7C(from->vy, to->vy, t) - D_801981F4.vy;
    D_800B6574.vz = func_80071B7C(from->vz, to->vz, t) - D_801981F4.vz;
    ApplyMatrix(&D_801981D4, &D_800B6574, &D_801CA274);
    SetRotMatrix(&D_801981D4);
    func_80084978(&D_801981D4, &D_801CA274);
    SetTransMatrix(&D_801981D4);
    D_800B61CC = RotTransPers(&D_800B5A74, (s32 *)sxy, &D_800B5CFC, &D_800B642C) >> 2;
    PopMatrix();
    if (D_800B61CC >= 8 && !(D_800B642C & ~0x1FFF) && D_800B61CC < 0x1771 && (u16)(sxy[0] + 0x50) <= 0x1E0) {
        rot.vx = rot.vy = 0;
        D_800B5A7C = 1;
        rot.vz = D_800B5F64 * 12;
        func_8005FA0C(D_801FAB74, sxy[0], sxy[1], &rot, 0x20000 / D_800B61CC, D_800B56D8, D_800B56D8);
    }
}

typedef struct {
    u8 pad0[8];
    u16 unk8;
} Unk8005A9C4;

extern s16 D_800B618C;

void func_8005A9C4(s16 tex, s32 n) {
    SPRT *s = D_800B63AC;
    Unk8005A9C4 *o;

    if (D_801F80B0[12] == NULL) {
        return;
    }
    o = (Unk8005A9C4 *)D_801F80B0[12]->vals;
    if (n == 0) {
        return;
    }
    if (D_800B6614->unk178A != 0) {
        s->y0 = 0xC0;
    } else {
        s->y0 = 0xC8;
    }
    s->x0 = (n << 11) / D_8018C990[D_800B618C] - o->unk8;
    s->clut = D_8018CDD4[tex].clut;
    s->w = 0x20;
    s->h = 0x20;
    s->u0 = D_8018CDD4[tex].u0;
    s->v0 = D_8018CDD4[tex].v0;
    SetSprt(s);
    SetShadeTex(s, 1);
    AddPrim(D_800B62CC + 1, s);
    s++;
    SetDrawMode((DR_MODE *)s, 1, 1, D_8018CDD4[tex].tpage0, NULL);
    AddPrim(D_800B62CC + 1, s);
    D_800B63AC = (DR_MODE *)s + 1;
}

void func_8005AB64(void) {
    u8 unused[24];
}

typedef struct {
    u8 pad0[4];
    s32 unk4;
    s16 unk8;
    u8 padA[0x10A];
    s16 unk114;
} Unk8005AB70;

extern s32 func_8005AF8C(VECTOR *pos, s32 track);

void func_8005AB70(void) {
    Unk8005AB70 *d = (Unk8005AB70 *)D_800B604C->vals;
    s32 me;
    s32 other;
    s32 diff;
    s32 track = D_800B618C;
    u8 unused[16];

    if (D_801F80B0[3] == NULL) {
        return;
    }
    me = func_8005AF8C((VECTOR *)((u8 *)D_801F80B0[3]->vals + 0x10), track);
    d->unk4 = me;
    if (D_801F80B0[21] != NULL) {
        other = func_8005AF8C((VECTOR *)((u8 *)D_801F80B0[21]->vals + 0x10), D_800B618C);
        diff = other - me;
        if (ABS(diff) > 0x2EE0) {
            if (me < other) {
                D_800B572C = D_80091708;
                if (d->unk114 == 0) {
                    d->unk114 = -1;
                    func_80072374(func_80050780, 0x54);
                    D_800B61DC = -1;
                    func_8005119C();
                    return;
                }
            } else {
                other = me - 0x2EE0;
            }
        }
        me = (other + me) >> 1;
    }
    if (D_800B66DC == 5) {
        d->unk8 = ((me << 11) + (D_8018C990[D_800B618C] >> 1)) / D_8018C990[D_800B618C] - 0x78;
        func_8005A9C4(0x1D5, d->unk4);
        func_8005AB64();
    }
    if (D_800B5DFC == 4) {
        D_800B604C->func = func_8005AD38;
        func_80072A40(2);
    }
}

void func_8005BA74(void);
void func_8005AB70(void);

void func_8005AD38(void) {
    s16 n = D_800936C4[D_800B640C].unk2;

    D_800B618C = n * 3;
    ((s16 *)D_800B604C->vals)[0x114 / 2] = 0;
    D_801F80B0[21] = func_80072768(D_801F80B0[3], func_8005BA74, 0x218);
    D_800B5DFC = 5;
    if (D_800B66DC == 12) {
        D_800B650C = D_800B618C / 3 + 1;
        func_80050688();
    }
    D_800B604C->func = func_8005AB70;
}

typedef struct {
    s32 a;
    s32 b;
} Unk8005AE34_Key;

s32 func_8005AE34(s32 t, VECTOR *out, s16 idx) {
    Unk8005AE34_Key *k;
    s32 *tm;
    s32 n;
    s16 f;

    k = (Unk8005AE34_Key *)D_800B8540[idx];
    tm = D_801F7540[idx];
    n = D_800BA628[idx] - 2;
    for (; n != -1; n--) {
        if (tm[n] < t) {
            f = ((t - tm[n]) << 12) / (tm[n + 1] - tm[n]);
            if (f > 0x1000) {
                f = 0x1000;
            }
            if (f < 0) {
                f = 0;
            }
            out->vx = func_80071B7C(k[n].a, k[n + 1].a, f);
            out->vz = func_80071B7C(k[n].b, k[n + 1].b, f);
            return -1;
        }
    }
    return 0;
}

// NON_MATCHING: a sum lands in a different register
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh3/nonmatchings/game_53BB8", func_8005AF8C);
#else
typedef struct {
    s32 x;
    s32 z;
} Unk8005AF8C_Point;

extern s16 D_800B618C;
extern VECTOR D_801F83D4;
s32 func_80028E80(VECTOR *p, VECTOR *a, VECTOR *b);
s32 func_80028F4C(VECTOR *a, VECTOR *b, VECTOR *p);

s32 func_8005AF8C(pos, track)
VECTOR *pos;
s16 track;
{
    s32 best = 0x8000;
    s16 found = -1;
    s32 i = D_800BA628[track];
    s32 *dist = D_801F7540[track];
    Unk8005AF8C_Point *path = (Unk8005AF8C_Point *)D_800B8540[track];
    s16 before = -1;
    s16 after = -1;
    s32 d;
    s32 near;
    s32 dx;
    s32 dz;

    while (--i != -1) {
        dx = func_80028CEC(path[i].x - pos->vx);
        dz = func_80028CEC(path[i].z - pos->vz);
        if (dx + dz < best) {
            best = dx + dz;
            found = i;
        }
    }
    if (found == -1) {
        return 0;
    }
    if (found != 0) {
        D_801F76D0.vx = path[found].x;
        D_801F76D0.vz = path[found].z;
        D_801F83D4.vx = path[found - 1].x;
        D_801F83D4.vz = path[found - 1].z;
        before = func_80028F4C(&D_801F76D0, &D_801F83D4, pos);
    }
    if (found < D_800BA628[D_800B618C] - 1) {
        D_801F76D0.vx = path[found].x;
        D_801F76D0.vz = path[found].z;
        D_801F83D4.vx = path[found + 1].x;
        D_801F83D4.vz = path[found + 1].z;
        after = func_80028F4C(&D_801F76D0, &D_801F83D4, pos);
    }
    if (before == -1 && after == -1) {
        return 0;
    }
    if (after == -1) {
        found--;
    } else if (before != -1 && before < after) {
        found--;
    }
    D_801F76D0.vx = path[found].x;
    D_801F76D0.vz = path[found].z;
    D_801F83D4.vx = path[found + 1].x;
    D_801F83D4.vz = path[found + 1].z;
    d = func_80028E80(&D_801F76D0, &D_801F83D4, pos);
    return (((dist[found + 1] - dist[found]) * (s16)d) >> 12) + dist[found];
}
#endif

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
    SVECTOR rot;
    u8 pad28[0x28];
    VECTOR unk50;
    s16 unk60;
    u8 pad62[0xEC];
    s16 unk14E;
    u8 pad150[0xA];
    s16 unk15A;
    u8 pad15C[0x14];
    s16 unk170;
    u8 pad172[0x66];
    s16 unk1D8;
    s16 unk1DA;
    u8 pad1DC[8];
    s16 unk1E4;
    u8 pad1E6[0x12];
    s32 unk1F8;
} Unk8005B274;

typedef struct {
    s32 unk0;
    s32 unk4;
} Unk8005B274_Track;

typedef struct {
    u8 pad0[0x36];
    s16 unk36;
    u8 pad38[0x2C];
} Unk8005B274_Stats;

extern SVECTOR D_800B58F0;
void func_80028310(SVECTOR *rot, SVECTOR *v, VECTOR *base, VECTOR *out);
void func_8006F970(s32 value);

void func_8005B274(void) {
    Unk8005B274 *p = (Unk8005B274 *)D_800B604C->vals;
    VECTOR pt;
    VECTOR unused;
    SVECTOR v = D_800B58F0;
    Unk8005B274_Stats *c = (Unk8005B274_Stats *)&D_80092480[D_800B659C->unk8];
    Unk8005B274 *q;
    Unk8005B274_Track *track;
    s32 n;
    s32 gap;
    s32 limit;
    s16 d;
    s16 turn;
    s16 k;
    s16 r;
    s16 t;

    if (D_801F80B0[3] == NULL) {
        return;
    }
    q = (Unk8005B274 *)D_801F80B0[3]->vals;
    if (D_801F80B0[12] == NULL) {
        return;
    }
    d = 0;
    track = (Unk8005B274_Track *)D_801F80B0[12]->vals;
    p->unk170--;
    p->unk14E = 0;
    if (p->unk170 < 0) {
        p->unk170 = func_80074910(200) + 600;
        do {
            r = func_80074910(2);
            t = D_800B618C + 1;
            k = r + t;
        } while (k == p->unk15A);
        n = func_8005AF8C(&p->pos, k);
        if (n != 0) {
            func_8005AE34(n, &pt, k);
            if (func_80028A48(&pt, &p->pos) < 0x800) {
                p->unk15A = k;
            }
        }
    }
    n = func_8005AF8C(&p->pos, p->unk15A);
    if (n != 0) {
        func_8005AE34(n + 0x5F4, &pt, p->unk15A);
        d = (((u16)p->rot.vy - func_80028648(&pt, &p->pos)) << 20) >> 20;
        turn = d >> 4;
        if (turn == 0) {
            if (d > 0) {
                turn = 1;
            } else {
                turn = -1;
            }
        }
        p->rot.vy -= turn;
        func_80028310(&q->rot, &v, &q->pos, &D_801F76D0);
        if (func_80028A48(&pt, &D_801F76D0) < 0x200) {
            p->unk170 = -1;
        }
        func_80028310(&p->rot, &v, &p->pos, &D_801F76D0);
        if (func_80028A48(&q->pos, &D_801F76D0) < 0x200) {
            p->unk170 = -1;
        }
    }
    n = func_8005AF8C(&p->pos, D_800B618C);
    gap = n - track->unk4;
    limit = c->unk36;
    if (limit < 0x500) {
        limit = 0x500;
    }
    if (func_80028CEC(d) > 0x40) {
        if (gap > 0 || func_80028CEC(d) > 400) {
            p->unk60 = func_8002881C(p->unk60, 0x400, 0x40);
        }
    } else if (p->unk1E4 != 0) {
        p->unk1D8--;
        p->unk60 = func_8002881C(p->unk60, 0, 0x80);
        if (p->unk1D8 < 0) {
            p->unk1E4 = 0;
            p->unk1DA = 0;
            p->unk1D8 = 10;
        }
    } else if (p->unk1DA != 0) {
        if (gap > 0x800) {
            p->unk1D8--;
            p->unk60 = func_8002881C(p->unk60, limit - 0x40, 0x10);
        } else if (gap > 0x400) {
            p->unk1D8--;
            p->unk60 = func_8002881C(p->unk60, limit + 0x80, 0x10);
        } else if (gap > 0) {
            p->unk60 = func_8002881C(p->unk60, limit + 0x200, 0x20);
        } else {
            p->unk60 = func_8002881C(p->unk60, limit + 0x400, 0x40);
        }
        if (p->unk1D8 < 0) {
            p->unk1D8 = func_80074910(40) + 90;
            p->unk1DA = 0;
        }
    } else {
        if (gap < -0x400) {
            p->unk1D8--;
            p->unk60 = func_8002881C(p->unk60, limit + 0x200, 0x10);
        } else if (gap < -0x200) {
            p->unk1D8--;
            p->unk60 = func_8002881C(p->unk60, limit, 0x80);
        } else {
            p->unk1D8--;
            p->unk60 = func_8002881C(p->unk60, limit - 0x100, 0x10);
        }
        func_8006F970(p->unk1D8);
        if (p->unk1D8 < 0) {
            p->unk1D8 = func_80074910(20) + 30;
            p->unk1DA = -1;
        }
    }
    if (p->unk60 < 0x6E0 && p->unk1E4 == 0) {
        p->unk60 = 0x780;
    }
    if (gap < -0x2000) {
        n = func_8005AF8C(&D_800B659C->pos, p->unk15A) - 0x1000;
        if (n < 0) {
            n = 0;
        }
        func_8005AE34(n, &p->pos, p->unk15A);
        func_8005AE34(n + 0x400, &pt, p->unk15A);
        p->unk50.vx = p->pos.vx << 5;
        p->unk50.vy = p->pos.vy << 5;
        p->unk50.vz = p->pos.vz << 5;
        p->rot.vy = func_80028648(&pt, &p->pos);
    }
    p->unk1F8 = func_8002881C(p->unk1F8, n, 0x80);
}

INCLUDE_SDATA("asm/dh3/nonmatchings/game_53BB8", D_800B58F0);

typedef struct {
    u8 pad0[4];
    s32 unk4;
    u8 pad8[0x10C];
    s16 unk114;
} Unk8005B7B0_T;

typedef struct {
    u8 pad0[0xE];
    s16 unkE;
    VECTOR pos;
    s16 unk20;
    s16 unk22;
    u8 pad24[0x88];
    SVECTOR rot;
    u8 padB4[0x64];
    s16 unk118;
    u8 pad11A[0xBE];
    s16 unk1D8;
    u8 pad1DA[0xA];
    s16 unk1E4;
    u8 pad1E6[0x12];
    s32 unk1F8;
    s16 unk1FC;
} Unk8005B7B0;

typedef struct {
    s16 unk0;
    s16 unk2;
} Unk80091E04;

extern Unk80091E04 D_80091E04;
extern Unk800B5F34 D_80091738[];
extern u8 D_800B5720[];

void func_8005B274();
void func_800272DC();
void func_80026D44();
void func_8002A340();

void func_8005B7B0(void) {
    Unk8005B7B0 *p = (Unk8005B7B0 *)D_800B604C->vals;
    Unk8005B7B0_T *t;
    s32 d;
    s16 i;
    VECTOR unused;

    func_80066730(&p->pos, p->unk22, p->unk1FC);
    func_8005A9C4(0x1D4, p->unk1F8);
    if (D_801F80B0[12] == NULL) {
        return;
    }
    t = (Unk8005B7B0_T *)D_801F80B0[12]->vals;
    if (t->unk114 != 0) {
        func_80059F74(800, 100, &p->pos);
        func_80059F74(800, 50, &p->pos);
        func_800606D8(&p->pos);
        func_800606D8(&p->pos);
        func_8006B2B4(&p->pos, 240, 50);
        func_8006B2B4(&p->pos, 200, 30);
        func_80054CE4(p->unk1FC);
        p->unk1FC = -1;
        D_800B604C->func = func_80054D3C;
        return;
    }
    d = func_80028A48(&D_800B659C->pos, &p->pos) * 2;
    if (d < 6000) {
        if (d > 0x1000) {
            d = 0x1000;
        }
        D_80091E04.unk0 = func_80071B7C(625, 128, d);
        D_80091E04.unk2 = func_80071B7C(625, 128, d);
    }
    D_800B572C = D_80091738;
    p->pos.vy = (s16)func_80028BF0(&p->pos);
    func_800210B8(D_801FAB78[10], &p->pos, (s16 *)&p->rot);
    if (func_800564EC(0, p)) {
        func_80067394(&p->pos, p->unkE);
        func_8006DE04(2000);
        if (func_8005AF8C(&p->pos, D_800B618C) - t->unk4 > 0) {
            if (p->unk1E4 != 0) {
                p->unk1D8 = func_8002881C(p->unk1D8, 160, 40);
                p->unk118 = func_80074910(600) - 300;
            } else {
                p->unk1D8 = 60;
                p->unk1E4 = -1;
                p->unk118 = func_80074910(400) - 200;
            }
        }
        func_8005D5A0(&p->pos, &p->rot, 30, D_800B5720);
    }
    for (i = 0; i < D_800B56A2; i++) {
        func_8005B274();
        func_80054B08(4);
        func_8001F1DC((void *)p);
        func_800272DC(p);
        func_80026D44(p);
        func_8002A340();
        func_80027744((void *)p);
    }
}

typedef struct {
    u8 pad0[8];
    s16 unk8;
    u8 padA[4];
    s16 unkE;
    u8 pad10[0x10];
    s16 unk20;
    s16 unk22;
    s16 unk24;
    u8 pad26[2];
    u8 unk28[0x10];
    s16 unk38;
    s16 unk3A;
    s16 unk3C;
    u8 pad3E[0x12];
    VECTOR unk50;
    u8 pad60[0xFA];
    s16 unk15A;
    u8 pad15C[0x14];
    s16 unk170;
    u8 pad172[0x66];
    s16 unk1D8;
    s16 unk1DA;
    u8 pad1DC[8];
    s16 unk1E4;
    u8 pad1E6[0x12];
    s32 unk1F8;
    s16 unk1FC;
} Unk8005BA74;

s32 func_8005AE34(s32 a, VECTOR *v, s16 b);
void func_8005B7B0(void);

void func_8005BA74(void) {
    struct Task *t = D_800B604C;
    Unk8005BA74 *p;
    VECTOR v;

    t->flags = 3;
    p = (Unk8005BA74 *)t->vals;
    p->unk15A = D_800B618C + 1;
    func_8005AE34(0x14, &p->unk50, p->unk15A);
    func_8005AE34(0x200, &v, p->unk15A);
    p->unk8 = 2;
    p->unk20 = 0;
    p->unk24 = 0;
    p->unk22 = func_80028648(&v, &p->unk50);
    p->unk8 = 2;
    p->unk170 = 100;
    p->unk38 = 0;
    p->unk3A = 0;
    p->unk3C = 0;
    p->unk1D8 = 100;
    p->unk1DA = -1;
    p->unk1F8 = 0;
    p->unk1E4 = 0;
    p->unk50.vx <<= 5;
    p->unk50.vz <<= 5;
    func_80054C10(p->unk8);
    p->unk1FC = func_800691E8(&D_8018CC68, (s32)func_8006738C);
    func_8006B48C(0x1E, p->unk28);
    func_8002C234(p->unk8, p);
    p->unkE = 3;
    D_800B604C->func = func_8005B7B0;
}

typedef struct {
    u8 pad0[0x214];
    s16 unk214;
    u8 pad216[0x2A];
    s16 unk240;
    u8 pad242[0xA];
    s16 unk24C[5];
    s16 unk256[5];
} Unk8005BBA8;

void func_8005BBA8(s16 idx) {
    Unk8005BBA8 *p = (Unk8005BBA8 *)D_800B604C->vals;

    p->unk24C[idx] += p->unk256[idx];
    if (p->unk24C[idx] > 100) {
        p->unk24C[idx] = 100;
        p->unk256[idx] = -func_80074910(6) - 4;
    } else if (p->unk24C[idx] < -100) {
        p->unk24C[idx] = -100;
        p->unk256[idx] = func_80074910(6) - 4;
    }
    if (p->unk24C[idx] > 0) {
        p->unk256[idx]--;
    } else {
        p->unk256[idx]++;
    }
    if (p->unk240 != 3 || p->unk214 < 0x20) {
        p->unk24C[idx] = func_8002881C(p->unk24C[idx], 0, 2);
    } else if ((s16)func_80074910(10) == 0) {
        p->unk256[idx] = func_80074910(16) - 8;
    }
}

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
    SVECTOR rot;
    u8 pad28[0x30];
} Unk8005BCF8_Part;

typedef struct {
    Unk8005BCF8_Part part[3];
    u8 pad108[0x10C];
    s16 speed;
    u8 pad216[2];
    VECTOR unk218;
    u8 pad228[8];
    s16 unk230;
    s16 track;
    s32 dist;
    u8 pad238[2];
    s16 unk23A;
    u8 pad23C[2];
    s16 unk23E;
    u8 pad240[0xC];
    s16 unk24C[5];
    s16 unk256[5];
    s16 sound[5];
    u8 pad26A[0x22];
    s16 unk28C;
    s16 unk28E;
    s32 unk290;
    s16 model;
    s16 unk296;
    s16 unk298;
    s16 unk29A;
    s16 count;
} Unk8005BCF8;

void func_8005BCF8(void) {
    Unk8005BCF8 *p = (Unk8005BCF8 *)D_800B604C->vals;
    VECTOR a;
    VECTOR b;
    s16 hit[5];
    s32 nearest = 0x4000;
    s32 d;
    s16 i;

    p->unk28E = -1;
    if (D_8018C990[p->track] - 0x830 < p->dist) {
        p->speed = 0;
    } else if (D_8018C990[p->track] - 0x1000 < p->dist) {
        p->unk230 = 0;
    }
    i = p->count;
    while (i--) {
        d = i * p->unk23E + p->dist;
        func_8005AE34(d, &p->unk218, p->track);
        if (func_80028A48(&p->unk218, &D_800B659C->pos) < nearest) {
            nearest = func_80028A48(&p->unk218, &D_800B659C->pos);
        }
        func_8005AE34(d + p->unk23A, &a, p->track);
        func_8005AE34(d - p->unk23A, &b, p->track);
        if (p->unk296 != 0) {
            a.vy = b.vy = p->unk296;
        } else {
            a.vy = (s16)func_80028BF0(&a);
            b.vy = (s16)func_80028BF0(&b);
        }
        p->part[i].pos.vx = (a.vx + b.vx) >> 1;
        p->part[i].pos.vz = (a.vz + b.vz) >> 1;
        p->part[i].pos.vy = (a.vy + b.vy) >> 1;
        func_8002924C(&a, &b, &p->part[i].rot);
        p->part[i].rot.vy = -p->part[i].rot.vy;
        p->part[i].rot.vx = -p->part[i].rot.vx;
        p->part[i].rot.vz = p->unk24C[i];
        if (i != 0) {
            hit[i] = func_800210B8((void *)D_801FAB28[p->model + 1], &p->part[i].pos, &p->part[i].rot.vx);
        } else {
            hit[0] = func_800210B8((void *)D_801FAB28[p->model], &p->part[0].pos, &p->part[0].rot.vx);
        }
        func_80066730(&p->part[i].pos, p->part[i].rot.vy, p->sound[i]);
        if (p->unk296 == 0 && hit[i] != 0 && func_800564EC(D_800B61F4, &p->part[i]) != 0 && D_800B64E4 != 0) {
            func_80067394(&p->part[i].pos, 4);
        }
        func_8005BBA8(i);
    }
    p->dist += p->speed * D_800B56A2;
    p->speed = func_8002881C(p->speed, p->unk230, p->unk28C);
    i = p->count;
    while (i--) {
        if (hit[i] != 0) {
            p->unk298 = -1;
            p->unk29A = 60;
            return;
        }
        if (func_80028A48(&p->part[i].pos, &D_800B659C->pos) < 0x1000) {
            p->unk298 = -1;
            p->unk29A = 60;
        }
    }
    p->unk29A -= D_800B56A2;
    if (p->unk29A < 0) {
        i = p->count;
        while (i--) {
            if (p->sound[i] != -1) {
                func_80054CE4(p->sound[i]);
                p->sound[i] = -1;
            }
        }
        func_8004DCC4(p->unk290);
        D_800B604C->func = func_80054D3C;
    }
}

typedef struct {
    u8 pad0[4];
    u8 unk4;
    s8 unk5;
    u8 pad6[2];
} Unk8005C1BC_Def;

typedef struct {
    u8 pad0[0x232];
    s16 unk232;
    u8 pad234[4];
    s16 unk238;
    u8 pad23A[0x4E];
    s32 unk288;
    u8 pad28C[2];
    s16 unk28E;
    Unk8005C1BC_Src *unk290;
    s16 unk294;
    s16 unk296;
    u8 pad298[4];
    s16 unk29C;
} Unk8005C1BC_Obj;

void func_8005BCF8(void);
void func_8005C2CC(Unk8005C1BC_Obj *obj, s32 arg);

void func_8005C1BC(Unk8005C1BC_Src *src, s16 id, s16 a2, s16 a3) {
    Unk8005C1BC_Def *d;
    SVECTOR unused;
    struct Task *t;
    Unk8005C1BC_Obj *obj;
    s16 k;
    u8 c;

    d = &((Unk8005C1BC_Def *)D_800B6234)[id];
    k = d->unk5 % 10 * 3;
    c = d->unk4;
    t = func_80072768(D_801F80B0[3], func_8005BCF8, 0x2A0);
    if (t != NULL) {
        obj = (Unk8005C1BC_Obj *)t->vals;
        t->flags |= 0x21;
        if (src != NULL) {
            src->unk4 = 0;
        }
        obj->unk290 = src;
        obj->unk296 = a2;
        obj->unk29C = a3;
        obj->unk294 = c;
        obj->unk28E = 0;
        obj->unk288 = 0;
        obj->unk238 = 0;
        obj->unk232 = id;
        func_8005C2CC(obj, k * 2);
    }
}

typedef struct {
    u8 pad0[0xE];
    s16 unkE;
    u8 pad10[0x18];
    s32 unk28[4];
    s16 unk38;
    s16 unk3A;
    s16 unk3C;
    u8 pad3E[0x1A];
} Unk8005C2CC_Part;

typedef struct {
    Unk8005C2CC_Part parts[6];
    u8 pad210[4];
    s16 unk214;
    s16 pad216;
    VECTOR unk218;
    SVECTOR unk228;
    s16 unk230;
    s16 unk232;
    s32 unk234;
    s16 unk238;
    s16 unk23A;
    s16 unk23C;
    s16 unk23E;
    s16 unk240;
    u8 pad242[0xA];
    s16 unk24C[5];
    s16 unk256[5];
    s16 unk260[16];
    u8 unk280[12];
    s16 unk28C;
    u8 pad28E[6];
    s16 unk294;
    s16 unk296;
    s16 unk298;
    s16 unk29A;
    s16 unk29C;
} Unk8005C2CC;

int abs(int);
s32 func_80028648(VECTOR *a, VECTOR *b);

void func_8005C2CC(Unk8005C1BC_Obj *obj, s32 arg) {
    Unk8005C2CC *o = (Unk8005C2CC *)obj;
    VECTOR v;
    s16 i;

    i = o->unk29C;
    while (i--) {
        o->parts[i].unkE = 4;
        func_8006B48C(o->unk294, o->parts[i].unk28);
        o->parts[i].unk38 = 0;
        o->parts[i].unk3A = 0;
        o->parts[i].unk3C = 0;
        func_80054C10(o->unk294);
        if (i == 0 || i == o->unk29C - 1) {
            o->unk260[i] = func_800691E8(&D_8018CC68, (s32)func_8006738C);
        } else {
            o->unk260[i] = -1;
        }
    }
    o->unk214 = arg;
    o->unk29A = 0xB4;
    o->unk23A = 0x540;
    o->unk230 = arg;
    o->unk28C = o->unk214 / 32;
    o->unk23C = 0;
    if (o->unk28C == 0) {
        o->unk28C = 1;
    }
    o->unk23E = -(o->parts[0].unk28[2] >> 12) * 2;
    if (o->unk29C == 6) {
        o->unk23E -= 200;
    }
    if (D_800B66DC == 12) {
        o->unk23E -= 200;
    }
    o->unk234 = abs(o->unk23E) * (o->unk29C + 1);
    i = o->unk29C;
    while (i--) {
        o->unk24C[i] = func_80074910(200) - 100;
        o->unk256[i] = func_80074910(16) - 8;
        o->unk280[i] = func_80074910(4);
    }
    func_8005AE34(o->unk234, &o->unk218, o->unk232);
    func_8005AE34(o->unk23A + o->unk234, &v, o->unk232);
    o->unk228.vx = 0;
    o->unk228.vy = func_80028648(&v, &o->unk218);
    o->unk228.vz = 0;
    o->unk298 = 0;
    o->unk238 = func_80074910(200) + 400;
    o->unk240 = 3;
}

typedef struct {
    SVECTOR pos[32];
    SVECTOR vel[32];
    s16 life[32];
    u8 pad240[8];
    VECTOR origin;
} Unk8005C544;

void func_8005C544(void) {
    TILE *start = (TILE *)D_800B63AC;
    Unk8005C544 *d = (Unk8005C544 *)D_800B604C->vals;
    TILE *prim;
    SVECTOR push;
    s16 i;
    s16 weight;

    PushMatrix();
    i = 32;
    D_800B6574.vx = d->origin.vx - D_801981F4.vx;
    D_800B6574.vy = d->origin.vy - D_801981F4.vy;
    D_800B6574.vz = d->origin.vz - D_801981F4.vz;
    prim = start;
    ApplyMatrix(&D_801981D4, &D_800B6574, &D_801CA274);
    SetRotMatrix(&D_801981D4);
    func_80084978(&D_801981D4, &D_801CA274);
    SetTransMatrix(&D_801981D4);
    gteMIMefunc(d->pos, d->vel, 32, 0x1000);
    while (i--) {
        if (d->life[i] != 0) {
            D_800B61CC = RotTransPers(&d->pos[i], (s32 *)&start->x0, &D_800B5CFC, &D_800B642C);
            d->vel[i].vy -= 2;
            push.vx = D_80094174[(d->pos[i].vz * 8) & 0xFF8] >> 7;
            push.vy = D_80094174[(d->pos[i].vx * 16) & 0xFF0] >> 6;
            push.vz = D_80094174[(d->pos[i].vy * 8) & 0xFF8] >> 7;
            d->life[i] += 0x40;
            weight = 0x1000 - d->life[i];
            if (weight < 0) {
                weight = 0;
            }
            LoadAverageShort12(&d->pos[i], &push, 0x1000, weight, &d->pos[i]);
            if (d->pos[i].vy < 0) {
                d->pos[i].vy = 0;
                d->vel[i].vy = -d->vel[i].vy >> 1;
            }
            if (D_800B61CC < 0x20 || (D_800B642C & ~0x1FFF)) {
                d->life[i] = 0;
            } else {
                prim->h = ((i >> 1) & 1) + 1;
                prim->w = (i & 1) + 1;
                SetTile(start);
                prim->r0 = i << 3;
                prim->g0 = i << 3;
                prim->b0 = i << 3;
                AddPrim(D_800B62CC + (D_800B61CC >> 3), prim++);
                start++;
            }
        }
    }
    D_800B63AC = (void *)start;
    PopMatrix();
}

typedef struct {
    u8 pad0[0x200];
    s16 unk200[32];
    u8 pad240[8];
    u8 unk248[4];
    s32 unk24C;
} Unk8005C850;

void func_8005C544(void);

void func_8005C850(void) {
    Unk8005C850 *d = (Unk8005C850 *)D_800B604C->vals;
    s16 i;

    d->unk24C = (s16)func_80028BF0(d->unk248);
    i = 0x1F;
    do {
        d->unk200[i] = 0;
    } while (i--);
    D_800B604C->func = func_8005C544;
}

typedef struct {
    u8 pad0[0xC];
    s16 unkC;
    u8 padE[2];
    VECTOR pos;
    SVECTOR rot;
    u8 pad28[0x4A];
    s16 unk72;
    u8 pad74[0x14];
    s16 unk88;
    u8 pad8A[0xE];
    s32 unk98;
    s16 unk9C;
} Unk8005C8C4;

typedef struct {
    u8 pad0[0x114];
    s16 unk114;
} Unk8005C8C4_Q;

void func_80058C44(void);

void func_8005C8C4(void) {
    Unk8005C8C4 *p = (Unk8005C8C4 *)D_800B604C->vals;
    Unk8005C8C4_Q *q;

    if (D_801F80B0[12] == NULL) {
        return;
    }
    q = (Unk8005C8C4_Q *)D_801F80B0[12]->vals;
    if ((s16)func_800210B8((void *)D_801FAB28[0], &p->pos, (s16 *)&p->rot)) {
        if (D_800B61DC == 0 && D_800B613C != 7) {
            func_800597F8();
        }
    } else {
        p->unkC = 0;
    }
    func_800564EC(D_800B61F4, p);
    if (D_800B61DC != 0) {
        return;
    }
    if (p->unk72 == 0) {
        return;
    }
    func_80067394(&p->pos, 0);
    if (D_800B64E4 != 0) {
        func_8006723C();
        func_80067210();
        D_800B572C = D_80091708;
        q->unk114 = -1;
        func_8006B2B4(&p->pos, 0xF0, 0x32);
        func_8006B170(&p->pos, 0xF0, 0x46);
        func_8005D3DC(&p->pos, &p->rot, 0, D_800B5720);
        p->unk88 = 0;
        p->unk9C = -1;
        D_800B649C = 100;
        D_800B6664 = 0;
        if (D_801F80B0[0] != NULL) {
            D_801F80B0[0]->func = func_80022604;
        }
        D_800B61DC = -1;
        D_800B604C->func = func_80058C44;
    } else {
        D_800B572C = D_80091708;
        func_8004DCC4(p->unk98);
        q->unk114 = -1;
        func_80072374(func_80050780, 0x54);
        D_800B61DC = -1;
        func_8005119C();
        D_800B604C->func = func_80054D3C;
    }
}

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
    s16 rot[4];
    u8 pad28[0x4A];
    s16 unk72;
    u8 pad74[0x14];
    s16 unk88;
    u8 pad8A[0x12];
    s16 unk9C;
} Unk8005CADC;

void func_8006723C(void);
void func_80067210(void);
void func_8006B170();

void func_8005CADC(void) {
    Unk8005CADC *p = (Unk8005CADC *)D_800B604C->vals;

    if (func_800210B8((void *)D_801FAB28[0], &p->pos, p->rot) && D_800B613C != 7) {
        func_800597F8();
    }
    func_800564EC(D_800B61F4, p);
    if (D_800B61DC == 0 && p->unk72 != 0) {
        func_80067394(&p->pos, 0);
        if (D_800B64E4 != 0) {
            func_8006723C();
            func_80067210();
            func_8006B2B4(&p->pos, 0xF0, 0x32);
            func_8006B170(&p->pos, 0xF0, 0x46);
            func_8005D3DC(&p->pos, p->rot, 0, D_800B5720);
            p->unk88 = 0;
            p->unk9C = -1;
            D_800B649C = 100;
            D_800B6664 = 0;
            if (D_801F80B0[0] != NULL) {
                D_801F80B0[0]->func = func_80022604;
            }
            D_800B61DC = -1;
            D_800B604C->func = func_80058C44;
        }
    }
}

typedef struct {
    u8 pad0[0xC];
    s16 unkC;
    s16 unkE;
    VECTOR pos;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    u8 pad26[2];
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    u8 pad34[0x3E];
    s16 unk72;
    u8 pad74[0x24];
    u8 *unk98;
} Unk8005CC44_Obj;

void func_8005CC44(s16 x, s16 z, u8 *src, s16 d) {
    struct Task *t;
    Unk8005CC44_Obj *o;

    if (D_800B61DC != 0) {
        return;
    }
    t = func_80072768(D_801F80B0[3], func_8005C8C4, 0xC4);
    if (t == NULL) {
        return;
    }
    D_801F80B0[23] = t;
    o = (Unk8005CC44_Obj *)t->vals;
    o->unk98 = src;
    src[4] = 0;
    t->flags = 0x21;
    o->unk72 = 0;
    o->pos.vx = x << 9;
    o->pos.vz = z << 9;
    o->pos.vy = (s16)func_80028BF0(&o->pos);
    o->unk20 = 0;
    o->unk22 = 0;
    o->unk24 = 0;
    o->unkE = 1;
    o->unkC = 0;
    func_8006B48C(0, &o->unk28);
    o->unk28 = 0x12C000;
    o->unk30 = 0x12C000;
    if ((s16)func_80074910(2) != 0) {
        D_800B64CC = func_80074910(2) + 0x18;
    } else {
        D_800B6374 = func_80074910(2) + 0x1A;
    }
}

INCLUDE_DATA("asm/dh3/nonmatchings/game_53BB8", D_8009386C);

INCLUDE_DATA("asm/dh3/nonmatchings/game_53BB8", D_80093894);

INCLUDE_DATA("asm/dh3/nonmatchings/game_53BB8", D_800938BC);

INCLUDE_DATA("asm/dh3/nonmatchings/game_53BB8", D_800938C4);

INCLUDE_DATA("asm/dh3/nonmatchings/game_53BB8", D_8009390C);

INCLUDE_DATA("asm/dh3/nonmatchings/game_53BB8", D_80093918);
