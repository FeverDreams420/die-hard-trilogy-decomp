#include "common.h"
#include "psyq/libgpu.h"
#include "task.h"
#include "dh3/game_types.h"
#include "dh3/game.h"
#include "dh3/engine/sound.h"
#include "dh3/engine/system.h"
#include "dh3/game_4C828.h"
#include "dh3/game_53BB8.h"
#include "dh3/game_6E984.h"
#include "dh3/gfx/matrix.h"
#include "dh3/gfx/transform.h"
#include "dh3/level/level_setup.h"
#include "dh3/ui/results.h"
#include "dh3/ui/text.h"

void func_8001F86C(void);
s16 func_80074910(s32);
extern char *func_80077DC8(char *);
extern s16 func_800758C0(s32 x, s32 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);
void removeTasksByFlags(s16 mask);

void func_8006E984(void) {
    D_800B6454 = 0;
    D_800B5E84 = 0;
    D_800B62A4 = 0;
    removeTasksByFlags(0x20);
    func_800555EC();
    func_80068C70();
    func_8004E1E4();
    func_80050DFC();
    func_800221C8();
    func_8001F86C();
}

typedef struct {
    SVECTOR *v[4];
    u16 tex;
    u16 flags;
} Unk8006E9EC_Face;

typedef struct {
    Unk8006E9EC_Face *faces;
    s32 unk4;
    s32 unk8;
} Unk8006E9EC_Cell;

extern Unk800B62C4 *D_800B6474;
void func_8005E0E8(VECTOR *a, VECTOR *b, VECTOR *c, VECTOR *d, s32 col, SVECTOR *e, s32 f);

void func_8006E9EC(VECTOR *pos, SVECTOR *ofs) {
    Unk8006E9EC_Cell *cell;
    Unk8006E9EC_Face *f;
    VECTOR a;
    VECTOR b;
    VECTOR c;
    VECTOR d;
    s32 x = pos->vx >> 9;
    s32 z = pos->vz >> 9;
    s16 n;

    D_800B6474 = &D_800B62C4[(((u32)x >> 3) & 0x3F) + ((z & 0x3F8) << 3)];
    cell = &((Unk8006E9EC_Cell *)D_800B6474->block)[(z & 7) * 8 + (x & 7)];
    if (D_800B6474->pad7 == 0) {
        return;
    }
    f = cell->faces;
    if (f == NULL) {
        return;
    }
    n = 0;
    do {
        n++;
    } while (!(f++->flags & 0x80));
    if (n < 2) {
        return;
    }
    n = func_80074910(n);
    f = &cell->faces[n];
    a.vx = f->v[0]->vx + (pos->vx & ~0xFFF);
    a.vy = f->v[0]->vy + (pos->vy & ~0xFFF);
    a.vz = f->v[0]->vz + (pos->vz & ~0xFFF);
    b.vx = f->v[1]->vx + (pos->vx & ~0xFFF);
    b.vy = f->v[1]->vy + (pos->vy & ~0xFFF);
    b.vz = f->v[1]->vz + (pos->vz & ~0xFFF);
    c.vx = f->v[2]->vx + (pos->vx & ~0xFFF);
    c.vy = f->v[2]->vy + (pos->vy & ~0xFFF);
    c.vz = f->v[2]->vz + (pos->vz & ~0xFFF);
    d.vx = f->v[3]->vx + (pos->vx & ~0xFFF);
    d.vy = f->v[3]->vy + (pos->vy & ~0xFFF);
    d.vz = f->v[3]->vz + (pos->vz & ~0xFFF);
    func_8005E0E8(&a, &b, &c, &d, f->tex, ofs, -0x10);
}

void func_8006EC34(s16 shade) {
    TILE *t = D_800B63AC;
    POLY_FT3 *f;

    if (shade > 255) {
        shade = 255;
    }
    if (shade < 0) {
        shade = 0;
    }
    t->x0 = 0;
    t->y0 = 0;
    t->w = 320;
    t->h = D_800B645C;
    SetTile(t);
    SetSemiTrans(t, 1);
    SetShadeTex(t, 0);
    t->r0 = shade;
    t->g0 = shade;
    t->b0 = shade;
    AddPrim(D_800B62CC + 4, t++);
    f = (POLY_FT3 *)t;
    SetPolyFT3(f);
    f->y0 = 0;
    f->y1 = 0;
    f->y2 = 0;
    f->tpage = D_8018CDD4[0].tpage1;
    AddPrim(D_800B62CC + 4, f);
    D_800B63AC = f + 1;
}

typedef struct {
    u8 pad0[0xF8];
    s16 unkF8;
} Unk8006ED28;

void func_8006EC34(s16);

void func_8006ED28(void) {
    Unk8006ED28 *obj = (Unk8006ED28 *)D_800B604C->vals;

    D_800B5DD4 = 0;
    func_8006EC34(obj->unkF8);
    obj->unkF8 -= 8;
    if (obj->unkF8 < 0) {
        func_800728A4();
    }
}

typedef struct {
    SVECTOR lo[10];
    SVECTOR hi[10];
    u8 unkA0[10];
    u8 unkAA[10];
    s16 unkB4[10];
    s16 unkC8[10];
    s16 unkDC[10];
    s16 unkF0;
    s16 unkF2;
    s16 unkF4;
    s16 unkF6;
    s16 unkF8;
    s16 unkFA;
    s16 unkFC;
} Unk8006ED8C;

extern s16 D_80094174[];
extern s32 D_800B61CC;
void func_8006E9EC(VECTOR *pos, SVECTOR *ofs);

void func_8006ED8C(void) {
    Unk8006ED8C *p = (Unk8006ED8C *)D_800B604C->vals;
    s16 flag = D_800B66DC == 12;
    POLY_GT4 *prim = D_800B63AC;
    SVECTOR rot;
    SVECTOR vec;
    s16 i;
    s16 y;
    s16 d;
    s16 k;
    s16 r;

    D_800B5D54.vx = 0;
    D_800B5D54.vy = 0x20;
    D_800B5D54.vz = -0x40;
    vec.vx = 0;
    vec.vy = 0;
    vec.vz = p->unkF0 - 2000;
    if (p->unkF6 == 0) {
        if (p->unkF0 > 2000) {
            D_800B5DD4 = p->unkF0 - 2000;
        } else {
            D_800B5DD4 = 0;
        }
        rot.vy = -D_800B6126;
        rot.vx = D_800B6124.vx;
        rot.vz = D_800B6124.vz;
        transformPoint(&rot, &D_800B5D54, &D_800B5A74, &D_800B5D54);
        if (vec.vz > 0 && vec.vz < 0x2000 && D_800B5D74 == 0) {
            k = 2;
            do {
                r = func_80074910(5) + 5;
                rot.vx = 0;
                rot.vz = 0;
                rot.vy = r * 160 - D_800B6126 - 800;
                rotMatrixXYZ(&rot, &D_801FA428);
                ApplyMatrix(&D_801FA428, &vec, &D_801CA274);
                D_801F76D0.vx = D_801981F4.vx + D_801CA274.vx;
                D_801F76D0.vy = D_801981F4.vy + D_801CA274.vy;
                D_801F76D0.vz = D_801981F4.vz + D_801CA274.vz;
                func_8006E9EC(&D_801F76D0, &D_800B5D54);
            } while (k--);
        }
    }
    i = 9;
    do {
        p->unkA0[i] = func_80074910(0xFF);
        p->unkFA += p->unkFC;
        y = D_80094174[p->unkFA & 0xFFF] >> 6;
        rot.vx = 0;
        rot.vz = 0;
        rot.vy = y + (-D_800B6126 + p->unkB4[i]);
        rotMatrixXYZ(&rot, &D_801FA428);
        vec.vz = p->unkF0 + 0x1000;
        ApplyMatrix(&D_801FA428, &vec, &D_801CA274);
        (i + p->hi)->vx = D_801CA274.vx;
        (i + p->hi)->vy = D_801CA274.vy;
        (i + p->hi)->vz = D_801CA274.vz;
        p->lo[i].vx = D_801CA274.vx;
        p->lo[i].vy = D_801CA274.vy;
        p->lo[i].vz = D_801CA274.vz;
        D_801CA274.vx += D_801981F4.vx;
        D_801CA274.vz += D_801981F4.vz;
        if (D_800B66DC == 12) {
            y = -0x100 - D_801981F4.vy;
        } else {
            y = func_80028BF0(&D_801CA274) - D_801981F4.vy;
        }
        p->lo[i].vy = stepTowards(p->lo[i].vy, y, D_800B56A2 << 6);
        if (p->lo[i].vy > p->hi[i].vy) {
            p->lo[i].vy = 0;
        }
        if (p->unkF2 != 0) {
            p->unkC8[i] += p->unkDC[i];
            p->hi[i].vy = ((D_80094174[p->unkC8[i] & 0xFFF] + 0x1000) >> 3) + p->unkF2;
        } else {
            p->hi[i].vy = 0x20;
        }
    } while (i--);
    if ((u32)((u8 *)D_800B63AC - D_800B6334) <= 0xD5F7) {
        func_80084978(&D_801FA428, &D_80091BA8);
        SetRotMatrix(&D_801981D4);
        SetTransMatrix(&D_801FA428);
        D_800B61CC = RotTransPers(&p->hi[i], (s32 *)&D_800B6594, &D_800B5CFC, &D_800B642C) >> 3;
        i = 8;
        do {
            RotTransPers4(&p->hi[i], &p->hi[i + 1], &p->lo[i], &p->lo[i + 1], (s32 *)&prim->x0, (s32 *)&prim->x1, (s32 *)&prim->x2, (s32 *)&prim->x3, &D_800B5CFC, &D_800B642C);
            if ((D_800B642C & ~0x1FFF) || D_800B61CC <= 0) {
                continue;
            }
            if (prim->y0 < -0x80) {
                prim->y0 = -0x80;
            }
            if (prim->y1 < -0x80) {
                prim->y1 = -0x80;
            }
            if (prim->y3 > 320) {
                prim->y3 = 320;
            }
            if (prim->y2 > 320) {
                prim->y2 = 320;
            }
            SetPolyGT4(prim);
            switch (p->unkF6) {
            case 0:
                prim->r0 = 0;
                prim->g0 = 0;
                prim->b0 = 0;
                prim->r1 = 0;
                prim->g1 = 0;
                prim->b1 = 0;
                if (flag) {
                    prim->r2 = 0;
                    prim->g2 = 0x3C;
                    prim->b2 = p->unkA0[i];
                    prim->r3 = 0;
                    prim->g3 = 0x3C;
                    prim->b3 = p->unkA0[i + 1];
                } else {
                    prim->r2 = 0x82;
                    prim->g2 = 0x82;
                    prim->b2 = 0x82;
                    prim->r3 = 0x82;
                    prim->g3 = 0x82;
                    prim->b3 = 0x82;
                }
                break;
            case 1:
                prim->r0 = 0;
                prim->g0 = 0;
                prim->b0 = 0;
                prim->r1 = 0;
                prim->g1 = 0;
                prim->b1 = 0;
                if (flag) {
                    prim->r2 = 0;
                    prim->g2 = 0;
                    prim->b2 = 0x78;
                    prim->r3 = 0;
                    prim->g3 = 0;
                    prim->b3 = 0x78;
                } else {
                    prim->r2 = 0x78;
                    prim->g2 = 0x78;
                    prim->b2 = 0x78;
                    prim->r3 = 0x78;
                    prim->g3 = 0x78;
                    prim->b3 = 0x78;
                }
                break;
            case 2:
                if (flag) {
                    prim->r0 = 0x10;
                    prim->g0 = 0x10;
                    prim->b0 = 0x28;
                    prim->r1 = 0x10;
                    prim->g1 = 0x10;
                    prim->b1 = 0x28;
                    prim->r2 = 0x20;
                    prim->g2 = (p->unkA0[i] >> 1) + 0x20;
                    prim->b2 = 0x40;
                    prim->r3 = 0x20;
                    prim->g3 = (p->unkA0[i + 1] >> 1) + 0x20;
                    prim->b3 = 0x40;
                } else {
                    prim->r0 = 0x20;
                    prim->g0 = 0x20;
                    prim->b0 = 0x20;
                    prim->r1 = 0x20;
                    prim->g1 = 0x20;
                    prim->b1 = 0x20;
                    prim->r2 = 0x78;
                    prim->g2 = 0x78;
                    prim->b2 = 0x78;
                    prim->r3 = 0x78;
                    prim->g3 = 0x78;
                    prim->b3 = 0x78;
                }
                break;
            case 3:
                if (flag) {
                    prim->r0 = 0;
                    prim->g0 = 0x1E;
                    prim->b0 = (p->unkA0[i] >> 1) + 0x20;
                    prim->r1 = 0;
                    prim->g1 = 0x1E;
                    prim->b1 = (p->unkA0[i + 1] >> 1) + 0x20;
                    prim->r2 = 0;
                    prim->g2 = 0;
                    prim->b2 = (p->unkA0[i] >> 1) + 0x32;
                    prim->r3 = 0;
                    prim->g3 = 0;
                    prim->b3 = (p->unkA0[i + 1] >> 1) + 0x32;
                } else {
                    prim->r0 = 0x78;
                    prim->g0 = 0x78;
                    prim->b0 = 0x78;
                    prim->r1 = 0x78;
                    prim->g1 = 0x78;
                    prim->b1 = 0x78;
                    prim->r2 = 0xFF;
                    prim->g2 = 0xFF;
                    prim->b2 = 0xFF;
                    prim->r3 = 0xFF;
                    prim->g3 = 0xFF;
                    prim->b3 = 0xFF;
                }
                break;
            }
            if (flag) {
                if (p->unkF6 != 3) {
                    SetSemiTrans(prim, 1);
                }
                *(u32 *)&prim->u0 = *(u32 *)&D_8018CDD4[577].u0;
                *(u32 *)&prim->u1 = *(u32 *)&D_8018CDD4[577].u1c;
                *(u16 *)&prim->u2 = *(u16 *)&D_8018CDD4[577].u2;
                *(u16 *)&prim->u3 = *(u16 *)&D_8018CDD4[577].u3;
            } else {
                SetSemiTrans(prim, 1);
                *(u32 *)&prim->u0 = *(u32 *)&D_8018CDD4[611].u0;
                *(u32 *)&prim->u1 = *(u32 *)&D_8018CDD4[611].u1c;
                *(u16 *)&prim->u2 = *(u16 *)&D_8018CDD4[611].u2;
                *(u16 *)&prim->u3 = *(u16 *)&D_8018CDD4[611].u3;
            }
            prim->code &= 0xFE;
            AddPrim(D_800B62CC + D_800B61CC, prim++);
        } while (i--);
        D_800B63AC = prim;
    }
    d = 0x3100 - p->unkF0;
    if (d > 0) {
        if (d > 0x3000) {
            d = 0x3000;
        }
        D_800B5732 = d * 0x3FFF / 0x3000;
    }
    p->unkF0 -= D_800B56A2 * 100;
    p->unkF2 = stepTowards(p->unkF2, p->unkF4, D_800B56A2 * 24);
    if (p->unkF6 == 0) {
        if (p->unkF0 < 0x100) {
            func_8006E984();
            func_8006EC34(0xFF);
            p->unkF8 = 0xFF;
            D_800B604C->func = func_8006ED28;
        } else if (p->unkF0 < 0x8E8) {
            func_8006EC34(0xFF - (p->unkF0 - 0x100) * 255 / 0x7E8);
        }
    } else if (p->unkF0 < 0x800) {
        D_800B5732 = 0;
        func_800728A4();
    }
}

typedef struct {
    u8 pad0[0xAA];
    u8 unkAA[10];
    s16 unkB4[10];
    s16 unkC8[10];
    s16 unkDC[10];
    s16 unkF0;
    s16 unkF2;
    s16 unkF4;
    s16 unkF6;
    s16 unkF8;
    s16 unkFA;
    s16 unkFC;
} Unk8006F7DC;

void func_8006ED8C(void);

s16 func_8006F7DC(s32 a, s32 b, s32 c) {
    struct Task *t = func_80072374(func_8006ED8C, 0xFE);
    Unk8006F7DC *p;
    s16 i;
    s16 r;
    s16 v;

    if (t == NULL) {
        return 0;
    }
    t->flags = 3;
    p = (Unk8006F7DC *)t->vals;
    p->unkF0 = b;
    p->unkF2 = 0;
    p->unkF4 = a;
    p->unkF6 = c;
    p->unkFA = func_80074910(0x1000);
    p->unkFC = func_80074910(0x10) - 8;
    i = 9;
    do {
        p->unkAA[i] = func_80074910(0x10);
        p->unkB4[i] = i * 160 - 800;
        r = func_80074910(0x50);
        v = p->unkB4[i] - 40;
        r += v;
        p->unkB4[i] = r;
        p->unkC8[i] = func_80074910(0x1000);
        p->unkDC[i] = func_80074910(0x200) + 100;
    } while (i--);
    return -1;
}

extern s16 D_800B6304;

void func_8006F8FC(char *text) {
    if (D_800B571A != 0) {
        func_800758C0(160, D_800B6304, text, 0x400, 0x200, D_800B56D0, D_800B56D8);
        D_800B6304 += 20;
    }
}

void func_8006F970(s32 value) {
    if (D_800B571A != 0) {
        func_8007633C(160, D_800B6304, value, 0x400, 0x200, D_800B56D0, D_800B56D8);
        D_800B6304 += 20;
    }
}

void func_8006F9E4(void) {
}

extern s16 D_800B5F44;

void func_8006F9EC(void) {
    D_800B5F44 = 270;
}

extern char D_80091A48[];
extern char D_80091A70[];
extern u8 D_800B56E0[];

void func_8006FA00(void) {
    if (--D_800B5F44 < 0) {
        func_800231A8();
        D_800B5F44 = func_80074910(90) + 60;
    }
    if (D_800B5F64 & 0x100) {
        D_800B5A7C = 0;
        func_800758C0(0xA0, 0x78, func_80077DC8(D_80091A48), 0x600, 0x5E8, D_800B56E0, D_800B56E4);
    } else {
        D_800B5A7C = 0;
        func_800758C0(0xA0, 0x5A, func_80077DC8(D_80091A3C), 0x400, 0x200, D_800B56E4, D_800B56E0);
        D_800B5A7C = 0;
        func_800758C0(0xA0, 0x78, func_80077DC8(D_80091A5C), 0x600, 0x5E8, D_800B56E0, D_800B56E4);
    }
    D_800B6224[0] |= D_8009730A;
    if (D_800B5F64 & 0x10) {
        func_800758C0(0xA0, 0xD3, func_80077DC8(D_80091A70), 0x400, 0x200, D_800B56D8, D_800B56D0);
    }
}
