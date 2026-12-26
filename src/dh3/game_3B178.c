#include "common.h"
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

extern s16 D_800B5D84;
extern Unk800B615C *gSpawners;
s32 SquareRoot0(s32 a);
extern s16 D_800B5D74;
extern SVECTOR gTempPos;
void collideCarWallLines(Unk8001F1DC *p);
extern s32 gFrameCount;
extern SVECTOR gZeroVec;
extern VECTOR gCameraPos;
extern MATRIX gViewMatrix;
extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);
s32 projectPoint(VECTOR *pos);
s16 drawModelAt(void *a, VECTOR *pos, s16 *rot);
s32 drawFlatMesh(Unk80021854_Prim *p, VECTOR *pos, SVECTOR *ang);
extern u16 D_800B5730;
void drawCarShadow(void *p);
void heliCameraTask(void);
void startCrashCamera(void);
extern VECTOR gTempVec2;
extern s16 D_800B613C;
extern u16 D_800B60A4;
extern s16 gLoadedLevel;
void cameraInitTask(void);
s16 randRange(s32);
extern s16 gSinTable[];
extern s32 D_800B56AC;
extern s16 D_800B5DE4;
extern s16 D_800B5DEC;
extern s32 D_800B5CE0;
extern s32 D_800B5F2C;
extern s16 gDebugView;
extern s16 D_800B6184;
extern u8 *gRawFT4Start;
extern void *gNextPrim;
extern s16 gBlastRadius;
extern u8 D_800B61BC[];
extern char *getText(char *);
extern s16 drawText(s32 x, s32 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);
extern s32 GetRCnt(s32 spec);
void collideCarWalls(Unk80026D44 *p);
void collideCarGround(Unk800272DC *p);
void saveCarCorners(Unk80027744 *p);
void *getPackEntry(void *data, s16 i);
s16 updateSuspension(void);
void updateSiren(Unk8002AC94 *p, s16 on);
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
s32 *convertModel(s32 *src, Unk8003A440_Face *f, s32 tex);

typedef struct {
    VECTOR base;
    SVECTOR rot;
    s16 unk18;
    u8 pad1A[4];
    s16 unk1E;
    s16 unk20;
    s16 pad22;
    s32 unk24;
    VECTOR from;
    VECTOR to;
    s16 t;
    s16 unk4A;
} Unk8003B178;

void hoverObjTask(void) {
    Unk8003B178 *o = (Unk8003B178 *)gCurTask->vals;
    VECTOR v;

    v.vx = o->base.vx;
    v.vy = o->base.vy;
    v.vz = o->base.vz;
    lerpVec3((s16 *)&o->from, (s16 *)&o->to, o->t, (s16 *)&v);
    o->t = stepTowards(o->t, 0x1000, gFrameStep * 32);
    if (o->t == 0x1000) {
        o->from.vx = o->to.vx;
        o->from.vy = o->to.vy;
        o->from.vz = o->to.vz;
        o->to.vx = o->base.vx + (s16)randRange(0x1000) - 0x800;
        o->to.vz = o->base.vz + (s16)randRange(0x1000) - 0x800;
        o->to.vy = (s16)getGroundHeight(&o->to);
        o->t = 0;
    }
    v.vy += o->unk18 + ((gSinTable[(gFrameCount << 4) & 0xFF0] * 0x80) >> 12);
    D_800B5DE4 = randRange(2);
    D_800B5DEC = randRange(2);
    if ((s16)drawModelAt((void *)D_801FAB9C, &v, (s16 *)&o->rot) == 0) {
        if (++o->unk4A >= 0x3D) {
            releaseMapObj(o->unk24);
            removeCurrentTask();
            return;
        }
    } else {
        o->unk4A = 0;
    }
    if (distanceXZ32(&v, &gPlayerCar->pos) < 3000) {
        o->unk18 = stepTowards(o->unk18, 0x5DC, gFrameStep * 64);
    } else {
        o->unk18 = stepTowards(o->unk18, 0x200, gFrameStep * 8);
    }
    o->rot.vy += gFrameStep * 128;
    if (o->unk1E-- < 0) {
        o->rot.vz = stepAngleTowards(o->rot.vz, o->unk20, gFrameStep * 8);
        if (o->rot.vz == o->unk20) {
            o->unk1E = randRange(100) + 0x32;
            o->unk20 += 0x800;
        }
    }
}

typedef struct {
    VECTOR pos;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 pad16;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    s16 pad22;
    u8 *unk24;
    VECTOR unk28;
    VECTOR unk38;
    s16 unk48;
    s16 unk4A;
} Unk8003B40C;

void hoverObjTask(void);

void createHoverObj(s16 x, s16 z, u8 *obj) {
    struct Task *t;
    Unk8003B40C *p;

    gTempVec2.vx = (x << 9) + 0x100;
    gTempVec2.vz = (z << 9) + 0x100;
    t = createTaskAfter(gTaskPtrs1[3], hoverObjTask, 0x4C);
    if (t != NULL) {
        obj[4] = 0;
        p = (Unk8003B40C *)t->vals;
        p->unk1E = randRange(100) + 50;
        p->unk20 = (s16)randRange(2) * 0x800;
        p->unk24 = obj;
        p->unk4A = 0;
        p->pos.vx = gTempVec2.vx;
        p->pos.vz = gTempVec2.vz;
        p->pos.vy = (s16)getGroundHeight(&p->pos);
        p->unk28.vx = p->pos.vx;
        p->unk28.vy = p->pos.vy;
        p->unk28.vz = p->pos.vz;
        p->unk38.vx = p->pos.vx;
        p->unk38.vy = p->pos.vy;
        p->unk38.vz = p->pos.vz;
        p->unk48 = 0;
        p->unk12 = 0;
        p->unk10 = 0;
        p->unk14 = 0;
        p->unk18 = 200;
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
} Unk8003B5CC;

extern SVECTOR D_800923E0;
extern SVECTOR D_800923E8;
extern s16 D_800923C4[];
extern s16 D_800B611C;
void skyTask(void);

void skyInitTask(void) {
    Unk8003B5CC *p = (Unk8003B5CC *)gCurTask->vals;
    SVECTOR uv[5] = {{0, 0, 0, 0}, {128, 0, 4, 0}, {0, 64, 16, 0}, {128, 64, 20, 0}, {0, 128, 32, 0}};
    s16 i;
    s16 j;

    D_800923E8.vy = D_800923E0.vy + D_800923C4[D_800B611C];
    p->rot.vx = 0;
    p->rot.vz = 0;
    i = 15;
    do {
        p->rot.vy = i << 8;
        setViewRotation(&p->rot, &gTempMatrix);
        ApplyMatrix(&gTempMatrix, &D_800923E0, &gTempVec);
        p->bottom[i].vx = gTempVec.vx;
        p->bottom[i].vy = gTempVec.vy;
        p->bottom[i].vz = gTempVec.vz;
        ApplyMatrix(&gTempMatrix, &D_800923E8, &gTempVec);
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

typedef struct {
    u8 r0, g0, b0, pad3;
    u8 r1, g1, b1, pad7;
} ColorPair;

extern ColorPair D_800937C4[];

void updateSkyColors(u8 *top, u8 *bottom) {
    s16 t = D_800B5EF4;

    top[0] = lerp12(D_800937C4[D_800B64B4].r0, D_800937C4[D_800B64B4 + 1].r0, t);
    top[1] = lerp12(D_800937C4[D_800B64B4].g0, D_800937C4[D_800B64B4 + 1].g0, t);
    top[2] = lerp12(D_800937C4[D_800B64B4].b0, D_800937C4[D_800B64B4 + 1].b0, t);
    bottom[0] = lerp12(D_800937C4[D_800B64B4].r1, D_800937C4[D_800B64B4 + 1].r1, t);
    bottom[1] = lerp12(D_800937C4[D_800B64B4].g1, D_800937C4[D_800B64B4 + 1].g1, t);
    bottom[2] = lerp12(D_800937C4[D_800B64B4].b1, D_800937C4[D_800B64B4 + 1].b1, t);
    D_800B5EF4 = stepTowards(D_800B5EF4, 0x1000, gFrameStep);
}

typedef struct {
    SVECTOR rot;
    u8 pad8[0x200];
    SVECTOR v[2];
} Unk8003BB68;

extern u8 D_800B60BC[];
extern u8 D_800B63FC[];
extern SVECTOR D_800923F0[];
extern s16 D_800B6084;

void drawSkyGradient(void) {
    Unk8003BB68 *d = (Unk8003BB68 *)gCurTask->vals;
    POLY_G4 *prim = gNextPrim;
    DVECTOR a;
    DVECTOR b;
    s16 i;
    s32 first;
    s32 dx;

    updateSkyColors(D_800B63FC, D_800B60BC);
    D_800B61BC[0] = (D_800B63FC[0] + D_800B60BC[0]) >> 1;
    D_800B61BC[1] = (D_800B63FC[1] + D_800B60BC[1]) >> 1;
    D_800B61BC[2] = (D_800B63FC[2] + D_800B60BC[2]) >> 1;
    d->rot.vy = gCameraRotY;
    setViewRotation(&d->rot, &gTempMatrix);
    i = 1;
    first = 0;
    do {
        ApplyMatrix(&gTempMatrix, &D_800923F0[i + first], &gTempVec);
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
    D_800B6084 = (prim->y1 + prim->y2) >> 1;
    gGteP = prim->y1 * 34;
    if (gGteP > 0x1000) {
        gGteP = 0x1000;
    }
    if (gGteP < 0) {
        gGteP = 0;
    }
    prim->r3 = lerp12(D_800B60BC[0], D_800B63FC[0], gGteP);
    prim->g3 = lerp12(D_800B60BC[1], D_800B63FC[1], gGteP);
    prim->b3 = lerp12(D_800B60BC[2], D_800B63FC[2], gGteP);
    gGteP = prim->y0 * 34;
    if (gGteP > 0x1000) {
        gGteP = 0x1000;
    }
    if (gGteP < 0) {
        gGteP = 0;
    }
    prim->r2 = lerp12(D_800B60BC[0], D_800B63FC[0], gGteP);
    prim->g2 = lerp12(D_800B60BC[1], D_800B63FC[1], gGteP);
    prim->b2 = lerp12(D_800B60BC[2], D_800B63FC[2], gGteP);
    prim->r1 = D_800B60BC[0];
    prim->g1 = D_800B60BC[1];
    prim->b1 = D_800B60BC[2];
    prim->r0 = D_800B60BC[0];
    prim->g0 = D_800B60BC[1];
    prim->b0 = D_800B60BC[2];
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
} Unk8003C014_Tex;

typedef struct {
    u8 pad0[8];
    SVECTOR top[16];
    SVECTOR bottom[16];
} Unk8003C014;

extern s16 D_800B611C;
void drawSkyGradient(void);

void skyTask(void) {
    Unk8003C014 *d = (Unk8003C014 *)gCurTask->vals;
    PackedFT4 *prim;
    PackedFT4 *start;
    s16 i;
    s16 k;

    if ((u32)((u8 *)gNextPrim - gPrimStart) > 0xD733) {
        return;
    }
    drawSkyGradient();
    if (D_800B5D74 != 0) {
        return;
    }
    i = 4;
    prim = gNextPrim;
    k = ((gCameraRotY - 500) & 0xFFF) >> 8;
    start = prim;
    do {
        RotTransPers4(&d->top[k], &d->top[(k + 1) & 0xF], &d->bottom[(k + 1) & 0xF], &d->bottom[k], &prim->xy1, &prim->xy0, &prim->xy2, &prim->xy3, &gGteP, &gGteFlag);
        *(u32 *)&start->uv0 = ((Unk8003C014_Tex *)gTexInfo)[512].uv0;
        *(u32 *)&start->uv1 = ((Unk8003C014_Tex *)gTexInfo)[512].uv1;
        *(u16 *)&start->uv2 = ((Unk8003C014_Tex *)gTexInfo)[512].uv2;
        *(u16 *)&start->uv3 = ((Unk8003C014_Tex *)gTexInfo)[512].uv3;
        SetPolyFT4(prim);
        SetShadeTex(prim, 1);
        k = (k + 1) % 16;
        AddPrim(gCurOt + 0x3FE, start++);
        prim++;
    } while (i--);
    gNextPrim = prim;
    if (D_800B611C == 1 || D_800B611C == 4 || gOptions->unk1A != 0) {
        cloudsTask();
    }
}

extern s16 D_800B6084;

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
        prim->y2 = prim->y3 = D_800B6084 + 0x50;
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
        prim->y2 = prim->y3 = D_800B6084 + 0x5A;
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

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
} Unk8003C5C0;

s32 isHitByPlayer(Unk8003C5C0 *obj) {
    return -(distanceXZ32(&gPlayerCar->pos, &obj->pos) < 350);
}

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
    u8 pad20[0x83];
    u8 unkA3;
} Unk8003C5F0;

void sinkInWater(Unk8003C5F0 *obj) {
    if ((getMapCell(&obj->pos) >> 12) == 15 && obj->unkA3 != 5) {
        obj->unkA3 = 5;
        obj->pos.vy -= 0x40;
    }
}

void playCitizenHitSpeech(void) {
    if ((s16)randRange(2)) {
        if (randRange(13) & 2) {
            D_800B64CC = randRange(2) + 0x30;
        } else {
            gSpeechLocked = randRange(2) + 0x2E;
        }
    }
}

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
    SVECTOR rot;
    u8 pad28[0x38];
    s16 flingX;
    s16 flingY;
    s16 flingZ;
    u8 pad66[6];
    s16 timer;
    u8 pad6E[2];
    s32 mapObj;
    s16 offscreenTime;
    u8 pad76[2];
    u8 anim[0x2B];
    u8 bodyType;
    u8 padA4[0xE];
    s16 unkB2;
    s16 unkB4;
    s16 padB6;
    s16 spawner;
    u8 padBA[6];
    VECTOR home;
} Unk8003C6B8;

struct Unk8003BA6C_Task;

void citizenFlyTask(void);
void initAnim();
void setAnim();

void createThrownCitizen(VECTOR *pos) {
    struct Task *t = (struct Task *)createTask(citizenFlyTask, 0x31, 0xD0);
    Unk8003C6B8 *p;

    if (t == NULL) {
        return;
    }
    p = (Unk8003C6B8 *)t->vals;
    p->spawner = -1;
    p->mapObj = 0;
    p->pos.vx = (s16)randRange(0x100) + pos->vx - 0x80;
    p->unkB4 = p->pos.vz = (s16)randRange(0x100) + pos->vz - 0x80;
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
    p->unkB2 = -1;
    p->timer = 30;
}

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
    SVECTOR rot;
    u8 pad28[0x28];
    s16 unk50;
    s16 targetYaw;
    u8 pad54[0xC];
    s16 flingX;
    s16 flingY;
    s16 flingZ;
    u8 pad66[6];
    s16 timer;
    u8 pad6E[2];
    s32 mapObj;
    s16 offscreenTime;
    u8 pad76[2];
    u8 anim[0x14];
    s16 animFlags;
    u8 pad8E[0x15];
    u8 bodyType;
    u8 padA4[0xC];
    s16 unkB0;
    s16 unkB2;
    s16 unkB4;
    s16 unkB6;
    s16 spawner;
    s16 unkBA;
} Unk8003D7E4;

s16 checkCitizenBlast(void *obj) {
    Unk8003D7E4 *p = obj;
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
        p->unkB2 = -1;
        p->timer = 0x1E;
        return -1;
    }
    if (D_800B5DD4 != 0 && distanceXZ32(&p->pos, &gCameraPos) > D_800B5DD4) {
        setAnim(p->anim, (s16)randRange(3) + 6, 0, 0x54, 2);
        p->flingX = D_800B5D54.vx;
        p->flingZ = D_800B5D54.vz;
        p->flingY = randRange(16) + 0x30;
        p->unkB2 = -1;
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
    Unk8003D7E4 *p = (Unk8003D7E4 *)gCurTask->vals;

    p->rot.vy = stepAngleTowards(p->rot.vy, (s16)angleXZ32(&p->pos, &gPlayerCar->pos), 0x80);
    if (advanceAnim(p->anim)) {
        if (p->unkB2 != 0) {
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
            releaseMapObj(p->mapObj);
            setSpawnerObj(p->spawner, p->unkBA);
            gCitizenCount--;
            removeCurrentTask();
            return;
        }
    } else {
        p->offscreenTime = 0;
        gCurTask->unk2C = 0;
    }
    if ((s16)isHitByPlayer((Unk8003C5C0 *)p)) {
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
    Unk8003D7E4 *p = (Unk8003D7E4 *)gCurTask->vals;
    SVECTOR step = {0, 0, -8, 0};
    s16 h;

    if (distanceXZ32(&gCameraPos, &p->pos) > 0x2000) {
        releaseMapObj(p->mapObj);
        setSpawnerObj(p->spawner, p->unkBA);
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
            releaseMapObj(p->mapObj);
            setSpawnerObj(p->spawner, p->unkBA);
            gCitizenCount--;
            removeCurrentTask();
            return;
        }
    } else {
        p->offscreenTime = 0;
        gCurTask->unk2C = 0;
    }
    if ((s16)isHitByPlayer((Unk8003C5C0 *)p)) {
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

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
    SVECTOR rot;
    u8 pad28[0x2A];
    s16 targetYaw;
    u8 pad54[0x18];
    s16 timer;
    u8 pad6E[0xA];
    u8 anim[4];
} Unk8003CFE0_Obj;

s32 moveCitizenOnGround(Unk8003CFE0_Obj *o);
s16 drawCharacter(VECTOR *v, SVECTOR *rot, int a, int b, void *obj);
void citizenCrossTask();

void citizenTurnTask(void) {
    Unk8003CFE0_Obj *o = (Unk8003CFE0_Obj *)gCurTask->vals;
    SVECTOR step = {0, 0, -4, 0};

    o->rot.vy = stepAngleTowards(o->rot.vy, o->targetYaw, 0x40);
    o->timer = 0x50;
    transformPoint32(&o->rot, &step, &o->pos, &o->pos);
    o->pos.vy = (s16)getGroundHeight(&o->pos);
    moveCitizenOnGround(o);
    advanceAnim(o->anim);
    drawCharacter(&o->pos, &o->rot, 0x1000, 0x280, o->anim);
    if ((s16)isHitByPlayer((Unk8003C5C0 *)o)) {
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
    Unk8003D7E4 *p = (Unk8003D7E4 *)gCurTask->vals;
    SVECTOR probe = {0, 0, -0xC8, 0};
    SVECTOR step = {0, 0, -0xC, 0};
    s32 t;

    if ((s16)drawCharacter(&p->pos, &p->rot, 0x1000, 0x280, p->anim) < 4) {
        if (p->offscreenTime++ >= 0x1F) {
            releaseMapObj(p->mapObj);
            setSpawnerObj(p->spawner, p->unkBA);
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
    if ((s16)isHitByPlayer((Unk8003C5C0 *)p)) {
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
            transformPoint32((SVECTOR *)&p->unk50, &probe, &p->pos, &gTempVec2);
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
    if (p->unkB0 != 0 && --p->unkB0 == 0) {
        citizenLookAsideTask();
    }
    if ((s16)checkCitizenScared(p)) {
        gCurTask->func = startCitizenFlee;
    }
    if ((s16)checkCitizenBlast(p)) {
        gCurTask->func = citizenFlyTask;
    }
}

typedef struct {
    u8 pad0[0xC];
    s16 unkC;
    s16 unkE;
    u8 pad10[0x18];
    s32 unk28;
    u8 pad2C[4];
    s32 unk30;
    u8 pad34[4];
    s16 unk38;
    u8 pad3A[2];
    s16 unk3C;
} Unk8003D55C;

void setCitizenSize(Unk8003D55C *p) {
    p->unk28 = 0x32000;
    p->unk30 = 0x32000;
    p->unk38 = 0;
    p->unk3C = 0;
    p->unkC = 0;
    p->unkE = 0;
}

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    u8 pad26[0x46];
    s16 unk6C;
    u8 pad6E[6];
    s16 unk74;
    u8 pad76[2];
    u8 anim[0x20];
    u8 pad98[0x18];
    s16 unkB0;
    s16 unkB2;
    s16 unkB4;
    s16 unkB6;
} Unk8003D580;

void citizenInitTask(void) {
    Unk8003D580 *p = (Unk8003D580 *)gCurTask->vals;

    p->unk20 = 0;
    p->unk22 = randRange(0x1000) & 0xC00;
    p->unk24 = 0;
    p->unk6C = 20;
    p->unkB2 = 0;
    p->unkB6 = 0;
    if ((s16)randRange(0x24) <= 0) {
        p->unkB0 = randRange(10) + 1;
    } else {
        p->unkB0 = 0;
    }
    p->unk74 = 0;
    initAnim(p->anim);
    setAnim(p->anim, 4, 0, 0x54, 4);
    setAnim(p->anim, (s16)randRange(2) + 1, 0, 0x54, 4);
    setCitizenSize((Unk8003D55C *)p);
    p->unkB4 = getGroundHeight(&p->pos);
    gCurTask->func = citizenCrossTask;
}

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Unk8003D688_Pos;

typedef struct {
    u8 pad0[0x10];
    Unk8003D688_Pos pos;
    u8 pad1C[0x54];
    void *mapObj;
    u8 pad74[0x44];
    s16 spawner;
    u8 padBA[6];
    Unk8003D688_Pos home;
} Unk8003D688_Obj;

typedef struct {
    u8 pad0[8];
    u16 unk8;
} Unk8003D688_Cell;

typedef struct {
    u8 pad0[4];
    u8 unk4;
} Unk8003D688_Src;

extern u16 D_800B851A[];
extern u16 D_800B851C;
extern u16 D_800B8526;
extern s32 gRandSeed;
extern Unk8003D688_Cell *D_800B5D7C;

void createRoadCitizen(s32 x, s32 z, Unk8003D688_Src *src) {
    struct Task *t;
    Unk8003D688_Obj *o;
    s16 gx;
    s16 gz;
    s32 f;

    f = (u16)gRandSeed & 0x1FF;
    gx = ((x - D_800B851A[0]) << 9) + f;
    gz = ((z - D_800B851C) << 9) + f;
    if ((D_800B5D7C[(gx >> 8) + (D_800B851A[0] << 1) + D_800B8526 * ((gz >> 8) + (D_800B851C << 1))].unk8 & 0xF000) == 0x1000) {
        t = (struct Task *)createTask(citizenInitTask, 0x31, 0xD0);
        if (t != NULL) {
            o = (Unk8003D688_Obj *)t->vals;
            o->mapObj = src;
            o->pos.x = gx;
            o->pos.z = gz;
            o->pos.y = (s16)getGroundHeight(&o->pos) + 0x80;
            o->home.x = o->pos.x;
            o->home.y = o->pos.y;
            o->home.z = o->pos.z;
            src->unk4 = 0;
            o->spawner = -1;
            setCitizenSize((Unk8003D55C *)o);
        }
    }
}

void citizenLandTask(void) {
    Unk8003D7E4 *p = (Unk8003D7E4 *)gCurTask->vals;

    p->pos.vx += p->flingX;
    p->pos.vz += p->flingZ;
    p->flingX = stepTowards(p->flingX, 0, 8);
    p->flingZ = stepTowards(p->flingZ, 0, 8);
    p->pos.vy = (s16)getGroundHeight(&p->pos);
    moveCitizenOnGround((Unk8003CFE0_Obj *)p);
    if ((s16)drawCharacter(&p->pos, &p->rot, 0x1000, 0x280, p->anim) < 4) {
        if (p->offscreenTime++ >= 0x1F) {
            releaseMapObj(p->mapObj);
            setSpawnerObj(p->spawner, p->unkBA);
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
    Unk8003D7E4 *p = (Unk8003D7E4 *)gCurTask->vals;
    s32 y;

    p->pos.vx += p->flingX * gFrameStep;
    p->pos.vz += p->flingZ * gFrameStep;
    p->pos.vy += p->flingY * gFrameStep;
    if (distanceXZ32(&gCameraPos, &p->pos) > 0x2000) {
        releaseMapObj(p->mapObj);
        setSpawnerObj(p->spawner, p->unkBA);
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
    if (p->timer-- < 0 && p->pos.vy - (s16)y < 100 && (s16)isHitByPlayer((Unk8003C5C0 *)p)) {
        gCurTask->func = citizenHitTask;
        citizenHitTask();
        return;
    }
    y = getGroundHeight(&p->pos);
    drawCharacter(&p->pos, &p->rot, 0x1000, 0x280, p->anim);
    if (p->pos.vy < (s16)y) {
        if ((s16)y - p->unkB4 > 0x40) {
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
    Unk8003D7E4 *p = (Unk8003D7E4 *)gCurTask->vals;
    s32 dx;
    s32 dz;
    s32 d;
    s16 k;
    s32 a;

    playFadingSoundFrom((s16)randRange(3), &p->pos, (s16)randRange(8) + 4);
    playFadingSoundFrom(5, &p->pos, 0x20);
    addPendingScore(-1000);
    playCitizenHitSpeech();
    a = ((s16)(angleXZ32(&p->pos, &gPlayerCar->pos) - gPlayerCar->rotY) << 20) >> 20;
    if ((s16)(a < 0 ? -a : a) < 0x200) {
        if (gPlayerCar->unk196 != 0) {
            k = lerp12(0, 0xF, gSaveData->gore);
            if (k != 0) {
                createBloodTracks(gTaskPtrs1[3], k);
            }
        } else {
            createWindscreenBlood();
        }
    }
    if (p->unkB6 != 0) {
        createScatter(&p->pos);
        p->unkB6 = 0;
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
    p->flingX = (((gPlayerCar->velX >> 5) * 375) >> 8) + dx;
    p->flingZ = (((gPlayerCar->velZ >> 5) * 375) >> 8) + dz;
    p->flingY = randRange(0x20) + 8;
    gPlayerCar->pitch = 0x1400;
    gPlayerCar->roll = 0xA00;
    gPlayerCar->velX = (gPlayerCar->velX * 225) >> 8;
    gPlayerCar->velZ = (gPlayerCar->velZ * 225) >> 8;
    shakePlayerCar();
    p->unkB2 = -1;
    gCurTask->func = citizenFlyTask;
    citizenFlyTask();
}

void citizenStepAsideTask(void) {
    Unk8003D7E4 *p = (Unk8003D7E4 *)gCurTask->vals;
    SVECTOR step = {0, 0, -0x18, 0};

    if ((getMapCell(&p->pos) >> 12) == 0xE) {
        if (p->unkB0 != 0) {
            gCurTask->func = citizenCrossTask;
            p->targetYaw = p->rot.vy + 0x400 + (s16)randRange(2) * 0x800;
            p->unkB0 = 0;
            setAnim(p->anim, (s16)randRange(2) + 1, 0, 0x54, 4);
        }
    } else {
        p->unkB0 = -1;
    }
    p->pos.vy = (s16)getGroundHeight(&p->pos);
    p->rot.vy = stepAngleTowards(p->rot.vy, p->targetYaw, 0xA0);
    advanceAnim(p->anim);
    transformPoint32(&p->rot, &step, &p->pos, &p->pos);
    moveCitizenOnGround(p);
    if ((s16)drawCharacter(&p->pos, &p->rot, 0x1000, 0x280, p->anim) < 4) {
        if (p->offscreenTime++ >= 0x1F) {
            releaseMapObj(p->mapObj);
            setSpawnerObj(p->spawner, p->unkBA);
            gCitizenCount--;
            removeCurrentTask();
            return;
        }
    } else {
        p->offscreenTime = 0;
        gCurTask->unk2C = 0;
    }
    if ((s16)isHitByPlayer((Unk8003C5C0 *)p)) {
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

typedef struct {
    u8 pad0[0x10];
    VECTOR unk10;
    u8 pad20[2];
    u16 unk22;
    u8 pad24[0x2E];
    u16 unk52;
    u8 pad54[0x68];
    s16 unkBC;
} Unk8003E25C;

s32 checkCitizenScared(Unk8003E25C *p) {
    s32 a;
    s32 r;

    if (!(gMaskR1[2] & gPadMapped[0]) && !(gMaskR1[0] & gPadMapped[0])) {
        return 0;
    }
    if ((s16)randRange(5) != 0) {
        return 0;
    }
    if (distanceXZ32(&p->unk10, &gPlayerCar->pos) < 0x17D1) {
        a = angleXZ32(&p->unk10, &gPlayerCar->pos);
        r = gPlayerCar->rotY;
        if (((a - r) << 20) < 0) {
            p->unk52 = r + 0x600;
        } else {
            p->unk52 = r - 0x600;
        }
        p->unkBC = ((p->unk22 - p->unk52) << 20) >> 20;
        return -1;
    }
    return 0;
}

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
    u8 pad20[0xA0];
    VECTOR prev;
} Unk8003E35C;

s32 moveCitizenOnGround(Unk8003CFE0_Obj *o) {
    Unk8003E35C *p = (Unk8003E35C *)o;
    s16 h, h2, d;

    h = getGroundHeight(&p->pos);
    h2 = getGroundHeight(&p->prev);
    d = h - h2;
    if (h > 3000 || d > 0x80) {
        p->pos.vx = p->prev.vx;
        p->pos.vy = p->prev.vy;
        p->pos.vz = p->prev.vz;
        p->pos.vy = h2;
        return -1;
    }
    p->pos.vy = h;
    p->prev.vx = p->pos.vx;
    p->prev.vy = p->pos.vy;
    p->prev.vz = p->pos.vz;
    return 0;
}

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
    SVECTOR rot;
    u8 pad28[0x2A];
    s16 targetYaw;
    u8 pad54[0x1C];
    s32 mapObj;
    s16 offscreenTime;
    u8 pad76[2];
    u8 anim[0x40];
    s16 spawner;
    s16 unkBA;
    s16 avoidDir;
} Unk8003E40C;

extern SVECTOR D_800B57F8;

void citizenFleeTask(void) {
    Unk8003E40C *o = (Unk8003E40C *)gCurTask->vals;
    SVECTOR step = {0, 0, -0x3C, 0};
    SVECTOR probe = D_800B57F8;

    o->rot.vy = stepAngleTowards(o->rot.vy, o->targetYaw, 0x200);
    advanceAnim(o->anim);
    transformPoint32(&o->rot, &probe, &o->pos, &gTempVec2);
    if ((s16)moveCitizenOnGround((Unk8003CFE0_Obj *)o)) {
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
            releaseMapObj(o->mapObj);
            setSpawnerObj(o->spawner, o->unkBA);
            gCitizenCount--;
            removeCurrentTask();
            return;
        }
    } else {
        o->offscreenTime = 0;
        gCurTask->unk2C = 0;
    }
    if ((s16)isHitByPlayer((Unk8003C5C0 *)o)) {
        gCitizensHit++;
        gCurTask->func = citizenHitTask;
        citizenHitTask();
    }
}

INCLUDE_SDATA("asm/dh3/nonmatchings/game_3B178", D_800B57F8);

INCLUDE_SDATA("asm/dh3/nonmatchings/game_3B178", D_800B5800);

void citizenFleeTask(void);

void startCitizenFlee(void) {
    setAnim((u8 *)gCurTask->vals + 0x78, 0, 0, 0x78, 4);
    gCurTask->func = citizenFleeTask;
    citizenFleeTask();
}

extern CVECTOR D_800B5800;

void citizenTurnTask(void);
void citizenStepAsideTask(void);

void citizenLookAsideTask() {
    Unk8003D7E4 *p = (Unk8003D7E4 *)gCurTask->vals;
    CVECTOR col = D_800B5800;
    s16 d;

    p->targetYaw = -1;
    for (d = 0x100; d < 0x800; d += 0x100) {
        gTempVec2.vx = p->pos.vx + d;
        gTempVec2.vz = p->pos.vz;
        if (D_80091E0C[getMapCell(&gTempVec2) >> 12]) {
            p->targetYaw = 0x400;
            break;
        }
        gTempVec2.vx = p->pos.vx - d;
        gTempVec2.vz = p->pos.vz;
        if (D_80091E0C[getMapCell(&gTempVec2) >> 12]) {
            p->targetYaw = 0xC00;
            break;
        }
        gTempVec2.vx = p->pos.vx;
        gTempVec2.vz = p->pos.vz - d;
        if (D_80091E0C[getMapCell(&gTempVec2) >> 12]) {
            p->targetYaw = 0;
            break;
        }
        gTempVec2.vx = p->pos.vx;
        gTempVec2.vz = p->pos.vz + d;
        if (D_80091E0C[getMapCell(&gTempVec2) >> 12]) {
            p->targetYaw = 0x800;
            break;
        }
    }
    if (p->targetYaw == -1) {
        return;
    }
    setAnim(p->anim, 0, 0, 0x54, 4);
    p->unkB0 = 0;
    if (distanceXZ32(&gPlayerCar->pos, &p->pos) < 0x400 && absInt(((s16)(angleXZ32(&p->pos, &gPlayerCar->pos) - p->targetYaw) << 20) >> 20) < 0x2BC) {
        p->targetYaw = (p->rot.vy + 0x800) & 0xFFF;
        setAnim(p->anim, (s16)randRange(2) + 1, 0, 0x54, 4);
        gCurTask->func = citizenTurnTask;
        return;
    }
    gCurTask->func = citizenStepAsideTask;
}

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
    SVECTOR rot;
    u8 pad28[0x4C];
    s16 unk74;
    u8 pad76[2];
    u8 unk78[4];
} Unk8003E92C_Obj;

void standingCitizenTask(void) {
    Unk8003E92C_Obj *o = (Unk8003E92C_Obj *)gCurTask->vals;
    s32 d = distanceXZ32((VECTOR *)((u8 *)gPlayerCar + 0x10), &o->pos);
    CVECTOR c = D_800B5800;

    if ((s16)isHitByPlayer((Unk8003C5C0 *)o)) {
        gCurTask->func = citizenHitTask;
        citizenHitTask();
        return;
    }
    if (d < 0x400) {
        gCurTask->func = citizenLookAsideTask;
    }
    advanceAnim(o->unk78);
    if ((s16)drawCharacter(&o->pos, &o->rot, 0x1000, 0x280, o->unk78) < 4) {
        if (o->unk74++ > 20) {
            removeCurrentTask();
            return;
        }
    } else {
        o->unk74 = 0;
    }
    if ((s16)checkCitizenScared((Unk8003E25C *)o)) {
        gCurTask->func = startCitizenFlee;
    }
    if ((s16)checkCitizenBlast(o)) {
        gCurTask->func = citizenFlyTask;
    }
}

typedef struct {
    s16 v[4];
} Unk800B5804;

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
    SVECTOR rot;
    u8 pad28[0x48];
    s32 mapObj;
    s16 offscreenTime;
    u8 pad76[2];
    u8 anim[0x1E];
    s16 unk96;
    u8 pad98[0x1E];
    s16 unkB6;
    s16 spawner;
    u8 padBA[6];
    s32 home[3];
} Unk8003EAA4_Obj;

extern Unk800B5804 D_800B5804;

void standingCitizenTask(void);

void createStandingCitizen(VECTOR *src) {
    Unk800B5804 v = D_800B5804;
    struct Task *t;
    Unk8003EAA4_Obj *o;

    t = (struct Task *)createTask(standingCitizenTask, 0x31, 0xD0);
    if (t == NULL) {
        return;
    }
    o = (Unk8003EAA4_Obj *)t->vals;
    o->spawner = -1;
    o->mapObj = 0;
    o->pos.vx = src->vx;
    o->pos.vz = src->vz;
    o->pos.vy = (s16)getGroundHeight(&o->pos);
    o->rot.vx = 0;
    o->rot.vz = 0;
    o->rot.vy = 0x800;
    o->unkB6 = 0;
    o->home[0] = o->pos.vx;
    o->home[1] = o->pos.vy;
    o->home[2] = o->pos.vz;
    transformPoint32(&o->rot, (SVECTOR *)&v, &o->pos, &o->pos);
    o->offscreenTime = 0;
    initAnim(o->anim);
    setRandomLook(o->anim);
    o->unk96 = gLooks[(s16)randRange(16)].headTex * 40;
    setAnim(o->anim, 15, 0, 0x54, 4);
}

INCLUDE_SDATA("asm/dh3/nonmatchings/game_3B178", D_800B5804);

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
    SVECTOR rot;
    u8 pad28[0x48];
    s32 mapObj;
    s16 offscreenTime;
    u8 pad76[2];
    u8 anim[0x40];
    s16 spawner;
    s16 unkBA;
} Unk8003EC04;

void idleCitizenTask(void) {
    Unk8003EC04 *o = (Unk8003EC04 *)gCurTask->vals;
    s32 dist;
    CVECTOR col;

    dist = distanceXZ32(&gPlayerCar->pos, &o->pos);
    col = D_800B5800;
    if ((s16)isHitByPlayer((Unk8003C5C0 *)o)) {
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
            releaseMapObj(o->mapObj);
            setSpawnerObj(o->spawner, o->unkBA);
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

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
    SVECTOR rot;
    u8 pad28[0x48];
    u8 *owner;
    s16 offscreenTime;
    u8 pad76[2];
    u8 anim[0x3E];
    s16 unkB6;
    s16 spawner;
    s16 unkBA;
    u8 padBC[4];
    VECTOR home;
} Unk8003EEE4;

void createIdleCitizen(s16 a, s16 b, u8 *c, s16 d, s16 e) {
    SVECTOR off = D_800B57F8;
    struct Task *t = (struct Task *)createTask(idleCitizenTask, 0x31, 0xD0);
    Unk8003EEE4 *p;

    if (t != NULL) {
        p = (Unk8003EEE4 *)t->vals;
        p->owner = c;
        p->spawner = e;
        if (e != -1) {
            p->unkBA = gSpawners[e].obj;
            gSpawners[e].obj = -1;
        }
        p->pos.vx = (a << 9) + 0x100;
        p->pos.vz = (b << 9) + 0x100;
        p->pos.vy = (s16)getGroundHeight(&p->pos);
        p->rot.vx = 0;
        p->rot.vz = 0;
        p->rot.vy = (d << 16) >> 7;
        p->unkB6 = 0;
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

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
    SVECTOR rot;
    u8 pad28[0x48];
    s32 mapObj;
    s16 offscreenTime;
    s16 pad76;
    u8 obj[0x40];
    s16 spawner;
    s16 unkBA;
} Unk8003F0FC;

void posedCitizenTask(void) {
    Unk8003F0FC *p = (Unk8003F0FC *)gCurTask->vals;

    advanceAnim(p->obj);
    if (drawCharacter(&p->pos, &p->rot, 0x1000, 0x280, p->obj) < 4) {
        if (++p->offscreenTime > 10) {
            releaseMapObj(p->mapObj);
            setSpawnerObj(p->spawner, p->unkBA);
            removeCurrentTask();
            return;
        }
    } else {
        p->offscreenTime = 0;
    }
    if ((s16)isHitByPlayer((Unk8003C5C0 *)p)) {
        gCitizensHit++;
        gCurTask->func = citizenHitTask;
        citizenHitTask();
        return;
    }
    if ((s16)checkCitizenScared((Unk8003E25C *)p)) {
        gCurTask->func = startCitizenFlee;
    }
    if (checkCitizenBlast(p)) {
        gCurTask->func = citizenFlyTask;
    }
}

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
    SVECTOR rot;
    u8 pad28[0x48];
    u8 *owner;
    s16 unk74;
    u8 pad76[2];
    u8 unk78[0x3E];
    s16 unkB6;
    s16 unkB8;
    u8 padBA[6];
    VECTOR home;
} Unk8003F254;

extern u8 D_80092400[];

void posedCitizenTask(void);

void createPosedCitizen(s16 x, s16 z, u8 *owner, s16 kind) {
    struct Task *t;
    Unk8003F254 *p;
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
    p = (Unk8003F254 *)t->vals;
    p->owner = owner;
    p->unkB8 = -1;
    p->pos.vx = (x << 9) + 0x100;
    p->pos.vz = (z << 9) + 0x100;
    p->pos.vy = (s16)getGroundHeight(&p->pos);
    p->unkB6 = 0;
    p->rot.vx = 0;
    p->rot.vz = 0;
    p->rot.vy = (kind >> 8) << 9;
    p->unk74 = 0;
    p->home.vx = p->pos.vx;
    p->home.vy = p->pos.vy;
    p->home.vz = p->pos.vz;
    if (owner != NULL) {
        owner[4] = 0;
    }
    initAnim(p->unk78);
    setAnim(p->unk78, D_80092400[type], 0, 0x54, 4);
    setRandomLook(p->unk78);
    if (D_80092400[type] == 16 && (s16)randRange(2)) {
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
    s16 unk50;
    s16 pad52;
    s16 unk54;
    u8 pad56[0xA];
    s32 unk60;
    s32 unk64;
    s32 unk68;
    u8 pad6C[4];
    SVECTOR unk70[32];
    SVECTOR unk170[32];
} Unk8003F464;

void scatterTask(void);
void initScatter();

void createScatter(VECTOR *pos) {
    Unk8003BA6C_Task *t;
    Unk8003F464 *p;

    t = createTask(scatterTask, 0x31, 0x2B4);
    if (t != NULL) {
        p = (Unk8003F464 *)t->data;
        p->unk50 = (gPlayerCar->velX >> 5) * 625 >> 9;
        p->unk54 = (gPlayerCar->velZ >> 5) * 625 >> 9;
        initScatter(p, t);
        p->unk60 = pos->vx;
        p->unk64 = pos->vy;
        p->unk68 = pos->vz;
    }
}

typedef struct {
    u8 pad0[0x1A0];
    s32 unk1A0;
} Unk8003F540;

void releaseMapObj(s32 arg);

void removeEnemyCar(void) {
    releaseMapObj(((Unk8003F540 *)gCurTask->vals)->unk1A0);
    removeCurrentTask();
}

extern s32 D_801CA298[];

void clearEnemyIds(void) {
    s16 i = 3;

    do {
        D_801CA298[i] = 0;
    } while (i--);
}

s16 countEnemyIds(void) {
    s16 n = 0;
    s16 i = 3;

    do {
        if (D_801CA298[i] != 0) {
            n++;
        }
    } while (i--);
    return n;
}

void removeEnemyId(s32 v) {
    s16 i = 3;

    do {
        if (D_801CA298[i] == v) {
            D_801CA298[i] = 0;
            break;
        }
    } while (i--);
}

extern s16 D_800B6204[];

void addEnemyId(s32 id, s16 val) {
    s16 i;

    i = 3;
    do {
        if (D_801CA298[i] == id) {
            return;
        }
    } while (i--);
    i = 3;
    do {
        if (D_801CA298[i] == 0) {
            D_801CA298[i] = id;
            D_800B6204[i] = val;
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
    D_800B6234 = gLoadPtr;
    gLoadPtr = (s32 *)alignEnd((s32)gLoadPtr, gCopySize);
    gCurTask->saved = gCurTask->func;
    gCurTask->func = copyDataTask;
}

extern s16 D_800B609C;

s32 measurePath(PathPoint *p, s32 *dst, s16 n);

void initPaths(void) {
    s32 cnt;
    s16 i;
    s16 k;

    D_800B609C = 0;
    i = ((s16 *)D_800B6234)[0] / 4;
    if (i == 0) {
        return;
    }
    i--;
    do {
        k = i << 2;
        D_800B8540[i] = (Unk800B8540 *)((s16 *)D_800B6234 + ((s16 *)D_800B6234)[k]);
        cnt = ((u16 *)D_800B6234)[k + 1];
        D_800BA628[i] = cnt;
        if ((u32)(cnt - 1) >= 0x200) {
            D_800B609C = -1;
            return;
        }
        D_801F7540[i] = gLoadPtr;
        D_8018C990[i] = measurePath((PathPoint *)D_800B8540[i], gLoadPtr, D_800BA628[i]);
        gLoadPtr = (s32 *)alignEnd((s32)gLoadPtr, D_800BA628[i] * 8);
    } while (i--);
}

void placeOnPath(Unk80040450 *p) {
    Unk800B8540 *e = D_800B8540[p->path];

    p->pathPoint = 1;
    p->posFxX = e->x << 5;
    p->posFxZ = e->z << 5;
    p->unk10.vx = p->posFxX >> 5;
    p->unk10.vz = p->posFxZ >> 5;
    p->posFxY = (s16)getGroundHeight(&p->unk10) << 5;
    p->unk10.vy = p->posFxY >> 5;
    gTempVec2.vx = e->targetX;
    gTempVec2.vz = e->targetZ;
    p->rotY = angleXZ32(&gTempVec2, &p->unk10);
    p->unk15E = 0;
    p->unk16A = 0;
    p->unk16E = 0;
    p->swayX = 0;
    p->swayXSpeed = 0;
    p->swayZ = 0;
    p->swayZSpeed = 0;
}

typedef struct {
    s32 x;
    s32 z;
} Unk8003FA90;

s16 steerToPath(Unk80040450 *p) {
    Unk8003FA90 *tbl = (Unk8003FA90 *)D_800B8540[p->path];
    s32 a;
    s32 d;
    s16 r;

    p->padHeld = 0;
    gTempVec2.vx = tbl[p->pathPoint].x;
    gTempVec2.vz = tbl[p->pathPoint].z;
    a = angleXZ32(&gTempVec2, &p->unk10);
    d = ((a - (u16)p->rotY - p->steer * 2) << 20) >> 20;
    r = absInt(d);
    if (gGameMode != 5) {
        p->rotY = stepAngleTowards(p->rotY, (s16)a, 0x40);
    } else if (r < 0x20) {
        p->steer = stepTowards(p->steer, 0, 0x20);
    } else if (d < 0) {
        p->steer = stepTowards(p->steer, -0x80, 0x10);
    } else {
        p->steer = stepTowards(p->steer, 0x80, 0x10);
    }
    return r;
}

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
    u8 pad20[0x144];
    void (*unk164)(void);
    u8 pad168[0x34];
    s16 unk19C;
    u8 pad19E[0x28];
    s16 unk1C6;
} Unk8003FBDC;

s32 enemyChaseThink();

void enemyWaitThink(void) {
    Unk8003FBDC *p = (Unk8003FBDC *)gCurTask->vals;

    drawBombMarker();
    if (distanceXZ32(&p->pos, &gPlayerCar->pos) < 4000) {
        p->unk19C = lerp12(4, 9, gStage << 8);
        p->unk1C6 = 1;
        p->unk164 = enemyChaseThink;
    }
}

// NON_MATCHING: register choice, 8 instructions
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh3/nonmatchings/game_3B178", chooseEnemySpeed);
#else
typedef struct {
    u8 pad0[8];
    s16 type;
    u8 padA[6];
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
    u8 padAA[0xA2];
    s16 airTime;
    u8 pad14E[0x4C];
    s16 unk19A;
    u8 pad19C[0x2A];
    s16 enemyKind;
    u8 pad1C8[0x18];
    s16 height;
} Unk8003FC58;

s32 chooseEnemySpeed(s32 d, s16 a) {
    Unk8003FC58 *p = (Unk8003FC58 *)gCurTask->vals;
    s32 dist;
    Unk80092480 *c = &gCarStats[gPlayerCar->type];
    s16 ang;
    s16 turn;
    s32 v;
    s16 half;
    s32 r;

    turn = a;
    ang = abs(((angleXZ32(&p->pos, &((Unk8003FC58 *)gPlayerCar)->pos) - (u16)p->rotY) << 20) >> 20);
    if (p->enemyKind == 6) {
        if (ang < 0x400) {
            v = p->speed + lerp12(0x5F4, -0x400, distanceXZ32(&p->pos, &((Unk8003FC58 *)gPlayerCar)->pos));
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
        if (((Unk8003FC58 *)gPlayerCar)->airTime > 8) {
            r = distanceXZ32(&p->pos, &((Unk8003FC58 *)gPlayerCar)->pos);
            v = ((Unk8003FC58 *)gPlayerCar)->speed;
            if (r < 0x100) {
                p->speed = v;
                p->velX = ((Unk8003FC58 *)gPlayerCar)->velX;
                p->velZ = ((Unk8003FC58 *)gPlayerCar)->velZ;
                p->posFx.vx = stepTowards(p->posFx.vx, ((Unk8003FC58 *)gPlayerCar)->posFx.vx, 0x200);
                p->posFx.vz = stepTowards(p->posFx.vz, ((Unk8003FC58 *)gPlayerCar)->posFx.vz, 0x200);
            } else if (ang > 0x400) {
                stepTowards(p->speed, v + 0x400, 0x200);
                p->speed = v + 0x100;
            } else {
                p->speed = stepTowards(p->speed, 0x100, 0x100);
            }
        } else {
            v = distanceXZ32(&p->pos, &((Unk8003FC58 *)gPlayerCar)->pos);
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
            v = ((Unk8003FC58 *)gPlayerCar)->speed + 0x400;
            if (turn > 0x200) {
                v = 0x80;
            }
            p->speed = v;
            if (ang > 0x5F4) {
                if (abs(((u16)((Unk8003FC58 *)gPlayerCar)->rotY - (u16)p->rotY) << 20 >> 20) < 0x400) {
                    p->unk19A = 0x400;
                }
            }
            return -1;
        }
        v = distanceXZ32(&p->pos, &((Unk8003FC58 *)gPlayerCar)->pos);
        half = *(s16 *)((u8 *)c + 0x36) * 0x800 >> 12;
        if (v > 0x4000) {
            p->speed = half;
        } else if (v > 0x1000) {
            if (ang < 0x400 && half < p->speed) {
                p->speed = half;
            }
        } else {
            if (p->unk19A != 0) {
                v = ((Unk8003FC58 *)gPlayerCar)->speed - 0x100;
                v += abs(gSinTable[(gFrameCount * 4) & 0xFFF] * 0x200 >> 12);
            } else {
                v = ((Unk8003FC58 *)gPlayerCar)->speed - 700;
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

    d[0xA7] = gMaskSquare;
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s32 unk4;
} Unk800B6234;

typedef struct {
    u8 pad0[0x36];
    s16 maxSpeed;
    u8 pad38[0x2C];
} Unk800401F0_Row;

typedef struct {
    u8 pad0[8];
    s16 type;
    u8 padA[6];
    VECTOR pos;
    u8 pad20[0x40];
    s16 speed;
    u8 pad62[0xEC];
    u16 padHeld;
    u8 pad150[0xA];
    s16 path;
    s16 pathPoint;
    s16 unk15E;
    u8 pad160[4];
    void (*think)(void);
    s16 pad168;
    s16 unk16A;
    u8 pad16C[0x5A];
    s16 enemyKind;
    u8 pad1C8[4];
    s16 unk1CC;
} Unk800401F0;

void followPath(void) {
    Unk800401F0 *p = (Unk800401F0 *)gCurTask->vals;
    Unk800401F0_Row *row = (Unk800401F0_Row *)&gCarStats[p->type];
    u8 c0[4] = { 0xFF, 0xFF, 0xFF, 0 };
    u8 c1[4] = { 0x0, 0x0, 0xc8, 0x0 };
    s16 a = steerToPath(p);
    s32 d = distanceXZ32(&p->pos, &gTempVec2);

    if (p->pathPoint == ((Unk800B6234 *)D_800B6234)[p->path].unk2 - 1) {
        if (d < 0x80) {
            p->think = enemyBrakeThink;
            p->padHeld = 0;
            p->unk16A = -1;
        } else if (d < 4000) {
            if (d < 0x200) {
                p->padHeld = 0;
                p->unk16A = -1;
            }
            a = lerp12(0, row->maxSpeed, d);
            if (a < p->speed) {
                p->speed = a;
            }
        } else {
            p->padHeld = 0;
            p->unk16A = -1;
        }
    } else if (p->enemyKind == 10) {
        chooseEnemySpeed(d, a);
        p->padHeld = 0;
    } else if ((s16)chooseEnemySpeed(d, a) || p->speed < 0x400) {
        p->padHeld |= gMaskCross;
    }
    if (d < 0x5E8) {
        p->pathPoint++;
        p->unk15E = 0;
        p->unk1CC = 0;
        if (p->pathPoint == ((Unk800B6234 *)D_800B6234)[p->path].unk2) {
            p->pathPoint--;
            p->unk16A = -1;
        }
    } else {
        if (++p->unk1CC > 300) {
            if (p->pathPoint != 0) {
                p->pathPoint--;
            }
            p->unk1CC = 0;
        }
    }
}

enemyChaseThink(void) {
    Unk80040450 *p = (Unk80040450 *)gCurTask->vals;
    s16 a = steerToPath(p);
    s32 d = distanceXZ32(&p->unk10, &gTempVec2);

    if ((s16)chooseEnemySpeed(d, a)) {
        p->padHeld |= gMaskCross;
    }
    if (d < 0x5E8) {
        p->pathPoint++;
        p->unk15E = 0;
        p->unk1CC = 0;
        if (p->pathPoint == ((Unk800B6234 *)D_800B6234)[p->path].unk2) {
            p->pathPoint = 2;
            p->unk16A = -1;
        }
    }
}

typedef struct {
    POLY_G4 bar;
    TILE back;
    DR_MODE mode0;
    DR_MODE mode1;
} Unk80040534;

extern CVECTOR D_800B5814;
extern CVECTOR D_800B5818;
extern char D_800B581C[];
extern char D_800B5824[];
extern char D_80086CAC[];
extern char D_80091B8C[];
extern char D_800918A4[];
extern char D_80091B98[];

void drawEnemyBar(s16 value, s16 max, s32 unused, s16 kind) {
    CVECTOR bottom = D_800B5814;
    CVECTOR top = D_800B5818;
    s16 y = 0xD8;
    s16 w;
    DR_MODE *mode;
    Unk80040534 *p;

    if (gSaveData->usRelease != 0) {
        y = 0xC8;
    }
    if (gOptions->unk1A != 0) {
        drawText(0xA0, y - 12, D_800B581C, 0x800, 0x200, (u8 *)&top, (u8 *)&bottom);
    } else if (gOptions->unkE != 0) {
        if (kind == 1) {
            drawText(0xA0, y - 12, D_800B5824, 0x600, 0x200, (u8 *)&top, (u8 *)&bottom);
        } else {
            drawText(0xA0, y - 12, D_80086CAC, 0x800, 0x200, (u8 *)&top, (u8 *)&bottom);
        }
    } else {
        if (kind == 1) {
            drawText(0xA0, y - 12, getText(D_80091B8C), 0x600, 0x200, (u8 *)&top, (u8 *)&bottom);
        }
        if (kind == 2) {
            drawText(0xA0, y - 12, getText(D_800918A4), 0x600, 0x200, (u8 *)&top, (u8 *)&bottom);
        }
        if (kind == 10) {
            drawText(0xA0, y - 12, getText(D_80091B98), 0x600, 0x200, (u8 *)&top, (u8 *)&bottom);
        }
    }
    p = (Unk80040534 *)gNextPrim;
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

INCLUDE_SDATA("asm/dh3/nonmatchings/game_3B178", D_800B5814);

INCLUDE_SDATA("asm/dh3/nonmatchings/game_3B178", D_800B5818);

INCLUDE_SDATA("asm/dh3/nonmatchings/game_3B178", D_800B581C);

INCLUDE_SDATA("asm/dh3/nonmatchings/game_3B178", D_800B5824);

INCLUDE_SDATA("asm/dh3/nonmatchings/game_3B178", D_800B582C);

void wobbleCar(Unk80040450 *p) {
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
            D_800B61AC = 0x32;
            gLives = 10;
            gTaskPtrs1[0]->func = cameraInitTask;
        }
    }
}

typedef struct {
    u8 pad0[8];
    s16 type;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    VECTOR pos;
    SVECTOR rot;
    s32 sizeX;
    s32 sizeY;
    s32 sizeZ;
    u8 pad34[0x1C];
    VECTOR posFx;
    u8 pad60[0x44];
    SVECTOR vel;
    SVECTOR tilt;
    u8 padB4[0x40];
    s32 cornerVelY;
    s32 unkF8;
    s32 unkFC;
    s32 unk100;
    u8 pad104[0x14];
    s16 spin;
    u8 pad11A[0x32];
    s16 airTime;
    s16 padHeld;
    s16 padPressed;
    s16 cell;
    u8 pad154[6];
    s16 path;
    s16 pathPoint;
    u8 pad15E[6];
    void (*think)();
    s16 unk168;
    s16 unk16A;
    u8 pad16C[0x2C];
    s16 hitsLeft;
    s16 unk19A;
    s16 unk19C;
    s16 swayX;
    s32 mapObj;
    s16 swayXSpeed;
    s16 swayZ;
    s16 swayZSpeed;
    u8 pad1AA[0x1A];
    s16 unk1C4;
    s16 enemyKind;
    s16 unk1C8;
    s16 unk1CA;
    u8 pad1CC[0x10];
    s16 unk1DC;
    s16 unk1DE;
    s16 height;
    u8 pad1E2[0x1A];
    s16 voice;
} Unk80040A8C;

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
    u8 pad20[4];
    s32 unk24;
} Unk80040A8C_T;

typedef struct {
    s16 unk0;
    s16 unk2;
    u8 unk4;
    s8 unk5;
    s16 unk6;
} Unk80040A8C_Ent;

extern VECTOR D_801CA284;
extern s32 gModels[];
extern Unk80021854_Prim *D_801FABCC;
extern s16 D_800B6184;
extern s16 gSafetyTotal;
extern s16 gSafetyLeft;
extern s16 gCitizenTotal;
extern s16 gStage;
extern u8 D_800B56F0[];
extern char D_800B5650[];
void createShockwave(s16 a, s16 b, VECTOR *pos);
void createDebris(VECTOR *pos);
void createTimePickup(s32 x, s32 z, s32 c, s16 d);
void removeEnemyId();
void pauseBombTimer(void);
void createCarFire(struct Task *parent, s32 arg1);
void createFallingModel(s32 x, s32 z, s32 arg2, s16 model);
s32 createBombHit(VECTOR *pos, s16 id);

extern SVECTOR D_800B582C;

void enemyCarTask(void) {
    SVECTOR a = D_800B582C;
    Unk80040A8C *p = (Unk80040A8C *)gCurTask->vals;
    Unk80040A8C_T *t = (Unk80040A8C_T *)gTaskPtrs1[3]->vals;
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

    D_800B64E4 = 0;
    setVoicePos(&p->pos, p->rot.vy, p->voice);
    if (gDebugView != 0) {
        drawNumber(160, D_800B6184, p->path + 1, 2000, 400, gColorBlue, gColorBlue);
        D_800B6184 += 16;
    }
    p->tilt.vz -= p->spin * 4;
    if (p->enemyKind == 10) {
        p->pos.vy = (s16)getGroundHeight(&D_801CA284) + p->height;
    } else {
        p->pos.vy = (s16)getGroundHeight(&p->pos);
    }
    gTempPos.vx = p->tilt.vx;
    gTempPos.vy = p->tilt.vy + p->swayX;
    gTempPos.vz = p->tilt.vz + p->swayZ;
    gTempVec2.vx = p->pos.vx;
    gTempVec2.vy = (gSinTable[p->swayZ & 0x7FF] * (p->sizeX >> 12) >> 12) + p->pos.vy;
    gTempVec2.vz = p->pos.vz;
    if (p->enemyKind == 10) {
        rot.vx = p->swayX >> 2;
        rot.vy = p->tilt.vy + (gSinTable[(gFrameCount * 17) & 0xFFF] >> 5) + p->swayX;
        rot.vz = p->swayZ;
        p->unk1C4 = 0x28;
        updateSiren((Unk8002AC94 *)p, -1);
        hidden = drawModelAt((void *)gModels[p->unk1C4], &p->pos, &rot.vx);
        if (hidden != 0) {
            x = p->sizeX;
            p->sizeX = 0xC8000;
            z = p->sizeZ;
            p->sizeZ = 0x12C000;
            hit = collideWithCars(gDrawOtz, p);
            p->sizeX = x;
            p->sizeZ = z;
            transformPointYZX32(&rot, &a, &p->pos, &out);
            drawFlatMesh(D_801FABCC, &out, &rot);
            D_800B5730 = 0x6388;
            drawCarShadow(p);
            if (hit != 0) {
                playCrashSound(&p->pos, p->unkE);
                playBigCrash(&((Unk80040A8C *)gPlayerCar)->pos);
                createBlastRing(&((Unk80040A8C *)gPlayerCar)->pos, 0xF0, 0x32);
                createBlastRing(&((Unk80040A8C *)gPlayerCar)->pos, 0xC8, 0x28);
                p->swayXSpeed = randRange(300) - 150;
                p->swayZSpeed = randRange(300) - 150;
                p->posFx.vx = ((Unk80040A8C *)gPlayerCar)->posFx.vx;
                p->posFx.vz = ((Unk80040A8C *)gPlayerCar)->posFx.vz;
                ((Unk80040A8C *)gPlayerCar)->cornerVelY = -1000 - randRange(50);
                ((Unk80040A8C *)gPlayerCar)->unk100 = -1000 - randRange(50);
                ((Unk80040A8C *)gPlayerCar)->unkF8 = -1000 - randRange(50);
                ((Unk80040A8C *)gPlayerCar)->unkFC = -1000 - randRange(50);
                ((Unk80040A8C *)gPlayerCar)->vel.vx = p->vel.vx;
                ((Unk80040A8C *)gPlayerCar)->vel.vz = p->vel.vz;
                ((Unk80040A8C *)gPlayerCar)->vel.vy = 0;
                normalizeVec(&((Unk80040A8C *)gPlayerCar)->vel);
                ((Unk80040A8C *)gPlayerCar)->vel.vx = ((Unk80040A8C *)gPlayerCar)->vel.vx * 0x400 >> 12;
                ((Unk80040A8C *)gPlayerCar)->vel.vz = ((Unk80040A8C *)gPlayerCar)->vel.vz * 0x400 >> 12;
                gTaskPtrs1[0]->args[0] = 0;
            }
        }
        if (p->hitsLeft == 0) {
            p->height = stepTowards(p->height, 0, 12);
            p->swayX = stepTowards(p->swayX, 0, 0x40);
            p->swayZ = stepTowards(p->swayZ, 0, 0x40);
            D_800B64E4 = 0;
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
                p->unk1DC = 0;
                gCurTask->func = bossBeatenTask;
                return;
            }
        } else if (p->unk19A != 0) {
            p->height = stepTowards(p->height, 0xC0, 0x40);
        } else {
            p->height = stepTowards(p->height, 0x2BC, 0x10);
        }
    } else if (p->enemyKind == 3) {
        gTempVec2.vy += 0x200;
        hidden = drawModelAt((void *)gModels[p->unk1C4], &gTempVec2, &gTempPos.vx);
    } else {
        updateSiren((Unk8002AC94 *)p, -1);
        hidden = drawModelAt((void *)gModels[p->unk1C4], &gTempVec2, &gTempPos.vx);
        if (p->enemyKind == 6 && p->unk16A == 0) {
            p->sizeX += 0x12C000;
            p->sizeZ += 0x12C000;
            hit = collideWithCars(gDrawOtz, p);
            p->sizeX -= 0x12C000;
            p->sizeZ -= 0x12C000;
        } else {
            hit = collideWithCars(gDrawOtz, p);
        }
        drawCarShadow(p);
        if (hit != 0) {
            playCrashSound(&p->pos, p->unkE);
        }
    }
    rot.vx = rot.vy = 0;
    rot.vz = gFrameCount * 12;
    wobbleCar((Unk80040450 *)p);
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
            w = p->sizeX / gDrawOtz;
            drawFlatMeshGradient(D_801FAB74, gProjectedXy[0], gProjectedXy[1], &rot, w, D_800B56E8, gColorWhite);
            gTextOt = n;
            drawText(gProjectedXy[0], gProjectedXy[1], getText(D_800B5650), w * 4000 >> 12, w * 2400 >> 12, D_800B56E8, gColorWhite);
        } else if (p->enemyKind == 1) {
            w = p->sizeX / gDrawOtz;
            drawFlatMeshGradient(D_801FAB74, gProjectedXy[0], gProjectedXy[1], &rot, w, gColorBlue, gColorBlue);
        } else if (p->enemyKind == 6) {
            i = ((Unk80040A8C_Ent *)D_800B6234)[p->path].unk2 - 1;
            if (p->pathPoint != i && (p->pathPoint < i - 3 || (gFrameCount & 8))) {
                w = 0xC8000 / gDrawOtz;
                drawFlatMeshGradient(D_801FAB74, gProjectedXy[0], gProjectedXy[1], &rot, w, D_800B56F0, gColorWhite);
            }
        } else if (p->enemyKind == 10) {
            w = p->sizeX / gDrawOtz;
            drawFlatMeshGradient(D_801FAB74, gProjectedXy[0], gProjectedXy[1], &rot, w, gColorBlue, gColorBlue);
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
                collideCarGround((Unk800272DC *)p);
                collideCarWalls((Unk80026D44 *)p);
            }
            updateSuspension();
        }
        saveCarCorners((Unk80027744 *)p);
    }
    if (p->enemyKind == 10) {
        p->pos.vy = (s16)getGroundHeight(&D_801CA284) + p->height;
    }
    p->type = save;
    if (far && p->enemyKind != 1 && p->enemyKind != 10 && p->enemyKind != 8) {
        if (p->unk16A != 0) {
            stopVoiceSafe(p->voice);
            releaseMapObj(p->mapObj);
            gCurTask->func = removeSelfTask;
            return;
        }
        gCurTask->unk2C += gFrameStep;
        if (gCurTask->unk2C > 1200) {
            stopVoiceSafe(p->voice);
            gCurTask->func = removeSelfTask;
            return;
        }
    } else {
        gCurTask->unk2C = 0;
    }
    if (p->unk1CA != 0 || dist > 0x800) {
        p->unk1CA--;
        if (p->unk1CA == 0) {
            createTimePickup(p->pos.vx, p->pos.vz, 0, 0x78);
        }
    }
    if (D_800B61DC != 0 && (p->enemyKind == 1 || p->enemyKind == 10 || p->enemyKind == 8 || p->enemyKind == 9 || p->enemyKind == 8)) {
        if (countEnemyIds() == 1) {
            createShockwave(800, 100, &p->pos);
            createShockwave(800, 50, &p->pos);
            createDebris(&p->pos);
            createDebris(&p->pos);
            createBlastRing(&p->pos, 0xF0, 0x32);
            createBlastRing(&p->pos, 0xC8, 0x1E);
        } else {
            shatterModel(&p->pos, &p->rot, p->unk1C4, &b);
            createDebris(&p->pos);
        }
        releaseMapObj(p->mapObj);
        removeEnemyId(gCurTask);
        stopVoiceSafe(p->voice);
        p->voice = -1;
        removeCurrentTask();
        return;
    }
    if (D_800B64E4 != 0 && p->unk19A == 0 && p->hitsLeft != 0) {
        if (p->enemyKind != 10) {
            shatterModelPart(&p->pos, &p->rot, p->unk1C4, &gZeroVec);
            playScrapeSound((Unk800B659C *)p, 0);
            createSkidMarks(gCurTask, 0x20);
            createFlameTrail(gCurTask, 0x20);
            p->swayXSpeed = randRange(200) - 100;
            p->swayZSpeed = randRange(200) - 100;
            addPendingScore(50000);
        } else {
            addPendingScore(100000);
        }
        p->unk19A = lerp12(0x800, 0x1000, gStage << 8);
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
            p->unk1C8--;
            if (p->unk1C8 == 0) {
                p->unk1C8 = 2;
                p->unk1CA = 50;
            }
        }
    }
    if (p->unk19C != 0) {
        if (p->enemyKind != 2) {
            drawEnemyBar(p->hitsLeft, p->unk19C, p->unk19A, p->enemyKind);
        }
        if (p->unk19A != 0 && dist > 0x400) {
            p->unk19A = stepTowards(p->unk19A, 0, gFrameStep * 100);
        }
        if (p->hitsLeft == 0) {
            if (p->enemyKind == 2) {
                createFallingModel(p->pos.vx, p->pos.vz, 0, 0x14);
                if (D_800B61DC == 0 && gTaskPtrs1[8] != NULL) {
                    ((Unk80040A8C_T *)gTaskPtrs1[8]->vals)->unk24 += 0xF00;
                }
            }
            if (p->enemyKind != 10) {
                if (p->enemyKind == 1) {
                    playBombSpeech();
                    if (countEnemyIds() == 1) {
                        pauseBombTimer();
                        if ((s16)createBombHit(&p->pos, p->unk1C4) == 0) {
                            nextBomb();
                        }
                    } else {
                        createBombHit(&p->pos, p->unk1C4);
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

s32 D_800B583C = 0;

typedef struct {
    s16 unk0;
    s16 unk2;
    s8 unk4;
    s8 unk5;
    s16 unk6;
} Unk80041AE0_Ent;

extern s16 D_800B6184;

void spawnEnemyCar(s16 x, s16 z, s32 a2, s16 n) {
    s32 kind;
    s32 i = n;

    if (D_800B61DC != 0) {
        return;
    }
    if (gDebugView != 0) {
        drawNumber(0xA0, D_800B6184, i, 0xBB8, 0x258, gColorWhite, gColorRed);
        D_800B6184 += 0x10;
    }
    gTempVec2.vx = x << 9;
    gTempVec2.vz = z << 9;
    if (distanceXZ32(&gTempVec2, &gPlayerCar->pos) > 0x1000) {
        return;
    }
    kind = ((Unk80041AE0_Ent *)D_800B6234)[i - 1].unk5 / 10;
    if (kind == 1) {
        if (gLoadedLevel == 6 && countEnemyIds() != kind) {
            return;
        }
        if (gLoadedLevel == 7 && D_800B650C != kind && countEnemyIds() != kind) {
            return;
        }
    }
    createEnemyCar(x, z, a2, n);
}

typedef struct {
    u8 pad0[0x1A0];
    s32 unk1A0;
} Unk80041CD0;

void freeEnemyCar(void) {
    releaseMapObj(((Unk80041CD0 *)gCurTask->vals)->unk1A0);
}

typedef struct {
    u8 pad0[0x8];
    s16 type;
    u8 padA[0x2];
    s16 unkC;
    s16 unkE;
    u8 pad10[0x18];
    s32 size;
    u8 pad2C[0x122];
    s16 padHeld;
    u8 pad150[0xA];
    s16 path;
    u8 pad15C[0x8];
    void (*think)();
    s16 unk168;
    u8 pad16A[0x2E];
    s16 hitsLeft;
    s16 unk19A;
    s16 unk19C;
    u8 pad19E[0x2];
    Unk8005C1BC_Src *mapObj;
    u8 pad1A4[0x20];
    s16 unk1C4;
    s16 enemyKind;
    s16 unk1C8;
    s16 unk1CA;
    s16 unk1CC;
    u8 pad1CE[0x12];
    s16 height;
    u8 pad1E2[0x1A];
    s16 voice;
} Unk80041D04;

typedef struct {
    s16 unk0;
    s16 unk2;
    u8 unk4;
    s8 unk5;
    u8 pad6[2];
} Unk80041D04_E;

void enemyCarTask(void);

void createEnemyCar(x, z, a2, n)
    s16 x;
    s16 z;
    s32 a2;
    s16 n;
{
    Unk8005C1BC_Src *src = (Unk8005C1BC_Src *)a2;
    struct Task *task;
    Unk80041D04 *p;
    s16 kind;
    s16 type;
    s16 sub;
    SVECTOR unused;

    n--;
    type = ((Unk80041D04_E *)D_800B6234)[n].unk5 / 10;
    sub = ((Unk80041D04_E *)D_800B6234)[n].unk5 % 10;
    kind = ((Unk80041D04_E *)D_800B6234)[n].unk4;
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
    p = (Unk80041D04 *)task->vals;
    task->flags |= 0x20;
    if (src != NULL) {
        src->unk4 = 0;
    }
    p->mapObj = src;
    p->path = n;
    p->unk1C4 = kind;
    p->type = sub;
    p->enemyKind = type;
    p->padHeld = 0;
    p->unk19A = 0;
    p->unk1CC = 0;
    placeOnPath((Unk80040450 *)p);
    getModelSize(p->unk1C4, &p->size);
    initCar(p->type, p);
    p->unkE = 3;
    p->unk1CA = 0;
    p->unkC = 0;
    p->think = followPath;
    gCurTask->unk2C = 0;
    setEngineSound(p->unk1C4);
    p->voice = playSound(&gSoundReq, idleVoice);
    switch (p->enemyKind) {
    case 0:
        p->unk19C = 0;
        p->think = followPath;
        p->unk168 = 0;
        break;
    case 1:
        addEnemyId((s32)task, p->path);
        p->unk19C = p->hitsLeft = lerp12(4, 9, gStage << 8);
        p->unk1C8 = 2;
        p->think = enemyChaseThink;
        p->unk168 = 0;
        if (gLoadedLevel == 10) {
            p->unk19C = p->hitsLeft = 5;
            p->height = 0;
            p->enemyKind = 10;
            p->unkE = 4;
            task->flags = 0x21;
        }
        break;
    case 2:
        p->unk19C = p->hitsLeft = 1;
        p->unk1C8 = 1000;
        p->think = followPath;
        p->unk168 = 0;
        break;
    case 3:
        p->unk19C = 0;
        p->think = followPath;
        p->unk168 = 0;
        break;
    case 6:
        p->unk19C = 0;
        p->think = followPath;
        p->unk168 = 0;
        p->unkE = 4;
        break;
    case 8:
        addEnemyId((s32)task, p->path);
        p->hitsLeft = lerp12(4, 9, gStage << 8);
        p->unk19C = 0;
        p->unk1C8 = 2;
        p->think = enemyWaitThink;
        p->unk168 = 0;
        break;
    case 9:
        addEnemyId((s32)task, p->path);
        p->unk19C = p->hitsLeft = lerp12(4, 9, gStage << 8);
        p->unk1C8 = 2;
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
        D_800B64CC = randRange(2) + 0x1C;
    } else {
        gSpeechLocked = randRange(2) + 0x1E;
    }
}

extern s32 D_800B583C;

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
    D_800B583C++;
    p = gLoadPtr;
    gLoadPtr = convertModel(getPackEntry(bank, n), p, getPackEntryUnused0(bank, n));
    initUprightQuads(p);
    return (s32)p;
}

extern s32 D_80092594;
extern s32 D_800924CC;
extern s32 D_80092530;
extern s32 D_800925F8;
extern s32 D_8009265C;
extern s32 D_800926C0;
extern s32 D_800B660C;
extern s32 D_800B5ED4;
extern s32 D_800B664C;
extern s32 D_800B5CE0;
extern s32 D_800B5F2C;
extern s32 D_800B6064;
extern s32 D_800B6624;
extern s32 D_800B6194;

void setModelPointers() {
    D_80092594 = gModels[20];
    D_800924CC = gModels[21];
    D_80092530 = gModels[22];
    D_800925F8 = gModels[23];
    D_8009265C = gModels[20];
    D_800926C0 = gModels[21];
    D_800B660C = gModels[0];
    D_800B5ED4 = gModels[10];
    D_800B664C = gModels[45];
    D_800B5CE0 = gModels[40];
    D_800B5F2C = gModels[41];
    D_800B6064 = gModels[44];
    D_800B6624 = gModels[42];
    D_800B6194 = gModels[43];
}

typedef struct {
    s16 unk0;
    s16 index;
    s32 unk4;
    s32 *data;
} Unk8004234C;

extern s16 D_801FACB8[];

void loadModelsTask(void) {
    Unk8004234C *p = (Unk8004234C *)gCurTask->vals;
    s16 n = 0;
    s32 r;
    s32 t;

    do {
        if (p->index < 10) {
            r = getPackEntryUnused0(p->data, p->index);
            if (r < 0) {
                D_801984F0[p->index + 1].vy = -1;
                D_801984F0[p->index + 1].vx = -r;
                if (D_800B6294 < p->index + 1) {
                    D_800B6294 = p->index + 1;
                }
            }
            t = getPackEntryUnused1(p->data, p->index);
            if (t == 0) {
                t = 60;
            }
            D_801FACB8[p->index] = t;
        }
        if (getPackEntrySize(p->data, p->index) == 2) {
            gModels[p->index] = 0;
        } else {
            n++;
            gModels[p->index] = loadPackModel(p->data, p->index);
        }
        p->index++;
        if (p->index == *p->data) {
            setModelPointers(p->data);
            shadeFlatMesh(D_801FAB74);
            gLoadPtr = (s32 *)align4((s32)gLoadPtr);
            gCurTask->func = gCurTask->saved;
            return;
        }
    } while (n < 20);
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s32 unk4;
    void *unk8;
} Unk80042538;

void loadModelsTask(void);

void startModelLoad(void *data) {
    Unk80042538 *p = (Unk80042538 *)gCurTask->vals;
    s16 i = 99;

    gLoadPtr = (s32 *)align4((s32)gLoadPtr);
    p->unk8 = data;
    p->unk2 = 0;
    do {
        gModels[i] = 0;
        D_800B6C50[i] = getPackEntryUnused1(p->unk8, i);
    } while (i--);
    gCurTask->saved = gCurTask->func;
    gCurTask->func = loadModelsTask;
}

typedef struct {
    u8 pad0[0x90];
    s32 unk90;
} Unk80042610;

void freeSteamVent(void) {
    releaseMapObj(((Unk80042610 *)gCurTask->vals)->unk90);
}

typedef struct {
    VECTOR pos;
    SVECTOR v[4];
    u8 pad30[0x60];
    u8 *owner;
    s16 unk94[4];
    u8 pad9C[0x18];
    s16 unkB4[16];
    s16 unkD4[16];
    s16 padF4;
    s16 unkF6;
    s16 padF8[2];
    u16 unkFC;
} Unk80042D10;

extern SVECTOR D_80092408[];

void steamVentTask(void) {
    s16 sxy[2];
    Unk80042D10 *d = (Unk80042D10 *)gCurTask->vals;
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
    if (D_800B613C == 7) {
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
    RotTransPers4(&D_80092408[0], &D_80092408[1], &D_80092408[2], &D_80092408[3], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy2, &gNextRawFT4->xy3, &gGteP, &gGteFlag);
    tex = (u16 *)((u8 *)gTexInfo + d->unkFC);
    *(u32 *)&gNextRawFT4->uv0 = *(u32 *)tex;
    *(u32 *)&gNextRawFT4->uv1 = *(u32 *)(tex + 2);
    *(s16 *)&gNextRawFT4->uv2 = tex[4];
    *(s16 *)&gNextRawFT4->uv3 = tex[5];
    if ((gGteFlag & ~0x1FFF) || (u32)((u8 *)gNextPrim - gPrimStart) > 0xD737) {
        PopMatrix();
        if (gCurTask->unk2C++ > 2) {
            releaseMapObj((s32)d->owner);
            removeCurrentTask();
        }
        return;
    }
    gCurTask->unk2C = 0;
    AddPrim(gCurOt + 0x3FA, gNextRawFT4++);
    i = 4;
    while (i--) {
        if (d->unk94[i] < 0x60) {
            d->v[i].vy += 4 + (d->unk94[i] >> 3);
            d->v[i].vz += d->unk94[i] >> 4;
            d->v[i].vx += d->unk94[i] >> 4;
            z = RotTransPers(&d->v[i], (s32 *)sxy, &gGteP, &gGteFlag) * 4;
            if (z > 0x50 && (u16)(sxy[1] + 0x1F) < 0x11F) {
                r = (d->unk94[i] * 3 + 0x10) * 256 / z;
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
                    prim->x0 = sxy[0] - r + (d->unkB4[(i & 7) + 0] >> 4);
                    prim->y0 = sxy[1] - r + (d->unkB4[(i & 7) + 1] >> 4);
                    prim->x1 = sxy[0] + r + (d->unkB4[(i & 7) + 2] >> 4);
                    prim->y1 = sxy[1] - r + (d->unkB4[(i & 7) + 3] >> 4);
                    prim->x3 = sxy[0] + r + (d->unkB4[(i & 7) + 4] >> 4);
                    prim->y3 = sxy[1] + r + (d->unkB4[(i & 7) + 5] >> 4);
                    prim->x2 = sxy[0] - r + (d->unkB4[(i & 7) + 6] >> 4);
                    prim->y2 = sxy[1] + r + (d->unkB4[(i & 7) + 7] >> 4);
                }
                *(u32 *)&prim->u0 = ((TexWords *)gTexInfo)[588].uv0;
                *(u32 *)&prim->u1 = ((TexWords *)gTexInfo)[588].uv1c;
                *(u16 *)&prim->u2 = ((TexWords *)gTexInfo)[588].uv2;
                *(u16 *)&prim->u3 = ((TexWords *)gTexInfo)[588].uv3;
                SetPolyFT4(prim);
                SetSemiTrans(prim, 1);
                if (d->unk94[i] < 0x20) {
                    c = d->unk94[i] << 2;
                } else {
                    c = 0x200 - (d->unk94[i] << 9) / 96;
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
            d->unk94[i] += 2;
        }
    }
    gNextPrim = prim;
    updateWobble(d->unkB4, d->unkD4);
    if (d->unkF6-- < 0) {
        z = (s16)randRange(4);
        if (d->unk94[z] == 0x60) {
            d->unkF6 = 0;
            d->unk94[z] = 0;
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
    Unk80042D10 *p;
    s16 i;
    s32 k;

    if ((s16)randRange(5) == 0) {
        createPapers(x, z, owner);
        return;
    }
    if (gOptions->unk6 < 0xC00) {
        return;
    }
    t = (struct Task *)createTask(steamVentTask, 0x10, 4);
    if (t == NULL) {
        return;
    }
    t->cleanup = freeSteamVent;
    p = (Unk80042D10 *)t->vals;
    p->owner = owner;
    owner[4] = 0;
    p->pos.vx = (x << 9) + 0x80;
    p->pos.vz = (z << 9) + 0x80;
    p->pos.vy = (s16)getGroundHeight(&p->pos);
    i = 15;
    do {
        p->unkB4[i] = randRange(0xB4);
        p->unkD4[i] = 0;
    } while (i--);
    i = 3;
    do {
        p->unk94[i] = i * 24;
        p->v[i].vx = randRange(0x40) - 0x20;
        p->v[i].vz = randRange(0x40) - 0x20;
        p->v[i].vy = i * 24;
    } while (i--);
    k = x + z * 7;
    p->unkFC = ((s16)((k < 0 ? -k : k) % 2) + 0x27A) * 40;
    p->unkF6 = 0;
}

typedef struct {
    VECTOR pos;
    SVECTOR vel[16];
    u8 *owner;
    s16 unk94[16];
    s16 unkB4[16];
    s16 unkD4[16];
    u8 padF4[2];
    s16 unkF6;
    u8 padF8[6];
    s16 unkFE;
} Unk80043560;

void flamesTask(void) {
    Unk80043560 *d = (Unk80043560 *)gCurTask->vals;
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
        d->unkFE += gFrameStep;
        if (d->unkFE > 60) {
            releaseMapObj((s32)d->owner);
            removeCurrentTask();
        }
        PopMatrix();
        return;
    }
    d->unkFE = 0;
    i = 16;
    while (i--) {
        if (d->unk94[i] < 0x40) {
            d->unk94[i] += 2;
            d->vel[i].vy += 0x10 + d->unk94[i];
            z = RotTransPers(&d->vel[i], (s32 *)sxy, &gGteP, &gGteFlag) * 4;
            if (z > 0x100 && (u16)(sxy[1] + 0x1F) < 0x11F) {
                w = (0x5A - d->unk94[i]) * 512 / z;
                h = (0xC8 - d->unk94[i] * 2) * 512 / z;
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
                    prim->x0 = sxy[0] - w + (d->unkB4[k + 0] >> 4);
                    prim->y0 = sxy[1] - h - (d->unkB4[k + 1] >> 2);
                    prim->x1 = sxy[0] + w + (d->unkB4[k + 2] >> 4);
                    prim->y1 = sxy[1] - h - (d->unkB4[k + 3] >> 2);
                    prim->x3 = sxy[0] + w + (d->unkB4[k + 4] >> 4);
                    prim->y3 = sxy[1] + h + (d->unkB4[k + 5] >> 4);
                    prim->x2 = sxy[0] - w + (d->unkB4[k + 6] >> 4);
                    prim->y2 = sxy[1] + h + (d->unkB4[k + 7] >> 4);
                }
                if (d->unk94[i] < 4) {
                    c = d->unk94[i] << 5;
                } else {
                    t = d->unk94[i];
                    if (t > i * 2 + 12) {
                        c = (0x10 - (t - i * 2)) << 5;
                } else {
                    c = 0x80;
                }
                }
                if (d->unk94[i] > i * 2 + 16) {
                    *(u32 *)&prim->u0 = ((TexWords *)gTexInfo)[588].uv0;
                    *(u32 *)&prim->u1 = ((TexWords *)gTexInfo)[588].uv1b;
                    *(u16 *)&prim->u2 = ((TexWords *)gTexInfo)[588].uv2;
                    *(u16 *)&prim->u3 = ((TexWords *)gTexInfo)[588].uv3;
                    c = (0x40 - d->unk94[i]) << 3;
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
    updateWobble(d->unkB4, d->unkD4);
    if (d->unkF6-- < 0) {
        z = (s16)randRange(0x10);
        if (d->unk94[z] == 0x40) {
            d->unkF6 = 0;
            d->unk94[z] = 0;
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
    Unk80043560 *d;
    s16 i;
    s32 r;

    if (t == NULL) {
        return;
    }
    d = (Unk80043560 *)t->vals;
    t->cleanup = freeSteamVent;
    d->unkFE = 0;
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
        d->unkD4[i] = 0;
        d->unkB4[i] = gRandSeed % 180;
    } while (i--);
    i = 15;
    do {
        d->unk94[i] = r = (s16)randRange(0x10) << 2;
        d->vel[i].vx = randRange(0x40) - 0x20;
        d->vel[i].vz = randRange(0x40) - 0x20;
        d->vel[i].vy = r;
    } while (i--);
    d->unkF6 = 0;
}

s32 drawScatter(void *obj) {
    Unk8003F464 *d = obj;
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
    gRelPos.vx = d->unk60 - gCameraPos.vx;
    gRelPos.vy = d->unk64 - gCameraPos.vy;
    gRelPos.vz = d->unk68 - gCameraPos.vz;
    ApplyMatrix(&gViewMatrix, &gRelPos, &gTempVec);
    SetRotMatrix(&gViewMatrix);
    TransMatrix(&gViewMatrix, &gTempVec);
    i = 32;
    SetTransMatrix(&gViewMatrix);
    gteMIMefunc(d->unk70, d->unk170, 32, 0x1000);
    while (i--) {
        d->unk170[i].vy--;
        if (d->unk70[i].vy < 0) {
            d->unk170[i].vy = -d->unk170[i].vy >> 1;
            d->unk70[i].vy = 0x20;
            d->unk170[i].vx = d->unk170[i].vx >> 2;
            d->unk170[i].vz = d->unk170[i].vz >> 2;
            if (d->unk170[i].vy < 8) {
                d->unk70[i].vy = 0;
                d->unk170[i].vy = 0;
            }
        }
        if (d->unk70[i].vy != 0) {
            otz = RotTransPers(&d->unk70[i], (s32 *)&gNextRawFT4->xy0, &gGteP, &gGteFlag);
            gOtz = otz;
            if (otz >= 0x20 && otz <= 6000 && !(gGteFlag & ~0x1FFF)) {
                s = (gSinTable[(d->unk70[i].vx * 8) & 0xFFF] >> 1) / otz;
                c = (gSinTable[(d->unk70[i].vx * 8 + 0x400) & 0xFFF] >> 1) / otz;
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

extern void *D_800B6144;
typedef struct {
    u8 pad0[0xE];
    s16 unkE;
    VECTOR pos;
    s16 rot[3];
    u8 pad26[0x2A];
    s16 velX;
    s16 velY;
    s16 velZ;
    u8 pad56[2];
    s16 unk58;
    s16 unk5A;
    s16 unk5C;
    u8 pad5E[2];
    VECTOR start;
    u8 pad70[0x200];
    s32 owner;
} Unk80043AF4;

void binFlyTask(void) {
    Unk80043AF4 *d = (Unk80043AF4 *)gCurTask->vals;
    s16 hit = drawScatter(d);

    if (drawModelAt((void *)D_800B664C, &d->pos, d->rot) == 0) {
        if (hit == 0 && distanceXZ32(&d->pos, &gCameraPos) > 0x5FA) {
            if (gCurTask->unk2C++ > 2) {
                gCurTask->func = removeSelfTask;
            }
            return;
        }
    } else {
        gCurTask->unk2C = 0;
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
        if (D_800B6144 != NULL) {
            if (gOptions->unk0 == 5 && D_800B6144 == gPlayerCar) {
                playSoundWide(10);
                playSoundWide(11);
                playSoundCentered(5);
            } else {
                playSoundAtPos(10, &d->pos);
            }
            d->velX = 0;
            d->velY = 0x32;
            d->velZ = 0;
            d->unk58 = randRange(400) - 200;
            d->unk5A = randRange(400) - 200;
            d->unk5C = randRange(400) - 200;
        }
        if (gBlastRadius != 0 && distanceXZ32(&d->start, &gBlastPos) < gBlastRadius) {
            d->velX = 0;
            d->velY = 0x32;
            d->velZ = 0;
            d->unk58 = randRange(400) - 200;
            d->unk5A = randRange(400) - 200;
            d->unk5C = randRange(400) - 200;
        }
    }
}

void initScatter(Unk8003F464 *p) {
    s16 i = 31;

    do {
        p->unk70[i].vx = randRange(0x40) - 0x20;
        p->unk70[i].vz = randRange(0x40) - 0x20;
        p->unk70[i].vy = randRange(0x30) + 0x20;
        p->unk170[i].vx = p->unk50 + randRange(8) - 4;
        p->unk170[i].vz = p->unk54 + randRange(8) - 4;
        p->unk170[i].vx = p->unk50 + randRange(0x20) - 0x10;
        p->unk170[i].vz = p->unk54 + randRange(0x20) - 0x10;
        p->unk170[i].vy = randRange(0x1E) + 6;
    } while (i--);
}

extern void *D_800B6144;
void binFlyTask(void);
void initScatter(Unk8003F464 *p);

void binTask(void) {
    Unk80043AF4 *d = (Unk80043AF4 *)gCurTask->vals;
    s16 vx;
    s16 vz;

    if (drawModelAt((void *)D_800B664C, &d->pos, d->rot) == 0) {
        if (gCurTask->unk2C++ > 2) {
            releaseMapObj(d->owner);
            gCurTask->func = removeSelfTask;
        }
        return;
    }
    gCurTask->unk2C = 0;
    collideWithCars(gDrawOtz, d);
    if (D_800B6144 != NULL) {
        if (gOptions->unk0 == 5 && D_800B6144 == gPlayerCar) {
            playSoundWide(10);
            playSoundWide(11);
            playSoundCentered(5);
        } else {
            playSoundAtPos(10, &d->pos);
        }
        vx = (((Unk800B659C *)D_800B6144)->velX >> 5) * 375 >> 8;
        vz = (((Unk800B659C *)D_800B6144)->velZ >> 5) * 375 >> 8;
        d->velX = vx;
        d->velY = 0x32;
        d->velZ = vz;
        initScatter((Unk8003F464 *)d);
        d->unk58 = randRange(400) - 200;
        d->unk5A = randRange(400) - 200;
        d->unk5C = randRange(400) - 200;
        gCurTask->func = binFlyTask;
    }
    if (D_800B5DD4 != 0 && distanceXZ32(&d->start, &gCameraPos) > D_800B5DD4) {
        releaseMapObj(d->owner);
        d->owner = 0;
        d->velX = D_800B5D54.vx;
        d->velY = 0x32;
        d->velZ = D_800B5D54.vz;
        initScatter((Unk8003F464 *)d);
        d->unk58 = randRange(400) - 200;
        d->unk5A = randRange(400) - 200;
        d->unk5C = randRange(400) - 200;
        gCurTask->func = binFlyTask;
    }
    if (gBlastRadius != 0 && distanceXZ32(&d->start, &gBlastPos) < gBlastRadius) {
        d->velX = 0;
        d->velY = 0x32;
        d->velZ = 0;
        initScatter((Unk8003F464 *)d);
        d->unk58 = randRange(400) - 200;
        d->unk5A = randRange(400) - 200;
        d->unk5C = randRange(400) - 200;
        gCurTask->func = binFlyTask;
    }
}

typedef struct {
    u8 pad0[0x270];
    s32 unk270;
} Unk800441E4;

void freeBin(void) {
    releaseMapObj(((Unk800441E4 *)gCurTask->vals)->unk270);
}

typedef struct {
    u8 pad0[4];
    u8 unk4;
} Unk80044218Src;

typedef struct {
    u8 pad0[0xE];
    s16 unkE;
    VECTOR unk10;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    u8 pad26[2];
    s32 unk28;
    u8 pad2C[4];
    s32 unk30;
    u8 pad34[4];
    s16 unk38;
    s16 unk3A;
    s16 unk3C;
    u8 pad3E[0x22];
    VECTOR unk60;
    u8 pad70[0x200];
    Unk80044218Src *unk270;
} Unk80044218;

void binTask(void);

void createBin(s16 x, s16 z, Unk80044218Src *src) {
    struct Task *t;
    Unk80044218 *p;

    if (gOptions->unk6 >= 0x400) {
        t = createTaskAfter(gTaskPtrs1[3], binTask, 0x2B4);
        if (t != NULL) {
            t->flags = 0x31;
            t->cleanup = freeBin;
            p = (Unk80044218 *)t->vals;
            p->unk270 = src;
            src->unk4 = 0;
            p->unk60.vx = p->unk10.vx = x << 9;
            p->unk60.vz = p->unk10.vz = z << 9;
            p->unk60.vy = p->unk10.vy = (s16)getGroundHeight(&p->unk10) + 0x80;
            p->unk22 = 0;
            p->unk20 = 0;
            p->unk24 = 0;
            p->unkE = 0;
            p->unk28 = 0x3C000;
            p->unk30 = 0x3C000;
            p->unk38 = 0;
            p->unk3A = 0;
            p->unk3C = 0;
        }
    }
}

extern s16 D_80091DD8[];
extern s32 D_800B56AC;
extern s16 gBlastRadius;
extern s32 gOtz;
void rotateQuadXY();

typedef struct {
    VECTOR pos;
    SVECTOR pts[8];
    SVECTOR rot[8];
    s32 owner;
    s16 unk94[8];
    s16 unkA4[8];
    s16 unkB4[8];
    s16 unkC4[8];
    s16 unkD4[8];
    s16 unkE4[8];
} Unk80044314;

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
} Unk80044314_T;

void pigeonsTask(void) {
    Unk80044314_T *t = (Unk80044314_T *)gTaskPtrs1[3]->vals;
    Unk80044314 *p = (Unk80044314 *)gCurTask->vals;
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
    if (D_800B613C == 7) {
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
        if (p->unkE4[i] != 2) {
            gOtz = RotTransPers(&p->pts[i], (s32 *)&sxy, &gGteP, &gGteFlag) * 4;
            if (!(gGteFlag & 0xFFFFE000) && gOtz > 0x40 && gOtz < 0x8000) {
                size = 0x5000 / gOtz;
                prim->x2 = prim->x0 = sxy.vx - size;
                prim->y1 = prim->y0 = sxy.vy - size;
                prim->x3 = prim->x1 = sxy.vx + size;
                prim->y2 = prim->y3 = sxy.vy + size;
                if (p->unkE4[i] == 0) {
                    tile = 0x25A;
                    if (p->unkD4[i]-- < 5) {
                        tile = 0x25B;
                    }
                    if (p->unkD4[i] == 0) {
                        p->unkD4[i] = randRange(20) + 10;
                        if (p->unkD4[i] == 10) {
                            p->unkC4[i] = 100;
                            p->unkA4[i] = randRange(16) + 0x30;
                            p->unkB4[i] = 1;
                        }
                    }
                    if (p->unkB4[i] != 0) {
                        tile = ((i + (D_800B56AC >> 1)) & 3) + 0x25C;
                    }
                } else {
                    tile = randRange(4) + 0x25C;
                }
                if (gOptions->unkE != 0) {
                    tile = 0x272;
                }
                tex = (TexWords *)&gTexInfo[tile];
                *(u32 *)&prim->u0 = *(u32 *)tex;
                *(u32 *)&prim->u1 = *(u32 *)((u8 *)tex + 0xC);
                *(u16 *)&prim->u2 = tex->uv2;
                *(u16 *)&prim->u3 = tex->uv3;
                SetPolyFT4(prim);
                SetShadeTex(prim, 1);
                if (p->unkE4[i] != 0) {
                    rotateQuadXY(p->unkB4[i] >> 4, prim);
                    AddPrim(gCurOt + ((gOtz - 0x40) >> 5), prim++);
                    size = size * (randRange(0x400) + 0xDAC) >> 12;
                    prim->x2 = prim->x0 = sxy.vx - size;
                    prim->y1 = prim->y0 = sxy.vy - size;
                    prim->x3 = prim->x1 = sxy.vx + size;
                    prim->y2 = prim->y3 = sxy.vy + size;
                    rotateQuadXY(randRange(4), prim);
                    tex = (TexWords *)&gTexInfo[D_80091DD8[randRange(5)]];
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
        if (gCurTask->unk2C++ < 3) {
            return;
        }
    kill:
        releaseMapObj(p->owner);
        removeCurrentTask();
        return;
    }
    gCurTask->unk2C = 0;
    i = 7;
    do {
        gTempVec2.vx = p->pts[i].vx + p->pos.vx;
        gTempVec2.vz = p->pts[i].vz + p->pos.vz;
        p->pts[i].vy = p->unkB4[i] + getGroundHeight(&gTempVec2);
        if (p->unkE4[i] != 0) {
            p->pts[i].vx += randRange(0x20) - 0x10;
            p->pts[i].vz += randRange(0x20) - 0x10;
            if (p->unkE4[i] == 1) {
                p->unkB4[i] += p->unkA4[i] * gFrameStep;
                if (p->unkA4[i] > -0x40) {
                    p->unkA4[i] -= gFrameStep;
                }
                if (p->unkB4[i] < 0) {
                    p->unkB4[i] = 0;
                    p->unkE4[i] = 2;
                }
            }
        } else {
            if (gBlastRadius != 0 && distanceXZ32(&gTempVec2, &gBlastPos) < gBlastRadius) {
                p->unkD4[i] = 0x400;
                p->unkE4[i] = 1;
                p->unkA4[i] = randRange(0x20) + 0x20;
                p->owner = 0;
            }
            if (D_800B5DD4 != 0 && distanceXZ32(&gTempVec2, &gCameraPos) > D_800B5DD4) {
                releaseMapObj(p->owner);
                p->owner = 0;
                p->unkD4[i] = 0x400;
                p->unkE4[i] = 1;
                p->unkA4[i] = randRange(0x20) + 0x20;
                p->owner = 0;
            }
            dist = distanceXZ32(&t->pos, &gTempVec2);
            if (p->unkB4[i] == 0) {
                if (dist < 0x4B0) {
                    p->unkC4[i] = 100;
                    p->unkA4[i] = randRange(16) + 0x30;
                    p->unkB4[i] = 4;
                }
            } else {
                p->rot[i].vy += 0x20;
                transformPoint(&p->rot[i], &v, &p->pts[i], &p->pts[i]);
                if (p->unkC4[i]-- > 0) {
                    p->unkB4[i] += p->unkA4[i];
                    p->unkA4[i] -= 3;
                    if (p->unkA4[i] < 0) {
                        p->unkA4[i] = 0;
                    }
                } else {
                    p->unkB4[i] = stepTowards(p->unkB4[i], 0, 8);
                }
            }
        }
    } while (i--);
}

INCLUDE_SDATA("asm/dh3/nonmatchings/game_3B178", D_800B5848);

typedef struct {
    u8 pad0[0x90];
    s32 unk90;
} Unk80044C04;

void freePigeons(void) {
    releaseMapObj(((Unk80044C04 *)gCurTask->vals)->unk90);
}

typedef struct {
    VECTOR pos;
    SVECTOR pts[8];
    SVECTOR rot[8];
    u8 *owner;
    s16 unk94[8];
    s16 unkA4[8];
    s16 unkB4[8];
    s16 unkC4[8];
    s16 unkD4[8];
    s16 unkE4[8];
} Unk80044C38;

void pigeonsTask(void);

void createPigeons(s16 x, s16 z, u8 *owner) {
    struct Task *t;
    Unk80044C38 *d;
    s16 i;

    if (gOptions->unk6 < 0xB38) {
        return;
    }
    t = (struct Task *)createTask(pigeonsTask, 0x31, 4);
    if (t == NULL) {
        return;
    }
    owner[4] = 0;
    t->cleanup = freePigeons;
    d = (Unk80044C38 *)t->vals;
    d->owner = owner;
    d->pos.vx = x << 9;
    d->pos.vz = z << 9;
    d->pos.vy = 0x40;
    i = 7;
    do {
        d->pts[i].vx = randRange(0x200);
        d->pts[i].vz = randRange(0x200);
        d->unkE4[i] = 0;
        if ((s16)randRange(2)) {
            d->unkB4[i] = 0;
            d->unkA4[i] = 0;
        } else {
            d->unkB4[i] = randRange(0x400);
            d->unkA4[i] = 0;
        }
        gTempVec2.vx = d->pts[i].vx + d->pos.vx;
        gTempVec2.vz = d->pts[i].vz + d->pos.vz;
        d->pts[i].vy = getGroundHeight(&gTempVec2) + 0x40;
        d->rot[i].vx = 0;
        d->rot[i].vy = randRange(0x1000);
        d->rot[i].vz = 0;
        d->unk94[i] = randRange(200);
        d->unkD4[i] = randRange(30) + 10;
    } while (i--);
}

typedef struct {
    u8 pad0[0xC];
    s16 unkC;
    u8 padE[2];
    VECTOR pos;
    u8 pad20[0x78];
    s32 unk98;
} Unk80044DE8;

void pickupTakenTask(void) {
    Unk80044DE8 *d = (Unk80044DE8 *)gCurTask->vals;

    if (distanceXZ32(&d->pos, &gPlayerCar->pos) > d->unkC) {
        releaseMapObj(d->unk98);
        removeCurrentTask();
    }
}

typedef struct {
    u8 pad0[0x98];
    s32 unk98;
} Unk80044E4C;

void freePickup(void) {
    releaseMapObj(((Unk80044E4C *)gCurTask->vals)->unk98);
}

typedef struct {
    u8 pad0[0x8];
    s16 unk8;
    u8 padA[0x2];
    s16 unkC;
    u8 padE[0x2];
    VECTOR pos;
    u8 pad20[0x2];
    s16 unk22;
    u8 pad24[0x74];
    s32 unk98;
} Unk80044E80;

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
    u8 pad20[4];
    s32 unk24;
} Unk80044E80_B;

extern char D_800B5650[];

void timePickupTask(void) {
    SVECTOR rot;
    Unk80044E80 *p = (Unk80044E80 *)gCurTask->vals;
    Unk80044E80_B *a;
    Unk80044E80_B *b;
    s16 s;

    if (gTaskPtrs1[8] == NULL || gTaskPtrs1[3] == NULL) {
        return;
    }
    a = (Unk80044E80_B *)gTaskPtrs1[8]->vals;
    b = (Unk80044E80_B *)gTaskPtrs1[3]->vals;
    p->unk22 += gFrameStep * 8;
    if ((s16)projectPoint(&p->pos) == 0) {
        if (distanceXZ32(&p->pos, &gCameraPos) > 0x62C) {
            if (gCurTask->unk2C++ > 2) {
                releaseMapObj(p->unk98);
                removeCurrentTask();
            }
        }
        return;
    }
    gCurTask->unk2C = 0;
    rot.vz = gFrameCount * 24;
    rot.vy = 0;
    rot.vx = 0;
    if (gDrawOtz > 0) {
        if (gLoadedLevel == 12) {
            s = 0x40000 / gDrawOtz;
        } else {
            s = 0x80000 / gDrawOtz;
        }
        if (D_800B613C != 7) {
            gTextOt = gDrawOtz >> 3;
            drawText(gProjectedXy[0], gProjectedXy[1], getText(D_800B5650), s * 125 >> 7, s * 75 >> 7, D_800B56E8, gColorWhite);
            gTextOt = gDrawOtz >> 3;
            drawFlatMeshGradient(D_801FAB74, gProjectedXy[0], gProjectedXy[1], &rot, s, D_800B56E8, gColorWhite);
        }
    }
    if (distanceXZ32(&p->pos, &b->pos) < 0x400) {
        playSoundAtPos((s16)randRange(2) + 10, &p->pos);
        playSoundAtPos(9, &p->pos);
        addPendingScore(10000);
        if (D_800B61DC == 0) {
            a->unk24 += p->unk8 << 6;
        }
        if (p->unk98 != 0) {
            gCurTask->cleanup = freePickup;
            p->unkC = 0x3000;
            gCurTask->func = pickupTakenTask;
        } else {
            removeCurrentTask();
        }
    }
}

typedef struct {
    u8 pad0[8];
    s16 unk8;
    s16 padA;
    s16 unkC;
    s16 unkE;
    VECTOR unk10;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 pad26;
    s32 unk28;
    s32 pad2C;
    s32 unk30;
    s32 pad34;
    s16 unk38;
    s16 pad3A;
    s16 unk3C;
    u8 pad3E[0x3A];
    VECTOR unk78;
    u8 pad88[0x10];
    Unk800451B4Src *unk98;
    u8 pad9C[0x16];
    s16 unkB2;
} Unk800451B4;

void timePickupTask(void);

void createTimePickup(s32 x, s32 z, s32 c, s16 d) {
    Unk800451B4Src *src = (Unk800451B4Src *)c;
    struct Task *t;
    Unk800451B4 *p;

    t = createTaskAfter(gTaskPtrs1[3], timePickupTask, 0xC4);
    if (t != NULL) {
        if (src != NULL) {
            src->unk4 = 0;
        }
        p = (Unk800451B4 *)t->vals;
        t->flags = 0x31;
        p->unk98 = src;
        p->unk10.vx = x;
        p->unk78.vx = x;
        p->unk10.vz = z;
        p->unk78.vz = z;
        p->unk78.vy = p->unk10.vy = (s16)getGroundHeight(&p->unk10) + 200;
        p->unk22 = randRange(0x1000);
        p->unk20 = 0;
        p->unk24 = 0;
        p->unk28 = 0x12C000;
        p->unk30 = 0x12C000;
        p->unk38 = 0;
        p->unk3C = 0;
        p->unk8 = d;
        p->unkC = 0;
        p->unkE = 1;
    }
}

void createTimePickup(s32 x, s32 z, s32 c, s16 d);

void createTimePickupAt(s16 x, s16 z, s32 c, s16 d) {
    createTimePickup((x << 9) | 0x100, (z << 9) | 0x100, c, d);
}

s32 snapPlayerVelocity(void) {
    Unk800B659C *p = gPlayerCar;
    s16 ax = ABS(p->velX);
    s16 az = ABS(p->velZ);

    if (ax > az) {
        p->velZ = 0;
        if (p->velX < 0) {
            return 0x400;
        }
        return 0xC00;
    }
    p->velX = 0;
    return p->velZ < 0 ? 0x800 : 0;
}

typedef struct {
    u8 pad0[0xA4];
    s16 unkA4;
    s16 unkA6;
    s16 unkA8;
    u8 padAA[0x138];
    s16 unk1E2;
} Unk80045358;

void boostPlayerVelocity(void) {
    Unk80045358 *p = (Unk80045358 *)gPlayerCar;
    s16 ax = ABS(p->unkA4);
    s16 az = ABS(p->unkA8);

    if (ax > az) {
        p->unkA8 = 0;
        if (p->unkA4 < 0) {
            p->unkA4 = -0x800;
            p->unk1E2 = 0x400;
        } else {
            p->unkA4 = 0x800;
            p->unk1E2 = 0xC00;
        }
    } else {
        p->unkA4 = 0;
        if (p->unkA8 < 0) {
            p->unkA8 = -0x800;
            p->unk1E2 = 0x800;
        } else {
            p->unkA8 = 0x800;
            p->unk1E2 = 0;
        }
    }
}

extern u8 D_80092428[][4];
extern char *D_80092444[];
int abs(int);
void playBigCrash(void *p);
void createCarFire(struct Task *parent, s32 arg1);

void pickupTask(void) {
    SVECTOR rot;
    Unk800451B4 *p = (Unk800451B4 *)gCurTask->vals;
    Unk80044E80_B *b = (Unk80044E80_B *)gTaskPtrs1[3]->vals;
    s16 s;

    if ((u32)((u8 *)gNextPrim - gPrimStart) > 0xD1BF) {
        releaseMapObj(p->unk98);
        removeCurrentTask();
        return;
    }
    p->unk22 += gFrameStep * 8;
    if ((s16)projectPoint(&p->unk10) == 0) {
        if (distanceXZ32(&p->unk10, &gCameraPos) > 0x5FA) {
            if (gCurTask->unk2C++ > 2) {
                releaseMapObj(p->unk98);
                removeCurrentTask();
            }
        }
        return;
    }
    gCurTask->unk2C = 0;
    rot.vz = gFrameCount * 24;
    rot.vy = 0;
    rot.vx = 0;
    if (gDrawOtz > 0 && gDrawOtz < 6000) {
        if (gLoadedLevel == 12) {
            s = 0x40000 / gDrawOtz;
        } else {
            s = 0x80000 / gDrawOtz;
        }
        if (D_800B613C != 7) {
            gTextOt = gDrawOtz >> 3;
            drawText(gProjectedXy[0], gProjectedXy[1], getText(D_80092444[p->unk8]), s * 125 >> 7, s * 75 >> 7, D_80092428[p->unk8], gColorWhite);
            gTextOt = gDrawOtz >> 3;
            drawFlatMeshGradient(D_801FAB74, gProjectedXy[0], gProjectedXy[1], &rot, s, D_80092428[p->unk8], gColorWhite);
        }
    }
    if (abs(p->unk10.vy - b->pos.vy) < 400 && distanceXZ32(&p->unk10, &b->pos) < 0x200) {
        playSoundAtPos((s16)randRange(2) + 10, &p->unk10);
        p->unkC = 0x3000;
        switch (p->unk8) {
        case 0:
            D_800B61EC = 2;
            startSkidSound();
            (*(s16 *)&D_800B61AC)++;
            if (D_800B5D84 != 0) {
                D_800B5D84 = 0;
            }
            p->unkC = 0x3000;
            break;
        case 1:
            playSoundAtPos((s16)randRange(2) + 9, &p->unk10);
            addPendingScore(50000);
            break;
        case 2:
            playPickupSpeech();
            D_800B61EC = 2;
            startSkidSound();
            addPendingScore(25000);
            playBigCrash(&gPlayerCar->pos);
            gPlayerCar->airTime = 8;
            gPlayerCar->cornerVelY[0] = -0x714 - (s16)randRange(40);
            gPlayerCar->cornerVelY[3] = -0x714 - (s16)randRange(40);
            gPlayerCar->cornerVelY[1] = -0x76C - (s16)randRange(40);
            gPlayerCar->cornerVelY[2] = -0x76C - (s16)randRange(40);
            gPlayerCar->unk1E2 = snapPlayerVelocity();
            if (gLoadedLevel != 12) {
                startCrashCamera();
            }
            createShockwave(800, 100, &p->unk10);
            createBlastRing(&p->unk10, 240, 50);
            p->unkC = 0x200;
            break;
        case 3:
            addPendingScore(10000);
            createEnemyCar(0, 0, 0, p->unkB2);
            break;
        case 4:
            D_800B61EC = 2;
            playPickupSpeech();
            addPendingScore(50000);
            gPlayerCar->turbo = 0x100;
            gPlayerCar->cornerVelY[0] -= 0x2C8;
            gPlayerCar->cornerVelY[3] -= 0x2C8;
            gPlayerCar->speed = gPlayerCar->speed * 375 >> 8;
            gPlayerCar->velX = gPlayerCar->velX * 375 >> 8;
            gPlayerCar->velZ = gPlayerCar->velZ * 375 >> 8;
            createCarFire(gTaskPtrs1[3], 0x100);
            createFlameTrail(gTaskPtrs1[3], 0x100);
            createSkidMarks(gTaskPtrs1[3], 0x20);
            createCarFire(gTaskPtrs1[3], 0x100);
            break;
        case 5:
            D_800B61EC = 2;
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
            gPlayerCar->unk1E2 = snapPlayerVelocity();
            if (gLoadedLevel != 12) {
                startCrashCamera();
            }
            createShockwave(800, 100, &p->unk10);
            createBlastRing(&p->unk10, 240, 50);
            p->unkC = 0x200;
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
    s16 unk6;
    s16 unk8;
    s16 unkA;
} Unk80045B60;

extern s16 D_800B65C4;

void directionSpeechTask(void) {
    Unk80045B60 *p = (Unk80045B60 *)gCurTask->vals;
    s16 dir;

    if (p->timer-- < 0) {
        releaseMapObj((s32)p->obj);
        removeCurrentTask();
        return;
    }
    if (p->unk6 != 0) {
        return;
    }
    dir = ((D_800B65C4 + 0x200) & 0xFFF) / 1024;
    if (p->unkA == dir) {
        p->unk8++;
    } else {
        p->unk8 = 0;
        p->unkA = dir;
    }
    if (p->unk8 < 9) {
        return;
    }
    switch (p->unkA) {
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
    p->unk6 = -1;
}

void directionSpeechTask(void);

void createDirectionSpeech(s16 x, s16 z, u8 *obj) {
    VECTOR v;
    struct Task *t;
    Unk80045B60 *p;

    if (D_800B622C != 0 && D_801F8100 == NULL) {
        v.vx = (x << 9) + 0x100;
        v.vz = (z << 9) + 0x100;
        if (distanceXZ32(&v, &gPlayerCar->pos) < 0x17D1) {
            if (distanceXZ32(&gPlayerCar->pos, &D_801984F0[D_800B650C]) >= 0x2000) {
                t = createPlainTask(directionSpeechTask, 0xC);
                if (t != NULL) {
                    p = (Unk80045B60 *)t->vals;
                    p->obj = obj;
                    p->timer = randRange(0x3C) + 0x78;
                    p->unk6 = 0;
                    p->unk8 = 0;
                    p->unkA = -1;
                    obj[4] = 0;
                }
            }
        }
    }
}

extern char *D_80092460[];

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
    u8 pad20[0x78];
    s32 unk98;
} Unk80045DAC;

void exitSignTask(void) {
    VECTOR unused;
    u8 col[8];
    Unk80045DAC *p = (Unk80045DAC *)gCurTask->vals;
    Unk80045DAC *t = (Unk80045DAC *)gTaskPtrs1[3]->vals;
    s16 a;
    s16 s;
    s16 h;

    if (D_800B61DC != 0) {
        releaseMapObj(p->unk98);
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
        drawText(gProjectedXy[0], gProjectedXy[1], getText(D_80092460[gStageInfo[D_800B64B4].name]), h, s / 2, gColorWhite, col);
    }
    if (gPlayerCar->airTime < 8 && distanceXZ32(&p->pos, &t->pos) < 0x800) {
        if (gStage == D_800B64B4) {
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

void createPickup(s16 x, s16 z, Unk800451B4Src *src, s16 type) {
    struct Task *t;
    Unk800451B4 *p;
    s16 kind = type;

    t = createTaskAfter(gTaskPtrs1[3], pickupTask, 0xC4);
    if (t != NULL) {
        if (src != NULL) {
            src->unk4 = 0;
        }
        t->flags = 0x31;
        p = (Unk800451B4 *)t->vals;
        p->unk98 = src;
        p->unk78.vx = p->unk10.vx = (x << 9) + 0x100;
        p->unk78.vz = p->unk10.vz = (z << 9) + 0x100;
        p->unk78.vy = p->unk10.vy = (s16)getGroundHeight(&p->unk10) + 200;
        p->unk22 = randRange(0x1000);
        p->unk20 = 0;
        p->unk24 = 0;
        p->unk28 = 0x12C000;
        p->unk30 = 0x12C000;
        p->unk38 = 0;
        p->unk3C = 0;
        if (type == 6 && gLives == 9) {
            kind = 0;
        }
        p->unkB2 = kind >> 8;
        p->unk8 = kind & 0xFF;
        p->unkC = 0;
        p->unkE = 1;
    }
}

void exitSignTask(void);

void createExitSign(s16 x, s16 z, u8 *obj, s16 d) {
    struct Task *t;
    Unk800462E4 *p;

    if (D_800B61DC == 0) {
        if (D_800B5D74 != 0) {
            createTrackBomb(x, z, obj, d);
        } else if (D_800B650C == D_800B6294 + 1 && countEnemyIds() == 0) {
            t = createTaskAfter(gTaskPtrs1[3], exitSignTask, 0xC4);
            if (t != NULL) {
                obj[4] = 0;
                p = (Unk800462E4 *)t->vals;
                p->obj = obj;
                p->pos.vx = (x << 9) + 0x100;
                p->pos.vz = (z << 9) + 0x100;
                p->pos.vy = (s16)getGroundHeight(&p->pos) + 600;
            }
        }
    }
}

void parkedCarTask(void) {
    Unk800462E4 *p = (Unk800462E4 *)gCurTask->vals;

    updateBlinkers();
    if (drawModelAt((void *)gModels[p->unk8], &p->pos, &p->unk20) == 0) {
        if (distanceXZ32(&p->pos, &gCameraPos) >= 0x2001) {
            if (p->unk70 >= 0x79) {
                releaseMapObj((s32)p->obj);
                gCurTask->func = removeSelfTask;
            }
            collideWithCars(0, p);
            return;
        }
    } else {
        p->unk70 = 0;
    }
    p->unk70 += gFrameStep;
    if (collideWithCars(gDrawOtz, p)) {
        playTrafficCrash(p);
    }
}

void createParkedCar(s16 x, s16 z, u8 *obj, s16 type) {
    s16 ang = ((type >> 8) << 9) + 0x400;
    struct Task *t = createTaskAfter(gTaskPtrs1[3], parkedCarTask, 0xC4);
    Unk800462E4 *p;
    s32 y;

    if (t != NULL) {
        obj[4] = 0;
        t->flags = 0x21;
        p = (Unk800462E4 *)t->vals;
        p->obj = obj;
        p->start.vx = p->pos.vx = (x << 9) + 0x100;
        p->start.vz = p->pos.vz = (z << 9) + 0x100;
        y = (s16)getGroundHeight(&p->pos);
        p->unk8 = type & 0xFF;
        p->start.vy = p->pos.vy = y;
        p->unk22 = ang;
        p->unk20 = 0;
        p->unk24 = 0;
        p->unk38 = 0;
        p->unk3C = 0;
        p->unkC = 0;
        p->unkE = 4;
        getModelSize(p->unk8, p->unk28);
    }
}

typedef struct {
    u8 pad0[4];
    u8 unk4;
} Unk800464FC_Src;

typedef struct {
    u8 pad0[8];
    s16 unk8;
    u8 padA[2];
    s16 unkC;
    s16 unkE;
    VECTOR pos;
    s16 rotX;
    s16 rotY;
    s16 rotZ;
    u8 pad26[2];
    u8 size[0x10];
    s16 unk38;
    u8 pad3A[2];
    s16 unk3C;
    u8 pad3E[0x1A];
    s16 unk58;
    u8 pad5A[0x16];
    s16 unk70;
    s16 pushTime;
    s16 pushSpin;
    u8 pad76[2];
    VECTOR home;
    s16 unk88;
    u8 pad8A[4];
    s16 rotXSpeed;
    s16 unk90;
    s16 rotZSpeed;
    u8 pad94[4];
    Unk800464FC_Src *mapObj;
    u8 pad9C[0x12];
    s16 baseY;
    u8 padB0[0xC];
    s16 unkBC;
} Unk800464FC_Obj;

void trafficCarTask();

void createMapTraffic(s16 x, s16 z, Unk800464FC_Src *src, s16 b) {
    struct Task *t;
    Unk800464FC_Obj *o;
    s16 r;
    s16 h;

    r = ((b >> 8) << 9) + 0x400;
    gTempVec2.vx = (x << 9) + 0x100;
    gTempVec2.vz = (z << 9) + 0x100;
    if (distanceXZ32(&gCameraPos, &gTempVec2) < 0x2000) {
        return;
    }
    t = createTaskAfter(D_801F80BC, trafficCarTask, 0xC4);
    if (t == NULL) {
        return;
    }
    src->unk4 = 0;
    o = (Unk800464FC_Obj *)t->vals;
    t->flags = 0x21;
    o->mapObj = src;
    o->home.vx = o->pos.vx = gTempVec2.vx;
    o->home.vz = o->pos.vz = gTempVec2.vz;
    o->home.vy = o->pos.vy = (s16)getGroundHeight(&o->pos);
    o->rotY = r;
    o->rotX = 0;
    o->rotZ = 0;
    o->unk58 = 0;
    h = getGroundHeight(&o->pos);
    o->unk8 = b & 0xFF;
    o->baseY = o->pos.vy = h;
    o->unk38 = 0;
    o->unk3C = 0;
    o->unk70 = 0;
    o->unk88 = 0;
    o->unkC = 0;
    o->unkE = 1;
    o->pushTime = 0;
    o->pushSpin = 0;
    o->rotXSpeed = 0;
    o->unk90 = 0;
    o->rotZSpeed = 0;
    o->unkBC = -1;
    getModelSize(o->unk8, o->size);
}

typedef struct {
    SVECTOR verts[9];
    VECTOR pos[3];
    VECTOR prev[3];
    SVECTOR rot[3];
    SVECTOR vel[3];
    s32 id;
} Unk8004667C;

extern u16 D_800B584C[];

s16 drawPaper(Unk8004667C *p, s16 i) {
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
            tex = (u16 *)(D_800B584C[n] + (s32)gTexInfo);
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

INCLUDE_SDATA("asm/dh3/nonmatchings/game_3B178", D_800B584C);

typedef struct {
    SVECTOR verts[9];
    VECTOR pos[3];
    VECTOR prev[3];
    SVECTOR rot[3];
    SVECTOR vel[3];
    s32 id;
} Unk8004699C;

s16 drawPaper();
void releaseMapObj(s32 arg);

void papersTask(void) {
    Unk8004699C *p = (Unk8004699C *)gCurTask->vals;
    s16 alive = 0;
    s16 i;
    s16 j;
    s16 k;
    s16 n;
    s16 alive2;
    s16 y;

    if ((u32)((u8 *)gNextRawFT4 - gRawFT4Start) > 0xA77F) {
        releaseMapObj(p->id);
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
        if (gCurTask->unk2C++ > 2) {
            releaseMapObj(p->id);
            removeCurrentTask();
        }
    } else {
        gCurTask->unk2C = 0;
    }
}

typedef struct {
    u8 pad0[0xD8];
    s32 unkD8;
} Unk80046CC8;

void freePapers(void) {
    releaseMapObj(((Unk80046CC8 *)gCurTask->vals)->unkD8);
}

typedef struct {
    u8 pad0[0x48];
    VECTOR pos[3];
    u8 pad78[0x30];
    SVECTOR rot[3];
    SVECTOR vel[3];
    u8 *unkD8;
    s16 unkDC;
} Unk80046CFC;

void papersTask(void);

void createPapers(s16 x, s16 z, u8 *owner) {
    struct Task *t = (struct Task *)createTask(papersTask, 0x10, 4);
    Unk80046CFC *d;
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
    d = (Unk80046CFC *)t->vals;
    d->unkD8 = owner;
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
    SVECTOR vel[16];
    s16 life[16];
    s16 spin[16];
} Unk80046E98;

typedef struct {
    u16 uv0;
    u16 clut;
    u16 uv1;
    u16 tpage;
    u16 uv2;
    u16 uv3;
    u8 padC[0x1C];
} Unk80046E98_Tex;

extern SVECTOR D_800B5854;
extern s16 D_800B61DC;

void skyFlyersTask(void) {
    Unk80046E98 *d = (Unk80046E98 *)gCurTask->vals;
    POLY_FT4 *start = (POLY_FT4 *)gNextPrim;
    POLY_FT4 *prim;
    s16 xy[4];
    SVECTOR base = D_800B5854;
    s16 n = 1;
    s16 i;

    if (gOptions->unk12 != 0) {
        n = 16;
    }
    if ((u32)((u8 *)start - gPrimStart) < 0xD800 - n * 40) {
        i = n;
        while (i--) {
            d->vel[i].vy += d->life[i];
            transformPoint(&d->vel[i], &base, (SVECTOR *)&gZeroVec32, &d->pos[i]);
            d->pos[i].vy = d->spin[i];
            if (D_800B61DC != 0) {
                d->spin[i] = stepTowards(d->spin[i], 0, 150);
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
                if (d->life[i] > 0) {
                    *(u32 *)&prim->u0 = ((TexWords *)gTexInfo)[636].uv0;
                    *(u32 *)&prim->u1 = ((TexWords *)gTexInfo)[636].uv1;
                    *(u16 *)&prim->u2 = ((TexWords *)gTexInfo)[636].uv2;
                    *(u16 *)&prim->u3 = ((TexWords *)gTexInfo)[636].uv3;
                } else {
                    *(u16 *)&prim->u1 = ((Unk80046E98_Tex *)gTexInfo)[636].uv0;
                    *(u16 *)&prim->u0 = ((Unk80046E98_Tex *)gTexInfo)[636].uv1;
                    *(u16 *)&prim->u3 = ((Unk80046E98_Tex *)gTexInfo)[636].uv2;
                    *(u16 *)&prim->u2 = ((Unk80046E98_Tex *)gTexInfo)[636].uv3;
                    prim->tpage = ((Unk80046E98_Tex *)gTexInfo)[636].tpage;
                    prim->clut = ((Unk80046E98_Tex *)gTexInfo)[636].clut;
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

INCLUDE_SDATA("asm/dh3/nonmatchings/game_3B178", D_800B5854);

INCLUDE_SDATA("asm/dh3/nonmatchings/game_3B178", D_800B585C);

INCLUDE_SDATA("asm/dh3/nonmatchings/game_3B178", D_800B5864);

typedef struct {
    u8 pad0[0x80];
    SVECTOR unk80[16];
    s16 unk100[16];
    s16 unk120[16];
    s16 unk140[16];
} Unk800471C8;

void skyFlyersTask(void);

void createSkyFlyers(void) {
    struct Task *t = createPlainTask(skyFlyersTask, 0x160);
    Unk800471C8 *p;
    s16 i;
    s16 r;

    if (t != NULL) {
        p = (Unk800471C8 *)t->vals;
        i = 15;
        do {
            r = randRange(0x1000);
            p->unk100[i] = lerp12(1, 4, r);
            p->unk140[i] = lerp12(6, 8, r);
            if ((s16)randRange(2) != 0) {
                p->unk100[i] = -p->unk100[i];
            }
            p->unk120[i] = randRange(6000) + 1500;
            p->unk80[i].vx = 0;
            p->unk80[i].vy = randRange(0x1000);
            p->unk80[i].vz = 0;
        } while (i--);
    }
}

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
    u8 pad20[0xCE];
    s16 unkEE;
} Unk800472C4;

extern void *D_801FAB60;
extern void *D_801FAB64;
extern u16 D_800B60A4;
extern u8 D_800B56FC[];
extern VECTOR D_800B86D0;
extern s16 gSinTable[];

#define PAD (*(volatile s32 *)&D_800B6228)

extern u8 D_800B63FC[];
extern char D_80092474[][2];
extern char D_800B585C[];
extern char D_800B5864[];
extern char D_800B55A0[];
extern s16 D_800B65DC;
extern s16 D_800B65FC;
extern s16 D_800B628C;
extern s16 D_800B64B4;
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

    area = gMapBlocks[((((Unk800472C4 *)gPlayerCar)->pos.vx >> 12) & 0x3F) + ((((Unk800472C4 *)gPlayerCar)->pos.vz >> 6) & 0x1FC0)].unk5;
    col.r = D_800B63FC[0] >> 1;
    col.g = D_800B63FC[1] >> 1;
    col.b = D_800B63FC[2] >> 1;
    if (gGameMode == 5 || D_800B61DC != 0) {
        return;
    }
    if (gMaskSquare & PAD) {
        if ((gMaskRight & PAD) && D_800B65DC < 276) {
            D_800B65DC += 4;
        }
        if ((gMaskLeft & PAD) && D_800B65DC > 44) {
            D_800B65DC -= 4;
        }
        if ((gMaskUp[0] & PAD) && D_800B65FC > 48) {
            D_800B65FC -= 4;
        }
        if ((gMaskUp[1] & PAD) && D_800B65FC < 200) {
            D_800B65FC += 4;
        }
    }
    if (gMaskCircle & PAD) {
        if ((gMaskRight & PAD) && D_800B628C < 1600) {
            D_800B628C += 100;
        }
        if ((gMaskLeft & PAD) && D_800B628C > 100) {
            D_800B628C -= 100;
        }
    }
    if (gLoadedLevel == 5 || gTaskPtrs1[8] == NULL) {
        return;
    }
    if (((Unk800472C4 *)gTaskPtrs1[8]->vals)->unkEE != 0 && D_800B650C != D_800B6294 + 1) {
        return;
    }
    rot.vx = 0;
    rot.vy = 0x800;
    gTextOt = 2;
    rot.vz = -D_800B60A4;
    drawFlatMeshGradient(D_801FAB60, D_800B65DC, D_800B65FC, &rot, D_800B628C, D_800B56E8, gColorWhite);
    if (gDebugView != 0) {
        i = 4;
        do {
            a = i * 300;
            x = (gSinTable[(rot.vz - a) & 0xFFF] * 5 >> 9) + D_800B65DC;
            a -= 0x400;
            y = (gSinTable[(rot.vz - a) & 0xFFF] * 5 >> 9) + D_800B65FC;
            drawText(x, y, D_80092474[i], 0x600, 0x200, gColorRed, gColorDarkRed);
        } while (i--);
    } else {
        gTextOt = 2;
        x = (gSinTable[rot.vz & 0xFFF] * 5 >> 9) + D_800B65DC;
        y = (gSinTable[(rot.vz + 0x400) & 0xFFF] * 5 >> 9) + D_800B65FC;
        drawText(x, y, getText(D_800B55A0), 0x600, 0x200, D_800B56FC, gColorDarkRed);
    }
    gTextOt = 2;
    rot.vz = D_800B60A4;
    drawFlatMeshGradient(D_801FAB74, D_800B65DC, D_800B65FC, &rot, D_800B628C, D_800B56E8, gColorWhite);
    rot.vy = 0;
    if (D_800B650C != D_800B6294 + 1 || countEnemyIds()) {
        gTempPos.vx = 0;
        gTempPos.vy = 0;
        if (countEnemyIds()) {
            if (gDebugView != 0) {
                drawText(40, 100, D_800B585C, 0x400, 0x200, gColorRed, gColorWhite);
            }
            i = 3;
            do {
                if (D_801CA298[i] != 0) {
                    if (gDebugView != 0) {
                        drawNumber(40, 120, D_800B6204[i], 0x400, 0x200, gColorRed, gColorWhite);
                    }
                    D_800B65C4 = rot.vz = D_800B60A4 + angleXZ32(&((Unk800472C4 *)gPlayerCar)->pos, &((Unk800472C4 *)((struct Task *)D_801CA298[i])->vals)->pos);
                    drawFlatMeshGradient(D_801FAB64, D_800B65DC, D_800B65FC, &rot, D_800B628C + 100, gColorRed, gColorRed);
                }
            } while (i--);
        } else {
            if (gDebugView != 0) {
                drawText(40, 100, D_800B5864, 0x400, 0x200, gColorRed, gColorWhite);
                drawNumber(40, 120, D_800B650C - 1, 0x400, 0x200, gColorRed, gColorWhite);
            }
            gTextOt = 2;
            D_800B65C4 = rot.vz = D_800B60A4 + angleXZ32(&((Unk800472C4 *)gPlayerCar)->pos, &D_801984F0[D_800B650C]);
            drawFlatMeshGradient(D_801FAB64, D_800B65DC, D_800B65FC, &rot, D_800B628C + 100, gColorRed, gColorRed);
        }
    } else {
        gTextOt = 2;
        D_800B65C4 = rot.vz = D_800B60A4 + angleXZ32(&((Unk800472C4 *)gPlayerCar)->pos, &D_800B86D0);
        if (gFrameCount & 8) {
            drawFlatMeshGradient(D_801FAB64, D_800B65DC, D_800B65FC, &rot, D_800B628C + 100, gColorGreen, gColorWhite);
        }
        if (distanceXZ32(&((Unk800472C4 *)gPlayerCar)->pos, &D_800B86D0) < 0x400 && gStage == D_800B64B4) {
            next = gStage + 1;
            id = gStageInfo[next].level;
            gStage = next;
            gLoadedLevel = -1;
            gEndReason = 0;
            gScoreScreenOn = 0;
            gLevel = id;
        }
    }
    if (area != 0xFF && D_801FA448[area].vz != 0) {
        gTextOt = 2;
        rot.vz = D_800B60A4 + angleXZ32(&((Unk800472C4 *)gPlayerCar)->pos, &D_801FA448[area]);
        drawFlatMeshGradient(D_801FAB64, D_800B65DC, D_800B65FC, &rot, D_800B628C, gColorBlue, gColorWhite);
    }
    gTextOt = 0;
}
