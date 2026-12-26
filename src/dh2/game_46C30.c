#include "common.h"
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

extern char gTextDieHardTrilogy[];
extern char gTextPressStartToPlay[];
extern u16 gHeartFrames[];
extern u8 D_800B63EC[];
extern u8 gFallAnims[];
extern s16 gLastDeathSound;
extern s16 gActorCount;
extern s16 gFallAnim;
extern s32 gZoomTarget;
extern void *gTempActor;
extern s16 gCameraPathId;

void drawBox(s16 *box, s32 a, s32 b, s32 c);
s32 findFaceHit(SVECTOR *a, VECTOR *b);
extern s32 takeHit(void);
void spawnActors(void);
void chipsTask(void);
void createChips(SVECTOR *pos, SVECTOR *dir, u16 type);
void enemyMissileTask(void);
void createEnemyMissile(SVECTOR *pos, u8 type, s16 flag, struct Task *t);
s32 drawFlatMesh(FlatPrim *p, SVECTOR *pos, SVECTOR *ang);
extern TaskData *createTask(void (*fn)(), s16 flags, s16 size);

s16 gZoomSpeed = 0;

INCLUDE_SDATA("asm/dh2/nonmatchings/game_46C30", D_800B6576);

void drawSprite(pos, id, z, shade)
SVECTOR *pos;
s16 id;
s16 z;
s16 shade;
{
    SPRT *p = gNextPrim;
    DR_MODE *m;
    s16 c = shade;

    if ((u8 *)p - gPrimStart > 0xD807) {
        return;
    }
    p->x0 = pos->vx - 16;
    p->y0 = pos->vy - 16;
    p->h = p->w = 32;
    p->u0 = gTexInfo[id].u0;
    p->v0 = gTexInfo[id].v0;
    SetSprt(p);
    if (shade < 0) {
        p->clut = gTexInfo[id].clut1;
        SetSemiTrans(p, 1);
        SetShadeTex(p, 0);
        p->r0 = -c;
        p->g0 = -c;
        p->b0 = -c;
    } else if (shade == 0xFF) {
        p->clut = gTexInfo[id].clut1;
        SetShadeTex(p, 1);
    } else {
        p->clut = gTexInfo[id].clut;
        SetShadeTex(p, 0);
        p->r0 = c;
        p->g0 = c;
        p->b0 = c;
    }
    AddPrim(gCurOt + z, p++);
    m = (DR_MODE *)p;
    if (c < 0) {
        SetDrawMode(m, 1, 1, gTexInfo[id].tpage2, 0);
    } else {
        SetDrawMode(m, 1, 1, gTexInfo[id].tpage0, 0);
    }
    AddPrim(gCurOt + z, m++);
    gNextPrim = m;
}

void drawSpriteTinted(s16 *xy, s16 idx, s16 z, u8 *col) {
    SPRT *p = gNextPrim;
    SPRT *start = p;

    if ((u8 *)p - gPrimStart > 0xD807) {
        return;
    }
    p->x0 = xy[0] - 16;
    p->y0 = xy[1] - 16;
    p->w = 32;
    p->h = 32;
    p->u0 = gTexInfo[idx].u0;
    p->v0 = gTexInfo[idx].v0;
    SetSprt(p);
    p->clut = gTexInfo[idx].clut;
    SetShadeTex(p, 0);
    p->r0 = col[0];
    p->g0 = col[1];
    p->b0 = col[2];
    p++;
    AddPrim(gCurOt + z, start);
    SetDrawMode(p, 1, 1, gTexInfo[idx].tpage0, NULL);
    AddPrim(gCurOt + z, p);
    gNextPrim = (u8 *)p + 0xC;
}

void drawBox(box, r, g, b)
    s16 *box;
    u8 r;
    u8 g;
    u8 b;
{
    LINE_F2 *p = gNextPrim;
    LINE_F2 *first = p;

    if ((u8 *)p - gPrimStart < 0xD7C0) {
        p->x0 = box[0];
        p->y0 = box[1];
        p->x1 = box[2];
        p->y1 = box[1];
        SetLineF2(p);
        p->r0 = r;
        p->g0 = g;
        p->b0 = b;
        p++;
        AddPrim(gCurOt + 5, first);
        p->x0 = box[2];
        p->y0 = box[1];
        p->x1 = box[2];
        p->y1 = box[3];
        SetLineF2(p);
        p->r0 = r;
        p->g0 = g;
        p->b0 = b;
        AddPrim(gCurOt + 5, p);
        p++;
        p->x0 = box[2];
        p->y0 = box[3];
        p->x1 = box[0];
        p->y1 = box[3];
        SetLineF2(p);
        p->r0 = r;
        p->g0 = g;
        p->b0 = b;
        AddPrim(gCurOt + 5, p);
        p++;
        p->x0 = box[0];
        p->y0 = box[3];
        p->x1 = box[0];
        p->y1 = box[1];
        SetLineF2(p);
        p->r0 = r;
        p->g0 = g;
        p->b0 = b;
        AddPrim(gCurOt + 5, p++);
        gNextPrim = p;
    }
}

extern s16 gZoomSpeed;
extern s16 gAutoZoom;

void updateAutoZoom(void) {
    Point3 b;
    Point3 a;
    Player *p;
    Actor *obj;
    struct Task *t;
    s16 id;
    s16 best;
    s16 found;
    s16 i;
    s16 d;
    s16 flag;
    s16 step;

    id = 0;
    best = 0x7FFF;
    found = 0;
    if ((u32)gTaskPtrs[2] >= 8) {
        p = (Player *)gTaskPtrs[2]->vals;
        if (gPadTypes == 4) {
            a.x = p->viewX;
            a.z = p->viewY;
        } else {
            a.x = p->cursorFx >> 8;
            a.z = p->cursorFy >> 8;
        }
        if (gAutoZoom != 0) {
            p->projDist = stepTowards(p->projDist, 0x100, gZoomSpeed * gFrameStep);
            return;
        }
        i = p->markCount;
        while (i--) {
            t = p->marks[i];
            if (t->id == p->markIds[i]) {
                gTempActor = t->vals;
                gZoomTarget = (s32)p->targets[i];
                obj = (Actor *)p->marks[i]->vals;
                if (obj->marked == 2 && found == 0) {
                    found = -1;
                    best = 0x7FFF;
                }
                if (found == 0 || obj->marked == 2) {
                    b.x = obj->screenX;
                    b.z = obj->screenY;
                    d = distanceXZ(&a, &b);
                    if (d < best) {
                        best = d;
                        id = obj->screenZ;
                    }
                }
            }
        }
        b.x = p->cursorFx >> 8;
        b.z = p->cursorFy >> 8;
        if (best < 0x40) {
            flag = -1;
            step = (0x40 - best) / 8;
        } else if (best < 0x80) {
            flag = 0;
            step = (best - 0x40) / 4;
        } else {
            flag = 0;
            step = 0x10;
        }
        gZoomSpeed = stepTowards(gZoomSpeed, step, 4);
        if (flag) {
            if (id > 5000) {
                id = 5000;
            }
            id = (id << 10) / 5000;
            if (id < 0x100) {
                id = 0x100;
            }
            p->projDist = stepTowards(p->projDist, id, gZoomSpeed * gFrameStep);
        } else {
            p->projDist = stepTowards(p->projDist, 0x100, gZoomSpeed * gFrameStep);
        }
    }
}

extern void *gLockMeshes[];
extern u8 D_800B6588[];
extern u8 D_800B658C[];

void drawLockMarker(SVECTOR *pos, s16 a, s16 b, s16 c, s32 d) {
    SVECTOR v;
    DVECTOR sxy;
    Player *cam;
    s16 n = 2;
    s32 i;
    s32 z;
    s32 s;
    s16 k = d;

    if ((u32)gTaskPtrs[2] < 8) {
        return;
    }
    cam = (Player *)gTaskPtrs[2]->vals;
    if (k < 0) {
        k = 0;
    }
    SetRotMatrix(&gViewMatrix);
    SetTransMatrix(&gViewMatrix);
    i = a;
    if (i >= 0x1000) {
        i = 0x1000;
        n = 1;
    }
    while (n--) {
        if (i > 0x1000) {
            return;
        }
        if (i > 0) {
            v.vx = lerp12(gCameraPos.vx, pos->vx, i);
            v.vy = lerp12(gCameraPos.vy, pos->vy, i);
            v.vz = lerp12(gCameraPos.vz, pos->vz, i);
            RotTrans(&v, &gTempVec2, &gGteFlag);
            if ((u32)(gTempVec2.vz - 0x100) > 0x3F00) {
                return;
            }
            z = RotTransPers(&v, (s32 *)&sxy, &gGteP, &gGteFlag);
            gOtz = z - 0x48;
            if (gGteFlag & ~0x1FFF) {
                return;
            }
            if (gOtz > 0x20) {
                if (c != 0) {
                    gOtz = z - 0x88;
                    if (gOtz < 0x20) {
                        gOtz = 0x20;
                    }
                }
                gTempPos.vx = 0;
                gTempPos.vy = 0;
                if (n & 1) {
                    gTempPos.vz = (u16)gFrameCount * 16;
                } else {
                    gTempPos.vz = -(u16)gFrameCount * 16;
                }
                s = gProjDist * b / gOtz;
                if (s < 0x200) {
                    s = 0x200;
                }
                if (s > 0x800) {
                    s = 0x800;
                }
                SquareRoot0(((cam->cursorFx >> 8) - sxy.vx) * ((cam->cursorFx >> 8) - sxy.vx) + ((cam->cursorFy >> 8) - sxy.vy) * ((cam->cursorFy >> 8) - sxy.vy));
                if (c != 0) {
                    gTempPos.vz = gFrameCount * 16;
                    drawFlatMeshGradient(gLockMeshes[0], sxy.vx, sxy.vy, &gTempPos, s, D_800B6588, D_800B658C, gOtz);
                    s = s * 3600 >> 12;
                    gTempPos.vz = -gFrameCount * 16;
                    drawFlatMeshGradient(gLockMeshes[0], sxy.vx, sxy.vy, &gTempPos, s, D_800B658C, D_800B6588, gOtz);
                } else {
                    gTempPos.vz = lerp12(0x400, 0, k);
                    drawFlatMeshGradient(gLockMeshes[0], sxy.vx, sxy.vy, &gTempPos, s, D_800B6394, gColorRed, gOtz);
                    gTempPos.vz = lerp12(0x400, 0x800, k);
                    drawFlatMeshGradient(gLockMeshes[1], sxy.vx, sxy.vy, &gTempPos, s, gColorRed, D_800B6394, gOtz);
                }
            }
        }
        i += 0x200;
    }
}

INCLUDE_SDATA("asm/dh2/nonmatchings/game_46C30", D_800B6588);

INCLUDE_SDATA("asm/dh2/nonmatchings/game_46C30", D_800B658C);

void applyBlast(s16 *box, s16 mode) {
    Player *d;
    Actor *o;
    struct Task *t;
    s16 i;

    if ((u32)gTaskPtrs[2] < 8) {
        return;
    }
    d = (Player *)gTaskPtrs[2]->vals;
    i = (u16)d->targetCount;
    while (i--) {
        t = d->targets[i];
        if (t->id != d->targetIds[i]) {
            continue;
        }
        gZoomTarget = (s32)t;
        gTempActor = d->targets[i]->vals;
        if ((u32)gTempActor > 0x80200000 || (s32)gTempActor >= 0) {
            continue;
        }
        o = (Actor *)d->targets[i]->vals;
        if (o->screenZ < box[4] || box[5] < o->screenZ || o->screenX < box[0] || box[2] < o->screenX || o->screenY < box[1] || box[3] < o->screenY) {
            continue;
        }
        if (gDebugView != 0) {
            drawBox(box, 0, 0xFF, 0);
        }
        o->damage = 1;
        o->hit = 2;
        if (mode == 3) {
            o->hitType = 1;
        } else if (mode == 2) {
            o->hitType = 0xFF;
        } else {
            o->hitType = 0;
        }
    }
}

typedef struct {
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
} TargetBox;

typedef struct TargetQuad {
    u8 pad0[0x10];
    u8 hit;
} TargetQuad;

/* Player as some functions read it: field types differ from Player. */
typedef struct {
    u8 pad0[0x10];
    VECTOR aimDir;
    s16 cursorFy;
    u8 pad22[0x14];
    u16 targetCount;
    u8 pad38[0x54];
    TargetBox targetBoxes[24];
    s16 targetDepths[24];
    struct Task *targets[24];
    s32 targetIds[24];
    struct TargetQuad *target;
    s32 targetFace;
    s32 wallFace;
    struct TargetQuad *target2;
    u8 pad24C[0x13E];
    s16 onTarget;
    u8 pad38C[0x18];
    struct Task *targetTask;
    struct Task *target2Task;
} PlayerFindTarget;

void findTarget(s16 *pt) {
    SVECTOR unused;
    PlayerFindTarget *p;
    TargetQuad *q;
    s16 i;
    s16 d;
    s16 best = 0x4000;
    s16 second = 0x7D00;

    if ((u32)gTaskPtrs[2] < 8) {
        return;
    }
    p = (PlayerFindTarget *)gTaskPtrs[2]->vals;
    i = p->targetCount;
    p->target = NULL;
    p->targetTask = NULL;
    p->target2 = NULL;
    p->target2Task = NULL;
    p->onTarget = 0;
    while (i--) {
        if (p->targets[i]->id == p->targetIds[i]) {
            gZoomTarget = (s32)p->targets[i];
            gTempActor = p->targets[i]->vals;
            if ((u32)gTempActor > 0x80200000 || (s32)gTempActor >= 0) {
                return;
            }
            q = (TargetQuad *)p->targets[i]->vals;
            q->hit = 0;
            if (pt[0] >= p->targetBoxes[i].x0 && pt[0] <= p->targetBoxes[i].x1 && pt[1] >= p->targetBoxes[i].y0 && pt[1] <= p->targetBoxes[i].y1) {
                p->onTarget = -1;
                q->hit = 1;
                d = p->targetDepths[i];
                if (d < best) {
                    p->target2 = p->target;
                    second = best;
                    best = p->targetDepths[i];
                    p->target = q;
                    p->targetTask = p->targets[i];
                } else if (d < second) {
                    p->target2 = q;
                    second = d;
                    p->target2Task = p->targets[i];
                }
            }
        }
    }
    p->targetFace = findFaceHit(&gCameraPos, &p->aimDir);
    if (p->targetFace != 0) {
        p->wallFace = p->targetFace;
        getFaceCenter((CollisionFace *)p->targetFace, &gTempPos3);
        if ((s16)(distance3D(&gCameraPos, &gTempPos3) + 0x100) < best) {
            p->target = NULL;
            p->targetTask = NULL;
        }
    }
    if (gDebugView != 0) {
        i = p->targetCount;
        while (i--) {
            q = (TargetQuad *)p->targets[i]->vals;
            if (p->targets[i]->id == p->targetIds[i]) {
                if (q == p->target) {
                    drawBox(&p->targetBoxes[i].x0, 0xFF, 0, 0);
                } else if (q->hit == 0) {
                    drawBox(&p->targetBoxes[i].x0, 0, 0, 0);
                } else if (q->hit == 1) {
                    drawBox(&p->targetBoxes[i].x0, 0, 0, 200);
                }
            }
        }
    }
}

void createPaneShards();

void shatterPane(s32 *obj) {
    s16 i;
    s16 j;

    playGlassSound(obj[0]);
    for (i = 0; i < 0x1000; i += 0x800) {
        for (j = 0; j < 0x1000; j += 0x400) {
            createPaneShards(obj, i, i + 0x800, j, j + 0x400);
        }
    }
}

void createSparks(SVECTOR *a, SVECTOR *b, s16 c);

void sparkFace(SVECTOR **v, void *obj) {
    getFaceNormal(v[0], v[1], v[2], &gTempPos2);
    createSparks(obj, &gTempPos2, -1);
}

void smokeFace(void *arg0) {
    getFaceCenter(arg0, &gTempPos);
    createSmokeWisps(&gTempPos);
}

void createPuffs();
void addBulletHole();

void hitFaceEffects(CollisionFace *a, void *obj) {
    getFaceNormal(a->v[0], a->v[1], a->v[2], &gTempPos2);
    if ((s16)randRange(2)) {
        createSparks((SVECTOR *)obj, &gTempPos2, 0);
        playHitSound((s16)randRange(2) + 0x3A, obj);
    }
    if ((s16)randRange(2)) {
        playSoundAtPos(0x39, obj);
        createChips(obj, &gTempPos2, a->tex);
    }
    if ((s16)randRange(2)) {
        createPuffs(obj);
    }
    addBulletHole(obj, a);
}

breakFace(p, obj)
WeaponTarget *p;
void *obj;
{
    switch ((s16)(p->type & 0x7F)) {
    case 12:
        break;
    case 24:
    case 25:
        smokeFace(p);
        break;
    case 26:
        sparkFace(p, obj);
        break;
    case 27:
    case 43:
        shatterPane(p);
        break;
    case 31:
        sparkFace(p, obj);
        p->type = (p->type & 0xFF80) + (randRange(2) + 0x20);
        break;
    case 34:
        sparkFace(p, obj);
        p->type = (p->type & 0xFF80) + 0x23;
        break;
    case 36:
        smokeFace(p);
        p->type = (p->type & 0xFF80) + 0x25;
        break;
    case 38:
        createPlume(p);
        break;
    }
}

typedef struct {
    u8 pad0[0x10];
    u16 tile;
    u16 code;
} DamageCell;

typedef struct {
    u8 pad0[2];
    u16 cur;
    u8 pad4[2];
    u16 base;
} DamageAnim;

extern u16 D_800BD63C;
extern u16 D_800BD640;
extern DamageCell *D_800BD648;
extern DamageAnim *D_800BD650;

void resetMapDamage(void) {
    DamageCell *c;
    DamageAnim *a;
    s16 n;
    u32 t;
    u32 k;

    n = D_800BD63C;
    c = D_800BD648;
    while (n--) {
        t = c->tile / 60U;
        k = t >> 6;
        if (k >= 4 && k < 8) {
            c->tile = (t & ~0x20) * 60;
        } else if (k >= 8 && k < 10) {
            c->tile = (t & ~0x30) * 60;
        }
        if ((c->code & 0x7F) == 0x20) {
            c->code = (c->code & 0xFF80) + 0x1F;
        }
        if ((c->code & 0x7F) == 0x21) {
            c->code = (c->code & 0xFF80) + 0x1F;
        }
        if ((c->code & 0x7F) == 0x23) {
            c->code = (c->code & 0xFF80) + 0x22;
        }
        if ((c->code & 0x7F) == 0x25) {
            c->code = (c->code & 0xFF80) + 0x24;
        }
        c++;
    }
    n = D_800BD640;
    a = D_800BD650;
    while (n--) {
        a->cur = a->base;
        a++;
    }
}

extern s16 gTexDamaged;
void shatterFace();

s16 getDamagedTex(u16 a, CollisionFace *obj) {
    s32 low = a & 0x3F;
    s16 r;
    s32 t;

    switch (a >> 6) {
    case 4:
        if (low < 0x20) {
            gTexDamaged = -1;
            return a | 0x20;
        }
        break;
    case 5:
        if (low < 0x20) {
            gTexDamaged = -1;
            return a | 0x20;
        }
        break;
    case 6:
        if (low < 0x20) {
            gTexDamaged = -1;
            return a | 0x20;
        }
        break;
    case 7:
        if (low < 0x20) {
            gTexDamaged = -1;
            shatterFace((void *)obj);
            return a | 0x20;
        }
        break;
    case 8:
        if (low < 0x10) {
            gTexDamaged = -1;
            r = randRange(3);
            return a + r * 16 + 0x10;
        }
        break;
    case 9:
        if (low < 0x30) {
            a += 0x10;
            if ((a & 0x30) == 0x30) {
                gTexDamaged = -1;
                goto done;
            }
        }
        break;
    }
    gTexDamaged = 0;
done:
    return a;
}

#ifndef NON_MATCHING
#endif

INCLUDE_RODATA("asm/dh2/nonmatchings/game_46C30", D_800884A0);

INCLUDE_RODATA("asm/dh2/nonmatchings/game_46C30", D_800884AC);

INCLUDE_RODATA("asm/dh2/nonmatchings/game_46C30", D_800884B8);

INCLUDE_RODATA("asm/dh2/nonmatchings/game_46C30", D_800884C8);

extern s16 gTexDamaged;

s16 getDamagedTex(u16 a, CollisionFace *obj);

void shootFace(CollisionFace *o) {
    SVECTOR v;
    Player *s;
    s32 k;
    s32 t;

    if (gTaskPtrs[2] == NULL) {
        return;
    }
    s = (Player *)gTaskPtrs[2]->vals;
    getFaceCenter(o, &gTempPos3);
    k = distance3D(&gCameraPos, &gTempPos3);
    v.vx = s->aimDir.vx;
    v.vy = s->aimDir.vy;
    v.vz = s->aimDir.vz;
    normalizeVec(&v);
    v.vx = gCameraPos.vx + ((v.vx * k) >> 12);
    v.vy = gCameraPos.vy + ((v.vy * k) >> 12);
    v.vz = gCameraPos.vz + ((v.vz * k) >> 12);
    t = getDamagedTex(o->tex / 60U, o) * 60;
    if (gTexDamaged != 0) {
        breakFace(o, &v);
    }
    hitFaceEffects(o, &v);
    o->tex = t;
}

void fireProjectile(WeaponSlot *o) {
    SVECTOR a;
    SVECTOR b;
    SVECTOR rot;
    SVECTOR off = { -200, -100, 200 };
    SVECTOR vel;
    SVECTOR v = { 0, 0, 80 };
    Player *t;
    s32 d;

    if ((u32)gTaskPtrs[2] < 8) {
        return;
    }
    t = (Player *)gTaskPtrs[2]->vals;
    gTempPos.vx = 0;
    gTempPos.vz = 0;
    gTempPos.vy = -gCameraRotY;
    switch (o->weapon) {
    case 4:
        break;
    case 2:
        off.vx = 200;
        break;
    }
    if (o->weapon != 4) {
        o->damage[1] = 1;
    }
    off.vx = -160;
    transformPoint(&gTempPos, &off, &gCameraPos, &a);
    if ((SVECTOR *)t->target != NULL) {
        d = distance3D(&a, (SVECTOR *)t->target);
    } else if (t->targetFace != 0) {
        getFaceCenter((CollisionFace *)t->targetFace, &gTempPos);
        d = distance3D(&a, &gTempPos);
    } else {
        d = 0x2000;
    }
    gTempPos.vx = t->aimDir.vx;
    gTempPos.vy = t->aimDir.vy;
    gTempPos.vz = t->aimDir.vz;
    normalizeVec(&gTempPos);
    b.vx = gCameraPos.vx + ((gTempPos.vx * d) >> 12);
    b.vy = gCameraPos.vy + ((gTempPos.vy * d) >> 12);
    b.vz = gCameraPos.vz + ((gTempPos.vz * d) >> 12);
    lookAtAngles((Point3 *)&b, (Point3 *)&a, (Point3 *)&rot);
    if (o->weapon == 4) {
        if (o->damage[1] == 3) {
            createExplosiveShot(&a, &rot, t->targetTask, t->targetFace, d);
        } else {
            createShotgunBlast((Point3 *)&b);
        }
        return;
    }
    switch (o->damage[1]) {
    case 1:
        transformPointZYX(&rot, &v, (SVECTOR *)&gZeroVec, &vel);
        createBullet(&a, &vel, t->targetTask, t->targetFace, d, -1, 0);
        break;
    case 3:
        createExplosiveShot(&a, &rot, t->targetTask, t->targetFace, d);
        break;
    }
}

/* WeaponSlot as some functions read it: field types differ from WeaponSlot. */
typedef struct {
    u8 pad0[0x24];
    s16 weapon;
    u8 pad26[2];
    u8 damage;
    u8 pad29;
    s16 fireMode;
} WeaponSlotShot;

s32 isModelHit(Actor *o);
void addBloodSplat();

void shootTarget(WeaponSlotShot *o) {
    SVECTOR unused[5];
    SVECTOR v = { -200, -100, 0 };
    VECTOR unused2;
    Player *t;
    s32 len;

    if ((u32)gTaskPtrs[2] < 8) {
        return;
    }
    t = (Player *)gTaskPtrs[2]->vals;
    if (o->fireMode != 0 || o->weapon == 4) {
        fireProjectile(o);
        return;
    }
    if (t->target != NULL) {
        if (t->target->isModel != 0) {
            if ((s16)isModelHit((Actor *)t->target)) {
                playHitSound((s16)randRange(2) + 0x3A, t->target);
                t->target->hit = 2;
                t->target->damage = o->damage;
                t->target->hitType = 0;
            } else if (t->target2 != NULL) {
                t->target2->hit = 2;
                t->target2->damage = o->damage;
                t->target2->hitType = 0;
            }
        } else {
            t->target->hit = 2;
            t->target->damage = o->damage;
            t->target->hitType = 0;
        }
        if ((CollisionFace *)t->targetFace != NULL && t->target->isPerson != 0) {
            getFaceCenter((CollisionFace *)(CollisionFace *)t->targetFace, &gTempPos3);
            len = distance3D(&gCameraPos, &gTempPos3);
            gTempPos.vx = t->aimDir.vx;
            gTempPos.vy = t->aimDir.vy;
            gTempPos.vz = t->aimDir.vz;
            normalizeVec(&gTempPos);
            gTempPos.vx = gCameraPos.vx + ((gTempPos.vx * len) >> 12);
            gTempPos.vy = gCameraPos.vy + ((gTempPos.vy * len) >> 12);
            gTempPos.vz = gCameraPos.vz + ((gTempPos.vz * len) >> 12);
            getFaceNormal(((CollisionFace *)t->targetFace)->v[0], ((CollisionFace *)t->targetFace)->v[1], ((CollisionFace *)t->targetFace)->v[2], &gTempPos2);
            addBloodSplat(&gTempPos, (CollisionFace *)t->targetFace);
        }
    } else if ((CollisionFace *)t->targetFace != NULL) {
        shootFace((CollisionFace *)t->targetFace);
    }
}

void addBlast();

void addBlastAt(p, w, h, depth, id)
void *p;
s16 w;
s16 h;
s16 depth;
s16 id; {
    VECTOR v;
    s16 box[6];
    s16 k;
    s16 hw;
    s16 hh;
    s16 hd;
    s32 x, y, dx, dy;

    SetRotMatrix(&gViewMatrix);
    SetTransMatrix(&gViewMatrix);
    RotTrans((SVECTOR *)p, &v, &gGteP);
    if (v.vz <= 0x20) {
        return;
    }
    k = (gProjDist << 16) / v.vz;
    hw = -w / 2;
    hh = -h / 2;
    x = ((hw + v.vx) * k) >> 16;
    y = ((hh + v.vy) * k) >> 16;
    dx = (w * k) >> 16;
    dy = (h * k) >> 16;
    box[4] = v.vz - depth / 2;
    box[5] = v.vz + depth / 2;
    box[0] = gScreenWidth / 2 + x;
    box[2] = box[0] + dx;
    box[1] = gScreenHeight / 2 + y;
    box[3] = box[1] + dy;
    addBlast(box, id);
    if (gDebugView) {
        drawBox(box, 0xFF, 0xFF, 0xFF);
    }
}

void addBlast(BlastEntry *src, s32 id) {
    Player *p;
    s16 n;

    if ((u32)gTaskPtrs[2] >= 8) {
        p = (Player *)gTaskPtrs[2]->vals;
        n = p->blastCount;
        if (n != 12) {
            p->blasts[n].posX = src->posX;
            p->blasts[n].posY = src->posY;
            p->blasts[n].posZ = src->posZ;
            p->blasts[n].unk6 = src->unk6;
            p->blasts[n].unkA = src->unkA;
            p->blasts[n].unk8 = src->unk8;
            p->blastModes[n] = id;
            p->blastCount++;
        }
    }
}

void addMarker(void) {
    Player *p;
    s16 n;

    if ((u32)gTaskPtrs[2] >= 8) {
        p = (Player *)gTaskPtrs[2]->vals;
        n = p->markCount;
        if (n != 8) {
            p->marks[n] = gCurTask;
            p->markIds[p->markCount++] = gCurTask->id;
        }
    }
}

extern MATRIX gModelMatrix;
extern Joints *gJoints;

void addTarget(void) {
    Actor *p = (Actor *)gCurTask->vals;
    Player *w;
    VECTOR v;
    SVECTOR xy;
    s16 *box;
    s32 scale;
    s16 n;
    s16 dx;
    s16 dy;
    s16 x0;
    s16 x1;

    if ((u32)gTaskPtrs[2] < 8) {
        return;
    }
    if (p->boxW == 0) {
        return;
    }
    if (p == NULL) {
        return;
    }
    p->center.vx = p->pos.vx;
    p->center.vz = p->pos.vz;
    if (p->isPerson != 0) {
        PushMatrix();
        ApplyMatrix(&gModelMatrix, &gJoints->headPos, &gTempVec);
        p->center.vy = p->pos.vy + gTempVec.vy;
        p->center.vx = p->pos.vx + gTempVec.vx;
        p->center.vz = p->pos.vz + gTempVec.vz;
        PopMatrix();
    } else {
        p->center.vy = p->pos.vy;
    }
    w = (Player *)gTaskPtrs[2]->vals;
    if ((s16)(u16)w->targetCount == 24) {
        return;
    }
    RotTrans((SVECTOR *)&gZeroVec, &v, &gGteP);
    if (v.vz < 0x20) {
        return;
    }
    if (v.vz > 0x7FFF) {
        return;
    }
    w->targets[(s16)(u16)w->targetCount] = gCurTask;
    w->targetIds[(s16)(u16)w->targetCount] = gCurTask->id;
    w->targetDepths[(s16)(u16)w->targetCount] = v.vz;
    n = w->targetCount++;
    scale = (w->projDist << 16) / v.vz;
    box = w->targetBoxes[n];
    if (gPadTypes == 4) {
        if (p->isModel != 0) {
            if (p->kind != 6 && p->isPerson != 0) {
                dx = 0;
                dy = 0;
            } else {
                dx = 4;
                dy = 4;
            }
        } else {
            dx = 8;
            dy = 8;
        }
    } else {
        if (p->isModel == 0) {
            dx = 8;
            dy = 8;
        } else if (p->kind != 6 && p->isPerson != 0) {
            dx = 0;
            dy = 0;
        } else {
            dx = 4;
            dy = 4;
        }
    }
    x0 = p->boxX * scale >> 16;
    x1 = p->boxW * scale >> 16;
    if (p->isPerson != 0) {
        RotTransPers(&gJoints->unk68, (s32 *)&xy, &gGteP, &gGteFlag);
        box[2] = x1 + (box[0] = x0 + xy.vx - dx) + dx * 2;
        box[3] = (box[1] = xy.vy + (p->boxY * scale >> 16) - dy) + (p->boxH * scale >> 16) + dy * 2;
    } else {
        RotTransPers((SVECTOR *)&gZeroVec, (s32 *)&xy, &gGteP, &gGteFlag);
        box[0] = x0 + xy.vx - dx;
        box[1] = xy.vy + (p->boxY * scale >> 16) - dy;
        box[2] = x1 + box[0] + dx * 2;
        box[3] = box[1] + (p->boxH * scale >> 16) + dy * 2;
    }
    p->screenX = (box[0] + box[2]) >> 1;
    p->screenY = (box[1] + box[3]) >> 1;
    p->screenZ = v.vz;
}

void drawSpriteCentered(s16 *pos, s16 idx, s16 size) {
    POLY_FT4 *p;
    u16 *tex;

    if ((u8 *)gNextPrim - gPrimStart <= 0xD7D7) {
        p = (POLY_FT4 *)gNextRawFT4;
        p->x0 = pos[0] - size;
        p->x1 = size + pos[0];
        p->x2 = pos[0] - size;
        p->x3 = size + pos[0];
        p->y0 = pos[1] - size;
        p->y1 = pos[1] - size;
        p->y2 = size + pos[1];
        p->y3 = size + pos[1];
        tex = (u16 *)((u8 *)gTexInfo + idx * 60);
        *(u32 *)&p->u0 = *(u32 *)tex;
        *(u32 *)&p->u1 = *(u32 *)(tex + 18);
        *(u16 *)&p->u2 = tex[4];
        *(u16 *)&p->u3 = tex[6];
        gNextRawFT4 = (PackedFT4 *)(p + 1);
        AddPrim(gCurOt + 20, p);
    }
}

void drawSpriteCenteredSemi(s16 *pos, s16 idx, s16 size) {
    POLY_FT4 *p = gNextPrim;
    POLY_FT4 *prim = p;
    u16 *tex;

    if ((u8 *)p - gPrimStart <= 0xD7D7) {
        p->x0 = pos[0] - size;
        p->x1 = size + pos[0];
        p->x2 = pos[0] - size;
        p->x3 = size + pos[0];
        p->y0 = pos[1] - size;
        p->y1 = pos[1] - size;
        p->y2 = size + pos[1];
        p->y3 = size + pos[1];
        tex = (u16 *)((u8 *)gTexInfo + idx * 60);
        *(u32 *)&p->u0 = *(u32 *)tex;
        *(u32 *)&p->u1 = *(u32 *)(tex + 18);
        *(u16 *)&p->u2 = tex[4];
        *(u16 *)&p->u3 = tex[6];
        SetPolyFT4(p);
        SetShadeTex(p, 1);
        SetSemiTrans(p, 1);
        p++;
        AddPrim(gCurOt + 20, prim);
        gNextPrim = p;
    }
}

void drawRotatedSpriteRaw(s16 *pos, s16 idx, s16 z, s16 size, s16 ang) {
    POLY_FT4 *p;
    u16 *tex;
    s32 c = (gSinTable[(ang + 0x9CA) & 0xFFF] * size) >> 12;
    s32 s = (gSinTable[(ang + 0xDCA) & 0xFFF] * size) >> 12;

    p = (POLY_FT4 *)gNextRawFT4;
    if ((u8 *)p - gRawFT4Start > 0x162D7) {
        return;
    }
    p->x1 = pos[0] - c;
    p->y1 = s + pos[1];
    p->x2 = c + pos[0];
    p->y2 = pos[1] - s;
    p->x3 = pos[0] - s;
    p->y3 = pos[1] - c;
    p->x0 = s + pos[0];
    p->y0 = c + pos[1];
    tex = (u16 *)((u8 *)gTexInfo + idx * 60);
    *(u32 *)&p->u0 = *(u32 *)tex;
    *(u32 *)&p->u1 = *(u32 *)(tex + 18);
    *(u16 *)&p->u2 = tex[4];
    *(u16 *)&p->u3 = tex[6];
    gNextRawFT4 = (PackedFT4 *)(p + 1);
    AddPrim(gCurOt + z, p);
}

void drawRotatedSprite(s16 *pos, s16 tex, s16 z, s16 size, s16 ang) {
    s32 c = (gSinTable[(ang + 0x9CA) & 0xFFF] * size) >> 12;
    s32 s = (gSinTable[(ang + 0xDCA) & 0xFFF] * size) >> 12;
    POLY_FT4 *p = gNextPrim;
    POLY_FT4 *prim = p;
    u16 *t;

    if ((u8 *)p - gPrimStart > 0xD7D7) {
        return;
    }
    p->x1 = pos[0] - c;
    p->y1 = s + pos[1];
    p->x2 = c + pos[0];
    p->y2 = pos[1] - s;
    p->x3 = pos[0] - s;
    p->y3 = pos[1] - c;
    p->x0 = s + pos[0];
    p->y0 = c + pos[1];
    t = (u16 *)&gTexInfo[tex];
    *(u32 *)&p->u0 = *(u32 *)t;
    *(u32 *)&p->u1 = *(u32 *)(t + 18);
    *(u16 *)&p->u2 = t[4];
    *(u16 *)&p->u3 = t[6];
    SetPolyFT4(p);
    SetShadeTex(p, 1);
    SetSemiTrans(p, 0);
    p->r0 = 0x20;
    p->g0 = 0x20;
    p->b0 = 0x20;
    p++;
    AddPrim(gCurOt + z, prim);
    gNextPrim = p;
}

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

typedef struct {
    s32 x;
    s32 y;
    u8 pad8[8];
    s32 velX;
    s32 velY;
    u8 pad18[8];
    s16 ang;
    s16 spin;
    s16 frame;
    s16 step;
    s16 unk28;
} Shell;

// NON_MATCHING: order of the frame byte load and registers of the scaled sines
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh2/nonmatchings/game_46C30", shellTask);
#else
void shellTask(void) {
    Shell *d = (Shell *)gCurTask->vals;
    POLY_FT4 *prim = gNextPrim;
    SVECTOR p;
    s16 c = gSinTable[(d->ang + 0xDCA) & 0xFFF] * 3 >> 11;
    s16 s = gSinTable[(d->ang + 0x9CA) & 0xFFF] * 3 >> 11;
    s16 s2 = s * 2;
    s16 c2 = c * 2;
    s16 f;
    s32 n;
    s16 v;
    TexWords *t;

    if ((u8 *)prim - gPrimStart > 0xD7D7) {
        removeCurrentTask();
        return;
    }
    p.vx = d->x >> 8;
    p.vy = d->y >> 8;
    v = d->frame >> 8;
    n = v / 2 + 0x20;
    d->frame += d->step;
    if (d->frame < 0) {
        d->frame += 0x1100;
    } else if (d->frame >= 0x1100) {
        d->frame -= 0x1100;
    }
    f = v;
    prim->x0 = p.vx - s - c2;
    prim->y0 = s2 + (p.vy - c);
    prim->x1 = s + p.vx - c2;
    prim->y1 = s2 + (c + p.vy);
    prim->x2 = c2 + (p.vx - s);
    prim->y2 = p.vy - c - s2;
    prim->x3 = c2 + (s + p.vx);
    prim->y3 = c + p.vy - s2;
    t = &((TexWords *)gTexInfo)[n];
    *(u32 *)&prim->u0 = t->uv0;
    *(u32 *)&prim->u1 = t->uv1c;
    *(u16 *)&prim->u2 = t->uv2;
    *(u16 *)&prim->u3 = t->uv3;
    SetPolyFT4(prim);
    if (d->unk28 != 0) {
        SetShadeTex(prim, 0);
        prim->r0 = 0xA0;
        prim->g0 = 0x74;
        prim->b0 = 0x74;
    } else {
        SetShadeTex(prim, 1);
    }
    if (f & 1) {
        prim->u0 += 0x10;
        prim->u2 += 0x10;
    } else {
        prim->u1 += 0xF0;
        prim->u3 += 0xF0;
    }
    AddPrim(gCurOt + 5, prim++);
    gNextPrim = prim;
    d->x += gFrameStep * d->velX;
    d->y += gFrameStep * d->velY;
    d->ang += d->spin;
    d->velY += gFrameStep * 96;
    if (d->y > 0xDC00) {
        removeCurrentTask();
    }
}
#endif

typedef struct {
    s16 sound;
    u8 pad2[0x28];
} WeaponSound;

extern WeaponSound gWeaponSounds[];

void playShotSound(s16 id) {
    if (id == 2) {
        gSoundReq.pan = 0xDAC;
        gSoundReq.pitch = randRange(50) + 0x3A2;
    } else {
        gSoundReq.pan = 0x200;
        gSoundReq.pitch = randRange(50) + 0x406;
    }
    if (id == 4) {
        playSoundStereo(0x3E);
        gTaskArgs[0] = 0x29;
        gTaskArgs[1] = 0x1A;
        createPlainTask(delayedSoundTask, 0);
    } else {
        playSoundStereo(gWeaponSounds[id].sound);
    }
}

void playReloadSound(WeaponSlot *p) {
    if (p->damage[2] == 2) {
        gSoundReq.pan = 0xDAC;
        gSoundReq.pitch = randRange(50) + 0x3A2;
        gSoundReq.volume = 0xFFF;
        gSoundReq.pitchExtra = 0;
        gSoundReq.sound = gWeaponSounds[2].sound + 1;
        playSound(&gSoundReq, 0);
    } else {
        playSoundStereo(gWeaponSounds[p->damage[2]].sound + 2);
    }
}

void playEmptySound(WeaponSlot *p) {
    if (p->weapon == 2) {
        gSoundReq.pan = 0xDAC;
        gSoundReq.pitch = randRange(50) + 0x3A2;
        gSoundReq.volume = 0xFFF;
        gSoundReq.pitchExtra = 0;
        gSoundReq.sound = gWeaponSounds[2].sound + 1;
        playSound(&gSoundReq, 0);
    } else {
        playSoundStereo(gWeaponSounds[p->weapon].sound + 1);
    }
}

void shellTask(void);

void ejectShell(WeaponSlot *src, s16 flip) {
    TaskData *t;
    Shell *p;

    t = createTask(shellTask, 0x10, 0x2C);
    if (t != NULL) {
        p = (Shell *)t->data;
        p->x = src->hudX[0] << 8;
        if (flip) {
            p->x += 0x800;
        }
        p->y = (src->hudX[1] - 9) << 8;
        p->velX = (s16)randRange(0x200) - 0x100;
        p->velY = -1500 - (s16)randRange(0x200);
        p->ang = 0;
        p->spin = randRange(0x80) - 0x40;
        p->frame = 15;
        p->step = randRange(0x40) + 0x80;
        if (src->damage[1] == 1) {
            p->unk28 = -1;
        } else {
            p->unk28 = 0;
        }
        if ((s16)randRange(2)) {
            p->step = -p->step;
        }
    }
}

extern char gTextReload[];

void drawReloadText(Player *o) {
    Color4 c1;
    Color4 c2;
    s16 s;
    s16 k;

    s = ABS(gSinTable[(o->reloadZoom + 0x400) & 0xFFF]);
    c1.c[0] = lerp12(0xFF, 0xC8, s);
    c1.c[1] = lerp12(0xFF, 0x28, s);
    c1.c[2] = lerp12(0xFF, 0x28, s);
    c2.c[0] = lerp12(0xFF, 0xC8, s);
    c2.c[1] = lerp12(0xFF, 0, s);
    c2.c[2] = lerp12(0xFF, 0, s);
    k = ABS(gSinTable[o->reloadZoom & 0xFFF] * 1500) >> 12;
    drawText(0x100, 0x78, getText(gTextReload), 0xFA0, k, c1.c, c2.c);
    o->reloadZoom = stepTowards(o->reloadZoom, 0, gFrameStep * 48);
}

typedef struct {
    u16 delay;
    u8 pad2[0x28];
} WeaponDelay;

extern WeaponDelay gWeaponDelays[];
extern s16 gJustFired;

s16 fireWeapon(s16 hit, WeaponSlot *o) {
    Player *p = (Player *)gCurTask->vals;

    if (p->fireDelay > 0 || hit == 0) {
        return 0;
    }
    if (o->hudX[11] == 2) {
        if ((s16)o->ammo != 0) {
            shootTarget(o);
            playShotSound(o->weapon);
            p->fireDelay += gWeaponDelays[o->weapon].delay;
            gJustFired = -1;
            ejectShell(o, (s16)o->ammo & 1);
            o->ammo--;
            return -1;
        }
        if (p->reloadZoom == 0) {
            p->reloadZoom = 0x800;
        }
        playEmptySound(o);
        o->alpha = 0xFF;
        o->hudX[10]++;
        return 0;
    }
    return 0;
}

extern volatile s32 gPadMapped[];
extern SVECTOR D_800B65A8;
extern Color4 D_800B65B0;
extern Color4 D_800B65B4;
extern Color4 D_800B65B8;
extern DVECTOR gAimPos[];
extern DVECTOR gMouseDelta;
extern s16 gAimScale;
extern s16 gAimStep;
extern u8 gCrosshairColor1[];
extern u8 gCrosshairColor2[];
extern s32 gCrosshairMesh;
extern s32 gCrosshairDotMesh;
extern s16 gProjDist;
extern s16 gCrosshairSemi;
extern u16 gMaskR1;
extern u16 gMaskL1;

typedef struct {
    s16 mode;
} ModeView;

void drawCrosshair(void) {
    Player *p = (Player *)gCurTask->vals;
    SVECTOR unused = D_800B65A8;
    s16 sxy[4];
    Color4 c0 = D_800B65B0;
    Color4 c1 = D_800B65B4;
    Color4 c2 = D_800B65B8;
    s32 k;
    s32 dx;
    s32 dy;
    s16 *mode;
    u16 z;
    s16 step;
    s16 sx;
    s16 sy;

    if (gTaskPtrs[1] == NULL) {
        return;
    }
    mode = &gPadTypes;
    if (*mode == 4) {
        p->unk378.vx = p->cursorX = p->gunX;
        p->unk378.vy = p->cursorY = p->gunY;
        p->cursorFx = p->cursorX << 8;
        p->cursorFy = p->cursorY << 8;
        p->gunX = gAimPos[1].vx;
        p->gunY = gAimPos[1].vy;
        return;
    }
    PushMatrix();
    k = 0x1000 - (p->projDist - 0x100) * 4;
    p->cursorX = ((p->aimX - gScreenWidth / 2) * k >> 12) + gScreenWidth / 2;
    p->cursorY = ((p->aimY - gScreenHeight / 2) * k >> 12) + gScreenHeight / 2;
    dx = (p->cursorX << 8) - p->cursorFx;
    dy = (p->cursorY << 8) - p->cursorFy;
    if (*mode == 4) {
        p->cursorFx = p->cursorX << 8;
        p->cursorFy = p->cursorY << 8;
    } else {
        p->cursorFx += dx * gAimScale >> 12;
        p->cursorFy += dy * gAimScale >> 12;
    }
    p->lastCrosshairX = p->unk378.vx;
    p->lastCrosshairY = p->unk378.vy;
    p->unk378.vx = sxy[0] = (u32)p->cursorFx >> 8;
    p->unk378.vy = sxy[1] = (u32)p->cursorFy >> 8;
    z = gProjDist;
    gCrosshairSemi = 0;
    gTempPos.vx = 0;
    gTempPos.vy = 0;
    gTempPos.vz = z * 4;
    if (gJustFired != 0) {
        drawFlatMeshGradient(gCrosshairMesh, sxy[0], sxy[1], &gTempPos, (s16)z * 2, gColorWhite, gColorWhite, 2);
    } else {
        drawFlatMeshGradient(gCrosshairMesh, sxy[0], sxy[1], &gTempPos, (s16)z * 2, gCrosshairColor2, gCrosshairColor1, 2);
    }
    gTempPos.vz = 0x200;
    if (p->onTarget != 0) {
        if (gFrameCount & 8) {
            drawFlatMeshGradient(gCrosshairDotMesh, sxy[0], sxy[1], &gTempPos, 800, c1.c, c1.c, 2);
        } else {
            drawFlatMeshGradient(gCrosshairDotMesh, sxy[0], sxy[1], &gTempPos, 800, c2.c, c2.c, 2);
        }
    }
    k = ((p->projDist - 0x100) << 12) / 0x300;
    step = lerp12(gAimStep, 0x80, k) * (gFrameStep << 4) >> 12;
    sx = step;
    sy = sx;
    if ((gMaskR1 & gPadMapped[0]) || (gMaskL1 & gPadMapped[0])) {
        sx = (u32)(step * lerp12(0x200, 0x2000, gOptions->padSpeed)) >> 12;
        sy = (u32)(step * lerp12(0x200, 0x2000, gOptions->padSpeed)) >> 12;
    }
    if (sx <= 0) {
        sx = 1;
    }
    if (sy <= 0) {
        sy = 1;
    }
    p->prevAimX = p->aimX;
    p->prevAimY = p->aimY;
    if (((ModeView *)&gPadTypes)->mode == 2) {
        k = ((p->projDist - 0x100) << 12) / 0x300;
        k = lerp12(0x1000, 0x400, k);
        k = k * lerp12(0x200, 0x2000, gOptions->aimStep) >> 12;
        p->aimX += gMouseDelta.vx * k >> 12;
        p->aimY += gMouseDelta.vy * k >> 12;
        if (p->aimX < 8) {
            p->aimX = 8;
        }
        if (p->aimX > 0x1F8) {
            p->aimX = 0x1F8;
        }
        if (p->aimY < 8) {
            p->aimY = 8;
        }
        if (p->aimY > 0xE8) {
            p->aimY = 0xE8;
        }
    } else if (((ModeView *)&gPadTypes)->mode == 1) {
        if ((gMaskDown & gPadMapped[0]) && p->aimY < 0xE8) {
            p->aimY += sy;
        }
        if ((gMaskUp & gPadMapped[0]) && p->aimY > 8) {
            p->aimY -= sy;
        }
        if ((gMaskLeft[0] & gPadMapped[0]) && p->aimX > 8) {
            p->aimX -= sx;
        }
        if ((gMaskRight & gPadMapped[0]) && p->aimX < 0x1F8) {
            p->aimX += sx;
        }
    }
    PopMatrix();
}

INCLUDE_SDATA("asm/dh2/nonmatchings/game_46C30", D_800B65A8);

INCLUDE_SDATA("asm/dh2/nonmatchings/game_46C30", D_800B65B0);

INCLUDE_SDATA("asm/dh2/nonmatchings/game_46C30", D_800B65B4);

INCLUDE_SDATA("asm/dh2/nonmatchings/game_46C30", D_800B65B8);

typedef struct {
    u16 clipSize;
    u8 pad2[8];
    u16 ammoHeight;
    u8 padC[2];
    u16 unkE;
    u8 pad10[4];
    u16 damage;
    u8 pad16[0x14];
} WeaponStats;

extern WeaponStats gWeaponStats[];

void reloadWeapon(WeaponSlot *p) {
    s32 t;
    s16 e;

    p->ammo = gWeaponStats[p->weapon].clipSize;
    t = gWeaponStats[p->weapon].ammoHeight * p->ammo;
    p->alpha = 0;
    e = gWeaponStats[p->weapon].unkE;
    p->slide = 0x80;
    p->hudX[11] = 0;
    p->reloading = -1;
    p->hudX[10] = 0;
    p->fireTimer = 4;
    p->hudX[1] = e;
    p->clipY = e + t - 26;
    p->damage[0] = gWeaponStats[p->weapon].damage;
    switch (p->damage[1]) {
    case 1:
        p->damage[0] *= 2;
    case 2:
        p->damage[0] = 5;
    case 3:
        p->damage[0] = 4;
    }
}

/* Player as some functions read it: field types differ from Player. */
typedef struct {
    u8 pad0[8];
    SVECTOR aimRot;
    SVECTOR aimDir;
    s16 unk18[13];
    s16 unk32;
    s16 projDist;
    s16 targetCount;
    s16 markCount;
    u8 pad3A[0x52];
    TargetBox box[24];
    s16 depth[24];
    struct Task *task[24];
    s32 id[24];
    u8 pad23C[0x12];
    s16 shakeX;
    s16 shakeY;
    s16 shakeZ;
    s16 shakeVelX;
    s16 shakeVelY;
    s16 shakeVelZ;
    u8 pad25A[0xE];
    s16 hurt;
    u8 pad26A[0x60];
    s16 blastCount;
    s16 blasts[12][6];
    u8 blastModes[0x26];
    u16 shieldTimer;
    u8 pad384[4];
    s16 reloadZoom;
    s16 onTarget;
    s16 shieldOn;
    u8 pad38E[0xA];
    s16 aimScreen;
    u8 pad39A[2];
    s16 gunWait[8];
    s16 fireDelay;
    s16 gunPressed[3];
} PlayerAim;

extern s16 gWeaponSlotIds;
extern s16 D_801F7814;
extern s16 D_800B6B72;
extern u16 gMaskMouseLeft;
extern u16 gMaskMouseRight;
extern u16 gMaskL2;
extern u16 gMaskR2;
extern volatile s32 gPad2PressedMapped;
extern s16 gCurWeapon;
extern s16 gFireMode;

void updateWeaponSlot(WeaponSlot *o, s16 a) {
    PlayerAim *p = (PlayerAim *)gCurTask->vals;
    s16 btn = 0;

    if (a == 1 && gWeaponSlotIds != 1 && D_801F7814 != 1) {
        if (o->slide < 0x80) {
            o->slide += gFrameStep * 12;
        } else if (o->hudX[12] != 0) {
            o->reloading = 0;
        }
        o->hudX[11] = 0;
        return;
    }
    if (o->hudX[11] == 0) {
        if (o->slide > 0) {
            o->slide -= gFrameStep * 16;
        } else {
            o->slide = 0;
            o->hudX[11] = 2;
        }
    }
    if (o->hudX[11] == 1) {
        if (o->slide < 0x80) {
            o->slide += gFrameStep * 12;
        } else {
            if (o->hudX[12] == 3) {
                o->reloading = 0;
                return;
            }
            o->weapon = o->damage[2];
            o->damage[1] = o->damage[3];
            reloadWeapon((void *)o);
            if (o->hudX[12] == 1) {
                o->hudX[12] = 3;
            }
            p->fireDelay += gWeaponDelays[o->weapon].delay;
        }
    }
    if (gPadTypes == 2) {
        btn = 0;
        if (gMaskMouseLeft & *(volatile s32 *)&gPadHeld) {
            btn = (gMaskMouseRight & *(volatile s32 *)&gPadPressed) != 0;
        }
    } else if (gPadTypes == 4) {
        if (a == 1) {
            if (p->gunWait[0] == 1) {
                btn = -1;
            }
        } else if (p->gunWait[a] == 1) {
            s32 hit = p->gunPressed[a];

            p->gunPressed[a] = 0;
            if (hit) {
                btn = -1;
            }
        }
    }
    if (gPadTypes == 1) {
        btn |= (*(volatile s32 *)&gPadPressedMapped & gMaskL2) | (*(volatile s32 *)&gPadPressedMapped & gMaskR2);
    } else if (D_800B6B72 == 1 && (gPadTypes == 2 || gPadTypes == 4)) {
        btn |= (*(volatile s32 *)&gPad2PressedMapped & gMaskL2) | (*(volatile s32 *)&gPad2PressedMapped & gMaskR2);
    }
    if (o->hudX[12] == 0) {
        if (btn) {
            if (a == 1) {
                o->damage[2] = 2;
                o->damage[3] = 0;
            } else {
                o->damage[2] = gCurWeapon;
                o->damage[3] = gFireMode;
            }
            o->hudX[11] = 1;
            o->hudX[10] = 0;
            o->reloading = -1;
            playReloadSound((void *)o);
        }
    } else if ((s16)o->ammo == 0 && o->hudX[11] == 2) {
        if (a == 1) {
            if (o->hudX[12] == 3) {
                o->hudX[11] = 1;
            }
        } else {
            o->hudX[12] = 0;
            o->hudX[11] = 1;
            o->hudX[10] = 0;
            o->reloading = -1;
            o->damage[2] = gCurWeapon;
            o->damage[3] = gFireMode;
        }
    }
}

void func_8004AE3C(s32 x, s32 y, s32 tex) {
    u8 unused[16];
}

typedef struct {
    s16 unk0;
    s16 x[64];
    s16 y[64];
    s16 vx[64];
    s16 vy[64];
    s16 ang[64];
    s16 spin[64];
    s16 unk302;
    u8 u;
    u8 v;
    s16 size;
    u16 tpage;
    u16 clut;
} HeartShards;

void heartShatterTask(void) {
    s16 i;
    HeartShards *s = (HeartShards *)gCurTask->vals;
    s32 done = 0xFF;
    u8 u = s->u;
    u8 v = s->v;
    s32 u1 = u + 4;
    s32 v1 = v + 4;
    s16 ang, size;
    s32 x, y, du, dv, sn, cs;
    POLY_FT4 *p;

    if ((u8 *)gNextRawFT4 - gRawFT4Start < 0x15900) {
        i = 0x3E;
        do {
            x = s->x[i] >> 4;
            y = s->y[i] >> 4;
            if (y < 0xE7) {
                du = (i & 7) * 4;
                ((POLY_FT4 *)gNextRawFT4)->u2 = ((POLY_FT4 *)gNextRawFT4)->u0 = u + du;
                dv = (i >> 1) & 0x1C;
                ((POLY_FT4 *)gNextRawFT4)->v1 = ((POLY_FT4 *)gNextRawFT4)->v0 = v + dv;
                ((POLY_FT4 *)gNextRawFT4)->u1 = ((POLY_FT4 *)gNextRawFT4)->u3 = u1 + du;
                ((POLY_FT4 *)gNextRawFT4)->v2 = ((POLY_FT4 *)gNextRawFT4)->v3 = v1 + dv;
                p = (POLY_FT4 *)gNextRawFT4;
                p->tpage = s->tpage;
                p->clut = s->clut;
                ang = s->ang[i];
                size = s->size;
                sn = (gSinTable[ang & 0xFFF] * size) >> 16;
                cs = (gSinTable[(ang + 0x400) & 0xFFF] * size) >> 16;
                p->x1 = x - sn;
                p->x2 = x + sn;
                p->y3 = y - sn;
                p->y0 = y + sn;
                p->y1 = y + cs;
                p->y2 = y - cs;
                p->x3 = x - cs;
                p->x0 = x + cs;
                s->y[i] += s->vy[i];
                s->ang[i] += s->spin[i];
                s->x[i] += s->vx[i];
                s->vy[i] += 2;
                done = 0;
                gNextRawFT4 = (PackedFT4 *)(p + 1);
                AddPrim(gCurOt + 2, p);
            }
        } while (i-- != 0);
        if (done == 0) {
            return;
        }
    }
    removeCurrentTask();
}

extern s16 D_801F780A;
extern s16 D_801F783A;

void loseHeart(void) {
    Player *p = (Player *)gTaskPtrs[2]->vals;
    s16 *q = (s16 *)gCurTask->vals;
    s16 n = gHealth - 1;
    s16 y = 224;
    s16 ang;

    if (gSaveData->usRelease != 0) {
        y = 200;
    }
    if (gTaskPtrs[2] == NULL) {
        return;
    }
    p->losingHeart = -1;
    if (n >= 0) {
        p->heartOn[n]--;
        ang = gHeartFrames[p->heartAngle[n]];
        if ((s16)randRange(2)) {
            p->shakeVelX = randRange(4) + 4;
            p->shakeVelZ = randRange(8) + 5;
        } else {
            p->shakeVelX = -randRange(5) - 5;
            p->shakeVelZ = -randRange(5) - 5;
        }
        p->shakeVelZ = 0;
        p->shakeVelX = 0;
        if (p->heartOn[n] == 0) {
            if (--gHealth == 0 && p->hurt == 1) {
                gTaskArgs[0] = 2;
                gTaskArgs[1] = 60;
                createPlainTask(delayedSpeechTask, 0);
            }
            func_8004AE3C(n * 33 + 28, y, ang);
            func_8004AE3C(n * 33 + 28, y, ang);
            p->shakeVelY = -10;
            *q = 0;
        } else {
            func_8004AE3C(n * 33 + 28, y, ang);
            p->losingHeart = 0;
            p->shakeVelX >>= 1;
            p->shakeVelZ >>= 1;
        }
    } else {
        if (gOptions->infiniteHealth == 0 && gOptions->debugMode == 0) {
            startDeathEffect(0x20);
            startDeathEffect(-0x20);
            D_801F780A = 0;
            D_801F783A = 0;
            gGrenades = 0;
            gRockets = 0;
            gHealth = -1;
        }
        p->losingHeart = 0;
    }
}

extern s16 gTextOt;

void drawAmmoIcons(s16 a, s16 b) {
    Player *p = (Player *)gTaskPtrs[2]->vals;
    s16 xy[2];

    if ((u32)gTaskPtrs[2] < 8) {
        return;
    }
    if (b != 0 && p->rocketsOut <= 0) {
        xy[1] = 30;
        xy[0] = 40;
        drawRotatedSprite(xy, 0x11, 1, 30, gFrameCount * 17);
        gTextOt = 0;
        drawNumber(40, 30, b, 1800, 800, gColorWhite, gColorWhite);
    }
    if (a != 0 && p->grenadesOut < 2) {
        xy[1] = 30;
        xy[0] = 90;
        drawRotatedSprite(xy, 3, 1, 30, gFrameCount * 16);
        gTextOt = 0;
        drawNumber(90, 30, a, 1800, 800, gColorWhite, gColorWhite);
    }
}

extern s16 gRocketDelay;
extern s16 D_800B6C18;
extern u16 gMaskMouseLeft;
extern u16 gMaskMouseRight;
extern u16 gMaskGunTrigger;
extern u16 gMaskGunAux;
extern volatile s32 gPadReleased[];
extern volatile s32 gPadReleasedMapped[];
s32 fireRocket(SVECTOR *a, SVECTOR *b, s32 c, struct Task *d);

void checkSecondaryFire(void) {
    Player *p = (Player *)gCurTask->vals;
    SVECTOR unused;
    SVECTOR pos;
    s16 a = gRockets;
    s16 b = gGrenades;
    s16 k;
    s16 *mode;

    if (p->rocketsOut > 0) {
        a = 0;
    }
    if (p->grenadesOut >= 2) {
        b = 0;
    }
    if (gRocketDelay != 0) {
        gRocketDelay--;
    }
    if (gPadTypes == 4 && (gMaskGunAux & gPadPressed[0]) && gRocketDelay == 0) {
        if (gMaskGunTrigger & *(volatile s32 *)&gPadHeld) {
            if ((SVECTOR *)p->target != NULL) {
                if (a != 0) {
                    if ((s16)fireRocket(&gCameraPos, (SVECTOR *)(SVECTOR *)p->target, -1, NULL)) {
                        gRocketDelay = 10;
                        gRockets--;
                    }
                }
            } else if (p->wallFace != 0) {
                if (a != 0) {
                    getFaceCenter((CollisionFace *)p->wallFace, &pos);
                    if ((s16)fireRocket(&gCameraPos, &pos, -1, NULL)) {
                        gRocketDelay = 10;
                        gRockets--;
                    }
                }
            }
        } else if (b != 0) {
            if ((s16)throwGrenade()) {
                gRocketDelay = 10;
                gGrenades--;
            }
        }
    }
    mode = &gPadTypes;
    k = mode[0] == 4;
    if (mode[k] == 1 && (gMaskSquare & gPadReleasedMapped[k])) {
        if ((SVECTOR *)p->target != NULL) {
            if (a != 0) {
                if ((s16)fireRocket(&gCameraPos, (SVECTOR *)(SVECTOR *)p->target, -1, NULL)) {
                    gRockets--;
                }
            }
        } else if (p->wallFace != 0) {
            if (a != 0) {
                getFaceCenter((CollisionFace *)p->wallFace, &pos);
                if ((s16)fireRocket(&gCameraPos, &pos, -1, NULL)) {
                    gRockets--;
                }
            }
        }
    }
    if ((gMaskCircle & gPadReleasedMapped[k]) && b != 0) {
        if ((s16)throwGrenade()) {
            gGrenades--;
        }
    }
    if (gPadTypes == 2) {
        if (gMaskMouseRight & *(volatile s32 *)&gPadHeld) {
            if (p->gunWait[2]++ >= 4 && (gMaskMouseLeft & gPadPressed[0])) {
                if ((SVECTOR *)p->target != NULL) {
                    if (a != 0) {
                        if ((s16)fireRocket(&gCameraPos, (SVECTOR *)(SVECTOR *)p->target, -1, NULL)) {
                            gRockets--;
                        }
                    }
                    D_800B6C18 = -1;
                } else if (p->wallFace != 0) {
                    if (a != 0) {
                        getFaceCenter((CollisionFace *)p->wallFace, &pos);
                        if ((s16)fireRocket(&gCameraPos, &pos, -1, NULL)) {
                            gRockets--;
                        }
                    }
                    D_800B6C18 = -1;
                }
            }
        } else if ((gMaskMouseRight & gPadReleased[0]) && D_800B6C18 == 0) {
            if (p->gunWait[2]++ >= 4 && !(gMaskMouseLeft & *(volatile s32 *)&gPadHeld) && b != 0) {
                if ((s16)throwGrenade()) {
                    gGrenades--;
                }
            }
        } else {
            p->gunWait[2] = 0;
            D_800B6C18 = 0;
        }
    }
}

void drawHearts(void) {
    Player *p = (Player *)gCurTask->vals;
    DVECTOR pos;
    s16 y;
    s16 i;

    y = 0xE0;
    if (gSaveData->usRelease != 0) {
        y = 0xC8;
    }
    if (gHealth != -1) {
        i = gHealth;
        while (i--) {
            if (p->heartOn[i] != 0) {
                pos.vx = i * 33 + 28;
                pos.vy = y;
                drawSprite(&pos, (s16)(p->heartOn[i] + gHeartFrames[p->heartAngle[i]] - 1), 4, 0x80);
            }
        }
    }
}

extern char gTextSafe[];
extern char gTextShield[];
int abs(int);

void drawPlayerMessage(Player *p) {
    u8 a[4] = {250, 175, 50};
    u8 b[4] = {250, 225, 150};
    DVECTOR unused[2] = {{200, 190}, {112, 32}};
    s16 y = 0xC4;
    s16 w;
    s16 h;
    s16 t;

    if (gSaveData->usRelease != 0) {
        y = 0xB4;
    }
    if (gHealth == -1) {
        return;
    }
    p->shieldTimer = stepTowards((u16)p->shieldTimer, 0, gFrameStep);
    if ((u16)p->shieldTimer < 0x40) {
        w = (u32)((u16)p->shieldTimer * 375) >> 3;
        h = (u32)((u16)p->shieldTimer * 75) >> 3;
    } else {
        w = 3000;
        h = 600;
    }
    if (p->shieldOn == 0) {
        drawTextSemi(0x100, y, getText(gTextSafe), w, h, a, b);
    } else {
        drawTextSemi(0x100, y, getText(gTextShield), w, h, gColorPeach, gColorRed);
    }
    p->messageY = stepTowards(p->messageY, 4000, gFrameStep * 2000);
    t = abs(gSinTable[((u16)p->shieldTimer * 32 + 0x400) & 0xFFF]);
    a[0] = lerp12(0xFF, a[0], t);
    a[1] = lerp12(0xFF, a[1], t);
    a[2] = lerp12(0xFF, a[2], t);
    b[0] = lerp12(0xFF, b[0], t);
    b[1] = lerp12(0xFF, b[1], t);
    b[2] = lerp12(0xFF, b[2], t);
    t = abs(gSinTable[((u16)p->shieldTimer * 32) & 0xFFF] * 4000) >> 12;
    drawNumberSemi(0x100, y + 0x1B, (char *)(s32)(u16)p->shieldTimer, t, 1200, a, b);
}

void updateAim(Player *q) {
    SVECTOR a;
    SVECTOR b;
    SVECTOR mid;
    SVECTOR sc;
    SVECTOR e;
    Camera *s = (Camera *)gTaskPtrs[1]->vals;
    Threats *t = (Threats *)gTaskPtrs[22]->vals;
    s16 dx;
    s16 dy;
    s16 k;

    if ((u32)gTaskPtrs[22] < 8 || (u32)gTaskPtrs[1] < 8) {
        return;
    }
    mid.vx = gScreenWidth >> 1;
    mid.vy = gScreenHeight >> 1;
    mid.vz = 0;
    if (gPadTypes == 4) {
        if (t->zoom != 0) {
            projectPoint((SVECTOR *)t, &sc.vx);
            if ((gGteFlag & ~0x1FFF) || gOtz < 0x20) {
                sc.vx = mid.vx;
                sc.vy = mid.vy;
            }
        } else {
            sc.vx = mid.vx;
            sc.vy = mid.vy;
        }
        dx = (sc.vx - q->viewX) / 8;
        dy = (sc.vy - q->viewY) / 8;
        if (dx > 12) {
            dx = 12;
        }
        if (dx < -12) {
            dx = -12;
        }
        if (dy > 12) {
            dy = 12;
        }
        if (dy < -12) {
            dy = -12;
        }
        q->viewX += dx;
        q->viewY += dy;
        e.vx = q->viewX;
        e.vy = q->viewY;
        a.vx = e.vx - mid.vx;
        a.vy = e.vy - mid.vy;
        a.vz = 0x100;
        lookAtAngles((Point3 *)&a, &gZeroVec, (Point3 *)&b);
        gCameraRot.vy = s->unk0.vy - b.vy;
        gCameraRot.vx = s->unk0.vx - b.vx;
        a.vx = -((q->gunX - mid.vx) << 12) / 6560;
        a.vy = -q->gunY + mid.vy;
        a.vz = q->projDist;
        rotMatrixZYX(&gCameraRot, &gTempMatrix);
        ApplyMatrix(&gTempMatrix, &a, &gTempVec);
        gTempPos.vx = gTempVec.vx;
        gTempPos.vy = gTempVec.vy;
        gTempPos.vz = gTempVec.vz;
        lookAtAngles((Point3 *)&gTempPos, &gZeroVec, (Point3 *)&q->aimRot);
    } else {
        k = q->projDist * 4;
        gTempPos.vx = (((q->aimX - mid.vx) * k) >> 12) + mid.vx;
        gTempPos.vy = (((q->aimY - mid.vy) * k) >> 12) + mid.vy;
        gTempPos.vz = 0x100;
        lookAtAngles((Point3 *)&gTempPos, (Point3 *)&mid, (Point3 *)&gTempPos2);
        gCameraRot.vy = s->unk0.vy - gTempPos2.vy;
        gCameraRot.vx = s->unk0.vx - gTempPos2.vx;
        a.vx = -((q->aimX - mid.vx) << 12) / 6560;
        a.vy = -q->aimY + mid.vy;
        a.vz = q->projDist;
        rotMatrixZYX(&gCameraRot, &gTempMatrix);
        ApplyMatrix(&gTempMatrix, &a, &gTempVec);
        gTempPos.vx = gTempVec.vx;
        gTempPos.vy = gTempVec.vy;
        gTempPos.vz = gTempVec.vz;
        lookAtAngles((Point3 *)&gTempPos, &gZeroVec, (Point3 *)&q->aimRot);
    }
}

void shotMarkTask(void) {
    LINE_F2 *line;
    LINE_F2 *start;
    POLY_FT4 *prim;
    s16 h = lerp12(8, 0x14, gCurTask->args[2]);
    s16 w = h * 6560 >> 12;
    s16 r = lerp12(0xFF, 0, gCurTask->args[2]);
    s16 g = lerp12(0x40, 0, gCurTask->args[2]);

    lerp12(0, 0x400, gCurTask->args[2]);
    line = gNextPrim;
    start = line;
    if ((u8 *)line - gPrimStart > 0xD787) {
        return;
    }
    if (gCurTask->args[2] == 0) {
        line->x0 = gCurTask->args[0] - 6;
        line->y0 = gCurTask->args[1];
        line->x1 = gCurTask->args[0] + 6;
        line->y1 = gCurTask->args[1];
        SetLineF2(line);
        line->r0 = 0xFF;
        line->g0 = 0;
        line->b0 = 0;
        line++;
        AddPrim(gCurOt, start);
        line->x0 = gCurTask->args[0];
        line->y0 = gCurTask->args[1] - 4;
        line->x1 = gCurTask->args[0];
        line->y1 = gCurTask->args[1] + 4;
        SetLineF2(line);
        line->r0 = 0xFF;
        line->g0 = 0;
        line->b0 = 0;
        AddPrim(gCurOt, line++);
        gNextPrim = line;
    }
    prim = gNextPrim;
    prim->x1 = gCurTask->args[0] - w;
    prim->y1 = gCurTask->args[1] + h;
    prim->x2 = gCurTask->args[0] + w;
    prim->y2 = gCurTask->args[1] - h;
    prim->x3 = gCurTask->args[0] - w;
    prim->y3 = gCurTask->args[1] - h;
    prim->x0 = gCurTask->args[0] + w;
    prim->y0 = gCurTask->args[1] + h;
    *(u32 *)&prim->u0 = *(u32 *)&gTexInfo[53].u0;
    *(u32 *)&prim->u1 = ((TexWords *)gTexInfo)[53].uv1c;
    *(u16 *)&prim->u2 = ((TexWords *)gTexInfo)[53].uv2;
    *(u16 *)&prim->u3 = ((TexWords *)gTexInfo)[53].uv3;
    SetPolyFT4(prim);
    SetShadeTex(prim, 0);
    SetSemiTrans(prim, 1);
    prim->r0 = r;
    prim->g0 = g;
    prim->b0 = 0;
    AddPrim(gCurOt, prim++);
    gNextPrim = prim;
    gCurTask->args[2] += 0x300;
    if (gCurTask->args[2] >= 0x1000) {
        removeCurrentTask();
    }
}

extern s16 gGunActive;
extern s16 gGunAim[2];

void shotMarkTask(void);

void updateGunTrigger(s16 hit, s16 i, s16 reset) {
    Player *p = (Player *)gTaskPtrs[2]->vals;

    if ((u32)gTaskPtrs[2] < 8) {
        return;
    }
    if (reset) {
        p->gunPressed[i] = -1;
    }
    if (p->gunWait[i] == 0) {
        if (hit) {
            p->gunWait[i] = 4;
            gGunActive = -1;
        }
        if (p->gunWait[i] == 0) {
            return;
        }
    }
    p->gunWait[i]--;
    if (gGunRead == 0) {
        return;
    }
    if (fireWeapon(-1, (WeaponSlot *)&gWeaponSlots[i])) {
        gTaskArgs[2] = 0;
        gTaskArgs[0] = gGunAim[0];
        gTaskArgs[1] = gGunAim[1];
        createPlainTask(shotMarkTask, 4);
    }
    gGunActive = 0;
    p->gunPressed[i] = 0;
    p->gunWait[i] = 0;
}

typedef struct {
    s16 mode;
    s16 delay;
    s16 pad4[19];
} WeaponMode;

extern WeaponMode gWeaponModes[];
extern u8 gCrosshairPos[];
extern SVECTOR gAimForward;
extern u8 gScriptFlags[];
extern char D_800884A0[];
extern char D_800884AC[];
extern char D_800884B8[];
extern char D_800884C8[];
extern s16 gAlertTimer;
extern s16 gTaskCount;
extern s16 gGunShotHeld;
extern s16 gAimScale;
extern s16 gAimStep;
extern volatile s32 gPadMapped[];
void updateAutoZoom(void);
void scoreTask(void);
void createRipple(void);
void drawBackdrop(void);
void drawWeaponHud();
void updateWeaponSlot();

void playerTask(void) {
    PlayerAim *p = (PlayerAim *)gCurTask->vals;
    SVECTOR unused;
    SVECTOR c = { gScreenWidth / 2, gScreenHeight / 2, 0 };
    s32 held = 0;
    s32 fire = 0;
    s16 delay;
    s16 i;

    if (gOptions->debugMode != 0 && (gMaskTriangle & *(volatile s32 *)&gPad2PressedMapped)) {
        *(volatile u8 *)&gDebugView = *(volatile u8 *)&gDebugView == 0;
    }
    if (p->fireDelay > 0) {
        p->fireDelay -= gFrameStep;
    }
    if (gPadTypes == 2) {
        if (gMaskMouseLeft & gPadPressed[0]) {
            drawSprite(gCrosshairPos, 0, 1, 0xFE);
        } else {
            drawSprite(gCrosshairPos, 0, 1, 0x80);
        }
    } else if (gPadTypes == 4) {
        if (gMaskGunTrigger & gPadPressed[0]) {
            drawSprite(gCrosshairPos, 0x3B, 1, 0xFE);
        } else {
            drawSprite(gCrosshairPos, 0x3B, 1, 0x80);
        }
    }
    checkSecondaryFire();
    if (p->reloadZoom != 0) {
        drawReloadText((Player *)p);
    }
    if (p->shieldTimer != 0) {
        drawPlayerMessage((Player *)p);
    }
    if (gAlertTimer != 0) {
        gAlertTimer--;
    }
    gDrawSteps = gDrawStepsNormal;
    if (gDebugView != 0) {
        i = 19;
        do {
            if (gScriptFlags[i] != 0) {
                FntPrint(D_800884A0, i);
            }
        } while (i--);
    }
    updateAutoZoom();
    gProjDist = p->projDist;
    scoreTask();
    if (gDebugView != 0) {
        FntPrint(D_800884AC, gTaskCount);
        FntPrint(D_800884B8, gAimScale);
        FntPrint(D_800884C8, gAimStep);
        gTaskCount = 0;
    }
    if (p->hurt != 0) {
        if (p->shieldTimer == 0) {
            gLastDeathSound = (gLastDeathSound + randRange(2) + 1) % 7;
            playSpeech(gLastDeathSound + 0x43);
            loseHeart();
            p->hurt--;
            if (p->hurt == 0) {
                p->shieldTimer = 0xF0;
                p->shieldOn = 0;
                createRipple();
            }
        } else {
            p->hurt = 0;
        }
    }
    findTarget(p->unk18);
    i = p->blastCount;
    while (i--) {
        applyBlast(p->blasts[i], p->blastModes[i]);
    }
    p->blastCount = 0;
    gJustFired = 0;
    i = 1;
    do {
        if (gWeaponSlots[i].reloading != 0) {
            drawWeaponHud(&((WeaponSlot *)gWeaponSlots)[i]);
            switch (gWeaponModes[gWeaponSlots[i].weapon].mode) {
            case 0:
                if (gPadTypes == 2) {
                    fireWeapon(!(gMaskMouseRight & gPadHeld) && (gMaskMouseLeft & gPadPressed[0]), (WeaponSlot *)&((WeaponSlot *)gWeaponSlots)[i]);
                } else if (gPadTypes == 4) {
                    updateGunTrigger(gMaskGunTrigger & gPadPressed[0], i, -1);
                } else {
                    fireWeapon(gMaskCross & gPadPressedMapped[0], (WeaponSlot *)&((WeaponSlot *)gWeaponSlots)[i]);
                }
                break;
            case 1:
                if (gPadTypes == 2) {
                    fireWeapon(gMaskMouseLeft & gPadReleased[0], (WeaponSlot *)&((WeaponSlot *)gWeaponSlots)[i]);
                } else if (gPadTypes == 4) {
                    updateGunTrigger(gMaskGunTrigger & gPadReleased[0], i, i == 0);
                } else {
                    fireWeapon(gMaskCross & gPadReleasedMapped[0], (WeaponSlot *)&((WeaponSlot *)gWeaponSlots)[i]);
                }
                break;
            case 2:
                delay = gWeaponModes[gWeaponSlots[i].weapon].delay;
                if (gPadTypes == 2) {
                    s32 mask = gPadPressed[0];

                    fire = gMaskMouseLeft & mask;
                    held = gMaskMouseLeft & gPadHeld;
                } else if (gPadTypes == 4) {
                    s32 mask = gPadPressed[0];

                    fire = gMaskGunTrigger & mask;
                    held = gMaskGunTrigger & gPadHeld;
                } else if (gPadTypes == 1) {
                    fire = gMaskCross & gPadPressedMapped[0];
                    held = gMaskCross & gPadMapped[0];
                }
                if (fire) {
                    if (gPadTypes == 4) {
                        updateGunTrigger(-1, i, -1);
                    } else {
                        fireWeapon(-1, (WeaponSlot *)&((WeaponSlot *)gWeaponSlots)[i]);
                    }
                } else if (held) {
                    gWeaponSlots[i].fireTimer -= gFrameStep;
                    if (gWeaponSlots[i].fireTimer <= 0 && (s16)gWeaponSlots[i].ammo != 0) {
                        if (gPadTypes == 4) {
                            updateGunTrigger(-1, i, 0);
                        } else {
                            fireWeapon(-1, (WeaponSlot *)&((WeaponSlot *)gWeaponSlots)[i]);
                        }
                        gWeaponSlots[i].fireTimer = delay;
                    } else {
                        updateGunTrigger(0, i, 0);
                    }
                } else {
                    if (gPadTypes == 4) {
                        updateGunTrigger(0, i, 0);
                    }
                    gWeaponSlots[i].fireTimer = delay;
                }
                break;
            }
            updateWeaponSlot(&gWeaponSlots[i], i);
        }
    } while (i--);
    spawnActors();
    updateAim((Player *)p);
    transformPointZYX(&p->aimRot, &gAimForward, &gZeroVec, &p->aimDir);
    transformPointZYX(&gCameraRot, &gAimForward, &gCameraPos, &gTempPos);
    projectPoint(&gTempPos, &p->aimScreen);
    gCameraRot.vx += p->shakeY;
    gCameraRot.vy += p->shakeX;
    gCameraRot.vz += p->shakeZ;
    p->shakeY += p->shakeVelY;
    p->shakeX += p->shakeVelX;
    p->shakeZ += p->shakeVelZ;
    p->shakeVelY = stepBack(p->shakeVelY, p->shakeY, 2);
    p->shakeVelX = stepBack(p->shakeVelX, p->shakeX, 2);
    p->shakeVelZ = stepBack(p->shakeVelZ, p->shakeZ, 2);
    p->shakeX = stepTowards(p->shakeX, 0, 5);
    p->shakeY = stepTowards(p->shakeY, 0, 6);
    p->shakeZ = stepTowards(p->shakeZ, 0, 6);
    updateViewMatrix();
    SetGeomScreen(p->projDist);
    drawCrosshair();
    drawHearts();
    if (gDebugView == 0) {
        drawAmmoIcons(gGrenades, gRockets);
    }
    saveCamera();
    if (gGunShotHeld != 0) {
        drawBackdrop();
    }
    p->targetCount = 0;
    p->markCount = 0;
    p->unk32 = 0;
}

INCLUDE_SDATA("asm/dh2/nonmatchings/game_46C30", gAimForward);

INCLUDE_SDATA("asm/dh2/nonmatchings/game_46C30", gCrosshairPos);

typedef struct {
    u8 pad0[0x32];
    s16 unk32;
    s16 projDist;
    s16 unk36;
    s16 unk38;
    u8 pad3A[0x290];
    s16 unk2CA;
} Demo;

void demoTask(void) {
    CameraJog *s = (CameraJog *)gTaskPtrs[1]->vals;
    SVECTOR unused;
    Demo *p = (Demo *)gCurTask->vals;

    gCameraRot.vx = s->a.x;
    gCameraRot.vy = s->a.y;
    gCameraRot.vz = s->a.z;
    gCameraPos.vx = s->b.x;
    gCameraPos.vy = s->b.y;
    gCameraPos.vz = s->b.z;
    spawnActors();
    updateViewMatrix();
    SetGeomScreen(p->projDist);
    saveCamera();
    if (gFrameCount & 0x100) {
        drawText(0x100, 0x78, getText(gTextDieHardTrilogy), 3000, 0x5E8, D_800B63EC, gColorDarkRed);
    } else {
        drawText(0x100, 0x5A, getText(gTextDieHard2), 0x1044, 0x800, gColorDarkRed, gColorRed);
        drawText(0x100, 0x96, getText(gTextDieHarder), 0x1405, 0x400, gColorRed, gColorDarkRed);
    }
    if (gFrameCount & 0x10) {
        drawText(0x100, 0xD3, getText(gTextPressStartToPlay), 0x400, 0x200, gColorRed, gColorWhite);
    }
    if ((s16)isFirePressed() || isAnyPressed()) {
        gGameMode = 2;
        gSaveData->attractMode = 0;
        removeCurrentTask();
        return;
    }
    p->unk36 = 0;
    p->unk2CA = 0;
    p->unk38 = 0;
    p->unk32 = 0;
}

extern s16 gCurWeapon;
extern s16 gFireMode;

void resetWeapons(void) {
    gCurWeapon = 1;
    gFireMode = 0;
    gWeaponSlots[0].damage[1] = 0;
    gWeaponSlots[0].weapon = 1;
    gWeaponSlots[1].damage[1] = 0;
    gWeaponSlots[1].weapon = 1;
    gWeaponSlots[0].damage[3] = 0;
    gWeaponSlots[0].damage[2] = 1;
    gWeaponSlots[1].damage[3] = 0;
    gWeaponSlots[1].damage[2] = 1;
    reloadWeapon(&gWeaponSlots[0]);
    reloadWeapon(&gWeaponSlots[1]);
    gWeaponSlots[1].reloading = 0;
    gWeaponSlots[0].hudX[12] = 0;
    gWeaponSlots[1].hudX[12] = 1;
    gGrenades = 10;
    gRockets = 10;
}

extern s16 gGrenadesUntilSpeech;
extern u8 gScriptFlags[];
extern s16 gAlertTimer;
extern s16 gRocketDelay;
extern s16 D_800B6D40;
extern s16 gGunShotHeld;
extern s16 D_800B7080;
extern u8 gLevelHasMotes[];

void bulletHolesInitTask(void);
void bloodSplatsInitTask(void);
void cameraInitTask(void);
void playerTask(void);

void initPlayer(void) {
    Player *p = (Player *)gCurTask->vals;
    s16 i;
    s16 x;
    s16 y;

    gBonusTextShown = 0;
    gTaskPtrs[3] = (struct Task *)createTask(bulletHolesInitTask, 3, 0x3C2);
    gTaskPtrs[5] = (struct Task *)createTask(bloodSplatsInitTask, 3, 0x3C2);
    gTaskPtrs[1] = (struct Task *)createTask(cameraInitTask, 3, 0x194);
    gTaskPtrs[22] = (struct Task *)createTask(threatInitTask, 3, 0x100);
    runTask(gTaskPtrs[22]);
    runTask(gTaskPtrs[3]);
    runTask(gTaskPtrs[5]);
    runTask(gTaskPtrs[1]);
    gActorCount = 0;
    gEnemyTotal = 0;
    gEnemiesKilled = 0;
    gInnocentTotal = 0;
    gInnocentsKilled = 0;
    gGrenadesUntilSpeech = randRange(2) + 1;
    D_800B7428 = 1;
    D_800B71A0 = 0;
    playLevelMusic();
    i = 19;
    do {
        gScriptFlags[i] = 0;
    } while (i--);
    gDrawStep = 0;
    gAlertTimer = 0;
    gDrawSteps = gDrawStepsNormal;
    ((Camera *)gTaskPtrs[1]->vals)->countdown = 0;
    x = gScreenWidth / 2;
    y = gScreenHeight / 2;
    p->cursorX = x;
    p->cursorY = y;
    p->posY = 0;
    p->posX = 0;
    p->posZ = 0;
    p->targetCount = 0;
    p->viewX = x;
    p->gunX = x;
    p->viewY = y;
    p->gunY = y;
    p->projDist = 0x100;
    p->targetCount = 0;
    p->markCount = 0;
    p->blastCount = 0;
    p->unk32 = 0;
    p->shakeX = 0;
    p->shakeY = 0;
    p->shakeZ = 0;
    p->shakeVelX = 0;
    p->shakeVelY = 0;
    p->shakeVelZ = 0;
    p->cursorFx = p->cursorX << 8;
    p->cursorFy = p->cursorY << 8;
    p->unk25A = 8;
    p->wallFace = 0;
    p->targetFace = 0;
    p->target = 0;
    p->targetTask = 0;
    p->losingHeart = 0;
    p->hurt = 0;
    p->aimX = x;
    p->aimY = y;
    gAutoZoom = 0;
    i = 4;
    do {
        p->heartOn[i] = 0;
    } while (i--);
    i = gHealth;
    while (i--) {
        p->heartAngle[i] = randRange(2) + 1;
        p->heartOn[i] = 1;
    }
    p->unk37C = 0x1000;
    p->unk37E = 0x1000;
    p->grenadesOut = 0;
    p->rocketsOut = 0;
    p->gunWait[0] = 0;
    p->gunWait[1] = 0;
    p->shieldTimer = 0;
    p->gunWait[2] = 0;
    p->fireDelay = 0;
    p->reloadZoom = 0;
    p->onTarget = 0;
    p->gunPressed[0] = 0;
    p->gunPressed[1] = 0;
    gRocketDelay = 0;
    i = 255;
    do {
        gSpawns[i].done = 0;
    } while (i--);
    resetMapDamage();
    if (gLevelHasMotes[gLoadedLevel] != 0) {
        createTask(motesInitTask, 3, 0x10A);
    }
    shadeFlatMesh((FlatModel *)gModels[10]);
    shadeFlatMesh((FlatModel *)gModels[11]);
    shadeFlatMesh((FlatModel *)gModels[12]);
    shadeFlatMesh((FlatModel *)gModels[13]);
    shadeFlatMesh((FlatModel *)gModels[20]);
    shadeFlatMesh((FlatModel *)gModels[21]);
    shadeFlatMesh((FlatModel *)gModels[22]);
    shadeFlatMesh((FlatModel *)gModels[18]);
    shadeFlatMesh((FlatModel *)gModels[19]);
    D_800B6D40 = 0;
    gGunShotHeld = 0;
    D_800B7080 = 0;
    gGunActive = 0;
    if (gGameMode == 5) {
        if (gCurTask->func == gDeadTaskFunc) {
            TRAP();
        } else {
            gCurTask->func = demoTask;
        }
    } else {
        showLevelTitle();
        if (gCurTask->func == gDeadTaskFunc) {
            TRAP();
        } else {
            gCurTask->func = playerTask;
        }
    }
    gSoundReq.volume = 0;
    gSoundReq.pan = 0x800;
    gSoundReq.pitchExtra = 0;
    gSoundReq.pitch = 600;
    gSoundReq.sound = 52;
}

typedef struct {
    SVECTOR base[4][4];
    SVECTOR ofs[4][4];
    s16 unk100;
    s16 size;
    s16 shrinking;
} BloodPool;

extern s32 gSz0;
extern s32 gSz1;
extern s32 gSz2;
extern s32 gSz3;
void ReadSZfifo4(s32 *a, s32 *b, s32 *c, s32 *d);

void bloodPoolTask(void) {
    BloodPool *d = (BloodPool *)gCurTask->vals;
    POLY_FT4 *prim = gNextPrim;
    SVECTOR v[4];
    s16 alive = 0;
    s16 i;
    s16 j;
    s16 k;

    if ((u8 *)prim - gPrimStart > 0xD75F) {
        removeCurrentTask();
        return;
    }
    SetRotMatrix(&gViewMatrix);
    SetTransMatrix(&gViewMatrix);
    i = 3;
    do {
        j = 3;
        do {
            k = d->size;
            if (k > 0x1000) {
                k = 0x1000;
            }
            v[j].vx = d->base[j][i].vx + (d->ofs[j][i].vx * k >> 12);
            v[j].vz = d->base[j][i].vz + (d->ofs[j][i].vz * k >> 12);
            v[j].vy = d->base[j][i].vy;
        } while (j--);
        RotTransPers4(&v[3], &v[2], &v[1], &v[0], (s32 *)&prim->x0, (s32 *)&prim->x1, (s32 *)&prim->x2, (s32 *)&prim->x3, &gGteP, &gGteFlag);
        if (prim->x0 >= -0x3C && prim->x0 <= 0x190) {
            ReadSZfifo4(&gSz0, &gSz1, &gSz2, &gSz3);
            gOtz = ((gSz0 + gSz1 + gSz2 + gSz3) >> 4) - 0x40;
            if ((s16)checkDepth(0x100) == 0) {
                *(u32 *)&prim->u0 = *(u32 *)&gTexInfo[6].u0;
                *(u32 *)&prim->u1 = ((TexWords *)gTexInfo)[6].uv1;
                *(u16 *)&prim->u2 = ((TexWords *)gTexInfo)[6].uv2;
                *(u16 *)&prim->u3 = ((TexWords *)gTexInfo)[6].uv3;
                alive = -1;
                SetPolyFT4(prim);
                SetSemiTrans(prim, 1);
                SetShadeTex(prim, 1);
                AddPrim(gCurOt + (gOtz >> 3), prim++);
            }
        }
    } while (i--);
    gNextPrim = prim;
    if (d->shrinking != 0) {
        d->size = stepTowards(d->size, 0, gFrameStep * 4);
        if (d->size == 0) {
            removeCurrentTask();
            return;
        }
    } else {
        d->size = stepTowards(d->size, 0x1000, gFrameStep * 25);
        if (d->size == 0x1000) {
            d->shrinking = -1;
            d->size = 0x2000;
        }
    }
    if (alive == 0) {
        removeCurrentTask();
    }
}

void bloodPoolTask(void);

void createBloodPool(SVECTOR *pos) {
    s16 dx[4] = {-1, 1, -1, 1};
    s16 dz[4] = {-1, -1, 1, 1};
    struct Task *t;
    BloodPool *p;
    s16 i;
    s16 j;

    if (gSaveData->gore < 0x800) {
        return;
    }
    if (gLoadedLevel == 7) {
        return;
    }
    t = createTask(bloodPoolTask, 0x10, 0x106);
    if (t == NULL) {
        return;
    }
    p = (BloodPool *)t->vals;
    i = 3;
    do {
        gTempVec2.vx = pos->vx + (s16)randRange(0x100) - 0x80;
        gTempVec2.vz = pos->vz + (s16)randRange(0x100) - 0x80;
        j = 3;
        do {
            p->ofs[j][i].vx = ((s16)randRange(0x80) + 0x80) * dx[j];
            p->ofs[j][i].vz = ((s16)randRange(0x80) + 0x80) * dz[j];
            p->base[j][i].vx = gTempVec2.vx;
            p->base[j][i].vy = pos->vy;
            p->base[j][i].vz = gTempVec2.vz;
        } while (j--);
    } while (i--);
    p->size = 0;
    p->unk100 = 0x4000;
    p->shrinking = 0;
}

INCLUDE_SDATA("asm/dh2/nonmatchings/game_46C30", D_800B65EC);

INCLUDE_SDATA("asm/dh2/nonmatchings/game_46C30", D_800B65F4);

INCLUDE_SDATA("asm/dh2/nonmatchings/game_46C30", D_800B65FC);

INCLUDE_SDATA("asm/dh2/nonmatchings/game_46C30", D_800B6604);

typedef struct {
    SVECTOR pos;
    SVECTOR points[16];
    SVECTOR vel[16];
    s16 angle[16];
    s16 spin[16];
    s16 size;
    u8 tex[32];
    s16 life;
    s16 count;
} BloodSpray;

extern SVECTOR D_800B65EC;

void bloodSprayTask();

void createBloodSpray(SVECTOR *pos, s32 arg1, s16 arg2) {
    s32 y;
    SVECTOR v = D_800B65EC;
    BloodSpray *d;
    TaskData *task;
    s16 n;
    s16 i;

    y = arg1;
    if (gSaveData->gore == 0) {
        return;
    }
    if (gTaskPtrs[2] == NULL) {
        return;
    }
    n = (arg2 * gSaveData->gore) >> 12;
    task = createTask(bloodSprayTask, 0x10, 0x16E);
    if (task == NULL) {
        return;
    }
    d = (BloodSpray *)task->data;
    d->count = lerp12(4, 0x10, n);
    d->size = lerp12(20, 80, n);
    d->life = 10;
    d->pos.vx = pos->vx;
    d->pos.vy = pos->vy;
    d->pos.vz = pos->vz;
    i = 15;
    do {
        gTempPos.vx = randRange(0x1000);
        gTempPos.vy = randRange(0x1000);
        gTempPos.vz = randRange(0x1000);
        transformPoint(&gTempPos, &v, (SVECTOR *)&gZeroVec, &d->vel[i]);
        d->vel[i].vx >>= 1;
        d->vel[i].vz >>= 1;
        d->points[i].vx = randRange(10) - 5;
        d->points[i].vy = randRange(10) - 5 + y;
        d->points[i].vz = randRange(10) - 5;
        d->angle[i] = randRange(0x1000);
        d->spin[i] = lerp12((s16)(randRange(0x200) - 0x100), 0, n);
        if ((s16)randRange(2)) {
            d->tex[i] = 1;
        } else {
            d->tex[i] = 4;
        }
    } while (i--);
}

void bloodSprayTask(void) {
    BloodSpray *d = (BloodSpray *)gCurTask->vals;
    POLY_FT4 *p = (POLY_FT4 *)gNextPrim;
    s16 sxy[2];
    TexInfo *tex;
    s32 r;
    s32 s;
    s32 c;
    s16 i;

    if ((u8 *)p - gPrimStart < 0xD800 - d->count * 40) {
        PushMatrix();
        gRelPos.vx = d->pos.vx - gCameraPos.vx;
        gRelPos.vy = d->pos.vy - gCameraPos.vy;
        gRelPos.vz = d->pos.vz - gCameraPos.vz;
        ApplyMatrix(&gViewMatrix, &gRelPos, &gTempVec);
        SetRotMatrix(&gViewMatrix);
        TransMatrix(&gTempMatrix, &gTempVec);
        SetTransMatrix(&gTempMatrix);
        i = d->count;
        while (i-- != 0) {
            gOtz = RotTransPers(&d->points[i], (s32 *)sxy, &gGteP, &gGteFlag);
            if ((s16)checkDepth(0x100) == 0) {
                d->points[i].vx += d->vel[i].vx;
                d->points[i].vy += d->vel[i].vy;
                d->points[i].vz += d->vel[i].vz;
                r = d->size * gProjDist / gOtz;
                d->angle[i] += d->spin[i];
                s = (gSinTable[d->angle[i] & 0xFFF] * (s16)r) >> 12;
                c = (gSinTable[(d->angle[i] + 0x400) & 0xFFF] * (s16)r) >> 12;
                p->x1 = sxy[0] - s;
                p->y1 = c + sxy[1];
                p->x2 = s + sxy[0];
                p->y2 = sxy[1] - c;
                p->x3 = sxy[0] - c;
                p->y3 = sxy[1] - s;
                p->x0 = c + sxy[0];
                p->y0 = s + sxy[1];
                tex = &gTexInfo[d->tex[i]];
                *(u32 *)&p->u0 = *(u32 *)&tex->u0;
                *(u32 *)&p->u1 = *(u32 *)&tex->u1;
                *(u16 *)&p->u2 = *(u16 *)&tex->u2;
                *(u16 *)&p->u3 = *(u16 *)&tex->u3;
                SetPolyFT4(p);
                SetSemiTrans(p, 1);
                SetShadeTex(p, 1);
                if (d->points[i].vy < 0) {
                    d->points[i].vy = 0;
                }
                d->vel[i].vy -= 4;
                p->r0 = 0xFF;
                p->g0 = 0;
                p->b0 = 0;
                AddPrim(gCurOt + (gOtz >> 3), p++);
            }
        }
        gNextPrim = p;
        PopMatrix();
        if (--d->life > 0) {
            return;
        }
    }
    removeCurrentTask();
}

s32 intersectPlane(SVECTOR *a, SVECTOR *p, SVECTOR *b, VECTOR *q, VECTOR *r) {
    s32 qpx = q->vx - p->vx;
    s32 qpy = q->vy - p->vy;
    s32 qpz = q->vz - p->vz;
    s32 rqx = r->vx - q->vx;
    s32 rqy = r->vy - q->vy;
    s32 rqz = r->vz - q->vz;
    s32 ax = a->vx - p->vx;
    s32 ay = a->vy - p->vy;
    s32 az = a->vz - p->vz;
    s32 bx = b->vx - p->vx;
    s32 by = b->vy - p->vy;
    s32 bz = b->vz - p->vz;
    s32 qy, qz, by2, bx2, bz2, qx, ry, rx, rz;
    s32 num, den;

    if (ax == 0 || ay == 0 || az == 0) {
        return 0;
    }
    qy = (qpy << 12) / ay;
    qz = (qpz << 12) / az;
    by2 = (by << 12) / ay;
    bx2 = (bx << 12) / ax;
    bz2 = (bz << 12) / az;
    qx = (qpx << 12) / ax;
    ry = (rqy << 12) / ay;
    rx = (rqx << 12) / ax;
    rz = (rqz << 12) / az;
    num = (((((qy - qz) * (by2 - bx2)) >> 12) - (((by2 - bz2) * (qy - qx)) >> 12)) * (by2 - bz2)) >> 12;
    den = (((ry - rx) * (by2 - bz2)) >> 12) - (((ry - rz) * (by2 - bx2)) >> 12);
    if (den == 0) {
        return 0;
    }
    return (num << 12) / den;
}

s16 isLeftOf(SVECTOR *a, SVECTOR *b, SVECTOR *c) {
    s32 bx = b->vx;
    s32 by = b->vy;

    return (by - a->vy) * (c->vx - bx) > (bx - a->vx) * (c->vy - by);
}

void projectBillboard(SVECTOR *a, SVECTOR *b, SVECTOR *c, DVECTOR *out0, DVECTOR *out1, DVECTOR *out2, DVECTOR *out3) {
    SVECTOR p0;
    SVECTOR p1;
    VECTOR va;
    VECTOR vb;
    s32 x0, y0, x1, y1;
    s32 wx, wy;
    s16 dx;
    s16 dy;
    s16 len;
    s16 d;

    RotTrans(a, &va, &gGteFlag);
    d = distance3D(a, b) >> 2;
    if ((gGteFlag & -0x2000) || va.vz < 8 || absInt(va.vx) > va.vz) {
        gGteFlag = -0x2000;
        return;
    }
    RotTrans(c, &vb, &gGteFlag);
    if ((gGteFlag & -0x2000) || vb.vz < 8 || absInt(vb.vx) > vb.vz) {
        gGteFlag = -0x2000;
        return;
    }
    x0 = gProjDist * va.vx / va.vz;
    y0 = gProjDist * va.vy / va.vz;
    x1 = gProjDist * vb.vx / vb.vz;
    y1 = gProjDist * vb.vy / vb.vz;
    dx = vb.vx - va.vx;
    dy = vb.vy - va.vy;
    gOtz = va.vz >> 2;
    p0.vx = x0 + gScreenWidth / 2;
    p0.vy = y0 + gScreenHeight / 2;
    p1.vx = x1 + gScreenWidth / 2;
    p1.vy = y1 + gScreenHeight / 2;
    len = SquareRoot0(dx * dx + dy * dy);
    if (len == 0) {
        return;
    }
    wx = dx * gProjDist * d / (len * gOtz);
    wy = dy * gProjDist * d / (len * gOtz);
    out0->vx = wy + p1.vx;
    out0->vy = p1.vy - wx;
    out1->vx = p1.vx - wy;
    out1->vy = wx + p1.vy;
    out2->vx = p0.vx - wy;
    out2->vy = wx + p0.vy;
    out3->vx = wy + p0.vx;
    out3->vy = p0.vy - wx;
}

extern SVECTOR gHitQuad[4];
extern u16 gHitTex;

s16 findBillboardHit(void *a, SVECTOR *pos, SVECTOR *b, s32 c);

s32 isModelHit(Actor *o) {
    Player *self;
    SVECTOR *tri[4];
    SVECTOR unused;
    SVECTOR v;
    SVECTOR n;

    if ((u32)gTaskPtrs[2] < 8) {
        return;
    }
    self = (Player *)gTaskPtrs[2]->vals;
    gTempPos.vx = o->pos.vx + o->ofs.vx;
    gTempPos.vy = o->pos.vy + o->ofs.vy;
    gTempPos.vz = o->pos.vz + o->ofs.vz;
    if (findBillboardHit((u8 *)&self->unk378, &gTempPos, &o->rot, o->model)) {
        tri[0] = &gHitQuad[0];
        tri[1] = &gHitQuad[1];
        tri[2] = &gHitQuad[2];
        tri[3] = &gHitQuad[3];
        v.vx = self->aimDir.vx;
        v.vy = self->aimDir.vy;
        v.vz = self->aimDir.vz;
        normalizeVec(&v);
        v.vx = gCameraPos.vx + ((v.vx * 0x800) >> 12);
        v.vy = gCameraPos.vy + ((v.vy * 0x800) >> 12);
        v.vz = gCameraPos.vz + ((v.vz * 0x800) >> 12);
        getFaceNormal(&gHitQuad[0], &gHitQuad[1], &gHitQuad[2], &n);
        createSparks(&v, &n, 0);
        createChips(&v, &n, gHitTex);
        return -1;
    }
    return 0;
}

typedef struct {
    SVECTOR *v[4];
    u16 tex;
    u16 code;
    u8 pad14[8];
} HitFace;

typedef struct {
    u8 pad0[6];
    u16 count;
    HitFace faces[1];
} HitModel;

s16 findBillboardHit(from, pos, rot, id)
void *from;
SVECTOR *pos;
SVECTOR *rot;
s16 id;
{
    DVECTOR p[4];
    s32 best = 65000;
    HitFace *hit = NULL;
    HitModel *m;
    HitFace *f;
    s16 n;
    s16 side;
    s16 dist;

    gRelPos.vx = pos->vx - gCameraPos.vx;
    gRelPos.vy = pos->vy - gCameraPos.vy;
    gRelPos.vz = pos->vz - gCameraPos.vz;
    PushMatrix();
    ApplyMatrix(&gViewMatrix, &gRelPos, &gTempVec);
    rotMatrixYZX(rot, &gTempMatrix);
    MulMatrix2(&gViewMatrix, &gTempMatrix);
    SetRotMatrix(&gTempMatrix);
    TransMatrix(&gTempMatrix, &gTempVec);
    SetTransMatrix(&gTempMatrix);
    RotTrans((SVECTOR *)&gZeroVec, &gTempVec2, &gGteP);
    if (gTempVec2.vz < -0x1000) {
        PopMatrix();
        return 0;
    }
    if (gTempVec2.vz > 0x4000) {
        PopMatrix();
        return 0;
    }
    m = (HitModel *)gModels[id];
    if (m == NULL) {
        return 0;
    }
    n = m->count;
    f = m->faces;
    while (n--) {
        if (f->v[3] != (SVECTOR *)-1) {
            RotTransPers4(f->v[0], f->v[1], f->v[2], f->v[3], (s32 *)&p[0], (s32 *)&p[1], (s32 *)&p[2], (s32 *)&p[3], &gGteP, &gGteFlag);
            if (!(gGteFlag & -0x2000)) {
                side = isLeftOf(from, (SVECTOR *)&p[0], (SVECTOR *)&p[1]);
                if (side == isLeftOf(from, (SVECTOR *)&p[1], (SVECTOR *)&p[2]) && side == isLeftOf(from, (SVECTOR *)&p[2], (SVECTOR *)&p[3]) && side == isLeftOf(from, (SVECTOR *)&p[3], (SVECTOR *)&p[0])) {
                    RotTransSV(f->v[0], &gTempPos, &gGteFlag);
                    dist = distance3D(&gTempPos, &gCameraPos);
                    if (dist < best) {
                        best = dist;
                        hit = f;
                    }
                }
            }
        } else {
            gOtz = RotTransPers3(f->v[0], f->v[1], f->v[2], (s32 *)&p[0], (s32 *)&p[1], (s32 *)&p[2], &gGteP, &gGteFlag);
            if (!(gGteFlag & -0x2000)) {
                side = isLeftOf(from, (SVECTOR *)&p[0], (SVECTOR *)&p[1]);
                if (side == isLeftOf(from, (SVECTOR *)&p[1], (SVECTOR *)&p[2]) && side == isLeftOf(from, (SVECTOR *)&p[2], (SVECTOR *)&p[0])) {
                    RotTransSV(f->v[0], &gTempPos, &gGteFlag);
                    dist = distance3D(&gTempPos, &gCameraPos);
                    if (dist < best) {
                        best = dist;
                        hit = f;
                    }
                }
            }
        }
        f++;
    }
    if (best == 65000) {
        PopMatrix();
        return 0;
    }
    rotMatrixYZX(rot, &gTempMatrix);
    ApplyMatrix(&gTempMatrix, hit->v[0], &gTempVec2);
    gHitQuad[0].vx = gTempVec2.vx;
    gHitQuad[0].vy = gTempVec2.vy;
    gHitQuad[0].vz = gTempVec2.vz;
    ApplyMatrix(&gTempMatrix, hit->v[1], &gTempVec2);
    gHitQuad[1].vx = gTempVec2.vx;
    gHitQuad[1].vy = gTempVec2.vy;
    gHitQuad[1].vz = gTempVec2.vz;
    ApplyMatrix(&gTempMatrix, hit->v[2], &gTempVec2);
    gHitQuad[2].vx = gTempVec2.vx;
    gHitQuad[2].vy = gTempVec2.vy;
    gHitQuad[2].vz = gTempVec2.vz;
    if (hit->v[3] != (SVECTOR *)-1) {
        ApplyMatrix(&gTempMatrix, hit->v[3], &gTempVec2);
        gHitQuad[3].vx = gTempVec2.vx;
        gHitQuad[3].vy = gTempVec2.vy;
        gHitQuad[3].vz = gTempVec2.vz;
    }
    gHitTex = hit->tex;
    PopMatrix();
    return best;
}

extern u16 gMapOriginX;
extern u16 gMapOriginZ;
extern DVECTOR gNeighbourCells[];

s32 findFaceHit(SVECTOR *from, VECTOR *to) {
    SVECTOR c;
    DVECTOR p[4];
    VECTOR pos;
    SVECTOR dir;
    s32 i;
    s16 k;
    s16 mark = gFrameCount;
    CollisionFace *found = NULL;
    Player *w;
    CollisionFace *f;
    FaceCell *cell;
    u16 x;
    u16 z;
    u16 code;
    u16 tex;
    s16 side;
    s32 best;
    s32 dist;

    if ((u32)gTaskPtrs[2] < 8) {
        return;
    }
    w = (Player *)gTaskPtrs[2]->vals;
    SetRotMatrix(&gViewMatrix);
    SetTransMatrix(&gViewMatrix);
    best = 0x4000;
    pos.vx = from->vx;
    pos.vy = from->vy;
    pos.vz = from->vz;
    dir.vx = ((SVECTOR *)to)->vx;
    dir.vy = ((SVECTOR *)to)->vy;
    dir.vz = ((SVECTOR *)to)->vz;
    normalizeVec(&dir);
    i = 0x1F;
    do {
        k = 8;
        do {
            x = ((pos.vx >> 9) + gMapOriginX) + gNeighbourCells[k].vx;
            z = ((pos.vz >> 9) + gMapOriginZ) + gNeighbourCells[k].vy;
            if (x < gMapWidth && z < gMapDepth) {
                cell = gMapCells + gMapWidth * z + x;
                if (cell->mark != mark) {
                    f = cell->faces;
                    cell->mark = mark;
                    if (f != NULL) {
                        do {
                            tex = f->tex / 60u;
                            if ((tex >> 6) == 6 && (tex & 0x20)) {
                                continue;
                            }
                            code = f->clut & 0x7F;
                            if (code > 0x2C) {
                                continue;
                            }
                            if (f->v[3] != (SVECTOR *)-1) {
                                if (code == 11) {
                                    projectBillboard(f->v[0], f->v[1], f->v[3], &p[0], &p[1], &p[2], &p[3]);
                                } else {
                                    RotTransPers4(f->v[0], f->v[1], f->v[2], f->v[3], (s32 *)&p[0], (s32 *)&p[1], (s32 *)&p[2], (s32 *)&p[3], &gGteP, &gGteFlag);
                                }
                                if (!(gGteFlag & -0x2000)) {
                                    side = isLeftOf((SVECTOR *)&w->cursorX, (SVECTOR *)&p[0], (SVECTOR *)&p[1]);
                                    if (side == isLeftOf((SVECTOR *)&w->cursorX, (SVECTOR *)&p[1], (SVECTOR *)&p[2]) && side == isLeftOf((SVECTOR *)&w->cursorX, (SVECTOR *)&p[2], (SVECTOR *)&p[3]) && side == isLeftOf((SVECTOR *)&w->cursorX, (SVECTOR *)&p[3], (SVECTOR *)&p[0])) {
                                        getFaceCenter(f, &c);
                                        dist = distance3D(from, &c);
                                        if (dist < best) {
                                            best = dist;
                                            found = f;
                                        }
                                    }
                                }
                            } else {
                                RotTransPers3(f->v[0], f->v[1], f->v[2], (s32 *)&p[0], (s32 *)&p[1], (s32 *)&p[2], &gGteP, &gGteFlag);
                                if (!(gGteFlag & -0x2000)) {
                                    side = isLeftOf((SVECTOR *)&w->cursorX, (SVECTOR *)&p[0], (SVECTOR *)&p[1]);
                                    if (side == isLeftOf((SVECTOR *)&w->cursorX, (SVECTOR *)&p[1], (SVECTOR *)&p[2]) && side == isLeftOf((SVECTOR *)&w->cursorX, (SVECTOR *)&p[2], (SVECTOR *)&p[0])) {
                                        getFaceCenter(f, &c);
                                        dist = distance3D(from, &c);
                                        if (dist < best) {
                                            best = dist;
                                            found = f;
                                        }
                                    }
                                }
                            }
                        } while (!((f++)->clut & 0x80));
                    }
                }
            }
        } while (k--);
        if (found != NULL) {
            break;
        }
        pos.vx += dir.vx >> 3;
        pos.vy += dir.vy >> 3;
        pos.vz += dir.vz >> 3;
    } while (i--);
    return (s32)found;
}

void setPersonBox(Actor *p) {
    if (p->kind == 6) {
        p->boxX = -175;
        p->boxW = 350;
    } else {
        p->boxX = -150;
        p->boxW = 300;
    }
    p->boxY = -350;
    p->boxH = 700;
}

void playDeathSound(Actor *p) {
    s16 r;

    if ((u16)p->anim.headTex == 0x9240) {
        playSoundAtPos(0x42, p);
    } else {
        r = randRange(2);
        gLastDeathSound = (gLastDeathSound + r + 1) % 7;
        playSoundAtPos(gLastDeathSound + 0x43, p);
    }
}

extern SVECTOR D_800B65F4;
extern SVECTOR D_800B65FC;
extern void *D_801F9ABC;

void func_8004F7DC(SVECTOR *base, SVECTOR *rot) {
    SVECTOR out;
    SVECTOR unused;

    if (gLoadedLevel == 0) {
        transformPointYZX(rot, &D_800B65F4, base, &out);
    } else {
        transformPointYZX(rot, &D_800B65FC, base, &out);
    }
    drawFlatMesh(D_801F9ABC, &out, rot);
}

extern SVECTOR D_800B6604;
extern void *D_801F9A94;

void func_8004F844(SVECTOR *base, SVECTOR *rot) {
    SVECTOR out;
    SVECTOR v = D_800B6604;
    SVECTOR unused;

    transformPointYZX(rot, &v, base, &out);
    drawModel(D_801F9A94, &out, rot, 0);
}

typedef struct {
    SVECTOR pos;
    u8 pad8[0x38];
    s32 timer;
    u8 pad44[0x1C4];
    s16 route;
} CrashedText;

void crashedTextTask(void) {
    CrashedText *p = (CrashedText *)gCurTask->vals;
    s16 pos[2];

    p->pos.vy += 0x20;
    projectPoint(&p->pos, pos);
    pos[1] -= 0x22;
    pos[0] -= 0x1C;
    drawText(pos[0], pos[1], "CRASHED", 2000, 1500, gColorRed, gColorWhite);
    drawNumber(pos[0], pos[1] + 0x20, p->route, 2000, 1500, gColorRed, gColorWhite);
    if (p->timer-- < 0) {
        uncountActor(p);
        removeCurrentTask();
    }
}

void crashedTextTask(void);

void crashedTextInitTask(void) {
    struct Task *t = gCurTask;

    ((CrashedText *)t->vals)->timer = 300;
    if (t->func == gDeadTaskFunc) {
        TRAP();
    } else {
        t->func = crashedTextTask;
    }
}

void nextWaypoint();

s32 checkAlert(void) {
    Actor *d = (Actor *)gCurTask->vals;

    if (gAlertTimer == 0) {
        return;
    }
    if (d->onScreen == 0) {
        return;
    }
    if (((u16)d->alertDelay & 0xF) + 1 != gAlertTimer) {
        return;
    }
    if (d->alertStep == -1) {
        return;
    }
    d->step = d->alertStep;
    d->route = d->alertRoute;
    d->alertStep = -1;
    nextWaypoint(d);
}

void fadeHitFlash(Actor *obj) {
    if (obj->brightness != 0x1000) {
        obj->brightness = stepTowards(obj->brightness, 0x1000, 0x200);
    }
}

s32 takeHit(void) {
    Actor *p = (Actor *)gCurTask->vals;

    if ((u32)gTaskPtrs[2] < 8) {
        return 0;
    }
    if (p->hitDelay != 0) {
        fadeHitFlash(p);
        p->hitDelay--;
        return 0;
    }
    if (p->hit != 0) {
        if (p->hit == 2) {
            p->health -= p->damage;
            if (p->brightness == 0x1000 && p->hitType == 0) {
                p->brightness = 0x1FFF;
            } else {
                fadeHitFlash(p);
            }
            if (p->isPerson != 0) {
                if (p->hitType != 0) {
                    createBloodSpray((SVECTOR *)p, 200, 0x1000);
                    createBloodSpray((SVECTOR *)p, 600, 0x1000);
                } else {
                    createBloodSpray((SVECTOR *)p, 400, 0x200);
                }
            }
            return p->health <= 0;
        }
    }
    fadeHitFlash(p);
    return 0;
}

typedef struct {
    u16 velX;
    u16 velY;
    u16 velZ;
    u16 pad6;
    u16 spinX;
    u16 spinY;
    u16 spinZ;
    u8 padE[0x12];
} AnimStep;

extern AnimStep gAnimSteps[];

void setAnimStep(Actor *p, s16 i) {
    p->vel.vx = gAnimSteps[i].velX;
    p->vel.vy = gAnimSteps[i].velY;
    p->vel.vz = gAnimSteps[i].velZ;
    p->spin.vx = gAnimSteps[i].spinX;
    p->spin.vy = gAnimSteps[i].spinY;
    p->spin.vz = gAnimSteps[i].spinZ;
}

void enemyShotImpact(Actor *p) {
    s16 k = p->shotsLeft;
    s16 a = k * 85;
    s16 b;
    SVECTOR v;
    Player *t;
    SVECTOR **q;
    s16 r;
    s16 u;

    if ((u32)gTaskPtrs[2] >= 8) {
        b = a + 0x400;
        t = (Player *)gTaskPtrs[2]->vals;
        if (k == 1) {
            t->hurt = p->weapon;
        }
        lerpVec3(&gCameraPos, p, b, &v);
        r = randRange(0x100);
        u = v.vx - 0x80;
        r += u;
        v.vx = r;
        r = randRange(0x100);
        u = v.vz - 0x80;
        r += u;
        v.vz = r;
        q = (SVECTOR **)findFloorFace(&v);
        if (q != NULL) {
            getFaceNormal(q[0], q[1], q[2], &gTempPos2);
            createSparks(&v, &gTempPos2, 0);
            createPuffs(&v);
            addBulletHole(&v, q);
            playSoundAtPos(0x2D, p);
            playHitSound((s16)randRange(2) + 0x3A, p);
        }
    }
}

typedef struct {
    char name[0x10];
    s16 speed;
    u8 pad12[6];
} PathSpeed;

typedef struct {
    char name[0xC];
    s16 x;
    s16 y;
    s16 z;
    u8 pad12[2];
} SpinKind;

typedef struct {
    char name[0x10];
    s16 x;
    s16 y;
    s16 z;
    u8 pad16[0xA];
} MoveKind;

extern PathSpeed gPathSpeeds[];
extern SpinKind gSpinKinds[];
extern MoveKind gMoveKinds[];
extern s32 gBonusScores[];
extern s16 D_800B6F98;
typedef struct {
    s16 anim;
    s16 animStep;
    u8 pad4[0xE];
} ScriptAnim;

extern ScriptAnim gScriptAnims[];
extern u16 gRouteRandom;
extern WeaponSlot D_801F7818;
extern s16 gWeaponSlotOwned;
extern s16 D_801F7816;
extern s16 D_801F7806;
extern s16 D_801F7814;
extern s16 gWeaponSlotIds;
extern s16 D_80095F70[];

s16 runRouteOp(ActorRoute *o, s16 a, s16 b) {
    Player *t;
    WeaponSlot *q;
    struct Task *task;
    s32 dist;
    s16 ret = 0;
    s16 k;

    if ((u32)gTaskPtrs[2] < 8) {
        return 1;
    }
    t = (Player *)gTaskPtrs[2]->vals;
    switch (a) {
    case 0x44:
        if (b > 0) {
            t->hurt = b;
        } else {
            if (b == -2) {
                addHeart();
            }
            addHeart();
        }
        o->step++;
        ret = -1;
        break;
    case 0x40:
        o->shootTimer = b;
        o->shootDelay = b;
        o->timerMode = 1;
        o->step++;
        ret = -1;
        break;
    case 0x30:
        o->callRoutes[o->callDepth] = o->route;
        o->callSteps[o->callDepth++] = o->step + 1;
        o->route = b - 1;
        o->step = 0;
        ret = -1;
        break;
    case 0x31:
        if (o->callDepth == 0) {
            o->step++;
            ret = -1;
            break;
        }
        o->callDepth--;
        o->route = o->callRoutes[o->callDepth];
        o->step = o->callSteps[o->callDepth];
        ret = -1;
        break;
    case 0x47:
        k = 0x100 - b;
        gTempPos.vx = gSpawns[k].x;
        gTempPos.vy = gSpawns[k].y + 300;
        gTempPos.vz = gSpawns[k].z;
        gTempPos2.vx = o->pos.vx;
        gTempPos2.vy = o->pos.vy + 300;
        gTempPos2.vz = o->pos.vz;
        fireRocket(&gTempPos2, &gTempPos, -2, NULL);
        o->step++;
        ret = -1;
        break;
    case 0x3A:
        if (b == 2) {
            q = &D_801F7818;
        } else {
            gCurWeapon = b;
            q = gWeaponSlots;
        }
        q->hudX[12] = 0;
        q->reloading = -1;
        q->damage[2] = b;
        q->hudX[11] = 1;
        q->damage[3] = gFireMode;
        o->step++;
        ret = -1;
        break;
    case 0x3B:
        gWeaponSlots[0].hudX[12] = 1;
        gWeaponSlots[0].damage[3] = b;
        gWeaponSlots[0].hudX[11] = 1;
        gWeaponSlots[0].damage[2] = gWeaponSlots[0].weapon;
        o->step++;
        ret = -1;
        break;
    case 0x2D:
        k = b - 1;
        switch (k) {
        case 0:
            ejectActorShell((SVECTOR *)o);
            actorHitPlayer(o);
            break;
        case 1:
            actorThrowGrenade(o);
            break;
        case 2:
            if (o->isPerson != 0) {
                ejectActorShell((SVECTOR *)o);
            }
            actorShoot(o);
            break;
        case 3:
            ejectActorShell((SVECTOR *)o);
            enemyShotImpact(o);
            break;
        case 4:
            actorFireRocket(o);
            break;
        case 5:
            actorFireMissile(o);
            break;
        }
        o->step++;
        ret = -1;
        break;
    case 0x2C:
        o->eventOps[b - 1] = (u16)((RouteSteps *)gRoutes)[o->route].op[o->step + 1];
        o->eventArgs[b - 1] = (u16)((RouteSteps *)gRoutes)[o->route].arg[o->step + 1];
        o->step += 2;
        ret = -1;
        break;
    case 0x2:
        o->opArg = b & 0xF;
        o->isModel = 0;
        break;
    case 0x38:
        o->waitPath = -1;
        o->step++;
        ret = -1;
        break;
    case 0x36:
        o->waitPath = D_800B6F98;
        o->step++;
        ret = -1;
        break;
    case 0x0:
    case 0xF:
        o->state = 2;
        break;
    case 0x27:
        playActorSound(b, gCurTask);
        o->step++;
        ret = -1;
        break;
    case 0x29:
        o->weapon = b;
        o->step++;
        ret = -1;
        break;
    case 0xE:
        o->hitStep = b - 1;
        o->hitRoute = o->route;
        o->step++;
        ret = -1;
        break;
    case 0x34:
        gAlertTimer = 0x12;
        o->alertStep = -1;
        o->step++;
        ret = -1;
        break;
    case 0x33:
        o->alertStep = b - 1;
        o->alertRoute = o->route;
        o->step++;
        ret = -1;
        break;
    case 0x3:
        o->texSet = b;
        o->step++;
        ret = -1;
        break;
    case 0x23:
        showBonusText(b - 1);
        o->step++;
        ret = -1;
        break;
    case 0xC:
        initPathFollow(o->pathPos, &o->pathOfs);
        getModelBox((Actor *)o);
        o->timer = 0;
        o->pathSpeed = gPathSpeeds[b - 1].speed;
        break;
    case 0x22:
        o->pathTurn = (s16)((o->rot.vy - gCameraPaths[o->pathId].rots[0].vy) << 4) >> 4;
        o->isPerson = 0xFF;
        initPathFollow(o->pathPos, &o->pathOfs);
        o->timer = 0;
        o->pathSpeed = gPathSpeeds[b - 1].speed;
        break;
    case 0x3E:
        o->unk8 = -1;
        o->step++;
        ret = -1;
        break;
    case 0x48:
        o->parent = 0;
        o->parentId = -1;
        o->step++;
        ret = -1;
        break;
    case 0x3D:
        task = (struct Task *)createActor((SpawnPoint *)o, o->rot.vy, b, o->waitPath, o->spawnId);
        if (task != NULL) {
            ActorRoute *e = (ActorRoute *)task->vals;

            e->parent = gCurTask;
            e->parentId = gCurTask->id;
        }
        o->step++;
        ret = -1;
        break;
    case 0x3F:
        o->limbWidth = b;
        o->step++;
        ret = -1;
        break;
    case 0x41:
        k = 0x100 - b;
        createActor(&gSpawns[k], -gSpawns[k].angle, gSpawns[k].route, o->waitPath, k);
        o->step++;
        ret = -1;
        break;
    case 0xD:
        createActor((SpawnPoint *)o, o->rot.vy, b, o->waitPath, o->spawnId);
        o->step++;
        ret = -1;
        break;
    case 0x24:
        o->ofs.vx = (b - 1) * 10;
        o->step++;
        ret = -1;
        break;
    case 0x25:
        o->ofs.vy = (b - 1) * 10;
        o->step++;
        ret = -1;
        break;
    case 0x26:
        o->ofs.vz = (b - 1) * 10;
        o->step++;
        ret = -1;
        break;
    case 0x7:
        o->pathId = b - 1;
        evalPath(&gCameraPaths[b - 1], 0, 1, &o->unk70, &gTempPos);
        o->pathOfs.vx = o->pos.vx - gCameraPaths[o->pathId].v[0].vx;
        o->pathOfs.vy = o->pos.vy - gCameraPaths[o->pathId].v[0].vy;
        o->pathOfs.vz = o->pos.vz - gCameraPaths[o->pathId].v[0].vz;
        o->step++;
        ret = -1;
        break;
    case 0x2F:
        getModelBox((Actor *)o);
        break;
    case 0x2E:
        o->pathId = b - 1;
        evalPath(&gCameraPaths[b - 1], 0, 1, &o->unk70, &gTempPos);
        o->pathOfs.vx = 0;
        o->pathOfs.vy = 0;
        o->pathOfs.vz = 0;
        getModelBox((Actor *)o);
        o->step++;
        ret = -1;
        break;
    case 0x5:
        if (b == 1) {
            o->vel.vx = randRange(0x40) - 0x20;
            o->vel.vy = randRange(0x40) - 0x20;
            o->vel.vz = randRange(0x40) - 0x20;
        } else {
            o->vel.vx = gMoveKinds[b - 1].x;
            o->vel.vy = gMoveKinds[b - 1].y;
            o->vel.vz = gMoveKinds[b - 1].z;
        }
        o->step++;
        ret = -1;
        break;
    case 0x1F:
        k = b - 1;
        switch (k) {
        case 13:
            o->drawExtra = 0xFF;
            break;
        case 11:
            o->noDraw = 0xFF;
            break;
        case 0:
            o->gunHand = 1;
            break;
        case 8:
            o->gunHand = 0;
            break;
        case 6:
            o->marked = 1;
            break;
        case 7:
            o->aiming = -1;
            if (o->timerMode == 0) {
                o->shootTimer = 0;
            }
            break;
        case 1:
            o->unk284 = 0xFF;
            break;
        case 2:
            o->faceCamera = 1;
            break;
        case 10:
            o->faceCamera = 2;
            break;
        case 3:
            o->unk285 = 0xFF;
            break;
        case 4:
            o->kind = 5;
            gInnocentTotal++;
            break;
        case 5:
            o->kind = 6;
            gEnemyTotal++;
            break;
        case 9:
            o->keepOffscreen = 0;
            break;
        }
        o->step++;
        ret = -1;
        break;
    case 0x20:
        k = b - 1;
        switch (k) {
        case 13:
            o->drawExtra = 0;
            break;
        case 11:
            o->noDraw = 0;
            break;
        case 0:
        case 8:
            o->gunHand = 0;
            break;
        case 7:
            o->aiming = 0;
            o->unk220 = -1;
            break;
        case 6:
            o->marked = 0;
            break;
        case 1:
            o->unk284 = 0;
            break;
        case 2:
        case 10:
            o->faceCamera = 0;
            break;
        case 3:
            o->unk285 = 0;
            break;
        case 9:
            o->keepOffscreen = 0xFF;
            break;
        }
        o->step++;
        ret = -1;
        break;
    case 0x1E:
        o->fallSpeed = b * 2;
        o->isPerson = 0xFF;
        setPersonBox((Actor *)o);
        setAnim(o->anim, D_80095F70[0], 0, 0x52, 4);
        o->eventDone = 0;
        break;
    case 0x4:
        getModelBox((Actor *)o);
        if (o->fallSpeed > 0) {
            o->fallSpeed = randRange(0x40) + b * 8;
        } else {
            o->fallSpeed = b * 8;
        }
        break;
    case 0x28:
        setAnimLook(o->anim, b - 1);
        o->step++;
        ret = -1;
        break;
    case 0x1:
        createPickup(o, b - 1);
        o->step++;
        ret = -1;
        break;
    case 0x1D:
        o->shotsLeft = b;
        o->shots = b;
        o->step++;
        ret = -1;
        break;
    case 0x39:
        if (gLoadedLevel == 7) {
            o->unk281 = 2;
        }
        o->step++;
        ret = -1;
        break;
    case 0x6:
        o->route = b - 1;
        o->step = 0;
        ret = -1;
        break;
    case 0x21:
        if (b == 1) {
            o->spin.vx = randRange(0x100) - 0x80;
            o->spin.vy = randRange(0x100) - 0x80;
            o->spin.vz = randRange(0x100) - 0x80;
        } else {
            o->spin.vx = gSpinKinds[b - 1].x;
            o->spin.vy = gSpinKinds[b - 1].y;
            o->spin.vz = gSpinKinds[b - 1].z;
        }
        o->step++;
        ret = -1;
        break;
    case 0xA:
        gScriptFlags[b] = 0xFF;
        o->step++;
        ret = -1;
        break;
    case 0x8:
        ret = -1;
        if (gScriptFlags[b] != 0) {
            o->step++;
        } else {
            o->step += 2;
        }
        break;
    case 0x14:
        ret = -1;
        if (o->counters[b] != 0) {
            o->step++;
        } else {
            o->step += 2;
        }
        break;
    case 0x9:
        ret = -1;
        if (gScriptFlags[b] != 0) {
            o->step += 2;
        } else {
            o->step++;
        }
        break;
    case 0xB:
        o->step = b - 1;
        ret = -1;
        break;
    case 0x46:
        o->nearDist = b * 100;
        o->step++;
        ret = -1;
        break;
    case 0x45:
        if (distanceXZ((Point3 *)o, (Point3 *)&gCameraPos) > o->nearDist) {
            o->step = b - 1;
        } else {
            o->step++;
        }
        ret = -1;
        break;
    case 0x13:
        o->counters[b]--;
        o->step++;
        ret = -1;
        break;
    case 0x12:
        o->counters[b] = o->counterInit;
        o->step++;
        ret = -1;
        break;
    case 0x11:
        o->counterInit = b;
        o->step++;
        ret = -1;
        break;
    case 0x16:
        o->model = b;
        o->step++;
        ret = -1;
        break;
    case 0x15:
        gTempPos.vx = o->pos.vx + o->ofs.vx;
        gTempPos.vy = o->pos.vy + o->ofs.vy;
        gTempPos.vz = o->pos.vz + o->ofs.vz;
        dist = distanceXZ((Point3 *)&gTempPos, (Point3 *)&gCameraPos);
        switch (b - 1) {
        case 0:
            if (dist > 1500) {
                createFireball(&gTempPos);
            }
            break;
        case 1:
            createSmokeWisps((Point3 *)&gTempPos);
            break;
        case 2:
            if (dist > 1500) {
                createSmokeColumn(&gTempPos);
            }
            break;
        case 3:
            if (o->model == -1) {
                o->step++;
            } else {
                explodeModel(&gTempPos, &o->rot, o->model, 0, randRange(0x20), 0);
            }
            break;
        case 4:
            createSnow(&gTempPos);
            break;
        case 5:
            createBlastCloud((Point3 *)&gTempPos, -1);
            break;
        case 6:
            if (dist > 1500) {
                createExplosion(&gTempPos);
            }
            break;
        case 7:
            if (dist > 1500) {
                createBlastCloud((Point3 *)&gTempPos, 0);
            }
            break;
        case 8:
            createFaceDamage(&gTempPos);
            break;
        case 9:
            createSmokeRing(&gTempPos);
            break;
        case 10:
            createBlastRing(&gTempPos);
            break;
        case 11:
            break;
        }
        o->step++;
        ret = -1;
        break;
    case 0x17:
        o->isPerson = 0xFF;
        o->shotsLeft = o->shots;
        setPersonBox((Actor *)o);
        changeAnim((Anim *)o->anim, gScriptAnims[b - 1].anim, 0, 0x52, 0x10);
        setAnimStep((Actor *)o, gScriptAnims[b - 1].animStep);
        o->step++;
        ret = -1;
        break;
    case 0x35:
        gRouteRandom = randRange(b);
        break;
    case 0x19:
        o->isPerson = 0xFF;
        o->shotsLeft = o->shots;
        setPersonBox((Actor *)o);
        changeAnim((Anim *)o->anim, gScriptAnims[b - 1].anim, 0, 0x52, 8);
        setAnimStep((Actor *)o, gScriptAnims[b - 1].animStep);
        gRouteRandom = 1;
        break;
    case 0x2A:
        if (b == 1 && o->counted == 0) {
            gActorCount++;
            o->counted = 0xFF;
        }
        if (b == 2 && o->counted != 0) {
            gActorCount--;
            o->counted = 0;
        }
        o->step++;
        ret = -1;
        break;
    case 0x1A:
        addPendingScore(gBonusScores[b - 1]);
        o->step++;
        ret = -1;
        break;
    case 0x1B:
        o->health = b;
        o->step++;
        ret = -1;
        break;
    case 0x1C:
        o->animSpeed = b;
        o->step++;
        ret = -1;
        break;
    }
    return ret;
}

INCLUDE_RODATA("asm/dh2/nonmatchings/game_46C30", D_800886B4);

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 time;
} RouteOpParam;

extern u16 gRouteRandom;
extern RouteOpParam gRouteOps[];

void nextWaypoint() {
    ActorRoute *o;
    s16 i;
    s16 r;
    s16 x;

    o = (ActorRoute *)gCurTask->vals;
    i = 0;
    if (gTaskPtrs[2] == NULL) {
        return;
    }
    do {
        if (++i > 32) {
            return;
        }
        o->op = (u16)((RouteSteps *)gRoutes)[o->route].op[o->step];
        x = (u16)((RouteSteps *)gRoutes)[o->route].arg[o->step];
        gRouteRandom = x;
        r = runRouteOp(o, o->op, x);
        o->stepTime = gRouteRandom;
    } while (r);
    o->opArg = gRouteRandom;
    o->timer = 0;
    o->opTime = gRouteOps[o->op].time;
    o->unk212 = gRouteOps[o->op].unk0;
    o->unk214 = gRouteOps[o->op].unk2;
    o->eventDone = 0;
    o->unk263 = 0;
    o->unk264 = 0;
    if (o->opTime == 0) {
        o->opTime = 1;
    }
}

typedef struct {
    u8 unk0;
    u8 unk1;
} AimLine;

/* Actor as some functions read it: field types differ from Actor. */
typedef struct {
    SVECTOR pos;
    s32 unk8;
    s32 magic;
    u8 hit;
    u8 pad11[1];
    u8 hitType;
    u8 pad13[0x11];
    SVECTOR center;
    u8 pad2C[8];
    SVECTOR rot;
    u8 pad3C[2];
    u8 isModel;
    u8 isPerson;
    s32 timer;
    s16 floor;
    u8 pad46[0x162];
    u8 anim[2];
    u16 animId;
    u8 pad1AC[2];
    s16 animSpeed;
    u8 pad1B0[4];
    u32 animTime;
    u8 pad1B8[0x1B];
    u8 bodyType;
    u8 pad1D4[0x18];
    SVECTOR vel;
    s32 aiming;
    u8 pad1F8[0x10];
    s16 route;
    s16 step;
    u8 pad20C[2];
    s16 op;
    u8 pad210[6];
    s16 state;
    u8 pad218[0xE];
    s16 waitPath;
    s16 fallSpeed;
    u8 pad22A[2];
    s16 threatZoom;
    u8 pad22E[2];
    s16 poolMade;
    u8 pad232[0x10];
    s16 spawnId;
    u8 pad244[0xA];
    s16 onScreen;
    s16 unk250;
    u8 pad252[0x10];
    u8 eventDone;
    u8 pad263[0x1C];
    u8 visibility;
    u8 pad280[2];
    u8 faceCamera;
    u8 pad283[3];
    u8 kind;
    u8 pad287[1];
    u8 marked;
    u8 gunHand;
    u8 unk28A;
    u8 drawShadow;
    u16 shootTimer;
    u16 shootDelay;
    u8 timerMode;
    u8 pad291[9];
    s16 lifeTime;
    u8 pad29C[2];
    s16 brightness;
} ActorCorpse;

extern s16 gCurAnimId;
extern SVECTOR D_800B6614;
extern SVECTOR D_800B661C;
void createBloodSpray();
void createBloodPool();

void corpseTask(void) {
    ActorCorpse *p = (ActorCorpse *)gCurTask->vals;
    SVECTOR a = D_800B6614;
    SVECTOR b = D_800B661C;
    VECTOR out;
    u16 visible = 0xFFFF;
    u16 n;
    s32 *e;

    if (p->magic != 0x12345678) {
        uncountActor(p);
        removeCurrentTask();
        return;
    }
    if (((AimLine *)&gDebugView)->unk0) {
        if (gFrameCount & 0x40) {
            drawPointNumberColor(&p->pos, 0x100 - p->spawnId, gColorWhite);
        } else {
            drawPointNumberColor(&p->pos, p->route, gColorRed);
        }
    }
    if (p->animId >= 0x58) {
        gCurAnimId = p->animId;
        uncountActor(p);
        removeCurrentTask();
        return;
    }
    if (p->lifeTime != 0) {
        if (p->lifeTime < 0 || p->lifeTime > 130) {
            removeCurrentTask();
            return;
        }
        p->lifeTime--;
        if (p->lifeTime < 20 && (p->lifeTime & 1)) {
            visible = 0;
        }
        if (p->lifeTime == 0) {
            removeCurrentTask();
            return;
        }
    }
    rotMatrixXYZ(&p->rot, &gTempMatrix);
    ApplyMatrix(&gTempMatrix, &p->vel, &out);
    p->pos.vx += gFrameStep * out.vx;
    p->pos.vy += gFrameStep * out.vy;
    p->pos.vz += gFrameStep * out.vz;
    if (p->unk250 == 0) {
        p->timer -= gFrameStep;
        if (p->timer-- < 0) {
            p->timer = 120;
            transformPoint(&p->rot, &b, &p->pos, &gTempPos);
            createBloodSpray(&gTempPos, 200, 0x200);
            e = (s32 *)gAnims[p->animId].p;
            n = (randRange(140) * *e >> 12) + (*e * 3000 >> 12);
            if (n < p->animTime && n != 0) {
                setAnim(&p->anim, 0x42, n, 0x52, 1);
            }
        }
    }
    if (p->pos.vy > p->floor) {
        p->pos.vy += p->fallSpeed * gFrameStep;
        p->fallSpeed -= gFrameStep * 2;
        if (p->poolMade != 0) {
            p->rot.vz = (p->pos.vy - p->floor) * 2;
        }
        if (p->drawShadow != 0) {
            if (visible) {
                p->visibility = drawCharacter(p, &p->rot, p->brightness, p->pos.vy - p->floor + 1, p->anim);
            } else {
                p->visibility = 6;
            }
        } else {
            if (visible) {
                p->visibility = drawCharacter(p, &p->rot, p->brightness, 0, p->anim);
            } else {
                p->visibility = 6;
            }
        }
    } else {
        p->fallSpeed = abs(p->fallSpeed) >> 2;
        if (p->fallSpeed < 8) {
            p->fallSpeed = 0;
        }
        p->rot.vz = 0;
        p->pos.vy = p->floor;
        if (p->poolMade == 0) {
            transformPoint(&p->rot, &a, &p->pos, &gTempPos);
            createBloodPool(&gTempPos);
            p->poolMade = -1;
        }
        if (visible) {
            p->visibility = drawCharacter(p, &p->rot, p->brightness, p->drawShadow, p->anim);
        } else {
            p->visibility = 6;
        }
    }
    if (p->visibility < 4) {
        removeCurrentTask();
        return;
    }
    if ((s16)takeHit()) {
        p->hit = 0;
        if (p->bodyType == 5) {
            createBloodSpray(p, 200, 0x1000);
            createBloodSpray(p, 200, 0x1000);
        }
        e = (s32 *)gAnims[p->animId].p;
        n = (randRange(200) * *e >> 12) + (*e * 2000 >> 12);
        if (n < p->animTime && n != 0) {
            setAnim(&p->anim, 0x42, n, 0x52, 1);
        }
        p->unk250 = 1;
        if (p->pos.vy == p->floor) {
            if (p->hitType != 0) {
                p->fallSpeed = randRange(10) + 0x30;
                p->pos.vy++;
                transformPoint(&p->rot, &b, &p->pos, &gTempPos);
                createBloodSpray(&gTempPos, 200, 0x1000);
            } else {
                p->fallSpeed = randRange(15);
                p->pos.vy++;
                transformPoint(&p->rot, &b, &p->pos, &gTempPos);
                createBloodSpray(&gTempPos, 200, 0x800);
            }
        }
    }
    if ((s16)advanceAnim((Anim *)p->anim)) {
        p->drawShadow = 0;
    }
    p->vel.vz = stepTowards(p->vel.vz, 0, gFrameStep * 2);
}

INCLUDE_SDATA("asm/dh2/nonmatchings/game_46C30", D_800B6614);

INCLUDE_SDATA("asm/dh2/nonmatchings/game_46C30", D_800B661C);

extern void playDeathSound(Actor *p);
extern void dropModel(SVECTOR *pos, s16 id);
void corpseTask(void);

void killActor(void) {
    Actor *p = (Actor *)gCurTask->vals;

    if (gSaveData->gore > 0xC00 && p->hitType == 0xFF && (s16)randRange(8) == 0) {
        p->anim.bodyType = 6;
    }
    if (p->isPerson != 0xFF) {
        removeCurrentTask();
        return;
    }
    playDeathSound(p);
    if (p->kind == 6) {
        gEnemiesKilled++;
    } else {
        gInnocentsKilled++;
    }
    if (p->gunHand != 0xFF) {
        dropModel(p, p->model);
    }
    if (p->stepTime > 0) {
        gTempPos.vx = p->pos.vx;
        gTempPos.vy = p->pos.vy;
        gTempPos.vz = p->pos.vz;
        findFloorFace(&gTempPos);
        p->arc = gTempPos.vy;
    } else {
        p->arc = p->pos.vy + p->stepTime * 10;
    }
    if (p->hitType != 0) {
        p->arcSpeed = randRange(10) + 0x30;
        p->pos.vy++;
    }
    p->isPerson = 0;
    p->arcSpeed = 0;
    setAnim(&p->anim, gFallAnims[gFallAnim & 7], 0, 0x52, 4);
    p->timer = 200;
    p->health = 1;
    p->poolMade = 0;
    p->unk220 = 0;
    p->waitPath = 0;
    gFallAnim++;
    p->anim.unk15 = 0xFF;
    p->anim.flags = 1;
    p->alertDelay = randRange(5);
    p->spin.vx = 0;
    p->spin.vy = 0;
    p->spin.vz = 0;
    p->vel.vx = 0;
    p->vel.vy = 0;
    p->vel.vz = -20;
    p->boxY = -100;
    p->boxH = 100;
    p->parent = 0;
    p->parentId = -1;
    if (gSaveData->gore != 0) {
        p->lifeTime = 120;
    } else {
        p->lifeTime = 40;
    }
    if (gCurTask->func == gDeadTaskFunc) {
        TRAP();
    } else {
        gCurTask->func = corpseTask;
    }
    corpseTask();
}

void explodeActor(void) {
    Actor *p = (Actor *)gCurTask->vals;

    if (p->isPerson == 0xFF) {
        playDeathSound(p);
        if (p->kind == 6) {
            gEnemiesKilled++;
        } else {
            gInnocentsKilled++;
        }
        if (p->gunHand != 0xFF) {
            dropModel(p, p->model);
        }
        createBloodSpray((SVECTOR *)p, 200, 0x1000);
        createBloodSpray((SVECTOR *)p, 600, 0x1000);
    }
    removeCurrentTask();
}

void startCorpse(void) {
    Actor *p = (Actor *)gCurTask->vals;

    playDeathSound(p);
    gTempPos.vx = p->pos.vx;
    gTempPos.vy = p->pos.vy;
    gTempPos.vz = p->pos.vz;
    findFloorFace(&gTempPos);
    p->arc = gTempPos.vy;
    p->isPerson = 0;
    setAnim(&p->anim, gFallAnims[gFallAnim & 7], 0, 0x52, 4);
    p->timer = 200;
    p->health = 1;
    p->poolMade = 0;
    p->unk220 = 0;
    p->waitPath = 0;
    gFallAnim++;
    p->anim.flags = 1;
    p->alertDelay = randRange(5);
    p->spin.vx = 0;
    p->spin.vy = 0;
    p->spin.vz = 0;
    p->vel.vx = 0;
    p->vel.vy = 0;
    p->vel.vz = 0;
    p->boxY = -150;
    p->boxH = 150;
    p->parent = 0;
    p->parentId = -1;
    if (gSaveData->gore != 0) {
        p->lifeTime = 120;
    } else {
        p->lifeTime = 40;
    }
    if (p->kind == 6) {
        gEnemiesKilled++;
    } else {
        gInnocentsKilled++;
    }
    if (gCurTask->func == gDeadTaskFunc) {
        TRAP();
    } else {
        gCurTask->func = corpseTask;
    }
    corpseTask();
}

void updateStepTimer(Actor *p) {
    p->timer++;
    if (p->opTime < p->timer) {
        if (--p->stepTime != 0) {
            p->timer = 0;
        } else {
            p->step++;
            nextWaypoint(p);
        }
    }
}

typedef struct HeldGunFace {
    SVECTOR *v[4];
    u16 tex;
    u16 flags;
    void (*draw)(struct HeldGunFace *f);
    s32 unk18;
} HeldGunFace;

extern VECTOR gHandPos2;
extern VECTOR gHandPos1;
extern VECTOR gElbowPos;

void drawHeldGun(Actor *o) {
    MATRIX unused[2];
    SVECTOR r2;
    SVECTOR r;
    HeldGunFace *f;
    u8 *m;

    lookAtAngles32(&gHandPos1, &gElbowPos, &r);
    r.vy -= gCameraRot.vy;
    lookAtAngles32(&gZeroVec32, &gHandPos1, &r2);
    r2.vz = 0;
    r2.vy -= gCameraRot.vy;
    r2.vx += gCameraRot.vx;
    if (o->aiming != 0 && (u16)o->shootTimer < 60) {
        o->aimAngle = stepAngleTowards(o->aimAngle, (s16)-angleXZ((Point3 *)&((SVECTOR *)gJoints)[6], (Point3 *)&((SVECTOR *)gJoints)[7]), 0x40);
        r.vy = r2.vy;
        r.vx = r2.vx;
    }
    rotMatrixYZX(&r, &gTempMatrix);
    MulMatrix2(&gViewMatrix, &gTempMatrix);
    SetRotMatrix(&gTempMatrix);
    TransMatrix(&gTempMatrix, &gHandPos1);
    SetTransMatrix(&gTempMatrix);
    RotTrans((SVECTOR *)&gZeroVec, &gTempVec2, &gGteP);
    if (gTempVec2.vz < 0x200) {
        return;
    }
    if (gTempVec2.vz > 0x4000) {
        return;
    }
    if (o->model != -1) {
        m = (u8 *)gModels[o->model];
        if (m != NULL) {
            for (f = (HeldGunFace *)(m + 8); f->draw != NULL; f++) {
                f->draw(f);
            }
        }
    }
}

extern VECTOR D_800886B4;

void drawHeldGunTwoHanded(Actor *o) {
    MATRIX unused[2];
    VECTOR tmp;
    HeldGunFace *f;
    u8 *m;

    tmp = D_800886B4;
    if (o->aiming != 0 && (u16)o->shootTimer < 60) {
        o->aimAngle = stepAngleTowards(o->aimAngle, (s16)-angleXZ((Point3 *)&((SVECTOR *)gJoints)[7], (Point3 *)&((SVECTOR *)gJoints)[11]), 0x20);
    }
    lookAtAngles32(&gHandPos2, &gHandPos1, &gTempPos);
    gTempPos.vy -= gCameraRotY;
    rotMatrixYZX(&gTempPos, &gTempMatrix);
    MulMatrix2(&gViewMatrix, &gTempMatrix);
    SetRotMatrix(&gTempMatrix);
    TransMatrix(&gTempMatrix, &gHandPos1);
    SetTransMatrix(&gTempMatrix);
    RotTrans((SVECTOR *)&gZeroVec, &gTempVec2, &gGteP);
    if (gTempVec2.vz < 0x200) {
        return;
    }
    if (gTempVec2.vz > 0x4000) {
        return;
    }
    if (o->model != -1) {
        m = (u8 *)gModels[o->model];
        if (m != NULL) {
            for (f = (HeldGunFace *)(m + 8); f->draw != NULL; f++) {
                f->draw(f);
            }
        }
    }
}

void setRandomSpin(Actor *obj) {
    obj->spin.vx = randRange(0x80) - 0x40;
    obj->spin.vy = randRange(0x80) - 0x40;
    obj->spin.vz = randRange(0x80) - 0x40;
}

int abs(int);

extern void updateModelBox(void *o);
void createBlastRing(SVECTOR *pos);
void createActorShell(SVECTOR *pos);

void droppedModelTask(void) {
    Actor *d = (Actor *)gCurTask->vals;
    s16 i;

    updateModelBox(d);
    drawModel((void *)gModels[d->model], &d->pos, &d->rot, -1);
    d->rot.vx += d->spin.vx * gFrameStep;
    d->rot.vy += d->spin.vy * gFrameStep;
    d->rot.vz += d->spin.vz * gFrameStep;
    d->pos.vx += d->vel.vx * gFrameStep;
    d->pos.vy += d->vel.vy * gFrameStep;
    d->pos.vz += d->vel.vz * gFrameStep;
    d->vel.vy -= gFrameStep * 2;
    gTempPos.vx = d->pos.vx;
    gTempPos.vy = d->pos.vy;
    gTempPos.vz = d->pos.vz;
    findFloorFace(&gTempPos);
    if (d->pos.vy < gTempPos.vy) {
        d->pos.vy = gTempPos.vy;
        d->vel.vy = abs(d->vel.vy) / 2;
        setRandomSpin(d);
        if (d->vel.vy < 0x10) {
            removeCurrentTask();
            return;
        }
    }
    if (d->hit == 2) {
        setRandomSpin(d);
        addPendingScore(d->spawnId * 1000);
        d->spawnId <<= 1;
        if (d->spawnId == 0x40) {
            createBlastRing(&d->pos);
            removeCurrentTask();
            return;
        }
        d->vel.vx = 0;
        d->vel.vy = randRange(8) + 0x10;
        d->vel.vz = 0;
        i = 1;
        do {
            gTempPos.vx = randRange(0x1000);
            gTempPos.vy = randRange(0x1000);
            gTempPos.vz = randRange(0x1000);
            createSparks(&d->pos, &gTempPos, 0);
        } while (i--);
        createActorShell(&d->pos);
        d->hit = 0;
    }
}

void droppedModelTask();

void dropModel(SVECTOR *pos, s16 id) {
    struct Task *t;
    Actor *o;
    VECTOR v;

    if (id != -1 && gModels[id] != 0) {
        t = (struct Task *)createTask(droppedModelTask, 0x10, 0x2A0);
        if (t != NULL) {
            o = (Actor *)t->vals;
            rotMatrixYZX(&gModelRot, &gTempMatrix);
            ApplyMatrix(&gTempMatrix, &gJoints->handPos, &v);
            o->hit = 0;
            o->pos.vx = v.vx + pos->vx;
            o->pos.vy = v.vy + pos->vy;
            o->pos.vz = v.vz + pos->vz;
            o->rot.vx = randRange(0x1000);
            o->rot.vy = randRange(0x1000);
            o->rot.vz = randRange(0x1000);
            setRandomSpin(o);
            o->vel.vx = randRange(0x20) - 0x10;
            o->vel.vy = randRange(8) + 0x10;
            o->vel.vz = randRange(0x20) - 0x10;
            o->isPerson = 0;
            o->isModel = 0;
            o->model = id;
            o->spawnId = 1;
            getModelBox(o);
        }
    }
}

int abs(int);
void nextWaypoint();
void func_8004F7DC(SVECTOR *base, SVECTOR *rot);

void fallOp(Actor *o) {
    SVECTOR v;
    s16 h;
    s32 k;

    o->isModel = 0xFF;
    o->pos.vy += o->arcSpeed;
    if (o->arcSpeed >= -0x7F) {
        o->arcSpeed -= gFrameStep * 6;
    }
    o->pos.vx += o->vel.vx;
    o->rot.vx += o->spin.vx;
    o->rot.vy += o->spin.vy;
    o->rot.vz += o->spin.vz;
    o->pos.vz += o->vel.vz;
    gTempPos.vx = o->pos.vx;
    gTempPos.vy = o->pos.vy;
    gTempPos.vz = o->pos.vz;
    if (findFloorFace(&gTempPos) == NULL) {
        gTempPos.vy = -0x800;
    }
    if (o->model != -1 && gModels[o->model] != 0) {
        v.vx = o->pos.vx;
        v.vy = o->pos.vy;
        v.vz = o->pos.vz;
        h = (gSinTable[o->rot.vz & 0x7FF] * (o->box.vx - 0x32) >> 12) + (gSinTable[o->rot.vx & 0x7FF] * (o->box.vz - 0x32) >> 12);
        if (o->pos.vy < gTempPos.vy + h) {
            if (h < 0x80) {
                playImpactSound(0x4B, o);
                o->pos.vy = gTempPos.vy;
                o->pos.vy = v.vy;
                o->step++;
                nextWaypoint();
            } else {
                if (o->arcSpeed < -0x20) {
                    playImpactSound(0x4B, o);
                }
                o->arcSpeed = abs(o->arcSpeed) / 2;
                o->pos.vy = gTempPos.vy + h / 2;
                if (o->rot.vz > 0) {
                    o->spin.vz = -abs(o->spin.vz) / 2;
                } else {
                    o->spin.vz = abs(o->spin.vz) / 2;
                }
                if (o->rot.vx > 0) {
                    o->spin.vx = -abs(o->spin.vx) / 2;
                } else {
                    o->spin.vx = abs(o->spin.vx) / 2;
                }
                o->spin.vy /= 2;
                o->rot.vz = stepAngleTowards(o->rot.vz, 0, 0x40);
                o->rot.vx = stepAngleTowards(o->rot.vx, 0, 0x40);
            }
        }
        if (o->noDraw != 0) {
            getModelVisibility(gModels[o->model], &v, &o->rot, -1);
        } else {
            if (o->drawExtra != 0) {
                func_8004F7DC(&v, &o->rot);
            }
            drawModel((void *)gModels[o->model], &v, &o->rot, -1);
        }
    }
}

typedef struct {
    u8 pad0[0x12];
    u16 unk12;
    u16 unk14;
    u16 unk16;
} JumpTimes;

extern s16 D_80095F70[];

void turnToCamera();
void uncountActor();

void jumpOp(ActorCorpse *p) {
    SVECTOR v;
    JumpTimes *e;
    s16 r;

    if (gTaskPtrs[1] == NULL) {
        return;
    }
    v.vx = p->pos.vx;
    v.vy = p->pos.vy;
    v.vz = p->pos.vz;
    findFloorFace(&v);
    p->isModel = 0;
    if (p->eventDone != 1) {
        r = drawCharacter(p, &p->rot, p->brightness, p->drawShadow, p->anim);
    } else if (p->drawShadow != 0) {
        r = drawCharacter(p, &p->rot, p->brightness, p->pos.vy - v.vy + 1, p->anim);
    } else {
        r = drawCharacter(p, &p->rot, p->brightness, 0, p->anim);
    }
    if (r >= 4) {
        if (p->gunHand == 1) {
            drawHeldGun((Actor *)p);
        }
        if (p->gunHand == 0) {
            drawHeldGunTwoHanded((Actor *)p);
        }
    }
    if (p->faceCamera != 0) {
        turnToCamera(p);
    }
    e = (JumpTimes *)gAnims[p->animId].p;
    switch (p->eventDone) {
    case 0:
        if (e->unk12 < p->animTime) {
            p->eventDone = 1;
        }
        break;
    case 1:
        p->pos.vy += p->fallSpeed * gFrameStep;
        p->fallSpeed -= gFrameStep * 2;
        if (p->animTime >= e->unk14) {
            p->animSpeed = 20;
        }
        if (p->animTime >= e->unk16) {
            p->animTime = e->unk16;
        }
        if (v.vy >= p->pos.vy) {
            playSoundAtPos(0x4A, p);
            p->pos.vy = v.vy;
            p->eventDone = 2;
            p->vel.vx = 0;
            p->vel.vy = 0;
            p->vel.vz = 0;
            setAnim(p->anim, D_80095F70[0], e->unk16, 0xF6, 3);
        }
        break;
    }
    moveActor(p);
    if (advanceAnim((Anim *)p->anim)) {
        p->step++;
        nextWaypoint();
    }
    if ((s16)takeHit()) {
        addPendingScore(1000);
        p->hit = 0;
        uncountActor(p);
        startCorpse();
    }
}

void actorThrowGrenade(Actor *p) {
    rotMatrixXYZ(&gModelRot, &gTempMatrix);
    ApplyMatrix(&gTempMatrix, &gJoints->handPos, &gTempVec2);
    gTempPos2.vx = gTempVec2.vx + p->pos.vx;
    gTempPos2.vy = gTempVec2.vy + p->pos.vy;
    gTempPos2.vz = gTempVec2.vz + p->pos.vz;
    createEnemyMissile(&gTempPos2, p->weapon, 0, gCurTask);
}

void actorFireMissile(Actor *p) {
    rotMatrixXYZ(&gModelRot, &gTempMatrix);
    ApplyMatrix(&gTempMatrix, &gJoints->handPos, &gTempVec2);
    gTempPos2.vx = gTempVec2.vx + p->pos.vx;
    gTempPos2.vy = gTempVec2.vy + p->pos.vy;
    gTempPos2.vz = gTempVec2.vz + p->pos.vz;
    createEnemyMissile(&gTempPos2, p->weapon, 1, gCurTask);
}

s32 fireRocket(SVECTOR *a, SVECTOR *b, s32 c, struct Task *d);

void actorFireRocket(Actor *o) {
    if (o->isPerson != 0) {
        rotMatrixXYZ(&gModelRot, &gTempMatrix);
        ApplyMatrix(&gTempMatrix, &gJoints->handPos, &gTempVec2);
        gTempPos2.vx = gTempVec2.vx + o->pos.vx;
        gTempPos2.vy = gTempVec2.vy + o->pos.vy;
        gTempPos2.vz = gTempVec2.vz + o->pos.vz;
    } else {
        transformPoint(&o->rot, &o->ofs, &o->pos, &gTempPos2);
    }
    if (o->shotsLeft != 1) {
        gTempPos3.vx = gCameraPos.vx;
        gTempPos3.vy = gCameraPos.vy;
        gTempPos3.vz = gCameraPos.vz;
        if ((s16)randRange(2)) {
            gTempPos3.vx += o->shotsLeft * 32;
        } else {
            gTempPos3.vx -= o->shotsLeft * 32;
        }
        gTempPos3.vy += 0x80 - randRange(0x100);
        fireRocket(&gTempPos2, &gTempPos3, 0, NULL);
    } else {
        fireRocket(&gTempPos2, &gCameraPos, o->weapon, gCurTask);
    }
}

void actorShoot(Actor *o) {
    u8 type = o->weapon;

    if (o->isPerson != 0) {
        rotMatrixXYZ(&gModelRot, &gTempMatrix);
        ApplyMatrix(&gTempMatrix, &gJoints->handPos, &gTempVec2);
    } else {
        transformPoint(&o->rot, &o->ofs, &gZeroVec, &gTempPos);
        gTempVec2.vx = gTempPos.vx;
        gTempVec2.vy = gTempPos.vy;
        gTempVec2.vz = gTempPos.vz;
    }
    gTempPos3.vx = gCameraPos.vx;
    gTempPos3.vy = gCameraPos.vy;
    gTempPos3.vz = gCameraPos.vz;
    if (o->shotsLeft != 1) {
        type = 0;
        if ((s16)randRange(2)) {
            gTempPos3.vx += o->shotsLeft * 32;
        } else {
            gTempPos3.vx -= o->shotsLeft * 32;
        }
        gTempPos3.vy += 0x80 - randRange(0x100);
    }
    gTempPos2.vx = gTempVec2.vx + o->pos.vx;
    gTempPos2.vy = gTempVec2.vy + o->pos.vy;
    gTempPos2.vz = gTempVec2.vz + o->pos.vz;
    gTempPos.vx = gTempPos3.vx - gTempPos2.vx;
    gTempPos.vy = gTempPos3.vy - gTempPos2.vy;
    gTempPos.vz = gTempPos3.vz - gTempPos2.vz;
    normalizeVec(&gTempPos);
    gTempPos.vx = (gTempPos.vx * 5) >> 8;
    gTempPos.vy = (gTempPos.vy * 5) >> 8;
    gTempPos.vz = (gTempPos.vz * 5) >> 8;
    playSoundAtPos(0x1E, o);
    createBullet(&gTempPos2, &gTempPos, NULL, 0, -1, type, gCurTask);
}

void actorHitPlayer(Actor *obj) {
    Player *d;

    if (gTaskPtrs[2] != NULL) {
        d = (Player *)gTaskPtrs[2]->vals;
        playSoundAtPos(0x24, obj);
        if (obj->shotsLeft == 1) {
            d->hurt = obj->weapon;
        }
    }
}

void followParent(Actor *p) {
    struct Task *t = p->parent;
    Actor *q;

    if (t != NULL) {
        if (p->parentId == t->id) {
            q = (Actor *)t->vals;
            if (q->unk8 != 0) {
                if (p->hitStep == -1) {
                    p->hitType = 0;
                    p->state = 1;
                } else {
                    p->hit = 0;
                    p->route = p->hitRoute;
                    p->step = p->hitStep;
                    nextWaypoint();
                }
            } else {
                p->pos.vx = q->pos.vx;
                p->pos.vy = q->pos.vy;
                p->pos.vz = q->pos.vz;
                p->rot.vx = q->rot.vx;
                p->rot.vy = q->rot.vy;
                p->rot.vz = q->rot.vz;
                transformPoint(&p->rot, &p->ofs, &p->pos, &p->pos);
            }
        } else {
            p->parent = NULL;
            p->parentId = -1;
        }
    }
}

void moveActor(Actor *p) {
    VECTOR v;
    s16 n;
    s32 dt;

    p->rot.vx += p->spin.vx;
    p->rot.vy += p->spin.vy;
    p->rot.vz += p->spin.vz;
    n = p->vel.vz;
    if (n > 0) {
        if ((u16)p->anim.blendState == 0) {
            p->vel.vz = animStepDistance((Anim *)&p->anim);
        }
        transformPoint(&p->rot, &p->vel, &p->pos, &p->pos);
    } else {
        rotMatrixXYZ(&p->rot, &gTempMatrix);
        ApplyMatrix(&gTempMatrix, &p->vel, &v);
        dt = gFrameStep;
        p->pos.vx += dt * v.vx;
        p->pos.vy += dt * v.vy;
        p->pos.vz += dt * v.vz;
    }
    p->vel.vz = n;
    followParent(p);
}

void checkOffscreen(Actor *p) {
    if (gLoadedLevel == 7 && (p->noDraw != 0 || p->unk281 == 2)) {
        p->onScreen = -1;
        p->offscreenTime = 0;
        return;
    }
    if (p->keepOffscreen != 0) {
        if (p->visibility < 4) {
            p->offscreenTime++;
            if ((u16)p->offscreenTime > 300) {
                if (gLoadedLevel == 7 && (p->noDraw != 0 || p->unk281 == 2)) {
                    p->onScreen = 0;
                    p->offscreenTime = 0;
                    return;
                }
                p->state = 2;
            }
        } else {
            p->offscreenTime = 0;
        }
        if (p->visibility == 6) {
            p->onScreen = -1;
        } else {
            p->onScreen = 0;
        }
        return;
    }
    if (p->visibility == 6) {
        p->onScreen = -1;
        p->offscreenTime = 0;
    }
    if (p->onScreen != 0 && gProjDist == 0x100) {
        if (p->visibility == 1 || p->visibility == 2 || p->visibility == 4) {
            p->state = 2;
            return;
        }
        p->offscreenTime = 0;
    }
}

extern s32 checkAlert(void);

void checkKilled(Actor *p) {
    if ((s16)takeHit() != 0) {
        p->hit = 0;
        if (p->hitStep == -2) {
            return;
        }
        if (p->hitStep == -1) {
            p->state = 1;
        }
        p->route = p->hitRoute;
        p->step = p->hitStep;
        nextWaypoint();
        p->hitStep = -2;
    }
    checkAlert();
}

void turnToCamera(Actor *p) {
    s16 a = angleXZ((Point3 *)&gCameraPos, (Point3 *)p);

    if (p->faceCamera == 2) {
        p->rot.vy = stepAngleTowards(p->rot.vy, a, 0x60);
    } else {
        p->rot.vy = stepAngleTowards(p->rot.vy, a, 0x20);
    }
}

extern u16 D_801F9784[];

void runAnimEvents(Actor *o) {
    s16 i;
    s16 k;
    s16 saved;

    if ((u16)o->anim.blendState != 0) {
        return;
    }
    i = 3;
    while (i--) {
        k = i;
        if (o->eventDone[k] == 0 && o->eventOps[k] != -1 &&
            ((u16 *)gAnims[(u16)o->anim.id].p)[k + 9] < (u32)o->anim.time) {
            saved = o->step;
            o->eventDone[k] = -1;
            runRouteOp((ActorRoute *)o, o->eventOps[k], o->eventArgs[k]);
            o->step = saved;
            if (k == 2) {
                if (o->timerMode == 0) {
                    o->timerMode = 2;
                    D_801F9784[o->route] = (u16)o->shootTimer;
                }
                if (--o->shotsLeft > 0) {
                    o->eventDone[2] = 0;
                    o->anim.time -= 1000;
                } else {
                    o->eventOps[2] = -1;
                }
            }
        }
    }
}

void checkOffscreen(Actor *obj);

void holdOp(Actor *p) {
    if (p->isPerson != 0) {
        p->isModel = 0;
        checkKilled(p);
        p->visibility = drawCharacter(p, &p->rot, p->brightness, p->drawShadow, &p->anim);
        if (p->visibility >= 4) {
            if (p->gunHand == 1) {
                drawHeldGun(p);
            }
            if (p->gunHand == 0) {
                drawHeldGunTwoHanded(p);
            }
        }
        checkAlert();
        checkOffscreen(p);
    }
    if (--p->stepTime <= 0) {
        p->step++;
        nextWaypoint();
    }
}

extern SVECTOR gHeldGunRot;

void runAnimEvents();

void doAnimOp(Actor *p) {
    s16 i;

    p->isModel = 0;
    p->anim.flags = 0;
    gHeldGunRot.vy = p->rot.vy + p->aimAngle;
    if (p->aiming == 0) {
        p->aimAngle = stepAngleTowards(p->aimAngle, 0, 0x80);
    }
    if (p->drawExtra != 0) {
        func_8004F844((SVECTOR *)p, &gHeldGunRot);
    }
    p->visibility = drawCharacter(p, &gHeldGunRot, p->brightness, p->drawShadow, &p->anim);
    if (p->visibility >= 4) {
        if (p->gunHand == 1) {
            drawHeldGun(p);
        }
        if (p->gunHand == 0) {
            drawHeldGunTwoHanded(p);
        }
    }
    checkOffscreen(p);
    if (p->faceCamera != 0) {
        turnToCamera(p);
    }
    runAnimEvents(p);
    checkKilled(p);
    moveActor(p);
    if (advanceAnim((Anim *)&p->anim) != 0) {
        i = 2;
        do {
            p->eventDone[i] = 0;
        } while (i--);
        if (--p->stepTime == 0) {
            p->step++;
            nextWaypoint();
        }
    }
    checkAlert();
}

void followPath();

void manPathOp(Actor *o) {
    s16 i;

    followParent(o);
    o->isModel = 0;
    o->anim.flags = 0;
    o->pathTime = o->timer;
    followPath(&o->pathPosX, o->pathOfs);
    o->rot.vx = 0;
    o->rot.vz = 0;
    o->pos.vx = o->pathPosX;
    o->pos.vy = o->pathPosY;
    o->pos.vz = o->pathPosZ;
    o->rot.vy = -o->pathRotY;
    transformPoint(&o->rot, (SVECTOR *)&o->ofs, (SVECTOR *)o, (SVECTOR *)o);
    if (o->drawExtra) {
        func_8004F844(o, &o->rot);
    }
    o->visibility = drawCharacter(o, &o->rot, o->brightness, 0, &o->anim);
    if (o->visibility >= 4) {
        if (o->gunHand == 1) {
            drawHeldGun(o);
        }
        if (o->gunHand == 0) {
            drawHeldGunTwoHanded(o);
        }
    }
    checkOffscreen(o);
    runAnimEvents(o);
    checkKilled(o);
    if ((s16)advanceAnim(&o->anim)) {
        i = 3;
        while (i--) {
            if (o->eventArgs[i] != -1) {
                o->eventDone[i] = 0;
            }
        }
    }
    o->timer += o->pathSpeed * gFrameStep;
    if (gCameraPaths[o->pathId].length < o->timer) {
        o->step++;
        nextWaypoint();
    }
}

void updateModelBox(void *o) {
    Actor *p = o;
    s16 ang = p->rot.vy - angleXZ(p, &gCameraPos);

    p->boxW = abs(p->box.vz * gSinTable[ang & 0xFFF] >> 12);
    p->boxW += abs(p->box.vx * gSinTable[(ang + 0x400) & 0xFFF] >> 12);
    p->boxX = -p->boxW;
    p->boxW *= 2;
}

void vehicleOp(Actor *o) {
    s16 r;

    o->isModel = 0xFF;
    o->pathTime = o->timer;
    followPath(&o->pathPosX, o->pathOfs);
    o->pos.vx = o->pathPosX;
    o->pos.vy = o->pathPosY;
    o->pos.vz = o->pathPosZ;
    gTempPos.vy = -o->pathRotY;
    gTempPos.vx = -o->pathRotX;
    gTempPos.vz = -o->pathRotZ;
    o->rot.vx = gTempPos.vx;
    o->rot.vy = gTempPos.vy;
    o->rot.vz = gTempPos.vz;
    transformPoint(&o->rot, (SVECTOR *)&o->ofs, (SVECTOR *)o, (SVECTOR *)o);
    updateModelBox(o);
    if (o->model != -1 && gModels[o->model] != 0) {
        if (o->noDraw != 0) {
            r = getModelVisibility(gModels[o->model], (SVECTOR *)o, &gTempPos, -1);
        } else {
            if (o->drawExtra != 0) {
                func_8004F7DC((SVECTOR *)o, &o->rot);
            }
            r = drawModel(gModels[o->model], (SVECTOR *)o, &gTempPos, -1);
        }
        if ((s16)takeHit()) {
            o->hit = 0;
            if (o->hitStep != -1) {
                o->route = o->hitRoute;
                o->step = o->hitStep;
                o->hitStep = -1;
                nextWaypoint();
            }
        }
        o->timer += o->pathSpeed * gFrameStep;
        if (gCameraPaths[o->pathId].length < o->timer) {
            if (r != 6) {
                if (gLoadedLevel == 7 && (o->noDraw != 0 || o->unk281 == 2)) {
                    o->onScreen = -1;
                    o->offscreenTime = 0;
                } else {
                    o->state = 2;
                    return;
                }
            }
            o->step++;
            nextWaypoint();
        }
        checkAlert();
    }
}

void func_800540A8(Actor *p) {
    s16 i;

    p->timer = 0;
    p->unk4E = 0;
    p->opArg = (u16)p->stepTime & 0xF;
    p->rot.vy += 0x800;
    i = 15;
    do {
        p->paneTexs[i] = 0;
    } while (i--);
}

void func_800540F4(Actor *obj) {
    obj->state = 2;
}

void sleepOp(Actor *obj) {
    obj->visibility = getClipCode();
    checkOffscreen(obj);
    if (obj->stepTime-- < 0) {
        obj->step++;
        nextWaypoint();
    }
}

void uncountActor(Actor *p) {
    if (p->counted) {
        gActorCount--;
    }
}

extern Color4 D_800B662C;
extern Color4 D_800B6630;
extern Color4 D_800B6634;
extern Color4 D_800B6638;
extern Color4 D_800B663C;
extern struct Task *gTaskPtrs[];
void drawPointNumber();
void flatOp();

void actorTask(void) {
    ActorCorpse *p = (ActorCorpse *)gCurTask->vals;
    Camera *hud;
    s16 sxy[4];
    Color4 c0 = D_800B662C;
    Color4 c1 = D_800B6630;
    Color4 c2 = D_800B6634;
    Color4 c3 = D_800B6638;
    Color4 c4 = D_800B663C;
    Color4 c5 = D_800B663C;

    if (p->magic != 0x12345678) {
        removeCurrentTask();
        return;
    }
    if (gTaskPtrs[1] == NULL) {
        return;
    }
    hud = (Camera *)gTaskPtrs[1]->vals;
    if (((AimLine *)&gDebugView)->unk0 && p->unk28A) {
        drawNumber(0x15E, 0xB4, 0x100 - p->spawnId, 1000, 600, gColorWhite, gColorWhite);
        drawNumber(400, 0xB4, p->route, 1000, 600, gColorWhite, gColorRed);
    }
    if (p->waitPath == gCameraPathId) {
        hud->countdown = 10;
    }
    if (p->kind == 5 && p->hit == 1) {
        gTempPos.vx = p->center.vx;
        gTempPos.vy = p->center.vy;
        gTempPos.vz = p->center.vz;
        gTempPos.vy -= 0x60;
        projectPoint(&gTempPos, sxy);
    }
    if (p->marked && p->onScreen != 0) {
        addMarker();
    }
    if (p->aiming != 0) {
        if (p->visibility >= 2 && p->shootDelay != 0) {
            addThreat(&p->center, p->threatZoom, 2500, 0, (p->shootTimer << 12) / p->shootDelay, (ActorRoute *)gCurTask);
        }
        p->threatZoom = stepTowards(p->threatZoom, 0x1000, gFrameStep * 100);
        if (p->timerMode != 1) {
            if (p->timerMode == 0) {
                p->shootTimer += gFrameStep;
            }
            if (((AimLine *)&gDebugView)->unk0) {
                gTempPos.vx = p->pos.vx;
                gTempPos.vy = p->pos.vy;
                gTempPos.vz = p->pos.vz;
                gTempPos.vy += 400;
                drawPointNumber(&gTempPos, p->shootTimer);
            }
        } else {
            if (p->shootDelay != 0) {
                p->shootTimer = stepTowards(p->shootTimer, 0, gFrameStep);
            }
            gTempPos.vx = p->pos.vx;
            gTempPos.vy = p->pos.vy;
            gTempPos.vz = p->pos.vz;
            gTempPos.vy += 400;
            if (((AimLine *)&gDebugView)->unk0) {
                drawPointNumberColor(&gTempPos, p->shootTimer, c0.c);
            }
        }
    }
    if (((AimLine *)&gDebugView)->unk0) {
        if (gFrameCount & 0x40) {
            drawPointNumberColor(&p->pos, 0x100 - p->spawnId, gColorWhite);
        } else {
            drawPointNumberColor(&p->pos, p->route, gColorRed);
        }
    }
    switch (p->op) {
    case 16:
        p->state = 1;
        break;
    case 73:
        if (p->isPerson) {
            p->state = 3;
        }
    case 43:
        sleepOp((void *)p);
        break;
    case 2:
        flatOp(p);
        break;
    case 47:
        objectOp((void *)p);
        break;
    case 34:
        manPathOp((void *)p);
        break;
    case 12:
        vehicleOp((void *)p);
        break;
    case 30:
        jumpOp((void *)p);
        break;
    case 4:
        fallOp((void *)p);
        break;
    case 24:
    case 25:
        doAnimOp((void *)p);
        break;
    case 53:
        holdOp((void *)p);
        break;
    }
    if (p->state == 2) {
        uncountActor(p);
        removeCurrentTask();
    } else if (p->state == 1) {
        uncountActor(p);
        killActor();
    } else if (p->state == 3) {
        uncountActor(p);
        explodeActor();
    }
}

INCLUDE_SDATA("asm/dh2/nonmatchings/game_46C30", D_800B662C);

INCLUDE_SDATA("asm/dh2/nonmatchings/game_46C30", D_800B6630);

INCLUDE_SDATA("asm/dh2/nonmatchings/game_46C30", D_800B6634);

INCLUDE_SDATA("asm/dh2/nonmatchings/game_46C30", D_800B6638);

INCLUDE_SDATA("asm/dh2/nonmatchings/game_46C30", D_800B663C);

void actorTask(void);

void actorStartTask(void) {
    struct Task *t = gCurTask;

    if (t->func == gDeadTaskFunc) {
        TRAP();
    } else {
        t->func = actorTask;
    }
    nextWaypoint();
}

extern u8 getModelVisibility(s32 a, SVECTOR *b, SVECTOR *c, s32 d);

void objectOp(Actor *p) {
    p->isModel = 0xFF;
    moveActor(p);
    updateModelBox(p);
    gTempPos.vx = p->pos.vx + p->ofs.vx;
    gTempPos.vy = p->pos.vy + p->ofs.vy;
    gTempPos.vz = p->pos.vz + p->ofs.vz;
    if (p->noDraw != 0) {
        p->visibility = getModelVisibility(gModels[p->model], &gTempPos, &p->rot, -1);
    } else {
        if (p->drawExtra != 0) {
            func_8004F7DC((SVECTOR *)p, &p->rot);
        }
        p->visibility = drawModel((void *)gModels[p->model], &gTempPos, &p->rot, -1);
    }
    checkOffscreen(p);
    if ((s16)takeHit() != 0) {
        p->hit = 0;
        if (p->hitStep != -1) {
            p->route = p->hitRoute;
            p->step = p->hitStep;
            p->hitStep = -1;
            nextWaypoint();
            return;
        }
    }
    if (--p->stepTime <= 0) {
        p->step++;
        nextWaypoint();
    }
}

s32 createActor(o, a, b, c, slot)
SpawnPoint *o;
s16 a;
s16 b;
s16 c;
s16 slot;
{
    TaskData *task;
    Actor *p;
    s16 i;

    if (gTaskPtrs[1] != NULL) {
        task = createTask(actorStartTask, 3, 0x2A0);
        if (task == NULL) {
            return 0;
        }
        task->unk28 = 0;
        task->unk29 = 200;
        task->unk2A = 0;
        p = (Actor *)task->data;
        p->pos.vx = o->x;
        p->pos.vy = o->y;
        p->pos.vz = o->z;
        p->unkC = 0x12345678;
        p->hitType = 0;
        p->op = -1;
        p->step = 0;
        p->hitStep = -1;
        p->state = 0;
        p->spawnId = slot;
        p->alertStep = -1;
        p->rot.vx = 0;
        p->rot.vz = 0;
        p->rot.vy = a;
        p->spin.vx = 0;
        p->spin.vy = 0;
        p->spin.vz = 0;
        p->route = b;
        p->unk1A2 = 0;
        p->timerMode = 0;
        p->ofs.vx = 0;
        p->ofs.vy = 0;
        p->ofs.vz = 0;
        p->hit = 0;
        p->unk220 = 0;
        p->waitPath = c;
        p->threatZoom = -1500;
        p->texSet = 0;
        p->vel.vx = 0;
        p->vel.vy = 0;
        p->vel.vz = 0;
        p->marked = 0;
        p->unk283 = 0;
        p->unk285 = 0;
        p->unk284 = 0;
        p->faceCamera = 0xFF;
        p->model = -1;
        p->weapon = 1;
        p->aiming = 0;
        p->shotsLeft = 1;
        p->shots = 1;
        p->unk1FC = 0x7FFF;
        p->health = 1;
        p->kind = 0xFF;
        p->isModel = 0;
        p->counted = 0;
        p->onScreen = 0;
        p->visibility = 1;
        p->unk4E = 0;
        p->callDepth = 0;
        p->gunHand = 0xFF;
        p->isPerson = 0;
        p->unk281 = 0;
        p->alertDelay = randRange(0x8000);
        p->keepOffscreen = 0;
        p->parent = 0;
        p->parentId = -1;
        i = 2;
        do {
            p->eventDone[i] = 0;
        } while (i--);
        p->eventOps[0] = 0x27;
        p->eventArgs[0] = 0x37;
        p->eventOps[1] = 0x27;
        p->eventArgs[1] = 0x37;
        p->eventOps[2] = -1;
        p->noDraw = 0;
        p->drawShadow = 1;
        p->shootDelay = 0x64;
        p->shootTimer = 0x64;
        p->drawExtra = 0;
        p->nearDist = 0x400;
        p->offscreenTime = 0;
        p->aimAngle = 0;
        p->unk8 = 0;
        p->hitDelay = 5;
        p->brightness = 0x1000;
        i = 15;
        do {
            p->paneTexs[i] = 0;
        } while (i--);
        p->unk46 = gZeroVec.x;
        p->unk48 = gZeroVec.y;
        p->unk4A = gZeroVec.z;
        p->unk4E = gZeroVec.x;
        p->unk50 = gZeroVec.y;
        p->unk52 = gZeroVec.z;
        initAnim(&p->anim);
        setAnim((Anim *)&p->anim, 1, 0, 0, 0);
        advanceAnim((Anim *)&p->anim);
        setRandomLook(&p->anim);
        if (gOptions->randomSizes != 0) {
            p->anim.limbWidth = randRange(0x40) + 100;
            if ((s16)randRange(2)) {
                p->anim.height = 0x800;
            } else {
                p->anim.height = 0x2000;
            }
            p->anim.height = randRange(0x2000) + 0x800;
        }
        return (s32)task;
    }
    return 0;
}

extern s32 createActor(SpawnPoint *o, s32 a, s32 b, s32 c, s32 i);

void spawnActors(void) {
    u32 best;
    Camera *v;
    s16 i;
    s32 id;

    if (gTaskPtrs[1] == NULL) {
        return;
    }
    v = (Camera *)gTaskPtrs[1]->vals;
    best = 0x3FFFFFFF;
    if (v->stopped != 0) {
        i = 0xFF;
        do {
            if (gSpawns[i].used != 0 && (id = gSpawns[i].path) == gCameraPathId && gSpawns[i].waits != 0 && gSpawns[i].done == 0) {
                if (gSpawns[i].time < best) {
                    best = gSpawns[i].time;
                }
                if (gSpawns[i].time <= (u32)v->waitTime) {
                    v->countdown = 10;
                    if (createActor(&gSpawns[i], -gSpawns[i].angle, gSpawns[i].route, id, i)) {
                        gSpawns[i].done = -1;
                    } else {
                        gSpawns[i].done = 0;
                    }
                }
            }
        } while (i-- != 0);
        v->countdown--;
        if (best != 0x3FFFFFFF && v->countdown == 0) {
            v->waitTime = best + 1;
        }
        if ((best == 0x3FFFFFFF) & (v->countdown < 0)) {
            v->pathDone = -1;
        }
    } else {
        i = 0xFF;
        do {
            if (gSpawns[i].used != 0 && gSpawns[i].path == gCameraPathId && gSpawns[i].waits == 0 && gSpawns[i].done == 0 && v->pathPos > gSpawns[i].time) {
                if (createActor(&gSpawns[i], -gSpawns[i].angle, gSpawns[i].route, -1, i)) {
                    gSpawns[i].done = -1;
                } else {
                    gSpawns[i].done = 0;
                }
            }
        } while (i-- != 0);
        v->countdown = 10;
    }
}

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
    s16 unk40[8];
    s16 spins[8];
    s16 angles[8];
    s16 unk70[8];
    s16 unk80[8];
    u8 unk90[8];
    s16 unk98[8];
    s16 unkA8[8];
    s16 unkB8[8];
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
        if (d->unk70[i] != 0) {
            d->angles[i] += d->spins[i];
            d->pos[i].vy += d->unkB8[i];
            done = 0;
            if (d->unk90[i] != 0) {
                d->unk98[i] += d->unk80[i];
                if (d->unk98[i] >= 0x100) {
                    d->unk98[i] = 0xFF;
                    d->unk90[i] = 0;
                }
            } else {
                d->unk98[i] -= d->unk80[i];
                if (d->unk98[i] < 0) {
                    d->unk98[i] = 0;
                    d->unk70[i] = 0;
                }
            }
            col = (u16)d->unk98[i] >> 3;
            otz = RotTransPers(&d->pos[i], (s32 *)sxy, &gGteP, &gGteFlag);
            gOtz = otz;
            if (otz > 0x80 && !(gGteFlag & ~0x1FFF)) {
                s = gSinTable[d->angles[i] & 0xFFF];
                c = gSinTable[(d->angles[i] + 0x400) & 0xFFF];
                z = otz - 0x80;
                gOtz = z;
                if (z < 0x200) {
                    s = ((s * d->unk40[i]) >> 12) * gProjDist / 512;
                    c = ((c * d->unk40[i]) >> 12) * gProjDist / 512;
                } else {
                    s = ((s * d->unk40[i]) >> 12) * gProjDist / z;
                    c = ((c * d->unk40[i]) >> 12) * gProjDist / z;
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
            d->unk40[i] = lerp12(1, 0x10, r);
            d->unk70[i] = 1;
            d->spins[i] = randRange(8) + 0x10;
            if (i & 1) {
                d->spins[i] = -d->spins[i];
            }
            d->unk80[i] = lerp12(0x20, 0x10, r);
            d->unkB8[i] = lerp12(0, 8, r);
            d->unk98[i] = lerp12(0x80, 0, r);
            d->angles[i] = randRange(0x1000);
            d->unk90[i] = 0xFF;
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

extern u16 D_8015EB9E;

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
    gOtz = RotTransPers((SVECTOR *)&gZeroVec, (s32 *)&prim->x1, &gGteP, &gGteFlag);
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
    SetDrawMode(prim, 1, 1, D_8015EB9E, 0);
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

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 life;
} SplatVert;

/* Splats as some functions read it: field types differ from Splats. */
typedef struct {
    SplatVert a[30];
    SplatVert b[90];
    s16 next;
} SplatsInit;

void bulletHolesInitTask(void) {
    SplatsInit *p = (SplatsInit *)gCurTask->vals;
    s16 i = 29;

    do {
        p->a[i].life = 0;
        p->b[i].life = 0;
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
    SplatsInit *p = (SplatsInit *)gCurTask->vals;
    s16 i = 29;

    do {
        p->a[i].life = 0;
        p->b[i].life = 0;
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
    u8 u0, v0;
    u8 u1, v1;
    u8 u3, v3;
    u8 u2, v2;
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
                ((POLY_FT4 *)gNextRawFT4)->u0 = p->u0;
                ((POLY_FT4 *)gNextRawFT4)->v0 = p->v0;
                ((POLY_FT4 *)gNextRawFT4)->u1 = p->u1;
                ((POLY_FT4 *)gNextRawFT4)->v1 = p->v1;
                ((POLY_FT4 *)gNextRawFT4)->u3 = p->u3;
                ((POLY_FT4 *)gNextRawFT4)->v3 = p->v3;
                ((POLY_FT4 *)gNextRawFT4)->u2 = p->u2;
                ((POLY_FT4 *)gNextRawFT4)->v2 = p->v2;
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
    SVECTOR pos;
    SVECTOR v[4];
    u8 uv[4][2];
    u16 tpage;
    u16 clut;
    SVECTOR rot;
    s16 drx;
    s16 dry;
    s16 drz;
    s16 pad42;
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad4A;
    s16 bounces;
    s16 floor;
} ShatterPiece;

/* FaceShards as some functions read it: field types differ from FaceShards. */
typedef struct {
    ShatterPiece piece[4];
    u16 frame;
} FaceShardsInit;

typedef struct {
    SVECTOR *v[4];
    u16 tex;
    u16 flags;
} ShardFace;

typedef struct {
    u8 c[4];
} ShardColor;

extern ShardColor D_800B6640;
extern u8 gShardVerts[4][4];

void shatterFace(ShardFace *q) {
    SVECTOR pts[9];
    u8 uv[9][2];
    u16 t[7];
    ShardColor unused = D_800B6640;
    FaceShardsInit *d;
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
    d = (FaceShardsInit *)task->vals;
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

INCLUDE_SDATA("asm/dh2/nonmatchings/game_46C30", D_800B6640);

INCLUDE_SDATA("asm/dh2/nonmatchings/game_46C30", D_800B6644);

INCLUDE_SDATA("asm/dh2/nonmatchings/game_46C30", D_800B664C);

// NON_MATCHING: register choice and order, 11 instructions
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh2/nonmatchings/game_46C30", damageFacesNear);
#else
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
    if (x < gMap.w && z < gMap.h) {
        row = gMap.cells + gMap.w * z;
        row += x;
        f = (CollisionFace *)row->faces;
        if (f != NULL) {
            do {
                getFaceCenter(f, &v);
                if (distance3D(&v, (SVECTOR *)obj) <= range) {
                    t = f->tex / 60U;
            r = (u16)getDamagedTex(t, (void *)f) * 60;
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
            r = (u16)getDamagedTex(t, (void *)f) * 60;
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
#endif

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
    addThreat(&v, 0x1000, 0x200, 0, -1, (ActorRoute *)gCurTask);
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
        o->unk281 = 0;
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
    u8 pad0[6];
    s16 unk6;
} TrailSlot;

/* Trail as some functions read it: field types differ from Trail. */
typedef struct {
    TrailSlot slots[0x24];
    s16 unk120;
    s16 unk122;
} TrailStart;

extern CollisionFace *gGrenadeFace;
extern s32 gGrenadeDist;

void initTrail(TrailStart *p, s16 v);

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
        initTrail((TrailStart *)p, -1);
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
    RotTransPers((SVECTOR *)&gZeroVec, (s32 *)sxy, &gGteP, &gGteFlag);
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

// NON_MATCHING: the original keeps the limit 5 in a register
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh2/nonmatchings/game_46C30", addHeart);
#else

void addHeart(void) {
    Player *p = (Player *)gTaskPtrs[2]->vals;
    s16 i = gHealth;

    addPendingScore(10000);
    if (gHealth < 5) {
        p->heartOn[i] = 1;
        p->heartAngle[i] = 1;
        gHealth++;
    }
}
#endif

void addGrenade(void) {
    addPendingScore(2000);
    gGrenades++;
}

extern s16 gWeaponSlotOwned;
extern WeaponSlot D_801F7818;
extern s16 D_801F7838;

void giveWeapon(s16 id, s16 arg) {
    WeaponSlot *p;

    if (id == 2) {
        p = &D_801F7818;
        if (D_801F7838 != 0) {
            D_801F7838 = 1;
        }
    } else {
        p = &gWeaponSlots[0];
        if (id != gCurWeapon) {
            gWeaponSlotOwned = 1;
        } else {
            gWeaponSlotOwned = 0;
        }
    }
    p->reloading = -1;
    p->damage[2] = id;
    p->damage[3] = arg;
    p->hudX[11] = 1;
}

void setFireMode(s16 a) {
    WeaponSlot *p = &gWeaponSlots[0];

    p->damage[2] = p->weapon;
    if (a == gFireMode) {
        if (p->hudX[11] == 2) {
            p->damage[2] = p->weapon;
            p->reloading = -1;
            p->hudX[11] = 1;
            p->damage[3] = p->damage[1];
            if (p->hudX[12] == 3) {
                p->hudX[12] = 1;
            }
        }
    } else if (a != 1 || p->weapon != 4) {
        if (a == -1) {
            p->damage[3] = p->damage[1];
        } else {
            p->damage[3] = a;
        }
        p->hudX[11] = 1;
        if (p->hudX[12] != 0) {
            p->hudX[12] = 1;
        }
    }
}

extern s16 gWeaponSlotIds;
extern s16 D_801F7814;
extern s16 D_801F7816;
extern s16 D_801F7806;

void loseWeapon(s16 a, s16 b) {
    if (gWeaponSlotIds == a) {
        D_801F7814 = gWeaponSlotIds;
        D_801F7816 = b;
        D_801F7806 = 1;
        if (gWeaponSlotOwned == 3) {
            gWeaponSlotOwned = 1;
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

typedef struct {
    s16 model;
    s16 item;
    s16 mode;
    s16 kind;
    u8 pad8[0xC];
} PickupInfo;

extern PickupInfo gPickupInfo[];
extern char *gWeaponTexts[];
extern char *gPickupTexts[];
extern char gTextHealth[];
extern char gTextGrenade[];
extern char gTextRocket[];
extern char gTextShield[];
extern char gTextExplosiveShotGun[];
extern char D_800B664C[];

char *getPickupText(s16 type) {
    switch (gPickupInfo[type].kind) {
    case 0:
        D_800B7080 = 0;
        return getText(gWeaponTexts[gPickupInfo[type].item]);
    case 1:
        if (gPickupInfo[type].mode == -1) {
            return getText(gPickupTexts[0]);
        }
        return getText(gPickupTexts[gPickupInfo[type].mode]);
    case 2:
        if (gPickupInfo[type].mode == -1) {
            return getText(gPickupTexts[0]);
        }
        return getText(gPickupTexts[gPickupInfo[type].mode]);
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
    return D_800B664C;
}

typedef struct {
    s16 item;
    s16 mode;
    s16 type;
    u8 pad6[14];
} PickupMode;

extern PickupMode D_80096A8E[];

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
    switch (D_80096A8E[p->opArg].type) {
    case 0:
        D_800B7080 = 0;
        if (D_80096A8E[p->opArg].item == 2) {
            giveWeapon(1, 0);
        }
        giveWeapon(D_80096A8E[p->opArg].item, D_80096A8E[p->opArg].mode);
        break;
    case 1:
        setFireMode(D_80096A8E[p->opArg].mode);
        break;
    case 2:
        loseWeapon(D_80096A8E[p->opArg].item, D_80096A8E[p->opArg].mode);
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
        addShieldTime(D_80096A8E[p->opArg].item);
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

INCLUDE_RODATA("asm/dh2/nonmatchings/game_46C30", D_80088824);

INCLUDE_RODATA("asm/dh2/nonmatchings/game_46C30", D_80088834);

INCLUDE_RODATA("asm/dh2/nonmatchings/game_46C30", D_80088848);

INCLUDE_RODATA("asm/dh2/nonmatchings/game_46C30", D_80088858);

INCLUDE_RODATA("asm/dh2/nonmatchings/game_46C30", D_80088868);

INCLUDE_RODATA("asm/dh2/nonmatchings/game_46C30", D_8008887C);

INCLUDE_RODATA("asm/dh2/nonmatchings/game_46C30", D_80088888);

INCLUDE_RODATA("asm/dh2/nonmatchings/game_46C30", D_80088898);

INCLUDE_RODATA("asm/dh2/nonmatchings/game_46C30", D_800888A8);

INCLUDE_RODATA("asm/dh2/nonmatchings/game_46C30", D_800888B4);

INCLUDE_RODATA("asm/dh2/nonmatchings/game_46C30", D_800888C0);

INCLUDE_RODATA("asm/dh2/nonmatchings/game_46C30", D_800888D0);

INCLUDE_RODATA("asm/dh2/nonmatchings/game_46C30", D_800888DC);

INCLUDE_RODATA("asm/dh2/nonmatchings/game_46C30", D_800888E8);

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

// NON_MATCHING: register choice, 11 instructions
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh2/nonmatchings/game_46C30", createPickup);
#else
extern s32 D_801F7548;
/* Actor as some functions read it: field types differ from Actor. */
typedef struct {
    SVECTOR pos;
    u8 pad8[4];
    s32 unkC;
    u8 pad10[0x24];
    s16 rotX;
    s16 rotY;
    s16 rotZ;
    u8 pad3A[2];
    s16 model;
    u8 isModel;
    u8 isPerson;
    s16 unk40;
    u8 pad42[2];
    s16 floorY;
    u8 pad46[0x1D8];
    s16 type;
    s16 unk220;
    u8 pad222[0x22];
    s16 health;
    u8 pad246[0x3B];
    u8 unk281;
    u8 pad282[4];
    u8 unk286;
    u8 pad287;
    u8 unk288;
    u8 unk289;
    u8 pad28A[0xC];
    s16 offscreenTime;
    u8 pad298[4];
    s16 hitDelay;
} ActorPickup;

extern PickupInfo gPickupInfo[];

void createPickup(SVECTOR *pos, s16 type) {
    ActorPickup *o;
    struct Task *t;

    if ((u32)D_801F7548 < 8) {
        return;
    }
    do {
        if (gPickupInfo[type].kind == 5 && gHealth > 5) {
            return;
        }
    } while (0);
        if (gPickupInfo[type].item == 2 && gWeaponSlotIds != 1) {
            return;
        }
    t = (struct Task *)createTask(pickupTask, 3, 0x2A0);
    if (t == NULL) {
        return;
    }
    o = (ActorPickup *)t->vals;
    o->pos.vx = pos->vx;
    o->pos.vy = pos->vy;
    o->pos.vz = pos->vz;
    o->type = type;
    o->unkC = 0x12345678;
    o->isModel = 0;
    o->rotY = 0;
    o->rotX = 0;
    o->rotZ = 0;
    o->unk220 = 2;
    o->health = 1;
    o->model = gPickupInfo[o->type].model;
    o->unk288 = 0xFF;
    o->hitDelay = 0;
    o->unk286 = 0;
    o->unk289 = 0xFF;
    o->isPerson = 0;
    o->unk281 = 0;
    o->offscreenTime = 0;
    getModelBox(o);
    o->floorY = 0;
}
#endif

typedef struct {
    s16 ids[10];
    s16 icon;
    s16 pad16;
    s16 width;
    s16 height;
    s16 x;
    s16 y;
    s16 pad20[5];
} WeaponHudInfo;

extern WeaponHudInfo gWeaponHudInfo[];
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
    if (gOptions->debugMode != 0 && (gMaskTriangle & *(volatile s32 *)&gPadPressedMapped)) {
        o->damage[2] = randRange(4) + 1;
        if (o->damage[2] == 2) {
            o->damage[2] = 4;
        }
        if (o->damage[2] == 4) {
            o->damage[3] = randRange(3) + 2;
            if (o->damage[3] == 4) {
                o->damage[3] = 0;
            }
        } else {
            o->damage[3] = randRange(2);
        }
        o->hudX[11] = 1;
        gFireMode = o->damage[3];
        gCurWeapon = o->damage[2];
    }
    h = gWeaponHudInfo[o->weapon].height;
    w = gWeaponHudInfo[o->weapon].width;
    o->hudX[0] = gWeaponHudInfo[o->weapon].x;
    o->hudX[1] = gWeaponHudInfo[o->weapon].y;
    if (gSaveData->usRelease == 0) {
        o->hudX[1] += 0x18;
    }
    xy[0] = o->hudX[0] + 4;
    xy[1] = o->hudX[1] + o->slide;
    alpha = o->alpha;
    o->alpha = stepTowards(o->alpha, 0x80, gFrameStep * 8);
    i = 0;
    while (1) {
        id = gWeaponHudInfo[o->weapon].ids[i];
        if (id != -1) {
            drawSprite(xy, id, 4, alpha);
            i++;
            xy[1] += 0x20;
        } else {
            break;
        }
    }
    xy[1] = o->clipY + o->slide;
    o->clipY = stepTowards(o->clipY, o->hudX[1] + (s16)o->ammo * h - 0x1A, gFrameStep);
    xy[0] = o->hudX[0];
    xy[1] = o->clipY - h * (s16)o->ammo + o->slide;
    n = (s16)o->ammo;
    xy[1] += 0x11;
    if (o->weapon == 4) {
        switch (o->damage[1]) {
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
        icon = gWeaponHudInfo[o->weapon].icon;
    }
    if (o->damage[1] == 1) {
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
            xy[0] = o->hudX[0] + w;
            drawSpriteTinted(xy, icon, 2, col);
        } else {
            xy[0] = o->hudX[0];
            drawSpriteTinted(xy, icon, 3, col);
        }
        n--;
        xy[1] += h;
    }
}

// NON_MATCHING: 26 lines, registers only
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh2/nonmatchings/game_46C30", flatOp);
#else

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
    PlayerAim *hud = (PlayerAim *)gTaskPtrs[2]->vals;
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
    if (o->unk4E != 0) {
        k = gFrameCount << 7;
        top.vx = gSinTable[k & 0xFFF] * o->unk4E >> 12;
        top.vz = gSinTable[(k + 0x400) & 0xFFF] * o->unk4E >> 12;
        o->unk4E = stepTowards(o->unk4E, 0, 2);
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
    p[0].vx = -((nx * px >> 1) / (len * gOtz)) + p[0].vx;
    p[0].vy += (nx * py >> 1) / (len * gOtz);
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
        hud->task[hud->targetCount] = gCurTask;
        hud->id[hud->targetCount] = gCurTask->id;
        hud->depth[hud->targetCount] = t0.vz;
        box = &hud->box[hud->targetCount++];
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
        o->unk4E = stepTowards(o->unk4E, 0x60, 0x20);
        o->paneTexs[randRange(nx * ny)] = 0x20;
        o->hit = 0;
        if (o->hitStep != -1) {
            o->step = o->hitStep;
            nextWaypoint();
        }
    }
    PopMatrix();
}
#endif

INCLUDE_SDATA("asm/dh2/nonmatchings/game_46C30", D_800B6650);

INCLUDE_SDATA("asm/dh2/nonmatchings/game_46C30", D_800B6658);

typedef struct {
    SVECTOR v[24];
    s16 angle[24];
    s16 spin[24];
    s16 unk120;
    s16 unk122;
} Trail;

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
                if (d->v[i].pad > 0x40 && (i & 1) && gOtz > 0x80 && d->unk122 != 0) {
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
    TrailStart trail;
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

void initTrail(TrailStart *p, s16 v) {
    s16 i = 0x17;

    do {
        p->slots[i].unk6 = -1;
    } while (i--);
    p->unk122 = v;
    p->unk120 = 0;
}

void addTrailPoint(Trail *p, SVECTOR *v) {
    p->unk120 = (p->unk120 + 1) % 24;
    p->v[p->unk120].vx = v->vx;
    p->v[p->unk120].vy = v->vy;
    p->v[p->unk120].vz = v->vz;
    p->v[p->unk120].pad = 0x80;
    p->angle[p->unk120] = randRange(0x1000);
    p->spin[p->unk120] = randRange(200) - 100;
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
    p->trail.unk120 = 0;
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

INCLUDE_SDATA("asm/dh2/nonmatchings/game_46C30", D_800B6668);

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

INCLUDE_DATA("asm/dh2/nonmatchings/game_46C30", gHeartFrames);

INCLUDE_DATA("asm/dh2/nonmatchings/game_46C30", gLevelHasMotes);

INCLUDE_DATA("asm/dh2/nonmatchings/game_46C30", gNeighbourCells);

INCLUDE_DATA("asm/dh2/nonmatchings/game_46C30", gShardVerts);

INCLUDE_DATA("asm/dh2/nonmatchings/game_46C30", gWeaponTexts);

INCLUDE_DATA("asm/dh2/nonmatchings/game_46C30", gPickupTexts);

INCLUDE_DATA("asm/dh2/nonmatchings/game_46C30", gWeaponHudInfo);

INCLUDE_DATA("asm/dh2/nonmatchings/game_46C30", gWeaponStats);

INCLUDE_DATA("asm/dh2/nonmatchings/game_46C30", D_80097020);

INCLUDE_DATA("asm/dh2/nonmatchings/game_46C30", D_80097024);

INCLUDE_DATA("asm/dh2/nonmatchings/game_46C30", D_80097028);

INCLUDE_DATA("asm/dh2/nonmatchings/game_46C30", gWeaponModes);

INCLUDE_DATA("asm/dh2/nonmatchings/game_46C30", D_80097030);

INCLUDE_DATA("asm/dh2/nonmatchings/game_46C30", gWeaponDelays);
