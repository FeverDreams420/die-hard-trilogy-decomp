#include "common.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "task.h"
#include "dh1/object.h"
#include "dh1/prim.h"
#include "dh1/vec.h"
#include "dh1/world.h"
#include "dh1/actor/enemy.h"
#include "dh1/actor/spawn.h"
#include "dh1/effect/effect.h"
#include "dh1/engine/sound.h"
#include "dh1/engine/task.h"
#include "dh1/gfx/camera.h"
#include "dh1/gfx/draw.h"
#include "dh1/gfx/model.h"
#include "dh1/level/bomb.h"
#include "dh1/level/level_load.h"
#include "dh1/level/path.h"
#include "dh1/main.h"
#include "dh1/object/breakable.h"
#include "dh1/object/level_object.h"
#include "dh1/object/scenery.h"
#include "dh1/player/player_state.h"
#include "dh1/ui/high_score.h"
#include "dh1/ui/hud.h"
#include "dh1/ui/radar.h"
#include "dh1/ui/results.h"
#include "dh1/ui/text.h"
#include "dh1/ui/title.h"

extern struct {
    s32 unk0;
} D_801D7184;
extern u16 D_8008523C[];
void func_80056A64(void);

INCLUDE_DATA("asm/dh1/nonmatchings/object/level_object", D_800851C4);

INCLUDE_DATA("asm/dh1/nonmatchings/object/level_object", D_800851C8);

INCLUDE_DATA("asm/dh1/nonmatchings/object/level_object", D_8008523C);
void removeCurrentTask(void);
extern int lerp12(s32 a, s32 b, s32 t);
s16 func_8002501C(void *obj, void *model, s16 fade, s32 shadow, Anim *animp);
void func_80042538(Obj *o);
void func_8004DA48();
void func_800514D8(SVECTOR *pos, SVECTOR *rot, s16 type);

INCLUDE_RODATA("asm/dh1/nonmatchings/object/level_object", D_8007B0A4);

INCLUDE_RODATA("asm/dh1/nonmatchings/object/level_object", D_8007B0B4);

void func_800569DC(void) {
    void *task;
    Unk80056ADC *p;
    s16 i;

    task = createTask(func_80056A64, 1, 0xF2);
    if (task != NULL) {
        D_801F7D70 = task;
        p = D_801F7D70->unk1C;
        for (i = 0; i < 20; i++) {
            p->pos[i].vx = 0;
            p->pos[i].vy = 0;
            p->pos[i].vz = 0;
            p->unkA0[i] = 0;
            p->unkC8[i] = 0;
        }
        p->count = 0;
    }
}

typedef struct {
    char pad0[0xC8];
    s16 timers[20];
    s16 active;
} Unk80056A64;

void func_80056A64(void) {
    Unk80056A64 *d = (Unk80056A64 *)gCurTask->vals;
    s16 i;
    int unused[4];

    for (i = 0; i < 20; i++) {
        if (d->timers[i] != 0) {
            if (--d->timers[i] == 0) {
                d->active--;
            }
        }
    }
}

void func_80056ADC(SVECTOR *v, s16 arg1) {
    Unk80056ADC *p = D_801F7D70->unk1C;
    s16 i;

    if (p->count == 20) {
        return;
    }
    for (i = 0; i < 20; i++) {
        if (p->unkC8[i] == 0) {
            p->pos[i].vx = v->vx;
            p->pos[i].vy = v->vy;
            p->pos[i].vz = v->vz;
            p->unkA0[i] = arg1;
            p->unkC8[i] = 3;
            p->count++;
            return;
        }
    }
}

s16 func_80056B8C(Vec3s *from, s16 range) {
    Unk80056ADC *p = D_801F7D70->unk1C;
    s32 best;
    s16 found;
    s16 i;
    s32 d;

    if (p->count == 0) {
        return -1;
    }
    best = 0x7FFF0000;
    found = -1;
    for (i = 0; i < p->count; i++) {
        d = distanceXZ(from, (Vec3s *)&p->pos[i]) - p->unkA0[i];
        if (d < 0) {
            d = 0;
        }
        if (d < range && d < best) {
            best = d;
            found = i;
        }
    }
    return found;
}

typedef struct {
    s16 v[4][2];
} Unk8007B0A4;

typedef struct {
    s16 vx, vy, vz, pad;
} Unk80056C94_Vtx;

typedef struct {
    s16 unk0;
    s16 side;
    s16 pad4[2];
    s16 unk8;
    s16 unkA;
    Unk80056C94_Vtx v[8];
    s16 unk4C;
} Unk80056C94_Wall;
extern Unk8007B0A4 D_8007B0A4;

void func_80056C94(Unk800584A4 *p, s16 arg1, u16 flags) {
    Unk8007B0A4 off = D_8007B0A4;
    s16 open = arg1 - 0x3C;
    Unk800584A4 *q;
    Unk80056C94_Wall *w;
    s16 dx, dz, a, b;
    s16 i;
    s16 side;
    s16 *s0;
    s16 *s1;

    p[1].unk28 = 0xFFFF;
    p->unkA = 0x800 - ((flags << 6) & 0xC00);
    w = (Unk80056C94_Wall *)&p->unk2C;
    q = p + 1;
    p->unk0 = (p->unk0 & ~0x1FF) + 0x100;
    p->unk4 = (p->unk4 & ~0x1FF) + 0x100;
    if (flags & 0x10) {
        dx = 0x200;
        dz = 0;
        a = 0x200;
        b = 0x300;
    } else {
        dx = 0;
        dz = 0x200;
        a = 0x300;
        b = 0x200;
    }
    p->unk94 = a;
    p->unk98 = 0x800;
    p->unk9C = b;
    p->unk86 = 0;
    p->unk7C = p->unk0 - dx;
    p->unk7E = p->unk2;
    p->unk80 = p->unk4 - dz;
    q->unk7C = dx + p->unk0;
    q->unk7E = p->unk2;
    q->unk80 = dz + p->unk4;
    q->unk94 = a;
    q->unk98 = 0x800;
    q->unk9C = b;
    q->unk86 = 0;
    for (i = 0; i < D_800A31DC; i++) {
        if (D_800A3084[i].unk16 == 3 && D_800A3084[i].unk18 == (s16)(flags & 0xF)) {
            D_800A3084[i].unkE[0] = p->unkA;
            if (open) {
                D_800A3084[i].unkE[1] = 1;
            } else {
                D_800A3084[i].unkE[1] = 0;
            }
            D_800A3084[i].x = p->unk0;
            D_800A3084[i].unkE[2] = p->unk2;
            D_800A3084[i].z = p->unk4;
            D_800A3084[i].unk1E = p - D_800A3564;
            break;
        }
    }
    w->unk8 = open;
    side = (flags >> 4) & 3;
    w->side = side;
    w->unkA = 0x1F;
    w->unk4C = 0;
    w->v[0].vx = w->v[1].vx = p->unk0 + off.v[side][0];
    w->v[0].vz = w->v[1].vz = p->unk4 + off.v[(side - 1) & 3][0];
    w->v[2].vx = w->v[3].vx = p->unk0 + off.v[side][1];
    w->v[2].vz = w->v[3].vz = p->unk4 + off.v[(side - 1) & 3][1];
    w->v[0].vy = w->v[2].vy = p->unk2 + 0x500;
    w->v[1].vy = w->v[3].vy = p->unk2;
    side = (side + 2) & 3;
    w->v[4].vx = w->v[5].vx = p->unk0 + off.v[side][0];
    w->v[4].vz = w->v[5].vz = p->unk4 + off.v[(side - 1) & 3][0];
    w->v[6].vx = w->v[7].vx = p->unk0 + off.v[side][1];
    w->v[6].vz = w->v[7].vz = p->unk4 + off.v[(side - 1) & 3][1];
    w->v[4].vy = w->v[6].vy = p->unk2 + 0x500;
    w->v[5].vy = w->v[7].vy = p->unk2;
    if (D_800A2FFC == 0) {
        D_800A301C++;
        D_800A3074++;
    }
}

typedef struct {
    u8 pad0[8];
    u8 unk8;
    u8 pad9;
    s16 unkA;
} Unk8005704C_Self;

typedef struct {
    s16 unk0;
    s16 side;
    u8 pad4[4];
    s16 full;
    u16 width;
    SVECTOR p[8];
} Unk8005704C_Wall;

typedef struct {
    u8 pad0[0x2C];
    Unk8005704C_Wall wall;
    s16 unk78;
    u8 pad7A[2];
    Obj unk7C;
    u8 padAA[0x130 - 0x7C - sizeof(Obj)];
    Obj unk130;
} Unk8005704C;

typedef struct {
    SVECTOR *v[4];
    u16 tex;
    u16 unk12;
} Unk8005704C_Face;

void func_8005704C(void *arg0, void *arg1, Unk8005704C_Self *self) {
    Unk8005704C *obj = (Unk8005704C *)&D_800A3564[self->unkA];
    Unk8005704C_Wall *wall = &obj->wall;
    SVECTOR a;
    SVECTOR b;
    Unk8005704C_Face f;
    s16 w;
    s16 dx;
    s16 dz;

    if (obj->unk78 == 0) {
        func_80042538(&obj->unk7C);
        func_80042538(&obj->unk130);
    }
    f.v[1] = &b;
    f.v[2] = &a;
    f.tex = 0xE18;
    f.unk12 = 0x300;
    a.vy = wall->p[0].vy;
    b.vy = wall->p[1].vy;
    w = wall->width * 16 + 0x20;
    switch (wall->side) {
    case 0:
        dx = -w;
        dz = 0;
        break;
    case 2:
        dx = w;
        dz = 0;
        break;
    case 3:
        dx = 0;
        dz = w;
        break;
    case 1:
        dx = 0;
        dz = -w;
        break;
    default:
        dx = 0;
        dz = 0;
        break;
    }
    a.vx = b.vx = dx + wall->p[0].vx;
    a.vz = b.vz = dz + wall->p[0].vz;
    f.v[0] = &wall->p[1];
    f.v[3] = &wall->p[0];
    if (self->unk8 == 0) {
        func_800308F8((Unk8002DB90_Face *)&f);
    } else {
        func_80030EA4((Unk8002DB90_Face *)&f);
    }
    a.vx = b.vx = wall->p[2].vx - dx;
    a.vz = b.vz = wall->p[2].vz - dz;
    f.v[0] = &wall->p[3];
    f.v[3] = &wall->p[2];
    if (self->unk8 == 0) {
        func_800308F8((Unk8002DB90_Face *)&f);
    } else {
        func_80030EA4((Unk8002DB90_Face *)&f);
    }
    if (wall->full != 0) {
        a.vx = b.vx = wall->p[4].vx - dx;
        a.vz = b.vz = wall->p[4].vz - dz;
        f.v[0] = &wall->p[5];
        f.v[3] = &wall->p[4];
        if (self->unk8 == 0) {
            func_800308F8((Unk8002DB90_Face *)&f);
        } else {
            func_80030EA4((Unk8002DB90_Face *)&f);
        }
        a.vx = b.vx = dx + wall->p[6].vx;
        a.vz = b.vz = dz + wall->p[6].vz;
        f.v[0] = &wall->p[7];
        f.v[3] = &wall->p[6];
        if (self->unk8 == 0) {
            func_800308F8((Unk8002DB90_Face *)&f);
        } else {
            func_80030EA4((Unk8002DB90_Face *)&f);
        }
    }
}

typedef struct {
    u8 type;
    u8 unk1;
    u8 pad2;
    u8 unk3;
    u8 pad4[0xA];
    s16 unkE;
} Unk800572F4_Spawn;

typedef struct {
    u8 pad0[8];
    SVECTOR pos[8];
    SVECTOR rot[8];
    s16 ids[8];
    s16 count;
    u8 pad9A[0x14];
    s16 unkAE;
    u8 padB0[0xB0];
    s16 unk160;
    s16 unk162;
} Unk800572F4;

typedef struct {
    Anim anim;
    s16 unk20[5];
    s16 unk2A;
    s8 unk2C;
    u8 unk2D;
    s16 unk2E;
} Unk800572F4_Part;

typedef struct {
    s16 v[21];
} Unk800572F4_Tbl;
extern Unk800572F4_Tbl D_8007B0B4;

void func_800572F4(Unk800572F4 *d) {
    s32 c;
    Unk800572F4_Part part;
    SVECTOR pos;
    Unk800572F4_Tbl tbl = D_8007B0B4;
    Unk800572F4_Spawn *spawn;
    Unk800A30B4 *e;
    u32 *ot;
    s32 r;
    s16 a;
    s16 i;
    s16 j;
    s32 sn;
    s32 cs;

    part.anim.unk14 = 0;
    part.anim.id = 0;
    part.anim.time = 1;
    part.anim.blendState = 0;
    part.unk2A = 0xDAC;
    part.anim.blendStep = 0x1000;
    part.anim.id = 4;
    part.unk2C = 100;
    part.anim.unk1E = 0;
    part.anim.unk1C = 0;
    for (i = 0; i < d->count; i++) {
        spawn = (Unk800572F4_Spawn *)(D_800A2F1C + d->ids[i] * 0x1C);
        e = &D_800A30B4[spawn->unk1];
        a = spawn->unk3 - 1;
        if (a < 0) {
            a = 0;
        }
        part.unk20[0] = e->unk0;
        part.unk20[1] = e->unk2;
        part.unk20[2] = e->unk4;
        part.unk20[3] = e->unk6;
        part.unk20[4] = e->unk8;
        part.unk2D = e->unkA;
        part.unk2E = 0;
        part.anim.id = D_8007C550[a];
        d->pos[i].vy = d->unkAE;
        if (spawn->type == 13 || spawn->type == 14) {
            d->unk162 = d->unkAE;
            func_80032344((Unk80032344 *)&d->unk160, 1);
        } else if (func_8002501C(&d->pos[i], &d->rot[i], 0xFFF, 0, &part.anim) == 9 && D_800A326C >= 9) {
            if (D_801C1F00 != 0) {
                func_80031ED0(&d->pos[i], &d->rot[i], spawn->type);
            } else {
                ot = &gCurOt[D_800A326C];
                if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                    AddPrims(ot, D_800A2FAC + 0x14, D_800A2FAC);
                }
            }
        }
        switch (spawn->type) {
        case 6:
        case 12:
        case 15:
        case 16:
        case 17:
            e = &D_800A30B4[tbl.v[spawn->type]];
            part.unk20[0] = e->unk0;
            part.unk20[1] = e->unk2;
            part.unk20[2] = e->unk4;
            part.unk20[3] = e->unk6;
            part.unk20[4] = e->unk8;
            part.unk2D = e->unkA;
            for (j = 0; j < 5; j++) {
                c = D_800854C0[((j << 9) + 0x400) & 0xFFF];
                pos.vx = ((D_800854C0[(j << 9) & 0xFFF] * 3) >> 5) + d->pos[0].vx;
                pos.vy = d->unkAE;
                pos.vz = ((c * 3) >> 5) + d->pos[0].vz;
                if (func_8002501C(&pos, &d->rot[0], 0xFFF, 0, &part.anim) == 9) {
                    ot = &gCurOt[D_800A326C];
                    if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                        AddPrims(ot, D_800A2FAC + 0x14, D_800A2FAC);
                    }
                }
            }
            break;
        case 1:
            e = &D_800A30B4[spawn->unkE];
            part.unk20[0] = e->unk0;
            part.unk20[1] = e->unk2;
            part.unk20[2] = e->unk4;
            part.unk20[3] = e->unk6;
            part.unk20[4] = e->unk8;
            part.unk2D = e->unkA;
            r = d->rot[i].vy;
            sn = D_800854C0[r];
            cs = D_800854C0[(r + 0x400) & 0xFFF];
            pos.vx = (-(sn << 9) >> 12) + d->pos[i].vx;
            pos.vy = d->unkAE;
            pos.vz = ((cs << 9) >> 12) + d->pos[i].vz;
            if (func_8002501C(&pos, &d->rot[0], 0xFFF, 0, &part.anim) == 9) {
                ot = &gCurOt[D_800A326C];
                if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                    AddPrims(ot, D_800A2FAC + 0x14, D_800A2FAC);
                }
            }
            break;
        }
    }
}

typedef struct {
    Vec3s pos;
    u8 pad6[0x218];
    s16 radius;
} Unk80057918;

void func_80057918(Unk80057918 *p, s16 color) {
    Vec3s v;
    s16 a;
    s16 r;
    s32 dx, dz;

    func_8002A270(&p->pos, color);
    for (a = 0; a < 0x1000; a += 0x80) {
        r = p->radius;
        dx = D_800854C0[a & 0xFFF] * r;
        dz = D_800854C0[(a + 0x400) & 0xFFF] * r;
        v.x = (dx >> 12) + p->pos.x;
        v.y = p->pos.y;
        v.z = p->pos.z - (dz >> 12);
        func_8002A270(&v, (p->radius >> 7) + 7);
    }
}

void func_80057A10(void) {
    Unk8003D280 *d = (Unk8003D280 *)gCurTask->vals;
    PlayerObj *player;
    struct Task *self;
    s32 params[6];
    s32 xy;
    s16 vol;
    s16 vpan;
    s16 pan;
    s16 big;
    s16 any;
    s16 i;

    PushMatrix();
    SetRotMatrix(&D_801C0B64);
    SetTransMatrix(&D_801C0B64);
    D_800A326C = RotTransPers((SVECTOR *)d, &xy, (s32 *)&D_800A2EFC, &D_800A3394) >> 1;
    gCurOt -= 30;
    if (D_800A326C > D_800A2A22) {
        func_80032344((Unk80032344 *)&d->body[0], 1);
    } else {
        func_80032344((Unk80032344 *)&d->body[0], 0);
    }
    gCurOt += 30;
    PopMatrix();
    d->unk21E = (d->unk21E + 0x80) & 0x7FF;
    switch (d->unkA0) {
    case 0:
        func_800572F4((Unk800572F4 *)d);
        d->body[0].pos.vy = d->unk9E + d->unkA2;
        d->unkA2 += d->unk218;
        vol = lerp12(0x400, 0x480, d->unkA2 < 0 ? -d->unkA2 : d->unkA2);
        vpan = func_800508F0(&d->body[0].pos);
        pan = func_80050974(&d->body[0].pos, 0x3FFF);
        setVoicePitch(d->unk220, vol);
        func_80050158(d->unk220, pan, vpan);
        if (d->unkA2 == 0) {
            d->unkA0++;
            d->unkA8->unkA = 0x1F;
            stopVoice(d->unk220);
            params[0] = 0x17;
            params[1] = func_80050974(&d->body[0].pos, 0x3FFF);
            params[2] = func_800508F0(&d->body[0].pos) * 4;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            d->unk220 = func_8004FB78(params);
            params[0] = 0x18;
            params[1] = func_80050974(&d->body[0].pos, 0x3FFF);
            params[2] = func_800508F0(&d->body[0].pos) * 4;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            d->unk220 = func_8004FB78(params);
        }
        if (d->unk21C != 0) {
            func_80057918((Unk80057918 *)d, 6);
        }
        break;
    case 1:
        func_800572F4((Unk800572F4 *)d);
        d->body[0].pos.vy = d->unk9E;
        d->unkA8->unkA--;
        d->unkA2++;
        if (d->unk21C != 0) {
            func_80057918((Unk80057918 *)d, 6);
        }
        if (d->unkA2 == 0x20) {
            if (d->unk21C == 0) {
                func_8003D280();
            } else {
                d->unkA8->unk4C = -1;
            }
            any = 0;
            d->unkA0++;
            d->unkA8->unkA = 0;
            big = 0;
            for (i = 0; i < d->count; i++) {
                switch (D_800A2F1C[d->ids[i] * 0x1C]) {
                case 0:
                case 4:
                case 13:
                case 14:
                    break;
                case 6:
                case 12:
                case 15:
                case 16:
                case 17:
                    big = -1;
                default:
                    any = -1;
                    break;
                }
            }
            if (big != 0) {
                params[0] = 0x3D;
            } else if (any != 0) {
                params[0] = 0x38;
            } else {
                break;
            }
            params[1] = func_80050974((SVECTOR *)d, 0x3FFF);
            params[2] = func_800508F0((SVECTOR *)d) * 4;
            params[3] = (s16)randRange(0x100) + 0x380;
            params[4] = 0;
            params[5] = 1;
            params[3] += D_801C1EF0.unk6;
            func_8004FB78(params);
        }
        break;
    case 2:
        if (d->unk21C == 0) {
            if (++d->unkA2 >= 0x78) {
                d->unkA2 = 0;
                d->unkA0++;
                params[0] = 0x18;
                params[1] = func_80050974(&d->body[0].pos, 0x3FFF);
                params[2] = func_800508F0(&d->body[0].pos) * 4;
                params[3] = 0x400;
                params[4] = 0;
                params[5] = 0;
                d->unk220 = func_8004FB78(params);
            }
            break;
        }
        func_80057918((Unk80057918 *)d, 4);
        func_800572F4((Unk800572F4 *)d);
        if (D_800A32CC == 0) {
            if (D_801F7D50.unk0 != NULL) {
                player = (PlayerObj *)D_801F7D50.unk0->vals;
                xy = distanceXZ((Vec3s *)player, (Vec3s *)d);
                if ((u32)xy < 0x200) {
                    params[0] = 0x28;
                    params[1] = 0x3FFF;
                    params[2] = 0;
                    params[3] = 0x400;
                    params[4] = 0;
                    params[5] = 1;
                    params[3] += D_801C1EF0.unk6;
                    d->unk220 = func_8004FB78(params);
                    d->unkA2 = 0;
                    d->ids[1] = 0;
                    d->unkA0++;
                    d->count++;
                    d->pos[1].vx = player->x;
                    d->pos[1].vy = player->y;
                    d->pos[1].vz = player->z;
                    d->rot[1].vx = 0;
                    d->rot[1].vy = player->yaw;
                    d->rot[1].vz = 0;
                    D_801D2068.unk2E.unk8 = player->weapon;
                    D_801D2068.unk2E.unkC = player->health;
                    D_801D2068.unk2E.unkA = player->ammo;
                    D_801D2068.unk2E.unk0 = player->unk100;
                    D_801D2068.unk2E.unk10 = player->grenades[0];
                    D_801D2068.unk2E.unk12 = player->grenades[1];
                    self = gCurTask;
                    D_801D2068.unk2E.unk14 = player->grenades[2];
                    gCurTask = D_801F7D50.unk0;
                    removeCurrentTask();
                    gCurTask = self;
                    D_801F7D50.unk0 = NULL;
                    D_800A3174 = 0;
                    D_800A32CC = -1;
                }
            }
        } else if ((++d->unkA2 & 0xF) == 3) {
            d->center.vy += 0x400;
            func_80060A80((Vec3s *)d, 0, 0);
            d->center.vy -= 0x400;
        }
        break;
    case 3:
        if (d->unk21C != 0) {
            func_800572F4((Unk800572F4 *)d);
        }
        d->unkA8->unkA++;
        if (++d->unkA2 == 0x20) {
            d->unkA0++;
            d->unkA8->unkA = 0x1F;
            params[0] = 0x16;
            params[1] = func_80050974(&d->body[0].pos, 0x3FFF);
            params[2] = func_800508F0(&d->body[0].pos) * 4;
            params[3] = 0x200;
            params[4] = 0;
            params[5] = 0;
            d->unk220 = func_8004FB78(params);
        }
        break;
    case 4:
        vol = lerp12(0x400, 0x480, d->unkA2 < 0 ? -d->unkA2 : d->unkA2);
        vpan = func_800508F0(&d->body[0].pos);
        pan = func_80050974(&d->body[0].pos, 0x3FFF);
        setVoicePitch(d->unk220, vol);
        func_80050158(d->unk220, pan, vpan);
        if (d->unk21C != 0) {
            func_800572F4((Unk800572F4 *)d);
        }
        d->body[0].pos.vy = d->unk9E + d->unkA2;
        d->unkA2 -= d->unk218;
        if (d->unkA2 == d->unk21A) {
            stopVoice(d->unk220);
            d->unkA0 = 0;
            D_800A3084[d->node].unkE[3] = 0;
            removeCurrentTask();
            D_800A344C--;
        }
        break;
    }
}

INCLUDE_RODATA("asm/dh1/nonmatchings/object/level_object", D_8007B18C);

typedef struct {
    s16 v[5];
} Unk800582A0_Models;
extern Unk800582A0_Models D_8007B18C;

void func_800582A0(Unk800584A4 *obj, s16 type, s16 arg2) {
    Unk800582A0_Models models = D_8007B18C;

    obj->unk8 = 0;
    obj->unkA = randRange(0x1000);
    obj->unkC = 0;
    obj->unk10 = 0x1000;
    obj->unk14 = 0x1000;
    obj->unk18 = 0x1000;
    obj->unk94 = 0x100;
    obj->unk98 = 0x200;
    obj->unk9C = 0x100;
    obj->unk7C = obj->unk0;
    obj->unk7E = obj->unk2;
    obj->unk80 = obj->unk4;
    obj->unk86 = obj->unkA;
    obj->unk20 = D_801D70F0[models.v[type - 66]];
    obj->unk2C = arg2 & 0x1F;
    obj->unk30 = arg2 >> 5;
    obj->unk2E = models.v[type - 66];
}

extern void func_800514D8();

void func_800583AC(void *arg0, void *arg1, Unk800584A4 *self) {
    Unk800584A4 *obj = &D_800A3564[self->unkA];
    Vec3s *target;

    if (obj->unk2A != 0) {
        obj->unk86 = obj->unkA = (obj->unkA + 0x10) & 0xFFF;
        func_80032344((Unk80032344 *)obj, 1);
        if (D_801F7D50.unk0 != NULL) {
            target = (Vec3s *)D_801F7D50.unk0->vals;
            if (distanceXZ((Vec3s *)obj, target) < 0x180 && target->y - obj->unk2 < 0x200) {
                func_8004DE24((Unk80032344 *)obj, 0x50);
                func_800514D8(obj, &obj->unk8, obj->unk2C);
                if (obj->unk30 != 0) {
                    D_800A61D0[obj->unk30] = -1;
                }
                obj->unk2A = 0;
            }
        }
    }
}

void func_800584A4(Unk800584A4 *obj) {
    obj->unk8 = 0;
    obj->unk0 = (obj->unk0 & ~0x1FF) + 0x100;
    obj->unk4 = (obj->unk4 & ~0x1FF) + 0x100;
    obj->unkA = randRange(0x1000);
    obj->unkC = 0;
    obj->unk10 = 0x1000;
    obj->unk14 = 0x1000;
    obj->unk18 = 0x1000;
    obj->unk20 = D_801D7184.unk0;
    obj->unk2C = 1;
}

void func_80058520(void *arg0, void *arg1, Unk800584A4 *self) {
    Unk800584A4 *obj = &D_800A3564[self->unkA];

    if (--obj->unk2C <= 0) {
        obj->unkA += 0x20;
        func_8004DA48(obj, &obj->unk8, 0x25, 0, 0x40, 0, 0x1000, 0x10, (s16)randRange(0x200));
        obj->unk2C = 10;
    }
}

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u8 pad6[0xA];
    s16 unk10;
    u8 pad12[2];
    s16 unk14;
    u8 pad16[0xEC];
    s16 unk102;
    u8 pad104[0xE];
    s16 unk112;
} Unk800585D4;

void func_800585D4(void) {
    Unk800585D4 *src = (Unk800585D4 *)gCurTask->vals;
    Unk800584A4 *obj;
    GridCell *cell;
    s16 gx, gz;

    gx = (src->x >> 9) + D_800A79F0.x;
    gz = (src->z >> 9) + D_800A79F0.z;
    cell = D_800A79F0.cells + D_800A79F0.w * gz + gx;
    cell->unk4 = func_800583AC;
    cell->unkA = D_800A3074;
    obj = &D_800A3564[D_800A3074];
    obj->unk2A = -1;
    obj->unk0 = src->x;
    obj->unk2 = src->y;
    obj->unk4 = src->z;
    obj->unk8 = src->unk10;
    obj->unkA = src->unk112;
    obj->unkC = src->unk14;
    obj->unk10 = 0x1000;
    obj->unk14 = 0x1000;
    obj->unk18 = 0x1000;
    obj->unk20 = D_801D70F0[38];
    obj->unk7C = obj->unk0;
    obj->unk7E = obj->unk2;
    obj->unk94 = 0x100;
    obj->unk98 = 0x200;
    obj->unk9C = 0x100;
    obj->unk28 = 0xFF00;
    obj->unk30 = 0;
    obj->unk2E = 0x26;
    obj->unk80 = obj->unk4;
    obj->unk86 = obj->unkA;
    obj->unk2C = src->unk102;
    D_800A3074++;
    func_8003D8EC((Unk80045164 *)src, -1);
    removeCurrentTask();
}

void func_80058788(void) {
    s16 i;
    s16 count;
    Unk800584A4 *obj;
    GridCell *cell;
    s16 col;
    s16 row;

    count = 0;
    for (i = 0; i < D_800A3074; i++) {
        obj = &D_800A3564[i];
        if (obj->unk28 == 0xFF00) {
            col = (obj->unk0 >> 9) + D_800A79F0.x;
            row = (obj->unk4 >> 9) + D_800A79F0.z;
            count++;
            cell = D_800A79F0.cells + D_800A79F0.w * row + col;
            cell->unk4 = 0;
            cell->unkA = 0;
            obj->unk2A = 0;
        }
    }
    D_800A3074 -= count;
}

typedef struct {
    s16 model;
    s16 animModel;
    s16 frames;
    s16 unk6;
} Unk80058898_Def;

typedef struct {
    s32 model;
    s16 flags[10];
    s16 frames;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
} Unk80058898_Anim;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 pad6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 padE;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 pad1C;
    s32 unk20;
    u8 pad24[8];
    Unk80058898_Anim anim;
    u8 pad50[0x2C];
    s16 unk7C;
    s16 unk7E;
    s16 unk80;
    u8 pad82[0x12];
    s32 unk94;
    s32 unk98;
    s32 unk9C;
    u8 padA0[6];
    s16 unkA6;
} Unk80058898;
extern Unk80058898_Def D_800851C4[];

void func_80058898(Unk80058898 *obj, s16 type) {
    s16 idx = type - 72;
    s16 model = D_800851C4[idx].model;
    s16 animModel = D_800851C4[idx].animModel;
    Unk80058898_Anim *anim;
    s16 i;

    obj->unkC = 0;
    obj->unkA = 0;
    obj->unk8 = 0;
    obj->unk18 = 0x1000;
    obj->unk14 = 0x1000;
    obj->unk10 = 0x1000;
    obj->unk20 = D_801D70F0[model];
    obj->unk7C = obj->unk0;
    obj->unk7E = obj->unk2;
    obj->unk94 = 0x80;
    obj->unk80 = obj->unk4;
    obj->unk98 = D_800851C4[idx].unk6;
    obj->unk9C = 0x80;
    obj->unkA6 = 0;
    obj->anim.unk1A = 0;
    obj->anim.unk1C = 0;
    anim = &obj->anim;
    if (animModel != -1) {
        anim->model = D_801D70F0[animModel];
        anim->unk20 = anim->frames = D_800851C4[idx].frames;
        anim->unk1E = -1;
        for (i = 0; i < anim->frames; i++) {
            anim->flags[i] = 1;
        }
    } else {
        anim->unk1E = 0;
        anim->frames = 0;
        anim->unk1A = 0;
        anim->unk20 = 0;
    }
}

void func_800589E8(void *arg0, void *arg1, Unk800584A4 *self) {
    Unk800584A4 *obj = &D_800A3564[self->unkA];
    Unk8003516C_Faces *faces = &((Unk8003516C *)obj)->faces;
    Unk80032344_Face *f;
    s32 params[6];
    s16 i;

    if (obj->unk2A == 0) {
        return;
    }
    if (obj->unkA6 != 0) {
        func_8003516C((Unk8003516C *)obj);
        if (D_801C1EFC != 0) {
            params[0] = 0x2B;
            params[1] = func_80050974((SVECTOR *)obj, 0x3FFF);
            params[2] = func_800508F0((SVECTOR *)obj) * 4;
            params[3] = 0x500;
            params[4] = 0;
            params[5] = 0;
            func_8004FB78(params);
        }
    }
    obj->unkA6 = 0;
    obj->unk86 = obj->unkA;
    func_80042538((Obj *)&obj->unk7C);
    func_80032344((Unk80032344 *)obj, 1);
    if (faces->state != 0) {
        obj->unk8 = D_8008523C[faces->state];
        obj->unkA += 0x10;
        faces->state--;
    }
    if (faces->left == 0) {
        return;
    }
    if (faces->timer != 0) {
        faces->timer--;
    }
    SetRotMatrix(&D_801FB868);
    SetTransMatrix(&D_801FB868);
    f = (Unk80032344_Face *)(faces->data + 8);
    for (i = 0; i < faces->count; i++, f++) {
        if (faces->used[i] != 0) {
            D_8007FF9C[f->flags & 0x1F](f);
        }
    }
    SetRotMatrix(&D_801C0B64);
    SetTransMatrix(&D_801C0B64);
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 pad4;
    s16 unk6;
    u8 r;
    u8 g;
    u8 b;
    u8 pad9;
    s16 unkC;
} Unk80058C04_Glow;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 pad6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 padE;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 pad1C;
    s32 unk20;
    u8 pad24[8];
    Unk80058C04_Glow glow;
    u8 pad3A[0x42];
    s16 unk7C;
    s16 unk7E;
    s16 unk80;
    u8 pad82[4];
    s16 unk86;
    u8 pad88[0xC];
    s32 unk94;
    s32 unk98;
    s32 unk9C;
    u8 padA0[6];
    s16 unkA6;
} Unk80058C04;

void func_80058C04(Unk80058C04 *obj, s16 type, s16 flags) {
    s16 idx;
    s16 on;
    s16 dir;
    Unk80058C04_Glow *glow;

    obj->unk2 = (flags & 0x3F) << 6;
    on = flags & 0x80;
    dir = (flags & 0xC0) << 4;
    idx = type - 0x30;
    glow = &obj->glow;
    obj->unk2 += D_80080A18[D_800A307C];
    obj->unkC = 0;
    obj->unkA = 0;
    obj->unk8 = 0;
    obj->unk18 = 0x1000;
    obj->unk14 = 0x1000;
    obj->unk10 = 0x1000;
    obj->unk20 = D_801D70F0[idx];
    obj->unk7C = obj->unk0;
    obj->unk7E = obj->unk2 - 0x180;
    obj->unk80 = obj->unk4;
    obj->unkA6 = 0;
    obj->unk86 = 0;
    obj->unk94 = 0x60;
    obj->unk98 = 0x800;
    obj->unk9C = 0x60;
    obj->glow.unk0 = randRange(0x1000);
    obj->glow.unk6 = 0x2FD4;
    if (idx == 11) {
        obj->glow.unk2 = -1;
    } else {
        obj->glow.unk2 = 0;
    }
    glow->unkC = 0;
    switch (idx) {
    case 0:
        if (on) {
            glow->r = 0x40;
            glow->g = 0x40;
            glow->b = 0x40;
        } else {
            glow->r = 0x10;
            glow->g = 0x10;
            glow->b = 0x40;
        }
        break;
    case 1:
        if (on) {
            glow->r = 0x40;
            glow->g = 0x10;
            glow->b = 0x40;
        } else {
            glow->r = 0x50;
            glow->g = 0x10;
            glow->b = 0x10;
        }
        break;
    case 2:
        if (on) {
            glow->r = 0x10;
            glow->g = 0x40;
            glow->b = 0x10;
            break;
        }
    case 11:
        glow->r = 0x40;
        glow->g = 0x40;
        glow->b = 0x10;
        break;
    case 42:
        glow->r = 0x10;
        glow->g = 0x40;
        glow->b = 0x10;
        glow->unk6 = 0x4000;
        obj->unk20 = D_801D70F0[62];
        obj->unkA = dir;
        glow->unkC = 999;
        break;
    case 43:
        glow->r = 0x10;
        glow->g = 0x40;
        glow->b = 0x10;
        glow->unk6 = 0x4000;
        obj->unk20 = D_801D70F0[63];
        obj->unkA = dir;
        glow->unkC = 999;
        break;
    case 44:
        glow->r = 0x40;
        glow->g = 0x10;
        glow->b = 0x10;
        glow->unk6 = 0x4000;
        obj->unk20 = D_801D70F0[64];
        obj->unkA = dir;
        glow->unkC = 999;
        break;
    }
}

extern s32 D_801D7084[];
extern s32 D_801D70B8[];

INCLUDE_DATA("asm/dh1/nonmatchings/object/level_object", D_80085250);

INCLUDE_DATA("asm/dh1/nonmatchings/object/level_object", D_80085254);

extern void *D_800A3154;
extern void func_8004ACD4(SVECTOR *pos);

typedef struct {
    s16 unk0, unk2, unk4, unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    u8 padE[0x1E];
    s16 unk2C;
    s16 unk2E;
    u8 pad30[2];
    s16 unk32;
    u8 r, g, b, pad37;
    s16 unk38;
    s16 unk3A;
    s16 unk3C;
    u8 pad3E[0x68];
    s16 unkA6;
} Unk80058E74;

typedef struct {
    s16 unk0, unk2, unk4, unk6;
    u8 r, g, b, pad7;
    s16 unkC;
    s16 unkE;
    s16 unk10;
} Sub80058E74;

void func_80058E74(void *arg0, void *arg1, Unk800584A4 *self) {
    Unk80058E74 *obj = (Unk80058E74 *)&D_800A3564[self->unkA];
    Sub80058E74 *q = (Sub80058E74 *)&obj->unk2C;
    Unk80059DB8_Prim *prim;
    SVECTOR v;
    Vec3s p;
    s16 sxy[2];
    u8 *tex;
    u32 *ot;
    s32 z;
    s32 cs;
    s32 sn;
    s32 k;
    u16 u3;
    s32 m;
    s16 size;
    s16 c;
    s16 t;
    s16 a;
    u8 r, g, b;

    v.vx = 0;
    v.vy = -0xE0;
    v.vz = 0;
    switch (obj->unk38) {
    case 0:
        break;
    case 1:
        obj->unk8 += q->unkE;
        if (obj->unk8 >= 0) {
            q->unkE -= 5;
            obj->unk8 -= 4;
        } else {
            q->unkE += 5;
            obj->unk8 += 4;
        }
        obj->unkC += q->unk10;
        if (obj->unkC >= 0) {
            q->unk10 -= 5;
            obj->unkC -= 4;
        } else {
            q->unk10 += 5;
            obj->unkC += 4;
        }
        if ((obj->unk8 < 0 ? -obj->unk8 : obj->unk8) < 10 && (q->unkE < 0 ? -q->unkE : q->unkE) < 5 &&
            (obj->unkC < 0 ? -obj->unkC : obj->unkC) < 10 && (q->unk10 < 0 ? -q->unk10 : q->unk10) < 5) {
            q->unkC++;
        }
        break;
    case 2:
        obj->unkA6 = 0;
        obj->unk8 = 0;
        obj->unkC = 0;
        obj->unk38 = 0;
        break;
    case 999:
        v.vy = 0;
        break;
    }
    func_80032344((Unk80032344 *)obj, 1);
    SetRotMatrix(&D_801FB868);
    SetTransMatrix(&D_801FB868);
    prim = gNextPrim;
    z = RotTransPers(&v, (s32 *)sxy, &D_800A2EFC, &D_800A3394) >> 1;
    D_800A326C = z - 20;
    if (D_800A326C > 8 && D_800A326C < 0x600) {
        r = q->r;
        g = q->g;
        b = q->b;
        if (q->unk2 != 0) {
            k = randRange(0x200);
            m = (u16)q->unk6 - 0x100;
            size = (s16)(k + m) / D_800A326C;
            g = lerp12(0x10, 0x40, (s16)randRange(0x1000));
        } else {
            size = q->unk6 / D_800A326C;
        }
        if (D_800A326C > D_800A2A22) {
            c = (0x100 - (D_800A326C - D_800A2A22)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            t = c << 5;
            r = lerp12(0, r, t);
            g = lerp12(0, g, t);
            b = lerp12(0, b, t);
            v.vx = 0xA0;
            v.vy = 0;
            v.vz = 0x78;
            p.y = 0;
            p.x = sxy[0];
            p.z = sxy[1];
            a = -angleXZ((Vec3s *)&v, &p) + 0x200;
            sn = (size * D_800854C0[a & 0xFFF]) >> 12;
            cs = (size * D_800854C0[(a + 0x400) & 0xFFF]) >> 12;
            prim->x0 = sxy[0] - cs;
            prim->y0 = sn + sxy[1];
            prim->x1 = sn + sxy[0];
            prim->y1 = cs + sxy[1];
            prim->x2 = sxy[0] - sn;
            prim->y2 = sxy[1] - cs;
            prim->x3 = cs + sxy[0];
            prim->y3 = sxy[1] - sn;
            tex = (u8 *)D_800A3154 + 0xC34;
            *(u32 *)&prim->uv0 = *(u32 *)(tex + 0);
            prim->uvt1 = *(u32 *)(tex + 0x14);
            prim->uv2 = *(u16 *)(tex + 8);
            u3 = *(u16 *)(tex + 0xC);
            prim->code = 0x2C;
            setlen(prim, 9);
            prim->r0 = r;
            prim->g0 = g;
            prim->b0 = b;
            prim->uv3 = u3;
            prim->code = (prim->code & ~1) | 2;
            ot = &gCurOt[D_800A326C];
            if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                AddPrim(ot, prim);
            }
            prim++;
        }
    }
    gNextPrim = prim;
    q->unk0 += 0x10;
    SetRotMatrix(&D_801C0B64);
    SetTransMatrix(&D_801C0B64);
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 pad4[2];
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 padE;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 pad1C;
    s32 unk20;
    s32 pad24[2];
    s16 unk2C;
} Unk8005942C;

void func_8005942C(Unk8005942C *obj, s16 idx, s32 angle) {
    s16 speed;
    s32 off;

    angle *= 64;
    obj->unk2 = angle;
    off = D_80080A18[D_800A307C];
    obj->unkC = 0;
    obj->unkA = 0;
    obj->unk8 = 0;
    obj->unk18 = 0x1000;
    obj->unk14 = 0x1000;
    obj->unk10 = 0x1000;
    obj->unk2 = angle + off;
    obj->unk20 = D_801D7084[idx];
    speed = randRange(16) + 48;
    if ((s16)randRange(2)) {
        speed = -speed;
    }
    obj->unk2C = speed;
}

void func_800594E4(void *arg0, void *arg1, Unk800584A4 *self) {
    Unk800584A4 *obj = &D_800A3564[self->unkA];

    obj->unkA = (obj->unkA + obj->unk2C) & 0xFFF;
    func_80032344((Unk80032344 *)obj, 1);
}

void func_80059540(Unk800360C8 *obj, s16 idx, s16 arg) {
    s16 models[5] = { 0x0C, 0x4E, 0x4F, 0x50, 0x51 };
    s16 angle = arg & 7;

    obj->unkA = angle << 9;
    obj->unkC = 0;
    obj->unk8 = 0;
    obj->unk94 = 0x80;
    obj->unk98 = 0x190;
    obj->unk9C = 0x280;
    obj->unkA6 = 0;
    obj->unk18 = 0x1000;
    obj->unk14 = 0x1000;
    obj->unk10 = 0x1000;
    obj->unk7C = obj->unk0;
    obj->unk7E = obj->unk2;
    obj->unk80 = obj->unk4;
    obj->unk86 = obj->unkA;
    obj->unk20 = D_801D70F0[models[arg >> 3]];
    obj->unk4C = models[arg >> 3];
    obj->unk40 = 0;
    obj->unk44 = obj->unk2;
    obj->unk2C = obj->unk0;
    obj->unk30 = obj->unk4;
    obj->unk3E = angle;
    obj->unk48 = 2;
    obj->unk4A = 0;
}

typedef struct {
    s16 dx, dz, ang;
} Unk8005963C_Off;
extern Unk8005963C_Off D_80085250[][4];

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 pad6[2];
    s16 unk8;
    u8 padA[2];
    s16 unkC;
    u8 padE[2];
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
} Sub8005963C;

void func_8005963C(void *arg0, void *arg1, Unk800584A4 *self) {
    Unk800584A4 *obj = &D_800A3564[self->unkA];
    Sub8005963C *sub = (Sub8005963C *)&obj->unk2C;
    s32 params[6];
    SVECTOR unused;
    s32 i;
    s16 a;
    s32 x;

    if (obj->unk2A == 0) {
        return;
    }
    obj->unk8C = 0;
    obj->unk8E = 0;
    obj->unk90 = 0;
    func_80032344((Unk80032344 *)obj, 1);
    if (obj->unkA6 < 0) {
        obj->unkA6 = 0;
    }
    switch (sub->unk14) {
    case 0:
        if (obj->unkA6 == 0) {
            break;
        }
        if (obj->unkA6 >= 3) {
            func_8004ACD4((SVECTOR *)obj);
            params[0] = (s16)randRange(2) + 16;
            params[1] = func_80050974((SVECTOR *)obj, 0x3FFF);
            params[2] = func_800508F0((SVECTOR *)obj) * 4;
            params[3] = -1;
            params[4] = 0;
            params[5] = 0;
            func_8004FB78(params);
            D_800A2A1A += 10;
            func_80056ADC((SVECTOR *)obj, 0x1200);
            if (sub->unk1E != 0) {
                func_8004DE24((Unk80032344 *)obj, 100);
                obj->unk2A = 0;
                break;
            }
            func_8004DA48(obj, &obj->unk8, sub->unk20, 0, 0x40, 0, 0x1000, 0x20, 0);
            obj->unk20 = D_801D7184.unk0;
            obj->unk18 = 0x4000;
            obj->unk14 = 0x4000;
            obj->unk10 = 0x4000;
            obj->unk4A = 1;
            if ((s16)randRange(2) == 0) {
                break;
            }
        }
        sub->unk10 = 0x80;
        sub->unk16 = 0x80;
        sub->unk14++;
        x = D_800A7A28[obj->unkB2].unk0;
        a = x < 0;
        i = a;
        if (D_800A7A28[obj->unkB2].unk4 < 0) {
            i = a | 2;
        }
        sub->unk8 = sub->unk0 + D_80085250[sub->unk12 & 3][i].dx;
        sub->unkC = sub->unk4 + D_80085250[sub->unk12 & 3][i].dz;
        if (sub->unk12 >= 4) {
            sub->unk1A = -D_80085250[sub->unk12 & 3][i].ang;
        } else {
            sub->unk1A = D_80085250[sub->unk12 & 3][i].ang;
        }
        obj->unkC = lerp12(0, sub->unk1A, sub->unk10);
        a = sub->unk18;
        obj->unk2 = lerp12(a, a + 0x80, sub->unk10);
        obj->unk7C = lerp12(sub->unk0, sub->unk8, sub->unk10);
        obj->unk80 = lerp12(sub->unk4, sub->unkC, sub->unk10);
        obj->unk94 = lerp12(0x80, 200, sub->unk10);
        obj->unk98 = lerp12(400, 0x100, sub->unk10);
        break;
    case 1:
        sub->unk10 += sub->unk16;
        sub->unk16 += 30;
        if (sub->unk10 >= 0x1000) {
            sub->unk10 = 0x1000;
            sub->unk16 = -(sub->unk16 >> 2);
            sub->unk1C--;
        }
        obj->unkC = lerp12(0, sub->unk1A, sub->unk10);
        a = sub->unk18;
        obj->unk2 = lerp12(a, a + 0x80, sub->unk10);
        obj->unk7C = lerp12(sub->unk0, sub->unk8, sub->unk10);
        obj->unk80 = lerp12(sub->unk4, sub->unkC, sub->unk10);
        obj->unk94 = lerp12(0x80, 200, sub->unk10);
        obj->unk98 = lerp12(400, 0x100, sub->unk10);
        if (sub->unk1C == 0) {
            obj->unkA6 = 0;
            sub->unk14++;
        }
        break;
    case 2:
        if (obj->unkA6 >= 3) {
            func_8004ACD4((SVECTOR *)obj);
            params[0] = (s16)randRange(2) + 16;
            params[1] = func_80050974((SVECTOR *)obj, 0x3FFF);
            params[2] = func_800508F0((SVECTOR *)obj) * 4;
            params[3] = -1;
            params[4] = 0;
            params[5] = 0;
            func_8004FB78(params);
            D_800A2A1A += 10;
            func_80056ADC((SVECTOR *)obj, 0x1200);
            if (sub->unk1E == 0) {
                func_8004DA48(obj, &obj->unk8, sub->unk20, 0, 0x40, 0, 0x1000, 0x20, 0);
                obj->unk18 = 0x4000;
                obj->unk14 = 0x4000;
                obj->unk10 = 0x4000;
                obj->unk20 = D_801D7184.unk0;
                obj->unk4A = 1;
            } else {
                func_8004DE24((Unk80032344 *)obj, 100);
                obj->unk2A = 0;
            }
        }
        obj->unkA6 = 0;
        break;
    }
    func_80042538((Obj *)&obj->unk7C);
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 pad6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 padE;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 pad1C;
    s32 unk20;
    u8 pad24[0x58];
    s16 unk7C;
    s16 unk7E;
    s16 unk80;
    s16 pad82[2];
    s16 unk86;
    u8 pad88[0xC];
    s32 unk94;
    s32 unk98;
    s32 unk9C;
    u8 padA0[6];
    s16 unkA6;
} Unk80059BC4;

void func_80059BC4(Unk80059BC4 *obj, s16 idx, s32 angle) {
    s16 scale[5] = { 0x1800, 0x1000, 0x1000, 0x1000, 0x1800 };
    SVECTOR ofs[5] = {
        { 0x280, 0x80, 0x80, 0 },
        { 0x100, 0x80, 0x300, 0 },
        { 0x100, 0x7E, 0x100, 0 },
        { 0x90, 0x340, 0x90, 0 },
        { 0xA0, 0x200, 0xA0, 0 },
    };

    obj->unkC = 0;
    obj->unk8 = 0;
    obj->unkA = angle << 9;
    obj->unk7C = obj->unk0;
    obj->unk7E = obj->unk2;
    obj->unk80 = obj->unk4;
    obj->unk94 = ofs[idx - 0x5D].vx;
    obj->unk98 = ofs[idx - 0x5D].vy;
    obj->unk9C = ofs[idx - 0x5D].vz;
    obj->unkA6 = 0;
    obj->unk86 = obj->unkA;
    obj->unk10 = obj->unk14 = obj->unk18 = scale[idx - 0x5D];
    obj->unk20 = D_801D70B8[idx];
}

void func_80059D64(void *arg0, void *arg1, Unk800584A4 *self) {
    Unk800584A4 *obj = &D_800A3564[self->unkA];

    func_80032344((Unk80032344 *)obj, 1);
    func_80042538((Obj *)&obj->unk7C);
}

