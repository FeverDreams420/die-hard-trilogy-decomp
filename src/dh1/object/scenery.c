#include "common.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "dh1/object.h"
#include "dh1/prim.h"
#include "dh1/psyq.h"
#include "dh1/state.h"
#include "dh1/vec.h"
#include "dh1/world.h"
#include "dh1/actor/enemy.h"
#include "dh1/effect/effect.h"
#include "dh1/engine/sound.h"
#include "dh1/engine/task.h"
#include "dh1/gfx/draw.h"
#include "dh1/gfx/model.h"
#include "dh1/level/collision.h"
#include "dh1/level/floor_intro.h"
#include "dh1/level/level_load.h"
#include "dh1/main.h"
#include "dh1/object/breakable.h"
#include "dh1/object/level_object.h"
#include "dh1/object/scenery.h"
#include "dh1/ui/high_score.h"
#include "dh1/ui/radar.h"
#include "dh1/ui/text.h"

extern s32 D_801D7030[];
void func_80032A68(Unk800584A4 *obj);
void func_80032FD8(void);
void func_80033820(void);

INCLUDE_DATA("asm/dh1/nonmatchings/object/scenery", D_80080594);

INCLUDE_DATA("asm/dh1/nonmatchings/object/scenery", D_80080598);

INCLUDE_DATA("asm/dh1/nonmatchings/object/scenery", D_80080614);

INCLUDE_DATA("asm/dh1/nonmatchings/object/scenery", D_80080618);

INCLUDE_DATA("asm/dh1/nonmatchings/object/scenery", D_8008065C);

INCLUDE_DATA("asm/dh1/nonmatchings/object/scenery", D_80080660);
void removeCurrentTask(void);
/* This file reads the texture base as a struct field; the other files declare
 * it as a plain pointer. Each form is needed to match (docs/tu-map.md). */
extern TexBase D_800A3154;

INCLUDE_SDATA("asm/dh1/nonmatchings/object/scenery", D_800A2A88);

void func_80031ED0(SVECTOR *pos, SVECTOR *rot, s16 color) {
    LINE_F2 *line = gNextPrim;
    u32 *ot;
    s16 i;
    s16 c;
    u8 unused[0x48];

    PushMatrix();
    rot->vy = -rot->vy + 0x800;
    LoadAverageShort12(pos, &gCameraPos, 0x1000, -0x1000, &D_800A349C);
    ApplyMatrix(&D_801C0B64, &D_800A349C, &D_801C1EC4);
    RotMatrix(rot, &D_801FB868);
    MulMatrix2(&D_801C0B64, &D_801FB868);
    SetRotMatrix(&D_801FB868);
    func_80070C9C(&D_801FB868, &D_801C1EC4);
    SetTransMatrix(&D_801FB868);
    rot->vy -= 0x800;
    rot->vy = -rot->vy;
    for (i = 0; i < 26; i += 2) {
        D_800A326C = RotTransPers((SVECTOR *)D_800A351C + i, (s32 *)&line->x0, &D_800A2EFC, &D_800A3394) >> 1;
        D_800A326C = ((RotTransPers((SVECTOR *)D_800A351C + (i + 1), (s32 *)&line->x1, &D_800A2EFC, &D_800A3394) >> 1) + D_800A326C) >> 1;
        if (D_800A326C > D_800A2A22) {
            c = (0x100 - (D_800A326C - D_800A2A22)) >> 1;
            if (c > 0x7F) {
                c = 0x7F;
            }
        } else {
            c = 0x7F;
        }
        if (c > 0) {
            c <<= 1;
            SetLineF2(line);
            switch (color) {
            case 0:
                line->r0 = c;
                line->g0 = c;
                line->b0 = c;
                break;
            case 4:
                line->r0 = 0;
                line->g0 = 0;
                line->b0 = c;
                break;
            case 20:
                line->r0 = c;
                line->g0 = c;
                line->b0 = 0;
                break;
            default:
                line->r0 = c;
                line->g0 = 0;
                line->b0 = 0;
                break;
            }
            ot = gCurOt + D_800A326C;
            if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                AddPrim(ot, line++);
            }
        }
    }
    gNextPrim = line;
    PopMatrix();
}

typedef struct {
    SVECTOR *v[4];
    u16 unk10;
    u16 unk12;
} Unk8003219C_Face;

typedef struct {
    u8 pad0[0xC];
    s32 nfaces;
    s32 nverts;
    Unk8003219C_Face faces[1];
} Unk8003219C_Src;

typedef struct {
    SVECTOR *verts;
    s16 nverts;
    s16 nfaces;
    Unk8003219C_Face faces[1];
} Unk8003219C_Dst;

void *func_8003219C(void *src, void *dst) {
    Unk8003219C_Src *m = src;
    Unk8003219C_Dst *out = dst;
    Unk8003219C_Face *f;
    Unk8003219C_Face *sf;
    s32 n;
    s32 nv;
    SVECTOR *v;
    SVECTOR *sv;
    s32 idx;

    dst = (u8 *)dst + 8;
    n = m->nfaces;
    nv = m->nverts;
    v = (SVECTOR *)((Unk8003219C_Face *)dst + n);
    f = dst;
    sf = m->faces;
    out->verts = v;
    out->nverts = nv;
    out->nfaces = n;
    while (n--) {
        *f = *sf;
        idx = (s32)f->v[0];
        f->v[0] = &v[idx];
        idx = (s32)f->v[1];
        f->v[1] = &v[idx];
        idx = (s32)f->v[2];
        f->v[2] = &v[idx];
        idx = (s32)f->v[3];
        if (idx != -1) {
            f->v[3] = &v[idx];
        }
        f->unk12 |= 0x300;
        f->unk10 *= 44;
        D_801D72F0[f->unk12 & 0x1F]++;
        f++;
        sf++;
    }
    sv = (SVECTOR *)sf;
    while (nv--) {
        *v = *sv;
        v->pad = angleXZ((Vec3s *)v, &D_800A2A10);
        v++;
        sv++;
    }
    return v;
}

s32 func_80032344(Unk80032344 *obj, s16 mode) {
    Unk80032344_Face *f = (Unk80032344_Face *)(obj->data + 8);
    s16 xy[2];

    PushMatrix();
    LoadAverageShort12(&obj->pos, &gCameraPos, 0x1000, -0x1000, &D_800A349C);
    ApplyMatrix(&D_801C0B64, &D_800A349C, &D_801C1EC4);
    RotMatrix(&obj->rot, &D_801FB868);
    ScaleMatrix(&D_801FB868, &obj->scale);
    MulMatrix2(&D_801C0B64, &D_801FB868);
    SetRotMatrix(&D_801FB868);
    func_80070C9C(&D_801FB868, &D_801C1EC4);
    SetTransMatrix(&D_801FB868);
    if (mode != 2 || D_800A3224 == 0) {
        D_800A326C = RotTransPers((SVECTOR *)&D_800A2A10, (s32 *)xy, &D_800A2EFC, &D_800A3394) >> 1;
        if ((u32)(D_800A326C - 0x20) >= 0x960 || (u16)(xy[0] + 0x8C) >= 0x259 || (u16)(xy[1] + 0x50) >= 0x245) {
            PopMatrix();
            return 0;
        }
    }
    switch (mode) {
    case 0:
        do {
            D_8008001C[f->flags & 0x1F](f);
        } while (!((f++)->flags & 0x80));
        break;
    case 1:
        do {
            D_8007FF9C[f->flags & 0x1F](f);
        } while (!((f++)->flags & 0x80));
        break;
    case 2:
        do {
            func_80022D60(f);
        } while (!((f++)->flags & 0x80));
        break;
    }
    D_800A3224 = 0;
    PopMatrix();
    return -1;
}

typedef struct {
    u8 pad0[8];
    u8 unk8;
    u8 pad9;
    s16 unkA;
} Unk800325DC_Self;

typedef struct {
    s16 unk0;
    s16 pad2;
    s32 unk4;
    s16 unk8;
    u8 padA[0x2A];
    s16 unk34;
} Unk800308F8;

void func_800325DC(void *arg0, void *arg1, Unk800325DC_Self *self) {
    Unk800584A4 *obj = &D_800A3564[self->unkA];
    Unk800308F8 *part = (Unk800308F8 *)&obj->unk2C;
    Unk800308F8 *first = part;
    s16 limit;
    s16 hit;

    switch (obj->unk62) {
    case 0:
        limit = 1;
        break;
    case 1:
        limit = 15;
        break;
    default:
        limit = 10000;
        break;
    }
    if (obj->unk2A != 0) {
        hit = 0;
        if (obj->unkA6 < 0) {
            obj->unkA6 = 0;
        } else if (obj->unkA6 >= limit) {
            func_80032A68(obj);
            hit = -1;
        }
        if (hit == 0) {
            func_80042538((Obj *)&obj->unk7C);
        }
        if (self->unk8 == 0) {
            func_80030154(part);
        } else {
            func_8003072C((Unk8002DB90_Face *)part);
        }
    }
    obj++;
    if (first->unk34 == -1 && obj->unk2A != 0) {
        hit = 0;
        if (obj->unkA6 < 0) {
            obj->unkA6 = 0;
        } else if (obj->unkA6 >= limit) {
            func_80032A68(obj);
            hit = -1;
        }
        part = (Unk800308F8 *)&obj->unk2C;
        if (hit == 0) {
            func_80042538((Obj *)&obj->unk7C);
        }
        if (self->unk8 == 0) {
            func_80030154(part);
        } else {
            func_8003072C((Unk8002DB90_Face *)part);
        }
    }
}

void func_80032770(void *arg0, void *arg1, Unk800325DC_Self *self) {
    Unk800584A4 *obj = &D_800A3564[self->unkA];
    Unk800308F8 *part = (Unk800308F8 *)&obj->unk2C;
    Unk800308F8 *first = part;
    s16 limit;
    s16 hit;

    if (obj->unk2A == 0) {
        return;
    }
    switch (obj->unk62) {
    case 0:
        limit = 1;
        break;
    case 1:
        limit = 15;
        break;
    default:
        limit = 10000;
        break;
    }
    hit = 0;
    if (obj->unkA6 < 0) {
        obj->unkA6 = 0;
    } else if (obj->unkA6 >= limit) {
        func_80033918(obj, &D_800A7A28[obj->unkB2]);
        hit = -1;
    }
    if (hit == 0) {
        func_80042538((Obj *)&obj->unk7C);
    }
    if (self->unk8 == 0) {
        func_800308F8(part);
    } else {
        func_80030EA4((Unk8002DB90_Face *)part);
    }
    if (first->unk34 == -1) {
        part = (Unk800308F8 *)&obj[1].unk2C;
        if (self->unk8 == 0) {
            func_800308F8(part);
        } else {
            func_80030EA4((Unk8002DB90_Face *)part);
        }
    }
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
    u8 pad24[6];
    s16 unk2A;
    s16 unk2C;
    s16 unk2E;
    s16 unk30;
    s16 unk32;
    s16 unk34;
    s16 unk36;
    s16 unk38;
    s16 unk3A;
    SVECTOR *unk3C[4];
    u8 pad4C[4];
    SVECTOR unk50[4];
    u8 pad70[0xC];
    s16 unk7C;
    s16 unk7E;
    s16 unk80;
    u8 pad82[4];
    s16 unk86;
    u8 pad88[4];
    s16 unk8C;
    s16 unk8E;
    s16 unk90;
    u8 pad92[2];
    s32 unk94;
    s32 unk98;
    s32 unk9C;
    u8 padA0[6];
    s16 unkA6;
    s16 unkA8;
    u8 padAA[6];
    s16 unkB0;
} Unk80033490;
void func_800335F0(Unk80033490 *obj, s16 speed);
void func_80042538(Obj *o);

void func_800328C0(s32 a0, s32 a1, Unk800584A4 *src) {
    Unk800584A4 *obj = &D_800A3564[src->unkA];
    s32 params[6];
    SVECTOR unused;
    s32 s;
    s32 c;

    if (obj->unk2A == 0) {
        return;
    }
    if (obj->unkA6 < 0) {
        obj->unkA6 = 0;
    }
    if (obj->unkA8 != 0 && obj->unkA6 == 0) {
        func_800335F0((Unk80033490 *)obj, 0x59);
    }
    s = (D_800854C0[obj->unkA & 0xFFF] * 16) >> 8;
    c = (D_800854C0[(obj->unkA + 0x400) & 0xFFF] * 16) >> 8;
    if (obj->unkA6 >= 16) {
        params[0] = 0x1E;
        params[1] = func_80050974((SVECTOR *)obj, 0x3FFF);
        params[2] = func_800508F0((SVECTOR *)obj) * 4;
        params[3] = 0x200;
        params[4] = 0;
        params[5] = 0;
        func_8004FB78(params);
        func_8004DE24((Unk80032344 *)obj, 0x10);
        obj->unk2A = 0;
    }
    obj->unk7C = obj->unk0 + c;
    obj->unk80 = obj->unk4 - s;
    obj->unk86 = obj->unkA;
    func_80042538((Obj *)&obj->unk7C);
    gCurOt -= 25;
    func_80032344((Unk80032344 *)obj, 1);
    gCurOt += 25;
}

typedef struct {
    SVECTOR pos;
    SVECTOR v[48];
    SVECTOR d[48];
    s16 timer;
    u8 hits[16];
    u16 frame;
} Unk80032FD8;

typedef struct {
    s16 a, b, c;
    u8 hit;
    u8 pad;
} Unk80032A68_Tri;
extern Unk80032A68_Tri D_80080594[];

void func_80032A68(Unk800584A4 *obj) {
    Unk8003BA6C_Task *task;
    Unk80032FD8 *e;
    SVECTOR v[15];
    s32 params[6];
    s16 x0, z0, x1, z1;
    s16 dy, y, step;
    s16 cx, cz;
    s16 dx, dz;
    s16 i;
    s16 k;

    if (obj->unk2A == 0) {
        return;
    }
    task = createTask(func_80032FD8, 1, 0x31C);
    if (task == NULL) {
        return;
    }
    params[0] = 0x1C;
    params[1] = func_80050974((SVECTOR *)obj, 0x3FFF);
    params[2] = func_800508F0((SVECTOR *)obj) * 4;
    params[3] = 0x400;
    params[4] = 0;
    params[5] = 0;
    func_8004FB78(params);
    func_80056ADC((SVECTOR *)obj, 0x200);
    obj->unk2A = 0;
    obj->unkA6 = 0;
    k = 0;
    e = (Unk80032FD8 *)task->data;
    i = 0;
    e->frame = 0;
    z1 = obj->unk5C;
    z0 = obj->unk54;
    x1 = obj->unk58;
    x0 = obj->unk50;
    dy = obj->unk5A - obj->unk42;
    y = dy;
    step = dy >> 2;
    cx = (x1 + x0) / 2;
    e->pos.vx = cx;
    e->pos.vy = obj->unk2;
    cz = (z1 + z0) / 2;
    e->pos.vz = cz;
    x1 -= cx;
    z1 -= cz;
    x0 -= cx;
    z0 -= cz;
    do {
        v[k].vx = x1;
        v[k].vy = y;
        v[k++].vz = z1;
        v[k].vx = 0;
        v[k].vy = y;
        v[k++].vz = 0;
        v[k].vx = x0;
        v[k].vy = y;
        v[k++].vz = z0;
        y -= step;
        i++;
    } while (i < 5);
    k = 0;
    i = 0;
    do {
        e->hits[i] = D_80080594[i].hit;
        e->v[k].vx = v[D_80080594[i].a].vx;
        e->v[k].vy = v[D_80080594[i].a].vy;
        e->v[k++].vz = v[D_80080594[i].a].vz;
        e->v[k].vx = v[D_80080594[i].b].vx;
        e->v[k].vy = v[D_80080594[i].b].vy;
        e->v[k++].vz = v[D_80080594[i].b].vz;
        e->v[k].vx = v[D_80080594[i].c].vx;
        e->v[k].vy = v[D_80080594[i].c].vy;
        e->v[k++].vz = v[D_80080594[i].c].vz;
        i++;
    } while (i < 16);
    k = 0;
    i = 0;
    do {
        e->d[k].vx = dx = randRange(20) - 10;
        e->d[k].vy = randRange(100);
        e->d[k].vz = dz = randRange(20) - 10;
        e->d[k + 1].vx = randRange(20) - 10;
        e->d[k + 1].vy = randRange(100);
        e->d[k + 1].vz = randRange(20) - 10;
        e->d[k + 2].vx = randRange(20) - 10;
        e->d[k + 2].vy = randRange(100);
        e->d[k + 2].vz = randRange(20) - 10;
        if (dx < 0) {
            if (e->d[k + 1].vx > 0) {
                e->d[k + 1].vx = -e->d[k + 1].vx;
            }
            if (e->d[k + 2].vx > 0) {
                e->d[k + 2].vx = -e->d[k + 2].vx;
            }
        } else {
            if (e->d[k + 1].vx < 0) {
                e->d[k + 1].vx = -e->d[k + 1].vx;
            }
            if (e->d[k + 2].vx < 0) {
                e->d[k + 2].vx = -e->d[k + 2].vx;
            }
        }
        if (dz < 0) {
            if (e->d[k + 1].vz > 0) {
                e->d[k + 1].vz = -e->d[k + 1].vz;
            }
            if (e->d[k + 2].vz > 0) {
                e->d[k + 2].vz = -e->d[k + 2].vz;
            }
        } else {
            if (e->d[k + 1].vz < 0) {
                e->d[k + 1].vz = -e->d[k + 1].vz;
            }
            if (e->d[k + 2].vz < 0) {
                e->d[k + 2].vz = -e->d[k + 2].vz;
            }
        }
        i++;
        k += 3;
    } while (i < 16);
    e->timer = 0x40;
}

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
    u8 u0, v0;
    u16 clut;
    s32 xy1;
    u8 u1, v1;
    u16 tpage;
    s32 xy2;
    u8 u2, v2;
    u16 pad;
} Unk80032FD8_FT3;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
    s32 xy1;
    s32 xy2;
} Unk80032FD8_F3;

typedef struct {
    u32 tag;
    u32 code[2];
} Unk80032FD8_Mode;

void func_80032FD8(void) {
    Unk80032FD8 *e = (Unk80032FD8 *)gCurTask->vals;
    Unk80032FD8_FT3 *ft;
    Unk80032FD8_F3 *f3;
    Unk80032FD8_Mode *mode;
    u32 *ot;
    s32 tpage;
    u16 clut;
    s16 i;
    s16 j;

    if (--e->timer < 0) {
        removeCurrentTask();
        return;
    }
    tpage = *(s32 *)((u8 *)D_800A3154.p + 0xB5C);
    clut = *(u16 *)((u8 *)D_800A3154.p + 0xB7A);
    PushMatrix();
    LoadAverageShort12(&e->pos, &gCameraPos, 0x1000, -0x1000, &D_800A349C);
    ApplyMatrix(&D_801C0B64, &D_800A349C, &D_801C1EC4);
    RotMatrix((SVECTOR *)&D_800A2A10, &D_801FB868);
    MulMatrix2(&D_801C0B64, &D_801FB868);
    SetRotMatrix(&D_801FB868);
    func_80070C9C(&D_801FB868, &D_801C1EC4);
    SetTransMatrix(&D_801FB868);
    ft = gNextPrim;
    D_800A326C = RotTransPers((SVECTOR *)&D_800A2A10, &ft->xy0, &D_800A2EFC, &D_800A3394) >> 1;
    gteMIMefunc(e->v, e->d, 48, 0x800);
    for (i = 0; i < 48; i++) {
        e->d[i].vy -= 0x10;
        if (e->v[i].vy < 0) {
            e->v[i].vy = 0;
            e->d[i].vy = -e->d[i].vy / 2;
            e->hits[i / 3] += 0xFF;
        }
    }
    j = 0;
    if ((u32)D_800A326C >= 0x9FF) {
        e->frame++;
    } else {
        for (i = 0; i < 48; i += 3, j++) {
            if (e->hits[j] < 0x7B) {
                ft = gNextPrim;
                RotTransPers3(&e->v[i], &e->v[i + 1], &e->v[i + 2], &ft->xy0, &ft->xy1, &ft->xy2, &D_800A2EFC, &D_800A3394);
                *(s32 *)&ft->u1 = tpage;
                ft->u0 = 0x40;
                ft->v0 = 0;
                ft->u1 = 0x5F;
                ft->v1 = 0;
                ft->u2 = 0x5F;
                ft->v2 = 0x1F;
                setlen(ft, 7);
                setcode(ft, 0x27);
                ot = gCurOt + D_800A326C;
                ft->clut = clut;
                if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                    AddPrim(ot, ft++);
                }
                gNextPrim = ft;
            } else {
                f3 = gNextPrim;
                RotTransPers3(&e->v[i], &e->v[i + 1], &e->v[i + 2], &f3->xy0, &f3->xy1, &f3->xy2, &D_800A2EFC, &D_800A3394);
                if ((e->frame >> 1) == j) {
                    f3->r0 = 0xFF;
                    f3->g0 = 0xFF;
                    f3->b0 = 0xFF;
                } else {
                    f3->r0 = 0x4D;
                    f3->g0 = 0x57;
                    f3->b0 = 0x80;
                }
                setlen(f3, 4);
                setcode(f3, 0x22);
                ot = gCurOt + D_800A326C;
                if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                    AddPrim(ot, f3++);
                }
                gNextPrim = f3;
            }
        }
        mode = gNextPrim;
        SetDrawMode(mode, 1, 1, *(u16 *)((u8 *)D_800A3154.p + 6), 0);
        ot = gCurOt + D_800A326C;
        if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
            AddPrim(ot, mode++);
        }
        gNextPrim = mode;
        e->frame++;
    }
    PopMatrix();
}

typedef struct {
    s16 x;
    s16 z;
    s16 angle;
} Unk80033490_Place;

typedef struct {
    s16 a;
    s16 b;
    s16 c;
} Unk80033490_Size;
extern Unk80033490_Place D_80080614[];
extern Unk80033490_Size D_8008065C[];

void func_80033490(Unk80033490 *obj, s16 model, s16 kind) {
    obj->unk0 = (obj->unk0 & ~0x1FF) + D_80080614[kind >> 4].x;
    obj->unk4 = (obj->unk4 & ~0x1FF) + D_80080614[kind >> 4].z;
    obj->unk8 = 0;
    obj->unkA = obj->unk3A = D_80080614[kind >> 4].angle;
    obj->unkC = 0;
    obj->unk10 = 0x1000;
    obj->unk14 = 0x1000;
    obj->unk18 = 0x1000;
    obj->unk20 = D_801D7030[model];
    kind &= 0xF;
    obj->unk30 = obj->unk38 = D_8008065C[kind].a;
    obj->unk2E = obj->unk36 = D_8008065C[kind].b;
    obj->unk2C = obj->unk34 = D_8008065C[kind].c;
    obj->unk32 = 0;
    obj->unk3C[0] = &obj->unk50[0];
    obj->unk3C[1] = &obj->unk50[1];
    obj->unk3C[2] = &obj->unk50[2];
    obj->unk3C[3] = &obj->unk50[3];
    obj->unk7C = obj->unk0;
    obj->unk7E = obj->unk2;
    obj->unk80 = obj->unk4;
    obj->unkA6 = 0;
    obj->unkA8 = 0;
    obj->unkB0 = 0;
    obj->unk94 = 0x100;
    obj->unk98 = 0x400;
    obj->unk9C = 0x60;
    obj->unk8C = 0;
    obj->unk8E = 0;
    obj->unk90 = 0;
    obj->unk86 = obj->unkA;
}

typedef struct {
    u8 pad0[0xA];
    s16 unkA;
    u8 padC[0x20];
    s16 unk2C;
    u8 pad2E[0x6E];
    s32 unk9C;
} Unk80033820_Obj;

typedef struct {
    s16 speed;
    s16 dir;
    s16 count;
    s16 timer;
    Unk80033820_Obj *obj;
} Unk80033820;

void func_800335F0(Unk80033490 *obj, s16 speed) {
    Unk80041178List *list = D_801F7D28->list;
    Unk8003BA6C_Task *task;
    Unk80033820 *data;
    Vec3s *target;
    s32 params[6];
    SVECTOR unused;
    s32 best;
    s32 dist;
    s16 i;
    s16 nearest;
    s16 dx;
    s16 dz;

    if (obj->unk2C == 1 || obj->unk2C == 5 || obj->unk2A == 0) {
        return;
    }
    params[0] = 0x1D;
    params[1] = func_80050974((SVECTOR *)obj, 0x3FFF);
    params[2] = func_800508F0((SVECTOR *)obj) * 4;
    params[3] = 0x580;
    params[4] = 0;
    params[5] = 0;
    func_8004FB78(params);
    task = createTask(func_80033820, 1, 0xC);
    if (task == NULL) {
        return;
    }
    data = (Unk80033820 *)task->data;
    data->speed = speed;
    data->dir = obj->unk2E;
    data->count = 50;
    data->obj = (Unk80033820_Obj *)obj;
    data->timer = obj->unk30;
    obj->unk2C = 1;
    best = 0x7FFFFFFF;
    nearest = 0;
    for (i = 0; i < list->count; i++) {
        dist = distanceXZ((Vec3s *)list->entries[i].obj, (Vec3s *)obj);
        if (dist < best) {
            best = dist;
            nearest = i;
        }
    }
    target = (Vec3s *)list->entries[nearest].obj;
    dx = obj->unk0 - target->x;
    dz = obj->unk4 - target->z;
    data->timer = 0x400;
    switch (obj->unkA >> 10) {
    case 0:
        if (dz > 0) {
            data->dir = 0;
        }
        if (dz < 0) {
            data->dir = 1;
        }
        break;
    case 1:
        if (dx > 0) {
            data->dir = 0;
        }
        if (dx < 0) {
            data->dir = 1;
        }
        break;
    case 2:
        if (dz > 0) {
            data->dir = 1;
        }
        if (dz < 0) {
            data->dir = 0;
        }
        break;
    case 3:
        if (dx > 0) {
            data->dir = 1;
        }
        if (dx < 0) {
            data->dir = 0;
        }
        break;
    }
}

void func_80033820(void) {
    Unk80033820 *data = (Unk80033820 *)gCurTask->vals;
    Unk80033820_Obj *obj = data->obj;
    s16 *state = &obj->unk2C;

    if (data->dir != 0) {
        obj->unkA += data->speed;
    } else {
        obj->unkA -= data->speed;
    }
    data->timer -= data->speed;
    if (data->timer < 0) {
        data->speed = 20;
        if (data->dir != 0) {
            data->dir = 0;
        } else {
            data->dir = 1;
        }
        data->count = 5;
        data->timer = 0x400;
    }
    data->speed -= 4;
    data->count--;
    if (data->count < 0) {
        removeCurrentTask();
        obj->unk9C = 32;
        *state = 5;
    }
}
