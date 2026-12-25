#include "common.h"
#include "packed_prim.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "task.h"
#include "dh3/engine/exe_load.h"
#include "dh3/game_types.h"
#include "dh3/game.h"
#include "dh3/effect/particle.h"
#include "dh3/engine/cd_audio.h"
#include "dh3/engine/memcard.h"
#include "dh3/engine/system.h"
#include "dh3/engine/volume.h"
#include "dh3/game_4C828.h"
#include "dh3/game_53BB8.h"
#include "dh3/game_5D3DC.h"
#include "dh3/game_6995C.h"
#include "dh3/game_6B424.h"
#include "dh3/game_6DE04.h"
#include "dh3/gfx/anim.h"
#include "dh3/gfx/flat_poly.h"
#include "dh3/level/level_setup.h"
#include "dh3/ui/menu.h"
#include "dh3/ui/results.h"
#include "dh3/ui/text.h"

s32 func_8002826C(s32 size);
void func_80026710(s32);

INCLUDE_RODATA("asm/dh3/nonmatchings/dh3", D_80086BD4);

INCLUDE_RODATA("asm/dh3/nonmatchings/dh3", D_80086BD8);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B54E4);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B54E8);

extern s16 D_800B5D84;
extern s16 D_800B666C;
extern s16 D_800B631C;
extern s16 D_800B5DFC;
extern Unk800B615C *D_800B615C;
extern s16 D_800B60F4;
extern s16 D_800B5F04;
extern s16 D_800B5EB4;
extern s16 D_800B624C;
extern s16 D_800B61C4;
extern s16 D_800B65CC;
extern s16 D_800B5728;
extern s32 D_800B6644;
extern s16 D_800B64D4;
extern s16 D_800B6394;
extern s16 D_800B634C;
void func_80025E18(void);

void func_8001E470(void) {
    SVECTOR unused;

    D_800B5D84 = -1;
    SsUtReverbOff();
    D_800B666C = 0;
    SetRCnt(0xF2000001, 0x2000, 0x2000);
    StartRCnt(0xF2000001);
    SetRCnt(0xF2000000, 0x2000, 0x2000);
    StartRCnt(0xF2000000);
    func_80068C70();
    func_80053A64();
    func_8006A728();
    SetFogFar(0x10400, 0xFF);
    D_800B6614 = (Unk800B6614 *)0x80011000;
    D_800B61A4 = (Unk800B61A4 *)&D_800B6614->maps[D_800B6614->unk1780][0x2D0];
    func_8006FBB0();
    func_80053AA8();
    D_800B631C = 0;
    D_800B5DFC = 0;
    D_800B5D0C = 2;
    D_800B615C = (Unk800B615C *)0x80013000;
    D_800B60F4 = 0;
    D_800B5F04 = 0;
    D_800B5EB4 = 0;
    D_800B624C = 0;
    func_8003A130();
    D_800B66DC = D_800B6504;
    StartPAD();
    D_800B5FFC = 3;
    D_800B61C4 = -1;
    D_800B65CC = func_80074910(6);
    D_800B5728 = 0;
    D_800B6554 = 0;
    D_800B634C = D_800B6614->maps[D_800B6614->unk1780][0x19] + 3;
    D_800B6644 = 3;
    D_800B64D4 = 1;
    D_800B6394 = 0;
    D_800B604C->func = func_80025E18;
}

s32 func_8001E664(void) {
    return 0;
}

s32 func_8001E66C(void) {
    return 0xF0;
}

extern u8 *D_800B608C;

void func_8001E674(s32 x, s32 y, s32 val, s16 dx, s16 dy, s16 cell) {
    s32 cx;
    s32 cy;
    s32 bx;
    s32 by;
    s32 c;
    s32 px;
    s32 py;
    u8 *p;

    cx = x / 0x1300;
    cy = y / 0x1300;
    bx = cx * 0x1300;
    by = cy * 0x1300;
    c = cx + cy * 10;
    if (c != cell) {
        return;
    }
    x += dx;
    y += dy;
    if (c != x / 0x1300 + y / 0x1300 * 10) {
        return;
    }
    x = x - bx - 0x100;
    y = y - by - 0x100;
    if (x < 0) {
        x = 0;
    }
    if (x > 0xFFF) {
        x = 0xFFF;
    }
    if (y < 0) {
        y = 0;
    }
    if (y > 0xFFF) {
        y = 0xFFF;
    }
    px = x >> 8;
    py = y >> 8;
    if (px > 15) {
        px = 15;
    }
    if (py > 15) {
        py = 15;
    }
    p = D_800B608C + c * 256 + (px + py * 16);
    if (*p == 0) {
        *p = val + 1;
    }
}

extern s32 *D_800B6344;

void func_8001E83C(void) {
    D_800B6344 = D_800B6464;
    D_800B5D3C = func_80071BB0(D_800B5E4C, 2);
    D_800B6544 = 0;
    D_800B62EC = D_800B6464;
    D_800B5D04 = func_80071BC8(D_800B5E4C, 2);
    D_800B6464 = (s32 *)((u8 *)D_800B6464 + D_800B5D04);
    D_800B604C->saved = D_800B604C->func;
    D_800B604C->func = func_8004FF54;
}

typedef struct {
    u16 x0;
    u16 y0;
    u16 x1;
    u16 y1;
    s32 len;
    s32 padC;
} Unk8001E8D8;

extern s16 D_800B5E44;
s32 SquareRoot0(s32 a);

void func_8001E8D8(void) {
    Unk8001E8D8 *e;
    s32 x0;
    s32 y0;
    s32 t;
    s32 by;
    s16 i;
    s16 k;
    s32 dx;
    s32 dy;
    s32 x;
    s32 y;
    s32 cx;
    s32 cy;
    s32 bx;
    s32 len;
    s32 v;
    s16 cell;

    if (D_800B5D74 == 0) {
        return;
    }
    D_800B608C = (u8 *)D_800B6464;
    D_800B6464 = (s32 *)((u8 *)D_800B6464 + 0x4600);
    k = 0x45FF;
    do {
        D_800B608C[k] = 0;
    } while (k--);
    D_800B5E44 = *(u16 *)D_800B6344;
    D_800B6344++;
    i = D_800B5E44;
    while (i--) {
        e = &((Unk8001E8D8 *)D_800B6344)[i];
        x0 = e->x0;
        dx = e->x1 - x0;
        bx = x0 + dx / 2;
        cx = bx / 0x1300;
        y0 = e->y0;
        dy = e->y1 - y0;
        by = y0 + dy / 2;
        cy = by / 0x1300;
        bx = x0 / 0x1300;
        by = y0 / 0x1300;
        cell = cx + cy * 10;
        e->len = (dx * dx + dy * dy) >> 9;
        bx *= 0x1300;
        by *= 0x1300;
        len = SquareRoot0(dx * dx + dy * dy);
        if (len != 0) {
            for (t = 0; t <= len; t += 32) {
                x = x0 + dx * t / len;
                y = y0 + dy * t / len;
                func_8001E674(x, y, i, 0, 0, cell);
                func_8001E674(x, y, i, 0x100, 0, cell);
                func_8001E674(x, y, i, -0x100, 0, cell);
                func_8001E674(x, y, i, 0, 0x100, cell);
                func_8001E674(x, y, i, 0, -0x100, cell);
            }
        }
        v = ((Unk8001E8D8 *)D_800B6344)[i].x0 - bx - 0x100;
        if (v < 0) {
            ((Unk8001E8D8 *)D_800B6344)[i].x0 = 0;
        } else {
            ((Unk8001E8D8 *)D_800B6344)[i].x0 = v;
        }
        v = ((Unk8001E8D8 *)D_800B6344)[i].x1 - bx - 0x100;
        if (v < 0) {
            ((Unk8001E8D8 *)D_800B6344)[i].x1 = 0;
        } else {
            ((Unk8001E8D8 *)D_800B6344)[i].x1 = v;
        }
        v = ((Unk8001E8D8 *)D_800B6344)[i].y0 - by - 0x100;
        if (v < 0) {
            ((Unk8001E8D8 *)D_800B6344)[i].y0 = 0;
        } else {
            ((Unk8001E8D8 *)D_800B6344)[i].y0 = v;
        }
        v = ((Unk8001E8D8 *)D_800B6344)[i].y1 - by - 0x100;
        if (v < 0) {
            ((Unk8001E8D8 *)D_800B6344)[i].y1 = 0;
        } else {
            ((Unk8001E8D8 *)D_800B6344)[i].y1 = v;
        }
        if (((Unk8001E8D8 *)D_800B6344)[i].x0 > 0xFFF) {
            ((Unk8001E8D8 *)D_800B6344)[i].x0 = 0xFFF;
        }
        if (((Unk8001E8D8 *)D_800B6344)[i].x1 > 0xFFF) {
            ((Unk8001E8D8 *)D_800B6344)[i].x1 = 0xFFF;
        }
        if (((Unk8001E8D8 *)D_800B6344)[i].y0 > 0xFFF) {
            ((Unk8001E8D8 *)D_800B6344)[i].y0 = 0xFFF;
        }
        if (((Unk8001E8D8 *)D_800B6344)[i].y1 > 0xFFF) {
            ((Unk8001E8D8 *)D_800B6344)[i].y1 = 0xFFF;
        }
        dx = ((Unk8001E8D8 *)D_800B6344)[i].x1 - ((Unk8001E8D8 *)D_800B6344)[i].x0;
        dy = ((Unk8001E8D8 *)D_800B6344)[i].y1 - ((Unk8001E8D8 *)D_800B6344)[i].y0;
        ((Unk8001E8D8 *)D_800B6344)[i].len = (dx * dx + dy * dy) >> 12;
    }
}

typedef struct {
    u8 pad0[8];
    s16 type;
    u8 padA[6];
    VECTOR pos;
    SVECTOR rot;
    u8 pad28[0x28];
    VECTOR world;
    u8 pad60[4];
    VECTOR probe[4];
} Unk8001EECC;

typedef struct {
    u16 x0;
    u16 z0;
    u16 x1;
    u16 z1;
    s32 length;
    s32 unkC;
} Unk8001EECC_Edge;

s32 func_80028CEC(s32 x);

s16 func_8001EECC(s16 id, Unk8001EECC *p, s16 i) {
    VECTOR a;
    VECTOR b;
    s32 x0 = ((Unk8001EECC_Edge *)D_800B6344)[id].x0;
    s32 z0 = ((Unk8001EECC_Edge *)D_800B6344)[id].z0;
    s32 x1 = ((Unk8001EECC_Edge *)D_800B6344)[id].x1;
    s32 z1 = ((Unk8001EECC_Edge *)D_800B6344)[id].z1;
    s32 fx = p->probe[i].vx & 0xFFF;
    s32 fz = p->probe[i].vz & 0xFFF;
    s32 dist;
    s32 length;
    s32 px;
    s32 pz;
    s16 diff;
    s16 turn;
    s32 step;

    a.vx = x0 + (p->probe[i].vx & ~0xFFF);
    a.vz = z0 + (p->probe[i].vz & ~0xFFF);
    a.vy = (s16)func_80028BF0(&a);
    b.vx = x1 + (p->probe[i].vx & ~0xFFF);
    b.vz = z1 + (p->probe[i].vz & ~0xFFF);
    b.vy = (s16)func_80028BF0(&b);
    if ((z0 - fz) * (x1 - x0) < (x0 - fx) * (z1 - z0)) {
        dist = ((z0 - fz) * (z0 - z1) - (x0 - fx) * (x1 - x0)) >> 12;
        length = ((Unk8001EECC_Edge *)D_800B6344)[id].length;
        if (dist <= length && dist >= 0) {
            px = x0 + dist * (x1 - x0) / length - fx;
            pz = z0 + dist * (z1 - z0) / length - fz;
            p->world.vx = ((px * 4100 >> 12) + p->pos.vx) << 5;
            p->world.vz = ((pz * 4100 >> 12) + p->pos.vz) << 5;
            D_800B6594.vx = x0;
            D_800B6594.vz = z0;
            D_800B66BC.vx = x1;
            D_800B66BC.vz = z1;
            dist = func_800284CC(&D_800B6594, &D_800B66BC);
            diff = (s32)(((u16)p->rot.vy - dist) << 20) >> 20;
            if (i == 0 || i == 3) {
                turn = 0x80;
            } else {
                turn = -0x80;
            }
            if (func_80028CEC(diff) > 0x400) {
                step = turn + 0x800;
                p->rot.vy = func_80028868(p->rot.vy, dist + step, 0x80);
            } else {
                p->rot.vy = func_80028868(p->rot.vy, dist + turn, 0x80);
            }
            func_80067394(&p->pos, *(s16 *)&p->padA[4]);
            return -1;
        }
    }
    return 0;
}

// NON_MATCHING: scheduling: the in-cell offset is computed before the map index, and the probe-loop branch takes its delay slot from the join, 9 lines
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_8001F1DC);
#else
typedef struct {
    u8 pad0[8];
    s16 type;
    u8 padA[6];
    VECTOR pos;
    SVECTOR rot;
    u8 pad28[0x28];
    VECTOR world;
    u8 pad60[4];
    VECTOR probe[4];
} Unk8001F1DC;

extern s16 D_800B5D74;
extern SVECTOR D_800B6594;
void func_80028310(SVECTOR *rot, SVECTOR *v, VECTOR *base, VECTOR *out);

void func_8001F1DC(Unk8001F1DC *p) {
    Unk80092480 *m = &D_80092480[p->type];
    s16 n;
    s16 hit;
    s16 i;
    VECTOR unused;
    u8 c;

    if (D_800B5D74 != 0) {
        n = 1;
        do {
            hit = 0;
            i = 3;
            p->pos.vx = p->world.vx >> 5;
            p->pos.vy = p->world.vy >> 5;
            p->pos.vz = p->world.vz >> 5;
            do {
                D_800B6594.vx = m->pts[i].vx;
                D_800B6594.vy = m->pts[i].vy;
                D_800B6594.vz = m->pts[i].vz;
                func_80028310(&p->rot, &D_800B6594, &p->pos, &p->probe[i]);
                c = *(D_800B608C + D_800B62C4[((p->probe[i].vx >> 12) & 0x3F) + ((p->probe[i].vz >> 6) & 0x1FC0)].unk6 * 256
                               + (((p->probe[i].vx & 0xFFF) >> 8) + ((p->probe[i].vz & 0xFFF) >> 8) * 16));
                if (c != 0) {
                    hit = func_8001EECC(c - 1, (Unk8001EECC *)p, i);
                }
            } while (i-- != 0 && hit == 0);
        } while (hit != 0 && n++ < 8);
    }
}
#endif

extern long SetRCnt(unsigned long spec, unsigned short target, long mode);
extern long StartRCnt(unsigned long spec);

extern long D_800B617C;
extern s16 D_800B6514;

void func_80026230();

void func_8001F39C(void) {
    if (D_800B6514 == 0) {
        func_8007F2B4();
        D_800B617C = OpenEvent(0xF2000003, 2, 0x1000, func_80026230);
        EnableEvent(D_800B617C);
        SetRCnt(0xF2000003, 1, 0x1000);
        StartRCnt(0xF2000003);
        func_8007F53C();
        D_800B5F64 = 0;
        D_800B5F8C = 0;
        D_800B56A2 = 1;
        D_800B6514 = -1;
    }
}

void func_8001F444(void) {
    if (D_800B6514 != 0) {
        func_8007F2B4();
        CloseEvent(D_800B617C);
        func_8007F53C();
        D_800B6514 = 0;
    }
}

typedef struct {
    VECTOR pos;
    u8 pad10[0x10];
} Unk801F83F8;

extern Unk801F83F8 D_801F83F8[];
extern SVECTOR D_800B5EAC;

void func_8001F490(void) {
    s32 i, j;

    for (i = 5; i != -1; i--) {
        for (j = 5; j != -1; j--) {
            D_800B6574.vx = (j << 12) - D_800B5EAC.vx;
            D_800B6574.vy = -D_800B5EAC.vy;
            D_800B6574.vz = (i << 12) - D_800B5EAC.vz;
            ApplyMatrix(&D_801981D4, &D_800B6574, &D_801F83F8[j + i * 6].pos);
        }
    }
}

typedef struct {
    s16 ang;
    s16 dx;
    s16 dz;
} RingCell;

extern RingCell D_80087B04[];
extern s16 D_80090DD4[][32];
extern u16 D_80087AC8[];

void func_8001F55C(void) {
    s32 cellX = D_801981F4.vx >> 12;
    s32 cellZ = D_801981F4.vz >> 12;
    s16 count = func_80071B7C(0, 7, D_800B61A4->unk6);
    s16 i;
    s16 lo;
    s16 hi;
    s16 k;
    Unk800B62C4 *cell;
    s32 x;
    s32 z;

    D_801F76D0.vx = D_801981F4.vx & ~0xFFF;
    D_801F76D0.vy = 0;
    D_801F76D0.vz = D_801981F4.vz & ~0xFFF;
    for (i = 1; i < count; i++) {
        hi = (D_800B6126 & 0xFFF) + D_80087AC8[i];
        lo = (D_800B6126 & 0xFFF) - D_80087AC8[i];
        if (lo < 0) {
            lo += 0x1000;
            hi += 0x1000;
        }
        k = D_80090DD4[i][lo / 128];
        while (D_80087B04[k].ang < lo) {
            k++;
        }
        for (; D_80087B04[k].ang <= hi; k++) {
            if ((u32)((u8 *)D_800B5E0C - D_800B5D6C) > 0x122EF) {
                return;
            }
            x = cellX + D_80087B04[k].dx;
            z = cellZ + D_80087B04[k].dz;
            D_801F76D0.vx = (D_801981F4.vx & ~0xFFF) + (D_80087B04[k].dx << 12);
            D_801F76D0.vz = (D_801981F4.vz & ~0xFFF) + (D_80087B04[k].dz << 12);
            D_801F76D0.vy = 0;
            cell = &D_800B62C4[(x & 0x3F) + ((z & 0x7F) << 6)];
            func_80021704(cell->unk6, (s32)cell->block, &D_801F76D0, i);
        }
    }
}

extern SVECTOR D_800B6124;
extern s16 D_800B56A0;
extern s16 D_800B6354;
extern s32 D_800B5F64;
extern SVECTOR D_800B54E8;
extern SVECTOR D_800B5A74;
extern SVECTOR D_800B5EAC;
void func_8001F86C(void) {
    s16 x, y, z;
    SVECTOR v = D_800B54E8;

    D_800B604C->r = (D_800B5F64 & 3) * 0x40;
    D_800B6594.vx = 0;
    D_800B56A0 = 0;
    D_800B6594.vz = 0;
    D_800B6594.vy = -D_800B6124.vy;
    func_8002827C(&D_800B6594, &v, &D_800B5A74, &D_800B66BC);
    x = ((D_800B66BC.vx + 0x3000) & 0x7000) | (D_801981F4.vx & 0xFFF);
    y = D_801981F4.vy;
    z = ((D_800B66BC.vz + 0x3000) & 0x7000) | (D_801981F4.vz & 0xFFF);
    D_800B5EAC.vx = x;
    D_800B5EAC.vy = y;
    D_800B5EAC.vz = z;
    func_8002228C();
    func_8001F490();
    func_80084D78(0x100);
    SetFogNear(0x7D00, 0x100);
    D_800B6354 = 1;
    SetRotMatrix(&D_801981D4);
    SetTransMatrix(&D_801981D4);
}

extern SVECTOR D_800B54E8;
extern s16 D_800B56A0;
extern SVECTOR D_800B6594;
extern SVECTOR D_800B6124;
extern SVECTOR D_800B5A74;
extern SVECTOR D_800B66BC;
extern VECTOR D_801981F4;
extern SVECTOR D_800B5EAC;
extern MATRIX D_801981D4;
extern s16 D_800B6354;
void func_8002827C(SVECTOR *rot, SVECTOR *v, SVECTOR *base, SVECTOR *out);
void func_8002228C(void);
void func_8001F490(void);
extern void func_80084D78(s32 a);
extern void SetFogNear(s32 a, s32 h);
extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);

void func_8001F9C0(void) {
    SVECTOR v = D_800B54E8;
    s16 x;
    s16 y;
    s16 z;

    D_800B56A0 = 0;
    D_800B6594.vx = 0;
    D_800B6594.vz = 0;
    D_800B6594.vy = -D_800B6124.vy;
    func_8002827C(&D_800B6594, &v, &D_800B5A74, &D_800B66BC);
    x = ((D_800B66BC.vx + 0x3000) & 0x7000) | (D_801981F4.vx & 0xFFF);
    y = D_801981F4.vy;
    z = ((D_800B66BC.vz + 0x3000) & 0x7000) | (D_801981F4.vz & 0xFFF);
    D_800B5EAC.vx = x;
    D_800B5EAC.vy = y;
    D_800B5EAC.vz = z;
    func_8002228C();
    func_8001F490();
    func_80084D78(0x100);
    SetFogNear(0x7D00, 0x100);
    SetRotMatrix(&D_801981D4);
    SetTransMatrix(&D_801981D4);
    D_800B6354 = 0;
}

typedef struct {
    SVECTOR *v[4];
    u16 tex;
    u16 clut;
} Unk80030328_Face;

typedef struct {
    Unk80030328_Face *faces;
    u8 unk4;
    u8 unk5;
    u8 unk6;
    u8 unk7;
    s32 pad8;
} Unk80020B40_Cell;

typedef struct {
    Unk80020B40_Cell *cells;
    u8 pad4[2];
    u8 unk6;
    u8 unk7;
} Unk80020B40_Block;

typedef struct {
    MATRIX m;
} Unk801F83E4;

extern SVECTOR D_800B54E8;
extern s16 D_800B56A0;
extern Unk80030328_Face *(*D_800920A0[])();
extern Unk80030328_Face *(*D_80091F08[])();
extern u16 D_80087A40[];
extern u16 *D_800B64A4;
extern Unk80020B40_Block *D_800B6474;
extern s16 D_800B6094;
extern s16 D_800B606C;
extern MATRIX D_801F83E4[];
Unk80030328_Face *func_80032638(u8 n, Unk80030328_Face *f);
Unk80030328_Face *func_8002D358(u8 n, Unk80030328_Face *f);
Unk80030328_Face *func_8002D4A8(u8 n, Unk80030328_Face *f);
void func_8002228C(void);
void func_8001F490(void);
void func_8004DD0C(s16 x, s16 z, void *arg);

// NON_MATCHING: registers only: ox/oz are spilled to the stack and cellX/cellZ kept in s7/s8, the original does the reverse
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_8001FAF4);
#else

extern Unk80030328_Face *(*D_80091FDC[])();
extern Unk80030328_Face *(*D_80092164[])();
extern s32 D_800B6244;
extern s16 D_800B6354;
extern u8 D_800B54F0[];
Unk80030328_Face *func_800327CC(u8 n, Unk80030328_Face *f);
void func_80020B40(void);
void func_8001F55C(void);
s32 func_8007F57C(void);
void func_8007F58C();

void func_8001FAF4(void) {
    Unk80030328_Face *(**draw)();
    u16 cellX;
    u16 cellZ;
    Unk80030328_Face *(*drawAll)();
    s16 ox;
    s16 oz;
    u16 x;
    u16 z;
    s16 lo;
    s16 hi;
    s16 k;
    s16 ring;
    s16 a;
    s32 px;
    s32 pz;
    Unk80020B40_Cell *cell;
    Unk80030328_Face *f;
    Unk80030328_Face *(**near)();

    if ((u32)((u8 *)D_800B5E0C - D_800B5D6C) > 0xFC7F) {
        return;
    }
    D_800B6244 = func_8007F57C();
    func_8007F58C(0x1F800350);
    if (D_800B6354 == 0) {
        func_80020B40();
    } else {
        D_800B604C->r = (D_800B5F64 & 3) * 0x40;
        D_800B56A0 = 0;
        D_800B6594.vx = 0;
        D_800B6594.vz = 0;
        D_800B6594.vy = -D_800B6126;
        func_8002827C(&D_800B6594, (SVECTOR *)D_800B54F0, &D_800B5A74, &D_800B66BC);
        D_800B5EAC.vx = ((D_800B66BC.vx + 0x3000) & 0x7000) + (D_801981F4.vx & 0xFFF);
        D_800B5EAC.vz = ((D_800B66BC.vz + 0x3000) & 0x7000) + (D_801981F4.vz & 0xFFF);
        D_800B5EAC.vy = D_801981F4.vy;
        ox = D_800B5EAC.vx >> 9;
        oz = D_800B5EAC.vz >> 9;
        func_8002228C();
        func_8001F490();
        func_80084D78(0x100);
        SetFogNear(0x7D00, 0x100);
        if (D_800B5D74 != 0) {
            near = D_80091FDC;
            draw = D_800920A0;
            drawAll = func_80032638;
        } else {
            near = D_80092164;
            draw = D_80091F08;
            drawAll = func_8002D358;
        }
        D_800B64A4 = D_80087A40;
        SetRotMatrix(&D_801981D4);
        SetTransMatrix(&D_801981D4);
        cellX = D_801981F4.vx >> 9;
        cellZ = D_801981F4.vz >> 9;
        if (*(s16 *)D_800B61A4 != 8) {
            x = cellX;
            z = cellZ;
            SetTransMatrix(&D_801F83E4[(ox >> 3) + (oz >> 3) * 6]);
            D_800B6474 = &((Unk80020B40_Block *)D_800B62C4)[((x >> 3) & 0x3F) + ((z & 0x3F8) << 3)];
            cell = &D_800B6474->cells[((z & 7) << 3) + (x & 7)];
            if (D_800B6474->unk7 != 0) {
                if (cell->unk4 != 0) {
                    func_8004DD0C(x, z, cell);
                }
                f = cell->faces;
                if (f != NULL) {
                    do {
                        near[f->clut & 0x3F](f);
                    } while (!((f++)->clut & 0x80));
                }
            }
        }
        if (*(s16 *)D_800B61A4 != 8) {
            a = D_800B6126 & 0xFFF;
            lo = a - 0x708;
            hi = a + 0x708;
            if (lo < 0) {
                lo += 0x1000;
                hi += 0x1000;
            }
            k = D_80090DD4[0][lo / 128];
            while (D_80087B04[k].ang < lo) {
                k++;
            }
            while (D_80087B04[k].ang <= hi) {
                x = cellX + D_80087B04[k].dx;
                z = cellZ + D_80087B04[k].dz;
                SetTransMatrix(&D_801F83E4[((ox + D_80087B04[k].dx) >> 3) + ((oz + D_80087B04[k++].dz) >> 3) * 6]);
                D_800B6474 = &((Unk80020B40_Block *)D_800B62C4)[((x >> 3) & 0x3F) + ((z & 0x3F8) << 3)];
                cell = &D_800B6474->cells[((z & 7) << 3) + (x & 7)];
                if (D_800B6474->unk7 != 0) {
                    if (cell->unk4 != 0) {
                        func_8004DD0C(x, z, cell);
                    }
                    f = cell->faces;
                    if (f != NULL) {
                        do {
                            near[f->clut & 0x3F](f);
                        } while (!((f++)->clut & 0x80));
                    }
                }
            }
        }
        a = D_800B6126 & 0xFFF;
        lo = a - 0x37A;
        hi = a + 0x37A;
        if (lo < 0) {
            lo += 0x1000;
            hi += 0x1000;
        }
        k = D_80090DD4[1][lo / 128];
        while (D_80087B04[k].ang < lo) {
            k++;
        }
        while (D_80087B04[k].ang <= hi) {
            x = cellX + D_80087B04[k].dx;
            z = cellZ + D_80087B04[k].dz;
            SetTransMatrix(&D_801F83E4[((ox + D_80087B04[k].dx) >> 3) + ((oz + D_80087B04[k++].dz) >> 3) * 6]);
            D_800B6474 = &((Unk80020B40_Block *)D_800B62C4)[((x >> 3) & 0x3F) + ((z & 0x3F8) << 3)];
            cell = &D_800B6474->cells[((z & 7) << 3) + (x & 7)];
            if (D_800B6474->unk7 != 0) {
                if (cell->unk4 != 0) {
                    func_8004DD0C(x, z, cell);
                }
                f = cell->faces;
                if (f != NULL) {
                    do {
                        near[f->clut & 0x3F](f);
                    } while (!((f++)->clut & 0x80));
                }
            }
        }
        if (D_800B5D74 == 0) {
            for (ring = 2; ring < 18; ring++) {
                a = D_800B6126 & 0xFFF;
                hi = a + D_800B64A4[ring];
                lo = a - D_800B64A4[ring];
                if (lo < 0) {
                    lo += 0x1000;
                    hi += 0x1000;
                }
                k = D_80090DD4[ring][lo / 128];
                while (D_80087B04[k].ang < lo) {
                    k++;
                }
                while (D_80087B04[k].ang <= hi) {
                    s16 dx;
                    s32 px;
                    s32 pz;

                    dx = D_80087B04[k].dx;
                    x = cellX + dx;
                    z = cellZ + D_80087B04[k].dz;
                    D_800B6474 = &((Unk80020B40_Block *)D_800B62C4)[((x >> 3) & 0x3F) + ((z & 0x3F8) << 3)];
                    cell = &D_800B6474->cells[((z & 7) << 3) | (x & 7)];
                    D_800B6094 = D_800B6474->unk6;
                    D_800B606C = ((z & 7) << 3) + (x & 7);
                    px = (ox + dx) >> 3;
                    pz = (oz + D_80087B04[k++].dz) >> 3;
                    if (D_800B6474->unk7 != 0) {
                        SetTransMatrix(&D_801F83E4[px + pz * 6]);
                        if (cell->unk4 != 0) {
                            func_8004DD0C(x, z, cell);
                        }
                        if ((u32)((u8 *)D_800B5E0C - D_800B5D6C) > 0xFC7F) {
                            break;
                        }
                        f = cell->faces;
                        if (f != NULL) {
                            if (cell->unk5 != 0) {
                                f = func_8002D4A8(cell->unk5, f);
                            }
                            if (cell->unk6 != 0) {
                                f = drawAll(cell->unk6, f);
                            }
                            if (cell->unk7 != 0) {
                                do {
                                    draw[f->clut & 0x3F](f);
                                } while (!((f++)->clut & 0x80));
                            }
                        }
                    }
                }
            }
        } else {
            for (ring = 2; ring < 18; ring++) {
                if ((u32)((u8 *)D_800B5E0C - D_800B5D6C) > 0xFC7F) {
                    break;
                }
                a = D_800B6126 & 0xFFF;
                hi = a + D_800B64A4[ring];
                lo = a - D_800B64A4[ring];
                if (lo < 0) {
                    lo += 0x1000;
                    hi += 0x1000;
                }
                k = D_80090DD4[ring][lo / 128];
                while (D_80087B04[k].ang < lo) {
                    k++;
                }
                while (D_80087B04[k].ang <= hi) {
                    s16 dx;
                    s32 px;
                    s32 pz;

                    dx = D_80087B04[k].dx;
                    x = cellX + dx;
                    z = cellZ + D_80087B04[k].dz;
                    D_800B6474 = &((Unk80020B40_Block *)D_800B62C4)[((x >> 3) & 0x3F) + ((z & 0x3F8) << 3)];
                    cell = &D_800B6474->cells[((z & 7) << 3) | (x & 7)];
                    D_800B6094 = D_800B6474->unk6;
                    D_800B606C = ((z & 7) << 3) + (x & 7);
                    px = (ox + dx) >> 3;
                    pz = (oz + D_80087B04[k++].dz) >> 3;
                    if (D_800B6474->unk7 != 0) {
                        SetTransMatrix(&D_801F83E4[px + pz * 6]);
                        if (cell->unk4 != 0) {
                            func_8004DD0C(x, z, cell);
                        }
                        if ((u32)((u8 *)D_800B5E0C - D_800B5D6C) > 0xFC7F) {
                            break;
                        }
                        f = cell->faces;
                        if (f != NULL) {
                            if (cell->unk5 != 0) {
                                f = func_800327CC(cell->unk5, f);
                            }
                            if (cell->unk6 != 0) {
                                f = func_80032638(cell->unk6, f);
                            }
                            if (cell->unk7 != 0) {
                                do {
                                    draw[f->clut & 0x3F](f);
                                } while (!((f++)->clut & 0x80));
                            }
                        }
                    }
                }
            }
        }
        if (D_800B5D74 == 0) {
            func_8001F55C();
        }
    }
    func_8007F58C(D_800B6244);
}
#endif

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B54F0);

SVECTOR D_800B54FC = { 0, 320, -800, 0 };

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5504);

void func_80020B40(void) {
    SVECTOR v = D_800B54E8;
    u16 cellX;
    u16 cellZ;
    s16 ox;
    s16 oz;
    s32 baseX;
    s32 baseZ;
    s16 i;
    s16 j;
    u16 x;
    u16 z;
    s32 px;
    s32 pz;
    Unk80020B40_Cell *cell;
    Unk80030328_Face *f;
    Unk80030328_Face *(**draw)();
    Unk80030328_Face *(*drawAll)();

    D_800B56A0 = 0;
    D_800B6594.vx = 0;
    D_800B6594.vz = 0;
    D_800B6594.vy = -D_800B6126;
    func_8002827C(&D_800B6594, &v, &D_800B5A74, &D_800B66BC);
    D_800B5EAC.vx = ((D_800B66BC.vx + 0x3000) & 0x7000) + (D_801981F4.vx & 0xFFF);
    D_800B5EAC.vz = ((D_800B66BC.vz + 0x3000) & 0x7000) + (D_801981F4.vz & 0xFFF);
    D_800B5EAC.vy = D_801981F4.vy;
    ox = D_800B5EAC.vx >> 9;
    oz = D_800B5EAC.vz >> 9;
    func_8002228C();
    func_8001F490();
    func_80084D78(0x100);
    SetFogNear(0x7D00, 0x100);
    if (D_800B5D74 != 0) {
        draw = D_800920A0;
        drawAll = func_80032638;
    } else {
        draw = D_80091F08;
        drawAll = func_8002D358;
    }
    D_800B64A4 = D_80087A40;
    SetRotMatrix(&D_801981D4);
    SetTransMatrix(&D_801981D4);
    cellX = D_801981F4.vx >> 9;
    cellZ = D_801981F4.vz >> 9;
    for (i = -9; i < 9; i++) {
        baseX = ox;
        baseZ = oz;
        x = cellX + i;
        for (j = -9; j < 9; j++) {
            z = cellZ + j;
            D_800B6474 = &((Unk80020B40_Block *)D_800B62C4)[((x >> 3) & 0x3F) + ((z & 0x3F8) << 3)];
            D_800B6094 = D_800B6474->unk6;
            px = (baseX + i) >> 3;
            pz = (baseZ + j) >> 3;
            cell = &D_800B6474->cells[((z & 7) << 3) | (x & 7)];
            D_800B606C = ((z & 7) << 3) + (x & 7);
            if (D_800B6474->unk7 != 0) {
                SetTransMatrix(&D_801F83E4[px + pz * 6]);
                if (cell->unk4 != 0) {
                    func_8004DD0C(x, z, cell);
                }
                f = cell->faces;
                if (f != NULL) {
                    if (cell->unk5 != 0) {
                        f = func_8002D4A8(cell->unk5, f);
                    }
                    if (cell->unk6 != 0) {
                        f = drawAll(cell->unk6, f);
                    }
                    if (cell->unk7 != 0) {
                        do {
                            draw[f->clut & 0x1F](f);
                        } while (!((f++)->clut & 0x80));
                    }
                }
            }
        }
    }
}

extern s16 D_800B66FC[2];

s32 func_80020EEC(VECTOR *pos) {
    s32 dx = pos->vx - D_801981F4.vx;
    s32 dz;
    u8 unused[8];

    D_800B6574.vx = dx;
    D_800B6574.vy = pos->vy - D_801981F4.vy;
    D_800B6574.vz = dz = pos->vz - D_801981F4.vz;
    if (ABS(dz) <= 0x4000 && ABS(dx) <= 0x4000) {
        PushMatrix();
        ApplyMatrix(&D_801981D4, &D_800B6574, &D_801CA274);
        SetRotMatrix(&D_801981D4);
        func_80084978(&D_801981D4, &D_801CA274);
        SetTransMatrix(&D_801981D4);
        D_800B61CC = RotTransPers(&D_800B5A74, (s32 *)D_800B66FC, &D_800B5CFC, &D_800B642C);
        D_800B61F4 = D_800B61CC;
        PopMatrix();
        if (!(D_800B642C & ~0x1FFF) && (u32)(D_800B61CC - 8) <= 0x1768 && (u16)(D_800B66FC[0] + 0x80) <= 0x240 && (u16)(D_800B66FC[1] + 0x80) <= 0x200) {
            return -1;
        }
    }
    D_800B61CC = 0;
    D_800B61F4 = 0;
    return 0;
}

extern MATRIX D_801F832C;
extern MATRIX D_8018CB20;
extern SVECTOR D_800B56C0;
extern VECTOR D_80087AE4;
extern VECTOR D_80087AF4;
extern s16 D_800B669C;
extern s32 D_801FAB9C;

typedef struct Unk800210B8_Face {
    u8 pad0[0x14];
    void (*fn)(struct Unk800210B8_Face *);
    s32 unk18;
} Unk800210B8_Face;

typedef struct {
    SVECTOR *verts;
    s16 nvert;
    s16 nface;
    Unk800210B8_Face faces[1];
} Unk800210B8_Model;

s16 func_800210B8(void *a, VECTOR *pos, s16 *rot) {
    u8 unused[8];
    SVECTOR r;
    SVECTOR r2;
    s32 dx;
    s32 dz;

    if (a == NULL) {
        func_8006B47C();
        D_800B61F4 = -1;
        return 0;
    }
    if ((u32)((u8 *)D_800B63AC - D_800B6334) >= 0xD800 - (s16)(((Unk800210B8_Model *)a)->nface + 20) * 40) {
        D_800B61F4 = -1;
        return 0;
    }
    dx = pos->vx - D_801981F4.vx;
    dz = pos->vz - D_801981F4.vz;
    if (ABS(dx) > 0x4000 || ABS(dz) > 0x4000) {
        D_800B61F4 = -1;
        return 0;
    }
    D_800B6574.vx = dx;
    D_800B6574.vy = pos->vy - D_801981F4.vy;
    D_800B6574.vz = dz;
    PushMatrix();
    ApplyMatrix(&D_801981D4, &D_800B6574, &D_801CA274);
    if (D_800B61A4->unk1A != 0) {
        r2.vx = rot[0];
        r2.vy = rot[1];
        r2.vz = rot[2];
        r2.vy += D_800B5F64 * 24;
        func_8002C880(&r2, &D_801F832C);
        a = (void *)D_801FAB9C;
    } else {
        func_8002C880((SVECTOR *)rot, &D_801F832C);
        if (rot[2] != 0) {
            func_8002C880((SVECTOR *)rot, &D_8018CB20);
        } else {
            r.vy = (-func_80028648(&D_801981F4, pos) - D_800B6126) & 0xFFF;
            if (r.vy > 0x800) {
                if (r.vy > 0x900) {
                    r.vy = 0x900;
                }
            } else if (r.vy < 0x700) {
                r.vy = 0x700;
            }
            r.vx = rot[0];
            r.vy = rot[1] + r.vy;
            r.vz = rot[2];
            func_8002C880(&r, &D_8018CB20);
        }
    }
    MulMatrix0(&D_801981D4, &D_801F832C, &D_801FA428);
    MulMatrix2(&D_801981D4, &D_8018CB20);
    D_801F76D0.vx = pos->vx >> 4;
    D_801F76D0.vz = pos->vz >> 4;
    func_80084978(&D_801F832C, &D_801F76D0);
    if (D_800B61A4->unkA != 0) {
        ScaleMatrix(&D_801FA428, &D_80087AF4);
    } else {
        ScaleMatrix(&D_801FA428, &D_80087AE4);
    }
    SetRotMatrix(&D_801FA428);
    func_80084978(&D_801FA428, &D_801CA274);
    SetTransMatrix(&D_801FA428);
    RotTrans(&D_800B5A74, &D_801F76D0, &D_800B5CFC);
    if (D_801F76D0.vz < -0x1000 || D_801F76D0.vz + 0x1000 > 0x8000) {
        PopMatrix();
        D_800B61F4 = -1;
        return 0;
    }
    RotTransPers(&D_800B56C0, (s32 *)D_800B66FC, &D_800B5CFC, &D_800B642C);
    D_800B61F4 = D_801F76D0.vz >> 2;
    if (D_800B61F4 < 0) {
        D_800B61F4 = 0;
    }
    a = ((Unk800210B8_Model *)a)->faces;
    D_800B669C = 0;
    while (((Unk800210B8_Face *)a)->fn != NULL) {
        ((Unk800210B8_Face *)a)->fn(a);
        a = (Unk800210B8_Face *)a + 1;
    }
    PopMatrix();
    return D_800B61F4;
}

typedef struct {
    SVECTOR *v[4];
    u16 col;
    u16 flags;
    s32 unk14;
    s32 unk18;
} Unk80021518_Face;

typedef struct {
    SVECTOR *verts;
    s16 nvert;
    s16 nface;
    Unk80021518_Face faces[1];
} Unk80021518_Model;

extern MATRIX D_801F832C;
extern void (*D_80092330[])(Unk80021518_Face *f);

void func_80021518(Unk80021518_Face *f, s16 *screen, SVECTOR *rot, u16 scale, s16 flag) {
    VECTOR unused;
    VECTOR sc;
    s16 s = scale;

    if (f == NULL) {
        return;
    }
    if ((u32)((u8 *)D_800B63AC - D_800B6334) >= 0xD800 - (s16)(((Unk80021518_Model *)f)->nface + 20) * 40) {
        return;
    }
    func_80084EA8(screen[0], screen[1]);
    D_801CA274.vx = 0;
    D_801CA274.vy = 0;
    if (flag) {
        D_801CA274.vz = 0x800;
        s = s * 2;
    } else {
        D_801CA274.vz = 0x400;
    }
    sc.vx = (s16)s;
    sc.vy = (s16)s;
    sc.vz = (s16)s;
    PushMatrix();
    func_8002CA84(rot, &D_801F832C);
    ScaleMatrix(&D_801F832C, &sc);
    SetRotMatrix(&D_801F832C);
    f = ((Unk80021518_Model *)f)->faces;
    func_80084978(&D_801FA428, &D_801CA274);
    SetTransMatrix(&D_801FA428);
    D_800B5A7C = flag;
    for (; f->unk14 != 0; f++) {
        if ((f->flags & 0x7F) == 0xC || (f->flags & 0x7F) == 0xD) {
            continue;
        }
        D_80092330[f->flags & 0x3F](f);
    }
    D_800B5A7C = 0;
    func_80072E40();
    PopMatrix();
}

extern s32 **D_800B6104;
extern void (*D_80091E98[])(void *);

typedef struct {
    SVECTOR *v[4];
    u16 unk10;
    u16 flags;
} Unk80021704_Face;

void func_80021704(s16 idx, s32 draw, VECTOR *pos) {
    Unk80021704_Face *f;

    if (draw) {
        D_800B6574.vx = pos->vx - D_801981F4.vx;
        D_800B6574.vy = pos->vy - D_801981F4.vy;
        D_800B6574.vz = pos->vz - D_801981F4.vz;
        PushMatrix();
        ApplyMatrix(&D_801981D4, &D_800B6574, &D_801CA274);
        SetRotMatrix(&D_801981D4);
        func_80084978(&D_801FA428, &D_801CA274);
        SetTransMatrix(&D_801FA428);
        f = (Unk80021704_Face *)D_800B6104[idx];
        if (f != (Unk80021704_Face *)-1) {
            do {
                D_80091E98[f->flags & 0x1F](f);
            } while (!((f++)->flags & 0x80));
        }
        PopMatrix();
    }
}

extern VECTOR D_80086BD8;

extern void func_80038140(Unk80021854_Prim *p, s16 z);

s32 func_80021854(Unk80021854_Prim *p, VECTOR *pos, SVECTOR *ang) {
    s16 sxy[2];
    VECTOR scale = D_80086BD8;
    MATRIX m;
    SVECTOR rot;

    if (D_800B61A4->unk1A != 0) {
        return 0;
    }
    if ((u8 *)D_800B63AC - D_800B6334 > 0xD66FU) {
        return 0;
    }
    PushMatrix();
    D_800B6574.vx = pos->vx - D_801981F4.vx;
    D_800B6574.vy = pos->vy - D_801981F4.vy;
    D_800B6574.vz = pos->vz - D_801981F4.vz;
    ApplyMatrix(&D_801981D4, &D_800B6574, &D_801CA274);
    rot.vx = 0;
    rot.vz = 0;
    rot.vy = D_800B56AC * 500;
    func_8002C880(ang, &m);
    MulMatrix2(&D_801981D4, &m);
    func_8002CA84(&rot, &D_801FA428);
    MulMatrix2(&m, &D_801FA428);
    ScaleMatrix(&D_801FA428, &scale);
    SetRotMatrix(&D_801FA428);
    func_80084978(&D_801FA428, &D_801CA274);
    SetTransMatrix(&D_801FA428);
    D_800B61CC = RotTransPers(&D_800B5A74, (s32 *)sxy, &D_800B5CFC, &D_800B642C);
    if ((D_800B642C & ~0x1FFF) || D_800B61CC < 0x20 || D_800B61CC >= 0x1771 || sxy[0] < -0x50 || sxy[0] > 0x190 || sxy[1] < -0x50 || sxy[1] > 0x190) {
        PopMatrix();
        return -1;
    }
    p = (Unk80021854_Prim *)((u8 *)p + 8);
    while (p->unk14 != 0) {
        func_80038140(p, D_800B61CC >> 3);
        p++;
    }
    PopMatrix();
    return 0;
}

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
    SVECTOR rot;
    VECTOR size;
} Unk80021AFC;

extern u16 D_800B5730;
extern s16 D_800B5D74;
extern s32 D_800B6014;
extern s32 D_800B601C;
extern s32 D_800B602C;
extern s32 D_800B6034;
extern void func_80083C88(s32 *sz0, s32 *sz1, s32 *sz2, s32 *sz3);

void func_80021AFC(void *p) {
    POLY_FT4 *prim = D_800B63AC;
    POLY_FT4 *next = prim + 1;
    SVECTOR a;
    SVECTOR b;
    SVECTOR v[4];
    u16 *tex;
    s16 h;
    s16 c;
    s16 scale;
    s32 z;

    if (D_800B61A4->unk1A != 0 || D_800B61A4->unk6 < 0x400 || D_800B5D74 != 0 || (u8 *)prim - D_800B6334 > 0xD7FDU) {
        D_800B5730 = 0x5578;
        return;
    }
    a.vx = ((Unk80021AFC *)p)->size.vx >> 12;
    a.vz = ((Unk80021AFC *)p)->size.vz >> 12;
    a.vy = 0;
    b.vx = ((Unk80021AFC *)p)->size.vx >> 12;
    b.vz = ((Unk80021AFC *)p)->size.vz >> 12;
    h = ((Unk80021AFC *)p)->pos.vy - func_80028BF0(&((Unk80021AFC *)p)->pos);
    if (h > 0x800) {
        D_800B5730 = 0x5578;
        return;
    }
    c = func_80071B7C(200, 0, h * 2);
    scale = func_80071B7C(0x10CC, 0x400, h * 2);
    b.vx = b.vx * scale >> 12;
    b.vz = b.vz * scale >> 12;
    v[3].vx = v[2].vx = -b.vx;
    v[1].vx = v[0].vx = b.vx;
    v[0].vy = v[2].vy = 0;
    v[1].vy = v[3].vy = 0;
    v[0].vz = v[2].vz = -b.vz;
    v[1].vz = v[3].vz = b.vz;
    D_800B6574.vx = ((Unk80021AFC *)p)->pos.vx - D_801981F4.vx;
    D_800B6574.vy = func_80028BF0(&((Unk80021AFC *)p)->pos) - D_801981F4.vy;
    D_800B6574.vz = ((Unk80021AFC *)p)->pos.vz - D_801981F4.vz;
    D_800B6594.vx = 0;
    D_800B6594.vz = 0;
    D_800B6594.vy = ((Unk80021AFC *)p)->rot.vy;
    PushMatrix();
    func_8002C880(&D_800B6594, &D_801FA428);
    ApplyMatrix(&D_801981D4, &D_800B6574, &D_801CA274);
    MulMatrix2(&D_801981D4, &D_801FA428);
    SetRotMatrix(&D_801FA428);
    func_80084978(&D_801FA428, &D_801CA274);
    SetTransMatrix(&D_801FA428);
    z = D_800B61CC = RotTransPers4(&v[0], &v[1], &v[2], &v[3], (s32 *)&prim->x0, (s32 *)&prim->x1, (s32 *)&next->x0, (s32 *)&next->x1, &D_800B5CFC, &D_800B642C);
    if ((D_800B642C & ~0x1FFF) || z > 0x800) {
        PopMatrix();
        D_800B5730 = 0x5578;
        return;
    }
    prim->x2 = next->x2 = (u32)(prim->x0 + next->x0) >> 1;
    prim->y2 = next->y2 = (u32)(prim->y0 + next->y0) >> 1;
    prim->x3 = next->x3 = (u32)(prim->x1 + next->x1) >> 1;
    prim->y3 = next->y3 = (u32)(prim->y1 + next->y1) >> 1;
    func_80083C88(&D_800B6014, &D_800B601C, &D_800B602C, &D_800B6034);
    tex = (u16 *)((u8 *)D_8018CDD4 + D_800B5730);
    *(u32 *)&prim->u0 = ((u32 *)tex)[0];
    *(u32 *)&prim->u1 = ((u32 *)tex)[3];
    *(u16 *)&prim->u2 = tex[4];
    *(u16 *)&prim->u3 = tex[5];
    *(u32 *)&next->u0 = ((u32 *)tex)[0];
    *(u32 *)&next->u1 = ((u32 *)tex)[3];
    *(u16 *)&next->u2 = tex[4];
    *(u16 *)&next->u3 = tex[5];
    SetPolyFT4(prim);
    SetPolyFT4(next);
    SetShadeTex(prim, 0);
    SetShadeTex(next, 0);
    prim->r0 = c;
    prim->g0 = c;
    prim->b0 = c;
    next->r0 = c;
    next->g0 = c;
    next->b0 = c;
    SetSemiTrans(prim, 1);
    SetSemiTrans(next, 1);
    AddPrim(D_800B62CC + 0x3FA, prim);
    AddPrim(D_800B62CC + 0x3FA, next++);
    D_800B5730 = 0x5578;
    D_800B63AC = next;
    PopMatrix();
}

void func_80021FC4(void) {
    Unk80021FC4_Src *src = (Unk80021FC4_Src *)D_801F80B0[3]->vals;
    Unk80021FC4 *p = (Unk80021FC4 *)D_800B604C->vals;
    VECTOR v;

    v.vx = src->pos.vx;
    v.vy = src->pos.vy;
    v.vz = src->pos.vz;
    func_80028310(&p->rot, &p->vel, &v, &D_801981F4);
    p->vel.vz -= D_800B56A2 * 16;
    p->rot.vy += D_800B56A2 * 3;
    D_801981F4.vy = (s16)func_80028BF0(&D_801981F4) + p->unk72;
    p->unk72 = func_8002881C(p->unk72, 0x200, D_800B56A2 * 10);
    func_8002924C(&v, &D_801981F4, &D_800B6124);
    func_800221C8();
    func_8001F86C();
}

typedef struct {
    u8 pad0[0x1C];
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    s16 pad22;
    s16 unk24;
    s16 unk26;
    s16 unk28;
    s16 pad2A;
    struct Task *unk2C;
    u8 pad30[0x3A];
    s16 unk6A;
    s16 pad6C;
    s16 unk6E;
    s16 unk70;
    s16 unk72;
} Unk800220D0;

void func_80021FC4(void);

void func_800220D0(void) {
    Unk800220D0 *p = (Unk800220D0 *)D_801F80B0[0]->vals;

    D_801F80B0[0]->saved = D_801F80B0[0]->func;
    D_801F80B0[0]->func = func_80021FC4;
    p->unk6A = 0x20;
    p->unk1C = 0;
    p->unk20 = 0;
    p->unk1E = func_80074910(0x1000);
    p->unk70 = 0;
    p->unk72 = 0x3FF;
    p->unk24 = 0;
    p->unk26 = 0;
    p->unk28 = -0x400;
    p->unk6E = 0x3C;
    p->unk2C = D_800B604C;
}

void func_80022160(void) {
    D_801981F4.vx = 0;
    D_801981F4.vy = 0;
    D_801981F4.vz = 0;
    D_800B5EAC.vx = 0;
    D_800B5EAC.vy = 0;
    D_800B5EAC.vz = 0;
    D_800B6124.vx = 0;
    D_800B6124.vy = 0;
    D_800B6124.vz = 0;
    func_800221C8();
}

void func_800221C8(void) {
    u8 unused[32];

    D_800B6574.vx = -D_801981F4.vx;
    D_800B6574.vy = -D_801981F4.vy;
    D_800B6574.vz = -D_801981F4.vz;
    func_8002CA84(&D_800B6124, &D_801981D4);
    ApplyMatrix(&D_801981D4, &D_800B6574, &D_801CA274);
    func_80084978(&D_801981D4, &D_801CA274);
    SetRotMatrix(&D_801981D4);
    SetTransMatrix(&D_801981D4);
}

extern void func_80028028(MATRIX *m);

void func_8002228C(void) {
    u8 unused[32];

    D_800B6574.vx = -D_800B5EAC.vx;
    D_800B6574.vy = -D_800B5EAC.vy;
    D_800B6574.vz = -D_800B5EAC.vz;
    func_8002CA84(&D_800B6124, &D_801981D4);
    ApplyMatrix(&D_801981D4, &D_800B6574, &D_801CA274);
    func_80084978(&D_801981D4, &D_801CA274);
    func_80028028(&D_801981D4);
    SetRotMatrix(&D_801981D4);
    SetTransMatrix(&D_801981D4);
}

void func_80022360(void) {
    VECTOR *pos = (VECTOR *)D_801F80B0[0]->vals;

    if ((D_800B604C->args[0] += D_800B56A2) >= 0x79) {
        D_801F80B0[0]->func = func_80023310;
    } else {
        func_8002924C(&D_800B659C->pos, pos, &D_800B6124);
        D_801981F4.vx = pos->vx;
        D_801981F4.vy = pos->vy;
        D_801981F4.vz = pos->vz;
        func_800221C8();
        func_8001F86C();
        D_800B659C->unk196 = -1;
    }
    if (func_80028A48(&D_800B659C->pos, &D_801981F4) < 0x100) {
        D_800B604C->args[0] = 200;
    }
}

void func_8002246C(void) {
    u8 pad[16];
    SVECTOR unused = {0, 0, 800};

    D_800B604C->func = func_80022360;
}

typedef struct {
    u8 pad0[0x1C];
    SVECTOR rot;
} Unk800224B4;

extern s16 func_80022B38(VECTOR *a, VECTOR *b);

void func_800224B4(void) {
    Unk800224B4 *v = (Unk800224B4 *)D_800B604C->vals;
    VECTOR unused;
    SVECTOR s;

    s.vz = 0x400;
    s.vx = 0;
    s.vy = 0;
    func_80028310(&v->rot, &s, &D_800B659C->pos, &D_801981F4);
    D_801981F4.vy += D_800B604C->args[0] * 8;
    if (func_80022B38(&D_801981F4, &D_800B659C->pos) == 0) {
        func_80022360();
        D_800B604C->func = func_80022360;
        return;
    }
    v->rot.vy += D_800B56A2 * 16;
    func_8002924C(&D_800B659C->pos, &D_801981F4, &D_800B6124);
    D_800B659C->unk196 = -1;
    func_800221C8();
    func_8001F86C();
    if ((D_800B604C->args[0] += D_800B56A2) >= 0x47) {
        D_800B604C->func = func_80022360;
    }
}

typedef struct {
    u8 pad0[0x196];
    s16 unk196;
} Unk80022604_Obj;

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
} Unk80022604;

void func_80022604(void) {
    SVECTOR rot;
    VECTOR v;
    Unk80022604 *p;

    if (D_801F80B0[23] != NULL) {
        p = (Unk80022604 *)D_801F80B0[23]->vals;
        D_801981F4.vy = p->pos.vy + 0x200;
        D_801981F4.vx = p->pos.vx + 0x100;
        D_801981F4.vz = p->pos.vz - 0x800;
        func_8002924C(&p->pos, &D_801981F4, &D_800B6124);
    }
    if (D_801F80B0[3] != NULL) {
        ((Unk80022604_Obj *)D_801F80B0[3]->vals)->unk196 = -1;
    }
    func_800221C8();
    func_8001F86C();
}

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
} Unk800226B4_T;

typedef struct {
    u8 pad0[0x1C];
    SVECTOR rot;
} Unk800226B4;

void func_800226B4(void) {
    VECTOR unused;
    SVECTOR v;
    Unk800226B4 *p = (Unk800226B4 *)D_800B604C->vals;
    Unk800226B4_T *t = (Unk800226B4_T *)D_801F80B0[9]->vals;

    v.vz = 0x800;
    v.vx = 0;
    v.vy = 0x140;
    func_80028310(&p->rot, &v, &t->pos, &D_801981F4);
    p->rot.vy += D_800B56A2 * 16;
    func_8002924C(&t->pos, &D_801981F4, &D_800B6124);
    D_800B659C->unk196 = -1;
    func_800221C8();
    func_8001F86C();
}

typedef struct {
    VECTOR pos;
    u8 pad10[0xC];
    SVECTOR rot;
} Unk8002276C;

void func_8002276C(void) {
    SVECTOR v = { 0, 0, 0x1000 };
    s32 n;
    VECTOR a;
    VECTOR b;
    Unk8002276C *p = (Unk8002276C *)D_801F80B0[0]->vals;

    p->rot.vy = D_800B659C->unk22 + 0x800;
    p->rot.vx = 0;
    p->rot.vz = 0;
    n = D_800B659C->unkA4 + D_800B659C->unkA8;
    D_800B6594.vx = 0;
    v.vz = (abs(n) >> 5) * 130;
    D_800B6594.vy = *(s16 *)((u8 *)D_800B659C + 0x1E2);
    D_800B6594.vz = 0;
    func_80028310(&D_800B6594, &v, &D_800B659C->pos, &a);
    v.vx = func_80074910(0x1000) - 0x800;
    func_80028310(&D_800B6594, &v, &D_800B659C->pos, &b);
    a.vy = (s16)func_80028BF0(&a) + 0x80;
    b.vy = (s16)func_80028BF0(&b) + 0x80;
    if (func_80022B38(&b, &D_800B659C->pos) && abs(b.vy - D_800B659C->pos.vy) < 0x200) {
        p->pos.vx = b.vx;
        p->pos.vy = b.vy;
        p->pos.vz = b.vz;
    } else if (func_80022B38(&a, &D_800B659C->pos) && abs(a.vy - D_800B659C->pos.vy) < 0x200) {
        p->pos.vx = a.vx;
        p->pos.vy = a.vy;
        p->pos.vz = a.vz;
    } else {
        return;
    }
    D_801F80B0[0]->func = func_800224B4;
    D_801F80B0[0]->args[0] = 0;
}

typedef struct {
    VECTOR pos;
    SVECTOR rot;
    u8 pad18[0x68];
    SVECTOR aim;
} Unk800229C4;

extern VECTOR D_800915D4;

void func_800229C4(Unk800229C4 *v, Unk800B659C *t) {
    s32 a;

    D_800B54FC.vz = -(D_800B659C->unk30 >> 12) - 600;
    D_800B54FC.vy = (D_800B659C->unk2C >> 12) + 100;
    v->aim.vy -= ((s16)((v->aim.vy - t->unk22) << 4) >> 4) / 8;
    func_80028310(&v->aim, &D_800B54FC, &t->pos, &v->pos);
    t->pos.vy += 200;
    if (func_80022B38(&v->pos, &t->pos)) {
        D_800915D4.vx = v->pos.vx;
        D_800915D4.vy = v->pos.vy;
        D_800915D4.vz = v->pos.vz;
    } else {
        v->pos.vx = D_800915D4.vx;
        v->pos.vy = D_800915D4.vy;
        v->pos.vz = D_800915D4.vz;
    }
    func_8002924C(&t->pos, &v->pos, &v->rot);
    t->pos.vy -= 200;
    a = func_80028648(&t->pos, &v->pos) & 0xFFF;
    if (a != -1) {
        v->rot.vy = -a;
    }
}

extern VECTOR D_801F76D0;

s16 func_80022B38(VECTOR *a, VECTOR *b) {
    SVECTOR d;
    s16 n;

    d.vx = (b->vx - a->vx) >> 3;
    d.vy = (b->vy - a->vy) >> 3;
    d.vz = (b->vz - a->vz) >> 3;
    n = 9;
    D_801F76D0.vx = a->vx - d.vx;
    D_801F76D0.vy = a->vy - d.vy;
    D_801F76D0.vz = a->vz - d.vz;
    while (n--) {
        if (D_801F76D0.vy < (s16)func_80028BF0(&D_801F76D0)) {
            return 0;
        }
        D_801F76D0.vx += d.vx;
        D_801F76D0.vy += d.vy;
        D_801F76D0.vz += d.vz;
    }
    return -1;
}

typedef struct {
    u8 pad0[8];
    s16 unk8;
    u8 padA[6];
    VECTOR pos;
    SVECTOR rot;
    u8 pad28[8];
    s32 unk30;
    u8 pad34[0x78];
    SVECTOR unkAC;
    u8 padB4[0xE2];
    s16 unk196;
} Unk80022C50_T;

typedef struct {
    VECTOR pos;
    SVECTOR rot;
    u8 pad18[0x60];
    s16 unk78;
    s16 unk7A;
    s16 unk7C;
} Unk80022C50;

extern VECTOR D_801F76D0;
extern s16 D_800B613C;
extern s16 D_800B5FE4;
extern u16 D_800B60A4;
extern s16 D_800B66DC;
extern s32 D_801F80E4;
extern s32 D_800B6228;
s32 func_80028868(s32 value, s32 target, s32 step);
void func_8001F9C0(void);
void func_8001F86C(void);
void func_8006DE64(void);

void func_80022C50(void) {
    Unk80022C50_T *t = (Unk80022C50_T *)((struct Task *)D_801F80E4)->vals;
    Unk80022C50 *v = (Unk80022C50 *)D_800B604C->vals;
    Unk80092480 *row = &D_80092480[t->unk8];
    SVECTOR a = { 0, 0, -1400, 0 };
    SVECTOR b;
    SVECTOR c;
    SVECTOR d;
    s16 n;
    s16 ang;

    c.vx = 0;
    c.vy = 400;
    c.vz = 0x400;
    b.vx = 0;
    b.vy = 0x5F0;
    b.vz = 0x1010;
    if (D_800B613C == 7) {
        t->unk196 = -1;
        D_801981F4.vx = t->pos.vx;
        D_801981F4.vy = t->pos.vy + 2400;
        D_801981F4.vz = t->pos.vz;
        D_800B6124.vx = -0x400;
        D_800B6124.vz = 0;
        D_800B6124.vy = -D_800B659C->unk22;
        func_800221C8();
        func_8001F9C0();
        return;
    }
    func_80028310(&t->rot, &a, &t->pos, &D_801F76D0);
    t->unk196 = -1;
    if (D_800B61A4->unk0 == 6) {
        func_800229C4((Unk800229C4 *)v, (Unk800B659C *)t);
        D_800B60A4 = v->rot.vy;
    } else if (D_800B61A4->unk0 == 7) {
        n = 7;
        do {
            D_800B6594.vx = 0;
            D_800B6594.vz = 0;
            D_800B5FE4 += D_800B56A2;
            D_800B6594.vy = D_800B5FE4 * 4;
            func_80028310(&D_800B6594, &c, &t->pos, &v->pos);
            if (func_80022B38(&v->pos, &D_800B659C->pos)) {
                break;
            }
            D_800B5FE4 = func_80074910(0x1000);
            if (n == 0) {
                D_800B61A4->unk0 = 5;
            }
        } while (n--);
        func_8002924C(&t->pos, &v->pos, &v->rot);
        if (*(volatile s32 *)&D_800B6228 & D_800972F4[3]) {
            c.vz += 0x10;
        }
        if (*(volatile s32 *)&D_800B6228 & D_800972F4[2]) {
            c.vz -= 0x10;
        }
        if (*(volatile s32 *)&D_800B6228 & D_800972F4[0]) {
            c.vy += 0x10;
        }
        if (*(volatile s32 *)&D_800B6228 & D_800972F4[1]) {
            c.vy -= 0x10;
        }
        D_800B60A4 = v->rot.vy;
    } else if (D_800B61A4->unk0 == 8) {
        ang = v->unk7C - 0x800;
        ang -= D_800B659C->unk22;
        ang = (s16)(ang << 4) >> 4;
        if (ABS(ang) > 0x200) {
            v->unk7C = D_800B659C->unk22 + 0x800;
        }
        if ((s16)((v->unk78 - v->unk7C) << 4) >> 4 > 0) {
            v->unk7A -= 2;
        } else {
            v->unk7A += 2;
        }
        if (v->unk7A > 0x20) {
            v->unk7A = 0x20;
        }
        if (v->unk7A < -0x20) {
            v->unk7A = -0x20;
        }
        v->unk78 += v->unk7A;
        v->unk78 = func_80028868(v->unk78, v->unk7C, 8);
        D_800B6594.vx = 0;
        D_800B6594.vy = v->unk78;
        D_800B6594.vz = 0;
        func_80028310(&D_800B6594, &b, &t->pos, &v->pos);
        func_8002924C(&t->pos, &v->pos, &v->rot);
        D_800B60A4 = v->rot.vy;
    } else if (D_800B61A4->unk0 == 5) {
        t->unk196 = 0;
        d.vx = 0;
        d.vz = (t->unk30 >> 12) - 300;
        if (D_800B66DC == 12) {
            d.vy = 300;
        } else {
            d.vy = row->unk56;
        }
        func_80028310(&t->unkAC, &d, &t->pos, &v->pos);
        v->rot.vz = -t->unkAC.vz;
        v->rot.vx = -t->unkAC.vx;
        D_800B60A4 = v->rot.vy = -t->rot.vy;
    }
    D_801981F4.vx = v->pos.vx;
    D_801981F4.vy = v->pos.vy;
    D_801981F4.vz = v->pos.vz;
    D_800B6124.vx = v->rot.vx;
    D_800B6124.vy = v->rot.vy;
    D_800B6124.vz = v->rot.vz;
    func_800221C8();
    if (D_800B613C != 5) {
        func_8001F86C();
        func_8006DE64();
    }
}

void func_800231A8(void) {
    Unk800B61A4 *p = D_800B61A4;
    s16 max = 8;

    p->unk0++;
    if (p->unkC != 0) {
        max = 9;
    }
    if (p->unk0 == max) {
        p->unk0 = 5;
    }
}

typedef struct {
    s32 unk0;
    u8 pad4[0x14];
    void (*unk18)();
    u8 pad1C[0x4A];
    s16 unk66;
    u8 pad68[0x16];
    s16 unk7E;
} Unk800231EC;

extern s32 D_801F80E4;
extern char *D_800915D0[];
extern u8 D_800B56D4[];

void func_800231EC(void) {
    Unk800231EC *p = (Unk800231EC *)D_800B604C->vals;
    s16 y;

    if (D_801F80E4 != 0) {
        if (p->unk7E != 0) {
            p->unk7E--;
            y = 0xE6;
            if (D_800B6614->unk178A != 0) {
                y = 0xD0;
            }
            func_800758C0(0xF0, y, func_80077DC8(D_800915D0[D_800B61A4->unk0]), 0x708, 0x320, D_800B56D4, D_800B56D4);
        }
        if (D_800972FC & ((volatile s32 *)D_800B64FC)[0]) {
            func_800231A8();
            p->unk7E = 30;
            p->unk0 += 5000;
        }
        p->unk66++;
        p->unk18();
    }
}

typedef struct {
    u8 pad0[0x18];
    void (*unk18)(void);
    u8 pad1C[0x4A];
    s16 unk66;
    u8 pad68[0xE];
    s16 unk76;
    u8 pad78[8];
    s16 unk80;
    s16 unk82;
    s16 unk84;
} Unk80023310;

void func_80022C50(void);
void func_800231EC(void);

void func_80023310(void) {
    Unk80023310 *d = (Unk80023310 *)D_800B604C->vals;

    d->unk80 = 0;
    d->unk84 = 0;
    d->unk82 = 0;
    d->unk76 = 1;
    d->unk18 = func_80022C50;
    d->unk66 = 0;
    func_800231EC();
    func_800221C8();
    D_800B604C->func = func_800231EC;
}

typedef struct {
    u8 pad0[0x68];
    VECTOR unk68;
    u8 pad78[0x34];
    s16 unkAC;
    s16 unkAE;
} Unk80023374;

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
} Unk80023374_T;

extern VECTOR D_801F83D4;

s32 func_80028B58(VECTOR *v);
void func_8001F86C(void);

void func_80023374(void) {
    Unk80023374_T *t = (Unk80023374_T *)D_801F80B0[3]->vals;
    Unk80023374 *p = (Unk80023374 *)D_801F80B0[9]->vals;
    SVECTOR v = { 0, 0, 0x400 };
    s16 h;
    s32 len;

    p->unkAE++;
    h = 0x200 - ((p->unk68.vy >> 8) - t->pos.vy);
    v.vx = 0;
    v.vy = 0;
    v.vz = 0x400;
    D_800B6594.vz = 0;
    D_800B6594.vx = 0;
    D_800B6594.vy = h;
    func_80028310(&D_800B6594, &v, &t->pos, &D_801981F4);
    D_801981F4.vy += h * 4;
    D_801F83D4.vx = p->unk68.vx >> 8;
    D_801F83D4.vy = p->unk68.vy >> 8;
    D_801F83D4.vz = p->unk68.vz >> 8;
    D_801F76D0.vx = t->pos.vx - D_801F83D4.vx;
    D_801F76D0.vy = t->pos.vy - D_801F83D4.vy;
    D_801F76D0.vz = t->pos.vz - D_801F83D4.vz;
    len = func_80028B58(&D_801F76D0);
    if (len == 0) {
        return;
    }
    D_801981F4.vx = D_801F76D0.vx * -1000 / len + D_801F83D4.vx;
    D_801981F4.vz = D_801F76D0.vz * -1000 / len + D_801F83D4.vz;
    D_801981F4.vy = D_801F76D0.vy * -1000 / len + D_801F83D4.vy;
    D_801981F4.vy = p->unkAC + t->pos.vy + 0x40;
    p->unkAC = func_8002881C(p->unkAC, 0x100, 8);
    D_801F76D0.vx = t->pos.vx;
    D_801F76D0.vy = t->pos.vy;
    D_801F76D0.vz = t->pos.vz;
    func_8002924C(&D_801F76D0, &D_801981F4, &D_800B6124);
    func_800221C8();
    func_8001F86C();
    func_8006DE64();
}

typedef struct {
    u8 pad0[0x10];
    VECTOR unk10;
    SVECTOR unk20;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    u8 pad34[0x34];
    VECTOR unk68;
    SVECTOR unk78;
    SVECTOR unk80;
    SVECTOR unk88;
    SVECTOR unk90;
    SVECTOR unk98;
    s16 unkA0;
    s16 unkA2;
    s16 unkA4;
    s16 padA6;
    s32 unkA8;
    s16 unkAC;
    s16 unkAE;
    SVECTOR unkB0;
    s16 unkB8;
    s16 unkBA;
} Unk80023694;

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
} Unk80023694_T;

extern s16 D_800B631C;

s16 func_80074910(s32);
void func_8002391C(void);
void func_8002827C(SVECTOR *rot, SVECTOR *v, SVECTOR *base, SVECTOR *out);

void func_80023694(void) {
    Unk80023694_T *t = (Unk80023694_T *)D_801F80B0[3]->vals;
    Unk80023694 *p = (Unk80023694 *)D_800B604C->vals;
    SVECTOR v = { 200, 0, 0x3000 };

    D_800B659C->unk1AA = -1;
    p->unkB8 = 0x3000;
    p->unkB0.vy = D_800B6134;
    if (D_800B631C != 0) {
        p->unkB0.vy = 0x800;
    }
    p->unkB0.vz = 0;
    p->unkB0.vx = 0;
    p->unk78.vx = 0x100;
    p->unk78.vz = 0;
    p->unk80.vx = 0;
    p->unk80.vz = 0;
    p->unk88.vx = 0;
    p->unk88.vy = 0;
    p->unk88.vz = 0x7800;
    p->unk90.vx = 0;
    p->unk90.vy = 0;
    p->unk90.vz = 0x7800;
    p->unk78.vy = p->unkB0.vy + 0x800;
    p->unk80.vy = p->unkB0.vy + 0x800;
    func_8002827C(&p->unk80, &p->unk90, &D_800B5A74, &p->unk90);
    func_80028310(&p->unkB0, &v, &t->pos, &D_801F76D0);
    p->unk68.vx = D_801F76D0.vx << 8;
    p->unk68.vz = D_801F76D0.vz << 8;
    p->unk68.vy = (t->pos.vy + 0x8C8) << 8;
    if (D_800B631C != 0) {
        p->unk68.vx -= 0x100000;
        p->unk68.vz = 0x2580000;
    }
    p->unkAE = 0;
    p->unkAC = 0x400;
    D_801981F4.vy = t->pos.vy + 0x100;
    p->unk98.vx = func_80074910(0xFFF);
    p->unk98.vy = func_80074910(0xFFF);
    p->unk98.vz = func_80074910(0xFFF);
    p->unkA0 = 0;
    p->unk98.pad = 0;
    p->unkA8 = ((s16)func_80028BF0(&t->pos) + 400) << 8;
    p->unkA2 = 0;
    p->unkA4 = 0;
    p->unk28 = 0x12C000;
    p->unk30 = 0x2BC000;
    D_8018CC68.unk0 = 0;
    D_8018CC68.unk2 = 0;
    D_8018CC68.unk4 = 0;
    D_8018CC68.unk12 = 0x3FFF;
    D_8018CC68.unk6 = 0x1000;
    D_8018CC68.unk16 = 0;
    D_8018CC68.unk8 = 0x29;
    p->unkBA = func_800691E8(&D_8018CC68, func_8006738C);
    D_801F80B0[9] = D_800B604C;
    D_800B604C->func = func_8002391C;
}

typedef struct {
    u8 pad0[0x90];
    VECTOR pos;
    u8 padA0[0x118];
    SVECTOR ang;
} Unk8002391C_Child;

extern s16 D_80094174[];
extern SVECTOR D_800B5A74;
extern s32 D_800B56AC;
extern s16 D_800B56AA;
extern s16 D_800B5DE4;
extern s16 D_800B5DEC;
extern s32 D_800B5CE0;
extern s32 D_800B5F2C;
extern s32 func_80028A48(VECTOR *a, VECTOR *b);
void func_80024088(void);
void func_80024150(void);

void func_8002391C(void) {
    Unk80023694_T *t = (Unk80023694_T *)D_801F80B0[3]->vals;
    Unk80023694 *p = (Unk80023694 *)D_800B604C->vals;
    SVECTOR a = { 0, 500, 0x154 };
    SVECTOR b = { 0, 0, 0x7800 };
    VECTOR out;
    VECTOR pos;
    SVECTOR v = { 0, 0, 0x200 };
    s16 hidden;
    s16 step;
    Unk8002391C_Child *q;

    D_800B6594.vx = p->unk78.vx + (D_80094174[p->unk98.vx] >> 6);
    D_800B6594.vy = p->unk78.vy + (D_80094174[p->unk98.vy] >> 6);
    D_800B6594.vz = p->unk78.vz + (D_80094174[p->unk98.vz] >> 6);
    pos.vx = (D_80094174[p->unk98.vy] + p->unk68.vx) >> 8;
    pos.vy = (D_80094174[p->unk98.vz] + p->unk68.vy) >> 8;
    pos.vz = (D_80094174[p->unk98.vx] + p->unk68.vz) >> 8;
    func_80066730(&pos, D_800B6594.vy, p->unkBA);
    if (!(D_800B56AC & 0xF)) {
        D_800B5DE4 = 2;
    } else {
        D_800B5DE4 = 0;
    }
    D_800B5DEC = 0;
    hidden = func_800210B8((void *)D_800B5CE0, &pos, (s16 *)&D_800B6594) == 0;
    if (!hidden) {
        func_800283A4(&D_800B6594, &a, &pos, &out);
        func_8006A7A4(&out);
        func_80021854((Unk80021854_Prim *)D_800B5F2C, &out, &D_800B6594);
        p->unk10.vx = out.vx;
        p->unk10.vy = out.vy;
        p->unk10.vz = out.vz;
        p->unk20.vx = D_800B6594.vx;
        p->unk20.vy = D_800B6594.vy;
        p->unk20.vz = D_800B6594.vz;
        D_800B5730 = 0x6388;
        func_80021AFC(p);
    }
    if (D_800B56A2 == 0) {
        return;
    }
    p->unk98.vx = (p->unk98.vx + 30) & 0xFFF;
    p->unk98.vy = (p->unk98.vy + 36) & 0xFFF;
    p->unk98.vz = (p->unk98.vz + 50) & 0xFFF;
    func_8002827C(&p->unk80, &p->unk88, &D_800B5A74, &D_800B6594);
    func_8002827C(&p->unkB0, &v, &D_800B5A74, &v);
    p->unk90.vx = func_8002881C(p->unk90.vx, D_800B6594.vx, func_80028CEC(v.vx));
    p->unk90.vz = func_8002881C(p->unk90.vz, D_800B6594.vz, func_80028CEC(v.vz));
    p->unk68.vy = func_8002881C(p->unk68.vy, p->unkA8, 400);
    p->unk68.vx += p->unk90.vx;
    p->unk68.vz += p->unk90.vz;
    D_801F76D0.vx = p->unk68.vx >> 8;
    D_801F76D0.vy = p->unk68.vy >> 8;
    D_801F76D0.vz = p->unk68.vz >> 8;
    if (func_80028A48(&t->pos, &D_801F76D0) < 2400 && D_800B631C == 0) {
        p->unkA0 = -1;
    }
    if (p->unk68.vy == p->unkA8 && p->unk98.pad == 0 && p->unk88.vz == 0) {
        p->unk98.pad = 1;
        q = (Unk8002391C_Child *)func_80072374(func_80024150, 0x1C0)->vals;
        q->pos.vx = p->unk68.vx >> 8;
        q->pos.vy = p->unk68.vy >> 8;
        q->pos.vz = p->unk68.vz >> 8;
        q->ang.vy = p->unk78.vy;
        q->ang.vx = 0;
        q->ang.vz = 0;
        D_801F80B0[9] = NULL;
    }
    if (p->unk98.pad != 0) {
        if (p->unk98.pad++ > 20) {
            p->unk78.vx = func_80028868(p->unk78.vx, 0x80, 12);
            p->unkA4 = func_8002881C(p->unkA4, 0x1000, 0x100);
            p->unk68.vy = func_8002881C(p->unk68.vy, p->unkA8 + 0x80000, p->unkA4);
            func_8002827C(&p->unk78, &b, &D_800B5A74, &D_800B6594);
            p->unk90.vz = func_8002881C(p->unk90.vz, D_800B6594.vz, 0x300);
            p->unk90.vx = func_8002881C(p->unk90.vx, D_800B6594.vx, 0x300);
            p->unk68.vx += p->unk90.vx * 2;
            p->unk68.vz += p->unk90.vz * 2;
            if (hidden && func_80028A48(&pos, &D_801981F4) > 0x2000) {
                func_80054CE4(p->unkBA);
                func_800728A4();
                return;
            }
        }
    } else {
        D_801981F4.vx = p->unk68.vx >> 8;
        D_801981F4.vy = p->unk68.vy >> 8;
        D_801981F4.vz = p->unk68.vz >> 8;
        if (p->unkA0 != 0) {
            if (func_80028CEC((s16)(p->unk80.vy - p->unkB0.vy) << 20 >> 20) > 0x80) {
                p->unkA2 = func_8002881C(p->unkA2, 0x20, 2);
            } else {
                p->unkA2 = func_8002881C(p->unkA2, 0, 2);
            }
            p->unk80.vy = func_80028868(p->unk80.vy, p->unkB0.vy, p->unkA2);
            p->unk78.vy = func_80028868(p->unk78.vy, p->unkB0.vy, p->unkA2);
            p->unk78.vx = func_80028868(p->unk78.vx, 0, 1);
            p->unk68.vy = func_8002881C(p->unk68.vy, p->unkA8, 0x80);
            p->unk88.vz = func_8002881C(p->unk88.vz, 0, 0x100);
            p->unk88.vx = func_8002881C(p->unk88.vx, 0, 0x100);
        } else {
            p->unk68.vy = func_8002881C(p->unk68.vy, p->unkA8 + 0x10000, 0x12C0);
        }
    }
    if (D_800B56AA != 0 && p->unk98.pad == 0) {
        func_80054CE4(p->unkBA);
        func_80024088();
        func_800728A4();
    }
}

void func_80024088(void) {
    D_801F80B0[0]->func = func_80023310;
    D_801F80B0[3]->func = func_8002B5A8;
    D_800B659C->unk1AA = 0;
    if (D_800B5D74 == 0) {
        D_800B650C--;
        func_8005027C();
    }
}

extern s16 D_800B56AA;

void func_80024088(void);

void func_80024100(void) {
    if (func_8004C998() != 0 || D_800B56AA != 0) {
        func_80024088();
        func_800728A4();
    }
}

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
    SVECTOR rot;
} Unk80024150_Q;

typedef struct {
    u8 pad0[0x1C];
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    s16 pad22;
    s16 unk24;
    s16 unk26;
    s16 unk28;
    s16 pad2A;
    struct Task *unk2C;
    u8 pad30[0x3A];
    s16 unk6A;
    s16 pad6C;
    s16 unk6E;
    s16 unk70;
    s16 unk72;
    s16 pad74[2];
    s16 unk78;
    s16 unk7A;
    s16 unk7C;
    s16 pad7E;
    u8 pad80[8];
    s32 unk88;
    s32 unk8C;
    s32 unk90;
} Unk80024150_R;

extern SVECTOR D_800B5548;
extern SVECTOR D_800B5550;

void func_80024100(void);

void func_80024150(void) {
    Unk80024150 *p = (Unk80024150 *)D_800B604C->vals;
    Unk80024150_Q *q = (Unk80024150_Q *)D_801F80B0[3]->vals;
    Unk80024150_R *r = (Unk80024150_R *)D_801F80B0[0]->vals;
    SVECTOR a = D_800B5548;
    SVECTOR b = D_800B5550;
    s16 i;

    p->v80.vx = q->pos.vx;
    p->v80.vy = q->pos.vy;
    p->v80.vz = q->pos.vz;
    p->unk11C = 0;
    p->unkA4 = 100;
    p->unkA0 = 0;
    p->unkA2 = 0;
    p->unkB4 = 0;
    p->unk108[0].vz = 0;
    p->unk108[0].vx = 0;
    p->unkB4 = 0;
    p->unk118 = 0;
    p->unkAC = 100;
    p->unkA8 = 0;
    p->unkAA = 0;
    p->unkBC = 0;
    p->unk11A = 0;
    p->unk108[1].vz = 0;
    p->unk108[1].vx = 0;
    p->rot.vy = q->rot.vy;
    func_80028310(&p->rot, &a, &p->v80, &p->vC0[0]);
    func_80028310(&p->rot, &b, &p->v80, &p->vC0[1]);
    func_80028310(&p->rot, &a, &p->v90, &p->v198[0]);
    func_80028310(&p->rot, &b, &p->v90, &p->v198[1]);
    p->unk108[0].vy = func_80028648(&p->v198[0], &p->vC0[0]);
    p->unk108[1].vy = func_80028648(&p->v198[1], &p->vC0[1]);
    p->unk190 = 0x78;
    i = 1;
    do {
        func_80048B74(p->anim[i]);
        func_80048C14(p->anim[i], 0, 0, 0x54, 4);
        func_80048830(p->anim[i], i);
    } while (i--);
    D_801F80B0[0]->func = func_8004C828;
    r->unk6A = 0x20;
    r->unk88 = D_800B659C->pos.vx;
    r->unk8C = D_800B659C->pos.vy;
    r->unk90 = D_800B659C->pos.vz;
    r->unk1C = 0;
    r->unk20 = 0;
    r->unk1E = func_80028648(&p->v90, &p->v80);
    r->unk24 = 0;
    r->unk26 = 0;
    r->unk28 = -0x400;
    r->unk6E = 0x3C;
    r->unk70 = 5;
    r->unk72 = 0xC8;
    r->unk78 = 0;
    r->unk7A = 0;
    r->unk7C = 0;
    r->unk2C = D_800B604C;
    D_800B604C->func = func_80024100;
}

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5548);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5550);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5568);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5570);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5578);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5580);

SVECTOR D_800B5588 = {0, 0, 0, 0};

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5590);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B55A0);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B55A4);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B55AC);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B55B4);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B55BC);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B55C4);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B55C8);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B55CC);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B55D4);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B55DC);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5604);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5608);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5610);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5618);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5620);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5628);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5630);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5638);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5640);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5648);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5650);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5658);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5660);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5668);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5670);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5674);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B567C);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5684);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B568C);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5694);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B56A0);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B56A4);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B56AC);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B56B0);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B56B4);

s16 func_80024428(void) {
    return *(volatile s32 *)D_800B64FC;
}

typedef struct {
    u8 data[0x28];
} Unk8019990C_Poly;

typedef struct {
    u32 unk0;
    Unk8019990C_Poly polys[2000];
    u8 pad[0x1020];
} Unk80199908;

extern Unk80199908 D_80199908[2];

void func_80024444(void) {
    s16 i;
    s16 j;
    Unk8019990C_Poly *p;

    i = 1;
    do {
        j = 1999;
        do {
            p = &D_80199908[i].polys[j];
            SetPolyFT4(p);
            SetShadeTex(p, 1);
        } while (j--);
    } while (i--);
}

typedef struct {
    s16 x, y, w, h;
    s16 ofs[2];
    s16 tx, ty, tw, th;
} Unk800915F4;

extern Unk800915F4 D_800915F4[];
extern Unk800915F4 D_8009166C[];

extern void SetDrawOffset();

void func_80024504(void) {
    DR_MODE *p = D_800B63AC;

    if (D_800B6614->unk178A != 0) {
        SetDrawArea(p, &D_800915F4[D_800B5F34[D_800B6694].unk0]);
    } else {
        SetDrawArea(p, &D_8009166C[D_800B5F34[D_800B6694].unk0]);
    }
    AddPrim(D_800B62CC, p);
    p++;
    if (D_800B6614->unk178A != 0) {
        SetDrawOffset(p, &D_800915F4[D_800B5F34[D_800B6694].unk0]);
    } else {
        SetDrawOffset(p, &D_8009166C[D_800B5F34[D_800B6694].unk0]);
    }
    AddPrim(D_800B62CC, p++);
    D_800B63AC = p;
}

void func_80024504(void);

void func_800246B0(void) {
    TILE *t = D_800B63AC;

    t->x0 = 0xDF;
    t->y0 = 4;
    t->w = 0x52;
    t->h = 0x66;
    t->r0 = 0x80;
    t->g0 = 0;
    t->b0 = 0;
    SetTile(t);
    AddPrim(D_800B62CC, t);
    t++;
    D_800B63AC = t;
    func_80024504();
}

typedef struct {
    u8 r, g, b, pad3;
} Unk80093784;

extern Unk80093784 D_80093784[];
extern s16 D_800B5728;
extern s16 D_800B61B4;

void func_80024730(void) {
    s16 i;
    RECT r[9] = {
        { 0, 0, 320, 240 }, { 320, 0, 320, 240 }, { 640, 0, 320, 240 },
        { 80, 16, 160, 40 }, { 400, 16, 160, 40 }, { 720, 16, 160, 40 },
        { 224, 5, 80, 100 }, { 544, 5, 80, 100 }, { 864, 5, 80, 100 },
    };

    if (D_800B6614->unk178A != 0) {
        r[2].h = r[1].h = r[0].h = 240;
    } else {
        r[2].h = r[1].h = r[0].h = 256;
    }
    i = 8;
    do {
        D_801FA658[i].draw.dtd = 1;
        D_801FA658[i].draw.isbg = 1;
        if (D_800B5728 != 0) {
            D_801FA658[i].draw.r0 = 0;
            D_801FA658[i].draw.g0 = 0;
            D_801FA658[i].draw.b0 = 0;
        } else {
            D_801FA658[i].draw.r0 = D_80093784[D_800B640C].r;
            D_801FA658[i].draw.g0 = D_80093784[D_800B640C].g;
            D_801FA658[i].draw.b0 = D_80093784[D_800B640C].b;
        }
        D_801FA658[i].draw.tw.x = 0;
        D_801FA658[i].draw.tw.y = 0;
        D_801FA658[i].draw.tw.w = 255;
        D_801FA658[i].draw.tw.h = 255;
        D_801FA658[i].draw.clip.x = r[i].x;
        D_801FA658[i].draw.clip.y = r[i].y;
        D_801FA658[i].draw.clip.w = r[i].w;
        D_801FA658[i].draw.clip.h = r[i].h;
        D_801FA658[i].draw.ofs[0] = r[i].x;
        D_801FA658[i].draw.ofs[1] = r[i].y;
    } while (i--);
    D_800B6694 = 1;
    D_800B66B4 = 0;
    D_800B61FC = 0;
    D_800B61B4 = 0;
    D_800B5732 = 0;
    D_800B5F34 = D_80091708;
}

INCLUDE_RODATA("asm/dh3/nonmatchings/dh3", D_80086C30);

typedef struct {
    s16 unk0;
    s16 unk2;
    u8 pad4[0x6C];
} Unk801FA65C;

extern Unk801FA65C D_801FA65C[];

void func_80024A84(void) {
    s16 i = D_800B6694 + 1;
    s16 a;
    s16 b;

    if (D_800B5F34[i].unk0 == -1) {
        i = 0;
    }
    a = D_801FA65C[D_800B5F34[i].unk2].unk0;
    D_800B5E5C = a >> 1;
    b = D_801FA65C[D_800B5F34[i].unk2].unk2;
    D_800B5E64 = b >> 1;
    func_80072E40();
}

typedef struct {
    u32 ot[0x400];
    u32 ot2[7];
    u8 *prim;
    u8 data[0x13884];
} FrameBuf;

extern FrameBuf D_801988EC[2];

extern s16 D_800B571A;
extern s16 D_800B662C;
extern s16 D_800B6304;
extern s16 D_800B6184;
extern s32 D_800B6500;
extern s32 D_800B6228;
extern u16 D_8009730E;
extern u16 D_8009730A;
extern u16 D_80097306;
extern s16 D_800B61C4;
extern volatile s16 D_800B61B4;
extern s16 D_800B5DFC;
extern s16 D_800B5D74;
extern s16 D_800B5718;
extern s16 D_800B666C;
extern s32 D_800B56AC;
extern s32 D_800B56A4;
extern s32 D_800B56BC;
extern u32 *D_800B630C;
extern u8 *D_800B5D6C;
extern void *D_800B63AC;
extern Unk800B5F34 D_800916E4[];
void func_80053A3C(void);
void func_80073F2C(void);
void func_8006FA00(void);

void func_80024B5C(void) {
    u8 unused[8];
    s16 next;
    s32 i;
    s16 max;
    Unk800B5F34 *t;

    D_800B662C = 32;
    D_800B6304 = 50;
    D_800B6184 = 50;
    if (D_800B571A != 0 && (D_8009730E & *(volatile s32 *)&D_800B6500) && D_800B5FB4 == 0) {
        func_80053A3C();
    }
    DrawSync(0);
    ResetRCnt(0xF2000001);
    func_80073F2C();
    if (D_800B5D0C == 5) {
        if (func_80024428() != 0) {
            D_800B5D0C = 2;
            D_800B61C4 = -1;
            D_800B6614->unk178E = 0;
        }
        func_8006FA00();
    }
    next = D_800B5F34[D_800B6694].unk0;
    D_800B6694 += 1;
    if (D_800B5F34[D_800B6694].unk0 == -1) {
        D_800B6694 = 0;
    }
    if (next != D_800B5F34[D_800B6694].unk0) {
        if (D_800B6514 != 0) {
            if (D_800B61B4 == 0) {
                VSync(0);
            }
            D_800B66B4 = next;
            D_800B61B4 = 0;
        } else {
            D_800B66B4 = next;
            func_80026230();
        }
        if (D_800B6694 == 0 && D_800B5DFC != 3) {
            if (D_800B5FB4 == 2) {
                D_800B5F34 = D_800916E4;
            } else if (D_800B5D74 != 0 && D_800B5FB4 == 0) {
                t = D_800B572C;
                D_800B572C = D_80091708;
                D_800B5F34 = t;
                if (D_801F80B0[22] != NULL && ((s16 *)D_801F80B0[22]->vals)[0x22] != 0) {
                    D_800B572C = D_80091708;
                    D_800B5F34 = D_80091708;
                }
            } else {
                D_800B5F34 = D_80091708;
            }
        }
    }
    PutDrawEnv(&D_801FA658[D_800B5F34[D_800B6694].unk2].draw);
    i = D_800B6694 + 1;
    if (D_800B5F34[i].unk0 == -1) {
        i = 0;
    }
    D_800B613C = D_800B5F34[i].unk6;
    if (D_800B5F34[D_800B6694].unk8 != NULL) {
        D_800B5F34[D_800B6694].unk8();
    }
    func_80024A84();
    DrawOTag(D_800B62CC + 0x3FF);
    if (D_8009730A & *(volatile s32 *)&D_800B6228) {
        D_800B5718 += 0x80;
    }
    if (D_80097306 & *(volatile s32 *)&D_800B6228) {
        D_800B5718 -= 0x80;
        if (D_800B5718 <= 0) {
            D_800B5718 = 0x80;
        }
    }
    D_800B666C = (D_800B666C + 1) & 1;
    D_800B56AC++;
    D_800B62CC = D_801988EC[D_800B666C].ot;
    D_800B630C = D_801988EC[D_800B666C].ot2;
    D_800B5D6C = D_800B5E0C = D_801988EC[D_800B666C].data;
    D_800B6334 = D_800B63AC = D_801988EC[D_800B666C].prim;
    ClearOTagR(D_800B62CC, 0x400);
    ClearOTagR(D_800B630C, 5);
    D_800B56BC = D_800B56A2;
    D_800B56A2 = D_800B5F64 - D_800B56A4;
    D_800B56A4 = D_800B5F64;
    max = *(s16 *)&D_800B5FFC;
    if (D_800B56A2 > max) {
        D_800B56A2 = max;
    }
    if (D_800B56A2 < 0) {
        D_800B56A2 = 1;
    }
    if (D_801F80B0[22] != NULL && ((s16 *)D_801F80B0[22]->vals)[0x21] == 0) {
        D_800B56A2 = 0;
    }
}

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B56BC);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B56C0);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B56C8);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B56D0);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B56D4);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B56D8);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B56DC);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B56E0);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B56E4);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B56E8);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B56EC);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B56F0);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B56F4);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B56F8);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B56FC);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5704);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5708);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B570C);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5710);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5714);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5718);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5720);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5728);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B572C);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5730);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5734);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5738);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B573C);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5748);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B574C);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5754);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B575C);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5764);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B576C);

extern RECT D_800B5568;
extern s16 D_800B66F4;
extern s16 D_800B605C;
extern u16 D_80097308;
extern u16 D_800972F6;
extern s16 D_800B63D4;
extern s16 D_800B56AA;
extern s16 D_800B5694;
extern s16 D_800B5696;
extern s16 D_800B5E94;
extern s16 D_800B65A4;
extern s16 D_800B655C;
extern s16 D_800B5728;
extern u8 D_801985DA;
void func_80065C2C(void);
void func_80070EBC(void);
void func_800711C0(void);
void func_80071308(void);
void func_80026158(void);

void func_80025158(void) {
    RECT r = D_800B5568;

    if (D_800B66F4 != 0 && --D_800B66F4 == 0) {
        D_800B605C = 0;
    }
    func_8005D33C();
    if (D_800B5D0C == 9) {
        func_800258A4();
        return;
    }
    if ((!(D_80097308 & *(volatile s32 *)D_800B6224) && !(D_80097304[0] & *(volatile s32 *)D_800B6224) &&
         !(D_800972F6 & *(volatile s32 *)D_800B6224)) ||
        (D_800B659C->unk1AA == 0 && D_800B659C->unk196 == 0)) {
        D_800B63D4 = 0;
    }
    func_80051500();
    D_800B56AA = func_80024428();
    D_800B5EFC[0] = 100;
    if (D_800B5F64 & 0x400) {
        D_800B5694 = 0;
        D_800B5696 = 1;
    } else {
        D_800B5694 = 1;
        D_800B5696 = 0;
    }
    D_800B5E94 = 12;
    D_800B65A4 = 0;
    func_80024B5C();
    if (D_800B655C == 0 && D_800B613C != 7) {
        func_80068DFC();
    }
    func_80084D78(0x100);
    if (D_800B5D0C == 2) {
        func_80070D34();
        func_80070DC4();
        D_800B604C->func = func_80070EBC;
    } else if (D_800B5D0C == 4) {
        func_80070E1C();
        D_800B604C->func = func_800711C0;
    } else if (D_800B5D0C == 11) {
        func_8006FC14();
        D_801985DA = 100;
        func_8006FCD0();
        func_80070E6C();
        D_800B604C->func = func_80071308;
    } else {
        if (D_800B6504 != D_800B66DC && D_800B5FB4 == 0 && func_80072374(func_80065C2C, 0x58) != NULL) {
            D_800B5FB4 = 1;
        }
        if (D_800B5FB4 == 2) {
            D_800B5728 = -1;
            D_800B604C->func = func_80026158;
        }
    }
}

extern u8 D_800B61BC[];

void func_800471C8(void);
void func_8003B5CC(void);
void func_8002C118(void);

typedef struct {
    u8 pad0[0x15A];
    s16 unk15A;
} Unk80025460;

void func_80025460(void) {
    D_801F80B0[22] = func_80072374(func_80053644, 0x48);
    D_801F80B0[24] = func_80072374(func_8001FAF4, 4);
    if (D_800B66DC == 5) {
        D_801F80B0[12] = func_80072374(func_8005AD38, 0x118);
        D_800B61BC[0] = 0;
        D_800B61BC[1] = 0;
        D_800B61BC[2] = 0;
    } else {
        if (D_800B640C < 9) {
            func_80072374(func_80058AEC, 4);
            if (D_800B640C < 6) {
                func_800471C8();
            }
        }
        if (D_800B66DC == 4 || D_800B66DC == 10) {
            func_80072374(func_8006DAF4, 0x10A);
        }
        D_801F80B0[1] = func_80072374(func_8003B5CC, 0x228);
    }
    if (D_800B61A4->unk16 != 0 || D_800B66DC == 12) {
        D_800B5EFC[0] = 0x20;
        D_800B5EFC[1] = 4;
        D_800B5EFC[2] = 5;
        func_80072374(func_80071A98, 0x20);
        D_800B5EFC[0] = -0x20;
        D_800B5EFC[1] = 6;
        D_800B5EFC[2] = 6;
        func_80072374(func_80071A98, 0x20);
    }
    if (D_800B66DC != 5) {
        D_801F80B0[8] = func_80072374(func_80050DC4, 0x100);
        func_80072DC8(D_801F80B0[8]);
        D_801F80B0[5] = func_80072374(func_80047CAC, 0xA4);
    } else {
        D_801F80B0[8] = func_80072374(func_80050274, 0x100);
        func_80072DC8(D_801F80B0[8]);
    }
    D_801F80B0[11] = func_80072374(func_80055654, 0x124);
    func_80072DC8(D_801F80B0[11]);
    D_800B5EFC[0] = 0;
    D_801F80B0[3] = D_801F80B0[13] = D_801F80B0[14] = func_80072374(func_8002C118, 0x218);
    D_800B5EFC[0] = 0;
    D_801F80B0[0] = D_801F80B0[15] = D_801F80B0[16] = func_80072374(func_80023310, 0x98);
    ((Unk80025460 *)D_801F80B0[3]->vals)->unk15A = 0x38;
    func_80072DC8(D_801F80B0[3]);
    if (D_800B61A4->unk18 != 0) {
        func_80072374(func_8003C214, 0);
    }
    func_80050DFC();
}

void func_80024B5C(void);
void func_80070EBC(void);
void func_80025158(void);

void func_80025764(void) {
    func_8005D33C();
    DrawSync(0);
    VSync(0);
    func_80024B5C();
    D_800B56A2 = 1;
    func_80068DFC();
    if (D_800B5D0C == 9) {
        func_800258A4();
        return;
    }
    if (D_800B5D5C == 6 && D_800B5FB4 == 0) {
        D_800B62F4 = 0;
        DrawSync(0);
        VSync(0);
        func_8001F39C();
        D_800B5728 = 0;
        func_80026158();
        func_80072374(func_80065A84, 0x58);
        if (D_800B5D0C == 2) {
            func_80070D34();
            func_80070DC4();
            D_800B604C->func = func_80070EBC;
        } else {
            func_8004FFE4(D_800B6504);
            func_8001F39C();
            D_800B604C->func = func_80025158;
        }
    }
}

void func_8002593C(void);

void func_800258A4(void) {
    D_800B604C->args[0] = 0;
    if (D_800B658C == 0) {
        func_80053B1C();
        D_800B5D4C = 1;
        D_800B5FB4 = 0;
        D_800B5D0C = 2;
        func_80026710(2);
        DrawSync(0);
        func_8001F444();
        StopPAD();
        func_80072A40(1);
        func_80073158();
    }
    D_800B604C->func = func_8002593C;
}

extern RECT D_800B5570;
extern char D_800B568C[];
extern u8 D_800B56EC[];

extern void func_80077B54(void);
extern void StopPAD(void);
extern char *func_80077DC8(char *);
extern s16 func_800758C0(s32 x, s32 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);

void func_8002593C(void) {
    RECT r = D_800B5570;

    func_800266C8();
    func_800279E4(0x140);
    if (++D_800B604C->args[0] >= 5) {
        if (D_800B658C != 0) {
            func_80077B54();
        }
        func_8001F444();
        DrawSync(0);
        VSync(0);
        ResetGraph(3);
        PadStop();
        StopPAD();
        func_8005D108();
        func_8007B120();
        func_80072E08();
        if (D_800B6554 == 4) {
            func_80078304(5);
        } else {
            func_80078304(1);
        }
    } else {
        func_800758C0(160, 120, func_80077DC8(D_800B568C), 0x800, 0x400, D_800B56D0, D_800B56EC);
    }
}

extern RECT D_800B5578;

void func_80070DC4(void);

void func_80025A98(void) {
    RECT rect = D_800B5578;
    s16 i;

    if (D_800B5D4C == 2) {
        D_800B5D0C = 2;
        func_80077E44();
        CdControlB(8, 0, 0);
        i = 0x13;
        do {
            VSync(0);
        } while (i--);
        func_80072E08();
        func_80070D00();
        func_80070DC4();
        D_800B604C->func = func_80070EBC;
    }
}

void func_80025A98(void);

void func_80025B54(void) {
    if (D_800B5D5C == 6) {
        D_800B5D4C = 1;
        D_800B604C->func = func_80025A98;
    }
}

extern s16 D_800B5CD8;

void func_80072A40(s16 mask);
void func_80026710(s32 mask);
void func_80026158(void);

void func_80025B8C(void) {
    DrawSync(0);
    VSync(0);
    func_80024B5C();
    func_800266C8();
    func_80068DFC();
    func_800758C0(160, 120, func_80077DC8(D_800B568C), 0x800, 0x400, D_800B56D0, D_800B56D8);
    func_8007633C(160, 160, 100 - D_800B5CD8 / 10, 0x800, 0x400, D_800B56D0, D_800B56D8);
    D_800B5CD8 = func_8002881C(D_800B5CD8, 1000, 2);
    if (D_800B5CD8 < D_800B5EA4 * 10) {
        D_800B5CD8 = func_8002881C(D_800B5CD8, D_800B5EA4 * 10, 20);
    }
    if (D_800B5D5C == 6 && D_800B5CD8 == 1000) {
        func_80072A40(20);
        D_800B62F4 = 0;
        DrawSync(0);
        func_80026710(10);
        D_800B6694 = 0;
        func_800279E4(320);
        D_800B644C = 0x100;
        D_800B5728 = 0;
        func_80026158();
        func_8004FFE4(D_800B6504);
        D_800B5F34 = D_80091708;
        func_80072DC8(func_80072374(func_80065A84, 0x58));
        func_8001F39C();
        func_80026710(10);
        D_800B604C->func = func_80025158;
    }
}

void func_80025E50(void);
void func_80025B8C(void);

void func_80025DA0(void) {
    D_800B5D5C = 7;
    D_800B5CD8 = 0;
    D_800B5EA4 = 0;
    D_800B5728 = -1;
    D_800B66DC = D_800B6504;
    func_80025E50();
    func_80072374(func_8005CF28, 0x10);
    D_800B604C->func = func_80025B8C;
}

void func_80025B54(void);

void func_80025E18(void) {
    func_80072374(func_8005CF28, 0x10);
    D_800B604C->func = func_80025B54;
}

typedef struct {
    u16 unk0;
    u8 pad2[10];
} Unk800936C8;

extern Unk800936C8 D_800936C8[];
extern s16 D_800B647C;
extern s16 D_800B667C;
extern s16 D_800B625C;
extern s16 D_800B6484;
extern s16 D_800B5DAC;
extern s16 D_800B5DB4;
extern s16 D_800B63C4;
extern s32 D_800B56A4;
extern s16 D_800B56B0;
extern s32 D_800B6500;
extern s16 D_800BA1E8[];
extern u32 *D_800B630C;

void func_80024730(void);
void func_800292D8(void);

void func_80025E50(void) {
    s16 i;

    if ((D_800B5D74 = D_800936C8[D_800B640C].unk0) != 0) {
        D_800B647C = 0;
        D_800B667C = 0;
        D_800B625C = 0;
    } else {
        D_800B625C = 60;
        D_800B667C = 60;
        D_800B647C = 90;
    }
    DrawSync(0);
    func_8001F444();
    ResetGraph(3);
    func_80072A40(1);
    D_800B6484 = 0;
    D_800B5DFC = 0;
    D_800B5DAC = 0x4000;
    D_800B5DB4 = 0;
    func_800292D8();
    func_80024444();
    D_800B605C = 0;
    D_800B6484 = 0;
    D_800B63C4 = 0;
    D_800B5F64 = 1;
    D_800B56A4 = 1;
    D_800B56A2 = 1;
    D_800B56B0 = 0;
    *(volatile s32 *)D_800B64FC = 0;
    D_800B6500 = 0;
    i = 7;
    do {
        D_800BA1E8[i] = 0;
    } while (i--);
    D_800B666C = 0;
    D_801988EC[0].prim = D_801DAC20;
    D_801988EC[1].prim = D_801E8C20;
    func_80024730();
    D_800B62CC = D_801988EC[(D_800B666C + 1) & 1].ot;
    D_800B630C = D_801988EC[(D_800B666C + 1) & 1].ot2;
    ClearOTagR(D_800B62CC, 0x400);
    ClearOTagR(D_800B630C, 5);
    D_800B62CC = D_801988EC[D_800B666C].ot;
    D_800B630C = D_801988EC[D_800B666C].ot2;
    ClearOTagR(D_800B62CC, 0x400);
    ClearOTagR(D_800B630C, 5);
    D_800B5E0C = (PackedFT4 *)D_801988EC[D_800B666C].data;
    D_800B5E5C = D_800B636C >> 1;
    D_800B5E64 = D_800B645C >> 1;
    D_800B63AC = D_801988EC[D_800B666C].prim;
    func_80072E40();
    func_80084D78(0x100);
    D_800B56A2 = 1;
    D_801F80AC[0] = D_800B604C;
}

void func_80065C54(void);
void func_80025764(void);

void func_80026158(void) {
    func_80025E50();
    if (D_800B6504 != D_800B66DC) {
        D_800B66DC = D_800B6504;
        D_800B5D5C = 7;
        func_80072374(func_8005CF28, 0x10)->flags = 0;
        func_80072374(func_80065C54, 1000);
        D_800B604C->func = func_80025764;
    } else if (D_800B5FB4 == 2) {
        func_80072374(func_80065C54, 1000);
        D_800B604C->func = func_80025764;
    } else {
        D_800B604C->func = func_80025158;
    }
}

extern s16 D_800B5F1C;
extern s16 D_800B5F6C;
extern s16 D_800B60B4;
extern s16 D_800B60C4;
extern s16 D_800B60CC;
extern s16 D_800B60D4;
extern s16 D_800B62AC;
extern s16 D_800B66A4;
extern s16 D_8009178C[];
extern s32 GetRCnt(s32 spec);
void func_80074244(void);

void func_80026230(void) {
    s32 v;

    D_800B5F1C--;
    if (D_800B61FC != D_800B66B4) {
        D_800B61FC = D_800B66B4;
        D_800B61B4++;
    }
    if (D_800B6614->unk178A != 0) {
        v = D_80094174[(D_800B5F64 << 10) & 0xFFF] * D_800B5732 >> 24;
        D_800915F4[D_800B61FC].ofs[0] = v + 4;
        v = D_80094174[(D_800B5F64 * 1324) & 0xFFF] * D_800B5732 >> 25;
        D_800915F4[D_800B61FC].ofs[1] = v + 8;
        PutDispEnv(&D_800915F4[D_800B61FC]);
    } else {
        v = D_80094174[(D_800B5F64 << 10) & 0xFFF] * D_800B5732 >> 24;
        D_8009166C[D_800B61FC].ofs[0] = v + 4;
        v = D_80094174[(D_800B5F64 * 1324) & 0xFFF] * D_800B5732 >> 25;
        D_8009166C[D_800B61FC].ofs[1] = v + 18;
        PutDispEnv(&D_8009166C[D_800B61FC]);
    }
    D_800B5F8C++;
    if (*(u16 *)&D_800B6484 == 0) {
        D_800B5732 = func_8002881C(D_800B5732, 0, 0x200);
        D_800B5F64++;
    }
    D_800B5F6C = 0;
    D_800B60B4 = (D_800B5F64 >> 2) & 1;
    D_800B60CC = (D_800B5F64 >> 3) & 3;
    D_800B60C4 = (D_800B5F64 >> 2) % 3;
    D_800B60D4 = (D_800B5F64 >> 2) % 5;
    D_800B62AC = D_8009178C[(D_800B5F64 >> 2) % 6] * 40;
    D_800B5F0C += GetRCnt(0xF2000000);
    D_800BA1E8[D_800B5F0C & 7] ^= 0x28;
    D_800B66A4 = 0x1F - ((D_800B5F64 >> 1) & 0x1F);
    func_80074244();
    func_800266C8();
}

extern s16 D_800B624C;

void func_800266C8(void) {
    if (D_800B624C != 0 && --D_800B624C <= 0) {
        SetDispMask(1);
    }
}

void func_80026710(s32 mask) {
    VSync(0);
    SetDispMask(0);
    D_800B624C = mask;
}

s32 func_80026748(s32 a, s32 b) {
    if (a < b) {
        return a;
    }
    return b;
}

s32 func_80026764(s32 a, s32 b) {
    if (b < a) {
        return a;
    }
    return b;
}

s32 func_80026780(s32 a, s32 b) {
    return (a - b) << 20 >> 20;
}

typedef struct {
    u8 pad0[0xE];
    s16 unkE;
    VECTOR pos;
    s16 unk20;
    s16 unk22;
    u8 pad24[0x2C];
    VECTOR unk50;
    s16 unk60;
    s16 pad62;
    VECTOR unk64[4];
    s16 unkA4;
    s16 padA6;
    s16 unkA8;
    u8 padAA[0xA];
    VECTOR unkB4[6];
    s16 pad114[2];
    s16 unk118;
    u8 pad11A[0x9A];
    VECTOR unk1B4;
    u8 pad1C4[0x18];
    s16 unk1DC;
} Unk80026908;

extern s16 D_800B60FC;

s32 func_80026790(Unk80026908 *p, s16 i) {
    s16 v = ((u8)p->unk64[i].vz + 0x10) << 6;
    s32 d;
    s16 s;

    if (v < 0x2000) {
        p->unk64[i].vz = p->unkB4[i].vz;
        p->unk50.vz = p->unk1B4.vz - v;
        p->unk64[i].vz -= v;
    }
    if (p == (Unk80026908 *)D_800B659C) {
        D_800B64E4 = -1;
        D_800B61EC = 2;
        func_8006772C();
    }
    func_80067394(&p->pos, p->unkE);
    d = func_80026780(p->unk22, 0);
    if (i == 1 || i == 2) {
        p->unkA8 = 0;
        p->unk60 = 0;
        return;
    }
    s = (s16)d < 0 ? -1 : 1;
    if (p->unk1DC) {
        p->unk60 = 0;
        p->unk22 += (s16)(s * 2) * 64;
    } else {
        s32 t = s;

        if (p->unkA8 >= -D_800B60FC) {
            p->unkA8 = -D_800B60FC;
        }
        p->unk118 = (s16)(t * 2) * 32;
        p->unk22 += (s16)(t * 2) * 64;
    }
    p->unk1DC = 10;
}

s32 func_80026908(Unk80026908 *p, s16 i) {
    s16 v = ((u8)p->unk64[i].vx + 0x10) << 6;
    s32 d;
    s16 s;

    if (v < 0x2000) {
        p->unk64[i].vx = p->unkB4[i].vx;
        p->unk50.vx = p->unk1B4.vx - v;
        p->unk64[i].vx -= v;
    }
    if (p == (Unk80026908 *)D_800B659C) {
        D_800B64E4 = -1;
        D_800B61EC = 2;
        func_8006772C();
    }
    func_80067394(&p->pos, p->unkE);
    d = func_80026780(p->unk22, 0xC00);
    if (i == 1 || i == 2) {
        p->unkA4 = 0;
        p->unk60 = 0;
        return;
    }
    s = (s16)d < 0 ? -1 : 1;
    if (p->unk1DC) {
        p->unk60 = 0;
        p->unk22 += (s16)(s * 2) * 64;
    } else {
        p->unk118 = (s16)(s * 2) * 32;
        p->unk22 += (s16)(s * 2) * 64;
        if (p->unkA4 >= -D_800B60FC) {
            p->unkA4 = -D_800B60FC;
        }
    }
    p->unk1DC = 10;
}

s32 func_80026A74(Unk80026908 *p, s16 i) {
    s16 v = (0x10F - (u8)p->unk64[i].vz) << 6;
    s32 d;
    s16 s;

    if (v < 0x2000) {
        p->unk64[i].vz = p->unkB4[i].vz;
        p->unk50.vz = p->unk1B4.vz + v;
        p->unk64[i].vz += v;
    }
    if (p == (Unk80026908 *)D_800B659C) {
        D_800B64E4 = -1;
        D_800B61EC = 2;
        func_8006772C();
    }
    func_80067394(&p->pos, p->unkE);
    d = func_80026780(p->unk22, 0x800);
    if (i == 1 || i == 2) {
        p->unkA8 = 0;
        p->unk60 = 0;
        return;
    }
    s = (s16)d < 0 ? -1 : 1;
    if (p->unk1DC) {
        p->unk60 = 0;
        p->unk22 += (s16)(s * 2) * 64;
    } else {
        p->unk118 = (s16)(s * 2) * 32;
        p->unk22 += (s16)(s * 2) * 64;
        if (p->unkA8 < D_800B60FC) {
            p->unkA8 = D_800B60FC;
        }
    }
    p->unk1DC = 10;
}

s32 func_80026BDC(Unk80026908 *p, s16 i) {
    s16 v = (0x110 - (u8)p->unk64[i].vx) << 6;
    s32 d;
    s16 s;

    if (v < 0x2000) {
        p->unk64[i].vx = p->unkB4[i].vx;
        p->unk50.vx = p->unk1B4.vx + v;
        p->unk64[i].vx += v;
    }
    if (p == (Unk80026908 *)D_800B659C) {
        D_800B64E4 = -1;
        D_800B61EC = 2;
        func_8006772C();
    }
    func_80067394(&p->pos, p->unkE);
    d = func_80026780(p->unk22, 0x400);
    if (i == 1 || i == 2) {
        p->unkA4 = 0;
        p->unk60 = 0;
        return;
    }
    s = (s16)d < 0 ? -1 : 1;
    if (p->unk1DC) {
        p->unk60 = 0;
        p->unk22 += (s16)(s * 2) * 64;
    } else {
        p->unk118 = (s16)(s * 2) * 32;
        p->unk22 += (s16)(s * 2) * 64;
        if (p->unkA4 < D_800B60FC) {
            p->unkA4 = D_800B60FC;
        }
    }
    p->unk1DC = 10;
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
    s16 pad62;
    VECTOR unk64[4];
    SVECTOR vel;
    SVECTOR unkAC;
    VECTOR unkB4[4];
    u8 padF4[0x6A];
    s16 unk15E;
} Unk80026D44;

typedef struct {
    SVECTOR v[4];
    u8 pad20[0x44];
} Unk80026D44_Stats;

extern s16 D_800B60FC;

void func_80026D44(Unk80026D44 *p) {
    s16 wall[4];
    Unk80026D44_Stats *c = (Unk80026D44_Stats *)&D_80092480[p->unk8];
    s16 n = 0;
    s16 again = -1;
    s16 moved = 0;
    s16 i;
    s16 hit;
    u16 a;
    u16 b;

    if (D_800B66DC != 12) {
        D_800B60FC = 0x200;
    } else {
        D_800B60FC = 0;
    }
    i = 3;
    do {
        wall[i] = 0;
    } while (i--);
    while (again && n++ < 8) {
        again = 0;
        p->pos.vx = p->unk50.vx >> 5;
        p->pos.vy = p->unk50.vy >> 5;
        p->pos.vz = p->unk50.vz >> 5;
        i = 4;
        while (i-- && !again) {
            func_80028310(&p->rot, &c->v[i], &p->pos, &p->unk64[i]);
            hit = 0;
            if ((p->unkB4[i].vx ^ p->unk64[i].vx) & 0x100) {
                if (func_80028CEC(p->unkB4[i].vy - (s16)func_80028BF0(&p->unkB4[i])) < 0x200) {
                    a = (D_800B62C4[((p->unkB4[i].vx >> 12) & 0x3F) + ((p->unkB4[i].vz >> 6) & 0x1FC0)].block->cells + (((u32)(p->unkB4[i].vx & 0xFFF) >> 8) + ((p->unkB4[i].vz & 0xFFF) >> 8) * 16))->unk8;
                } else {
                    a = 0;
                }
                if (func_80028CEC(p->unk64[i].vy - (s16)func_80028BF0(&p->unk64[i])) < 0x200) {
                    b = (D_800B62C4[((p->unk64[i].vx >> 12) & 0x3F) + ((p->unk64[i].vz >> 6) & 0x1FC0)].block->cells + (((u32)(p->unk64[i].vx & 0xFFF) >> 8) + ((p->unk64[i].vz & 0xFFF) >> 8) * 16))->unk8;
                } else {
                    b = 0;
                }
                if (p->unk64[i].vx > p->unkB4[i].vx) {
                    if ((a & 0x20) || (b & 0x80)) {
                        func_80026908((Unk80026908 *)p, i);
                        again = -1;
                        moved = -1;
                        hit = -1;
                    }
                } else {
                    if ((a & 0x80) || (b & 0x20)) {
                        func_80026BDC((Unk80026908 *)p, i);
                        again = -1;
                        moved = -1;
                        hit = -1;
                    }
                }
            }
            if ((p->unkB4[i].vz ^ p->unk64[i].vz) & 0x100) {
                if (func_80028CEC(p->unkB4[i].vy - (s16)func_80028BF0(&p->unkB4[i])) < 0x200) {
                    a = (D_800B62C4[((p->unkB4[i].vx >> 12) & 0x3F) + ((p->unkB4[i].vz >> 6) & 0x1FC0)].block->cells + (((u32)(p->unkB4[i].vx & 0xFFF) >> 8) + ((p->unkB4[i].vz & 0xFFF) >> 8) * 16))->unk8;
                } else {
                    a = 0;
                }
                if (func_80028CEC(p->unk64[i].vy - (s16)func_80028BF0(&p->unk64[i])) < 0x200) {
                    b = (D_800B62C4[((p->unk64[i].vx >> 12) & 0x3F) + ((p->unk64[i].vz >> 6) & 0x1FC0)].block->cells + (((u32)(p->unk64[i].vx & 0xFFF) >> 8) + ((p->unk64[i].vz & 0xFFF) >> 8) * 16))->unk8;
                } else {
                    b = 0;
                }
                if ((p->unkB4[i].vz ^ p->unk64[i].vz) & 0x100) {
                    if ((a & 0x40) || (b & 0x10)) {
                        func_80026790((Unk80026908 *)p, i);
                        again = -1;
                        moved = -1;
                        hit = -1;
                    }
                } else {
                    if ((a & 0x10) || (b & 0x40)) {
                        func_80026A74((Unk80026908 *)p, i);
                        again = -1;
                        moved = -1;
                        hit = -1;
                    }
                }
            }
            if (hit) {
                wall[i] = -1;
            }
        }
    }
    if (moved && p == (Unk80026D44 *)D_800B659C) {
        p->unk15E++;
        if (func_80074910(3)) {
            func_800672BC();
        }
    }
}

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Unk800272A0Pos;

typedef struct {
    u8 pad0[0x22];
    s16 unk22;
    u8 pad24[0x2C];
    Unk800272A0Pos unk50;
    u8 pad5C[0x1A8];
    Unk800272A0Pos unk204;
    u8 pad210[4];
    s16 unk214;
} Unk800272A0;

void func_800272A0(Unk800272A0 *p) {
    if (p == (Unk800272A0 *)D_800B659C) {
        p->unk50.x = p->unk204.x;
        p->unk50.y = p->unk204.y;
        p->unk50.z = p->unk204.z;
        p->unk22 = p->unk214;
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
    s16 pad62;
    VECTOR unk64[4];
    SVECTOR vel;
    SVECTOR unkAC;
    u8 padB4[0x50];
    s32 unk104[4];
    u8 pad114[0x38];
    s16 unk14C;
    u8 pad14E[0x10];
    s16 unk15E;
    u8 pad160[0x7C];
    s16 unk1DC;
    u8 pad1DE[0x26];
    Unk800272A0Pos unk204;
    u8 pad210[4];
    s16 unk214;
} Unk800272DC;

typedef struct {
    SVECTOR v[4];
    u8 pad20[0x44];
} Unk800272DC_Stats;

extern s16 D_800B63BC;
extern SVECTOR D_800B5580;
void func_8002C640(void);
void func_8002AA48(s16 idx);

void func_800272DC(Unk800272DC *p) {
    VECTOR unused;
    s16 wall[4];
    s16 again = -1;
    s16 moved = 0;
    s16 n = 0;
    s32 i;
    s16 hit;
    u16 flags;
    Unk800272DC_Stats *c;

    p->rot.vz = 0;
    p->rot.vx = 0;
    c = (Unk800272DC_Stats *)&D_80092480[p->unk8];
    i = 3;
    do {
        wall[i] = 0;
    } while (i--);
    while (again && n++ < 16) {
        again = 0;
        p->pos.vx = p->unk50.vx >> 5;
        p->pos.vy = p->unk50.vy >> 5;
        p->pos.vz = p->unk50.vz >> 5;
        i = 3;
        do {
            func_80028310(&p->rot, &c->v[i], &p->pos, &p->unk64[i]);
            p->unk64[i].vy = p->unk104[i] >> 5;
            hit = 0;
            if ((s16)func_80028BF0(&p->unk64[i]) - p->unk64[i].vy > 0x30) {
                if (p == (Unk800272DC *)D_800B659C) {
                    D_800B63BC++;
                    func_8002C640();
                    func_8002AA48(i);
                }
                flags = (D_800B62C4[((p->unk64[i].vx >> 12) & 0x3F) + ((p->unk64[i].vz >> 6) & 0x1FC0)].block->cells + (((u32)(p->unk64[i].vx & 0xFFF) >> 8) + ((p->unk64[i].vz & 0xFFF) >> 8) * 16))->unk8;
                if (flags & 2) {
                    func_80026BDC((Unk80026908 *)p, i);
                    again = -1;
                    moved = -1;
                    hit = -1;
                }
                if (flags & 8) {
                    func_80026908((Unk80026908 *)p, i);
                    again = -1;
                    moved = -1;
                    hit = -1;
                }
                if (flags & 4) {
                    func_80026A74((Unk80026908 *)p, i);
                    again = -1;
                    moved = -1;
                    hit = -1;
                }
                if (flags & 1) {
                    func_80026790((Unk80026908 *)p, i);
                    again = -1;
                    moved = -1;
                    hit = -1;
                }
            }
            if (hit) {
                wall[i] = -1;
            }
        } while (i--);
    }
    if (wall[0] && wall[3]) {
        func_800272A0((Unk800272A0 *)p);
    }
    if (wall[2] && wall[1]) {
        func_800272A0((Unk800272A0 *)p);
    }
    if (wall[3] && wall[2]) {
        func_800272A0((Unk800272A0 *)p);
    }
    if (wall[0] && wall[1]) {
        func_800272A0((Unk800272A0 *)p);
    }
    if (moved) {
        p->unk15E++;
    } else if (D_800B66DC == 5) {
        if (p->unk1DC == 0 && p->unk14C < 8) {
            p->unk204.x = p->unk50.vx;
            p->unk204.y = p->unk50.vy;
            p->unk204.z = p->unk50.vz;
            p->unk214 = p->rot.vy;
        }
    } else if (p->unk1DC == 0 && p->unk14C < 8 && ABS(p->unkAC.vx) < 0x40 && ABS(p->unkAC.vz) < 0x40) {
        p->unk204.x = p->unk50.vx;
        p->unk204.y = p->unk50.vy;
        p->unk204.z = p->unk50.vz;
        p->unk214 = p->rot.vy;
    }
    if (n == 16) {
        p->rot.vx = 0;
        p->rot.vz = 0;
        p->unkAC.vx = 0;
        p->unkAC.vz = 0;
        func_80028310(&p->rot, &D_800B5580, &p->unk50, &p->unk50);
    }
}

void func_80027744(Unk80027744 *p) {
    s32 i;

    for (i = 3; i != -1; i--) {
        p->unkB4[i].x = p->unk64[i].x;
        p->unkB4[i].y = p->unk64[i].y;
        p->unkB4[i].z = p->unk64[i].z;
    }
    p->unk1B4 = p->unk50;
    p->unk1B8 = p->unk54;
    p->unk1BC = p->unk58;
}

typedef struct {
    u8 pad0[0x20];
    SVECTOR rot;
    u8 pad28[0x7C];
    SVECTOR unkA4;
    u16 unkAC;
    u8 padAE[2];
    u16 unkB0;
} Unk80027794;

extern SVECTOR D_800B5588;

MATRIX *func_8002C658(SVECTOR *r, MATRIX *m);

void func_80027794(Unk80027794 *p) {
    s16 d;
    s16 e;
    s16 t;
    s16 r;

    D_800B6594.vx = 0;
    D_800B6594.vz = 0;
    D_800B6594.vy = -p->rot.vy;
    func_8002C658(&p->rot, &D_801FA428);
    ApplyMatrix(&D_801FA428, &p->unkA4, &D_801F76D0);
    if (D_800B659C->unk14C < 9) {
        D_800B5588.vx = 0;
        D_800B5588.vz = 0;
        d = ABS((p->unkAC << 20) >> 20);
        if (d > 0x80 && ABS(D_801F76D0.vz) < 0x200) {
            t = (d - 0x80) * 4;
            if (D_800B66DC == 4 || D_800B66DC == 10) {
                r = func_80071B7C(0, 0x200, t);
            } else {
                r = func_80071B7C(0, 0x100, t);
            }
            if (p->unkAC & 0x800) {
                D_800B5588.vz = -r;
            } else {
                D_800B5588.vz = r;
            }
        }
        if (ABS(D_801F76D0.vx) < 0x200) {
            e = ABS((p->unkB0 << 20) >> 20);
            if (e > 0x80) {
                t = (e - 0x80) * 4;
                if (t > 0x1000) {
                    t = 0x1000;
                }
                r = func_80071B7C(0, 0x180, t);
                if (p->unkB0 & 0x800) {
                    D_800B5588.vx = r;
                } else {
                    D_800B5588.vx = -r;
                }
                D_800B5588.vz = 0;
            }
        }
        if (D_800B5588.vx != 0 || D_800B5588.vz != 0) {
            D_800B6594.vx = 0;
            D_800B6594.vz = 0;
            D_800B6594.vy = p->rot.vy;
            func_8002827C(&D_800B6594, &D_800B5588, (SVECTOR *)&D_800B659C->unkA4, (SVECTOR *)&D_800B659C->unkA4);
        }
    }
}

void func_800279E4(s16 arg0) {
    D_800B636C = arg0;
    if (D_800B6614->unk178A == 0) {
        D_800B645C = 0x100;
    } else {
        D_800B645C = 0xF0;
    }
}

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

s32 func_80028648(VECTOR *a, VECTOR *b);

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
s32 func_80028258(s32 base, s32 size);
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

extern u8 D_80091E0C[];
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

void func_8006772C(void);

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

INCLUDE_RODATA("asm/dh3/nonmatchings/dh3", D_80086C78);

void func_8002AC8C(void) {
}

typedef struct {
    u8 pad0[0x1FE];
    s16 unk1FE;
    s16 unk200;
} Unk8002AC94;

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

void func_800391CC(void);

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
extern u8 D_800B56E8[];
extern u16 D_800972FE;
extern volatile s32 D_800B6224[];
extern u8 D_800B8730[];
void func_8002CFF8(s16 *pos, s16 tex, s16 z, s16 size, s16 ang);
void func_8002D190(s16 *pos, s16 tex, s16 z, s16 size, s16 ang);
void func_80067F3C(void);
void func_80067630(void);
void func_8005FFCC(void *p);
s32 func_800452E0(void);
void func_8004206C(void);
void func_800504A4(void);
void func_8005061C(void);
void func_8006D6A4(void);
void func_80067394(void *p, s16 arg);
void func_800401F0(void);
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

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5790);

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

// NON_MATCHING: register choice, 12 instructions
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_8002C118);
#else
extern struct Task *D_801F80BC;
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
void func_8002B5A8(void);
void func_8006B48C(s16 id, s32 *box);
void func_8002C234(s16 a, void *p);

void func_8002C118(void) {
    Unk8002C118 *p = (Unk8002C118 *)D_800B604C->vals;
    Unk800B659C *pl;
    s16 ang;

    pl = (Unk800B659C *)D_801F80BC->vals;
    p->unk194 = D_800B604C->args[0];
    p->unk3C = 0;
    p->unk38 = 0;
    p->unk3A = 0;
    p->unk16A = 0;
    p->unk158 = 1;
    D_800B60EC = 0;
    D_800B5E7C = 1;
    D_800B5E6C = 0x400;
    D_800B5ECC = 0x3C;
    D_800B659C = pl;
    p->unk22 = ang = D_801984F4[0].unk0;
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
#endif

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

MATRIX *func_8002C658(SVECTOR *r, MATRIX *m) {
    s16 cx, sx, cy, sy, cz, sz;
    s16 cxsy, sxsy;

    cx = D_80094174[(-(u16)r->vx + 0x400) & 0xFFF];
    sy = D_80094174[-(u16)r->vy & 0xFFF];
    sx = D_80094174[-(u16)r->vx & 0xFFF];
    cxsy = (cx * sy) >> 12;
    sxsy = (sx * sy) >> 12;
    cy = D_80094174[(-(u16)r->vy + 0x400) & 0xFFF];
    cz = D_80094174[(-(u16)r->vz + 0x400) & 0xFFF];
    sz = D_80094174[-(u16)r->vz & 0xFFF];
    m->m[0][0] = (u32)(cy * cz) >> 12;
    m->m[0][1] = (u32)(-cx * sz - sxsy * cz) >> 12;
    m->m[0][2] = (u32)(sx * sz - cxsy * cz) >> 12;
    m->m[1][0] = (u32)(cy * sz) >> 12;
    m->m[1][1] = (u32)(cx * cz - sxsy * sz) >> 12;
    m->m[1][2] = (u32)(-sx * cz - cxsy * sz) >> 12;
    m->m[2][0] = sy;
    m->m[2][1] = (u32)(sx * cy) >> 12;
    m->m[2][2] = (u32)(cx * cy) >> 12;
    return m;
}

MATRIX *func_8002C880(SVECTOR *r, MATRIX *m) {
    s16 cx, sx, cy, sy, cz, sz;
    u16 ax, ay, az;
    s32 cxsy, cxcy, sxsy, sxcy;

    ax = r->vx;
    ay = r->vy;
    cx = D_80094174[(ax + 0x400) & 0xFFF];
    sy = D_80094174[ay & 0xFFF];
    cxsy = cx * sy;
    cy = D_80094174[(ay + 0x400) & 0xFFF];
    cxcy = cx * cy;
    sx = D_80094174[ax & 0xFFF];
    sxsy = sx * sy;
    sxcy = sx * cy;
    az = r->vz;
    cz = D_80094174[(az + 0x400) & 0xFFF];
    sz = D_80094174[az & 0xFFF];
    m->m[0][0] = (u32)(cy * cz) >> 12;
    m->m[0][1] = (u32)(-(s16)(cxcy >> 12) * sz - sxsy) >> 12;
    m->m[0][2] = (u32)((s16)(sxcy >> 12) * sz - cxsy) >> 12;
    m->m[1][0] = sz;
    m->m[1][1] = (u32)(cx * cz) >> 12;
    m->m[1][2] = (u32)(-sx * cz) >> 12;
    m->m[2][0] = (u32)(sy * cz) >> 12;
    m->m[2][1] = (u32)(-(s16)(cxsy >> 12) * sz + sxcy) >> 12;
    m->m[2][2] = (u32)((s16)(sxsy >> 12) * sz + cxcy) >> 12;
    return m;
}

MATRIX *func_8002CA84(SVECTOR *rot, MATRIX *m) {
    u16 ax, ay, az;
    s16 cx, sx, cy, sy, cz, sz;
    s32 sxsy, sxcy;

    ax = rot->vx;
    ay = rot->vy;
    sx = D_80094174[ax & 0xFFF];
    sy = D_80094174[ay & 0xFFF];
    sxsy = sx * sy;
    cy = D_80094174[(ay + 0x400) & 0xFFF];
    sxcy = sx * cy;
    az = rot->vz;
    cz = D_80094174[(az + 0x400) & 0xFFF];
    sz = D_80094174[az & 0xFFF];
    cx = D_80094174[(ax + 0x400) & 0xFFF];
    m->m[0][0] = -((cy * cz + (s16)(sxsy >> 12) * sz) >> 12);
    m->m[0][1] = -((-cx * sz) >> 12);
    m->m[0][2] = -((-sy * cz + (s16)(sxcy >> 12) * sz) >> 12);
    m->m[1][0] = -((cy * sz - (s16)(sxsy >> 12) * cz) >> 12);
    m->m[1][1] = -((cx * cz) >> 12);
    m->m[1][2] = -((-sy * sz - (s16)(sxcy >> 12) * cz) >> 12);
    m->m[2][1] = sx;
    m->m[2][0] = (u32)(cx * sy) >> 12;
    m->m[2][2] = (u32)(cx * cy) >> 12;
    return m;
}

MATRIX *func_8002CCB4(SVECTOR *r, MATRIX *m) {
    s16 cx, sx, sy, sz;
    s32 cy, cz;
    u16 ax, ay, az;
    s32 cxsy, sxsy;

    ax = r->vx;
    ay = r->vy;
    cx = D_80094174[(ax + 0x400) & 0xFFF];
    sy = D_80094174[ay & 0xFFF];
    cxsy = cx * sy;
    sx = D_80094174[ax & 0xFFF];
    sxsy = sx * sy;
    az = r->vz;
    cy = D_80094174[(ay + 0x400) & 0xFFF];
    cz = D_80094174[(az + 0x400) & 0xFFF];
    sz = D_80094174[az & 0xFFF];
    m->m[0][2] = -sy;
    m->m[0][0] = (u32)(cy * cz) >> 12;
    m->m[0][1] = (u32)(-cy * sz) >> 12;
    m->m[1][0] = (u32)(cx * sz - (s16)(sxsy >> 12) * cz) >> 12;
    m->m[1][1] = (u32)((s16)(sxsy >> 12) * sz + cx * cz) >> 12;
    m->m[1][2] = (u32)(-sx * cy) >> 12;
    m->m[2][0] = (u32)((s16)(cxsy >> 12) * cz + sx * sz) >> 12;
    m->m[2][1] = (u32)(sx * cz - (s16)(cxsy >> 12) * sz) >> 12;
    m->m[2][2] = (u32)(cx * cy) >> 12;
    return m;
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Unk800B853C_Ent;

typedef struct {
    Unk800B853C_Ent *ent;
} Unk800B853C;

extern Unk800B853C D_800B853C;
extern s32 D_800B8528;

void func_8002CED0(void) {
    u16 *tbl = (u16 *)D_800B604C->vals;
    s16 i;
    Unk800B853C_Ent *e;
    s16 n;

    i = 0x7F;
    do {
        e = &D_800B853C.ent[tbl[i]];
        if (e->unk2 > 0x200) {
            e->unk2 -= 2;
        }
    } while (i--);
    n = func_80074910(0x80);
    tbl[n] = func_80074910(D_800B8528);
}

void func_8002CED0(void);

void func_8002CF80(void) {
    s16 *d = (s16 *)D_800B604C->vals;
    s16 i = 0x7F;

    do {
        d[i] = func_80074910(D_800B8528);
    } while (i--);
    D_800B604C->func = func_8002CED0;
}

void func_8002CFF8(s16 *pos, s16 tex, s16 z, s16 size, s16 ang) {
    s32 c = (D_80094174[(ang + 0x200) & 0xFFF] * size) >> 12;
    s32 s = (D_80094174[(ang + 0x600) & 0xFFF] * size) >> 12;
    POLY_FT4 *p = (POLY_FT4 *)D_800B5E0C;
    Unk8018CDD4 *t;

    if ((u8 *)p - D_800B5D6C > 0x12457U) {
        return;
    }
    p->x1 = pos[0] - c;
    p->y1 = s + pos[1];
    p->x2 = c + pos[0];
    p->y2 = pos[1] - s;
    p->x3 = pos[0] - s;
    p->y3 = pos[1] - c;
    p->x0 = s + pos[0];
    p->y0 = c + pos[1];
    t = &D_8018CDD4[tex];
    *(u32 *)&p->u0 = *(u32 *)&t->u0;
    *(u32 *)&p->u1 = *(u32 *)&t->u1;
    *(u16 *)&p->u2 = *(u16 *)&t->u2;
    *(u16 *)&p->u3 = *(u16 *)&t->u3;
    D_800B5E0C = (PackedFT4 *)(p + 1);
    AddPrim(D_800B62CC + z, p);
}

void func_8002D190(s16 *pos, s16 tex, s16 z, s16 size, s16 ang) {
    s32 c = (D_80094174[(ang + 0x200) & 0xFFF] * size) >> 12;
    s32 s = (D_80094174[(ang + 0x600) & 0xFFF] * size) >> 12;
    POLY_FT4 *p = D_800B63AC;
    POLY_FT4 *prim = p;
    u16 *t;

    if ((u8 *)p - D_800B6334 > 0xD7D7U) {
        return;
    }
    p->x1 = pos[0] - c;
    p->y1 = s + pos[1];
    p->x2 = c + pos[0];
    p->y2 = pos[1] - s;
    p->x3 = pos[0] - s;
    p->y3 = pos[1] - c;
    p->x0 = s + pos[0];
    p->y0 = c + pos[1];
    t = (u16 *)&D_8018CDD4[tex];
    *(u32 *)&p->u0 = *(u32 *)t;
    *(u32 *)&p->u1 = *(u32 *)(t + 8);
    *(u16 *)&p->u2 = t[4];
    *(u16 *)&p->u3 = t[5];
    SetPolyFT4(p);
    SetSemiTrans(p, 1);
    SetShadeTex(p, 1);
    p++;
    AddPrim(D_800B62CC + z, prim);
    D_800B63AC = p;
}

Unk80030328_Face *func_8002D358(u8 n, Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    while (n--) {
        if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B61CC, &D_800B642C) > 0) {
            prim = D_800B5E0C;
            tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
            prim->uv0 = tex[0];
            *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
            *(s16 *)&prim->uv2 = tex[4];
            *(s16 *)&prim->uv3 = tex[5];
            prim->clut = tex[(f->clut >> 8) + 12];
            D_800B5E0C = prim + 1;
            AddPrim(D_800B62CC + (D_800B61CC >> 3), prim);
        }
        f++;
    }
    return f;
}

Unk80030328_Face *func_8002D4A8(u8 n, Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    while (n--) {
        D_800B61CC = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B642C);
        prim = D_800B5E0C;
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[5];
        prim->clut = tex[(f->clut >> 8) + 12];
        D_800B5E0C = prim + 1;
        AddPrim(D_800B62CC + 0x3FB, prim);
        f++;
    }
    return f;
}

void func_8002D5DC(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B61CC, &D_800B642C) > 0) {
        prim = D_800B5E0C;
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[5];
        D_800B5E0C = prim + 1;
        prim->clut = tex[(f->clut >> 8) + 12];
        AddPrim(D_800B62CC + (D_800B61CC >> 3), prim);
    }
}

void func_8002D6F0(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B61CC, &D_800B642C) > 0 && !(D_800B642C & ~0x1FFF)) {
        prim = D_800B5E0C;
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
        prim->uv2 = tex[4];
        prim->uv3 = tex[5];
        prim->clut = tex[(f->clut >> 8) + 12];
        D_800B61CC -= 0x40;
        if (D_800B61CC < 0x58) {
            D_800B61CC = 0x58;
        }
        D_800B5E0C = prim + 1;
        AddPrim(D_800B62CC + (D_800B61CC >> 3), prim);
    }
}

void func_8002D84C(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    D_800B61CC = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B642C);
    if (!(D_800B642C & ~0x1FFF)) {
        D_800B61CC -= 0x40;
        if (D_800B61CC < 0x58) {
            D_800B61CC = 0x58;
        }
        prim = D_800B5E0C;
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[5];
        D_800B5E0C = prim + 1;
        prim->clut = tex[(f->clut >> 8) + 12];
        AddPrim(D_800B62CC + (D_800B61CC >> 3), prim);
    }
}

u8 func_8002D98C(s32 z) {
    s32 x = (s16)z;

    if (x < 0x400) {
        return 0;
    }
    if (x < 0x1000) {
        return (x - 0x400) / 24;
    }
    if (x < 0x3000) {
        x -= 0x1000;
        return 0x80 - ((ABS(x) << 7) >> 13);
    }
    return 0;
}

typedef struct {
    SVECTOR *v[4];
} Unk8002DA20_Face;

extern s32 D_800B6014;
extern s32 D_800B601C;
extern s32 D_800B602C;
extern s32 D_800B6034;

extern void func_80083C88(s32 *sz0, s32 *sz1, s32 *sz2, s32 *sz3);
extern u8 func_8002D98C(s32 z);

void func_8002DA20(Unk8002DA20_Face *f) {
    POLY_G4 *prim = D_800B63AC;
    POLY_G4 *start = prim;
    s32 c;
    s16 sum;

    if ((u8 *)prim - D_800B6334 > 0xD7D7U) {
        return;
    }
    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], (s32 *)&prim->x0, (s32 *)&prim->x1, (s32 *)&prim->x3, (s32 *)&prim->x2, &D_800B5CFC, &D_800B61CC, &D_800B642C) <= 0) {
        return;
    }
    if (D_800B642C & ~0x1FFF) {
        return;
    }
    func_80083C88(&D_800B6014, &D_800B601C, &D_800B602C, &D_800B6034);
    c = func_8002D98C(D_800B601C);
    prim->g1 = prim->r1 = c >> 1;
    prim->b1 = c;
    sum = c;
    c = func_8002D98C(D_800B602C);
    prim->g3 = prim->r3 = c >> 1;
    prim->b3 = c;
    sum += c;
    c = func_8002D98C(D_800B6014);
    prim->g0 = prim->r0 = c >> 1;
    prim->b0 = c;
    sum += c;
    c = func_8002D98C(D_800B6034);
    prim->g2 = prim->r2 = c >> 1;
    prim->b2 = c;
    sum += c;
    if (sum == 0) {
        return;
    }
    SetPolyG4(prim);
    if (D_800B601C < D_800B6014) {
        D_800B6014 = D_800B601C;
    }
    if (D_800B602C < D_800B6014) {
        D_800B6014 = D_800B602C;
    }
    if (D_800B6034 < D_800B6014) {
        D_800B6014 = D_800B6034;
    }
    prim++;
    D_800B61CC = (D_800B6014 >> 2) + 0x10C;
    AddPrim(D_800B62CC + (D_800B61CC >> 3), start);
    D_800B63AC = prim;
}

void func_8002DC70(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B61CC, &D_800B642C) > 0) {
        prim = D_800B5E0C;
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        prim->uv1 = tex[0];
        prim->uv0 = tex[2];
        *(s16 *)&prim->uv3 = tex[4];
        *(s16 *)&prim->uv2 = tex[5];
        prim->tpage = tex[3];
        D_800B5E0C = prim + 1;
        prim->clut = tex[(f->clut >> 8) + 12];
        AddPrim(D_800B62CC + (D_800B61CC >> 3), prim);
    }
}

void func_8002DD90(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    if (RotNclip4(f->v[0], f->v[1], f->v[2], f->v[3], &D_800B5E0C->xy2, &D_800B5E0C->xy3, &D_800B5E0C->xy1, &D_800B5E0C->xy0, &D_800B5CFC, &D_800B61CC, &D_800B642C) > 0) {
        prim = D_800B5E0C;
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        prim->uv1 = tex[0];
        prim->uv0 = tex[2];
        *(s16 *)&prim->uv3 = tex[4];
        *(s16 *)&prim->uv2 = tex[5];
        prim->tpage = tex[3];
        D_800B5E0C = prim + 1;
        prim->clut = tex[(f->clut >> 8) + 12];
        AddPrim(D_800B62CC + (D_800B61CC >> 3), prim);
    }
}

void func_8002DEB0(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    D_800B61CC = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B642C);
    prim = D_800B5E0C;
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[5];
    D_800B5E0C = prim + 1;
    prim->clut = tex[(f->clut >> 8) + 12];
    AddPrim(D_800B62CC + (D_800B61CC >> 3), prim);
}

extern s32 func_800857A8(s32 sxy0, s32 sxy1, s32 sxy2);
extern s32 D_800B61CC;

void func_8002DFB4(Unk80030328_Face *f) {
    u16 *tex;

    D_800B61CC = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B642C);
    if (func_800857A8(*(u32 *)&D_800B5E0C->xy0, *(u32 *)&D_800B5E0C->xy1, *(u32 *)&D_800B5E0C->xy2) < 0) {
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        D_800B5E0C->uv1 = tex[0];
        D_800B5E0C->uv0 = tex[2];
        *(s16 *)&D_800B5E0C->uv3 = tex[4];
        *(s16 *)&D_800B5E0C->uv2 = tex[5];
        D_800B5E0C->tpage = tex[3];
        D_800B5E0C->clut = tex[(f->clut >> 8) + 12];
    } else {
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        D_800B5E0C->uv0 = tex[0];
        *(u32 *)&D_800B5E0C->uv1 = *(u32 *)(tex + 8);
        *(s16 *)&D_800B5E0C->uv2 = tex[4];
        *(s16 *)&D_800B5E0C->uv3 = tex[5];
        D_800B5E0C->clut = tex[(f->clut >> 8) + 12];
    }
    D_800B61CC -= 0x80;
    if (D_800B61CC < 0x58) {
        D_800B61CC = 0x58;
    }
    AddPrim(D_800B62CC + (D_800B61CC >> 3), D_800B5E0C++);
}

void func_8002E174(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B642C);
    prim = D_800B5E0C;
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[5];
    prim->clut = tex[(f->clut >> 8) + 12];
    D_800B5E0C = prim + 1;
    AddPrim(D_800B62CC + 0x3FC, prim);
}

void func_8002E26C(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B61CC, &D_800B642C) > 0) {
        prim = D_800B5E0C;
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        *(u32 *)&prim->uv0 = *(u32 *)tex;
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[5];
        D_800B5E0C = prim + 1;
        AddPrim(D_800B62CC + D_800B5A7C, prim);
    }
}

void func_8002E368(Unk80030328_Face *f) {
    PackedFT3 *prim = D_800B63AC;
    u16 *tex;

    if (RotNclip3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B5CFC, &D_800B61CC, &D_800B642C) > 0) {
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        *(u32 *)&prim->uv0 = *(u32 *)tex;
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        AddPrim(D_800B62CC + D_800B5A7C, prim++);
        D_800B63AC = prim;
    }
}

void func_8002E454(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B642C);
    prim = D_800B5E0C;
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[5];
    prim->clut = tex[(f->clut >> 8) + 12];
    D_800B5E0C = prim + 1;
    AddPrim(D_800B62CC + 0x3FB, prim);
}

void func_8002E54C(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B642C);
    prim = D_800B5E0C;
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[5];
    prim->clut = tex[(f->clut >> 8) + 12];
    D_800B5E0C = prim + 1;
    AddPrim(D_800B62CC + 0x3FC, prim);
}

void func_8002E644(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B61CC, &D_800B642C) > 0) {
        prim = D_800B5E0C;
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[5];
        prim->clut = tex[(f->clut >> 8) + 12];
        D_800B5E0C = prim + 1;
        AddPrim(D_800B62CC + 0x3FC, prim);
    }
}

void func_8002E750(Unk80030328_Face *f) {
    PackedFT3 *prim = D_800B63AC;
    PackedFT3 *start = prim;
    u16 *tex;

    if ((u8 *)prim - D_800B6334 > 0xD7DFU) {
        return;
    }
    RotTransPers3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B5CFC, &D_800B642C);
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    prim->uv2 = tex[4];
    prim->clut = tex[(f->clut >> 8) + 12];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    prim++;
    AddPrim(D_800B62CC + 0x3FC, start);
    D_800B63AC = prim;
}

void func_8002E864(Unk80030328_Face *f) {
    PackedFT3 *prim = D_800B63AC;
    PackedFT3 *start = prim;
    u16 *tex;

    if ((u8 *)prim - D_800B6334 > 0xD7DFU) {
        return;
    }
    if (RotNclip3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B5CFC, &D_800B61CC, &D_800B642C) > 0) {
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->clut = tex[(f->clut >> 8) + 12];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        prim++;
        AddPrim(D_800B62CC + 0x3FC, start);
        D_800B63AC = prim;
    }
}

void func_8002E988(Unk80030328_Face *f) {
    PackedFT3 *prim = D_800B63AC;
    PackedFT3 *start = prim;
    u16 *tex;

    if ((u8 *)prim - D_800B6334 > 0xD7DFU) {
        return;
    }
    if (RotNclip3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B5CFC, &D_800B61CC, &D_800B642C) > 0) {
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->clut = tex[(f->clut >> 8) + 12];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        prim++;
        AddPrim(D_800B62CC + 0x3FB, start);
        D_800B63AC = prim;
    }
}

void func_8002EAAC(Unk80030328_Face *f) {
    PackedFT3 *prim = D_800B63AC;
    PackedFT3 *start = prim;
    u16 *tex;

    if ((u8 *)prim - D_800B6334 > 0xD7DFU) {
        return;
    }
    if (RotNclip3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B5CFC, &D_800B61CC, &D_800B642C) > 0) {
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->clut = tex[(f->clut >> 8) + 12];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        prim++;
        AddPrim(D_800B62CC + 0x3FC, start);
        D_800B63AC = prim;
    }
}

void func_8002EBD0(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    D_800B61CC = RotTransPers4(f->v[0], f->v[1], f->v[2], f->v[3], &D_800B5E0C->xy2, &D_800B5E0C->xy3, &D_800B5E0C->xy1, &D_800B5E0C->xy0, &D_800B5CFC, &D_800B642C);
    prim = D_800B5E0C;
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[5];
    D_800B5E0C = prim + 1;
    prim->clut = tex[(f->clut >> 8) + 12];
    AddPrim(D_800B62CC + (D_800B61CC >> 3), prim);
}

extern s32 D_800B64F4;
extern DVECTOR D_800B5710;
extern DVECTOR D_800B5714;

void func_8002ECD4(void) {
    SVECTOR v;

    v.vx = 0;
    v.vy = -0x400;
    v.vz = 0;
    D_800B64F4 = D_800B56AC;
    RotTrans(&v, &D_801F76D0, &D_800B642C);
    RotTrans(&D_800B5A74, &D_801F83D4, &D_800B642C);
    D_800B5710.vx = D_801F76D0.vx - D_801F83D4.vx;
    D_800B5710.vy = D_801F76D0.vy - D_801F83D4.vy;
    D_800B5714.vx = -((D_801F76D0.vy - D_801F83D4.vy) * 400) >> 10;
    D_800B5714.vy = ((D_801F76D0.vx - D_801F83D4.vx) * 25U) >> 6;
}

typedef struct {
    u32 tag;
    u32 code;
    s16 x0, y0;
    u32 uv0;
    s16 x1, y1;
    u32 uv1;
    s16 x2, y2;
    u16 uv2;
    u16 pad1;
    s16 x3, y3;
    u16 uv3;
    u16 pad2;
} Unk8002EDE4_Prim;

void func_8002EDE4(Unk80030328_Face *f) {
    u8 unused[8];
    s16 sxy[2];
    Unk8002EDE4_Prim *p;
    u16 *tex;
    s32 x, y, a, b;

    D_800B61CC = RotTransPers(f->v[0], (s32 *)sxy, &D_800B5CFC, &D_800B642C);
    if (D_800B61CC == 0) {
        return;
    }
    if (D_800B64F4 != D_800B56AC) {
        func_8002ECD4();
    }
    x = (D_800B5714.vx << 6) / D_800B61CC;
    y = (D_800B5714.vy << 6) / D_800B61CC;
    p = (Unk8002EDE4_Prim *)D_800B5E0C;
    p->x2 = sxy[0] - x;
    p->y2 = sxy[1] - y;
    p->x3 = x + sxy[0];
    p->y3 = y + sxy[1];
    a = (D_800B5710.vx << 6) / D_800B61CC;
    b = (D_800B5710.vy << 6) / D_800B61CC;
    sxy[0] -= a;
    sxy[1] -= b;
    p->x0 = sxy[0] - x;
    p->y0 = sxy[1] - y;
    p->x1 = x + sxy[0];
    p->y1 = y + sxy[1];
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    p->uv0 = *(u32 *)&tex[0];
    p->uv1 = *(u32 *)&tex[2];
    p->uv2 = tex[4];
    p->uv3 = tex[5];
    D_800B5E0C = (PackedFT4 *)(p + 1);
    AddPrim(D_800B62CC + 0x3FC, p);
}

void func_8002ECD4(void);
void func_80055868(void);

typedef struct {
    u8 pad0[0x118];
    s16 unk118;
    u8 pad11A[0xC2];
    s16 unk1DC;
} Unk8002F038_Car;

void func_8002F038(Unk80030328_Face *f) {
    u16 tile = f->tex;
    SVECTOR unused;
    DVECTOR pt;
    VECTOR unused2;
    POLY_FT4 *prim;
    u16 *tex;
    s32 w;
    s32 h;
    s32 w2;
    s32 h2;

    D_800B61CC = RotTransPers(f->v[0], (s32 *)&pt, &D_800B5CFC, &D_800B642C);
    if (D_800B61CC < 0x80 && pt.vx > 0 && pt.vx < 0x140) {
        if (((Unk8002F038_Car *)D_800B659C)->unk1DC == 0) {
            ((Unk8002F038_Car *)D_800B659C)->unk1DC = 8;
            func_80055868();
            ((Unk8002F038_Car *)D_800B659C)->unk118 = func_80074910(0x40) - 0x20;
        }
    }
    if (D_800B61CC == 0) {
        return;
    }
    if (D_800B64F4 != D_800B56AC) {
        func_8002ECD4();
    }
    if (D_800B61CC > 0x720) {
        w = D_800B5714.vx;
        w <<= 6;
        w /= D_800B61CC;
        h = D_800B5714.vy;
        h <<= 6;
        h /= D_800B61CC;
        ((POLY_FT4 *)D_800B5E0C)->x2 = pt.vx - w;
        ((POLY_FT4 *)D_800B5E0C)->y2 = pt.vy - h;
        ((POLY_FT4 *)D_800B5E0C)->x3 = w + pt.vx;
        ((POLY_FT4 *)D_800B5E0C)->y3 = h + pt.vy;
        pt.vx -= (D_800B5710.vx << 6) / D_800B61CC;
        pt.vy -= (D_800B5710.vy << 6) / D_800B61CC;
        ((POLY_FT4 *)D_800B5E0C)->x0 = pt.vx - w;
        ((POLY_FT4 *)D_800B5E0C)->y0 = pt.vy - h;
        ((POLY_FT4 *)D_800B5E0C)->x1 = w + pt.vx;
        ((POLY_FT4 *)D_800B5E0C)->y1 = h + pt.vy;
        tex = (u16 *)((u8 *)&D_8018CDD4[4] + tile);
        *(u32 *)&((POLY_FT4 *)D_800B5E0C)->u0 = ((u32 *)tex)[0];
        *(u32 *)&((POLY_FT4 *)D_800B5E0C)->u1 = ((u32 *)tex)[1];
        *(u16 *)&((POLY_FT4 *)D_800B5E0C)->u2 = tex[4];
        *(u16 *)&((POLY_FT4 *)D_800B5E0C)->u3 = tex[5];
        AddPrim(D_800B62CC + (D_800B61CC >> 3), D_800B5E0C++);
    } else {
        w2 = D_800B5714.vx;
        w2 <<= 6;
        w2 /= D_800B61CC;
        h2 = D_800B5714.vy;
        h2 <<= 6;
        h2 /= D_800B61CC;
        prim = (POLY_FT4 *)D_800B5E0C;
        prim[3].x3 = w2 + pt.vx;
        prim[3].y3 = h2 + pt.vy;
        prim[2].x3 = prim[3].x2 = pt.vx;
        prim[2].y3 = prim[3].y2 = pt.vy;
        prim[2].x2 = pt.vx - w2;
        prim[2].y2 = pt.vy - h2;
        pt.vx -= (D_800B5710.vx << 5) / D_800B61CC;
        pt.vy -= (D_800B5710.vy << 5) / D_800B61CC;
        prim[1].x3 = prim[3].x1 = w2 + pt.vx;
        prim[1].y3 = prim[3].y1 = pt.vy + h2;
        prim[0].x3 = prim[1].x2 = prim[2].x1 = prim[3].x0 = pt.vx;
        prim[0].y3 = prim[1].y2 = prim[2].y1 = prim[3].y0 = pt.vy;
        prim[0].x2 = prim[2].x0 = pt.vx - w2;
        prim[0].y2 = prim[2].y0 = pt.vy - h2;
        pt.vx -= (D_800B5710.vx << 5) / D_800B61CC;
        pt.vy -= (D_800B5710.vy << 5) / D_800B61CC;
        prim[1].x1 = w2 + pt.vx;
        prim[1].y1 = h2 + pt.vy;
        prim[0].x1 = prim[1].x0 = pt.vx;
        prim[0].y1 = prim[1].y0 = pt.vy;
        prim[0].x0 = pt.vx - w2;
        prim[0].y0 = pt.vy - h2;
        tex = (u16 *)((u8 *)D_8018CDD4 + tile);
        *(u32 *)&prim[0].u0 = ((u32 *)tex)[0];
        *(u32 *)&prim[0].u1 = ((u32 *)tex)[1];
        *(u16 *)&prim[0].u2 = tex[4];
        *(u16 *)&prim[0].u3 = tex[5];
        tex = (u16 *)((u8 *)&D_8018CDD4[1] + tile);
        *(u32 *)&prim[1].u0 = ((u32 *)tex)[0];
        *(u32 *)&prim[1].u1 = ((u32 *)tex)[1];
        *(u16 *)&prim[1].u2 = tex[4];
        *(u16 *)&prim[1].u3 = tex[5];
        tex = (u16 *)((u8 *)&D_8018CDD4[2] + tile);
        *(u32 *)&prim[2].u0 = ((u32 *)tex)[0];
        *(u32 *)&prim[2].u1 = ((u32 *)tex)[1];
        *(u16 *)&prim[2].u2 = tex[4];
        *(u16 *)&prim[2].u3 = tex[5];
        tex = (u16 *)((u8 *)&D_8018CDD4[3] + tile);
        *(u32 *)&prim[3].u0 = ((u32 *)tex)[0];
        *(u32 *)&prim[3].u1 = ((u32 *)tex)[1];
        *(u16 *)&prim[3].u2 = tex[4];
        *(u16 *)&prim[3].u3 = tex[5];
        AddPrim(D_800B62CC + (D_800B61CC >> 3), &prim[0]);
        AddPrim(D_800B62CC + (D_800B61CC >> 3), &prim[1]);
        AddPrim(D_800B62CC + (D_800B61CC >> 3), &prim[2]);
        AddPrim(D_800B62CC + (D_800B61CC >> 3), &prim[3]);
        D_800B5E0C = (PackedFT4 *)(prim + 4);
    }
}

void func_8002F748(Unk80030328_Face *f) {
    u8 unused[8];
    s16 sxy[2];
    Unk8002EDE4_Prim *p;
    u16 *tex;
    s32 x, y, a, b;

    D_800B61CC = RotTransPers(f->v[0], (s32 *)sxy, &D_800B5CFC, &D_800B642C);
    if (D_800B61CC <= 0x40) {
        return;
    }
    D_800B61CC -= 0x40;
    if (D_800B64F4 != D_800B56AC) {
        func_8002ECD4();
    }
    x = (D_800B5714.vx << 4) / D_800B61CC;
    y = (D_800B5714.vy << 4) / D_800B61CC;
    p = (Unk8002EDE4_Prim *)D_800B5E0C;
    p->x2 = sxy[0] - x;
    p->y2 = sxy[1] - y;
    p->x3 = x + sxy[0];
    p->y3 = y + sxy[1];
    a = (D_800B5710.vx << 4) / D_800B61CC;
    b = (D_800B5710.vy << 4) / D_800B61CC;
    sxy[0] -= a;
    sxy[1] -= b;
    p->x0 = sxy[0] - x;
    p->y0 = sxy[1] - y;
    p->x1 = x + sxy[0];
    p->y1 = y + sxy[1];
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    p->uv0 = *(u32 *)&tex[0];
    p->uv1 = *(u32 *)&tex[2];
    p->uv2 = tex[4];
    p->uv3 = tex[5];
    D_800B5E0C = (PackedFT4 *)(p + 1);
    AddPrim(D_800B62CC + (D_800B61CC >> 3), p);
}

void func_8002F9B0(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    D_800B61CC = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B642C);
    prim = D_800B5E0C;
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[5];
    prim->clut = tex[(f->clut >> 8) + 12];
    D_800B5E0C = prim + 1;
    AddPrim(D_800B62CC + 0x3FB, prim);
}

void func_8002FAB0(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B642C);
    prim = D_800B5E0C;
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[5];
    prim->clut = tex[(f->clut >> 8) + 12];
    D_800B5E0C = prim + 1;
    AddPrim(D_800B62CC + 0x3FC, prim);
}

void func_8002FBA8(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    D_800B61CC = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B642C);
    prim = D_800B5E0C;
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[5];
    prim->clut = tex[(f->clut >> 8) + 12];
    D_800B5E0C = prim + 1;
    AddPrim(D_800B62CC + 0x3FC, prim);
}

void func_8002FCA8(Unk80030328_Face *f) {
    PackedFT3 *prim = D_800B63AC;
    PackedFT3 *start = prim;
    u16 *tex;

    if ((u8 *)prim - D_800B6334 > 0xD7DFU) {
        return;
    }
    RotTransPers3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B5CFC, &D_800B642C);
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    prim->uv2 = tex[4];
    prim->clut = tex[(f->clut >> 8) + 12];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    prim++;
    AddPrim(D_800B62CC + 0x3FC, start);
    D_800B63AC = prim;
}

void func_8002FDBC(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B642C);
    prim = D_800B5E0C;
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[5];
    prim->clut = tex[(f->clut >> 8) + 12];
    D_800B5E0C = prim + 1;
    AddPrim(D_800B62CC + 0x3FC, prim);
}

void func_8002FEB4(Unk80030328_Face *f) {
    PackedFT3 *prim = D_800B63AC;
    PackedFT3 *start = prim;
    u16 *tex;

    if ((u8 *)prim - D_800B6334 > 0xD7DFU) {
        return;
    }
    if (RotNclip3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B5CFC, &D_800B61CC, &D_800B642C) > 0) {
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->clut = tex[(f->clut >> 8) + 12];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        prim++;
        AddPrim(D_800B62CC + 0x3FC, start);
        D_800B63AC = prim;
    }
}

void func_8002FFD8(Unk80030328_Face *f) {
    PackedFT3 *prim = D_800B63AC;
    PackedFT3 *start = prim;
    u16 *tex;

    if ((u8 *)prim - D_800B6334 > 0xD7DFU) {
        return;
    }
    if (RotNclip3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B5CFC, &D_800B61CC, &D_800B642C) > 0) {
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->clut = tex[(f->clut >> 8) + 12];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        prim++;
        AddPrim(D_800B62CC + 0x3FC, start);
        D_800B63AC = prim;
    }
}

void func_800300FC(Unk80030328_Face *f) {
    PackedFT3 *prim = D_800B63AC;
    PackedFT3 *start = prim;
    u16 *tex;

    if ((u8 *)prim - D_800B6334 > 0xD7DFU) {
        return;
    }
    if (RotNclip3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B5CFC, &D_800B61CC, &D_800B642C) > 0) {
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->clut = tex[(f->clut >> 8) + 12];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        prim++;
        AddPrim(D_800B62CC + 0x3FB, start);
        D_800B63AC = prim;
    }
}

void func_80030220(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    D_800B61CC = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B642C);
    prim = D_800B5E0C;
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv1 = tex[0];
    prim->uv0 = tex[2];
    *(s16 *)&prim->uv3 = tex[4];
    *(s16 *)&prim->uv2 = tex[5];
    prim->tpage = tex[3];
    prim->clut = tex[(f->clut >> 8) + 12];
    D_800B5E0C = prim + 1;
    AddPrim(D_800B62CC + 0x3FB, prim);
}

void func_80030328(Unk80030328_Face *f) {
    PackedFT4 *prim = D_800B63AC;
    PackedFT4 *q = D_800B5E0C;
    u16 *tex;

    D_800B61CC = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &q->xy0, &q->xy1, &q->xy3, &q->xy2, &D_800B5CFC, &D_800B642C);
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
    prim->uv2 = tex[4];
    prim->uv3 = tex[5];
    prim->clut = tex[(f->clut >> 8) + 12];
    SetPolyFT4(prim);
    SetShadeTex(prim, 1);
    SetSemiTrans(prim, 1);
    AddPrim(D_800B62CC + (D_800B61CC >> 3), prim++);
    D_800B63AC = prim;
}

void func_80030464(Unk80030328_Face *f) {
    PackedFT4 *prim = D_800B63AC;
    PackedFT4 *q = D_800B5E0C;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &q->xy0, &q->xy1, &q->xy3, &q->xy2, &D_800B5CFC, &D_800B61CC, &D_800B642C) > 0) {
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
        prim->uv2 = tex[4];
        prim->uv3 = tex[5];
        prim->clut = tex[(f->clut >> 8) + 12];
        SetPolyFT4(prim);
        SetShadeTex(prim, 1);
        SetSemiTrans(prim, 1);
        AddPrim(D_800B62CC + (D_800B61CC >> 3), prim++);
        D_800B63AC = prim;
    }
}

void func_800305A8(Unk80030328_Face *f) {
    PackedFT3 *prim = D_800B63AC;
    u16 *tex;

    D_800B61CC = RotTransPers3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B5CFC, &D_800B642C);
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    prim->uv2 = tex[4];
    prim->clut = tex[(f->clut >> 8) + 12];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    AddPrim(D_800B62CC + (D_800B61CC >> 3), prim++);
    D_800B63AC = prim;
}

void func_800306B0(Unk80030328_Face *f) {
    PackedFT3 *prim = D_800B63AC;
    u16 *tex;

    if (RotNclip3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B5CFC, &D_800B61CC, &D_800B642C) > 0) {
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->clut = tex[(f->clut >> 8) + 12];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        AddPrim(D_800B62CC + (D_800B61CC >> 3), prim++);
        D_800B63AC = prim;
    }
}

void func_800307C0(Unk80030328_Face *f) {
    PackedFT3 *prim = D_800B63AC;
    u16 *tex;

    D_800B61CC = RotTransPers3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B5CFC, &D_800B642C);
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    prim->uv2 = tex[4];
    prim->clut = tex[(f->clut >> 8) + 12];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    SetSemiTrans(prim, 1);
    AddPrim(D_800B62CC + (D_800B61CC >> 3), prim++);
    D_800B63AC = prim;
}

void func_800308D4(Unk80030328_Face *f) {
    PackedFT3 *prim = D_800B63AC;
    u16 *tex;

    if (RotNclip3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B5CFC, &D_800B61CC, &D_800B642C) > 0) {
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->clut = tex[(f->clut >> 8) + 12];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        SetSemiTrans(prim, 1);
        AddPrim(D_800B62CC + (D_800B61CC >> 3), prim++);
        D_800B63AC = prim;
    }
}

void func_800309F0(Unk80030328_Face *f) {
    PackedFT3 *prim = D_800B63AC;
    u16 *tex;

    if (RotNclip3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B5CFC, &D_800B61CC, &D_800B642C) > 0) {
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->clut = tex[(f->clut >> 8) + 12];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        AddPrim(D_800B62CC + (D_800B61CC >> 3), prim++);
        D_800B63AC = prim;
    }
}

void func_80030B00(Unk80030328_Face *f) {
    PackedFT3 *prim = D_800B63AC;
    u16 *tex;

    D_800B61CC = RotTransPers3(f->v[0], f->v[1], f->v[2], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B5CFC, &D_800B642C);
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    prim->uv2 = tex[4];
    prim->clut = tex[(f->clut >> 8) + 12];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    AddPrim(D_800B62CC + ((D_800B61CC + 64) >> 3), prim++);
    D_800B63AC = prim;
}

void func_80030C0C(Unk80030328_Face *f) {
    PackedFT4 *prim = D_800B63AC;
    PackedFT4 *q = D_800B5E0C;
    u16 *tex;

    D_800B61CC = RotTransPers4(f->v[0], f->v[1], f->v[2], f->v[3], &q->xy2, &q->xy3, &q->xy1, &q->xy0, &D_800B5CFC, &D_800B642C);
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
    prim->uv2 = tex[4];
    prim->uv3 = tex[5];
    prim->clut = tex[(f->clut >> 8) + 12];
    SetPolyFT4(prim);
    SetShadeTex(prim, 1);
    AddPrim(D_800B62CC + ((D_800B61CC + 0x40) >> 3), prim++);
    D_800B63AC = prim;
}

void func_80030D40(Unk80030328_Face *f) {
    PackedFT4 *prim = D_800B63AC;
    PackedFT4 *q = D_800B5E0C;
    u16 *tex;

    if (RotNclip4(f->v[0], f->v[1], f->v[2], f->v[3], &q->xy2, &q->xy3, &q->xy1, &q->xy0, &D_800B5CFC, &D_800B61CC, &D_800B642C) > 0) {
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
        prim->uv2 = tex[4];
        prim->uv3 = tex[5];
        prim->clut = tex[(f->clut >> 8) + 12];
        SetPolyFT4(prim);
        SetShadeTex(prim, 1);
        AddPrim(D_800B62CC + (D_800B61CC >> 3), prim++);
        D_800B63AC = prim;
    }
}

void func_80030E78(Unk80030328_Face *f) {
    PackedFT4 *prim = D_800B63AC;
    PackedFT4 *q = D_800B5E0C;
    u16 *tex;

    D_800B61CC = RotTransPers4(f->v[0], f->v[1], f->v[2], f->v[3], &q->xy2, &q->xy3, &q->xy1, &q->xy0, &D_800B5CFC, &D_800B642C);
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
    prim->uv2 = tex[4];
    prim->uv3 = tex[5];
    prim->clut = tex[(f->clut >> 8) + 12];
    SetPolyFT4(prim);
    SetShadeTex(prim, 1);
    SetSemiTrans(prim, 1);
    AddPrim(D_800B62CC + (D_800B61CC >> 3), prim++);
    D_800B63AC = prim;
}

void func_80030FB4(Unk80030328_Face *f) {
    PackedFT4 *prim = D_800B63AC;
    PackedFT4 *q = D_800B5E0C;
    u16 *tex;

    if (RotNclip4(f->v[0], f->v[1], f->v[2], f->v[3], &q->xy2, &q->xy3, &q->xy1, &q->xy0, &D_800B5CFC, &D_800B61CC, &D_800B642C) > 0) {
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
        prim->uv2 = tex[4];
        prim->uv3 = tex[5];
        prim->clut = tex[(f->clut >> 8) + 12];
        SetPolyFT4(prim);
        SetShadeTex(prim, 1);
        SetSemiTrans(prim, 1);
        AddPrim(D_800B62CC + (D_800B61CC >> 3), prim++);
        D_800B63AC = prim;
    }
}

void func_800310F8(Unk80030328_Face *f) {
    PackedFT3 *prim = D_800B63AC;
    u16 *tex;

    D_800B61CC = RotTransPers3(f->v[0], f->v[1], f->v[2], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B5CFC, &D_800B642C);
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    prim->uv2 = tex[4];
    prim->clut = tex[(f->clut >> 8) + 12];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    AddPrim(D_800B62CC + (D_800B61CC >> 3), prim++);
    D_800B63AC = prim;
}

void func_80031200(Unk80030328_Face *f) {
    PackedFT3 *prim = D_800B63AC;
    u16 *tex;

    if (RotNclip3(f->v[0], f->v[1], f->v[2], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B5CFC, &D_800B61CC, &D_800B642C) > 0) {
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->clut = tex[(f->clut >> 8) + 12];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        AddPrim(D_800B62CC + (D_800B61CC >> 3), prim++);
        D_800B63AC = prim;
    }
}

void func_80031310(Unk80030328_Face *f) {
    PackedFT3 *prim = D_800B63AC;
    u16 *tex;

    D_800B61CC = RotTransPers3(f->v[0], f->v[1], f->v[2], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B5CFC, &D_800B642C);
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    prim->uv2 = tex[4];
    prim->clut = tex[(f->clut >> 8) + 12];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    SetSemiTrans(prim, 1);
    AddPrim(D_800B62CC + (D_800B61CC >> 3), prim++);
    D_800B63AC = prim;
}

void func_80031424(Unk80030328_Face *f) {
    PackedFT3 *prim = D_800B63AC;
    u16 *tex;

    if (RotNclip3(f->v[0], f->v[1], f->v[2], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B5CFC, &D_800B61CC, &D_800B642C) > 0) {
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->clut = tex[(f->clut >> 8) + 12];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        SetSemiTrans(prim, 1);
        AddPrim(D_800B62CC + (D_800B61CC >> 3), prim++);
        D_800B63AC = prim;
    }
}

void func_80031540(void) {
}

extern s16 D_800B60CC;
extern s16 D_800B5696;
extern s16 D_800B5694;

void func_80031548(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B61CC, &D_800B642C) > 0) {
        prim = D_800B5E0C;
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex + D_800B60CC * 40);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[5];
        D_800B5E0C = prim + 1;
        prim->clut = tex[(f->clut >> 8) + 12];
        AddPrim(D_800B62CC + (D_800B61CC >> 3), prim);
    }
}

void func_80031674(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B61CC, &D_800B642C) > 0) {
        prim = D_800B5E0C;
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex + D_800BA1E8[f->tex & 7]);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[5];
        D_800B5E0C = prim + 1;
        prim->clut = tex[(f->clut >> 8) + 12];
        AddPrim(D_800B62CC + (D_800B61CC >> 3), prim);
    }
}

void func_800317A8(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B61CC, &D_800B642C) > 0) {
        prim = D_800B5E0C;
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex + D_800B5694 * 40);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[5];
        D_800B5E0C = prim + 1;
        prim->clut = tex[(f->clut >> 8) + 12];
        AddPrim(D_800B62CC + (D_800B61CC >> 3), prim);
    }
}

void func_800318D4(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B61CC, &D_800B642C) > 0) {
        prim = D_800B5E0C;
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex + D_800B5696 * 40);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[5];
        D_800B5E0C = prim + 1;
        prim->clut = tex[(f->clut >> 8) + 12];
        AddPrim(D_800B62CC + (D_800B61CC >> 3), prim);
    }
}

typedef struct {
    u32 uv0;
    u32 uv1;
    u16 uv2;
    u16 uv3;
    u32 uv1b;
    u32 uv1c;
    u8 pad14[0x14];
} TexWords;

void func_80031A00(Unk80030328_Face *f) {
    POLY_FT4 *prim = D_800B63AC;
    u16 *tex;
    Unk8018CDD4 *e;
    POLY_FT4 *q;
    s16 cx;
    s32 cy;
    s32 dy;
    s16 y;
    s16 w;

    if ((u32)((u8 *)prim - D_800B6334) <= 0xD7D7 && RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B61CC, &D_800B642C) > 0) {
        e = &D_8018CDD4[D_800B5694];
        tex = (u16 *)(f->tex + (s32)e);
        q = (POLY_FT4 *)D_800B5E0C;
        *(u16 *)&q->u0 = tex[0];
        *(u32 *)&q->u1 = *(u32 *)(tex + 8);
        *(u16 *)&q->u2 = tex[4];
        *(u16 *)&q->u3 = tex[5];
        q->clut = tex[(f->clut >> 8) + 12];
        cx = (q->x0 + q->x1 + q->x2 + q->x3) >> 2;
        cy = (q->y0 + q->y1 + q->y2 + q->y3) >> 2;
        dy = ((q->y0 - q->y2) * 3) >> 3;
        AddPrim(D_800B62CC + (D_800B61CC >> 3), D_800B5E0C++);
        if (D_800B5694 != 0) {
            y = cy - dy;
        } else {
            y = cy + dy;
        }
        w = 0x8000 / D_800B61CC;
        if (w < 0x10) {
            w = 0x10;
        }
        prim->x0 = prim->x2 = cx - w;
        prim->x1 = prim->x3 = cx + w;
        prim->y0 = prim->y1 = y - w;
        prim->y2 = prim->y3 = y + w;
        tex = (u16 *)&D_8018CDD4[582];
        *(u16 *)&prim->u0 = tex[0];
        *(u32 *)&prim->u1 = *(u32 *)(tex + 8);
        *(u16 *)&prim->u2 = tex[4];
        *(u16 *)&prim->u3 = tex[5];
        prim->clut = tex[(f->clut >> 8) + 12];
        SetPolyFT4(prim);
        SetSemiTrans(prim, 1);
        if (D_800B5694 != 0) {
            prim->r0 = 0;
            prim->g0 = 0x40;
        } else {
            prim->r0 = 0x40;
            prim->g0 = 0;
        }
        prim->b0 = 0;
        D_800B61CC -= 0x40;
        if (D_800B61CC > 8) {
            AddPrim(D_800B62CC + (D_800B61CC >> 3), prim++);
            D_800B63AC = prim;
        }
    }
}

void func_80031D38(Unk80030328_Face *f) {
    POLY_FT4 *prim = D_800B63AC;
    u16 *tex;
    Unk8018CDD4 *e;
    POLY_FT4 *q;
    s16 cx;
    s32 cy;
    s32 dy;
    s16 y;
    s16 w;

    if ((u32)((u8 *)prim - D_800B6334) <= 0xD7D7 && RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B61CC, &D_800B642C) > 0) {
        e = &D_8018CDD4[D_800B5696];
        tex = (u16 *)(f->tex + (s32)e);
        q = (POLY_FT4 *)D_800B5E0C;
        *(u16 *)&q->u0 = tex[0];
        *(u32 *)&q->u1 = *(u32 *)(tex + 8);
        *(u16 *)&q->u2 = tex[4];
        *(u16 *)&q->u3 = tex[5];
        q->clut = tex[(f->clut >> 8) + 12];
        cx = (q->x0 + q->x1 + q->x2 + q->x3) >> 2;
        cy = (q->y0 + q->y1 + q->y2 + q->y3) >> 2;
        dy = ((q->y0 - q->y2) * 3) >> 3;
        AddPrim(D_800B62CC + (D_800B61CC >> 3), D_800B5E0C++);
        if (D_800B5694 != 0) {
            y = cy + dy;
        } else {
            y = cy - dy;
        }
        w = 0x8000 / D_800B61CC;
        if (w < 0x10) {
            w = 0x10;
        }
        prim->x0 = prim->x2 = cx - w;
        prim->x1 = prim->x3 = cx + w;
        prim->y0 = prim->y1 = y - w;
        prim->y2 = prim->y3 = y + w;
        tex = (u16 *)&D_8018CDD4[582];
        *(u16 *)&prim->u0 = tex[0];
        *(u32 *)&prim->u1 = *(u32 *)(tex + 8);
        *(u16 *)&prim->u2 = tex[4];
        *(u16 *)&prim->u3 = tex[5];
        prim->clut = tex[(f->clut >> 8) + 12];
        SetPolyFT4(prim);
        SetSemiTrans(prim, 1);
        if (D_800B5696 != 0) {
            prim->r0 = 0;
            prim->g0 = 0x40;
        } else {
            prim->r0 = 0x40;
            prim->g0 = 0;
        }
        prim->b0 = 0;
        D_800B61CC -= 0x80;
        if (D_800B61CC > 8) {
            AddPrim(D_800B62CC + (D_800B61CC >> 3), prim++);
            D_800B63AC = prim;
        }
    }
}

extern s16 D_800B5DE4;

void func_80032070(Unk80030328_Face *f) {
    POLY_FT4 *p = (POLY_FT4 *)D_800B63AC;
    PackedFT4 *prim;
    u16 *tex;
    s16 x;
    s16 y;
    s16 size;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B61CC, &D_800B642C) > 0) {
        prim = D_800B5E0C;
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        *(u32 *)&prim->uv0 = *(u32 *)tex;
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[5];
        if (!(D_800B642C & ~0x1FFF) && D_800B61CC >= 0x20) {
            x = (((POLY_FT4 *)prim)->x0 + ((POLY_FT4 *)prim)->x1 + ((POLY_FT4 *)prim)->x2 + ((POLY_FT4 *)prim)->x3) >> 2;
            y = (((POLY_FT4 *)prim)->y0 + ((POLY_FT4 *)prim)->y1 + ((POLY_FT4 *)prim)->y2 + ((POLY_FT4 *)prim)->y3) >> 2;
            if (D_800B61CC > 0x40) {
                D_800B5E0C = prim + 1;
                AddPrim(D_800B62CC + ((D_800B61CC - 0x40) >> 3), prim);
            } else {
                D_800B5E0C = prim + 1;
                AddPrim(D_800B62CC + 3, prim);
            }
            if (D_800B5DE4 != 0) {
                size = 0x4000 / D_800B61CC;
                if (size < 2) {
                    size = 2;
                }
                p->x0 = p->x2 = x - size;
                p->x1 = p->x3 = x + size;
                p->y0 = p->y1 = y - size;
                *(u32 *)&p->u0 = ((TexWords *)D_8018CDD4)[581].uv0;
                p->y2 = p->y3 = y + size;
                *(u32 *)&p->u1 = ((TexWords *)D_8018CDD4)[581].uv1c;
                *(u16 *)&p->u2 = ((TexWords *)D_8018CDD4)[581].uv2;
                *(u16 *)&p->u3 = ((TexWords *)D_8018CDD4)[581].uv3;
                SetPolyFT4(p);
                SetSemiTrans(p, 1);
                D_800B61CC -= 0x100;
                if (D_800B61CC > 8) {
                    AddPrim(D_800B62CC + (D_800B61CC >> 3), p++);
                    D_800B63AC = p;
                }
            }
        }
    }
}

extern s16 D_800B5DEC;

void func_80032354(Unk80030328_Face *f) {
    POLY_FT4 *p = (POLY_FT4 *)D_800B63AC;
    PackedFT4 *prim;
    u16 *tex;
    s16 x;
    s16 y;
    s16 size;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B61CC, &D_800B642C) > 0) {
        prim = D_800B5E0C;
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        *(u32 *)&prim->uv0 = *(u32 *)tex;
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[5];
        if (!(D_800B642C & ~0x1FFF) && D_800B61CC >= 0x20) {
            x = (((POLY_FT4 *)prim)->x0 + ((POLY_FT4 *)prim)->x1 + ((POLY_FT4 *)prim)->x2 + ((POLY_FT4 *)prim)->x3) >> 2;
            y = (((POLY_FT4 *)prim)->y0 + ((POLY_FT4 *)prim)->y1 + ((POLY_FT4 *)prim)->y2 + ((POLY_FT4 *)prim)->y3) >> 2;
            if (D_800B61CC > 0x40) {
                D_800B5E0C = prim + 1;
                AddPrim(D_800B62CC + ((D_800B61CC - 0x40) >> 3), prim);
            } else {
                D_800B5E0C = prim + 1;
                AddPrim(D_800B62CC + 3, prim);
            }
            if (D_800B5DEC != 0) {
                size = 0x4000 / D_800B61CC;
                if (size < 2) {
                    size = 2;
                }
                p->x0 = p->x2 = x - size;
                p->x1 = p->x3 = x + size;
                p->y0 = p->y1 = y - size;
                *(u32 *)&p->u0 = ((TexWords *)D_8018CDD4)[580].uv0;
                p->y2 = p->y3 = y + size;
                *(u32 *)&p->u1 = ((TexWords *)D_8018CDD4)[580].uv1c;
                *(u16 *)&p->u2 = ((TexWords *)D_8018CDD4)[580].uv2;
                *(u16 *)&p->u3 = ((TexWords *)D_8018CDD4)[580].uv3;
                SetPolyFT4(p);
                SetSemiTrans(p, 1);
                D_800B61CC -= 0x100;
                if (D_800B61CC > 8) {
                    AddPrim(D_800B62CC + (D_800B61CC >> 3), p++);
                    D_800B63AC = p;
                }
            }
        }
    }
}

Unk80030328_Face *func_80032638(u8 n, Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    while (n--) {
        if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B61CC, &D_800B642C) > 0 && D_800B61CC >= 0x21 && D_800B61CC < 0x1770 && !(D_800B642C & ~0x1FFF)) {
            prim = D_800B5E0C;
            tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
            prim->uv0 = tex[0];
            *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
            *(s16 *)&prim->uv2 = tex[4];
            *(s16 *)&prim->uv3 = tex[5];
            prim->clut = tex[D_801F6C20[(D_800B61CC >> 7) + (f->clut & 0x700)]];
            D_800B5E0C = prim + 1;
            AddPrim(D_800B62CC + (D_800B61CC >> 3), prim);
        }
        f++;
    }
    return f;
}

Unk80030328_Face *func_800327CC(u8 n, Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    while (n--) {
        D_800B61CC = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B642C);
        if (D_800B61CC < 0x21 || D_800B61CC >= 0x1770 || (D_800B642C & ~0x1FFF)) {
            continue;
        }
        D_800B61CC += 0x12C;
        prim = D_800B5E0C;
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[5];
        prim->clut = tex[D_801F6C20[(D_800B61CC >> 7) + (f->clut & 0x700)]];
        D_800B5E0C = prim + 1;
        AddPrim(D_800B62CC + (D_800B61CC >> 3), prim);
        f++;
    }
    return f;
}

void func_8003295C(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B61CC, &D_800B642C) > 0 && D_800B61CC >= 0x20 && D_800B61CC < 0x1771 && !(D_800B642C & ~0x1FFF)) {
        prim = D_800B5E0C;
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[5];
        prim->clut = tex[D_801F6C20[(D_800B61CC >> 7) + (f->clut & 0x700)]];
        D_800B5E0C = prim + 1;
        AddPrim(D_800B62CC + (D_800B61CC >> 3), prim);
    }
}

void func_80032AB8(void) {
}

void func_80032AC0(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B61CC, &D_800B642C) > 0 && D_800B61CC >= 0x20 && D_800B61CC < 0x1771 && !(D_800B642C & ~0x1FFF)) {
        prim = D_800B5E0C;
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        prim->uv1 = tex[0];
        prim->uv0 = tex[2];
        *(s16 *)&prim->uv3 = tex[4];
        *(s16 *)&prim->uv2 = tex[5];
        prim->tpage = tex[3];
        prim->clut = tex[D_801F6C20[(D_800B61CC >> 7) + (f->clut & 0x700)]];
        D_800B5E0C = prim + 1;
        AddPrim(D_800B62CC + (D_800B61CC >> 3), prim);
    }
}

void func_80032C28(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    D_800B61CC = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B642C);
    if (D_800B61CC >= 0x20 && D_800B61CC < 0x1771 && !(D_800B642C & ~0x1FFF)) {
        prim = D_800B5E0C;
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[5];
        prim->clut = tex[D_801F6C20[(D_800B61CC >> 7) + (f->clut & 0x700)]];
        D_800B5E0C = prim + 1;
        AddPrim(D_800B62CC + (D_800B61CC >> 3), prim);
    }
}

void func_80032D70(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    D_800B61CC = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B642C) + 0x12C;
    if (D_800B61CC >= 0x20 && D_800B61CC < 0x1771 && !(D_800B642C & ~0x1FFF)) {
        prim = D_800B5E0C;
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[5];
        prim->clut = tex[D_801F6C20[(D_800B61CC >> 7) + (f->clut & 0x700)]];
        D_800B5E0C = prim + 1;
        AddPrim(D_800B62CC + (D_800B61CC >> 3), prim);
    }
}

void func_80032EB8(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    D_800B61CC = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B642C) + 0x12C;
    if (D_800B61CC >= 0x20 && D_800B61CC < 0x1771 && !(D_800B642C & ~0x1FFF)) {
        prim = D_800B5E0C;
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        prim->uv1 = tex[0];
        prim->uv0 = tex[2];
        *(s16 *)&prim->uv3 = tex[4];
        *(s16 *)&prim->uv2 = tex[5];
        prim->tpage = tex[3];
        prim->clut = tex[D_801F6C20[(D_800B61CC >> 7) + (f->clut & 0x700)]];
        D_800B5E0C = prim + 1;
        AddPrim(D_800B62CC + (D_800B61CC >> 3), prim);
    }
}

void func_8003300C(Unk80030328_Face *f) {
    PackedFT3 *prim = D_800B63AC;
    PackedFT3 *start = prim;
    u16 *tex;

    if ((u8 *)prim - D_800B6334 > 0xD7DFU) {
        return;
    }
    if (RotNclip3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B5CFC, &D_800B61CC, &D_800B642C) > 0 && D_800B61CC >= 0x20 && D_800B61CC < 0x1771 && !(D_800B642C & ~0x1FFF)) {
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->clut = tex[D_801F6C20[(D_800B61CC >> 7) + (f->clut & 0x700)]];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        prim++;
        AddPrim(D_800B62CC + (D_800B61CC >> 3), start);
        D_800B63AC = prim;
    }
}

void func_80033190(Unk80030328_Face *f) {
    PackedFT3 *prim = D_800B63AC;
    PackedFT3 *start = prim;
    u16 *tex;

    if ((u8 *)prim - D_800B6334 > 0xD7DFU) {
        return;
    }
    D_800B61CC = RotTransPers3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B5CFC, &D_800B642C);
    if (D_800B61CC >= 0x20 && D_800B61CC < 0x1771 && !(D_800B642C & ~0x1FFF)) {
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->clut = tex[D_801F6C20[(D_800B61CC >> 7) + (f->clut & 0x700)]];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        prim++;
        AddPrim(D_800B62CC + (D_800B61CC >> 3), start);
        D_800B63AC = prim;
    }
}

void func_80033300(Unk80030328_Face *f) {
    PackedFT3 *prim = D_800B63AC;
    PackedFT3 *start = prim;
    u16 *tex;

    if ((u8 *)prim - D_800B6334 > 0xD7DFU) {
        return;
    }
    D_800B61CC = RotTransPers3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B5CFC, &D_800B642C) + 0x12C;
    if (D_800B61CC >= 0x20 && D_800B61CC < 0x1771 && !(D_800B642C & ~0x1FFF)) {
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->clut = tex[D_801F6C20[(D_800B61CC >> 7) + (f->clut & 0x700)]];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        prim++;
        AddPrim(D_800B62CC + (D_800B61CC >> 3), start);
        D_800B63AC = prim;
    }
}

void func_800358C0(s32 *xy, VECTOR *v);
s16 func_8004ED7C(PackedFT4 *p);
void func_80035540(POLY_FT4 *p, POLY_FT4 *q);

void func_80033470(Unk80030328_Face *f) {
    PackedFT4 *prim;
    HalfUvFT3 *t;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    D_800B61CC = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B642C);
    if (D_800B642C & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B642C);
        RotTrans(f->v[1], &v1, &D_800B642C);
        RotTrans(f->v[2], &v2, &D_800B642C);
        RotTrans(f->v[3], &v3, &D_800B642C);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        func_800358C0(&D_800B5E0C->xy0, &v3);
        func_800358C0(&D_800B5E0C->xy1, &v2);
        func_800358C0(&D_800B5E0C->xy3, &v1);
        func_800358C0(&D_800B5E0C->xy2, &v0);
        D_800B61CC = v0.vz >> 2;
        if (D_800B61CC < 0x58) {
            D_800B61CC = 0x58;
        }
    }
    prim = D_800B5E0C;
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[5];
    prim->clut = tex[D_801F6C20[(D_800B61CC >> 7) + (f->clut & 0x700)]];
    D_800B61CC += 0x12C;
    switch (func_8004ED7C(prim)) {
    case 1:
        t = D_800B63AC;
        *(u32 *)&t->uv0 = *(u32 *)&D_800B5E0C->uv0;
        *(u32 *)&t->uv1 = *(u32 *)&D_800B5E0C->uv1;
        *(u32 *)&t->uv2 = *(u32 *)&D_800B5E0C->uv2;
        *(s32 *)&t->x0 = D_800B5E0C->xy0;
        *(s32 *)&t->x1 = D_800B5E0C->xy1;
        *(s32 *)&t->x2 = D_800B5E0C->xy2;
        SetPolyFT3(t);
        SetShadeTex(t, 1);
        if (D_800B61CC < 0x58) {
            D_800B61CC = 0x58;
        }
        AddPrim(D_800B62CC + (D_800B61CC >> 3), t++);
        D_800B63AC = t;
        break;
    case 0:
        func_80035540((POLY_FT4 *)D_800B5E0C, (POLY_FT4 *)(D_800B5E0C + 1));
        AddPrim(D_800B62CC + (D_800B61CC >> 3), D_800B5E0C++);
        AddPrim(D_800B62CC + (D_800B61CC >> 3), D_800B5E0C++);
        break;
    }
}

void func_800337E4(Unk80030328_Face *f) {
    PackedFT4 *prim;
    HalfUvFT3 *t;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    D_800B61CC = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B642C);
    if (D_800B642C & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B642C);
        RotTrans(f->v[1], &v1, &D_800B642C);
        RotTrans(f->v[2], &v2, &D_800B642C);
        RotTrans(f->v[3], &v3, &D_800B642C);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        func_800358C0(&D_800B5E0C->xy0, &v3);
        func_800358C0(&D_800B5E0C->xy1, &v2);
        func_800358C0(&D_800B5E0C->xy3, &v1);
        func_800358C0(&D_800B5E0C->xy2, &v0);
        D_800B61CC = v0.vz >> 2;
        if (D_800B61CC < 0x58) {
            D_800B61CC = 0x58;
        }
    }
    prim = D_800B5E0C;
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[5];
    prim->clut = tex[D_801F6C20[(D_800B61CC >> 7) + (f->clut & 0x700)]];
    switch (func_8004ED7C(prim)) {
    case 1:
        t = D_800B63AC;
        *(u32 *)&t->uv0 = *(u32 *)&D_800B5E0C->uv0;
        *(u32 *)&t->uv1 = *(u32 *)&D_800B5E0C->uv1;
        *(u32 *)&t->uv2 = *(u32 *)&D_800B5E0C->uv2;
        *(s32 *)&t->x0 = D_800B5E0C->xy0;
        *(s32 *)&t->x1 = D_800B5E0C->xy1;
        *(s32 *)&t->x2 = D_800B5E0C->xy2;
        SetPolyFT3(t);
        SetShadeTex(t, 1);
        if (D_800B61CC < 0x58) {
            D_800B61CC = 0x58;
        }
        AddPrim(D_800B62CC + (D_800B61CC >> 3), t++);
        D_800B63AC = t;
        break;
    case 0:
        func_80035540((POLY_FT4 *)D_800B5E0C, (POLY_FT4 *)(D_800B5E0C + 1));
        AddPrim(D_800B62CC + (D_800B61CC >> 3), D_800B5E0C++);
        AddPrim(D_800B62CC + (D_800B61CC >> 3), D_800B5E0C++);
        break;
    }
}

void func_80033B50(Unk80030328_Face *f) {
    PackedFT4 *prim;
    HalfUvFT3 *t;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    D_800B61CC = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B642C);
    if (D_800B642C & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B642C);
        RotTrans(f->v[1], &v1, &D_800B642C);
        RotTrans(f->v[2], &v2, &D_800B642C);
        RotTrans(f->v[3], &v3, &D_800B642C);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        func_800358C0(&D_800B5E0C->xy0, &v3);
        func_800358C0(&D_800B5E0C->xy1, &v2);
        func_800358C0(&D_800B5E0C->xy3, &v1);
        func_800358C0(&D_800B5E0C->xy2, &v0);
        D_800B61CC = v0.vz >> 2;
        if (D_800B61CC < 0x58) {
            D_800B61CC = 0x58;
        }
    }
    prim = D_800B5E0C;
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv1 = tex[0];
    prim->uv0 = tex[2];
    *(s16 *)&prim->uv3 = tex[4];
    *(s16 *)&prim->uv2 = tex[5];
    prim->tpage = tex[3];
    prim->clut = tex[D_801F6C20[(D_800B61CC >> 7) + (f->clut & 0x700)]];
    D_800B61CC += 0x12C;
    switch (func_8004ED7C(prim)) {
    case 1:
        t = D_800B63AC;
        *(u32 *)&t->uv0 = *(u32 *)&D_800B5E0C->uv0;
        *(u32 *)&t->uv1 = *(u32 *)&D_800B5E0C->uv1;
        *(u32 *)&t->uv2 = *(u32 *)&D_800B5E0C->uv2;
        *(s32 *)&t->x0 = D_800B5E0C->xy0;
        *(s32 *)&t->x1 = D_800B5E0C->xy1;
        *(s32 *)&t->x2 = D_800B5E0C->xy2;
        SetPolyFT3(t);
        SetShadeTex(t, 1);
        if (D_800B61CC < 0x58) {
            D_800B61CC = 0x58;
        }
        AddPrim(D_800B62CC + (D_800B61CC >> 3), t++);
        D_800B63AC = t;
        break;
    case 0:
        func_80035540((POLY_FT4 *)D_800B5E0C, (POLY_FT4 *)(D_800B5E0C + 1));
        AddPrim(D_800B62CC + (D_800B61CC >> 3), D_800B5E0C++);
        AddPrim(D_800B62CC + (D_800B61CC >> 3), D_800B5E0C++);
        break;
    }
}

void func_80033ECC(Unk80030328_Face *f) {
    PackedFT4 *prim;
    HalfUvFT3 *t;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    D_800B61CC = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B642C);
    if (D_800B642C & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B642C);
        RotTrans(f->v[1], &v1, &D_800B642C);
        RotTrans(f->v[2], &v2, &D_800B642C);
        RotTrans(f->v[3], &v3, &D_800B642C);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        func_800358C0(&D_800B5E0C->xy0, &v3);
        func_800358C0(&D_800B5E0C->xy1, &v2);
        func_800358C0(&D_800B5E0C->xy3, &v1);
        func_800358C0(&D_800B5E0C->xy2, &v0);
        D_800B61CC = v0.vz >> 2;
        if (D_800B61CC < 0x58) {
            D_800B61CC = 0x58;
        }
    }
    prim = D_800B5E0C;
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv1 = tex[0];
    prim->uv0 = tex[2];
    *(s16 *)&prim->uv3 = tex[4];
    *(s16 *)&prim->uv2 = tex[5];
    prim->tpage = tex[3];
    prim->clut = tex[D_801F6C20[(D_800B61CC >> 7) + (f->clut & 0x700)]];
    switch (func_8004ED7C(prim)) {
    case 1:
        t = D_800B63AC;
        *(u32 *)&t->uv0 = *(u32 *)&D_800B5E0C->uv0;
        *(u32 *)&t->uv1 = *(u32 *)&D_800B5E0C->uv1;
        *(u32 *)&t->uv2 = *(u32 *)&D_800B5E0C->uv2;
        *(s32 *)&t->x0 = D_800B5E0C->xy0;
        *(s32 *)&t->x1 = D_800B5E0C->xy1;
        *(s32 *)&t->x2 = D_800B5E0C->xy2;
        SetPolyFT3(t);
        SetShadeTex(t, 1);
        if (D_800B61CC < 0x58) {
            D_800B61CC = 0x58;
        }
        AddPrim(D_800B62CC + (D_800B61CC >> 3), t++);
        D_800B63AC = t;
        break;
    case 0:
        func_80035540((POLY_FT4 *)D_800B5E0C, (POLY_FT4 *)(D_800B5E0C + 1));
        AddPrim(D_800B62CC + (D_800B61CC >> 3), D_800B5E0C++);
        AddPrim(D_800B62CC + (D_800B61CC >> 3), D_800B5E0C++);
        break;
    }
}

extern void SetPolyGT4(void *p);

void func_80034240(Unk80030328_Face *f) {
    PackedGT4 *prim = D_800B63AC;
    PackedGT4 *start = prim;
    u16 *tex;

    if ((u8 *)prim - D_800B6334 > 0xD7CBU) {
        return;
    }
    if (D_800B613C == 7) {
        return;
    }
    D_800B61CC = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &D_800B5CFC, &D_800B642C);
    if (D_800B61CC >= 0x20 && D_800B61CC < 0x1771 && !(D_800B642C & ~0x1FFF)) {
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        prim->uv0 = tex[0];
        prim->uv1 = tex[0x12];
        prim->uv2 = tex[4];
        prim->uv3 = tex[6];
        prim->tpage = tex[3];
        prim->clut = tex[D_801F6C20[(D_800B61CC >> 7) + (f->clut & 0x700)]];
        prim->r0 = 0;
        prim->g0 = 0;
        prim->b0 = 0;
        prim->r1 = 0;
        prim->g1 = 0;
        prim->b1 = 0;
        prim->r2 = 0x80;
        prim->g2 = 0x80;
        prim->b2 = 0x80;
        prim->r3 = 0x80;
        prim->g3 = 0x80;
        prim->b3 = 0x80;
        SetPolyGT4(prim);
        prim++;
        AddPrim(D_800B62CC + (D_800B61CC >> 3), start);
        D_800B63AC = prim;
    }
}

void func_80034414(Unk80030328_Face *f) {
    HalfUvFT3 *prim = D_800B63AC;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    if ((u32)((u8 *)prim - D_800B6334) > 0xD7DF) {
        return;
    }
    D_800B61CC = RotTransPers3(f->v[2], f->v[1], f->v[0], (s32 *)&prim->x0, (s32 *)&prim->x1, (s32 *)&prim->x2, &D_800B5CFC, &D_800B642C);
    if (D_800B642C & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B642C);
        RotTrans(f->v[1], &v1, &D_800B642C);
        RotTrans(f->v[2], &v2, &D_800B642C);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0) {
            return;
        }
        func_800358C0((s32 *)&prim->x0, &v2);
        func_800358C0((s32 *)&prim->x1, &v1);
        func_800358C0((s32 *)&prim->x2, &v0);
        D_800B61CC = v0.vz >> 2;
        if (D_800B61CC < 0) {
            D_800B61CC = 0;
        }
    } else {
        if (prim->y0 > 0x1FE) {
            prim->y0 = 0x1FE;
        }
        if (prim->y0 < -0x1F4) {
            prim->y0 = -0x1F4;
        }
        if (prim->y1 > 0x1FE) {
            prim->y1 = 0x1FE;
        }
        if (prim->y1 < -0x1F4) {
            prim->y1 = -0x1F4;
        }
        if (prim->y2 > 0x1FE) {
            prim->y2 = 0x1FE;
        }
        if (prim->y2 < -0x1F4) {
            prim->y2 = -0x1F4;
        }
        if (prim->x0 > 0x26C) {
            prim->x0 = 0x26C;
        }
        if (prim->x0 < -0x12C) {
            prim->x0 = -0x12C;
        }
        if (prim->x1 > 0x26C) {
            prim->x1 = 0x26C;
        }
        if (prim->x1 < -0x12C) {
            prim->x1 = -0x12C;
        }
        if (prim->x2 > 0x26C) {
            prim->x2 = 0x26C;
        }
        if (prim->x2 < -0x12C) {
            prim->x2 = -0x12C;
        }
    }
    if (D_800B61CC < 0x20 || D_800B61CC > 0x1770 || (D_800B642C & ~0x1FFF)) {
        return;
    }
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    prim->uv2 = tex[4];
    prim->clut = tex[D_801F6C20[(D_800B61CC >> 7) + (f->clut & 0x700)]];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    AddPrim(D_800B62CC + (D_800B61CC >> 3), prim++);
    D_800B63AC = prim;
}

void func_80034768(Unk80030328_Face *f) {
    HalfUvFT3 *prim = D_800B63AC;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    if ((u32)((u8 *)prim - D_800B6334) > 0xD7DF) {
        return;
    }
    if (RotNclip3(f->v[2], f->v[1], f->v[0], (s32 *)&prim->x0, (s32 *)&prim->x1, (s32 *)&prim->x2, &D_800B5CFC, &D_800B61CC, &D_800B642C) <= 0) {
        return;
    }
    if (D_800B642C & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B642C);
        RotTrans(f->v[1], &v1, &D_800B642C);
        RotTrans(f->v[2], &v2, &D_800B642C);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0) {
            return;
        }
        func_800358C0((s32 *)&prim->x0, &v2);
        func_800358C0((s32 *)&prim->x1, &v1);
        func_800358C0((s32 *)&prim->x2, &v0);
        D_800B61CC = v0.vz >> 2;
        if (D_800B61CC < 0) {
            D_800B61CC = 0;
        }
    } else {
        if (prim->y0 > 0x1FE) {
            prim->y0 = 0x1FE;
        }
        if (prim->y0 < -0x1F4) {
            prim->y0 = -0x1F4;
        }
        if (prim->y1 > 0x1FE) {
            prim->y1 = 0x1FE;
        }
        if (prim->y1 < -0x1F4) {
            prim->y1 = -0x1F4;
        }
        if (prim->y2 > 0x1FE) {
            prim->y2 = 0x1FE;
        }
        if (prim->y2 < -0x1F4) {
            prim->y2 = -0x1F4;
        }
        if (prim->x0 > 0x26C) {
            prim->x0 = 0x26C;
        }
        if (prim->x0 < -0x12C) {
            prim->x0 = -0x12C;
        }
        if (prim->x1 > 0x26C) {
            prim->x1 = 0x26C;
        }
        if (prim->x1 < -0x12C) {
            prim->x1 = -0x12C;
        }
        if (prim->x2 > 0x26C) {
            prim->x2 = 0x26C;
        }
        if (prim->x2 < -0x12C) {
            prim->x2 = -0x12C;
        }
    }
    if (D_800B61CC < 0x20 || D_800B61CC > 0x1770 || (D_800B642C & ~0x1FFF)) {
        return;
    }
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    prim->uv2 = tex[4];
    prim->clut = tex[D_801F6C20[(D_800B61CC >> 7) + (f->clut & 0x700)]];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    AddPrim(D_800B62CC + (D_800B61CC >> 3), prim++);
    D_800B63AC = prim;
}

void func_80034AC8(Unk80030328_Face *f) {
    HalfUvFT3 *prim = D_800B63AC;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    if ((u32)((u8 *)prim - D_800B6334) > 0xD7DF) {
        return;
    }
    D_800B61CC = RotTransPers3(f->v[2], f->v[1], f->v[0], (s32 *)&prim->x0, (s32 *)&prim->x1, (s32 *)&prim->x2, &D_800B5CFC, &D_800B642C);
    if (D_800B642C & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B642C);
        RotTrans(f->v[1], &v1, &D_800B642C);
        RotTrans(f->v[2], &v2, &D_800B642C);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0) {
            return;
        }
        func_800358C0((s32 *)&prim->x0, &v2);
        func_800358C0((s32 *)&prim->x1, &v1);
        func_800358C0((s32 *)&prim->x2, &v0);
        D_800B61CC = v0.vz >> 2;
        if (D_800B61CC < 0) {
            D_800B61CC = 0;
        }
    } else {
        if (prim->y0 > 0x1FE) {
            prim->y0 = 0x1FE;
        }
        if (prim->y0 < -0x1F4) {
            prim->y0 = -0x1F4;
        }
        if (prim->y1 > 0x1FE) {
            prim->y1 = 0x1FE;
        }
        if (prim->y1 < -0x1F4) {
            prim->y1 = -0x1F4;
        }
        if (prim->y2 > 0x1FE) {
            prim->y2 = 0x1FE;
        }
        if (prim->y2 < -0x1F4) {
            prim->y2 = -0x1F4;
        }
        if (prim->x0 > 0x26C) {
            prim->x0 = 0x26C;
        }
        if (prim->x0 < -0x12C) {
            prim->x0 = -0x12C;
        }
        if (prim->x1 > 0x26C) {
            prim->x1 = 0x26C;
        }
        if (prim->x1 < -0x12C) {
            prim->x1 = -0x12C;
        }
        if (prim->x2 > 0x26C) {
            prim->x2 = 0x26C;
        }
        if (prim->x2 < -0x12C) {
            prim->x2 = -0x12C;
        }
    }
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    *(s16 *)&prim->uv2 = tex[4];
    prim->clut = tex[D_801F6C20[(D_800B61CC >> 7) + (f->clut & 0x700)]];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    D_800B61CC += 0x12C;
    if (D_800B61CC < 0x20 || D_800B61CC > 0x1770 || (D_800B642C & ~0x1FFF)) {
        return;
    }
    AddPrim(D_800B62CC + (D_800B61CC >> 3), prim++);
    D_800B63AC = prim;
}

s32 func_800857A8(s32 xy0, s32 xy1, s32 xy2);

void func_80034E24(Unk80030328_Face *f) {
    PackedFT4 *prim;
    HalfUvFT3 *t;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    D_800B61CC = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B642C);
    if (D_800B642C & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B642C);
        RotTrans(f->v[1], &v1, &D_800B642C);
        RotTrans(f->v[2], &v2, &D_800B642C);
        RotTrans(f->v[3], &v3, &D_800B642C);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        func_800358C0(&D_800B5E0C->xy0, &v3);
        func_800358C0(&D_800B5E0C->xy1, &v2);
        func_800358C0(&D_800B5E0C->xy3, &v1);
        func_800358C0(&D_800B5E0C->xy2, &v0);
        D_800B61CC = v0.vz >> 2;
        if (D_800B61CC < 0) {
            D_800B61CC = 0;
        }
    }
    if (D_800B61CC < 0x20 || D_800B61CC > 0x1770 || (D_800B642C & ~0x1FFF)) {
        return;
    }
    if (func_800857A8(D_800B5E0C->xy0, D_800B5E0C->xy1, D_800B5E0C->xy3) <= 0) {
        return;
    }
    prim = D_800B5E0C;
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[5];
    prim->clut = tex[D_801F6C20[(D_800B61CC >> 7) + (f->clut & 0x700)]];
    switch (func_8004ED7C(prim)) {
    case 1:
        t = D_800B63AC;
        *(u32 *)&t->uv0 = *(u32 *)&D_800B5E0C->uv0;
        *(u32 *)&t->uv1 = *(u32 *)&D_800B5E0C->uv1;
        *(u32 *)&t->uv2 = *(u32 *)&D_800B5E0C->uv2;
        *(s32 *)&t->x0 = D_800B5E0C->xy0;
        *(s32 *)&t->x1 = D_800B5E0C->xy1;
        *(s32 *)&t->x2 = D_800B5E0C->xy2;
        SetPolyFT3(t);
        SetShadeTex(t, 1);
        if (D_800B61CC < 0x58) {
            D_800B61CC = 0x58;
        }
        AddPrim(D_800B62CC + (D_800B61CC >> 3), t++);
        D_800B63AC = t;
        break;
    case 0:
        func_80035540((POLY_FT4 *)D_800B5E0C, (POLY_FT4 *)(D_800B5E0C + 1));
        AddPrim(D_800B62CC + (D_800B61CC >> 3), D_800B5E0C++);
        AddPrim(D_800B62CC + (D_800B61CC >> 3), D_800B5E0C++);
        break;
    }
}

void func_800351E8(Unk80030328_Face *f) {
    PackedFT4 *prim;
    HalfUvFT3 *t;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    D_800B61CC = RotTransPers4(f->v[0], f->v[1], f->v[2], f->v[3], &D_800B5E0C->xy2, &D_800B5E0C->xy3, &D_800B5E0C->xy1, &D_800B5E0C->xy0, &D_800B5CFC, &D_800B642C);
    if (D_800B642C & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B642C);
        RotTrans(f->v[1], &v1, &D_800B642C);
        RotTrans(f->v[2], &v2, &D_800B642C);
        RotTrans(f->v[3], &v3, &D_800B642C);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        func_800358C0(&D_800B5E0C->xy0, &v3);
        func_800358C0(&D_800B5E0C->xy1, &v2);
        func_800358C0(&D_800B5E0C->xy3, &v1);
        func_800358C0(&D_800B5E0C->xy2, &v0);
        D_800B61CC = v0.vz >> 2;
        if (D_800B61CC < 0x58) {
            D_800B61CC = 0x58;
        }
    }
    prim = D_800B5E0C;
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv1 = tex[0];
    prim->uv0 = tex[2];
    *(s16 *)&prim->uv3 = tex[4];
    *(s16 *)&prim->uv2 = tex[5];
    prim->tpage = tex[3];
    prim->clut = tex[(f->clut >> 8) + 12];
    switch (func_8004ED7C(prim)) {
    case 1:
        t = D_800B63AC;
        *(u32 *)&t->uv0 = *(u32 *)&D_800B5E0C->uv0;
        *(u32 *)&t->uv1 = *(u32 *)&D_800B5E0C->uv1;
        *(u32 *)&t->uv2 = *(u32 *)&D_800B5E0C->uv2;
        *(s32 *)&t->x0 = D_800B5E0C->xy0;
        *(s32 *)&t->x1 = D_800B5E0C->xy1;
        *(s32 *)&t->x2 = D_800B5E0C->xy2;
        SetPolyFT3(t);
        SetShadeTex(t, 1);
        if (D_800B61CC < 0x58) {
            D_800B61CC = 0x58;
        }
        AddPrim(D_800B62CC + (D_800B61CC >> 3), t++);
        D_800B63AC = t;
        break;
    case 0:
        func_80035540((POLY_FT4 *)D_800B5E0C, (POLY_FT4 *)(D_800B5E0C + 1));
        AddPrim(D_800B62CC + (D_800B61CC >> 3), D_800B5E0C++);
        AddPrim(D_800B62CC + (D_800B61CC >> 3), D_800B5E0C++);
        break;
    }
}

void func_80035540(POLY_FT4 *p, POLY_FT4 *q) {
    *(u32 *)&q->u0 = *(u32 *)&p->u0;
    *(u32 *)&q->u1 = *(u32 *)&p->u1;
    *(u16 *)&q->u3 = *(u16 *)&p->u3;
    *(u32 *)&q->x0 = *(u32 *)&p->x0;
    *(u32 *)&q->x3 = *(u32 *)&p->x3;
    *(u32 *)&q->x1 = *(u32 *)&p->x2;
    q->x2 = p->x2 = (p->x0 + p->x1 + p->x2 + p->x3) >> 2;
    q->y2 = p->y2 = (p->y0 + p->y1 + p->y2 + p->y3) >> 2;
    *(u16 *)&q->u1 = *(u16 *)&p->u2;
    q->u2 = p->u2 = (p->u0 + p->u1 + p->u2 + p->u3) >> 2;
    q->v2 = p->v2 = (p->v0 + p->v1 + p->v2 + p->v3) >> 2;
}

void func_80035638(POLY_FT4 *p, POLY_FT4 *q) {
    *(u32 *)&q->u2 = *(u32 *)&p->u2;
    *(u32 *)&q->u3 = *(u32 *)&p->u3;
    q->clut = p->clut;
    q->tpage = p->tpage;
    *(u32 *)&q->x2 = *(u32 *)&p->x2;
    *(u32 *)&q->x3 = *(u32 *)&p->x3;
    q->x0 = p->x2 = (p->x0 + p->x2 + 1) >> 1;
    q->y0 = p->y2 = (p->y0 + p->y2 + 1) >> 1;
    q->x1 = p->x3 = (p->x1 + p->x3 + 1) >> 1;
    q->y1 = p->y3 = (p->y1 + p->y3 + 1) >> 1;
    q->u0 = p->u2 = (p->u0 + p->u2) >> 1;
    q->v0 = p->v2 = (p->v0 + p->v2) >> 1;
    q->u1 = p->u3 = (p->u1 + p->u3) >> 1;
    q->v1 = p->v3 = (p->v1 + p->v3) >> 1;
}

void func_80035774(POLY_FT4 *p, POLY_FT4 *q) {
    *(u32 *)&q->u1 = *(u32 *)&p->u1;
    *(u32 *)&q->u3 = *(u32 *)&p->u3;
    q->clut = p->clut;
    q->tpage = p->tpage;
    *(u32 *)&q->x1 = *(u32 *)&p->x1;
    *(u32 *)&q->x3 = *(u32 *)&p->x3;
    q->x0 = p->x1 = (p->x0 + p->x1 + 1) >> 1;
    q->y0 = p->y1 = (p->y0 + p->y1 + 1) >> 1;
    q->x2 = p->x3 = (p->x3 + p->x2 + 1) >> 1;
    q->y2 = p->y3 = (p->y3 + p->y2 + 1) >> 1;
    q->u0 = p->u1 = (p->u0 + p->u1 + 1) >> 1;
    q->v0 = p->v1 = (p->v0 + p->v1 + 1) >> 1;
    q->u2 = p->u3 = (p->u3 + p->u2 + 1) >> 1;
    q->v2 = p->v3 = (p->v3 + p->v2 + 1) >> 1;
}

void func_800358C0(s32 *xy, VECTOR *v) {
    s16 *p = (s16 *)xy;
    s32 x;
    s32 y;

    if (v->vz < 16) {
        x = D_800B5E5C + v->vx * 16;
        y = D_800B5E64 + v->vy * 16 + D_800B6364;
    } else {
        x = D_800B5E5C + (v->vx << 8) / v->vz;
        y = D_800B5E64 + (v->vy << 8) / v->vz + D_800B6364;
    }
    if (x > 620) {
        x = 620;
    }
    if (x < -300) {
        x = -300;
    }
    if (y > 510) {
        y = 510;
    }
    if (y < -500) {
        y = -500;
    }
    p[0] = x;
    p[1] = y;
}

void func_800359E4(Unk80030328_Face *f) {
    HalfUvFT3 *prim = D_800B63AC;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    if ((u32)((u8 *)prim - D_800B6334) > 0xD7DF) {
        return;
    }
    D_800B61CC = RotTransPers3(f->v[2], f->v[1], f->v[0], (s32 *)&prim->x0, (s32 *)&prim->x1, (s32 *)&prim->x2, &D_800B5CFC, &D_800B642C);
    if (D_800B642C & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B642C);
        RotTrans(f->v[1], &v1, &D_800B642C);
        RotTrans(f->v[2], &v2, &D_800B642C);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0) {
            return;
        }
        func_800358C0((s32 *)&prim->x0, &v2);
        func_800358C0((s32 *)&prim->x1, &v1);
        func_800358C0((s32 *)&prim->x2, &v0);
        D_800B61CC = v0.vz >> 2;
        if (D_800B61CC < 0x58) {
            D_800B61CC = 0x58;
        }
    } else {
        if (prim->y0 > 0x1FE) {
            prim->y0 = 0x1FE;
        }
        if (prim->y0 < -0x1F4) {
            prim->y0 = -0x1F4;
        }
        if (prim->y1 > 0x1FE) {
            prim->y1 = 0x1FE;
        }
        if (prim->y1 < -0x1F4) {
            prim->y1 = -0x1F4;
        }
        if (prim->y2 > 0x1FE) {
            prim->y2 = 0x1FE;
        }
        if (prim->y2 < -0x1F4) {
            prim->y2 = -0x1F4;
        }
        if (prim->x0 > 0x26C) {
            prim->x0 = 0x26C;
        }
        if (prim->x0 < -0x12C) {
            prim->x0 = -0x12C;
        }
        if (prim->x1 > 0x26C) {
            prim->x1 = 0x26C;
        }
        if (prim->x1 < -0x12C) {
            prim->x1 = -0x12C;
        }
        if (prim->x2 > 0x26C) {
            prim->x2 = 0x26C;
        }
        if (prim->x2 < -0x12C) {
            prim->x2 = -0x12C;
        }
    }
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    prim->uv2 = tex[4];
    prim->clut = tex[(f->clut >> 8) + 12];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    AddPrim(D_800B62CC + (D_800B61CC >> 3), prim++);
    D_800B63AC = prim;
}

void func_80035CF0(Unk80030328_Face *f) {
    HalfUvFT3 *prim = D_800B63AC;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    if ((u32)((u8 *)prim - D_800B6334) > 0xD7DF) {
        return;
    }
    if (RotNclip3(f->v[2], f->v[1], f->v[0], (s32 *)&prim->x0, (s32 *)&prim->x1, (s32 *)&prim->x2, &D_800B5CFC, &D_800B61CC, &D_800B642C) <= 0) {
        return;
    }
    if (D_800B642C & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B642C);
        RotTrans(f->v[1], &v1, &D_800B642C);
        RotTrans(f->v[2], &v2, &D_800B642C);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0) {
            return;
        }
        func_800358C0((s32 *)&prim->x0, &v2);
        func_800358C0((s32 *)&prim->x1, &v1);
        func_800358C0((s32 *)&prim->x2, &v0);
        D_800B61CC = v0.vz >> 2;
        if (D_800B61CC < 0x58) {
            D_800B61CC = 0x58;
        }
    } else {
        if (prim->y0 > 0x1FE) {
            prim->y0 = 0x1FE;
        }
        if (prim->y0 < -0x1F4) {
            prim->y0 = -0x1F4;
        }
        if (prim->y1 > 0x1FE) {
            prim->y1 = 0x1FE;
        }
        if (prim->y1 < -0x1F4) {
            prim->y1 = -0x1F4;
        }
        if (prim->y2 > 0x1FE) {
            prim->y2 = 0x1FE;
        }
        if (prim->y2 < -0x1F4) {
            prim->y2 = -0x1F4;
        }
        if (prim->x0 > 0x26C) {
            prim->x0 = 0x26C;
        }
        if (prim->x0 < -0x12C) {
            prim->x0 = -0x12C;
        }
        if (prim->x1 > 0x26C) {
            prim->x1 = 0x26C;
        }
        if (prim->x1 < -0x12C) {
            prim->x1 = -0x12C;
        }
        if (prim->x2 > 0x26C) {
            prim->x2 = 0x26C;
        }
        if (prim->x2 < -0x12C) {
            prim->x2 = -0x12C;
        }
    }
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    prim->uv2 = tex[4];
    prim->clut = tex[(f->clut >> 8) + 12];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    AddPrim(D_800B62CC + (D_800B61CC >> 3), prim++);
    D_800B63AC = prim;
}

void func_80036008(Unk80030328_Face *f) {
    HalfUvFT3 *prim = D_800B63AC;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    if ((u32)((u8 *)prim - D_800B6334) > 0xD7DF) {
        return;
    }
    RotTransPers3(f->v[2], f->v[1], f->v[0], (s32 *)&prim->x0, (s32 *)&prim->x1, (s32 *)&prim->x2, &D_800B5CFC, &D_800B642C);
    if (D_800B642C & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B642C);
        RotTrans(f->v[1], &v1, &D_800B642C);
        RotTrans(f->v[2], &v2, &D_800B642C);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0) {
            return;
        }
        func_800358C0((s32 *)&prim->x0, &v2);
        func_800358C0((s32 *)&prim->x1, &v1);
        func_800358C0((s32 *)&prim->x2, &v0);
    } else {
        if (prim->y0 > 0x1FE) {
            prim->y0 = 0x1FE;
        }
        if (prim->y0 < -0x1F4) {
            prim->y0 = -0x1F4;
        }
        if (prim->y1 > 0x1FE) {
            prim->y1 = 0x1FE;
        }
        if (prim->y1 < -0x1F4) {
            prim->y1 = -0x1F4;
        }
        if (prim->y2 > 0x1FE) {
            prim->y2 = 0x1FE;
        }
        if (prim->y2 < -0x1F4) {
            prim->y2 = -0x1F4;
        }
        if (prim->x0 > 0x26C) {
            prim->x0 = 0x26C;
        }
        if (prim->x0 < -0x12C) {
            prim->x0 = -0x12C;
        }
        if (prim->x1 > 0x26C) {
            prim->x1 = 0x26C;
        }
        if (prim->x1 < -0x12C) {
            prim->x1 = -0x12C;
        }
        if (prim->x2 > 0x26C) {
            prim->x2 = 0x26C;
        }
        if (prim->x2 < -0x12C) {
            prim->x2 = -0x12C;
        }
    }
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    prim->uv2 = tex[4];
    prim->clut = tex[(f->clut >> 8) + 12];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    AddPrim(D_800B62CC + 0x3FB, prim++);
    D_800B63AC = prim;
}

void func_800362D4(Unk80030328_Face *f) {
    HalfUvFT3 *prim = D_800B63AC;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    if ((u32)((u8 *)prim - D_800B6334) > 0xD7DF) {
        return;
    }
    RotTransPers3(f->v[2], f->v[1], f->v[0], (s32 *)&prim->x0, (s32 *)&prim->x1, (s32 *)&prim->x2, &D_800B5CFC, &D_800B642C);
    if (D_800B642C & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B642C);
        RotTrans(f->v[1], &v1, &D_800B642C);
        RotTrans(f->v[2], &v2, &D_800B642C);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0) {
            return;
        }
        func_800358C0((s32 *)&prim->x0, &v2);
        func_800358C0((s32 *)&prim->x1, &v1);
        func_800358C0((s32 *)&prim->x2, &v0);
    } else {
        if (prim->y0 > 0x1FE) {
            prim->y0 = 0x1FE;
        }
        if (prim->y0 < -0x1F4) {
            prim->y0 = -0x1F4;
        }
        if (prim->y1 > 0x1FE) {
            prim->y1 = 0x1FE;
        }
        if (prim->y1 < -0x1F4) {
            prim->y1 = -0x1F4;
        }
        if (prim->y2 > 0x1FE) {
            prim->y2 = 0x1FE;
        }
        if (prim->y2 < -0x1F4) {
            prim->y2 = -0x1F4;
        }
        if (prim->x0 > 0x26C) {
            prim->x0 = 0x26C;
        }
        if (prim->x0 < -0x12C) {
            prim->x0 = -0x12C;
        }
        if (prim->x1 > 0x26C) {
            prim->x1 = 0x26C;
        }
        if (prim->x1 < -0x12C) {
            prim->x1 = -0x12C;
        }
        if (prim->x2 > 0x26C) {
            prim->x2 = 0x26C;
        }
        if (prim->x2 < -0x12C) {
            prim->x2 = -0x12C;
        }
    }
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    prim->uv2 = tex[4];
    prim->clut = tex[(f->clut >> 8) + 12];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    AddPrim(D_800B62CC + 0x3FC, prim++);
    D_800B63AC = prim;
}

void func_800365A0(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    D_800B61CC = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B642C);
    if (D_800B642C & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B642C);
        RotTrans(f->v[1], &v1, &D_800B642C);
        RotTrans(f->v[2], &v2, &D_800B642C);
        RotTrans(f->v[3], &v3, &D_800B642C);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        func_800358C0(&D_800B5E0C->xy0, &v3);
        func_800358C0(&D_800B5E0C->xy1, &v2);
        func_800358C0(&D_800B5E0C->xy3, &v1);
        func_800358C0(&D_800B5E0C->xy2, &v0);
        D_800B61CC = v0.vz >> 2;
        if (D_800B61CC < 0x58) {
            D_800B61CC = 0x58;
        }
    }
    prim = D_800B5E0C;
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[5];
    D_800B61CC = 0x1FD8;
    prim->clut = tex[(f->clut >> 8) + 12];
    func_80035540((POLY_FT4 *)prim, (POLY_FT4 *)(prim + 1));
    AddPrim(D_800B62CC + (D_800B61CC >> 3), D_800B5E0C++);
    AddPrim(D_800B62CC + (D_800B61CC >> 3), D_800B5E0C++);
}

void func_80036810(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    D_800B61CC = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B642C);
    if (D_800B642C & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B642C);
        RotTrans(f->v[1], &v1, &D_800B642C);
        RotTrans(f->v[2], &v2, &D_800B642C);
        RotTrans(f->v[3], &v3, &D_800B642C);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        func_800358C0(&D_800B5E0C->xy0, &v3);
        func_800358C0(&D_800B5E0C->xy1, &v2);
        func_800358C0(&D_800B5E0C->xy3, &v1);
        func_800358C0(&D_800B5E0C->xy2, &v0);
        D_800B61CC = v0.vz >> 2;
        if (D_800B61CC < 0x58) {
            D_800B61CC = 0x58;
        }
    }
    prim = D_800B5E0C;
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[5];
    D_800B61CC = 0x1FE0;
    prim->clut = tex[(f->clut >> 8) + 12];
    func_80035540((POLY_FT4 *)prim, (POLY_FT4 *)(prim + 1));
    AddPrim(D_800B62CC + (D_800B61CC >> 3), D_800B5E0C++);
    AddPrim(D_800B62CC + (D_800B61CC >> 3), D_800B5E0C++);
}

void func_80036A80(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    D_800B61CC = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B642C);
    if (D_800B642C & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B642C);
        RotTrans(f->v[1], &v1, &D_800B642C);
        RotTrans(f->v[2], &v2, &D_800B642C);
        RotTrans(f->v[3], &v3, &D_800B642C);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        func_800358C0(&D_800B5E0C->xy0, &v3);
        func_800358C0(&D_800B5E0C->xy1, &v2);
        func_800358C0(&D_800B5E0C->xy3, &v1);
        func_800358C0(&D_800B5E0C->xy2, &v0);
        D_800B61CC = v0.vz >> 2;
        if (D_800B61CC < 0x58) {
            D_800B61CC = 0x58;
        }
    }
    prim = D_800B5E0C;
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv1 = tex[0];
    prim->uv0 = tex[2];
    *(s16 *)&prim->uv3 = tex[4];
    *(s16 *)&prim->uv2 = tex[5];
    prim->tpage = tex[3];
    D_800B61CC = 0x1FD8;
    prim->clut = tex[(f->clut >> 8) + 12];
    func_80035540((POLY_FT4 *)prim, (POLY_FT4 *)(prim + 1));
    AddPrim(D_800B62CC + (D_800B61CC >> 3), D_800B5E0C++);
    AddPrim(D_800B62CC + (D_800B61CC >> 3), D_800B5E0C++);
}

void func_80036CFC(Unk80030328_Face *f) {
    PackedFT4 *prim;
    HalfUvFT3 *t;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    D_800B61CC = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B642C);
    if (D_800B642C & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B642C);
        RotTrans(f->v[1], &v1, &D_800B642C);
        RotTrans(f->v[2], &v2, &D_800B642C);
        RotTrans(f->v[3], &v3, &D_800B642C);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        func_800358C0(&D_800B5E0C->xy0, &v3);
        func_800358C0(&D_800B5E0C->xy1, &v2);
        func_800358C0(&D_800B5E0C->xy3, &v1);
        func_800358C0(&D_800B5E0C->xy2, &v0);
        D_800B61CC = v0.vz >> 2;
        if (D_800B61CC < 0x58) {
            D_800B61CC = 0x58;
        }
    }
    prim = D_800B5E0C;
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[5];
    prim->clut = tex[(f->clut >> 8) + 12];
    switch (func_8004ED7C(prim)) {
    case 1:
        t = D_800B63AC;
        *(u32 *)&t->uv0 = *(u32 *)&D_800B5E0C->uv0;
        *(u32 *)&t->uv1 = *(u32 *)&D_800B5E0C->uv1;
        *(u32 *)&t->uv2 = *(u32 *)&D_800B5E0C->uv2;
        *(s32 *)&t->x0 = D_800B5E0C->xy0;
        *(s32 *)&t->x1 = D_800B5E0C->xy1;
        *(s32 *)&t->x2 = D_800B5E0C->xy2;
        SetPolyFT3(t);
        SetShadeTex(t, 1);
        if (D_800B61CC < 0x58) {
            D_800B61CC = 0x58;
        }
        AddPrim(D_800B62CC + (D_800B61CC >> 3), t++);
        D_800B63AC = t;
        break;
    case 0:
        func_80035540((POLY_FT4 *)D_800B5E0C, (POLY_FT4 *)(D_800B5E0C + 1));
        AddPrim(D_800B62CC + (D_800B61CC >> 3), D_800B5E0C++);
        AddPrim(D_800B62CC + (D_800B61CC >> 3), D_800B5E0C++);
        break;
    }
}

void func_80037048(Unk80030328_Face *f) {
    PackedFT4 *prim;
    HalfUvFT3 *t;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    D_800B61CC = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B642C);
    if (D_800B642C & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B642C);
        RotTrans(f->v[1], &v1, &D_800B642C);
        RotTrans(f->v[2], &v2, &D_800B642C);
        RotTrans(f->v[3], &v3, &D_800B642C);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        func_800358C0(&D_800B5E0C->xy0, &v3);
        func_800358C0(&D_800B5E0C->xy1, &v2);
        func_800358C0(&D_800B5E0C->xy3, &v1);
        func_800358C0(&D_800B5E0C->xy2, &v0);
        D_800B61CC = v0.vz >> 2;
        if (D_800B61CC < 0x58) {
            D_800B61CC = 0x58;
        }
    }
    prim = D_800B5E0C;
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv1 = tex[0];
    prim->uv0 = tex[2];
    *(s16 *)&prim->uv3 = tex[4];
    *(s16 *)&prim->uv2 = tex[5];
    prim->tpage = tex[3];
    prim->clut = tex[(f->clut >> 8) + 12];
    switch (func_8004ED7C(prim)) {
    case 1:
        t = D_800B63AC;
        *(u32 *)&t->uv0 = *(u32 *)&D_800B5E0C->uv0;
        *(u32 *)&t->uv1 = *(u32 *)&D_800B5E0C->uv1;
        *(u32 *)&t->uv2 = *(u32 *)&D_800B5E0C->uv2;
        *(s32 *)&t->x0 = D_800B5E0C->xy0;
        *(s32 *)&t->x1 = D_800B5E0C->xy1;
        *(s32 *)&t->x2 = D_800B5E0C->xy2;
        SetPolyFT3(t);
        SetShadeTex(t, 1);
        if (D_800B61CC < 0x58) {
            D_800B61CC = 0x58;
        }
        AddPrim(D_800B62CC + (D_800B61CC >> 3), t++);
        D_800B63AC = t;
        break;
    case 0:
        func_80035540((POLY_FT4 *)D_800B5E0C, (POLY_FT4 *)(D_800B5E0C + 1));
        AddPrim(D_800B62CC + (D_800B61CC >> 3), D_800B5E0C++);
        AddPrim(D_800B62CC + (D_800B61CC >> 3), D_800B5E0C++);
        break;
    }
}

void func_800373A0(Unk80030328_Face *f) {
    PackedFT4 *prim;
    HalfUvFT3 *t;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    D_800B61CC = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B642C);
    if (D_800B642C & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B642C);
        RotTrans(f->v[1], &v1, &D_800B642C);
        RotTrans(f->v[2], &v2, &D_800B642C);
        RotTrans(f->v[3], &v3, &D_800B642C);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        func_800358C0(&D_800B5E0C->xy0, &v3);
        func_800358C0(&D_800B5E0C->xy1, &v2);
        func_800358C0(&D_800B5E0C->xy3, &v1);
        func_800358C0(&D_800B5E0C->xy2, &v0);
        D_800B61CC = v0.vz >> 2;
        if (D_800B61CC < 0x58) {
            D_800B61CC = 0x58;
        }
    }
    if (func_800857A8(D_800B5E0C->xy0, D_800B5E0C->xy1, D_800B5E0C->xy3) <= 0) {
        return;
    }
    prim = D_800B5E0C;
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[5];
    prim->clut = tex[(f->clut >> 8) + 12];
    switch (func_8004ED7C(prim)) {
    case 1:
        t = D_800B63AC;
        *(u32 *)&t->uv0 = *(u32 *)&D_800B5E0C->uv0;
        *(u32 *)&t->uv1 = *(u32 *)&D_800B5E0C->uv1;
        *(u32 *)&t->uv2 = *(u32 *)&D_800B5E0C->uv2;
        *(s32 *)&t->x0 = D_800B5E0C->xy0;
        *(s32 *)&t->x1 = D_800B5E0C->xy1;
        *(s32 *)&t->x2 = D_800B5E0C->xy2;
        SetPolyFT3(t);
        SetShadeTex(t, 1);
        if (D_800B61CC < 0x58) {
            D_800B61CC = 0x58;
        }
        AddPrim(D_800B62CC + (D_800B61CC >> 3), t++);
        D_800B63AC = t;
        break;
    case 0:
        func_80035540((POLY_FT4 *)D_800B5E0C, (POLY_FT4 *)(D_800B5E0C + 1));
        AddPrim(D_800B62CC + (D_800B61CC >> 3), D_800B5E0C++);
        AddPrim(D_800B62CC + (D_800B61CC >> 3), D_800B5E0C++);
        break;
    }
}

void func_80037714(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    D_800B61CC = RotTransPers4(f->v[0], f->v[1], f->v[2], f->v[3], &D_800B5E0C->xy2, &D_800B5E0C->xy3, &D_800B5E0C->xy1, &D_800B5E0C->xy0, &D_800B5CFC, &D_800B642C);
    if (D_800B642C & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B642C);
        RotTrans(f->v[1], &v1, &D_800B642C);
        RotTrans(f->v[2], &v2, &D_800B642C);
        RotTrans(f->v[3], &v3, &D_800B642C);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        func_800358C0(&D_800B5E0C->xy0, &v3);
        func_800358C0(&D_800B5E0C->xy1, &v2);
        func_800358C0(&D_800B5E0C->xy3, &v1);
        func_800358C0(&D_800B5E0C->xy2, &v0);
        D_800B61CC = v0.vz >> 2;
        if (D_800B61CC < 0x58) {
            D_800B61CC = 0x58;
        }
    }
    prim = D_800B5E0C;
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[5];
    D_800B61CC = 0x1FD8;
    prim->clut = tex[(f->clut >> 8) + 12];
    func_80035540((POLY_FT4 *)prim, (POLY_FT4 *)(prim + 1));
    AddPrim(D_800B62CC + (D_800B61CC >> 3), D_800B5E0C++);
    AddPrim(D_800B62CC + (D_800B61CC >> 3), D_800B5E0C++);
}

void func_80037984(Unk80030328_Face *f) {
    PackedFT4 *prim;
    HalfUvFT3 *t;
    u16 *tex;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;

    D_800B61CC = RotTransPers4(f->v[0], f->v[1], f->v[2], f->v[3], &D_800B5E0C->xy2, &D_800B5E0C->xy3, &D_800B5E0C->xy1, &D_800B5E0C->xy0, &D_800B5CFC, &D_800B642C);
    if (D_800B642C & ~0x1FFF) {
        RotTrans(f->v[0], &v0, &D_800B642C);
        RotTrans(f->v[1], &v1, &D_800B642C);
        RotTrans(f->v[2], &v2, &D_800B642C);
        RotTrans(f->v[3], &v3, &D_800B642C);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        func_800358C0(&D_800B5E0C->xy0, &v3);
        func_800358C0(&D_800B5E0C->xy1, &v2);
        func_800358C0(&D_800B5E0C->xy3, &v1);
        func_800358C0(&D_800B5E0C->xy2, &v0);
        D_800B61CC = v0.vz >> 2;
        if (D_800B61CC < 0x58) {
            D_800B61CC = 0x58;
        }
    }
    prim = D_800B5E0C;
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim->uv0 = tex[0];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[5];
    prim->clut = tex[(f->clut >> 8) + 12];
    switch (func_8004ED7C(prim)) {
    case 1:
        t = D_800B63AC;
        *(u32 *)&t->uv0 = *(u32 *)&D_800B5E0C->uv0;
        *(u32 *)&t->uv1 = *(u32 *)&D_800B5E0C->uv1;
        *(u32 *)&t->uv2 = *(u32 *)&D_800B5E0C->uv2;
        *(s32 *)&t->x0 = D_800B5E0C->xy0;
        *(s32 *)&t->x1 = D_800B5E0C->xy1;
        *(s32 *)&t->x2 = D_800B5E0C->xy2;
        SetPolyFT3(t);
        SetShadeTex(t, 1);
        if (D_800B61CC < 0x58) {
            D_800B61CC = 0x58;
        }
        AddPrim(D_800B62CC + (D_800B61CC >> 3), t++);
        D_800B63AC = t;
        break;
    case 0:
        func_80035540((POLY_FT4 *)D_800B5E0C, (POLY_FT4 *)(D_800B5E0C + 1));
        AddPrim(D_800B62CC + (D_800B61CC >> 3), D_800B5E0C++);
        AddPrim(D_800B62CC + (D_800B61CC >> 3), D_800B5E0C++);
        break;
    }
}

void func_80037CD0(Unk80030328_Face *f) {
    VECTOR v[4];
    PackedFT4 *p;

    if (f->v[3] == (SVECTOR *)-1) {
        return;
    }
    RotTrans(f->v[0], &v[0], &D_800B642C);
    RotTrans(f->v[1], &v[1], &D_800B642C);
    RotTrans(f->v[2], &v[2], &D_800B642C);
    RotTrans(f->v[3], &v[3], &D_800B642C);
    if (v[0].vz < 0 && v[1].vz < 0 && v[2].vz < 0 && v[3].vz < 0) {
        return;
    }
    func_800358C0(&D_800B5E0C->xy0, &v[3]);
    func_800358C0(&D_800B5E0C->xy1, &v[2]);
    func_800358C0(&D_800B5E0C->xy3, &v[1]);
    func_800358C0(&D_800B5E0C->xy2, &v[0]);
    if (func_800857A8(D_800B5E0C->xy0, D_800B5E0C->xy1, D_800B5E0C->xy2) <= 0) {
        return;
    }
    D_800B61CC = v[0].vz >> 2;
    if (D_800B61CC < 0x58) {
        D_800B61CC = 0x58;
    }
    if (D_800B61CC > 0x2000) {
        return;
    }
    p = D_800B5E0C;
    D_800B5E0C = p + 1;
    AddPrim(D_800B62CC + (D_800B61CC >> 3), p);
}

void func_80037E70(Unk80030328_Face *f, PackedFT3 *prim) {
    VECTOR a;
    VECTOR b;
    VECTOR c;

    RotTrans(f->v[0], &a, &D_800B642C);
    RotTrans(f->v[1], &b, &D_800B642C);
    RotTrans(f->v[2], &c, &D_800B642C);
    if (a.vz < 0 && b.vz < 0 && c.vz < 0) {
        return;
    }
    func_800358C0(&prim->xy0, &c);
    func_800358C0(&prim->xy1, &b);
    func_800358C0(&prim->xy2, &a);
    if (func_800857A8(prim->xy0, prim->xy1, prim->xy2) > 0) {
        D_800B61CC = a.vz >> 2;
        if (D_800B61CC < 0x58) {
            D_800B61CC = 0x58;
        }
        if (D_800B61CC <= 0x2000) {
            SetPolyFT3(prim);
            SetShadeTex(prim, 1);
            AddPrim(D_800B62CC + (D_800B61CC >> 3), prim++);
            D_800B63AC = prim;
        }
    }
}

void func_80037FC8(Unk80030328_Face *f) {
    VECTOR a;
    VECTOR b;
    VECTOR c;
    VECTOR d;

    if (f->v[3] == (SVECTOR *)-1) {
        return;
    }
    RotTrans(f->v[0], &a, &D_800B642C);
    RotTrans(f->v[1], &b, &D_800B642C);
    RotTrans(f->v[2], &c, &D_800B642C);
    RotTrans(f->v[3], &d, &D_800B642C);
    if (a.vz < 0 && b.vz < 0 && c.vz < 0 && d.vz < 0) {
        return;
    }
    func_800358C0(&D_800B5E0C->xy0, &d);
    func_800358C0(&D_800B5E0C->xy1, &c);
    func_800358C0(&D_800B5E0C->xy3, &b);
    func_800358C0(&D_800B5E0C->xy2, &a);
    D_800B61CC = a.vz >> 2;
    if (D_800B61CC < 0x58) {
        D_800B61CC = 0x58;
    }
    if (D_800B61CC <= 0x2000) {
        AddPrim(D_800B62CC + (D_800B61CC >> 3), D_800B5E0C++);
    }
}

// NON_MATCHING: one store lands before the call arguments instead of after them
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_80038140);
#else
void func_80038140(Unk80021854_Prim *q, s16 z) {
    PackedFT4 *prim = D_800B63AC;
    SVECTOR **f = (SVECTOR **)q;
    u16 *tex;
    u8 c;
    u32 uv;

    RotTransPers4(f[3], f[2], f[1], f[0], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &D_800B5CFC, &D_800B642C);
    tex = (u16 *)((u8 *)D_8018CDD4 + *(u16 *)&f[4]);
    *(u32 *)&prim->uv0 = *(u32 *)tex;
    SetPolyFT4(prim);
    if (D_800B640C < 12) {
        uv = *(u32 *)(tex + 6);
        c = 0x20;
    } else {
        uv = *(u32 *)(tex + 2);
        c = 0x40;
    }
    prim->r0 = c;
    prim->g0 = c;
    prim->b0 = c;
    *(u32 *)&prim->uv1 = uv;
    SetShadeTex(prim, 0);
    prim->uv2 = tex[4];
    prim->uv3 = tex[6];
    SetSemiTrans(prim, 1);
    if (D_800B642C & ~0x1FFF) {
        func_80037CD0((Unk80030328_Face *)q);
        return;
    }
    AddPrim(D_800B62CC + z, prim++);
    D_800B63AC = prim;
}
#endif

extern void func_80037CD0(Unk80030328_Face *f);

void func_800382A8(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    D_800B61CC = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B642C);
    prim = D_800B5E0C;
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    *(u32 *)&prim->uv0 = *(u32 *)tex;
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[5];
    if (D_800B642C & ~0x1FFF) {
        func_80037CD0(f);
    } else if (D_800B61CC > 0x40) {
        D_800B5E0C = prim + 1;
        AddPrim(D_800B62CC + ((D_800B61CC - 0x40) >> 3), prim);
    } else {
        D_800B5E0C = prim + 1;
        AddPrim(D_800B62CC + 3, prim);
    }
}

void func_800383E8(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B61CC, &D_800B642C) > 0) {
        prim = D_800B5E0C;
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        *(u32 *)&prim->uv0 = *(u32 *)tex;
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[5];
        if (D_800B642C & ~0x1FFF) {
            func_80037CD0(f);
        } else if (D_800B61CC > 0x40) {
            D_800B5E0C = prim + 1;
            AddPrim(D_800B62CC + ((D_800B61CC - 0x40) >> 3), prim);
        } else {
            D_800B5E0C = prim + 1;
            AddPrim(D_800B62CC + 3, prim);
        }
    } else if (D_800B642C & ~0x1FFF) {
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        *(u32 *)&D_800B5E0C->uv0 = *(u32 *)tex;
        *(u32 *)&D_800B5E0C->uv1 = *(u32 *)(tex + 2);
        *(s16 *)&D_800B5E0C->uv2 = tex[4];
        *(s16 *)&D_800B5E0C->uv3 = tex[5];
        func_80037CD0(f);
    }
}

void func_800385AC(Unk80030328_Face *f) {
    PackedFT4 *prim;
    u16 *tex;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy1, &D_800B5E0C->xy0, &D_800B5E0C->xy2, &D_800B5E0C->xy3, &D_800B5CFC, &D_800B61CC, &D_800B642C) > 0) {
        prim = D_800B5E0C;
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        *(u32 *)&prim->uv0 = *(u32 *)tex;
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        *(s16 *)&prim->uv2 = tex[4];
        *(s16 *)&prim->uv3 = tex[5];
        if (D_800B642C & ~0x1FFF) {
            func_80037CD0(f);
        } else if (D_800B61CC > 0x40) {
            D_800B5E0C = prim + 1;
            AddPrim(D_800B62CC + ((D_800B61CC - 0x40) >> 3), prim);
        } else {
            D_800B5E0C = prim + 1;
            AddPrim(D_800B62CC + 3, prim);
        }
    } else if (D_800B642C & ~0x1FFF) {
        RotTransPers4(f->v[0], f->v[1], f->v[2], f->v[3], &D_800B5E0C->xy2, &D_800B5E0C->xy3, &D_800B5E0C->xy1, &D_800B5E0C->xy0, &D_800B5CFC, &D_800B642C);
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        *(u32 *)&D_800B5E0C->uv0 = *(u32 *)tex;
        *(u32 *)&D_800B5E0C->uv1 = *(u32 *)(tex + 2);
        *(s16 *)&D_800B5E0C->uv2 = tex[4];
        *(s16 *)&D_800B5E0C->uv3 = tex[5];
        func_80037CD0(f);
    }
}

typedef struct {
    u8 r, g, b, pad;
} Unk800B57A4;

typedef struct {
    u32 tag;
    u32 code[2];
} Unk800387C8_Twin;

extern Unk800B57A4 D_800B57A4;
extern RECT D_800B5794;
extern RECT D_800B579C;

void func_800387C8(Unk80030328_Face *f) {
    PackedFT4 *prim;
    PackedFT4 *base = D_800B5E0C;
    Unk800B57A4 unused = D_800B57A4;
    VECTOR v0;
    VECTOR v1;
    VECTOR v2;
    VECTOR v3;
    Unk800387C8_Twin *tw;
    POLY_FT4 *ft;
    POLY_F4 *f4;
    u16 *tex;
    s32 u;
    s32 v;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B61CC, &D_800B642C) > 0) {
        if (D_800B642C & ~0x1FFF) {
            return;
        }
    } else {
        if (!(D_800B642C & ~0x1FFF)) {
            return;
        }
        RotTrans(f->v[0], &v0, &D_800B642C);
        RotTrans(f->v[1], &v1, &D_800B642C);
        RotTrans(f->v[2], &v2, &D_800B642C);
        RotTrans(f->v[3], &v3, &D_800B642C);
        if (v0.vz < 0 && v1.vz < 0 && v2.vz < 0 && v3.vz < 0) {
            return;
        }
        func_800358C0(&D_800B5E0C->xy0, &v3);
        func_800358C0(&D_800B5E0C->xy1, &v2);
        func_800358C0(&D_800B5E0C->xy3, &v1);
        func_800358C0(&D_800B5E0C->xy2, &v0);
        if (func_800857A8(D_800B5E0C->xy0, D_800B5E0C->xy1, D_800B5E0C->xy2) <= 0) {
            return;
        }
    }
    if (D_800B61CC > 0x2000) {
        return;
    }
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    prim = D_800B5E0C;
    *(u32 *)&prim->uv0 = *(u32 *)tex;
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 8);
    *(s16 *)&prim->uv2 = tex[4];
    *(s16 *)&prim->uv3 = tex[5];
    if (D_800B61CC > 0x40) {
        D_800B5E0C = prim + 1;
        AddPrim(D_800B62CC + ((D_800B61CC - 0x40) >> 3), prim);
    } else {
        D_800B5E0C = prim + 1;
        AddPrim(D_800B62CC + 3, prim);
    }
    tw = D_800B63AC;
    SetTexWindow(tw, &D_800B5794);
    if (D_800B61CC > 0x40) {
        AddPrim(D_800B62CC + ((D_800B61CC - 0x40) >> 3), tw++);
    } else {
        AddPrim(D_800B62CC + 3, tw++);
    }
    ft = (POLY_FT4 *)tw;
    *(s32 *)&ft->x0 = base->xy2;
    *(s32 *)&ft->x1 = base->xy0;
    *(s32 *)&ft->x2 = base->xy3;
    *(s32 *)&ft->x3 = base->xy1;
    *(u32 *)&ft->u0 = *(u32 *)&D_8018CDD4[632].u0;
    *(u32 *)&ft->u1 = *(u32 *)&D_8018CDD4[632].u1c;
    *(u16 *)&ft->u2 = *(u16 *)&D_8018CDD4[632].u2;
    *(u16 *)&ft->u3 = *(u16 *)&D_8018CDD4[632].u3;
    PushMatrix();
    SetRotMatrix(&D_801F832C);
    SetTransMatrix(&D_801F832C);
    RotTrans(f->v[0], &D_801F76D0, &D_800B642C);
    u = ((D_801F76D0.vx >> 3) & ~0x3F) - 0x80;
    v = ((D_801F76D0.vz >> 3) & ~0x3F) - 0x80;
    ft->u0 = (D_801F76D0.vx >> 3) - u;
    ft->v0 = (D_801F76D0.vz >> 3) - v;
    RotTrans(f->v[3], &D_801F76D0, &D_800B642C);
    ft->u1 = (D_801F76D0.vx >> 3) - u;
    ft->v1 = (D_801F76D0.vz >> 3) - v;
    RotTrans(f->v[2], &D_801F76D0, &D_800B642C);
    ft->u3 = (D_801F76D0.vx >> 3) - u;
    ft->v3 = (D_801F76D0.vz >> 3) - v;
    RotTrans(f->v[1], &D_801F76D0, &D_800B642C);
    ft->u2 = (D_801F76D0.vx >> 3) - u;
    ft->v2 = (D_801F76D0.vz >> 3) - v;
    SetPolyFT4(ft);
    SetShadeTex(ft, 0);
    ft->r0 = 0x40;
    ft->g0 = 0x40;
    ft->b0 = 0x40;
    SetSemiTrans(ft, 1);
    if (D_800B61CC > 0x40) {
        AddPrim(D_800B62CC + ((D_800B61CC - 0x40) >> 3), ft++);
    } else {
        AddPrim(D_800B62CC + 3, ft++);
    }
    PopMatrix();
    tw = (Unk800387C8_Twin *)ft;
    SetTexWindow(tw, &D_800B579C);
    if (D_800B61CC > 0x40) {
        AddPrim(D_800B62CC + ((D_800B61CC - 0x40) >> 3), tw++);
    } else {
        AddPrim(D_800B62CC + 3, tw++);
    }
    f4 = (POLY_F4 *)tw;
    SetPolyF4(f4);
    f4->r0 = D_800B61BC[0];
    f4->g0 = D_800B61BC[1];
    f4->b0 = D_800B61BC[2];
    *(s32 *)&f4->x0 = base->xy0;
    *(s32 *)&f4->x1 = base->xy1;
    *(s32 *)&f4->x2 = base->xy2;
    *(s32 *)&f4->x3 = base->xy3;
    if (D_800B61CC > 0x40) {
        AddPrim(D_800B62CC + ((D_800B61CC - 0x40) >> 3), f4++);
    } else {
        AddPrim(D_800B62CC + 3, f4++);
    }
    D_800B63AC = f4;
}

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5794);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B579C);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B57A4);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B57A8);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B57B0);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B57B8);

extern void func_80083C68(s32 *sz0, s32 *sz1, s32 *sz2);
extern void func_80037E70(Unk80030328_Face *f, PackedFT3 *prim);

void func_80038E58(Unk80030328_Face *f) {
    PackedFT3 *prim = D_800B63AC;
    u16 *tex;

    D_800B61CC = RotTransPers3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B5CFC, &D_800B642C);
    if (D_800B642C & ~0x1FFF) {
        func_80037E70(f, prim);
        return;
    }
    func_80083C68(&D_800B6014, &D_800B601C, &D_800B602C);
    D_800B61CC = (D_800B6014 + D_800B601C + D_800B602C) / 12;
    tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
    *(u32 *)&prim->uv0 = *(u32 *)tex;
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
    prim->uv2 = tex[4];
    SetPolyFT3(prim);
    SetShadeTex(prim, 1);
    if (D_800B61CC > 0x40) {
        AddPrim(D_800B62CC + ((D_800B61CC - 0x40) >> 3), prim++);
    } else {
        AddPrim(D_800B62CC + 3, prim++);
    }
    D_800B63AC = prim;
}

void func_8003900C(Unk80030328_Face *f) {
    PackedFT3 *prim = D_800B63AC;
    u16 *tex;

    if (RotNclip3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800B5CFC, &D_800B61CC, &D_800B642C) > 0) {
        if (D_800B642C & ~0x1FFF) {
            func_80037E70(f, prim);
            return;
        }
        func_80083C68(&D_800B6014, &D_800B601C, &D_800B602C);
        D_800B61CC = (D_800B6014 + D_800B601C + D_800B602C) / 12;
        tex = (u16 *)((u8 *)D_8018CDD4 + f->tex);
        *(u32 *)&prim->uv0 = *(u32 *)tex;
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        SetPolyFT3(prim);
        SetShadeTex(prim, 1);
        if (D_800B61CC > 0x40) {
            AddPrim(D_800B62CC + ((D_800B61CC - 0x40) >> 3), prim++);
        } else {
            AddPrim(D_800B62CC + 3, prim++);
        }
        D_800B63AC = prim;
    }
}

void func_800391CC(void) {
}

void func_800391F4();

void func_800391D4(void) {
    func_800391F4();
}

extern s16 D_800B600C;
extern s16 D_800B5FF4;
extern s16 D_800B6444;
extern s16 D_800B669C;
extern MATRIX D_8018CB20;
extern u16 D_80092238[];

typedef struct {
    SVECTOR *v[3];
} Unk800391F4;

void func_800391F4(Unk800391F4 *f) {
    POLY_FT4 *prim;
    u16 *tex;
    s32 dx;
    s32 dy;
    s32 len;
    s32 scale;
    s32 a;
    s32 b;

    if (D_800B613C == 7) {
        return;
    }
    D_800B61CC = RotTransPers(f->v[0], (s32 *)&D_800B5E0C->xy0, &D_800B5CFC, &D_800B642C);
    D_800B6014 = D_800B61CC * 4;
    if (D_800B642C & ~0x1FFF) {
        return;
    }
    if (D_800B6014 < 0x40) {
        return;
    }
    if (D_800B6014 > 0x1770) {
        return;
    }
    if (D_800B669C == 0) {
        if (D_800B6014 > 0x1000) {
            D_800B669C = -1;
            D_800B6014 = RotTransPers(&D_800B5A74, (s32 *)&D_800B5E0C->xy1, &D_800B5CFC, &D_800B642C) * 4;
        }
        PushMatrix();
        SetRotMatrix(&D_8018CB20);
        RotTrans(f->v[1], &D_801F76D0, &D_800B642C);
        RotTrans(f->v[2], &D_801F83D4, &D_800B642C);
        PopMatrix();
        dx = D_801F76D0.vx - D_801F83D4.vx;
        dy = D_801F76D0.vy - D_801F83D4.vy;
        len = SquareRoot0(dx * dx + dy * dy);
        if (len == 0) {
            return;
        }
        scale = (u16)f->v[0]->pad / D_800B6014;
        a = dx * scale / len;
        b = dy * scale / len;
        len = len * 63 >> 12;
        if (len > 63) {
            len = 63;
        }
        if (len < 0) {
            len = 0;
        }
        D_800B6444 = D_80092238[len];
        if (D_801F76D0.vz - D_801F83D4.vz > 0) {
            D_800B600C = -b - a;
            D_800B5FF4 = b - a;
        } else {
            D_800B600C = b + a;
            D_800B5FF4 = a - b;
        }
        if (D_800B61A4->unkA != 0) {
            D_800B5FF4 <<= 2;
            D_800B600C <<= 2;
        }
    }
    prim = (POLY_FT4 *)D_800B5E0C;
    prim->x1 = prim->x0 + D_800B5FF4;
    prim->y1 = prim->y0 + D_800B600C;
    prim->x2 = prim->x0 - D_800B5FF4;
    prim->y2 = prim->y0 - D_800B600C;
    prim->x3 = prim->x0 + D_800B600C;
    prim->y3 = prim->y0 - D_800B5FF4;
    prim->x0 -= D_800B600C;
    prim->y0 += D_800B5FF4;
    tex = (u16 *)((u8 *)D_8018CDD4 + D_800B6444);
    *(u32 *)&prim->u0 = *(u32 *)tex;
    *(u32 *)&prim->u1 = *(u32 *)(tex + 2);
    *(u16 *)&prim->u2 = tex[4];
    *(u16 *)&prim->u3 = tex[5];
    D_800B61CC += 0x40;
    if (D_800B61CC > 0x40) {
        D_800B5E0C = (PackedFT4 *)(prim + 1);
        AddPrim(D_800B62CC + ((D_800B61CC - 0x40) >> 3), prim);
    } else {
        D_800B5E0C = (PackedFT4 *)(prim + 1);
        AddPrim(D_800B62CC + 3, prim);
    }
}

extern s16 D_800B57A8[];
extern u16 D_800B57B0[];
extern u16 D_800B57B8[];

void func_80039654(s32 size, s32 x, s32 y, s32 col) {
    POLY_FT4 *prim = D_800B63AC;
    Unk8018CDD4 *tex;
    s16 i = 1;
    s16 j;

    do {
        j = 3;
        do {
            prim->x2 = prim->x0 = x + size * D_800B57B0[j];
            prim->y1 = prim->y0 = y + size * D_800B57B8[j];
            prim->x3 = prim->x1 = x + size + size * D_800B57B0[j];
            prim->y3 = prim->y2 = y + size + size * D_800B57B8[j];
            if (i != 0) {
                tex = &D_8018CDD4[D_800B57A8[j]];
                *(u32 *)&prim->u0 = *(u32 *)&tex->u0;
                *(u32 *)&prim->u1 = *(u32 *)&tex->u1c;
                *(u16 *)&prim->u2 = *(u16 *)&tex->u2;
                *(u16 *)&prim->u3 = *(u16 *)&tex->u3;
                prim->r0 = col;
                prim->g0 = col;
                prim->b0 = col;
            } else {
                tex = &D_8018CDD4[D_800B57A8[j]];
                *(u32 *)&prim->u0 = *(u32 *)&tex->u0;
                *(u32 *)&prim->u1 = *(u32 *)&tex->u1b;
                *(u16 *)&prim->u2 = *(u16 *)&tex->u2;
                *(u16 *)&prim->u3 = *(u16 *)&tex->u3;
                prim->clut = D_8018CDD4[D_800B57A8[j]].clut2;
                prim->r0 = col;
                prim->g0 = col;
                prim->b0 = col;
            }
            SetPolyFT4(prim);
            SetShadeTex(prim, 0);
            SetSemiTrans(prim, 1);
            AddPrim(D_800B62CC + 2, prim++);
        } while (j--);
    } while (i--);
    D_800B63AC = prim;
}

// NON_MATCHING: register choice, 17 instructions
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_800398E0);
#else
extern s16 D_800B57A8[];
extern u16 D_800B57B0[];
extern u16 D_800B57B8[];

void func_800398E0(s32 size, s32 x, s32 y) {
    s16 i = 3;
    POLY_FT4 *p;
    u16 *tex;

    do {
        p = (POLY_FT4 *)D_800B5E0C;
        p->x2 = p->x0 = x + size * D_800B57B0[i];
        p->y1 = p->y0 = y + size * D_800B57B8[i];
        p->x3 = p->x1 = x + size + size * D_800B57B0[i];
        p->y3 = p->y2 = y + size + size * D_800B57B8[i];
        tex = (u16 *)&D_8018CDD4[D_800B57A8[i]];
        *(u32 *)&p->u0 = *(u32 *)tex;
        *(u32 *)&p->u1 = *(u32 *)(tex + 8);
        *(u16 *)&p->u2 = tex[4];
        *(u16 *)&p->u3 = tex[5];
        D_800B5E0C = (PackedFT4 *)(p + 1);
        AddPrim(D_800B62CC + 2, p);
    } while (i--);
}
#endif

extern s16 D_800923A8[];

typedef struct {
    SVECTOR v[4];
    u16 unk20;
    u16 unk22;
    u8 pad24[8];
    u16 unk2C;
    s16 unk2E;
    s16 unk30;
    s16 unk32;
    u8 pad34[0xBE];
    s16 unkF2;
    s16 unkF4;
    u16 unkF6;
} Unk80039A78;

void func_80039654(s32 size, s32 x, s32 y, s32 col);
void func_800398E0(s32 size, s32 x, s32 y);

s32 func_80039A78(s16 ang, s16 alpha) {
    Unk80039A78 *p = (Unk80039A78 *)D_800B604C->vals;
    VECTOR t;
    SVECTOR r;
    POLY_FT4 *prim;
    s16 x;
    s16 y;
    s16 z;
    s16 h;
    s16 c;
    s32 a;
    s16 d;

    if (D_800B613C == 7 || (u8 *)D_800B63AC - D_800B6334 > 0xD66FU) {
        return 0;
    }
    p->unk32 = 1;
    x = func_80071B7C(p->unk2C, 0x1E0, p->unkF2);
    y = func_80071B7C(p->unk2E, 0xA0, p->unkF2);
    z = func_80071B7C(p->unk30, 0x15C, p->unkF2);
    prim = D_800B63AC;
    h = x * 2 / 3;
    p->v[0].vx = -x >> 5;
    p->v[0].vy = -h;
    p->v[0].vz = 0;
    p->v[1].vx = x >> 5;
    p->v[1].vy = -h;
    p->v[1].vz = 0;
    p->v[2].vx = x >> 5;
    p->v[2].vy = h >> 3;
    p->v[2].vz = 0;
    p->v[3].vx = -x >> 5;
    p->v[3].vy = h >> 3;
    p->v[3].vz = 0;
    t.vx = y - D_800B5E5C;
    t.vy = z - (D_800B5E64 + D_800B6364);
    t.vz = 0x100;
    func_80084978(&D_801FA428, &t);
    c = func_80071B7C(0x80, alpha, p->unkF2);
    r.vx = 0;
    r.vy = 0;
    r.vz = (ang << 12) / (p->unk20 * p->unk22);
    r.vz = r.vz / p->unk22;
    r.vz = r.vz * p->unk22;
    RotMatrix(&r, &D_801FA428);
    SetRotMatrix(&D_801FA428);
    SetTransMatrix(&D_801FA428);
    RotTransPers4(&p->v[0], &p->v[1], &p->v[2], &p->v[3], (s32 *)&prim->x0, (s32 *)&prim->x1, (s32 *)&prim->x3, (s32 *)&prim->x2, &D_800B5CFC, &D_800B642C);
    SetPolyFT4(prim);
    if (p->unkF2 != 0 && D_800923A8[D_800B66DC] != 0) {
        *(u32 *)&prim->u0 = *(u32 *)&D_8018CDD4[583].u0;
        *(u32 *)&prim->u1 = *(u32 *)&D_8018CDD4[583].u1;
        *(u16 *)&prim->u2 = *(u16 *)&D_8018CDD4[583].u2;
        *(u16 *)&prim->u3 = *(u16 *)&D_8018CDD4[583].u3;
    } else {
        *(u32 *)&prim->u0 = *(u32 *)&D_8018CDD4[583].u0;
        *(u32 *)&prim->u1 = *(u32 *)&D_8018CDD4[583].u1b;
        *(u16 *)&prim->u2 = *(u16 *)&D_8018CDD4[583].u2;
        *(u16 *)&prim->u3 = *(u16 *)&D_8018CDD4[583].u3;
    }
    SetShadeTex(prim, 0);
    SetSemiTrans(prim, 1);
    prim->r0 = c;
    prim->g0 = c;
    prim->b0 = c;
    AddPrim(D_800B62CC + 2, prim++);
    p->v[0].vx = -x >> 7;
    p->v[1].vx = x >> 7;
    p->v[2].vx = x >> 7;
    p->v[3].vx = -x >> 7;
    r.vx = 0;
    r.vy = 0;
    a = (ang % p->unk20 << 12) / p->unk20;
    d = ((p->unkF6 - a) << 20) >> 22;
    p->unkF6 = (a - d) & 0xFFF;
    if (p->unkF2 != 0x1000) {
        p->unkF6 = a;
        p->unkF4 = 0;
    }
    r.vz = p->unkF6;
    RotMatrix(&r, &D_801FA428);
    SetRotMatrix(&D_801FA428);
    SetTransMatrix(&D_801FA428);
    RotTransPers4(&p->v[0], &p->v[1], &p->v[2], &p->v[3], (s32 *)&prim->x0, (s32 *)&prim->x1, (s32 *)&prim->x3, (s32 *)&prim->x2, &D_800B5CFC, &D_800B642C);
    SetPolyFT4(prim);
    if (p->unkF2 != 0 && D_800923A8[D_800B66DC] != 0) {
        *(u32 *)&prim->u0 = *(u32 *)&D_8018CDD4[583].u0;
        *(u32 *)&prim->u1 = *(u32 *)&D_8018CDD4[583].u1;
        *(u16 *)&prim->u2 = *(u16 *)&D_8018CDD4[583].u2;
        *(u16 *)&prim->u3 = *(u16 *)&D_8018CDD4[583].u3;
    } else {
        *(u32 *)&prim->u0 = *(u32 *)&D_8018CDD4[583].u0;
        *(u32 *)&prim->u1 = *(u32 *)&D_8018CDD4[583].u1b;
        *(u16 *)&prim->u2 = *(u16 *)&D_8018CDD4[583].u2;
        *(u16 *)&prim->u3 = *(u16 *)&D_8018CDD4[583].u3;
    }
    SetShadeTex(prim, 0);
    SetSemiTrans(prim, 1);
    prim->r0 = c;
    prim->g0 = c;
    prim->b0 = c;
    AddPrim(D_800B62CC + 2, prim++);
    D_800B63AC = prim;
    y -= x;
    z -= x;
    c = func_80071B7C(0x80, -0x40, p->unkF2);
    if (c < 0) {
        c = 0;
    }
    if (p->unkF2 == 0) {
        func_800398E0(x, y, z);
    } else if (p->unkF2 != 0x1000) {
        func_80039654(x, y, z, c);
    }
    return -(ang == 0);
}

void func_8003A130(void) {
    Unk800B6614 *p = D_800B6614;

    if (p->unk178E != 0) {
        D_800B640C = 0;
    } else {
        D_800B640C = p->maps[p->unk1780][0x18];
    }
    D_800B6504 = D_800936C4[D_800B640C].unk0;
}

typedef struct {
    SVECTOR *v[4];
    u16 tex;
    u16 flags;
    u8 pad14[8];
} Unk8003A1C8_Face;

void func_8003A6D8(SVECTOR **v);

void func_8003A1C8(s32 *p) {
    Unk8003A1C8_Face *f;
    u16 d;

    p += 2;
    f = (Unk8003A1C8_Face *)p;
    do {
        if ((f->flags & 0x7F) == 12 || (f->flags & 0x7F) == 13) {
            func_8003A6D8(f->v);
            d = func_800288E0(f->v[0], f->v[1]);
            f->v[0]->pad = d * 190;
            f->v[0]->vx = (f->v[0]->vx + f->v[1]->vx + f->v[2]->vx + f->v[3]->vx) / 4;
            f->v[0]->vy = (f->v[0]->vy + f->v[1]->vy + f->v[2]->vy + f->v[3]->vy) / 4;
            f->v[0]->vz = (f->v[0]->vz + f->v[1]->vz + f->v[2]->vz + f->v[3]->vz) / 4;
            if (f->v[0]->vx > 0) {
                f->v[0]->vx -= 20;
            } else {
                f->v[0]->vx += 20;
            }
            f->v[1]->vx = f->v[0]->vx + 0x800;
            f->v[1]->vy = f->v[0]->vy;
            f->v[1]->vz = f->v[0]->vz;
            f->v[1]->pad = 0;
            f->v[2]->vx = f->v[0]->vx - 0x800;
            f->v[2]->vy = f->v[0]->vy;
            f->v[2]->vz = f->v[0]->vz;
            f->v[2]->pad = 0;
            f->v[3]->vx = f->v[0]->vx;
            f->v[3]->vy = f->v[0]->vy;
            f->v[3]->vz = f->v[0]->vz - 400;
            f->v[3]->pad = 0;
        }
    } while ((f++->flags & 0x80) == 0);
}

void func_8003A428(void) {
    D_800B6464 = D_800BA780;
}

typedef struct {
    s32 v[4];
    u16 tex;
    u16 flags;
} Unk8003A440_SrcFace;

typedef struct {
    SVECTOR *v[4];
    u16 tex;
    u16 flags;
    s32 unk14;
    s32 unk18;
} Unk8003A440_Face;

typedef struct {
    SVECTOR *verts;
    s16 nvert;
    s16 nface;
    Unk8003A440_Face faces[1];
} Unk8003A440_Model;

extern s32 D_800922B8[];

s32 *func_8003A440(s32 *src, Unk8003A440_Face *f, s32 tex) {
    Unk8003A440_Model *dst = (Unk8003A440_Model *)f;
    Unk8003A440_SrcFace *sf;
    s32 n;
    s32 nv;
    s32 i;
    s32 k;
    SVECTOR *verts;
    SVECTOR *sv;
    s16 minx, minz, maxx, maxz;

    f = dst->faces;
    n = src[3];
    nv = src[4];
    src += 5;
    sf = (Unk8003A440_SrcFace *)src;
    verts = (SVECTOR *)&f[n + 1];
    dst->verts = verts;
    dst->nvert = nv;
    dst->nface = n;
    while (n-- != 0) {
        k = sf->v[0];
        f->v[0] = &verts[k];
        k = sf->v[1];
        f->v[1] = &verts[k];
        k = sf->v[2];
        f->v[2] = &verts[k];
        k = sf->v[3];
        if (k != -1) {
            f->v[3] = &verts[k];
        } else {
            f->v[3] = (SVECTOR *)k;
        }
        f->flags = sf->flags;
        if (f->tex != 0x5F) {
            f->tex = tex + (sf->tex & 0x3F);
        }
        f->tex *= 40;
        f->unk14 = D_800922B8[sf->flags & 0x1F];
        f->unk18 = D_800922B8[sf->flags & 0x1F];
        f++;
        sf++;
    }
    f->unk14 = 0;
    f->unk18 = 0;
    sv = (SVECTOR *)sf;
    minx = 0;
    minz = 0;
    maxx = 0;
    maxz = 0;
    i = nv;
    while (i-- != 0) {
        *verts = *sv;
        verts->pad = -1;
        if (sv->vx < minx) {
            minx = sv->vx;
        }
        if (sv->vz < minz) {
            minz = sv->vz;
        }
        if (maxx < sv->vx) {
            maxx = sv->vx;
        }
        if (maxz < sv->vz) {
            maxz = sv->vz;
        }
        verts++;
        sv++;
    }
    return (s32 *)func_8002826C((s32)verts);
}

void func_8003A660(s16 n, s32 *a) {
    s32 t;

    while (n-- != 0) {
        if (a[3] != -1) {
            t = a[0];
            a[0] = a[1];
            a[1] = a[2];
            a[2] = a[3];
            a[3] = t;
        } else {
            t = a[0];
            a[0] = a[1];
            a[1] = a[2];
            a[2] = t;
        }
    }
}

void func_8003A6D8(SVECTOR **v) {
    s16 mid = (v[0]->vy + v[1]->vy + v[2]->vy + v[3]->vy) >> 2;

    if (v[0]->vy < mid && v[1]->vy < mid) {
        return;
    }
    func_8003A660(1, (s32 *)v);
    if (v[0]->vy < mid && v[1]->vy < mid) {
        return;
    }
    func_8003A660(1, (s32 *)v);
    if (v[0]->vy < mid && v[1]->vy < mid) {
        return;
    }
    func_8003A660(1, (s32 *)v);
}

typedef struct {
    s32 v[4];
    u16 tex;
    u16 clut;
} Unk8003A7D8_Face;

extern u16 D_800B851E;
extern u16 D_800B8520;

void func_8003A7D8(s32 *p) {
    s16 min = 0x4000;
    Unk8003A7D8_Face *f;
    Unk8003A7D8_Face *base;
    s32 faces = p[3];
    s32 verts = p[4];
    SVECTOR *v;
    s32 i;
    s32 n;
    s16 k;
    s16 t;
    u16 c;

    p += 5;
    base = (Unk8003A7D8_Face *)p;
    v = (SVECTOR *)(base + faces);
    D_800B6104 = (s32 **)(v + verts);
    for (i = 0, f = base; i < faces; i++, f++) {
        n = f->v[0];
        f->v[0] = (s32)&v[n];
        n = f->v[1];
        f->v[1] = (s32)&v[n];
        n = f->v[2];
        f->v[2] = (s32)&v[n];
        if (f->v[3] == -1) {
            f->v[3] = f->v[2];
        } else {
            n = f->v[3];
            f->v[3] = (s32)&v[n];
        }
        if ((f->clut & 0x3F) == 0x19) {
            func_8003AA90((void *)f);
        }
        if ((f->clut & 0x3F) == 0x18) {
            func_8003ABF0((void *)f);
        }
        f->tex *= 40;
        c = f->clut;
        t = c >> 8;
        if (t == 0) {
            t = 8;
        }
        if (D_800B5D74 != 0) {
            t += 4;
        }
        t = (t + 1) / 2;
        if (t > 7) {
            t = 7;
        }
        f->clut = ((7 - t) << 8) | (c & 0xFF);
    }
    k = D_800B851E * D_800B8520;
    while (k--) {
        if ((s32)D_800B6104[k] != -1) {
            D_800B6104[k] = (s32 *)&(base)[(s32)D_800B6104[k]];
        }
    }
    v = (SVECTOR *)(base + faces);
    i = verts;
    while (i--) {
        if (v->vy < min) {
            min = v->vy;
        }
        v++;
    }
    v = (SVECTOR *)(base + faces);
    i = verts;
    while (i--) {
        v->vy -= min;
        v++;
    }
}

typedef struct {
    s16 v[6];
} Unk80086C78;

typedef struct {
    SVECTOR *p0;
    SVECTOR *p1;
    u8 pad8[8];
    s16 unk10;
} Unk8003ABF0_Obj;

extern Unk80086C78 D_80086C78;

void func_8003AA90(Unk8003ABF0_Obj *o) {
    Unk80086C78 t = D_80086C78;
    s32 q;

    func_8003A6D8((SVECTOR **)o);
    o->p0->vx = (o->p0->vx + o->p1->vx) >> 1;
    o->p0->vy = (o->p0->vy + o->p1->vy) >> 1;
    o->p0->vz = (o->p0->vz + o->p1->vz) >> 1;
    q = (s16)((o->p0->vx + o->p0->vz) / 33);
    o->unk10 = (q < 0 ? -q : q) % 6 * 5 + 224;
}

void func_8003ABF0(Unk8003ABF0_Obj *o) {
    Unk80086C78 t = D_80086C78;
    s32 q;

    func_8003A6D8((SVECTOR **)o);
    o->p0->vx = (o->p0->vx + o->p1->vx) >> 1;
    o->p0->vy = (o->p0->vy + o->p1->vy) >> 1;
    o->p0->vz = (o->p0->vz + o->p1->vz) >> 1;
    q = (s16)((o->p0->vx + o->p0->vz) / 33);
    o->unk10 = (q < 0 ? -q : q) % 6 + 314;
}

// NON_MATCHING: a counter lands in a different register
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_8003AD48);
#else
typedef struct {
    s32 v[4];
    u16 tex;
    u16 clut;
} Unk8003AD48_Face;

typedef struct {
    s32 faces;
    u8 unk4;
    u8 pad5[7];
} Unk8003AD48_Cell;

typedef struct {
    Unk8003AD48_Cell cells[64];
    u8 pad300[0xA00];
} Unk8003AD48_Block;

typedef struct {
    s32 block;
    u8 pad4[2];
    u8 unk6;
    u8 unk7;
} Unk8003AD48_Map;

typedef struct {
    s16 unk0;
    s16 halfW;
    s16 halfH;
    u16 w;
    u16 h;
    s16 sizeX;
    s16 sizeZ;
    s16 padE;
    s32 numFaces;
    s32 numVerts;
    Unk8003AD48_Block *blocks;
    Unk8003AD48_Face *faces;
    s32 unk20;
    SVECTOR *verts;
} Unk800B8518;

extern Unk800B8518 D_800B8518;

void func_8003AD48(s32 *p) {
    s16 w;
    s16 h;
    s32 size;
    s32 row;
    s16 i;
    s16 m;
    s32 idx;
    u16 c;
    s16 j;
    s32 k;
    s16 n;
    s16 rows;
    Unk8003AD48_Cell *cell;
    Unk8003AD48_Face *f;
    SVECTOR *verts;

    w = p[1];
    D_800B8518.w = w;
    h = p[2];
    D_800B8518.h = h;
    row = sizeof(Unk8003AD48_Block) * D_800B8518.h;
    size = D_800B8518.w * row;
    D_800B8518.numFaces = p[3];
    D_800B8518.numVerts = p[4];
    D_800B8518.unk0 = 1;
    p += 5;
    D_800B8518.faces = (Unk8003AD48_Face *)p;
    p = (s32 *)((Unk8003AD48_Face *)p + D_800B8518.numFaces);
    D_800B8518.blocks = (Unk8003AD48_Block *)p;
    D_800B8518.halfH = D_800B8518.h >> 1;
    D_800B8518.halfW = D_800B8518.w >> 1;
    D_800B8518.sizeX = w << 9;
    D_800B8518.sizeZ = h << 9;
    size += (s32)p;
    D_800B8518.verts = (SVECTOR *)size;
    i = w * h;
    while (i--) {
        cell = D_800B8518.blocks[i].cells;
        f = D_800B8518.faces;
        k = 63;
        do {
            cell->unk4 = 0;
            idx = cell->faces;
            if (idx == -1) {
                cell->faces = 0;
            } else {
                cell->faces = (s32)&f[idx];
            }
            cell++;
        } while (k--);
    }
    f = D_800B8518.faces;
    verts = D_800B8518.verts;
    for (k = 0; k < D_800B8518.numFaces; k++, f++) {
        idx = f->v[0];
        f->v[0] = (s32)&verts[idx];
        idx = f->v[1];
        f->v[1] = (s32)&verts[idx];
        idx = f->v[2];
        f->v[2] = (s32)&verts[idx];
        if (f->v[3] == -1) {
            f->v[3] = f->v[2];
        } else {
            f->v[3] = (s32)&verts[f->v[3]];
        }
        if ((f->clut & 0x3F) == 7) {
            s32 d = D_800B5D74;

            if (d & 1) {
            func_8003A6D8((SVECTOR **)f);
        }
        }
        if ((f->clut & 0x3F) == 0x19) {
            func_8003AA90((void *)f);
        }
        f->tex *= 40;
        c = f->clut;
        n = c >> 8;
        if (n == 0) {
            n = 8;
        }
        if (D_800B5D74 != 0) {
            n += 4;
        }
        n = (n + 1) / 2;
        if (n >= 8) {
            n = 7;
        }
        f->clut = ((7 - n) << 8) | (c & 0xFF);
    }
    D_800B62C4 = (Unk800B62C4 *)((u8 *)(D_800B8518.numVerts + D_800B8518.verts) + 4);
    rows = (D_800B8518.numVerts + D_800B8518.verts)->vy;
    m = 0x7F;
    do {
        j = 0x3F;
        do {
            if (m < rows) {
                idx = ((Unk8003AD48_Map *)D_800B62C4)[(j & 0x3F) + ((m & 0x7F) << 6)].block;
                ((Unk8003AD48_Map *)D_800B62C4)[(j & 0x3F) + ((m & 0x7F) << 6)].unk6 = idx;
                ((Unk8003AD48_Map *)D_800B62C4)[(j & 0x3F) + ((m & 0x7F) << 6)].block = (s32)&D_800B8518.blocks[idx];
                ((Unk8003AD48_Map *)D_800B62C4)[(j & 0x3F) + ((m & 0x7F) << 6)].unk7 = 0xFF;
            } else {
                ((Unk8003AD48_Map *)D_800B62C4)[(j & 0x3F) + ((m & 0x7F) << 6)].unk6 = 0;
                ((Unk8003AD48_Map *)D_800B62C4)[(j & 0x3F) + ((m & 0x7F) << 6)].block = 0;
                ((Unk8003AD48_Map *)D_800B62C4)[(j & 0x3F) + ((m & 0x7F) << 6)].unk7 = 0;
            }
        } while (j--);
    } while (m--);
}
#endif

typedef struct {
    VECTOR base;
    SVECTOR rot;
    s16 unk18;
    u8 pad1A[4];
    s16 unk1E;
    s16 unk20;
    s16 pad22;
    s32 unk24;
    VECTOR from;
    VECTOR to;
    s16 t;
    s16 unk4A;
} Unk8003B178;

extern s32 D_801FAB9C;

void func_8003B178(void) {
    Unk8003B178 *o = (Unk8003B178 *)D_800B604C->vals;
    VECTOR v;

    v.vx = o->base.vx;
    v.vy = o->base.vy;
    v.vz = o->base.vz;
    func_80029060((s16 *)&o->from, (s16 *)&o->to, o->t, (s16 *)&v);
    o->t = func_8002881C(o->t, 0x1000, D_800B56A2 * 32);
    if (o->t == 0x1000) {
        o->from.vx = o->to.vx;
        o->from.vy = o->to.vy;
        o->from.vz = o->to.vz;
        o->to.vx = o->base.vx + (s16)func_80074910(0x1000) - 0x800;
        o->to.vz = o->base.vz + (s16)func_80074910(0x1000) - 0x800;
        o->to.vy = (s16)func_80028BF0(&o->to);
        o->t = 0;
    }
    v.vy += o->unk18 + ((D_80094174[(D_800B5F64 << 4) & 0xFF0] * 0x80) >> 12);
    D_800B5DE4 = func_80074910(2);
    D_800B5DEC = func_80074910(2);
    if ((s16)func_800210B8((void *)D_801FAB9C, &v, (s16 *)&o->rot) == 0) {
        if (++o->unk4A >= 0x3D) {
            func_8004DCC4(o->unk24);
            func_800728A4();
            return;
        }
    } else {
        o->unk4A = 0;
    }
    if (func_80028A48(&v, &D_800B659C->pos) < 3000) {
        o->unk18 = func_8002881C(o->unk18, 0x5DC, D_800B56A2 * 64);
    } else {
        o->unk18 = func_8002881C(o->unk18, 0x200, D_800B56A2 * 8);
    }
    o->rot.vy += D_800B56A2 * 128;
    if (o->unk1E-- < 0) {
        o->rot.vz = func_80028868(o->rot.vz, o->unk20, D_800B56A2 * 8);
        if (o->rot.vz == o->unk20) {
            o->unk1E = func_80074910(100) + 0x32;
            o->unk20 += 0x800;
        }
    }
}

typedef struct {
    VECTOR pos;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 pad16;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    s16 pad22;
    u8 *unk24;
    VECTOR unk28;
    VECTOR unk38;
    s16 unk48;
    s16 unk4A;
} Unk8003B40C;

void func_8003B178(void);

void func_8003B40C(s16 x, s16 z, u8 *obj) {
    struct Task *t;
    Unk8003B40C *p;

    D_801F76D0.vx = (x << 9) + 0x100;
    D_801F76D0.vz = (z << 9) + 0x100;
    t = func_80072768(D_801F80B0[3], func_8003B178, 0x4C);
    if (t != NULL) {
        obj[4] = 0;
        p = (Unk8003B40C *)t->vals;
        p->unk1E = func_80074910(100) + 50;
        p->unk20 = (s16)func_80074910(2) * 0x800;
        p->unk24 = obj;
        p->unk4A = 0;
        p->pos.vx = D_801F76D0.vx;
        p->pos.vz = D_801F76D0.vz;
        p->pos.vy = (s16)func_80028BF0(&p->pos);
        p->unk28.vx = p->pos.vx;
        p->unk28.vy = p->pos.vy;
        p->unk28.vz = p->pos.vz;
        p->unk38.vx = p->pos.vx;
        p->unk38.vy = p->pos.vy;
        p->unk38.vz = p->pos.vz;
        p->unk48 = 0;
        p->unk12 = 0;
        p->unk10 = 0;
        p->unk14 = 0;
        p->unk18 = 200;
        p->unk1A = 0;
        p->unk1C = func_80074910(0x40);
    }
}

void func_8003B540(s16 *angle, s16 *speed) {
    s16 i;

    for (i = 0; i < 16; i++) {
        *angle += *speed;
        if (*angle > 0) {
            (*speed)--;
            if (*angle > 180) {
                *angle = 180;
            }
        } else {
            (*speed)++;
        }
        angle++;
        speed++;
    }
}

typedef struct {
    SVECTOR rot;
    SVECTOR top[16];
    SVECTOR bottom[16];
} Unk8003B5CC;

extern SVECTOR D_800923E0;
extern SVECTOR D_800923E8;
extern s16 D_800923C4[];
extern s16 D_800B611C;
void func_8003C014(void);

void func_8003B5CC(void) {
    Unk8003B5CC *p = (Unk8003B5CC *)D_800B604C->vals;
    SVECTOR uv[5] = {{0, 0, 0, 0}, {128, 0, 4, 0}, {0, 64, 16, 0}, {128, 64, 20, 0}, {0, 128, 32, 0}};
    s16 i;
    s16 j;

    D_800923E8.vy = D_800923E0.vy + D_800923C4[D_800B611C];
    p->rot.vx = 0;
    p->rot.vz = 0;
    i = 15;
    do {
        p->rot.vy = i << 8;
        func_8002CA84(&p->rot, &D_801FA428);
        ApplyMatrix(&D_801FA428, &D_800923E0, &D_801CA274);
        p->bottom[i].vx = D_801CA274.vx;
        p->bottom[i].vy = D_801CA274.vy;
        p->bottom[i].vz = D_801CA274.vz;
        ApplyMatrix(&D_801FA428, &D_800923E8, &D_801CA274);
        p->top[i].vx = D_801CA274.vx;
        p->top[i].vy = D_801CA274.vy;
        p->top[i].vz = D_801CA274.vz;
    } while (i--);
    D_800B604C->func = func_8003C014;
    j = 0;
    do {
        D_8018CDD4[j + 512].u0 = uv[j].vx;
        D_8018CDD4[j + 512].v0 = uv[j].vy;
        D_8018CDD4[j + 512].u1 = uv[j].vx + 127;
        D_8018CDD4[j + 512].v1 = uv[j].vy;
        D_8018CDD4[j + 512].u1b = uv[j].vx + 127;
        D_8018CDD4[j + 512].v1b = uv[j].vy;
        D_8018CDD4[j + 512].u1c = uv[j].vx + 127;
        D_8018CDD4[j + 512].v1c = uv[j].vy;
        D_8018CDD4[j + 512].u2 = uv[j].vx;
        D_8018CDD4[j + 512].v2 = uv[j].vy + 31;
        D_8018CDD4[j + 512].u3 = uv[j].vx + 127;
        D_8018CDD4[j + 512].v3 = uv[j].vy + 31;
        D_8018CDD4[j + 512].clut = D_8018CDD4[uv[j].vz + 512].clut;
        j++;
    } while (j < 4);
}

INCLUDE_RODATA("asm/dh3/nonmatchings/dh3", D_80086CAC);

typedef struct {
    u8 r0, g0, b0, pad3;
    u8 r1, g1, b1, pad7;
} ColorPair;

extern ColorPair D_800937C4[];

void func_8003B978(u8 *top, u8 *bottom) {
    s16 t = D_800B5EF4;

    top[0] = func_80071B7C(D_800937C4[D_800B64B4].r0, D_800937C4[D_800B64B4 + 1].r0, t);
    top[1] = func_80071B7C(D_800937C4[D_800B64B4].g0, D_800937C4[D_800B64B4 + 1].g0, t);
    top[2] = func_80071B7C(D_800937C4[D_800B64B4].b0, D_800937C4[D_800B64B4 + 1].b0, t);
    bottom[0] = func_80071B7C(D_800937C4[D_800B64B4].r1, D_800937C4[D_800B64B4 + 1].r1, t);
    bottom[1] = func_80071B7C(D_800937C4[D_800B64B4].g1, D_800937C4[D_800B64B4 + 1].g1, t);
    bottom[2] = func_80071B7C(D_800937C4[D_800B64B4].b1, D_800937C4[D_800B64B4 + 1].b1, t);
    D_800B5EF4 = func_8002881C(D_800B5EF4, 0x1000, D_800B56A2);
}

typedef struct {
    SVECTOR rot;
    u8 pad8[0x200];
    SVECTOR v[2];
} Unk8003BB68;

extern u8 D_800B60BC[];
extern u8 D_800B63FC[];
extern SVECTOR D_800923F0[];
extern s16 D_800B6084;

void func_8003BB68(void) {
    Unk8003BB68 *d = (Unk8003BB68 *)D_800B604C->vals;
    POLY_G4 *prim = D_800B63AC;
    DVECTOR a;
    DVECTOR b;
    s16 i;
    s32 first;
    s32 dx;

    func_8003B978(D_800B63FC, D_800B60BC);
    D_800B61BC[0] = (D_800B63FC[0] + D_800B60BC[0]) >> 1;
    D_800B61BC[1] = (D_800B63FC[1] + D_800B60BC[1]) >> 1;
    D_800B61BC[2] = (D_800B63FC[2] + D_800B60BC[2]) >> 1;
    d->rot.vy = D_800B6126;
    func_8002CA84(&d->rot, &D_801FA428);
    i = 1;
    first = 0;
    do {
        ApplyMatrix(&D_801FA428, &D_800923F0[i + first], &D_801CA274);
        d->v[i].vx = D_801CA274.vx;
        d->v[i].vy = D_801CA274.vy;
        d->v[i].vz = D_801CA274.vz;
    } while (i--);
    func_80084978(&D_801FA428, &D_80091BA8);
    SetRotMatrix(&D_801981D4);
    SetTransMatrix(&D_801FA428);
    RotTransPers(&d->v[0], (s32 *)&a, &D_800B5CFC, &D_800B642C);
    RotTransPers(&d->v[1], (s32 *)&b, &D_800B5CFC, &D_800B642C);
    dx = b.vx - a.vx;
    if (ABS(dx) < 40) {
        prim->y1 = prim->y0 = D_800B645C;
    } else {
        prim->y0 = -a.vx * (b.vy - a.vy) / dx + a.vy;
        prim->y1 = (D_800B636C - a.vx) * (b.vy - a.vy) / (b.vx - a.vx) + a.vy;
    }
    prim->x0 = 0;
    prim->x1 = D_800B636C;
    prim->x2 = 0;
    prim->y2 = 0;
    prim->x3 = D_800B636C;
    prim->y3 = 0;
    D_800B6084 = (prim->y1 + prim->y2) >> 1;
    D_800B5CFC = prim->y1 * 34;
    if (D_800B5CFC > 0x1000) {
        D_800B5CFC = 0x1000;
    }
    if (D_800B5CFC < 0) {
        D_800B5CFC = 0;
    }
    prim->r3 = func_80071B7C(D_800B60BC[0], D_800B63FC[0], D_800B5CFC);
    prim->g3 = func_80071B7C(D_800B60BC[1], D_800B63FC[1], D_800B5CFC);
    prim->b3 = func_80071B7C(D_800B60BC[2], D_800B63FC[2], D_800B5CFC);
    D_800B5CFC = prim->y0 * 34;
    if (D_800B5CFC > 0x1000) {
        D_800B5CFC = 0x1000;
    }
    if (D_800B5CFC < 0) {
        D_800B5CFC = 0;
    }
    prim->r2 = func_80071B7C(D_800B60BC[0], D_800B63FC[0], D_800B5CFC);
    prim->g2 = func_80071B7C(D_800B60BC[1], D_800B63FC[1], D_800B5CFC);
    prim->b2 = func_80071B7C(D_800B60BC[2], D_800B63FC[2], D_800B5CFC);
    prim->r1 = D_800B60BC[0];
    prim->g1 = D_800B60BC[1];
    prim->b1 = D_800B60BC[2];
    prim->r0 = D_800B60BC[0];
    prim->g0 = D_800B60BC[1];
    prim->b0 = D_800B60BC[2];
    SetPolyG4(prim);
    AddPrim(D_800B62CC + 0x3FF, prim++);
    D_800B63AC = prim;
}

typedef struct {
    u32 uv0;
    u32 uv1;
    u16 uv2;
    u16 uv3;
    u8 padC[0x1C];
} Unk8003C014_Tex;

typedef struct {
    u8 pad0[8];
    SVECTOR top[16];
    SVECTOR bottom[16];
} Unk8003C014;

extern s16 D_800B611C;
void func_8003BB68(void);

void func_8003C014(void) {
    Unk8003C014 *d = (Unk8003C014 *)D_800B604C->vals;
    PackedFT4 *prim;
    PackedFT4 *start;
    s16 i;
    s16 k;

    if ((u32)((u8 *)D_800B63AC - D_800B6334) > 0xD733) {
        return;
    }
    func_8003BB68();
    if (D_800B5D74 != 0) {
        return;
    }
    i = 4;
    prim = D_800B63AC;
    k = ((D_800B6126 - 500) & 0xFFF) >> 8;
    start = prim;
    do {
        RotTransPers4(&d->top[k], &d->top[(k + 1) & 0xF], &d->bottom[(k + 1) & 0xF], &d->bottom[k], &prim->xy1, &prim->xy0, &prim->xy2, &prim->xy3, &D_800B5CFC, &D_800B642C);
        *(u32 *)&start->uv0 = ((Unk8003C014_Tex *)D_8018CDD4)[512].uv0;
        *(u32 *)&start->uv1 = ((Unk8003C014_Tex *)D_8018CDD4)[512].uv1;
        *(u16 *)&start->uv2 = ((Unk8003C014_Tex *)D_8018CDD4)[512].uv2;
        *(u16 *)&start->uv3 = ((Unk8003C014_Tex *)D_8018CDD4)[512].uv3;
        SetPolyFT4(prim);
        SetShadeTex(prim, 1);
        k = (k + 1) % 16;
        AddPrim(D_800B62CC + 0x3FE, start++);
        prim++;
    } while (i--);
    D_800B63AC = prim;
    if (D_800B611C == 1 || D_800B611C == 4 || D_800B61A4->unk1A != 0) {
        func_8003C214();
    }
}

extern s16 D_800B6084;

void func_8003C214(void) {
    s16 scroll = (u32)((-D_800B6126 & 0xFFF) * 5) >> 4;
    s16 off = scroll % 160;
    POLY_GT4 *start = (POLY_GT4 *)D_800B63AC;
    POLY_GT4 *prim;
    s16 i;
    u32 *tex;

    if ((u32)((u8 *)start - D_800B6334) > 0xD6C7) {
        return;
    }
    prim = start;
    i = 2;
    do {
        prim->x2 = prim->x0 = i * 160 - off;
        prim->x3 = prim->x1 = (i + 1) * 160 - off;
        prim->y0 = prim->y1 = 0;
        prim->y2 = prim->y3 = D_800B6084 + 0x50;
        tex = (u32 *)&D_8018CDD4[632];
        *(u32 *)&prim->u0 = tex[0];
        *(u32 *)&prim->u1 = ((TexWords *)D_8018CDD4)[632].uv1b;
        *(u16 *)&prim->u2 = ((TexWords *)D_8018CDD4)[632].uv2;
        *(u16 *)&prim->u3 = ((TexWords *)D_8018CDD4)[632].uv3;
        prim->u2 = prim->u0 = 0;
        prim->u3 = prim->u1 = 0x3F;
        prim->v1 = prim->v0 = 0xC0;
        prim->v3 = prim->v2 = 0xFF;
        prim->r0 = 0x64;
        prim->g0 = 0x64;
        prim->b0 = 0x64;
        prim->r1 = 0x64;
        prim->g1 = 0x64;
        prim->b1 = 0x64;
        prim->r2 = 0;
        prim->g2 = 0;
        prim->b2 = 0;
        prim->r3 = 0;
        prim->g3 = 0;
        prim->b3 = 0;
        SetPolyGT4(start);
        SetSemiTrans(start, 1);
        AddPrim(D_800B62CC + 1022, prim++);
        start++;
    } while (i--);
    scroll = (u32)((-D_800B6126 & 0xFFF) * 5) >> 4;
    off = abs(scroll + D_800B5F64 / 4) % 160;
    prim = start;
    i = 2;
    do {
        prim->x2 = prim->x0 = i * 160 - off;
        prim->x3 = prim->x1 = (i + 1) * 160 - off;
        prim->y0 = prim->y1 = 0;
        prim->y2 = prim->y3 = D_800B6084 + 0x5A;
        tex = (u32 *)&D_8018CDD4[632];
        *(u32 *)&prim->u0 = tex[0];
        *(u32 *)&prim->u1 = ((TexWords *)D_8018CDD4)[632].uv1c;
        *(u16 *)&prim->u2 = ((TexWords *)D_8018CDD4)[632].uv2;
        *(u16 *)&prim->u3 = ((TexWords *)D_8018CDD4)[632].uv3;
        prim->u2 = prim->u0 = 0;
        prim->u3 = prim->u1 = 0x3F;
        prim->v3 = prim->v2 = 0xC0;
        prim->v1 = prim->v0 = 0xFF;
        prim->r0 = 0x3C;
        prim->g0 = 0x3C;
        prim->b0 = 0x3C;
        prim->r1 = 0x3C;
        prim->g1 = 0x3C;
        prim->b1 = 0x3C;
        prim->r2 = 0;
        prim->g2 = 0;
        prim->b2 = 0;
        prim->r3 = 0;
        prim->g3 = 0;
        prim->b3 = 0;
        SetPolyGT4(start);
        SetSemiTrans(start, 1);
        AddPrim(D_800B62CC + 1022, prim++);
        start++;
    } while (i--);
    D_800B63AC = (void *)start;
}

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
} Unk8003C5C0;

s32 func_80028A48(VECTOR *a, VECTOR *b);

s32 func_8003C5C0(Unk8003C5C0 *obj) {
    return -(func_80028A48(&D_800B659C->pos, &obj->pos) < 350);
}

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
    u8 pad20[0x83];
    u8 unkA3;
} Unk8003C5F0;

void func_8003C5F0(Unk8003C5F0 *obj) {
    if ((func_80056B14(&obj->pos) >> 12) == 15 && obj->unkA3 != 5) {
        obj->unkA3 = 5;
        obj->pos.vy -= 0x40;
    }
}

void func_8003C648(void) {
    if ((s16)func_80074910(2)) {
        if (func_80074910(13) & 2) {
            D_800B64CC = func_80074910(2) + 0x30;
        } else {
            D_800B6374 = func_80074910(2) + 0x2E;
        }
    }
}

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
    SVECTOR rot;
    u8 pad28[0x38];
    s16 unk60;
    s16 unk62;
    s16 unk64;
    u8 pad66[6];
    s16 unk6C;
    u8 pad6E[2];
    s32 unk70;
    s16 unk74;
    u8 pad76[2];
    u8 unk78[0x2B];
    u8 unkA3;
    u8 padA4[0xE];
    s16 unkB2;
    s16 unkB4;
    s16 padB6;
    s16 unkB8;
    u8 padBA[6];
    VECTOR unkC0;
} Unk8003C6B8;

struct Unk8003BA6C_Task;

void func_8003D9F8(void);
void func_80048B74();
void func_80048C14();

void func_8003C6B8(VECTOR *pos) {
    struct Task *t = (struct Task *)func_800724C4(func_8003D9F8, 0x31, 0xD0);
    Unk8003C6B8 *p;

    if (t == NULL) {
        return;
    }
    p = (Unk8003C6B8 *)t->vals;
    p->unkB8 = -1;
    p->unk70 = 0;
    p->pos.vx = (s16)func_80074910(0x100) + pos->vx - 0x80;
    p->unkB4 = p->pos.vz = (s16)func_80074910(0x100) + pos->vz - 0x80;
    p->pos.vy = (s16)func_80028BF0(&p->pos);
    p->rot.vx = 0;
    p->rot.vz = 0;
    p->unkC0.vx = p->pos.vx;
    p->unkC0.vy = p->pos.vy;
    p->unkC0.vz = p->pos.vz;
    p->rot.vy = func_80074910(0x1000);
    p->unk74 = 0;
    func_80048B74(p->unk78);
    func_80048830(p->unk78, 0);
    if (D_800B6614->unk1788 != 0) {
        p->unkA3 = 4;
    }
    p->unk60 = func_80074910(0x80) - 0x40;
    p->unk64 = func_80074910(0x80) - 0x40;
    p->unk62 = func_80074910(0x10) + 0x20;
    func_80048C14(p->unk78, (s16)func_80074910(3) + 6, 0, 0x54, 2);
    p->unkB2 = -1;
    p->unk6C = 30;
}

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
    SVECTOR rot;
    u8 pad28[0x28];
    s16 unk50;
    s16 unk52;
    u8 pad54[0xC];
    s16 unk60;
    s16 unk62;
    s16 unk64;
    u8 pad66[6];
    s16 unk6C;
    u8 pad6E[2];
    s32 unk70;
    s16 unk74;
    u8 pad76[2];
    u8 unk78[0x14];
    s16 unk8C;
    u8 pad8E[0x15];
    u8 unkA3;
    u8 padA4[0xC];
    s16 unkB0;
    s16 unkB2;
    s16 unkB4;
    s16 unkB6;
    s16 unkB8;
    s16 unkBA;
} Unk8003D7E4;

s16 func_8003C838(void *obj) {
    Unk8003D7E4 *p = obj;
    s32 dx;
    s32 dz;
    s32 d;

    if (D_800B605C != 0 && func_80028A48(&p->pos, &D_801FA648) < D_800B605C) {
        func_80048C14(p->unk78, (s16)func_80074910(3) + 6, 0, 0x54, 2);
        dx = p->pos.vx - D_801FA648.vx;
        dz = p->pos.vz - D_801FA648.vz;
        d = SquareRoot0(dx * dx + dz * dz);
        if (d != 0) {
            dx = -(dx * (s16)func_80074910(20)) / d;
            dz = -(dz * (s16)func_80074910(20)) / d;
            if (dx > 20) {
                dx = 20;
            }
            if (dz > 20) {
                dz = 20;
            }
            if (dx < -20) {
                dx = -20;
            }
            if (dz < -20) {
                dz = -20;
            }
        } else {
            dx = 0;
            dz = 0;
        }
        if (D_800B6614->unk1788 != 0) {
            p->unkA3 = 4;
            p->unk62 = func_80074910(16) + 0x30;
        } else {
            p->unk62 = 8;
        }
        p->unk60 = dx;
        p->unk64 = dz;
        p->unkB2 = -1;
        p->unk6C = 0x1E;
        return -1;
    }
    if (D_800B5DD4 != 0 && func_80028A48(&p->pos, &D_801981F4) > D_800B5DD4) {
        func_80048C14(p->unk78, (s16)func_80074910(3) + 6, 0, 0x54, 2);
        p->unk60 = D_800B5D54.vx;
        p->unk64 = D_800B5D54.vz;
        p->unk62 = func_80074910(16) + 0x30;
        p->unkB2 = -1;
        p->unk6C = 0x1E;
        return -1;
    }
    return 0;
}

s32 func_8003E35C();
s32 func_8003E25C();
s16 func_8003C838(void *p);
void func_8003E624(void);
void func_8003DC64(void);
void func_8003CD1C(void);
void func_8003E67C();

void func_8003CAF8(void) {
    Unk8003D7E4 *p = (Unk8003D7E4 *)D_800B604C->vals;

    p->rot.vy = func_80028868(p->rot.vy, (s16)func_80028648(&p->pos, &D_800B659C->pos), 0x80);
    if (func_80048D54(p->unk78)) {
        if (p->unkB2 != 0) {
            func_80048C14(p->unk78, (s16)func_80074910(2) + 9, 0, 0x54, 8);
            p->unk8C = 0;
            p->unk6C = 0x14;
            D_800B604C->func = func_8003CD1C;
        } else {
            func_8003E67C();
        }
    }
    if ((s16)func_80048E70(&p->pos, &p->rot, 0x1000, 0x280, p->unk78) < 4) {
        if (p->unk74++ >= 0x1F) {
            func_8004DCC4(p->unk70);
            func_8004DC84(p->unkB8, p->unkBA);
            D_800B62A4--;
            func_800728A4();
            return;
        }
    } else {
        p->unk74 = 0;
        D_800B604C->unk2C = 0;
    }
    if ((s16)func_8003C5C0((Unk8003C5C0 *)p)) {
        D_800B6664++;
        D_800B604C->func = func_8003DC64;
        func_8003DC64();
        return;
    }
    func_8003E35C(p);
    if ((s16)func_8003E25C(p)) {
        D_800B604C->func = func_8003E624;
    }
    if ((s16)func_8003C838(p)) {
        D_800B604C->func = func_8003D9F8;
    }
    func_8003C5F0((void *)p);
}

void func_8003CD1C(void) {
    Unk8003D7E4 *p = (Unk8003D7E4 *)D_800B604C->vals;
    SVECTOR step = {0, 0, -8, 0};
    s16 h;

    if (func_80028A48(&D_801981F4, &p->pos) > 0x2000) {
        func_8004DCC4(p->unk70);
        func_8004DC84(p->unkB8, p->unkBA);
        D_800B62A4--;
        func_800728A4();
        return;
    }
    p->rot.vy = func_80028868(p->rot.vy, p->unk52, 0x40);
    if (p->unk6C-- < 0) {
        p->unk52 = func_80074910(0x1000);
        p->unk6C = 0x14;
        if ((s16)func_80074910(3) == 0) {
            func_80048C14(p->unk78, (s16)func_80074910(4) + 0xB, 0, 0x54, 8);
            D_800B604C->func = func_8003CAF8;
        }
    }
    func_80028310(&p->rot, &step, &p->pos, &D_801F76D0);
    h = func_80028BF0(&p->pos);
    if (h - p->pos.vy > 0x40) {
        func_8003E67C(p, h);
        return;
    }
    p->pos.vx = D_801F76D0.vx;
    p->pos.vz = D_801F76D0.vz;
    p->pos.vy = h;
    func_8003E35C(p);
    func_80048D54(p->unk78);
    if ((s16)func_80048E70(&p->pos, &p->rot, 0x1000, 0x280, p->unk78) < 4) {
        if (p->unk74++ >= 0x1F) {
            func_8004DCC4(p->unk70);
            func_8004DC84(p->unkB8, p->unkBA);
            D_800B62A4--;
            func_800728A4();
            return;
        }
    } else {
        p->unk74 = 0;
        D_800B604C->unk2C = 0;
    }
    if ((s16)func_8003C5C0((Unk8003C5C0 *)p)) {
        D_800B6664++;
        D_800B604C->func = func_8003DC64;
        func_8003DC64();
        return;
    }
    if ((s16)func_8003E25C(p)) {
        D_800B604C->func = func_8003E624;
    }
    if ((s16)func_8003C838(p)) {
        D_800B604C->func = func_8003D9F8;
    }
    func_8003C5F0((void *)p);
}

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
    SVECTOR rot;
    u8 pad28[0x2A];
    s16 unk52;
    u8 pad54[0x18];
    s16 unk6C;
    u8 pad6E[0xA];
    u8 unk78[4];
} Unk8003CFE0_Obj;

s32 func_8003E35C(Unk8003CFE0_Obj *o);
s16 func_80048E70(VECTOR *v, SVECTOR *rot, int a, int b, void *obj);
void func_8003D180();

void func_8003CFE0(void) {
    Unk8003CFE0_Obj *o = (Unk8003CFE0_Obj *)D_800B604C->vals;
    SVECTOR step = {0, 0, -4, 0};

    o->rot.vy = func_80028868(o->rot.vy, o->unk52, 0x40);
    o->unk6C = 0x50;
    func_80028310(&o->rot, &step, &o->pos, &o->pos);
    o->pos.vy = (s16)func_80028BF0(&o->pos);
    func_8003E35C(o);
    func_80048D54(o->unk78);
    func_80048E70(&o->pos, &o->rot, 0x1000, 0x280, o->unk78);
    if ((s16)func_8003C5C0((Unk8003C5C0 *)o)) {
        D_800B6664++;
        D_800B604C->func = func_8003DC64;
        func_8003DC64();
        return;
    }
    if (o->rot.vy == o->unk52) {
        D_800B604C->func = func_8003D180;
    }
    if ((s16)func_8003E25C(o)) {
        D_800B604C->func = func_8003E624;
    }
    if ((s16)func_8003C838(o)) {
        D_800B604C->func = func_8003D9F8;
    }
}

void func_8003D180(void) {
    Unk8003D7E4 *p = (Unk8003D7E4 *)D_800B604C->vals;
    SVECTOR probe = {0, 0, -0xC8, 0};
    SVECTOR step = {0, 0, -0xC, 0};
    s32 t;

    if ((s16)func_80048E70(&p->pos, &p->rot, 0x1000, 0x280, p->unk78) < 4) {
        if (p->unk74++ >= 0x1F) {
            func_8004DCC4(p->unk70);
            func_8004DC84(p->unkB8, p->unkBA);
            D_800B62A4--;
            func_800728A4();
            return;
        }
    } else {
        p->unk74 = 0;
        if (func_80028A48(&D_800B659C->pos, &p->pos) < 0x258 && func_80028CEC(((s16)(func_80028648(&p->pos, &D_800B659C->pos) - p->rot.vy) << 20) >> 20) < 0x2BC) {
            func_80048C14(p->unk78, (s16)func_80074910(4) + 0xB, 0, 0x54, 8);
            D_800B604C->func = func_8003CAF8;
            return;
        }
    }
    if ((s16)func_8003C5C0((Unk8003C5C0 *)p)) {
        D_800B6664++;
        D_800B604C->func = func_8003DC64;
        func_8003DC64();
        return;
    }
    t = func_80056B14(&p->pos) >> 12;
    if (t != 0xE) {
        p->unk6C = 0;
    } else {
        func_80028310(&p->rot, &probe, &p->pos, &D_801F76D0);
        if ((func_80056B14(&D_801F76D0) >> 12) != t) {
            if ((s16)func_80074910(2)) {
                p->unk52 = (p->rot.vy + 0x400) & 0xFFF;
            } else {
                p->unk52 = (p->rot.vy - 0x400) & 0xFFF;
            }
            func_80028310((SVECTOR *)&p->unk50, &probe, &p->pos, &D_801F76D0);
            if ((func_80056B14(&D_801F76D0) >> 12) != 0xE) {
                p->unk52 = (p->unk52 + 0x800) & 0xFFF;
            }
            D_800B604C->func = func_8003CFE0;
        }
    }
    func_80028310(&p->rot, &step, &p->pos, &D_801F76D0);
    p->pos.vx = D_801F76D0.vx;
    p->pos.vz = D_801F76D0.vz;
    p->pos.vy = (s16)func_80028BF0(&p->pos);
    if ((s16)func_8003E35C(p)) {
        func_8003E67C();
        return;
    }
    func_80048D54(p->unk78);
    if (p->unkB0 != 0 && --p->unkB0 == 0) {
        func_8003E67C();
    }
    if ((s16)func_8003E25C(p)) {
        D_800B604C->func = func_8003E624;
    }
    if ((s16)func_8003C838(p)) {
        D_800B604C->func = func_8003D9F8;
    }
}

typedef struct {
    u8 pad0[0xC];
    s16 unkC;
    s16 unkE;
    u8 pad10[0x18];
    s32 unk28;
    u8 pad2C[4];
    s32 unk30;
    u8 pad34[4];
    s16 unk38;
    u8 pad3A[2];
    s16 unk3C;
} Unk8003D55C;

void func_8003D55C(Unk8003D55C *p) {
    p->unk28 = 0x32000;
    p->unk30 = 0x32000;
    p->unk38 = 0;
    p->unk3C = 0;
    p->unkC = 0;
    p->unkE = 0;
}

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    u8 pad26[0x46];
    s16 unk6C;
    u8 pad6E[6];
    s16 unk74;
    u8 pad76[2];
    u8 anim[0x20];
    u8 pad98[0x18];
    s16 unkB0;
    s16 unkB2;
    s16 unkB4;
    s16 unkB6;
} Unk8003D580;

void func_8003D580(void) {
    Unk8003D580 *p = (Unk8003D580 *)D_800B604C->vals;

    p->unk20 = 0;
    p->unk22 = func_80074910(0x1000) & 0xC00;
    p->unk24 = 0;
    p->unk6C = 20;
    p->unkB2 = 0;
    p->unkB6 = 0;
    if ((s16)func_80074910(0x24) <= 0) {
        p->unkB0 = func_80074910(10) + 1;
    } else {
        p->unkB0 = 0;
    }
    p->unk74 = 0;
    func_80048B74(p->anim);
    func_80048C14(p->anim, 4, 0, 0x54, 4);
    func_80048C14(p->anim, (s16)func_80074910(2) + 1, 0, 0x54, 4);
    func_8003D55C((Unk8003D55C *)p);
    p->unkB4 = func_80028BF0(&p->pos);
    D_800B604C->func = func_8003D180;
}

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Unk8003D688_Pos;

typedef struct {
    u8 pad0[0x10];
    Unk8003D688_Pos pos;
    u8 pad1C[0x54];
    void *unk70;
    u8 pad74[0x44];
    s16 unkB8;
    u8 padBA[6];
    Unk8003D688_Pos unkC0;
} Unk8003D688_Obj;

typedef struct {
    u8 pad0[8];
    u16 unk8;
} Unk8003D688_Cell;

typedef struct {
    u8 pad0[4];
    u8 unk4;
} Unk8003D688_Src;

extern u16 D_800B851A[];
extern u16 D_800B851C;
extern u16 D_800B8526;
extern s32 D_800B5F0C;
extern Unk8003D688_Cell *D_800B5D7C;
void func_8003D580(void);

void func_8003D688(s32 x, s32 z, Unk8003D688_Src *src) {
    struct Task *t;
    Unk8003D688_Obj *o;
    s16 gx;
    s16 gz;
    s32 f;

    f = (u16)D_800B5F0C & 0x1FF;
    gx = ((x - D_800B851A[0]) << 9) + f;
    gz = ((z - D_800B851C) << 9) + f;
    if ((D_800B5D7C[(gx >> 8) + (D_800B851A[0] << 1) + D_800B8526 * ((gz >> 8) + (D_800B851C << 1))].unk8 & 0xF000) == 0x1000) {
        t = (struct Task *)func_800724C4(func_8003D580, 0x31, 0xD0);
        if (t != NULL) {
            o = (Unk8003D688_Obj *)t->vals;
            o->unk70 = src;
            o->pos.x = gx;
            o->pos.z = gz;
            o->pos.y = (s16)func_80028BF0(&o->pos) + 0x80;
            o->unkC0.x = o->pos.x;
            o->unkC0.y = o->pos.y;
            o->unkC0.z = o->pos.z;
            src->unk4 = 0;
            o->unkB8 = -1;
            func_8003D55C((Unk8003D55C *)o);
        }
    }
}

void func_8003D7E4(void) {
    Unk8003D7E4 *p = (Unk8003D7E4 *)D_800B604C->vals;

    p->pos.vx += p->unk60;
    p->pos.vz += p->unk64;
    p->unk60 = func_8002881C(p->unk60, 0, 8);
    p->unk64 = func_8002881C(p->unk64, 0, 8);
    p->pos.vy = (s16)func_80028BF0(&p->pos);
    func_8003E35C((Unk8003CFE0_Obj *)p);
    if ((s16)func_80048E70(&p->pos, &p->rot, 0x1000, 0x280, p->unk78) < 4) {
        if (p->unk74++ >= 0x1F) {
            func_8004DCC4(p->unk70);
            func_8004DC84(p->unkB8, p->unkBA);
            D_800B62A4--;
            func_800728A4();
            return;
        }
    } else {
        p->unk74 = 0;
    }
    if (func_80028A48(&D_800B659C->pos, &p->pos) < 0xC8) {
        D_800B659C->unk176 = 0x1400;
        D_800B659C->unk174 = 0x1400;
    }
    func_80048D54(p->unk78);
    p->unk6C += D_800B56A2;
    if (p->unk6C >= 0x1F) {
        func_80048C14(p->unk78, (s16)func_80074910(2) + 9, 0, 0x54, 0x10);
        p->unk8C = 0;
        p->unk6C = 0x14;
        D_800B604C->func = func_8003CD1C;
    }
    if ((s16)func_8003C838(p)) {
        D_800B604C->func = func_8003D9F8;
    }
    func_8003C5F0((void *)p);
}

void func_8003D7E4(void);

void func_8003D9F8(void) {
    Unk8003D7E4 *p = (Unk8003D7E4 *)D_800B604C->vals;
    s32 y;

    p->pos.vx += p->unk60 * D_800B56A2;
    p->pos.vz += p->unk64 * D_800B56A2;
    p->pos.vy += p->unk62 * D_800B56A2;
    if (func_80028A48(&D_801981F4, &p->pos) > 0x2000) {
        func_8004DCC4(p->unk70);
        func_8004DC84(p->unkB8, p->unkBA);
        D_800B62A4--;
        func_800728A4();
        return;
    }
    y = (u16)p->pos.vy;
    func_8003E35C(p);
    p->pos.vy = (s16)y;
    if (p->unk62 >= -0xC7) {
        p->unk62 -= D_800B56A2 * 2;
    }
    if (p->unk6C-- < 0 && p->pos.vy - (s16)y < 100 && (s16)func_8003C5C0((Unk8003C5C0 *)p)) {
        D_800B604C->func = func_8003DC64;
        func_8003DC64();
        return;
    }
    y = func_80028BF0(&p->pos);
    func_80048E70(&p->pos, &p->rot, 0x1000, 0x280, p->unk78);
    if (p->pos.vy < (s16)y) {
        if ((s16)y - p->unkB4 > 0x40) {
            p->pos.vx -= p->unk60 * 2;
            p->pos.vz -= p->unk64 * 2;
        }
        p->unk60 = 0;
        p->unk62 = 0;
        p->unk64 = 0;
        p->pos.vy = (s16)func_80028BF0(&p->pos);
        p->unk6C = 0;
        p->unk74 = 0;
        D_800B604C->func = func_8003D7E4;
    }
    func_80048D54(p->unk78);
}

void func_8003F464(VECTOR *pos);
void func_8003C648(void);

void func_8003DC64(void) {
    Unk8003D7E4 *p = (Unk8003D7E4 *)D_800B604C->vals;
    s32 dx;
    s32 dz;
    s32 d;
    s16 k;
    s32 a;

    func_800686A0((s16)func_80074910(3), &p->pos, (s16)func_80074910(8) + 4);
    func_800686A0(5, &p->pos, 0x20);
    func_8006DE04(-1000);
    func_8003C648();
    a = ((s16)(func_80028648(&p->pos, &D_800B659C->pos) - D_800B659C->unk22) << 20) >> 20;
    if ((s16)(a < 0 ? -a : a) < 0x200) {
        if (D_800B659C->unk196 != 0) {
            k = func_80071B7C(0, 0xF, D_800B6614->unk1788);
            if (k != 0) {
                func_8006CE0C(D_801F80B0[3], k);
            }
        } else {
            func_8006D474();
        }
    }
    if (p->unkB6 != 0) {
        func_8003F464(&p->pos);
        p->unkB6 = 0;
    }
    if (p->unkA3 == 5) {
        p->unkA3 = 0;
    }
    p->unk6C = 4;
    func_80048C14(p->unk78, (s16)func_80074910(3) + 6, 0, 0x54, 2);
    p->unk8C = 1;
    dx = p->pos.vx - D_800B659C->pos.vx;
    dz = p->pos.vz - D_800B659C->pos.vz;
    d = SquareRoot0(dx * dx + dz * dz);
    dx = dx * (s16)func_80074910(20) / d;
    dz = dz * (s16)func_80074910(20) / d;
    p->unk60 = (((D_800B659C->unkA4 >> 5) * 375) >> 8) + dx;
    p->unk64 = (((D_800B659C->unkA8 >> 5) * 375) >> 8) + dz;
    p->unk62 = func_80074910(0x20) + 8;
    D_800B659C->unk176 = 0x1400;
    D_800B659C->unk174 = 0xA00;
    D_800B659C->unkA4 = (D_800B659C->unkA4 * 225) >> 8;
    D_800B659C->unkA8 = (D_800B659C->unkA8 * 225) >> 8;
    func_80055868();
    p->unkB2 = -1;
    D_800B604C->func = func_8003D9F8;
    func_8003D9F8();
}

void func_8003DFE0(void) {
    Unk8003D7E4 *p = (Unk8003D7E4 *)D_800B604C->vals;
    SVECTOR step = {0, 0, -0x18, 0};

    if ((func_80056B14(&p->pos) >> 12) == 0xE) {
        if (p->unkB0 != 0) {
            D_800B604C->func = func_8003D180;
            p->unk52 = p->rot.vy + 0x400 + (s16)func_80074910(2) * 0x800;
            p->unkB0 = 0;
            func_80048C14(p->unk78, (s16)func_80074910(2) + 1, 0, 0x54, 4);
        }
    } else {
        p->unkB0 = -1;
    }
    p->pos.vy = (s16)func_80028BF0(&p->pos);
    p->rot.vy = func_80028868(p->rot.vy, p->unk52, 0xA0);
    func_80048D54(p->unk78);
    func_80028310(&p->rot, &step, &p->pos, &p->pos);
    func_8003E35C(p);
    if ((s16)func_80048E70(&p->pos, &p->rot, 0x1000, 0x280, p->unk78) < 4) {
        if (p->unk74++ >= 0x1F) {
            func_8004DCC4(p->unk70);
            func_8004DC84(p->unkB8, p->unkBA);
            D_800B62A4--;
            func_800728A4();
            return;
        }
    } else {
        p->unk74 = 0;
        D_800B604C->unk2C = 0;
    }
    if ((s16)func_8003C5C0((Unk8003C5C0 *)p)) {
        D_800B6664++;
        D_800B604C->func = func_8003DC64;
        func_8003DC64();
        return;
    }
    if ((s16)func_8003E25C(p)) {
        D_800B604C->func = func_8003E624;
    }
    if ((s16)func_8003C838(p)) {
        D_800B604C->func = func_8003D9F8;
    }
}

typedef struct {
    u8 pad0[0x10];
    VECTOR unk10;
    u8 pad20[2];
    u16 unk22;
    u8 pad24[0x2E];
    u16 unk52;
    u8 pad54[0x68];
    s16 unkBC;
} Unk8003E25C;

s32 func_8003E25C(Unk8003E25C *p) {
    s32 a;
    s32 r;

    if (!(D_80097304[2] & D_800B6224[0]) && !(D_80097304[0] & D_800B6224[0])) {
        return 0;
    }
    if ((s16)func_80074910(5) != 0) {
        return 0;
    }
    if (func_80028A48(&p->unk10, &D_800B659C->pos) < 0x17D1) {
        a = func_80028648(&p->unk10, &D_800B659C->pos);
        r = D_800B659C->unk22;
        if (((a - r) << 20) < 0) {
            p->unk52 = r + 0x600;
        } else {
            p->unk52 = r - 0x600;
        }
        p->unkBC = ((p->unk22 - p->unk52) << 20) >> 20;
        return -1;
    }
    return 0;
}

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
    u8 pad20[0xA0];
    VECTOR prev;
} Unk8003E35C;

s32 func_8003E35C(Unk8003CFE0_Obj *o) {
    Unk8003E35C *p = (Unk8003E35C *)o;
    s16 h, h2, d;

    h = func_80028BF0(&p->pos);
    h2 = func_80028BF0(&p->prev);
    d = h - h2;
    if (h > 3000 || d > 0x80) {
        p->pos.vx = p->prev.vx;
        p->pos.vy = p->prev.vy;
        p->pos.vz = p->prev.vz;
        p->pos.vy = h2;
        return -1;
    }
    p->pos.vy = h;
    p->prev.vx = p->pos.vx;
    p->prev.vy = p->pos.vy;
    p->prev.vz = p->pos.vz;
    return 0;
}

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
    SVECTOR rot;
    u8 pad28[0x2A];
    s16 unk52;
    u8 pad54[0x1C];
    s32 unk70;
    s16 unk74;
    u8 pad76[2];
    u8 unk78[0x40];
    s16 unkB8;
    s16 unkBA;
    s16 unkBC;
} Unk8003E40C;

extern SVECTOR D_800B57F8;

void func_8003E40C(void) {
    Unk8003E40C *o = (Unk8003E40C *)D_800B604C->vals;
    SVECTOR step = {0, 0, -0x3C, 0};
    SVECTOR probe = D_800B57F8;

    o->rot.vy = func_80028868(o->rot.vy, o->unk52, 0x200);
    func_80048D54(o->unk78);
    func_80028310(&o->rot, &probe, &o->pos, &D_801F76D0);
    if ((s16)func_8003E35C((Unk8003CFE0_Obj *)o)) {
        if (o->unkBC > 0) {
            o->unk52 -= 0x200;
        } else {
            o->unk52 += 0x200;
        }
    } else {
        func_80028310(&o->rot, &step, &o->pos, &o->pos);
        func_8003E25C(o);
    }
    if ((s16)func_80048E70(&o->pos, &o->rot, 0x1000, 0x280, o->unk78) < 4) {
        if (o->unk74++ >= 0x1F) {
            func_8004DCC4(o->unk70);
            func_8004DC84(o->unkB8, o->unkBA);
            D_800B62A4--;
            func_800728A4();
            return;
        }
    } else {
        o->unk74 = 0;
        D_800B604C->unk2C = 0;
    }
    if ((s16)func_8003C5C0((Unk8003C5C0 *)o)) {
        D_800B6664++;
        D_800B604C->func = func_8003DC64;
        func_8003DC64();
    }
}

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B57F8);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5800);

void func_8003E40C(void);

void func_8003E624(void) {
    func_80048C14((u8 *)D_800B604C->vals + 0x78, 0, 0, 0x78, 4);
    D_800B604C->func = func_8003E40C;
    func_8003E40C();
}

extern CVECTOR D_800B5800;

void func_8003CFE0(void);
void func_8003DFE0(void);

void func_8003E67C() {
    Unk8003D7E4 *p = (Unk8003D7E4 *)D_800B604C->vals;
    CVECTOR col = D_800B5800;
    s16 d;

    p->unk52 = -1;
    for (d = 0x100; d < 0x800; d += 0x100) {
        D_801F76D0.vx = p->pos.vx + d;
        D_801F76D0.vz = p->pos.vz;
        if (D_80091E0C[func_80056B14(&D_801F76D0) >> 12]) {
            p->unk52 = 0x400;
            break;
        }
        D_801F76D0.vx = p->pos.vx - d;
        D_801F76D0.vz = p->pos.vz;
        if (D_80091E0C[func_80056B14(&D_801F76D0) >> 12]) {
            p->unk52 = 0xC00;
            break;
        }
        D_801F76D0.vx = p->pos.vx;
        D_801F76D0.vz = p->pos.vz - d;
        if (D_80091E0C[func_80056B14(&D_801F76D0) >> 12]) {
            p->unk52 = 0;
            break;
        }
        D_801F76D0.vx = p->pos.vx;
        D_801F76D0.vz = p->pos.vz + d;
        if (D_80091E0C[func_80056B14(&D_801F76D0) >> 12]) {
            p->unk52 = 0x800;
            break;
        }
    }
    if (p->unk52 == -1) {
        return;
    }
    func_80048C14(p->unk78, 0, 0, 0x54, 4);
    p->unkB0 = 0;
    if (func_80028A48(&D_800B659C->pos, &p->pos) < 0x400 && func_80028CEC(((s16)(func_80028648(&p->pos, &D_800B659C->pos) - p->unk52) << 20) >> 20) < 0x2BC) {
        p->unk52 = (p->rot.vy + 0x800) & 0xFFF;
        func_80048C14(p->unk78, (s16)func_80074910(2) + 1, 0, 0x54, 4);
        D_800B604C->func = func_8003CFE0;
        return;
    }
    D_800B604C->func = func_8003DFE0;
}

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
    SVECTOR rot;
    u8 pad28[0x4C];
    s16 unk74;
    u8 pad76[2];
    u8 unk78[4];
} Unk8003E92C_Obj;

void func_8003E92C(void) {
    Unk8003E92C_Obj *o = (Unk8003E92C_Obj *)D_800B604C->vals;
    s32 d = func_80028A48((VECTOR *)((u8 *)D_800B659C + 0x10), &o->pos);
    CVECTOR c = D_800B5800;

    if ((s16)func_8003C5C0((Unk8003C5C0 *)o)) {
        D_800B604C->func = func_8003DC64;
        func_8003DC64();
        return;
    }
    if (d < 0x400) {
        D_800B604C->func = func_8003E67C;
    }
    func_80048D54(o->unk78);
    if ((s16)func_80048E70(&o->pos, &o->rot, 0x1000, 0x280, o->unk78) < 4) {
        if (o->unk74++ > 20) {
            func_800728A4();
            return;
        }
    } else {
        o->unk74 = 0;
    }
    if ((s16)func_8003E25C((Unk8003E25C *)o)) {
        D_800B604C->func = func_8003E624;
    }
    if ((s16)func_8003C838(o)) {
        D_800B604C->func = func_8003D9F8;
    }
}

typedef struct {
    s16 v[4];
} Unk800B5804;

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
    SVECTOR rot;
    u8 pad28[0x48];
    s32 unk70;
    s16 unk74;
    u8 pad76[2];
    u8 unk78[0x1E];
    s16 unk96;
    u8 pad98[0x1E];
    s16 unkB6;
    s16 unkB8;
    u8 padBA[6];
    s32 unkC0[3];
} Unk8003EAA4_Obj;

extern Unk800B5804 D_800B5804;

void func_8003E92C(void);

void func_8003EAA4(VECTOR *src) {
    Unk800B5804 v = D_800B5804;
    struct Task *t;
    Unk8003EAA4_Obj *o;

    t = (struct Task *)func_800724C4(func_8003E92C, 0x31, 0xD0);
    if (t == NULL) {
        return;
    }
    o = (Unk8003EAA4_Obj *)t->vals;
    o->unkB8 = -1;
    o->unk70 = 0;
    o->pos.vx = src->vx;
    o->pos.vz = src->vz;
    o->pos.vy = (s16)func_80028BF0(&o->pos);
    o->rot.vx = 0;
    o->rot.vz = 0;
    o->rot.vy = 0x800;
    o->unkB6 = 0;
    o->unkC0[0] = o->pos.vx;
    o->unkC0[1] = o->pos.vy;
    o->unkC0[2] = o->pos.vz;
    func_80028310(&o->rot, (SVECTOR *)&v, &o->pos, &o->pos);
    o->unk74 = 0;
    func_80048B74(o->unk78);
    func_8004896C(o->unk78);
    o->unk96 = D_800928CC[(s16)func_80074910(16)].unk0 * 40;
    func_80048C14(o->unk78, 15, 0, 0x54, 4);
}

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5804);

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
    SVECTOR rot;
    u8 pad28[0x48];
    s32 unk70;
    s16 unk74;
    u8 pad76[2];
    u8 unk78[0x40];
    s16 unkB8;
    s16 unkBA;
} Unk8003EC04;

void func_8003EC04(void) {
    Unk8003EC04 *o = (Unk8003EC04 *)D_800B604C->vals;
    s32 dist;
    CVECTOR col;

    dist = func_80028A48(&D_800B659C->pos, &o->pos);
    col = D_800B5800;
    if ((s16)func_8003C5C0((Unk8003C5C0 *)o)) {
        D_800B6664++;
        D_800B604C->func = func_8003DC64;
        func_8003DC64();
        return;
    }
    if (func_80048D54(o->unk78)) {
        if (dist < 0x200) {
            func_80048C14(o->unk78, 5, 0, 0x54, 4);
        } else {
            func_80048C14(o->unk78, (s16)func_80074910(2) + 3, 0, 0x54, 4);
        }
    }
    if ((s16)func_80048E70(&o->pos, &o->rot, 0x1000, 0x280, o->unk78) < 4) {
        if (o->unk74++ >= 5) {
            func_8004DCC4(o->unk70);
            func_8004DC84(o->unkB8, o->unkBA);
            func_800728A4();
            return;
        }
    } else {
        o->unk74 = 0;
    }
    if ((s16)func_8003E25C(o)) {
        D_800B604C->func = func_8003E624;
    }
    if ((s16)func_8003C838(o)) {
        D_800B604C->func = func_8003D9F8;
    }
}

void func_8003EEE4(s16 a, s16 b, u8 *c, s16 d, s16 e);

void func_8003EDDC(s16 a, s16 b, s16 c, s16 d, s16 e) {
    func_8003EEE4(a, b, 0, d, e);
    func_8005DB00(a, b, 0, (d << 8) | 0x11, e);
}

void func_8003EE60(s16 a, s16 b, s16 c, s16 d, s16 e) {
    func_8003EEE4(a, b, 0, d, e);
    func_8005DB00(a, b, 0, (d << 8) | 0x12, e);
}

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
    SVECTOR rot;
    u8 pad28[0x48];
    u8 *owner;
    s16 unk74;
    u8 pad76[2];
    u8 unk78[0x3E];
    s16 unkB6;
    s16 unkB8;
    s16 unkBA;
    u8 padBC[4];
    VECTOR home;
} Unk8003EEE4;

void func_8003EEE4(s16 a, s16 b, u8 *c, s16 d, s16 e) {
    SVECTOR off = D_800B57F8;
    struct Task *t = (struct Task *)func_800724C4(func_8003EC04, 0x31, 0xD0);
    Unk8003EEE4 *p;

    if (t != NULL) {
        p = (Unk8003EEE4 *)t->vals;
        p->owner = c;
        p->unkB8 = e;
        if (e != -1) {
            p->unkBA = D_800B615C[e].unk4;
            D_800B615C[e].unk4 = -1;
        }
        p->pos.vx = (a << 9) + 0x100;
        p->pos.vz = (b << 9) + 0x100;
        p->pos.vy = (s16)func_80028BF0(&p->pos);
        p->rot.vx = 0;
        p->rot.vz = 0;
        p->rot.vy = (d << 16) >> 7;
        p->unkB6 = 0;
        p->home.vx = p->pos.vx;
        p->home.vy = p->pos.vy;
        p->home.vz = p->pos.vz;
        PushMatrix();
        func_80028310(&p->rot, &off, &p->pos, &p->pos);
        PopMatrix();
        p->unk74 = 0;
        if (c != NULL) {
            c[4] = 0;
        }
        func_80048B74(p->unk78);
        func_80048830(p->unk78, 3);
        *(s16 *)&p->unk78[0x1E] = D_800928CC[(a + b) % 16].unk0 * 40;
        func_80048C14(p->unk78, (s16)func_80074910(2) + 1, 0, 0x54, 4);
    }
}

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
    SVECTOR rot;
    u8 pad28[0x48];
    s32 unk70;
    s16 unk74;
    s16 pad76;
    u8 obj[0x40];
    s16 unkB8;
    s16 unkBA;
} Unk8003F0FC;

void func_8003F0FC(void) {
    Unk8003F0FC *p = (Unk8003F0FC *)D_800B604C->vals;

    func_80048D54(p->obj);
    if (func_80048E70(&p->pos, &p->rot, 0x1000, 0x280, p->obj) < 4) {
        if (++p->unk74 > 10) {
            func_8004DCC4(p->unk70);
            func_8004DC84(p->unkB8, p->unkBA);
            func_800728A4();
            return;
        }
    } else {
        p->unk74 = 0;
    }
    if ((s16)func_8003C5C0((Unk8003C5C0 *)p)) {
        D_800B6664++;
        D_800B604C->func = func_8003DC64;
        func_8003DC64();
        return;
    }
    if ((s16)func_8003E25C((Unk8003E25C *)p)) {
        D_800B604C->func = func_8003E624;
    }
    if (func_8003C838(p)) {
        D_800B604C->func = func_8003D9F8;
    }
}

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
    SVECTOR rot;
    u8 pad28[0x48];
    u8 *owner;
    s16 unk74;
    u8 pad76[2];
    u8 unk78[0x3E];
    s16 unkB6;
    s16 unkB8;
    u8 padBA[6];
    VECTOR home;
} Unk8003F254;

extern u8 D_80092400[];

void func_8003F0FC(void);

void func_8003F254(s16 x, s16 z, u8 *owner, s16 kind) {
    struct Task *t;
    Unk8003F254 *p;
    s32 type = kind & 0xFF;

    if (type >= 5) {
        D_800B604C->func = func_8006B44C;
        return;
    }
    if (type == 2) {
        func_8003EEE4(x, z, owner, kind, -1);
        return;
    }
    t = (struct Task *)func_800724C4(func_8003F0FC, 0x31, 0xD0);
    if (t == NULL) {
        return;
    }
    p = (Unk8003F254 *)t->vals;
    p->owner = owner;
    p->unkB8 = -1;
    p->pos.vx = (x << 9) + 0x100;
    p->pos.vz = (z << 9) + 0x100;
    p->pos.vy = (s16)func_80028BF0(&p->pos);
    p->unkB6 = 0;
    p->rot.vx = 0;
    p->rot.vz = 0;
    p->rot.vy = (kind >> 8) << 9;
    p->unk74 = 0;
    p->home.vx = p->pos.vx;
    p->home.vy = p->pos.vy;
    p->home.vz = p->pos.vz;
    if (owner != NULL) {
        owner[4] = 0;
    }
    func_80048B74(p->unk78);
    func_80048C14(p->unk78, D_80092400[type], 0, 0x54, 4);
    func_8004896C(p->unk78);
    if (D_80092400[type] == 16 && (s16)func_80074910(2)) {
        t->func = func_8003E624;
    }
}

s32 func_80043704(void *obj);

void func_8003F428(void) {
    if (func_80043704(D_800B604C->vals) == 0) {
        func_800728A4();
    }
}

typedef struct {
    u8 pad0[0x50];
    s16 unk50;
    s16 pad52;
    s16 unk54;
    u8 pad56[0xA];
    s32 unk60;
    s32 unk64;
    s32 unk68;
    u8 pad6C[4];
    SVECTOR unk70[32];
    SVECTOR unk170[32];
} Unk8003F464;

void func_8003F428(void);
void func_80043DCC();

void func_8003F464(VECTOR *pos) {
    Unk8003BA6C_Task *t;
    Unk8003F464 *p;

    t = func_800724C4(func_8003F428, 0x31, 0x2B4);
    if (t != NULL) {
        p = (Unk8003F464 *)t->data;
        p->unk50 = (D_800B659C->unkA4 >> 5) * 625 >> 9;
        p->unk54 = (D_800B659C->unkA8 >> 5) * 625 >> 9;
        func_80043DCC(p, t);
        p->unk60 = pos->vx;
        p->unk64 = pos->vy;
        p->unk68 = pos->vz;
    }
}

typedef struct {
    u8 pad0[0x1A0];
    s32 unk1A0;
} Unk8003F540;

void func_8004DCC4(s32 arg);

void func_8003F540(void) {
    func_8004DCC4(((Unk8003F540 *)D_800B604C->vals)->unk1A0);
    func_800728A4();
}

extern s32 D_801CA298[];

void func_8003F57C(void) {
    s16 i = 3;

    do {
        D_801CA298[i] = 0;
    } while (i--);
}

s16 func_8003F5B0(void) {
    s16 n = 0;
    s16 i = 3;

    do {
        if (D_801CA298[i] != 0) {
            n++;
        }
    } while (i--);
    return n;
}

void func_8003F5F8(s32 v) {
    s16 i = 3;

    do {
        if (D_801CA298[i] == v) {
            D_801CA298[i] = 0;
            break;
        }
    } while (i--);
}

extern s16 D_800B6204[];

void func_8003F63C(s32 id, s16 val) {
    s16 i;

    i = 3;
    do {
        if (D_801CA298[i] == id) {
            return;
        }
    } while (i--);
    i = 3;
    do {
        if (D_801CA298[i] == 0) {
            D_801CA298[i] = id;
            D_800B6204[i] = val;
            return;
        }
    } while (i--);
}

typedef struct {
    s32 x, z;
} PathPoint;

s32 func_8003F6CC(PathPoint *p, s32 *dst, s16 n) {
    s32 sum = 0;
    s32 i;

    for (i = 0; i < n - 1; i++) {
        dst[i] = sum;
        sum += SquareRoot0((p->x - p[1].x) * (p->x - p[1].x) + (p->z - p[1].z) * (p->z - p[1].z));
        p++;
    }
    dst[i] = sum;
    return sum;
}

s32 func_80028258(s32 base, s32 size);

void func_8003F7B4(void) {
    D_800B6464 = (s32 *)func_8002826C((s32)D_800B6464);
    D_800B5D3C = func_80071BB0(D_800B5E4C, 9);
    D_800B6544 = 0;
    D_800B62EC = D_800B6464;
    D_800B5D04 = func_80071BC8(D_800B5E4C, 9);
    D_800B6234 = D_800B6464;
    D_800B6464 = (s32 *)func_80028258((s32)D_800B6464, D_800B5D04);
    D_800B604C->saved = D_800B604C->func;
    D_800B604C->func = func_8004FF54;
}

extern s16 D_800B609C;

s32 func_8003F6CC(PathPoint *p, s32 *dst, s16 n);

void func_8003F868(void) {
    s32 cnt;
    s16 i;
    s16 k;

    D_800B609C = 0;
    i = ((s16 *)D_800B6234)[0] / 4;
    if (i == 0) {
        return;
    }
    i--;
    do {
        k = i << 2;
        D_800B8540[i] = (Unk800B8540 *)((s16 *)D_800B6234 + ((s16 *)D_800B6234)[k]);
        cnt = ((u16 *)D_800B6234)[k + 1];
        D_800BA628[i] = cnt;
        if ((u32)(cnt - 1) >= 0x200) {
            D_800B609C = -1;
            return;
        }
        D_801F7540[i] = D_800B6464;
        D_8018C990[i] = func_8003F6CC((PathPoint *)D_800B8540[i], D_800B6464, D_800BA628[i]);
        D_800B6464 = (s32 *)func_80028258((s32)D_800B6464, D_800BA628[i] * 8);
    } while (i--);
}

void func_8003F9A0(Unk80040450 *p) {
    Unk800B8540 *e = D_800B8540[p->unk15A];

    p->unk15C = 1;
    p->unk50 = e->x << 5;
    p->unk58 = e->z << 5;
    p->unk10.vx = p->unk50 >> 5;
    p->unk10.vz = p->unk58 >> 5;
    p->unk54 = (s16)func_80028BF0(&p->unk10) << 5;
    p->unk10.vy = p->unk54 >> 5;
    D_801F76D0.vx = e->targetX;
    D_801F76D0.vz = e->targetZ;
    p->unk22 = func_80028648(&D_801F76D0, &p->unk10);
    p->unk15E = 0;
    p->unk16A = 0;
    p->unk16E = 0;
    p->unk19E = 0;
    p->unk1A4 = 0;
    p->unk1A6 = 0;
    p->unk1A8 = 0;
}

typedef struct {
    s32 x;
    s32 z;
} Unk8003FA90;

s16 func_8003FA90(Unk80040450 *p) {
    Unk8003FA90 *tbl = (Unk8003FA90 *)D_800B8540[p->unk15A];
    s32 a;
    s32 d;
    s16 r;

    p->unk14E = 0;
    D_801F76D0.vx = tbl[p->unk15C].x;
    D_801F76D0.vz = tbl[p->unk15C].z;
    a = func_80028648(&D_801F76D0, &p->unk10);
    d = ((a - (u16)p->unk22 - p->unk114 * 2) << 20) >> 20;
    r = func_80028CEC(d);
    if (D_800B5D0C != 5) {
        p->unk22 = func_80028868(p->unk22, (s16)a, 0x40);
    } else if (r < 0x20) {
        p->unk114 = func_8002881C(p->unk114, 0, 0x20);
    } else if (d < 0) {
        p->unk114 = func_8002881C(p->unk114, -0x80, 0x10);
    } else {
        p->unk114 = func_8002881C(p->unk114, 0x80, 0x10);
    }
    return r;
}

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
    u8 pad20[0x144];
    void (*unk164)(void);
    u8 pad168[0x34];
    s16 unk19C;
    u8 pad19E[0x28];
    s16 unk1C6;
} Unk8003FBDC;

s32 func_80040450();

void func_8003FBDC(void) {
    Unk8003FBDC *p = (Unk8003FBDC *)D_800B604C->vals;

    func_800597F8();
    if (func_80028A48(&p->pos, &D_800B659C->pos) < 4000) {
        p->unk19C = func_80071B7C(4, 9, D_800B640C << 8);
        p->unk1C6 = 1;
        p->unk164 = func_80040450;
    }
}

// NON_MATCHING: register choice, 8 instructions
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_8003FC58);
#else
typedef struct {
    u8 pad0[8];
    s16 type;
    u8 padA[6];
    VECTOR pos;
    s16 unk20;
    s16 unk22;
    u8 pad24[0x2C];
    VECTOR unk50;
    s16 speed;
    u8 pad62[0x42];
    s16 unkA4;
    s16 padA6;
    s16 unkA8;
    u8 padAA[0xA2];
    s16 unk14C;
    u8 pad14E[0x4C];
    s16 unk19A;
    u8 pad19C[0x2A];
    s16 unk1C6;
    u8 pad1C8[0x18];
    s16 unk1E0;
} Unk8003FC58;

s32 func_8003FC58(s32 d, s16 a) {
    Unk8003FC58 *p = (Unk8003FC58 *)D_800B604C->vals;
    s32 dist;
    Unk80092480 *c = &D_80092480[D_800B659C->unk8];
    s16 ang;
    s16 turn;
    s32 v;
    s16 half;
    s32 r;

    turn = a;
    ang = abs(((func_80028648(&p->pos, &((Unk8003FC58 *)D_800B659C)->pos) - (u16)p->unk22) << 20) >> 20);
    if (p->unk1C6 == 6) {
        if (ang < 0x400) {
            v = p->speed + func_80071B7C(0x5F4, -0x400, func_80028A48(&p->pos, &((Unk8003FC58 *)D_800B659C)->pos));
            if (v < 0x5F4) {
                v = 0x5F4;
            }
            if (a > 0x200) {
                p->speed = 0x80;
            } else if (a > 0x100) {
                p->speed = 400;
            } else {
                p->speed = func_8002881C(p->speed, v, 0x80);
            }
        } else {
            v = p->speed + 0x7E8;
            if (a > 0x400) {
                v = 0x640;
            }
            p->speed = func_8002881C(p->speed, v, 0x80);
        }
        return 0;
    }
    if (p->unk1C6 == 10 && p->unk1E0 == 700) {
        if (((Unk8003FC58 *)D_800B659C)->unk14C > 8) {
            r = func_80028A48(&p->pos, &((Unk8003FC58 *)D_800B659C)->pos);
            v = ((Unk8003FC58 *)D_800B659C)->speed;
            if (r < 0x100) {
                p->speed = v;
                p->unkA4 = ((Unk8003FC58 *)D_800B659C)->unkA4;
                p->unkA8 = ((Unk8003FC58 *)D_800B659C)->unkA8;
                p->unk50.vx = func_8002881C(p->unk50.vx, ((Unk8003FC58 *)D_800B659C)->unk50.vx, 0x200);
                p->unk50.vz = func_8002881C(p->unk50.vz, ((Unk8003FC58 *)D_800B659C)->unk50.vz, 0x200);
            } else if (ang > 0x400) {
                func_8002881C(p->speed, v + 0x400, 0x200);
                p->speed = v + 0x100;
            } else {
                p->speed = func_8002881C(p->speed, 0x100, 0x100);
            }
        } else {
            v = func_80028A48(&p->pos, &((Unk8003FC58 *)D_800B659C)->pos);
            if (v > 24000) {
                p->speed = func_8002881C(p->speed, 8, 0x20);
            } else if (ang < 0x400) {
                v = p->speed + func_80071B7C(0x4C8, -0x400, v);
                if (v < 0x5F4) {
                    v = 0x5F4;
                }
                if (a > 0x200) {
                    p->speed = 0x80;
                } else if (a > 0x100) {
                    p->speed = 400;
                } else {
                    p->speed = func_8002881C(p->speed, v, 0x80);
                }
            } else {
                v = p->speed + 0x7E8;
                if (a > 0x400) {
                    v = 0x640;
                }
                p->speed = func_8002881C(p->speed, v, 0x80);
            }
        }
        return 0;
    }
    if (p->unk1C6 == 1) {
        if (ang > 0x400) {
            v = ((Unk8003FC58 *)D_800B659C)->speed + 0x400;
            if (turn > 0x200) {
                v = 0x80;
            }
            p->speed = v;
            if (ang > 0x5F4) {
                if (abs(((u16)((Unk8003FC58 *)D_800B659C)->unk22 - (u16)p->unk22) << 20 >> 20) < 0x400) {
                    p->unk19A = 0x400;
                }
            }
            return -1;
        }
        v = func_80028A48(&p->pos, &((Unk8003FC58 *)D_800B659C)->pos);
        half = *(s16 *)((u8 *)c + 0x36) * 0x800 >> 12;
        if (v > 0x4000) {
            p->speed = half;
        } else if (v > 0x1000) {
            if (ang < 0x400 && half < p->speed) {
                p->speed = half;
            }
        } else {
            if (p->unk19A != 0) {
                v = ((Unk8003FC58 *)D_800B659C)->speed - 0x100;
                v += abs(D_80094174[(D_800B5F64 * 4) & 0xFFF] * 0x200 >> 12);
            } else {
                v = ((Unk8003FC58 *)D_800B659C)->speed - 700;
                v += abs(D_80094174[(D_800B5F64 * 4) & 0xFFF] * 700 >> 12);
                if (v < half) {
                    v = half;
                }
            }
            if (v > *(s16 *)((u8 *)c + 0x36) + 0x100) {
                v = *(s16 *)((u8 *)c + 0x36) + 0x100;
            }
            if (dist < 0x1000 && turn > 0x200) {
                p->speed = func_8002881C(p->speed, 0x80, 0x40);
            } else if (turn > 0x200) {
                p->speed = 0x80;
            } else if (turn > 0x100) {
                p->speed = 400;
            } else {
                p->speed = func_8002881C(p->speed, v, 0x80);
            }
        }
    }
    r = 0;
    if (dist <= 0x400 || turn <= 0x400) {
        r = 1;
    }
    return r;
}
#endif

s32 func_800401A8(s16 a, s16 b) {
    return a < 0x200 && b > 0x400;
}

void func_800401D0(void) {
    s16 *d = (s16 *)D_800B604C->vals;

    d[0xA7] = D_80097302;
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s32 unk4;
} Unk800B6234;

typedef struct {
    u8 pad0[0x36];
    s16 unk36;
    u8 pad38[0x2C];
} Unk800401F0_Row;

typedef struct {
    u8 pad0[8];
    s16 unk8;
    u8 padA[6];
    VECTOR pos;
    u8 pad20[0x40];
    s16 unk60;
    u8 pad62[0xEC];
    u16 unk14E;
    u8 pad150[0xA];
    s16 unk15A;
    s16 unk15C;
    s16 unk15E;
    u8 pad160[4];
    void (*unk164)(void);
    s16 pad168;
    s16 unk16A;
    u8 pad16C[0x5A];
    s16 unk1C6;
    u8 pad1C8[4];
    s16 unk1CC;
} Unk800401F0;

void func_800401F0(void) {
    Unk800401F0 *p = (Unk800401F0 *)D_800B604C->vals;
    Unk800401F0_Row *row = (Unk800401F0_Row *)&D_80092480[p->unk8];
    u8 c0[4] = { 0xFF, 0xFF, 0xFF, 0 };
    u8 c1[4] = { 0x0, 0x0, 0xc8, 0x0 };
    s16 a = func_8003FA90(p);
    s32 d = func_80028A48(&p->pos, &D_801F76D0);

    if (p->unk15C == ((Unk800B6234 *)D_800B6234)[p->unk15A].unk2 - 1) {
        if (d < 0x80) {
            p->unk164 = func_800401D0;
            p->unk14E = 0;
            p->unk16A = -1;
        } else if (d < 4000) {
            if (d < 0x200) {
                p->unk14E = 0;
                p->unk16A = -1;
            }
            a = func_80071B7C(0, row->unk36, d);
            if (a < p->unk60) {
                p->unk60 = a;
            }
        } else {
            p->unk14E = 0;
            p->unk16A = -1;
        }
    } else if (p->unk1C6 == 10) {
        func_8003FC58(d, a);
        p->unk14E = 0;
    } else if ((s16)func_8003FC58(d, a) || p->unk60 < 0x400) {
        p->unk14E |= D_80097300;
    }
    if (d < 0x5E8) {
        p->unk15C++;
        p->unk15E = 0;
        p->unk1CC = 0;
        if (p->unk15C == ((Unk800B6234 *)D_800B6234)[p->unk15A].unk2) {
            p->unk15C--;
            p->unk16A = -1;
        }
    } else {
        if (++p->unk1CC > 300) {
            if (p->unk15C != 0) {
                p->unk15C--;
            }
            p->unk1CC = 0;
        }
    }
}

func_80040450(void) {
    Unk80040450 *p = (Unk80040450 *)D_800B604C->vals;
    s16 a = func_8003FA90(p);
    s32 d = func_80028A48(&p->unk10, &D_801F76D0);

    if ((s16)func_8003FC58(d, a)) {
        p->unk14E |= D_80097300;
    }
    if (d < 0x5E8) {
        p->unk15C++;
        p->unk15E = 0;
        p->unk1CC = 0;
        if (p->unk15C == ((Unk800B6234 *)D_800B6234)[p->unk15A].unk2) {
            p->unk15C = 2;
            p->unk16A = -1;
        }
    }
}

typedef struct {
    POLY_G4 bar;
    TILE back;
    DR_MODE mode0;
    DR_MODE mode1;
} Unk80040534;

extern CVECTOR D_800B5814;
extern CVECTOR D_800B5818;
extern char D_800B581C[];
extern char D_800B5824[];
extern char D_80086CAC[];
extern char D_80091B8C[];
extern char D_800918A4[];
extern char D_80091B98[];

void func_80040534(s16 value, s16 max, s32 unused, s16 kind) {
    CVECTOR bottom = D_800B5814;
    CVECTOR top = D_800B5818;
    s16 y = 0xD8;
    s16 w;
    DR_MODE *mode;
    Unk80040534 *p;

    if (D_800B6614->unk178A != 0) {
        y = 0xC8;
    }
    if (D_800B61A4->unk1A != 0) {
        func_800758C0(0xA0, y - 12, D_800B581C, 0x800, 0x200, (u8 *)&top, (u8 *)&bottom);
    } else if (D_800B61A4->unkE != 0) {
        if (kind == 1) {
            func_800758C0(0xA0, y - 12, D_800B5824, 0x600, 0x200, (u8 *)&top, (u8 *)&bottom);
        } else {
            func_800758C0(0xA0, y - 12, D_80086CAC, 0x800, 0x200, (u8 *)&top, (u8 *)&bottom);
        }
    } else {
        if (kind == 1) {
            func_800758C0(0xA0, y - 12, func_80077DC8(D_80091B8C), 0x600, 0x200, (u8 *)&top, (u8 *)&bottom);
        }
        if (kind == 2) {
            func_800758C0(0xA0, y - 12, func_80077DC8(D_800918A4), 0x600, 0x200, (u8 *)&top, (u8 *)&bottom);
        }
        if (kind == 10) {
            func_800758C0(0xA0, y - 12, func_80077DC8(D_80091B98), 0x600, 0x200, (u8 *)&top, (u8 *)&bottom);
        }
    }
    p = (Unk80040534 *)D_800B63AC;
    if ((u32)((u8 *)p - D_800B6334) > 0xD803) {
        return;
    }
    w = value * 160 / max;
    p->bar.x2 = p->bar.x0 = 0x50;
    p->bar.x3 = p->bar.x1 = p->bar.x0 + w;
    p->bar.y1 = p->bar.y0 = y;
    p->bar.y2 = p->bar.y3 = y + 12;
    p->bar.r0 = 0xFF;
    p->bar.g0 = 0x40;
    p->bar.b0 = 0x40;
    p->bar.r1 = 0xFF;
    p->bar.g1 = 0x40;
    p->bar.b1 = 0x40;
    p->bar.r2 = 0x80;
    p->bar.g2 = 0;
    p->bar.b2 = 0;
    p->bar.r3 = 0x80;
    p->bar.g3 = 0;
    p->bar.b3 = 0;
    SetPolyG4(&p->bar);
    SetSemiTrans(&p->bar, 1);
    AddPrim(D_800B62CC + 1, &p->bar);
    p->back.x0 = 0x4E;
    p->back.y0 = y - 2;
    p->back.w = 0xA4;
    p->back.h = 0x10;
    p->back.r0 = 0;
    p->back.g0 = 0;
    p->back.b0 = 0;
    SetTile(&p->back);
    SetSemiTrans(&p->back, 1);
    AddPrim(D_800B62CC + 2, &p->back);
    SetDrawMode(&p->mode0, 1, 1, D_8018CDD4[0].tpage0, NULL);
    AddPrim(D_800B62CC + 2, &p->mode0);
    mode = &p->mode1;
    SetDrawMode(mode, 1, 1, D_8018CDD4[0].tpage0, NULL);
    AddPrim(D_800B62CC + 1, mode++);
    D_800B63AC = (void *)mode;
}

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5814);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5818);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B581C);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5824);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B582C);

void func_8004090C(Unk80040450 *p) {
    p->unk19E += p->unk1A4;
    if (p->unk19E > 0) {
        p->unk1A4 -= 10;
    } else {
        p->unk1A4 += 10;
    }
    p->unk19E = func_8002881C(p->unk19E, 0, 16);
    p->unk1A6 += p->unk1A8;
    if (p->unk1A6 > 0) {
        p->unk1A8 -= 8;
    } else {
        p->unk1A8 += 8;
    }
    p->unk1A6 = func_8002881C(p->unk1A6, 0, 10);
    if (p->unk1A6 > 300) {
        p->unk1A6 = 300;
    }
    if (p->unk1A6 < -300) {
        p->unk1A6 = -300;
    }
}

void func_800409F8(void) {
    s16 *d = (s16 *)D_800B604C->vals;

    d[0xEE] += D_800B56A2;
    if (d[0xEE] >= 0xB5) {
        if (D_800B66DC == 10) {
            D_800B5D0C = 0xB;
        } else {
            D_800B61AC = 0x32;
            D_800B5F4C = 10;
            D_801F80B0[0]->func = func_80023310;
        }
    }
}

typedef struct {
    u8 pad0[8];
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    VECTOR pos;
    SVECTOR unk20;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    u8 pad34[0x1C];
    VECTOR unk50;
    u8 pad60[0x44];
    SVECTOR unkA4;
    SVECTOR unkAC;
    u8 padB4[0x40];
    s32 unkF4;
    s32 unkF8;
    s32 unkFC;
    s32 unk100;
    u8 pad104[0x14];
    s16 unk118;
    u8 pad11A[0x32];
    s16 unk14C;
    s16 unk14E;
    s16 unk150;
    s16 unk152;
    u8 pad154[6];
    s16 unk15A;
    s16 unk15C;
    u8 pad15E[6];
    void (*unk164)();
    s16 unk168;
    s16 unk16A;
    u8 pad16C[0x2C];
    s16 unk198;
    s16 unk19A;
    s16 unk19C;
    s16 unk19E;
    s32 unk1A0;
    s16 unk1A4;
    s16 unk1A6;
    s16 unk1A8;
    u8 pad1AA[0x1A];
    s16 unk1C4;
    s16 unk1C6;
    s16 unk1C8;
    s16 unk1CA;
    u8 pad1CC[0x10];
    s16 unk1DC;
    s16 unk1DE;
    s16 unk1E0;
    u8 pad1E2[0x1A];
    s16 unk1FC;
} Unk80040A8C;

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
    u8 pad20[4];
    s32 unk24;
} Unk80040A8C_T;

typedef struct {
    s16 unk0;
    s16 unk2;
    u8 unk4;
    s8 unk5;
    s16 unk6;
} Unk80040A8C_Ent;

extern VECTOR D_801CA284;
extern s32 D_801FAB28[];
extern Unk80021854_Prim *D_801FABCC;
extern s16 D_800B6184;
extern s16 D_800B64EC;
extern s16 D_800B5CE8;
extern s16 D_800B649C;
extern s16 D_800B640C;
extern u8 D_800B56F0[];
extern char D_800B5650[];
void func_80059F74(s16 a, s16 b, VECTOR *pos);
void func_800606D8(VECTOR *pos);
void func_80027E5C(SVECTOR *v);
void func_800451B4(s32 x, s32 z, s32 c, s16 d);
void func_8003F5F8();
void func_80050730(void);
void func_8006BCF8(struct Task *parent, s32 arg1);
void func_80058F44(s32 x, s32 z, s32 arg2, s16 model);
void func_80067210(void);
s32 func_80059744(VECTOR *pos, s16 id);

extern SVECTOR D_800B582C;

void func_80040A8C(void) {
    SVECTOR a = D_800B582C;
    Unk80040A8C *p = (Unk80040A8C *)D_800B604C->vals;
    Unk80040A8C_T *t = (Unk80040A8C_T *)D_801F80B0[3]->vals;
    SVECTOR rot;
    VECTOR out;
    SVECTOR b = { 0, 64, 0 };
    s16 hidden;
    s16 hit;
    s16 far;
    s16 i;
    s16 save;
    s16 n;
    s32 w;
    s32 dist;
    s32 x;
    s32 z;

    D_800B64E4 = 0;
    func_80066730(&p->pos, p->unk20.vy, p->unk1FC);
    if (D_800B571A != 0) {
        func_8007633C(160, D_800B6184, p->unk15A + 1, 2000, 400, D_800B56EC, D_800B56EC);
        D_800B6184 += 16;
    }
    p->unkAC.vz -= p->unk118 * 4;
    if (p->unk1C6 == 10) {
        p->pos.vy = (s16)func_80028BF0(&D_801CA284) + p->unk1E0;
    } else {
        p->pos.vy = (s16)func_80028BF0(&p->pos);
    }
    D_800B6594.vx = p->unkAC.vx;
    D_800B6594.vy = p->unkAC.vy + p->unk19E;
    D_800B6594.vz = p->unkAC.vz + p->unk1A6;
    D_801F76D0.vx = p->pos.vx;
    D_801F76D0.vy = (D_80094174[p->unk1A6 & 0x7FF] * (p->unk28 >> 12) >> 12) + p->pos.vy;
    D_801F76D0.vz = p->pos.vz;
    if (p->unk1C6 == 10) {
        rot.vx = p->unk19E >> 2;
        rot.vy = p->unkAC.vy + (D_80094174[(D_800B5F64 * 17) & 0xFFF] >> 5) + p->unk19E;
        rot.vz = p->unk1A6;
        p->unk1C4 = 0x28;
        func_8002AC94((Unk8002AC94 *)p, -1);
        hidden = func_800210B8((void *)D_801FAB28[p->unk1C4], &p->pos, &rot.vx);
        if (hidden != 0) {
            x = p->unk28;
            p->unk28 = 0xC8000;
            z = p->unk30;
            p->unk30 = 0x12C000;
            hit = func_800564EC(D_800B61F4, p);
            p->unk28 = x;
            p->unk30 = z;
            func_800283A4(&rot, &a, &p->pos, &out);
            func_80021854(D_801FABCC, &out, &rot);
            D_800B5730 = 0x6388;
            func_80021AFC(p);
            if (hit != 0) {
                func_80067394(&p->pos, p->unkE);
                func_8005FFCC(&((Unk80040A8C *)D_800B659C)->pos);
                func_8006B2B4(&((Unk80040A8C *)D_800B659C)->pos, 0xF0, 0x32);
                func_8006B2B4(&((Unk80040A8C *)D_800B659C)->pos, 0xC8, 0x28);
                p->unk1A4 = func_80074910(300) - 150;
                p->unk1A8 = func_80074910(300) - 150;
                p->unk50.vx = ((Unk80040A8C *)D_800B659C)->unk50.vx;
                p->unk50.vz = ((Unk80040A8C *)D_800B659C)->unk50.vz;
                ((Unk80040A8C *)D_800B659C)->unkF4 = -1000 - func_80074910(50);
                ((Unk80040A8C *)D_800B659C)->unk100 = -1000 - func_80074910(50);
                ((Unk80040A8C *)D_800B659C)->unkF8 = -1000 - func_80074910(50);
                ((Unk80040A8C *)D_800B659C)->unkFC = -1000 - func_80074910(50);
                ((Unk80040A8C *)D_800B659C)->unkA4.vx = p->unkA4.vx;
                ((Unk80040A8C *)D_800B659C)->unkA4.vz = p->unkA4.vz;
                ((Unk80040A8C *)D_800B659C)->unkA4.vy = 0;
                func_80027E5C(&((Unk80040A8C *)D_800B659C)->unkA4);
                ((Unk80040A8C *)D_800B659C)->unkA4.vx = ((Unk80040A8C *)D_800B659C)->unkA4.vx * 0x400 >> 12;
                ((Unk80040A8C *)D_800B659C)->unkA4.vz = ((Unk80040A8C *)D_800B659C)->unkA4.vz * 0x400 >> 12;
                D_801F80B0[0]->args[0] = 0;
            }
        }
        if (p->unk198 == 0) {
            p->unk1E0 = func_8002881C(p->unk1E0, 0, 12);
            p->unk19E = func_8002881C(p->unk19E, 0, 0x40);
            p->unk1A6 = func_8002881C(p->unk1A6, 0, 0x40);
            D_800B64E4 = 0;
            D_800B61F4 = 0;
            if (p->unk1E0 == 0) {
                D_800B64EC = 100;
                D_800B5CE8 = 100;
                D_800B649C += 100;
                func_80059F74(800, 100, &p->pos);
                func_80059F74(800, 50, &p->pos);
                func_800606D8(&p->pos);
                func_800606D8(&p->pos);
                func_8006B2B4(&p->pos, 0xF0, 0x32);
                func_8006B2B4(&p->pos, 0xC8, 0x1E);
                func_80043560(p->pos.vx >> 9, p->pos.vz >> 9, NULL, 0);
                func_8003C6B8(&p->pos);
                func_8003C6B8(&p->pos);
                func_8004DCC4(p->unk1A0);
                p->unk1DC = 0;
                D_800B604C->func = func_800409F8;
                return;
            }
        } else if (p->unk19A != 0) {
            p->unk1E0 = func_8002881C(p->unk1E0, 0xC0, 0x40);
        } else {
            p->unk1E0 = func_8002881C(p->unk1E0, 0x2BC, 0x10);
        }
    } else if (p->unk1C6 == 3) {
        D_801F76D0.vy += 0x200;
        hidden = func_800210B8((void *)D_801FAB28[p->unk1C4], &D_801F76D0, &D_800B6594.vx);
    } else {
        func_8002AC94((Unk8002AC94 *)p, -1);
        hidden = func_800210B8((void *)D_801FAB28[p->unk1C4], &D_801F76D0, &D_800B6594.vx);
        if (p->unk1C6 == 6 && p->unk16A == 0) {
            p->unk28 += 0x12C000;
            p->unk30 += 0x12C000;
            hit = func_800564EC(D_800B61F4, p);
            p->unk28 -= 0x12C000;
            p->unk30 -= 0x12C000;
        } else {
            hit = func_800564EC(D_800B61F4, p);
        }
        func_80021AFC(p);
        if (hit != 0) {
            func_80067394(&p->pos, p->unkE);
        }
    }
    rot.vx = rot.vy = 0;
    rot.vz = D_800B5F64 * 12;
    func_8004090C((Unk80040450 *)p);
    hidden = hidden == 0;
    p->unk164();
    if (D_800B61F4 > 0 && !hidden) {
        n = (D_800B61F4 >> 3) - 0x30;
        if (n < 11) {
            n = 11;
        }
        if (n > 0x3FD) {
            n = 0x3FD;
        }
        D_800B5A7C = n;
        if (p->unk1C6 == 2) {
            w = p->unk28 / D_800B61F4;
            func_8005FA0C(D_801FAB74, D_800B66FC[0], D_800B66FC[1], &rot, w, D_800B56E8, D_800B56D0);
            D_800B5A7C = n;
            func_800758C0(D_800B66FC[0], D_800B66FC[1], func_80077DC8(D_800B5650), w * 4000 >> 12, w * 2400 >> 12, D_800B56E8, D_800B56D0);
        } else if (p->unk1C6 == 1) {
            w = p->unk28 / D_800B61F4;
            func_8005FA0C(D_801FAB74, D_800B66FC[0], D_800B66FC[1], &rot, w, D_800B56EC, D_800B56EC);
        } else if (p->unk1C6 == 6) {
            i = ((Unk80040A8C_Ent *)D_800B6234)[p->unk15A].unk2 - 1;
            if (p->unk15C != i && (p->unk15C < i - 3 || (D_800B5F64 & 8))) {
                w = 0xC8000 / D_800B61F4;
                func_8005FA0C(D_801FAB74, D_800B66FC[0], D_800B66FC[1], &rot, w, D_800B56F0, D_800B56D0);
            }
        } else if (p->unk1C6 == 10) {
            w = p->unk28 / D_800B61F4;
            func_8005FA0C(D_801FAB74, D_800B66FC[0], D_800B66FC[1], &rot, w, D_800B56EC, D_800B56EC);
        }
    }
    D_800B5A7C = 0;
    dist = func_80028A48(&t->pos, &p->pos);
    far = 0;
    if (hidden) {
        far = dist > 0x2000;
    }
    i = D_800B56A2;
    save = p->unk8;
    p->unk8 = 10;
    while (i--) {
        p->unk152 = func_80056B14(&p->pos);
        p->unk14C = 0;
        func_80054B08();
        if (!far || i == 0) {
            if (p->unk1C6 != 10) {
                func_8001F1DC(p);
                func_800272DC((Unk800272DC *)p);
                func_80026D44((Unk80026D44 *)p);
            }
            func_8002A340();
        }
        func_80027744((Unk80027744 *)p);
    }
    if (p->unk1C6 == 10) {
        p->pos.vy = (s16)func_80028BF0(&D_801CA284) + p->unk1E0;
    }
    p->unk8 = save;
    if (far && p->unk1C6 != 1 && p->unk1C6 != 10 && p->unk1C6 != 8) {
        if (p->unk16A != 0) {
            func_80054CE4(p->unk1FC);
            func_8004DCC4(p->unk1A0);
            D_800B604C->func = func_80054D3C;
            return;
        }
        D_800B604C->unk2C += D_800B56A2;
        if (D_800B604C->unk2C > 1200) {
            func_80054CE4(p->unk1FC);
            D_800B604C->func = func_80054D3C;
            return;
        }
    } else {
        D_800B604C->unk2C = 0;
    }
    if (p->unk1CA != 0 || dist > 0x800) {
        p->unk1CA--;
        if (p->unk1CA == 0) {
            func_800451B4(p->pos.vx, p->pos.vz, 0, 0x78);
        }
    }
    if (D_800B61DC != 0 && (p->unk1C6 == 1 || p->unk1C6 == 10 || p->unk1C6 == 8 || p->unk1C6 == 9 || p->unk1C6 == 8)) {
        if (func_8003F5B0() == 1) {
            func_80059F74(800, 100, &p->pos);
            func_80059F74(800, 50, &p->pos);
            func_800606D8(&p->pos);
            func_800606D8(&p->pos);
            func_8006B2B4(&p->pos, 0xF0, 0x32);
            func_8006B2B4(&p->pos, 0xC8, 0x1E);
        } else {
            func_8005D3DC(&p->pos, &p->unk20, p->unk1C4, &b);
            func_800606D8(&p->pos);
        }
        func_8004DCC4(p->unk1A0);
        func_8003F5F8(D_800B604C);
        func_80054CE4(p->unk1FC);
        p->unk1FC = -1;
        func_800728A4();
        return;
    }
    if (D_800B64E4 != 0 && p->unk19A == 0 && p->unk198 != 0) {
        if (p->unk1C6 != 10) {
            func_8005D5A0(&p->pos, &p->unk20, p->unk1C4, &D_800B5A74);
            func_800669C0((Unk800B659C *)p, 0);
            func_8006CD18(D_800B604C, 0x20);
            func_8006CB7C(D_800B604C, 0x20);
            p->unk1A4 = func_80074910(200) - 100;
            p->unk1A8 = func_80074910(200) - 100;
            func_8006DE04(50000);
        } else {
            func_8006DE04(100000);
        }
        p->unk19A = func_80071B7C(0x800, 0x1000, D_800B640C << 8);
        if (p->unk198 != 0) {
            p->unk198--;
        }
        if (p->unk1C6 == 10 && p->unk198 == 0) {
            D_801F80B0[9] = D_800B604C;
            D_801F80B0[0]->func = func_800226B4;
            func_80050730();
        }
        if (p->unk198 == 1) {
            func_8006BCF8(D_800B604C, -1);
        }
        if (p->unk1C6 == 1) {
            p->unk1C8--;
            if (p->unk1C8 == 0) {
                p->unk1C8 = 2;
                p->unk1CA = 50;
            }
        }
    }
    if (p->unk19C != 0) {
        if (p->unk1C6 != 2) {
            func_80040534(p->unk198, p->unk19C, p->unk19A, p->unk1C6);
        }
        if (p->unk19A != 0 && dist > 0x400) {
            p->unk19A = func_8002881C(p->unk19A, 0, D_800B56A2 * 100);
        }
        if (p->unk198 == 0) {
            if (p->unk1C6 == 2) {
                func_80058F44(p->pos.vx, p->pos.vz, 0, 0x14);
                if (D_800B61DC == 0 && D_801F80B0[8] != NULL) {
                    ((Unk80040A8C_T *)D_801F80B0[8]->vals)->unk24 += 0xF00;
                }
            }
            if (p->unk1C6 != 10) {
                if (p->unk1C6 == 1) {
                    func_80067210();
                    if (func_8003F5B0() == 1) {
                        func_80050730();
                        if ((s16)func_80059744(&p->pos, p->unk1C4) == 0) {
                            func_8005027C();
                        }
                    } else {
                        func_80059744(&p->pos, p->unk1C4);
                    }
                    func_8003F5F8(D_800B604C);
                    func_8006B2B4(&p->pos, 0xF0, 0x32);
                } else {
                    func_80058F44(p->pos.vx, p->pos.vz, 0, 0x14);
                }
                func_8004DCC4(p->unk1A0);
                func_80054CE4(p->unk1FC);
                D_800B604C->func = func_80054D3C;
            }
        }
    }
}

s32 D_800B583C = 0;

typedef struct {
    s16 unk0;
    s16 unk2;
    s8 unk4;
    s8 unk5;
    s16 unk6;
} Unk80041AE0_Ent;

extern s16 D_800B6184;

void func_80041AE0(s16 x, s16 z, s32 a2, s16 n) {
    s32 kind;
    s32 i = n;

    if (D_800B61DC != 0) {
        return;
    }
    if (D_800B571A != 0) {
        func_8007633C(0xA0, D_800B6184, i, 0xBB8, 0x258, D_800B56D0, D_800B56D8);
        D_800B6184 += 0x10;
    }
    D_801F76D0.vx = x << 9;
    D_801F76D0.vz = z << 9;
    if (func_80028A48(&D_801F76D0, &D_800B659C->pos) > 0x1000) {
        return;
    }
    kind = ((Unk80041AE0_Ent *)D_800B6234)[i - 1].unk5 / 10;
    if (kind == 1) {
        if (D_800B66DC == 6 && func_8003F5B0() != kind) {
            return;
        }
        if (D_800B66DC == 7 && D_800B650C != kind && func_8003F5B0() != kind) {
            return;
        }
    }
    func_80041D04(x, z, a2, n);
}

typedef struct {
    u8 pad0[0x1A0];
    s32 unk1A0;
} Unk80041CD0;

void func_80041CD0(void) {
    func_8004DCC4(((Unk80041CD0 *)D_800B604C->vals)->unk1A0);
}

typedef struct {
    u8 pad0[0x8];
    s16 unk8;
    u8 padA[0x2];
    s16 unkC;
    s16 unkE;
    u8 pad10[0x18];
    s32 unk28;
    u8 pad2C[0x122];
    s16 unk14E;
    u8 pad150[0xA];
    s16 unk15A;
    u8 pad15C[0x8];
    void (*unk164)();
    s16 unk168;
    u8 pad16A[0x2E];
    s16 unk198;
    s16 unk19A;
    s16 unk19C;
    u8 pad19E[0x2];
    Unk8005C1BC_Src *unk1A0;
    u8 pad1A4[0x20];
    s16 unk1C4;
    s16 unk1C6;
    s16 unk1C8;
    s16 unk1CA;
    s16 unk1CC;
    u8 pad1CE[0x12];
    s16 unk1E0;
    u8 pad1E2[0x1A];
    s16 unk1FC;
} Unk80041D04;

typedef struct {
    s16 unk0;
    s16 unk2;
    u8 unk4;
    s8 unk5;
    u8 pad6[2];
} Unk80041D04_E;

void func_80040A8C(void);
void func_800401F0(void);

void func_80041D04(x, z, a2, n)
    s16 x;
    s16 z;
    s32 a2;
    s16 n;
{
    Unk8005C1BC_Src *src = (Unk8005C1BC_Src *)a2;
    struct Task *task;
    Unk80041D04 *p;
    s16 kind;
    s16 type;
    s16 sub;
    SVECTOR unused;

    n--;
    type = ((Unk80041D04_E *)D_800B6234)[n].unk5 / 10;
    sub = ((Unk80041D04_E *)D_800B6234)[n].unk5 % 10;
    kind = ((Unk80041D04_E *)D_800B6234)[n].unk4;
    if (type == 4) {
        func_8005C1BC(src, n, 0, 2);
        return;
    }
    if (type == 5) {
        func_8005C1BC(src, n, 0x700, 4);
        return;
    }
    if (type == 7) {
        func_8005C1BC(src, n, 0, 4);
        return;
    }
    task = func_80072768(D_801F80B0[3], func_80040A8C, 0x218);
    if (task == NULL) {
        return;
    }
    p = (Unk80041D04 *)task->vals;
    task->flags |= 0x20;
    if (src != NULL) {
        src->unk4 = 0;
    }
    p->unk1A0 = src;
    p->unk15A = n;
    p->unk1C4 = kind;
    p->unk8 = sub;
    p->unk1C6 = type;
    p->unk14E = 0;
    p->unk19A = 0;
    p->unk1CC = 0;
    func_8003F9A0((Unk80040450 *)p);
    func_8006B48C(p->unk1C4, &p->unk28);
    func_8002C234(p->unk8, p);
    p->unkE = 3;
    p->unk1CA = 0;
    p->unkC = 0;
    p->unk164 = func_800401F0;
    D_800B604C->unk2C = 0;
    func_80054C10(p->unk1C4);
    p->unk1FC = func_800691E8(&D_8018CC68, func_8006738C);
    switch (p->unk1C6) {
    case 0:
        p->unk19C = 0;
        p->unk164 = func_800401F0;
        p->unk168 = 0;
        break;
    case 1:
        func_8003F63C((s32)task, p->unk15A);
        p->unk19C = p->unk198 = func_80071B7C(4, 9, D_800B640C << 8);
        p->unk1C8 = 2;
        p->unk164 = func_80040450;
        p->unk168 = 0;
        if (D_800B66DC == 10) {
            p->unk19C = p->unk198 = 5;
            p->unk1E0 = 0;
            p->unk1C6 = 10;
            p->unkE = 4;
            task->flags = 0x21;
        }
        break;
    case 2:
        p->unk19C = p->unk198 = 1;
        p->unk1C8 = 1000;
        p->unk164 = func_800401F0;
        p->unk168 = 0;
        break;
    case 3:
        p->unk19C = 0;
        p->unk164 = func_800401F0;
        p->unk168 = 0;
        break;
    case 6:
        p->unk19C = 0;
        p->unk164 = func_800401F0;
        p->unk168 = 0;
        p->unkE = 4;
        break;
    case 8:
        func_8003F63C((s32)task, p->unk15A);
        p->unk198 = func_80071B7C(4, 9, D_800B640C << 8);
        p->unk19C = 0;
        p->unk1C8 = 2;
        p->unk164 = func_8003FBDC;
        p->unk168 = 0;
        break;
    case 9:
        func_8003F63C((s32)task, p->unk15A);
        p->unk19C = p->unk198 = func_80071B7C(4, 9, D_800B640C << 8);
        p->unk1C8 = 2;
        p->unk164 = func_800401F0;
        p->unk168 = 0;
        break;
    default:
        func_80054CE4(p->unk1FC);
        func_8006B444();
        break;
    }
}

void func_8004206C(void) {
    if ((s16)func_80074910(2)) {
        D_800B64CC = func_80074910(2) + 0x1C;
    } else {
        D_800B6374 = func_80074910(2) + 0x1E;
    }
}

extern s32 D_800B583C;

void func_8003A1C8(s32 *p);

s32 func_800420C8(void *bank, s16 n) {
    s16 i;
    s16 same;
    u32 size;
    s32 *a;
    s32 *b;
    s32 *p;

    for (i = 0; i < n; i++) {
        if (func_80071BC8(bank, i) == func_80071BC8(bank, n)) {
            size = func_80071BC8(bank, n) & 0xFFFC;
            if (size == 0) {
                return D_801FAB28[0];
            }
            a = func_80071BB0(bank, n);
            b = func_80071BB0(bank, i);
            same = -1;
            for (size -= 4; size != 0; size -= 4) {
                if (*a != *b) {
                    same = 0;
                    break;
                }
                a++;
                b++;
            }
            if (same) {
                return D_801FAB28[i];
            }
        }
    }
    D_800B583C++;
    p = D_800B6464;
    D_800B6464 = func_8003A440(func_80071BB0(bank, n), p, func_80071BE0(bank, n));
    func_8003A1C8(p);
    return (s32)p;
}

extern s32 D_80092594;
extern s32 D_800924CC;
extern s32 D_80092530;
extern s32 D_800925F8;
extern s32 D_8009265C;
extern s32 D_800926C0;
extern s32 D_800B660C;
extern s32 D_800B5ED4;
extern s32 D_800B664C;
extern s32 D_800B5CE0;
extern s32 D_800B5F2C;
extern s32 D_800B6064;
extern s32 D_800B6624;
extern s32 D_800B6194;

void func_80042274() {
    D_80092594 = D_801FAB28[20];
    D_800924CC = D_801FAB28[21];
    D_80092530 = D_801FAB28[22];
    D_800925F8 = D_801FAB28[23];
    D_8009265C = D_801FAB28[20];
    D_800926C0 = D_801FAB28[21];
    D_800B660C = D_801FAB28[0];
    D_800B5ED4 = D_801FAB28[10];
    D_800B664C = D_801FAB28[45];
    D_800B5CE0 = D_801FAB28[40];
    D_800B5F2C = D_801FAB28[41];
    D_800B6064 = D_801FAB28[44];
    D_800B6624 = D_801FAB28[42];
    D_800B6194 = D_801FAB28[43];
}

typedef struct {
    s16 unk0;
    s16 index;
    s32 unk4;
    s32 *data;
} Unk8004234C;

extern s16 D_801FACB8[];

void func_8004234C(void) {
    Unk8004234C *p = (Unk8004234C *)D_800B604C->vals;
    s16 n = 0;
    s32 r;
    s32 t;

    do {
        if (p->index < 10) {
            r = func_80071BE0(p->data, p->index);
            if (r < 0) {
                D_801984F0[p->index + 1].vy = -1;
                D_801984F0[p->index + 1].vx = -r;
                if (D_800B6294 < p->index + 1) {
                    D_800B6294 = p->index + 1;
                }
            }
            t = func_80071BF8(p->data, p->index);
            if (t == 0) {
                t = 60;
            }
            D_801FACB8[p->index] = t;
        }
        if (func_80071BC8(p->data, p->index) == 2) {
            D_801FAB28[p->index] = 0;
        } else {
            n++;
            D_801FAB28[p->index] = func_800420C8(p->data, p->index);
        }
        p->index++;
        if (p->index == *p->data) {
            func_80042274(p->data);
            func_8005F7EC(D_801FAB74);
            D_800B6464 = (s32 *)func_8002826C((s32)D_800B6464);
            D_800B604C->func = D_800B604C->saved;
            return;
        }
    } while (n < 20);
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s32 unk4;
    void *unk8;
} Unk80042538;

void func_8004234C(void);

void func_80042538(void *data) {
    Unk80042538 *p = (Unk80042538 *)D_800B604C->vals;
    s16 i = 99;

    D_800B6464 = (s32 *)func_8002826C((s32)D_800B6464);
    p->unk8 = data;
    p->unk2 = 0;
    do {
        D_801FAB28[i] = 0;
        D_800B6C50[i] = func_80071BF8(p->unk8, i);
    } while (i--);
    D_800B604C->saved = D_800B604C->func;
    D_800B604C->func = func_8004234C;
}

typedef struct {
    u8 pad0[0x90];
    s32 unk90;
} Unk80042610;

void func_80042610(void) {
    func_8004DCC4(((Unk80042610 *)D_800B604C->vals)->unk90);
}

typedef struct {
    VECTOR pos;
    SVECTOR v[4];
    u8 pad30[0x60];
    u8 *owner;
    s16 unk94[4];
    u8 pad9C[0x18];
    s16 unkB4[16];
    s16 unkD4[16];
    s16 padF4;
    s16 unkF6;
    s16 padF8[2];
    u16 unkFC;
} Unk80042D10;

extern SVECTOR D_80092408[];

void func_80042644(void) {
    s16 sxy[2];
    Unk80042D10 *d = (Unk80042D10 *)D_800B604C->vals;
    POLY_FT4 *prim = D_800B63AC;
    u16 *tex;
    s32 z;
    s32 dx;
    s32 dz;
    s32 r;
    s16 c;
    s16 i;

    dx = d->pos.vx - D_801981F4.vx;
    dz = d->pos.vz - D_801981F4.vz;
    if (D_800B613C == 7) {
        return;
    }
    PushMatrix();
    D_800B6574.vx = dx;
    D_800B6574.vy = d->pos.vy - D_801981F4.vy;
    D_800B6574.vz = dz;
    ApplyMatrix(&D_801981D4, &D_800B6574, &D_801CA274);
    SetRotMatrix(&D_801981D4);
    func_80084978(&D_801981D4, &D_801CA274);
    SetTransMatrix(&D_801981D4);
    RotTransPers4(&D_80092408[0], &D_80092408[1], &D_80092408[2], &D_80092408[3], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy2, &D_800B5E0C->xy3, &D_800B5CFC, &D_800B642C);
    tex = (u16 *)((u8 *)D_8018CDD4 + d->unkFC);
    *(u32 *)&D_800B5E0C->uv0 = *(u32 *)tex;
    *(u32 *)&D_800B5E0C->uv1 = *(u32 *)(tex + 2);
    *(s16 *)&D_800B5E0C->uv2 = tex[4];
    *(s16 *)&D_800B5E0C->uv3 = tex[5];
    if ((D_800B642C & ~0x1FFF) || (u32)((u8 *)D_800B63AC - D_800B6334) > 0xD737) {
        PopMatrix();
        if (D_800B604C->unk2C++ > 2) {
            func_8004DCC4((s32)d->owner);
            func_800728A4();
        }
        return;
    }
    D_800B604C->unk2C = 0;
    AddPrim(D_800B62CC + 0x3FA, D_800B5E0C++);
    i = 4;
    while (i--) {
        if (d->unk94[i] < 0x60) {
            d->v[i].vy += 4 + (d->unk94[i] >> 3);
            d->v[i].vz += d->unk94[i] >> 4;
            d->v[i].vx += d->unk94[i] >> 4;
            z = RotTransPers(&d->v[i], (s32 *)sxy, &D_800B5CFC, &D_800B642C) * 4;
            if (z > 0x50 && (u16)(sxy[1] + 0x1F) < 0x11F) {
                r = (d->unk94[i] * 3 + 0x10) * 256 / z;
                if (r < 8) {
                    prim->x0 = sxy[0] - r;
                    prim->y0 = sxy[1] - r;
                    prim->x1 = sxy[0] + r;
                    prim->y1 = sxy[1] - r;
                    prim->x3 = sxy[0] + r;
                    prim->y3 = sxy[1] + r;
                    prim->x2 = sxy[0] - r;
                    prim->y2 = sxy[1] + r;
                } else {
                    prim->x0 = sxy[0] - r + (d->unkB4[(i & 7) + 0] >> 4);
                    prim->y0 = sxy[1] - r + (d->unkB4[(i & 7) + 1] >> 4);
                    prim->x1 = sxy[0] + r + (d->unkB4[(i & 7) + 2] >> 4);
                    prim->y1 = sxy[1] - r + (d->unkB4[(i & 7) + 3] >> 4);
                    prim->x3 = sxy[0] + r + (d->unkB4[(i & 7) + 4] >> 4);
                    prim->y3 = sxy[1] + r + (d->unkB4[(i & 7) + 5] >> 4);
                    prim->x2 = sxy[0] - r + (d->unkB4[(i & 7) + 6] >> 4);
                    prim->y2 = sxy[1] + r + (d->unkB4[(i & 7) + 7] >> 4);
                }
                *(u32 *)&prim->u0 = ((TexWords *)D_8018CDD4)[588].uv0;
                *(u32 *)&prim->u1 = ((TexWords *)D_8018CDD4)[588].uv1c;
                *(u16 *)&prim->u2 = ((TexWords *)D_8018CDD4)[588].uv2;
                *(u16 *)&prim->u3 = ((TexWords *)D_8018CDD4)[588].uv3;
                SetPolyFT4(prim);
                SetSemiTrans(prim, 1);
                if (d->unk94[i] < 0x20) {
                    c = d->unk94[i] << 2;
                } else {
                    c = 0x200 - (d->unk94[i] << 9) / 96;
                }
                if (c > 0x80) {
                    c = 0x80;
                }
                SetShadeTex(prim, 0);
                c >>= 1;
                prim->r0 = c;
                prim->g0 = c;
                prim->b0 = c;
                SetSemiTrans(prim, 1);
                AddPrim(D_800B62CC + ((z - 0x50) >> 5), prim++);
            }
            d->unk94[i] += 2;
        }
    }
    D_800B63AC = prim;
    func_80050D40(d->unkB4, d->unkD4);
    if (d->unkF6-- < 0) {
        z = (s16)func_80074910(4);
        if (d->unk94[z] == 0x60) {
            d->unkF6 = 0;
            d->unk94[z] = 0;
            d->v[z].vx = func_80074910(0x40) - 0x20;
            d->v[z].vy = 0x40;
            d->v[z].vz = func_80074910(0x40) - 0x20;
        }
    }
    PopMatrix();
}

void func_80046CFC(s16 x, s16 z, u8 *owner);
void func_80042644(void);
void func_80042610(void);

void func_80042D10(s16 x, s16 z, u8 *owner) {
    struct Task *t;
    Unk80042D10 *p;
    s16 i;
    s32 k;

    if ((s16)func_80074910(5) == 0) {
        func_80046CFC(x, z, owner);
        return;
    }
    if (D_800B61A4->unk6 < 0xC00) {
        return;
    }
    t = (struct Task *)func_800724C4(func_80042644, 0x10, 4);
    if (t == NULL) {
        return;
    }
    t->cleanup = func_80042610;
    p = (Unk80042D10 *)t->vals;
    p->owner = owner;
    owner[4] = 0;
    p->pos.vx = (x << 9) + 0x80;
    p->pos.vz = (z << 9) + 0x80;
    p->pos.vy = (s16)func_80028BF0(&p->pos);
    i = 15;
    do {
        p->unkB4[i] = func_80074910(0xB4);
        p->unkD4[i] = 0;
    } while (i--);
    i = 3;
    do {
        p->unk94[i] = i * 24;
        p->v[i].vx = func_80074910(0x40) - 0x20;
        p->v[i].vz = func_80074910(0x40) - 0x20;
        p->v[i].vy = i * 24;
    } while (i--);
    k = x + z * 7;
    p->unkFC = ((s16)((k < 0 ? -k : k) % 2) + 0x27A) * 40;
    p->unkF6 = 0;
}

typedef struct {
    VECTOR pos;
    SVECTOR vel[16];
    u8 *owner;
    s16 unk94[16];
    s16 unkB4[16];
    s16 unkD4[16];
    u8 padF4[2];
    s16 unkF6;
    u8 padF8[6];
    s16 unkFE;
} Unk80043560;

void func_80042F0C(void) {
    Unk80043560 *d = (Unk80043560 *)D_800B604C->vals;
    POLY_FT4 *prim = D_800B63AC;
    s16 sxy[2];
    s32 z;
    s32 t;
    s32 k;
    s32 dx;
    s32 dz;
    s32 w;
    s32 h;
    s16 c;
    s16 i;

    dx = d->pos.vx - D_801981F4.vx;
    dz = d->pos.vz - D_801981F4.vz;
    PushMatrix();
    D_800B6574.vx = dx;
    D_800B6574.vy = d->pos.vy - D_801981F4.vy;
    D_800B6574.vz = dz;
    ApplyMatrix(&D_801981D4, &D_800B6574, &D_801CA274);
    SetRotMatrix(&D_801981D4);
    func_80084978(&D_801981D4, &D_801CA274);
    SetTransMatrix(&D_801981D4);
    RotTransPers(&D_800B5A74, (s32 *)sxy, &D_800B5CFC, &D_800B642C);
    if ((u16)(sxy[0] + 0xA0) > 0x280 || (D_800B642C & ~0x1FFF) || (u32)((u8 *)D_800B63AC - D_800B6334) > 0xD57F) {
        d->unkFE += D_800B56A2;
        if (d->unkFE > 60) {
            func_8004DCC4((s32)d->owner);
            func_800728A4();
        }
        PopMatrix();
        return;
    }
    d->unkFE = 0;
    i = 16;
    while (i--) {
        if (d->unk94[i] < 0x40) {
            d->unk94[i] += 2;
            d->vel[i].vy += 0x10 + d->unk94[i];
            z = RotTransPers(&d->vel[i], (s32 *)sxy, &D_800B5CFC, &D_800B642C) * 4;
            if (z > 0x100 && (u16)(sxy[1] + 0x1F) < 0x11F) {
                w = (0x5A - d->unk94[i]) * 512 / z;
                h = (0xC8 - d->unk94[i] * 2) * 512 / z;
                k = i & 7;
                if (w < 0x10) {
                    prim->x0 = sxy[0] - w;
                    prim->y0 = sxy[1] - h;
                    prim->x1 = sxy[0] + w;
                    prim->y1 = sxy[1] - h;
                    prim->x3 = sxy[0] + w;
                    prim->y3 = sxy[1] + h;
                    prim->x2 = sxy[0] - w;
                    prim->y2 = sxy[1] + h;
                } else {
                    prim->x0 = sxy[0] - w + (d->unkB4[k + 0] >> 4);
                    prim->y0 = sxy[1] - h - (d->unkB4[k + 1] >> 2);
                    prim->x1 = sxy[0] + w + (d->unkB4[k + 2] >> 4);
                    prim->y1 = sxy[1] - h - (d->unkB4[k + 3] >> 2);
                    prim->x3 = sxy[0] + w + (d->unkB4[k + 4] >> 4);
                    prim->y3 = sxy[1] + h + (d->unkB4[k + 5] >> 4);
                    prim->x2 = sxy[0] - w + (d->unkB4[k + 6] >> 4);
                    prim->y2 = sxy[1] + h + (d->unkB4[k + 7] >> 4);
                }
                if (d->unk94[i] < 4) {
                    c = d->unk94[i] << 5;
                } else {
                    t = d->unk94[i];
                    if (t > i * 2 + 12) {
                        c = (0x10 - (t - i * 2)) << 5;
                } else {
                    c = 0x80;
                }
                }
                if (d->unk94[i] > i * 2 + 16) {
                    *(u32 *)&prim->u0 = ((TexWords *)D_8018CDD4)[588].uv0;
                    *(u32 *)&prim->u1 = ((TexWords *)D_8018CDD4)[588].uv1b;
                    *(u16 *)&prim->u2 = ((TexWords *)D_8018CDD4)[588].uv2;
                    *(u16 *)&prim->u3 = ((TexWords *)D_8018CDD4)[588].uv3;
                    c = (0x40 - d->unk94[i]) << 3;
                } else {
                    *(u32 *)&prim->u0 = ((TexWords *)D_8018CDD4)[629].uv0;
                    *(u32 *)&prim->u1 = ((TexWords *)D_8018CDD4)[629].uv1c;
                    *(u16 *)&prim->u2 = ((TexWords *)D_8018CDD4)[629].uv2;
                    *(u16 *)&prim->u3 = ((TexWords *)D_8018CDD4)[629].uv3;
                }
                SetPolyFT4(prim);
                SetSemiTrans(prim, 1);
                SetShadeTex(prim, 0);
                c >>= 1;
                prim->r0 = c;
                prim->g0 = c;
                prim->b0 = c;
                SetSemiTrans(prim, 1);
                AddPrim(D_800B62CC + ((z - 0x100) >> 5), prim++);
            }
        }
    }
    D_800B63AC = prim;
    func_80050D40(d->unkB4, d->unkD4);
    if (d->unkF6-- < 0) {
        z = (s16)func_80074910(0x10);
        if (d->unk94[z] == 0x40) {
            d->unkF6 = 0;
            d->unk94[z] = 0;
            d->vel[z].vx = func_80074910(0x40) - 0x20;
            d->vel[z].vy = 0x40;
            d->vel[z].vz = func_80074910(0x40) - 0x20;
        }
    }
    PopMatrix();
}

extern s32 GetRCnt(s32 spec);
void func_80042F0C(void);

void func_80043560(s16 x, s16 z, u8 *owner, s32 unused) {
    struct Task *t = (struct Task *)func_800724C4(func_80042F0C, 0x10, 4);
    Unk80043560 *d;
    s16 i;
    s32 r;

    if (t == NULL) {
        return;
    }
    d = (Unk80043560 *)t->vals;
    t->cleanup = func_80042610;
    d->unkFE = 0;
    d->owner = owner;
    if (owner != NULL) {
        owner[4] = 0;
    }
    d->pos.vx = (x << 9) + 0x80;
    d->pos.vz = (z << 9) + 0x80;
    d->pos.vy = (s16)func_80028BF0(d) + 0x80;
    i = 15;
    do {
        D_800B5F0C = GetRCnt(0xF2000000) * 39 + D_800B5F0C;
        d->unkD4[i] = 0;
        d->unkB4[i] = D_800B5F0C % 180;
    } while (i--);
    i = 15;
    do {
        d->unk94[i] = r = (s16)func_80074910(0x10) << 2;
        d->vel[i].vx = func_80074910(0x40) - 0x20;
        d->vel[i].vz = func_80074910(0x40) - 0x20;
        d->vel[i].vy = r;
    } while (i--);
    d->unkF6 = 0;
}

s32 func_80043704(void *obj) {
    Unk8003F464 *d = obj;
    s16 alive = 0;
    s16 i;
    s32 otz;
    SVECTOR unused;
    s32 s;
    s32 c;

    if ((u32)((u8 *)D_800B5E0C - D_800B5D6C) >= 0x5C80) {
        return 0;
    }
    PushMatrix();
    D_800B6574.vx = d->unk60 - D_801981F4.vx;
    D_800B6574.vy = d->unk64 - D_801981F4.vy;
    D_800B6574.vz = d->unk68 - D_801981F4.vz;
    ApplyMatrix(&D_801981D4, &D_800B6574, &D_801CA274);
    SetRotMatrix(&D_801981D4);
    func_80084978(&D_801981D4, &D_801CA274);
    i = 32;
    SetTransMatrix(&D_801981D4);
    gteMIMefunc(d->unk70, d->unk170, 32, 0x1000);
    while (i--) {
        d->unk170[i].vy--;
        if (d->unk70[i].vy < 0) {
            d->unk170[i].vy = -d->unk170[i].vy >> 1;
            d->unk70[i].vy = 0x20;
            d->unk170[i].vx = d->unk170[i].vx >> 2;
            d->unk170[i].vz = d->unk170[i].vz >> 2;
            if (d->unk170[i].vy < 8) {
                d->unk70[i].vy = 0;
                d->unk170[i].vy = 0;
            }
        }
        if (d->unk70[i].vy != 0) {
            otz = RotTransPers(&d->unk70[i], (s32 *)&D_800B5E0C->xy0, &D_800B5CFC, &D_800B642C);
            D_800B61CC = otz;
            if (otz >= 0x20 && otz <= 6000 && !(D_800B642C & ~0x1FFF)) {
                s = (D_80094174[(d->unk70[i].vx * 8) & 0xFFF] >> 1) / otz;
                c = (D_80094174[(d->unk70[i].vx * 8 + 0x400) & 0xFFF] >> 1) / otz;
                ((POLY_FT4 *)D_800B5E0C)->x1 = s + ((POLY_FT4 *)D_800B5E0C)->x0;
                ((POLY_FT4 *)D_800B5E0C)->y1 = c + ((POLY_FT4 *)D_800B5E0C)->y0;
                ((POLY_FT4 *)D_800B5E0C)->x2 = ((POLY_FT4 *)D_800B5E0C)->x0 - s;
                ((POLY_FT4 *)D_800B5E0C)->y2 = ((POLY_FT4 *)D_800B5E0C)->y0 - c;
                ((POLY_FT4 *)D_800B5E0C)->x3 = c + ((POLY_FT4 *)D_800B5E0C)->x0;
                ((POLY_FT4 *)D_800B5E0C)->y3 = ((POLY_FT4 *)D_800B5E0C)->y0 - s;
                ((POLY_FT4 *)D_800B5E0C)->x0 = ((POLY_FT4 *)D_800B5E0C)->x0 - c;
                ((POLY_FT4 *)D_800B5E0C)->y0 = s + ((POLY_FT4 *)D_800B5E0C)->y0;
                ((POLY_FT4 *)D_800B5E0C)->tpage = D_8018CDD4[579].tpage0;
                ((POLY_FT4 *)D_800B5E0C)->clut = D_8018CDD4[579].clut;
                ((POLY_FT4 *)D_800B5E0C)->u0 = ((POLY_FT4 *)D_800B5E0C)->u2 = ((i & 3) * 8) | 0x60;
                ((POLY_FT4 *)D_800B5E0C)->u1 = ((POLY_FT4 *)D_800B5E0C)->u3 = ((i & 3) * 8) | 0x67;
                ((POLY_FT4 *)D_800B5E0C)->v0 = ((POLY_FT4 *)D_800B5E0C)->v1 = (i >> 2) * 8;
                ((POLY_FT4 *)D_800B5E0C)->v2 = ((POLY_FT4 *)D_800B5E0C)->v3 = ((i >> 2) * 8) | 7;
                alive = -1;
                AddPrim(D_800B62CC + (D_800B61CC >> 3), D_800B5E0C++);
            }
        }
    }
    PopMatrix();
    return alive;
}

extern void *D_800B6144;
typedef struct {
    u8 pad0[0xE];
    s16 unkE;
    VECTOR pos;
    s16 rot[3];
    u8 pad26[0x2A];
    s16 velX;
    s16 velY;
    s16 velZ;
    u8 pad56[2];
    s16 unk58;
    s16 unk5A;
    s16 unk5C;
    u8 pad5E[2];
    VECTOR start;
    u8 pad70[0x200];
    s32 owner;
} Unk80043AF4;

void func_80043AF4(void) {
    Unk80043AF4 *d = (Unk80043AF4 *)D_800B604C->vals;
    s16 hit = func_80043704(d);

    if (func_800210B8((void *)D_800B664C, &d->pos, d->rot) == 0) {
        if (hit == 0 && func_80028A48(&d->pos, &D_801981F4) > 0x5FA) {
            if (D_800B604C->unk2C++ > 2) {
                D_800B604C->func = func_80054D3C;
            }
            return;
        }
    } else {
        D_800B604C->unk2C = 0;
    }
    d->pos.vx += d->velX;
    d->pos.vy += d->velY;
    d->pos.vz += d->velZ;
    d->rot[0] = ((u16)d->pos.vy - (u16)d->start.vy) * 8;
    d->rot[1] = (u16)d->pos.vx * 8;
    d->rot[2] = 0;
    d->velY -= 2;
    if (d->velY < 0 && d->pos.vy <= d->start.vy) {
        d->pos.vy = d->start.vy;
        d->velY = -d->velY >> 1;
        d->velZ = -d->velZ >> 1;
        d->velX = -d->velX >> 1;
        if (d->velY < 8) {
            d->rot[0] = 0;
            d->velY = 0;
        }
        func_800564EC(D_800B61F4, d);
        if (D_800B6144 != NULL) {
            if (D_800B61A4->unk0 == 5 && D_800B6144 == D_800B659C) {
                func_80068500(10);
                func_80068500(11);
                func_8006862C(5);
            } else {
                func_80068200(10, &d->pos);
            }
            d->velX = 0;
            d->velY = 0x32;
            d->velZ = 0;
            d->unk58 = func_80074910(400) - 200;
            d->unk5A = func_80074910(400) - 200;
            d->unk5C = func_80074910(400) - 200;
        }
        if (D_800B605C != 0 && func_80028A48(&d->start, &D_801FA648) < D_800B605C) {
            d->velX = 0;
            d->velY = 0x32;
            d->velZ = 0;
            d->unk58 = func_80074910(400) - 200;
            d->unk5A = func_80074910(400) - 200;
            d->unk5C = func_80074910(400) - 200;
        }
    }
}

void func_80043DCC(Unk8003F464 *p) {
    s16 i = 31;

    do {
        p->unk70[i].vx = func_80074910(0x40) - 0x20;
        p->unk70[i].vz = func_80074910(0x40) - 0x20;
        p->unk70[i].vy = func_80074910(0x30) + 0x20;
        p->unk170[i].vx = p->unk50 + func_80074910(8) - 4;
        p->unk170[i].vz = p->unk54 + func_80074910(8) - 4;
        p->unk170[i].vx = p->unk50 + func_80074910(0x20) - 0x10;
        p->unk170[i].vz = p->unk54 + func_80074910(0x20) - 0x10;
        p->unk170[i].vy = func_80074910(0x1E) + 6;
    } while (i--);
}

extern void *D_800B6144;
void func_80043AF4(void);
void func_80043DCC(Unk8003F464 *p);

void func_80043EBC(void) {
    Unk80043AF4 *d = (Unk80043AF4 *)D_800B604C->vals;
    s16 vx;
    s16 vz;

    if (func_800210B8((void *)D_800B664C, &d->pos, d->rot) == 0) {
        if (D_800B604C->unk2C++ > 2) {
            func_8004DCC4(d->owner);
            D_800B604C->func = func_80054D3C;
        }
        return;
    }
    D_800B604C->unk2C = 0;
    func_800564EC(D_800B61F4, d);
    if (D_800B6144 != NULL) {
        if (D_800B61A4->unk0 == 5 && D_800B6144 == D_800B659C) {
            func_80068500(10);
            func_80068500(11);
            func_8006862C(5);
        } else {
            func_80068200(10, &d->pos);
        }
        vx = (((Unk800B659C *)D_800B6144)->unkA4 >> 5) * 375 >> 8;
        vz = (((Unk800B659C *)D_800B6144)->unkA8 >> 5) * 375 >> 8;
        d->velX = vx;
        d->velY = 0x32;
        d->velZ = vz;
        func_80043DCC((Unk8003F464 *)d);
        d->unk58 = func_80074910(400) - 200;
        d->unk5A = func_80074910(400) - 200;
        d->unk5C = func_80074910(400) - 200;
        D_800B604C->func = func_80043AF4;
    }
    if (D_800B5DD4 != 0 && func_80028A48(&d->start, &D_801981F4) > D_800B5DD4) {
        func_8004DCC4(d->owner);
        d->owner = 0;
        d->velX = D_800B5D54.vx;
        d->velY = 0x32;
        d->velZ = D_800B5D54.vz;
        func_80043DCC((Unk8003F464 *)d);
        d->unk58 = func_80074910(400) - 200;
        d->unk5A = func_80074910(400) - 200;
        d->unk5C = func_80074910(400) - 200;
        D_800B604C->func = func_80043AF4;
    }
    if (D_800B605C != 0 && func_80028A48(&d->start, &D_801FA648) < D_800B605C) {
        d->velX = 0;
        d->velY = 0x32;
        d->velZ = 0;
        func_80043DCC((Unk8003F464 *)d);
        d->unk58 = func_80074910(400) - 200;
        d->unk5A = func_80074910(400) - 200;
        d->unk5C = func_80074910(400) - 200;
        D_800B604C->func = func_80043AF4;
    }
}

typedef struct {
    u8 pad0[0x270];
    s32 unk270;
} Unk800441E4;

void func_800441E4(void) {
    func_8004DCC4(((Unk800441E4 *)D_800B604C->vals)->unk270);
}

typedef struct {
    u8 pad0[4];
    u8 unk4;
} Unk80044218Src;

typedef struct {
    u8 pad0[0xE];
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
    s16 unk3A;
    s16 unk3C;
    u8 pad3E[0x22];
    VECTOR unk60;
    u8 pad70[0x200];
    Unk80044218Src *unk270;
} Unk80044218;

void func_80043EBC(void);

void func_80044218(s16 x, s16 z, Unk80044218Src *src) {
    struct Task *t;
    Unk80044218 *p;

    if (D_800B61A4->unk6 >= 0x400) {
        t = func_80072768(D_801F80B0[3], func_80043EBC, 0x2B4);
        if (t != NULL) {
            t->flags = 0x31;
            t->cleanup = func_800441E4;
            p = (Unk80044218 *)t->vals;
            p->unk270 = src;
            src->unk4 = 0;
            p->unk60.vx = p->unk10.vx = x << 9;
            p->unk60.vz = p->unk10.vz = z << 9;
            p->unk60.vy = p->unk10.vy = (s16)func_80028BF0(&p->unk10) + 0x80;
            p->unk22 = 0;
            p->unk20 = 0;
            p->unk24 = 0;
            p->unkE = 0;
            p->unk28 = 0x3C000;
            p->unk30 = 0x3C000;
            p->unk38 = 0;
            p->unk3A = 0;
            p->unk3C = 0;
        }
    }
}

// NON_MATCHING: one delay slot: the original copies the branch target's move, ours takes the li after the branch
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_80044314);
#else
extern s16 D_80091DD8[];
extern SVECTOR D_800B5840;
extern s32 D_800B56AC;
extern s16 D_800B605C;
extern s32 D_800B61CC;
extern s32 func_80028A48(VECTOR *a, VECTOR *b);
void func_80047CD4();

typedef struct {
    VECTOR pos;
    SVECTOR pts[8];
    SVECTOR rot[8];
    s32 owner;
    s16 unk94[8];
    s16 unkA4[8];
    s16 unkB4[8];
    s16 unkC4[8];
    s16 unkD4[8];
    s16 unkE4[8];
} Unk80044314;

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
} Unk80044314_T;

void func_80044314(void) {
    Unk80044314_T *t = (Unk80044314_T *)D_801F80B0[3]->vals;
    Unk80044314 *p = (Unk80044314 *)D_800B604C->vals;
    DVECTOR sxy;
    SVECTOR v = { 0, 0, 0x10 };
    s16 drawn = 0;
    u16 i;
    u16 dist;
    s16 c;
    u16 tile;
    TexWords *tex;
    s32 size;
    POLY_FT4 *prim;

    if ((u32)((u8 *)D_800B63AC - D_800B6334) > 0xD57F) {
        goto kill;
    }
    if (D_800B613C == 7) {
        return;
    }
    PushMatrix();
    D_800B6574.vx = p->pos.vx - D_801981F4.vx;
    D_800B6574.vy = p->pos.vy - D_801981F4.vy;
    D_800B6574.vz = p->pos.vz - D_801981F4.vz;
    ApplyMatrix(&D_801981D4, &D_800B6574, &D_801CA274);
    SetRotMatrix(&D_801981D4);
    func_80084978(&D_801981D4, &D_801CA274);
    SetTransMatrix(&D_801981D4);
    prim = D_800B63AC;
    i = 7;
    do {
        if (p->unkE4[i] != 2) {
            D_800B61CC = RotTransPers(&p->pts[i], (s32 *)&sxy, &D_800B5CFC, &D_800B642C) * 4;
            if (!(D_800B642C & 0xFFFFE000) && D_800B61CC > 0x40 && D_800B61CC < 0x8000) {
                size = 0x5000 / D_800B61CC;
                prim->x2 = prim->x0 = sxy.vx - size;
                prim->y1 = prim->y0 = sxy.vy - size;
                prim->x3 = prim->x1 = sxy.vx + size;
                prim->y2 = prim->y3 = sxy.vy + size;
                if (p->unkE4[i] == 0) {
                    tile = 0x25A;
                    if (p->unkD4[i]-- < 5) {
                        tile = 0x25B;
                    }
                    if (p->unkD4[i] == 0) {
                        p->unkD4[i] = func_80074910(20) + 10;
                        if (p->unkD4[i] == 10) {
                            p->unkC4[i] = 100;
                            p->unkA4[i] = func_80074910(16) + 0x30;
                            p->unkB4[i] = 1;
                        }
                    }
                    if (p->unkB4[i] != 0) {
                        tile = ((i + (D_800B56AC >> 1)) & 3) + 0x25C;
                    }
                } else {
                    tile = func_80074910(4) + 0x25C;
                }
                if (D_800B61A4->unkE != 0) {
                    tile = 0x272;
                }
                tex = (TexWords *)&D_8018CDD4[tile];
                *(u32 *)&prim->u0 = *(u32 *)tex;
                *(u32 *)&prim->u1 = *(u32 *)((u8 *)tex + 0xC);
                *(u16 *)&prim->u2 = tex->uv2;
                *(u16 *)&prim->u3 = tex->uv3;
                SetPolyFT4(prim);
                SetShadeTex(prim, 1);
                if (p->unkE4[i] != 0) {
                    func_80047CD4(p->unkB4[i] >> 4, prim);
                    AddPrim(D_800B62CC + ((D_800B61CC - 0x40) >> 5), prim++);
                    size = size * (func_80074910(0x400) + 0xDAC) >> 12;
                    prim->x2 = prim->x0 = sxy.vx - size;
                    prim->y1 = prim->y0 = sxy.vy - size;
                    prim->x3 = prim->x1 = sxy.vx + size;
                    prim->y2 = prim->y3 = sxy.vy + size;
                    func_80047CD4(func_80074910(4), prim);
                    tex = (TexWords *)&D_8018CDD4[D_80091DD8[func_80074910(5)]];
                    *(u32 *)&prim->u0 = *(u32 *)tex;
                    *(u32 *)&prim->u1 = *(u32 *)((u8 *)tex + 0x10);
                    *(u16 *)&prim->u2 = tex->uv2;
                    *(u16 *)&prim->u3 = tex->uv3;
                    SetPolyFT4(prim);
                    c = func_80074910(0x30) + 0x80;
                    prim->r0 = c;
                    prim->g0 = c;
                    prim->b0 = c;
                    SetSemiTrans(prim, 1);
                    AddPrim(D_800B62CC + (((D_800B61CC - 0x40) >> 5) - 1), prim++);
                } else {
                    AddPrim(D_800B62CC + ((D_800B61CC - 0x40) >> 5), prim++);
                }
                drawn = -1;
            }
        }
    } while (i--);
    D_800B63AC = prim;
    PopMatrix();
    if (drawn == 0) {
        if (D_800B604C->unk2C++ < 3) {
            return;
        }
    kill:
        func_8004DCC4(p->owner);
        func_800728A4();
        return;
    }
    D_800B604C->unk2C = 0;
    i = 7;
    do {
        D_801F76D0.vx = p->pts[i].vx + p->pos.vx;
        D_801F76D0.vz = p->pts[i].vz + p->pos.vz;
        p->pts[i].vy = p->unkB4[i] + func_80028BF0(&D_801F76D0);
        if (p->unkE4[i] != 0) {
            p->pts[i].vx += func_80074910(0x20) - 0x10;
            p->pts[i].vz += func_80074910(0x20) - 0x10;
            if (p->unkE4[i] == 1) {
                p->unkB4[i] += p->unkA4[i] * D_800B56A2;
                if (p->unkA4[i] > -0x40) {
                    p->unkA4[i] -= D_800B56A2;
                }
                if (p->unkB4[i] < 0) {
                    p->unkB4[i] = 0;
                    p->unkE4[i] = 2;
                }
            }
        } else {
            if (D_800B605C != 0 && func_80028A48(&D_801F76D0, &D_801FA648) < D_800B605C) {
                p->unkD4[i] = 0x400;
                p->unkE4[i] = 1;
                p->unkA4[i] = func_80074910(0x20) + 0x20;
                p->owner = 0;
            }
            if (D_800B5DD4 != 0 && func_80028A48(&D_801F76D0, &D_801981F4) > D_800B5DD4) {
                func_8004DCC4(p->owner);
                p->owner = 0;
                p->unkD4[i] = 0x400;
                p->unkE4[i] = 1;
                p->unkA4[i] = func_80074910(0x20) + 0x20;
                p->owner = 0;
            }
            dist = func_80028A48(&t->pos, &D_801F76D0);
            if (p->unkB4[i] == 0) {
                if (dist < 0x4B0) {
                    p->unkC4[i] = 100;
                    p->unkA4[i] = func_80074910(16) + 0x30;
                    p->unkB4[i] = 4;
                }
            } else {
                p->rot[i].vy += 0x20;
                func_8002827C(&p->rot[i], &v, &p->pts[i], &p->pts[i]);
                if (p->unkC4[i]-- > 0) {
                    p->unkB4[i] += p->unkA4[i];
                    p->unkA4[i] -= 3;
                    if (p->unkA4[i] < 0) {
                        p->unkA4[i] = 0;
                    }
                } else {
                    p->unkB4[i] = func_8002881C(p->unkB4[i], 0, 8);
                }
            }
        }
    } while (i--);
}
#endif

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5840);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5848);

typedef struct {
    u8 pad0[0x90];
    s32 unk90;
} Unk80044C04;

void func_80044C04(void) {
    func_8004DCC4(((Unk80044C04 *)D_800B604C->vals)->unk90);
}

typedef struct {
    VECTOR pos;
    SVECTOR pts[8];
    SVECTOR rot[8];
    u8 *owner;
    s16 unk94[8];
    s16 unkA4[8];
    s16 unkB4[8];
    s16 unkC4[8];
    s16 unkD4[8];
    s16 unkE4[8];
} Unk80044C38;

void func_80044314(void);

void func_80044C38(s16 x, s16 z, u8 *owner) {
    struct Task *t;
    Unk80044C38 *d;
    s16 i;

    if (D_800B61A4->unk6 < 0xB38) {
        return;
    }
    t = (struct Task *)func_800724C4(func_80044314, 0x31, 4);
    if (t == NULL) {
        return;
    }
    owner[4] = 0;
    t->cleanup = func_80044C04;
    d = (Unk80044C38 *)t->vals;
    d->owner = owner;
    d->pos.vx = x << 9;
    d->pos.vz = z << 9;
    d->pos.vy = 0x40;
    i = 7;
    do {
        d->pts[i].vx = func_80074910(0x200);
        d->pts[i].vz = func_80074910(0x200);
        d->unkE4[i] = 0;
        if ((s16)func_80074910(2)) {
            d->unkB4[i] = 0;
            d->unkA4[i] = 0;
        } else {
            d->unkB4[i] = func_80074910(0x400);
            d->unkA4[i] = 0;
        }
        D_801F76D0.vx = d->pts[i].vx + d->pos.vx;
        D_801F76D0.vz = d->pts[i].vz + d->pos.vz;
        d->pts[i].vy = func_80028BF0(&D_801F76D0) + 0x40;
        d->rot[i].vx = 0;
        d->rot[i].vy = func_80074910(0x1000);
        d->rot[i].vz = 0;
        d->unk94[i] = func_80074910(200);
        d->unkD4[i] = func_80074910(30) + 10;
    } while (i--);
}

typedef struct {
    u8 pad0[0xC];
    s16 unkC;
    u8 padE[2];
    VECTOR pos;
    u8 pad20[0x78];
    s32 unk98;
} Unk80044DE8;

void func_80044DE8(void) {
    Unk80044DE8 *d = (Unk80044DE8 *)D_800B604C->vals;

    if (func_80028A48(&d->pos, &D_800B659C->pos) > d->unkC) {
        func_8004DCC4(d->unk98);
        func_800728A4();
    }
}

typedef struct {
    u8 pad0[0x98];
    s32 unk98;
} Unk80044E4C;

void func_80044E4C(void) {
    func_8004DCC4(((Unk80044E4C *)D_800B604C->vals)->unk98);
}

typedef struct {
    u8 pad0[0x8];
    s16 unk8;
    u8 padA[0x2];
    s16 unkC;
    u8 padE[0x2];
    VECTOR pos;
    u8 pad20[0x2];
    s16 unk22;
    u8 pad24[0x74];
    s32 unk98;
} Unk80044E80;

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
    u8 pad20[4];
    s32 unk24;
} Unk80044E80_B;

extern u8 D_800B56E8[];
extern char D_800B5650[];

void func_80044E80(void) {
    SVECTOR rot;
    Unk80044E80 *p = (Unk80044E80 *)D_800B604C->vals;
    Unk80044E80_B *a;
    Unk80044E80_B *b;
    s16 s;

    if (D_801F80B0[8] == NULL || D_801F80B0[3] == NULL) {
        return;
    }
    a = (Unk80044E80_B *)D_801F80B0[8]->vals;
    b = (Unk80044E80_B *)D_801F80B0[3]->vals;
    p->unk22 += D_800B56A2 * 8;
    if ((s16)func_80020EEC(&p->pos) == 0) {
        if (func_80028A48(&p->pos, &D_801981F4) > 0x62C) {
            if (D_800B604C->unk2C++ > 2) {
                func_8004DCC4(p->unk98);
                func_800728A4();
            }
        }
        return;
    }
    D_800B604C->unk2C = 0;
    rot.vz = D_800B5F64 * 24;
    rot.vy = 0;
    rot.vx = 0;
    if (D_800B61F4 > 0) {
        if (D_800B66DC == 12) {
            s = 0x40000 / D_800B61F4;
        } else {
            s = 0x80000 / D_800B61F4;
        }
        if (D_800B613C != 7) {
            D_800B5A7C = D_800B61F4 >> 3;
            func_800758C0(D_800B66FC[0], D_800B66FC[1], func_80077DC8(D_800B5650), s * 125 >> 7, s * 75 >> 7, D_800B56E8, D_800B56D0);
            D_800B5A7C = D_800B61F4 >> 3;
            func_8005FA0C(D_801FAB74, D_800B66FC[0], D_800B66FC[1], &rot, s, D_800B56E8, D_800B56D0);
        }
    }
    if (func_80028A48(&p->pos, &b->pos) < 0x400) {
        func_80068200((s16)func_80074910(2) + 10, &p->pos);
        func_80068200(9, &p->pos);
        func_8006DE04(10000);
        if (D_800B61DC == 0) {
            a->unk24 += p->unk8 << 6;
        }
        if (p->unk98 != 0) {
            D_800B604C->cleanup = func_80044E4C;
            p->unkC = 0x3000;
            D_800B604C->func = func_80044DE8;
        } else {
            func_800728A4();
        }
    }
}

typedef struct {
    u8 pad0[8];
    s16 unk8;
    s16 padA;
    s16 unkC;
    s16 unkE;
    VECTOR unk10;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 pad26;
    s32 unk28;
    s32 pad2C;
    s32 unk30;
    s32 pad34;
    s16 unk38;
    s16 pad3A;
    s16 unk3C;
    u8 pad3E[0x3A];
    VECTOR unk78;
    u8 pad88[0x10];
    Unk800451B4Src *unk98;
    u8 pad9C[0x16];
    s16 unkB2;
} Unk800451B4;

void func_80044E80(void);

void func_800451B4(s32 x, s32 z, s32 c, s16 d) {
    Unk800451B4Src *src = (Unk800451B4Src *)c;
    struct Task *t;
    Unk800451B4 *p;

    t = func_80072768(D_801F80B0[3], func_80044E80, 0xC4);
    if (t != NULL) {
        if (src != NULL) {
            src->unk4 = 0;
        }
        p = (Unk800451B4 *)t->vals;
        t->flags = 0x31;
        p->unk98 = src;
        p->unk10.vx = x;
        p->unk78.vx = x;
        p->unk10.vz = z;
        p->unk78.vz = z;
        p->unk78.vy = p->unk10.vy = (s16)func_80028BF0(&p->unk10) + 200;
        p->unk22 = func_80074910(0x1000);
        p->unk20 = 0;
        p->unk24 = 0;
        p->unk28 = 0x12C000;
        p->unk30 = 0x12C000;
        p->unk38 = 0;
        p->unk3C = 0;
        p->unk8 = d;
        p->unkC = 0;
        p->unkE = 1;
    }
}

void func_800451B4(s32 x, s32 z, s32 c, s16 d);

void func_800452A4(s16 x, s16 z, s32 c, s16 d) {
    func_800451B4((x << 9) | 0x100, (z << 9) | 0x100, c, d);
}

s32 func_800452E0(void) {
    Unk800B659C *p = D_800B659C;
    s16 ax = ABS(p->unkA4);
    s16 az = ABS(p->unkA8);

    if (ax > az) {
        p->unkA8 = 0;
        if (p->unkA4 < 0) {
            return 0x400;
        }
        return 0xC00;
    }
    p->unkA4 = 0;
    return p->unkA8 < 0 ? 0x800 : 0;
}

typedef struct {
    u8 pad0[0xA4];
    s16 unkA4;
    s16 unkA6;
    s16 unkA8;
    u8 padAA[0x138];
    s16 unk1E2;
} Unk80045358;

void func_80045358(void) {
    Unk80045358 *p = (Unk80045358 *)D_800B659C;
    s16 ax = ABS(p->unkA4);
    s16 az = ABS(p->unkA8);

    if (ax > az) {
        p->unkA8 = 0;
        if (p->unkA4 < 0) {
            p->unkA4 = -0x800;
            p->unk1E2 = 0x400;
        } else {
            p->unkA4 = 0x800;
            p->unk1E2 = 0xC00;
        }
    } else {
        p->unkA4 = 0;
        if (p->unkA8 < 0) {
            p->unkA8 = -0x800;
            p->unk1E2 = 0x800;
        } else {
            p->unkA8 = 0x800;
            p->unk1E2 = 0;
        }
    }
}

extern u8 D_80092428[][4];
extern char *D_80092444[];
int abs(int);
void func_8005FFCC(void *p);
void func_8006BCF8(struct Task *parent, s32 arg1);

void func_80045410(void) {
    SVECTOR rot;
    Unk800451B4 *p = (Unk800451B4 *)D_800B604C->vals;
    Unk80044E80_B *b = (Unk80044E80_B *)D_801F80B0[3]->vals;
    s16 s;

    if ((u32)((u8 *)D_800B63AC - D_800B6334) > 0xD1BF) {
        func_8004DCC4(p->unk98);
        func_800728A4();
        return;
    }
    p->unk22 += D_800B56A2 * 8;
    if ((s16)func_80020EEC(&p->unk10) == 0) {
        if (func_80028A48(&p->unk10, &D_801981F4) > 0x5FA) {
            if (D_800B604C->unk2C++ > 2) {
                func_8004DCC4(p->unk98);
                func_800728A4();
            }
        }
        return;
    }
    D_800B604C->unk2C = 0;
    rot.vz = D_800B5F64 * 24;
    rot.vy = 0;
    rot.vx = 0;
    if (D_800B61F4 > 0 && D_800B61F4 < 6000) {
        if (D_800B66DC == 12) {
            s = 0x40000 / D_800B61F4;
        } else {
            s = 0x80000 / D_800B61F4;
        }
        if (D_800B613C != 7) {
            D_800B5A7C = D_800B61F4 >> 3;
            func_800758C0(D_800B66FC[0], D_800B66FC[1], func_80077DC8(D_80092444[p->unk8]), s * 125 >> 7, s * 75 >> 7, D_80092428[p->unk8], D_800B56D0);
            D_800B5A7C = D_800B61F4 >> 3;
            func_8005FA0C(D_801FAB74, D_800B66FC[0], D_800B66FC[1], &rot, s, D_80092428[p->unk8], D_800B56D0);
        }
    }
    if (abs(p->unk10.vy - b->pos.vy) < 400 && func_80028A48(&p->unk10, &b->pos) < 0x200) {
        func_80068200((s16)func_80074910(2) + 10, &p->unk10);
        p->unkC = 0x3000;
        switch (p->unk8) {
        case 0:
            D_800B61EC = 2;
            func_8006772C();
            (*(s16 *)&D_800B61AC)++;
            if (D_800B5D84 != 0) {
                D_800B5D84 = 0;
            }
            p->unkC = 0x3000;
            break;
        case 1:
            func_80068200((s16)func_80074910(2) + 9, &p->unk10);
            func_8006DE04(50000);
            break;
        case 2:
            func_8004206C();
            D_800B61EC = 2;
            func_8006772C();
            func_8006DE04(25000);
            func_8005FFCC(&D_800B659C->pos);
            D_800B659C->unk14C = 8;
            D_800B659C->unkF4[0] = -0x714 - (s16)func_80074910(40);
            D_800B659C->unkF4[3] = -0x714 - (s16)func_80074910(40);
            D_800B659C->unkF4[1] = -0x76C - (s16)func_80074910(40);
            D_800B659C->unkF4[2] = -0x76C - (s16)func_80074910(40);
            D_800B659C->unk1E2 = func_800452E0();
            if (D_800B66DC != 12) {
                func_8002276C();
            }
            func_80059F74(800, 100, &p->unk10);
            func_8006B2B4(&p->unk10, 240, 50);
            p->unkC = 0x200;
            break;
        case 3:
            func_8006DE04(10000);
            func_80041D04(0, 0, 0, p->unkB2);
            break;
        case 4:
            D_800B61EC = 2;
            func_8004206C();
            func_8006DE04(50000);
            D_800B659C->unk124 = 0x100;
            D_800B659C->unkF4[0] -= 0x2C8;
            D_800B659C->unkF4[3] -= 0x2C8;
            D_800B659C->unk60 = D_800B659C->unk60 * 375 >> 8;
            D_800B659C->unkA4 = D_800B659C->unkA4 * 375 >> 8;
            D_800B659C->unkA8 = D_800B659C->unkA8 * 375 >> 8;
            func_8006BCF8(D_801F80B0[3], 0x100);
            func_8006CB7C(D_801F80B0[3], 0x100);
            func_8006CD18(D_801F80B0[3], 0x20);
            func_8006BCF8(D_801F80B0[3], 0x100);
            break;
        case 5:
            D_800B61EC = 2;
            if (D_800B66DC != 12) {
                func_8002276C();
            }
            func_8006DE04(25000);
            func_8005FFCC(&D_800B659C->pos);
            func_8004206C();
            D_800B659C->unk14C = 8;
            D_800B659C->unkF4[0] = -0x714 - (s16)func_80074910(40);
            D_800B659C->unkF4[3] = -0x714 - (s16)func_80074910(40);
            D_800B659C->unkF4[1] = -0x76C - (s16)func_80074910(40);
            D_800B659C->unkF4[2] = -0x76C - (s16)func_80074910(40);
            func_80045358();
            D_800B659C->unk1E2 = func_800452E0();
            if (D_800B66DC != 12) {
                func_8002276C();
            }
            func_80059F74(800, 100, &p->unk10);
            func_8006B2B4(&p->unk10, 240, 50);
            p->unkC = 0x200;
            break;
        case 6:
            func_8006DE04(200000);
            if (D_800B5F4C < 9) {
                D_800B5F4C++;
            }
            func_800728A4();
            return;
        }
        D_800B604C->func = func_80044DE8;
    }
}

typedef struct {
    u8 *obj;
    s16 timer;
    s16 unk6;
    s16 unk8;
    s16 unkA;
} Unk80045B60;

extern s16 D_800B65C4;

void func_80045B60(void) {
    Unk80045B60 *p = (Unk80045B60 *)D_800B604C->vals;
    s16 dir;

    if (p->timer-- < 0) {
        func_8004DCC4((s32)p->obj);
        func_800728A4();
        return;
    }
    if (p->unk6 != 0) {
        return;
    }
    dir = ((D_800B65C4 + 0x200) & 0xFFF) / 1024;
    if (p->unkA == dir) {
        p->unk8++;
    } else {
        p->unk8 = 0;
        p->unkA = dir;
    }
    if (p->unk8 < 9) {
        return;
    }
    switch (p->unkA) {
    case 0:
        D_800B6374 = 0x15;
        break;
    case 1:
        D_800B6374 = 0x16;
        break;
    case 2:
        if ((s16)func_80074910(5) >= 4) {
            D_800B6374 = 0x17;
        }
        break;
    case 3:
        D_800B6374 = 0x14;
        break;
    }
    p->timer = 0x78;
    p->unk6 = -1;
}

void func_80045B60(void);

void func_80045CB4(s16 x, s16 z, u8 *obj) {
    VECTOR v;
    struct Task *t;
    Unk80045B60 *p;

    if (D_800B622C != 0 && D_801F8100 == NULL) {
        v.vx = (x << 9) + 0x100;
        v.vz = (z << 9) + 0x100;
        if (func_80028A48(&v, &D_800B659C->pos) < 0x17D1) {
            if (func_80028A48(&D_800B659C->pos, &D_801984F0[D_800B650C]) >= 0x2000) {
                t = func_80072374(func_80045B60, 0xC);
                if (t != NULL) {
                    p = (Unk80045B60 *)t->vals;
                    p->obj = obj;
                    p->timer = func_80074910(0x3C) + 0x78;
                    p->unk6 = 0;
                    p->unk8 = 0;
                    p->unkA = -1;
                    obj[4] = 0;
                }
            }
        }
    }
}

extern char *D_80092460[];

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
    u8 pad20[0x78];
    s32 unk98;
} Unk80045DAC;

void func_80045DAC(void) {
    VECTOR unused;
    u8 col[8];
    Unk80045DAC *p = (Unk80045DAC *)D_800B604C->vals;
    Unk80045DAC *t = (Unk80045DAC *)D_801F80B0[3]->vals;
    s16 a;
    s16 s;
    s16 h;

    if (D_800B61DC != 0) {
        func_8004DCC4(p->unk98);
        func_800728A4();
        return;
    }
    if (!(s16)func_80020EEC(&p->pos)) {
        return;
    }
    if (D_800B61CC > 32) {
        a = abs(D_80094174[(D_800B5F64 * 32) & 0xFFF]);
        col[0] = func_80071B7C(255, 50, a);
        col[1] = func_80071B7C(255, 255, a);
        col[2] = func_80071B7C(255, 0, a);
        s = 0x27D000 / D_800B61CC;
        h = (s * abs(D_80094174[(D_800B5F64 * 32 + 0x400) & 0xFFF])) >> 12;
        D_800B5A7C = D_800B61CC >> 3;
        func_800758C0(D_800B66FC[0], D_800B66FC[1], func_80077DC8(D_80092460[D_800936C4[D_800B64B4].unk8]), h, s / 2, D_800B56D0, col);
    }
    if (D_800B659C->unk14C < 8 && func_80028A48(&p->pos, &t->pos) < 0x800) {
        if (D_800B640C == D_800B64B4) {
            D_800B640C++;
            D_800B66DC = -1;
            D_800B6504 = D_800936C4[D_800B640C].unk0;
        }
        D_800B6554 = 0;
        D_800B5FB4 = 0;
        func_800728A4();
    }
}

void func_80045410(void);

void func_80046084(s16 x, s16 z, Unk800451B4Src *src, s16 type) {
    struct Task *t;
    Unk800451B4 *p;
    s16 kind = type;

    t = func_80072768(D_801F80B0[3], func_80045410, 0xC4);
    if (t != NULL) {
        if (src != NULL) {
            src->unk4 = 0;
        }
        t->flags = 0x31;
        p = (Unk800451B4 *)t->vals;
        p->unk98 = src;
        p->unk78.vx = p->unk10.vx = (x << 9) + 0x100;
        p->unk78.vz = p->unk10.vz = (z << 9) + 0x100;
        p->unk78.vy = p->unk10.vy = (s16)func_80028BF0(&p->unk10) + 200;
        p->unk22 = func_80074910(0x1000);
        p->unk20 = 0;
        p->unk24 = 0;
        p->unk28 = 0x12C000;
        p->unk30 = 0x12C000;
        p->unk38 = 0;
        p->unk3C = 0;
        if (type == 6 && D_800B5F4C == 9) {
            kind = 0;
        }
        p->unkB2 = kind >> 8;
        p->unk8 = kind & 0xFF;
        p->unkC = 0;
        p->unkE = 1;
    }
}

void func_80045DAC(void);

void func_800461D0(s16 x, s16 z, u8 *obj, s16 d) {
    struct Task *t;
    Unk800462E4 *p;

    if (D_800B61DC == 0) {
        if (D_800B5D74 != 0) {
            func_8005CC44(x, z, obj, d);
        } else if (D_800B650C == D_800B6294 + 1 && func_8003F5B0() == 0) {
            t = func_80072768(D_801F80B0[3], func_80045DAC, 0xC4);
            if (t != NULL) {
                obj[4] = 0;
                p = (Unk800462E4 *)t->vals;
                p->obj = obj;
                p->pos.vx = (x << 9) + 0x100;
                p->pos.vz = (z << 9) + 0x100;
                p->pos.vy = (s16)func_80028BF0(&p->pos) + 600;
            }
        }
    }
}

void func_800462E4(void) {
    Unk800462E4 *p = (Unk800462E4 *)D_800B604C->vals;

    func_80056E84();
    if (func_800210B8((void *)D_801FAB28[p->unk8], &p->pos, &p->unk20) == 0) {
        if (func_80028A48(&p->pos, &D_801981F4) >= 0x2001) {
            if (p->unk70 >= 0x79) {
                func_8004DCC4((s32)p->obj);
                D_800B604C->func = func_80054D3C;
            }
            func_800564EC(0, p);
            return;
        }
    } else {
        p->unk70 = 0;
    }
    p->unk70 += D_800B56A2;
    if (func_800564EC(D_800B61F4, p)) {
        func_800570A8(p);
    }
}

void func_800463F0(s16 x, s16 z, u8 *obj, s16 type) {
    s16 ang = ((type >> 8) << 9) + 0x400;
    struct Task *t = func_80072768(D_801F80B0[3], func_800462E4, 0xC4);
    Unk800462E4 *p;
    s32 y;

    if (t != NULL) {
        obj[4] = 0;
        t->flags = 0x21;
        p = (Unk800462E4 *)t->vals;
        p->obj = obj;
        p->start.vx = p->pos.vx = (x << 9) + 0x100;
        p->start.vz = p->pos.vz = (z << 9) + 0x100;
        y = (s16)func_80028BF0(&p->pos);
        p->unk8 = type & 0xFF;
        p->start.vy = p->pos.vy = y;
        p->unk22 = ang;
        p->unk20 = 0;
        p->unk24 = 0;
        p->unk38 = 0;
        p->unk3C = 0;
        p->unkC = 0;
        p->unkE = 4;
        func_8006B48C(p->unk8, p->unk28);
    }
}

extern struct Task *D_801F80BC;
typedef struct {
    u8 pad0[4];
    u8 unk4;
} Unk800464FC_Src;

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
    u8 pad3A[2];
    s16 unk3C;
    u8 pad3E[0x1A];
    s16 unk58;
    u8 pad5A[0x16];
    s16 unk70;
    s16 unk72;
    s16 unk74;
    u8 pad76[2];
    VECTOR unk78;
    s16 unk88;
    u8 pad8A[4];
    s16 unk8E;
    s16 unk90;
    s16 unk92;
    u8 pad94[4];
    Unk800464FC_Src *unk98;
    u8 pad9C[0x12];
    s16 unkAE;
    u8 padB0[0xC];
    s16 unkBC;
} Unk800464FC_Obj;

void func_80057F88();

void func_800464FC(s16 x, s16 z, Unk800464FC_Src *src, s16 b) {
    struct Task *t;
    Unk800464FC_Obj *o;
    s16 r;
    s16 h;

    r = ((b >> 8) << 9) + 0x400;
    D_801F76D0.vx = (x << 9) + 0x100;
    D_801F76D0.vz = (z << 9) + 0x100;
    if (func_80028A48(&D_801981F4, &D_801F76D0) < 0x2000) {
        return;
    }
    t = func_80072768(D_801F80BC, func_80057F88, 0xC4);
    if (t == NULL) {
        return;
    }
    src->unk4 = 0;
    o = (Unk800464FC_Obj *)t->vals;
    t->flags = 0x21;
    o->unk98 = src;
    o->unk78.vx = o->pos.vx = D_801F76D0.vx;
    o->unk78.vz = o->pos.vz = D_801F76D0.vz;
    o->unk78.vy = o->pos.vy = (s16)func_80028BF0(&o->pos);
    o->unk22 = r;
    o->unk20 = 0;
    o->unk24 = 0;
    o->unk58 = 0;
    h = func_80028BF0(&o->pos);
    o->unk8 = b & 0xFF;
    o->unkAE = o->pos.vy = h;
    o->unk38 = 0;
    o->unk3C = 0;
    o->unk70 = 0;
    o->unk88 = 0;
    o->unkC = 0;
    o->unkE = 1;
    o->unk72 = 0;
    o->unk74 = 0;
    o->unk8E = 0;
    o->unk90 = 0;
    o->unk92 = 0;
    o->unkBC = -1;
    func_8006B48C(o->unk8, o->unk28);
}

typedef struct {
    SVECTOR verts[9];
    VECTOR pos[3];
    VECTOR prev[3];
    SVECTOR rot[3];
    SVECTOR vel[3];
    s32 id;
} Unk8004667C;

extern u16 D_800B584C[];

s16 func_8004667C(Unk8004667C *p, s16 i) {
    s16 xy[4];
    SVECTOR *rot = &p->rot[i];
    u16 n;
    s16 row;
    s16 col;
    u16 *tex;

    if ((u32)((u8 *)D_800B5E0C - D_800B5D6C) > 0x10B7F) {
        return 0;
    }
    D_800B6574.vx = p->pos[i].vx - D_801981F4.vx;
    D_800B6574.vy = p->pos[i].vy - D_801981F4.vy;
    D_800B6574.vz = p->pos[i].vz - D_801981F4.vz;
    PushMatrix();
    ApplyMatrix(&D_801981D4, &D_800B6574, &D_801CA274);
    func_8002C880(rot, &D_801FA428);
    MulMatrix2(&D_801981D4, &D_801FA428);
    SetRotMatrix(&D_801FA428);
    func_80084978(&D_801FA428, &D_801CA274);
    SetTransMatrix(&D_801FA428);
    D_800B61CC = RotTransPers(&D_800B5A74, (s32 *)xy, &D_800B5CFC, &D_800B642C);
    if (D_800B61CC < 8 || D_800B61CC > 6000 || (D_800B642C & ~0x1FFF) || xy[0] < -0x50 || xy[0] > 0x190) {
        PopMatrix();
        return 0;
    }
    n = 0;
    for (row = 0; row < 2; row++) {
        col = 1;
        do {
            RotTransPers4(&p->verts[(s16)(col + row * 3) + 3], &p->verts[(s16)(col + row * 3) + 4], &p->verts[(s16)(col + row * 3) + 1], &p->verts[(s16)(col + row * 3)],
                          &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B642C);
            tex = (u16 *)(D_800B584C[n] + (s32)D_8018CDD4);
            *(u32 *)&((POLY_FT4 *)D_800B5E0C)->u0 = *(u32 *)&tex[0];
            *(u32 *)&((POLY_FT4 *)D_800B5E0C)->u1 = *(u32 *)&tex[2];
            *(u16 *)&((POLY_FT4 *)D_800B5E0C)->u2 = tex[4];
            *(u16 *)&((POLY_FT4 *)D_800B5E0C)->u3 = tex[5];
            n++;
            AddPrim(D_800B62CC + (D_800B61CC >> 3), D_800B5E0C++);
        } while (col--);
    }
    PopMatrix();
    return -1;
}

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B584C);

typedef struct {
    SVECTOR verts[9];
    VECTOR pos[3];
    VECTOR prev[3];
    SVECTOR rot[3];
    SVECTOR vel[3];
    s32 id;
} Unk8004699C;

s16 func_8004667C();
void func_8004DCC4(s32 arg);

void func_8004699C(void) {
    Unk8004699C *p = (Unk8004699C *)D_800B604C->vals;
    s16 alive = 0;
    s16 i;
    s16 j;
    s16 k;
    s16 n;
    s16 alive2;
    s16 y;

    if ((u32)((u8 *)D_800B5E0C - D_800B5D6C) > 0xA77F) {
        func_8004DCC4(p->id);
        func_800728A4();
        return;
    }
    k = 2;
    do {
        j = 2;
        do {
            n = k + j * 3;
            y = D_80094174[(k * 500 + j * 630 + (u16)D_800B5F64 * 16) & 0xFFE] >> 6;
            p->verts[n].vx = k * 64 - 64;
            p->verts[n].vz = j * 64 - 64;
            p->verts[n].vy = y;
        } while (j--);
    } while (k--);
    gteMIMefunc(p->rot, p->vel, 3, 0x1F400);
    i = 2;
    do {
        p->pos[i].vx += p->vel[i].vx >> 2;
        p->pos[i].vy += p->vel[i].vy >> 2;
        p->pos[i].vz += p->vel[i].vz >> 2;
        alive |= func_8004667C(p, i);
        if (p->pos[i].vy < (s16)func_80028BF0(&p->pos[i]) + 0x40) {
            p->vel[i].vy = func_80074910(0x20);
            p->pos[i].vx = p->prev[i].vx;
            p->pos[i].vz = p->prev[i].vz;
            p->vel[i].vz = -p->vel[i].vz >> 1;
            p->vel[i].vx = -p->vel[i].vx >> 1;
        }
        p->prev[i].vx = p->pos[i].vx;
        p->prev[i].vy = p->pos[i].vy;
        p->prev[i].vz = p->pos[i].vz;
    } while (i--);
    p->vel[func_80074910(3)].vy--;
    i = func_80074910(3);
    p->vel[i].vx = func_80074910(5) - 2 + p->vel[i].vx;
    p->vel[i].vz = func_80074910(5) - 2 + p->vel[i].vz;
    if (alive == 0) {
        if (D_800B604C->unk2C++ > 2) {
            func_8004DCC4(p->id);
            func_800728A4();
        }
    } else {
        D_800B604C->unk2C = 0;
    }
}

typedef struct {
    u8 pad0[0xD8];
    s32 unkD8;
} Unk80046CC8;

void func_80046CC8(void) {
    func_8004DCC4(((Unk80046CC8 *)D_800B604C->vals)->unkD8);
}

typedef struct {
    u8 pad0[0x48];
    VECTOR pos[3];
    u8 pad78[0x30];
    SVECTOR rot[3];
    SVECTOR vel[3];
    u8 *unkD8;
    s16 unkDC;
} Unk80046CFC;

void func_8004699C(void);

void func_80046CFC(s16 x, s16 z, u8 *owner) {
    struct Task *t = (struct Task *)func_800724C4(func_8004699C, 0x10, 4);
    Unk80046CFC *d;
    VECTOR pos;
    s16 i;

    if (t == NULL) {
        return;
    }
    if (owner != NULL) {
        owner[4] = 0;
    }
    t->cleanup = func_80046CC8;
    t->flags = 0x31;
    d = (Unk80046CFC *)t->vals;
    d->unkD8 = owner;
    d->unkDC = 20;
    pos.vx = x << 9;
    pos.vz = z << 9;
    pos.vy = (s16)func_80028BF0(&pos);
    i = 2;
    do {
        d->pos[i].vx = (s16)func_80074910(0x400) + pos.vx;
        d->pos[i].vy = (s16)func_80074910(0x200) + pos.vy;
        d->pos[i].vz = (s16)func_80074910(0x400) + pos.vz;
        d->vel[i].vx = func_80074910(0x80) - 0x40;
        d->vel[i].vy = func_80074910(0x40) - 0x20;
        d->vel[i].vz = func_80074910(0x80) - 0x40;
        d->rot[i].vx = func_80074910(0x1000);
        d->rot[i].vy = func_80074910(0x1000);
        d->rot[i].vz = func_80074910(0x1000);
    } while (i--);
}

typedef struct {
    SVECTOR pos[16];
    SVECTOR vel[16];
    s16 life[16];
    s16 spin[16];
} Unk80046E98;

typedef struct {
    u16 uv0;
    u16 clut;
    u16 uv1;
    u16 tpage;
    u16 uv2;
    u16 uv3;
    u8 padC[0x1C];
} Unk80046E98_Tex;

extern SVECTOR D_800B5854;
extern s16 D_800B61DC;

void func_80046E98(void) {
    Unk80046E98 *d = (Unk80046E98 *)D_800B604C->vals;
    POLY_FT4 *start = (POLY_FT4 *)D_800B63AC;
    POLY_FT4 *prim;
    s16 xy[4];
    SVECTOR base = D_800B5854;
    s16 n = 1;
    s16 i;

    if (D_800B61A4->unk12 != 0) {
        n = 16;
    }
    if ((u32)((u8 *)start - D_800B6334) < 0xD800 - n * 40) {
        i = n;
        while (i--) {
            d->vel[i].vy += d->life[i];
            func_8002827C(&d->vel[i], &base, (SVECTOR *)&D_80091BA8, &d->pos[i]);
            d->pos[i].vy = d->spin[i];
            if (D_800B61DC != 0) {
                d->spin[i] = func_8002881C(d->spin[i], 0, 150);
            }
        }
        SetRotMatrix((MATRIX *)&D_801981D4);
        func_80084978(&D_801FA428, &D_80091BA8);
        SetTransMatrix(&D_801FA428);
        prim = start;
        i = n;
        while (i--) {
            RotTransPers(&d->pos[i], (s32 *)xy, &D_800B5CFC, &D_800B642C);
            if ((D_800B642C & ~0x1FFF) == 0) {
                prim->x0 = prim->x2 = xy[0] - 16;
                prim->x1 = prim->x3 = xy[0] + 15;
                prim->y0 = prim->y1 = xy[1] - 16;
                prim->y2 = prim->y3 = xy[1] + 15;
                if (d->life[i] > 0) {
                    *(u32 *)&prim->u0 = ((TexWords *)D_8018CDD4)[636].uv0;
                    *(u32 *)&prim->u1 = ((TexWords *)D_8018CDD4)[636].uv1;
                    *(u16 *)&prim->u2 = ((TexWords *)D_8018CDD4)[636].uv2;
                    *(u16 *)&prim->u3 = ((TexWords *)D_8018CDD4)[636].uv3;
                } else {
                    *(u16 *)&prim->u1 = ((Unk80046E98_Tex *)D_8018CDD4)[636].uv0;
                    *(u16 *)&prim->u0 = ((Unk80046E98_Tex *)D_8018CDD4)[636].uv1;
                    *(u16 *)&prim->u3 = ((Unk80046E98_Tex *)D_8018CDD4)[636].uv2;
                    *(u16 *)&prim->u2 = ((Unk80046E98_Tex *)D_8018CDD4)[636].uv3;
                    prim->tpage = ((Unk80046E98_Tex *)D_8018CDD4)[636].tpage;
                    prim->clut = ((Unk80046E98_Tex *)D_8018CDD4)[636].clut;
                }
                SetPolyFT4(start);
                SetSemiTrans(start, 1);
                SetShadeTex(start, 1);
                AddPrim(D_800B62CC + 1021, prim++);
                start++;
            }
        }
        D_800B63AC = (u8 *)start;
    }
}

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5854);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B585C);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5864);

typedef struct {
    u8 pad0[0x80];
    SVECTOR unk80[16];
    s16 unk100[16];
    s16 unk120[16];
    s16 unk140[16];
} Unk800471C8;

void func_80046E98(void);

void func_800471C8(void) {
    struct Task *t = func_80072374(func_80046E98, 0x160);
    Unk800471C8 *p;
    s16 i;
    s16 r;

    if (t != NULL) {
        p = (Unk800471C8 *)t->vals;
        i = 15;
        do {
            r = func_80074910(0x1000);
            p->unk100[i] = func_80071B7C(1, 4, r);
            p->unk140[i] = func_80071B7C(6, 8, r);
            if ((s16)func_80074910(2) != 0) {
                p->unk100[i] = -p->unk100[i];
            }
            p->unk120[i] = func_80074910(6000) + 1500;
            p->unk80[i].vx = 0;
            p->unk80[i].vy = func_80074910(0x1000);
            p->unk80[i].vz = 0;
        } while (i--);
    }
}

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
    u8 pad20[0xCE];
    s16 unkEE;
} Unk800472C4;

extern void *D_801FAB60;
extern void *D_801FAB64;
extern u16 D_800B60A4;
extern u8 D_800B56D4[];
extern u8 D_800B56E8[];
extern u8 D_800B56EC[];
extern u8 D_800B56FC[];
extern VECTOR D_800B86D0;
extern s16 D_80094174[];

#define PAD (*(volatile s32 *)&D_800B6228)

extern u8 D_800B63FC[];
extern u16 D_800972FE;
extern char D_80092474[][2];
extern char D_800B585C[];
extern char D_800B5864[];
extern char D_800B55A0[];
extern s16 D_800B65DC;
extern s16 D_800B65FC;
extern s16 D_800B628C;
extern s16 D_800B64B4;
extern s16 D_800B5FB4;

void func_800472C4(void) {
    u8 area;
    SVECTOR rot;
    CVECTOR col;
    s16 i;
    s16 x;
    s16 y;
    s32 a;
    s16 next;
    u16 id;

    area = D_800B62C4[((((Unk800472C4 *)D_800B659C)->pos.vx >> 12) & 0x3F) + ((((Unk800472C4 *)D_800B659C)->pos.vz >> 6) & 0x1FC0)].unk5;
    col.r = D_800B63FC[0] >> 1;
    col.g = D_800B63FC[1] >> 1;
    col.b = D_800B63FC[2] >> 1;
    if (D_800B5D0C == 5 || D_800B61DC != 0) {
        return;
    }
    if (D_80097302 & PAD) {
        if ((D_800972FA & PAD) && D_800B65DC < 276) {
            D_800B65DC += 4;
        }
        if ((D_800972F8 & PAD) && D_800B65DC > 44) {
            D_800B65DC -= 4;
        }
        if ((D_800972F4[0] & PAD) && D_800B65FC > 48) {
            D_800B65FC -= 4;
        }
        if ((D_800972F4[1] & PAD) && D_800B65FC < 200) {
            D_800B65FC += 4;
        }
    }
    if (D_800972FE & PAD) {
        if ((D_800972FA & PAD) && D_800B628C < 1600) {
            D_800B628C += 100;
        }
        if ((D_800972F8 & PAD) && D_800B628C > 100) {
            D_800B628C -= 100;
        }
    }
    if (D_800B66DC == 5 || D_801F80B0[8] == NULL) {
        return;
    }
    if (((Unk800472C4 *)D_801F80B0[8]->vals)->unkEE != 0 && D_800B650C != D_800B6294 + 1) {
        return;
    }
    rot.vx = 0;
    rot.vy = 0x800;
    D_800B5A7C = 2;
    rot.vz = -D_800B60A4;
    func_8005FA0C(D_801FAB60, D_800B65DC, D_800B65FC, &rot, D_800B628C, D_800B56E8, D_800B56D0);
    if (D_800B571A != 0) {
        i = 4;
        do {
            a = i * 300;
            x = (D_80094174[(rot.vz - a) & 0xFFF] * 5 >> 9) + D_800B65DC;
            a -= 0x400;
            y = (D_80094174[(rot.vz - a) & 0xFFF] * 5 >> 9) + D_800B65FC;
            func_800758C0(x, y, D_80092474[i], 0x600, 0x200, D_800B56D8, D_800B56E4);
        } while (i--);
    } else {
        D_800B5A7C = 2;
        x = (D_80094174[rot.vz & 0xFFF] * 5 >> 9) + D_800B65DC;
        y = (D_80094174[(rot.vz + 0x400) & 0xFFF] * 5 >> 9) + D_800B65FC;
        func_800758C0(x, y, func_80077DC8(D_800B55A0), 0x600, 0x200, D_800B56FC, D_800B56E4);
    }
    D_800B5A7C = 2;
    rot.vz = D_800B60A4;
    func_8005FA0C(D_801FAB74, D_800B65DC, D_800B65FC, &rot, D_800B628C, D_800B56E8, D_800B56D0);
    rot.vy = 0;
    if (D_800B650C != D_800B6294 + 1 || func_8003F5B0()) {
        D_800B6594.vx = 0;
        D_800B6594.vy = 0;
        if (func_8003F5B0()) {
            if (D_800B571A != 0) {
                func_800758C0(40, 100, D_800B585C, 0x400, 0x200, D_800B56D8, D_800B56D0);
            }
            i = 3;
            do {
                if (D_801CA298[i] != 0) {
                    if (D_800B571A != 0) {
                        func_8007633C(40, 120, D_800B6204[i], 0x400, 0x200, D_800B56D8, D_800B56D0);
                    }
                    D_800B65C4 = rot.vz = D_800B60A4 + func_80028648(&((Unk800472C4 *)D_800B659C)->pos, &((Unk800472C4 *)((struct Task *)D_801CA298[i])->vals)->pos);
                    func_8005FA0C(D_801FAB64, D_800B65DC, D_800B65FC, &rot, D_800B628C + 100, D_800B56D8, D_800B56D8);
                }
            } while (i--);
        } else {
            if (D_800B571A != 0) {
                func_800758C0(40, 100, D_800B5864, 0x400, 0x200, D_800B56D8, D_800B56D0);
                func_8007633C(40, 120, D_800B650C - 1, 0x400, 0x200, D_800B56D8, D_800B56D0);
            }
            D_800B5A7C = 2;
            D_800B65C4 = rot.vz = D_800B60A4 + func_80028648(&((Unk800472C4 *)D_800B659C)->pos, &D_801984F0[D_800B650C]);
            func_8005FA0C(D_801FAB64, D_800B65DC, D_800B65FC, &rot, D_800B628C + 100, D_800B56D8, D_800B56D8);
        }
    } else {
        D_800B5A7C = 2;
        D_800B65C4 = rot.vz = D_800B60A4 + func_80028648(&((Unk800472C4 *)D_800B659C)->pos, &D_800B86D0);
        if (D_800B5F64 & 8) {
            func_8005FA0C(D_801FAB64, D_800B65DC, D_800B65FC, &rot, D_800B628C + 100, D_800B56D4, D_800B56D0);
        }
        if (func_80028A48(&((Unk800472C4 *)D_800B659C)->pos, &D_800B86D0) < 0x400 && D_800B640C == D_800B64B4) {
            next = D_800B640C + 1;
            id = D_800936C4[next].unk0;
            D_800B640C = next;
            D_800B66DC = -1;
            D_800B6554 = 0;
            D_800B5FB4 = 0;
            D_800B6504 = id;
        }
    }
    if (area != 0xFF && D_801FA448[area].vz != 0) {
        D_800B5A7C = 2;
        rot.vz = D_800B60A4 + func_80028648(&((Unk800472C4 *)D_800B659C)->pos, &D_801FA448[area]);
        func_8005FA0C(D_801FAB64, D_800B65DC, D_800B65FC, &rot, D_800B628C, D_800B56EC, D_800B56D0);
    }
    D_800B5A7C = 0;
}

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80087A40);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80087AC8);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80087AE4);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80087AF4);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80087B04);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80087B08);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80090DD4);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80090E14);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091254);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800915D0);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800915D4);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800915D8);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800915DC);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800915F4);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800915FC);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009166C);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091674);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800916E4);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091708);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091738);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009178C);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091798);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800917F0);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091800);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091814);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091844);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091850);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091860);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091870);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091880);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009188C);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091898);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800918A4);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800918B0);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800918BC);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800918C8);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800918D8);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800918E8);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800918F8);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091908);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091918);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091924);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091930);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009193C);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009194C);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091958);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009196C);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091978);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091988);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091994);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800919A4);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800919B8);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800919C4);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800919DC);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800919F4);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091A14);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091A28);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091A3C);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091A48);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091A5C);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091A70);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091A84);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091A90);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091AA0);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091AB0);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091AC8);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091AD8);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091AE8);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091AF8);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091B14);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091B28);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091B38);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091B48);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091B5C);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091B68);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091B74);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091B80);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091B8C);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091B98);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091BA8);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091BB8);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091BBC);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091BC0);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091BD4);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091CA8);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091CAC);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091CB0);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091CB4);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091DD8);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091DE4);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091DE8);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091E04);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091E0C);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091E20);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091E54);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091E70);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091E98);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091F08);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091FDC);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800920A0);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80092164);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80092238);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800922B8);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80092330);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800923A8);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800923C4);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800923E0);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800923E8);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800923F0);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80092400);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80092408);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80092428);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80092444);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80092460);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80092474);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80092480);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80092484);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800924CC);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800924D0);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80092530);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80092594);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800925F8);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009265C);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800926C0);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800928CC);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800928D0);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800928D4);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800929B0);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80092B1C);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80092C88);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80092DF4);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80092F60);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80093024);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80093078);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009315C);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800931FC);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80093284);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009330C);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009332C);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80093340);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80093368);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80093394);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800933B4);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800933C8);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800933F0);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009341C);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800934A4);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009352C);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800935B4);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009363C);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800936C4);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800936C8);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800936CC);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800936DC);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80093784);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800937C4);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800937C8);
