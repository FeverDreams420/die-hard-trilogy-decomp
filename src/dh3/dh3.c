#include "common.h"
#include "psyq/libspu.h"
#include "task.h"

typedef struct {
    s32 vx, vy, vz, pad;
} VECTOR;
typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;
typedef struct {
    u32 tag;
    u32 code[2];
} DR_MODE;

typedef struct {
    s32 unk0;
    s32 unk4;
    u8 unk8[0x10];
} Entry18;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
} Unk800B61A4;

INCLUDE_RODATA("asm/dh3/nonmatchings/dh3", D_80086BD4);

INCLUDE_RODATA("asm/dh3/nonmatchings/dh3", D_80086BD8);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B54E4);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B54E8);

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_8001E470);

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

extern struct Task *D_800B604C;
extern s32 *D_800B6464;
extern void *D_800B5E4C;
extern s32 *D_800B6344;
extern s32 *D_800B5D3C;
extern s32 D_800B6544;
extern s32 *D_800B62EC;
extern s32 D_800B5D04;
u32 func_80071BC8(void *data, s16 i);
void func_8004FF54(void);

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

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_8001E8D8);

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_8001EECC);

typedef struct {
    SVECTOR pts[5];
    s16 limit[3];
    u8 pad2E[0xA];
    s16 unk38;
    u8 pad3A[0xA];
    s16 step;
    u8 pad46[0x1E];
} Unk80092480;

extern Unk80092480 D_80092480[];

typedef struct {
    s16 h0;
    s16 h1;
    s16 h2;
    s16 h3;
    s16 unk8;
} Unk800B62C4_Cell;

typedef struct {
    u8 pad0[0x300];
    Unk800B62C4_Cell cells[1];
} Unk800B62C4_Block;

typedef struct {
    Unk800B62C4_Block *block;
    u8 pad4;
    u8 unk5;
    u8 unk6;
    u8 pad7;
} Unk800B62C4;

extern Unk800B62C4 *D_800B62C4;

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
extern u8 *D_800B608C;
void func_80028310(SVECTOR *rot, SVECTOR *v, VECTOR *base, VECTOR *out);
s16 func_8001EECC(s32 id, Unk8001F1DC *p, s16 i);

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
                    hit = func_8001EECC(c - 1, p, i);
                }
            } while (i-- != 0 && hit == 0);
        } while (hit != 0 && n++ < 8);
    }
}
#endif

extern void func_8007F2B4(void);
extern void func_8007F53C(void);
extern long OpenEvent(unsigned long desc, long spec, long mode, long (*func)());
extern long EnableEvent(long event);
extern long SetRCnt(unsigned long spec, unsigned short target, long mode);
extern long StartRCnt(unsigned long spec);
extern long D_800B617C;
extern s32 D_800B5F64;
extern s32 D_800B5F8C;
extern s16 D_800B56A2;
extern s16 D_800B6514;
long func_80026230();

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

extern s16 D_800B6514;
extern long D_800B617C;
extern void func_8007F2B4(void);
extern void func_8007F53C(void);
extern long CloseEvent(long event);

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
extern MATRIX D_801981D4;
extern SVECTOR D_800B6574;
extern SVECTOR D_800B5EAC;
extern VECTOR *ApplyMatrix(MATRIX *m, SVECTOR *v0, VECTOR *v1);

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

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_8001F55C);

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_8001F86C);

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_8001F9C0);

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_8001FAF4);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B54F0);

SVECTOR D_800B54FC = { 0, 320, -800, 0 };

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5504);

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_80020B40);

extern VECTOR D_801981F4;
extern VECTOR D_801CA274;
extern SVECTOR D_800B5A74;
extern s32 D_800B5CFC;
extern s32 D_800B642C;
extern s32 D_800B61CC;
extern s16 D_800B61F4;
extern s16 D_800B66FC[2];
extern void PushMatrix(void);
extern void PopMatrix(void);
extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);
extern MATRIX *func_80084978(MATRIX *m, VECTOR *v);
extern s32 RotTransPers(SVECTOR *v0, s32 *sxy, s32 *p, s32 *flag);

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

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_800210B8);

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

extern void *D_800B63AC;
extern u8 *D_800B6334;
extern MATRIX D_801F832C;
extern MATRIX D_801FA428;
extern s16 D_800B5A7C;
extern void (*D_80092330[])(Unk80021518_Face *f);
extern void func_80084EA8(s32 a, s32 b);
extern MATRIX *func_8002CA84(SVECTOR *r, MATRIX *m);
extern MATRIX *ScaleMatrix(MATRIX *m, VECTOR *v);
void func_80072E40(void);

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

extern VECTOR D_801981F4;
extern VECTOR D_801CA274;
extern MATRIX D_801FA428;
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

typedef struct {
    u8 pad[0x14];
    s32 unk14;
    s32 unk18;
} Unk80021854_Prim;

extern VECTOR D_80086BD8;
extern Unk800B61A4 *D_800B61A4;
extern void *D_800B63AC;
extern u8 *D_800B6334;
extern VECTOR D_801981F4;
extern SVECTOR D_800B6574;
extern MATRIX D_801981D4;
extern VECTOR D_801CA274;
extern s32 D_800B56AC;
extern MATRIX D_801FA428;
extern SVECTOR D_800B5A74;
extern s32 D_800B5CFC;
extern s32 D_800B642C;
extern s32 D_800B61CC;
extern void PushMatrix(void);
extern void PopMatrix(void);
extern VECTOR *ApplyMatrix(MATRIX *m, SVECTOR *v0, VECTOR *v1);
extern MATRIX *MulMatrix2(MATRIX *m0, MATRIX *m1);
extern MATRIX *ScaleMatrix(MATRIX *m, VECTOR *v);
extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);
extern s32 RotTransPers(SVECTOR *v0, s32 *sxy, s32 *p, s32 *flag);
extern MATRIX *func_8002C880(SVECTOR *r, MATRIX *m);
extern MATRIX *func_8002CA84(SVECTOR *r, MATRIX *m);
extern MATRIX *func_80084978(MATRIX *m, VECTOR *v);
extern void func_80038140(Unk80021854_Prim *p, s32 z);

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

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_80021AFC);

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
} Unk80021FC4_Src;

typedef struct {
    u8 pad0[0x1C];
    SVECTOR rot;
    SVECTOR vel;
    u8 pad2C[0x46];
    s16 unk72;
} Unk80021FC4;

extern struct Task *D_801F80BC;
extern SVECTOR D_800B6124;
void func_80028310(SVECTOR *rot, SVECTOR *v, VECTOR *base, VECTOR *out);
s32 func_80028BF0(void *p);
s32 func_8002881C(s32 value, s32 target, s32 step);
void func_8002924C(VECTOR *from, VECTOR *to, SVECTOR *rot);
void func_800221C8(void);

void func_80021FC4(void) {
    Unk80021FC4_Src *src = (Unk80021FC4_Src *)D_801F80BC->vals;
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

extern struct Task *D_801F80B0[];
extern struct Task *D_800B604C;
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

extern VECTOR D_801981F4;
extern SVECTOR D_800B5EAC;
extern SVECTOR D_800B6124;
void func_800221C8(void);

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

extern VECTOR *ApplyMatrix(MATRIX *m, SVECTOR *v0, VECTOR *v1);
extern SVECTOR D_800B6124;
extern VECTOR D_801981F4;
extern SVECTOR D_800B6574;
extern MATRIX D_801981D4;
extern VECTOR D_801CA274;
extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);
extern MATRIX *func_8002CA84(SVECTOR *r, MATRIX *m);
extern MATRIX *func_80084978(MATRIX *m, VECTOR *v);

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

extern SVECTOR D_800B5EAC;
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

typedef struct {
    u8 pad0[8];
    s16 unk8;
    u8 padA[4];
    s16 unkE;
    VECTOR pos;
    s16 unk20;
    u16 unk22;
    s16 unk24;
    u8 pad26[2];
    u8 unk28[4];
    s32 unk2C;
    s32 unk30;
    u8 pad34[0x1C];
    VECTOR unk50;
    s16 unk60;
    u8 pad62[0x42];
    s16 unkA4;
    s16 padA6;
    s16 unkA8;
    u8 padAA[0x4A];
    s32 unkF4[4];
    u8 pad104[0x20];
    s16 unk124;
    u8 pad126[0x26];
    s16 unk14C;
    u8 pad14E[0x26];
    s16 unk174;
    s16 unk176;
    u8 pad178[0x1E];
    s16 unk196;
    u8 pad198[0x12];
    s16 unk1AA;
} Unk800B659C;

extern Unk800B659C *D_800B659C;
void func_80023310(void);

void func_80022360(void) {
    VECTOR *pos = (VECTOR *)D_801F80B0[0]->vals;

    if ((D_800B604C->unk14 += D_800B56A2) >= 0x79) {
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
        D_800B604C->unk14 = 200;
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
    D_801981F4.vy += D_800B604C->unk14 * 8;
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
    if ((D_800B604C->unk14 += D_800B56A2) >= 0x47) {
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

extern struct Task *volatile D_801F810C;
extern struct Task *D_801F80BC;

void func_80022604(void) {
    SVECTOR rot;
    VECTOR v;
    Unk80022604 *p;

    if (D_801F810C != NULL) {
        p = (Unk80022604 *)D_801F810C->vals;
        D_801981F4.vy = p->pos.vy + 0x200;
        D_801981F4.vx = p->pos.vx + 0x100;
        D_801981F4.vz = p->pos.vz - 0x800;
        func_8002924C(&p->pos, &D_801981F4, &D_800B6124);
    }
    if (D_801F80BC != NULL) {
        ((Unk80022604_Obj *)D_801F80BC->vals)->unk196 = -1;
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

extern struct Task *D_801F80B0[];
extern SVECTOR D_800B6594;
void func_80028310(SVECTOR *rot, SVECTOR *v, VECTOR *base, VECTOR *out);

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
    D_801F80B0[0]->unk14 = 0;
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

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_80022B38);

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_80022C50);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5518);

extern Unk800B61A4 *D_800B61A4;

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
    u8 maps[8][0x2F0];
    s16 unk1780;
    u8 pad1782[2];
    s16 unk1784;
    s16 unk1786;
    s16 unk1788;
    s16 unk178A;
    s16 unk178C;
    s16 unk178E;
} Unk800B6614;

extern Unk800B6614 *D_800B6614;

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
extern u16 D_800972FC;
extern s32 D_800B64FC[];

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

extern struct Task *D_800B604C;
void func_80022C50(void);
void func_800231EC(void);
void func_800221C8(void);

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

extern struct Task *D_801F80B0[];
extern VECTOR D_801F83D4;
extern VECTOR D_801F76D0;
extern SVECTOR D_800B6594;
s32 func_80028B58(VECTOR *v);
void func_8001F86C(void);
void func_8006DE64(void);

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
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    u8 unk18;
    u8 unk19;
    u8 unk1A;
} Unk8015EB3C;

typedef struct {
    u8 pad0[0x28];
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

extern Unk8015EB3C D_8018CC68;
extern s16 D_800B6134;
extern s16 D_800B631C;
extern SVECTOR D_800B5A74;
extern VECTOR D_801F76D0;
extern struct Task *D_801F80B0[];
s32 func_800691E8();
s32 func_80074910(s32);
void func_8006738C(void);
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

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_8002391C);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5530);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5538);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5540);

extern struct Task *D_801F80B0[];
extern s16 D_800B5D74;
extern s16 D_800B650C;
void func_80023310(void);
void func_8002B5A8(void);
void func_8005027C(void);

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
s16 func_8004C998(void);
void func_80024088(void);
extern void func_800728A4(void);

void func_80024100(void) {
    if (func_8004C998() != 0 || D_800B56AA != 0) {
        func_80024088();
        func_800728A4();
    }
}

typedef struct {
    u8 pad0[0x20];
    SVECTOR rot;
    u8 pad28[0x58];
    VECTOR v80;
    VECTOR v90;
    s16 unkA0;
    s16 unkA2;
    s16 unkA4;
    s16 padA6;
    s16 unkA8;
    s16 unkAA;
    s16 unkAC;
    s16 padAE[3];
    s16 unkB4;
    s16 padB6[3];
    s16 unkBC;
    s16 padBE;
    VECTOR vC0[2];
    u8 padE0[0x28];
    SVECTOR unk108[2];
    s16 unk118;
    s16 unk11A;
    s16 unk11C;
    s16 pad11E;
    u8 pad120[0xC];
    u8 anim[2][0x30];
    u8 pad18C[4];
    s16 unk190;
    u8 pad192[6];
    VECTOR v198[2];
} Unk80024150;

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
void func_8004C828(void);
void func_80024100(void);

void func_80024150(void) {
    Unk80024150 *p = (Unk80024150 *)D_800B604C->vals;
    Unk80024150_Q *q = (Unk80024150_Q *)D_801F80BC->vals;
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

extern s32 D_800B64FC[];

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
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 pad6[6];
} Unk800B5F34;

typedef struct {
    s16 x, y, w, h;
    s16 ofs[2];
    s16 tx, ty, tw, th;
} Unk800915F4;

extern Unk800915F4 D_800915F4[];
extern Unk800915F4 D_8009166C[];
extern volatile s16 D_800B6694;
extern Unk800B5F34 *D_800B5F34;
extern u32 *D_800B62CC;
extern void SetDrawArea();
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

extern u32 *D_800B62CC;
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    s16 w, h;
} TILE;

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
    s16 x, y, w, h;
} RECT;

typedef struct {
    u32 tag;
    u32 code[15];
} DR_ENV;

typedef struct {
    RECT clip;
    s16 ofs[2];
    RECT tw;
    u16 tpage;
    u8 dtd;
    u8 dfe;
    u8 isbg;
    u8 r0, g0, b0;
    DR_ENV dr_env;
} DRAWENV;

typedef struct {
    RECT disp;
    RECT screen;
    u8 isinter;
    u8 isrgb24;
    u8 pad0;
    u8 pad1;
} DISPENV;

typedef struct {
    DRAWENV draw;
    DISPENV disp;
} Unk801FA658;

typedef struct {
    u8 r, g, b, pad3;
} Unk80093784;

extern Unk801FA658 D_801FA658[];
extern Unk80093784 D_80093784[];
extern Unk800B5F34 D_80091708[];
extern s16 D_800B640C;
extern s16 D_800B5728;
extern s16 D_800B5732;
extern s16 D_800B61B4;
extern volatile s16 D_800B61FC;
extern volatile s16 D_800B66B4;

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

extern volatile s16 D_800B6694;
extern s16 D_800B5E5C;
extern s16 D_800B5E64;
extern Unk800B5F34 *D_800B5F34;
extern Unk801FA65C D_801FA65C[];
void func_80072E40(void);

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

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_80024B5C);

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

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_80025158);

extern struct Task *D_801F80B0[];
extern s16 D_800B66DC;
extern s16 D_800B640C;
extern u8 D_800B61BC[];
extern s16 D_800B5EFC[3];
struct Task *func_80072374(void (*fn)(), s16 size);
void func_80072DC8(struct Task *task);
void func_80053644(void);
void func_8001FAF4(void);
void func_8005AD38(void);
void func_80058AEC(void);
void func_800471C8(void);
void func_8006DAF4(void);
void func_8003B5CC(void);
void func_80071A98(void);
void func_80050DC4(void);
void func_80047CAC(void);
void func_80050274(void);
void func_80055654(void);
void func_8002C118(void);
void func_80023310(void);
void func_8003C214(void);
void func_80050DFC(void);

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

extern s16 D_800B5D0C;
extern s16 D_800B5D5C;
extern s16 D_800B5FB4;
extern s16 D_800B62F4;
extern s16 D_800B5728;
extern s16 D_800B6504;
void func_80065A84(void);
void func_80024B5C(void);
void func_80068DFC(void);
void func_80070EBC(void);
void func_8004FFE4(s16 a);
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

extern s16 D_800B5D0C;
extern s16 D_800B5FB4;
extern s16 D_800B5D4C;
extern s16 D_800B658C;
void func_80053B1C(void);
void func_8002593C(void);

void func_800258A4(void) {
    D_800B604C->unk14 = 0;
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
extern u8 D_800B56D0[];
extern u8 D_800B56EC[];
extern s16 D_800B658C;
extern s16 D_800B6554;
extern void func_800279E4(s16 arg0);
extern void func_800266C8(void);
extern void func_80077B54(void);
extern s32 DrawSync(s32 mode);
extern int VSync(int mode);
extern int ResetGraph(int mode);
extern void PadStop(void);
extern void StopPAD(void);
extern void func_8005D108(void);
extern void func_8007B120(void);
extern void func_80072E08(void);
extern void func_80078304(s16 arg0);
extern char *func_80077DC8(char *);
extern void func_800758C0(s32 x, s32 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);

void func_8002593C(void) {
    RECT r = D_800B5570;

    func_800266C8();
    func_800279E4(0x140);
    if (++D_800B604C->unk14 >= 5) {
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
extern void func_80077E44(void);
extern int CdControlB(unsigned char com, unsigned char *param, unsigned char *result);
void func_80072E08(void);
void func_80070D00(void);
void func_80070DC4(void);
void func_80070EBC(void);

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

extern s16 D_800B5D5C;
extern s16 D_800B5D4C;
void func_80025A98(void);

void func_80025B54(void) {
    if (D_800B5D5C == 6) {
        D_800B5D4C = 1;
        D_800B604C->func = func_80025A98;
    }
}

extern s16 D_800B5CD8;
extern s16 D_800B5EA4;
extern s16 D_800B5D5C;
extern s16 D_800B62F4;
extern volatile s16 D_800B6694;
extern s16 D_800B644C;
extern s16 D_800B5728;
extern s16 D_800B6504;
extern Unk800B5F34 *D_800B5F34;
extern Unk800B5F34 D_80091708[];
extern struct Task *D_800B604C;
extern char D_800B568C[];
extern u8 D_800B56D0[];
extern u8 D_800B56D8[];
void func_80024B5C(void);
extern void func_800266C8(void);
void func_80068DFC(void);
extern char *func_80077DC8(char *);
extern void func_800758C0(s32 x, s32 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);
extern void func_8007633C(s32 x, s32 y, s32 value, s32 a3, s32 a4, u8 *a5, u8 *a6);
s32 func_8002881C(s32 value, s32 target, s32 step);
void func_80072A40(s16 mask);
void func_80026710(s32 mask);
extern void func_800279E4(s16 arg0);
void func_80026158(void);
void func_8004FFE4(s16 a);
struct Task *func_80072374(void (*fn)(), s16 size);
void func_80072DC8(struct Task *task);
void func_80065A84(void);
void func_8001F39C(void);
void func_80025158(void);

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

extern s16 D_800B6504;
extern s16 D_800B5D5C;
extern s16 D_800B5CD8;
extern s16 D_800B5EA4;
extern s16 D_800B5728;
extern s16 D_800B66DC;
void func_80025E50(void);
void func_80025B8C(void);
void func_8005CF28(void);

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

void func_8005CF28(void);
void func_80025B54(void);
struct Task *func_80072374(void (*fn)(), s16 size);

void func_80025E18(void) {
    func_80072374(func_8005CF28, 0x10);
    D_800B604C->func = func_80025B54;
}

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
    u16 uv0;
    u16 clut;
    s32 xy1;
    u16 uv1;
    u16 tpage;
    s32 xy2;
    u16 uv2;
    u16 pad1;
    s32 xy3;
    u16 uv3;
    u16 pad2;
} Unk80030328_Prim;

typedef struct {
    u32 ot[0x400];
    u32 ot2[7];
    u8 *prim;
    u8 data[0x13884];
} FrameBuf;

typedef struct {
    u16 unk0;
    u8 pad2[10];
} Unk800936C8;

extern Unk800936C8 D_800936C8[];
extern s16 D_800B640C;
extern s16 D_800B5D74;
extern s16 D_800B647C;
extern s16 D_800B667C;
extern s16 D_800B625C;
extern s16 D_800B6484;
extern s16 D_800B5DFC;
extern s16 D_800B5DAC;
extern s16 D_800B5DB4;
extern s16 D_800B605C;
extern s16 D_800B63C4;
extern s32 D_800B5F64;
extern s32 D_800B56A4;
extern s16 D_800B56A2;
extern s16 D_800B56B0;
extern s32 D_800B6500;
extern s16 D_800BA1E8[];
extern s16 D_800B666C;
extern FrameBuf D_801988EC[2];
extern u8 D_801DAC20[];
extern u8 D_801E8C20[];
extern u32 *D_800B630C;
extern u32 *ClearOTagR(u32 *ot, s32 n);
extern s16 D_800B645C;
extern s16 D_800B636C;
extern Unk80030328_Prim *D_800B5E0C;
extern struct Task *D_801F80AC[];
extern void func_80084D78(s32 a);
int ResetGraph(int mode);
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
    D_800B5E0C = (Unk80030328_Prim *)D_801988EC[D_800B666C].data;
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
void func_80025158(void);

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

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_80026230);

extern s16 D_800B624C;
int SetDispMask(int mask);

void func_800266C8(void) {
    if (D_800B624C != 0 && --D_800B624C <= 0) {
        SetDispMask(1);
    }
}

extern s16 D_800B624C;
int SetDispMask(int mask);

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

extern s16 D_800B64E4;
extern s16 D_800B61EC;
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

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_80026D44);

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

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_800272DC);

typedef struct {
    s32 x, y, z, pad;
} Unk80027744_Vec;

typedef struct {
    u8 pad0[0x50];
    s32 unk50, unk54, unk58;
    s32 pad5C[2];
    Unk80027744_Vec unk64[4];
    s32 padA4[4];
    Unk80027744_Vec unkB4[4];
    u8 padF4[0x1B4 - 0xF4];
    s32 unk1B4, unk1B8, unk1BC;
} Unk80027744;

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

#define ABS(x) ((x) < 0 ? -(x) : (x))

extern SVECTOR D_800B5588;
extern SVECTOR D_800B6594;
extern MATRIX D_801FA428;
extern VECTOR D_801F76D0;
extern s16 D_800B66DC;
MATRIX *func_8002C658(SVECTOR *r, MATRIX *m);
void func_8002827C(SVECTOR *rot, SVECTOR *v, SVECTOR *base, SVECTOR *out);
extern int func_80071B7C(s32 a, s32 b, s32 t);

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

extern s16 D_800B636C;
extern s16 D_800B645C;

void func_800279E4(s16 arg0) {
    D_800B636C = arg0;
    if (D_800B6614->unk178A == 0) {
        D_800B645C = 0x100;
    } else {
        D_800B645C = 0xF0;
    }
}

extern int func_80071B7C(s32 a, s32 b, s32 t);

void func_80027A18(u8 *a, u8 *b, s16 t, u8 *out) {
    out[0] = func_80071B7C(a[0], b[0], t);
    out[1] = func_80071B7C(a[1], b[1], t);
}

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    s16 x1, y1;
} LINE_F2;

extern void SetLineF2(LINE_F2 *p);
extern s32 func_80028CEC(s32 x);
extern SVECTOR D_800B6574;
extern MATRIX D_801981D4;
extern VECTOR *ApplyMatrix(MATRIX *m, SVECTOR *v0, VECTOR *v1);
extern SVECTOR D_800B6594;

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

extern s32 SquareRoot0(s32);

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

extern s32 *D_800B6464;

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

extern SVECTOR D_80091DE4[];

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

extern VECTOR *ApplyMatrix(MATRIX *m, SVECTOR *v0, VECTOR *v1);
extern MATRIX D_801FA428;
extern MATRIX *func_8002CCB4(SVECTOR *r, MATRIX *m);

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

extern MATRIX *func_8002C880(SVECTOR *r, MATRIX *m);

void func_800283A4(SVECTOR *rot, SVECTOR *v, VECTOR *base, VECTOR *out) {
    VECTOR tmp;

    func_8002C880(rot, &D_801FA428);
    ApplyMatrix(&D_801FA428, v, &tmp);
    out->vx = base->vx + tmp.vx;
    out->vy = base->vy + tmp.vy;
    out->vz = base->vz + tmp.vz;
}

extern MATRIX *func_8002CA84(SVECTOR *r, MATRIX *m);

void func_80028438(SVECTOR *rot, SVECTOR *v, SVECTOR *base, SVECTOR *out) {
    VECTOR tmp;

    func_8002CA84(rot, &D_801FA428);
    ApplyMatrix(&D_801FA428, v, &tmp);
    out->vx = base->vx + tmp.vx;
    out->vy = base->vy + tmp.vy;
    out->vz = base->vz + tmp.vz;
}

extern s32 SquareRoot0(s32 a);
extern s32 func_80028CEC(s32 x);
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

extern s32 SquareRoot0(s32 a);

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


u8 func_80028BB8(VECTOR *v) {
    return D_800B62C4[((v->vx >> 12) & 0x3F) + ((v->vz >> 6) & 0x1FC0)].unk6;
}

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_80028BF0);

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

extern SVECTOR D_800B5A74;
extern SVECTOR D_800B66BC;

void func_800291C4(SVECTOR *from, SVECTOR *to, SVECTOR *out) {
    out->vy = -func_800284CC(from, to);
    D_800B66BC.vz = func_800767E0(from, to);
    D_800B66BC.vx = to->vy - from->vy;
    out->vx = func_800284CC(&D_800B5A74, &D_800B66BC) - 0x800;
    out->vz = 0;
}

extern VECTOR D_80091BA8;
extern VECTOR D_801F83D4;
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

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_80029364);

typedef struct {
    u8 u0;
    u8 v0;
    u16 clut;
    u8 u1;
    u8 v1;
    u16 tpage0;
    u8 u2;
    u8 v2;
    u8 u3;
    u8 v3;
    u8 u1b;
    u8 v1b;
    u16 tpage2;
    u8 u1c;
    u8 v1c;
    u16 tpage1;
    u16 clut2;
    u8 cx;
    u8 cy;
    u16 cluts[8];
} Unk8018CDD4;

extern Unk8018CDD4 D_8018CDD4[];
void *func_80071BB0(void *data, s16 i);
u16 GetClut(int x, int y);
u16 GetTPage(int tp, int abr, int x, int y);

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

typedef struct {
    u8 r, g, b, cd;
} CVECTOR;

extern unsigned short D_801FADE0[16];
void SetFarColor(s32 r, s32 g, s32 b);
void DpqColor(CVECTOR *in, s32 p, CVECTOR *out);

void func_80029A7C(unsigned short *src, s16 depth, u8 r, u8 g, u8 b) {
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

extern unsigned short D_801FADE0[16];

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

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad1;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad2;
} POLY_FT4;

extern Unk80030328_Prim *D_800B5E0C;
extern Unk8018CDD4 D_8018CDD4[];
extern u32 *D_800B62CC;
void AddPrim(void *ot, void *p);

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
            D_800B5E0C = (Unk80030328_Prim *)(p + 1);
            AddPrim(D_800B62CC + 5, p);
        }
    }
}

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_80029D54);

extern u8 D_80091E0C[];
extern u8 D_80091E20[];
extern VECTOR D_801F76D0;
s32 func_80056B14(VECTOR *pos);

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

extern u16 D_8009730A;
extern u16 D_80097306;
extern u16 D_80097300;
extern s16 D_800B61EC;
void func_8006772C(void);
s32 func_80028AF8(SVECTOR *v);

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

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_8002A340);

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

s32 func_80028AF8(SVECTOR *v);
s32 func_8002881C(s32 value, s32 target, s32 step);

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

extern u8 D_800B8730[];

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

INCLUDE_RODATA("asm/dh3/nonmatchings/dh3", D_80086C84);

INCLUDE_RODATA("asm/dh3/nonmatchings/dh3", D_80086CAC);

void func_8002AC8C(void) {
}

extern s16 D_800B56A2;
typedef struct {
    u8 pad0[0x1FE];
    s16 unk1FE;
    s16 unk200;
} Unk8002AC94;

extern s16 D_800B613C;
extern s16 D_800B5DE4;
extern s16 D_800B5DEC;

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
extern s16 D_800B571A;
extern void func_8007633C(s32 x, s32 y, s32 value, s32 a3, s32 a4, u8 *a5, u8 *a6);
extern u8 D_800B56D4[];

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

extern u8 D_800B8730[];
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

extern volatile s32 D_800B6224[];
extern u16 D_80097304[];
extern s16 D_800B61DC;
extern s16 D_800B5F4C;
s16 func_800210B8(void *a, VECTOR *pos, s16 *rot);
s16 func_800564EC(s16 id, void *p);
void func_8006A7A4();
void func_8003F57C(void);
void func_800555EC(void);
void func_80068C70(void);
void func_8004E1E4(void);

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

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_8002B3BC);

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

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_8002B5A8);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5780);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5788);

typedef struct {
    u8 data[6000];
} Unk8002BFF4_Buf;

typedef struct {
    s32 v[4];
    s32 tex;
    s32 next;
    s32 unk18;
} Unk8002BFF4_Prim;

typedef struct {
    s32 base;
    u16 unk4;
    u16 pad6;
    Unk8002BFF4_Prim prims[1];
} Unk8002BFF4_Model;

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

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_8002C118);

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_8002C234);

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
    s16 unk20;
    s16 unk22;
    s16 unk24;
} Unk8002C58C;

extern u16 D_80097304[];
extern volatile s32 D_800B6224[];
extern u8 D_800B8730[];
extern s16 D_800B61F4;
s16 func_800210B8(void *a, VECTOR *pos, s16 *rot);
s16 func_800564EC(s16 id, void *p);
void func_80021AFC(void *p);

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

extern struct Task *D_801F80BC;

void func_8002C640(void) {
    s16 *d = (s16 *)D_801F80BC->vals;

    d[0xB0] = 0;
}

extern s16 D_80094174[];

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

extern s32 D_800B8528;
void func_8002CED0(void);

void func_8002CF80(void) {
    s16 *d = (s16 *)D_800B604C->vals;
    s16 i = 0x7F;

    do {
        d[i] = func_80074910(D_800B8528);
    } while (i--);
    D_800B604C->func = func_8002CED0;
}

extern u8 *D_800B5D6C;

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
    D_800B5E0C = (Unk80030328_Prim *)(p + 1);
    AddPrim(D_800B62CC + z, p);
}

extern void SetPolyFT4(void *p);
extern void SetSemiTrans(void *p, s32 abe);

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

typedef struct {
    SVECTOR *v[4];
    u16 tex;
    u16 clut;
} Unk80030328_Face;

extern Unk80030328_Prim *D_800B5E0C;
extern s32 D_800B5CFC;
extern s32 D_800B642C;
extern s32 D_800B61CC;
extern Unk8018CDD4 D_8018CDD4[];
extern s32 RotTransPers4(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, SVECTOR *v3, s32 *sxy0, s32 *sxy1, s32 *sxy2, s32 *sxy3, s32 *p, s32 *flag);
extern void SetPolyFT4(void *p);
extern void SetShadeTex(void *p, s32 tge);
extern void SetSemiTrans(void *p, s32 abe);
extern void AddPrim(void *ot, void *p);
extern void *D_800B63AC;
extern u32 *D_800B62CC;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
    u16 uv0;
    u16 clut;
    s32 xy1;
    u16 uv1;
    u16 tpage;
    s32 xy2;
    u16 uv2;
    u16 pad1;
} Unk800307C0_Prim;

extern s32 RotTransPers3(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, s32 *sxy0, s32 *sxy1, s32 *sxy2, s32 *p, s32 *flag);
extern void SetPolyFT3(void *p);

extern s32 RotNclip3(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, s32 *sxy0, s32 *sxy1, s32 *sxy2, s32 *p, s32 *otz, s32 *flag);

extern s32 RotNclip4(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, SVECTOR *v3, s32 *sxy0, s32 *sxy1, s32 *sxy2, s32 *sxy3, s32 *p, s32 *otz, s32 *flag);

Unk80030328_Face *func_8002D358(u8 n, Unk80030328_Face *f) {
    Unk80030328_Prim *prim;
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
    Unk80030328_Prim *prim;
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
    Unk80030328_Prim *prim;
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
    Unk80030328_Prim *prim;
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
    Unk80030328_Prim *prim;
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
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 r1, g1, b1, pad1;
    s16 x1, y1;
    u8 r2, g2, b2, pad2;
    s16 x2, y2;
    u8 r3, g3, b3, pad3;
    s16 x3, y3;
} POLY_G4;

typedef struct {
    SVECTOR *v[4];
} Unk8002DA20_Face;

extern s32 D_800B6014;
extern s32 D_800B601C;
extern s32 D_800B602C;
extern s32 D_800B6034;
extern s32 D_800B5CFC;
extern void func_80083C88(s32 *sz0, s32 *sz1, s32 *sz2, s32 *sz3);
extern u8 func_8002D98C(s32 z);
extern void SetPolyG4(POLY_G4 *p);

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
    Unk80030328_Prim *prim;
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
    Unk80030328_Prim *prim;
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
    Unk80030328_Prim *prim;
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

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_8002DFB4);

void func_8002E174(Unk80030328_Face *f) {
    Unk80030328_Prim *prim;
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

extern s16 D_800B5A7C;

void func_8002E26C(Unk80030328_Face *f) {
    Unk80030328_Prim *prim;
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
    Unk800307C0_Prim *prim = D_800B63AC;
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
    Unk80030328_Prim *prim;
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
    Unk80030328_Prim *prim;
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
    Unk80030328_Prim *prim;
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
    Unk800307C0_Prim *prim = D_800B63AC;
    Unk800307C0_Prim *start = prim;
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
    Unk800307C0_Prim *prim = D_800B63AC;
    Unk800307C0_Prim *start = prim;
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
    Unk800307C0_Prim *prim = D_800B63AC;
    Unk800307C0_Prim *start = prim;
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
    Unk800307C0_Prim *prim = D_800B63AC;
    Unk800307C0_Prim *start = prim;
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
    Unk80030328_Prim *prim;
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

extern s32 D_800B56AC;
extern s32 D_800B64F4;
extern SVECTOR D_800B5A74;
extern VECTOR D_801F76D0;
extern VECTOR D_801F83D4;
typedef struct {
    s16 vx, vy;
} DVECTOR;

extern DVECTOR D_800B5710;
extern DVECTOR D_800B5714;
extern void RotTrans(SVECTOR *v, VECTOR *out, s32 *flag);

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
    D_800B5E0C = (Unk80030328_Prim *)(p + 1);
    AddPrim(D_800B62CC + 0x3FC, p);
}

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_8002F038);

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_8002F748);

void func_8002F9B0(Unk80030328_Face *f) {
    Unk80030328_Prim *prim;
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
    Unk80030328_Prim *prim;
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
    Unk80030328_Prim *prim;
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
    Unk800307C0_Prim *prim = D_800B63AC;
    Unk800307C0_Prim *start = prim;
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
    Unk80030328_Prim *prim;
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
    Unk800307C0_Prim *prim = D_800B63AC;
    Unk800307C0_Prim *start = prim;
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
    Unk800307C0_Prim *prim = D_800B63AC;
    Unk800307C0_Prim *start = prim;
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
    Unk800307C0_Prim *prim = D_800B63AC;
    Unk800307C0_Prim *start = prim;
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
    Unk80030328_Prim *prim;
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
    Unk80030328_Prim *prim = D_800B63AC;
    Unk80030328_Prim *q = D_800B5E0C;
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

extern s32 RotNclip4(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, SVECTOR *v3, s32 *sxy0, s32 *sxy1, s32 *sxy2, s32 *sxy3, s32 *p, s32 *otz, s32 *flag);

void func_80030464(Unk80030328_Face *f) {
    Unk80030328_Prim *prim = D_800B63AC;
    Unk80030328_Prim *q = D_800B5E0C;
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
    Unk800307C0_Prim *prim = D_800B63AC;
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
    Unk800307C0_Prim *prim = D_800B63AC;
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
    Unk800307C0_Prim *prim = D_800B63AC;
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
    Unk800307C0_Prim *prim = D_800B63AC;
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
    Unk800307C0_Prim *prim = D_800B63AC;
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
    Unk800307C0_Prim *prim = D_800B63AC;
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
    Unk80030328_Prim *prim = D_800B63AC;
    Unk80030328_Prim *q = D_800B5E0C;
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
    Unk80030328_Prim *prim = D_800B63AC;
    Unk80030328_Prim *q = D_800B5E0C;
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
    Unk80030328_Prim *prim = D_800B63AC;
    Unk80030328_Prim *q = D_800B5E0C;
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
    Unk80030328_Prim *prim = D_800B63AC;
    Unk80030328_Prim *q = D_800B5E0C;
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
    Unk800307C0_Prim *prim = D_800B63AC;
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
    Unk800307C0_Prim *prim = D_800B63AC;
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
    Unk800307C0_Prim *prim = D_800B63AC;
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
    Unk800307C0_Prim *prim = D_800B63AC;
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
extern s16 D_800BA1E8[];

void func_80031548(Unk80030328_Face *f) {
    Unk80030328_Prim *prim;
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
    Unk80030328_Prim *prim;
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
    Unk80030328_Prim *prim;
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
    Unk80030328_Prim *prim;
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

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_80031A00);

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_80031D38);

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_80032070);

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_80032354);

extern u8 D_801F6C20[];

Unk80030328_Face *func_80032638(u8 n, Unk80030328_Face *f) {
    Unk80030328_Prim *prim;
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
    Unk80030328_Prim *prim;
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
    Unk80030328_Prim *prim;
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
    Unk80030328_Prim *prim;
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
    Unk80030328_Prim *prim;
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
    Unk80030328_Prim *prim;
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
    Unk80030328_Prim *prim;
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
    Unk800307C0_Prim *prim = D_800B63AC;
    Unk800307C0_Prim *start = prim;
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
    Unk800307C0_Prim *prim = D_800B63AC;
    Unk800307C0_Prim *start = prim;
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
    Unk800307C0_Prim *prim = D_800B63AC;
    Unk800307C0_Prim *start = prim;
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

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u16 uv0;
    u16 clut;
    s16 x1, y1;
    u16 uv1;
    u16 tpage;
    s16 x2, y2;
    u16 uv2;
    u16 pad1;
} Unk80036008_Prim;

void func_800358C0(s32 *xy, VECTOR *v);
s16 func_8004ED7C(Unk80030328_Prim *p);
void func_80035540(POLY_FT4 *p, POLY_FT4 *q);

void func_80033470(Unk80030328_Face *f) {
    Unk80030328_Prim *prim;
    Unk80036008_Prim *t;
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
    Unk80030328_Prim *prim;
    Unk80036008_Prim *t;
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
    Unk80030328_Prim *prim;
    Unk80036008_Prim *t;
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
    Unk80030328_Prim *prim;
    Unk80036008_Prim *t;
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

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
    u16 uv0;
    u16 clut;
    u8 r1, g1, b1, p1;
    s32 xy1;
    u16 uv1;
    u16 tpage;
    u8 r2, g2, b2, p2;
    s32 xy2;
    u16 uv2;
    u16 pad2;
    u8 r3, g3, b3, p3;
    s32 xy3;
    u16 uv3;
    u16 pad3;
} Unk80034240_Prim;

extern s16 D_800B613C;
extern void SetPolyGT4(void *p);

void func_80034240(Unk80030328_Face *f) {
    Unk80034240_Prim *prim = D_800B63AC;
    Unk80034240_Prim *start = prim;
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

extern u8 D_801F6C20[];

void func_80034414(Unk80030328_Face *f) {
    Unk80036008_Prim *prim = D_800B63AC;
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
    Unk80036008_Prim *prim = D_800B63AC;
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
    Unk80036008_Prim *prim = D_800B63AC;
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
s16 func_8004ED7C(Unk80030328_Prim *p);

void func_80034E24(Unk80030328_Face *f) {
    Unk80030328_Prim *prim;
    Unk80036008_Prim *t;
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

s16 func_8004ED7C(Unk80030328_Prim *p);
void func_800358C0(s32 *xy, VECTOR *v);

void func_800351E8(Unk80030328_Face *f) {
    Unk80030328_Prim *prim;
    Unk80036008_Prim *t;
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

extern s16 D_800B5E5C;
extern s16 D_800B5E64;
extern s16 D_800B6364;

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
    Unk80036008_Prim *prim = D_800B63AC;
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
    Unk80036008_Prim *prim = D_800B63AC;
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

void func_800358C0(s32 *xy, VECTOR *v);

void func_80036008(Unk80030328_Face *f) {
    Unk80036008_Prim *prim = D_800B63AC;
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
    Unk80036008_Prim *prim = D_800B63AC;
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

void func_800358C0(s32 *xy, VECTOR *v);

void func_800365A0(Unk80030328_Face *f) {
    Unk80030328_Prim *prim;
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
    Unk80030328_Prim *prim;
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
    Unk80030328_Prim *prim;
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

s16 func_8004ED7C(Unk80030328_Prim *p);

void func_80036CFC(Unk80030328_Face *f) {
    Unk80030328_Prim *prim;
    Unk80036008_Prim *t;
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
    Unk80030328_Prim *prim;
    Unk80036008_Prim *t;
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

s32 func_800857A8(s32 xy0, s32 xy1, s32 xy2);

void func_800373A0(Unk80030328_Face *f) {
    Unk80030328_Prim *prim;
    Unk80036008_Prim *t;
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
    Unk80030328_Prim *prim;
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
    Unk80030328_Prim *prim;
    Unk80036008_Prim *t;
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
    Unk80030328_Prim *p;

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

void func_80037E70(Unk80030328_Face *f, Unk800307C0_Prim *prim) {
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

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_80038140);

extern void func_80037CD0(Unk80030328_Face *f);

void func_800382A8(Unk80030328_Face *f) {
    Unk80030328_Prim *prim;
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
    Unk80030328_Prim *prim;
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
    Unk80030328_Prim *prim;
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

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_800387C8);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5794);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B579C);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B57A4);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B57A8);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B57B0);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B57B8);

extern s32 D_800B6014;
extern s32 D_800B601C;
extern s32 D_800B602C;
extern void func_80083C68(s32 *sz0, s32 *sz1, s32 *sz2);
extern void func_80037E70(Unk80030328_Face *f, Unk800307C0_Prim *prim);

void func_80038E58(Unk80030328_Face *f) {
    Unk800307C0_Prim *prim = D_800B63AC;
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
    Unk800307C0_Prim *prim = D_800B63AC;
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

void func_800391F4(void);

void func_800391D4(void) {
    func_800391F4();
}

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_800391F4);

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_80039654);

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_800398E0);

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_80039A78);

extern s16 D_800B640C;
typedef struct {
    u16 unk0;
    u16 unk2;
    u8 pad4[4];
    s16 unk8;
    s16 unkA;
} Unk800936C4;

extern Unk800936C4 D_800936C4[];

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

extern s32 *D_800B6464;
extern s32 D_800BA780[];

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

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_8003A7D8);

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

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_8003AD48);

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

extern s32 D_800B5F64;
extern s16 D_800B5DE4;
extern s16 D_800B5DEC;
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

extern VECTOR D_801F76D0;
void func_8003B178(void);
struct Task *func_80072768(struct Task *parent, void (*fn)(), s16 size);
s32 func_80074910(s32);

void func_8003B40C(s16 x, s16 z, u8 *obj) {
    struct Task *t;
    Unk8003B40C *p;

    D_801F76D0.vx = (x << 9) + 0x100;
    D_801F76D0.vz = (z << 9) + 0x100;
    t = func_80072768(D_801F80BC, func_8003B178, 0x4C);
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

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_8003B5CC);

typedef struct {
    u8 r0, g0, b0, pad3;
    u8 r1, g1, b1, pad7;
} ColorPair;

extern ColorPair D_800937C4[];
extern s16 D_800B64B4;
extern s32 D_800B5EF4;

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

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_8003BB68);

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_8003C014);

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_8003C214);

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

s32 func_80056B14(VECTOR *pos);

void func_8003C5F0(Unk8003C5F0 *obj) {
    if ((func_80056B14(&obj->pos) >> 12) == 15 && obj->unkA3 != 5) {
        obj->unkA3 = 5;
        obj->pos.vy -= 0x40;
    }
}

extern s16 D_800B64CC;
extern s16 D_800B6374;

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
extern struct Unk8003BA6C_Task *func_800724C4(void (*fn)(), s16 flags, s16 size);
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

extern s16 D_800B605C;
extern VECTOR D_801FA648;
extern s16 D_800B5DD4;
extern SVECTOR D_800B5D54;
extern s32 SquareRoot0(s32);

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
extern s16 D_800B6664;
s32 func_80048D54(void *obj);
s32 func_8003E25C();
s16 func_8003C838(void *p);
void func_8003E624(void);
void func_8003DC64(void);
void func_8003CD1C(void);
void func_8003E67C();
extern s16 D_800B62A4;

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
extern s16 D_800B6664;
s32 func_80048D54(void *obj);
s16 func_80048E70(VECTOR *v, SVECTOR *rot, int a, int b, void *obj);
s32 func_8003E25C();
void func_8003E624(void);
void func_8003D180();
void func_8003DC64(void);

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

void func_8003D180();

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

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_8003D688);

void func_8003CD1C(void);
extern s16 D_800B62A4;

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

void func_800686A0(s16 id, VECTOR *pos, s16 arg2);
void func_8006DE04();
extern int func_80071B7C(s32 a, s32 b, s32 t);
extern struct Task *D_801F80BC;
void func_8006CE0C(struct Task *parent, s32 arg1);
void func_8006D474(void);
void func_8003F464(VECTOR *pos);
void func_80055868(void);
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
                func_8006CE0C(D_801F80BC, k);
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

extern u16 D_80097304[];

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

extern s16 D_800B62A4;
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

extern u8 D_80091E0C[];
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

extern CVECTOR D_800B5800;
void func_8003DC64(void);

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
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u8 unkA;
    u8 padB;
} Unk800928CC;

extern Unk800928CC D_800928CC[];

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
void func_8004896C(void *obj);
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

extern CVECTOR D_800B5800;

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
void func_8005DB00(s16 a, s16 b, u8 *c, s32 d, s16 e);

void func_8003EDDC(s16 a, s16 b, s16 c, s16 d, s16 e) {
    func_8003EEE4(a, b, 0, d, e);
    func_8005DB00(a, b, 0, (d << 8) | 0x11, e);
}

void func_8003EE60(s16 a, s16 b, s16 c, s16 d, s16 e) {
    func_8003EEE4(a, b, 0, d, e);
    func_8005DB00(a, b, 0, (d << 8) | 0x12, e);
}

typedef struct {
    void (*func)();
    s16 unk4;
    s16 unk6;
} Unk800B615C;

extern Unk800B615C *D_800B615C;

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_8003EEE4);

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

s16 func_80048E70(VECTOR *v, SVECTOR *rot, int a, int b, void *obj);
s16 func_8003C838(void *p);
void func_8003DC64(void);
void func_8003D9F8(void);
extern s16 D_800B6664;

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
extern struct Unk8003BA6C_Task *func_800724C4(void (*fn)(), s16 flags, s16 size);
void func_8006B44C(void);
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
    s16 unk0;
    s16 unk2;
} Unk8003BA6C_Data;
typedef struct Unk8003BA6C_Task {
    u8 pad[0x1C];
    Unk8003BA6C_Data *data;
    u8 pad20[8];
    u8 unk28;
    u8 unk29;
    u8 unk2A;
} Unk8003BA6C_Task;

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

extern Unk8003BA6C_Task *func_800724C4(void (*fn)(), s16 flags, s16 size);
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
extern void func_800728A4(void);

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

extern s32 D_801CA298[];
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
    s32 x;
    s32 z;
    s32 targetX;
    s32 targetZ;
} Unk800B8540;

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_8003F6CC);

extern s32 *D_800B6234;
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

extern Unk800B8540 *D_800B8540[];
extern s16 D_800B609C;
extern s16 D_800BA628[];
extern s32 *D_801F7540[];
extern s32 D_8018C990[];
s32 func_8003F6CC(Unk800B8540 *p, s32 *dst, s16 n);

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
        D_8018C990[i] = func_8003F6CC(D_800B8540[i], D_800B6464, D_800BA628[i]);
        D_800B6464 = (s32 *)func_80028258((s32)D_800B6464, D_800BA628[i] * 8);
    } while (i--);
}

typedef struct {
    u8 pad0[0x10];
    VECTOR unk10;
    s16 pad20;
    s16 unk22;
    u8 pad24[0x2C];
    s32 unk50;
    s32 unk54;
    s32 unk58;
    u8 pad5C[0xB8];
    s16 unk114;
    u8 pad116[0x38];
    u16 unk14E;
    u8 pad150[0xA];
    s16 unk15A;
    s16 unk15C;
    s16 unk15E;
    u8 pad160[0xA];
    s16 unk16A;
    s16 pad16C;
    s16 unk16E;
    u8 pad170[0x2E];
    s16 unk19E;
    u8 pad1A0[4];
    s16 unk1A4;
    s16 unk1A6;
    s16 unk1A8;
    u8 pad1AA[0x22];
    s16 unk1CC;
} Unk80040450;

extern VECTOR D_801F76D0;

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

s32 func_80028648(VECTOR *a, VECTOR *b);
s32 func_80028868(s32 value, s32 target, s32 step);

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

extern s16 D_800B640C;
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

void func_800597F8(void);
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

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_8003FC58);

s32 func_800401A8(s16 a, s16 b) {
    return a < 0x200 && b > 0x400;
}

extern u16 D_80097302;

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

extern u16 D_80097300;
s16 func_8003FA90();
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

extern VECTOR D_801F76D0;
extern u16 D_80097300;
s16 func_8003FA90();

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

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_80040534);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5814);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5818);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B581C);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5824);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B582C);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5834);

s32 D_800B583C = 0;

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

extern s16 D_800B5F4C;
extern volatile s16 D_800B61AC;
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

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_80040A8C);

typedef struct {
    s16 unk0;
    s16 unk2;
    s8 unk4;
    s8 unk5;
    s16 unk6;
} Unk80041AE0_Ent;

extern s16 D_800B6184;
void func_80041D04(s16 x, s16 z, s32 a2, s32 n);
extern s16 D_800B61DC;
extern s16 D_800B571A;
extern u8 D_800B56D0[];
extern u8 D_800B56D8[];
extern void func_8007633C(s32 x, s32 y, s32 value, s32 a3, s32 a4, u8 *a5, u8 *a6);
extern VECTOR D_801F76D0;
extern s16 D_800B650C;
s16 func_8003F5B0(void);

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
    u8 pad0[4];
    u8 unk4;
} Unk8005C1BC_Src;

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

extern struct Task *D_801F80B0[];
void func_8005C1BC(Unk8005C1BC_Src *src, s16 id, s16 a2, s16 a3);
void func_80040A8C(void);
void func_800401F0(void);
void func_8006B48C(s16 id, s32 *box);
void func_8002C234(s16 a, void *p);
void func_80054C10(s16 i);
void func_80054CE4(s16 i);
void func_8006B444(void);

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
extern s32 D_801FAB28[];
extern s32 *D_800B6464;
u32 func_80071BC8(void *data, s16 i);
void *func_80071BB0(void *data, s16 i);
s32 func_80071BE0(void *data, s16 i);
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

extern s32 D_801FAB28[];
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
extern void *D_801FAB74;
extern VECTOR D_801984F0[];
extern s16 D_800B6294;
void func_8005F7EC();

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

extern s16 D_800B6C50[];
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

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_80042644);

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
    s16 unkFC;
} Unk80042D10;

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

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_80042F0C);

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

extern s32 D_800B5F0C;
extern s32 GetRCnt(s32 spec);
extern struct Unk8003BA6C_Task *func_800724C4(void (*fn)(), s16 flags, s16 size);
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

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_80043704);

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_80043AF4);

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

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_80043EBC);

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
        t = func_80072768(D_801F80BC, func_80043EBC, 0x2B4);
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

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_80044314);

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

extern struct Unk8003BA6C_Task *func_800724C4(void (*fn)(), s16 flags, s16 size);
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

extern struct Task *D_801F80B0[];
extern u8 D_800B56E8[];
extern char D_800B5650[];
void func_80068200(s16 id, void *pos);
void func_8005FA0C(void *model, s32 x, s32 y, SVECTOR *rot, s32 scale, u8 *a, u8 *b);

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
    u8 pad0[4];
    u8 unk4;
} Unk800451B4Src;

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

    t = func_80072768(D_801F80BC, func_80044E80, 0xC4);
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

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_80045410);

INCLUDE_RODATA("asm/dh3/nonmatchings/dh3", jtbl_80086CE4);

INCLUDE_RODATA("asm/dh3/nonmatchings/dh3", D_80086D00);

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

extern s16 D_800B622C;
typedef struct {
    u8 pad[0xF0];
    s16 unkF0;
} Unk80077300;

extern struct {
    u8 pad[0x1C];
    Unk80077300 *unk1C;
} *D_801F8100;

extern VECTOR D_801984F0[];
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

extern s16 D_800B61DC;
extern struct Task *D_801F80B0[];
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

    t = func_80072768(D_801F80BC, func_80045410, 0xC4);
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
    u8 pad3E[0x32];
    s16 unk70;
    u8 pad72[6];
    VECTOR start;
    s16 unk88;
    u8 pad8A[0xE];
    u8 *obj;
} Unk800462E4;

extern s16 D_800B61DC;
extern s16 D_800B6294;
void func_8005CC44(s16 x, s16 z, u8 *obj, s16 d);
void func_80045DAC(void);
struct Task *func_80072768(struct Task *parent, void (*fn)(), s16 size);

void func_800461D0(s16 x, s16 z, u8 *obj, s16 d) {
    struct Task *t;
    Unk800462E4 *p;

    if (D_800B61DC == 0) {
        if (D_800B5D74 != 0) {
            func_8005CC44(x, z, obj, d);
        } else if (D_800B650C == D_800B6294 + 1 && func_8003F5B0() == 0) {
            t = func_80072768(D_801F80BC, func_80045DAC, 0xC4);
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

void func_80054D3C(void);
void func_800570A8();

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

struct Task *func_80072768(struct Task *parent, void (*fn)(), s16 size);

void func_800463F0(s16 x, s16 z, u8 *obj, s16 type) {
    s16 ang = ((type >> 8) << 9) + 0x400;
    struct Task *t = func_80072768(D_801F80BC, func_800462E4, 0xC4);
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

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_800464FC);

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_8004667C);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B584C);

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_8004699C);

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

extern struct Unk8003BA6C_Task *func_800724C4(void (*fn)(), s16 flags, s16 size);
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

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_80046E98);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5854);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B585C);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5864);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B586C);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5874);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5880);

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

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_800472C4);

typedef struct {
    u8 pad0[0x32];
    s16 unk32;
} Unk80060200;
extern struct Task *D_800B604C;
extern void func_800472C4(void);

typedef struct {
    u8 pad0[0xA0];
    s16 unkA0;
} Unk80047CAC;

void func_80047CAC(void) {
    ((Unk80047CAC *)D_800B604C->vals)->unkA0 = 0;
    D_800B604C->func = func_800472C4;
}

typedef struct {
    u32 tag;
    u32 code;
    s32 xy0;
    s32 uv0;
    s32 xy1;
    s32 uv1;
    s32 xy2;
    s32 uv2;
    s32 xy3;
    s32 uv3;
} Unk80035974;

void func_80047CD4(s16 rot, Unk80035974 *p) {
    s32 xy[4];

    xy[0] = p->xy0;
    xy[1] = p->xy1;
    xy[3] = p->xy2;
    xy[2] = p->xy3;
    p->xy0 = xy[rot & 3];
    p->xy1 = xy[(rot + 1) & 3];
    p->xy3 = xy[(rot + 2) & 3];
    p->xy2 = xy[(rot + 3) & 3];
}

typedef struct {
    int *p;
    int pad[3];
} Entry16;

extern Entry16 *D_800B66AC;

typedef struct {
    SVECTOR v[27];
} Unk80047D78_Frame;

typedef struct {
    s32 unk0;
    s32 count;
    u8 pad8[0x10];
    Unk80047D78_Frame frames[1];
} Unk80047D78;

extern SVECTOR D_800B66BC;
extern SVECTOR D_800B66C4;
extern SVECTOR D_800B6594;
extern VECTOR D_801F76D0;
extern MATRIX D_801FA428;
extern MATRIX *func_8002CCB4(SVECTOR *r, MATRIX *m);

void func_80047D78(s16 idx) {
    Unk80047D78 *anim = (Unk80047D78 *)D_800B66AC[idx].p;
    Unk80047D78_Frame *f;
    s32 dz;
    s32 dx;
    s16 n;
    s16 j;

    dx = 0;
    dz = 0;
    n = anim->count;
    while (n--) {
        f = &anim->frames[n];
        dx += f->v[20].vx - f->v[14].vx;
        dz += f->v[20].vz - f->v[14].vz;
    }
    D_800B66BC.vx = dx / anim->count;
    D_800B66BC.vz = dz / anim->count;
    D_800B66C4.vx = 0;
    D_800B66C4.vz = 0;
    D_800B6594.vy = 0x400 - func_800284CC(&D_800B66BC, &D_800B66C4);
    D_800B6594.vx = 0;
    D_800B6594.vz = 0;
    func_8002CCB4(&D_800B6594, &D_801FA428);
    n = anim->count;
    while (n--) {
        f = &anim->frames[n];
        anim->frames[n].v[26].vx = 0;
        j = 25;
        do {
            ApplyMatrix(&D_801FA428, &f->v[j], &D_801F76D0);
            f->v[j].vx = D_801F76D0.vx;
            f->v[j].vy = D_801F76D0.vy;
            f->v[j].vz = D_801F76D0.vz;
        } while (j--);
        anim->frames[n].v[26].vy = func_800284CC(&f->v[4], &f->v[8]) + 0x400;
    }
}


void func_80047FF8(SVECTOR *a, SVECTOR *b, SVECTOR *out) {
    out->vx = a->vx + b->vx;
    out->vy = a->vy + b->vy;
    out->vz = a->vz + b->vz;
}

typedef struct {
    u8 pad[0x20];
    SVECTOR pt[8];
    u8 pad60[0x78];
} Unk80048038_Ent;

typedef struct {
    u8 pad[4];
    u16 count;
    u8 pad6[0x12];
    Unk80048038_Ent ent[1];
} Unk80048038_Obj;

void func_80048038(s16 id) {
    Unk80048038_Obj *obj = (Unk80048038_Obj *)D_800B66AC[id].p;
    SVECTOR d;
    s16 n = obj->count;

    while (n--) {
        SVECTOR *pt = obj->ent[n].pt;

        func_80029060((s16 *)&pt[0], (s16 *)&pt[1], 0x800, (s16 *)&d);
        func_80029060((s16 *)&pt[0], (s16 *)&d, 0x200, (s16 *)&pt[0]);
        func_80029060((s16 *)&pt[1], (s16 *)&d, 0x200, (s16 *)&pt[1]);
        func_80029060((s16 *)&pt[2], (s16 *)&pt[3], 0x800, (s16 *)&d);
        func_80029060((s16 *)&pt[2], (s16 *)&d, 0x200, (s16 *)&pt[2]);
        func_80029060((s16 *)&pt[4], (s16 *)&pt[5], 0x800, (s16 *)&d);
        func_80029060((s16 *)&pt[4], (s16 *)&d, 0x200, (s16 *)&pt[4]);
        func_80029060((s16 *)&pt[5], (s16 *)&d, 0x200, (s16 *)&pt[5]);
        func_80029060((s16 *)&pt[6], (s16 *)&pt[7], 0x800, (s16 *)&d);
        func_80029060((s16 *)&pt[6], (s16 *)&d, 0x200, (s16 *)&pt[6]);
        func_80029060((s16 *)&pt[0], (s16 *)&pt[4], 0x400, (s16 *)&d);
        d.vx = pt[0].vx - d.vx;
        d.vy = pt[0].vy - d.vy;
        d.vz = pt[0].vz - d.vz;
        func_80047FF8(&d, &pt[0], &pt[0]);
        func_80047FF8(&d, &pt[1], &pt[1]);
        func_80047FF8(&d, &pt[2], &pt[2]);
        func_80047FF8(&d, &pt[3], &pt[3]);
        d.vx = -d.vx;
        d.vy = -d.vy;
        d.vz = -d.vz;
        func_80047FF8(&d, &pt[4], &pt[4]);
        func_80047FF8(&d, &pt[5], &pt[5]);
        func_80047FF8(&d, &pt[6], &pt[6]);
        func_80047FF8(&d, &pt[7], &pt[7]);
        func_80029060((s16 *)&pt[2], (s16 *)&pt[3], 0x800, (s16 *)&d);
        func_80029060((s16 *)&pt[2], (s16 *)&d, 0x400, (s16 *)&pt[2]);
        func_80029060((s16 *)&pt[3], (s16 *)&d, 0x400, (s16 *)&pt[3]);
        func_80029060((s16 *)&pt[6], (s16 *)&pt[7], 0x800, (s16 *)&d);
        func_80029060((s16 *)&pt[6], (s16 *)&d, 0x400, (s16 *)&pt[6]);
        func_80029060((s16 *)&pt[7], (s16 *)&d, 0x400, (s16 *)&pt[7]);
    }
}

typedef struct {
    s32 v0;
    s32 v1;
    s32 v2;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    u16 unk12;
    u16 unk14;
    u16 unk16;
    u16 unk18;
    u16 unk1A;
} Unk80048360;

extern s32 D_800B663C;

void func_80048360(Unk80048360 *f) {
    s16 i = 0;

    while (f[i].v0 != -1) {
        f[i].v0 = f[i].v0 * 8 + D_800B663C;
        f[i].v1 = f[i].v1 * 8 + D_800B663C;
        f[i].v2 = f[i].v2 * 8 + D_800B663C;
        f[i].unk12 = f[i].unk12 * 40;
        f[i].unk14 = f[i].unk14 * 40;
        f[i].unkC = f[i].unkC * 775 >> 10;
        f[i].unkE = f[i].unkE * 775 >> 10;
        f[i].unk10 = f[i].unk10 * 775 >> 10;
        f[i].unk16 = f[i].unk16;
        f[i].unk18 = f[i].unk18;
        f[i].unk1A = f[i].unk1A;
        i++;
    }
}

extern s16 D_800B60F4;
extern u8 D_801FA350[];
extern s32 D_801C1A34[];
extern Unk80048360 D_80092C88;
extern Unk80048360 D_80092B1C;
extern Unk80048360 D_80092DF4;
extern Unk80048360 D_80093078;
extern Unk80048360 D_80093024;
extern Unk80048360 D_80092F60;
extern Unk80048360 D_800929B0;
void func_800485EC();

void func_800484A4(void) {
    s32 n;
    Entry16 *e;
    s32 *base;

    if (D_800B60F4 == 0) {
        D_800B60F4 = -1;
        D_800B663C = func_8002826C((s32)D_801FA350);
        func_80048360(&D_80092C88);
        func_80048360(&D_80092B1C);
        func_80048360(&D_80092DF4);
        func_80048360(&D_80093078);
        func_80048360(&D_80093024);
        func_80048360(&D_80092F60);
        func_80048360(&D_800929B0);
        n = D_801C1A34[0];
        D_800B66AC = (Entry16 *)&D_801C1A34[1];
        base = D_801C1A34;
        while (n--) {
            e = D_800B66AC++;
            e->p = (int *)((s32)base + (s32)e->p);
        }
        D_800B66AC = (Entry16 *)&D_801C1A34[1];
        D_800B6544 = 0;
        D_800B62EC = (s32 *)D_801C1A34[0];
        D_800B604C->func = func_800485EC;
    }
}

typedef struct {
    s16 unk0;
} Unk800485EC;

void func_80071F48();
void func_8004FCD8(void);
void func_80071CCC(void);
extern void (*D_800B657C)(void);
extern s16 D_800B66DC;

void func_800485EC(void) {
    Unk800485EC *p = (Unk800485EC *)D_800B604C->vals;
    s16 i = 4;

    do {
        func_80047D78(D_800B6544);
        func_80048038(D_800B6544);
        D_800B6544++;
        if (D_800B6544 == (s32)D_800B62EC) {
            p->unk0 = 0;
            func_80071F48(D_800B5E4C, D_800B66DC + 0x13);
            D_800B657C = func_8004FCD8;
            D_800B604C->func = func_80071CCC;
            break;
        }
    } while (i--);
}

void func_800486B4(SVECTOR *pos, SVECTOR *vel, s32 count, s32 scale) {
    s32 unused;
    s32 i;

    for (i = 0; i < count; i++) {
        pos[i].vx += (vel[i].vx * scale) >> 12;
        pos[i].vy += (vel[i].vy * scale) >> 12;
        pos[i].vz += (vel[i].vz * scale) >> 12;
    }
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    u8 pad26[4];
    u8 unk2A;
} Unk80048748;

void func_80048748(Unk80048748 *src, Unk80048748 *dst) {
    dst->unk0 = src->unk0;
    dst->unk2 = src->unk2;
    dst->unk4 = src->unk4;
    dst->unk6 = src->unk6;
    dst->unk8 = src->unk8;
    dst->unkC = src->unkC;
    dst->unk10 = src->unk10;
    dst->unk14 = src->unk14;
    dst->unk16 = src->unk16;
    dst->unk18 = src->unk18;
    dst->unk1A = src->unk1A;
    dst->unk1E = src->unk1E;
    dst->unk20 = src->unk20;
    dst->unk22 = src->unk22;
    dst->unk24 = src->unk24;
    dst->unk2A = src->unk2A;
}

typedef struct {
    u8 pad0[0x1E];
    s16 unk1E;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
    u8 pad28[3];
    u8 unk2B;
} Unk80048808;

void func_80048808(Unk80048808 *p) {
    p->unk2B = 0;
    p->unk1E = 0x4920;
    p->unk20 = 0x4A60;
    p->unk22 = 0x4948;
    p->unk24 = 0x4948;
    p->unk26 = 0;
}


void func_80048830(void *anim, s16 idx) {
    Unk80048808 *p = anim;

    idx %= 16;
    if (D_800B61A4->unk1A != 0) {
        func_80048808(p);
        return;
    }
    p->unk2B = D_800928CC[idx].unkA;
    p->unk1E = D_800928CC[idx].unk0 * 40;
    p->unk20 = D_800928CC[idx].unk2 * 40;
    p->unk22 = D_800928CC[idx].unk4 * 40;
    p->unk24 = D_800928CC[idx].unk6 * 40;
    p->unk26 = D_800928CC[idx].unk8 * 40;
}

void func_8004896C(void *obj) {
    Unk80048808 *o = obj;
    s32 r;

    if (D_800B61A4->unk1A != 0) {
        func_80048808(obj);
        return;
    }
    r = (s16)func_80074910(16);
    o->unk2B = D_800928CC[r].unkA;
    if (o->unk2B == 2) {
        o->unk22 = D_800928CC[r].unk4 * 40;
        o->unk1E = D_800928CC[r].unk0 * 40;
    } else {
        o->unk1E = D_800928CC[(s16)func_80074910(16)].unk0 * 40;
        o->unk22 = D_800928CC[(s16)func_80074910(16)].unk4 * 40;
    }
    o->unk20 = D_800928CC[(s16)func_80074910(16)].unk2 * 40;
    o->unk26 = D_800928CC[(s16)func_80074910(16)].unk8 * 40;
    o->unk24 = D_800928CC[(s16)func_80074910(16)].unk6 * 40;
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 pad6[2];
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s16 unk14;
    s16 unk16;
    u8 pad18[2];
    s16 unk1A;
    u16 unk1C;
    u8 pad1E[0xA];
    s16 unk28;
    u8 unk2A;
} Unk80048B74;

void func_8004896C(void *obj);

void func_80048B74(Unk80048B74 *obj) {
    obj->unk8 = 0;
    obj->unk10 = 0;
    obj->unk4 = 0;
    obj->unk14 = 0;
    obj->unk16 = 0;
    obj->unkC = 0;
    obj->unk1C = 0xFFFF;
    obj->unk28 = 3500;
    obj->unk1A = 0x1000;
    obj->unk0 = obj->unk2 = 0;
    obj->unk2A = 0x40;
    func_8004896C(obj);
}

s32 func_80074910(s32);

int func_80048BD0(int i) {
    return (s16)func_80074910(*D_800B66AC[(s16)i].p);
}

typedef struct {
    u16 prevId;
    u16 id;
    u8 pad4[2];
    s16 unk6;
    u32 prevTime;
    u32 time;
    u32 unk10;
    u16 unk14;
    u16 unk16;
    u8 pad18[2];
    u16 unk1A;
    u16 unk1C;
    u16 unk1E;
} Anim;

void func_80048C14(anim, id, time, arg3, blend)
Anim *anim;
s16 id;
s16 time;
s16 arg3;
s16 blend;
{
    if (anim->unk1C != 0) {
        blend = 0;
        anim->unk1C = 0;
    }
    anim->prevId = anim->id;
    anim->prevTime = anim->time;
    if (time != -1) {
        anim->time = time;
    }
    anim->time = anim->time / D_800B66AC[id].p[2] * D_800B66AC[id].p[2];
    anim->id = id;
    anim->unk6 = arg3;
    if (blend != 0) {
        anim->unk16 = 1;
        anim->unk1A = 0x1000 / blend;
    } else {
        anim->unk16 = 0;
    }
}

void func_80048D08(Anim *anim, s16 id, s16 time, s16 arg3, s16 blend) {
    if ((s16)anim->id != id) {
        func_80048C14(anim, id, time, arg3, blend);
    }
}

typedef struct {
    s32 len;
    s32 pad4;
    s32 step;
} Unk80048D54_Seq;

typedef struct {
    u16 pad0;
    u16 seq;
    u16 pad4;
    u16 speed;
    u8 pad8[4];
    s32 frame;
    u32 blend;
    u16 flags;
    u16 state;
    u16 pad18;
    u16 blendSpeed;
} Unk80048D54_Anim;

s32 func_80048D54(void *obj) {
    Unk80048D54_Anim *a = obj;
    Unk80048D54_Seq *seq = (Unk80048D54_Seq *)D_800B66AC[a->seq].p;
    s16 ret = 0;
    s32 t;

    if (a->state == 2) {
        a->blend += a->blendSpeed * D_800B56A2;
        if (a->blend >= 0x1000) {
            a->state = 0;
            a->blend = 0x1000;
        }
    }
    t = a->speed * D_800B56A2 + a->frame;
    if (a->flags & 1) {
        if (a->speed == 0) {
            ret = -1;
        } else if (t + seq->step * 2 >= seq->len) {
            a->speed = 0;
            ret = -1;
        }
    }
    if (t >= seq->len) {
        ret = -1;
        t -= seq->len;
    }
    if (t < 0) {
        t += seq->len;
    }
    a->frame = t;
    return ret;
}

s32 func_80048E50(s16 a, s16 b) {
    return (a + b - 0x100) >> 6;
}

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_80048E70);

INCLUDE_RODATA("asm/dh3/nonmatchings/dh3", jtbl_80086D10);

typedef struct {
    u8 pad0[0x1C];
    SVECTOR rot;
    SVECTOR v;
    u8 pad2C[0x46];
    s16 unk72;
    u8 pad74[0x14];
    VECTOR base;
} Unk8004C828;

s32 func_80028BF0(void *p);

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
extern u8 D_800B56D0[];
extern int func_80071B7C(s32 a, s32 b, s32 t);
extern char *func_80077DC8(char *);
extern void func_800758C0(s32 x, s32 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);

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

extern VECTOR D_801F76D0;
extern struct Task *D_801F80BC;
extern void *D_801FAB78[];
extern u8 D_800B8730[];
void func_8006B48C(s16 id, s32 *box);
void func_8002C234(s16 a, void *p);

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
    D_800B604C = D_801F80BC;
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

extern void *D_801FAB78[];
void func_8004DB54();
void func_80054D3C(void);
void func_8004DCC4(s32 arg);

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
extern s16 D_800B5DE4;
extern s16 D_800B5DEC;
extern VECTOR D_80091BA8;
extern s16 D_800B56A2;
extern struct Task *D_801F80B0[];
extern int func_80071B7C(s32 a, s32 b, s32 t);
void func_80021AFC(void *p);
s16 func_800210B8(void *a, VECTOR *pos, s16 *rot);
s32 func_80028868(s32 value, s32 target, s32 step);
s32 func_8002881C(s32 value, s32 target, s32 step);
void func_80050758(void);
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

void func_8006B2B4(VECTOR *pos, s16 c, s16 size);
void func_8005FFCC(void *p);
void func_8004CE18(void);
void func_8006CD18(struct Task *t, s32 flag);
void func_8006CB7C(struct Task *t, s32 flag);
void func_80067F3C(void);
void func_8004D07C(void);
extern volatile s16 D_800B61AC;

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

extern s16 D_800B622C;
void func_8006CD18(struct Task *t, s32 flag);
void func_8006CB7C(struct Task *t, s32 flag);
void func_800669C0(Unk800B659C *obj, s16 side);
void func_8002C58C(void);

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
void func_8004DCC4();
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

extern s32 *D_800B6464;
extern void *D_800B5E4C;
extern s32 *D_800B65AC;
void *func_80071BB0(void *data, s16 i);
u32 func_80071BC8(void *data, s16 i);
s32 func_8002826C(s32 size);
void func_8004FF54(void);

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
extern s16 D_800B63EC;
extern VECTOR D_801984F0[];
extern VECTOR D_801FA448[];
extern s16 D_800B6294;
struct Task *func_80058418(s16 x, s16 z, u8 *obj, s32 type, s16 slot);
void func_80059DC0();
void func_800464FC();
void func_8006B454(void);
void func_8006B464(void);
void func_8006B46C(void);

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


typedef struct {
    s32 unk0;
    u8 pad4[0xC];
} Unk801984F4;

extern Unk801984F4 D_801984F4[];

void func_8004E1B0(void) {
    s16 i = 0xB;

    do {
        D_801984F4[i].unk0 = 0;
    } while (i--);
}

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_8004E1E4);

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_8004ED7C);

extern s16 D_800B63EC;
extern VECTOR D_801FA448[];

void func_8004FB4C(void) {
    VECTOR v;
    s16 i;
    s16 j;
    u8 k;
    s32 d;
    s32 best;
    u8 bestk;

    i = 0x7F;
    do {
        j = 0x3F;
        do {
            k = D_800B63EC;
            best = 32000;
            bestk = 0xFF;
            while (k--) {
                v.vx = (j << 12) + 0x800;
                v.vz = (i << 12) + 0x800;
                d = func_80028A48(&v, &D_801FA448[k]);
                if (d < best) {
                    best = d;
                    bestk = k;
                }
            }
            D_800B62C4[(j & 0x3F) + ((i & 0x7F) << 6)].unk5 = bestk;
        } while (j--);
    } while (i--);
}

extern s32 *D_800B6074;
extern s16 D_800B66DC;
extern s16 D_800B5EA4;
extern s16 D_800B5D5C;
s32 func_80071B54(s32 arg);

void func_8004FC6C(void) {
    D_800B6074 = D_800B6464;
    D_800B6464 = (s32 *)((u8 *)D_800B6464 + func_80071B54(D_800B66DC + 0x20));
    D_800B5EA4 = 100;
    D_800B5D5C = 6;
    func_800728A4();
}

extern s16 D_800B8520;
extern s16 D_800B851E;
extern s32 *D_800B65E4;
void func_80029854(void);
extern s16 D_800B6674;
extern void (*D_800B657C)(void);
void func_80071CCC(void);
void func_8004FEC0(void);

void func_8004FCD8(void) {
    s16 *state = (s16 *)D_800B604C->vals;

    D_800B8520 = 7;
    D_800B851E = 10;
    switch (*state) {
    case 0:
        D_800B6674 = 4;
        D_800B5EA4 = 30;
        func_80029854();
        break;
    case 1:
        D_800B6674 = 5;
        D_800B5EA4 = 40;
        func_8004DE58();
        break;
    case 2:
        D_800B6674 = 6;
        func_8004FEC0();
        break;
    case 3:
        D_800B6674 = 7;
        func_8001E83C();
        break;
    case 5:
        D_800B6674 = 8;
        func_8003F7B4();
        break;
    case 6:
        D_800B6674 = 9;
        func_8003F868();
        break;
    case 8:
        D_800B6674 = 10;
        D_800B5EA4 = 50;
        func_8004E1B0();
        func_80042538(func_80071BB0(D_800B5E4C, 8));
        break;
    case 9:
        D_800B6674 = 11;
        D_800B5EA4 = 75;
        func_80071F48(D_800B6464, D_800B66DC + 0x20);
        D_800B657C = func_8004FC6C;
        D_800B65E4 = D_800B6464;
        D_800B604C->func = func_80071CCC;
        return;
    }
    (*state)++;
}

INCLUDE_RODATA("asm/dh3/nonmatchings/dh3", D_80086DB4);

INCLUDE_RODATA("asm/dh3/nonmatchings/dh3", D_80086DC0);

INCLUDE_RODATA("asm/dh3/nonmatchings/dh3", D_80086DCC);

INCLUDE_RODATA("asm/dh3/nonmatchings/dh3", D_80086DD8);

INCLUDE_RODATA("asm/dh3/nonmatchings/dh3", D_80086EA8);

INCLUDE_RODATA("asm/dh3/nonmatchings/dh3", D_80086EB8);

extern s32 *D_800B5E74;

void func_8004FEC0(void) {
    D_800B5D3C = func_80071BB0(D_800B5E4C, 3);
    D_800B6544 = 0;
    D_800B62EC = D_800B6464;
    D_800B5D04 = func_80071BC8(D_800B5E4C, 3);
    D_800B5E74 = D_800B6464;
    D_800B6464 = (s32 *)((u8 *)D_800B6464 + D_800B5D04);
    D_800B604C->saved = D_800B604C->func;
    D_800B604C->func = func_8004FF54;
}

extern s32 *D_800B62EC;
extern s32 *D_800B5D3C;
extern s32 D_800B6544;
extern s32 D_800B5D04;

void func_8004FF54(void) {
    u16 i;

    i = 0x3FF;
    do {
        *D_800B62EC++ = *D_800B5D3C++;
    } while (i--);
    D_800B6544 += 0x1000;
    if (D_800B6544 >= D_800B5D04) {
        D_800B604C->func = D_800B604C->saved;
    }
}

extern Unk800B5F34 *D_800B572C;
extern s16 D_800B653C;
extern s16 D_800B6684;
extern s32 D_800B5EF4;
extern s16 D_800B64EC;
extern s16 D_800B5CE8;
extern s16 D_800B63BC;
extern s16 D_800B611C;
extern s16 D_800B64B4;
extern s16 D_800B5DD4;
extern s16 D_800B649C;
void func_80029648(void);
void func_8003AD48(s32 *p);
void func_8003A7D8(s32 *p);
void func_8001E8D8(void);
void func_8006FC14(void);
void func_80025460(void);

void func_8004FFE4(s16 level) {
    func_80029648();
    D_800B572C = D_80091708;
    if (level == 12) {
        D_800B650C = D_800B6294 = D_800936C4[D_800B640C].unk2 + 1;
    } else {
        D_800B650C = D_800B6294 = 1;
    }
    D_800B653C = 2;
    func_80022160();
    D_800B5DD4 = 0;
    D_800B5EF4 = 0;
    D_800B64EC = 0;
    D_800B5CE8 = 0;
    D_800B649C = 0;
    D_800B6664 = 0;
    D_800B63BC = 0;
    if (D_800B6684 == 0) {
        func_8003AD48(D_800B6074);
        func_8003A7D8(D_800B5E74);
        func_8001E8D8();
        D_800B6684 = -1;
    }
    func_8004E1E4();
    func_8004FB4C();
    func_8006FC14();
    if (D_800B5D0C == 3 || D_800B5D0C == 5) {
        func_80025460();
    }
    D_800B611C = level;
    D_800B6364 = 24;
    D_800B64B4 = D_800B640C;
    func_8005D2B0();
    D_800B61DC = 0;
}

extern SVECTOR D_800B5880;
extern s16 D_800B635C;
void func_8001FAF4(void);

void func_8005017C(void) {
    Unk80021FC4 *p = (Unk80021FC4 *)D_800B604C->vals;
    Unk80021FC4_Src *src = (Unk80021FC4_Src *)D_801F80BC->vals;
    VECTOR unused;
    SVECTOR vel = D_800B5880;

    func_80028310(&p->rot, &vel, &src->pos, &D_801981F4);
    func_8002924C(&src->pos, &D_801981F4, &D_800B6124);
    D_800B635C = -1;
    p->rot.vy += D_800B56A2 * 4;
    func_800221C8();
    func_8001FAF4();
}

void func_8005017C(void);

void func_80050244(void) {
    struct Task *t = D_800B604C;
    s16 *d = (s16 *)t->vals;

    d[0xE] = 0;
    d[0xF] = 0;
    d[0x10] = 0;
    t->func = func_8005017C;
}

void func_80050274(void) {
}

typedef struct {
    u8 pad0[0x20];
    u16 unk20;
    u16 unk22;
    s32 unk24;
} Unk8005027C;

extern s16 D_800B611C;
extern s16 D_800B6424;
extern s16 D_800B5F74;
extern Unk8015EB3C D_8018CC68;
void func_80050688(void);
void func_80050758(void);
s32 func_800691E8(Unk8015EB3C *arg0, s32 arg1);
void func_80067DEC(s16 voice);

void func_8005027C(void) {
    Unk8005027C *p;
    s16 n;

    if (D_801F80B0[8] == NULL) {
        return;
    }
    p = (Unk8005027C *)D_801F80B0[8]->vals;
    if (D_800B66DC == 5 || D_800B611C == 5) {
        return;
    }
    n = ++D_800B650C;
    D_800B6424 = 0;
    if (D_801984F4[n].unk0 != 0) {
        func_80050688();
        func_80050758();
        func_80041D04(0, 0, 0, D_801984F0[D_800B650C].vx);
    } else if (D_800B6294 >= n) {
        func_80050688();
        func_80050758();
    } else {
        func_80050688();
        p->unk24 = p->unk20 * (p->unk22 << 6);
        func_80050758();
        if (D_800B5F74 == 0) {
            D_800B5F74 = -1;
            D_8018CC68.unk0 = 0;
            D_8018CC68.unk2 = 0;
            D_8018CC68.unk4 = 0x3FFF;
            D_8018CC68.unk6 = 0x400;
            D_8018CC68.unk8 = 0x2A;
            D_8018CC68.unk16 = 0x400;
            func_800691E8(&D_8018CC68, (s32)func_80067DEC);
            func_800691E8(&D_8018CC68, (s32)func_80067DEC);
            D_8018CC68.unk0 = 0x1000;
            D_8018CC68.unk4 = 0x3FFF;
            D_8018CC68.unk2 = 10;
            D_8018CC68.unk6 = 0x400;
            D_8018CC68.unk8 = 0x2A;
            D_8018CC68.unk16 = 0x400;
            func_800691E8(&D_8018CC68, (s32)func_80067DEC);
            func_800691E8(&D_8018CC68, (s32)func_80067DEC);
        }
    }
}

extern VECTOR D_801CA284;
extern s16 D_800B6294;

void func_800504A4(void) {
    s16 n = D_800B650C;

    if (n == D_800B6294 + 1) {
        D_800B66DC = -1;
        D_800B640C++;
        D_800B6504 = D_800936C4[D_800B640C].unk0;
    }
    if (D_801984F0[n].vy != 0) {
        D_801CA284.vx = D_801984F0[n - 1].vx;
        D_801CA284.vy = D_801984F0[n - 1].vy;
        D_801CA284.vz = D_801984F0[n - 1].vz;
    } else {
        D_801CA284.vx = D_801984F0[n].vx;
        D_801CA284.vy = D_801984F0[n].vy;
        D_801CA284.vz = D_801984F0[n].vz;
    }
    func_80072A40(0x20);
    func_8003F57C();
    D_800B650C++;
    func_80050DFC();
}

extern VECTOR D_801984F0[];
extern VECTOR D_801CA284;
void func_8003F57C(void);

void func_8005061C(void) {
    D_800B650C = 1;
    D_801CA284.vx = D_801984F0[0].vx;
    D_801CA284.vy = D_801984F0[0].vy;
    D_801CA284.vz = D_801984F0[0].vz;
    func_80072A40(0x20);
    func_8003F57C();
    func_80050DFC();
}

extern s16 D_801FACB6[];

typedef struct {
    u8 pad0[0x20];
    s16 unk20;
    s16 unk22;
    s32 unk24;
    u8 pad28[2];
    s16 unk2A;
    s16 unk2C;
    s16 unk2E;
    s16 unk30;
    u8 pad32[0xC2];
    s16 unkF4;
    u8 padF6[2];
    s16 unkF8;
    s16 unkFA;
    s16 unkFC;
} Unk80050688;

void func_80050688(void) {
    Unk80050688 *p;

    if (D_801F80B0[8] != NULL) {
        p = (Unk80050688 *)D_801F80B0[8]->vals;
        p->unk20 = 60;
        p->unk22 = 16;
        p->unk24 = D_801FACB6[D_800B650C] << 6;
        p->unk2A = -1;
        p->unk2C = 32;
        p->unk2E = 42;
        if (D_800B6614->unk178A == 0) {
            p->unk30 = 0xD4;
        } else {
            p->unk30 = 0xB8;
        }
        p->unkF4 = 0;
        p->unkF8 = 0;
        p->unkFA = 0;
        p->unkFC = 32;
        D_800B61DC = 0;
    }
}

extern struct Task *D_801F80D0;

void func_80050730(void) {
    if (D_801F80D0 != NULL) {
        ((s16 *)D_801F80D0->vals)[0x77] = -1;
    }
}

void func_80050758(void) {
    if (D_801F80D0 != NULL) {
        ((s16 *)D_801F80D0->vals)[0x77] = 0;
    }
}

typedef struct {
    u8 pad0[8];
    s16 unk8[16];
    s16 unk28[16];
    s32 unk48;
    s32 unk4C;
    s16 unk50;
    s16 unk52;
} Unk80050780;

extern s16 D_800B6126;
void func_800687A8();
void func_8005090C(void);

void func_80050780(void) {
    Unk80050780 *p = (Unk80050780 *)D_800B604C->vals;
    s16 i;

    func_800687A8(0x11);
    D_800B604C->flags = 0x21;
    if (D_800B5D74 != 0) {
        func_8005085C();
        func_800728A4();
        return;
    }
    i = 15;
    p->unk50 = -D_800B6126 & 0xFFF;
    do {
        p->unk8[i] = func_80074910(0xB4);
        p->unk28[i] = 0;
    } while (i--);
    p->unk52 = 0x19;
    p->unk48 = 0x2000;
    p->unk4C = 0x200;
    D_800B604C->func = func_8005090C;
}

s16 func_8006F7DC(s32 a, s32 b, s32 i);

s16 func_8005085C(void) {
    s16 r;

    if (D_800B5D74) {
        r = func_8006F7DC(0x20C, 0x3E80, 0);
        func_8006F7DC(0x400, 0x4268, 1);
        func_8006F7DC(0x5F4, 0x445C, 2);
        func_8006F7DC(0x7E8, 0x4650, 3);
    } else {
        r = func_8006F7DC(0x400, 0x3E80, 0);
        func_8006F7DC(0x7E8, 0x4268, 1);
        func_8006F7DC(0xFB8, 0x445C, 2);
        func_8006F7DC(0x1788, 0x4650, 3);
    }
    return r;
}

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_8005090C);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5888);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5890);

s16 D_800B5898 = 0;

s16 D_800B589A = 0;

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B589C);

void func_80050D40(s16 *angle, s16 *speed) {
    s16 i = 15;
    s16 n;

    while (1) {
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
        n = i--;
        if (n == 0) break;
    }
}

void func_80050688(void);
void func_80050758(void);
void func_800511D8(void);

void func_80050DC4(void) {
    func_80050688();
    func_80050758();
    D_800B604C->func = func_800511D8;
}

typedef struct {
    u8 pad0[0x8];
    s16 unk8;
    u8 padA[0x1E];
    s32 unk28;
    u8 pad2C[0x24];
    VECTOR unk50;
    u8 pad60[0xFA];
    s16 unk15A;
    u8 pad15C[0x70];
    s16 unk1CC;
} Unk80050DFC;
extern struct Task *D_801F80B0[];
extern struct Task *D_801F80AC[];
extern Unk800936C4 D_800936C4[];
extern VECTOR D_8018CD94[];
extern s16 D_800B5732;
extern s16 D_800B5DFC;
void func_800689B0(void);
void func_80068B48(void);
void func_8006E2C4(void);

void func_80050DFC(void) {
    Unk80050DFC *p = (Unk80050DFC *)D_801F80B0[3]->vals;

    D_800B5732 = 0;
    func_80068C70();
    func_800689B0();
    func_80068B48();
    func_8003F57C();
    if (D_800B5F4C <= 0) {
        D_800B5D0C = 4;
        return;
    }
    if (D_800B5D0C == 5) {
        D_800B653C = 1;
        if (D_800B66DC == 0) {
            p->unk15A = 0x38;
        } else {
            p->unk15A = 1;
        }
        p->unk1CC = 0;
        func_8003F9A0((Unk80040450 *)p);
    } else {
        if (D_800B5D74 != 0) {
            p->unk50.vx = D_8018CD94[(s16)D_800936C4[D_800B640C].unk2].vx << 5;
            p->unk50.vy = D_8018CD94[(s16)D_800936C4[D_800B640C].unk2].vy << 5;
            p->unk50.vz = D_8018CD94[(s16)D_800936C4[D_800B640C].unk2].vz << 5;
            D_800B653C = 2;
            D_800B659C->unk22 = 0x800;
            func_8006B48C(0x16, &p->unk28);
        } else {
            p->unk50.vx = D_801CA284.vx << 5;
            p->unk50.vy = D_801CA284.vy << 5;
            p->unk50.vz = D_801CA284.vz << 5;
            D_800B659C->unk22 = D_800B6134;
            func_8006B48C(D_800B653C + 0x14, &p->unk28);
        }
        func_8002C234(D_800B653C, p);
    }
    D_800B659C->unk20 = 0;
    D_800B659C->unk24 = 0;
    func_80050730();
    func_8006E2C4();
    if (D_800B5D74 == 0 && D_800B650C == 1) {
        D_801F80B0[9] = func_80072768(D_801F80AC[0], func_80023694, 0xBC);
        D_801F80B0[0]->func = func_80023374;
        func_8006B48C(D_800B653C + 0x14, &p->unk28);
        func_8002C234(D_800B653C, p);
        func_8002BFF4((Unk8002BFF4_Model *)D_801FAB78[p->unk8], (Unk8002BFF4_Model *)D_800B8730);
        D_801F80B0[3]->func = func_8002C58C;
    } else {
        D_801F80B0[3]->func = func_8002B5A8;
        D_800B650C--;
        D_801F80B0[0]->func = func_80023310;
        func_8005027C();
        func_8006B48C(D_800B653C + 0x14, &p->unk28);
        func_8002C234(D_800B653C, p);
        func_8002BFF4((Unk8002BFF4_Model *)D_801FAB78[p->unk8], (Unk8002BFF4_Model *)D_800B8730);
    }
    D_800B61DC = 0;
    D_800B5DFC = 4;
}

extern s16 D_800B5F4C;

void func_8005119C(void) {
    if (D_800B61A4->unk2 == 0) {
        D_800B5F4C--;
    }
}

extern s16 D_800B66DC;
extern s16 D_800B61DC;
extern s16 D_800B6374;
extern s16 D_800B6424;
s16 func_80039A78(s32 a, s16 b);

typedef struct {
    u8 pad0[0x24];
    s32 unk24;
    u8 pad28[0xC6];
    s16 unkEE;
    u8 padF0[2];
    s16 unkF2;
    u8 padF4[6];
    s16 unkFA;
    s16 unkFC;
} Unk800511D8;

void func_800511D8(void) {
    Unk800511D8 *p = (Unk800511D8 *)D_800B604C->vals;
    s32 n;
    s32 sec;

    if (D_800B5D0C == 5 || p->unkEE != 0 || D_800B61A4->unk4 == 0 || D_800B66DC == 5) {
        return;
    }
    if (p->unk24 < 0x780) {
        n = (30 - p->unk24 / 64) * 136;
        if (n > 0x1000) {
            n = 0x1000;
        }
    } else {
        n = 0;
    }
    if (D_800B56A2 != 0) {
        p->unk24 -= func_80071B7C(0x20, 1, n);
    }
    if (p->unk24 < 0) {
        p->unk24 = 0;
    }
    if (p->unk24 < 0x20 && D_800B6424 == 0) {
        D_800B6374 = 0x2B;
        D_800B6424 = -1;
    }
    if (p->unk24 < 0x200) {
        p->unkF2 = (0x200 - p->unk24) * 24;
        if (p->unkF2 > 0x1000) {
            p->unkF2 = 0x1000;
        }
        p->unkF2 = func_80071B7C(0, 0x1000, p->unkF2);
    } else {
        p->unkF2 = 0;
    }
    sec = (p->unk24 + 63) / 64;
    if (p->unkFA != 0) {
        if (p->unkFC != 0) {
            func_80039A78(sec, --p->unkFC);
        }
    } else if (func_80039A78(sec, p->unkFC)) {
        if (func_80072374(func_80050780, 0x54) != NULL) {
            p->unkFA = -1;
            D_800B61DC = -1;
            func_8005119C();
        }
    }
}

extern s16 D_800B5DF4;

void func_80051410(void) {
    D_800B5DF4 = -1;
}

extern volatile s32 D_800B6284[];
extern u16 D_800972F8;
extern u16 D_800972FA;
extern u16 D_80097300;

void func_80051424(void) {
    if ((D_800972FA & D_800B6284[0]) || (D_80097300 & D_800B6284[0])) {
        func_80069894();
        D_800B6614->unk1780++;
    }
    if (D_800972F8 & D_800B6284[0]) {
        func_80069894();
        D_800B6614->unk1780--;
    }
    D_800B6614->unk1780 &= 7;
}

extern volatile s32 D_800B6284[];
extern u16 D_800972F4[];
extern s16 D_801F7524;
extern s16 D_801F7528;
extern s16 D_800B5DC4;

void func_80051500(void) {
    if (D_800B5DC4 == 3) {
        if (D_801F7524 > 0x80) {
            if (D_800B5898 != 0) {
                D_800B6284[0] |= D_800972F4[6];
                *(volatile s32 *)D_800B64FC |= D_800972F4[6];
            }
            D_800B5898 = 0;
        } else {
            D_800B5898 = -1;
        }
        if (D_801F7528 > 0x80) {
            if (D_800B589A != 0) {
                D_800B6284[0] |= D_800972F4[6];
                *(volatile s32 *)D_800B64FC |= D_800972F4[6];
            }
            D_800B589A = 0;
        } else {
            D_800B589A = -1;
        }
    }
}

extern s16 D_800B5DC4;
extern u8 D_80091A28[];
extern u8 D_80091A14[];

u8 *func_8005160C(void) {
    if (D_800B5DC4 == 3) {
        return D_80091A28;
    }
    return D_80091A14;
}

extern s16 D_800B5D0C;
extern s16 D_800B5F54;
extern s16 D_800B61C4;
extern s32 D_800B5CD0;
extern s32 D_800B5EDC;
extern s16 D_800B5F4C;
extern s16 D_800B640C;
extern s32 D_800B5F8C;
extern volatile s16 D_800B61AC;

void func_80051638(void) {
    D_800B5D0C = 3;
    D_800B5F54 = 1;
    D_800B61C4 = 0;
    D_800B5CD0 = 0;
    D_800B5EDC = 0;
    D_800B5F4C = 3;
    D_800B5F8C = 0;
    D_800B61AC = 3;
    D_800B640C = 0;
    D_800B6504 = D_800936C4[0].unk0;
}

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_800516A0);

extern s16 D_800B5D0C;

void func_800517DC(void) {
    D_800B5D0C = 9;
}

typedef struct {
    u8 pad0[0x1C];
    void *menu;
    s16 unk20[6];
    s16 unk2C[6];
    s16 unk38;
    s16 pad3A;
    s16 unk3C;
    s16 pad3E;
    s16 unk40;
} Unk800517F0;

void func_800517F0(Unk800517F0 *p) {
    s16 i;

    p->unk40 = 0;
    i = 5;
    do {
        p->unk2C[i] = 0;
        p->unk20[i] = 0x1000;
    } while (i--);
    p->unk38 = 0;
    p->unk2C[0] = 2;
    p->unk3C = 0;
}

typedef struct {
    u8 pad0[0x1C];
    u8 *unk1C;
} Unk80051864;

void func_800517F0();
extern u8 D_800931FC[];

void func_80051834(Unk80051864 *obj) {
    obj->unk1C = D_800931FC;
    func_800517F0(obj);
}

typedef struct {
    u8 pad0[0x3A];
    s16 unk3A;
} Unk8005185C;

void func_8005185C(Unk8005185C *obj) {
    obj->unk3A = 0;
}

extern u8 *D_800BA6EC[];
extern s16 D_800B5DC4;
extern u8 D_8009330C[];
extern u8 D_80093394[];
void func_800517F0();

void func_80051864(Unk80051864 *obj, s16 i) {
    u8 *p = D_800BA6EC[i];

    obj->unk1C = p;
    if (p == D_8009330C && D_800B5DC4 == 3) {
        obj->unk1C = D_80093394;
    }
    func_800517F0(obj);
}

void func_800518CC(Unk8005185C *obj) {
    obj->unk3A = 0;
}

void func_800518D4(Unk8005185C *obj) {
    D_800B5D0C = 2;
    obj->unk3A = 0;
}

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_800518E8);

extern void SetPolyG4(POLY_G4 *p);
extern void *D_800B63AC;
extern u32 *D_800B62CC;
extern void AddPrim(void *ot, void *p);

void func_80051C14(s16 t, s32 y) {
    s16 top = y - 8;
    s16 bottom = y + 8;
    POLY_G4 *p = D_800B63AC;
    s16 c;

    p->x0 = p->x2 = 0xC0;
    p->x1 = p->x3 = 0x11A;
    p->y0 = p->y1 = top;
    p->y2 = p->y3 = bottom;
    p->r0 = 0x64;
    p->g0 = 0;
    p->b0 = 0;
    p->r2 = 0x64;
    p->g2 = 0;
    p->b2 = 0;
    p->r3 = 0xA0;
    p->g3 = 0x3C;
    p->b3 = 0x1E;
    p->r1 = 0xA0;
    p->g1 = 0x3C;
    p->b1 = 0x1E;
    SetPolyG4(p);
    AddPrim(D_800B62CC + 2, p++);
    p->x0 = p->x2 = func_80071B7C(0xC0, 0x106, t);
    p->x1 = p->x3 = func_80071B7C(0xC4, 0x11A, t);
    p->y0 = p->y1 = y - 9;
    p->y2 = p->y3 = y + 9;
    c = func_80071B7C(0x78, 0xFF, t);
    p->r0 = c;
    p->g0 = c;
    p->b0 = c;
    p->r1 = c;
    p->g1 = c;
    p->b1 = c;
    c >>= 1;
    p->r2 = c;
    p->g2 = c;
    p->b2 = c;
    p->r3 = c;
    p->g3 = c;
    p->b3 = c;
    SetPolyG4(p);
    AddPrim(D_800B62CC + 1, p++);
    D_800B63AC = p;
}

extern volatile s32 D_800B6284[];
extern u16 D_80097300;
extern s16 D_801F7520;

void func_80051DA4(void) {
    s16 v;

    func_80051500();
    v = D_801F7520 * 16;
    if (D_80097300 & D_800B6284[0]) {
        D_800B61A4->unk1C = v;
        D_800B61A4->unk8 = v;
        D_800B61A4->unk10 = v;
    }
    if (v < 0) {
        v = 0;
    }
    if (v >= 0xFFF) {
        v = 0x1000;
    }
    if (v < D_800B61A4->unk8) {
        D_800B61A4->unk8 = v;
    }
    if (D_800B61A4->unk10 < v) {
        D_800B61A4->unk10 = v;
    }
}

typedef struct {
    s32 vol;
    u8 pad4[0x10];
} Unk80051E7C_Ch;

typedef struct {
    u8 pad0[0x20];
    Unk80051E7C_Ch ch[1];
} Unk80051E7C_Chs;

typedef struct {
    u8 pad0[0x1C];
    Unk80051E7C_Chs *chs;
    u8 pad20[0x18];
    s16 cur;
} Unk80051E7C;

extern u32 D_800B5FC4[];
extern u16 D_800972F8;

void func_80051E7C(Unk80051E7C *s) {
    Unk80051E7C_Chs *chs = s->chs;

    if (D_800972FA & D_800B5FC4[0]) {
        chs->ch[s->cur].vol = func_8002881C((s16)chs->ch[s->cur].vol, 0x1000, 0x80);
        func_80053AA8();
    }
    if (D_800972F8 & D_800B5FC4[0]) {
        chs->ch[s->cur].vol = func_8002881C((s16)chs->ch[s->cur].vol, 0, 0x80);
        func_80053AA8();
    }
}

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_80051F74);

extern Unk801FA658 D_801FA658[];
extern volatile s16 D_800B61FC;
extern volatile s16 D_800B66B4;
extern s16 D_800B666C;
extern DRAWENV *PutDrawEnv(DRAWENV *env);
extern void DrawOTag(u32 *ot);
extern u32 *ClearOTagR(u32 *ot, s32 n);
extern int VSync(int mode);
void func_80068DCC(void);
void func_80073F2C(void);

void func_80052638(void) {
    s16 buf;
    s16 idx;
    u8 unused[8];

    D_800B5F34 = D_80091708;
    func_80068DCC();
    func_80073F2C();
    idx = D_800B6694;
    D_800B6694 = D_800B6694 + 1;
    buf = D_800B5F34[idx].unk0;
    if (D_800B5F34[D_800B6694].unk0 == -1) {
        D_800B6694 = 0;
    }
    if (buf != D_800B5F34[D_800B6694].unk0) {
        if (D_800B5F34[D_800B6694].unk0 == D_800B61FC) {
            VSync(0);
        }
        D_800B66B4 = buf;
    }
    PutDrawEnv(&D_801FA658[D_800B5F34[D_800B6694].unk2].draw);
    DrawOTag(D_800B62CC + 0x3FF);
    DrawSync(0);
    D_800B666C = (D_800B666C + 1) & 1;
    D_800B56AC++;
    ClearOTagR(D_800B62CC, 3);
}

void func_80052818(void) {
    u8 unused[24];
}

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_80052824);

extern u8 D_800B56E4[];
extern u8 D_800B56D8[];
extern char D_80091A3C[];
extern char D_80091A5C[];
extern s32 D_800B5FC8;
void func_80068DCC(void);
void func_80052824(void *p, s32 a, s32 b, s32 c);
void func_80051F74(void *p, s32 a, s32 b);

void func_80052C70(void) {
    void *p = D_800B604C->vals;

    func_80051500();
    func_80068DCC();
    if (D_800B5D0C == 9) {
        func_800728A4();
        return;
    }
    func_800758C0(0xA0, 0x4B, func_80077DC8(D_80091A3C), 0xA28, 0x800, D_800B56E4, D_800B56D8);
    func_800758C0(0xA0, 0x87, func_80077DC8(D_80091A5C), 0x800, 0x400, D_800B56D8, D_800B56E4);
    func_80052824(p, 0, 0, 0);
    func_80051F74(p, 0, 0);
    if (*(volatile u32 *)D_800B5FC4 != 0 || D_800B5FC8 != 0) {
        D_800B6614->unk178E = 0;
    }
}

typedef struct {
    u8 pad0[0x1C];
    u8 *table;
    u8 pad20[0x26];
    s16 unk46;
} Unk80052DB4;

extern u8 D_8009363C[];
extern u8 D_800935B4[];
void func_80051500(void);
void func_80052C70(void);

void func_80052DB4(void) {
    Unk80052DB4 *p = (Unk80052DB4 *)D_800B604C->vals;

    func_80053B84();
    func_80068C70();
    func_80051500();
    if (D_800B6614->maps[D_800B6614->unk1780][0x18]) {
        p->table = D_8009363C;
    } else {
        p->table = D_800935B4;
    }
    p->unk46 = 1;
    func_800517F0((Unk800517F0 *)p);
    D_800B604C->func = func_80052C70;
}

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_80052E70);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B58A4);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B58A8);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B58AC);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B58C0);

typedef struct {
    u8 pad0[0x18];
    s16 unk18;
    u8 pad1A[0x24];
    s16 unk3E;
    u8 pad40[2];
    s16 unk42;
    s16 unk44;
} Unk80053644;

extern s16 D_800B6434;
extern s16 D_800B66D4;
extern u8 D_800931FC[];
extern u8 D_80093284[];
extern u8 D_8009330C[];
extern u8 D_8009341C[];
extern u8 D_800934A4[];
extern u8 D_8009352C[];
extern u8 *D_800BA6F0;
extern u8 *D_800BA6F4;
extern u8 *D_800BA6F8;
extern u8 *D_800BA6FC;
extern u8 *D_800BA700;
extern u8 *D_800BA704;
extern u8 *D_800BA708;
void func_80052E70(void);

void func_80053644(void) {
    Unk80053644 *d;

    d = (Unk80053644 *)D_800B604C->vals;
    D_800B604C->unk28 = 0xFF;
    D_800B604C->unk29 = 0;
    D_800B604C->unk2A = 0;
    d->unk18 = -1;
    d->unk3E = 0;
    d->unk42 = -1;
    d->unk44 = 0;
    D_800B6434 = 0;
    D_800B66D4 = 0;
    D_800BA6F0 = D_800931FC;
    D_800BA6F4 = D_800931FC;
    D_800BA6F8 = D_80093284;
    D_800BA6FC = D_8009330C;
    D_800BA700 = D_8009341C;
    D_800BA704 = D_800934A4;
    D_800BA708 = D_8009352C;
    D_800B604C->func = func_80052E70;
}

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_80053718);

void func_80053718(void);

void func_80053A3C(void) {
    func_80072374(func_80053718, 2);
}

extern s16 D_800B65DC;
extern s16 D_800B65FC;
extern s16 D_800B628C;
extern s16 D_800B6254;
extern s16 D_800B6256;

void func_80053A64(void) {
    D_800B65DC = 0x30;
    D_800B65FC = 0x32;
    D_800B628C = 0x190;
    D_800B6254 = 0x580;
    D_800B6256 = 0x400;
}

void func_80053AA8(void) {
}

void func_80053AB0(void) {
    SpuCommonAttr attr;

    attr.mvol.left = 0x3FFF;
    attr.mvol.right = 0x3FFF;
    attr.cd.volume.left = func_80071B7C(0, 0x3FFF, D_800B6614->unk1784);
    attr.cd.volume.right = func_80071B7C(0, 0x3FFF, D_800B6614->unk1784);
    attr.mask = 0xC3;
    SpuSetCommonAttr(&attr);
}

void func_80053B1C(void) {
    SpuCommonAttr attr;

    attr.mvol.left = 0;
    attr.mvol.right = 0;
    attr.cd.volume.left = 0;
    attr.cd.volume.right = 0;
    attr.mask = 0xC3;
    SpuSetCommonAttr(&attr);
}

void func_80053B54(void) {
    SpuCommonAttr attr;

    attr.cd.volume.left = 0;
    attr.cd.volume.right = 0;
    attr.mask = 0xC0;
    SpuSetCommonAttr(&attr);
}

void func_80053B84(void) {
    SpuCommonAttr attr;

    attr.mvol.left = 0x3FFF;
    attr.mvol.right = 0x3FFF;
    attr.mask = 0x3;
    SpuSetCommonAttr(&attr);
}

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_80053BB8);

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_8005420C);

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_800545F8);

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

extern Unk8015EB3C D_8018CC68;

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

void func_8006B42C(void);
void func_80068BD4(s16);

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

extern s16 D_800B605C;
extern VECTOR D_801FA648;
extern s16 D_800B5DD4;
extern SVECTOR D_800B5D54;
extern void func_8003C6B8(VECTOR *pos);
void func_800606D8(VECTOR *pos);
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
extern s16 D_800B5E84;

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

extern struct Task *D_801F80DC;
extern s16 D_800B5E84;
s16 func_80054EB0(VECTOR *pos, s16 angle);
extern struct Task *D_801F80BC;
struct Task *func_80072768(struct Task *parent, void (*fn)(), s16 size);
void func_80058154(void);
extern s32 func_8005648C(s32 size, struct Task *t);

s16 func_80055018(u16 type, u16 x, u16 z) {
    char buf[200];
    VECTOR v;
    Unk80055018 *d = (Unk80055018 *)D_801F80DC->vals;
    VECTOR *pl = (VECTOR *)((u8 *)D_801F80BC->vals + 0x10);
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
    t = func_80072768(D_801F80BC, func_80058154, 0xC4);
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
extern struct Task *D_801F80B0[];
extern s16 D_80093894[];
extern s16 D_8009386C[];
extern s16 D_800B56B4;
extern s16 D_800B6454;
void func_80057CE4(void);

s32 func_80055180(u16 a, u16 x, u16 z, s16 k) {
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

extern struct Task *D_801F80DC;

void func_800555EC(void) {
    Unk800555EC *p = (Unk800555EC *)D_801F80DC->vals;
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

extern s16 D_800B5E84;
extern s16 D_800B62A4;
extern s16 D_800B6454;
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

extern s16 D_800B56B4;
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

extern s16 D_800B5EE4;
void func_80056B08();
void func_8005676C(s32 a, s32 b);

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

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_800558FC);

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_80055A9C);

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
void func_80055A9C(Unk800562F8 *a, Unk800562F8 *b, s32 c, s32 d);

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
    Unk8005648C *p = (Unk8005648C *)D_801F80DC->vals;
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
extern s16 D_800B64E4;

s16 func_800564EC(s16 id, void *p) {
    Unk800564EC_Grid *g = (Unk800564EC_Grid *)D_801F80DC->vals;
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

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_80056690);

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_8005676C);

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

extern s32 D_800B5D94;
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

extern SVECTOR D_800B6594;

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

extern s16 D_800B56A2;

void func_80057064(Unk80057064 *obj) {
    if (obj->unkC2 != 0) {
        obj->unkC2 = func_8002881C(obj->unkC2, 0, D_800B56A2);
    }
}

typedef struct {
    u8 pad0[0xE];
    s16 unkE;
    u8 unk10[0xB2];
    s16 unkC2;
} Unk800570A8;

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

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_80057400);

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
extern VECTOR D_801F76D0;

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

void func_80057400(void);

void func_800577E4(void) {
    struct Task *t = D_800B604C;
    s16 *d = (s16 *)t->vals;

    d[0x39] = 0x60;
    d[0x45] = 0x40;
    d[0x46] = 0x40;
    t->func = func_80057400;
}

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_80057818);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B58C8);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B58D0);

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_80057CE4);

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

extern s16 D_800B5E84;
extern s16 D_800B56A2;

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

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_80058154);

extern void func_80057F88();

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
    struct Task *t = func_80072768(D_801F80BC, func_80057F88, 0xC4);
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

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_800585A4);

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_80058724);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B58D8);

extern VECTOR D_80091BA8;
extern void func_800585A4(s16 *sxy, s32 a, s32 b, s32 c, s32 d, CVECTOR *col);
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

extern s16 D_800B5D74;
extern s16 D_800B6554;
extern s16 D_800B66DC;
extern s16 D_800B6504;
extern void func_800728A4(void);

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

extern s32 func_80028CEC(s32 x);
s16 func_800210B8(void *a, VECTOR *pos, s16 *rot);
void func_80068200(s16 id, void *pos);
void func_8005D3DC();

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

INCLUDE_RODATA("asm/dh3/nonmatchings/dh3", D_80086EDC);

INCLUDE_RODATA("asm/dh3/nonmatchings/dh3", D_80086EEC);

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

s32 func_80074910(s32);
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

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_8005940C);

extern s16 D_801FACB6[];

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
struct Task *func_80072768(struct Task *parent, void (*fn)(), s16 size);
void func_8006B48C(s16 id, s32 *box);

s32 func_80059744(VECTOR *pos, s16 id) {
    struct Task *t;
    Unk80059744 *p;

    func_800596B8();
    t = func_80072768(D_801F80BC, func_8005940C, 0xC4);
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

extern VECTOR D_801F76D0;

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

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_80059924);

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

extern struct Task *func_80072768(struct Task *parent, void (*fn)(), s16 size);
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
    t = func_80072768(D_801F80BC, func_80059924, 0xC4);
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

void func_8005A034(void) {
}

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_8005A03C);

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_8005A520);

extern void func_8005FA0C(void *model, s32 x, s32 y, SVECTOR *rot, s32 scale, u8 *a, u8 *b);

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
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 w, h;
} SPRT;

typedef struct {
    u8 pad0[8];
    u16 unk8;
} Unk8005A9C4;

extern struct Task *volatile D_801F80E0;
extern s16 D_800B618C;
extern void SetSprt(SPRT *p);
extern void SetDrawMode(DR_MODE *p, s32 dfe, s32 dtd, s32 tpage, void *tw);

void func_8005A9C4(s16 tex, s32 n) {
    SPRT *s = D_800B63AC;
    Unk8005A9C4 *o;

    if (D_801F80E0 == NULL) {
        return;
    }
    o = (Unk8005A9C4 *)D_801F80E0->vals;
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

extern s16 D_800B5DFC;
extern s32 func_8005AF8C(VECTOR *pos, s32 track);
void func_8005AD38(void);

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

extern s16 D_800B618C;
void func_8005BA74(void);
extern s16 D_800B5DFC;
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

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_8005AF8C);

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_8005B274);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B58F0);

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
extern struct Task *D_801F80B0[];
extern void *D_801FAB78[];
extern s16 D_800B618C;
extern s32 func_8005AF8C(VECTOR *pos, s32 track);
void func_80066730();
void func_8005D5A0();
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

extern s16 D_800B618C;
s32 func_8005AE34(s32 a, VECTOR *v, s16 b);
void func_8002C234(s16 a, void *p);
void func_8005B7B0(void);
void func_8006738C(void);
s32 func_800691E8(Unk8015EB3C *arg0, s32 arg1);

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

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_8005BCF8);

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
    t = func_80072768(D_801F80BC, func_8005BCF8, 0x2A0);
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

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_8005C2CC);

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_8005C544);

typedef struct {
    u8 pad0[0x200];
    s16 unk200[32];
    u8 pad240[8];
    u8 unk248[4];
    s32 unk24C;
} Unk8005C850;

s32 func_80028BF0(void *p);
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

void func_80022604(void);
void func_80058C44(void);
void func_80050780(void);
void func_8005119C(void);
void func_80054D3C(void);
void func_800597F8(void);
void func_8005D3DC();
extern u8 D_800B5720[];

void func_8005C8C4(void) {
    Unk8005C8C4 *p = (Unk8005C8C4 *)D_800B604C->vals;
    Unk8005C8C4_Q *q;

    if (D_801F80E0 == NULL) {
        return;
    }
    q = (Unk8005C8C4_Q *)D_801F80E0->vals;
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

extern s16 D_800B64E4;
extern s16 D_800B649C;
extern u8 D_800B5720[];
void func_8006723C(void);
void func_80067210(void);
void func_8006B2B4(VECTOR *pos, s16 c, s16 size);
void func_8006B170();
void func_8005D3DC();
void func_80022604(void);
void func_80058C44(void);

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

extern s16 D_800B61DC;
void func_8005C8C4();

void func_8005CC44(s16 x, s16 z, u8 *src, s16 d) {
    struct Task *t;
    Unk8005CC44_Obj *o;

    if (D_800B61DC != 0) {
        return;
    }
    t = func_80072768(D_801F80BC, func_8005C8C4, 0xC4);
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

extern s16 D_800B5EA4;
extern s16 D_800B6674;
void func_800484A4(void);

void func_8005CD78(void) {
    D_800B6674 = 3;
    func_800484A4();
    D_800B5EA4 = 0x19;
}

typedef struct {
    s16 state;
    u8 pad2[0xA];
    s16 timer;
} Unk8005CDB0;

extern s16 D_800B5EB4;
extern void (*D_800B657C)(void);
extern s32 *D_800B6464;
extern void *D_800B5E4C;
extern s32 D_801C1A34[];
void func_800695DC(void);
void func_80071F48();
void func_8004FCD8(void);
void func_8005CD78(void);
void func_80071CCC(void);

void func_8005CDB0(void) {
    Unk8005CDB0 *p = (Unk8005CDB0 *)D_800B604C->vals;

    D_800B6674 = 2;
    if (p->state == 0) {
        func_80068C70();
        func_800695DC();
        D_800B5EA4 = 0xF;
        func_80068C70();
        func_800697A8(0, D_800B6464);
        p->state = 1;
        return;
    }
    if (SpuIsTransferCompleted(0)) {
        func_80053AB0();
        D_800B5EB4 = -1;
        p->state = 0;
        if (D_800B60F4 != 0) {
            func_80071F48(D_800B5E4C, D_800B66DC + 0x13);
            D_800B657C = func_8004FCD8;
        } else {
            func_80071F48(D_801C1A34, 0x12);
            D_800B657C = func_8005CD78;
        }
        D_800B604C->func = func_80071CCC;
    } else if (++p->timer > 0x3C) {
        D_800B5EB4 = -1;
        p->state = 0;
        if (D_800B60F4 != 0) {
            func_80071F48(D_800B5E4C, D_800B66DC + 0x13);
            D_800B657C = func_8004FCD8;
        } else {
            func_80071F48(D_801C1A34, 0x12);
            D_800B657C = func_8005CD78;
        }
        D_800B604C->func = func_80071CCC;
    }
}

typedef struct {
    s16 unk0;
    u8 pad2[0xA];
    s16 unkC;
} Unk8005CF28;

extern s32 D_800BAB80[];
extern s16 D_800B65CC;
extern s16 D_800B5D64;
void func_80071CCC(void);
void func_80071F48();

void func_8005CF28(void) {
    Unk8005CF28 *p = (Unk8005CF28 *)D_800B604C->vals;
    s16 n;

    D_800B5EA4 = 0;
    D_800B6684 = 0;
    D_800B5D64 = -1;
    D_800B5E4C = (void *)func_8002826C((s32)D_800BA780);
    D_800B6464 = (s32 *)func_8002826C((s32)D_800BAB80);
    D_800B6674 = 1;
    p->unk0 = 0;
    p->unkC = 0;
    if (D_800B65CC == 1 && D_800B640C == 0) {
        D_800B65CC = (D_800B65CC + (s16)func_80074910(2) + 1) % 5;
    }
    if (D_800936C4[D_800B640C].unkA != 0) {
        D_800B65CC = 5;
    }
    func_80071F48(D_800B6464, D_800B65CC + 12);
    n = (D_800B65CC + (s16)func_80074910(2) + 1) % 5;
    D_800B5EB4 = 0;
    D_800B657C = func_8005CDB0;
    D_800B604C->func = func_80071CCC;
    D_800B65CC = n;
}

extern int CdControlB(unsigned char com, unsigned char *param, unsigned char *result);
extern s16 D_800B64D4;
extern int VSync(int mode);

void func_8005D108(void) {
    u8 result[8];

    if (D_800B64D4 != 1) {
        CdControlB(8, 0, result);
        VSync(0);
        D_800B64D4 = 1;
    }
}

extern int CdControlB(unsigned char com, unsigned char *param, unsigned char *result);
extern s16 D_800B64D4;

void func_8005D154(void) {
    u8 result[8];

    if (D_800B64D4 == 2) {
        CdControlB(3, 0, result);
        D_800B64D4 = 0;
    }
}

void func_8005D194(void) {
    u8 result[8];

    if (D_800B64D4 == 0) {
        CdControlB(9, 0, result);
        D_800B64D4 = 2;
    }
}

extern s16 D_800B6164;
extern u8 D_801DAA90[][4];
extern s32 D_800B5FDC;
extern s16 D_800B5EFC[3];
extern int CdControl(unsigned char com, unsigned char *param, unsigned char *result);

s32 func_8005D1D4(s16 track) {
    u8 unused[56];
    s16 t;

    D_800B6164 = t = track + 2;
    D_800B5FDC = D_801DAA90[t + 1][1] + D_801DAA90[t + 1][0] * 90 - 2;
    CdControlB(2, D_801DAA90[t], 0);
    CdControlB(0xE, (unsigned char *)5, 0);
    CdControl(3, 0, 0);
    D_800B5EFC[0] = track;
    D_800B5EFC[1] = 30;
    D_800B64D4 = 0;
    return -1;
}

typedef struct {
    s16 v;
    u8 pad2[10];
} Unk800936CA;

extern Unk800936CA D_800936CA[];
extern s16 D_800B640C;

void func_8005D2B0(void) {
    func_80071C10();
    func_8005D1D4(D_800936CA[D_800B640C].v + 8);
    func_8005D308(0x3FF);
}

typedef struct {
    u8 val0;
    u8 val1;
    u8 val2;
    u8 val3;
} CdlATV;

int CdMix(CdlATV *vol);

void func_8005D308(void) {
    CdlATV atv;

    atv.val0 = 0xFF;
    atv.val2 = 0xFF;
    atv.val3 = 0;
    atv.val1 = 0;
    CdMix(&atv);
}

extern s16 D_800B64D4;
extern s16 D_800B5F1C;
extern u8 D_800B62BC[];
extern s32 D_800B5FDC;
extern s16 D_800B6164;
extern int CdControlB(unsigned char com, unsigned char *param, unsigned char *result);
s32 func_8005D1D4(s16 track);

void func_8005D33C(void) {
    if (D_800B64D4 == 0 && D_800B5F1C < 0) {
        CdControlB(0x11, 0, D_800B62BC);
        D_800B5F1C = 20;
        if (D_800B62BC[5] * 90 + D_800B62BC[6] >= (u32)D_800B5FDC) {
            func_8005D1D4(D_800B6164 - 2);
        }
    }
}

typedef struct {
    SVECTOR *v[4];
    u16 col;
    u16 flags;
    s32 unk14;
    s32 unk18;
} Unk8005D3DC;

extern MATRIX D_801FA428;
void func_8005E0E8(VECTOR *a, VECTOR *b, VECTOR *c, VECTOR *d, s32 col, s32 e, s32 f);

void func_8005D3DC(VECTOR *pos, SVECTOR *rot, s32 idx, s32 arg3) {
    Unk8005D3DC *q;
    VECTOR p0;
    VECTOR p1;
    VECTOR p2;
    VECTOR p3;

    q = (Unk8005D3DC *)D_801FAB28[(s16)idx];
    if (q == NULL) {
        return;
    }
    D_801CA274.vx = pos->vx;
    D_801CA274.vy = pos->vy;
    D_801CA274.vz = pos->vz;
    PushMatrix();
    q = (Unk8005D3DC *)((u8 *)q + 8);
    func_8002C880(rot, &D_801FA428);
    SetRotMatrix(&D_801FA428);
    func_80084978(&D_801FA428, &D_801CA274);
    SetTransMatrix(&D_801FA428);
    for (; q->unk14 != 0; q++) {
        if ((q->flags & 0x1F) == 0xC) {
            continue;
        }
        if ((q->flags & 0x1F) == 0xD) {
            continue;
        }
        if (q->v[3] == (SVECTOR *)-1) {
            continue;
        }
        RotTrans(q->v[0], &p0, &D_800B642C);
        RotTrans(q->v[1], &p1, &D_800B642C);
        RotTrans(q->v[2], &p2, &D_800B642C);
        RotTrans(q->v[3], &p3, &D_800B642C);
        func_8005E0E8(&p0, &p1, &p2, &p3, q->col, arg3, 1);
    }
    PopMatrix();
}

void func_8005D5A0(VECTOR *pos, SVECTOR *rot, s32 idx, s32 arg3) {
    Unk8005D3DC *q;
    Unk8005D3DC *base;
    s16 n;
    s16 i;
    VECTOR p0;
    VECTOR p1;
    VECTOR p2;
    VECTOR p3;

    q = (Unk8005D3DC *)D_801FAB28[(s16)idx];
    if (q == NULL) {
        return;
    }
    D_801CA274.vx = pos->vx;
    D_801CA274.vy = pos->vy;
    D_801CA274.vz = pos->vz;
    PushMatrix();
    q = (Unk8005D3DC *)((u8 *)q + 8);
    func_8002C880(rot, &D_801FA428);
    n = 0;
    SetRotMatrix(&D_801FA428);
    func_80084978(&D_801FA428, &D_801CA274);
    base = q;
    SetTransMatrix(&D_801FA428);
    while (q->unk14 != 0) {
        q++;
        n++;
    }
    i = 4;
    while (i--) {
        q = &base[(s16)func_80074910(n)];
        if ((q->flags & 0x1F) == 0xC) {
            continue;
        }
        if ((q->flags & 0x1F) == 0xD) {
            continue;
        }
        if (q->v[3] == (SVECTOR *)-1) {
            continue;
        }
        RotTrans(q->v[0], &p0, &D_800B642C);
        RotTrans(q->v[1], &p1, &D_800B642C);
        RotTrans(q->v[2], &p2, &D_800B642C);
        RotTrans(q->v[3], &p3, &D_800B642C);
        func_8005E0E8(&p0, &p1, &p2, &p3, q->col, arg3, 2);
    }
    PopMatrix();
}

typedef struct {
    u8 pad0[0x10];
    VECTOR unk10;
    u8 pad20[0x78];
    s32 unk98;
    u8 pad9C[0x22];
    s16 unkBE;
    s16 unkC0;
} Unk8005D7AC;

extern s32 func_80020EEC(VECTOR *v);
extern s32 func_80028A48(VECTOR *a, VECTOR *b);
extern VECTOR D_801981F4;
extern void func_8004DCC4(s32 arg);
extern void func_8004DC84(s16 i, s32 v);

void func_8005D7AC(void) {
    Unk8005D7AC *p = (Unk8005D7AC *)D_800B604C->vals;

    if ((s16)func_80020EEC(&p->unk10) == 0 && func_80028A48(&p->unk10, &D_801981F4) > 0x2000) {
        func_8004DCC4(p->unk98);
        func_8004DC84(p->unkBE, p->unkC0);
        func_800728A4();
    }
}

typedef struct {
    u8 pad0[8];
    s16 model;
    u8 padA[6];
    VECTOR pos;
    SVECTOR rot;
    u8 pad28[0x70];
    s32 unk98;
    u8 pad9C[0x22];
    s16 unkBE;
    s16 unkC0;
} Unk8005D838;

typedef struct {
    u8 pad0[0xA4];
    s16 unkA4;
    s16 padA6;
    s16 unkA8;
} Unk8005D838_Q;

void func_800672BC(void);
void func_80068500(s32 a);
void func_800683FC(s16 id, void *pos);
void func_8005D7AC(void);
void func_80054D3C(void);
void func_8005D3DC();

void func_8005D838(void) {
    Unk8005D838 *o = (Unk8005D838 *)D_800B604C->vals;
    Unk8005D838_Q *q = (Unk8005D838_Q *)D_801F80BC->vals;
    s16 dx;
    s16 dz;
    SVECTOR sv;

    if (!(s16)func_800210B8((void *)D_801FAB28[o->model], &o->pos, (s16 *)&o->rot)) {
        if (D_800B604C->unk2C++ >= 3) {
            func_8004DCC4(o->unk98);
            func_8004DC84(o->unkBE, o->unkC0);
            D_800B604C->func = func_80054D3C;
        }
        return;
    }
    D_800B604C->unk2C = 0;
    func_800564EC(D_800B61F4, o);
    dx = ((q->unkA4 >> 5) * 1025) >> 10;
    dz = ((q->unkA8 >> 5) * 1025) >> 10;
    if (o->model >= 100) {
        func_8007633C(100, 0x6A, o->pos.vx / 4096, 0x400, 0x400, D_800B56D8, D_800B56D0);
        func_8007633C(200, 0x6A, o->pos.vz / 4096, 0x400, 0x400, D_800B56D8, D_800B56D0);
    } else if (D_800B5DD4 != 0 && func_80028A48(&o->pos, &D_801981F4) > D_800B5DD4) {
        D_800B64E4 = -1;
        dx = func_80074910(0x20) - 0x10;
        dz = func_80074910(0x20) - 0x10;
    }
    if (D_800B64E4 == 0) {
        return;
    }
    if ((s16)func_80074910(4)) {
        func_800672BC();
    }
    if (D_800B61A4->unk0 == 5) {
        func_80068500(10);
    } else {
        func_800683FC(10, &o->pos);
        func_800683FC(11, &o->pos);
    }
    sv.vx = dx;
    sv.vy = 0;
    sv.vz = dz;
    func_8005D3DC(&o->pos, &o->rot, o->model, &sv);
    D_800B604C->func = func_8005D7AC;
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
    u8 unk28[0x10];
    s16 unk38;
    s16 unk3A;
    s16 unk3C;
    u8 pad3E[0x5A];
    u8 *obj;
    u8 pad9C[0x22];
    s16 unkBE;
    s16 unkC0;
} Unk8005DB00;

void func_8005D838(void);

void func_8005DB00(s16 x, s16 z, u8 *obj, s32 type, s16 slot) {
    s16 ang = (((s16)type >> 8) << 9) + 0x400;
    struct Task *t = func_80072768(D_801F80BC, func_8005D838, 0xC4);
    Unk8005DB00 *p;

    if (t != NULL) {
        p = (Unk8005DB00 *)t->vals;
        p->obj = obj;
        t->flags = 0x21;
        if (obj != NULL) {
            obj[4] = 0;
        }
        p->unkBE = slot;
        if (slot != -1) {
            p->unkC0 = D_800B615C[slot].unk4;
            D_800B615C[slot].unk4 = -1;
        }
        p->pos.vx = (x << 9) + 0x80;
        p->pos.vz = (z << 9) + 0x80;
        p->pos.vy = (s16)func_80028BF0(&p->pos);
        p->unk20 = 0;
        p->unk22 = ang;
        p->unk24 = 0;
        p->unkE = 0;
        p->unk38 = 0;
        p->unk3A = 0;
        p->unk3C = 0;
        p->unk8 = type & 0xFF;
        func_8006B48C(p->unk8, p->unk28);
    }
}

typedef struct {
    VECTOR pos;
    SVECTOR v[4];
    u8 u0, v0;
    u8 u1, v1;
    u8 u3, v3;
    u8 u2, v2;
    u16 tpage;
    u16 clut;
    SVECTOR rot;
    s16 drx, dry, drz;
    s16 pad4A;
    s16 vx, vy, vz;
    s16 pad52;
    s16 bounces;
    s16 floor;
    s32 pad58;
} Unk8005DC4C_Piece;

typedef struct {
    Unk8005DC4C_Piece piece[4];
    u16 frame;
    s16 timer;
} Unk8005DC4C;

extern void func_800728A4(void);
extern MATRIX *MulMatrix2(MATRIX *m0, MATRIX *m1);

void func_8005DC4C(void) {
    Unk8005DC4C *d = (Unk8005DC4C *)D_800B604C->vals;
    Unk8005DC4C_Piece *p;
    s16 visible = 0;
    s16 k;
    MATRIX m[2];

    if ((u8 *)D_800B5E0C - D_800B5D6C > 0x123DFU) {
        goto kill;
    }
    if (d->timer < 0 && ++d->timer == 0) {
        goto kill;
    }
    PushMatrix();
    k = 4;
    d->frame = (d->frame + 1) & 3;
    while (k--) {
        p = &d->piece[k];
        if (p->bounces < 2) {
            D_800B6574.vx = p->pos.vx - D_801981F4.vx;
            D_800B6574.vy = p->pos.vy - D_801981F4.vy;
            D_800B6574.vz = p->pos.vz - D_801981F4.vz;
            ApplyMatrix(&D_801981D4, &D_800B6574, &D_801CA274);
            func_8002C880(&p->rot, &D_801FA428);
            MulMatrix2(&D_801981D4, &D_801FA428);
            SetRotMatrix(&D_801FA428);
            func_80084978(&D_801FA428, &D_801CA274);
            SetTransMatrix(&D_801FA428);
            D_800B61CC = RotTransPers4(&p->v[0], &p->v[1], &p->v[2], &p->v[3], &D_800B5E0C->xy0, &D_800B5E0C->xy1, &D_800B5E0C->xy3, &D_800B5E0C->xy2, &D_800B5CFC, &D_800B642C) - 0x20;
            if (D_800B61CC > 0xC8 && D_800B61CC < 0x1770 && !(D_800B642C & ~0x1FFF)) {
                ((POLY_FT4 *)D_800B5E0C)->u0 = p->u0;
                ((POLY_FT4 *)D_800B5E0C)->v0 = p->v0;
                ((POLY_FT4 *)D_800B5E0C)->u1 = p->u1;
                ((POLY_FT4 *)D_800B5E0C)->v1 = p->v1;
                ((POLY_FT4 *)D_800B5E0C)->u3 = p->u3;
                ((POLY_FT4 *)D_800B5E0C)->v3 = p->v3;
                ((POLY_FT4 *)D_800B5E0C)->u2 = p->u2;
                ((POLY_FT4 *)D_800B5E0C)->v2 = p->v2;
                D_800B5E0C->clut = p->clut;
                visible = -1;
                D_800B5E0C->tpage = p->tpage;
                D_800B61CC -= 0x80;
                AddPrim(D_800B62CC + (D_800B61CC >> 3), D_800B5E0C++);
            }
            p = &d->piece[k];
        p->pos.vy += p->vy * D_800B56A2;
        p->pos.vx += p->vx * D_800B56A2;
        p->pos.vz += p->vz * D_800B56A2;
        if (p->pos.vy < p->floor) {
            p->vy = -p->vy >> 1;
            p->vx >>= 1;
            p->vz >>= 1;
            p->pos.vy = p->floor;
            p->drx = func_80074910(0x100) - 0x80;
            p->dry = func_80074910(0x100) - 0x80;
            p->drz = func_80074910(0x100) - 0x80;
            p->bounces++;
        }
        p->vy -= D_800B56A2 * 2;
        p->rot.vx += p->drx;
        p->rot.vy += p->dry;
        p->rot.vz += p->drz;
        }
    }
    PopMatrix();
    if (visible) {
        return;
    }
kill:
    func_800728A4();
}

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_8005E0E8);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B58F8);

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_8005E75C);

typedef struct {
    SVECTOR vel[16];
    s16 ang[16];
    s16 unkA0[16];
    s16 unkC0;
    s16 unkC2[16];
    s16 unkE2[16];
    u8 pad102[2];
    s32 x;
    s32 y;
    s32 z;
} Unk8005EBB8;

void func_8005E75C();

void func_8005EBB8(VECTOR *pos) {
    struct Task *t = func_80072374(func_8005E75C, 0x114);
    Unk8005EBB8 *d;
    s16 i;

    if (t != NULL) {
        t->flags = 0x31;
        d = (Unk8005EBB8 *)t->vals;
        d->x = pos->vx;
        d->y = pos->vy + 0x300;
        d->z = pos->vz;
        d->unkC0 = -0x300;
        i = 15;
        do {
            d->vel[i].vx = func_80074910(0x200) - 0x100;
            d->vel[i].vy = func_80074910(100) - 50;
            d->vel[i].vz = func_80074910(0x200) - 0x100;
            d->ang[i] = func_80074910(0x1000) - 0x800;
            d->unkA0[i] = 0;
            d->unkC2[i] = func_80074910(20) - 10;
            d->unkE2[i] = func_80074910(20) - 10;
        } while (i--);
    }
}

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_8005ECD0);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B58FC);

s16 D_800B5904 = 0;
s16 D_800B5906 = 0x1000;

typedef struct {
    u8 pad0[4];
    u8 unk4;
} Unk8005F694Src;

typedef struct {
    u8 pad0[8];
    s16 unk8;
    u8 padA[2];
    s16 unkC;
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
    u8 pad3A[2];
    s16 unk3C;
    u8 pad3E[0x4A];
    s16 unk88;
    u8 pad8A[4];
    s16 unk8E;
    u8 pad90[8];
    Unk8005F694Src *unk98;
    u8 pad9C[0x1A];
    s16 unkB6;
    u8 unkB8;
    u8 padB9[9];
    s16 unkC2;
} Unk8005F694;

void func_8005ECD0(void);

void func_8005F694(s16 x, s16 z, Unk8005F694Src *src) {
    struct Task *t;
    Unk8005F694 *p;

    if (D_800B61A4->unk6 >= 0x800) {
        t = func_80072768(D_801F80BC, func_8005ECD0, 0xC4);
        if (t != NULL) {
            src->unk4 = 0;
            p = (Unk8005F694 *)t->vals;
            p->unk98 = src;
            p->unk10.vx = (x << 9) + 0x100;
            p->unk10.vz = (z << 9) + 0x100;
            p->unk10.vy = (s16)func_80028BF0(&p->unk10);
            p->unk22 = 0;
            p->unk20 = 0;
            p->unk24 = 0;
            p->unk28 = 0x1E000;
            p->unk30 = 0x1E000;
            p->unk38 = 0;
            p->unk3C = 0;
            p->unk8 = 0;
            p->unkC = 0;
            p->unkE = 4;
            p->unk88 = 0;
            p->unk8E = 0;
            p->unkC2 = 0;
            p->unkB8 = 0;
            p->unkB6 = 0;
        }
    }
}

typedef struct {
    u16 unk0;
    u16 unk2;
    s16 unk4;
    s16 unk6;
} Unk8005F790;

void func_8005F790(p)
Unk8005F790 *p;
{
    if (p != (Unk8005F790 *)-1) {
        p->unk6 = (p->unk0 + p->unk2) & 3;
    }
}

extern s32 func_80028AF8(SVECTOR *v);

s16 func_8005F7BC(SVECTOR *v) {
    if (v == (SVECTOR *)-1) {
        return -1;
    }
    return func_80028AF8(v);
}

typedef struct {
    SVECTOR *v[4];
    u8 pad10[4];
    s32 unk14;
    s32 unk18;
} Unk8005F7EC_Prim;

typedef struct {
    u8 pad0[8];
    Unk8005F7EC_Prim prims[1];
} Unk8005F7EC;

extern s16 D_800B5904;
extern s16 D_800B5906;

#define DEPTH_RANGE(vp)                 \
    n = func_8005F7BC(vp);              \
    if (n != -1) {                      \
        if (n < D_800B5906) {           \
            D_800B5906 = n;             \
        }                               \
        if (D_800B5904 < n) {           \
            D_800B5904 = n;             \
        }                               \
    }

void func_8005F7EC(Unk8005F7EC *m) {
    Unk8005F7EC_Prim *p;
    s16 n;

    D_800B5904 = 0;
    D_800B5906 = 0x1000;
    for (p = m->prims; p->unk14 != 0; p++) {
        DEPTH_RANGE(p->v[0]);
        DEPTH_RANGE(p->v[1]);
        DEPTH_RANGE(p->v[2]);
        DEPTH_RANGE(p->v[3]);
    }
    for (p = m->prims; p->unk14 != 0; p++) {
        func_8005F790(p->v[0], D_800B5904, D_800B5906);
        func_8005F790(p->v[1], D_800B5904, D_800B5906);
        func_8005F790(p->v[2], D_800B5904, D_800B5906);
        func_8005F790(p->v[3], D_800B5904, D_800B5906);
    }
}

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_8005FA0C);

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_8005FD10);

extern Unk8015EB3C D_8018CC68;
s32 func_800691E8(Unk8015EB3C *arg0, s32 arg1);
void func_80068200(s16 id, void *pos);
void func_80068500(s32 a);

void func_8005FFCC(void *p) {
    func_80067394(p, 2);
    func_80068200(0x10, p);
    func_80068200(0x10, p);
    func_80068500(0x11);
    D_8018CC68.unk0 = 0x400;
    D_8018CC68.unk2 = 0;
    D_8018CC68.unk4 = 0xFFF;
    D_8018CC68.unk6 = 0x100;
    D_8018CC68.unk8 = 0x10;
    func_800691E8(&D_8018CC68, 0);
    D_8018CC68.unk0 = 0xC00;
    D_8018CC68.unk6 = 200;
    func_800691E8(&D_8018CC68, 0);
}

int func_8006007C(int a, int b, int c) {
    int t;

    if (b <= 0) {
        t = (b * c) >> 12;
    } else {
        t = b >> 2;
    }
    return a + t;
}

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_800600A0);

typedef struct {
    VECTOR base;
    SVECTOR pos[12];
    s16 unk70;
    s16 pad72;
    s32 unk74[12];
    s32 unkA4[12];
    s16 unkD4[12];
    s16 unkEC[12];
    s16 unk104[12];
    s16 unk11C[12];
    s16 unk134[12];
    s16 unk14C[12];
    u8 unk164[12];
} Unk800606D8;

extern void func_800600A0();
extern Unk8003BA6C_Task *func_800724C4(void (*fn)(), s16 flags, s16 size);
extern int func_80071B7C(s32 a, s32 b, s32 t);
extern s16 D_80094174[];
extern s16 D_800B5732;
s32 func_80028BF0(void *p);

void func_800606D8(VECTOR *pos) {
    Unk8003BA6C_Task *task;
    Unk800606D8 *d;
    s16 i;
    s16 t;
    s16 r;
    s16 ang;

    task = func_800724C4(func_800600A0, 3, 0x174);
    if (task == NULL) {
        return;
    }
    d = (Unk800606D8 *)task->data;
    D_800B5732 = 0x4000;
    func_8005FFCC(pos);
    pos->vy = (s16)func_80028BF0(pos);
    i = 11;
    do {
        if (i < 4) {
            t = func_80074910(0x400);
        } else {
            t = func_80074910(3000) + 0x400;
        }
        ang = i * 0x155;
        r = func_80071B7C(0, 600, t);
        d->unkA4[i] = func_80071B7C(0x1000, 0x1000, t);
        if (t < 0x800) {
            d->unk74[i] = func_80071B7C(60, 200, t);
            d->unk14C[i] = 0;
            d->unkD4[i] = func_80071B7C(1000, 800, t) * 2;
            d->unk104[i] = func_80074910(8) + 16;
            d->unk164[i] = 0xFF;
            d->pos[i].vy = pos->vy;
        } else {
            d->unk74[i] = func_80071B7C(300, 300, t);
            d->unkA4[i] = 0x800;
            d->unkD4[i] = func_80071B7C(4, 8, t) * 2;
            d->unk14C[i] = func_80071B7C(0x12, 0x18, t) * 2;
            d->unk104[i] = func_80074910(8) + 32;
            d->unk164[i] = 0;
            d->pos[i].vy = pos->vy + 220;
        }
        d->unk11C[i] = func_80071B7C(0x50, 0x50, t);
        d->base.vx = pos->vx;
        d->base.vy = pos->vy;
        d->base.vz = pos->vz;
        d->pos[i].vx = (D_80094174[ang] * r) >> 12;
        d->pos[i].vz = (D_80094174[(ang + 0x400) & 0xFFF] * r) >> 12;
        d->pos[i].vy = 0;
        d->unkEC[i] = func_80074910(800) + 100;
        if ((s16)func_80074910(2)) {
            d->unk104[i] = -d->unk104[i];
        }
    } while (i--);
    d->unk70 = 0xFF;
}

int func_800609F8(short i) {
    return *D_800B66AC[i].p - 1;
}

extern VECTOR D_801FAE04;

s16 func_80060A20(VECTOR *pos) {
    s16 dx = pos->vx - D_801FAE04.vx;
    s16 dz = pos->vz - D_801FAE04.vz;
    s16 dist = SquareRoot0(dx * dx + dz * dz);

    if (dist > 3000) {
        dist = 3000;
    }
    return 0x1000 - dist;
}

typedef struct {
    u8 pad0[0x30];
    VECTOR pos;
    SVECTOR rot;
    s16 unk48;
    s16 unk4A;
    s16 unk4C;
    u8 pad4E[4];
    s16 unk52;
} Unk80060AB8;

typedef struct {
    u8 pad0[0x292];
    u8 unk292[1];
} Unk80060AB8_Owner;

extern struct Task *volatile D_801F80F8;
extern s16 D_800B638C;
s16 func_80048E70(VECTOR *v, SVECTOR *rot, int a, int b, void *obj);
void func_80060F00(VECTOR *v, int a, int b, int c, int d);

void func_80060AB8(void) {
    Unk80060AB8 *d = (Unk80060AB8 *)D_800B604C->vals;
    s16 vol = func_80060A20(&d->pos);
    Unk80060AB8_Owner *o;
    VECTOR v;

    if (D_801F80F8 != NULL) {
        o = (Unk80060AB8_Owner *)D_801F80F8->vals;
        if (d->unk52-- > 0) {
            return;
        }
        v.vx = d->pos.vx;
        v.vy = d->pos.vy;
        v.vz = d->pos.vz;
        v.vy += d->unk4C;
        SetRotMatrix(&D_801981D4);
        SetTransMatrix(&D_801981D4);
        func_80048E70(&v, &d->rot, vol, 0, d);
        func_80060F00(&v, d->unk4A + 0x41, -0x200, D_800B638C, 0);
        d->unk4C += d->unk48;
        d->unk48 -= 8;
        if (d->unk4C >= 0) {
            return;
        }
        D_8018CC68.unk0 = 0x800;
        D_8018CC68.unk2 = 0;
        D_8018CC68.unk4 = 0x1000;
        D_8018CC68.unk6 = 0x807;
        D_8018CC68.unk8 = 0xF;
        func_800691E8(&D_8018CC68, 0);
        o->unk292[d->unk4A] = 0;
    }
    func_800728A4();
}

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_80060C38);

typedef struct {
    u8 pad0[0x4A];
    s16 unk4A;
    u8 pad4C[2];
    s16 unk4E;
    s16 unk50;
} Unk80060D44;

extern SVECTOR D_800B6594;
extern VECTOR D_80091BB8;
extern s16 D_800B638C;
s16 func_80048E70(VECTOR *v, SVECTOR *rot, int a, int b, void *obj);
s32 func_80048D54(void *obj);
void func_80060F00(VECTOR *v, int a, int b, int c, int d);

void func_80060D44(void) {
    Unk80060D44 *d = (Unk80060D44 *)D_800B604C->vals;
    VECTOR v;

    d->unk4E -= 0x20;
    if (d->unk4E < -0x834) {
        func_800728A4();
        return;
    }
    D_800B6594.vz = d->unk4E;
    D_800B6594.vy = 0;
    D_800B6594.vx = 0;
    D_800B66BC.vx = 0;
    D_800B66BC.vz = 0;
    D_800B66BC.vy = d->unk50;
    func_80028310(&D_800B66BC, &D_800B6594, &D_80091BB8, &v);
    SetRotMatrix(&D_801981D4);
    SetTransMatrix(&D_801981D4);
    func_80048830(d, d->unk4A);
    func_80048E70(&v, &D_800B66BC, 0xFFF, 0, d);
    func_80060F00(&v, d->unk4A + 0x41, 0x400, D_800B638C, -1);
    func_80048D54(d);
}

typedef struct {
    u8 pad0[0x4A];
    s16 unk4A;
    u8 pad4C[2];
    s16 unk4E;
    s16 unk50;
} Unk80060E70;

void func_80060D44(void);

void func_80060E70(s16 a, s16 b, s16 c) {
    struct Task *t = func_80072374(func_80060D44, 0x54);
    Unk80060E70 *d;

    if (t != NULL) {
        d = (Unk80060E70 *)t->vals;
        func_80048B74(d);
        func_80048C14(d, 1, 0, 0x52, 8);
        d->unk4E = b;
        d->unk50 = c;
        d->unk4A = a - 0x41;
    }
}

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_80060F00);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5908);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B590C);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5910);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5914);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5918);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B591C);

void func_800616B8(u8 *rgb, s16 x, s16 z) {
    s32 dx = (x - D_801FAE04.vx) / 4;
    s32 dz = (z - D_801FAE04.vz) / 4;
    s32 dist = SquareRoot0(dx * dx + dz * dz);
    s32 c;

    if (dist > 250) {
        dist = 250;
    }
    c = ((255 - dist) * 3800) >> 12;
    rgb[0] = c;
    rgb[1] = c;
    rgb[2] = 255 - dist;
}

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_80061784);

typedef struct {
    u8 pad0[0x30];
} Unk80061A64_Anim;

typedef struct {
    s16 a;
    s16 b;
    u8 pad4[4];
} Unk80061A64_Seg;

typedef struct {
    u8 pad0[0x38];
    Unk80061A64_Anim anim0;
    u8 pad68[0x30];
    Unk80061A64_Anim anim[8];
    Unk80061A64_Seg seg[8];
    s16 unk258;
    s16 unk25A;
    u8 pad25C[0x6A];
    u8 unk2C6[8];
    s16 unk2CE[8];
    u16 count;
    s16 mode;
    s16 unk2E2;
    u8 pad2E4[4];
    s16 unk2E8;
} Unk80061A64;

extern SVECTOR D_800B66BC;
extern SVECTOR D_800B6594;
extern VECTOR D_801F76D0;
s32 func_80028648(VECTOR *a, VECTOR *b);
s32 func_80028868(s32 value, s32 target, s32 step);
s32 func_80028A48(VECTOR *a, VECTOR *b);
extern void func_80048830(void *anim, s16 idx);

void func_80061A64(void) {
    Unk80061A64 *v = (Unk80061A64 *)D_800B604C->vals;
    SVECTOR rot;
    VECTOR p1;
    SVECTOR off = {0, 0, -0x47E, 0};
    VECTOR p2;
    s16 fade;
    s16 dist;
    s16 i;
    Unk80061A64_Anim *a;

    rot.vx = 0;
    rot.vz = 0;
    rot.vy = v->unk258;
    off.vz = -0x514;
    func_80028310(&rot, &off, &D_80091BB8, &D_801F76D0);
    D_800B66BC.vx = 0;
    D_800B66BC.vz = 0;
    D_800B66BC.vy = v->unk25A + rot.vy + 0x800;
    dist = func_80060A20(&D_801F76D0);
    if (dist < 0xC00) {
        dist = 0xC00;
    }
    func_80048E70(&D_801F76D0, &D_800B66BC, dist, 0, &v->anim0);
    off.vz = -0x47E;
    if (v->unk2E8 > 0x760) {
        fade = 0x1000 - (v->unk2E2 - 0x760) * 8;
        if (fade > 0x1000) {
            fade = 0x1000;
        }
    } else {
        fade = 0x1000;
    }
    i = v->count;
    while (i--) {
        rot.vy += 100;
        func_80028310(&rot, &off, &D_80091BB8, &p1);
        D_800B6594.vx = 0;
        D_800B6594.vy = 0;
        D_800B6594.vz = v->seg[i].a;
        D_800B66BC.vx = 0;
        D_800B66BC.vz = 0;
        D_800B66BC.vy = v->seg[i].b;
        func_80028310(&D_800B66BC, &D_800B6594, &D_80091BB8, &p2);
        v->seg[i].a = func_8002881C(v->seg[i].a, v->unk2E8, 0x28);
        v->seg[i].b = func_80028868(v->seg[i].b, rot.vy, 0x20);
        if (v->mode == 2) {
            D_800B66BC.vy = rot.vy + 0x800;
        } else {
            D_800B66BC.vy = func_80028648(&p1, &p2);
        }
        if (func_80028A48(&p1, &p2) > 10) {
            func_80048D08((Anim *)&v->anim[i], 0, func_80048BD0(0), (s16)func_80074910(0x14) + 0x52, 8);
        } else {
            D_800B66BC.vy = rot.vy + 0x800;
            func_80048C14(&v->anim[i], 0x12, 0, 0, 8);
        }
        a = &v->anim[i];
        func_80048D54(a);
        D_800B66BC.vy = v->unk2CE[i] = func_80028868(v->unk2CE[i], D_800B66BC.vy, 0xA0);
        dist = fade;
        func_80048830(a, v->unk2C6[i] - 0x41);
        D_800B66BC.vy += 0x800;
        func_80048E70(&p2, &D_800B66BC, dist, 0, a);
        func_80060F00(&p2, v->unk2C6[i], 0x400, D_800B638C, -1);
    }
}

s32 D_800B5928 = -0x6E4;

s32 D_800B592C = 0x128;

s32 D_800B5930 = -0x38;

s32 D_800B5934 = -0x806;

s32 D_800B5938 = 0x328;

s32 D_800B593C = -0x18;

extern s32 D_800B5928;
extern s32 D_800B592C;
extern s32 D_800B5930;
extern s32 D_800B5934;
extern s32 D_800B5938;
extern s32 D_800B593C;
extern SVECTOR D_800B6594;
extern SVECTOR D_800B66BC;
extern VECTOR D_80091BB8;
extern VECTOR D_801981F4;
extern SVECTOR D_800B6124;
extern s16 D_800B636C;
extern s16 D_800B645C;
extern s16 D_800B644C;
extern void SetFogNear(s32 a, s32 h);
extern void func_80084D78(s32 a);
void func_80084EA8(s32 a, s32 b);
void func_80028310(SVECTOR *rot, SVECTOR *v, VECTOR *base, VECTOR *out);
void func_8002924C(VECTOR *from, VECTOR *to, SVECTOR *rot);
void func_800221C8(void);

void func_80061E48(s16 y, s16 unused) {
    s16 vy = D_800B592C;
    s16 vz = D_800B5928;

    D_800B6594.vx = 0;
    D_800B6594.vz = 0;
    D_800B6594.vy = y;
    D_800B66BC.vx = 0;
    D_800B66BC.vz = vz;
    D_800B66BC.vy = vy;
    func_80028310(&D_800B6594, &D_800B66BC, &D_80091BB8, &D_801981F4);
    func_8002924C(&D_80091BB8, &D_801981F4, &D_800B6124);
    D_800B6124.vx -= D_800B5930;
    func_80084EA8(D_800B636C / 2, D_800B645C / 2);
    SetFogNear(0x7D00, 0x100);
    func_80084D78(0x100);
    D_800B644C = 0x100;
    func_800221C8();
}

void func_80061F48(s16 y, s16 unused) {
    s16 vy = D_800B5938;
    s16 vz = D_800B5934;

    D_800B6594.vx = 0;
    D_800B6594.vz = 0;
    D_800B6594.vy = y;
    D_800B66BC.vx = 0;
    D_800B66BC.vz = vz;
    D_800B66BC.vy = vy;
    func_80028310(&D_800B6594, &D_800B66BC, &D_80091BB8, &D_801981F4);
    func_8002924C(&D_80091BB8, &D_801981F4, &D_800B6124);
    D_800B6124.vx -= D_800B593C;
    func_80084EA8(D_800B636C / 2, D_800B645C / 2);
    SetFogNear(0x7D00, 0x100);
    func_80084D78(0x100);
    D_800B644C = 0x100;
    func_800221C8();
}

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_80062048);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5940);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5948);

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
} Unk80062B88;

extern VECTOR D_80091BB8;

void func_80062B88(void) {
    Unk80062B88 *p = (Unk80062B88 *)D_800B604C->vals;
    SVECTOR v;
    SVECTOR rot;

    v.vz = p->unk0;
    v.vy = 0;
    v.vx = 0;
    rot.vy = p->unk2;
    rot.vx = 0;
    rot.vz = 0;
    func_80028310(&rot, &v, &D_80091BB8, &D_801FAE04);
    p->unk0 += p->unk4;
    p->unk2 += p->unk6;
    if (p->unkC-- < 0) {
        p->unkC = func_80074910(0x20);
        p->unkA = func_80074910(0x80) - 0x40;
        p->unk8 = func_80074910(0x514);
    }
    p->unk6 = func_8002881C(p->unk6, p->unkA, 1);
    if (p->unk0 < p->unk8) {
        p->unk4 = func_8002881C(p->unk4, 0x40, 2);
    } else {
        p->unk4 = func_8002881C(p->unk4, -0x40, 2);
    }
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
} Unk80063C60;
extern struct Task *D_800B604C;
extern void func_80062B88(void);

void func_80062C94(void) {
    Unk80063C60 *p = (Unk80063C60 *)D_800B604C->vals;

    p->unk0 = 0;
    p->unk8 = 0x500;
    p->unk4 = 0;
    p->unk6 = 0x20;
    p->unkC = func_80074910(0x20);
    D_800B604C->func = func_80062B88;
}

void func_80062CF4(void) {
    D_801FAE04.vx = 0;
    D_801FAE04.vy = 0;
    D_801FAE04.vz = 0;
}

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_80062D14);

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 pad6;
    u16 unk8;
    u16 unkA;
    u16 unkC;
    u16 padE;
} Unk80091CA8;

typedef struct {
    u8 pad0[0x174];
    u16 unk174;
    u16 unk176;
    u16 unk178;
    u8 pad17A[0x12];
    u16 unk18C;
    u16 unk18E;
    u16 unk190;
} Unk80062F80;

extern Unk80091CA8 D_80091CA8[];

void func_80062F80(Unk80062F80 *p, s16 i) {
    p->unk18C = D_80091CA8[i].unk0;
    p->unk18E = D_80091CA8[i].unk2;
    p->unk190 = D_80091CA8[i].unk4;
    p->unk174 = D_80091CA8[i].unk8;
    p->unk176 = D_80091CA8[i].unkA;
    p->unk178 = D_80091CA8[i].unkC;
}

typedef struct {
    s16 next;
    u32 score;
    char name[12];
} ScoreEntry;

typedef struct {
    ScoreEntry e[10];
    s16 free;
    s16 head;
    s16 last;
} ScoreTable;

extern char *strcpy(char *, const char *);

s16 func_80063018(ScoreTable *t, u32 score, char *name) {
    ScoreEntry *e;
    s16 ret = 0;
    s16 prev = -1;
    s16 n = 9;
    s16 cur = t->head;
    s16 i;

    do {
        e = &t->e[cur];
        if (e->score <= score) {
            if (name == NULL) {
                return -1;
            }
            strcpy(t->e[t->free].name, name);
            t->e[t->free].score = score;
            t->last = t->free;
            if (prev == -1) {
                t->head = t->free;
                t->e[t->free].next = cur;
            } else {
                t->e[prev].next = t->free;
                t->e[t->free].next = cur;
            }
            ret = -1;
            break;
        }
        prev = cur;
        cur = e->next;
    } while (n--);
    cur = t->head;
    for (i = 0; i < 9; i++) {
        cur = t->e[cur].next;
    }
    t->free = cur;
    return ret;
}

extern s16 D_80094174[];
extern s32 D_800B5F64;
extern u8 D_800B56D0[];
extern int func_80071B7C(s32 a, s32 b, s32 t);
extern void func_800758C0(s32 x, s32 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);
extern void func_8007633C(s32 x, s32 y, s32 value, s32 a3, s32 a4, u8 *a5, u8 *a6);
extern void func_80076270(short x, short y, unsigned int value, int d, int a, u8 *b, u8 *c, short len);

void func_800631A8(ScoreTable *t, s16 time) {
    s16 *tbl;
    u8 top[3];
    u8 bottom[3];
    s16 n;
    s16 i;
    s16 y0;
    u32 prev;
    s16 rank;
    s32 h;
    s32 sy;
    ScoreEntry *e;
    s32 sy2;
    s16 cur;
    s16 a, b;
    s16 y;

    tbl = D_80094174;
    i = 0;
    prev = 0;
    rank = 1;
    y0 = func_80071B7C(0x4A, 0x10E, time) - 16;
    h = (s16)func_80071B7C(0x400, 0x1FA0, time);
    cur = t->head;
    sy = (h * 0x800) >> 12;
    n = 0;
    sy2 = sy;
loop:
    // FAKE: one pass per row; the extra loop level only sets the register order (y, cur, t)
    while (1) {
        a = i * 17 + D_800B5F64;
        top[0] = ((tbl[(a * 16) & 0xFF0] * 127) >> 12) + 127;
        top[1] = ((tbl[(a * 19) & 0xFFF] * 127) >> 12) + 127;
        b = (i + 1) * 17 + D_800B5F64;
        top[2] = ((tbl[(a * 6) & 0xFFE] * 127) >> 12) + 127;
        bottom[0] = ((tbl[(b * 16) & 0xFF0] * 127) >> 12) + 127;
        bottom[1] = ((tbl[(b * 19) & 0xFFF] * 127) >> 12) + 127;
        bottom[2] = ((tbl[(b * 6) & 0xFFE] * 127) >> 12) + 127;
        y = y0 + ((h * i * 61) >> 12);
        e = &t->e[cur];
        if (prev != e->score) {
            func_8007633C(0x14, y, rank, 0x700, sy, top, bottom);
            prev = e->score;
            func_80076270(0x4E, y, prev, 0x400, sy, top, bottom, 10);
            rank++;
        }
        if (cur == t->last && (D_800B5F64 & 8)) {
            func_800758C0(0xDC, y, e->name, 0x800, sy, D_800B56D0, D_800B56D0);
        } else {
            func_800758C0(0xDC, y, t->e[cur].name, 0x800, sy2, top, bottom);
        }
        i++;
        cur = t->e[cur].next;
        if (++n < 10)
            goto loop;
        break;
    }
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    u8 pad8[2];
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
} Unk80063580;

extern char D_80091AC8[];
extern u8 D_800B56F4[];
extern u8 D_800B56D8[];
extern u16 D_8009730E;
extern s32 D_800B64FC[];
extern volatile s32 D_800B6224[];
extern s32 D_800B6228;
extern s16 D_800B6554;
extern s16 D_800B5D0C;
extern s16 D_800B5D5C;
extern s16 D_800B5FB4;
extern char *func_80077DC8(char *);
extern void func_800758C0(s32 x, s32 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);
void func_800631A8(ScoreTable *t, s16 time);
extern void func_80063B88(void);
extern void func_80061E48(s16, s16);
extern void func_80061784(void);
extern void func_8006510C(void);
extern void func_80072A40(s16 mask);
extern void func_800728A4(void);
s32 func_8002881C(s32 value, s32 target, s32 step);
s32 func_80074910(s32);

void func_80063580(void) {
    Unk80063580 *d = (Unk80063580 *)D_800B604C->vals;
    ScoreTable *t = (ScoreTable *)&D_800B6614->maps[D_800B6614->unk1780][0x1C0];
    s16 y;
    s32 dy;
    s32 x;

    D_800B56A2 = 3;
    if (d->unk12-- < 0 && d->unk10 != 0) {
        func_80063B88();
        d->unk12 = 2;
        d->unk10--;
    }
    func_800758C0(0xA0, 0x18, func_80077DC8(D_80091AC8), 0x753, 0x578, D_800B56F4, D_800B56D8);
    func_800631A8(t, d->unk4);
    d->unk4 = func_8002881C(d->unk4, 0, 0x40);
    func_80061E48(d->unk0, d->unk2);
    y = d->unk2;
    d->unk2 = y + d->unkC;
    x = (u16)d->unk0 + 1;
    dy = y - d->unk2;
    dy >>= 1;
    x += ABS(dy);
    d->unk0 = x;
    if (d->unk2 < 0xC8) {
        d->unk2 = 0xC8;
    }
    if (d->unk2 > d->unk6 && d->unkC >= -0x3F) {
        d->unkC--;
    }
    if (d->unk2 < d->unk6 && d->unkC < 0x40) {
        d->unkC++;
    }
    if (d->unkC == 0 && d->unkE == 0) {
        d->unkE = -1;
        d->unk6 = d->unk2;
    }
    if (d->unkA-- < 0) {
        d->unkA = func_80074910(60) + 30;
        d->unk6 = func_80074910(3048) + 200;
        d->unkE = 0;
    }
    func_80061784();
    func_8006510C();
    if ((D_8009730E & ((volatile s32 *)D_800B64FC)[0]) || d->unk14-- < 0) {
        if (D_800B6554 == 4) {
            if (D_800B6614->maps[D_800B6614->unk1780][2] == 100
                && D_800B6614->maps[D_800B6614->unk1780][0xC] == D_800B6614->maps[D_800B6614->unk1780][2]
                && D_800B6614->maps[D_800B6614->unk1780][0x16] == D_800B6614->maps[D_800B6614->unk1780][0xC]) {
                D_800B5D0C = 9;
                return;
            }
            D_800B6554 = 1;
        }
        if (D_800B6224[0] != 0 || D_800B6228 != 0) {
            D_800B6614->unk178E = 0;
        }
        if (D_800B6614->unk178E != 0) {
            D_800B5D0C = 9;
        } else {
            D_800B5D0C = 2;
        }
        D_800B5FB4 = 0;
        D_800B5D5C = 6;
        func_80072A40(2);
        t->last = -1;
        func_800728A4();
    }
}

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Unk8002A35C;
typedef struct {
    SVECTOR rot;
    u8 pad8[0x16C];
} Unk80061844_Model;
typedef struct {
    Unk8002A35C pos;
    u8 pad6[0x26];
    Unk80061844_Model model;
    Anim anim;
    u8 pad1C0[0x10];
    SVECTOR vel;
    SVECTOR unk1D8;
    SVECTOR v1E0;
    SVECTOR v1E8;
    u8 pad1F0[0xC];
    struct Task *unk1FC;
    s32 unk200;
} Unk80061844;

typedef struct {
    u8 pad0[0x34];
    SVECTOR rot;
    u8 pad3C[0x108];
    Anim anim;
    u8 pad164[0x10];
    s16 unk174;
    u8 pad176[2];
    s16 unk178;
    u8 pad17A[0x26];
    s32 unk1A0;
} Unk800639C0;

extern SVECTOR D_800B6594;

typedef struct {
    s16 unk0;
    s16 unk2;
    u8 pad4[0x18];
} Unk80063924_Ent;

extern Unk80063924_Ent D_80091BD4[];

void func_80063924(Unk800639C0 *p) {
    s16 r = func_80074910(5);

    func_80048D08(&p->anim, D_80091BD4[r].unk0, 0, 0x52, 0x10);
    func_80062F80((Unk80062F80 *)p, D_80091BD4[r - 1].unk2);
    p->unk174 = 0;
    p->unk178 = 0;
}

void func_800639C0(Unk80061844 *obj) {
    Unk800639C0 *p = (Unk800639C0 *)obj;

    D_800B6594.vx = 0;
    D_800B6594.vz = 0;
    D_800B6594.vy = func_80074910(0x1000);
    D_800B66BC.vx = 0;
    D_800B66BC.vz = -0xAF0;
    D_800B66BC.vy = 0;
    func_80028310(&D_800B6594, &D_800B66BC, &D_80091BB8, (VECTOR *)p);
    p->rot.vx = 0;
    p->rot.vz = 0;
    p->rot.vy = D_800B6594.vy + 0x800;
    p->unk1A0 = 0;
    func_80048B74(&p->anim);
    func_80048C14(&p->anim, D_80091BD4[0].unk0, 0, 0x52, 0x10);
    func_80048830(&p->anim, (s16)func_80074910(12));
    func_80063924(p);
}

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_80063AA8);

extern Unk8003BA6C_Task *func_800724C4(void (*fn)(), s16 flags, s16 size);
extern void func_800639C0(Unk80061844 *obj);
extern void func_80063AA8(void);

void func_80063B88(void) {
    Unk8003BA6C_Task *task;

    task = func_800724C4(func_80063AA8, 3, 0x22c);
    if (task != NULL) {
        func_800639C0((Unk80061844 *)task->data);
    }
}

typedef struct {
    u8 pad0[4];
    s16 unk4;
    s16 unk6;
    u8 pad8[2];
    s16 unkA;
    s16 unkC;
    u8 padE[2];
    s16 unk10;
    s16 unk12;
    s16 unk14;
} Unk80063BC8;

void func_80063580(void);

void func_80063BC8(void) {
    Unk80063BC8 *d = (Unk80063BC8 *)D_800B604C->vals;

    d->unk4 = 0x1000;
    d->unkA = 30;
    d->unk6 = 1488;
    d->unkC = 0;
    d->unk14 = 300;
    d->unk10 = 10;
    d->unk12 = 30;
    if (D_800B64D4 == 1) {
        func_8005D2B0();
    }
    D_800B604C->func = func_80063580;
    func_80063580();
}

extern void MoveImage(RECT *rect, s32 x, s32 y);
extern u16 GetClut(s32 x, s32 y);

void func_80063C4C(void) {
    RECT r0 = {0x1C0, 0x100, 0x40, 0x100};
    RECT r1 = {0x2E0, 0x100, 0x20, 0x100};
    s16 i;

    MoveImage(&r0, 0x280, 0);
    DrawSync(0);
    MoveImage(&r1, 0x2C0, 0);
    DrawSync(0);
    i = 0x2FF;
    do {
        D_8018CDD4[i].tpage0 = GetTPage(0, 0, 0x280, 0);
        D_8018CDD4[i].tpage1 = GetTPage(0, 1, 0x280, 0);
        D_8018CDD4[i].tpage2 = GetTPage(0, 2, 0x280, 0);
        D_8018CDD4[i].clut = GetClut(D_8018CDD4[i].cx * 16 - 0x20, D_8018CDD4[i].cy);
    } while (i--);
}

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5960);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5968);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B596C);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5970);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5974);

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_80063DC0);

typedef struct {
    u8 pad0[0x30];
} Unk800640A8_Anim;

typedef struct {
    VECTOR pos[6];
    SVECTOR unk60[6];
    SVECTOR rot[6];
    VECTOR out[6];
    Unk800640A8_Anim anim[6];
    s16 unk240[6];
    s16 state[6];
    s16 unk258[6];
    s16 unk264;
    s16 unk266;
    u8 pad268[2];
    s16 unk26A;
    s16 unk26C[6];
} Unk800640A8;

extern SVECTOR D_800B5960;
extern void func_80048830(void *anim, s16 idx);

void func_800640A8(Unk800640A8 *obj, s16 idx, s16 arg2) {
    SVECTOR v = D_800B5960;

    obj->pos[idx].vx = idx * 350 - 525;
    obj->pos[idx].vy = 0;
    obj->pos[idx].vz = obj->unk26A;
    obj->rot[idx].vx = 0;
    obj->rot[idx].vy = func_80074910(0x1000);
    obj->rot[idx].vz = 0;
    obj->state[idx] = 0;
    obj->unk240[idx] = func_80074910(0x800);
    obj->unk258[idx] = 0;
    func_80028310(&obj->rot[idx], &v, &obj->pos[idx], &obj->out[idx]);
    func_80048B74(&obj->anim[idx]);
    func_80048830(&obj->anim[idx], arg2);
    func_80048C14(&obj->anim[idx], 0, func_80048BD0(3), 0xA4, 8);
    obj->unk26C[idx] = arg2;
}

typedef struct {
    u8 pad0[0x264];
    s16 unk264;
    s16 unk266;
    u8 pad268[2];
    s16 unk26A;
} Unk8005EA78;
typedef struct {
    u8 pad[0x1C];
    Unk8005EA78 *data;
} Unk8005EA78_Task;

extern void func_80063DC0();
extern void func_800640A8();

s32 func_8006420C(s16 a, s16 b) {
    Unk8005EA78_Task *task;
    Unk8005EA78 *obj;
    s16 i;
    s16 n;

    task = (Unk8005EA78_Task *)func_800724C4(func_80063DC0, 9, 0x278);
    i = 3;
    if (task != NULL) {
        obj = task->data;
        obj->unk26A = a;
        while (1) {
            func_800640A8(obj, i, b);
            n = i--;
            if (n == 0) break;
        }
        obj->unk266 = 0;
        obj->unk264 = 0;
        return (s32)obj;
    }
    return 0;
}

typedef struct {
    u8 pad0[0x24C];
    s16 unk24C[4];
} Unk800642A8_Obj;

typedef struct {
    s32 unk0;
    Unk800642A8_Obj *unk4[4];
} Unk800642A8;

void func_800642A8(void) {
    Unk800642A8 *d = (Unk800642A8 *)D_800B604C->vals;
    s16 i, j;

    i = 3;
    do {
        Unk800642A8_Obj *o = d->unk4[i];
        j = 3;
        do {
            o->unk24C[j] = 5;
        } while (j--);
    } while (i--);
}

typedef struct {
    s32 pad0;
    s32 objs[4];
} Unk80064308;

s32 func_8006420C(s16 a, s16 b);

void func_80064308(s32 b) {
    Unk80064308 *d = (Unk80064308 *)D_800B604C->vals;
    s16 i = 3;

    do {
        d->objs[i] = func_8006420C((s16)(i * 350 - 525), (s16)b);
    } while (i--);
}

typedef struct {
    s16 x;
    s16 y;
} Unk800643A8;

extern void func_80061E48(s16 x, s16 y);
extern void func_80061784(void);
extern void func_8006DE64(void);
extern void func_80062D14(void);
extern s16 D_800B6554;

void func_800643A8(void) {
    Unk800643A8 *p = (Unk800643A8 *)D_800B604C->vals;

    func_80061E48(p->x, p->y);
    p->x += 8;
    p->y += 0x40;
    func_80061784();
    func_8006DE64();
    if (D_800B5D5C == 6) {
        if (D_800B6554 == 1 || D_800B6554 == 4) {
            func_80072A40(8);
            D_800B604C->func = func_80062D14;
        } else {
            func_80026710(0x14);
            D_800B5FB4 = 0;
            func_80072A40(8);
            func_800728A4();
        }
    }
}

void func_80064478(void) {
}

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_80064480);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5978);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5980);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5984);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5988);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B598C);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5990);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5994);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5998);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B599C);

s16 D_800B59A4 = 6000;

s16 D_800B59A6 = 100;

typedef struct {
    u8 c[4];
} Color4;

extern Color4 D_800B5968;
extern Color4 D_800B596C;
extern Color4 D_800B5970;
extern Color4 D_800B5974;
extern char D_80091AD8[];
extern char D_80091AE8[];
extern char D_80091AF8[];

typedef struct {
    u8 pad0[0x48];
    s16 unk48;
    s16 pad4A;
    s16 unk4C;
} Unk80064884;

void func_80064884(Unk80064884 *o) {
    Color4 c0 = D_800B5968;
    Color4 c1 = D_800B596C;
    Color4 c2 = D_800B5970;
    Color4 c3 = D_800B5974;
    s16 t;
    s32 a;
    s32 b;

    if (o->unk48 > 0x300) {
        return;
    }
    t = o->unk48 + D_800B56A2 * 32;
    a = 0xBB800 / t;
    b = 0x38400 / t;
    o->unk48 = t;
    switch (o->unk4C) {
    case 0:
        func_800758C0(0xA0, 0x34, func_80077DC8(D_80091AD8), ((s16)a * 5) >> 3, (s16)b, (u8 *)&c0, (u8 *)&c1);
        break;
    case 1:
        func_800758C0(0xA0, 0x34, func_80077DC8(D_80091AE8), ((s16)a * 5) >> 3, (s16)b, (u8 *)&c0, (u8 *)&c1);
        break;
    case 2:
        func_800758C0(0xA0, 0x34, func_80077DC8(D_80091AF8), ((s16)a * 5) >> 3, (s16)b, (u8 *)&c0, (u8 *)&c1);
        break;
    }
}

typedef struct {
    u8 anim[0x14];
    s16 busy;
    u8 pad16[0x1A];
} Unk80064A7C_Anim;

typedef struct {
    VECTOR pos[4];
    u8 pad40[0x20];
    SVECTOR vel[4];
    u8 pad80[0xA0];
    Unk80064A7C_Anim anim[4];
    u8 pad1E0[0x6C];
    s16 unk24C[4];
    u8 pad254[4];
    s16 unk258[4];
} Unk80064A7C_Part;

typedef struct {
    u8 pad0[4];
    Unk80064A7C_Part *part[4];
    u8 pad14[8];
    s16 unk1C;
    s16 unk1E;
    s16 pad20;
    s16 unk22;
    u8 pad24[0x10];
    s16 unk34;
    u8 pad36[0xA];
    s16 unk40;
    s16 pad42;
    s16 unk44;
} Unk80064A7C;

void func_800685C0(s16 arg0, s16 arg1, s16 arg2);
void func_8006661C(VECTOR *pos);

void func_80064A7C(Unk80064A7C *o) {
    Unk80064A7C_Part *q;
    s16 k;
    s16 i;

    if (o->unk1E >= 0) {
        return;
    }
    if (o->unk22 == o->unk44) {
        return;
    }
    o->unk1E = 1;
    k = (o->unk22 * 16) / 100;
    o->unk1C = k;
    i = k / 4;
    if (i < 0) {
        i = 0;
    }
    if (i >= 4) {
        i = 3;
    }
    q = o->part[i];
    i = k % 4;
    if (o->unk34 != i) {
        switch ((s16)func_80074910(2)) {
        case 0:
            func_800685C0(0x10, 0x17D0, (s16)func_80074910(0xFFF));
        case 1:
            func_800685C0(0x11, 0x17D0, (s16)func_80074910(0xFFF));
        }
        func_800685C0((s16)func_80074910(3), 0x2000, (s16)func_80074910(0xFFF));
    }
    o->unk34 = i;
    q->unk24C[i] = 3;
    q->unk258[i] = 0;
    q->vel[i].vx = func_80074910(0x20) - 0x10;
    q->vel[i].vz = func_80074910(0x20) - 0x10;
    q->vel[i].vy = 0;
    func_80048C14(q->anim[i].anim, (s16)func_80074910(3) + 6, 0, 0xA4, 4);
    q->anim[i].busy = 1;
    func_8006661C(&q->pos[i]);
    o->unk40 = 0;
    o->unk22++;
}

extern Color4 D_800B5980;
extern Color4 D_800B5984;

typedef struct {
    u8 pad0[0x2A];
    s16 unk2A;
    u8 pad2C[0x1C];
    s16 unk48;
    s16 unk4A;
} Unk80064CD8_Obj;

void func_80064CD8(Unk80064CD8_Obj *o) {
    Color4 c1 = D_800B5980;
    Color4 c2 = D_800B5984;

    if (o->unk4A < 0x100) {
        o->unk4A += D_800B56A2 * 32;
        if (o->unk4A >= 0x100) {
            func_80068500(10);
            c1.c[0] = 0xFF;
            c1.c[1] = 0xFF;
            c1.c[2] = 0xFF;
            c2.c[0] = 0xFF;
            c2.c[1] = 0xFF;
            c2.c[2] = 0xFF;
        }
    } else {
        o->unk48 = 0x100;
    }
    func_8007633C(0xA0, 0x7F, o->unk2A, (0x3E8000 / o->unk4A * 0xA00) >> 12, 0xAF000 / o->unk4A, (u8 *)&c1, (u8 *)&c2);
}

typedef struct {
    u8 pad0[0x2A];
    s16 unk2A;
    u8 pad2C[0x1E];
    s16 unk4A;
} Unk80064E40;

extern s16 D_800B56A2;

void func_80064E40(Unk80064E40 *p) {
    Color4 top = D_800B5980;
    Color4 bottom = D_800B5984;

    if (p->unk4A >= 0x30) {
        p->unk4A -= D_800B56A2 * 32;
        if (p->unk4A >= 0x30) {
            func_8007633C(160, 127, p->unk2A, (0x3E8000 / p->unk4A) * 0xA00 >> 12, 0xAF000 / p->unk4A, top.c, bottom.c);
        }
    }
}

typedef struct {
    u8 pad0[0x38];
    s32 value;
} Unk80064F68;

extern Color4 D_800B5988;
extern Color4 D_800B598C;
extern Color4 D_800B5970;
extern Color4 D_800B5974;
extern char D_800B5638[];
extern char *func_80077DC8(char *);
extern void func_800758C0(s32 x, s32 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);
extern void func_8007633C(s32 x, s32 y, s32 value, s32 a3, s32 a4, u8 *a5, u8 *a6);

void func_80064F68(Unk80064F68 *p) {
    Color4 top1 = D_800B5988;
    Color4 bottom1 = D_800B598C;
    Color4 top2 = D_800B5970;
    Color4 bottom2 = D_800B5974;

    func_800758C0(90, 190, func_80077DC8(D_800B5638), 0xC00, 1280, top1.c, bottom1.c);
    func_8007633C(228, 188, p->value, 0xC00, 1280, top2.c, bottom2.c);
}

typedef struct {
    u8 pad0[0x38];
    u32 unk38;
    u32 unk3C;
} Unk8005F880;

void func_80065060(Unk8005F880 *arg0) {
    if (arg0->unk38 != 0) {
        if (arg0->unk38 < arg0->unk3C) {
            func_8006DE2C(arg0->unk38);
            arg0->unk38 = 0;
        } else {
            func_8006DE2C(arg0->unk3C);
            arg0->unk38 -= arg0->unk3C;
        }
    }
}

typedef struct {
    u8 pad0[0x2A];
    s16 unk2A;
    u8 pad2C[0xC];
    u32 unk38;
    u32 unk3C;
    u8 pad40[6];
    s16 unk46;
} Unk8005F8F0;

void func_800650D0(Unk8005F8F0 *obj) {
    obj->unk38 = obj->unk2A * obj->unk46;
    obj->unk3C = obj->unk38 >> 5;
    if (obj->unk3C == 0) {
        obj->unk3C = 1;
    }
}

extern s32 D_800B5F64;
extern char D_80091B14[];
extern u8 D_800B56D0[];
extern u8 D_800B56D8[];

void func_8006510C(void) {
    if (D_800B5F64 & 8) {
        func_800758C0(160, 211, func_80077DC8(D_80091B14), 0x320, 0x12C, D_800B56D8, D_800B56D0);
    }
}

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_80065178);

INCLUDE_RODATA("asm/dh3/nonmatchings/dh3", jtbl_80086F04);

INCLUDE_RODATA("asm/dh3/nonmatchings/dh3", D_80086F1C);

INCLUDE_RODATA("asm/dh3/nonmatchings/dh3", D_80086F34);

INCLUDE_RODATA("asm/dh3/nonmatchings/dh3", D_80086F44);

INCLUDE_RODATA("asm/dh3/nonmatchings/dh3", D_80086F50);

INCLUDE_RODATA("asm/dh3/nonmatchings/dh3", D_80086F6C);

INCLUDE_RODATA("asm/dh3/nonmatchings/dh3", D_80086F88);

INCLUDE_RODATA("asm/dh3/nonmatchings/dh3", D_80086FA0);

INCLUDE_RODATA("asm/dh3/nonmatchings/dh3", D_80086FC4);

INCLUDE_RODATA("asm/dh3/nonmatchings/dh3", D_80086FD8);

INCLUDE_RODATA("asm/dh3/nonmatchings/dh3", D_80086FEC);

extern u16 GetTPage(s32 tp, s32 abr, s32 x, s32 y);
extern void SetDrawMode(DR_MODE *p, s32 dfe, s32 dtd, s32 tpage, void *tw);

void func_8006595C(u8 c) {
    TILE *t = D_800B63AC;
    DR_MODE *m;

    t->x0 = 0;
    t->y0 = 0;
    t->w = 0x1FF;
    t->h = 0x100;
    SetTile(t);
    t->r0 = c;
    t->g0 = c;
    t->b0 = c;
    SetSemiTrans(t, 1);
    AddPrim(D_800B62CC + 1, t++);
    m = (DR_MODE *)t;
    SetDrawMode(m, 1, 1, GetTPage(0, 2, 0, 0), 0);
    AddPrim(D_800B62CC + 1, m);
    D_800B63AC = m + 1;
}

typedef struct {
    u8 pad0[0x32];
    s16 unk32;
} Unk80060168;

extern void func_800728A4(void);
extern void func_8006595C(u8 shade);

void func_80065A28(void) {
    Unk80060168 *obj = (Unk80060168 *)D_800B604C->vals;

    func_8006595C(obj->unk32);
    obj->unk32 -= 0x20;
    if (obj->unk32 < 0) {
        func_800728A4();
    }
}

void func_80065A28(void);

void func_80065A84(void) {
    ((Unk80060200 *)D_800B604C->vals)->unk32 = 0xFF;
    D_800B604C->func = func_80065A28;
    func_80065A28();
}

extern void *D_800B63AC;
extern u8 *D_800B6334;
extern u32 *D_800B62CC;
extern s16 D_800B5FB4;
extern void SetTile(TILE *p);
extern void AddPrim(void *ot, void *p);
extern void func_800728A4(void);

void func_80065AC0(void) {
    Unk80060200 *data = (Unk80060200 *)D_800B604C->vals;
    TILE *tile = D_800B63AC;
    s16 w, h;

    if ((u32)((u8 *)tile - D_800B6334) > 0xD7EF) {
        func_8005D108();
        D_800B5FB4 = 2;
        func_800728A4();
        return;
    }
    data->unk32 += 0x100;
    w = func_80071B7C(0, D_800B636C / 2, data->unk32);
    h = func_80071B7C(0, D_800B645C / 2, data->unk32);
    tile->w = w * 2;
    tile->h = h * 2;
    tile->x0 = D_800B636C / 2 - w;
    tile->y0 = D_800B645C / 2 - h;
    SetTile(tile);
    tile->r0 = 0;
    tile->g0 = 0;
    tile->b0 = 0;
    AddPrim(D_800B62CC + 1, tile);
    D_800B63AC = tile + 1;
    if (data->unk32 > 0x1068) {
        D_800B5FB4 = 2;
    }
}

extern void func_80065AC0(void);

void func_80065C2C(void) {
    ((Unk80060200 *)D_800B604C->vals)->unk32 = 0;
    D_800B604C->func = func_80065AC0;
}

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_80065C54);

typedef struct {
    s32 x;
    s32 y;
    s32 z;
    s32 padC;
    s16 size[32];
    s16 rotA[32];
    s16 life[32];
    s16 velX[32];
    s16 velY[32];
    s16 velZ[32];
    s16 rotB[32];
    s16 spin[32];
    s16 unk210;
    s16 unk212;
    s16 unk214;
} Unk8006661C;

void func_80066030(void) {
    Unk8006661C *obj = (Unk8006661C *)D_800B604C->vals;
    POLY_FT4 *prim;
    POLY_FT4 *p;
    s16 sxy[2];
    s32 shade;
    s16 depth;
    s16 dist;
    s16 z;
    s16 size;
    s16 a;
    s32 s;
    s32 c;
    s32 x;
    s16 y;
    s16 i;

    obj->unk214 += 0x20;
    D_800B6574.vx = obj->x - D_801981F4.vx;
    D_800B6574.vy = obj->y - D_801981F4.vy;
    D_800B6574.vz = obj->z - D_801981F4.vz;
    prim = D_800B63AC;
    ApplyMatrix(&D_801981D4, &D_800B6574, &D_801CA274);
    SetRotMatrix(&D_801981D4);
    func_80084978(&D_801981D4, &D_801CA274);
    SetTransMatrix(&D_801981D4);
    D_800B61CC = RotTransPers(&D_800B5A74, (s32 *)sxy, &D_800B5CFC, &D_800B642C);
    obj->unk210 += 0x20;
    depth = D_800B61CC;
    if (obj->unk210 > 0x280) {
        func_800728A4();
        return;
    }
    if (D_800B61CC > 0x40 && !(D_800B642C & ~0x1FFF)) {
        D_800B61CC -= 0x40;
        if (obj->unk210 > 0x180) {
            shade = (u32)(0x280 - obj->unk210) >> 1;
        } else {
            shade = 0x80;
        }
        size = D_800B61CC;
        dist = size;
        if (dist < 0x200) {
            dist = 0x200;
        }
        i = 3;
        p = prim;
        do {
            size = (obj->velY[i] * D_800B644C) / depth;
            if (size > 0x40) {
                size = 0x40;
            }
            x = (D_80094174[obj->rotA[i] & 0xFFF] * obj->size[i] * 4) >> 16;
            y = (D_80094174[(obj->rotA[i] + 0x400) & 0xFFF] * obj->size[i] * 4) >> 16;
            x = (x * D_800B644C) / dist;
            y = (y * D_800B644C) / dist;
            p->x0 = x + sxy[0];
            p->y0 = sxy[1] - ABS(y);
            a = obj->rotB[i];
            s = (D_80094174[a & 0xFFF] * size) >> 12;
            c = (D_80094174[(a + 0x400) & 0xFFF] * size) >> 12;
            obj->rotB[i] = a + obj->spin[i];
            p->x1 = s + p->x0;
            p->y1 = c + p->y0;
            p->x2 = p->x0 - s;
            p->y2 = p->y0 - c;
            p->x3 = c + p->x0;
            p->y3 = p->y0 - s;
            p->x0 = p->x0 - c;
            p->y0 = s + p->y0;
            if (sxy[1] < p->y0) {
                p->y0 = sxy[1];
            }
            if (sxy[1] < p->y1) {
                p->y1 = sxy[1];
            }
            if (sxy[1] < p->y2) {
                p->y2 = sxy[1];
            }
            if (sxy[1] < p->y3) {
                p->y3 = sxy[1];
            }
            *(u32 *)&p->u0 = *(u32 *)&D_8018CDD4[0x22C].u0;
            *(u32 *)&p->u1 = *(u32 *)&D_8018CDD4[0x22C].u1c;
            *(u16 *)&p->u2 = *(u16 *)&D_8018CDD4[0x22C].u2;
            *(u16 *)&p->u3 = *(u16 *)&D_8018CDD4[0x22C].u3;
            SetPolyFT4(prim);
            SetShadeTex(prim, 0);
            p->r0 = shade;
            p->g0 = shade;
            p->b0 = shade;
            SetSemiTrans(prim, 1);
            AddPrim(D_800B62CC + (D_800B61CC >> 3), p++);
            prim++;
            obj->size[i] += obj->life[i] * D_800B56A2;
            obj->velY[i] += obj->velZ[i] * D_800B56A2;
            if (obj->life[i] != 0 && obj->unk210 > 0x180) {
                obj->life[i]--;
            }
        } while (i--);
        D_800B63AC = prim;
    }
}

extern void func_80066030();

void func_8006661C(VECTOR *pos) {
    Unk8003BA6C_Task *t = func_800724C4(func_80066030, 3, 0x218);
    Unk8006661C *d;
    s16 i = 3;

    if (t != NULL) {
        d = (Unk8006661C *)t->data;
        d->unk210 = 0;
        d->unk214 = 0x140;
        d->x = pos->vx;
        d->y = pos->vy;
        d->z = pos->vz;
        do {
            d->size[i] = func_80074910(0x10) + 0x10;
            d->rotA[i] = func_80074910(0x1000);
            d->rotB[i] = func_80074910(0x1000);
            d->spin[i] = func_80074910(0x40) - 0x20;
            d->life[i] = func_80074910(4) + 6;
            d->velX[i] = func_80074910(0x40) - 0x20;
            d->velY[i] = func_80074910(0x30) + 0x20;
            d->velZ[i] = func_80074910(2) + 1;
        } while (i--);
    }
}

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_80066730);

void func_800686A0(s16 id, VECTOR *pos, s16 arg2);
void func_80067DEC(s16 voice);

void func_800669C0(Unk800B659C *obj, s16 side) {
    s16 l;
    s16 r;
    s32 d;

    if (D_800B61A4->unk0 == 5 && obj == D_800B659C) {
        if (side > 0) {
            l = 0x10;
            r = 0xA;
        } else {
            l = 0xA;
            r = 0x10;
        }
        D_8018CC68.unk0 = 0;
        D_8018CC68.unk2 = 0;
        D_8018CC68.unk4 = 0x1FFF;
        D_8018CC68.unk6 = func_80074910(0x100) + 0x400;
        D_8018CC68.unk8 = func_80074910(2) + 3;
        D_8018CC68.unk16 = l;
        func_800691E8(&D_8018CC68, (s32)func_80067DEC);
        D_8018CC68.unk0 = 0x1000;
        D_8018CC68.unk2 = func_80074910(0x100);
        d = func_80074910(0x80) - 0x40;
        D_8018CC68.unk16 = r;
        D_8018CC68.unk6 += d;
        func_800691E8(&D_8018CC68, (s32)func_80067DEC);
    } else {
        func_800686A0((s16)func_80074910(2) + 3, &obj->pos, (s16)func_80074910(8) + 0xC);
    }
}

extern s16 D_801F76F8;
extern volatile s16 D_800B5FFC;

void func_80066B1C(s32 v) {
    if (*(s16 *)&D_800B5FFC != 1) {
        D_801F76F8 = v;
    } else {
        D_801F76F8 = v / 2;
    }
}

extern SpuVoiceAttr D_801F76E4;
extern SpuVolume D_801FA254[];

void func_80066B58(s32 left, s32 right, s16 voice) {
    if (D_800B6614->unk178C != 0) {
        left = (left + right) >> 1;
        D_801F76E4.volume.left = (left * D_800B6614->unk1786) >> 12;
        D_801F76E4.volume.right = (left * D_800B6614->unk1786) >> 12;
    } else {
        D_801F76E4.volume.left = (left * D_800B6614->unk1786) >> 12;
        D_801F76E4.volume.right = (right * D_800B6614->unk1786) >> 12;
    }
    D_801FA254[voice].left = D_801F76E4.volume.left;
    D_801FA254[voice].right = D_801F76E4.volume.right;
}

extern SpuVoiceAttr D_801F76E4;

void func_80066C30(void) {
    D_801F76E4.volume.left = 0;
    D_801F76E4.volume.right = 0;
    D_801F76E4.mask = 3;
    D_801F76E4.voice = 0xFFFFFF;
    SpuSetVoiceAttr(&D_801F76E4);
}

extern SpuVoiceAttr D_801F6CB0;
extern SpuVolume D_801FA254[];

void func_80066C7C(void) {
    s16 i = 23;

    do {
        D_801F76E4.volume.left = D_801FA254[i].left;
        D_801F76E4.volume.right = D_801FA254[i].right;
        D_801F76E4.mask = 3;
        D_801F76E4.voice = 1 << i;
        SpuSetVoiceAttr(&D_801F76E4);
    } while (i-- != 0);
}

void func_8006902C(s16 v);

void func_80066D18(s16 id) {
    s32 unused[2];

    D_8018CC68.unk0 = 0x800;
    D_8018CC68.unk10 = func_80074910(0x40) + 0x40;
    D_8018CC68.unk2 = 5;
    D_8018CC68.unk4 = 3000;
    D_8018CC68.unk12 = 100;
    D_8018CC68.unk6 = 0x400;
    D_8018CC68.unk14 = -func_80074910(3) - 3;
    D_8018CC68.unk8 = id;
    func_800691E8(&D_8018CC68, (s32)func_8006902C);
    D_8018CC68.unk10 = -func_80074910(0x40) - 0x40;
    D_8018CC68.unk14 = -func_80074910(3) - 3;
    D_8018CC68.unk8 = id;
    func_800691E8(&D_8018CC68, (s32)func_8006902C);
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 padA;
    u32 unkC;
    union {
        s32 any;
        struct {
            s16 pan;
            s16 vol;
        } d;
    } fade;
    s16 bend;
    s16 unk16;
    u8 pad18[0xC];
    s32 unk24;
} Unk801DA6D0;

extern Unk801DA6D0 D_801DA6D0[];
extern SpuVoiceAttr D_801F76E4;
extern s16 D_800B622C;
extern struct Task *D_801F80B0[];
extern s16 D_800B6126;
extern s16 D_80094174[];

void func_80066E0C(s16 n) {
    Unk801DA6D0 *p = &D_801DA6D0[n];
    s16 d;
    s16 v;

    if (D_800B622C == 0 || D_801F80B0[3] == NULL || D_800B5D0C == 5) {
        func_80068BD4(n);
        return;
    }
    if ((D_80097304[2] & D_800B6224[0]) || (D_80097304[0] & D_800B6224[0])) {
        p->unk4 = func_8002881C(p->unk4, p->fade.d.vol, 0xFD0);
        p->unk6 = p->unk16;
    } else if (p->unk16 == 0x800) {
        p->unk6 = func_8002881C((u16)p->unk6, p->unk16 >> 1, 8);
        p->unk4 = func_8002881C(p->unk4, 0, 0x400);
    } else {
        p->unk4 = 0;
    }
    if (D_800B659C->unk196 != 0) {
        d = func_80028A48(&D_800B659C->pos, &D_801981F4);
        if (d > 0x2000) {
            d = 0x2000;
        }
        p->unk0 = (D_80094174[((u16)D_800B6126 + func_80028648(&D_801981F4, &D_800B659C->pos)) & 0xFFF] + 0x1000) >> 1;
        v = func_80071B7C(p->unk4, 0, d / 3);
    } else {
        p->unk0 = p->fade.d.pan;
        v = p->unk4;
    }
    func_80066B1C((u16)p->unk6 + p->bend);
    func_80066B58((s16)((v * (u16)p->unk0) >> 12), (s16)((v * (0x1000 - (u16)p->unk0)) >> 12), n);
    D_801F76E4.mask = 0x13;
    D_801F76E4.voice = 1 << n;
    SpuSetVoiceAttr(&D_801F76E4);
}

extern s16 D_800B5748;
void func_80066E0C();

void func_800670B8(void) {
    D_8018CC68.unk0 = 0;
    D_8018CC68.unk2 = 0;
    D_8018CC68.unk4 = 0;
    D_8018CC68.unk6 = 0x400;
    D_8018CC68.unk14 = 0;
    switch (D_800B5748) {
    case 0:
        D_8018CC68.unk12 = 0x3000;
        D_8018CC68.unk8 = 0x28;
        D_8018CC68.unk16 = 0x800;
        break;
    case 2:
        D_8018CC68.unk14 = 1;
        D_8018CC68.unk12 = 0x2710;
        D_8018CC68.unk8 = 0x36;
        D_8018CC68.unk16 = 0x4C8;
        break;
    case 3:
        D_8018CC68.unk14 = 1;
        D_8018CC68.unk12 = 0x2FA8;
        D_8018CC68.unk8 = 0x35;
        D_8018CC68.unk16 = 0x384;
        break;
    default:
        D_8018CC68.unk14 = 1;
        D_8018CC68.unk12 = 0x2710;
        D_8018CC68.unk8 = 0x35;
        D_8018CC68.unk16 = 0x4C8;
        break;
    }
    D_8018CC68.unk10 = 0x200;
    func_800691E8(&D_8018CC68, (s32)func_80066E0C);
    D_8018CC68.unk10 = 0xE00;
    D_8018CC68.unk14 = 0;
    func_800691E8(&D_8018CC68, (s32)func_80066E0C);
}

void func_80067210(void) {
    D_800B6374 = func_80074910(4) + 0x24;
}

void func_8006723C(void) {
    D_800B6374 = func_80074910(4) + 0x20;
}

void func_80067268(void) {
    if (D_800B604C->unk14-- < 0) {
        D_800B6374 = func_80074910(4) + 0x20;
        func_800728A4();
    }
}

void func_80067268(void);

void func_800672BC(void) {
    D_800B5EFC[0] = func_80074910(20) + 30;
    func_80072374(func_80067268, 0);
}

extern s16 D_800B5D2C;

s16 func_800672F8(s16 flag) {
    s32 r;

    if (flag) {
        D_800B5D2C = func_80074910(2) + (s16)(D_800B5D2C + 1);
    }
    r = D_800B5D2C % 6;
    return (r < 0 ? -r : r) + 10;
}

void func_8006738C(void) {
}

extern s16 D_800B64E4;
s16 func_800672F8();
void func_800683FC(s16 id, void *pos);

void func_80067394(void *p, s16 arg) {
    if (D_800B64E4 == 0) {
        func_800683FC(func_800672F8(1), p);
    } else if (D_800B61A4->unk0 == 5) {
        func_80068200(func_800672F8(1), p);
        func_8006862C(5);
        func_80068500(func_800672F8(1));
    } else {
        func_80068200(func_800672F8(1), p);
        func_800683FC(func_800672F8(1), &D_800B659C->unk50);
    }
}

extern Unk801DA6D0 D_801DA6D0[];
extern s16 D_800B5D34;

void func_80067470(s16 voice) {
    Unk801DA6D0 *e = &D_801DA6D0[voice];
    s16 d;
    s16 v;
    s16 l;
    s16 r;

    if (D_800B659C->unk196 != 0) {
        d = func_80028A48(&D_800B659C->pos, &D_801981F4);
        if (d > 0x2000) {
            return;
        }
        D_800B5D34 = (D_80094174[((u16)D_800B6126 + func_80028648(&D_800B659C->pos, &D_801981F4)) & 0xFFF] + 0x1000) >> 1;
        v = func_80071B7C(e->unk4, 0, d / 2);
        l = (v * D_800B5D34) >> 12;
        r = (v * (0x1000 - D_800B5D34)) >> 12;
    } else {
        l = (e->unk4 * (u16)e->unk0) >> 12;
        r = (e->unk4 * (0x1000 - (u16)e->unk0)) >> 12;
    }
    func_80066B58(l, r, voice);
}

extern s16 D_800B5748;
extern s16 D_800B59A8[];
extern s16 D_800B59B0[];

s32 func_800675D8(s16 a) {
    s32 v = a;

    v *= D_800B59A8[D_800B5748];
    v >>= 12;
    v += D_800B59B0[D_800B5748];
    return (s16)v;
}

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B59A8);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B59B0);

extern s16 D_800B59A4;
extern s16 D_800B5748;
extern u16 D_800B5764[];

void func_80067630(void) {
    D_8018CC68.unk2 = 0;
    if (D_800B659C->unk196 != 0) {
        D_8018CC68.unk0 = 0x800;
        D_8018CC68.unk4 = D_800B59A4 / 2;
    } else {
        D_8018CC68.unk0 = 0;
        D_8018CC68.unk6 = 0x41A;
        D_8018CC68.unk4 = D_800B59A4;
        D_8018CC68.unk8 = D_800B5764[D_800B5748];
        func_800691E8(&D_8018CC68, 0);
        D_8018CC68.unk0 = 0x1000;
    }
    D_8018CC68.unk6 = 0x418;
    D_8018CC68.unk8 = D_800B5764[D_800B5748];
    func_800691E8(&D_8018CC68, 0);
}

extern s16 D_800B5736;
extern s16 D_800B5738;
extern s16 D_800B65BC;

void func_8006772C(void) {
    D_800B5736 = 1;
    D_800B5738 = 0x226;
    D_800B65BC = 0;
}

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_80067754);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B59B8);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B59C0);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B59C8);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B59D0);

extern s16 D_800B573A;
extern s16 D_800B5738;
extern s16 D_800B622C;
void func_80068BD4(s16);
s32 func_80074910(s32);

void func_80067CA8(voice)
s16 voice;
{
    Unk801DA6D0 *e = &D_801DA6D0[voice];
    s32 p;

    if (D_800B622C == 0 || D_801F80BC == NULL) {
        func_80068BD4(voice);
        return;
    }
    e->unk4 = (D_800B573A * e->fade.d.vol) >> 12;
    func_80067470(voice);
    p = func_800675D8((s16)(func_80074910(8) + (D_800B5738 + e->unk16)));
    if (D_800B659C->unk124 != 0) {
        p += D_800B659C->unk124 * 15;
    } else if (D_800B659C->unk14C > 8) {
        p += 0x200;
    }
    func_80066B1C((s16)p);
    D_801F76E4.mask = 0x13;
    D_801F76E4.voice = 1 << voice;
    SpuSetVoiceAttr(&D_801F76E4);
}

extern Unk801DA6D0 D_801DA6D0[];
void func_80068BD4(s16);

void func_80067DEC(s16 voice) {
    Unk801DA6D0 *e = &D_801DA6D0[voice];
    s16 st;

    if (e->unkC > 10) {
        st = SpuGetKeyStatus(1 << voice);
        if (st == 0 || st == 3) {
            func_80068BD4(voice);
            return;
        }
    }
    if (e->unk16 < e->unkC) {
        e->unk4 -= 0x100;
        if (e->unk4 < 0) {
            e->unk4 = 0;
        }
        func_80066B58((s16)((e->unk4 * (u16)e->unk0) >> 12), (s16)((e->unk4 * (0x1000 - (u16)e->unk0)) >> 12), voice);
        D_801F76E4.mask = 3;
        D_801F76E4.voice = 1 << voice;
        SpuSetVoiceAttr(&D_801F76E4);
    }
    if (e->unk4 == 0) {
        func_80068BD4(voice);
    }
}

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_80067F3C);

extern s16 D_800B622C;

void func_800681F0(void) {
    D_800B622C = 0;
}

extern s16 D_800B5D34;
extern s16 D_800B63DC;

void func_80068200(s16 id, void *pos) {
    u8 unused[8];
    s32 dist = func_80028A48(pos, &D_801981F4);

    if (dist < 0x2001) {
        s32 ang = func_80028648(&D_801981F4, pos);

        D_800B5D34 = (D_80094174[((u16)D_800B6126 + ang) & 0xFFF] + 0x1000) >> 1;
        D_800B63DC = func_80071B7C(0x3FFF, 0, dist / 2);
        D_8018CC68.unk0 = D_800B5D34;
        D_8018CC68.unk2 = 0;
        D_8018CC68.unk4 = D_800B63DC;
        D_8018CC68.unk6 = func_80074910(0x100) + 0x400;
        D_8018CC68.unk8 = id;
        func_800691E8(&D_8018CC68, 0);
    }
}

extern s16 D_800B5D34;
extern s16 D_800B63DC;

void func_80068304(s16 id, VECTOR *pos) {
    u8 unused[8];
    s32 dist = func_80028A48(pos, &D_801981F4);

    if (dist < 0x2001) {
        s32 ang = func_80028648(&D_801981F4, pos);

        D_800B5D34 = (D_80094174[((u16)D_800B6126 + ang) & 0xFFF] + 0x1000) >> 1;
        D_800B63DC = func_80071B7C(0x3FFF, 0, dist / 2);
        D_8018CC68.unk0 = D_800B5D34;
        D_8018CC68.unk2 = 0;
        D_8018CC68.unk4 = D_800B63DC;
        D_8018CC68.unk6 = 0x400;
        D_8018CC68.unk8 = id;
        func_800691E8(&D_8018CC68, 0);
    }
}

void func_800683FC(s16 id, void *pos) {
    u8 unused[8];
    s32 dist = func_80028A48(pos, &D_801981F4);

    if (dist < 0x2001) {
        s32 ang = func_80028648(&D_801981F4, pos);

        D_800B5D34 = (D_80094174[((u16)D_800B6126 + ang) & 0xFFF] + 0x1000) >> 1;
        D_800B63DC = func_80071B7C(0x3FFF, 0, dist / 2);
        D_8018CC68.unk0 = D_800B5D34;
        D_8018CC68.unk2 = 0;
        D_8018CC68.unk4 = D_800B63DC;
        D_8018CC68.unk6 = func_80074910(0x100) + 0x400;
        D_8018CC68.unk8 = id;
        func_800691E8(&D_8018CC68, 0);
    }
}

void func_80068500(s32 id) {
    u8 unused[8];
    s32 d;

    D_8018CC68.unk0 = 0;
    D_8018CC68.unk2 = 10;
    D_8018CC68.unk4 = 0x3FFF;
    D_8018CC68.unk6 = func_80074910(100) + 0x400;
    D_8018CC68.unk8 = id;
    func_800691E8(&D_8018CC68, 0);
    D_8018CC68.unk0 = 0x1000;
    D_8018CC68.unk2 = 0;
    D_8018CC68.unk4 = 0x3FFF;
    d = func_80074910(0x20) - 0x10;
    D_8018CC68.unk6 += d;
    func_800691E8(&D_8018CC68, 0);
}

void func_800685C0(s16 arg0, s16 arg1, s16 arg2) {
    s32 unused[2];

    D_8018CC68.unk0 = arg2;
    D_8018CC68.unk2 = 0;
    D_8018CC68.unk4 = arg1;
    D_8018CC68.unk6 = func_80074910(100) + 0x400;
    D_8018CC68.unk8 = arg0;
    func_800691E8(&D_8018CC68, 0);
}

void func_8006862C(s16 arg0) {
    s32 unused[2];

    D_8018CC68.unk0 = 0x800;
    D_8018CC68.unk2 = 0;
    D_8018CC68.unk4 = 0x3FFF;
    D_8018CC68.unk6 = func_80074910(0x80) + 0x400;
    D_8018CC68.unk8 = arg0;
    func_800691E8(&D_8018CC68, 0);
}

void func_80067DEC();

void func_800686A0(s16 id, VECTOR *pos, s16 arg2) {
    u8 unused[8];
    s16 dist = func_80028A48(pos, &D_801981F4);

    if (dist < 0x2001) {
        s32 ang = func_80028648(&D_801981F4, pos);
        s16 pan = (D_80094174[((u16)D_800B6126 + ang) & 0xFFF] + 0x1000) >> 1;
        s16 vol = func_80071B7C(0x3FFF, 0, dist / 2);

        D_8018CC68.unk0 = pan;
        D_8018CC68.unk2 = 0;
        D_8018CC68.unk4 = vol;
        D_8018CC68.unk6 = func_80074910(0x200) + 0x300;
        D_8018CC68.unk8 = id;
        D_8018CC68.unk16 = arg2;
        func_800691E8(&D_8018CC68, (s32)func_80067DEC);
    }
}

void func_800687A8(id)
s16 id;
{
    s32 unused[2];
    s16 i = 3;

    do {
        D_8018CC68.unk0 = (i << 12) / 3;
        D_8018CC68.unk2 = 0;
        D_8018CC68.unk4 = 0x3FFF;
        D_8018CC68.unk6 = func_80074910(0x200) + 0x300;
        D_8018CC68.unk8 = id;
        func_800691E8(&D_8018CC68, 0);
    } while (i--);
    D_8018CC68.unk0 = 0x800;
    D_8018CC68.unk2 = 0;
    D_8018CC68.unk4 = 0x3FFF;
    D_8018CC68.unk6 = 0x100;
    D_8018CC68.unk8 = id;
    func_800691E8(&D_8018CC68, 0);
}

extern s32 D_801FA0C4[];
extern s16 D_800B64CC;
extern s16 D_800B6404;
extern u32 D_800B621C;
extern SpuVoiceAttr D_801F76E4;
void func_80066B58(s32 left, s32 right, s16 voice);
void SpuSetKey(long on_off, unsigned long voice_bit);

void func_8006889C(s16 voice) {
    s32 ch = voice;
    s16 snd = D_800B64CC;
    u32 bit;
    s16 status;

    if (snd != 0) {
        if (snd != D_800B6404) {
            D_800B6404 = snd;
            bit = 1 << ch;
            status = SpuGetKeyStatus(bit);
            if (status != 0 && status != 3) {
                return;
            }
            SpuSetKey(0, bit);
            D_800B621C |= bit;
            func_80066B58(0xFB8, 0x3FFF, ch);
            D_801F76E4.mask |= 3;
            D_801F76E4.addr = D_801FA0C4[D_800B64CC];
            D_801F76E4.mask = 0x83;
            D_801F76E4.voice = bit;
            SpuSetVoiceAttr(&D_801F76E4);
        }
        D_800B64CC = 0;
    }
}

void func_8006899C(s32 n) {
    u8 unused[8];

    D_800B64CC = n;
}

void func_8006889C();

void func_800689B0(void) {
    D_8018CC68.unk0 = 0x200;
    D_8018CC68.unk2 = 0;
    D_8018CC68.unk4 = 0;
    D_8018CC68.unk6 = 0x400;
    D_8018CC68.unk8 = 5;
    D_8018CC68.unk18 = 200;
    D_8018CC68.unk19 = 120;
    D_8018CC68.unk1A = 80;
    D_800B64CC = 0;
    func_800691E8(&D_8018CC68, (s32)func_8006889C);
}

extern s32 D_801FA0C4[];
extern s16 D_800B6374;
extern s16 D_800B62DC;
extern u32 D_800B621C;
extern SpuVoiceAttr D_801F76E4;
void func_80066B58(s32 left, s32 right, s16 voice);
void SpuSetKey(long on_off, unsigned long voice_bit);

void func_80068A3C(s16 voice) {
    s32 ch = voice;
    s16 snd = D_800B6374;
    u32 bit;
    s16 status;

    if (snd != 0) {
        if (snd != D_800B62DC) {
            D_800B62DC = snd;
            bit = 1 << ch;
            status = SpuGetKeyStatus(bit);
            if (status != 0 && status != 3) {
                return;
            }
            SpuSetKey(0, bit);
            D_800B621C |= bit;
            func_80066B58(0x3FFF, 0xFB8, ch);
            D_801F76E4.addr = D_801FA0C4[D_800B6374];
            D_801F76E4.mask = 0x83;
            D_801F76E4.voice = bit;
            SpuSetVoiceAttr(&D_801F76E4);
        }
        D_800B6374 = 0;
    }
}

void func_80068B34(s32 n) {
    u8 unused[8];

    D_800B6374 = n;
}

void func_80068A3C();

void func_80068B48(void) {
    D_8018CC68.unk0 = 0x200;
    D_8018CC68.unk2 = 0;
    D_8018CC68.unk4 = 0;
    D_8018CC68.unk6 = 0x400;
    D_8018CC68.unk8 = 5;
    D_8018CC68.unk18 = 80;
    D_8018CC68.unk19 = 30;
    D_8018CC68.unk1A = 10;
    D_800B6374 = 0;
    func_800691E8(&D_8018CC68, (s32)func_80068A3C);
}

typedef struct {
    u32 unk0;
    u8 pad4[0x14];
    s32 unk18;
    u8 pad1C[0xC];
} Unk801DA6DC;

extern Unk801DA6DC D_801DA6DC[];
extern SpuVoiceAttr D_801F76E4;
extern void func_80066B58(s32 left, s32 right, s16 voice);

void func_80068BD4(s16 voice) {
    s32 bit;

    D_801DA6DC[voice].unk18 = 0;
    D_801DA6DC[voice].unk0 = -1;
    func_80066B58(0, 0, voice);
    D_801F76E4.mask = 3;
    bit = 1 << voice;
    D_801F76E4.voice = bit;
    SpuSetVoiceAttr(&D_801F76E4);
    SpuSetKey(0, bit);
}

extern s16 D_800B655C;
extern s16 D_800B5EEC;
extern u32 D_800B621C;
extern u8 D_800B64BC;
extern s16 D_800B6404;
extern s16 D_800B62DC;
extern long SpuSetReverbVoice(long on_off, unsigned long voice_bit);

void func_80068C70(void) {
    SpuVoiceAttr attr;
    s16 i;

    D_800B655C = -1;
    D_800B5EEC = 0;
    D_800B621C = 0;
    D_800B64BC = 0;
    i = 0x17;
    do {
        D_801DA6DC[i].unk0 = -1;
        D_801DA6DC[i].unk18 = 0;
        D_801FA254[i].left = 0;
        D_801FA254[i].right = 0;
    } while (i--);
    D_800B622C = 0;
    D_800B6404 = -1;
    D_800B62DC = -1;
    D_800B64CC = 0;
    D_800B6374 = 0;
    SpuSetKey(0, 0xFFFFFF);
    attr.mask = 0xFF93;
    attr.voice = 0xFFFFFF;
    attr.volume.left = 0x3FFF;
    attr.volume.right = 0x3FFF;
    attr.pitch = 0x1000;
    attr.a_mode = 1;
    attr.s_mode = 1;
    attr.r_mode = 3;
    attr.ar = 0;
    attr.dr = 0;
    attr.sr = 0;
    attr.rr = 0;
    attr.sl = 15;
    SpuSetReverbVoice(0, 0xFFFFFF);
    SpuSetVoiceAttr(&attr);
    D_800B655C = 0;
}

extern u32 D_800B621C;
void SpuSetKey(long on_off, unsigned long voice_bit);

void func_80068DCC(void) {
    SpuSetKey(1, D_800B621C);
    D_800B621C = 0;
}

extern u8 D_800B656C;
extern s16 D_800B655C;

void func_80068DFC(void) {
    s32 n;

    if (D_800B5EB4 != 0 && D_800B655C == 0) {
        func_80068DCC();
        n = 0x117;
        D_800B656C = n;
        do {
            if (D_801DA6D0[D_800B656C].unk24 != 0) {
                D_801DA6D0[D_800B656C].unkC += D_800B56A2;
                ((void (*)())D_801DA6D0[D_800B656C].unk24)(D_800B656C);
            }
        } while (D_800B656C--);
    }
}

void func_80068EE0(s16 voice) {
    s16 status = SpuGetKeyStatus(1 << voice);

    if (D_801DA6DC[voice].unk0 >= 6 && (status == 0 || status == 3)) {
        func_80068BD4(voice);
    }
}

extern Unk801DA6D0 D_801DA6D0[];

void func_80068F58(s16 voice) {
    Unk801DA6D0 s;
    Unk801DA6D0 *e = &D_801DA6D0[voice];

    if (e->unkC == 8 && e->unk4 > 0x100) {
        s.unk0 = 0x1000 - e->unk0;
        s.unk2 = e->unk2;
        s.unk4 = e->unk4 >> 1;
        s.unk6 = e->unk6;
        s.unk8 = e->unk8;
        func_800691E8((Unk8015EB3C *)&s, (s32)func_80068F58);
    } else if (e->unkC > 8) {
        func_80068EE0(voice);
    }
}

void func_8006902C(s16 v) {
    Unk801DA6D0 *e = &D_801DA6D0[v];
    s32 n;

    D_801F76E4.mask = 0;
    if (e->fade.d.vol != 0) {
        e->unk4 += e->fade.d.vol;
        if (e->unk4 <= 0) {
            e->unk4 = 0;
            D_801DA6D0[v].unk24 = 0;
        } else if (e->unk4 > 0x1000) {
            e->unk4 = 0x1000;
        }
    }
    if (e->fade.any != 0) {
        e->unk0 += e->fade.d.pan;
        func_80066B58((s16)((e->unk4 * (u16)e->unk0) >> 12), (s16)((e->unk4 * (0x1000 - (u16)e->unk0)) >> 12), v);
        D_801F76E4.mask |= 3;
    }
    if (e->bend != 0) {
        n = (u16)e->unk6 + e->bend;
        func_80066B1C((u16)e->unk6);
        D_801F76E4.mask |= 0x10;
        if (n <= 0) {
            e->unk4 = 0;
            D_801DA6D0[v].unk24 = 0;
        } else {
            e->unk6 = n;
        }
    }
    D_801F76E4.voice = 1 << v;
    SpuSetVoiceAttr(&D_801F76E4);
    func_80068EE0(v);
}

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_800691E8);

void func_80069590(s32 vol, s32 pan) {
    SpuCommonAttr attr;
    s32 d = (vol * pan) >> 14;

    attr.mask = 0x3;
    attr.mvol.left = vol - d;
    attr.mvol.right = vol + d;
    SpuSetCommonAttr(&attr);
}

extern char D_801FA2BC[];

void func_800695DC(void) {
    SpuVoiceAttr v;
    SpuCommonAttr c;
    SpuReverbAttr r;

    SpuInitMalloc(16, D_801FA2BC);
    SpuSetTransferMode(0);
    c.mask = 0x3F3;
    c.mvol.left = 0x3FFF;
    c.mvol.right = 0x3FFF;
    c.mvolx.left = 0x3FFF;
    c.mvolx.right = 0x3FFF;
    c.cd.volume.left = func_80071B7C(0, 0x3FFF, D_800B6614->unk1784);
    c.cd.volume.right = func_80071B7C(0, 0x3FFF, D_800B6614->unk1784);
    c.cd.reverb = 0;
    c.cd.mix = 1;
    SpuSetCommonAttr(&c);
    if (D_800936C4[D_800B640C].unkA != 0) {
        r.mode = 5;
        r.mask = 0x1F;
        SpuSetReverbModeParam(&r);
        r.depth.left = 0;
        r.depth.right = 0;
        r.mask = 6;
        SpuSetReverbDepth(&r);
        SpuReserveReverbWorkArea(1);
        SpuClearReverbWorkArea(5);
        SpuSetReverb(1);
        r.depth.left = 0x2EE0;
        r.depth.right = 0x2EE0;
        r.mask = 6;
        SpuSetReverbDepth(&r);
    } else {
        r.depth.left = 0;
        r.depth.right = 0;
        r.mask = 6;
        SpuSetReverbDepth(&r);
        SpuClearReverbWorkArea(0x100);
        SpuReserveReverbWorkArea(0);
        SpuSetReverb(0);
    }
    v.mask = 0xFF93;
    v.voice = 0xFFFFFF;
    v.volume.left = 0x3FFF;
    v.volume.right = 0x3FFF;
    v.pitch = 0x1000;
    v.a_mode = 1;
    v.s_mode = 1;
    v.r_mode = 3;
    v.ar = 0;
    v.dr = 0;
    v.sr = 0;
    v.rr = 0;
    v.sl = 15;
    SpuSetVoiceAttr(&v);
}

typedef struct {
    u8 pad0[8];
    s32 offset;
    u8 padC[0x2C];
} Unk800697A8_Entry;

typedef struct {
    s32 count;
    s32 size;
    Unk800697A8_Entry entries[1];
} Unk800697A8;

extern int printf(const char *fmt, ...);
extern char D_80086F1C[];
extern s32 D_801FA0C4[];

s32 func_800697A8(s32 base, Unk800697A8 *bank) {
    s32 count = bank->count;
    Unk800697A8_Entry *e = bank->entries;
    u8 *data = (u8 *)(e + count);
    s32 addr = SpuMalloc(bank->size);
    s32 i;

    if (addr == -1) {
        printf(D_80086F1C);
    } else {
        SpuSetTransferStartAddr(addr);
        SpuRead(data, bank->size);
        for (i = count - 1; i != -1; i--) {
            D_801FA0C4[base++] = addr + e->offset;
            e++;
        }
    }
    return addr;
}

void func_80069894(void) {
    D_8018CC68.unk0 = 0x800;
    D_8018CC68.unk2 = 0;
    D_8018CC68.unk4 = 0x3000;
    D_8018CC68.unk6 = 0x400;
    D_8018CC68.unk8 = 0x48;
    func_800691E8(&D_8018CC68, 0);
}

void func_800698F0(void) {
    D_8018CC68.unk0 = 0x800;
    D_8018CC68.unk2 = 0;
    D_8018CC68.unk4 = 0x3000;
    D_8018CC68.unk6 = 0x400;
    D_8018CC68.unk8 = func_80074910(20) + 20;
    func_800691E8(&D_8018CC68, 0);
}

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_8006995C);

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
extern struct Task *D_801F80B0[];
extern void *D_801FAB78[];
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

extern struct Task *D_801F80B0[];
extern void *D_801FAB78[];
extern s16 D_800B5730;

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

extern s16 D_800B61DC;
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

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_8006A7A4);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B59E0);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B59E4);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B59EC);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B59F4);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B59FC);

u8 D_800B5A0C = 0;

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5A10);

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_8006AB3C);

typedef struct {
    u8 pad0[0x80];
    s32 unk80;
    s32 unk84;
    s32 unk88;
    u8 pad8C[8];
    s32 unk94[16];
    s16 unkD4[16];
    s16 unkF4[16];
    s16 unk114[16];
    s16 unk134[16];
    s16 unk154[16];
    s16 unk174[16];
    s16 unk194[16];
    s16 unk1B4[16];
    s16 unk1D4;
    s16 unk1D6;
    s16 unk1D8;
    s16 unk1DA;
    s16 unk1DC;
} Unk8006B170;

void func_8006AB3C();

void func_8006B170(SVECTOR *pos) {
    struct Task *t = func_80072768(D_801F80B0[0], func_8006AB3C, 0x1E0);
    Unk8006B170 *d;
    s16 i;
    s16 r;
    s32 j;
    s32 x;

    if (t != NULL) {
        t->flags = 3;
        d = (Unk8006B170 *)t->vals;
        d->unk80 = pos->vx;
        d->unk84 = pos->vy;
        d->unk88 = pos->vz;
        i = 15;
        do {
            r = func_80074910(0x1000);
            x = func_80071B7C(0x32, 0x32, r);
            j = i;
            d->unk94[j] = x;
            d->unk174[j] = 1;
            d->unk1DA = 0xC;
            d->unkF4[j] = 0x100;
            d->unk154[j] = func_80071B7C(6, 10, r);
            d->unkD4[j] = j << 8;
            d->unk114[j] = 0xF0;
            d->unk194[j] = func_80074910(0x1000);
            d->unk1B4[j] = func_80074910(10) + 10;
            d->unk1D4 = 9;
            d->unk1DC = 2;
        } while (i--);
    }
}

void func_8006B2B4(VECTOR *pos, s16 c, s16 size) {
    struct Task *t = func_80072768(D_801F80B0[0], func_8006AB3C, 0x1E0);
    Unk8006B170 *d;
    s16 i;
    s16 r;
    s32 j;
    s32 x;

    if (t != NULL) {
        t->flags = 3;
        d = (Unk8006B170 *)t->vals;
        d->unk80 = pos->vx;
        d->unk84 = pos->vy;
        d->unk88 = pos->vz;
        i = 15;
        do {
            r = func_80074910(0x1000);
            x = func_80071B7C(1, 2, r);
            j = i;
            d->unk174[j] = x;
            d->unk1DA = size / 2;
            d->unkF4[j] = 0xA0;
            d->unk1B4[j] = func_80074910(10) + 10;
            d->unk1DC = 6;
            d->unk94[j] = func_80071B7C(0x28, 0x28, r);
            d->unk154[j] = func_80071B7C(0xF, 0x1E, r);
            d->unkD4[j] = j << 8;
            d->unk114[j] = c;
            d->unk194[j] = func_80074910(0x1000);
            d->unk1D4 = 0x261;
        } while (i--);
    }
}

void func_8006B424(void) {
}

void func_8006B42C(void) {
}

void func_8006B434(void) {
}

void func_8006B43C(void) {
}

void func_8006B444(void) {
}

void func_8006B44C(void) {
}

void func_8006B454(void) {
}

void func_8006B45C(void) {
}

void func_8006B464(void) {
}

void func_8006B46C(void) {
}

void func_8006B474(void) {
}

void func_8006B47C(void) {
}

void func_8006B484(void) {
}

void func_8006B48C(s16 id, s32 *box) {
    u8 *m = (u8 *)D_801FAB28[id];
    Unk8005D3DC *q;
    SVECTOR *v;
    s32 t;

    if (m == NULL) {
        D_800B5EFC[0] = id;
        func_80072374(func_8006B47C, 0);
        return;
    }
    box[0] = 0;
    box[1] = 0;
    box[2] = 0;
    for (q = (Unk8005D3DC *)(m + 8); q->unk14 != 0; q++) {
        if ((q->flags & 0x7F) == 0xC || (q->flags & 0x7F) == 0xD) {
            continue;
        }
        v = q->v[0];
        if (v->pad != 0) {
            t = v->vx < 0 ? -v->vx : v->vx;
            if (box[0] < t) {
                box[0] = t;
            }
            t = v->vz < 0 ? -v->vz : v->vz;
            if (box[2] < t) {
                box[2] = t;
            }
            t = v->vy < 0 ? -v->vy : v->vy;
            if (box[1] < t) {
                box[1] = t;
            }
        }
        v = q->v[2];
        if (v->pad != 0) {
            t = v->vx < 0 ? -v->vx : v->vx;
            if (box[0] < t) {
                box[0] = t;
            }
            t = v->vz < 0 ? -v->vz : v->vz;
            if (box[2] < t) {
                box[2] = t;
            }
            t = v->vy < 0 ? -v->vy : v->vy;
            if (box[1] < t) {
                box[1] = t;
            }
        }
    }
    box[0] = (box[0] + 1) << 12;
    box[2] = (box[2] + 1) << 12;
    box[1] = (box[1] + 1) << 12;
}

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_8006B670);

typedef struct {
    u8 pad0[0x10];
    s32 x;
    s32 y;
    s32 z;
} Unk8006CB7CParent;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
    u8 padC[0x184];
    u8 unk190[16];
    u8 pad1A0[0x10];
    u8 unk1B0[16];
    u8 pad1C0[0x10];
    s16 unk1D0;
    s16 unk1D2;
    struct Task *parent;
    s32 parentId;
    s16 unk1DC;
} Unk8006BCF8;

void func_8006B670(void);

void func_8006BCF8(struct Task *parent, s32 arg1) {
    struct Task *t;
    Unk8006BCF8 *p;
    Unk8006CB7CParent *q;
    s16 i;

    t = func_80072768(parent, func_8006B670, 0x1E0);
    i = 15;
    if (t != NULL) {
        p = (Unk8006BCF8 *)t->vals;
        p->parent = parent;
        p->parentId = parent->id;
        p->unk1D2 = arg1;
        t->flags = 0x31;
        do {
            p->unk190[i] = 0;
            p->unk1B0[i] = func_80074910(0x1000);
        } while (i--);
        p->unk1D0 = 0;
        p->unk1DC = 0;
        q = (Unk8006CB7CParent *)parent->vals;
        p->x = q->x;
        p->y = q->y;
        p->z = q->z;
    }
}

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_8006BDD0);

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_8006C3E8);

typedef struct {
    s32 x;
    s32 y;
    s32 z;
    u8 padC[4];
    s16 unk10;
    s16 pad12;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    u8 pad20[0x204];
    s16 unk224;
    s16 unk226[16];
    s16 unk246;
    s16 unk248;
    s16 pad24A;
    s16 unk24C;
    s16 unk24E;
    s16 unk250;
    u8 pad252[0x22];
    struct Task *parent;
    s32 parentId;
} Unk8006CB7C;

extern void func_8006BDD0(void);

void func_8006CB7C(struct Task *parent, s32 arg1) {
    struct Task *t;
    Unk8006CB7C *p;
    Unk8006CB7CParent *q;
    s16 i;

    t = func_80072768(parent, func_8006BDD0, 0x27C);
    if (t != NULL) {
        p = (Unk8006CB7C *)t->vals;
        t->flags = 0x31;
        p->parent = parent;
        p->parentId = parent->id;
        p->unk248 = arg1;
        i = 15;
        do {
            p->unk226[i] = 0;
        } while (i--);
        p->unk246 = 0;
        p->unk224 = 0;
        p->unk10 = 0x263;
        p->unk24C = 0;
        p->unk24E = 8;
        q = (Unk8006CB7CParent *)parent->vals;
        p->x = q->x;
        p->y = q->y;
        p->z = q->z;
    }
}

void func_8006CC48(struct Task *parent, s32 arg1) {
    struct Task *t;
    Unk8006CB7C *p;
    Unk8006CB7CParent *q;
    s16 i;

    t = func_80072768(parent, func_8006BDD0, 0x27C);
    if (t != NULL) {
        p = (Unk8006CB7C *)t->vals;
        t->flags = 0x31;
        p->parent = parent;
        p->parentId = parent->id;
        p->unk248 = arg1;
        i = 15;
        do {
            p->unk226[i] = 0;
        } while (i--);
        p->unk246 = 0;
        p->unk224 = 0;
        p->unk10 = 0x242;
        p->unk24C = 0x20;
        p->unk24E = 0x10;
        q = (Unk8006CB7CParent *)parent->vals;
        p->x = q->x;
        p->y = q->y;
        p->z = q->z;
    }
}

void func_8006C3E8(void);

void func_8006CD18(struct Task *parent, s32 arg1) {
    struct Task *t;
    Unk8006CB7C *p;
    Unk8006CB7CParent *q;
    s16 i;

    if (D_800B66DC != 4 && D_800B66DC != 10) {
        t = func_80072768(parent, func_8006C3E8, 0x27C);
        if (t != NULL) {
            p = (Unk8006CB7C *)t->vals;
            t->flags = 0x31;
            p->parent = parent;
            p->parentId = parent->id;
            p->unk248 = arg1;
            i = 15;
            do {
                p->unk226[i] = 0;
            } while (i--);
            p->unk246 = 0;
            p->unk224 = 0;
            p->unk250 = 0;
            p->unk10 = 0x28;
            q = (Unk8006CB7CParent *)parent->vals;
            p->x = q->x;
            p->y = q->y;
            p->z = q->z;
            p->unk18 = p->y;
            p->unk14 = p->x;
            p->unk1C = p->z;
        }
    }
}

void func_8006C3E8(void);

void func_8006CE0C(struct Task *parent, s32 arg1) {
    struct Task *t;
    Unk8006CB7C *p;
    Unk8006CB7CParent *q;
    s16 i;

    t = func_80072768(parent, func_8006C3E8, 0x27C);
    if (t != NULL) {
        p = (Unk8006CB7C *)t->vals;
        t->flags = 0x31;
        p->parent = parent;
        p->parentId = parent->id;
        p->unk248 = arg1;
        i = 15;
        do {
            p->unk226[i] = 0;
        } while (i--);
        p->unk246 = 0;
        p->unk224 = 0;
        p->unk250 = 0;
        p->unk10 = 0x5528;
        q = (Unk8006CB7CParent *)parent->vals;
        p->x = q->x;
        p->y = q->y;
        p->z = q->z;
        p->unk18 = p->y;
        p->unk14 = p->x;
        p->unk1C = p->z;
    }
}

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_8006CEE4);

typedef struct {
    s16 x0[20];
    s16 x1[20];
    s16 x2[20];
    s16 x3[20];
    s16 y0[20];
    s16 y1[20];
    s16 y2[20];
    s16 y3[20];
    u8 a0[20];
    u8 a1[20];
    u8 a2[20];
    u8 a3[20];
    u8 b0[20];
    u8 b1[20];
    u8 c0[20];
    u8 c1[20];
    s16 unk1E0[20];
    u8 pad208[2];
    s16 unk20A;
    s16 unk20C;
    s16 unk20E;
} Unk8006D474;

extern s16 D_800B61EC;
extern s16 D_800B5E6C;
extern s16 D_800B5E7C;
extern s32 func_80071B7C(s32 a, s32 b, s32 t);
void func_8006CEE4(void);
void func_8006723C(void);

void func_8006D474(void) {
    struct Task *t;
    Unk8006D474 *p;
    s16 i;
    s16 r;
    s16 k;
    s32 x;
    s32 y;

    if ((s16)func_80074910(4) != 0) {
        func_8006723C();
    }
    if (D_800B6614->unk1788 != 0) {
        t = func_80072768(D_801F80BC, func_8006CEE4, 0x210);
        D_800B61EC = 2;
        if (t != NULL) {
            t->flags = 0x11;
            p = (Unk8006D474 *)t->vals;
            i = 19;
            do {
                r = func_80074910(0x1000);
                x = func_80071B7C(0x3C, 0x12C, r);
                y = func_80074910(0x800) + 0x400;
                k = func_80071B7C(0x2F8, 0x80, r);
                p->x0[i] = x + (s16)(func_80074910(0x20) + 0x10);
                p->x1[i] = x + (s16)(func_80074910(0x20) + 0x10);
                p->x2[i] = x - (s16)(func_80074910(0x20) + 0x10);
                p->x3[i] = x - (s16)(func_80074910(0x20) + 0x10);
                p->y0[i] = y - func_80074910(k) - 0x20;
                p->y1[i] = y + func_80074910(k) + 0x20;
                p->y2[i] = y - func_80074910(k) - 0x40;
                p->y3[i] = y + func_80074910(k) + 0x40;
                p->a1[i] = p->a0[i] = D_800B5E6C > p->y0[i];
                p->a2[i] = p->a0[i];
                p->a3[i] = p->a0[i];
                p->c0[i] = func_80074910(5);
                p->c1[i] = func_80074910(5);
                p->b0[i] = 0;
                p->b1[i] = 0;
                p->unk1E0[i] = 0;
            } while (i--);
            p->unk20E = 0;
            p->unk20A = 0;
            p->unk20C = D_800B5E7C;
        }
    }
}

typedef struct {
    u32 uv0;
    u32 uv1;
    u16 uv2;
    u16 uv3;
} Unk8006D6A4_Tex;

extern s16 D_800B60EC;
extern s16 D_800B5E6C;
extern s16 D_800B5ECC;
extern s16 D_800B5E7C;
extern s16 D_80094174[];
extern Unk8006D6A4_Tex D_80192324;

void func_8006D6A4(void) {
    POLY_FT4 *p;
    SVECTOR unused;
    s32 c, s, cx, sy, x, y;
    s32 a;

    if ((u8 *)D_800B63AC - D_800B6334 > 0xD7D7U) {
        return;
    }
    if (D_800B60EC == 0 && (D_800B5E6C == 0xC00 || D_800B5E6C == 0x400)) {
        return;
    }
    if (D_800B60EC >= 4) {
        D_800B5ECC = 0x5A;
    }
    if (D_800B5E7C > 0) {
        D_800B5E6C += D_800B5ECC * D_800B56A2;
        if (D_800B5E6C > 0xC00) {
            D_800B5E7C = -1;
            D_800B5E6C = 0xC00;
            D_800B5ECC = 0x3C;
        }
    } else {
        D_800B5E6C -= D_800B5ECC * D_800B56A2;
        if (D_800B5E6C < 0x400) {
            D_800B5E7C = 1;
            D_800B5E6C = 0x400;
            D_800B5ECC = 0x3C;
        }
    }
    p = (POLY_FT4 *)D_800B5E0C;
    a = D_800B5E6C * 2;
    c = D_80094174[(D_800B5E6C + 0x400) & 0xFFF];
    s = *(s16 *)((u8 *)D_80094174 + a);
    *(u32 *)&p->u0 = D_80192324.uv0;
    cx = (c * 8) >> 12;
    x = ((s * 0xF0) >> 12) + 160;
    p->x0 = cx + x;
    y = ((c * 0xF0) >> 12) + 255;
    sy = (s * 8) >> 12;
    p->y0 = y - sy;
    p->x1 = x - cx;
    p->y1 = sy + y;
    p->x2 = cx + 160;
    p->y2 = 255 - sy;
    p->x3 = 160 - cx;
    p->y3 = sy + 255;
    *(u32 *)&p->u1 = D_80192324.uv1;
    *(u16 *)&p->u2 = D_80192324.uv2;
    *(u16 *)&p->u3 = D_80192324.uv3;
    D_800B5E0C = (Unk80030328_Prim *)(p + 1);
    AddPrim(D_800B62CC + 3, p);
    D_800B60EC = 0;
}

typedef struct {
    u8 pad0[8];
    SVECTOR pts[32];
    s16 unk108;
} Unk8006D988;

void func_8006D908(s16 i) {
    Unk8006D988 *v = (Unk8006D988 *)D_800B604C->vals;

    v->pts[i].vy = func_80074910(300);
    v->pts[i].vx = func_80074910(0x800) - 0x400;
    v->pts[i].vz = func_80074910(0x800) - 0x400;
    func_80027E5C(&v->pts[i]);
}

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
} Unk8006D988_Tile;

extern VECTOR D_80091BA8;
extern s32 D_800B5CFC;
void func_8006D908(s16 i);
extern void SetTile1(void *p);

void func_8006D988(void) {
    Unk8006D988 *v = (Unk8006D988 *)D_800B604C->vals;
    Unk8006D988_Tile *prim = D_800B63AC;
    Unk8006D988_Tile *t;
    s16 i = 0x1F;
    SVECTOR unused;

    SetRotMatrix(&D_801981D4);
    t = prim;
    func_80084978(&D_801FA428, &D_80091BA8);
    SetTransMatrix(&D_801FA428);
    do {
        RotTransPers(&v->pts[i], &prim->xy0, &D_800B5CFC, &D_800B642C);
        if (D_800B642C & ~0x1FFF) {
            func_8006D908(i);
        } else {
            SetTile1(prim);
            t->r0 = func_80074910(0x40);
            t->g0 = func_80074910(0x40);
            t->b0 = func_80074910(0x40);
            AddPrim(D_800B62CC + 0x3FE, t++);
            prim++;
        }
    } while (i--);
    D_800B63AC = prim;
    if (--v->unk108 < 0) {
        v->unk108 = 20;
        func_8006D908((s16)func_80074910(0x20));
    }
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 pad6[0x102];
    s16 unk108;
} Unk8006DAF4;

void func_8006D908(s16 i);
void func_8006D988(void);

void func_8006DAF4(void) {
    Unk8006DAF4 *d = (Unk8006DAF4 *)D_800B604C->vals;
    s16 i = 0x1F;

    d->unk0 = 0x1002;
    d->unk2 = 0xD90;
    d->unk4 = -0x2000;
    d->unk108 = 0;
    do {
        func_8006D908(i);
    } while (i--);
    D_800B604C->func = func_8006D988;
}

void func_8006DB6C(DVECTOR *p) {
    s16 dx = 0xA0 - p->vx;
    s16 dy = 0x78 - p->vy;

    SquareRoot0(dx * dx + dy * dy);
    if (p->vy < -0x100) {
        p->vy = -0x100;
    }
    if (p->vx < -0x80) {
        p->vx = -0x80;
    }
    if (p->vx > 0x280) {
        p->vx = 0x280;
    }
}

extern SVECTOR D_800939F4[];

void func_8006DC1C(void) {
    POLY_G4 *p;
    SVECTOR v[4];
    s16 i;

    p = D_800B63AC;
    D_800B6594.vy = D_800B6126;
    D_800B6594.vx = 0;
    D_800B6594.vz = 0;
    i = 3;
    PushMatrix();
    func_8002CA84(&D_800B6594, &D_801FA428);
    do {
        ApplyMatrix(&D_801FA428, &D_800939F4[i], &D_801CA274);
        v[i].vx = D_801CA274.vx;
        v[i].vy = D_801CA274.vy;
        v[i].vz = D_801CA274.vz;
    } while (i--);
    func_80084978(&D_801FA428, &D_80091BA8);
    SetRotMatrix(&D_801981D4);
    SetTransMatrix(&D_801FA428);
    RotTransPers4(&v[0], &v[1], &v[2], &v[3], (s32 *)&p->x0, (s32 *)&p->x1, (s32 *)&p->x3, (s32 *)&p->x2,
                  &D_800B5CFC, &D_800B642C);
    PopMatrix();
    func_8006DB6C((DVECTOR *)&p->x0);
    func_8006DB6C((DVECTOR *)&p->x1);
    func_8006DB6C((DVECTOR *)&p->x2);
    func_8006DB6C((DVECTOR *)&p->x3);
    p->r3 = 0;
    p->g3 = 0;
    p->b3 = 0;
    p->r2 = 0;
    p->g2 = 0;
    p->b2 = 0;
    p->r1 = 0x3E;
    p->g1 = 0;
    p->b1 = 0;
    p->r0 = 0x3E;
    p->g0 = 0;
    p->b0 = 0;
    SetPolyG4(p);
    AddPrim(D_800B62CC + 0x3FF, p++);
    D_800B63AC = p;
}

extern s32 D_800B5EDC;
extern s32 D_800B6274;

void func_8006DE04(s32 n) {
    D_800B6274 = 0x1000;
    D_800B5EDC += n;
}

extern s32 D_800B5CD0;

void func_8006DE2C(s32 delta) {
    delta += D_800B5CD0;
    if (delta < 0) {
        D_800B5CD0 = 0;
    } else {
        D_800B5CD0 = delta;
    }
}

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_8006DE64);

extern u16 D_8009730C;
extern char D_80086F34[];
extern char D_80091A84[];
extern char D_80091A90[];
extern char *func_80077D64(char *s);

void func_8006E128(void) {
    struct Task *t = D_800B604C;
    s16 y = 100;

    if (t->unk14++ > 0x32 || (D_8009730C & ((volatile s32 *)D_800B64FC)[0]) || D_800B5D0C == 5) {
        func_800728A4();
        return;
    }
    if (D_800B613C == 7) {
        return;
    }
    if (D_800B66DC == 5) {
        y = 140;
    }
    if (D_800B61A4->unk2 != 0) {
        func_800758C0(0xA0, y, D_80086F34, 0x800, 0x400, D_800B56D8, D_800B56E4);
    } else {
    
        if (D_800B5F4C >= 2) {
            func_80077D64(func_80077DC8(D_80091A90))[0] = D_800B5F4C + '0';
            func_800758C0(0xA0, y, func_80077DC8(D_80091A90), 0x800, 0x400, D_800B56D8, D_800B56E4);
        } else {
            func_800758C0(0xA0, y, func_80077DC8(D_80091A84), 0x800, 0x400, D_800B56D8, D_800B56E4);
        }
    }
}

void func_8006E128(void);

void func_8006E2C4(void) {
    D_800B5EFC[0] = 0;
    func_80072374(func_8006E128, 4);
}

extern s16 D_800936DC;
extern s16 D_800B6554;

void func_8006E2F4(void) {
    D_800B61A4->unk1A = D_800B61A4->unk1A == 0;
    if (D_800B61A4->unk1A) {
        D_800B66DC = -1;
        D_800B6504 = D_800936DC;
        func_800728A4();
        D_800B6554 = 3;
    }
}

void func_8003C214(void);

void func_8006E358(void) {
    if (D_800B61A4->unk18 == 0) {
        func_80072374(func_8003C214, 0);
    }
    D_800B61A4->unk18 = D_800B61A4->unk18 == 0;
}

extern Unk800B61A4 *D_800B61A4;

void func_8006E3B0(void) {
    D_800B61A4->unk14 = D_800B61A4->unk14 == 0;
}

extern volatile s16 D_800B5FFC;

void func_8006E3D0(void) {
    D_800B5FFC = 1;
}

void func_80071A98(void);

void func_8006E3E4(void) {
    if (D_800B61A4->unk16 == 0) {
        D_800B5EFC[0] = 0x20;
        D_800B5EFC[1] = 4;
        D_800B5EFC[2] = 5;
        func_80072374(func_80071A98, 0x20);
        D_800B5EFC[0] = -0x20;
        D_800B5EFC[1] = 6;
        D_800B5EFC[2] = 6;
        func_80072374(func_80071A98, 0x20);
    }
    D_800B61A4->unk16 = !D_800B61A4->unk16;
}

void func_8002CF80(void);

void func_8006E494(void) {
    func_80072374(func_8002CF80, 0x100);
}

void func_8006E4BC(void) {
    D_800B61A4->unkC = 1;
}

void func_8006E4D0(void) {
    D_800B61A4->unk12 = D_800B61A4->unk12 == 0;
}

void func_8006E4F0(void) {
    D_800B61A4->unk2 = D_800B61A4->unk2 == 0;
}

void func_8006E510(void) {
    D_800B61A4->unkA = D_800B61A4->unkA == 0;
}

void func_8006E530(void) {
    D_80091DE4[0].vx = func_80074910(0x2000) + 0x1000;
    D_80091DE4[0].vy = func_80074910(0x3000);
    D_80091DE4[0].vz = func_80074910(0x2000);
}

extern volatile s16 D_800B61AC;

void func_8006E57C(void) {
    D_800B61AC = 999;
}

extern s16 D_800B571A;

void func_8006E590(void) {
    D_800B571A = !D_800B571A;
}

void func_8006E5B0(void) {
    D_800B61A4->unkE = D_800B61A4->unkE == 0;
}

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_8006E5D0);

extern u8 D_800B5A0C;
extern u8 D_800BA1F8[];

void func_8006E6B4(u8 c) {
    D_800B5A0C = (D_800B5A0C + 1) % 16;
    D_800BA1F8[D_800B5A0C] = c;
}

typedef struct {
    u8 code[16];
    void (*func)(void);
} Unk80093A14;

extern Unk80093A14 D_80093A14[];
extern volatile s32 D_800B6284[];
extern u32 D_800B5FC4[];
extern u16 D_800972F4[];
extern u16 D_800972F6;
extern u16 D_800972F8;
extern u16 D_800972FA;
extern u16 D_800972FC;
extern u16 D_800972FE;
extern u16 D_80097300;
extern u16 D_80097302;
extern u16 D_80097306;

s32 func_8006E6F8(void) {
    s16 pad = D_800B6284[0];
    s16 hit = 0;
    s16 i, j, k;

    if (!(D_80097306 & *(volatile u32 *)D_800B5FC4)) {
        return 0;
    }
    if (pad & 0xF0) {
        if (pad & D_800972FC) {
            func_8006E6B4('A');
        } else if (pad & D_80097302) {
            func_8006E6B4('E');
        } else if (pad & D_800972FE) {
            func_8006E6B4('O');
        } else if (pad & D_80097300) {
            func_8006E6B4('X');
        }
        hit = -1;
    }
    if (pad & 0xF000) {
        if (pad & D_800972F4[0]) {
            func_8006E6B4('U');
        } else if (pad & D_800972F6) {
            func_8006E6B4('D');
        } else if (pad & D_800972F8) {
            func_8006E6B4('L');
        } else if (pad & D_800972FA) {
            func_8006E6B4('R');
        }
        hit = -1;
    }
    if (hit == 0) {
        return 0;
    }
    for (i = 0; ; i++) {
        k = D_800B5A0C;
        if (D_80093A14[i].code[0] == 0) {
            return 0;
        }
        for (j = 0; j < 16; j++) {
            if (D_80093A14[i].code[j] == 0) {
                D_80093A14[i].func();
                return -1;
            }
            if (D_80093A14[i].code[j] != D_800BA1F8[k]) {
                break;
            }
            k = (k - 1) % 16;
        }
    }
}

extern s16 D_800B6454;
extern s16 D_800B5E84;
extern s16 D_800B62A4;
void func_80072A40(s16 mask);
void func_800555EC(void);
void func_80068C70(void);
void func_8004E1E4(void);
void func_80050DFC(void);
void func_800221C8(void);
void func_8001F86C(void);

void func_8006E984(void) {
    D_800B6454 = 0;
    D_800B5E84 = 0;
    D_800B62A4 = 0;
    func_80072A40(0x20);
    func_800555EC();
    func_80068C70();
    func_8004E1E4();
    func_80050DFC();
    func_800221C8();
    func_8001F86C();
}

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_8006E9EC);

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad1;
} POLY_FT3;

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

extern s16 D_800B5DD4;
void func_8006EC34(s16);
extern void func_800728A4(void);

void func_8006ED28(void) {
    Unk8006ED28 *obj = (Unk8006ED28 *)D_800B604C->vals;

    D_800B5DD4 = 0;
    func_8006EC34(obj->unkF8);
    obj->unkF8 -= 8;
    if (obj->unkF8 < 0) {
        func_800728A4();
    }
}

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_8006ED8C);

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

struct Task *func_80072374(void (*fn)(), s16 size);
s32 func_80074910(s32);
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

extern s16 D_800B571A;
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

extern u8 D_801985C4[];

void func_8006FBB0(void) {
    u8 *src = D_800B6614->maps[D_800B6614->unk1780];
    u8 *dst = D_801985C4;
    s16 i = 0x2EF;

    do {
        dst[i] = src[i];
    } while (i-- != 0);
}

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_8006FC14);

extern u8 D_801985C4[];

void func_8006FCD0(void) {
    u8 *src = D_801985C4;
    u8 *dst = (u8 *)D_800B6614 + D_800B6614->unk1780 * 0x2F0;
    s16 i;

    i = 0x2EF;
    do {
        dst[i] = src[i];
    } while (i--);
    D_800B61A4 = (Unk800B61A4 *)((u8 *)D_800B6614 + D_800B6614->unk1780 * 0x2F0 + 0x2D0);
}

u8 func_8006FD6C(u8 *data, s32 len) {
    s32 sum = 5;

    while (len != 0) {
        sum = sum + *data++ + 1;
        len--;
    }
    return sum;
}

u8 func_8006FD6C(u8 *data, s32 len);

s32 func_8006FD94(u8 *data, s32 len, u8 *out) {
    s32 n = 0;

    while (len > 0x400) {
        out[n++] = func_8006FD6C(data, 0x400);
        len -= 0x400;
        data += 0x400;
    }
    if (len != 0) {
        out[n++] = func_8006FD6C(data, len);
    }
    return n;
}

extern long D_800B5C7C;
extern long D_800B5C84;
extern long D_800B5C8C;
extern long D_800B5C94;
extern long EnableEvent(long event);
extern long OpenEvent(unsigned long desc, long spec, long mode, long (*func)());
extern void StartCARD(void);
extern void StopPAD(void);
extern void _bu_init(void);
extern void _card_auto(long val);
extern void func_8007F2B4(void);
extern void func_8007F53C(void);

void func_8006FE34(void) {
    StopPAD();
    StartCARD();
    _bu_init();
    func_8007F2B4();
    D_800B5C7C = OpenEvent(0xF4000001, 0x0004, 0x2000, NULL);
    D_800B5C84 = OpenEvent(0xF4000001, 0x8000, 0x2000, NULL);
    D_800B5C8C = OpenEvent(0xF4000001, 0x0100, 0x2000, NULL);
    D_800B5C94 = OpenEvent(0xF4000001, 0x2000, 0x2000, NULL);
    func_8007F53C();
    EnableEvent(D_800B5C7C);
    EnableEvent(D_800B5C84);
    EnableEvent(D_800B5C8C);
    EnableEvent(D_800B5C94);
    _card_auto(0);
}

extern long TestEvent(long event);
extern int VSync(int mode);
extern long _card_info(long chan);

long func_8006FF3C(s16 chan) {
    s32 i = 0;

    if (_card_info(chan) != 0) {
        for (; i < 120; i++) {
            if (TestEvent(D_800B5C7C) == 1) {
                return -1;
            }
            if (TestEvent(D_800B5C84) == 1) {
                return 0;
            }
            if (TestEvent(D_800B5C8C) == 1) {
                return 0;
            }
            if (TestEvent(D_800B5C94) == 1) {
                return -1;
            }
            VSync(0);
        }
    }
    return 0;
}

extern long CloseEvent(long event);
extern long StartPAD(void);
extern long StopCARD(void);

void func_8006FFF4(void) {
    StopCARD();
    CloseEvent(D_800B5C7C);
    CloseEvent(D_800B5C84);
    CloseEvent(D_800B5C8C);
    CloseEvent(D_800B5C94);
    StartPAD();
}

extern char D_80086F44[];
extern char D_800B6A44[];
int delete(char *name);
int sprintf(char *buf, const char *fmt, ...);

void func_8007005C(s32 arg0, s32 arg1) {
    sprintf(D_800B6A44, D_80086F44, arg1, arg0);
    delete(D_800B6A44);
}

typedef struct {
    char d[64];
} McTitle;

typedef struct {
    char d[32];
} McClut;

typedef struct {
    char d[128];
} McIcon;

typedef struct {
    u8 id0;
    u8 id1;
    u8 type;
    u8 blocks;
    McTitle title;
    u8 pad44[0x1C];
    McClut clut;
    McIcon icon[3];
} McHeader;

typedef struct {
    s32 size;
    u8 sum[0xFC];
} McData;

extern McHeader D_800B6724;
extern McData D_800B6924;
extern McTitle D_80093CF4;
extern McClut D_80093CD4;
extern McIcon D_80093B54;
extern McIcon D_80093BD4;
extern McIcon D_80093C54;
extern s32 open(char *name, s32 mode);
extern s32 close(s32 fd);
extern s32 write(s32 fd, void *buf, s32 n);
s32 func_8006FD94(u8 *data, s32 len, u8 *out);

s32 func_800700A4(s32 arg0, u8 *data, s32 size, s32 arg3) {
    s32 n;
    s32 fd;

    D_800B6724.id0 = 'S';
    D_800B6724.id1 = 'C';
    if (D_800B6614->unk178A != 0) {
        D_800B6724.type = 0x13;
    } else {
        D_800B6724.type = 0x11;
    }
    D_800B6724.title = D_80093CF4;
    D_800B6724.clut = D_80093CD4;
    D_800B6724.icon[0] = D_80093B54;
    D_800B6724.icon[1] = D_80093BD4;
    D_800B6724.icon[2] = D_80093C54;
    n = size + 0x300;
    n = n / 0x2000 * 0x2000 + ((n & 0x1FFF) ? 0x2000 : 0);
    D_800B6724.blocks = n / 0x2000 + ((n & 0x1FFF) != 0);
    D_800B6924.size = size;
    func_8006FD94(data, size, D_800B6924.sum);
    sprintf(D_800B6A44, D_80086F44, arg3, arg0);
    fd = open(D_800B6A44, 2);
    if (fd >= 0) {
        close(fd);
        return 0;
    }
    fd = open(D_800B6A44, (D_800B6724.blocks << 16) | 0x200);
    if (fd == -1) {
        return 0;
    }
    close(fd);
    fd = open(D_800B6A44, 2);
    if (fd == -1) {
        return 0;
    }
    if (write(fd, &D_800B6724, 0x200) == 0x200 && write(fd, &D_800B6924, 0x100) == 0x100 && write(fd, data, size) == size) {
        close(fd);
        return -1;
    }
    close(fd);
    delete(D_800B6A44);
    return 0;
}

extern s16 D_800B616C;
extern s16 D_800B63E4;
extern void func_800706F0(s32, s16);

void func_800705B0(s32 arg0) {
    D_800B616C = -1;
    func_800706F0(arg0, D_800B63E4);
}

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_800705E4);

extern char *func_800705E4(s16 arg0);
extern s32 read(s32 fd, void *buf, s32 n);

s32 func_80070608(s16 slot) {
    char *name;
    s32 fd;

    if (slot == 0) {
        name = func_800705E4(0);
    } else {
        name = func_800705E4(1);
    }
    fd = open(name, 1);
    if (fd == -1) {
        close(fd);
        return 0;
    }
    if (read(fd, &D_800B6724, 0x200) != 0x200) {
        close(fd);
        return 0;
    }
    close(fd);
    return -1;
}

typedef struct {
    u8 pad0[0x1C];
    s32 unk1C;
} Unk80055074;

extern u8 D_80093E44[];
extern void func_8001F39C(void);
extern void func_8005D154(void);
extern void func_800517F0();
extern void func_8006FCD0(void);

void func_800706A8(Unk80055074 *obj) {
    func_8006FCD0();
    obj->unk1C = (s32)D_80093E44;
    func_800517F0(obj);
    func_8001F39C();
    func_8005D154();
}

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_800706F0);

s32 func_800708F0(Unk800517F0 *obj, s32 arg1);

void func_800708C8(Unk800517F0 *obj, s16 arg1) {
    D_800B63E4 = arg1;
    func_800708F0(obj, 0);
}

extern u8 D_80093F54[];
extern u8 D_80093D34[];
extern u8 D_80093FDC[];
extern long format(char *fs);

s32 func_800708F0(Unk800517F0 *obj, s32 arg1) {
    char unused[128];
    s16 a;
    s16 b;

    func_8001F444();
    func_8006FE34();
    a = func_8006FF3C(0);
    b = func_8006FF3C(0x10);
    if (D_800B63E4 == 1) {
        b = 0;
    } else if (D_800B63E4 == 2) {
        a = 0;
    }
    if (a == 0 && b == 0) {
        func_8006FFF4();
        obj->menu = D_80093F54;
        func_800517F0(obj);
        func_8001F39C();
        return 0;
    }
    if (a != 0 && b != 0) {
        func_8006FFF4();
        obj->menu = D_80093D34;
        func_800517F0(obj);
        func_8001F39C();
        return 0;
    }
    if (a != 0) {
        format("bu00:");
    } else {
        format("bu10:");
    }
    obj->menu = D_80093FDC;
    func_800517F0(obj);
    func_8001F39C();
    func_8006FFF4();
    return -1;
}

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5A30);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5A38);

Entry18 *D_800B5A40 = (Entry18 *)0x80010000;

extern long D_800B5C9C;
extern long D_800B5CA4;
extern long D_800B5CAC;
extern long D_800B5CB4;
extern long _card_read(long chan, long block, unsigned char *buf);

long func_80070A14(s16 chan) {
    unsigned char buf[128];
    s32 i = 180;

    func_8007F2B4();
    D_800B5C9C = OpenEvent(0xF0000011, 0x0004, 0x2000, NULL);
    D_800B5CA4 = OpenEvent(0xF0000011, 0x8000, 0x2000, NULL);
    D_800B5CAC = OpenEvent(0xF0000011, 0x0100, 0x2000, NULL);
    D_800B5CB4 = OpenEvent(0xF0000011, 0x2000, 0x2000, NULL);
    func_8007F53C();
    EnableEvent(D_800B5C9C);
    EnableEvent(D_800B5CA4);
    EnableEvent(D_800B5CAC);
    EnableEvent(D_800B5CB4);
    buf[0] = 0;
    _card_read(chan, 0, buf);
    while (i--) {
        VSync(0);
    }
    if (_card_info(chan) != 0) {
        for (; i < 600; i++) {
            if (TestEvent(D_800B5C9C) == 1) {
                break;
            }
            if (TestEvent(D_800B5CA4) == 1) {
                break;
            }
            if (TestEvent(D_800B5CAC) == 1) {
                break;
            }
            if (TestEvent(D_800B5CB4) == 1) {
                break;
            }
            VSync(0);
        }
    }
    CloseEvent(D_800B5C9C);
    CloseEvent(D_800B5CA4);
    CloseEvent(D_800B5CAC);
    CloseEvent(D_800B5CB4);
    if (buf[0] != 'M' || buf[1] != 'C') {
        return 0;
    }
    return -1;
}

extern s32 DrawSync(s32 mode);
extern void StoreImage(RECT *rect, u32 *p);
extern RECT D_800B5A30;
extern RECT D_800B5A38;
extern s32 *D_800B632C;
extern s32 D_800B5CF4;
extern s32 D_800B5E24;
extern s32 func_80077128(s32 *buf, u32 size);

s32 func_80070C34(void) {
    RECT rect = D_800B5A30;
    RECT unused = D_800B5A38;
    s32 ret;

    DrawSync(0);
    StoreImage(&rect, (u32 *)D_800B632C);
    DrawSync(0);
    D_800B5E24 = func_80077128(D_800B632C, 0x28000);
    if (D_800B5E24 == D_800B5CF4) {
        D_800B632C = 0;
        ret = -1;
    } else {
        D_800B632C = 0;
        ret = 0;
    }
    return ret;
}

void func_80070D00(void) {
    SpuCommonAttr attr;

    attr.cd.volume.left = 0x3FFF;
    attr.cd.volume.right = 0x3FFF;
    attr.mask = 0xC0;
    SpuSetCommonAttr(&attr);
}

extern s16 D_800B5E64;
extern s16 D_800B5E5C;
void func_80026710(s32);
void func_8001F444(void);
void func_80073158(void);
void func_80072E40(void);
void func_80070D00(void);

void func_80070D34(void) {
    func_80026710(10);
    DrawSync(0);
    func_8001F444();
    func_80072A40(1);
    func_80073158();
    func_80068C70();
    func_800279E4(0x140);
    D_800B5E5C = D_800B636C >> 1;
    D_800B5E64 = D_800B645C >> 1;
    func_80072E40();
    func_80070D00();
}

void func_80052DB4(void);
struct Task *func_80072374(void (*fn)(), s16 size);

void func_80070DC4(void) {
    D_800B5FB4 = 0;
    D_800B5D0C = 2;
    D_800B604C->unk14 = 0;
    func_80077878(5, D_800BA780);
    func_80072374(func_80052DB4, 0x48);
}

void func_80070D34(void);
void func_80077878(s16 id, u32 *buf);

void func_80070E1C(void) {
    func_80070D34();
    D_800B5FB4 = 0;
    D_800B5D0C = 2;
    D_800B604C->unk14 = 0;
    func_80077878(6, D_800BA780);
}

void func_80070E6C(void) {
    func_80070D34();
    D_800B5FB4 = 0;
    D_800B5D0C = 2;
    D_800B604C->unk14 = 0;
    func_80077878(7, D_800BA780);
}

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_80070EBC);

extern char D_80091B5C[];
extern u16 D_8009730E;
extern u16 D_80097300;
s32 func_80070C34(void);
void func_80053AB0(void);
void func_8003A130(void);

void func_800711C0(void) {
    func_800279E4(0x140);
    func_800266C8();
    func_800758C0(0xA0, 0x78, func_80077DC8(D_80091B5C), 0x800, 0x400, D_800B56D8, D_800B56E4);
    func_80051500();
    if ((D_8009730E & ((volatile s32 *)D_800B64FC)[0]) || (D_80097300 & ((volatile s32 *)D_800B64FC)[0])) {
        D_800B5F54 = 1;
    }
    if (D_800B658C == 0) {
        if (D_800B632C != NULL && (s16)func_80070C34() == 0) {
            D_800B66DC = -1;
        }
        func_80053AB0();
        func_80072A40(0x14);
        func_80026710(0xA);
        D_800B6694 = 0;
        func_8003A130();
        D_800B5FB4 = 2;
        D_800B6554 = 1;
        func_80026158();
    }
}

extern char D_80091B38[];
extern u8 D_800B56E4[];

void func_80071308(void) {
    func_800279E4(320);
    func_800266C8();
    func_800758C0(160, 120, D_80091B38, 0x800, 0x400, D_800B56D8, D_800B56E4);
    if (D_800B658C == 0) {
        if (D_800B632C != NULL && !(s16)func_80070C34()) {
            D_800B66DC = -1;
        }
        func_80053AB0();
        func_80072A40(20);
        func_80026710(10);
        D_800B6694 = 0;
        func_8003A130();
        D_800B5FB4 = 2;
        D_800B6554 = 4;
        func_80026158();
    }
}

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_800713F4);

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
} Unk80071A98;

void func_800713F4(void);

void func_80071A98(void) {
    Unk80071A98 *p = (Unk80071A98 *)D_800B604C->vals;

    p->unk10 = 1;
    p->unkC = func_80074910(0x1000);
    p->unkE = func_80074910(20) - 10;
    p->unkA = func_80074910(40);
    p->unk18 = func_80074910(0x1000) - 0x800;
    p->unk16 = 0;
    p->unk1A = 0;
    p->unk1E = func_80074910(0x100) - 0x80;
    p->unk12 = D_800B604C->unk18;
    p->unk2 = 0;
    p->unk4 = func_80074910(0x20);
    p->unk6 = 0;
    p->unk8 = 0;
    D_800B604C->func = func_800713F4;
}

extern Entry18 *D_800B5A40;

s32 func_80071B54(s32 i) {
    return D_800B5A40[(s16)i].unk4;
}

s32 func_80071B7C(s32 a, s32 b, s32 t) {
    return (a * (0x1000 - t) + t * b) >> 12;
}

typedef struct {
    s32 offset;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} PackEntry;
typedef struct {
    s32 count;
    PackEntry entries[1];
} Pack;

void *func_80071BB0(void *data, s16 i) {
    Pack *pack = data;
    return (u8 *)pack + pack->entries[i].offset;
}

u32 func_80071BC8(void *data, s16 i) {
    return ((Pack *)data)->entries[i].unk4;
}

s32 func_80071BE0(void *data, s16 i) {
    return ((Pack *)data)->entries[i].unk8;
}

s32 func_80071BF8(void *data, s16 i) {
    return ((Pack *)data)->entries[i].unkC;
}

int CdGetToc(u8 (*loc)[4]);
extern s16 D_800B64AC;
extern u8 D_801DAA90[][4];

s32 func_80071C10(void) {
    u8 param[16];

    param[0] = 5;
    CdControlB(0xE, param, 0);
    D_800B64AC = CdGetToc(D_801DAA90);
    return -1;
}

extern volatile s16 D_800B5DA4;

void func_80071C58(void) {
    D_800B5DA4 = 20;
}

extern char D_80086FA0[];
void PadStop(void);
void *ResetCallback(void);
int ResetGraph(int mode);
void func_80072E08(void);
void func_8007B120(void);
int printf(const char *fmt, ...);

void func_80071C6C(void) {
    printf(D_80086FA0);
    ResetGraph(3);
    PadStop();
    StopPAD();
    ResetCallback();
    func_8007B120();
    func_80072E08();
    func_80078304(1);
}

extern s16 D_800B5D64;
extern volatile s16 D_800B65F4;
extern u32 D_800B639C;
extern s16 D_800B5DCC;
extern volatile s16 D_800B6524;
extern volatile s16 D_800B5FBC;
extern void *D_800B6174;
extern Entry18 *D_800B6584;
extern int CdControl(unsigned char com, unsigned char *param, unsigned char *result);
void func_80071C6C(void);
extern char D_80086FC4[];
extern char D_80086FD8[];
extern char D_80086FEC[];
extern void (*D_800B657C)(void);
extern void func_80077E44(void);
void func_80072E08(void);
void func_80071C58(void);

void func_80071CCC(void) {
    u8 unused[8];
    u8 result[8];
    s16 status;

    if (D_800B6524 != 0) {
        status = CdSync(1, result);
        printf(D_80086FC4, result[0]);
        printf(D_80086FD8, status);
        if (status == 5) {
            D_800B639C = 601;
        } else if (status == 2) {
            ResetCallback();
            CdReadCallback(func_80071C58);
            CdRead(((u32)D_800B5A40[D_800B5FBC].unk4 + 0x7FF) >> 11, D_800B6174, 0x80);
            D_800B6524 = 0;
        }
    }
    if (D_800B5DA4 != 0) {
        D_800B5DA4--;
        if (D_800B5DA4 == 0) {
            func_80072E08();
            D_800B5DCC = 0;
            D_800B604C->func = D_800B657C;
            return;
        }
    }
    if (++D_800B639C >= 601) {
        printf(D_80086FEC);
        D_800B65F4++;
        if (D_800B65F4 >= 4) {
            func_80071C6C();
        }
        D_800B639C = 0;
        D_800B5DA4 = 0;
        ResetCallback();
        CdReadCallback(0);
        if (D_800B5D64 != 0) {
            D_800B6524 = 100;
            D_800B5D64 = 0;
        } else {
            D_800B6524 = 30;
        }
        D_800B6584 = &D_800B5A40[D_800B5FBC];
        func_80077E44();
        CdControl(0x15, (unsigned char *)D_800B6584, 0);
    }
}

void func_80071F48(buf, track)
void *buf;
s16 track;
{
    D_800B6164 = -1;
    D_800B65F4 = 0;
    D_800B639C = 0;
    D_800B5DA4 = 0;
    D_800B5DCC = -1;
    ResetCallback();
    if (D_800B5D64 != 0) {
        D_800B6524 = 100;
        D_800B5D64 = 0;
    } else {
        D_800B6524 = 30;
    }
    D_800B5FBC = track;
    D_800B6174 = buf;
    if (D_800B5A40[track].unk4 == 0) {
        func_80071C6C();
    }
    D_800B6584 = &D_800B5A40[track];
    CdControl(0x15, (unsigned char *)&D_800B5A40[track], 0);
}

extern struct {
    s16 count[3];
    s16 size[3];
    s16 total;
    s16 unkE;
    s32 left;
} D_801DA42C;
extern u8 D_801CA2C8[];
extern u8 *D_801F7AAC[];
extern u8 *D_801F7CAC[];
extern u8 *D_801F7EAC[];
extern u8 D_801F792C[];
extern u8 D_801F79AC[];
extern u8 D_801F7A2C[];
extern struct {
    s16 free[3];
    s16 pad6;
    u8 used[3][0x80];
    u8 *ptr[3][0x80];
} D_801F7924;
extern struct Task D_800B6D18[];
extern struct Task *D_800B623C;
extern struct Task *D_801F80AC[];
extern s32 D_800B5D9C;
extern s32 D_800B84F4;

void func_80072040(void) {
    s32 left;
    u8 *p;
    s16 i;

    D_801DA42C.count[0] = 0x20;
    D_801DA42C.count[1] = 0x20;
    D_801DA42C.count[2] = 0x10;
    D_801DA42C.size[0] = 0x400;
    D_801DA42C.size[1] = 0x200;
    D_801DA42C.size[2] = 0x100;
    D_801DA42C.unkE = 0x20;
    left = 0x10000;
    p = D_801CA2C8;
    for (i = 0; i < D_801DA42C.count[0]; i++) {
        if (left - D_801DA42C.size[0] < 0) {
            D_801DA42C.count[0] = i;
            break;
        }
        D_801F7AAC[i] = p;
        D_801F792C[i] = 0;
        p += D_801DA42C.size[0];
        left -= D_801DA42C.size[0];
    }
    if (left > 0) {
        for (i = 0; i < D_801DA42C.count[1]; i++) {
            if (left - D_801DA42C.size[1] < 0) {
                D_801DA42C.count[1] = i;
                break;
            }
            D_801F7CAC[i] = p;
            D_801F79AC[i] = 0;
            p += D_801DA42C.size[1];
            left -= D_801DA42C.size[1];
        }
    } else {
        D_801DA42C.count[1] = 0;
    }
    if (left > 0) {
        for (i = 0; ; i++) {
            if (left - D_801DA42C.size[2] < 0) {
                D_801DA42C.count[2] = i;
                break;
            }
            D_801F7EAC[i] = p;
            D_801F7A2C[i] = 0;
            p += D_801DA42C.size[2];
            left -= D_801DA42C.size[2];
        }
        D_801DA42C.count[2] = i;
    } else {
        D_801DA42C.count[2] = 0;
    }
    D_801DA42C.left = left;
    D_800B5D9C = 0;
    D_800B604C = D_800B6D18;
    D_800B6D18[0].unk2E = 0;
    D_800B6D18[0].unk2F = 0;
    D_801F792C[0] = 0xFF;
    D_800B623C = &D_800B6D18[1];
    D_800B6D18[0].next = D_800B6D18;
    D_800B6D18[0].prev = D_800B6D18;
    D_801DA42C.total = D_801DA42C.count[0] + D_801DA42C.count[1] + D_801DA42C.count[2];
    D_801F7924.free[0] = D_801DA42C.count[0];
    D_801F7924.free[1] = D_801DA42C.count[1];
    D_801F7924.free[2] = D_801DA42C.count[2];
    D_800B6D18[0].vals = (Unk800A317CVals *)D_801F7AAC[0];
    D_801F7924.free[0] = D_801DA42C.count[0] - 1;
    for (i = 1; i < 0x80; i++) {
        D_800B6D18[i].next = &D_800B6D18[i + 1];
        D_801F80AC[i] = NULL;
    }
    D_800B84F4 = 0;
}

extern struct Task *D_800B623C;
extern struct Task D_801F8874;
extern void (*D_800B6054)();
extern s32 D_800B5D9C;
extern s16 D_800B5EFC[3];
extern s16 func_8007374C(s16 size, struct Task *t);

struct Task *func_80072374(void (*fn)(), s16 size) {
    struct Task *t;

    if (D_800B623C == NULL) {
        return NULL;
    }
    D_800B6054 = fn;
    D_801F8874.flags = 1;
    if (func_8007374C(size, &D_801F8874) == 0) {
        return NULL;
    }
    t = D_800B623C;
    t->vals = D_801F8874.vals;
    D_800B623C = t->next;
    t->unk2E = D_801F8874.unk2E;
    t->unk2F = D_801F8874.unk2F;
    t->func = fn;
    t->saved = fn;
    D_800B604C->next->prev = t;
    t->next = D_800B604C->next;
    D_800B604C->next = t;
    t->prev = D_800B604C;
    t->unk14 = D_800B5EFC[0];
    t->unk16 = D_800B5EFC[1];
    t->unk18 = D_800B5EFC[2];
    t->id = D_800B5D9C++;
    t->unk28 = 0xFF;
    t->unk29 = 0xFF;
    t->unk2A = 0xFF;
    t->flags = 1;
    t->cleanup = NULL;
    t->unk2C = 0;
    t->unk28 = 200;
    t->unk29 = 200;
    t->unk2A = 200;
    return t;
}

extern void *D_800B65EC;

Unk8003BA6C_Task *func_800724C4(void (*fn)(), s16 flags, s16 size) {
    struct Task *t;
    s16 f;

    if (D_800B623C == NULL) {
        return NULL;
    }
    D_800B6054 = fn;
    GET_RA(D_800B65EC); // caller address store, see GET_RA in common.h
    D_801F8874.flags = f = flags | 1;
    if (func_8007374C(size, &D_801F8874) == 0) {
        return NULL;
    }
    t = D_800B623C;
    t->vals = D_801F8874.vals;
    D_800B623C = t->next;
    t->unk2E = D_801F8874.unk2E;
    t->unk2F = D_801F8874.unk2F;
    t->flags = f;
    t->func = fn;
    t->saved = fn;
    D_800B604C->next->prev = t;
    t->next = D_800B604C->next;
    D_800B604C->next = t;
    t->prev = D_800B604C;
    t->unk14 = D_800B5EFC[0];
    t->unk16 = D_800B5EFC[1];
    t->unk18 = D_800B5EFC[2];
    t->id = D_800B5D9C++;
    t->unk28 = 0xFF;
    t->unk29 = 0xFF;
    t->unk2A = 0xFF;
    t->cleanup = NULL;
    t->unk2C = 0;
    t->unk28 = 200;
    t->unk29 = 200;
    t->unk2A = 200;
    return (Unk8003BA6C_Task *)t;
}

extern struct Task *D_801F80AC[];

struct Task *func_80072624(void (*fn)(), s16 size) {
    struct Task *anchor = D_801F80AC[0];
    struct Task *t;

    if (D_800B623C == NULL) {
        return NULL;
    }
    D_800B6054 = fn;
    D_801F8874.flags = 1;
    if (func_8007374C(size, &D_801F8874) == 0) {
        return NULL;
    }
    t = D_800B623C;
    t->vals = D_801F8874.vals;
    D_800B623C = t->next;
    t->unk2E = D_801F8874.unk2E;
    t->unk2F = D_801F8874.unk2F;
    t->flags = 1;
    t->func = fn;
    t->saved = fn;
    anchor->next->prev = t;
    t->next = anchor->next;
    anchor->next = t;
    t->prev = anchor;
    t->unk14 = D_800B5EFC[0];
    t->unk16 = D_800B5EFC[1];
    t->unk18 = D_800B5EFC[2];
    t->id = D_800B5D9C++;
    t->cleanup = NULL;
    t->unk2C = 0;
    t->unk28 = 200;
    t->unk29 = 200;
    t->unk2A = 200;
    return t;
}

struct Task *func_80072768(struct Task *parent, void (*fn)(), s16 size) {
    struct Task *t;

    if (D_800B623C == NULL) {
        return NULL;
    }
    D_800B6054 = fn;
    D_801F8874.flags = 1;
    if (func_8007374C(size, &D_801F8874) == 0) {
        return NULL;
    }
    t = D_800B623C;
    t->vals = D_801F8874.vals;
    D_800B623C = t->next;
    t->unk2E = D_801F8874.unk2E;
    t->unk2F = D_801F8874.unk2F;
    t->func = fn;
    t->saved = fn;
    parent->next->prev = t;
    t->next = parent->next;
    parent->next = t;
    t->prev = parent;
    t->unk14 = D_800B5EFC[0];
    t->unk16 = D_800B5EFC[1];
    t->unk18 = D_800B5EFC[2];
    t->id = D_800B5D9C++;
    t->flags = 1;
    t->unk2C = 0;
    t->cleanup = NULL;
    t->unk28 = 200;
    t->unk29 = 200;
    t->unk2A = 200;
    return t;
}

void func_800728A4(void) {
    struct Task *t;
    struct Task *next;
    s16 i;

    switch (D_800B604C->unk2E) {
    case -1:
        break;
    case 0:
    case 1:
        D_801F792C[D_800B604C->unk2F] = 0;
        D_801F7924.free[0]++;
        break;
    case 2:
        D_801F79AC[D_800B604C->unk2F] = 0;
        D_801F7924.free[1]++;
        break;
    case 3:
        D_801F7A2C[D_800B604C->unk2F] = 0;
        D_801F7924.free[2]++;
        break;
    }
    D_800B604C->unk2E = 0xFF;
    D_800B604C->unk2F = 0xFF;
    D_800B604C->vals = NULL;
    D_800B604C->id = -1;
    i = 0x7F;
    do {
        if (D_801F80AC[i] == D_800B604C) {
            D_801F80AC[i] = NULL;
            break;
        }
    } while (i--);
    t = D_800B604C;
    t->prev->next = t->next;
    t->next->prev = t->prev;
    next = D_800B623C;
    D_800B623C = t;
    t->next = next;
    D_800B604C = t->prev;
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

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009386C);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80093894);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800938BC);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800938C4);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009390C);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80093918);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80093950);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80093960);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80093970);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80093990);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800939F4);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80093A14);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80093A24);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80093B54);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80093BD4);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80093C54);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80093CD4);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80093CF4);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80093D34);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80093DBC);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80093E44);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80093ECC);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80093F54);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80093FDC);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80094064);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800940EC);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80094174);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80096174);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800971D4);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800972D4);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800972F4);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800972F8);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800972FC);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80097300);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80097304);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80097308);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009730C);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80097314);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009731C);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009AFF4);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009B5BC);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009DC7C);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009DD9C);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009DE74);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009DE78);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009DE7C);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009DE80);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009DE9C);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009E020);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009E024);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009E028);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009E02C);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009E030);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009E034);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009E038);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009E03C);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009E040);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009E044);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009E048);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009E04C);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009E050);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009E054);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009E058);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009E05C);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009E060);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009E064);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009E074);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009E078);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009E07C);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009E080);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009E084);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009E088);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009E08C);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009E090);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009E098);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009E09C);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009E0A0);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009E0A4);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009E0A8);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009E0D8);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009E0DC);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009E0E0);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009E4E0);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009E4E4);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009E4E8);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009E4EC);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009E4F0);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009E540);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009E7E8);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009E7EC);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009E7F0);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009E7F4);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009E7F8);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009E7FC);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009E800);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009E804);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009E808);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009E80C);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009E810);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009E814);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009E818);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009E898);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009E89C);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009E8A4);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009E8A8);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009E8AC);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009E8B0);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009E8B4);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009E8B8);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009E8BC);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009E93C);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009E95C);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009E9DC);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009EA5C);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009EADC);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009EB40);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009EB5C);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009EB60);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009EB64);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009EB68);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009EB6C);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009EB70);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009EB74);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009EB78);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009EB90);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009EB94);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009EB98);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009EB9C);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009EBA0);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009EBB4);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009EBBC);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009EBC0);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009EBC4);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009EBC8);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009EBCC);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009EBD0);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009EBD4);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009EBE4);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009EBFC);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009EC74);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009EC78);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009EC7C);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009EC8C);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009EC90);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009EC94);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009ECC0);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009ECC4);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009ECCC);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009FCF8);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009FD18);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009FD1C);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009FD20);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009FD24);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009FD28);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009FD2C);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009FD30);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009FD50);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009FD54);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009FD74);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009FD78);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009FD7C);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009FD80);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009FD84);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009FD88);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009FD8C);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009FDCC);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009FDD0);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009FDD4);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009FDD8);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009FDDC);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009FDE0);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009FDE4);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009FE40);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009FE44);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009FE48);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009FE4C);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009FE50);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009FE54);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009FE68);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009FE7C);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009FE84);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009FE88);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009FE8C);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009FE90);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009FEA4);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009FEA8);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009FEAC);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009FEB0);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009FEB4);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009FEB8);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009FEBC);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009FEC0);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009FEC4);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009FEC8);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009FECC);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009FED0);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009FED8);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009FEDC);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009FEE0);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009FEE4);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009FEE8);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009FEEC);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009FEF0);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009FEF4);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009FF00);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009FF04);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800A0184);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800A0204);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800A0214);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800A0394);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800A4394);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800A4398);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800A43D8);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800A4418);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800A441C);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800A449C);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800A44A0);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800A44A4);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800A44A8);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800A44AC);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800A44B0);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800A44CC);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800A44D0);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800A44D4);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800A4CD8);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800B4CD8);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800B54D8);

extern void *D_800B65EC;

void func_80072A40(s16 mask) {
    struct Task *cur = D_800B604C;

    GET_RA(D_800B65EC); // caller address store, see GET_RA in common.h
    for (D_800B604C = cur->next; D_800B604C != cur; D_800B604C = D_800B604C->next) {
        if (mask & D_800B604C->flags) {
            if (D_800B604C->cleanup != NULL) {
                D_800B604C->cleanup();
            }
            func_800728A4();
        }
    }
}

extern s16 D_801DA432[3];
extern void func_80072C70(struct Task *task);

s16 func_80072AF4(s16 size) {
    struct Task *cur = D_800B604C;
    struct Task *t;

    if (D_801DA432[2] >= size) {
        for (t = cur->next; t != cur; t = t->next) {
            if ((t->flags & 0x10) && t->unk2E == 3) {
                func_80072C70(t);
                return -1;
            }
        }
    }
    if (D_801DA432[1] >= size) {
        for (t = cur->next; t != cur; t = t->next) {
            if ((t->flags & 0x10) && t->unk2E == 2) {
                func_80072C70(t);
                return -1;
            }
        }
    }
    if (D_801DA432[0] >= size) {
        for (t = cur->next; t != cur; t = t->next) {
            if ((t->flags & 0x10) && t->unk2E == 1) {
                func_80072C70(t);
                return -1;
            }
        }
    }
    return 0;
}

extern struct Task *D_801F80AC[];

void func_80072C70(struct Task *task) {
    struct Task *saved = D_800B604C;
    s16 i;

    if (task->cleanup != NULL) {
        task->cleanup();
    }
    i = 0x7F;
    do {
        if (D_801F80AC[i] == task) {
            D_801F80AC[i] = NULL;
            break;
        }
    } while (i-- != 0);
    D_800B604C = task;
    func_800728A4();
    D_800B604C = saved;
}

extern void func_80072040(void);
extern void func_80073138(void);
extern s16 D_800B5F3C;
extern s16 D_800B5E3C;
extern s32 D_800B651C;
extern u16 D_800B5F14;
extern struct Task *D_800B6214;

void func_80072D08(void) {
    func_80072040();
    D_800B5F3C = 0;
    D_800B5E3C = 0;
    D_800B604C->func = func_80073138;
    while (D_800B5D0C != 10) {
        D_800B651C++;
        D_800B5F14++;
        D_800B604C->func();
        D_800B6214 = D_800B604C;
        D_800B604C = D_800B604C->next;
    }
}

void func_80072DC8(struct Task *task) {
    struct Task *saved = D_800B604C;

    D_800B604C = task;
    task->func();
    D_800B604C = saved;
}

extern s32 DrawSync(s32 mode);
extern void FlushCache(void);

void func_80072E08(void) {
    DrawSync(0);
    func_8007F2B4();
    FlushCache();
    func_8007F53C();
}

extern s16 D_800B5E5C;
extern s16 D_800B5E64;
extern s16 D_800B6364;
void func_80084EA8(s32 a, s32 b);

void func_80072E40(void) {
    func_80084EA8(D_800B5E5C, D_800B5E64 + D_800B6364);
}

extern s16 D_800B629C;
extern s16 D_800B60F4;
extern s16 D_800B5E14;
extern void SetGraphDebug(int level);
extern void InitGeom(void);
extern int ClearImage(RECT *rect, u8 r, u8 g, u8 b);

void func_80072E78(void) {
    RECT r;

    CdControlB(8, NULL, NULL);
    PadStop();
    func_80072E08();
    D_800B629C = 0;
    D_800B60F4 = 0;
    D_800B5E14 = 0;
    ResetGraph(0);
    SetGraphDebug(0);
    DrawSync(0);
    VSync(0);
    SetDispMask(0);
    InitGeom();
    if (D_800B6614->unk178A != 0) {
        D_800B5E64 = 0x78;
    } else {
        D_800B5E64 = 0x80;
    }
    D_800B5E5C = 0xA0;
    func_80072E40();
    D_800B644C = 0x200;
    func_80084D78(0x200);
    r.x = 0;
    r.y = 0;
    r.w = 0x3FF;
    r.h = 0x100;
    ClearImage(&r, 0, 0, 0);
    D_800B5D0C = 0;
    VSync(0);
    SetDispMask(1);
}

extern void CdSetDebug(int level);
extern void SetGraphDebug(int level);
extern void InitGeom(void);
extern int ClearImage(RECT *rect, u8 r, u8 g, u8 b);
extern void func_8007F59C(s32 mode);
extern void func_80084D78(s32 a);
extern s16 D_800B6394;
extern s16 D_800B62FC;
extern s16 D_800B658C;
extern s16 D_800B629C;
extern s16 D_800B60F4;
extern s16 D_800B5E14;
extern s16 D_800B6314;
extern s16 D_800B644C;
extern s16 D_800B63CC;
extern u8 D_8009B5BC[];
extern s16 func_800754D4(void *data, s32 a1);
extern void func_80078304(s16 arg0);
extern void func_800783A4(void);
extern void func_800757C4(void);
extern int CdInit(void);

void func_80072F8C(void) {
    u8 unused[0x78];
    RECT rect;
    u8 unused2[0x28];

    func_800783A4();
    ResetGraph(0);
    D_800B6394 = 0;
    D_800B62FC = 0;
    D_800B658C = 0;
    ResetCallback();
    func_80072E08();
    D_800B629C = 0;
    D_800B60F4 = 0;
    D_800B5E14 = 0;
    D_800B6614 = (Unk800B6614 *)0x80011000;
    D_800B6314 = 0;
    CdInit();
    CdSetDebug(0);
    func_80071C10();
    SetGraphDebug(0);
    DrawSync(0);
    VSync(0);
    SetDispMask(0);
    InitGeom();
    if (D_800B6614->unk178A != 0) {
        D_800B5E5C = 0xA0;
        D_800B5E64 = 0x78;
        func_8007F59C(0);
    } else {
        D_800B5E5C = 0xA0;
        D_800B5E64 = 0x80;
        func_8007F59C(1);
    }
    func_80072E40();
    D_800B644C = 0x200;
    func_80084D78(0x200);
    rect.x = 0;
    rect.y = 0;
    rect.w = 0x3FF;
    rect.h = 0x100;
    ClearImage(&rect, 0, 0, 0);
    func_800754D4(D_8009B5BC, 0);
    func_800757C4();
    D_800B5D0C = 0;
    VSync(0);
    SetDispMask(1);
    func_80072D08();
    func_80078304(D_800B63CC);
}

extern s16 D_800B5FAC;
extern void func_80073384(void);

void func_80073138(void) {
    D_800B5FAC = 0;
    D_800B604C->func = func_80073384;
}

typedef struct {
    DISPENV disp[2];
    DRAWENV draw[2];
    u32 *prim[2];
    u32 *ot[2];
    s16 id;
} Unk80074138;

void func_80073580(void);
void func_8007370C(void);
extern u8 D_801DAC20[];
extern u8 D_801E8C20[];
extern DISPENV *SetDefDispEnv(DISPENV *env, s32 x, s32 y, s32 w, s32 h);
extern DRAWENV *SetDefDrawEnv(DRAWENV *env, s32 x, s32 y, s32 w, s32 h);

void func_80073158(void) {
    struct Task *t;
    Unk80074138 *db;

    t = func_80073D98(func_80073580, 5);
    D_801F8100 = (void *)t;
    db = *(Unk80074138 **)((u8 *)t + 0x1C);
    db->prim[0] = (u32 *)D_801DAC20;
    db->prim[1] = (u32 *)D_801E8C20;
    if (D_800B6614->unk178A != 0) {
        SetDefDispEnv(&db->disp[0], 0, 0, 0x13A, 0xF0);
        SetDefDrawEnv(&db->draw[0], 0x140, 0, 0x140, 0xF0);
        SetDefDispEnv(&db->disp[1], 0x140, 0, 0x13A, 0xF0);
        SetDefDrawEnv(&db->draw[1], 0, 0, 0x140, 0xF0);
        db->disp[0].screen.y = 0;
        db->disp[1].screen.y = 0;
        db->disp[0].screen.h = 0xF0;
        db->disp[1].screen.h = 0xF0;
    } else {
        SetDefDrawEnv(&db->draw[0], 0x140, 0, 0x140, 0x100);
        SetDefDrawEnv(&db->draw[1], 0, 0, 0x140, 0x100);
        SetDefDispEnv(&db->disp[1], 0x140, 0, 0x13A, 0x100);
        SetDefDispEnv(&db->disp[0], 0, 0, 0x13A, 0x100);
        db->disp[0].screen.y = 0x12;
        db->disp[1].screen.y = 0x12;
        db->disp[0].screen.h = 0x100;
        db->disp[1].screen.h = 0x100;
    }
    db->draw[0].isbg = 0xFF;
    db->draw[1].isbg = 0xFF;
    db->id = 1;
    db->ot[0] = (u32 *)((Unk8003BA6C_Task *)func_800724C4(func_8007370C, 5, 0x400))->data;
    db->ot[1] = (u32 *)((Unk8003BA6C_Task *)func_800724C4(func_8007370C, 5, 0x400))->data;
    ClearOTagR(db->ot[0], 0xFA);
    ClearOTagR(db->ot[1], 0xFA);
    D_800B62CC = db->ot[0];
    D_800B6334 = D_800B63AC = db->prim[0];
    func_80072DC8((struct Task *)D_801F8100);
}

void func_80073348(void) {
    if (D_800B5D4C == 1) {
        D_800B5D4C = 2;
        func_800728A4();
    }
}

extern void func_80072E78(void);
extern void func_80075308(void);
extern void func_80075270(void);
extern void func_80073714(void);
extern void InitPAD(u8 *bufA, s32 lenA, u8 *bufB, s32 lenB);
extern u16 LoadTPage(u32 *pix, s32 tp, s32 abr, s32 x, s32 y, s32 w, s32 h);
extern u16 LoadClut(u32 *clut, s32 x, s32 y);
extern u8 *D_800B5EBC;
extern u8 *D_800B5EC0;
extern s16 D_800B633C;
extern s16 D_800B6634;
extern s16 D_800B5D8C;
extern s16 D_800B64DC;
extern u32 D_80096174[];
extern u32 D_800971D4[][8];

void func_80073384(void) {
    RECT rect;
    s16 table[7] = {0x24, 0x48, 0x64, 0xB4, 0xD8, 0xFC, 0x120};
    s16 i;

    i = 0;
    func_80072040();
    func_80072E78();
    D_800B5D4C = 0;
    VSync(0);
    DrawSync(0);
    SetDispMask(0);
    ResetGraph(1);
    StopPAD();
    InitPAD((u8 *)0x80012F00, 0x60, (u8 *)0x80012F80, 0x60);
    D_800B5EBC = (u8 *)0x80012F00;
    D_800B5EC0 = (u8 *)0x80012F80;
    StartPAD();
    D_800B633C = 0;
    D_800B6634 = 0;
    D_800B5D8C = 0;
    func_80075308();
    DrawSync(0);
    VSync(0);
    LoadTPage(D_80096174, 0, 0, 0x280, 0, 0x100, 0x100);
    do {
        DrawSync(0);
        VSync(0);
        LoadClut(D_800971D4[i], 0x2C0, i);
        i++;
    } while (i < 7);
    DrawSync(0);
    VSync(0);
    VSync(0);
    SetDispMask(1);
    D_800B64DC = 0;
    D_800B636C = 0x140;
    D_800B645C = 0x100;
    func_80073D98(func_80075270, 4);
    func_80073158();
    D_800B604C->func = func_80073714;
}

INCLUDE_RODATA("asm/dh3/nonmatchings/dh3", D_8008702C);

extern void DrawOTag(u32 *ot);
extern u32 *ClearOTagR(u32 *ot, s32 n);
extern DRAWENV *PutDrawEnv(DRAWENV *env);
extern DISPENV *PutDispEnv(DISPENV *env);
void func_80074244(void);
void func_80073F2C(void);
extern s16 D_800B5EC4;

void func_80073580(void) {
    Unk80074138 *db = (Unk80074138 *)D_800B604C->vals;
    s16 n = 20;

    DrawOTag(db->ot[db->id] + 0xF9);
    while (DrawSync(1) != 0) {
        VSync(0);
        if (n-- == 0) {
            D_800B5D0C = 9;
            return;
        }
    }
    func_80074244();
    func_80073F2C();
    D_800B5F64++;
    PutDispEnv(&db->disp[db->id]);
    ClearOTagR(db->ot[db->id], 0xFA);
    D_800B62CC = db->ot[db->id];
    D_800B6334 = D_800B63AC = db->prim[db->id];
    PutDrawEnv(&db->draw[db->id]);
    db->id ^= 1;
    D_800B5EC4 = db->draw[db->id].ofs[0];
}

void func_8007370C(void) {
}

extern s16 D_800B62F4;
extern void func_8001E470(void);

void func_80073714(void) {
    if (D_800B5FAC != -1) {
        D_800B62F4 = 1;
        D_800B604C->func = func_8001E470;
    }
}

s16 func_8007374C(s16 size, struct Task *t) {
    s16 i;
    s16 freed = 0;

    do {
        if (size == 0) {
            t->vals = NULL;
            t->unk2E = 0xFF;
            t->unk2F = 0xFF;
            return -1;
        }
        if (D_801DA42C.size[2] >= size && D_801F7924.free[2] != 0) {
            for (i = 0; i < D_801DA42C.count[2]; i++) {
                if (D_801F7924.used[2][i] == 0) {
                    D_801F7924.used[2][i] = 0xFF;
                    D_801F7924.free[2]--;
                    t->vals = (Unk800A317CVals *)D_801F7924.ptr[2][i];
                    t->unk2E = 3;
                    t->unk2F = i;
                    return -1;
                }
            }
        }
        if (D_801DA42C.size[1] >= size && D_801F7924.free[1] != 0) {
            for (i = 0; i < D_801DA42C.count[1]; i++) {
                if (D_801F7924.used[1][i] == 0) {
                    D_801F7924.used[1][i] = 0xFF;
                    D_801F7924.free[1]--;
                    t->vals = (Unk800A317CVals *)D_801F7924.ptr[1][i];
                    t->unk2E = 2;
                    t->unk2F = i;
                    return -1;
                }
            }
        }
        if (D_801DA42C.size[0] >= size && D_801F7924.free[0] != 0) {
            for (i = D_801DA42C.count[0] - 1; i > 0; i--) {
                if (D_801F7924.used[0][i] == 0) {
                    D_801F7924.used[0][i] = 0xFF;
                    D_801F7924.free[0]--;
                    t->vals = (Unk800A317CVals *)D_801F7924.ptr[0][i];
                    t->unk2E = 1;
                    t->unk2F = i;
                    return -1;
                }
            }
        }
        if (D_800B604C->flags & 0x10) {
            return 0;
        }
        if (!(t->flags & 0x10)) {
            freed = func_80072AF4(size);
            if (freed == 0) {
                break;
            }
            D_800B5F3C++;
        }
    } while (freed);
    D_800B5E3C++;
    return 0;
}

void func_80073AA0(void) {
    s32 left;
    u8 *p;
    s16 i;

    if (D_801DA42C.count[0] < D_801DA42C.unkE) {
        D_801DA42C.count[0] = D_801DA42C.unkE + 1;
    }
    if (D_801DA42C.size[0] & 3) {
        D_801DA42C.size[0] = (D_801DA42C.size[0] + 3) & ~3;
    }
    if (D_801DA42C.size[1] & 3) {
        D_801DA42C.size[1] = (D_801DA42C.size[1] + 3) & ~3;
    }
    if (D_801DA42C.size[2] & 3) {
        D_801DA42C.size[2] = (D_801DA42C.size[2] + 3) & ~3;
    }
    left = 0x10000;
    p = D_801CA2C8;
    left -= D_801DA42C.size[0] * D_801DA42C.unkE;
    p += D_801DA42C.size[0] * D_801DA42C.unkE;
    for (i = 0; i < D_801DA42C.count[0]; i++) {
        if (i >= D_801DA42C.unkE) {
            if (left - D_801DA42C.size[0] < 0) {
                D_801DA42C.count[0] = i;
                break;
            }
            D_801F7AAC[i] = p;
            D_801F792C[i] = 0;
            p += D_801DA42C.size[0];
            left -= D_801DA42C.size[0];
        }
    }
    if (left > 0) {
        for (i = 0; i < D_801DA42C.count[1]; i++) {
            if (left - D_801DA42C.size[1] < 0) {
                D_801DA42C.count[1] = i;
                break;
            }
            D_801F7CAC[i] = p;
            D_801F79AC[i] = 0;
            p += D_801DA42C.size[1];
            left -= D_801DA42C.size[1];
        }
    } else {
        D_801DA42C.count[1] = 0;
    }
    if (left > 0) {
        for (i = 0; ; i++) {
            if (left - D_801DA42C.size[2] < 0) {
                D_801DA42C.count[2] = i;
                break;
            }
            D_801F7EAC[i] = p;
            D_801F7A2C[i] = 0;
            p += D_801DA42C.size[2];
            left -= D_801DA42C.size[2];
        }
        D_801DA42C.count[2] = i;
    } else {
        D_801DA42C.count[2] = 0;
    }
    D_801DA42C.left = left;
    D_801DA42C.total = D_801DA42C.count[0] + D_801DA42C.count[1] + D_801DA42C.count[2];
    D_801F7924.free[2] = D_801DA42C.count[2];
    D_801F7924.free[1] = D_801DA42C.count[1];
    D_801F7924.free[0] = D_801DA42C.count[0] - D_801F7924.free[0];
}

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_80073D98);

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_80073F2C);

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_80074244);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5A44);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5A48);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5A50);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5A58);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5A60);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5A68);

extern s32 GetRCnt(s32 spec);
extern s32 D_800B5F64;
extern s32 D_800B5F0C;

s32 func_80074910(s32 range) {
    s32 r;

    r = D_800B5F0C = GetRCnt(0xF2000000) * 39 + (s16)range + D_800B5F64 + D_800B5F0C;
    if ((s16)range == 0) {
        return 0;
    }
    if (r < 0) {
        r = -r;
    }
    return (s16)(r % (s16)range);
}

MATRIX *func_800749C0(SVECTOR *rot, MATRIX *m) {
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

extern MATRIX *func_800749C0(SVECTOR *r, MATRIX *m);

void func_80074BF0(SVECTOR *rot, SVECTOR *v, SVECTOR *base, SVECTOR *out) {
    VECTOR tmp;

    func_800749C0(rot, &D_801FA428);
    ApplyMatrix(&D_801FA428, v, &tmp);
    out->vx = base->vx + tmp.vx;
    out->vy = base->vy + tmp.vy;
    out->vz = base->vz + tmp.vz;
}

extern SVECTOR D_800B6124;
extern SVECTOR D_800B5E2C;
extern SVECTOR D_800B6574;
extern MATRIX D_801981D4;
extern VECTOR D_801CA274;
extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);
extern MATRIX *func_80084978(MATRIX *m, VECTOR *v);

void func_80074C84(void) {
    D_800B6574.vx = -D_800B5E2C.vx;
    D_800B6574.vy = -D_800B5E2C.vy;
    D_800B6574.vz = -D_800B5E2C.vz;
    func_800749C0(&D_800B6124, &D_801981D4);
    ApplyMatrix(&D_801981D4, &D_800B6574, &D_801CA274);
    func_80084978(&D_801981D4, &D_801CA274);
    SetRotMatrix(&D_801981D4);
    SetTransMatrix(&D_801981D4);
}

extern void *D_800B63AC;
extern s16 D_800B6394;
extern u32 *D_800B62CC;
typedef struct {
    s16 x, y, w, h;
} Unk80074D48_Rect;

typedef struct {
    u32 tag;
    u32 code[2];
} Unk80074D48_Area;

extern s16 D_800B5EC4;
extern void SetDrawArea(Unk80074D48_Area *p, Unk80074D48_Rect *r);

void func_80074D48(s32 top, s32 bottom) {
    Unk80074D48_Rect r;
    Unk80074D48_Area *area = D_800B63AC;

    r.w = 320;
    r.h = bottom - top;
    r.x = D_800B5EC4;
    r.y = top + D_800B6394;
    SetDrawArea(area, &r);
    AddPrim(D_800B62CC + 0xF9, area++);
    D_800B63AC = area;
}

typedef struct {
    u8 u0, v0;
    u16 clut;
    u8 u1, v1;
    u16 tpage;
    u8 u2, v2;
    u16 pad0;
    u8 u3, v3;
    u16 pad1;
    u8 unk10[0x10];
    u8 u4, v4;
    u16 tpage2;
    u8 u5, v5;
    u16 tpage3;
    u8 unk28[0x14];
} Unk800B9EA4;

extern Unk800B9EA4 D_800B9EA4[8];
extern u16 D_800972D4[];

typedef struct {
    s16 unk0;
    s16 unk2;
    u8 pad4[6];
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
} Unk80074DC4;

typedef struct {
    s16 x;
    s16 y;
    s16 val;
} Unk80074DC4_Arg;

void func_80076920(s32 level);
s32 func_80076524(u8 *data, Unk80074DC4_Arg *arg);

void func_80074DC4(void) {
    Unk80074DC4 *d = (Unk80074DC4 *)D_800B604C->vals;
    Unk80074DC4_Arg arg;

    arg.x = 0x302;
    arg.y = 0x4C4;
    arg.val = d->unkC;
    if (d->unk10 < 0x1000) {
        d->unk10 += 0x199;
        func_80076920(0x1000 - d->unk10);
    }
    if (d->unkC > 0) {
        d->unkC -= 0x400;
        func_80076524(D_8009B5BC, &arg);
    } else {
        D_800B5D4C = 3;
        func_800728A4();
    }
}

extern SVECTOR D_800B5A48;
extern SVECTOR D_800B5A50;
extern SVECTOR D_800B5A58;
extern SVECTOR D_800B5A60;
extern CVECTOR D_800B5A68;
void func_80074BF0(SVECTOR *rot, SVECTOR *v, SVECTOR *base, SVECTOR *out);
void func_80074C84(void);

void func_80074E7C(void) {
    Unk80074DC4 *d = (Unk80074DC4 *)D_800B604C->vals;
    SVECTOR a = D_800B5A48;
    SVECTOR v = D_800B5A50;
    SVECTOR base = D_800B5A58;
    Unk80074DC4_Arg arg;
    SVECTOR unused;
    SVECTOR e = D_800B5A60;

    D_800B6124.vz = 0;
    D_800B6124.vy = d->unk2;
    D_800B6124.vx = 0;
    v.vz = -1000;
    v.vy = -40;
    v.vx = 0;
    func_80074BF0(&D_800B6124, &v, &base, &D_800B5E2C);
    func_80074C84();
    arg.x = 0x302;
    arg.y = 0x4C4;
    arg.val = d->unkC;
    func_80076524(D_8009B5BC, &arg);
    d->unk10 -= 0x200;
    func_80076920(0x1000 - d->unk10);
    if (d->unk10 < 0) {
        D_800B5D4C = 2;
        D_800B604C->func = func_80074DC4;
    }
}

void func_80075008(void) {
    Unk80074DC4 *d = (Unk80074DC4 *)D_800B604C->vals;
    SVECTOR a = D_800B5A48;
    SVECTOR v = D_800B5A50;
    SVECTOR base = D_800B5A58;
    Unk80074DC4_Arg arg;
    SVECTOR unused;
    SVECTOR e = D_800B5A60;
    CVECTOR col = D_800B5A68;
    s16 t;

    D_800B6124.vz = 0;
    D_800B6124.vy = d->unk2;
    D_800B6124.vx = 0;
    t = d->unkA;
    v.vz = func_80071B7C(-1000, -1000, t);
    v.vy = func_80071B7C(-120, -40, t);
    v.vz = -2000;
    v.vy = -50;
    v.vx = 0;
    if (d->unkE != 0) {
        d->unkE--;
    } else if (d->unkA < 0x1000) {
        d->unkA += 0x40;
    }
    func_80074BF0(&D_800B6124, &v, &base, &D_800B5E2C);
    func_80074C84();
    arg.x = 0x302;
    arg.y = 0x4C4;
    arg.val = d->unkC;
    func_80076524(D_8009B5BC, &arg);
    if (D_800B5D4C == 1) {
        d->unk10 = 0x1000;
        D_800B604C->func = func_80074E7C;
    }
    if (d->unk10 != 0) {
        d->unk10 -= 0x3E;
        func_80076920(0x1000 - d->unk10);
        if (d->unk10 < 0) {
            D_800B604C->func = func_80074DC4;
            return;
        }
        if (d->unk10 >= 0x7D) {
            func_80074D48(0x60, 0xA8);
        }
    } else if (d->unkC >= 0xC80) {
        func_80074D48(0x60, 0xA8);
    }
}

typedef struct {
    u8 pad0[0xA];
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
} Unk80075270;

extern void func_80075008(void);

void func_80075270(void) {
    Unk80075270 *p = (Unk80075270 *)D_800B604C->vals;
    SVECTOR pos = {100, 0, 0};

    p->unkC = 0x7210;
    p->unkA = 0;
    p->unkE = 10;
    p->unk10 = 0;
    func_80076FF8(&pos);
    func_80076FF8(&pos);
    func_80076FF8(&pos);
    D_800B604C->func = func_80075008;
}

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5A74);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5A7C);

void func_80075308(void) {
    u16 *clut = D_800972D4;
    s16 i;

    for (i = 0; i < 8; i++) {
        s16 u = (i & 7) << 5;
        s16 v = ((i >> 3) & 7) << 5;

        D_800B9EA4[i].u0 = u;
        D_800B9EA4[i].v0 = v;
        D_800B9EA4[i].u1 = u + 0x1F;
        D_800B9EA4[i].v1 = v;
        D_800B9EA4[i].u4 = u + 0x1F;
        D_800B9EA4[i].v4 = v;
        D_800B9EA4[i].u5 = u + 0x1F;
        D_800B9EA4[i].v5 = v;
        D_800B9EA4[i].u2 = u;
        D_800B9EA4[i].v2 = v | 0x1F;
        D_800B9EA4[i].u3 = u + 0x1F;
        D_800B9EA4[i].v3 = v | 0x1F;
        D_800B9EA4[i].tpage = GetTPage(0, 0, 0x280, 0);
        D_800B9EA4[i].tpage2 = GetTPage(0, 2, 0x280, 0);
        D_800B9EA4[i].tpage3 = GetTPage(0, 1, 0x280, 0);
        D_800B9EA4[i].clut = GetClut(0x2C0, *clut++);
    }
}

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_800754D4);

extern s32 D_8009731C[];
extern s8 D_801FADA0[];
extern void *func_80071BB0(void *data, s16 i);
extern s16 func_800754D4(void *data, s32 a1);

void func_800757C4(void) {
    s16 i;

    for (i = 0; i < D_8009731C[0]; i++) {
        D_801FADA0[i] = (func_800754D4(func_80071BB0(D_8009731C, i), -1) << 5) / 200;
    }
    i = 9;
    do {
        D_801FADA0[i] = 30;
    } while (i--);
}

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_800758C0);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5A80);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5A84);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5A8C);

extern s16 D_800B6564;
extern void func_800758C0(s32 x, s32 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);

void func_80076220(s16 x, s16 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6) {
    D_800B6564 = -1;
    func_800758C0(x, y, text, a3, a4, a5, a6);
}

extern char D_801985B4[];

void func_80076270(short x, short y, unsigned int value, int d, int a, u8 *b, u8 *c, short len) {
    short i, j;

    i = len - 1;
    if (len != 0) {
        do {
            D_801985B4[i] = value % 10 + '0';
            value /= 10;
            j = i;
            i--;
        } while (j != 0);
    }
    D_801985B4[len] = 0;
    func_800758C0(x, y, D_801985B4, d, a, b, c);
}

INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_8007633C);

void func_80076474(short x, short y, unsigned int value, int d, int a, u8 *b, u8 *c, short len) {
    D_800B6564 = -1;
    func_80076270(x, y, value, d, a, b, c, len);
}

void func_800764D4(short x, short y, s32 value, s32 a3, s32 a4, u8 *a5, u8 *a6) {
    D_800B6564 = -1;
    func_8007633C(x, y, value, a3, a4, a5, a6);
}

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
    s32 xy1;
    s32 xy2;
} Unk80076524_F3;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
    s32 xy1;
    s32 xy2;
    s32 xy3;
} Unk80076524_F4;

typedef struct {
    SVECTOR *v[4];
    u16 unk10;
    u16 tri;
} Unk80076524_Face;

typedef struct {
    u8 pad[0xC];
    u16 count;
    u8 padE[6];
    Unk80076524_Face face[1];
} Unk80076524_Model;

extern SVECTOR D_800B5A84;
extern VECTOR D_8008702C;
extern void SetPolyF3(void *p);
extern void SetPolyF4(void *p);

s32 func_80076524(u8 *data, Unk80074DC4_Arg *arg) {
    Unk80076524_Model *m = (Unk80076524_Model *)data;
    SVECTOR unused;
    SVECTOR rot = D_800B5A84;
    VECTOR scale = D_8008702C;
    Unk80076524_Face *f;
    s16 n;

    if (m == NULL) {
        return 0;
    }
    D_801CA274.vx = arg->x - 0xA0;
    D_801CA274.vy = arg->y - 0xB4;
    D_801CA274.vz = arg->val;
    PushMatrix();
    func_80084978(&D_801FA428, &D_801CA274);
    SetTransMatrix(&D_801FA428);
    func_800749C0(&rot, &D_801FA428);
    ScaleMatrix(&D_801FA428, &scale);
    SetRotMatrix(&D_801FA428);
    f = m->face;
    n = m->count;
    while (n--) {
        if (f->tri != 0) {
            Unk80076524_F3 *p = D_800B63AC;

            D_800B61CC = RotTransPers3(f->v[2], f->v[1], f->v[0], &p->xy0, &p->xy1, &p->xy2, &D_800B5CFC, &D_800B642C);
            if (!(D_800B642C & ~0x1FFF)) {
                SetPolyF3(p);
                p->b0 = p->g0 = p->r0 = 0;
                AddPrim(D_800B62CC, p);
                p++;
                D_800B63AC = p;
            }
        } else {
            Unk80076524_F4 *p = D_800B63AC;

            D_800B61CC = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &p->xy0, &p->xy1, &p->xy3, &p->xy2, &D_800B5CFC, &D_800B642C);
            if (!(D_800B642C & ~0x1FFF)) {
                SetPolyF4(p);
                p->b0 = p->g0 = p->r0 = 0;
                AddPrim(D_800B62CC, p);
                p++;
                D_800B63AC = p;
            }
        }
        f++;
    }
    PopMatrix();
}

s32 func_800767E0(Unk8002A35C *a, Unk8002A35C *b) {
    s32 dx = a->x - b->x;
    s32 dz = a->z - b->z;

    if ((dx < 0 ? -dx : dx) > 0x4000) {
        return 0xFFFF;
    }
    if ((dz < 0 ? -dz : dz) > 0x4000) {
        return 0xFFFF;
    }
    return SquareRoot0(dx * dx + dz * dz);
}

typedef struct {
    s16 x, y, z;
    u8 pad6[0x22];
    s16 unk28[16];
    s16 unk48[16];
    s16 unk68[16];
    s16 unk88[16];
    s16 unkA8;
    s16 unkAA;
    s16 unkAC[16];
    s16 unkCC[16];
    s16 unkEC[16];
    s16 unk10C[16];
    s16 unk12C;
    s16 unk12E;
    s16 unk130;
    s16 unk132;
    s16 unk134;
    s16 unk136;
} Unk80076FF8;

typedef struct {
    u8 pad0[0x132];
    s16 unk132;
} Unk8007686C;

extern s16 D_80094174[];

s32 func_8007686C(SVECTOR *pos, Unk80076FF8 *d, s16 h) {
    s16 dist = func_800767E0((Unk8002A35C *)pos, (Unk8002A35C *)d);
    s16 t = D_80094174[(dist * 6 + 0x400) & 0xFFF];
    Unk8007686C *vals = (Unk8007686C *)D_800B604C->vals;

    if (dist > 200) {
        return -1;
    }
    if (t < 0) {
        t = 0;
    }
    pos->vy = d->y + ((vals->unk132 * h) >> 12);
    return 0;
}

extern u16 D_800B9ECA;

void func_80076920(s32 level) {
    TILE *t = D_800B63AC;
    void *p;
    s32 v = ((s16)level * 255) >> 12;
    u8 c;

    c = v;
    if (v < 0) {
        return;
    }
    if (v > 255) {
        c = 255;
    }
    t->x0 = 0;
    t->y0 = 60;
    t->w = 319;
    t->h = 140;
    SetTile(t);
    t->r0 = c;
    t->g0 = 0;
    t->b0 = 0;
    SetSemiTrans(t, 1);
    AddPrim(D_800B62CC + 1, t++);
    p = t;
    SetDrawMode(p, 1, 1, D_800B9ECA, 0);
    AddPrim(D_800B62CC + 1, p);
    D_800B63AC = (void *)((u8 *)p + 12);
}

extern struct Task *func_80073D98(void (*func)(void), s16 flags);
extern void func_80076A04(void);

// NON_MATCHING: scheduling only: p++ before AddPrim is placed after the ordering-table load instead of right after the a1 copy
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh3/nonmatchings/dh3", func_80076A04);
#else
extern s32 func_8007686C(SVECTOR *pos, Unk80076FF8 *d, s16 phase);
extern void func_80084D78(s32 a);
extern int func_80071B7C(s32 a, s32 b, s32 t);
extern void func_800728A4(void);
extern s16 D_80094174[];
extern MATRIX D_801981D4;
extern void *D_800B63AC;
extern u8 *D_800B6334;
extern struct Task *D_800B604C;
extern s16 D_800B644C;
extern s32 D_800B5CFC;
extern s32 D_800B642C;
extern s32 D_800B61CC;
extern u32 *D_800B62CC;
extern s16 D_800B5D4C;
extern u32 D_800BA048;
extern u32 D_800BA06C;
extern u16 D_800BA050;
extern u16 D_800BA054;
extern u32 D_800B9F94;
extern u32 D_800B9FB4;
extern u16 D_800B9F9C;
extern u16 D_800B9FA0;

void func_80076A04(void) {
    Unk80076FF8 *d = (Unk80076FF8 *)D_800B604C->vals;
    VECTOR unused;
    SVECTOR unused2;
    s16 sxy[2];
    SVECTOR pos;
    VECTOR unused3;
    VECTOR unused4;
    POLY_FT4 *prim;
    POLY_FT4 *p;
    s32 ox;
    s32 oz;
    s32 cx;
    s32 cz;
    s32 size;
    s32 sn;
    s32 cs;
    s32 m;
    s16 c;
    s16 a;
    s16 ph;
    s16 row;
    s16 col;
    u16 k;
    s32 n;
    s16 i;

    if ((u8 *)D_800B63AC - D_800B6334 <= 0xD25F) {
        k = 0;
        row = 5;
        func_80084D78(D_800B644C = d->unk136);
        prim = D_800B63AC;
        PushMatrix();
        SetRotMatrix(&D_801981D4);
        SetTransMatrix(&D_801981D4);
        do {
            col = 5;
            p = prim;
            do {
                n = (k + 1) & 0xF;
                k = n;
                if (d->unk88[n] != -1) {
                    a = d->unk10C[n];
                    ox = (D_80094174[a] * 15) >> 10;
                    oz = (D_80094174[(a + 0x400) & 0xFFF] * 15) >> 10;
                    cx = row - 3;
                    pos.vx = ox + (cx * 16 + d->x);
                    cz = col - 3;
                    pos.vz = oz + (cz * 16 + d->z);
                    if ((s16)func_8007686C(&pos, d, d->unk88[n]) == 0) {
                        pos.vx = ox + (cx * d->unk130 + d->x);
                        pos.vz = oz + (cz * d->unk130 + d->z);
                        D_800B61CC = RotTransPers(&pos, (s32 *)sxy, &D_800B5CFC, &D_800B642C);
                        if (D_800B61CC >= 8) {
                            a = d->unk48[n];
                            func_80071B7C(0x10, 0x20, d->unk88[n]);
                            size = func_80071B7C(0x18, 0x38, d->unk88[n]) * D_800B644C / D_800B61CC;
                            sn = (D_80094174[a & 0xFFF] * size) >> 12;
                            cs = (D_80094174[(a + 0x400) & 0xFFF] * size) >> 12;
                            p->y0 = sn + sxy[1];
                            p->y1 = cs + sxy[1];
                            p->y2 = sxy[1] - cs;
                            p->y3 = sxy[1] - sn;
                            p->x0 = sxy[0] - cs;
                            p->x1 = sn + sxy[0];
                            p->x2 = sxy[0] - sn;
                            p->x3 = cs + sxy[0];
                            if (D_800B61CC >= 0x20 && !(D_800B642C & 0xFFFE0000)) {
                                SetPolyFT4(prim);
                                SetShadeTex(prim, 0);
                                ph = d->unk88[n];
                                m = (D_80094174[d->unkAC[n]] * 0xFF) >> 12;
                                if (ph < 0x100) {
                                    c = func_80071B7C(0, m, ph * 16);
                                } else {
                                    c = func_80071B7C(m, 0, ph);
                                }
                                if (c > 0) {
                                    *(u32 *)&p->u0 = D_800BA048;
                                    *(u32 *)&p->u1 = D_800BA06C;
                                    *(u16 *)&p->u2 = D_800BA050;
                                    *(u16 *)&p->u3 = D_800BA054;
                                    SetSemiTrans(prim, 1);
                                } else {
                                    *(u32 *)&p->u0 = D_800B9F94;
                                    *(u32 *)&p->u1 = D_800B9FB4;
                                    c = (c < 0 ? -c : c) / 2;
                                    *(u16 *)&p->u2 = D_800B9F9C;
                                    *(u16 *)&p->u3 = D_800B9FA0;
                                    SetSemiTrans(prim, 1);
                                }
                                p->r0 = c;
                                p->g0 = c;
                                p->b0 = c;
                                prim++;
                                if ((D_800B61CC >> 6) > 0xFA) {
                                    TRAP();
                                }
                                AddPrim(D_800B62CC + (D_800B61CC >> 6), p++);
                            }
                        }
                    }
                }
            } while (col-- != 0);
        } while (row-- != 0);
        i = 15;
        do {
            d->unk10C[i] = (d->unk10C[i] + 0x30) & 0xFFF;
            d->unk48[i] = (d->unk48[i] + d->unk68[i]) & 0xFFF;
            if (d->unk88[i] != -1) {
                d->unk88[i] += 0x82;
            }
            if (d->unk88[i] > 0x1000) {
                d->unk88[i] = 0;
            }
        } while (i-- != 0);
        D_800B63AC = prim;
        PopMatrix();
        d->unk130 = 0xAA;
        d->unk132 = func_80071B7C(-100, 400, d->unkA8);
        if (d->unkA8 < 0xFFF) {
            d->unkA8 += 0x10;
        }
        if (D_800B5D4C == 0) {
            return;
        }
    }
    func_800728A4();
}
#endif

void func_80076FF8(SVECTOR *pos) {
    struct Task *t = func_80073D98(func_80076A04, 5);
    Unk80076FF8 *d;
    s16 i;

    if (t != NULL) {
        d = (Unk80076FF8 *)t->vals;
        d->x = pos->vx;
        d->y = pos->vy;
        d->z = pos->vz;
        i = 15;
        do {
            func_80074910(0x1000);
            d->unk28[i] = func_80074910(0x1000);
            d->unk12C = 0;
            d->unk12E = 32;
        } while (i--);
        i = 15;
        do {
            d->unk48[i] = func_80074910(0x1000);
            d->unkAC[i] = func_80074910(0x1000);
            d->unk10C[i] = func_80074910(0x1000);
            d->unk68[i] = func_80074910(0x80) - 0x40;
            d->unk88[i] = func_80074910(0x1000);
        } while (i--);
        d->unkA8 = 0;
        d->unkAA = 30;
        d->unk130 = 16;
        d->unk132 = 128;
        d->unk134 = 30;
        d->unk136 = 0x200;
    }
}

s32 func_80077128(s32 *buf, u32 size) {
    s32 sum = 0;
    s32 n = size >> 2;

    while (n-- != 0) {
        sum += buf[n];
    }
    return sum;
}
INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5A94);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5A9C);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5AAC);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5AB4);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5AB8);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5ABC);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5AC0);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5AC4);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5ACC);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5AD0);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5AD4);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5AD8);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5ADC);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5AE0);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5AE4);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5AE8);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5AEC);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5AF0);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5B5C);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5B60);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5B64);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5B6C);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5B70);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5B74);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5B78);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5B7C);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5B84);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5B90);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5BAC);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5C0C);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5C6C);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5C70);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5C74);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5C78);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5C7C);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5C84);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5C8C);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5C94);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5C9C);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5CA4);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5CAC);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5CB4);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5CC0);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5CD0);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5CD8);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5CE0);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5CE8);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5CF0);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5CF4);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5CFC);
