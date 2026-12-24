#include "common.h"
#include "psyq/libetc.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "psyq/stdio.h"
#include "task.h"
#include "dh1/object.h"
#include "dh1/state.h"
#include "dh1/vec.h"
#include "dh1/world.h"
#include "dh1/actor/boss.h"
#include "dh1/actor/character.h"
#include "dh1/actor/enemy.h"
#include "dh1/actor/hostage.h"
#include "dh1/actor/spawn.h"
#include "dh1/engine/sound.h"
#include "dh1/engine/task.h"
#include "dh1/gfx/camera.h"
#include "dh1/gfx/draw.h"
#include "dh1/gfx/model.h"
#include "dh1/level/bomb.h"
#include "dh1/level/collision.h"
#include "dh1/level/level_load.h"
#include "dh1/level/path.h"
#include "dh1/main.h"
#include "dh1/object/level_object.h"
#include "dh1/object/scenery.h"
#include "dh1/ui/high_score.h"
#include "dh1/ui/hud.h"
#include "dh1/ui/name_entry.h"
#include "dh1/ui/radar.h"
#include "dh1/ui/title.h"

void func_8003DB38(void);
void func_8003E1D0(void);
extern char D_8007AB0C[];
extern char D_8007AB28[];
extern void (*D_800807C4[])();
extern SVECTOR D_800807D4[][8];
extern void (*D_80080994[])();
extern s16 D_800A2FD4;
extern s16 D_800A318C;
extern s16 D_800A31CC;
extern s16 D_800A31FC;
extern s16 D_800A3324;
extern s16 D_800A3504;
extern struct Task *D_801F7D38;
void func_8003BC64(void);
void func_8003C1C4();
s16 func_8003CB90();

INCLUDE_DATA("asm/dh1/nonmatchings/actor/spawn", D_800807C4);

INCLUDE_DATA("asm/dh1/nonmatchings/actor/spawn", D_800807D4);

INCLUDE_DATA("asm/dh1/nonmatchings/actor/spawn", D_800807D8);

INCLUDE_DATA("asm/dh1/nonmatchings/actor/spawn", D_80080994);


#ifdef NON_MATCHING
s16 func_8002501C(void *obj, void *model, s16 fade, s32 shadow, Anim *animp);
#endif

extern s16 func_8002501C(void *obj, void *model, s16 fade, s32 arg3, Anim *anim);

void func_8003BB9C(void) {
    struct Task *task;
    BodyList *data;
    s16 i;

    task = createTask(func_8003BC64, 1, 0x108);
    if (task == NULL) {
        while (1) {
            VSync(0);
        }
    }
    D_801F7D38 = task;
    data = *(BodyList **)&task->vals;
    data->unk104 = 0;
    data->nextSerial = 1;
    for (i = 0; i < 10; i++) {
        data->active[i] = 0;
        data->pos[i].vx = 0;
        data->pos[i].vy = 0;
        data->pos[i].vz = 0;
        data->pos[i].pad = 0;
        data->headTex[i] = 0;
        data->shirtTex[i] = 0;
        data->legsTex[i] = 0;
        data->shoesTex[i] = 0;
        data->overlayTex[i] = 0;
        data->bodyType[i] = 0;
        data->animId[i] = 0;
        data->serial[i] = 0;
    }
}

typedef struct {
    SVECTOR rot;
    Anim anim;
} BodyPose;

void func_8003BC64(void) {
    BodyList *obj = (BodyList *)gCurTask->vals;
    SVECTOR unused;
    BodyPose part;
    s32 *m;
    s16 i;

    part.anim.id = 0x1B;
    m = D_800A353C[part.anim.id].p;
    part.anim.time = ((u16 *)m)[11];
    part.anim.blendState = 0;
    part.anim.unk2A = 0xDAC;
    part.anim.blendStep = 0x1000;
    part.anim.limbWidth = 100;
    part.anim.noBlend = 0;
    part.anim.headTurn = 0;
    for (i = 0; i < 10; i++) {
        if (obj->active[i] == 0) {
            continue;
        }
        part.rot.vx = 0;
        part.rot.vy = obj->yaw[i];
        part.rot.vz = 0;
        part.anim.headTex = obj->headTex[i];
        part.anim.shirtTex = obj->shirtTex[i];
        part.anim.legsTex = obj->legsTex[i];
        part.anim.shoesTex = obj->shoesTex[i];
        part.anim.overlayTex = obj->overlayTex[i];
        part.anim.bodyType = obj->bodyType[i];
        part.anim.id = obj->animId[i];
        m = D_800A353C[part.anim.id].p;
        part.anim.time = m[0] - m[2];
        if (func_8002501C(&obj->pos[i], &part, 0xFFF, 0, &part.anim) >= 8 && D_800A326C > 8) {
            if (D_801C1F00 != 0) {
                func_80031ED0((SVECTOR *)&obj->pos[i], (SVECTOR *)&part, 0x14);
            } else {
                u32 *ot = gCurOt + D_800A326C;
                if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                    AddPrims(ot, D_800A2FAC + 0x14, D_800A2FAC);
                }
            }
        } else {
            obj->active[i] = 0;
            obj->serial[i] = 0;
        }
    }
}

void func_8003BE8C(Actor *src) {
    BodyList *data;
    s16 slot;
    s16 best;
    s16 i;

    slot = 0;
    data = D_801F7D38->vals;
    best = 0x7FFF;
    for (i = 0; i < 10; i++) {
        if (data->serial[i] < best) {
            slot = i;
            best = data->serial[0];
        }
    }
    data->pos[slot].vx = src->pos.vx;
    data->pos[slot].vy = src->pos.vy;
    data->pos[slot].vz = src->pos.vz;
    data->yaw[slot] = src->rot.vy;
    data->headTex[slot] = src->anim.headTex;
    data->shirtTex[slot] = src->anim.shirtTex;
    data->legsTex[slot] = src->anim.legsTex;
    data->shoesTex[slot] = src->anim.shoesTex;
    data->overlayTex[slot] = src->anim.overlayTex;
    data->bodyType[slot] = src->anim.bodyType;
    data->animId[slot] = src->anim.id;
    data->serial[slot] = data->nextSerial;
    data->active[slot] = 0xFF;
    data->nextSerial++;
}

typedef struct {
    u8 pad0[0x18];
    s16 time;
    s16 first;
    s16 done;
    s16 last;
} Spawner;

void func_8003BFA8(void) {
    SpawnTrigger *e = (SpawnTrigger *)D_800A3474;
    struct Task *task;
    Spawner *d;
    s16 i;
    s16 last;
    s16 reset = 0;

    task = createTask(func_8003C1C4, 1, 0x20);
    D_801F7D3C[0] = task;
    d = (Spawner *)task->vals;
    d->time = 0;
    if (D_800A329C != 0) {
        d->first = 1;
    } else {
        d->first = 0;
    }
    d->done = 0;
    for (i = 0; i < 0x80; i++) {
        D_801FBDC8[i] = 0;
    }
    D_800A31CC = 0;
    gEnemiesLeft = 0;
    D_800A2FD4 = 0;
    D_800A3324 = 0;
    D_800A32F4 = 0;
    D_800A318C = 0;
    D_800A2EE8 = 0;
    D_800A34AC = 0;
    D_800A32DC = 0;
    D_800A31FC = 0;
    D_800A3504 = 0;
    D_800A344C = 0;
    D_800A30C4 = 0;
    D_800A3274 = 0;
    last = 99;
    for (i = 0; i < D_800A2F6C; e++, i++) {
        if (e->type == 0) {
            if (e->arg < 30) {
                last = i;
            }
            if (e->arg != 1) {
                e->arg *= 30;
            }
        }
        if (e->entry == 4) {
            if (D_800A2EF0 != 0) {
                e->entry = 2;
                reset = -1;
            } else {
                e->entry = 1;
                reset = 0;
            }
        }
    }
    d->last = last;
    if (reset) {
        D_800A2EF0 = 0;
    }
    for (i = 0; i < 20; i++) {
        D_801C08F8[i] = 0;
    }
}

void func_8003C1C4(void) {
    Spawner *d = (Spawner *)gCurTask->vals;
    SpawnTrigger *e = (SpawnTrigger *)D_800A3474;
    s16 none = 0;
    s16 busy;
    s16 fire;
    s16 slot;
    s16 i;
    s16 n;
    s16 k;

    if (d->done != 0) {
        return;
    }
    if (D_801C1EE0 == 0) {
        d->done = -1;
    }
    if (D_800A329C != 0) {
        e++;
    }
    busy = 0;
    for (i = d->first; i < D_800A2F6C; e++, i++) {
        fire = 0;
        slot = -1;
        if (d->last < i) {
            if (!(((SpawnTrigger *)D_800A3474)[d->last].type & 0x80)) {
                break;
            }
            d->last = D_800A2F6C + 1;
        }
        if (D_800A61B0[6] != 0 && e->type != 12) {
            continue;
        }
        switch (e->type) {
        case 0:
            if ((u16)d->time >= e->arg) {
                fire = -1;
            }
            break;
        case 4:
            if ((u16)gEnemiesLeft <= e->arg) {
                fire = -1;
            }
            break;
        case 20:
            if ((u16)gEnemiesLeft <= e->arg) {
                fire = -1;
                D_800A61B0[11] = fire;
            }
            break;
        case 5:
            if ((u16)D_800A2FD4 >= e->arg) {
                fire = -1;
            }
            break;
        case 2:
            if ((u16)D_800A32F4 <= e->arg && D_800A2F74 != 0) {
                fire = -1;
            }
            break;
        case 1:
            if (D_800A61B0[0] != 0) {
                fire = -1;
            }
            slot = 0;
            break;
        case 3:
            if (D_800A61B0[1] != 0) {
                fire = -1;
            }
            slot = 1;
            break;
        case 8:
            if (D_800A61B0[4] != 0) {
                fire = -1;
            }
            slot = 4;
            break;
        case 6:
            if (D_800A61B0[3] != 0) {
                fire = -1;
            }
            slot = 3;
            break;
        case 7:
            if (D_800A61D0[e->arg] != 0) {
                for (n = 0; n < 8; n++) {
                    if (e->ids[n] == -1) {
                        break;
                    }
                }
                if (D_800A31CC + n < 21) {
                    fire = -1;
                    slot = e->arg + 16;
                }
            }
            break;
        case 9:
            if (e->arg >= gEnemiesLeft + D_800A32F4) {
                fire = -1;
            }
            break;
        case 22:
            if (e->arg >= gEnemiesLeft + D_800A32F4) {
                fire = -1;
                D_800A61B0[12] = fire;
            }
            break;
        case 10:
            if ((u16)D_800A2EE8 >= e->arg) {
                fire = -1;
            }
            break;
        case 11:
            if ((u16)D_800A61B0[5] == e->arg) {
                fire = -1;
            }
            slot = 5;
            break;
        case 12:
            if (D_800A61B0[6] != 0) {
                if (D_800A344C >= 3 || D_800A3084[e->node].liftBusy != 0) {
                    busy = -1;
                    break;
                }
                d->done = -1;
                fire = -1;
                func_8005E260(e->node, e->arg);
            }
            slot = 6;
            break;
        case 13:
            if (D_800A61B0[8] != 0 && e->arg >= gEnemiesLeft + D_800A32F4) {
                fire = -1;
            }
            slot = 8;
            break;
        case 18:
            if (D_800A61B0[9] != 0 && e->arg >= gEnemiesLeft + D_800A32F4) {
                fire = -1;
                D_800A61B0[10] = fire;
            }
            slot = 9;
            break;
        case 19:
            if (D_800A61B0[10] != 0) {
                fire = -1;
                slot = 10;
            }
            break;
        case 21:
            if (D_800A61B0[11] != 0) {
                fire = -1;
                slot = 11;
            }
            break;
        case 23:
            if (D_800A61B0[12] != 0) {
                fire = -1;
                slot = 12;
            }
            break;
        case 14:
            if (D_800A61B0[7] != 0) {
                fire = -1;
                n = randRange(D_800A3464);
                k = 0;
                while (D_800A3084[n].type != 3 || D_800A3084[n].liftBusy != 0) {
                    if (++n >= D_800A3464) {
                        n = 0;
                    }
                    if (++k == D_800A3464) {
                        none = -1;
                        break;
                    }
                }
                e->node = D_800A7F98[n];
            }
            slot = 7;
            break;
        case 15:
            if ((u16)D_800A31FC <= e->arg) {
                fire = -1;
            }
            break;
        case 16:
            if ((u16)D_800A3504 >= e->arg) {
                fire = -1;
            }
            break;
        case 17:
            if (D_800A329C != 0) {
                fire = -1;
            }
            break;
        case 24:
            if (D_800A328C == 0 && e->arg >= gEnemiesLeft + D_800A32F4) {
                fire = -1;
                D_800A61B0[13] = fire;
                slot = 13;
            }
            break;
        case 25:
            if (D_800A61B0[13] != 0) {
                fire = -1;
                slot = 13;
            }
            break;
        case 26:
            if (D_800A318C + D_800A2EE8 >= e->arg) {
                fire = -1;
            }
            break;
        case 27:
            if ((u16)D_800A32F4 <= e->arg && D_800A2F74 != 0) {
                fire = -1;
                D_800A61B0[14] = fire;
            }
            break;
        case 28:
            if (D_800A61B0[14] != 0) {
                fire = -1;
                slot = 14;
            }
            break;
        default:
            if (!(e->type & 0x80)) {
                if (e->type & 0x40) {
                    for (n = 0; n < 8; n++) {
                        if (e->ids[n] == -1) {
                            break;
                        }
                    }
                    if (D_800A31CC + n < 21) {
                        fire = -1;
                    }
                }
            }
            break;
        }
        if (fire != -1) {
            continue;
        }
        if (func_8003CB90(e) != 0) {
            if (e->once != 0) {
                e->type |= 0x80;
            }
            if (slot != -1 && e->reset != 0) {
                D_800A61B0[slot] = 0;
            }
        } else if (e->once != 0) {
            if ((e->type == 0x13 || e->type == 0x15 || e->type == 0x17) && e->reset != 0) {
                D_800A61B0[slot] = 0;
            }
            e->type |= 0x40;
        }
    }
    d->time++;
    if ((u16)d->time >= 0x4000) {
        d->time = 0x3FFF;
    }
    for (i = 0; i < 16; i++) {
        D_800A61B0[i] = 0;
    }
    D_800A61B0[5] = -1;
    if (none != 0) {
        D_800A61B0[7] = -1;
    }
    if (busy != 0) {
        D_800A61B0[6] = -1;
    }
    if (gEnemiesLeft == 1) {
        D_800A3274++;
    } else {
        D_800A3274 = 0;
    }
}

s16 func_8003CB90(SpawnTrigger *g) {
    SVECTOR rot;
    s32 params[6];
    SVECTOR pos;
    SpawnGroup *d;
    PathNode *node;
    struct Task *task;
    s32 tmp;
    s16 id;
    s16 i;

    if (g->entry == 1 || g->entry == 2) {
        if (D_800A344C >= 3) {
            return 0;
        }
        if (D_800A3084[g->node].liftBusy != 0) {
        fail:
            return 0;
        }
    }
    if ((task = createTask(D_800807C4[g->entry], 1, 0x224)) == NULL) {
        goto fail;
    }
    d = (SpawnGroup *)task->vals;
    d->node = g->node;
    node = &D_800A3084[d->node];
    d->center.vx = node->x;
    d->center.vy = 0x800;
    d->center.vz = node->z;
    d->center.vy = func_80023E80(d, &tmp, &tmp);
    d->isExit = 0;
    if (g->entry == 1 || g->entry == 2) {
        params[0] = 0x16;
        params[1] = func_80050974((SVECTOR *)d, 0x3FFF);
        params[2] = func_800508F0((SVECTOR *)d) * 4;
        params[3] = 0x800;
        params[4] = 0;
        params[5] = 0;
        d->voice = func_8004FB78(params);
    }
    for (i = 0; i < 8; i++) {
        id = g->ids[i];
        if (D_800A2F14 != 0 && D_800A2F1C[id * 0x1C] == 4) {
            if (D_800A2F74 != 0) {
                D_800A2F74--;
            } else {
                id = -1;
            }
        }
        if (id == -1) {
            break;
        }
        d->ids[i] = id;
        d->pos[i].vx = d->center.vx + D_800807D4[g->formation][i].vx;
        d->pos[i].vy = d->center.vy;
        d->pos[i].vz = d->center.vz + D_800807D4[g->formation][i].vz;
        d->rot[i].vx = 0;
        d->rot[i].vy = g->dir;
        d->rot[i].vz = 0;
        switch (D_800A2F1C[id * 0x1C]) {
        case 18:
            D_800A31FC++;
        case 2:
        case 3:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
            gEnemiesLeft++;
            D_800A31CC++;
            break;
        case 1:
            gEnemiesLeft++;
            D_800A32F4++;
            D_800A2F2C++;
            D_800A34AC++;
            D_800A31CC += 2;
            break;
        case 6:
        case 12:
        case 15:
        case 16:
        case 17:
            gEnemiesLeft += 6;
            D_800A31CC += 6;
            break;
        case 0:
            D_800A31CC++;
            break;
        case 4:
            D_800A32F4++;
            D_800A2F2C++;
            D_800A34AC++;
            D_800A31CC++;
            break;
        case 5:
        case 13:
        case 14:
            break;
        }
    }
    d->count = i;
    if (g->entry == 1 || g->entry == 2) {
        D_800A3084[g->node].liftBusy = -1;
        d->node = g->node;
        d->state = 0;
        d->model = D_800A3084[g->node].liftModel;
        d->body[0].pos.vx = D_800A3084[g->node].x;
        d->floorY = D_800A3084[g->node].liftY;
        d->body[0].pos.vy = d->floorY;
        d->floorY = D_800A3084[g->node].liftY;
        d->body[0].pos.vz = D_800A3084[g->node].z;
        d->body[0].rot.vx = 0;
        d->body[0].rot.vy = D_800A3084[g->node].liftYaw;
        d->body[0].rot.vz = 0;
        d->body[0].scale.vx = 0x1000;
        d->body[0].scale.vy = 0x1000;
        d->body[0].scale.vz = 0x1000;
        D_800A344C++;
        d->body[0].model = D_801D70F0[18 + d->model];
        d->doors = &D_800A3564[D_800A3084[g->node].object].part.lift;
        d->unk214 = 0;
        d->unk216 = 0;
        if (g->entry == 1) {
            d->speed = 0x20;
            d->height = -0x1000;
            d->startHeight = d->height;
        } else {
            d->speed = -0x20;
            d->height = 0x1000;
            d->startHeight = d->height;
        }
        d->body[0].pos.vy = d->floorY + d->height;
        for (i = 0; i < d->count; i++) {
            id = D_800A2F1C[d->ids[i] * 0x1C];
            if (id == 13 || id == 14) {
                d->body[1].pos.vx = D_800A3084[g->node].x;
                d->body[1].pos.vy = d->body[0].pos.vy;
                d->body[1].pos.vz = D_800A3084[g->node].z;
                d->body[1].rot.vx = 0;
                d->body[1].rot.vy = D_800A3084[g->node].liftYaw;
                d->body[1].rot.vz = 0;
                d->body[1].scale.vx = 0x1000;
                d->body[1].scale.vy = 0x1000;
                d->body[1].scale.vz = 0x1000;
                d->body[1].model = D_801D70F0[38];
            }
            if (id == 14) {
                d->isExit = -1;
                d->body[1].model = D_801D70F0[77];
            }
        }
    }
    return -1;
}

INCLUDE_RODATA("asm/dh1/nonmatchings/actor/spawn", D_8007AB0C);

INCLUDE_RODATA("asm/dh1/nonmatchings/actor/spawn", D_8007AB28);

typedef struct {
    u8 v[5];
} GuardModels;
extern GuardModels D_800A2AB0;

void func_8003D280(void) {
    SpawnGroup *d = (SpawnGroup *)gCurTask->vals;
    SVECTOR sv;
    GuardModels tbl = D_800A2AB0;
    SpawnRecord *spawn;
    Actor *obj;
    struct Task *task;
    struct Task *self;
    CharacterLook *e;
    u32 *p;
    s16 i;
    s16 j;
    s16 *vals;

    for (i = 0; i < d->count; i++) {
        spawn = (SpawnRecord *)(D_800A2F1C + d->ids[i] * 0x1C);
        if (spawn->kind == 0x13) {
            func_80067670(spawn);
            continue;
        }
        if (D_800A3084[d->node].type == 3) {
            task = createTask(func_8003E1D0, 1, 0x164);
            if (task == NULL) {
                printf(D_8007AB0C);
                return;
            }
            task->saved = D_80080994[spawn->kind];
        } else {
            task = createTask(D_80080994[spawn->kind], 1, 0x164);
            if (task == NULL) {
                printf(D_8007AB28);
                return;
            }
        }
        obj = (Actor *)task->vals;
        p = (u32 *)obj;
        j = 0;
        do {
            *p++ = 0;
            j++;
        } while ((u16)j < 0x59);
        obj->kind = spawn->kind;
        obj->pos.vx = d->pos[i].vx;
        obj->pos.vy = d->pos[i].vy;
        obj->pos.vz = d->pos[i].vz;
        obj->slot = func_8003D890(obj);
        if (obj->slot == -1) {
            self = gCurTask;
            gCurTask = task;
            removeCurrentTask();
            gCurTask = self;
            return;
        }
        obj->box.damage = 0;
        obj->rot.vx = 0;
        obj->rot.vy = d->rot[i].vy;
        obj->rot.vz = 0;
        obj->unk18.vx = 0;
        obj->unk18.vy = 0;
        obj->unk18.vz = 0;
        obj->localVel.vx = 0;
        obj->localVel.vy = 0;
        obj->localVel.vz = 0;
        obj->airTime = 0;
        obj->state = 0;
        obj->prevPos.vy = obj->pos.vy;
        obj->prevPos.vz = obj->pos.vz;
        vals = obj->plan.args;
        obj->startYaw = obj->rot.vy;
        obj->prevPos.vx = obj->pos.vx;
        obj->anim.time = (s16)randRange(0x1000);
        obj->anim.speed = 0xA4;
        obj->anim.id = 0;
        obj->anim.blendState = 0;
        obj->pathPos = 0;
        obj->pathTimer = randRange(50) + 20;
        obj->stuckLimit = randRange(70) + 20;
        obj->noticeTimer = 10;
        obj->box.rot.vx = 0;
        obj->box.rot.vy = 0;
        obj->box.rot.vz = 0;
        obj->box.push.vx = 0;
        obj->box.push.vy = 0;
        obj->box.push.vz = 0;
        obj->box.w = 200;
        obj->box.h = 0x380;
        obj->box.d = 200;
        obj->box.hit = 0;
        obj->box.damage = 0;
        obj->box.power = 0;
        obj->offsetX = 0;
        obj->offsetZ = 0;
        obj->headYaw = 0;
        obj->headTarget = 0;
        obj->headTimer = 1;
        obj->box.x = obj->pos.vx;
        obj->box.y = obj->pos.vy;
        obj->box.z = obj->pos.vz;
        obj->box.owner = obj->slot;
        obj->armour = spawn->armour * 5;
        obj->grenadeType = 0;
        for (j = 0; j < 3; j++) {
            obj->grenades[i] = 0;
        }
        obj->weapon = spawn->weapon - 1;
        if (obj->weapon < 0) {
            obj->weapon = 0;
        }
        if (spawn->grenadeType != 0) {
            obj->grenades[spawn->grenadeType - 1] = spawn->grenades;
        }
        obj->drop = spawn->drop;
        obj->pathSpeed = spawn->pathSpeed;
        obj->health = spawn->health + 1;
        obj->sightAngle = 0x352;
        obj->hearRange = 0x1400;
        obj->aimBlend = tbl.v[spawn->aimBlend];
        obj->fromNode = d->node;
        obj->fireDelay = 0;
        obj->burst = 3;
        obj->stunTimer = 0;
        obj->clearShot = 0;
        obj->unk15E = 0;
        func_80024D00(&obj->anim);
        setAnim(&obj->anim, 8, 0, 0xA4, 4);
        setAnim(&obj->anim, D_8007C560[obj->weapon], 0, 0xA4, 4);
        if (spawn->look >= 4 && spawn->look < 9) {
            obj->female = 1;
        } else {
            obj->female = 0;
        }
        e = &D_800A30B4[spawn->look];
        obj->anim.headTex = e->headTex;
        obj->anim.shirtTex = e->shirtTex;
        obj->anim.legsTex = e->legsTex;
        obj->anim.shoesTex = e->shoesTex;
        obj->anim.overlayTex = e->overlayTex;
        obj->anim.bodyType = e->bodyType;
        obj->anim.unk2E = 0;
        switch (obj->kind) {
        case 0:
            D_801F7D50.task = task;
            obj->health = D_801D2068.status.health;
            obj->weapon = D_801D2068.status.weapon;
            obj->ammo = D_801D2068.status.ammo;
            obj->armour = D_801D2068.status.armour;
            obj->grenades[0] = D_801D2068.status.grenades[0];
            obj->grenades[1] = D_801D2068.status.grenades[1];
            obj->grenades[2] = D_801D2068.status.grenades[2];
            break;
        case 6:
        case 12:
        case 15:
        case 16:
        case 17:
            D_801F7D58 = task;
            /* fallthrough */
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 7:
        case 8:
        case 9:
        case 11:
        case 18:
            for (j = 0; j < 8; j++) {
                vals[j] = spawn->args[j];
            }
            break;
        }
    }
}

INCLUDE_RODATA("asm/dh1/nonmatchings/actor/spawn", D_8007AB8C);

INCLUDE_SDATA("asm/dh1/nonmatchings/actor/spawn", D_800A2AB0);

s16 func_8003D890(Actor *obj) {
    s16 i;

    for (i = 0; i < 0x80; i++) {
        if (D_801FBDC8[i] == 0) {
            D_801FBDC8[i] = obj;
            return i;
        }
    }
    return -1;
}

void func_8003D8EC(Actor *obj, s16 arg1) {
    s32 params[6];

    if (obj->slot != -1) {
        D_801FBDC8[obj->slot] = NULL;
    }
    switch (obj->kind) {
    case 13:
        break;
    case 4:
        D_800A31CC--;
        D_800A32F4--;
        if (arg1) {
            D_800A318C++;
        } else {
            D_800A2EE8++;
        }
        if (D_800A32F4 == 0 && D_800A2F14 != 0 && D_800A2F74 == 0) {
            if (arg1) {
                params[0] = 0x33;
                params[1] = 0x3FFF;
                params[2] = 0;
                params[3] = 0x400;
                params[4] = 0;
                params[5] = 1;
                params[3] = D_801C1EF6 + 0x400;
                func_8004FB78(params);
            }
            D_800A61B0[6] = -1;
        }
        break;
    case 18:
        D_800A31FC--;
        D_800A3504++;
    default:
        D_800A31CC--;
        gEnemiesLeft--;
        D_800A2FD4++;
        if (gEnemiesLeft == 0 && D_800A2F14 == 0) {
            params[0] = 0x33;
            params[1] = 0x3FFF;
            params[2] = 0;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 1;
            params[3] = D_801C1EF6 + 0x400;
            func_8004FB78(params);
            D_800A61B0[6] = -1;
        }
        break;
    }
}

void func_8003DAE8(void) {
    func_8003D280();
    removeCurrentTask();
}

void func_8003DB10(void) {
    func_8003D280();
    removeCurrentTask();
}

typedef struct {
    s16 v[20];
} KindLooks;
extern KindLooks D_8007AB8C;

void func_8003DB38(void) {
    s32 c;
    s32 sn;
    Actor *obj = (Actor *)gCurTask->vals;
    SVECTOR *sub = (SVECTOR *)&obj->plan.args[0];
    SVECTOR *pt = sub;
    Anim part;
    SVECTOR pos;
    KindLooks tbl = D_8007AB8C;
    CharacterLook *e;
    u32 *ot;
    s32 tmp;
    s32 dist;
    s16 a;
    s16 r;
    s16 j;

    dist = func_80043B6C(&pos, obj);
    a = angleXZ(&pos, &obj->pos) & 0xFFF;
    obj->targetRot.vy = a;
    obj->rot.vy = stepAngleTowards(obj->rot.vy, a, 0x80) & 0xFFF;
    if (obj->rot.vy == obj->targetRot.vy) {
        obj->localVel.vx = func_800395C0(obj->pos.vx, pos.vx);
        obj->localVel.vz = func_800395C0(obj->pos.vz, pos.vz);
        obj->localVel.vy = 0;
        obj->pos.vx += obj->localVel.vx;
        obj->pos.vz += obj->localVel.vz;
        obj->anim.speed = distance3D(&obj->prevPos, &obj->pos) * 4;
        obj->prevPos.vx = obj->pos.vx;
        obj->prevPos.vy = obj->pos.vy;
        obj->prevPos.vz = obj->pos.vz;
        advanceAnim(&obj->anim);
        obj->pathPos += obj->stuckTime;
    }
    func_80031200(obj);
    obj->box.power = 0;
    obj->box.passive = 0;
    func_80041C48(&obj->box);
    if (obj->box.hit != 0) {
        obj->pos.vx += obj->box.push.vx;
        obj->pos.vy += obj->box.push.vy;
        obj->pos.vz += obj->box.push.vz;
        obj->localVel.vz >>= 1;
    }
    obj->box.push.vx = 0;
    obj->box.push.vy = 0;
    obj->box.push.vz = 0;
    obj->box.hit = 0;
    obj->box.turn = 0;
    obj->box.x = obj->pos.vx;
    obj->box.y = obj->pos.vy;
    obj->box.z = obj->pos.vz;
    obj->box.rot.vy = -obj->rot.vy;
    obj->pos.vy = func_80023E80(obj, &tmp, &tmp);
    if (obj->kind == 13) {
        pt->vx = obj->pos.vx;
        pt->vy = obj->pos.vy;
        pt->vz = obj->pos.vz;
        func_80032344((ModelInst *)pt, 1);
    } else {
        func_80031320(obj);
    }
    switch (obj->kind) {
    case 6:
    case 12:
    case 15:
    case 16:
    case 17:
        func_80024A2C(&obj->anim, &part);
        e = &D_800A30B4[tbl.v[obj->kind]];
        part.headTex = e->headTex;
        part.shirtTex = e->shirtTex;
        part.legsTex = e->legsTex;
        part.shoesTex = e->shoesTex;
        part.overlayTex = e->overlayTex;
        part.bodyType = e->bodyType;
        for (j = 0; j < 5; j++) {
            s32 sx = (D_800854C0[(j << 9) & 0xFFF] * 3) >> 5;
            s32 sz = (D_800854C0[((j << 9) + 0x400) & 0xFFF] * 3) >> 5;
            pos.vx = sx + obj->pos.vx;
            pos.vy = obj->pos.vy;
            pos.vz = sz + obj->pos.vz;
            if (func_8002501C(&pos, &obj->rot, 0xFFF, 0, &part) == 9 && D_800A326C >= 9) {
                ot = &gCurOt[D_800A326C];
                if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                    AddPrims(ot, D_800A2FAC + 0x14, D_800A2FAC);
                }
            }
        }
        break;
    case 1:
        func_80024A2C(&obj->anim, &part);
        e = &D_800A30B4[sub->vy];
        part.headTex = e->headTex;
        part.shirtTex = e->shirtTex;
        part.legsTex = e->legsTex;
        part.shoesTex = e->shoesTex;
        part.overlayTex = e->overlayTex;
        part.bodyType = e->bodyType;
        r = obj->rot.vy;
        sn = D_800854C0[r];
        c = D_800854C0[(r + 0x400) & 0xFFF];
        D_800A34B4.vx = (-(sn << 9) >> 12) + obj->pos.vx;
        D_800A34B4.vy = obj->pos.vy;
        D_800A34B4.vz = ((c << 9) >> 12) + obj->pos.vz;
        if (func_8002501C(&D_800A34B4, &obj->rot, 0xFFF, 0, &part) == 9) {
            ot = &gCurOt[D_800A326C];
            if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                AddPrims(ot, D_800A2FAC + 0x14, D_800A2FAC);
            }
        }
        break;
    }
    if (obj->pathPos >= 0x1000) {
        if (dist > 0x140) {
            obj->pathPos -= obj->stuckTime;
            return;
        }
        obj->pathPos = 0;
        obj->fromNode = obj->toNode;
        obj->toNode = func_80043770(obj->toNode, obj->goalNode);
        obj->stuckTime = func_80043D68(obj->fromNode, obj->toNode, obj->pathSpeed);
        obj->box.push.vx = 0;
        obj->box.push.vy = 0;
        obj->box.push.vz = 0;
        obj->box.hit = 0;
        obj->box.damage = 0;
        obj->box.power = 0;
        obj->localVel.vx = 0;
        obj->localVel.vy = 0;
        obj->localVel.vz = 0;
        gCurTask->func = gCurTask->saved;
    }
}


void func_8003E1D0(void) {
    Actor *obj = (Actor *)gCurTask->vals;
    ModelInst *m = &obj->plan.model;
    s32 d, e;

    obj->toNode = obj->goalNode = func_80043CC4(obj->fromNode);
    getPathNodePos(obj->fromNode, &D_800A34B4);
    getPathNodePos(obj->toNode, &D_800A3544);
    d = distanceXZ(&D_800A34B4, &D_800A3544);
    e = distanceXZ(&obj->pos, &D_800A3544);
    obj->pathPos = (d < e ? 0x200000 : 0x400000) / d;
    obj->stuckTime = func_80043D68(obj->fromNode, obj->toNode, 0x40);
    obj->localVel.vx = 0;
    obj->localVel.vy = 0;
    obj->localVel.vz = 0;
    obj->prevPos.vx = obj->pos.vx;
    obj->prevPos.vy = obj->pos.vy;
    obj->prevPos.vz = obj->pos.vz;
    obj->lookTimer = randRange(20) + 20;
    obj->seesPlayer = 0;
    obj->box.w = 100;
    obj->box.d = 100;
    if (obj->kind == 13) {
        m->pos.vx = obj->pos.vx;
        m->pos.vy = obj->pos.vy;
        m->pos.vz = obj->pos.vz;
        m->rot.vx = 0;
        m->rot.vy = obj->rot.vy;
        m->rot.vz = 0;
        m->scale.vx = 0x1000;
        m->scale.vy = 0x1000;
        m->scale.vz = 0x1000;
        m->data = D_801D70F0[38];
        obj->pathPos = 0;
    }
    gCurTask->func = func_8003DB38;
}

void func_8003E384(Actor *obj) {
    obj->box.w = stepTowards(obj->box.w, 200, 2);
    obj->box.d = stepTowards(obj->box.d, 200, 2);
}
