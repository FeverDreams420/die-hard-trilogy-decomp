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
#include "dh1/gfx/gte.h"
#include "dh1/gfx/model.h"
#include "dh1/level/bomb.h"
#include "dh1/level/collision.h"
#include "dh1/level/level_load.h"
#include "dh1/level/path.h"
#include "dh1/main.h"
#include "dh1/object/breakable.h"
#include "dh1/object/item.h"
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
    u8 *model;
} gModel37;
extern u16 gShakeAngles[];
void noiseTask(void);

s16 drawCharacter(void *obj, void *model, s16 fade, s32 shadow, Anim *animp);
void createDebris();
void dropItem(SVECTOR *pos, SVECTOR *rot, s16 type);

void createNoiseList(void) {
    struct Task *task;
    NoiseList *p;
    s16 i;

    task = createTask(noiseTask, 1, 0xF2);
    if (task != NULL) {
        gNoiseTask = task;
        p = gNoiseTask->vals;
        for (i = 0; i < 20; i++) {
            p->pos[i].vx = 0;
            p->pos[i].vy = 0;
            p->pos[i].vz = 0;
            p->loudness[i] = 0;
            p->timer[i] = 0;
        }
        p->count = 0;
    }
}

void noiseTask(void) {
    NoiseList *d = (NoiseList *)gCurTask->vals;
    s16 i;
    int unused[4];

    for (i = 0; i < 20; i++) {
        if (d->timer[i] != 0) {
            if (--d->timer[i] == 0) {
                d->count--;
            }
        }
    }
}

void addNoise(SVECTOR *v, s16 loudness) {
    NoiseList *p = gNoiseTask->vals;
    s16 i;

    if (p->count == 20) {
        return;
    }
    for (i = 0; i < 20; i++) {
        if (p->timer[i] == 0) {
            p->pos[i].vx = v->vx;
            p->pos[i].vy = v->vy;
            p->pos[i].vz = v->vz;
            p->loudness[i] = loudness;
            p->timer[i] = 3;
            p->count++;
            return;
        }
    }
}

s16 findNoise(SVECTOR *from, s16 range) {
    NoiseList *p = gNoiseTask->vals;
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
        d = distanceXZ(from, &p->pos[i]) - p->loudness[i];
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
} CellSteps;


void initLift(LevelObject *p, s16 type, u16 flags) {
    CellSteps off = {{{512, -512}, {1024, 1024}, {-512, 512}, {-1024, -1024}}};
    s16 open = type - 0x3C;
    LevelObject *q;
    LiftDoors *w;
    s16 dx, dz, a, b;
    s16 i;
    s16 side;
    s16 *s0;
    s16 *s1;

    p[1].type = 0xFFFF;
    p->rot.vy = 0x800 - ((flags << 6) & 0xC00);
    w = &p->part.lift;
    q = p + 1;
    p->pos.vx = (p->pos.vx & ~0x1FF) + 0x100;
    p->pos.vz = (p->pos.vz & ~0x1FF) + 0x100;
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
    p->box.w = a;
    p->box.h = 0x800;
    p->box.d = b;
    p->box.rot.vy = 0;
    p->box.x = p->pos.vx - dx;
    p->box.y = p->pos.vy;
    p->box.z = p->pos.vz - dz;
    q->box.x = dx + p->pos.vx;
    q->box.y = p->pos.vy;
    q->box.z = dz + p->pos.vz;
    q->box.w = a;
    q->box.h = 0x800;
    q->box.d = b;
    q->box.rot.vy = 0;
    for (i = 0; i < gPathNodeCount; i++) {
        if (gPathNodes[i].type == 3 && gPathNodes[i].id == (s16)(flags & 0xF)) {
            gPathNodes[i].liftYaw = p->rot.vy;
            if (open) {
                gPathNodes[i].liftModel = 1;
            } else {
                gPathNodes[i].liftModel = 0;
            }
            gPathNodes[i].x = p->pos.vx;
            gPathNodes[i].liftY = p->pos.vy;
            gPathNodes[i].z = p->pos.vz;
            gPathNodes[i].object = p - gLevelObjects;
            break;
        }
    }
    w->bothSides = open;
    side = (flags >> 4) & 3;
    w->side = side;
    w->width = 0x1F;
    w->passable = 0;
    w->corner[0].vx = w->corner[1].vx = p->pos.vx + off.v[side][0];
    w->corner[0].vz = w->corner[1].vz = p->pos.vz + off.v[(side - 1) & 3][0];
    w->corner[2].vx = w->corner[3].vx = p->pos.vx + off.v[side][1];
    w->corner[2].vz = w->corner[3].vz = p->pos.vz + off.v[(side - 1) & 3][1];
    w->corner[0].vy = w->corner[2].vy = p->pos.vy + 0x500;
    w->corner[1].vy = w->corner[3].vy = p->pos.vy;
    side = (side + 2) & 3;
    w->corner[4].vx = w->corner[5].vx = p->pos.vx + off.v[side][0];
    w->corner[4].vz = w->corner[5].vz = p->pos.vz + off.v[(side - 1) & 3][0];
    w->corner[6].vx = w->corner[7].vx = p->pos.vx + off.v[side][1];
    w->corner[6].vz = w->corner[7].vz = p->pos.vz + off.v[(side - 1) & 3][1];
    w->corner[4].vy = w->corner[6].vy = p->pos.vy + 0x500;
    w->corner[5].vy = w->corner[7].vy = p->pos.vy;
    if (gReuseLevel == 0) {
        gLevelObjectIndex++;
        gLevelObjectCount++;
    }
}

void updateLiftDoors(s32 cellX, s32 cellZ, GridCell *self) {
    LevelObject *obj = &gLevelObjects[self->object];
    LiftDoors *wall = &obj->part.lift;
    SVECTOR a;
    SVECTOR b;
    ModelFace f;
    s16 w;
    s16 dx;
    s16 dz;

    if (obj->part.lift.passable == 0) {
        addDynamicCollider(&obj->box);
        addDynamicCollider(&obj[1].box);
    }
    f.v[1] = &b;
    f.v[2] = &a;
    f.tex = TEX_LIFT_FRAME * sizeof(PackedTex);
    f.flags = 0x300;
    a.vy = wall->corner[0].vy;
    b.vy = wall->corner[1].vy;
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
    a.vx = b.vx = dx + wall->corner[0].vx;
    a.vz = b.vz = dz + wall->corner[0].vz;
    f.v[0] = &wall->corner[1];
    f.v[3] = &wall->corner[0];
    if (self->distant == 0) {
        drawNearPanel((Face *)&f);
    } else {
        drawFarPanel((Face *)&f);
    }
    a.vx = b.vx = wall->corner[2].vx - dx;
    a.vz = b.vz = wall->corner[2].vz - dz;
    f.v[0] = &wall->corner[3];
    f.v[3] = &wall->corner[2];
    if (self->distant == 0) {
        drawNearPanel((Face *)&f);
    } else {
        drawFarPanel((Face *)&f);
    }
    if (wall->bothSides != 0) {
        a.vx = b.vx = wall->corner[4].vx - dx;
        a.vz = b.vz = wall->corner[4].vz - dz;
        f.v[0] = &wall->corner[5];
        f.v[3] = &wall->corner[4];
        if (self->distant == 0) {
            drawNearPanel((Face *)&f);
        } else {
            drawFarPanel((Face *)&f);
        }
        a.vx = b.vx = dx + wall->corner[6].vx;
        a.vz = b.vz = dz + wall->corner[6].vz;
        f.v[0] = &wall->corner[7];
        f.v[3] = &wall->corner[6];
        if (self->distant == 0) {
            drawNearPanel((Face *)&f);
        } else {
            drawFarPanel((Face *)&f);
        }
    }
}

typedef struct {
    s16 v[21];
} KindLooks;

void drawLiftGroup(SpawnGroup *d) {
    s32 c;
    Anim part;
    SVECTOR pos;
    KindLooks tbl = {{0, 0, 0, 0, 0, 0, 10, 0, 0, 0, 0, 0, 11, 0, 0, 12, 13, 14}};
    SpawnRecord *spawn;
    CharacterLook *e;
    u32 *ot;
    s32 r;
    s16 a;
    s16 i;
    s16 j;
    s32 sn;
    s32 cs;

    part.flags = 0;
    part.id = 0;
    part.time = 1;
    part.blendState = 0;
    part.unk2A = 0xDAC;
    part.blendStep = 0x1000;
    part.id = 4;
    part.limbWidth = 100;
    part.noBlend = 0;
    part.headTurn = 0;
    for (i = 0; i < d->count; i++) {
        spawn = (SpawnRecord *)(gSpawnRecords + d->ids[i] * 0x1C);
        e = &gLooks[spawn->look];
        a = spawn->weapon - 1;
        if (a < 0) {
            a = 0;
        }
        part.headTex = e->headTex;
        part.shirtTex = e->shirtTex;
        part.legsTex = e->legsTex;
        part.shoesTex = e->shoesTex;
        part.overlayTex = e->overlayTex;
        part.bodyType = e->bodyType;
        part.unk2E = 0;
        part.id = gStandAnims[a];
        d->pos[i].vy = d->body[0].pos.vy;
        if (spawn->kind == 13 || spawn->kind == 14) {
            d->body[1].pos.vy = d->body[0].pos.vy;
            drawModel((ModelInst *)&d->body[1], 1);
        } else if (drawCharacter(&d->pos[i], &d->rot[i], 0xFFF, 0, &part) == 9 && gOtz >= 9) {
            if (gDrawSkeletons != 0) {
                drawSkeleton(&d->pos[i], &d->rot[i], spawn->kind);
            } else {
                ot = &gCurOt[gOtz];
                if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                    AddPrims(ot, gBodyOt + 0x14, gBodyOt);
                }
            }
        }
        switch (spawn->kind) {
        case 6:
        case 12:
        case 15:
        case 16:
        case 17:
            e = &gLooks[tbl.v[spawn->kind]];
            part.headTex = e->headTex;
            part.shirtTex = e->shirtTex;
            part.legsTex = e->legsTex;
            part.shoesTex = e->shoesTex;
            part.overlayTex = e->overlayTex;
            part.bodyType = e->bodyType;
            for (j = 0; j < 5; j++) {
                c = gSinTable[((j << 9) + 0x400) & 0xFFF];
                pos.vx = ((gSinTable[(j << 9) & 0xFFF] * 3) >> 5) + d->pos[0].vx;
                pos.vy = d->body[0].pos.vy;
                pos.vz = ((c * 3) >> 5) + d->pos[0].vz;
                if (drawCharacter(&pos, &d->rot[0], 0xFFF, 0, &part) == 9) {
                    ot = &gCurOt[gOtz];
                    if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                        AddPrims(ot, gBodyOt + 0x14, gBodyOt);
                    }
                }
            }
            break;
        case 1:
            e = &gLooks[spawn->args[1]];
            part.headTex = e->headTex;
            part.shirtTex = e->shirtTex;
            part.legsTex = e->legsTex;
            part.shoesTex = e->shoesTex;
            part.overlayTex = e->overlayTex;
            part.bodyType = e->bodyType;
            r = d->rot[i].vy;
            sn = gSinTable[r];
            cs = gSinTable[(r + 0x400) & 0xFFF];
            pos.vx = (-(sn << 9) >> 12) + d->pos[i].vx;
            pos.vy = d->body[0].pos.vy;
            pos.vz = ((cs << 9) >> 12) + d->pos[i].vz;
            if (drawCharacter(&pos, &d->rot[0], 0xFFF, 0, &part) == 9) {
                ot = &gCurOt[gOtz];
                if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                    AddPrims(ot, gBodyOt + 0x14, gBodyOt);
                }
            }
            break;
        }
    }
}

void addExitDots(SpawnGroup *p, s16 color) {
    SVECTOR v;
    s16 a;
    s16 r;
    s32 dx, dz;

    addRadarDot(&p->center, color);
    for (a = 0; a < 0x1000; a += 0x80) {
        r = p->radius;
        dx = gSinTable[a & 0xFFF] * r;
        dz = gSinTable[(a + 0x400) & 0xFFF] * r;
        v.vx = (dx >> 12) + p->center.vx;
        v.vy = p->center.vy;
        v.vz = p->center.vz - (dz >> 12);
        addRadarDot(&v, (p->radius >> 7) + 7);
    }
}

void liftTask(void) {
    SpawnGroup *d = (SpawnGroup *)gCurTask->vals;
    Actor *player;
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
    SetRotMatrix(&gViewMatrix);
    SetTransMatrix(&gViewMatrix);
    gOtz = RotTransPers((SVECTOR *)d, &xy, (s32 *)&gGteP, &gGteFlag) >> 1;
    gCurOt -= 30;
    if (gOtz > gFogStart) {
        drawModel((ModelInst *)&d->body[0], 1);
    } else {
        drawModel((ModelInst *)&d->body[0], 0);
    }
    gCurOt += 30;
    PopMatrix();
    d->radius = (d->radius + 0x80) & 0x7FF;
    switch (d->state) {
    case 0:
        drawLiftGroup(d);
        d->body[0].pos.vy = d->floorY + d->height;
        d->height += d->speed;
        vol = lerp12(0x400, 0x480, d->height < 0 ? -d->height : d->height);
        vpan = getSoundPan(&d->body[0].pos);
        pan = getSoundVolume(&d->body[0].pos, 0x3FFF);
        setVoicePitch(d->voice, vol);
        setVoiceVolume(d->voice, pan, vpan);
        if (d->height == 0) {
            d->state++;
            d->doors->width = 0x1F;
            stopVoice(d->voice);
            params[0] = 0x17;
            params[1] = getSoundVolume(&d->body[0].pos, 0x3FFF);
            params[2] = getSoundPan(&d->body[0].pos) * 4;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            d->voice = playSound(params);
            params[0] = 0x18;
            params[1] = getSoundVolume(&d->body[0].pos, 0x3FFF);
            params[2] = getSoundPan(&d->body[0].pos) * 4;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            d->voice = playSound(params);
        }
        if (d->isExit != 0) {
            addExitDots(d, 6);
        }
        break;
    case 1:
        drawLiftGroup(d);
        d->body[0].pos.vy = d->floorY;
        d->doors->width--;
        d->height++;
        if (d->isExit != 0) {
            addExitDots(d, 6);
        }
        if (d->height == 0x20) {
            if (d->isExit == 0) {
                spawnGroup();
            } else {
                d->doors->passable = -1;
            }
            any = 0;
            d->state++;
            d->doors->width = 0;
            big = 0;
            for (i = 0; i < d->count; i++) {
                switch (gSpawnRecords[d->ids[i] * 0x1C]) {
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
            params[1] = getSoundVolume((SVECTOR *)d, 0x3FFF);
            params[2] = getSoundPan((SVECTOR *)d) * 4;
            params[3] = (s16)randRange(0x100) + 0x380;
            params[4] = 0;
            params[5] = 1;
            params[3] += gCheats.voicePitch;
            playSound(params);
        }
        break;
    case 2:
        if (d->isExit == 0) {
            if (++d->height >= 0x78) {
                d->height = 0;
                d->state++;
                params[0] = 0x18;
                params[1] = getSoundVolume(&d->body[0].pos, 0x3FFF);
                params[2] = getSoundPan(&d->body[0].pos) * 4;
                params[3] = 0x400;
                params[4] = 0;
                params[5] = 0;
                d->voice = playSound(params);
            }
            break;
        }
        addExitDots(d, 4);
        drawLiftGroup(d);
        if (gLevelDone == 0) {
            if (gPlayerTask.task != NULL) {
                player = (Actor *)gPlayerTask.task->vals;
                xy = distanceXZ(&player->pos, (SVECTOR *)d);
                if ((u32)xy < 0x200) {
                    params[0] = 0x28;
                    params[1] = 0x3FFF;
                    params[2] = 0;
                    params[3] = 0x400;
                    params[4] = 0;
                    params[5] = 1;
                    params[3] += gCheats.voicePitch;
                    d->voice = playSound(params);
                    d->height = 0;
                    d->ids[1] = 0;
                    d->state++;
                    d->count++;
                    d->pos[1].vx = player->pos.vx;
                    d->pos[1].vy = player->pos.vy;
                    d->pos[1].vz = player->pos.vz;
                    d->rot[1].vx = 0;
                    d->rot[1].vy = player->rot.vy;
                    d->rot[1].vz = 0;
                    gGameState.status.weapon = player->weapon;
                    gGameState.status.health = player->health;
                    gGameState.status.ammo = player->ammo;
                    gGameState.status.armour = player->armour;
                    gGameState.status.grenades[0] = player->grenades[0];
                    gGameState.status.grenades[1] = player->grenades[1];
                    self = gCurTask;
                    gGameState.status.grenades[2] = player->grenades[2];
                    gCurTask = gPlayerTask.task;
                    removeCurrentTask();
                    gCurTask = self;
                    gPlayerTask.task = NULL;
                    gCameraFollows = 0;
                    gLevelDone = -1;
                }
            }
        } else if ((++d->height & 0xF) == 3) {
            d->center.vy += 0x400;
            createSmokePuff((SVECTOR *)d, 0, 0);
            d->center.vy -= 0x400;
        }
        break;
    case 3:
        if (d->isExit != 0) {
            drawLiftGroup(d);
        }
        d->doors->width++;
        if (++d->height == 0x20) {
            d->state++;
            d->doors->width = 0x1F;
            params[0] = 0x16;
            params[1] = getSoundVolume(&d->body[0].pos, 0x3FFF);
            params[2] = getSoundPan(&d->body[0].pos) * 4;
            params[3] = 0x200;
            params[4] = 0;
            params[5] = 0;
            d->voice = playSound(params);
        }
        break;
    case 4:
        vol = lerp12(0x400, 0x480, d->height < 0 ? -d->height : d->height);
        vpan = getSoundPan(&d->body[0].pos);
        pan = getSoundVolume(&d->body[0].pos, 0x3FFF);
        setVoicePitch(d->voice, vol);
        setVoiceVolume(d->voice, pan, vpan);
        if (d->isExit != 0) {
            drawLiftGroup(d);
        }
        d->body[0].pos.vy = d->floorY + d->height;
        d->height -= d->speed;
        if (d->height == d->startHeight) {
            stopVoice(d->voice);
            d->state = 0;
            gPathNodes[d->node].liftBusy = 0;
            removeCurrentTask();
            gLiftsMoving--;
        }
        break;
    }
}

typedef struct {
    s16 v[5];
} ModelIds;

void initPickup(LevelObject *obj, s16 type, s16 flags) {
    ModelIds models = {{32, 33, 34, 35, 36}};

    obj->rot.vx = 0;
    obj->rot.vy = randRange(0x1000);
    obj->rot.vz = 0;
    obj->scale.vx = 0x1000;
    obj->scale.vy = 0x1000;
    obj->scale.vz = 0x1000;
    obj->box.w = 0x100;
    obj->box.h = 0x200;
    obj->box.d = 0x100;
    obj->box.x = obj->pos.vx;
    obj->box.y = obj->pos.vy;
    obj->box.z = obj->pos.vz;
    obj->box.rot.vy = obj->rot.vy;
    obj->model = gModels[models.v[type - 66]];
    obj->part.pickup.item = flags & 0x1F;
    obj->part.pickup.event = flags >> 5;
    obj->part.pickup.model = models.v[type - 66];
}

extern void dropItem();

void updatePickup(s32 cellX, s32 cellZ, GridCell *self) {
    LevelObject *obj = &gLevelObjects[self->object];
    SVECTOR *target;

    if (obj->active != 0) {
        obj->box.rot.vy = obj->rot.vy = (obj->rot.vy + 0x10) & 0xFFF;
        drawModel((ModelInst *)obj, 1);
        if (gPlayerTask.task != NULL) {
            target = (SVECTOR *)gPlayerTask.task->vals;
            if (distanceXZ((SVECTOR *)obj, target) < 0x180 && target->vy - obj->pos.vy < 0x200) {
                shatterModel((ModelInst *)obj, 0x50);
                dropItem(obj, &obj->rot.vx, obj->part.pickup.item);
                if (obj->part.pickup.event != 0) {
                    gPickupEvents[obj->part.pickup.event] = -1;
                }
                obj->active = 0;
            }
        }
    }
}

void initDebrisSource(LevelObject *obj) {
    obj->rot.vx = 0;
    obj->pos.vx = (obj->pos.vx & ~0x1FF) + 0x100;
    obj->pos.vz = (obj->pos.vz & ~0x1FF) + 0x100;
    obj->rot.vy = randRange(0x1000);
    obj->rot.vz = 0;
    obj->scale.vx = 0x1000;
    obj->scale.vy = 0x1000;
    obj->scale.vz = 0x1000;
    obj->model = gModel37.model;
    obj->part.timer = 1;
}

void updateDebrisSource(s32 cellX, s32 cellZ, GridCell *self) {
    LevelObject *obj = &gLevelObjects[self->object];

    if (--obj->part.timer <= 0) {
        obj->rot.vy += 0x20;
        createDebris(obj, &obj->rot.vx, 0x25, 0, 0x40, 0, 0x1000, 0x10, (s16)randRange(0x200));
        obj->part.timer = 10;
    }
}

void placePickupTask(void) {
    Actor *src = (Actor *)gCurTask->vals;
    LevelObject *obj;
    GridCell *cell;
    s16 gx, gz;

    gx = (src->pos.vx >> 9) + gGrid.x;
    gz = (src->pos.vz >> 9) + gGrid.z;
    cell = gGrid.cells + gGrid.w * gz + gx;
    cell->handler = updatePickup;
    cell->object = gLevelObjectCount;
    obj = &gLevelObjects[gLevelObjectCount];
    obj->active = -1;
    obj->pos.vx = src->pos.vx;
    obj->pos.vy = src->pos.vy;
    obj->pos.vz = src->pos.vz;
    obj->rot.vx = src->rot.vx;
    obj->rot.vy = src->startYaw;
    obj->rot.vz = src->rot.vz;
    obj->scale.vx = 0x1000;
    obj->scale.vy = 0x1000;
    obj->scale.vz = 0x1000;
    obj->model = gModels[38];
    obj->box.x = obj->pos.vx;
    obj->box.y = obj->pos.vy;
    obj->box.w = 0x100;
    obj->box.h = 0x200;
    obj->box.d = 0x100;
    obj->type = 0xFF00;
    obj->part.pickup.event = 0;
    obj->part.pickup.model = 0x26;
    obj->box.z = obj->pos.vz;
    obj->box.rot.vy = obj->rot.vy;
    obj->part.pickup.item = src->drop;
    gLevelObjectCount++;
    removeActor(src, -1);
    removeCurrentTask();
}

void removePlacedPickups(void) {
    s16 i;
    s16 count;
    LevelObject *obj;
    GridCell *cell;
    s16 col;
    s16 row;

    count = 0;
    for (i = 0; i < gLevelObjectCount; i++) {
        obj = &gLevelObjects[i];
        if (obj->type == 0xFF00) {
            col = (obj->pos.vx >> 9) + gGrid.x;
            row = (obj->pos.vz >> 9) + gGrid.z;
            count++;
            cell = gGrid.cells + gGrid.w * row + col;
            cell->handler = 0;
            cell->object = 0;
            obj->active = 0;
        }
    }
    gLevelObjectCount -= count;
}

typedef struct {
    s16 model;
    s16 shedModel;
    s16 frames;
    s16 height;
} ShedDef;

extern ShedDef gShedDefs[];

void initShedObject(LevelObject *obj, s16 type) {
    s16 idx = type - 72;
    s16 model = gShedDefs[idx].model;
    s16 animModel = gShedDefs[idx].shedModel;
    ShedFaces *anim;
    s16 i;

    obj->rot.vz = 0;
    obj->rot.vy = 0;
    obj->rot.vx = 0;
    obj->scale.vz = 0x1000;
    obj->scale.vy = 0x1000;
    obj->scale.vx = 0x1000;
    obj->model = gModels[model];
    obj->box.x = obj->pos.vx;
    obj->box.y = obj->pos.vy;
    obj->box.w = 0x80;
    obj->box.z = obj->pos.vz;
    obj->box.h = gShedDefs[idx].height;
    obj->box.d = 0x80;
    obj->box.damage = 0;
    obj->part.shed.timer = 0;
    obj->part.shed.shake = 0;
    anim = &obj->part.shed;
    if (animModel != -1) {
        anim->model = gModels[animModel];
        anim->left = anim->count = gShedDefs[idx].frames;
        anim->hasFaces = -1;
        for (i = 0; i < anim->count; i++) {
            anim->used[i] = 1;
        }
    } else {
        anim->hasFaces = 0;
        anim->count = 0;
        anim->timer = 0;
        anim->left = 0;
    }
}

void updateShedObject(s32 cellX, s32 cellZ, GridCell *self) {
    LevelObject *obj = &gLevelObjects[self->object];
    ShedFaces *faces = &(obj)->part.shed;
    ModelFace *f;
    s32 params[6];
    s16 i;

    if (obj->active == 0) {
        return;
    }
    if (obj->box.damage != 0) {
        shedFace(obj);
        if (gCheatNoisyObjects != 0) {
            params[0] = 0x2B;
            params[1] = getSoundVolume((SVECTOR *)obj, 0x3FFF);
            params[2] = getSoundPan((SVECTOR *)obj) * 4;
            params[3] = 0x500;
            params[4] = 0;
            params[5] = 0;
            playSound(params);
        }
    }
    obj->box.damage = 0;
    obj->box.rot.vy = obj->rot.vy;
    addDynamicCollider(&obj->box);
    drawModel((ModelInst *)obj, 1);
    if (faces->shake != 0) {
        obj->rot.vx = gShakeAngles[faces->shake];
        obj->rot.vy += 0x10;
        faces->shake--;
    }
    if (faces->left == 0) {
        return;
    }
    if (faces->timer != 0) {
        faces->timer--;
    }
    SetRotMatrix(&gTempMatrix);
    SetTransMatrix(&gTempMatrix);
    f = ((Model *)faces->model)->faces;
    for (i = 0; i < faces->count; i++, f++) {
        if (faces->used[i] != 0) {
            gFarFaceFuncs[f->flags & 0x1F](f);
        }
    }
    SetRotMatrix(&gViewMatrix);
    SetTransMatrix(&gViewMatrix);
}

void initLamp(LevelObject *obj, s16 type, s16 flags) {
    s16 idx;
    s16 on;
    s16 dir;
    Lamp *glow;

    obj->pos.vy = (flags & 0x3F) << 6;
    on = flags & 0x80;
    dir = (flags & 0xC0) << 4;
    idx = type - 0x30;
    glow = &obj->part.lamp;
    obj->pos.vy += gLevelFloorY[gLevel];
    obj->rot.vz = 0;
    obj->rot.vy = 0;
    obj->rot.vx = 0;
    obj->scale.vz = 0x1000;
    obj->scale.vy = 0x1000;
    obj->scale.vx = 0x1000;
    obj->model = gModels[idx];
    obj->box.x = obj->pos.vx;
    obj->box.y = obj->pos.vy - 0x180;
    obj->box.z = obj->pos.vz;
    obj->box.damage = 0;
    obj->box.rot.vy = 0;
    obj->box.w = 0x60;
    obj->box.h = 0x800;
    obj->box.d = 0x60;
    obj->part.lamp.phase = randRange(0x1000);
    obj->part.lamp.size = 0x2FD4;
    if (idx == 11) {
        obj->part.lamp.flicker = -1;
    } else {
        obj->part.lamp.flicker = 0;
    }
    glow->state = 0;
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
        glow->size = 0x4000;
        obj->model = gModels[62];
        obj->rot.vy = dir;
        glow->state = 999;
        break;
    case 43:
        glow->r = 0x10;
        glow->g = 0x40;
        glow->b = 0x10;
        glow->size = 0x4000;
        obj->model = gModels[63];
        obj->rot.vy = dir;
        glow->state = 999;
        break;
    case 44:
        glow->r = 0x40;
        glow->g = 0x10;
        glow->b = 0x10;
        glow->size = 0x4000;
        obj->model = gModels[64];
        obj->rot.vy = dir;
        glow->state = 999;
        break;
    }
}

extern u8 *gSpinnerModels[];
extern u8 *gSolidPropModels[];

extern PackedTex *gTexInfo;

void updateLamp(s32 cellX, s32 cellZ, GridCell *self) {
    LevelObject *obj = &gLevelObjects[self->object];
    Lamp *q = (Lamp *)&obj->part.lamp.phase;
    HalfUvFT4Tp *prim;
    SVECTOR v;
    SVECTOR p;
    s16 sxy[2];
    PackedTex *tex;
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
    switch (obj->part.lamp.state) {
    case 0:
        break;
    case 1:
        obj->rot.vx += q->swingX;
        if (obj->rot.vx >= 0) {
            q->swingX -= 5;
            obj->rot.vx -= 4;
        } else {
            q->swingX += 5;
            obj->rot.vx += 4;
        }
        obj->rot.vz += q->swingZ;
        if (obj->rot.vz >= 0) {
            q->swingZ -= 5;
            obj->rot.vz -= 4;
        } else {
            q->swingZ += 5;
            obj->rot.vz += 4;
        }
        if ((obj->rot.vx < 0 ? -obj->rot.vx : obj->rot.vx) < 10 && (q->swingX < 0 ? -q->swingX : q->swingX) < 5 &&
            (obj->rot.vz < 0 ? -obj->rot.vz : obj->rot.vz) < 10 && (q->swingZ < 0 ? -q->swingZ : q->swingZ) < 5) {
            q->state++;
        }
        break;
    case 2:
        obj->box.damage = 0;
        obj->rot.vx = 0;
        obj->rot.vz = 0;
        obj->part.lamp.state = 0;
        break;
    case 999:
        v.vy = 0;
        break;
    }
    drawModel((ModelInst *)obj, 1);
    SetRotMatrix(&gTempMatrix);
    SetTransMatrix(&gTempMatrix);
    prim = gNextPrim;
    z = RotTransPers(&v, (s32 *)sxy, &gGteP, &gGteFlag) >> 1;
    gOtz = z - 20;
    if (gOtz > 8 && gOtz < 0x600) {
        r = q->r;
        g = q->g;
        b = q->b;
        if (q->flicker != 0) {
            k = randRange(0x200);
            m = (u16)q->size - 0x100;
            size = (s16)(k + m) / gOtz;
            g = lerp12(0x10, 0x40, (s16)randRange(0x1000));
        } else {
            size = q->size / gOtz;
        }
        if (gOtz > gFogStart) {
            c = (0x100 - (gOtz - gFogStart)) >> 1;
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
            p.vy = 0;
            p.vx = sxy[0];
            p.vz = sxy[1];
            a = -angleXZ(&v, &p) + 0x200;
            sn = (size * gSinTable[a & 0xFFF]) >> 12;
            cs = (size * gSinTable[(a + 0x400) & 0xFFF]) >> 12;
            prim->x0 = sxy[0] - cs;
            prim->y0 = sn + sxy[1];
            prim->x1 = sn + sxy[0];
            prim->y1 = cs + sxy[1];
            prim->x2 = sxy[0] - sn;
            prim->y2 = sxy[1] - cs;
            prim->x3 = cs + sxy[0];
            prim->y3 = sxy[1] - sn;
            tex = &gTexInfo[TEX_GLOW];
            *(u32 *)&prim->uv0 = *(u32 *)&tex->uv0;
            prim->uvt1 = *(u32 *)&tex->uv5;
            prim->uv2 = tex->uv2;
            u3 = tex->uv3;
            prim->code = 0x2C;
            setlen(prim, 9);
            prim->r0 = r;
            prim->g0 = g;
            prim->b0 = b;
            prim->uv3 = u3;
            prim->code = (prim->code & ~1) | 2;
            ot = &gCurOt[gOtz];
            if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                AddPrim(ot, prim);
            }
            prim++;
        }
    }
    gNextPrim = prim;
    q->phase += 0x10;
    SetRotMatrix(&gViewMatrix);
    SetTransMatrix(&gViewMatrix);
}

void initSpinner(LevelObject *obj, s16 idx, s32 angle) {
    s16 speed;
    s32 off;

    angle *= 64;
    obj->pos.vy = angle;
    off = gLevelFloorY[gLevel];
    obj->rot.vz = 0;
    obj->rot.vy = 0;
    obj->rot.vx = 0;
    obj->scale.vz = 0x1000;
    obj->scale.vy = 0x1000;
    obj->scale.vx = 0x1000;
    obj->pos.vy = angle + off;
    obj->model = gSpinnerModels[idx];
    speed = randRange(16) + 48;
    if ((s16)randRange(2)) {
        speed = -speed;
    }
    obj->part.spin = speed;
}

void updateSpinner(s32 cellX, s32 cellZ, GridCell *self) {
    LevelObject *obj = &gLevelObjects[self->object];

    obj->rot.vy = (obj->rot.vy + obj->part.spin) & 0xFFF;
    drawModel((ModelInst *)obj, 1);
}

void initTable(LevelObject *obj, s16 idx, s16 arg) {
    s16 models[5] = { 0x0C, 0x4E, 0x4F, 0x50, 0x51 };
    s16 angle = arg & 7;

    obj->rot.vy = angle << 9;
    obj->rot.vz = 0;
    obj->rot.vx = 0;
    obj->box.w = 0x80;
    obj->box.h = 0x190;
    obj->box.d = 0x280;
    obj->box.damage = 0;
    obj->scale.vz = 0x1000;
    obj->scale.vy = 0x1000;
    obj->scale.vx = 0x1000;
    obj->box.x = obj->pos.vx;
    obj->box.y = obj->pos.vy;
    obj->box.z = obj->pos.vz;
    obj->box.rot.vy = obj->rot.vy;
    obj->model = gModels[models[arg >> 3]];
    obj->part.table.model = models[arg >> 3];
    obj->part.table.state = 0;
    obj->part.table.homeY = obj->pos.vy;
    obj->part.table.homeX = obj->pos.vx;
    obj->part.table.homeZ = obj->pos.vz;
    obj->part.table.dir = angle;
    obj->part.table.bounces = 2;
    obj->part.table.wrecked = 0;
}

typedef struct {
    s16 dx, dz, ang;
} TableTip;
extern TableTip gTableTips[][4];

void updateTable(s32 cellX, s32 cellZ, GridCell *self) {
    LevelObject *obj = &gLevelObjects[self->object];
    Table *sub = &obj->part.table;
    s32 params[6];
    SVECTOR unused;
    s32 i;
    s16 a;
    s32 x;

    if (obj->active == 0) {
        return;
    }
    obj->box.push.vx = 0;
    obj->box.push.vy = 0;
    obj->box.push.vz = 0;
    drawModel((ModelInst *)obj, 1);
    if (obj->box.damage < 0) {
        obj->box.damage = 0;
    }
    switch (sub->state) {
    case 0:
        if (obj->box.damage == 0) {
            break;
        }
        if (obj->box.damage >= 3) {
            createExplosion((SVECTOR *)obj);
            params[0] = (s16)randRange(2) + 16;
            params[1] = getSoundVolume((SVECTOR *)obj, 0x3FFF);
            params[2] = getSoundPan((SVECTOR *)obj) * 4;
            params[3] = -1;
            params[4] = 0;
            params[5] = 0;
            playSound(params);
            gCameraShake += 10;
            addNoise((SVECTOR *)obj, 0x1200);
            if (sub->wrecked != 0) {
                shatterModel((ModelInst *)obj, 100);
                obj->active = 0;
                break;
            }
            createDebris(obj, &obj->rot.vx, sub->model, 0, 0x40, 0, 0x1000, 0x20, 0);
            obj->model = gModel37.model;
            obj->scale.vz = 0x4000;
            obj->scale.vy = 0x4000;
            obj->scale.vx = 0x4000;
            obj->part.table.wrecked = 1;
            if ((s16)randRange(2) == 0) {
                break;
            }
        }
        sub->progress = 0x80;
        sub->speed = 0x80;
        sub->state++;
        x = gShots[obj->box.attacker].vel.vx;
        a = x < 0;
        i = a;
        if (gShots[obj->box.attacker].vel.vz < 0) {
            i = a | 2;
        }
        sub->tippedX = sub->homeX + gTableTips[sub->dir & 3][i].dx;
        sub->tippedZ = sub->homeZ + gTableTips[sub->dir & 3][i].dz;
        if (sub->dir >= 4) {
            sub->tilt = -gTableTips[sub->dir & 3][i].ang;
        } else {
            sub->tilt = gTableTips[sub->dir & 3][i].ang;
        }
        obj->rot.vz = lerp12(0, sub->tilt, sub->progress);
        a = sub->homeY;
        obj->pos.vy = lerp12(a, a + 0x80, sub->progress);
        obj->box.x = lerp12(sub->homeX, sub->tippedX, sub->progress);
        obj->box.z = lerp12(sub->homeZ, sub->tippedZ, sub->progress);
        obj->box.w = lerp12(0x80, 200, sub->progress);
        obj->box.h = lerp12(400, 0x100, sub->progress);
        break;
    case 1:
        sub->progress += sub->speed;
        sub->speed += 30;
        if (sub->progress >= 0x1000) {
            sub->progress = 0x1000;
            sub->speed = -(sub->speed >> 2);
            sub->bounces--;
        }
        obj->rot.vz = lerp12(0, sub->tilt, sub->progress);
        a = sub->homeY;
        obj->pos.vy = lerp12(a, a + 0x80, sub->progress);
        obj->box.x = lerp12(sub->homeX, sub->tippedX, sub->progress);
        obj->box.z = lerp12(sub->homeZ, sub->tippedZ, sub->progress);
        obj->box.w = lerp12(0x80, 200, sub->progress);
        obj->box.h = lerp12(400, 0x100, sub->progress);
        if (sub->bounces == 0) {
            obj->box.damage = 0;
            sub->state++;
        }
        break;
    case 2:
        if (obj->box.damage >= 3) {
            createExplosion((SVECTOR *)obj);
            params[0] = (s16)randRange(2) + 16;
            params[1] = getSoundVolume((SVECTOR *)obj, 0x3FFF);
            params[2] = getSoundPan((SVECTOR *)obj) * 4;
            params[3] = -1;
            params[4] = 0;
            params[5] = 0;
            playSound(params);
            gCameraShake += 10;
            addNoise((SVECTOR *)obj, 0x1200);
            if (sub->wrecked == 0) {
                createDebris(obj, &obj->rot.vx, sub->model, 0, 0x40, 0, 0x1000, 0x20, 0);
                obj->scale.vz = 0x4000;
                obj->scale.vy = 0x4000;
                obj->scale.vx = 0x4000;
                obj->model = gModel37.model;
                obj->part.table.wrecked = 1;
            } else {
                shatterModel((ModelInst *)obj, 100);
                obj->active = 0;
            }
        }
        obj->box.damage = 0;
        break;
    }
    addDynamicCollider(&obj->box);
}

void initSolidProp(LevelObject *obj, s16 idx, s32 angle) {
    s16 scale[5] = { 0x1800, 0x1000, 0x1000, 0x1000, 0x1800 };
    SVECTOR ofs[5] = {
        { 0x280, 0x80, 0x80, 0 },
        { 0x100, 0x80, 0x300, 0 },
        { 0x100, 0x7E, 0x100, 0 },
        { 0x90, 0x340, 0x90, 0 },
        { 0xA0, 0x200, 0xA0, 0 },
    };

    obj->rot.vz = 0;
    obj->rot.vx = 0;
    obj->rot.vy = angle << 9;
    obj->box.x = obj->pos.vx;
    obj->box.y = obj->pos.vy;
    obj->box.z = obj->pos.vz;
    obj->box.w = ofs[idx - 0x5D].vx;
    obj->box.h = ofs[idx - 0x5D].vy;
    obj->box.d = ofs[idx - 0x5D].vz;
    obj->box.damage = 0;
    obj->box.rot.vy = obj->rot.vy;
    obj->scale.vx = obj->scale.vy = obj->scale.vz = scale[idx - 0x5D];
    obj->model = gSolidPropModels[idx];
}

void updateSolidProp(s32 cellX, s32 cellZ, GridCell *self) {
    LevelObject *obj = &gLevelObjects[self->object];

    drawModel((ModelInst *)obj, 1);
    addDynamicCollider(&obj->box);
}

ShedDef gShedDefs[15] = {
    {51, -1, 0, 128},
    {52, -1, 0, 1024},
    {53, -1, 0, 128},
    {54, -1, 0, 128},
    {39, 40, 5, 256},
    {41, 42, 4, 2048},
    {55, -1, 0, 1024},
    {56, -1, 0, 512},
    {43, 44, 10, 768},
    {45, 46, 8, 1536},
    {57, -1, 0, 256},
    {47, 48, 4, 1024},
    {58, -1, 0, 128},
    {49, 50, 9, 1024},
    {59, -1, 0, 2048},
};

u16 gShakeAngles[10] = {
    0, 65520, 0, 20, 0, 65512, 0, 28, 0, 65504,
};

TableTip gTableTips[4][4] = {
    {{200, 0, -1024}, {-200, 0, 1024}, {200, 0, -1024}, {-200, 0, 1024}},
    {{-141, 141, 1024}, {-141, 141, 1024}, {141, -141, -1024}, {141, -141, -1024}},
    {{0, 200, 1024}, {0, 200, 1024}, {0, -200, -1024}, {0, -200, -1024}},
    {{141, 141, 1024}, {141, 141, 1024}, {-141, -141, -1024}, {-141, -141, -1024}},
};
