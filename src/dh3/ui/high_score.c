#include "common.h"
#include "packed_prim.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "psyq/strings.h"
#include "task.h"
#include "dh3/game_types.h"
#include "dh3/game.h"
#include "dh3/engine/system.h"
#include "dh3/gfx/anim.h"
#include "dh3/ui/high_score.h"
#include "dh3/ui/results.h"
#include "dh3/ui/text.h"

s16 func_80074910(s32);
extern char *func_80077DC8(char *);
extern s16 func_800758C0(s32 x, s32 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);
void func_80072A40(s16 mask);
s32 func_80028648(VECTOR *a, VECTOR *b);
s32 func_80028A48(VECTOR *a, VECTOR *b);
void func_80048B74();
void func_80048C14();
s16 func_80048E70(VECTOR *v, SVECTOR *rot, int a, int b, void *obj);
void func_8005D2B0(void);

INCLUDE_RODATA("asm/dh3/nonmatchings/ui/high_score", D_80086EDC);

INCLUDE_RODATA("asm/dh3/nonmatchings/ui/high_score", D_80086EEC);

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

extern s16 D_800B638C;

void func_80060F00(VECTOR *v, int a, int b, int c, int d);

void func_80060AB8(void) {
    Unk80060AB8 *d = (Unk80060AB8 *)D_800B604C->vals;
    s16 vol = func_80060A20(&d->pos);
    Unk80060AB8_Owner *o;
    VECTOR v;

    if (D_801F80B0[18] != NULL) {
        o = (Unk80060AB8_Owner *)D_801F80B0[18]->vals;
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

extern VECTOR D_80091BB8;
void func_80048830(void *anim, s16 idx);

void func_80060C38(s32 a, s16 b) {
    s16 n;
    struct Task *t = func_80072374(func_80060AB8, 0x54);

    n = a;
    if (t != NULL) {
        Unk80060AB8 *d = (Unk80060AB8 *)t->vals;

        func_80048B74(d);
        func_80048C14(d, 6, 0, 0x52, 8);
        func_80048830(d, (s16)a);
        d->unk52 = b;
        d->unk48 = -0x30;
        d->unk4A = n;
        d->unk4C = D_801981F4.vy + 0x80;
        D_800B6594.vz = 800;
        D_800B6594.vy = 0;
        D_800B6594.vx = 0;
        d->rot.vx = 0;
        d->rot.vz = 0;
        d->rot.vy = -(s16)a * 157;
        func_80028310(&d->rot, &D_800B6594, &D_80091BB8, &d->pos);
    }
}

typedef struct {
    u8 pad0[0x4A];
    s16 unk4A;
    u8 pad4C[2];
    s16 unk4E;
    s16 unk50;
} Unk80060D44;

extern VECTOR D_80091BB8;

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

typedef struct {
    u8 c[4];
} Unk80060F00_Color;

typedef struct {
    SVECTOR v[3];
} Unk80060F00_Tri;

typedef struct {
    SVECTOR *v[4];
    u8 pad10[2];
    u16 tri;
} Unk80060F00_Face;

typedef struct {
    u8 pad0[0xC];
    u16 count;
    u8 padE[6];
    Unk80060F00_Face faces[1];
} Unk80060F00_Mesh;

extern u8 *D_800B663C;
extern SVECTOR D_800B5F24;
extern VECTOR D_80093960;
extern u8 D_800B5918[];
extern u8 D_800B591C[];
extern Unk80060F00_Color D_800B5908;
extern Unk80060F00_Color D_800B590C;
extern Unk80060F00_Color D_800B5910;
extern Unk80060F00_Color D_800B5914;
extern VECTOR D_80086EDC;
extern Unk80060F00_Tri D_80086EEC;
extern s32 D_8009731C[];

void func_80060F00(pos, arg1, arg2, arg3, arg4)
    VECTOR *pos;
    s16 arg1;
    s32 arg2;
    u16 arg3;
    s16 arg4;
{
    SVECTOR unused[5];
    SVECTOR ang;
    VECTOR a;
    VECTOR b;
    VECTOR c;
    VECTOR scale = D_80086EDC;
    u8 grad[8][4];
    Unk80060F00_Color c1 = D_800B5908;
    Unk80060F00_Color c2 = D_800B590C;
    Unk80060F00_Color c3 = D_800B5910;
    Unk80060F00_Color c4 = D_800B5914;
    Unk80060F00_Tri tri = D_80086EEC;
    Unk80060F00_Mesh *mesh;
    Unk80060F00_Face *f;
    PackedG3 *g3;
    PackedG4 *p;
    s32 z;
    s16 k;

    func_8002CCB4(&D_800B5F24, &D_801FA428);
    ScaleMatrix(&D_801FA428, &scale);
    ApplyMatrix(&D_801FA428, (SVECTOR *)(D_800B663C + 0x38), &a);
    ApplyMatrix(&D_801FA428, (SVECTOR *)(D_800B663C + 0x58), &b);
    c.vx = pos->vx + ((a.vx + b.vx) >> 1);
    c.vy = pos->vy + ((a.vy + b.vy) >> 1);
    c.vz = pos->vz + ((a.vz + b.vz) >> 1);
    D_800B6574.vx = c.vx - D_801981F4.vx;
    D_800B6574.vy = c.vy - D_801981F4.vy;
    D_800B6574.vz = c.vz - D_801981F4.vz;
    ApplyMatrix(&D_801981D4, &D_800B6574, &D_801CA274);
    func_8002924C(&a, &b, &ang);
    ang.vy = 0xC00 - ang.vy;
    func_8002C880(&ang, &D_801FA428);
    ScaleMatrix(&D_801FA428, &D_80093960);
    MulMatrix2(&D_801981D4, &D_801FA428);
    SetRotMatrix(&D_801FA428);
    func_80084978(&D_801FA428, &D_801CA274);
    SetTransMatrix(&D_801FA428);
    if (RotNclip3(&tri.v[0], &tri.v[1], &tri.v[2], (s32 *)&D_800B6594, (s32 *)&D_800B6594,
                  (s32 *)&D_800B6594, &D_800B5CFC, &D_800B5CFC, &D_800B642C) <= 0) {
        k = 7;
        do {
            if (arg4 != 0) {
                grad[k][0] = func_80071B7C(D_800B5918[0], D_800B591C[0], k * 0x249);
                grad[k][1] = func_80071B7C(D_800B5918[1], D_800B591C[1], k * 0x249);
                grad[k][2] = func_80071B7C(D_800B5918[2], D_800B591C[2], k * 0x249);
            } else {
                grad[k][0] = func_80071B7C(c1.c[0], c2.c[0], k * 0x249);
                grad[k][1] = func_80071B7C(c1.c[1], c2.c[1], k * 0x249);
                grad[k][2] = func_80071B7C(c1.c[2], c2.c[2], k * 0x249);
            }
        } while (k-- != 0);
    } else {
        k = 7;
        do {
            grad[k][0] = func_80071B7C(c3.c[0], c4.c[0], k * 0x249);
            grad[k][1] = func_80071B7C(c3.c[1], c4.c[1], k * 0x249);
            grad[k][2] = func_80071B7C(c3.c[2], c4.c[2], k * 0x249);
        } while (k-- != 0);
    }
    z = RotTransPers(&D_800B5A74, (s32 *)&D_800B6594, &D_800B5CFC, &D_800B642C);
    D_800B61CC = z;
    if (z < (s16)arg3) {
        D_800B61CC = z - 0x80;
    } else {
        D_800B61CC = z + 0x80;
    }
    D_800B61CC >>= 3;
    if ((u16)(arg1 = arg1 - 0x37) < 0x24 && (u32)D_800B61CC <= 0x400) {
        mesh = func_80071BB0(D_8009731C, arg1);
        arg1 = mesh->count;
        f = mesh->faces;
        while (arg1-- != 0) {
            if (f->tri != 0) {
                g3 = D_800B63AC;
                RotTransPers3(f->v[2], f->v[1], f->v[0], &g3->xy0, &g3->xy1, &g3->xy2, &D_800B5CFC, &D_800B642C);
                if (!(D_800B642C & 0xFFFE0000)) {
                    *(u32 *)&g3->r0 = *(u32 *)grad[f->v[2]->pad];
                    *(u32 *)&g3->r1 = *(u32 *)grad[f->v[1]->pad];
                    *(u32 *)&g3->r2 = *(u32 *)grad[f->v[0]->pad];
                    SetPolyG3(g3);
                    AddPrim(D_800B62CC + D_800B61CC, g3++);
                    D_800B63AC = g3;
                }
            } else {
                p = D_800B63AC;
                RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &p->xy0, &p->xy1, &p->xy3, &p->xy2, &D_800B5CFC, &D_800B642C);
                if (!(D_800B642C & 0xFFFE0000)) {
                    *(u32 *)&p->r0 = *(u32 *)grad[f->v[3]->pad];
                    *(u32 *)&p->r1 = *(u32 *)grad[f->v[2]->pad];
                    *(u32 *)&p->r2 = *(u32 *)grad[f->v[0]->pad];
                    *(u32 *)&p->r3 = *(u32 *)grad[f->v[1]->pad];
                    SetPolyG4(p);
                    AddPrim(D_800B62CC + D_800B61CC, p++);
                    D_800B63AC = p;
                }
            }
            f++;
        }
    }
}

INCLUDE_SDATA("asm/dh3/nonmatchings/ui/high_score", D_800B5908);

INCLUDE_SDATA("asm/dh3/nonmatchings/ui/high_score", D_800B590C);

INCLUDE_SDATA("asm/dh3/nonmatchings/ui/high_score", D_800B5910);

INCLUDE_SDATA("asm/dh3/nonmatchings/ui/high_score", D_800B5914);

INCLUDE_SDATA("asm/dh3/nonmatchings/ui/high_score", D_800B5918);

INCLUDE_SDATA("asm/dh3/nonmatchings/ui/high_score", D_800B591C);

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

typedef struct {
    s32 uv0;
    s32 uv1;
    u16 uv2;
    u16 uv3;
    u8 padC[0x1C];
} TexWords;

void func_80061784(void) {
    SVECTOR v[4];
    POLY_GT4 *p;
    POLY_GT4 *q;
    s32 cx;
    s32 cz;
    s16 i;
    s16 j;
    s16 x0;
    s16 x1;
    s16 z0;
    s16 z1;

    v[0].vy = 0;
    v[1].vy = 0;
    v[2].vy = 0;
    v[3].vy = 0;
    p = (POLY_GT4 *)D_800B63AC;
    cx = (s16)(D_801FAE04.vx / 266) * 266;
    cz = (s16)(D_801FAE04.vz / 266) * 266;
    for (i = -6; i < 5; i++) {
        x0 = cx + i * 266;
        v[0].vx = x0;
        x1 = cx + (i + 1) * 266;
        v[1].vx = x1;
        v[2].vx = x0;
        v[3].vx = x1;
        q = p;
        for (j = -6; j < 5; j++) {
            z0 = cz + j * 266;
            v[0].vz = z0;
            v[1].vz = z0;
            z1 = cz + (j + 1) * 266;
            v[2].vz = z1;
            v[3].vz = z1;
            RotTransPers4(&v[0], &v[1], &v[2], &v[3], (s32 *)&p->x0, (s32 *)&p->x1, (s32 *)&p->x2, (s32 *)&p->x3, &D_800B5CFC, &D_800B642C);
            SetPolyGT4(p);
            SetShadeTex(p, 0);
            func_800616B8(&p->r0, v[0].vx, v[0].vz);
            func_800616B8(&p->r1, v[1].vx, v[1].vz);
            func_800616B8(&p->r2, v[2].vx, v[2].vz);
            func_800616B8(&p->r3, v[3].vx, v[3].vz);
            *(s32 *)&q->u0 = ((TexWords *)D_8018CDD4)[532].uv0;
            *(s32 *)&q->u1 = ((TexWords *)D_8018CDD4)[532].uv1;
            *(u16 *)&q->u2 = ((TexWords *)D_8018CDD4)[532].uv2;
            *(u16 *)&q->u3 = ((TexWords *)D_8018CDD4)[532].uv3;
            p++;
            AddPrim(D_800B62CC + 0x3FE, q++);
        }
    }
    D_800B63AC = (void *)p;
}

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

typedef struct {
    s16 camAngle;
    s16 camHeight;
    u32 score;
    Anim letterAnim;
    u8 pad28[0x10];
    Anim playerAnim;
    u8 pad58[0x1C0];
    struct {
        s16 dist;
        s16 angle;
        u8 pad4[4];
    } picked[8];
    s16 playerAngle;
    s16 playerTurn;
    s16 turnSpeed;
    s16 letterScale[26];
    u8 taken[26];
    u8 nodding[26];
    char name[8];
    s16 pickedFacing[8];
    s16 length;
    s16 state;
    s16 wheelRadius;
    s16 letterCount;
    s16 introTimer;
    s16 pickedRadius;
    s16 letterTime[26];
    s16 camHeightTarget;
    s16 timer;
} Unk80062048;

extern SVECTOR D_800B5940;
extern char D_800B5948[];
extern char D_80091AA0[];
extern char D_80091AB0[];
extern s16 D_800B5DC4;
extern s16 D_801F7520;
extern u16 D_800972F6;
extern u16 D_800972FE;
void func_80051500(void);
void func_80063BC8(void);
void func_80060C38();
void func_80048830();
s16 func_80063018(ScoreTable *t, u32 score, char *name);

void func_80062048(void) {
    SVECTOR rot;
    SVECTOR rot2;
    SVECTOR pos = D_800B5940;
    VECTOR v;
    VECTOR selPos;
    s16 selAngle;
    Unk80062048 *d;
    s16 sel;
    s16 i;
    s16 scale;
    s16 z;
    s16 n;
    s16 delta;
    s16 step;
    struct Task **tp;
    s16 *stick;

    d = (Unk80062048 *)D_800B604C->vals;
    d->timer -= 2;
    func_80051500();
    sel = -1;
    selAngle = 0;
    if (d->timer < 0) {
        D_801F80B0[18] = NULL;
        D_800B604C->func = func_80063BC8;
        return;
    }
    tp = &D_801F80B0[18];
    *tp = D_800B604C;
    if (D_8009730E & D_800B6284[0]) {
        if (d->state == 1) {
            d->state = 0;
            i = 25;
            do {
                d->taken[i] = 0;
            } while (i--);
            D_801F80B0[18] = NULL;
        } else if (d->state == 2) {
            *tp = NULL;
            D_800B604C->func = func_80063BC8;
            return;
        } else if (d->state == 0) {
            d->pickedRadius = -0x960;
            d->state = 2;
            func_80048C14(&d->letterAnim, 1, func_80048BD0(1), 0x52, 8);
            if (d->length != 0) {
                d->name[d->length] = '\0';
                func_80063018((ScoreTable *)&D_800B6614->maps[D_800B6614->unk1780][0x1C0], d->score, d->name);
            } else {
                func_80063018((ScoreTable *)&D_800B6614->maps[D_800B6614->unk1780][0x1C0], d->score, D_800B5948);
            }
        }
    }
    if (d->state == 1) {
        func_800758C0(0xA0, 0x78, func_80077DC8(D_80091AA0), 0x7D0, 0x708, D_800B56D0, D_800B56D8);
        if (d->introTimer-- < 0) {
            d->state = 0;
            func_80048C14(&d->letterAnim, 0x11, 0, 0, 8);
        }
    } else if (d->state == 2) {
        d->wheelRadius += 0x20;
        if (d->wheelRadius > 0x960) {
            D_801F80B0[18] = NULL;
            D_800B604C->func = func_80063BC8;
        }
    } else {
        func_800758C0(0xA0, 0x1E, func_80077DC8(D_80091AB0), 0x600, 0x400, D_800B56D0, D_800B56D8);
        func_8007633C(0xA0, 0x3C, d->timer / 90, 0x800, 0x400, D_800B56D8, D_800B56E4);
    }
    func_80048D54(&d->letterAnim);
    rot.vx = 0;
    rot.vz = 0;
    D_800B56A2 = 2;
    if (D_800B5DC4 == 3) {
        stick = &D_801F7520;
        if (*stick < 0x60) {
            *(volatile u32 *)D_800B5FC4 |= D_800972F8;
        }
        if (*stick > 0xA0) {
            *(volatile u32 *)D_800B5FC4 |= D_800972FA;
        }
    }
    if (D_800972F8 & *(volatile u32 *)D_800B5FC4) {
        if (d->turnSpeed < 6) {
            d->turnSpeed = 6;
        } else {
            d->turnSpeed = func_8002881C(d->turnSpeed, 0x20, 4);
        }
        func_80048D54(&d->playerAnim);
        d->playerAngle += d->turnSpeed;
        d->playerTurn = func_80028868(d->playerTurn, 0xD90, 0x80);
        func_80048D08(&d->playerAnim, 0, 0, 0x52, 8);
    } else if (D_800972FA & *(volatile u32 *)D_800B5FC4) {
        if (d->turnSpeed > -6) {
            d->turnSpeed = -6;
        } else {
            d->turnSpeed = func_8002881C(d->turnSpeed, -0x20, 4);
        }
        d->playerAngle += d->turnSpeed;
        func_80048D54(&d->playerAnim);
        d->playerTurn = func_80028868(d->playerTurn, 0x270, 0x80);
        func_80048D08(&d->playerAnim, 0, 0, 0x52, 8);
    } else {
        d->turnSpeed = func_8002881C(d->turnSpeed, 0, 8);
        d->playerAngle += d->turnSpeed;
        d->playerTurn = func_80028868(d->playerTurn, -0x80, 0x80);
        func_80048D08(&d->playerAnim, 0x12, 0, 0, 8);
        func_80048D54(&d->playerAnim);
    }
    d->camHeight = func_8002881C(d->camHeight, d->camHeightTarget + (s16)(abs(d->turnSpeed) * 50), 0x40);
    if (D_800972F4[0] & *(volatile u32 *)D_800B5FC4) {
        d->camHeightTarget = func_8002881C(d->camHeightTarget, 0x2000, 0x40);
    } else if (D_800972F6 & *(volatile u32 *)D_800B5FC4) {
        d->camHeightTarget = func_8002881C(d->camHeightTarget, 0x80, 0x40);
    }
    delta = (s32)(((u16)d->camAngle - (u16)d->playerAngle - d->length * 50) << 20) >> 20;
    if (delta != 0) {
        step = delta >> 3;
        if (step == 0) {
            step = delta < 0 ? -1 : 0;
            if (delta >= 2) {
                step = 1;
            }
        }
        d->camAngle -= step;
    }
    func_80061F48(d->camAngle, d->camHeight);
    D_800B6574.vx = D_80091BB8.vx - D_801981F4.vx;
    D_800B6574.vy = D_80091BB8.vy - D_801981F4.vy;
    D_800B6574.vz = D_80091BB8.vz - D_801981F4.vz;
    ApplyMatrix(&D_801981D4, &D_800B6574, &D_801CA274);
    SetRotMatrix(&D_801981D4);
    func_80084978(&D_801981D4, &D_801CA274);
    SetTransMatrix(&D_801981D4);
    D_800B638C = RotTransPers(&D_800B5A74, (s32 *)&v, &D_800B5CFC, &D_800B642C);
    func_80061784();
    func_80061A64();
    pos.vz = d->wheelRadius;
    pos.vy = 0;
    if (d->wheelRadius > 0x760) {
        scale = 0x1000 - (d->wheelRadius - 0x760) * 8;
        if (scale > 0x1000) {
            scale = 0x1000;
        }
    } else {
        scale = 0x1000;
    }
    i = 25;
    do {
        if (d->taken[i] == 0) {
            rot.vy = -i * 157;
            func_80028310(&rot, &pos, &D_80091BB8, &v);
            z = func_80060A20(&v);
            if (z < 0xC00) {
                z = 0xC00;
            }
            z = (z * scale) >> 12;
            if (d->state == 0) {
                d->letterAnim.time = d->letterTime[i];
            }
            func_80048830(&d->letterAnim, i);
            rot2.vx = 0;
            rot2.vz = 0;
            rot2.vy = rot.vy + 0x800;
            func_80048E70(&v, &rot2, z, 0, &d->letterAnim);
            if (abs((s32)(((u16)rot.vy - (u16)d->playerAngle + 0x800) << 20) >> 20) < 0x4E) {
                d->nodding[i] = 0xFF;
                selPos.vx = v.vx;
                selPos.vy = v.vy;
                selPos.vz = v.vz;
                sel = i;
                selAngle = rot.vy;
            }
            func_80060F00(&v, i + 0x41, d->letterScale[i], D_800B638C, sel == i);
            if (d->nodding[i] != 0) {
                if ((s16)(d->letterTime[i] = func_8002881C(d->letterTime[i], (u32)func_800609F8(d->letterAnim.id) / 2, 0x300)) == (u32)func_800609F8(d->letterAnim.id) / 2) {
                    d->nodding[i] = 0;
                }
            } else {
                d->letterTime[i] = func_8002881C(d->letterTime[i], 0, 0x200);
            }
        }
    } while (i--);
    if ((D_80097300 & D_800B6284[0]) && d->state == 0 && sel != -1 && d->length != 8) {
        d->name[d->length] = sel + 'A';
        d->pickedFacing[d->length] = selAngle;
        d->taken[sel] = 0xFF;
        d->nodding[sel] = 0;
        d->letterTime[sel] = 0;
        d->picked[d->length].angle = selAngle + 0x800;
        d->picked[d->length].dist = -800;
        func_80060C38(sel, 0);
        d->length++;
    }
    if ((D_800972FE & D_800B6284[0]) || (D_800972FC & D_800B6284[0]) || (D_80097302 & D_800B6284[0])) {
        if (d->length != 0) {
            n = --d->length;
            func_80060E70(d->name[n], d->picked[n].dist, d->picked[n].angle);
        }
    }
}

INCLUDE_SDATA("asm/dh3/nonmatchings/ui/high_score", D_800B5940);

INCLUDE_SDATA("asm/dh3/nonmatchings/ui/high_score", D_800B5948);

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
} Unk80062B88;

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

typedef struct {
    s16 unk0;
    s16 pad2;
    s32 unk4;
    u8 anim0[0x30];
    u8 anim1[0x60];
    u8 anims[8][0x30];
    u8 pad218[0x40];
    s16 unk258;
    s16 unk25A;
    s16 unk25C;
    u8 pad25E[0x34];
    u8 unk292[0x1A];
    u8 unk2AC[0x1A];
    u8 pad2C6[0x18];
    s16 unk2DE;
    s16 unk2E0;
    s16 unk2E2;
    s16 unk2E4;
    s16 unk2E6;
    s16 unk2E8;
    s16 unk2EA[0x1A];
    s16 unk31E;
    s16 unk320;
} Unk80062D14;

void func_80062C94(void);
void func_80060C38();
void func_80062048(void);
void func_80063BC8(void);
s16 func_80063018();
int func_80048BD0(int i);
extern struct Task *D_801F80B0[];
extern Unk800B5F34 *D_800B5F34;
extern s32 D_800B5CD0;

void func_80062D14(void) {
    struct Task *t = D_800B604C;
    Unk80062D14 *p = (Unk80062D14 *)t->vals;
    s16 i;

    p->unk320 = 0xE10;
    D_801F80B0[18] = t;
    func_800724C4(func_80062C94, 3, 0xE);
    func_80029648();
    func_80048B74(p->anim0);
    func_80048830(p->anim0, 1);
    func_80048C14(p->anim0, 0x11, 0, 0, 8);
    i = 7;
    do {
        func_80048B74(p->anims[i]);
        func_80048C14(p->anims[i], 1, 0, 0x52, 8);
        func_80048830(p->anims[i], 1);
        func_80048C14(p->anim0, 0x11, 0, 0, 8);
    } while (i--);
    func_80048B74(p->anim1);
    func_80048830(p->anim1, 0);
    func_80048C14(p->anim1, 1, func_80048BD0(1), 0x52, 8);
    p->unk258 = p->unk0;
    p->unk4 = D_800B5CD0;
    p->unk25A = -0x80;
    p->unk2E8 = -0x47E;
    p->unk31E = 0x5D0;
    D_800B5F34 = D_80091708;
    p->unk2DE = 0;
    p->unk2E2 = 0x320;
    p->unk25C = 0;
    p->unk2E0 = 1;
    p->unk2E4 = 0x1A;
    p->unk2E6 = 0x3C;
    if ((s16)func_80063018(&D_800B6614->maps[D_800B6614->unk1780][0x1C0], p->unk4, 0)) {
        i = 25;
        do {
            p->unk292[i] = 0xFF;
            p->unk2EA[i] = 0;
            p->unk2AC[i] = 0;
            func_80060C38(i, i * 3);
        } while (i--);
        func_80062048();
        D_800B604C->func = func_80062048;
    } else {
        func_80063BC8();
        D_800B604C->func = func_80063BC8;
    }
}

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
extern s32 D_800B6228;

void func_800631A8(ScoreTable *t, s16 time);
extern void func_80063B88(void);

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

typedef struct {
    u8 pad0[0x34];
    u8 unk34[8];
    u8 pad3C[0x108];
    u8 unk144[0x20];
} Unk80063AA8;

void func_80063AA8(void) {
    Unk80063AA8 *p = (Unk80063AA8 *)D_800B604C->vals;
    s16 scale = 0x1000;
    s16 d = func_80028A48((Unk8002A35C *)p, (Unk8002A35C *)&D_80091BB8);
    s32 done;

    if (d > 0x9F0) {
        scale = 0x1000 - (d - 0x9F0) * 16;
        if (scale < 0) {
            scale = 0;
        }
    }
    func_80048E70(p, p->unk34, scale, 0, p->unk144);
    func_80029168((void *)p);
    done = func_80048D54(p->unk144) != 0;
    if (done) {
        func_80063924((Unk800639C0 *)p);
    }
    if (d > 0xAF1) {
        func_800639C0((Unk80061844 *)p);
    }
}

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

INCLUDE_DATA("asm/dh3/nonmatchings/ui/high_score", D_80093960);
