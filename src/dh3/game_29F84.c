#include "common.h"
#include "psyq/libapi.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "dh3/game_29F84.h"
#include "dh3/game_3B178.h"
#include "dh3/game_types.h"
#include "dh3/game.h"
#include "dh3/engine/sound.h"
#include "dh3/engine/system.h"
#include "dh3/game_4C828.h"
#include "dh3/game_53BB8.h"
#include "dh3/game_6995C.h"
#include "dh3/game_6B424.h"
#include "dh3/gfx/draw.h"
#include "dh3/gfx/flat_poly.h"
#include "dh3/gfx/matrix.h"
#include "dh3/gfx/transform.h"
#include "dh3/level/level_setup.h"
#include "dh3/ui/results.h"
#include "dh3/ui/text.h"

void collideCarWallLines(Car *p);
extern s32 gFrameCount;
extern SVECTOR gZeroVec;
s16 drawModelAt(void *a, VECTOR *pos, s16 *rot);
void drawCarShadow(void *p);
void startOrbitCamera(void);
extern VECTOR gTempVec2;
extern s16 gDrawView;
extern s16 gLoadedLevel;
void cameraInitTask(void);
s16 randRange(s32);
extern s16 gSinTable[];
extern s16 gModelLight1;
extern s16 gModelLight2;
extern s16 gDebugView;
extern s16 gDebugTextY;
extern s32 gPad2PressedMapped;
extern u16 gMaskL2;
extern u16 gMaskR2;
extern s16 gDebugAngle;
extern void *gNextPrim;
void wipeInitTask(void);
void removeTasksByFlags(s16 mask);
void collideCarWalls(Car *p);
extern s16 gCarDamage;
void collideCarGround(Car *p);
void saveCarCorners(Car *p);
void slideOnSlope(Car *p);

extern u8 gRoadCellKinds[];

void moveToRoad(VECTOR *p) {
    u8 *tbl;
    s16 hit = 0;
    s16 pass;
    s16 d;

    tbl = gWalkableCells;
    pass = 1;
    do {
        for (d = 0x100; d < 0x1000; d += 0x100) {
            gTempVec2.vx = p->vx + d;
            gTempVec2.vz = p->vz;
            if (tbl[getMapCell(&gTempVec2) >> 12]) {
                hit = -1;
                p->vx += d;
                break;
            }
            gTempVec2.vx = p->vx - d;
            if (tbl[getMapCell(&gTempVec2) >> 12]) {
                hit = -1;
                p->vx -= d;
                break;
            }
            gTempVec2.vx = p->vx;
            gTempVec2.vz = p->vz - d;
            if (tbl[getMapCell(&gTempVec2) >> 12]) {
                hit = -1;
                p->vz -= d;
                break;
            }
            gTempVec2.vz = p->vz + d;
            if (tbl[getMapCell(&gTempVec2) >> 12]) {
                hit = -1;
                p->vz += d;
                break;
            }
        }
        tbl = gRoadCellKinds;
        if (hit) {
            return;
        }
    } while (pass--);
    p->vx = (p->vx / 4096) * 4096 + 0x800;
    p->vz = (p->vz / 4096) * 4096 + 0x800;
}

void addSpin(Car *p, s16 n) {
    if (p->steerLoss > 0x800) {
        p->spin += n * 25;
    }
}

void handbrakeTurn(void) {
    Car *o;
    CarStats *d;
    s16 dir;

    o = (Car *)gCurTask->vals;
    d = &gCarStats[o->type];
    if (o->airTime >= 9) {
        return;
    }
    if ((u16)o->padPressed & gMaskL2) {
        dir = -1;
    } else if ((u16)o->padPressed & gMaskR2) {
        dir = 1;
    } else {
        return;
    }
    gDiceKicks = 2;
    startSkidSound();
    if (o->speed < 0 && vecLength(&o->vel) < d->maxReverse + 10) {
        o->spin = dir * 260;
        o->speed = -o->speed;
        return;
    }
    if (o->gear >= 2) {
        if ((u16)o->padHeld & gMaskCross) {
            o->spin = dir * 180;
            addSpin(o, dir);
            o->speed = 0;
        } else {
            o->spin = dir * 260;
            addSpin(o, dir);
            o->speed = 0;
        }
    }
}

typedef struct {
    SVECTOR v[4];
    u8 pad20[0x44];
} CarStatsSprings;

extern s16 gLevelKeepOnRoad[];
extern s16 gDebugTextY;
extern SVECTOR gSlopeVec;
extern SVECTOR gZeroVec;

s16 updateSuspension(void) {
    Car *p = (Car *)gCurTask->vals;
    CarStatsSprings *c = (CarStatsSprings *)&gCarStats[p->type];
    s16 gravity = 0x20;
    VECTOR unused[2];
    SVECTOR unused2;
    s16 i;
    s16 j;
    s16 a;
    s32 h;

    if (gLoadedLevel == 12) {
        gravity = 0x40;
    }
    p->pos.vx = p->posFx.vx >> 5;
    p->pos.vy = p->posFx.vy >> 5;
    p->pos.vz = p->posFx.vz >> 5;
    transformPoint32(&p->rot, &c->v[0], &p->pos, &p->corners[0]);
    transformPoint32(&p->rot, &c->v[1], &p->pos, &p->corners[1]);
    transformPoint32(&p->rot, &c->v[2], &p->pos, &p->corners[2]);
    transformPoint32(&p->rot, &c->v[3], &p->pos, &p->corners[3]);
    p->airTime++;
    i = 0;
    do {
        p->cornerY[i] -= p->cornerVelY[i];
        p->corners[i].vy = p->cornerY[i] >> 5;
        if ((s16)getMapBlockId(&p->corners[i])) {
            h = (s16)getGroundHeight(&p->corners[i]) << 5;
        } else {
            h = p->posFx.vy;
        }
        if (h >= p->cornerY[i]) {
            if (p->airTime >= 9) {
                playSoundAtPos(randRange(2) + 10, &p->pos);
            }
            p->airTime = 0;
            p->cornerVelY[i] = (p->cornerY[i] - h) >> 1;
            p->cornerY[i] = h;
            if (p->cornerVelY[i] > -0x200) {
                p->cornerVelY[i] = 0;
            }
            gDebugTextY += 0x10;
            if (p->cornerVelY[i] < -0x800) {
                if (gLevelKeepOnRoad[gLoadedLevel] != 0) {
                    p->cornerVelY[i] = 0;
                    p->cornerY[i] = p->corners[i].vy << 5;
                    moveToRoad(&p->pos);
                    p->posFx.vx = p->pos.vx << 5;
                    p->posFx.vz = p->pos.vz << 5;
                }
            }
            if (p->cornerVelY[i] < -0x400) {
                p->cornerVelY[i] = -0x400;
            }
        }
        p->cornerVelY[i] += gravity;
        p->corners[i].vy = p->cornerY[i] >> 5;
        i++;
    } while (i < 4);
    if (p->speed < 0x50) {
        p->unk62 = 0;
    }
    gSlopeVec.vx = (c->v[1].vz - c->v[0].vz) << 4;
    gSlopeVec.vy = 0;
    gSlopeVec.vz = (p->corners[1].vy - p->corners[0].vy) << 4;
    a = angleXZ(&gSlopeVec, &gZeroVec);
    if (a != -1) {
        p->tilt.vx = (0x400 - a) & 0xFFF;
    }
    gSlopeVec.vz = (c->v[0].vx - c->v[2].vx) << 4;
    gSlopeVec.vy = 0;
    gSlopeVec.vx = (p->corners[2].vy - p->corners[1].vy) << 4;
    a = angleXZ(&gSlopeVec, &gZeroVec);
    if (a != -1) {
        p->tilt.vz = (a + 0x800) & 0xFFF;
    }
    p->pos.vy = (p->corners[0].vy + p->corners[1].vy + p->corners[2].vy + p->corners[3].vy + 2) >> 2;
    p->posFx.vy = p->pos.vy << 5;
    h = (s16)getGroundHeight(&p->pos);
    if (p->pos.vy < h && h - p->pos.vy > 0x200) {
        if (gLevelKeepOnRoad[gLoadedLevel] != 0) {
            moveToRoad(&p->pos);
            p->posFx.vx = p->pos.vx << 5;
            p->posFx.vz = p->pos.vz << 5;
        }
        j = 3;
        do {
            p->cornerY[j] = (p->corners[j].vy = p->pos.vy) << 5;
            p->cornerVelY[j] = 0;
        } while (j--);
    }
    p->tilt.vy = p->rot.vy;
    return p->airTime;
}

void updateBodyRoll(void) {
    Car *p = (Car *)gCurTask->vals;
    s32 h = vecLength(&p->vel);

    p->roll += p->rollSpeed;
    p->pitch += p->pitchSpeed;
    if (p->roll > 0x800) {
        p->roll = 0x800;
        p->rollSpeed = 0;
    }
    if (p->roll < -0x800) {
        p->roll = -0x800;
        p->rollSpeed = 0;
    }
    if (p->pitch > 0x800) {
        p->pitch = 0x800;
        p->pitchSpeed = 0;
    }
    if (p->pitch < -0x800) {
        p->pitch = -0x800;
        p->pitchSpeed = 0;
    }
    p->pitch = stepTowards(p->pitch, 0, 0x20);
    p->roll = stepTowards(p->roll, 0, 0x20);
    p->tilt.vx += p->pitch >> 6;
    p->tilt.vz += p->roll >> 6;
    if (p->pitchSpeed < 0x200 && p->pitch < 0) {
        p->pitchSpeed += 0x10;
    }
    if (p->pitchSpeed > -0x200 && p->pitch > 0) {
        p->pitchSpeed -= 0x10;
    }
    if (p->rollSpeed < 0x200 && p->roll < 0) {
        p->rollSpeed += 0x10;
    }
    if (p->rollSpeed > -0x200 && p->roll > 0) {
        p->rollSpeed -= 0x10;
    }
    if (p->rollSpeed > -0x200 && p->rollSpeed < 0x200) {
        p->rollSpeed -= p->steer * 3;
    }
    if (p->pitchSpeed > -0x320 && p->pitchSpeed < 0x200) {
        p->pitchSpeed -= p->speed - h;
    }
}

typedef struct {
    SVECTOR *v[3];
    u8 padC[6];
    u16 drawKind;
    void (*drawFunc)(void);
    u8 pad18[4];
} CarFace;

typedef struct {
    SVECTOR *verts;
    u16 nverts;
    u16 pad6;
    CarFace faces[1];
} CarModel;

void dentCar(s16 idx) {
    Car *p = (Car *)gCurTask->vals;
    SVECTOR rot;
    SVECTOR dirs[4] = { { -1, 0, 1 }, { -1, 0, -1 }, { 1, 0, -1 }, { 1, 0, 1 } };
    s16 dx = dirs[idx].vx;
    s16 dz = dirs[idx].vz;
    SVECTOR *v = ((CarModel *)gPlayerModel)->verts;
    s16 n = ((CarModel *)gPlayerModel)->nverts;

    if (p->dents[idx] < 2) {
        p->dents[idx]++;
        p->dentPts[idx].vx -= dx * 32;
        p->dentPts[idx].vz -= dz * 32;
        while (n--) {
            if (dx * v->vx > 0 && dz * v->vz > 0) {
                rot.vy = randRange(60) - 30;
                rot.vx = randRange(32) - 16;
                rot.vz = 0;
                rotMatrixXYZ(&rot, &gTempMatrix);
                ApplyMatrix(&gTempMatrix, v, &gTempVec2);
                v->vx = gTempVec2.vx;
                v->vz = gTempVec2.vz;
                v->vy = gTempVec2.vy;
            }
            v++;
        }
    }
}

void func_8002AC8C(void) {
}

void updateSiren(Car *p, s16 on) {
    if (gDrawView == 7) {
        return;
    }
    if (on != 0) {
        p->sirenTimer -= gFrameStep;
        if (p->sirenTimer < 0) {
            p->sirenTimer = 0x10;
            if (p->sirenOn != 0) {
                gModelLight1 = 1;
                gModelLight2 = 0;
                p->sirenOn = 0;
            } else {
                gModelLight1 = 0;
                gModelLight2 = 1;
                p->sirenOn = 1;
            }
            return;
        }
    }
    gModelLight1 = 0;
    gModelLight2 = 0;
}

typedef struct {
    s32 x0;
    s32 z0;
    s32 x1;
    s32 z1;
} MapZone;

extern u16 gMapZone1Count;
extern u16 gMapZone2Count;
extern MapZone gMapZones1[];
extern MapZone gMapZones2[];

s16 getMapZone(s32 x, s32 z) {
    s16 i;

    if (gGameMode == 5) {
        return 0;
    }
    i = gMapZone1Count;
    while (i--) {
        if (gMapZones1[i].x0 < x && x < gMapZones1[i].x1 && gMapZones1[i].z0 < z && z < gMapZones1[i].z1) {
            if (gDebugView != 0) {
                drawNumber(0x122, 0x28, i, 0x7D0, 0x7D0, gColorGreen, gColorGreen);
            }
            return 1;
        }
    }
    i = gMapZone2Count;
    while (i--) {
        if (gMapZones2[i].x0 < x && x < gMapZones2[i].x1 && gMapZones2[i].z0 < z && z < gMapZones2[i].z1) {
            if (gDebugView != 0) {
                drawNumber(0x122, 0x28, i, 0x7D0, 0x7D0, gColorGreen, gColorGreen);
            }
            return 2;
        }
    }
    return 0;
}

s16 flattenCar(step)
    s16 step;
{
    CarFace *f;
    SVECTOR *v;
    s16 n;
    s16 ret = 0;

    n = ((CarModel *)gPlayerModel)->nverts;
    v = ((CarModel *)gPlayerModel)->verts;
    while (n--) {
        v->vy = stepTowards(v->vy, 0, step);
        if (v->vy > 0) {
            ret = -1;
        }
        v++;
    }
    for (f = ((CarModel *)gPlayerModel)->faces; f->drawFunc != NULL; f++) {
        if (f->v[0]->vy == 0 && f->v[1]->vy == 0 && f->v[2]->vy == 0) {
            f->drawFunc = skipModelFace;
        } else if ((f->drawKind & 0x3F) == 12) {
            f->drawFunc = skipModelFace;
        } else if ((f->drawKind & 0x3F) == 13) {
            f->drawFunc = skipModelFace;
        }
    }
    return ret;
}

void carSinkTask(void) {
    Car *p = (Car *)gCurTask->vals;
    VECTOR v;

    updateSiren(p, (gMaskR1[2] & gPadMapped[0]) || (gMaskR1[0] & gPadMapped[0]));
    p->rot.vx = 0;
    p->rot.vz = 0;
    v.vx = p->pos.vx;
    v.vz = p->pos.vz;
    v.vy = lerp12(p->pos.vy + 0x800, p->pos.vy, p->slide);
    updateSiren(p, (gMaskR1[2] & gPadMapped[0]) || (gMaskR1[0] & gPadMapped[0]));
    drawDotColumn(&v);
    if (drawModelAt(gPlayerModel, &p->pos, &p->rot.vx)) {
        collideWithCars(gDrawOtz, p);
    }
    if (gLoadedLevel == 9 || gLoadedLevel == 3) {
        p->cell = (gMapBlocks[((p->pos.vx >> 12) & 0x3F) + ((p->pos.vz >> 6) & 0x1FC0)].block->cells + (((p->pos.vx & 0xFFF) >> 8) + ((p->pos.vz & 0xFFF) >> 8) * 16))->flags;
        if ((p->cell & 0xF000) == 0xF000) {
            p->posFx.vx += (p->vel.vx * p->slide * gFrameStep) >> 12;
            p->posFx.vz += (p->vel.vz * p->slide * gFrameStep) >> 12;
        }
    }
    p->pos.vx = p->posFx.vx >> 5;
    p->pos.vz = p->posFx.vz >> 5;
    p->slide = stepTowards(p->slide, 0, gFrameStep << 6);
    flattenCar(lerp12(4, 2, p->slide));
    p->externalView = -1;
    p->sinkTime += gFrameStep;
    if (p->sinkTime > 240 && gStageOver == 0) {
        if (gOptions->infiniteLives == 0) {
            gLives--;
        }
        removeTasksByFlags(0x20);
        clearEnemyIds();
        removeTasksByFlags(0x20);
        resetCarList();
        initVoices();
        initSpawners();
        gTaskPtrs1[0]->func = cameraInitTask;
        placePlayer();
    }
}

void steerSpin(void) {
    u8 unused[1];
    Car *p = gPlayerCar;
    s16 v = p->spin;

    if (abs(v) < 0x80) {
        p->spin = v + p->steer;
    }
}

void drawDebugMeter(s16 y, s16 value) {
    TILE *t = gNextPrim;
    TILE *p = t;

    if ((u8 *)t - gPrimStart > 0xD7CFU) {
        return;
    }
    t->x0 = (value * 120) / 256 + 80;
    t->y0 = y - 1;
    t->w = 2;
    t->h = 14;
    t->r0 = 0xFF;
    t->g0 = 0xFF;
    t->b0 = 0xFF;
    SetTile(t);
    t++;
    AddPrim(gCurOt, p);
    t->x0 = 110;
    t->y0 = y;
    t->w = 60;
    t->h = 12;
    t->r0 = 0;
    t->g0 = 0xFF;
    t->b0 = 0;
    SetTile(t);
    AddPrim(gCurOt, t++);
    t->x0 = 80;
    t->y0 = y;
    t->w = 120;
    t->h = 12;
    t->r0 = 0xFF;
    t->g0 = 0;
    t->b0 = 0;
    SetTile(t);
    AddPrim(gCurOt, t++);
    gNextPrim = t;
    drawNumber(0xD6, y + 6, value, 0x400, 0x200, gColorWhite, gColorGreen);
}

typedef struct {
    u8 pad0[0x36];
    s16 maxSpeed;
    u8 pad38[0x18];
    void (*unk50)(void);
    u8 pad54[0x10];
} CarStatsTask;

extern s16 gPadTypes;
extern s16 gPedals;
extern s16 gBrakePedal;
extern s16 gTextOt;
extern s16 gScoreScreenOn;
extern s16 gPlayerZone;
extern volatile s32 gPadMapped[];
extern u8 gPlayerModel[];
void playBigCrash(void *p);
void skipToNextBomb(void);
void restartStage(void);
void drawWiper(void);
void wipeInitTask(void);
void driveCar();
void collideCarWallLines();

s16 gDebugMeterPos[4] = { 0xF0, 0x14 };
s16 gTurboMeterPos[4] = { 0x109, 0xD2 };

void carTask(void) {
    Car *p = (Car *)gCurTask->vals;
    CarStatsTask *row = (CarStatsTask *)&gCarStats[p->type];
    s16 mode;
    s32 n;
    s16 ang;
    s16 i;
    s32 size;
    s32 rot;
    s32 t;

    if (p == gPlayerCar) {
        if (gGameMode == 5) {
            mode = 1;
        } else {
            mode = gPadTypes;
        }
    } else {
        mode = 1;
    }
    if (mode == 3) {
        drawRotatedTile(gDebugMeterPos, 0x27F, 4, 20, (p->steer - p->spin) * 12);
        if (gDebugView != 0) {
            drawDebugMeter(0xC4, gPedals);
            drawDebugMeter(0xD3, gBrakePedal);
        }
    }
    if (gEngineOn == 0) {
        startEngineSounds();
    }
    if (gGameMode != 5) {
        if (gTurbos != 0 || p->turboCooldown != 0) {
            p->turboCooldown = stepTowards(p->turboCooldown, 0, gFrameStep);
            gTurboMeterPos[1] = 200;
            t = p->turbo;
            if (t != 0) {
                rot = t << 7;
                size = lerp12(0, 20, (t << 12) / 300);
            } else {
                rot = 0;
                size = 20;
            }
            n = abs(gFrameCount / 2) % 30;
            if (n >= 16) {
                n = 30 - n;
                rot += 0x800;
            }
            drawRotatedTile(gTurboMeterPos, n + 0x1C0, 2, size, rot);
            size = size * 5000 >> 12;
            drawRotatedSprite(gTurboMeterPos, 0x261, 2, size, -gFrameCount * 50);
            drawRotatedSprite(gTurboMeterPos, 0x26F, 2, size, -gFrameCount * 48);
        }
        if (gTurbos != 0) {
            gTextOt = 2;
            drawNumber(gTurboMeterPos[0] + 0x1C, gTurboMeterPos[1], gTurbos, 0x400, 0x400, gColorRed, gColorGold);
            if ((gMaskCircle & *(volatile s32 *)gPadPressedMapped) && p->turbo == 0) {
                playPickupSpeech();
                gPlayerCar->gear = 1;
                gPlayerCar->cornerVelY[0] -= 0x200;
                gPlayerCar->cornerVelY[3] -= 0x200;
                gPlayerCar->speed = row->maxSpeed >> 12;
                p->turbo = 300;
                p->turboCooldown = 300;
                playScrapeSound(p, gTempVec2.vx);
                createSkidMarks(gTaskPtrs1[3], 0x20);
                createFlameTrail(gTaskPtrs1[3], 0x20);
                playGearSound();
                gTurbos--;
            }
        }
    }
    if (gOptions->jumpCheat != 0 && (gMaskCircle & *(volatile s32 *)gPadPressedMapped) && p->airTime < 8) {
        gPlayerCar->cornerVelY[3] = gPlayerCar->cornerVelY[0] = -1300;
        gPlayerCar->cornerVelY[2] = gPlayerCar->cornerVelY[1] = -1100;
        createBlastRing(&gPlayerCar->pos, 0xF0, 0x32);
        playBigCrash(&gPlayerCar->pos);
        gScreenShake = 0x1000;
    }
    if (p->velYaw != -1) {
        p->velYaw = snapPlayerVelocity();
        p->spin = 0;
        p->steer = 0;
        p->rot.vy = stepAngleTowards(p->rot.vy, p->velYaw, gFrameStep * 8);
        if (p->rot.vy == p->velYaw) {
            p->velYaw = -1;
        }
    }
    if (gDebugView != 0) {
        if (gMaskCircle & *(volatile s32 *)&gPad2PressedMapped) {
            skipToNextBomb();
        }
        if (gMaskSquare & *(volatile s32 *)&gPad2PressedMapped) {
            initSpawners();
            restartStage();
        }
    }
    drawWiper();
    if (gDebugView != 0) {
        drawNumber(100, 180, p->pos.vx / 4096, 0x400, 0x200, gColorWhite, gColorRed);
        drawNumber(160, 180, p->pos.vz / 4096, 0x400, 0x200, gColorWhite, gColorRed);
        drawNumber(220, 180, gDebugAngle, 0x400, 0x200, gColorGreen, gColorRed);
    }
    if (p->turbo != 0) {
        p->turbo -= gFrameStep;
        if (p->turbo < 0) {
            p->turbo = 0;
        }
    }
    p->wallHitTimer = stepTowards(p->wallHitTimer, 0, 1);
    p->skidTimer = stepTowards(p->skidTimer, 0, 1);
    p->lastVelX = p->vel.vx;
    p->lastVelY = p->vel.vy;
    p->lastVelZ = p->vel.vz;
    gPlayerZone = getMapZone(p->pos.vx, p->pos.vz);
    p->lookAhead = (p->speed >> 5) * 16 + 0x200;
    ang = (u16)p->tilt.vz;
    p->tilt.vz -= p->spin / 2;
    if (p->externalView != 0) {
        p->pos.vy += gSinTable[(u16)p->tilt.vz & 0x7FF] * 35 >> 10;
        updateSiren(p, (gMaskR1[2] & gPadMapped[0]) || (gMaskR1[0] & gPadMapped[0]));
        if (drawModelAt(gPlayerModel, &p->pos, &p->tilt.vx) && collideWithCars(gDrawOtz, p)) {
            playCrashSound(&p->pos, 2);
        }
        drawCarShadow(p);
    } else if (collideWithCars(0, p)) {
        playCrashSound(&p->pos, 2);
    }
    p->tilt.vz = ang;
    ((CarStatsTask *)gCarStats)[p->type].unk50();
    p->cell = (gMapBlocks[((p->pos.vx >> 12) & 0x3F) + ((p->pos.vz >> 6) & 0x1FC0)].block->cells + (((p->pos.vx & 0xFFF) >> 8) + ((p->pos.vz & 0xFFF) >> 8) * 16))->flags;
    if ((p->cell & 0xF000) == 0xF000 && abs(p->pos.vy - (s16)getGroundHeight(&p->pos)) < 0x40) {
        p->slide = 0x1000;
        p->pos.vy = (s16)getGroundHeight(&p->pos);
        p->sinkTime = 0;
        gSpeechLocked = 43;
        gEngineOn = 0;
        playGearSound();
        gCurTask->func = carSinkTask;
        startOrbitCamera();
        return;
    }
    for (i = 0; i < gFrameStep; i++) {
        if (mode == 0) {
            p->padHeld = gPadMapped[0];
            p->padPressed = *(volatile s32 *)gPadPressedMapped;
        } else {
            p->padHeld = gPadMapped[0];
            p->padPressed = *(volatile s32 *)gPadPressedMapped;
        }
        if (gGameMode == 5) {
            p->padHeld = 0;
            p->padPressed = 0;
            followPath();
            if (p->slowing != 0 && gScoreScreenOn != 1 && createPlainTask(wipeInitTask, 0x58) != NULL) {
                gScoreScreenOn = 1;
                gEndReason = 2;
            }
        }
        driveCar();
        collideCarWallLines(p);
        collideCarWalls(p);
        collideCarGround(p);
        updateSuspension();
        updateBodyRoll();
        slideOnSlope(p);
        saveCarCorners(p);
    }
}

INCLUDE_SDATA("asm/dh3/nonmatchings/game_29F84", D_800B5790);

typedef struct {
    u8 data[6000];
} ModelBuffer;

void copyModel(PackedModel *src, PackedModel *dst) {
    PackedModelPrim *p;
    s32 delta;
    s32 base;

    dst->unk4 = src->unk4;
    *(ModelBuffer *)dst = *(ModelBuffer *)src;
    p = dst->prims;
    base = dst->base;
    delta = (u8 *)dst - (u8 *)src;
    dst->base = base + delta;
    while (p->next != 0) {
        p->v[0] += delta;
        p->v[1] += delta;
        p->v[2] += delta;
        if (p->v[3] != -1) {
            p->v[3] += delta;
        }
        p++;
    }
}

extern s16 gBloodOnScreen;
extern s16 gWiperDir;
extern s16 gWiperAngle;
extern s16 gWiperSpeed;
extern VECTOR gBombPoints[];
extern void *gCarModels[];
extern u8 gPlayerModel[];
void copyModel();
void getModelSize(s16 id, s32 *box);

void initPlayerCar(void) {
    Car *p = (Car *)gCurTask->vals;
    Car *pl;

    pl = (Car *)gPlayerCarTask->vals;
    p->unk194 = gCurTask->args[0];
    p->localVelZ = 0;
    p->localVelX = 0;
    p->localVelY = 0;
    p->slowing = 0;
    gWiperAngle = 0x400;
    gWiperDir = 1;
    gBloodOnScreen = 0;
    gWiperSpeed = 0x3C;
    p->unk158 = 1;
    gPlayerCar = pl;
    p->rot.vy = gBombPoints[0].vy;
    clearEnemyIds();
    getModelSize(0x16, &p->size.vx);
    initCar(2, p);
    p->pathPoint = 0;
    p->enemyKind = -1;
    p->startPos.vx = p->pos.vx;
    p->startPos.vy = p->pos.vy;
    p->startPos.vz = p->pos.vz;
    p->startYaw = p->rot.vy;
    copyModel(gCarModels[p->type], (void *)gPlayerModel);
    carTask();
    gCurTask->func = carTask;
}

typedef struct {
    SVECTOR v[4];
    u8 pad20[0x44];
} CarStatsInit;

typedef struct {
    s16 state;
    s16 unk2;
} CarFloor;

extern CarFloor gCarStartStates[];
extern s16 gCarDamage;
extern s16 gUnusedCarInit;
extern s16 gEngineState;
extern s16 gEngineRev;
extern s16 gLastSpeed;
extern s16 gEngineTime;
void saveCarCorners();

void initCar(s16 type, void *p) {
    CarStatsInit *c = (CarStatsInit *)&gCarStats[type];
    s16 i;
    s16 floor;
    s16 ang;

    if (p == gPlayerCar) {
        gCarDamage = 0;
        gUnusedCarInit = 0;
        gEngineState = 0;
        gEngineRev = 450;
        gLastSpeed = 0;
        gEngineTime = 0;
        if (gOptions->view == 7) {
            gOptions->view = 6;
        }
    }
    floor = gCarStartStates[type].state;
    ang = ((Car *)p)->rot.vy;
    ((Car *)p)->wallHitTimer = 0;
    ((Car *)p)->skidTimer = 0;
    ((Car *)p)->vel.vx = 0;
    ((Car *)p)->vel.vy = 0;
    ((Car *)p)->vel.vz = 0;
    ((Car *)p)->cutscene = 0;
    ((Car *)p)->rot.vx = 0;
    ((Car *)p)->rot.vz = 0;
    ((Car *)p)->tilt.vx = 0;
    ((Car *)p)->tilt.vz = 0;
    ((Car *)p)->unk172 = 0;
    ((Car *)p)->velYaw = -1;
    ((Car *)p)->pitch = 0;
    ((Car *)p)->roll = 0;
    ((Car *)p)->pitchSpeed = 0;
    ((Car *)p)->rollSpeed = 0;
    ((Car *)p)->unk62 = 0;
    ((Car *)p)->gear = 0;
    ((Car *)p)->speed = 0;
    ((Car *)p)->spin = 0;
    ((Car *)p)->unk18E = 0;
    ((Car *)p)->steer = 0;
    ((Car *)p)->type = type;
    ((Car *)p)->unk122 = 0;
    ((Car *)p)->steerLoss = 0;
    ((Car *)p)->unk190 = 0;
    ((Car *)p)->steerPull = 0;
    ((Car *)p)->sirenTimer = 8;
    ((Car *)p)->turbo = 0;
    ((Car *)p)->state = floor;
    ((Car *)p)->tilt.vy = ang;
    ((Car *)p)->turboCooldown = 0;
    ((Car *)p)->pos.vx = ((Car *)p)->posFx.vx >> 5;
    ((Car *)p)->pos.vz = ((Car *)p)->posFx.vz >> 5;
    ((Car *)p)->posFx.vy = (s16)getGroundHeight(&((Car *)p)->pos) << 5;
    ((Car *)p)->pos.vy = ((Car *)p)->posFx.vy >> 5;
    c->v[0].vx = -((Car *)p)->size.vx >> 12;
    c->v[1].vx = -((Car *)p)->size.vx >> 12;
    c->v[2].vx = ((Car *)p)->size.vx >> 12;
    c->v[3].vx = ((Car *)p)->size.vx >> 12;
    c->v[0].vz = ((Car *)p)->size.vz >> 12;
    c->v[1].vz = -((Car *)p)->size.vz >> 12;
    c->v[2].vz = -((Car *)p)->size.vz >> 12;
    c->v[3].vz = ((Car *)p)->size.vz >> 12;
    PushMatrix();
    i = 0;
    do {
        transformPoint32(&((Car *)p)->rot, &c->v[i], &((Car *)p)->pos, &((Car *)p)->corners[i]);
        ((Car *)p)->prevCorners[i].vx = ((Car *)p)->corners[i].vx;
        ((Car *)p)->prevCorners[i].vz = ((Car *)p)->corners[i].vz;
        ((Car *)p)->corners[i].vy = ((Car *)p)->prevCorners[i].vy = (s16)getGroundHeight(&((Car *)p)->corners[i]);
        ((Car *)p)->cornerVelY[i] = 0;
        ((Car *)p)->cornerY[i] = ((Car *)p)->corners[i].vy << 5;
        ((Car *)p)->dentPts[i].vx = gCarStats[((Car *)p)->type].pts[i].vx;
        ((Car *)p)->dentPts[i].vz = gCarStats[((Car *)p)->type].pts[i].vz;
        ((Car *)p)->dents[i] = 0;
        i++;
    } while (i < 4);
    PopMatrix();
    saveCarCorners(p);
}

void carHoldTask(void) {
    Car *p = (Car *)gCurTask->vals;

    p->rot.vx = 0;
    p->rot.vz = 0;
    updateSiren(p, (gMaskR1[2] & gPadMapped[0]) || (gMaskR1[0] & gPadMapped[0]));
    if (drawModelAt(gPlayerModel, &p->pos, &p->rot.vx)) {
        collideWithCars(gDrawOtz, p);
    }
    drawCarShadow(p);
}

void resetSteerLoss(void) {
    s16 *d = (s16 *)gTaskPtrs1[3]->vals;

    d[0xB0] = 0;
}
