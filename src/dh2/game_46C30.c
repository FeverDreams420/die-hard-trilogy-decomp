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

extern char gTextDieHardTrilogy[];
extern char gTextPressStartToPlay[];
extern u16 gHeartFrames[];
extern u8 gColorRedDim[];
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

/* never read */
u8 gUnusedColor6578[4] = {128, 0, 0, 0};

/* never read */
u8 gUnusedColor657C[4] = {120, 120, 0, 0};

/* never read */
u8 gUnusedColor6580[4] = {255, 255, 0, 0};

/* never read */
u8 gUnusedColor6584[4] = {64, 64, 0, 0};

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
extern u8 gLockGreen[];
extern u8 gLockGreenDark[];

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
                    drawFlatMeshGradient(gLockMeshes[0], sxy.vx, sxy.vy, &gTempPos, s, gLockGreen, gLockGreenDark, gOtz);
                    s = s * 3600 >> 12;
                    gTempPos.vz = -gFrameCount * 16;
                    drawFlatMeshGradient(gLockMeshes[0], sxy.vx, sxy.vy, &gTempPos, s, gLockGreenDark, gLockGreen, gOtz);
                } else {
                    gTempPos.vz = lerp12(0x400, 0, k);
                    drawFlatMeshGradient(gLockMeshes[0], sxy.vx, sxy.vy, &gTempPos, s, gColorGrey, gColorRed, gOtz);
                    gTempPos.vz = lerp12(0x400, 0x800, k);
                    drawFlatMeshGradient(gLockMeshes[1], sxy.vx, sxy.vy, &gTempPos, s, gColorRed, gColorGrey, gOtz);
                }
            }
        }
        i += 0x200;
    }
}

u8 gLockGreen[4] = {0, 255, 0, 0};

u8 gLockGreenDark[4] = {0, 128, 0, 0};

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

void findTarget(s16 *pt) {
    SVECTOR unused;
    Player *p;
    Actor *q;
    s16 i;
    s16 d;
    s16 best = 0x4000;
    s16 second = 0x7D00;

    if ((u32)gTaskPtrs[2] < 8) {
        return;
    }
    p = (Player *)gTaskPtrs[2]->vals;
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
            q = (Actor *)p->targets[i]->vals;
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
            q = (Actor *)p->targets[i]->vals;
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

extern u16 gDamageCellCount;
extern u16 gDamageAnimCount;
extern DamageCell *gDamageCells;
extern DamageAnim *gDamageAnims;

void resetMapDamage(void) {
    DamageCell *c;
    DamageAnim *a;
    s16 n;
    u32 t;
    u32 k;

    n = gDamageCellCount;
    c = gDamageCells;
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
    n = gDamageAnimCount;
    a = gDamageAnims;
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
        o->fireMode = 1;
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
        if (o->fireMode == 3) {
            createExplosiveShot(&a, &rot, t->targetTask, t->targetFace, d);
        } else {
            createShotgunBlast((Point3 *)&b);
        }
        return;
    }
    switch (o->fireMode) {
    case 1:
        transformPointZYX(&rot, &v, &gZeroVec, &vel);
        createBullet(&a, &vel, t->targetTask, t->targetFace, d, -1, 0);
        break;
    case 3:
        createExplosiveShot(&a, &rot, t->targetTask, t->targetFace, d);
        break;
    }
}

s32 isModelHit(Actor *o);
void addBloodSplat();

void shootTarget(WeaponSlot *o) {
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
    RotTrans(&gZeroVec, &v, &gGteP);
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
    box = &w->targetBoxes[n].x0;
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
        RotTransPers(&gZeroVec, (s32 *)&xy, &gGteP, &gGteFlag);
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
    s16 tinted;
} Shell;

void shellTask(void) {
    Shell *d = (Shell *)gCurTask->vals;
    POLY_FT4 *prim = gNextPrim;
    SVECTOR p;
    s16 s = gSinTable[(d->ang + 0x9CA) & 0xFFF] * 3 >> 11;
    s16 c = gSinTable[(d->ang + 0xDCA) & 0xFFF] * 3 >> 11;
    s16 c2 = c * 2;
    s16 s2 = s * 2;
    s16 f;
    s16 n;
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
    f = v;
    if (d->frame < 0) {
        d->frame += 0x1100;
    } else if (d->frame >= 0x1100) {
        d->frame -= 0x1100;
    }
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
    if (d->tinted != 0) {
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

extern WeaponKind gWeaponKinds[];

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
        playSoundStereo(gWeaponKinds[id].sound);
    }
}

void playReloadSound(WeaponSlot *p) {
    if (p->nextWeapon == 2) {
        gSoundReq.pan = 0xDAC;
        gSoundReq.pitch = randRange(50) + 0x3A2;
        gSoundReq.volume = 0xFFF;
        gSoundReq.pitchExtra = 0;
        gSoundReq.sound = gWeaponKinds[2].sound + 1;
        playSound(&gSoundReq, 0);
    } else {
        playSoundStereo(gWeaponKinds[p->nextWeapon].sound + 2);
    }
}

void playEmptySound(WeaponSlot *p) {
    if (p->weapon == 2) {
        gSoundReq.pan = 0xDAC;
        gSoundReq.pitch = randRange(50) + 0x3A2;
        gSoundReq.volume = 0xFFF;
        gSoundReq.pitchExtra = 0;
        gSoundReq.sound = gWeaponKinds[2].sound + 1;
        playSound(&gSoundReq, 0);
    } else {
        playSoundStereo(gWeaponKinds[p->weapon].sound + 1);
    }
}

void shellTask(void);

void ejectShell(WeaponSlot *src, s16 flip) {
    TaskData *t;
    Shell *p;

    t = createTask(shellTask, 0x10, 0x2C);
    if (t != NULL) {
        p = (Shell *)t->data;
        p->x = src->hudX << 8;
        if (flip) {
            p->x += 0x800;
        }
        p->y = (src->hudY - 9) << 8;
        p->velX = (s16)randRange(0x200) - 0x100;
        p->velY = -1500 - (s16)randRange(0x200);
        p->ang = 0;
        p->spin = randRange(0x80) - 0x40;
        p->frame = 15;
        p->step = randRange(0x40) + 0x80;
        if (src->fireMode == 1) {
            p->tinted = -1;
        } else {
            p->tinted = 0;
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

extern s16 gJustFired;

s16 fireWeapon(s16 hit, WeaponSlot *o) {
    Player *p = (Player *)gCurTask->vals;

    if (p->fireDelay > 0 || hit == 0) {
        return 0;
    }
    if (o->slideState == 2) {
        if ((s16)o->ammo != 0) {
            shootTarget(o);
            playShotSound(o->weapon);
            p->fireDelay += gWeaponKinds[o->weapon].delay;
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
        o->slideTime++;
        return 0;
    }
    return 0;
}

extern volatile s32 gPadMapped[];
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

typedef struct {
    s16 mode;
} ModeView;

void drawCrosshair(void) {
    Player *p = (Player *)gCurTask->vals;
    SVECTOR unused = {0, 0, 12288};
    s16 sxy[4];
    Color4 c0 = {{255, 0, 0, 0}};
    Color4 c1 = {{128, 0, 0, 0}};
    Color4 c2 = {{255, 255, 0, 0}};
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
        p->crosshair.vx = p->cursorX = p->gunX;
        p->crosshair.vy = p->cursorY = p->gunY;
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
    p->lastCrosshairX = p->crosshair.vx;
    p->lastCrosshairY = p->crosshair.vy;
    p->crosshair.vx = sxy[0] = (u32)p->cursorFx >> 8;
    p->crosshair.vy = sxy[1] = (u32)p->cursorFy >> 8;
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
    if ((gPadMasks.r1 & gPadMapped[0]) || (gPadMasks.l1 & gPadMapped[0])) {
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
        if ((gPadMasks.down & gPadMapped[0]) && p->aimY < 0xE8) {
            p->aimY += sy;
        }
        if ((gPadMasks.up & gPadMapped[0]) && p->aimY > 8) {
            p->aimY -= sy;
        }
        if ((gPadMasks.left & gPadMapped[0]) && p->aimX > 8) {
            p->aimX -= sx;
        }
        if ((gPadMasks.right & gPadMapped[0]) && p->aimX < 0x1F8) {
            p->aimX += sx;
        }
    }
    PopMatrix();
}

/* never read */
s32 gUnusedInit65BC = 5500;

void reloadWeapon(WeaponSlot *p) {
    s32 t;
    s16 e;

    p->ammo = gWeaponKinds[p->weapon].clipSize;
    t = gWeaponKinds[p->weapon].height * p->ammo;
    p->alpha = 0;
    e = gWeaponKinds[p->weapon].y;
    p->slide = 0x80;
    p->slideState = 0;
    p->reloading = -1;
    p->slideTime = 0;
    p->fireTimer = 4;
    p->hudY = e;
    p->clipY = e + t - 26;
    p->damage = gWeaponKinds[p->weapon].damage;
    switch (p->fireMode) {
    case 1:
        p->damage *= 2;
    case 2:
        p->damage = 5;
    case 3:
        p->damage = 4;
    }
}

extern s16 gPad2Type;
extern volatile s32 gPad2PressedMapped;
extern s16 gCurWeapon;
extern s16 gFireMode;

void updateWeaponSlot(WeaponSlot *o, s16 a) {
    Player *p = (Player *)gCurTask->vals;
    s16 btn = 0;

    if (a == 1 && gWeaponSlots[0].weapon != 1 && gWeaponSlots[0].nextWeapon != 1) {
        if (o->slide < 0x80) {
            o->slide += gFrameStep * 12;
        } else if (o->owned != 0) {
            o->reloading = 0;
        }
        o->slideState = 0;
        return;
    }
    if (o->slideState == 0) {
        if (o->slide > 0) {
            o->slide -= gFrameStep * 16;
        } else {
            o->slide = 0;
            o->slideState = 2;
        }
    }
    if (o->slideState == 1) {
        if (o->slide < 0x80) {
            o->slide += gFrameStep * 12;
        } else {
            if (o->owned == 3) {
                o->reloading = 0;
                return;
            }
            o->weapon = o->nextWeapon;
            o->fireMode = o->nextFireMode;
            reloadWeapon((void *)o);
            if (o->owned == 1) {
                o->owned = 3;
            }
            p->fireDelay += gWeaponKinds[o->weapon].delay;
        }
    }
    if (gPadTypes == 2) {
        btn = 0;
        if (gPadMasks.mouseLeft & *(volatile s32 *)&gPadHeld) {
            btn = (gPadMasks.mouseRight & *(volatile s32 *)&gPadPressed) != 0;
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
        btn |= (*(volatile s32 *)&gPadPressedMapped & gPadMasks.l2) | (*(volatile s32 *)&gPadPressedMapped & gPadMasks.r2);
    } else if (gPad2Type == 1 && (gPadTypes == 2 || gPadTypes == 4)) {
        btn |= (*(volatile s32 *)&gPad2PressedMapped & gPadMasks.l2) | (*(volatile s32 *)&gPad2PressedMapped & gPadMasks.r2);
    }
    if (o->owned == 0) {
        if (btn) {
            if (a == 1) {
                o->nextWeapon = 2;
                o->nextFireMode = 0;
            } else {
                o->nextWeapon = gCurWeapon;
                o->nextFireMode = gFireMode;
            }
            o->slideState = 1;
            o->slideTime = 0;
            o->reloading = -1;
            playReloadSound((void *)o);
        }
    } else if ((s16)o->ammo == 0 && o->slideState == 2) {
        if (a == 1) {
            if (o->owned == 3) {
                o->slideState = 1;
            }
        } else {
            o->owned = 0;
            o->slideState = 1;
            o->slideTime = 0;
            o->reloading = -1;
            o->nextWeapon = gCurWeapon;
            o->nextFireMode = gFireMode;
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
            gWeaponSlots[0].reloading = 0;
            gWeaponSlots[1].reloading = 0;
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
extern s16 gMouseFiredRocket;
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
    if (gPadTypes == 4 && (gPadMasks.gunAux & gPadPressed[0]) && gRocketDelay == 0) {
        if (gPadMasks.gunTrigger & *(volatile s32 *)&gPadHeld) {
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
    if (mode[k] == 1 && (gPadMasks.square & gPadReleasedMapped[k])) {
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
    if ((gPadMasks.circle & gPadReleasedMapped[k]) && b != 0) {
        if ((s16)throwGrenade()) {
            gGrenades--;
        }
    }
    if (gPadTypes == 2) {
        if (gPadMasks.mouseRight & *(volatile s32 *)&gPadHeld) {
            if (p->gunWait[2]++ >= 4 && (gPadMasks.mouseLeft & gPadPressed[0])) {
                if ((SVECTOR *)p->target != NULL) {
                    if (a != 0) {
                        if ((s16)fireRocket(&gCameraPos, (SVECTOR *)(SVECTOR *)p->target, -1, NULL)) {
                            gRockets--;
                        }
                    }
                    gMouseFiredRocket = -1;
                } else if (p->wallFace != 0) {
                    if (a != 0) {
                        getFaceCenter((CollisionFace *)p->wallFace, &pos);
                        if ((s16)fireRocket(&gCameraPos, &pos, -1, NULL)) {
                            gRockets--;
                        }
                    }
                    gMouseFiredRocket = -1;
                }
            }
        } else if ((gPadMasks.mouseRight & gPadReleased[0]) && gMouseFiredRocket == 0) {
            if (p->gunWait[2]++ >= 4 && !(gPadMasks.mouseLeft & *(volatile s32 *)&gPadHeld) && b != 0) {
                if ((s16)throwGrenade()) {
                    gGrenades--;
                }
            }
        } else {
            p->gunWait[2] = 0;
            gMouseFiredRocket = 0;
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
    p->shieldTimer = stepTowards(p->shieldTimer, 0, gFrameStep);
    if (p->shieldTimer < 0x40) {
        w = (u32)(p->shieldTimer * 375) >> 3;
        h = (u32)(p->shieldTimer * 75) >> 3;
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
    t = abs(gSinTable[(p->shieldTimer * 32 + 0x400) & 0xFFF]);
    a[0] = lerp12(0xFF, a[0], t);
    a[1] = lerp12(0xFF, a[1], t);
    a[2] = lerp12(0xFF, a[2], t);
    b[0] = lerp12(0xFF, b[0], t);
    b[1] = lerp12(0xFF, b[1], t);
    b[2] = lerp12(0xFF, b[2], t);
    t = abs(gSinTable[(p->shieldTimer * 32) & 0xFFF] * 4000) >> 12;
    drawNumberSemi(0x100, y + 0x1B, (char *)(s32)p->shieldTimer, t, 1200, a, b);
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
        lookAtAngles((Point3 *)&a, (Point3 *)&gZeroVec, (Point3 *)&b);
        gCameraRot.vy = s->rot.vy - b.vy;
        gCameraRot.vx = s->rot.vx - b.vx;
        a.vx = -((q->gunX - mid.vx) << 12) / 6560;
        a.vy = -q->gunY + mid.vy;
        a.vz = q->projDist;
        rotMatrixZYX(&gCameraRot, &gTempMatrix);
        ApplyMatrix(&gTempMatrix, &a, &gTempVec);
        gTempPos.vx = gTempVec.vx;
        gTempPos.vy = gTempVec.vy;
        gTempPos.vz = gTempVec.vz;
        lookAtAngles((Point3 *)&gTempPos, (Point3 *)&gZeroVec, (Point3 *)&q->aimRot);
    } else {
        k = q->projDist * 4;
        gTempPos.vx = (((q->aimX - mid.vx) * k) >> 12) + mid.vx;
        gTempPos.vy = (((q->aimY - mid.vy) * k) >> 12) + mid.vy;
        gTempPos.vz = 0x100;
        lookAtAngles((Point3 *)&gTempPos, (Point3 *)&mid, (Point3 *)&gTempPos2);
        gCameraRot.vy = s->rot.vy - gTempPos2.vy;
        gCameraRot.vx = s->rot.vx - gTempPos2.vx;
        a.vx = -((q->aimX - mid.vx) << 12) / 6560;
        a.vy = -q->aimY + mid.vy;
        a.vz = q->projDist;
        rotMatrixZYX(&gCameraRot, &gTempMatrix);
        ApplyMatrix(&gTempMatrix, &a, &gTempVec);
        gTempPos.vx = gTempVec.vx;
        gTempPos.vy = gTempVec.vy;
        gTempPos.vz = gTempVec.vz;
        lookAtAngles((Point3 *)&gTempPos, (Point3 *)&gZeroVec, (Point3 *)&q->aimRot);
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

extern s16 gCrosshairPos[];
extern SVECTOR gAimForward;
extern u8 gScriptFlags[];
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
    Player *p = (Player *)gCurTask->vals;
    SVECTOR unused;
    SVECTOR c = { gScreenWidth / 2, gScreenHeight / 2, 0 };
    s32 held = 0;
    s32 fire = 0;
    s16 delay;
    s16 i;

    if (gOptions->debugMode != 0 && (gPadMasks.triangle & *(volatile s32 *)&gPad2PressedMapped)) {
        *(volatile u8 *)&gDebugView = *(volatile u8 *)&gDebugView == 0;
    }
    if (p->fireDelay > 0) {
        p->fireDelay -= gFrameStep;
    }
    if (gPadTypes == 2) {
        if (gPadMasks.mouseLeft & gPadPressed[0]) {
            drawSprite(gCrosshairPos, 0, 1, 0xFE);
        } else {
            drawSprite(gCrosshairPos, 0, 1, 0x80);
        }
    } else if (gPadTypes == 4) {
        if (gPadMasks.gunTrigger & gPadPressed[0]) {
            drawSprite(gCrosshairPos, 0x3B, 1, 0xFE);
        } else {
            drawSprite(gCrosshairPos, 0x3B, 1, 0x80);
        }
    }
    checkSecondaryFire();
    if (p->reloadZoom != 0) {
        drawReloadText(p);
    }
    if (p->shieldTimer != 0) {
        drawPlayerMessage(p);
    }
    if (gAlertTimer != 0) {
        gAlertTimer--;
    }
    gDrawSteps = gDrawStepsNormal;
    if (gDebugView != 0) {
        i = 19;
        do {
            if (gScriptFlags[i] != 0) {
                FntPrint("Flag %d\n", i);
            }
        } while (i--);
    }
    updateAutoZoom();
    gProjDist = p->projDist;
    scoreTask();
    if (gDebugView != 0) {
        FntPrint("Tasks %d\n", gTaskCount);
        FntPrint("C INERTIA %d\n", gAimScale);
        FntPrint("C SPEED %d\n", gAimStep);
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
    findTarget(&p->cursorX);
    i = p->blastCount;
    while (i--) {
        applyBlast(&p->blasts[i].posX, p->blastModes[i]);
    }
    p->blastCount = 0;
    gJustFired = 0;
    i = 1;
    do {
        if (gWeaponSlots[i].reloading != 0) {
            drawWeaponHud(&((WeaponSlot *)gWeaponSlots)[i]);
            switch (gWeaponKinds[gWeaponSlots[i].weapon].mode) {
            case 0:
                if (gPadTypes == 2) {
                    fireWeapon(!(gPadMasks.mouseRight & gPadHeld) && (gPadMasks.mouseLeft & gPadPressed[0]), (WeaponSlot *)&((WeaponSlot *)gWeaponSlots)[i]);
                } else if (gPadTypes == 4) {
                    updateGunTrigger(gPadMasks.gunTrigger & gPadPressed[0], i, -1);
                } else {
                    fireWeapon(gPadMasks.cross & gPadPressedMapped[0], (WeaponSlot *)&((WeaponSlot *)gWeaponSlots)[i]);
                }
                break;
            case 1:
                if (gPadTypes == 2) {
                    fireWeapon(gPadMasks.mouseLeft & gPadReleased[0], (WeaponSlot *)&((WeaponSlot *)gWeaponSlots)[i]);
                } else if (gPadTypes == 4) {
                    updateGunTrigger(gPadMasks.gunTrigger & gPadReleased[0], i, i == 0);
                } else {
                    fireWeapon(gPadMasks.cross & gPadReleasedMapped[0], (WeaponSlot *)&((WeaponSlot *)gWeaponSlots)[i]);
                }
                break;
            case 2:
                delay = gWeaponKinds[gWeaponSlots[i].weapon].nextFrame;
                if (gPadTypes == 2) {
                    s32 mask = gPadPressed[0];

                    fire = gPadMasks.mouseLeft & mask;
                    held = gPadMasks.mouseLeft & gPadHeld;
                } else if (gPadTypes == 4) {
                    s32 mask = gPadPressed[0];

                    fire = gPadMasks.gunTrigger & mask;
                    held = gPadMasks.gunTrigger & gPadHeld;
                } else if (gPadTypes == 1) {
                    fire = gPadMasks.cross & gPadPressedMapped[0];
                    held = gPadMasks.cross & gPadMapped[0];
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
    updateAim(p);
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

SVECTOR gAimForward = {0, 0, 12288};

s16 gCrosshairPos[2] = {400, 30};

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
    Camera *s = (Camera *)gTaskPtrs[1]->vals;
    SVECTOR unused;
    Demo *p = (Demo *)gCurTask->vals;

    gCameraRot.vx = s->rot.vx;
    gCameraRot.vy = s->rot.vy;
    gCameraRot.vz = s->rot.vz;
    gCameraPos.vx = s->pos.vx;
    gCameraPos.vy = s->pos.vy;
    gCameraPos.vz = s->pos.vz;
    spawnActors();
    updateViewMatrix();
    SetGeomScreen(p->projDist);
    saveCamera();
    if (gFrameCount & 0x100) {
        drawText(0x100, 0x78, getText(gTextDieHardTrilogy), 3000, 0x5E8, gColorRedDim, gColorDarkRed);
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
    gWeaponSlots[0].fireMode = 0;
    gWeaponSlots[0].weapon = 1;
    gWeaponSlots[1].fireMode = 0;
    gWeaponSlots[1].weapon = 1;
    gWeaponSlots[0].nextFireMode = 0;
    gWeaponSlots[0].nextWeapon = 1;
    gWeaponSlots[1].nextFireMode = 0;
    gWeaponSlots[1].nextWeapon = 1;
    reloadWeapon(&gWeaponSlots[0]);
    reloadWeapon(&gWeaponSlots[1]);
    gWeaponSlots[1].reloading = 0;
    gWeaponSlots[0].owned = 0;
    gWeaponSlots[1].owned = 1;
    gGrenades = 10;
    gRockets = 10;
}

extern s16 gGrenadesUntilSpeech;
extern u8 gScriptFlags[];
extern s16 gAlertTimer;
extern s16 gRocketDelay;
extern s16 gUnusedPlayer1;
extern s16 gGunShotHeld;
extern s16 gUnusedPickup;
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
    gUnusedPlayer0 = 1;
    gUnusedPauseInit = 0;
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
    gUnusedPlayer1 = 0;
    gGunShotHeld = 0;
    gUnusedPickup = 0;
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

void bloodSprayTask();

void createBloodSpray(SVECTOR *pos, s32 arg1, s16 arg2) {
    s32 y;
    SVECTOR v = {0, 0, 35};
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
        transformPoint(&gTempPos, &v, &gZeroVec, &d->vel[i]);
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

SVECTOR gAttachedOffsetLevel0 = {0, 384, 624};

SVECTOR gAttachedOffset = {0, 608, 928};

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
    if (findBillboardHit((u8 *)&self->crosshair, &gTempPos, &o->rot, o->model)) {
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
    RotTrans(&gZeroVec, &gTempVec2, &gGteP);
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

extern void *gAttachedMesh;

void drawAttachedMesh(SVECTOR *base, SVECTOR *rot) {
    SVECTOR out;
    SVECTOR unused;

    if (gLoadedLevel == 0) {
        transformPointYZX(rot, &gAttachedOffsetLevel0, base, &out);
    } else {
        transformPointYZX(rot, &gAttachedOffset, base, &out);
    }
    drawFlatMesh(gAttachedMesh, &out, rot);
}

extern void *gAttachedModel;

void drawAttachedModel(SVECTOR *base, SVECTOR *rot) {
    SVECTOR out;
    SVECTOR v = {0, 1800, 0};
    SVECTOR unused;

    transformPointYZX(rot, &v, base, &out);
    drawModel(gAttachedModel, &out, rot, 0);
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

extern MoveKind gMoveKinds[];

void setAnimStep(Actor *p, s16 i) {
    p->vel.vx = gMoveKinds[i].velX;
    p->vel.vy = gMoveKinds[i].velY;
    p->vel.vz = gMoveKinds[i].velZ;
    p->spin.vx = gMoveKinds[i].spinX;
    p->spin.vy = gMoveKinds[i].spinY;
    p->spin.vz = gMoveKinds[i].spinZ;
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

extern PathSpeed gPathSpeeds[];
extern SpinKind gSpinKinds[];
extern s32 gBonusScores[];
extern s16 gRouteWaitPath;
extern AnimKind gAnimKinds[];
extern u16 gRouteRandom;
extern WeaponSlot gWeaponSlots[2];
extern AnimKind gJumpAnim;

s16 runRouteOp(Actor *o, s16 a, s16 b) {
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
            q = &gWeaponSlots[1];
        } else {
            gCurWeapon = b;
            q = gWeaponSlots;
        }
        q->owned = 0;
        q->reloading = -1;
        q->nextWeapon = b;
        q->slideState = 1;
        q->nextFireMode = gFireMode;
        o->step++;
        ret = -1;
        break;
    case 0x3B:
        gWeaponSlots[0].owned = 1;
        gWeaponSlots[0].nextFireMode = b;
        gWeaponSlots[0].slideState = 1;
        gWeaponSlots[0].nextWeapon = gWeaponSlots[0].weapon;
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
        o->eventOps[b - 1] = (u16)((RouteOps *)gRoutes)[o->route].op[o->step + 1];
        o->eventArgs[b - 1] = (u16)((RouteOps *)gRoutes)[o->route].arg[o->step + 1];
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
        o->waitPath = gRouteWaitPath;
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
        initPathFollow(&o->path, &o->pathOfs);
        getModelBox(o);
        o->timer = 0;
        o->pathSpeed = gPathSpeeds[b - 1].speed;
        break;
    case 0x22:
        o->pathTurn = (s16)((o->rot.vy - gCameraPaths[o->path.mesh].rots[0].vy) << 4) >> 4;
        o->isPerson = 0xFF;
        initPathFollow(&o->path, &o->pathOfs);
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
            Actor *e = (Actor *)task->vals;

            e->parent = gCurTask;
            e->parentId = gCurTask->id;
        }
        o->step++;
        ret = -1;
        break;
    case 0x3F:
        o->anim.limbWidth = b;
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
        o->path.mesh = b - 1;
        evalPath(&gCameraPaths[b - 1], 0, 1, &o->path.vel, &gTempPos);
        o->pathOfs.vx = o->pos.vx - gCameraPaths[o->path.mesh].v[0].vx;
        o->pathOfs.vy = o->pos.vy - gCameraPaths[o->path.mesh].v[0].vy;
        o->pathOfs.vz = o->pos.vz - gCameraPaths[o->path.mesh].v[0].vz;
        o->step++;
        ret = -1;
        break;
    case 0x2F:
        getModelBox(o);
        break;
    case 0x2E:
        o->path.mesh = b - 1;
        evalPath(&gCameraPaths[b - 1], 0, 1, &o->path.vel, &gTempPos);
        o->pathOfs.vx = 0;
        o->pathOfs.vy = 0;
        o->pathOfs.vz = 0;
        getModelBox(o);
        o->step++;
        ret = -1;
        break;
    case 0x5:
        if (b == 1) {
            o->vel.vx = randRange(0x40) - 0x20;
            o->vel.vy = randRange(0x40) - 0x20;
            o->vel.vz = randRange(0x40) - 0x20;
        } else {
            o->vel.vx = gMoveKinds[b - 1].velX;
            o->vel.vy = gMoveKinds[b - 1].velY;
            o->vel.vz = gMoveKinds[b - 1].velZ;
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
        o->arcSpeed = b * 2;
        o->isPerson = 0xFF;
        setPersonBox(o);
        setAnim(&o->anim, gJumpAnim.anim, 0, 0x52, 4);
        o->eventDone[0] = 0;
        break;
    case 0x4:
        getModelBox(o);
        if (o->arcSpeed > 0) {
            o->arcSpeed = randRange(0x40) + b * 8;
        } else {
            o->arcSpeed = b * 8;
        }
        break;
    case 0x28:
        setAnimLook(&o->anim, b - 1);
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
            o->vehicleKind = 2;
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
        setPersonBox(o);
        changeAnim((Anim *)&o->anim, gAnimKinds[b - 1].anim, 0, 0x52, 0x10);
        setAnimStep(o, gAnimKinds[b - 1].move);
        o->step++;
        ret = -1;
        break;
    case 0x35:
        gRouteRandom = randRange(b);
        break;
    case 0x19:
        o->isPerson = 0xFF;
        o->shotsLeft = o->shots;
        setPersonBox(o);
        changeAnim((Anim *)&o->anim, gAnimKinds[b - 1].anim, 0, 0x52, 8);
        setAnimStep(o, gAnimKinds[b - 1].move);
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
        o->anim.speed = b;
        o->step++;
        ret = -1;
        break;
    }
    return ret;
}

INCLUDE_RODATA("asm/dh2/nonmatchings/game_46C30", gHeldGunScale);

extern u16 gRouteRandom;
extern RouteOpParam gRouteOps[];

void nextWaypoint() {
    Actor *o;
    s16 i;
    s16 r;
    s16 x;

    o = (Actor *)gCurTask->vals;
    i = 0;
    if (gTaskPtrs[2] == NULL) {
        return;
    }
    do {
        if (++i > 32) {
            return;
        }
        o->op = (u16)((RouteOps *)gRoutes)[o->route].op[o->step];
        x = (u16)((RouteOps *)gRoutes)[o->route].arg[o->step];
        gRouteRandom = x;
        r = runRouteOp(o, o->op, x);
        o->stepTime = gRouteRandom;
    } while (r);
    o->opArg = gRouteRandom;
    o->timer = 0;
    o->opTime = gRouteOps[o->op].time;
    o->unk212 = gRouteOps[o->op].unk0;
    o->unk214 = gRouteOps[o->op].unk2;
    o->eventDone[0] = 0;
    o->eventDone[1] = 0;
    o->eventDone[2] = 0;
    if (o->opTime == 0) {
        o->opTime = 1;
    }
}

typedef struct {
    u8 on;
    u8 unk1;
} AimLine;

extern s16 gCurAnimId;
void createBloodSpray();
void createBloodPool();

void corpseTask(void) {
    Actor *p = (Actor *)gCurTask->vals;
    SVECTOR a = {0, 0, -256};
    SVECTOR b = {0, 0, 0};
    VECTOR out;
    u16 visible = 0xFFFF;
    u16 n;
    s32 *e;

    if (p->magic != 0x12345678) {
        uncountActor(p);
        removeCurrentTask();
        return;
    }
    if (((AimLine *)&gDebugView)->on) {
        if (gFrameCount & 0x40) {
            drawPointNumberColor(&p->pos, 0x100 - p->spawnId, gColorWhite);
        } else {
            drawPointNumberColor(&p->pos, p->route, gColorRed);
        }
    }
    if (p->anim.id >= 0x58) {
        gCurAnimId = p->anim.id;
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
    if (p->alertDelay == 0) {
        p->timer -= gFrameStep;
        if (p->timer-- < 0) {
            p->timer = 120;
            transformPoint(&p->rot, &b, &p->pos, &gTempPos);
            createBloodSpray(&gTempPos, 200, 0x200);
            e = (s32 *)gAnims[p->anim.id].p;
            n = (randRange(140) * *e >> 12) + (*e * 3000 >> 12);
            if (n < p->anim.time && n != 0) {
                setAnim(&p->anim, 0x42, n, 0x52, 1);
            }
        }
    }
    if (p->pos.vy > p->arc) {
        p->pos.vy += p->arcSpeed * gFrameStep;
        p->arcSpeed -= gFrameStep * 2;
        if (p->poolMade != 0) {
            p->rot.vz = (p->pos.vy - p->arc) * 2;
        }
        if (p->drawShadow != 0) {
            if (visible) {
                p->visibility = drawCharacter(p, &p->rot, p->brightness, p->pos.vy - p->arc + 1, &p->anim);
            } else {
                p->visibility = 6;
            }
        } else {
            if (visible) {
                p->visibility = drawCharacter(p, &p->rot, p->brightness, 0, &p->anim);
            } else {
                p->visibility = 6;
            }
        }
    } else {
        p->arcSpeed = abs(p->arcSpeed) >> 2;
        if (p->arcSpeed < 8) {
            p->arcSpeed = 0;
        }
        p->rot.vz = 0;
        p->pos.vy = p->arc;
        if (p->poolMade == 0) {
            transformPoint(&p->rot, &a, &p->pos, &gTempPos);
            createBloodPool(&gTempPos);
            p->poolMade = -1;
        }
        if (visible) {
            p->visibility = drawCharacter(p, &p->rot, p->brightness, p->drawShadow, &p->anim);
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
        if (p->anim.bodyType == 5) {
            createBloodSpray(p, 200, 0x1000);
            createBloodSpray(p, 200, 0x1000);
        }
        e = (s32 *)gAnims[p->anim.id].p;
        n = (randRange(200) * *e >> 12) + (*e * 2000 >> 12);
        if (n < p->anim.time && n != 0) {
            setAnim(&p->anim, 0x42, n, 0x52, 1);
        }
        p->alertDelay = 1;
        if (p->pos.vy == p->arc) {
            if (p->hitType != 0) {
                p->arcSpeed = randRange(10) + 0x30;
                p->pos.vy++;
                transformPoint(&p->rot, &b, &p->pos, &gTempPos);
                createBloodSpray(&gTempPos, 200, 0x1000);
            } else {
                p->arcSpeed = randRange(15);
                p->pos.vy++;
                transformPoint(&p->rot, &b, &p->pos, &gTempPos);
                createBloodSpray(&gTempPos, 200, 0x800);
            }
        }
    }
    if ((s16)advanceAnim((Anim *)&p->anim)) {
        p->drawShadow = 0;
    }
    p->vel.vz = stepTowards(p->vel.vz, 0, gFrameStep * 2);
}

SVECTOR gHeldGunRot = {0, 0, 0};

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
    p->anim.altSkin = 0xFF;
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
    if (o->aiming != 0 && o->shootTimer < 60) {
        o->aimAngle = stepAngleTowards(o->aimAngle, (s16)-angleXZ((Point3 *)&((SVECTOR *)gJoints)[6], (Point3 *)&((SVECTOR *)gJoints)[7]), 0x40);
        r.vy = r2.vy;
        r.vx = r2.vx;
    }
    rotMatrixYZX(&r, &gTempMatrix);
    MulMatrix2(&gViewMatrix, &gTempMatrix);
    SetRotMatrix(&gTempMatrix);
    TransMatrix(&gTempMatrix, &gHandPos1);
    SetTransMatrix(&gTempMatrix);
    RotTrans(&gZeroVec, &gTempVec2, &gGteP);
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

extern VECTOR gHeldGunScale;

void drawHeldGunTwoHanded(Actor *o) {
    MATRIX unused[2];
    VECTOR tmp;
    HeldGunFace *f;
    u8 *m;

    tmp = gHeldGunScale;
    if (o->aiming != 0 && o->shootTimer < 60) {
        o->aimAngle = stepAngleTowards(o->aimAngle, (s16)-angleXZ((Point3 *)&((SVECTOR *)gJoints)[7], (Point3 *)&((SVECTOR *)gJoints)[11]), 0x20);
    }
    lookAtAngles32(&gHandPos2, &gHandPos1, &gTempPos);
    gTempPos.vy -= gCameraRotY;
    rotMatrixYZX(&gTempPos, &gTempMatrix);
    MulMatrix2(&gViewMatrix, &gTempMatrix);
    SetRotMatrix(&gTempMatrix);
    TransMatrix(&gTempMatrix, &gHandPos1);
    SetTransMatrix(&gTempMatrix);
    RotTrans(&gZeroVec, &gTempVec2, &gGteP);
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
void drawAttachedMesh(SVECTOR *base, SVECTOR *rot);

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
                drawAttachedMesh(&v, &o->rot);
            }
            drawModel((void *)gModels[o->model], &v, &o->rot, -1);
        }
    }
}

typedef struct {
    u8 pad0[0x12];
    u16 takeoffTime;
    u16 landTime;
    u16 endTime;
} JumpTimes;

extern AnimKind gJumpAnim;

void turnToCamera();
void uncountActor();

void jumpOp(Actor *p) {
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
    if (p->eventDone[0] != 1) {
        r = drawCharacter(p, &p->rot, p->brightness, p->drawShadow, &p->anim);
    } else if (p->drawShadow != 0) {
        r = drawCharacter(p, &p->rot, p->brightness, p->pos.vy - v.vy + 1, &p->anim);
    } else {
        r = drawCharacter(p, &p->rot, p->brightness, 0, &p->anim);
    }
    if (r >= 4) {
        if (p->gunHand == 1) {
            drawHeldGun(p);
        }
        if (p->gunHand == 0) {
            drawHeldGunTwoHanded(p);
        }
    }
    if (p->faceCamera != 0) {
        turnToCamera(p);
    }
    e = (JumpTimes *)gAnims[p->anim.id].p;
    switch (p->eventDone[0]) {
    case 0:
        if (e->takeoffTime < p->anim.time) {
            p->eventDone[0] = 1;
        }
        break;
    case 1:
        p->pos.vy += p->arcSpeed * gFrameStep;
        p->arcSpeed -= gFrameStep * 2;
        if (p->anim.time >= e->landTime) {
            p->anim.speed = 20;
        }
        if (p->anim.time >= e->endTime) {
            p->anim.time = e->endTime;
        }
        if (v.vy >= p->pos.vy) {
            playSoundAtPos(0x4A, p);
            p->pos.vy = v.vy;
            p->eventDone[0] = 2;
            p->vel.vx = 0;
            p->vel.vy = 0;
            p->vel.vz = 0;
            setAnim(&p->anim, gJumpAnim.anim, e->endTime, 0xF6, 3);
        }
        break;
    }
    moveActor(p);
    if (advanceAnim((Anim *)&p->anim)) {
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
    if (gLoadedLevel == 7 && (p->noDraw != 0 || p->vehicleKind == 2)) {
        p->onScreen = -1;
        p->offscreenTime = 0;
        return;
    }
    if (p->keepOffscreen != 0) {
        if (p->visibility < 4) {
            p->offscreenTime++;
            if ((u16)p->offscreenTime > 300) {
                if (gLoadedLevel == 7 && (p->noDraw != 0 || p->vehicleKind == 2)) {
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

extern u16 gRouteShootTimes[];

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
            runRouteOp(o, o->eventOps[k], o->eventArgs[k]);
            o->step = saved;
            if (k == 2) {
                if (o->timerMode == 0) {
                    o->timerMode = 2;
                    gRouteShootTimes[o->route] = o->shootTimer;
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
        drawAttachedModel((SVECTOR *)p, &gHeldGunRot);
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
    o->path.t = o->timer;
    followPath(&o->path, &o->pathOfs);
    o->rot.vx = 0;
    o->rot.vz = 0;
    o->pos.vx = o->path.x;
    o->pos.vy = o->path.y;
    o->pos.vz = o->path.z;
    o->rot.vy = -o->path.ang.vy;
    transformPoint(&o->rot, (SVECTOR *)&o->ofs, (SVECTOR *)o, (SVECTOR *)o);
    if (o->drawExtra) {
        drawAttachedModel(o, &o->rot);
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
    if (gCameraPaths[o->path.mesh].length < o->timer) {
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
    o->path.t = o->timer;
    followPath(&o->path, &o->pathOfs);
    o->pos.vx = o->path.x;
    o->pos.vy = o->path.y;
    o->pos.vz = o->path.z;
    gTempPos.vy = -o->path.ang.vy;
    gTempPos.vx = -o->path.ang.vx;
    gTempPos.vz = -o->path.ang.vz;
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
                drawAttachedMesh((SVECTOR *)o, &o->rot);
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
        if (gCameraPaths[o->path.mesh].length < o->timer) {
            if (r != 6) {
                if (gLoadedLevel == 7 && (o->noDraw != 0 || o->vehicleKind == 2)) {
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

void flatInitOp(Actor *p) {
    s16 i;

    p->timer = 0;
    p->sway = 0;
    p->opArg = (u16)p->stepTime & 0xF;
    p->rot.vy += 0x800;
    i = 15;
    do {
        p->paneTexs[i] = 0;
    } while (i--);
}

void endOp(Actor *obj) {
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

extern struct Task *gTaskPtrs[];
void drawPointNumber();
void flatOp();

void actorTask(void) {
    Actor *p = (Actor *)gCurTask->vals;
    Camera *hud;
    s16 sxy[4];
    Color4 c0 = {{120, 200, 0, 0}};
    Color4 c1 = {{60, 0, 0, 0}};
    Color4 c2 = {{200, 255, 200, 0}};
    Color4 c3 = {{0, 200, 0, 0}};
    Color4 c4 = {{255, 255, 255, 0}};
    Color4 c5 = {{255, 255, 255, 0}};

    if (p->magic != 0x12345678) {
        removeCurrentTask();
        return;
    }
    if (gTaskPtrs[1] == NULL) {
        return;
    }
    hud = (Camera *)gTaskPtrs[1]->vals;
    if (((AimLine *)&gDebugView)->on && p->unk28A) {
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
            addThreat(&p->center, p->threatZoom, 2500, 0, (p->shootTimer << 12) / p->shootDelay, gCurTask);
        }
        p->threatZoom = stepTowards(p->threatZoom, 0x1000, gFrameStep * 100);
        if (p->timerMode != 1) {
            if (p->timerMode == 0) {
                p->shootTimer += gFrameStep;
            }
            if (((AimLine *)&gDebugView)->on) {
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
            if (((AimLine *)&gDebugView)->on) {
                drawPointNumberColor(&gTempPos, p->shootTimer, c0.c);
            }
        }
    }
    if (((AimLine *)&gDebugView)->on) {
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
            drawAttachedMesh((SVECTOR *)p, &p->rot);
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
        p->magic = 0x12345678;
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
        p->path.started = 0;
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
        p->sway = 0;
        p->callDepth = 0;
        p->gunHand = 0xFF;
        p->isPerson = 0;
        p->vehicleKind = 0;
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
        p->unk46 = gZeroVec.vx;
        p->unk48 = gZeroVec.vy;
        p->unk4A = gZeroVec.vz;
        p->sway = gZeroVec.vx;
        p->unk50 = gZeroVec.vy;
        p->unk52 = gZeroVec.vz;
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

u16 gHeartFrames[] = {2, 2, 2, 2, 2, 2, 2, 2};

u8 gLevelHasMotes[] = {0, 0, 0, 1, 0, 1, 1, 1};

DVECTOR gNeighbourCells[] = {
    {-1, -1},
    {0, -1},
    {1, -1},
    {-1, 0},
    {1, 0},
    {-1, 1},
    {0, 1},
    {1, 1},
    {0, 0},
};
