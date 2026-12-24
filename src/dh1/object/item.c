#include "common.h"
#include "psyq/libgte.h"
#include "dh1/object.h"
#include "dh1/psyq.h"
#include "dh1/state.h"
#include "dh1/vec.h"
#include "dh1/world.h"
#include "dh1/actor/enemy.h"
#include "dh1/effect/effect.h"
#include "dh1/effect/particle.h"
#include "dh1/engine/sound.h"
#include "dh1/engine/task.h"
#include "dh1/gfx/model.h"
#include "dh1/level/collision.h"
#include "dh1/level/floor_intro.h"
#include "dh1/level/level_load.h"
#include "dh1/main.h"
#include "dh1/object/item.h"
#include "dh1/object/level_object.h"
#include "dh1/player/player_state.h"
#include "dh1/ui/high_score.h"
#include "dh1/ui/radar.h"
#include "dh1/ui/text.h"
#include "dh1/ui/title.h"

extern s16 gShotCount;
extern s16 gRocketCount;
extern void *gShotTask;
void grenadeTask();
void blastTask();
void shotTask();
s32 shotHitsStatic(SVECTOR *pos, SVECTOR *d);
s32 shotHitsDynamic(SVECTOR *pos, SVECTOR *d, s16 kind, s16 damage);

INCLUDE_DATA("asm/dh1/nonmatchings/object/item", D_80080740);

INCLUDE_DATA("asm/dh1/nonmatchings/object/item", D_80080744);

INCLUDE_DATA("asm/dh1/nonmatchings/object/item", D_80080748);
int abs(int);

INCLUDE_SDATA("asm/dh1/nonmatchings/object/item", gExplosiveWrecks);

INCLUDE_RODATA("asm/dh1/nonmatchings/object/item", gBlastDirs);

void fireShot(Actor *obj, s16 damage, s16 spread, s16 flag, s16 pitch) {
    SVECTOR v;
    SVECTOR r;
    VECTOR out;
    MATRIX m;
    s16 i;

    if (gShotCount >= 50) {
        return;
    }
    if (flag != 0) {
        gRocketCount++;
    }
    if (spread == 0) {
        spread = 16;
    }
    for (i = 0; i < 50; i++) {
        if (gShots[i].active == -1) {
            continue;
        }
        gShots[i].pos.vx = obj->pos.vx;
        gShots[i].pos.vy = obj->pos.vy + 0x276;
        gShots[i].pos.vz = obj->pos.vz;
        gShots[i].owner = obj->slot;
        gShots[i].yaw = obj->rot.vy;
        v.vx = -0x6E;
        v.vy = 0;
        v.vz = 0x258;
        r.vx = 0;
        r.vy = obj->rot.vy;
        r.vz = 0;
        rotMatrixXYZ(&gModelRot, &gTempMatrix);
        ApplyMatrix(&gTempMatrix, gJoints + 7, &out);
        gShots[i].pos.vx = obj->pos.vx + out.vx;
        gShots[i].pos.vy = obj->pos.vy + out.vy;
        gShots[i].pos.vz = obj->pos.vz + out.vz;
        v.vx = 0;
        v.vy = 0;
        v.vz = randRange(0x40) + 0x1A4;
        r.vx = obj->rot.vx + (randRange(spread * 2) - spread);
        r.vx = pitch + (randRange(spread * 2) - spread);
        r.vy = obj->rot.vy + (randRange(spread * 2) - spread);
        r.vz = obj->rot.vz;
        rotMatrixYZX(&r, &gTempMatrix);
        ApplyMatrix(&gTempMatrix, &v, &out);
        gShots[i].vel.vx = out.vx;
        gShots[i].vel.vy = out.vy;
        gShots[i].vel.vz = out.vz;
        if (flag != 0) {
            gShots[i].kind = 2;
        } else {
            gShots[i].kind = 0;
        }
        gShots[i].timer = 20;
        gShots[i].active = -1;
        gShots[i].damage = damage;
        gShots[i].pos.vx -= gShots[i].vel.vx >> 1;
        gShots[i].pos.vy -= gShots[i].vel.vy >> 1;
        gShots[i].pos.vz -= gShots[i].vel.vz >> 1;
        gShotCount++;
        return;
    }
}

s16 addBlastCell(SVECTOR *pos, s16 cellX, s16 cellZ, s16 damage) {
    s16 i;

    if (gShotCount >= 50) {
        return 0xFF;
    }
    for (i = 0; i < 50; i++) {
        if (gShots[i].active != -1) {
            gShots[i].pos.vx = pos->vx;
            gShots[i].pos.vy = pos->vy;
            gShots[i].pos.vz = pos->vz;
            gShotCount++;
            gShots[i].vel.vx = cellX;
            gShots[i].vel.vy = 0;
            gShots[i].vel.vz = cellZ;
            gShots[i].kind = 1;
            gShots[i].timer = 2;
            gShots[i].active = -1;
            gShots[i].damage = damage;
            gShots[i].owner = gPlayerSlot;
            return i;
        }
    }
    return 0xFF;
}

void initShots(void) {
    s16 i;

    gRocketCount = 0;
    gShotTask = createTask(shotTask, 1, 6);
    for (i = 0; i < 50; i++) {
        gShots[i].active = 0;
    }
    gShotCount = 0;
}

/* A thrown grenade. */
typedef struct {
    SVECTOR pos;
    SVECTOR rot;
    SVECTOR vel;
    VECTOR scale;
    u8 *model;
    s16 vy;
    s16 unk2E; /* only written */
    s16 timer;
    s16 kind; /* 0 frag, 1 and 2 gas */
    s16 bounces;
} Grenade;

void throwGrenade(Actor *obj, s16 i) {
    Collider probe;
    SVECTOR ofs;
    VECTOR v;
    s16 models[3] = {30, 25, 26};
    struct Task *t;
    Grenade *d;

    t = createTask(grenadeTask, 1, 0x38);
    if (t == NULL) {
        return;
    }
    d = (Grenade *)t->vals;
    d->pos.vx = obj->pos.vx;
    d->pos.vy = obj->pos.vy + 0x100;
    d->pos.vz = obj->pos.vz;
    d->rot.vx = obj->rot.vx;
    d->rot.vy = obj->rot.vy;
    d->rot.vz = obj->rot.vz;
    ofs.vx = -0x100;
    ofs.vy = 0;
    ofs.vz = 0x10E;
    rotMatrixXYZ(&d->rot, &gTempMatrix);
    ApplyMatrix(&gTempMatrix, &ofs, &v);
    d->pos.vx += v.vx;
    d->pos.vy += v.vy;
    d->pos.vz += v.vz;
    d->vel.vx = 0;
    d->vel.vy = 0;
    d->vel.vz = 0x40;
    d->scale.vx = 0x800;
    d->scale.vy = 0x800;
    d->scale.vz = 0x800;
    d->vy = 100;
    d->unk2E = 0;
    d->timer = 0x30;
    d->model = gModels[models[i]];
    d->kind = i;
    d->bounces = 2;
    probe.x = d->pos.vx;
    probe.y = d->pos.vy;
    probe.z = d->pos.vz;
    probe.rot.vx = 0;
    probe.rot.vy = 0;
    probe.rot.vz = 0;
    probe.push.vx = 0;
    probe.push.vy = 0;
    probe.push.vz = 0;
    probe.w = 0x40;
    probe.h = 0x80;
    probe.d = 0x40;
    probe.hit = 0;
    probe.passive = 1;
    probe.power = 0;
    probe.floor = -1;
    collideStatic(&probe);
    collideDynamic(&probe);
    if (probe.hit != 0) {
        d->vel.vz = 0;
    }
}

extern void createBlast(SVECTOR *pos, s16 stun);

void grenadeTask(void) {
    Grenade *obj = (Grenade *)gCurTask->vals;
    ModelFace *f;
    VECTOR v;
    SVECTOR rot;
    s16 floor[2];
    Collider probe;
    s32 params[6];

    PushMatrix();
    LoadAverageShort12(&obj->pos, &gCameraPos, 0x1000, -0x1000, &gRelPos);
    ApplyMatrix(&gViewMatrix, &gRelPos, &gTempVec);
    RotMatrix(&obj->rot, &gTempMatrix);
    ScaleMatrix(&gTempMatrix, &obj->scale);
    MulMatrix2(&gViewMatrix, &gTempMatrix);
    SetRotMatrix(&gTempMatrix);
    TransMatrix(&gTempMatrix, &gTempVec);
    SetTransMatrix(&gTempMatrix);
    f = ((Model *)obj->model)->faces;
    do {
        gFarFaceFuncs[f->flags & 0x1F](f);
    } while (!(f++->flags & 0x80));
    rot.vx = 0;
    rot.vy = obj->rot.vy;
    rot.vz = 0;
    rotMatrixXYZ(&rot, &gTempMatrix);
    ApplyMatrix(&gTempMatrix, &obj->vel, &v);
    PopMatrix();
    obj->vy -= 8;
    obj->pos.vx += v.vx;
    obj->pos.vy += obj->vy;
    obj->pos.vz += v.vz;
    obj->rot.vx += 0x80;
    obj->rot.vz += 0x20;
    probe.x = obj->pos.vx;
    probe.y = obj->pos.vy;
    probe.z = obj->pos.vz;
    probe.rot.vx = 0;
    probe.rot.vy = 0;
    probe.rot.vz = 0;
    probe.push.vx = 0;
    probe.push.vy = 0;
    probe.push.vz = 0;
    probe.w = 0x40;
    probe.h = 0x80;
    probe.d = 0x40;
    probe.hit = 0;
    probe.passive = 1;
    probe.power = 0;
    probe.floor = -1;
    collideStatic(&probe);
    collideDynamic(&probe);
    if (probe.hit != 0) {
        obj->vel.vz >>= 1;
        obj->pos.vx += probe.push.vx;
        obj->pos.vz += probe.push.vz;
    }
    floor[0] = probe.floor;
    floor[1] = getFloorHeight(obj, (s32 *)&floor[1], (s32 *)&floor[1]);
    if (floor[0] == -1) {
        floor[0] = floor[1];
    }
    if (floor[0] >= obj->pos.vy) {
        obj->pos.vy = floor[0];
        obj->vy = -(obj->vy / 2);
        if (obj->bounces != 0) {
            params[0] = 0x27;
            params[1] = getSoundVolume(&obj->pos, obj->bounces << 12);
            params[2] = getSoundPan(&obj->pos) * 4;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            playSound(params);
            obj->bounces--;
        }
    }
    if (--obj->timer <= 0) {
        addNoise(&obj->pos, 0xE00);
        switch (obj->kind) {
        case 0:
            params[0] = 0x11;
            params[1] = getSoundVolume(&obj->pos, 0x3FFF);
            if (params[1] < 0x2000) {
                params[1] = 0x2000;
            }
            params[2] = getSoundPan(&obj->pos) * 4;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            playSound(params);
            createExplosion(&obj->pos);
            createBlast(&obj->pos, obj->kind);
            break;
        case 1:
            params[0] = 0x13;
            params[1] = getSoundVolume(&obj->pos, 0x3FFF);
            params[2] = getSoundPan(&obj->pos) * 4;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            playSound(params);
            createGasBurst(&obj->pos);
            createBlast(&obj->pos, obj->kind);
            break;
        case 2:
            createGasCloud(&obj->pos);
            break;
        }
        obj->timer = 0x1E;
        obj->vy = 0x400;
        obj->rot.vx = 0;
        obj->rot.vz = 0;
        gCameraShake += 10;
        removeCurrentTask();
    }
}

/* An explosion that spreads over a 7 by 7 grid of cells, stopped by walls. */
typedef struct {
    SVECTOR pos;
    u8 grid[2][64]; /* at floor height and above */
    s16 cellX;
    s16 cellZ;
    s16 x0;
    s16 z0;
    s16 len;
    s16 topY;
    s16 count;
    s16 damage;
    s16 stun;
} Blast;

void createBlast(SVECTOR *pos, s16 stun) {
    struct Task *task;
    Blast *d;
    s16 i;

    task = createTask(blastTask, 1, 0x9A);
    if (task == NULL) {
        return;
    }
    d = (Blast *)task->vals;
    for (i = 0; i < 64; i++) {
        d->grid[0][i] = 0;
        d->grid[1][i] = 0;
    }
    d->pos.vx = pos->vx;
    d->pos.vy = pos->vy;
    d->pos.vz = pos->vz;
    d->cellX = (pos->vx >> 8) + gGrid.x * 2;
    d->cellZ = (pos->vz >> 8) + gGrid.z * 2;
    d->x0 = 2;
    d->z0 = 2;
    d->len = 3;
    d->count = 7;
    d->topY = pos->vy + 0x200;
    d->damage = 20;
    d->stun = stun;
}

typedef struct {
    s16 d[4][2];
} CellSteps;
extern CellSteps gBlastDirs;

void blastTask(void) {
    Blast *d = (Blast *)gCurTask->vals;
    Collider probe;
    SVECTOR sv;
    VECTOR v;
    CellSteps dirs = gBlastDirs;
    s16 dir;
    s16 len;
    s16 dx;
    s16 dz;
    s16 type;
    s16 yoff;
    s16 x;
    s16 z;
    u8 *grid;
    s16 i;
    s16 k;

    len = d->len;
    x = d->x0;
    z = d->z0;
    if (d->stun != 0) {
        type = -0x400;
    } else {
        type = d->damage;
    }
    probe.w = 0xFA;
    probe.h = 0x200;
    probe.d = 0xFA;
    probe.rot.vy = 0;
    probe.passive = 0;
    probe.power = type;
    if (d->count == 7) {
        probe.x = d->pos.vx;
        probe.y = d->pos.vy - 300;
        probe.z = d->pos.vz;
        probe.push.vx = 0;
        probe.push.vy = 0;
        probe.push.vz = 0;
        probe.h = 0x72C;
        probe.hit = 0;
        collideStatic(&probe);
        probe.x = d->pos.vx;
        probe.y = d->pos.vy - 300;
        probe.z = d->pos.vz;
        probe.attacker = addBlastCell((SVECTOR *)&probe, x - 3, z - 3, type);
        if (probe.attacker != 0xFF) {
            collideDynamic(&probe);
            if (gDrawBlastBoxes != 0 && probe.hit == 0) {
                drawColliderBox(&probe, 0);
            }
        }
        if (probe.hit != 0) {
            d->pos.vx += probe.push.vx;
            d->pos.vz += probe.push.vz;
            if (probe.push.vx > 0) {
                i = 0;
                do {
                    d->grid[0][i * 7 + 2] = 1;
                    d->grid[1][i * 7 + 2] = 1;
                    i++;
                } while (i < 7);
            } else if (probe.push.vx < 0) {
                i = 0;
                do {
                    d->grid[0][i * 7 + 4] = 1;
                    d->grid[1][i * 7 + 4] = 1;
                    i++;
                } while (i < 7);
            }
            i = 0;
            if (probe.push.vz > 0) {
                do {
                    d->grid[0][14 + i] = 1;
                    d->grid[1][14 + i] = 1;
                    i++;
                } while (i < 7);
            } else if (probe.push.vz < 0) {
                do {
                    d->grid[0][28 + i] = 1;
                    d->grid[1][28 + i] = 1;
                    i++;
                } while (i < 7);
            }
        }
        d->count--;
        return;
    }
    if (!(d->count & 1)) {
        yoff = 0;
        grid = d->grid[0];
    } else {
        yoff = 0x300;
        grid = d->grid[1];
    }
    dir = 0;
    do {
        dx = dirs.d[dir][0];
        dz = dirs.d[dir][1];
        for (i = 1; i < len; i++) {
            k = x + z * 7;
            if (grid[gBlastInnerCell[k]] != 0) {
                grid[k] = 3;
            } else {
                probe.y = yoff + d->pos.vy;
                probe.x = d->pos.vx + ((x - 3) << 9);
                probe.z = d->pos.vz + ((z - 3) << 9);
                probe.hit = 0;
                collideStatic(&probe);
                if (probe.hit != 0) {
                    grid[k] = 4;
                }
                probe.y = yoff + d->pos.vy;
                probe.x = d->pos.vx + ((x - 3) << 9);
                probe.z = d->pos.vz + ((z - 3) << 9);
                probe.attacker = addBlastCell((SVECTOR *)&probe, x - 3, z - 3, type);
                if (probe.attacker != 0xFF) {
                    collideDynamic(&probe);
                    if (probe.hit != 0) {
                        grid[k] = 1;
                    } else if (gDrawBlastBoxes != 0) {
                        drawColliderBox(&probe, 3);
                    }
                }
            }
            x += dx;
            z += dz;
        }
        dir++;
    } while (dir < 4);
    if (d->count & 1) {
        d->x0--;
        d->z0--;
        d->damage--;
        d->len += 2;
    }
    if (--d->count == 0) {
        removeCurrentTask();
    }
}

typedef struct {
    Collider o;
    SVECTOR pos;
} ShotProbe;

void shotTask(void) {
    ColliderList *list = gCollisionTask->list;
    ShotProbe probe;
    VECTOR unused;
    SVECTOR unused2;
    Collider *o;
    s16 wx;
    s16 wz;
    s32 dx;
    s32 dz;
    s32 ex;
    s32 ez;
    s32 ox;
    s32 oz;
    s16 py;
    s16 top;
    s16 i;
    s16 j;
    s16 k;

    if (gShotCount == 0) {
        return;
    }
    wz = (gGrid.depth >> 1) + 0x100;
    wx = (gGrid.width >> 1) + 0x100;
    SetRotMatrix(&gViewMatrix);
    SetTransMatrix(&gViewMatrix);
    for (i = 0; i < 50; i++) {
        if (gShots[i].active == 0) {
            continue;
        }
        if (gShots[i].kind == 1) {
            gShots[i].timer--;
            if (gShots[i].timer == 0) {
                gShots[i].active = 0;
                gShotCount--;
                continue;
            }
            for (j = 0; j < list->count; j++) {
                o = list->entries[j].obj;
                if (gShots[i].pos.vy + 0x200 < o->y) {
                    continue;
                }
                dx = gShots[i].pos.vx - o->x;
                dz = gShots[i].pos.vz - o->z;
                ex = abs(dx) - 0x78;
                ox = o->w - ex;
                ez = abs(dz) - 0x78;
                oz = o->d - ez;
                if (ox > 0 && oz > 0 && gShots[i].pos.vy < o->y + o->h) {
                    o->hit++;
                    o->damage += gShots[i].damage;
                    o->attacker = i;
                    if (gShots[i].damage > 0) {
                        createBloodSpray((SVECTOR *)o, 600, 0x1000);
                    }
                }
            }
            continue;
        }
        probe.o.w = 0x10;
        probe.o.h = 0x20;
        probe.o.d = 0xFA;
        probe.o.rot.vy = -gShots[i].yaw;
        probe.o.push.vx = 0;
        probe.o.push.vy = 0;
        probe.o.push.vz = 0;
        probe.o.power = gShots[i].damage;
        probe.o.attacker = i;
        probe.o.hit = 0;
        probe.o.passive = 0;
        probe.pos.vx = gShots[i].pos.vx;
        probe.pos.vy = gShots[i].pos.vy;
        probe.pos.vz = gShots[i].pos.vz;
        probe.o.x = gShots[i].pos.vx + (gShots[i].vel.vx >> 1);
        probe.o.y = gShots[i].pos.vy - 0x10;
        probe.o.z = gShots[i].pos.vz + (gShots[i].vel.vz >> 1);
        gShots[i].pos.vx += gShots[i].vel.vx;
        gShots[i].pos.vy += gShots[i].vel.vy;
        gShots[i].pos.vz += gShots[i].vel.vz;
        if (gShots[i].pos.vx < -wx || gShots[i].pos.vz < -wz || gShots[i].pos.vx > wx || gShots[i].pos.vz > wz) {
            gShots[i].active = 0;
            gShotCount--;
            continue;
        }
        top = probe.o.y + probe.o.h;
        py = probe.o.y;
        for (j = 0; j < list->count; j++) {
            o = list->entries[j].obj;
            if (gShots[i].owner == o->owner) {
                continue;
            }
            if (o->y > top) {
                continue;
            }
            dx = probe.o.x - o->x;
            dz = probe.o.z - o->z;
            ox = probe.o.w + o->w - abs(dx);
            oz = probe.o.d + o->d - abs(dz);
            if (ox > 0 && oz > 0 && py < o->y + o->h && lineDistance(&probe, &gShots[i], o) <= 0xFA) {
                o->hit++;
                o->damage += gShots[i].damage;
                o->attacker = i;
                gShots[i].active = 0;
                gShotCount--;
                if (gShots[i].kind == 2) {
                    explodeShot((SVECTOR *)&gShots[i]);
                } else {
                    createBloodSpray((SVECTOR *)o, gShots[i].pos.vy - o->y, 0x200);
                }
                break;
            }
        }
        if (gShots[i].active == 0) {
            continue;
        }
        for (k = 0; k < 2; k++) {
            if (k == 0) {
                probe.o.hit = shotHitsDynamic(&probe.pos, (SVECTOR *)&gShots[i].vel.vx, i, gShots[i].damage);
            } else if (gShots[i].timer != 0x14) {
                probe.o.hit = shotHitsStatic(&probe.pos, (SVECTOR *)&gShots[i].vel.vx);
            }
            if (probe.o.hit != 0) {
                gShots[i].timer = 0;
                if (gShots[i].kind == 0) {
                    createSparks((SVECTOR *)&gShots[i], (SVECTOR *)&gShots[i].vel.vx, 0);
                } else {
                    explodeShot((SVECTOR *)&gShots[i]);
                }
                break;
            }
        }
        gShots[i].timer--;
        if (gShots[i].timer < 0) {
            gShots[i].active = 0;
            gShotCount--;
        }
    }
}

void explodeShot(SVECTOR *pos) {
    s32 params[6];

    gRocketCount--;
    createBlast(pos, 0);
    createExplosion(pos);
    addNoise(pos, 0xE00);
    params[0] = 0x10;
    params[1] = getSoundVolume(pos, 0x3FFF);
    params[2] = getSoundPan(pos) * 4;
    params[3] = 0x400;
    params[4] = 0;
    params[5] = 0;
    playSound(params);
}

s32 shotHitsStatic(SVECTOR *pos, SVECTOR *d) {
    PointXZ pt[4];
    SVECTOR mid;
    s16 *cell;
    Collider *b;
    s32 x2, x3, z2, z3;
    s16 top, bot;
    s32 x0, z0, x1, z1;
    s32 dx, dz;
    s32 ax, az;
    s32 a, bb;
    s32 cw, sh, ch, sw;
    s32 ex, ez;
    s32 ox, oz;
    s16 hit;
    s16 n;
    s16 i;
    s16 *tab;
    s32 cx, cz;
    PointXZ *p;

    if ((pos->vx < 0 ? -pos->vx : pos->vx) < 0x4000 && (pos->vz < 0 ? -pos->vz : pos->vz) < 0x4000) {
        cx = pos->vx + (gGridX << 9);
        cz = pos->vz + (gGridZ << 9);
        cx /= 1024;
        cz /= 1024;
        bb = cx + (cz << 5);
        cell = (s16 *)gColliderGrid[bb];
        top = pos->vy + 10;
        bot = pos->vy - 10;
        mid.vx = pos->vx + (d->vx >> 1);
        mid.vz = pos->vz + (d->vz >> 1);
        x0 = pos->vx;
        z0 = pos->vz;
        dx = d->vx;
        dz = d->vz;
        x1 = x0 + dx;
        z1 = z0 + dz;
        x2 = x1 - dz;
        z2 = z1 + dx;
        x3 = x0 - dz;
        z3 = z0 + dx;
        while ((i = *cell++) != -1) {
            b = &gStaticColliders[i];
            if (b->y > top || b->y + b->h <= bot) {
                continue;
            }
            hit = 0;
            if (!(b->rot.vy & 0x7FF)) {
                ax = mid.vx - b->x;
                az = mid.vz - b->z;
                ex = abs(ax) - 250;
                ox = b->w - ex;
                ez = abs(az) - 250;
                oz = b->d - ez;
                if (ox > 0 && oz > 0) {
                    hit = -1;
                }
            } else {
                hit = -1;
            }
            if (hit) {
                tab = gSinTable;
                a = tab[(b->rot.vy + 0x400) & 0xFFF];
                bb = tab[(b->rot.vy + 0x800) & 0xFFF];
                cw = a * b->w;
                sh = bb * b->d;
                ch = a * b->d;
                sw = bb * b->w;
                ax = (cw + sh) >> 12;
                az = (sw - ch) >> 12;
                pt[0].x = b->x - ax;
                pt[0].z = b->z - az;
                pt[2].x = b->x + ax;
                pt[2].z = b->z + az;
                ax = (cw - sh) >> 12;
                az = (sw + ch) >> 12;
                pt[1].x = b->x - ax;
                pt[1].z = b->z - az;
                pt[3].x = b->x + ax;
                pt[3].z = b->z + az;
                n = 0;
                for (i = 0; i < 4; i++) {
                    p = &pt[i];
                    if ((z0 - p->z) * (x1 - x0) >= (x0 - p->x) * (z1 - z0)) {
                        n++;
                    } else {
                        n--;
                    }
                }
                if ((n < 0 ? -n : n) == 4) {
                    continue;
                }
                n = 0;
                for (i = 0; i < 4; i++) {
                    p = &pt[i];
                    if ((z1 - p->z) * (x2 - x1) >= (x1 - p->x) * (z2 - z1)) {
                        n++;
                    } else {
                        n--;
                    }
                }
                if (n == 4) {
                    continue;
                }
                if (n == -4) {
                    n = 0;
                    for (i = 0; i < 4; i++) {
                        p = &pt[i];
                        if ((z0 - p->z) * (x3 - x0) >= (x0 - p->x) * (z3 - z0)) {
                            n++;
                        } else {
                            n--;
                        }
                    }
                    if (n == -4) {
                        continue;
                    }
                }
                return -1;
            }
        }
    }
    return 0;
}

s32 shotHitsDynamic(SVECTOR *pos, SVECTOR *d, s16 kind, s16 damage) {
    PointXZ pt[4];
    SVECTOR mid;
    Collider *b;
    s32 x2, x3, z2, z3;
    s16 top, bot;
    s32 range;
    s32 x0, z0, x1, z1;
    s32 dx, dz;
    s32 ax, az;
    s32 a, bb;
    s32 cw, sh, ch, sw;
    s32 ox, oz;
    s32 ex, ez;
    s16 hit;
    s16 n;
    s16 i;
    s16 k;
    s16 *tab;

    if (gDynamicColliderCount == 0) {
        return 0;
    }
    if ((pos->vx < 0 ? -pos->vx : pos->vx) >= 0x4000 || (pos->vz < 0 ? -pos->vz : pos->vz) >= 0x4000) {
        return 0;
    }
    top = pos->vy + 10;
    bot = pos->vy - 10;
    mid.vx = pos->vx + (d->vx >> 1);
    mid.vy = pos->vy;
    mid.vz = pos->vz + (d->vz >> 1);
    switch (gLevel) {
    case 0:
        range = 0x800;
        break;
    case 3:
    case 8:
    case 13:
    case 18:
    case 22:
        range = 9999;
        break;
    default:
        range = 0x500;
        break;
    }
    i = 0;
    x0 = pos->vx;
    z0 = pos->vz;
    dx = d->vx;
    dz = d->vz;
    x1 = x0 + dx;
    z1 = z0 + dz;
    x2 = x1 - dz;
    z2 = z1 + dx;
    x3 = x0 - dz;
    z3 = z0 + dx;
    for (; i < gDynamicColliderCount; i++) {
        b = gDynamicColliders[i];
        if (b->y > top || b->y + b->h < bot) {
            continue;
        }
        if (manhattanXZ(&mid, b) > range) {
            continue;
        }
        hit = 0;
        if (!(b->rot.vy & 0x7FF)) {
            ax = mid.vx - b->x;
            az = mid.vz - b->z;
            ex = abs(ax) - 250;
            ox = b->w - ex;
            ez = abs(az) - 250;
            oz = b->d - ez;
            if (ox > 0 && oz > 0) {
                hit = -1;
            }
        } else {
            hit = -1;
        }
        if (!hit) {
            continue;
        }
        tab = gSinTable;
        a = tab[(b->rot.vy + 0x400) & 0xFFF];
        bb = tab[(b->rot.vy + 0x800) & 0xFFF];
        cw = a * b->w;
        sh = bb * b->d;
        ch = a * b->d;
        sw = bb * b->w;
        ax = (cw + sh) >> 12;
        az = (sw - ch) >> 12;
        pt[0].x = b->x - ax;
        pt[0].z = b->z - az;
        pt[2].x = b->x + ax;
        pt[2].z = b->z + az;
        ax = (cw - sh) >> 12;
        az = (sw + ch) >> 12;
        pt[1].x = b->x - ax;
        pt[1].z = b->z - az;
        pt[3].x = b->x + ax;
        pt[3].z = b->z + az;
        n = 0;
        for (k = 0; k < 4; k++) {
            bb = pt[k].z;
            if ((z0 - bb) * (x1 - x0) >= (x0 - pt[k].x) * (z1 - z0)) {
                n++;
            } else {
                n--;
            }
        }
        if ((n < 0 ? -n : n) == 4) {
            continue;
        }
        n = 0;
        for (k = 0; k < 4; k++) {
            bb = pt[k].z;
            if ((z1 - bb) * (x2 - x1) >= (x1 - pt[k].x) * (z2 - z1)) {
                n++;
            } else {
                n--;
            }
        }
        if (n == 4) {
            continue;
        }
        if (n == -4) {
            n = 0;
            for (k = 0; k < 4; k++) {
                bb = pt[k].z;
                if ((z0 - bb) * (x3 - x0) >= (x0 - pt[k].x) * (z3 - z0)) {
                    n++;
                } else {
                    n--;
                }
            }
            if (n == -4) {
                continue;
            }
        }
        b->attacker = kind;
        b->hit++;
        b->damage += damage;
        return -1;
    }
    return 0;
}
