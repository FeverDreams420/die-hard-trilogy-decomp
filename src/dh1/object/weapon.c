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
void func_80051DF8(Face *f, SVECTOR *rot, VECTOR *scale);

INCLUDE_DATA("asm/dh1/nonmatchings/object/weapon", D_80080E30);

INCLUDE_DATA("asm/dh1/nonmatchings/object/weapon", D_80080E68);

INCLUDE_DATA("asm/dh1/nonmatchings/object/weapon", D_80080E78);
extern void *D_800A3154;

/* Items lying in the level, up to twenty. */
typedef struct {
    s16 count;
    s16 ready; /* zero while the player is picking one up */
    SVECTOR pos[20]; /* pad is the height of the floor */
    SVECTOR rot[20];
    u8 *model[20];
    s16 scale[20];
    s16 bounce[20];
    s16 timer[20];
    s16 state[20]; /* 1 falls, 2 lies, 3 to 5 picked up, 6 shrinks away */
    s16 type[20];
    s16 frame[20];
} DroppedItems;

void func_800509D0(void) {
    struct Task *task;
    DroppedItems *data;
    s16 i;

    task = createTask(func_80050A98, 1, 0x284);
    if (task != NULL) {
        D_801F7D5C = task;
        data = task->vals;
        data->count = 0;
        data->ready = -1;
        for (i = 0; i < 20; i++) {
            data->pos[i].vx = 0;
            data->pos[i].vy = 0;
            data->pos[i].vz = 0;
            data->rot[i].vx = 0;
            data->rot[i].vy = 0;
            data->rot[i].vz = 0;
            data->bounce[i] = 0;
            data->type[i] = 0;
            data->scale[i] = 0x1000;
            data->model[i] = 0;
            data->state[i] = 0;
            data->timer[i] = 0;
            data->frame[i] = 0;
        }
        D_800A320C = 0;
    }
}

extern void (*D_8008009C[])();

void func_80050A98(void) {
    DroppedItems *d = (DroppedItems *)gCurTask->vals;
    Actor *p;
    ModelFace *f;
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

    if (d->count == 0) {
        return;
    }
    PushMatrix();
    pitch = 0x400;
    vol = 0x3FFF;
    for (i = 0; i < 20; i++) {
        d->frame[i]++;
        draw = 0;
        switch (d->state[i]) {
        case 0:
            continue;
        case 1:
            d->pos[i].vy += d->bounce[i];
            d->bounce[i] -= 4;
            d->scale[i] += 0x48;
            if (d->pos[i].pad >= d->pos[i].vy) {
                d->pos[i].vy = d->pos[i].pad;
                d->state[i] = 2;
            }
            draw = -1;
            break;
        case 2:
            d->scale[i] = 0x1000;
            d->rot[i].vy += 0x20;
            d->pos[i].vy = d->pos[i].pad + D_801C0B44[i & 0xF];
            d->timer[i]--;
            draw = -1;
            if (d->ready == 0 || D_801F7D50.task == NULL) {
                break;
            }
            p = (Actor *)D_801F7D50.task->vals;
            if (distanceXZ(&p->pos, &d->pos[i]) < 0x180 && p->pos.vy - d->pos[i].pad < 0x200) {
                kind = d->type[i];
                big = 0;
                func_80049820(D_80080E32[kind * 2]);
                d->state[i] = 3;
                d->timer[i] = 3;
                d->scale[i] = 0x100;
                d->rot[i].vy = 0;
                d->ready = 0;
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
                    p->armour = 5;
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
                    params[3] += D_801C1EF0.voicePitch;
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
                    params[3] += D_801C1EF0.voicePitch;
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
            } else if (d->timer[i] <= 0) {
                d->state[i] = 6;
                d->timer[i] = 3;
            }
            break;
        case 3:
            if (D_801F7D50.task == NULL) {
                d->state[i] = 0;
                break;
            }
            p = (Actor *)D_801F7D50.task->vals;
            d->pos[i].vx = p->pos.vx;
            d->pos[i].vy = p->pos.vy + ((gCameraPos.vy - p->pos.vy) >> 1);
            d->pos[i].vz = p->pos.vz;
            d->scale[i] += 0x400;
            d->timer[i] += 0x100;
            d->rot[i].vy += 0x40;
            if (d->timer[i] >= 0x1000) {
                d->state[i] = 4;
                d->timer[i] = 3;
                d->ready = -1;
            }
            break;
        case 4:
            if (D_801F7D50.task == NULL) {
                d->state[i] = 0;
                break;
            }
            p = (Actor *)D_801F7D50.task->vals;
            d->pos[i].vx = p->pos.vx;
            d->pos[i].vy = p->pos.vy + ((gCameraPos.vy - p->pos.vy) >> 1);
            d->pos[i].vz = p->pos.vz;
            d->timer[i] += 0x80;
            d->rot[i].vy += 0x40;
            if (d->timer[i] >= 0x1000 || d->ready == 0) {
                d->state[i] = 5;
                d->timer[i] = 3;
            }
            break;
        case 5:
            if (D_801F7D50.task == NULL) {
                d->state[i] = 0;
                break;
            }
            p = (Actor *)D_801F7D50.task->vals;
            d->pos[i].vx = p->pos.vx;
            d->pos[i].vy = p->pos.vy + ((gCameraPos.vy - p->pos.vy) >> 1);
            d->pos[i].vz = p->pos.vz;
            d->timer[i] += 0x80;
            d->pos[i].vy += d->timer[i];
            d->rot[i].vy += 0x40;
            if (d->timer[i] >= 0x800) {
                d->state[i] = 0;
                d->count--;
                continue;
            }
            break;
        case 6:
            d->scale[i] -= 0x100;
            draw = -1;
            if (d->scale[i] <= 0) {
                d->state[i] = 0;
                d->count--;
                continue;
            }
            break;
        }
        scale.vx = scale.vy = scale.vz = d->scale[i];
        f = ((Model *)d->model[i])->faces;
        if (draw != 0 && (d->timer[i] > 100 || (d->timer[i] < 100 && (d->timer[i] & 4)))) {
            func_8002A270(&d->pos[i], 2);
        }
        LoadAverageShort12(&d->pos[i], &gCameraPos, 0x1000, -0x1000, &D_800A349C);
        ApplyMatrix(&D_801C0B64, &D_800A349C, &D_801C1EC4);
        RotMatrix(&d->rot[i], &D_801FB868);
        ScaleMatrix(&D_801FB868, &scale);
        MulMatrix2(&D_801C0B64, &D_801FB868);
        SetRotMatrix(&D_801FB868);
        func_80070C9C(&D_801FB868, &D_801C1EC4);
        SetTransMatrix(&D_801FB868);
        D_800A326C = RotTransPers(&D_800A2A10, (s32 *)xy, (s32 *)&D_800A2EFC, &D_800A3394) * 4;
        if (D_800A326C < 0x80 || (u16)(xy[0] + 0x50) >= 0x1E1 || (u16)(xy[1] + 0x50) >= 0x1E1) {
            continue;
        }
        glow = d->timer[i] & 0xF;
        if (glow >= 8) {
            glow = 15 - glow;
        }
        glow <<= 8;
        if ((u16)(d->state[i] - 3) < 3) {
            do {
                D_8008009C[f->flags & 0x1F](f);
            } while (!((f++)->flags & 0x80));
        } else if (!(d->frame[i] & 1)) {
            limit = (s32)D_800AA8EC + 0x478;
            limit += gFrameIndex * sizeof(FrameLimit);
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

void func_800514D8(SVECTOR *pos, SVECTOR *rot, s16 type) {
    DroppedItems *list = (DroppedItems *)((struct Task *)D_801F7D5C)->vals;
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
        if (list->state[i] == 0) {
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
    list->scale[i] = 0x80;
    list->bounce[i] = 100;
    list->state[i] = 1;
    list->timer[i] = 300;
    list->frame[i] = serial;
}

INCLUDE_SDATA("asm/dh1/nonmatchings/object/weapon", D_800A2AF8);

INCLUDE_SDATA("asm/dh1/nonmatchings/object/weapon", D_800A2AFC);

INCLUDE_SDATA("asm/dh1/nonmatchings/object/weapon", D_800A2B04);

typedef struct {
    s16 state; /* 1 shrinks, 2 grows with the new model */
    s16 size;
    s16 shown;
    s16 wanted;
    SVECTOR rot;
    VECTOR scale;
    u8 *model;
} HudModel;

/* The turning models on the HUD: weapon and grenade. */
typedef struct {
    HudModel part[2];
} HudModels;

void func_80051778(s16 id, s16 flag) {
    HudModels *c = (HudModels *)((struct Task *)D_801F7D60)->vals;
    Actor *obj;
    s16 *p;

    if (D_801F7D50.task == NULL) {
        return;
    }
    obj = (Actor *)D_801F7D50.task->vals;
    p = obj->plan.args;
    if (flag) {
        if (c->part[0].wanted != id) {
            if (obj->state == 12) {
                setAnim(&obj->anim, D_8007C550[id], -1, 0x52, 3);
            } else if (obj->state == 1) {
                setAnim(&obj->anim, D_8007C590[id], -1, -0x15E, 3);
            } else if (obj->state == 2) {
                setAnim(&obj->anim, D_8007C590[id], -1, 0x15E, 3);
            } else if (obj->state != 5 && obj->state != 6) {
                setAnim(&obj->anim, D_8007C570[id], -1, 0x52, 3);
            }
            c->part[0].wanted = id;
            c->part[0].state = 1;
            if (c->part[0].wanted == 3 || c->part[0].wanted == 4 || c->part[0].wanted == 6) {
                p[5] = -1;
            }
            obj->ammo = 30;
        } else {
            if (c->part[0].wanted == 3 || c->part[0].wanted == 4 || c->part[0].wanted == 6) {
                obj->plan.player.canReload = -1;
            }
            obj->ammo += 30;
        }
    } else if (c->part[1].wanted != id) {
        c->part[1].wanted = id;
        c->part[1].state = 1;
    }
}

void func_80051960(void) {
    struct Task *task;
    HudModels *data;

    task = createTask(func_80051AC0, 1, 0x48);
    if (task != NULL) {
        D_801F7D60 = task;
        data = *(HudModels **)&task->vals;
        data->part[0].state = 0;
        data->part[0].size = D_80080E78[D_801D2068.status.weapon];
        data->part[0].shown = D_801D2068.status.weapon;
        data->part[0].wanted = D_801D2068.status.weapon;
        data->part[0].scale.vx = D_80080E78[D_801D2068.status.weapon];
        data->part[0].scale.vy = D_80080E78[D_801D2068.status.weapon];
        data->part[0].scale.vz = D_80080E78[D_801D2068.status.weapon];
        data->part[0].rot.vx = 0x800;
        data->part[0].rot.vy = 0;
        data->part[0].rot.vz = 0;
        data->part[0].model = D_801D70F0[D_80080E68[D_801D2068.status.weapon]];
        data->part[1].state = 0;
        data->part[1].size = 0x2000;
        data->part[1].shown = 0;
        data->part[1].wanted = 0;
        data->part[1].scale.vx = 0x2000;
        data->part[1].scale.vy = 0x2000;
        data->part[1].scale.vz = 0x2000;
        data->part[1].rot.vx = 0x800;
        data->part[1].rot.vy = 0;
        data->part[1].rot.vz = -0x200;
        data->part[1].model = D_801D70F0[30];
    }
}

typedef struct {
    s16 v[3];
} HudOffset;
extern CVECTOR D_800A2AF8;
extern HudOffset D_800A2AFC;
extern HudOffset D_800A2B04;

void func_80051AC0(void) {
    HudModels *d = (HudModels *)gCurTask->vals;
    CVECTOR c = D_800A2AF8;
    HudOffset start = D_800A2AFC;
    HudOffset end = D_800A2B04;
    Actor *o;
    s16 h;

    if (D_801F7D50.task == NULL) {
        return;
    }
    o = (Actor *)D_801F7D50.task->vals;
    switch (d->part[0].state) {
    case 1:
        d->part[0].size -= 0x400;
        if (d->part[0].size < 0x400) {
            d->part[0].size = 0x200;
            d->part[0].state++;
            d->part[0].model = D_801D70F0[D_80080E68[d->part[0].wanted]];
            d->part[0].shown = d->part[0].wanted;
        }
        break;
    case 2:
        d->part[0].size += 0x400;
        if (D_80080E78[d->part[0].wanted] < d->part[0].size) {
            d->part[0].size = D_80080E78[d->part[0].wanted];
            d->part[0].state = 0;
        }
        break;
    }
    d->part[0].scale.vx = d->part[0].scale.vy = d->part[0].scale.vz = d->part[0].size;
    switch (d->part[1].state) {
    case 1:
        d->part[1].size -= 0x400;
        if (d->part[1].size < 0x400) {
            d->part[1].size = 0x200;
            d->part[1].state++;
            d->part[1].model = D_801D70F0[start.v[d->part[1].wanted]];
            d->part[1].shown = d->part[1].wanted;
        }
        break;
    case 2:
        d->part[1].size += 0x400;
        if (end.v[d->part[1].wanted] < d->part[1].size) {
            d->part[1].size = end.v[d->part[1].wanted];
            d->part[1].state = 0;
        }
        break;
    }
    d->part[1].scale.vx = d->part[1].scale.vy = d->part[1].scale.vz = d->part[1].size;
    func_800547B0(0x5E, 0x20, o->grenades[o->grenadeType], 0x300, 0x140, (int)&c, (int)&c);
    func_800547B0(0xE6, 0x20, o->ammo, 0x300, 0x140, (int)&c, (int)&c);
    PushMatrix();
    func_80070FBC(0xE6, 0x22);
    func_80051DF8((Face *)(d->part[0].model + 8), &d->part[0].rot, &d->part[0].scale);
    func_80070FBC(0x5E, 0x22);
    func_80051DF8((Face *)(d->part[1].model + 8), &d->part[1].rot, &d->part[1].scale);
    PopMatrix();
    h = D_800A33C4;
    func_80070FBC(0xA0, h >> 1);
    d->part[0].rot.vy += 0x20;
    d->part[1].rot.vy -= 0x20;
}

void func_80051DF8(Face *f, SVECTOR *rot, VECTOR *scale) {
    VECTOR pos;
    PackedFT4 *p;
    PackedFT3Tp *ft;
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
Actor *obj;
s16 n;

{
    s16 i;

    obj->health += n;
    if (obj->health >= 12) {
        D_801D2068.healthLost[0] = 0;
        D_801D2068.healthLost[1] = 0;
        D_801D2068.healthLost[2] = 0;
        D_801D2068.healthLost[3] = 0;
        obj->health = 12;
        return;
    }
    if (n != 0) {
        i = 3;
        do {
            if (D_801D2068.healthLost[i] != 0) {
                D_801D2068.healthLost[i]--;
                n--;
            } else if (--i < 0) {
                break;
            }
        } while (n != 0);
    }
}
