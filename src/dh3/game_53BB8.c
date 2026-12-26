#include "common.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "task.h"
#include "dh3/game_29F84.h"
#include "dh3/game_3B178.h"
#include "dh3/game_types.h"
#include "dh3/game.h"
#include "dh3/effect/debris.h"
#include "dh3/effect/sprite.h"
#include "dh3/engine/sound.h"
#include "dh3/engine/system.h"
#include "dh3/game_53BB8.h"
#include "dh3/game_5D3DC.h"
#include "dh3/game_6B424.h"
#include "dh3/game_6DE04.h"
#include "dh3/gfx/flat_poly.h"
#include "dh3/gfx/matrix.h"
#include "dh3/gfx/transform.h"
#include "dh3/level/level_setup.h"
#include "dh3/ui/results.h"
#include "dh3/ui/text.h"

s16 randRange(s32);
void removeTasksByFlags(s16 mask);
void releaseMapObj(s32 arg);

INCLUDE_SDATA("asm/dh3/nonmatchings/game_53BB8", D_800B58C0);

typedef struct {
    u8 pad0[0x32];
    s16 grip;
    s16 accel;
    s16 maxSpeed;
    u8 pad38[4];
    s16 brake;
    u8 pad3E[0x26];
} Unk80053BB8_Stats;

typedef struct {
    u8 pad0[8];
    s16 type;
    u8 padA[0x16];
    SVECTOR rot;
    u8 pad28[0x38];
    s16 speed;
    u8 pad62[0x42];
    SVECTOR vel;
    u8 padAC[0x78];
    s16 turbo;
    u8 pad126[0x26];
    s16 airTime;
    u16 padHeld;
    u8 pad150[0x76];
    s16 enemyKind;
    u8 pad1C8[0x16];
    s16 skidTimer;
} Unk80053BB8;

extern s16 gPadTypes;
extern s16 gBrakePedal;
extern u16 gMaskDown;
void createTallFlameTrail(struct Task *parent, s32 arg1);

void applyTyreGrip(p)
Unk80053BB8 *p;
{
    Unk80053BB8_Stats *c = (Unk80053BB8_Stats *)&gCarStats[p->type];
    s32 max = c->maxSpeed;
    s16 brake = p->padHeld & gMaskSquare;
    s16 mode;
    s16 slow;
    s16 accel;
    s16 speed;
    s16 grip;
    s16 step;
    s32 top;

    mode = p == (Unk80053BB8 *)gPlayerCar && gGameMode != 5 ? (s32)*(u16 *)&gPadTypes : 1;
    slow = lerp12(c->brake, c->brake >> 1, 0);
    accel = lerp12(c->accel, c->accel >> 1, 0);
    if ((p->padHeld & gMaskDown) && p->speed > 0) {
        brake = -1;
    }
    gTempPos.vx = 0;
    gTempPos.vz = 0;
    gTempPos.vy = -p->rot.vy;
    rotMatrixZYX(&p->rot, &gTempMatrix);
    ApplyMatrix(&gTempMatrix, &p->vel, &gTempVec2);
    speed = (vecLength(&p->vel) << 12) / max;
    grip = lerp12(c->grip, c->grip * 381 >> 9, speed);
    if (p->turbo != 0) {
        grip = grip * 125 >> 6;
    }
    if (mode == 1 && !(gMaskCross & gPadMapped[0])) {
        grip = grip * 375 >> 9;
    }
    if (gGameMode == 5) {
        grip = 200;
    }
    gTempPos2.vx = stepTowards(gTempVec2.vx, 0, grip);
    if (p->airTime < 8 && ABS(gTempVec2.vx) > 0x100 && p->skidTimer == 0 && p->enemyKind != 10) {
        playScrapeSound((Unk800B659C *)p, gTempVec2.vx);
        createSkidMarks(gCurTask, 0xF);
        createTallFlameTrail(gCurTask, 0x10);
        p->skidTimer = 0x20;
    }
    if (mode == 3) {
        top = c->brake * 10;
        mode = gBrakePedal * top >> 12;
        if (speed > 4000 && gBrakePedal > 200 && p->skidTimer == 0) {
            playScrapeSound((Unk800B659C *)p, gTempVec2.vx);
            createSkidMarks(gCurTask, 0xF);
            createTallFlameTrail(gCurTask, 0x10);
            p->skidTimer = 0x20;
        }
        step = absInt(p->speed * 16) / accel;
        if (step < 16) {
            step = 16;
        }
        gTempVec2.vz = stepTowards(gTempVec2.vz, 0, mode);
        if (p->turbo != 0) {
            gTempPos2.vz = stepTowards(gTempVec2.vz, p->speed * 125 >> 6, step * 125 >> 6);
        } else {
            gTempPos2.vz = stepTowards(gTempVec2.vz, p->speed, step);
        }
    } else if (mode == 1) {
        if (brake != 0) {
            gTempPos2.vz = stepTowards(gTempVec2.vz, 0, slow);
            if (speed > 4000 && p->skidTimer == 0) {
                playScrapeSound((Unk800B659C *)p, gTempVec2.vx);
                createSkidMarks(gCurTask, 0xF);
                createTallFlameTrail(gCurTask, 0x10);
                p->skidTimer = 0x20;
            }
        } else {
            step = absInt(p->speed * 16) / accel;
            if (step < 16) {
                step = 16;
            }
            if (p->turbo != 0) {
                gTempPos2.vz = stepTowards(gTempVec2.vz, p->speed * 125 >> 6, step * 125 >> 6);
            } else {
                gTempPos2.vz = stepTowards(gTempVec2.vz, p->speed, step);
            }
        }
    }
    gTempPos.vx = 0;
    gTempPos.vz = 0;
    gTempPos.vy = p->rot.vy;
    rotMatrixXYZ(&p->rot, &gTempMatrix);
    ApplyMatrix(&gTempMatrix, &gTempPos2, &gTempVec2);
    p->vel.vz = gTempVec2.vz;
    p->vel.vx = gTempVec2.vx;
}

typedef struct {
    u8 pad0[0x3A];
    s16 reverseAccel;
    u8 pad3C[4];
    s16 steerMax;
    s16 steerStep;
    u8 pad44[4];
    s16 minTurnSpeed;
    u8 pad4A[0x1A];
} Unk8005420C_Stats;

typedef struct {
    u8 pad0[8];
    s16 type;
    u8 padA[0x56];
    s16 speed;
    u8 pad62[0xB2];
    s16 steer;
    u8 pad116[0x38];
    u16 padHeld;
    u8 pad150[0x10];
    s16 unk160;
    u8 pad162[0x30];
    s16 unk192;
} Unk8005420C;

extern s16 gAimPos;
extern u16 gMaskLeft;
extern u16 gMaskRight;

extern s16 gPadTypes;

void steerCar(p)
Unk8005420C *p;
{
    Unk8005420C_Stats *c;
    s16 mode;
    s16 a;
    s16 turn;
    s16 back;
    s16 x;
    s16 k;

    c = (Unk8005420C_Stats *)&gCarStats[p->type];
    mode = (p == (Unk8005420C *)gPlayerCar && gGameMode != 5) ? (s32)*(u16 *)&gPadTypes : 1;
    if (p->padHeld & gMaskCross) {
        a = c->steerStep;
    } else {
        a = c->steerStep * 2;
    }
    turn = lerp12(c->steerMax, c->steerMax >> 1, p->unk160);
    back = lerp12(0, p->unk192, p->unk160);
    if (mode == 3) {
        x = (gAimPos << 20) >> 16;
        if (gOptions->pedalCentre < x) {
            if (gOptions->pedalCentre == gOptions->pedalMax) {
                gOptions->pedalMax = 0xC00;
                gOptions->pedalCentre = 0x800;
                gOptions->pedalMin = 0x400;
            }
            a = ((x - gOptions->pedalCentre) << 12) / (gOptions->pedalMax - gOptions->pedalCentre);
        } else {
            if (gOptions->pedalCentre == gOptions->pedalMin) {
                gOptions->pedalMax = 0xC00;
                gOptions->pedalCentre = 0x800;
                gOptions->pedalMin = 0x400;
            }
            a = ((x - gOptions->pedalCentre) << 12) / (gOptions->pedalCentre - gOptions->pedalMin);
        }
        if (a > 0) {
            a -= 0x400;
            if (a < 0) {
                a = 0;
            }
        } else {
            a += 0x400;
            if (a > 0) {
                a = 0;
            }
        }
        a = (a << 12) / 0xC00;
        if (a > 0x1000) {
            a = 0x1000;
        }
        if (a < -0x1000) {
            a = -0x1000;
        }
        if (p->speed >= 0) {
            p->steer = a * c->steerMax >> 11;
        } else {
            p->steer = a * c->steerMax >> 11;
        }
    } else if (mode == 1) {
        if (p->padHeld & gMaskLeft) {
            if (absInt(p->speed) < c->minTurnSpeed) {
                p->speed = stepTowards(p->speed, c->minTurnSpeed, c->reverseAccel);
            } else if (p->speed > 0) {
                p->steer = stepTowards(p->steer, -turn, a);
            } else {
                p->steer = stepTowards(p->steer, turn, a);
            }
        } else if (p->padHeld & gMaskRight) {
            if (absInt(p->speed) < c->minTurnSpeed) {
                p->speed = stepTowards(p->speed, c->minTurnSpeed, c->reverseAccel);
            } else if (p->speed > 0) {
                p->steer = stepTowards(p->steer, c->steerMax, a);
            } else {
                p->steer = stepTowards(p->steer, -c->steerMax, a);
            }
        } else {
            p->steer = stepTowards(p->steer, back, a);
        }
    }
}

typedef struct {
    u8 pad0[0x20];
    s16 limit[3];
    u8 pad26[0x10];
    s16 maxSpeed;
    s16 maxReverse;
    s16 reverseAccel;
    s16 brake;
    s16 coastDrag;
    u8 pad40[8];
    s16 minTurnSpeed;
    u8 pad4A[0x1A];
} Unk800545F8_Stats;

typedef struct {
    u8 pad0[8];
    s16 type;
    u8 padA[0x56];
    s16 speed;
    u8 pad62[0xB4];
    s16 level;
    u8 pad118[0x36];
    u16 padHeld;
    u8 pad150[0x8C];
    s16 wallHitTimer;
} Unk800545F8;

extern s16 gPedals[];
extern u16 gMaskDown;
extern u16 gMaskLeft;
extern u16 gMaskRight;

extern s16 gPadTypes;

void accelerateCar(p)
Unk800545F8 *p;
{
    Unk800545F8_Stats *c = (Unk800545F8_Stats *)&gCarStats[p->type];
    s32 max = c->maxSpeed;
    s16 brake = p->padHeld & gMaskSquare;
    s16 mode;
    s32 top;

    mode = (p == (Unk800545F8 *)gPlayerCar && gGameMode != 5) ? (s32)*(u16 *)&gPadTypes : 1;
    if (mode == 3) {
        gPedals[0] -= 0x40;
        gPedals[2] -= 0x40;
        if (gPedals[0] < 0) {
            gPedals[0] = 0;
        }
        if (gPedals[2] < 0) {
            gPedals[2] = 0;
        }
        if (gPedals[2] > 100) {
            gPedals[2] = 100;
        }
        if (gPedals[0] > 100) {
            gPedals[0] = 100;
        }
        gPedals[0] = gPedals[0] * 255 / 100;
        gPedals[2] = gPedals[2] * 255 / 100;
        p->speed = stepTowards(p->speed, 0, (s16)(gPedals[2] * c->brake >> 8));
        if (gMaskDown & gPadMapped[0]) {
            if (p->wallHitTimer != 0 && p->speed > 0) {
                p->speed = 0;
            }
            p->speed = stepTowards(p->speed, -c->maxReverse, c->reverseAccel);
        } else {
            top = max * 16;
            p->speed = stepTowards(p->speed, (s16)(gPedals[0] * top >> 12), c->limit[p->level]);
        }
    } else if (mode == 1) {
        if ((p->padHeld & gMaskDown) && p->speed > 0) {
            brake = -1;
        }
        if (p->padHeld & gMaskCross) {
            p->speed = stepTowards(p->speed, max, c->limit[p->level]);
        } else if (brake != 0) {
            if (p->wallHitTimer != 0 && p->speed > 0) {
                p->speed = 0;
            }
            p->speed = stepTowards(p->speed, 0, c->brake);
        } else if (p->padHeld & gMaskUp[0]) {
            p->speed = stepTowards(p->speed, c->minTurnSpeed, c->reverseAccel);
        } else if (p->padHeld & gMaskDown) {
            if (p->wallHitTimer != 0 && p->speed > 0) {
                p->speed = 0;
            }
            p->speed = stepTowards(p->speed, -c->maxReverse, c->reverseAccel);
        } else if (!(p->padHeld & gMaskLeft) && !(p->padHeld & gMaskRight)) {
            p->speed = stepTowards(p->speed, 0, c->coastDrag * 4);
        }
    }
}

typedef struct {
    u8 pad0[8];
    s16 type;
    u8 padA[0x56];
    s16 speed;
    u8 pad62[0xB4];
    s16 level;
} Unk80054A04;

void shiftGears(Unk80054A04 *p) {
    Unk80092480 *e = &gCarStats[p->type];

    if (p->level < 3 && p->speed > e->limit[p->level]) {
        p->level++;
        p->speed -= e->step;
    }
    if (p->level != 0 && p->speed < e->limit[p->level - 1] - e->step - 1) {
        p->level--;
    }
}

typedef struct {
    u8 pad0[0x22];
    s16 rotY;
    u8 pad24[0xF4];
    s16 spin;
} Unk80054ABC;

void updateSpin(Unk80054ABC *obj) {
    obj->rotY += obj->spin >> 2;
    obj->spin = stepTowards(obj->spin, 0, 4);
}

typedef struct {
    u8 pad0[0x22];
    s16 rotY;
    u8 pad24[0x2C];
    VECTOR pos;
    u8 pad60[0x44];
    SVECTOR vel;
    u8 padAC[0x68];
    s16 steer;
    u8 pad116[0x36];
    s16 airTime;
} Unk80054B08;

void applyTyreGrip();
void steerCar();
void accelerateCar();

void driveCar() {
    Unk80054B08 *p = (Unk80054B08 *)gCurTask->vals;
    s16 d;

    if (p->airTime < 8 || vecLength(&p->vel) < 0x80) {
        applyTyreGrip(p);
        steerCar(p);
        updateSpin((Unk80054ABC *)p);
        accelerateCar(p);
        shiftGears((Unk80054A04 *)p);
    }
    p->pos.vx += p->vel.vx;
    p->pos.vz += p->vel.vz;
    d = vecLength(&p->vel);
    if (d >= 0x40) {
        if (d < 0x400) {
            p->rotY += (p->steer * (s16)lerp12(0x800, 0x400, d * 4)) >> 12;
        } else {
            p->rotY += p->steer >> 2;
        }
    }
}

void setEngineSound(s16 i) {
    s16 v;

    gSoundReq.pan = 0;
    gSoundReq.pitchExtra = 0;
    gSoundReq.volume = 0;
    gSoundReq.pitch = 0x400;
    gSoundReq.unk16 = 0;
    if (gModelKinds[i] == 4) {
        gSoundReq.unk12 = 0x3FFF;
        v = 0x3A;
    } else if (gModelKinds[i] == 6) {
        gSoundReq.unk12 = 0x3FFF;
        v = 0x29;
    } else if (gModelKinds[i] == 5) {
        gSoundReq.unk12 = 0x3FFF;
        v = 0x47;
    } else if (gModelKinds[i] == 1) {
        gSoundReq.unk12 = 0x2EDF;
        v = 0x28;
    } else {
        gSoundReq.unk12 = 0x3FFF;
        v = 0x34;
    }
    gSoundReq.sound = v;
}

void stopVoiceSafe(s16 i) {
    if (i != -1) {
        if (i < 0 || i >= 0x18) {
            createPlainTask(func_8006B42C, 0);
        }
        stopVoice(i);
    }
}

void removeSelfTask(void) {
    removeCurrentTask();
}

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
    u8 pad20[0x30];
    s16 pushX;
    s16 pushY;
    s16 pushZ;
    u8 pad56[0x1C];
    s16 pushTime;
    u8 pad74[0x16];
    s16 spinY;
    s16 blastTimer;
} Unk80054D5C;

void trafficFlyTask(void);

void checkTrafficBlast(Unk80054D5C *p) {
    if (gBlastRadius != 0 && distanceXZ32(&p->pos, &gBlastPos) < gBlastRadius) {
        createDebris(&p->pos);
        p->pushTime = 0x60;
        p->spinY = randRange(0x20) + 0x40;
        p->blastTimer = 0x40;
        p->pushX = randRange(0x10) - 8;
        p->pushZ = randRange(0x10) - 8;
        createThrownCitizen(&p->pos);
        gCurTask->flags = 0x21;
        gCurTask->func = trafficFlyTask;
    }
    if (gBlastWaveRadius != 0 && distanceXZ32(&p->pos, &gCameraPos) > gBlastWaveRadius) {
        p->pushTime = 0x60;
        p->spinY = randRange(0x20) + 0x40;
        p->blastTimer = 0x40;
        p->pushX = gBlastFling.vx;
        p->pushZ = gBlastFling.vz;
        p->pushY = 0;
        gCurTask->func = trafficFlyTask;
    }
}

typedef struct Unk80054EB0_Node {
    s32 unk0;
    struct Unk80054EB0_Node *next;
    u8 pad8[8];
    VECTOR pos;
    u8 pad20[2];
    s16 rotY;
} Unk80054EB0_Node;

typedef struct {
    u8 pad0[0x24];
    Unk80054EB0_Node *list;
    u8 pad28[0xF8];
    s16 aheadCount;
    s16 otherCount;
} Unk80054EB0;

extern s16 gPlayerZone;

s16 isTrafficNear(VECTOR *pos, s16 angle) {
    Unk80054EB0 *d = (Unk80054EB0 *)gTaskPtrs1[11]->vals;
    Unk80054EB0_Node *n;
    Unk80054EB0_Node *o;
    s16 i;
    s32 diff;
    s32 lim;
    s32 max;
    s32 d2;

    max = 0x1C;
    i = 0x7F;
    d->aheadCount = 0;
    d->otherCount = 0;
    n = d->list;
    do {
        if (n->unk0 == 0) {
            o = n;
            if (abs(((s32)(((u16)n->rotY - (u16)gPlayerCar->rotY) << 20) >> 20)) < 0x200) {
                d->aheadCount++;
            } else {
                d->otherCount++;
            }
            lim = 0x800;
            if (gPlayerZone == 2) {
                lim = 0x400;
            }
            if (distanceXZ32(&o->pos, pos) < lim) {
                d2 = o->rotY == angle;
                if (d2 < 0x200) {
                    return -1;
                }
            }
        }
        n = n->next;
        if (n->unk0 > max) {
            break;
        }
    } while (i--);
    return 0;
}

typedef struct {
    u8 pad0[0xC];
    s32 lastX;
    u8 pad10[4];
    s32 lastZ;
    u8 pad18[4];
    s16 spawnDist;
} Unk80055018;

s16 isTrafficNear(VECTOR *pos, s16 angle);
void trafficCarInitTask(void);
extern s32 addToCarList(s32 size, struct Task *t);

s16 createRoadTraffic(u16 type, u16 x, u16 z) {
    char buf[200];
    VECTOR v;
    Unk80055018 *d = (Unk80055018 *)gTaskPtrs1[11]->vals;
    VECTOR *pl = (VECTOR *)((u8 *)gTaskPtrs1[3]->vals + 0x10);
    struct Task *t;
    VECTOR *q;
    s32 vx;
    s32 vz;

    if ((type >> 12) != 0xD) {
        return 0;
    }
    if (gRoadTrafficCount >= 0x15) {
        return 0;
    }
    vx = x << 8;
    v.vx = vx + 0x80;
    vz = z << 8;
    v.vz = vz + 0x80;
    if (getMapZone(v.vx, v.vz) == 1) {
        return 0;
    }
    if (isTrafficNear(&v, -1) != 0) {
        return 0;
    }
    t = createTaskAfter(gTaskPtrs1[3], trafficCarInitTask, 0xC4);
    if (t == NULL) {
        return 0;
    }
    q = (VECTOR *)((u8 *)t->vals + 0x10);
    t->flags = 0x21;
    q->vx = vx;
    q->vz = vz;
    q->vy = (s16)getGroundHeight(q);
    addToCarList(0x100, t);
    d->lastX = pl->vx;
    d->lastZ = pl->vz;
    d->spawnDist = randRange(100) + 0x200;
    gRoadTrafficCount++;
    return -1;
}

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
    u8 pad20[0x2];
    s16 rotY;
    u8 pad24[0x4];
    s32 size;
    u8 pad2C[0x44];
    s32 unk70;
    u8 pad74[0x44];
    s16 unkB8;
} Unk80055180;

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
    u8 pad20[0x2];
    s16 rotY;
    u8 pad24[0x4];
    s32 size;
    u8 pad2C[0x8C];
    u8 unkB8;
} Unk80055180_Q;

typedef struct {
    u8 pad0[0x6];
    s16 delay;
    u8 pad8[0x118];
    s16 aheadCount;
    s16 otherCount;
} Unk80055180_Ctl;

extern s16 D_80093894[];
extern s16 gDirAngles[];
extern s16 gTrafficDelay;

void initTraffic(void);

s32 spawnForCell(a, x, z, k)
u16 a;
u16 x;
u16 z;
s16 k;
{
    u8 unused[200];
    VECTOR pos;
    Unk80055180_Ctl *ctl = (Unk80055180_Ctl *)gTaskPtrs1[11]->vals;
    s32 i = a >> 12;
    u16 t = i;
    struct Task *task;
    s16 r;
    s32 n;
    s32 c;
    s16 d;

    if (D_80093894[i] != 0) {
        if (t == 14) {
            Unk80055180 *p;

            if (gCitizenCount < lerp12(0, 15, gOptions->detail)) {
                if (k != 0) {
                    return 0;
                }
                if (gPlayerZone == 1) {
                    return -1;
                }
                if (gTrafficDelay != 0) {
                    return 0;
                }
                if (gTaskPtrs1[20] != NULL) {
                    return -1;
                }
                task = createTaskAfter(gTaskPtrs1[3], citizenInitTask, 0xD0);
                if (task != NULL) {
                    gTrafficDelay = 1;
                    task->flags = 0x31;
                    p = (Unk80055180 *)task->vals;
                    p->pos.vx = (x << 8) + 0x80;
                    p->pos.vz = (z << 8) + 0x80;
                    p->pos.vy = (s16)getGroundHeight(&p->pos);
                    p->unkB8 = -1;
                    p->unk70 = 0;
                    gCitizenCount++;
                }
                return -1;
            }
        } else {
            Unk80055180_Q *q;

            if (gTrafficCount < 10) {
                d = (((u16)gDirAngles[t] - gPlayerCar->rotY) << 20) >> 20;
                if (k == 0) {
                    if (abs(d) > 0x200 && abs(d) < 0x5DC) {
                        return 0;
                    }
                }
                gTaskArgs[0] = x;
                gTaskArgs[2] = z;
                gTaskArgs[1] = t;
                pos.vx = (x << 8) + 0x80;
                pos.vz = (z << 8) + 0x80;
                r = getMapZone(pos.vx, pos.vz);
                if (r == 1) {
                    return -1;
                }
                if (countEnemyIds()) {
                    return -1;
                }
                if (gTaskPtrs1[20] != NULL) {
                    return -1;
                }
                if (gTaskPtrs1[9] != NULL) {
                    return -1;
                }
                if (isTrafficNear(&pos, gDirAngles[t])) {
                    return 0;
                }
                if (r != 2) {
                    if (abs(d) < 0x200) {
                        if (ctl->otherCount <= 0) {
                            return 0;
                        }
                        if (ctl->aheadCount > 4) {
                            return 0;
                        }
                    } else {
                        if (ctl->otherCount > 2) {
                            return 0;
                        }
                        if (ctl->aheadCount <= 0) {
                            return 0;
                        }
                    }
                    task = createTaskAfter(gTaskPtrs1[3], initTraffic, 0xC4);
                } else {
                    task = createTaskAfter(gTaskPtrs1[3], trafficCarInitTask, 0xC4);
                }
                if (task != NULL) {
                    q = (Unk80055180_Q *)task->vals;
                    task->flags = 0x21;
                    getModelSize(0x14, &q->size);
                    n = randRange(0x100);
                    c = x << 8;
                    n = (s16)n + 0x40;
                    c += n;
                    q->pos.vx = c;
                    n = randRange(0x100);
                    c = z << 8;
                    n = (s16)n + 0x40;
                    c += n;
                    q->pos.vz = c;
                    if (r == 2) {
                        gRoadTrafficCount++;
                        q->rotY = gDirAngles[t] + 0x400;
                    } else {
                        gTrafficCount++;
                        q->rotY = gDirAngles[t];
                    }
                    q->unkB8 = k;
                    addToCarList(0x100, (struct Task *)q);
                    ctl->delay = 3;
                }
                return -1;
            }
        }
    }
    return 0;
}

typedef struct Unk800555EC_Node {
    s32 id;
    struct Unk800555EC_Node *next;
} Unk800555EC_Node;

typedef struct {
    u8 pad0[0x20];
    Unk800555EC_Node n[32];
} Unk800555EC;

void resetCarList(void) {
    Unk800555EC *p = (Unk800555EC *)gTaskPtrs1[11]->vals;
    s16 i;

    for (i = 0; i < 32; i++) {
        p->n[i].next = &p->n[i + 1];
        p->n[i].id = i;
    }
    p->n[31].id = 0xFFFF;
    p->n[0].id = 1;
}

void func_80055648(void) {
    u8 unused[24];
}

typedef struct {
    s16 unk0;
    s16 phase;
    s16 lastYaw;
    s16 delay;
    s16 quarter;
    s16 padA;
    s32 lastX;
    s32 pad10;
    s32 lastZ;
    s32 pad18;
    s16 spawnDist;
} Unk80055654;

void trafficSpawnTask(void);

void trafficSpawnInitTask(void) {
    Unk80055654 *p = (Unk80055654 *)gCurTask->vals;

    gTrafficCount = 0;
    gCitizenCount = 0;
    gRoadTrafficCount = 0;
    gTrafficDelay = 10;
    p->delay = 1;
    p->unk0 = 0;
    p->phase = 0;
    p->quarter = 0;
    p->lastX = 0;
    p->lastZ = 0;
    p->spawnDist = 0;
    resetCarList();
    func_80055648();
    gCurTask->func = trafficSpawnTask;
}

void func_80056B08();
void spawnTrafficRow();

void trafficSpawnTask(void) {
    Unk80055654 *p = (Unk80055654 *)gCurTask->vals;
    s16 diff;
    s16 n;

    if (gIsSubway == 0) {
        if (p->delay != 0) {
            p->delay--;
        }
        if (gTrafficDelay != 0) {
            gTrafficDelay--;
        }
        if (p->delay == 0) {
            diff = ((s16)(gCameraRotY - p->lastYaw) << 20) >> 20;
            if (gPlayerZone == 2 && (gFrameCount & 4)) {
                n = 3;
            } else {
                n = 2;
            }
            if (diff > 0x20) {
                func_80056B08(p->lastYaw + 0x100, gCameraRotY + 0x200, 1, p->quarter, n);
            } else if (diff < -0x20) {
                func_80056B08(gCameraRotY - 0x200, p->lastYaw - 0x100, 0, p->quarter, n);
            } else {
                spawnTrafficRow(p->phase, p->quarter);
            }
            p->lastYaw = gCameraRotY;
        }
    }
    resetCarList();
    p->phase = (p->phase + 1) & 1;
    if (p->phase != 0) {
        p->quarter = (p->quarter + 1) & 3;
    }
}

void shakePlayerCar(void) {
    s16 i = 3;

    gPlayerCar->roll = gPlayerCar->pitch = 0xA00;
    do {
        if (gPlayerCar->cornerVelY[i] == 0) {
            gPlayerCar->cornerVelY[i] = -(s16)randRange(0x4B);
        }
    } while (i--);
}

// NON_MATCHING: a load lands after the prologue instead of before it
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh3/nonmatchings/game_53BB8", pushCar);
#else
typedef struct {
    u8 pad0[0xE];
    s16 state;
    u8 pad10[0x40];
    s32 posFxX;
    s32 posFxY;
    s32 posFxZ;
    s32 pad5C;
    s16 speed;
    u8 pad62[0x42];
    s16 velX;
    s16 padA6;
    s16 velZ;
} Unk800558FC;

extern VECTOR gPushOut;
extern VECTOR gPushVel;
extern void *gHitCar;
extern s16 gCarDamage;
extern s16 gIsSubway;

void pushCar(Unk800558FC *p, s16 back) {
    gHitCar = p;
    if (p == (Unk800558FC *)gPlayerCar) {
        gPlayerCrashed = -1;
        gCarDamage++;
        shakePlayerCar();
        gDiceKicks = 2;
        startSkidSound();
    }
    if (p->state != 4) {
        if (gIsSubway != 0) {
            p->speed = gPlayerCar->speed * 475 >> 9;
        }
        if (back) {
            p->posFxX -= gPushOut.vx << 7;
            p->posFxZ -= gPushOut.vz << 7;
            p->velX -= gPushVel.vx << 5;
            p->velZ -= gPushVel.vz << 5;
        } else {
            p->posFxX += gPushOut.vx << 7;
            p->posFxZ += gPushOut.vz << 7;
            p->velX += gPushVel.vx << 5;
            p->velZ += gPushVel.vz << 5;
        }
    }
}
#endif

typedef struct {
    u8 pad0[0xA];
    s16 hitAngle;
    s16 padC;
    s16 state;
    VECTOR pos;
    SVECTOR rot;
    u8 pad28[0x10];
    SVECTOR localVel;
    u8 pad40[0x10];
    union {
        struct {
            s16 vx;
            s16 vy;
            s16 vz;
        } s;
        VECTOR l;
    } vel;
    s16 speed;
    u8 pad62[0x10];
    s16 pushTime;
    s16 pushSpin;
    u8 pad76[0x18];
    s16 rotXSpeed;
    s16 pad90;
    s16 rotZSpeed;
    u8 pad94[0x10];
    s16 velX;
    s16 padA6;
    s16 velZ;
    u8 padAA[0x6E];
    s16 spin;
} Unk80055A9C;

extern VECTOR gCarVelA;
extern VECTOR gCarVelB;
extern VECTOR gPushVel;
extern VECTOR gPushOut;
void pushCar();

void collideCars(a, b, arg2, amount)
    Unk80055A9C *a;
    Unk80055A9C *b;
    s32 arg2;
    s16 amount;
{
    VECTOR unused;
    SVECTOR n;
    s32 d;

    d = distanceXZ32(&a->pos, &b->pos) * 2;
    if (d == 0) {
        d = 2;
    }
    if (a->state >= 2) {
        gCarVelA.vx = a->velX >> 5;
        gCarVelA.vz = a->velZ >> 5;
    } else {
        transformPoint32(&a->rot, &a->localVel, &gZeroVec32, &gCarVelA);
    }
    if (b->state >= 2) {
        gCarVelB.vx = b->velX >> 5;
        gCarVelB.vz = b->velZ >> 5;
    } else {
        transformPoint32(&b->rot, &b->localVel, &gZeroVec32, &gCarVelB);
    }
    n.vy = 0;
    n.vx = gCarVelA.vx - gCarVelB.vx;
    n.vz = gCarVelA.vz - gCarVelB.vz;
    normalizeVec(&n);
    amount = amount * 625 >> 9;
    gPushVel.vx = n.vx * 32 >> 12;
    gPushVel.vz = n.vz * 32 >> 12;
    if (amount > 0x100) {
        amount = 0x100;
    }
    gPushOut.vx = (b->pos.vx - a->pos.vx) * amount / d;
    gPushOut.vz = (b->pos.vz - a->pos.vz) * amount / d;
    if (a->state >= 2) {
        pushCar(a, -1, b->state);
        if (b->state == 4) {
            gPushVel.vx = n.vx * 128 >> 12;
            gPushVel.vz = n.vz * 128 >> 12;
            a->vel.l.vx -= gPushOut.vx << 6;
            a->vel.l.vz -= gPushOut.vz << 6;
            a->velX = -gPushVel.vx * 2;
            a->velZ = -gPushVel.vz * 2;
            a->speed = 0;
            a->spin = randRange(d / 16);
        }
    }
    if (b->state >= 2) {
        pushCar(b, 0, a->state);
        if (a->state == 4) {
            gPushVel.vx = n.vx * 128 >> 12;
            gPushVel.vz = n.vz * 128 >> 12;
            b->vel.l.vx += gPushOut.vx << 6;
            b->vel.l.vz += gPushOut.vz << 6;
            b->velX = gPushVel.vx * 2;
            b->velZ = gPushVel.vz * 2;
            b->speed = 0;
            b->spin = randRange(d / 16);
        }
    }
    if (a->state == 0) {
        a->pos.vx -= gPushOut.vx;
        a->pos.vz -= gPushOut.vz;
        if (b->state >= 2) {
            if (b->state == 4) {
                a->vel.s.vx = -n.vx / 48;
                a->vel.s.vz = -n.vz / 48;
                a->vel.s.vy = 0;
                a->pushTime = 20;
            } else {
                a->vel.s.vx = -gPushVel.vx * 3 + gCarVelB.vx;
                a->vel.s.vz = -gPushVel.vz * 3 + gCarVelB.vz;
                a->vel.s.vy = 0;
                a->pushTime = 0x20;
            }
        }
        a->pushSpin = a->hitAngle >> 2;
        a->rotZSpeed = randRange(200) - 100;
        if (a->rotXSpeed == 0) {
            a->rotXSpeed = -randRange(0x40) + 0x20;
        }
    } else if (a->state == 1) {
        a->pos.vx -= gPushOut.vx;
        a->pos.vz -= gPushOut.vz;
        if (b->state >= 2) {
            a->vel.s.vx = -gPushVel.vx * 3 + gCarVelB.vx / 2;
            a->vel.s.vz = -gPushVel.vz * 3 + gCarVelB.vz / 2;
            a->vel.s.vy = 0;
        }
        a->pushTime = 0x10;
        a->pushSpin = a->hitAngle >> 4;
    }
    if (b->state == 0) {
        b->pos.vx += gPushOut.vx;
        b->pos.vz += gPushOut.vz;
        if (a->state >= 2) {
            if (b->state == 4) {
                b->vel.s.vx = n.vx / 48;
                b->vel.s.vz = n.vz / 48;
                b->vel.s.vy = 0;
                b->pushTime = 20;
            } else {
                b->vel.s.vx = gPushVel.vx * 2 + gCarVelA.vx;
                b->vel.s.vz = gPushVel.vz * 2 + gCarVelA.vz;
                b->vel.s.vy = 0;
                b->pushTime = 0x20;
            }
        }
        b->pushSpin = b->hitAngle >> 2;
        b->rotZSpeed = randRange(200) - 100;
        if (b->rotXSpeed == 0) {
            b->rotXSpeed = -randRange(0x40) + 0x20;
        }
    } else if (b->state == 1) {
        b->pos.vx += gPushOut.vx;
        b->pos.vz += gPushOut.vz;
        if (a->state >= 2) {
            b->vel.s.vx = gPushVel.vx * 2 + gCarVelA.vx / 2;
            b->vel.s.vz = gPushVel.vz * 2 + gCarVelA.vz / 2;
            b->vel.s.vy = 0;
            b->pushTime = 0x10;
        }
        b->pushSpin = a->hitAngle >> 4;
    }
}

typedef struct {
    u8 pad0[0xA];
    s16 hitAngle;
    s16 lookAhead;
    s16 state;
    VECTOR pos;
    u8 pad20[2];
    s16 rotY;
    u8 pad24[4];
    u32 sizeX;
    u8 pad2C[4];
    u32 sizeZ;
    u8 pad34[8];
    s16 localVelZ;
    u8 pad3E[0x2A];
    s16 accel;
    s16 braking;
    u8 pad6C[2];
    s16 reversing;
} Unk800562F8;

extern s32 gCarDist;

s16 carsOverlap(Unk800562F8 *a, Unk800562F8 *b, s32 c);
void collideCars();

s32 checkCarCollision(Unk800562F8 *a, Unk800562F8 *b) {
    s16 hit;
    s16 ang;
    s16 rel;
    s16 r;
    s32 dy;

    dy = a->pos.vy - b->pos.vy;
    if (ABS(dy) >= 0xFB) {
        return 0;
    }
    hit = carsOverlap(a, b, -1);
    if (hit != 0) {
        collideCars(a, b, 0, hit);
        ang = (s16)(a->rotY - b->rotY);
        if (a->state != 2) {
            a->braking = 2;
        }
        return (ang << 20) >> 20;
    }
    ang = ((s16)(angleXZ32(&b->pos, &a->pos) - a->rotY) << 20) >> 20;
    rel = ang;
    if (a->lookAhead < gCarDist) {
        return 0;
    }
    if (a->reversing != 0) {
        rel = 0x1000 - ang;
    }
    r = rel;
    if (absInt(r) >= 0x3FD) {
        return 0;
    }
    if (a->state != 0) {
        return 0;
    }
    a->braking = 2;
    if (absInt(r) > 0x100 && gCarDist > 0x3E8) {
        return 0;
    }
    if (a->localVelZ > 0x20) {
        a->accel = -8;
    } else {
        a->accel = 0;
    }
    if (gCarDist <= 0x300) {
        a->accel = -16;
    }
    return 0;
}

typedef struct {
    struct Node *next;
    struct Node *prev;
} Unk8005648C_Node;

typedef struct {
    u8 pad0[0x24];
    Unk8005648C_Node list[29];
} Unk8005648C;

s32 addToCarList(s32 size, struct Task *t) {
    Unk8005648C_Node *node = (Unk8005648C_Node *)t;
    Unk8005648C *p = (Unk8005648C *)gTaskPtrs1[11]->vals;
    s16 k;

    if ((s16)size < 0) {
        return 0;
    }
    k = (s16)size >> 7;
    if (k > 28) {
        k = 28;
    }
    node->prev = p->list[k].next;
    node->next = NULL;
    p->list[k].next = (struct Node *)node;
    return -1;
}

typedef struct Unk800564EC_Node {
    s32 key;
    struct Unk800564EC_Node *next;
} Unk800564EC_Node;

typedef struct {
    Unk800564EC_Node *head;
    s32 pad;
} Unk800564EC_Bucket;

typedef struct {
    u8 pad0[2];
    s16 unk2;
    u8 pad4[0x20];
    Unk800564EC_Bucket b[31];
} Unk800564EC_Grid;

extern void *gHitCar;

s16 collideWithCars(s16 id, void *p) {
    Unk800564EC_Grid *g = (Unk800564EC_Grid *)gTaskPtrs1[11]->vals;
    Unk800564EC_Node *n;
    s16 hit = 0;
    u16 i = 0;
    u16 r;
    s16 row;
    s32 last;

    if (id < 0) {
        return 0;
    }
    row = id >> 7;
    if (gDrawView == 7) {
        row = 10;
    }
    gPlayerCrashed = 0;
    gHitCar = NULL;
    if (row > 26) {
        row = 26;
    }
    last = row + 4;
    if (last > 30) {
        last = 30;
    }
    if (row < 4) {
        n = g->b[0].head;
    } else {
        n = g->b[row - 4].head;
    }
    while (i++ < 100) {
        if (n->key == 0) {
            if (g->unk2 != 0) {
                r = checkCarCollision((Unk800562F8 *)n, p);
            } else {
                r = checkCarCollision(p, (Unk800562F8 *)n);
            }
            if (r != 0) {
                hit = r;
            }
        }
        n = n->next;
        if (n->key > last) {
            break;
        }
    }
    if (i < 100) {
        ((Unk800564EC_Node *)p)->next = g->b[row].head;
        ((Unk800564EC_Node *)p)->key = 0;
        g->b[row].head = p;
        return hit;
    }
}

extern s16 gSpawnOffsetsX[];
extern s16 gSpawnOffsetsZ[];

u16 getMapCellAt();

s32 spawnTrafficAt(x, z, arg2, arg3, k)
s32 x;
s32 z;
s32 arg2;
s32 arg3;
s16 k;
{
    s16 i;
    s16 tx;
    s16 tz;

    i = 4;
    while (i--) {
        tx = x * 2 + gSpawnOffsetsX[i];
        tz = z * 2 + gSpawnOffsetsZ[i];
        if ((s16)spawnForCell(getMapCellAt(tx, tz), tx, tz, k)) {
            return -1;
        }
    }
    return 0;
}

// NON_MATCHING: register choice, 34 instructions
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh3/nonmatchings/game_53BB8", spawnTrafficRow);
#else
typedef struct {
    s16 angle;
    u16 dx;
    u16 dz;
} Unk80087B04;

extern Unk80087B04 gViewCells[];
extern s16 gViewRowStart2[];

void spawnTrafficRow(forward, a, b)
s16 forward;
s16 a;
s16 b;
{
    s16 cellX = gCameraPos.vx >> 9;
    s16 cellZ = gCameraPos.vz >> 9;
    s16 lo = (gCameraRotY & 0xFFF) - 0x80;
    s16 hi = (gCameraRotY & 0xFFF) + 0x80;
    s16 k;
    s16 x;
    s16 z;
    s16 *tbl;

    if (lo < 0) {
        lo += 0x1000;
        hi += 0x1000;
    }
    if (forward) {
        tbl = gViewRowStart2;
        k = tbl[lo / 128];
        while (gViewCells[k].angle < lo) {
            k++;
        }
        for (; hi >= gViewCells[k].angle; k++) {
            x = cellX + gViewCells[k].dx;
            z = cellZ + gViewCells[k].dz;
            spawnTrafficAt(x, z, a, b, 0);
        }
    } else {
        tbl = gViewRowStart2;
        k = tbl[lo / 128];
        while (gViewCells[k].angle < hi) {
            k++;
        }
        for (; lo < gViewCells[k].angle; k--) {
            x = cellX + gViewCells[k].dx;
            z = cellZ + gViewCells[k].dz;
            spawnTrafficAt(x, z, a, b, 0);
        }
    }
}
#endif

void func_80056B08(void) {
    u8 unused[24];
}

s32 getMapCell(VECTOR *pos) {
    return (u16)(gMapBlocks[((pos->vx >> 12) & 0x3F) + ((pos->vz >> 6) & 0x1FC0)].block->cells + (((u32)(pos->vx & 0xFFF) >> 8) + (((u32)(pos->vz & 0xFFF) >> 8) << 4)))->flags;
}

u16 getMapCellAt(u32 x, u32 z) {
    VECTOR unused;

    return (gMapBlocks[((x >> 4) & 0x3F) + ((z << 2) & 0x1FC0)].block->cells + ((x & 0xF) + ((z & 0xF) << 4)))->flags;
}

u16 getMapCellAtPos(s32 x, s32 z) {
    return (gMapBlocks[((x >> 12) & 0x3F) + ((z >> 6) & 0x1FC0)].block->cells + (((u32)(x & 0xFFF) >> 8) + (((u32)(z & 0xFFF) >> 8) << 4)))->flags;
}

extern s16 gHitAngle;
extern s16 gCarsTouchDist;

s16 carsOverlap(Unk800562F8 *a, Unk800562F8 *b, s32 c) {
    s16 d;
    s16 s;
    u32 ra, rb, r, sum;
    VECTOR unused;

    gCarDist = distanceXZ32(&a->pos, &b->pos);
    if (gCarDist > 0xC00) {
        return 0;
    }
    gHitAngle = angleXZ32(&a->pos, &b->pos);
    d = gHitAngle - a->rotY;
    s = gSinTable[d & 0x7FF];
    ra = s != 0 ? a->sizeX / s : 0x200;
    s = gSinTable[(d + 0x400) & 0x7FF];
    r = s != 0 ? a->sizeZ / s : 0x200;
    if (r < ra) {
        ra = r;
        a->hitAngle = ((d + 0x400) & 0x7FF) - 0x400;
    } else {
        a->hitAngle = (d & 0x7FF) - 0x400;
    }
    d = gHitAngle - b->rotY;
    s = gSinTable[d & 0x7FF];
    rb = s != 0 ? b->sizeX / s : 0x4000;
    s = gSinTable[(d + 0x400) & 0x7FF];
    r = s != 0 ? b->sizeZ / s : 0x4000;
    if (r < rb) {
        rb = r;
        b->hitAngle = ((d + 0x400) & 0x7FF) - 0x400;
    } else {
        b->hitAngle = (d & 0x7FF) - 0x400;
    }
    sum = ra + rb;
    if (gCarDist < sum) {
        return sum - gCarDist;
    }
    gCarsTouchDist = sum;
    return 0;
}

typedef struct {
    u8 pad0[0x9E];
    s16 blinkTimer1;
    s16 blinkSpeed1;
    s16 blinkLight1;
    s16 blinkTimer2;
    s16 blinkSpeed2;
    s16 blinkLight2;
} Unk80056E84;

void updateBlinkers(void) {
    Unk80056E84 *p = (Unk80056E84 *)gCurTask->vals;

    p->blinkTimer1 -= p->blinkSpeed1;
    if (p->blinkTimer1 < 0) {
        p->blinkTimer1 = 64;
        p->blinkLight1 ^= 3;
        gModelLight1 = p->blinkLight1;
    } else {
        gModelLight1 = 0;
    }
    p->blinkTimer2 -= p->blinkSpeed2;
    if (p->blinkTimer2 < 0) {
        p->blinkTimer2 = 64;
        p->blinkLight2 ^= 3;
        gModelLight2 = p->blinkLight2;
    } else {
        gModelLight2 = 0;
    }
}

s32 drawTrafficCar(void) {
    Unk800462E4 *p = (Unk800462E4 *)gCurTask->vals;

    updateBlinkers();
    gTempPos.vx = p->rotX;
    gTempPos.vy = p->rotY;
    gTempPos.vz = p->rotZ;
    if (drawModelAt((void *)gModels[p->model], &p->pos, &gTempPos.vx) == 0) {
        p->offscreenTime++;
        if (p->wobbleTime < 20) {
            return 0;
        }
        if ((s16)distanceXZ32(&p->pos, &gCameraPos) <= 0x800 && p->offscreenTime <= 60) {
            return 0;
        }
        if (p->offscreenTime <= 30) {
            return 0;
        }
        p->pos.vx = -0x2000;
        p->pos.vz = -0x2000;
        gCurTask->func = removeSelfTask;
        return -1;
    }
    drawCarShadow(p);
    p->offscreenTime = 0;
    return 0;
}

typedef struct {
    u8 pad0[0xC2];
    s16 crashDelay;
} Unk80057064;

void updateCrashDelay(Unk80057064 *obj) {
    if (obj->crashDelay != 0) {
        obj->crashDelay = stepTowards(obj->crashDelay, 0, gFrameStep);
    }
}

void playTrafficCrash(Unk800570A8 *obj) {
    if (obj->crashDelay == 0) {
        playCrashSound(obj->pos, obj->state);
        obj->crashDelay = randRange(30) + 30;
    }
}

typedef struct {
    u8 pad0[0xA];
    s16 hitAngle;
    u8 padC[4];
    VECTOR pos;
    s16 rotX;
    s16 rotY;
    u8 pad24[8];
    s32 sizeY;
    u8 pad30[0x20];
    s16 pushX;
    u8 pad52[2];
    s16 pushZ;
    u8 pad56[0x1C];
    s16 pushTime;
    s16 pushSpin;
    u8 pad76[0x14];
    s16 spinY;
} Unk800570F4;

void keepTrafficOnRoad();

void trafficWreckTask(void) {
    Unk800570F4 *p = (Unk800570F4 *)gCurTask->vals;

    updateCrashDelay((Unk80057064 *)p);
    keepTrafficOnRoad(p);
    if ((s16)drawTrafficCar() != 0) {
        return;
    }
    p->rotY += p->spinY >> 2;
    p->spinY = stepTowards(p->spinY, 0, 2);
    if (collideWithCars(gDrawOtz, p) != 0) {
        playTrafficCrash(p);
        p->pushSpin = p->hitAngle >> 2;
    }
    if (p->pushTime != 0) {
        p->pushTime--;
        p->pos.vx += (p->pushX * p->pushTime) >> 5;
        p->pos.vz += (p->pushZ * p->pushTime) >> 5;
        p->pos.vy = (s16)getGroundHeight(&p->pos) + (p->sizeY >> 12);
        p->rotY += (p->pushSpin * p->pushTime) >> 5;
    }
    p->rotY += p->pushSpin;
    p->pushSpin = stepTowards(p->pushSpin, 0, 1);
    checkTrafficBlast((Unk80054D5C *)p);
}

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
    s16 rotX;
    u8 pad22[2];
    s16 rotZ;
    u8 pad26[2];
    s32 sizeX;
    u8 pad2C[4];
    s32 sizeZ;
    u8 pad34[8];
    s16 speed;
    u8 pad3E[0x12];
    s16 pushX;
    u8 pad52[2];
    s16 pushZ;
    u8 pad56[0x22];
    VECTOR home;
    u8 pad88[6];
    s16 rotXSpeed;
    u8 pad90[2];
    s16 rotZSpeed;
    u8 pad94[0x1A];
    s16 baseY;
} Unk8005727C_Obj;

void wobbleTraffic(Unk8005727C_Obj *o) {
    s32 h;

    o->rotZ += o->rotZSpeed;
    if (o->rotZ > 0) {
        o->rotZSpeed -= 10;
    } else {
        o->rotZSpeed += 10;
    }
    o->rotZ = stepTowards(o->rotZ, 0, 16);
    o->rotX += o->rotXSpeed;
    if (o->rotX > 0) {
        o->rotXSpeed -= 10;
    } else {
        o->rotXSpeed += 10;
    }
    o->rotX = stepTowards(o->rotX, 0, 16);
    h = getGroundHeight(&o->pos);
    if ((s16)h - o->baseY > 0x20) {
        h = (u16)o->baseY;
        o->pushX = 0;
        o->pushZ = 0;
        o->speed = 0;
        o->pos.vx = o->home.vx;
        o->pos.vz = o->home.vz;
    }
    o->baseY = h;
    o->pos.vy = (s16)h + ((gSinTable[o->rotZ & 0x7FF] * (o->sizeX >> 12)) >> 12) +
                ((gSinTable[o->rotX & 0x7FF] * (o->sizeZ >> 12)) >> 12);
}

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
    s16 rotX;
    s16 rotY;
    u8 pad24[8];
    s32 sizeY;
    u8 pad30[0x20];
    s16 velX;
    s16 unk52;
    s16 velZ;
    u8 pad56[0x1E];
    s16 pushSpin;
    u8 pad76[0x12];
    s16 wobbleTime;
    s16 velY;
    s16 spin;
    u8 pad8E[0x2E];
    s16 voice;
} Unk80057400;

void trafficFlyTask(void) {
    Unk80057400 *p = (Unk80057400 *)gCurTask->vals;
    VECTOR unused;

    p->wobbleTime++;
    updateCrashDelay((void *)p);
    keepTrafficOnRoad(p);
    p->pos.vy += p->velY * gFrameStep;
    p->velY -= gFrameStep * 2;
    if (p->velY < 0 && p->pos.vy < (s16)getGroundHeight(&p->pos) + (p->sizeY >> 12)) {
        p->pos.vy = (s16)getGroundHeight(&p->pos) + 200;
        p->velY = -p->velY / 2;
        if (p->spin == 0) {
            p->pushSpin = 0x40;
            p->velY = 0x100;
            p->rotX = 0x800;
            stopVoiceSafe(p->voice);
            p->voice = -1;
            gTrafficCount--;
            gCurTask->func = trafficWreckTask;
        } else {
            p->velX = 0;
            p->velZ = 0;
            p->rotX = 0x800;
            p->spin = -p->spin / 4;
        }
    }
    if (distanceXZ32(&p->pos, &gCameraPos) > 0x3000) {
        if (gCurTask->offscreenTime++ > 2) {
            stopVoiceSafe(p->voice);
            p->voice = -1;
            gTrafficCount--;
            gCurTask->func = removeSelfTask;
        }
        return;
    }
    gCurTask->offscreenTime = 0;
    if ((s16)drawTrafficCar()) {
        addToCarList(gDrawOtz, (void *)p);
        stopVoiceSafe(p->voice);
        p->voice = -1;
        gTrafficCount--;
        return;
    }
    if (collideWithCars(gDrawOtz, p)) {
        playTrafficCrash(p);
    }
    p->pos.vx += p->velX * gFrameStep;
    p->pos.vz += p->velZ * gFrameStep;
    p->rotY += 0x40;
    p->rotX -= p->spin;
}

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
    SVECTOR rot;
    u8 pad28[0x14];
    s16 speed;
    u8 pad3E[0x12];
    s16 pushX;
    u8 pad52[2];
    s16 pushZ;
    u8 pad56[0x1C];
    s16 pushTime;
    u8 pad74[4];
    VECTOR prev;
} Unk800576E8;

extern SVECTOR D_800B58C0;

void keepTrafficOnRoad(Unk800576E8 *p) {
    SVECTOR v = D_800B58C0;

    if (p->pushTime != 0) {
        gTempVec2.vx = p->pushX * 8 + p->pos.vx;
        gTempVec2.vz = p->pushZ * 8 + p->pos.vz;
    } else {
        transformPoint32(&p->rot, &v, &p->pos, &gTempVec2);
    }
    if ((s16)getGroundHeight(&gTempVec2) - p->pos.vy > 0x30) {
        p->pushX = 0;
        p->pushZ = 0;
        p->speed = 0;
        p->pos.vx = p->prev.vx;
        p->pos.vz = p->prev.vz;
    }
    p->prev.vx = p->pos.vx;
    p->prev.vz = p->pos.vz;
}

void startTrafficFly(void) {
    struct Task *t = gCurTask;
    s16 *d = (s16 *)t->vals;

    d[0x39] = 0x60;
    d[0x45] = 0x40;
    d[0x46] = 0x40;
    t->func = trafficFlyTask;
}

typedef struct {
    u8 pad0[0xE];
    s16 state;
    VECTOR pos;
    SVECTOR rot;
    u8 pad28[0x14];
    s16 localVelZ;
    u8 pad3E[0x12];
    s16 pushX;
    s16 pad52;
    s16 pushZ;
    u8 pad56[8];
    s16 targetYaw;
    u8 pad60[8];
    s16 accel;
    u8 pad6A[8];
    s16 pushTime;
    s16 pushSpin;
    s16 unk76;
    VECTOR prev;
    s16 wobbleTime;
    u8 pad8A[0xE];
    s32 mapObj;
    u8 pad9C[0x12];
    s16 baseY;
    u8 padB0[4];
    s16 swayAngle;
    s16 swaySpeed;
    s16 padB8;
    s16 reverseTime;
    s16 voice;
} Unk80057818;

typedef struct {
    u8 pad0[0x60];
    u16 speed;
} Unk80057818_Car;

extern SVECTOR D_800B58C8;
extern SVECTOR D_800B58D0;
extern s16 gSinTable[];
void trafficCarTask(void);
void keepTrafficOnRoad();

void trafficTask(void) {
    Unk80057818 *p = (Unk80057818 *)gCurTask->vals;
    VECTOR unused;
    SVECTOR v;
    VECTOR pt;
    s16 speed;

    updateCrashDelay(p);
    setVoicePos(&p->pos, p->rot.vy, p->voice);
    if (p->targetYaw != -1) {
        p->rot.vy = stepAngleTowards(p->rot.vy, p->targetYaw, gFrameStep * 32);
        if (p->rot.vy == p->targetYaw) {
            p->targetYaw = -1;
        }
    } else {
        transformPoint32(&p->rot, &D_800B58C8, &p->pos, &pt);
        if (abs((s16)getGroundHeight(&pt) - p->baseY) > 200) {
            p->targetYaw = p->rot.vy - 0x400;
        }
    }
    transformPoint32(&p->rot, &D_800B58D0, &p->pos, &pt);
    if (abs((s16)getGroundHeight(&pt) - p->baseY) > 200) {
        p->reverseTime = 60;
    }
    if (p->pushTime != 0) {
        p->unk76 = 0;
        p->localVelZ = 0;
        p->accel = 0;
        p->pushTime--;
        p->pos.vx += p->pushX * p->pushTime >> 5;
        p->pos.vz += p->pushZ * p->pushTime >> 5;
        p->rot.vy += p->pushSpin * p->pushTime >> 5;
        if (p->pushTime == 0) {
            stopVoiceSafe(p->voice);
            p->voice = -1;
            p->mapObj = 0;
            p->state = 0;
            gTrafficCount--;
            gRoadTrafficCount++;
            gCurTask->func = trafficCarTask;
        }
    } else if (p->reverseTime != 0) {
        p->reverseTime--;
        p->prev.vx = p->pos.vx;
        p->prev.vz = p->pos.vz;
        v.vx = 0;
        v.vy = 0;
        v.vz = -(gFrameStep * 8);
        transformPoint32(&p->rot, &v, &p->pos, &p->pos);
    } else {
        v.vx = 0;
        v.vy = 0;
        speed = ((Unk80057818_Car *)gPlayerCar)->speed;
        if (speed < 0x640) {
            v.vz = (gSinTable[p->swayAngle] * 5 >> 12) + 0x12;
        } else {
            v.vz = (speed >> 5) + (gSinTable[p->swayAngle] * 5 >> 12) - 0x20;
        }
        p->swayAngle = (p->swayAngle + p->swaySpeed) & 0xFFF;
        p->prev.vx = p->pos.vx;
        p->prev.vz = p->pos.vz;
        v.vz *= gFrameStep;
        transformPoint32(&p->rot, &v, &p->pos, &p->pos);
    }
    keepTrafficOnRoad(p);
    p->wobbleTime++;
    wobbleTraffic(p);
    if (distanceXZ32(&p->pos, &gCameraPos) > 15000) {
        if (gCurTask->offscreenTime++ > 2) {
            stopVoiceSafe(p->voice);
            p->voice = -1;
            gTrafficCount--;
            gCurTask->func = removeSelfTask;
        }
    } else {
        gCurTask->offscreenTime = 0;
        if ((s16)drawTrafficCar() != 0) {
            stopVoiceSafe(p->voice);
            p->voice = -1;
            gTrafficCount--;
            addToCarList(0xD80, (struct Task *)p);
        } else {
            if (collideWithCars(gDrawOtz, p) != 0) {
                playTrafficCrash(p);
            }
            checkTrafficBlast(p);
        }
    }
}

INCLUDE_SDATA("asm/dh3/nonmatchings/game_53BB8", D_800B58C8);

INCLUDE_SDATA("asm/dh3/nonmatchings/game_53BB8", D_800B58D0);

typedef struct {
    u8 pad0[8];
    s16 model;
    s16 padA[2];
    s16 state;
    VECTOR pos;
    SVECTOR rot;
    s32 size[4];
    s16 localVelX;
    s16 localVelY;
    s16 localVelZ;
    u8 pad3E[0x1A];
    u16 cruiseSpeed;
    s16 dir;
    s16 pad5C;
    s16 targetYaw;
    s16 unk60;
    s16 unk62;
    s16 pad64[2];
    s16 accel;
    s16 braking;
    s16 pad6C;
    s16 reversing;
    s16 offscreenTime;
    s16 pushTime;
    s16 pushSpin;
    s16 unk76;
    VECTOR prev;
    s16 wobbleTime;
    s16 pad8A[2];
    s16 rotXSpeed;
    s16 rotYSpeed;
    s16 rotZSpeed;
    s16 pad94[2];
    s32 mapObj;
    s16 pad9C;
    s16 blinkTimer1;
    s16 blinkSpeed1;
    s16 blinkLight1;
    s16 blinkTimer2;
    s16 blinkSpeed2;
    s16 blinkLight2;
    s16 unkAA;
    s16 padAC;
    s16 baseY;
    s16 padB0[2];
    s16 swayAngle;
    s16 swaySpeed;
    u8 unkB8;
    u8 padB9;
    s16 reverseTime;
    s16 voice;
    s16 padBE[2];
    s16 crashDelay;
} Unk80057CE4;

int abs(int);
void trafficTask(void);

void initTraffic(void) {
    Unk80057CE4 *p = (Unk80057CE4 *)gCurTask->vals;
    s16 a;

    p->reverseTime = 0;
    p->targetYaw = -1;
    p->swayAngle = randRange(0x1000);
    p->swaySpeed = randRange(0x40) + 0x20;
    p->baseY = p->pos.vy = (s16)getGroundHeight(&p->pos);
    p->mapObj = 0;
    p->dir = gCurTask->args[1];
    p->rot.vy = gDirAngles[gCurTask->args[1]];
    p->rot.vx = 0;
    p->rot.vz = 0;
    if (gPlayerZone == 2) {
        p->rot.vy = randRange(0x200) - 0x100 + p->rot.vy;
        p->pos.vx += (s16)randRange(0x800) - 0x400;
        p->pos.vz += (s16)randRange(0x800) - 0x400;
    }
    p->prev.vx = p->pos.vx;
    p->prev.vz = p->pos.vz;
    p->prev.vy = p->pos.vy;
    a = abs(((s16)(p->rot.vy - gPlayerCar->rotY) << 20) >> 20);
    if (p->unkB8 == 0 && a > 0x200 && a < 0x600) {
        gTrafficCount--;
        gCurTask->func = removeSelfTask;
        return;
    }
    p->voice = playSound(&gSoundReq, (s32)idleVoice);
    p->localVelY = 0;
    p->localVelX = 0;
    if (gPlayerZone == 2) {
        p->cruiseSpeed = 0x10;
    } else {
        p->cruiseSpeed = 0x40;
    }
    p->unk60 = 0;
    p->localVelZ = p->cruiseSpeed;
    p->unk76 = -1;
    p->crashDelay = 0;
    p->unk62 = 0;
    p->braking = 0;
    p->accel = 0;
    p->reversing = 0;
    p->model = randRange(10) + 30;
    p->offscreenTime = 0;
    p->pushTime = 0;
    p->pushSpin = 0;
    p->wobbleTime = 0;
    p->state = 0;
    p->rotXSpeed = 0;
    p->rotYSpeed = 0;
    p->rotZSpeed = 0;
    getModelSize(p->model, p->size);
    p->blinkTimer1 = randRange(0x40);
    p->blinkTimer2 = randRange(0x40);
    p->blinkSpeed1 = 6;
    p->blinkSpeed2 = 7;
    p->blinkLight1 = 1;
    p->blinkLight2 = 2;
    p->unkAA = 0;
    setEngineSound(p->model);
    trafficTask();
    gCurTask->func = trafficTask;
}

typedef struct {
    u8 pad0[8];
    s16 model;
    u8 padA[6];
    VECTOR pos;
    s16 rotX;
    s16 rotY;
    u8 pad24[0x2C];
    s16 pushX;
    u8 pad52[2];
    s16 pushZ;
    u8 pad56[0x1A];
    s16 offscreenTime;
    s16 pushTime;
    s16 pushSpin;
    u8 pad76[0x22];
    u8 *mapObj;
} Unk80057F88;

void trafficCarTask(void) {
    Unk80057F88 *p = (Unk80057F88 *)gCurTask->vals;

    keepTrafficOnRoad(p);
    wobbleTraffic(p);
    updateCrashDelay((Unk80057064 *)p);
    if (!drawModelAt((void *)gModels[p->model], &p->pos, &p->rotX)) {
        if (p->offscreenTime > 0xF0) {
            if (p->mapObj != NULL) {
                p->mapObj[4] = 0xFF;
            } else {
                gRoadTrafficCount--;
            }
            gCurTask->func = removeSelfTask;
        }
        p->offscreenTime += gFrameStep;
        return;
    }
    p->offscreenTime = 0;
    drawCarShadow(p);
    if (collideWithCars(gDrawOtz, p)) {
        playTrafficCrash(p);
    }
    if (p->pushTime != 0) {
        p->pushTime--;
        p->pos.vx += (p->pushX * p->pushTime) >> 5;
        p->pos.vz += (p->pushZ * p->pushTime) >> 5;
        p->pos.vy = (s16)getGroundHeight(&p->pos);
        p->rotY += (p->pushSpin * p->pushTime) >> 5;
    }
    checkTrafficBlast((Unk80054D5C *)p);
}

typedef struct {
    u8 pad0[8];
    s16 model;
    s16 padA[2];
    s16 state;
    VECTOR pos;
    SVECTOR rot;
    s32 size[4];
    s16 localVelX;
    s16 localVelY;
    s16 localVelZ;
    u8 pad3E[0x1A];
    u16 cruiseSpeed;
    s16 dir;
    s16 pad5C;
    s16 targetYaw;
    s16 unk60;
    s16 unk62;
    s16 pad64[2];
    s16 accel;
    s16 braking;
    s16 pad6C;
    s16 reversing;
    s16 offscreenTime;
    s16 pushTime;
    s16 pushSpin;
    s16 unk76;
    VECTOR prev;
    s16 wobbleTime;
    s16 pad8A[2];
    s16 rotXSpeed;
    s16 rotYSpeed;
    s16 rotZSpeed;
    s16 pad94[2];
    s32 mapObj;
    s16 pad9C;
    s16 blinkTimer1;
    s16 blinkSpeed1;
    s16 blinkLight1;
    s16 blinkTimer2;
    s16 blinkSpeed2;
    s16 blinkLight2;
    s16 unkAA;
    s16 padAC;
    s16 baseY;
    s16 padB0[2];
    s16 swayAngle;
    s16 swaySpeed;
    u8 unkB8;
    u8 padB9;
    s16 unkBA;
    s16 voice;
    s16 padBE[2];
    s16 crashDelay;
} Unk80058154;

int abs(int);
extern s32 gModels[];
u16 getMapCellAtPos(s32 x, s32 z);
void trafficCarTask(void);

void trafficCarInitTask(void) {
    Unk80058154 *p = (Unk80058154 *)gCurTask->vals;
    s16 a;

    p->crashDelay = 0;
    p->mapObj = 0;
    p->rot.vx = 0;
    p->rot.vz = 0;
    p->state = 0;
    p->pushTime = 0;
    p->pushSpin = 0;
    p->offscreenTime = 0;
    p->wobbleTime = 0;
    p->model = randRange(10) + 30;
    p->voice = -1;
    getModelSize(p->model, p->size);
    p->localVelY = 0;
    p->localVelX = 0;
    p->localVelZ = 0;
    p->cruiseSpeed = 0;
    p->baseY = p->pos.vy = (s16)getGroundHeight(&p->pos);
    p->rotXSpeed = 0;
    p->rotYSpeed = 0;
    p->rotZSpeed = 0;
    p->prev.vx = p->pos.vx;
    p->prev.vz = p->pos.vz;
    p->prev.vy = p->pos.vy;
    p->rot.vy = gDirAngles[getMapCellAtPos(p->pos.vx + 0x200, p->pos.vz) >> 12];
    if (p->rot.vy == 0) {
        p->rot.vy = gDirAngles[getMapCellAtPos(p->pos.vx - 0x200, p->pos.vz) >> 12];
        if (p->rot.vy == 0) {
            p->rot.vy = gDirAngles[getMapCellAtPos(p->pos.vx, p->pos.vz - 0x200) >> 12];
            if (p->rot.vy == 0) {
                p->rot.vy = gDirAngles[getMapCellAtPos(p->pos.vx, p->pos.vz + 0x200) >> 12];
                if (p->rot.vy == 0) {
                    p->rot.vy = randRange(0x1000);
                }
            }
        }
    }
    if (gPlayerZone == 2) {
        p->rot.vy = randRange(0x200) - 0x100 + p->rot.vy;
        p->pos.vx += (s16)randRange(0x800) - 0x400;
        p->pos.vz += (s16)randRange(0x800) - 0x400;
    } else {
        p->rot.vy = randRange(0x80) - 0x40 + p->rot.vy;
    }
    a = abs(((s16)(p->rot.vy - gPlayerCar->rotY) << 20) >> 20);
    if (a > 0x200 && a < 0x600) {
        gRoadTrafficCount--;
        gCurTask->func = removeSelfTask;
        return;
    }
    drawModelAt((void *)gModels[p->model], &p->pos, &p->rot.vx);
    drawCarShadow(p);
    gCurTask->func = trafficCarTask;
}

typedef struct {
    u8 pad0[8];
    s16 model;
    u8 padA[2];
    s16 lookAhead;
    s16 state;
    VECTOR pos;
    s16 rotX;
    s16 rotY;
    s16 rotZ;
    u8 pad26[2];
    u8 size[0x10];
    s16 localVelX;
    s16 localVelY;
    s16 localVelZ;
    u8 pad3E[0x1A];
    s16 cruiseSpeed;
    u8 pad5A[0x16];
    s16 offscreenTime;
    s16 pushTime;
    s16 pushSpin;
    u8 pad76[2];
    VECTOR prev;
    s16 wobbleTime;
    u8 pad8A[4];
    s16 rotXSpeed;
    s16 rotYSpeed;
    s16 rotZSpeed;
    u8 pad94[4];
    u8 *obj;
    u8 pad9C[0x10];
    s16 slot;
    s16 baseY;
    u8 padB0[0xC];
    s16 voice;
    u8 padBE[4];
    s16 crashDelay;
} Unk80058418;

struct Task *createTrafficCar(s16 x, s16 z, u8 *obj, s32 type, s16 slot) {
    s16 ang = (((s16)type >> 8) << 9) + 0x400;
    struct Task *t = createTaskAfter(gTaskPtrs1[3], trafficCarTask, 0xC4);
    Unk80058418 *p;

    if (t != NULL) {
        p = (Unk80058418 *)t->vals;
        t->flags = 0x21;
        if (obj != NULL) {
            obj[4] = 0;
        }
        p->obj = obj;
        p->crashDelay = 0;
        p->model = type & 0xFF;
        p->slot = slot;
        p->prev.vx = p->pos.vx = (x << 9) + 0x80;
        p->prev.vz = p->pos.vz = (z << 9) + 0x80;
        p->prev.vy = p->pos.vy = (s16)getGroundHeight(&p->pos);
        p->rotY = ang;
        p->rotX = 0;
        p->rotZ = 0;
        p->lookAhead = 0;
        p->state = 0;
        p->localVelX = 0;
        p->localVelY = 0;
        p->localVelZ = 0;
        p->offscreenTime = 0;
        p->wobbleTime = 0;
        p->cruiseSpeed = 0;
        p->baseY = p->pos.vy = (s16)getGroundHeight(&p->pos);
        p->rotXSpeed = 0;
        p->rotYSpeed = 0;
        p->rotZSpeed = 0;
        p->pushTime = 0;
        p->pushSpin = 0;
        p->voice = -1;
        p->prev.vx = p->pos.vx;
        p->prev.vz = p->pos.vz;
        p->prev.vy = p->pos.vy;
        getModelSize(p->model, p->size);
    }
    return t;
}

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u32 uv0clut;
    s16 x1, y1;
    u32 uv1tpage;
    s16 x2, y2;
    u16 uv2;
    u16 pad1;
    s16 x3, y3;
    u16 uv3;
    u16 pad2;
} Unk800585A4_Prim;

typedef struct {
    u32 uv0clut;
    u8 pad4[4];
    u16 uv2;
    u16 uv3;
    u8 padC[4];
    u32 uv1tpage;
    u8 pad14[0x14];
} Unk800585A4_Tex;

void drawGlowSprite(s16 *xy, s16 z, s16 tex, s16 shade, s32 size, u8 *col) {
    POLY_FT4 *p = gNextPrim;
    Unk8018CDD4 *e = &gTexInfo[tex];

    p->x2 = p->x0 = xy[0] - size;
    p->x1 = p->x3 = xy[0] + size;
    p->y0 = p->y1 = xy[1] - size;
    p->y2 = p->y3 = xy[1] + size;
    *(u32 *)&p->u0 = *(u32 *)&e->u0;
    *(u32 *)&p->u1 = *(u32 *)&e->u1c;
    *(u16 *)&p->u2 = *(u16 *)&e->u2;
    *(u16 *)&p->u3 = *(u16 *)&e->u3;
    SetPolyFT4(p);
    SetShadeTex(p, 0);
    SetSemiTrans(p, 1);
    p->r0 = (col[0] * shade) >> 8;
    p->g0 = (col[1] * shade) >> 8;
    p->b0 = (col[2] * shade) >> 8;
    AddPrim(gCurOt + z, p++);
    gNextPrim = p;
}

extern CVECTOR D_800B58D8;
extern s16 gFlareSpread[];
extern s16 D_80093918[];

void drawLensFlare(xy, size)
s16 *xy;
s16 size;
{
    CVECTOR col = D_800B58D8;
    s32 shade;
    s32 dx;
    s32 dy;
    s32 dist;
    s32 r;
    s32 s;
    s32 d;
    s32 i;
    s32 py;
    s32 cx;
    s32 cy;

    if (xy[0] < -0x20) {
        return;
    }
    if (xy[0] > 0x160) {
        return;
    }
    if (xy[0] < 0x20) {
        shade = (xy[0] + 0x20) * 4;
    } else if (xy[0] > 0x120) {
        shade = (0x160 - xy[0]) * 4;
    } else {
        shade = 0x100;
    }
    dx = xy[0] - 160;
    dy = xy[1] - 120;
    dist = SquareRoot0(dx * dx + dy * dy);
    if (dist == 0) {
        return;
    }
    cx = 160;
    cy = 120;
    i = 5;
    do {
        py = dy * 3;
        r = absInt(dx * 2 + py + gFlareSpread[i]) % 400 - 200;
        xy[0] = cx + dx * r / dist;
        xy[1] = cy + dy * r / dist;
        s = absInt((r - dist) * gSinTable[(r * 9 + gFlareSpread[i]) & 0xFFF]) >> 13;
        if (s < 16) {
            s = 16;
        }
        d = 16;
        if (s > 16) {
            d = s;
        }
        shade = shade * size / d;
        col.r = (gSinTable[(r * 10 + gFlareSpread[i]) & 0xFFF] >> 5) + 32;
        col.g = (gSinTable[(r * 17 + gFlareSpread[i]) & 0xFFF] >> 5) + 32;
        col.b = (gSinTable[(r * 29 + gFlareSpread[i]) & 0xFFF] >> 5) + 32;
        if (shade > size * 2) {
            shade = size * 2;
        }
        if (s != 0) {
            drawGlowSprite(xy, 4, D_80093918[i], shade, s, &col);
        }
    } while (i--);
}

INCLUDE_SDATA("asm/dh3/nonmatchings/game_53BB8", D_800B58D8);

extern void drawLensFlare(s16 *sxy, s32 a);

void sunTask(void) {
    SVECTOR v = {0xFA0, 0x7D0, 0xFA0, 0};
    s16 sxy[2];
    CVECTOR col = {0x78, 0x78, 0x78, 0};

    if ((u8 *)gNextPrim - gPrimStart > 0xD70FU) {
        return;
    }
    PushMatrix();
    TransMatrix(&gTempMatrix, &gZeroVec32);
    SetRotMatrix(&gViewMatrix);
    SetTransMatrix(&gTempMatrix);
    RotTransPers(&v, (s32 *)sxy, &gGteP, &gGteFlag);
    PopMatrix();
    if (gPlayerCar->externalView != 0 && (u16)(sxy[0] + 0x20) <= 0x180) {
        drawGlowSprite(sxy, 0x3FE, 0x254, 0x100, 0x10, &col);
        drawLensFlare(sxy, 0x20);
    }
}

typedef struct {
    u8 pad0[0x88];
    s16 time;
    u8 pad8A[0x12];
    s16 nextPending;
} Unk80058C44;

void stageEndTask(void) {
    Unk80058C44 *p = (Unk80058C44 *)gCurTask->vals;

    p->time += gFrameStep;
    if (p->time++ >= 0x8D && p->nextPending != 0) {
        if (gIsSubway != 0) {
            gEndReason = 0;
            gLoadedLevel = -1;
            gStage++;
            gLevel = gStageInfo[gStage].level;
            p->nextPending = 0;
            return;
        }
        nextBomb();
        p->nextPending = 0;
    }
    if (p->time > 0xF0) {
        removeCurrentTask();
    }
}

typedef struct {
    VECTOR pos;
    u8 pad10[0xC8];
    s16 timer;
    u8 padDA[6];
    VECTOR pos2;
    SVECTOR rot;
    SVECTOR drot;
    s16 vel;
    s16 model;
} Unk80058D48;

void fallingModelTask(void) {
    Unk80058D48 *o = (Unk80058D48 *)gCurTask->vals;
    s16 dx = o->pos.vx - gCameraPos.vx;
    s16 dz = o->pos.vz - gCameraPos.vz;
    SVECTOR sv = {0, 0, 0, 0};
    s16 i;

    if (absInt(dx) > 0x4000 || absInt(dz) > 0x4000 || o->timer-- < 0) {
        if (gCurTask->offscreenTime++ >= 3) {
            removeCurrentTask();
        }
        return;
    }
    gCurTask->offscreenTime = 0;
    drawModelAt((void *)gModels[o->model], &o->pos2, (s16 *)&o->rot);
    o->pos2.vy += o->vel;
    o->vel -= 6;
    o->rot.vx += o->drot.vx;
    o->rot.vy += o->drot.vy;
    o->rot.vz += o->drot.vz;
    if (o->pos2.vy < (s16)getGroundHeight(&o->pos2)) {
        i = 3;
        do {
            sv.vy = randRange(0x40);
            sv.vx = randRange(0x80) - 0x40;
            sv.vz = randRange(0x80) - 0x40;
            shatterModel(&o->pos2, &o->rot, o->model, &sv);
        } while (i--);
        playSoundAtPos(10, &o->pos2);
        removeCurrentTask();
    }
}

typedef struct {
    VECTOR pos;
    SVECTOR unk10[10];
    SVECTOR unk60[10];
    u8 unkB0[10][4];
    s16 timer;
    u8 padDA[6];
    VECTOR pos2;
    SVECTOR rot;
    SVECTOR drot;
    s16 vel;
    s16 model;
} Unk80058F44;

typedef struct {
    u8 pad0[0x54];
    VECTOR pos;
} Unk80058F44_B;

extern VECTOR D_800BA228[];

void groundPuffInitTask(void);

void createFallingModel(s32 x, s32 z, s32 arg2, s16 model) {
    u8 col[4][4] = { { 0xF0, 0, 0, 0 }, { 0xF0, 0xF0, 0xF0, 0 }, { 0, 0, 0xF0, 0 }, { 0, 0, 0, 0 } };
    struct Task *t;
    s32 i;

    t = createPlainTask(fallingModelTask, 0x104);
    if (t != NULL) {
        Unk80058F44 *o = (Unk80058F44 *)t->vals;

        o->model = model;
        o->pos2.vx = o->pos.vx = x;
        o->pos2.vz = o->pos.vz = z;
        o->pos2.vy = o->pos.vy = (s16)getGroundHeight(&o->pos) + 0x80;
        o->rot.vx = 0;
        o->rot.vy = 0;
        o->rot.vz = 0;
        o->drot.vx = 0x40;
        o->drot.vy = randRange(0x40);
        o->drot.vz = 0x80;
        o->vel = 0xA4;
        for (i = 9; i != -1; i--) {
            o->unk10[i].vx = randRange(100);
            o->unk10[i].vz = randRange(100);
            o->unk10[i].vy = randRange(100);
            randRange(4);
            o->unkB0[i][0] = randRange(0x40);
            o->unkB0[i][1] = randRange(0x20);
            o->unkB0[i][2] = randRange(0x20);
            o->unk60[i].vx = randRange(50) - 80;
            o->unk60[i].vy = randRange(160) + 100;
            o->unk60[i].vz = randRange(80);
        }
        o->timer = 0xA0;
        for (i = 63; i != -1; i--) {
            D_800BA228[i].vx = 0x1000;
            D_800BA228[i].vz = 0x1000;
            D_800BA228[i].vy = (s16)randRange(2000) + 3000;
        }
    }
    t = createPlainTask(groundPuffInitTask, 0x68);
    if (t != NULL) {
        Unk80058F44_B *q = (Unk80058F44_B *)t->vals;

        q->pos.vx = x;
        q->pos.vz = z;
        q->pos.vy = (s16)getGroundHeight(&q->pos) + 200;
    }
}

typedef struct {
    u8 pad0[8];
    s16 wobble[16];
    s16 wobbleSpeed[16];
    s32 size;
    s32 growth;
    s16 pad50;
    s16 life;
    u8 pad54[0x10];
    s16 brightness;
    s16 angle;
} Unk8005919C;

extern void groundPuffTask(void);

void groundPuffInitTask(void) {
    Unk8005919C *p = (Unk8005919C *)gCurTask->vals;
    s16 i;

    i = 15;
    do {
        p->wobble[i] = randRange(180);
        p->wobbleSpeed[i] = 0;
    } while (i--);
    p->life = 25;
    p->size = 0x2000;
    p->growth = 0x200;
    p->brightness = 0x400;
    p->angle = randRange(0x1000);
    gCurTask->func = groundPuffTask;
}

typedef struct {
    u8 pad0[8];
    s16 wobble;
    u8 padA[0x1E];
    s16 wobbleSpeed;
    u8 pad2A[0x1E];
    s32 size;
    u8 pad4C[8];
    VECTOR pos;
    s16 brightness;
    s16 angle;
} Unk8005923C;

void groundPuffTask(void) {
    Unk8005923C *p = (Unk8005923C *)gCurTask->vals;
    s16 sxy[2];
    s32 z;
    u8 unused[8];

    PushMatrix();
    gRelPos.vx = p->pos.vx - gCameraPos.vx;
    gRelPos.vy = p->pos.vy - gCameraPos.vy;
    gRelPos.vz = p->pos.vz - gCameraPos.vz;
    ApplyMatrix(&gViewMatrix, &gRelPos, &gTempVec);
    SetRotMatrix(&gViewMatrix);
    TransMatrix(&gViewMatrix, &gTempVec);
    SetTransMatrix(&gViewMatrix);
    z = RotTransPers(&gZeroVec, (s32 *)sxy, &gGteP, &gGteFlag) << 2;
    p->angle += 0x20;
    p->size += 0x320;
    p->brightness -= 0x19;
    if (p->brightness < 0x10) {
        if (gCurTask->offscreenTime++ >= 3) {
            removeCurrentTask();
        }
        PopMatrix();
        return;
    }
    gCurTask->offscreenTime = 0;
    if (z < 0x20 || (u16)(sxy[1] + 100) > 0x190) {
        PopMatrix();
        return;
    }
    PopMatrix();
    if (gFrameStep != 0) {
        updateWobble(&p->wobble, &p->wobbleSpeed);
    }
}

typedef struct {
    u8 pad0[8];
    s16 model;
    s16 padA[3];
    VECTOR pos;
    SVECTOR rot;
    s32 sizeX;
    s32 sizeY;
    u8 pad30[0x58];
    s16 time;
    s16 riseSpeed;
    u8 pad8C[0x10];
    s16 bombIndex;
} Unk8005940C;

extern VECTOR gStartPos;
extern s16 gPlayerCarType;

void bombHitTask(void) {
    Unk8005940C *p = (Unk8005940C *)gCurTask->vals;
    s16 y;

    drawModelAt((void *)gModels[p->model], &p->pos, &p->rot.vx);
    p->rot.vx += gFrameStep * 20;
    p->rot.vy += gFrameStep * 8;
    p->rot.vz += gFrameStep * 3;
    p->pos.vy += p->riseSpeed * gFrameStep;
    p->riseSpeed -= gFrameStep;
    y = getGroundHeight(&p->pos) + (p->sizeY >> 12);
    if (y < gPlayerCar->pos.vy) {
        y = gPlayerCar->pos.vy;
    }
    if (p->pos.vy < y && p->riseSpeed < 0x14) {
        p->pos.vy = (s16)getGroundHeight(&p->pos);
        addPendingScore(100000);
        createShockwave(800, 100, &p->pos);
        createShockwave(800, 50, &p->pos);
        createDebris(&p->pos);
        createDebris(&p->pos);
        createBlastRing(&p->pos, 240, 50);
        createBlastRing(&p->pos, 200, 30);
        createFallingModel(p->pos.vx, p->pos.vz, 0, p->model);
        p->time = 0;
        if (*(s32 *)&D_801984F4[gBombIndex] != 0) {
            createThrownCitizen(&p->pos);
            createThrownCitizen(&p->pos);
            if (countEnemyIds() == 0) {
                gStartPos.vx = p->pos.vx;
                gStartPos.vz = p->pos.vz;
                gStartPos.vy = (s16)getGroundHeight(&gStartPos);
                gStartAngle = gPlayerCar->rotY;
                gPlayerCarType = gPlayerCar->type;
                p->bombIndex = -1;
                gCurTask->func = stageEndTask;
            } else {
                removeCurrentTask();
            }
        } else {
            p->bombIndex = -1;
            gCurTask->func = stageEndTask;
        }
    }
}

typedef struct {
    u8 pad0[0x24];
    s32 timeLeft;
} Unk800596B8;

void addStageTotals(void) {
    if (gTaskPtrs1[8] != NULL) {
        gSafetyTotal += gBombTimes[gBombIndex];
        gSafetyLeft += ((Unk800596B8 *)gTaskPtrs1[8]->vals)->timeLeft / 64;
        gCitizenTotal += 100;
    }
}

typedef struct {
    u8 pad0[8];
    s16 model;
    u8 padA[6];
    VECTOR pos;
    u8 pad20[8];
    u8 size[0x60];
    s16 time;
    s16 riseSpeed;
    u8 pad8C[0xC];
    s32 mapObj;
} Unk80059744;

void addStageTotals(void);
void bombHitTask(void);

s32 createBombHit(VECTOR *pos, s16 id) {
    struct Task *t;
    Unk80059744 *p;

    addStageTotals();
    t = createTaskAfter(gTaskPtrs1[3], bombHitTask, 0xC4);
    if (t != NULL) {
        p = (Unk80059744 *)t->vals;
        p->mapObj = 0;
        p->model = id;
        p->pos.vx = pos->vx;
        p->pos.vz = pos->vz;
        p->pos.vy = (s16)getGroundHeight(&p->pos);
        p->time = 0;
        p->riseSpeed = 60;
        getModelSize(p->model, p->size);
        return -1;
    }
    return 0;
}

typedef struct {
    u8 pad0[0xC];
    s16 pulse;
    u8 padE[2];
    VECTOR pos;
} Unk800597F8;

void drawBombMarker(void) {
    Unk800597F8 *p = (Unk800597F8 *)gCurTask->vals;
    s16 s;
    s16 v;
    s32 dt = gFrameStep;

    p->pulse += dt << 5;
    if (p->pulse >= 0x1000) {
        p->pulse = 0x1000;
        gTempVec2.vx = p->pos.vx;
        gTempVec2.vy = p->pos.vy + 0x100;
        gTempVec2.vz = p->pos.vz;
        drawMarkerOnLine(&gTempVec2, &gCameraPos, 0x1000);
    } else {
        for (s = 0x400; s >= 0; s -= 0x200) {
            v = s + p->pulse;
            if (v > 0x1000) {
                v = 0x1000;
            }
            gTempVec2.vx = p->pos.vx;
            gTempVec2.vy = p->pos.vy + 0x100;
            gTempVec2.vz = p->pos.vz;
            drawMarkerOnLine(&gTempVec2, &gCameraPos, v);
        }
    }
}

typedef struct {
    u8 pad0[8];
    s16 model;
    u8 padA[6];
    VECTOR pos;
    SVECTOR rot;
    u8 pad28[0x50];
    VECTOR startPos;
    s16 time;
    s16 riseSpeed;
    u8 pad8C[0xC];
    u8 *mapObj;
    s16 bombIndex;
} Unk80059924;

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
    s16 rotX;
    s16 rotY;
    u8 pad24[0x80];
    SVECTOR vel;
    u8 padAC[0x48];
    s32 cornerVelY;
    s32 cornerVelY1;
    s32 cornerVelY2;
    s32 cornerVelY3;
    u8 pad104[0x14];
    s16 spin;
    u8 pad11A[0x34];
    u16 padHeld;
    u8 pad150[0x20];
    s16 slide;
    s16 unk172;
    s16 roll;
    s16 pitch;
    u8 pad178[0x32];
    s16 cutscene;
} Unk80059924_Car;

typedef struct {
    u8 pad0[0x6C];
    s16 time;
} Unk80059924_Cam;

extern s16 gStageOver;
extern s16 gSinTable[];
extern VECTOR gStartPos;
extern s16 gPlayerCarType;
void heliIntroTask(void);
void carSlideTask(void);

void bombTask(void) {
    Unk80059924 *p = (Unk80059924 *)gCurTask->vals;
    Unk80059924_Car *q = (Unk80059924_Car *)gTaskPtrs1[3]->vals;
    Unk80059924_Cam *cam = (Unk80059924_Cam *)gTaskPtrs1[0]->vals;
    VECTOR unused;

    p->pos.vx = p->startPos.vx;
    p->pos.vy = p->startPos.vy;
    p->pos.vz = p->startPos.vz;
    if (p->bombIndex == gBombIndex) {
        drawBombMarker();
        if (p->time < 0x2000) {
            p->time += 0x20;
        }
    }
    if ((s16)drawModelAt((void *)gModels[p->model], &p->pos, &p->rot.vx) == 0) {
        if (distanceXZ32(&p->pos, &gCameraPos) > 0x5FA) {
            if (gCurTask->offscreenTime++ >= 3) {
                releaseMapObj((s32)p->mapObj);
                removeCurrentTask();
            }
            return;
        }
        gPlayerCrashed = 0;
        gCurTask->offscreenTime = 0;
    } else {
        gCurTask->offscreenTime = 0;
        collideWithCars(gDrawOtz, p);
    }
    if (gStageOver != 0) {
        createShockwave(800, 100, &p->pos);
        createShockwave(800, 50, &p->pos);
        createDebris(&p->pos);
        createDebris(&p->pos);
        createBlastRing(&p->pos, 240, 50);
        createBlastRing(&p->pos, 200, 30);
        removeCurrentTask();
        return;
    }
    if (gPlayerCrashed == 0) {
        return;
    }
    playHitSpeech();
    playBombSpeech();
    playCrashSound(&p->pos, 0);
    if (gLoadedLevel == 12) {
        gTaskPtrs1[23] = gCurTask;
        gTaskPtrs1[0]->func = bombCameraTask;
    }
    if (p->bombIndex == gBombIndex) {
        p->time = 0;
        p->riseSpeed = 0x28;
        if (p->mapObj != NULL) {
            p->mapObj[4] = 0;
        }
        pauseBombTimer();
        addStageTotals();
        gStartPos.vx = gPlayerCar->pos.vx;
        gStartPos.vz = gPlayerCar->pos.vz;
        gStartPos.vy = (s16)getGroundHeight(&gStartPos);
        gStartAngle = gPlayerCar->rotY;
        gPlayerCarType = gPlayerCar->type;
        gCurTask->func = bombHitTask;
        distanceXZ32(&p->startPos, &q->pos);
        q->padHeld = (q->rotY + 0x200) & 0xC00;
        q->spin = -0x40;
        q->vel.vx = gSinTable[-q->padHeld & 0xFFF] * 25 >> 5;
        q->vel.vz = gSinTable[(-q->padHeld + 0x400) & 0xFFF] * 25 >> 5;
        q->roll = q->pitch = 0xA00;
        q->slide = -0xC18;
        q->cornerVelY1 = -randRange(0x80) - 300;
        q->cornerVelY3 = -randRange(0x80) - 800;
        q->cornerVelY = -randRange(0x80) - 800;
        q->cornerVelY2 = -randRange(0x80) - 300;
        if (gTaskPtrs1[9] != NULL) {
            gTaskPtrs1[3]->saved = gTaskPtrs1[3]->func;
            gTaskPtrs1[3]->func = carSlideTask;
            ((Unk80059924_Car *)gPlayerCar)->cutscene = -1;
            gTaskPtrs1[0]->saved = gTaskPtrs1[0]->func;
            gTaskPtrs1[0]->func = heliIntroTask;
            cam->time = 0;
        }
    }
}

typedef struct {
    u8 pad0[8];
    s16 model;
    u8 padA[2];
    s16 pulse;
    s16 state;
    VECTOR pos;
    s16 rotX;
    s16 rotY;
    s16 rotZ;
    u8 pad26[2];
    s32 sizeX;
    u8 pad2C[4];
    s32 sizeZ;
    u8 pad34[4];
    s16 localVelX;
    s16 localVelY;
    s16 localVelZ;
    u8 pad3E[0x3A];
    VECTOR home;
    u8 pad88[0x10];
    u8 *mapObj;
    s16 bombIndex;
    u8 pad9E[0xE];
    s16 unkAC;
} Unk80059DC0;

void bombTask(void);

void createBomb(x, z, obj, n, k)
s16 x;
s16 z;
u8 *obj;
s16 n;
s16 k;
{
    struct Task *t;
    Unk80059DC0 *p;

    if (n + 1 != gBombIndex) {
        return;
    }
    if (gStageOver != 0) {
        return;
    }
    t = createTaskAfter(gTaskPtrs1[3], bombTask, 0xC4);
    if (t == NULL) {
        return;
    }
    if (obj != NULL) {
        obj[4] = 0;
    }
    p = (Unk80059DC0 *)t->vals;
    p->mapObj = obj;
    p->bombIndex = n + 1;
    p->model = n;
    p->unkAC = k;
    p->home.vx = p->pos.vx = (x << 9) + 0x80;
    p->home.vz = p->pos.vz = (z << 9) + 0x80;
    p->home.vy = p->pos.vy = (s16)getGroundHeight(&p->pos);
    p->rotY = 0;
    p->rotX = 0;
    p->rotZ = 0;
    p->sizeX = 0x8C000;
    p->sizeZ = 0x12C000;
    p->pulse = 0;
    p->state = -1;
    p->localVelX = 0;
    p->localVelY = 0;
    p->localVelZ = 0;
    gTargetTask = t;
    createStandingCitizen(&p->pos);
    if ((s16)randRange(2)) {
        gSpeechRight = randRange(2) + 24;
    } else {
        gSpeechLocked = randRange(2) + 26;
    }
}

typedef struct {
    s16 outer;
    s16 inner;
    s32 posX;
    s32 posY;
    s32 posZ;
    u8 pad10[4];
    s16 shade;
    s16 unk16;
    s16 speed;
} Unk80059F74;

void shockwaveTask();

void createShockwave(s16 a, s16 b, VECTOR *pos) {
    Unk8003BA6C_Task *t = createTask(shockwaveTask, 0x10, 0x1C);
    Unk80059F74 *d;

    if (t != NULL) {
        d = (Unk80059F74 *)t->data;
        d->inner = a;
        d->outer = a + 200;
        d->posX = pos->vx;
        d->posZ = pos->vz;
        d->posY = (s16)getGroundHeight(pos);
        d->shade = 0xFF;
        d->unk16 = 0;
        d->speed = b / 2;
    }
}

void func_8005A034() {
}

typedef struct {
    s16 in;
    s16 out;
    s32 x;
    s32 y;
    s32 z;
    u8 pad10[4];
    s16 col;
    u8 pad16[2];
    s16 speed;
} Unk8005A03C;

extern s32 gOtz;
extern s16 gSinTable[];

void shockwaveTask(void) {
    Unk8005A03C *p = (Unk8005A03C *)gCurTask->vals;
    POLY_FT4 *prim = gNextPrim;
    SVECTOR v[4];
    s16 i;
    s16 a;
    s16 h;
    s16 c;

    if ((u8 *)prim - gPrimStart > 0xD2FFU) {
        removeCurrentTask();
        return;
    }
    PushMatrix();
    gRelPos.vx = p->x - gCameraPos.vx;
    gRelPos.vy = p->y - gCameraPos.vy;
    gRelPos.vz = p->z - gCameraPos.vz;
    ApplyMatrix(&gViewMatrix, &gRelPos, &gTempVec);
    h = 50;
    i = 31;
    SetRotMatrix(&gViewMatrix);
    TransMatrix(&gViewMatrix, &gTempVec);
    SetTransMatrix(&gViewMatrix);
    c = p->col;
    a = (p->in << 1) & 0xFFF;
    do {
        v[0].vy = h;
        v[1].vy = h;
        v[2].vy = h;
        v[3].vy = h;
        v[2].vx = gSinTable[a] * p->out >> 12;
        v[3].vx = gSinTable[(a + 0x80) & 0xFFF] * p->out >> 12;
        v[0].vx = gSinTable[a] * p->in >> 12;
        v[1].vx = gSinTable[(a + 0x80) & 0xFFF] * p->in >> 12;
        v[2].vz = gSinTable[(a + 0x400) & 0xFFF] * p->out >> 12;
        v[3].vz = gSinTable[(a + 0x480) & 0xFFF] * p->out >> 12;
        v[0].vz = gSinTable[(a + 0x400) & 0xFFF] * p->in >> 12;
        v[1].vz = gSinTable[(a + 0x480) & 0xFFF] * p->in >> 12;
        gOtz = RotTransPers4(&v[0], &v[1], &v[2], &v[3], (s32 *)&prim->x2, (s32 *)&prim->x3, (s32 *)&prim->x0, (s32 *)&prim->x1, &gGteP, &gGteFlag);
        if (!(gGteFlag & ~0x1FFF)) {
            if (prim->y2 > 500) {
                prim->y2 = 500;
            }
            if (prim->y3 > 500) {
                prim->y3 = 500;
            }
            if (prim->x2 < -100) {
                prim->x2 = -100;
            }
            if (prim->x3 < -100) {
                prim->x3 = -100;
            }
            if (prim->x2 > 400) {
                prim->x2 = 400;
            }
            if (prim->x3 > 400) {
                prim->x3 = 400;
            }
            *(u32 *)&prim->u0 = *(u32 *)&gTexInfo[611].u0;
            *(u32 *)&prim->u1 = *(u32 *)&gTexInfo[611].u1c;
            *(u16 *)&prim->u2 = *(u16 *)&gTexInfo[611].u2;
            *(u16 *)&prim->u3 = *(u16 *)&gTexInfo[611].u3;
            prim->r0 = c;
            prim->g0 = c;
            prim->b0 = c;
            SetPolyFT4(prim);
            SetSemiTrans(prim, 1);
            if (gOtz > 0x82 && gOtz < 0x1770) {
                gOtz -= 0x80;
                AddPrim(gCurOt + (gOtz >> 3), prim++);
            }
        }
        a = (a + 0x80) & 0xFFF;
    } while (i--);
    PopMatrix();
    p->in += p->speed * gFrameStep;
    p->out += p->speed * gFrameStep;
    func_8005A034(p);
    gNextPrim = prim;
    p->col -= gFrameStep * 3;
    if (p->col <= 0) {
        removeCurrentTask();
    }
}

typedef struct {
    u8 pad0[0xC];
    s16 lookAhead;
    s16 unkE;
    VECTOR pos;
    s16 rotX;
    s16 rotY;
    u8 pad24[0x2C];
    VECTOR posFx;
    s16 speed;
    u8 pad62[0x42];
    s16 velX;
    s16 padA6;
    s16 velZ;
    s16 padAA;
    s16 tiltX;
    s16 tiltY;
    s16 tiltZ;
    u8 padB2[0x66];
    s16 spin;
    u8 pad11A[0x32];
    s16 airTime;
    u16 padHeld;
    s16 padPressed;
    s16 cell;
    u8 pad154[0x1C];
    s16 slide;
    u8 pad172[0x38];
    s16 cutscene;
} Unk8005A520;

void updateSiren();
void collideCarWalls();
void collideCarGround();
void updateSuspension();
void collideCarWallLines();

void carSlideTask(void) {
    Unk8005A520 *p = (Unk8005A520 *)gCurTask->vals;
    s16 save = p->tiltZ;
    s32 speed;

    p->lookAhead = (p->speed >> 5) * 16 + 0x200;
    p->tiltZ = save - p->spin;
    p->pos.vy += gSinTable[p->tiltZ & 0x7FF] * 35 >> 10;
    updateSiren(p);
    drawModelAt(gPlayerModel, &p->pos, &p->tiltX);
    drawCarShadow(p);
    p->tiltZ = save;
    speed = p->slide;
    p->cell = (gMapBlocks[((p->pos.vx >> 12) & 0x1F) + ((p->pos.vz >> 7) & 0x1FE0)].block->cells + (((p->pos.vx & 0xFFF) >> 8) + ((p->pos.vz & 0xFFF) >> 8) * 16))->flags;
    p->airTime = 0;
    if (speed > 0x1000) {
        speed = 0x1000;
    }
    p->posFx.vx += p->velX * speed * gFrameStep >> 13;
    p->posFx.vz += p->velZ * speed * gFrameStep >> 13;
    p->rotY += p->spin;
    if ((s16)(p->rotY - p->padHeld) << 20 > 0) {
        if (p->spin > -0x40) {
            p->spin -= 4;
        }
    } else {
        if (p->spin < 0x40) {
            p->spin += 4;
        }
    }
    p->rotY = stepAngleTowards(p->rotY, p->padHeld, 8);
    p->slide += gFrameStep * 45;
    if (p->cutscene == 0) {
        gCurTask->func = gCurTask->saved;
    } else {
        collideCarWalls(p);
        collideCarWallLines(p);
        collideCarGround(p);
        updateSuspension();
        p->airTime = 0;
        updateBodyRoll();
        saveCarCorners((void *)p);
    }
}

void drawMarkerOnLine(VECTOR *to, VECTOR *from, s16 t) {
    s16 sxy[2];
    SVECTOR rot;

    PushMatrix();
    gRelPos.vx = lerp12(from->vx, to->vx, t) - gCameraPos.vx;
    gRelPos.vy = lerp12(from->vy, to->vy, t) - gCameraPos.vy;
    gRelPos.vz = lerp12(from->vz, to->vz, t) - gCameraPos.vz;
    ApplyMatrix(&gViewMatrix, &gRelPos, &gTempVec);
    SetRotMatrix(&gViewMatrix);
    TransMatrix(&gViewMatrix, &gTempVec);
    SetTransMatrix(&gViewMatrix);
    gOtz = RotTransPers(&gZeroVec, (s32 *)sxy, &gGteP, &gGteFlag) >> 2;
    PopMatrix();
    if (gOtz >= 8 && !(gGteFlag & ~0x1FFF) && gOtz < 0x1771 && (u16)(sxy[0] + 0x50) <= 0x1E0) {
        rot.vx = rot.vy = 0;
        gTextOt = 1;
        rot.vz = gFrameCount * 12;
        drawFlatMeshGradient(gMarkerModel, sxy[0], sxy[1], &rot, 0x20000 / gOtz, gColorRed, gColorRed);
    }
}

typedef struct {
    u8 pad0[8];
    u16 barX;
} Unk8005A9C4;

extern s16 gChasePath;

void drawTrackIcon(s16 tex, s32 n) {
    SPRT *s = gNextPrim;
    Unk8005A9C4 *o;

    if (gTaskPtrs1[12] == NULL) {
        return;
    }
    o = (Unk8005A9C4 *)gTaskPtrs1[12]->vals;
    if (n == 0) {
        return;
    }
    if (gSaveData->usRelease != 0) {
        s->y0 = 0xC0;
    } else {
        s->y0 = 0xC8;
    }
    s->x0 = (n << 11) / gPathTotals[gChasePath] - o->barX;
    s->clut = gTexInfo[tex].clut;
    s->w = 0x20;
    s->h = 0x20;
    s->u0 = gTexInfo[tex].u0;
    s->v0 = gTexInfo[tex].v0;
    SetSprt(s);
    SetShadeTex(s, 1);
    AddPrim(gCurOt + 1, s);
    s++;
    SetDrawMode((DR_MODE *)s, 1, 1, gTexInfo[tex].tpage0, NULL);
    AddPrim(gCurOt + 1, s);
    gNextPrim = (DR_MODE *)s + 1;
}

void func_8005AB64(void) {
    u8 unused[24];
}

typedef struct {
    u8 pad0[4];
    s32 pathPos;
    s16 barX;
    u8 padA[0x10A];
    s16 exploded;
} Unk8005AB70;

extern s32 findPathPos(VECTOR *pos, s32 track);

void chaseTask(void) {
    Unk8005AB70 *d = (Unk8005AB70 *)gCurTask->vals;
    s32 me;
    s32 other;
    s32 diff;
    s32 track = gChasePath;
    u8 unused[16];

    if (gTaskPtrs1[3] == NULL) {
        return;
    }
    me = findPathPos((VECTOR *)((u8 *)gTaskPtrs1[3]->vals + 0x10), track);
    d->pathPos = me;
    if (gTaskPtrs1[21] != NULL) {
        other = findPathPos((VECTOR *)((u8 *)gTaskPtrs1[21]->vals + 0x10), gChasePath);
        diff = other - me;
        if (ABS(diff) > 0x2EE0) {
            if (me < other) {
                gNextDrawSteps = gDrawStepsNormal;
                if (d->exploded == 0) {
                    d->exploded = -1;
                    createPlainTask(bombFlashInitTask, 0x54);
                    gStageOver = -1;
                    loseLife();
                    return;
                }
            } else {
                other = me - 0x2EE0;
            }
        }
        me = (other + me) >> 1;
    }
    if (gLoadedLevel == 5) {
        d->barX = ((me << 11) + (gPathTotals[gChasePath] >> 1)) / gPathTotals[gChasePath] - 0x78;
        drawTrackIcon(0x1D5, d->pathPos);
        func_8005AB64();
    }
    if (gChaseState == 4) {
        gCurTask->func = chaseInitTask;
        removeTasksByFlags(2);
    }
}

void rivalCarInitTask(void);
void chaseTask(void);

void chaseInitTask(void) {
    s16 n = gStageInfo[gStage].unk2;

    gChasePath = n * 3;
    ((s16 *)gCurTask->vals)[0x114 / 2] = 0;
    gTaskPtrs1[21] = createTaskAfter(gTaskPtrs1[3], rivalCarInitTask, 0x218);
    gChaseState = 5;
    if (gLoadedLevel == 12) {
        gBombIndex = gChasePath / 3 + 1;
        resetBombTimer();
    }
    gCurTask->func = chaseTask;
}

typedef struct {
    s32 a;
    s32 b;
} Unk8005AE34_Key;

s32 evalPath(s32 t, VECTOR *out, s16 idx) {
    Unk8005AE34_Key *k;
    s32 *tm;
    s32 n;
    s16 f;

    k = (Unk8005AE34_Key *)gPaths[idx];
    tm = gPathTimes[idx];
    n = gPathLengths[idx] - 2;
    for (; n != -1; n--) {
        if (tm[n] < t) {
            f = ((t - tm[n]) << 12) / (tm[n + 1] - tm[n]);
            if (f > 0x1000) {
                f = 0x1000;
            }
            if (f < 0) {
                f = 0;
            }
            out->vx = lerp12(k[n].a, k[n + 1].a, f);
            out->vz = lerp12(k[n].b, k[n + 1].b, f);
            return -1;
        }
    }
    return 0;
}

// NON_MATCHING: operand order of one add
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh3/nonmatchings/game_53BB8", findPathPos);
#else
typedef struct {
    s32 x;
    s32 z;
} Unk8005AF8C_Point;

extern s16 gChasePath;
extern VECTOR gTempPos3;

s32 findPathPos(pos, track)
VECTOR *pos;
s16 track;
{
    s32 best = 0x8000;
    s16 found = -1;
    s32 i = gPathLengths[track];
    s32 *dist = gPathTimes[track];
    Unk8005AF8C_Point *path = (Unk8005AF8C_Point *)gPaths[track];
    s16 before = -1;
    s16 after = -1;
    s32 d;
    s32 near;
    s32 dx;
    s32 dz;

    while (--i != -1) {
        dx = absInt(path[i].x - pos->vx);
        dz = absInt(path[i].z - pos->vz);
        if (dz + dx < best) {
            best = dz + dx;
            found = i;
        }
    }
    if (found == -1) {
        return 0;
    }
    if (found != 0) {
        gTempVec2.vx = path[found].x;
        gTempVec2.vz = path[found].z;
        gTempPos3.vx = path[found - 1].x;
        gTempPos3.vz = path[found - 1].z;
        before = lineDistance(&gTempVec2, &gTempPos3, pos);
    }
    if (found < gPathLengths[gChasePath] - 1) {
        gTempVec2.vx = path[found].x;
        gTempVec2.vz = path[found].z;
        gTempPos3.vx = path[found + 1].x;
        gTempPos3.vz = path[found + 1].z;
        after = lineDistance(&gTempVec2, &gTempPos3, pos);
    }
    if (before == -1 && after == -1) {
        return 0;
    }
    if (after == -1) {
        found--;
    } else if (before != -1 && before < after) {
        found--;
    }
    gTempVec2.vx = path[found].x;
    gTempVec2.vz = path[found].z;
    gTempPos3.vx = path[found + 1].x;
    gTempPos3.vz = path[found + 1].z;
    d = projectOnSegment(&gTempVec2, &gTempPos3, pos);
    return (((dist[found + 1] - dist[found]) * (s16)d) >> 12) + dist[found];
}
#endif

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
    SVECTOR rot;
    u8 pad28[0x28];
    VECTOR posFx;
    s16 speed;
    u8 pad62[0xEC];
    s16 padHeld;
    u8 pad150[0xA];
    s16 path;
    u8 pad15C[0x14];
    s16 pathTimer;
    u8 pad172[0x66];
    s16 stateTimer;
    s16 boosting;
    u8 pad1DC[8];
    s16 crashed;
    u8 pad1E6[0x12];
    s32 pathPos;
} Unk8005B274;

typedef struct {
    s32 unk0;
    s32 pathPos;
} Unk8005B274_Track;

typedef struct {
    u8 pad0[0x36];
    s16 maxSpeed;
    u8 pad38[0x2C];
} Unk8005B274_Stats;

extern SVECTOR D_800B58F0;
void printDebugNumber(s32 value);

void driveRival(void) {
    Unk8005B274 *p = (Unk8005B274 *)gCurTask->vals;
    VECTOR pt;
    VECTOR unused;
    SVECTOR v = D_800B58F0;
    Unk8005B274_Stats *c = (Unk8005B274_Stats *)&gCarStats[gPlayerCar->type];
    Unk8005B274 *q;
    Unk8005B274_Track *track;
    s32 n;
    s32 gap;
    s32 limit;
    s16 d;
    s16 turn;
    s16 k;
    s16 r;
    s16 t;

    if (gTaskPtrs1[3] == NULL) {
        return;
    }
    q = (Unk8005B274 *)gTaskPtrs1[3]->vals;
    if (gTaskPtrs1[12] == NULL) {
        return;
    }
    d = 0;
    track = (Unk8005B274_Track *)gTaskPtrs1[12]->vals;
    p->pathTimer--;
    p->padHeld = 0;
    if (p->pathTimer < 0) {
        p->pathTimer = randRange(200) + 600;
        do {
            r = randRange(2);
            t = gChasePath + 1;
            k = r + t;
        } while (k == p->path);
        n = findPathPos(&p->pos, k);
        if (n != 0) {
            evalPath(n, &pt, k);
            if (distanceXZ32(&pt, &p->pos) < 0x800) {
                p->path = k;
            }
        }
    }
    n = findPathPos(&p->pos, p->path);
    if (n != 0) {
        evalPath(n + 0x5F4, &pt, p->path);
        d = (((u16)p->rot.vy - angleXZ32(&pt, &p->pos)) << 20) >> 20;
        turn = d >> 4;
        if (turn == 0) {
            if (d > 0) {
                turn = 1;
            } else {
                turn = -1;
            }
        }
        p->rot.vy -= turn;
        transformPoint32(&q->rot, &v, &q->pos, &gTempVec2);
        if (distanceXZ32(&pt, &gTempVec2) < 0x200) {
            p->pathTimer = -1;
        }
        transformPoint32(&p->rot, &v, &p->pos, &gTempVec2);
        if (distanceXZ32(&q->pos, &gTempVec2) < 0x200) {
            p->pathTimer = -1;
        }
    }
    n = findPathPos(&p->pos, gChasePath);
    gap = n - track->pathPos;
    limit = c->maxSpeed;
    if (limit < 0x500) {
        limit = 0x500;
    }
    if (absInt(d) > 0x40) {
        if (gap > 0 || absInt(d) > 400) {
            p->speed = stepTowards(p->speed, 0x400, 0x40);
        }
    } else if (p->crashed != 0) {
        p->stateTimer--;
        p->speed = stepTowards(p->speed, 0, 0x80);
        if (p->stateTimer < 0) {
            p->crashed = 0;
            p->boosting = 0;
            p->stateTimer = 10;
        }
    } else if (p->boosting != 0) {
        if (gap > 0x800) {
            p->stateTimer--;
            p->speed = stepTowards(p->speed, limit - 0x40, 0x10);
        } else if (gap > 0x400) {
            p->stateTimer--;
            p->speed = stepTowards(p->speed, limit + 0x80, 0x10);
        } else if (gap > 0) {
            p->speed = stepTowards(p->speed, limit + 0x200, 0x20);
        } else {
            p->speed = stepTowards(p->speed, limit + 0x400, 0x40);
        }
        if (p->stateTimer < 0) {
            p->stateTimer = randRange(40) + 90;
            p->boosting = 0;
        }
    } else {
        if (gap < -0x400) {
            p->stateTimer--;
            p->speed = stepTowards(p->speed, limit + 0x200, 0x10);
        } else if (gap < -0x200) {
            p->stateTimer--;
            p->speed = stepTowards(p->speed, limit, 0x80);
        } else {
            p->stateTimer--;
            p->speed = stepTowards(p->speed, limit - 0x100, 0x10);
        }
        printDebugNumber(p->stateTimer);
        if (p->stateTimer < 0) {
            p->stateTimer = randRange(20) + 30;
            p->boosting = -1;
        }
    }
    if (p->speed < 0x6E0 && p->crashed == 0) {
        p->speed = 0x780;
    }
    if (gap < -0x2000) {
        n = findPathPos(&gPlayerCar->pos, p->path) - 0x1000;
        if (n < 0) {
            n = 0;
        }
        evalPath(n, &p->pos, p->path);
        evalPath(n + 0x400, &pt, p->path);
        p->posFx.vx = p->pos.vx << 5;
        p->posFx.vy = p->pos.vy << 5;
        p->posFx.vz = p->pos.vz << 5;
        p->rot.vy = angleXZ32(&pt, &p->pos);
    }
    p->pathPos = stepTowards(p->pathPos, n, 0x80);
}

INCLUDE_SDATA("asm/dh3/nonmatchings/game_53BB8", D_800B58F0);

typedef struct {
    u8 pad0[4];
    s32 pathPos;
    u8 pad8[0x10C];
    s16 exploded;
} Unk8005B7B0_T;

typedef struct {
    u8 pad0[0xE];
    s16 state;
    VECTOR pos;
    s16 rotX;
    s16 rotY;
    u8 pad24[0x88];
    SVECTOR rot;
    u8 padB4[0x64];
    s16 spin;
    u8 pad11A[0xBE];
    s16 stateTimer;
    u8 pad1DA[0xA];
    s16 crashed;
    u8 pad1E6[0x12];
    s32 pathPos;
    s16 voice;
} Unk8005B7B0;

typedef struct {
    s16 unk0;
    s16 unk2;
} Unk80091E04;

extern Unk80091E04 D_80091E04;
extern Unk800B5F34 gDrawStepsChase[];
extern u8 gDebrisVel[];

void driveRival();
void collideCarGround();
void collideCarWalls();
void updateSuspension();

void rivalCarTask(void) {
    Unk8005B7B0 *p = (Unk8005B7B0 *)gCurTask->vals;
    Unk8005B7B0_T *t;
    s32 d;
    s16 i;
    VECTOR unused;

    setVoicePos(&p->pos, p->rotY, p->voice);
    drawTrackIcon(0x1D4, p->pathPos);
    if (gTaskPtrs1[12] == NULL) {
        return;
    }
    t = (Unk8005B7B0_T *)gTaskPtrs1[12]->vals;
    if (t->exploded != 0) {
        createShockwave(800, 100, &p->pos);
        createShockwave(800, 50, &p->pos);
        createDebris(&p->pos);
        createDebris(&p->pos);
        createBlastRing(&p->pos, 240, 50);
        createBlastRing(&p->pos, 200, 30);
        stopVoiceSafe(p->voice);
        p->voice = -1;
        gCurTask->func = removeSelfTask;
        return;
    }
    d = distanceXZ32(&gPlayerCar->pos, &p->pos) * 2;
    if (d < 6000) {
        if (d > 0x1000) {
            d = 0x1000;
        }
        D_80091E04.unk0 = lerp12(625, 128, d);
        D_80091E04.unk2 = lerp12(625, 128, d);
    }
    gNextDrawSteps = gDrawStepsChase;
    p->pos.vy = (s16)getGroundHeight(&p->pos);
    drawModelAt(gCarModels[10], &p->pos, (s16 *)&p->rot);
    if (collideWithCars(0, p)) {
        playCrashSound(&p->pos, p->state);
        addPendingScore(2000);
        if (findPathPos(&p->pos, gChasePath) - t->pathPos > 0) {
            if (p->crashed != 0) {
                p->stateTimer = stepTowards(p->stateTimer, 160, 40);
                p->spin = randRange(600) - 300;
            } else {
                p->stateTimer = 60;
                p->crashed = -1;
                p->spin = randRange(400) - 200;
            }
        }
        shatterModelPart(&p->pos, &p->rot, 30, gDebrisVel);
    }
    for (i = 0; i < gFrameStep; i++) {
        driveRival();
        driveCar(4);
        collideCarWallLines((void *)p);
        collideCarGround(p);
        collideCarWalls(p);
        updateSuspension();
        saveCarCorners((void *)p);
    }
}

typedef struct {
    u8 pad0[8];
    s16 type;
    u8 padA[4];
    s16 state;
    u8 pad10[0x10];
    s16 rotX;
    s16 rotY;
    s16 rotZ;
    u8 pad26[2];
    u8 size[0x10];
    s16 localVelX;
    s16 localVelY;
    s16 localVelZ;
    u8 pad3E[0x12];
    VECTOR posFx;
    u8 pad60[0xFA];
    s16 path;
    u8 pad15C[0x14];
    s16 pathTimer;
    u8 pad172[0x66];
    s16 stateTimer;
    s16 boosting;
    u8 pad1DC[8];
    s16 crashed;
    u8 pad1E6[0x12];
    s32 pathPos;
    s16 voice;
} Unk8005BA74;

s32 evalPath(s32 a, VECTOR *v, s16 b);
void rivalCarTask(void);

void rivalCarInitTask(void) {
    struct Task *t = gCurTask;
    Unk8005BA74 *p;
    VECTOR v;

    t->flags = 3;
    p = (Unk8005BA74 *)t->vals;
    p->path = gChasePath + 1;
    evalPath(0x14, &p->posFx, p->path);
    evalPath(0x200, &v, p->path);
    p->type = 2;
    p->rotX = 0;
    p->rotZ = 0;
    p->rotY = angleXZ32(&v, &p->posFx);
    p->type = 2;
    p->pathTimer = 100;
    p->localVelX = 0;
    p->localVelY = 0;
    p->localVelZ = 0;
    p->stateTimer = 100;
    p->boosting = -1;
    p->pathPos = 0;
    p->crashed = 0;
    p->posFx.vx <<= 5;
    p->posFx.vz <<= 5;
    setEngineSound(p->type);
    p->voice = playSound(&gSoundReq, (s32)idleVoice);
    getModelSize(0x1E, p->size);
    initCar(p->type, p);
    p->state = 3;
    gCurTask->func = rivalCarTask;
}

typedef struct {
    u8 pad0[0x214];
    s16 speed;
    u8 pad216[0x2A];
    s16 unk240;
    u8 pad242[0xA];
    s16 sway[5];
    s16 swaySpeed[5];
} Unk8005BBA8;

void swayTrain(s16 idx) {
    Unk8005BBA8 *p = (Unk8005BBA8 *)gCurTask->vals;

    p->sway[idx] += p->swaySpeed[idx];
    if (p->sway[idx] > 100) {
        p->sway[idx] = 100;
        p->swaySpeed[idx] = -randRange(6) - 4;
    } else if (p->sway[idx] < -100) {
        p->sway[idx] = -100;
        p->swaySpeed[idx] = randRange(6) - 4;
    }
    if (p->sway[idx] > 0) {
        p->swaySpeed[idx]--;
    } else {
        p->swaySpeed[idx]++;
    }
    if (p->unk240 != 3 || p->speed < 0x20) {
        p->sway[idx] = stepTowards(p->sway[idx], 0, 2);
    } else if ((s16)randRange(10) == 0) {
        p->swaySpeed[idx] = randRange(16) - 8;
    }
}

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
    SVECTOR rot;
    u8 pad28[0x30];
} Unk8005BCF8_Part;

typedef struct {
    Unk8005BCF8_Part part[3];
    u8 pad108[0x10C];
    s16 speed;
    u8 pad216[2];
    VECTOR pos;
    u8 pad228[8];
    s16 startSpeed;
    s16 track;
    s32 dist;
    u8 pad238[2];
    s16 halfLength;
    u8 pad23C[2];
    s16 carSpacing;
    u8 pad240[0xC];
    s16 sway[5];
    s16 swaySpeed[5];
    s16 sound[5];
    u8 pad26A[0x22];
    s16 speedStep;
    s16 unk28E;
    s32 mapObj;
    s16 model;
    s16 fixedY;
    s16 seen;
    s16 hideTimer;
    s16 count;
} Unk8005BCF8;

void trainTask(void) {
    Unk8005BCF8 *p = (Unk8005BCF8 *)gCurTask->vals;
    VECTOR a;
    VECTOR b;
    s16 hit[5];
    s32 nearest = 0x4000;
    s32 d;
    s16 i;

    p->unk28E = -1;
    if (gPathTotals[p->track] - 0x830 < p->dist) {
        p->speed = 0;
    } else if (gPathTotals[p->track] - 0x1000 < p->dist) {
        p->startSpeed = 0;
    }
    i = p->count;
    while (i--) {
        d = i * p->carSpacing + p->dist;
        evalPath(d, &p->pos, p->track);
        if (distanceXZ32(&p->pos, &gPlayerCar->pos) < nearest) {
            nearest = distanceXZ32(&p->pos, &gPlayerCar->pos);
        }
        evalPath(d + p->halfLength, &a, p->track);
        evalPath(d - p->halfLength, &b, p->track);
        if (p->fixedY != 0) {
            a.vy = b.vy = p->fixedY;
        } else {
            a.vy = (s16)getGroundHeight(&a);
            b.vy = (s16)getGroundHeight(&b);
        }
        p->part[i].pos.vx = (a.vx + b.vx) >> 1;
        p->part[i].pos.vz = (a.vz + b.vz) >> 1;
        p->part[i].pos.vy = (a.vy + b.vy) >> 1;
        lookAtAngles32(&a, &b, &p->part[i].rot);
        p->part[i].rot.vy = -p->part[i].rot.vy;
        p->part[i].rot.vx = -p->part[i].rot.vx;
        p->part[i].rot.vz = p->sway[i];
        if (i != 0) {
            hit[i] = drawModelAt((void *)gModels[p->model + 1], &p->part[i].pos, &p->part[i].rot.vx);
        } else {
            hit[0] = drawModelAt((void *)gModels[p->model], &p->part[0].pos, &p->part[0].rot.vx);
        }
        setVoicePos(&p->part[i].pos, p->part[i].rot.vy, p->sound[i]);
        if (p->fixedY == 0 && hit[i] != 0 && collideWithCars(gDrawOtz, &p->part[i]) != 0 && gPlayerCrashed != 0) {
            playCrashSound(&p->part[i].pos, 4);
        }
        swayTrain(i);
    }
    p->dist += p->speed * gFrameStep;
    p->speed = stepTowards(p->speed, p->startSpeed, p->speedStep);
    i = p->count;
    while (i--) {
        if (hit[i] != 0) {
            p->seen = -1;
            p->hideTimer = 60;
            return;
        }
        if (distanceXZ32(&p->part[i].pos, &gPlayerCar->pos) < 0x1000) {
            p->seen = -1;
            p->hideTimer = 60;
        }
    }
    p->hideTimer -= gFrameStep;
    if (p->hideTimer < 0) {
        i = p->count;
        while (i--) {
            if (p->sound[i] != -1) {
                stopVoiceSafe(p->sound[i]);
                p->sound[i] = -1;
            }
        }
        releaseMapObj(p->mapObj);
        gCurTask->func = removeSelfTask;
    }
}

typedef struct {
    u8 pad0[4];
    u8 model;
    s8 type;
    u8 pad6[2];
} Unk8005C1BC_Def;

typedef struct {
    u8 pad0[0x232];
    s16 path;
    u8 pad234[4];
    s16 unk238;
    u8 pad23A[0x4E];
    s32 unk288;
    u8 pad28C[2];
    s16 unk28E;
    Unk8005C1BC_Src *mapObj;
    s16 model;
    s16 fixedY;
    u8 pad298[4];
    s16 carCount;
} Unk8005C1BC_Obj;

void trainTask(void);
void initTrain(Unk8005C1BC_Obj *obj, s32 arg);

void createTrain(Unk8005C1BC_Src *src, s16 id, s16 a2, s16 a3) {
    Unk8005C1BC_Def *d;
    SVECTOR unused;
    struct Task *t;
    Unk8005C1BC_Obj *obj;
    s16 k;
    u8 c;

    d = &((Unk8005C1BC_Def *)gPathData)[id];
    k = d->type % 10 * 3;
    c = d->model;
    t = createTaskAfter(gTaskPtrs1[3], trainTask, 0x2A0);
    if (t != NULL) {
        obj = (Unk8005C1BC_Obj *)t->vals;
        t->flags |= 0x21;
        if (src != NULL) {
            src->hasSpawner = 0;
        }
        obj->mapObj = src;
        obj->fixedY = a2;
        obj->carCount = a3;
        obj->model = c;
        obj->unk28E = 0;
        obj->unk288 = 0;
        obj->unk238 = 0;
        obj->path = id;
        initTrain(obj, k * 2);
    }
}

typedef struct {
    u8 pad0[0xE];
    s16 state;
    u8 pad10[0x18];
    s32 size[4];
    s16 localVelX;
    s16 localVelY;
    s16 localVelZ;
    u8 pad3E[0x1A];
} Unk8005C2CC_Part;

typedef struct {
    Unk8005C2CC_Part parts[6];
    u8 pad210[4];
    s16 speed;
    s16 pad216;
    VECTOR pos;
    SVECTOR rot;
    s16 startSpeed;
    s16 path;
    s32 dist;
    s16 unk238;
    s16 halfLength;
    s16 unk23C;
    s16 carSpacing;
    s16 unk240;
    u8 pad242[0xA];
    s16 sway[5];
    s16 swaySpeed[5];
    s16 voices[16];
    u8 unk280[12];
    s16 speedStep;
    u8 pad28E[6];
    s16 model;
    s16 fixedY;
    s16 seen;
    s16 hideTimer;
    s16 carCount;
} Unk8005C2CC;

int abs(int);

void initTrain(Unk8005C1BC_Obj *obj, s32 arg) {
    Unk8005C2CC *o = (Unk8005C2CC *)obj;
    VECTOR v;
    s16 i;

    i = o->carCount;
    while (i--) {
        o->parts[i].state = 4;
        getModelSize(o->model, o->parts[i].size);
        o->parts[i].localVelX = 0;
        o->parts[i].localVelY = 0;
        o->parts[i].localVelZ = 0;
        setEngineSound(o->model);
        if (i == 0 || i == o->carCount - 1) {
            o->voices[i] = playSound(&gSoundReq, (s32)idleVoice);
        } else {
            o->voices[i] = -1;
        }
    }
    o->speed = arg;
    o->hideTimer = 0xB4;
    o->halfLength = 0x540;
    o->startSpeed = arg;
    o->speedStep = o->speed / 32;
    o->unk23C = 0;
    if (o->speedStep == 0) {
        o->speedStep = 1;
    }
    o->carSpacing = -(o->parts[0].size[2] >> 12) * 2;
    if (o->carCount == 6) {
        o->carSpacing -= 200;
    }
    if (gLoadedLevel == 12) {
        o->carSpacing -= 200;
    }
    o->dist = abs(o->carSpacing) * (o->carCount + 1);
    i = o->carCount;
    while (i--) {
        o->sway[i] = randRange(200) - 100;
        o->swaySpeed[i] = randRange(16) - 8;
        o->unk280[i] = randRange(4);
    }
    evalPath(o->dist, &o->pos, o->path);
    evalPath(o->halfLength + o->dist, &v, o->path);
    o->rot.vx = 0;
    o->rot.vy = angleXZ32(&v, &o->pos);
    o->rot.vz = 0;
    o->seen = 0;
    o->unk238 = randRange(200) + 400;
    o->unk240 = 3;
}

typedef struct {
    SVECTOR pos[32];
    SVECTOR vel[32];
    s16 life[32];
    u8 pad240[8];
    VECTOR origin;
} Unk8005C544;

void dustTask(void) {
    TILE *start = (TILE *)gNextPrim;
    Unk8005C544 *d = (Unk8005C544 *)gCurTask->vals;
    TILE *prim;
    SVECTOR push;
    s16 i;
    s16 weight;

    PushMatrix();
    i = 32;
    gRelPos.vx = d->origin.vx - gCameraPos.vx;
    gRelPos.vy = d->origin.vy - gCameraPos.vy;
    gRelPos.vz = d->origin.vz - gCameraPos.vz;
    prim = start;
    ApplyMatrix(&gViewMatrix, &gRelPos, &gTempVec);
    SetRotMatrix(&gViewMatrix);
    TransMatrix(&gViewMatrix, &gTempVec);
    SetTransMatrix(&gViewMatrix);
    gteMIMefunc(d->pos, d->vel, 32, 0x1000);
    while (i--) {
        if (d->life[i] != 0) {
            gOtz = RotTransPers(&d->pos[i], (s32 *)&start->x0, &gGteP, &gGteFlag);
            d->vel[i].vy -= 2;
            push.vx = gSinTable[(d->pos[i].vz * 8) & 0xFF8] >> 7;
            push.vy = gSinTable[(d->pos[i].vx * 16) & 0xFF0] >> 6;
            push.vz = gSinTable[(d->pos[i].vy * 8) & 0xFF8] >> 7;
            d->life[i] += 0x40;
            weight = 0x1000 - d->life[i];
            if (weight < 0) {
                weight = 0;
            }
            LoadAverageShort12(&d->pos[i], &push, 0x1000, weight, &d->pos[i]);
            if (d->pos[i].vy < 0) {
                d->pos[i].vy = 0;
                d->vel[i].vy = -d->vel[i].vy >> 1;
            }
            if (gOtz < 0x20 || (gGteFlag & ~0x1FFF)) {
                d->life[i] = 0;
            } else {
                prim->h = ((i >> 1) & 1) + 1;
                prim->w = (i & 1) + 1;
                SetTile(start);
                prim->r0 = i << 3;
                prim->g0 = i << 3;
                prim->b0 = i << 3;
                AddPrim(gCurOt + (gOtz >> 3), prim++);
                start++;
            }
        }
    }
    gNextPrim = (void *)start;
    PopMatrix();
}

typedef struct {
    u8 pad0[0x200];
    s16 lives[32];
    u8 pad240[8];
    u8 posY[4];
    s32 floorY;
} Unk8005C850;

void dustTask(void);

void dustInitTask(void) {
    Unk8005C850 *d = (Unk8005C850 *)gCurTask->vals;
    s16 i;

    d->floorY = (s16)getGroundHeight(d->posY);
    i = 0x1F;
    do {
        d->lives[i] = 0;
    } while (i--);
    gCurTask->func = dustTask;
}

typedef struct {
    u8 pad0[0xC];
    s16 pulse;
    u8 padE[2];
    VECTOR pos;
    SVECTOR rot;
    u8 pad28[0x4A];
    s16 pushTime;
    u8 pad74[0x14];
    s16 time;
    u8 pad8A[0xE];
    s32 mapObj;
    s16 nextPending;
} Unk8005C8C4;

typedef struct {
    u8 pad0[0x114];
    s16 exploded;
} Unk8005C8C4_Q;

void stageEndTask(void);

void trackBombTask(void) {
    Unk8005C8C4 *p = (Unk8005C8C4 *)gCurTask->vals;
    Unk8005C8C4_Q *q;

    if (gTaskPtrs1[12] == NULL) {
        return;
    }
    q = (Unk8005C8C4_Q *)gTaskPtrs1[12]->vals;
    if ((s16)drawModelAt((void *)gModels[0], &p->pos, (s16 *)&p->rot)) {
        if (gStageOver == 0 && gDrawView != 7) {
            drawBombMarker();
        }
    } else {
        p->pulse = 0;
    }
    collideWithCars(gDrawOtz, p);
    if (gStageOver != 0) {
        return;
    }
    if (p->pushTime == 0) {
        return;
    }
    playCrashSound(&p->pos, 0);
    if (gPlayerCrashed != 0) {
        playHitSpeech();
        playBombSpeech();
        gNextDrawSteps = gDrawStepsNormal;
        q->exploded = -1;
        createBlastRing(&p->pos, 0xF0, 0x32);
        createSmokeRing(&p->pos, 0xF0, 0x46);
        shatterModel(&p->pos, &p->rot, 0, gDebrisVel);
        p->time = 0;
        p->nextPending = -1;
        gCitizenTotal = 100;
        gCitizensHit = 0;
        if (gTaskPtrs1[0] != NULL) {
            gTaskPtrs1[0]->func = bombCameraTask;
        }
        gStageOver = -1;
        gCurTask->func = stageEndTask;
    } else {
        gNextDrawSteps = gDrawStepsNormal;
        releaseMapObj(p->mapObj);
        q->exploded = -1;
        createPlainTask(bombFlashInitTask, 0x54);
        gStageOver = -1;
        loseLife();
        gCurTask->func = removeSelfTask;
    }
}

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
    s16 rot[4];
    u8 pad28[0x4A];
    s16 pushTime;
    u8 pad74[0x14];
    s16 time;
    u8 pad8A[0x12];
    s16 nextPending;
} Unk8005CADC;

void createSmokeRing();

void finalBombTask(void) {
    Unk8005CADC *p = (Unk8005CADC *)gCurTask->vals;

    if (drawModelAt((void *)gModels[0], &p->pos, p->rot) && gDrawView != 7) {
        drawBombMarker();
    }
    collideWithCars(gDrawOtz, p);
    if (gStageOver == 0 && p->pushTime != 0) {
        playCrashSound(&p->pos, 0);
        if (gPlayerCrashed != 0) {
            playHitSpeech();
            playBombSpeech();
            createBlastRing(&p->pos, 0xF0, 0x32);
            createSmokeRing(&p->pos, 0xF0, 0x46);
            shatterModel(&p->pos, p->rot, 0, gDebrisVel);
            p->time = 0;
            p->nextPending = -1;
            gCitizenTotal = 100;
            gCitizensHit = 0;
            if (gTaskPtrs1[0] != NULL) {
                gTaskPtrs1[0]->func = bombCameraTask;
            }
            gStageOver = -1;
            gCurTask->func = stageEndTask;
        }
    }
}

typedef struct {
    u8 pad0[0xC];
    s16 pulse;
    s16 state;
    VECTOR pos;
    s16 rotX;
    s16 rotY;
    s16 rotZ;
    u8 pad26[2];
    s32 sizeX;
    s32 sizeY;
    s32 sizeZ;
    u8 pad34[0x3E];
    s16 pushTime;
    u8 pad74[0x24];
    u8 *mapObj;
} Unk8005CC44_Obj;

void createTrackBomb(s16 x, s16 z, u8 *src, s16 d) {
    struct Task *t;
    Unk8005CC44_Obj *o;

    if (gStageOver != 0) {
        return;
    }
    t = createTaskAfter(gTaskPtrs1[3], trackBombTask, 0xC4);
    if (t == NULL) {
        return;
    }
    gTaskPtrs1[23] = t;
    o = (Unk8005CC44_Obj *)t->vals;
    o->mapObj = src;
    src[4] = 0;
    t->flags = 0x21;
    o->pushTime = 0;
    o->pos.vx = x << 9;
    o->pos.vz = z << 9;
    o->pos.vy = (s16)getGroundHeight(&o->pos);
    o->rotX = 0;
    o->rotY = 0;
    o->rotZ = 0;
    o->state = 1;
    o->pulse = 0;
    getModelSize(0, &o->sizeX);
    o->sizeX = 0x12C000;
    o->sizeZ = 0x12C000;
    if ((s16)randRange(2) != 0) {
        gSpeechRight = randRange(2) + 0x18;
    } else {
        gSpeechLocked = randRange(2) + 0x1A;
    }
}

INCLUDE_DATA("asm/dh3/nonmatchings/game_53BB8", gDirAngles);

INCLUDE_DATA("asm/dh3/nonmatchings/game_53BB8", D_80093894);

INCLUDE_DATA("asm/dh3/nonmatchings/game_53BB8", gSpawnOffsetsX);

INCLUDE_DATA("asm/dh3/nonmatchings/game_53BB8", gSpawnOffsetsZ);

INCLUDE_DATA("asm/dh3/nonmatchings/game_53BB8", gFlareSpread);

INCLUDE_DATA("asm/dh3/nonmatchings/game_53BB8", D_80093918);
