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
} gItemTypes[];
extern s16 gItemScores[];
extern s16 gWeaponHudModels[];
extern s16 gWeaponHudSizes[];
extern s16 gItemSerial;
extern void *gItemsTask;
extern void *gHudModelsTask;
extern u16 gSound52Pitch;
void itemsTask(void);
void hudModelsTask(void);
void drawHudModel(Face *f, SVECTOR *rot, VECTOR *scale);

INCLUDE_DATA("asm/dh1/nonmatchings/object/weapon", gItemTypes);

INCLUDE_DATA("asm/dh1/nonmatchings/object/weapon", gWeaponHudModels);

INCLUDE_DATA("asm/dh1/nonmatchings/object/weapon", gWeaponHudSizes);
extern PackedTex *gTexInfo;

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

void createItemList(void) {
    struct Task *task;
    DroppedItems *data;
    s16 i;

    task = createTask(itemsTask, 1, 0x284);
    if (task != NULL) {
        gItemsTask = task;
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
        gItemSerial = 0;
    }
}

extern void (*gSemiFaceFuncs[])();

void itemsTask(void) {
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
            d->pos[i].vy = d->pos[i].pad + gWobble[i & 0xF];
            d->timer[i]--;
            draw = -1;
            if (d->ready == 0 || gPlayerTask.task == NULL) {
                break;
            }
            p = (Actor *)gPlayerTask.task->vals;
            if (distanceXZ(&p->pos, &d->pos[i]) < 0x180 && p->pos.vy - d->pos[i].pad < 0x200) {
                kind = d->type[i];
                big = 0;
                addScore(gItemScores[kind * 2]);
                d->state[i] = 3;
                d->timer[i] = 3;
                d->scale[i] = 0x100;
                d->rot[i].vy = 0;
                d->ready = 0;
                switch (kind) {
                case 0:
                    p->weapon = 3;
                    setHudModel(3, -1);
                    snd = 0xD;
                    break;
                case 1:
                    p->weapon = 4;
                    setHudModel(4, -1);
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
                    addHealth(p, 3);
                    snd = 0x25;
                    big = -1;
                    break;
                case 4:
                    addHealth(p, 12);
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
                    addHealth(p, 1);
                    snd = 0x34;
                    pitch = -1;
                    if (gSound52Pitch == 0x400) {
                        big = -1;
                    }
                    break;
                case 9:
                case 10:
                    addHealth(p, 1);
                    snd = 0x20;
                    break;
                case 11:
                    p->weapon = 2;
                    setHudModel(2, -1);
                    snd = 0xC;
                    break;
                case 12:
                    p->weapon = 6;
                    setHudModel(6, -1);
                    params[0] = 0x26;
                    params[1] = 0x3FFF;
                    params[2] = 0;
                    params[3] = 0x400;
                    params[4] = 0;
                    params[5] = 1;
                    params[3] += gCheats.voicePitch;
                    playSound(params);
                    snd = 0xF;
                    break;
                case 13:
                    p->weapon = 5;
                    setHudModel(5, -1);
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
                    params[3] += gCheats.voicePitch;
                    playSound(params);
                } else {
                    params[1] = vol;
                    params[0] = snd;
                    params[2] = 0;
                    params[4] = 0;
                    params[5] = 0;
                    params[3] = pitch;
                    playSound(params);
                }
            } else if (d->timer[i] <= 0) {
                d->state[i] = 6;
                d->timer[i] = 3;
            }
            break;
        case 3:
            if (gPlayerTask.task == NULL) {
                d->state[i] = 0;
                break;
            }
            p = (Actor *)gPlayerTask.task->vals;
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
            if (gPlayerTask.task == NULL) {
                d->state[i] = 0;
                break;
            }
            p = (Actor *)gPlayerTask.task->vals;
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
            if (gPlayerTask.task == NULL) {
                d->state[i] = 0;
                break;
            }
            p = (Actor *)gPlayerTask.task->vals;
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
            addRadarDot(&d->pos[i], 2);
        }
        LoadAverageShort12(&d->pos[i], &gCameraPos, 0x1000, -0x1000, &gRelPos);
        ApplyMatrix(&gViewMatrix, &gRelPos, &gTempVec);
        RotMatrix(&d->rot[i], &gTempMatrix);
        ScaleMatrix(&gTempMatrix, &scale);
        MulMatrix2(&gViewMatrix, &gTempMatrix);
        SetRotMatrix(&gTempMatrix);
        TransMatrix(&gTempMatrix, &gTempVec);
        SetTransMatrix(&gTempMatrix);
        gOtz = RotTransPers(&gZeroVec, (s32 *)xy, (s32 *)&gGteP, &gGteFlag) * 4;
        if (gOtz < 0x80 || (u16)(xy[0] + 0x50) >= 0x1E1 || (u16)(xy[1] + 0x50) >= 0x1E1) {
            continue;
        }
        glow = d->timer[i] & 0xF;
        if (glow >= 8) {
            glow = 15 - glow;
        }
        glow <<= 8;
        if ((u16)(d->state[i] - 3) < 3) {
            do {
                gSemiFaceFuncs[f->flags & 0x1F](f);
            } while (!((f++)->flags & 0x80));
        } else if (!(d->frame[i] & 1)) {
            limit = (s32)gPrimLimits + 0x478;
            limit += gFrameIndex * sizeof(FrameLimit);
            do {
                if ((s32)gNextShadedFT4 >= limit) {
                    break;
                }
                f->flags = glow | (u8)f->flags;
                gFarFaceFuncs[f->flags & 0x1F](f);
                f->flags = (u8)f->flags | 0x300;
            } while (!((f++)->flags & 0x80));
        }
    }
    PopMatrix();
}

void dropItem(SVECTOR *pos, SVECTOR *rot, s16 type) {
    DroppedItems *list = (DroppedItems *)((struct Task *)gItemsTask)->vals;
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
    serial = gItemSerial;
    list->pos[i].pad = pos->vy + 0x100;
    list->rot[i].vx = rot->vx;
    list->rot[i].vy = rot->vy;
    list->rot[i].vz = rot->vz;
    gItemSerial = serial + 1;
    list->model[i] = gModels[gItemTypes[v].model];
    list->type[i] = v;
    list->scale[i] = 0x80;
    list->bounce[i] = 100;
    list->state[i] = 1;
    list->timer[i] = 300;
    list->frame[i] = serial;
}

INCLUDE_SDATA("asm/dh1/nonmatchings/object/weapon", gAmmoColor);

INCLUDE_SDATA("asm/dh1/nonmatchings/object/weapon", gGrenadeHudModels);

INCLUDE_SDATA("asm/dh1/nonmatchings/object/weapon", gGrenadeHudSizes);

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

void setHudModel(s16 id, s16 flag) {
    HudModels *c = (HudModels *)((struct Task *)gHudModelsTask)->vals;
    Actor *obj;
    s16 *p;

    if (gPlayerTask.task == NULL) {
        return;
    }
    obj = (Actor *)gPlayerTask.task->vals;
    p = obj->plan.args;
    if (flag) {
        if (c->part[0].wanted != id) {
            if (obj->state == 12) {
                setAnim(&obj->anim, gStandAnims[id], -1, 0x52, 3);
            } else if (obj->state == 1) {
                setAnim(&obj->anim, gStepAnims[id], -1, -0x15E, 3);
            } else if (obj->state == 2) {
                setAnim(&obj->anim, gStepAnims[id], -1, 0x15E, 3);
            } else if (obj->state != 5 && obj->state != 6) {
                setAnim(&obj->anim, gRunAnims[id], -1, 0x52, 3);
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

void createHudModels(void) {
    struct Task *task;
    HudModels *data;

    task = createTask(hudModelsTask, 1, 0x48);
    if (task != NULL) {
        gHudModelsTask = task;
        data = *(HudModels **)&task->vals;
        data->part[0].state = 0;
        data->part[0].size = gWeaponHudSizes[gGameState.status.weapon];
        data->part[0].shown = gGameState.status.weapon;
        data->part[0].wanted = gGameState.status.weapon;
        data->part[0].scale.vx = gWeaponHudSizes[gGameState.status.weapon];
        data->part[0].scale.vy = gWeaponHudSizes[gGameState.status.weapon];
        data->part[0].scale.vz = gWeaponHudSizes[gGameState.status.weapon];
        data->part[0].rot.vx = 0x800;
        data->part[0].rot.vy = 0;
        data->part[0].rot.vz = 0;
        data->part[0].model = gModels[gWeaponHudModels[gGameState.status.weapon]];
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
        data->part[1].model = gModels[30];
    }
}

typedef struct {
    s16 v[3];
} HudOffset;
extern CVECTOR gAmmoColor;
extern HudOffset gGrenadeHudModels;
extern HudOffset gGrenadeHudSizes;

void hudModelsTask(void) {
    HudModels *d = (HudModels *)gCurTask->vals;
    CVECTOR c = gAmmoColor;
    HudOffset start = gGrenadeHudModels;
    HudOffset end = gGrenadeHudSizes;
    Actor *o;
    s16 h;

    if (gPlayerTask.task == NULL) {
        return;
    }
    o = (Actor *)gPlayerTask.task->vals;
    switch (d->part[0].state) {
    case 1:
        d->part[0].size -= 0x400;
        if (d->part[0].size < 0x400) {
            d->part[0].size = 0x200;
            d->part[0].state++;
            d->part[0].model = gModels[gWeaponHudModels[d->part[0].wanted]];
            d->part[0].shown = d->part[0].wanted;
        }
        break;
    case 2:
        d->part[0].size += 0x400;
        if (gWeaponHudSizes[d->part[0].wanted] < d->part[0].size) {
            d->part[0].size = gWeaponHudSizes[d->part[0].wanted];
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
            d->part[1].model = gModels[start.v[d->part[1].wanted]];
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
    drawDigitNumber(0x5E, 0x20, o->grenades[o->grenadeType], 0x300, 0x140, (int)&c, (int)&c);
    drawDigitNumber(0xE6, 0x20, o->ammo, 0x300, 0x140, (int)&c, (int)&c);
    PushMatrix();
    SetGeomOffset(0xE6, 0x22);
    drawHudModel((Face *)(d->part[0].model + 8), &d->part[0].rot, &d->part[0].scale);
    SetGeomOffset(0x5E, 0x22);
    drawHudModel((Face *)(d->part[1].model + 8), &d->part[1].rot, &d->part[1].scale);
    PopMatrix();
    h = gScreenHeight;
    SetGeomOffset(0xA0, h >> 1);
    d->part[0].rot.vy += 0x20;
    d->part[1].rot.vy -= 0x20;
}

void drawHudModel(Face *f, SVECTOR *rot, VECTOR *scale) {
    VECTOR pos;
    PackedFT4 *p;
    PackedFT3Tp *ft;
    PackedTex *tex;
    s16 mirror;

    pos.vx = 0;
    pos.vy = 0;
    pos.vz = 0x1000;
    RotMatrix(rot, &gTempMatrix);
    ScaleMatrix(&gTempMatrix, scale);
    SetRotMatrix(&gTempMatrix);
    TransMatrix(&gTempMatrix, &pos);
    SetTransMatrix(&gTempMatrix);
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
                          &gGteP, &gOtz, &gGteFlag) > 0) {
                if (mirror == -1) {
                    tex = TEX_AT(gTexInfo, f->tex);
                    p->uv1 = tex->uv0;
                    p->uv0 = tex->uv1;
                    p->uv3 = tex->uv2;
                    p->uv2 = tex->uv3;
                    p->clut = tex->cluts[f->clut];
                    p->tpage = tex->tpage;
                } else {
                    tex = TEX_AT(gTexInfo, f->tex);
                    p->uv0 = tex->uv0;
                    *(u32 *)&p->uv1 = *(u32 *)&tex->uv1;
                    p->uv2 = tex->uv2;
                    p->uv3 = tex->uv3;
                    p->clut = tex->cluts[f->clut];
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
                          &gGteP, &gOtz, &gGteFlag) > 0) {
                tex = TEX_AT(gTexInfo, f->tex);
                ft->uv0 = tex->uv0;
                ft->uv1 = *(u32 *)&tex->uv1;
                ft->uv2 = tex->uv2;
                ft->clut = tex->cluts[f->clut];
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

void addHealth(obj, n)
Actor *obj;
s16 n;

{
    s16 i;

    obj->health += n;
    if (obj->health >= 12) {
        gGameState.healthLost[0] = 0;
        gGameState.healthLost[1] = 0;
        gGameState.healthLost[2] = 0;
        gGameState.healthLost[3] = 0;
        obj->health = 12;
        return;
    }
    if (n != 0) {
        i = 3;
        do {
            if (gGameState.healthLost[i] != 0) {
                gGameState.healthLost[i]--;
                n--;
            } else if (--i < 0) {
                break;
            }
        } while (n != 0);
    }
}
