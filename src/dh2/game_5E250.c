#include "common.h"
#include "psyq/libapi.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "psyq/stdio.h"
#include "psyq/strings.h"
#include "task.h"
#include "dh2/dh2.h"
#include "dh2/map.h"
#include "dh2/texture.h"
#include "dh2/unk_801F7548.h"
#include "dh2/vec.h"
#include "dh2/game_types.h"
#include "dh2/game.h"
#include "dh2/engine/sound.h"
#include "dh2/engine/system.h"
#include "dh2/game_3DE84.h"
#include "dh2/game_46C30.h"
#include "dh2/game_5E250.h"
#include "dh2/gfx/matrix.h"
#include "dh2/gfx/transform.h"
#include "dh2/ui/results.h"
#include "dh2/ui/text.h"

extern Unk8003BA6C_Task *func_8007307C(void (*fn)(), s16 flags, s16 size);
void func_8005F3B0(char *name, s16 n);
void func_8005F2D8(s16 port);

INCLUDE_RODATA("asm/dh2/nonmatchings/game_5E250", D_800888F4);

typedef struct {
    SVECTOR pos;
    u8 pad8[4];
    SVECTOR v[9][5];
} Unk8005E250;

s16 func_8005E250(Unk8005E250 *obj, s16 dstep, s16 step, s16 y) {
    s16 i;
    s16 j;
    s16 k;
    s16 r;
    s16 prev;
    s32 x;
    s32 z;

    for (i = 0; i < 5; i++) {
        r = i * 250 + 0x80;
        j = 8;
        do {
            k = j;
            if (j == 8) {
                k = 0;
            }
            k *= 2;
            r -= 0x20;
            x = D_800982E4[(k * 0x200) & 0xFFF] * r;
            z = D_800982E4[(k * 0x200 + 0x400) & 0xFFF] * r;
            obj->v[j][i].vx = (x >> 12) + obj->pos.vx;
            obj->v[j][i].vz = (z >> 12) + obj->pos.vz;
            obj->v[j][i].vy = y + func_800754C8(0x40);
        } while (j-- != 0);
        prev = y;
        y -= step;
        step += dstep;
    }
    return prev;
}

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad6;
    s16 unk8;
    u8 padA[2];
    SVECTOR pts[9][5];
    u8 pad174[2];
    s16 unk176;
    s16 unk178;
    s16 unk17A;
    s16 unk17C;
    s16 unk17E;
} Unk8005E6F4;

typedef struct {
    u32 uv0;
    u32 uv1;
    u16 uv2;
    u16 unkA;
    u16 uv3;
    u16 unkE;
    u8 pad10[0x14];
    u32 uv1c;
    u8 pad28[0x14];
} TexWords;

// NON_MATCHING: register choice, 3 instructions
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh2/nonmatchings/game_5E250", func_8005E3EC);
#else
void func_8005E3EC(void) {
    Unk8005E6F4 *d = (Unk8005E6F4 *)D_800B6DE0->vals;
    POLY_FT4 *prim = D_800B7140;
    s16 alive = 0;
    s16 i;
    s16 j;
    s32 otz;

    if ((u8 *)prim - D_800B70A8 > 0xD2FF) {
        func_8007345C();
        return;
    }
    if (d->unk176 != 0) {
        if (func_8005E250((Unk8005E250 *)d, d->unk178, 0, d->unk17A) < d->unk17C) {
            d->unk176 = 0;
        } else {
            d->unk178 += D_800B639E * 8;
        }
    }
    SetRotMatrix(&D_80169F78);
    SetTransMatrix(&D_80169F78);
    j = 0x3E;
    j -= D_800B6CC8 & 0x1F;
    D_8015EB78[15].v0 = j;
    D_8015EB78[15].v1b = j;
    D_8015EB78[15].v1c = j;
    D_8015EB78[15].v1 = j;
    D_8015EB78[15].v3 = D_8015EB78[15].v2 = j + 0x1F;
    j = 3;
    do {
        i = 7;
        do {
            otz = RotTransPers4(&d->pts[i][j], &d->pts[i + 1][j], &d->pts[i + 1][j + 1], &d->pts[i][j + 1], (s32 *)&prim->x0, (s32 *)&prim->x1, (s32 *)&prim->x3, (s32 *)&prim->x2, &D_800B6A90, &D_800B7198);
            D_800B6F30 = otz;
            if (otz > 0x20 && !(D_800B7198 & ~0x1FFF) && otz < 0xBE8) {
                *(u32 *)&prim->u0 = ((TexWords *)D_8015EB78)[15].uv0;
                *(u32 *)&prim->u1 = ((TexWords *)D_8015EB78)[15].uv1c;
                *(u16 *)&prim->u2 = ((TexWords *)D_8015EB78)[15].uv2;
                *(u16 *)&prim->u3 = ((TexWords *)D_8015EB78)[15].uv3;
                SetPolyFT4(prim);
                alive = -1;
                SetShadeTex(prim, 0);
                prim->r0 = 0x20;
                prim->g0 = 0x20;
                prim->b0 = 0x20;
                SetSemiTrans(prim, 1);
                AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim++);
            }
        } while (i--);
    } while (j--);
    D_800B7140 = prim;
    if (alive != 0) {
        d->unk17E = 0;
    } else if (d->unk17E++ > 60) {
        func_8007345C();
    }
}
#endif

extern void func_8005E3EC();

void func_8005E6F4(Unk80048064 *f) {
    struct Task *t = (struct Task *)func_8007307C(func_8005E3EC, 0x10, 0x180);
    Unk8005E6F4 *d;

    if (t == NULL) {
        return;
    }
    d = (Unk8005E6F4 *)t->vals;
    func_8003E6F4((Unk8004D4A0 *)f, &D_800B72E8);
    d->x = D_800B72E8.vx;
    d->y = D_800B72E8.vy;
    d->z = D_800B72E8.vz;
    d->unk17E = 0;
    d->unk17A = d->y;
    func_8003EB60(&D_800B72E8);
    d->unk17C = D_800B72E8.vy;
    d->unk176 = -1;
    d->unk178 = 0x40;
    func_8005E250((Unk8005E250 *)d, 0x40, 0x40, d->unk17A);
    d->unk8 = 0;
    D_8015EB3C.unk2 = 0;
    D_8015EB3C.unk4 = 0;
    D_8015EB3C.unk6 = 0x400;
    D_8015EB3C.unk8 = 0x35;
    D_8015EB3C.task = t;
    D_8015EB3C.id = t->id;
    D_8015EB3C.unk24 = 1;
    func_80066B70(&D_8015EB3C, (s32)func_80066168);
}

int func_8005E828(int a, int b, int c) {
    int t;

    if (b <= 0) {
        t = (b * c) >> 12;
    } else {
        t = b >> 2;
    }
    return a + t;
}

typedef struct {
    SVECTOR pos;
    SVECTOR p[12];
    s32 unk68;
    s32 size[12];
    s32 stretch[12];
    s16 stretchSpeed[12];
    s16 angle[12];
    s16 spin[12];
    s16 life[12];
    s16 unk12C[24];
    s16 decay[12];
    s16 fade;
} Unk8005E84C;

void func_8005E84C(void) {
    Unk8005E84C *d = (Unk8005E84C *)D_800B6DE0->vals;
    SVECTOR unused;
    s16 sxy[2];
    POLY_FT4 *p;
    s32 dx;
    s32 dz;
    s32 sx;
    s32 sz;
    s32 dist;
    s32 a;
    s16 done = -1;
    s16 r;
    s16 i;
    u8 c;

    if ((u8 *)D_800B7140 - D_800B70A8 > 0xD61F) {
        goto kill;
    }
    PushMatrix();
    SetRotMatrix(&D_80169F78);
    SetTransMatrix(&D_80169F78);
    p = (POLY_FT4 *)D_800B7140;
    i = 11;
    do {
        D_800B6F30 = RotTransPers(&d->p[i], (s32 *)sxy, &D_800B6A90, &D_800B7198);
        if (D_800B6F30 >= 0x20 && sxy[1] >= -100 && sxy[1] <= 300 && sxy[0] >= -160 && sxy[0] <= 480) {
            d->life[i] -= d->decay[i];
            if (d->life[i] < 0) {
                r = func_800754C8(0x1000);
                d->stretchSpeed[i] = func_80072734(3000, 0x100, r);
                d->stretch[i] = func_80072734(0x4000, 0x1000, r);
                d->decay[i] = func_80072734(20, 4, r);
                d->life[i] = func_800754C8(0x40) + 0x40;
                d->angle[i] = 0xB00 - func_800754C8(0x200);
                d->spin[i] = func_800754C8(0x10) - 8;
                d->size[i] = func_80072734(40, 80, r);
                a = i * 341;
                dist = func_80072734(0, 200, r);
                d->p[i].vx = d->pos.vx + ((D_800982E4[a] * dist) >> 12);
                d->p[i].vy = d->pos.vy;
                d->p[i].vz = d->pos.vz + ((D_800982E4[(a + 0x400) & 0xFFF] * dist) >> 12);
            }
            d->stretch[i] += d->stretchSpeed[i];
            d->angle[i] += d->spin[i];
            sx = D_800982E4[d->angle[i] & 0xFFF] * d->size[i];
            sz = D_800982E4[(d->angle[i] + 0x400) & 0xFFF] * d->size[i];
            dx = (sx >> 12) * D_800B71C0 / D_800B6F30;
            dz = (sz >> 12) * D_800B71C0 / D_800B6F30;
            p->y0 = func_8005E828(sxy[1], dx, d->stretch[i]);
            p->y1 = func_8005E828(sxy[1], dz, d->stretch[i]);
            p->y2 = func_8005E828(sxy[1], -dz, d->stretch[i]);
            p->y3 = func_8005E828(sxy[1], -dx, d->stretch[i]);
            p->x0 = sxy[0] - dz;
            p->x1 = sxy[0] + dx;
            p->x2 = sxy[0] - dx;
            p->x3 = sxy[0] + dz;
            *(u32 *)&p->u0 = *(u32 *)&D_8015EB78[21].u0;
            *(u32 *)&p->u1 = ((TexWords *)D_8015EB78)[21].uv1c;
            *(u16 *)&p->u2 = ((TexWords *)D_8015EB78)[21].uv2;
            *(u16 *)&p->u3 = ((TexWords *)D_8015EB78)[21].uv3;
            SetPolyFT4(p);
            SetShadeTex(p, 1);
            SetSemiTrans(p, 1);
            c = (d->life[i] * d->fade) >> 12;
            SetShadeTex(p, 0);
            p->r0 = c;
            p->g0 = c;
            p->b0 = c;
            done = 0;
            if (D_800B6F30 > 0x40) {
                AddPrim(D_800B7018 + ((D_800B6F30 - 0x40) >> 3), p++);
            }
        }
    } while (i--);
    D_800B7140 = p;
    PopMatrix();
    d->fade -= D_800B639E * 16;
    if (d->fade < 0) {
        done = -1;
    }
    if (done) {
    kill:
        func_8007345C();
    }
}

typedef struct {
    SVECTOR origin;
    SVECTOR pos[12];
    s16 unk68;
    s32 unk6C[12];
    s32 unk9C[12];
    s16 unkCC[12];
    s16 unkE4[12];
    s16 unkFC[12];
    s16 unk114[12];
    u8 pad12C[0x30];
    s16 unk15C[12];
    s16 unk174;
} Unk8005EDB8;

void func_8005E84C();

void func_8005EDB8(SVECTOR *pos) {
    Unk8003BA6C_Task *task;
    Unk8005EDB8 *d;
    s16 i;
    s16 t;
    s16 r;
    s16 ang;

    task = func_8007307C(func_8005E84C, 0x10, 0x17C);
    if (task == NULL) {
        return;
    }
    i = 11;
    d = (Unk8005EDB8 *)task->data;
    d->origin.vx = pos->vx;
    d->origin.vy = pos->vy;
    d->origin.vz = pos->vz;
    d->unk174 = 0x1000;
    do {
        if (i < 4) {
            t = func_800754C8(0x400);
        } else {
            t = func_800754C8(3000) + 0x400;
        }
        d->unk9C[i] = func_80072734(0x1000, 0x1000, t);
        d->unkCC[i] = func_80072734(1500, 0x200, t);
        d->unk15C[i] = func_80072734(0x20, 8, t);
        d->unk6C[i] = func_80072734(80, 120, t);
        ang = i * 0x155;
        r = func_80072734(0, 500, t);
        d->pos[i].vx = pos->vx + ((D_800982E4[ang] * r) >> 12);
        d->pos[i].vy = pos->vy;
        d->pos[i].vz = pos->vz + ((D_800982E4[(ang + 0x400) & 0xFFF] * r) >> 12);
        d->unkE4[i] = func_800754C8(800) + 100;
        d->unkFC[i] = func_800754C8(8) + 16;
        d->unk114[i] = 10;
        if ((s16)func_800754C8(2)) {
            d->unkFC[i] = -d->unkFC[i];
        }
    } while (i--);
    d->unk68 = 0xFF;
}

extern long D_800B6F60;
extern long D_800B6F68;
extern long D_800B6F70;
extern long D_800B6F78;
extern long D_800B7098;
extern long D_800B70A0;
extern long D_800B70B0;
extern long D_800B70C0;

void func_8005F00C(void) {
    StopPAD();
    func_8001EB30();
    func_8007FD1C();
    D_800B6F60 = OpenEvent(0xF4000001, 0x0004, 0x2000, NULL);
    D_800B6F68 = OpenEvent(0xF4000001, 0x8000, 0x2000, NULL);
    D_800B6F70 = OpenEvent(0xF4000001, 0x0100, 0x2000, NULL);
    D_800B6F78 = OpenEvent(0xF4000001, 0x2000, 0x2000, NULL);
    D_800B7098 = OpenEvent(0xF0000011, 0x0004, 0x2000, NULL);
    D_800B70A0 = OpenEvent(0xF0000011, 0x8000, 0x2000, NULL);
    D_800B70B0 = OpenEvent(0xF0000011, 0x0100, 0x2000, NULL);
    D_800B70C0 = OpenEvent(0xF0000011, 0x2000, 0x2000, NULL);
    EnableEvent(D_800B6F60);
    EnableEvent(D_800B6F68);
    EnableEvent(D_800B6F70);
    EnableEvent(D_800B6F78);
    EnableEvent(D_800B7098);
    EnableEvent(D_800B70A0);
    EnableEvent(D_800B70B0);
    EnableEvent(D_800B70C0);
    StartCARD();
    func_8007FFB4();
    _bu_init();
    _card_auto(0);
    StartPAD();
    func_8001EA84();
}

s32 func_8005F1EC(void) {
    while (1) {
        if (TestEvent(D_800B6F60) == 1) {
            return 0;
        }
        if (TestEvent(D_800B6F68) == 1) {
            return 1;
        }
        if (TestEvent(D_800B6F70) == 1) {
            return 2;
        }
        if (TestEvent(D_800B6F78) == 1) {
            return 3;
        }
    }
}

s32 func_8005F26C(s16 chan) {
    if (_card_info(chan) == 0) {
        return 2;
    }
    return func_8005F1EC();
}

extern s32 D_8009739C[];

s32 func_8005F2A0(s32 i) {
    return D_8009739C[i];
}

extern s32 D_80097368[];

s32 func_8005F2BC(s32 i) {
    return D_80097368[i];
}

typedef struct {
    char name[8];
    s32 chan;
} McPort;

struct DIRENTRY {
    char name[20];
    s32 attr;
    s32 size;
    struct DIRENTRY *next;
    s32 head;
    char system[4];
};

extern McPort D_80097350[2];

extern char *strcat(char *, char *);
extern struct DIRENTRY *firstfile(char *name, struct DIRENTRY *dir);
extern struct DIRENTRY *nextfile(struct DIRENTRY *dir);

void func_8005F2D8(s16 port) {
    struct DIRENTRY de;
    char path[128];
    s16 n = 0;

    strcpy(path, D_80097350[port].name);
    strcat(path, ":*");
    if (firstfile(path, &de) != NULL) {
        do {
            strcpy(D_801F92B8[n], de.name);
            D_801F92B8[n][12] = 0;
            n++;
        } while (nextfile(&de) != NULL);
    }
    D_801F92B8[n][0] = 0;
}

INCLUDE_SDATA("asm/dh2/nonmatchings/game_5E250", D_800B6690);

extern char D_800B6690[];

char *func_8005F4E4(s16 n);

void func_8005F3B0(char *name, s16 n) {
    char buf[128];

    strcpy(buf, func_8005F4E4(n));
    strcat(buf, D_800B6690);
    strcat(buf, name);
    delete(buf);
}

u8 func_8005F40C(u8 *p, s32 n) {
    u8 sum = 0;

    while (n--) {
        sum ^= *p++;
    }
    return sum;
}

s16 func_8005F440(u8 *p, s32 n, u8 *out) {
    u8 *q = p;
    s32 i = 0;

    while (n > 0x400) {
        out[i] = func_8005F40C(q, 0x400);
        i++;
        n -= 0x400;
        q += 0x400;
    }
    if (n > 0) {
        out[i] = func_8005F40C(q, n);
        i++;
    }
    return i;
}

extern char D_800888F4[];

char *func_8005F4E4(s16 n) {
    s32 st[2];
    s32 a;
    s32 b;

    st[0] = func_8005F26C(D_80097350[0].chan);
    st[1] = func_8005F26C(D_80097350[1].chan);
    a = func_8005F2A0(st[0]);
    b = func_8005F2A0(st[1]);
    printf(D_800888F4, a, b);
    if (n < 2) {
        if (n >= 0) {
            if (st[n] == 0 || st[n] == 3) {
                return D_80097350[n].name;
            }
            return NULL;
        }
    }
    if (st[0] == 0 || st[0] == 3) {
        return D_80097350[0].name;
    }
    if (st[1] == 0 || st[1] == 3) {
        return D_80097350[1].name;
    }
    return NULL;
}

/* First 0x200 bytes of a save: what the memory card screen shows. */
typedef struct {
    char magic[2];
    u8 type;
    u8 blocks;
    char title[64];
    u8 pad44[28];
    u8 clut[32];
    u8 icon[3][128];
} SaveFile;

typedef struct {
    s32 size;
    u8 sum[0xFC];
} SaveHeader;

extern SaveFile D_801F90A8;
extern u8 D_800971B0[];
extern u8 D_800971D0[];
extern u8 D_80097250[];
extern u8 D_800972D0[];

s32 func_8005F604(char *name, u8 *data, s32 size, s16 slot) {
    char path[128];
    SaveHeader hdr;
    u8 *src = data;
    char *dir;
    s32 fd;
    s32 n;
    u32 len;
    SaveFile *f;

    dir = func_8005F4E4(slot);
    if (dir == NULL) {
        return 1;
    }
    strcpy(path, dir);
    strcat(path, D_800B6690);
    strcat(path, name);
    printf("SAVING %s\n", path);
    func_8005F3B0(name, slot);
    f = &D_801F90A8;
    f->magic[0] = 'S';
    f->magic[1] = 'C';
    f->type = 0x13;
    strcpy(f->title, "DH2 LEV ");
    strcat(f->title, name);
    memcpy(f->clut, D_800971B0, 32);
    memcpy(f->icon[0], D_800972D0, 128);
    memcpy(f->icon[1], D_800971D0, 128);
    memcpy(f->icon[2], D_80097250, 128);
    printf("Length %d\n", size + 0x300);
    len = size + 0x300;
    len = len / 0x2000 * 0x2000;
    printf("Rounded %d\n", len + 0x2000);
    len = (len + 0x2000) / 0x2000;
    f->blocks = len;
    printf("slots %d\n", len);
    hdr.size = size;
    func_8005F440(src, size, hdr.sum);
    fd = open(path, 2);
    if (fd >= 0) {
        close(fd);
        printf("read only\n");
        return 4;
    }
    fd = open(path, (f->blocks << 16) | 0x200);
    if (fd == -1) {
        printf("can't create\n");
        return 2;
    }
    close(fd);
    fd = open(path, 2);
    if (fd == -1) {
        return 3;
    }
    n = write(fd, f, 0x200);
    printf("written %d\n", n);
    if (n != 0x200) {
        close(fd);
        func_8005F3B0(name, slot);
        return 9;
    }
    n = write(fd, &hdr, 0x100);
    printf("and %d\n", n);
    if (n != 0x100) {
        close(fd);
        printf("Miswriten header\n");
        func_8005F3B0(name, slot);
        return 11;
    }
    size = (size / 128) * 128 + 0x80;
    n = write(fd, src, size);
    printf("then %d\n", n);
    if (n != size) {
        close(fd);
        printf("Miswriten 1st\n");
        func_8005F3B0(name, slot);
        return 10;
    }
    close(fd);
    return 0;
}

extern s32 D_800B7360;

s32 func_8005FBB0(char *name, u8 *dst, s16 slot) {
    char path[128];
    u8 sum[32];
    SaveHeader hdr;
    char *dir;
    s32 fd;
    s32 size;
    s16 n;
    s16 i;

    dir = func_8005F4E4(slot);
    if (dir == NULL) {
        return 1;
    }
    strcpy(path, dir);
    strcat(path, D_800B6690);
    strcat(path, name);
    fd = open(path, 1);
    if (fd < 0) {
        return 3;
    }
    D_800B72F0 = read(fd, &D_801F90A8, 0x200);
    if (D_800B72F0 != 0x200) {
        close(fd);
        return 6;
    }
    D_800B72F0 = read(fd, &hdr, 0x100);
    if (D_800B72F0 != 0x100) {
        close(fd);
        return 8;
    }
    size = hdr.size;
    D_800B7360 = size;
    size += 0x80;
    D_800B72F0 = read(fd, dst, size);
    if (D_800B72F0 != size) {
        close(fd);
        return 7;
    }
    close(fd);
    n = func_8005F440(dst, D_800B7360, sum);
    for (i = 0; i < n; i++) {
        if (sum[i] != hdr.sum[i]) {
            return 12;
        }
    }
    return 0;
}

typedef struct {
    SVECTOR pos;
    s16 velX;
    s16 velY;
    s16 velZ;
    s16 padE;
    s16 ang;
    s16 spin;
    u16 life;
} Unk8005FD68;

void func_8005FD68(void) {
    Unk8005FD68 *d = (Unk8005FD68 *)D_800B6DE0->vals;
    POLY_FT4 *q;
    s32 otz;
    s16 r;
    s32 s;
    s32 c;

    if ((u8 *)D_800B6B90 - (u8 *)D_800B6B28 <= 0x162D7) {
        SetRotMatrix(&D_80169F78);
        SetTransMatrix(&D_80169F78);
        otz = RotTransPers(&d->pos, (s32 *)&D_800B6B90->xy0, &D_800B6A90, &D_800B7198);
        D_800B6F30 = otz;
        if (otz >= 0x108 && otz <= 6000 && !(D_800B7198 & ~0x1FFF)) {
            r = D_800B71C0 * 12 / otz;
            if (r < 3) {
                r = 3;
            }
            s = D_800982E4[d->ang & 0xFFF] * r >> 12;
            c = D_800982E4[(d->ang + 0x400) & 0xFFF] * r >> 12;
            q = (POLY_FT4 *)D_800B6B90;
            *(u32 *)&q->u0 = *(u32 *)&D_8015EB78[8].u0;
            q->x1 = s + q->x0;
            q->y1 = c + q->y0;
            q->x2 = q->x0 - s;
            q->y2 = q->y0 - c;
            q->x3 = c + q->x0;
            q->y3 = q->y0 - s;
            q->x0 = q->x0 - c;
            q->y0 = s + q->y0;
            *(u32 *)&q->u1 = ((TexWords *)D_8015EB78)[8].uv1c;
            *(u16 *)&q->u2 = ((TexWords *)D_8015EB78)[8].uv2;
            *(u16 *)&q->u3 = ((TexWords *)D_8015EB78)[8].uv3;
            AddPrim(D_800B7018 + (otz >> 3) - 32, D_800B6B90++);
            d->pos.vx += d->velX * D_800B639E;
            d->pos.vy += d->velY * D_800B639E;
            d->pos.vz += d->velZ * D_800B639E;
            d->velY -= D_800B639E;
            d->ang += d->spin * D_800B639E;
            if (d->life-- != 0) {
                return;
            }
        }
    }
    func_8007345C();
}

typedef struct {
    s16 x, y, z;
    s16 pad6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 padE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
} Unk8006007C;

extern void func_8005FD68(void);

void func_8006007C(SVECTOR *pos) {
    struct Task *t = (struct Task *)func_8007307C(func_8005FD68, 0x10, 0x16);
    Unk8006007C *p;

    if (t != NULL) {
        p = (Unk8006007C *)t->vals;
        p->x = pos->vx;
        p->y = pos->vy;
        p->z = pos->vz;
        p->unkA = func_800754C8(8) + 16;
        p->unk8 = func_800754C8(8) - 4;
        p->unkC = func_800754C8(8) - 4;
        p->unk10 = 0;
        p->unk12 = func_800754C8(128) - 64;
        p->unk14 = 20;
    }
}

void func_80060130(SVECTOR *pos) {
    func_8002702C(&D_800B6C98, &D_801F9644);
    ApplyMatrix(&D_801F9644, &D_800B7398->unk38, &D_801F6C7C);
    D_800B72E8.vx = D_801F6C7C.vx + pos->vx;
    D_800B72E8.vy = D_801F6C7C.vy + pos->vy;
    D_800B72E8.vz = D_801F6C7C.vz + pos->vz;
    func_8006007C(&D_800B72E8);
}

typedef struct {
    SVECTOR unk0;
    SVECTOR unk8;
    SVECTOR unk10;
    SVECTOR unk18;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
    void *unk28;
    struct Task *unk2C;
    s32 unk30;
    s32 unk34;
    struct Task *unk38;
    s32 unk3C;
} Unk80060AEC;

void func_800601E4();

// NON_MATCHING: 14 lines, registers only
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh2/nonmatchings/game_5E250", func_800601E4);
#else
typedef struct {
    u32 uv0;
    u16 u1;
    u16 tpage0;
    u16 u2;
    u16 unkA;
    u16 u3;
    u16 unkE;
    u8 pad10[0x14];
    u32 uv1c;
    u8 pad28[0x14];
} TexWords5E250;

typedef struct {
    u8 pad0[0x10];
    u8 unk10;
    u8 unk11;
    u8 unk12;
} Unk80060AEC_Hit;

typedef struct {
    u8 pad0[0x268];
    s16 unk268;
} Unk80060AEC_Target;

void func_800601E4(void) {
    Unk80060AEC *d = (Unk80060AEC *)D_800B6DE0->vals;
    Unk80060AEC_Target *h = (Unk80060AEC_Target *)D_801F7540[2]->vals;
    SVECTOR a;
    SVECTOR b;
    POLY_FT4 *prim;
    POLY_FT4 *prev;
    s32 col;
    s16 s;
    s16 ang;

    if (D_801F7540[2] == NULL) {
        return;
    }
    if ((u8 *)D_800B7140 - D_800B70A8 > 0xD787) {
        goto kill;
    }
    func_80048B34(d, 0x80, 0x80, 0x200, 1);
    prim = D_800B7140;
    col = 200;
    SetRotMatrix(&D_80169F78);
    SetTransMatrix(&D_80169F78);
    if (d->unk20 != 0) {
        d->unk20--;
        D_800B6F30 = RotTransPers(&d->unk18, (s32 *)&prim->x0, &D_800B6A90, &D_800B7198);
        if (!(D_800B7198 & 0xFFFFE000) && D_800B6F30 > 8 && D_800B6F30 < 0x1770) {
            s32 sn;
            s32 cs;

            SetPolyFT4(prim);
            prim->r0 = col;
            prim->g0 = col;
            prim->b0 = col;
            SetShadeTex(prim, 1);
            s = (func_800754C8(0x20) + 0x20) * D_800B71C0 / D_800B6F30;
            *(u32 *)&prim->u0 = *(u32 *)&D_8015EB78[70].u0;
            *(u32 *)&prim->u1 = ((TexWords5E250 *)D_8015EB78)[70].uv1c;
            *(u16 *)&prim->u2 = ((TexWords5E250 *)D_8015EB78)[70].u2;
            *(u16 *)&prim->u3 = ((TexWords5E250 *)D_8015EB78)[70].u3;
            if (s > 0x40) {
                s = 0x40;
            }
            ang = func_800754C8(0x1000);
            sn = D_800982E4[ang & 0xFFF] * s >> 12;
            cs = D_800982E4[(ang + 0x400) & 0xFFF] * s >> 12;
            prim->x1 = sn + prim->x0;
            prim->y1 = cs + prim->y0;
            prim->x2 = prim->x0 - sn;
            prim->y2 = prim->y0 - cs;
            prim->x3 = cs + prim->x0;
            prim->y3 = prim->y0 - sn;
            prim->x0 = prim->x0 - cs;
            prim->y0 = sn + prim->y0;
            SetSemiTrans(prim, 1);
            AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim++);
        }
    }
    func_80025D44((s16 *)&d->unk0, (s16 *)&d->unk8, 0x200, (s16 *)&b);
    func_80025D44((s16 *)&d->unk0, (s16 *)&d->unk8, 0x200, (s16 *)&a);
    b.vy += 0x10;
    a.vy -= 0x10;
    D_800B6F30 = RotTransPers4(&d->unk0, &b, &a, &d->unk8, (s32 *)&prim->x0, (s32 *)&prim->x1, (s32 *)&prim->x2, (s32 *)&prim->x3, &D_800B6A90, &D_800B7198);
    if (!(D_800B7198 & 0xFFFFE000) && D_800B6F30 > 8 && D_800B6F30 < 0x1770) {
        SetPolyFT4(prim);
        SetSemiTrans(prim, 1);
        prim->r0 = col;
        prim->g0 = col;
        prim->b0 = col;
        *(u32 *)&prim->u0 = *(u32 *)&D_8015EB78[7].u0;
        *(u32 *)&prim->u1 = ((TexWords5E250 *)D_8015EB78)[7].uv1c;
        *(u16 *)&prim->u2 = ((TexWords5E250 *)D_8015EB78)[7].u2;
        *(u16 *)&prim->u3 = ((TexWords5E250 *)D_8015EB78)[7].u3;
        prev = prim;
        prim++;
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), prev);
        if (d->unk26 != -1) {
            s32 sn;
            s32 cs;
            s32 mx;
            s32 my;

            s = D_800B71C0 * 8 / D_800B6F30;
            if (s > 0x40) {
                s = 0x40;
            }
            prim->r0 = col;
            prim->g0 = col;
            prim->b0 = col;
            SetPolyFT4(prim);
            SetSemiTrans(prim, 1);
            *(u32 *)&prim->u0 = *(u32 *)&D_8015EB78[7].u0;
            *(u32 *)&prim->u1 = ((TexWords5E250 *)D_8015EB78)[7].uv1c;
            *(u16 *)&prim->u2 = ((TexWords5E250 *)D_8015EB78)[7].u2;
            *(u16 *)&prim->u3 = ((TexWords5E250 *)D_8015EB78)[7].u3;
            ang = func_800754C8(0x1000);
            sn = D_800982E4[ang] * s >> 12;
            cs = D_800982E4[(ang + 0x400) & 0xFFF] * s >> 12;
            mx = (prev->x1 + prev->x2) >> 1;
            my = (prev->y1 + prev->y2) >> 1;
            prim->x1 = mx + sn;
            prim->y1 = my + cs;
            prim->x2 = mx - sn;
            prim->y2 = my - cs;
            prim->x3 = mx + cs;
            prim->y3 = my - sn;
            prim->x0 = mx - cs;
            prim->y0 = my + sn;
            SetSemiTrans(prim, 1);
            AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim++);
        }
    }
    D_800B7140 = prim;
    d->unk0.vx += (d->unk10.vx << 1) * D_800B639E;
    d->unk0.vy += (d->unk10.vy << 1) * D_800B639E;
    d->unk0.vz += (d->unk10.vz << 1) * D_800B639E;
    d->unk8.vx += (d->unk10.vx << 1) * D_800B639E;
    d->unk8.vy += (d->unk10.vy << 1) * D_800B639E;
    d->unk8.vz += (d->unk10.vz << 1) * D_800B639E;
    if (d->unk26 > 0) {
        if (func_80077398(&d->unk0, &D_800B6E00) < 0x100 || d->unk22-- < 0) {
            h->unk268 = d->unk26;
            goto kill;
        }
    } else {
        d->unk22 -= 0x20;
    }
    if (d->unk24 == -1) {
        if (d->unk22 >= 0) {
            return;
        }
    } else {
        d->unk24 -= D_800B639E * 160;
        if (d->unk24 >= 0) {
            return;
        }
        if (d->unk28 != NULL) {
            if (d->unk2C->id == d->unk30) {
                ((Unk80060AEC_Hit *)d->unk28)->unk10 = 2;
                ((Unk80060AEC_Hit *)d->unk28)->unk12 = 0;
                ((Unk80060AEC_Hit *)d->unk28)->unk11 = 2;
            }
            func_8007345C();
            return;
        }
        if (d->unk34 != 0) {
            func_80048414(d->unk34);
            d->unk8.vx = d->unk0.vx;
            d->unk8.vy = d->unk0.vy;
            d->unk8.vz = d->unk0.vz;
            d->unk10.vx = -(d->unk10.vx * func_800754C8(0x1770)) >> 12;
            d->unk10.vy = -(d->unk10.vy * func_800754C8(0x1770)) >> 12;
            d->unk10.vz = -(d->unk10.vz * func_800754C8(0x1770)) >> 12;
            d->unk34 = 0;
            d->unk28 = NULL;
            d->unk26 = 0;
            d->unk24 = -1;
            d->unk22 = 0x100;
            d->unk0.vx += d->unk10.vx * 8;
            d->unk0.vy += d->unk10.vy * 8;
            d->unk0.vz += d->unk10.vz * 8;
            return;
        }
    }
kill:
    func_8007345C();
}
#endif

void func_80060AEC(SVECTOR *pos, SVECTOR *vel, struct Task *owner, s32 arg3, s16 arg4, s16 arg5, struct Task *arg6) {
    struct Task *t = (struct Task *)func_8007307C(func_800601E4, 3, 0x40);
    Unk80060AEC *d;

    if (t != NULL) {
        d = (Unk80060AEC *)t->vals;
        if (owner != NULL) {
            void *v = owner->vals;

            d->unk2C = owner;
            d->unk28 = v;
            d->unk30 = owner->id;
        } else {
            d->unk28 = NULL;
        }
        d->unk38 = arg6;
        if (arg6 != NULL) {
            d->unk3C = arg6->id;
        }
        d->unk26 = arg5;
        if (arg5 != -1) {
            d->unk20 = 1;
        } else {
            d->unk20 = 0;
        }
        d->unk22 = (arg5 > 0) ? 100 : 0xFF;
        d->unk34 = arg3;
        d->unk24 = arg4;
        d->unk8.vx = pos->vx;
        d->unk8.vy = pos->vy;
        d->unk8.vz = pos->vz;
        d->unk18.vx = pos->vx;
        d->unk18.vy = pos->vy;
        d->unk18.vz = pos->vz;
        d->unk10.vx = vel->vx;
        d->unk10.vy = vel->vy;
        d->unk10.vz = vel->vz;
        d->unk0.vx = pos->vx;
        d->unk0.vy = pos->vy;
        d->unk0.vz = pos->vz;
        d->unk0.vx += d->unk10.vx * 8;
        d->unk0.vy += d->unk10.vy * 8;
        d->unk0.vz += d->unk10.vz * 8;
        d->unk8.vx -= d->unk10.vx * 3;
        d->unk8.vy -= d->unk10.vy * 3;
        d->unk8.vz -= d->unk10.vz * 3;
    }
}

typedef struct {
    SVECTOR pts[20];
    SVECTOR vel[20];
    s16 unk140[20];
    s16 unk168[20];
    s16 unk190;
    s16 unk192;
    s16 unk194[20];
    s16 unk1BC[20];
    s32 unk1E4;
    s32 unk1E8;
} Unk80061130;

void func_80060CFC(void) {
    s16 sxy[2];
    Unk80061130 *d = (Unk80061130 *)D_800B6DE0->vals;
    POLY_FT4 *prim;
    POLY_FT4 *p;
    s32 otz;
    s16 size;
    s32 s;
    s32 c;
    s16 i;

    if ((u8 *)D_800B7140 - D_800B70A8 > 0xD4DF) {
        func_8007345C();
        return;
    }
    SetRotMatrix(&D_80169F78);
    SetTransMatrix(&D_80169F78);
    func_80048B34(d, 0x100, 0x100, 0x400, 1);
    prim = D_800B7140;
    i = 20;
    while (i--) {
        d->unk194[i] -= d->unk1BC[i] * D_800B639E;
        if (d->unk194[i] >= 0) {
            otz = RotTransPers(&d->pts[i], (s32 *)sxy, &D_800B6A90, &D_800B7198);
            D_800B6F30 = otz;
            if (!(D_800B7198 & 0xFFFE000) && otz > 8) {
                size = d->unk168[i] * D_800B71C0 / otz;
                s = (D_800982E4[(d->unk140[i] + 0x9CA) & 0xFFF] * size) >> 12;
                c = (D_800982E4[(d->unk140[i] + 0xDCA) & 0xFFF] * size) >> 12;
                p = (POLY_FT4 *)D_800B6B90;
                p->x1 = sxy[0] - s;
                p->y1 = c + sxy[1];
                p->x2 = s + sxy[0];
                p->y2 = sxy[1] - c;
                p->x3 = sxy[0] - c;
                p->y3 = sxy[1] - s;
                p->x0 = c + sxy[0];
                p->y0 = s + sxy[1];
                *(u32 *)&p->u0 = *(u32 *)&D_8015EB78[9].u0;
                *(u32 *)&p->u1 = ((TexWords *)D_8015EB78)[9].uv1c;
                *(u16 *)&p->u2 = ((TexWords *)D_8015EB78)[9].uv2;
                *(u16 *)&p->u3 = ((TexWords *)D_8015EB78)[9].uv3;
                AddPrim(D_800B7018 + (otz >> 3), D_800B6B90++);
            }
            d->pts[i].vx += d->vel[i].vx * D_800B639E;
            d->pts[i].vy += d->vel[i].vy * D_800B639E;
            d->pts[i].vz += d->vel[i].vz * D_800B639E;
            D_800B7140 = prim;
            d->unk168[i] = func_80025570(d->unk168[i], 0x20, 2);
        }
    }
    d->unk192 -= 0x20;
    if (d->unk190 == -1) {
        if (d->unk192 < 0) {
            func_8007345C();
        }
    } else {
        d->unk190 -= D_800B639E * 400;
        if (d->unk190 < 0) {
            if (d->unk1E4 != 0) {
                ((u8 *)d->unk1E4)[0x10] = 2;
                ((u8 *)d->unk1E4)[0x11] = 2;
            } else if (d->unk1E8 != 0) {
                func_80048414((void *)d->unk1E8);
            }
            d->unk190 = -1;
            d->unk192 = 0x80;
        }
    }
}

extern SVECTOR D_800B669C;

void func_80060CFC(void);

void func_80061130(SVECTOR *pos, SVECTOR *rot, s32 a, s32 b, s16 c) {
    struct Task *t;
    Unk80061130 *p;
    SVECTOR v;
    SVECTOR dir;
    s16 i;
    s16 k;

    t = func_8007307C(func_80060CFC, 3, 0x1F0);
    v = D_800B669C;
    if (t == NULL) {
        return;
    }
    p = (Unk80061130 *)t->vals;
    p->unk192 = 0xFF;
    p->unk1E4 = a;
    p->unk1E8 = b;
    p->unk190 = c;
    func_80025004(rot, &v, (SVECTOR *)&D_800B67D0, &dir);
    i = 19;
    do {
        (p->pts + i)->vx = pos->vx;
        (p->pts + i)->vy = pos->vy;
        (p->pts + i)->vz = pos->vz;
        func_800754C8(0x1000);
        (p->pts + i)->vx = pos->vx;
        (p->pts + i)->vy = pos->vy;
        (p->pts + i)->vz = pos->vz;
        k = 0x1000 - i * 0x98;
        p->vel[i].vx = (dir.vx * k) >> 12;
        p->vel[i].vy = (dir.vy * k) >> 12;
        p->vel[i].vz = (dir.vz * k) >> 12;
        p->unk194[i] = c;
        p->unk1BC[i] = (k * 25) >> 8;
        p->unk140[i] = func_800754C8(0x1000);
        p->unk168[i] = 8;
    } while (i--);
}

INCLUDE_SDATA("asm/dh2/nonmatchings/game_5E250", D_800B669C);

typedef struct {
    SVECTOR pos;
    SVECTOR vel;
    SVECTOR pts[32];
    s16 ang[32];
    s16 spin[32];
    s16 life[32];
    s16 n;
    s16 turn;
    s16 active;
    u8 pad1D6[10];
    s16 fade;
    s16 unk1E2;
} Unk80061314;

void func_80061F6C(Unk8002A35C *pos, s16 arg1);

void func_80061314(void) {
    Unk80061314 *d = (Unk80061314 *)D_800B6DE0->vals;
    POLY_FT4 *prim;
    POLY_FT4 *p;
    VECTOR unused;
    SVECTOR a;
    SVECTOR b;
    s16 done = -1;
    s16 i;
    s32 old;
    s16 shade;
    s16 z;
    s16 near;
    s16 far;
    s32 dx;
    s32 dy;
    s32 dx2;
    s32 dy2;

    SetRotMatrix(&D_80169F78);
    SetTransMatrix(&D_80169F78);
    i = 0;
    if (d->active != 0) {
        func_80048B34(d, 0x80, 0x80, 0x200, 1);
        d->pos.vx += (d->vel.vx << 1) * D_800B639E;
        d->pos.vy += (d->vel.vy << 1) * D_800B639E;
        d->pos.vz += (d->vel.vz << 1) * D_800B639E;
        if (d->n < 31) {
            (d->pts + d->n)->vx = d->pos.vx;
            (d->pts + d->n)->vy = d->pos.vy;
            (d->pts + d->n)->vz = d->pos.vz;
            d->ang[d->n] = d->turn;
            d->spin[d->n] = func_800754C8(0x30) + 0x10;
            d->life[d->n] = 0x80;
            d->turn += 0x100;
            d->n++;
        }
    }
    prim = (POLY_FT4 *)D_800B7140;
    p = prim;
    for (i = 0; i < d->n - 1; i++) {
        if (d->life[i] >= 0) {
            shade = d->life[i] / 2;
            d->life[i] -= D_800B639E * 4;
            D_800B6F30 = RotTransPers(&d->pts[i], (s32 *)&a, &D_800B6A90, &D_800B7198);
            z = RotTransPers(&d->pts[i + 1], (s32 *)&b, &D_800B6A90, &D_800B7198);
            if ((u8 *)D_800B7140 - D_800B70A8 <= 0xD7D7 && !(D_800B7198 & 0xFFFE000) && D_800B6F30 > 8) {
                SetPolyFT4(prim);
                SetSemiTrans(prim, 1);
                p->r0 = shade;
                p->g0 = shade;
                p->b0 = shade;
                near = (D_800B71C0 << 4) / D_800B6F30;
                dx = D_800982E4[(d->ang[i] + 0x9CA) & 0xFFF] * near >> 12;
                dy = D_800982E4[(d->ang[i] + 0xDCA) & 0xFFF] * near >> 12;
                far = (D_800B71C0 << 3) / z;
                p->x1 = a.vx - dx;
                p->y1 = a.vy - dy;
                p->x3 = dx + a.vx;
                p->y3 = dy + a.vy;
                dx2 = D_800982E4[(d->ang[i + 1] + 0x9CA) & 0xFFF] * far >> 12;
                dy2 = D_800982E4[(d->ang[i + 1] + 0xDCA) & 0xFFF] * far >> 12;
                p->x0 = b.vx - dx2;
                p->y0 = b.vy - dy2;
                p->x2 = dx2 + b.vx;
                p->y2 = dy2 + b.vy;
                *(u32 *)&p->u0 = *(u32 *)&D_8015EB78[51].u0;
                *(u32 *)&p->u1 = ((TexWords *)D_8015EB78)[51].uv1c;
                *(u16 *)&p->u2 = ((TexWords *)D_8015EB78)[51].uv2;
                *(u16 *)&p->u3 = ((TexWords *)D_8015EB78)[51].uv3;
                done = 0;
                prim++;
                AddPrim(D_800B7018 + (D_800B6F30 >> 3), p++);
            }
            d->ang[i] += d->spin[i];
        }
    }
    D_800B7140 = prim;
    d->fade -= 0x20;
    old = d->unk1E2;
    if (old == -1) {
        if (d->fade < 0) {
            d->active = 0;
            if (done != 0) {
                func_8007345C();
            }
        }
    } else {
        d->unk1E2 -= D_800B639E * 200;
        if (d->unk1E2 < D_800B639E * 200) {
            func_80061F6C((Unk8002A35C *)d, -1);
            d->unk1E2 = -1;
            d->fade = 0;
            d->active = 0;
        }
    }
}

typedef struct {
    SVECTOR pos;
    SVECTOR rot;
    SVECTOR start;
    u8 pad18[0xF8];
    s16 unk110;
    u8 pad112[0x3E];
    s16 unk150;
    u8 pad152[0x3E];
    s16 unk190;
    u8 pad192[0x3E];
    s16 unk1D0;
    s16 unk1D2;
    s16 unk1D4;
    u8 pad1D6[8];
    s16 unk1DE;
    s16 unk1E0;
    s16 unk1E2;
    void *unk1E4;
    s32 unk1E8;
    struct Task *unk1EC;
    s32 unk1F0;
} Unk800618D0;

extern void func_80061314();

void func_800618D0(SVECTOR *pos, SVECTOR *rot, struct Task *owner, s32 a3, s16 a4) {
    Unk8003BA6C_Task *t = func_8007307C(func_80061314, 3, 0x1F4);
    SVECTOR v = {0, 0, 100};
    Unk800618D0 *d;

    if (t == NULL) {
        return;
    }
    d = (Unk800618D0 *)t->data;
    d->unk1E0 = 0xFF;
    if (owner != NULL) {
        d->unk1E4 = owner->vals;
        d->unk1EC = owner;
        d->unk1F0 = owner->id;
    } else {
        d->unk1E4 = NULL;
    }
    d->unk1E8 = a3;
    if (d->unk1E4 == NULL && a3 == 0) {
        d->unk1E2 = -1;
    } else {
        d->unk1E2 = a4;
    }
    func_80025004(rot, &v, (SVECTOR *)&D_800B67D0, &d->rot);
    d->start.vx = pos->vx;
    d->start.vy = pos->vy;
    d->start.vz = pos->vz;
    d->pos.vx = pos->vx;
    d->pos.vy = pos->vy;
    d->pos.vz = pos->vz;
    d->unk110 = d->unk1D2;
    d->unk150 = 0x20;
    d->unk190 = 0x80;
    d->unk1D4 = -1;
    d->unk1D0 = 1;
    d->unk1DE = 1;
}

INCLUDE_SDATA("asm/dh2/nonmatchings/game_5E250", D_800B66AC);

void func_80061A44(void) {
    Unk80061F6C_Data *d = (Unk80061F6C_Data *)D_800B6DE0->vals;
    POLY_FT4 *prim;
    POLY_FT4 *p;
    s16 sxy[2];
    s32 otz;
    s32 shade;
    s16 z;
    s16 size;
    s16 a;
    s16 b;
    s16 r;
    u16 *tex;
    s32 dx;
    s32 dy;
    s32 s;
    s32 c;
    s16 i;
    s16 t;

    t = d->unk20C + 0x20;
    d->unk20C = t;
    if (d->unk208 < 0x200) {
        if (d->unk20E != 0) {
            func_80048B34(d, t * 2, t * 2, t * 4, 1);
        }
        func_800589F4((Unk80058DC4 *)d, t, 2);
    }
    prim = D_800B7140;
    SetRotMatrix(&D_80169F78);
    SetTransMatrix(&D_80169F78);
    otz = RotTransPers((SVECTOR *)d, (s32 *)sxy, &D_800B6A90, &D_800B7198);
    D_800B6F30 = otz;
    d->unk208 += 0x20;
    z = D_800B6F30;
    if (d->unk208 > 0x280) {
        func_8007345C();
        return;
    }
    if (otz > 0x40 && !(D_800B7198 & 0xFFFFE000) && (u8 *)D_800B7140 - D_800B70A8 < 0xD580) {
        D_800B6F30 = otz - 0x40;
        shade = 0x80;
        if (d->unk208 > 0x180) {
            shade = (u32)(0x280 - d->unk208) >> 1;
        }
        i = 15;
        p = prim;
        do {
            size = (d->velY[i] * D_800B71C0) / z;
            if (size > 0x40) {
                size = 0x40;
            }
            a = d->rotA[i];
            r = d->size[i];
            dx = (D_800982E4[a & 0xFFF] * r * 4) >> 16;
            dy = (D_800982E4[(a + 0x400) & 0xFFF] * r * 4) >> 16;
            p->x0 = (dx * D_800B71C0) / D_800B6F30 + sxy[0];
            p->y0 = (dy * D_800B71C0) / D_800B6F30 + sxy[1];
            b = d->rotB[i];
            s = (D_800982E4[b & 0xFFF] * size) >> 12;
            c = (D_800982E4[(b + 0x400) & 0xFFF] * size) >> 12;
            d->rotB[i] += d->spin[i];
            tex = (u16 *)&D_8015EB78[7];
            *(u32 *)&p->u0 = *(u32 *)tex;
            p->x1 = s + p->x0;
            p->y1 = c + p->y0;
            p->x2 = p->x0 - s;
            p->y2 = p->y0 - c;
            p->x3 = c + p->x0;
            p->y3 = p->y0 - s;
            p->x0 = p->x0 - c;
            p->y0 = s + p->y0;
            *(u32 *)&p->u1 = ((u32 *)tex)[9];
            *(u16 *)&p->u2 = tex[4];
            *(u16 *)&p->u3 = tex[6];
            SetPolyFT4(prim);
            SetShadeTex(prim, 0);
            p->r0 = shade;
            p->g0 = shade;
            p->b0 = shade;
            SetSemiTrans(prim, 1);
            AddPrim(D_800B7018 + (D_800B6F30 >> 3), p++);
            prim++;
            d->size[i] += d->life[i] * D_800B639E;
            d->velY[i] += d->velZ[i] * D_800B639E;
            if (d->life[i] != 0 && d->unk208 > 0x180) {
                d->life[i]--;
            }
        } while (i--);
        D_800B7140 = prim;
    }
}

void func_80061F6C(Unk8002A35C *pos, s16 arg1) {
    struct Task *t;
    Unk80061F6C_Data *d;
    Unk801F7548 *o;
    s16 i;

    t = (struct Task *)func_8007307C(func_80061A44, 3, 0x218);
    o = (Unk801F7548 *)D_801F7540[2]->vals;
    if (D_801F7540[2] != NULL && t != NULL) {
        d = (Unk80061F6C_Data *)t->vals;
        d->unk208 = 0;
        d->unk20C = 0x140;
        d->unk20E = arg1;
        d->x = pos->x;
        d->y = pos->y;
        d->z = pos->z;
        i = 15;
        D_800B6434 = 0x305F;
        do {
            d->size[i] = func_800754C8(0x10) + 0x10;
            d->rotA[i] = func_800754C8(0x1000);
            d->rotB[i] = func_800754C8(0x1000);
            d->spin[i] = func_800754C8(0x40) - 0x20;
            d->life[i] = func_800754C8(4) + 6;
            d->velX[i] = func_800754C8(0x40) - 0x20;
            d->velY[i] = func_800754C8(0x30) + 0x20;
            d->velZ[i] = func_800754C8(2) + 1;
        } while (i--);
        o->unk24E = func_800754C8(0x30) - 0x18;
        o->unk250 = func_800754C8(0x30) - 0x18;
        o->unk252 = func_800754C8(0x30) - 0x18;
        func_800658EC(0x3E);
    }
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 pad6[0x9A];
    SVECTOR unkA0;
    u8 padA8[0xEA];
    s16 unk192;
    u8 pad194[0x58];
    s16 unk1EC;
} Unk800621F0;

void func_800620F8(void) {
    Unk800621F0 *p = (Unk800621F0 *)D_800B6DE0->vals;
    s16 n = D_800B639E;

    while (n--) {
        func_80048B34(p, p->unk1EC, p->unk1EC >> 1, 0x800, 1);
        p->unk0 += p->unkA0.vx;
        p->unk2 += p->unkA0.vy;
        p->unk4 += p->unkA0.vz;
        func_800589F4((Unk80058DC4 *)p, p->unk1EC / 2, 4);
        p->unk1EC += 0x20;
        p->unk192--;
    }
    if (p->unk192 < 0) {
        func_8007345C();
    }
}

extern SVECTOR D_800B66AC;

void func_800620F8(void);

void func_800621F0(Unk8002A35C *pos) {
    struct Task *t;
    Unk800621F0 *p;
    SVECTOR v;
    SVECTOR unused;
    SVECTOR out;

    t = func_8007307C(func_800620F8, 3, 0x1F0);
    v = D_800B66AC;
    if (t != NULL) {
        p = (Unk800621F0 *)t->vals;
        p->unk192 = 0x30;
        func_80024B8C(pos, (Unk8002A35C *)&D_800B6E00, (Unk8002A35C *)&out);
        func_80025004(&out, &v, (SVECTOR *)&D_800B67D0, &p->unkA0);
        p->unk0 = D_800B6E00.vx;
        p->unk2 = D_800B6E00.vy;
        p->unk4 = D_800B6E00.vz;
        p->unk1EC = 0x200;
    }
}

s32 func_800622D4(void) {
    if (D_800B6B70 == 1 && (D_8009B468[11] & D_800B7258[0])) {
        return -1;
    }
    if (D_800B6B70 == 4) {
        if (D_8009B468[15] & D_800B7258[0]) {
            return -1;
        }
        if (D_8009B468[17] & D_800B7258[0]) {
            return -1;
        }
        if (D_8009B468[11] & D_800B725C) {
            return -1;
        }
    }
    if (D_800B6B70 == 2) {
        if (D_8009B468[12] & D_800B7258[0]) {
            return -1;
        }
        if (D_8009B468[13] & D_800B7258[0]) {
            return -1;
        }
        if (D_8009B468[11] & D_800B725C) {
            return -1;
        }
    }
    return 0;
}

INCLUDE_DATA("asm/dh2/nonmatchings/game_5E250", D_800971B0);

INCLUDE_DATA("asm/dh2/nonmatchings/game_5E250", D_800971D0);

INCLUDE_DATA("asm/dh2/nonmatchings/game_5E250", D_80097250);

INCLUDE_DATA("asm/dh2/nonmatchings/game_5E250", D_800972D0);

INCLUDE_DATA("asm/dh2/nonmatchings/game_5E250", D_80097350);

INCLUDE_DATA("asm/dh2/nonmatchings/game_5E250", D_80097358);

INCLUDE_DATA("asm/dh2/nonmatchings/game_5E250", D_8009735C);

INCLUDE_DATA("asm/dh2/nonmatchings/game_5E250", D_80097364);

INCLUDE_DATA("asm/dh2/nonmatchings/game_5E250", D_80097368);

INCLUDE_DATA("asm/dh2/nonmatchings/game_5E250", D_8009739C);
