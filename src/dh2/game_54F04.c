#include "common.h"
#include "pad_masks.h"
#include "packed_prim.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "task.h"
#include "dh2/anim.h"
#include "dh2/dh2.h"
#include "dh2/map.h"
#include "dh2/marker.h"
#include "dh2/movie.h"
#include "dh2/psyq.h"
#include "dh2/texture.h"
#include "dh2/player.h"
#include "dh2/vec.h"
#include "dh2/game_types.h"
#include "dh2/game.h"
#include "dh2/effect/effect.h"
#include "dh2/effect/particle.h"
#include "dh2/engine/cd_audio.h"
#include "dh2/engine/sound.h"
#include "dh2/engine/system.h"
#include "dh2/game_3DE84.h"
#include "dh2/game_46C30.h"
#include "dh2/game_54F04.h"
#include "dh2/game_5E250.h"
#include "dh2/gfx/anim.h"
#include "dh2/gfx/flat_poly.h"
#include "dh2/gfx/matrix.h"
#include "dh2/gfx/mesh.h"
#include "dh2/gfx/transform.h"
#include "dh2/level/level_setup.h"
#include "dh2/ui/menu.h"
#include "dh2/ui/results.h"
#include "dh2/ui/text.h"

extern s16 gActorCount;
extern s32 takeHit(void);
void chipsTask(void);
void createChips(SVECTOR *pos, SVECTOR *dir, u16 type);
void enemyMissileTask(void);
void createEnemyMissile(SVECTOR *pos, u8 type, s16 flag, struct Task *t);
extern TaskData *createTask(void (*fn)(), s16 flags, s16 size);
void drawSprite();
void drawSpriteTinted(s16 *xy, s16 idx, s16 z, u8 *col);
void createPaneShards();
void createSparks(SVECTOR *a, SVECTOR *b, s16 c);
void createPuffs();
void addBulletHole();
s32 breakFace();
extern s16 gTexDamaged;
void shatterFace();
void addBloodSplat();
void addMarker(void);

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

extern WeaponKind gWeaponKinds[];
extern char gTextReload[];
extern s16 gProjDist;
extern s16 gCurWeapon;
extern s16 gFireMode;
s32 fireRocket(SVECTOR *a, SVECTOR *b, s32 c, struct Task *d);
extern char gTextShield[];
void drawWeaponHud();
extern s16 gGrenadesUntilSpeech;
extern s16 gUnusedPickup;
void bulletHolesInitTask(void);
void bloodSplatsInitTask(void);
extern s32 gSz0;
extern s32 gSz1;
extern s32 gSz2;
extern s32 gSz3;
void ReadSZfifo4(s32 *a, s32 *b, s32 *c, s32 *d);
void nextWaypoint();
extern WeaponSlot gWeaponSlots[2];
extern void updateModelBox(void *o);
void createBlastRing(SVECTOR *pos);
extern struct Task *gTaskPtrs[];
void flatOp();

typedef struct {
    SVECTOR pts[54];
    SVECTOR vel[54];
    s16 floor;
    s16 unk362;
    u8 state[18];
    s16 nextPiece;
} PaneShards;

extern void gteMIMefunc(SVECTOR *a, SVECTOR *b, s32 n, s32 p);

void paneShardsTask(void) {
    PaneShards *d = (PaneShards *)gCurTask->vals;
    POLY_FT3 *prim = gNextPrim;
    POLY_F3 *f3;
    s16 alive = 0;
    s16 i;
    s16 n;
    s32 otz;

    if ((u8 *)prim - gPrimStart > 0xD5BF) {
        removeCurrentTask();
        return;
    }
    SetRotMatrix(&gViewMatrix);
    SetTransMatrix(&gViewMatrix);
    gteMIMefunc(d->pts, d->vel, 54, gFrameStep << 10);
    for (i = 0; i < 54; i++) {
        d->vel[i].vy -= gFrameStep * 3;
        if (d->pts[i].vy < d->floor) {
            d->state[i / 3] = 0xFF;
        }
    }
    n = 0;
    for (i = 0; i < 54; i += 3) {
        if (d->state[n] == 0) {
            prim = gNextPrim;
            otz = RotTransPers3(&d->pts[i], &d->pts[i + 1], &d->pts[i + 2], (s32 *)&prim->x0, (s32 *)&prim->x1, (s32 *)&prim->x2, &gGteP, &gGteFlag);
            gOtz = otz;
            if (otz < 0x20 || (gGteFlag & ~0x1FFF)) {
                continue;
            }
            *(u32 *)&prim->u0 = *(u32 *)&gTexInfo[384].u0;
            *(u32 *)&prim->u1 = ((TexWords *)gTexInfo)[384].uv1;
            *(u16 *)&prim->u2 = ((TexWords *)gTexInfo)[384].uv2;
            SetPolyFT3(prim);
            prim->code |= 3;
            alive = -1;
            AddPrim(gCurOt + (gOtz >> 3), prim++);
            gNextPrim = prim;
        } else if (d->state[n] == 1) {
            f3 = gNextPrim;
            otz = RotTransPers3(&d->pts[i], &d->pts[i + 1], &d->pts[i + 2], (s32 *)&f3->x0, (s32 *)&f3->x1, (s32 *)&f3->x2, &gGteP, &gGteFlag);
            gOtz = otz;
            if (otz < 0x20 || (gGteFlag & ~0x1FFF)) {
                continue;
            }
            if ((u16)d->nextPiece >> 1 == n) {
                f3->r0 = 0xFF;
                f3->g0 = 0xFF;
                f3->b0 = 0xFF;
            } else {
                f3->r0 = 0x4D;
                f3->g0 = 0x57;
                f3->b0 = 0x80;
            }
            SetPolyF3(f3);
            f3->code |= 2;
            AddPrim(gCurOt + (gOtz >> 3), f3++);
            alive = -1;
            gNextPrim = f3;
        }
        n++;
    }
    d->nextPiece++;
    if (alive == 0) {
        removeCurrentTask();
    }
}

void createPaneShards(v, y0, y1, x0, x1)
    SVECTOR **v;
    s16 y0;
    s16 y1;
    s16 x0;
    s16 x1;
{
    SVECTOR q[16];
    SVECTOR a;
    SVECTOR b;
    SVECTOR c;
    struct Task *t = (struct Task *)createTask(paneShardsTask, 16, 0x378);
    PaneShards *p;
    s16 x;
    s16 y;
    s16 u;
    s16 n;
    s16 i;
    s16 vx;
    s16 vy;
    s16 vz;

    if (t == NULL) {
        return;
    }
    p = (PaneShards *)t->vals;
    n = 0;
    p->floor = 0;
    p->nextPiece = 0;
    for (x = x0; x <= x1; x += (x1 - x0) / 3) {
        u = x + randRange(0x200) - 0x100;
        if (u > x1) {
            u = x1;
        }
        if (u < x0) {
            u = x0;
        }
        a.vx = lerp12(v[0]->vx, v[1]->vx, u);
        a.vy = lerp12(v[0]->vy, v[1]->vy, u);
        a.vz = lerp12(v[0]->vz, v[1]->vz, u);
        u = x + randRange(0x200) - 0x100;
        if (u > x1) {
            u = x1;
        }
        if (u < x0) {
            u = x0;
        }
        b.vx = lerp12(v[3]->vx, v[2]->vx, u);
        b.vy = lerp12(v[3]->vy, v[2]->vy, u);
        b.vz = lerp12(v[3]->vz, v[2]->vz, u);
        for (y = y0; y <= y1; y += (y1 - y0) / 3) {
            u = y + randRange(0x200) - 0x100;
            if (u > y1) {
                u = y1;
            }
            if (u < y0) {
                u = y0;
            }
            q[n].vx = lerp12(a.vx, b.vx, u);
            q[n].vy = lerp12(a.vy, b.vy, u);
            q[n++].vz = lerp12(a.vz, b.vz, u);
        }
    }
    n = 0;
    for (i = 0; i < 11; i++) {
        if (i == 3 || i == 7 || i == 11) {
            continue;
        }
        if (randRange(2)) {
            (&p->pts[n])[0].vx = (&q[i])[0].vx;
            (&p->pts[n])[0].vy = (&q[i])[0].vy;
            (&p->pts[n])[0].vz = (&q[i])[0].vz;
            (&p->pts[n])[1].vx = (&q[i])[1].vx;
            (&p->pts[n])[1].vy = (&q[i])[1].vy;
            (&p->pts[n])[1].vz = (&q[i])[1].vz;
            (&p->pts[n])[2].vx = (&q[i])[4].vx;
            (&p->pts[n])[2].vy = (&q[i])[4].vy;
            (&p->pts[n])[2].vz = (&q[i])[4].vz;
            (&p->pts[n])[3].vx = (&q[i])[4].vx;
            (&p->pts[n])[3].vy = (&q[i])[4].vy;
            (&p->pts[n])[3].vz = (&q[i])[4].vz;
            (&p->pts[n])[4].vx = (&q[i])[1].vx;
            (&p->pts[n])[4].vy = (&q[i])[1].vy;
            (&p->pts[n])[4].vz = (&q[i])[1].vz;
            (&p->pts[n])[5].vx = (&q[i])[5].vx;
            (&p->pts[n])[5].vy = (&q[i])[5].vy;
            (&p->pts[n])[5].vz = (&q[i])[5].vz;
        } else {
            (&p->pts[n])[0].vx = (&q[i])[0].vx;
            (&p->pts[n])[0].vy = (&q[i])[0].vy;
            (&p->pts[n])[0].vz = (&q[i])[0].vz;
            (&p->pts[n])[1].vx = (&q[i])[4].vx;
            (&p->pts[n])[1].vy = (&q[i])[4].vy;
            (&p->pts[n])[1].vz = (&q[i])[4].vz;
            (&p->pts[n])[2].vx = (&q[i])[5].vx;
            (&p->pts[n])[2].vy = (&q[i])[5].vy;
            (&p->pts[n])[2].vz = (&q[i])[5].vz;
            (&p->pts[n])[3].vx = (&q[i])[0].vx;
            (&p->pts[n])[3].vy = (&q[i])[0].vy;
            (&p->pts[n])[3].vz = (&q[i])[0].vz;
            (&p->pts[n])[4].vx = (&q[i])[1].vx;
            (&p->pts[n])[4].vy = (&q[i])[1].vy;
            (&p->pts[n])[4].vz = (&q[i])[1].vz;
            (&p->pts[n])[5].vx = (&q[i])[5].vx;
            (&p->pts[n])[5].vy = (&q[i])[5].vy;
            (&p->pts[n])[5].vz = (&q[i])[5].vz;
        }
        n += 6;
    }
    n = 0;
    for (i = 0; i < 18; i++) {
        p->state[i] = randRange(2);
        vy = randRange(0x80) - 0x40;
        p->vel[n].vx = vx = randRange(10) - 5;
        p->vel[n].vy = vy;
        vz = randRange(10) - 5;
        p->vel[n].vz = vz;
        p->vel[n + 1].vx = randRange(10) - 5;
        p->vel[n + 1].vy = vy;
        p->vel[n + 1].vz = randRange(10) - 5;
        p->vel[n + 2].vx = randRange(10) - 5;
        p->vel[n + 2].vy = vy;
        p->vel[n + 2].vz = randRange(10) - 5;
        if (vx < 0) {
            if (p->vel[n + 1].vx > 0) {
                p->vel[n + 1].vx = -p->vel[n + 1].vx;
            }
            if (p->vel[n + 2].vx > 0) {
                p->vel[n + 2].vx = -p->vel[n + 2].vx;
            }
        } else {
            if (p->vel[n + 1].vx < 0) {
                p->vel[n + 1].vx = -p->vel[n + 1].vx;
            }
            if (p->vel[n + 2].vx < 0) {
                p->vel[n + 2].vx = -p->vel[n + 2].vx;
            }
        }
        if (vz < 0) {
            if (p->vel[n + 1].vz > 0) {
                p->vel[n + 1].vz = -p->vel[n + 1].vz;
            }
            if (p->vel[n + 2].vz > 0) {
                p->vel[n + 2].vz = -p->vel[n + 2].vz;
            }
        } else {
            if (p->vel[n + 1].vz < 0) {
                p->vel[n + 1].vz = -p->vel[n + 1].vz;
            }
            if (p->vel[n + 2].vz < 0) {
                p->vel[n + 2].vz = -p->vel[n + 2].vz;
            }
        }
        n += 3;
    }
    p->unk362 = 24;
}

typedef struct {
    SVECTOR pos;
    SVECTOR dir;
    SVECTOR offset[32];
    SVECTOR vel[32];
    s16 lives[32];
    s16 sizes[32];
    s16 floorY;
    u16 tpage;
    u16 clut;
    u16 tex;
    u8 u0, v0;
} Chips;

void chipsTask(void) {
    Chips *d = (Chips *)gCurTask->vals;
    s16 alive = 0;
    s16 i;
    s32 otz;
    s16 s;
    s16 c;
    s32 a;
    s32 b;
    SVECTOR unused;

    if ((u8 *)gNextRawFT4 - gRawFT4Start > 0x15DFF) {
        removeCurrentTask();
        return;
    }
    PushMatrix();
    gRelPos.vx = d->pos.vx - gCameraPos.vx;
    gRelPos.vy = d->pos.vy - gCameraPos.vy;
    gRelPos.vz = d->pos.vz - gCameraPos.vz;
    ApplyMatrix(&gViewMatrix, &gRelPos, &gTempVec);
    SetRotMatrix(&gViewMatrix);
    TransMatrix(&gTempMatrix, &gTempVec);
    SetTransMatrix(&gTempMatrix);
    i = 31;
    gteMIMefunc(d->offset, d->vel, 32, gFrameStep << 12);
    do {
        if (d->lives[i] != 0) {
            d->lives[i]--;
            d->vel[i].vy -= gFrameStep;
            if (d->offset[i].vy < d->floorY) {
                d->vel[i].vy = -d->vel[i].vy >> 1;
                d->vel[i].vx = d->vel[i].vx >> 2;
                d->vel[i].vz = d->vel[i].vz >> 2;
                d->offset[i].vy = d->floorY;
            }
            otz = RotTransPers(&d->offset[i], (s32 *)&gNextRawFT4->xy0, &gGteP, &gGteFlag);
            gOtz = otz;
            if (otz >= 0x20 && !(gGteFlag & ~0x1FFF)) {
                s = ((gSinTable[(d->lives[i] * 64) & 0xFFF] >> 2) * gProjDist / otz) >> 8;
                c = ((gSinTable[(d->lives[i] * 64 + 0x400) & 0xFFF] >> 2) * gProjDist / otz) >> 12;
                a = (s * d->sizes[i]) >> 4;
                b = (c * d->sizes[i]) >> 4;
                ((POLY_FT4 *)gNextRawFT4)->y1 = b + ((POLY_FT4 *)gNextRawFT4)->y0;
                ((POLY_FT4 *)gNextRawFT4)->x2 = ((POLY_FT4 *)gNextRawFT4)->x0 - s;
                ((POLY_FT4 *)gNextRawFT4)->y3 = ((POLY_FT4 *)gNextRawFT4)->y0 - s;
                ((POLY_FT4 *)gNextRawFT4)->x1 = a + ((POLY_FT4 *)gNextRawFT4)->x0;
                ((POLY_FT4 *)gNextRawFT4)->y2 = ((POLY_FT4 *)gNextRawFT4)->y0 - c;
                ((POLY_FT4 *)gNextRawFT4)->x3 = c + ((POLY_FT4 *)gNextRawFT4)->x0;
                ((POLY_FT4 *)gNextRawFT4)->y0 = a + ((POLY_FT4 *)gNextRawFT4)->y0;
                ((POLY_FT4 *)gNextRawFT4)->x0 = ((POLY_FT4 *)gNextRawFT4)->x0 - b;
                ((POLY_FT4 *)gNextRawFT4)->tpage = d->tpage;
                ((POLY_FT4 *)gNextRawFT4)->clut = d->clut;
                ((POLY_FT4 *)gNextRawFT4)->u0 = ((POLY_FT4 *)gNextRawFT4)->u2 = d->u0 + (i & 3) * 8;
                ((POLY_FT4 *)gNextRawFT4)->u1 = ((POLY_FT4 *)gNextRawFT4)->u3 = ((POLY_FT4 *)gNextRawFT4)->u2 + 7;
                ((POLY_FT4 *)gNextRawFT4)->v0 = ((POLY_FT4 *)gNextRawFT4)->v1 = d->v0 + ((i >> 2) & 3) * 8;
                ((POLY_FT4 *)gNextRawFT4)->v2 = ((POLY_FT4 *)gNextRawFT4)->v3 = ((POLY_FT4 *)gNextRawFT4)->v1 + 7;
                alive = -1;
                if (gOtz > 0x100) {
                    AddPrim(gCurOt + ((gOtz - 0x100) >> 3), gNextRawFT4++);
                }
            }
        }
    } while (i--);
    PopMatrix();
    if (alive == 0) {
        removeCurrentTask();
    }
}

void createChips(SVECTOR *pos, SVECTOR *dir, u16 type) {
    struct Task *t = (struct Task *)createTask(chipsTask, 0x10, 0x29A);
    Chips *p;
    s16 i;

    if (t != NULL) {
        i = 31;
        p = (Chips *)t->vals;
        p->floorY = -0x400;
        p->pos.vx = pos->vx;
        p->pos.vy = pos->vy;
        p->pos.vz = pos->vz;
        p->dir.vx = dir->vx;
        p->dir.vy = dir->vy;
        p->dir.vz = dir->vz;
        do {
            p->offset[i].vx = randRange(0x20) - 0x10;
            p->offset[i].vy = randRange(0x20) - 0x10;
            p->offset[i].vz = randRange(0x20) - 0x10;
            p->vel[i].vx = dir->vx;
            p->vel[i].vy = dir->vy;
            p->vel[i].vz = dir->vz;
            p->vel[i].vx = -dir->vx >> 8;
            p->vel[i].vy = -dir->vy >> 8;
            p->vel[i].vz = -dir->vz >> 8;
            p->vel[i].vx = randRange(0x20) - 0x10 + p->vel[i].vx;
            p->vel[i].vy = randRange(0x20) - 0x10 + p->vel[i].vy;
            p->vel[i].vz = randRange(0x20) - 0x10 + p->vel[i].vz;
            p->sizes[i] = randRange(0x10) + 8;
            p->lives[i] = randRange(8) + 0x20;
            p->tex = type / 60;
            p->u0 = gTexInfo[p->tex].u0;
            p->v0 = gTexInfo[p->tex].v0;
            p->tpage = gTexInfo[p->tex].tpage1;
            p->clut = gTexInfo[p->tex].cluts[(s16)randRange(8)];
        } while (i--);
    }
}

typedef struct {
    SVECTOR pos[8];
    s16 radius[8];
    s16 spins[8];
    s16 angles[8];
    s16 starting[8];
    s16 fadeSpeed[8];
    u8 fadingIn[8];
    s16 bright[8];
    s16 unkA8[8];
    s16 riseSpeed[8];
} Puffs;

void puffsTask(void) {
    s16 sxy[2];
    Puffs *d = (Puffs *)gCurTask->vals;
    POLY_FT4 *prim = (POLY_FT4 *)gNextPrim;
    s16 i;
    s16 done = -1;
    s32 z;
    s32 otz;
    s16 s;
    s16 c;
    u8 col;

    if ((u8 *)prim - gPrimStart > 0xD6BF) {
        removeCurrentTask();
        return;
    }
    SetRotMatrix(&gViewMatrix);
    SetTransMatrix(&gViewMatrix);
    i = 8;
    while (i--) {
        if (d->starting[i] != 0) {
            d->angles[i] += d->spins[i];
            d->pos[i].vy += d->riseSpeed[i];
            done = 0;
            if (d->fadingIn[i] != 0) {
                d->bright[i] += d->fadeSpeed[i];
                if (d->bright[i] >= 0x100) {
                    d->bright[i] = 0xFF;
                    d->fadingIn[i] = 0;
                }
            } else {
                d->bright[i] -= d->fadeSpeed[i];
                if (d->bright[i] < 0) {
                    d->bright[i] = 0;
                    d->starting[i] = 0;
                }
            }
            col = (u16)d->bright[i] >> 3;
            otz = RotTransPers(&d->pos[i], (s32 *)sxy, &gGteP, &gGteFlag);
            gOtz = otz;
            if (otz > 0x80 && !(gGteFlag & ~0x1FFF)) {
                s = gSinTable[d->angles[i] & 0xFFF];
                c = gSinTable[(d->angles[i] + 0x400) & 0xFFF];
                z = otz - 0x80;
                gOtz = z;
                if (z < 0x200) {
                    s = ((s * d->radius[i]) >> 12) * gProjDist / 512;
                    c = ((c * d->radius[i]) >> 12) * gProjDist / 512;
                } else {
                    s = ((s * d->radius[i]) >> 12) * gProjDist / z;
                    c = ((c * d->radius[i]) >> 12) * gProjDist / z;
                }
                prim->x1 = s + sxy[0];
                prim->y1 = c + sxy[1];
                prim->x2 = sxy[0] - s;
                prim->y2 = sxy[1] - c;
                prim->x3 = c + sxy[0];
                prim->y3 = sxy[1] - s;
                prim->x0 = sxy[0] - c;
                prim->y0 = s + sxy[1];
                *(u32 *)&prim->u0 = *(u32 *)&gTexInfo[9].u0;
                *(u32 *)&prim->u1 = ((TexWords *)gTexInfo)[9].uv1c;
                *(u16 *)&prim->u2 = ((TexWords *)gTexInfo)[9].uv2;
                *(u16 *)&prim->u3 = ((TexWords *)gTexInfo)[9].uv3;
                SetPolyFT4(prim);
                prim->r0 = col;
                prim->g0 = col;
                prim->b0 = col;
                SetSemiTrans(prim, 1);
                AddPrim(gCurOt + (gOtz >> 3), prim++);
            }
        }
    }
    gNextPrim = (PackedFT4 *)prim;
    if (done != 0) {
        removeCurrentTask();
    }
}

void puffsTask(void);

void createPuffs(SVECTOR *pos) {
    struct Task *t = createTask(puffsTask, 0x10, 0xC8);
    Puffs *d;
    s16 i;
    s16 r;

    if (t != NULL) {
        d = (Puffs *)t->vals;
        i = 7;
        do {
            r = randRange(0x1000);
            (d->pos + i)->vx = pos->vx;
            (d->pos + i)->vy = pos->vy;
            (d->pos + i)->vz = pos->vz;
            d->radius[i] = lerp12(1, 0x10, r);
            d->starting[i] = 1;
            d->spins[i] = randRange(8) + 0x10;
            if (i & 1) {
                d->spins[i] = -d->spins[i];
            }
            d->fadeSpeed[i] = lerp12(0x20, 0x10, r);
            d->riseSpeed[i] = lerp12(0, 8, r);
            d->bright[i] = lerp12(0x80, 0, r);
            d->angles[i] = randRange(0x1000);
            d->fadingIn[i] = 0xFF;
            d->unkA8[i] = 0;
        } while (i--);
    }
}

typedef struct {
    SVECTOR pos[16];
    SVECTOR vel[16];
    SVECTOR origin;
    u8 pad108[8];
    SVECTOR dir;
    u8 brightness[16];
    s16 timer;
    s16 visible;
    s16 floorY;
    s16 endless;
    s16 burstTime;
} Sparks;

void initSpark(s16 i) {
    Sparks *d = (Sparks *)gCurTask->vals;

    d->pos[i].vx = randRange(8) - 4;
    d->pos[i].vy = randRange(8) - 4;
    d->pos[i].vz = randRange(8) - 4;
    d->vel[i].vx = -d->dir.vx >> 7;
    d->vel[i].vy = -d->dir.vy >> 7;
    d->vel[i].vz = -d->dir.vz >> 7;
    d->vel[i].vz = randRange(16) + (s16)(d->vel[i].vz - 8);
    d->vel[i].vx = randRange(16) + (s16)(d->vel[i].vx - 8);
    d->vel[i].vy = randRange(16) + (s16)(d->vel[i].vy - 8);
    d->brightness[i] = 0xFF;
}

void splitSpark(s16 i) {
    Sparks *d = (Sparks *)gCurTask->vals;
    s16 j;
    s16 dx, dy, dz;

    j = randRange(0x10);
    if (d->brightness[i] != 0) {
        d->pos[j].vx = d->pos[i].vx;
        d->pos[j].vy = d->pos[i].vy;
        d->pos[j].vz = d->pos[i].vz;
        dx = randRange(0x20) - 0x10;
        dy = randRange(0x20) - 0x10;
        dz = randRange(0x20) - 0x10;
        d->vel[j].vx = dx + d->vel[i].vx;
        d->vel[j].vy = dy + d->vel[i].vy;
        d->vel[j].vz = dz + d->vel[i].vz;
        d->vel[i].vx -= dx;
        d->vel[i].vy -= dy;
        d->vel[i].vz -= dz;
        d->brightness[j] = d->brightness[i];
    }
}

void sparksTask(void) {
    Sparks *d = (Sparks *)gCurTask->vals;
    LINE_G2 *prim = gNextPrim;
    LINE_G2 *p;
    LINE_G2 *t;
    s16 b;
    s16 i;

    if ((u8 *)prim - gPrimStart > 0xD6BF) {
        removeCurrentTask();
        return;
    }
    PushMatrix();
    d->visible = 0;
    gRelPos.vx = d->origin.vx - gCameraPos.vx;
    gRelPos.vy = d->origin.vy - gCameraPos.vy;
    gRelPos.vz = d->origin.vz - gCameraPos.vz;
    ApplyMatrix(&gViewMatrix, &gRelPos, &gTempVec);
    SetRotMatrix(&gViewMatrix);
    TransMatrix(&gTempMatrix, &gTempVec);
    SetTransMatrix(&gTempMatrix);
    gOtz = RotTransPers(&gZeroVec, (s32 *)&prim->x1, &gGteP, &gGteFlag);
    if (gOtz < 0x200 || gOtz > 0x1000 || (gGteFlag & ~0x1FFF) != 0) {
        PopMatrix();
        removeCurrentTask();
        return;
    }
    gOtz -= 0x100;
    i = 15;
    p = prim;
    do {
        if (d->brightness[i] != 0) {
            b = d->brightness[i];
            b -= 8;
            if (b < 0) {
                d->brightness[i] = 0;
            } else {
                d->brightness[i] = b;
                RotTransPers(&d->pos[i], (s32 *)&prim->x0, &gGteP, &gGteFlag);
                if (!(gGteFlag & ~0x1FFF)) {
                    LoadAverageShort12(&d->pos[i], &d->vel[i], 0x1000, b * 16, &d->pos[i]);
                    d->vel[i].vy -= 2;
                    if (d->pos[i].vy < d->floorY) {
                        d->vel[i].vy = randRange(0x20);
                    }
                    RotTransPers(&d->pos[i], (s32 *)&prim->x1, &gGteP, &gGteFlag);
                    if (!(gGteFlag & ~0x1FFF)) {
                        SetLineG2(prim);
                        SetSemiTrans(prim, 1);
                        p->r0 = 0;
                        p->g0 = 0;
                        p->b0 = 0;
                        p->r1 = b;
                        p->g1 = b >> 1;
                        p->b1 = b >> 2;
                        t = p;
                        p++;
                        prim++;
                        AddPrim(gCurOt + (gOtz >> 3), t);
                        d->visible = -1;
                    }
                }
            }
        }
    } while (i--);
    SetDrawMode(prim, 1, 1, gTexInfo[0].tpage1, 0);
    AddPrim(gCurOt + (gOtz >> 3), prim);
    gNextPrim = (u8 *)prim + 0xC;
    splitSpark((s16)randRange(0x10));
    splitSpark((s16)randRange(0x10));
    if (d->timer != 0) {
        if (--d->timer == 0) {
            d->timer = randRange(40) + 1;
            d->burstTime = randRange(10) + 1;
        }
    }
    if (d->timer < d->burstTime && d->endless != 0) {
        initSpark((s16)randRange(0x10));
        initSpark((s16)randRange(0x10));
    }
    PopMatrix();
    if (d->visible == 0 && d->endless == 0) {
        removeCurrentTask();
    }
}

void initSpark(s16);
void sparksTask(void);

void sparksInitTask(void) {
    s16 i = 15;
    Sparks *p = (Sparks *)gCurTask->vals;

    do {
        initSpark(i);
    } while (i--);
    p->timer = 1;
    p->visible = 0;
    p->floorY = -0x400;
    p->burstTime = 1;
    if (gCurTask->func == gDeadTaskFunc) {
        TRAP();
    } else {
        gCurTask->func = sparksTask;
    }
}

void sparksInitTask(void);

void createSparks(SVECTOR *a, SVECTOR *b, s16 c) {
    struct Task *t = (struct Task *)createTask(sparksInitTask, 0x10, 0x132);
    Sparks *d;

    if (t != NULL) {
        d = (Sparks *)t->vals;
        d->origin.vx = a->vx;
        d->origin.vy = a->vy;
        d->origin.vz = a->vz;
        d->dir.vx = b->vx;
        d->dir.vy = b->vy;
        d->dir.vz = b->vz;
        d->endless = c;
    }
}

extern s32 gSz0;
extern s32 gSz1;
extern s32 gSz2;
extern s32 gSz3;
typedef struct {
    SVECTOR v0[30];
    SVECTOR v1[30];
    SVECTOR v2[30];
    SVECTOR v3[30];
    s16 next;
} Splats;

void bulletHolesTask(void) {
    s16 i;
    PackedFT4 *prim = gNextPrim;
    Splats *p = (Splats *)gCurTask->vals;

    if ((u8 *)prim - gPrimStart > 0xD34F) {
        return;
    }
    SetRotMatrix(&gViewMatrix);
    SetTransMatrix(&gViewMatrix);
    i = 30;
    while (i--) {
        if (p->v0[i].pad != 0) {
            if (RotNclip4(&p->v3[i], &p->v2[i], &p->v1[i], &p->v0[i], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &gGteP, &gOtz, &gGteFlag) > 0 && !(gGteFlag & ~0x1FFF)) {
                *(u32 *)&prim->uv0 = ((TexWords *)gTexInfo)[10].uv0;
                *(u32 *)&prim->uv1 = ((TexWords *)gTexInfo)[10].uv1b;
                prim->uv2 = ((TexWords *)gTexInfo)[10].uv2;
                prim->uv3 = ((TexWords *)gTexInfo)[10].uv3;
                SetPolyFT4(prim);
                SetShadeTex(prim, 0);
                if (p->v1[i].pad != 0) {
                    p->v0[i].pad--;
                } else if (p->next == p->v2[i].pad) {
                    p->v1[i].pad = -1;
                }
                if (p->v0[i].pad < 48) {
                    prim->b0 = prim->g0 = prim->r0 = p->v0[i].pad << 1;
                } else {
                    prim->b0 = prim->g0 = prim->r0 = 96;
                }
                SetSemiTrans(prim, 1);
                ReadSZfifo4(&gSz0, &gSz1, &gSz2, &gSz3);
                if (gSz1 < gSz0) {
                    gSz0 = gSz1;
                }
                if (gSz2 < gSz0) {
                    gSz0 = gSz2;
                }
                if (gSz3 < gSz0) {
                    gSz0 = gSz3;
                }
                gOtz = gSz0 >> 2;
                if (gOtz > 0x100 && gOtz < 6000) {
                    AddPrim(gCurOt + ((gOtz - 0x30) >> 3), prim++);
                }
            }
        }
    }
    gNextPrim = prim;
}

void bulletHolesTask(void);

void bulletHolesInitTask(void) {
    Splats *p = (Splats *)gCurTask->vals;
    s16 i = 29;

    do {
        p->v0[i].pad = 0;
        p->v1[i].pad = 0;
    } while (i--);
    p->next = 0;
    if (gCurTask->func == gDeadTaskFunc) {
        TRAP();
    } else {
        gCurTask->func = bulletHolesTask;
    }
}

void bloodSplatsTask(void) {
    s16 i;
    s16 floor;
    PackedFT4 *prim = gNextPrim;
    Splats *p = (Splats *)gCurTask->vals;

    if ((u8 *)prim - gPrimStart > 0xD34F) {
        return;
    }
    SetRotMatrix(&gViewMatrix);
    SetTransMatrix(&gViewMatrix);
    i = 30;
    while (i--) {
        if (p->v0[i].pad != 0) {
            RotTransPers4(&p->v3[i], &p->v2[i], &p->v1[i], &p->v0[i], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &gGteP, &gGteFlag);
            if (!(gGteFlag & ~0x1FFF)) {
                *(u32 *)&prim->uv0 = ((TexWords *)gTexInfo)[5].uv0;
                *(u32 *)&prim->uv1 = ((TexWords *)gTexInfo)[5].uv1b;
                prim->uv2 = ((TexWords *)gTexInfo)[5].uv2;
                prim->uv3 = ((TexWords *)gTexInfo)[5].uv3;
                SetPolyFT4(prim);
                SetShadeTex(prim, 0);
                if (p->v0[i].pad < 48) {
                    prim->b0 = prim->g0 = p->v0[i].pad << 1;
                    prim->r0 = 0;
                } else {
                    prim->r0 = 0;
                    prim->b0 = prim->g0 = 128;
                }
                floor = p->v1[i].pad;
                if (p->v0[i].vy > floor) {
                    p->v0[i].vy -= p->v2[i].pad * gFrameStep;
                }
                if (p->v1[i].vy > floor) {
                    p->v1[i].vy -= p->v2[i].pad * gFrameStep;
                }
                if (p->v3[i].vy > floor) {
                    p->v3[i].vy -= p->v3[i].pad * gFrameStep;
                }
                if (p->v2[i].vy > floor) {
                    p->v2[i].vy -= p->v3[i].pad * gFrameStep;
                }
                SetSemiTrans(prim, 1);
                ReadSZfifo4(&gSz0, &gSz1, &gSz2, &gSz3);
                if (gSz1 < gSz0) {
                    gSz0 = gSz1;
                }
                if (gSz2 < gSz0) {
                    gSz0 = gSz2;
                }
                if (gSz3 < gSz0) {
                    gSz0 = gSz3;
                }
                gOtz = gSz0 >> 2;
                if (gOtz > 0x80 && gOtz < 6000) {
                    AddPrim(gCurOt + ((gOtz - 0x80) >> 3), prim++);
                }
                p->v0[i].pad--;
            }
        }
    }
    gNextPrim = prim;
}

void bloodSplatsTask(void);

void bloodSplatsInitTask(void) {
    Splats *p = (Splats *)gCurTask->vals;
    s16 i = 29;

    do {
        p->v0[i].pad = 0;
        p->v1[i].pad = 0;
    } while (i--);
    p->next = 0;
    if (gCurTask->func == gDeadTaskFunc) {
        TRAP();
    } else {
        gCurTask->func = bloodSplatsTask;
    }
}

void getDirection(SVECTOR *a, SVECTOR *b, SVECTOR *out) {
    out->vx = b->vx - a->vx;
    out->vy = b->vy - a->vy;
    out->vz = b->vz - a->vz;
    normalizeVec(out);
}

void offsetPointRandom(SVECTOR *out, SVECTOR *base, SVECTOR *dir, s16 n) {
    s16 k;

    k = randRange(n);
    k += n;
    out->vx = base->vx + ((dir->vx * k) >> 12);
    out->vy = base->vy + ((dir->vy * k) >> 12);
    out->vz = base->vz + ((dir->vz * k) >> 12);
}

void addBulletHole(SVECTOR *pos, CollisionFace *f) {
    SVECTOR c;
    SVECTOR d0;
    SVECTOR d1;
    SVECTOR d2;
    SVECTOR d3;
    Splats *p = (Splats *)gTaskPtrs[3]->vals;
    s32 t;
    s16 n;

    if ((u32)gTaskPtrs[3] < 8) {
        return;
    }
    if ((f->tex / 60U) >> 6 == 6) {
        return;
    }
    t = f->clut & 0x3F;
    if (t == 0x1C) {
        return;
    }
    if (t == 0x1D) {
        return;
    }
    if (t == 0x32) {
        return;
    }
    if (t == 0x1E) {
        return;
    }
    if (t == 0x2D) {
        return;
    }
    c.vx = (f->v[0]->vx + f->v[1]->vx + f->v[2]->vx + f->v[3]->vx) >> 2;
    c.vy = (f->v[0]->vy + f->v[1]->vy + f->v[2]->vy + f->v[3]->vy) >> 2;
    c.vz = (f->v[0]->vz + f->v[1]->vz + f->v[2]->vz + f->v[3]->vz) >> 2;
    getDirection(&c, f->v[0], &d0);
    getDirection(&c, f->v[1], &d1);
    getDirection(&c, f->v[2], &d2);
    getDirection(&c, f->v[3], &d3);
    n = p->next;
    offsetPointRandom(&p->v0[n], pos, &d0, 0x20);
    offsetPointRandom(&p->v1[n], pos, &d1, 0x20);
    offsetPointRandom(&p->v2[n], pos, &d2, 0x20);
    offsetPointRandom(&p->v3[n], pos, &d3, 0x20);
    p->v0[n].pad = 0x30;
    p->v1[n].pad = 0;
    p->v2[n].pad = absInt(p->next - 4) % 30;
    p->next = (p->next + 1) % 30;
}

void addBloodSplat(SVECTOR *pos, CollisionFace *f) {
    SVECTOR c;
    SVECTOR r;
    SVECTOR d0;
    SVECTOR d1;
    SVECTOR d2;
    SVECTOR d3;
    SVECTOR *v[4];
    SVECTOR unused;
    Splats *p = (Splats *)gTaskPtrs[5]->vals;
    s32 y;
    s32 n;
    s32 len;
    s16 k;

    if ((u32)gTaskPtrs[5] < 8) {
        return;
    }
    if (gSaveData->gore == 0) {
        return;
    }
    c.vx = (f->v[0]->vx + f->v[1]->vx + f->v[2]->vx + f->v[3]->vx) >> 2;
    c.vy = (f->v[0]->vy + f->v[1]->vy + f->v[2]->vy + f->v[3]->vy) >> 2;
    c.vz = (f->v[0]->vz + f->v[1]->vz + f->v[2]->vz + f->v[3]->vz) >> 2;
    getFaceNormal(f->v[0], f->v[1], f->v[2], &gTempPos2);
    if (gTempPos2.vy > 4000) {
        return;
    }
    gTempPos.vx = c.vx;
    gTempPos.vy = c.vy;
    gTempPos.vz = c.vz;
    findFloorFace(&gTempPos);
    y = gTempPos.vy;
    v[0] = f->v[0];
    v[1] = f->v[1];
    v[2] = f->v[2];
    v[3] = f->v[3];
    turnQuadUpright(v);
    n = lerp12(0, 16, gSaveData->gore);
    len = lerp12(80, 150, gSaveData->gore);
    while (--n != -1) {
        r.vx = c.vx + randRange(1200) - 600;
        r.vy = c.vy + randRange(1200) - 600;
        r.vz = c.vz + randRange(1200) - 600;
        getDirection(&r, v[0], &d0);
        getDirection(&r, v[1], &d1);
        getDirection(&r, v[2], &d2);
        getDirection(&r, v[3], &d3);
        k = p->next;
        offsetPointRandom(&p->v0[k], pos, &d0, len);
        offsetPointRandom(&p->v1[k], pos, &d1, len);
        offsetPointRandom(&p->v2[k], pos, &d2, len);
        offsetPointRandom(&p->v3[k], pos, &d3, len);
        p->v1[k].pad = y;
        p->v0[k].pad = 180;
        p->v2[k].pad = randRange(5) + 1;
        p->v3[k].pad = randRange(3);
        p->next = (p->next + 1) % 30;
    }
}

typedef struct {
    SVECTOR pos;
    SVECTOR v[4];
    u8 uv[4][2];
    u16 tpage;
    u16 clut;
    SVECTOR rot;
    s16 drx, dry, drz;
    s16 pad42;
    s16 vx, vy, vz;
    s16 pad4A;
    s16 bounces;
    s16 floor;
} FaceShard;

typedef struct {
    FaceShard piece[4];
    u16 frame;
} FaceShards;

void faceShardsTask(void) {
    FaceShards *d = (FaceShards *)gCurTask->vals;
    FaceShard *p;
    FaceShard *q;
    s16 visible = 0;
    s16 k;

    if ((u8 *)gNextRawFT4 - gRawFT4Start > 0x1625F) {
        goto kill;
    }
    PushMatrix();
    q = &d->piece[d->frame = (d->frame + 1) & 3];
    if (q->vy < -0x3C && q->bounces < 2) {
        addBlastAt(q, 0x320, 0x190, 0x7D0, 3);
    }
    k = 4;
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
            if (gOtz > 8 && !(gGteFlag & ~0x1FFF)) {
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
                if (gOtz > 0) {
                    AddPrim(gCurOt + (gOtz >> 3), gNextRawFT4++);
                }
            }
            p = &d->piece[k];
            p->pos.vy += p->vy * gFrameStep;
            p->pos.vx += p->vx * gFrameStep;
            p->pos.vz += p->vz * gFrameStep;
            if (p->pos.vy < p->floor) {
                p->vy = randRange(0x30);
                p->vx = randRange(0x30) - 0x18;
                p->vz = randRange(0x30) - 0x18;
                p->drx = randRange(0x100) - 0x80;
                p->dry = randRange(0x100) - 0x80;
                p->drz = randRange(0x100) - 0x80;
                p->pos.vy = p->floor;
                p->bounces++;
                if (k == 0) {
                    playImpactSound(0x4A, d);
                }
            }
            d->piece[k].vy -= gFrameStep * 2;
            d->piece[k].rot.vx += d->piece[k].drx;
            d->piece[k].rot.vy += d->piece[k].dry;
            d->piece[k].rot.vz += d->piece[k].drz;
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
    SVECTOR *v[4];
    u16 tex;
    u16 flags;
} ShardFace;

typedef struct {
    u8 c[4];
} ShardColor;

extern u8 gShardVerts[4][4];

void shatterFace(ShardFace *q) {
    SVECTOR pts[9];
    u8 uv[9][2];
    u16 t[7];
    ShardColor unused = {{3, 1, 7, 6}};
    FaceShards *d;
    struct Task *task;
    u16 idx;
    s16 i;
    s16 j;
    s16 n;

    if (q->v[3] == (SVECTOR *)-1) {
        return;
    }
    if (q->v[3] == q->v[2]) {
        return;
    }
    playImpactSound(0x3D, q->v[0]);
    task = (struct Task *)createTask(faceShardsTask, 0x10, 0x142);
    if (task == NULL) {
        return;
    }
    d = (FaceShards *)task->vals;
    i = 6;
    do {
        t[i] = randRange(0x800) + 0x400;
    } while (i--);
    pts[0].vx = q->v[3]->vx;
    pts[0].vy = q->v[3]->vy;
    pts[0].vz = q->v[3]->vz;
    pts[2].vx = q->v[2]->vx;
    pts[2].vy = q->v[2]->vy;
    pts[2].vz = q->v[2]->vz;
    pts[8].vx = q->v[1]->vx;
    pts[8].vy = q->v[1]->vy;
    pts[8].vz = q->v[1]->vz;
    pts[6].vx = q->v[0]->vx;
    pts[6].vy = q->v[0]->vy;
    pts[6].vz = q->v[0]->vz;
    lerpVec3(&pts[0].vx, &pts[2].vx, t[0], &pts[1].vx);
    lerpVec3(&pts[0].vx, &pts[6].vx, t[1], &pts[3].vx);
    lerpVec3(&pts[2].vx, &pts[8].vx, t[2], &pts[5].vx);
    lerpVec3(&pts[6].vx, &pts[8].vx, t[3], &pts[7].vx);
    lerpVec3(&pts[0].vx, &pts[8].vx, t[4], &gTempPos.vx);
    lerpVec3(&pts[2].vx, &pts[6].vx, t[5], &gTempPos2.vx);
    lerpVec3(&gTempPos.vx, &gTempPos2.vx, t[6], &pts[4].vx);
    idx = q->tex / 60U;
    uv[0][0] = gTexInfo[idx].u0;
    uv[0][1] = gTexInfo[idx].v0;
    uv[2][0] = gTexInfo[idx].u1;
    uv[2][1] = gTexInfo[idx].v1;
    uv[8][0] = gTexInfo[idx].u3;
    uv[8][1] = gTexInfo[idx].v3;
    uv[6][0] = gTexInfo[idx].u2;
    uv[6][1] = gTexInfo[idx].v2;
    lerpUv(&gTexInfo[idx].u0, &gTexInfo[idx].u1, t[0], uv[1]);
    lerpUv(&gTexInfo[idx].u0, &gTexInfo[idx].u2, t[1], uv[3]);
    lerpUv(&gTexInfo[idx].u1, &gTexInfo[idx].u3, t[2], uv[5]);
    lerpUv(&gTexInfo[idx].u2, &gTexInfo[idx].u3, t[3], uv[7]);
    lerpUv(&gTexInfo[idx].u0, &gTexInfo[idx].u3, t[4], (u8 *)&gTempPos);
    lerpUv(&gTexInfo[idx].u1, &gTexInfo[idx].u2, t[5], (u8 *)&gTempPos2);
    lerpUv((u8 *)&gTempPos, (u8 *)&gTempPos2, t[6], uv[4]);
    i = 3;
    do {
        gTempVec2.vx = 0;
        gTempVec2.vy = 0;
        gTempVec2.vz = 0;
        j = 3;
        do {
            n = gShardVerts[i][j];
            gTempVec2.vx += pts[n].vx;
            gTempVec2.vy += pts[n].vy;
            gTempVec2.vz += pts[n].vz;
        } while (j--);
        gTempVec2.vx >>= 2;
        gTempVec2.vy >>= 2;
        gTempVec2.vz >>= 2;
        (d->piece + i)->pos.vx = gTempVec2.vx;
        (d->piece + i)->pos.vy = gTempVec2.vy;
        (d->piece + i)->pos.vz = gTempVec2.vz;
        gTempPos.vx = gTempVec2.vx;
        gTempPos.vy = gTempVec2.vy;
        gTempPos.vz = gTempVec2.vz;
        findFloorFace(&gTempPos);
        d->piece[i].floor = gTempPos.vy;
        j = 3;
        do {
            n = gShardVerts[i][j];
            d->piece[i].v[j].vx = pts[n].vx - d->piece[i].pos.vx;
            d->piece[i].v[j].vy = pts[n].vy - d->piece[i].pos.vy;
            d->piece[i].v[j].vz = pts[n].vz - d->piece[i].pos.vz;
            d->piece[i].uv[j][0] = uv[n][0];
            d->piece[i].uv[j][1] = uv[n][1];
        } while (j--);
        d->piece[i].tpage = gTexInfo[idx].tpage0;
        d->piece[i].clut = gTexInfo[idx].cluts[q->flags >> 8];
        d->piece[i].rot.vx = 0;
        d->piece[i].rot.vy = 0;
        d->piece[i].rot.vz = 0;
        d->piece[i].drx = randRange(0x20) - 0x10;
        d->piece[i].dry = randRange(0x20) - 0x10;
        d->piece[i].drz = randRange(0x20) - 0x10;
        d->piece[i].vx = 0;
        d->piece[i].vy = -randRange(0x10);
        d->piece[i].vz = 0;
        d->piece[i].bounces = 0;
    } while (i--);
}

INCLUDE_SDATA("asm/dh2/nonmatchings/game_54F04", D_800B6644);

typedef struct {
    s16 dist;
    u16 dx;
    u16 dz;
} ViewCell;

typedef struct {
    s16 pad0;
    u16 x;
    u16 z;
    u16 w;
    u16 h;
    u8 pad0A[0xE];
    FaceCell *cells;
} MapInfo;

extern ViewCell gViewCells[];
extern s16 gViewRowStart[][32];
extern MapInfo gMap;

void damageFacesNear(FaceDamage *obj, s32 a, s32 b) {
    SVECTOR v;
    s16 range;
    s16 n = b;
    u16 x = gMap.x + (((SVECTOR *)obj)->vx >> 9);
    u16 z = gMap.z + (((SVECTOR *)obj)->vz >> 9);
    u16 x2;
    u16 z2;
    u16 r;
    s16 t;
    s16 i;
    s16 k;
    CollisionFace *f;
    FaceCell *row;

    range = a;
    x2 = x;
    z2 = z;
    if (x2 < gMap.w && z2 < gMap.h) {
        row = gMap.cells + gMap.w * z2;
        row += x2;
        f = (CollisionFace *)row->faces;
        if (f != NULL) {
            do {
                getFaceCenter(f, &v);
                if (distance3D(&v, (SVECTOR *)obj) <= range) {
                    t = f->tex / 60U;
                    r = getDamagedTex(t, (void *)f) * 60;
                    dimFace((s32 *)f);
                    if (gTexDamaged != 0) {
                        breakFace(f, &v);
                        f->tex = r;
                        if (--n <= 0) {
                            return;
                        }
                    }
                    f->tex = r;
                }
            } while (!((f++)->clut & 0x80));
        }
    }
    for (i = 0; i < 2; i++) {
        for (k = gViewRowStart[i][0]; gViewCells[k].dist < 0x1000; k++) {
            z2 = z + gViewCells[k].dz;
            x2 = x + gViewCells[k].dx;
            if (x2 < gMap.w && z2 < gMap.h) {
                row = gMap.cells + gMap.w * z2;
                row += x2;
                f = (CollisionFace *)row->faces;
                if (f != NULL) {
                    do {
                        getFaceCenter(f, &v);
                        if (distance3D(&v, (SVECTOR *)obj) <= range) {
                            t = f->tex / 60U;
                    r = getDamagedTex(t, (void *)f) * 60;
                            dimFace((s32 *)f);
                            if (gTexDamaged != 0) {
                                breakFace(f, &v);
                                f->tex = r;
                                if (--n <= 0) {
                                    return;
                                }
                            }
                            f->tex = r;
                        }
                    } while (!((f++)->clut & 0x80));
                }
            }
        }
    }
}

void damageFacesTask(void) {
    FaceDamage *obj = (FaceDamage *)gCurTask->vals;

    damageFacesNear(obj, 0x400, 1);
    if (++obj->time > 30) {
        removeCurrentTask();
    }
}

void createFaceDamage(SVECTOR *pos) {
    struct Task *t = (struct Task *)createTask(damageFacesTask, 0x10, 0xA);
    FaceDamage *d;

    if (t != NULL) {
        d = (FaceDamage *)t->vals;
        d->time = 0;
        d->x = pos->vx;
        d->y = pos->vy;
        d->z = pos->vz;
    }
}

void enemyMissileTask(void) {
    Actor *p = (Actor *)gCurTask->vals;
    Player *t;
    SVECTOR v;
    s16 n;

    if ((u32)gTaskPtrs[2] < 8 || (u32)gTaskPtrs[1] < 8) {
        return;
    }
    t = (Player *)gTaskPtrs[2]->vals;
    ((Camera *)gTaskPtrs[1]->vals)->countdown = 10;
    v.vx = p->pos.vx;
    v.vz = p->pos.vz;
    v.vy = p->pos.vy + ((p->arc * p->arcHeight) >> 12);
    if (takeHit()) {
        addPendingScore(5000);
        explodeModel(&v, &p->rot, p->model, 0, 0, 0);
        explodeModel(&v, &p->rot, p->model, 0, 0, 0);
        gActorCount--;
        removeCurrentTask();
        return;
    }
    SetRotMatrix(&gViewMatrix);
    SetTransMatrix(&gViewMatrix);
    p->boxX = -200;
    p->boxW = 400;
    p->boxY = -200;
    p->boxH = 400;
    addThreat(&v, 0x1000, 0x200, 0, -1, gCurTask);
    drawModel((void *)gModels[p->model], &v, &p->rot, -1);
    addMarker();
    n = gFrameStep;
    while (n--) {
        p->arc += p->arcSpeed;
        p->arcSpeed--;
        p->pos.vx += p->velX;
        p->pos.vy += p->velY;
        p->pos.vz += p->velZ;
        p->rot.vx += p->spinX;
        p->rot.vy += p->spinY;
        if (--p->timer == 0) {
            t->hurt = p->weapon;
            gActorCount--;
            removeCurrentTask();
            return;
        }
    }
}

void createEnemyMissile(SVECTOR *pos, u8 type, s16 flag, struct Task *t) {
    struct Task *task;
    Actor *o;

    task = (struct Task *)createTask(enemyMissileTask, 3, sizeof(Actor));
    if (task != NULL) {
        o = (Actor *)task->vals;
        o->pos.vx = pos->vx;
        o->pos.vy = pos->vy;
        o->pos.vz = pos->vz;
        gActorCount++;
        o->weapon = type;
        if (flag == 0) {
            o->timer = 0x80;
            o->spinX = randRange(0x80) - 0x40;
            o->spinY = randRange(0x80) - 0x40;
            o->arcHeight = randRange(0x100) + 0x100;
            o->model = 3;
        } else if (flag == 1) {
            o->timer = 0xA0;
            o->spinX = 0x80;
            o->spinY = 0;
            o->arcHeight = randRange(0x100) + 0x100;
            o->model = 5;
            o->rot.vz = randRange(0x200) - 0x100;
            playSoundAtPos(0x31, pos);
        }
        o->parent = t;
        if (t != NULL) {
            o->parentId = t->id;
        }
        o->velX = (gCameraPos.vx - pos->vx) / o->timer;
        o->velY = (gCameraPos.vy - pos->vy) / o->timer;
        o->velZ = (gCameraPos.vz - pos->vz) / o->timer;
        o->isPerson = 0;
        o->vehicleKind = 0;
        o->marked = 2;
        o->isModel = 0;
        o->hitDelay = 0;
        o->arc = 0;
        o->unk220 = -1;
        o->hit = 0;
        o->health = 1;
        o->unk224 = 1;
        o->shootDelay = o->timer;
        o->arcSpeed = o->timer >> 1;
        getModelBox(o);
    }
}

typedef struct {
    u8 pad0[0x124];
    SVECTOR pos;
    s16 life;
    s16 arc;
    SVECTOR rot;
    SVECTOR vel;
    s16 spinX;
    s16 spinY;
    u8 pad144[4];
    s16 arcSpeed;
    s16 arcHeight;
    s16 dropTotal;
} Grenade;

extern s32 drawTrail();

void grenadeSmokeTask(void) {
    Grenade *p = (Grenade *)gCurTask->vals;
    Player *ctl;

    if ((u32)gTaskPtrs[2] >= 8) {
        ctl = (Player *)gTaskPtrs[2]->vals;
        drawTrail(p);
        p->life += gFrameStep * 100;
        if (p->life > 0x1000) {
            ctl->grenadesOut--;
            removeCurrentTask();
        }
    }
}

extern void *gGrenadeModel;

void addTrailPoint();

void grenadeTask(void) {
    Grenade *p = (Grenade *)gCurTask->vals;
    s16 n;

    if ((u32)gTaskPtrs[2] >= 8) {
        gTempPos.vx = p->pos.vx;
        gTempPos.vz = p->pos.vz;
        gTempPos.vy = p->pos.vy + (p->arc * p->arcHeight >> 12);
        drawModel(gGrenadeModel, &gTempPos, &p->rot, 0);
        addTrailPoint(p, &gTempPos);
        drawTrail(p);
        n = gFrameStep;
        while (n--) {
            p->arc += p->arcSpeed;
            p->arcSpeed--;
            p->pos.vx += p->vel.vx;
            p->pos.vy += p->vel.vy;
            p->pos.vz += p->vel.vz;
            p->rot.vx += p->spinX;
            p->rot.vy += p->spinY;
            if (--p->life == 0) {
                createFireball(&p->pos);
                if (gCurTask->func == gDeadTaskFunc) {
                    TRAP();
                } else {
                    gCurTask->func = grenadeSmokeTask;
                }
            }
        }
    }
}

typedef struct {
    SVECTOR v[24];
    s16 angle[24];
    s16 spin[24];
    s16 head;
    s16 glows;
} Trail;

extern CollisionFace *gGrenadeFace;
extern s32 gGrenadeDist;

void initTrail(Trail *p, s16 v);

s32 throwGrenade(void) {
    SVECTOR n;
    SVECTOR pos;
    SVECTOR *v;
    Player *t;
    Grenade *p;
    CollisionFace *f;
    TaskData *task;
    s32 d;

    if ((u32)gTaskPtrs[2] >= 8) {
        t = (Player *)gTaskPtrs[2]->vals;
        if ((SVECTOR *)t->target == NULL && (CollisionFace *)t->wallFace == NULL) {
            return 0;
        }
        gGrenadeFace = NULL;
        v = (SVECTOR *)t->target;
        if (v != NULL) {
            pos.vx = v->vx;
            pos.vy = v->vy;
            pos.vz = v->vz;
        } else {
            f = (CollisionFace *)t->wallFace;
            gGrenadeFace = f;
            getFaceNormal(f->v[0], f->v[1], f->v[2], &n);
            if (n.vy >= -0xBFF) {
                getFaceCenter(f, &gTempPos);
                f = findFloorFace(&gTempPos);
                if (f == NULL) {
                    f = (CollisionFace *)t->wallFace;
                }
            }
            getFaceCenter(f, &pos);
        }
        d = distanceXZ((Point3 *)&gCameraPos, (Point3 *)&pos);
        if (d < 0x670) {
            showBonusText(0x15);
            return 0;
        }
        gGrenadeDist = d;
        task = createTask(grenadeTask, 3, 0x152);
        if (task == NULL) {
            return 0;
        }
        if (--gGrenadesUntilSpeech == 0) {
            playSpeech(6);
            gGrenadesUntilSpeech = randRange(3) + 3;
        }
        p = (Grenade *)task->data;
        p->pos.vx = pos.vx;
        p->pos.vy = pos.vy;
        p->pos.vz = pos.vz;
        initTrail((Trail *)p, -1);
        d /= 100;
        t->grenadesOut++;
        p->rot.vx = 0;
        p->rot.vy = 0;
        p->rot.vz = 0;
        if (d == 0) {
            d = 2;
        }
        p->vel.vx = (p->pos.vx - gCameraPos.vx) / d;
        p->vel.vy = (p->pos.vy - gCameraPos.vy) / d;
        p->vel.vz = (p->pos.vz - gCameraPos.vz) / d;
        p->pos.vx = gCameraPos.vx;
        p->pos.vy = gCameraPos.vy;
        p->pos.vz = gCameraPos.vz;
        p->arcSpeed = d >> 1;
        p->dropTotal = (p->arcSpeed + 1) * (p->arcSpeed / 2);
        p->arc = 0;
        p->spinX = randRange(0x80) - 0x40;
        p->spinY = randRange(0x80) - 0x40;
        p->life = d - 2;
        p->arcHeight = 0x2000;
        return -1;
    }
}

typedef struct {
    SVECTOR pos;
    SVECTOR v[120];
} Snow;

extern SVECTOR D_800B6644;

void placeSnowflake(Snow *p, s16 i) {
    SVECTOR a = D_800B6644;
    SVECTOR b = D_800B6644;
    s16 d;

    p->v[i].vx = randRange(6000) - 3000;
    p->v[i].vz = randRange(6000) - 3000;
    d = distanceXZ((Point3 *)&gCameraPos, (Point3 *)&p->v[i]);
    p->v[i].vy = gCameraPos.vy + d / 4;
    p->v[i].pad = randRange(16) + 16;
}

void SetTile1(void *p);

void snowTask(void) {
    s16 sxy[2];
    Snow *d = (Snow *)gCurTask->vals;
    TILE_1 *prim = (TILE_1 *)gNextPrim;
    s16 i;
    s16 alive = 0;

    if ((u8 *)prim - gPrimStart > 0xD25F) {
        removeCurrentTask();
        return;
    }
    gRelPos.vx = d->pos.vx - gCameraPos.vx;
    gRelPos.vy = d->pos.vy - gCameraPos.vy;
    gRelPos.vz = d->pos.vz - gCameraPos.vz;
    ApplyMatrix(&gViewMatrix, &gRelPos, &gTempVec);
    SetRotMatrix(&gViewMatrix);
    TransMatrix(&gTempMatrix, &gTempVec);
    SetTransMatrix(&gTempMatrix);
    RotTransPers(&gZeroVec, (s32 *)sxy, &gGteP, &gGteFlag);
    i = 120;
    while (i--) {
        gOtz = RotTransPers(&d->v[i], (s32 *)&prim->x0, &gGteP, &gGteFlag);
        if (gOtz > 0x20 && !(gGteFlag & ~0x1FFF)) {
            SetTile1(prim);
            prim->r0 = i + 60;
            prim->g0 = i + 60;
            prim->b0 = 255;
            AddPrim(gCurOt + (gOtz >> 3), prim++);
            alive = -1;
            d->v[i].vy -= d->v[i].pad;
            d->v[i].vx += (gSinTable[(d->v[i].vz * 4) & 0xFFF] * 32) >> 12;
            d->v[i].vz += (gSinTable[(d->v[i].vx * 5) & 0xFFF] * 32) >> 12;
            if (d->v[i].vy < 0) {
                placeSnowflake(d, i);
            }
        }
    }
    gNextPrim = (PackedFT4 *)prim;
    if (alive == 0) {
        removeCurrentTask();
    }
}

void snowTask(void);

void createSnow(SVECTOR *pos) {
    TaskData *t;
    Snow *d;
    s16 i;

    t = createTask(snowTask, 0x10, 0x3C8);
    if (t != NULL) {
        i = 119;
        d = (Snow *)t->data;
        d->pos.vx = pos->vx;
        d->pos.vy = pos->vy;
        d->pos.vz = pos->vz;
        findFloorFace(&d->pos);
        do {
            placeSnowflake(d, i);
            d->v[i].vy = randRange(d->v[i].vy);
        } while (i--);
    }
}

void flybySoundTask(void) {
    struct Task *t = gCurTask;

    if (t->args[1] <= 0) {
        gSoundReq.volume = 0x3FFF;
        gSoundReq.pan = 0;
        gSoundReq.panStep = 0x100;
        gSoundReq.pitchExtra = 0;
        gSoundReq.pitch = 0x400;
        gSoundReq.pitchStep = 5;
        gSoundReq.sound = 50;
        playSound(&gSoundReq, (s32)voiceSweep);
        gSoundReq.pan = 0x1000;
        gSoundReq.panStep = -0x100;
        gSoundReq.pitchStep = 7;
        gSoundReq.sound = 50;
        playSound(&gSoundReq, (s32)voiceSweep);
    } else {
        t->args[1] -= gFrameStep;
        t->args[0] += gFrameStep * 100;
        if (t->args[0] <= 0x1000) {
            return;
        }
    }
    removeCurrentTask();
}

void addShieldTime(s16 n) {
    s16 *d = (s16 *)gTaskPtrs[2]->vals;

    d[0x1C6] = 1;
    d[0x1C1] += n * 60;
}

void addRocket(void) {
    addPendingScore(4000);
    gRockets++;
}

void addHeart(void) {
    Player *p = (Player *)gTaskPtrs[2]->vals;
    s16 i = gHealth;
    s16 max;

    addPendingScore(10000);
    max = 5;
    // Reconstructed: both cases set the same limit, so no code is left for the test. The
    // original has a join here; the condition is a guess.
    if (gCurWeapon == 2) {
        max = 5;
    }
    if (gHealth < max) {
        p->heartOn[i] = 1;
        p->heartAngle[i] = 1;
        gHealth++;
    }
}

void addGrenade(void) {
    addPendingScore(2000);
    gGrenades++;
}

void giveWeapon(s16 id, s16 arg) {
    WeaponSlot *p;

    if (id == 2) {
        p = &gWeaponSlots[1];
        if (gWeaponSlots[1].owned != 0) {
            gWeaponSlots[1].owned = 1;
        }
    } else {
        p = &gWeaponSlots[0];
        if (id != gCurWeapon) {
            gWeaponSlots[0].owned = 1;
        } else {
            gWeaponSlots[0].owned = 0;
        }
    }
    p->reloading = -1;
    p->nextWeapon = id;
    p->nextFireMode = arg;
    p->slideState = 1;
}

void setFireMode(s16 a) {
    WeaponSlot *p = &gWeaponSlots[0];

    p->nextWeapon = p->weapon;
    if (a == gFireMode) {
        if (p->slideState == 2) {
            p->nextWeapon = p->weapon;
            p->reloading = -1;
            p->slideState = 1;
            p->nextFireMode = p->fireMode;
            if (p->owned == 3) {
                p->owned = 1;
            }
        }
    } else if (a != 1 || p->weapon != 4) {
        if (a == -1) {
            p->nextFireMode = p->fireMode;
        } else {
            p->nextFireMode = a;
        }
        p->slideState = 1;
        if (p->owned != 0) {
            p->owned = 1;
        }
    }
}

void loseWeapon(s16 a, s16 b) {
    if (gWeaponSlots[0].weapon == a) {
        gWeaponSlots[0].nextWeapon = gWeaponSlots[0].weapon;
        gWeaponSlots[0].nextFireMode = b;
        gWeaponSlots[0].slideState = 1;
        if (gWeaponSlots[0].owned == 3) {
            gWeaponSlots[0].owned = 1;
        }
    }
}

void pickupTakenTask(void) {
    Actor *d = (Actor *)gCurTask->vals;
    SVECTOR v;

    v.vy = d->pos.vy + d->arc + 0x100;
    v.vx = d->pos.vx;
    v.vz = d->pos.vz;
    d->unk220 = 0;
    d->arc += gFrameStep * 64;
    d->rot.vy += gFrameStep * 32;
    d->rot.vx += gFrameStep * 35;
    d->rot.vz += gFrameStep * 39;
    drawModel((void *)gModels[d->model], &v, &d->rot, 0);
    if (d->arc > 0x1000) {
        removeCurrentTask();
    }
}

extern PickupKind gPickupKinds[];
extern char *gWeaponTexts[];
extern char *gPickupTexts[];
extern char gTextHealth[];
extern char gTextGrenade[];
extern char gTextRocket[];
extern char gTextShield[];
extern char gTextExplosiveShotGun[];

char *getPickupText(s16 type) {
    switch (gPickupKinds[type].kind) {
    case 0:
        gUnusedPickup = 0;
        return getText(gWeaponTexts[gPickupKinds[type].item]);
    case 1:
        if (gPickupKinds[type].mode == -1) {
            return getText(gPickupTexts[0]);
        }
        return getText(gPickupTexts[gPickupKinds[type].mode]);
    case 2:
        if (gPickupKinds[type].mode == -1) {
            return getText(gPickupTexts[0]);
        }
        return getText(gPickupTexts[gPickupKinds[type].mode]);
    case 5:
        return getText(gTextHealth);
    case 3:
        return getText(gTextGrenade);
    case 4:
        return getText(gTextRocket);
    case 6:
        return getText(gTextShield);
    case 7:
        return getText(gTextExplosiveShotGun);
    }
    return " ";
}

void addHeart(void);
void pickupTakenTask(void);

void pickupTask(void) {
    Actor *p = (Actor *)gCurTask->vals;
    SVECTOR pos;
    DVECTOR sxy;

    if ((u32)gTaskPtrs[2] < 8) {
        return;
    }
    pos.vx = p->pos.vx;
    if (p->arc < 0x140) {
        pos.vy = p->pos.vy + p->arc + 0x100;
    } else {
        pos.vy = p->pos.vy + 0x240;
    }
    pos.vz = p->pos.vz;
    p->arc = stepTowards(p->arc, 0x400, gFrameStep * 2);
    p->rot.vy += gFrameStep * 16;
    updateModelBox(p);
    addMarker();
    p->visibility = drawModel((void *)gModels[p->model], &pos, &p->rot, -1);
    drawLockMarker(&pos, p->threatZoom, 0x400, -1, 0);
    if (p->visibility < 4) {
        p->offscreenTime++;
        if ((u16)p->offscreenTime > 60) {
            removeCurrentTask();
            return;
        }
    } else {
        p->offscreenTime = 0;
    }
    projectPoint(&pos, &sxy.vx);
    if (p->arc < 800) {
        if (gFrameCount & 8) {
            drawText(sxy.vx, sxy.vy, getPickupText(p->opArg), 0x600, 0x300, gColorWhite, gColorWhite);
        }
    } else if (gFlipCount & 1) {
        drawText(sxy.vx, sxy.vy, getPickupText(p->opArg), 0x600, 0x300, gColorWhite, gColorWhite);
    } else {
        drawText(sxy.vx, sxy.vy, getPickupText(p->opArg), 0x600, 0x300, gColorRed, gColorRed);
    }
    p->threatZoom = stepTowards(p->threatZoom, 0x1000, gFrameStep * 160);
    if (p->arc == 0x400) {
        explodeModel(&pos, &p->rot, p->model, 0, 0, 0);
        removeCurrentTask();
        return;
    }
    if (takeHit() == 0) {
        return;
    }
    if (p->hitType != 0) {
        explodeModel(&pos, &p->rot, p->model, 0, 0, 0);
        removeCurrentTask();
        return;
    }
    if (p->arc <= 20) {
        return;
    }
    gTaskArgs[0] = 0;
    gTaskArgs[1] = 0;
    createPlainTask(flybySoundTask, 0);
    switch (gPickupKinds[p->opArg].kind) {
    case 0:
        gUnusedPickup = 0;
        if (gPickupKinds[p->opArg].item == 2) {
            giveWeapon(1, 0);
        }
        giveWeapon(gPickupKinds[p->opArg].item, gPickupKinds[p->opArg].mode);
        break;
    case 1:
        setFireMode(gPickupKinds[p->opArg].mode);
        break;
    case 2:
        loseWeapon(gPickupKinds[p->opArg].item, gPickupKinds[p->opArg].mode);
        break;
    case 5:
        addHeart();
        break;
    case 3:
        addGrenade();
        break;
    case 4:
        addRocket();
        break;
    case 6:
        addShieldTime(gPickupKinds[p->opArg].item);
        break;
    case 7:
        giveWeapon(4, 3);
        break;
    }
    if (gCurTask->func == gDeadTaskFunc) {
        TRAP();
    } else {
        gCurTask->func = pickupTakenTask;
    }
}

void pickupTask(void);

void pickupDelayTask(void) {
    Actor *p = (Actor *)gCurTask->vals;

    if (--p->timer < 0) {
        p->arc = 0;
        findFloorFace(p);
        if (gCurTask->func == gDeadTaskFunc) {
            TRAP();
        } else {
            gCurTask->func = pickupTask;
        }
    }
}

extern PickupKind gPickupKinds[];

void createPickup(SVECTOR *pos, s16 type) {
    Actor *o;
    struct Task *t;

    if ((u32)gTaskPtrs[2] < 8) {
        return;
    }
    if (gPickupKinds[type].kind == 5) {
        s16 max = 5;

        // Reconstructed: both cases set the same limit, as in addHeart. The original
        // has a join here; the condition is a guess.
        if (gCurWeapon == 2) {
            max = 5;
        }
        if (gHealth > max) {
            return;
        }
    }
    if (gPickupKinds[type].item == 2 && gWeaponSlots[0].weapon != 1) {
        return;
    }
    t = (struct Task *)createTask(pickupTask, 3, 0x2A0);
    if (t == NULL) {
        return;
    }
    o = (Actor *)t->vals;
    o->pos.vx = pos->vx;
    o->pos.vy = pos->vy;
    o->pos.vz = pos->vz;
    o->opArg = type;
    o->magic = 0x12345678;
    o->isModel = 0;
    o->rot.vy = 0;
    o->rot.vx = 0;
    o->rot.vz = 0;
    o->unk220 = 2;
    o->health = 1;
    o->model = gPickupKinds[o->opArg].model;
    o->marked = 0xFF;
    o->hitDelay = 0;
    o->kind = 0;
    o->gunHand = 0xFF;
    o->isPerson = 0;
    o->vehicleKind = 0;
    o->offscreenTime = 0;
    getModelBox(o);
    o->arc = 0;
}

extern s16 gCurWeapon;
extern s16 gFireMode;

void drawWeaponHud(WeaponSlot *o) {
    s16 xy[4];
    u8 col[4];
    s16 h;
    s16 w;
    s16 i;
    s16 n;
    s16 alpha;
    s16 id;
    s16 icon;

    if ((u8 *)gNextPrim - gPrimStart > 0xD57F) {
        return;
    }
    if (gOptions->debugMode != 0 && (gPadMasks.triangle & *(volatile s32 *)&gPadPressedMapped)) {
        o->nextWeapon = randRange(4) + 1;
        if (o->nextWeapon == 2) {
            o->nextWeapon = 4;
        }
        if (o->nextWeapon == 4) {
            o->nextFireMode = randRange(3) + 2;
            if (o->nextFireMode == 4) {
                o->nextFireMode = 0;
            }
        } else {
            o->nextFireMode = randRange(2);
        }
        o->slideState = 1;
        gFireMode = o->nextFireMode;
        gCurWeapon = o->nextWeapon;
    }
    h = gWeaponKinds[o->weapon].height;
    w = gWeaponKinds[o->weapon].width;
    o->hudX = gWeaponKinds[o->weapon].x;
    o->hudY = gWeaponKinds[o->weapon].y;
    if (gSaveData->usRelease == 0) {
        o->hudY += 0x18;
    }
    xy[0] = o->hudX + 4;
    xy[1] = o->hudY + o->slide;
    alpha = o->alpha;
    o->alpha = stepTowards(o->alpha, 0x80, gFrameStep * 8);
    i = 0;
    while (1) {
        id = gWeaponKinds[o->weapon].icons[i];
        if (id != -1) {
            drawSprite(xy, id, 4, alpha);
            i++;
            xy[1] += 0x20;
        } else {
            break;
        }
    }
    xy[1] = o->clipY + o->slide;
    o->clipY = stepTowards(o->clipY, o->hudY + (s16)o->ammo * h - 0x1A, gFrameStep);
    xy[0] = o->hudX;
    xy[1] = o->clipY - h * (s16)o->ammo + o->slide;
    n = (s16)o->ammo;
    xy[1] += 0x11;
    if (o->weapon == 4) {
        switch (o->fireMode) {
        case 0:
            icon = 0x16;
            break;
        case 2:
            icon = 0x10;
            break;
        case 3:
        default:
            icon = 0xE;
            break;
        }
    } else {
        icon = gWeaponKinds[o->weapon].icon;
    }
    if (o->fireMode == 1) {
        col[0] = 0xA0;
        col[1] = 0x74;
        col[2] = 0x74;
    } else {
        col[0] = 0x80;
        col[1] = 0x80;
        col[2] = 0x80;
    }
    i = (s16)o->ammo;
    while (i--) {
        if ((n & 1) && w) {
            xy[0] = o->hudX + w;
            drawSpriteTinted(xy, icon, 2, col);
        } else {
            xy[0] = o->hudX;
            drawSpriteTinted(xy, icon, 3, col);
        }
        n--;
        xy[1] += h;
    }
}

extern DVECTOR gFlatVerts[][5];
extern SVECTOR gRelPos;
extern SVECTOR D_800B6650;
extern SVECTOR D_800B6658;

void flatOp(Actor *o) {
    SVECTOR p[4];
    SVECTOR top = D_800B6650;
    SVECTOR bottom = D_800B6658;
    VECTOR t0;
    VECTOR t1;
    Player *hud = (Player *)gTaskPtrs[2]->vals;
    TargetBox *box;
    POLY_FT4 *prim;
    TexInfo *tex;
    s16 nx;
    s16 ny;
    s16 base;
    s32 i;
    s32 j;
    s32 k;
    s32 n;
    s32 x0;
    s32 y0;
    s32 x1;
    s32 y1;
    s32 dx;
    s32 dy;
    s32 len;
    s32 px;
    s32 py;

    if ((u32)gTaskPtrs[2] < 8) {
        return;
    }
    nx = (o->opArg & 3) + 1;
    ny = (o->opArg >> 2) + 1;
    if (o->sway != 0) {
        k = gFrameCount << 7;
        top.vx = gSinTable[k & 0xFFF] * o->sway >> 12;
        top.vz = gSinTable[(k + 0x400) & 0xFFF] * o->sway >> 12;
        o->sway = stepTowards(o->sway, 0, 2);
    }
    PushMatrix();
    gRelPos.vx = o->pos.vx - gCameraPos.vx;
    gRelPos.vy = o->pos.vy - gCameraPos.vy;
    gRelPos.vz = o->pos.vz - gCameraPos.vz;
    ApplyMatrix(&gViewMatrix, &gRelPos, &gTempVec);
    SetRotMatrix(&gViewMatrix);
    TransMatrix(&gTempMatrix, &gTempVec);
    SetTransMatrix(&gTempMatrix);
    RotTrans(&bottom, &t0, &gGteFlag);
    RotTrans(&top, &t1, &gGteFlag);
    if ((gGteFlag & 0xFFFFE000) || t0.vz < 8 || absInt(t0.vx) > t0.vz) {
        PopMatrix();
        removeCurrentTask();
        return;
    }
    x0 = gProjDist * t0.vx / t0.vz;
    y0 = gProjDist * t0.vy / t0.vz;
    x1 = gProjDist * t1.vx / t1.vz;
    y1 = gProjDist * t1.vy / t1.vz;
    dx = t0.vx - t1.vx;
    dy = t0.vy - t1.vy;
    gOtz = t0.vz >> 2;
    p[0].vx = x0 + gScreenWidth / 2;
    p[0].vy = y0 + gScreenHeight / 2;
    p[1].vx = x1 + gScreenWidth / 2;
    p[1].vy = y1 + gScreenHeight / 2;
    len = SquareRoot0(dx * dx + dy * dy);
    dx *= gProjDist;
    dy *= gProjDist;
    if (len == 0) {
        return;
    }
    py = dx * 64;
    px = dy * 96;
    p[0].vx -= nx * px / 2 / (len * gOtz);
    p[0].vy += nx * py / 2 / (len * gOtz);
    i = nx + 1;
    while (i--) {
        j = ny + 1;
        while (j--) {
            gFlatVerts[i][j].vx = p[0].vx - (j * py + -i * px) / (len * gOtz);
            gFlatVerts[i][j].vy = p[0].vy - (j * px + i * py) / (len * gOtz);
        }
    }
    n = 0;
    base = o->texSet + 0x1BF;
    j = ny;
    while (j--) {
        i = nx;
        while (i--) {
            prim = (POLY_FT4 *)gNextRawFT4;
            prim->x2 = gFlatVerts[i][j].vx;
            prim->y2 = gFlatVerts[i][j].vy;
            prim->x3 = gFlatVerts[i + 1][j].vx;
            prim->y3 = gFlatVerts[i + 1][j].vy;
            prim->x0 = gFlatVerts[i][j + 1].vx;
            prim->y0 = gFlatVerts[i][j + 1].vy;
            prim->x1 = gFlatVerts[i + 1][j + 1].vx;
            prim->y1 = gFlatVerts[i + 1][j + 1].vy;
            tex = &gTexInfo[o->paneTexs[n] + base + i + (ny - j - 1) * 8];
            *(u32 *)&prim->u0 = *(u32 *)&tex->u0;
            *(u32 *)&prim->u1 = *(u32 *)&tex->u1c;
            *(u16 *)&prim->u2 = *(u16 *)&tex->u2;
            *(u16 *)&prim->u3 = *(u16 *)&tex->u3;
            gNextRawFT4 = (PackedFT4 *)(prim + 1);
            AddPrim(gCurOt + (gOtz >> 3), prim);
            n++;
        }
    }
    if (hud->targetCount < 24) {
        hud->targets[hud->targetCount] = gCurTask;
        hud->targetIds[hud->targetCount] = gCurTask->id;
        hud->targetDepths[hud->targetCount] = t0.vz;
        box = &hud->targetBoxes[hud->targetCount++];
        box->x0 = gFlatVerts[0][ny].vx;
        box->y0 = gFlatVerts[0][ny].vy;
        box->x1 = gFlatVerts[nx][0].vx;
        box->y1 = gFlatVerts[nx][0].vy;
        o->screenX = (box->x0 + box->x1) >> 1;
        o->screenY = (box->y0 + box->y1) >> 1;
        o->screenZ = t0.vz;
        o->center.vx = o->pos.vx;
        o->center.vy = o->pos.vy + (o->boxH >> 1);
        o->center.vz = o->pos.vz;
    }
    if (o->hit == 2) {
        o->sway = stepTowards(o->sway, 0x60, 0x20);
        o->paneTexs[randRange(nx * ny)] = 0x20;
        o->hit = 0;
        if (o->hitStep != -1) {
            o->step = o->hitStep;
            nextWaypoint();
        }
    }
    PopMatrix();
}

INCLUDE_SDATA("asm/dh2/nonmatchings/game_54F04", D_800B6650);

INCLUDE_SDATA("asm/dh2/nonmatchings/game_54F04", D_800B6658);

s32 drawTrail(Trail *d) {
    s16 c = 0;
    s16 alive = 0;
    POLY_FT4 *prim = (POLY_FT4 *)gNextPrim;
    s16 i;
    s16 size;
    s16 t;
    s32 s;
    s32 cs;

    if ((u8 *)prim - gPrimStart > 0xD43F) {
        return 0;
    }
    SetRotMatrix(&gViewMatrix);
    SetTransMatrix(&gViewMatrix);
    i = 23;
    do {
        if (d->v[i].pad > 0) {
            d->v[i].pad -= 4;
            gOtz = RotTransPers(&d->v[i], (s32 *)&prim->x0, &gGteP, &gGteFlag);
            if (gOtz >= 0x80 && !(gGteFlag & ~0x1FFF)) {
                SetPolyFT4(prim);
                if (d->v[i].pad > 0x40 && (i & 1) && gOtz > 0x80 && d->glows != 0) {
                    prim->r0 = c;
                    prim->g0 = c / 2;
                    prim->b0 = c / 2;
                    SetShadeTex(prim, 1);
                    t = d->v[i].pad - 0x40;
                    if (t > 0x30) {
                        t += randRange(0x30);
                    }
                    size = t * gProjDist / gOtz;
                    *(u32 *)&prim->u0 = ((TexWords *)gTexInfo)[68].uv0;
                    *(u32 *)&prim->u1 = ((TexWords *)gTexInfo)[68].uv1c;
                    *(u16 *)&prim->u2 = ((TexWords *)gTexInfo)[68].uv2;
                    *(u16 *)&prim->u3 = ((TexWords *)gTexInfo)[68].uv3;
                } else {
                    size = gProjDist * 32 / gOtz;
                    c = d->v[i].pad;
                    SetShadeTex(prim, 0);
                    prim->r0 = c;
                    prim->g0 = c;
                    prim->b0 = c;
                    *(u32 *)&prim->u0 = ((TexWords *)gTexInfo)[9].uv0;
                    *(u32 *)&prim->u1 = ((TexWords *)gTexInfo)[9].uv1c;
                    *(u16 *)&prim->u2 = ((TexWords *)gTexInfo)[9].uv2;
                    *(u16 *)&prim->u3 = ((TexWords *)gTexInfo)[9].uv3;
                }
                if (size > 0x40) {
                    size = 0x40;
                }
                s = (gSinTable[d->angle[i] & 0xFFF] * size) >> 12;
                cs = (gSinTable[(d->angle[i] + 0x400) & 0xFFF] * size) >> 12;
                d->angle[i] += d->spin[i];
                prim->x1 = s + prim->x0;
                prim->y1 = cs + prim->y0;
                prim->x2 = prim->x0 - s;
                prim->y2 = prim->y0 - cs;
                prim->x3 = cs + prim->x0;
                prim->y3 = prim->y0 - s;
                prim->x0 = prim->x0 - cs;
                prim->y0 = s + prim->y0;
                SetSemiTrans(prim, 1);
                AddPrim(gCurOt + ((gOtz - 0x80) >> 3), prim++);
                alive = -1;
            }
        }
    } while (i--);
    gNextPrim = (PackedFT4 *)prim;
    return alive;
}

typedef struct {
    s16 posX;
    s16 posY;
    s16 posZ;
    u8 pad6[0xA];
    u8 hit;
    u8 pad11[3];
    s16 boxX;
    s16 boxY;
    s16 boxW;
    s16 boxH;
    u8 pad1C[0x18];
    SVECTOR rot;
    s16 model;
    u8 isModel;
    Trail trail;
    SVECTOR lastPos;
    SVECTOR vel;
    s16 spinX;
    s16 spin;
    u8 pad178[8];
    s16 accel;
    s16 unk182;
    s16 unk184;
    s16 unk186;
    s16 dropTotal;
    s16 life;
    s16 wobble;
    s16 wobbleAngle[3];
    s16 wobbleSpeed[3];
    s16 unk19A;
    s16 damage;
    struct Task *owner;
    s32 ownerId;
    s16 startLife;
    s16 counted;
} Rocket;

void rocketBlastTask(void) {
    Rocket *o;
    Player *w;
    SVECTOR unused;
    SVECTOR v;
    s16 a;
    s16 b;
    s16 c;

    o = (Rocket *)gCurTask->vals;
    if ((u32)gTaskPtrs[2] < 8) {
        return;
    }
    w = (Player *)gTaskPtrs[2]->vals;
    a = lerp12(2000, 0x1068, o->life);
    b = lerp12(2000, 0x1068, o->life);
    c = v.vx + lerp12(2000, 0x1068, o->life);
    if (o->damage == -1) {
        addBlastAt(o, a, b, c, 2);
    }
    o->life += gFrameStep * 100;
    damageFacesNear((FaceDamage *)o, a, 1);
    drawTrail((Grenade *)&o->trail);
    if (o->life > 0x1000) {
        if (o->damage == -1) {
            w->rocketsOut--;
        }
        removeCurrentTask();
    }
}

void initTrail(Trail *p, s16 v) {
    s16 i = 0x17;

    do {
        p->v[i].pad = -1;
    } while (i--);
    p->glows = v;
    p->head = 0;
}

void addTrailPoint(Trail *p, SVECTOR *v) {
    p->head = (p->head + 1) % 24;
    p->v[p->head].vx = v->vx;
    p->v[p->head].vy = v->vy;
    p->v[p->head].vz = v->vz;
    p->v[p->head].pad = 0x80;
    p->angle[p->head] = randRange(0x1000);
    p->spin[p->head] = randRange(200) - 100;
}

void rocketTask(void) {
    Rocket *o = (Rocket *)gCurTask->vals;
    Player *w;
    SVECTOR *pos;
    s16 i;
    s16 a;

    if ((u32)gTaskPtrs[2] < 8) {
        return;
    }
    w = (Player *)gTaskPtrs[2]->vals;
    a = o->wobble;
    if (o->wobble > 400) {
        a = 400;
    }
    gTempPos.vx = o->posX + (a * gSinTable[o->wobbleAngle[0] & 0xFFF] >> 12);
    gTempPos.vy = o->posY + ((a * gSinTable[o->wobbleAngle[1] & 0xFFF] + a * 2) >> 12);
    gTempPos.vz = o->posZ + (a * gSinTable[o->wobbleAngle[2] & 0xFFF] >> 12);
    gTempPos2.vx = gTempPos.vx;
    gTempPos2.vy = gTempPos.vy;
    gTempPos2.vz = gTempPos.vz;
    findFloorFace(&gTempPos2);
    if (gTempPos.vy < gTempPos2.vy) {
        gTempPos.vy = gTempPos2.vy;
    }
    i = 2;
    do {
        o->wobbleAngle[i] += o->wobbleSpeed[i];
    } while (i--);
    addTrailPoint(&o->trail, &gTempPos);
    pos = &o->lastPos;
    lookAtAngles(pos, &gTempPos, &gTempPos2);
    gTempPos2.vx = -gTempPos2.vx;
    gTempPos2.vy = -gTempPos2.vy;
    o->lastPos.vx = gTempPos.vx;
    o->lastPos.vy = gTempPos.vy;
    o->lastPos.vz = gTempPos.vz;
    drawModel(gModels[o->model], &gTempPos, &gTempPos2, -1);
    if (o->damage > 0) {
        addThreat(pos, 0x1000, 0x200, 0, -1, gCurTask);
        if (o->hit == 2) {
            addBlastAt(pos, 3000, 3000, 3200, 2);
            explodeModel(pos, &gTempPos2, 4, 8, 6, 0);
            explodeModel(pos, &gTempPos2, 4, 0, -8, 0);
            createBlastRing(pos);
            createFaceDamage(pos);
            if (o->counted != 0) {
                gActorCount--;
            }
            removeCurrentTask();
            return;
        }
    }
    drawTrail(&o->trail);
    if (o->damage == -1) {
        addBlastAt(&o->lastPos, 300, 300, 600, 2);
    }
    i = gFrameStep;
    while (i--) {
        o->wobble += o->accel;
        o->accel--;
        o->posX += o->vel.vx;
        o->posY += o->vel.vy;
        o->posZ += o->vel.vz;
        o->rot.vz += o->spin;
        o->life--;
        if (o->life == 0) {
            if (o->damage < 0) {
                explodeModel(&o->lastPos, &gTempPos, 4, 0, 0, 0);
                explodeModel(&o->lastPos, &gTempPos, 4, 0, 0, 0);
                createBigBlast(o);
                w->shakeX = randRange(0x30) - 0x18;
                w->shakeY = randRange(0x30) - 0x18;
                w->shakeZ = randRange(0x30) - 0x18;
            } else {
                w->hurt = o->damage;
            }
            o->life = 0;
            if (o->counted != 0) {
                gActorCount--;
            }
            if (gCurTask->func == gDeadTaskFunc) {
                TRAP();
            } else {
                gCurTask->func = rocketBlastTask;
            }
        }
    }
}

void playRocketSound(void) {
    gSoundReq.pan = 0x1000;
    gSoundReq.panStep = -0x66;
    gSoundReq.pitchExtra = 0;
    gSoundReq.volume = 0x3FFF;
    gSoundReq.volumeStep = -0xCC;
    gSoundReq.pitch = 0x400;
    gSoundReq.pitchStep = -10;
    gSoundReq.sound = 0x21;
    playSound(&gSoundReq, (s32)voiceSweep);
    gSoundReq.pan = 0;
    gSoundReq.panStep = 0x66;
    gSoundReq.pitchStep = -8;
    playSound(&gSoundReq, (s32)voiceSweep);
}

void rocketTask(void);

s32 fireRocket(SVECTOR *a, SVECTOR *b, s32 c, struct Task *owner) {
    SVECTOR unused;
    SVECTOR v = { -512, 0, 0 };
    Player *t;
    Rocket *p;
    TaskData *task;
    s16 type = c;
    s32 d;
    s32 i;

    if ((u32)gTaskPtrs[2] < 8) {
        return 0;
    }
    t = (Player *)gTaskPtrs[2]->vals;
    d = distance3D(a, b);
    if ((s16)c == -1 && d < 0x670) {
        showBonusText(0x15);
        return 0;
    }
    task = createTask(rocketTask, 3, 0x1AC);
    if (task == NULL) {
        return 0;
    }
    playRocketSound();
    p = (Rocket *)task->data;
    p->counted = 0;
    p->owner = owner;
    if (owner != NULL) {
        p->ownerId = owner->id;
    }
    if (type == -1) {
        if (--gGrenadesUntilSpeech == 0) {
            playSpeech(6);
            gGrenadesUntilSpeech = randRange(3) + 3;
        }
    }
    p->posX = a->vx;
    p->posY = a->vy;
    p->posZ = a->vz;
    p->model = 4;
    p->hit = 0;
    p->boxX = -200;
    p->boxW = 400;
    p->boxY = -200;
    p->boxH = 400;
    p->rot.vx = gCameraRot.vx;
    p->rot.vy = gCameraRot.vy;
    p->rot.vz = 0;
    p->damage = type;
    p->isModel = 0;
    if (type == -1) {
        d /= 96;
        t->rocketsOut++;
        p->unk182 = randRange(0x1770) - 0x800;
        p->unk184 = randRange(0x2000) - 0x1000;
        p->unk186 = randRange(0x2000) - 0x1000;
    } else {
        if (type == -2) {
            d = distance3D(a, b) / 96;
        } else {
            d = distance3D(a, b) / 32;
        }
        p->counted = -1;
        gActorCount++;
        p->unk182 = randRange(0xBB8) - 0x418;
        p->unk184 = randRange(0x1060) - 0x830;
        p->unk186 = randRange(0x1448) - 0x830;
    }
    if (d == 0) {
        d = 4;
    }
    p->vel.vx = (b->vx - a->vx) / d;
    p->vel.vy = (b->vy - a->vy) / d;
    p->vel.vz = (b->vz - a->vz) / d;
    p->lastPos.vx = p->posX;
    p->lastPos.vy = p->posY;
    p->lastPos.vz = p->posZ;
    p->wobble = 0;
    p->accel = d >> 1;
    p->dropTotal = (p->accel + 1) * (p->accel / 2);
    p->spinX = randRange(0x80) - 0x40;
    p->spin = randRange(0x80) - 0x40;
    p->startLife = p->life = d - 2;
    p->trail.head = 0;
    p->unk19A = 4;
    i = 2;
    do {
        p->wobbleAngle[i] = randRange(0x1000);
        if (type == -1) {
            p->wobbleSpeed[i] = randRange(0x140) - 0xA0;
        } else {
            p->wobbleSpeed[i] = randRange(0x40) - 0x20;
        }
    } while (i--);
    initTrail(&p->trail, -1);
    return -1;
}

/* never read */
s16 gUnusedTexs[4] = {106, 107, 114, 115};

void bigBlastTask(void) {
    BlastCloud *d = (BlastCloud *)gCurTask->vals;
    POLY_FT4 *prim = gNextPrim;
    POLY_FT4 *p;
    s16 sxy[2];
    s16 gxy[2];
    s32 otz;
    s16 z;
    s16 shade;
    s16 size;
    s16 a;
    s16 r;
    s16 b;
    s32 dx;
    s32 dy;
    s16 s;
    s16 c;
    s16 i;

    if ((u8 *)prim - gPrimStart > 0xD2FF) {
        removeCurrentTask();
        return;
    }
    SetRotMatrix(&gViewMatrix);
    SetTransMatrix(&gViewMatrix);
    RotTransPers((SVECTOR *)&d->ground, (s32 *)gxy, &gGteP, &gGteFlag);
    otz = RotTransPers((SVECTOR *)d, (s32 *)sxy, &gGteP, &gGteFlag);
    gOtz = otz;
    d->time += 12;
    if (d->time > 0x280) {
        removeCurrentTask();
        return;
    }
    z = gOtz;
    if (z < 400) {
        z = 400;
    }
    if (otz < 0x100) {
        return;
    }
    if (otz > 6000) {
        return;
    }
    if (gGteFlag & 0xFFFFE000) {
        return;
    }
    gOtz = otz - 0x100;
    shade = 0x80;
    if (d->time > 0x180) {
        shade = (u32)(0x280 - d->time) >> 1;
    }
    shade >>= 2;
    p = prim;
    i = lerpByFrameStep(0x20, 8);
    while (i--) {
        size = (d->velY[i] * gProjDist) / z;
        a = d->rotA[i];
        r = d->size[i];
        dx = (gSinTable[a & 0xFFF] * r * 4) >> 16;
        dy = (gSinTable[(a + 0x400) & 0xFFF] * r * 4) >> 16;
        p->x0 = (dx * gProjDist) / z + sxy[0];
        p->y0 = (dy * gProjDist) / z + sxy[1];
        b = d->rotB[i];
        s = (gSinTable[b & 0xFFF] * size) >> 12;
        c = (gSinTable[(b + 0x400) & 0xFFF] * size) >> 12;
        s = clampAbs(s, 0x100);
        c = clampAbs(c, 0x100);
        d->rotB[i] += d->spin[i];
        p->x1 = s + p->x0;
        p->y1 = c + p->y0;
        p->x2 = p->x0 - s;
        p->y2 = p->y0 - c;
        p->x3 = c + p->x0;
        p->y3 = p->y0 - s;
        p->x0 = p->x0 - c;
        p->y0 = s + p->y0;
        if (p->y0 > gxy[1]) {
            p->y0 = gxy[1] + ((p->y0 - gxy[1]) >> 3);
        }
        if (p->y1 > gxy[1]) {
            p->y1 = gxy[1] + ((p->y1 - gxy[1]) >> 3);
        }
        if (p->y2 > gxy[1]) {
            p->y2 = gxy[1] + ((p->y2 - gxy[1]) >> 3);
        }
        if (p->y3 > gxy[1]) {
            p->y3 = gxy[1] + ((p->y3 - gxy[1]) >> 3);
        }
        *(u32 *)&p->u0 = *(u32 *)&gTexInfo[7];
        *(u32 *)&p->u1 = ((u32 *)&gTexInfo[7])[9];
        *(u16 *)&p->u2 = ((u16 *)&gTexInfo[7])[4];
        *(u16 *)&p->u3 = ((u16 *)&gTexInfo[7])[6];
        SetPolyFT4(prim);
        SetShadeTex(prim, 0);
        p->r0 = shade;
        p->g0 = shade;
        p->b0 = shade;
        SetSemiTrans(prim, 1);
        AddPrim(gCurOt + (gOtz >> 3), p++);
        prim++;
        d->size[i] += d->life[i];
        if (d->life[i] != 0 && d->time > 0x180) {
            d->life[i]--;
        }
    }
    gNextPrim = prim;
}

void createBigBlast(Point3 *pos) {
    TaskData *t;
    BlastCloud *d;
    s16 i;

    t = createTask(bigBlastTask, 3, 0x218);
    if (t == NULL) {
        return;
    }
    d = (BlastCloud *)t->data;
    d->time = 0;
    d->x = pos->x;
    d->y = pos->y;
    d->z = pos->z;
    i = 31;
    gScreenShake = 0x3FFF;
    do {
        d->size[i] = randRange(0x20) + 0x40;
        d->rotA[i] = randRange(0x1000);
        d->rotB[i] = randRange(0x1000);
        d->spin[i] = randRange(0x40) - 0x20;
        d->life[i] = randRange(6) + 5;
        d->velX[i] = randRange(0x40) - 0x20;
        d->velY[i] = randRange(0x80) + 0x10;
    } while (i--);
    d->ground.x = pos->x;
    d->ground.y = pos->y;
    d->ground.z = pos->z;
    findFloorFace(&d->ground);
    if (d->ground.y > pos->y - 0x100) {
        d->ground.y -= 0x200;
    }
    playSweepSound(0x40);
    playSoundStereo(0x3F);
}

u8 gShardVerts[4][4] = {
    {0, 1, 4, 3},
    {1, 2, 5, 4},
    {3, 4, 7, 6},
    {4, 5, 8, 7},
};

extern char gTextAk47[];
extern char gTextBeretta[];
extern char gTextM16[];
extern char gTextM60[];
extern char gTextMp5[];
extern char gTextPistol[];
extern char gTextShotgun[];
extern char gTextStreyr[];

char *gWeaponTexts[] = {
    NULL, gTextPistol, gTextBeretta, gTextMp5, gTextShotgun, gTextM16, gTextStreyr, gTextAk47,
    gTextM60,
};

extern char gTextReload[];
extern char gTextTracer[];
extern char gTextPellet[];
extern char gTextReloadExplosive[];

char *gPickupTexts[] = {
    gTextReload, gTextTracer, gTextPellet, gTextReloadExplosive, gTextReload,
};

s16 gUnusedPickupModels[] = {0, 50, 50, 51, 52, 53, 54, 55};

WeaponKind gWeaponKinds[] = {
    {{-1}, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {{11, 12, 13, -1}, 15, 2, 8, -1, 8, 5, 482, 146, 0, 0, 1, 30, 6},
    {{11, 12, 13, -1}, 15, 2, 8, 0, 8, 5, 448, 146, 1, 0, 1, 30, 3},
    {{18, 19, 19, 19, 20, -1}, 30, 2, 8, 0, 8, 5, 482, 68, 2, 4, 1, 42, 0},
    {{-1}, 8, 2, 14, 0, 0, 16, 492, 96, 0, 0, 1, 39, 30},
    {{24, 26, 26, 25, -1}, 25, 2, 27, 0, 8, 4, 482, 120, 2, 5, 2, 36, 0},
    {{24, 26, 26, 26, 25, -1}, 33, 2, 27, 0, 8, 4, 482, 88, 2, 5, 3, 45, 0},
    {{28, 30, 30, 30, 29, -1}, 33, 2, 31, 0, 8, 4, 482, 88, 2, 6, 4, 45, 0},
};

s32 gUnusedWeaponIds[] = {11, 12, 13, 0};

DVECTOR gUnusedGridVerts[] = {
    {-800, -500}, {0, -500}, {800, -500},
    {-800, 0}, {0, 0}, {800, 0},
    {-800, 500}, {0, 500}, {800, 500},
};

s16 gUnusedGridQuads[][4] = {
    {0, 1, 3, 4},
    {1, 2, 4, 5},
    {3, 4, 6, 7},
    {4, 5, 7, 8},
};
