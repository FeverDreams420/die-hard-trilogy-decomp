#include "common.h"
#include "packed_prim.h"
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
#include "dh1/object/item.h"
#include "dh1/object/level_object.h"
#include "dh1/object/scenery.h"
#include "dh1/ui/high_score.h"
#include "dh1/ui/radar.h"
#include "dh1/ui/text.h"

extern u8 *gDoorModels[];
void breakGlass(LevelObject *obj);
void glassShardsTask(void);
void doorSwingTask(void);

/* This file reads the texture base as a struct field; the other files declare
 * it as a plain pointer. Each form is needed to match (docs/tu-map.md). */
extern TexBase gTexInfo;

PairOffsets gExplosiveModels = {{13, 14, 15, 60}};

void drawSkeleton(SVECTOR *pos, SVECTOR *rot, s16 color) {
    LINE_F2 *line = gNextPrim;
    u32 *ot;
    s16 i;
    s16 c;
    u8 unused[0x48];

    PushMatrix();
    rot->vy = -rot->vy + 0x800;
    LoadAverageShort12(pos, &gCameraPos, 0x1000, -0x1000, &gRelPos);
    ApplyMatrix(&gViewMatrix, &gRelPos, &gTempVec);
    RotMatrix(rot, &gTempMatrix);
    MulMatrix2(&gViewMatrix, &gTempMatrix);
    SetRotMatrix(&gTempMatrix);
    TransMatrix(&gTempMatrix, &gTempVec);
    SetTransMatrix(&gTempMatrix);
    rot->vy -= 0x800;
    rot->vy = -rot->vy;
    for (i = 0; i < 26; i += 2) {
        gOtz = RotTransPers(gJoints + i, (s32 *)&line->x0, &gGteP, &gGteFlag) >> 1;
        gOtz = ((RotTransPers(gJoints + (i + 1), (s32 *)&line->x1, &gGteP, &gGteFlag) >> 1) + gOtz) >> 1;
        if (gOtz > gFogStart) {
            c = (0x100 - (gOtz - gFogStart)) >> 1;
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
            ot = gCurOt + gOtz;
            if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                AddPrim(ot, line++);
            }
        }
    }
    gNextPrim = line;
    PopMatrix();
}

void *loadModel(void *src, void *dst) {
    ModelFile *m = src;
    Model *out = dst;
    ModelFace *f;
    ModelFace *sf;
    s32 n;
    s32 nv;
    SVECTOR *v;
    SVECTOR *sv;
    s32 idx;

    dst = (u8 *)dst + 8;
    n = m->nfaces;
    nv = m->nverts;
    v = (SVECTOR *)((ModelFace *)dst + n);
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
        f->flags |= 0x300;
        f->tex *= 44;
        gFaceTypeCounts[f->flags & 0x1F]++;
        f++;
        sf++;
    }
    sv = (SVECTOR *)sf;
    while (nv--) {
        *v = *sv;
        v->pad = angleXZ(v, &gZeroVec);
        v++;
        sv++;
    }
    return v;
}

s32 drawModel(ModelInst *obj, s16 mode) {
    ModelFace *f = ((Model *)obj->data)->faces;
    s16 xy[2];

    PushMatrix();
    LoadAverageShort12(&obj->pos, &gCameraPos, 0x1000, -0x1000, &gRelPos);
    ApplyMatrix(&gViewMatrix, &gRelPos, &gTempVec);
    RotMatrix(&obj->rot, &gTempMatrix);
    ScaleMatrix(&gTempMatrix, &obj->scale);
    MulMatrix2(&gViewMatrix, &gTempMatrix);
    SetRotMatrix(&gTempMatrix);
    TransMatrix(&gTempMatrix, &gTempVec);
    SetTransMatrix(&gTempMatrix);
    if (mode != 2 || gDrawOffscreen == 0) {
        gOtz = RotTransPers(&gZeroVec, (s32 *)xy, &gGteP, &gGteFlag) >> 1;
        if ((u32)(gOtz - 0x20) >= 0x960 || (u16)(xy[0] + 0x8C) >= 0x259 || (u16)(xy[1] + 0x50) >= 0x245) {
            PopMatrix();
            return 0;
        }
    }
    switch (mode) {
    case 0:
        do {
            gNearFaceFuncs[f->flags & 0x1F](f);
        } while (!((f++)->flags & 0x80));
        break;
    case 1:
        do {
            gFarFaceFuncs[f->flags & 0x1F](f);
        } while (!((f++)->flags & 0x80));
        break;
    case 2:
        do {
            drawFaceByMode(f);
        } while (!((f++)->flags & 0x80));
        break;
    }
    gDrawOffscreen = 0;
    PopMatrix();
    return -1;
}

void updateGlassPanel(s32 cellX, s32 cellZ, GridCell *self) {
    LevelObject *obj = &gLevelObjects[self->object];
    WallPanel *part = &obj->part.panel;
    WallPanel *first = part;
    s16 limit;
    s16 hit;

    switch (obj->part.panel.strength) {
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
    if (obj->active != 0) {
        hit = 0;
        if (obj->box.damage < 0) {
            obj->box.damage = 0;
        } else if (obj->box.damage >= limit) {
            breakGlass(obj);
            hit = -1;
        }
        if (hit == 0) {
            addDynamicCollider(&obj->box);
        }
        if (self->distant == 0) {
            drawNearPanelSemi((Face *)part);
        } else {
            drawFarPanelSemi((Face *)part);
        }
    }
    obj++;
    if (first->paired == -1 && obj->active != 0) {
        hit = 0;
        if (obj->box.damage < 0) {
            obj->box.damage = 0;
        } else if (obj->box.damage >= limit) {
            breakGlass(obj);
            hit = -1;
        }
        part = &obj->part.panel;
        if (hit == 0) {
            addDynamicCollider(&obj->box);
        }
        if (self->distant == 0) {
            drawNearPanelSemi((Face *)part);
        } else {
            drawFarPanelSemi((Face *)part);
        }
    }
}

void updateWallPanel(s32 cellX, s32 cellZ, GridCell *self) {
    LevelObject *obj = &gLevelObjects[self->object];
    WallPanel *part = &obj->part.panel;
    WallPanel *first = part;
    s16 limit;
    s16 hit;

    if (obj->active == 0) {
        return;
    }
    switch (obj->part.panel.strength) {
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
    if (obj->box.damage < 0) {
        obj->box.damage = 0;
    } else if (obj->box.damage >= limit) {
        breakWallPanel(obj, &gShots[obj->box.attacker].vel);
        hit = -1;
    }
    if (hit == 0) {
        addDynamicCollider(&obj->box);
    }
    if (self->distant == 0) {
        drawNearPanel((Face *)part);
    } else {
        drawFarPanel((Face *)part);
    }
    if (first->paired == -1) {
        part = &obj[1].part.panel;
        if (self->distant == 0) {
            drawNearPanel((Face *)part);
        } else {
            drawFarPanel((Face *)part);
        }
    }
}

void pushDoor(LevelObject *obj, s16 speed);

void updateDoor(s32 cellX, s32 cellZ, LevelObject *src) {
    LevelObject *obj = &gLevelObjects[src->rot.vy];
    s32 params[6];
    SVECTOR unused;
    s32 s;
    s32 c;

    if (obj->active == 0) {
        return;
    }
    if (obj->box.damage < 0) {
        obj->box.damage = 0;
    }
    if (obj->box.hit != 0 && obj->box.damage == 0) {
        pushDoor(obj, 0x59);
    }
    s = (gSinTable[obj->rot.vy & 0xFFF] * 16) >> 8;
    c = (gSinTable[(obj->rot.vy + 0x400) & 0xFFF] * 16) >> 8;
    if (obj->box.damage >= 16) {
        params[0] = 0x1E;
        params[1] = getSoundVolume((SVECTOR *)obj, 0x3FFF);
        params[2] = getSoundPan((SVECTOR *)obj) * 4;
        params[3] = 0x200;
        params[4] = 0;
        params[5] = 0;
        playSound(params);
        shatterModel((ModelInst *)obj, 0x10);
        obj->active = 0;
    }
    obj->box.x = obj->pos.vx + c;
    obj->box.z = obj->pos.vz - s;
    obj->box.rot.vy = obj->rot.vy;
    addDynamicCollider(&obj->box);
    gCurOt -= 25;
    drawModel((ModelInst *)obj, 1);
    gCurOt += 25;
}

/* The sixteen triangles of a broken window. */
typedef struct {
    SVECTOR pos;
    SVECTOR v[48];
    SVECTOR vel[48];
    s16 timer;
    u8 color[16]; /* 0x7B and up are drawn plain */
    u16 frame;
} GlassShards;

typedef struct {
    s16 a, b, c;
    u8 hit;
    u8 pad;
} ShardTri;
extern ShardTri gShardTris[];

void breakGlass(LevelObject *obj) {
    struct Task *task;
    GlassShards *e;
    SVECTOR v[15];
    s32 params[6];
    s16 x0, z0, x1, z1;
    s16 dy, y, step;
    s16 cx, cz;
    s16 dx, dz;
    s16 i;
    s16 k;

    if (obj->active == 0) {
        return;
    }
    task = createTask(glassShardsTask, 1, 0x31C);
    if (task == NULL) {
        return;
    }
    params[0] = 0x1C;
    params[1] = getSoundVolume((SVECTOR *)obj, 0x3FFF);
    params[2] = getSoundPan((SVECTOR *)obj) * 4;
    params[3] = 0x400;
    params[4] = 0;
    params[5] = 0;
    playSound(params);
    addNoise((SVECTOR *)obj, 0x200);
    obj->active = 0;
    obj->box.damage = 0;
    k = 0;
    e = (GlassShards *)task->vals;
    i = 0;
    e->frame = 0;
    z1 = obj->part.panel.corner[3].vz;
    z0 = obj->part.panel.corner[2].vz;
    x1 = obj->part.panel.corner[3].vx;
    x0 = obj->part.panel.corner[2].vx;
    dy = obj->part.panel.corner[3].vy - obj->part.panel.corner[0].vy;
    y = dy;
    step = dy >> 2;
    cx = (x1 + x0) / 2;
    e->pos.vx = cx;
    e->pos.vy = obj->pos.vy;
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
        e->color[i] = gShardTris[i].hit;
        e->v[k].vx = v[gShardTris[i].a].vx;
        e->v[k].vy = v[gShardTris[i].a].vy;
        e->v[k++].vz = v[gShardTris[i].a].vz;
        e->v[k].vx = v[gShardTris[i].b].vx;
        e->v[k].vy = v[gShardTris[i].b].vy;
        e->v[k++].vz = v[gShardTris[i].b].vz;
        e->v[k].vx = v[gShardTris[i].c].vx;
        e->v[k].vy = v[gShardTris[i].c].vy;
        e->v[k++].vz = v[gShardTris[i].c].vz;
        i++;
    } while (i < 16);
    k = 0;
    i = 0;
    do {
        e->vel[k].vx = dx = randRange(20) - 10;
        e->vel[k].vy = randRange(100);
        e->vel[k].vz = dz = randRange(20) - 10;
        e->vel[k + 1].vx = randRange(20) - 10;
        e->vel[k + 1].vy = randRange(100);
        e->vel[k + 1].vz = randRange(20) - 10;
        e->vel[k + 2].vx = randRange(20) - 10;
        e->vel[k + 2].vy = randRange(100);
        e->vel[k + 2].vz = randRange(20) - 10;
        if (dx < 0) {
            if (e->vel[k + 1].vx > 0) {
                e->vel[k + 1].vx = -e->vel[k + 1].vx;
            }
            if (e->vel[k + 2].vx > 0) {
                e->vel[k + 2].vx = -e->vel[k + 2].vx;
            }
        } else {
            if (e->vel[k + 1].vx < 0) {
                e->vel[k + 1].vx = -e->vel[k + 1].vx;
            }
            if (e->vel[k + 2].vx < 0) {
                e->vel[k + 2].vx = -e->vel[k + 2].vx;
            }
        }
        if (dz < 0) {
            if (e->vel[k + 1].vz > 0) {
                e->vel[k + 1].vz = -e->vel[k + 1].vz;
            }
            if (e->vel[k + 2].vz > 0) {
                e->vel[k + 2].vz = -e->vel[k + 2].vz;
            }
        } else {
            if (e->vel[k + 1].vz < 0) {
                e->vel[k + 1].vz = -e->vel[k + 1].vz;
            }
            if (e->vel[k + 2].vz < 0) {
                e->vel[k + 2].vz = -e->vel[k + 2].vz;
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
} BytesUvFT3;

void glassShardsTask(void) {
    GlassShards *e = (GlassShards *)gCurTask->vals;
    BytesUvFT3 *ft;
    PackedF3 *f3;
    DR_MODE *mode;
    u32 *ot;
    s32 tpage;
    u16 clut;
    s16 i;
    s16 j;

    if (--e->timer < 0) {
        removeCurrentTask();
        return;
    }
    tpage = *(s32 *)&gTexInfo.p[TEX_GLASS].uv1;
    clut = gTexInfo.p[TEX_GLASS].cluts[3];
    PushMatrix();
    LoadAverageShort12(&e->pos, &gCameraPos, 0x1000, -0x1000, &gRelPos);
    ApplyMatrix(&gViewMatrix, &gRelPos, &gTempVec);
    RotMatrix(&gZeroVec, &gTempMatrix);
    MulMatrix2(&gViewMatrix, &gTempMatrix);
    SetRotMatrix(&gTempMatrix);
    TransMatrix(&gTempMatrix, &gTempVec);
    SetTransMatrix(&gTempMatrix);
    ft = gNextPrim;
    gOtz = RotTransPers(&gZeroVec, &ft->xy0, &gGteP, &gGteFlag) >> 1;
    gteMIMefunc(e->v, e->vel, 48, 0x800);
    for (i = 0; i < 48; i++) {
        e->vel[i].vy -= 0x10;
        if (e->v[i].vy < 0) {
            e->v[i].vy = 0;
            e->vel[i].vy = -e->vel[i].vy / 2;
            e->color[i / 3] += 0xFF;
        }
    }
    j = 0;
    if ((u32)gOtz >= 0x9FF) {
        e->frame++;
    } else {
        for (i = 0; i < 48; i += 3, j++) {
            if (e->color[j] < 0x7B) {
                ft = gNextPrim;
                RotTransPers3(&e->v[i], &e->v[i + 1], &e->v[i + 2], &ft->xy0, &ft->xy1, &ft->xy2, &gGteP, &gGteFlag);
                *(s32 *)&ft->u1 = tpage;
                ft->u0 = 0x40;
                ft->v0 = 0;
                ft->u1 = 0x5F;
                ft->v1 = 0;
                ft->u2 = 0x5F;
                ft->v2 = 0x1F;
                setlen(ft, 7);
                setcode(ft, 0x27);
                ot = gCurOt + gOtz;
                ft->clut = clut;
                if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                    AddPrim(ot, ft++);
                }
                gNextPrim = ft;
            } else {
                f3 = gNextPrim;
                RotTransPers3(&e->v[i], &e->v[i + 1], &e->v[i + 2], &f3->xy0, &f3->xy1, &f3->xy2, &gGteP, &gGteFlag);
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
                ot = gCurOt + gOtz;
                if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                    AddPrim(ot, f3++);
                }
                gNextPrim = f3;
            }
        }
        mode = gNextPrim;
        SetDrawMode(mode, 1, 1, gTexInfo.p[0].tpage, 0);
        ot = gCurOt + gOtz;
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
} DoorPlace;

typedef struct {
    s16 angle;
    s16 dir;
    s16 state;
} DoorStart;
extern DoorPlace gDoorPlaces[];
extern DoorStart gDoorStarts[];

void initDoor(LevelObject *obj, s16 model, s16 kind) {
    obj->pos.vx = (obj->pos.vx & ~0x1FF) + gDoorPlaces[kind >> 4].x;
    obj->pos.vz = (obj->pos.vz & ~0x1FF) + gDoorPlaces[kind >> 4].z;
    obj->rot.vx = 0;
    obj->rot.vy = obj->part.door.startYaw = gDoorPlaces[kind >> 4].angle;
    obj->rot.vz = 0;
    obj->scale.vx = 0x1000;
    obj->scale.vy = 0x1000;
    obj->scale.vz = 0x1000;
    obj->model = gDoorModels[model];
    kind &= 0xF;
    obj->part.door.angle = obj->part.door.startAngle = gDoorStarts[kind].angle;
    obj->part.door.dir = obj->part.door.startDir = gDoorStarts[kind].dir;
    obj->part.door.state = obj->part.door.startState = gDoorStarts[kind].state;
    obj->part.door.unk6 = 0;
    obj->part.door.v[0] = &obj->part.door.corner[0];
    obj->part.door.v[1] = &obj->part.door.corner[1];
    obj->part.door.v[2] = &obj->part.door.corner[2];
    obj->part.door.v[3] = &obj->part.door.corner[3];
    obj->box.x = obj->pos.vx;
    obj->box.y = obj->pos.vy;
    obj->box.z = obj->pos.vz;
    obj->box.damage = 0;
    obj->box.hit = 0;
    obj->box.power = 0;
    obj->box.w = 0x100;
    obj->box.h = 0x400;
    obj->box.d = 0x60;
    obj->box.push.vx = 0;
    obj->box.push.vy = 0;
    obj->box.push.vz = 0;
    obj->box.rot.vy = obj->rot.vy;
}

typedef struct {
    s16 speed;
    s16 dir;
    s16 count;
    s16 angle;
    LevelObject *obj;
} DoorSwing;

void pushDoor(LevelObject *obj, s16 speed) {
    ColliderList *list = gCollisionTask->list;
    struct Task *task;
    DoorSwing *data;
    SVECTOR *target;
    s32 params[6];
    SVECTOR unused;
    s32 best;
    s32 dist;
    s16 i;
    s16 nearest;
    s16 dx;
    s16 dz;

    if (obj->part.door.state == 1 || obj->part.door.state == 5 || obj->active == 0) {
        return;
    }
    params[0] = 0x1D;
    params[1] = getSoundVolume((SVECTOR *)obj, 0x3FFF);
    params[2] = getSoundPan((SVECTOR *)obj) * 4;
    params[3] = 0x580;
    params[4] = 0;
    params[5] = 0;
    playSound(params);
    task = createTask(doorSwingTask, 1, 0xC);
    if (task == NULL) {
        return;
    }
    data = (DoorSwing *)task->vals;
    data->speed = speed;
    data->dir = obj->part.door.dir;
    data->count = 50;
    data->obj = obj;
    data->angle = obj->part.door.angle;
    obj->part.door.state = 1;
    best = 0x7FFFFFFF;
    nearest = 0;
    for (i = 0; i < list->count; i++) {
        dist = distanceXZ((SVECTOR *)list->entries[i].obj, (SVECTOR *)obj);
        if (dist < best) {
            best = dist;
            nearest = i;
        }
    }
    target = (SVECTOR *)list->entries[nearest].obj;
    dx = obj->pos.vx - target->vx;
    dz = obj->pos.vz - target->vz;
    data->angle = 0x400;
    switch (obj->rot.vy >> 10) {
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

void doorSwingTask(void) {
    DoorSwing *data = (DoorSwing *)gCurTask->vals;
    LevelObject *obj = data->obj;
    s16 *state = &obj->part.door.state;

    if (data->dir != 0) {
        obj->rot.vy += data->speed;
    } else {
        obj->rot.vy -= data->speed;
    }
    data->angle -= data->speed;
    if (data->angle < 0) {
        data->speed = 20;
        if (data->dir != 0) {
            data->dir = 0;
        } else {
            data->dir = 1;
        }
        data->count = 5;
        data->angle = 0x400;
    }
    data->speed -= 4;
    data->count--;
    if (data->count < 0) {
        removeCurrentTask();
        obj->box.d = 32;
        *state = 5;
    }
}

ShardTri gShardTris[16] = {
    {0, 1, 4, 122},
    {0, 3, 4, 127},
    {1, 2, 4, 122},
    {2, 5, 4, 127},
    {6, 3, 4, 122},
    {6, 7, 4, 127},
    {8, 5, 4, 122},
    {7, 8, 4, 127},
    {6, 7, 10, 122},
    {12, 13, 10, 127},
    {7, 8, 10, 122},
    {13, 14, 10, 127},
    {6, 9, 10, 122},
    {12, 9, 10, 127},
    {8, 11, 10, 122},
    {14, 11, 10, 127},
};

DoorPlace gDoorPlaces[12] = {
    {0, 0, 0},
    {0, 255, 0},
    {0, 511, 0},
    {0, 0, 3072},
    {255, 0, 3072},
    {511, 0, 3072},
    {511, 0, 2048},
    {511, 255, 2048},
    {511, 511, 2048},
    {0, 511, 1024},
    {255, 511, 1024},
    {511, 511, 1024},
};

DoorStart gDoorStarts[16] = {
    {1024, 0, 3},
    {1024, 0, 2},
    {1024, 1, 3},
    {1024, 1, 2},
    {2048, 0, 3},
    {2048, 0, 2},
    {2048, 1, 3},
    {2048, 1, 2},
    {1024, 0, 3},
    {1024, 0, 2},
    {1024, 1, 3},
    {1024, 1, 2},
    {2048, 0, 3},
    {2048, 0, 2},
    {2048, 1, 3},
    {2048, 1, 2},
};
