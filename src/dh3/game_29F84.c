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

void collideCarWallLines(Unk8001F1DC *p);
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
extern s16 D_800B5718;
extern void *gNextPrim;
void wipeInitTask(void);
void removeTasksByFlags(s16 mask);
void collideCarWalls(Unk80026D44 *p);
extern s16 gCarDamage;
void collideCarGround(Unk800272DC *p);
void saveCarCorners(Unk80027744 *p);
void slideOnSlope(Unk80027794 *p);

extern u8 D_80091E20[];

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
        tbl = D_80091E20;
        if (hit) {
            return;
        }
    } while (pass--);
    p->vx = (p->vx / 4096) * 4096 + 0x800;
    p->vz = (p->vz / 4096) * 4096 + 0x800;
}

typedef struct {
    u8 pad0[0x118];
    s16 spin;
    u8 pad11A[0x46];
    s16 unk160;
} Unk8002A190;

void addSpin(Unk8002A190 *p, s16 n) {
    if (p->unk160 > 0x800) {
        p->spin += n * 25;
    }
}

typedef struct {
    u8 pad0[8];
    s16 type;
    u8 padA[0x56];
    s16 speed;
    u8 pad62[0x42];
    SVECTOR vel;
    u8 padAC[0x6A];
    s16 unk116;
    s16 spin;
    u8 pad11A[0x32];
    s16 airTime;
    u16 padHeld;
    u16 padPressed;
} Unk8002A1D0_Obj;

void handbrakeTurn(void) {
    Unk8002A1D0_Obj *o;
    Unk80092480 *d;
    s16 dir;

    o = (Unk8002A1D0_Obj *)gCurTask->vals;
    d = &gCarStats[o->type];
    if (o->airTime >= 9) {
        return;
    }
    if (o->padPressed & gMaskL2) {
        dir = -1;
    } else if (o->padPressed & gMaskR2) {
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
    if (o->unk116 >= 2) {
        if (o->padHeld & gMaskCross) {
            o->spin = dir * 180;
            addSpin((Unk8002A190 *)o, dir);
            o->speed = 0;
        } else {
            o->spin = dir * 260;
            addSpin((Unk8002A190 *)o, dir);
            o->speed = 0;
        }
    }
}

typedef struct {
    u8 pad0[8];
    s16 type;
    u8 padA[6];
    VECTOR pos;
    SVECTOR rot;
    u8 pad28[0x28];
    VECTOR posFx;
    s16 speed;
    s16 unk62;
    VECTOR corners[4];
    SVECTOR vel;
    SVECTOR tilt;
    u8 padB4[0x40];
    s32 cornerVelY[4];
    s32 cornerY[4];
    u8 pad114[0x38];
    s16 airTime;
} Unk8002A340;

typedef struct {
    SVECTOR v[4];
    u8 pad20[0x44];
} Unk8002A340_Stats;

extern s16 D_80091E54[];
extern s16 gDebugTextY;
extern SVECTOR gSlopeVec;
extern SVECTOR gZeroVec;

s16 updateSuspension(void) {
    Unk8002A340 *p = (Unk8002A340 *)gCurTask->vals;
    Unk8002A340_Stats *c = (Unk8002A340_Stats *)&gCarStats[p->type];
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
                if (D_80091E54[gLoadedLevel] != 0) {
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
        if (D_80091E54[gLoadedLevel] != 0) {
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

typedef struct {
    u8 pad0[0x60];
    s16 speed;
    u8 pad62[0x42];
    SVECTOR vel;
    s16 tiltX;
    s16 padAE;
    s16 tiltZ;
    u8 padB2[0x62];
    s16 steer;
    u8 pad116[0x5E];
    s16 roll;
    s16 pitch;
    s16 pitchSpeed;
    s16 rollSpeed;
} Unk8002A81C;

void updateBodyRoll(void) {
    Unk8002A81C *p = (Unk8002A81C *)gCurTask->vals;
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
    p->tiltX += p->pitch >> 6;
    p->tiltZ += p->roll >> 6;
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
    u16 unk12;
    void (*drawFunc)(void);
    u8 pad18[4];
} Unk8002AF48_Face;

typedef struct {
    SVECTOR *verts;
    u16 nverts;
    u16 pad6;
    Unk8002AF48_Face faces[1];
} Unk8002AF48_Level;

typedef struct {
    u8 pad0[0x11A];
    s16 dents[9];
    SVECTOR dentPts[4];
} Unk8002AA48;

void dentCar(s16 idx) {
    Unk8002AA48 *p = (Unk8002AA48 *)gCurTask->vals;
    SVECTOR rot;
    SVECTOR dirs[4] = { { -1, 0, 1 }, { -1, 0, -1 }, { 1, 0, -1 }, { 1, 0, 1 } };
    s16 dx = dirs[idx].vx;
    s16 dz = dirs[idx].vz;
    SVECTOR *v = ((Unk8002AF48_Level *)gPlayerModel)->verts;
    s16 n = ((Unk8002AF48_Level *)gPlayerModel)->nverts;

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

void updateSiren(Unk8002AC94 *p, s16 on) {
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
} Unk8002AD34;

extern u16 gMapZone1Count;
extern u16 gMapZone2Count;
extern Unk8002AD34 gMapZones1[];
extern Unk8002AD34 gMapZones2[];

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
    Unk8002AF48_Face *f;
    SVECTOR *v;
    s16 n;
    s16 ret = 0;

    n = ((Unk8002AF48_Level *)gPlayerModel)->nverts;
    v = ((Unk8002AF48_Level *)gPlayerModel)->verts;
    while (n--) {
        v->vy = stepTowards(v->vy, 0, step);
        if (v->vy > 0) {
            ret = -1;
        }
        v++;
    }
    for (f = ((Unk8002AF48_Level *)gPlayerModel)->faces; f->drawFunc != NULL; f++) {
        if (f->v[0]->vy == 0 && f->v[1]->vy == 0 && f->v[2]->vy == 0) {
            f->drawFunc = skipModelFace;
        } else if ((f->unk12 & 0x3F) == 12) {
            f->drawFunc = skipModelFace;
        } else if ((f->unk12 & 0x3F) == 13) {
            f->drawFunc = skipModelFace;
        }
    }
    return ret;
}

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
    s16 rotX;
    s16 rotY;
    s16 rotZ;
    u8 pad26[0x2A];
    VECTOR posFx;
    u8 pad60[0x44];
    s16 velX;
    s16 velY;
    s16 velZ;
    u8 padAA[0xA8];
    s16 cell;
    u8 pad154[0x1C];
    s16 slide;
    u8 pad172[0x24];
    s16 externalView;
    u8 pad198[0x34];
    s16 sinkTime;
} Unk8002B08C;

void carSinkTask(void) {
    Unk8002B08C *p = (Unk8002B08C *)gCurTask->vals;
    VECTOR v;

    updateSiren((Unk8002AC94 *)p, (gMaskR1[2] & gPadMapped[0]) || (gMaskR1[0] & gPadMapped[0]));
    p->rotX = 0;
    p->rotZ = 0;
    v.vx = p->pos.vx;
    v.vz = p->pos.vz;
    v.vy = lerp12(p->pos.vy + 0x800, p->pos.vy, p->slide);
    updateSiren((Unk8002AC94 *)p, (gMaskR1[2] & gPadMapped[0]) || (gMaskR1[0] & gPadMapped[0]));
    drawDotColumn(&v);
    if (drawModelAt(gPlayerModel, &p->pos, &p->rotX)) {
        collideWithCars(gDrawOtz, p);
    }
    if (gLoadedLevel == 9 || gLoadedLevel == 3) {
        p->cell = (gMapBlocks[((p->pos.vx >> 12) & 0x3F) + ((p->pos.vz >> 6) & 0x1FC0)].block->cells + (((p->pos.vx & 0xFFF) >> 8) + ((p->pos.vz & 0xFFF) >> 8) * 16))->flags;
        if ((p->cell & 0xF000) == 0xF000) {
            p->posFx.vx += (p->velX * p->slide * gFrameStep) >> 12;
            p->posFx.vz += (p->velZ * p->slide * gFrameStep) >> 12;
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

typedef struct {
    u8 pad0[0x114];
    s16 steer;
    s16 pad116;
    s16 spin;
} Unk8002B3BC;

void steerSpin(void) {
    u8 unused[1];
    Unk8002B3BC *p = (Unk8002B3BC *)gPlayerCar;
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
    u8 pad0[8];
    s16 type;
    s16 unkA;
    s16 lookAhead;
    s16 state;
    VECTOR pos;
    s16 rotX;
    s16 rotY;
    s16 rotZ;
    u8 pad26[0x3A];
    s16 speed;
    u8 pad62[0x42];
    s16 velX;
    s16 velY;
    s16 velZ;
    s16 unkAA;
    s16 tiltX;
    s16 tiltY;
    u16 tiltZ;
    u8 padB2[0x42];
    s32 cornerVelY;
    s32 cornerVelY1;
    s32 cornerVelY2;
    s32 cornerVelY3;
    u8 pad104[0x10];
    s16 steer;
    s16 unk116;
    s16 spin;
    u8 pad11A[0xA];
    s16 turbo;
    u8 pad126[0x26];
    s16 airTime;
    s16 padHeld;
    s16 padPressed;
    s16 cell;
    u8 pad154[0x16];
    s16 slowing;
    u8 pad16C[4];
    s16 slide;
    u8 pad172[0x24];
    s16 externalView;
    u8 pad198[0x14];
    s16 lastVelX;
    s16 lastVelY;
    s16 lastVelZ;
    u8 pad1B2[0x1A];
    s16 sinkTime;
    u8 pad1CE[0xE];
    s16 wallHitTimer;
    s16 skidTimer;
    u8 pad1E0[2];
    s16 velYaw;
    u8 pad1E4[0x1E];
    s16 turboCooldown;
} Unk8002B5A8;

typedef struct {
    u8 pad0[0x36];
    s16 maxSpeed;
    u8 pad38[0x18];
    void (*unk50)(void);
    u8 pad54[0x10];
} Unk8002B5A8_Stats;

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
    Unk8002B5A8 *p = (Unk8002B5A8 *)gCurTask->vals;
    Unk8002B5A8_Stats *row = (Unk8002B5A8_Stats *)&gCarStats[p->type];
    s16 mode;
    s32 n;
    s16 ang;
    s16 i;
    s32 size;
    s32 rot;
    s32 t;

    if (p == (Unk8002B5A8 *)gPlayerCar) {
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
            drawNumber(gTurboMeterPos[0] + 0x1C, gTurboMeterPos[1], gTurbos, 0x400, 0x400, gColorRed, D_800B56E8);
            if ((gMaskCircle & *(volatile s32 *)gPadPressedMapped) && p->turbo == 0) {
                playPickupSpeech();
                ((Unk8002B5A8 *)gPlayerCar)->unk116 = 1;
                ((Unk8002B5A8 *)gPlayerCar)->cornerVelY -= 0x200;
                ((Unk8002B5A8 *)gPlayerCar)->cornerVelY3 -= 0x200;
                gPlayerCar->speed = row->maxSpeed >> 12;
                p->turbo = 300;
                p->turboCooldown = 300;
                playScrapeSound((Unk800B659C *)p, gTempVec2.vx);
                createSkidMarks(gTaskPtrs1[3], 0x20);
                createFlameTrail(gTaskPtrs1[3], 0x20);
                playGearSound();
                gTurbos--;
            }
        }
    }
    if (gOptions->jumpCheat != 0 && (gMaskCircle & *(volatile s32 *)gPadPressedMapped) && p->airTime < 8) {
        ((Unk8002B5A8 *)gPlayerCar)->cornerVelY3 = ((Unk8002B5A8 *)gPlayerCar)->cornerVelY = -1300;
        ((Unk8002B5A8 *)gPlayerCar)->cornerVelY2 = ((Unk8002B5A8 *)gPlayerCar)->cornerVelY1 = -1100;
        createBlastRing(&gPlayerCar->pos, 0xF0, 0x32);
        playBigCrash(&gPlayerCar->pos);
        gScreenShake = 0x1000;
    }
    if (p->velYaw != -1) {
        p->velYaw = snapPlayerVelocity();
        p->spin = 0;
        p->steer = 0;
        p->rotY = stepAngleTowards(p->rotY, p->velYaw, gFrameStep * 8);
        if (p->rotY == p->velYaw) {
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
        drawNumber(220, 180, D_800B5718, 0x400, 0x200, gColorGreen, gColorRed);
    }
    if (p->turbo != 0) {
        p->turbo -= gFrameStep;
        if (p->turbo < 0) {
            p->turbo = 0;
        }
    }
    p->wallHitTimer = stepTowards(p->wallHitTimer, 0, 1);
    p->skidTimer = stepTowards(p->skidTimer, 0, 1);
    p->lastVelX = p->velX;
    p->lastVelY = p->velY;
    p->lastVelZ = p->velZ;
    gPlayerZone = getMapZone(p->pos.vx, p->pos.vz);
    p->lookAhead = (p->speed >> 5) * 16 + 0x200;
    ang = p->tiltZ;
    p->tiltZ -= p->spin / 2;
    if (p->externalView != 0) {
        p->pos.vy += gSinTable[p->tiltZ & 0x7FF] * 35 >> 10;
        updateSiren((Unk8002AC94 *)p, (gMaskR1[2] & gPadMapped[0]) || (gMaskR1[0] & gPadMapped[0]));
        if (drawModelAt(gPlayerModel, &p->pos, &p->tiltX) && collideWithCars(gDrawOtz, p)) {
            playCrashSound(&p->pos, 2);
        }
        drawCarShadow(p);
    } else if (collideWithCars(0, p)) {
        playCrashSound(&p->pos, 2);
    }
    p->tiltZ = ang;
    ((Unk8002B5A8_Stats *)gCarStats)[p->type].unk50();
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
        collideCarWalls((Unk80026D44 *)p);
        collideCarGround((Unk800272DC *)p);
        updateSuspension();
        updateBodyRoll();
        slideOnSlope((Unk80027794 *)p);
        saveCarCorners((Unk80027744 *)p);
    }
}

INCLUDE_SDATA("asm/dh3/nonmatchings/game_29F84", D_800B5790);

typedef struct {
    u8 data[6000];
} Unk8002BFF4_Buf;

void copyModel(Unk8002BFF4_Model *src, Unk8002BFF4_Model *dst) {
    Unk8002BFF4_Prim *p;
    s32 delta;
    s32 base;

    dst->unk4 = src->unk4;
    *(Unk8002BFF4_Buf *)dst = *(Unk8002BFF4_Buf *)src;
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

typedef struct {
    u8 pad0[8];
    s16 type;
    u8 padA[6];
    VECTOR pos;
    s16 rotX;
    s16 rotY;
    s16 rotZ;
    u8 pad26[2];
    s32 unk28[4];
    s16 localVelX;
    s16 localVelY;
    s16 localVelZ;
    u8 pad3E[0x11A];
    s16 unk158;
    u8 pad15A[2];
    s16 pathPoint;
    u8 pad15E[0xC];
    s16 slowing;
    u8 pad16C[0x10];
    VECTOR startPos;
    s16 startYaw;
    u8 pad18E[6];
    s16 unk194;
    u8 pad196[0x30];
    s16 enemyKind;
} Unk8002C118;

extern s16 gBloodOnScreen;
extern s16 gWiperDir;
extern s16 gWiperAngle;
extern s16 gWiperSpeed;
extern Unk801984F4 D_801984F4[];
extern void *gCarModels[];
extern u8 gPlayerModel[];
void copyModel();
void getModelSize(s16 id, s32 *box);

void initPlayerCar(void) {
    Unk8002C118 *p = (Unk8002C118 *)gCurTask->vals;
    Unk800B659C *pl;

    pl = (Unk800B659C *)gPlayerCarTask->vals;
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
    p->rotY = D_801984F4[0].unk0;
    clearEnemyIds();
    getModelSize(0x16, p->unk28);
    initCar(2, p);
    p->pathPoint = 0;
    p->enemyKind = -1;
    p->startPos.vx = p->pos.vx;
    p->startPos.vy = p->pos.vy;
    p->startPos.vz = p->pos.vz;
    p->startYaw = p->rotY;
    copyModel(gCarModels[p->type], (void *)gPlayerModel);
    carTask();
    gCurTask->func = carTask;
}

typedef struct {
    u8 pad0[8];
    s16 type;
    u8 padA[4];
    s16 unkE;
    VECTOR pos;
    SVECTOR rot;
    VECTOR size;
    u8 pad38[0x18];
    VECTOR posFx;
    s16 speed;
    s16 unk62;
    VECTOR corners[4];
    SVECTOR vel;
    SVECTOR tilt;
    VECTOR prevCorners[4];
    s32 cornerVelY[4];
    s32 cornerY[4];
    s16 steer;
    s16 unk116;
    s16 spin;
    s16 dents[4];
    s16 unk122;
    s16 turbo;
    u8 pad126[6];
    SVECTOR dentPts[4];
    u8 pad14C[0x14];
    s16 unk160;
    u8 pad162[0x10];
    s16 unk172;
    s16 roll;
    s16 pitch;
    s16 pitchSpeed;
    s16 rollSpeed;
    u8 pad17C[0x12];
    s16 unk18E;
    s16 unk190;
    s16 unk192;
    u8 pad194[0x16];
    s16 cutscene;
    u8 pad1AC[0x30];
    s16 wallHitTimer;
    s16 skidTimer;
    s16 pad1E0;
    s16 unk1E2;
    u8 pad1E4[0x1A];
    s16 sirenTimer;
    s16 pad200;
    s16 turboCooldown;
} Unk8002C234;

typedef struct {
    SVECTOR v[4];
    u8 pad20[0x44];
} Unk8002C234_Stats;

typedef struct {
    s16 unk0;
    s16 unk2;
} Unk80091E70;

extern Unk80091E70 D_80091E70[];
extern s16 gCarDamage;
extern s16 D_800B5734;
extern s16 gEngineState;
extern s16 gEngineRev;
extern s16 gLastSpeed;
extern s16 gEngineTime;
void saveCarCorners();

void initCar(s16 type, void *p) {
    Unk8002C234_Stats *c = (Unk8002C234_Stats *)&gCarStats[type];
    s16 i;
    s16 floor;
    s16 ang;

    if (p == gPlayerCar) {
        gCarDamage = 0;
        D_800B5734 = 0;
        gEngineState = 0;
        gEngineRev = 450;
        gLastSpeed = 0;
        gEngineTime = 0;
        if (gOptions->view == 7) {
            gOptions->view = 6;
        }
    }
    floor = D_80091E70[type].unk0;
    ang = ((Unk8002C234 *)p)->rot.vy;
    ((Unk8002C234 *)p)->wallHitTimer = 0;
    ((Unk8002C234 *)p)->skidTimer = 0;
    ((Unk8002C234 *)p)->vel.vx = 0;
    ((Unk8002C234 *)p)->vel.vy = 0;
    ((Unk8002C234 *)p)->vel.vz = 0;
    ((Unk8002C234 *)p)->cutscene = 0;
    ((Unk8002C234 *)p)->rot.vx = 0;
    ((Unk8002C234 *)p)->rot.vz = 0;
    ((Unk8002C234 *)p)->tilt.vx = 0;
    ((Unk8002C234 *)p)->tilt.vz = 0;
    ((Unk8002C234 *)p)->unk172 = 0;
    ((Unk8002C234 *)p)->unk1E2 = -1;
    ((Unk8002C234 *)p)->pitch = 0;
    ((Unk8002C234 *)p)->roll = 0;
    ((Unk8002C234 *)p)->pitchSpeed = 0;
    ((Unk8002C234 *)p)->rollSpeed = 0;
    ((Unk8002C234 *)p)->unk62 = 0;
    ((Unk8002C234 *)p)->unk116 = 0;
    ((Unk8002C234 *)p)->speed = 0;
    ((Unk8002C234 *)p)->spin = 0;
    ((Unk8002C234 *)p)->unk18E = 0;
    ((Unk8002C234 *)p)->steer = 0;
    ((Unk8002C234 *)p)->type = type;
    ((Unk8002C234 *)p)->unk122 = 0;
    ((Unk8002C234 *)p)->unk160 = 0;
    ((Unk8002C234 *)p)->unk190 = 0;
    ((Unk8002C234 *)p)->unk192 = 0;
    ((Unk8002C234 *)p)->sirenTimer = 8;
    ((Unk8002C234 *)p)->turbo = 0;
    ((Unk8002C234 *)p)->unkE = floor;
    ((Unk8002C234 *)p)->tilt.vy = ang;
    ((Unk8002C234 *)p)->turboCooldown = 0;
    ((Unk8002C234 *)p)->pos.vx = ((Unk8002C234 *)p)->posFx.vx >> 5;
    ((Unk8002C234 *)p)->pos.vz = ((Unk8002C234 *)p)->posFx.vz >> 5;
    ((Unk8002C234 *)p)->posFx.vy = (s16)getGroundHeight(&((Unk8002C234 *)p)->pos) << 5;
    ((Unk8002C234 *)p)->pos.vy = ((Unk8002C234 *)p)->posFx.vy >> 5;
    c->v[0].vx = -((Unk8002C234 *)p)->size.vx >> 12;
    c->v[1].vx = -((Unk8002C234 *)p)->size.vx >> 12;
    c->v[2].vx = ((Unk8002C234 *)p)->size.vx >> 12;
    c->v[3].vx = ((Unk8002C234 *)p)->size.vx >> 12;
    c->v[0].vz = ((Unk8002C234 *)p)->size.vz >> 12;
    c->v[1].vz = -((Unk8002C234 *)p)->size.vz >> 12;
    c->v[2].vz = -((Unk8002C234 *)p)->size.vz >> 12;
    c->v[3].vz = ((Unk8002C234 *)p)->size.vz >> 12;
    PushMatrix();
    i = 0;
    do {
        transformPoint32(&((Unk8002C234 *)p)->rot, &c->v[i], &((Unk8002C234 *)p)->pos, &((Unk8002C234 *)p)->corners[i]);
        ((Unk8002C234 *)p)->prevCorners[i].vx = ((Unk8002C234 *)p)->corners[i].vx;
        ((Unk8002C234 *)p)->prevCorners[i].vz = ((Unk8002C234 *)p)->corners[i].vz;
        ((Unk8002C234 *)p)->corners[i].vy = ((Unk8002C234 *)p)->prevCorners[i].vy = (s16)getGroundHeight(&((Unk8002C234 *)p)->corners[i]);
        ((Unk8002C234 *)p)->cornerVelY[i] = 0;
        ((Unk8002C234 *)p)->cornerY[i] = ((Unk8002C234 *)p)->corners[i].vy << 5;
        ((Unk8002C234 *)p)->dentPts[i].vx = gCarStats[((Unk8002C234 *)p)->type].pts[i].vx;
        ((Unk8002C234 *)p)->dentPts[i].vz = gCarStats[((Unk8002C234 *)p)->type].pts[i].vz;
        ((Unk8002C234 *)p)->dents[i] = 0;
        i++;
    } while (i < 4);
    PopMatrix();
    saveCarCorners(p);
}

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
    s16 unk20;
    s16 unk22;
    s16 unk24;
} Unk8002C58C;

void carHoldTask(void) {
    Unk8002C58C *p = (Unk8002C58C *)gCurTask->vals;

    p->unk20 = 0;
    p->unk24 = 0;
    updateSiren((Unk8002AC94 *)p, (gMaskR1[2] & gPadMapped[0]) || (gMaskR1[0] & gPadMapped[0]));
    if (drawModelAt(gPlayerModel, &p->pos, &p->unk20)) {
        collideWithCars(gDrawOtz, p);
    }
    drawCarShadow(p);
}

void func_8002C640(void) {
    s16 *d = (s16 *)gTaskPtrs1[3]->vals;

    d[0xB0] = 0;
}
