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

void func_8001F86C(void);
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
    s16 unk72;
    u8 pad74[0x14];
    VECTOR base;
} Unk8004C828;

void func_8004C828(void) {
    VECTOR unused;
    Unk8004C828 *p = (Unk8004C828 *)gCurTask->vals;

    transformPoint32(&p->rot, &p->v, &p->base, &gCameraPos);
    p->rot.vy += gFrameStep * 3;
    gCameraPos.vy = (s16)getGroundHeight(&gCameraPos) + p->unk72;
    lookAtAngles32(&p->base, &gCameraPos, &gCameraRot);
    updateViewMatrix();
    func_8001F86C();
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
    s16 unk72;
    u8 pad74[0x14];
    VECTOR base;
} Unk8004C8DC;

void func_8004C8DC(VECTOR *pos) {
    Unk8004C8DC *p = (Unk8004C8DC *)gTaskPtrs1[0]->vals;

    gTaskPtrs1[0]->saved = gTaskPtrs1[0]->func;
    gTaskPtrs1[0]->func = func_8004C828;
    p->unk6A = 0x20;
    p->rot.vx = 0;
    p->rot.vz = 0;
    randRange(0x1000);
    p->rot.vy = 0x400;
    p->base.vx = pos->vx;
    p->base.vy = pos->vy;
    p->base.vz = pos->vz;
    p->unk70 = 0;
    p->unk72 = 800;
    p->v.vx = 0;
    p->v.vy = 0;
    p->v.vz = -0x800;
    p->parent = gCurTask;
    p->unk6E = 60;
}

s16 func_8004C998(void) {
    Unk80024150 *p = (Unk80024150 *)gCurTask->vals;
    VECTOR v;
    SVECTOR rot;
    SVECTOR ofs;
    s16 i;
    s16 n;

    if (p->unk190-- < 0) {
        return -1;
    }
    i = 1;
    do {
        advanceAnim(p->anim[i]);
    } while (i--);
    p->unk118 = stepTowards(p->unk118, 0x1000, 0x80);
    n = gFrameStep;
    while (n--) {
        i = 1;
        do {
            lerpVec32(&p->v198[i], &p->vC0[i], p->unk118, &v);
            ofs.vy = 0;
            ofs.vz = 0;
            rot.vx = 0;
            rot.vz = 0;
            ofs.vx = (gSinTable[p->unk118 / 2] * 5) >> 7;
            if (i == 0) {
                ofs.vx = -ofs.vx;
                rot.vy = p->unk108[i].vy + lerp12(-0x100, 0x384, p->unk118);
            } else {
                rot.vy = p->unk108[i].vy - lerp12(-0x100, 0x384, p->unk118);
            }
            transformPoint32(&p->unk108[i], &ofs, &v, &v);
            v.vy = (s16)getGroundHeight(&v);
            drawCharacter(&v, &rot, 0x1000, 0, p->anim[i]);
        } while (i--);
    }
    return -(p->unk118 == 0x1000);
}

extern u8 D_800B5684[];

void func_8004CBB0(VECTOR *pos) {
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
        drawText(sxy[0], sxy[1], getText(D_800B5684), h, s / 2, gColorWhite, col);
    }
}

void func_8004CE18(void) {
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
    getModelSize(pl->type + 0x14, pl->unk28);
    initCar(gPlayerCar->type, gPlayerCar);
    func_8002BFF4(D_801FAB78[gPlayerCar->type], (void *)gPlayerModel);
    gCurTask = t;
}

typedef struct {
    u8 pad0[8];
    s16 unk8;
    u8 padA[4];
    s16 unkE;
    VECTOR pos;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    u8 pad26[2];
    u8 unk28[0xFC];
    s32 unk124;
    s16 unk128;
    u8 pad12A[0x62];
    s16 unk18C;
} Unk8004CF74;

void func_8004DB54();

void func_8004CF74(void) {
    u8 unused[16];
    Unk8004CF74 *p = (Unk8004CF74 *)gCurTask->vals;

    distanceXZ32(&gPlayerCar->pos, &p->pos);
    p->unkE = 4;
    D_800B5DE4 = 0;
    D_800B5DEC = 0;
    if (drawModelAt(D_801FAB78[p->unk8], &p->pos, &p->unk20)) {
        func_80021AFC(p);
        collideWithCars(gDrawOtz, p);
    } else {
        gSpawners[p->unk128].arg = p->unk8 + 0x14;
        gSpawners[p->unk128].func = func_8004DB54;
        releaseMapObj(p->unk124);
        gCurTask->func = removeSelfTask;
    }
}

typedef struct {
    s32 unk0;
    u8 pad4[0xC];
} Unk801FA450;

typedef struct {
    u8 pad0[8];
    s16 unk8;
    u8 padA[6];
    VECTOR pos;
    s16 unk20;
    s16 unk22;
    u8 pad24[0x5C];
    VECTOR unk80;
    VECTOR unk90;
    u8 padA0[0xF4];
    s16 unk194;
} Unk8004D07C;

extern Unk801FA450 D_801FA450[];

void func_8004CF74(void);

void func_8004D07C(void) {
    Unk8004D07C *p = (Unk8004D07C *)gCurTask->vals;
    VECTOR unused;
    VECTOR v = { 0, 0, 0x800 };
    u8 id;

    distanceXZ32(&gPlayerCar->pos, &p->pos);
    id = gMapBlocks[((gPlayerCar->pos.vx >> 12) & 0x3F) + ((gPlayerCar->pos.vz >> 6) & 0x1FC0)].unk5;
    D_800B5DE4 = 0;
    D_800B5DEC = 0;
    if (drawModelAt(D_801FAB78[p->unk8], &p->pos, &p->unk20)) {
        func_80021AFC(p);
    }
    lerpVec32(&p->unk90, &p->unk80, p->unk194, &gPlayerCar->pos);
    gPlayerCar->rotY = stepAngleTowards((s16)gPlayerCar->rotY, p->unk22, gFrameStep << 6);
    p->unk194 = stepTowards(p->unk194, 0x1000, (s16)lerp12(0, 60, p->unk194) * gFrameStep);
    if (p->unk194 == 0x1000) {
        if (id != 0xFF) {
            D_801FA450[id].unk0 = 0;
        }
        gTaskPtrs1[3]->func = gTaskPtrs1[3]->saved;
        gPlayerCar->posFx.vx = gPlayerCar->pos.vx << 5;
        gPlayerCar->posFx.vy = gPlayerCar->pos.vy << 5;
        gPlayerCar->posFx.vz = gPlayerCar->pos.vz << 5;
        gTaskPtrs1[0]->func = gTaskPtrs1[0]->saved;
        func_80050758();
        gPlayerCar->unk1AA = 0;
        transformPoint32((SVECTOR *)&gPlayerCar->rotY, (SVECTOR *)&gZeroVec32, &v, (VECTOR *)&gPlayerCar->velX);
        gPlayerCar->speed = 0x800;
        gCurTask->func = func_8004CF74;
    }
}

typedef struct {
    u8 pad0[8];
    s16 unk8;
    u8 padA[4];
    s16 unkE;
    VECTOR pos;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    u8 pad26[2];
    u8 unk28[0x58];
    VECTOR unk80;
    VECTOR unk90;
    u8 padA0[0x80];
    s16 unk120;
    u8 pad122[2];
    s32 unk124;
    s16 unk128;
    u8 pad12A[0x62];
    s16 unk18C;
    u8 pad18E[4];
    s16 unk192;
    s16 unk194;
} Unk8004D9A4;

void func_8004CE18(void);
void func_8004D07C(void);

void func_8004D2D0(void) {
    Unk8004D9A4 *p = (Unk8004D9A4 *)gCurTask->vals;
    u8 unused[16];

    distanceXZ32(&gPlayerCar->pos, &p->pos);
    D_800B5DE4 = 0;
    D_800B5DEC = 0;
    if (drawModelAt(D_801FAB78[p->unk8], &p->pos, &p->unk20)) {
        func_80021AFC(p);
    }
    lerpVec32(&p->unk90, &p->unk80, p->unk194, &gPlayerCar->pos);
    gPlayerCar->rotY = stepAngleTowards((s16)gPlayerCar->rotY, p->unk22, gFrameStep << 6);
    p->unk194 = stepTowards(p->unk194, 0x400, (s16)lerp12(0x50, 8, p->unk194 << 2) * gFrameStep);
    if (p->unk194 == 0x400) {
        func_80043560(gPlayerCar->pos.vx >> 9, gPlayerCar->pos.vz >> 9, 0, 0);
        func_8006B2B4(&gPlayerCar->pos, 0xF0, 0x32);
        func_8005FFCC(&gPlayerCar->pos);
        func_8004CE18();
        func_8006CD18(gTaskPtrs1[3], 0x20);
        func_8006CB7C(gTaskPtrs1[3], 0x20);
        func_80067F3C();
        D_800B61AC = 3;
        p->unk194 = 0x800;
        gCurTask->func = func_8004D07C;
    }
}

void func_8004D4A4(VECTOR *pos) {
    func_8006CD18(gTaskPtrs1[3], 0x10);
    func_8006CB7C(gTaskPtrs1[3], 0x20);
    func_800669C0(&gPlayerCar->pos, 0);
    D_800B622C = 0;
    func_80050730();
    func_8004C8DC(pos);
    gPlayerCar->unk1AA = -1;
    gTaskPtrs1[3]->saved = gTaskPtrs1[3]->func;
    gTaskPtrs1[3]->func = func_8002C58C;
}

void func_8004CBB0(VECTOR *pos);
void func_8004D2D0(void);

void func_8004D554(void) {
    Unk8004D9A4 *p = (Unk8004D9A4 *)gCurTask->vals;
    s32 d = distanceXZ32(&gPlayerCar->pos, &p->pos);
    VECTOR tmp;

    D_800B5DE4 = 0;
    D_800B5DEC = 0;
    if (drawModelAt(D_801FAB78[p->unk8], &p->pos, &p->unk20)) {
        func_80021AFC(p);
        func_8004CBB0(&p->pos);
    } else if ((s16)d > 0x1000) {
        releaseMapObj(p->unk124);
        gCurTask->func = removeSelfTask;
        return;
    }
    if (distanceXZ32(&gPlayerCar->pos, &p->unk80) < 0x200) {
        tmp.vx = p->unk80.vx;
        tmp.vy = p->unk80.vy;
        tmp.vz = p->unk80.vz;
        p->unk80.vx = p->unk90.vx;
        p->unk80.vy = p->unk90.vy;
        p->unk80.vz = p->unk90.vz;
        p->unk90.vx = tmp.vx;
        p->unk90.vy = tmp.vy;
        p->unk90.vz = tmp.vz;
        p->unk22 += 0x800;
        func_8004D4A4(&p->pos);
        p->unk194 = 0;
    } else {
        if (distanceXZ32(&gPlayerCar->pos, &p->unk90) >= 0x200) {
            return;
        }
        func_8004D4A4(&p->pos);
        p->unk194 = 0;
    }
    addPendingScore(0x124F8);
    gCurTask->func = func_8004D2D0;
}

void func_8004D70C(void) {
    Unk8004D9A4 *p = (Unk8004D9A4 *)gCurTask->vals;
    s32 d = distanceXZ32(&gPlayerCar->pos, &p->pos);
    s16 ang = -angleXZ32(&gPlayerCar->pos, &p->pos);
    VECTOR tmp;

    p->unk80.vx = ((gSinTable[ang & 0xFFF] * 0x800) >> 12) + p->pos.vx;
    p->unk80.vz = ((gSinTable[(ang + 0x400) & 0xFFF] * 0x800) >> 12) + p->pos.vz;
    p->unk80.vy = (s16)getGroundHeight(&p->unk80);
    p->unk90.vx = p->pos.vx - ((gSinTable[ang & 0xFFF] * 0x800) >> 12);
    p->unk90.vz = p->pos.vz - ((gSinTable[(ang + 0x400) & 0xFFF] * 0x800) >> 12);
    p->unk90.vy = (s16)getGroundHeight(&p->unk90);
    func_8004CBB0(&p->pos);
    D_800B5DE4 = 0;
    D_800B5DEC = 0;
    if (drawModelAt(D_801FAB78[p->unk8], &p->pos, &p->unk20)) {
        func_80021AFC(p);
    } else if ((s16)d > 0x1000) {
        releaseMapObj(p->unk124);
        gCurTask->func = removeSelfTask;
        return;
    }
    if (distanceXZ32(&gPlayerCar->pos, &p->unk80) < 0x200) {
        tmp.vx = p->unk80.vx;
        tmp.vy = p->unk80.vy;
        tmp.vz = p->unk80.vz;
        p->unk80.vx = p->unk90.vx;
        p->unk80.vy = p->unk90.vy;
        p->unk80.vz = p->unk90.vz;
        p->unk90.vx = tmp.vx;
        p->unk90.vy = tmp.vy;
        p->unk90.vz = tmp.vz;
        p->unk22 = -ang + 0x800;
        func_8004D4A4(&p->pos);
        p->unk194 = 0;
    } else {
        if (distanceXZ32(&gPlayerCar->pos, &p->unk90) >= 0x200) {
            return;
        }
        func_8004D4A4(&p->pos);
        p->unk22 = -ang + 0x800;
        p->unk194 = 0;
    }
    addPendingScore(0x124F8);
    gCurTask->func = func_8004D2D0;
}

void func_8004D70C(void);
void func_8004D554(void);

void func_8004D9A4(x, z, obj, h, k)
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
        fn = func_8004D70C;
    } else {
        fn = func_8004D554;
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
        p->unk8 = h - 20;
        p->unk192 = h;
        p->unk20 = 0;
        p->unk22 = 0x400;
        p->unk24 = 0;
        p->unk124 = (s32)obj;
        p->unk128 = k;
        p->unkE = -1;
        p->unk120 = 0;
        p->unk128 = k;
        p->unk80.vx = p->pos.vx;
        p->unk80.vy = p->pos.vy;
        p->unk80.vz = p->pos.vz;
        p->unk90.vx = p->pos.vx;
        p->unk90.vy = p->pos.vy;
        p->unk90.vz = p->pos.vz;
        p->unk80.vx = p->pos.vx - 0x800;
        p->unk90.vx = p->pos.vx + 0x800;
        getModelSize(p->unk8 + 20, p->unk28);
        obj[4] = 0;
    }
}

void func_8004DB54(x, z, obj, d, e)
s16 x;
s16 z;
u8 *obj;
s16 d;
s16 e;
{
    struct Task *t;
    Unk8004CF74 *p;

    t = createPlainTask(func_8004CF74, 0x1C0);
    if (t != NULL) {
        t->flags |= 0x21;
        p = (Unk8004CF74 *)t->vals;
        p->unk18C = 0;
        p->pos.vx = (x << 9) + 0x80;
        p->pos.vz = (z << 9) + 0x100;
        p->pos.vx = ((p->pos.vx >> 12) << 12) + 0x800;
        p->pos.vz = ((p->pos.vz >> 12) << 12) + 0xA80;
        p->pos.vy = (s16)getGroundHeight(&p->pos);
        p->unk8 = d - 20;
        p->unk20 = 0;
        p->unk22 = 0x400;
        p->unk24 = 0;
        p->unk124 = (s32)obj;
        p->unk128 = e;
        getModelSize(p->unk8 + 20, p->unk28);
        obj[4] = 0;
        func_80043560(x, z, 0, 0);
    }
}

void setSpawnerObj(s16 i, s32 v) {
    if (i != -1 && i >= -1 && i <= 0x1000) {
        gSpawners[i].obj = v;
    }
}

extern u8 *D_800B8530;

void releaseMapObj(s32 arg) {
    u8 *p = (u8 *)arg;

    if (p != NULL && ((u32)p & 3) == 0 && p >= D_800B8530 && p <= D_800B8530 + 0x38E00) {
        p[4] = 0xFF;
    }
}

extern u16 D_801F82AC[];

void func_8004DD0C(s16 x, s16 z, void *arg) {
    void (*fn)();
    s16 i;
    s16 cell;

    i = D_801F82AC[((z & 7) << 3) + (x & 7)];
    cell = ((x >> 3) & 0x3F) + ((z & 0x3F8) << 3);
    if (D_800B61DC != 0) {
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

extern s32 *D_800B65AC;

void func_8004DE58(void) {
    gLoadPtr = (s32 *)align4((s32)gLoadPtr);
    gCopySrc = getPackEntry(gLevelPack, 1);
    gCopyPos = 0;
    gCopyDest = gLoadPtr;
    gCopySize = getPackEntrySize(gLevelPack, 1);
    D_800B65AC = gLoadPtr;
    gLoadPtr = (s32 *)((u8 *)gLoadPtr + gCopySize);
    gCurTask->saved = gCurTask->func;
    gCurTask->func = func_8004FF54;
}

extern s16 gSpawnerCount;

void func_800464FC();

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
        gSpawners[gSpawnerCount].func = func_8005DB00;
        gSpawnerCount++;
        break;
    case 1:
        gSpawners[gSpawnerCount].arg = sub + (id << 8);
        gSpawners[gSpawnerCount].func = func_80058418;
        gSpawnerCount++;
        break;
    case 2:
        gSpawners[gSpawnerCount].arg = sub + (id << 8);
        gSpawners[gSpawnerCount].func = func_8003F254;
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
        D_801984F0[sub].vx = (x & ~0x1FF) + 0x80;
        D_801984F0[sub].vz = (z & ~0x1FF) + 0x80;
        D_801984F0[sub].vy = 0;
        if (D_800B6294 < sub) {
            D_800B6294 = sub;
        }
        break;
    case 7:
        if (sub < 20 || sub > 30) {
            createPlainTask(func_8006B46C, 4);
            break;
        }
        gSpawners[gSpawnerCount].arg = sub;
        gSpawners[gSpawnerCount].func = func_8004D9A4;
        gSpawnerCount++;
        D_801FA448[D_800B63EC].vx = x;
        D_801FA448[D_800B63EC++].vz = z;
        break;
    case 4:
    case 8:
        gSpawners[gSpawnerCount].arg = sub + (id << 8);
        gSpawners[gSpawnerCount].func = func_800464FC;
        gSpawnerCount++;
        break;
    }
}

void func_8004E1B0(void) {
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
    s32 unk8C;
    Unk8004E1E4_Point unk90[1];
} Unk8004E1E4;

typedef struct {
    u8 pad0[4];
    u8 unk4;
    u8 pad5[7];
} Unk8004E1E4_Cell;

extern Unk8002AD34 D_801F7724[];
extern Unk8002AD34 D_8018C780[];
extern s16 D_800B6414;
extern s16 D_800B5F74;
extern s16 D_800B6024;
extern s16 D_800B64C4;
extern s16 D_800B653C;
extern u16 D_801F82AC[];
extern VECTOR D_8018CD94[];
extern VECTOR D_801CA284;
extern VECTOR D_800B86D0[];
void func_800452A4();
void func_80046084();
void func_80045CB4();
void func_8006A638();
void func_80041AE0();
void func_80042D10();
void func_80044218();
void func_8003B40C();
void func_80044C38();
void func_8005F694();
void func_80046CFC();
void func_8003EEE4();
void createExitSign();

void func_8004E1E4(void) {
    s32 *data = D_800B65AC;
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
    D_800B5F74 = 0;
    if (gTaskPtrs1[12] != NULL) {
        obj = (Unk8004E1E4 *)gTaskPtrs1[12]->vals;
        obj->unk8C = 0;
    }
    n = *data++;
    if (n > 0x6D6) {
        n = 0x6D6;
    }
    gSpawnerCount = 0;
    start = data;
    D_800B63EC = 0;
    D_800B6294 = 0;
    D_801984F0[0].pad = -1;
    i = 31;
    do {
        D_801F7724[i].x0 = -1;
        D_801F7724[i].x1 = -1;
        D_8018C780[i].x0 = -1;
        D_8018C780[i].x1 = -1;
    } while (i--);
    D_800B6024 = 0;
    D_800B64C4 = 0;
    cell = 63;
    do {
        data = start;
        D_801F82AC[cell] = gSpawnerCount;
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
            c->unk4 = 0xFF;
            gSpawners[gSpawnerCount].obj = idx;
            if (type >= 10000) {
                addSpawner(type / 1000 % 10, type / 100 % 10, type % 100, x, z);
                continue;
            }
            if (type < 100) {
                if (type < 10) {
                    if (D_800B5D74 != 0) {
                        D_8018CD94[type].vx = x;
                        D_8018CD94[type].vz = z;
                        D_8018CD94[type].vy = (s16)getGroundHeight(&D_8018CD94[type]);
                    }
                    D_801984F0[0].vx = x;
                    D_801984F0[0].vz = z;
                    D_801984F0[0].vy = (s16)getGroundHeight(&D_801984F0[type]);
                    if (D_800B650C == 1) {
                        D_800B653C = 2;
                        D_801CA284.vx = x;
                        D_801CA284.vz = z;
                        D_801CA284.vy = (s16)getGroundHeight(&D_801CA284);
                        D_800B6134 = type * 1024 + 0x800;
                    }
                }
            }
            if (type >= 200 && type < 300) {
                gSpawners[gSpawnerCount].arg = ((type - 200) << 8) + 0x400;
                gSpawners[gSpawnerCount].func = func_800464FC;
                gSpawnerCount++;
            }
            if (type > 700 && type < 750) {
                gSpawners[gSpawnerCount].arg = type - 700;
                gSpawners[gSpawnerCount].func = func_800452A4;
                gSpawnerCount++;
            }
            if (type >= 750 && type < 756) {
                gSpawners[gSpawnerCount].arg = type - 750;
                gSpawners[gSpawnerCount].func = func_80046084;
                gSpawnerCount++;
            }
            if (type == 756) {
                gSpawners[gSpawnerCount].func = func_80045CB4;
                gSpawnerCount++;
            }
            if (type == 800) {
                gSpawners[gSpawnerCount].func = func_8006A638;
                gSpawnerCount++;
            }
            if (type > 800 && type < 900) {
                gSpawners[gSpawnerCount].arg = ((type - 800) << 8) + 3;
                gSpawners[gSpawnerCount].func = func_80046084;
                gSpawnerCount++;
            }
            if (type > 900 && type < 1000) {
                gSpawners[gSpawnerCount].arg = type - 900;
                gSpawners[gSpawnerCount].func = func_80041AE0;
                gSpawnerCount++;
            }
            if (type == 400) {
                gSpawners[gSpawnerCount].func = func_80042D10;
                gSpawnerCount++;
            }
            if (type == 401) {
                gSpawners[gSpawnerCount].func = func_80044218;
                gSpawnerCount++;
            }
            if (type == 402) {
                gSpawners[gSpawnerCount].func = func_80043560;
                gSpawnerCount++;
            }
            if (type == 403) {
                if (gOptions->unk1A != 0) {
                    gSpawners[gSpawnerCount].func = func_8003B40C;
                    gSpawnerCount++;
                } else {
                    gSpawners[gSpawnerCount].func = func_80044C38;
                    gSpawnerCount++;
                }
            }
            if (type == 404) {
                gSpawners[gSpawnerCount].func = func_8005F694;
                gSpawnerCount++;
            }
            if (type == 405) {
                gSpawners[gSpawnerCount].func = func_80046CFC;
                gSpawnerCount++;
            }
            if (type == 406) {
                gSpawners[gSpawnerCount].arg = 6;
                gSpawners[gSpawnerCount].func = func_80046084;
                gSpawnerCount++;
            }
            if (type >= 500 && type < 599) {
                gSpawners[gSpawnerCount].arg = type - 500;
                gSpawners[gSpawnerCount].func = func_8003EEE4;
                gSpawnerCount++;
                gSpawners[gSpawnerCount].arg = ((type - 500) << 8) + 0x12;
                gSpawners[gSpawnerCount].func = func_8005DB00;
                gSpawnerCount++;
            }
            if (type >= 600 && type < 699) {
                gSpawners[gSpawnerCount].arg = type - 500;
                gSpawners[gSpawnerCount].func = func_8003EEE4;
                gSpawnerCount++;
                gSpawners[gSpawnerCount].arg = ((type - 500) << 8) + 0x11;
                gSpawners[gSpawnerCount].func = func_8005DB00;
                gSpawnerCount++;
            }
            if (type >= 2000 && type < 2900) {
                type -= 2000;
                if (type % 10 == 0) {
                    D_8018C780[type / 10].x0 = x;
                    D_8018C780[type / 10].z0 = z;
                } else {
                    D_8018C780[type / 10].x1 = x;
                    D_8018C780[type / 10].z1 = z;
                }
                if (D_800B64C4 < type / 10 + 1) {
                    D_800B64C4 = type / 10 + 1;
                }
            } else if (type >= 3000 && type < 3900) {
                type -= 3000;
                if (type / 10 > 32) {
                    D_800B6414 = -1;
                    continue;
                }
                if (type % 10 == 0) {
                    D_801F7724[type / 10].x0 = x;
                    D_801F7724[type / 10].z0 = z;
                } else {
                    D_801F7724[type / 10].x1 = x;
                    D_801F7724[type / 10].z1 = z;
                }
                if (D_800B6024 < type / 10 + 1) {
                    D_800B6024 = type / 10 + 1;
                }
            } else {
                if (type >= 1000 && type < 1100 && obj != NULL) {
                    obj->unk90[obj->unk8C].z = z;
                    obj->unk90[obj->unk8C].x = x;
                    obj->unk8C++;
                }
                if (type >= 4000 && type < 4004) {
                    gSpawners[gSpawnerCount].arg = type - 4000;
                    gSpawners[gSpawnerCount].func = createExitSign;
                    gSpawnerCount++;
                    D_800B86D0[type - 4000].vx = x;
                    D_800B86D0[type - 4000].vz = z;
                }
            }
        }
        gSpawners[gSpawnerCount].func = NULL;
        gSpawnerCount++;
    } while (cell--);
}
