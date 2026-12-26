#include "common.h"
#include "packed_prim.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "task.h"
#include "dh3/game_29F84.h"
#include "dh3/game_3B178.h"
#include "dh3/engine/exe_load.h"
#include "dh3/game_types.h"
#include "dh3/game.h"
#include "dh3/effect/particle.h"
#include "dh3/engine/cd_audio.h"
#include "dh3/engine/sound.h"
#include "dh3/engine/system.h"
#include "dh3/engine/volume.h"
#include "dh3/game_4C828.h"
#include "dh3/game_53BB8.h"
#include "dh3/game_6995C.h"
#include "dh3/game_6B424.h"
#include "dh3/game_6DE04.h"
#include "dh3/gfx/anim.h"
#include "dh3/gfx/draw.h"
#include "dh3/gfx/flat_poly.h"
#include "dh3/gfx/matrix.h"
#include "dh3/gfx/mesh.h"
#include "dh3/gfx/transform.h"
#include "dh3/level/level_end.h"
#include "dh3/level/level_setup.h"
#include "dh3/ui/menu.h"
#include "dh3/ui/results.h"
#include "dh3/ui/text.h"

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

typedef struct {
    u8 cells[256];
} MapBlock;

extern s16 D_800B5D74;
extern SVECTOR D_800B6594;

void func_8001F1DC(Unk8001F1DC *p) {
    Unk80092480 *m = &D_80092480[p->type];
    s16 n;
    s16 hit;
    s16 i;
    VECTOR unused;
    u8 c;
    s32 x;
    s32 z;

    if (D_800B5D74 != 0) {
        n = 1;
        do {
            hit = 0;
            i = 4;
            p->pos.vx = p->world.vx >> 5;
            p->pos.vy = p->world.vy >> 5;
            p->pos.vz = p->world.vz >> 5;
            while (i-- != 0 && hit == 0) {
                D_800B6594.vx = m->pts[i].vx;
                D_800B6594.vy = m->pts[i].vy;
                D_800B6594.vz = m->pts[i].vz;
                func_80028310(&p->rot, &D_800B6594, &p->pos, &p->probe[i]);
                x = (p->probe[i].vx & 0xFFF) >> 8;
                z = (p->probe[i].vz & 0xFFF) >> 8;
                c = ((MapBlock *)D_800B608C)[D_800B62C4[((p->probe[i].vx >> 12) & 0x3F) + ((p->probe[i].vz >> 6) & 0x1FC0)].unk6].cells[x + (z << 4)];
                if (c != 0) {
                    hit = func_8001EECC(c - 1, (Unk8001EECC *)p, i);
                }
            }
        } while (hit != 0 && n++ < 8);
    }
}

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

extern SVECTOR D_800B56C0;
extern VECTOR D_80087AE4;
extern VECTOR D_80087AF4;
extern s16 D_800B669C;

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
    SVECTOR v[4];
    u8 pad20[0x44];
} Unk800272DC_Stats;

extern s16 D_800B63BC;
extern SVECTOR D_800B5580;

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

extern SVECTOR D_800B5588;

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
