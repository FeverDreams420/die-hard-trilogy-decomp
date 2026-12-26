#include "common.h"
#include "packed_prim.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "task.h"
#include "dh3/game_types.h"
#include "dh3/game.h"
#include "dh3/engine/sound.h"
#include "dh3/engine/system.h"
#include "dh3/game_53BB8.h"
#include "dh3/game_5D3DC.h"
#include "dh3/game_6B424.h"
#include "dh3/gfx/matrix.h"
#include "dh3/gfx/transform.h"
#include "dh3/ui/results.h"
#include "dh3/ui/text.h"

s16 randRange(s32);
void releaseMapObj(s32 arg);

void createShards();

void shatterModel(VECTOR *pos, SVECTOR *rot, s32 idx, s32 arg3) {
    Unk8005D3DC *q;
    VECTOR p0;
    VECTOR p1;
    VECTOR p2;
    VECTOR p3;

    q = (Unk8005D3DC *)gModels[(s16)idx];
    if (q == NULL) {
        return;
    }
    gTempVec.vx = pos->vx;
    gTempVec.vy = pos->vy;
    gTempVec.vz = pos->vz;
    PushMatrix();
    q = (Unk8005D3DC *)((u8 *)q + 8);
    rotMatrixYZX(rot, &gTempMatrix);
    SetRotMatrix(&gTempMatrix);
    TransMatrix(&gTempMatrix, &gTempVec);
    SetTransMatrix(&gTempMatrix);
    for (; q->unk14 != 0; q++) {
        if ((q->flags & 0x1F) == 0xC) {
            continue;
        }
        if ((q->flags & 0x1F) == 0xD) {
            continue;
        }
        if (q->v[3] == (SVECTOR *)-1) {
            continue;
        }
        RotTrans(q->v[0], &p0, &gGteFlag);
        RotTrans(q->v[1], &p1, &gGteFlag);
        RotTrans(q->v[2], &p2, &gGteFlag);
        RotTrans(q->v[3], &p3, &gGteFlag);
        createShards(&p0, &p1, &p2, &p3, q->col, arg3, 1);
    }
    PopMatrix();
}

void shatterModelPart(VECTOR *pos, SVECTOR *rot, s32 idx, s32 arg3) {
    Unk8005D3DC *q;
    Unk8005D3DC *base;
    s16 n;
    s16 i;
    VECTOR p0;
    VECTOR p1;
    VECTOR p2;
    VECTOR p3;

    q = (Unk8005D3DC *)gModels[(s16)idx];
    if (q == NULL) {
        return;
    }
    gTempVec.vx = pos->vx;
    gTempVec.vy = pos->vy;
    gTempVec.vz = pos->vz;
    PushMatrix();
    q = (Unk8005D3DC *)((u8 *)q + 8);
    rotMatrixYZX(rot, &gTempMatrix);
    n = 0;
    SetRotMatrix(&gTempMatrix);
    TransMatrix(&gTempMatrix, &gTempVec);
    base = q;
    SetTransMatrix(&gTempMatrix);
    while (q->unk14 != 0) {
        q++;
        n++;
    }
    i = 4;
    while (i--) {
        q = &base[(s16)randRange(n)];
        if ((q->flags & 0x1F) == 0xC) {
            continue;
        }
        if ((q->flags & 0x1F) == 0xD) {
            continue;
        }
        if (q->v[3] == (SVECTOR *)-1) {
            continue;
        }
        RotTrans(q->v[0], &p0, &gGteFlag);
        RotTrans(q->v[1], &p1, &gGteFlag);
        RotTrans(q->v[2], &p2, &gGteFlag);
        RotTrans(q->v[3], &p3, &gGteFlag);
        createShards(&p0, &p1, &p2, &p3, q->col, arg3, 2);
    }
    PopMatrix();
}

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
    u8 pad20[0x78];
    s32 mapObj;
    u8 pad9C[0x22];
    s16 spawner;
    s16 spawnerObj;
} Unk8005D7AC;

extern void setSpawnerObj(s16 i, s32 v);

void propGoneTask(void) {
    Unk8005D7AC *p = (Unk8005D7AC *)gCurTask->vals;

    if ((s16)projectPoint(&p->pos) == 0 && distanceXZ32(&p->pos, &gCameraPos) > 0x2000) {
        releaseMapObj(p->mapObj);
        setSpawnerObj(p->spawner, p->spawnerObj);
        removeCurrentTask();
    }
}

typedef struct {
    u8 pad0[8];
    s16 model;
    u8 padA[6];
    VECTOR pos;
    SVECTOR rot;
    u8 pad28[0x70];
    s32 mapObj;
    u8 pad9C[0x22];
    s16 spawner;
    s16 spawnerObj;
} Unk8005D838;

typedef struct {
    u8 pad0[0xA4];
    s16 velX;
    s16 padA6;
    s16 velZ;
} Unk8005D838_Q;

void propGoneTask(void);

void propTask(void) {
    Unk8005D838 *o = (Unk8005D838 *)gCurTask->vals;
    Unk8005D838_Q *q = (Unk8005D838_Q *)gTaskPtrs1[3]->vals;
    s16 dx;
    s16 dz;
    SVECTOR sv;

    if (!(s16)drawModelAt((void *)gModels[o->model], &o->pos, (s16 *)&o->rot)) {
        if (gCurTask->offscreenTime++ >= 3) {
            releaseMapObj(o->mapObj);
            setSpawnerObj(o->spawner, o->spawnerObj);
            gCurTask->func = removeSelfTask;
        }
        return;
    }
    gCurTask->offscreenTime = 0;
    collideWithCars(gDrawOtz, o);
    dx = ((q->velX >> 5) * 1025) >> 10;
    dz = ((q->velZ >> 5) * 1025) >> 10;
    if (o->model >= 100) {
        drawNumber(100, 0x6A, o->pos.vx / 4096, 0x400, 0x400, gColorRed, gColorWhite);
        drawNumber(200, 0x6A, o->pos.vz / 4096, 0x400, 0x400, gColorRed, gColorWhite);
    } else if (gBlastWaveRadius != 0 && distanceXZ32(&o->pos, &gCameraPos) > gBlastWaveRadius) {
        gPlayerCrashed = -1;
        dx = randRange(0x20) - 0x10;
        dz = randRange(0x20) - 0x10;
    }
    if (gPlayerCrashed == 0) {
        return;
    }
    if ((s16)randRange(4)) {
        queueHitSpeech();
    }
    if (gOptions->view == 5) {
        playSoundWide(10);
    } else {
        playSoundFromVaried(10, &o->pos);
        playSoundFromVaried(11, &o->pos);
    }
    sv.vx = dx;
    sv.vy = 0;
    sv.vz = dz;
    shatterModel(&o->pos, &o->rot, o->model, &sv);
    gCurTask->func = propGoneTask;
}

typedef struct {
    u8 pad0[8];
    s16 model;
    u8 padA[4];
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
    u8 pad3E[0x5A];
    u8 *obj;
    u8 pad9C[0x22];
    s16 spawner;
    s16 spawnerObj;
} Unk8005DB00;

void propTask(void);

void createProp(s16 x, s16 z, u8 *obj, s32 type, s16 slot) {
    s16 ang = (((s16)type >> 8) << 9) + 0x400;
    struct Task *t = createTaskAfter(gTaskPtrs1[3], propTask, 0xC4);
    Unk8005DB00 *p;

    if (t != NULL) {
        p = (Unk8005DB00 *)t->vals;
        p->obj = obj;
        t->flags = 0x21;
        if (obj != NULL) {
            obj[4] = 0;
        }
        p->spawner = slot;
        if (slot != -1) {
            p->spawnerObj = gSpawners[slot].obj;
            gSpawners[slot].obj = -1;
        }
        p->pos.vx = (x << 9) + 0x80;
        p->pos.vz = (z << 9) + 0x80;
        p->pos.vy = (s16)getGroundHeight(&p->pos);
        p->rotX = 0;
        p->rotY = ang;
        p->rotZ = 0;
        p->state = 0;
        p->localVelX = 0;
        p->localVelY = 0;
        p->localVelZ = 0;
        p->model = type & 0xFF;
        getModelSize(p->model, p->size);
    }
}

typedef struct {
    VECTOR pos;
    SVECTOR v[4];
    u8 uv[4][2];
    u16 tpage;
    u16 clut;
    SVECTOR rot;
    s16 drx, dry, drz;
    s16 pad4A;
    s16 vx, vy, vz;
    s16 pad52;
    s16 bounces;
    s16 floor;
    s16 col;
    s16 pad5A;
} Unk8005DC4C_Piece;

typedef struct {
    Unk8005DC4C_Piece piece[4];
    u16 frame;
    s16 timer;
} Unk8005DC4C;

void shardsTask(void) {
    Unk8005DC4C *d = (Unk8005DC4C *)gCurTask->vals;
    Unk8005DC4C_Piece *p;
    s16 visible = 0;
    s16 k;
    MATRIX m[2];

    if ((u8 *)gNextRawFT4 - gRawFT4Start > 0x123DFU) {
        goto kill;
    }
    if (d->timer < 0 && ++d->timer == 0) {
        goto kill;
    }
    PushMatrix();
    k = 4;
    d->frame = (d->frame + 1) & 3;
    while (k--) {
        p = &d->piece[k];
        if (p->bounces < 2) {
            gRelPos.vx = p->pos.vx - gCameraPos.vx;
            gRelPos.vy = p->pos.vy - gCameraPos.vy;
            gRelPos.vz = p->pos.vz - gCameraPos.vz;
            ApplyMatrix(&gViewMatrix, &gRelPos, &gTempVec);
            rotMatrixYZX(&p->rot, &gTempMatrix);
            MulMatrix2(&gViewMatrix, &gTempMatrix);
            SetRotMatrix(&gTempMatrix);
            TransMatrix(&gTempMatrix, &gTempVec);
            SetTransMatrix(&gTempMatrix);
            gOtz = RotTransPers4(&p->v[0], &p->v[1], &p->v[2], &p->v[3], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gGteFlag) - 0x20;
            if (gOtz > 0xC8 && gOtz < 0x1770 && !(gGteFlag & ~0x1FFF)) {
                ((POLY_FT4 *)gNextRawFT4)->u0 = p->uv[0][0];
                ((POLY_FT4 *)gNextRawFT4)->v0 = p->uv[0][1];
                ((POLY_FT4 *)gNextRawFT4)->u1 = p->uv[1][0];
                ((POLY_FT4 *)gNextRawFT4)->v1 = p->uv[1][1];
                ((POLY_FT4 *)gNextRawFT4)->u3 = p->uv[2][0];
                ((POLY_FT4 *)gNextRawFT4)->v3 = p->uv[2][1];
                ((POLY_FT4 *)gNextRawFT4)->u2 = p->uv[3][0];
                ((POLY_FT4 *)gNextRawFT4)->v2 = p->uv[3][1];
                gNextRawFT4->clut = p->clut;
                visible = -1;
                gNextRawFT4->tpage = p->tpage;
                gOtz -= 0x80;
                AddPrim(gCurOt + (gOtz >> 3), gNextRawFT4++);
            }
            p = &d->piece[k];
        p->pos.vy += p->vy * gFrameStep;
        p->pos.vx += p->vx * gFrameStep;
        p->pos.vz += p->vz * gFrameStep;
        if (p->pos.vy < p->floor) {
            p->vy = -p->vy >> 1;
            p->vx >>= 1;
            p->vz >>= 1;
            p->pos.vy = p->floor;
            p->drx = randRange(0x100) - 0x80;
            p->dry = randRange(0x100) - 0x80;
            p->drz = randRange(0x100) - 0x80;
            p->bounces++;
        }
        p->vy -= gFrameStep * 2;
        p->rot.vx += p->drx;
        p->rot.vy += p->dry;
        p->rot.vz += p->drz;
        }
    }
    PopMatrix();
    if (visible) {
        return;
    }
kill:
    removeCurrentTask();
}

typedef struct {
    u8 k[4];
} Unk800B58F8;

extern Unk800B58F8 D_800B58F8;
extern u8 gShardVerts[4][4];
extern SVECTOR gTempPos2;
extern VECTOR gTempPos3;

void createShards(a, b, c, d, col, vel, timer)
VECTOR *a;
VECTOR *b;
VECTOR *c;
VECTOR *d;
u16 col;
SVECTOR *vel;
s16 timer;
{
    VECTOR pt[9];
    u8 uv[9][2];
    u16 t[7];
    Unk800B58F8 unused = D_800B58F8;
    u16 n;
    struct Task *task;
    Unk8005DC4C *p;
    s16 i;
    s16 j;
    u8 k;

    task = createTask(shardsTask, 0x10, sizeof(Unk8005DC4C));
    if (task == NULL) {
        return;
    }
    p = (Unk8005DC4C *)task->vals;
    p->timer = timer;
    i = 6;
    do {
        t[i] = randRange(0x800) + 0x400;
    } while (i--);
    pt[0].vx = d->vx;
    pt[0].vy = d->vy;
    pt[0].vz = d->vz;
    pt[2].vx = c->vx;
    pt[2].vy = c->vy;
    pt[2].vz = c->vz;
    pt[8].vx = b->vx;
    pt[8].vy = b->vy;
    pt[8].vz = b->vz;
    pt[6].vx = a->vx;
    pt[6].vy = a->vy;
    pt[6].vz = a->vz;
    lerpVec32(&pt[0], &pt[2], t[0], &pt[1]);
    lerpVec32(&pt[0], &pt[6], t[1], &pt[3]);
    lerpVec32(&pt[2], &pt[8], t[2], &pt[5]);
    lerpVec32(&pt[6], &pt[8], t[3], &pt[7]);
    lerpVec32(&pt[0], &pt[8], t[4], &gTempVec2);
    lerpVec32(&pt[2], &pt[6], t[5], &gTempPos3);
    lerpVec32(&gTempVec2, &gTempPos3, t[6], &pt[4]);
    n = col / sizeof(Unk8018CDD4);
    uv[0][0] = gTexInfo[n].u0;
    uv[0][1] = gTexInfo[n].v0;
    uv[2][0] = gTexInfo[n].u1;
    uv[2][1] = gTexInfo[n].v1;
    uv[8][0] = gTexInfo[n].u3;
    uv[8][1] = gTexInfo[n].v3;
    uv[6][0] = gTexInfo[n].u2;
    uv[6][1] = gTexInfo[n].v2;
    lerpUv(&gTexInfo[n].u0, &gTexInfo[n].u1, t[0], uv[1]);
    lerpUv(&gTexInfo[n].u0, &gTexInfo[n].u2, t[1], uv[3]);
    lerpUv(&gTexInfo[n].u1, &gTexInfo[n].u3, t[2], uv[5]);
    lerpUv(&gTexInfo[n].u2, &gTexInfo[n].u3, t[3], uv[7]);
    lerpUv(&gTexInfo[n].u0, &gTexInfo[n].u3, t[4], (u8 *)&gTempPos);
    lerpUv(&gTexInfo[n].u1, &gTexInfo[n].u2, t[5], (u8 *)&gTempPos2);
    lerpUv((u8 *)&gTempPos, (u8 *)&gTempPos2, t[6], uv[4]);
    i = 3;
    do {
        gTempVec2.vx = 0;
        gTempVec2.vy = 0;
        gTempVec2.vz = 0;
        j = 3;
        do {
            k = gShardVerts[i][j];
            gTempVec2.vx += pt[k].vx;
            gTempVec2.vy += pt[k].vy;
            gTempVec2.vz += pt[k].vz;
        } while (j--);
        gTempVec2.vx /= 4;
        gTempVec2.vy /= 4;
        gTempVec2.vz /= 4;
        ((Unk8005DC4C_Piece *)p)[i].pos.vx = gTempVec2.vx;
        ((Unk8005DC4C_Piece *)p)[i].pos.vy = gTempVec2.vy;
        ((Unk8005DC4C_Piece *)p)[i].pos.vz = gTempVec2.vz;
        ((Unk8005DC4C_Piece *)p)[i].floor = getGroundHeight(&gTempVec2);
        j = 3;
        do {
            k = gShardVerts[i][j];
            p->piece[i].v[j].vx = pt[k].vx - p->piece[i].pos.vx;
            p->piece[i].v[j].vy = pt[k].vy - p->piece[i].pos.vy;
            p->piece[i].v[j].vz = pt[k].vz - p->piece[i].pos.vz;
            p->piece[i].uv[j][0] = uv[k][0];
            p->piece[i].uv[j][1] = uv[k][1];
        } while (j--);
        p->piece[i].col = col;
        p->piece[i].tpage = gTexInfo[n].tpage0;
        p->piece[i].clut = gTexInfo[n].clut;
        p->piece[i].rot.vx = 0;
        p->piece[i].rot.vy = 0;
        p->piece[i].rot.vz = 0;
        p->piece[i].drx = randRange(0x80) - 0x40;
        p->piece[i].dry = randRange(0x100) - 0x80;
        p->piece[i].drz = randRange(0x80) - 0x40;
        p->piece[i].vx = vel->vx - randRange(0x18);
        p->piece[i].vy = vel->vy + randRange(0x20);
        p->piece[i].vz = vel->vz - randRange(0x18);
        p->piece[i].bounces = 0;
    } while (i--);
}

INCLUDE_SDATA("asm/dh3/nonmatchings/game_5D3DC", D_800B58F8);

extern s32 gOtz;
extern u8 *gRawFT4Start;
extern s16 gSinTable[];

typedef struct {
    SVECTOR pos[16];
    s16 ang[16];
    s16 spin[16];
    s16 floor;
    s16 dz[16];
    s16 dx[16];
    u8 pad102[2];
    s32 x;
    s32 y;
    s32 z;
} Unk8005E75C;

void confettiTask(void) {
    Unk8005E75C *p = (Unk8005E75C *)gCurTask->vals;
    s16 alive = 0;
    s16 i;
    s32 a;
    s32 b;
    s32 z;
    s32 t;
    u8 unused[8];

    if ((u8 *)gNextRawFT4 - gRawFT4Start > 0x121FFU) {
        removeCurrentTask();
        return;
    }
    PushMatrix();
    gRelPos.vx = p->x - gCameraPos.vx;
    gRelPos.vy = p->y - gCameraPos.vy;
    gRelPos.vz = p->z - gCameraPos.vz;
    ApplyMatrix(&gViewMatrix, &gRelPos, &gTempVec);
    SetRotMatrix(&gViewMatrix);
    TransMatrix(&gTempMatrix, &gTempVec);
    SetTransMatrix(&gTempMatrix);
    i = 16;
    while (i--) {
        if (p->pos[i].vy >= p->floor) {
            p->pos[i].vy -= 4;
            p->ang[i] += p->spin[i] + randRange(8);
            if (p->ang[i] > 0) {
                p->spin[i] -= 6;
            } else {
                p->spin[i] += 6;
            }
            p->pos[i].vy += gSinTable[p->ang[i] & 0xFFF] * 8 >> 12;
            t = gSinTable[p->ang[i] & 0xFFF];
            p->pos[i].vx += t * p->dx[i] >> 12;
            p->pos[i].vz += t * p->dz[i] >> 12;
            z = gOtz = RotTransPers(&p->pos[i], (s32 *)&gNextRawFT4->xy0, &gGteP, &gGteFlag);
            if ((u32)(z - 0x20) <= 0x1750 && !(gGteFlag & ~0x1FFF)) {
                a = (gSinTable[(p->ang[i] + 0x200) & 0xFFF] >> 2) / z;
                b = (gSinTable[(p->ang[i] + 0x600) & 0xFFF] >> 2) / z;
                ((POLY_FT4 *)gNextRawFT4)->x1 = a + ((POLY_FT4 *)gNextRawFT4)->x0;
                ((POLY_FT4 *)gNextRawFT4)->y1 = b + ((POLY_FT4 *)gNextRawFT4)->y0;
                ((POLY_FT4 *)gNextRawFT4)->x2 = ((POLY_FT4 *)gNextRawFT4)->x0 - a;
                ((POLY_FT4 *)gNextRawFT4)->y2 = ((POLY_FT4 *)gNextRawFT4)->y0 - b;
                ((POLY_FT4 *)gNextRawFT4)->x3 = b + ((POLY_FT4 *)gNextRawFT4)->x0;
                ((POLY_FT4 *)gNextRawFT4)->y3 = ((POLY_FT4 *)gNextRawFT4)->y0 - a;
                ((POLY_FT4 *)gNextRawFT4)->x0 -= b;
                ((POLY_FT4 *)gNextRawFT4)->y0 = a + ((POLY_FT4 *)gNextRawFT4)->y0;
                ((POLY_FT4 *)gNextRawFT4)->tpage = gTexInfo[121].tpage0;
                ((POLY_FT4 *)gNextRawFT4)->clut = gTexInfo[121].clut;
                ((POLY_FT4 *)gNextRawFT4)->u0 = ((POLY_FT4 *)gNextRawFT4)->u2 = 0x20;
                ((POLY_FT4 *)gNextRawFT4)->u1 = ((POLY_FT4 *)gNextRawFT4)->u3 = 0x27;
                ((POLY_FT4 *)gNextRawFT4)->v0 = ((POLY_FT4 *)gNextRawFT4)->v1 = 0xE0;
                ((POLY_FT4 *)gNextRawFT4)->v2 = ((POLY_FT4 *)gNextRawFT4)->v3 = 0xE7;
                alive = -1;
                AddPrim(gCurOt + (gOtz >> 3), gNextRawFT4++);
            }
        }
    }
    PopMatrix();
    if (alive == 0) {
        removeCurrentTask();
    }
}

typedef struct {
    SVECTOR vel[16];
    s16 ang[16];
    s16 spin[16];
    s16 floor;
    s16 dx[16];
    s16 dz[16];
    u8 pad102[2];
    s32 x;
    s32 y;
    s32 z;
} Unk8005EBB8;

void confettiTask();

void createConfetti(VECTOR *pos) {
    struct Task *t = createPlainTask(confettiTask, 0x114);
    Unk8005EBB8 *d;
    s16 i;

    if (t != NULL) {
        t->flags = 0x31;
        d = (Unk8005EBB8 *)t->vals;
        d->x = pos->vx;
        d->y = pos->vy + 0x300;
        d->z = pos->vz;
        d->floor = -0x300;
        i = 15;
        do {
            d->vel[i].vx = randRange(0x200) - 0x100;
            d->vel[i].vy = randRange(100) - 50;
            d->vel[i].vz = randRange(0x200) - 0x100;
            d->ang[i] = randRange(0x1000) - 0x800;
            d->spin[i] = 0;
            d->dx[i] = randRange(20) - 10;
            d->dz[i] = randRange(20) - 10;
        } while (i--);
    }
}

typedef struct {
    s32 uv0;
    s32 uv1;
    u16 uv2;
    u16 uv3;
    s32 pad[7];
} Unk8005ECD0_Tex;

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
    u8 pad20[0x68];
    s16 confettiTimer;
    u8 pad8A[4];
    s16 sway;
    u8 pad90[8];
    s32 mapObj;
    u8 pad9C[0x1A];
    s16 hitCount;
    u8 hitTimer;
    u8 padB9[9];
    s16 fallTimer;
} Unk8005ECD0;

extern s16 gSinTable[];

void postTask(void) {
    Unk8005ECD0 *p = (Unk8005ECD0 *)gCurTask->vals;
    SVECTOR p0;
    SVECTOR p1;
    SVECTOR v = {0, 0x200, 0, 0};
    VECTOR t0;
    VECTOR t1;
    s16 dx;
    s16 dy;
    s16 len;
    s16 w;
    s16 h;
    s32 u;
    s32 t;
    s32 x;
    s32 y;
    Unk8005ECD0_Tex *tex;

    if ((u8 *)gNextRawFT4 - gRawFT4Start > 0x12407U) {
        releaseMapObj(p->mapObj);
        removeCurrentTask();
        return;
    }
    if (p->sway != 0) {
        v.vx = gSinTable[(gFrameCount << 7) & 0xFFF] * p->sway >> 12;
        v.vz = gSinTable[((gFrameCount << 7) + 0x400) & 0xFFF] * p->sway >> 12;
        p->sway = stepTowards(p->sway, 0, 6);
    } else {
        v.vx = 0;
        v.vz = 0;
    }
    PushMatrix();
    gRelPos.vx = p->pos.vx - gCameraPos.vx;
    gRelPos.vy = p->pos.vy - gCameraPos.vy;
    gRelPos.vz = p->pos.vz - gCameraPos.vz;
    ApplyMatrix(&gViewMatrix, &gRelPos, &gTempVec);
    SetRotMatrix(&gViewMatrix);
    TransMatrix(&gTempMatrix, &gTempVec);
    SetTransMatrix(&gTempMatrix);
    RotTrans(&gZeroVec, &t0, &gGteFlag);
    RotTrans(&v, &t1, &gGteFlag);
    if ((gGteFlag & ~0x1FFF) || t0.vz < 8 || t1.vz < 8 || t0.vz < absInt(t0.vx)) {
        releaseMapObj(p->mapObj);
        PopMatrix();
        gCurTask->func = removeSelfTask;
        return;
    }
    gOtz = RotTransPers(&gZeroVec, (s32 *)&p0, &gGteP, &gGteFlag);
    RotTransPers(&v, (s32 *)&p1, &gGteP, &gGteFlag);
    dx = t1.vx - t0.vx;
    dy = t1.vy - t0.vy;
    len = SquareRoot0(dx * dx + dy * dy);
    if (len != 0 && gOtz >= 0x30 && gOtz <= 0x2000) {
        w = (dx << 13) / (len * gOtz);
        h = (dy << 13) / (len * gOtz);
        ((POLY_FT4 *)gNextRawFT4)->x3 = p0.vx - (h >> 1);
        ((POLY_FT4 *)gNextRawFT4)->y3 = w + p0.vy;
        ((POLY_FT4 *)gNextRawFT4)->x2 = p0.vx + (h >> 1);
        ((POLY_FT4 *)gNextRawFT4)->y2 = p0.vy - w;
        ((POLY_FT4 *)gNextRawFT4)->x0 = w + p1.vx + (h >> 1);
        ((POLY_FT4 *)gNextRawFT4)->y0 = h + p1.vy - w;
        ((POLY_FT4 *)gNextRawFT4)->x1 = w + p1.vx - (h >> 1);
        ((POLY_FT4 *)gNextRawFT4)->y1 = w + (h + p1.vy);
        tex = (Unk8005ECD0_Tex *)&gTexInfo[113];
        *(u32 *)&((POLY_FT4 *)gNextRawFT4)->u0 = tex->uv0;
        *(u32 *)&((POLY_FT4 *)gNextRawFT4)->u1 = tex->uv1;
        *(u16 *)&((POLY_FT4 *)gNextRawFT4)->u2 = tex->uv2;
        *(u16 *)&((POLY_FT4 *)gNextRawFT4)->u3 = tex->uv3;
        AddPrim(gCurOt + ((gOtz - 0x20) >> 3), gNextRawFT4++);
        x = dx * 58000 / (len * gOtz);
        y = dy * 58000 / (len * gOtz);
        u = (dx << 14) / (len * gOtz);
        t = (dy << 14) / (len * gOtz);
        p0.vx = x + p0.vx;
        p0.vy = y + p0.vy;
        p1.vx = x + p1.vx;
        p1.vy = y + p1.vy;
        p0.vx += -u - t;
        p0.vy += u - t;
        p1.vx += -u - t;
        p1.vy += u - t;
        ((POLY_FT4 *)gNextRawFT4)->x3 = p0.vx - t - u;
        ((POLY_FT4 *)gNextRawFT4)->y3 = u + p0.vy - t;
        ((POLY_FT4 *)gNextRawFT4)->x1 = u + p1.vx - t;
        ((POLY_FT4 *)gNextRawFT4)->y1 = u + (t + p1.vy);
        ((POLY_FT4 *)gNextRawFT4)->x2 = t + (p0.vx - u);
        ((POLY_FT4 *)gNextRawFT4)->y2 = p0.vy - t - u;
        ((POLY_FT4 *)gNextRawFT4)->x0 = t + (u + p1.vx);
        ((POLY_FT4 *)gNextRawFT4)->y0 = t + p1.vy - u;
        tex += 8;
        *(u32 *)&((POLY_FT4 *)gNextRawFT4)->u0 = tex->uv0;
        *(u32 *)&((POLY_FT4 *)gNextRawFT4)->u1 = tex->uv1;
        *(u16 *)&((POLY_FT4 *)gNextRawFT4)->u2 = tex->uv2;
        *(u16 *)&((POLY_FT4 *)gNextRawFT4)->u3 = tex->uv3;
        AddPrim(gCurOt + ((gOtz >> 3) - 4), gNextRawFT4++);
        p0.vx += t * 2;
        p0.vy -= u * 2;
        p1.vx += t * 2;
        p1.vy -= u * 2;
        ((POLY_FT4 *)gNextRawFT4)->x3 = p0.vx - t - u;
        ((POLY_FT4 *)gNextRawFT4)->y3 = u + p0.vy - t;
        ((POLY_FT4 *)gNextRawFT4)->x1 = u + p1.vx - t;
        ((POLY_FT4 *)gNextRawFT4)->y1 = u + (t + p1.vy);
        ((POLY_FT4 *)gNextRawFT4)->x2 = t + (p0.vx - u);
        ((POLY_FT4 *)gNextRawFT4)->y2 = p0.vy - t - u;
        ((POLY_FT4 *)gNextRawFT4)->x0 = t + (u + p1.vx);
        ((POLY_FT4 *)gNextRawFT4)->y0 = t + p1.vy - u;
        tex--;
        *(u32 *)&((POLY_FT4 *)gNextRawFT4)->u0 = tex->uv0;
        *(u32 *)&((POLY_FT4 *)gNextRawFT4)->u1 = tex->uv1;
        *(u16 *)&((POLY_FT4 *)gNextRawFT4)->u2 = tex->uv2;
        *(u16 *)&((POLY_FT4 *)gNextRawFT4)->u3 = tex->uv3;
        AddPrim(gCurOt + ((gOtz >> 3) - 4), gNextRawFT4++);
        p->fallTimer = stepTowards(p->fallTimer, 0, gFrameStep);
        p->hitTimer = stepTowards(p->hitTimer, 0, gFrameStep);
        if (p->fallTimer == 0) {
            collideWithCars(gOtz, p);
        } else {
            p->fallTimer--;
        }
        if (gPlayerCrashed != 0) {
            if (p->hitTimer != 0) {
                p->hitCount++;
                if (p->hitCount >= 4) {
                    p->fallTimer = 0x78;
                    p->sway = 0x200;
                } else {
                    p->sway = 0x20;
                }
            } else {
                p->hitCount = 0;
                p->sway = 0x20;
            }
            playSoundAtPos(50, &p->pos);
            playSoundAtPos(5, &p->pos);
            p->hitTimer = 12;
            if (p->confettiTimer == 0) {
                createConfetti(&p->pos);
                p->confettiTimer = 0x3C;
            }
        }
        if (p->confettiTimer != 0) {
            p->confettiTimer--;
        }
    }
    PopMatrix();
}

typedef struct {
    u8 pad0[4];
    u8 hasSpawner;
} Unk8005F694Src;

typedef struct {
    u8 pad0[8];
    s16 unk8;
    u8 padA[2];
    s16 unkC;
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
    u8 pad3A[2];
    s16 localVelZ;
    u8 pad3E[0x4A];
    s16 confettiTimer;
    u8 pad8A[4];
    s16 sway;
    u8 pad90[8];
    Unk8005F694Src *mapObj;
    u8 pad9C[0x1A];
    s16 hitCount;
    u8 hitTimer;
    u8 padB9[9];
    s16 fallTimer;
} Unk8005F694;

void postTask(void);

void createPost(s16 x, s16 z, Unk8005F694Src *src) {
    struct Task *t;
    Unk8005F694 *p;

    if (gOptions->detail >= 0x800) {
        t = createTaskAfter(gTaskPtrs1[3], postTask, 0xC4);
        if (t != NULL) {
            src->hasSpawner = 0;
            p = (Unk8005F694 *)t->vals;
            p->mapObj = src;
            p->pos.vx = (x << 9) + 0x100;
            p->pos.vz = (z << 9) + 0x100;
            p->pos.vy = (s16)getGroundHeight(&p->pos);
            p->rotY = 0;
            p->rotX = 0;
            p->rotZ = 0;
            p->sizeX = 0x1E000;
            p->sizeZ = 0x1E000;
            p->localVelX = 0;
            p->localVelZ = 0;
            p->unk8 = 0;
            p->unkC = 0;
            p->state = 4;
            p->confettiTimer = 0;
            p->sway = 0;
            p->fallTimer = 0;
            p->hitTimer = 0;
            p->hitCount = 0;
        }
    }
}

INCLUDE_DATA("asm/dh3/nonmatchings/game_5D3DC", gShardVerts);
