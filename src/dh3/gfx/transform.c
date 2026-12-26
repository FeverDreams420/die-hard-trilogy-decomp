#include "common.h"
#include "packed_prim.h"
#include "psyq/libapi.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "task.h"
#include "dh3/game_types.h"
#include "dh3/game.h"
#include "dh3/engine/system.h"
#include "dh3/game_53BB8.h"
#include "dh3/gfx/flat_poly.h"
#include "dh3/gfx/matrix.h"
#include "dh3/gfx/transform.h"
#include "dh3/ui/text.h"

s32 SquareRoot0(s32 a);
extern s16 D_800B5D74;
extern SVECTOR D_800B6594;
extern SVECTOR D_800B5A74;
extern SVECTOR D_800B66BC;
extern VECTOR D_801981F4;
extern MATRIX D_801981D4;
extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);
extern VECTOR D_801F83D4;
extern void *D_800B63AC;
extern s16 D_800B647C;
extern s16 D_800B667C;
extern s16 D_800B625C;
extern s32 GetRCnt(s32 spec);

void func_80027A18(u8 *a, u8 *b, s16 t, u8 *out) {
    out[0] = func_80071B7C(a[0], b[0], t);
    out[1] = func_80071B7C(a[1], b[1], t);
}

void func_80027A88(VECTOR *a, VECTOR *b) {
    LINE_F2 *p = (LINE_F2 *)D_800B63AC;
    s16 dx = a->vx - D_801981F4.vx;
    s16 dz = a->vz - D_801981F4.vz;

    if (func_80028CEC(dx) > 0x3000 || func_80028CEC(dz) > 0x3000) {
        return;
    }
    PushMatrix();
    D_800B6574.vx = a->vx - D_801981F4.vx;
    D_800B6574.vy = a->vy - D_801981F4.vy;
    D_800B6574.vz = a->vz - D_801981F4.vz;
    ApplyMatrix(&D_801981D4, &D_800B6574, &D_801CA274);
    SetRotMatrix(&D_801981D4);
    func_80084978(&D_801981D4, &D_801CA274);
    SetTransMatrix(&D_801981D4);
    RotTransPers(&D_800B5A74, (s32 *)&p->x0, &D_800B5CFC, &D_800B642C);
    D_800B6594.vx = b->vx - a->vx;
    D_800B6594.vy = b->vy - a->vy;
    D_800B6594.vz = b->vz - a->vz;
    RotTransPers(&D_800B6594, (s32 *)&p->x1, &D_800B5CFC, &D_800B642C);
    PopMatrix();
    SetLineF2(p);
    p->r0 = 0xFF;
    p->g0 = 0xFF;
    p->b0 = 0xFF;
    AddPrim(D_800B62CC + 1, p++);
    D_800B63AC = p;
}

s32 func_80027C84(void) {
    return GetRCnt(0xF2000001) > 0x400;
}

typedef struct {
    SVECTOR *v[4];
} Unk8004D4A0;

void func_80027CAC(Unk8004D4A0 *f, SVECTOR *out) {
    if (f->v[3] != (SVECTOR *)-1) {
        out->vx = (f->v[0]->vx + f->v[1]->vx + f->v[2]->vx + f->v[3]->vx) >> 2;
        out->vy = (f->v[0]->vy + f->v[1]->vy + f->v[2]->vy + f->v[3]->vy) >> 2;
        out->vz = (f->v[0]->vz + f->v[1]->vz + f->v[2]->vz + f->v[3]->vz) >> 2;
    } else {
        out->vx = (f->v[0]->vx + f->v[1]->vx + f->v[2]->vx) / 3;
        out->vy = (f->v[0]->vy + f->v[1]->vy + f->v[2]->vy) / 3;
        out->vz = (f->v[0]->vz + f->v[1]->vz + f->v[2]->vz) / 3;
    }
}

void func_80027E5C(SVECTOR *v) {
    s16 x = v->vx;
    s16 y = v->vy;
    s16 z = v->vz;
    s32 len = SquareRoot0(x * x + y * y + z * z);

    if (len != 0) {
        v->vx = (x << 12) / len;
        v->vy = (y << 12) / len;
        v->vz = (z << 12) / len;
    } else {
        v->vx = 0;
        v->vy = 0x1000;
        v->vz = 0;
    }
}

void func_80027F94(s32 *src, u32 size) {
    u32 n = (size + 15) >> 4;
    s32 *dst = D_800B6464;

    while (n-- != 0) {
        *dst++ = *src++;
        *dst++ = *src++;
        *dst++ = *src++;
        *dst++ = *src++;
    }
    D_800B6464 = (s32 *)func_8002826C((s32)dst);
}

void func_80028028(MATRIX *m) {
    s16 n;
    s32 k;

    n = D_800B6694 + 1;
    if (D_800B5F34[n].unk0 == -1) {
        n = 0;
    }
    k = D_800B5F34[n].unk4;
    m->m[0][0] = (m->m[0][0] * D_80091DE4[k].vx) >> 12;
    m->m[0][1] = (m->m[0][1] * D_80091DE4[k].vx) >> 12;
    m->m[0][2] = (m->m[0][2] * D_80091DE4[k].vx) >> 12;
    m->m[1][0] = (m->m[1][0] * D_80091DE4[k].vy) >> 12;
    m->m[1][1] = (m->m[1][1] * D_80091DE4[k].vy) >> 12;
    m->m[1][2] = (m->m[1][2] * D_80091DE4[k].vy) >> 12;
    m->m[2][0] = (m->m[2][0] * D_80091DE4[k].vz) >> 12;
    m->m[2][1] = (m->m[2][1] * D_80091DE4[k].vz) >> 12;
    m->m[2][2] = (m->m[2][2] * D_80091DE4[k].vz) >> 12;
}

s32 func_80028220(s32 a, s32 b) {
    if (b < a) {
        return b;
    }
    return a;
}

s16 func_8002823C(s16 *v) {
    return 0xFFF - v[3] * 16;
}

s32 func_80028258(s32 base, s32 size) {
    return (base + size + 3) & ~3;
}

s32 func_8002826C(s32 size) {
    return (size + 3) & ~3;
}

void func_8002827C(SVECTOR *rot, SVECTOR *v, SVECTOR *base, SVECTOR *out) {
    VECTOR tmp;

    func_8002CCB4(rot, &D_801FA428);
    ApplyMatrix(&D_801FA428, v, &tmp);
    out->vx = base->vx + tmp.vx;
    out->vy = base->vy + tmp.vy;
    out->vz = base->vz + tmp.vz;
}

void func_80028310(SVECTOR *rot, SVECTOR *v, VECTOR *base, VECTOR *out) {
    VECTOR tmp;

    func_8002CCB4(rot, &D_801FA428);
    ApplyMatrix(&D_801FA428, v, &tmp);
    out->vx = base->vx + tmp.vx;
    out->vy = base->vy + tmp.vy;
    out->vz = base->vz + tmp.vz;
}

void func_800283A4(SVECTOR *rot, SVECTOR *v, VECTOR *base, VECTOR *out) {
    VECTOR tmp;

    func_8002C880(rot, &D_801FA428);
    ApplyMatrix(&D_801FA428, v, &tmp);
    out->vx = base->vx + tmp.vx;
    out->vy = base->vy + tmp.vy;
    out->vz = base->vz + tmp.vz;
}

void func_80028438(SVECTOR *rot, SVECTOR *v, SVECTOR *base, SVECTOR *out) {
    VECTOR tmp;

    func_8002CA84(rot, &D_801FA428);
    ApplyMatrix(&D_801FA428, v, &tmp);
    out->vx = base->vx + tmp.vx;
    out->vy = base->vy + tmp.vy;
    out->vz = base->vz + tmp.vz;
}

extern s16 D_8009AFF4[];

s16 func_800284CC(SVECTOR *a, SVECTOR *b) {
    s32 dx = a->vx - b->vx;
    s32 dz = a->vz - b->vz;
    s32 adx = func_80028CEC(dx);
    s32 adz = func_80028CEC(dz);
    s32 dist;
    s32 s;
    s32 c;
    s32 ang;

    dist = (SquareRoot0((adx * adx + adz * adz) >> 4) + 2) << 2;
    if (dist < 2) {
        return -1;
    }
    s = (adx << 10) / dist;
    c = (adz << 10) / dist;
    if (s >= 0x400) {
        s = 0x3FF;
    }
    if (c >= 0x400) {
        c = 0x3FF;
    }
    if (s >= 0x2D5) {
        ang = 0x400 - D_8009AFF4[c];
    } else {
        ang = D_8009AFF4[s];
    }
    if (dz < 0) {
        ang = 0x800 - ang;
    }
    if (dx < 0) {
        ang = 0x1000 - ang;
    }
    return 0x1000 - ang;
}

s32 func_80028648(VECTOR *a, VECTOR *b) {
    s32 dx = a->vx - b->vx;
    s32 dz = a->vz - b->vz;
    s32 adx = func_80028CEC(dx);
    s32 adz = func_80028CEC(dz);
    s32 dist;
    s32 s;
    s32 c;
    s32 ang;
    s32 t;
    s32 unused[2];

    if (adx > 0x8000 || adz > 0x8000) {
        adx >>= 8;
        adz >>= 8;
    }
    dist = (SquareRoot0((adx * adx + adz * adz) >> 4) + 2) << 2;
    if (dist < 2) {
        return 0;
    }
    s = (adx << 10) / dist;
    c = (adz << 10) / dist;
    if (c < 0) {
        c = 0;
    }
    if (s < 0) {
        s = 0;
    }
    if (s >= 0x2D5) {
        if (c >= 0x2D4) {
            t = D_8009AFF4[0x2D3];
        } else {
            t = D_8009AFF4[c];
        }
        ang = 0x400 - t;
    } else if (s >= 0x2D4) {
        ang = D_8009AFF4[0x2D3];
    } else {
        ang = D_8009AFF4[s];
    }
    if (dz < 0) {
        ang = 0x800 - ang;
    }
    if (dx < 0) {
        ang = 0x1000 - ang;
    }
    return (s16)(0x1000 - ang);
}

s32 func_8002881C(s32 value, s32 target, s32 step) {
    s32 d = value - target;

    if (d == 0) {
        return value;
    }
    if (d < 0) {
        if (-d < step) {
            return target;
        }
        return value + step;
    }
    if (d < step) {
        return target;
    }
    return value - step;
}

s32 func_80028868(s32 value, s32 target, s32 step) {
    s32 d = (value - target) << 20 >> 20;

    if (func_80028CEC(d) <= (s16)step) {
        return target & 0xFFF;
    }
    if (d < 0) {
        return (value + step) & 0xFFF;
    }
    return (value - step) & 0xFFF;
}

s32 func_800288E0(SVECTOR *a, SVECTOR *b) {
    s32 dx = (a->vx - b->vx) >> 4;
    s32 dy = (a->vy - b->vy) >> 4;
    s32 dz = (a->vz - b->vz) >> 4;

    return SquareRoot0(dx * dx + dy * dy + dz * dz) << 4;
}

s32 func_8002895C(VECTOR *a, VECTOR *b) {
    s32 dx = (a->vx - b->vx) / 16;
    s32 dy = (a->vy - b->vy) / 16;
    s32 dz = (a->vz - b->vz) / 16;

    if (func_80028CEC(dx) > 0x4000) {
        return 0xFFFF;
    }
    if (func_80028CEC(dz) > 0x4000) {
        return 0xFFFF;
    }
    return SquareRoot0(dx * dx + dy * dy + dz * dz) * 16;
}

s32 func_80028A48(VECTOR *a, VECTOR *b) {
    s32 dx = abs(a->vx - b->vx) / 16;
    s32 dz = abs(a->vz - b->vz) / 16;

    if (dx > 0x2000 || dz > 0x2000) {
        return (dx + dz) * 4;
    }
    return SquareRoot0(dx * dx + dz * dz) * 16;
}

s32 func_80028AF8(SVECTOR *v) {
    return SquareRoot0(v->vx * v->vx + v->vy * v->vy + v->vz * v->vz);
}

s32 func_80028B58(VECTOR *v) {
    return SquareRoot0(v->vx * v->vx + v->vy * v->vy + v->vz * v->vz);
}

s16 func_80028BB8(VECTOR *v) {
    return D_800B62C4[((v->vx >> 12) & 0x3F) + ((v->vz >> 6) & 0x1FC0)].unk6;
}

s32 func_80028BF0(void *p) {
    VECTOR *v = p;
    s32 px = v->vx;
    s32 pz = v->vz;
    s32 x = (px & 0xFFF) >> 8;
    s32 z = (pz & 0xFFF) >> 8;
    Unk800B62C4_Cell *c = &D_800B62C4[((px >> 12) & 0x3F) + ((pz >> 6) & 0x1FC0)].block->cells[x + z * 16];
    s16 a;
    s16 b;

    x = px & 0xFF;
    z = pz & 0xFF;
    a = ((0x100 - x) * c->h0 + x * c->h1) >> 8;
    b = ((0x100 - x) * c->h3 + x * c->h2) >> 8;
    return (s16)(((0x100 - z) * a + z * b) >> 8);
}

s32 func_80028CEC(s32 x) {
    if (x < 0) {
        x = -x;
    }
    return x;
}

s16 func_80028D04(SVECTOR *v) {
    Unk800B62C4_Cell *c = &D_800B62C4[((v->vx >> 12) & 0x3F) + ((v->vz >> 6) & 0x1FC0)].block->cells[(v->vx >> 8) + (v->vz >> 8) * 16];
    s16 m = c->h0;

    if (m < c->h1) {
        m = c->h1;
    }
    if (m < c->h2) {
        m = c->h2;
    }
    if (m < c->h3) {
        return c->h3;
    }
    return m;
}

s16 func_80028DC0(SVECTOR *v) {
    Unk800B62C4_Cell *c = &D_800B62C4[((v->vx >> 12) & 0x3F) + ((v->vz >> 6) & 0x1FC0)].block->cells[(v->vx >> 8) + (v->vz >> 8) * 16];
    s16 m = c->h0;

    if (c->h1 < m) {
        m = c->h1;
    }
    if (c->h2 < m) {
        m = c->h2;
    }
    if (c->h3 < m) {
        return c->h3;
    }
    return m;
}

s32 func_80028E80(VECTOR *p, VECTOR *a, VECTOR *b) {
    s32 dot;
    s32 len;

    dot = ((p->vz - b->vz) * (p->vz - a->vz) - (p->vx - b->vx) * (a->vx - p->vx) + 0x800) >> 12;
    len = ((p->vx - a->vx) * (p->vx - a->vx) + (p->vz - a->vz) * (p->vz - a->vz) + 0x800) >> 12;
    if (len + 0x800 < dot) {
        return -1;
    }
    if (dot < -0x800) {
        return -1;
    }
    return (dot << 12) / len;
}

s32 func_80028F4C(VECTOR *a, VECTOR *b, VECTOR *p) {
    s32 ax = a->vx;
    s32 az = a->vz;
    s32 bx = b->vx;
    s32 bz = b->vz;
    s32 dz = az - p->vz;
    s32 ux = bx - ax;
    s32 dx = ax - p->vx;
    s32 dist = func_80028CEC(dz * ux - dx * (bz - az)) >> 16;
    s32 vz = az - bz;
    s32 dot = (dz * vz - dx * ux + 0x800) >> 12;
    s32 vx = ax - bx;

    if (((vx * vx + vz * vz + 0x800) >> 12) + 0x800 < dot) {
        return -1;
    }
    if (dot < -0x800) {
        return -1;
    }
    return dist;
}

void func_80029060(s16 *a, s16 *b, s16 t, s16 *out) {
    out[0] = func_80071B7C(a[0], b[0], t);
    out[1] = func_80071B7C(a[1], b[1], t);
    out[2] = func_80071B7C(a[2], b[2], t);
}

void func_800290E4(VECTOR *a, VECTOR *b, s16 t, VECTOR *out) {
    out->vx = func_80071B7C(a->vx, b->vx, t);
    out->vy = func_80071B7C(a->vy, b->vy, t);
    out->vz = func_80071B7C(a->vz, b->vz, t);
}

typedef struct {
    VECTOR pos;
    u8 pad10[0x24];
    SVECTOR rot;
    u8 pad3C[0x138];
    SVECTOR drot;
    u8 pad17C[0x10];
    SVECTOR v;
} Unk80029168;

void func_80029168(Unk80029168 *obj) {
    obj->rot.vx += obj->drot.vx;
    obj->rot.vy += obj->drot.vy;
    obj->rot.vz += obj->drot.vz;
    func_80028310(&obj->rot, &obj->v, &obj->pos, &obj->pos);
}

void func_800291C4(SVECTOR *from, SVECTOR *to, SVECTOR *out) {
    out->vy = -func_800284CC(from, to);
    D_800B66BC.vz = func_800767E0(from, to);
    D_800B66BC.vx = to->vy - from->vy;
    out->vx = func_800284CC(&D_800B5A74, &D_800B66BC) - 0x800;
    out->vz = 0;
}

void func_8002924C(VECTOR *from, VECTOR *to, SVECTOR *rot) {
    rot->vy = -func_80028648(from, to);
    D_801F83D4.vx = to->vy - from->vy;
    D_801F83D4.vz = func_80028A48(from, to);
    rot->vx = func_80028648(&D_80091BA8, &D_801F83D4) - 0x800;
    rot->vz = 0;
}

extern u8 D_801F6C20[];

void func_800292D8(void) {
    s16 i, j, t;

    i = 7;
    do {
        j = 0x3F;
        do {
            t = j - 20;
            if (t < 0) {
                t = 0;
            }
            t += i;
            if (t > 7) {
                t = 7;
            }
            D_801F6C20[i * 256 + j] = t + 0xC;
        } while (j--);
    } while (i--);
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} Unk80029364;

extern RECT D_800B5590;
extern s16 D_80091798[];
extern s16 D_800917F0[];
extern s16 D_800B625C;
extern s16 D_800B647C;
extern s16 D_800B667C;
extern s16 D_800B5D74;
extern unsigned short D_801FADE0[16];
void func_80029A7C(unsigned short *src, s16 depth, u8 r, u8 g, u8 b, s32 unused);
void func_80029BB8(unsigned short *src);
int LoadImage(RECT *rect, u32 *p);
u16 LoadTPage(u32 *pix, int tp, int abr, int x, int y, int w, int h);

void func_80029364(void) {
    Unk80029364 *p = (Unk80029364 *)D_800B604C->vals;
    RECT rect = D_800B5590;
    s16 baseX = 0x2C0;
    s16 baseY = 0x100;
    s16 *pal;
    unsigned short *src;
    s16 x;
    s16 y;
    s32 py;
    s16 i;

    if (D_800B5D74 != 0) {
        pal = D_800917F0;
    } else {
        pal = D_80091798;
        D_800B625C = 0;
        D_800B667C = 0;
        D_800B647C = 0;
    }
    DrawSync(0);
    if (p->unk4 < func_80071BC8(D_800B5E4C, 5) >> 5) {
        i = 9;
        do {
            src = (unsigned short *)func_80028258((s32)func_80071BB0(D_800B5E4C, 5), p->unk4 << 5);
            func_80029BB8(src);
            x = 0;
            y = 0x20;
            rect.x = baseX + ((p->unk4 >> 4) & 0xF0);
            rect.y = baseY + (p->unk4 & 0xFF);
            LoadImage(&rect, (u32 *)D_801FADE0);
            do {
                if (pal[x] < 0) {
                    func_80029A7C(src, -pal[x], 0xFF, 0xFF, 0xFF, 0);
                } else {
                    func_80029A7C(src, pal[x], D_800B625C, D_800B667C, D_800B647C, 0);
                }
                rect.x = baseX + y + ((p->unk4 >> 4) & 0xF0);
                rect.y = baseY + (p->unk4 & 0xFF);
                LoadImage(&rect, (u32 *)D_801FADE0);
                x++;
                y += 0x20;
            } while (y < 0x120);
            p->unk4++;
        } while (i--);
    } else if (p->unk2 != 0) {
        p->unk2--;
        x = p->unk2 * 64 + 0x3C0;
        py = 0;
        if (x >= 0x400) {
            x -= 0x400;
            py = 0x100;
        }
        LoadTPage((u32 *)func_80028258((s32)func_80071BB0(D_800B5E4C, 0), p->unk2 << 15), 0, 0, x, py, 0x100, 0x100);
    } else {
        D_800B604C->func = D_800B604C->saved;
    }
}

void *func_80071BB0(void *data, s16 i);

void func_80029648(void) {
    u16 x = 0x3C0;
    u16 y = 0;
    u16 i;
    u16 j;
    s16 k;
    Unk8018CDD4 *t;
    u16 u;
    u16 v;

    t = D_8018CDD4;
    func_80071BB0(D_800B5E4C, 6);
    i = 0x2FF;
    do {
        u = (i & 7) << 5;
        v = ((i >> 3) & 7) << 5;
        D_8018CDD4[i].u0 = u;
        D_8018CDD4[i].v0 = v;
        D_8018CDD4[i].u1 = u + 31;
        D_8018CDD4[i].v1 = v;
        D_8018CDD4[i].u2 = u;
        D_8018CDD4[i].v2 = v + 31;
        D_8018CDD4[i].u3 = u + 31;
        D_8018CDD4[i].v3 = v + 31;
    } while (i--);

    for (k = 0; k < 12; k++) {
        for (j = 0; j < 64; j++) {
            t->clut = GetClut(t->cx << 4, t->cy | 0x100);
            t->tpage0 = GetTPage(0, 0, x, y);
            t->tpage2 = GetTPage(0, 2, x, y);
            t->tpage1 = GetTPage(0, 1, x, y);
            t->u1b = t->u1c = t->u1;
            t->v1b = t->v1c = t->v1;
            t++;
        }
        x += 0x40;
        if (x == 0x400) {
            x = 0;
            y = 0x100;
        }
    }
}

extern s16 D_800B6604;

void func_80029364(void);

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} Unk80029854;

void func_80029854(void) {
    s16 k;
    s32 data;
    Unk80029854 *vals;
    Unk8018CDD4 *t;
    u16 x;
    u16 n;
    u16 j;
    s16 off;
    s16 m;
    u16 *p;
    u16 v;
    s32 base;

    data = (s32)func_80071BB0(D_800B5E4C, 6);
    vals = (Unk80029854 *)D_800B604C->vals;
    n = 0;
    D_800B6604 = func_80071BC8(D_800B5E4C, 6) >> 7;
    func_80071BB0(D_800B5E4C, 0);
    x = 0x3C0;
    t = D_8018CDD4;
    for (k = 0; k < D_800B6604; k++) {
        base = 0x2C0;
        for (j = 0; j < 64; j++) {
            p = (u16 *)(n * 2 + data);
            off = ((*p >> 4) & 0xF0) + 0x20;
            t->cx = (base + off) / 16;
            t->cy = *p;
            v = *p;
            t->clut2 = GetClut(base + ((v >> 4) & 0xF0), (v & 0xFF) | 0x100);
            for (m = 0, off = 0x20; off < 0x120; off += 0x20) {
                v = *p;
                t->cluts[m++] = GetClut(base + off + ((v >> 4) & 0xF0), (v & 0xFF) | 0x100);
            }
            n++;
            t++;
        }
        x += 0x40;
        if (x == 0x400) {
            x = 0;
        }
    }
    vals->unk4 = 0;
    vals->unk2 = D_800B6604;
    D_800B604C->saved = D_800B604C->func;
    D_800B604C->func = func_80029364;
}

extern unsigned short D_801FADE0[16];

void DpqColor(CVECTOR *in, s32 p, CVECTOR *out);

void func_80029A7C(unsigned short *src, s16 depth, u8 r, u8 g, u8 b, s32 unused) {
    unsigned short *dst;
    unsigned short i;
    s32 semi;
    u16 stp;
    CVECTOR c;

    SetFarColor(r, g, b);
    dst = D_801FADE0;
    i = 0;
    semi = 0;
    do {
        stp = 0;
        if (*src == 0) {
            c.r = 0;
            c.g = 0;
            c.b = 0;
            src++;
        } else {
            if (semi) {
                stp = (i < 4) << 15;
            } else {
                stp = 0x8000;
            }
            c.r = (*src & 0x1F) << 3;
            c.g = ((*src >> 5) & 0x1F) << 3;
            c.b = ((*src >> 10) & 0x1F) << 3;
            src++;
            DpqColor(&c, depth, &c);
        }
        i++;
        *dst++ = stp | (((c.r >> 3) + ((c.g >> 3) << 5) + ((c.b >> 3) << 10)) & 0x7FFF);
    } while (i < 16);
}

void func_80029BB8(unsigned short *src) {
    unsigned short *dst = D_801FADE0;
    unsigned short i;
    int unused[2];

    for (i = 0; i < 16; i++) {
        if (*src == 0) {
            *dst = 0;
        } else {
            *dst = 0xFFFF;
        }
        dst++;
        src++;
    }
}

void func_80029C08(void) {
    POLY_FT4 *p;
    Unk8018CDD4 *t;
    s16 idx = 0x200;
    s16 y;
    s16 x;

    for (y = 0; y < 8; y++) {
        for (x = 0; x < 8; x++) {
            p = (POLY_FT4 *)D_800B5E0C;
            p->x0 = p->x2 = x * 17 + 16;
            p->x1 = p->x3 = x * 17 + 32;
            p->y0 = p->y1 = y * 17 + 16;
            p->y2 = p->y3 = y * 17 + 32;
            t = &D_8018CDD4[idx++];
            *(u32 *)&p->u0 = *(u32 *)&t->u0;
            *(u32 *)&p->u1 = *(u32 *)&t->u1;
            *(u16 *)&p->u2 = *(u16 *)&t->u2;
            *(u16 *)&p->u3 = *(u16 *)&t->u3;
            D_800B5E0C = (PackedFT4 *)(p + 1);
            AddPrim(D_800B62CC + 5, p);
        }
    }
}

void func_80029D54(void) {
    s16 *page = (s16 *)D_800B604C->vals;
    POLY_FT4 *p;
    Unk8018CDD4 *t;
    s16 idx;
    s32 k;
    s16 y;
    s16 x;

    *page = func_80028CEC(*page % 12);
    k = *page << 6;
    idx = k;
    for (y = 0; y < 8; y++) {
        for (x = 0; x < 8; x++) {
            p = (POLY_FT4 *)D_800B5E0C;
            p->x0 = p->x2 = x * 17 + 16;
            p->x1 = p->x3 = x * 17 + 32;
            p->y0 = p->y1 = y * 17 + 16;
            p->y2 = p->y3 = y * 17 + 32;
            t = &D_8018CDD4[idx++];
            *(u32 *)&p->u0 = *(u32 *)&t->u0;
            *(u32 *)&p->u1 = *(u32 *)&t->u1;
            *(u16 *)&p->u2 = *(u16 *)&t->u2;
            *(u16 *)&p->u3 = *(u16 *)&t->u3;
            D_800B5E0C = (PackedFT4 *)(p + 1);
            AddPrim(D_800B62CC + 5, p);
        }
    }
    if (D_800972FA & ((volatile s32 *)D_800B64FC)[1]) {
        (*page)++;
    }
    if (D_800972F8 & ((volatile s32 *)D_800B64FC)[1]) {
        (*page)--;
    }
    if (!(D_80097300 & ((volatile s32 *)D_800B6224)[1])) {
        func_800728A4();
    }
}
