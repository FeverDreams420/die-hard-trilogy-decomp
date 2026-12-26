#include "common.h"
#include "packed_prim.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "task.h"
#include "dh2/dh2.h"
#include "dh2/map.h"
#include "dh2/psyq.h"
#include "dh2/texture.h"
#include "dh2/unk_801F7548.h"
#include "dh2/vec.h"
#include "dh2/effect/effect.h"
#include "dh2/game_types.h"
#include "dh2/game.h"
#include "dh2/engine/sound.h"
#include "dh2/engine/system.h"
#include "dh2/game_3DE84.h"
#include "dh2/ui/menu.h"
#include "dh2/ui/text.h"

extern s16 gScreenWobble[];
extern s16 gScreenWobbleSpeed[];
s16 lerpByFrameStep(s16 a, s16 b);
s16 clampAbs(s32 v, s32 lim);
typedef struct {
    u32 uv0;
    u32 uv1;
    u16 uv2;
    u16 unkA;
    u16 uv3;
    u16 unkE;
    u8 pad10[0x10];
    u32 uv1b;
    u32 uv1c;
    u8 pad28[0x14];
} TexWords;

s16 stretchUp(s16 v, s16 a, s16 b) {
    if (a > 0) {
        return v;
    }
    return v + clampAbs((a * b) >> 12, 0x64);
}

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad6;
    s16 brightness;
    s16 radii[12];
    s16 heights[12];
    s16 fallSpeeds[12];
    s16 angles[12];
    s16 spins[12];
    s16 lives[12];
    s16 growth[12];
    s16 padB2[2];
    s16 blastSize;
} Unk80033518;

// NON_MATCHING: order of 4 instructions
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh2/nonmatchings/effect/effect", fireballTask);
#else
void fireballTask(void) {
    SVECTOR unused;
    s16 sxy[2];
    s16 z;
    s16 dead = -1;
    Unk80033518 *d = (Unk80033518 *)gCurTask->vals;
    POLY_FT4 *prim;
    TexWords *tex;
    s32 n;
    s16 i;
    s32 k;
    s32 v;
    s16 t;
    u16 glow;
    s32 size;
    s32 s;
    s32 c;

    if ((u8 *)gNextPrim - gPrimStart > 0xD61F) {
        removeCurrentTask();
        return;
    }
    if (d->blastSize < 900) {
        d->blastSize += gFrameStep * 32;
    } else {
        d->blastSize += gFrameStep * 2;
    }
    if (d->blastSize < 0x3C0) {
        size = d->blastSize * 3;
        addBlastAt(d, size, d->blastSize * 5, d->blastSize * 8, 2);
        damageFacesNear((void *)d, size, 1);
    }
    PushMatrix();
    SetRotMatrix(&gViewMatrix);
    SetTransMatrix(&gViewMatrix);
    gOtz = RotTransPers((SVECTOR *)d, (s32 *)sxy, &gGteP, &gGteFlag);
    z = gOtz;
    if (z < 300) {
        z = 300;
    }
    gOtz -= 0x100;
    prim = gNextPrim;
    if (sxy[1] > -100 && sxy[1] < 300 && sxy[0] > -160 && sxy[0] < 480) {
        n = lerpByFrameStep(12, 6);
        i = n;
        while (i--) {
            if (gOtz < 0x20) {
                break;
            }
            if (d->lives[i] > 0) {
                d->angles[i] += d->spins[i];
                s = (gSinTable[d->angles[i] & 0xFFF] * d->radii[i]) >> 12;
                c = (gSinTable[(d->angles[i] + 0x400) & 0xFFF] * d->radii[i]) >> 12;
                s = s * gProjDist / z;
                c = c * gProjDist / z;
                dead = 0;
                d->lives[i]--;
                d->radii[i] += d->growth[i];
                if (d->heights[i] > 0) {
                    d->heights[i] -= d->fallSpeeds[i];
                }
                prim->y0 = stretchUp(sxy[1], s, d->heights[i]);
                prim->y1 = stretchUp(sxy[1], c, d->heights[i]);
                prim->y2 = stretchUp(sxy[1], -c, d->heights[i]);
                prim->y3 = stretchUp(sxy[1], -s, d->heights[i]);
                s = clampAbs(s, 100);
                c = clampAbs(c, 100);
                prim->x0 = sxy[0] - c;
                prim->x1 = sxy[0] + s;
                prim->x2 = sxy[0] - s;
                prim->x3 = sxy[0] + c;
                glow = randRange(0xBE8) + 0x1000;
                if ((i & 3) != 0 || i > n - 4) {
                    SetShadeTex(prim, 1);
                    tex = &((TexWords *)gTexInfo)[7];
                    *(u32 *)&prim->u1 = tex->uv1c;
                    v = glow >> 5;
                    prim->r0 = v;
                    prim->g0 = v;
                    prim->b0 = 0x80;
                    k = 4;
                } else {
                    SetShadeTex(prim, 0);
                    tex = &((TexWords *)gTexInfo)[65];
                    *(u32 *)&prim->u1 = tex->uv1b;
                    prim->r0 = 0x30;
                    prim->g0 = 0x30;
                    prim->b0 = 0x30;
                    k = 1;
                }
                *(u32 *)&prim->u0 = tex->uv0;
                *(u32 *)&prim->u2 = *(u32 *)&tex->uv2;
                *(u32 *)&prim->u3 = *(u32 *)&tex->uv3;
                SetPolyFT4(prim);
                SetSemiTrans(prim, 1);
                SetShadeTex(prim, 0);
                if (d->lives[i] < 0x20) {
                    t = d->lives[i] * k;
                    prim->g0 = t;
                    prim->b0 = t;
                    prim->r0 = (t * glow) >> 12;
                }
                AddPrim(gCurOt + (gOtz >> 3), prim++);
            }
        }
        gNextPrim = prim;
    }
    PopMatrix();
    if (dead) {
        removeCurrentTask();
    }
}
#endif

void fireballTask(void);

void createFireball(SVECTOR *v) {
    Unk801F7548 *s;
    struct Task *t;
    Unk80033518 *p;
    s16 i;
    s16 r;

    if ((u32)gTaskPtrs[2] < 8) {
        return;
    }
    s = (Unk801F7548 *)gTaskPtrs[2]->vals;
    t = createTask(fireballTask, 0x10, 0xB8);
    if (t == NULL) {
        return;
    }
    p = (Unk80033518 *)t->vals;
    gScreenShake = 0x3FFF;
    playSweepSound(0x3E);
    playSoundStereo(0x3F);
    p->x = v->vx;
    p->y = v->vy;
    p->z = v->vz;
    i = 11;
    do {
        r = randRange(0x1000);
        p->radii[i] = randRange(0x40) + 0x40;
        p->heights[i] = lerp12(0x2000, 0x3000, r);
        p->growth[i] = lerp12(3, 12, r);
        p->angles[i] = randRange(0x1000);
        p->spins[i] = randRange(16) - 8;
        p->fallSpeeds[i] = lerp12(0x40, 0xC0, r);
        p->lives[i] = lerp12(0x40, 0x10, r);
    } while (i--);
    p->blastSize = 0x2BC;
    p->brightness = 0xFF;
    s->shakeX = randRange(0x30) - 0x18;
    s->shakeY = randRange(0x30) - 0x18;
    s->shakeZ = randRange(0x30) - 0x18;
}

void initWobble(void) {
    s16 i = 15;

    do {
        gScreenWobble[i] = randRange(0xB4);
        gScreenWobbleSpeed[i] = 0;
    } while (i--);
}

void updateWobble(s16 *angle, s16 *speed) {
    s16 i = 15;
    s16 n;

    while (1) {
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
        n = i--;
        if (n == 0) break;
    }
}

typedef struct {
    s16 x, y, z;
    u8 pad6[0xA];
    SVECTOR v[8];
    u8 pad50[4];
    s16 ages[8];
    s16 wobble[8];
    s16 wobbleSpeeds[8];
    u8 pad84[2];
    s16 spawnDelay;
} Unk80033D4C;

extern u32 D_8015ED94;
extern u32 D_8015EDB4;
extern u16 D_8015ED9C;
extern u16 D_8015EDA0;

void smokeWispsTask(void) {
    Unk80033D4C *p;
    s32 z;
    POLY_FT4 *prim;
    s16 sxy[2];
    s32 t;
    s32 dx;
    s32 dz;
    s32 r;
    s16 c;
    s16 i;

    p = (Unk80033D4C *)gCurTask->vals;
    prim = gNextPrim;

    dx = p->x - gCameraPos.vx;
    dz = p->z - gCameraPos.vz;
    if ((u8 *)prim - gPrimStart > 0xD6BF) {
        removeCurrentTask();
        return;
    }
    PushMatrix();
    gRelPos.vx = dx;
    gRelPos.vy = p->y - gCameraPos.vy;
    gRelPos.vz = dz;
    ApplyMatrix(&gViewMatrix, &gRelPos, &gTempVec);
    SetRotMatrix(&gViewMatrix);
    TransMatrix(&gTempMatrix, &gTempVec);
    SetTransMatrix(&gTempMatrix);
    RotTrans((SVECTOR *)&gZeroVec, &gTempVec2, &gGteFlag);
    if (gTempVec2.vz < 0x20) {
        PopMatrix();
        removeCurrentTask();
        return;
    }
    i = 8;
    while (i--) {
        if (p->ages[i] < 0x80) {
            p->v[i].vy += 2 + (p->ages[i] >> 4);
            z = RotTransPers(&p->v[i], (s32 *)sxy, &gGteP, &gGteFlag) * 4;
            if (z > 0x50 && (u16)(sxy[1] + 0x1F) < 0x11F) {
                r = ((p->ages[i] + 0x40) * gProjDist) / z;
                if (r < 0x10) {
                    prim->x0 = sxy[0] - r;
                    prim->y0 = sxy[1] - r;
                    prim->x1 = sxy[0] + r;
                    prim->y1 = sxy[1] - r;
                    prim->x3 = sxy[0] + r;
                    prim->y3 = sxy[1] + r;
                    prim->x2 = sxy[0] - r;
                    prim->y2 = sxy[1] + r;
                } else {
                    prim->x0 = sxy[0] - r + (p->wobble[(i & 7) + 0] >> 5);
                    prim->y0 = sxy[1] - r + (p->wobble[(i & 7) + 1] >> 5);
                    prim->x1 = sxy[0] + r + (p->wobble[(i & 7) + 2] >> 5);
                    prim->y1 = sxy[1] - r + (p->wobble[(i & 7) + 3] >> 5);
                    prim->x3 = sxy[0] + r + (p->wobble[(i & 7) + 4] >> 5);
                    prim->y3 = sxy[1] + r + (p->wobble[(i & 7) + 5] >> 5);
                    prim->x2 = sxy[0] - r + (p->wobble[(i & 7) + 6] >> 5);
                    prim->y2 = sxy[1] + r + (p->wobble[(i & 7) + 7] >> 5);
                }
                *(u32 *)&prim->u0 = D_8015ED94;
                *(u32 *)&prim->u1 = D_8015EDB4;
                *(u16 *)&prim->u2 = D_8015ED9C;
                *(u16 *)&prim->u3 = D_8015EDA0;
                SetPolyFT4(prim);
                SetSemiTrans(prim, 1);
                t = p->ages[i];
                if (t < 0x10) {
                    c = t * 8;
                } else {
                    t = 0x80 - t;
                    if (t < 0x10) {
                        c = t * 8;
                    } else {
                        c = 0x80;
                    }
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
                if (z > 0x100) {
                    AddPrim(gCurOt + ((z - 0x100) >> 5), prim++);
                }
            }
            p->ages[i]++;
        }
    }
    gNextPrim = prim;
    updateWobble(p->wobble, p->wobbleSpeeds);
    z = (s16)randRange(8);
    if (p->spawnDelay != 0) {
        p->spawnDelay--;
    } else if (p->ages[z] == 0x80) {
        p->spawnDelay = 0x10;
        p->ages[z] = 0;
        p->v[z].vx = randRange(0x40) - 0x20;
        p->v[z].vy = randRange(0x40) - 0x20;
        p->v[z].vz = randRange(0x40) - 0x20;
    }
    PopMatrix();
}

void createSmokeWisps(Unk8002A35C *pos) {
    struct Task *t = (struct Task *)createTask(smokeWispsTask, 0x10, 0x8C);
    Unk80033D4C *p;
    s16 i;

    if (t != NULL) {
        i = 15;
        p = (Unk80033D4C *)t->vals;
        p->x = pos->x;
        p->y = pos->y;
        p->z = pos->z;
        do {
            p->wobble[i] = randRange(0xB4);
            p->wobbleSpeeds[i] = 0;
        } while (i--);
        i = 7;
        do {
            p->ages[i] = 0x80;
            p->v[i].vx = randRange(0x40) - 0x20;
            p->v[i].vz = randRange(0x40) - 0x20;
            p->v[i].vy = i * 16;
        } while (i--);
        p->spawnDelay = 0;
    }
}

extern u32 D_8015EEFC[];

void imageFadeTask(void) {
    s16 *s = (s16 *)gCurTask->vals;
    POLY_FT4 *p = gNextPrim;
    u32 *uv = D_8015EEFC;
    s16 c;

    p->x0 = 0;
    p->y0 = 0;
    p->x1 = 320;
    p->y1 = 0;
    p->x3 = 320;
    p->y3 = 240;
    p->x2 = 0;
    p->y2 = 240;
    *(u32 *)&p->u0 = *uv++;
    *(u32 *)&p->u1 = *uv++;
    *(u32 *)&p->u2 = *uv++;
    *(u32 *)&p->u3 = *uv++;
    p->tpage = GetTPage(0, 1, 320, 0);
    SetPolyFT4(p);
    SetShadeTex(p, 0);
    c = s[0];
    p->r0 = c;
    p->g0 = c;
    p->b0 = c;
    SetSemiTrans(p, 1);
    AddPrim(gCurOt + 16, p);
    c = s[0] - 4;
    gNextPrim = p + 1;
    s[0] = c;
    if (c < 0x20) {
        removeCurrentTask();
    }
}

void imageZoomTask(void) {
    POLY_FT4 *p = gNextPrim;
    s16 *s = (s16 *)gCurTask->vals;
    s16 i;
    s16 z;
    u32 *uv;
    s16 c;

    for (i = 0; i < 0x800; i += 0x100) {
        p->x0 = 0;
        p->y0 = 0;
        p->x1 = 320;
        p->y1 = 0;
        p->x3 = 320;
        p->y3 = 240;
        p->x2 = 0;
        p->y2 = 240;
        uv = D_8015EEFC;
        *(u32 *)&p->u0 = *uv++;
        *(u32 *)&p->u1 = *uv++;
        *(u32 *)&p->u2 = *uv++;
        *(u32 *)&p->u3 = *uv++;
        p->tpage = GetTPage(0, 1, 320, 0);
        SetPolyFT4(p);
        SetShadeTex(p, 0);
        z = (u8)s[0] >> 2;
        if (i != 0) {
            p->r0 = z;
            p->g0 = z;
            p->b0 = z;
        } else {
            p->r0 = 0xFF;
            p->g0 = 0xFF;
            p->b0 = 0xFF;
        }
        SetSemiTrans(p, 1);
        z = 0x1000 - (i + ((u8)s[0] << 5));
        if (z < 16) {
            z = 16;
        }
        AddPrim(gCurOt + z, p++);
    }
    c = s[0] + 4;
    gNextPrim = p;
    s[0] = c;
    if (c > 0x80) {
        if (gCurTask->func == gDeadTaskFunc) {
            TRAP();
        } else {
            gCurTask->func = imageFadeTask;
        }
    }
}

void imageZoomTask(void);

void imageZoomInitTask(void) {
    struct Task *t = gCurTask;

    *(s16 *)t->vals = 0x20;
    if (t->func == gDeadTaskFunc) {
        TRAP();
    } else {
        t->func = imageZoomTask;
    }
}
