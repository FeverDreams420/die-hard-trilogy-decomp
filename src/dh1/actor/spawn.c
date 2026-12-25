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

void walkInTask(void);
void walkInStartTask(void);
extern void (*gSpawnFuncs[])();
extern SVECTOR gFormations[][8];
extern void (*gKindTasks[])();
extern s16 gEnemiesKilled;
extern s16 gFloorHostagesKilled;
extern s16 gActorCount;
extern s16 gHostageAimersLeft;
extern s16 gUnusedSpawner;
extern s16 gHostageAimersKilled;
extern struct Task *gBodyListTask;
void bodyListTask(void);
void spawnerTask();
s16 startSpawnGroup();

void liftTask(void);
void spawnNowTask(void);

void (*gSpawnFuncs[4])() = {spawnNowTask, liftTask, liftTask, spawnNowTask};

SVECTOR gFormations[7][8] = {
    {
        {0, 0, 0},
        {-512, 0, 0},
        {512, 0, 0},
        {-256, 0, -256},
        {0, 0, 512},
        {-256, 0, 256},
        {256, 0, 256},
        {256, 0, -256},
    },
    {
        {0, 0, 0},
        {0, 0, 256},
        {-256, 0, 0},
        {256, 0, 0},
        {0, 0, -256},
        {-512, 0, 0},
        {512, 0, 0},
        {0, 0, -512},
    },
    {
        {0, 0, 0},
        {-256, 0, 0},
        {256, 0, 0},
        {-512, 0, 0},
        {512, 0, 0},
        {-768, 0, 0},
        {768, 0, 0},
        {0, 0, -512},
    },
    {
        {0, 0, 0},
        {0, 0, -256},
        {0, 0, 256},
        {0, 0, -512},
        {0, 0, 512},
        {0, 0, -768},
        {0, 0, 768},
        {512, 0, 0},
    },
    {
        {0, 0, -512},
        {-256, 0, -256},
        {256, 0, -256},
        {-512, 0, 0},
        {512, 0, 0},
        {-768, 0, 256},
        {-768, 0, 256},
        {0, 0, 256},
    },
    {
        {0, 0, 0},
        {0, 0, 768},
        {768, 0, 0},
        {-768, 0, 256},
        {-768, 0, 256},
        {-512, 0, 512},
        {512, 0, 512},
        {0, 0, 768},
    },
    {
        {0, 0, 0},
        {256, 0, -256},
        {-256, 0, 256},
        {512, 0, -256},
        {-256, 0, 512},
        {256, 0, -512},
        {-512, 0, 256},
        {-256, 0, -256},
    },
};

void bossInitTask(void);
void captorInitTask(void);
void guardInitTask(void);
void hostageAimerInitTask(void);
void hostageInitTask(void);
void huntInitTask(void);
void lookoutInitTask(void);
void patrolInitTask(void);
void placePickupTask(void);
void playerInitTask(void);
void sentryInitTask(void);
void wanderInitTask(void);

void (*gKindTasks[20])() = {
    playerInitTask, captorInitTask, huntInitTask, sentryInitTask, hostageInitTask,
    wanderInitTask, bossInitTask, wanderInitTask,
    lookoutInitTask, patrolInitTask, guardInitTask, wanderInitTask, bossInitTask,
    placePickupTask, placePickupTask, bossInitTask,
    bossInitTask, bossInitTask, hostageAimerInitTask, createHelicopter,
};


#ifdef NON_MATCHING
s16 drawCharacter(void *obj, void *model, s16 fade, s32 shadow, Anim *animp);
#endif

extern s16 drawCharacter(void *obj, void *model, s16 fade, s32 shadow, Anim *anim);

void createBodyList(void) {
    struct Task *task;
    BodyList *data;
    s16 i;

    task = createTask(bodyListTask, 1, 0x108);
    if (task == NULL) {
        while (1) {
            VSync(0);
        }
    }
    gBodyListTask = task;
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

void bodyListTask(void) {
    BodyList *obj = (BodyList *)gCurTask->vals;
    SVECTOR unused;
    BodyPose part;
    s32 *m;
    s16 i;

    part.anim.id = 0x1B;
    m = gAnims[part.anim.id].p;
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
        m = gAnims[part.anim.id].p;
        part.anim.time = m[0] - m[2];
        if (drawCharacter(&obj->pos[i], &part, 0xFFF, 0, &part.anim) >= 8 && gOtz > 8) {
            if (gDrawSkeletons != 0) {
                drawSkeleton((SVECTOR *)&obj->pos[i], (SVECTOR *)&part, 0x14);
            } else {
                u32 *ot = gCurOt + gOtz;
                if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                    AddPrims(ot, gBodyOt + 0x14, gBodyOt);
                }
            }
        } else {
            obj->active[i] = 0;
            obj->serial[i] = 0;
        }
    }
}

void addBody(Actor *src) {
    BodyList *data;
    s16 slot;
    s16 best;
    s16 i;

    slot = 0;
    data = gBodyListTask->vals;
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

void createSpawner(void) {
    SpawnTrigger *e = (SpawnTrigger *)gSpawnTriggers;
    struct Task *task;
    Spawner *d;
    s16 i;
    s16 last;
    s16 reset = 0;

    task = createTask(spawnerTask, 1, 0x20);
    gLevelTasks[0] = task;
    d = (Spawner *)task->vals;
    d->time = 0;
    if (gDemoMode != 0) {
        d->first = 1;
    } else {
        d->first = 0;
    }
    d->done = 0;
    for (i = 0; i < 0x80; i++) {
        gActors[i] = 0;
    }
    gActorCount = 0;
    gEnemiesLeft = 0;
    gEnemiesKilled = 0;
    gUnusedSpawner = 0;
    gHostagesLeft = 0;
    gFloorHostagesKilled = 0;
    gFloorHostagesFreed = 0;
    gFloorHostages = 0;
    gHostagesReached = 0;
    gHostageAimersLeft = 0;
    gHostageAimersKilled = 0;
    gLiftsMoving = 0;
    gFlybyActive = 0;
    gLastEnemyTime = 0;
    last = 99;
    for (i = 0; i < gSpawnTriggerCount; e++, i++) {
        if (e->type == 0) {
            if (e->arg < 30) {
                last = i;
            }
            if (e->arg != 1) {
                e->arg *= 30;
            }
        }
        if (e->entry == 4) {
            if (gBonusPlayed != 0) {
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
        gBonusPlayed = 0;
    }
    for (i = 0; i < 20; i++) {
        gHostages[i] = 0;
    }
}

void spawnerTask(void) {
    Spawner *d = (Spawner *)gCurTask->vals;
    SpawnTrigger *e = (SpawnTrigger *)gSpawnTriggers;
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
    if (gSpawnerOn == 0) {
        d->done = -1;
    }
    if (gDemoMode != 0) {
        e++;
    }
    busy = 0;
    for (i = d->first; i < gSpawnTriggerCount; e++, i++) {
        fire = 0;
        slot = -1;
        if (d->last < i) {
            if (!(((SpawnTrigger *)gSpawnTriggers)[d->last].type & 0x80)) {
                break;
            }
            d->last = gSpawnTriggerCount + 1;
        }
        if (gEvents[6] != 0 && e->type != 12) {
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
                gEvents[11] = fire;
            }
            break;
        case 5:
            if ((u16)gEnemiesKilled >= e->arg) {
                fire = -1;
            }
            break;
        case 2:
            if ((u16)gHostagesLeft <= e->arg && gHostagesFreed != 0) {
                fire = -1;
            }
            break;
        case 1:
            if (gEvents[0] != 0) {
                fire = -1;
            }
            slot = 0;
            break;
        case 3:
            if (gEvents[1] != 0) {
                fire = -1;
            }
            slot = 1;
            break;
        case 8:
            if (gEvents[4] != 0) {
                fire = -1;
            }
            slot = 4;
            break;
        case 6:
            if (gEvents[3] != 0) {
                fire = -1;
            }
            slot = 3;
            break;
        case 7:
            if (gPickupEvents[e->arg] != 0) {
                for (n = 0; n < 8; n++) {
                    if (e->ids[n] == -1) {
                        break;
                    }
                }
                if (gActorCount + n < 21) {
                    fire = -1;
                    slot = e->arg + 16;
                }
            }
            break;
        case 9:
            if (e->arg >= gEnemiesLeft + gHostagesLeft) {
                fire = -1;
            }
            break;
        case 22:
            if (e->arg >= gEnemiesLeft + gHostagesLeft) {
                fire = -1;
                gEvents[12] = fire;
            }
            break;
        case 10:
            if ((u16)gFloorHostagesFreed >= e->arg) {
                fire = -1;
            }
            break;
        case 11:
            if ((u16)gEvents[5] == e->arg) {
                fire = -1;
            }
            slot = 5;
            break;
        case 12:
            if (gEvents[6] != 0) {
                if (gLiftsMoving >= 3 || gPathNodes[e->node].liftBusy != 0) {
                    busy = -1;
                    break;
                }
                d->done = -1;
                fire = -1;
                startBombTimer(e->node, e->arg);
            }
            slot = 6;
            break;
        case 13:
            if (gEvents[8] != 0 && e->arg >= gEnemiesLeft + gHostagesLeft) {
                fire = -1;
            }
            slot = 8;
            break;
        case 18:
            if (gEvents[9] != 0 && e->arg >= gEnemiesLeft + gHostagesLeft) {
                fire = -1;
                gEvents[10] = fire;
            }
            slot = 9;
            break;
        case 19:
            if (gEvents[10] != 0) {
                fire = -1;
                slot = 10;
            }
            break;
        case 21:
            if (gEvents[11] != 0) {
                fire = -1;
                slot = 11;
            }
            break;
        case 23:
            if (gEvents[12] != 0) {
                fire = -1;
                slot = 12;
            }
            break;
        case 14:
            if (gEvents[7] != 0) {
                fire = -1;
                n = randRange(gSpecialNodeCount);
                k = 0;
                while (gPathNodes[n].type != 3 || gPathNodes[n].liftBusy != 0) {
                    if (++n >= gSpecialNodeCount) {
                        n = 0;
                    }
                    if (++k == gSpecialNodeCount) {
                        none = -1;
                        break;
                    }
                }
                e->node = gSpecialNodes[n];
            }
            slot = 7;
            break;
        case 15:
            if ((u16)gHostageAimersLeft <= e->arg) {
                fire = -1;
            }
            break;
        case 16:
            if ((u16)gHostageAimersKilled >= e->arg) {
                fire = -1;
            }
            break;
        case 17:
            if (gDemoMode != 0) {
                fire = -1;
            }
            break;
        case 24:
            if (gBossAlive == 0 && e->arg >= gEnemiesLeft + gHostagesLeft) {
                fire = -1;
                gEvents[13] = fire;
                slot = 13;
            }
            break;
        case 25:
            if (gEvents[13] != 0) {
                fire = -1;
                slot = 13;
            }
            break;
        case 26:
            if (gFloorHostagesKilled + gFloorHostagesFreed >= e->arg) {
                fire = -1;
            }
            break;
        case 27:
            if ((u16)gHostagesLeft <= e->arg && gHostagesFreed != 0) {
                fire = -1;
                gEvents[14] = fire;
            }
            break;
        case 28:
            if (gEvents[14] != 0) {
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
                    if (gActorCount + n < 21) {
                        fire = -1;
                    }
                }
            }
            break;
        }
        if (fire != -1) {
            continue;
        }
        if (startSpawnGroup(e) != 0) {
            if (e->once != 0) {
                e->type |= 0x80;
            }
            if (slot != -1 && e->reset != 0) {
                gEvents[slot] = 0;
            }
        } else if (e->once != 0) {
            if ((e->type == 0x13 || e->type == 0x15 || e->type == 0x17) && e->reset != 0) {
                gEvents[slot] = 0;
            }
            e->type |= 0x40;
        }
    }
    d->time++;
    if ((u16)d->time >= 0x4000) {
        d->time = 0x3FFF;
    }
    for (i = 0; i < 16; i++) {
        gEvents[i] = 0;
    }
    gEvents[5] = -1;
    if (none != 0) {
        gEvents[7] = -1;
    }
    if (busy != 0) {
        gEvents[6] = -1;
    }
    if (gEnemiesLeft == 1) {
        gLastEnemyTime++;
    } else {
        gLastEnemyTime = 0;
    }
}

s16 startSpawnGroup(SpawnTrigger *g) {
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
        if (gLiftsMoving >= 3) {
            return 0;
        }
        if (gPathNodes[g->node].liftBusy != 0) {
        fail:
            return 0;
        }
    }
    if ((task = createTask(gSpawnFuncs[g->entry], 1, 0x224)) == NULL) {
        goto fail;
    }
    d = (SpawnGroup *)task->vals;
    d->node = g->node;
    node = &gPathNodes[d->node];
    d->center.vx = node->x;
    d->center.vy = 0x800;
    d->center.vz = node->z;
    d->center.vy = getFloorHeight(d, &tmp, &tmp);
    d->isExit = 0;
    if (g->entry == 1 || g->entry == 2) {
        params[0] = 0x16;
        params[1] = getSoundVolume((SVECTOR *)d, 0x3FFF);
        params[2] = getSoundPan((SVECTOR *)d) * 4;
        params[3] = 0x800;
        params[4] = 0;
        params[5] = 0;
        d->voice = playSound(params);
    }
    for (i = 0; i < 8; i++) {
        id = g->ids[i];
        if (gBonusLevel != 0 && gSpawnRecords[id * 0x1C] == 4) {
            if (gHostagesFreed != 0) {
                gHostagesFreed--;
            } else {
                id = -1;
            }
        }
        if (id == -1) {
            break;
        }
        d->ids[i] = id;
        d->pos[i].vx = d->center.vx + gFormations[g->formation][i].vx;
        d->pos[i].vy = d->center.vy;
        d->pos[i].vz = d->center.vz + gFormations[g->formation][i].vz;
        d->rot[i].vx = 0;
        d->rot[i].vy = g->dir;
        d->rot[i].vz = 0;
        switch (gSpawnRecords[id * 0x1C]) {
        case 18:
            gHostageAimersLeft++;
        case 2:
        case 3:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
            gEnemiesLeft++;
            gActorCount++;
            break;
        case 1:
            gEnemiesLeft++;
            gHostagesLeft++;
            gHostagesSeen++;
            gFloorHostages++;
            gActorCount += 2;
            break;
        case 6:
        case 12:
        case 15:
        case 16:
        case 17:
            gEnemiesLeft += 6;
            gActorCount += 6;
            break;
        case 0:
            gActorCount++;
            break;
        case 4:
            gHostagesLeft++;
            gHostagesSeen++;
            gFloorHostages++;
            gActorCount++;
            break;
        case 5:
        case 13:
        case 14:
            break;
        }
    }
    d->count = i;
    if (g->entry == 1 || g->entry == 2) {
        gPathNodes[g->node].liftBusy = -1;
        d->node = g->node;
        d->state = 0;
        d->model = gPathNodes[g->node].liftModel;
        d->body[0].pos.vx = gPathNodes[g->node].x;
        d->floorY = gPathNodes[g->node].liftY;
        d->body[0].pos.vy = d->floorY;
        d->floorY = gPathNodes[g->node].liftY;
        d->body[0].pos.vz = gPathNodes[g->node].z;
        d->body[0].rot.vx = 0;
        d->body[0].rot.vy = gPathNodes[g->node].liftYaw;
        d->body[0].rot.vz = 0;
        d->body[0].scale.vx = 0x1000;
        d->body[0].scale.vy = 0x1000;
        d->body[0].scale.vz = 0x1000;
        gLiftsMoving++;
        d->body[0].model = gModels[18 + d->model];
        d->doors = &gLevelObjects[gPathNodes[g->node].object].part.lift;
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
            id = gSpawnRecords[d->ids[i] * 0x1C];
            if (id == 13 || id == 14) {
                d->body[1].pos.vx = gPathNodes[g->node].x;
                d->body[1].pos.vy = d->body[0].pos.vy;
                d->body[1].pos.vz = gPathNodes[g->node].z;
                d->body[1].rot.vx = 0;
                d->body[1].rot.vy = gPathNodes[g->node].liftYaw;
                d->body[1].rot.vz = 0;
                d->body[1].scale.vx = 0x1000;
                d->body[1].scale.vy = 0x1000;
                d->body[1].scale.vz = 0x1000;
                d->body[1].model = gModels[38];
            }
            if (id == 14) {
                d->isExit = -1;
                d->body[1].model = gModels[77];
            }
        }
    }
    return -1;
}

typedef struct {
    u8 v[5];
} AimBlends;

void spawnGroup(void) {
    SpawnGroup *d = (SpawnGroup *)gCurTask->vals;
    SVECTOR sv;
    AimBlends tbl = {{30, 24, 18, 12, 6}};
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
        spawn = (SpawnRecord *)(gSpawnRecords + d->ids[i] * 0x1C);
        if (spawn->kind == 0x13) {
            createHelicopter(spawn);
            continue;
        }
        if (gPathNodes[d->node].type == 3) {
            task = createTask(walkInStartTask, 1, 0x164);
            if (task == NULL) {
                printf("Not enough tasks( Lift ).\n");
                return;
            }
            task->saved = gKindTasks[spawn->kind];
        } else {
            task = createTask(gKindTasks[spawn->kind], 1, 0x164);
            if (task == NULL) {
                printf("Not enough tasks.\n");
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
        obj->slot = addActor(obj);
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
        obj->rotVel.vx = 0;
        obj->rotVel.vy = 0;
        obj->rotVel.vz = 0;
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
        obj->waiting = 0;
        initAnim(&obj->anim);
        setAnim(&obj->anim, 8, 0, 0xA4, 4);
        setAnim(&obj->anim, gWalkAnims[obj->weapon], 0, 0xA4, 4);
        if (spawn->look >= 4 && spawn->look < 9) {
            obj->female = 1;
        } else {
            obj->female = 0;
        }
        e = &gLooks[spawn->look];
        obj->anim.headTex = e->headTex;
        obj->anim.shirtTex = e->shirtTex;
        obj->anim.legsTex = e->legsTex;
        obj->anim.shoesTex = e->shoesTex;
        obj->anim.overlayTex = e->overlayTex;
        obj->anim.bodyType = e->bodyType;
        obj->anim.unk2E = 0;
        switch (obj->kind) {
        case 0:
            gPlayerTask.task = task;
            obj->health = gGameState.status.health;
            obj->weapon = gGameState.status.weapon;
            obj->ammo = gGameState.status.ammo;
            obj->armour = gGameState.status.armour;
            obj->grenades[0] = gGameState.status.grenades[0];
            obj->grenades[1] = gGameState.status.grenades[1];
            obj->grenades[2] = gGameState.status.grenades[2];
            break;
        case 6:
        case 12:
        case 15:
        case 16:
        case 17:
            gBossTask = task;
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

s16 addActor(Actor *obj) {
    s16 i;

    for (i = 0; i < 0x80; i++) {
        if (gActors[i] == 0) {
            gActors[i] = obj;
            return i;
        }
    }
    return -1;
}

void removeActor(Actor *obj, s16 killed) {
    s32 params[6];

    if (obj->slot != -1) {
        gActors[obj->slot] = NULL;
    }
    switch (obj->kind) {
    case 13:
        break;
    case 4:
        gActorCount--;
        gHostagesLeft--;
        if (killed) {
            gFloorHostagesKilled++;
        } else {
            gFloorHostagesFreed++;
        }
        if (gHostagesLeft == 0 && gBonusLevel != 0 && gHostagesFreed == 0) {
            if (killed) {
                params[0] = 0x33;
                params[1] = 0x3FFF;
                params[2] = 0;
                params[3] = 0x400;
                params[4] = 0;
                params[5] = 1;
                params[3] = gCheatVoicePitch + 0x400;
                playSound(params);
            }
            gEvents[6] = -1;
        }
        break;
    case 18:
        gHostageAimersLeft--;
        gHostageAimersKilled++;
    default:
        gActorCount--;
        gEnemiesLeft--;
        gEnemiesKilled++;
        if (gEnemiesLeft == 0 && gBonusLevel == 0) {
            params[0] = 0x33;
            params[1] = 0x3FFF;
            params[2] = 0;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 1;
            params[3] = gCheatVoicePitch + 0x400;
            playSound(params);
            gEvents[6] = -1;
        }
        break;
    }
}

void spawnNowTask(void) {
    spawnGroup();
    removeCurrentTask();
}

void spawnNowTask2(void) {
    spawnGroup();
    removeCurrentTask();
}

typedef struct {
    s16 v[20];
} KindLooks;

void walkInTask(void) {
    s32 c;
    s32 sn;
    Actor *obj = (Actor *)gCurTask->vals;
    SVECTOR *sub = (SVECTOR *)&obj->plan.args[0];
    SVECTOR *pt = sub;
    Anim part;
    SVECTOR pos;
    KindLooks tbl = {{0, 0, 0, 0, 0, 0, 10, 0, 0, 0, 0, 0, 11, 0, 0, 12, 13, 14}};
    CharacterLook *e;
    u32 *ot;
    s32 tmp;
    s32 dist;
    s16 a;
    s16 r;
    s16 j;

    dist = getPathPos(&pos, obj);
    a = angleXZ(&pos, &obj->pos) & 0xFFF;
    obj->targetRot.vy = a;
    obj->rot.vy = stepAngleTowards(obj->rot.vy, a, 0x80) & 0xFFF;
    if (obj->rot.vy == obj->targetRot.vy) {
        obj->localVel.vx = easeStep(obj->pos.vx, pos.vx);
        obj->localVel.vz = easeStep(obj->pos.vz, pos.vz);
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
    updateActorCell(obj);
    obj->box.power = 0;
    obj->box.passive = 0;
    collideStatic(&obj->box);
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
    obj->pos.vy = getFloorHeight(obj, &tmp, &tmp);
    if (obj->kind == 13) {
        pt->vx = obj->pos.vx;
        pt->vy = obj->pos.vy;
        pt->vz = obj->pos.vz;
        drawModel((ModelInst *)pt, 1);
    } else {
        drawActor(obj);
    }
    switch (obj->kind) {
    case 6:
    case 12:
    case 15:
    case 16:
    case 17:
        copyAnim(&obj->anim, &part);
        e = &gLooks[tbl.v[obj->kind]];
        part.headTex = e->headTex;
        part.shirtTex = e->shirtTex;
        part.legsTex = e->legsTex;
        part.shoesTex = e->shoesTex;
        part.overlayTex = e->overlayTex;
        part.bodyType = e->bodyType;
        for (j = 0; j < 5; j++) {
            s32 sx = (gSinTable[(j << 9) & 0xFFF] * 3) >> 5;
            s32 sz = (gSinTable[((j << 9) + 0x400) & 0xFFF] * 3) >> 5;
            pos.vx = sx + obj->pos.vx;
            pos.vy = obj->pos.vy;
            pos.vz = sz + obj->pos.vz;
            if (drawCharacter(&pos, &obj->rot, 0xFFF, 0, &part) == 9 && gOtz >= 9) {
                ot = &gCurOt[gOtz];
                if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                    AddPrims(ot, gBodyOt + 0x14, gBodyOt);
                }
            }
        }
        break;
    case 1:
        copyAnim(&obj->anim, &part);
        e = &gLooks[sub->vy];
        part.headTex = e->headTex;
        part.shirtTex = e->shirtTex;
        part.legsTex = e->legsTex;
        part.shoesTex = e->shoesTex;
        part.overlayTex = e->overlayTex;
        part.bodyType = e->bodyType;
        r = obj->rot.vy;
        sn = gSinTable[r];
        c = gSinTable[(r + 0x400) & 0xFFF];
        gTempPos.vx = (-(sn << 9) >> 12) + obj->pos.vx;
        gTempPos.vy = obj->pos.vy;
        gTempPos.vz = ((c << 9) >> 12) + obj->pos.vz;
        if (drawCharacter(&gTempPos, &obj->rot, 0xFFF, 0, &part) == 9) {
            ot = &gCurOt[gOtz];
            if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                AddPrims(ot, gBodyOt + 0x14, gBodyOt);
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
        obj->toNode = nextPathNode(obj->toNode, obj->goalNode);
        obj->stuckTime = getPathStep(obj->fromNode, obj->toNode, obj->pathSpeed);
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


void walkInStartTask(void) {
    Actor *obj = (Actor *)gCurTask->vals;
    ModelInst *m = &obj->plan.model;
    s32 d, e;

    obj->toNode = obj->goalNode = randomLink(obj->fromNode);
    getPathNodePos(obj->fromNode, &gTempPos);
    getPathNodePos(obj->toNode, &gTempPos2);
    d = distanceXZ(&gTempPos, &gTempPos2);
    e = distanceXZ(&obj->pos, &gTempPos2);
    obj->pathPos = (d < e ? 0x200000 : 0x400000) / d;
    obj->stuckTime = getPathStep(obj->fromNode, obj->toNode, 0x40);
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
        m->data = gModels[38];
        obj->pathPos = 0;
    }
    gCurTask->func = walkInTask;
}

void widenBox(Actor *obj) {
    obj->box.w = stepTowards(obj->box.w, 200, 2);
    obj->box.d = stepTowards(obj->box.d, 200, 2);
}
