#include "common.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "task.h"
#include "dh3/game.h"
#include "dh3/effect/sprite.h"
#include "dh3/engine/system.h"

s16 randRange(s32);
void createSmokeRing();

typedef struct {
    u8 pad0[0x80];
    s32 posX;
    s32 posY;
    s32 posZ;
    u8 pad8C[8];
    s32 sizes[16];
    s16 angles[16];
    s16 lives[16];
    s16 radii[16];
    s16 unk134[16];
    s16 unk154[16];
    s16 growth[16];
    s16 unk194[16];
    s16 unk1B4[16];
    s16 tex;
    s16 unk1D6;
    s16 unk1D8;
    s16 spread;
    s16 rise;
} Unk8006B170;

extern s16 gBlastFrames;
extern SVECTOR gZeroVec;

typedef struct {
    u32 uv0;
    u32 uv1;
    u16 uv2;
    u16 uv3;
    u32 uv1b;
    u32 uv1c;
    u8 pad14[0x14];
} TexWords;

void blastRingTask(void) {
    Unk8006B170 *d = (Unk8006B170 *)gCurTask->vals;
    SVECTOR unused;
    s16 center[2];
    SVECTOR v;
    s16 sxy[2];
    POLY_FT4 *p;
    TexWords *tex;
    s32 s;
    s32 c;
    s32 dx;
    s32 dz;
    s16 a;
    s16 r;
    s16 turn;
    s16 done = -1;
    s16 i;

    if (gDrawView == 7) {
        return;
    }
    if ((u32)((u8 *)gNextPrim - (u8 *)gPrimStart) > 0xD57F) {
        removeCurrentTask();
        return;
    }
    PushMatrix();
    gRelPos.vx = d->posX - gCameraPos.vx;
    gRelPos.vy = d->posY - gCameraPos.vy;
    gRelPos.vz = d->posZ - gCameraPos.vz;
    if (gBlastRadius < d->radii[0] + 300) {
        gBlastPos.vx = d->posX;
        gBlastPos.vy = d->posY;
        gBlastPos.vz = d->posZ;
        gBlastFrames = 2;
        gBlastRadius = d->radii[0] + 300;
    }
    ApplyMatrix(&gViewMatrix, &gRelPos, &gTempVec);
    SetRotMatrix(&gViewMatrix);
    TransMatrix(&gTempMatrix, &gTempVec);
    SetTransMatrix(&gTempMatrix);
    p = (POLY_FT4 *)gNextPrim;
    d->posY += d->rise;
    RotTransPers(&gZeroVec, (s32 *)center, &gGteP, &gGteFlag);
    if (gGteFlag & ~0x1FFF) {
        gBlastRadius = 0;
        PopMatrix();
        removeCurrentTask();
        return;
    }
    i = 16;
    while (i--) {
        d->lives[i] -= gFrameStep;
        if (d->lives[i] > 0) {
            a = d->angles[i];
            r = d->radii[i];
            v.vx = (gSinTable[a] * r) >> 12;
            v.vz = (gSinTable[(a + 0x400) & 0xFFF] * r) >> 12;
            v.vy = 0;
            gOtz = RotTransPers(&v, (s32 *)sxy, &gGteP, &gGteFlag);
            d->radii[i] += d->spread * gFrameStep;
            d->sizes[i] += d->growth[i] * gFrameStep;
            done = 0;
            if (!(gGteFlag & ~0x1FFF) && gOtz >= 0x40 && gOtz <= 0x1770) {
                turn = (sxy[0] - center[0]) << 4;
                if (turn > 0x40) {
                    turn = 0x40;
                } else if (turn < -0x40) {
                    turn = -0x40;
                }
                d->unk194[i] += turn * gFrameStep;
                s = (gSinTable[d->unk194[i] & 0xFFF] * d->sizes[i]) >> 12;
                c = (gSinTable[(d->unk194[i] + 0x400) & 0xFFF] * d->sizes[i]) >> 12;
                dx = s * gProjDist / gOtz;
                dz = c * gProjDist / gOtz;
                p->y0 = sxy[1] + dx;
                p->y1 = sxy[1] + dz;
                p->y2 = sxy[1] - dz;
                p->y3 = sxy[1] - dx;
                p->x0 = sxy[0] - dz * 2;
                p->x1 = sxy[0] + dx * 2;
                p->x2 = sxy[0] - dx * 2;
                p->x3 = sxy[0] + dz * 2;
                tex = &((TexWords *)gTexInfo)[d->tex];
                *(u32 *)&p->u0 = tex->uv0;
                *(u32 *)&p->u1 = tex->uv1c;
                *(u16 *)&p->u2 = tex->uv2;
                *(u16 *)&p->u3 = tex->uv3;
                SetPolyFT4(p);
                SetShadeTex(p, 1);
                SetSemiTrans(p, 1);
                SetShadeTex(p, 0);
                turn = d->lives[i];
                p->r0 = turn;
                p->g0 = turn;
                p->b0 = turn;
                AddPrim(gCurOt + (gOtz >> 3), p++);
            }
        }
    }
    gNextPrim = p;
    PopMatrix();
    if (done) {
        removeCurrentTask();
        gBlastRadius = 0;
    }
}

void blastRingTask();

void createSmokeRing(SVECTOR *pos) {
    struct Task *t = createTaskAfter(gTaskPtrs1[0], blastRingTask, 0x1E0);
    Unk8006B170 *d;
    s16 i;
    s16 r;
    s32 j;
    s32 x;

    if (t != NULL) {
        t->flags = 3;
        d = (Unk8006B170 *)t->vals;
        d->posX = pos->vx;
        d->posY = pos->vy;
        d->posZ = pos->vz;
        i = 15;
        do {
            r = randRange(0x1000);
            x = lerp12(0x32, 0x32, r);
            j = i;
            d->sizes[j] = x;
            d->growth[j] = 1;
            d->spread = 0xC;
            d->lives[j] = 0x100;
            d->unk154[j] = lerp12(6, 10, r);
            d->angles[j] = j << 8;
            d->radii[j] = 0xF0;
            d->unk194[j] = randRange(0x1000);
            d->unk1B4[j] = randRange(10) + 10;
            d->tex = 9;
            d->rise = 2;
        } while (i--);
    }
}

void createBlastRing(VECTOR *pos, s16 c, s16 size) {
    struct Task *t = createTaskAfter(gTaskPtrs1[0], blastRingTask, 0x1E0);
    Unk8006B170 *d;
    s16 i;
    s16 r;
    s32 j;
    s32 x;

    if (t != NULL) {
        t->flags = 3;
        d = (Unk8006B170 *)t->vals;
        d->posX = pos->vx;
        d->posY = pos->vy;
        d->posZ = pos->vz;
        i = 15;
        do {
            r = randRange(0x1000);
            x = lerp12(1, 2, r);
            j = i;
            d->growth[j] = x;
            d->spread = size / 2;
            d->lives[j] = 0xA0;
            d->unk1B4[j] = randRange(10) + 10;
            d->rise = 6;
            d->sizes[j] = lerp12(0x28, 0x28, r);
            d->unk154[j] = lerp12(0xF, 0x1E, r);
            d->angles[j] = j << 8;
            d->radii[j] = c;
            d->unk194[j] = randRange(0x1000);
            d->tex = 0x261;
        } while (i--);
    }
}
