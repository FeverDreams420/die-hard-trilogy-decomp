#include "common.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "task.h"
#include "dh1/object.h"
#include "dh1/prim.h"
#include "dh1/psyq.h"
#include "dh1/vec.h"
#include "dh1/world.h"
#include "dh1/actor/enemy.h"
#include "dh1/effect/effect.h"
#include "dh1/engine/sound.h"
#include "dh1/engine/task.h"
#include "dh1/gfx/draw.h"
#include "dh1/gfx/model.h"
#include "dh1/level/floor_intro.h"
#include "dh1/level/level_load.h"
#include "dh1/main.h"
#include "dh1/object/level_object.h"
#include "dh1/object/scenery.h"
#include "dh1/object/weapon.h"
#include "dh1/player/player_state.h"
#include "dh1/ui/hud.h"
#include "dh1/ui/radar.h"
#include "dh1/ui/text.h"

extern struct {
    s16 model;
    s16 pad;
} D_80080E30[];
extern s16 D_80080E32[];
extern s16 D_80080E68[];
extern s16 D_80080E78[];
extern s16 D_800A320C;
extern void *D_801F7D5C;
extern void *D_801F7D60;
extern u16 D_801F9EE6;
void func_80050A98(void);
void func_80051AC0(void);
void func_80051DF8(Unk80022D60_Face *f, SVECTOR *rot, VECTOR *scale);

INCLUDE_DATA("asm/dh1/nonmatchings/object/weapon", D_80080E30);

INCLUDE_DATA("asm/dh1/nonmatchings/object/weapon", D_80080E68);

INCLUDE_DATA("asm/dh1/nonmatchings/object/weapon", D_80080E78);
extern void *D_800A3154;
extern void func_80049820(u32);

typedef struct {
    s16 unk0;
    s16 unk2;
    SVECTOR unk4[20];
    SVECTOR unkA4[20];
    s32 unk144[20];
    s16 unk194[20];
    s16 unk1BC[20];
    s16 unk1E4[20];
    s16 unk20C[20];
    s16 unk234[20];
    s16 unk25C[20];
} Unk800509D0_Data;

void func_800509D0(void) {
    void *task;
    Unk800509D0_Data *data;
    s16 i;

    task = createTask(func_80050A98, 1, 0x284);
    if (task != NULL) {
        D_801F7D5C = task;
        data = *(Unk800509D0_Data **)((u8 *)task + 0x1C);
        data->unk0 = 0;
        data->unk2 = -1;
        for (i = 0; i < 20; i++) {
            data->unk4[i].vx = 0;
            data->unk4[i].vy = 0;
            data->unk4[i].vz = 0;
            data->unkA4[i].vx = 0;
            data->unkA4[i].vy = 0;
            data->unkA4[i].vz = 0;
            data->unk1BC[i] = 0;
            data->unk234[i] = 0;
            data->unk194[i] = 0x1000;
            data->unk144[i] = 0;
            data->unk20C[i] = 0;
            data->unk1E4[i] = 0;
            data->unk25C[i] = 0;
        }
        D_800A320C = 0;
    }
}

extern void (*D_8008009C[])();

void func_80050A98(void) {
    Unk800509D0_Data *d = (Unk800509D0_Data *)gCurTask->vals;
    PlayerObj *p;
    Unk80032344_Face *f;
    VECTOR scale;
    s16 xy[2];
    s32 params[6];
    s32 limit;
    s32 snd;
    s16 pitch;
    s16 vol;
    s16 draw;
    s16 big;
    s16 glow;
    s16 kind;
    s16 i;

    if (d->unk0 == 0) {
        return;
    }
    PushMatrix();
    pitch = 0x400;
    vol = 0x3FFF;
    for (i = 0; i < 20; i++) {
        d->unk25C[i]++;
        draw = 0;
        switch (d->unk20C[i]) {
        case 0:
            continue;
        case 1:
            d->unk4[i].vy += d->unk1BC[i];
            d->unk1BC[i] -= 4;
            d->unk194[i] += 0x48;
            if (d->unk4[i].pad >= d->unk4[i].vy) {
                d->unk4[i].vy = d->unk4[i].pad;
                d->unk20C[i] = 2;
            }
            draw = -1;
            break;
        case 2:
            d->unk194[i] = 0x1000;
            d->unkA4[i].vy += 0x20;
            d->unk4[i].vy = d->unk4[i].pad + D_801C0B44[i & 0xF];
            d->unk1E4[i]--;
            draw = -1;
            if (d->unk2 == 0 || D_801F7D50.unk0 == NULL) {
                break;
            }
            p = (PlayerObj *)D_801F7D50.unk0->vals;
            if (distanceXZ((Vec3s *)p, (Vec3s *)&d->unk4[i]) < 0x180 && p->y - d->unk4[i].pad < 0x200) {
                kind = d->unk234[i];
                big = 0;
                func_80049820(D_80080E32[kind * 2]);
                d->unk20C[i] = 3;
                d->unk1E4[i] = 3;
                d->unk194[i] = 0x100;
                d->unkA4[i].vy = 0;
                d->unk2 = 0;
                switch (kind) {
                case 0:
                    p->weapon = 3;
                    func_80051778(3, -1);
                    snd = 0xD;
                    break;
                case 1:
                    p->weapon = 4;
                    func_80051778(4, -1);
                    snd = 0xE;
                    break;
                case 2:
                    if (p->grenades[0] < 50) {
                        p->grenades[0]++;
                    }
                    snd = 0x32;
                    big = -1;
                    break;
                case 3:
                    func_8005217C(p, 3);
                    snd = 0x25;
                    big = -1;
                    break;
                case 4:
                    func_8005217C(p, 12);
                    snd = 0x25;
                    big = -1;
                    break;
                case 5:
                    p->unk100 = 5;
                    snd = 0x1F;
                    vol = 0x2000;
                    break;
                case 6:
                    if (p->grenades[1] < 50) {
                        p->grenades[1]++;
                    }
                    snd = 0x32;
                    big = -1;
                    break;
                case 7:
                    if (p->grenades[2] < 50) {
                        p->grenades[2]++;
                    }
                    snd = 0x32;
                    big = -1;
                    break;
                case 8:
                    func_8005217C(p, 1);
                    snd = 0x34;
                    pitch = -1;
                    if (D_801F9EE6 == 0x400) {
                        big = -1;
                    }
                    break;
                case 9:
                case 10:
                    func_8005217C(p, 1);
                    snd = 0x20;
                    break;
                case 11:
                    p->weapon = 2;
                    func_80051778(2, -1);
                    snd = 0xC;
                    break;
                case 12:
                    p->weapon = 6;
                    func_80051778(6, -1);
                    params[0] = 0x26;
                    params[1] = 0x3FFF;
                    params[2] = 0;
                    params[3] = 0x400;
                    params[4] = 0;
                    params[5] = 1;
                    params[3] += D_801C1EF0.unk6;
                    func_8004FB78(params);
                    snd = 0xF;
                    break;
                case 13:
                    p->weapon = 5;
                    func_80051778(5, -1);
                    snd = 0xC;
                    break;
                default:
                    snd = 0x1F;
                    break;
                }
                if (big != 0) {
                    params[0] = snd;
                    params[1] = 0x3FFF;
                    params[2] = 0;
                    params[3] = 0x400;
                    params[4] = 0;
                    params[5] = 1;
                    params[3] += D_801C1EF0.unk6;
                    func_8004FB78(params);
                } else {
                    params[1] = vol;
                    params[0] = snd;
                    params[2] = 0;
                    params[4] = 0;
                    params[5] = 0;
                    params[3] = pitch;
                    func_8004FB78(params);
                }
            } else if (d->unk1E4[i] <= 0) {
                d->unk20C[i] = 6;
                d->unk1E4[i] = 3;
            }
            break;
        case 3:
            if (D_801F7D50.unk0 == NULL) {
                d->unk20C[i] = 0;
                break;
            }
            p = (PlayerObj *)D_801F7D50.unk0->vals;
            d->unk4[i].vx = p->x;
            d->unk4[i].vy = p->y + ((gCameraPos.vy - p->y) >> 1);
            d->unk4[i].vz = p->z;
            d->unk194[i] += 0x400;
            d->unk1E4[i] += 0x100;
            d->unkA4[i].vy += 0x40;
            if (d->unk1E4[i] >= 0x1000) {
                d->unk20C[i] = 4;
                d->unk1E4[i] = 3;
                d->unk2 = -1;
            }
            break;
        case 4:
            if (D_801F7D50.unk0 == NULL) {
                d->unk20C[i] = 0;
                break;
            }
            p = (PlayerObj *)D_801F7D50.unk0->vals;
            d->unk4[i].vx = p->x;
            d->unk4[i].vy = p->y + ((gCameraPos.vy - p->y) >> 1);
            d->unk4[i].vz = p->z;
            d->unk1E4[i] += 0x80;
            d->unkA4[i].vy += 0x40;
            if (d->unk1E4[i] >= 0x1000 || d->unk2 == 0) {
                d->unk20C[i] = 5;
                d->unk1E4[i] = 3;
            }
            break;
        case 5:
            if (D_801F7D50.unk0 == NULL) {
                d->unk20C[i] = 0;
                break;
            }
            p = (PlayerObj *)D_801F7D50.unk0->vals;
            d->unk4[i].vx = p->x;
            d->unk4[i].vy = p->y + ((gCameraPos.vy - p->y) >> 1);
            d->unk4[i].vz = p->z;
            d->unk1E4[i] += 0x80;
            d->unk4[i].vy += d->unk1E4[i];
            d->unkA4[i].vy += 0x40;
            if (d->unk1E4[i] >= 0x800) {
                d->unk20C[i] = 0;
                d->unk0--;
                continue;
            }
            break;
        case 6:
            d->unk194[i] -= 0x100;
            draw = -1;
            if (d->unk194[i] <= 0) {
                d->unk20C[i] = 0;
                d->unk0--;
                continue;
            }
            break;
        }
        scale.vx = scale.vy = scale.vz = d->unk194[i];
        f = (Unk80032344_Face *)(d->unk144[i] + 8);
        if (draw != 0 && (d->unk1E4[i] > 100 || (d->unk1E4[i] < 100 && (d->unk1E4[i] & 4)))) {
            func_8002A270((Vec3s *)&d->unk4[i], 2);
        }
        LoadAverageShort12(&d->unk4[i], &gCameraPos, 0x1000, -0x1000, &D_800A349C);
        ApplyMatrix(&D_801C0B64, &D_800A349C, &D_801C1EC4);
        RotMatrix(&d->unkA4[i], &D_801FB868);
        ScaleMatrix(&D_801FB868, &scale);
        MulMatrix2(&D_801C0B64, &D_801FB868);
        SetRotMatrix(&D_801FB868);
        func_80070C9C(&D_801FB868, &D_801C1EC4);
        SetTransMatrix(&D_801FB868);
        D_800A326C = RotTransPers(&D_800A2A10, (s32 *)xy, (s32 *)&D_800A2EFC, &D_800A3394) * 4;
        if (D_800A326C < 0x80 || (u16)(xy[0] + 0x50) >= 0x1E1 || (u16)(xy[1] + 0x50) >= 0x1E1) {
            continue;
        }
        glow = d->unk1E4[i] & 0xF;
        if (glow >= 8) {
            glow = 15 - glow;
        }
        glow <<= 8;
        if ((u16)(d->unk20C[i] - 3) < 3) {
            do {
                D_8008009C[f->flags & 0x1F](f);
            } while (!((f++)->flags & 0x80));
        } else if (!(d->unk25C[i] & 1)) {
            limit = (s32)D_800AA8EC + 0x478;
            limit += gFrameIndex * sizeof(Unk800AA8EC);
            do {
                if ((s32)D_800A30A4 >= limit) {
                    break;
                }
                f->flags = glow | (u8)f->flags;
                D_8007FF9C[f->flags & 0x1F](f);
                f->flags = (u8)f->flags | 0x300;
            } while (!((f++)->flags & 0x80));
        }
    }
    PopMatrix();
}

typedef struct {
    s16 count;
    s16 pad2;
    SVECTOR pos[20];
    SVECTOR rot[20];
    s32 model[20];
    s16 unk194[20];
    s16 unk1BC[20];
    s16 unk1E4[20];
    s16 active[20];
    s16 type[20];
    s16 serial[20];
} Unk800514D8;

void func_800514D8(SVECTOR *pos, SVECTOR *rot, s16 type) {
    Unk800514D8 *list = (Unk800514D8 *)((struct Task *)D_801F7D5C)->vals;
    s16 t1[5] = { 0, 1, 0xB, 0xD, 0xC };
    s16 t2[3] = { 2, 6, 7 };
    s16 t3[3] = { 8, 9, 0xA };
    s16 t4[2] = { 3, 4 };
    s16 v, i, serial;

    if (list->count == 20) {
        return;
    }
    switch (type) {
    case 0:
        return;
    case 1:
        v = t1[(s16)randRange(5)];
        break;
    case 2:
        v = t2[(s16)randRange(3)];
        break;
    case 3:
        v = t3[(s16)randRange(3)];
        break;
    case 4:
        v = t4[(s16)randRange(2)];
        break;
    default:
        v = type - 5;
        break;
    }
    for (i = 0; i < 20; i++) {
        if (list->active[i] == 0) {
            break;
        }
    }
    list->count++;
    list->pos[i].vx = pos->vx;
    list->pos[i].vy = pos->vy + 0x100;
    list->pos[i].vz = pos->vz;
    serial = D_800A320C;
    list->pos[i].pad = pos->vy + 0x100;
    list->rot[i].vx = rot->vx;
    list->rot[i].vy = rot->vy;
    list->rot[i].vz = rot->vz;
    D_800A320C = serial + 1;
    list->model[i] = D_801D70F0[D_80080E30[v].model];
    list->type[i] = v;
    list->unk194[i] = 0x80;
    list->unk1BC[i] = 100;
    list->active[i] = 1;
    list->unk1E4[i] = 300;
    list->serial[i] = serial;
}

INCLUDE_SDATA("asm/dh1/nonmatchings/object/weapon", D_800A2AF8);

INCLUDE_SDATA("asm/dh1/nonmatchings/object/weapon", D_800A2AFC);

INCLUDE_SDATA("asm/dh1/nonmatchings/object/weapon", D_800A2B04);

typedef struct {
    s16 unk0;
    s16 pad2[2];
    s16 unk6;
    s16 pad8[14];
    s16 unk24;
    s16 pad26[2];
    s16 unk2A;
} Unk80051778_Ctl;

typedef struct {
    u8 pad0[0x2C];
    s16 unk2C;
    u8 pad2E[0x64 - 0x2E];
    Anim anim;
} Unk80051778_Obj;

void func_80051778(s16 id, s16 flag) {
    Unk80051778_Ctl *c = (Unk80051778_Ctl *)((struct Task *)D_801F7D60)->vals;
    Unk80051778_Obj *obj;
    s16 *p;

    if (D_801F7D50.unk0 == NULL) {
        return;
    }
    obj = (Unk80051778_Obj *)D_801F7D50.unk0->vals;
    p = (s16 *)((u8 *)obj + 0x114);
    if (flag) {
        if (c->unk6 != id) {
            if (obj->unk2C == 12) {
                setAnim(&obj->anim, D_8007C550[id], -1, 0x52, 3);
            } else if (obj->unk2C == 1) {
                setAnim(&obj->anim, D_8007C590[id], -1, -0x15E, 3);
            } else if (obj->unk2C == 2) {
                setAnim(&obj->anim, D_8007C590[id], -1, 0x15E, 3);
            } else if (obj->unk2C != 5 && obj->unk2C != 6) {
                setAnim(&obj->anim, D_8007C570[id], -1, 0x52, 3);
            }
            c->unk6 = id;
            c->unk0 = 1;
            if (c->unk6 == 3 || c->unk6 == 4 || c->unk6 == 6) {
                p[5] = -1;
            }
            *(s16 *)((u8 *)obj + 0xF6) = 30;
        } else {
            if (c->unk6 == 3 || c->unk6 == 4 || c->unk6 == 6) {
                *(s16 *)((u8 *)obj + 0x11E) = -1;
            }
            *(s16 *)((u8 *)obj + 0xF6) += 30;
        }
    } else if (c->unk2A != id) {
        c->unk2A = id;
        c->unk24 = 1;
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
    s16 padE;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 pad1C;
    s32 unk20;
    s16 unk24;
    s16 unk26;
    s16 unk28;
    s16 unk2A;
    s16 unk2C;
    s16 unk2E;
    s16 unk30;
    s16 pad32;
    s32 unk34;
    s32 unk38;
    s32 unk3C;
    s32 pad40;
    s32 unk44;
} Unk80051960;

void func_80051960(void) {
    void *task;
    Unk80051960 *data;

    task = createTask(func_80051AC0, 1, 0x48);
    if (task != NULL) {
        D_801F7D60 = task;
        data = *(Unk80051960 **)((u8 *)task + 0x1C);
        data->unk0 = 0;
        data->unk2 = D_80080E78[D_801D2068.unk2E.unk8];
        data->unk4 = D_801D2068.unk2E.unk8;
        data->unk6 = D_801D2068.unk2E.unk8;
        data->unk10 = D_80080E78[D_801D2068.unk2E.unk8];
        data->unk14 = D_80080E78[D_801D2068.unk2E.unk8];
        data->unk18 = D_80080E78[D_801D2068.unk2E.unk8];
        data->unk8 = 0x800;
        data->unkA = 0;
        data->unkC = 0;
        data->unk20 = D_801D70F0[D_80080E68[D_801D2068.unk2E.unk8]];
        data->unk24 = 0;
        data->unk26 = 0x2000;
        data->unk28 = 0;
        data->unk2A = 0;
        data->unk34 = 0x2000;
        data->unk38 = 0x2000;
        data->unk3C = 0x2000;
        data->unk2C = 0x800;
        data->unk2E = 0;
        data->unk30 = -0x200;
        data->unk44 = D_801D70F0[30];
    }
}

typedef struct {
    s16 state;
    s16 val;
    s16 cur;
    s16 idx;
    SVECTOR rot;
    VECTOR scale;
    u8 *model;
} Unk80051AC0_Part;

typedef struct {
    Unk80051AC0_Part part[2];
} Unk80051AC0;

typedef struct {
    u8 r, g, b, a;
} Unk80051AC0_Color;

typedef struct {
    s16 v[3];
} Unk80051AC0_Tbl;
extern Unk80051AC0_Color D_800A2AF8;
extern Unk80051AC0_Tbl D_800A2AFC;
extern Unk80051AC0_Tbl D_800A2B04;

void func_80051AC0(void) {
    Unk80051AC0 *d = (Unk80051AC0 *)gCurTask->vals;
    Unk80051AC0_Color c = D_800A2AF8;
    Unk80051AC0_Tbl start = D_800A2AFC;
    Unk80051AC0_Tbl end = D_800A2B04;
    PlayerObj *o;
    s16 h;

    if (D_801F7D50.unk0 == NULL) {
        return;
    }
    o = (PlayerObj *)D_801F7D50.unk0->vals;
    switch (d->part[0].state) {
    case 1:
        d->part[0].val -= 0x400;
        if (d->part[0].val < 0x400) {
            d->part[0].val = 0x200;
            d->part[0].state++;
            d->part[0].model = (u8 *)D_801D70F0[D_80080E68[d->part[0].idx]];
            d->part[0].cur = d->part[0].idx;
        }
        break;
    case 2:
        d->part[0].val += 0x400;
        if (D_80080E78[d->part[0].idx] < d->part[0].val) {
            d->part[0].val = D_80080E78[d->part[0].idx];
            d->part[0].state = 0;
        }
        break;
    }
    d->part[0].scale.vx = d->part[0].scale.vy = d->part[0].scale.vz = d->part[0].val;
    switch (d->part[1].state) {
    case 1:
        d->part[1].val -= 0x400;
        if (d->part[1].val < 0x400) {
            d->part[1].val = 0x200;
            d->part[1].state++;
            d->part[1].model = (u8 *)D_801D70F0[start.v[d->part[1].idx]];
            d->part[1].cur = d->part[1].idx;
        }
        break;
    case 2:
        d->part[1].val += 0x400;
        if (end.v[d->part[1].idx] < d->part[1].val) {
            d->part[1].val = end.v[d->part[1].idx];
            d->part[1].state = 0;
        }
        break;
    }
    d->part[1].scale.vx = d->part[1].scale.vy = d->part[1].scale.vz = d->part[1].val;
    func_800547B0(0x5E, 0x20, o->grenades[o->unkFE], 0x300, 0x140, (int)&c, (int)&c);
    func_800547B0(0xE6, 0x20, o->ammo, 0x300, 0x140, (int)&c, (int)&c);
    PushMatrix();
    func_80070FBC(0xE6, 0x22);
    func_80051DF8((Unk80022D60_Face *)(d->part[0].model + 8), &d->part[0].rot, &d->part[0].scale);
    func_80070FBC(0x5E, 0x22);
    func_80051DF8((Unk80022D60_Face *)(d->part[1].model + 8), &d->part[1].rot, &d->part[1].scale);
    PopMatrix();
    h = D_800A33C4;
    func_80070FBC(0xA0, h >> 1);
    d->part[0].rot.vy += 0x20;
    d->part[1].rot.vy -= 0x20;
}

void func_80051DF8(Unk80022D60_Face *f, SVECTOR *rot, VECTOR *scale) {
    VECTOR pos;
    Unk8002CE64_Prim *p;
    Unk80022D60_FT3 *ft;
    u16 *tex;
    s16 mirror;

    pos.vx = 0;
    pos.vy = 0;
    pos.vz = 0x1000;
    RotMatrix(rot, &D_801FB868);
    ScaleMatrix(&D_801FB868, scale);
    SetRotMatrix(&D_801FB868);
    func_80070C9C(&D_801FB868, &pos);
    SetTransMatrix(&D_801FB868);
    do {
        mirror = 0;
        switch (*(u16 *)&f->type & 0x1F) {
        case 11:
        case 14:
        case 15:
            mirror = -1;
        case 0:
        case 1:
        case 4:
        case 5:
        case 8:
        case 9:
        case 10:
        case 12:
        case 13:
        case 16:
        case 17:
        case 20:
        case 21:
        case 24:
        case 25:
        case 26:
        case 27:
        case 28:
        case 29:
        case 30:
        case 31:
            p = gNextPrim;
            if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &p->xy0, &p->xy1, &p->xy3, &p->xy2,
                          &D_800A2EFC, &D_800A326C, &D_800A3394) > 0) {
                if (mirror == -1) {
                    tex = (u16 *)((u8 *)D_800A3154 + f->tex);
                    p->uv1 = tex[0];
                    p->uv0 = tex[2];
                    p->uv3 = tex[4];
                    p->uv2 = tex[6];
                    p->clut = tex[f->clut + 14];
                    p->tpage = tex[3];
                } else {
                    tex = (u16 *)((u8 *)D_800A3154 + f->tex);
                    p->uv0 = tex[0];
                    *(u32 *)&p->uv1 = *(u32 *)(tex + 2);
                    p->uv2 = tex[4];
                    p->uv3 = tex[6];
                    p->clut = tex[f->clut + 14];
                }
                setlen(p, 9);
                setcode(p, 0x2D);
                addPrim(gCurOt + 2, p);
                p++;
                gNextPrim = p;
            }
            break;
        case 2:
        case 3:
        case 6:
        case 7:
        case 18:
        case 19:
        case 22:
        case 23:
            ft = gNextPrim;
            if (RotNclip3(f->v[2], f->v[1], f->v[0], &ft->xy0, &ft->xy1, &ft->xy2,
                          &D_800A2EFC, &D_800A326C, &D_800A3394) > 0) {
                tex = (u16 *)((u8 *)D_800A3154 + f->tex);
                ft->uv0 = tex[0];
                ft->uv1 = *(u32 *)(tex + 2);
                ft->uv2 = tex[4];
                ft->clut = tex[f->clut + 14];
                setlen(ft, 7);
                setcode(ft, 0x25);
                addPrim(gCurOt + 2, ft);
                ft++;
                gNextPrim = ft;
            }
            break;
        }
    } while (!(*(u16 *)&(f++)->type & 0x80));
}

void func_8005217C(obj, n)
Unk80045164 *obj;
s16 n;

{
    s16 i;

    obj->health += n;
    if (obj->health >= 12) {
        D_801D2068.unk8[0] = 0;
        D_801D2068.unk8[1] = 0;
        D_801D2068.unk8[2] = 0;
        D_801D2068.unk8[3] = 0;
        obj->health = 12;
        return;
    }
    if (n != 0) {
        i = 3;
        do {
            if (D_801D2068.unk8[i] != 0) {
                D_801D2068.unk8[i]--;
                n--;
            } else if (--i < 0) {
                break;
            }
        } while (n != 0);
    }
}
