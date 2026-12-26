#include "common.h"
#include "packed_prim.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "task.h"
#include "dh3/game_29F84.h"
#include "dh3/game_3B178.h"
#include "dh3/game_types.h"
#include "dh3/game.h"
#include "dh3/engine/sound.h"
#include "dh3/engine/system.h"
#include "dh3/game_53BB8.h"
#include "dh3/game_5D3DC.h"
#include "dh3/game_6B424.h"
#include "dh3/game_6DE04.h"
#include "dh3/gfx/anim.h"
#include "dh3/gfx/flat_poly.h"
#include "dh3/gfx/matrix.h"
#include "dh3/gfx/mesh.h"
#include "dh3/gfx/transform.h"
#include "dh3/level/level_setup.h"
#include "dh3/ui/results.h"
#include "dh3/ui/text.h"

extern s16 D_800B5D84;
extern Unk800B615C *D_800B615C;
s32 SquareRoot0(s32 a);
extern s16 D_800B5D74;
extern SVECTOR D_800B6594;
void func_8001F1DC(Unk8001F1DC *p);
extern s32 D_800B5F64;
extern SVECTOR D_800B5A74;
extern VECTOR D_801981F4;
extern MATRIX D_801981D4;
extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);
s32 func_80020EEC(VECTOR *pos);
s16 func_800210B8(void *a, VECTOR *pos, s16 *rot);
s32 func_80021854(Unk80021854_Prim *p, VECTOR *pos, SVECTOR *ang);
extern u16 D_800B5730;
void func_80021AFC(void *p);
void func_800226B4(void);
void func_8002276C(void);
extern VECTOR D_801F76D0;
extern s16 D_800B613C;
extern u16 D_800B60A4;
extern s16 D_800B66DC;
void func_80023310(void);
s16 func_80074910(s32);
extern s16 D_80094174[];
extern s32 D_800B56AC;
extern s16 D_800B5DE4;
extern s16 D_800B5DEC;
extern s32 D_800B5CE0;
extern s32 D_800B5F2C;
extern s16 D_800B571A;
extern s16 D_800B6184;
extern u8 *D_800B5D6C;
extern void *D_800B63AC;
extern s16 D_800B605C;
extern u8 D_800B61BC[];
extern char *func_80077DC8(char *);
extern s16 func_800758C0(s32 x, s32 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);
extern s32 GetRCnt(s32 spec);
void func_80026D44(Unk80026D44 *p);
void func_800272DC(Unk800272DC *p);
void func_80027744(Unk80027744 *p);
void *func_80071BB0(void *data, s16 i);
s16 func_8002A340(void);
void func_8002AC94(Unk8002AC94 *p, s16 on);
extern s16 D_800B5A7C;
extern s16 D_800B5FB4;
extern volatile s32 D_800B6224[];
void func_8005FFCC(void *p);
void func_80054B08();
void func_8006B48C(s16 id, s32 *box);
extern s32 D_800B61CC;
void func_80055868(void);
typedef struct {
    u32 uv0;
    u32 uv1;
    u16 uv2;
    u16 uv3;
    u32 uv1b;
    u32 uv1c;
    u8 pad14[0x14];
} TexWords;
extern void SetPolyGT4(void *p);
s32 *func_8003A440(s32 *src, Unk8003A440_Face *f, s32 tex);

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

INCLUDE_RODATA("asm/dh3/nonmatchings/game_3B178", D_80086CAC);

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

INCLUDE_SDATA("asm/dh3/nonmatchings/game_3B178", D_800B57F8);

INCLUDE_SDATA("asm/dh3/nonmatchings/game_3B178", D_800B5800);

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

INCLUDE_SDATA("asm/dh3/nonmatchings/game_3B178", D_800B5804);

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
INCLUDE_ASM("asm/dh3/nonmatchings/game_3B178", func_8003FC58);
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

INCLUDE_SDATA("asm/dh3/nonmatchings/game_3B178", D_800B5814);

INCLUDE_SDATA("asm/dh3/nonmatchings/game_3B178", D_800B5818);

INCLUDE_SDATA("asm/dh3/nonmatchings/game_3B178", D_800B581C);

INCLUDE_SDATA("asm/dh3/nonmatchings/game_3B178", D_800B5824);

INCLUDE_SDATA("asm/dh3/nonmatchings/game_3B178", D_800B582C);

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
void func_800451B4(s32 x, s32 z, s32 c, s16 d);
void func_8003F5F8();
void func_80050730(void);
void func_8006BCF8(struct Task *parent, s32 arg1);
void func_80058F44(s32 x, s32 z, s32 arg2, s16 model);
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

extern s16 D_80091DD8[];
extern s32 D_800B56AC;
extern s16 D_800B605C;
extern s32 D_800B61CC;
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
    i = 8;
    while (i--) {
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
    }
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

INCLUDE_SDATA("asm/dh3/nonmatchings/game_3B178", D_800B5848);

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

INCLUDE_SDATA("asm/dh3/nonmatchings/game_3B178", D_800B584C);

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

INCLUDE_SDATA("asm/dh3/nonmatchings/game_3B178", D_800B5854);

INCLUDE_SDATA("asm/dh3/nonmatchings/game_3B178", D_800B585C);

INCLUDE_SDATA("asm/dh3/nonmatchings/game_3B178", D_800B5864);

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
extern u8 D_800B56FC[];
extern VECTOR D_800B86D0;
extern s16 D_80094174[];

#define PAD (*(volatile s32 *)&D_800B6228)

extern u8 D_800B63FC[];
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
