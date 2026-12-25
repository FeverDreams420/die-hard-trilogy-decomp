#include "common.h"
#include "psyq/libetc.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "psyq/strings.h"
#include "task.h"
#include "dh2/dh2.h"
#include "dh2/map.h"
#include "dh2/psyq.h"
#include "dh2/texture.h"
#include "dh2/unk_801F7550.h"
#include "dh2/vec.h"
#include "dh2/game_types.h"
#include "dh2/game.h"
#include "dh2/engine/system.h"
#include "dh2/game_3DE84.h"
#include "dh2/game_46C30.h"
#include "dh2/game_5E250.h"
#include "dh2/ui/results.h"
#include "dh2/ui/text.h"

typedef struct {
    Color4 c[6];
} Unk800881B0;

extern Unk800881B0 D_800881B0;
extern s16 D_800B63C8;
extern s16 D_800B63D0;
extern s16 D_800B6CA0;
extern s16 D_800B6CF0;
extern s16 D_800B7118;
extern u16 D_800B71A8;
extern SVECTOR *D_800B73B8;

void func_800408FC(s16 colour, s16 idx);
void func_8005F604();
extern void *memcpy(void *dst, const void *src, u32 n);
void func_8001EC38(void);

static s16 D_800B69E8;

static s16 D_800B69F0;


typedef struct {
    SVECTOR *v[4];
    u16 tex;
    u16 flags;
    u8 pad14[8];
} Unk8003E210_Face;

typedef struct {
    u8 pad0[6];
    s16 nfaces;
    Unk8003E210_Face faces[1];
} Unk8003E210_Model;

typedef struct {
    SVECTOR v[4];
} Unk8003E210_Piece;

typedef struct {
    Unk8003E210_Piece pieces[20];
    SVECTOR vel[20];
    u16 tex[20];
    s16 unk348;
    SVECTOR pos;
    SVECTOR rot;
    u8 pad35A[2];
    Unk8003E210_Model *model;
    s16 timer;
} Unk8003E210;

void func_8003DE84(void) {
    Unk8003E210 *d = (Unk8003E210 *)D_800B6DE0->vals;
    VECTOR scale = {0x2000, 0x2000, 0x2000, 0};
    PackedFT4 *prim;
    u16 *tex;
    SVECTOR *v;
    Unk8003E210_Piece *p;
    s16 i;
    s16 j;

    if ((u8 *)D_800B6B90 - D_800B6B28 > 0x15FDF) {
        func_8007345C();
        return;
    }
    PushMatrix();
    D_800B72C0.vx = d->pos.vx - D_800B6E00.vx;
    D_800B72C0.vy = d->pos.vy - D_800B6E00.vy;
    D_800B72C0.vz = d->pos.vz - D_800B6E00.vz;
    SetRotMatrix(&D_80169F78);
    SetTransMatrix(&D_80169F78);
    p = d->pieces;
    for (i = 0; i < 20; i++) {
        if (p->v[0].vy != -0x3FDC) {
            D_800B6F30 = RotTransPers4(&p->v[0], &p->v[1], &p->v[2], &p->v[3], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B7198);
            if ((s16)func_80024664(0x100) == 0) {
                tex = (u16 *)((u8 *)D_8015EB78 + d->tex[i]);
                *(u32 *)&D_800B6B90->uv0 = *(u32 *)tex;
                *(u32 *)&D_800B6B90->uv1 = *(u32 *)(tex + 18);
                *(s16 *)&D_800B6B90->uv2 = tex[4];
                *(s16 *)&D_800B6B90->uv3 = tex[6];
                AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
            }
            D_800B72E8.vx = p->v[0].vx;
            D_800B72E8.vy = p->v[0].vy;
            D_800B72E8.vz = p->v[0].vz;
            func_80025860(&D_800B72E8);
            j = 3;
            do {
                v = &p->v[j];
                v->vx += d->vel[i].vx * D_800B639E;
                v->vy += v->pad * D_800B639E;
                v->vz += d->vel[i].vz * D_800B639E;
                v->pad -= D_800B639E;
                if (v->vy < d->unk348) {
                    v->pad = func_80025B40(v->pad) >> 1;
                    v->vy = d->unk348;
                    p->v[0].vy = -0x3FDC;
                }
            } while (j--);
            p++;
        }
    }
    PopMatrix();
    d->timer++;
    if (d->timer > 100) {
        func_8007345C();
    }
}

extern void func_8003DE84(void);
extern Unk8003BA6C_Task *func_8007307C(void (*fn)(), s16 flags, s16 size);

// NON_MATCHING: registers only: the idx*28 temporary in the face search shares s0 with the face pointer, 7 instructions
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh2/nonmatchings/game_3DE84", func_8003E210);
#else
void func_8003E210(SVECTOR *pos, SVECTOR *rot, s16 model, s16 vx, s16 vy, s16 vz) {
    VECTOR out;
    SVECTOR dir;
    Unk8003BA6C_Task *t;
    Unk8003E210 *d;
    SVECTOR **v;
    s32 idx;
    Unk8003E210_Face *f;
    s16 i, k, sp;

    func_80065E44(0x3D, pos);
    func_80065E44(0x3F, pos);
    func_8002702C(rot, &D_801F9644);
    t = func_8007307C(func_8003DE84, 0x10, 0x364);
    if (t == NULL) {
        return;
    }
    i = 19;
    d = (Unk8003E210 *)t->data;
    d->pos.vx = pos->vx;
    d->pos.vy = pos->vy;
    d->pos.vz = pos->vz;
    d->rot.vx = rot->vx;
    d->rot.vy = rot->vy;
    d->rot.vz = rot->vz;
    d->rot.vx = 0;
    d->rot.vy = 0;
    d->unk348 = -0x400;
    d->timer = 0;
    d->rot.vz = 0;
    d->model = (Unk8003E210_Model *)D_801F9A5C[model];
    do {
        do {
            idx = func_800754C8(d->model->nfaces);
        } while ((d->model->faces[(s16)idx].flags & 0x1F) >= 9 || (d->model->faces[(s16)idx].flags & 2) ||
                 d->model->faces[(s16)idx].v[3] == (SVECTOR *)-1);
        f = &d->model->faces[(s16)idx];
        func_8003E6F4(f, &dir);
        v = f->v;
        func_80025860(&dir);
        for (k = 0; k < 4; k++) {
            ApplyMatrix(&D_801F9644, *v++, &out);
            d->pieces[i].v[k].vx = out.vx + pos->vx;
            d->pieces[i].v[k].vy = out.vy + pos->vy;
            d->pieces[i].v[k].vz = out.vz + pos->vz;
        }
        d->tex[i] = d->model->faces[(s16)idx].tex;
        sp = func_800754C8(0x10) + 0x10;
        d->vel[i].vx = vx + ((dir.vx * sp) >> 12);
        d->vel[i].vy = vy + ((dir.vy * sp) >> 12);
        d->vel[i].vz = vz + ((dir.vz * sp) >> 12);
        k = 3;
        do {
            d->pieces[i].v[k].pad = d->vel[i].vy + func_800754C8(10);
        } while (k--);
    } while (i--);
}
#endif

s32 func_8003E550(SVECTOR *a, u32 t, s32 unused, SVECTOR *pos, SVECTOR *rot) {
    s16 i;
    SVECTOR *p;
    SVECTOR *q;
    SVECTOR *r0;
    SVECTOR *r1;
    u32 span;
    s32 elapsed;
    s32 frac;

    if (*(u32 *)&a[32] < t) {
        return 0;
    }
    for (i = 1; ; i++) {
        if (((s16 *)a)[i + 0x84] == 0) {
            return 0;
        }
        if (((u32 *)a)[i + 0x52] >= t) {
            span = ((u32 *)a)[i + 0x52] - ((u32 *)a)[i + 0x51];
            elapsed = t - ((u32 *)a)[i + 0x51];
            p = &a[i - 1];
            q = &a[i];
            if (span != 0) {
                frac = (elapsed << 12) / (s32)span;
            } else {
                frac = 0;
            }
            pos->vx = func_80072734(p->vx, q->vx, frac);
            pos->vy = func_80072734(p->vy, q->vy, frac);
            pos->vz = func_80072734(p->vz, q->vz, frac);
            r0 = &a[i + 15];
            r1 = &a[i + 16];
            rot->vx = func_80024F08(r0->vx, r1->vx, frac);
            rot->vy = func_80024F08(r0->vy, r1->vy, frac);
            rot->vz = func_80024F08(r0->vz, r1->vz, frac);
            return i;
        }
    }
}

void func_8003E6F4(Unk8004D4A0 *f, SVECTOR *out) {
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

void func_8003E8A4(SVECTOR *pos, s16 *sxy) {
    PushMatrix();
    D_800B72C0.vx = pos->vx - D_800B6E00.vx;
    D_800B72C0.vy = pos->vy - D_800B6E00.vy;
    D_800B72C0.vz = pos->vz - D_800B6E00.vz;
    ApplyMatrix(&D_80169F78, &D_800B72C0, &D_801C9980);
    SetRotMatrix(&D_80169F78);
    func_80085EA0(&D_801F9644, &D_801C9980);
    SetTransMatrix(&D_801F9644);
    D_800B6F30 = RotTransPers((SVECTOR *)&D_800B67D0, (s32 *)sxy, &D_800B6A90, &D_800B7198);
    PopMatrix();
}

// NON_MATCHING: one load lands before the clamp instead of after it
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh2/nonmatchings/game_3DE84", func_8003E9A4);
#else
typedef struct {
    u8 c[4];
} Unk8003E9A4_Color;

extern Unk8003E9A4_Color D_800B6464;
int abs(int);

void func_8003E9A4(SVECTOR *obj, s16 value) {
    s16 pos[2];
    Unk8003E9A4_Color col = D_800B6464;
    u8 *p;
    s32 v;

    func_8003E8A4(obj, pos);
    p = col.c;
    value = abs(value);
    v = value;
    if (pos[0] < 0) {
        pos[0] = 0;
    }
    if (pos[0] > D_800B70E8 - 20) {
        pos[0] = D_800B70E8 - 20;
    }
    if (pos[1] < 0) {
        pos[1] = 0;
    }
    if (pos[1] > 200) {
        pos[1] = 200;
    }
    func_80076EF4(pos[0], pos[1], v, 1500, 500, p, p);
}
#endif

INCLUDE_SDATA("asm/dh2/nonmatchings/game_3DE84", D_800B6464);

void func_8003EA90(SVECTOR *obj, s16 value, u8 *col) {
    s16 pos[2];
    s16 v;

    func_8003E8A4(obj, pos);
    v = value < 0 ? -value : value;
    if (pos[0] < 0) {
        pos[0] = 0;
    }
    if (pos[0] > D_800B70E8 - 20) {
        pos[0] = D_800B70E8 - 20;
    }
    if (pos[1] < 0) {
        pos[1] = 0;
    }
    if (pos[1] > 200) {
        pos[1] = 200;
    }
    func_80076EF4(pos[0], pos[1], v, 1500, 500, col, col);
}

extern u16 D_800BD62E;
extern u16 D_800BD630;

Unk8002B728_Face *func_8003EB60(SVECTOR *p) {
    Unk8002B728_Face *best = NULL;
    s32 min = 0x8000;
    u16 x = D_800BD62E + (p->vx >> 9);
    u16 z = D_800BD630 + (p->vz >> 9);
    Unk8002B728_Face *f;
    Unk800BD644 *row;
    SVECTOR c;

    if (x < D_800BD632 && z < D_800BD634) {
        row = D_800BD644 + D_800BD632 * z;
        row += x;
        f = (Unk8002B728_Face *)row->unk0;
        if (f != NULL) {
            do {
                if (f->v[3] != (SVECTOR *)-1) {
                    func_8003E6F4((Unk8004D4A0 *)f, &c);
                    if (c.vy < min) {
                        min = c.vy;
                        best = f;
                    }
                }
            } while (!((f++)->clut & 0x80));
        }
    }
    if (min != 0x8000) {
        p->vy = min;
    }
    return best;
}

typedef struct {
    u8 pad0[0x18];
    s16 unk18;
} Unk8003ECAC;

extern u8 *D_8016B314;
extern s32 D_800B7360;
extern u8 *D_800B7100;
s32 func_8005FBB0(char *name, u8 *dst, s16 slot);
void func_8001EB30(void);
void func_8001EA84(void);

void func_8003ECAC(char *name) {
    Unk8003ECAC *d = (Unk8003ECAC *)D_801F7540[4]->vals;
    u8 *buf = D_8016B314;
    u8 *p;
    s32 n;
    s32 i;

    func_8001EB30();
    DrawSync(0);
    DrawSync(0);
    VSync(0);
    func_8005FBB0(name, buf, 0);
    n = D_800B7360 - 0x7C00;
    p = (u8 *)D_800B71B8;
    i = n;
    while (i--) {
        if (p[i] != buf[i]) {
            d->unk18 = 2;
            ClearOTagR(D_8016A2F8[0].ot, 0x400);
            ClearOTagR(D_8016A2F8[1].ot, 0x400);
            func_8001EA84();
            return;
        }
    }
    buf += n;
    p = D_800B7100;
    i = 0x6000;
    while (i--) {
        if (p[i] != buf[i]) {
            d->unk18 = 2;
            ClearOTagR(D_8016A2F8[0].ot, 0x400);
            ClearOTagR(D_8016A2F8[1].ot, 0x400);
            func_8001EA84();
            return;
        }
    }
    buf += 0x6000;
    p = (u8 *)D_800B6E70;
    i = 0x1C00;
    while (i--) {
        if (p[i] != buf[i]) {
            d->unk18 = 2;
            ClearOTagR(D_8016A2F8[0].ot, 0x400);
            ClearOTagR(D_8016A2F8[1].ot, 0x400);
            func_8001EA84();
            return;
        }
    }
    ClearOTagR(D_8016A2F8[0].ot, 0x400);
    ClearOTagR(D_8016A2F8[1].ot, 0x400);
    d->unk18 = 1;
    func_8001EA84();
}

void func_8003EE98(char *name) {
    u8 *buf = D_8016A2F8[0].prim;
    s32 size;

    func_8001EB30();
    DrawSync(0);
    DrawSync(0);
    VSync(0);
    size = 0;
    memcpy(buf + size, D_800B71B8, 0x6B00);
    size += 0x6B00;
    memcpy(buf + size, D_800B7100, 0x6000);
    size += 0x6000;
    memcpy(buf + size, D_800B6E70, 0x1C00);
    size += 0x1C00;
    func_8005F604(name, buf, size, 0);
    while (size--) {
        buf[size] = 0;
    }
    ClearOTagR(D_8016A2F8[0].ot, 0x400);
    ClearOTagR(D_8016A2F8[1].ot, 0x400);
    func_8001EA84();
}

// NON_MATCHING: the second copy's source pointer lands in a different register
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh2/nonmatchings/game_3DE84", func_8003F134);
#else
typedef struct {
    u8 data[0x6000];
} Unk8003F134_A;

typedef struct {
    u8 data[0x1C00];
} Unk8003F134_B;

s32 func_8005FBB0(char *name, u8 *dst, s16 slot);
void func_8001EB30(void);
void func_8001EA84(void);
extern s32 D_800B7360;

void func_8003F134(char *name) {
    u8 *buf = D_8016B314;
    s32 n;
    u8 *src;

    func_8001EB30();
    DrawSync(0);
    DrawSync(0);
    VSync(0);
    func_8005FBB0(name, buf, 0);
    n = D_800B7360;
    n -= 0x7C00;
    memcpy(D_800B71B8, buf, n);
    *(Unk8003F134_A *)D_800B7100 = *(Unk8003F134_A *)(buf + n);
    n += 0x6000;
    src = buf + n;
    *(Unk8003F134_B *)D_800B6E70 = *(Unk8003F134_B *)src;
    ClearOTagR(D_8016A2F8[0].ot, 0x400);
    ClearOTagR(D_8016A2F8[1].ot, 0x400);
    func_8001EA84();
}
#endif

typedef struct {
    u8 ft4[0x960][0x28];
    u8 pad17700[0x1024];
} Unk8016B318;

extern Unk8016B318 D_8016B318[];

void func_8003F314(char *name, s16 from, s32 to) {
    Unk8016B318 *dst = &D_8016B318[(D_800B73C0 + 1) % 2];
    u8 *src;
    s32 size;

    DrawSync(0);
    src = D_800B7100 + from * 0xC0;
    size = (s16)(to - from + 1) * 0xC0;
    memcpy(dst, src, size);
    func_8005F604(name, dst, size, 0);
}

void func_8003F408(void *src, s16 first, s16 last) {
    u8 *buf = D_8016A2F8[(D_800B73C0 + 1) % 2].data;
    s32 n;

    DrawSync(0);
    n = last - first + 1;
    func_8005FBB0(src, buf, 0);
    if (D_800B72F0 < n * 192) {
        n = D_800B72F0 / 192;
    }
    memcpy(D_800B7100 + first * 192, buf, n * 192);
}

void func_8003F528(void *addr, s32 size, char *name) {
}

void func_8003F530(s32 n) {
    char a[] = "CAM0.DH2";
    char b[] = "PRO0.DH2";
    char c[] = "NME0.DH2";

    a[3] = n + '0';
    b[3] = n + '0';
    c[3] = n + '0';
    func_8003F528(D_800B71B8, 0x6B00, a);
    func_8003F528(D_800B7100, 0x6000, b);
    func_8003F528(D_800B6E70, 0x1C00, c);
}

void func_8003F624(s32 n) {
    char cam[] = "CAM0.DH2";
    char pro[] = "PRO0.DH2";
    char nme[] = "NME0.DH2";

    cam[3] = n + '0';
    pro[3] = n + '0';
    nme[3] = n + '0';
}

INCLUDE_RODATA("asm/dh2/nonmatchings/game_3DE84", D_800881B0);

INCLUDE_RODATA("asm/dh2/nonmatchings/game_3DE84", D_800881C8);

INCLUDE_RODATA("asm/dh2/nonmatchings/game_3DE84", D_800881D4);

INCLUDE_RODATA("asm/dh2/nonmatchings/game_3DE84", D_800881E0);

INCLUDE_RODATA("asm/dh2/nonmatchings/game_3DE84", D_800881EC);

typedef struct {
    u8 pad0[0x10];
    s16 x, y, z;
    u8 pad16[2];
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
} Unk8003F6D0_Src;

extern s16 D_800B63C6;

void func_8003F6D0(void) {
    Unk8003F6D0_Src *src = (Unk8003F6D0_Src *)D_800B6DE0->vals;
    Unk801F7550 *cfg = (Unk801F7550 *)D_801F7540[4]->vals;
    SVECTOR *v;
    Unk800462F0_Obj *o;

    if (D_800B63C6 == 1) {
        v = &D_800B73B8[D_800B63C8];
        src->x = v->vx;
        src->y = v->vy;
        src->z = v->vz;
        src->unk18 = v[16].vx;
        src->unk1A = v[16].vy;
        src->unk1C = v[16].vz;
    }
    if (D_800B63C6 == 2) {
        o = &D_800B6E70[D_800B63C8];
        src->x = o->x;
        src->y = o->y;
        src->z = o->z;
        src->unk1A = o->unk1A;
        cfg->unkC = o->unk10;
    }
}

void func_8003F7D4(s32 value, s32 total, s8 r, s8 g, s32 b) {
    TILE *prim = D_800B7140;
    s32 x;

    if ((D_8009B46C & *(volatile s32 *)&D_800B6D60) && ((Unk800462F0_Mesh *)D_800B73B8)->unk100 != 0 && total != 0) {
        x = (value << 8) / total;
        prim->x0 = x + 0x7F;
        prim->y0 = 0x13;
        prim->w = 3;
        prim->h = 6;
        SetTile(prim);
        prim->r0 = 0xFF;
        prim->g0 = 0xFF;
        prim->b0 = 0xFF;
        AddPrim(D_800B7018 + 0x18, prim++);
        prim->x0 = 0x80;
        prim->y0 = 0x14;
        prim->w = 0x100;
        prim->h = 4;
        SetTile(prim);
        prim->r0 = r;
        prim->g0 = g;
        prim->b0 = b;
        AddPrim(D_800B7018 + 0x17, prim++);
        prim->x0 = x + 0x80;
        prim->y0 = 0x14;
        prim->w = 1;
        prim->h = 4;
        SetTile(prim);
        prim->r0 = 0xFF;
        prim->g0 = 0xFF;
        prim->b0 = 0xFF;
        AddPrim(D_800B7018 + 0x16, prim++);
        prim->x0 = 0x183;
        prim->y0 = 0xB;
        prim->w = 0x20;
        prim->h = 0x12;
        SetTile(prim);
        prim->r0 = 0;
        prim->g0 = 0;
        prim->b0 = 0;
        AddPrim(D_800B7018 + 0x16, prim++);
        D_800B7140 = prim;
        func_80076EF4(400, 0x14, value * 100 / total, 1500, 500, D_800B63E0, D_800B63E8);
    }
}

typedef struct {
    u8 pad0[0x10];
    SVECTOR unk10;
} Unk8003FA60;

void func_8003FA60(void) {
    s32 best = 0x8000;
    s32 type = 0;
    s32 idx = 0;
    Unk8003FA60 *p = (Unk8003FA60 *)D_800B6DE0->vals;
    Unk800462F0_Mesh *m;
    Unk800462F0_Obj *o;
    s16 i;
    s16 j;
    s16 mi;
    s32 d;

    i = 0x3F;
    do {
        m = &D_800B71B8[i];
        for (j = 0; j < 15; j++) {
            if (m->unk108[j] == 0) {
                break;
            }
            d = func_8002576C(&m->v[j], &p->unk10);
            if (d < best) {
                best = d;
                type = 1;
                idx = j;
                mi = i;
            }
        }
    } while (i--);
    i = 0xFF;
    do {
        if (D_800B6CF0 == -1 || D_800B6E70[i].unk14 == D_800B6CF0) {
            o = &D_800B6E70[i];
            if (o->unk12 == D_800B63D0 && o->unk16 != 0) {
                d = func_8002576C((SVECTOR *)o, &p->unk10);
                if (d < best) {
                    best = d;
                    type = 2;
                    idx = i;
                }
            }
        }
    } while (i--);
    if (best != 0x8000) {
        D_800B63C6 = type;
        D_800B63C8 = idx;
        if (type == 1) {
            D_800B6CF0 = mi;
            D_800B73B8 = D_800B71B8[mi].v;
        }
    }
}

extern s32 D_800B7368;

void func_8003FC9C(void) {
    s32 step;
    s32 max;

    if (D_8009B46C & D_800B6FE8[0]) {
        func_8003FA60();
        func_8003F6D0();
        if (D_800B63C6 == 2) {
            D_800B7368 = D_800B6E70[D_800B63C8].unk8;
        }
        D_800B69E8 = -1;
    }
    if (D_8009B46C & *(volatile s32 *)&D_800B6D60) {
        if (D_800B63D0 != 0) {
            step = 0x1D4C;
            max = 0x3A980;
        } else {
            step = D_800B71B8[D_800B6CF0].unk100 / 32;
            max = D_800B71B8[D_800B6CF0].unk100;
        }
        if (D_8009B46A & D_800B6FE8[0]) {
            D_800B7368 += step / 4;
        }
        if (D_8009B468[0] & D_800B6FE8[0]) {
            D_800B7368 -= step / 4;
        }
        if (D_8009B464 & *(volatile s32 *)&D_800B6D60) {
            D_800B7368 += step;
        }
        if (D_8009B466 & *(volatile s32 *)&D_800B6D60) {
            D_800B7368 -= step;
        }
        if (D_800B7368 < 0) {
            D_800B7368 = 0;
        }
        if (D_800B7368 >= max) {
            D_800B7368 = max - 1;
        }
        if (D_800B63C6 == 2) {
            D_800B6E70[D_800B63C8].unk8 = D_800B7368;
        }
    } else if (D_800B69E8 != 0) {
        D_800B69E8 = 0;
        D_800B63C6 = 0;
    }
}

void func_8003FF64(void) {
    SVECTOR v;
    s32 sum = 0;
    s32 i;
    s32 j;

    for (i = 0; i < 15; i++) {
        ((Unk800462F0_Mesh *)D_800B73B8)->unk148[i] = sum;
        if (((Unk800462F0_Mesh *)D_800B73B8)->unk108[i + 1] == 0) {
            ((Unk800462F0_Mesh *)D_800B73B8)->unk100 = sum;
            break;
        }
        sum += func_80077398(&D_800B73B8[i], &D_800B73B8[i + 1]);
    }
    j = 255;
    do {
        if (D_800B6E70[j].unk14 == D_800B6CF0 && D_800B6E70[j].unk12 == 0 && sum < D_800B6E70[j].unk8) {
            D_800B6E70[j].unk8 = sum - 1;
        }
    } while (j--);
}

void func_80040054(s16 *pt, s16 angle) {
    SVECTOR a = {0x78, 0, -0x80, 0};
    SVECTOR b = {-0x78, 0, -0x80, 0};
    LINE_G2 *p;

    D_800B7408.vy = -angle;
    D_800B7408.vx = 0;
    D_800B7408.vz = 0;
    p = D_800B7140;
    func_80024F70(&D_800B7408, &a, (SVECTOR *)&D_800B67D0, &D_800B72E8);
    func_80024F70(&D_800B7408, &b, (SVECTOR *)&D_800B67D0, &D_800B73F8);
    p->x0 = pt[0] + D_800B72E8.vx;
    p->y0 = pt[1] + D_800B72E8.vz;
    p->x1 = pt[0];
    p->y1 = pt[1];
    p->r0 = 50;
    p->g0 = 100;
    p->b0 = 50;
    p->r1 = 100;
    p->g1 = 200;
    p->b1 = 100;
    SetLineG2(p);
    AddPrim(D_800B7018 + 0x11, p);
    p++;
    p->x0 = pt[0] + D_800B73F8.vx;
    p->y0 = pt[1] + D_800B73F8.vz;
    p->x1 = pt[0];
    p->y1 = pt[1];
    p->r0 = 50;
    p->g0 = 100;
    p->b0 = 50;
    p->r1 = 100;
    p->g1 = 200;
    p->b1 = 100;
    SetLineG2(p);
    AddPrim(D_800B7018 + 0x11, p++);
    D_800B7140 = p;
}

void func_80040248(s16 *pt, s16 angle) {
    SVECTOR a = {0, 0, -12, 0};
    SVECTOR b = {4, 0, -4, 0};
    SVECTOR c = {-4, 0, -4, 0};
    LINE_G2 *p;

    D_800B73F8.vy = angle;
    D_800B73F8.vx = 0;
    D_800B73F8.vz = 0;
    p = D_800B7140;
    func_80024F70(&D_800B73F8, &a, (SVECTOR *)&D_800B67D0, &D_800B72E8);
    func_80024F70(&D_800B73F8, &c, (SVECTOR *)&D_800B67D0, &D_800B7408);
    func_80024F70(&D_800B73F8, &b, (SVECTOR *)&D_800B67D0, &D_800B73F8);
    p->x0 = pt[0] + D_800B72E8.vx;
    p->y0 = pt[1] - D_800B72E8.vz;
    p->x1 = pt[0] - D_800B72E8.vx;
    p->y1 = pt[1] + D_800B72E8.vz;
    p->r0 = 100;
    p->g0 = 100;
    p->b0 = 255;
    p->r1 = 255;
    p->g1 = 255;
    p->b1 = 255;
    SetLineG2(p);
    AddPrim(D_800B7018 + 0x11, p);
    p++;
    p->x0 = pt[0] - D_800B72E8.vz / 2;
    p->y0 = pt[1] - D_800B72E8.vx / 2;
    p->x1 = pt[0] + D_800B72E8.vz / 2;
    p->y1 = pt[1] + D_800B72E8.vx / 2;
    p->r0 = 200;
    p->g0 = 200;
    p->b0 = 255;
    p->r1 = 200;
    p->g1 = 200;
    p->b1 = 255;
    SetLineG2(p);
    AddPrim(D_800B7018 + 0x11, p);
    p++;
    p->x1 = pt[0] - D_800B72E8.vx;
    p->y1 = pt[1] + D_800B72E8.vz;
    p->x0 = pt[0] - D_800B73F8.vx;
    p->y0 = pt[1] + D_800B73F8.vz;
    p->r0 = 100;
    p->g0 = 100;
    p->b0 = 255;
    p->r1 = 255;
    p->g1 = 255;
    p->b1 = 255;
    SetLineG2(p);
    AddPrim(D_800B7018 + 0x11, p);
    p++;
    p->x1 = pt[0] - D_800B72E8.vx;
    p->y1 = pt[1] + D_800B72E8.vz;
    p->x0 = pt[0] - D_800B7408.vx;
    p->y0 = pt[1] + D_800B7408.vz;
    p->r0 = 100;
    p->g0 = 100;
    p->b0 = 255;
    p->r1 = 255;
    p->g1 = 255;
    p->b1 = 255;
    SetLineG2(p);
    AddPrim(D_800B7018 + 0x11, p++);
    D_800B7140 = p;
}

INCLUDE_SDATA("asm/dh2/nonmatchings/game_3DE84", D_800B6490);

extern SVECTOR D_800B6490;

void func_800405E4(s16 *pos, u8 c) {
    SVECTOR unused = D_800B6490;
    LINE_F2 *l = D_800B7140;

    l->x0 = pos[0] - 4;
    l->y0 = pos[1] - 4;
    l->x1 = pos[0] + 4;
    l->y1 = pos[1] + 4;
    l->r0 = c;
    l->g0 = c;
    l->b0 = c;
    SetLineF2(l);
    AddPrim(D_800B7018 + 18, l);
    l++;
    l->x0 = pos[0] + 4;
    l->y0 = pos[1] - 4;
    l->x1 = pos[0] - 4;
    l->y1 = pos[1] + 4;
    l->r0 = c;
    l->g0 = c;
    l->b0 = c;
    SetLineF2(l);
    AddPrim(D_800B7018 + 18, l++);
    D_800B7140 = l;
}

void func_80040718(s16 *pos) {
    SVECTOR unused = D_800B6490;
    LINE_F2 *l = D_800B7140;

    l->x0 = pos[0] - 5;
    l->y0 = pos[1];
    l->x1 = pos[0] + 5;
    l->y1 = pos[1];
    l->r0 = 100;
    l->g0 = 100;
    l->b0 = 255;
    SetLineF2(l);
    AddPrim(D_800B7018 + 18, l);
    l++;
    l->x0 = pos[0];
    l->y0 = pos[1] - 5;
    l->x1 = pos[0];
    l->y1 = pos[1] + 5;
    l->r0 = 100;
    l->g0 = 100;
    l->b0 = 255;
    SetLineF2(l);
    AddPrim(D_800B7018 + 18, l++);
    D_800B7140 = l;
}

void func_80040844(void) {
    s16 i;

    if (D_800B63C6 == 2 || D_800B7118 == 2) {
        func_800408FC(0, D_800B6CF0);
        return;
    }
    i = 0x3F;
    do {
        if (i == D_800B6CF0 && (D_800B6CC8 & 8)) {
            func_800408FC(0, i);
        } else {
            func_800408FC((i & 3) + 1, i);
        }
    } while (i--);
}

void func_800408FC(s16 colour, s16 idx) {
    s16 sxy[2];
    Unk800462F0_Mesh *mesh = &D_800B71B8[idx];
    Unk800881B0 colours = D_800881B0;
    LINE_G2 *prim = D_800B7140;
    SVECTOR *pos;
    s16 i;

    for (i = 0; i < 15; i++) {
        if (!(idx == D_800B6CF0 && i + 1 == D_800B63C8) && (mesh->unk108[i] == 0 || mesh->unk108[i + 1] == 0)) {
            break;
        }
        func_8003E8A4(&mesh->v[i], &prim->x0);
        func_8003E8A4(&mesh->v[i + 1], &prim->x1);
        prim->r0 = colours.c[colour].c[0];
        prim->g0 = colours.c[colour].c[1];
        prim->b0 = colours.c[colour].c[2];
        prim->r1 = colours.c[colour].c[0] >> 1;
        prim->g1 = colours.c[colour].c[1] >> 1;
        prim->b1 = colours.c[colour].c[2] >> 1;
        SetLineG2(prim);
        AddPrim(D_800B7018 + 20, prim++);
        mesh->unk128[i] = 0;
    }
    D_800B7140 = prim;
    pos = &mesh->v[i];
    func_8003E8A4(pos, sxy);
    if (D_800B63D0 != 0 && idx == D_800B6CF0) {
        func_800405E4(sxy, 0xFF);
        func_80040054(sxy, mesh->unk80[i].vy);
    } else {
        func_800405E4(sxy, 0x80);
    }
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} Unk80040BA4_Vals;

void func_8003E9A4();
s32 func_8003E550(SVECTOR *a, u32 t, s32 unused, SVECTOR *pos, SVECTOR *rot);
void func_80040248();

void func_80040BA4(void) {
    Unk80040BA4_Vals *p;
    s16 sxy[4];
    s16 i;
    s16 r;

    p = (Unk80040BA4_Vals *)D_800B6DE0->vals;
    i = 0xFF;
    do {
        if (D_800B6E70[i].unk16 != 0 && D_800B6CF0 == D_800B6E70[i].unk14 && D_800B63D0 == D_800B6E70[i].unk12) {
            func_8003E8A4((SVECTOR *)&D_800B6E70[i], sxy);
            func_80040718(sxy);
            func_8003E9A4(&D_800B6E70[i], 0x100 - i);
        }
    } while (i--);
    if ((D_8009B46C & *(volatile s32 *)&D_800B6D60) && D_800B63D0 == 0) {
        func_8003E550(D_800B73B8, D_800B7368, 1, &D_800B72E8, &D_800B73F8);
        p->unk0 = D_800B72E8.vx;
        p->unk4 = D_800B72E8.vz;
        func_8003E8A4(&D_800B72E8, sxy);
        r = D_800B73F8.vy;
        func_80040054(sxy, r);
        func_80040248(sxy, r);
    }
}

s16 func_80040D2C(s32 n) {
    return (u16)D_800B639E * n;
}

typedef struct {
    SVECTOR *v[4];
} Unk80040D54;

void func_80040D54(Unk80040D54 *f, VECTOR *out) {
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

extern s16 D_800B7048[];

void func_80040F04(s32 i) {
    if (D_8009B468[1] & *(volatile s32 *)&D_800B6FEC) {
        if (++D_800B7048[i] == 0x100) {
            D_800B7048[i] = 0;
        }
    }
    if (D_8009B468[0] & *(volatile s32 *)&D_800B6FEC) {
        if (--D_800B7048[i] == -1) {
            D_800B7048[i] = 0xFF;
        }
    }
}

extern s16 D_800B6EC8;

void func_80040FB4(void) {
    if (D_8009B468[1] & *(volatile s32 *)&D_800B6FEC) {
        if (++D_800B6EC8 == 0x100) {
            D_800B6EC8 = 0;
        }
    }
    if (D_8009B468[0] & *(volatile s32 *)&D_800B6FEC) {
        if (--D_800B6EC8 == -1) {
            D_800B6EC8 = 0xFF;
        }
    }
}

void func_80041064(s16 x, s32 y, u8 r, u8 g, u8 b) {
    POLY_F3 *p = D_800B7140;

    p->y0 = y + 1;
    p->y1 = y + 4;
    p->y2 = y + 7;
    p->x0 = x;
    p->x1 = x + 7;
    p->x2 = x;
    SetPolyF3(p);
    p->r0 = r;
    p->g0 = g;
    p->b0 = b;
    AddPrim(D_800B7018 + 10, p++);
    D_800B7140 = p;
}

void func_80041064(s16, s32, u8, u8, u8);

void func_8004110C(void) {
    if (D_8009B472 & *(volatile s32 *)&D_800B6D60) {
        func_80041064(0x12, D_800B7118 * 8 + 0x18, 0xFF, 0, 0);
    }
}

extern int FntPrint();

extern char D_800881C8[];
extern char D_800881D4[];
extern char D_800881E0[];
extern char D_800881EC[];
extern char D_80094C0C[][16];

void func_80041168(void) {
    Unk801F7550 *d = (Unk801F7550 *)D_801F7540[4]->vals;

    FntPrint("FREE\n");
    FntPrint(D_800881C8, D_800B6CF0);
    FntPrint(D_800881D4, d->unkC);
    FntPrint(D_800881E0, D_80094C0C[D_800B71A8]);
    FntPrint("CARD \n");
    FntPrint("GROUP\n");
    FntPrint(D_800881EC, D_800B6CA0);
}

typedef struct {
    u8 pad0[0xC];
    s16 unkC;
} Unk80041228;

void func_80041228(void) {
    Unk80041228 *p = (Unk80041228 *)D_801F7540[4]->vals;

    if ((D_8009B464 & D_800B6FE8[0]) && D_800B7118 != 0) {
        D_800B7118--;
    }
    if ((D_8009B466 & D_800B6FE8[0]) && D_800B7118 != 6) {
        D_800B7118++;
    }
    if (D_8009B46A & D_800B6FE8[0]) {
        if (D_800B7118 == 6) {
            if (D_800B6CA0 < 0x80) {
                D_800B6CA0 += 4;
            }
        } else if (D_800B7118 == 1) {
            D_800B6CF0 = (D_800B6CF0 + 1) % 64;
            D_800B73B8 = D_800B71B8[D_800B6CF0].v;
        } else if (D_800B7118 == 2) {
            p->unkC = (p->unkC + 1) % 128;
        } else if (D_800B7118 == 3) {
            D_800B71A8 = (D_800B71A8 + 1) % 8;
        }
    }
    if (D_8009B468[0] & D_800B6FE8[0]) {
        if (D_800B7118 == 6) {
            if (D_800B6CA0 > 4) {
                D_800B6CA0 -= 4;
            }
        } else if (D_800B7118 == 1) {
            if (--D_800B6CF0 == -1) {
                D_800B6CF0 = 63;
            }
            D_800B73B8 = D_800B71B8[D_800B6CF0].v;
        } else if (D_800B7118 == 2) {
            if (--p->unkC == -1) {
                p->unkC = 127;
            }
        } else if (D_800B7118 == 3) {
            if (D_800B71A8 == 0) {
                D_800B71A8 = 8;
            }
            D_800B71A8--;
        }
    }
}

typedef struct {
    u8 pad0[0x10];
    s16 unk10;
    s16 unk12;
    s16 unk14;
    u8 pad16[0x2];
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
} Unk80041558_P;

typedef struct {
    u8 pad0[0x4];
    s16 unk4;
    u8 pad6[0x6];
    s16 unkC;
    u8 padE[0x4];
    s16 unk12;
    s16 unk14;
    u8 pad16[0x2];
    s16 unk18;
} Unk80041558_T;

extern s16 D_800B63CC;
extern s16 D_800B63CA;
extern s16 D_800B63C4;

void func_80041228(void);

void func_80041558(void) {
    Unk80041558_P *p = (Unk80041558_P *)D_800B6DE0->vals;
    Unk80041558_T *t = (Unk80041558_T *)D_801F7540[4]->vals;
    s32 held = D_8009B472 & *(volatile s32 *)&D_800B6D60;

    if ((D_8009B46E & D_800B6FE8[0]) && D_800B63CC == 0) {
        D_800B63D0 = D_800B63D0 == 0;
        return;
    }
    if (held) {
        func_80041228();
        func_80041168();
        D_800B63CA = 1;
        return;
    }
    if (D_800B63CA == 1) {
        if (D_800B7118 == 6) {
            D_800B63C6 = 0;
            D_800B7118 = 0;
            return;
        }
        if (D_800B7118 == 4) {
            t->unk14 = 1;
            t->unk18 = 0;
            t->unk12 = 0;
            t->unk4 = 5;
            D_800B63C6 = 0;
            D_800B7118 = 0;
            return;
        }
        if (D_800B7118 == 5) {
            t->unk14 = 2;
            t->unk18 = 0;
            t->unk12 = 0;
            t->unk4 = 7;
            D_800B63C6 = 0;
            D_800B7118 = 0;
            return;
        }
        if (D_800B7118 == 3) {
            D_800B7260 = D_800B71A8;
            D_800B72A0 = 3;
            D_800B63C6 = 0;
            return;
        }
        D_800B63C6 = D_800B7118;
        D_800B63C8 = 0;
        if (D_800B7118 == 1) {
            p->unk10 = D_800B73B8[0].vx;
            p->unk12 = D_800B73B8[0].vy;
            p->unk14 = D_800B73B8[0].vz;
            p->unk18 = D_800B73B8[16].vx;
            p->unk1A = D_800B73B8[16].vy;
            p->unk1C = D_800B73B8[16].vz;
        }
        D_800B63CA = 0;
        D_800B7118 = 0;
        D_800B63C4 = 0;
        if (D_800B63CC != 0) {
            D_800B63C6 = 0;
            D_800B63C8 = 0;
            D_800B63CC = 0;
        }
    }
    if (D_800B63C6 == 0) {
        FntPrint("X TO GRAB\n[] FOR MENU\nPATH %d\n", D_800B6CF0);
        return;
    }
    if (D_800B63CC != 0) {
        if (D_800B63C6 == 2) {
            FntPrint("HOLDING PROGRAM %d\n", t->unkC);
            FntPrint("LINKED TO PATH %d\n", D_800B6E70[D_800B63C8].unk14);
            D_800B6CF0 = D_800B6E70[D_800B63C8].unk14;
            D_800B73B8 = D_800B71B8[D_800B6CF0].v;
        }
    } else {
        FntPrint("X TO DROP\n[] TO CUT\n");
        if (D_800B63C6 == 2) {
            FntPrint("Program %d,\nPath %d\n", t->unkC, D_800B6CF0);
        }
    }
}

INCLUDE_RODATA("asm/dh2/nonmatchings/game_3DE84", D_80088270);

INCLUDE_RODATA("asm/dh2/nonmatchings/game_3DE84", D_8008827C);

typedef struct {
    u8 pad0[0xC];
    s16 unkC;
} Unk800418C4_P;

typedef struct {
    u8 pad0[0x10];
    s16 x, y, z;
    u8 pad16[4];
    s16 unk1A;
} Unk800418C4_O;

void func_800418C4(void) {
    Unk800418C4_P *c = (Unk800418C4_P *)D_801F7540[4]->vals;
    Unk800418C4_O *o = (Unk800418C4_O *)D_800B6DE0->vals;
    s16 i = 0xFF;
    s16 t;

    do {
        if (D_800B6E70[i].unk16 == 0) {
            D_800B6E70[i].x = o->x;
            D_800B6E70[i].y = o->y;
            D_800B6E70[i].z = o->z;
            func_8003EB60(&D_800B6E70[i]);
            D_800B6E70[i].unk1A = o->unk1A;
            t = c->unkC;
            D_800B6E70[i].unk16 = -1;
            D_800B6E70[i].unk12 = D_800B63D0;
            D_800B6E70[i].unk14 = D_800B6CF0;
            D_800B6E70[i].unk8 = 0;
            D_800B6E70[i].unkC = 10;
            D_800B6E70[i].unk18 = 0;
            D_800B6E70[i].unk10 = t;
            return;
        }
    } while (i--);
}

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u8 pad6[0xA];
    s16 tx;
    s16 ty;
    s16 tz;
    u8 pad16[4];
    s16 unk1A;
    u8 pad1C[0xA];
    s16 unk26;
} Unk800419C0;

typedef struct {
    u32 uv0;
    u32 pad4;
    u16 uv2;
    u16 padA;
    u16 uv3;
    u16 padE[11];
    u32 uv1c;
    u8 pad28[0x14];
} Unk800419C0_Tex;

extern SVECTOR D_800B72C0;

void func_800419C0(void) {
    Unk800419C0 *d = (Unk800419C0 *)D_800B6DE0->vals;
    DVECTOR xy;
    SVECTOR p;
    POLY_FT4 *prim;
    s32 dx;
    s32 dy;
    s32 dz;
    s16 sx;
    s16 stop;
    s16 sz;

    dx = d->tx - d->x;
    dz = d->tz - d->z;
    dy = d->ty - d->y;
    PushMatrix();
    D_800B72C0.vx = dx;
    D_800B72C0.vy = dy;
    D_800B72C0.vz = dz;
    ApplyMatrix(&D_80169F78, &D_800B72C0, &D_801C9980);
    SetRotMatrix(&D_80169F78);
    func_80085EA0(&D_80169F78, &D_801C9980);
    SetTransMatrix(&D_80169F78);
    RotTransPers((SVECTOR *)&D_800B67D0, (s32 *)&xy, &D_800B6A90, &D_800B7198);
    prim = (POLY_FT4 *)D_800B6B90;
    prim->x0 = xy.vx - 4;
    prim->x1 = xy.vx + 4;
    prim->x2 = xy.vx - 4;
    prim->x3 = xy.vx + 4;
    prim->y0 = xy.vy - 4;
    prim->y1 = xy.vy - 4;
    prim->y2 = xy.vy + 4;
    prim->y3 = xy.vy + 4;
    *(u32 *)&prim->u0 = *(u32 *)&D_8015EB78[1].u0;
    *(u32 *)&prim->u1 = ((Unk800419C0_Tex *)D_8015EB78)[1].uv1c;
    *(u16 *)&prim->u2 = ((Unk800419C0_Tex *)D_8015EB78)[1].uv2;
    *(u16 *)&prim->u3 = ((Unk800419C0_Tex *)D_8015EB78)[1].uv3;
    AddPrim(D_800B7018 + 20, D_800B6B90++);
    func_80040248(&xy, d->unk1A);
    PopMatrix();
    if (d->unk26 == 0) {
        sx = 0x400;
        sz = 0x400;
        do {
            p.vy = d->y;
            p.vx = d->x;
            p.vz = d->z;
            stop = -1;
            if (xy.vy < 0x50) {
                p.vz += sz;
            } else if (xy.vy > 0x8C) {
                p.vz -= sz;
            }
            if (xy.vx < D_800B70E8 / 2 - 0x50) {
                p.vx += sx;
            } else if (xy.vx > D_800B70E8 / 2 + 0x50) {
                p.vx -= sx;
            }
            D_800B72C0.vx = d->tx - p.vx;
            D_800B72C0.vy = d->ty - p.vy;
            D_800B72C0.vz = d->tz - p.vz;
            ApplyMatrix(&D_80169F78, &D_800B72C0, &D_801C9980);
            SetRotMatrix(&D_80169F78);
            func_80085EA0(&D_80169F78, &D_801C9980);
            SetTransMatrix(&D_80169F78);
            RotTransPers((SVECTOR *)&D_800B67D0, (s32 *)&xy, &D_800B6A90, &D_800B7198);
            if (xy.vy < 0x50) {
                sz >>= 1;
                stop = 0;
            } else if (xy.vy > 0x8C) {
                sz >>= 1;
                stop = 0;
            }
            if (xy.vx < D_800B70E8 / 2 - 0x50) {
                sx >>= 1;
                stop = 0;
            } else if (xy.vx > D_800B70E8 / 2 + 0x50) {
                sx >>= 1;
                stop = 0;
            }
            if (sx == 0) {
                p.vx = d->tx;
                d->x = p.vx;
            }
            if (sz == 0) {
                p.vz = d->tz;
                d->z = p.vz;
            }
        } while (stop == 0);
        d->y = p.vy;
        if (sx != 0) {
            d->x = p.vx;
        }
        if (sz != 0) {
            d->z = p.vz;
        }
    }
}

typedef struct {
    u8 pad0[0x10];
    SVECTOR pos;
    SVECTOR rot;
    u8 pad20[6];
    s16 unk26;
} Unk80041DD8;

typedef struct {
    u8 pad0[0x14];
    s16 unk14;
} Unk80041DD8_Hud;

extern SVECTOR D_800B64B0;
extern SVECTOR D_800B64B8;
extern SVECTOR D_800B64C0;
extern SVECTOR D_800B64C8;
extern char D_80088270[];
extern char D_8008827C[];
extern u16 D_8009B46E;
extern u16 D_8009B472;
extern u16 D_8009B474;
extern u16 D_8009B476;
extern u16 D_8009B478;
extern u16 D_8009B47A;
void func_800462F0(s32 dx, s32 dy, s32 dz);
void func_80046394(void);
s16 func_80040D2C(s32 n);

void func_80041DD8(void) {
    Unk80041DD8 *p = (Unk80041DD8 *)D_800B6DE0->vals;
    Unk80041DD8_Hud *hud = (Unk80041DD8_Hud *)D_801F7540[4]->vals;
    SVECTOR a = D_800B64B0;
    SVECTOR b = D_800B64B8;
    SVECTOR c = D_800B64C0;
    SVECTOR d = D_800B64C8;

    if (D_8009B472 & *(volatile s32 *)&D_800B6D60) {
        return;
    }
    if (D_8009B46E & *(volatile s32 *)&D_800B6D60) {
        return;
    }
    if (D_8009B46C & *(volatile s32 *)&D_800B6D60) {
        return;
    }
    if (hud->unk14 != 0) {
        return;
    }
    if (p->unk26 == 0) {
        if ((D_8009B470 & D_800B6D64) && (D_8009B470 & *(volatile s32 *)&D_800B6D60)) {
            if (D_800B6CC8 & 8) {
                func_80076478(0x100, 0x78, D_80088270, 2000, 800, D_800B63E8, D_800B63E8);
            }
            if (D_8009B464 & D_800B6FE8[0]) {
                func_800462F0(0, 0, D_800B6CA0);
                p->pos.vz += D_800B6CA0;
            }
            if (D_8009B466 & D_800B6FE8[0]) {
                func_800462F0(0, 0, -D_800B6CA0);
                p->pos.vz -= D_800B6CA0;
            }
            if (D_8009B46A & D_800B6FE8[0]) {
                func_800462F0(-D_800B6CA0, 0, 0);
                p->pos.vx -= D_800B6CA0;
            }
            if (D_8009B468[0] & D_800B6FE8[0]) {
                func_800462F0(D_800B6CA0, 0, 0);
                p->pos.vx += D_800B6CA0;
            }
        } else {
            if (D_8009B464 & *(volatile s32 *)&D_800B6D60) {
                p->pos.vz += func_80040D2C(D_800B6CA0);
            }
            if (D_8009B466 & *(volatile s32 *)&D_800B6D60) {
                p->pos.vz -= func_80040D2C(D_800B6CA0);
            }
            if (D_8009B46A & *(volatile s32 *)&D_800B6D60) {
                p->pos.vx -= func_80040D2C(D_800B6CA0);
            }
            if (D_8009B468[0] & *(volatile s32 *)&D_800B6D60) {
                p->pos.vx += func_80040D2C(D_800B6CA0);
            }
        }
    } else {
        if ((D_8009B470 & D_800B6D64) && (D_8009B470 & *(volatile s32 *)&D_800B6D60)) {
            if (D_800B6CC8 & 8) {
                func_80076478(0x100, 0x78, D_8008827C, 2000, 800, D_800B63E8, D_800B63E8);
            }
            if (D_8009B46A & D_800B6FE8[0]) {
                func_80046394();
            }
            if (D_8009B464 & D_800B6FE8[0]) {
                func_800462F0(0, D_800B6CA0, 0);
                p->pos.vy += D_800B6CA0;
            }
            if (D_8009B466 & D_800B6FE8[0]) {
                func_800462F0(0, -D_800B6CA0, 0);
                p->pos.vy -= D_800B6CA0;
            }
        } else if (D_800B63C6 != 0) {
            if (D_8009B464 & *(volatile s32 *)&D_800B6D60) {
                p->pos.vy += D_800B6CA0;
            }
            if (D_8009B466 & *(volatile s32 *)&D_800B6D60) {
                p->pos.vy -= D_800B6CA0;
            }
            if (D_8009B46C & *(volatile s32 *)&D_800B6D60) {
                func_8003EB60(&p->pos);
            }
        } else {
            if (D_8009B464 & *(volatile s32 *)&D_800B6D60) {
                func_80025004(&D_800B6E90, &a, &p->pos, &p->pos);
            }
            if (D_8009B466 & *(volatile s32 *)&D_800B6D60) {
                func_80025004(&D_800B6E90, &b, &p->pos, &p->pos);
            }
            if (D_8009B46A & *(volatile s32 *)&D_800B6D60) {
                func_80025004(&D_800B6E90, &d, &p->pos, &p->pos);
            }
            if (D_8009B468[0] & *(volatile s32 *)&D_800B6D60) {
                func_80025004(&D_800B6E90, &c, &p->pos, &p->pos);
            }
        }
    }
    if (D_8009B47A & *(volatile s32 *)&D_800B6D60) {
        p->rot.vy += func_80040D2C(32);
    }
    if (D_8009B476 & *(volatile s32 *)&D_800B6D60) {
        p->rot.vy -= func_80040D2C(32);
    }
    if (D_8009B478 & *(volatile s32 *)&D_800B6D60) {
        p->rot.vx += func_80040D2C(16);
    }
    if (D_8009B474 & *(volatile s32 *)&D_800B6D60) {
        p->rot.vx -= func_80040D2C(16);
    }
}

INCLUDE_SDATA("asm/dh2/nonmatchings/game_3DE84", D_800B64B0);

INCLUDE_SDATA("asm/dh2/nonmatchings/game_3DE84", D_800B64B8);

INCLUDE_SDATA("asm/dh2/nonmatchings/game_3DE84", D_800B64C0);

INCLUDE_SDATA("asm/dh2/nonmatchings/game_3DE84", D_800B64C8);

void func_80042548(void) {
    Unk8003F6D0_Src *src = (Unk8003F6D0_Src *)D_800B6DE0->vals;
    Unk801F7550 *cfg = (Unk801F7550 *)D_801F7540[4]->vals;
    SVECTOR *v;
    Unk800462F0_Obj *o;

    if (D_800B63C6 == 1) {
        v = &D_800B73B8[D_800B63C8];
        v->vx = src->x;
        v->vy = src->y;
        v->vz = src->z;
        v[16].vx = src->unk18;
        v[16].vy = src->unk1A;
        v[16].vz = src->unk1C;
    }
    if (D_800B63C6 == 2 && D_800B63CC != 0) {
        o = &D_800B6E70[D_800B63C8];
        o->x = src->x;
        o->y = src->y;
        o->z = src->z;
        o->unk1A = src->unk1A;
        o->unk10 = cfg->unkC;
    }
}

void func_80042AD8(void);

void func_8004265C(void) {
    Unk801F7550 *p = (Unk801F7550 *)D_801F7540[4]->vals;

    if (D_800B6CE0 != 0) {
        D_800B6CE0 = 0;
        D_800B6F00->unk0 = 1;
        func_800735F8(0x12);
        func_80066474();
        p->unk14 = 0;
        D_800B63C6 = 0;
        D_800B63CA = 0;
        D_800B63D0 = 0;
        D_800B6EC8 = 0;
        D_800B7118 = 0;
        D_800B6AA0 = 1;
        if (D_800B6DE0->func == D_800B7350) {
            TRAP();
        } else {
            D_800B6DE0->func = func_80042AD8;
        }
    }
}

extern u16 D_8009B474;
extern u16 D_8009B478;

extern void func_8003F624(s32 n);

void func_80042728(void) {
    u16 *key;

    if (((Unk801F7550 *)D_801F7540[4]->vals)->unk0 == 0) {
        if (*(volatile s32 *)&D_800B6FEC & *(key = &D_8009B474)) {
            D_800B69F0 = 0;
        }
        if (*key & *(volatile s32 *)&D_800B6D64) {
            FntPrint("X TO SAVE %d\n", D_800B69F0);
            if (D_8009B470 & *(volatile s32 *)&D_800B6D64) {
                func_8003F530(D_800B69F0);
            }
        }
        if (D_8009B478 & *(volatile s32 *)&D_800B6D64) {
            FntPrint("A TO LOAD %d\n", D_800B69F0);
            if (D_8009B46C & *(volatile s32 *)&D_800B6D64) {
                func_8003F624(D_800B69F0);
            }
        }
        if (D_8009B46A & *(volatile s32 *)&D_800B6FEC) {
            D_800B69F0 = (D_800B69F0 + 1) % 9;
        }
        if (D_8009B468[0] & *(volatile s32 *)&D_800B6FEC) {
            D_800B69F0 = func_80025B40(D_800B69F0 - 1) % 9;
        }
    }
}

void func_80042908(idx, n)
s16 idx;
s16 n;
{
    Unk800462F0_Mesh *m;
    s16 k;

    m = &D_800B71B8[idx];
    if (n == 0) {
        k = 15;
        do {
            m->v[k].vx = 0;
            m->v[k].vy = 0;
            m->v[k].vz = 0;
            m->unk80[k].vx = 0;
            m->unk80[k].vy = 0;
            m->unk80[k].vz = 0;
            m->unk108[k] = 0;
            m->unk188[k] = 1;
            m->unk128[k] = 0;
        } while (k--);
        k = 255;
        do {
            if (D_800B6E70[k].unk14 == idx) {
                D_800B6E70[k].unk16 = 0;
            }
        } while (k--);
        m->unk1A8 = 0;
        return;
    }
    for (k = n; k < 15; k++) {
        m->v[k].vx = m->v[k + 1].vx;
        m->v[k].vy = m->v[k + 1].vy;
        m->v[k].vz = m->v[k + 1].vz;
        m->unk80[k].vx = m->unk80[k + 1].vx;
        m->unk80[k].vy = m->unk80[k + 1].vy;
        m->unk80[k].vz = m->unk80[k + 1].vz;
        m->unk108[k] = m->unk108[k + 1];
        m->unk188[k] = m->unk188[k + 1];
        m->unk128[k] = m->unk128[k + 1];
    }
    m->v[k].vx = 0;
    m->v[k].vy = 0;
    m->v[k].vz = 0;
    m->unk80[k].vx = 0;
    m->unk80[k].vy = 0;
    m->unk80[k].vz = 0;
    m->unk108[k] = 0;
    m->unk188[k] = 1;
    m->unk128[k] = 0;
}

extern s32 D_800B63B0;
extern s32 D_800B6B68;
extern s16 D_800B6EA0;
extern s16 D_800B63CC;
extern s32 D_800B6A6C;
extern s32 D_800B6C48;
extern u16 D_8009B46E;
extern u16 D_8009B472;
extern u16 D_8009B476;
extern u16 D_8009B47A;
extern u16 D_8009B47C;
extern u16 D_8009B47E;
extern u16 D_8009B480;
void func_800462B4(void);
void func_8001F744(void);
void func_800419C0(void);
void func_8001ED90();
void FntFlush();

typedef struct {
    SVECTOR unk0;
    u8 pad8[8];
    SVECTOR pos;
    SVECTOR rot;
    u8 pad20[2];
    s16 unk22;
    s16 unk24;
    s16 unk26;
} Unk80042AD8;

void func_80042AD8(void) {
    Unk80042AD8 *p = (Unk80042AD8 *)D_800B6DE0->vals;
    struct Task *t;
    s16 *hud = (s16 *)D_801F7540[4]->vals;
    s16 start;

    if (D_8009B47C & D_800B6FE8[0]) {
        p->unk26 = p->unk26 == 0;
    }
    if (D_800B63AC == 0) {
        ResetGraph(1);
        FntLoad(0, 0x100);
        FntOpen(0x18, 0x18, 0x64, 0x40, 1, 200);
        D_800B63AC = FntOpen(0x14, 0x78, 0x64, 0x58, 1, 0xA0);
        D_800B63B0 = FntOpen(D_800B70E8 - 0x140, 0x78, 0xF0, 0x58, 1, 0xA0);
    }
    FntFlush(D_800B6B68);
    if ((D_8009B472 & *(volatile s32 *)&D_800B6D60) && (D_8009B46E & *(volatile s32 *)&D_800B6D60) && (D_8009B472 & D_800B6D64) && (D_8009B46E & D_800B6FEC)) {
        func_800462B4();
    }
    if (*hud == 0) {
        if (D_8009B476 & *(volatile s32 *)&D_800B6D64) {
            p->unk0.vy += 0x40;
        }
        if (D_8009B47A & *(volatile s32 *)&D_800B6D64) {
            p->unk0.vy -= 0x40;
        }
    }
    if (*hud != 0) {
        if (!(*(volatile s32 *)&D_800B6D64 & 0xF0F0)) {
            p->unk22 = 5;
        } else if (p->unk22-- < 0) {
            p->unk22 = 0;
            *(volatile s32 *)&D_800B6D64 = 0;
        }
    }
    func_80042728();
    if (D_800B63D0 != 0) {
        func_8003F7D4(D_800B7368, 240000, 0, 0, 0xA0);
    } else {
        func_8003F7D4(D_800B7368, ((Unk800462F0_Mesh *)D_800B73B8)->unk100, 0, 0xA0, 0);
    }
    if (D_800B63C6 == 1) {
        func_8003FF64();
    }
    if (p->unk26 != 0) {
        if (D_800B6EA0 == 1) {
            D_800B6EA0 = 2;
        } else {
            D_800B6EA0 = 1;
        }
    }
    if (D_800B6EA0 != 1) {
        func_80041558();
    } else {
        func_80041558();
        func_8004110C();
    }
    func_8003FC9C();
    if ((D_8009B46E & D_800B6FE8[0]) && (D_8009B470 & *(volatile s32 *)&D_800B6D60) && D_800B63CC != 0) {
        if (D_800B63C6 == 2) {
            D_800B63CC = 0;
            D_800B63C6 = 0;
            D_800B6E70[D_800B63C8].unk16 = 0;
        }
        if (D_800B63C6 == 1) {
            func_80042908(D_800B6CF0, D_800B63C8);
            D_800B63CC = 0;
            D_800B63C6 = 0;
            D_800B63C8 = 0;
        }
    }
    if (D_8009B470 & D_800B6FE8[0]) {
        if (D_800B63C6 == 0) {
            func_8003FA60();
            func_8003F6D0();
            D_800B63CC = -1;
        } else if (D_800B63C6 == 1) {
            if (D_800B63C8 < 15) {
                ((Unk800462F0_Mesh *)D_800B73B8)->unk108[D_800B63C8] = 1;
                D_800B63C8++;
                if (((Unk800462F0_Mesh *)D_800B73B8)->unk108[D_800B63C8] != 0) {
                    p->pos.vx = D_800B73B8[D_800B63C8].vx;
                    p->pos.vy = D_800B73B8[D_800B63C8].vy;
                    p->pos.vz = D_800B73B8[D_800B63C8].vz;
                    p->rot.vx = D_800B73B8[D_800B63C8 + 16].vx;
                    p->rot.vy = D_800B73B8[D_800B63C8 + 16].vy;
                    p->rot.vz = D_800B73B8[D_800B63C8 + 16].vz;
                } else {
                    func_8003EB60(&p->pos);
                    D_800B73B8[D_800B63C8].vx = p->pos.vx;
                    D_800B73B8[D_800B63C8].vy = p->pos.vy;
                    D_800B73B8[D_800B63C8].vz = p->pos.vz;
                    D_800B73B8[D_800B63C8 + 16].vx = p->rot.vx;
                    D_800B73B8[D_800B63C8 + 16].vy = p->rot.vy;
                    D_800B73B8[D_800B63C8 + 16].vz = p->rot.vz;
                }
            }
        } else if (D_800B63C6 == 2) {
            func_800418C4();
        }
    }
    if (!(D_8009B470 & *(volatile s32 *)&D_800B6D60) && D_800B63CC != 0) {
        D_800B63CC = 0;
        D_800B63C6 = 0;
        D_800B63C8 = 0;
    }
    func_80041DD8();
    func_80042548();
    if (D_800B6B70 == 2) {
        start = D_8009B480 & D_800B6FE8[0];
    } else if (D_800B6B70 == 1) {
        start = D_8009B47E & D_800B6FE8[0];
    } else {
        start = 0;
    }
    if (start) {
        D_800B6AA0 = 3;
        func_8007307C(func_8001EC38, 3, 4);
        D_801F7540[2] = (struct Task *)func_8007307C(func_8004D31C, 3, 0x3B4);
        t = D_800B6DE0;
        *hud = 0;
        D_800B6FE8[0] = 0;
        D_800B7258[0] = 0;
        D_800B6A6C = 0;
        D_800B6C48 = 0;
        if (t->func == D_800B7350) {
            TRAP();
        } else {
            t->func = func_8004265C;
        }
    }
    if (p->unk26 == 0) {
        D_800B6E90.vy = 0;
        D_800B6E90.vx = -0x400;
        D_800B6E90.vz = 0;
        D_800B6E00.vx = p->unk0.vx;
        D_800B6E00.vy = p->unk0.vy;
        D_800B6E00.vz = p->unk0.vz;
        func_8002069C();
        func_8001F744();
        func_800419C0();
    } else {
        if ((D_8009B46C & *(volatile s32 *)&D_800B6D60) && D_800B63D0 != 0) {
            func_8003E550(D_800B73B8, D_800B7368, 1, &D_800B6E00, &D_800B6E90);
        } else {
            D_800B6E90.vx = p->rot.vx;
            D_800B6E90.vy = p->rot.vy;
            D_800B6E90.vz = p->rot.vz;
            D_800B6E00.vx = p->pos.vx;
            D_800B6E00.vy = p->pos.vy;
            D_800B6E00.vz = p->pos.vz;
        }
        D_800B6E00.vy += 0x100;
        func_8002069C();
        func_8001ED90();
    }
    func_80040844();
    func_80040BA4();
}

extern char D_800968E8[][24];

extern void FntFlush();

void func_80043368(void) {
    FntPrint(D_800B63AC, "PATH %d\n\n", D_800B6CF0);
    FntPrint(D_800B63AC, "TYPE:\n%s\n", D_800968E8[((Unk800462F0_Mesh *)D_800B73B8)->unk1A8]);
    FntFlush(D_800B63AC);
    if (D_8009B46E & *(volatile s32 *)&D_800B6FEC) {
        ((Unk800462F0_Mesh *)D_800B73B8)->unk1A8 = (((Unk800462F0_Mesh *)D_800B73B8)->unk1A8 + 1) % 9;
    }
    if (D_8009B472 & *(volatile s32 *)&D_800B6FEC) {
        if (--((Unk800462F0_Mesh *)D_800B73B8)->unk1A8 < 0) {
            ((Unk800462F0_Mesh *)D_800B73B8)->unk1A8 = 8;
        }
    }
}

typedef struct {
    char name[0x10];
    char lines[10][18];
} Unk80095620;

typedef struct {
    u8 pad0[0xE];
    s16 unkE;
} Unk800434A4_Vals;

extern Unk80095620 D_80095620[];
extern char D_800B64D0[];
extern char D_800B64D8[];
extern s16 D_800B6B40;

void func_800434A4(void) {
    Unk800434A4_Vals *v;
    s16 i;

    v = (Unk800434A4_Vals *)D_800B6DE0->vals;
    FntPrint(D_800B63AC, D_800B64D0, D_80095620[v->unkE].name);
    for (i = 0; D_80095620[v->unkE].lines[i][0] != 0; i++) {
        FntPrint(D_800B63AC, D_800B64D8, D_80095620[v->unkE].lines[i]);
    }
    D_800B6B40 = i - 2;
}

INCLUDE_SDATA("asm/dh2/nonmatchings/game_3DE84", D_800B64D0);

INCLUDE_SDATA("asm/dh2/nonmatchings/game_3DE84", D_800B64D8);

typedef struct {
    u8 pad0[0x80];
    s16 name[0x20];
} Unk800435FC;

void func_800435FC(s32 id, s16 row, s16 len) {
    s16 i;
    u16 ch;

    for (i = 0; i < len; i++) {
        ch = ((Unk800435FC *)D_800B7100)[row].name[i];
        if (((Unk800435FC *)D_800B7100)[row].name[i] == 0) {
            ((Unk800435FC *)D_800B7100)[row].name[i] = ' ';
            ch = ' ';
        }
        FntPrint(id, "%c", (u8)ch);
    }
}

typedef struct {
    u8 pad0[0xA];
    s16 top;
    s16 row;
} Unk800436BC;

typedef struct {
    s16 code[0x20];
    s16 arg[0x20];
    s16 name[0x20];
} CamScript;

extern s32 D_80094BB0[];
extern char D_80094CFC[][52];
extern char D_80094E00[][16];
extern char D_80094E60[][16];
extern char D_80095310[][16];
extern char D_80095DC8[][12];
extern char D_80095E34[][16];
extern char D_80095E84[][16];
extern char D_80095F78[][32];
extern char D_800960F8[][18];
extern char D_80096728[][20];
extern char D_80096828[][16];
extern char D_800969C0[][24];
extern char D_80096A80[][20];
extern char D_80096CBB[][26];
extern char *D_800967C8[];
extern s16 D_800B6A98;
extern s16 D_800B6B10;
extern struct Task *D_801F7550;

void func_800436BC(void) {
    Unk800436BC *d = (Unk800436BC *)D_801F7550->vals;
    s16 row = d->row;
    s16 n;
    s16 code;
    s16 val;
    s16 prev;
    s16 k;

    if (row == 0) {
        FntPrint(D_800B63B0, "CAMERA PROGRAM ");
        FntPrint(D_800B63B0, "FINAL");
        FntPrint(D_800B63B0, "\n\n");
    } else if (row == 0x7F) {
        FntPrint(D_800B63B0, "DEMO PROGRAM\n\n");
    } else {
        if (row < 100) {
            FntPrint(D_800B63B0, "0");
        }
        if (row < 10) {
            FntPrint(D_800B63B0, "0");
        }
        FntPrint(D_800B63B0, "%d ", row);
        func_800435FC(D_800B63B0, d->row, 16);
        FntPrint(D_800B63B0, "\n\n");
    }
    n = 0;
    do {
        code = ((CamScript *)D_800B7100)[d->row].code[n + d->top];
        val = ((CamScript *)D_800B7100)[d->row].arg[n + d->top];
        if ((s16)(n + (s16)(d->top + 1)) < 10) {
            FntPrint(D_800B63B0, " %d", n + 1 + d->top);
        } else {
            FntPrint(D_800B63B0, "%d", n + 1 + d->top);
        }
        if (code == 0) {
            FntPrint(D_800B63B0, " END OF CODE\n");
            break;
        }
        if (prev == 8 || prev == 9 || prev == 0x14 || prev == 0x2C) {
            FntPrint(D_800B63B0, " ->%s", D_80094E60[code]);
        } else {
            FntPrint(D_800B63B0, "%s", D_80094E60[code]);
        }
        if (code == 0x32) {
            if (val > 10) {
                val = 10;
            }
            if (val < 0) {
                val = 0;
            }
            FntPrint(D_800B63B0, " %d PERCENT\n", val * 10);
            ((CamScript *)D_800B7100)[d->row].arg[n + d->top] = val;
        } else if (code == 0x39) {
            k = val % 5;
            FntPrint(D_800B63B0, " %s\n", D_80094CFC[k]);
            ((CamScript *)D_800B7100)[d->row].arg[n + d->top] = k;
        } else if (code == 0x16) {
            FntPrint(D_800B63B0, " %s\n", D_80095310[val]);
        } else if (code == 0x1A) {
            if (val == 0) {
                val = 13;
            }
            val = (val - 1) % 13;
            FntPrint(D_800B63B0, " %d\n", D_80094BB0[val]);
            val++;
            ((CamScript *)D_800B7100)[d->row].arg[n + d->top] = val;
        } else if (code == 0x3B) {
            if (val == 0) {
                val = 4;
            }
            val = val % 5;
            FntPrint(D_800B63B0, " %s\n", D_80095E34[val]);
            ((CamScript *)D_800B7100)[d->row].arg[n + d->top] = val;
        } else if (code == 0x3A) {
            if (val == 0) {
                val = 8;
            }
            if (val == 9) {
                val = 1;
            }
            FntPrint(D_800B63B0, " %s\n", D_80095DC8[val]);
            ((CamScript *)D_800B7100)[d->row].arg[n + d->top] = val;
        } else if (code == 0x3C) {
            if (val == 0) {
                val = 1;
            }
            FntPrint(D_800B63B0, " %d secs\n", 4800 / (val * 5));
            ((CamScript *)D_800B7100)[d->row].arg[n + d->top] = val;
        } else if (code == 0x2D) {
            if (val == 0) {
                val = 6;
            }
            val = (val - 1) % 6;
            FntPrint(D_800B63B0, " %s\n", D_80094E00[val]);
            val++;
            ((CamScript *)D_800B7100)[d->row].arg[n + d->top] = val;
        } else if (code == 0x2C) {
            if (val == 0) {
                val = 3;
            }
            val = (val - 1) % 3;
            FntPrint(D_800B63B0, " %d\n", val + 1);
            val++;
            ((CamScript *)D_800B7100)[d->row].arg[n + d->top] = val;
        } else if (code == 0x5) {
            if (val == 0) {
                val = 10;
            }
            val = (val - 1) % 10;
            FntPrint(D_800B63B0, " %s\n", D_80095F78[val]);
            val++;
            ((CamScript *)D_800B7100)[d->row].arg[n + d->top] = val;
        } else if (code == 0x2A) {
            if (val == 0) {
                val = 24;
            }
            k = (val - 1) % 2;
            if (k) {
                FntPrint(D_800B63B0, " Off\n");
            } else {
                FntPrint(D_800B63B0, " On\n");
            }
            ((CamScript *)D_800B7100)[d->row].arg[n + d->top] = k + 1;
        } else if (code == 0x28) {
            if (val == 0) {
                val = 24;
            }
            val = (val - 1) % 24;
            FntPrint(D_800B63B0, " %s\n", D_80096CBB[val]);
            val++;
            ((CamScript *)D_800B7100)[d->row].arg[n + d->top] = val;
        } else if (code == 0x31 || code == 0x34 || code == 0x38) {
            FntPrint(D_800B63B0, "\n");
        } else if (code == 0x17 || code == 0x19) {
            if (val == 0) {
                val = 88;
            }
            val = (val - 1) % 88;
            FntPrint(D_800B63B0, " %s\n", D_800960F8[val]);
            val++;
            ((CamScript *)D_800B7100)[d->row].arg[n + d->top] = val;
        } else if (code == 0xC || code == 0x22) {
            if (val == 0) {
                val = 8;
            }
            val = (val - 1) % 8;
            FntPrint(D_800B63B0, " %s\n", D_800969C0[val]);
            val++;
            ((CamScript *)D_800B7100)[d->row].arg[n + d->top] = val;
        } else if (code == 0x23) {
            if (val == 0) {
                val = 24;
            }
            val = (val - 1) % 24;
            FntPrint(D_800B63B0, " %s\n", D_800967C8[val]);
            val++;
            ((CamScript *)D_800B7100)[d->row].arg[n + d->top] = val;
        } else if (code == 0x1) {
            if (val == 0) {
                val = 28;
            }
            val = (val - 1) % 28;
            FntPrint(D_800B63B0, " %s\n", D_80096A80[val]);
            val++;
            ((CamScript *)D_800B7100)[d->row].arg[n + d->top] = val;
        } else if (code == 0x21) {
            if (val == 0) {
                val = 8;
            }
            val = (val - 1) % 8;
            FntPrint(D_800B63B0, " %s\n", D_80096728[val]);
            val++;
            ((CamScript *)D_800B7100)[d->row].arg[n + d->top] = val;
        } else if (code == 0x24 || code == 0x25 || code == 0x26) {
            FntPrint(D_800B63B0, " %d\n", (val - 1) * 10);
        } else if (code == 0x42 || code == 0x43) {
            FntPrint(D_800B63B0, " %d\n", val * 128);
        } else if (code == 0x46) {
            FntPrint(D_800B63B0, " %d\n", val * 100);
        } else if (code == 0x1F || code == 0x20) {
            if (val == 0) {
                val = 14;
            }
            val = (val - 1) % 14;
            FntPrint(D_800B63B0, " %s\n", D_80095E84[val]);
            val++;
            ((CamScript *)D_800B7100)[d->row].arg[n + d->top] = val;
        } else if (code == 0x15) {
            if (val == 0) {
                val = 12;
            }
            val = (val - 1) % 12;
            FntPrint(D_800B63B0, " %s\n", D_80096828[val]);
            val++;
            ((CamScript *)D_800B7100)[d->row].arg[n + d->top] = val;
        } else if (code == 0xA) {
            if (val == -1) {
                val = 19;
            }
            k = val % 20;
            if (k == 19) {
                FntPrint(D_800B63B0, " WON\n");
            } else if (k == 18) {
                FntPrint(D_800B63B0, " DEBUG\n");
            } else {
                FntPrint(D_800B63B0, " %d\n", k);
            }
            ((CamScript *)D_800B7100)[d->row].arg[n + d->top] = k;
        } else if (code == 0x2) {
            k = val & 0xF;
            FntPrint(D_800B63B0, "%dx%d\n", (val & 3) + 1, (k >> 2) + 1);
            ((CamScript *)D_800B7100)[d->row].arg[n + d->top] = k;
        } else if (code == 0x7 || code == 0x2E) {
            if (val <= 0) {
                val = 1;
            }
            FntPrint(D_800B63B0, " %d\n", val - 1);
        } else if (code == 0x6 || code == 0x30) {
            if (val <= 0) {
                val = 0x80;
            }
            FntPrint(D_800B63B0, " %d (", val - 1);
            func_800435FC(D_800B63B0, val - 1, 8);
            FntPrint(D_800B63B0, ")\n");
        } else if (code == 0xD || code == 0x3D) {
            if (val <= 0) {
                val = 0x80;
            }
            FntPrint(D_800B63B0, " %d (", val);
            func_800435FC(D_800B63B0, val, 8);
            FntPrint(D_800B63B0, ")\n");
        } else if (code == 0x10) {
            if (val > 0) {
                FntPrint(D_800B63B0, " TO FLOOR\n");
            } else {
                FntPrint(D_800B63B0, " MOVE %d\n", val * 10);
            }
        } else if (code == 0xF || code == 0x36) {
            FntPrint(D_800B63B0, "\n");
        } else {
            FntPrint(D_800B63B0, " %d\n", val);
        }
        prev = code;
        if (code == 0) {
            break;
        }
        n++;
    } while (n < 8);
    D_800B6B10 = n;
    n = 0;
    while (((CamScript *)D_800B7100)[d->row].code[n] != 0) {
        n++;
    }
    D_800B6A98 = n;
}

typedef struct {
    u8 pad0[4];
    s16 unk4;
    u8 pad6[0xA];
    s16 unk10;
    u8 unk12;
    u8 pad13[3];
    s16 unk16;
    s16 unk18;
    u8 pad1A[2];
    s16 unk1C;
    s16 unk1E;
} Unk800446B8;

void func_800446B8(void) {
    Unk800446B8 *p = (Unk800446B8 *)D_800B6DE0->vals;
    char name[8];

    strcpy(name, D_80094C0C[p->unk10]);
    name[4] = p->unk12 + '1';
    name[5] = '\0';
    FntPrint(D_800B63AC, "CARD \n\n");
    FntPrint(D_800B63AC, D_800881E0, D_801F92B8[p->unk16]);
    FntPrint(D_800B63AC, "SAVE %s\n", name);
    if (p->unk18 == 0) {
        FntPrint(D_800B63AC, "VERIFY %s\n", name);
    } else if (p->unk18 == 1) {
        FntPrint(D_800B63AC, "VERIFIED OK\n", name);
    } else if (p->unk18 == 2) {
        FntPrint(D_800B63AC, "VERIFY FAIL\n", name);
    }
    FntPrint(D_800B63AC, "UPDATE DIR\n");
    FntPrint(D_800B63AC, "DEL %s\n", D_801F92B8[p->unk16]);
    FntPrint(D_800B63AC, "EXIT\n");
    func_80041064(0xD, p->unk4 * 8 + 0x88, 0, 0xFF, 0);
}

void func_80044844(void) {
    Unk800446B8 *p = (Unk800446B8 *)D_800B6DE0->vals;
    char name[8];

    strcpy(name, "GROUP");
    name[5] = p->unk12 + 'A';
    name[6] = '\0';
    FntPrint(D_800B63AC, "GROUPS\n\n");
    FntPrint(D_800B63AC, D_800881E0, D_801F92B8[p->unk16]);
    FntPrint(D_800B63AC, "SAVE %s\n", name);
    if (p->unk18 == 0) {
        FntPrint(D_800B63AC, "VRFY %s\n", name);
    } else if (p->unk18 == 1) {
        FntPrint(D_800B63AC, "VERIFIED OK\n", name);
    } else if (p->unk18 == 2) {
        FntPrint(D_800B63AC, "VERIFY FAIL\n", name);
    }
    FntPrint(D_800B63AC, "UPDATE DIR\n");
    FntPrint(D_800B63AC, "DEL %s\n", D_801F92B8[p->unk16]);
    FntPrint(D_800B63AC, "G START %d\n", p->unk1C);
    FntPrint(D_800B63AC, "G END   %d\n", p->unk1E);
    FntPrint(D_800B63AC, "EXIT\n");
    func_80041064(0xD, p->unk4 * 8 + 0x88, 0, 0xFF, 0);
}

INCLUDE_RODATA("asm/dh2/nonmatchings/game_3DE84", D_8008839C);

s16 D_800B656E = -1;

s16 D_800B6570 = 0;

INCLUDE_SDATA("asm/dh2/nonmatchings/game_3DE84", D_800B6572);

extern s32 D_800B63B0;
extern char D_8008839C[];

void func_80044A04(void) {
    s16 i;

    FntPrint(D_800B63B0, D_8008839C);
    for (i = 0; D_801F92B8[i][0] != 0; i++) {
        FntPrint(D_800B63B0, D_800B64D8, D_801F92B8[i]);
    }
}

typedef struct {
    u8 pad0[4];
    s16 unk4;
    s16 unk6;
    u8 pad8[4];
    s16 unkC;
    u8 padE[2];
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    u8 pad18[4];
    s16 unk1C;
    s16 unk1E;
} Unk80044E08;

void func_80044AA0(void) {
    Unk80044E08 *p = (Unk80044E08 *)D_800B6DE0->vals;
    char name[8];

    strcpy(name, D_80094C0C[p->unk10]);
    name[4] = p->unk12 + '1';
    name[5] = '\0';
    func_800446B8();
    func_80044A04();
    FntFlush(D_800B63AC);
    FntFlush(D_800B63B0);
    if (D_8009B46A & D_800B6FE8[0]) {
        if (p->unk4 == 0 || p->unk4 == 4) {
            p->unk16++;
            if (D_801F92B8[p->unk16][0] == 0) {
                p->unk16--;
            }
        } else {
            p->unk12++;
            if (p->unk12 == 4) {
                p->unk10++;
                p->unk12 = 0;
                if (p->unk10 == 8) {
                    p->unk10 = 0;
                }
            }
        }
    }
    if (D_8009B468[0] & D_800B6FE8[0]) {
        if (p->unk4 == 0 || p->unk4 == 4) {
            if (p->unk16 != 0) {
                p->unk16--;
            }
        } else {
            p->unk12--;
            if (p->unk12 < 0) {
                p->unk10--;
                p->unk12 = 0;
                if (p->unk10 == -1) {
                    p->unk10 = 7;
                }
            }
        }
    }
    if (D_8009B466 & D_800B6FE8[0]) {
        if (p->unk4 < 5) {
            p->unk4++;
        }
    }
    if (D_8009B464 & D_800B6FE8[0]) {
        if (p->unk4 > 0) {
            p->unk4--;
        }
    }
    if (D_8009B470 & D_800B6FE8[0]) {
        switch (p->unk4) {
        case 0:
            if (D_801F92B8[p->unk16][0] != 0) {
                func_8003F134(D_801F92B8[p->unk16]);
                p->unk14 = 0;
            }
            break;
        case 1:
            p->unk16 = 0;
            func_8003EE98(name);
            func_8005F2D8(0);
            break;
        case 2:
            func_8003ECAC(name);
            break;
        case 3:
            p->unk16 = 0;
            func_8005F2D8(0);
            break;
        case 4:
            if (D_801F92B8[p->unk16][0] != 0) {
                func_8005F3B0(D_801F92B8[p->unk16], 0);
                func_8005F2D8(0);
            }
            break;
        case 5:
            p->unk14 = 0;
            break;
        }
    }
}

void func_800436BC(void);
void func_8003ECAC(char *name);
void func_8005F3B0(char *name, s16 n);
void func_8005F2D8(s16 port);

void func_80044E08(void) {
    Unk80044E08 *p = (Unk80044E08 *)D_800B6DE0->vals;
    char name[8];

    strcpy(name, "GROUP");
    name[5] = p->unk12 + 'A';
    name[6] = '\0';
    func_80044844();
    if (p->unk4 != 5 && p->unk4 != 6) {
        func_80044A04();
    }
    if (p->unk4 == 5) {
        p->unk6 = 0;
        p->unkC = p->unk1C;
        func_800436BC();
    }
    if (p->unk4 == 6) {
        p->unk6 = 0;
        p->unkC = p->unk1E;
        func_800436BC();
    }
    FntFlush(D_800B63AC);
    FntFlush(D_800B63B0);
    if (D_8009B46A & D_800B6FE8[0]) {
        if (p->unk4 == 5) {
            if (p->unk1C < p->unk1E) {
                p->unk1C++;
            }
        } else if (p->unk4 == 6) {
            if (p->unk1E < 0x80) {
                p->unk1E++;
            }
        } else if (p->unk4 == 0 || p->unk4 == 3) {
            p->unk16++;
            if (D_801F92B8[p->unk16][0] == 0) {
                p->unk16--;
            }
        } else {
            p->unk12++;
            if (p->unk12 == 26) {
                p->unk12 = 0;
            }
        }
    }
    if (D_8009B468[0] & D_800B6FE8[0]) {
        if (p->unk4 == 5) {
            if (p->unk1C > 0) {
                p->unk1C--;
            }
        } else if (p->unk4 == 6) {
            if (p->unk1C < p->unk1E) {
                p->unk1E--;
            }
        } else if (p->unk4 == 0 || p->unk4 == 3) {
            if (p->unk16 != 0) {
                p->unk16--;
            }
        } else {
            p->unk12--;
            if (p->unk12 < 0) {
                p->unk12 = 25;
            }
        }
    }
    if (D_8009B466 & D_800B6FE8[0]) {
        if (p->unk4 < 7) {
            p->unk4++;
        }
    }
    if (D_8009B464 & D_800B6FE8[0]) {
        if (p->unk4 > 0) {
            p->unk4--;
        }
    }
    if (D_8009B470 & D_800B6FE8[0]) {
        switch (p->unk4) {
        case 0:
            func_8003F408(D_801F92B8[p->unk16], p->unk1C, p->unk1E);
            p->unk14 = 0;
            break;
        case 1:
            p->unk16 = 0;
            func_8003F314(name, p->unk1C, p->unk1E);
            func_8005F2D8(0);
            break;
        case 2:
            func_8003ECAC(name);
            break;
        case 3:
            p->unk16 = 0;
            func_8005F2D8(0);
            break;
        case 4:
            func_8005F3B0(D_801F92B8[p->unk16], 0);
            func_8005F2D8(0);
            break;
        case 7:
            p->unk14 = 0;
            break;
        }
    }
}

typedef struct {
    u16 r[32];
    u16 g[32];
    u16 b[32];
} Unk800451F4_Pal;

extern Unk800451F4_Pal D_800BD9B4;
extern Unk800451F4_Pal D_801F9BEC;
extern u8 D_800B63E4[];
extern u16 D_8009B476;
extern s16 D_800B6570;

s32 func_800451F4(void) {
    Unk801F7550 *d = (Unk801F7550 *)D_801F7540[4]->vals;
    Unk800451F4_Pal *pal = (Unk800451F4_Pal *)(D_800B7100 + d->unkC * 192);
    s16 i;

    if (D_8009B476 & *(volatile s32 *)&D_800B6D64) {
        func_80076478(0x100, 0x50, "A TO COPY", 0x708, 0x1F4, D_800B63E8, D_800B63E4);
        if (D_800B656E == d->unkC) {
            func_80076478(0x100, 0x61, "X TO UNDO", 0x708, 0x1F4, D_800B63E8, D_800B63E4);
        } else {
            func_80076478(0x100, 0x61, "X TO PASTE", 0x708, 0x1F4, D_800B63E8, D_800B63E4);
        }
        if (D_8009B46C & *(volatile s32 *)&D_800B6FEC) {
            i = 31;
            do {
                D_800BD9B4.r[i] = pal->r[i];
                D_800BD9B4.g[i] = pal->g[i];
                D_800BD9B4.b[i] = pal->b[i];
            } while (i--);
            D_800B6570 = 0;
            return -1;
        }
        if (D_8009B470 & *(volatile s32 *)&D_800B6FEC) {
            i = 31;
            if (D_800B656E == d->unkC) {
                do {
                    pal->r[i] = D_801F9BEC.r[i];
                    pal->g[i] = D_801F9BEC.g[i];
                    pal->b[i] = D_801F9BEC.b[i];
                    D_800B656E = -1;
                } while (i--);
            } else {
                do {
                    D_801F9BEC.r[i] = pal->r[i];
                    D_801F9BEC.g[i] = pal->g[i];
                    D_801F9BEC.b[i] = pal->b[i];
                    pal->r[i] = D_800BD9B4.r[i];
                    pal->g[i] = D_800BD9B4.g[i];
                    pal->b[i] = D_800BD9B4.b[i];
                    D_800B656E = d->unkC;
                } while (i--);
            }
        }
        return -1;
    }
    return 0;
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
    s16 unk18;
    s16 unk1A;
} Unk800454AC;

typedef struct {
    s16 op[32];
    s16 arg[32];
    s16 name[32];
} Unk800454AC_Row;

typedef struct {
    struct {
        s16 op;
        char name[16];
    } items[10];
    u8 padB4[0x10];
} Unk80095640;

extern Unk80095640 D_80095640[];
extern u8 D_80096F20[];
extern s16 D_801F9784[];
extern s16 D_800B6E48;
extern s16 D_800B6A98;
void func_80043368(void);
void func_80044AA0(void);

void func_800454AC(void) {
    Unk800454AC *p = (Unk800454AC *)D_800B6DE0->vals;
    s16 i;
    s16 row;
    s32 x;

    if (p->unk14 == 1) {
        if (D_800B6E48 != 0) {
            func_8005F00C();
            func_8005F2D8(0);
            D_800B6E48 = 0;
        }
        func_80044AA0();
        return;
    }
    if (p->unk14 == 2) {
        func_80044E08();
        return;
    }
    if (D_800B63C6 == 1) {
        func_80043368();
        return;
    }
    if ((D_8009B47E & *(volatile s32 *)&D_800B6FEC) && D_800B6F00->unk0 != 0) {
        p->unk0 = p->unk0 == 0;
    }
    if (p->unk0 == 0) {
        if (D_800B7118 == 2 || (D_800B63CC != 0 && D_800B63C6 == 2)) {
            func_800436BC();
            FntFlush(D_800B63B0);
        }
        return;
    }
    func_800434A4();
    func_800436BC();
    func_8002069C();
    FntFlush(D_800B63AC);
    FntFlush(D_800B63B0);
    if (p->unk6 == -1) {
        if (D_8009B46E & *(volatile s32 *)&D_800B6FEC) {
            if (p->unk1A != 15) {
                p->unk1A++;
            } else {
                p->unk1A = 0;
            }
        }
    } else if (D_8009B46E & *(volatile s32 *)&D_800B6FEC) {
        p->unkC = (p->unkC + 1) % 128;
    }
    if (p->unk6 == -1) {
        if (D_8009B472 & *(volatile s32 *)&D_800B6FEC) {
            if (p->unk1A != 0) {
                p->unk1A--;
            } else {
                p->unk1A = 15;
            }
        }
    } else if (D_8009B472 & *(volatile s32 *)&D_800B6FEC) {
        p->unkC--;
        if (p->unkC == -1) {
            p->unkC = 127;
        }
    }
    if ((s16)func_800451F4() != 0) {
        return;
    }
    if (D_8009B47A & *(volatile s32 *)&D_800B6D64) {
        p->unk2 = 1;
        if (D_8009B46A & *(volatile s32 *)&D_800B6FEC) {
            p->unkE++;
            if (p->unkE == 10) {
                p->unkE = 0;
            }
        }
        if (D_8009B468[0] & *(volatile s32 *)&D_800B6FEC) {
            p->unkE--;
            if (p->unkE == -1) {
                p->unkE = 9;
            }
        }
    } else {
        p->unk2 = 2;
    }
    if (p->unk6 != -1) {
        if (p->unk2 == 1) {
            func_80041064(13, p->unk4 * 8 + 0x88, 0xFF, 0, 0);
            func_80041064(D_800B70E8 - 0x147, p->unk6 * 8 + 0x88, 0x40, 0, 0);
        } else {
            func_80041064(13, p->unk4 * 8 + 0x88, 0x40, 0, 0);
            func_80041064(D_800B70E8 - 0x147, p->unk6 * 8 + 0x88, 0xFF, 0, 0);
        }
    }
    if (p->unk6 == -1) {
        x = p->unk1A * 8 - 0x120;
        func_80041064(D_800B70E8 + x, 0x70, 0xFF, 0, 0);
        if (D_8009B470 & *(volatile s32 *)&D_800B6FEC) {
            for (i = 1; D_80096F20[i] != 0; i++) {
                if (D_80096F20[i] == ((Unk800454AC_Row *)D_800B7100)[p->unkC].name[p->unk1A]) {
                    ((Unk800454AC_Row *)D_800B7100)[p->unkC].name[p->unk1A] = D_80096F20[i - 1];
                    i = 0;
                    break;
                }
            }
            if (i != 0) {
                ((Unk800454AC_Row *)D_800B7100)[p->unkC].name[p->unk1A] = '0';
            }
        }
    } else if (D_8009B46C & *(volatile s32 *)&D_800B6FEC) {
        row = p->unk6 + p->unkA;
        i = 31;
        while (i--) {
            if (((Unk800454AC_Row *)D_800B7100)[p->unkC].op[i] == 0xB || ((Unk800454AC_Row *)D_800B7100)[p->unkC].op[i] == 0xE || ((Unk800454AC_Row *)D_800B7100)[p->unkC].op[i] == 0x33 || ((Unk800454AC_Row *)D_800B7100)[p->unkC].op[i] == 0x45) {
                if (((Unk800454AC_Row *)D_800B7100)[p->unkC].arg[i] > row) {
                    ((Unk800454AC_Row *)D_800B7100)[p->unkC].arg[i]++;
                }
            }
        }
        for (i = 31; i > p->unk6 + p->unkA; i--) {
            ((Unk800454AC_Row *)D_800B7100)[p->unkC].op[i] = ((Unk800454AC_Row *)D_800B7100)[p->unkC].op[i - 1];
            ((Unk800454AC_Row *)D_800B7100)[p->unkC].arg[i] = ((Unk800454AC_Row *)D_800B7100)[p->unkC].arg[i - 1];
        }
        ((Unk800454AC_Row *)D_800B7100)[p->unkC].op[p->unk6 + p->unkA] = D_80095640[p->unkE].items[p->unk4].op;
        if (D_80095640[p->unkE].items[p->unk4].op == 0x1C) {
            ((Unk800454AC_Row *)D_800B7100)[p->unkC].arg[p->unk6 + p->unkA] = 0x52;
        } else if (D_80095640[p->unkE].items[p->unk4].op == 0x40) {
            ((Unk800454AC_Row *)D_800B7100)[p->unkC].arg[p->unk6 + p->unkA] = D_801F9784[p->unkC];
        } else {
            ((Unk800454AC_Row *)D_800B7100)[p->unkC].arg[p->unk6 + p->unkA] = 1;
        }
    }
    if ((D_8009B46A & *(volatile s32 *)&D_800B6FEC) && p->unk2 == 2) {
        ((Unk800454AC_Row *)D_800B7100)[p->unkC].arg[p->unk6 + p->unkA]++;
    }
    if ((D_8009B468[0] & *(volatile s32 *)&D_800B6FEC) && p->unk2 == 2) {
        ((Unk800454AC_Row *)D_800B7100)[p->unkC].arg[p->unk6 + p->unkA]--;
    }
    if (D_8009B464 & *(volatile s32 *)&D_800B6FEC) {
        if (p->unk2 == 1) {
            if (p->unk4 != 0) {
                p->unk4--;
            } else if (p->unk8 != 0) {
                p->unk8--;
            }
        } else if (p->unk6 > 0) {
            p->unk6--;
        } else if (p->unkA > 0) {
            p->unkA--;
        } else {
            p->unk6 = -1;
        }
    }
    if (D_8009B466 & *(volatile s32 *)&D_800B6FEC) {
        if (p->unk2 == 1) {
            if (p->unk4 < 8) {
                p->unk4++;
            } else if (p->unk8 + p->unk4 < D_800B6B40) {
                p->unk8++;
            }
        } else if (p->unk6 + p->unkA < D_800B6A98) {
            if (p->unk6 < 7) {
                p->unk6++;
            } else {
                p->unkA++;
            }
        }
    }
    if (p->unk6 == -1) {
        if (D_8009B46C & *(volatile s32 *)&D_800B6FEC) {
            for (i = 0; D_80096F20[i] != 0; i++) {
                if (D_80096F20[i] == ((Unk800454AC_Row *)D_800B7100)[p->unkC].name[p->unk1A]) {
                    ((Unk800454AC_Row *)D_800B7100)[p->unkC].name[p->unk1A] = D_80096F20[i + 1];
                    i = 0;
                    break;
                }
            }
            if (i != 0) {
                ((Unk800454AC_Row *)D_800B7100)[p->unkC].name[p->unk1A] = '0';
            }
        }
    } else if (D_8009B470 & *(volatile s32 *)&D_800B6FEC) {
        row = p->unk6 + p->unkA;
        i = 31;
        while (i--) {
            if (((Unk800454AC_Row *)D_800B7100)[p->unkC].op[i] == 0xB || ((Unk800454AC_Row *)D_800B7100)[p->unkC].op[i] == 0xE || ((Unk800454AC_Row *)D_800B7100)[p->unkC].op[i] == 0x33) {
                if (((Unk800454AC_Row *)D_800B7100)[p->unkC].arg[i] > row) {
                    ((Unk800454AC_Row *)D_800B7100)[p->unkC].arg[i]--;
                }
            }
        }
        for (i = p->unk6 + p->unkA; i < 32; i++) {
            ((Unk800454AC_Row *)D_800B7100)[p->unkC].op[i] = ((Unk800454AC_Row *)D_800B7100)[p->unkC].op[i + 1];
            ((Unk800454AC_Row *)D_800B7100)[p->unkC].arg[i] = ((Unk800454AC_Row *)D_800B7100)[p->unkC].arg[i + 1];
        }
        ((Unk800454AC_Row *)D_800B7100)[p->unkC].op[31] = 0;
    }
}

void func_800454AC(void);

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
} Unk80046224;

void func_80046224(void) {
    struct Task *t = D_800B6DE0;
    Unk80046224 *p = (Unk80046224 *)t->vals;

    p->unkE = 0;
    p->unk0 = 0;
    p->unkC = 0;
    p->unk4 = 0;
    p->unk8 = 0;
    p->unk6 = 0;
    p->unkA = 0;
    p->unk2 = 1;
    p->unk10 = D_800B7430;
    p->unk12 = 0;
    p->unk14 = 0;
    p->unk16 = 0;
    p->unk1A = 0;
    p->unk1C = 0;
    p->unk1E = 10;
    if (t->func == D_800B7350) {
        TRAP();
    } else {
        t->func = func_800454AC;
    }
}

void func_80042908(s32 a, s32 b);

void func_800462B4(void) {
    s32 i;

    for (i = 0x20; i < 0x40; i++) {
        func_80042908(i, 0);
    }
}

void func_800462F0(s32 dx, s32 dy, s32 dz) {
    s32 i, j;

    for (i = 255; i != -1; i--) {
        D_800B6E70[i].x = dx + D_800B6E70[i].x;
        D_800B6E70[i].y = dy + D_800B6E70[i].y;
        D_800B6E70[i].z = dz + D_800B6E70[i].z;
    }
    for (i = 63; i != -1; i--) {
        for (j = 15; j != -1; j--) {
            D_800B71B8[i].v[j].vx = dx + D_800B71B8[i].v[j].vx;
            D_800B71B8[i].v[j].vy = dy + D_800B71B8[i].v[j].vy;
            D_800B71B8[i].v[j].vz = dz + D_800B71B8[i].v[j].vz;
        }
    }
}

void func_80046394(void) {
    s32 i, j;
    s32 scale = 0x1800;

    for (i = 0xFF; i != -1; i--) {
        D_800B6E70[i].x = (D_800B6E70[i].x * scale) >> 12;
        D_800B6E70[i].y = (D_800B6E70[i].y * scale) >> 12;
        D_800B6E70[i].z = (D_800B6E70[i].z * scale) >> 12;
    }
    for (i = 63; i != -1; i--) {
        for (j = 15; j != -1; j--) {
            D_800B71B8[i].v[j].vx = (D_800B71B8[i].v[j].vx * scale) >> 12;
            D_800B71B8[i].v[j].vy = (D_800B71B8[i].v[j].vy * scale) >> 12;
            D_800B71B8[i].v[j].vz = (D_800B71B8[i].v[j].vz * scale) >> 12;
        }
    }
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 pad6[0xA];
    s16 unk10;
    s16 unk12;
    s16 unk14;
    u8 pad16[2];
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    u8 pad1E[8];
    s16 unk26;
} Unk80046498;

void func_80046224(void);
void func_8004265C(void);

void func_80046498(void) {
    Unk80046498 *p;

    D_800B71C0 = 0x100;
    D_800B61FC = D_8009348C;
    D_800B73D8 = 0;
    D_800B6E98 = 0;
    D_800B6B88 = 0;
    D_800B70F0 = 0;
    D_800B6DF8 = 0;
    D_800B63D0 = 0;
    D_800B7368 = 0;
    D_800B6EC8 = 0;
    D_800B7118 = 0;
    D_800B6CA0 = 0x40;
    D_800B71A8 = 0;
    p = (Unk80046498 *)D_800B6DE0->vals;
    D_800B7048[0] = 0;
    D_800B7048[1] = 1;
    p->unk0 = 0;
    p->unk4 = 0;
    p->unk2 = 0x1000;
    p->unk12 = 0;
    p->unk10 = 0;
    p->unk14 = 0;
    p->unk18 = 0;
    p->unk1A = 0;
    p->unk1C = 0;
    p->unk26 = 0;
    D_801F7540[4] = func_80072F2C(func_80046224, 0x20);
    D_800B6CF0 = 0;
    D_800B73B8 = (SVECTOR *)D_800B71B8;
    if (D_800B6F00->unk0 != 0) {
        D_801F9A56 = 0xFF;
        if (D_800B6DE0->func == D_800B7350) {
            TRAP();
        } else {
            D_800B6DE0->func = func_80042AD8;
        }
    } else {
        func_8007307C(func_8001EC38, 3, 4);
        D_801F7540[2] = (struct Task *)func_8007307C(func_8004D31C, 3, 0x3B4);
        if (D_800B6DE0->func == D_800B7350) {
            TRAP();
        } else {
            D_800B6DE0->func = func_8004265C;
        }
    }
}

s16 func_80046658(void) {
    if (D_800B7258[0] != 0) {
        return -1;
    }
    if (D_800B6B70 == 2 || D_800B6B70 == 4) {
        return D_800B725C;
    }
    return 0;
}
