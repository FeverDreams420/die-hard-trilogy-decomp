#include "common.h"
#include "psyq/libgte.h"
#include "task.h"
#include "dh3/game_29F84.h"
#include "dh3/game_3B178.h"
#include "dh3/game_types.h"
#include "dh3/game.h"
#include "dh3/effect/sprite.h"
#include "dh3/engine/sound.h"
#include "dh3/engine/system.h"
#include "dh3/game_4C828.h"
#include "dh3/game_53BB8.h"
#include "dh3/game_5D3DC.h"
#include "dh3/game_6B424.h"
#include "dh3/game_6DE04.h"
#include "dh3/gfx/anim.h"
#include "dh3/gfx/flat_poly.h"
#include "dh3/gfx/transform.h"
#include "dh3/level/level_setup.h"
#include "dh3/ui/results.h"
#include "dh3/ui/text.h"

void updateMapView(void);
s16 randRange(s32);
extern char *getText(char *);
extern s16 drawText(s32 x, s32 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);
void *getPackEntry(void *data, s16 i);
s16 drawCharacter(VECTOR *v, SVECTOR *rot, int a, int b, void *obj);
void releaseMapObj(s32 arg);
extern void setSpawnerObj(s16 i, s32 v);

typedef struct {
    u8 pad0[0x1C];
    SVECTOR rot;
    SVECTOR v;
    u8 pad2C[0x46];
    s16 camHeight;
    u8 pad74[0x14];
    VECTOR base;
} Unk8004C828;

void swapCameraTask(void) {
    VECTOR unused;
    Unk8004C828 *p = (Unk8004C828 *)gCurTask->vals;

    transformPoint32(&p->rot, &p->v, &p->base, &gCameraPos);
    p->rot.vy += gFrameStep * 3;
    gCameraPos.vy = (s16)getGroundHeight(&gCameraPos) + p->camHeight;
    lookAtAngles32(&p->base, &gCameraPos, &gCameraRot);
    updateViewMatrix();
    updateMapView();
}

typedef struct {
    u8 pad0[0x1C];
    SVECTOR rot;
    SVECTOR v;
    struct Task *parent;
    u8 pad30[0x3A];
    s16 unk6A;
    u8 pad6C[2];
    s16 unk6E;
    s16 unk70;
    s16 camHeight;
    u8 pad74[0x14];
    VECTOR base;
} Unk8004C8DC;

void startSwapCamera(VECTOR *pos) {
    Unk8004C8DC *p = (Unk8004C8DC *)gTaskPtrs1[0]->vals;

    gTaskPtrs1[0]->saved = gTaskPtrs1[0]->func;
    gTaskPtrs1[0]->func = swapCameraTask;
    p->unk6A = 0x20;
    p->rot.vx = 0;
    p->rot.vz = 0;
    randRange(0x1000);
    p->rot.vy = 0x400;
    p->base.vx = pos->vx;
    p->base.vy = pos->vy;
    p->base.vz = pos->vz;
    p->unk70 = 0;
    p->camHeight = 800;
    p->v.vx = 0;
    p->v.vy = 0;
    p->v.vz = -0x800;
    p->parent = gCurTask;
    p->unk6E = 60;
}

s16 updateWalkers(void) {
    Unk80024150 *p = (Unk80024150 *)gCurTask->vals;
    VECTOR v;
    SVECTOR rot;
    SVECTOR ofs;
    s16 i;
    s16 n;

    if (p->time-- < 0) {
        return -1;
    }
    i = 1;
    do {
        advanceAnim(p->anim[i]);
    } while (i--);
    p->progress = stepTowards(p->progress, 0x1000, 0x80);
    n = gFrameStep;
    while (n--) {
        i = 1;
        do {
            lerpVec32(&p->v198[i], &p->vC0[i], p->progress, &v);
            ofs.vy = 0;
            ofs.vz = 0;
            rot.vx = 0;
            rot.vz = 0;
            ofs.vx = (gSinTable[p->progress / 2] * 5) >> 7;
            if (i == 0) {
                ofs.vx = -ofs.vx;
                rot.vy = p->yaws[i].vy + lerp12(-0x100, 0x384, p->progress);
            } else {
                rot.vy = p->yaws[i].vy - lerp12(-0x100, 0x384, p->progress);
            }
            transformPoint32(&p->yaws[i], &ofs, &v, &v);
            v.vy = (s16)getGroundHeight(&v);
            drawCharacter(&v, &rot, 0x1000, 0, p->anim[i]);
        } while (i--);
    }
    return -(p->progress == 0x1000);
}

extern u8 gTextNewCar[];

void drawSwapText(VECTOR *pos) {
    u8 col[4];
    s16 sxy[2];
    s16 s;
    s16 h;

    gRelPos.vx = pos->vx - gCameraPos.vx;
    gRelPos.vy = pos->vy - gCameraPos.vy + 0x200;
    gRelPos.vz = pos->vz - gCameraPos.vz;
    ApplyMatrix(&gViewMatrix, &gRelPos, &gTempVec);
    SetRotMatrix(&gViewMatrix);
    TransMatrix(&gViewMatrix, &gTempVec);
    SetTransMatrix(&gViewMatrix);
    gOtz = RotTransPers(&gZeroVec, (s32 *)sxy, &gGteP, &gGteFlag);
    if (gOtz > 8 && gOtz < 0x1770 && !(gGteFlag & ~0x1FFF)) {
        s = abs(gSinTable[(gFrameCount * 32) & 0xFFF]);
        col[0] = lerp12(0xFF, 0, s);
        col[1] = lerp12(0xFF, 0, s);
        col[2] = lerp12(0xFF, 0xFF, s);
        s = 0x100000 / gOtz;
        h = (s * abs(gSinTable[(gFrameCount * 32 + 0x400) & 0xFFF])) >> 12;
        gTextOt = gOtz >> 3;
        drawText(sxy[0], sxy[1], getText(gTextNewCar), h, s / 2, gColorWhite, col);
    }
}

void swapCars(void) {
    struct Task *t = gCurTask;
    Unk800B659C *pl = gPlayerCar;
    Unk800B659C *v = (Unk800B659C *)t->vals;
    s16 tmp;

    gTempVec2.vx = pl->pos.vx;
    gTempVec2.vy = pl->pos.vy;
    gTempVec2.vz = pl->pos.vz;
    pl->pos.vx = v->pos.vx;
    pl->pos.vy = v->pos.vy;
    pl->pos.vz = v->pos.vz;
    v->pos.vx = gTempVec2.vx;
    v->pos.vy = gTempVec2.vy;
    v->pos.vz = gTempVec2.vz;
    pl->posFx.vx = pl->pos.vx << 5;
    pl->posFx.vy = pl->pos.vy << 5;
    pl->posFx.vz = pl->pos.vz << 5;
    tmp = v->type;
    v->type = pl->type;
    pl->type = tmp;
    gCurTask = gTaskPtrs1[3];
    getModelSize(pl->type + 0x14, pl->sizeX);
    initCar(gPlayerCar->type, gPlayerCar);
    copyModel(gCarModels[gPlayerCar->type], (void *)gPlayerModel);
    gCurTask = t;
}

typedef struct {
    u8 pad0[8];
    s16 type;
    u8 padA[4];
    s16 state;
    VECTOR pos;
    s16 rotX;
    s16 rotY;
    s16 rotZ;
    u8 pad26[2];
    u8 size[0xFC];
    s32 mapObj;
    s16 spawner;
    u8 pad12A[0x62];
    s16 unk18C;
} Unk8004CF74;

void createSwappedCar();

void swappedCarTask(void) {
    u8 unused[16];
    Unk8004CF74 *p = (Unk8004CF74 *)gCurTask->vals;

    distanceXZ32(&gPlayerCar->pos, &p->pos);
    p->state = 4;
    gModelLight1 = 0;
    gModelLight2 = 0;
    if (drawModelAt(gCarModels[p->type], &p->pos, &p->rotX)) {
        drawCarShadow(p);
        collideWithCars(gDrawOtz, p);
    } else {
        gSpawners[p->spawner].arg = p->type + 0x14;
        gSpawners[p->spawner].func = createSwappedCar;
        releaseMapObj(p->mapObj);
        gCurTask->func = removeSelfTask;
    }
}

typedef struct {
    s32 unk0;
    u8 pad4[0xC];
} Unk801FA450;

typedef struct {
    u8 pad0[8];
    s16 type;
    u8 padA[6];
    VECTOR pos;
    s16 rotX;
    s16 rotY;
    u8 pad24[0x5C];
    VECTOR from;
    VECTOR to;
    u8 padA0[0xF4];
    s16 progress;
} Unk8004D07C;

extern Unk801FA450 D_801FA450[];

void swappedCarTask(void);

void swapOutTask(void) {
    Unk8004D07C *p = (Unk8004D07C *)gCurTask->vals;
    VECTOR unused;
    VECTOR v = { 0, 0, 0x800 };
    u8 id;

    distanceXZ32(&gPlayerCar->pos, &p->pos);
    id = gMapBlocks[((gPlayerCar->pos.vx >> 12) & 0x3F) + ((gPlayerCar->pos.vz >> 6) & 0x1FC0)].area;
    gModelLight1 = 0;
    gModelLight2 = 0;
    if (drawModelAt(gCarModels[p->type], &p->pos, &p->rotX)) {
        drawCarShadow(p);
    }
    lerpVec32(&p->to, &p->from, p->progress, &gPlayerCar->pos);
    gPlayerCar->rotY = stepAngleTowards((s16)gPlayerCar->rotY, p->rotY, gFrameStep << 6);
    p->progress = stepTowards(p->progress, 0x1000, (s16)lerp12(0, 60, p->progress) * gFrameStep);
    if (p->progress == 0x1000) {
        if (id != 0xFF) {
            D_801FA450[id].unk0 = 0;
        }
        gTaskPtrs1[3]->func = gTaskPtrs1[3]->saved;
        gPlayerCar->posFx.vx = gPlayerCar->pos.vx << 5;
        gPlayerCar->posFx.vy = gPlayerCar->pos.vy << 5;
        gPlayerCar->posFx.vz = gPlayerCar->pos.vz << 5;
        gTaskPtrs1[0]->func = gTaskPtrs1[0]->saved;
        resumeBombTimer();
        gPlayerCar->cutscene = 0;
        transformPoint32((SVECTOR *)&gPlayerCar->rotY, (SVECTOR *)&gZeroVec32, &v, (VECTOR *)&gPlayerCar->velX);
        gPlayerCar->speed = 0x800;
        gCurTask->func = swappedCarTask;
    }
}

typedef struct {
    u8 pad0[8];
    s16 type;
    u8 padA[4];
    s16 state;
    VECTOR pos;
    s16 rotX;
    s16 rotY;
    s16 rotZ;
    u8 pad26[2];
    u8 size[0x58];
    VECTOR from;
    VECTOR to;
    u8 padA0[0x80];
    s16 unk120;
    u8 pad122[2];
    s32 mapObj;
    s16 spawner;
    u8 pad12A[0x62];
    s16 unk18C;
    u8 pad18E[4];
    s16 unk192;
    s16 progress;
} Unk8004D9A4;

void swapCars(void);
void swapOutTask(void);

void swapInTask(void) {
    Unk8004D9A4 *p = (Unk8004D9A4 *)gCurTask->vals;
    u8 unused[16];

    distanceXZ32(&gPlayerCar->pos, &p->pos);
    gModelLight1 = 0;
    gModelLight2 = 0;
    if (drawModelAt(gCarModels[p->type], &p->pos, &p->rotX)) {
        drawCarShadow(p);
    }
    lerpVec32(&p->to, &p->from, p->progress, &gPlayerCar->pos);
    gPlayerCar->rotY = stepAngleTowards((s16)gPlayerCar->rotY, p->rotY, gFrameStep << 6);
    p->progress = stepTowards(p->progress, 0x400, (s16)lerp12(0x50, 8, p->progress << 2) * gFrameStep);
    if (p->progress == 0x400) {
        createFlames(gPlayerCar->pos.vx >> 9, gPlayerCar->pos.vz >> 9, 0, 0);
        createBlastRing(&gPlayerCar->pos, 0xF0, 0x32);
        playBigCrash(&gPlayerCar->pos);
        swapCars();
        createSkidMarks(gTaskPtrs1[3], 0x20);
        createFlameTrail(gTaskPtrs1[3], 0x20);
        startEngineSounds();
        gTurbos = 3;
        p->progress = 0x800;
        gCurTask->func = swapOutTask;
    }
}

void startCarSwap(VECTOR *pos) {
    createSkidMarks(gTaskPtrs1[3], 0x10);
    createFlameTrail(gTaskPtrs1[3], 0x20);
    playScrapeSound(&gPlayerCar->pos, 0);
    gEngineOn = 0;
    pauseBombTimer();
    startSwapCamera(pos);
    gPlayerCar->cutscene = -1;
    gTaskPtrs1[3]->saved = gTaskPtrs1[3]->func;
    gTaskPtrs1[3]->func = carHoldTask;
}

void drawSwapText(VECTOR *pos);
void swapInTask(void);

void swapCarTask(void) {
    Unk8004D9A4 *p = (Unk8004D9A4 *)gCurTask->vals;
    s32 d = distanceXZ32(&gPlayerCar->pos, &p->pos);
    VECTOR tmp;

    gModelLight1 = 0;
    gModelLight2 = 0;
    if (drawModelAt(gCarModels[p->type], &p->pos, &p->rotX)) {
        drawCarShadow(p);
        drawSwapText(&p->pos);
    } else if ((s16)d > 0x1000) {
        releaseMapObj(p->mapObj);
        gCurTask->func = removeSelfTask;
        return;
    }
    if (distanceXZ32(&gPlayerCar->pos, &p->from) < 0x200) {
        tmp.vx = p->from.vx;
        tmp.vy = p->from.vy;
        tmp.vz = p->from.vz;
        p->from.vx = p->to.vx;
        p->from.vy = p->to.vy;
        p->from.vz = p->to.vz;
        p->to.vx = tmp.vx;
        p->to.vy = tmp.vy;
        p->to.vz = tmp.vz;
        p->rotY += 0x800;
        startCarSwap(&p->pos);
        p->progress = 0;
    } else {
        if (distanceXZ32(&gPlayerCar->pos, &p->to) >= 0x200) {
            return;
        }
        startCarSwap(&p->pos);
        p->progress = 0;
    }
    addPendingScore(0x124F8);
    gCurTask->func = swapInTask;
}

void swapCarAnySideTask(void) {
    Unk8004D9A4 *p = (Unk8004D9A4 *)gCurTask->vals;
    s32 d = distanceXZ32(&gPlayerCar->pos, &p->pos);
    s16 ang = -angleXZ32(&gPlayerCar->pos, &p->pos);
    VECTOR tmp;

    p->from.vx = ((gSinTable[ang & 0xFFF] * 0x800) >> 12) + p->pos.vx;
    p->from.vz = ((gSinTable[(ang + 0x400) & 0xFFF] * 0x800) >> 12) + p->pos.vz;
    p->from.vy = (s16)getGroundHeight(&p->from);
    p->to.vx = p->pos.vx - ((gSinTable[ang & 0xFFF] * 0x800) >> 12);
    p->to.vz = p->pos.vz - ((gSinTable[(ang + 0x400) & 0xFFF] * 0x800) >> 12);
    p->to.vy = (s16)getGroundHeight(&p->to);
    drawSwapText(&p->pos);
    gModelLight1 = 0;
    gModelLight2 = 0;
    if (drawModelAt(gCarModels[p->type], &p->pos, &p->rotX)) {
        drawCarShadow(p);
    } else if ((s16)d > 0x1000) {
        releaseMapObj(p->mapObj);
        gCurTask->func = removeSelfTask;
        return;
    }
    if (distanceXZ32(&gPlayerCar->pos, &p->from) < 0x200) {
        tmp.vx = p->from.vx;
        tmp.vy = p->from.vy;
        tmp.vz = p->from.vz;
        p->from.vx = p->to.vx;
        p->from.vy = p->to.vy;
        p->from.vz = p->to.vz;
        p->to.vx = tmp.vx;
        p->to.vy = tmp.vy;
        p->to.vz = tmp.vz;
        p->rotY = -ang + 0x800;
        startCarSwap(&p->pos);
        p->progress = 0;
    } else {
        if (distanceXZ32(&gPlayerCar->pos, &p->to) >= 0x200) {
            return;
        }
        startCarSwap(&p->pos);
        p->rotY = -ang + 0x800;
        p->progress = 0;
    }
    addPendingScore(0x124F8);
    gCurTask->func = swapInTask;
}

void swapCarAnySideTask(void);
void swapCarTask(void);

void createSwapCar(x, z, obj, h, k)
s16 x;
s16 z;
u8 *obj;
s16 h;
s16 k;
{
    struct Task *t;
    Unk8004D9A4 *p;
    void (*fn)(void);

    if (gLoadedLevel == 3 || gLoadedLevel == 9 || gLoadedLevel == 4 || gLoadedLevel == 10) {
        fn = swapCarAnySideTask;
    } else {
        fn = swapCarTask;
    }
    t = createPlainTask(fn, 0x1C0);
    if (t != NULL) {
        t->flags |= 0x21;
        p = (Unk8004D9A4 *)t->vals;
        p->unk18C = 0;
        p->pos.vx = (x << 9) + 0x80;
        p->pos.vz = (z << 9) + 0x100;
        p->pos.vx = ((p->pos.vx >> 12) << 12) + 0x800;
        p->pos.vz = ((p->pos.vz >> 12) << 12) + 0xA80;
        p->pos.vy = (s16)getGroundHeight(&p->pos);
        p->type = h - 20;
        p->unk192 = h;
        p->rotX = 0;
        p->rotY = 0x400;
        p->rotZ = 0;
        p->mapObj = (s32)obj;
        p->spawner = k;
        p->state = -1;
        p->unk120 = 0;
        p->spawner = k;
        p->from.vx = p->pos.vx;
        p->from.vy = p->pos.vy;
        p->from.vz = p->pos.vz;
        p->to.vx = p->pos.vx;
        p->to.vy = p->pos.vy;
        p->to.vz = p->pos.vz;
        p->from.vx = p->pos.vx - 0x800;
        p->to.vx = p->pos.vx + 0x800;
        getModelSize(p->type + 20, p->size);
        obj[4] = 0;
    }
}

void createSwappedCar(x, z, obj, d, e)
s16 x;
s16 z;
u8 *obj;
s16 d;
s16 e;
{
    struct Task *t;
    Unk8004CF74 *p;

    t = createPlainTask(swappedCarTask, 0x1C0);
    if (t != NULL) {
        t->flags |= 0x21;
        p = (Unk8004CF74 *)t->vals;
        p->unk18C = 0;
        p->pos.vx = (x << 9) + 0x80;
        p->pos.vz = (z << 9) + 0x100;
        p->pos.vx = ((p->pos.vx >> 12) << 12) + 0x800;
        p->pos.vz = ((p->pos.vz >> 12) << 12) + 0xA80;
        p->pos.vy = (s16)getGroundHeight(&p->pos);
        p->type = d - 20;
        p->rotX = 0;
        p->rotY = 0x400;
        p->rotZ = 0;
        p->mapObj = (s32)obj;
        p->spawner = e;
        getModelSize(p->type + 20, p->size);
        obj[4] = 0;
        createFlames(x, z, 0, 0);
    }
}

void setSpawnerObj(s16 i, s32 v) {
    if (i != -1 && i >= -1 && i <= 0x1000) {
        gSpawners[i].obj = v;
    }
}

extern u8 *gMapObjs;

void releaseMapObj(s32 arg) {
    u8 *p = (u8 *)arg;

    if (p != NULL && ((u32)p & 3) == 0 && p >= gMapObjs && p <= gMapObjs + 0x38E00) {
        p[4] = 0xFF;
    }
}

extern u16 gSpawnerCellStart[];

void runSpawners(s16 x, s16 z, void *arg) {
    void (*fn)();
    s16 i;
    s16 cell;

    i = gSpawnerCellStart[((z & 7) << 3) + (x & 7)];
    cell = ((x >> 3) & 0x3F) + ((z & 0x3F8) << 3);
    if (gStageOver != 0) {
        return;
    }
    while ((fn = gSpawners[i].func) != NULL) {
        if (gSpawners[i].obj == cell) {
            PushMatrix();
            fn(x, z, arg, gSpawners[i].arg, i);
            PopMatrix();
        }
        i++;
    }
}

extern s32 *gSpawnerData;

void loadSpawnersTask(void) {
    gLoadPtr = (s32 *)align4((s32)gLoadPtr);
    gCopySrc = getPackEntry(gLevelPack, 1);
    gCopyPos = 0;
    gCopyDest = gLoadPtr;
    gCopySize = getPackEntrySize(gLevelPack, 1);
    gSpawnerData = gLoadPtr;
    gLoadPtr = (s32 *)((u8 *)gLoadPtr + gCopySize);
    gCurTask->saved = gCurTask->func;
    gCurTask->func = copyDataTask;
}

extern s16 gSpawnerCount;

void createMapTraffic();

void addSpawner(type, id, sub, x, z)
s16 type;
s16 id;
s16 sub;
s32 x;
s32 z;
{
    SVECTOR unused;

    switch (type) {
    case 0:
        gSpawners[gSpawnerCount].arg = sub + (id << 8);
        gSpawners[gSpawnerCount].func = createProp;
        gSpawnerCount++;
        break;
    case 1:
        gSpawners[gSpawnerCount].arg = sub + (id << 8);
        gSpawners[gSpawnerCount].func = createTrafficCar;
        gSpawnerCount++;
        break;
    case 2:
        gSpawners[gSpawnerCount].arg = sub + (id << 8);
        gSpawners[gSpawnerCount].func = createPosedCitizen;
        gSpawnerCount++;
        break;
    case 3:
        createPlainTask(func_8006B454, 4);
        break;
    case 6:
        if (sub >= 10) {
            createPlainTask(func_8006B464, 4);
            break;
        }
        gSpawners[gSpawnerCount].arg = sub;
        gSpawners[gSpawnerCount].func = createBomb;
        gSpawnerCount++;
        sub++;
        gBombPoints[sub].vx = (x & ~0x1FF) + 0x80;
        gBombPoints[sub].vz = (z & ~0x1FF) + 0x80;
        gBombPoints[sub].vy = 0;
        if (gBombCount < sub) {
            gBombCount = sub;
        }
        break;
    case 7:
        if (sub < 20 || sub > 30) {
            createPlainTask(func_8006B46C, 4);
            break;
        }
        gSpawners[gSpawnerCount].arg = sub;
        gSpawners[gSpawnerCount].func = createSwapCar;
        gSpawnerCount++;
        gSwapPoints[gSwapPointCount].vx = x;
        gSwapPoints[gSwapPointCount++].vz = z;
        break;
    case 4:
    case 8:
        gSpawners[gSpawnerCount].arg = sub + (id << 8);
        gSpawners[gSpawnerCount].func = createMapTraffic;
        gSpawnerCount++;
        break;
    }
}

void clearBombPoints(void) {
    s16 i = 0xB;

    do {
        D_801984F4[i].unk0 = 0;
    } while (i--);
}

typedef struct {
    s32 x0;
    s32 z0;
    s32 x1;
    s32 z1;
} Unk8002AD34;

typedef struct {
    s32 x;
    s32 z;
} Unk8004E1E4_Point;

typedef struct {
    u8 pad0[0x8C];
    s32 count;
    Unk8004E1E4_Point list[1];
} Unk8004E1E4;

typedef struct {
    u8 pad0[4];
    u8 hasSpawner;
    u8 pad5[7];
} Unk8004E1E4_Cell;

extern Unk8002AD34 gMapZones1[];
extern Unk8002AD34 gMapZones2[];
extern s16 D_800B6414;
extern s16 gStageClearPlayed;
extern s16 gMapZone1Count;
extern s16 gMapZone2Count;
extern s16 gPlayerCarType;
extern u16 gSpawnerCellStart[];
extern VECTOR gSubwayStarts[];
extern VECTOR gStartPos;
extern VECTOR gExitPos[];
void createTimePickupAt();
void createPickup();
void createDirectionSpeech();
void createHeli();
void spawnEnemyCar();
void createSteamVent();
void createBin();
void createHoverObj();
void createPigeons();
void createPost();
void createPapers();
void createIdleCitizen();
void createExitSign();

void initSpawners(void) {
    s32 *data = gSpawnerData;
    s32 *start;
    Unk8004E1E4 *obj = NULL;
    s32 n;
    s32 k;
    s16 i;
    s16 cell;
    s32 x;
    s32 z;
    s32 type;
    s32 idx;
    Unk8004E1E4_Cell *c;

    D_800B6414 = 0;
    gStageClearPlayed = 0;
    if (gTaskPtrs1[12] != NULL) {
        obj = (Unk8004E1E4 *)gTaskPtrs1[12]->vals;
        obj->count = 0;
    }
    n = *data++;
    if (n > 0x6D6) {
        n = 0x6D6;
    }
    gSpawnerCount = 0;
    start = data;
    gSwapPointCount = 0;
    gBombCount = 0;
    gBombPoints[0].pad = -1;
    i = 31;
    do {
        gMapZones1[i].x0 = -1;
        gMapZones1[i].x1 = -1;
        gMapZones2[i].x0 = -1;
        gMapZones2[i].x1 = -1;
    } while (i--);
    gMapZone1Count = 0;
    gMapZone2Count = 0;
    cell = 63;
    do {
        data = start;
        gSpawnerCellStart[cell] = gSpawnerCount;
        k = n;
        while (k--) {
            x = *data++;
            z = *data++;
            type = *data++;
            if (cell != ((z >> 6) & 0x38) + ((x >> 9) & 7)) {
                continue;
            }
            idx = ((x >> 12) & 0x3F) + ((z >> 6) & 0x1FC0);
            c = &((Unk8004E1E4_Cell *)gMapBlocks[idx].block)[((z >> 6) & 0x38)];
            c += ((x >> 9) & 7);
            c->hasSpawner = 0xFF;
            gSpawners[gSpawnerCount].obj = idx;
            if (type >= 10000) {
                addSpawner(type / 1000 % 10, type / 100 % 10, type % 100, x, z);
                continue;
            }
            if (type < 100) {
                if (type < 10) {
                    if (gIsSubway != 0) {
                        gSubwayStarts[type].vx = x;
                        gSubwayStarts[type].vz = z;
                        gSubwayStarts[type].vy = (s16)getGroundHeight(&gSubwayStarts[type]);
                    }
                    gBombPoints[0].vx = x;
                    gBombPoints[0].vz = z;
                    gBombPoints[0].vy = (s16)getGroundHeight(&gBombPoints[type]);
                    if (gBombIndex == 1) {
                        gPlayerCarType = 2;
                        gStartPos.vx = x;
                        gStartPos.vz = z;
                        gStartPos.vy = (s16)getGroundHeight(&gStartPos);
                        gStartAngle = type * 1024 + 0x800;
                    }
                }
            }
            if (type >= 200 && type < 300) {
                gSpawners[gSpawnerCount].arg = ((type - 200) << 8) + 0x400;
                gSpawners[gSpawnerCount].func = createMapTraffic;
                gSpawnerCount++;
            }
            if (type > 700 && type < 750) {
                gSpawners[gSpawnerCount].arg = type - 700;
                gSpawners[gSpawnerCount].func = createTimePickupAt;
                gSpawnerCount++;
            }
            if (type >= 750 && type < 756) {
                gSpawners[gSpawnerCount].arg = type - 750;
                gSpawners[gSpawnerCount].func = createPickup;
                gSpawnerCount++;
            }
            if (type == 756) {
                gSpawners[gSpawnerCount].func = createDirectionSpeech;
                gSpawnerCount++;
            }
            if (type == 800) {
                gSpawners[gSpawnerCount].func = createHeli;
                gSpawnerCount++;
            }
            if (type > 800 && type < 900) {
                gSpawners[gSpawnerCount].arg = ((type - 800) << 8) + 3;
                gSpawners[gSpawnerCount].func = createPickup;
                gSpawnerCount++;
            }
            if (type > 900 && type < 1000) {
                gSpawners[gSpawnerCount].arg = type - 900;
                gSpawners[gSpawnerCount].func = spawnEnemyCar;
                gSpawnerCount++;
            }
            if (type == 400) {
                gSpawners[gSpawnerCount].func = createSteamVent;
                gSpawnerCount++;
            }
            if (type == 401) {
                gSpawners[gSpawnerCount].func = createBin;
                gSpawnerCount++;
            }
            if (type == 402) {
                gSpawners[gSpawnerCount].func = createFlames;
                gSpawnerCount++;
            }
            if (type == 403) {
                if (gOptions->secretLevel != 0) {
                    gSpawners[gSpawnerCount].func = createHoverObj;
                    gSpawnerCount++;
                } else {
                    gSpawners[gSpawnerCount].func = createPigeons;
                    gSpawnerCount++;
                }
            }
            if (type == 404) {
                gSpawners[gSpawnerCount].func = createPost;
                gSpawnerCount++;
            }
            if (type == 405) {
                gSpawners[gSpawnerCount].func = createPapers;
                gSpawnerCount++;
            }
            if (type == 406) {
                gSpawners[gSpawnerCount].arg = 6;
                gSpawners[gSpawnerCount].func = createPickup;
                gSpawnerCount++;
            }
            if (type >= 500 && type < 599) {
                gSpawners[gSpawnerCount].arg = type - 500;
                gSpawners[gSpawnerCount].func = createIdleCitizen;
                gSpawnerCount++;
                gSpawners[gSpawnerCount].arg = ((type - 500) << 8) + 0x12;
                gSpawners[gSpawnerCount].func = createProp;
                gSpawnerCount++;
            }
            if (type >= 600 && type < 699) {
                gSpawners[gSpawnerCount].arg = type - 500;
                gSpawners[gSpawnerCount].func = createIdleCitizen;
                gSpawnerCount++;
                gSpawners[gSpawnerCount].arg = ((type - 500) << 8) + 0x11;
                gSpawners[gSpawnerCount].func = createProp;
                gSpawnerCount++;
            }
            if (type >= 2000 && type < 2900) {
                type -= 2000;
                if (type % 10 == 0) {
                    gMapZones2[type / 10].x0 = x;
                    gMapZones2[type / 10].z0 = z;
                } else {
                    gMapZones2[type / 10].x1 = x;
                    gMapZones2[type / 10].z1 = z;
                }
                if (gMapZone2Count < type / 10 + 1) {
                    gMapZone2Count = type / 10 + 1;
                }
            } else if (type >= 3000 && type < 3900) {
                type -= 3000;
                if (type / 10 > 32) {
                    D_800B6414 = -1;
                    continue;
                }
                if (type % 10 == 0) {
                    gMapZones1[type / 10].x0 = x;
                    gMapZones1[type / 10].z0 = z;
                } else {
                    gMapZones1[type / 10].x1 = x;
                    gMapZones1[type / 10].z1 = z;
                }
                if (gMapZone1Count < type / 10 + 1) {
                    gMapZone1Count = type / 10 + 1;
                }
            } else {
                if (type >= 1000 && type < 1100 && obj != NULL) {
                    obj->list[obj->count].z = z;
                    obj->list[obj->count].x = x;
                    obj->count++;
                }
                if (type >= 4000 && type < 4004) {
                    gSpawners[gSpawnerCount].arg = type - 4000;
                    gSpawners[gSpawnerCount].func = createExitSign;
                    gSpawnerCount++;
                    gExitPos[type - 4000].vx = x;
                    gExitPos[type - 4000].vz = z;
                }
            }
        }
        gSpawners[gSpawnerCount].func = NULL;
        gSpawnerCount++;
    } while (cell--);
}
