#include "common.h"
#include "pad_masks.h"
#include "packed_prim.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "task.h"
#include "dh3/game_29F84.h"
#include "dh3/game_3B178.h"
#include "dh3/game_types.h"
#include "dh3/game.h"
#include "dh3/engine/sound.h"
#include "dh3/engine/system.h"
#include "dh3/game_53BB8.h"
#include "dh3/game_5D3DC.h"
#include "dh3/game_6B424.h"
#include "dh3/game_6DE04.h"
#include "dh3/gfx/anim.h"
#include "dh3/gfx/flat_poly.h"
#include "dh3/gfx/matrix.h"
#include "dh3/gfx/mesh.h"
#include "dh3/gfx/transform.h"
#include "dh3/level/level_setup.h"
#include "dh3/ui/results.h"
#include "dh3/ui/text.h"

extern s16 gFirstTurboPickup;
extern SpawnerDef *gSpawners;
s32 SquareRoot0(s32 a);
extern s16 gIsSubway;
extern SVECTOR gTempPos;
void collideCarWallLines(Car *p);
extern s32 gFrameCount;
extern SVECTOR gZeroVec;
extern VECTOR gCameraPos;
extern MATRIX gViewMatrix;
extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);
s32 projectPoint(VECTOR *pos);
s16 drawModelAt(void *a, VECTOR *pos, s16 *rot);
s32 drawFlatMesh(FlatPrim *p, VECTOR *pos, SVECTOR *ang);
extern u16 gShadowTex;
void drawCarShadow(void *p);
void heliCameraTask(void);
void startCrashCamera(void);
extern VECTOR gTempVec2;
extern s16 gDrawView;
extern u16 gPlayerCameraYaw;
extern s16 gLoadedLevel;
void cameraInitTask(void);
s16 randRange(s32);
extern s16 gSinTable[];
extern s32 gFlipCount;
extern s16 gModelLight1;
extern s16 gModelLight2;
extern s32 gHeliModel;
extern s32 gRotorModel;
extern s16 gDebugView;
extern s16 gDebugTextY2;
extern u8 *gRawFT4Start;
extern void *gNextPrim;
extern s16 gBlastRadius;
extern u8 gSkyMidColor[];
extern char *getText(char *);
extern s16 drawText(s32 x, s32 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);
extern s32 GetRCnt(s32 spec);
void collideCarWalls(Car *p);
void collideCarGround(Car *p);
void saveCarCorners(Car *p);
void *getPackEntry(void *data, s16 i);
s16 updateSuspension(void);
void updateSiren(Car *p, s16 on);
extern s16 gTextOt;
extern s16 gScoreScreenOn;
extern volatile s32 gPadMapped[];
void playBigCrash(void *p);
void driveCar();
void getModelSize(s16 id, s32 *box);
extern s32 gOtz;
void shakePlayerCar(void);
typedef struct {
    u32 uv0;
    u32 uv1;
    u16 uv2;
    u16 uv3;
    u32 uv1b;
    u32 uv1c;
    u8 pad14[0x14];
} TexWords;
extern void SetPolyGT4(void *p);
s32 *convertModel(s32 *src, MeshFace *f, s32 tex);

typedef struct {
    VECTOR pos;
    SVECTOR rot;
    s16 height;
    s16 unk1A;
    s16 unk1C;
    s16 turnDelay;
    s16 targetRoll;
    u8 *mapObj;
    VECTOR from;
    VECTOR to;
    s16 progress;
    s16 offscreenTime;
} HoverObj;

void hoverObjTask(void) {
    HoverObj *o = (HoverObj *)gCurTask->vals;
    VECTOR v;

    v.vx = o->pos.vx;
    v.vy = o->pos.vy;
    v.vz = o->pos.vz;
    lerpVec3((s16 *)&o->from, (s16 *)&o->to, o->progress, (s16 *)&v);
    o->progress = stepTowards(o->progress, 0x1000, gFrameStep * 32);
    if (o->progress == 0x1000) {
        o->from.vx = o->to.vx;
        o->from.vy = o->to.vy;
        o->from.vz = o->to.vz;
        o->to.vx = o->pos.vx + (s16)randRange(0x1000) - 0x800;
        o->to.vz = o->pos.vz + (s16)randRange(0x1000) - 0x800;
        o->to.vy = (s16)getGroundHeight(&o->to);
        o->progress = 0;
    }
    v.vy += o->height + ((gSinTable[(gFrameCount << 4) & 0xFF0] * 0x80) >> 12);
    gModelLight1 = randRange(2);
    gModelLight2 = randRange(2);
    if ((s16)drawModelAt((void *)gCarModels[9], &v, (s16 *)&o->rot) == 0) {
        if (++o->offscreenTime >= 0x3D) {
            releaseMapObj(o->mapObj);
            removeCurrentTask();
            return;
        }
    } else {
        o->offscreenTime = 0;
    }
    if (distanceXZ32(&v, &gPlayerCar->pos) < 3000) {
        o->height = stepTowards(o->height, 0x5DC, gFrameStep * 64);
    } else {
        o->height = stepTowards(o->height, 0x200, gFrameStep * 8);
    }
    o->rot.vy += gFrameStep * 128;
    if (o->turnDelay-- < 0) {
        o->rot.vz = stepAngleTowards(o->rot.vz, o->targetRoll, gFrameStep * 8);
        if (o->rot.vz == o->targetRoll) {
            o->turnDelay = randRange(100) + 0x32;
            o->targetRoll += 0x800;
        }
    }
}

void hoverObjTask(void);

void createHoverObj(s16 x, s16 z, u8 *obj) {
    struct Task *t;
    HoverObj *p;

    gTempVec2.vx = (x << 9) + 0x100;
    gTempVec2.vz = (z << 9) + 0x100;
    t = createTaskAfter(gTaskPtrs1[3], hoverObjTask, 0x4C);
    if (t != NULL) {
        obj[4] = 0;
        p = (HoverObj *)t->vals;
        p->turnDelay = randRange(100) + 50;
        p->targetRoll = (s16)randRange(2) * 0x800;
        p->mapObj = obj;
        p->offscreenTime = 0;
        p->pos.vx = gTempVec2.vx;
        p->pos.vz = gTempVec2.vz;
        p->pos.vy = (s16)getGroundHeight(&p->pos);
        p->from.vx = p->pos.vx;
        p->from.vy = p->pos.vy;
        p->from.vz = p->pos.vz;
        p->to.vx = p->pos.vx;
        p->to.vy = p->pos.vy;
        p->to.vz = p->pos.vz;
        p->progress = 0;
        p->rot.vy = 0;
        p->rot.vx = 0;
        p->rot.vz = 0;
        p->height = 200;
        p->unk1A = 0;
        p->unk1C = randRange(0x40);
    }
}

void updateWobbleClamped(s16 *angle, s16 *speed) {
    s16 i;

    for (i = 0; i < 16; i++) {
        *angle += *speed;
        if (*angle > 0) {
            (*speed)--;
            if (*angle > 180) {
                *angle = 180;
            }
        } else {
            (*speed)++;
        }
        angle++;
        speed++;
    }
}

typedef struct {
    SVECTOR rot;
    SVECTOR top[16];
    SVECTOR bottom[16];
} Sky;

extern SVECTOR gSkyOffsets[];
extern s16 gLevelSkyHeights[];
extern s16 gCurLevel;
void skyTask(void);

void skyInitTask(void) {
    Sky *p = (Sky *)gCurTask->vals;
    SVECTOR uv[5] = {{0, 0, 0, 0}, {128, 0, 4, 0}, {0, 64, 16, 0}, {128, 64, 20, 0}, {0, 128, 32, 0}};
    s16 i;
    s16 j;

    gSkyOffsets[1].vy = gSkyOffsets[0].vy + gLevelSkyHeights[gCurLevel];
    p->rot.vx = 0;
    p->rot.vz = 0;
    i = 15;
    do {
        p->rot.vy = i << 8;
        setViewRotation(&p->rot, &gTempMatrix);
        ApplyMatrix(&gTempMatrix, &gSkyOffsets[0], &gTempVec);
        p->bottom[i].vx = gTempVec.vx;
        p->bottom[i].vy = gTempVec.vy;
        p->bottom[i].vz = gTempVec.vz;
        ApplyMatrix(&gTempMatrix, &gSkyOffsets[1], &gTempVec);
        p->top[i].vx = gTempVec.vx;
        p->top[i].vy = gTempVec.vy;
        p->top[i].vz = gTempVec.vz;
    } while (i--);
    gCurTask->func = skyTask;
    j = 0;
    do {
        gTexInfo[j + 512].u0 = uv[j].vx;
        gTexInfo[j + 512].v0 = uv[j].vy;
        gTexInfo[j + 512].u1 = uv[j].vx + 127;
        gTexInfo[j + 512].v1 = uv[j].vy;
        gTexInfo[j + 512].u1b = uv[j].vx + 127;
        gTexInfo[j + 512].v1b = uv[j].vy;
        gTexInfo[j + 512].u1c = uv[j].vx + 127;
        gTexInfo[j + 512].v1c = uv[j].vy;
        gTexInfo[j + 512].u2 = uv[j].vx;
        gTexInfo[j + 512].v2 = uv[j].vy + 31;
        gTexInfo[j + 512].u3 = uv[j].vx + 127;
        gTexInfo[j + 512].v3 = uv[j].vy + 31;
        gTexInfo[j + 512].clut = gTexInfo[uv[j].vz + 512].clut;
        j++;
    } while (j < 4);
}

INCLUDE_RODATA("asm/dh3/nonmatchings/game_3B178", D_80086CAC);

extern ColorPair gSkyColors[];

void updateSkyColors(u8 *top, u8 *bottom) {
    s16 t = gSkyBlend;

    top[0] = lerp12(gSkyColors[gSkyStage].r0, gSkyColors[gSkyStage + 1].r0, t);
    top[1] = lerp12(gSkyColors[gSkyStage].g0, gSkyColors[gSkyStage + 1].g0, t);
    top[2] = lerp12(gSkyColors[gSkyStage].b0, gSkyColors[gSkyStage + 1].b0, t);
    bottom[0] = lerp12(gSkyColors[gSkyStage].r1, gSkyColors[gSkyStage + 1].r1, t);
    bottom[1] = lerp12(gSkyColors[gSkyStage].g1, gSkyColors[gSkyStage + 1].g1, t);
    bottom[2] = lerp12(gSkyColors[gSkyStage].b1, gSkyColors[gSkyStage + 1].b1, t);
    gSkyBlend = stepTowards(gSkyBlend, 0x1000, gFrameStep);
}

typedef struct {
    SVECTOR rot;
    u8 pad8[0x200];
    SVECTOR v[2];
} SkyGradient;

extern u8 gSkyBottomColor[];
extern u8 gSkyTopColor[];
extern SVECTOR gSkyVerts[];
extern s16 gHorizonY;

void drawSkyGradient(void) {
    SkyGradient *d = (SkyGradient *)gCurTask->vals;
    POLY_G4 *prim = gNextPrim;
    DVECTOR a;
    DVECTOR b;
    s16 i;
    s32 first;
    s32 dx;

    updateSkyColors(gSkyTopColor, gSkyBottomColor);
    gSkyMidColor[0] = (gSkyTopColor[0] + gSkyBottomColor[0]) >> 1;
    gSkyMidColor[1] = (gSkyTopColor[1] + gSkyBottomColor[1]) >> 1;
    gSkyMidColor[2] = (gSkyTopColor[2] + gSkyBottomColor[2]) >> 1;
    d->rot.vy = gCameraRotY;
    setViewRotation(&d->rot, &gTempMatrix);
    i = 1;
    first = 0;
    do {
        ApplyMatrix(&gTempMatrix, &gSkyVerts[i + first], &gTempVec);
        d->v[i].vx = gTempVec.vx;
        d->v[i].vy = gTempVec.vy;
        d->v[i].vz = gTempVec.vz;
    } while (i--);
    TransMatrix(&gTempMatrix, &gZeroVec32);
    SetRotMatrix(&gViewMatrix);
    SetTransMatrix(&gTempMatrix);
    RotTransPers(&d->v[0], (s32 *)&a, &gGteP, &gGteFlag);
    RotTransPers(&d->v[1], (s32 *)&b, &gGteP, &gGteFlag);
    dx = b.vx - a.vx;
    if (ABS(dx) < 40) {
        prim->y1 = prim->y0 = gScreenHeight;
    } else {
        prim->y0 = -a.vx * (b.vy - a.vy) / dx + a.vy;
        prim->y1 = (gScreenWidth - a.vx) * (b.vy - a.vy) / (b.vx - a.vx) + a.vy;
    }
    prim->x0 = 0;
    prim->x1 = gScreenWidth;
    prim->x2 = 0;
    prim->y2 = 0;
    prim->x3 = gScreenWidth;
    prim->y3 = 0;
    gHorizonY = (prim->y1 + prim->y2) >> 1;
    gGteP = prim->y1 * 34;
    if (gGteP > 0x1000) {
        gGteP = 0x1000;
    }
    if (gGteP < 0) {
        gGteP = 0;
    }
    prim->r3 = lerp12(gSkyBottomColor[0], gSkyTopColor[0], gGteP);
    prim->g3 = lerp12(gSkyBottomColor[1], gSkyTopColor[1], gGteP);
    prim->b3 = lerp12(gSkyBottomColor[2], gSkyTopColor[2], gGteP);
    gGteP = prim->y0 * 34;
    if (gGteP > 0x1000) {
        gGteP = 0x1000;
    }
    if (gGteP < 0) {
        gGteP = 0;
    }
    prim->r2 = lerp12(gSkyBottomColor[0], gSkyTopColor[0], gGteP);
    prim->g2 = lerp12(gSkyBottomColor[1], gSkyTopColor[1], gGteP);
    prim->b2 = lerp12(gSkyBottomColor[2], gSkyTopColor[2], gGteP);
    prim->r1 = gSkyBottomColor[0];
    prim->g1 = gSkyBottomColor[1];
    prim->b1 = gSkyBottomColor[2];
    prim->r0 = gSkyBottomColor[0];
    prim->g0 = gSkyBottomColor[1];
    prim->b0 = gSkyBottomColor[2];
    SetPolyG4(prim);
    AddPrim(gCurOt + 0x3FF, prim++);
    gNextPrim = prim;
}

typedef struct {
    u32 uv0;
    u32 uv1;
    u16 uv2;
    u16 uv3;
    u8 padC[0x1C];
} SkyTex;

extern s16 gCurLevel;
void drawSkyGradient(void);

void skyTask(void) {
    Sky *d = (Sky *)gCurTask->vals;
    PackedFT4 *prim;
    PackedFT4 *start;
    s16 i;
    s16 k;

    if ((u32)((u8 *)gNextPrim - gPrimStart) > 0xD733) {
        return;
    }
    drawSkyGradient();
    if (gIsSubway != 0) {
        return;
    }
    i = 4;
    prim = gNextPrim;
    k = ((gCameraRotY - 500) & 0xFFF) >> 8;
    start = prim;
    do {
        RotTransPers4(&d->top[k], &d->top[(k + 1) & 0xF], &d->bottom[(k + 1) & 0xF], &d->bottom[k], &prim->xy1, &prim->xy0, &prim->xy2, &prim->xy3, &gGteP, &gGteFlag);
        *(u32 *)&start->uv0 = ((SkyTex *)gTexInfo)[512].uv0;
        *(u32 *)&start->uv1 = ((SkyTex *)gTexInfo)[512].uv1;
        *(u16 *)&start->uv2 = ((SkyTex *)gTexInfo)[512].uv2;
        *(u16 *)&start->uv3 = ((SkyTex *)gTexInfo)[512].uv3;
        SetPolyFT4(prim);
        SetShadeTex(prim, 1);
        k = (k + 1) % 16;
        AddPrim(gCurOt + 0x3FE, start++);
        prim++;
    } while (i--);
    gNextPrim = prim;
    if (gCurLevel == 1 || gCurLevel == 4 || gOptions->secretLevel != 0) {
        cloudsTask();
    }
}

extern s16 gHorizonY;

void cloudsTask(void) {
    s16 scroll = (u32)((-gCameraRotY & 0xFFF) * 5) >> 4;
    s16 off = scroll % 160;
    POLY_GT4 *start = (POLY_GT4 *)gNextPrim;
    POLY_GT4 *prim;
    s16 i;
    u32 *tex;

    if ((u32)((u8 *)start - gPrimStart) > 0xD6C7) {
        return;
    }
    prim = start;
    i = 2;
    do {
        prim->x2 = prim->x0 = i * 160 - off;
        prim->x3 = prim->x1 = (i + 1) * 160 - off;
        prim->y0 = prim->y1 = 0;
        prim->y2 = prim->y3 = gHorizonY + 0x50;
        tex = (u32 *)&gTexInfo[632];
        *(u32 *)&prim->u0 = tex[0];
        *(u32 *)&prim->u1 = ((TexWords *)gTexInfo)[632].uv1b;
        *(u16 *)&prim->u2 = ((TexWords *)gTexInfo)[632].uv2;
        *(u16 *)&prim->u3 = ((TexWords *)gTexInfo)[632].uv3;
        prim->u2 = prim->u0 = 0;
        prim->u3 = prim->u1 = 0x3F;
        prim->v1 = prim->v0 = 0xC0;
        prim->v3 = prim->v2 = 0xFF;
        prim->r0 = 0x64;
        prim->g0 = 0x64;
        prim->b0 = 0x64;
        prim->r1 = 0x64;
        prim->g1 = 0x64;
        prim->b1 = 0x64;
        prim->r2 = 0;
        prim->g2 = 0;
        prim->b2 = 0;
        prim->r3 = 0;
        prim->g3 = 0;
        prim->b3 = 0;
        SetPolyGT4(start);
        SetSemiTrans(start, 1);
        AddPrim(gCurOt + 1022, prim++);
        start++;
    } while (i--);
    scroll = (u32)((-gCameraRotY & 0xFFF) * 5) >> 4;
    off = abs(scroll + gFrameCount / 4) % 160;
    prim = start;
    i = 2;
    do {
        prim->x2 = prim->x0 = i * 160 - off;
        prim->x3 = prim->x1 = (i + 1) * 160 - off;
        prim->y0 = prim->y1 = 0;
        prim->y2 = prim->y3 = gHorizonY + 0x5A;
        tex = (u32 *)&gTexInfo[632];
        *(u32 *)&prim->u0 = tex[0];
        *(u32 *)&prim->u1 = ((TexWords *)gTexInfo)[632].uv1c;
        *(u16 *)&prim->u2 = ((TexWords *)gTexInfo)[632].uv2;
        *(u16 *)&prim->u3 = ((TexWords *)gTexInfo)[632].uv3;
        prim->u2 = prim->u0 = 0;
        prim->u3 = prim->u1 = 0x3F;
        prim->v3 = prim->v2 = 0xC0;
        prim->v1 = prim->v0 = 0xFF;
        prim->r0 = 0x3C;
        prim->g0 = 0x3C;
        prim->b0 = 0x3C;
        prim->r1 = 0x3C;
        prim->g1 = 0x3C;
        prim->b1 = 0x3C;
        prim->r2 = 0;
        prim->g2 = 0;
        prim->b2 = 0;
        prim->r3 = 0;
        prim->g3 = 0;
        prim->b3 = 0;
        SetPolyGT4(start);
        SetSemiTrans(start, 1);
        AddPrim(gCurOt + 1022, prim++);
        start++;
    } while (i--);
    gNextPrim = (void *)start;
}

s32 isHitByPlayer(Citizen *obj) {
    return -(distanceXZ32(&gPlayerCar->pos, &obj->pos) < 350);
}

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
    u8 pad20[0x83];
    u8 kind;
} Sinkable;

void sinkInWater(Sinkable *obj) {
    if ((getMapCell(&obj->pos) >> 12) == 15 && obj->kind != 5) {
        obj->kind = 5;
        obj->pos.vy -= 0x40;
    }
}

void playCitizenHitSpeech(void) {
    if ((s16)randRange(2)) {
        if (randRange(13) & 2) {
            gSpeechRight = randRange(2) + 0x30;
        } else {
            gSpeechLocked = randRange(2) + 0x2E;
        }
    }
}

struct TaskData;

void citizenFlyTask(void);
void initAnim();
void setAnim();

void createThrownCitizen(VECTOR *pos) {
    struct Task *t = (struct Task *)createTask(citizenFlyTask, 0x31, 0xD0);
    Citizen *p;

    if (t == NULL) {
        return;
    }
    p = (Citizen *)t->vals;
    p->spawner = -1;
    p->owner = 0;
    p->pos.vx = (s16)randRange(0x100) + pos->vx - 0x80;
    p->groundY = p->pos.vz = (s16)randRange(0x100) + pos->vz - 0x80;
    p->pos.vy = (s16)getGroundHeight(&p->pos);
    p->rot.vx = 0;
    p->rot.vz = 0;
    p->home.vx = p->pos.vx;
    p->home.vy = p->pos.vy;
    p->home.vz = p->pos.vz;
    p->rot.vy = randRange(0x1000);
    p->offscreenTime = 0;
    initAnim(p->anim);
    setAnimLook(p->anim, 0);
    if (gSaveData->gore != 0) {
        p->bodyType = 4;
    }
    p->flingX = randRange(0x80) - 0x40;
    p->flingZ = randRange(0x80) - 0x40;
    p->flingY = randRange(0x10) + 0x20;
    setAnim(p->anim, (s16)randRange(3) + 6, 0, 0x54, 2);
    p->blasted = -1;
    p->timer = 30;
}

s16 checkCitizenBlast(void *obj) {
    Citizen *p = obj;
    s32 dx;
    s32 dz;
    s32 d;

    if (gBlastRadius != 0 && distanceXZ32(&p->pos, &gBlastPos) < gBlastRadius) {
        setAnim(p->anim, (s16)randRange(3) + 6, 0, 0x54, 2);
        dx = p->pos.vx - gBlastPos.vx;
        dz = p->pos.vz - gBlastPos.vz;
        d = SquareRoot0(dx * dx + dz * dz);
        if (d != 0) {
            dx = -(dx * (s16)randRange(20)) / d;
            dz = -(dz * (s16)randRange(20)) / d;
            if (dx > 20) {
                dx = 20;
            }
            if (dz > 20) {
                dz = 20;
            }
            if (dx < -20) {
                dx = -20;
            }
            if (dz < -20) {
                dz = -20;
            }
        } else {
            dx = 0;
            dz = 0;
        }
        if (gSaveData->gore != 0) {
            p->bodyType = 4;
            p->flingY = randRange(16) + 0x30;
        } else {
            p->flingY = 8;
        }
        p->flingX = dx;
        p->flingZ = dz;
        p->blasted = -1;
        p->timer = 0x1E;
        return -1;
    }
    if (gBlastWaveRadius != 0 && distanceXZ32(&p->pos, &gCameraPos) > gBlastWaveRadius) {
        setAnim(p->anim, (s16)randRange(3) + 6, 0, 0x54, 2);
        p->flingX = gBlastFling.vx;
        p->flingZ = gBlastFling.vz;
        p->flingY = randRange(16) + 0x30;
        p->blasted = -1;
        p->timer = 0x1E;
        return -1;
    }
    return 0;
}

s32 moveCitizenOnGround();
s32 checkCitizenScared();
s16 checkCitizenBlast(void *p);
void startCitizenFlee(void);
void citizenHitTask(void);
void citizenWanderTask(void);
void citizenLookAsideTask();

void citizenIdleTask(void) {
    Citizen *p = (Citizen *)gCurTask->vals;

    p->rot.vy = stepAngleTowards(p->rot.vy, (s16)angleXZ32(&p->pos, &gPlayerCar->pos), 0x80);
    if (advanceAnim(p->anim)) {
        if (p->blasted != 0) {
            setAnim(p->anim, (s16)randRange(2) + 9, 0, 0x54, 8);
            p->animFlags = 0;
            p->timer = 0x14;
            gCurTask->func = citizenWanderTask;
        } else {
            citizenLookAsideTask();
        }
    }
    if ((s16)drawCharacter(&p->pos, &p->rot, 0x1000, 0x280, p->anim) < 4) {
        if (p->offscreenTime++ >= 0x1F) {
            releaseMapObj(p->owner);
            setSpawnerObj(p->spawner, p->spawnerObj);
            gCitizenCount--;
            removeCurrentTask();
            return;
        }
    } else {
        p->offscreenTime = 0;
        gCurTask->offscreenTime = 0;
    }
    if ((s16)isHitByPlayer(p)) {
        gCitizensHit++;
        gCurTask->func = citizenHitTask;
        citizenHitTask();
        return;
    }
    moveCitizenOnGround(p);
    if ((s16)checkCitizenScared(p)) {
        gCurTask->func = startCitizenFlee;
    }
    if ((s16)checkCitizenBlast(p)) {
        gCurTask->func = citizenFlyTask;
    }
    sinkInWater((void *)p);
}

void citizenWanderTask(void) {
    Citizen *p = (Citizen *)gCurTask->vals;
    SVECTOR step = {0, 0, -8, 0};
    s16 h;

    if (distanceXZ32(&gCameraPos, &p->pos) > 0x2000) {
        releaseMapObj(p->owner);
        setSpawnerObj(p->spawner, p->spawnerObj);
        gCitizenCount--;
        removeCurrentTask();
        return;
    }
    p->rot.vy = stepAngleTowards(p->rot.vy, p->targetYaw, 0x40);
    if (p->timer-- < 0) {
        p->targetYaw = randRange(0x1000);
        p->timer = 0x14;
        if ((s16)randRange(3) == 0) {
            setAnim(p->anim, (s16)randRange(4) + 0xB, 0, 0x54, 8);
            gCurTask->func = citizenIdleTask;
        }
    }
    transformPoint32(&p->rot, &step, &p->pos, &gTempVec2);
    h = getGroundHeight(&p->pos);
    if (h - p->pos.vy > 0x40) {
        citizenLookAsideTask(p, h);
        return;
    }
    p->pos.vx = gTempVec2.vx;
    p->pos.vz = gTempVec2.vz;
    p->pos.vy = h;
    moveCitizenOnGround(p);
    advanceAnim(p->anim);
    if ((s16)drawCharacter(&p->pos, &p->rot, 0x1000, 0x280, p->anim) < 4) {
        if (p->offscreenTime++ >= 0x1F) {
            releaseMapObj(p->owner);
            setSpawnerObj(p->spawner, p->spawnerObj);
            gCitizenCount--;
            removeCurrentTask();
            return;
        }
    } else {
        p->offscreenTime = 0;
        gCurTask->offscreenTime = 0;
    }
    if ((s16)isHitByPlayer(p)) {
        gCitizensHit++;
        gCurTask->func = citizenHitTask;
        citizenHitTask();
        return;
    }
    if ((s16)checkCitizenScared(p)) {
        gCurTask->func = startCitizenFlee;
    }
    if ((s16)checkCitizenBlast(p)) {
        gCurTask->func = citizenFlyTask;
    }
    sinkInWater((void *)p);
}

s32 moveCitizenOnGround(Citizen *o);
s16 drawCharacter(VECTOR *v, SVECTOR *rot, int a, int b, void *obj);
void citizenCrossTask();

void citizenTurnTask(void) {
    Citizen *o = (Citizen *)gCurTask->vals;
    SVECTOR step = {0, 0, -4, 0};

    o->rot.vy = stepAngleTowards(o->rot.vy, o->targetYaw, 0x40);
    o->timer = 0x50;
    transformPoint32(&o->rot, &step, &o->pos, &o->pos);
    o->pos.vy = (s16)getGroundHeight(&o->pos);
    moveCitizenOnGround(o);
    advanceAnim(o->anim);
    drawCharacter(&o->pos, &o->rot, 0x1000, 0x280, o->anim);
    if ((s16)isHitByPlayer(o)) {
        gCitizensHit++;
        gCurTask->func = citizenHitTask;
        citizenHitTask();
        return;
    }
    if (o->rot.vy == o->targetYaw) {
        gCurTask->func = citizenCrossTask;
    }
    if ((s16)checkCitizenScared(o)) {
        gCurTask->func = startCitizenFlee;
    }
    if ((s16)checkCitizenBlast(o)) {
        gCurTask->func = citizenFlyTask;
    }
}

void citizenCrossTask(void) {
    Citizen *p = (Citizen *)gCurTask->vals;
    SVECTOR probe = {0, 0, -0xC8, 0};
    SVECTOR step = {0, 0, -0xC, 0};
    s32 t;

    if ((s16)drawCharacter(&p->pos, &p->rot, 0x1000, 0x280, p->anim) < 4) {
        if (p->offscreenTime++ >= 0x1F) {
            releaseMapObj(p->owner);
            setSpawnerObj(p->spawner, p->spawnerObj);
            gCitizenCount--;
            removeCurrentTask();
            return;
        }
    } else {
        p->offscreenTime = 0;
        if (distanceXZ32(&gPlayerCar->pos, &p->pos) < 0x258 && absInt(((s16)(angleXZ32(&p->pos, &gPlayerCar->pos) - p->rot.vy) << 20) >> 20) < 0x2BC) {
            setAnim(p->anim, (s16)randRange(4) + 0xB, 0, 0x54, 8);
            gCurTask->func = citizenIdleTask;
            return;
        }
    }
    if ((s16)isHitByPlayer(p)) {
        gCitizensHit++;
        gCurTask->func = citizenHitTask;
        citizenHitTask();
        return;
    }
    t = getMapCell(&p->pos) >> 12;
    if (t != 0xE) {
        p->timer = 0;
    } else {
        transformPoint32(&p->rot, &probe, &p->pos, &gTempVec2);
        if ((getMapCell(&gTempVec2) >> 12) != t) {
            if ((s16)randRange(2)) {
                p->targetYaw = (p->rot.vy + 0x400) & 0xFFF;
            } else {
                p->targetYaw = (p->rot.vy - 0x400) & 0xFFF;
            }
            transformPoint32((SVECTOR *)&p->targetRot, &probe, &p->pos, &gTempVec2);
            if ((getMapCell(&gTempVec2) >> 12) != 0xE) {
                p->targetYaw = (p->targetYaw + 0x800) & 0xFFF;
            }
            gCurTask->func = citizenTurnTask;
        }
    }
    transformPoint32(&p->rot, &step, &p->pos, &gTempVec2);
    p->pos.vx = gTempVec2.vx;
    p->pos.vz = gTempVec2.vz;
    p->pos.vy = (s16)getGroundHeight(&p->pos);
    if ((s16)moveCitizenOnGround(p)) {
        citizenLookAsideTask();
        return;
    }
    advanceAnim(p->anim);
    if (p->crossTime != 0 && --p->crossTime == 0) {
        citizenLookAsideTask();
    }
    if ((s16)checkCitizenScared(p)) {
        gCurTask->func = startCitizenFlee;
    }
    if ((s16)checkCitizenBlast(p)) {
        gCurTask->func = citizenFlyTask;
    }
}

void setCitizenSize(Citizen *p) {
    p->size = 0x32000;
    p->unk30 = 0x32000;
    p->localVelX = 0;
    p->localVelZ = 0;
    p->unkC = 0;
    p->state = 0;
}

void citizenInitTask(void) {
    Citizen *p = (Citizen *)gCurTask->vals;

    p->rot.vx = 0;
    p->rot.vy = randRange(0x1000) & 0xC00;
    p->rot.vz = 0;
    p->timer = 20;
    p->blasted = 0;
    p->carriesItems = 0;
    if ((s16)randRange(0x24) <= 0) {
        p->crossTime = randRange(10) + 1;
    } else {
        p->crossTime = 0;
    }
    p->offscreenTime = 0;
    initAnim(p->anim);
    setAnim(p->anim, 4, 0, 0x54, 4);
    setAnim(p->anim, (s16)randRange(2) + 1, 0, 0x54, 4);
    setCitizenSize(p);
    p->groundY = getGroundHeight(&p->pos);
    gCurTask->func = citizenCrossTask;
}

typedef struct {
    u8 pad0[8];
    u16 unk8;
} CitizenCell;

typedef struct {
    u8 pad0[4];
    u8 hasSpawner;
} CitizenSrc;

extern u16 gMapOriginX[];
extern u16 gMapOriginZ;
extern u16 gRoadCellsWidth;
extern s32 gRandSeed;
extern CitizenCell *gRoadCells;

void createRoadCitizen(s32 x, s32 z, CitizenSrc *src) {
    struct Task *t;
    Citizen *o;
    s16 gx;
    s16 gz;
    s32 f;

    f = (u16)gRandSeed & 0x1FF;
    gx = ((x - gMapOriginX[0]) << 9) + f;
    gz = ((z - gMapOriginZ) << 9) + f;
    if ((gRoadCells[(gx >> 8) + (gMapOriginX[0] << 1) + gRoadCellsWidth * ((gz >> 8) + (gMapOriginZ << 1))].unk8 & 0xF000) == 0x1000) {
        t = (struct Task *)createTask(citizenInitTask, 0x31, 0xD0);
        if (t != NULL) {
            o = (Citizen *)t->vals;
            o->owner = (u8 *)src;
            o->pos.vx = gx;
            o->pos.vz = gz;
            o->pos.vy = (s16)getGroundHeight(&o->pos) + 0x80;
            o->home.vx = o->pos.vx;
            o->home.vy = o->pos.vy;
            o->home.vz = o->pos.vz;
            src->hasSpawner = 0;
            o->spawner = -1;
            setCitizenSize(o);
        }
    }
}

void citizenLandTask(void) {
    Citizen *p = (Citizen *)gCurTask->vals;

    p->pos.vx += p->flingX;
    p->pos.vz += p->flingZ;
    p->flingX = stepTowards(p->flingX, 0, 8);
    p->flingZ = stepTowards(p->flingZ, 0, 8);
    p->pos.vy = (s16)getGroundHeight(&p->pos);
    moveCitizenOnGround(p);
    if ((s16)drawCharacter(&p->pos, &p->rot, 0x1000, 0x280, p->anim) < 4) {
        if (p->offscreenTime++ >= 0x1F) {
            releaseMapObj(p->owner);
            setSpawnerObj(p->spawner, p->spawnerObj);
            gCitizenCount--;
            removeCurrentTask();
            return;
        }
    } else {
        p->offscreenTime = 0;
    }
    if (distanceXZ32(&gPlayerCar->pos, &p->pos) < 0xC8) {
        gPlayerCar->pitch = 0x1400;
        gPlayerCar->roll = 0x1400;
    }
    advanceAnim(p->anim);
    p->timer += gFrameStep;
    if (p->timer >= 0x1F) {
        setAnim(p->anim, (s16)randRange(2) + 9, 0, 0x54, 0x10);
        p->animFlags = 0;
        p->timer = 0x14;
        gCurTask->func = citizenWanderTask;
    }
    if ((s16)checkCitizenBlast(p)) {
        gCurTask->func = citizenFlyTask;
    }
    sinkInWater((void *)p);
}

void citizenLandTask(void);

void citizenFlyTask(void) {
    Citizen *p = (Citizen *)gCurTask->vals;
    s32 y;

    p->pos.vx += p->flingX * gFrameStep;
    p->pos.vz += p->flingZ * gFrameStep;
    p->pos.vy += p->flingY * gFrameStep;
    if (distanceXZ32(&gCameraPos, &p->pos) > 0x2000) {
        releaseMapObj(p->owner);
        setSpawnerObj(p->spawner, p->spawnerObj);
        gCitizenCount--;
        removeCurrentTask();
        return;
    }
    y = (u16)p->pos.vy;
    moveCitizenOnGround(p);
    p->pos.vy = (s16)y;
    if (p->flingY >= -0xC7) {
        p->flingY -= gFrameStep * 2;
    }
    if (p->timer-- < 0 && p->pos.vy - (s16)y < 100 && (s16)isHitByPlayer(p)) {
        gCurTask->func = citizenHitTask;
        citizenHitTask();
        return;
    }
    y = getGroundHeight(&p->pos);
    drawCharacter(&p->pos, &p->rot, 0x1000, 0x280, p->anim);
    if (p->pos.vy < (s16)y) {
        if ((s16)y - p->groundY > 0x40) {
            p->pos.vx -= p->flingX * 2;
            p->pos.vz -= p->flingZ * 2;
        }
        p->flingX = 0;
        p->flingY = 0;
        p->flingZ = 0;
        p->pos.vy = (s16)getGroundHeight(&p->pos);
        p->timer = 0;
        p->offscreenTime = 0;
        gCurTask->func = citizenLandTask;
    }
    advanceAnim(p->anim);
}

void createScatter(VECTOR *pos);
void playCitizenHitSpeech(void);

void citizenHitTask(void) {
    Citizen *p = (Citizen *)gCurTask->vals;
    s32 dx;
    s32 dz;
    s32 d;
    s16 k;
    s32 a;

    playFadingSoundFrom((s16)randRange(3), &p->pos, (s16)randRange(8) + 4);
    playFadingSoundFrom(5, &p->pos, 0x20);
    addPendingScore(-1000);
    playCitizenHitSpeech();
    a = ((s16)(angleXZ32(&p->pos, &gPlayerCar->pos) - (u16)gPlayerCar->rot.vy) << 20) >> 20;
    if ((s16)(a < 0 ? -a : a) < 0x200) {
        if (gPlayerCar->externalView != 0) {
            k = lerp12(0, 0xF, gSaveData->gore);
            if (k != 0) {
                createBloodTracks(gTaskPtrs1[3], k);
            }
        } else {
            createWindscreenBlood();
        }
    }
    if (p->carriesItems != 0) {
        createScatter(&p->pos);
        p->carriesItems = 0;
    }
    if (p->bodyType == 5) {
        p->bodyType = 0;
    }
    p->timer = 4;
    setAnim(p->anim, (s16)randRange(3) + 6, 0, 0x54, 2);
    p->animFlags = 1;
    dx = p->pos.vx - gPlayerCar->pos.vx;
    dz = p->pos.vz - gPlayerCar->pos.vz;
    d = SquareRoot0(dx * dx + dz * dz);
    dx = dx * (s16)randRange(20) / d;
    dz = dz * (s16)randRange(20) / d;
    p->flingX = (((gPlayerCar->vel.vx >> 5) * 375) >> 8) + dx;
    p->flingZ = (((gPlayerCar->vel.vz >> 5) * 375) >> 8) + dz;
    p->flingY = randRange(0x20) + 8;
    gPlayerCar->pitch = 0x1400;
    gPlayerCar->roll = 0xA00;
    gPlayerCar->vel.vx = (gPlayerCar->vel.vx * 225) >> 8;
    gPlayerCar->vel.vz = (gPlayerCar->vel.vz * 225) >> 8;
    shakePlayerCar();
    p->blasted = -1;
    gCurTask->func = citizenFlyTask;
    citizenFlyTask();
}

void citizenStepAsideTask(void) {
    Citizen *p = (Citizen *)gCurTask->vals;
    SVECTOR step = {0, 0, -0x18, 0};

    if ((getMapCell(&p->pos) >> 12) == 0xE) {
        if (p->crossTime != 0) {
            gCurTask->func = citizenCrossTask;
            p->targetYaw = p->rot.vy + 0x400 + (s16)randRange(2) * 0x800;
            p->crossTime = 0;
            setAnim(p->anim, (s16)randRange(2) + 1, 0, 0x54, 4);
        }
    } else {
        p->crossTime = -1;
    }
    p->pos.vy = (s16)getGroundHeight(&p->pos);
    p->rot.vy = stepAngleTowards(p->rot.vy, p->targetYaw, 0xA0);
    advanceAnim(p->anim);
    transformPoint32(&p->rot, &step, &p->pos, &p->pos);
    moveCitizenOnGround(p);
    if ((s16)drawCharacter(&p->pos, &p->rot, 0x1000, 0x280, p->anim) < 4) {
        if (p->offscreenTime++ >= 0x1F) {
            releaseMapObj(p->owner);
            setSpawnerObj(p->spawner, p->spawnerObj);
            gCitizenCount--;
            removeCurrentTask();
            return;
        }
    } else {
        p->offscreenTime = 0;
        gCurTask->offscreenTime = 0;
    }
    if ((s16)isHitByPlayer(p)) {
        gCitizensHit++;
        gCurTask->func = citizenHitTask;
        citizenHitTask();
        return;
    }
    if ((s16)checkCitizenScared(p)) {
        gCurTask->func = startCitizenFlee;
    }
    if ((s16)checkCitizenBlast(p)) {
        gCurTask->func = citizenFlyTask;
    }
}

s32 checkCitizenScared(Citizen *p) {
    s32 a;
    s32 r;

    if (!(gPadMasks.l1 & gPadMapped[0]) && !(gPadMasks.r1 & gPadMapped[0])) {
        return 0;
    }
    if ((s16)randRange(5) != 0) {
        return 0;
    }
    if (distanceXZ32(&p->pos, &gPlayerCar->pos) < 0x17D1) {
        a = angleXZ32(&p->pos, &gPlayerCar->pos);
        r = (u16)gPlayerCar->rot.vy;
        if (((a - r) << 20) < 0) {
            p->targetYaw = r + 0x600;
        } else {
            p->targetYaw = r - 0x600;
        }
        p->avoidDir = (((u16)p->rot.vy - (u16)p->targetYaw) << 20) >> 20;
        return -1;
    }
    return 0;
}

s32 moveCitizenOnGround(Citizen *o) {
    Citizen *p = o;
    s16 h, h2, d;

    h = getGroundHeight(&p->pos);
    h2 = getGroundHeight(&p->home);
    d = h - h2;
    if (h > 3000 || d > 0x80) {
        p->pos.vx = p->home.vx;
        p->pos.vy = p->home.vy;
        p->pos.vz = p->home.vz;
        p->pos.vy = h2;
        return -1;
    }
    p->pos.vy = h;
    p->home.vx = p->pos.vx;
    p->home.vy = p->pos.vy;
    p->home.vz = p->pos.vz;
    return 0;
}

void citizenFleeTask(void) {
    Citizen *o = (Citizen *)gCurTask->vals;
    SVECTOR step = {0, 0, -0x3C, 0};
    SVECTOR probe = {0, 0, -512};

    o->rot.vy = stepAngleTowards(o->rot.vy, o->targetYaw, 0x200);
    advanceAnim(o->anim);
    transformPoint32(&o->rot, &probe, &o->pos, &gTempVec2);
    if ((s16)moveCitizenOnGround(o)) {
        if (o->avoidDir > 0) {
            o->targetYaw -= 0x200;
        } else {
            o->targetYaw += 0x200;
        }
    } else {
        transformPoint32(&o->rot, &step, &o->pos, &o->pos);
        checkCitizenScared(o);
    }
    if ((s16)drawCharacter(&o->pos, &o->rot, 0x1000, 0x280, o->anim) < 4) {
        if (o->offscreenTime++ >= 0x1F) {
            releaseMapObj(o->owner);
            setSpawnerObj(o->spawner, o->spawnerObj);
            gCitizenCount--;
            removeCurrentTask();
            return;
        }
    } else {
        o->offscreenTime = 0;
        gCurTask->offscreenTime = 0;
    }
    if ((s16)isHitByPlayer(o)) {
        gCitizensHit++;
        gCurTask->func = citizenHitTask;
        citizenHitTask();
    }
}

CVECTOR gCitizenColor = {255, 0, 0, 0};

void citizenFleeTask(void);

void startCitizenFlee(void) {
    setAnim((u8 *)gCurTask->vals + 0x78, 0, 0, 0x78, 4);
    gCurTask->func = citizenFleeTask;
    citizenFleeTask();
}

void citizenTurnTask(void);
void citizenStepAsideTask(void);

void citizenLookAsideTask() {
    Citizen *p = (Citizen *)gCurTask->vals;
    CVECTOR col = gCitizenColor;
    s16 d;

    p->targetYaw = -1;
    for (d = 0x100; d < 0x800; d += 0x100) {
        gTempVec2.vx = p->pos.vx + d;
        gTempVec2.vz = p->pos.vz;
        if (gWalkableCells[getMapCell(&gTempVec2) >> 12]) {
            p->targetYaw = 0x400;
            break;
        }
        gTempVec2.vx = p->pos.vx - d;
        gTempVec2.vz = p->pos.vz;
        if (gWalkableCells[getMapCell(&gTempVec2) >> 12]) {
            p->targetYaw = 0xC00;
            break;
        }
        gTempVec2.vx = p->pos.vx;
        gTempVec2.vz = p->pos.vz - d;
        if (gWalkableCells[getMapCell(&gTempVec2) >> 12]) {
            p->targetYaw = 0;
            break;
        }
        gTempVec2.vx = p->pos.vx;
        gTempVec2.vz = p->pos.vz + d;
        if (gWalkableCells[getMapCell(&gTempVec2) >> 12]) {
            p->targetYaw = 0x800;
            break;
        }
    }
    if (p->targetYaw == -1) {
        return;
    }
    setAnim(p->anim, 0, 0, 0x54, 4);
    p->crossTime = 0;
    if (distanceXZ32(&gPlayerCar->pos, &p->pos) < 0x400 && absInt(((s16)(angleXZ32(&p->pos, &gPlayerCar->pos) - p->targetYaw) << 20) >> 20) < 0x2BC) {
        p->targetYaw = (p->rot.vy + 0x800) & 0xFFF;
        setAnim(p->anim, (s16)randRange(2) + 1, 0, 0x54, 4);
        gCurTask->func = citizenTurnTask;
        return;
    }
    gCurTask->func = citizenStepAsideTask;
}

void standingCitizenTask(void) {
    Citizen *o = (Citizen *)gCurTask->vals;
    s32 d = distanceXZ32((VECTOR *)((u8 *)gPlayerCar + 0x10), &o->pos);
    CVECTOR c = gCitizenColor;

    if ((s16)isHitByPlayer(o)) {
        gCurTask->func = citizenHitTask;
        citizenHitTask();
        return;
    }
    if (d < 0x400) {
        gCurTask->func = citizenLookAsideTask;
    }
    advanceAnim(o->anim);
    if ((s16)drawCharacter(&o->pos, &o->rot, 0x1000, 0x280, o->anim) < 4) {
        if (o->offscreenTime++ > 20) {
            removeCurrentTask();
            return;
        }
    } else {
        o->offscreenTime = 0;
    }
    if ((s16)checkCitizenScared(o)) {
        gCurTask->func = startCitizenFlee;
    }
    if ((s16)checkCitizenBlast(o)) {
        gCurTask->func = citizenFlyTask;
    }
}

typedef struct {
    s16 v[4];
} PosedPos;

void standingCitizenTask(void);

void createStandingCitizen(VECTOR *src) {
    PosedPos v = {{0, 0, 128, 0}};
    struct Task *t;
    Citizen *o;

    t = (struct Task *)createTask(standingCitizenTask, 0x31, 0xD0);
    if (t == NULL) {
        return;
    }
    o = (Citizen *)t->vals;
    o->spawner = -1;
    o->owner = 0;
    o->pos.vx = src->vx;
    o->pos.vz = src->vz;
    o->pos.vy = (s16)getGroundHeight(&o->pos);
    o->rot.vx = 0;
    o->rot.vz = 0;
    o->rot.vy = 0x800;
    o->carriesItems = 0;
    o->home.vx = o->pos.vx;
    o->home.vy = o->pos.vy;
    o->home.vz = o->pos.vz;
    transformPoint32(&o->rot, (SVECTOR *)&v, &o->pos, &o->pos);
    o->offscreenTime = 0;
    initAnim(o->anim);
    setRandomLook(o->anim);
    o->headTex = gLooks[(s16)randRange(16)].headTex * 40;
    setAnim(o->anim, 15, 0, 0x54, 4);
}

void idleCitizenTask(void) {
    Citizen *o = (Citizen *)gCurTask->vals;
    s32 dist;
    CVECTOR col;

    dist = distanceXZ32(&gPlayerCar->pos, &o->pos);
    col = gCitizenColor;
    if ((s16)isHitByPlayer(o)) {
        gCitizensHit++;
        gCurTask->func = citizenHitTask;
        citizenHitTask();
        return;
    }
    if (advanceAnim(o->anim)) {
        if (dist < 0x200) {
            setAnim(o->anim, 5, 0, 0x54, 4);
        } else {
            setAnim(o->anim, (s16)randRange(2) + 3, 0, 0x54, 4);
        }
    }
    if ((s16)drawCharacter(&o->pos, &o->rot, 0x1000, 0x280, o->anim) < 4) {
        if (o->offscreenTime++ >= 5) {
            releaseMapObj(o->owner);
            setSpawnerObj(o->spawner, o->spawnerObj);
            removeCurrentTask();
            return;
        }
    } else {
        o->offscreenTime = 0;
    }
    if ((s16)checkCitizenScared(o)) {
        gCurTask->func = startCitizenFlee;
    }
    if ((s16)checkCitizenBlast(o)) {
        gCurTask->func = citizenFlyTask;
    }
}

void createIdleCitizen(s16 a, s16 b, u8 *c, s16 d, s16 e);

void createCitizenWithProp(s16 a, s16 b, s16 c, s16 d, s16 e) {
    createIdleCitizen(a, b, 0, d, e);
    createProp(a, b, 0, (d << 8) | 0x11, e);
}

void createCitizenWithProp2(s16 a, s16 b, s16 c, s16 d, s16 e) {
    createIdleCitizen(a, b, 0, d, e);
    createProp(a, b, 0, (d << 8) | 0x12, e);
}

void createIdleCitizen(s16 a, s16 b, u8 *c, s16 d, s16 e) {
    SVECTOR off = {0, 0, -512};
    struct Task *t = (struct Task *)createTask(idleCitizenTask, 0x31, 0xD0);
    Citizen *p;

    if (t != NULL) {
        p = (Citizen *)t->vals;
        p->owner = c;
        p->spawner = e;
        if (e != -1) {
            p->spawnerObj = gSpawners[e].obj;
            gSpawners[e].obj = -1;
        }
        p->pos.vx = (a << 9) + 0x100;
        p->pos.vz = (b << 9) + 0x100;
        p->pos.vy = (s16)getGroundHeight(&p->pos);
        p->rot.vx = 0;
        p->rot.vz = 0;
        p->rot.vy = (d << 16) >> 7;
        p->carriesItems = 0;
        p->home.vx = p->pos.vx;
        p->home.vy = p->pos.vy;
        p->home.vz = p->pos.vz;
        PushMatrix();
        transformPoint32(&p->rot, &off, &p->pos, &p->pos);
        PopMatrix();
        p->offscreenTime = 0;
        if (c != NULL) {
            c[4] = 0;
        }
        initAnim(p->anim);
        setAnimLook(p->anim, 3);
        *(s16 *)&p->anim[0x1E] = gLooks[(a + b) % 16].headTex * 40;
        setAnim(p->anim, (s16)randRange(2) + 1, 0, 0x54, 4);
    }
}

void posedCitizenTask(void) {
    Citizen *p = (Citizen *)gCurTask->vals;

    advanceAnim(p->anim);
    if (drawCharacter(&p->pos, &p->rot, 0x1000, 0x280, p->anim) < 4) {
        if (++p->offscreenTime > 10) {
            releaseMapObj(p->owner);
            setSpawnerObj(p->spawner, p->spawnerObj);
            removeCurrentTask();
            return;
        }
    } else {
        p->offscreenTime = 0;
    }
    if ((s16)isHitByPlayer(p)) {
        gCitizensHit++;
        gCurTask->func = citizenHitTask;
        citizenHitTask();
        return;
    }
    if ((s16)checkCitizenScared(p)) {
        gCurTask->func = startCitizenFlee;
    }
    if (checkCitizenBlast(p)) {
        gCurTask->func = citizenFlyTask;
    }
}

extern u8 gPosedAnims[];

void posedCitizenTask(void);

void createPosedCitizen(s16 x, s16 z, u8 *owner, s16 kind) {
    struct Task *t;
    Citizen *p;
    s32 type = kind & 0xFF;

    if (type >= 5) {
        gCurTask->func = func_8006B44C;
        return;
    }
    if (type == 2) {
        createIdleCitizen(x, z, owner, kind, -1);
        return;
    }
    t = (struct Task *)createTask(posedCitizenTask, 0x31, 0xD0);
    if (t == NULL) {
        return;
    }
    p = (Citizen *)t->vals;
    p->owner = owner;
    p->spawner = -1;
    p->pos.vx = (x << 9) + 0x100;
    p->pos.vz = (z << 9) + 0x100;
    p->pos.vy = (s16)getGroundHeight(&p->pos);
    p->carriesItems = 0;
    p->rot.vx = 0;
    p->rot.vz = 0;
    p->rot.vy = (kind >> 8) << 9;
    p->offscreenTime = 0;
    p->home.vx = p->pos.vx;
    p->home.vy = p->pos.vy;
    p->home.vz = p->pos.vz;
    if (owner != NULL) {
        owner[4] = 0;
    }
    initAnim(p->anim);
    setAnim(p->anim, gPosedAnims[type], 0, 0x54, 4);
    setRandomLook(p->anim);
    if (gPosedAnims[type] == 16 && (s16)randRange(2)) {
        t->func = startCitizenFlee;
    }
}

s32 drawScatter(void *obj);

void scatterTask(void) {
    if (drawScatter(gCurTask->vals) == 0) {
        removeCurrentTask();
    }
}

typedef struct {
    u8 pad0[0x50];
    s16 velX;
    s16 pad52;
    s16 velZ;
    u8 pad56[0xA];
    s32 posX;
    s32 posY;
    s32 posZ;
    u8 pad6C[4];
    SVECTOR pieces[32];
    SVECTOR pieceVel[32];
} Scatter;

void scatterTask(void);
void initScatter();

void createScatter(VECTOR *pos) {
    TaskData *t;
    Scatter *p;

    t = createTask(scatterTask, 0x31, 0x2B4);
    if (t != NULL) {
        p = (Scatter *)t->data;
        p->velX = (gPlayerCar->vel.vx >> 5) * 625 >> 9;
        p->velZ = (gPlayerCar->vel.vz >> 5) * 625 >> 9;
        initScatter(p, t);
        p->posX = pos->vx;
        p->posY = pos->vy;
        p->posZ = pos->vz;
    }
}

void releaseMapObj(s32 arg);

void removeEnemyCar(void) {
    releaseMapObj(((Car *)gCurTask->vals)->mapObj);
    removeCurrentTask();
}

extern s32 gEnemyIds[];

void clearEnemyIds(void) {
    s16 i = 3;

    do {
        gEnemyIds[i] = 0;
    } while (i--);
}

s16 countEnemyIds(void) {
    s16 n = 0;
    s16 i = 3;

    do {
        if (gEnemyIds[i] != 0) {
            n++;
        }
    } while (i--);
    return n;
}

void removeEnemyId(s32 v) {
    s16 i = 3;

    do {
        if (gEnemyIds[i] == v) {
            gEnemyIds[i] = 0;
            break;
        }
    } while (i--);
}

extern s16 gEnemyIdVals[];

void addEnemyId(s32 id, s16 val) {
    s16 i;

    i = 3;
    do {
        if (gEnemyIds[i] == id) {
            return;
        }
    } while (i--);
    i = 3;
    do {
        if (gEnemyIds[i] == 0) {
            gEnemyIds[i] = id;
            gEnemyIdVals[i] = val;
            return;
        }
    } while (i--);
}

typedef struct {
    s32 x, z;
} PathPoint;

s32 measurePath(PathPoint *p, s32 *dst, s16 n) {
    s32 sum = 0;
    s32 i;

    for (i = 0; i < n - 1; i++) {
        dst[i] = sum;
        sum += SquareRoot0((p->x - p[1].x) * (p->x - p[1].x) + (p->z - p[1].z) * (p->z - p[1].z));
        p++;
    }
    dst[i] = sum;
    return sum;
}

void loadPathsTask(void) {
    gLoadPtr = (s32 *)align4((s32)gLoadPtr);
    gCopySrc = getPackEntry(gLevelPack, 9);
    gCopyPos = 0;
    gCopyDest = gLoadPtr;
    gCopySize = getPackEntrySize(gLevelPack, 9);
    gPathData = gLoadPtr;
    gLoadPtr = (s32 *)alignEnd((s32)gLoadPtr, gCopySize);
    gCurTask->saved = gCurTask->func;
    gCurTask->func = copyDataTask;
}

extern s16 gPathError;

s32 measurePath(PathPoint *p, s32 *dst, s16 n);

void initPaths(void) {
    s32 cnt;
    s16 i;
    s16 k;

    gPathError = 0;
    i = ((s16 *)gPathData)[0] / 4;
    if (i == 0) {
        return;
    }
    i--;
    do {
        k = i << 2;
        gPaths[i] = (PathHeader *)((s16 *)gPathData + ((s16 *)gPathData)[k]);
        cnt = ((u16 *)gPathData)[k + 1];
        gPathLengths[i] = cnt;
        if ((u32)(cnt - 1) >= 0x200) {
            gPathError = -1;
            return;
        }
        gPathTimes[i] = gLoadPtr;
        gPathTotals[i] = measurePath((PathPoint *)gPaths[i], gLoadPtr, gPathLengths[i]);
        gLoadPtr = (s32 *)alignEnd((s32)gLoadPtr, gPathLengths[i] * 8);
    } while (i--);
}

void placeOnPath(Car *p) {
    PathHeader *e = gPaths[p->path];

    p->pathPoint = 1;
    p->posFx.vx = e->x << 5;
    p->posFx.vz = e->z << 5;
    p->pos.vx = p->posFx.vx >> 5;
    p->pos.vz = p->posFx.vz >> 5;
    p->posFx.vy = (s16)getGroundHeight(&p->pos) << 5;
    p->pos.vy = p->posFx.vy >> 5;
    gTempVec2.vx = e->targetX;
    gTempVec2.vz = e->targetZ;
    p->rot.vy = angleXZ32(&gTempVec2, &p->pos);
    p->wallHits = 0;
    p->slowing = 0;
    p->unk16E = 0;
    p->swayX = 0;
    p->swayXSpeed = 0;
    p->swayZ = 0;
    p->swayZSpeed = 0;
}

typedef struct {
    s32 x;
    s32 z;
} PathTable;

s16 steerToPath(Car *p) {
    PathTable *tbl = (PathTable *)gPaths[p->path];
    s32 a;
    s32 d;
    s16 r;

    p->padHeld = 0;
    gTempVec2.vx = tbl[p->pathPoint].x;
    gTempVec2.vz = tbl[p->pathPoint].z;
    a = angleXZ32(&gTempVec2, &p->pos);
    d = ((a - (u16)p->rot.vy - p->steer * 2) << 20) >> 20;
    r = absInt(d);
    if (gGameMode != 5) {
        p->rot.vy = stepAngleTowards(p->rot.vy, (s16)a, 0x40);
    } else if (r < 0x20) {
        p->steer = stepTowards(p->steer, 0, 0x20);
    } else if (d < 0) {
        p->steer = stepTowards(p->steer, -0x80, 0x10);
    } else {
        p->steer = stepTowards(p->steer, 0x80, 0x10);
    }
    return r;
}

s32 enemyChaseThink();

void enemyWaitThink(void) {
    Car *p = (Car *)gCurTask->vals;

    drawBombMarker();
    if (distanceXZ32(&p->pos, &gPlayerCar->pos) < 4000) {
        p->startHits = lerp12(4, 9, gStage << 8);
        p->enemyKind = 1;
        p->think = enemyChaseThink;
    }
}

// NON_MATCHING: register choice, 8 instructions
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh3/nonmatchings/game_3B178", chooseEnemySpeed);
#else

s32 chooseEnemySpeed(s32 d, s16 a) {
    Car *p = (Car *)gCurTask->vals;
    s32 dist;
    CarStats *c = &gCarStats[gPlayerCar->type];
    s16 ang;
    s16 turn;
    s32 v;
    s16 half;
    s32 r;

    turn = a;
    ang = abs(((angleXZ32(&p->pos, &gPlayerCar->pos) - (u16)p->rot.vy) << 20) >> 20);
    if (p->enemyKind == 6) {
        if (ang < 0x400) {
            v = p->speed + lerp12(0x5F4, -0x400, distanceXZ32(&p->pos, &gPlayerCar->pos));
            if (v < 0x5F4) {
                v = 0x5F4;
            }
            if (a > 0x200) {
                p->speed = 0x80;
            } else if (a > 0x100) {
                p->speed = 400;
            } else {
                p->speed = stepTowards(p->speed, v, 0x80);
            }
        } else {
            v = p->speed + 0x7E8;
            if (a > 0x400) {
                v = 0x640;
            }
            p->speed = stepTowards(p->speed, v, 0x80);
        }
        return 0;
    }
    if (p->enemyKind == 10 && p->height == 700) {
        if (gPlayerCar->airTime > 8) {
            r = distanceXZ32(&p->pos, &gPlayerCar->pos);
            v = gPlayerCar->speed;
            if (r < 0x100) {
                p->speed = v;
                p->vel.vx = gPlayerCar->vel.vx;
                p->vel.vz = gPlayerCar->vel.vz;
                p->posFx.vx = stepTowards(p->posFx.vx, gPlayerCar->posFx.vx, 0x200);
                p->posFx.vz = stepTowards(p->posFx.vz, gPlayerCar->posFx.vz, 0x200);
            } else if (ang > 0x400) {
                stepTowards(p->speed, v + 0x400, 0x200);
                p->speed = v + 0x100;
            } else {
                p->speed = stepTowards(p->speed, 0x100, 0x100);
            }
        } else {
            v = distanceXZ32(&p->pos, &gPlayerCar->pos);
            if (v > 24000) {
                p->speed = stepTowards(p->speed, 8, 0x20);
            } else if (ang < 0x400) {
                v = p->speed + lerp12(0x4C8, -0x400, v);
                if (v < 0x5F4) {
                    v = 0x5F4;
                }
                if (a > 0x200) {
                    p->speed = 0x80;
                } else if (a > 0x100) {
                    p->speed = 400;
                } else {
                    p->speed = stepTowards(p->speed, v, 0x80);
                }
            } else {
                v = p->speed + 0x7E8;
                if (a > 0x400) {
                    v = 0x640;
                }
                p->speed = stepTowards(p->speed, v, 0x80);
            }
        }
        return 0;
    }
    if (p->enemyKind == 1) {
        if (ang > 0x400) {
            v = gPlayerCar->speed + 0x400;
            if (turn > 0x200) {
                v = 0x80;
            }
            p->speed = v;
            if (ang > 0x5F4) {
                if (abs(((u16)gPlayerCar->rot.vy - (u16)p->rot.vy) << 20 >> 20) < 0x400) {
                    p->hitFlash = 0x400;
                }
            }
            return -1;
        }
        v = distanceXZ32(&p->pos, &gPlayerCar->pos);
        half = *(s16 *)((u8 *)c + 0x36) * 0x800 >> 12;
        if (v > 0x4000) {
            p->speed = half;
        } else if (v > 0x1000) {
            if (ang < 0x400 && half < p->speed) {
                p->speed = half;
            }
        } else {
            if (p->hitFlash != 0) {
                v = gPlayerCar->speed - 0x100;
                v += abs(gSinTable[(gFrameCount * 4) & 0xFFF] * 0x200 >> 12);
            } else {
                v = gPlayerCar->speed - 700;
                v += abs(gSinTable[(gFrameCount * 4) & 0xFFF] * 700 >> 12);
                if (v < half) {
                    v = half;
                }
            }
            if (v > *(s16 *)((u8 *)c + 0x36) + 0x100) {
                v = *(s16 *)((u8 *)c + 0x36) + 0x100;
            }
            if (dist < 0x1000 && turn > 0x200) {
                p->speed = stepTowards(p->speed, 0x80, 0x40);
            } else if (turn > 0x200) {
                p->speed = 0x80;
            } else if (turn > 0x100) {
                p->speed = 400;
            } else {
                p->speed = stepTowards(p->speed, v, 0x80);
            }
        }
    }
    r = 0;
    if (dist <= 0x400 || turn <= 0x400) {
        r = 1;
    }
    return r;
}
#endif

s32 isNearAndFast(s16 a, s16 b) {
    return a < 0x200 && b > 0x400;
}

void enemyBrakeThink(void) {
    s16 *d = (s16 *)gCurTask->vals;

    d[0xA7] = gPadMasks.square;
}

typedef struct {
    s16 unk0;
    s16 pointCount;
    s32 model;
} PathData;

typedef struct {
    u8 pad0[0x36];
    s16 maxSpeed;
    u8 pad38[0x2C];
} CarStatsPath;

void followPath(void) {
    Car *p = (Car *)gCurTask->vals;
    CarStatsPath *row = (CarStatsPath *)&gCarStats[p->type];
    u8 c0[4] = { 0xFF, 0xFF, 0xFF, 0 };
    u8 c1[4] = { 0x0, 0x0, 0xc8, 0x0 };
    s16 a = steerToPath(p);
    s32 d = distanceXZ32(&p->pos, &gTempVec2);

    if (p->pathPoint == ((PathData *)gPathData)[p->path].pointCount - 1) {
        if (d < 0x80) {
            p->think = enemyBrakeThink;
            p->padHeld = 0;
            p->slowing = -1;
        } else if (d < 4000) {
            if (d < 0x200) {
                p->padHeld = 0;
                p->slowing = -1;
            }
            a = lerp12(0, row->maxSpeed, d);
            if (a < p->speed) {
                p->speed = a;
            }
        } else {
            p->padHeld = 0;
            p->slowing = -1;
        }
    } else if (p->enemyKind == 10) {
        chooseEnemySpeed(d, a);
        p->padHeld = 0;
    } else if ((s16)chooseEnemySpeed(d, a) || p->speed < 0x400) {
        p->padHeld |= gPadMasks.cross;
    }
    if (d < 0x5E8) {
        p->pathPoint++;
        p->wallHits = 0;
        p->sinkTime = 0;
        if (p->pathPoint == ((PathData *)gPathData)[p->path].pointCount) {
            p->pathPoint--;
            p->slowing = -1;
        }
    } else {
        if (++p->sinkTime > 300) {
            if (p->pathPoint != 0) {
                p->pathPoint--;
            }
            p->sinkTime = 0;
        }
    }
}

enemyChaseThink(void) {
    Car *p = (Car *)gCurTask->vals;
    s16 a = steerToPath(p);
    s32 d = distanceXZ32(&p->pos, &gTempVec2);

    if ((s16)chooseEnemySpeed(d, a)) {
        p->padHeld |= gPadMasks.cross;
    }
    if (d < 0x5E8) {
        p->pathPoint++;
        p->wallHits = 0;
        p->sinkTime = 0;
        if (p->pathPoint == ((PathData *)gPathData)[p->path].pointCount) {
            p->pathPoint = 2;
            p->slowing = -1;
        }
    }
}

typedef struct {
    POLY_G4 bar;
    TILE back;
    DR_MODE mode0;
    DR_MODE mode1;
} EnemyBar;

extern char D_80086CAC[];
extern char gTextBombCar[];
extern char gTextTimeCar[];
extern char gTextSimonGruber[];

void drawEnemyBar(s16 value, s16 max, s32 unused, s16 kind) {
    CVECTOR bottom = {255, 128, 128, 0};
    CVECTOR top = {200, 0, 0, 0};
    s16 y = 0xD8;
    s16 w;
    DR_MODE *mode;
    EnemyBar *p;

    if (gSaveData->usRelease != 0) {
        y = 0xC8;
    }
    if (gOptions->secretLevel != 0) {
        drawText(0xA0, y - 12, "INVADER", 0x800, 0x200, (u8 *)&top, (u8 *)&bottom);
    } else if (gOptions->altSprites != 0) {
        if (kind == 1) {
            drawText(0xA0, y - 12, "FERGUS", 0x600, 0x200, (u8 *)&top, (u8 *)&bottom);
        } else {
            drawText(0xA0, y - 12, D_80086CAC, 0x800, 0x200, (u8 *)&top, (u8 *)&bottom);
        }
    } else {
        if (kind == 1) {
            drawText(0xA0, y - 12, getText(gTextBombCar), 0x600, 0x200, (u8 *)&top, (u8 *)&bottom);
        }
        if (kind == 2) {
            drawText(0xA0, y - 12, getText(gTextTimeCar), 0x600, 0x200, (u8 *)&top, (u8 *)&bottom);
        }
        if (kind == 10) {
            drawText(0xA0, y - 12, getText(gTextSimonGruber), 0x600, 0x200, (u8 *)&top, (u8 *)&bottom);
        }
    }
    p = (EnemyBar *)gNextPrim;
    if ((u32)((u8 *)p - gPrimStart) > 0xD803) {
        return;
    }
    w = value * 160 / max;
    p->bar.x2 = p->bar.x0 = 0x50;
    p->bar.x3 = p->bar.x1 = p->bar.x0 + w;
    p->bar.y1 = p->bar.y0 = y;
    p->bar.y2 = p->bar.y3 = y + 12;
    p->bar.r0 = 0xFF;
    p->bar.g0 = 0x40;
    p->bar.b0 = 0x40;
    p->bar.r1 = 0xFF;
    p->bar.g1 = 0x40;
    p->bar.b1 = 0x40;
    p->bar.r2 = 0x80;
    p->bar.g2 = 0;
    p->bar.b2 = 0;
    p->bar.r3 = 0x80;
    p->bar.g3 = 0;
    p->bar.b3 = 0;
    SetPolyG4(&p->bar);
    SetSemiTrans(&p->bar, 1);
    AddPrim(gCurOt + 1, &p->bar);
    p->back.x0 = 0x4E;
    p->back.y0 = y - 2;
    p->back.w = 0xA4;
    p->back.h = 0x10;
    p->back.r0 = 0;
    p->back.g0 = 0;
    p->back.b0 = 0;
    SetTile(&p->back);
    SetSemiTrans(&p->back, 1);
    AddPrim(gCurOt + 2, &p->back);
    SetDrawMode(&p->mode0, 1, 1, gTexInfo[0].tpage0, NULL);
    AddPrim(gCurOt + 2, &p->mode0);
    mode = &p->mode1;
    SetDrawMode(mode, 1, 1, gTexInfo[0].tpage0, NULL);
    AddPrim(gCurOt + 1, mode++);
    gNextPrim = (void *)mode;
}

void wobbleCar(Car *p) {
    p->swayX += p->swayXSpeed;
    if (p->swayX > 0) {
        p->swayXSpeed -= 10;
    } else {
        p->swayXSpeed += 10;
    }
    p->swayX = stepTowards(p->swayX, 0, 16);
    p->swayZ += p->swayZSpeed;
    if (p->swayZ > 0) {
        p->swayZSpeed -= 8;
    } else {
        p->swayZSpeed += 8;
    }
    p->swayZ = stepTowards(p->swayZ, 0, 10);
    if (p->swayZ > 300) {
        p->swayZ = 300;
    }
    if (p->swayZ < -300) {
        p->swayZ = -300;
    }
}

void bossBeatenTask(void) {
    s16 *d = (s16 *)gCurTask->vals;

    d[0xEE] += gFrameStep;
    if (d[0xEE] >= 0xB5) {
        if (gLoadedLevel == 10) {
            gGameMode = 0xB;
        } else {
            gTurbos = 0x32;
            gLives = 10;
            gTaskPtrs1[0]->func = cameraInitTask;
        }
    }
}

typedef struct {
    s16 unk0;
    s16 pointCount;
    u8 model;
    s8 type;
    s16 unk6;
} EnemyPath;

extern VECTOR gStartPos;
extern s32 gModels[];
extern void *gCarModels[];
extern s16 gDebugTextY2;
extern s16 gSafetyTotal;
extern s16 gSafetyLeft;
extern s16 gCitizenTotal;
extern s16 gStage;
extern u8 gColorLightBlue[];
extern char gTextTime[];
void createShockwave(s16 a, s16 b, VECTOR *pos);
void createDebris(VECTOR *pos);
void createTimePickup(s32 x, s32 z, s32 c, s16 d);
void removeEnemyId();
void pauseBombTimer(void);
void createCarFire(struct Task *parent, s32 arg1);
void createFallingModel(s32 x, s32 z, s32 arg2, s16 model);
s32 createBombHit(VECTOR *pos, s16 id);

void enemyCarTask(void) {
    SVECTOR a = {0, 500, 340};
    Car *p = (Car *)gCurTask->vals;
    Car *t = (Car *)gTaskPtrs1[3]->vals;
    SVECTOR rot;
    VECTOR out;
    SVECTOR b = { 0, 64, 0 };
    s16 hidden;
    s16 hit;
    s16 far;
    s16 i;
    s16 save;
    s16 n;
    s32 w;
    s32 dist;
    s32 x;
    s32 z;

    gPlayerCrashed = 0;
    setVoicePos(&p->pos, p->rot.vy, p->voice);
    if (gDebugView != 0) {
        drawNumber(160, gDebugTextY2, p->path + 1, 2000, 400, gColorBlue, gColorBlue);
        gDebugTextY2 += 16;
    }
    p->tilt.vz -= p->spin * 4;
    if (p->enemyKind == 10) {
        p->pos.vy = (s16)getGroundHeight(&gStartPos) + p->height;
    } else {
        p->pos.vy = (s16)getGroundHeight(&p->pos);
    }
    gTempPos.vx = p->tilt.vx;
    gTempPos.vy = p->tilt.vy + p->swayX;
    gTempPos.vz = p->tilt.vz + p->swayZ;
    gTempVec2.vx = p->pos.vx;
    gTempVec2.vy = (gSinTable[p->swayZ & 0x7FF] * (p->size.vx >> 12) >> 12) + p->pos.vy;
    gTempVec2.vz = p->pos.vz;
    if (p->enemyKind == 10) {
        rot.vx = p->swayX >> 2;
        rot.vy = p->tilt.vy + (gSinTable[(gFrameCount * 17) & 0xFFF] >> 5) + p->swayX;
        rot.vz = p->swayZ;
        p->model = 0x28;
        updateSiren(p, -1);
        hidden = drawModelAt((void *)gModels[p->model], &p->pos, &rot.vx);
        if (hidden != 0) {
            x = p->size.vx;
            p->size.vx = 0xC8000;
            z = p->size.vz;
            p->size.vz = 0x12C000;
            hit = collideWithCars(gDrawOtz, p);
            p->size.vx = x;
            p->size.vz = z;
            transformPointYZX32(&rot, &a, &p->pos, &out);
            drawFlatMesh((FlatPrim *)gCarModels[21], &out, &rot);
            gShadowTex = 0x6388;
            drawCarShadow(p);
            if (hit != 0) {
                playCrashSound(&p->pos, p->state);
                playBigCrash(&gPlayerCar->pos);
                createBlastRing(&gPlayerCar->pos, 0xF0, 0x32);
                createBlastRing(&gPlayerCar->pos, 0xC8, 0x28);
                p->swayXSpeed = randRange(300) - 150;
                p->swayZSpeed = randRange(300) - 150;
                p->posFx.vx = gPlayerCar->posFx.vx;
                p->posFx.vz = gPlayerCar->posFx.vz;
                gPlayerCar->cornerVelY[0] = -1000 - randRange(50);
                gPlayerCar->cornerVelY[3] = -1000 - randRange(50);
                gPlayerCar->cornerVelY[1] = -1000 - randRange(50);
                gPlayerCar->cornerVelY[2] = -1000 - randRange(50);
                gPlayerCar->vel.vx = p->vel.vx;
                gPlayerCar->vel.vz = p->vel.vz;
                gPlayerCar->vel.vy = 0;
                normalizeVec(&gPlayerCar->vel);
                gPlayerCar->vel.vx = gPlayerCar->vel.vx * 0x400 >> 12;
                gPlayerCar->vel.vz = gPlayerCar->vel.vz * 0x400 >> 12;
                gTaskPtrs1[0]->args[0] = 0;
            }
        }
        if (p->hitsLeft == 0) {
            p->height = stepTowards(p->height, 0, 12);
            p->swayX = stepTowards(p->swayX, 0, 0x40);
            p->swayZ = stepTowards(p->swayZ, 0, 0x40);
            gPlayerCrashed = 0;
            gDrawOtz = 0;
            if (p->height == 0) {
                gSafetyTotal = 100;
                gSafetyLeft = 100;
                gCitizenTotal += 100;
                createShockwave(800, 100, &p->pos);
                createShockwave(800, 50, &p->pos);
                createDebris(&p->pos);
                createDebris(&p->pos);
                createBlastRing(&p->pos, 0xF0, 0x32);
                createBlastRing(&p->pos, 0xC8, 0x1E);
                createFlames(p->pos.vx >> 9, p->pos.vz >> 9, NULL, 0);
                createThrownCitizen(&p->pos);
                createThrownCitizen(&p->pos);
                releaseMapObj(p->mapObj);
                p->wallHitTimer = 0;
                gCurTask->func = bossBeatenTask;
                return;
            }
        } else if (p->hitFlash != 0) {
            p->height = stepTowards(p->height, 0xC0, 0x40);
        } else {
            p->height = stepTowards(p->height, 0x2BC, 0x10);
        }
    } else if (p->enemyKind == 3) {
        gTempVec2.vy += 0x200;
        hidden = drawModelAt((void *)gModels[p->model], &gTempVec2, &gTempPos.vx);
    } else {
        updateSiren(p, -1);
        hidden = drawModelAt((void *)gModels[p->model], &gTempVec2, &gTempPos.vx);
        if (p->enemyKind == 6 && p->slowing == 0) {
            p->size.vx += 0x12C000;
            p->size.vz += 0x12C000;
            hit = collideWithCars(gDrawOtz, p);
            p->size.vx -= 0x12C000;
            p->size.vz -= 0x12C000;
        } else {
            hit = collideWithCars(gDrawOtz, p);
        }
        drawCarShadow(p);
        if (hit != 0) {
            playCrashSound(&p->pos, p->state);
        }
    }
    rot.vx = rot.vy = 0;
    rot.vz = gFrameCount * 12;
    wobbleCar(p);
    hidden = hidden == 0;
    p->think();
    if (gDrawOtz > 0 && !hidden) {
        n = (gDrawOtz >> 3) - 0x30;
        if (n < 11) {
            n = 11;
        }
        if (n > 0x3FD) {
            n = 0x3FD;
        }
        gTextOt = n;
        if (p->enemyKind == 2) {
            w = p->size.vx / gDrawOtz;
            drawFlatMeshGradient(gMarkerModel, gProjectedXy[0], gProjectedXy[1], &rot, w, gColorGold, gColorWhite);
            gTextOt = n;
            drawText(gProjectedXy[0], gProjectedXy[1], getText(gTextTime), w * 4000 >> 12, w * 2400 >> 12, gColorGold, gColorWhite);
        } else if (p->enemyKind == 1) {
            w = p->size.vx / gDrawOtz;
            drawFlatMeshGradient(gMarkerModel, gProjectedXy[0], gProjectedXy[1], &rot, w, gColorBlue, gColorBlue);
        } else if (p->enemyKind == 6) {
            i = ((EnemyPath *)gPathData)[p->path].pointCount - 1;
            if (p->pathPoint != i && (p->pathPoint < i - 3 || (gFrameCount & 8))) {
                w = 0xC8000 / gDrawOtz;
                drawFlatMeshGradient(gMarkerModel, gProjectedXy[0], gProjectedXy[1], &rot, w, gColorLightBlue, gColorWhite);
            }
        } else if (p->enemyKind == 10) {
            w = p->size.vx / gDrawOtz;
            drawFlatMeshGradient(gMarkerModel, gProjectedXy[0], gProjectedXy[1], &rot, w, gColorBlue, gColorBlue);
        }
    }
    gTextOt = 0;
    dist = distanceXZ32(&t->pos, &p->pos);
    far = 0;
    if (hidden) {
        far = dist > 0x2000;
    }
    i = gFrameStep;
    save = p->type;
    p->type = 10;
    while (i--) {
        p->cell = getMapCell(&p->pos);
        p->airTime = 0;
        driveCar();
        if (!far || i == 0) {
            if (p->enemyKind != 10) {
                collideCarWallLines(p);
                collideCarGround(p);
                collideCarWalls(p);
            }
            updateSuspension();
        }
        saveCarCorners(p);
    }
    if (p->enemyKind == 10) {
        p->pos.vy = (s16)getGroundHeight(&gStartPos) + p->height;
    }
    p->type = save;
    if (far && p->enemyKind != 1 && p->enemyKind != 10 && p->enemyKind != 8) {
        if (p->slowing != 0) {
            stopVoiceSafe(p->voice);
            releaseMapObj(p->mapObj);
            gCurTask->func = removeSelfTask;
            return;
        }
        gCurTask->offscreenTime += gFrameStep;
        if (gCurTask->offscreenTime > 1200) {
            stopVoiceSafe(p->voice);
            gCurTask->func = removeSelfTask;
            return;
        }
    } else {
        gCurTask->offscreenTime = 0;
    }
    if (p->pickupDelay != 0 || dist > 0x800) {
        p->pickupDelay--;
        if (p->pickupDelay == 0) {
            createTimePickup(p->pos.vx, p->pos.vz, 0, 0x78);
        }
    }
    if (gStageOver != 0 && (p->enemyKind == 1 || p->enemyKind == 10 || p->enemyKind == 8 || p->enemyKind == 9 || p->enemyKind == 8)) {
        if (countEnemyIds() == 1) {
            createShockwave(800, 100, &p->pos);
            createShockwave(800, 50, &p->pos);
            createDebris(&p->pos);
            createDebris(&p->pos);
            createBlastRing(&p->pos, 0xF0, 0x32);
            createBlastRing(&p->pos, 0xC8, 0x1E);
        } else {
            shatterModel(&p->pos, &p->rot, p->model, &b);
            createDebris(&p->pos);
        }
        releaseMapObj(p->mapObj);
        removeEnemyId(gCurTask);
        stopVoiceSafe(p->voice);
        p->voice = -1;
        removeCurrentTask();
        return;
    }
    if (gPlayerCrashed != 0 && p->hitFlash == 0 && p->hitsLeft != 0) {
        if (p->enemyKind != 10) {
            shatterModelPart(&p->pos, &p->rot, p->model, &gZeroVec);
            playScrapeSound(p, 0);
            createSkidMarks(gCurTask, 0x20);
            createFlameTrail(gCurTask, 0x20);
            p->swayXSpeed = randRange(200) - 100;
            p->swayZSpeed = randRange(200) - 100;
            addPendingScore(50000);
        } else {
            addPendingScore(100000);
        }
        p->hitFlash = lerp12(0x800, 0x1000, gStage << 8);
        if (p->hitsLeft != 0) {
            p->hitsLeft--;
        }
        if (p->enemyKind == 10 && p->hitsLeft == 0) {
            gTaskPtrs1[9] = gCurTask;
            gTaskPtrs1[0]->func = heliCameraTask;
            pauseBombTimer();
        }
        if (p->hitsLeft == 1) {
            createCarFire(gCurTask, -1);
        }
        if (p->enemyKind == 1) {
            p->hitsToPickup--;
            if (p->hitsToPickup == 0) {
                p->hitsToPickup = 2;
                p->pickupDelay = 50;
            }
        }
    }
    if (p->startHits != 0) {
        if (p->enemyKind != 2) {
            drawEnemyBar(p->hitsLeft, p->startHits, p->hitFlash, p->enemyKind);
        }
        if (p->hitFlash != 0 && dist > 0x400) {
            p->hitFlash = stepTowards(p->hitFlash, 0, gFrameStep * 100);
        }
        if (p->hitsLeft == 0) {
            if (p->enemyKind == 2) {
                createFallingModel(p->pos.vx, p->pos.vz, 0, 0x14);
                if (gStageOver == 0 && gTaskPtrs1[8] != NULL) {
                    ((BombTimer *)gTaskPtrs1[8]->vals)->timeLeft += 0xF00;
                }
            }
            if (p->enemyKind != 10) {
                if (p->enemyKind == 1) {
                    playBombSpeech();
                    if (countEnemyIds() == 1) {
                        pauseBombTimer();
                        if ((s16)createBombHit(&p->pos, p->model) == 0) {
                            nextBomb();
                        }
                    } else {
                        createBombHit(&p->pos, p->model);
                    }
                    removeEnemyId(gCurTask);
                    createBlastRing(&p->pos, 0xF0, 0x32);
                } else {
                    createFallingModel(p->pos.vx, p->pos.vz, 0, 0x14);
                }
                releaseMapObj(p->mapObj);
                stopVoiceSafe(p->voice);
                gCurTask->func = removeSelfTask;
            }
        }
    }
}

s32 gModelsLoaded = 0;

typedef struct {
    s16 unk0;
    s16 pointCount;
    s8 model;
    s8 type;
    s16 unk6;
} EnemyPathSpawn;

extern s16 gDebugTextY2;

void spawnEnemyCar(s16 x, s16 z, s32 a2, s16 n) {
    s32 kind;
    s32 i = n;

    if (gStageOver != 0) {
        return;
    }
    if (gDebugView != 0) {
        drawNumber(0xA0, gDebugTextY2, i, 0xBB8, 0x258, gColorWhite, gColorRed);
        gDebugTextY2 += 0x10;
    }
    gTempVec2.vx = x << 9;
    gTempVec2.vz = z << 9;
    if (distanceXZ32(&gTempVec2, &gPlayerCar->pos) > 0x1000) {
        return;
    }
    kind = ((EnemyPathSpawn *)gPathData)[i - 1].type / 10;
    if (kind == 1) {
        if (gLoadedLevel == 6 && countEnemyIds() != kind) {
            return;
        }
        if (gLoadedLevel == 7 && gBombIndex != kind && countEnemyIds() != kind) {
            return;
        }
    }
    createEnemyCar(x, z, a2, n);
}

void freeEnemyCar(void) {
    releaseMapObj(((Car *)gCurTask->vals)->mapObj);
}

typedef struct {
    s16 unk0;
    s16 pointCount;
    u8 model;
    s8 type;
    u8 pad6[2];
} EnemyPathDef;

void enemyCarTask(void);

void createEnemyCar(x, z, a2, n)
    s16 x;
    s16 z;
    s32 a2;
    s16 n;
{
    TrainSrc *src = (TrainSrc *)a2;
    struct Task *task;
    Car *p;
    s16 kind;
    s16 type;
    s16 sub;
    SVECTOR unused;

    n--;
    type = ((EnemyPathDef *)gPathData)[n].type / 10;
    sub = ((EnemyPathDef *)gPathData)[n].type % 10;
    kind = ((EnemyPathDef *)gPathData)[n].model;
    if (type == 4) {
        createTrain(src, n, 0, 2);
        return;
    }
    if (type == 5) {
        createTrain(src, n, 0x700, 4);
        return;
    }
    if (type == 7) {
        createTrain(src, n, 0, 4);
        return;
    }
    task = createTaskAfter(gTaskPtrs1[3], enemyCarTask, 0x218);
    if (task == NULL) {
        return;
    }
    p = (Car *)task->vals;
    task->flags |= 0x20;
    if (src != NULL) {
        src->hasSpawner = 0;
    }
    p->mapObj = src;
    p->path = n;
    p->model = kind;
    p->type = sub;
    p->enemyKind = type;
    p->padHeld = 0;
    p->hitFlash = 0;
    p->sinkTime = 0;
    placeOnPath((Car *)p);
    getModelSize(p->model, &p->size.vx);
    initCar(p->type, p);
    p->state = 3;
    p->pickupDelay = 0;
    p->lookAhead = 0;
    p->think = followPath;
    gCurTask->offscreenTime = 0;
    setEngineSound(p->model);
    p->voice = playSound(&gSoundReq, idleVoice);
    switch (p->enemyKind) {
    case 0:
        p->startHits = 0;
        p->think = followPath;
        p->unk168 = 0;
        break;
    case 1:
        addEnemyId((s32)task, p->path);
        p->startHits = p->hitsLeft = lerp12(4, 9, gStage << 8);
        p->hitsToPickup = 2;
        p->think = enemyChaseThink;
        p->unk168 = 0;
        if (gLoadedLevel == 10) {
            p->startHits = p->hitsLeft = 5;
            p->height = 0;
            p->enemyKind = 10;
            p->state = 4;
            task->flags = 0x21;
        }
        break;
    case 2:
        p->startHits = p->hitsLeft = 1;
        p->hitsToPickup = 1000;
        p->think = followPath;
        p->unk168 = 0;
        break;
    case 3:
        p->startHits = 0;
        p->think = followPath;
        p->unk168 = 0;
        break;
    case 6:
        p->startHits = 0;
        p->think = followPath;
        p->unk168 = 0;
        p->state = 4;
        break;
    case 8:
        addEnemyId((s32)task, p->path);
        p->hitsLeft = lerp12(4, 9, gStage << 8);
        p->startHits = 0;
        p->hitsToPickup = 2;
        p->think = enemyWaitThink;
        p->unk168 = 0;
        break;
    case 9:
        addEnemyId((s32)task, p->path);
        p->startHits = p->hitsLeft = lerp12(4, 9, gStage << 8);
        p->hitsToPickup = 2;
        p->think = followPath;
        p->unk168 = 0;
        break;
    default:
        stopVoiceSafe(p->voice);
        func_8006B444();
        break;
    }
}

void playPickupSpeech(void) {
    if ((s16)randRange(2)) {
        gSpeechRight = randRange(2) + 0x1C;
    } else {
        gSpeechLocked = randRange(2) + 0x1E;
    }
}

extern s32 gModelsLoaded;

s32 loadPackModel(void *bank, s16 n) {
    s16 i;
    s16 same;
    u32 size;
    s32 *a;
    s32 *b;
    s32 *p;

    for (i = 0; i < n; i++) {
        if (getPackEntrySize(bank, i) == getPackEntrySize(bank, n)) {
            size = getPackEntrySize(bank, n) & 0xFFFC;
            if (size == 0) {
                return gModels[0];
            }
            a = getPackEntry(bank, n);
            b = getPackEntry(bank, i);
            same = -1;
            for (size -= 4; size != 0; size -= 4) {
                if (*a != *b) {
                    same = 0;
                    break;
                }
                a++;
                b++;
            }
            if (same) {
                return gModels[i];
            }
        }
    }
    gModelsLoaded++;
    p = gLoadPtr;
    gLoadPtr = convertModel(getPackEntry(bank, n), p, getPackEntryUnused0(bank, n));
    initUprightQuads(p);
    return (s32)p;
}

extern s32 D_800B660C;
extern s32 D_800B5ED4;
extern s32 gBinModel;
extern s32 gHeliModel;
extern s32 gRotorModel;
extern s32 D_800B6064;
extern s32 D_800B6624;
extern s32 D_800B6194;

void setModelPointers() {
    gCarStats[2].model = gModels[20];
    gCarStats[0].model = gModels[21];
    gCarStats[1].model = gModels[22];
    gCarStats[3].model = gModels[23];
    gCarStats[4].model = gModels[20];
    gCarStats[5].model = gModels[21];
    D_800B660C = gModels[0];
    D_800B5ED4 = gModels[10];
    gBinModel = gModels[45];
    gHeliModel = gModels[40];
    gRotorModel = gModels[41];
    D_800B6064 = gModels[44];
    D_800B6624 = gModels[42];
    D_800B6194 = gModels[43];
}

typedef struct {
    s16 unk0;
    s16 index;
    s32 unk4;
    void *pack;
} ModelLoader;

extern s16 gBombTimes[];

void loadModelsTask(void) {
    ModelLoader *p = (ModelLoader *)gCurTask->vals;
    s16 n = 0;
    s32 r;
    s32 t;

    do {
        if (p->index < 10) {
            r = getPackEntryUnused0((s32 *)p->pack, p->index);
            if (r < 0) {
                gBombPoints[p->index + 1].vy = -1;
                gBombPoints[p->index + 1].vx = -r;
                if (gBombCount < p->index + 1) {
                    gBombCount = p->index + 1;
                }
            }
            t = getPackEntryUnused1((s32 *)p->pack, p->index);
            if (t == 0) {
                t = 60;
            }
            gBombTimes[p->index + 1] = t;
        }
        if (getPackEntrySize((s32 *)p->pack, p->index) == 2) {
            gModels[p->index] = 0;
        } else {
            n++;
            gModels[p->index] = loadPackModel((s32 *)p->pack, p->index);
        }
        p->index++;
        if (p->index == *(s32 *)p->pack) {
            setModelPointers((s32 *)p->pack);
            shadeFlatMesh(gMarkerModel);
            gLoadPtr = (s32 *)align4((s32)gLoadPtr);
            gCurTask->func = gCurTask->saved;
            return;
        }
    } while (n < 20);
}

void loadModelsTask(void);

void startModelLoad(void *data) {
    ModelLoader *p = (ModelLoader *)gCurTask->vals;
    s16 i = 99;

    gLoadPtr = (s32 *)align4((s32)gLoadPtr);
    p->pack = data;
    p->index = 0;
    do {
        gModels[i] = 0;
        gModelKinds[i] = getPackEntryUnused1(p->pack, i);
    } while (i--);
    gCurTask->saved = gCurTask->func;
    gCurTask->func = loadModelsTask;
}

typedef struct {
    VECTOR pos;
    SVECTOR v[4];
    u8 pad30[0x60];
    u8 *owner;
    s16 life[4];
    u8 pad9C[0x18];
    s16 wobble[16];
    s16 wobbleSpeed[16];
    u8 padF4[2];
    s16 spawnDelay;
    u8 padF8[4];
    u16 tex;
} SteamVent;

void freeSteamVent(void) {
    releaseMapObj(((SteamVent *)gCurTask->vals)->owner);
}

extern SVECTOR gSteamQuad[];

void steamVentTask(void) {
    s16 sxy[2];
    SteamVent *d = (SteamVent *)gCurTask->vals;
    POLY_FT4 *prim = gNextPrim;
    u16 *tex;
    s32 z;
    s32 dx;
    s32 dz;
    s32 r;
    s16 c;
    s16 i;

    dx = d->pos.vx - gCameraPos.vx;
    dz = d->pos.vz - gCameraPos.vz;
    if (gDrawView == 7) {
        return;
    }
    PushMatrix();
    gRelPos.vx = dx;
    gRelPos.vy = d->pos.vy - gCameraPos.vy;
    gRelPos.vz = dz;
    ApplyMatrix(&gViewMatrix, &gRelPos, &gTempVec);
    SetRotMatrix(&gViewMatrix);
    TransMatrix(&gViewMatrix, &gTempVec);
    SetTransMatrix(&gViewMatrix);
    RotTransPers4(&gSteamQuad[0], &gSteamQuad[1], &gSteamQuad[2], &gSteamQuad[3], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy2, &gNextRawFT4->xy3, &gGteP, &gGteFlag);
    tex = (u16 *)((u8 *)gTexInfo + d->tex);
    *(u32 *)&gNextRawFT4->uv0 = *(u32 *)tex;
    *(u32 *)&gNextRawFT4->uv1 = *(u32 *)(tex + 2);
    *(s16 *)&gNextRawFT4->uv2 = tex[4];
    *(s16 *)&gNextRawFT4->uv3 = tex[5];
    if ((gGteFlag & ~0x1FFF) || (u32)((u8 *)gNextPrim - gPrimStart) > 0xD737) {
        PopMatrix();
        if (gCurTask->offscreenTime++ > 2) {
            releaseMapObj((s32)d->owner);
            removeCurrentTask();
        }
        return;
    }
    gCurTask->offscreenTime = 0;
    AddPrim(gCurOt + 0x3FA, gNextRawFT4++);
    i = 4;
    while (i--) {
        if (d->life[i] < 0x60) {
            d->v[i].vy += 4 + (d->life[i] >> 3);
            d->v[i].vz += d->life[i] >> 4;
            d->v[i].vx += d->life[i] >> 4;
            z = RotTransPers(&d->v[i], (s32 *)sxy, &gGteP, &gGteFlag) * 4;
            if (z > 0x50 && (u16)(sxy[1] + 0x1F) < 0x11F) {
                r = (d->life[i] * 3 + 0x10) * 256 / z;
                if (r < 8) {
                    prim->x0 = sxy[0] - r;
                    prim->y0 = sxy[1] - r;
                    prim->x1 = sxy[0] + r;
                    prim->y1 = sxy[1] - r;
                    prim->x3 = sxy[0] + r;
                    prim->y3 = sxy[1] + r;
                    prim->x2 = sxy[0] - r;
                    prim->y2 = sxy[1] + r;
                } else {
                    prim->x0 = sxy[0] - r + (d->wobble[(i & 7) + 0] >> 4);
                    prim->y0 = sxy[1] - r + (d->wobble[(i & 7) + 1] >> 4);
                    prim->x1 = sxy[0] + r + (d->wobble[(i & 7) + 2] >> 4);
                    prim->y1 = sxy[1] - r + (d->wobble[(i & 7) + 3] >> 4);
                    prim->x3 = sxy[0] + r + (d->wobble[(i & 7) + 4] >> 4);
                    prim->y3 = sxy[1] + r + (d->wobble[(i & 7) + 5] >> 4);
                    prim->x2 = sxy[0] - r + (d->wobble[(i & 7) + 6] >> 4);
                    prim->y2 = sxy[1] + r + (d->wobble[(i & 7) + 7] >> 4);
                }
                *(u32 *)&prim->u0 = ((TexWords *)gTexInfo)[588].uv0;
                *(u32 *)&prim->u1 = ((TexWords *)gTexInfo)[588].uv1c;
                *(u16 *)&prim->u2 = ((TexWords *)gTexInfo)[588].uv2;
                *(u16 *)&prim->u3 = ((TexWords *)gTexInfo)[588].uv3;
                SetPolyFT4(prim);
                SetSemiTrans(prim, 1);
                if (d->life[i] < 0x20) {
                    c = d->life[i] << 2;
                } else {
                    c = 0x200 - (d->life[i] << 9) / 96;
                }
                if (c > 0x80) {
                    c = 0x80;
                }
                SetShadeTex(prim, 0);
                c >>= 1;
                prim->r0 = c;
                prim->g0 = c;
                prim->b0 = c;
                SetSemiTrans(prim, 1);
                AddPrim(gCurOt + ((z - 0x50) >> 5), prim++);
            }
            d->life[i] += 2;
        }
    }
    gNextPrim = prim;
    updateWobble(d->wobble, d->wobbleSpeed);
    if (d->spawnDelay-- < 0) {
        z = (s16)randRange(4);
        if (d->life[z] == 0x60) {
            d->spawnDelay = 0;
            d->life[z] = 0;
            d->v[z].vx = randRange(0x40) - 0x20;
            d->v[z].vy = 0x40;
            d->v[z].vz = randRange(0x40) - 0x20;
        }
    }
    PopMatrix();
}

void createPapers(s16 x, s16 z, u8 *owner);
void steamVentTask(void);
void freeSteamVent(void);

void createSteamVent(s16 x, s16 z, u8 *owner) {
    struct Task *t;
    SteamVent *p;
    s16 i;
    s32 k;

    if ((s16)randRange(5) == 0) {
        createPapers(x, z, owner);
        return;
    }
    if (gOptions->detail < 0xC00) {
        return;
    }
    t = (struct Task *)createTask(steamVentTask, 0x10, 4);
    if (t == NULL) {
        return;
    }
    t->cleanup = freeSteamVent;
    p = (SteamVent *)t->vals;
    p->owner = owner;
    owner[4] = 0;
    p->pos.vx = (x << 9) + 0x80;
    p->pos.vz = (z << 9) + 0x80;
    p->pos.vy = (s16)getGroundHeight(&p->pos);
    i = 15;
    do {
        p->wobble[i] = randRange(0xB4);
        p->wobbleSpeed[i] = 0;
    } while (i--);
    i = 3;
    do {
        p->life[i] = i * 24;
        p->v[i].vx = randRange(0x40) - 0x20;
        p->v[i].vz = randRange(0x40) - 0x20;
        p->v[i].vy = i * 24;
    } while (i--);
    k = x + z * 7;
    p->tex = ((s16)((k < 0 ? -k : k) % 2) + 0x27A) * 40;
    p->spawnDelay = 0;
}

typedef struct {
    VECTOR pos;
    SVECTOR vel[16];
    u8 *owner;
    s16 life[16];
    s16 wobble[16];
    s16 wobbleSpeed[16];
    u8 padF4[2];
    s16 spawnDelay;
    u8 padF8[6];
    s16 offscreenTime;
} Flames;

void flamesTask(void) {
    Flames *d = (Flames *)gCurTask->vals;
    POLY_FT4 *prim = gNextPrim;
    s16 sxy[2];
    s32 z;
    s32 t;
    s32 k;
    s32 dx;
    s32 dz;
    s32 w;
    s32 h;
    s16 c;
    s16 i;

    dx = d->pos.vx - gCameraPos.vx;
    dz = d->pos.vz - gCameraPos.vz;
    PushMatrix();
    gRelPos.vx = dx;
    gRelPos.vy = d->pos.vy - gCameraPos.vy;
    gRelPos.vz = dz;
    ApplyMatrix(&gViewMatrix, &gRelPos, &gTempVec);
    SetRotMatrix(&gViewMatrix);
    TransMatrix(&gViewMatrix, &gTempVec);
    SetTransMatrix(&gViewMatrix);
    RotTransPers(&gZeroVec, (s32 *)sxy, &gGteP, &gGteFlag);
    if ((u16)(sxy[0] + 0xA0) > 0x280 || (gGteFlag & ~0x1FFF) || (u32)((u8 *)gNextPrim - gPrimStart) > 0xD57F) {
        d->offscreenTime += gFrameStep;
        if (d->offscreenTime > 60) {
            releaseMapObj((s32)d->owner);
            removeCurrentTask();
        }
        PopMatrix();
        return;
    }
    d->offscreenTime = 0;
    i = 16;
    while (i--) {
        if (d->life[i] < 0x40) {
            d->life[i] += 2;
            d->vel[i].vy += 0x10 + d->life[i];
            z = RotTransPers(&d->vel[i], (s32 *)sxy, &gGteP, &gGteFlag) * 4;
            if (z > 0x100 && (u16)(sxy[1] + 0x1F) < 0x11F) {
                w = (0x5A - d->life[i]) * 512 / z;
                h = (0xC8 - d->life[i] * 2) * 512 / z;
                k = i & 7;
                if (w < 0x10) {
                    prim->x0 = sxy[0] - w;
                    prim->y0 = sxy[1] - h;
                    prim->x1 = sxy[0] + w;
                    prim->y1 = sxy[1] - h;
                    prim->x3 = sxy[0] + w;
                    prim->y3 = sxy[1] + h;
                    prim->x2 = sxy[0] - w;
                    prim->y2 = sxy[1] + h;
                } else {
                    prim->x0 = sxy[0] - w + (d->wobble[k + 0] >> 4);
                    prim->y0 = sxy[1] - h - (d->wobble[k + 1] >> 2);
                    prim->x1 = sxy[0] + w + (d->wobble[k + 2] >> 4);
                    prim->y1 = sxy[1] - h - (d->wobble[k + 3] >> 2);
                    prim->x3 = sxy[0] + w + (d->wobble[k + 4] >> 4);
                    prim->y3 = sxy[1] + h + (d->wobble[k + 5] >> 4);
                    prim->x2 = sxy[0] - w + (d->wobble[k + 6] >> 4);
                    prim->y2 = sxy[1] + h + (d->wobble[k + 7] >> 4);
                }
                if (d->life[i] < 4) {
                    c = d->life[i] << 5;
                } else {
                    t = d->life[i];
                    if (t > i * 2 + 12) {
                        c = (0x10 - (t - i * 2)) << 5;
                } else {
                    c = 0x80;
                }
                }
                if (d->life[i] > i * 2 + 16) {
                    *(u32 *)&prim->u0 = ((TexWords *)gTexInfo)[588].uv0;
                    *(u32 *)&prim->u1 = ((TexWords *)gTexInfo)[588].uv1b;
                    *(u16 *)&prim->u2 = ((TexWords *)gTexInfo)[588].uv2;
                    *(u16 *)&prim->u3 = ((TexWords *)gTexInfo)[588].uv3;
                    c = (0x40 - d->life[i]) << 3;
                } else {
                    *(u32 *)&prim->u0 = ((TexWords *)gTexInfo)[629].uv0;
                    *(u32 *)&prim->u1 = ((TexWords *)gTexInfo)[629].uv1c;
                    *(u16 *)&prim->u2 = ((TexWords *)gTexInfo)[629].uv2;
                    *(u16 *)&prim->u3 = ((TexWords *)gTexInfo)[629].uv3;
                }
                SetPolyFT4(prim);
                SetSemiTrans(prim, 1);
                SetShadeTex(prim, 0);
                c >>= 1;
                prim->r0 = c;
                prim->g0 = c;
                prim->b0 = c;
                SetSemiTrans(prim, 1);
                AddPrim(gCurOt + ((z - 0x100) >> 5), prim++);
            }
        }
    }
    gNextPrim = prim;
    updateWobble(d->wobble, d->wobbleSpeed);
    if (d->spawnDelay-- < 0) {
        z = (s16)randRange(0x10);
        if (d->life[z] == 0x40) {
            d->spawnDelay = 0;
            d->life[z] = 0;
            d->vel[z].vx = randRange(0x40) - 0x20;
            d->vel[z].vy = 0x40;
            d->vel[z].vz = randRange(0x40) - 0x20;
        }
    }
    PopMatrix();
}

extern s32 GetRCnt(s32 spec);
void flamesTask(void);

void createFlames(s16 x, s16 z, u8 *owner, s32 unused) {
    struct Task *t = (struct Task *)createTask(flamesTask, 0x10, 4);
    Flames *d;
    s16 i;
    s32 r;

    if (t == NULL) {
        return;
    }
    d = (Flames *)t->vals;
    t->cleanup = freeSteamVent;
    d->offscreenTime = 0;
    d->owner = owner;
    if (owner != NULL) {
        owner[4] = 0;
    }
    d->pos.vx = (x << 9) + 0x80;
    d->pos.vz = (z << 9) + 0x80;
    d->pos.vy = (s16)getGroundHeight(d) + 0x80;
    i = 15;
    do {
        gRandSeed = GetRCnt(0xF2000000) * 39 + gRandSeed;
        d->wobbleSpeed[i] = 0;
        d->wobble[i] = gRandSeed % 180;
    } while (i--);
    i = 15;
    do {
        d->life[i] = r = (s16)randRange(0x10) << 2;
        d->vel[i].vx = randRange(0x40) - 0x20;
        d->vel[i].vz = randRange(0x40) - 0x20;
        d->vel[i].vy = r;
    } while (i--);
    d->spawnDelay = 0;
}

s32 drawScatter(void *obj) {
    Scatter *d = obj;
    s16 alive = 0;
    s16 i;
    s32 otz;
    SVECTOR unused;
    s32 s;
    s32 c;

    if ((u32)((u8 *)gNextRawFT4 - gRawFT4Start) >= 0x5C80) {
        return 0;
    }
    PushMatrix();
    gRelPos.vx = d->posX - gCameraPos.vx;
    gRelPos.vy = d->posY - gCameraPos.vy;
    gRelPos.vz = d->posZ - gCameraPos.vz;
    ApplyMatrix(&gViewMatrix, &gRelPos, &gTempVec);
    SetRotMatrix(&gViewMatrix);
    TransMatrix(&gViewMatrix, &gTempVec);
    i = 32;
    SetTransMatrix(&gViewMatrix);
    gteMIMefunc(d->pieces, d->pieceVel, 32, 0x1000);
    while (i--) {
        d->pieceVel[i].vy--;
        if (d->pieces[i].vy < 0) {
            d->pieceVel[i].vy = -d->pieceVel[i].vy >> 1;
            d->pieces[i].vy = 0x20;
            d->pieceVel[i].vx = d->pieceVel[i].vx >> 2;
            d->pieceVel[i].vz = d->pieceVel[i].vz >> 2;
            if (d->pieceVel[i].vy < 8) {
                d->pieces[i].vy = 0;
                d->pieceVel[i].vy = 0;
            }
        }
        if (d->pieces[i].vy != 0) {
            otz = RotTransPers(&d->pieces[i], (s32 *)&gNextRawFT4->xy0, &gGteP, &gGteFlag);
            gOtz = otz;
            if (otz >= 0x20 && otz <= 6000 && !(gGteFlag & ~0x1FFF)) {
                s = (gSinTable[(d->pieces[i].vx * 8) & 0xFFF] >> 1) / otz;
                c = (gSinTable[(d->pieces[i].vx * 8 + 0x400) & 0xFFF] >> 1) / otz;
                ((POLY_FT4 *)gNextRawFT4)->x1 = s + ((POLY_FT4 *)gNextRawFT4)->x0;
                ((POLY_FT4 *)gNextRawFT4)->y1 = c + ((POLY_FT4 *)gNextRawFT4)->y0;
                ((POLY_FT4 *)gNextRawFT4)->x2 = ((POLY_FT4 *)gNextRawFT4)->x0 - s;
                ((POLY_FT4 *)gNextRawFT4)->y2 = ((POLY_FT4 *)gNextRawFT4)->y0 - c;
                ((POLY_FT4 *)gNextRawFT4)->x3 = c + ((POLY_FT4 *)gNextRawFT4)->x0;
                ((POLY_FT4 *)gNextRawFT4)->y3 = ((POLY_FT4 *)gNextRawFT4)->y0 - s;
                ((POLY_FT4 *)gNextRawFT4)->x0 = ((POLY_FT4 *)gNextRawFT4)->x0 - c;
                ((POLY_FT4 *)gNextRawFT4)->y0 = s + ((POLY_FT4 *)gNextRawFT4)->y0;
                ((POLY_FT4 *)gNextRawFT4)->tpage = gTexInfo[579].tpage0;
                ((POLY_FT4 *)gNextRawFT4)->clut = gTexInfo[579].clut;
                ((POLY_FT4 *)gNextRawFT4)->u0 = ((POLY_FT4 *)gNextRawFT4)->u2 = ((i & 3) * 8) | 0x60;
                ((POLY_FT4 *)gNextRawFT4)->u1 = ((POLY_FT4 *)gNextRawFT4)->u3 = ((i & 3) * 8) | 0x67;
                ((POLY_FT4 *)gNextRawFT4)->v0 = ((POLY_FT4 *)gNextRawFT4)->v1 = (i >> 2) * 8;
                ((POLY_FT4 *)gNextRawFT4)->v2 = ((POLY_FT4 *)gNextRawFT4)->v3 = ((i >> 2) * 8) | 7;
                alive = -1;
                AddPrim(gCurOt + (gOtz >> 3), gNextRawFT4++);
            }
        }
    }
    PopMatrix();
    return alive;
}

extern void *gHitCar;

typedef struct {
    u8 pad0[4];
    u8 hasSpawner;
} BinSrc;

typedef struct {
    u8 pad0[0xE];
    s16 state;
    VECTOR pos;
    s16 rot[3];
    s32 sizeX;
    u8 pad2C[4];
    s32 sizeZ;
    u8 pad34[4];
    s16 localVelX;
    s16 localVelY;
    s16 localVelZ;
    u8 pad3E[0x12];
    s16 velX;
    s16 velY;
    s16 velZ;
    u8 pad56[2];
    s16 spinX;
    s16 spinY;
    s16 spinZ;
    VECTOR start;
    u8 pad70[0x200];
    BinSrc *mapObj;
} Bin;

void binFlyTask(void) {
    Bin *d = (Bin *)gCurTask->vals;
    s16 hit = drawScatter(d);

    if (drawModelAt((void *)gBinModel, &d->pos, d->rot) == 0) {
        if (hit == 0 && distanceXZ32(&d->pos, &gCameraPos) > 0x5FA) {
            if (gCurTask->offscreenTime++ > 2) {
                gCurTask->func = removeSelfTask;
            }
            return;
        }
    } else {
        gCurTask->offscreenTime = 0;
    }
    d->pos.vx += d->velX;
    d->pos.vy += d->velY;
    d->pos.vz += d->velZ;
    d->rot[0] = ((u16)d->pos.vy - (u16)d->start.vy) * 8;
    d->rot[1] = (u16)d->pos.vx * 8;
    d->rot[2] = 0;
    d->velY -= 2;
    if (d->velY < 0 && d->pos.vy <= d->start.vy) {
        d->pos.vy = d->start.vy;
        d->velY = -d->velY >> 1;
        d->velZ = -d->velZ >> 1;
        d->velX = -d->velX >> 1;
        if (d->velY < 8) {
            d->rot[0] = 0;
            d->velY = 0;
        }
        collideWithCars(gDrawOtz, d);
        if (gHitCar != NULL) {
            if (gOptions->view == 5 && gHitCar == gPlayerCar) {
                playSoundWide(10);
                playSoundWide(11);
                playSoundCentered(5);
            } else {
                playSoundAtPos(10, &d->pos);
            }
            d->velX = 0;
            d->velY = 0x32;
            d->velZ = 0;
            d->spinX = randRange(400) - 200;
            d->spinY = randRange(400) - 200;
            d->spinZ = randRange(400) - 200;
        }
        if (gBlastRadius != 0 && distanceXZ32(&d->start, &gBlastPos) < gBlastRadius) {
            d->velX = 0;
            d->velY = 0x32;
            d->velZ = 0;
            d->spinX = randRange(400) - 200;
            d->spinY = randRange(400) - 200;
            d->spinZ = randRange(400) - 200;
        }
    }
}

void initScatter(Scatter *p) {
    s16 i = 31;

    do {
        p->pieces[i].vx = randRange(0x40) - 0x20;
        p->pieces[i].vz = randRange(0x40) - 0x20;
        p->pieces[i].vy = randRange(0x30) + 0x20;
        p->pieceVel[i].vx = p->velX + randRange(8) - 4;
        p->pieceVel[i].vz = p->velZ + randRange(8) - 4;
        p->pieceVel[i].vx = p->velX + randRange(0x20) - 0x10;
        p->pieceVel[i].vz = p->velZ + randRange(0x20) - 0x10;
        p->pieceVel[i].vy = randRange(0x1E) + 6;
    } while (i--);
}

extern void *gHitCar;
void binFlyTask(void);
void initScatter(Scatter *p);

void binTask(void) {
    Bin *d = (Bin *)gCurTask->vals;
    s16 vx;
    s16 vz;

    if (drawModelAt((void *)gBinModel, &d->pos, d->rot) == 0) {
        if (gCurTask->offscreenTime++ > 2) {
            releaseMapObj(d->mapObj);
            gCurTask->func = removeSelfTask;
        }
        return;
    }
    gCurTask->offscreenTime = 0;
    collideWithCars(gDrawOtz, d);
    if (gHitCar != NULL) {
        if (gOptions->view == 5 && gHitCar == gPlayerCar) {
            playSoundWide(10);
            playSoundWide(11);
            playSoundCentered(5);
        } else {
            playSoundAtPos(10, &d->pos);
        }
        vx = (((Car *)gHitCar)->vel.vx >> 5) * 375 >> 8;
        vz = (((Car *)gHitCar)->vel.vz >> 5) * 375 >> 8;
        d->velX = vx;
        d->velY = 0x32;
        d->velZ = vz;
        initScatter((Scatter *)d);
        d->spinX = randRange(400) - 200;
        d->spinY = randRange(400) - 200;
        d->spinZ = randRange(400) - 200;
        gCurTask->func = binFlyTask;
    }
    if (gBlastWaveRadius != 0 && distanceXZ32(&d->start, &gCameraPos) > gBlastWaveRadius) {
        releaseMapObj(d->mapObj);
        d->mapObj = 0;
        d->velX = gBlastFling.vx;
        d->velY = 0x32;
        d->velZ = gBlastFling.vz;
        initScatter((Scatter *)d);
        d->spinX = randRange(400) - 200;
        d->spinY = randRange(400) - 200;
        d->spinZ = randRange(400) - 200;
        gCurTask->func = binFlyTask;
    }
    if (gBlastRadius != 0 && distanceXZ32(&d->start, &gBlastPos) < gBlastRadius) {
        d->velX = 0;
        d->velY = 0x32;
        d->velZ = 0;
        initScatter((Scatter *)d);
        d->spinX = randRange(400) - 200;
        d->spinY = randRange(400) - 200;
        d->spinZ = randRange(400) - 200;
        gCurTask->func = binFlyTask;
    }
}

void freeBin(void) {
    releaseMapObj(((Bin *)gCurTask->vals)->mapObj);
}

void binTask(void);

void createBin(s16 x, s16 z, BinSrc *src) {
    struct Task *t;
    Bin *p;

    if (gOptions->detail >= 0x400) {
        t = createTaskAfter(gTaskPtrs1[3], binTask, 0x2B4);
        if (t != NULL) {
            t->flags = 0x31;
            t->cleanup = freeBin;
            p = (Bin *)t->vals;
            p->mapObj = src;
            src->hasSpawner = 0;
            p->start.vx = p->pos.vx = x << 9;
            p->start.vz = p->pos.vz = z << 9;
            p->start.vy = p->pos.vy = (s16)getGroundHeight(&p->pos) + 0x80;
            p->rot[1] = 0;
            p->rot[0] = 0;
            p->rot[2] = 0;
            p->state = 0;
            p->sizeX = 0x3C000;
            p->sizeZ = 0x3C000;
            p->localVelX = 0;
            p->localVelY = 0;
            p->localVelZ = 0;
        }
    }
}

extern s16 gPigeonTexs[];
extern s32 gFlipCount;
extern s16 gBlastRadius;
extern s32 gOtz;
void rotateQuadXY();

typedef struct {
    VECTOR pos;
    SVECTOR pts[8];
    SVECTOR rot[8];
    u8 *owner;
    s16 unk94[8];
    s16 riseSpeed[8];
    s16 height[8];
    s16 flyTime[8];
    s16 frameTime[8];
    s16 state[8];
} Pigeons;

void pigeonsTask(void) {
    Car *t = (Car *)gTaskPtrs1[3]->vals;
    Pigeons *p = (Pigeons *)gCurTask->vals;
    DVECTOR sxy;
    SVECTOR v = { 0, 0, 0x10 };
    s16 drawn = 0;
    u16 i;
    u16 dist;
    s16 c;
    u16 tile;
    TexWords *tex;
    s32 size;
    POLY_FT4 *prim;

    if ((u32)((u8 *)gNextPrim - gPrimStart) > 0xD57F) {
        goto kill;
    }
    if (gDrawView == 7) {
        return;
    }
    PushMatrix();
    gRelPos.vx = p->pos.vx - gCameraPos.vx;
    gRelPos.vy = p->pos.vy - gCameraPos.vy;
    gRelPos.vz = p->pos.vz - gCameraPos.vz;
    ApplyMatrix(&gViewMatrix, &gRelPos, &gTempVec);
    SetRotMatrix(&gViewMatrix);
    TransMatrix(&gViewMatrix, &gTempVec);
    SetTransMatrix(&gViewMatrix);
    prim = gNextPrim;
    i = 8;
    while (i--) {
        if (p->state[i] != 2) {
            gOtz = RotTransPers(&p->pts[i], (s32 *)&sxy, &gGteP, &gGteFlag) * 4;
            if (!(gGteFlag & 0xFFFFE000) && gOtz > 0x40 && gOtz < 0x8000) {
                size = 0x5000 / gOtz;
                prim->x2 = prim->x0 = sxy.vx - size;
                prim->y1 = prim->y0 = sxy.vy - size;
                prim->x3 = prim->x1 = sxy.vx + size;
                prim->y2 = prim->y3 = sxy.vy + size;
                if (p->state[i] == 0) {
                    tile = 0x25A;
                    if (p->frameTime[i]-- < 5) {
                        tile = 0x25B;
                    }
                    if (p->frameTime[i] == 0) {
                        p->frameTime[i] = randRange(20) + 10;
                        if (p->frameTime[i] == 10) {
                            p->flyTime[i] = 100;
                            p->riseSpeed[i] = randRange(16) + 0x30;
                            p->height[i] = 1;
                        }
                    }
                    if (p->height[i] != 0) {
                        tile = ((i + (gFlipCount >> 1)) & 3) + 0x25C;
                    }
                } else {
                    tile = randRange(4) + 0x25C;
                }
                if (gOptions->altSprites != 0) {
                    tile = 0x272;
                }
                tex = (TexWords *)&gTexInfo[tile];
                *(u32 *)&prim->u0 = *(u32 *)tex;
                *(u32 *)&prim->u1 = *(u32 *)((u8 *)tex + 0xC);
                *(u16 *)&prim->u2 = tex->uv2;
                *(u16 *)&prim->u3 = tex->uv3;
                SetPolyFT4(prim);
                SetShadeTex(prim, 1);
                if (p->state[i] != 0) {
                    rotateQuadXY(p->height[i] >> 4, prim);
                    AddPrim(gCurOt + ((gOtz - 0x40) >> 5), prim++);
                    size = size * (randRange(0x400) + 0xDAC) >> 12;
                    prim->x2 = prim->x0 = sxy.vx - size;
                    prim->y1 = prim->y0 = sxy.vy - size;
                    prim->x3 = prim->x1 = sxy.vx + size;
                    prim->y2 = prim->y3 = sxy.vy + size;
                    rotateQuadXY(randRange(4), prim);
                    tex = (TexWords *)&gTexInfo[gPigeonTexs[randRange(5)]];
                    *(u32 *)&prim->u0 = *(u32 *)tex;
                    *(u32 *)&prim->u1 = *(u32 *)((u8 *)tex + 0x10);
                    *(u16 *)&prim->u2 = tex->uv2;
                    *(u16 *)&prim->u3 = tex->uv3;
                    SetPolyFT4(prim);
                    c = randRange(0x30) + 0x80;
                    prim->r0 = c;
                    prim->g0 = c;
                    prim->b0 = c;
                    SetSemiTrans(prim, 1);
                    AddPrim(gCurOt + (((gOtz - 0x40) >> 5) - 1), prim++);
                } else {
                    AddPrim(gCurOt + ((gOtz - 0x40) >> 5), prim++);
                }
                drawn = -1;
            }
        }
    }
    gNextPrim = prim;
    PopMatrix();
    if (drawn == 0) {
        if (gCurTask->offscreenTime++ < 3) {
            return;
        }
    kill:
        releaseMapObj(p->owner);
        removeCurrentTask();
        return;
    }
    gCurTask->offscreenTime = 0;
    i = 7;
    do {
        gTempVec2.vx = p->pts[i].vx + p->pos.vx;
        gTempVec2.vz = p->pts[i].vz + p->pos.vz;
        p->pts[i].vy = p->height[i] + getGroundHeight(&gTempVec2);
        if (p->state[i] != 0) {
            p->pts[i].vx += randRange(0x20) - 0x10;
            p->pts[i].vz += randRange(0x20) - 0x10;
            if (p->state[i] == 1) {
                p->height[i] += p->riseSpeed[i] * gFrameStep;
                if (p->riseSpeed[i] > -0x40) {
                    p->riseSpeed[i] -= gFrameStep;
                }
                if (p->height[i] < 0) {
                    p->height[i] = 0;
                    p->state[i] = 2;
                }
            }
        } else {
            if (gBlastRadius != 0 && distanceXZ32(&gTempVec2, &gBlastPos) < gBlastRadius) {
                p->frameTime[i] = 0x400;
                p->state[i] = 1;
                p->riseSpeed[i] = randRange(0x20) + 0x20;
                p->owner = 0;
            }
            if (gBlastWaveRadius != 0 && distanceXZ32(&gTempVec2, &gCameraPos) > gBlastWaveRadius) {
                releaseMapObj(p->owner);
                p->owner = 0;
                p->frameTime[i] = 0x400;
                p->state[i] = 1;
                p->riseSpeed[i] = randRange(0x20) + 0x20;
                p->owner = 0;
            }
            dist = distanceXZ32(&t->pos, &gTempVec2);
            if (p->height[i] == 0) {
                if (dist < 0x4B0) {
                    p->flyTime[i] = 100;
                    p->riseSpeed[i] = randRange(16) + 0x30;
                    p->height[i] = 4;
                }
            } else {
                p->rot[i].vy += 0x20;
                transformPoint(&p->rot[i], &v, &p->pts[i], &p->pts[i]);
                if (p->flyTime[i]-- > 0) {
                    p->height[i] += p->riseSpeed[i];
                    p->riseSpeed[i] -= 3;
                    if (p->riseSpeed[i] < 0) {
                        p->riseSpeed[i] = 0;
                    }
                } else {
                    p->height[i] = stepTowards(p->height[i], 0, 8);
                }
            }
        }
    } while (i--);
}

s16 gLevelSkyHeights[] = {
    -450, -650, -450, -450, 0, 0, -450, -650, -450, -650, 0, 0, 0, 0,
};

SVECTOR gSkyOffsets[] = {{0, 50, 3500}, {0, -400, 3500}};

SVECTOR gSkyVerts[] = {
    {-2000, 128, 8000},
    {2000, 128, 8000},
};

u8 gPosedAnims[] = {5, 12, 4, 16, 15};

SVECTOR gSteamQuad[] = {
    {-100, 0, 100},
    {100, 0, 100},
    {-100, 0, -100},
    {100, 0, -100},
};

u8 gPickupColors[][4] = {
    {255, 0, 255, 0},
    {0, 0, 255, 0},
    {255, 196, 128, 0},
    {128, 128, 255, 0},
    {255, 64, 32, 0},
    {255, 196, 128, 0},
    {255, 80, 32, 0},
};

extern char gTextEms[];
extern char gTextExtraLife[];
extern char gTextLaunch[];
extern char gTextNitro[];
extern char gTextPoints[];
extern char gTextTurbo[];

char *gPickupTexts[] = {
    gTextTurbo, gTextPoints, gTextLaunch, gTextEms, gTextNitro, gTextLaunch, gTextExtraLife,
};

extern char gTextSubway[];
extern char gTextExit[];
extern char gTextAquaduct[];
extern char gTextFinish[];

char *gExitSignTexts[] = {"/0 ", gTextSubway, gTextExit, gTextAquaduct, gTextFinish};

char gRadarMessage[][2] = {
    "H",
    "E",
    "L",
    "L",
    "O",
    "",
};

CarStats gCarStats[] = {
    {
        {{-150, 0, 216}, {-159, 0, -478}, {151, 0, -477}, {150, 0, 216}, {90, 90, 70, 40}},
        {384, 1280, 2240},
        {0, 10, 2, 0, 110, 0, 88, 2, 160, 10},
        1600,
        {32, 0, 32, 0, 2, 0, 60, 0, 4},
        128,
        {0, 0, 0, 2},
        0,
        {208, 161, 2, 128, 97, 2},
        200,
        {140, 0, 0, 0, 44, 1, 0, 0, 200},
    },
    {
        {{-150, 0, 216}, {-159, 0, -478}, {151, 0, -477}, {150, 0, 216}, {160, 90, 60, 40}},
        {320, 640, 1088},
        {160, 10, 2, 0, 80, 0, 0, 2, 192, 9},
        1280,
        {32, 0, 32, 0, 2, 0, 64, 0, 2},
        128,
        {0, 0, 0, 2},
        0,
        {208, 161, 2, 128, 97, 2},
        200,
        {140, 0, 0, 0, 44, 1, 0, 0, 200},
    },
    {
        {{-150, 0, 216}, {-159, 0, -478}, {151, 0, -477}, {150, 0, 216}, {160, 50, 30, 20}},
        {512, 960, 1600},
        {128, 7, 2, 0, 55, 0, 0, 2, 0, 8},
        1536,
        {32, 0, 32, 0, 3, 0, 60, 0, 2},
        128,
        {0, 0, 0, 2},
        0,
        {208, 161, 2, 128, 97, 2},
        200,
        {140, 0, 0, 0, 44, 1, 0, 0, 200},
    },
    {
        {{-150, 0, 216}, {-159, 0, -478}, {151, 0, -477}, {150, 0, 216}, {140, 40, 25, 15}},
        {320, 640, 960},
        {0, 5, 2, 0, 55, 0, 0, 2, 0, 8},
        1024,
        {32, 0, 32, 0, 2, 0, 48, 0, 3},
        128,
        {0, 0, 0, 2},
        0,
        {208, 161, 2, 128, 97, 2},
        400,
        {140, 0, 0, 0, 44, 1, 0, 0, 200},
    },
    {
        {{-150, 0, 216}, {-159, 0, -478}, {151, 0, -477}, {150, 0, 216}, {140, 45, 25, 12}},
        {512, 640, 960},
        {0, 5, 1, 0, 55, 0, 0, 1, 0, 8},
        1024,
        {32, 0, 32, 0, 2, 0, 40, 0, 2},
        128,
        {0, 0, 0, 2},
        0,
        {208, 161, 2, 128, 97, 2},
        400,
        {140, 0, 0, 0, 44, 1, 0, 0, 200},
    },
    {
        {{-150, 0, 216}, {-159, 0, -478}, {151, 0, -477}, {150, 0, 216}, {160, 80, 60, 50}},
        {192, 640, 1440},
        {128, 7, 2, 0, 80, 0, 200, 0, 0, 10},
        1024,
        {32, 0, 32, 0, 1, 0, 48, 0, 3},
        128,
        {0, 0, 0, 2},
        0,
        {208, 161, 2, 128, 97, 2},
        200,
        {140, 0, 0, 0, 44, 1, 0, 0, 200},
    },
    {
        {{-150, 0, 216}, {-159, 0, -478}, {151, 0, -477}, {150, 0, 216}, {20, 20, 20, 20}},
        {192, 640, 1440},
        {64, 6, 2, 0, 44, 1, 0, 2, 128, 7},
        960,
        {32, 0, 32, 0, 2, 0, 64, 0, 3},
        128,
        {0, 0, 0, 2},
        0,
        {208, 161, 2, 128, 97, 2},
        200,
        {140, 0, 0, 0, 44, 1, 0, 0, 200},
    },
    {
        {{-150, 0, 216}, {-159, 0, -478}, {151, 0, -477}, {150, 0, 216}, {140, 40, 25, 15}},
        {320, 640, 960},
        {0, 5, 2, 0, 55, 0, 0, 2, 224, 6},
        1024,
        {32, 0, 32, 0, 2, 0, 48, 0, 3},
        128,
        {0, 0, 0, 2},
        0,
        {208, 161, 2, 128, 97, 2},
        200,
        {140, 0, 0, 0, 44, 1, 0, 0, 200},
    },
    {
        {{-150, 0, 216}, {-159, 0, -478}, {151, 0, -477}, {150, 0, 216}, {160, 50, 30, 20}},
        {512, 960, 1600},
        {128, 7, 2, 0, 55, 0, 0, 2, 0, 8},
        1536,
        {32, 0, 32, 0, 3, 0, 60, 0, 2},
        128,
        {0, 0, 0, 2},
        0,
        {208, 161, 2, 128, 97, 2},
        200,
        {140, 0, 0, 0, 44, 1, 0, 0, 200},
    },
    {
        {{-150, 0, 216}, {-159, 0, -478}, {151, 0, -477}, {150, 0, 216}, {160, 90, 60, 40}},
        {320, 640, 1088},
        {160, 10, 2, 0, 80, 0, 0, 2, 192, 9},
        1024,
        {32, 0, 32, 0, 2, 0, 64, 0, 2},
        128,
        {0, 0, 0, 2},
        0,
        {208, 161, 2, 128, 97, 2},
        200,
        {140, 0, 0, 0, 44, 1, 0, 0, 200},
    },
    {
        {{-150, 0, 216}, {-159, 0, -478}, {151, 0, -477}, {150, 0, 216}, {160, 50, 30, 20}},
        {512, 960, 1600},
        {128, 7, 2, 0, 244, 1, 88, 2, 64, 11},
        1024,
        {32, 0, 32, 0, 2, 0, 60, 0, 4},
        128,
        {0, 0, 0, 2},
        0,
        {208, 161, 2, 128, 97, 2},
        200,
        {140, 0, 0, 0, 44, 1, 0, 0, 200},
    },
};

Look gLooks[] = {
    {516, 564, 521, 533, 534, 0},
    {568, 560, 573, 533, 535, 0},
    {568, 564, 521, 533, 534, 0},
    {704, 672, 736, 763, 670, 0},
    {709, 676, 739, 763, 600, 0},
    {714, 680, 754, 763, 766, 2},
    {719, 684, 760, 763, 735, 2},
    {724, 688, 757, 763, 734, 2},
    {729, 692, 736, 763, 767, 0},
    {516, 696, 739, 763, 601, 0},
    {568, 700, 742, 763, 736, 0},
    {640, 548, 745, 763, 671, 0},
    {645, 564, 748, 763, 734, 0},
    {650, 672, 751, 763, 735, 0},
    {655, 676, 754, 763, 535, 0},
    {660, 680, 757, 763, 534, 0},
    {665, 684, 760, 763, 535, 0},
    {704, 688, 521, 763, 600, 0},
    {709, 692, 573, 763, 601, 0},
};

void freePigeons(void) {
    releaseMapObj(((Pigeons *)gCurTask->vals)->owner);
}

void pigeonsTask(void);

void createPigeons(s16 x, s16 z, u8 *owner) {
    struct Task *t;
    Pigeons *d;
    s16 i;

    if (gOptions->detail < 0xB38) {
        return;
    }
    t = (struct Task *)createTask(pigeonsTask, 0x31, 4);
    if (t == NULL) {
        return;
    }
    owner[4] = 0;
    t->cleanup = freePigeons;
    d = (Pigeons *)t->vals;
    d->owner = owner;
    d->pos.vx = x << 9;
    d->pos.vz = z << 9;
    d->pos.vy = 0x40;
    i = 7;
    do {
        d->pts[i].vx = randRange(0x200);
        d->pts[i].vz = randRange(0x200);
        d->state[i] = 0;
        if ((s16)randRange(2)) {
            d->height[i] = 0;
            d->riseSpeed[i] = 0;
        } else {
            d->height[i] = randRange(0x400);
            d->riseSpeed[i] = 0;
        }
        gTempVec2.vx = d->pts[i].vx + d->pos.vx;
        gTempVec2.vz = d->pts[i].vz + d->pos.vz;
        d->pts[i].vy = getGroundHeight(&gTempVec2) + 0x40;
        d->rot[i].vx = 0;
        d->rot[i].vy = randRange(0x1000);
        d->rot[i].vz = 0;
        d->unk94[i] = randRange(200);
        d->frameTime[i] = randRange(30) + 10;
    } while (i--);
}

typedef struct {
    u8 pad0[8];
    s16 kind;
    u8 padA[2];
    s16 respawnDist;
    s16 state;
    VECTOR pos;
    s16 rotX;
    s16 rotY;
    s16 rotZ;
    s32 sizeX;
    u8 pad2C[4];
    s32 sizeZ;
    u8 pad34[4];
    s16 localVelX;
    u8 pad3A[2];
    s16 localVelZ;
    u8 pad3E[0x3A];
    VECTOR home;
    u8 pad88[0x10];
    PickupSrc *mapObj;
    u8 pad9C[0x16];
    s16 subKind;
} Pickup;

void pickupTakenTask(void) {
    Pickup *d = (Pickup *)gCurTask->vals;

    if (distanceXZ32(&d->pos, &gPlayerCar->pos) > d->respawnDist) {
        releaseMapObj(d->mapObj);
        removeCurrentTask();
    }
}

void freePickup(void) {
    releaseMapObj(((Pickup *)gCurTask->vals)->mapObj);
}

extern char gTextTime[];

void timePickupTask(void) {
    SVECTOR rot;
    Pickup *p = (Pickup *)gCurTask->vals;
    BombTimer *a;
    Car *b;
    s16 s;

    if (gTaskPtrs1[8] == NULL || gTaskPtrs1[3] == NULL) {
        return;
    }
    a = (BombTimer *)gTaskPtrs1[8]->vals;
    b = (Car *)gTaskPtrs1[3]->vals;
    p->rotY += gFrameStep * 8;
    if ((s16)projectPoint(&p->pos) == 0) {
        if (distanceXZ32(&p->pos, &gCameraPos) > 0x62C) {
            if (gCurTask->offscreenTime++ > 2) {
                releaseMapObj(p->mapObj);
                removeCurrentTask();
            }
        }
        return;
    }
    gCurTask->offscreenTime = 0;
    rot.vz = gFrameCount * 24;
    rot.vy = 0;
    rot.vx = 0;
    if (gDrawOtz > 0) {
        if (gLoadedLevel == 12) {
            s = 0x40000 / gDrawOtz;
        } else {
            s = 0x80000 / gDrawOtz;
        }
        if (gDrawView != 7) {
            gTextOt = gDrawOtz >> 3;
            drawText(gProjectedXy[0], gProjectedXy[1], getText(gTextTime), s * 125 >> 7, s * 75 >> 7, gColorGold, gColorWhite);
            gTextOt = gDrawOtz >> 3;
            drawFlatMeshGradient(gMarkerModel, gProjectedXy[0], gProjectedXy[1], &rot, s, gColorGold, gColorWhite);
        }
    }
    if (distanceXZ32(&p->pos, &b->pos) < 0x400) {
        playSoundAtPos((s16)randRange(2) + 10, &p->pos);
        playSoundAtPos(9, &p->pos);
        addPendingScore(10000);
        if (gStageOver == 0) {
            a->timeLeft += p->kind << 6;
        }
        if (p->mapObj != 0) {
            gCurTask->cleanup = freePickup;
            p->respawnDist = 0x3000;
            gCurTask->func = pickupTakenTask;
        } else {
            removeCurrentTask();
        }
    }
}

void timePickupTask(void);

void createTimePickup(s32 x, s32 z, s32 c, s16 d) {
    PickupSrc *src = (PickupSrc *)c;
    struct Task *t;
    Pickup *p;

    t = createTaskAfter(gTaskPtrs1[3], timePickupTask, 0xC4);
    if (t != NULL) {
        if (src != NULL) {
            src->hasSpawner = 0;
        }
        p = (Pickup *)t->vals;
        t->flags = 0x31;
        p->mapObj = src;
        p->pos.vx = x;
        p->home.vx = x;
        p->pos.vz = z;
        p->home.vz = z;
        p->home.vy = p->pos.vy = (s16)getGroundHeight(&p->pos) + 200;
        p->rotY = randRange(0x1000);
        p->rotX = 0;
        p->rotZ = 0;
        p->sizeX = 0x12C000;
        p->sizeZ = 0x12C000;
        p->localVelX = 0;
        p->localVelZ = 0;
        p->kind = d;
        p->respawnDist = 0;
        p->state = 1;
    }
}

void createTimePickup(s32 x, s32 z, s32 c, s16 d);

void createTimePickupAt(s16 x, s16 z, s32 c, s16 d) {
    createTimePickup((x << 9) | 0x100, (z << 9) | 0x100, c, d);
}

s32 snapPlayerVelocity(void) {
    Car *p = gPlayerCar;
    s16 ax = ABS(p->vel.vx);
    s16 az = ABS(p->vel.vz);

    if (ax > az) {
        p->vel.vz = 0;
        if (p->vel.vx < 0) {
            return 0x400;
        }
        return 0xC00;
    }
    p->vel.vx = 0;
    return p->vel.vz < 0 ? 0x800 : 0;
}

void boostPlayerVelocity(void) {
    Car *p = gPlayerCar;
    s16 ax = ABS(p->vel.vx);
    s16 az = ABS(p->vel.vz);

    if (ax > az) {
        p->vel.vz = 0;
        if (p->vel.vx < 0) {
            p->vel.vx = -0x800;
            p->velYaw = 0x400;
        } else {
            p->vel.vx = 0x800;
            p->velYaw = 0xC00;
        }
    } else {
        p->vel.vx = 0;
        if (p->vel.vz < 0) {
            p->vel.vz = -0x800;
            p->velYaw = 0x800;
        } else {
            p->vel.vz = 0x800;
            p->velYaw = 0;
        }
    }
}

int abs(int);
void playBigCrash(void *p);
void createCarFire(struct Task *parent, s32 arg1);

void pickupTask(void) {
    SVECTOR rot;
    Pickup *p = (Pickup *)gCurTask->vals;
    Car *b = (Car *)gTaskPtrs1[3]->vals;
    s16 s;

    if ((u32)((u8 *)gNextPrim - gPrimStart) > 0xD1BF) {
        releaseMapObj(p->mapObj);
        removeCurrentTask();
        return;
    }
    p->rotY += gFrameStep * 8;
    if ((s16)projectPoint(&p->pos) == 0) {
        if (distanceXZ32(&p->pos, &gCameraPos) > 0x5FA) {
            if (gCurTask->offscreenTime++ > 2) {
                releaseMapObj(p->mapObj);
                removeCurrentTask();
            }
        }
        return;
    }
    gCurTask->offscreenTime = 0;
    rot.vz = gFrameCount * 24;
    rot.vy = 0;
    rot.vx = 0;
    if (gDrawOtz > 0 && gDrawOtz < 6000) {
        if (gLoadedLevel == 12) {
            s = 0x40000 / gDrawOtz;
        } else {
            s = 0x80000 / gDrawOtz;
        }
        if (gDrawView != 7) {
            gTextOt = gDrawOtz >> 3;
            drawText(gProjectedXy[0], gProjectedXy[1], getText(gPickupTexts[p->kind]), s * 125 >> 7, s * 75 >> 7, gPickupColors[p->kind], gColorWhite);
            gTextOt = gDrawOtz >> 3;
            drawFlatMeshGradient(gMarkerModel, gProjectedXy[0], gProjectedXy[1], &rot, s, gPickupColors[p->kind], gColorWhite);
        }
    }
    if (abs(p->pos.vy - b->pos.vy) < 400 && distanceXZ32(&p->pos, &b->pos) < 0x200) {
        playSoundAtPos((s16)randRange(2) + 10, &p->pos);
        p->respawnDist = 0x3000;
        switch (p->kind) {
        case 0:
            gDiceKicks = 2;
            startSkidSound();
            (*(s16 *)&gTurbos)++;
            if (gFirstTurboPickup != 0) {
                gFirstTurboPickup = 0;
            }
            p->respawnDist = 0x3000;
            break;
        case 1:
            playSoundAtPos((s16)randRange(2) + 9, &p->pos);
            addPendingScore(50000);
            break;
        case 2:
            playPickupSpeech();
            gDiceKicks = 2;
            startSkidSound();
            addPendingScore(25000);
            playBigCrash(&gPlayerCar->pos);
            gPlayerCar->airTime = 8;
            gPlayerCar->cornerVelY[0] = -0x714 - (s16)randRange(40);
            gPlayerCar->cornerVelY[3] = -0x714 - (s16)randRange(40);
            gPlayerCar->cornerVelY[1] = -0x76C - (s16)randRange(40);
            gPlayerCar->cornerVelY[2] = -0x76C - (s16)randRange(40);
            gPlayerCar->velYaw = snapPlayerVelocity();
            if (gLoadedLevel != 12) {
                startCrashCamera();
            }
            createShockwave(800, 100, &p->pos);
            createBlastRing(&p->pos, 240, 50);
            p->respawnDist = 0x200;
            break;
        case 3:
            addPendingScore(10000);
            createEnemyCar(0, 0, 0, p->subKind);
            break;
        case 4:
            gDiceKicks = 2;
            playPickupSpeech();
            addPendingScore(50000);
            gPlayerCar->turbo = 0x100;
            gPlayerCar->cornerVelY[0] -= 0x2C8;
            gPlayerCar->cornerVelY[3] -= 0x2C8;
            gPlayerCar->speed = gPlayerCar->speed * 375 >> 8;
            gPlayerCar->vel.vx = gPlayerCar->vel.vx * 375 >> 8;
            gPlayerCar->vel.vz = gPlayerCar->vel.vz * 375 >> 8;
            createCarFire(gTaskPtrs1[3], 0x100);
            createFlameTrail(gTaskPtrs1[3], 0x100);
            createSkidMarks(gTaskPtrs1[3], 0x20);
            createCarFire(gTaskPtrs1[3], 0x100);
            break;
        case 5:
            gDiceKicks = 2;
            if (gLoadedLevel != 12) {
                startCrashCamera();
            }
            addPendingScore(25000);
            playBigCrash(&gPlayerCar->pos);
            playPickupSpeech();
            gPlayerCar->airTime = 8;
            gPlayerCar->cornerVelY[0] = -0x714 - (s16)randRange(40);
            gPlayerCar->cornerVelY[3] = -0x714 - (s16)randRange(40);
            gPlayerCar->cornerVelY[1] = -0x76C - (s16)randRange(40);
            gPlayerCar->cornerVelY[2] = -0x76C - (s16)randRange(40);
            boostPlayerVelocity();
            gPlayerCar->velYaw = snapPlayerVelocity();
            if (gLoadedLevel != 12) {
                startCrashCamera();
            }
            createShockwave(800, 100, &p->pos);
            createBlastRing(&p->pos, 240, 50);
            p->respawnDist = 0x200;
            break;
        case 6:
            addPendingScore(200000);
            if (gLives < 9) {
                gLives++;
            }
            removeCurrentTask();
            return;
        }
        gCurTask->func = pickupTakenTask;
    }
}

typedef struct {
    u8 *obj;
    s16 timer;
    s16 spoken;
    s16 steadyTime;
    s16 lastDir;
} DirectionSpeech;

extern s16 gArrowAngle;

void directionSpeechTask(void) {
    DirectionSpeech *p = (DirectionSpeech *)gCurTask->vals;
    s16 dir;

    if (p->timer-- < 0) {
        releaseMapObj((s32)p->obj);
        removeCurrentTask();
        return;
    }
    if (p->spoken != 0) {
        return;
    }
    dir = ((gArrowAngle + 0x200) & 0xFFF) / 1024;
    if (p->lastDir == dir) {
        p->steadyTime++;
    } else {
        p->steadyTime = 0;
        p->lastDir = dir;
    }
    if (p->steadyTime < 9) {
        return;
    }
    switch (p->lastDir) {
    case 0:
        gSpeechLocked = 0x15;
        break;
    case 1:
        gSpeechLocked = 0x16;
        break;
    case 2:
        if ((s16)randRange(5) >= 4) {
            gSpeechLocked = 0x17;
        }
        break;
    case 3:
        gSpeechLocked = 0x14;
        break;
    }
    p->timer = 0x78;
    p->spoken = -1;
}

void directionSpeechTask(void);

void createDirectionSpeech(s16 x, s16 z, u8 *obj) {
    VECTOR v;
    struct Task *t;
    DirectionSpeech *p;

    if (gEngineOn != 0 && gTargetTask == NULL) {
        v.vx = (x << 9) + 0x100;
        v.vz = (z << 9) + 0x100;
        if (distanceXZ32(&v, &gPlayerCar->pos) < 0x17D1) {
            if (distanceXZ32(&gPlayerCar->pos, &gBombPoints[gBombIndex]) >= 0x2000) {
                t = createPlainTask(directionSpeechTask, 0xC);
                if (t != NULL) {
                    p = (DirectionSpeech *)t->vals;
                    p->obj = obj;
                    p->timer = randRange(0x3C) + 0x78;
                    p->spoken = 0;
                    p->steadyTime = 0;
                    p->lastDir = -1;
                    obj[4] = 0;
                }
            }
        }
    }
}

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
    u8 pad20[0x78];
    s32 mapObj;
} ExitSign;

void exitSignTask(void) {
    VECTOR unused;
    u8 col[8];
    ExitSign *p = (ExitSign *)gCurTask->vals;
    Car *t = (Car *)gTaskPtrs1[3]->vals;
    s16 a;
    s16 s;
    s16 h;

    if (gStageOver != 0) {
        releaseMapObj(p->mapObj);
        removeCurrentTask();
        return;
    }
    if (!(s16)projectPoint(&p->pos)) {
        return;
    }
    if (gOtz > 32) {
        a = abs(gSinTable[(gFrameCount * 32) & 0xFFF]);
        col[0] = lerp12(255, 50, a);
        col[1] = lerp12(255, 255, a);
        col[2] = lerp12(255, 0, a);
        s = 0x27D000 / gOtz;
        h = (s * abs(gSinTable[(gFrameCount * 32 + 0x400) & 0xFFF])) >> 12;
        gTextOt = gOtz >> 3;
        drawText(gProjectedXy[0], gProjectedXy[1], getText(gExitSignTexts[gStageInfo[gSkyStage].name]), h, s / 2, gColorWhite, col);
    }
    if (gPlayerCar->airTime < 8 && distanceXZ32(&p->pos, &t->pos) < 0x800) {
        if (gStage == gSkyStage) {
            gStage++;
            gLoadedLevel = -1;
            gLevel = gStageInfo[gStage].level;
        }
        gEndReason = 0;
        gScoreScreenOn = 0;
        removeCurrentTask();
    }
}

void pickupTask(void);

void createPickup(s16 x, s16 z, PickupSrc *src, s16 type) {
    struct Task *t;
    Pickup *p;
    s16 kind = type;

    t = createTaskAfter(gTaskPtrs1[3], pickupTask, 0xC4);
    if (t != NULL) {
        if (src != NULL) {
            src->hasSpawner = 0;
        }
        t->flags = 0x31;
        p = (Pickup *)t->vals;
        p->mapObj = src;
        p->home.vx = p->pos.vx = (x << 9) + 0x100;
        p->home.vz = p->pos.vz = (z << 9) + 0x100;
        p->home.vy = p->pos.vy = (s16)getGroundHeight(&p->pos) + 200;
        p->rotY = randRange(0x1000);
        p->rotX = 0;
        p->rotZ = 0;
        p->sizeX = 0x12C000;
        p->sizeZ = 0x12C000;
        p->localVelX = 0;
        p->localVelZ = 0;
        if (type == 6 && gLives == 9) {
            kind = 0;
        }
        p->subKind = kind >> 8;
        p->kind = kind & 0xFF;
        p->respawnDist = 0;
        p->state = 1;
    }
}

void exitSignTask(void);

void createExitSign(s16 x, s16 z, u8 *obj, s16 d) {
    struct Task *t;
    Traffic *p;

    if (gStageOver == 0) {
        if (gIsSubway != 0) {
            createTrackBomb(x, z, obj, d);
        } else if (gBombIndex == gBombCount + 1 && countEnemyIds() == 0) {
            t = createTaskAfter(gTaskPtrs1[3], exitSignTask, 0xC4);
            if (t != NULL) {
                obj[4] = 0;
                p = (Traffic *)t->vals;
                p->obj = obj;
                p->pos.vx = (x << 9) + 0x100;
                p->pos.vz = (z << 9) + 0x100;
                p->pos.vy = (s16)getGroundHeight(&p->pos) + 600;
            }
        }
    }
}

void parkedCarTask(void) {
    Traffic *p = (Traffic *)gCurTask->vals;

    updateBlinkers();
    if (drawModelAt((void *)gModels[p->model], &p->pos, &p->rot.vx) == 0) {
        if (distanceXZ32(&p->pos, &gCameraPos) >= 0x2001) {
            if (p->offscreenTime >= 0x79) {
                releaseMapObj((s32)p->obj);
                gCurTask->func = removeSelfTask;
            }
            collideWithCars(0, p);
            return;
        }
    } else {
        p->offscreenTime = 0;
    }
    p->offscreenTime += gFrameStep;
    if (collideWithCars(gDrawOtz, p)) {
        playTrafficCrash(p);
    }
}

void createParkedCar(s16 x, s16 z, u8 *obj, s16 type) {
    s16 ang = ((type >> 8) << 9) + 0x400;
    struct Task *t = createTaskAfter(gTaskPtrs1[3], parkedCarTask, 0xC4);
    Traffic *p;
    s32 y;

    if (t != NULL) {
        obj[4] = 0;
        t->flags = 0x21;
        p = (Traffic *)t->vals;
        p->obj = obj;
        p->prev.vx = p->pos.vx = (x << 9) + 0x100;
        p->prev.vz = p->pos.vz = (z << 9) + 0x100;
        y = (s16)getGroundHeight(&p->pos);
        p->model = type & 0xFF;
        p->prev.vy = p->pos.vy = y;
        p->rot.vy = ang;
        p->rot.vx = 0;
        p->rot.vz = 0;
        p->localVelX = 0;
        p->localVelZ = 0;
        p->lookAhead = 0;
        p->state = 4;
        getModelSize(p->model, p->size);
    }
}

typedef struct {
    u8 pad0[4];
    u8 hasSpawner;
} TrafficSrc;

void trafficCarTask();

void createMapTraffic(s16 x, s16 z, TrafficSrc *src, s16 b) {
    struct Task *t;
    Traffic *o;
    s16 r;
    s16 h;

    r = ((b >> 8) << 9) + 0x400;
    gTempVec2.vx = (x << 9) + 0x100;
    gTempVec2.vz = (z << 9) + 0x100;
    if (distanceXZ32(&gCameraPos, &gTempVec2) < 0x2000) {
        return;
    }
    t = createTaskAfter(gPlayerCarTask, trafficCarTask, 0xC4);
    if (t == NULL) {
        return;
    }
    src->hasSpawner = 0;
    o = (Traffic *)t->vals;
    t->flags = 0x21;
    o->obj = src;
    o->prev.vx = o->pos.vx = gTempVec2.vx;
    o->prev.vz = o->pos.vz = gTempVec2.vz;
    o->prev.vy = o->pos.vy = (s16)getGroundHeight(&o->pos);
    o->rot.vy = r;
    o->rot.vx = 0;
    o->rot.vz = 0;
    o->cruiseSpeed = 0;
    h = getGroundHeight(&o->pos);
    o->model = b & 0xFF;
    o->baseY = o->pos.vy = h;
    o->localVelX = 0;
    o->localVelZ = 0;
    o->offscreenTime = 0;
    o->wobbleTime = 0;
    o->lookAhead = 0;
    o->state = 1;
    o->pushTime = 0;
    o->pushSpin = 0;
    o->rotXSpeed = 0;
    o->rotYSpeed = 0;
    o->rotZSpeed = 0;
    o->voice = -1;
    getModelSize(o->model, o->size);
}

typedef struct {
    SVECTOR verts[9];
    VECTOR pos[3];
    VECTOR prev[3];
    SVECTOR rot[3];
    SVECTOR vel[3];
    u8 *mapObj;
    s16 unkDC;
} Papers;

extern u16 gPaperTexs[];

s16 drawPaper(Papers *p, s16 i) {
    s16 xy[4];
    SVECTOR *rot = &p->rot[i];
    u16 n;
    s16 row;
    s16 col;
    u16 *tex;

    if ((u32)((u8 *)gNextRawFT4 - gRawFT4Start) > 0x10B7F) {
        return 0;
    }
    gRelPos.vx = p->pos[i].vx - gCameraPos.vx;
    gRelPos.vy = p->pos[i].vy - gCameraPos.vy;
    gRelPos.vz = p->pos[i].vz - gCameraPos.vz;
    PushMatrix();
    ApplyMatrix(&gViewMatrix, &gRelPos, &gTempVec);
    rotMatrixYZX(rot, &gTempMatrix);
    MulMatrix2(&gViewMatrix, &gTempMatrix);
    SetRotMatrix(&gTempMatrix);
    TransMatrix(&gTempMatrix, &gTempVec);
    SetTransMatrix(&gTempMatrix);
    gOtz = RotTransPers(&gZeroVec, (s32 *)xy, &gGteP, &gGteFlag);
    if (gOtz < 8 || gOtz > 6000 || (gGteFlag & ~0x1FFF) || xy[0] < -0x50 || xy[0] > 0x190) {
        PopMatrix();
        return 0;
    }
    n = 0;
    for (row = 0; row < 2; row++) {
        col = 1;
        do {
            RotTransPers4(&p->verts[(s16)(col + row * 3) + 3], &p->verts[(s16)(col + row * 3) + 4], &p->verts[(s16)(col + row * 3) + 1], &p->verts[(s16)(col + row * 3)],
                          &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gGteFlag);
            tex = (u16 *)(gPaperTexs[n] + (s32)gTexInfo);
            *(u32 *)&((POLY_FT4 *)gNextRawFT4)->u0 = *(u32 *)&tex[0];
            *(u32 *)&((POLY_FT4 *)gNextRawFT4)->u1 = *(u32 *)&tex[2];
            *(u16 *)&((POLY_FT4 *)gNextRawFT4)->u2 = tex[4];
            *(u16 *)&((POLY_FT4 *)gNextRawFT4)->u3 = tex[5];
            n++;
            AddPrim(gCurOt + (gOtz >> 3), gNextRawFT4++);
        } while (col--);
    }
    PopMatrix();
    return -1;
}

u16 gPaperTexs[4] = {18920, 18880, 18600, 18560};

s16 drawPaper();
void releaseMapObj(s32 arg);

void papersTask(void) {
    Papers *p = (Papers *)gCurTask->vals;
    s16 alive = 0;
    s16 i;
    s16 j;
    s16 k;
    s16 n;
    s16 alive2;
    s16 y;

    if ((u32)((u8 *)gNextRawFT4 - gRawFT4Start) > 0xA77F) {
        releaseMapObj(p->mapObj);
        removeCurrentTask();
        return;
    }
    k = 2;
    do {
        j = 2;
        do {
            n = k + j * 3;
            y = gSinTable[(k * 500 + j * 630 + (u16)gFrameCount * 16) & 0xFFE] >> 6;
            p->verts[n].vx = k * 64 - 64;
            p->verts[n].vz = j * 64 - 64;
            p->verts[n].vy = y;
        } while (j--);
    } while (k--);
    gteMIMefunc(p->rot, p->vel, 3, 0x1F400);
    i = 2;
    do {
        p->pos[i].vx += p->vel[i].vx >> 2;
        p->pos[i].vy += p->vel[i].vy >> 2;
        p->pos[i].vz += p->vel[i].vz >> 2;
        alive |= drawPaper(p, i);
        if (p->pos[i].vy < (s16)getGroundHeight(&p->pos[i]) + 0x40) {
            p->vel[i].vy = randRange(0x20);
            p->pos[i].vx = p->prev[i].vx;
            p->pos[i].vz = p->prev[i].vz;
            p->vel[i].vz = -p->vel[i].vz >> 1;
            p->vel[i].vx = -p->vel[i].vx >> 1;
        }
        p->prev[i].vx = p->pos[i].vx;
        p->prev[i].vy = p->pos[i].vy;
        p->prev[i].vz = p->pos[i].vz;
    } while (i--);
    p->vel[randRange(3)].vy--;
    i = randRange(3);
    p->vel[i].vx = randRange(5) - 2 + p->vel[i].vx;
    p->vel[i].vz = randRange(5) - 2 + p->vel[i].vz;
    if (alive == 0) {
        if (gCurTask->offscreenTime++ > 2) {
            releaseMapObj(p->mapObj);
            removeCurrentTask();
        }
    } else {
        gCurTask->offscreenTime = 0;
    }
}

void freePapers(void) {
    releaseMapObj(((Papers *)gCurTask->vals)->mapObj);
}

void papersTask(void);

void createPapers(s16 x, s16 z, u8 *owner) {
    struct Task *t = (struct Task *)createTask(papersTask, 0x10, 4);
    Papers *d;
    VECTOR pos;
    s16 i;

    if (t == NULL) {
        return;
    }
    if (owner != NULL) {
        owner[4] = 0;
    }
    t->cleanup = freePapers;
    t->flags = 0x31;
    d = (Papers *)t->vals;
    d->mapObj = owner;
    d->unkDC = 20;
    pos.vx = x << 9;
    pos.vz = z << 9;
    pos.vy = (s16)getGroundHeight(&pos);
    i = 2;
    do {
        d->pos[i].vx = (s16)randRange(0x400) + pos.vx;
        d->pos[i].vy = (s16)randRange(0x200) + pos.vy;
        d->pos[i].vz = (s16)randRange(0x400) + pos.vz;
        d->vel[i].vx = randRange(0x80) - 0x40;
        d->vel[i].vy = randRange(0x40) - 0x20;
        d->vel[i].vz = randRange(0x80) - 0x40;
        d->rot[i].vx = randRange(0x1000);
        d->rot[i].vy = randRange(0x1000);
        d->rot[i].vz = randRange(0x1000);
    } while (i--);
}

typedef struct {
    SVECTOR pos[16];
    SVECTOR rot[16];
    s16 turnSpeed[16];
    s16 height[16];
    s16 unk140[16];
} SkyFlyers;

typedef struct {
    u16 uv0;
    u16 clut;
    u16 uv1;
    u16 tpage;
    u16 uv2;
    u16 uv3;
    u8 padC[0x1C];
} SkyFlyersTex;

extern s16 gStageOver;

void skyFlyersTask(void) {
    SkyFlyers *d = (SkyFlyers *)gCurTask->vals;
    POLY_FT4 *start = (POLY_FT4 *)gNextPrim;
    POLY_FT4 *prim;
    s16 xy[4];
    SVECTOR base = {0, 0, 16380};
    s16 n = 1;
    s16 i;

    if (gOptions->skyFlyers != 0) {
        n = 16;
    }
    if ((u32)((u8 *)start - gPrimStart) < 0xD800 - n * 40) {
        i = n;
        while (i--) {
            d->rot[i].vy += d->turnSpeed[i];
            transformPoint(&d->rot[i], &base, (SVECTOR *)&gZeroVec32, &d->pos[i]);
            d->pos[i].vy = d->height[i];
            if (gStageOver != 0) {
                d->height[i] = stepTowards(d->height[i], 0, 150);
            }
        }
        SetRotMatrix((MATRIX *)&gViewMatrix);
        TransMatrix(&gTempMatrix, &gZeroVec32);
        SetTransMatrix(&gTempMatrix);
        prim = start;
        i = n;
        while (i--) {
            RotTransPers(&d->pos[i], (s32 *)xy, &gGteP, &gGteFlag);
            if ((gGteFlag & ~0x1FFF) == 0) {
                prim->x0 = prim->x2 = xy[0] - 16;
                prim->x1 = prim->x3 = xy[0] + 15;
                prim->y0 = prim->y1 = xy[1] - 16;
                prim->y2 = prim->y3 = xy[1] + 15;
                if (d->turnSpeed[i] > 0) {
                    *(u32 *)&prim->u0 = ((TexWords *)gTexInfo)[636].uv0;
                    *(u32 *)&prim->u1 = ((TexWords *)gTexInfo)[636].uv1;
                    *(u16 *)&prim->u2 = ((TexWords *)gTexInfo)[636].uv2;
                    *(u16 *)&prim->u3 = ((TexWords *)gTexInfo)[636].uv3;
                } else {
                    *(u16 *)&prim->u1 = ((SkyFlyersTex *)gTexInfo)[636].uv0;
                    *(u16 *)&prim->u0 = ((SkyFlyersTex *)gTexInfo)[636].uv1;
                    *(u16 *)&prim->u3 = ((SkyFlyersTex *)gTexInfo)[636].uv2;
                    *(u16 *)&prim->u2 = ((SkyFlyersTex *)gTexInfo)[636].uv3;
                    prim->tpage = ((SkyFlyersTex *)gTexInfo)[636].tpage;
                    prim->clut = ((SkyFlyersTex *)gTexInfo)[636].clut;
                }
                SetPolyFT4(start);
                SetSemiTrans(start, 1);
                SetShadeTex(start, 1);
                AddPrim(gCurOt + 1021, prim++);
                start++;
            }
        }
        gNextPrim = (u8 *)start;
    }
}

void skyFlyersTask(void);

void createSkyFlyers(void) {
    struct Task *t = createPlainTask(skyFlyersTask, 0x160);
    SkyFlyers *p;
    s16 i;
    s16 r;

    if (t != NULL) {
        p = (SkyFlyers *)t->vals;
        i = 15;
        do {
            r = randRange(0x1000);
            p->turnSpeed[i] = lerp12(1, 4, r);
            p->unk140[i] = lerp12(6, 8, r);
            if ((s16)randRange(2) != 0) {
                p->turnSpeed[i] = -p->turnSpeed[i];
            }
            p->height[i] = randRange(6000) + 1500;
            p->rot[i].vx = 0;
            p->rot[i].vy = randRange(0x1000);
            p->rot[i].vz = 0;
        } while (i--);
    }
}

extern void *gRadarMesh;
extern void *gArrowMesh;
extern u16 gPlayerCameraYaw;
extern u8 gColorBrick[];
extern VECTOR gExitPos;
extern s16 gSinTable[];

#define PAD (*(volatile s32 *)&gPad2Mapped)

extern u8 gSkyTopColor[];
extern char gTextN[];
extern s16 gArrowX;
extern s16 gArrowY;
extern s16 gArrowSize;
extern s16 gSkyStage;
extern s16 gScoreScreenOn;

void drawRadar(void) {
    u8 area;
    SVECTOR rot;
    CVECTOR col;
    s16 i;
    s16 x;
    s16 y;
    s32 a;
    s16 next;
    u16 id;

    area = gMapBlocks[((gPlayerCar->pos.vx >> 12) & 0x3F) + ((gPlayerCar->pos.vz >> 6) & 0x1FC0)].area;
    col.r = gSkyTopColor[0] >> 1;
    col.g = gSkyTopColor[1] >> 1;
    col.b = gSkyTopColor[2] >> 1;
    if (gGameMode == 5 || gStageOver != 0) {
        return;
    }
    if (gPadMasks.square & PAD) {
        if ((gPadMasks.right & PAD) && gArrowX < 276) {
            gArrowX += 4;
        }
        if ((gPadMasks.left & PAD) && gArrowX > 44) {
            gArrowX -= 4;
        }
        if ((gPadMasks.up & PAD) && gArrowY > 48) {
            gArrowY -= 4;
        }
        if ((gPadMasks.down & PAD) && gArrowY < 200) {
            gArrowY += 4;
        }
    }
    if (gPadMasks.circle & PAD) {
        if ((gPadMasks.right & PAD) && gArrowSize < 1600) {
            gArrowSize += 100;
        }
        if ((gPadMasks.left & PAD) && gArrowSize > 100) {
            gArrowSize -= 100;
        }
    }
    if (gLoadedLevel == 5 || gTaskPtrs1[8] == NULL) {
        return;
    }
    if (((BombTimer *)gTaskPtrs1[8]->vals)->paused != 0 && gBombIndex != gBombCount + 1) {
        return;
    }
    rot.vx = 0;
    rot.vy = 0x800;
    gTextOt = 2;
    rot.vz = -gPlayerCameraYaw;
    drawFlatMeshGradient(gRadarMesh, gArrowX, gArrowY, &rot, gArrowSize, gColorGold, gColorWhite);
    if (gDebugView != 0) {
        i = 4;
        do {
            a = i * 300;
            x = (gSinTable[(rot.vz - a) & 0xFFF] * 5 >> 9) + gArrowX;
            a -= 0x400;
            y = (gSinTable[(rot.vz - a) & 0xFFF] * 5 >> 9) + gArrowY;
            drawText(x, y, gRadarMessage[i], 0x600, 0x200, gColorRed, gColorDarkRed);
        } while (i--);
    } else {
        gTextOt = 2;
        x = (gSinTable[rot.vz & 0xFFF] * 5 >> 9) + gArrowX;
        y = (gSinTable[(rot.vz + 0x400) & 0xFFF] * 5 >> 9) + gArrowY;
        drawText(x, y, getText(gTextN), 0x600, 0x200, gColorBrick, gColorDarkRed);
    }
    gTextOt = 2;
    rot.vz = gPlayerCameraYaw;
    drawFlatMeshGradient(gMarkerModel, gArrowX, gArrowY, &rot, gArrowSize, gColorGold, gColorWhite);
    rot.vy = 0;
    if (gBombIndex != gBombCount + 1 || countEnemyIds()) {
        gTempPos.vx = 0;
        gTempPos.vy = 0;
        if (countEnemyIds()) {
            if (gDebugView != 0) {
                drawText(40, 100, "BOMBCAR", 0x400, 0x200, gColorRed, gColorWhite);
            }
            i = 3;
            do {
                if (gEnemyIds[i] != 0) {
                    if (gDebugView != 0) {
                        drawNumber(40, 120, gEnemyIdVals[i], 0x400, 0x200, gColorRed, gColorWhite);
                    }
                    gArrowAngle = rot.vz = gPlayerCameraYaw + angleXZ32(&gPlayerCar->pos, &((Car *)((struct Task *)gEnemyIds[i])->vals)->pos);
                    drawFlatMeshGradient(gArrowMesh, gArrowX, gArrowY, &rot, gArrowSize + 100, gColorRed, gColorRed);
                }
            } while (i--);
        } else {
            if (gDebugView != 0) {
                drawText(40, 100, "PHONE", 0x400, 0x200, gColorRed, gColorWhite);
                drawNumber(40, 120, gBombIndex - 1, 0x400, 0x200, gColorRed, gColorWhite);
            }
            gTextOt = 2;
            gArrowAngle = rot.vz = gPlayerCameraYaw + angleXZ32(&gPlayerCar->pos, &gBombPoints[gBombIndex]);
            drawFlatMeshGradient(gArrowMesh, gArrowX, gArrowY, &rot, gArrowSize + 100, gColorRed, gColorRed);
        }
    } else {
        gTextOt = 2;
        gArrowAngle = rot.vz = gPlayerCameraYaw + angleXZ32(&gPlayerCar->pos, &gExitPos);
        if (gFrameCount & 8) {
            drawFlatMeshGradient(gArrowMesh, gArrowX, gArrowY, &rot, gArrowSize + 100, gColorGreen, gColorWhite);
        }
        if (distanceXZ32(&gPlayerCar->pos, &gExitPos) < 0x400 && gStage == gSkyStage) {
            next = gStage + 1;
            id = gStageInfo[next].level;
            gStage = next;
            gLoadedLevel = -1;
            gEndReason = 0;
            gScoreScreenOn = 0;
            gLevel = id;
        }
    }
    if (area != 0xFF && gSwapPoints[area].vz != 0) {
        gTextOt = 2;
        rot.vz = gPlayerCameraYaw + angleXZ32(&gPlayerCar->pos, &gSwapPoints[area]);
        drawFlatMeshGradient(gArrowMesh, gArrowX, gArrowY, &rot, gArrowSize, gColorBlue, gColorWhite);
    }
    gTextOt = 0;
}
