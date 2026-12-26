#include "common.h"
#include "psyq/libgte.h"
#include "task.h"
#include "dh3/game_types.h"
#include "dh3/game.h"
#include "dh3/engine/sound.h"
#include "dh3/engine/system.h"
#include "dh3/game_53BB8.h"
#include "dh3/game_6995C.h"
#include "dh3/gfx/transform.h"
#include "dh3/ui/results.h"

s16 randRange(s32);
void releaseMapObj(s32 arg);

typedef struct {
    u8 pad0[0x10];
    VECTOR rotorPos;
    u8 pad20[2];
    s16 rotorYaw;
    u8 pad24[4];
    s32 sizeX;
    u8 pad2C[4];
    s32 sizeZ;
    u8 pad34[0x24];
    PickupSrc *mapObj;
    VECTOR from;
    VECTOR cur;
    VECTOR to;
    VECTOR exit;
    VECTOR target;
    s16 time;
    s16 groundY;
    s16 progress;
    s16 yaw;
    s16 drawn;
    s16 leaving;
    s16 voice;
} Heli;

extern char gTextHeliCam[];
extern s16 drawText(s32 x, s32 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);
extern char *getText(char *);
void updateMapView(void);

void heliIntroTask(void) {
    Heli *o = (Heli *)gTaskPtrs1[20]->vals;
    Camera *d = (Camera *)gCurTask->vals;
    Heli *c;
    VECTOR mid;
    s32 y;

    gPlayerCar->externalView = -1;
    if (gTaskPtrs1[9] == NULL) {
        gCurTask->func = gCurTask->saved;
        return;
    }
    y = 0xE6;
    if (gSaveData->usRelease != 0) {
        y = 0xD0;
    }
    drawText(200, y, getText(gTextHeliCam), 0x708, 0x320, gColorGreen, gColorGreen);
    c = (Heli *)gTaskPtrs1[9]->vals;
    c->progress = 0x1000;
    c->to.vy += gFrameStep * 2;
    gCameraPos.vx = c->cur.vx;
    gCameraPos.vy = c->cur.vy;
    gCameraPos.vz = c->cur.vz;
    mid.vx = (o->rotorPos.vx + gPlayerCar->pos.vx) >> 1;
    mid.vy = (o->rotorPos.vy + gPlayerCar->pos.vy) >> 1;
    mid.vz = (o->rotorPos.vz + gPlayerCar->pos.vz) >> 1;
    lookAtAngles32(&mid, &gCameraPos, &gCameraRot);
    d->heliTime += gFrameStep;
    updateViewMatrix();
    updateMapView();
    if (d->heliTime > 0xB4) {
        c->drawn = -1;
        c->leaving = -1;
        gPlayerCar->cutscene = 0;
        gCurTask->func = gCurTask->saved;
    } else {
        c->drawn = 0;
    }
}

extern s16 gShadowTex;
extern s16 D_800B619C;

void heliLeaveTask(void) {
    Heli *p = (Heli *)gCurTask->vals;
    SVECTOR off = { 0, 500, 340 };
    SVECTOR rot;
    VECTOR v;
    VECTOR *c = &p->cur;
    s16 d;

    p->cur.vx = lerp12(p->to.vx, p->exit.vx, p->progress);
    p->cur.vy = lerp12(p->to.vy, p->exit.vy, p->progress);
    p->cur.vz = lerp12(p->to.vz, p->exit.vz, p->progress);
    p->cur.vx += (gSinTable[(p->time * 25) & 0xFFF] >> 7);
    p->cur.vy += (gSinTable[(p->time * 12) & 0xFFF] >> 6);
    p->cur.vy += (gSinTable[(p->time * 22) & 0xFFF] >> 6);
    p->cur.vz += (gSinTable[(p->time * 14) & 0xFFF] >> 7);
    setVoicePos(c, p->yaw, p->voice);
    d = distanceXZ32(c, &p->to);
    p->yaw = stepAngleTowards(p->yaw, (s16)angleXZ32(c, &p->target), gFrameStep * 16);
    rot.vy = p->yaw + (gSinTable[(p->time * 17) & 0xFFF] >> 5);
    rot.vx = (gSinTable[(p->time * 15) & 0xFFF] >> 6);
    rot.vz = (gSinTable[(p->time * 13) & 0xFFF] >> 6);
    D_800B619C = (p->cur.vx + p->cur.vz) / 16;
    if (drawModelAt(gCarModels[20], c, &rot.vx) == 0) {
        if (p->progress > 0x2000) {
            stopVoiceSafe(p->voice);
            removeCurrentTask();
            return;
        }
    } else {
        transformPointYZX32(&rot, &off, c, &v);
        drawDotColumn(&v);
        drawFlatMesh((FlatPrim *)gCarModels[21], &v, &gTempPos);
        p->rotorPos.vx = v.vx;
        p->rotorPos.vy = v.vy;
        p->rotorPos.vz = v.vz;
        gShadowTex = 0x6388;
        p->rotorYaw = rot.vy;
        drawCarShadow(p);
    }
    d >>= 7;
    if (d < 4) {
        d = 4;
    }
    if (d > 128) {
        d = 128;
    }
    p->progress += d * gFrameStep;
}

void heliTask(void) {
    Heli *p = (Heli *)gCurTask->vals;
    SVECTOR off = { 0, 500, 340 };
    SVECTOR rot;
    VECTOR v;
    VECTOR *c = &p->cur;
    s16 hit;
    s16 d;

    p->cur.vx = lerp12(p->from.vx, p->to.vx, p->progress);
    p->cur.vy = lerp12(p->from.vy, p->to.vy, p->progress);
    p->cur.vz = lerp12(p->from.vz, p->to.vz, p->progress);
    p->cur.vx += (gSinTable[(p->time * 25) & 0xFFF] >> 7);
    p->cur.vy += (gSinTable[(p->time * 12) & 0xFFF] >> 6);
    p->cur.vy += (gSinTable[(p->time * 22) & 0xFFF] >> 6);
    p->cur.vz += (gSinTable[(p->time * 14) & 0xFFF] >> 7);
    setVoicePos(c, p->yaw, p->voice);
    d = distanceXZ32(c, &p->to);
    p->yaw = stepAngleTowards(p->yaw, (s16)angleXZ32(c, &p->target) + 0x800, gFrameStep * 16);
    rot.vy = p->yaw + (gSinTable[(p->time * 17) & 0xFFF] >> 5);
    rot.vx = (gSinTable[(p->time * 15) & 0xFFF] >> 6);
    rot.vz = (gSinTable[(p->time * 13) & 0xFFF] >> 6);
    if (p->drawn != 0) {
        hit = drawModelAt(gCarModels[20], c, &rot.vx);
        if (hit) {
            transformPointYZX32(&rot, &off, c, &v);
            drawDotColumn(&v);
            drawFlatMesh((FlatPrim *)gCarModels[21], &v, &gTempPos);
            p->rotorPos.vx = v.vx;
            p->rotorPos.vy = v.vy;
            p->rotorPos.vz = v.vz;
            gShadowTex = 0x6388;
            p->rotorYaw = rot.vy;
            drawCarShadow(p);
        }
    } else {
        hit = -1;
    }
    p->progress = stepTowards(p->progress, 0x1000, (d >> 8) * gFrameStep);
    p->time += gFrameStep;
    if (gStageOver != 0) {
        releaseMapObj(p->mapObj);
        p->progress = 0;
        gCurTask->func = heliLeaveTask;
        return;
    }
    if (p->leaving != 0) {
        releaseMapObj(p->mapObj);
        p->progress = 0;
        gCurTask->func = heliLeaveTask;
    }
    if (gTaskPtrs1[20] == NULL && hit == 0 && distanceXZ32(&p->cur, &gCameraPos) > 0x2000) {
        stopVoiceSafe(p->voice);
        releaseMapObj(p->mapObj);
        removeCurrentTask();
    }
}

void heliTask(void);

void heliInitTask(void) {
    Heli *o = (Heli *)gCurTask->vals;
    Heli *t;
    s32 dx;
    s32 dz;

    if (gTaskPtrs1[20] != NULL) {
        t = (Heli *)gTaskPtrs1[20]->vals;
        dx = o->from.vx - t->rotorPos.vx;
        dz = o->from.vz - t->rotorPos.vz;
        if ((dx < 0 ? -dx : dx) > (dz < 0 ? -dz : dz)) {
            o->from.vz = t->rotorPos.vz;
            o->to.vz = t->rotorPos.vz;
            o->exit.vz = t->rotorPos.vz;
            if (dx > 0) {
                o->to.vx = t->rotorPos.vx - 0xBE8;
                o->exit.vx = t->rotorPos.vx - 0x2000;
                o->from.vx = t->rotorPos.vx + 0x2000;
                o->yaw = 0x400;
            } else {
                o->to.vx = t->rotorPos.vx + 0xBE8;
                o->exit.vx = t->rotorPos.vx + 0x2000;
                o->from.vx = t->rotorPos.vx - 0x2000;
                o->yaw = 0xC00;
            }
        } else {
            o->from.vx = t->rotorPos.vx;
            o->exit.vx = t->rotorPos.vx;
            o->to.vx = t->rotorPos.vx;
            if (dz > 0) {
                o->to.vz = t->rotorPos.vz - 0xBE8;
                o->exit.vz = t->rotorPos.vz - 0x2000;
                o->from.vz = t->rotorPos.vz + 0x2000;
                o->yaw = 0;
            } else {
                o->to.vz = t->rotorPos.vz + 0xBE8;
                o->exit.vz = t->rotorPos.vx + 0x2000;
                o->from.vz = t->rotorPos.vz - 0x2000;
                o->yaw = 0x800;
            }
        }
        o->to.vy = t->rotorPos.vy;
        o->exit.vy = t->rotorPos.vy + 0x800;
        o->progress = 0;
        o->leaving = 0;
        o->to.vy += 0x190;
        o->target.vx = t->rotorPos.vx;
        o->target.vy = t->rotorPos.vy;
        o->target.vz = t->rotorPos.vz;
        gTaskPtrs1[9] = gCurTask;
        gSoundReq.pan = 0;
        gSoundReq.pitchExtra = 0;
        gSoundReq.volume = 0;
        gSoundReq.unk12 = 0x1000;
        gSoundReq.pitch = 0x1000;
        gSoundReq.sound = 0x29;
        gSoundReq.unk16 = 0;
        gSoundReq.unk18 = 0;
        gSoundReq.unk19 = 100;
        gSoundReq.unk1A = 200;
        o->voice = playSound(&gSoundReq, (s32)idleVoice);
        gCurTask->func = heliTask;
    } else if (distanceXZ32(&o->from, &gPlayerCar->pos) > 0x3000 && ++o->time >= 0x1F) {
        releaseMapObj(o->mapObj);
        removeCurrentTask();
    }
}

void heliInitTask(void);

void createHeli(s16 x, s16 z, PickupSrc *src) {
    struct Task *t;
    Heli *p;

    if (gStageOver == 0) {
        t = createPlainTask(heliInitTask, 0xBC);
        if (t != NULL) {
            src->hasSpawner = 0;
            t->flags = 0x21;
            p = (Heli *)t->vals;
            p->voice = -1;
            p->mapObj = src;
            p->sizeX = 0x12C000;
            p->sizeZ = 0x2BC000;
            p->from.vx = x << 9;
            p->from.vz = z << 9;
            p->groundY = getGroundHeight(&p->from);
            p->from.vy = (s16)getGroundHeight(&p->from) + 0xFD0;
            p->time = 0;
            p->drawn = -1;
            p->leaving = 0;
            p->progress = 0;
        }
    }
}

extern s16 gGlowRadii[];
extern s16 gGlowAngles[];

void initGlowTables(void) {
    s16 i = 0x7F;

    do {
        gGlowRadii[i] = randRange(0x200) + 0x100;
        gGlowAngles[i] = randRange(0xFFF);
    } while (i--);
}

extern CVECTOR D_800B59E0;

void drawDotColumn(pos)
VECTOR *pos;
{
    SVECTOR v;
    CVECTOR unused = D_800B59E0;
    TILE_1 *start;
    TILE_1 *prim;
    s16 y;
    s16 h;
    s16 t;
    s16 i;

    if ((u32)((u8 *)gNextPrim - gPrimStart) > 0xD1FF) {
        return;
    }
    PushMatrix();
    y = getGroundHeight(pos);
    gRelPos.vx = pos->vx - gCameraPos.vx;
    gRelPos.vz = pos->vz - gCameraPos.vz;
    gRelPos.vy = y - gCameraPos.vy;
    ApplyMatrix(&gViewMatrix, &gRelPos, &gTempVec);
    SetRotMatrix(&gViewMatrix);
    TransMatrix(&gViewMatrix, &gTempVec);
    SetTransMatrix(&gViewMatrix);
    h = pos->vy - y;
    if (h >= 0 && h <= 0x1400) {
        t = (h - 0x400) * 4;
        if (t < 0) {
            t = 0;
        }
        if (t > 0x1000) {
            t = 0x1000;
        }
        i = lerp12(0x80, 0, t);
        start = (TILE_1 *)gNextPrim;
        prim = start;
        while (i--) {
            v.vx = gSinTable[gGlowAngles[i] & 0xFFF] * gGlowRadii[i] >> 12;
            v.vz = gSinTable[(gGlowAngles[i] + 0x400) & 0xFFF] * gGlowRadii[i] >> 12;
            v.vy = abs(gSinTable[(gGlowRadii[i] * 8) & 0xFF8] * gGlowRadii[i]) >> 16;
            gOtz = RotTransPers(&v, (s32 *)&start->x0, &gGteP, &gGteFlag);
            if (gOtz > 8 && !(gGteFlag & ~0x1FFF)) {
                prim->r0 = i + 0x40;
                prim->g0 = i + 0x40;
                prim->b0 = i + 0x20;
                SetTile1(start);
                AddPrim(gCurOt + (gOtz >> 3), prim++);
                start++;
            }
            gGlowRadii[i] += 0x20;
            if (gGlowRadii[i] > 0x400) {
                gGlowRadii[i] = randRange(0x200) + 0x100;
                gGlowAngles[i] = randRange(0xFFF);
            }
        }
        gNextPrim = (void *)start;
    }
    PopMatrix();
}

INCLUDE_SDATA("asm/dh3/nonmatchings/game_6995C", D_800B59E0);
