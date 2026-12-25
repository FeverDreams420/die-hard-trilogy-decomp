#include "common.h"
#include "packed_prim.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "task.h"
#include "dh1/object.h"
#include "dh1/prim.h"
#include "dh1/psyq.h"
#include "dh1/state.h"
#include "dh1/vec.h"
#include "dh1/actor/boss.h"
#include "dh1/actor/enemy.h"
#include "dh1/actor/spawn.h"
#include "dh1/effect/effect.h"
#include "dh1/engine/task.h"
#include "dh1/gfx/camera.h"
#include "dh1/gfx/draw.h"
#include "dh1/gfx/model.h"
#include "dh1/level/floor_intro.h"
#include "dh1/main.h"
#include "dh1/object/level_object.h"
#include "dh1/object/scenery.h"
#include "dh1/player/player_state.h"
#include "dh1/ui/high_score.h"
#include "dh1/ui/radar.h"
#include "dh1/ui/title.h"

s16 drawCharacter(SVECTOR *pos, SVECTOR *rot, s16 fade, u16 shadow, Anim *anim);
extern struct Task *gRadarTask;
void aimMarkerTask(void);
void aimMarkerCloseTask(void);
extern PackedTex *gTexInfo;

void addDrawEnvFront(s16 ofsx, s16 ofsy, u8 isbg, s16 x, s16 y, s16 w, s16 h) {
    DR_ENV *prim = gNextPrim;
    DRAWENV env;

    env.clip.x = x;
    env.clip.y = y;
    env.clip.w = w;
    env.clip.h = h;
    env.ofs[0] = ofsx;
    env.ofs[1] = ofsy;
    env.tw.x = 0;
    env.tw.y = 0;
    env.tw.w = 255;
    env.tw.h = 255;
    env.dtd = 255;
    env.dfe = 255;
    env.isbg = isbg;
    env.r0 = 0;
    env.g0 = 0;
    env.b0 = 0;
    SetDrawEnv(prim, &env);
    addPrim(gCurOt + 1, prim);
    prim++;
    gNextPrim = prim;
}

INCLUDE_RODATA("asm/dh1/nonmatchings/ui/radar", gRadarScale);

void setRadarView(SVECTOR *pos) {
    SVECTOR rot;
    VECTOR scale = gRadarScale;

    if (gRadarFixed == 0) {
        rot.vx = 0x400;
        rot.vz = 0;
        rot.vy = gCameraRot.vy;
        gRelPos.vx = -pos->vx;
        gRelPos.vy = 0;
        gRelPos.vz = -pos->vz;
    } else {
        rot.vx = 0x400;
        rot.vy = 0x800;
        rot.vz = 0;
        gRelPos.vx = 0;
        gRelPos.vy = 0;
        gRelPos.vz = 0;
    }
    setViewRotation(&rot, &gViewMatrix);
    ScaleMatrix(&gViewMatrix, &scale);
    ApplyMatrix(&gViewMatrix, &gRelPos, &gTempVec);
    gTempVec.vz = (s16)gRadarDist;
    TransMatrix(&gViewMatrix, &gTempVec);
    SetRotMatrix(&gViewMatrix);
    SetTransMatrix(&gViewMatrix);
}

typedef struct {
    s16 count;
    s16 pad2;
    SVECTOR corner[4];
    SVECTOR pos[64];
    u8 color[64][4];
} Radar;

void radarTask(void) {
    void *target = gActors[gCameraTarget];
    Radar *d = (Radar *)gCurTask->vals;
    struct Task *t = gPlayerTask.task;
    LINE_F2 *l;
    POLY_FT4 *p;
    TILE *tile;
    PackedTex *tex;
    SVECTOR unused;
    s16 i;

    if (gNewGame != 0 || gDemoMode != 0 || gRadarOn == 0) {
        d->count = 0;
        return;
    }
    SetGeomOffset(0xA0, 0x78);
    if (gCameraFollows == 0) {
        target = gCameraTask->vals;
    }
    if (target == NULL) {
        if (t == NULL) {
            target = gCurTask->vals;
        } else {
            target = t->vals;
        }
    }
    l = gNextPrim;
    setlen(l, 3);
    setcode(l, 0x40);
    l->r0 = 0xFF;
    l->g0 = 0xFF;
    l->b0 = 0xFF;
    l->x1 = 0x2A;
    l->x0 = 0x2A;
    l->y0 = 0xC4;
    l->y1 = 0xC6;
    addPrim(gCurOt + 1, l);
    l++;
    setlen(l, 3);
    setcode(l, 0x40);
    l->r0 = 0xFF;
    l->g0 = 0xFF;
    l->b0 = 0xFF;
    l->x0 = 0x29;
    l->x1 = 0x2B;
    l->y1 = 0xC6;
    l->y0 = 0xC6;
    addPrim(gCurOt + 1, l);
    l++;
    l->x0 = 0x29;
    l->x1 = 0x2B;
    l->y1 = 0xC5;
    setlen(l, 3);
    setcode(l, 0x40);
    l->r0 = 0x80;
    l->g0 = 0x80;
    l->b0 = 0x80;
    l->y0 = 0xC5;
    addPrim(gCurOt + 1, l);
    l++;
    p = (POLY_FT4 *)l;
    p->x2 = 0x49;
    p->x0 = 0x49;
    p->x3 = 0xA;
    p->x1 = 0xA;
    p->y1 = 0xE4;
    p->y0 = 0xE4;
    p->y3 = 0xA5;
    p->y2 = 0xA5;
    p->u2 = 0x80;
    p->u0 = 0x80;
    p->u3 = 0xBF;
    p->u1 = 0xBF;
    p->v1 = 0x58;
    p->v0 = 0x58;
    p->v3 = 0x97;
    p->v2 = 0x97;
    p->tpage = GetTPage(2, 0, 0x280, 0);
    setlen(p, 9);
    setcode(p, 0x2F);
    addPrim(gCurOt + 1, p);
    p++;
    gNextPrim = p;
    if (gFrameIndex == 0) {
        addDrawEnvFront(0x140, 0, 0, 0x140, 0, 0x140, gScreenHeight);
    } else {
        addDrawEnvFront(0, 0, 0, 0, 0, 0x140, gScreenHeight);
    }
    p = gNextPrim;
    tex = gTexInfo;
    p->clut = GetClut(0x280, 0xFF);
    *(u32 *)&p->u1 = *(u32 *)&tex[4].uv1;
    p->u0 = 0x80;
    p->v0 = 0;
    p->u1 = 0xC0;
    p->v1 = 0;
    p->r0 = 0;
    p->g0 = 0;
    p->b0 = 0;
    setlen(p, 9);
    setcode(p, 0x2C);
    p->u2 = p->u0;
    p->v2 = p->v0 + 0x40;
    p->u3 = p->u1;
    p->v3 = p->v1 + 0x40;
    p->x2 = 0x80;
    p->x0 = 0x80;
    p->x3 = 0xC0;
    p->x1 = 0xC0;
    p->y1 = 0x58;
    p->y0 = 0x58;
    p->y3 = 0x98;
    p->y2 = 0x98;
    addPrim(gCurOt + 1, p);
    setRadarView(target);
    p++;
    tile = (TILE *)p;
    i = 0;
    if (i < d->count) {
        for (; i < d->count; i++) {
            gOtz = RotTransPers(&d->pos[i], (s32 *)&tile->x0, &gGteP, &gGteFlag);
            tile->w = 2;
            tile->h = 2;
            tile->x0--;
            tile->r0 = d->color[i][0];
            tile->g0 = d->color[i][1];
            tile->b0 = d->color[i][2];
            SetTile(tile);
            tile->code |= 1;
            addPrim(gCurOt + 1, tile);
            tile++;
            if (d->color[i][3] == 0) {
                gOtz = RotTransPers(&d->pos[i], (s32 *)&tile->x0, &gGteP, &gGteFlag);
                tile->w = 4;
                tile->h = 4;
                tile->r0 = 0xB;
                tile->g0 = 0xB;
                tile->b0 = 0xB;
                tile->x0 -= 2;
                tile->y0--;
                SetTile(tile);
                tile->code |= 1;
                addPrim(gCurOt + 1, tile);
                tile++;
            }
        }
    } else if (target == NULL) {
        // Reconstructed: the result is never used, so no code is left for it. The
        // original keeps target apart from tile's register, which means target was still
        // read on this path. The test and the fallback are guesses.
        target = gCurTask->vals;
    }
    p = (POLY_FT4 *)tile;
    gOtz = RotTransPers4(&d->corner[0], &d->corner[1], &d->corner[3], &d->corner[2], (s32 *)&p->x0, (s32 *)&p->x1,
                               (s32 *)&p->x3, (s32 *)&p->x2, &gGteP, &gGteFlag);
    *(u32 *)&p->u0 = *(u32 *)&gTexInfo[TEX_RADAR].uv0;
    *(u32 *)&p->u1 = *(u32 *)&gTexInfo[TEX_RADAR].uv1;
    p->u1 += 0x60;
    setlen(p, 9);
    setcode(p, 0x2D);
    p->u2 = p->u0;
    p->v3 = p->v1 + 0x80;
    p->v2 = p->v0 + 0x80;
    p->u3 = p->u1;
    addPrim(gCurOt + 1, p);
    p++;
    *(u32 *)&p->u0 = *(u32 *)&gTexInfo[TEX_RADAR].uv0;
    *(u32 *)&p->u1 = *(u32 *)&gTexInfo[TEX_RADAR].uv1;
    p->u3 = 1;
    p->u2 = 1;
    p->u0 = 1;
    p->u1 = 1;
    p->v3 = 1;
    p->v2 = 1;
    p->v1 = 1;
    p->v0 = 1;
    setlen(p, 9);
    setcode(p, 0x2D);
    p->x2 = 0x80;
    p->x0 = 0x80;
    p->y1 = 0x58;
    p->y0 = 0x58;
    p->x3 = 0xC0;
    p->x1 = 0xC0;
    p->y3 = 0x98;
    p->y2 = 0x98;
    addPrim(gCurOt + 1, p);
    p++;
    gNextPrim = p;
    addDrawEnvFront(0x280, 0, 0, 0x300, 0x58, 0x40, 0x40);
    d->count = 0;
    SetGeomOffset(gScreenWidth >> 1, gScreenHeight >> 1);
}

void createRadar(void) {
    Radar *data;
    s16 i;

    gRadarTask = createTask(radarTask, 1, 0x324);
    if (gRadarTask != NULL) {
        data = (Radar *)gRadarTask->vals;
        data->corner[0].vy = data->corner[1].vy = data->corner[2].vy = data->corner[3].vy = data->count = 0;
        data->corner[0].vx = data->corner[0].vz = data->corner[1].vz = data->corner[2].vx = -0x4100;
        data->corner[1].vx = data->corner[2].vz = data->corner[3].vx = data->corner[3].vz = 0x3D00;
        for (i = 0; i < 64; i++) {
            data->pos[i].vx = 0;
            data->pos[i].vy = 0;
            data->pos[i].vz = 0;
            data->pos[i].pad = 0;
            data->color[i][0] = 0;
            data->color[i][1] = 0;
            data->color[i][2] = 0;
        }
        gRadarFixed = 0;
        gRadarOn = -1;
    }
}

void addRadarDot(SVECTOR *pos, s16 color) {
    Radar *data = (Radar *)gRadarTask->vals;

    if (data->count < 64) {
        data->pos[data->count].vx = pos->vx;
        data->pos[data->count].vy = pos->vy;
        data->pos[data->count].vz = pos->vz;
        data->color[data->count][0] = gRadarColors[color][0];
        data->color[data->count][1] = gRadarColors[color][1];
        data->color[data->count][2] = gRadarColors[color][2];
        data->color[data->count][3] = gRadarColors[color][3];
        data->count++;
    }
}

s32 distanceXZ(SVECTOR *a, SVECTOR *b) {
    s16 dx = a->vx - b->vx;
    s16 dz = a->vz - b->vz;

    return SquareRoot0(dx * dx + dz * dz);
}

s32 manhattanXZ(SVECTOR *a, SVECTOR *b) {
    s16 dx = __builtin_abs(a->vx - b->vx);
    s16 dz = __builtin_abs(a->vz - b->vz);

    return dx + dz;
}

void aimMarkerOpenTask(void) {
    AimMarker *obj = (AimMarker *)gCurTask->vals;
    HalfUvFT4 *prim = gNextPrim;
    SVECTOR *pos = obj->target;
    SVECTOR v;
    PackedTex *tex;
    s16 found;
    s16 i;

    if (obj->timer == 0) {
        found = 0;
        for (i = 0; i < 4; i++) {
            if (gAimSlots[i].used == 0) {
                found = 1;
                obj->slot = i;
                gAimSlots[i].used = found;
                break;
            }
        }
        if (!found) {
            removeCurrentTask();
            return;
        }
        SetRotMatrix(&gViewMatrix);
        SetTransMatrix(&gViewMatrix);
        v.vx = pos->vx;
        v.vy = pos->vy + 0x300;
        v.vz = pos->vz;
        RotTransPers(&v, (s32 *)&obj->x, &gGteP, &gGteFlag);
        obj->r = 0xA0;
        obj->g = 0xA0;
        obj->b = 0xFF;
        obj->dx = (gAimSlots[obj->slot].x - obj->x) >> 3;
        obj->dy = (gAimSlots[obj->slot].y - obj->y) >> 3;
    }
    prim->x0 = obj->x - obj->size;
    prim->y0 = obj->y - obj->size;
    prim->x1 = obj->x + obj->size;
    prim->y1 = obj->y - obj->size;
    prim->x2 = obj->x - obj->size;
    prim->y2 = obj->y + obj->size;
    prim->x3 = obj->x + obj->size;
    prim->y3 = obj->y + obj->size;
    tex = gTexInfo;
    prim->uv0 = tex[TEX_AIM_RING].uv0;
    *(u32 *)&prim->uv1 = *(u32 *)&tex[TEX_AIM_RING].uv1;
    prim->uv2 = tex[TEX_AIM_RING].uv2;
    prim->uv3 = tex[TEX_AIM_RING].uv3;
    prim->clut = tex[TEX_AIM_RING].cluts[3];
    prim->r0 = obj->r;
    prim->g0 = obj->g;
    prim->b0 = obj->b;
    setlen(prim, 9);
    setcode(prim, 0x2F);
    addPrim(gCurOt, prim);
    gNextPrim = prim + 1;
    obj->x += obj->dx;
    obj->y += obj->dy;
    obj->size += 2;
    obj->timer += 2;
    if (obj->timer == 0x10) {
        obj->timer = 0;
        obj->x = gAimSlots[obj->slot].x;
        obj->y = gAimSlots[obj->slot].y;
        gCurTask->func = aimMarkerTask;
    }
}

void aimMarkerTask(void) {
    AimMarker *d = (AimMarker *)gCurTask->vals;
    Actor *s = d->target;
    Actor *t = d->victim;
    POLY_G3 *g;
    DR_MODE *area;
    LINE_F2 *l;
    POLY_FT4 *p;
    DR_MODE *mode;
    PackedTex *tex;
    PackedTex *tex2;
    u16 tpage;
    RECT r;
    SVECTOR rot;
    SVECTOR sv;
    s16 dx, dy;
    s16 len;
    u8 r0, g0, b0;
    u32 *ot;

    if (d->active == 0 || gCheats.aimMarkers == 0) {
        s->marker = 0;
        d->timer = 0;
        gCurTask->func = aimMarkerCloseTask;
        return;
    }
    d->active = 0;
    dx = (((gSinTable[s->swayX & 0xFFF] * 128) >> 12) * s->markerZoom) / 4096;
    dy = (((gSinTable[s->swayY & 0xFFF] * 128) >> 12) * s->markerZoom) / 4096;
    s->swayX = (s->swayX + s->swayXStep) & 0xFFF;
    s->swayY = (s->swayY + s->swayYStep) & 0xFFF;
    rot.vy = t->rot.vy - s->rot.vy;
    g = gNextPrim;
    g->x0 = d->x + (gSinTable[(rot.vy + 0xC0) & 0xFFF] >> 8);
    g->y0 = d->y + (gSinTable[(rot.vy + 0x4C0) & 0xFFF] >> 8);
    g->x1 = d->x + ((gSinTable[rot.vy & 0xFFF] * 3) >> 9);
    g->y1 = d->y + ((gSinTable[(rot.vy + 0x400) & 0xFFF] * 3) >> 9);
    g->x2 = d->x + (gSinTable[(rot.vy - 0xC0) & 0xFFF] >> 8);
    g->y2 = d->y + (gSinTable[(rot.vy + 0x340) & 0xFFF] >> 8);
    g->r0 = 0xFF;
    g->g0 = 0;
    g->b0 = 0;
    g->r1 = 0xFF;
    g->g1 = 0xFF;
    g->b1 = 0;
    g->r2 = 0xFF;
    g->g2 = 0;
    g->b2 = 0;
    setlen(g, 6);
    setcode(g, 0x30);
    addPrim(gCurOt + 5, g);
    g++;
    gNextPrim = g;
    r.x = 0;
    r.y = 0;
    r.w = 0x140;
    r.h = 0xF0;
    if (gFrameIndex == 0) {
        r.x = 0x140;
    }
    area = (DR_MODE *)g;
    SetDrawArea((DR_AREA *)area, &r);
    addPrim(gCurOt + 5, area);
    area++;
    gNextPrim = area;
    if (s->markerZoom > 0xC0) {
        r0 = 0xFF;
        g0 = 0;
        b0 = 0;
        len = (u32)(d->size * s->markerZoom) >> 11;
    } else {
        len = 0;
        if ((d->timer & 3) < 2) {
            r0 = 0xFF;
            g0 = 0xFF;
            b0 = 0xFF;
        } else {
            r0 = 0xFF;
            g0 = 0;
            b0 = 0;
        }
        d->timer++;
    }
    l = gNextPrim;
    l->x0 = d->x - len;
    l->y0 = l->y1 = d->y;
    l->r0 = r0;
    l->g0 = g0;
    l->b0 = b0;
    setlen(l, 3);
    setcode(l, 0x40);
    l->x1 = l->x0 - 5;
    addPrim(gCurOt + 5, l);
    l++;
    l->x0 = len + d->x;
    l->y0 = l->y1 = d->y;
    l->r0 = r0;
    l->g0 = g0;
    l->b0 = b0;
    setlen(l, 3);
    setcode(l, 0x40);
    l->x1 = l->x0 + 5;
    addPrim(gCurOt + 5, l);
    l++;
    l->x0 = l->x1 = d->x;
    l->y0 = d->y - len;
    l->y1 = l->y0 - 5;
    l->r0 = r0;
    l->g0 = g0;
    l->b0 = b0;
    setlen(l, 3);
    setcode(l, 0x40);
    addPrim(gCurOt + 5, l);
    l++;
    l->x0 = l->x1 = d->x;
    l->y0 = len + d->y;
    l->y1 = l->y0 + 5;
    l->r0 = r0;
    l->g0 = g0;
    l->b0 = b0;
    setlen(l, 3);
    setcode(l, 0x40);
    addPrim(gCurOt + 5, l);
    l++;
    gNextPrim = l;
    p = (POLY_FT4 *)gNextPrim;
    p->x0 = p->x2 = d->x - d->size;
    p->y0 = p->y1 = d->y - d->size;
    p->x1 = p->x3 = d->x + d->size;
    p->y2 = p->y3 = d->y + d->size;
    tex = gTexInfo;
    *(u16 *)&p->u0 = *(u16 *)&tex[TEX_AIM_RING].uv0;
    *(u32 *)&p->u1 = *(u32 *)&tex[TEX_AIM_RING].uv1;
    *(u16 *)&p->u2 = *(u16 *)&tex[TEX_AIM_RING].uv2;
    *(u16 *)&p->u3 = *(u16 *)&tex[TEX_AIM_RING].uv3;
    p->u1++;
    p->u3++;
    p->v2++;
    p->v3++;
    p->clut = *(u16 *)&tex[TEX_AIM_RING].cluts[3];
    p->r0 = 0x20;
    p->g0 = 0x20;
    p->b0 = 0xFF;
    setlen(p, 9);
    setcode(p, 0x2E);
    addPrim(gCurOt + 5, p);
    gNextPrim = p + 1;
    PushMatrix();
    gRelPos.vx = -s->pos.vx;
    gRelPos.vy = -(s->pos.vy + 0x28A);
    gRelPos.vz = -s->pos.vz;
    lookAtAngles(&t->pos, &s->pos, &rot);
    rot.vx += dx;
    rot.vy += dy;
    setViewRotation(&rot, &gViewMatrix);
    scaleMatrixDepth(&gViewMatrix, gViewScale);
    ApplyMatrix(&gViewMatrix, &gRelPos, &gTempVec);
    TransMatrix(&gViewMatrix, &gTempVec);
    SetRotMatrix(&gViewMatrix);
    SetTransMatrix(&gViewMatrix);
    rot.vx = gCameraPos.vx;
    rot.vy = gCameraPos.vy;
    rot.vz = gCameraPos.vz;
    sv.vy = gCameraRot.vy;
    gCameraPos.vx = s->pos.vx;
    gCameraPos.vy = s->pos.vy + 0x28A;
    gCameraPos.vz = s->pos.vz;
    gCameraRot.vy = dy + angleXZ(&t->pos, &s->pos);
    gScreenCenterX = gAimSlotX[d->slot * 3];
    gScreenCenterY = gAimSlotY[d->slot * 3];
    SetGeomOffset(gScreenCenterX, gScreenCenterY);
    if (drawCharacter(&t->pos, &t->rot, 0xFFF, 0, &t->anim) > 6 && gOtz > 8) {
        ot = gCurOt + 5;
        if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
            AddPrims(ot, gBodyOt + 0x14, gBodyOt);
        }
    }
    gScreenCenterX = gScreenWidth >> 1;
    gScreenCenterY = gScreenHeight >> 1;
    SetGeomOffset(gScreenCenterX, gScreenCenterY);
    gCameraRot.vy = sv.vy;
    gCameraPos.vx = rot.vx;
    gCameraPos.vy = rot.vy;
    gCameraPos.vz = rot.vz;
    r.x += gAimSlotX[d->slot * 3] - d->size;
    r.y += gAimSlotY[d->slot * 3] - d->size;
    r.w = 0x22;
    r.h = 0x22;
    p = gNextPrim;
    p->x0 = p->x2 = d->x - d->size;
    p->y0 = p->y1 = d->y - d->size;
    p->x1 = p->x3 = d->x + d->size;
    p->y2 = p->y3 = d->y + d->size;
    tex2 = gTexInfo;
    *(u16 *)&p->u0 = *(u16 *)&tex2[TEX_AIM_VIEW].uv0;
    *(u32 *)&p->u1 = *(u32 *)&tex2[TEX_AIM_VIEW].uv1;
    *(u16 *)&p->u2 = *(u16 *)&tex2[TEX_AIM_VIEW].uv2;
    *(u16 *)&p->u3 = *(u16 *)&tex2[TEX_AIM_VIEW].uv3;
    p->v2++;
    p->u1++;
    p->u3++;
    p->v3++;
    p->clut = *(u16 *)&tex2[TEX_AIM_VIEW].cluts[3];
    p->r0 = 0x40;
    p->g0 = 0x40;
    p->b0 = 0x40;
    setlen(p, 9);
    setcode(p, 0x2E);
    addPrim(gCurOt + 5, p);
    mode = (DR_MODE *)(p + 1);
    tpage = *(u16 *)&gTexInfo[0].tpage;
    gNextPrim = mode;
    SetDrawMode(mode, 1, 1, tpage, NULL);
    gNextPrim = mode + 1;
    addPrim(gCurOt + 5, mode);
    area = gNextPrim;
    SetDrawArea((DR_AREA *)area, &r);
    addPrim(gCurOt + 5, area);
    area++;
    gNextPrim = area;
    rot.vx = gCameraRot.vx;
    gCameraRot.vx = -gCameraRot.vx;
    gCameraRot.vy = -gCameraRot.vy;
    gCameraRot.vx += ((SVECTOR *)&gCameraPitch)->vx * 2;
    gRelPos.vx = -gCameraPos.vx;
    gRelPos.vy = -gCameraPos.vy;
    gRelPos.vz = -gCameraPos.vz;
    setViewRotation(&gCameraRot, &gViewMatrix);
    scaleMatrixDepth(&gViewMatrix, gViewScale);
    ApplyMatrix(&gViewMatrix, &gRelPos, &gTempVec);
    TransMatrix(&gViewMatrix, &gTempVec);
    SetRotMatrix(&gViewMatrix);
    SetTransMatrix(&gViewMatrix);
    gCameraRot.vx = -gCameraRot.vx;
    gCameraRot.vy = -gCameraRot.vy;
    gCameraRot.vx = rot.vx;
    PopMatrix();
}

void aimMarkerCloseTask(void) {
    AimMarker *obj = (AimMarker *)gCurTask->vals;
    HalfUvFT4 *prim = gNextPrim;
    PackedTex *tex;

    prim->x0 = prim->x2 = obj->x - obj->size;
    prim->y0 = prim->y1 = obj->y - obj->size;
    prim->x1 = prim->x3 = obj->x + obj->size;
    prim->y2 = prim->y3 = obj->y + obj->size;
    tex = gTexInfo;
    prim->uv0 = *(u16 *)&tex[TEX_AIM_RING].uv0;
    *(u32 *)&prim->uv1 = *(u32 *)&tex[TEX_AIM_RING].uv1;
    prim->uv2 = *(u16 *)&tex[TEX_AIM_RING].uv2;
    prim->uv3 = *(u16 *)&tex[TEX_AIM_RING].uv3;
    prim->clut = *(u16 *)&tex[TEX_AIM_RING].cluts[3];
    prim->r0 = obj->r;
    prim->g0 = obj->g;
    prim->b0 = obj->b;
    setlen(prim, 9);
    setcode(prim, 0x2E);
    addPrim(gCurOt, prim);
    gNextPrim = prim + 1;
    obj->r -= 0x10;
    obj->g -= 0x10;
    obj->b -= 0x10;
    if (++obj->timer == 10) {
        gAimSlots[obj->slot].used = 0;
        removeCurrentTask();
    }
}
