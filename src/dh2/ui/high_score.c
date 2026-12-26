#include "common.h"
#include "packed_prim.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "psyq/strings.h"
#include "task.h"
#include "dh2/anim.h"
#include "dh2/dh2.h"
#include "dh2/map.h"
#include "dh2/movie.h"
#include "dh2/psyq.h"
#include "dh2/texture.h"
#include "dh2/vec.h"
#include "dh2/game_types.h"
#include "dh2/game.h"
#include "dh2/engine/cd_audio.h"
#include "dh2/engine/sound.h"
#include "dh2/engine/system.h"
#include "dh2/game_46C30.h"
#include "dh2/game_5E250.h"
#include "dh2/gfx/anim.h"
#include "dh2/gfx/matrix.h"
#include "dh2/gfx/transform.h"
#include "dh2/ui/high_score.h"
#include "dh2/ui/results.h"
#include "dh2/ui/text.h"

extern Unk8003BA6C_Task *func_8007307C(void (*fn)(), s16 flags, s16 size);

extern s16 D_800B7418;
extern s16 D_800B741C;

s16 func_80067200(SVECTOR *pos) {
    s16 dx = pos->vx - D_800B7418;
    s16 dz = pos->vz - D_800B741C;
    s16 dist = SquareRoot0(dx * dx + dz * dz);

    if (dist > 3000) {
        dist = 3000;
    }
    return 0x1000 - dist;
}

typedef struct {
    u8 pad0[0x2C];
    SVECTOR pos;
    SVECTOR rot;
    s16 unk3C;
    s16 unk3E;
    s16 unk40;
    u8 pad42[4];
    s16 unk46;
} Unk80067298;

typedef struct {
    u8 pad0[0x266];
    u8 unk266[1];
} Unk80067298_Owner;

extern s16 D_800B7108;

extern void func_800676BC();

void func_80067298(void) {
    Unk80067298 *p = (Unk80067298 *)D_800B6DE0->vals;
    s16 r = func_80067200(&p->pos);
    Unk80067298_Owner *o;
    SVECTOR v;

    if (D_801F7540[19] != NULL) {
        o = (Unk80067298_Owner *)D_801F7540[19]->vals;
        if (p->unk46-- > 0) {
            return;
        }
        v.vx = p->pos.vx;
        v.vy = p->pos.vy;
        v.vz = p->pos.vz;
        v.vy += p->unk40;
        SetRotMatrix(&D_80169F78);
        SetTransMatrix(&D_80169F78);
        func_80035A18(&v, &p->rot, r, 0, p);
        func_800676BC(&v, p->unk3E + 0x41, -0x200, D_800B7108, 0);
        p->unk40 += p->unk3C;
        p->unk3C -= 8;
        if (p->unk40 >= 0) {
            return;
        }
        func_80065430(0x4A);
        o->unk266[p->unk3E] = 0;
    }
    func_8007345C();
}

extern SVECTOR D_800B63D4;

void func_800673DC(s32 a, s16 b) {
    struct Task *t = func_80072F2C(func_80067298, 0x48);
    s16 n;

    n = a;
    if (t != NULL) {
        Unk80067298 *d = (Unk80067298 *)t->vals;

        func_80035384(d);
        func_80035448(d, 0x19, 0, 0x52, 8);
        func_80034FD8(d, (s16)a);
        d->unk46 = b;
        d->unk3C = -0x30;
        d->unk3E = n;
        d->unk40 = D_800B6E00.vy + 0x80;
        D_800B72E8.vz = 0x500;
        D_800B72E8.vy = 0;
        D_800B72E8.vx = 0;
        d->rot.vx = 0;
        d->rot.vz = 0;
        d->rot.vy = -(s16)a * 157;
        func_80024F70(&d->rot, &D_800B72E8, &D_800B63D4, &d->pos);
    }
}

extern SVECTOR D_800B63D4;

typedef struct {
    u8 pad0[0x3E];
    s16 unk3E;
    u8 pad40[2];
    s16 unk42;
    s16 unk44;
} Unk800674E8;

void func_800674E8(void) {
    Unk800674E8 *p = (Unk800674E8 *)D_800B6DE0->vals;
    SVECTOR v;

    p->unk42 -= 0x20;
    if (p->unk42 < -0x1068) {
        func_8007345C();
        return;
    }
    D_800B72E8.vz = p->unk42;
    D_800B72E8.vy = 0;
    D_800B72E8.vx = 0;
    D_800B73F8.vx = 0;
    D_800B73F8.vz = 0;
    D_800B73F8.vy = p->unk44;
    func_80024F70(&D_800B73F8, &D_800B72E8, &D_800B63D4, &v);
    SetRotMatrix(&D_80169F78);
    SetTransMatrix(&D_80169F78);
    D_800B73F8.vy += 0x800;
    func_80034FD8(p, p->unk3E);
    func_80035A18(&v, &D_800B73F8, 0xFFF, 0, p);
    func_800676BC(&v, p->unk3E + 0x41, 0x400, D_800B7108, -1);
    func_8003580C(p);
}

typedef struct {
    u8 pad0[0x3E];
    s16 unk3E;
    u8 pad40[2];
    s16 unk42;
    s16 unk44;
} Unk8006762C;

void func_800674E8(void);

void func_8006762C(s16 a, s16 b, s16 c) {
    struct Task *t = func_80072F2C(func_800674E8, 0x48);
    Unk8006762C *d;

    if (t != NULL) {
        d = (Unk8006762C *)t->vals;
        func_80035384(d);
        func_80035448(d, 7, 0, 0x52, 8);
        d->unk42 = b;
        d->unk44 = c;
        d->unk3E = a - 0x41;
    }
}

typedef struct {
    SVECTOR *v[4];
    u8 pad10[2];
    u16 tri;
} Unk800676BC_Face;

typedef struct {
    u8 pad0[0xC];
    u16 count;
    u8 padE[6];
    Unk800676BC_Face faces[1];
} Unk800676BC_Mesh;

extern SVECTOR D_8009749C[];
extern u8 D_800B6718[];
extern u8 D_800B671C[];
extern u8 D_800B6720[];
extern u8 D_800B6724[];
extern s32 D_8009B48C[];

void func_800676BC(pos, arg1, arg2, arg3, arg4)
    SVECTOR *pos;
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
    u8 grad[8][4];
    Unk800676BC_Mesh *mesh;
    Unk800676BC_Face *f;
    PackedG3 *g3;
    PackedG4 *p;
    s32 z;
    s16 id;
    s16 k;
    s32 t;

    func_80027898(&D_800B6C98, &D_801F9644);
    ApplyMatrix(&D_801F9644, &D_800B7398->unk38, &a);
    ApplyMatrix(&D_801F9644, (SVECTOR *)((u8 *)D_800B7398 + 0x58), &b);
    c.vx = pos->vx + ((a.vx + b.vx) >> 1);
    c.vy = pos->vy + ((a.vy + b.vy) >> 1);
    c.vz = pos->vz + ((a.vz + b.vz) >> 1);
    D_800B72C0.vx = c.vx - D_800B6E00.vx;
    D_800B72C0.vy = c.vy - D_800B6E00.vy;
    D_800B72C0.vz = c.vz - D_800B6E00.vz;
    ApplyMatrix(&D_80169F78, &D_800B72C0, &D_801C9980);
    func_80024C0C(&a, &b, &ang);
    ang.vy = 0xC00 - ang.vy;
    func_8002702C(&ang, &D_801F9644);
    MulMatrix2(&D_80169F78, &D_801F9644);
    SetRotMatrix(&D_801F9644);
    func_80085EA0(&D_801F9644, &D_801C9980);
    SetTransMatrix(&D_801F9644);
    if (RotNclip3(&D_8009749C[0], &D_8009749C[1], &D_8009749C[2], (s32 *)&D_800B72E8, (s32 *)&D_800B72E8,
                  (s32 *)&D_800B72E8, &D_800B6A90, &D_800B6A90, &D_800B7198) > 0) {
        return;
    }
    k = 7;
    do {
        if (arg4 != 0) {
            grad[k][0] = func_80072734(D_800B6720[0], D_800B6724[0], k * 0x249);
            grad[k][1] = func_80072734(D_800B6720[1], D_800B6724[1], k * 0x249);
            grad[k][2] = func_80072734(D_800B6720[2], D_800B6724[2], k * 0x249);
        } else {
            grad[k][0] = func_80072734(D_800B6718[0], D_800B671C[0], k * 0x249);
            grad[k][1] = func_80072734(D_800B6718[1], D_800B671C[1], k * 0x249);
            grad[k][2] = func_80072734(D_800B6718[2], D_800B671C[2], k * 0x249);
        }
    } while (k-- != 0);
    z = RotTransPers((SVECTOR *)&D_800B67D0, (s32 *)&D_800B72E8, &D_800B6A90, &D_800B7198);
    D_800B6F30 = z;
    if (z < (s16)arg3) {
        D_800B6F30 = z - 0x60;
    } else {
        D_800B6F30 = z + 0x80;
    }
    D_800B6F30 >>= 3;
    if ((u32)D_800B6F30 <= 0x400 && (u16)(id = arg1 - 0x37) < 0x24) {
        mesh = func_80072768(D_8009B48C, id);
        arg1 = mesh->count;
        f = mesh->faces;
        while (arg1-- != 0) {
            if (f->tri != 0) {
                g3 = D_800B7140;
                RotTransPers3(f->v[2], f->v[1], f->v[0], &g3->xy0, &g3->xy1, &g3->xy2, &D_800B6A90, &D_800B7198);
                if (!(D_800B7198 & 0xFFFE0000)) {
                    *(u32 *)&g3->r0 = *(u32 *)grad[f->v[2]->pad];
                    *(u32 *)&g3->r1 = *(u32 *)grad[f->v[1]->pad];
                    *(u32 *)&g3->r2 = *(u32 *)grad[f->v[0]->pad];
                    SetPolyG3(g3);
                    AddPrim(D_800B7018 + D_800B6F30, g3++);
                    D_800B7140 = g3;
                }
            } else {
                p = D_800B7140;
                RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &p->xy0, &p->xy1, &p->xy3, &p->xy2, &D_800B6A90, &D_800B7198);
                if (!(D_800B7198 & 0xFFFE0000)) {
                    *(u32 *)&p->r0 = *(u32 *)grad[f->v[3]->pad];
                    *(u32 *)&p->r1 = *(u32 *)grad[f->v[2]->pad];
                    *(u32 *)&p->r2 = *(u32 *)grad[f->v[0]->pad];
                    *(u32 *)&p->r3 = *(u32 *)grad[f->v[1]->pad];
                    SetPolyG4(p);
                    AddPrim(D_800B7018 + D_800B6F30, p++);
                    D_800B7140 = p;
                }
            }
            f++;
        }
    }
}

INCLUDE_SDATA("asm/dh2/nonmatchings/ui/high_score", D_800B6718);

INCLUDE_SDATA("asm/dh2/nonmatchings/ui/high_score", D_800B671C);

INCLUDE_SDATA("asm/dh2/nonmatchings/ui/high_score", D_800B6720);

INCLUDE_SDATA("asm/dh2/nonmatchings/ui/high_score", D_800B6724);

void func_80067CF8(u8 *col, s16 x, s16 y) {
    s32 dx = (x - D_800B7418) / 6;
    s32 dy = (y - D_800B741C) / 6;
    s32 d = SquareRoot0(dx * dx + dy * dy);
    s32 v;

    if (d > 250) {
        d = 250;
    }
    v = ((255 - d) * 3800) >> 12;
    col[0] = v;
    col[1] = v;
    col[2] = 255 - d;
}

typedef struct {
    s32 uv0;
    s32 uv1;
    u16 uv2;
    u16 unkA;
    u16 uv3;
    u16 unkE;
    u8 pad10[0x14];
    s32 uv5;
    u8 pad28[0x14];
} TexWords;

void func_80067E08(void) {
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
    p = (POLY_GT4 *)D_800B7140;
    cx = (D_800B7418 / 426) * 426;
    cz = (D_800B741C / 426) * 426;
    for (i = -6; i < 5; i++) {
        x0 = cx + i * 426;
        v[0].vx = x0;
        x1 = cx + (i + 1) * 426;
        v[1].vx = x1;
        v[2].vx = x0;
        v[3].vx = x1;
        q = p;
        for (j = -6; j < 5; j++) {
            z0 = cz + j * 426;
            v[0].vz = z0;
            v[1].vz = z0;
            z1 = cz + (j + 1) * 426;
            v[2].vz = z1;
            v[3].vz = z1;
            RotTransPers4(&v[0], &v[1], &v[2], &v[3], (s32 *)&p->x0, (s32 *)&p->x1, (s32 *)&p->x2, (s32 *)&p->x3, &D_800B6A90, &D_800B7198);
            SetPolyGT4(p);
            SetShadeTex(p, 0);
            func_80067CF8(&p->r0, v[0].vx, v[0].vz);
            func_80067CF8(&p->r1, v[1].vx, v[1].vz);
            func_80067CF8(&p->r2, v[2].vx, v[2].vz);
            func_80067CF8(&p->r3, v[3].vx, v[3].vz);
            *(s32 *)&q->u0 = ((TexWords *)D_8015EB78)[52].uv0;
            *(s32 *)&q->u1 = ((TexWords *)D_8015EB78)[52].uv5;
            *(u16 *)&q->u2 = ((TexWords *)D_8015EB78)[52].uv2;
            *(u16 *)&q->u3 = ((TexWords *)D_8015EB78)[52].uv3;
            p++;
            AddPrim(D_800B7018 + 0x3FE, q++);
        }
    }
    D_800B7140 = (void *)p;
}

typedef struct {
    u8 pad0[0x2C];
} Unk80068104_Anim;

typedef struct {
    s16 a;
    s16 b;
    u8 pad4[4];
} Unk80068104_Seg;

typedef struct {
    u8 pad0[0x34];
    Unk80068104_Anim anim0;
    u8 pad60[0x2C];
    Unk80068104_Anim anim[8];
    Unk80068104_Seg seg[8];
    s16 unk22C;
    s16 unk22E;
    u8 pad230[0x6A];
    u8 unk29A[8];
    s16 unk2A2[8];
    u16 count;
    s16 mode;
    s16 unk2B6;
    u8 pad2B8[4];
    s16 unk2BC;
} Unk80068104;

void func_80068104(void) {
    Unk80068104 *v = (Unk80068104 *)D_800B6DE0->vals;
    SVECTOR rot;
    SVECTOR p1;
    SVECTOR off = {0, 0, -0x708, 0};
    SVECTOR unused = {0, 0, 0x28, 0};
    SVECTOR p2;
    s16 fade;
    s16 dist;
    s16 i;
    Unk80068104_Anim *a;

    rot.vx = 0;
    rot.vz = 0;
    rot.vy = v->unk22C;
    off.vz = -0x834;
    func_80024F70(&rot, &off, &D_800B63D4, &D_800B72E8);
    D_800B73F8.vx = 0;
    D_800B73F8.vz = 0;
    D_800B73F8.vy = v->unk22E + rot.vy;
    dist = func_80067200(&D_800B72E8);
    if (dist < 0xC00) {
        dist = 0xC00;
    }
    func_80035A18(&D_800B72E8, &D_800B73F8, dist, 0, &v->anim0);
    off.vz = -0x708;
    if (v->unk2BC > 0x10C0) {
        fade = 0x1000 - (v->unk2B6 - 0x10C0) * 8;
        if (fade > 0x1000) {
            fade = 0x1000;
        }
    } else {
        fade = 0x1000;
    }
    i = v->count;
    while (i--) {
        rot.vy += 100;
        func_80024F70(&rot, &off, &D_800B63D4, &p1);
        D_800B72E8.vx = 0;
        D_800B72E8.vy = 0;
        D_800B72E8.vz = v->seg[i].a;
        D_800B73F8.vx = 0;
        D_800B73F8.vz = 0;
        D_800B73F8.vy = v->seg[i].b;
        func_80024F70(&D_800B73F8, &D_800B72E8, &D_800B63D4, &p2);
        v->seg[i].a = func_80025570(v->seg[i].a, v->unk2BC, 0x28);
        v->seg[i].b = func_800255BC(v->seg[i].b, rot.vy, 0x20);
        if (v->mode == 2) {
            D_800B73F8.vy = rot.vy + 0x800;
        } else {
            D_800B73F8.vy = func_80025254((Unk8002A35C *)&p1, (Unk8002A35C *)&p2);
        }
        if (func_80077398((Unk8002A35C *)&p1, (Unk8002A35C *)&p2) > 10) {
            func_8003553C((Anim *)&v->anim[i], 14, func_800353DC(14), (s16)func_800754C8(0x14) + 0x52, 8);
        } else {
            D_800B73F8.vy = rot.vy + 0x800;
            func_80035448(&v->anim[i], 0x19, 0, 0, 8);
        }
        a = &v->anim[i];
        func_8003580C((Anim *)a);
        D_800B73F8.vy = v->unk2A2[i] = func_800255BC(v->unk2A2[i], D_800B73F8.vy, 0xA0);
        dist = fade;
        func_80034FD8(a, v->unk29A[i] - 0x41);
        func_80035A18(&p2, &D_800B73F8, dist, 0, a);
        func_800676BC(&p2, v->unk29A[i], 0x400, D_800B7108, -1);
    }
}

s32 D_800B6738 = -0x1204;

s32 D_800B673C = 0x508;

s32 D_800B6740 = -0x38;

s32 D_800B6744 = -0xDC4;

s32 D_800B6748 = 0x688;

s32 D_800B674C = -0x28;

extern s32 D_800B6738;
extern s32 D_800B673C;
extern s32 D_800B6740;
extern s32 D_800B6744;
extern s32 D_800B6748;
extern s32 D_800B674C;

void func_8006851C(s16 y, s16 unused) {
    s16 vy = D_800B673C;
    s16 vz = D_800B6738;

    D_800B72E8.vx = 0;
    D_800B72E8.vz = 0;
    D_800B72E8.vy = y;
    D_800B73F8.vx = 0;
    D_800B73F8.vz = vz;
    D_800B73F8.vy = vy;
    func_80024F70(&D_800B72E8, &D_800B73F8, &D_800B63D4, &D_800B6E00);
    func_80024B8C((Unk8002A35C *)&D_800B63D4, (Unk8002A35C *)&D_800B6E00, (Unk8002A35C *)&D_800B6E90);
    D_800B6E90.vx -= D_800B6740;
    func_800863D0(D_800B70E8 / 2, D_800B71C8 / 2);
    SetFogNear(0x7D00, 0x100);
    func_800862A0(0x100);
    D_800B71C0 = 0x100;
    func_8002069C();
}

void func_8006861C(s16 y, s16 unused) {
    s16 vy = D_800B6748;
    s16 vz = D_800B6744;

    D_800B72E8.vx = 0;
    D_800B72E8.vz = 0;
    D_800B72E8.vy = y;
    D_800B73F8.vx = 0;
    D_800B73F8.vz = vz;
    D_800B73F8.vy = vy;
    func_80024F70(&D_800B72E8, &D_800B73F8, &D_800B63D4, &D_800B6E00);
    func_80024B8C((Unk8002A35C *)&D_800B63D4, (Unk8002A35C *)&D_800B6E00, (Unk8002A35C *)&D_800B6E90);
    D_800B6E90.vx -= D_800B674C;
    func_800863D0(D_800B70E8 / 2, D_800B71C8 / 2);
    SetFogNear(0x7D00, 0x100);
    func_800862A0(0x100);
    D_800B71C0 = 0x100;
    func_8002069C();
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
    Anim anim;
    u8 pad20[0xC];
} NameAnim;

typedef struct {
    s16 camAngle;
    s16 camHeight;
    u32 score;
    NameAnim letterAnim;
    NameAnim playerAnim;
    NameAnim anim2;
    u8 pad8C[0x160];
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
    s16 unk2F6;
} Unk8006871C;

extern SVECTOR D_800B6750;
extern char D_800B6758[];
extern char D_80093694[];
extern char D_800938FC[];
extern char D_80093A04[];
extern struct Task *volatile D_801F758C;
extern s16 D_800B6DC8;
extern s16 D_800B6A74;
extern s16 D_8009748C[];
void func_8006A474(void);
void func_800673DC(s32 a, s16 b);
s16 func_8006DE18(void);
s16 func_80069864(ScoreTable *t, u32 score, char *name);

void func_8006871C(void) {
    SVECTOR rot;
    SVECTOR pos = D_800B6750;
    SVECTOR v;
    SVECTOR selPos;
    s16 selAngle;
    ScoreTable *table;
    Unk8006871C *d;
    s16 sel;
    s16 i;
    s16 scale;
    s16 z;
    s16 n;
    s16 delta;
    s16 step;
    struct Task **tp;

    d = (Unk8006871C *)D_800B6DE0->vals;
    table = (ScoreTable *)&D_800B7370->maps[D_800B7370->unk1780][0xF0];
    D_800B6DC8 = func_8006DE18();
    selAngle = 0;
    sel = -1;
    if (d->unk2F6 == 0 && (D_800B6B70 == 4 || D_800B6B70 == 2)) {
        func_80076478(0x100, 0xD2, func_80078980(D_80093694), 0x400, 0x200, D_800B63E8, D_800B63E0);
    }
    if (((volatile s32 *)&D_800B6D60)[D_800B6DC8] != 0) {
        d->unk2F6 = -1;
    }
    d->timer -= D_800B639E;
    if (d->timer < 0) {
        D_801F758C = NULL;
        if (D_800B6DE0->func == D_800B7350) {
            TRAP();
        } else {
            D_800B6DE0->func = func_8006A474;
        }
        return;
    }
    tp = (struct Task **)&D_801F758C;
    *tp = D_800B6DE0;
    if ((s16)func_800622D4()) {
        if (d->state == 1) {
            d->state = 0;
            i = 25;
            do {
                d->taken[i] = 0;
            } while (i--);
            D_801F758C = NULL;
        } else if (d->state == 2) {
            *tp = NULL;
            if (D_800B6DE0->func == D_800B7350) {
                TRAP();
            } else {
                D_800B6DE0->func = func_8006A474;
            }
            return;
        } else if (d->state == 0) {
            d->pickedRadius = -0x12C0;
            d->state = 2;
            func_80035448(&d->letterAnim.anim, 7, func_800353DC(7), 0x52, 8);
            func_80065D58(1);
            if (d->length != 0) {
                d->name[d->length] = '\0';
                func_80069864(table, d->score, d->name);
            } else {
                func_80069864(table, d->score, D_800B6758);
            }
        }
    }
    if (d->state == 1) {
        func_80076478(0x100, 0x78, func_80078980(D_800938FC), 0xBB8, 0x708, D_800B63E0, D_800B63E8);
        if (d->introTimer-- < 0) {
            d->state = 0;
            func_80035448(&d->letterAnim.anim, 0x19, 0, 0, 8);
            func_80035448(&d->letterAnim.anim, 0x43, 0, 0, 8);
        }
    } else if (d->state == 2) {
        d->wheelRadius += 0x20;
        if (d->wheelRadius > 0x12C0) {
            D_801F758C = NULL;
            if (D_800B6DE0->func == D_800B7350) {
                TRAP();
            } else {
                D_800B6DE0->func = func_8006A474;
            }
        }
    } else {
        func_80076478(0x100, 0x1E, func_80078980(D_80093A04), 0xBB8, 0x400, D_800B63E0, D_800B63E8);
        func_80076EF4(0x100, 0x3C, d->timer / 90, 0x800, 0x400, D_800B63E8, D_800B63F0);
    }
    func_8003580C(&d->letterAnim.anim);
    rot.vx = 0;
    rot.vz = 0;
    D_800B639E = 2;
    if (D_8009B468[0] & ((volatile s32 *)&D_800B6D60)[D_800B6DC8]) {
        if (d->turnSpeed < 6) {
            d->turnSpeed = 6;
        } else {
            d->turnSpeed = func_80025570(d->turnSpeed, 0x20, 4);
        }
        func_8003580C(&d->playerAnim.anim);
        func_8003580C(&d->anim2.anim);
        d->playerAngle += d->turnSpeed;
        d->playerTurn = func_800255BC(d->playerTurn, 0xD90, 0x80);
        func_8003553C(&d->playerAnim.anim, 0xE, 0, 0x52, 8);
    } else if (D_8009B46A & ((volatile s32 *)&D_800B6D60)[D_800B6DC8]) {
        if (d->turnSpeed > -6) {
            d->turnSpeed = -6;
        } else {
            d->turnSpeed = func_80025570(d->turnSpeed, -0x20, 4);
        }
        d->playerAngle += d->turnSpeed;
        func_8003580C(&d->playerAnim.anim);
        func_8003580C(&d->anim2.anim);
        d->playerTurn = func_800255BC(d->playerTurn, 0x270, 0x80);
        func_8003553C(&d->playerAnim.anim, 0xE, 0, 0x52, 8);
    } else {
        d->turnSpeed = func_80025570(d->turnSpeed, 0, 8);
        d->playerAngle += d->turnSpeed;
        d->playerTurn = func_800255BC(d->playerTurn, -0x80, 0x80);
        func_8003553C(&d->playerAnim.anim, 0xC, 0, 0, 8);
        func_8003580C(&d->playerAnim.anim);
    }
    d->camHeight = func_80025570(d->camHeight, d->camHeightTarget + (s16)(abs(d->turnSpeed) * 50), 0x40);
    if (D_8009B464 & ((volatile s32 *)&D_800B6D60)[D_800B6DC8]) {
        d->camHeightTarget = func_80025570(d->camHeightTarget, 0x2000, 0x40);
    } else if (D_8009B466 & ((volatile s32 *)&D_800B6D60)[D_800B6DC8]) {
        d->camHeightTarget = func_80025570(d->camHeightTarget, 0x80, 0x40);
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
    func_8006861C(d->camAngle, d->camHeight);
    D_800B7108 = RotTransPers(&D_800B63D4, (s32 *)&v, &D_800B6A90, &D_800B7198);
    func_80067E08();
    func_80068104();
    pos.vz = d->wheelRadius;
    pos.vy = 0;
    if (d->wheelRadius > 0x10C0) {
        scale = 0x1000 - (d->wheelRadius - 0x10C0) * 8;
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
            func_80024F70(&rot, &pos, &D_800B63D4, &v);
            z = func_80067200(&v);
            if (z < 0xC00) {
                z = 0xC00;
            }
            z = (z * scale) >> 12;
            if (d->state == 0) {
                d->letterAnim.anim.time = d->letterTime[i];
            }
            func_80034FD8(&d->letterAnim.anim, i);
            func_80035A18(&v, &rot, z, 0, &d->letterAnim.anim);
            if (abs((s32)(((u16)rot.vy - (u16)d->playerAngle + 0x800) << 20) >> 20) < 0x4E) {
                sel = i;
                d->nodding[sel] = 0xFF;
                selAngle = rot.vy;
                selPos.vx = v.vx;
                selPos.vy = v.vy;
                selPos.vz = v.vz;
            }
            func_800676BC(&v, i + 0x41, d->letterScale[i], D_800B7108, sel == i);
            if (d->nodding[i] != 0) {
                if ((s16)(d->letterTime[i] = func_80025570(d->letterTime[i], (u32)func_80035420(d->letterAnim.anim.id) / 2, 0x300)) == (u32)func_80035420(d->letterAnim.anim.id) / 2) {
                    d->nodding[i] = 0;
                }
            } else {
                d->letterTime[i] = func_80025570(d->letterTime[i], 0, 0x200);
            }
        }
    } while (i--);
    if ((D_8009B470 & D_800B6FE8[D_800B6DC8]) && d->state == 0 && sel != -1 && d->length != 8) {
        rot.vy = -sel * 157;
        func_80024F70(&rot, &pos, &D_800B63D4, &v);
        D_800B6A74 = (D_800B6A74 + (s16)func_800754C8(2) + 1) % 7;
        func_80065E44(D_800B6A74 + 0x43, &v);
        d->name[d->length] = sel + 'A';
        d->pickedFacing[d->length] = selAngle;
        d->taken[sel] = 0xFF;
        d->nodding[sel] = 0;
        d->letterTime[sel] = 0;
        d->picked[d->length].angle = selAngle + 0x800;
        d->picked[d->length].dist = -0x500;
        func_800673DC(sel, 0);
        d->length++;
    }
    if ((D_8009B46E & D_800B6FE8[D_800B6DC8]) || (D_8009B46C & D_800B6FE8[D_800B6DC8]) || (D_8009B472 & D_800B6FE8[D_800B6DC8])) {
        if (d->length != 0) {
            func_80065D58(D_8009748C[D_800B7430]);
            n = --d->length;
            func_8006762C(d->name[n], d->picked[n].dist, d->picked[n].angle);
        }
    }
}

INCLUDE_SDATA("asm/dh2/nonmatchings/ui/high_score", D_800B6750);

INCLUDE_SDATA("asm/dh2/nonmatchings/ui/high_score", D_800B6758);

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
} Unk80069368;

void func_80069368(void) {
    Unk80069368 *p = (Unk80069368 *)D_800B6DE0->vals;
    SVECTOR v;
    SVECTOR rot;

    v.vz = p->unk0;
    v.vy = 0;
    v.vx = 0;
    rot.vy = p->unk2;
    rot.vx = 0;
    rot.vz = 0;
    func_80024F70(&rot, &v, &D_800B63D4, (SVECTOR *)&D_800B7418);
    p->unk0 += p->unk4;
    p->unk2 += p->unk6;
    if (p->unkC-- < 0) {
        p->unkC = func_800754C8(0x20);
        p->unkA = func_800754C8(0x80) - 0x40;
        p->unk8 = func_800754C8(0x834);
    }
    p->unk6 = func_80025570(p->unk6, p->unkA, 1);
    if (p->unk0 < p->unk8) {
        p->unk4 = func_80025570(p->unk4, 0x40, 2);
    } else {
        p->unk4 = func_80025570(p->unk4, -0x40, 2);
    }
}

void func_80069368(void);

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
} Unk80069474;

void func_80069474(void) {
    Unk80069474 *p = (Unk80069474 *)D_800B6DE0->vals;

    p->unk0 = 0;
    p->unk8 = 0x500;
    p->unk4 = 0;
    p->unk6 = 0x20;
    p->unkC = func_800754C8(0x20);
    if (D_800B6DE0->func == D_800B7350) {
        TRAP();
    } else {
        D_800B6DE0->func = func_80069368;
    }
}

extern s16 D_800B741A;

void func_800694F8(void) {
    D_800B7418 = 0;
    D_800B741A = 0;
    D_800B741C = 0;
}

typedef struct {
    s16 unk0;
    u8 pad2[0x2];
    s32 unk4;
    Unk80035384 unk8;
    Unk80035384 unk34;
    Unk80035384 unk60;
    Unk80035384 unk8C[8];
    u8 pad1EC[0x40];
    s16 unk22C;
    s16 unk22E;
    s16 unk230;
    u8 pad232[0x34];
    u8 unk266[26];
    u8 unk280[26];
    u8 pad29A[0x18];
    s16 unk2B2;
    s16 unk2B4;
    s16 unk2B6;
    s16 unk2B8;
    s16 unk2BA;
    s16 unk2BC;
    s16 unk2BE[26];
    s16 unk2F2;
    s16 unk2F4;
    s16 unk2F6;
} Unk80069518;

s16 func_80069864(ScoreTable *t, u32 score, char *name);
void func_800673DC(s32 a, s16 b);
void func_8006871C(void);
void func_8006A474(void);

void func_80069518(void) {
    s16 i;
    Unk80069518 *p = (Unk80069518 *)D_800B6DE0->vals;
    u8 *t = &D_800B7370->maps[D_800B7370->unk1780][0xF0];

    func_80023754(0xA);
    D_800B61FC = D_8009348C;
    func_8002625C();
    func_800246A8(0x200);
    D_800B6BD8 = D_800B70E8 >> 1;
    D_800B6BE0 = D_800B71C8 >> 1;
    func_800739F8();
    func_8003DC78(6);
    func_80065D58(1);
    p->unk2F4 = 3600;
    p->unk2F6 = 0;
    D_801F7540[19] = D_800B6DE0;
    func_8007307C(func_80069474, 3, 0xE);
    func_80035384(&p->unk8);
    func_80034FD8(&p->unk8, 1);
    func_80035448((Anim *)&p->unk8, 0x19, 0, 0, 8);
    func_80035448((Anim *)&p->unk8, 0x43, 0, 0, 8);
    i = 7;
    do {
        func_80035384(&p->unk8C[i]);
        func_80034FD8(&p->unk8C[i], 1);
        func_80035448((Anim *)&p->unk8C[i], 0x19, 0, 0x52, 8);
        func_80035448((Anim *)&p->unk8, 0x43, 0, 0, 8);
    } while (i--);
    func_80035384(&p->unk34);
    func_80034FD8(&p->unk34, 0);
    func_80035448((Anim *)&p->unk34, 7, func_800353DC(7), 0x52, 8);
    p->unk22E = -0x80;
    p->unk2BC = -0x708;
    p->unk2F2 = 0x5D0;
    p->unk2B6 = 0x500;
    p->unk2B4 = 1;
    p->unk2B8 = 0x1A;
    p->unk2BA = 0x3C;
    p->unk2B2 = 0;
    p->unk230 = 0;
    p->unk4 = D_800B6A6C;
    p->unk22C = p->unk0;
    if (func_80069864((ScoreTable *)t, p->unk4, NULL)) {
        i = 25;
        do {
            p->unk266[i] = 0xFF;
            p->unk2BE[i] = 0;
            p->unk280[i] = 0;
            func_800673DC(i, i * 3);
        } while (i--);
        if (D_800B6DE0->func == D_800B7350) {
            TRAP();
        } else {
            D_800B6DE0->func = func_8006871C;
        }
        func_8006871C();
    } else {
        if (D_800B6DE0->func == D_800B7350) {
            TRAP();
        } else {
            D_800B6DE0->func = func_8006A474;
        }
        func_8006A474();
    }
}

s16 func_80069864(ScoreTable *t, u32 score, char *name) {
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

void func_800699F4(ScoreTable *t, s16 time) {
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

    tbl = D_800982E4;
    i = 0;
    prev = 0;
    rank = 1;
    y0 = func_80072734(0x38, 0x10E, time);
    h = (s16)func_80072734(0x400, 0x1FA0, time);
    cur = t->head;
    sy = (h * 0x800) >> 12;
    n = 0;
    sy2 = sy;
loop:
    // FAKE: one pass per row; the extra loop level only sets the register order (y, cur, t)
    while (1) {
        a = i * 17 + D_800B6CC8;
        top[0] = ((tbl[(a * 16) & 0xFF0] * 127) >> 12) + 127;
        top[1] = ((tbl[(a * 19) & 0xFFF] * 127) >> 12) + 127;
        b = (i + 1) * 17 + D_800B6CC8;
        top[2] = ((tbl[(a * 6) & 0xFFE] * 127) >> 12) + 127;
        bottom[0] = ((tbl[(b * 16) & 0xFF0] * 127) >> 12) + 127;
        bottom[1] = ((tbl[(b * 19) & 0xFFF] * 127) >> 12) + 127;
        bottom[2] = ((tbl[(b * 6) & 0xFFE] * 127) >> 12) + 127;
        y = y0 + ((h * i << 6) >> 12);
        e = &t->e[cur];
        if (prev != e->score) {
            func_80076EF4(0x32, y, rank, 0xBB8, sy, top, bottom);
            prev = e->score;
            func_80076E28(0x94, y, prev, 0x658, sy, top, bottom, 10);
            rank++;
        }
        if (cur == t->last && (D_800B6CC8 & 8)) {
            func_80076478(0x160, y, e->name, 0xC00, sy, D_800B63E0, D_800B6394);
        } else {
            func_80076478(0x160, y, t->e[cur].name, 0xC00, sy2, top, bottom);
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
} Unk80069DC4;

extern RECT D_800B6760;
extern char D_800939F4[];
extern volatile s32 D_800B6FB0[];
extern s32 D_800B6FB4;

extern void func_8006A434(void);

void func_80069DC4(void) {
    Unk80069DC4 *d = (Unk80069DC4 *)D_800B6DE0->vals;
    RECT unused = D_800B6760;
    ScoreTable *t = (ScoreTable *)&D_800B7370->maps[D_800B7370->unk1780][0xF0];
    s16 y;
    s32 dy;
    s32 x;

    D_800B73C8 = 8;
    if ((s16)func_800622D4() != 0 || d->unk14-- < 0) {
        if (D_800B72A0 == 4) {
            if (D_800B7370->maps[D_800B7370->unk1780][2] == 100
                && D_800B7370->maps[D_800B7370->unk1780][0xC] == D_800B7370->maps[D_800B7370->unk1780][2]
                && D_800B7370->maps[D_800B7370->unk1780][0x16] == D_800B7370->maps[D_800B7370->unk1780][0xC]) {
                D_800B6AA0 = 9;
                return;
            }
            D_800B72A0 = 1;
        }
        if (D_800B6FB0[0] != 0 || D_800B6FB4 != 0) {
            D_800B7370->unk178E = 0;
        }
        if (D_800B7370->unk178E != 0) {
            D_800B6AA0 = 9;
        } else {
            D_800B6AA0 = 2;
        }
        D_800B6D38 = 0;
        D_800B6B08 = 6;
        func_800735F8(2);
        t->last = -1;
        func_8007345C();
        return;
    }
    D_800B73C8 = 9;
    D_800B639E = 3;
    if (d->unk12-- < 0 && d->unk10 != 0) {
        func_8006A434();
        d->unk12 = 2;
        d->unk10--;
    }
    func_80076478(0x100, 0x18, func_80078980(D_800939F4), 0xBB8, 0x578, D_800B6400, D_800B63E8);
    func_800699F4(t, d->unk4);
    d->unk4 = func_80025570(d->unk4, 0, 0x40);
    func_8006851C(d->unk0, d->unk2);
    D_800B73C8 = 10;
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
        d->unkA = func_800754C8(60) + 30;
        d->unk6 = func_800754C8(3048) + 200;
        d->unkE = 0;
    }
    D_800B73C8 = 11;
    func_80067E08();
    D_800B73C8 = 12;
    func_80063A00();
    D_800B73C8 = 13;
}

INCLUDE_SDATA("asm/dh2/nonmatchings/ui/high_score", D_800B6760);

typedef struct {
    s16 unk0;
    s16 unk2;
    u8 pad4[0xE];
} Unk80096104;

extern Unk80096104 D_80096104[];

typedef struct {
    u8 pad0[0x1A8];
    Anim anim;
    u8 pad1C8[0xC];
    s16 unk1D4;
    u8 pad1D6[2];
    s16 unk1D8;
} Unk8006A1CC;

void func_8006A1CC(Unk8006A1CC *p) {
    s16 r = func_800754C8(0x57);

    func_8003553C(&p->anim, D_80096104[r].unk0, 0, 0x52, 0x10);
    func_8004FBEC((Unk8004FBEC *)p, D_80096104[r - 1].unk2);
    p->unk1D4 = 0;
    p->unk1D8 = 0;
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
    u8 pad3C[0x16C];
    Anim anim;
    u8 pad1C8[0x38];
    s32 unk200;
} Unk8006A268;

void func_8006A268(Unk80061844 *obj) {
    Unk8006A268 *p = (Unk8006A268 *)obj;

    D_800B72E8.vx = 0;
    D_800B72E8.vz = 0;
    D_800B72E8.vy = func_800754C8(0x1000);
    D_800B73F8.vx = 0;
    D_800B73F8.vz = 0xAF0;
    D_800B73F8.vy = 0;
    func_80024F70(&D_800B72E8, &D_800B73F8, &D_800B63D4, (SVECTOR *)p);
    p->rot.vx = 0;
    p->rot.vz = 0;
    p->rot.vy = D_800B72E8.vy + 0x800;
    p->unk200 = 0;
    func_80035384(&p->anim);
    func_80035448(&p->anim, D_80096104[0].unk0, 0, 0x52, 0x10);
    func_80034DF4(&p->anim, (s16)func_800754C8(20));
    func_8006A1CC(p);
}

void func_8006A350(void) {
    Unk80054100 *p = (Unk80054100 *)D_800B6DE0->vals;
    s16 scale = 0x1000;
    s16 d = func_80077398((Unk8002A35C *)p, (Unk8002A35C *)&D_800B63D4);

    if (d > 0x9F0) {
        scale = 0x1000 - (d - 0x9F0) * 16;
        if (scale < 0) {
            scale = 0;
        }
    }
    func_80035A18(p, p->unk34, scale, 0, p->unk1A8);
    func_80053404(p);
    if ((s16)func_8003580C(p->unk1A8)) {
        func_8006A1CC(p);
    }
    if (d > 0xAF1) {
        func_8006A268(p);
    }
}

extern void func_8006A268(Unk80061844 *obj);
extern void func_8006A350(void);

void func_8006A434(void) {
    Unk8003BA6C_Task *task;

    task = func_8007307C(func_8006A350, 3, 0x2a0);
    if (task != NULL) {
        func_8006A268((Unk80061844 *)task->data);
    }
}

void func_80069DC4(void);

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
} Unk8006A474;

void func_8006A474(void) {
    Unk8006A474 *p = (Unk8006A474 *)D_800B6DE0->vals;

    D_800B73C8 = 7;
    D_800B6AA0 = 2;
    p->unk4 = 0x1000;
    p->unkA = 30;
    p->unk6 = 0x5D0;
    p->unkC = 0;
    p->unk14 = 300;
    p->unk10 = 6;
    p->unk12 = 30;
    if (D_800B7238 == 2) {
        func_8003DE20();
    }
    if (D_800B6DE0->func == D_800B7350) {
        TRAP();
    } else {
        D_800B6DE0->func = func_80069DC4;
    }
    func_80069DC4();
}

INCLUDE_DATA("asm/dh2/nonmatchings/ui/high_score", D_8009748C);

INCLUDE_DATA("asm/dh2/nonmatchings/ui/high_score", D_8009749C);
