#include "common.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "task.h"
#include "dh2/dh2.h"
#include "dh2/map.h"
#include "dh2/psyq.h"
#include "dh2/texture.h"
#include "dh2/unk_801F7548.h"
#include "dh2/vec.h"
#include "dh2/game_types.h"
#include "dh2/game.h"
#include "dh2/engine/system.h"
#include "dh2/game_3DE84.h"
#include "dh2/gfx/matrix.h"
#include "dh2/gfx/transform.h"
#include "dh2/ui/menu.h"
#include "dh2/ui/text.h"

void func_800247D0(SVECTOR *rot, SVECTOR *v, SVECTOR *base, SVECTOR *out) {
    VECTOR tmp;

    func_8002702C(rot, &D_801F9644);
    ApplyMatrix(&D_801F9644, v, &tmp);
    out->vx = base->vx + tmp.vx;
    out->vy = base->vy + tmp.vy;
    out->vz = base->vz + tmp.vz;
}

u8 func_80024864(v)
SVECTOR *v;
{
    SetRotMatrix(&D_80169F78);
    SetTransMatrix(&D_80169F78);
    RotTrans(v, &D_801F6C7C, &D_800B7198);
    if (D_801F6C7C.vz < 0x100) {
        return 1;
    }
    if (D_801F6C7C.vz > 0x3000) {
        return 3;
    }
    if (D_801F6C7C.vz < func_80025B40(D_801F6C7C.vx)) {
        return 2;
    }
    return 6;
}

void func_80024914(SVECTOR *a, SVECTOR *b, SVECTOR *c, SVECTOR *out) {
    s32 ax, ay, az;
    s32 cx, cy, cz;
    s32 nx, ny, nz;
    s32 len;

    ax = (a->vx - b->vx) >> 2;
    ay = (a->vy - b->vy) >> 2;
    az = (a->vz - b->vz) >> 2;
    cx = (c->vx - b->vx) >> 2;
    cy = (c->vy - b->vy) >> 2;
    cz = (c->vz - b->vz) >> 2;
    nx = ay * cz - az * cy;
    ny = az * cx - ax * cz;
    nz = ax * cy - ay * cx;
    len = nx * nx + ny * ny + nz * nz;
    if (len > 0) {
        len = SquareRoot0(len);
    } else {
        len = 0;
    }
    if (len != 0) {
        out->vx = (nx << 12) / len;
        out->vy = (ny << 12) / len;
        out->vz = (nz << 12) / len;
    } else {
        out->vx = 0x1000;
        out->vy = 0;
        out->vz = 0;
    }
}

void func_80024AF8(s32 *src, u32 size) {
    u32 n = (size + 15) >> 4;
    s32 *dst = D_800B71F0;

    while (n-- != 0) {
        *dst++ = *src++;
        *dst++ = *src++;
        *dst++ = *src++;
        *dst++ = *src++;
    }
    D_800B71F0 = (s32 *)func_80024F60((s32)dst);
}

void func_80024B8C(Unk8002A35C *from, Unk8002A35C *to, Unk8002A35C *out) {
    Unk8002A35C d;

    out->y = -func_80025254(from, to);
    d.z = func_80077398(from, to);
    d.x = to->y - from->y;
    out->x = func_80025254(&D_800B67D0, &d) - 0x800;
    out->z = 0;
}

extern VECTOR D_801F7848;

void func_80024C0C(VECTOR *from, VECTOR *to, SVECTOR *rot) {
    rot->vy = -func_800253D0(from, to);
    D_801F7848.vx = to->vy - from->vy;
    D_801F7848.vz = func_800257F4(from, to);
    rot->vx = func_800253D0(&D_80093A3C, &D_801F7848) - 0x800;
    rot->vz = 0;
}

extern VECTOR D_8009351C[];

void func_80024C98(MATRIX *m) {
    s32 k = 0;

    m->m[0][0] = (m->m[0][0] * D_8009351C[k].vx) >> 12;
    m->m[0][1] = (m->m[0][1] * D_8009351C[k].vx) >> 12;
    m->m[0][2] = (m->m[0][2] * D_8009351C[k].vx) >> 12;
    m->m[1][0] = (m->m[1][0] * D_8009351C[k].vy) >> 12;
    m->m[1][1] = (m->m[1][1] * D_8009351C[k].vy) >> 12;
    m->m[1][2] = (m->m[1][2] * D_8009351C[k].vy) >> 12;
    m->m[2][0] = (m->m[2][0] * D_8009351C[k].vz) >> 12;
    m->m[2][1] = (m->m[2][1] * D_8009351C[k].vz) >> 12;
    m->m[2][2] = (m->m[2][2] * D_8009351C[k].vz) >> 12;
}

void func_80024DE4(MATRIX *m, s16 scale) {
    m->m[2][0] = (m->m[2][0] * scale) >> 12;
    m->m[2][1] = (m->m[2][1] * scale) >> 12;
    m->m[2][2] = (m->m[2][2] * scale) >> 12;
}

typedef struct {
    s16 x, y, z;
    s16 rx, ry, rz;
} Unk80024E40;

void func_80024E40(Unk80024E40 *p) {
    p->x = p->x * 2;
    p->y = p->y * 2;
    p->z = p->z * 2;
    p->rx = p->rx * 381 >> 9;
    p->ry = p->ry * 381 >> 9;
    p->rz = p->rz * 381 >> 9;
}

void func_80024EBC(s16 *p) {
    p[3] = (p[3] * 0x800) >> 12;
    p[4] = (p[4] * 0x800) >> 12;
    p[5] = (p[5] * 0x800) >> 12;
    p[0] = (p[0] * 0x800) >> 12;
    p[1] = (p[1] * 0x800) >> 12;
    p[2] = (p[2] * 0x800) >> 12;
}

s32 func_80024F08(s32 a, s32 b, s32 t) {
    s32 d = (b - a) << 20 >> 20;

    return a + (t * d >> 12);
}

s32 func_80024F30(s32 a, s32 b) {
    if (b < a) {
        return b;
    }
    return a;
}

s32 func_80024F4C(s32 base, s32 size) {
    return (base + size + 3) & ~3;
}

s32 func_80024F60(s32 size) {
    return (size + 3) & ~3;
}

void func_80024F70(SVECTOR *rot, SVECTOR *v, SVECTOR *base, SVECTOR *out) {
    VECTOR tmp;

    func_80027898(rot, &D_801F9644);
    ApplyMatrix(&D_801F9644, v, &tmp);
    out->vx = base->vx + tmp.vx;
    out->vy = base->vy + tmp.vy;
    out->vz = base->vz + tmp.vz;
}

void func_80025004(SVECTOR *rot, SVECTOR *v, SVECTOR *base, SVECTOR *out) {
    VECTOR tmp;

    func_80026E04(rot, &D_801F9644);
    ApplyMatrix(&D_801F9644, v, &tmp);
    out->vx = base->vx + tmp.vx;
    out->vy = base->vy + tmp.vy;
    out->vz = base->vz + tmp.vz;
}

void func_80025098(SVECTOR *rot, SVECTOR *v, VECTOR *base, VECTOR *out) {
    VECTOR tmp;

    func_80027898(rot, &D_801F9644);
    ApplyMatrix(&D_801F9644, v, &tmp);
    out->vx = base->vx + tmp.vx;
    out->vy = base->vy + tmp.vy;
    out->vz = base->vz + tmp.vz;
}

void func_8002512C(SVECTOR *rot, SVECTOR *v, VECTOR *base, VECTOR *out) {
    VECTOR tmp;

    func_8002702C(rot, &D_801F9644);
    ApplyMatrix(&D_801F9644, v, &tmp);
    out->vx = base->vx + tmp.vx;
    out->vy = base->vy + tmp.vy;
    out->vz = base->vz + tmp.vz;
}

void func_800251C0(SVECTOR *rot, SVECTOR *v, SVECTOR *base, SVECTOR *out) {
    VECTOR tmp;

    func_80027444(rot, &D_801F9644);
    ApplyMatrix(&D_801F9644, v, &tmp);
    out->vx = base->vx + tmp.vx;
    out->vy = base->vy + tmp.vy;
    out->vz = base->vz + tmp.vz;
}

extern s16 D_8009F164[];

s32 func_80025254(Unk8002A35C *a, Unk8002A35C *b) {
    s32 dx = a->x - b->x;
    s32 dz = a->z - b->z;
    s32 adx = func_80025B40(dx);
    s32 adz = func_80025B40(dz);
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
        ang = 0x400 - D_8009F164[c];
    } else {
        ang = D_8009F164[s];
    }
    if (dz < 0) {
        ang = 0x800 - ang;
    }
    if (dx < 0) {
        ang = 0x1000 - ang;
    }
    return (s16)(0x1000 - ang);
}

s32 func_800253D0(VECTOR *a, VECTOR *b) {
    s32 dx = a->vx - b->vx;
    s32 dz = a->vz - b->vz;
    s32 adx = func_80025B40(dx);
    s32 adz = func_80025B40(dz);
    s32 dist;
    s32 s;
    s32 c;
    s32 ang;

    if (adx > 0x8000 || adz > 0x8000) {
        adx >>= 8;
        adz >>= 8;
    }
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
        ang = 0x400 - D_8009F164[c];
    } else {
        ang = D_8009F164[s];
    }
    if (dz < 0) {
        ang = 0x800 - ang;
    }
    if (dx < 0) {
        ang = 0x1000 - ang;
    }
    return (s16)(0x1000 - ang);
}

s32 func_80025570(s32 value, s32 target, s32 step) {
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

s32 func_800255BC(s32 value, s32 target, s32 step) {
    s32 d = (value - target) << 20 >> 20;

    if (func_80025B40(d) <= (s16)step) {
        return target & 0xFFF;
    }
    if (d < 0) {
        return (value + step) & 0xFFF;
    }
    return (value - step) & 0xFFF;
}

s32 func_80025634(SVECTOR *a, SVECTOR *b) {
    s32 dx = a->vx - b->vx;
    s32 dy = a->vy - b->vy;
    s32 dz = a->vz - b->vz;

    return SquareRoot0(dx * dx + dy * dy + dz * dz);
}

s32 func_800256A4(VECTOR *a, VECTOR *b) {
    s32 dx = (a->vx - b->vx) >> 4;
    s32 dy = (a->vy - b->vy) >> 4;
    s32 dz = (a->vz - b->vz) >> 4;

    if (func_80025B40(dx) <= 0x4000 && func_80025B40(dz) <= 0x4000) {
        return SquareRoot0(dx * dx + dy * dy + dz * dz) << 4;
    }
    return 0xFFFF;
}

s32 func_8002576C(SVECTOR *a, SVECTOR *b) {
    s32 dx = a->vx - b->vx;
    s32 dz = a->vz - b->vz;

    if ((dx < 0 ? -dx : dx) > 0x400 || (dz < 0 ? -dz : dz) > 0x400) {
        return 0xFFFF;
    }
    return SquareRoot0(dx * dx + dz * dz);
}

typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
} Vec32;

s32 func_800257F4(Vec32 *a, Vec32 *b) {
    s32 dx = a->vx - b->vx;
    s32 dz;
    s32 sum;

    dx = (dx < 0) ? -dx : dx;
    sum = dx * dx;
    dz = a->vz - b->vz;
    dz = (dz < 0) ? -dz : dz;
    return SquareRoot0(sum + dz * dz);
}

void func_80025860(SVECTOR *v) {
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

s32 func_80025998(SVECTOR *v) {
    return SquareRoot0(v->vx * v->vx + v->vy * v->vy + v->vz * v->vz);
}

s32 func_800259F8(VECTOR *v) {
    return SquareRoot0(v->vx * v->vx + v->vy * v->vy + v->vz * v->vz);
}

s16 func_80025A58(s16 cur, s16 target) {
    s16 s;

    target -= cur;
    s = target & 0xFFF;
    if (s > 0x800) {
        s = 0x1000 - s;
    }
    if (s != 0) {
        s >>= 3;
        if (s == 0) {
            s = 1;
        }
        if (target & 0x800) {
            return cur - s;
        }
        return cur + s;
    }
    return cur;
}

s16 func_80025AC0(s16 cur, s16 target) {
    s16 d = target - cur;

    if (d == 0) {
        return target;
    }
    if (func_80025B40(d) < 8) {
        if (d < 0) {
            d = -8;
        } else {
            d = 8;
        }
    }
    return (cur + (d >> 3));
}

s32 func_80025B40(s32 x) {
    if (x < 0) {
        x = -x;
    }
    return x;
}

s32 func_80025B58(VECTOR *p, VECTOR *a, VECTOR *b) {
    s32 dot;
    s32 len;

    dot = ((p->vz - b->vz) * (p->vz - a->vz) - (p->vx - b->vx) * (a->vx - p->vx) + 0x800) >> 12;
    len = ((p->vx - a->vx) * (p->vx - a->vx) + (p->vz - a->vz) * (p->vz - a->vz) + 0x800) >> 12;
    if (len + 0x800 < dot) {
        return -1;
    }
    if (dot < -0x800 || len == 0) {
        return -1;
    }
    return (dot << 12) / len;
}

s32 func_80025C30(VECTOR *a, VECTOR *b, VECTOR *p) {
    s32 ax = a->vx;
    s32 az = a->vz;
    s32 bx = b->vx;
    s32 bz = b->vz;
    s32 dz = az - p->vz;
    s32 ux = bx - ax;
    s32 dx = ax - p->vx;
    s32 dist = func_80025B40(dz * ux - dx * (bz - az)) >> 16;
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

void func_80025D44(s16 *a, s16 *b, s16 t, s16 *out) {
    out[0] = func_80072734(a[0], b[0], t);
    out[1] = func_80072734(a[1], b[1], t);
    out[2] = func_80072734(a[2], b[2], t);
}

void func_80025DC8(u8 *a, u8 *b, s16 t, u8 *out) {
    out[0] = func_80072734(a[0], b[0], t);
    out[1] = func_80072734(a[1], b[1], t);
}

extern u8 D_801F635C[];

void func_80025E38(void) {
    s16 i, j, t;

    i = 7;
    do {
        j = 0xFF;
        do {
            t = j - 20;
            if (t < 0) {
                t = 0;
            }
            t += i;
            if (t > 7) {
                t = 7;
            }
            D_801F635C[i * 256 + j] = t + 0x16;
        } while (j--);
    } while (i--);
}

typedef struct {
    s16 unk0;
    s16 pages;
    s16 row;
} Unk80025EC4;

extern RECT D_800B6230;
extern s16 D_8009357C[];
extern s16 D_800935AC[];
extern s16 D_800935BC[];
extern unsigned short D_801F9DCC[];
extern s16 D_800B7348;
void func_800269D8(unsigned short *src, s16 t, u8 r, u8 g, u8 b, s16 flag);

void func_80025EC4(void) {
    Unk80025EC4 *d = (Unk80025EC4 *)D_800B6DE0->vals;
    s16 unused[10] = {32, 33, 34, 35, 40, 41, 32, 42, 52};
    void *rows = func_80072768(D_800B6BC8, 7);
    RECT r = D_800B6230;
    s16 *fade = D_800935AC;
    s16 x0 = 0x300;
    s16 y0 = 0x100;
    s16 i;
    s16 j;
    s16 x;
    s16 y;
    s16 flag;
    s16 t;
    unsigned short *data;

    if (D_8009357C[D_800B7430] != 0) {
        fade = D_800935BC;
    }
    DrawSync(0);
    if (d->row < func_80072780(D_800B6BC8, 6) >> 5) {
        i = 14;
        do {
            data = (unsigned short *)func_80024F4C((s32)func_80072768(D_800B6BC8, 6), d->row << 5);
            if (d->row >= func_80072780(D_800B6BC8, 6) >> 5) {
                return;
            }
            j = 0;
            flag = 0;
            for (x = 16; x < 0x90; x += 16) {
                if (fade[j] < 0) {
                    func_800269D8(data, -fade[j], 0xFF, 0xFF, 0xFF, flag);
                } else {
                    func_800269D8(data, fade[j], D_800B63B4, D_800B63B6, D_800B63B8, flag);
                }
                r.x = x0 + x;
                r.y = y = y0 + d->row;
                if (y >= 0x200) {
                    r.x = x0;
                    t = y0 - 0x200;
                    r.y = y + t + x - 16;
                }
                LoadImage(&r, (unsigned long *)D_801F9DCC);
                j++;
            }
            d->row++;
        } while (i--);
    } else if (d->pages != 0) {
        s16 px;
        s16 py;
        unsigned long *img;

        px = (D_800B7348 - d->pages--) * 0x40 + 0x400;
        if (px >= 0x400) {
            px -= 0x400;
            py = 0x100;
        } else {
            py = 0;
        }
        img = (unsigned long *)func_80024F4C((s32)func_80072768(D_800B6BC8, 0), d->pages << 15);
        DrawSync(0);
        LoadTPage(img, 0, 0, px, py, 0x100, 0x100);
        DrawSync(0);
    } else {
        func_80072768(D_800B6BC8, 0);
        if (D_800B6DE0->func == D_800B7350) {
            TRAP();
        } else {
            D_800B6DE0->func = D_800B6DE0->saved;
        }
    }
}

void func_8002625C(void) {
    Unk8015EB78 *t;
    s16 k;
    u16 i;
    u16 j;
    u16 x;
    u16 y;
    u16 u;
    u16 v;

    t = D_8015EB78;
    i = 0x2FF;
    do {
        u = (i & 7) << 5;
        v = ((i >> 3) & 7) << 5;
        D_8015EB78[i].u0 = u;
        D_8015EB78[i].v0 = v;
        D_8015EB78[i].u1 = u + 31;
        D_8015EB78[i].v1 = v;
        D_8015EB78[i].u2 = u;
        D_8015EB78[i].v2 = v + 31;
        D_8015EB78[i].u3 = u + 31;
        D_8015EB78[i].v3 = v + 31;
    } while (i--);

    for (k = 0; k < 12; k++) {
        x = (11 - k) * 0x40 + 0x400;
        if (x >= 0x400) {
            x -= 0x400;
            y = 0x100;
        } else {
            y = 0;
        }
        for (j = 0; j < 64; j++) {
            t->clut = GetClut(t->cx << 4, t->cy | 0x100);
            t->tpage0 = GetTPage(0, 0, x, y);
            t->tpage2 = GetTPage(0, 2, x, y);
            t->tpage1 = GetTPage(0, 1, x, y);
            t->u1b = t->u1c = t->u1;
            t->v1b = t->v1c = t->v1;
            t++;
        }
    }
}

extern s16 D_80093594[];
extern s16 D_800B7348;
extern void *func_80072768(void *data, s16 i);
extern u32 func_80072780(void *data, s16 i);
void func_80025EC4(void);

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} Unk80026464;

void func_80026464(void) {
    u16 k = 0;
    u16 x0 = 0x300;
    s16 y0 = 0x100;
    Unk8015EB78 *t = D_8015EB78;
    u16 *src = func_80072768(D_800B6BC8, 7);
    Unk80026464 *w = D_800B6DE0->vals;
    u16 j;
    u16 m;
    u16 px;
    u16 py;
    s16 d;
    s16 i;
    s16 x;
    s16 y;
    s16 n;
    u16 u;
    u16 v;
    struct Task *task;

    m = 0x2FF;
    do {
        u = (m & 7) << 5;
        v = ((m >> 3) & 7) << 5;
        D_8015EB78[m].u0 = u;
        D_8015EB78[m].v0 = v;
        D_8015EB78[m].u1 = u + 0x1F;
        D_8015EB78[m].v1 = v;
        D_8015EB78[m].u2 = u;
        D_8015EB78[m].v2 = v + 0x1F;
        D_8015EB78[m].u3 = u + 0x1F;
        D_8015EB78[m].v3 = v + 0x1F;
    } while (m--);
    D_800B7348 = func_80072780(D_800B6BC8, 7) >> 7;
    func_80072768(D_800B6BC8, 0);
    for (i = 0; i < D_800B7348; i++) {
        px = (D_800B7348 - 1 - i) * 0x40 + 0x400;
        if (px >= 0x400) {
            px -= 0x400;
            py = 0x100;
        } else {
            py = 0;
        }
        for (j = 0; j < 0x40; j++) {
            x = x0 + 0x10 + D_80093594[D_800B7430] * 16;
            y = y0 + src[k];
            if (y >= 0x200) {
                d = y0 - 0x200;
                y += d;
                x = 0x300;
            }
            t->cx = x / 16;
            t->cy = y;
            t->clut1 = GetClut(x, y);
            n = 0;
            for (x = 0x10; x < 0x90; x += 0x10) {
                y = y0 + src[k];
                if (y >= 0x200) {
                    d = y0 - 0x200;
                    y = x + (y + d) - 0x10;
                    t->cluts[n++] = GetClut(x0, y);
                } else {
                    t->cluts[n++] = GetClut(x0 + x, y);
                }
            }
            k++;
            t++;
        }
    }
    w->unk4 = 0;
    w->unk2 = D_800B7348;
    task = D_800B6DE0;
    task->saved = task->func;
    if (task->func == D_800B7350) {
        TRAP();
    } else {
        task->func = func_80025EC4;
    }
}

extern void DpqColor(CVECTOR *v0, long p, CVECTOR *v1);

extern unsigned short D_801F9DCC[];

void func_800267F0(u16 *src, s16 depth) {
    u16 *dst = D_801F9DCC;
    CVECTOR c;
    u16 i;
    s32 stp;
    u16 l;

    SetFarColor(0, 0, 0);
    for (i = 0; i < 16; i++) {
        if (*src == 0) {
            stp = 0;
            c.r = 0;
            c.g = 0;
            c.b = 0;
            src++;
        } else {
            stp = 0x8000;
            c.r = (*src & 0x1F) << 3;
            c.g = (*src >> 2) & 0xF8;
            c.b = (*src >> 7) & 0xF8;
            src++;
            l = SquareRoot0(c.r * c.r + c.g * c.g + c.b * c.b);
            c.r = (l * 39) >> 7;
            c.g = (u32)(l * 5) >> 4;
            c.b = l >> 1;
            DpqColor(&c, depth, &c);
        }
        *dst++ = stp | (((c.r >> 3) + ((c.g >> 3) << 5) + ((c.b >> 3) << 10)) & 0x7FFF);
    }
}

u8 func_80026988(u8 c, s16 k) {
    s16 v = ((c - 0x80) * k >> 12) + 0x80;

    if (v < 0) {
        return 0;
    }
    if (v < 0x100) {
        return v;
    }
    return 0xFF;
}

void func_800267F0(unsigned short *src, s16 t);

void func_800269D8(unsigned short *src, s16 t, u8 r, u8 g, u8 b, s16 flag) {
    unsigned short *dst;
    u8 col[3];
    unsigned short i;
    int semi;
    unsigned short stp;

    SetFarColor(r, g, b);
    dst = D_801F9DCC;
    if (flag) {
        func_800267F0(src, t);
        return;
    }
    i = 0;
    semi = 0;
    for (; i < 16; i++) {
        stp = 0;
        if (*src == 0) {
            col[0] = 0;
            col[1] = 0;
            col[2] = 0;
            src++;
        } else {
            if (semi) {
                stp = (i < 4) << 15;
            } else {
                stp = 0x8000;
            }
            col[0] = (*src & 0x1F) << 3;
            col[1] = ((*src >> 5) & 0x1F) << 3;
            col[2] = ((*src >> 10) & 0x1F) << 3;
            src++;
            col[0] = func_80072734(col[0], 0, t);
            col[1] = func_80072734(col[1], 0, t);
            col[2] = func_80072734(col[2], 0, t);
        }
        *dst++ = stp | (((col[0] >> 3) + ((col[1] >> 3) << 5) + ((col[2] >> 3) << 10)) & 0x7FFF);
    }
}

extern unsigned short D_801F9DCC[16];

void func_80026B68(unsigned short *src) {
    unsigned short *dst = D_801F9DCC;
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

extern s32 D_800B6FB4;

void func_80026BB8(void) {
    s16 *page = (s16 *)D_800B6DE0->vals;
    POLY_FT4 *p;
    u32 *src;
    s16 idx;
    s16 y;
    s16 x;
    s32 k;

    *page = func_80025B40(*page % 12);
    k = *page << 6;
    idx = k;
    FntPrint("TEXTURE %d\n", *page);
    for (y = 0; y < 8; y++) {
        for (x = 0; x < 8; x++) {
            p = (POLY_FT4 *)D_800B6B90;
            p->x0 = p->x2 = x * 24 + 16;
            p->x1 = p->x3 = x * 24 + 41;
            p->y0 = p->y1 = y * 24 + 16;
            p->y2 = p->y3 = y * 24 + 41;
            src = (u32 *)&D_8015EB78[idx++];
            *(u32 *)&p->u0 = *src++;
            *(u32 *)&p->u1 = *src++;
            *(u32 *)&p->u2 = *src++;
            *(u32 *)&p->u3 = *src++;
            D_800B6B90 = (void *)(p + 1);
            AddPrim(D_800B7018 + 5, p);
        }
    }
    if (D_8009B468[1] & *(volatile s32 *)&D_800B725C) {
        (*page)++;
    }
    if (D_8009B468[0] & *(volatile s32 *)&D_800B725C) {
        (*page)--;
    }
    if (!(D_8009B468[4] & *(volatile s32 *)&D_800B6FB4)) {
        func_8007345C();
    }
}
