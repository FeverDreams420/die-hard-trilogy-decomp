#include "common.h"
#include "psyq/libapi.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "dh3/game_29F84.h"
#include "dh3/game_3B178.h"
#include "dh3/game_types.h"
#include "dh3/game.h"
#include "dh3/engine/sound.h"
#include "dh3/engine/system.h"
#include "dh3/game_4C828.h"
#include "dh3/game_53BB8.h"
#include "dh3/game_6995C.h"
#include "dh3/game_6B424.h"
#include "dh3/gfx/draw.h"
#include "dh3/gfx/flat_poly.h"
#include "dh3/gfx/matrix.h"
#include "dh3/gfx/transform.h"
#include "dh3/level/level_setup.h"
#include "dh3/ui/results.h"
#include "dh3/ui/text.h"

void func_8001F1DC(Unk8001F1DC *p);
extern s32 D_800B5F64;
extern SVECTOR D_800B5A74;
s16 func_800210B8(void *a, VECTOR *pos, s16 *rot);
void func_80021AFC(void *p);
void func_800220D0(void);
extern VECTOR D_801F76D0;
extern s16 D_800B613C;
extern s16 D_800B66DC;
void func_80023310(void);
s16 func_80074910(s32);
extern s16 D_80094174[];
extern s16 D_800B5DE4;
extern s16 D_800B5DEC;
extern s16 D_800B571A;
extern s16 D_800B6304;
extern s32 D_800B6500;
extern u16 D_8009730A;
extern u16 D_80097306;
extern s16 D_800B5718;
extern void *D_800B63AC;
void func_80065C2C(void);
void func_80072A40(s16 mask);
void func_80026D44(Unk80026D44 *p);
extern s16 D_800B63BC;
void func_800272DC(Unk800272DC *p);
void func_80027744(Unk80027744 *p);
void func_80027794(Unk80027794 *p);

extern u8 D_80091E20[];

void func_80029F84(VECTOR *p) {
    u8 *tbl;
    s16 hit = 0;
    s16 pass;
    s16 d;

    tbl = D_80091E0C;
    pass = 1;
    do {
        for (d = 0x100; d < 0x1000; d += 0x100) {
            D_801F76D0.vx = p->vx + d;
            D_801F76D0.vz = p->vz;
            if (tbl[func_80056B14(&D_801F76D0) >> 12]) {
                hit = -1;
                p->vx += d;
                break;
            }
            D_801F76D0.vx = p->vx - d;
            if (tbl[func_80056B14(&D_801F76D0) >> 12]) {
                hit = -1;
                p->vx -= d;
                break;
            }
            D_801F76D0.vx = p->vx;
            D_801F76D0.vz = p->vz - d;
            if (tbl[func_80056B14(&D_801F76D0) >> 12]) {
                hit = -1;
                p->vz -= d;
                break;
            }
            D_801F76D0.vz = p->vz + d;
            if (tbl[func_80056B14(&D_801F76D0) >> 12]) {
                hit = -1;
                p->vz += d;
                break;
            }
        }
        tbl = D_80091E20;
        if (hit) {
            return;
        }
    } while (pass--);
    p->vx = (p->vx / 4096) * 4096 + 0x800;
    p->vz = (p->vz / 4096) * 4096 + 0x800;
}

typedef struct {
    u8 pad0[0x118];
    s16 unk118;
    u8 pad11A[0x46];
    s16 unk160;
} Unk8002A190;

void func_8002A190(Unk8002A190 *p, s16 n) {
    if (p->unk160 > 0x800) {
        p->unk118 += n * 25;
    }
}

typedef struct {
    u8 pad0[8];
    s16 type;
    u8 padA[0x56];
    s16 unk60;
    u8 pad62[0x42];
    SVECTOR unkA4;
    u8 padAC[0x6A];
    s16 unk116;
    s16 unk118;
    u8 pad11A[0x32];
    s16 unk14C;
    u16 unk14E;
    u16 unk150;
} Unk8002A1D0_Obj;

void func_8002A1D0(void) {
    Unk8002A1D0_Obj *o;
    Unk80092480 *d;
    s16 dir;

    o = (Unk8002A1D0_Obj *)D_800B604C->vals;
    d = &D_80092480[o->type];
    if (o->unk14C >= 9) {
        return;
    }
    if (o->unk150 & D_8009730A) {
        dir = -1;
    } else if (o->unk150 & D_80097306) {
        dir = 1;
    } else {
        return;
    }
    D_800B61EC = 2;
    func_8006772C();
    if (o->unk60 < 0 && func_80028AF8(&o->unkA4) < d->unk38 + 10) {
        o->unk118 = dir * 260;
        o->unk60 = -o->unk60;
        return;
    }
    if (o->unk116 >= 2) {
        if (o->unk14E & D_80097300) {
            o->unk118 = dir * 180;
            func_8002A190((Unk8002A190 *)o, dir);
            o->unk60 = 0;
        } else {
            o->unk118 = dir * 260;
            func_8002A190((Unk8002A190 *)o, dir);
            o->unk60 = 0;
        }
    }
}

typedef struct {
    u8 pad0[8];
    s16 unk8;
    u8 padA[6];
    VECTOR pos;
    SVECTOR rot;
    u8 pad28[0x28];
    VECTOR unk50;
    s16 unk60;
    s16 unk62;
    VECTOR unk64[4];
    SVECTOR vel;
    SVECTOR unkAC;
    u8 padB4[0x40];
    s32 unkF4[4];
    s32 unk104[4];
    u8 pad114[0x38];
    s16 unk14C;
} Unk8002A340;

typedef struct {
    SVECTOR v[4];
    u8 pad20[0x44];
} Unk8002A340_Stats;

extern s16 D_80091E54[];
extern s16 D_800B6304;
extern SVECTOR D_800B66C4;
extern SVECTOR D_800B5A74;

s16 func_8002A340(void) {
    Unk8002A340 *p = (Unk8002A340 *)D_800B604C->vals;
    Unk8002A340_Stats *c = (Unk8002A340_Stats *)&D_80092480[p->unk8];
    s16 gravity = 0x20;
    VECTOR unused[2];
    SVECTOR unused2;
    s16 i;
    s16 j;
    s16 a;
    s32 h;

    if (D_800B66DC == 12) {
        gravity = 0x40;
    }
    p->pos.vx = p->unk50.vx >> 5;
    p->pos.vy = p->unk50.vy >> 5;
    p->pos.vz = p->unk50.vz >> 5;
    func_80028310(&p->rot, &c->v[0], &p->pos, &p->unk64[0]);
    func_80028310(&p->rot, &c->v[1], &p->pos, &p->unk64[1]);
    func_80028310(&p->rot, &c->v[2], &p->pos, &p->unk64[2]);
    func_80028310(&p->rot, &c->v[3], &p->pos, &p->unk64[3]);
    p->unk14C++;
    i = 0;
    do {
        p->unk104[i] -= p->unkF4[i];
        p->unk64[i].vy = p->unk104[i] >> 5;
        if ((s16)func_80028BB8(&p->unk64[i])) {
            h = (s16)func_80028BF0(&p->unk64[i]) << 5;
        } else {
            h = p->unk50.vy;
        }
        if (h >= p->unk104[i]) {
            if (p->unk14C >= 9) {
                func_80068200(func_80074910(2) + 10, &p->pos);
            }
            p->unk14C = 0;
            p->unkF4[i] = (p->unk104[i] - h) >> 1;
            p->unk104[i] = h;
            if (p->unkF4[i] > -0x200) {
                p->unkF4[i] = 0;
            }
            D_800B6304 += 0x10;
            if (p->unkF4[i] < -0x800) {
                if (D_80091E54[D_800B66DC] != 0) {
                    p->unkF4[i] = 0;
                    p->unk104[i] = p->unk64[i].vy << 5;
                    func_80029F84(&p->pos);
                    p->unk50.vx = p->pos.vx << 5;
                    p->unk50.vz = p->pos.vz << 5;
                }
            }
            if (p->unkF4[i] < -0x400) {
                p->unkF4[i] = -0x400;
            }
        }
        p->unkF4[i] += gravity;
        p->unk64[i].vy = p->unk104[i] >> 5;
        i++;
    } while (i < 4);
    if (p->unk60 < 0x50) {
        p->unk62 = 0;
    }
    D_800B66C4.vx = (c->v[1].vz - c->v[0].vz) << 4;
    D_800B66C4.vy = 0;
    D_800B66C4.vz = (p->unk64[1].vy - p->unk64[0].vy) << 4;
    a = func_800284CC(&D_800B66C4, &D_800B5A74);
    if (a != -1) {
        p->unkAC.vx = (0x400 - a) & 0xFFF;
    }
    D_800B66C4.vz = (c->v[0].vx - c->v[2].vx) << 4;
    D_800B66C4.vy = 0;
    D_800B66C4.vx = (p->unk64[2].vy - p->unk64[1].vy) << 4;
    a = func_800284CC(&D_800B66C4, &D_800B5A74);
    if (a != -1) {
        p->unkAC.vz = (a + 0x800) & 0xFFF;
    }
    p->pos.vy = (p->unk64[0].vy + p->unk64[1].vy + p->unk64[2].vy + p->unk64[3].vy + 2) >> 2;
    p->unk50.vy = p->pos.vy << 5;
    h = (s16)func_80028BF0(&p->pos);
    if (p->pos.vy < h && h - p->pos.vy > 0x200) {
        if (D_80091E54[D_800B66DC] != 0) {
            func_80029F84(&p->pos);
            p->unk50.vx = p->pos.vx << 5;
            p->unk50.vz = p->pos.vz << 5;
        }
        j = 3;
        do {
            p->unk104[j] = (p->unk64[j].vy = p->pos.vy) << 5;
            p->unkF4[j] = 0;
        } while (j--);
    }
    p->unkAC.vy = p->rot.vy;
    return p->unk14C;
}

typedef struct {
    u8 pad0[0x60];
    s16 unk60;
    u8 pad62[0x42];
    SVECTOR unkA4;
    s16 unkAC;
    s16 padAE;
    s16 unkB0;
    u8 padB2[0x62];
    s16 unk114;
    u8 pad116[0x5E];
    s16 unk174;
    s16 unk176;
    s16 unk178;
    s16 unk17A;
} Unk8002A81C;

void func_8002A81C(void) {
    Unk8002A81C *p = (Unk8002A81C *)D_800B604C->vals;
    s32 h = func_80028AF8(&p->unkA4);

    p->unk174 += p->unk17A;
    p->unk176 += p->unk178;
    if (p->unk174 > 0x800) {
        p->unk174 = 0x800;
        p->unk17A = 0;
    }
    if (p->unk174 < -0x800) {
        p->unk174 = -0x800;
        p->unk17A = 0;
    }
    if (p->unk176 > 0x800) {
        p->unk176 = 0x800;
        p->unk178 = 0;
    }
    if (p->unk176 < -0x800) {
        p->unk176 = -0x800;
        p->unk178 = 0;
    }
    p->unk176 = func_8002881C(p->unk176, 0, 0x20);
    p->unk174 = func_8002881C(p->unk174, 0, 0x20);
    p->unkAC += p->unk176 >> 6;
    p->unkB0 += p->unk174 >> 6;
    if (p->unk178 < 0x200 && p->unk176 < 0) {
        p->unk178 += 0x10;
    }
    if (p->unk178 > -0x200 && p->unk176 > 0) {
        p->unk178 -= 0x10;
    }
    if (p->unk17A < 0x200 && p->unk174 < 0) {
        p->unk17A += 0x10;
    }
    if (p->unk17A > -0x200 && p->unk174 > 0) {
        p->unk17A -= 0x10;
    }
    if (p->unk17A > -0x200 && p->unk17A < 0x200) {
        p->unk17A -= p->unk114 * 3;
    }
    if (p->unk178 > -0x320 && p->unk178 < 0x200) {
        p->unk178 -= p->unk60 - h;
    }
}

typedef struct {
    SVECTOR *v[3];
    u8 padC[6];
    u16 unk12;
    void (*unk14)(void);
    u8 pad18[4];
} Unk8002AF48_Face;

typedef struct {
    SVECTOR *verts;
    u16 nverts;
    u16 pad6;
    Unk8002AF48_Face faces[1];
} Unk8002AF48_Level;

typedef struct {
    u8 pad0[0x11A];
    s16 unk11A[9];
    SVECTOR unk12C[4];
} Unk8002AA48;

void func_8002AA48(s16 idx) {
    Unk8002AA48 *p = (Unk8002AA48 *)D_800B604C->vals;
    SVECTOR rot;
    SVECTOR dirs[4] = { { -1, 0, 1 }, { -1, 0, -1 }, { 1, 0, -1 }, { 1, 0, 1 } };
    s16 dx = dirs[idx].vx;
    s16 dz = dirs[idx].vz;
    SVECTOR *v = ((Unk8002AF48_Level *)D_800B8730)->verts;
    s16 n = ((Unk8002AF48_Level *)D_800B8730)->nverts;

    if (p->unk11A[idx] < 2) {
        p->unk11A[idx]++;
        p->unk12C[idx].vx -= dx * 32;
        p->unk12C[idx].vz -= dz * 32;
        while (n--) {
            if (dx * v->vx > 0 && dz * v->vz > 0) {
                rot.vy = func_80074910(60) - 30;
                rot.vx = func_80074910(32) - 16;
                rot.vz = 0;
                func_8002CCB4(&rot, &D_801FA428);
                ApplyMatrix(&D_801FA428, v, &D_801F76D0);
                v->vx = D_801F76D0.vx;
                v->vz = D_801F76D0.vz;
                v->vy = D_801F76D0.vy;
            }
            v++;
        }
    }
}

void func_8002AC8C(void) {
}

void func_8002AC94(Unk8002AC94 *p, s16 on) {
    if (D_800B613C == 7) {
        return;
    }
    if (on != 0) {
        p->unk1FE -= D_800B56A2;
        if (p->unk1FE < 0) {
            p->unk1FE = 0x10;
            if (p->unk200 != 0) {
                D_800B5DE4 = 1;
                D_800B5DEC = 0;
                p->unk200 = 0;
            } else {
                D_800B5DE4 = 0;
                D_800B5DEC = 1;
                p->unk200 = 1;
            }
            return;
        }
    }
    D_800B5DE4 = 0;
    D_800B5DEC = 0;
}

typedef struct {
    s32 x0;
    s32 z0;
    s32 x1;
    s32 z1;
} Unk8002AD34;

extern u16 D_800B6024;
extern u16 D_800B64C4;
extern Unk8002AD34 D_801F7724[];
extern Unk8002AD34 D_8018C780[];

s16 func_8002AD34(s32 x, s32 z) {
    s16 i;

    if (D_800B5D0C == 5) {
        return 0;
    }
    i = D_800B6024;
    while (i--) {
        if (D_801F7724[i].x0 < x && x < D_801F7724[i].x1 && D_801F7724[i].z0 < z && z < D_801F7724[i].z1) {
            if (D_800B571A != 0) {
                func_8007633C(0x122, 0x28, i, 0x7D0, 0x7D0, D_800B56D4, D_800B56D4);
            }
            return 1;
        }
    }
    i = D_800B64C4;
    while (i--) {
        if (D_8018C780[i].x0 < x && x < D_8018C780[i].x1 && D_8018C780[i].z0 < z && z < D_8018C780[i].z1) {
            if (D_800B571A != 0) {
                func_8007633C(0x122, 0x28, i, 0x7D0, 0x7D0, D_800B56D4, D_800B56D4);
            }
            return 2;
        }
    }
    return 0;
}

s16 func_8002AF48(step)
    s16 step;
{
    Unk8002AF48_Face *f;
    SVECTOR *v;
    s16 n;
    s16 ret = 0;

    n = ((Unk8002AF48_Level *)D_800B8730)->nverts;
    v = ((Unk8002AF48_Level *)D_800B8730)->verts;
    while (n--) {
        v->vy = func_8002881C(v->vy, 0, step);
        if (v->vy > 0) {
            ret = -1;
        }
        v++;
    }
    for (f = ((Unk8002AF48_Level *)D_800B8730)->faces; f->unk14 != NULL; f++) {
        if (f->v[0]->vy == 0 && f->v[1]->vy == 0 && f->v[2]->vy == 0) {
            f->unk14 = func_800391CC;
        } else if ((f->unk12 & 0x3F) == 12) {
            f->unk14 = func_800391CC;
        } else if ((f->unk12 & 0x3F) == 13) {
            f->unk14 = func_800391CC;
        }
    }
    return ret;
}

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    u8 pad26[0x2A];
    VECTOR unk50;
    u8 pad60[0x44];
    s16 unkA4;
    s16 unkA6;
    s16 unkA8;
    u8 padAA[0xA8];
    s16 unk152;
    u8 pad154[0x1C];
    s16 unk170;
    u8 pad172[0x24];
    s16 unk196;
    u8 pad198[0x34];
    s16 unk1CC;
} Unk8002B08C;

void func_8002B08C(void) {
    Unk8002B08C *p = (Unk8002B08C *)D_800B604C->vals;
    VECTOR v;

    func_8002AC94((Unk8002AC94 *)p, (D_80097304[2] & D_800B6224[0]) || (D_80097304[0] & D_800B6224[0]));
    p->unk20 = 0;
    p->unk24 = 0;
    v.vx = p->pos.vx;
    v.vz = p->pos.vz;
    v.vy = func_80071B7C(p->pos.vy + 0x800, p->pos.vy, p->unk170);
    func_8002AC94((Unk8002AC94 *)p, (D_80097304[2] & D_800B6224[0]) || (D_80097304[0] & D_800B6224[0]));
    func_8006A7A4(&v);
    if (func_800210B8(D_800B8730, &p->pos, &p->unk20)) {
        func_800564EC(D_800B61F4, p);
    }
    if (D_800B66DC == 9 || D_800B66DC == 3) {
        p->unk152 = (D_800B62C4[((p->pos.vx >> 12) & 0x3F) + ((p->pos.vz >> 6) & 0x1FC0)].block->cells + (((p->pos.vx & 0xFFF) >> 8) + ((p->pos.vz & 0xFFF) >> 8) * 16))->unk8;
        if ((p->unk152 & 0xF000) == 0xF000) {
            p->unk50.vx += (p->unkA4 * p->unk170 * D_800B56A2) >> 12;
            p->unk50.vz += (p->unkA8 * p->unk170 * D_800B56A2) >> 12;
        }
    }
    p->pos.vx = p->unk50.vx >> 5;
    p->pos.vz = p->unk50.vz >> 5;
    p->unk170 = func_8002881C(p->unk170, 0, D_800B56A2 << 6);
    func_8002AF48(func_80071B7C(4, 2, p->unk170));
    p->unk196 = -1;
    p->unk1CC += D_800B56A2;
    if (p->unk1CC > 240 && D_800B61DC == 0) {
        if (D_800B61A4->unk2 == 0) {
            D_800B5F4C--;
        }
        func_80072A40(0x20);
        func_8003F57C();
        func_80072A40(0x20);
        func_800555EC();
        func_80068C70();
        func_8004E1E4();
        D_801F80B0[0]->func = func_80023310;
        func_80050DFC();
    }
}

typedef struct {
    u8 pad0[0x114];
    s16 unk114;
    s16 pad116;
    s16 unk118;
} Unk8002B3BC;

void func_8002B3BC(void) {
    u8 unused[1];
    Unk8002B3BC *p = (Unk8002B3BC *)D_800B659C;
    s16 v = p->unk118;

    if (abs(v) < 0x80) {
        p->unk118 = v + p->unk114;
    }
}

void func_8002B404(s16 y, s16 value) {
    TILE *t = D_800B63AC;
    TILE *p = t;

    if ((u8 *)t - D_800B6334 > 0xD7CFU) {
        return;
    }
    t->x0 = (value * 120) / 256 + 80;
    t->y0 = y - 1;
    t->w = 2;
    t->h = 14;
    t->r0 = 0xFF;
    t->g0 = 0xFF;
    t->b0 = 0xFF;
    SetTile(t);
    t++;
    AddPrim(D_800B62CC, p);
    t->x0 = 110;
    t->y0 = y;
    t->w = 60;
    t->h = 12;
    t->r0 = 0;
    t->g0 = 0xFF;
    t->b0 = 0;
    SetTile(t);
    AddPrim(D_800B62CC, t++);
    t->x0 = 80;
    t->y0 = y;
    t->w = 120;
    t->h = 12;
    t->r0 = 0xFF;
    t->g0 = 0;
    t->b0 = 0;
    SetTile(t);
    AddPrim(D_800B62CC, t++);
    D_800B63AC = t;
    func_8007633C(0xD6, y + 6, value, 0x400, 0x200, D_800B56D0, D_800B56D4);
}

typedef struct {
    u8 pad0[8];
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    VECTOR pos;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    u8 pad26[0x3A];
    s16 unk60;
    u8 pad62[0x42];
    s16 unkA4;
    s16 unkA6;
    s16 unkA8;
    s16 unkAA;
    s16 unkAC;
    s16 unkAE;
    u16 unkB0;
    u8 padB2[0x42];
    s32 unkF4;
    s32 unkF8;
    s32 unkFC;
    s32 unk100;
    u8 pad104[0x10];
    s16 unk114;
    s16 unk116;
    s16 unk118;
    u8 pad11A[0xA];
    s16 unk124;
    u8 pad126[0x26];
    s16 unk14C;
    s16 unk14E;
    s16 unk150;
    s16 unk152;
    u8 pad154[0x16];
    s16 unk16A;
    u8 pad16C[4];
    s16 unk170;
    u8 pad172[0x24];
    s16 unk196;
    u8 pad198[0x14];
    s16 unk1AC;
    s16 unk1AE;
    s16 unk1B0;
    u8 pad1B2[0x1A];
    s16 unk1CC;
    u8 pad1CE[0xE];
    s16 unk1DC;
    s16 unk1DE;
    u8 pad1E0[2];
    s16 unk1E2;
    u8 pad1E4[0x1E];
    s16 unk202;
} Unk8002B5A8;

typedef struct {
    u8 pad0[0x36];
    s16 unk36;
    u8 pad38[0x18];
    void (*unk50)(void);
    u8 pad54[0x10];
} Unk8002B5A8_Stats;

extern s16 D_800B5DC4;
extern s16 D_801F7524;
extern s16 D_801F7528;
extern s16 D_800B5A7C;
extern s16 D_800B5FB4;
extern s16 D_800B5EE4;
extern volatile s32 D_800B6224[];
extern u8 D_800B8730[];
void func_8005FFCC(void *p);
void func_800504A4(void);
void func_8005061C(void);
void func_8006D6A4(void);
void func_80065C2C(void);
void func_80054B08();
void func_8001F1DC();

s16 D_800B5780[4] = { 0xF0, 0x14 };
s16 D_800B5788[4] = { 0x109, 0xD2 };

void func_8002B5A8(void) {
    Unk8002B5A8 *p = (Unk8002B5A8 *)D_800B604C->vals;
    Unk8002B5A8_Stats *row = (Unk8002B5A8_Stats *)&D_80092480[p->unk8];
    s16 mode;
    s32 n;
    s16 ang;
    s16 i;
    s32 size;
    s32 rot;
    s32 t;

    if (p == (Unk8002B5A8 *)D_800B659C) {
        if (D_800B5D0C == 5) {
            mode = 1;
        } else {
            mode = D_800B5DC4;
        }
    } else {
        mode = 1;
    }
    if (mode == 3) {
        func_8002CFF8(D_800B5780, 0x27F, 4, 20, (p->unk114 - p->unk118) * 12);
        if (D_800B571A != 0) {
            func_8002B404(0xC4, D_801F7524);
            func_8002B404(0xD3, D_801F7528);
        }
    }
    if (D_800B622C == 0) {
        func_80067F3C();
    }
    if (D_800B5D0C != 5) {
        if (D_800B61AC != 0 || p->unk202 != 0) {
            p->unk202 = func_8002881C(p->unk202, 0, D_800B56A2);
            D_800B5788[1] = 200;
            t = p->unk124;
            if (t != 0) {
                rot = t << 7;
                size = func_80071B7C(0, 20, (t << 12) / 300);
            } else {
                rot = 0;
                size = 20;
            }
            n = abs(D_800B5F64 / 2) % 30;
            if (n >= 16) {
                n = 30 - n;
                rot += 0x800;
            }
            func_8002CFF8(D_800B5788, n + 0x1C0, 2, size, rot);
            size = size * 5000 >> 12;
            func_8002D190(D_800B5788, 0x261, 2, size, -D_800B5F64 * 50);
            func_8002D190(D_800B5788, 0x26F, 2, size, -D_800B5F64 * 48);
        }
        if (D_800B61AC != 0) {
            D_800B5A7C = 2;
            func_8007633C(D_800B5788[0] + 0x1C, D_800B5788[1], D_800B61AC, 0x400, 0x400, D_800B56D8, D_800B56E8);
            if ((D_800972FE & *(volatile s32 *)D_800B64FC) && p->unk124 == 0) {
                func_8004206C();
                ((Unk8002B5A8 *)D_800B659C)->unk116 = 1;
                ((Unk8002B5A8 *)D_800B659C)->unkF4 -= 0x200;
                ((Unk8002B5A8 *)D_800B659C)->unk100 -= 0x200;
                D_800B659C->unk60 = row->unk36 >> 12;
                p->unk124 = 300;
                p->unk202 = 300;
                func_800669C0((Unk800B659C *)p, D_801F76D0.vx);
                func_8006CD18(D_801F80B0[3], 0x20);
                func_8006CB7C(D_801F80B0[3], 0x20);
                func_80067630();
                D_800B61AC--;
            }
        }
    }
    if (D_800B61A4->unk14 != 0 && (D_800972FE & *(volatile s32 *)D_800B64FC) && p->unk14C < 8) {
        ((Unk8002B5A8 *)D_800B659C)->unk100 = ((Unk8002B5A8 *)D_800B659C)->unkF4 = -1300;
        ((Unk8002B5A8 *)D_800B659C)->unkFC = ((Unk8002B5A8 *)D_800B659C)->unkF8 = -1100;
        func_8006B2B4(&D_800B659C->pos, 0xF0, 0x32);
        func_8005FFCC(&D_800B659C->pos);
        D_800B5732 = 0x1000;
    }
    if (p->unk1E2 != -1) {
        p->unk1E2 = func_800452E0();
        p->unk118 = 0;
        p->unk114 = 0;
        p->unk22 = func_80028868(p->unk22, p->unk1E2, D_800B56A2 * 8);
        if (p->unk22 == p->unk1E2) {
            p->unk1E2 = -1;
        }
    }
    if (D_800B571A != 0) {
        if (D_800972FE & *(volatile s32 *)&D_800B6500) {
            func_800504A4();
        }
        if (D_80097302 & *(volatile s32 *)&D_800B6500) {
            func_8004E1E4();
            func_8005061C();
        }
    }
    func_8006D6A4();
    if (D_800B571A != 0) {
        func_8007633C(100, 180, p->pos.vx / 4096, 0x400, 0x200, D_800B56D0, D_800B56D8);
        func_8007633C(160, 180, p->pos.vz / 4096, 0x400, 0x200, D_800B56D0, D_800B56D8);
        func_8007633C(220, 180, D_800B5718, 0x400, 0x200, D_800B56D4, D_800B56D8);
    }
    if (p->unk124 != 0) {
        p->unk124 -= D_800B56A2;
        if (p->unk124 < 0) {
            p->unk124 = 0;
        }
    }
    p->unk1DC = func_8002881C(p->unk1DC, 0, 1);
    p->unk1DE = func_8002881C(p->unk1DE, 0, 1);
    p->unk1AC = p->unkA4;
    p->unk1AE = p->unkA6;
    p->unk1B0 = p->unkA8;
    D_800B5EE4 = func_8002AD34(p->pos.vx, p->pos.vz);
    p->unkC = (p->unk60 >> 5) * 16 + 0x200;
    ang = p->unkB0;
    p->unkB0 -= p->unk118 / 2;
    if (p->unk196 != 0) {
        p->pos.vy += D_80094174[p->unkB0 & 0x7FF] * 35 >> 10;
        func_8002AC94((Unk8002AC94 *)p, (D_80097304[2] & D_800B6224[0]) || (D_80097304[0] & D_800B6224[0]));
        if (func_800210B8(D_800B8730, &p->pos, &p->unkAC) && func_800564EC(D_800B61F4, p)) {
            func_80067394(&p->pos, 2);
        }
        func_80021AFC(p);
    } else if (func_800564EC(0, p)) {
        func_80067394(&p->pos, 2);
    }
    p->unkB0 = ang;
    ((Unk8002B5A8_Stats *)D_80092480)[p->unk8].unk50();
    p->unk152 = (D_800B62C4[((p->pos.vx >> 12) & 0x3F) + ((p->pos.vz >> 6) & 0x1FC0)].block->cells + (((p->pos.vx & 0xFFF) >> 8) + ((p->pos.vz & 0xFFF) >> 8) * 16))->unk8;
    if ((p->unk152 & 0xF000) == 0xF000 && abs(p->pos.vy - (s16)func_80028BF0(&p->pos)) < 0x40) {
        p->unk170 = 0x1000;
        p->pos.vy = (s16)func_80028BF0(&p->pos);
        p->unk1CC = 0;
        D_800B6374 = 43;
        D_800B622C = 0;
        func_80067630();
        D_800B604C->func = func_8002B08C;
        func_800220D0();
        return;
    }
    for (i = 0; i < D_800B56A2; i++) {
        if (mode == 0) {
            p->unk14E = D_800B6224[0];
            p->unk150 = *(volatile s32 *)D_800B64FC;
        } else {
            p->unk14E = D_800B6224[0];
            p->unk150 = *(volatile s32 *)D_800B64FC;
        }
        if (D_800B5D0C == 5) {
            p->unk14E = 0;
            p->unk150 = 0;
            func_800401F0();
            if (p->unk16A != 0 && D_800B5FB4 != 1 && func_80072374(func_80065C2C, 0x58) != NULL) {
                D_800B5FB4 = 1;
                D_800B6554 = 2;
            }
        }
        func_80054B08();
        func_8001F1DC(p);
        func_80026D44((Unk80026D44 *)p);
        func_800272DC((Unk800272DC *)p);
        func_8002A340();
        func_8002A81C();
        func_80027794((Unk80027794 *)p);
        func_80027744((Unk80027744 *)p);
    }
}

INCLUDE_SDATA("asm/dh3/nonmatchings/game_29F84", D_800B5790);

typedef struct {
    u8 data[6000];
} Unk8002BFF4_Buf;

void func_8002BFF4(Unk8002BFF4_Model *src, Unk8002BFF4_Model *dst) {
    Unk8002BFF4_Prim *p;
    s32 delta;
    s32 base;

    dst->unk4 = src->unk4;
    *(Unk8002BFF4_Buf *)dst = *(Unk8002BFF4_Buf *)src;
    p = dst->prims;
    base = dst->base;
    delta = (u8 *)dst - (u8 *)src;
    dst->base = base + delta;
    while (p->next != 0) {
        p->v[0] += delta;
        p->v[1] += delta;
        p->v[2] += delta;
        if (p->v[3] != -1) {
            p->v[3] += delta;
        }
        p++;
    }
}

typedef struct {
    u8 pad0[8];
    s16 unk8;
    u8 padA[6];
    VECTOR pos;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    u8 pad26[2];
    s32 unk28[4];
    s16 unk38;
    s16 unk3A;
    s16 unk3C;
    u8 pad3E[0x11A];
    s16 unk158;
    u8 pad15A[2];
    s16 unk15C;
    u8 pad15E[0xC];
    s16 unk16A;
    u8 pad16C[0x10];
    VECTOR unk17C;
    s16 unk18C;
    u8 pad18E[6];
    s16 unk194;
    u8 pad196[0x30];
    s16 unk1C6;
} Unk8002C118;

extern s16 D_800B60EC;
extern s16 D_800B5E7C;
extern s16 D_800B5E6C;
extern s16 D_800B5ECC;
extern Unk801984F4 D_801984F4[];
extern void *D_801FAB78[];
extern u8 D_800B8730[];
void func_8002BFF4();
void func_8006B48C(s16 id, s32 *box);

void func_8002C118(void) {
    Unk8002C118 *p = (Unk8002C118 *)D_800B604C->vals;
    Unk800B659C *pl;

    pl = (Unk800B659C *)D_801F80BC->vals;
    p->unk194 = D_800B604C->args[0];
    p->unk3C = 0;
    p->unk38 = 0;
    p->unk3A = 0;
    p->unk16A = 0;
    D_800B5E6C = 0x400;
    D_800B5E7C = 1;
    D_800B60EC = 0;
    D_800B5ECC = 0x3C;
    p->unk158 = 1;
    D_800B659C = pl;
    p->unk22 = D_801984F4[0].unk0;
    func_8003F57C();
    func_8006B48C(0x16, p->unk28);
    func_8002C234(2, p);
    p->unk15C = 0;
    p->unk1C6 = -1;
    p->unk17C.vx = p->pos.vx;
    p->unk17C.vy = p->pos.vy;
    p->unk17C.vz = p->pos.vz;
    p->unk18C = p->unk22;
    func_8002BFF4(D_801FAB78[p->unk8], (void *)D_800B8730);
    func_8002B5A8();
    D_800B604C->func = func_8002B5A8;
}

typedef struct {
    u8 pad0[8];
    s16 type;
    u8 padA[4];
    s16 unkE;
    VECTOR pos;
    SVECTOR rot;
    VECTOR size;
    u8 pad38[0x18];
    VECTOR unk50;
    s16 unk60;
    s16 unk62;
    VECTOR unk64[4];
    SVECTOR vel;
    SVECTOR unkAC;
    VECTOR unkB4[4];
    s32 unkF4[4];
    s32 unk104[4];
    s16 unk114;
    s16 unk116;
    s16 unk118;
    s16 unk11A[4];
    s16 unk122;
    s16 unk124;
    u8 pad126[6];
    SVECTOR unk12C[4];
    u8 pad14C[0x14];
    s16 unk160;
    u8 pad162[0x10];
    s16 unk172;
    s16 unk174;
    s16 unk176;
    s16 unk178;
    s16 unk17A;
    u8 pad17C[0x12];
    s16 unk18E;
    s16 unk190;
    s16 unk192;
    u8 pad194[0x16];
    s16 unk1AA;
    u8 pad1AC[0x30];
    s16 unk1DC;
    s16 unk1DE;
    s16 pad1E0;
    s16 unk1E2;
    u8 pad1E4[0x1A];
    s16 unk1FE;
    s16 pad200;
    s16 unk202;
} Unk8002C234;

typedef struct {
    SVECTOR v[4];
    u8 pad20[0x44];
} Unk8002C234_Stats;

typedef struct {
    s16 unk0;
    s16 unk2;
} Unk80091E70;

extern Unk80091E70 D_80091E70[];
extern s16 D_800B63BC;
extern s16 D_800B5734;
extern s16 D_800B5736;
extern s16 D_800B5738;
extern s16 D_800B573C;
extern s16 D_800B65BC;
void func_80027744();

void func_8002C234(s16 type, void *p) {
    Unk8002C234_Stats *c = (Unk8002C234_Stats *)&D_80092480[type];
    s16 i;
    s16 floor;
    s16 ang;

    if (p == D_800B659C) {
        D_800B63BC = 0;
        D_800B5734 = 0;
        D_800B5736 = 0;
        D_800B5738 = 450;
        D_800B573C = 0;
        D_800B65BC = 0;
        if (D_800B61A4->unk0 == 7) {
            D_800B61A4->unk0 = 6;
        }
    }
    floor = D_80091E70[type].unk0;
    ang = ((Unk8002C234 *)p)->rot.vy;
    ((Unk8002C234 *)p)->unk1DC = 0;
    ((Unk8002C234 *)p)->unk1DE = 0;
    ((Unk8002C234 *)p)->vel.vx = 0;
    ((Unk8002C234 *)p)->vel.vy = 0;
    ((Unk8002C234 *)p)->vel.vz = 0;
    ((Unk8002C234 *)p)->unk1AA = 0;
    ((Unk8002C234 *)p)->rot.vx = 0;
    ((Unk8002C234 *)p)->rot.vz = 0;
    ((Unk8002C234 *)p)->unkAC.vx = 0;
    ((Unk8002C234 *)p)->unkAC.vz = 0;
    ((Unk8002C234 *)p)->unk172 = 0;
    ((Unk8002C234 *)p)->unk1E2 = -1;
    ((Unk8002C234 *)p)->unk176 = 0;
    ((Unk8002C234 *)p)->unk174 = 0;
    ((Unk8002C234 *)p)->unk178 = 0;
    ((Unk8002C234 *)p)->unk17A = 0;
    ((Unk8002C234 *)p)->unk62 = 0;
    ((Unk8002C234 *)p)->unk116 = 0;
    ((Unk8002C234 *)p)->unk60 = 0;
    ((Unk8002C234 *)p)->unk118 = 0;
    ((Unk8002C234 *)p)->unk18E = 0;
    ((Unk8002C234 *)p)->unk114 = 0;
    ((Unk8002C234 *)p)->type = type;
    ((Unk8002C234 *)p)->unk122 = 0;
    ((Unk8002C234 *)p)->unk160 = 0;
    ((Unk8002C234 *)p)->unk190 = 0;
    ((Unk8002C234 *)p)->unk192 = 0;
    ((Unk8002C234 *)p)->unk1FE = 8;
    ((Unk8002C234 *)p)->unk124 = 0;
    ((Unk8002C234 *)p)->unkE = floor;
    ((Unk8002C234 *)p)->unkAC.vy = ang;
    ((Unk8002C234 *)p)->unk202 = 0;
    ((Unk8002C234 *)p)->pos.vx = ((Unk8002C234 *)p)->unk50.vx >> 5;
    ((Unk8002C234 *)p)->pos.vz = ((Unk8002C234 *)p)->unk50.vz >> 5;
    ((Unk8002C234 *)p)->unk50.vy = (s16)func_80028BF0(&((Unk8002C234 *)p)->pos) << 5;
    ((Unk8002C234 *)p)->pos.vy = ((Unk8002C234 *)p)->unk50.vy >> 5;
    c->v[0].vx = -((Unk8002C234 *)p)->size.vx >> 12;
    c->v[1].vx = -((Unk8002C234 *)p)->size.vx >> 12;
    c->v[2].vx = ((Unk8002C234 *)p)->size.vx >> 12;
    c->v[3].vx = ((Unk8002C234 *)p)->size.vx >> 12;
    c->v[0].vz = ((Unk8002C234 *)p)->size.vz >> 12;
    c->v[1].vz = -((Unk8002C234 *)p)->size.vz >> 12;
    c->v[2].vz = -((Unk8002C234 *)p)->size.vz >> 12;
    c->v[3].vz = ((Unk8002C234 *)p)->size.vz >> 12;
    PushMatrix();
    i = 0;
    do {
        func_80028310(&((Unk8002C234 *)p)->rot, &c->v[i], &((Unk8002C234 *)p)->pos, &((Unk8002C234 *)p)->unk64[i]);
        ((Unk8002C234 *)p)->unkB4[i].vx = ((Unk8002C234 *)p)->unk64[i].vx;
        ((Unk8002C234 *)p)->unkB4[i].vz = ((Unk8002C234 *)p)->unk64[i].vz;
        ((Unk8002C234 *)p)->unk64[i].vy = ((Unk8002C234 *)p)->unkB4[i].vy = (s16)func_80028BF0(&((Unk8002C234 *)p)->unk64[i]);
        ((Unk8002C234 *)p)->unkF4[i] = 0;
        ((Unk8002C234 *)p)->unk104[i] = ((Unk8002C234 *)p)->unk64[i].vy << 5;
        ((Unk8002C234 *)p)->unk12C[i].vx = D_80092480[((Unk8002C234 *)p)->type].pts[i].vx;
        ((Unk8002C234 *)p)->unk12C[i].vz = D_80092480[((Unk8002C234 *)p)->type].pts[i].vz;
        ((Unk8002C234 *)p)->unk11A[i] = 0;
        i++;
    } while (i < 4);
    PopMatrix();
    func_80027744(p);
}

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
    s16 unk20;
    s16 unk22;
    s16 unk24;
} Unk8002C58C;

void func_8002C58C(void) {
    Unk8002C58C *p = (Unk8002C58C *)D_800B604C->vals;

    p->unk20 = 0;
    p->unk24 = 0;
    func_8002AC94((Unk8002AC94 *)p, (D_80097304[2] & D_800B6224[0]) || (D_80097304[0] & D_800B6224[0]));
    if (func_800210B8(D_800B8730, &p->pos, &p->unk20)) {
        func_800564EC(D_800B61F4, p);
    }
    func_80021AFC(p);
}

void func_8002C640(void) {
    s16 *d = (s16 *)D_801F80B0[3]->vals;

    d[0xB0] = 0;
}
