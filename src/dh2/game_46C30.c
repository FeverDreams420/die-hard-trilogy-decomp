#include "common.h"
#include "packed_prim.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "task.h"
#include "dh2/anim.h"
#include "dh2/dh2.h"
#include "dh2/map.h"
#include "dh2/movie.h"
#include "dh2/projectile.h"
#include "dh2/psyq.h"
#include "dh2/texture.h"
#include "dh2/unk_801F7544.h"
#include "dh2/unk_801F7548.h"
#include "dh2/vec.h"
#include "dh2/game_types.h"
#include "dh2/game.h"
#include "dh2/effect/particle.h"
#include "dh2/engine/cd_audio.h"
#include "dh2/engine/system.h"
#include "dh2/game_3DE84.h"
#include "dh2/game_46C30.h"
#include "dh2/game_5E250.h"
#include "dh2/gfx/anim.h"
#include "dh2/gfx/flat_poly.h"
#include "dh2/level/level_setup.h"
#include "dh2/ui/menu.h"
#include "dh2/ui/results.h"
#include "dh2/ui/text.h"

extern char D_80093874[];
extern char D_80093888[];
extern u16 D_80096F78[];
extern u8 D_800B63EC[];
extern u8 D_800B6424[];
extern s16 D_800B6A74;
extern s16 D_800B6BF0;
extern s16 D_800B6D28;
extern s32 D_800B6E50;
extern void *D_800B7268;
extern s16 D_800B6C90;

void func_80046FE0(s16 *box, s32 a, s32 b, s32 c);
s32 func_8004F238(SVECTOR *a, VECTOR *b);
extern s32 func_8004FAC4(void);
void func_80054C68(void);
void func_80055A30(void);
void func_80055ED4(SVECTOR *pos, SVECTOR *dir, u16 type);
void func_80058E94(void);
void func_80059118(SVECTOR *pos, u8 type, s16 flag, struct Task *t);
s32 func_80020030(Unk80020030_Prim *p, SVECTOR *pos, SVECTOR *ang);
extern Unk8003BA6C_Task *func_8007307C(void (*fn)(), s16 flags, s16 size);

s16 D_800B6574 = 0;

INCLUDE_SDATA("asm/dh2/nonmatchings/game_46C30", D_800B6576);

void func_80046C30(pos, id, z, shade)
SVECTOR *pos;
s16 id;
s16 z;
s16 shade;
{
    SPRT *p = D_800B7140;
    DR_MODE *m;
    s16 c = shade;

    if ((u8 *)p - D_800B70A8 > 0xD807) {
        return;
    }
    p->x0 = pos->vx - 16;
    p->y0 = pos->vy - 16;
    p->h = p->w = 32;
    p->u0 = D_8015EB78[id].u0;
    p->v0 = D_8015EB78[id].v0;
    SetSprt(p);
    if (shade < 0) {
        p->clut = D_8015EB78[id].clut1;
        SetSemiTrans(p, 1);
        SetShadeTex(p, 0);
        p->r0 = -c;
        p->g0 = -c;
        p->b0 = -c;
    } else if (shade == 0xFF) {
        p->clut = D_8015EB78[id].clut1;
        SetShadeTex(p, 1);
    } else {
        p->clut = D_8015EB78[id].clut;
        SetShadeTex(p, 0);
        p->r0 = c;
        p->g0 = c;
        p->b0 = c;
    }
    AddPrim(D_800B7018 + z, p++);
    m = (DR_MODE *)p;
    if (c < 0) {
        SetDrawMode(m, 1, 1, D_8015EB78[id].tpage2, 0);
    } else {
        SetDrawMode(m, 1, 1, D_8015EB78[id].tpage0, 0);
    }
    AddPrim(D_800B7018 + z, m++);
    D_800B7140 = m;
}

void func_80046E68(s16 *xy, s16 idx, s16 z, u8 *col) {
    SPRT *p = D_800B7140;
    SPRT *start = p;

    if ((u8 *)p - D_800B70A8 > 0xD807) {
        return;
    }
    p->x0 = xy[0] - 16;
    p->y0 = xy[1] - 16;
    p->w = 32;
    p->h = 32;
    p->u0 = D_8015EB78[idx].u0;
    p->v0 = D_8015EB78[idx].v0;
    SetSprt(p);
    p->clut = D_8015EB78[idx].clut;
    SetShadeTex(p, 0);
    p->r0 = col[0];
    p->g0 = col[1];
    p->b0 = col[2];
    p++;
    AddPrim(D_800B7018 + z, start);
    SetDrawMode(p, 1, 1, D_8015EB78[idx].tpage0, NULL);
    AddPrim(D_800B7018 + z, p);
    D_800B7140 = (u8 *)p + 0xC;
}

void func_80046FE0(box, r, g, b)
    s16 *box;
    u8 r;
    u8 g;
    u8 b;
{
    LINE_F2 *p = D_800B7140;
    LINE_F2 *first = p;

    if ((u8 *)p - D_800B70A8 < 0xD7C0) {
        p->x0 = box[0];
        p->y0 = box[1];
        p->x1 = box[2];
        p->y1 = box[1];
        SetLineF2(p);
        p->r0 = r;
        p->g0 = g;
        p->b0 = b;
        p++;
        AddPrim(D_800B7018 + 5, first);
        p->x0 = box[2];
        p->y0 = box[1];
        p->x1 = box[2];
        p->y1 = box[3];
        SetLineF2(p);
        p->r0 = r;
        p->g0 = g;
        p->b0 = b;
        AddPrim(D_800B7018 + 5, p);
        p++;
        p->x0 = box[2];
        p->y0 = box[3];
        p->x1 = box[0];
        p->y1 = box[3];
        SetLineF2(p);
        p->r0 = r;
        p->g0 = g;
        p->b0 = b;
        AddPrim(D_800B7018 + 5, p);
        p++;
        p->x0 = box[0];
        p->y0 = box[3];
        p->x1 = box[0];
        p->y1 = box[1];
        SetLineF2(p);
        p->r0 = r;
        p->g0 = g;
        p->b0 = b;
        AddPrim(D_800B7018 + 5, p++);
        D_800B7140 = p;
    }
}

extern s16 D_800B6574;
extern s16 D_800B6C80;

void func_800471B4(void) {
    Unk8002A35C b;
    Unk8002A35C a;
    Unk801F7548 *p;
    Unk80047968 *obj;
    struct Task *t;
    s16 id;
    s16 best;
    s16 found;
    s16 i;
    s16 d;
    s16 flag;
    s16 step;

    id = 0;
    best = 0x7FFF;
    found = 0;
    if ((u32)D_801F7540[2] >= 8) {
        p = (Unk801F7548 *)D_801F7540[2]->vals;
        if (D_800B6B70 == 4) {
            a.x = p->unk390;
            a.z = p->unk392;
        } else {
            a.x = p->unk1C >> 8;
            a.z = p->unk20 >> 8;
        }
        if (D_800B6C80 != 0) {
            p->unk34 = func_80025570(p->unk34, 0x100, D_800B6574 * D_800B639E);
            return;
        }
        i = p->unk38;
        while (i--) {
            t = p->unk3C[i];
            if (t->id == p->unk5C[i]) {
                D_800B7268 = t->vals;
                D_800B6E50 = (s32)p->unk17C[i];
                obj = (Unk80047968 *)p->unk3C[i]->vals;
                if (obj->unk288 == 2 && found == 0) {
                    found = -1;
                    best = 0x7FFF;
                }
                if (found == 0 || obj->unk288 == 2) {
                    b.x = obj->unk1C;
                    b.z = obj->unk1E;
                    d = func_80077398(&a, &b);
                    if (d < best) {
                        best = d;
                        id = obj->unk20;
                    }
                }
            }
        }
        b.x = p->unk1C >> 8;
        b.z = p->unk20 >> 8;
        if (best < 0x40) {
            flag = -1;
            step = (0x40 - best) / 8;
        } else if (best < 0x80) {
            flag = 0;
            step = (best - 0x40) / 4;
        } else {
            flag = 0;
            step = 0x10;
        }
        D_800B6574 = func_80025570(D_800B6574, step, 4);
        if (flag) {
            if (id > 5000) {
                id = 5000;
            }
            id = (id << 10) / 5000;
            if (id < 0x100) {
                id = 0x100;
            }
            p->unk34 = func_80025570(p->unk34, id, D_800B6574 * D_800B639E);
        } else {
            p->unk34 = func_80025570(p->unk34, 0x100, D_800B6574 * D_800B639E);
        }
    }
}

typedef struct {
    u8 pad0[0x1C];
    s32 unk1C;
    s32 unk20;
} Unk800474F0_T;

extern void *D_801F9AA4[];
extern u8 D_800B6588[];
extern u8 D_800B658C[];

void func_800474F0(SVECTOR *pos, s16 a, s16 b, s16 c, s32 d) {
    SVECTOR v;
    DVECTOR sxy;
    Unk800474F0_T *cam;
    s16 n = 2;
    s32 i;
    s32 z;
    s32 s;
    s16 k = d;

    if ((u32)D_801F7540[2] < 8) {
        return;
    }
    cam = (Unk800474F0_T *)D_801F7540[2]->vals;
    if (k < 0) {
        k = 0;
    }
    SetRotMatrix(&D_80169F78);
    SetTransMatrix(&D_80169F78);
    i = a;
    if (i >= 0x1000) {
        i = 0x1000;
        n = 1;
    }
    while (n--) {
        if (i > 0x1000) {
            return;
        }
        if (i > 0) {
            v.vx = func_80072734(D_800B6E00.vx, pos->vx, i);
            v.vy = func_80072734(D_800B6E00.vy, pos->vy, i);
            v.vz = func_80072734(D_800B6E00.vz, pos->vz, i);
            RotTrans(&v, &D_801F6C7C, &D_800B7198);
            if ((u32)(D_801F6C7C.vz - 0x100) > 0x3F00) {
                return;
            }
            z = RotTransPers(&v, (s32 *)&sxy, &D_800B6A90, &D_800B7198);
            D_800B6F30 = z - 0x48;
            if (D_800B7198 & ~0x1FFF) {
                return;
            }
            if (D_800B6F30 > 0x20) {
                if (c != 0) {
                    D_800B6F30 = z - 0x88;
                    if (D_800B6F30 < 0x20) {
                        D_800B6F30 = 0x20;
                    }
                }
                D_800B72E8.vx = 0;
                D_800B72E8.vy = 0;
                if (n & 1) {
                    D_800B72E8.vz = (u16)D_800B6CC8 * 16;
                } else {
                    D_800B72E8.vz = -(u16)D_800B6CC8 * 16;
                }
                s = D_800B71C0 * b / D_800B6F30;
                if (s < 0x200) {
                    s = 0x200;
                }
                if (s > 0x800) {
                    s = 0x800;
                }
                SquareRoot0(((cam->unk1C >> 8) - sxy.vx) * ((cam->unk1C >> 8) - sxy.vx) + ((cam->unk20 >> 8) - sxy.vy) * ((cam->unk20 >> 8) - sxy.vy));
                if (c != 0) {
                    D_800B72E8.vz = D_800B6CC8 * 16;
                    func_8005D82C(D_801F9AA4[0], sxy.vx, sxy.vy, &D_800B72E8, s, D_800B6588, D_800B658C, D_800B6F30);
                    s = s * 3600 >> 12;
                    D_800B72E8.vz = -D_800B6CC8 * 16;
                    func_8005D82C(D_801F9AA4[0], sxy.vx, sxy.vy, &D_800B72E8, s, D_800B658C, D_800B6588, D_800B6F30);
                } else {
                    D_800B72E8.vz = func_80072734(0x400, 0, k);
                    func_8005D82C(D_801F9AA4[0], sxy.vx, sxy.vy, &D_800B72E8, s, D_800B6394, D_800B63E8, D_800B6F30);
                    D_800B72E8.vz = func_80072734(0x400, 0x800, k);
                    func_8005D82C(D_801F9AA4[1], sxy.vx, sxy.vy, &D_800B72E8, s, D_800B63E8, D_800B6394, D_800B6F30);
                }
            }
        }
        i += 0x200;
    }
}

INCLUDE_SDATA("asm/dh2/nonmatchings/game_46C30", D_800B6588);

INCLUDE_SDATA("asm/dh2/nonmatchings/game_46C30", D_800B658C);

void func_80047968(s16 *box, s16 mode) {
    Unk801F7548 *d;
    Unk80047968 *o;
    struct Task *t;
    s16 i;

    if ((u32)D_801F7540[2] < 8) {
        return;
    }
    d = (Unk801F7548 *)D_801F7540[2]->vals;
    i = d->unk36;
    while (i--) {
        t = d->unk17C[i];
        if (t->id != d->unk1DC[i]) {
            continue;
        }
        D_800B6E50 = (s32)t;
        D_800B7268 = d->unk17C[i]->vals;
        if ((u32)D_800B7268 > 0x80200000 || (s32)D_800B7268 >= 0) {
            continue;
        }
        o = (Unk80047968 *)d->unk17C[i]->vals;
        if (o->unk20 < box[4] || box[5] < o->unk20 || o->unk1C < box[0] || box[2] < o->unk1C || o->unk1E < box[1] || box[3] < o->unk1E) {
            continue;
        }
        if (D_801F9A56 != 0) {
            func_80046FE0(box, 0, 0xFF, 0);
        }
        o->unk11 = 1;
        o->unk10 = 2;
        if (mode == 3) {
            o->unk12 = 1;
        } else if (mode == 2) {
            o->unk12 = 0xFF;
        } else {
            o->unk12 = 0;
        }
    }
}

typedef struct {
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
} Unk80047B48_Box;

typedef struct {
    u8 pad0[0x10];
    VECTOR unk10;
    s16 unk20;
    u8 pad22[0x14];
    u16 unk36;
    u8 pad38[0x54];
    Unk80047B48_Box unk8C[24];
    s16 unk14C[24];
    struct Task *unk17C[24];
    s32 unk1DC[24];
    struct Unk80047B48_Q *unk23C;
    s32 unk240;
    s32 unk244;
    struct Unk80047B48_Q *unk248;
    u8 pad24C[0x13E];
    s16 unk38A;
    u8 pad38C[0x18];
    struct Task *unk3A4;
    struct Task *unk3A8;
} Unk80047B48_T;

typedef struct Unk80047B48_Q {
    u8 pad0[0x10];
    u8 unk10;
} Unk80047B48_Q;

void func_80047B48(s16 *pt) {
    SVECTOR unused;
    Unk80047B48_T *p;
    Unk80047B48_Q *q;
    s16 i;
    s16 d;
    s16 best = 0x4000;
    s16 second = 0x7D00;

    if ((u32)D_801F7540[2] < 8) {
        return;
    }
    p = (Unk80047B48_T *)D_801F7540[2]->vals;
    i = p->unk36;
    p->unk23C = NULL;
    p->unk3A4 = NULL;
    p->unk248 = NULL;
    p->unk3A8 = NULL;
    p->unk38A = 0;
    while (i--) {
        if (p->unk17C[i]->id == p->unk1DC[i]) {
            D_800B6E50 = (s32)p->unk17C[i];
            D_800B7268 = p->unk17C[i]->vals;
            if ((u32)D_800B7268 > 0x80200000 || (s32)D_800B7268 >= 0) {
                return;
            }
            q = (Unk80047B48_Q *)p->unk17C[i]->vals;
            q->unk10 = 0;
            if (pt[0] >= p->unk8C[i].x0 && pt[0] <= p->unk8C[i].x1 && pt[1] >= p->unk8C[i].y0 && pt[1] <= p->unk8C[i].y1) {
                p->unk38A = -1;
                q->unk10 = 1;
                d = p->unk14C[i];
                if (d < best) {
                    p->unk248 = p->unk23C;
                    second = best;
                    best = p->unk14C[i];
                    p->unk23C = q;
                    p->unk3A4 = p->unk17C[i];
                } else if (d < second) {
                    p->unk248 = q;
                    second = d;
                    p->unk3A8 = p->unk17C[i];
                }
            }
        }
    }
    p->unk240 = func_8004F238(&D_800B6E00, &p->unk10);
    if (p->unk240 != 0) {
        p->unk244 = p->unk240;
        func_8003E6F4((Unk8004D4A0 *)p->unk240, &D_800B7408);
        if ((s16)(func_80025634(&D_800B6E00, &D_800B7408) + 0x100) < best) {
            p->unk23C = NULL;
            p->unk3A4 = NULL;
        }
    }
    if (D_801F9A56 != 0) {
        i = p->unk36;
        while (i--) {
            q = (Unk80047B48_Q *)p->unk17C[i]->vals;
            if (p->unk17C[i]->id == p->unk1DC[i]) {
                if (q == p->unk23C) {
                    func_80046FE0(&p->unk8C[i].x0, 0xFF, 0, 0);
                } else if (q->unk10 == 0) {
                    func_80046FE0(&p->unk8C[i].x0, 0, 0, 0);
                } else if (q->unk10 == 1) {
                    func_80046FE0(&p->unk8C[i].x0, 0, 0, 200);
                }
            }
        }
    }
}

void func_80055298();

void func_80047E50(s32 *obj) {
    s16 i;
    s16 j;

    func_8006576C(obj[0]);
    for (i = 0; i < 0x1000; i += 0x800) {
        for (j = 0; j < 0x1000; j += 0x400) {
            func_80055298(obj, i, i + 0x800, j, j + 0x400);
        }
    }
}

void func_80056E74(SVECTOR *a, SVECTOR *b, s16 c);

void func_80047EF8(SVECTOR **v, void *obj) {
    func_80024914(v[0], v[1], v[2], &D_800B73F8);
    func_80056E74(obj, &D_800B73F8, -1);
}

void func_80047F4C(void *arg0) {
    func_8003E6F4(arg0, &D_800B72E8);
    func_80033D4C(&D_800B72E8);
}

typedef struct {
    SVECTOR *v[3];
    s32 pad;
    u16 unk10;
} Unk80047F84;

void func_800565F0();
void func_800577F8();

void func_80047F84(Unk80047F84 *a, void *obj) {
    func_80024914(a->v[0], a->v[1], a->v[2], &D_800B73F8);
    if ((s16)func_800754C8(2)) {
        func_80056E74((SVECTOR *)obj, &D_800B73F8, 0);
        func_8006684C((s16)func_800754C8(2) + 0x3A, obj);
    }
    if ((s16)func_800754C8(2)) {
        func_80065E44(0x39, obj);
        func_80055ED4(obj, &D_800B73F8, a->unk10);
    }
    if ((s16)func_800754C8(2)) {
        func_800565F0(obj);
    }
    func_800577F8(obj, a);
}

func_80048064(p, obj)
Unk80048064 *p;
void *obj;
{
    switch ((s16)(p->type & 0x7F)) {
    case 12:
        break;
    case 24:
    case 25:
        func_80047F4C(p);
        break;
    case 26:
        func_80047EF8(p, obj);
        break;
    case 27:
    case 43:
        func_80047E50(p);
        break;
    case 31:
        func_80047EF8(p, obj);
        p->type = (p->type & 0xFF80) + (func_800754C8(2) + 0x20);
        break;
    case 34:
        func_80047EF8(p, obj);
        p->type = (p->type & 0xFF80) + 0x23;
        break;
    case 36:
        func_80047F4C(p);
        p->type = (p->type & 0xFF80) + 0x25;
        break;
    case 38:
        func_8005E6F4(p);
        break;
    }
}

typedef struct {
    u8 pad0[0x10];
    u16 tile;
    u16 code;
} Unk8004816C_Cell;

typedef struct {
    u8 pad0[2];
    u16 cur;
    u8 pad4[2];
    u16 base;
} Unk8004816C_Anim;

extern u16 D_800BD63C;
extern u16 D_800BD640;
extern Unk8004816C_Cell *D_800BD648;
extern Unk8004816C_Anim *D_800BD650;

void func_8004816C(void) {
    Unk8004816C_Cell *c;
    Unk8004816C_Anim *a;
    s16 n;
    u32 t;
    u32 k;

    n = D_800BD63C;
    c = D_800BD648;
    while (n--) {
        t = c->tile / 60U;
        k = t >> 6;
        if (k >= 4 && k < 8) {
            c->tile = (t & ~0x20) * 60;
        } else if (k >= 8 && k < 10) {
            c->tile = (t & ~0x30) * 60;
        }
        if ((c->code & 0x7F) == 0x20) {
            c->code = (c->code & 0xFF80) + 0x1F;
        }
        if ((c->code & 0x7F) == 0x21) {
            c->code = (c->code & 0xFF80) + 0x1F;
        }
        if ((c->code & 0x7F) == 0x23) {
            c->code = (c->code & 0xFF80) + 0x22;
        }
        if ((c->code & 0x7F) == 0x25) {
            c->code = (c->code & 0xFF80) + 0x24;
        }
        c++;
    }
    n = D_800BD640;
    a = D_800BD650;
    while (n--) {
        a->cur = a->base;
        a++;
    }
}

// NON_MATCHING: register choice, 6 instructions
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh2/nonmatchings/game_46C30", func_800482BC);
#else
extern s16 D_800B7280;
void func_80058338();

s16 func_800482BC(u16 a, Unk80047F84 *obj) {
    s32 low = a & 0x3F;
    s16 r;
    s32 t;

    switch (a >> 6) {
    case 4:
        if (low < 0x20) {
            D_800B7280 = -1;
            return a | 0x20;
        }
        break;
    case 5:
        if (low < 0x20) {
            D_800B7280 = -1;
            return a | 0x20;
        }
        break;
    case 6:
        if (low < 0x20) {
            D_800B7280 = -1;
            return a | 0x20;
        }
        break;
    case 7:
        if (low < 0x20) {
            D_800B7280 = -1;
            func_80058338((void *)obj);
            return a | 0x20;
        }
        break;
    case 8:
        if (low < 0x10) {
            D_800B7280 = -1;
            r = func_800754C8(3);
            return a + r * 16 + 0x10;
        }
        break;
    case 9:
        if (low < 0x30) {
            t = a += 0x10;
            if ((t & 0x30) == 0x30) {
                D_800B7280 = -1;
                return a;
            }
        }
        break;
    }
    D_800B7280 = 0;
    return a;
}
#endif

#ifndef NON_MATCHING
INCLUDE_RODATA("asm/dh2/nonmatchings/game_46C30", jtbl_80088488);
#endif

INCLUDE_RODATA("asm/dh2/nonmatchings/game_46C30", D_800884A0);

INCLUDE_RODATA("asm/dh2/nonmatchings/game_46C30", D_800884AC);

INCLUDE_RODATA("asm/dh2/nonmatchings/game_46C30", D_800884B8);

INCLUDE_RODATA("asm/dh2/nonmatchings/game_46C30", D_800884C8);

extern s16 D_800B7280;

s16 func_800482BC(u16 a, Unk80047F84 *obj);

void func_80048414(Unk80047F84 *o) {
    SVECTOR v;
    Unk801F7548 *s;
    s32 k;
    s32 t;

    if (D_801F7540[2] == NULL) {
        return;
    }
    s = (Unk801F7548 *)D_801F7540[2]->vals;
    func_8003E6F4((Unk8004D4A0 *)o, &D_800B7408);
    k = func_80025634(&D_800B6E00, &D_800B7408);
    v.vx = s->unk10.vx;
    v.vy = s->unk10.vy;
    v.vz = s->unk10.vz;
    func_80025860(&v);
    v.vx = D_800B6E00.vx + ((v.vx * k) >> 12);
    v.vy = D_800B6E00.vy + ((v.vy * k) >> 12);
    v.vz = D_800B6E00.vz + ((v.vz * k) >> 12);
    t = func_800482BC(o->unk10 / 60U, o) * 60;
    if (D_800B7280 != 0) {
        func_80048064(o, &v);
    }
    func_80047F84(o, &v);
    o->unk10 = t;
}

typedef struct {
    u8 pad0[0x10];
    s16 unk10;
    s16 unk12;
    s16 unk14;
    u8 pad16[0x226];
    SVECTOR *unk23C;
    s32 unk240;
    u8 pad244[0x160];
    struct Task *unk3A4;
} Unk80048584_T;

typedef struct {
    u8 pad0[0x24];
    s16 unk24;
    u8 pad26[4];
    s16 unk2A;
} Unk80048584;

void func_80048584(Unk80048584 *o) {
    SVECTOR a;
    SVECTOR b;
    SVECTOR rot;
    SVECTOR off = { -200, -100, 200 };
    SVECTOR vel;
    SVECTOR v = { 0, 0, 80 };
    Unk80048584_T *t;
    s32 d;

    if ((u32)D_801F7540[2] < 8) {
        return;
    }
    t = (Unk80048584_T *)D_801F7540[2]->vals;
    D_800B72E8.vx = 0;
    D_800B72E8.vz = 0;
    D_800B72E8.vy = -D_800B6E92;
    switch (o->unk24) {
    case 4:
        break;
    case 2:
        off.vx = 200;
        break;
    }
    if (o->unk24 != 4) {
        o->unk2A = 1;
    }
    off.vx = -160;
    func_80024F70(&D_800B72E8, &off, &D_800B6E00, &a);
    if (t->unk23C != NULL) {
        d = func_80025634(&a, t->unk23C);
    } else if (t->unk240 != 0) {
        func_8003E6F4((Unk8004D4A0 *)t->unk240, &D_800B72E8);
        d = func_80025634(&a, &D_800B72E8);
    } else {
        d = 0x2000;
    }
    D_800B72E8.vx = t->unk10;
    D_800B72E8.vy = t->unk12;
    D_800B72E8.vz = t->unk14;
    func_80025860(&D_800B72E8);
    b.vx = D_800B6E00.vx + ((D_800B72E8.vx * d) >> 12);
    b.vy = D_800B6E00.vy + ((D_800B72E8.vy * d) >> 12);
    b.vz = D_800B6E00.vz + ((D_800B72E8.vz * d) >> 12);
    func_80024B8C((Unk8002A35C *)&b, (Unk8002A35C *)&a, (Unk8002A35C *)&rot);
    if (o->unk24 == 4) {
        if (o->unk2A == 3) {
            func_800618D0(&a, &rot, t->unk3A4, t->unk240, d);
        } else {
            func_800621F0((Unk8002A35C *)&b);
        }
        return;
    }
    switch (o->unk2A) {
    case 1:
        func_80025004(&rot, &v, (SVECTOR *)&D_800B67D0, &vel);
        func_80060AEC(&a, &vel, t->unk3A4, t->unk240, d, -1, 0);
        break;
    case 3:
        func_800618D0(&a, &rot, t->unk3A4, t->unk240, d);
        break;
    }
}

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u8 pad6[0x2E];
    SVECTOR unk34;
    s16 unk3C;
    u8 pad3E[0x1A6];
    s16 dx;
    s16 dy;
    s16 dz;
} Unk8004EB78;

typedef struct {
    s16 x, y, z;
    u8 pad6[0xA];
    u8 unk10;
    u8 unk11;
    u8 unk12;
    u8 pad13[0x2B];
    u8 unk3E;
    u8 unk3F;
} Unk80048880_Obj;

typedef struct {
    u8 pad0[0x10];
    s16 unk10;
    s16 unk12;
    s16 unk14;
    u8 pad16[0x226];
    Unk80048880_Obj *unk23C;
    Unk80047F84 *unk240;
    u8 pad244[4];
    Unk80048880_Obj *unk248;
} Unk80048880_T;

typedef struct {
    u8 pad0[0x24];
    s16 unk24;
    u8 pad26[2];
    u8 unk28;
    u8 pad29;
    s16 unk2A;
} Unk80048880;

s32 func_8004EB78(Unk8004EB78 *o);
void func_80057AB0();

void func_80048880(Unk80048880 *o) {
    SVECTOR unused[5];
    SVECTOR v = { -200, -100, 0 };
    VECTOR unused2;
    Unk80048880_T *t;
    s32 len;

    if ((u32)D_801F7540[2] < 8) {
        return;
    }
    t = (Unk80048880_T *)D_801F7540[2]->vals;
    if (o->unk2A != 0 || o->unk24 == 4) {
        func_80048584(o);
        return;
    }
    if (t->unk23C != NULL) {
        if (t->unk23C->unk3E != 0) {
            if ((s16)func_8004EB78((Unk8004EB78 *)t->unk23C)) {
                func_8006684C((s16)func_800754C8(2) + 0x3A, t->unk23C);
                t->unk23C->unk10 = 2;
                t->unk23C->unk11 = o->unk28;
                t->unk23C->unk12 = 0;
            } else if (t->unk248 != NULL) {
                t->unk248->unk10 = 2;
                t->unk248->unk11 = o->unk28;
                t->unk248->unk12 = 0;
            }
        } else {
            t->unk23C->unk10 = 2;
            t->unk23C->unk11 = o->unk28;
            t->unk23C->unk12 = 0;
        }
        if (t->unk240 != NULL && t->unk23C->unk3F != 0) {
            func_8003E6F4((Unk8004D4A0 *)t->unk240, &D_800B7408);
            len = func_80025634(&D_800B6E00, &D_800B7408);
            D_800B72E8.vx = t->unk10;
            D_800B72E8.vy = t->unk12;
            D_800B72E8.vz = t->unk14;
            func_80025860(&D_800B72E8);
            D_800B72E8.vx = D_800B6E00.vx + ((D_800B72E8.vx * len) >> 12);
            D_800B72E8.vy = D_800B6E00.vy + ((D_800B72E8.vy * len) >> 12);
            D_800B72E8.vz = D_800B6E00.vz + ((D_800B72E8.vz * len) >> 12);
            func_80024914(t->unk240->v[0], t->unk240->v[1], t->unk240->v[2], &D_800B73F8);
            func_80057AB0(&D_800B72E8, t->unk240);
        }
    } else if (t->unk240 != NULL) {
        func_80048414(t->unk240);
    }
}

void func_80048D40();

void func_80048B34(p, w, h, depth, id)
void *p;
s16 w;
s16 h;
s16 depth;
s16 id; {
    VECTOR v;
    s16 box[6];
    s16 k;
    s16 hw;
    s16 hh;
    s16 hd;
    s32 x, y, dx, dy;

    SetRotMatrix(&D_80169F78);
    SetTransMatrix(&D_80169F78);
    RotTrans((SVECTOR *)p, &v, &D_800B6A90);
    if (v.vz <= 0x20) {
        return;
    }
    k = (D_800B71C0 << 16) / v.vz;
    hw = -w / 2;
    hh = -h / 2;
    x = ((hw + v.vx) * k) >> 16;
    y = ((hh + v.vy) * k) >> 16;
    dx = (w * k) >> 16;
    dy = (h * k) >> 16;
    box[4] = v.vz - depth / 2;
    box[5] = v.vz + depth / 2;
    box[0] = D_800B70E8 / 2 + x;
    box[2] = box[0] + dx;
    box[1] = D_800B71C8 / 2 + y;
    box[3] = box[1] + dy;
    func_80048D40(box, id);
    if (D_801F9A56) {
        func_80046FE0(box, 0xFF, 0xFF, 0xFF);
    }
}

void func_80048D40(Unk80048D40_Ent *src, s32 id) {
    Unk801F7548 *p;
    s16 n;

    if ((u32)D_801F7540[2] >= 8) {
        p = (Unk801F7548 *)D_801F7540[2]->vals;
        n = p->unk2CA;
        if (n != 12) {
            p->unk2CC[n].unk0 = src->unk0;
            p->unk2CC[n].unk2 = src->unk2;
            p->unk2CC[n].unk4 = src->unk4;
            p->unk2CC[n].unk6 = src->unk6;
            p->unk2CC[n].unkA = src->unkA;
            p->unk2CC[n].unk8 = src->unk8;
            p->unk35C[n] = id;
            p->unk2CA++;
        }
    }
}

void func_80048DEC(void) {
    Unk801F7548 *p;
    s16 n;

    if ((u32)D_801F7540[2] >= 8) {
        p = (Unk801F7548 *)D_801F7540[2]->vals;
        n = p->unk38;
        if (n != 8) {
            p->unk3C[n] = D_800B6DE0;
            p->unk5C[p->unk38++] = D_800B6DE0->id;
        }
    }
}

typedef struct {
    SVECTOR pos;
    u8 pad8[0xC];
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    u8 pad22[2];
    SVECTOR unk24;
    u8 pad2C[0x12];
    u8 unk3E;
    u8 unk3F;
    u8 pad40[0x246];
    u8 unk286;
} Unk80048E64;

extern MATRIX D_801F77C8;
extern Unk800B7398 *D_800B7398;

void func_80048E64(void) {
    Unk80048E64 *p = (Unk80048E64 *)D_800B6DE0->vals;
    Unk801F7548 *w;
    VECTOR v;
    SVECTOR xy;
    s16 *box;
    s32 scale;
    s16 n;
    s16 dx;
    s16 dy;
    s16 x0;
    s16 x1;

    if ((u32)D_801F7540[2] < 8) {
        return;
    }
    if (p->unk18 == 0) {
        return;
    }
    if (p == NULL) {
        return;
    }
    p->unk24.vx = p->pos.vx;
    p->unk24.vz = p->pos.vz;
    if (p->unk3F != 0) {
        PushMatrix();
        ApplyMatrix(&D_801F77C8, &D_800B7398->unk60, &D_801C9980);
        p->unk24.vy = p->pos.vy + D_801C9980.vy;
        p->unk24.vx = p->pos.vx + D_801C9980.vx;
        p->unk24.vz = p->pos.vz + D_801C9980.vz;
        PopMatrix();
    } else {
        p->unk24.vy = p->pos.vy;
    }
    w = (Unk801F7548 *)D_801F7540[2]->vals;
    if ((s16)w->unk36 == 24) {
        return;
    }
    RotTrans((SVECTOR *)&D_800B67D0, &v, &D_800B6A90);
    if (v.vz < 0x20) {
        return;
    }
    if (v.vz > 0x7FFF) {
        return;
    }
    w->unk17C[(s16)w->unk36] = D_800B6DE0;
    w->unk1DC[(s16)w->unk36] = D_800B6DE0->id;
    w->unk14C[(s16)w->unk36] = v.vz;
    n = w->unk36++;
    scale = (w->unk34 << 16) / v.vz;
    box = w->unk8C[n];
    if (D_800B6B70 == 4) {
        if (p->unk3E != 0) {
            if (p->unk286 != 6 && p->unk3F != 0) {
                dx = 0;
                dy = 0;
            } else {
                dx = 4;
                dy = 4;
            }
        } else {
            dx = 8;
            dy = 8;
        }
    } else {
        if (p->unk3E == 0) {
            dx = 8;
            dy = 8;
        } else if (p->unk286 != 6 && p->unk3F != 0) {
            dx = 0;
            dy = 0;
        } else {
            dx = 4;
            dy = 4;
        }
    }
    x0 = p->unk14 * scale >> 16;
    x1 = p->unk18 * scale >> 16;
    if (p->unk3F != 0) {
        RotTransPers(&D_800B7398->unk68, (s32 *)&xy, &D_800B6A90, &D_800B7198);
        box[2] = x1 + (box[0] = x0 + xy.vx - dx) + dx * 2;
        box[3] = (box[1] = xy.vy + (p->unk16 * scale >> 16) - dy) + (p->unk1A * scale >> 16) + dy * 2;
    } else {
        RotTransPers((SVECTOR *)&D_800B67D0, (s32 *)&xy, &D_800B6A90, &D_800B7198);
        box[0] = x0 + xy.vx - dx;
        box[1] = xy.vy + (p->unk16 * scale >> 16) - dy;
        box[2] = x1 + box[0] + dx * 2;
        box[3] = box[1] + (p->unk1A * scale >> 16) + dy * 2;
    }
    p->unk1C = (box[0] + box[2]) >> 1;
    p->unk1E = (box[1] + box[3]) >> 1;
    p->unk20 = v.vz;
}

void func_800492A8(s16 *pos, s16 idx, s16 size) {
    POLY_FT4 *p;
    u16 *tex;

    if ((u8 *)D_800B7140 - D_800B70A8 <= 0xD7D7) {
        p = (POLY_FT4 *)D_800B6B90;
        p->x0 = pos[0] - size;
        p->x1 = size + pos[0];
        p->x2 = pos[0] - size;
        p->x3 = size + pos[0];
        p->y0 = pos[1] - size;
        p->y1 = pos[1] - size;
        p->y2 = size + pos[1];
        p->y3 = size + pos[1];
        tex = (u16 *)((u8 *)D_8015EB78 + idx * 60);
        *(u32 *)&p->u0 = *(u32 *)tex;
        *(u32 *)&p->u1 = *(u32 *)(tex + 18);
        *(u16 *)&p->u2 = tex[4];
        *(u16 *)&p->u3 = tex[6];
        D_800B6B90 = (PackedFT4 *)(p + 1);
        AddPrim(D_800B7018 + 20, p);
    }
}

void func_800493CC(s16 *pos, s16 idx, s16 size) {
    POLY_FT4 *p = D_800B7140;
    POLY_FT4 *prim = p;
    u16 *tex;

    if ((u8 *)p - D_800B70A8 <= 0xD7D7) {
        p->x0 = pos[0] - size;
        p->x1 = size + pos[0];
        p->x2 = pos[0] - size;
        p->x3 = size + pos[0];
        p->y0 = pos[1] - size;
        p->y1 = pos[1] - size;
        p->y2 = size + pos[1];
        p->y3 = size + pos[1];
        tex = (u16 *)((u8 *)D_8015EB78 + idx * 60);
        *(u32 *)&p->u0 = *(u32 *)tex;
        *(u32 *)&p->u1 = *(u32 *)(tex + 18);
        *(u16 *)&p->u2 = tex[4];
        *(u16 *)&p->u3 = tex[6];
        SetPolyFT4(p);
        SetShadeTex(p, 1);
        SetSemiTrans(p, 1);
        p++;
        AddPrim(D_800B7018 + 20, prim);
        D_800B7140 = p;
    }
}

void func_80049518(s16 *pos, s16 idx, s16 z, s16 size, s16 ang) {
    POLY_FT4 *p;
    u16 *tex;
    s32 c = (D_800982E4[(ang + 0x9CA) & 0xFFF] * size) >> 12;
    s32 s = (D_800982E4[(ang + 0xDCA) & 0xFFF] * size) >> 12;

    p = (POLY_FT4 *)D_800B6B90;
    if ((u8 *)p - D_800B6B28 > 0x162D7) {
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
    tex = (u16 *)((u8 *)D_8015EB78 + idx * 60);
    *(u32 *)&p->u0 = *(u32 *)tex;
    *(u32 *)&p->u1 = *(u32 *)(tex + 18);
    *(u16 *)&p->u2 = tex[4];
    *(u16 *)&p->u3 = tex[6];
    D_800B6B90 = (PackedFT4 *)(p + 1);
    AddPrim(D_800B7018 + z, p);
}

void func_800496B0(s16 *pos, s16 tex, s16 z, s16 size, s16 ang) {
    s32 c = (D_800982E4[(ang + 0x9CA) & 0xFFF] * size) >> 12;
    s32 s = (D_800982E4[(ang + 0xDCA) & 0xFFF] * size) >> 12;
    POLY_FT4 *p = D_800B7140;
    POLY_FT4 *prim = p;
    u16 *t;

    if ((u8 *)p - D_800B70A8 > 0xD7D7) {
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
    t = (u16 *)&D_8015EB78[tex];
    *(u32 *)&p->u0 = *(u32 *)t;
    *(u32 *)&p->u1 = *(u32 *)(t + 18);
    *(u16 *)&p->u2 = t[4];
    *(u16 *)&p->u3 = t[6];
    SetPolyFT4(p);
    SetShadeTex(p, 1);
    SetSemiTrans(p, 0);
    p->r0 = 0x20;
    p->g0 = 0x20;
    p->b0 = 0x20;
    p++;
    AddPrim(D_800B7018 + z, prim);
    D_800B7140 = p;
}

typedef struct {
    u32 uv0;
    u32 uv1;
    u16 uv2;
    u16 unkA;
    u16 uv3;
    u16 unkE;
    u8 pad10[0x10];
    u32 uv1b;
    u32 uv1c;
    u8 pad28[0x14];
} TexWords;

// NON_MATCHING: order of the frame byte load and registers of the scaled sines
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh2/nonmatchings/game_46C30", func_80049888);
#else
typedef struct {
    s32 x;
    s32 y;
    u8 pad8[8];
    s32 velX;
    s32 velY;
    u8 pad18[8];
    s16 ang;
    s16 spin;
    s16 frame;
    s16 step;
    s16 unk28;
} Unk80049888;

void func_80049888(void) {
    Unk80049888 *d = (Unk80049888 *)D_800B6DE0->vals;
    POLY_FT4 *prim = D_800B7140;
    SVECTOR p;
    s16 c = D_800982E4[(d->ang + 0xDCA) & 0xFFF] * 3 >> 11;
    s16 s = D_800982E4[(d->ang + 0x9CA) & 0xFFF] * 3 >> 11;
    s16 s2 = s * 2;
    s16 c2 = c * 2;
    s16 f;
    s32 n;
    s16 v;
    TexWords *t;

    if ((u8 *)prim - D_800B70A8 > 0xD7D7) {
        func_8007345C();
        return;
    }
    p.vx = d->x >> 8;
    p.vy = d->y >> 8;
    v = d->frame >> 8;
    n = v / 2 + 0x20;
    d->frame += d->step;
    if (d->frame < 0) {
        d->frame += 0x1100;
    } else if (d->frame >= 0x1100) {
        d->frame -= 0x1100;
    }
    f = v;
    prim->x0 = p.vx - s - c2;
    prim->y0 = s2 + (p.vy - c);
    prim->x1 = s + p.vx - c2;
    prim->y1 = s2 + (c + p.vy);
    prim->x2 = c2 + (p.vx - s);
    prim->y2 = p.vy - c - s2;
    prim->x3 = c2 + (s + p.vx);
    prim->y3 = c + p.vy - s2;
    t = &((TexWords *)D_8015EB78)[n];
    *(u32 *)&prim->u0 = t->uv0;
    *(u32 *)&prim->u1 = t->uv1c;
    *(u16 *)&prim->u2 = t->uv2;
    *(u16 *)&prim->u3 = t->uv3;
    SetPolyFT4(prim);
    if (d->unk28 != 0) {
        SetShadeTex(prim, 0);
        prim->r0 = 0xA0;
        prim->g0 = 0x74;
        prim->b0 = 0x74;
    } else {
        SetShadeTex(prim, 1);
    }
    if (f & 1) {
        prim->u0 += 0x10;
        prim->u2 += 0x10;
    } else {
        prim->u1 += 0xF0;
        prim->u3 += 0xF0;
    }
    AddPrim(D_800B7018 + 5, prim++);
    D_800B7140 = prim;
    d->x += D_800B639E * d->velX;
    d->y += D_800B639E * d->velY;
    d->ang += d->spin;
    d->velY += D_800B639E * 96;
    if (d->y > 0xDC00) {
        func_8007345C();
    }
}
#endif

typedef struct {
    s16 unk0;
    u8 pad2[0x28];
} Unk80097032;

extern Unk80097032 D_80097032[];

void func_80049BBC(s16 id) {
    if (id == 2) {
        D_8015EB3C.unk0 = 0xDAC;
        D_8015EB3C.unk6 = func_800754C8(50) + 0x3A2;
    } else {
        D_8015EB3C.unk0 = 0x200;
        D_8015EB3C.unk6 = func_800754C8(50) + 0x406;
    }
    if (id == 4) {
        func_80065C10(0x3E);
        D_800B6C60[0] = 0x29;
        D_800B6C60[1] = 0x1A;
        func_80072F2C(func_800655BC, 0);
    } else {
        func_80065C10(D_80097032[id].unk0);
    }
}

typedef struct {
    u8 pad0[0x2C];
    s16 unk2C;
} Unk80049C9C;

void func_80049C9C(Unk80049C9C *p) {
    if (p->unk2C == 2) {
        D_8015EB3C.unk0 = 0xDAC;
        D_8015EB3C.unk6 = func_800754C8(50) + 0x3A2;
        D_8015EB3C.unk4 = 0xFFF;
        D_8015EB3C.unk2 = 0;
        D_8015EB3C.unk8 = D_80097032[2].unk0 + 1;
        func_80066B70(&D_8015EB3C, 0);
    } else {
        func_80065C10(D_80097032[p->unk2C].unk0 + 2);
    }
}

typedef struct {
    u8 pad0[0x24];
    s16 unk24;
} Unk80049D50;

void func_80049D50(Unk80049D50 *p) {
    if (p->unk24 == 2) {
        D_8015EB3C.unk0 = 0xDAC;
        D_8015EB3C.unk6 = func_800754C8(50) + 0x3A2;
        D_8015EB3C.unk4 = 0xFFF;
        D_8015EB3C.unk2 = 0;
        D_8015EB3C.unk8 = D_80097032[2].unk0 + 1;
        func_80066B70(&D_8015EB3C, 0);
    } else {
        func_80065C10(D_80097032[p->unk24].unk0 + 1);
    }
}

typedef struct {
    u8 pad0[2];
    s16 unk2;
    u8 pad4[2];
    s16 unk6;
    s16 unk8;
    s16 unkA;
    u8 padC[0x10];
    s16 unk1C;
    s16 unk1E;
    u8 pad20[4];
    s16 unk24;
    u8 pad26[4];
    s16 unk2A;
} Unk80049E04_Src;

typedef struct {
    s32 unk0;
    s32 unk4;
    u8 pad8[8];
    s32 unk10;
    s32 unk14;
    u8 pad18[8];
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
    s16 unk28;
} Unk80049E04;

void func_80049888(void);

void func_80049E04(Unk80049E04_Src *src, s16 flip) {
    Unk8003BA6C_Task *t;
    Unk80049E04 *p;

    t = func_8007307C(func_80049888, 0x10, 0x2C);
    if (t != NULL) {
        p = (Unk80049E04 *)t->data;
        p->unk0 = src->unk8 << 8;
        if (flip) {
            p->unk0 += 0x800;
        }
        p->unk4 = (src->unkA - 9) << 8;
        p->unk10 = (s16)func_800754C8(0x200) - 0x100;
        p->unk14 = -1500 - (s16)func_800754C8(0x200);
        p->unk20 = 0;
        p->unk22 = func_800754C8(0x80) - 0x40;
        p->unk24 = 15;
        p->unk26 = func_800754C8(0x40) + 0x80;
        if (src->unk2A == 1) {
            p->unk28 = -1;
        } else {
            p->unk28 = 0;
        }
        if ((s16)func_800754C8(2)) {
            p->unk26 = -p->unk26;
        }
    }
}

typedef struct {
    u8 pad0[0x388];
    s16 unk388;
} Unk80049F28_Obj;

extern char D_800B6314[];

void func_80049F28(Unk80049F28_Obj *o) {
    Color4 c1;
    Color4 c2;
    s16 s;
    s16 k;

    s = ABS(D_800982E4[(o->unk388 + 0x400) & 0xFFF]);
    c1.c[0] = func_80072734(0xFF, 0xC8, s);
    c1.c[1] = func_80072734(0xFF, 0x28, s);
    c1.c[2] = func_80072734(0xFF, 0x28, s);
    c2.c[0] = func_80072734(0xFF, 0xC8, s);
    c2.c[1] = func_80072734(0xFF, 0, s);
    c2.c[2] = func_80072734(0xFF, 0, s);
    k = ABS(D_800982E4[o->unk388 & 0xFFF] * 1500) >> 12;
    func_80076478(0x100, 0x78, func_80078980(D_800B6314), 0xFA0, k, c1.c, c2.c);
    o->unk388 = func_80025570(o->unk388, 0, D_800B639E * 48);
}

typedef struct {
    u8 pad0[0x388];
    s16 unk388;
    u8 pad38A[0x22];
    s16 unk3AC;
} Unk8004A0A8;

typedef struct {
    u16 unk0;
    u8 pad2[0x28];
} Unk80097034;

extern Unk80097034 D_80097034[];
extern s16 D_800B6C20;

s16 func_8004A0A8(s16 hit, Unk80049E04_Src *o) {
    Unk8004A0A8 *p = (Unk8004A0A8 *)D_800B6DE0->vals;

    if (p->unk3AC > 0 || hit == 0) {
        return 0;
    }
    if (o->unk1E == 2) {
        if (o->unk6 != 0) {
            func_80048880(o);
            func_80049BBC(o->unk24);
            p->unk3AC += D_80097034[o->unk24].unk0;
            D_800B6C20 = -1;
            func_80049E04(o, o->unk6 & 1);
            o->unk6--;
            return -1;
        }
        if (p->unk388 == 0) {
            p->unk388 = 0x800;
        }
        func_80049D50((Unk80049D50 *)o);
        o->unk2 = 0xFF;
        o->unk1C++;
        return 0;
    }
    return 0;
}

typedef struct {
    u8 pad0[0x18];
    s16 x;
    s16 y;
    s32 fx;
    s32 fy;
    u8 pad24[0x10];
    s16 unk34;
    u8 pad36[0x336];
    s16 unk36C;
    s16 unk36E;
    s16 unk370;
    s16 unk372;
    s16 unk374;
    s16 unk376;
    s16 unk378;
    s16 unk37A;
    u8 pad37C[0xE];
    s16 unk38A;
    u8 pad38C[8];
    s16 unk394;
    s16 unk396;
} Unk8004A1D4;

extern volatile s32 D_800B6FB0[];
extern SVECTOR D_800B65A8;
extern Color4 D_800B65B0;
extern Color4 D_800B65B4;
extern Color4 D_800B65B8;
extern DVECTOR D_801F6C5C[];
extern DVECTOR D_8015EB24;
extern s16 D_800B641A;
extern s16 D_800B6418;
extern u8 D_800B6F18[];
extern u8 D_800B6F20[];
extern s32 D_801F9A84;
extern s32 D_801F9A8C;
extern s16 D_800B71C0;
extern s16 D_800B7250;
extern u16 D_8009B474;
extern u16 D_8009B478;

typedef struct {
    s16 mode;
} ModeView;

void func_8004A1D4(void) {
    Unk8004A1D4 *p = (Unk8004A1D4 *)D_800B6DE0->vals;
    SVECTOR unused = D_800B65A8;
    s16 sxy[4];
    Color4 c0 = D_800B65B0;
    Color4 c1 = D_800B65B4;
    Color4 c2 = D_800B65B8;
    s32 k;
    s32 dx;
    s32 dy;
    s16 *mode;
    u16 z;
    s16 step;
    s16 sx;
    s16 sy;

    if (D_801F7540[1] == NULL) {
        return;
    }
    mode = &D_800B6B70;
    if (*mode == 4) {
        p->unk378 = p->x = p->unk394;
        p->unk37A = p->y = p->unk396;
        p->fx = p->x << 8;
        p->fy = p->y << 8;
        p->unk394 = D_801F6C5C[1].vx;
        p->unk396 = D_801F6C5C[1].vy;
        return;
    }
    PushMatrix();
    k = 0x1000 - (p->unk34 - 0x100) * 4;
    p->x = ((p->unk36C - D_800B70E8 / 2) * k >> 12) + D_800B70E8 / 2;
    p->y = ((p->unk36E - D_800B71C8 / 2) * k >> 12) + D_800B71C8 / 2;
    dx = (p->x << 8) - p->fx;
    dy = (p->y << 8) - p->fy;
    if (*mode == 4) {
        p->fx = p->x << 8;
        p->fy = p->y << 8;
    } else {
        p->fx += dx * D_800B641A >> 12;
        p->fy += dy * D_800B641A >> 12;
    }
    p->unk374 = p->unk378;
    p->unk376 = p->unk37A;
    p->unk378 = sxy[0] = (u32)p->fx >> 8;
    p->unk37A = sxy[1] = (u32)p->fy >> 8;
    z = D_800B71C0;
    D_800B7250 = 0;
    D_800B72E8.vx = 0;
    D_800B72E8.vy = 0;
    D_800B72E8.vz = z * 4;
    if (D_800B6C20 != 0) {
        func_8005D82C(D_801F9A84, sxy[0], sxy[1], &D_800B72E8, (s16)z * 2, D_800B63E0, D_800B63E0, 2);
    } else {
        func_8005D82C(D_801F9A84, sxy[0], sxy[1], &D_800B72E8, (s16)z * 2, D_800B6F20, D_800B6F18, 2);
    }
    D_800B72E8.vz = 0x200;
    if (p->unk38A != 0) {
        if (D_800B6CC8 & 8) {
            func_8005D82C(D_801F9A8C, sxy[0], sxy[1], &D_800B72E8, 800, c1.c, c1.c, 2);
        } else {
            func_8005D82C(D_801F9A8C, sxy[0], sxy[1], &D_800B72E8, 800, c2.c, c2.c, 2);
        }
    }
    k = ((p->unk34 - 0x100) << 12) / 0x300;
    step = func_80072734(D_800B6418, 0x80, k) * (D_800B639E << 4) >> 12;
    sx = step;
    sy = sx;
    if ((D_8009B474 & D_800B6FB0[0]) || (D_8009B478 & D_800B6FB0[0])) {
        sx = (u32)(step * func_80072734(0x200, 0x2000, D_800B6F00->unkA)) >> 12;
        sy = (u32)(step * func_80072734(0x200, 0x2000, D_800B6F00->unkA)) >> 12;
    }
    if (sx <= 0) {
        sx = 1;
    }
    if (sy <= 0) {
        sy = 1;
    }
    p->unk370 = p->unk36C;
    p->unk372 = p->unk36E;
    if (((ModeView *)&D_800B6B70)->mode == 2) {
        k = ((p->unk34 - 0x100) << 12) / 0x300;
        k = func_80072734(0x1000, 0x400, k);
        k = k * func_80072734(0x200, 0x2000, D_800B6F00->unk4) >> 12;
        p->unk36C += D_8015EB24.vx * k >> 12;
        p->unk36E += D_8015EB24.vy * k >> 12;
        if (p->unk36C < 8) {
            p->unk36C = 8;
        }
        if (p->unk36C > 0x1F8) {
            p->unk36C = 0x1F8;
        }
        if (p->unk36E < 8) {
            p->unk36E = 8;
        }
        if (p->unk36E > 0xE8) {
            p->unk36E = 0xE8;
        }
    } else if (((ModeView *)&D_800B6B70)->mode == 1) {
        if ((D_8009B466 & D_800B6FB0[0]) && p->unk36E < 0xE8) {
            p->unk36E += sy;
        }
        if ((D_8009B464 & D_800B6FB0[0]) && p->unk36E > 8) {
            p->unk36E -= sy;
        }
        if ((D_8009B468[0] & D_800B6FB0[0]) && p->unk36C > 8) {
            p->unk36C -= sx;
        }
        if ((D_8009B46A & D_800B6FB0[0]) && p->unk36C < 0x1F8) {
            p->unk36C += sx;
        }
    }
    PopMatrix();
}

INCLUDE_SDATA("asm/dh2/nonmatchings/game_46C30", D_800B65A8);

INCLUDE_SDATA("asm/dh2/nonmatchings/game_46C30", D_800B65B0);

INCLUDE_SDATA("asm/dh2/nonmatchings/game_46C30", D_800B65B4);

INCLUDE_SDATA("asm/dh2/nonmatchings/game_46C30", D_800B65B8);

typedef struct {
    u16 unk0;
    u8 pad2[8];
    u16 unkA;
    u8 padC[2];
    u16 unkE;
    u8 pad10[4];
    u16 unk14;
    u8 pad16[0x14];
} Unk8009701C;

extern Unk8009701C D_8009701C[];

void func_8004A8EC(Unk8005A018 *p) {
    s32 t;
    s16 e;

    p->unk6 = D_8009701C[p->unk24].unk0;
    t = D_8009701C[p->unk24].unkA * p->unk6;
    p->unk2 = 0;
    e = D_8009701C[p->unk24].unkE;
    p->unk0 = 0x80;
    p->unk1E = 0;
    p->unk22 = -1;
    p->unk1C = 0;
    p->unk26 = 4;
    p->unkA = e;
    p->unk4 = e + t - 26;
    p->unk28 = D_8009701C[p->unk24].unk14;
    switch (p->unk2A) {
    case 1:
        p->unk28 *= 2;
    case 2:
        p->unk28 = 5;
    case 3:
        p->unk28 = 4;
    }
}

typedef struct {
    s16 unk0;
    s16 pad2[2];
    s16 unk6;
    s16 pad8[10];
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 pad26[2];
    s16 unk2A;
    s16 unk2C;
    s16 unk2E;
} Unk8004AA38;

typedef struct {
    u8 pad0[0x39C];
    s16 unk39C[8];
    s16 unk3AC;
    s16 unk3AE[3];
} Unk8004AA38_Player;

extern s16 D_801F780C;
extern s16 D_801F7814;
extern s16 D_800B6B72;
extern u16 D_8009B480;
extern u16 D_8009B482;
extern u16 D_8009B47A;
extern u16 D_8009B476;
extern volatile s32 D_800B725C;
extern s16 D_800B73E8;
extern s16 D_800B7290;

void func_8004AA38(Unk8004AA38 *o, s16 a) {
    Unk8004AA38_Player *p = (Unk8004AA38_Player *)D_800B6DE0->vals;
    s16 btn = 0;

    if (a == 1 && D_801F780C != 1 && D_801F7814 != 1) {
        if (o->unk0 < 0x80) {
            o->unk0 += D_800B639E * 12;
        } else if (o->unk20 != 0) {
            o->unk22 = 0;
        }
        o->unk1E = 0;
        return;
    }
    if (o->unk1E == 0) {
        if (o->unk0 > 0) {
            o->unk0 -= D_800B639E * 16;
        } else {
            o->unk0 = 0;
            o->unk1E = 2;
        }
    }
    if (o->unk1E == 1) {
        if (o->unk0 < 0x80) {
            o->unk0 += D_800B639E * 12;
        } else {
            if (o->unk20 == 3) {
                o->unk22 = 0;
                return;
            }
            o->unk24 = o->unk2C;
            o->unk2A = o->unk2E;
            func_8004A8EC((void *)o);
            if (o->unk20 == 1) {
                o->unk20 = 3;
            }
            p->unk3AC += D_80097034[o->unk24].unk0;
        }
    }
    if (D_800B6B70 == 2) {
        btn = 0;
        if (D_8009B480 & *(volatile s32 *)&D_800B6D60) {
            btn = (D_8009B482 & *(volatile s32 *)&D_800B6FE8) != 0;
        }
    } else if (D_800B6B70 == 4) {
        if (a == 1) {
            if (p->unk39C[0] == 1) {
                btn = -1;
            }
        } else if (p->unk39C[a] == 1) {
            s32 hit = p->unk3AE[a];

            p->unk3AE[a] = 0;
            if (hit) {
                btn = -1;
            }
        }
    }
    if (D_800B6B70 == 1) {
        btn |= (*(volatile s32 *)&D_800B7258 & D_8009B47A) | (*(volatile s32 *)&D_800B7258 & D_8009B476);
    } else if (D_800B6B72 == 1 && (D_800B6B70 == 2 || D_800B6B70 == 4)) {
        btn |= (*(volatile s32 *)&D_800B725C & D_8009B47A) | (*(volatile s32 *)&D_800B725C & D_8009B476);
    }
    if (o->unk20 == 0) {
        if (btn) {
            if (a == 1) {
                o->unk2C = 2;
                o->unk2E = 0;
            } else {
                o->unk2C = D_800B73E8;
                o->unk2E = D_800B7290;
            }
            o->unk1E = 1;
            o->unk1C = 0;
            o->unk22 = -1;
            func_80049C9C((void *)o);
        }
    } else if (o->unk6 == 0 && o->unk1E == 2) {
        if (a == 1) {
            if (o->unk20 == 3) {
                o->unk1E = 1;
            }
        } else {
            o->unk20 = 0;
            o->unk1E = 1;
            o->unk1C = 0;
            o->unk22 = -1;
            o->unk2C = D_800B73E8;
            o->unk2E = D_800B7290;
        }
    }
}

void func_8004AE3C(s32 x, s32 y, s32 tex) {
    u8 unused[16];
}

typedef struct {
    s16 unk0;
    s16 x[64];
    s16 y[64];
    s16 vx[64];
    s16 vy[64];
    s16 ang[64];
    s16 spin[64];
    s16 unk302;
    u8 u;
    u8 v;
    s16 size;
    u16 tpage;
    u16 clut;
} Unk8004AE48;

void func_8004AE48(void) {
    s16 i;
    Unk8004AE48 *s = (Unk8004AE48 *)D_800B6DE0->vals;
    s32 done = 0xFF;
    u8 u = s->u;
    u8 v = s->v;
    s32 u1 = u + 4;
    s32 v1 = v + 4;
    s16 ang, size;
    s32 x, y, du, dv, sn, cs;
    POLY_FT4 *p;

    if ((u8 *)D_800B6B90 - D_800B6B28 < 0x15900) {
        i = 0x3E;
        do {
            x = s->x[i] >> 4;
            y = s->y[i] >> 4;
            if (y < 0xE7) {
                du = (i & 7) * 4;
                ((POLY_FT4 *)D_800B6B90)->u2 = ((POLY_FT4 *)D_800B6B90)->u0 = u + du;
                dv = (i >> 1) & 0x1C;
                ((POLY_FT4 *)D_800B6B90)->v1 = ((POLY_FT4 *)D_800B6B90)->v0 = v + dv;
                ((POLY_FT4 *)D_800B6B90)->u1 = ((POLY_FT4 *)D_800B6B90)->u3 = u1 + du;
                ((POLY_FT4 *)D_800B6B90)->v2 = ((POLY_FT4 *)D_800B6B90)->v3 = v1 + dv;
                p = (POLY_FT4 *)D_800B6B90;
                p->tpage = s->tpage;
                p->clut = s->clut;
                ang = s->ang[i];
                size = s->size;
                sn = (D_800982E4[ang & 0xFFF] * size) >> 16;
                cs = (D_800982E4[(ang + 0x400) & 0xFFF] * size) >> 16;
                p->x1 = x - sn;
                p->x2 = x + sn;
                p->y3 = y - sn;
                p->y0 = y + sn;
                p->y1 = y + cs;
                p->y2 = y - cs;
                p->x3 = x - cs;
                p->x0 = x + cs;
                s->y[i] += s->vy[i];
                s->ang[i] += s->spin[i];
                s->x[i] += s->vx[i];
                s->vy[i] += 2;
                done = 0;
                D_800B6B90 = (PackedFT4 *)(p + 1);
                AddPrim(D_800B7018 + 2, p);
            }
        } while (i-- != 0);
        if (done == 0) {
            return;
        }
    }
    func_8007345C();
}

typedef struct {
    u8 pad0[0x254];
    s16 unk254;
    s16 unk256;
    s16 unk258;
    u8 pad25A[2];
    u8 unk25C[5];
    u8 unk261[5];
    s16 unk266;
    s16 unk268;
} Unk8004B0B4;

extern s16 D_801F780A;
extern s16 D_801F783A;

void func_8004B0B4(void) {
    Unk8004B0B4 *p = (Unk8004B0B4 *)D_801F7540[2]->vals;
    s16 *q = (s16 *)D_800B6DE0->vals;
    s16 n = D_800B6CB0 - 1;
    s16 y = 224;
    s16 ang;

    if (D_800B7370->unk178A != 0) {
        y = 200;
    }
    if (D_801F7540[2] == NULL) {
        return;
    }
    p->unk266 = -1;
    if (n >= 0) {
        p->unk25C[n]--;
        ang = D_80096F78[p->unk261[n]];
        if ((s16)func_800754C8(2)) {
            p->unk254 = func_800754C8(4) + 4;
            p->unk258 = func_800754C8(8) + 5;
        } else {
            p->unk254 = -func_800754C8(5) - 5;
            p->unk258 = -func_800754C8(5) - 5;
        }
        p->unk258 = 0;
        p->unk254 = 0;
        if (p->unk25C[n] == 0) {
            if (--D_800B6CB0 == 0 && p->unk268 == 1) {
                D_800B6C60[0] = 2;
                D_800B6C60[1] = 60;
                func_80072F2C(func_80065564, 0);
            }
            func_8004AE3C(n * 33 + 28, y, ang);
            func_8004AE3C(n * 33 + 28, y, ang);
            p->unk256 = -10;
            *q = 0;
        } else {
            func_8004AE3C(n * 33 + 28, y, ang);
            p->unk266 = 0;
            p->unk254 >>= 1;
            p->unk258 >>= 1;
        }
    } else {
        if (D_800B6F00->unk2 == 0 && D_800B6F00->unk0 == 0) {
            func_8006F110(0x20);
            func_8006F110(-0x20);
            D_801F780A = 0;
            D_801F783A = 0;
            D_800B6E58 = 0;
            D_800B6CC0 = 0;
            D_800B6CB0 = -1;
        }
        p->unk266 = 0;
    }
}

extern s16 D_800B67D8;

void func_8004B348(s16 a, s16 b) {
    Unk801F7548 *p = (Unk801F7548 *)D_801F7540[2]->vals;
    s16 xy[2];

    if ((u32)D_801F7540[2] < 8) {
        return;
    }
    if (b != 0 && p->unk36A <= 0) {
        xy[1] = 30;
        xy[0] = 40;
        func_800496B0(xy, 0x11, 1, 30, D_800B6CC8 * 17);
        D_800B67D8 = 0;
        func_80076EF4(40, 30, b, 1800, 800, D_800B63E0, D_800B63E0);
    }
    if (a != 0 && p->unk368 < 2) {
        xy[1] = 30;
        xy[0] = 90;
        func_800496B0(xy, 3, 1, 30, D_800B6CC8 * 16);
        D_800B67D8 = 0;
        func_80076EF4(90, 30, a, 1800, 800, D_800B63E0, D_800B63E0);
    }
}

typedef struct {
    u8 pad0[0x23C];
    SVECTOR *unk23C;
    s32 unk240;
    s32 unk244;
    u8 pad248[0x120];
    s16 unk368;
    s16 unk36A;
    u8 pad36C[0x34];
    s16 unk3A0;
} Unk8004B4A8;

extern s16 D_800B6DD0;
extern s16 D_800B6C18;
extern u16 D_8009B480;
extern u16 D_8009B482;
extern u16 D_8009B486;
extern u16 D_8009B488;
extern volatile s32 D_800B7148[];
extern volatile s32 D_800B7310[];
s32 func_8005C678(SVECTOR *a, SVECTOR *b, s32 c, struct Task *d);

void func_8004B4A8(void) {
    Unk8004B4A8 *p = (Unk8004B4A8 *)D_800B6DE0->vals;
    SVECTOR unused;
    SVECTOR pos;
    s16 a = D_800B6CC0;
    s16 b = D_800B6E58;
    s16 k;
    s16 *mode;

    if (p->unk36A > 0) {
        a = 0;
    }
    if (p->unk368 >= 2) {
        b = 0;
    }
    if (D_800B6DD0 != 0) {
        D_800B6DD0--;
    }
    if (D_800B6B70 == 4 && (D_8009B488 & D_800B6FE8[0]) && D_800B6DD0 == 0) {
        if (D_8009B486 & *(volatile s32 *)&D_800B6D60) {
            if (p->unk23C != NULL) {
                if (a != 0) {
                    if ((s16)func_8005C678(&D_800B6E00, (SVECTOR *)p->unk23C, -1, NULL)) {
                        D_800B6DD0 = 10;
                        D_800B6CC0--;
                    }
                }
            } else if (p->unk244 != 0) {
                if (a != 0) {
                    func_8003E6F4((Unk8004D4A0 *)p->unk244, &pos);
                    if ((s16)func_8005C678(&D_800B6E00, &pos, -1, NULL)) {
                        D_800B6DD0 = 10;
                        D_800B6CC0--;
                    }
                }
            }
        } else if (b != 0) {
            if ((s16)func_800595DC()) {
                D_800B6DD0 = 10;
                D_800B6E58--;
            }
        }
    }
    mode = &D_800B6B70;
    k = mode[0] == 4;
    if (mode[k] == 1 && (D_8009B472 & D_800B7310[k])) {
        if (p->unk23C != NULL) {
            if (a != 0) {
                if ((s16)func_8005C678(&D_800B6E00, (SVECTOR *)p->unk23C, -1, NULL)) {
                    D_800B6CC0--;
                }
            }
        } else if (p->unk244 != 0) {
            if (a != 0) {
                func_8003E6F4((Unk8004D4A0 *)p->unk244, &pos);
                if ((s16)func_8005C678(&D_800B6E00, &pos, -1, NULL)) {
                    D_800B6CC0--;
                }
            }
        }
    }
    if ((D_8009B46E & D_800B7310[k]) && b != 0) {
        if ((s16)func_800595DC()) {
            D_800B6E58--;
        }
    }
    if (D_800B6B70 == 2) {
        if (D_8009B482 & *(volatile s32 *)&D_800B6D60) {
            if (p->unk3A0++ >= 4 && (D_8009B480 & D_800B6FE8[0])) {
                if (p->unk23C != NULL) {
                    if (a != 0) {
                        if ((s16)func_8005C678(&D_800B6E00, (SVECTOR *)p->unk23C, -1, NULL)) {
                            D_800B6CC0--;
                        }
                    }
                    D_800B6C18 = -1;
                } else if (p->unk244 != 0) {
                    if (a != 0) {
                        func_8003E6F4((Unk8004D4A0 *)p->unk244, &pos);
                        if ((s16)func_8005C678(&D_800B6E00, &pos, -1, NULL)) {
                            D_800B6CC0--;
                        }
                    }
                    D_800B6C18 = -1;
                }
            }
        } else if ((D_8009B482 & D_800B7148[0]) && D_800B6C18 == 0) {
            if (p->unk3A0++ >= 4 && !(D_8009B480 & *(volatile s32 *)&D_800B6D60) && b != 0) {
                if ((s16)func_800595DC()) {
                    D_800B6E58--;
                }
            }
        } else {
            p->unk3A0 = 0;
            D_800B6C18 = 0;
        }
    }
}

void func_8004B990(void) {
    Unk801F7548 *p = (Unk801F7548 *)D_800B6DE0->vals;
    DVECTOR pos;
    s16 y;
    s16 i;

    y = 0xE0;
    if (D_800B7370->unk178A != 0) {
        y = 0xC8;
    }
    if (D_800B6CB0 != -1) {
        i = D_800B6CB0;
        while (i--) {
            if (p->unk25C[i] != 0) {
                pos.vx = i * 33 + 28;
                pos.vy = y;
                func_80046C30(&pos, (s16)(p->unk25C[i] + D_80096F78[p->unk261[i]] - 1), 4, 0x80);
            }
        }
    }
}

typedef struct {
    u8 pad0[0x382];
    u16 unk382;
    s32 unk384;
    u8 pad388[4];
    u16 unk38C;
} Unk8004BA84;

extern char D_800B631C[];
extern char D_800B6324[];
int abs(int);

void func_8004BA84(Unk8004BA84 *p) {
    u8 a[4] = {250, 175, 50};
    u8 b[4] = {250, 225, 150};
    DVECTOR unused[2] = {{200, 190}, {112, 32}};
    s16 y = 0xC4;
    s16 w;
    s16 h;
    s16 t;

    if (D_800B7370->unk178A != 0) {
        y = 0xB4;
    }
    if (D_800B6CB0 == -1) {
        return;
    }
    p->unk382 = func_80025570(p->unk382, 0, D_800B639E);
    if (p->unk382 < 0x40) {
        w = (u32)(p->unk382 * 375) >> 3;
        h = (u32)(p->unk382 * 75) >> 3;
    } else {
        w = 3000;
        h = 600;
    }
    if (p->unk38C == 0) {
        func_80076DD8(0x100, y, func_80078980(D_800B631C), w, h, a, b);
    } else {
        func_80076DD8(0x100, y, func_80078980(D_800B6324), w, h, D_800B6400, D_800B63E8);
    }
    p->unk384 = func_80025570(p->unk384, 4000, D_800B639E * 2000);
    t = abs(D_800982E4[(p->unk382 * 32 + 0x400) & 0xFFF]);
    a[0] = func_80072734(0xFF, a[0], t);
    a[1] = func_80072734(0xFF, a[1], t);
    a[2] = func_80072734(0xFF, a[2], t);
    b[0] = func_80072734(0xFF, b[0], t);
    b[1] = func_80072734(0xFF, b[1], t);
    b[2] = func_80072734(0xFF, b[2], t);
    t = abs(D_800982E4[(p->unk382 * 32) & 0xFFF] * 4000) >> 12;
    func_8007708C(0x100, y + 0x1B, (char *)(s32)p->unk382, t, 1200, a, b);
}

typedef struct {
    u8 pad0[0x8];
    SVECTOR unk8;
    u8 pad10[0x24];
    s16 unk34;
    u8 pad36[0x336];
    s16 unk36C;
    s16 unk36E;
    u8 pad370[0x20];
    s16 unk390;
    s16 unk392;
    s16 unk394;
    s16 unk396;
} Unk8004BD7C;

typedef struct {
    u8 pad0[0xAA];
    s16 unkAA;
} Unk8004BD7C_T;

void func_8004BD7C(Unk8004BD7C *q) {
    SVECTOR a;
    SVECTOR b;
    SVECTOR mid;
    SVECTOR sc;
    SVECTOR e;
    Unk8003BA6C_Data *s = (Unk8003BA6C_Data *)D_801F7540[1]->vals;
    Unk8004BD7C_T *t = (Unk8004BD7C_T *)D_801F7540[22]->vals;
    s16 dx;
    s16 dy;
    s16 k;

    if ((u32)D_801F7540[22] < 8 || (u32)D_801F7540[1] < 8) {
        return;
    }
    mid.vx = D_800B70E8 >> 1;
    mid.vy = D_800B71C8 >> 1;
    mid.vz = 0;
    if (D_800B6B70 == 4) {
        if (t->unkAA != 0) {
            func_8003E8A4((SVECTOR *)t, &sc.vx);
            if ((D_800B7198 & ~0x1FFF) || D_800B6F30 < 0x20) {
                sc.vx = mid.vx;
                sc.vy = mid.vy;
            }
        } else {
            sc.vx = mid.vx;
            sc.vy = mid.vy;
        }
        dx = (sc.vx - q->unk390) / 8;
        dy = (sc.vy - q->unk392) / 8;
        if (dx > 12) {
            dx = 12;
        }
        if (dx < -12) {
            dx = -12;
        }
        if (dy > 12) {
            dy = 12;
        }
        if (dy < -12) {
            dy = -12;
        }
        q->unk390 += dx;
        q->unk392 += dy;
        e.vx = q->unk390;
        e.vy = q->unk392;
        a.vx = e.vx - mid.vx;
        a.vy = e.vy - mid.vy;
        a.vz = 0x100;
        func_80024B8C((Unk8002A35C *)&a, &D_800B67D0, (Unk8002A35C *)&b);
        D_800B6E90.vy = s->unk2 - b.vy;
        D_800B6E90.vx = s->unk0 - b.vx;
        a.vx = -((q->unk394 - mid.vx) << 12) / 6560;
        a.vy = -q->unk396 + mid.vy;
        a.vz = q->unk34;
        func_80026E04(&D_800B6E90, &D_801F9644);
        ApplyMatrix(&D_801F9644, &a, &D_801C9980);
        D_800B72E8.vx = D_801C9980.vx;
        D_800B72E8.vy = D_801C9980.vy;
        D_800B72E8.vz = D_801C9980.vz;
        func_80024B8C((Unk8002A35C *)&D_800B72E8, &D_800B67D0, (Unk8002A35C *)&q->unk8);
    } else {
        k = q->unk34 * 4;
        D_800B72E8.vx = (((q->unk36C - mid.vx) * k) >> 12) + mid.vx;
        D_800B72E8.vy = (((q->unk36E - mid.vy) * k) >> 12) + mid.vy;
        D_800B72E8.vz = 0x100;
        func_80024B8C((Unk8002A35C *)&D_800B72E8, (Unk8002A35C *)&mid, (Unk8002A35C *)&D_800B73F8);
        D_800B6E90.vy = s->unk2 - D_800B73F8.vy;
        D_800B6E90.vx = s->unk0 - D_800B73F8.vx;
        a.vx = -((q->unk36C - mid.vx) << 12) / 6560;
        a.vy = -q->unk36E + mid.vy;
        a.vz = q->unk34;
        func_80026E04(&D_800B6E90, &D_801F9644);
        ApplyMatrix(&D_801F9644, &a, &D_801C9980);
        D_800B72E8.vx = D_801C9980.vx;
        D_800B72E8.vy = D_801C9980.vy;
        D_800B72E8.vz = D_801C9980.vz;
        func_80024B8C((Unk8002A35C *)&D_800B72E8, &D_800B67D0, (Unk8002A35C *)&q->unk8);
    }
}

void func_8004C16C(void) {
    LINE_F2 *line;
    LINE_F2 *start;
    POLY_FT4 *prim;
    s16 h = func_80072734(8, 0x14, D_800B6DE0->args[2]);
    s16 w = h * 6560 >> 12;
    s16 r = func_80072734(0xFF, 0, D_800B6DE0->args[2]);
    s16 g = func_80072734(0x40, 0, D_800B6DE0->args[2]);

    func_80072734(0, 0x400, D_800B6DE0->args[2]);
    line = D_800B7140;
    start = line;
    if ((u8 *)line - D_800B70A8 > 0xD787) {
        return;
    }
    if (D_800B6DE0->args[2] == 0) {
        line->x0 = D_800B6DE0->args[0] - 6;
        line->y0 = D_800B6DE0->args[1];
        line->x1 = D_800B6DE0->args[0] + 6;
        line->y1 = D_800B6DE0->args[1];
        SetLineF2(line);
        line->r0 = 0xFF;
        line->g0 = 0;
        line->b0 = 0;
        line++;
        AddPrim(D_800B7018, start);
        line->x0 = D_800B6DE0->args[0];
        line->y0 = D_800B6DE0->args[1] - 4;
        line->x1 = D_800B6DE0->args[0];
        line->y1 = D_800B6DE0->args[1] + 4;
        SetLineF2(line);
        line->r0 = 0xFF;
        line->g0 = 0;
        line->b0 = 0;
        AddPrim(D_800B7018, line++);
        D_800B7140 = line;
    }
    prim = D_800B7140;
    prim->x1 = D_800B6DE0->args[0] - w;
    prim->y1 = D_800B6DE0->args[1] + h;
    prim->x2 = D_800B6DE0->args[0] + w;
    prim->y2 = D_800B6DE0->args[1] - h;
    prim->x3 = D_800B6DE0->args[0] - w;
    prim->y3 = D_800B6DE0->args[1] - h;
    prim->x0 = D_800B6DE0->args[0] + w;
    prim->y0 = D_800B6DE0->args[1] + h;
    *(u32 *)&prim->u0 = *(u32 *)&D_8015EB78[53].u0;
    *(u32 *)&prim->u1 = ((TexWords *)D_8015EB78)[53].uv1c;
    *(u16 *)&prim->u2 = ((TexWords *)D_8015EB78)[53].uv2;
    *(u16 *)&prim->u3 = ((TexWords *)D_8015EB78)[53].uv3;
    SetPolyFT4(prim);
    SetShadeTex(prim, 0);
    SetSemiTrans(prim, 1);
    prim->r0 = r;
    prim->g0 = g;
    prim->b0 = 0;
    AddPrim(D_800B7018, prim++);
    D_800B7140 = prim;
    D_800B6DE0->args[2] += 0x300;
    if (D_800B6DE0->args[2] >= 0x1000) {
        func_8007345C();
    }
}

extern s16 D_800B71E0;
extern s16 D_801F6C60[2];

void func_8004C16C(void);

void func_8004C490(s16 hit, s16 i, s16 reset) {
    Unk801F7548 *p = (Unk801F7548 *)D_801F7540[2]->vals;

    if ((u32)D_801F7540[2] < 8) {
        return;
    }
    if (reset) {
        p->unk3AE[i] = -1;
    }
    if (p->unk39C[i] == 0) {
        if (hit) {
            p->unk39C[i] = 4;
            D_800B71E0 = -1;
        }
        if (p->unk39C[i] == 0) {
            return;
        }
    }
    p->unk39C[i]--;
    if (D_800B7388 == 0) {
        return;
    }
    if (func_8004A0A8(-1, (Unk80049E04_Src *)&D_801F77E8[i])) {
        D_800B6C60[2] = 0;
        D_800B6C60[0] = D_801F6C60[0];
        D_800B6C60[1] = D_801F6C60[1];
        func_80072F2C(func_8004C16C, 4);
    }
    D_800B71E0 = 0;
    p->unk3AE[i] = 0;
    p->unk39C[i] = 0;
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8[13];
    s16 unk22;
    s16 unk24;
    s16 unk26;
    s16 unk28[4];
} Unk8004C5C4_Slot;

typedef struct {
    s16 mode;
    s16 delay;
    s16 pad4[19];
} Unk8009702C;

typedef struct {
    u8 pad0[8];
    SVECTOR unk8;
    SVECTOR unk10;
    s16 unk18[13];
    s16 unk32;
    s16 unk34;
    s16 unk36;
    s16 unk38;
    u8 pad3A[0x214];
    s16 unk24E;
    s16 unk250;
    s16 unk252;
    s16 unk254;
    s16 unk256;
    s16 unk258;
    u8 pad25A[0xE];
    s16 unk268;
    u8 pad26A[0x60];
    s16 unk2CA;
    s16 unk2CC[12][6];
    u8 unk35C[0x26];
    u16 unk382;
    u8 pad384[4];
    s16 unk388;
    s16 unk38A;
    s16 unk38C;
    u8 pad38E[0xA];
    s16 unk398;
    u8 pad39A[0x12];
    s16 unk3AC;
} Unk8004C5C4;

extern Unk8009702C D_8009702C[];
extern u8 D_800B65D8[];
extern SVECTOR D_800B65D0;
extern u8 D_801F9A44[];
extern char D_800884A0[];
extern char D_800884AC[];
extern char D_800884B8[];
extern char D_800884C8[];
extern s16 D_800B6B00;
extern s16 D_800B7270;
extern s16 D_800B7390;
extern s16 D_800B641A;
extern s16 D_800B6418;
extern volatile s32 D_800B6FB0[];
extern s16 func_80032EEC(s32 v, s16 dir, s32 step);
void func_800471B4(void);
void func_8003D5C8(void);
void func_8006C1B4(void);
void func_80046764(void);
void func_8005ABB8();
void func_8004AA38();

void func_8004C5C4(void) {
    Unk8004C5C4 *p = (Unk8004C5C4 *)D_800B6DE0->vals;
    SVECTOR unused;
    SVECTOR c = { D_800B70E8 / 2, D_800B71C8 / 2, 0 };
    s32 held = 0;
    s32 fire = 0;
    s16 delay;
    s16 i;

    if (D_800B6F00->unk0 != 0 && (D_8009B46C & *(volatile s32 *)&D_800B725C)) {
        *(volatile u8 *)&D_801F9A56 = *(volatile u8 *)&D_801F9A56 == 0;
    }
    if (p->unk3AC > 0) {
        p->unk3AC -= D_800B639E;
    }
    if (D_800B6B70 == 2) {
        if (D_8009B480 & D_800B6FE8[0]) {
            func_80046C30(D_800B65D8, 0, 1, 0xFE);
        } else {
            func_80046C30(D_800B65D8, 0, 1, 0x80);
        }
    } else if (D_800B6B70 == 4) {
        if (D_8009B486 & D_800B6FE8[0]) {
            func_80046C30(D_800B65D8, 0x3B, 1, 0xFE);
        } else {
            func_80046C30(D_800B65D8, 0x3B, 1, 0x80);
        }
    }
    func_8004B4A8();
    if (p->unk388 != 0) {
        func_80049F28((Unk80049F28_Obj *)p);
    }
    if (p->unk382 != 0) {
        func_8004BA84((Unk8004BA84 *)p);
    }
    if (D_800B6B00 != 0) {
        D_800B6B00--;
    }
    D_800B61FC = D_8009348C;
    if (D_801F9A56 != 0) {
        i = 19;
        do {
            if (D_801F9A44[i] != 0) {
                FntPrint(D_800884A0, i);
            }
        } while (i--);
    }
    func_800471B4();
    D_800B71C0 = p->unk34;
    func_8003D5C8();
    if (D_801F9A56 != 0) {
        FntPrint(D_800884AC, D_800B7270);
        FntPrint(D_800884B8, D_800B641A);
        FntPrint(D_800884C8, D_800B6418);
        D_800B7270 = 0;
    }
    if (p->unk268 != 0) {
        if (p->unk382 == 0) {
            D_800B6A74 = (D_800B6A74 + func_800754C8(2) + 1) % 7;
            func_80065D58(D_800B6A74 + 0x43);
            func_8004B0B4();
            p->unk268--;
            if (p->unk268 == 0) {
                p->unk382 = 0xF0;
                p->unk38C = 0;
                func_8006C1B4();
            }
        } else {
            p->unk268 = 0;
        }
    }
    func_80047B48(p->unk18);
    i = p->unk2CA;
    while (i--) {
        func_80047968(p->unk2CC[i], p->unk35C[i]);
    }
    p->unk2CA = 0;
    D_800B6C20 = 0;
    i = 1;
    do {
        if (D_801F77E8[i].unk22 != 0) {
            func_8005ABB8(&((Unk8004C5C4_Slot *)D_801F77E8)[i]);
            switch (D_8009702C[D_801F77E8[i].unk24].mode) {
            case 0:
                if (D_800B6B70 == 2) {
                    func_8004A0A8(!(D_8009B482 & D_800B6D60) && (D_8009B480 & D_800B6FE8[0]), (Unk80049E04_Src *)&((Unk8004C5C4_Slot *)D_801F77E8)[i]);
                } else if (D_800B6B70 == 4) {
                    func_8004C490(D_8009B486 & D_800B6FE8[0], i, -1);
                } else {
                    func_8004A0A8(D_8009B470 & D_800B7258[0], (Unk80049E04_Src *)&((Unk8004C5C4_Slot *)D_801F77E8)[i]);
                }
                break;
            case 1:
                if (D_800B6B70 == 2) {
                    func_8004A0A8(D_8009B480 & D_800B7148[0], (Unk80049E04_Src *)&((Unk8004C5C4_Slot *)D_801F77E8)[i]);
                } else if (D_800B6B70 == 4) {
                    func_8004C490(D_8009B486 & D_800B7148[0], i, i == 0);
                } else {
                    func_8004A0A8(D_8009B470 & D_800B7310[0], (Unk80049E04_Src *)&((Unk8004C5C4_Slot *)D_801F77E8)[i]);
                }
                break;
            case 2:
                delay = D_8009702C[D_801F77E8[i].unk24].delay;
                if (D_800B6B70 == 2) {
                    s32 mask = D_800B6FE8[0];

                    fire = D_8009B480 & mask;
                    held = D_8009B480 & D_800B6D60;
                } else if (D_800B6B70 == 4) {
                    s32 mask = D_800B6FE8[0];

                    fire = D_8009B486 & mask;
                    held = D_8009B486 & D_800B6D60;
                } else if (D_800B6B70 == 1) {
                    fire = D_8009B470 & D_800B7258[0];
                    held = D_8009B470 & D_800B6FB0[0];
                }
                if (fire) {
                    if (D_800B6B70 == 4) {
                        func_8004C490(-1, i, -1);
                    } else {
                        func_8004A0A8(-1, (Unk80049E04_Src *)&((Unk8004C5C4_Slot *)D_801F77E8)[i]);
                    }
                } else if (held) {
                    D_801F77E8[i].unk26 -= D_800B639E;
                    if (D_801F77E8[i].unk26 <= 0 && (s16)D_801F77E8[i].unk6 != 0) {
                        if (D_800B6B70 == 4) {
                            func_8004C490(-1, i, 0);
                        } else {
                            func_8004A0A8(-1, (Unk80049E04_Src *)&((Unk8004C5C4_Slot *)D_801F77E8)[i]);
                        }
                        D_801F77E8[i].unk26 = delay;
                    } else {
                        func_8004C490(0, i, 0);
                    }
                } else {
                    if (D_800B6B70 == 4) {
                        func_8004C490(0, i, 0);
                    }
                    D_801F77E8[i].unk26 = delay;
                }
                break;
            }
            func_8004AA38(&D_801F77E8[i], i);
        }
    } while (i--);
    func_80054C68();
    func_8004BD7C((Unk8004BD7C *)p);
    func_80025004(&p->unk8, &D_800B65D0, &D_800B67D0, &p->unk10);
    func_80025004(&D_800B6E90, &D_800B65D0, &D_800B6E00, &D_800B72E8);
    func_8003E8A4(&D_800B72E8, &p->unk398);
    D_800B6E90.vx += p->unk250;
    D_800B6E90.vy += p->unk24E;
    D_800B6E90.vz += p->unk252;
    p->unk250 += p->unk256;
    p->unk24E += p->unk254;
    p->unk252 += p->unk258;
    p->unk256 = func_80032EEC(p->unk256, p->unk250, 2);
    p->unk254 = func_80032EEC(p->unk254, p->unk24E, 2);
    p->unk258 = func_80032EEC(p->unk258, p->unk252, 2);
    p->unk24E = func_80025570(p->unk24E, 0, 5);
    p->unk250 = func_80025570(p->unk250, 0, 6);
    p->unk252 = func_80025570(p->unk252, 0, 6);
    func_8002069C();
    func_800862A0(p->unk34);
    func_8004A1D4();
    func_8004B990();
    if (D_801F9A56 == 0) {
        func_8004B348(D_800B6E58, D_800B6CC0);
    }
    func_8001EB8C();
    if (D_800B7390 != 0) {
        func_80046764();
    }
    p->unk36 = 0;
    p->unk38 = 0;
    p->unk32 = 0;
}

INCLUDE_SDATA("asm/dh2/nonmatchings/game_46C30", D_800B65D0);

INCLUDE_SDATA("asm/dh2/nonmatchings/game_46C30", D_800B65D8);

typedef struct {
    Unk8002A35C a;
    s16 pad6;
    Unk8002A35C b;
} Unk8004D00C_Src;

typedef struct {
    u8 pad0[0x32];
    s16 unk32;
    s16 unk34;
    s16 unk36;
    s16 unk38;
    u8 pad3A[0x290];
    s16 unk2CA;
} Unk8004D00C;

void func_8004D00C(void) {
    Unk8004D00C_Src *s = (Unk8004D00C_Src *)D_801F7540[1]->vals;
    SVECTOR unused;
    Unk8004D00C *p = (Unk8004D00C *)D_800B6DE0->vals;

    D_800B6E90.vx = s->a.x;
    D_800B6E90.vy = s->a.y;
    D_800B6E90.vz = s->a.z;
    D_800B6E00.vx = s->b.x;
    D_800B6E00.vy = s->b.y;
    D_800B6E00.vz = s->b.z;
    func_80054C68();
    func_8002069C();
    func_800862A0(p->unk34);
    func_8001EB8C();
    if (D_800B6CC8 & 0x100) {
        func_80076478(0x100, 0x78, func_80078980(D_80093874), 3000, 0x5E8, D_800B63EC, D_800B63F0);
    } else {
        func_80076478(0x100, 0x5A, func_80078980(D_8009361C), 0x1044, 0x800, D_800B63F0, D_800B63E8);
        func_80076478(0x100, 0x96, func_80078980(D_8009380C), 0x1405, 0x400, D_800B63E8, D_800B63F0);
    }
    if (D_800B6CC8 & 0x10) {
        func_80076478(0x100, 0xD3, func_80078980(D_80093888), 0x400, 0x200, D_800B63E8, D_800B63E0);
    }
    if ((s16)func_800622D4() || func_80046658()) {
        D_800B6AA0 = 2;
        D_800B7370->unk178E = 0;
        func_8007345C();
        return;
    }
    p->unk36 = 0;
    p->unk2CA = 0;
    p->unk38 = 0;
    p->unk32 = 0;
}

extern s16 D_800B73E8;
extern s16 D_800B7290;

void func_8004D264(void) {
    D_800B73E8 = 1;
    D_800B7290 = 0;
    D_801F77E8[0].unk2A = 0;
    D_801F77E8[0].unk24 = 1;
    D_801F77E8[1].unk2A = 0;
    D_801F77E8[1].unk24 = 1;
    D_801F77E8[0].unk2E = 0;
    D_801F77E8[0].unk2C = 1;
    D_801F77E8[1].unk2E = 0;
    D_801F77E8[1].unk2C = 1;
    func_8004A8EC(&D_801F77E8[0]);
    func_8004A8EC(&D_801F77E8[1]);
    D_801F77E8[1].unk22 = 0;
    D_801F77E8[0].unk20 = 0;
    D_801F77E8[1].unk20 = 1;
    D_800B6E58 = 10;
    D_800B6CC0 = 10;
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 pad6[0x12];
    s16 unk18;
    s16 unk1A;
    s32 unk1C;
    s32 unk20;
    u8 pad24[0xE];
    s16 unk32;
    s16 unk34;
    s16 unk36;
    s16 unk38;
    u8 pad3A[0x202];
    s32 unk23C;
    s32 unk240;
    s32 unk244;
    u8 pad248[0x6];
    s16 unk24E;
    s16 unk250;
    s16 unk252;
    s16 unk254;
    s16 unk256;
    s16 unk258;
    s16 unk25A;
    u8 unk25C[5];
    u8 unk261[5];
    s16 unk266;
    s16 unk268;
    u8 pad26A[0x60];
    s16 unk2CA;
    u8 pad2CC[0x9C];
    s16 unk368;
    s16 unk36A;
    s16 unk36C;
    s16 unk36E;
    u8 pad370[0xC];
    s16 unk37C;
    s16 unk37E;
    u8 pad380[0x2];
    s16 unk382;
    u8 pad384[0x4];
    s16 unk388;
    s16 unk38A;
    u8 pad38C[0x4];
    s16 unk390;
    s16 unk392;
    s16 unk394;
    s16 unk396;
    u8 pad398[0x4];
    s16 unk39C;
    s16 unk39E;
    s16 unk3A0;
    u8 pad3A2[0x2];
    s32 unk3A4;
    u8 pad3A8[0x4];
    s16 unk3AC;
    s16 unk3AE;
    s16 unk3B0;
} Unk8004D31C;

typedef struct {
    u8 pad0[0x15C];
    s16 unk15C;
} Unk8004D31C_T;

extern s16 D_800B6C58;
extern u8 D_801F9A44[];
extern s16 D_800B6B00;
extern s16 D_800B6DD0;
extern s16 D_800B6D40;
extern s16 D_800B7390;
extern s16 D_800B7080;
extern u8 D_80096F88[];

void func_80057220(void);
void func_80057660(void);
void func_8002225C(void);
void func_8004C5C4(void);

void func_8004D31C(void) {
    Unk8004D31C *p = (Unk8004D31C *)D_800B6DE0->vals;
    s16 i;
    s16 x;
    s16 y;

    D_800B7188 = 0;
    D_801F7540[3] = (struct Task *)func_8007307C(func_80057220, 3, 0x3C2);
    D_801F7540[5] = (struct Task *)func_8007307C(func_80057660, 3, 0x3C2);
    D_801F7540[1] = (struct Task *)func_8007307C(func_8002225C, 3, 0x194);
    D_801F7540[22] = (struct Task *)func_8007307C(func_80070C08, 3, 0x100);
    func_80073980(D_801F7540[22]);
    func_80073980(D_801F7540[3]);
    func_80073980(D_801F7540[5]);
    func_80073980(D_801F7540[1]);
    D_800B6BF0 = 0;
    D_800B6E98 = 0;
    D_800B6B88 = 0;
    D_800B70F0 = 0;
    D_800B6DF8 = 0;
    D_800B6C58 = func_800754C8(2) + 1;
    D_800B7428 = 1;
    D_800B71A0 = 0;
    func_8003DE20();
    i = 19;
    do {
        D_801F9A44[i] = 0;
    } while (i--);
    D_800B73D8 = 0;
    D_800B6B00 = 0;
    D_800B61FC = D_8009348C;
    ((Unk8004D31C_T *)D_801F7540[1]->vals)->unk15C = 0;
    x = D_800B70E8 / 2;
    y = D_800B71C8 / 2;
    p->unk18 = x;
    p->unk1A = y;
    p->unk2 = 0;
    p->unk0 = 0;
    p->unk4 = 0;
    p->unk36 = 0;
    p->unk390 = x;
    p->unk394 = x;
    p->unk392 = y;
    p->unk396 = y;
    p->unk34 = 0x100;
    p->unk36 = 0;
    p->unk38 = 0;
    p->unk2CA = 0;
    p->unk32 = 0;
    p->unk24E = 0;
    p->unk250 = 0;
    p->unk252 = 0;
    p->unk254 = 0;
    p->unk256 = 0;
    p->unk258 = 0;
    p->unk1C = p->unk18 << 8;
    p->unk20 = p->unk1A << 8;
    p->unk25A = 8;
    p->unk244 = 0;
    p->unk240 = 0;
    p->unk23C = 0;
    p->unk3A4 = 0;
    p->unk266 = 0;
    p->unk268 = 0;
    p->unk36C = x;
    p->unk36E = y;
    D_800B6C80 = 0;
    i = 4;
    do {
        p->unk25C[i] = 0;
    } while (i--);
    i = D_800B6CB0;
    while (i--) {
        p->unk261[i] = func_800754C8(2) + 1;
        p->unk25C[i] = 1;
    }
    p->unk37C = 0x1000;
    p->unk37E = 0x1000;
    p->unk368 = 0;
    p->unk36A = 0;
    p->unk39C = 0;
    p->unk39E = 0;
    p->unk382 = 0;
    p->unk3A0 = 0;
    p->unk3AC = 0;
    p->unk388 = 0;
    p->unk38A = 0;
    p->unk3AE = 0;
    p->unk3B0 = 0;
    D_800B6DD0 = 0;
    i = 255;
    do {
        D_800B6E70[i].unk18 = 0;
    } while (i--);
    func_8004816C();
    if (D_80096F88[D_800B7430] != 0) {
        func_8007307C(func_8005D474, 3, 0x10A);
    }
    func_8005D608((Unk8005D608 *)D_801F9A5C[10]);
    func_8005D608((Unk8005D608 *)D_801F9A5C[11]);
    func_8005D608((Unk8005D608 *)D_801F9A5C[12]);
    func_8005D608((Unk8005D608 *)D_801F9A5C[13]);
    func_8005D608((Unk8005D608 *)D_801F9A5C[20]);
    func_8005D608((Unk8005D608 *)D_801F9A5C[21]);
    func_8005D608((Unk8005D608 *)D_801F9A5C[22]);
    func_8005D608((Unk8005D608 *)D_801F9A5C[18]);
    func_8005D608((Unk8005D608 *)D_801F9A5C[19]);
    D_800B6D40 = 0;
    D_800B7390 = 0;
    D_800B7080 = 0;
    D_800B71E0 = 0;
    if (D_800B6AA0 == 5) {
        if (D_800B6DE0->func == D_800B7350) {
            TRAP();
        } else {
            D_800B6DE0->func = func_8004D00C;
        }
    } else {
        func_8006E960();
        if (D_800B6DE0->func == D_800B7350) {
            TRAP();
        } else {
            D_800B6DE0->func = func_8004C5C4;
        }
    }
    D_8015EB3C.unk4 = 0;
    D_8015EB3C.unk0 = 0x800;
    D_8015EB3C.unk2 = 0;
    D_8015EB3C.unk6 = 600;
    D_8015EB3C.unk8 = 52;
}

typedef struct {
    SVECTOR base[4][4];
    SVECTOR ofs[4][4];
    s16 unk100;
    s16 unk102;
    s16 unk104;
} Unk8004D810;

extern s32 D_800B6DA0;
extern s32 D_800B6DA8;
extern s32 D_800B6DB0;
extern s32 D_800B6DB8;
void func_800851B0(s32 *a, s32 *b, s32 *c, s32 *d);

void func_8004D810(void) {
    Unk8004D810 *d = (Unk8004D810 *)D_800B6DE0->vals;
    POLY_FT4 *prim = D_800B7140;
    SVECTOR v[4];
    s16 alive = 0;
    s16 i;
    s16 j;
    s16 k;

    if ((u8 *)prim - D_800B70A8 > 0xD75F) {
        func_8007345C();
        return;
    }
    SetRotMatrix(&D_80169F78);
    SetTransMatrix(&D_80169F78);
    i = 3;
    do {
        j = 3;
        do {
            k = d->unk102;
            if (k > 0x1000) {
                k = 0x1000;
            }
            v[j].vx = d->base[j][i].vx + (d->ofs[j][i].vx * k >> 12);
            v[j].vz = d->base[j][i].vz + (d->ofs[j][i].vz * k >> 12);
            v[j].vy = d->base[j][i].vy;
        } while (j--);
        RotTransPers4(&v[3], &v[2], &v[1], &v[0], (s32 *)&prim->x0, (s32 *)&prim->x1, (s32 *)&prim->x2, (s32 *)&prim->x3, &D_800B6A90, &D_800B7198);
        if (prim->x0 >= -0x3C && prim->x0 <= 0x190) {
            func_800851B0(&D_800B6DA0, &D_800B6DA8, &D_800B6DB0, &D_800B6DB8);
            D_800B6F30 = ((D_800B6DA0 + D_800B6DA8 + D_800B6DB0 + D_800B6DB8) >> 4) - 0x40;
            if ((s16)func_80024664(0x100) == 0) {
                *(u32 *)&prim->u0 = *(u32 *)&D_8015EB78[6].u0;
                *(u32 *)&prim->u1 = ((TexWords *)D_8015EB78)[6].uv1;
                *(u16 *)&prim->u2 = ((TexWords *)D_8015EB78)[6].uv2;
                *(u16 *)&prim->u3 = ((TexWords *)D_8015EB78)[6].uv3;
                alive = -1;
                SetPolyFT4(prim);
                SetSemiTrans(prim, 1);
                SetShadeTex(prim, 1);
                AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim++);
            }
        }
    } while (i--);
    D_800B7140 = prim;
    if (d->unk104 != 0) {
        d->unk102 = func_80025570(d->unk102, 0, D_800B639E * 4);
        if (d->unk102 == 0) {
            func_8007345C();
            return;
        }
    } else {
        d->unk102 = func_80025570(d->unk102, 0x1000, D_800B639E * 25);
        if (d->unk102 == 0x1000) {
            d->unk104 = -1;
            d->unk102 = 0x2000;
        }
    }
    if (alive == 0) {
        func_8007345C();
    }
}

typedef struct {
    SVECTOR pos[4][4];
    SVECTOR vel[4][4];
    s16 unk100;
    s16 unk102;
    s16 unk104;
} Unk8004DB64;

void func_8004D810(void);

void func_8004DB64(SVECTOR *pos) {
    s16 dx[4] = {-1, 1, -1, 1};
    s16 dz[4] = {-1, -1, 1, 1};
    struct Task *t;
    Unk8004DB64 *p;
    s16 i;
    s16 j;

    if (D_800B7370->unk1788 < 0x800) {
        return;
    }
    if (D_800B7430 == 7) {
        return;
    }
    t = func_8007307C(func_8004D810, 0x10, 0x106);
    if (t == NULL) {
        return;
    }
    p = (Unk8004DB64 *)t->vals;
    i = 3;
    do {
        D_801F6C7C.vx = pos->vx + (s16)func_800754C8(0x100) - 0x80;
        D_801F6C7C.vz = pos->vz + (s16)func_800754C8(0x100) - 0x80;
        j = 3;
        do {
            p->vel[j][i].vx = ((s16)func_800754C8(0x80) + 0x80) * dx[j];
            p->vel[j][i].vz = ((s16)func_800754C8(0x80) + 0x80) * dz[j];
            p->pos[j][i].vx = D_801F6C7C.vx;
            p->pos[j][i].vy = pos->vy;
            p->pos[j][i].vz = D_801F6C7C.vz;
        } while (j--);
    } while (i--);
    p->unk102 = 0;
    p->unk100 = 0x4000;
    p->unk104 = 0;
}

INCLUDE_SDATA("asm/dh2/nonmatchings/game_46C30", D_800B65EC);

INCLUDE_SDATA("asm/dh2/nonmatchings/game_46C30", D_800B65F4);

INCLUDE_SDATA("asm/dh2/nonmatchings/game_46C30", D_800B65FC);

INCLUDE_SDATA("asm/dh2/nonmatchings/game_46C30", D_800B6604);

typedef struct {
    SVECTOR pos;
    SVECTOR vel[16];
    SVECTOR out[16];
    s16 angle[16];
    s16 unk128[16];
    s16 unk148;
    u8 unk14A[16];
    u8 pad15A[0x10];
    s16 unk16A;
    s16 unk16C;
} Unk8004DD70;

extern SVECTOR D_800B65EC;

void func_8004DFC0();

void func_8004DD70(SVECTOR *pos, s32 arg1, s16 arg2) {
    s32 y;
    SVECTOR v = D_800B65EC;
    Unk8004DD70 *d;
    Unk8003BA6C_Task *task;
    s16 n;
    s16 i;

    y = arg1;
    if (D_800B7370->unk1788 == 0) {
        return;
    }
    if (D_801F7540[2] == NULL) {
        return;
    }
    n = (arg2 * D_800B7370->unk1788) >> 12;
    task = func_8007307C(func_8004DFC0, 0x10, 0x16E);
    if (task == NULL) {
        return;
    }
    d = (Unk8004DD70 *)task->data;
    d->unk16C = func_80072734(4, 0x10, n);
    d->unk148 = func_80072734(20, 80, n);
    d->unk16A = 10;
    d->pos.vx = pos->vx;
    d->pos.vy = pos->vy;
    d->pos.vz = pos->vz;
    i = 15;
    do {
        D_800B72E8.vx = func_800754C8(0x1000);
        D_800B72E8.vy = func_800754C8(0x1000);
        D_800B72E8.vz = func_800754C8(0x1000);
        func_80024F70(&D_800B72E8, &v, (SVECTOR *)&D_800B67D0, &d->out[i]);
        d->out[i].vx >>= 1;
        d->out[i].vz >>= 1;
        d->vel[i].vx = func_800754C8(10) - 5;
        d->vel[i].vy = func_800754C8(10) - 5 + y;
        d->vel[i].vz = func_800754C8(10) - 5;
        d->angle[i] = func_800754C8(0x1000);
        d->unk128[i] = func_80072734((s16)(func_800754C8(0x200) - 0x100), 0, n);
        if ((s16)func_800754C8(2)) {
            d->unk14A[i] = 1;
        } else {
            d->unk14A[i] = 4;
        }
    } while (i--);
}

typedef struct {
    SVECTOR pos;
    SVECTOR p[16];
    SVECTOR vel[16];
    s16 angle[16];
    s16 spin[16];
    s16 size;
    u8 tex[32];
    s16 life;
    s16 count;
} Unk8004DFC0;

void func_8004DFC0(void) {
    Unk8004DFC0 *d = (Unk8004DFC0 *)D_800B6DE0->vals;
    POLY_FT4 *p = (POLY_FT4 *)D_800B7140;
    s16 sxy[2];
    Unk8015EB78 *tex;
    s32 r;
    s32 s;
    s32 c;
    s16 i;

    if ((u8 *)p - D_800B70A8 < 0xD800 - d->count * 40) {
        PushMatrix();
        D_800B72C0.vx = d->pos.vx - D_800B6E00.vx;
        D_800B72C0.vy = d->pos.vy - D_800B6E00.vy;
        D_800B72C0.vz = d->pos.vz - D_800B6E00.vz;
        ApplyMatrix(&D_80169F78, &D_800B72C0, &D_801C9980);
        SetRotMatrix(&D_80169F78);
        func_80085EA0(&D_801F9644, &D_801C9980);
        SetTransMatrix(&D_801F9644);
        i = d->count;
        while (i-- != 0) {
            D_800B6F30 = RotTransPers(&d->p[i], (s32 *)sxy, &D_800B6A90, &D_800B7198);
            if ((s16)func_80024664(0x100) == 0) {
                d->p[i].vx += d->vel[i].vx;
                d->p[i].vy += d->vel[i].vy;
                d->p[i].vz += d->vel[i].vz;
                r = d->size * D_800B71C0 / D_800B6F30;
                d->angle[i] += d->spin[i];
                s = (D_800982E4[d->angle[i] & 0xFFF] * (s16)r) >> 12;
                c = (D_800982E4[(d->angle[i] + 0x400) & 0xFFF] * (s16)r) >> 12;
                p->x1 = sxy[0] - s;
                p->y1 = c + sxy[1];
                p->x2 = s + sxy[0];
                p->y2 = sxy[1] - c;
                p->x3 = sxy[0] - c;
                p->y3 = sxy[1] - s;
                p->x0 = c + sxy[0];
                p->y0 = s + sxy[1];
                tex = &D_8015EB78[d->tex[i]];
                *(u32 *)&p->u0 = *(u32 *)&tex->u0;
                *(u32 *)&p->u1 = *(u32 *)&tex->u1;
                *(u16 *)&p->u2 = *(u16 *)&tex->u2;
                *(u16 *)&p->u3 = *(u16 *)&tex->u3;
                SetPolyFT4(p);
                SetSemiTrans(p, 1);
                SetShadeTex(p, 1);
                if (d->p[i].vy < 0) {
                    d->p[i].vy = 0;
                }
                d->vel[i].vy -= 4;
                p->r0 = 0xFF;
                p->g0 = 0;
                p->b0 = 0;
                AddPrim(D_800B7018 + (D_800B6F30 >> 3), p++);
            }
        }
        D_800B7140 = p;
        PopMatrix();
        if (--d->life > 0) {
            return;
        }
    }
    func_8007345C();
}

s32 func_8004E3E4(SVECTOR *a, SVECTOR *p, SVECTOR *b, VECTOR *q, VECTOR *r) {
    s32 qpx = q->vx - p->vx;
    s32 qpy = q->vy - p->vy;
    s32 qpz = q->vz - p->vz;
    s32 rqx = r->vx - q->vx;
    s32 rqy = r->vy - q->vy;
    s32 rqz = r->vz - q->vz;
    s32 ax = a->vx - p->vx;
    s32 ay = a->vy - p->vy;
    s32 az = a->vz - p->vz;
    s32 bx = b->vx - p->vx;
    s32 by = b->vy - p->vy;
    s32 bz = b->vz - p->vz;
    s32 qy, qz, by2, bx2, bz2, qx, ry, rx, rz;
    s32 num, den;

    if (ax == 0 || ay == 0 || az == 0) {
        return 0;
    }
    qy = (qpy << 12) / ay;
    qz = (qpz << 12) / az;
    by2 = (by << 12) / ay;
    bx2 = (bx << 12) / ax;
    bz2 = (bz << 12) / az;
    qx = (qpx << 12) / ax;
    ry = (rqy << 12) / ay;
    rx = (rqx << 12) / ax;
    rz = (rqz << 12) / az;
    num = (((((qy - qz) * (by2 - bx2)) >> 12) - (((by2 - bz2) * (qy - qx)) >> 12)) * (by2 - bz2)) >> 12;
    den = (((ry - rx) * (by2 - bz2)) >> 12) - (((ry - rz) * (by2 - bx2)) >> 12);
    if (den == 0) {
        return 0;
    }
    return (num << 12) / den;
}

s16 func_8004E6D8(SVECTOR *a, SVECTOR *b, SVECTOR *c) {
    s32 bx = b->vx;
    s32 by = b->vy;

    return (by - a->vy) * (c->vx - bx) > (bx - a->vx) * (c->vy - by);
}

void func_8004E720(SVECTOR *a, SVECTOR *b, SVECTOR *c, DVECTOR *out0, DVECTOR *out1, DVECTOR *out2, DVECTOR *out3) {
    SVECTOR p0;
    SVECTOR p1;
    VECTOR va;
    VECTOR vb;
    s32 x0, y0, x1, y1;
    s32 wx, wy;
    s16 dx;
    s16 dy;
    s16 len;
    s16 d;

    RotTrans(a, &va, &D_800B7198);
    d = func_80025634(a, b) >> 2;
    if ((D_800B7198 & -0x2000) || va.vz < 8 || func_80025B40(va.vx) > va.vz) {
        D_800B7198 = -0x2000;
        return;
    }
    RotTrans(c, &vb, &D_800B7198);
    if ((D_800B7198 & -0x2000) || vb.vz < 8 || func_80025B40(vb.vx) > vb.vz) {
        D_800B7198 = -0x2000;
        return;
    }
    x0 = D_800B71C0 * va.vx / va.vz;
    y0 = D_800B71C0 * va.vy / va.vz;
    x1 = D_800B71C0 * vb.vx / vb.vz;
    y1 = D_800B71C0 * vb.vy / vb.vz;
    dx = vb.vx - va.vx;
    dy = vb.vy - va.vy;
    D_800B6F30 = va.vz >> 2;
    p0.vx = x0 + D_800B70E8 / 2;
    p0.vy = y0 + D_800B71C8 / 2;
    p1.vx = x1 + D_800B70E8 / 2;
    p1.vy = y1 + D_800B71C8 / 2;
    len = SquareRoot0(dx * dx + dy * dy);
    if (len == 0) {
        return;
    }
    wx = dx * D_800B71C0 * d / (len * D_800B6F30);
    wy = dy * D_800B71C0 * d / (len * D_800B6F30);
    out0->vx = wy + p1.vx;
    out0->vy = p1.vy - wx;
    out1->vx = p1.vx - wy;
    out1->vy = wx + p1.vy;
    out2->vx = p0.vx - wy;
    out2->vy = wx + p0.vy;
    out3->vx = wy + p0.vx;
    out3->vy = p0.vy - wx;
}

extern SVECTOR D_801F6C8C[4];
extern u16 D_800B6D20;

s16 func_8004ED08(void *a, SVECTOR *pos, SVECTOR *b, s32 c);

s32 func_8004EB78(Unk8004EB78 *o) {
    Unk801F7548 *self;
    SVECTOR *tri[4];
    SVECTOR unused;
    SVECTOR v;
    SVECTOR n;

    if ((u32)D_801F7540[2] < 8) {
        return;
    }
    self = (Unk801F7548 *)D_801F7540[2]->vals;
    D_800B72E8.vx = o->x + o->dx;
    D_800B72E8.vy = o->y + o->dy;
    D_800B72E8.vz = o->z + o->dz;
    if (func_8004ED08((u8 *)&self->unk378, &D_800B72E8, &o->unk34, o->unk3C)) {
        tri[0] = &D_801F6C8C[0];
        tri[1] = &D_801F6C8C[1];
        tri[2] = &D_801F6C8C[2];
        tri[3] = &D_801F6C8C[3];
        v.vx = self->unk10.vx;
        v.vy = self->unk10.vy;
        v.vz = self->unk10.vz;
        func_80025860(&v);
        v.vx = D_800B6E00.vx + ((v.vx * 0x800) >> 12);
        v.vy = D_800B6E00.vy + ((v.vy * 0x800) >> 12);
        v.vz = D_800B6E00.vz + ((v.vz * 0x800) >> 12);
        func_80024914(&D_801F6C8C[0], &D_801F6C8C[1], &D_801F6C8C[2], &n);
        func_80056E74(&v, &n, 0);
        func_80055ED4(&v, &n, D_800B6D20);
        return -1;
    }
    return 0;
}

typedef struct {
    SVECTOR *v[4];
    u16 tex;
    u16 code;
    u8 pad14[8];
} Unk8004ED08_Face;

typedef struct {
    u8 pad0[6];
    u16 count;
    Unk8004ED08_Face faces[1];
} Unk8004ED08_Model;

s16 func_8004ED08(from, pos, rot, id)
void *from;
SVECTOR *pos;
SVECTOR *rot;
s16 id;
{
    DVECTOR p[4];
    s32 best = 65000;
    Unk8004ED08_Face *hit = NULL;
    Unk8004ED08_Model *m;
    Unk8004ED08_Face *f;
    s16 n;
    s16 side;
    s16 dist;

    D_800B72C0.vx = pos->vx - D_800B6E00.vx;
    D_800B72C0.vy = pos->vy - D_800B6E00.vy;
    D_800B72C0.vz = pos->vz - D_800B6E00.vz;
    PushMatrix();
    ApplyMatrix(&D_80169F78, &D_800B72C0, &D_801C9980);
    func_8002702C(rot, &D_801F9644);
    MulMatrix2(&D_80169F78, &D_801F9644);
    SetRotMatrix(&D_801F9644);
    func_80085EA0(&D_801F9644, &D_801C9980);
    SetTransMatrix(&D_801F9644);
    RotTrans((SVECTOR *)&D_800B67D0, &D_801F6C7C, &D_800B6A90);
    if (D_801F6C7C.vz < -0x1000) {
        PopMatrix();
        return 0;
    }
    if (D_801F6C7C.vz > 0x4000) {
        PopMatrix();
        return 0;
    }
    m = (Unk8004ED08_Model *)D_801F9A5C[id];
    if (m == NULL) {
        return 0;
    }
    n = m->count;
    f = m->faces;
    while (n--) {
        if (f->v[3] != (SVECTOR *)-1) {
            RotTransPers4(f->v[0], f->v[1], f->v[2], f->v[3], (s32 *)&p[0], (s32 *)&p[1], (s32 *)&p[2], (s32 *)&p[3], &D_800B6A90, &D_800B7198);
            if (!(D_800B7198 & -0x2000)) {
                side = func_8004E6D8(from, (SVECTOR *)&p[0], (SVECTOR *)&p[1]);
                if (side == func_8004E6D8(from, (SVECTOR *)&p[1], (SVECTOR *)&p[2]) && side == func_8004E6D8(from, (SVECTOR *)&p[2], (SVECTOR *)&p[3]) && side == func_8004E6D8(from, (SVECTOR *)&p[3], (SVECTOR *)&p[0])) {
                    RotTransSV(f->v[0], &D_800B72E8, &D_800B7198);
                    dist = func_80025634(&D_800B72E8, &D_800B6E00);
                    if (dist < best) {
                        best = dist;
                        hit = f;
                    }
                }
            }
        } else {
            D_800B6F30 = RotTransPers3(f->v[0], f->v[1], f->v[2], (s32 *)&p[0], (s32 *)&p[1], (s32 *)&p[2], &D_800B6A90, &D_800B7198);
            if (!(D_800B7198 & -0x2000)) {
                side = func_8004E6D8(from, (SVECTOR *)&p[0], (SVECTOR *)&p[1]);
                if (side == func_8004E6D8(from, (SVECTOR *)&p[1], (SVECTOR *)&p[2]) && side == func_8004E6D8(from, (SVECTOR *)&p[2], (SVECTOR *)&p[0])) {
                    RotTransSV(f->v[0], &D_800B72E8, &D_800B7198);
                    dist = func_80025634(&D_800B72E8, &D_800B6E00);
                    if (dist < best) {
                        best = dist;
                        hit = f;
                    }
                }
            }
        }
        f++;
    }
    if (best == 65000) {
        PopMatrix();
        return 0;
    }
    func_8002702C(rot, &D_801F9644);
    ApplyMatrix(&D_801F9644, hit->v[0], &D_801F6C7C);
    D_801F6C8C[0].vx = D_801F6C7C.vx;
    D_801F6C8C[0].vy = D_801F6C7C.vy;
    D_801F6C8C[0].vz = D_801F6C7C.vz;
    ApplyMatrix(&D_801F9644, hit->v[1], &D_801F6C7C);
    D_801F6C8C[1].vx = D_801F6C7C.vx;
    D_801F6C8C[1].vy = D_801F6C7C.vy;
    D_801F6C8C[1].vz = D_801F6C7C.vz;
    ApplyMatrix(&D_801F9644, hit->v[2], &D_801F6C7C);
    D_801F6C8C[2].vx = D_801F6C7C.vx;
    D_801F6C8C[2].vy = D_801F6C7C.vy;
    D_801F6C8C[2].vz = D_801F6C7C.vz;
    if (hit->v[3] != (SVECTOR *)-1) {
        ApplyMatrix(&D_801F9644, hit->v[3], &D_801F6C7C);
        D_801F6C8C[3].vx = D_801F6C7C.vx;
        D_801F6C8C[3].vy = D_801F6C7C.vy;
        D_801F6C8C[3].vz = D_801F6C7C.vz;
    }
    D_800B6D20 = hit->tex;
    PopMatrix();
    return best;
}

typedef struct {
    SVECTOR *v[4];
    u16 tex;
    u16 code;
} Unk8004F238_Face;

typedef struct {
    Unk8004F238_Face *faces;
    u8 pad4[6];
    s16 mark;
} Unk8004F238_Cell;

extern u16 D_800BD62E;
extern u16 D_800BD630;
extern DVECTOR D_80096F90[];

s32 func_8004F238(SVECTOR *from, VECTOR *to) {
    SVECTOR c;
    DVECTOR p[4];
    VECTOR pos;
    SVECTOR dir;
    s32 i;
    s16 k;
    s16 mark = D_800B6CC8;
    Unk8004F238_Face *found = NULL;
    Unk801F7548 *w;
    Unk8004F238_Face *f;
    Unk8004F238_Cell *cell;
    u16 x;
    u16 z;
    u16 code;
    u16 tex;
    s16 side;
    s32 best;
    s32 dist;

    if ((u32)D_801F7540[2] < 8) {
        return;
    }
    w = (Unk801F7548 *)D_801F7540[2]->vals;
    SetRotMatrix(&D_80169F78);
    SetTransMatrix(&D_80169F78);
    best = 0x4000;
    pos.vx = from->vx;
    pos.vy = from->vy;
    pos.vz = from->vz;
    dir.vx = ((SVECTOR *)to)->vx;
    dir.vy = ((SVECTOR *)to)->vy;
    dir.vz = ((SVECTOR *)to)->vz;
    func_80025860(&dir);
    i = 0x1F;
    do {
        k = 8;
        do {
            x = ((pos.vx >> 9) + D_800BD62E) + D_80096F90[k].vx;
            z = ((pos.vz >> 9) + D_800BD630) + D_80096F90[k].vy;
            if (x < D_800BD632 && z < D_800BD634) {
                cell = (Unk8004F238_Cell *)D_800BD644 + D_800BD632 * z + x;
                if (cell->mark != mark) {
                    f = cell->faces;
                    cell->mark = mark;
                    if (f != NULL) {
                        do {
                            tex = f->tex / 60u;
                            if ((tex >> 6) == 6 && (tex & 0x20)) {
                                continue;
                            }
                            code = f->code & 0x7F;
                            if (code > 0x2C) {
                                continue;
                            }
                            if (f->v[3] != (SVECTOR *)-1) {
                                if (code == 11) {
                                    func_8004E720(f->v[0], f->v[1], f->v[3], &p[0], &p[1], &p[2], &p[3]);
                                } else {
                                    RotTransPers4(f->v[0], f->v[1], f->v[2], f->v[3], (s32 *)&p[0], (s32 *)&p[1], (s32 *)&p[2], (s32 *)&p[3], &D_800B6A90, &D_800B7198);
                                }
                                if (!(D_800B7198 & -0x2000)) {
                                    side = func_8004E6D8((SVECTOR *)w->pad18, (SVECTOR *)&p[0], (SVECTOR *)&p[1]);
                                    if (side == func_8004E6D8((SVECTOR *)w->pad18, (SVECTOR *)&p[1], (SVECTOR *)&p[2]) && side == func_8004E6D8((SVECTOR *)w->pad18, (SVECTOR *)&p[2], (SVECTOR *)&p[3]) && side == func_8004E6D8((SVECTOR *)w->pad18, (SVECTOR *)&p[3], (SVECTOR *)&p[0])) {
                                        func_8003E6F4((Unk8004D4A0 *)f, &c);
                                        dist = func_80025634(from, &c);
                                        if (dist < best) {
                                            best = dist;
                                            found = f;
                                        }
                                    }
                                }
                            } else {
                                RotTransPers3(f->v[0], f->v[1], f->v[2], (s32 *)&p[0], (s32 *)&p[1], (s32 *)&p[2], &D_800B6A90, &D_800B7198);
                                if (!(D_800B7198 & -0x2000)) {
                                    side = func_8004E6D8((SVECTOR *)w->pad18, (SVECTOR *)&p[0], (SVECTOR *)&p[1]);
                                    if (side == func_8004E6D8((SVECTOR *)w->pad18, (SVECTOR *)&p[1], (SVECTOR *)&p[2]) && side == func_8004E6D8((SVECTOR *)w->pad18, (SVECTOR *)&p[2], (SVECTOR *)&p[0])) {
                                        func_8003E6F4((Unk8004D4A0 *)f, &c);
                                        dist = func_80025634(from, &c);
                                        if (dist < best) {
                                            best = dist;
                                            found = f;
                                        }
                                    }
                                }
                            }
                        } while (!((f++)->code & 0x80));
                    }
                }
            }
        } while (k--);
        if (found != NULL) {
            break;
        }
        pos.vx += dir.vx >> 3;
        pos.vy += dir.vy >> 3;
        pos.vz += dir.vz >> 3;
    } while (i--);
    return (s32)found;
}

typedef struct {
    u8 pad0[0x14];
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 unk1A;
    u8 pad1C[0x26A];
    u8 unk286;
} Unk8004F6F4;

void func_8004F6F4(Unk8004F6F4 *p) {
    if (p->unk286 == 6) {
        p->unk14 = -175;
        p->unk18 = 350;
    } else {
        p->unk14 = -150;
        p->unk18 = 300;
    }
    p->unk16 = -350;
    p->unk1A = 700;
}

typedef struct {
    u8 pad0[0x1C6];
    u16 unk1C6;
} Unk8004F734;

void func_8004F734(Unk8004F734 *p) {
    s16 r;

    if (p->unk1C6 == 0x9240) {
        func_80065E44(0x42, p);
    } else {
        r = func_800754C8(2);
        D_800B6A74 = (D_800B6A74 + r + 1) % 7;
        func_80065E44(D_800B6A74 + 0x43, p);
    }
}

extern SVECTOR D_800B65F4;
extern SVECTOR D_800B65FC;
extern void *D_801F9ABC;

void func_8004F7DC(SVECTOR *base, SVECTOR *rot) {
    SVECTOR out;
    SVECTOR unused;

    if (D_800B7430 == 0) {
        func_800247D0(rot, &D_800B65F4, base, &out);
    } else {
        func_800247D0(rot, &D_800B65FC, base, &out);
    }
    func_80020030(D_801F9ABC, &out, rot);
}

extern SVECTOR D_800B6604;
extern void *D_801F9A94;

void func_8004F844(SVECTOR *base, SVECTOR *rot) {
    SVECTOR out;
    SVECTOR v = D_800B6604;
    SVECTOR unused;

    func_800247D0(rot, &v, base, &out);
    func_8001F90C(D_801F9A94, &out, rot, 0);
}

typedef struct {
    SVECTOR pos;
    u8 pad8[0x38];
    s32 unk40;
    u8 pad44[0x1C4];
    s16 unk208;
} Unk8004F8B8;

void func_8004F8B8(void) {
    Unk8004F8B8 *p = (Unk8004F8B8 *)D_800B6DE0->vals;
    s16 pos[2];

    p->pos.vy += 0x20;
    func_8003E8A4(&p->pos, pos);
    pos[1] -= 0x22;
    pos[0] -= 0x1C;
    func_80076478(pos[0], pos[1], "CRASHED", 2000, 1500, D_800B63E8, D_800B63E0);
    func_80076EF4(pos[0], pos[1] + 0x20, p->unk208, 2000, 1500, D_800B63E8, D_800B63E0);
    if (p->unk40-- < 0) {
        func_8005415C(p);
        func_8007345C();
    }
}

void func_8004F8B8(void);

typedef struct {
    u8 pad0[0x40];
    s32 unk40;
} Unk8004F9B4;

void func_8004F9B4(void) {
    struct Task *t = D_800B6DE0;

    ((Unk8004F9B4 *)t->vals)->unk40 = 300;
    if (t->func == D_800B7350) {
        TRAP();
    } else {
        t->func = func_8004F8B8;
    }
}

typedef struct {
    u8 pad0[0x208];
    s16 unk208;
    s16 unk20A;
    u8 pad20C[0x42];
    s16 unk24E;
    u16 unk250;
    u8 pad252[0xC];
    s16 unk25E;
    s16 unk260;
} Unk8004FA04;

void func_80051048();

s32 func_8004FA04(void) {
    Unk8004FA04 *d = (Unk8004FA04 *)D_800B6DE0->vals;

    if (D_800B6B00 == 0) {
        return;
    }
    if (d->unk24E == 0) {
        return;
    }
    if ((d->unk250 & 0xF) + 1 != D_800B6B00) {
        return;
    }
    if (d->unk25E == -1) {
        return;
    }
    d->unk20A = d->unk25E;
    d->unk208 = d->unk260;
    d->unk25E = -1;
    func_80051048(d);
}

typedef struct {
    u8 pad0[0x10];
    u8 unk10;
    u8 unk11;
    u8 unk12;
    u8 pad13[0x2C];
    u8 unk3F;
    u8 pad40[0x204];
    s16 unk244;
    u8 pad246[0x56];
    s16 unk29C;
    s16 unk29E;
} Unk8004FA88;

void func_8004FA88(Unk8004FA88 *obj) {
    if (obj->unk29E != 0x1000) {
        obj->unk29E = func_80025570(obj->unk29E, 0x1000, 0x200);
    }
}

s32 func_8004FAC4(void) {
    Unk8004FA88 *p = (Unk8004FA88 *)D_800B6DE0->vals;

    if ((u32)D_801F7540[2] < 8) {
        return 0;
    }
    if (p->unk29C != 0) {
        func_8004FA88(p);
        p->unk29C--;
        return 0;
    }
    if (p->unk10 != 0) {
        if (p->unk10 == 2) {
            p->unk244 -= p->unk11;
            if (p->unk29E == 0x1000 && p->unk12 == 0) {
                p->unk29E = 0x1FFF;
            } else {
                func_8004FA88(p);
            }
            if (p->unk3F != 0) {
                if (p->unk12 != 0) {
                    func_8004DD70((SVECTOR *)p, 200, 0x1000);
                    func_8004DD70((SVECTOR *)p, 600, 0x1000);
                } else {
                    func_8004DD70((SVECTOR *)p, 400, 0x200);
                }
            }
            return p->unk244 <= 0;
        }
    }
    func_8004FA88(p);
    return 0;
}

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 pad6;
    u16 unk8;
    u16 unkA;
    u16 unkC;
    u8 padE[0x12];
} Unk80095F88;

extern Unk80095F88 D_80095F88[];

void func_8004FBEC(Unk8004FBEC *p, s16 i) {
    p->unk1EC = D_80095F88[i].unk0;
    p->unk1EE = D_80095F88[i].unk2;
    p->unk1F0 = D_80095F88[i].unk4;
    p->unk1D4 = D_80095F88[i].unk8;
    p->unk1D6 = D_80095F88[i].unkA;
    p->unk1D8 = D_80095F88[i].unkC;
}

typedef struct {
    u8 pad0[0x268];
    s16 unk268;
} Unk8004FC84_T;

typedef struct {
    u8 pad0[0x13];
    u8 unk13;
    u8 pad14[0x232];
    s16 unk246;
} Unk8004FC84;

void func_8004FC84(Unk8004FC84 *p) {
    s16 k = p->unk246;
    s16 a = k * 85;
    s16 b;
    SVECTOR v;
    Unk8004FC84_T *t;
    SVECTOR **q;
    s16 r;
    s16 u;

    if ((u32)D_801F7540[2] >= 8) {
        b = a + 0x400;
        t = (Unk8004FC84_T *)D_801F7540[2]->vals;
        if (k == 1) {
            t->unk268 = p->unk13;
        }
        func_80025D44(&D_800B6E00, p, b, &v);
        r = func_800754C8(0x100);
        u = v.vx - 0x80;
        r += u;
        v.vx = r;
        r = func_800754C8(0x100);
        u = v.vz - 0x80;
        r += u;
        v.vz = r;
        q = (SVECTOR **)func_8003EB60(&v);
        if (q != NULL) {
            func_80024914(q[0], q[1], q[2], &D_800B73F8);
            func_80056E74(&v, &D_800B73F8, 0);
            func_800565F0(&v);
            func_800577F8(&v, q);
            func_80065E44(0x2D, p);
            func_8006684C((s16)func_800754C8(2) + 0x3A, p);
        }
    }
}

typedef struct {
    SVECTOR pos;
    s16 unk8;
    u8 padA[9];
    u8 unk13;
    u8 pad14[0x20];
    SVECTOR rot;
    s16 unk3C;
    u8 unk3E;
    u8 unk3F;
    s32 unk40;
    u8 pad44[0x24];
    u8 unk68[8];
    SVECTOR unk70;
    u8 pad78[0x128];
    s16 unk1A0;
    u8 pad1A2[6];
    u8 anim[6];
    s16 unk1AE;
    u8 pad1B0[0x22];
    u8 unk1D2;
    u8 pad1D3;
    SVECTOR unk1D4;
    SVECTOR unk1DC;
    SVECTOR unk1E4;
    SVECTOR unk1EC;
    s32 unk1F4;
    u8 pad1F8[8];
    struct Task *unk200;
    s32 unk204;
    s16 unk208;
    s16 unk20A;
    u16 unk20C;
    s16 unk20E;
    s16 unk210;
    u16 unk212;
    u16 unk214;
    s16 unk216;
    s16 unk218;
    s16 unk21A;
    u8 pad21C[2];
    u16 unk21E;
    s16 unk220;
    u8 pad222[4];
    s16 unk226;
    s16 unk228;
    u8 pad22A[4];
    s16 unk22E;
    u8 pad230[2];
    s16 unk232;
    s16 unk234[7];
    s16 unk242;
    s16 unk244;
    s16 unk246;
    s16 unk248;
    s16 unk24A;
    s16 unk24C;
    u8 pad24E[2];
    s16 unk250;
    s16 unk252[3];
    s16 unk258[2];
    u8 pad25C[2];
    s16 unk25E;
    s16 unk260;
    u8 unk262;
    u8 unk263;
    u8 unk264;
    u8 pad265;
    u8 unk266[4];
    u8 unk26A[4];
    u8 pad26E[0x10];
    u8 unk27E;
    u8 pad27F;
    u8 unk280;
    u8 unk281;
    u8 unk282;
    u8 pad283;
    u8 unk284;
    u8 unk285;
    u8 unk286;
    u8 pad287;
    u8 unk288;
    u8 unk289;
    u8 pad28A[2];
    s16 unk28C;
    s16 unk28E;
    u8 unk290;
    u8 unk291;
    u8 unk292;
    u8 unk293;
    u16 unk294;
} Unk80051048_Obj;

typedef struct {
    u16 a[32];
    u16 b[64];
} Unk80051048_Row;

typedef struct {
    u8 pad0[0x268];
    s16 unk268;
} Unk8004FDC4_Vals;

typedef struct {
    char name[0x10];
    s16 unk10;
    u8 pad12[6];
} Unk800969C0;

typedef struct {
    char name[0xC];
    s16 x;
    s16 y;
    s16 z;
    u8 pad12[2];
} Unk80096728;

typedef struct {
    char name[0x10];
    s16 x;
    s16 y;
    s16 z;
    u8 pad16[0xA];
} Unk80095F78;

extern Unk800969C0 D_800969C0[];
extern Unk80096728 D_80096728[];
extern Unk80095F78 D_80095F78[];
extern s32 D_80094BB0[];
extern s16 D_800B6F98;
typedef struct {
    s16 unk0;
    s16 unk2;
    u8 pad4[0xE];
} Unk80096104;

extern Unk80096104 D_80096104[];
extern u16 D_800B6D90;
extern Unk8005A018 D_801F7818;
extern s16 D_801F7808;
extern s16 D_801F7816;
extern s16 D_801F7806;
extern s16 D_801F7814;
extern s16 D_801F780C;
extern s16 D_80095F70[];

s16 func_8004FDC4(Unk80051048_Obj *o, s16 a, s16 b) {
    Unk8004FDC4_Vals *t;
    Unk8005A018 *q;
    struct Task *task;
    s32 dist;
    s16 ret = 0;
    s16 k;

    if ((u32)D_801F7540[2] < 8) {
        return 1;
    }
    t = (Unk8004FDC4_Vals *)D_801F7540[2]->vals;
    switch (a) {
    case 0x44:
        if (b > 0) {
            t->unk268 = b;
        } else {
            if (b == -2) {
                func_80059F58();
            }
            func_80059F58();
        }
        o->unk20A++;
        ret = -1;
        break;
    case 0x40:
        o->unk28C = b;
        o->unk28E = b;
        o->unk290 = 1;
        o->unk20A++;
        ret = -1;
        break;
    case 0x30:
        o->unk266[o->unk27E] = o->unk208;
        o->unk26A[o->unk27E++] = o->unk20A + 1;
        o->unk208 = b - 1;
        o->unk20A = 0;
        ret = -1;
        break;
    case 0x31:
        if (o->unk27E == 0) {
            o->unk20A++;
            ret = -1;
            break;
        }
        o->unk27E--;
        o->unk208 = o->unk266[o->unk27E];
        o->unk20A = o->unk26A[o->unk27E];
        ret = -1;
        break;
    case 0x47:
        k = 0x100 - b;
        D_800B72E8.vx = D_800B6E70[k].x;
        D_800B72E8.vy = D_800B6E70[k].y + 300;
        D_800B72E8.vz = D_800B6E70[k].z;
        D_800B73F8.vx = o->pos.vx;
        D_800B73F8.vy = o->pos.vy + 300;
        D_800B73F8.vz = o->pos.vz;
        func_8005C678(&D_800B73F8, &D_800B72E8, -2, NULL);
        o->unk20A++;
        ret = -1;
        break;
    case 0x3A:
        if (b == 2) {
            q = &D_801F7818;
        } else {
            D_800B73E8 = b;
            q = D_801F77E8;
        }
        q->unk20 = 0;
        q->unk22 = -1;
        q->unk2C = b;
        q->unk1E = 1;
        q->unk2E = D_800B7290;
        o->unk20A++;
        ret = -1;
        break;
    case 0x3B:
        D_801F77E8[0].unk20 = 1;
        D_801F77E8[0].unk2E = b;
        D_801F77E8[0].unk1E = 1;
        D_801F77E8[0].unk2C = D_801F77E8[0].unk24;
        o->unk20A++;
        ret = -1;
        break;
    case 0x2D:
        k = b - 1;
        switch (k) {
        case 0:
            func_80060130((SVECTOR *)o);
            func_800532A4(o);
            break;
        case 1:
            func_80052CD8(o);
            break;
        case 2:
            if (o->unk3F != 0) {
                func_80060130((SVECTOR *)o);
            }
            func_80053014(o);
            break;
        case 3:
            func_80060130((SVECTOR *)o);
            func_8004FC84(o);
            break;
        case 4:
            func_80052E50(o);
            break;
        case 5:
            func_80052D94(o);
            break;
        }
        o->unk20A++;
        ret = -1;
        break;
    case 0x2C:
        o->unk252[b - 1] = ((Unk80051048_Row *)D_800B7100)[o->unk208].a[o->unk20A + 1];
        o->unk258[b - 1] = ((Unk80051048_Row *)D_800B7100)[o->unk208].b[o->unk20A + 1];
        o->unk20A += 2;
        ret = -1;
        break;
    case 0x2:
        o->unk21E = b & 0xF;
        o->unk3E = 0;
        break;
    case 0x38:
        o->unk226 = -1;
        o->unk20A++;
        ret = -1;
        break;
    case 0x36:
        o->unk226 = D_800B6F98;
        o->unk20A++;
        ret = -1;
        break;
    case 0x0:
    case 0xF:
        o->unk216 = 2;
        break;
    case 0x27:
        func_800659E0(b, D_800B6DE0);
        o->unk20A++;
        ret = -1;
        break;
    case 0x29:
        o->unk13 = b;
        o->unk20A++;
        ret = -1;
        break;
    case 0xE:
        o->unk218 = b - 1;
        o->unk21A = o->unk208;
        o->unk20A++;
        ret = -1;
        break;
    case 0x34:
        D_800B6B00 = 0x12;
        o->unk25E = -1;
        o->unk20A++;
        ret = -1;
        break;
    case 0x33:
        o->unk25E = b - 1;
        o->unk260 = o->unk208;
        o->unk20A++;
        ret = -1;
        break;
    case 0x3:
        o->unk22E = b;
        o->unk20A++;
        ret = -1;
        break;
    case 0x23:
        func_8003D51C(b - 1);
        o->unk20A++;
        ret = -1;
        break;
    case 0xC:
        func_8002090C(o->unk68, &o->unk1DC);
        func_80031C00((Unk80031C00 *)o);
        o->unk40 = 0;
        o->unk24A = D_800969C0[b - 1].unk10;
        break;
    case 0x22:
        o->unk24C = (s16)((o->rot.vy - D_800B71B8[o->unk1A0].unk80[0].vy) << 4) >> 4;
        o->unk3F = 0xFF;
        func_8002090C(o->unk68, &o->unk1DC);
        o->unk40 = 0;
        o->unk24A = D_800969C0[b - 1].unk10;
        break;
    case 0x3E:
        o->unk8 = -1;
        o->unk20A++;
        ret = -1;
        break;
    case 0x48:
        o->unk200 = 0;
        o->unk204 = -1;
        o->unk20A++;
        ret = -1;
        break;
    case 0x3D:
        task = (struct Task *)func_8005490C((Unk800462F0_Obj *)o, o->rot.vy, b, o->unk226, o->unk242);
        if (task != NULL) {
            Unk80051048_Obj *e = (Unk80051048_Obj *)task->vals;

            e->unk200 = D_800B6DE0;
            e->unk204 = D_800B6DE0->id;
        }
        o->unk20A++;
        ret = -1;
        break;
    case 0x3F:
        o->unk1D2 = b;
        o->unk20A++;
        ret = -1;
        break;
    case 0x41:
        k = 0x100 - b;
        func_8005490C(&D_800B6E70[k], -D_800B6E70[k].unk1A, D_800B6E70[k].unk10, o->unk226, k);
        o->unk20A++;
        ret = -1;
        break;
    case 0xD:
        func_8005490C((Unk800462F0_Obj *)o, o->rot.vy, b, o->unk226, o->unk242);
        o->unk20A++;
        ret = -1;
        break;
    case 0x24:
        o->unk1E4.vx = (b - 1) * 10;
        o->unk20A++;
        ret = -1;
        break;
    case 0x25:
        o->unk1E4.vy = (b - 1) * 10;
        o->unk20A++;
        ret = -1;
        break;
    case 0x26:
        o->unk1E4.vz = (b - 1) * 10;
        o->unk20A++;
        ret = -1;
        break;
    case 0x7:
        o->unk1A0 = b - 1;
        func_8003E550(&D_800B71B8[b - 1], 0, 1, &o->unk70, &D_800B72E8);
        o->unk1DC.vx = o->pos.vx - D_800B71B8[o->unk1A0].v[0].vx;
        o->unk1DC.vy = o->pos.vy - D_800B71B8[o->unk1A0].v[0].vy;
        o->unk1DC.vz = o->pos.vz - D_800B71B8[o->unk1A0].v[0].vz;
        o->unk20A++;
        ret = -1;
        break;
    case 0x2F:
        func_80031C00((Unk80031C00 *)o);
        break;
    case 0x2E:
        o->unk1A0 = b - 1;
        func_8003E550(&D_800B71B8[b - 1], 0, 1, &o->unk70, &D_800B72E8);
        o->unk1DC.vx = 0;
        o->unk1DC.vy = 0;
        o->unk1DC.vz = 0;
        func_80031C00((Unk80031C00 *)o);
        o->unk20A++;
        ret = -1;
        break;
    case 0x5:
        if (b == 1) {
            o->unk1EC.vx = func_800754C8(0x40) - 0x20;
            o->unk1EC.vy = func_800754C8(0x40) - 0x20;
            o->unk1EC.vz = func_800754C8(0x40) - 0x20;
        } else {
            o->unk1EC.vx = D_80095F78[b - 1].x;
            o->unk1EC.vy = D_80095F78[b - 1].y;
            o->unk1EC.vz = D_80095F78[b - 1].z;
        }
        o->unk20A++;
        ret = -1;
        break;
    case 0x1F:
        k = b - 1;
        switch (k) {
        case 13:
            o->unk293 = 0xFF;
            break;
        case 11:
            o->unk292 = 0xFF;
            break;
        case 0:
            o->unk289 = 1;
            break;
        case 8:
            o->unk289 = 0;
            break;
        case 6:
            o->unk288 = 1;
            break;
        case 7:
            o->unk1F4 = -1;
            if (o->unk290 == 0) {
                o->unk28C = 0;
            }
            break;
        case 1:
            o->unk284 = 0xFF;
            break;
        case 2:
            o->unk282 = 1;
            break;
        case 10:
            o->unk282 = 2;
            break;
        case 3:
            o->unk285 = 0xFF;
            break;
        case 4:
            o->unk286 = 5;
            D_800B70F0++;
            break;
        case 5:
            o->unk286 = 6;
            D_800B6E98++;
            break;
        case 9:
            o->unk280 = 0;
            break;
        }
        o->unk20A++;
        ret = -1;
        break;
    case 0x20:
        k = b - 1;
        switch (k) {
        case 13:
            o->unk293 = 0;
            break;
        case 11:
            o->unk292 = 0;
            break;
        case 0:
        case 8:
            o->unk289 = 0;
            break;
        case 7:
            o->unk1F4 = 0;
            o->unk220 = -1;
            break;
        case 6:
            o->unk288 = 0;
            break;
        case 1:
            o->unk284 = 0;
            break;
        case 2:
        case 10:
            o->unk282 = 0;
            break;
        case 3:
            o->unk285 = 0;
            break;
        case 9:
            o->unk280 = 0xFF;
            break;
        }
        o->unk20A++;
        ret = -1;
        break;
    case 0x1E:
        o->unk228 = b * 2;
        o->unk3F = 0xFF;
        func_8004F6F4((Unk8004F6F4 *)o);
        func_80035448(o->anim, D_80095F70[0], 0, 0x52, 4);
        o->unk262 = 0;
        break;
    case 0x4:
        func_80031C00((Unk80031C00 *)o);
        if (o->unk228 > 0) {
            o->unk228 = func_800754C8(0x40) + b * 8;
        } else {
            o->unk228 = b * 8;
        }
        break;
    case 0x28:
        func_80034DF4(o->anim, b - 1);
        o->unk20A++;
        ret = -1;
        break;
    case 0x1:
        func_8005AA2C(o, b - 1);
        o->unk20A++;
        ret = -1;
        break;
    case 0x1D:
        o->unk246 = b;
        o->unk248 = b;
        o->unk20A++;
        ret = -1;
        break;
    case 0x39:
        if (D_800B7430 == 7) {
            o->unk281 = 2;
        }
        o->unk20A++;
        ret = -1;
        break;
    case 0x6:
        o->unk208 = b - 1;
        o->unk20A = 0;
        ret = -1;
        break;
    case 0x21:
        if (b == 1) {
            o->unk1D4.vx = func_800754C8(0x100) - 0x80;
            o->unk1D4.vy = func_800754C8(0x100) - 0x80;
            o->unk1D4.vz = func_800754C8(0x100) - 0x80;
        } else {
            o->unk1D4.vx = D_80096728[b - 1].x;
            o->unk1D4.vy = D_80096728[b - 1].y;
            o->unk1D4.vz = D_80096728[b - 1].z;
        }
        o->unk20A++;
        ret = -1;
        break;
    case 0xA:
        D_801F9A44[b] = 0xFF;
        o->unk20A++;
        ret = -1;
        break;
    case 0x8:
        ret = -1;
        if (D_801F9A44[b] != 0) {
            o->unk20A++;
        } else {
            o->unk20A += 2;
        }
        break;
    case 0x14:
        ret = -1;
        if (o->unk234[b] != 0) {
            o->unk20A++;
        } else {
            o->unk20A += 2;
        }
        break;
    case 0x9:
        ret = -1;
        if (D_801F9A44[b] != 0) {
            o->unk20A += 2;
        } else {
            o->unk20A++;
        }
        break;
    case 0xB:
        o->unk20A = b - 1;
        ret = -1;
        break;
    case 0x46:
        o->unk294 = b * 100;
        o->unk20A++;
        ret = -1;
        break;
    case 0x45:
        if (func_80077398((Unk8002A35C *)o, (Unk8002A35C *)&D_800B6E00) > o->unk294) {
            o->unk20A = b - 1;
        } else {
            o->unk20A++;
        }
        ret = -1;
        break;
    case 0x13:
        o->unk234[b]--;
        o->unk20A++;
        ret = -1;
        break;
    case 0x12:
        o->unk234[b] = o->unk232;
        o->unk20A++;
        ret = -1;
        break;
    case 0x11:
        o->unk232 = b;
        o->unk20A++;
        ret = -1;
        break;
    case 0x16:
        o->unk3C = b;
        o->unk20A++;
        ret = -1;
        break;
    case 0x15:
        D_800B72E8.vx = o->pos.vx + o->unk1E4.vx;
        D_800B72E8.vy = o->pos.vy + o->unk1E4.vy;
        D_800B72E8.vz = o->pos.vz + o->unk1E4.vz;
        dist = func_80077398((Unk8002A35C *)&D_800B72E8, (Unk8002A35C *)&D_800B6E00);
        switch (b - 1) {
        case 0:
            if (dist > 1500) {
                func_80033518(&D_800B72E8);
            }
            break;
        case 1:
            func_80033D4C((Unk8002A35C *)&D_800B72E8);
            break;
        case 2:
            if (dist > 1500) {
                func_8005EDB8(&D_800B72E8);
            }
            break;
        case 3:
            if (o->unk3C == -1) {
                o->unk20A++;
            } else {
                func_8003E210(&D_800B72E8, &o->rot, o->unk3C, 0, func_800754C8(0x20), 0);
            }
            break;
        case 4:
            func_80059CF8(&D_800B72E8);
            break;
        case 5:
            func_80061F6C((Unk8002A35C *)&D_800B72E8, -1);
            break;
        case 6:
            if (dist > 1500) {
                func_8006AC48(&D_800B72E8);
            }
            break;
        case 7:
            if (dist > 1500) {
                func_80061F6C((Unk8002A35C *)&D_800B72E8, 0);
            }
            break;
        case 8:
            func_80058E28(&D_800B72E8);
            break;
        case 9:
            func_8006B800(&D_800B72E8);
            break;
        case 10:
            func_8006B95C(&D_800B72E8);
            break;
        case 11:
            break;
        }
        o->unk20A++;
        ret = -1;
        break;
    case 0x17:
        o->unk3F = 0xFF;
        o->unk246 = o->unk248;
        func_8004F6F4((Unk8004F6F4 *)o);
        func_8003553C((Anim *)o->anim, D_80096104[b - 1].unk0, 0, 0x52, 0x10);
        func_8004FBEC((Unk8004FBEC *)o, D_80096104[b - 1].unk2);
        o->unk20A++;
        ret = -1;
        break;
    case 0x35:
        D_800B6D90 = func_800754C8(b);
        break;
    case 0x19:
        o->unk3F = 0xFF;
        o->unk246 = o->unk248;
        func_8004F6F4((Unk8004F6F4 *)o);
        func_8003553C((Anim *)o->anim, D_80096104[b - 1].unk0, 0, 0x52, 8);
        func_8004FBEC((Unk8004FBEC *)o, D_80096104[b - 1].unk2);
        D_800B6D90 = 1;
        break;
    case 0x2A:
        if (b == 1 && o->unk291 == 0) {
            D_800B6BF0++;
            o->unk291 = 0xFF;
        }
        if (b == 2 && o->unk291 != 0) {
            D_800B6BF0--;
            o->unk291 = 0;
        }
        o->unk20A++;
        ret = -1;
        break;
    case 0x1A:
        func_8003D570(D_80094BB0[b - 1]);
        o->unk20A++;
        ret = -1;
        break;
    case 0x1B:
        o->unk244 = b;
        o->unk20A++;
        ret = -1;
        break;
    case 0x1C:
        o->unk1AE = b;
        o->unk20A++;
        ret = -1;
        break;
    }
    return ret;
}

INCLUDE_RODATA("asm/dh2/nonmatchings/game_46C30", D_800886B4);

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
} Unk80094CAC;

extern u16 D_800B6D90;
extern Unk80094CAC D_80094CAC[];

void func_80051048() {
    Unk80051048_Obj *o;
    s16 i;
    s16 r;
    s16 x;

    o = (Unk80051048_Obj *)D_800B6DE0->vals;
    i = 0;
    if (D_801F7540[2] == NULL) {
        return;
    }
    do {
        if (++i > 32) {
            return;
        }
        o->unk20E = ((Unk80051048_Row *)D_800B7100)[o->unk208].a[o->unk20A];
        x = ((Unk80051048_Row *)D_800B7100)[o->unk208].b[o->unk20A];
        D_800B6D90 = x;
        r = func_8004FDC4(o, o->unk20E, x);
        o->unk20C = D_800B6D90;
    } while (r);
    o->unk21E = D_800B6D90;
    o->unk40 = 0;
    o->unk210 = D_80094CAC[o->unk20E].unk4;
    o->unk212 = D_80094CAC[o->unk20E].unk0;
    o->unk214 = D_80094CAC[o->unk20E].unk2;
    o->unk262 = 0;
    o->unk263 = 0;
    o->unk264 = 0;
    if (o->unk210 == 0) {
        o->unk210 = 1;
    }
}

typedef struct {
    u8 unk0;
    u8 unk1;
} Unk801F9A56;

typedef struct {
    SVECTOR pos;
    s32 unk8;
    s32 magic;
    u8 unk10;
    u8 pad11;
    u8 unk12;
    u8 pad13[0x21];
    SVECTOR rot;
    u8 pad3C[4];
    s32 unk40;
    s16 floor;
    u8 pad46[0x162];
    u8 anim[2];
    u16 unk1AA;
    u8 pad1AC[8];
    u32 unk1B4;
    u8 pad1B8[0x1B];
    u8 unk1D3;
    u8 pad1D4[0x18];
    SVECTOR unk1EC;
    u8 pad1F4[0x14];
    s16 unk208;
    u8 pad20A[0x1E];
    s16 unk228;
    u8 pad22A[6];
    s16 unk230;
    u8 pad232[0x10];
    s16 unk242;
    u8 pad244[0xC];
    s16 unk250;
    u8 pad252[0x2D];
    u8 unk27F;
    u8 pad280[0xB];
    u8 unk28B;
    u8 pad28C[0xE];
    s16 unk29A;
    u8 pad29C[2];
    s16 unk29E;
} Unk800511BC;

extern s16 D_800B641C;
extern SVECTOR D_800B6614;
extern SVECTOR D_800B661C;
void func_8004DD70();
void func_8004DB64();

void func_800511BC(void) {
    Unk800511BC *p = (Unk800511BC *)D_800B6DE0->vals;
    SVECTOR a = D_800B6614;
    SVECTOR b = D_800B661C;
    VECTOR out;
    u16 visible = 0xFFFF;
    u16 n;
    s32 *e;

    if (p->magic != 0x12345678) {
        func_8005415C(p);
        func_8007345C();
        return;
    }
    if (((Unk801F9A56 *)&D_801F9A56)->unk0) {
        if (D_800B6CC8 & 0x40) {
            func_8003EA90(&p->pos, 0x100 - p->unk242, D_800B63E0);
        } else {
            func_8003EA90(&p->pos, p->unk208, D_800B63E8);
        }
    }
    if (p->unk1AA >= 0x58) {
        D_800B641C = p->unk1AA;
        func_8005415C(p);
        func_8007345C();
        return;
    }
    if (p->unk29A != 0) {
        if (p->unk29A < 0 || p->unk29A > 130) {
            func_8007345C();
            return;
        }
        p->unk29A--;
        if (p->unk29A < 20 && (p->unk29A & 1)) {
            visible = 0;
        }
        if (p->unk29A == 0) {
            func_8007345C();
            return;
        }
    }
    func_80027898(&p->rot, &D_801F9644);
    ApplyMatrix(&D_801F9644, &p->unk1EC, &out);
    p->pos.vx += D_800B639E * out.vx;
    p->pos.vy += D_800B639E * out.vy;
    p->pos.vz += D_800B639E * out.vz;
    if (p->unk250 == 0) {
        p->unk40 -= D_800B639E;
        if (p->unk40-- < 0) {
            p->unk40 = 120;
            func_80024F70(&p->rot, &b, &p->pos, &D_800B72E8);
            func_8004DD70(&D_800B72E8, 200, 0x200);
            e = (s32 *)D_800B73F0[p->unk1AA].p;
            n = (func_800754C8(140) * *e >> 12) + (*e * 3000 >> 12);
            if (n < p->unk1B4 && n != 0) {
                func_80035448(&p->anim, 0x42, n, 0x52, 1);
            }
        }
    }
    if (p->pos.vy > p->floor) {
        p->pos.vy += p->unk228 * D_800B639E;
        p->unk228 -= D_800B639E * 2;
        if (p->unk230 != 0) {
            p->rot.vz = (p->pos.vy - p->floor) * 2;
        }
        if (p->unk28B != 0) {
            if (visible) {
                p->unk27F = func_80035A18(p, &p->rot, p->unk29E, p->pos.vy - p->floor + 1, p->anim);
            } else {
                p->unk27F = 6;
            }
        } else {
            if (visible) {
                p->unk27F = func_80035A18(p, &p->rot, p->unk29E, 0, p->anim);
            } else {
                p->unk27F = 6;
            }
        }
    } else {
        p->unk228 = abs(p->unk228) >> 2;
        if (p->unk228 < 8) {
            p->unk228 = 0;
        }
        p->rot.vz = 0;
        p->pos.vy = p->floor;
        if (p->unk230 == 0) {
            func_80024F70(&p->rot, &a, &p->pos, &D_800B72E8);
            func_8004DB64(&D_800B72E8);
            p->unk230 = -1;
        }
        if (visible) {
            p->unk27F = func_80035A18(p, &p->rot, p->unk29E, p->unk28B, p->anim);
        } else {
            p->unk27F = 6;
        }
    }
    if (p->unk27F < 4) {
        func_8007345C();
        return;
    }
    if ((s16)func_8004FAC4()) {
        p->unk10 = 0;
        if (p->unk1D3 == 5) {
            func_8004DD70(p, 200, 0x1000);
            func_8004DD70(p, 200, 0x1000);
        }
        e = (s32 *)D_800B73F0[p->unk1AA].p;
        n = (func_800754C8(200) * *e >> 12) + (*e * 2000 >> 12);
        if (n < p->unk1B4 && n != 0) {
            func_80035448(&p->anim, 0x42, n, 0x52, 1);
        }
        p->unk250 = 1;
        if (p->pos.vy == p->floor) {
            if (p->unk12 != 0) {
                p->unk228 = func_800754C8(10) + 0x30;
                p->pos.vy++;
                func_80024F70(&p->rot, &b, &p->pos, &D_800B72E8);
                func_8004DD70(&D_800B72E8, 200, 0x1000);
            } else {
                p->unk228 = func_800754C8(15);
                p->pos.vy++;
                func_80024F70(&p->rot, &b, &p->pos, &D_800B72E8);
                func_8004DD70(&D_800B72E8, 200, 0x800);
            }
        }
    }
    if ((s16)func_8003580C((Anim *)p->anim)) {
        p->unk28B = 0;
    }
    p->unk1EC.vz = func_80025570(p->unk1EC.vz, 0, D_800B639E * 2);
}

INCLUDE_SDATA("asm/dh2/nonmatchings/game_46C30", D_800B6614);

INCLUDE_SDATA("asm/dh2/nonmatchings/game_46C30", D_800B661C);

typedef struct {
    SVECTOR pos;
    u8 pad8[0xA];
    u8 unk12;
    u8 pad13[3];
    s16 unk16;
    u8 pad18[2];
    s16 unk1A;
    u8 pad1C[0x20];
    s16 unk3C;
    u8 pad3E;
    u8 unk3F;
    s32 unk40;
    s16 unk44;
    u8 pad46[0x162];
    Anim anim;
    u8 pad1C8[0xB];
    u8 unk1D3;
    s16 unk1D4;
    s16 unk1D6;
    s16 unk1D8;
    u8 pad1DA[0x12];
    s16 unk1EC;
    s16 unk1EE;
    s16 unk1F0;
    u8 pad1F2[0xE];
    s32 unk200;
    s32 unk204;
    u8 pad208[4];
    s16 unk20C;
    u8 pad20E[0x12];
    s16 unk220;
    u8 pad222[4];
    s16 unk226;
    s16 unk228;
    u8 pad22A[6];
    s16 unk230;
    u8 pad232[0x12];
    s16 unk244;
    u8 pad246[0xA];
    s16 unk250;
    u8 pad252[0x34];
    u8 unk286;
    u8 pad287[2];
    u8 unk289;
    u8 pad28A[0x10];
    s16 unk29A;
} Unk80051B9C;

extern void func_8004F734(Unk8004F734 *p);
extern void func_800524D8(SVECTOR *pos, s16 id);
void func_800511BC(void);

void func_80051820(void) {
    Unk80051B9C *p = (Unk80051B9C *)D_800B6DE0->vals;

    if (D_800B7370->unk1788 > 0xC00 && p->unk12 == 0xFF && (s16)func_800754C8(8) == 0) {
        p->unk1D3 = 6;
    }
    if (p->unk3F != 0xFF) {
        func_8007345C();
        return;
    }
    func_8004F734((Unk8004F734 *)p);
    if (p->unk286 == 6) {
        D_800B6B88++;
    } else {
        D_800B6DF8++;
    }
    if (p->unk289 != 0xFF) {
        func_800524D8(p, p->unk3C);
    }
    if (p->unk20C > 0) {
        D_800B72E8.vx = p->pos.vx;
        D_800B72E8.vy = p->pos.vy;
        D_800B72E8.vz = p->pos.vz;
        func_8003EB60(&D_800B72E8);
        p->unk44 = D_800B72E8.vy;
    } else {
        p->unk44 = p->pos.vy + p->unk20C * 10;
    }
    if (p->unk12 != 0) {
        p->unk228 = func_800754C8(10) + 0x30;
        p->pos.vy++;
    }
    p->unk3F = 0;
    p->unk228 = 0;
    func_80035448(&p->anim, D_800B6424[D_800B6D28 & 7], 0, 0x52, 4);
    p->unk40 = 200;
    p->unk244 = 1;
    p->unk230 = 0;
    p->unk220 = 0;
    p->unk226 = 0;
    D_800B6D28++;
    p->anim.unk15 = 0xFF;
    p->anim.unk14 = 1;
    p->unk250 = func_800754C8(5);
    p->unk1D4 = 0;
    p->unk1D6 = 0;
    p->unk1D8 = 0;
    p->unk1EC = 0;
    p->unk1EE = 0;
    p->unk1F0 = -20;
    p->unk16 = -100;
    p->unk1A = 100;
    p->unk200 = 0;
    p->unk204 = -1;
    if (D_800B7370->unk1788 != 0) {
        p->unk29A = 120;
    } else {
        p->unk29A = 40;
    }
    if (D_800B6DE0->func == D_800B7350) {
        TRAP();
    } else {
        D_800B6DE0->func = func_800511BC;
    }
    func_800511BC();
}

typedef struct {
    u8 pad0[0x3C];
    s16 unk3C;
    u8 pad3E;
    u8 unk3F;
    u8 pad40[0x246];
    u8 unk286;
    u8 pad287[2];
    u8 unk289;
} Unk80051ACC;

void func_80051ACC(void) {
    Unk80051ACC *p = (Unk80051ACC *)D_800B6DE0->vals;

    if (p->unk3F == 0xFF) {
        func_8004F734((Unk8004F734 *)p);
        if (p->unk286 == 6) {
            D_800B6B88++;
        } else {
            D_800B6DF8++;
        }
        if (p->unk289 != 0xFF) {
            func_800524D8(p, p->unk3C);
        }
        func_8004DD70((SVECTOR *)p, 200, 0x1000);
        func_8004DD70((SVECTOR *)p, 600, 0x1000);
    }
    func_8007345C();
}

void func_80051B9C(void) {
    Unk80051B9C *p = (Unk80051B9C *)D_800B6DE0->vals;

    func_8004F734((Unk8004F734 *)p);
    D_800B72E8.vx = p->pos.vx;
    D_800B72E8.vy = p->pos.vy;
    D_800B72E8.vz = p->pos.vz;
    func_8003EB60(&D_800B72E8);
    p->unk44 = D_800B72E8.vy;
    p->unk3F = 0;
    func_80035448(&p->anim, D_800B6424[D_800B6D28 & 7], 0, 0x52, 4);
    p->unk40 = 200;
    p->unk244 = 1;
    p->unk230 = 0;
    p->unk220 = 0;
    p->unk226 = 0;
    D_800B6D28++;
    p->anim.unk14 = 1;
    p->unk250 = func_800754C8(5);
    p->unk1D4 = 0;
    p->unk1D6 = 0;
    p->unk1D8 = 0;
    p->unk1EC = 0;
    p->unk1EE = 0;
    p->unk1F0 = 0;
    p->unk16 = -150;
    p->unk1A = 150;
    p->unk200 = 0;
    p->unk204 = -1;
    if (D_800B7370->unk1788 != 0) {
        p->unk29A = 120;
    } else {
        p->unk29A = 40;
    }
    if (p->unk286 == 6) {
        D_800B6B88++;
    } else {
        D_800B6DF8++;
    }
    if (D_800B6DE0->func == D_800B7350) {
        TRAP();
    } else {
        D_800B6DE0->func = func_800511BC;
    }
    func_800511BC();
}

typedef struct {
    u8 pad0[0x40];
    s32 unk40;
    u8 pad44[0x1C6];
    s16 unk20A;
    s16 unk20C;
    u8 pad20E[2];
    s16 unk210;
} Unk80051D68;

void func_80051D68(Unk80051D68 *p) {
    p->unk40++;
    if (p->unk210 < p->unk40) {
        if (--p->unk20C != 0) {
            p->unk40 = 0;
        } else {
            p->unk20A++;
            func_80051048(p);
        }
    }
}

typedef struct Unk80051FD0_Face {
    SVECTOR *v[4];
    u16 tex;
    u16 flags;
    void (*draw)(struct Unk80051FD0_Face *f);
    s32 unk18;
} Unk80051FD0_Face;

typedef struct {
    u8 pad0[0x3C];
    s16 model;
    u8 pad3E[0x1B6];
    s32 unk1F4;
    u8 pad1F8[0x94];
    u16 unk28C;
    u8 pad28E[0xA];
    s16 unk298;
} Unk80051FD0;

extern VECTOR D_800BD758;
extern VECTOR D_8015EB68;
extern VECTOR D_801D99B4;

void func_80051DD0(Unk80051FD0 *o) {
    MATRIX unused[2];
    SVECTOR r2;
    SVECTOR r;
    Unk80051FD0_Face *f;
    u8 *m;

    func_80024C0C(&D_8015EB68, &D_801D99B4, &r);
    r.vy -= D_800B6E90.vy;
    func_80024C0C(&D_80093A3C, &D_8015EB68, &r2);
    r2.vz = 0;
    r2.vy -= D_800B6E90.vy;
    r2.vx += D_800B6E90.vx;
    if (o->unk1F4 != 0 && o->unk28C < 60) {
        o->unk298 = func_800255BC(o->unk298, (s16)-func_80025254((Unk8002A35C *)&((SVECTOR *)D_800B7398)[6], (Unk8002A35C *)&((SVECTOR *)D_800B7398)[7]), 0x40);
        r.vy = r2.vy;
        r.vx = r2.vx;
    }
    func_8002702C(&r, &D_801F9644);
    MulMatrix2(&D_80169F78, &D_801F9644);
    SetRotMatrix(&D_801F9644);
    func_80085EA0(&D_801F9644, &D_8015EB68);
    SetTransMatrix(&D_801F9644);
    RotTrans((SVECTOR *)&D_800B67D0, &D_801F6C7C, &D_800B6A90);
    if (D_801F6C7C.vz < 0x200) {
        return;
    }
    if (D_801F6C7C.vz > 0x4000) {
        return;
    }
    if (o->model != -1) {
        m = (u8 *)D_801F9A5C[o->model];
        if (m != NULL) {
            for (f = (Unk80051FD0_Face *)(m + 8); f->draw != NULL; f++) {
                f->draw(f);
            }
        }
    }
}

extern VECTOR D_800886B4;

void func_80051FD0(Unk80051FD0 *o) {
    MATRIX unused[2];
    VECTOR tmp;
    Unk80051FD0_Face *f;
    u8 *m;

    tmp = D_800886B4;
    if (o->unk1F4 != 0 && o->unk28C < 60) {
        o->unk298 = func_800255BC(o->unk298, (s16)-func_80025254((Unk8002A35C *)&((SVECTOR *)D_800B7398)[7], (Unk8002A35C *)&((SVECTOR *)D_800B7398)[11]), 0x20);
    }
    func_80024C0C(&D_800BD758, &D_8015EB68, &D_800B72E8);
    D_800B72E8.vy -= D_800B6E92;
    func_8002702C(&D_800B72E8, &D_801F9644);
    MulMatrix2(&D_80169F78, &D_801F9644);
    SetRotMatrix(&D_801F9644);
    func_80085EA0(&D_801F9644, &D_8015EB68);
    SetTransMatrix(&D_801F9644);
    RotTrans((SVECTOR *)&D_800B67D0, &D_801F6C7C, &D_800B6A90);
    if (D_801F6C7C.vz < 0x200) {
        return;
    }
    if (D_801F6C7C.vz > 0x4000) {
        return;
    }
    if (o->model != -1) {
        m = (u8 *)D_801F9A5C[o->model];
        if (m != NULL) {
            for (f = (Unk80051FD0_Face *)(m + 8); f->draw != NULL; f++) {
                f->draw(f);
            }
        }
    }
}

typedef struct {
    u8 pad0[0x1D4];
    s16 unk1D4;
    s16 unk1D6;
    s16 unk1D8;
} Unk800521B8;

void func_800521B8(Unk800521B8 *obj) {
    obj->unk1D4 = func_800754C8(0x80) - 0x40;
    obj->unk1D6 = func_800754C8(0x80) - 0x40;
    obj->unk1D8 = func_800754C8(0x80) - 0x40;
}

int abs(int);

typedef struct {
    SVECTOR pos;
    u8 pad8[8];
    u8 unk10;
    u8 pad11[0x23];
    SVECTOR ang;
    s16 model;
    u8 pad3E[0x196];
    s16 spinX;
    s16 spinY;
    s16 spinZ;
    u8 pad1DA[0x12];
    s16 velX;
    s16 velY;
    s16 velZ;
    u8 pad1F2[0x50];
    s16 unk242;
} Unk80052208;

extern void func_80053D44(void *o);
void func_8006B95C(SVECTOR *pos);
void func_8006007C(SVECTOR *pos);

void func_80052208(void) {
    Unk80052208 *d = (Unk80052208 *)D_800B6DE0->vals;
    s16 i;

    func_80053D44(d);
    func_8001F90C((void *)D_801F9A5C[d->model], &d->pos, &d->ang, -1);
    d->ang.vx += d->spinX * D_800B639E;
    d->ang.vy += d->spinY * D_800B639E;
    d->ang.vz += d->spinZ * D_800B639E;
    d->pos.vx += d->velX * D_800B639E;
    d->pos.vy += d->velY * D_800B639E;
    d->pos.vz += d->velZ * D_800B639E;
    d->velY -= D_800B639E * 2;
    D_800B72E8.vx = d->pos.vx;
    D_800B72E8.vy = d->pos.vy;
    D_800B72E8.vz = d->pos.vz;
    func_8003EB60(&D_800B72E8);
    if (d->pos.vy < D_800B72E8.vy) {
        d->pos.vy = D_800B72E8.vy;
        d->velY = abs(d->velY) / 2;
        func_800521B8((Unk800521B8 *)d);
        if (d->velY < 0x10) {
            func_8007345C();
            return;
        }
    }
    if (d->unk10 == 2) {
        func_800521B8((Unk800521B8 *)d);
        func_8003D570(d->unk242 * 1000);
        d->unk242 <<= 1;
        if (d->unk242 == 0x40) {
            func_8006B95C(&d->pos);
            func_8007345C();
            return;
        }
        d->velX = 0;
        d->velY = func_800754C8(8) + 0x10;
        d->velZ = 0;
        i = 1;
        do {
            D_800B72E8.vx = func_800754C8(0x1000);
            D_800B72E8.vy = func_800754C8(0x1000);
            D_800B72E8.vz = func_800754C8(0x1000);
            func_80056E74(&d->pos, &D_800B72E8, 0);
        } while (i--);
        func_8006007C(&d->pos);
        d->unk10 = 0;
    }
}

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u8 pad6[0xA];
    u8 unk10;
    u8 pad11[0x23];
    s16 unk34;
    s16 unk36;
    s16 unk38;
    s16 pad3A;
    s16 unk3C;
    u8 unk3E;
    u8 unk3F;
    u8 pad40[0x1AC];
    s16 unk1EC;
    s16 unk1EE;
    s16 unk1F0;
    u8 pad1F2[0x50];
    s16 unk242;
} Unk800524D8;

void func_80052208();

void func_800524D8(SVECTOR *pos, s16 id) {
    struct Task *t;
    Unk800524D8 *o;
    VECTOR v;

    if (id != -1 && D_801F9A5C[id] != 0) {
        t = (struct Task *)func_8007307C(func_80052208, 0x10, 0x2A0);
        if (t != NULL) {
            o = (Unk800524D8 *)t->vals;
            func_8002702C(&D_800B6C98, &D_801F9644);
            ApplyMatrix(&D_801F9644, &D_800B7398->unk38, &v);
            o->unk10 = 0;
            o->x = v.vx + pos->vx;
            o->y = v.vy + pos->vy;
            o->z = v.vz + pos->vz;
            o->unk34 = func_800754C8(0x1000);
            o->unk36 = func_800754C8(0x1000);
            o->unk38 = func_800754C8(0x1000);
            func_800521B8((Unk800521B8 *)o);
            o->unk1EC = func_800754C8(0x20) - 0x10;
            o->unk1EE = func_800754C8(8) + 0x10;
            o->unk1F0 = func_800754C8(0x20) - 0x10;
            o->unk3F = 0;
            o->unk3E = 0;
            o->unk3C = id;
            o->unk242 = 1;
            func_80031C00(o);
        }
    }
}

typedef struct {
    SVECTOR pos;
    u8 pad8[0x24];
    s16 unk2C;
    s16 pad2E;
    s16 unk30;
    s16 pad32;
    SVECTOR rot;
    s16 unk3C;
    u8 unk3E;
    u8 pad3F[0x195];
    SVECTOR unk1D4;
    u8 pad1DC[0x10];
    SVECTOR unk1EC;
    u8 pad1F4[0x16];
    s16 unk20A;
    u8 pad20C[0x1C];
    s16 unk228;
    u8 pad22A[0x68];
    u8 unk292;
    u8 unk293;
} Unk80052640;

int abs(int);
void func_80051048();
void func_8004F7DC(SVECTOR *base, SVECTOR *rot);

void func_80052640(Unk80052640 *o) {
    SVECTOR v;
    s16 h;
    s32 k;

    o->unk3E = 0xFF;
    o->pos.vy += o->unk228;
    if (o->unk228 >= -0x7F) {
        o->unk228 -= D_800B639E * 6;
    }
    o->pos.vx += o->unk1EC.vx;
    o->rot.vx += o->unk1D4.vx;
    o->rot.vy += o->unk1D4.vy;
    o->rot.vz += o->unk1D4.vz;
    o->pos.vz += o->unk1EC.vz;
    D_800B72E8.vx = o->pos.vx;
    D_800B72E8.vy = o->pos.vy;
    D_800B72E8.vz = o->pos.vz;
    if (func_8003EB60(&D_800B72E8) == NULL) {
        D_800B72E8.vy = -0x800;
    }
    if (o->unk3C != -1 && D_801F9A5C[o->unk3C] != 0) {
        v.vx = o->pos.vx;
        v.vy = o->pos.vy;
        v.vz = o->pos.vz;
        h = (D_800982E4[o->rot.vz & 0x7FF] * (o->unk2C - 0x32) >> 12) + (D_800982E4[o->rot.vx & 0x7FF] * (o->unk30 - 0x32) >> 12);
        if (o->pos.vy < D_800B72E8.vy + h) {
            if (h < 0x80) {
                func_80065F3C(0x4B, o);
                o->pos.vy = D_800B72E8.vy;
                o->pos.vy = v.vy;
                o->unk20A++;
                func_80051048();
            } else {
                if (o->unk228 < -0x20) {
                    func_80065F3C(0x4B, o);
                }
                o->unk228 = abs(o->unk228) / 2;
                o->pos.vy = D_800B72E8.vy + h / 2;
                if (o->rot.vz > 0) {
                    o->unk1D4.vz = -abs(o->unk1D4.vz) / 2;
                } else {
                    o->unk1D4.vz = abs(o->unk1D4.vz) / 2;
                }
                if (o->rot.vx > 0) {
                    o->unk1D4.vx = -abs(o->unk1D4.vx) / 2;
                } else {
                    o->unk1D4.vx = abs(o->unk1D4.vx) / 2;
                }
                o->unk1D4.vy /= 2;
                o->rot.vz = func_800255BC(o->rot.vz, 0, 0x40);
                o->rot.vx = func_800255BC(o->rot.vx, 0, 0x40);
            }
        }
        if (o->unk292 != 0) {
            func_8001FB8C(D_801F9A5C[o->unk3C], &v, &o->rot, -1);
        } else {
            if (o->unk293 != 0) {
                func_8004F7DC(&v, &o->rot);
            }
            func_8001F90C((void *)D_801F9A5C[o->unk3C], &v, &o->rot, -1);
        }
    }
}

typedef struct {
    u8 pad0[0x12];
    u16 unk12;
    u16 unk14;
    u16 unk16;
} Unk80052A14_Ent;

typedef struct {
    s16 x, y, z;
    u8 pad6[0xA];
    u8 unk10;
    u8 pad11[0x23];
    SVECTOR rot;
    u8 pad3C[2];
    u8 unk3E;
    u8 pad3F[0x169];
    u8 anim[2];
    u16 unk1AA;
    u8 pad1AC[2];
    s16 unk1AE;
    u8 pad1B0[4];
    u32 unk1B4;
    u8 pad1B8[0x34];
    s16 unk1EC;
    s16 unk1EE;
    s16 unk1F0;
    u8 pad1F2[0x18];
    s16 unk20A;
    u8 pad20C[0x1C];
    s16 unk228;
    u8 pad22A[0x38];
    u8 unk262;
    u8 pad263[0x1F];
    u8 unk282;
    u8 pad283[6];
    u8 unk289;
    u8 pad28A;
    u8 unk28B;
    u8 pad28C[0x12];
    s16 unk29E;
} Unk80052A14;

extern s16 D_80095F70[];

void func_8005371C();
void func_8005415C();

void func_80052A14(Unk80052A14 *p) {
    SVECTOR v;
    Unk80052A14_Ent *e;
    s16 r;

    if (D_801F7540[1] == NULL) {
        return;
    }
    v.vx = p->x;
    v.vy = p->y;
    v.vz = p->z;
    func_8003EB60(&v);
    p->unk3E = 0;
    if (p->unk262 != 1) {
        r = func_80035A18(p, &p->rot, p->unk29E, p->unk28B, p->anim);
    } else if (p->unk28B != 0) {
        r = func_80035A18(p, &p->rot, p->unk29E, p->y - v.vy + 1, p->anim);
    } else {
        r = func_80035A18(p, &p->rot, p->unk29E, 0, p->anim);
    }
    if (r >= 4) {
        if (p->unk289 == 1) {
            func_80051DD0((Unk80051FD0 *)p);
        }
        if (p->unk289 == 0) {
            func_80051FD0((Unk80051FD0 *)p);
        }
    }
    if (p->unk282 != 0) {
        func_8005371C(p);
    }
    e = (Unk80052A14_Ent *)D_800B73F0[p->unk1AA].p;
    switch (p->unk262) {
    case 0:
        if (e->unk12 < p->unk1B4) {
            p->unk262 = 1;
        }
        break;
    case 1:
        p->y += p->unk228 * D_800B639E;
        p->unk228 -= D_800B639E * 2;
        if (p->unk1B4 >= e->unk14) {
            p->unk1AE = 20;
        }
        if (p->unk1B4 >= e->unk16) {
            p->unk1B4 = e->unk16;
        }
        if (v.vy >= p->y) {
            func_80065E44(0x4A, p);
            p->y = v.vy;
            p->unk262 = 2;
            p->unk1EC = 0;
            p->unk1EE = 0;
            p->unk1F0 = 0;
            func_80035448(p->anim, D_80095F70[0], e->unk16, 0xF6, 3);
        }
        break;
    }
    func_80053404(p);
    if (func_8003580C((Anim *)p->anim)) {
        p->unk20A++;
        func_80051048();
    }
    if ((s16)func_8004FAC4()) {
        func_8003D570(1000);
        p->unk10 = 0;
        func_8005415C(p);
        func_80051B9C();
    }
}

typedef struct {
    SVECTOR pos;
    u8 pad8[0xB];
    u8 type;
} Unk80052CD8;

void func_80052CD8(Unk80052CD8 *p) {
    func_80027898(&D_800B6C98, &D_801F9644);
    ApplyMatrix(&D_801F9644, &D_800B7398->unk38, &D_801F6C7C);
    D_800B73F8.vx = D_801F6C7C.vx + p->pos.vx;
    D_800B73F8.vy = D_801F6C7C.vy + p->pos.vy;
    D_800B73F8.vz = D_801F6C7C.vz + p->pos.vz;
    func_80059118(&D_800B73F8, p->type, 0, D_800B6DE0);
}

void func_80052D94(Unk80052CD8 *p) {
    func_80027898(&D_800B6C98, &D_801F9644);
    ApplyMatrix(&D_801F9644, &D_800B7398->unk38, &D_801F6C7C);
    D_800B73F8.vx = D_801F6C7C.vx + p->pos.vx;
    D_800B73F8.vy = D_801F6C7C.vy + p->pos.vy;
    D_800B73F8.vz = D_801F6C7C.vz + p->pos.vz;
    func_80059118(&D_800B73F8, p->type, 1, D_800B6DE0);
}

typedef struct {
    SVECTOR pos;
    u8 pad8[0xB];
    u8 unk13;
    u8 pad14[0x20];
    SVECTOR rot;
    u8 pad3C[3];
    u8 unk3F;
    u8 pad40[0x1A4];
    SVECTOR ofs;
    u8 pad1EC[0x5A];
    s16 unk246;
} Unk80052E50;

s32 func_8005C678(SVECTOR *a, SVECTOR *b, s32 c, struct Task *d);

void func_80052E50(Unk80052E50 *o) {
    if (o->unk3F != 0) {
        func_80027898(&D_800B6C98, &D_801F9644);
        ApplyMatrix(&D_801F9644, &D_800B7398->unk38, &D_801F6C7C);
        D_800B73F8.vx = D_801F6C7C.vx + o->pos.vx;
        D_800B73F8.vy = D_801F6C7C.vy + o->pos.vy;
        D_800B73F8.vz = D_801F6C7C.vz + o->pos.vz;
    } else {
        func_80024F70(&o->rot, &o->ofs, &o->pos, &D_800B73F8);
    }
    if (o->unk246 != 1) {
        D_800B7408.vx = D_800B6E00.vx;
        D_800B7408.vy = D_800B6E00.vy;
        D_800B7408.vz = D_800B6E00.vz;
        if ((s16)func_800754C8(2)) {
            D_800B7408.vx += o->unk246 * 32;
        } else {
            D_800B7408.vx -= o->unk246 * 32;
        }
        D_800B7408.vy += 0x80 - func_800754C8(0x100);
        func_8005C678(&D_800B73F8, &D_800B7408, 0, NULL);
    } else {
        func_8005C678(&D_800B73F8, &D_800B6E00, o->unk13, D_800B6DE0);
    }
}

void func_80053014(Unk80052E50 *o) {
    u8 type = o->unk13;

    if (o->unk3F != 0) {
        func_80027898(&D_800B6C98, &D_801F9644);
        ApplyMatrix(&D_801F9644, &D_800B7398->unk38, &D_801F6C7C);
    } else {
        func_80024F70(&o->rot, &o->ofs, &D_800B67D0, &D_800B72E8);
        D_801F6C7C.vx = D_800B72E8.vx;
        D_801F6C7C.vy = D_800B72E8.vy;
        D_801F6C7C.vz = D_800B72E8.vz;
    }
    D_800B7408.vx = D_800B6E00.vx;
    D_800B7408.vy = D_800B6E00.vy;
    D_800B7408.vz = D_800B6E00.vz;
    if (o->unk246 != 1) {
        type = 0;
        if ((s16)func_800754C8(2)) {
            D_800B7408.vx += o->unk246 * 32;
        } else {
            D_800B7408.vx -= o->unk246 * 32;
        }
        D_800B7408.vy += 0x80 - func_800754C8(0x100);
    }
    D_800B73F8.vx = D_801F6C7C.vx + o->pos.vx;
    D_800B73F8.vy = D_801F6C7C.vy + o->pos.vy;
    D_800B73F8.vz = D_801F6C7C.vz + o->pos.vz;
    D_800B72E8.vx = D_800B7408.vx - D_800B73F8.vx;
    D_800B72E8.vy = D_800B7408.vy - D_800B73F8.vy;
    D_800B72E8.vz = D_800B7408.vz - D_800B73F8.vz;
    func_80025860(&D_800B72E8);
    D_800B72E8.vx = (D_800B72E8.vx * 5) >> 8;
    D_800B72E8.vy = (D_800B72E8.vy * 5) >> 8;
    D_800B72E8.vz = (D_800B72E8.vz * 5) >> 8;
    func_80065E44(0x1E, o);
    func_80060AEC(&D_800B73F8, &D_800B72E8, NULL, 0, -1, type, D_800B6DE0);
}

typedef struct {
    u8 pad0[0x13];
    u8 unk13;
    u8 pad14[0x232];
    s16 unk246;
} Unk800532A4;

void func_800532A4(Unk800532A4 *obj) {
    Unk801F7548 *d;

    if (D_801F7540[2] != NULL) {
        d = (Unk801F7548 *)D_801F7540[2]->vals;
        func_80065E44(0x24, obj);
        if (obj->unk246 == 1) {
            d->unk268 = obj->unk13;
        }
    }
}

typedef struct {
    SVECTOR pos;
    s16 unk8;
    u8 padA[6];
    u8 unk10;
    u8 pad11;
    u8 unk12;
    u8 pad13[0x21];
    SVECTOR unk34;
    u8 pad3C[0x1A8];
    SVECTOR unk1E4;
    u8 pad1EC[0x14];
    struct Task *unk200;
    s32 unk204;
    s16 unk208;
    s16 unk20A;
    u8 pad20C[0xA];
    s16 unk216;
    s16 unk218;
    s16 unk21A;
} Unk800536A8;

void func_80053310(Unk800536A8 *p) {
    struct Task *t = p->unk200;
    Unk800536A8 *q;

    if (t != NULL) {
        if (p->unk204 == t->id) {
            q = (Unk800536A8 *)t->vals;
            if (q->unk8 != 0) {
                if (p->unk218 == -1) {
                    p->unk12 = 0;
                    p->unk216 = 1;
                } else {
                    p->unk10 = 0;
                    p->unk208 = p->unk21A;
                    p->unk20A = p->unk218;
                    func_80051048();
                }
            } else {
                p->pos.vx = q->pos.vx;
                p->pos.vy = q->pos.vy;
                p->pos.vz = q->pos.vz;
                p->unk34.vx = q->unk34.vx;
                p->unk34.vy = q->unk34.vy;
                p->unk34.vz = q->unk34.vz;
                func_80024F70(&p->unk34, &p->unk1E4, &p->pos, &p->pos);
            }
        } else {
            p->unk200 = NULL;
            p->unk204 = -1;
        }
    }
}

void func_80053404(Unk80053404 *p) {
    VECTOR v;
    s16 n;
    s32 dt;

    p->rot.vx += p->spin.vx;
    p->rot.vy += p->spin.vy;
    p->rot.vz += p->spin.vz;
    n = p->vel.vz;
    if (n > 0) {
        if (p->unk1BE == 0) {
            p->vel.vz = func_80035584((Anim *)p->anim);
        }
        func_80024F70(&p->rot, &p->vel, &p->pos, &p->pos);
    } else {
        func_80027898(&p->rot, &D_801F9644);
        ApplyMatrix(&D_801F9644, &p->vel, &v);
        dt = D_800B639E;
        p->pos.vx += dt * v.vx;
        p->pos.vy += dt * v.vy;
        p->pos.vz += dt * v.vz;
    }
    p->vel.vz = n;
    func_80053310((Unk800536A8 *)p);
}

void func_80053544(Unk80054100 *p) {
    if (D_800B7430 == 7 && (p->unk292 != 0 || p->unk281 == 2)) {
        p->unk24E = -1;
        p->unk296 = 0;
        return;
    }
    if (p->unk280 != 0) {
        if (p->unk27F < 4) {
            p->unk296++;
            if (p->unk296 > 300) {
                if (D_800B7430 == 7 && (p->unk292 != 0 || p->unk281 == 2)) {
                    p->unk24E = 0;
                    p->unk296 = 0;
                    return;
                }
                p->unk216 = 2;
            }
        } else {
            p->unk296 = 0;
        }
        if (p->unk27F == 6) {
            p->unk24E = -1;
        } else {
            p->unk24E = 0;
        }
        return;
    }
    if (p->unk27F == 6) {
        p->unk24E = -1;
        p->unk296 = 0;
    }
    if (p->unk24E != 0 && D_800B71C0 == 0x100) {
        if (p->unk27F == 1 || p->unk27F == 2 || p->unk27F == 4) {
            p->unk216 = 2;
            return;
        }
        p->unk296 = 0;
    }
}

extern s32 func_8004FA04(void);

void func_800536A8(Unk800536A8 *p) {
    if ((s16)func_8004FAC4() != 0) {
        p->unk10 = 0;
        if (p->unk218 == -2) {
            return;
        }
        if (p->unk218 == -1) {
            p->unk216 = 1;
        }
        p->unk208 = p->unk21A;
        p->unk20A = p->unk218;
        func_80051048();
        p->unk218 = -2;
    }
    func_8004FA04();
}

typedef struct {
    u8 pad0[0x36];
    s16 unk36;
    u8 pad38[0x24A];
    u8 unk282;
} Unk8005371C;

void func_8005371C(Unk8005371C *p) {
    s16 a = func_80025254((Unk8002A35C *)&D_800B6E00, (Unk8002A35C *)p);

    if (p->unk282 == 2) {
        p->unk36 = func_800255BC(p->unk36, a, 0x60);
    } else {
        p->unk36 = func_800255BC(p->unk36, a, 0x20);
    }
}

// NON_MATCHING: a constant is loaded one instruction early
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh2/nonmatchings/game_46C30", func_80053794);
#else
typedef struct {
    u8 pad0[0x1AA];
    u16 unk1AA;
    u8 pad1AC[8];
    u32 unk1B4;
    u8 pad1B8[6];
    u16 unk1BE;
    u8 pad1C0[0x48];
    s16 unk208;
    s16 unk20A;
    u8 pad20C[0x3A];
    s16 unk246;
    u8 pad248[0xA];
    s16 unk252[3];
    s16 unk258[3];
    u8 pad25E[4];
    u8 unk262[3];
    u8 pad265[0x27];
    u16 unk28C;
    u8 pad28E[2];
    u8 unk290;
} Unk80053794_Obj;

extern u16 D_801F9784[];

void func_80053794(Unk80053794_Obj *o) {
    s16 i;
    s16 k;
    s16 saved;

    if (o->unk1BE != 0) {
        return;
    }
    i = 2;
    do {
        k = i;
        if (o->unk262[k] == 0 && o->unk252[k] != -1 &&
            ((u16 *)D_800B73F0[o->unk1AA].p)[k + 9] < o->unk1B4) {
            saved = o->unk20A;
            o->unk262[k] = -1;
            func_8004FDC4((Unk80051048_Obj *)o, o->unk252[k], o->unk258[k]);
            o->unk20A = saved;
            if (k == 2) {
                if (o->unk290 == 0) {
                    o->unk290 = 2;
                    D_801F9784[o->unk208] = o->unk28C;
                }
                if (--o->unk246 > 0) {
                    o->unk262[2] = 0;
                    o->unk1B4 -= 1000;
                } else {
                    o->unk252[2] = -1;
                }
            }
        }
    } while (i--);
}
#endif

void func_80053544(Unk80054100 *obj);

void func_800538F4(Unk80054100 *p) {
    if (p->unk3F != 0) {
        p->unk3E = 0;
        func_800536A8((Unk800536A8 *)p);
        p->unk27F = func_80035A18(p, p->unk34, p->unk29E, p->unk28B, p->unk1A8);
        if (p->unk27F >= 4) {
            if (p->unk289 == 1) {
                func_80051DD0(p);
            }
            if (p->unk289 == 0) {
                func_80051FD0(p);
            }
        }
        func_8004FA04();
        func_80053544(p);
    }
    if (--p->unk20C <= 0) {
        p->unk20A++;
        func_80051048();
    }
}

typedef struct {
    u8 pad0[0x36];
    s16 unk36;
    u8 pad38[6];
    u8 unk3E;
    u8 pad3F[0x169];
    u8 unk1A8[0x14];
    u8 unk1BC;
    u8 pad1BD[0x37];
    s32 unk1F4;
    u8 pad1F8[0x12];
    s16 unk20A;
    s16 unk20C;
    u8 pad20E[0x54];
    u8 unk262[3];
    u8 pad265[0x1A];
    u8 unk27F;
    u8 pad280[2];
    u8 unk282;
    u8 pad283[6];
    u8 unk289;
    u8 pad28A;
    u8 unk28B;
    u8 pad28C[7];
    u8 unk293;
    u8 pad294[4];
    s16 unk298;
    u8 pad29A[4];
    s16 unk29E;
} Unk800539D0;

extern SVECTOR D_800B6624;

void func_80053794();

void func_800539D0(Unk800539D0 *p) {
    s16 i;

    p->unk3E = 0;
    p->unk1BC = 0;
    D_800B6624.vy = p->unk36 + p->unk298;
    if (p->unk1F4 == 0) {
        p->unk298 = func_800255BC(p->unk298, 0, 0x80);
    }
    if (p->unk293 != 0) {
        func_8004F844((SVECTOR *)p, &D_800B6624);
    }
    p->unk27F = func_80035A18(p, &D_800B6624, p->unk29E, p->unk28B, p->unk1A8);
    if (p->unk27F >= 4) {
        if (p->unk289 == 1) {
            func_80051DD0(p);
        }
        if (p->unk289 == 0) {
            func_80051FD0(p);
        }
    }
    func_80053544((Unk80054100 *)p);
    if (p->unk282 != 0) {
        func_8005371C((Unk8005371C *)p);
    }
    func_80053794(p);
    func_800536A8((Unk800536A8 *)p);
    func_80053404((Unk80053404 *)p);
    if (func_8003580C((Anim *)p->unk1A8) != 0) {
        i = 2;
        do {
            p->unk262[i] = 0;
        } while (i--);
        if (--p->unk20C == 0) {
            p->unk20A++;
            func_80051048();
        }
    }
    func_8004FA04();
}

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u8 pad6[0x2E];
    SVECTOR rot;
    u8 pad3C[2];
    u8 unk3E;
    u8 pad3F;
    s32 unk40;
    u8 pad44[0x24];
    s16 unk68;
    s16 unk6A;
    s16 unk6C;
    u8 pad6E[0x1C];
    s16 unk8A;
    u8 pad8C[0x110];
    s32 unk19C;
    s16 unk1A0;
    u8 pad1A2[6];
    u8 unk1A8[0x14];
    u8 unk1BC;
    u8 pad1BD[0x1F];
    u8 unk1DC[8];
    u8 unk1E4[0x26];
    s16 unk20A;
    u8 pad20C[0x3E];
    s16 unk24A;
    u8 pad24C[0xC];
    s16 unk258[3];
    u8 pad25E[4];
    u8 unk262[3];
    u8 pad265[0x1A];
    u8 unk27F;
    u8 pad280[9];
    u8 unk289;
    u8 pad28A[9];
    u8 unk293;
    u8 pad294[0xA];
    s16 unk29E;
} Unk80053B58;

void func_80020AFC();

void func_80053B58(Unk80053B58 *o) {
    s16 i;

    func_80053310(o);
    o->unk3E = 0;
    o->unk1BC = 0;
    o->unk19C = o->unk40;
    func_80020AFC(&o->unk68, o->unk1DC);
    o->rot.vx = 0;
    o->rot.vz = 0;
    o->x = o->unk68;
    o->y = o->unk6A;
    o->z = o->unk6C;
    o->rot.vy = -o->unk8A;
    func_80024F70(&o->rot, (SVECTOR *)o->unk1E4, (SVECTOR *)o, (SVECTOR *)o);
    if (o->unk293) {
        func_8004F844(o, &o->rot);
    }
    o->unk27F = func_80035A18(o, &o->rot, o->unk29E, 0, o->unk1A8);
    if (o->unk27F >= 4) {
        if (o->unk289 == 1) {
            func_80051DD0(o);
        }
        if (o->unk289 == 0) {
            func_80051FD0(o);
        }
    }
    func_80053544(o);
    func_80053794(o);
    func_800536A8(o);
    if ((s16)func_8003580C(o->unk1A8)) {
        i = 3;
        while (i--) {
            if (o->unk258[i] != -1) {
                o->unk262[i] = 0;
            }
        }
    }
    o->unk40 += o->unk24A * D_800B639E;
    if (D_800B71B8[o->unk1A0].unk100 < o->unk40) {
        o->unk20A++;
        func_80051048();
    }
}

typedef struct {
    u8 pad0[0x14];
    s16 unk14;
    s16 pad16;
    s16 unk18;
    u8 pad1A[0x12];
    s16 unk2C;
    s16 pad2E;
    s16 unk30;
    u8 pad32[4];
    s16 unk36;
} Unk80053D44;

void func_80053D44(void *o) {
    Unk80053D44 *p = o;
    s16 ang = p->unk36 - func_80025254(p, &D_800B6E00);

    p->unk18 = abs(p->unk30 * D_800982E4[ang & 0xFFF] >> 12);
    p->unk18 += abs(p->unk2C * D_800982E4[(ang + 0x400) & 0xFFF] >> 12);
    p->unk14 = -p->unk18;
    p->unk18 *= 2;
}

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u8 pad6[0xA];
    u8 unk10;
    u8 pad11[0x23];
    SVECTOR rot;
    s16 unk3C;
    u8 unk3E;
    u8 pad3F;
    s32 unk40;
    u8 pad44[0x24];
    s16 unk68;
    s16 unk6A;
    s16 unk6C;
    u8 pad6E[0x1A];
    s16 unk88;
    s16 unk8A;
    s16 unk8C;
    u8 pad8E[0x10E];
    s32 unk19C;
    s16 unk1A0;
    u8 pad1A2[0x3A];
    u8 unk1DC[8];
    u8 unk1E4[0x24];
    s16 unk208;
    s16 unk20A;
    u8 pad20C[0xA];
    s16 unk216;
    s16 unk218;
    s16 unk21A;
    u8 pad21C[0x2E];
    s16 unk24A;
    u8 pad24C[2];
    s16 unk24E;
    u8 pad250[0x31];
    u8 unk281;
    u8 pad282[0x10];
    u8 unk292;
    u8 unk293;
    u8 pad294[2];
    s16 unk296;
} Unk80053E20;

void func_80053E20(Unk80053E20 *o) {
    s16 r;

    o->unk3E = 0xFF;
    o->unk19C = o->unk40;
    func_80020AFC(&o->unk68, o->unk1DC);
    o->x = o->unk68;
    o->y = o->unk6A;
    o->z = o->unk6C;
    D_800B72E8.vy = -o->unk8A;
    D_800B72E8.vx = -o->unk88;
    D_800B72E8.vz = -o->unk8C;
    o->rot.vx = D_800B72E8.vx;
    o->rot.vy = D_800B72E8.vy;
    o->rot.vz = D_800B72E8.vz;
    func_80024F70(&o->rot, (SVECTOR *)o->unk1E4, (SVECTOR *)o, (SVECTOR *)o);
    func_80053D44(o);
    if (o->unk3C != -1 && D_801F9A5C[o->unk3C] != 0) {
        if (o->unk292 != 0) {
            r = func_8001FB8C(D_801F9A5C[o->unk3C], (SVECTOR *)o, &D_800B72E8, -1);
        } else {
            if (o->unk293 != 0) {
                func_8004F7DC((SVECTOR *)o, &o->rot);
            }
            r = func_8001F90C(D_801F9A5C[o->unk3C], (SVECTOR *)o, &D_800B72E8, -1);
        }
        if ((s16)func_8004FAC4()) {
            o->unk10 = 0;
            if (o->unk218 != -1) {
                o->unk208 = o->unk21A;
                o->unk20A = o->unk218;
                o->unk218 = -1;
                func_80051048();
            }
        }
        o->unk40 += o->unk24A * D_800B639E;
        if (D_800B71B8[o->unk1A0].unk100 < o->unk40) {
            if (r != 6) {
                if (D_800B7430 == 7 && (o->unk292 != 0 || o->unk281 == 2)) {
                    o->unk24E = -1;
                    o->unk296 = 0;
                } else {
                    o->unk216 = 2;
                    return;
                }
            }
            o->unk20A++;
            func_80051048();
        }
        func_8004FA04();
    }
}

typedef struct {
    u8 pad0[0x36];
    s16 unk36;
    u8 pad38[8];
    s32 unk40;
    u8 pad44[0xA];
    s16 unk4E;
    u8 pad50[0x1BC];
    u16 unk20C;
    u8 pad20E[0x10];
    s16 unk21E;
    u8 pad220[0x4E];
    u8 unk26E[16];
} Unk800540A8;

void func_800540A8(Unk800540A8 *p) {
    s16 i;

    p->unk40 = 0;
    p->unk4E = 0;
    p->unk21E = p->unk20C & 0xF;
    p->unk36 += 0x800;
    i = 15;
    do {
        p->unk26E[i] = 0;
    } while (i--);
}

typedef struct {
    u8 pad0[0x216];
    s16 unk216;
} Unk800540F4;

void func_800540F4(Unk800540F4 *obj) {
    obj->unk216 = 2;
}

void func_80054100(Unk80054100 *obj) {
    obj->unk27F = func_80024864();
    func_80053544(obj);
    if (obj->unk20C-- < 0) {
        obj->unk20A++;
        func_80051048();
    }
}

typedef struct {
    u8 pad0[0x291];
    u8 unk291;
} Unk8005415C;

void func_8005415C(Unk8005415C *p) {
    if (p->unk291) {
        D_800B6BF0--;
    }
}

typedef struct {
    SVECTOR pos;
    s32 unk8;
    s32 magic;
    u8 unk10;
    u8 pad11[0x13];
    SVECTOR unk24;
    u8 pad2C[0x13];
    u8 unk3F;
    u8 pad40[0x1B4];
    s32 unk1F4;
    u8 pad1F8[0x10];
    s16 unk208;
    u8 pad20A[4];
    s16 unk20E;
    u8 pad210[6];
    s16 unk216;
    u8 pad218[0xE];
    s16 unk226;
    u8 pad228[4];
    s16 unk22C;
    u8 pad22E[0x14];
    s16 unk242;
    u8 pad244[0xA];
    s16 unk24E;
    u8 pad250[0x2F];
    u8 unk27F;
    u8 pad280[6];
    u8 unk286;
    u8 pad287;
    u8 unk288;
    u8 pad289;
    u8 unk28A;
    u8 pad28B;
    u16 unk28C;
    u16 unk28E;
    u8 unk290;
} Unk8005418C;

typedef struct {
    u8 pad0[0x15C];
    s16 unk15C;
} Unk8005418C_Hud;

extern Color4 D_800B662C;
extern Color4 D_800B6630;
extern Color4 D_800B6634;
extern Color4 D_800B6638;
extern Color4 D_800B663C;
extern struct Task *D_801F7540[];
void func_8003E9A4();
void func_8005AFD0();

void func_8005418C(void) {
    Unk8005418C *p = (Unk8005418C *)D_800B6DE0->vals;
    Unk8005418C_Hud *hud;
    s16 sxy[4];
    Color4 c0 = D_800B662C;
    Color4 c1 = D_800B6630;
    Color4 c2 = D_800B6634;
    Color4 c3 = D_800B6638;
    Color4 c4 = D_800B663C;
    Color4 c5 = D_800B663C;

    if (p->magic != 0x12345678) {
        func_8007345C();
        return;
    }
    if (D_801F7540[1] == NULL) {
        return;
    }
    hud = (Unk8005418C_Hud *)D_801F7540[1]->vals;
    if (((Unk801F9A56 *)&D_801F9A56)->unk0 && p->unk28A) {
        func_80076EF4(0x15E, 0xB4, 0x100 - p->unk242, 1000, 600, D_800B63E0, D_800B63E0);
        func_80076EF4(400, 0xB4, p->unk208, 1000, 600, D_800B63E0, D_800B63E8);
    }
    if (p->unk226 == D_800B6C90) {
        hud->unk15C = 10;
    }
    if (p->unk286 == 5 && p->unk10 == 1) {
        D_800B72E8.vx = p->unk24.vx;
        D_800B72E8.vy = p->unk24.vy;
        D_800B72E8.vz = p->unk24.vz;
        D_800B72E8.vy -= 0x60;
        func_8003E8A4(&D_800B72E8, sxy);
    }
    if (p->unk288 && p->unk24E != 0) {
        func_80048DEC();
    }
    if (p->unk1F4 != 0) {
        if (p->unk27F >= 2 && p->unk28E != 0) {
            func_800705A0(&p->unk24, p->unk22C, 2500, 0, (p->unk28C << 12) / p->unk28E, (Unk800705A0_Src *)D_800B6DE0);
        }
        p->unk22C = func_80025570(p->unk22C, 0x1000, D_800B639E * 100);
        if (p->unk290 != 1) {
            if (p->unk290 == 0) {
                p->unk28C += D_800B639E;
            }
            if (((Unk801F9A56 *)&D_801F9A56)->unk0) {
                D_800B72E8.vx = p->pos.vx;
                D_800B72E8.vy = p->pos.vy;
                D_800B72E8.vz = p->pos.vz;
                D_800B72E8.vy += 400;
                func_8003E9A4(&D_800B72E8, p->unk28C);
            }
        } else {
            if (p->unk28E != 0) {
                p->unk28C = func_80025570(p->unk28C, 0, D_800B639E);
            }
            D_800B72E8.vx = p->pos.vx;
            D_800B72E8.vy = p->pos.vy;
            D_800B72E8.vz = p->pos.vz;
            D_800B72E8.vy += 400;
            if (((Unk801F9A56 *)&D_801F9A56)->unk0) {
                func_8003EA90(&D_800B72E8, p->unk28C, c0.c);
            }
        }
    }
    if (((Unk801F9A56 *)&D_801F9A56)->unk0) {
        if (D_800B6CC8 & 0x40) {
            func_8003EA90(&p->pos, 0x100 - p->unk242, D_800B63E0);
        } else {
            func_8003EA90(&p->pos, p->unk208, D_800B63E8);
        }
    }
    switch (p->unk20E) {
    case 16:
        p->unk216 = 1;
        break;
    case 73:
        if (p->unk3F) {
            p->unk216 = 3;
        }
    case 43:
        func_80054100((void *)p);
        break;
    case 2:
        func_8005AFD0(p);
        break;
    case 47:
        func_80054784((void *)p);
        break;
    case 34:
        func_80053B58((void *)p);
        break;
    case 12:
        func_80053E20((void *)p);
        break;
    case 30:
        func_80052A14((void *)p);
        break;
    case 4:
        func_80052640((void *)p);
        break;
    case 24:
    case 25:
        func_800539D0((void *)p);
        break;
    case 53:
        func_800538F4((void *)p);
        break;
    }
    if (p->unk216 == 2) {
        func_8005415C(p);
        func_8007345C();
    } else if (p->unk216 == 1) {
        func_8005415C(p);
        func_80051820();
    } else if (p->unk216 == 3) {
        func_8005415C(p);
        func_80051ACC();
    }
}

INCLUDE_SDATA("asm/dh2/nonmatchings/game_46C30", D_800B662C);

INCLUDE_SDATA("asm/dh2/nonmatchings/game_46C30", D_800B6630);

INCLUDE_SDATA("asm/dh2/nonmatchings/game_46C30", D_800B6634);

INCLUDE_SDATA("asm/dh2/nonmatchings/game_46C30", D_800B6638);

INCLUDE_SDATA("asm/dh2/nonmatchings/game_46C30", D_800B663C);

void func_8005418C(void);

void func_8005472C(void) {
    struct Task *t = D_800B6DE0;

    if (t->func == D_800B7350) {
        TRAP();
    } else {
        t->func = func_8005418C;
    }
    func_80051048();
}

typedef struct {
    SVECTOR pos;
    u8 pad8[8];
    u8 unk10;
    u8 pad11[0x23];
    SVECTOR rot;
    s16 unk3C;
    u8 unk3E;
    u8 pad3F[0x1A5];
    SVECTOR ofs;
    u8 pad1EC[0x1C];
    s16 unk208;
    s16 unk20A;
    s16 unk20C;
    u8 pad20E[0xA];
    s16 unk218;
    s16 unk21A;
    u8 pad21C[0x63];
    u8 unk27F;
    u8 pad280[0x12];
    u8 unk292;
    u8 unk293;
} Unk80054784;

extern u8 func_8001FB8C(s32 a, SVECTOR *b, SVECTOR *c, s32 d);

void func_80054784(Unk80054784 *p) {
    p->unk3E = 0xFF;
    func_80053404((Unk80053404 *)p);
    func_80053D44(p);
    D_800B72E8.vx = p->pos.vx + p->ofs.vx;
    D_800B72E8.vy = p->pos.vy + p->ofs.vy;
    D_800B72E8.vz = p->pos.vz + p->ofs.vz;
    if (p->unk292 != 0) {
        p->unk27F = func_8001FB8C(D_801F9A5C[p->unk3C], &D_800B72E8, &p->rot, -1);
    } else {
        if (p->unk293 != 0) {
            func_8004F7DC((SVECTOR *)p, &p->rot);
        }
        p->unk27F = func_8001F90C((void *)D_801F9A5C[p->unk3C], &D_800B72E8, &p->rot, -1);
    }
    func_80053544((Unk80054100 *)p);
    if ((s16)func_8004FAC4() != 0) {
        p->unk10 = 0;
        if (p->unk218 != -1) {
            p->unk208 = p->unk21A;
            p->unk20A = p->unk218;
            p->unk218 = -1;
            func_80051048();
            return;
        }
    }
    if (--p->unk20C <= 0) {
        p->unk20A++;
        func_80051048();
    }
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 pad6[0x2];
    s16 unk8;
    u8 padA[0x2];
    s32 unkC;
    u8 unk10;
    u8 pad11[0x1];
    u8 unk12;
    u8 unk13;
    u8 pad14[0x20];
    s16 unk34;
    s16 unk36;
    s16 unk38;
    u8 pad3A[0x2];
    s16 unk3C;
    u8 unk3E;
    u8 unk3F;
    u8 pad40[0x6];
    s16 unk46;
    s16 unk48;
    s16 unk4A;
    u8 pad4C[0x2];
    s16 unk4E;
    s16 unk50;
    s16 unk52;
    u8 pad54[0x14E];
    s16 unk1A2;
    u8 pad1A4[0x4];
    Unk80035384 unk1A8;
    s16 unk1D4;
    s16 unk1D6;
    s16 unk1D8;
    u8 pad1DA[0xA];
    s16 unk1E4;
    s16 unk1E6;
    s16 unk1E8;
    u8 pad1EA[0x2];
    s16 unk1EC;
    s16 unk1EE;
    s16 unk1F0;
    u8 pad1F2[0x2];
    s32 unk1F4;
    u8 pad1F8[0x4];
    s32 unk1FC;
    s32 unk200;
    s32 unk204;
    s16 unk208;
    s16 unk20A;
    u8 pad20C[0x2];
    s16 unk20E;
    u8 pad210[0x6];
    s16 unk216;
    s16 unk218;
    u8 pad21A[0x6];
    s16 unk220;
    u8 pad222[0x4];
    s16 unk226;
    u8 pad228[0x4];
    s16 unk22C;
    s16 unk22E;
    u8 pad230[0x12];
    s16 unk242;
    s16 unk244;
    s16 unk246;
    s16 unk248;
    u8 pad24A[0x4];
    s16 unk24E;
    s16 unk250;
    s16 unk252;
    s16 unk254;
    s16 unk256;
    s16 unk258;
    s16 unk25A;
    u8 pad25C[0x2];
    s16 unk25E;
    u8 pad260[0x2];
    u8 unk262[3];
    u8 pad265[0x9];
    u8 unk26E[16];
    u8 unk27E;
    u8 unk27F;
    u8 unk280;
    u8 unk281;
    u8 unk282;
    u8 unk283;
    u8 unk284;
    u8 unk285;
    u8 unk286;
    u8 pad287[0x1];
    u8 unk288;
    u8 unk289;
    u8 pad28A[0x1];
    u8 unk28B;
    s16 unk28C;
    s16 unk28E;
    u8 unk290;
    u8 unk291;
    u8 unk292;
    u8 unk293;
    s16 unk294;
    s16 unk296;
    s16 unk298;
    u8 pad29A[0x2];
    s16 unk29C;
    s16 unk29E;
} Unk8005490C;

s32 func_8005490C(o, a, b, c, slot)
Unk800462F0_Obj *o;
s16 a;
s16 b;
s16 c;
s16 slot;
{
    Unk8003BA6C_Task *task;
    Unk8005490C *p;
    s16 i;

    if (D_801F7540[1] != NULL) {
        task = func_8007307C(func_8005472C, 3, 0x2A0);
        if (task == NULL) {
            return 0;
        }
        task->unk28 = 0;
        task->unk29 = 200;
        task->unk2A = 0;
        p = (Unk8005490C *)task->data;
        p->unk0 = o->x;
        p->unk2 = o->y;
        p->unk4 = o->z;
        p->unkC = 0x12345678;
        p->unk12 = 0;
        p->unk20E = -1;
        p->unk20A = 0;
        p->unk218 = -1;
        p->unk216 = 0;
        p->unk242 = slot;
        p->unk25E = -1;
        p->unk34 = 0;
        p->unk38 = 0;
        p->unk36 = a;
        p->unk1D4 = 0;
        p->unk1D6 = 0;
        p->unk1D8 = 0;
        p->unk208 = b;
        p->unk1A2 = 0;
        p->unk290 = 0;
        p->unk1E4 = 0;
        p->unk1E6 = 0;
        p->unk1E8 = 0;
        p->unk10 = 0;
        p->unk220 = 0;
        p->unk226 = c;
        p->unk22C = -1500;
        p->unk22E = 0;
        p->unk1EC = 0;
        p->unk1EE = 0;
        p->unk1F0 = 0;
        p->unk288 = 0;
        p->unk283 = 0;
        p->unk285 = 0;
        p->unk284 = 0;
        p->unk282 = 0xFF;
        p->unk3C = -1;
        p->unk13 = 1;
        p->unk1F4 = 0;
        p->unk246 = 1;
        p->unk248 = 1;
        p->unk1FC = 0x7FFF;
        p->unk244 = 1;
        p->unk286 = 0xFF;
        p->unk3E = 0;
        p->unk291 = 0;
        p->unk24E = 0;
        p->unk27F = 1;
        p->unk4E = 0;
        p->unk27E = 0;
        p->unk289 = 0xFF;
        p->unk3F = 0;
        p->unk281 = 0;
        p->unk250 = func_800754C8(0x8000);
        p->unk280 = 0;
        p->unk200 = 0;
        p->unk204 = -1;
        i = 2;
        do {
            p->unk262[i] = 0;
        } while (i--);
        p->unk252 = 0x27;
        p->unk258 = 0x37;
        p->unk254 = 0x27;
        p->unk25A = 0x37;
        p->unk256 = -1;
        p->unk292 = 0;
        p->unk28B = 1;
        p->unk28E = 0x64;
        p->unk28C = 0x64;
        p->unk293 = 0;
        p->unk294 = 0x400;
        p->unk296 = 0;
        p->unk298 = 0;
        p->unk8 = 0;
        p->unk29C = 5;
        p->unk29E = 0x1000;
        i = 15;
        do {
            p->unk26E[i] = 0;
        } while (i--);
        p->unk46 = D_800B67D0.x;
        p->unk48 = D_800B67D0.y;
        p->unk4A = D_800B67D0.z;
        p->unk4E = D_800B67D0.x;
        p->unk50 = D_800B67D0.y;
        p->unk52 = D_800B67D0.z;
        func_80035384(&p->unk1A8);
        func_80035448((Anim *)&p->unk1A8, 1, 0, 0, 0);
        func_8003580C((Anim *)&p->unk1A8);
        func_800351A4(&p->unk1A8);
        if (D_800B6F00->unkC != 0) {
            p->unk1A8.unk2A = func_800754C8(0x40) + 100;
            if ((s16)func_800754C8(2)) {
                p->unk1A8.unk28 = 0x800;
            } else {
                p->unk1A8.unk28 = 0x2000;
            }
            p->unk1A8.unk28 = func_800754C8(0x2000) + 0x800;
        }
        return (s32)task;
    }
    return 0;
}

extern s32 func_8005490C(Unk800462F0_Obj *o, s32 a, s32 b, s32 c, s32 i);

void func_80054C68(void) {
    u32 best;
    Unk801F7544 *v;
    s16 i;
    s32 id;

    if (D_801F7540[1] == NULL) {
        return;
    }
    v = (Unk801F7544 *)D_801F7540[1]->vals;
    best = 0x3FFFFFFF;
    if (v->unk150 != 0) {
        i = 0xFF;
        do {
            if (D_800B6E70[i].unk16 != 0 && (id = D_800B6E70[i].unk14) == D_800B6C90 && D_800B6E70[i].unk12 != 0 && D_800B6E70[i].unk18 == 0) {
                if (D_800B6E70[i].unk8 < best) {
                    best = D_800B6E70[i].unk8;
                }
                if (D_800B6E70[i].unk8 <= v->unk158) {
                    v->unk15C = 10;
                    if (func_8005490C(&D_800B6E70[i], -D_800B6E70[i].unk1A, D_800B6E70[i].unk10, id, i)) {
                        D_800B6E70[i].unk18 = -1;
                    } else {
                        D_800B6E70[i].unk18 = 0;
                    }
                }
            }
        } while (i-- != 0);
        v->unk15C--;
        if (best != 0x3FFFFFFF && v->unk15C == 0) {
            v->unk158 = best + 1;
        }
        if ((best == 0x3FFFFFFF) & (v->unk15C < 0)) {
            v->unk15E = -1;
        }
    } else {
        i = 0xFF;
        do {
            if (D_800B6E70[i].unk16 != 0 && D_800B6E70[i].unk14 == D_800B6C90 && D_800B6E70[i].unk12 == 0 && D_800B6E70[i].unk18 == 0 && v->unk154 > D_800B6E70[i].unk8) {
                if (func_8005490C(&D_800B6E70[i], -D_800B6E70[i].unk1A, D_800B6E70[i].unk10, -1, i)) {
                    D_800B6E70[i].unk18 = -1;
                } else {
                    D_800B6E70[i].unk18 = 0;
                }
            }
        } while (i-- != 0);
        v->unk15C = 10;
    }
}

typedef struct {
    SVECTOR pts[54];
    SVECTOR vel[54];
    s16 floor;
    u8 pad362[2];
    u8 state[18];
    u16 unk376;
} Unk80054F04;

extern void gteMIMefunc(SVECTOR *a, SVECTOR *b, s32 n, s32 p);

void func_80054F04(void) {
    Unk80054F04 *d = (Unk80054F04 *)D_800B6DE0->vals;
    POLY_FT3 *prim = D_800B7140;
    POLY_F3 *f3;
    s16 alive = 0;
    s16 i;
    s16 n;
    s32 otz;

    if ((u8 *)prim - D_800B70A8 > 0xD5BF) {
        func_8007345C();
        return;
    }
    SetRotMatrix(&D_80169F78);
    SetTransMatrix(&D_80169F78);
    gteMIMefunc(d->pts, d->vel, 54, D_800B639E << 10);
    for (i = 0; i < 54; i++) {
        d->vel[i].vy -= D_800B639E * 3;
        if (d->pts[i].vy < d->floor) {
            d->state[i / 3] = 0xFF;
        }
    }
    n = 0;
    for (i = 0; i < 54; i += 3) {
        if (d->state[n] == 0) {
            prim = D_800B7140;
            otz = RotTransPers3(&d->pts[i], &d->pts[i + 1], &d->pts[i + 2], (s32 *)&prim->x0, (s32 *)&prim->x1, (s32 *)&prim->x2, &D_800B6A90, &D_800B7198);
            D_800B6F30 = otz;
            if (otz < 0x20 || (D_800B7198 & ~0x1FFF)) {
                continue;
            }
            *(u32 *)&prim->u0 = *(u32 *)&D_8015EB78[384].u0;
            *(u32 *)&prim->u1 = ((TexWords *)D_8015EB78)[384].uv1;
            *(u16 *)&prim->u2 = ((TexWords *)D_8015EB78)[384].uv2;
            SetPolyFT3(prim);
            prim->code |= 3;
            alive = -1;
            AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim++);
            D_800B7140 = prim;
        } else if (d->state[n] == 1) {
            f3 = D_800B7140;
            otz = RotTransPers3(&d->pts[i], &d->pts[i + 1], &d->pts[i + 2], (s32 *)&f3->x0, (s32 *)&f3->x1, (s32 *)&f3->x2, &D_800B6A90, &D_800B7198);
            D_800B6F30 = otz;
            if (otz < 0x20 || (D_800B7198 & ~0x1FFF)) {
                continue;
            }
            if (d->unk376 >> 1 == n) {
                f3->r0 = 0xFF;
                f3->g0 = 0xFF;
                f3->b0 = 0xFF;
            } else {
                f3->r0 = 0x4D;
                f3->g0 = 0x57;
                f3->b0 = 0x80;
            }
            SetPolyF3(f3);
            f3->code |= 2;
            AddPrim(D_800B7018 + (D_800B6F30 >> 3), f3++);
            alive = -1;
            D_800B7140 = f3;
        }
        n++;
    }
    d->unk376++;
    if (alive == 0) {
        func_8007345C();
    }
}

typedef struct {
    SVECTOR pts[54];
    SVECTOR vel[54];
    s16 floor;
    s16 unk362;
    u8 state[18];
    s16 unk376;
} Unk80055298;

void func_80055298(v, y0, y1, x0, x1)
    SVECTOR **v;
    s16 y0;
    s16 y1;
    s16 x0;
    s16 x1;
{
    SVECTOR q[16];
    SVECTOR a;
    SVECTOR b;
    SVECTOR c;
    struct Task *t = (struct Task *)func_8007307C(func_80054F04, 16, 0x378);
    Unk80055298 *p;
    s16 x;
    s16 y;
    s16 u;
    s16 n;
    s16 i;
    s16 vx;
    s16 vy;
    s16 vz;

    if (t == NULL) {
        return;
    }
    p = (Unk80055298 *)t->vals;
    n = 0;
    p->floor = 0;
    p->unk376 = 0;
    for (x = x0; x <= x1; x += (x1 - x0) / 3) {
        u = x + func_800754C8(0x200) - 0x100;
        if (u > x1) {
            u = x1;
        }
        if (u < x0) {
            u = x0;
        }
        a.vx = func_80072734(v[0]->vx, v[1]->vx, u);
        a.vy = func_80072734(v[0]->vy, v[1]->vy, u);
        a.vz = func_80072734(v[0]->vz, v[1]->vz, u);
        u = x + func_800754C8(0x200) - 0x100;
        if (u > x1) {
            u = x1;
        }
        if (u < x0) {
            u = x0;
        }
        b.vx = func_80072734(v[3]->vx, v[2]->vx, u);
        b.vy = func_80072734(v[3]->vy, v[2]->vy, u);
        b.vz = func_80072734(v[3]->vz, v[2]->vz, u);
        for (y = y0; y <= y1; y += (y1 - y0) / 3) {
            u = y + func_800754C8(0x200) - 0x100;
            if (u > y1) {
                u = y1;
            }
            if (u < y0) {
                u = y0;
            }
            q[n].vx = func_80072734(a.vx, b.vx, u);
            q[n].vy = func_80072734(a.vy, b.vy, u);
            q[n++].vz = func_80072734(a.vz, b.vz, u);
        }
    }
    n = 0;
    for (i = 0; i < 11; i++) {
        if (i == 3 || i == 7 || i == 11) {
            continue;
        }
        if (func_800754C8(2)) {
            (&p->pts[n])[0].vx = (&q[i])[0].vx;
            (&p->pts[n])[0].vy = (&q[i])[0].vy;
            (&p->pts[n])[0].vz = (&q[i])[0].vz;
            (&p->pts[n])[1].vx = (&q[i])[1].vx;
            (&p->pts[n])[1].vy = (&q[i])[1].vy;
            (&p->pts[n])[1].vz = (&q[i])[1].vz;
            (&p->pts[n])[2].vx = (&q[i])[4].vx;
            (&p->pts[n])[2].vy = (&q[i])[4].vy;
            (&p->pts[n])[2].vz = (&q[i])[4].vz;
            (&p->pts[n])[3].vx = (&q[i])[4].vx;
            (&p->pts[n])[3].vy = (&q[i])[4].vy;
            (&p->pts[n])[3].vz = (&q[i])[4].vz;
            (&p->pts[n])[4].vx = (&q[i])[1].vx;
            (&p->pts[n])[4].vy = (&q[i])[1].vy;
            (&p->pts[n])[4].vz = (&q[i])[1].vz;
            (&p->pts[n])[5].vx = (&q[i])[5].vx;
            (&p->pts[n])[5].vy = (&q[i])[5].vy;
            (&p->pts[n])[5].vz = (&q[i])[5].vz;
        } else {
            (&p->pts[n])[0].vx = (&q[i])[0].vx;
            (&p->pts[n])[0].vy = (&q[i])[0].vy;
            (&p->pts[n])[0].vz = (&q[i])[0].vz;
            (&p->pts[n])[1].vx = (&q[i])[4].vx;
            (&p->pts[n])[1].vy = (&q[i])[4].vy;
            (&p->pts[n])[1].vz = (&q[i])[4].vz;
            (&p->pts[n])[2].vx = (&q[i])[5].vx;
            (&p->pts[n])[2].vy = (&q[i])[5].vy;
            (&p->pts[n])[2].vz = (&q[i])[5].vz;
            (&p->pts[n])[3].vx = (&q[i])[0].vx;
            (&p->pts[n])[3].vy = (&q[i])[0].vy;
            (&p->pts[n])[3].vz = (&q[i])[0].vz;
            (&p->pts[n])[4].vx = (&q[i])[1].vx;
            (&p->pts[n])[4].vy = (&q[i])[1].vy;
            (&p->pts[n])[4].vz = (&q[i])[1].vz;
            (&p->pts[n])[5].vx = (&q[i])[5].vx;
            (&p->pts[n])[5].vy = (&q[i])[5].vy;
            (&p->pts[n])[5].vz = (&q[i])[5].vz;
        }
        n += 6;
    }
    n = 0;
    for (i = 0; i < 18; i++) {
        p->state[i] = func_800754C8(2);
        vy = func_800754C8(0x80) - 0x40;
        p->vel[n].vx = vx = func_800754C8(10) - 5;
        p->vel[n].vy = vy;
        vz = func_800754C8(10) - 5;
        p->vel[n].vz = vz;
        p->vel[n + 1].vx = func_800754C8(10) - 5;
        p->vel[n + 1].vy = vy;
        p->vel[n + 1].vz = func_800754C8(10) - 5;
        p->vel[n + 2].vx = func_800754C8(10) - 5;
        p->vel[n + 2].vy = vy;
        p->vel[n + 2].vz = func_800754C8(10) - 5;
        if (vx < 0) {
            if (p->vel[n + 1].vx > 0) {
                p->vel[n + 1].vx = -p->vel[n + 1].vx;
            }
            if (p->vel[n + 2].vx > 0) {
                p->vel[n + 2].vx = -p->vel[n + 2].vx;
            }
        } else {
            if (p->vel[n + 1].vx < 0) {
                p->vel[n + 1].vx = -p->vel[n + 1].vx;
            }
            if (p->vel[n + 2].vx < 0) {
                p->vel[n + 2].vx = -p->vel[n + 2].vx;
            }
        }
        if (vz < 0) {
            if (p->vel[n + 1].vz > 0) {
                p->vel[n + 1].vz = -p->vel[n + 1].vz;
            }
            if (p->vel[n + 2].vz > 0) {
                p->vel[n + 2].vz = -p->vel[n + 2].vz;
            }
        } else {
            if (p->vel[n + 1].vz < 0) {
                p->vel[n + 1].vz = -p->vel[n + 1].vz;
            }
            if (p->vel[n + 2].vz < 0) {
                p->vel[n + 2].vz = -p->vel[n + 2].vz;
            }
        }
        n += 3;
    }
    p->unk362 = 24;
}

typedef struct {
    SVECTOR pos;
    SVECTOR dir;
    SVECTOR offset[32];
    SVECTOR vel[32];
    s16 unk210[32];
    s16 unk250[32];
    s16 unk290;
    u16 tpage;
    u16 clut;
    u16 tex;
    u8 u0, v0;
} Unk80055ED4;

void func_80055A30(void) {
    Unk80055ED4 *d = (Unk80055ED4 *)D_800B6DE0->vals;
    s16 alive = 0;
    s16 i;
    s32 otz;
    s16 s;
    s16 c;
    s32 a;
    s32 b;
    SVECTOR unused;

    if ((u8 *)D_800B6B90 - D_800B6B28 > 0x15DFF) {
        func_8007345C();
        return;
    }
    PushMatrix();
    D_800B72C0.vx = d->pos.vx - D_800B6E00.vx;
    D_800B72C0.vy = d->pos.vy - D_800B6E00.vy;
    D_800B72C0.vz = d->pos.vz - D_800B6E00.vz;
    ApplyMatrix(&D_80169F78, &D_800B72C0, &D_801C9980);
    SetRotMatrix(&D_80169F78);
    func_80085EA0(&D_801F9644, &D_801C9980);
    SetTransMatrix(&D_801F9644);
    i = 31;
    gteMIMefunc(d->offset, d->vel, 32, D_800B639E << 12);
    do {
        if (d->unk210[i] != 0) {
            d->unk210[i]--;
            d->vel[i].vy -= D_800B639E;
            if (d->offset[i].vy < d->unk290) {
                d->vel[i].vy = -d->vel[i].vy >> 1;
                d->vel[i].vx = d->vel[i].vx >> 2;
                d->vel[i].vz = d->vel[i].vz >> 2;
                d->offset[i].vy = d->unk290;
            }
            otz = RotTransPers(&d->offset[i], (s32 *)&D_800B6B90->xy0, &D_800B6A90, &D_800B7198);
            D_800B6F30 = otz;
            if (otz >= 0x20 && !(D_800B7198 & ~0x1FFF)) {
                s = ((D_800982E4[(d->unk210[i] * 64) & 0xFFF] >> 2) * D_800B71C0 / otz) >> 8;
                c = ((D_800982E4[(d->unk210[i] * 64 + 0x400) & 0xFFF] >> 2) * D_800B71C0 / otz) >> 12;
                a = (s * d->unk250[i]) >> 4;
                b = (c * d->unk250[i]) >> 4;
                ((POLY_FT4 *)D_800B6B90)->y1 = b + ((POLY_FT4 *)D_800B6B90)->y0;
                ((POLY_FT4 *)D_800B6B90)->x2 = ((POLY_FT4 *)D_800B6B90)->x0 - s;
                ((POLY_FT4 *)D_800B6B90)->y3 = ((POLY_FT4 *)D_800B6B90)->y0 - s;
                ((POLY_FT4 *)D_800B6B90)->x1 = a + ((POLY_FT4 *)D_800B6B90)->x0;
                ((POLY_FT4 *)D_800B6B90)->y2 = ((POLY_FT4 *)D_800B6B90)->y0 - c;
                ((POLY_FT4 *)D_800B6B90)->x3 = c + ((POLY_FT4 *)D_800B6B90)->x0;
                ((POLY_FT4 *)D_800B6B90)->y0 = a + ((POLY_FT4 *)D_800B6B90)->y0;
                ((POLY_FT4 *)D_800B6B90)->x0 = ((POLY_FT4 *)D_800B6B90)->x0 - b;
                ((POLY_FT4 *)D_800B6B90)->tpage = d->tpage;
                ((POLY_FT4 *)D_800B6B90)->clut = d->clut;
                ((POLY_FT4 *)D_800B6B90)->u0 = ((POLY_FT4 *)D_800B6B90)->u2 = d->u0 + (i & 3) * 8;
                ((POLY_FT4 *)D_800B6B90)->u1 = ((POLY_FT4 *)D_800B6B90)->u3 = ((POLY_FT4 *)D_800B6B90)->u2 + 7;
                ((POLY_FT4 *)D_800B6B90)->v0 = ((POLY_FT4 *)D_800B6B90)->v1 = d->v0 + ((i >> 2) & 3) * 8;
                ((POLY_FT4 *)D_800B6B90)->v2 = ((POLY_FT4 *)D_800B6B90)->v3 = ((POLY_FT4 *)D_800B6B90)->v1 + 7;
                alive = -1;
                if (D_800B6F30 > 0x100) {
                    AddPrim(D_800B7018 + ((D_800B6F30 - 0x100) >> 3), D_800B6B90++);
                }
            }
        }
    } while (i--);
    PopMatrix();
    if (alive == 0) {
        func_8007345C();
    }
}

void func_80055ED4(SVECTOR *pos, SVECTOR *dir, u16 type) {
    struct Task *t = (struct Task *)func_8007307C(func_80055A30, 0x10, 0x29A);
    Unk80055ED4 *p;
    s16 i;

    if (t != NULL) {
        i = 31;
        p = (Unk80055ED4 *)t->vals;
        p->unk290 = -0x400;
        p->pos.vx = pos->vx;
        p->pos.vy = pos->vy;
        p->pos.vz = pos->vz;
        p->dir.vx = dir->vx;
        p->dir.vy = dir->vy;
        p->dir.vz = dir->vz;
        do {
            p->offset[i].vx = func_800754C8(0x20) - 0x10;
            p->offset[i].vy = func_800754C8(0x20) - 0x10;
            p->offset[i].vz = func_800754C8(0x20) - 0x10;
            p->vel[i].vx = dir->vx;
            p->vel[i].vy = dir->vy;
            p->vel[i].vz = dir->vz;
            p->vel[i].vx = -dir->vx >> 8;
            p->vel[i].vy = -dir->vy >> 8;
            p->vel[i].vz = -dir->vz >> 8;
            p->vel[i].vx = func_800754C8(0x20) - 0x10 + p->vel[i].vx;
            p->vel[i].vy = func_800754C8(0x20) - 0x10 + p->vel[i].vy;
            p->vel[i].vz = func_800754C8(0x20) - 0x10 + p->vel[i].vz;
            p->unk250[i] = func_800754C8(0x10) + 8;
            p->unk210[i] = func_800754C8(8) + 0x20;
            p->tex = type / 60;
            p->u0 = D_8015EB78[p->tex].u0;
            p->v0 = D_8015EB78[p->tex].v0;
            p->tpage = D_8015EB78[p->tex].tpage1;
            p->clut = D_8015EB78[p->tex].cluts[(s16)func_800754C8(8)];
        } while (i--);
    }
}

typedef struct {
    SVECTOR v[8];
    s16 radius[8];
    s16 spin[8];
    s16 angle[8];
    s16 active[8];
    s16 rate[8];
    u8 rising[8];
    s16 shade[8];
    u8 padA8[0x10];
    s16 vy[8];
} Unk80056178;

void func_80056178(void) {
    s16 sxy[2];
    Unk80056178 *d = (Unk80056178 *)D_800B6DE0->vals;
    POLY_FT4 *prim = (POLY_FT4 *)D_800B7140;
    s16 i;
    s16 done = -1;
    s32 z;
    s32 otz;
    s16 s;
    s16 c;
    u8 col;

    if ((u8 *)prim - D_800B70A8 > 0xD6BF) {
        func_8007345C();
        return;
    }
    SetRotMatrix(&D_80169F78);
    SetTransMatrix(&D_80169F78);
    i = 8;
    while (i--) {
        if (d->active[i] != 0) {
            d->angle[i] += d->spin[i];
            d->v[i].vy += d->vy[i];
            done = 0;
            if (d->rising[i] != 0) {
                d->shade[i] += d->rate[i];
                if (d->shade[i] >= 0x100) {
                    d->shade[i] = 0xFF;
                    d->rising[i] = 0;
                }
            } else {
                d->shade[i] -= d->rate[i];
                if (d->shade[i] < 0) {
                    d->shade[i] = 0;
                    d->active[i] = 0;
                }
            }
            col = (u16)d->shade[i] >> 3;
            otz = RotTransPers(&d->v[i], (s32 *)sxy, &D_800B6A90, &D_800B7198);
            D_800B6F30 = otz;
            if (otz > 0x80 && !(D_800B7198 & ~0x1FFF)) {
                s = D_800982E4[d->angle[i] & 0xFFF];
                c = D_800982E4[(d->angle[i] + 0x400) & 0xFFF];
                z = otz - 0x80;
                D_800B6F30 = z;
                if (z < 0x200) {
                    s = ((s * d->radius[i]) >> 12) * D_800B71C0 / 512;
                    c = ((c * d->radius[i]) >> 12) * D_800B71C0 / 512;
                } else {
                    s = ((s * d->radius[i]) >> 12) * D_800B71C0 / z;
                    c = ((c * d->radius[i]) >> 12) * D_800B71C0 / z;
                }
                prim->x1 = s + sxy[0];
                prim->y1 = c + sxy[1];
                prim->x2 = sxy[0] - s;
                prim->y2 = sxy[1] - c;
                prim->x3 = c + sxy[0];
                prim->y3 = sxy[1] - s;
                prim->x0 = sxy[0] - c;
                prim->y0 = s + sxy[1];
                *(u32 *)&prim->u0 = *(u32 *)&D_8015EB78[9].u0;
                *(u32 *)&prim->u1 = ((TexWords *)D_8015EB78)[9].uv1c;
                *(u16 *)&prim->u2 = ((TexWords *)D_8015EB78)[9].uv2;
                *(u16 *)&prim->u3 = ((TexWords *)D_8015EB78)[9].uv3;
                SetPolyFT4(prim);
                prim->r0 = col;
                prim->g0 = col;
                prim->b0 = col;
                SetSemiTrans(prim, 1);
                AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim++);
            }
        }
    }
    D_800B7140 = (PackedFT4 *)prim;
    if (done != 0) {
        func_8007345C();
    }
}

typedef struct {
    SVECTOR pos[8];
    s16 unk40[8];
    s16 unk50[8];
    s16 unk60[8];
    s16 unk70[8];
    s16 unk80[8];
    u8 unk90[8];
    s16 unk98[8];
    s16 unkA8[8];
    s16 unkB8[8];
} Unk800565F0;

void func_80056178(void);

void func_800565F0(SVECTOR *pos) {
    struct Task *t = func_8007307C(func_80056178, 0x10, 0xC8);
    Unk800565F0 *d;
    s16 i;
    s16 r;

    if (t != NULL) {
        d = (Unk800565F0 *)t->vals;
        i = 7;
        do {
            r = func_800754C8(0x1000);
            (d->pos + i)->vx = pos->vx;
            (d->pos + i)->vy = pos->vy;
            (d->pos + i)->vz = pos->vz;
            d->unk40[i] = func_80072734(1, 0x10, r);
            d->unk70[i] = 1;
            d->unk50[i] = func_800754C8(8) + 0x10;
            if (i & 1) {
                d->unk50[i] = -d->unk50[i];
            }
            d->unk80[i] = func_80072734(0x20, 0x10, r);
            d->unkB8[i] = func_80072734(0, 8, r);
            d->unk98[i] = func_80072734(0x80, 0, r);
            d->unk60[i] = func_800754C8(0x1000);
            d->unk90[i] = 0xFF;
            d->unkA8[i] = 0;
        } while (i--);
    }
}

typedef struct {
    SVECTOR pos[16];
    SVECTOR vel[16];
    SVECTOR origin;
    u8 pad108[8];
    SVECTOR dir;
    u8 unk118[16];
    s16 unk128;
    s16 unk12A;
    s16 unk12C;
    s16 unk12E;
    s16 unk130;
} Unk8005673C;

void func_8005673C(s16 i) {
    Unk8005673C *d = (Unk8005673C *)D_800B6DE0->vals;

    d->pos[i].vx = func_800754C8(8) - 4;
    d->pos[i].vy = func_800754C8(8) - 4;
    d->pos[i].vz = func_800754C8(8) - 4;
    d->vel[i].vx = -d->dir.vx >> 7;
    d->vel[i].vy = -d->dir.vy >> 7;
    d->vel[i].vz = -d->dir.vz >> 7;
    d->vel[i].vz = func_800754C8(16) + (s16)(d->vel[i].vz - 8);
    d->vel[i].vx = func_800754C8(16) + (s16)(d->vel[i].vx - 8);
    d->vel[i].vy = func_800754C8(16) + (s16)(d->vel[i].vy - 8);
    d->unk118[i] = 0xFF;
}

void func_80056844(s16 i) {
    Unk8005673C *d = (Unk8005673C *)D_800B6DE0->vals;
    s16 j;
    s16 dx, dy, dz;

    j = func_800754C8(0x10);
    if (d->unk118[i] != 0) {
        d->pos[j].vx = d->pos[i].vx;
        d->pos[j].vy = d->pos[i].vy;
        d->pos[j].vz = d->pos[i].vz;
        dx = func_800754C8(0x20) - 0x10;
        dy = func_800754C8(0x20) - 0x10;
        dz = func_800754C8(0x20) - 0x10;
        d->vel[j].vx = dx + d->vel[i].vx;
        d->vel[j].vy = dy + d->vel[i].vy;
        d->vel[j].vz = dz + d->vel[i].vz;
        d->vel[i].vx -= dx;
        d->vel[i].vy -= dy;
        d->vel[i].vz -= dz;
        d->unk118[j] = d->unk118[i];
    }
}

extern u16 D_8015EB9E;

void func_80056974(void) {
    Unk8005673C *d = (Unk8005673C *)D_800B6DE0->vals;
    LINE_G2 *prim = D_800B7140;
    LINE_G2 *p;
    LINE_G2 *t;
    s16 b;
    s16 i;

    if ((u8 *)prim - D_800B70A8 > 0xD6BF) {
        func_8007345C();
        return;
    }
    PushMatrix();
    d->unk12A = 0;
    D_800B72C0.vx = d->origin.vx - D_800B6E00.vx;
    D_800B72C0.vy = d->origin.vy - D_800B6E00.vy;
    D_800B72C0.vz = d->origin.vz - D_800B6E00.vz;
    ApplyMatrix(&D_80169F78, &D_800B72C0, &D_801C9980);
    SetRotMatrix(&D_80169F78);
    func_80085EA0(&D_801F9644, &D_801C9980);
    SetTransMatrix(&D_801F9644);
    D_800B6F30 = RotTransPers((SVECTOR *)&D_800B67D0, (s32 *)&prim->x1, &D_800B6A90, &D_800B7198);
    if (D_800B6F30 < 0x200 || D_800B6F30 > 0x1000 || (D_800B7198 & ~0x1FFF) != 0) {
        PopMatrix();
        func_8007345C();
        return;
    }
    D_800B6F30 -= 0x100;
    i = 15;
    p = prim;
    do {
        if (d->unk118[i] != 0) {
            b = d->unk118[i];
            b -= 8;
            if (b < 0) {
                d->unk118[i] = 0;
            } else {
                d->unk118[i] = b;
                RotTransPers(&d->pos[i], (s32 *)&prim->x0, &D_800B6A90, &D_800B7198);
                if (!(D_800B7198 & ~0x1FFF)) {
                    LoadAverageShort12(&d->pos[i], &d->vel[i], 0x1000, b * 16, &d->pos[i]);
                    d->vel[i].vy -= 2;
                    if (d->pos[i].vy < d->unk12C) {
                        d->vel[i].vy = func_800754C8(0x20);
                    }
                    RotTransPers(&d->pos[i], (s32 *)&prim->x1, &D_800B6A90, &D_800B7198);
                    if (!(D_800B7198 & ~0x1FFF)) {
                        SetLineG2(prim);
                        SetSemiTrans(prim, 1);
                        p->r0 = 0;
                        p->g0 = 0;
                        p->b0 = 0;
                        p->r1 = b;
                        p->g1 = b >> 1;
                        p->b1 = b >> 2;
                        t = p;
                        p++;
                        prim++;
                        AddPrim(D_800B7018 + (D_800B6F30 >> 3), t);
                        d->unk12A = -1;
                    }
                }
            }
        }
    } while (i--);
    SetDrawMode(prim, 1, 1, D_8015EB9E, 0);
    AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim);
    D_800B7140 = (u8 *)prim + 0xC;
    func_80056844((s16)func_800754C8(0x10));
    func_80056844((s16)func_800754C8(0x10));
    if (d->unk128 != 0) {
        if (--d->unk128 == 0) {
            d->unk128 = func_800754C8(40) + 1;
            d->unk130 = func_800754C8(10) + 1;
        }
    }
    if (d->unk128 < d->unk130 && d->unk12E != 0) {
        func_8005673C((s16)func_800754C8(0x10));
        func_8005673C((s16)func_800754C8(0x10));
    }
    PopMatrix();
    if (d->unk12A == 0 && d->unk12E == 0) {
        func_8007345C();
    }
}

void func_8005673C(s16);
void func_80056974(void);

typedef struct {
    u8 pad0[0x128];
    s16 unk128;
    s16 unk12A;
    s16 unk12C;
    s16 pad12E;
    s16 unk130;
} Unk80056DD4;

void func_80056DD4(void) {
    s16 i = 15;
    Unk80056DD4 *p = (Unk80056DD4 *)D_800B6DE0->vals;

    do {
        func_8005673C(i);
    } while (i--);
    p->unk128 = 1;
    p->unk12A = 0;
    p->unk12C = -0x400;
    p->unk130 = 1;
    if (D_800B6DE0->func == D_800B7350) {
        TRAP();
    } else {
        D_800B6DE0->func = func_80056974;
    }
}

typedef struct {
    u8 pad0[0x100];
    SVECTOR a;
    u8 pad108[8];
    SVECTOR b;
    u8 pad118[0x16];
    s16 unk12E;
} Unk80056E74;

void func_80056DD4(void);

void func_80056E74(SVECTOR *a, SVECTOR *b, s16 c) {
    struct Task *t = (struct Task *)func_8007307C(func_80056DD4, 0x10, 0x132);
    Unk80056E74 *d;

    if (t != NULL) {
        d = (Unk80056E74 *)t->vals;
        d->a.vx = a->vx;
        d->a.vy = a->vy;
        d->a.vz = a->vz;
        d->b.vx = b->vx;
        d->b.vy = b->vy;
        d->b.vz = b->vz;
        d->unk12E = c;
    }
}

extern s32 D_800B6DA0;
extern s32 D_800B6DA8;
extern s32 D_800B6DB0;
extern s32 D_800B6DB8;
typedef struct {
    SVECTOR a[30];
    SVECTOR b[30];
    SVECTOR c[30];
    SVECTOR d[30];
    s16 unk3C0;
} Unk80056F14;

void func_80056F14(void) {
    s16 i;
    PackedFT4 *prim = D_800B7140;
    Unk80056F14 *p = (Unk80056F14 *)D_800B6DE0->vals;

    if ((u8 *)prim - D_800B70A8 > 0xD34F) {
        return;
    }
    SetRotMatrix(&D_80169F78);
    SetTransMatrix(&D_80169F78);
    i = 30;
    while (i--) {
        if (p->a[i].pad != 0) {
            if (RotNclip4(&p->d[i], &p->c[i], &p->b[i], &p->a[i], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &D_800B6A90, &D_800B6F30, &D_800B7198) > 0 && !(D_800B7198 & ~0x1FFF)) {
                *(u32 *)&prim->uv0 = ((TexWords *)D_8015EB78)[10].uv0;
                *(u32 *)&prim->uv1 = ((TexWords *)D_8015EB78)[10].uv1b;
                prim->uv2 = ((TexWords *)D_8015EB78)[10].uv2;
                prim->uv3 = ((TexWords *)D_8015EB78)[10].uv3;
                SetPolyFT4(prim);
                SetShadeTex(prim, 0);
                if (p->b[i].pad != 0) {
                    p->a[i].pad--;
                } else if (p->unk3C0 == p->c[i].pad) {
                    p->b[i].pad = -1;
                }
                if (p->a[i].pad < 48) {
                    prim->b0 = prim->g0 = prim->r0 = p->a[i].pad << 1;
                } else {
                    prim->b0 = prim->g0 = prim->r0 = 96;
                }
                SetSemiTrans(prim, 1);
                func_800851B0(&D_800B6DA0, &D_800B6DA8, &D_800B6DB0, &D_800B6DB8);
                if (D_800B6DA8 < D_800B6DA0) {
                    D_800B6DA0 = D_800B6DA8;
                }
                if (D_800B6DB0 < D_800B6DA0) {
                    D_800B6DA0 = D_800B6DB0;
                }
                if (D_800B6DB8 < D_800B6DA0) {
                    D_800B6DA0 = D_800B6DB8;
                }
                D_800B6F30 = D_800B6DA0 >> 2;
                if (D_800B6F30 > 0x100 && D_800B6F30 < 6000) {
                    AddPrim(D_800B7018 + ((D_800B6F30 - 0x30) >> 3), prim++);
                }
            }
        }
    }
    D_800B7140 = prim;
}

void func_80056F14(void);

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Unk80057220_Entry;

typedef struct {
    Unk80057220_Entry a[30];
    Unk80057220_Entry b[90];
    s16 unk3C0;
} Unk80057220;

void func_80057220(void) {
    Unk80057220 *p = (Unk80057220 *)D_800B6DE0->vals;
    s16 i = 29;

    do {
        p->a[i].unk6 = 0;
        p->b[i].unk6 = 0;
    } while (i--);
    p->unk3C0 = 0;
    if (D_800B6DE0->func == D_800B7350) {
        TRAP();
    } else {
        D_800B6DE0->func = func_80056F14;
    }
}

void func_80057298(void) {
    s16 i;
    s16 floor;
    PackedFT4 *prim = D_800B7140;
    Unk80056F14 *p = (Unk80056F14 *)D_800B6DE0->vals;

    if ((u8 *)prim - D_800B70A8 > 0xD34F) {
        return;
    }
    SetRotMatrix(&D_80169F78);
    SetTransMatrix(&D_80169F78);
    i = 30;
    while (i--) {
        if (p->a[i].pad != 0) {
            RotTransPers4(&p->d[i], &p->c[i], &p->b[i], &p->a[i], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &D_800B6A90, &D_800B7198);
            if (!(D_800B7198 & ~0x1FFF)) {
                *(u32 *)&prim->uv0 = ((TexWords *)D_8015EB78)[5].uv0;
                *(u32 *)&prim->uv1 = ((TexWords *)D_8015EB78)[5].uv1b;
                prim->uv2 = ((TexWords *)D_8015EB78)[5].uv2;
                prim->uv3 = ((TexWords *)D_8015EB78)[5].uv3;
                SetPolyFT4(prim);
                SetShadeTex(prim, 0);
                if (p->a[i].pad < 48) {
                    prim->b0 = prim->g0 = p->a[i].pad << 1;
                    prim->r0 = 0;
                } else {
                    prim->r0 = 0;
                    prim->b0 = prim->g0 = 128;
                }
                floor = p->b[i].pad;
                if (p->a[i].vy > floor) {
                    p->a[i].vy -= p->c[i].pad * D_800B639E;
                }
                if (p->b[i].vy > floor) {
                    p->b[i].vy -= p->c[i].pad * D_800B639E;
                }
                if (p->d[i].vy > floor) {
                    p->d[i].vy -= p->d[i].pad * D_800B639E;
                }
                if (p->c[i].vy > floor) {
                    p->c[i].vy -= p->d[i].pad * D_800B639E;
                }
                SetSemiTrans(prim, 1);
                func_800851B0(&D_800B6DA0, &D_800B6DA8, &D_800B6DB0, &D_800B6DB8);
                if (D_800B6DA8 < D_800B6DA0) {
                    D_800B6DA0 = D_800B6DA8;
                }
                if (D_800B6DB0 < D_800B6DA0) {
                    D_800B6DA0 = D_800B6DB0;
                }
                if (D_800B6DB8 < D_800B6DA0) {
                    D_800B6DA0 = D_800B6DB8;
                }
                D_800B6F30 = D_800B6DA0 >> 2;
                if (D_800B6F30 > 0x80 && D_800B6F30 < 6000) {
                    AddPrim(D_800B7018 + ((D_800B6F30 - 0x80) >> 3), prim++);
                }
                p->a[i].pad--;
            }
        }
    }
    D_800B7140 = prim;
}

void func_80057298(void);

void func_80057660(void) {
    Unk80057220 *p = (Unk80057220 *)D_800B6DE0->vals;
    s16 i = 29;

    do {
        p->a[i].unk6 = 0;
        p->b[i].unk6 = 0;
    } while (i--);
    p->unk3C0 = 0;
    if (D_800B6DE0->func == D_800B7350) {
        TRAP();
    } else {
        D_800B6DE0->func = func_80057298;
    }
}

void func_800576D8(SVECTOR *a, SVECTOR *b, SVECTOR *out) {
    out->vx = b->vx - a->vx;
    out->vy = b->vy - a->vy;
    out->vz = b->vz - a->vz;
    func_80025860(out);
}

void func_80057734(SVECTOR *out, SVECTOR *base, SVECTOR *dir, s16 n) {
    s16 k;

    k = func_800754C8(n);
    k += n;
    out->vx = base->vx + ((dir->vx * k) >> 12);
    out->vy = base->vy + ((dir->vy * k) >> 12);
    out->vz = base->vz + ((dir->vz * k) >> 12);
}

typedef struct {
    SVECTOR v0[30];
    SVECTOR v1[30];
    SVECTOR v2[30];
    SVECTOR v3[30];
    s16 unk3C0;
} Unk800577F8;

typedef struct {
    SVECTOR *v[4];
    u16 unk10;
    u16 unk12;
} Unk800577F8_Face;

void func_800577F8(SVECTOR *pos, Unk800577F8_Face *f) {
    SVECTOR c;
    SVECTOR d0;
    SVECTOR d1;
    SVECTOR d2;
    SVECTOR d3;
    Unk800577F8 *p = (Unk800577F8 *)D_801F7540[3]->vals;
    s32 t;
    s16 n;

    if ((u32)D_801F7540[3] < 8) {
        return;
    }
    if ((f->unk10 / 60U) >> 6 == 6) {
        return;
    }
    t = f->unk12 & 0x3F;
    if (t == 0x1C) {
        return;
    }
    if (t == 0x1D) {
        return;
    }
    if (t == 0x32) {
        return;
    }
    if (t == 0x1E) {
        return;
    }
    if (t == 0x2D) {
        return;
    }
    c.vx = (f->v[0]->vx + f->v[1]->vx + f->v[2]->vx + f->v[3]->vx) >> 2;
    c.vy = (f->v[0]->vy + f->v[1]->vy + f->v[2]->vy + f->v[3]->vy) >> 2;
    c.vz = (f->v[0]->vz + f->v[1]->vz + f->v[2]->vz + f->v[3]->vz) >> 2;
    func_800576D8(&c, f->v[0], &d0);
    func_800576D8(&c, f->v[1], &d1);
    func_800576D8(&c, f->v[2], &d2);
    func_800576D8(&c, f->v[3], &d3);
    n = p->unk3C0;
    func_80057734(&p->v0[n], pos, &d0, 0x20);
    func_80057734(&p->v1[n], pos, &d1, 0x20);
    func_80057734(&p->v2[n], pos, &d2, 0x20);
    func_80057734(&p->v3[n], pos, &d3, 0x20);
    p->v0[n].pad = 0x30;
    p->v1[n].pad = 0;
    p->v2[n].pad = func_80025B40(p->unk3C0 - 4) % 30;
    p->unk3C0 = (p->unk3C0 + 1) % 30;
}

void func_80057AB0(SVECTOR *pos, Unk800577F8_Face *f) {
    SVECTOR c;
    SVECTOR r;
    SVECTOR d0;
    SVECTOR d1;
    SVECTOR d2;
    SVECTOR d3;
    SVECTOR *v[4];
    SVECTOR unused;
    Unk800577F8 *p = (Unk800577F8 *)D_801F7540[5]->vals;
    s32 y;
    s32 n;
    s32 len;
    s16 k;

    if ((u32)D_801F7540[5] < 8) {
        return;
    }
    if (D_800B7370->unk1788 == 0) {
        return;
    }
    c.vx = (f->v[0]->vx + f->v[1]->vx + f->v[2]->vx + f->v[3]->vx) >> 2;
    c.vy = (f->v[0]->vy + f->v[1]->vy + f->v[2]->vy + f->v[3]->vy) >> 2;
    c.vz = (f->v[0]->vz + f->v[1]->vz + f->v[2]->vz + f->v[3]->vz) >> 2;
    func_80024914(f->v[0], f->v[1], f->v[2], &D_800B73F8);
    if (D_800B73F8.vy > 4000) {
        return;
    }
    D_800B72E8.vx = c.vx;
    D_800B72E8.vy = c.vy;
    D_800B72E8.vz = c.vz;
    func_8003EB60(&D_800B72E8);
    y = D_800B72E8.vy;
    v[0] = f->v[0];
    v[1] = f->v[1];
    v[2] = f->v[2];
    v[3] = f->v[3];
    func_800325FC(v);
    n = func_80072734(0, 16, D_800B7370->unk1788);
    len = func_80072734(80, 150, D_800B7370->unk1788);
    while (--n != -1) {
        r.vx = c.vx + func_800754C8(1200) - 600;
        r.vy = c.vy + func_800754C8(1200) - 600;
        r.vz = c.vz + func_800754C8(1200) - 600;
        func_800576D8(&r, v[0], &d0);
        func_800576D8(&r, v[1], &d1);
        func_800576D8(&r, v[2], &d2);
        func_800576D8(&r, v[3], &d3);
        k = p->unk3C0;
        func_80057734(&p->v0[k], pos, &d0, len);
        func_80057734(&p->v1[k], pos, &d1, len);
        func_80057734(&p->v2[k], pos, &d2, len);
        func_80057734(&p->v3[k], pos, &d3, len);
        p->v1[k].pad = y;
        p->v0[k].pad = 180;
        p->v2[k].pad = func_800754C8(5) + 1;
        p->v3[k].pad = func_800754C8(3);
        p->unk3C0 = (p->unk3C0 + 1) % 30;
    }
}

typedef struct {
    SVECTOR pos;
    SVECTOR v[4];
    u8 u0, v0;
    u8 u1, v1;
    u8 u3, v3;
    u8 u2, v2;
    u16 tpage;
    u16 clut;
    SVECTOR rot;
    s16 drx, dry, drz;
    s16 pad42;
    s16 vx, vy, vz;
    s16 pad4A;
    s16 bounces;
    s16 floor;
} Unk80057E50_Piece;

typedef struct {
    Unk80057E50_Piece piece[4];
    u16 frame;
} Unk80057E50;

void func_80057E50(void) {
    Unk80057E50 *d = (Unk80057E50 *)D_800B6DE0->vals;
    Unk80057E50_Piece *p;
    Unk80057E50_Piece *q;
    s16 visible = 0;
    s16 k;

    if ((u8 *)D_800B6B90 - D_800B6B28 > 0x1625F) {
        goto kill;
    }
    PushMatrix();
    q = &d->piece[d->frame = (d->frame + 1) & 3];
    if (q->vy < -0x3C && q->bounces < 2) {
        func_80048B34(q, 0x320, 0x190, 0x7D0, 3);
    }
    k = 4;
    while (k--) {
        p = &d->piece[k];
        if (p->bounces < 2) {
            D_800B72C0.vx = p->pos.vx - D_800B6E00.vx;
            D_800B72C0.vy = p->pos.vy - D_800B6E00.vy;
            D_800B72C0.vz = p->pos.vz - D_800B6E00.vz;
            ApplyMatrix(&D_80169F78, &D_800B72C0, &D_801C9980);
            func_8002702C(&p->rot, &D_801F9644);
            MulMatrix2(&D_80169F78, &D_801F9644);
            SetRotMatrix(&D_801F9644);
            func_80085EA0(&D_801F9644, &D_801C9980);
            SetTransMatrix(&D_801F9644);
            D_800B6F30 = RotTransPers4(&p->v[0], &p->v[1], &p->v[2], &p->v[3], &D_800B6B90->xy0, &D_800B6B90->xy1, &D_800B6B90->xy3, &D_800B6B90->xy2, &D_800B6A90, &D_800B7198) - 0x20;
            if (D_800B6F30 > 8 && !(D_800B7198 & ~0x1FFF)) {
                ((POLY_FT4 *)D_800B6B90)->u0 = p->u0;
                ((POLY_FT4 *)D_800B6B90)->v0 = p->v0;
                ((POLY_FT4 *)D_800B6B90)->u1 = p->u1;
                ((POLY_FT4 *)D_800B6B90)->v1 = p->v1;
                ((POLY_FT4 *)D_800B6B90)->u3 = p->u3;
                ((POLY_FT4 *)D_800B6B90)->v3 = p->v3;
                ((POLY_FT4 *)D_800B6B90)->u2 = p->u2;
                ((POLY_FT4 *)D_800B6B90)->v2 = p->v2;
                D_800B6B90->clut = p->clut;
                visible = -1;
                D_800B6B90->tpage = p->tpage;
                D_800B6F30 -= 0x80;
                if (D_800B6F30 > 0) {
                    AddPrim(D_800B7018 + (D_800B6F30 >> 3), D_800B6B90++);
                }
            }
            p = &d->piece[k];
            p->pos.vy += p->vy * D_800B639E;
            p->pos.vx += p->vx * D_800B639E;
            p->pos.vz += p->vz * D_800B639E;
            if (p->pos.vy < p->floor) {
                p->vy = func_800754C8(0x30);
                p->vx = func_800754C8(0x30) - 0x18;
                p->vz = func_800754C8(0x30) - 0x18;
                p->drx = func_800754C8(0x100) - 0x80;
                p->dry = func_800754C8(0x100) - 0x80;
                p->drz = func_800754C8(0x100) - 0x80;
                p->pos.vy = p->floor;
                p->bounces++;
                if (k == 0) {
                    func_80065F3C(0x4A, d);
                }
            }
            d->piece[k].vy -= D_800B639E * 2;
            d->piece[k].rot.vx += d->piece[k].drx;
            d->piece[k].rot.vy += d->piece[k].dry;
            d->piece[k].rot.vz += d->piece[k].drz;
        }
    }
    PopMatrix();
    if (visible) {
        return;
    }
kill:
    func_8007345C();
}

typedef struct {
    SVECTOR pos;
    SVECTOR v[4];
    u8 uv[4][2];
    u16 tpage;
    u16 clut;
    SVECTOR rot;
    s16 drx;
    s16 dry;
    s16 drz;
    s16 pad42;
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad4A;
    s16 bounces;
    s16 floor;
} Unk80058338_Piece;

typedef struct {
    Unk80058338_Piece piece[4];
    u16 frame;
} Unk80058338;

typedef struct {
    SVECTOR *v[4];
    u16 tex;
    u16 flags;
} Unk80058338_Face;

typedef struct {
    u8 c[4];
} Unk80058338_Color;

extern Unk80058338_Color D_800B6640;
extern u8 D_80096FB4[4][4];
extern void func_80025DC8(u8 *a, u8 *b, s16 t, u8 *out);

void func_80058338(Unk80058338_Face *q) {
    SVECTOR pts[9];
    u8 uv[9][2];
    u16 t[7];
    Unk80058338_Color unused = D_800B6640;
    Unk80058338 *d;
    struct Task *task;
    u16 idx;
    s16 i;
    s16 j;
    s16 n;

    if (q->v[3] == (SVECTOR *)-1) {
        return;
    }
    if (q->v[3] == q->v[2]) {
        return;
    }
    func_80065F3C(0x3D, q->v[0]);
    task = (struct Task *)func_8007307C(func_80057E50, 0x10, 0x142);
    if (task == NULL) {
        return;
    }
    d = (Unk80058338 *)task->vals;
    i = 6;
    do {
        t[i] = func_800754C8(0x800) + 0x400;
    } while (i--);
    pts[0].vx = q->v[3]->vx;
    pts[0].vy = q->v[3]->vy;
    pts[0].vz = q->v[3]->vz;
    pts[2].vx = q->v[2]->vx;
    pts[2].vy = q->v[2]->vy;
    pts[2].vz = q->v[2]->vz;
    pts[8].vx = q->v[1]->vx;
    pts[8].vy = q->v[1]->vy;
    pts[8].vz = q->v[1]->vz;
    pts[6].vx = q->v[0]->vx;
    pts[6].vy = q->v[0]->vy;
    pts[6].vz = q->v[0]->vz;
    func_80025D44(&pts[0].vx, &pts[2].vx, t[0], &pts[1].vx);
    func_80025D44(&pts[0].vx, &pts[6].vx, t[1], &pts[3].vx);
    func_80025D44(&pts[2].vx, &pts[8].vx, t[2], &pts[5].vx);
    func_80025D44(&pts[6].vx, &pts[8].vx, t[3], &pts[7].vx);
    func_80025D44(&pts[0].vx, &pts[8].vx, t[4], &D_800B72E8.vx);
    func_80025D44(&pts[2].vx, &pts[6].vx, t[5], &D_800B73F8.vx);
    func_80025D44(&D_800B72E8.vx, &D_800B73F8.vx, t[6], &pts[4].vx);
    idx = q->tex / 60U;
    uv[0][0] = D_8015EB78[idx].u0;
    uv[0][1] = D_8015EB78[idx].v0;
    uv[2][0] = D_8015EB78[idx].u1;
    uv[2][1] = D_8015EB78[idx].v1;
    uv[8][0] = D_8015EB78[idx].u3;
    uv[8][1] = D_8015EB78[idx].v3;
    uv[6][0] = D_8015EB78[idx].u2;
    uv[6][1] = D_8015EB78[idx].v2;
    func_80025DC8(&D_8015EB78[idx].u0, &D_8015EB78[idx].u1, t[0], uv[1]);
    func_80025DC8(&D_8015EB78[idx].u0, &D_8015EB78[idx].u2, t[1], uv[3]);
    func_80025DC8(&D_8015EB78[idx].u1, &D_8015EB78[idx].u3, t[2], uv[5]);
    func_80025DC8(&D_8015EB78[idx].u2, &D_8015EB78[idx].u3, t[3], uv[7]);
    func_80025DC8(&D_8015EB78[idx].u0, &D_8015EB78[idx].u3, t[4], (u8 *)&D_800B72E8);
    func_80025DC8(&D_8015EB78[idx].u1, &D_8015EB78[idx].u2, t[5], (u8 *)&D_800B73F8);
    func_80025DC8((u8 *)&D_800B72E8, (u8 *)&D_800B73F8, t[6], uv[4]);
    i = 3;
    do {
        D_801F6C7C.vx = 0;
        D_801F6C7C.vy = 0;
        D_801F6C7C.vz = 0;
        j = 3;
        do {
            n = D_80096FB4[i][j];
            D_801F6C7C.vx += pts[n].vx;
            D_801F6C7C.vy += pts[n].vy;
            D_801F6C7C.vz += pts[n].vz;
        } while (j--);
        D_801F6C7C.vx >>= 2;
        D_801F6C7C.vy >>= 2;
        D_801F6C7C.vz >>= 2;
        (d->piece + i)->pos.vx = D_801F6C7C.vx;
        (d->piece + i)->pos.vy = D_801F6C7C.vy;
        (d->piece + i)->pos.vz = D_801F6C7C.vz;
        D_800B72E8.vx = D_801F6C7C.vx;
        D_800B72E8.vy = D_801F6C7C.vy;
        D_800B72E8.vz = D_801F6C7C.vz;
        func_8003EB60(&D_800B72E8);
        d->piece[i].floor = D_800B72E8.vy;
        j = 3;
        do {
            n = D_80096FB4[i][j];
            d->piece[i].v[j].vx = pts[n].vx - d->piece[i].pos.vx;
            d->piece[i].v[j].vy = pts[n].vy - d->piece[i].pos.vy;
            d->piece[i].v[j].vz = pts[n].vz - d->piece[i].pos.vz;
            d->piece[i].uv[j][0] = uv[n][0];
            d->piece[i].uv[j][1] = uv[n][1];
        } while (j--);
        d->piece[i].tpage = D_8015EB78[idx].tpage0;
        d->piece[i].clut = D_8015EB78[idx].cluts[q->flags >> 8];
        d->piece[i].rot.vx = 0;
        d->piece[i].rot.vy = 0;
        d->piece[i].rot.vz = 0;
        d->piece[i].drx = func_800754C8(0x20) - 0x10;
        d->piece[i].dry = func_800754C8(0x20) - 0x10;
        d->piece[i].drz = func_800754C8(0x20) - 0x10;
        d->piece[i].vx = 0;
        d->piece[i].vy = -func_800754C8(0x10);
        d->piece[i].vz = 0;
        d->piece[i].bounces = 0;
    } while (i--);
}

INCLUDE_SDATA("asm/dh2/nonmatchings/game_46C30", D_800B6640);

INCLUDE_SDATA("asm/dh2/nonmatchings/game_46C30", D_800B6644);

INCLUDE_SDATA("asm/dh2/nonmatchings/game_46C30", D_800B664C);

// NON_MATCHING: register choice and order, 11 instructions
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh2/nonmatchings/game_46C30", func_800589F4);
#else
typedef struct {
    s16 dist;
    u16 dx;
    u16 dz;
} Unk80089804;

typedef struct {
    s16 pad0;
    u16 x;
    u16 z;
    u16 w;
    u16 h;
    u8 pad0A[0xE];
    Unk800BD644 *cells;
} Unk800BD62C;

extern Unk80089804 D_80089804[];
extern s16 D_80092AD4[][32];
extern Unk800BD62C D_800BD62C;
void func_80032E50(s32 *p);

void func_800589F4(Unk80058DC4 *obj, s32 a, s32 b) {
    SVECTOR v;
    s16 range;
    s16 n = b;
    u16 x = D_800BD62C.x + (((SVECTOR *)obj)->vx >> 9);
    u16 z = D_800BD62C.z + (((SVECTOR *)obj)->vz >> 9);
    u16 x2;
    u16 z2;
    u16 r;
    s16 t;
    s16 i;
    s16 k;
    Unk8002B728_Face *f;
    Unk800BD644 *row;

    range = a;
    if (x < D_800BD62C.w && z < D_800BD62C.h) {
        row = D_800BD62C.cells + D_800BD62C.w * z;
        row += x;
        f = (Unk8002B728_Face *)row->unk0;
        if (f != NULL) {
            do {
                func_8003E6F4((Unk8004D4A0 *)f, &v);
                if (func_80025634(&v, (SVECTOR *)obj) <= range) {
                    t = f->tex / 60U;
            r = (u16)func_800482BC(t, (void *)f) * 60;
                    func_80032E50((s32 *)f);
                    if (D_800B7280 != 0) {
                        func_80048064(f, &v);
                        f->tex = r;
                        if (--n <= 0) {
                            return;
                        }
                    }
                    f->tex = r;
                }
            } while (!((f++)->clut & 0x80));
        }
    }
    for (i = 0; i < 2; i++) {
        for (k = D_80092AD4[i][0]; D_80089804[k].dist < 0x1000; k++) {
            z2 = z + D_80089804[k].dz;
            x2 = x + D_80089804[k].dx;
            if (x2 < D_800BD62C.w && z2 < D_800BD62C.h) {
                row = D_800BD62C.cells + D_800BD62C.w * z2;
                row += x2;
                f = (Unk8002B728_Face *)row->unk0;
                if (f != NULL) {
                    do {
                        func_8003E6F4((Unk8004D4A0 *)f, &v);
                        if (func_80025634(&v, (SVECTOR *)obj) <= range) {
                            t = f->tex / 60U;
            r = (u16)func_800482BC(t, (void *)f) * 60;
                            func_80032E50((s32 *)f);
                            if (D_800B7280 != 0) {
                                func_80048064(f, &v);
                                f->tex = r;
                                if (--n <= 0) {
                                    return;
                                }
                            }
                            f->tex = r;
                        }
                    } while (!((f++)->clut & 0x80));
                }
            }
        }
    }
}
#endif

void func_80058DC4(void) {
    Unk80058DC4 *obj = (Unk80058DC4 *)D_800B6DE0->vals;

    func_800589F4(obj, 0x400, 1);
    if (++obj->unk8 > 30) {
        func_8007345C();
    }
}

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u8 pad6[2];
    s16 unk8;
} Unk80058E28;

void func_80058E28(SVECTOR *pos) {
    struct Task *t = (struct Task *)func_8007307C(func_80058DC4, 0x10, 0xA);
    Unk80058E28 *d;

    if (t != NULL) {
        d = (Unk80058E28 *)t->vals;
        d->unk8 = 0;
        d->x = pos->vx;
        d->y = pos->vy;
        d->z = pos->vz;
    }
}

typedef struct {
    s16 x, y, z;
    u8 pad6[0xD];
    u8 unk13;
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 unk1A;
    u8 pad1C[0x18];
    SVECTOR rot;
    s16 unk3C;
    u8 pad3E[2];
    s32 unk40;
    s16 unk44;
    u8 pad46[0x10];
    s16 dx, dy, dz;
    u8 pad5C[2];
    s16 rx, ry;
    u8 pad62[0x1C6];
    s16 unk228;
    s16 unk22A;
} Unk80058E94;

typedef struct {
    u8 pad0[0x15C];
    s16 unk15C;
    u8 pad15E[0x10A];
    s16 unk268;
} Unk80058E94_T;

void func_80058E94(void) {
    Unk80058E94 *p = (Unk80058E94 *)D_800B6DE0->vals;
    Unk80058E94_T *t;
    SVECTOR v;
    s16 n;

    if ((u32)D_801F7540[2] < 8 || (u32)D_801F7540[1] < 8) {
        return;
    }
    t = (Unk80058E94_T *)D_801F7540[2]->vals;
    ((Unk80058E94_T *)D_801F7540[1]->vals)->unk15C = 10;
    v.vx = p->x;
    v.vz = p->z;
    v.vy = p->y + ((p->unk44 * p->unk22A) >> 12);
    if (func_8004FAC4()) {
        func_8003D570(5000);
        func_8003E210(&v, &p->rot, p->unk3C, 0, 0, 0);
        func_8003E210(&v, &p->rot, p->unk3C, 0, 0, 0);
        D_800B6BF0--;
        func_8007345C();
        return;
    }
    SetRotMatrix(&D_80169F78);
    SetTransMatrix(&D_80169F78);
    p->unk14 = -200;
    p->unk18 = 400;
    p->unk16 = -200;
    p->unk1A = 400;
    func_800705A0(&v, 0x1000, 0x200, 0, -1, (Unk800705A0_Src *)D_800B6DE0);
    func_8001F90C((void *)D_801F9A5C[p->unk3C], &v, &p->rot, -1);
    func_80048DEC();
    n = D_800B639E;
    while (n--) {
        p->unk44 += p->unk228;
        p->unk228--;
        p->x += p->dx;
        p->y += p->dy;
        p->z += p->dz;
        p->rot.vx += p->rx;
        p->rot.vy += p->ry;
        if (--p->unk40 == 0) {
            t->unk268 = p->unk13;
            D_800B6BF0--;
            func_8007345C();
            return;
        }
    }
}

void func_80059118(SVECTOR *pos, u8 type, s16 flag, struct Task *t) {
    struct Task *task;
    Unk80059118 *o;

    task = (struct Task *)func_8007307C(func_80058E94, 3, sizeof(Unk80059118));
    if (task != NULL) {
        o = (Unk80059118 *)task->vals;
        o->pos.vx = pos->vx;
        o->pos.vy = pos->vy;
        o->pos.vz = pos->vz;
        D_800B6BF0++;
        o->type = type;
        if (flag == 0) {
            o->unk40 = 0x80;
            o->unk5E = func_800754C8(0x80) - 0x40;
            o->unk60 = func_800754C8(0x80) - 0x40;
            o->unk22A = func_800754C8(0x100) + 0x100;
            o->unk3C = 3;
        } else if (flag == 1) {
            o->unk40 = 0xA0;
            o->unk5E = 0x80;
            o->unk60 = 0;
            o->unk22A = func_800754C8(0x100) + 0x100;
            o->unk3C = 5;
            o->rot.vz = func_800754C8(0x200) - 0x100;
            func_80065E44(0x31, pos);
        }
        o->unk200 = t;
        if (t != NULL) {
            o->unk204 = t->id;
        }
        o->unk56 = (D_800B6E00.vx - pos->vx) / o->unk40;
        o->unk58 = (D_800B6E00.vy - pos->vy) / o->unk40;
        o->unk5A = (D_800B6E00.vz - pos->vz) / o->unk40;
        o->unk3F = 0;
        o->unk281 = 0;
        o->unk288 = 2;
        o->unk3E = 0;
        o->unk29C = 0;
        o->unk44 = 0;
        o->unk220 = -1;
        o->unk10 = 0;
        o->unk244 = 1;
        o->unk224 = 1;
        o->unk28E = o->unk40;
        o->unk228 = o->unk40 >> 1;
        func_80031C00((Unk80031C00 *)o);
    }
}

typedef struct {
    u8 pad0[0x12C];
    s16 unk12C;
} Unk80059394;

extern s32 func_8005B9F0();

void func_80059394(void) {
    Unk80059394 *p = (Unk80059394 *)D_800B6DE0->vals;
    Unk801F7548 *ctl;

    if ((u32)D_801F7540[2] >= 8) {
        ctl = (Unk801F7548 *)D_801F7540[2]->vals;
        func_8005B9F0(p);
        p->unk12C += D_800B639E * 100;
        if (p->unk12C > 0x1000) {
            ctl->unk368--;
            func_8007345C();
        }
    }
}

typedef struct {
    u8 pad0[0x124];
    SVECTOR pos;
    s16 unk12C;
    s16 unk12E;
    SVECTOR unk130;
    SVECTOR vel;
    s16 unk140;
    s16 unk142;
    u8 pad144[4];
    s16 unk148;
    s16 unk14A;
    s16 unk14C;
} Unk80059440;

extern void *D_801F9A68;

void func_8005BFCC();

void func_80059440(void) {
    Unk80059440 *p = (Unk80059440 *)D_800B6DE0->vals;
    s16 n;

    if ((u32)D_801F7540[2] >= 8) {
        D_800B72E8.vx = p->pos.vx;
        D_800B72E8.vz = p->pos.vz;
        D_800B72E8.vy = p->pos.vy + (p->unk12E * p->unk14A >> 12);
        func_8001F90C(D_801F9A68, &D_800B72E8, &p->unk130, 0);
        func_8005BFCC(p, &D_800B72E8);
        func_8005B9F0((Unk80059394 *)p);
        n = D_800B639E;
        while (n--) {
            p->unk12E += p->unk148;
            p->unk148--;
            p->pos.vx += p->vel.vx;
            p->pos.vy += p->vel.vy;
            p->pos.vz += p->vel.vz;
            p->unk130.vx += p->unk140;
            p->unk130.vy += p->unk142;
            if (--p->unk12C == 0) {
                func_80033518(&p->pos);
                if (D_800B6DE0->func == D_800B7350) {
                    TRAP();
                } else {
                    D_800B6DE0->func = func_80059394;
                }
            }
        }
    }
}

typedef struct {
    u8 pad0[6];
    s16 unk6;
} Unk8005BF98Slot;

typedef struct {
    Unk8005BF98Slot slots[0x24];
    s16 unk120;
    s16 unk122;
} Unk8005BF98;

typedef struct {
    u8 pad0[0x23C];
    SVECTOR *unk23C;
    u8 pad240[0x4];
    Unk8002B728_Face *unk244;
    u8 pad248[0x120];
    s16 unk368;
} Unk800595DC;

extern Unk8002B728_Face *D_800B642C;
extern s32 D_800B7200;

void func_8005BF98(Unk8005BF98 *p, s16 v);

s32 func_800595DC(void) {
    SVECTOR n;
    SVECTOR pos;
    SVECTOR *v;
    Unk800595DC *t;
    Unk80059440 *p;
    Unk8002B728_Face *f;
    Unk8003BA6C_Task *task;
    s32 d;

    if ((u32)D_801F7540[2] >= 8) {
        t = (Unk800595DC *)D_801F7540[2]->vals;
        if (t->unk23C == NULL && t->unk244 == NULL) {
            return 0;
        }
        D_800B642C = NULL;
        v = t->unk23C;
        if (v != NULL) {
            pos.vx = v->vx;
            pos.vy = v->vy;
            pos.vz = v->vz;
        } else {
            f = t->unk244;
            D_800B642C = f;
            func_80024914(f->v[0], f->v[1], f->v[2], &n);
            if (n.vy >= -0xBFF) {
                func_8003E6F4((Unk8004D4A0 *)f, &D_800B72E8);
                f = func_8003EB60(&D_800B72E8);
                if (f == NULL) {
                    f = t->unk244;
                }
            }
            func_8003E6F4((Unk8004D4A0 *)f, &pos);
        }
        d = func_80077398((Unk8002A35C *)&D_800B6E00, (Unk8002A35C *)&pos);
        if (d < 0x670) {
            func_8003D51C(0x15);
            return 0;
        }
        D_800B7200 = d;
        task = func_8007307C(func_80059440, 3, 0x152);
        if (task == NULL) {
            return 0;
        }
        if (--D_800B6C58 == 0) {
            func_80065D58(6);
            D_800B6C58 = func_800754C8(3) + 3;
        }
        p = (Unk80059440 *)task->data;
        p->pos.vx = pos.vx;
        p->pos.vy = pos.vy;
        p->pos.vz = pos.vz;
        func_8005BF98((Unk8005BF98 *)p, -1);
        d /= 100;
        t->unk368++;
        p->unk130.vx = 0;
        p->unk130.vy = 0;
        p->unk130.vz = 0;
        if (d == 0) {
            d = 2;
        }
        p->vel.vx = (p->pos.vx - D_800B6E00.vx) / d;
        p->vel.vy = (p->pos.vy - D_800B6E00.vy) / d;
        p->vel.vz = (p->pos.vz - D_800B6E00.vz) / d;
        p->pos.vx = D_800B6E00.vx;
        p->pos.vy = D_800B6E00.vy;
        p->pos.vz = D_800B6E00.vz;
        p->unk148 = d >> 1;
        p->unk14C = (p->unk148 + 1) * (p->unk148 / 2);
        p->unk12E = 0;
        p->unk140 = func_800754C8(0x80) - 0x40;
        p->unk142 = func_800754C8(0x80) - 0x40;
        p->unk12C = d - 2;
        p->unk14A = 0x2000;
        return -1;
    }
}

typedef struct {
    u8 pad0[8];
    SVECTOR v[1];
} Unk80059978;

extern SVECTOR D_800B6644;

void func_80059978(Unk80059978 *p, s16 i) {
    SVECTOR a = D_800B6644;
    SVECTOR b = D_800B6644;
    s16 d;

    p->v[i].vx = func_800754C8(6000) - 3000;
    p->v[i].vz = func_800754C8(6000) - 3000;
    d = func_80077398((Unk8002A35C *)&D_800B6E00, (Unk8002A35C *)&p->v[i]);
    p->v[i].vy = D_800B6E00.vy + d / 4;
    p->v[i].pad = func_800754C8(16) + 16;
}

typedef struct {
    SVECTOR pos;
    SVECTOR v[120];
} Unk80059A68;

void SetTile1(void *p);

void func_80059A68(void) {
    s16 sxy[2];
    Unk80059A68 *d = (Unk80059A68 *)D_800B6DE0->vals;
    TILE_1 *prim = (TILE_1 *)D_800B7140;
    s16 i;
    s16 alive = 0;

    if ((u8 *)prim - D_800B70A8 > 0xD25F) {
        func_8007345C();
        return;
    }
    D_800B72C0.vx = d->pos.vx - D_800B6E00.vx;
    D_800B72C0.vy = d->pos.vy - D_800B6E00.vy;
    D_800B72C0.vz = d->pos.vz - D_800B6E00.vz;
    ApplyMatrix(&D_80169F78, &D_800B72C0, &D_801C9980);
    SetRotMatrix(&D_80169F78);
    func_80085EA0(&D_801F9644, &D_801C9980);
    SetTransMatrix(&D_801F9644);
    RotTransPers((SVECTOR *)&D_800B67D0, (s32 *)sxy, &D_800B6A90, &D_800B7198);
    i = 120;
    while (i--) {
        D_800B6F30 = RotTransPers(&d->v[i], (s32 *)&prim->x0, &D_800B6A90, &D_800B7198);
        if (D_800B6F30 > 0x20 && !(D_800B7198 & ~0x1FFF)) {
            SetTile1(prim);
            prim->r0 = i + 60;
            prim->g0 = i + 60;
            prim->b0 = 255;
            AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim++);
            alive = -1;
            d->v[i].vy -= d->v[i].pad;
            d->v[i].vx += (D_800982E4[(d->v[i].vz * 4) & 0xFFF] * 32) >> 12;
            d->v[i].vz += (D_800982E4[(d->v[i].vx * 5) & 0xFFF] * 32) >> 12;
            if (d->v[i].vy < 0) {
                func_80059978(d, i);
            }
        }
    }
    D_800B7140 = (PackedFT4 *)prim;
    if (alive == 0) {
        func_8007345C();
    }
}

typedef struct {
    SVECTOR pos;
    SVECTOR v[120];
} Unk80059CF8;

void func_80059A68(void);

void func_80059CF8(SVECTOR *pos) {
    Unk8003BA6C_Task *t;
    Unk80059CF8 *d;
    s16 i;

    t = func_8007307C(func_80059A68, 0x10, 0x3C8);
    if (t != NULL) {
        i = 119;
        d = (Unk80059CF8 *)t->data;
        d->pos.vx = pos->vx;
        d->pos.vy = pos->vy;
        d->pos.vz = pos->vz;
        func_8003EB60(&d->pos);
        do {
            func_80059978((Unk80059978 *)d, i);
            d->v[i].vy = func_800754C8(d->v[i].vy);
        } while (i--);
    }
}

void func_80059DAC(void) {
    struct Task *t = D_800B6DE0;

    if (t->args[1] <= 0) {
        D_8015EB3C.unk4 = 0x3FFF;
        D_8015EB3C.unk0 = 0;
        D_8015EB3C.unk10 = 0x100;
        D_8015EB3C.unk2 = 0;
        D_8015EB3C.unk6 = 0x400;
        D_8015EB3C.unk14 = 5;
        D_8015EB3C.unk8 = 50;
        func_80066B70(&D_8015EB3C, (s32)func_800669A0);
        D_8015EB3C.unk0 = 0x1000;
        D_8015EB3C.unk10 = -0x100;
        D_8015EB3C.unk14 = 7;
        D_8015EB3C.unk8 = 50;
        func_80066B70(&D_8015EB3C, (s32)func_800669A0);
    } else {
        t->args[1] -= D_800B639E;
        t->args[0] += D_800B639E * 100;
        if (t->args[0] <= 0x1000) {
            return;
        }
    }
    func_8007345C();
}

void func_80059EE8(s16 n) {
    s16 *d = (s16 *)D_801F7540[2]->vals;

    d[0x1C6] = 1;
    d[0x1C1] += n * 60;
}

void func_80059F20(void) {
    func_8003D570(4000);
    D_800B6CC0++;
}

// NON_MATCHING: the original keeps the limit 5 in a register
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh2/nonmatchings/game_46C30", func_80059F58);
#else
typedef struct {
    u8 pad0[0x25C];
    u8 unk25C[5];
    u8 unk261[5];
} Unk80059F58;

void func_80059F58(void) {
    Unk80059F58 *p = (Unk80059F58 *)D_801F7540[2]->vals;
    s16 i = D_800B6CB0;

    func_8003D570(10000);
    if (D_800B6CB0 < 5) {
        p->unk25C[i] = 1;
        p->unk261[i] = 1;
        D_800B6CB0++;
    }
}
#endif

void func_80059FE0(void) {
    func_8003D570(2000);
    D_800B6E58++;
}

extern s16 D_801F7808;
extern Unk8005A018 D_801F7818;
extern s16 D_801F7838;

void func_8005A018(s16 id, s16 arg) {
    Unk8005A018 *p;

    if (id == 2) {
        p = &D_801F7818;
        if (D_801F7838 != 0) {
            D_801F7838 = 1;
        }
    } else {
        p = &D_801F77E8[0];
        if (id != D_800B73E8) {
            D_801F7808 = 1;
        } else {
            D_801F7808 = 0;
        }
    }
    p->unk22 = -1;
    p->unk2C = id;
    p->unk2E = arg;
    p->unk1E = 1;
}

void func_8005A0A4(s16 a) {
    Unk8005A018 *p = &D_801F77E8[0];

    p->unk2C = p->unk24;
    if (a == D_800B7290) {
        if (p->unk1E == 2) {
            p->unk2C = p->unk24;
            p->unk22 = -1;
            p->unk1E = 1;
            p->unk2E = p->unk2A;
            if (p->unk20 == 3) {
                p->unk20 = 1;
            }
        }
    } else if (a != 1 || p->unk24 != 4) {
        if (a == -1) {
            p->unk2E = p->unk2A;
        } else {
            p->unk2E = a;
        }
        p->unk1E = 1;
        if (p->unk20 != 0) {
            p->unk20 = 1;
        }
    }
}

extern s16 D_801F780C;
extern s16 D_801F7814;
extern s16 D_801F7816;
extern s16 D_801F7806;

void func_8005A1A0(s16 a, s16 b) {
    if (D_801F780C == a) {
        D_801F7814 = D_801F780C;
        D_801F7816 = b;
        D_801F7806 = 1;
        if (D_801F7808 == 3) {
            D_801F7808 = 1;
        }
    }
}

typedef struct {
    SVECTOR pos;
    u8 pad8[0x2C];
    SVECTOR rot;
    s16 unk3C;
    s16 pad3E[3];
    s16 unk44;
    u8 pad46[0x1DA];
    s16 unk220;
} Unk8005A1FC;

void func_8005A1FC(void) {
    Unk8005A1FC *d = (Unk8005A1FC *)D_800B6DE0->vals;
    SVECTOR v;

    v.vy = d->pos.vy + d->unk44 + 0x100;
    v.vx = d->pos.vx;
    v.vz = d->pos.vz;
    d->unk220 = 0;
    d->unk44 += D_800B639E * 64;
    d->rot.vy += D_800B639E * 32;
    d->rot.vx += D_800B639E * 35;
    d->rot.vz += D_800B639E * 39;
    func_8001F90C((void *)D_801F9A5C[d->unk3C], &v, &d->rot, 0);
    if (d->unk44 > 0x1000) {
        func_8007345C();
    }
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    u8 pad8[0xC];
} Unk80096A8C;

extern Unk80096A8C D_80096A8C[];
extern char *D_80096FC4[];
extern char *D_80096FE8[];
extern char D_800B632C[];
extern char D_800B634C[];
extern char D_800B6354[];
extern char D_800B6324[];
extern char D_80093958[];
extern char D_800B664C[];

char *func_8005A2F0(s16 type) {
    switch (D_80096A8C[type].unk6) {
    case 0:
        D_800B7080 = 0;
        return func_80078980(D_80096FC4[D_80096A8C[type].unk2]);
    case 1:
        if (D_80096A8C[type].unk4 == -1) {
            return func_80078980(D_80096FE8[0]);
        }
        return func_80078980(D_80096FE8[D_80096A8C[type].unk4]);
    case 2:
        if (D_80096A8C[type].unk4 == -1) {
            return func_80078980(D_80096FE8[0]);
        }
        return func_80078980(D_80096FE8[D_80096A8C[type].unk4]);
    case 5:
        return func_80078980(D_800B632C);
    case 3:
        return func_80078980(D_800B634C);
    case 4:
        return func_80078980(D_800B6354);
    case 6:
        return func_80078980(D_800B6324);
    case 7:
        return func_80078980(D_80093958);
    }
    return D_800B664C;
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 pad6[0xC];
    u8 unk12;
    u8 pad13[0x21];
    SVECTOR unk34;
    s16 unk3C;
    u8 pad3E[0x6];
    s16 unk44;
    u8 pad46[0x1D8];
    s16 unk21E;
    u8 pad220[0xC];
    s16 unk22C;
    u8 pad22E[0x51];
    u8 unk27F;
    u8 pad280[0x16];
    u16 unk296;
} Unk8005A4CC;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 type;
    u8 pad6[14];
} Unk8005A4CC_Tab;

extern Unk8005A4CC_Tab D_80096A8E[];

void func_80059F58(void);
void func_8005A1FC(void);

void func_8005A4CC(void) {
    Unk8005A4CC *p = (Unk8005A4CC *)D_800B6DE0->vals;
    SVECTOR pos;
    DVECTOR sxy;

    if ((u32)D_801F7540[2] < 8) {
        return;
    }
    pos.vx = p->unk0;
    if (p->unk44 < 0x140) {
        pos.vy = p->unk2 + p->unk44 + 0x100;
    } else {
        pos.vy = p->unk2 + 0x240;
    }
    pos.vz = p->unk4;
    p->unk44 = func_80025570(p->unk44, 0x400, D_800B639E * 2);
    p->unk34.vy += D_800B639E * 16;
    func_80053D44((Unk80054784 *)p);
    func_80048DEC();
    p->unk27F = func_8001F90C((void *)D_801F9A5C[p->unk3C], &pos, &p->unk34, -1);
    func_800474F0(&pos, p->unk22C, 0x400, -1, 0);
    if (p->unk27F < 4) {
        p->unk296++;
        if (p->unk296 > 60) {
            func_8007345C();
            return;
        }
    } else {
        p->unk296 = 0;
    }
    func_8003E8A4(&pos, &sxy.vx);
    if (p->unk44 < 800) {
        if (D_800B6CC8 & 8) {
            func_80076478(sxy.vx, sxy.vy, func_8005A2F0(p->unk21E), 0x600, 0x300, D_800B63E0, D_800B63E0);
        }
    } else if (D_800B63A8 & 1) {
        func_80076478(sxy.vx, sxy.vy, func_8005A2F0(p->unk21E), 0x600, 0x300, D_800B63E0, D_800B63E0);
    } else {
        func_80076478(sxy.vx, sxy.vy, func_8005A2F0(p->unk21E), 0x600, 0x300, D_800B63E8, D_800B63E8);
    }
    p->unk22C = func_80025570(p->unk22C, 0x1000, D_800B639E * 160);
    if (p->unk44 == 0x400) {
        func_8003E210(&pos, &p->unk34, p->unk3C, 0, 0, 0);
        func_8007345C();
        return;
    }
    if (func_8004FAC4() == 0) {
        return;
    }
    if (p->unk12 != 0) {
        func_8003E210(&pos, &p->unk34, p->unk3C, 0, 0, 0);
        func_8007345C();
        return;
    }
    if (p->unk44 <= 20) {
        return;
    }
    D_800B6C60[0] = 0;
    D_800B6C60[1] = 0;
    func_80072F2C(func_80059DAC, 0);
    switch (D_80096A8E[p->unk21E].type) {
    case 0:
        D_800B7080 = 0;
        if (D_80096A8E[p->unk21E].unk0 == 2) {
            func_8005A018(1, 0);
        }
        func_8005A018(D_80096A8E[p->unk21E].unk0, D_80096A8E[p->unk21E].unk2);
        break;
    case 1:
        func_8005A0A4(D_80096A8E[p->unk21E].unk2);
        break;
    case 2:
        func_8005A1A0(D_80096A8E[p->unk21E].unk0, D_80096A8E[p->unk21E].unk2);
        break;
    case 5:
        func_80059F58();
        break;
    case 3:
        func_80059FE0();
        break;
    case 4:
        func_80059F20();
        break;
    case 6:
        func_80059EE8(D_80096A8E[p->unk21E].unk0);
        break;
    case 7:
        func_8005A018(4, 3);
        break;
    }
    if (D_800B6DE0->func == D_800B7350) {
        TRAP();
    } else {
        D_800B6DE0->func = func_8005A1FC;
    }
}

INCLUDE_RODATA("asm/dh2/nonmatchings/game_46C30", D_80088824);

INCLUDE_RODATA("asm/dh2/nonmatchings/game_46C30", D_80088834);

INCLUDE_RODATA("asm/dh2/nonmatchings/game_46C30", D_80088848);

INCLUDE_RODATA("asm/dh2/nonmatchings/game_46C30", D_80088858);

INCLUDE_RODATA("asm/dh2/nonmatchings/game_46C30", D_80088868);

INCLUDE_RODATA("asm/dh2/nonmatchings/game_46C30", D_8008887C);

INCLUDE_RODATA("asm/dh2/nonmatchings/game_46C30", D_80088888);

INCLUDE_RODATA("asm/dh2/nonmatchings/game_46C30", D_80088898);

INCLUDE_RODATA("asm/dh2/nonmatchings/game_46C30", D_800888A8);

INCLUDE_RODATA("asm/dh2/nonmatchings/game_46C30", D_800888B4);

INCLUDE_RODATA("asm/dh2/nonmatchings/game_46C30", D_800888C0);

INCLUDE_RODATA("asm/dh2/nonmatchings/game_46C30", D_800888D0);

INCLUDE_RODATA("asm/dh2/nonmatchings/game_46C30", D_800888DC);

INCLUDE_RODATA("asm/dh2/nonmatchings/game_46C30", D_800888E8);

void func_8005A4CC(void);

typedef struct {
    u8 pad0[0x40];
    s32 unk40;
    s16 unk44;
} Unk8005A9B0;

void func_8005A9B0(void) {
    Unk8005A9B0 *p = (Unk8005A9B0 *)D_800B6DE0->vals;

    if (--p->unk40 < 0) {
        p->unk44 = 0;
        func_8003EB60(p);
        if (D_800B6DE0->func == D_800B7350) {
            TRAP();
        } else {
            D_800B6DE0->func = func_8005A4CC;
        }
    }
}

// NON_MATCHING: register choice, 11 instructions
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh2/nonmatchings/game_46C30", func_8005AA2C);
#else
extern s32 D_801F7548;
typedef struct {
    SVECTOR pos;
    u8 pad8[4];
    s32 unkC;
    u8 pad10[0x24];
    s16 unk34;
    s16 unk36;
    s16 unk38;
    u8 pad3A[2];
    s16 unk3C;
    u8 unk3E;
    u8 unk3F;
    s16 unk40;
    u8 pad42[2];
    s16 unk44;
    u8 pad46[0x1D8];
    s16 unk21E;
    s16 unk220;
    u8 pad222[0x22];
    s16 unk244;
    u8 pad246[0x3B];
    u8 unk281;
    u8 pad282[4];
    u8 unk286;
    u8 pad287;
    u8 unk288;
    u8 unk289;
    u8 pad28A[0xC];
    s16 unk296;
    u8 pad298[4];
    s16 unk29C;
} Unk8005AA2C;

extern Unk80096A8C D_80096A8C[];

void func_8005AA2C(SVECTOR *pos, s16 type) {
    Unk8005AA2C *o;
    struct Task *t;

    if ((u32)D_801F7548 < 8) {
        return;
    }
    do {
        if (D_80096A8C[type].unk6 == 5 && D_800B6CB0 > 5) {
            return;
        }
    } while (0);
        if (D_80096A8C[type].unk2 == 2 && D_801F780C != 1) {
            return;
        }
    t = (struct Task *)func_8007307C(func_8005A4CC, 3, 0x2A0);
    if (t == NULL) {
        return;
    }
    o = (Unk8005AA2C *)t->vals;
    o->pos.vx = pos->vx;
    o->pos.vy = pos->vy;
    o->pos.vz = pos->vz;
    o->unk21E = type;
    o->unkC = 0x12345678;
    o->unk3E = 0;
    o->unk36 = 0;
    o->unk34 = 0;
    o->unk38 = 0;
    o->unk220 = 2;
    o->unk244 = 1;
    o->unk3C = D_80096A8C[o->unk21E].unk0;
    o->unk288 = 0xFF;
    o->unk29C = 0;
    o->unk286 = 0;
    o->unk289 = 0xFF;
    o->unk3F = 0;
    o->unk281 = 0;
    o->unk296 = 0;
    func_80031C00(o);
    o->unk44 = 0;
}
#endif

typedef struct {
    s16 ids[10];
    s16 unk14;
    s16 pad16;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
    s16 pad20[5];
} Unk8009700C;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 padC[9];
    s16 unk1E;
    s16 pad20[2];
    s16 unk24;
    s16 pad26[2];
    s16 unk2A;
    s16 unk2C;
    s16 unk2E;
} Unk8005ABB8;

extern Unk8009700C D_8009700C[];
extern s16 D_800B73E8;
extern s16 D_800B7290;

void func_8005ABB8(Unk8005ABB8 *o) {
    s16 xy[4];
    u8 col[4];
    s16 h;
    s16 w;
    s16 i;
    s16 n;
    s16 alpha;
    s16 id;
    s16 icon;

    if ((u8 *)D_800B7140 - D_800B70A8 > 0xD57F) {
        return;
    }
    if (D_800B6F00->unk0 != 0 && (D_8009B46C & *(volatile s32 *)&D_800B7258)) {
        o->unk2C = func_800754C8(4) + 1;
        if (o->unk2C == 2) {
            o->unk2C = 4;
        }
        if (o->unk2C == 4) {
            o->unk2E = func_800754C8(3) + 2;
            if (o->unk2E == 4) {
                o->unk2E = 0;
            }
        } else {
            o->unk2E = func_800754C8(2);
        }
        o->unk1E = 1;
        D_800B7290 = o->unk2E;
        D_800B73E8 = o->unk2C;
    }
    h = D_8009700C[o->unk24].unk1A;
    w = D_8009700C[o->unk24].unk18;
    o->unk8 = D_8009700C[o->unk24].unk1C;
    o->unkA = D_8009700C[o->unk24].unk1E;
    if (D_800B7370->unk178A == 0) {
        o->unkA += 0x18;
    }
    xy[0] = o->unk8 + 4;
    xy[1] = o->unkA + o->unk0;
    alpha = o->unk2;
    o->unk2 = func_80025570(o->unk2, 0x80, D_800B639E * 8);
    i = 0;
    while (1) {
        id = D_8009700C[o->unk24].ids[i];
        if (id != -1) {
            func_80046C30(xy, id, 4, alpha);
            i++;
            xy[1] += 0x20;
        } else {
            break;
        }
    }
    xy[1] = o->unk4 + o->unk0;
    o->unk4 = func_80025570(o->unk4, o->unkA + o->unk6 * h - 0x1A, D_800B639E);
    xy[0] = o->unk8;
    xy[1] = o->unk4 - h * o->unk6 + o->unk0;
    n = o->unk6;
    xy[1] += 0x11;
    if (o->unk24 == 4) {
        switch (o->unk2A) {
        case 0:
            icon = 0x16;
            break;
        case 2:
            icon = 0x10;
            break;
        case 3:
        default:
            icon = 0xE;
            break;
        }
    } else {
        icon = D_8009700C[o->unk24].unk14;
    }
    if (o->unk2A == 1) {
        col[0] = 0xA0;
        col[1] = 0x74;
        col[2] = 0x74;
    } else {
        col[0] = 0x80;
        col[1] = 0x80;
        col[2] = 0x80;
    }
    i = o->unk6;
    while (i--) {
        if ((n & 1) && w) {
            xy[0] = o->unk8 + w;
            func_80046E68(xy, icon, 2, col);
        } else {
            xy[0] = o->unk8;
            func_80046E68(xy, icon, 3, col);
        }
        n--;
        xy[1] += h;
    }
}

// NON_MATCHING: 26 lines, registers only
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh2/nonmatchings/game_46C30", func_8005AFD0);
#else
typedef struct {
    SVECTOR pos;
    u8 pad8[8];
    u8 unk10;
    u8 pad11[9];
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    s16 unk22;
    SVECTOR unk24;
    u8 pad2C[0x22];
    s16 unk4E;
    u8 pad50[0x1BA];
    s16 unk20A;
    u8 pad20C[0xC];
    s16 unk218;
    u8 pad21A[4];
    s16 unk21E;
    u8 pad220[0xE];
    s16 unk22E;
    u8 pad230[0x3E];
    u8 unk26E[16];
} Unk8005AFD0;

typedef struct {
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
} Unk8005AFD0_Box;

typedef struct {
    u8 pad0[0x36];
    s16 count;
    u8 pad38[0x54];
    Unk8005AFD0_Box box[24];
    s16 depth[24];
    struct Task *task[24];
    s32 id[24];
} Unk8005AFD0_Hud;

extern DVECTOR D_800B7480[][5];
extern SVECTOR D_800B72C0;
extern SVECTOR D_800B6650;
extern SVECTOR D_800B6658;
extern s32 func_80025B40(s32 x);

void func_8005AFD0(Unk8005AFD0 *o) {
    SVECTOR p[4];
    SVECTOR top = D_800B6650;
    SVECTOR bottom = D_800B6658;
    VECTOR t0;
    VECTOR t1;
    Unk8005AFD0_Hud *hud = (Unk8005AFD0_Hud *)D_801F7540[2]->vals;
    Unk8005AFD0_Box *box;
    POLY_FT4 *prim;
    Unk8015EB78 *tex;
    s16 nx;
    s16 ny;
    s16 base;
    s32 i;
    s32 j;
    s32 k;
    s32 n;
    s32 x0;
    s32 y0;
    s32 x1;
    s32 y1;
    s32 dx;
    s32 dy;
    s32 len;
    s32 px;
    s32 py;

    if ((u32)D_801F7540[2] < 8) {
        return;
    }
    nx = (o->unk21E & 3) + 1;
    ny = (o->unk21E >> 2) + 1;
    if (o->unk4E != 0) {
        k = D_800B6CC8 << 7;
        top.vx = D_800982E4[k & 0xFFF] * o->unk4E >> 12;
        top.vz = D_800982E4[(k + 0x400) & 0xFFF] * o->unk4E >> 12;
        o->unk4E = func_80025570(o->unk4E, 0, 2);
    }
    PushMatrix();
    D_800B72C0.vx = o->pos.vx - D_800B6E00.vx;
    D_800B72C0.vy = o->pos.vy - D_800B6E00.vy;
    D_800B72C0.vz = o->pos.vz - D_800B6E00.vz;
    ApplyMatrix(&D_80169F78, &D_800B72C0, &D_801C9980);
    SetRotMatrix(&D_80169F78);
    func_80085EA0(&D_801F9644, &D_801C9980);
    SetTransMatrix(&D_801F9644);
    RotTrans(&bottom, &t0, &D_800B7198);
    RotTrans(&top, &t1, &D_800B7198);
    if ((D_800B7198 & 0xFFFFE000) || t0.vz < 8 || func_80025B40(t0.vx) > t0.vz) {
        PopMatrix();
        func_8007345C();
        return;
    }
    x0 = D_800B71C0 * t0.vx / t0.vz;
    y0 = D_800B71C0 * t0.vy / t0.vz;
    x1 = D_800B71C0 * t1.vx / t1.vz;
    y1 = D_800B71C0 * t1.vy / t1.vz;
    dx = t0.vx - t1.vx;
    dy = t0.vy - t1.vy;
    D_800B6F30 = t0.vz >> 2;
    p[0].vx = x0 + D_800B70E8 / 2;
    p[0].vy = y0 + D_800B71C8 / 2;
    p[1].vx = x1 + D_800B70E8 / 2;
    p[1].vy = y1 + D_800B71C8 / 2;
    len = SquareRoot0(dx * dx + dy * dy);
    dx *= D_800B71C0;
    dy *= D_800B71C0;
    if (len == 0) {
        return;
    }
    py = dx * 64;
    px = dy * 96;
    p[0].vx = -((nx * px >> 1) / (len * D_800B6F30)) + p[0].vx;
    p[0].vy += (nx * py >> 1) / (len * D_800B6F30);
    i = nx + 1;
    while (i--) {
        j = ny + 1;
        while (j--) {
            D_800B7480[i][j].vx = p[0].vx - (j * py + -i * px) / (len * D_800B6F30);
            D_800B7480[i][j].vy = p[0].vy - (j * px + i * py) / (len * D_800B6F30);
        }
    }
    n = 0;
    base = o->unk22E + 0x1BF;
    j = ny;
    while (j--) {
        i = nx;
        while (i--) {
            prim = (POLY_FT4 *)D_800B6B90;
            prim->x2 = D_800B7480[i][j].vx;
            prim->y2 = D_800B7480[i][j].vy;
            prim->x3 = D_800B7480[i + 1][j].vx;
            prim->y3 = D_800B7480[i + 1][j].vy;
            prim->x0 = D_800B7480[i][j + 1].vx;
            prim->y0 = D_800B7480[i][j + 1].vy;
            prim->x1 = D_800B7480[i + 1][j + 1].vx;
            prim->y1 = D_800B7480[i + 1][j + 1].vy;
            tex = &D_8015EB78[o->unk26E[n] + base + i + (ny - j - 1) * 8];
            *(u32 *)&prim->u0 = *(u32 *)&tex->u0;
            *(u32 *)&prim->u1 = *(u32 *)&tex->u1c;
            *(u16 *)&prim->u2 = *(u16 *)&tex->u2;
            *(u16 *)&prim->u3 = *(u16 *)&tex->u3;
            D_800B6B90 = (PackedFT4 *)(prim + 1);
            AddPrim(D_800B7018 + (D_800B6F30 >> 3), prim);
            n++;
        }
    }
    if (hud->count < 24) {
        hud->task[hud->count] = D_800B6DE0;
        hud->id[hud->count] = D_800B6DE0->id;
        hud->depth[hud->count] = t0.vz;
        box = &hud->box[hud->count++];
        box->x0 = D_800B7480[0][ny].vx;
        box->y0 = D_800B7480[0][ny].vy;
        box->x1 = D_800B7480[nx][0].vx;
        box->y1 = D_800B7480[nx][0].vy;
        o->unk1C = (box->x0 + box->x1) >> 1;
        o->unk1E = (box->y0 + box->y1) >> 1;
        o->unk20 = t0.vz;
        o->unk24.vx = o->pos.vx;
        o->unk24.vy = o->pos.vy + (o->unk1A >> 1);
        o->unk24.vz = o->pos.vz;
    }
    if (o->unk10 == 2) {
        o->unk4E = func_80025570(o->unk4E, 0x60, 0x20);
        o->unk26E[func_800754C8(nx * ny)] = 0x20;
        o->unk10 = 0;
        if (o->unk218 != -1) {
            o->unk20A = o->unk218;
            func_80051048();
        }
    }
    PopMatrix();
}
#endif

INCLUDE_SDATA("asm/dh2/nonmatchings/game_46C30", D_800B6650);

INCLUDE_SDATA("asm/dh2/nonmatchings/game_46C30", D_800B6658);

typedef struct {
    SVECTOR v[24];
    s16 angle[24];
    s16 spin[24];
    s16 unk120;
    s16 unk122;
} Unk8005B9F0;

s32 func_8005B9F0(Unk8005B9F0 *d) {
    s16 c = 0;
    s16 alive = 0;
    POLY_FT4 *prim = (POLY_FT4 *)D_800B7140;
    s16 i;
    s16 size;
    s16 t;
    s32 s;
    s32 cs;

    if ((u8 *)prim - D_800B70A8 > 0xD43F) {
        return 0;
    }
    SetRotMatrix(&D_80169F78);
    SetTransMatrix(&D_80169F78);
    i = 23;
    do {
        if (d->v[i].pad > 0) {
            d->v[i].pad -= 4;
            D_800B6F30 = RotTransPers(&d->v[i], (s32 *)&prim->x0, &D_800B6A90, &D_800B7198);
            if (D_800B6F30 >= 0x80 && !(D_800B7198 & ~0x1FFF)) {
                SetPolyFT4(prim);
                if (d->v[i].pad > 0x40 && (i & 1) && D_800B6F30 > 0x80 && d->unk122 != 0) {
                    prim->r0 = c;
                    prim->g0 = c / 2;
                    prim->b0 = c / 2;
                    SetShadeTex(prim, 1);
                    t = d->v[i].pad - 0x40;
                    if (t > 0x30) {
                        t += func_800754C8(0x30);
                    }
                    size = t * D_800B71C0 / D_800B6F30;
                    *(u32 *)&prim->u0 = ((TexWords *)D_8015EB78)[68].uv0;
                    *(u32 *)&prim->u1 = ((TexWords *)D_8015EB78)[68].uv1c;
                    *(u16 *)&prim->u2 = ((TexWords *)D_8015EB78)[68].uv2;
                    *(u16 *)&prim->u3 = ((TexWords *)D_8015EB78)[68].uv3;
                } else {
                    size = D_800B71C0 * 32 / D_800B6F30;
                    c = d->v[i].pad;
                    SetShadeTex(prim, 0);
                    prim->r0 = c;
                    prim->g0 = c;
                    prim->b0 = c;
                    *(u32 *)&prim->u0 = ((TexWords *)D_8015EB78)[9].uv0;
                    *(u32 *)&prim->u1 = ((TexWords *)D_8015EB78)[9].uv1c;
                    *(u16 *)&prim->u2 = ((TexWords *)D_8015EB78)[9].uv2;
                    *(u16 *)&prim->u3 = ((TexWords *)D_8015EB78)[9].uv3;
                }
                if (size > 0x40) {
                    size = 0x40;
                }
                s = (D_800982E4[d->angle[i] & 0xFFF] * size) >> 12;
                cs = (D_800982E4[(d->angle[i] + 0x400) & 0xFFF] * size) >> 12;
                d->angle[i] += d->spin[i];
                prim->x1 = s + prim->x0;
                prim->y1 = cs + prim->y0;
                prim->x2 = prim->x0 - s;
                prim->y2 = prim->y0 - cs;
                prim->x3 = cs + prim->x0;
                prim->y3 = prim->y0 - s;
                prim->x0 = prim->x0 - cs;
                prim->y0 = s + prim->y0;
                SetSemiTrans(prim, 1);
                AddPrim(D_800B7018 + ((D_800B6F30 - 0x80) >> 3), prim++);
                alive = -1;
            }
        }
    } while (i--);
    D_800B7140 = (PackedFT4 *)prim;
    return alive;
}

typedef struct {
    u8 pad0[0x40];
    u8 unk40[0x14A];
    s16 unk18A;
    u8 pad18C[0x10];
    s16 unk19C;
} Unk8005BE40_Obj;

void func_8005BE40(void) {
    Unk8005BE40_Obj *o;
    Unk801F7548 *w;
    SVECTOR unused;
    SVECTOR v;
    s16 a;
    s16 b;
    s16 c;

    o = (Unk8005BE40_Obj *)D_800B6DE0->vals;
    if ((u32)D_801F7540[2] < 8) {
        return;
    }
    w = (Unk801F7548 *)D_801F7540[2]->vals;
    a = func_80072734(2000, 0x1068, o->unk18A);
    b = func_80072734(2000, 0x1068, o->unk18A);
    c = v.vx + func_80072734(2000, 0x1068, o->unk18A);
    if (o->unk19C == -1) {
        func_80048B34(o, a, b, c, 2);
    }
    o->unk18A += D_800B639E * 100;
    func_800589F4((Unk80058DC4 *)o, a, 1);
    func_8005B9F0((Unk80059394 *)o->unk40);
    if (o->unk18A > 0x1000) {
        if (o->unk19C == -1) {
            w->unk36A--;
        }
        func_8007345C();
    }
}

void func_8005BF98(Unk8005BF98 *p, s16 v) {
    s16 i = 0x17;

    do {
        p->slots[i].unk6 = -1;
    } while (i--);
    p->unk122 = v;
    p->unk120 = 0;
}

typedef struct {
    SVECTOR pts[24];
    s16 unkC0[24];
    s16 unkF0[24];
    s16 idx;
} Unk8005BFCC;

void func_8005BFCC(Unk8005BFCC *p, SVECTOR *v) {
    p->idx = (p->idx + 1) % 24;
    p->pts[p->idx].vx = v->vx;
    p->pts[p->idx].vy = v->vy;
    p->pts[p->idx].vz = v->vz;
    p->pts[p->idx].pad = 0x80;
    p->unkC0[p->idx] = func_800754C8(0x1000);
    p->unkF0[p->idx] = func_800754C8(200) - 100;
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 pad6[0xA];
    u8 unk10;
    u8 pad11[0x3];
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 unk1A;
    u8 pad1C[0x18];
    SVECTOR unk34;
    s16 unk3C;
    u8 unk3E;
    u8 pad3F[0x1];
    Unk8005BF98 unk40;
    SVECTOR unk164;
    SVECTOR unk16C;
    s16 unk174;
    s16 unk176;
    u8 pad178[0x8];
    s16 unk180;
    s16 unk182;
    s16 unk184;
    s16 unk186;
    s16 unk188;
    s16 unk18A;
    s16 unk18C;
    s16 unk18E[3];
    s16 unk194[3];
    s16 unk19A;
    s16 unk19C;
    u8 pad19E[0x2];
    struct Task *unk1A0;
    s32 unk1A4;
    s16 unk1A8;
    s16 unk1AA;
} Unk8005C678;

void func_8005C0AC(void) {
    Unk8005C678 *o = (Unk8005C678 *)D_800B6DE0->vals;
    Unk801F7548 *w;
    SVECTOR *pos;
    s16 i;
    s16 a;

    if ((u32)D_801F7540[2] < 8) {
        return;
    }
    w = (Unk801F7548 *)D_801F7540[2]->vals;
    a = o->unk18C;
    if (o->unk18C > 400) {
        a = 400;
    }
    D_800B72E8.vx = o->unk0 + (a * D_800982E4[o->unk18E[0] & 0xFFF] >> 12);
    D_800B72E8.vy = o->unk2 + ((a * D_800982E4[o->unk18E[1] & 0xFFF] + a * 2) >> 12);
    D_800B72E8.vz = o->unk4 + (a * D_800982E4[o->unk18E[2] & 0xFFF] >> 12);
    D_800B73F8.vx = D_800B72E8.vx;
    D_800B73F8.vy = D_800B72E8.vy;
    D_800B73F8.vz = D_800B72E8.vz;
    func_8003EB60(&D_800B73F8);
    if (D_800B72E8.vy < D_800B73F8.vy) {
        D_800B72E8.vy = D_800B73F8.vy;
    }
    i = 2;
    do {
        o->unk18E[i] += o->unk194[i];
    } while (i--);
    func_8005BFCC(&o->unk40, &D_800B72E8);
    pos = &o->unk164;
    func_80024B8C(pos, &D_800B72E8, &D_800B73F8);
    D_800B73F8.vx = -D_800B73F8.vx;
    D_800B73F8.vy = -D_800B73F8.vy;
    o->unk164.vx = D_800B72E8.vx;
    o->unk164.vy = D_800B72E8.vy;
    o->unk164.vz = D_800B72E8.vz;
    func_8001F90C(D_801F9A5C[o->unk3C], &D_800B72E8, &D_800B73F8, -1);
    if (o->unk19C > 0) {
        func_800705A0(pos, 0x1000, 0x200, 0, -1, D_800B6DE0);
        if (o->unk10 == 2) {
            func_80048B34(pos, 3000, 3000, 3200, 2);
            func_8003E210(pos, &D_800B73F8, 4, 8, 6, 0);
            func_8003E210(pos, &D_800B73F8, 4, 0, -8, 0);
            func_8006B95C(pos);
            func_80058E28(pos);
            if (o->unk1AA != 0) {
                D_800B6BF0--;
            }
            func_8007345C();
            return;
        }
    }
    func_8005B9F0(&o->unk40);
    if (o->unk19C == -1) {
        func_80048B34(&o->unk164, 300, 300, 600, 2);
    }
    i = D_800B639E;
    while (i--) {
        o->unk18C += o->unk180;
        o->unk180--;
        o->unk0 += o->unk16C.vx;
        o->unk2 += o->unk16C.vy;
        o->unk4 += o->unk16C.vz;
        o->unk34.vz += o->unk176;
        o->unk18A--;
        if (o->unk18A == 0) {
            if (o->unk19C < 0) {
                func_8003E210(&o->unk164, &D_800B72E8, 4, 0, 0, 0);
                func_8003E210(&o->unk164, &D_800B72E8, 4, 0, 0, 0);
                func_8005D0E0(o);
                w->unk24E = func_800754C8(0x30) - 0x18;
                w->unk250 = func_800754C8(0x30) - 0x18;
                w->unk252 = func_800754C8(0x30) - 0x18;
            } else {
                w->unk268 = o->unk19C;
            }
            o->unk18A = 0;
            if (o->unk1AA != 0) {
                D_800B6BF0--;
            }
            if (D_800B6DE0->func == D_800B7350) {
                TRAP();
            } else {
                D_800B6DE0->func = func_8005BE40;
            }
        }
    }
}

void func_8005C5C0(void) {
    D_8015EB3C.unk0 = 0x1000;
    D_8015EB3C.unk10 = -0x66;
    D_8015EB3C.unk2 = 0;
    D_8015EB3C.unk4 = 0x3FFF;
    D_8015EB3C.unk12 = -0xCC;
    D_8015EB3C.unk6 = 0x400;
    D_8015EB3C.unk14 = -10;
    D_8015EB3C.unk8 = 0x21;
    func_80066B70(&D_8015EB3C, (s32)func_800669A0);
    D_8015EB3C.unk0 = 0;
    D_8015EB3C.unk10 = 0x66;
    D_8015EB3C.unk14 = -8;
    func_80066B70(&D_8015EB3C, (s32)func_800669A0);
}

typedef struct {
    u8 pad0[0x36A];
    s16 unk36A;
} Unk8005C678_T;

void func_8005C0AC(void);

s32 func_8005C678(SVECTOR *a, SVECTOR *b, s32 c, struct Task *owner) {
    SVECTOR unused;
    SVECTOR v = { -512, 0, 0 };
    Unk8005C678_T *t;
    Unk8005C678 *p;
    Unk8003BA6C_Task *task;
    s16 type = c;
    s32 d;
    s32 i;

    if ((u32)D_801F7540[2] < 8) {
        return 0;
    }
    t = (Unk8005C678_T *)D_801F7540[2]->vals;
    d = func_80025634(a, b);
    if ((s16)c == -1 && d < 0x670) {
        func_8003D51C(0x15);
        return 0;
    }
    task = func_8007307C(func_8005C0AC, 3, 0x1AC);
    if (task == NULL) {
        return 0;
    }
    func_8005C5C0();
    p = (Unk8005C678 *)task->data;
    p->unk1AA = 0;
    p->unk1A0 = owner;
    if (owner != NULL) {
        p->unk1A4 = owner->id;
    }
    if (type == -1) {
        if (--D_800B6C58 == 0) {
            func_80065D58(6);
            D_800B6C58 = func_800754C8(3) + 3;
        }
    }
    p->unk0 = a->vx;
    p->unk2 = a->vy;
    p->unk4 = a->vz;
    p->unk3C = 4;
    p->unk10 = 0;
    p->unk14 = -200;
    p->unk18 = 400;
    p->unk16 = -200;
    p->unk1A = 400;
    p->unk34.vx = D_800B6E90.vx;
    p->unk34.vy = D_800B6E90.vy;
    p->unk34.vz = 0;
    p->unk19C = type;
    p->unk3E = 0;
    if (type == -1) {
        d /= 96;
        t->unk36A++;
        p->unk182 = func_800754C8(0x1770) - 0x800;
        p->unk184 = func_800754C8(0x2000) - 0x1000;
        p->unk186 = func_800754C8(0x2000) - 0x1000;
    } else {
        if (type == -2) {
            d = func_80025634(a, b) / 96;
        } else {
            d = func_80025634(a, b) / 32;
        }
        p->unk1AA = -1;
        D_800B6BF0++;
        p->unk182 = func_800754C8(0xBB8) - 0x418;
        p->unk184 = func_800754C8(0x1060) - 0x830;
        p->unk186 = func_800754C8(0x1448) - 0x830;
    }
    if (d == 0) {
        d = 4;
    }
    p->unk16C.vx = (b->vx - a->vx) / d;
    p->unk16C.vy = (b->vy - a->vy) / d;
    p->unk16C.vz = (b->vz - a->vz) / d;
    p->unk164.vx = p->unk0;
    p->unk164.vy = p->unk2;
    p->unk164.vz = p->unk4;
    p->unk18C = 0;
    p->unk180 = d >> 1;
    p->unk188 = (p->unk180 + 1) * (p->unk180 / 2);
    p->unk174 = func_800754C8(0x80) - 0x40;
    p->unk176 = func_800754C8(0x80) - 0x40;
    p->unk1A8 = p->unk18A = d - 2;
    p->unk40.unk120 = 0;
    p->unk19A = 4;
    i = 2;
    do {
        p->unk18E[i] = func_800754C8(0x1000);
        if (type == -1) {
            p->unk194[i] = func_800754C8(0x140) - 0xA0;
        } else {
            p->unk194[i] = func_800754C8(0x40) - 0x20;
        }
    } while (i--);
    func_8005BF98(&p->unk40, -1);
    return -1;
}

INCLUDE_SDATA("asm/dh2/nonmatchings/game_46C30", D_800B6668);

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad6;
    s16 size[32];
    s16 rotA[32];
    s16 life[32];
    s16 velX[32];
    s16 velY[32];
    s16 unk148[32];
    s16 rotB[32];
    s16 spin[32];
    s16 unk208;
    s16 pad20A[3];
    Unk8002A35C ground;
} Unk8005D0E0_Data;

void func_8005CB50(void) {
    Unk8005D0E0_Data *d = (Unk8005D0E0_Data *)D_800B6DE0->vals;
    POLY_FT4 *prim = D_800B7140;
    POLY_FT4 *p;
    s16 sxy[2];
    s16 gxy[2];
    s32 otz;
    s16 z;
    s16 shade;
    s16 size;
    s16 a;
    s16 r;
    s16 b;
    s32 dx;
    s32 dy;
    s16 s;
    s16 c;
    s16 i;

    if ((u8 *)prim - D_800B70A8 > 0xD2FF) {
        func_8007345C();
        return;
    }
    SetRotMatrix(&D_80169F78);
    SetTransMatrix(&D_80169F78);
    RotTransPers((SVECTOR *)&d->ground, (s32 *)gxy, &D_800B6A90, &D_800B7198);
    otz = RotTransPers((SVECTOR *)d, (s32 *)sxy, &D_800B6A90, &D_800B7198);
    D_800B6F30 = otz;
    d->unk208 += 12;
    if (d->unk208 > 0x280) {
        func_8007345C();
        return;
    }
    z = D_800B6F30;
    if (z < 400) {
        z = 400;
    }
    if (otz < 0x100) {
        return;
    }
    if (otz > 6000) {
        return;
    }
    if (D_800B7198 & 0xFFFFE000) {
        return;
    }
    D_800B6F30 = otz - 0x100;
    shade = 0x80;
    if (d->unk208 > 0x180) {
        shade = (u32)(0x280 - d->unk208) >> 1;
    }
    shade >>= 2;
    p = prim;
    i = func_8002470C(0x20, 8);
    while (i--) {
        size = (d->velY[i] * D_800B71C0) / z;
        a = d->rotA[i];
        r = d->size[i];
        dx = (D_800982E4[a & 0xFFF] * r * 4) >> 16;
        dy = (D_800982E4[(a + 0x400) & 0xFFF] * r * 4) >> 16;
        p->x0 = (dx * D_800B71C0) / z + sxy[0];
        p->y0 = (dy * D_800B71C0) / z + sxy[1];
        b = d->rotB[i];
        s = (D_800982E4[b & 0xFFF] * size) >> 12;
        c = (D_800982E4[(b + 0x400) & 0xFFF] * size) >> 12;
        s = func_80024790(s, 0x100);
        c = func_80024790(c, 0x100);
        d->rotB[i] += d->spin[i];
        p->x1 = s + p->x0;
        p->y1 = c + p->y0;
        p->x2 = p->x0 - s;
        p->y2 = p->y0 - c;
        p->x3 = c + p->x0;
        p->y3 = p->y0 - s;
        p->x0 = p->x0 - c;
        p->y0 = s + p->y0;
        if (p->y0 > gxy[1]) {
            p->y0 = gxy[1] + ((p->y0 - gxy[1]) >> 3);
        }
        if (p->y1 > gxy[1]) {
            p->y1 = gxy[1] + ((p->y1 - gxy[1]) >> 3);
        }
        if (p->y2 > gxy[1]) {
            p->y2 = gxy[1] + ((p->y2 - gxy[1]) >> 3);
        }
        if (p->y3 > gxy[1]) {
            p->y3 = gxy[1] + ((p->y3 - gxy[1]) >> 3);
        }
        *(u32 *)&p->u0 = *(u32 *)&D_8015EB78[7];
        *(u32 *)&p->u1 = ((u32 *)&D_8015EB78[7])[9];
        *(u16 *)&p->u2 = ((u16 *)&D_8015EB78[7])[4];
        *(u16 *)&p->u3 = ((u16 *)&D_8015EB78[7])[6];
        SetPolyFT4(prim);
        SetShadeTex(prim, 0);
        p->r0 = shade;
        p->g0 = shade;
        p->b0 = shade;
        SetSemiTrans(prim, 1);
        AddPrim(D_800B7018 + (D_800B6F30 >> 3), p++);
        prim++;
        d->size[i] += d->life[i];
        if (d->life[i] != 0 && d->unk208 > 0x180) {
            d->life[i]--;
        }
    }
    D_800B7140 = prim;
}

void func_8005D0E0(Unk8002A35C *pos) {
    Unk8003BA6C_Task *t;
    Unk8005D0E0_Data *d;
    s16 i;

    t = func_8007307C(func_8005CB50, 3, 0x218);
    if (t == NULL) {
        return;
    }
    d = (Unk8005D0E0_Data *)t->data;
    d->unk208 = 0;
    d->x = pos->x;
    d->y = pos->y;
    d->z = pos->z;
    i = 31;
    D_800B6434 = 0x3FFF;
    do {
        d->size[i] = func_800754C8(0x20) + 0x40;
        d->rotA[i] = func_800754C8(0x1000);
        d->rotB[i] = func_800754C8(0x1000);
        d->spin[i] = func_800754C8(0x40) - 0x20;
        d->life[i] = func_800754C8(6) + 5;
        d->velX[i] = func_800754C8(0x40) - 0x20;
        d->velY[i] = func_800754C8(0x80) + 0x10;
    } while (i--);
    d->ground.x = pos->x;
    d->ground.y = pos->y;
    d->ground.z = pos->z;
    func_8003EB60(&d->ground);
    if (d->ground.y > pos->y - 0x100) {
        d->ground.y -= 0x200;
    }
    func_800658EC(0x40);
    func_80065C10(0x3F);
}

INCLUDE_DATA("asm/dh2/nonmatchings/game_46C30", D_80096F78);

INCLUDE_DATA("asm/dh2/nonmatchings/game_46C30", D_80096F88);

INCLUDE_DATA("asm/dh2/nonmatchings/game_46C30", D_80096F90);

INCLUDE_DATA("asm/dh2/nonmatchings/game_46C30", D_80096FB4);

INCLUDE_DATA("asm/dh2/nonmatchings/game_46C30", D_80096FC4);

INCLUDE_DATA("asm/dh2/nonmatchings/game_46C30", D_80096FE8);

INCLUDE_DATA("asm/dh2/nonmatchings/game_46C30", D_8009700C);

INCLUDE_DATA("asm/dh2/nonmatchings/game_46C30", D_8009701C);

INCLUDE_DATA("asm/dh2/nonmatchings/game_46C30", D_80097020);

INCLUDE_DATA("asm/dh2/nonmatchings/game_46C30", D_80097024);

INCLUDE_DATA("asm/dh2/nonmatchings/game_46C30", D_80097028);

INCLUDE_DATA("asm/dh2/nonmatchings/game_46C30", D_8009702C);

INCLUDE_DATA("asm/dh2/nonmatchings/game_46C30", D_80097030);

INCLUDE_DATA("asm/dh2/nonmatchings/game_46C30", D_80097034);
