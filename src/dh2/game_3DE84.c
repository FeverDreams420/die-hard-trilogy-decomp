#include "common.h"
#include "pad_masks.h"
#include "psyq/libetc.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "psyq/strings.h"
#include "task.h"
#include "dh2/dh2.h"
#include "dh2/map.h"
#include "dh2/psyq.h"
#include "dh2/texture.h"
#include "dh2/route_editor.h"
#include "dh2/vec.h"
#include "dh2/game_types.h"
#include "dh2/game.h"
#include "dh2/engine/sound.h"
#include "dh2/engine/system.h"
#include "dh2/game_3DE84.h"
#include "dh2/game_46C30.h"
#include "dh2/game_5E250.h"
#include "dh2/gfx/matrix.h"
#include "dh2/gfx/transform.h"
#include "dh2/ui/results.h"
#include "dh2/ui/text.h"

typedef struct {
    Color4 c[6];
} PathColor;

extern PathColor D_800881B0;
extern s16 gEditSpawn;
extern s16 gEditWaitSpawns;
extern s16 gEditStep;
extern s16 gEditPath;
extern s16 gEditMenuRow;
extern u16 gEditLevel;
extern SVECTOR *gEditPathPoints;

void drawPath(s16 colour, s16 idx);
void saveCardFile();
extern void *memcpy(void *dst, const void *src, u32 n);
void drawMapTask(void);

static s16 gEditTimer;

static s16 gPcFileSlot;

typedef struct {
    SVECTOR *v[4];
    u16 tex;
    u16 flags;
    u8 pad14[8];
} BurstFace;

typedef struct {
    u8 pad0[6];
    s16 nfaces;
    BurstFace faces[1];
} BurstModel;

typedef struct {
    SVECTOR v[4];
} BurstPiece;

typedef struct {
    BurstPiece pieces[20];
    SVECTOR vel[20];
    u16 tex[20];
    s16 floorY;
    SVECTOR pos;
    SVECTOR rot;
    u8 pad35A[2];
    BurstModel *model;
    s16 timer;
} ModelBurst;

void explodeModelTask(void) {
    ModelBurst *d = (ModelBurst *)gCurTask->vals;
    VECTOR scale = {0x2000, 0x2000, 0x2000, 0};
    PackedFT4 *prim;
    u16 *tex;
    SVECTOR *v;
    BurstPiece *p;
    s16 i;
    s16 j;

    if ((u8 *)gNextRawFT4 - gRawFT4Start > 0x15FDF) {
        removeCurrentTask();
        return;
    }
    PushMatrix();
    gRelPos.vx = d->pos.vx - gCameraPos.vx;
    gRelPos.vy = d->pos.vy - gCameraPos.vy;
    gRelPos.vz = d->pos.vz - gCameraPos.vz;
    SetRotMatrix(&gViewMatrix);
    SetTransMatrix(&gViewMatrix);
    p = d->pieces;
    for (i = 0; i < 20; i++) {
        if (p->v[0].vy != -0x3FDC) {
            gOtz = RotTransPers4(&p->v[0], &p->v[1], &p->v[2], &p->v[3], &gNextRawFT4->xy0, &gNextRawFT4->xy1, &gNextRawFT4->xy3, &gNextRawFT4->xy2, &gGteP, &gGteFlag);
            if ((s16)checkDepth(0x100) == 0) {
                tex = (u16 *)((u8 *)gTexInfo + d->tex[i]);
                *(u32 *)&gNextRawFT4->uv0 = *(u32 *)tex;
                *(u32 *)&gNextRawFT4->uv1 = *(u32 *)(tex + 18);
                *(s16 *)&gNextRawFT4->uv2 = tex[4];
                *(s16 *)&gNextRawFT4->uv3 = tex[6];
                AddPrim(gCurOt + (gOtz >> 3), gNextRawFT4++);
            }
            gTempPos.vx = p->v[0].vx;
            gTempPos.vy = p->v[0].vy;
            gTempPos.vz = p->v[0].vz;
            normalizeVec(&gTempPos);
            j = 3;
            do {
                v = &p->v[j];
                v->vx += d->vel[i].vx * gFrameStep;
                v->vy += v->pad * gFrameStep;
                v->vz += d->vel[i].vz * gFrameStep;
                v->pad -= gFrameStep;
                if (v->vy < d->floorY) {
                    v->pad = absInt(v->pad) >> 1;
                    v->vy = d->floorY;
                    p->v[0].vy = -0x3FDC;
                }
            } while (j--);
            p++;
        }
    }
    PopMatrix();
    d->timer++;
    if (d->timer > 100) {
        removeCurrentTask();
    }
}

extern void explodeModelTask(void);
extern TaskData *createTask(void (*fn)(), s16 flags, s16 size);

void explodeModel(SVECTOR *pos, SVECTOR *rot, s16 model, s16 vx, s16 vy, s16 vz) {
    VECTOR out;
    SVECTOR dir;
    TaskData *t;
    ModelBurst *d;
    SVECTOR **v;
    s16 idx;
    s16 i, k, sp;

    playSoundAtPos(0x3D, pos);
    playSoundAtPos(0x3F, pos);
    rotMatrixYZX(rot, &gTempMatrix);
    t = createTask(explodeModelTask, 0x10, 0x364);
    if (t == NULL) {
        return;
    }
    i = 19;
    d = (ModelBurst *)t->data;
    d->pos.vx = pos->vx;
    d->pos.vy = pos->vy;
    d->pos.vz = pos->vz;
    d->rot.vx = rot->vx;
    d->rot.vy = rot->vy;
    d->rot.vz = rot->vz;
    d->rot.vx = 0;
    d->rot.vy = 0;
    d->floorY = -0x400;
    d->timer = 0;
    d->rot.vz = 0;
    d->model = (BurstModel *)gModels[model];
    do {
        do {
            idx = randRange(d->model->nfaces);
        } while ((d->model->faces[idx].flags & 0x1F) >= 9 || (d->model->faces[idx].flags & 2) ||
                 d->model->faces[idx].v[3] == (SVECTOR *)-1);
        v = d->model->faces[idx].v;
        getFaceCenter((BurstFace *)v, &dir);
        normalizeVec(&dir);
        for (k = 0; k < 4; k++) {
            ApplyMatrix(&gTempMatrix, *v++, &out);
            d->pieces[i].v[k].vx = out.vx + pos->vx;
            d->pieces[i].v[k].vy = out.vy + pos->vy;
            d->pieces[i].v[k].vz = out.vz + pos->vz;
        }
        d->tex[i] = d->model->faces[idx].tex;
        sp = randRange(0x10) + 0x10;
        d->vel[i].vx = vx + ((dir.vx * sp) >> 12);
        d->vel[i].vy = vy + ((dir.vy * sp) >> 12);
        d->vel[i].vz = vz + ((dir.vz * sp) >> 12);
        k = 3;
        do {
            d->pieces[i].v[k].pad = d->vel[i].vy + randRange(10);
        } while (k--);
    } while (i--);
}

s32 evalPath(SVECTOR *a, u32 t, s32 unused, SVECTOR *pos, SVECTOR *rot) {
    s16 i;
    SVECTOR *p;
    SVECTOR *q;
    SVECTOR *r0;
    SVECTOR *r1;
    u32 span;
    s32 elapsed;
    s32 frac;

    if (*(u32 *)&a[32] < t) {
        return 0;
    }
    for (i = 1; ; i++) {
        if (((s16 *)a)[i + 0x84] == 0) {
            return 0;
        }
        if (((u32 *)a)[i + 0x52] >= t) {
            span = ((u32 *)a)[i + 0x52] - ((u32 *)a)[i + 0x51];
            elapsed = t - ((u32 *)a)[i + 0x51];
            p = &a[i - 1];
            q = &a[i];
            if (span != 0) {
                frac = (elapsed << 12) / (s32)span;
            } else {
                frac = 0;
            }
            pos->vx = lerp12(p->vx, q->vx, frac);
            pos->vy = lerp12(p->vy, q->vy, frac);
            pos->vz = lerp12(p->vz, q->vz, frac);
            r0 = &a[i + 15];
            r1 = &a[i + 16];
            rot->vx = lerpAngle(r0->vx, r1->vx, frac);
            rot->vy = lerpAngle(r0->vy, r1->vy, frac);
            rot->vz = lerpAngle(r0->vz, r1->vz, frac);
            return i;
        }
    }
}

void getFaceCenter(CollisionFace *f, SVECTOR *out) {
    if (f->v[3] != (SVECTOR *)-1) {
        out->vx = (f->v[0]->vx + f->v[1]->vx + f->v[2]->vx + f->v[3]->vx) >> 2;
        out->vy = (f->v[0]->vy + f->v[1]->vy + f->v[2]->vy + f->v[3]->vy) >> 2;
        out->vz = (f->v[0]->vz + f->v[1]->vz + f->v[2]->vz + f->v[3]->vz) >> 2;
    } else {
        out->vx = (f->v[0]->vx + f->v[1]->vx + f->v[2]->vx) / 3;
        out->vy = (f->v[0]->vy + f->v[1]->vy + f->v[2]->vy) / 3;
        out->vz = (f->v[0]->vz + f->v[1]->vz + f->v[2]->vz) / 3;
    }
}

void projectPoint(SVECTOR *pos, s16 *sxy) {
    PushMatrix();
    gRelPos.vx = pos->vx - gCameraPos.vx;
    gRelPos.vy = pos->vy - gCameraPos.vy;
    gRelPos.vz = pos->vz - gCameraPos.vz;
    ApplyMatrix(&gViewMatrix, &gRelPos, &gTempVec);
    SetRotMatrix(&gViewMatrix);
    TransMatrix(&gTempMatrix, &gTempVec);
    SetTransMatrix(&gTempMatrix);
    gOtz = RotTransPers(&gZeroVec, (s32 *)sxy, &gGteP, &gGteFlag);
    PopMatrix();
}

// NON_MATCHING: one load lands before the clamp instead of after it
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh2/nonmatchings/game_3DE84", drawPointNumber);
#else
typedef struct {
    u8 c[4];
} NumberColor;

extern NumberColor D_800B6464;
int abs(int);

void drawPointNumber(SVECTOR *obj, s16 value) {
    s16 pos[2];
    NumberColor col = D_800B6464;
    u8 *p;
    s32 v;

    projectPoint(obj, pos);
    p = col.c;
    value = abs(value);
    v = value;
    if (pos[0] < 0) {
        pos[0] = 0;
    }
    if (pos[0] > gScreenWidth - 20) {
        pos[0] = gScreenWidth - 20;
    }
    if (pos[1] < 0) {
        pos[1] = 0;
    }
    if (pos[1] > 200) {
        pos[1] = 200;
    }
    drawNumber(pos[0], pos[1], v, 1500, 500, p, p);
}
#endif

INCLUDE_SDATA("asm/dh2/nonmatchings/game_3DE84", D_800B6464);

void drawPointNumberColor(SVECTOR *obj, s16 value, u8 *col) {
    s16 pos[2];
    s16 v;

    projectPoint(obj, pos);
    v = value < 0 ? -value : value;
    if (pos[0] < 0) {
        pos[0] = 0;
    }
    if (pos[0] > gScreenWidth - 20) {
        pos[0] = gScreenWidth - 20;
    }
    if (pos[1] < 0) {
        pos[1] = 0;
    }
    if (pos[1] > 200) {
        pos[1] = 200;
    }
    drawNumber(pos[0], pos[1], v, 1500, 500, col, col);
}

extern u16 gMapOriginX;
extern u16 gMapOriginZ;

CollisionFace *findFloorFace(SVECTOR *p) {
    CollisionFace *best = NULL;
    s32 min = 0x8000;
    u16 x = gMapOriginX + (p->vx >> 9);
    u16 z = gMapOriginZ + (p->vz >> 9);
    CollisionFace *f;
    FaceCell *row;
    SVECTOR c;

    if (x < gMapWidth && z < gMapDepth) {
        row = gMapCells + gMapWidth * z;
        row += x;
        f = (CollisionFace *)row->faces;
        if (f != NULL) {
            do {
                if (f->v[3] != (SVECTOR *)-1) {
                    getFaceCenter(f, &c);
                    if (c.vy < min) {
                        min = c.vy;
                        best = f;
                    }
                }
            } while (!((f++)->clut & 0x80));
        }
    }
    if (min != 0x8000) {
        p->vy = min;
    }
    return best;
}

extern u8 *gLevelFileBuf;
extern s32 gSavedFileSize;
extern u8 *gRoutes;
s32 loadCardFile(char *name, u8 *dst, s16 slot);
void closeVblankEvent(void);
void openVblankEvent(void);

void verifyLevelFile(char *name) {
    RouteEditor *d = (RouteEditor *)gTaskPtrs[4]->vals;
    u8 *buf = gLevelFileBuf;
    u8 *p;
    s32 n;
    s32 i;

    closeVblankEvent();
    DrawSync(0);
    DrawSync(0);
    VSync(0);
    loadCardFile(name, buf, 0);
    n = gSavedFileSize - 0x7C00;
    p = (u8 *)gCameraPaths;
    i = n;
    while (i--) {
        if (p[i] != buf[i]) {
            d->verifyState = 2;
            ClearOTagR(gFrameBuffers[0].ot, 0x400);
            ClearOTagR(gFrameBuffers[1].ot, 0x400);
            openVblankEvent();
            return;
        }
    }
    buf += n;
    p = gRoutes;
    i = 0x6000;
    while (i--) {
        if (p[i] != buf[i]) {
            d->verifyState = 2;
            ClearOTagR(gFrameBuffers[0].ot, 0x400);
            ClearOTagR(gFrameBuffers[1].ot, 0x400);
            openVblankEvent();
            return;
        }
    }
    buf += 0x6000;
    p = (u8 *)gSpawns;
    i = 0x1C00;
    while (i--) {
        if (p[i] != buf[i]) {
            d->verifyState = 2;
            ClearOTagR(gFrameBuffers[0].ot, 0x400);
            ClearOTagR(gFrameBuffers[1].ot, 0x400);
            openVblankEvent();
            return;
        }
    }
    ClearOTagR(gFrameBuffers[0].ot, 0x400);
    ClearOTagR(gFrameBuffers[1].ot, 0x400);
    d->verifyState = 1;
    openVblankEvent();
}

void saveLevelFile(char *name) {
    u8 *buf = gFrameBuffers[0].prim;
    s32 size;

    closeVblankEvent();
    DrawSync(0);
    DrawSync(0);
    VSync(0);
    size = 0;
    memcpy(buf + size, gCameraPaths, 0x6B00);
    size += 0x6B00;
    memcpy(buf + size, gRoutes, 0x6000);
    size += 0x6000;
    memcpy(buf + size, gSpawns, 0x1C00);
    size += 0x1C00;
    saveCardFile(name, buf, size, 0);
    while (size--) {
        buf[size] = 0;
    }
    ClearOTagR(gFrameBuffers[0].ot, 0x400);
    ClearOTagR(gFrameBuffers[1].ot, 0x400);
    openVblankEvent();
}

// NON_MATCHING: the second copy's source pointer lands in a different register
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh2/nonmatchings/game_3DE84", loadLevelFile);
#else
typedef struct {
    u8 data[0x6000];
} LevelFileHead;

typedef struct {
    u8 data[0x1C00];
} LevelFileTail;

s32 loadCardFile(char *name, u8 *dst, s16 slot);
void closeVblankEvent(void);
void openVblankEvent(void);
extern s32 gSavedFileSize;

void loadLevelFile(char *name) {
    u8 *buf = gLevelFileBuf;
    s32 n;
    u8 *src;

    closeVblankEvent();
    DrawSync(0);
    DrawSync(0);
    VSync(0);
    loadCardFile(name, buf, 0);
    n = gSavedFileSize;
    n -= 0x7C00;
    memcpy(gCameraPaths, buf, n);
    *(LevelFileHead *)gRoutes = *(LevelFileHead *)(buf + n);
    n += 0x6000;
    src = buf + n;
    *(LevelFileTail *)gSpawns = *(LevelFileTail *)src;
    ClearOTagR(gFrameBuffers[0].ot, 0x400);
    ClearOTagR(gFrameBuffers[1].ot, 0x400);
    openVblankEvent();
}
#endif

typedef struct {
    u8 ft4[0x960][0x28];
    u8 pad17700[0x1024];
} PcFileEntry;

extern PcFileEntry gFileScratch[];

void saveGroupFile(char *name, s16 from, s32 to) {
    PcFileEntry *dst = &gFileScratch[(gFrameIndex + 1) % 2];
    u8 *src;
    s32 size;

    DrawSync(0);
    src = gRoutes + from * 0xC0;
    size = (s16)(to - from + 1) * 0xC0;
    memcpy(dst, src, size);
    saveCardFile(name, dst, size, 0);
}

void loadGroupFile(void *src, s16 first, s16 last) {
    u8 *buf = gFrameBuffers[(gFrameIndex + 1) % 2].data;
    s32 n;

    DrawSync(0);
    n = last - first + 1;
    loadCardFile(src, buf, 0);
    if (gBytesRead < n * 192) {
        n = gBytesRead / 192;
    }
    memcpy(gRoutes + first * 192, buf, n * 192);
}

void savePcFile(void *addr, s32 size, char *name) {
}

void savePcLevel(s32 n) {
    char a[] = "CAM0.DH2";
    char b[] = "PRO0.DH2";
    char c[] = "NME0.DH2";

    a[3] = n + '0';
    b[3] = n + '0';
    c[3] = n + '0';
    savePcFile(gCameraPaths, 0x6B00, a);
    savePcFile(gRoutes, 0x6000, b);
    savePcFile(gSpawns, 0x1C00, c);
}

void loadPcLevel(s32 n) {
    char cam[] = "CAM0.DH2";
    char pro[] = "PRO0.DH2";
    char nme[] = "NME0.DH2";

    cam[3] = n + '0';
    pro[3] = n + '0';
    nme[3] = n + '0';
}

INCLUDE_RODATA("asm/dh2/nonmatchings/game_3DE84", D_800881B0);

typedef struct {
    SVECTOR lastPos;
    u8 pad8[8];
    SVECTOR pos;
    SVECTOR rot;
    u8 pad20[2];
    s16 repeatDelay;
    s16 unk24;
    s16 freeCam;
} EditCursor;

extern s16 gEditMode;

void loadEditCursor(void) {
    EditCursor *src = (EditCursor *)gCurTask->vals;
    RouteEditor *cfg = (RouteEditor *)gTaskPtrs[4]->vals;
    SVECTOR *v;
    SpawnPoint *o;

    if (gEditMode == 1) {
        v = &gEditPathPoints[gEditSpawn];
        src->pos.vx = v->vx;
        src->pos.vy = v->vy;
        src->pos.vz = v->vz;
        src->rot.vx = v[16].vx;
        src->rot.vy = v[16].vy;
        src->rot.vz = v[16].vz;
    }
    if (gEditMode == 2) {
        o = &gSpawns[gEditSpawn];
        src->pos.vx = o->x;
        src->pos.vy = o->y;
        src->pos.vz = o->z;
        src->rot.vy = o->angle;
        cfg->route = o->route;
    }
}

void drawPathBar(s32 value, s32 total, s8 r, s8 g, s32 b) {
    TILE *prim = gNextPrim;
    s32 x;

    if ((gPadMasks.triangle & *(volatile s32 *)&gPadHeld) && ((CameraPath *)gEditPathPoints)->length != 0 && total != 0) {
        x = (value << 8) / total;
        prim->x0 = x + 0x7F;
        prim->y0 = 0x13;
        prim->w = 3;
        prim->h = 6;
        SetTile(prim);
        prim->r0 = 0xFF;
        prim->g0 = 0xFF;
        prim->b0 = 0xFF;
        AddPrim(gCurOt + 0x18, prim++);
        prim->x0 = 0x80;
        prim->y0 = 0x14;
        prim->w = 0x100;
        prim->h = 4;
        SetTile(prim);
        prim->r0 = r;
        prim->g0 = g;
        prim->b0 = b;
        AddPrim(gCurOt + 0x17, prim++);
        prim->x0 = x + 0x80;
        prim->y0 = 0x14;
        prim->w = 1;
        prim->h = 4;
        SetTile(prim);
        prim->r0 = 0xFF;
        prim->g0 = 0xFF;
        prim->b0 = 0xFF;
        AddPrim(gCurOt + 0x16, prim++);
        prim->x0 = 0x183;
        prim->y0 = 0xB;
        prim->w = 0x20;
        prim->h = 0x12;
        SetTile(prim);
        prim->r0 = 0;
        prim->g0 = 0;
        prim->b0 = 0;
        AddPrim(gCurOt + 0x16, prim++);
        gNextPrim = prim;
        drawNumber(400, 0x14, value * 100 / total, 1500, 500, gColorWhite, gColorRed);
    }
}

void pickNearestItem(void) {
    s32 best = 0x8000;
    s32 type = 0;
    s32 idx = 0;
    EditCursor *p = (EditCursor *)gCurTask->vals;
    CameraPath *m;
    SpawnPoint *o;
    s16 i;
    s16 j;
    s16 mi;
    s32 d;

    i = 0x3F;
    do {
        m = &gCameraPaths[i];
        for (j = 0; j < 15; j++) {
            if (m->used[j] == 0) {
                break;
            }
            d = distanceXZNear(&m->v[j], &p->pos);
            if (d < best) {
                best = d;
                type = 1;
                idx = j;
                mi = i;
            }
        }
    } while (i--);
    i = 0xFF;
    do {
        if (gEditPath == -1 || gSpawns[i].path == gEditPath) {
            o = &gSpawns[i];
            if (o->waits == gEditWaitSpawns && o->used != 0) {
                d = distanceXZNear((SVECTOR *)o, &p->pos);
                if (d < best) {
                    best = d;
                    type = 2;
                    idx = i;
                }
            }
        }
    } while (i--);
    if (best != 0x8000) {
        gEditMode = type;
        gEditSpawn = idx;
        if (type == 1) {
            gEditPath = mi;
            gEditPathPoints = gCameraPaths[mi].v;
        }
    }
}

extern s32 gEditTime;

void updateEditTime(void) {
    s32 step;
    s32 max;

    if (gPadMasks.triangle & gPadPressed[0]) {
        pickNearestItem();
        loadEditCursor();
        if (gEditMode == 2) {
            gEditTime = gSpawns[gEditSpawn].time;
        }
        gEditTimer = -1;
    }
    if (gPadMasks.triangle & *(volatile s32 *)&gPadHeld) {
        if (gEditWaitSpawns != 0) {
            step = 0x1D4C;
            max = 0x3A980;
        } else {
            step = gCameraPaths[gEditPath].length / 32;
            max = gCameraPaths[gEditPath].length;
        }
        if (gPadMasks.right & gPadPressed[0]) {
            gEditTime += step / 4;
        }
        if (gPadMasks.left & gPadPressed[0]) {
            gEditTime -= step / 4;
        }
        if (gPadMasks.up & *(volatile s32 *)&gPadHeld) {
            gEditTime += step;
        }
        if (gPadMasks.down & *(volatile s32 *)&gPadHeld) {
            gEditTime -= step;
        }
        if (gEditTime < 0) {
            gEditTime = 0;
        }
        if (gEditTime >= max) {
            gEditTime = max - 1;
        }
        if (gEditMode == 2) {
            gSpawns[gEditSpawn].time = gEditTime;
        }
    } else if (gEditTimer != 0) {
        gEditTimer = 0;
        gEditMode = 0;
    }
}

void measurePath(void) {
    SVECTOR v;
    s32 sum = 0;
    s32 i;
    s32 j;

    for (i = 0; i < 15; i++) {
        ((CameraPath *)gEditPathPoints)->dists[i] = sum;
        if (((CameraPath *)gEditPathPoints)->used[i + 1] == 0) {
            ((CameraPath *)gEditPathPoints)->length = sum;
            break;
        }
        sum += distanceXZ(&gEditPathPoints[i], &gEditPathPoints[i + 1]);
    }
    j = 255;
    do {
        if (gSpawns[j].path == gEditPath && gSpawns[j].waits == 0 && sum < gSpawns[j].time) {
            gSpawns[j].time = sum - 1;
        }
    } while (j--);
}

void drawViewCone(s16 *pt, s16 angle) {
    SVECTOR a = {0x78, 0, -0x80, 0};
    SVECTOR b = {-0x78, 0, -0x80, 0};
    LINE_G2 *p;

    gTempPos3.vy = -angle;
    gTempPos3.vx = 0;
    gTempPos3.vz = 0;
    p = gNextPrim;
    transformPoint(&gTempPos3, &a, &gZeroVec, &gTempPos);
    transformPoint(&gTempPos3, &b, &gZeroVec, &gTempPos2);
    p->x0 = pt[0] + gTempPos.vx;
    p->y0 = pt[1] + gTempPos.vz;
    p->x1 = pt[0];
    p->y1 = pt[1];
    p->r0 = 50;
    p->g0 = 100;
    p->b0 = 50;
    p->r1 = 100;
    p->g1 = 200;
    p->b1 = 100;
    SetLineG2(p);
    AddPrim(gCurOt + 0x11, p);
    p++;
    p->x0 = pt[0] + gTempPos2.vx;
    p->y0 = pt[1] + gTempPos2.vz;
    p->x1 = pt[0];
    p->y1 = pt[1];
    p->r0 = 50;
    p->g0 = 100;
    p->b0 = 50;
    p->r1 = 100;
    p->g1 = 200;
    p->b1 = 100;
    SetLineG2(p);
    AddPrim(gCurOt + 0x11, p++);
    gNextPrim = p;
}

void drawDirectionArrow(s16 *pt, s16 angle) {
    SVECTOR a = {0, 0, -12, 0};
    SVECTOR b = {4, 0, -4, 0};
    SVECTOR c = {-4, 0, -4, 0};
    LINE_G2 *p;

    gTempPos2.vy = angle;
    gTempPos2.vx = 0;
    gTempPos2.vz = 0;
    p = gNextPrim;
    transformPoint(&gTempPos2, &a, &gZeroVec, &gTempPos);
    transformPoint(&gTempPos2, &c, &gZeroVec, &gTempPos3);
    transformPoint(&gTempPos2, &b, &gZeroVec, &gTempPos2);
    p->x0 = pt[0] + gTempPos.vx;
    p->y0 = pt[1] - gTempPos.vz;
    p->x1 = pt[0] - gTempPos.vx;
    p->y1 = pt[1] + gTempPos.vz;
    p->r0 = 100;
    p->g0 = 100;
    p->b0 = 255;
    p->r1 = 255;
    p->g1 = 255;
    p->b1 = 255;
    SetLineG2(p);
    AddPrim(gCurOt + 0x11, p);
    p++;
    p->x0 = pt[0] - gTempPos.vz / 2;
    p->y0 = pt[1] - gTempPos.vx / 2;
    p->x1 = pt[0] + gTempPos.vz / 2;
    p->y1 = pt[1] + gTempPos.vx / 2;
    p->r0 = 200;
    p->g0 = 200;
    p->b0 = 255;
    p->r1 = 200;
    p->g1 = 200;
    p->b1 = 255;
    SetLineG2(p);
    AddPrim(gCurOt + 0x11, p);
    p++;
    p->x1 = pt[0] - gTempPos.vx;
    p->y1 = pt[1] + gTempPos.vz;
    p->x0 = pt[0] - gTempPos2.vx;
    p->y0 = pt[1] + gTempPos2.vz;
    p->r0 = 100;
    p->g0 = 100;
    p->b0 = 255;
    p->r1 = 255;
    p->g1 = 255;
    p->b1 = 255;
    SetLineG2(p);
    AddPrim(gCurOt + 0x11, p);
    p++;
    p->x1 = pt[0] - gTempPos.vx;
    p->y1 = pt[1] + gTempPos.vz;
    p->x0 = pt[0] - gTempPos3.vx;
    p->y0 = pt[1] + gTempPos3.vz;
    p->r0 = 100;
    p->g0 = 100;
    p->b0 = 255;
    p->r1 = 255;
    p->g1 = 255;
    p->b1 = 255;
    SetLineG2(p);
    AddPrim(gCurOt + 0x11, p++);
    gNextPrim = p;
}

void drawCrossMarker(s16 *pos, u8 c) {
    SVECTOR unused = {0, 0, -8};
    LINE_F2 *l = gNextPrim;

    l->x0 = pos[0] - 4;
    l->y0 = pos[1] - 4;
    l->x1 = pos[0] + 4;
    l->y1 = pos[1] + 4;
    l->r0 = c;
    l->g0 = c;
    l->b0 = c;
    SetLineF2(l);
    AddPrim(gCurOt + 18, l);
    l++;
    l->x0 = pos[0] + 4;
    l->y0 = pos[1] - 4;
    l->x1 = pos[0] - 4;
    l->y1 = pos[1] + 4;
    l->r0 = c;
    l->g0 = c;
    l->b0 = c;
    SetLineF2(l);
    AddPrim(gCurOt + 18, l++);
    gNextPrim = l;
}

void drawPlusMarker(s16 *pos) {
    SVECTOR unused = {0, 0, -8};
    LINE_F2 *l = gNextPrim;

    l->x0 = pos[0] - 5;
    l->y0 = pos[1];
    l->x1 = pos[0] + 5;
    l->y1 = pos[1];
    l->r0 = 100;
    l->g0 = 100;
    l->b0 = 255;
    SetLineF2(l);
    AddPrim(gCurOt + 18, l);
    l++;
    l->x0 = pos[0];
    l->y0 = pos[1] - 5;
    l->x1 = pos[0];
    l->y1 = pos[1] + 5;
    l->r0 = 100;
    l->g0 = 100;
    l->b0 = 255;
    SetLineF2(l);
    AddPrim(gCurOt + 18, l++);
    gNextPrim = l;
}

void drawAllPaths(void) {
    s16 i;

    if (gEditMode == 2 || gEditMenuRow == 2) {
        drawPath(0, gEditPath);
        return;
    }
    i = 0x3F;
    do {
        if (i == gEditPath && (gFrameCount & 8)) {
            drawPath(0, i);
        } else {
            drawPath((i & 3) + 1, i);
        }
    } while (i--);
}

void drawPath(s16 colour, s16 idx) {
    s16 sxy[2];
    CameraPath *mesh = &gCameraPaths[idx];
    PathColor colours = D_800881B0;
    LINE_G2 *prim = gNextPrim;
    SVECTOR *pos;
    s16 i;

    for (i = 0; i < 15; i++) {
        if (!(idx == gEditPath && i + 1 == gEditSpawn) && (mesh->used[i] == 0 || mesh->used[i + 1] == 0)) {
            break;
        }
        projectPoint(&mesh->v[i], &prim->x0);
        projectPoint(&mesh->v[i + 1], &prim->x1);
        prim->r0 = colours.c[colour].c[0];
        prim->g0 = colours.c[colour].c[1];
        prim->b0 = colours.c[colour].c[2];
        prim->r1 = colours.c[colour].c[0] >> 1;
        prim->g1 = colours.c[colour].c[1] >> 1;
        prim->b1 = colours.c[colour].c[2] >> 1;
        SetLineG2(prim);
        AddPrim(gCurOt + 20, prim++);
        mesh->unk128[i] = 0;
    }
    gNextPrim = prim;
    pos = &mesh->v[i];
    projectPoint(pos, sxy);
    if (gEditWaitSpawns != 0 && idx == gEditPath) {
        drawCrossMarker(sxy, 0xFF);
        drawViewCone(sxy, mesh->rots[i].vy);
    } else {
        drawCrossMarker(sxy, 0x80);
    }
}

void drawPointNumber();
s32 evalPath(SVECTOR *a, u32 t, s32 unused, SVECTOR *pos, SVECTOR *rot);
void drawDirectionArrow();

void drawPathSpawns(void) {
    EditCursor *p;
    s16 sxy[4];
    s16 i;
    s16 r;

    p = (EditCursor *)gCurTask->vals;
    i = 0xFF;
    do {
        if (gSpawns[i].used != 0 && gEditPath == gSpawns[i].path && gEditWaitSpawns == gSpawns[i].waits) {
            projectPoint((SVECTOR *)&gSpawns[i], sxy);
            drawPlusMarker(sxy);
            drawPointNumber(&gSpawns[i], 0x100 - i);
        }
    } while (i--);
    if ((gPadMasks.triangle & *(volatile s32 *)&gPadHeld) && gEditWaitSpawns == 0) {
        evalPath(gEditPathPoints, gEditTime, 1, &gTempPos, &gTempPos2);
        p->lastPos.vx = gTempPos.vx;
        p->lastPos.vz = gTempPos.vz;
        projectPoint(&gTempPos, sxy);
        r = gTempPos2.vy;
        drawViewCone(sxy, r);
        drawDirectionArrow(sxy, r);
    }
}

s16 scaleByFrameStep(s32 n) {
    return (u16)gFrameStep * n;
}

typedef struct {
    SVECTOR *v[4];
} FaceCenter;

void getFaceCenter32(FaceCenter *f, VECTOR *out) {
    if (f->v[3] != (SVECTOR *)-1) {
        out->vx = (f->v[0]->vx + f->v[1]->vx + f->v[2]->vx + f->v[3]->vx) >> 2;
        out->vy = (f->v[0]->vy + f->v[1]->vy + f->v[2]->vy + f->v[3]->vy) >> 2;
        out->vz = (f->v[0]->vz + f->v[1]->vz + f->v[2]->vz + f->v[3]->vz) >> 2;
    } else {
        out->vx = (f->v[0]->vx + f->v[1]->vx + f->v[2]->vx) / 3;
        out->vy = (f->v[0]->vy + f->v[1]->vy + f->v[2]->vy) / 3;
        out->vz = (f->v[0]->vz + f->v[1]->vz + f->v[2]->vz) / 3;
    }
}

extern s16 gDebugValue2[];

void stepDebugValue(s32 i) {
    if (gPadMasks.right & *(volatile s32 *)&gMenuPressed) {
        if (++gDebugValue2[i] == 0x100) {
            gDebugValue2[i] = 0;
        }
    }
    if (gPadMasks.left & *(volatile s32 *)&gMenuPressed) {
        if (--gDebugValue2[i] == -1) {
            gDebugValue2[i] = 0xFF;
        }
    }
}

extern s16 gDebugValue;

void stepDebugValue2(void) {
    if (gPadMasks.right & *(volatile s32 *)&gMenuPressed) {
        if (++gDebugValue == 0x100) {
            gDebugValue = 0;
        }
    }
    if (gPadMasks.left & *(volatile s32 *)&gMenuPressed) {
        if (--gDebugValue == -1) {
            gDebugValue = 0xFF;
        }
    }
}

void drawMenuArrow(s16 x, s32 y, u8 r, u8 g, u8 b) {
    POLY_F3 *p = gNextPrim;

    p->y0 = y + 1;
    p->y1 = y + 4;
    p->y2 = y + 7;
    p->x0 = x;
    p->x1 = x + 7;
    p->x2 = x;
    SetPolyF3(p);
    p->r0 = r;
    p->g0 = g;
    p->b0 = b;
    AddPrim(gCurOt + 10, p++);
    gNextPrim = p;
}

void drawMenuArrow(s16, s32, u8, u8, u8);

void drawEditMenuArrow(void) {
    if (gPadMasks.square & *(volatile s32 *)&gPadHeld) {
        drawMenuArrow(0x12, gEditMenuRow * 8 + 0x18, 0xFF, 0, 0);
    }
}

extern int FntPrint();

extern char gLevelNames[][16];

void drawEditMenu(void) {
    RouteEditor *d = (RouteEditor *)gTaskPtrs[4]->vals;

    FntPrint("FREE\n");
    FntPrint("PATH %d\n", gEditPath);
    FntPrint("NME  %d\n", d->route);
    FntPrint("LOAD %s\n", gLevelNames[gEditLevel]);
    FntPrint("CARD \n");
    FntPrint("GROUP\n");
    FntPrint("SPEED %d\n", gEditStep);
}

void updateEditMenu(void) {
    RouteEditor *p = (RouteEditor *)gTaskPtrs[4]->vals;

    if ((gPadMasks.up & gPadPressed[0]) && gEditMenuRow != 0) {
        gEditMenuRow--;
    }
    if ((gPadMasks.down & gPadPressed[0]) && gEditMenuRow != 6) {
        gEditMenuRow++;
    }
    if (gPadMasks.right & gPadPressed[0]) {
        if (gEditMenuRow == 6) {
            if (gEditStep < 0x80) {
                gEditStep += 4;
            }
        } else if (gEditMenuRow == 1) {
            gEditPath = (gEditPath + 1) % 64;
            gEditPathPoints = gCameraPaths[gEditPath].v;
        } else if (gEditMenuRow == 2) {
            p->route = (p->route + 1) % 128;
        } else if (gEditMenuRow == 3) {
            gEditLevel = (gEditLevel + 1) % 8;
        }
    }
    if (gPadMasks.left & gPadPressed[0]) {
        if (gEditMenuRow == 6) {
            if (gEditStep > 4) {
                gEditStep -= 4;
            }
        } else if (gEditMenuRow == 1) {
            if (--gEditPath == -1) {
                gEditPath = 63;
            }
            gEditPathPoints = gCameraPaths[gEditPath].v;
        } else if (gEditMenuRow == 2) {
            if (--p->route == -1) {
                p->route = 127;
            }
        } else if (gEditMenuRow == 3) {
            if (gEditLevel == 0) {
                gEditLevel = 8;
            }
            gEditLevel--;
        }
    }
}

extern s16 gEditHolding;
extern s16 gEditMenuOpen;
extern s16 gUnusedEditReset;

void updateEditMenu(void);

void updateEditMode(void) {
    EditCursor *p = (EditCursor *)gCurTask->vals;
    RouteEditor *t = (RouteEditor *)gTaskPtrs[4]->vals;
    s32 held = gPadMasks.square & *(volatile s32 *)&gPadHeld;

    if ((gPadMasks.circle & gPadPressed[0]) && gEditHolding == 0) {
        gEditWaitSpawns = gEditWaitSpawns == 0;
        return;
    }
    if (held) {
        updateEditMenu();
        drawEditMenu();
        gEditMenuOpen = 1;
        return;
    }
    if (gEditMenuOpen == 1) {
        if (gEditMenuRow == 6) {
            gEditMode = 0;
            gEditMenuRow = 0;
            return;
        }
        if (gEditMenuRow == 4) {
            t->mode = 1;
            t->verifyState = 0;
            t->levelPart = 0;
            t->menuRow = 5;
            gEditMode = 0;
            gEditMenuRow = 0;
            return;
        }
        if (gEditMenuRow == 5) {
            t->mode = 2;
            t->verifyState = 0;
            t->levelPart = 0;
            t->menuRow = 7;
            gEditMode = 0;
            gEditMenuRow = 0;
            return;
        }
        if (gEditMenuRow == 3) {
            gLevel = gEditLevel;
            gEndReason = 3;
            gEditMode = 0;
            return;
        }
        gEditMode = gEditMenuRow;
        gEditSpawn = 0;
        if (gEditMenuRow == 1) {
            p->pos.vx = gEditPathPoints[0].vx;
            p->pos.vy = gEditPathPoints[0].vy;
            p->pos.vz = gEditPathPoints[0].vz;
            p->rot.vx = gEditPathPoints[16].vx;
            p->rot.vy = gEditPathPoints[16].vy;
            p->rot.vz = gEditPathPoints[16].vz;
        }
        gEditMenuOpen = 0;
        gEditMenuRow = 0;
        gUnusedEditReset = 0;
        if (gEditHolding != 0) {
            gEditMode = 0;
            gEditSpawn = 0;
            gEditHolding = 0;
        }
    }
    if (gEditMode == 0) {
        FntPrint("X TO GRAB\n[] FOR MENU\nPATH %d\n", gEditPath);
        return;
    }
    if (gEditHolding != 0) {
        if (gEditMode == 2) {
            FntPrint("HOLDING PROGRAM %d\n", t->route);
            FntPrint("LINKED TO PATH %d\n", gSpawns[gEditSpawn].path);
            gEditPath = gSpawns[gEditSpawn].path;
            gEditPathPoints = gCameraPaths[gEditPath].v;
        }
    } else {
        FntPrint("X TO DROP\n[] TO CUT\n");
        if (gEditMode == 2) {
            FntPrint("Program %d,\nPath %d\n", t->route, gEditPath);
        }
    }
}

void addEditSpawn(void) {
    RouteEditor *c = (RouteEditor *)gTaskPtrs[4]->vals;
    EditCursor *o = (EditCursor *)gCurTask->vals;
    s16 i = 0xFF;
    s16 t;

    do {
        if (gSpawns[i].used == 0) {
            gSpawns[i].x = o->pos.vx;
            gSpawns[i].y = o->pos.vy;
            gSpawns[i].z = o->pos.vz;
            findFloorFace(&gSpawns[i]);
            gSpawns[i].angle = o->rot.vy;
            t = c->route;
            gSpawns[i].used = -1;
            gSpawns[i].waits = gEditWaitSpawns;
            gSpawns[i].path = gEditPath;
            gSpawns[i].time = 0;
            gSpawns[i].unkC = 10;
            gSpawns[i].done = 0;
            gSpawns[i].route = t;
            return;
        }
    } while (i--);
}

typedef struct {
    u32 uv0;
    u32 pad4;
    u16 uv2;
    u16 padA;
    u16 uv3;
    u16 padE[11];
    u32 uv1c;
    u8 pad28[0x14];
} EditCursorTex;

extern SVECTOR gRelPos;

void drawEditCursor(void) {
    EditCursor *d = (EditCursor *)gCurTask->vals;
    DVECTOR xy;
    SVECTOR p;
    POLY_FT4 *prim;
    s32 dx;
    s32 dy;
    s32 dz;
    s16 sx;
    s16 stop;
    s16 sz;

    dx = d->pos.vx - d->lastPos.vx;
    dz = d->pos.vz - d->lastPos.vz;
    dy = d->pos.vy - d->lastPos.vy;
    PushMatrix();
    gRelPos.vx = dx;
    gRelPos.vy = dy;
    gRelPos.vz = dz;
    ApplyMatrix(&gViewMatrix, &gRelPos, &gTempVec);
    SetRotMatrix(&gViewMatrix);
    TransMatrix(&gViewMatrix, &gTempVec);
    SetTransMatrix(&gViewMatrix);
    RotTransPers(&gZeroVec, (s32 *)&xy, &gGteP, &gGteFlag);
    prim = (POLY_FT4 *)gNextRawFT4;
    prim->x0 = xy.vx - 4;
    prim->x1 = xy.vx + 4;
    prim->x2 = xy.vx - 4;
    prim->x3 = xy.vx + 4;
    prim->y0 = xy.vy - 4;
    prim->y1 = xy.vy - 4;
    prim->y2 = xy.vy + 4;
    prim->y3 = xy.vy + 4;
    *(u32 *)&prim->u0 = *(u32 *)&gTexInfo[1].u0;
    *(u32 *)&prim->u1 = ((EditCursorTex *)gTexInfo)[1].uv1c;
    *(u16 *)&prim->u2 = ((EditCursorTex *)gTexInfo)[1].uv2;
    *(u16 *)&prim->u3 = ((EditCursorTex *)gTexInfo)[1].uv3;
    AddPrim(gCurOt + 20, gNextRawFT4++);
    drawDirectionArrow(&xy, d->rot.vy);
    PopMatrix();
    if (d->freeCam == 0) {
        sx = 0x400;
        sz = 0x400;
        do {
            p.vy = d->lastPos.vy;
            p.vx = d->lastPos.vx;
            p.vz = d->lastPos.vz;
            stop = -1;
            if (xy.vy < 0x50) {
                p.vz += sz;
            } else if (xy.vy > 0x8C) {
                p.vz -= sz;
            }
            if (xy.vx < gScreenWidth / 2 - 0x50) {
                p.vx += sx;
            } else if (xy.vx > gScreenWidth / 2 + 0x50) {
                p.vx -= sx;
            }
            gRelPos.vx = d->pos.vx - p.vx;
            gRelPos.vy = d->pos.vy - p.vy;
            gRelPos.vz = d->pos.vz - p.vz;
            ApplyMatrix(&gViewMatrix, &gRelPos, &gTempVec);
            SetRotMatrix(&gViewMatrix);
            TransMatrix(&gViewMatrix, &gTempVec);
            SetTransMatrix(&gViewMatrix);
            RotTransPers(&gZeroVec, (s32 *)&xy, &gGteP, &gGteFlag);
            if (xy.vy < 0x50) {
                sz >>= 1;
                stop = 0;
            } else if (xy.vy > 0x8C) {
                sz >>= 1;
                stop = 0;
            }
            if (xy.vx < gScreenWidth / 2 - 0x50) {
                sx >>= 1;
                stop = 0;
            } else if (xy.vx > gScreenWidth / 2 + 0x50) {
                sx >>= 1;
                stop = 0;
            }
            if (sx == 0) {
                p.vx = d->pos.vx;
                d->lastPos.vx = p.vx;
            }
            if (sz == 0) {
                p.vz = d->pos.vz;
                d->lastPos.vz = p.vz;
            }
        } while (stop == 0);
        d->lastPos.vy = p.vy;
        if (sx != 0) {
            d->lastPos.vx = p.vx;
        }
        if (sz != 0) {
            d->lastPos.vz = p.vz;
        }
    }
}

void moveLevel(s32 dx, s32 dy, s32 dz);
void scaleLevel(void);
s16 scaleByFrameStep(s32 n);

void moveEditCursor(void) {
    EditCursor *p = (EditCursor *)gCurTask->vals;
    RouteEditor *hud = (RouteEditor *)gTaskPtrs[4]->vals;
    SVECTOR a = {0, 0, 64};
    SVECTOR b = {0, 0, -64};
    SVECTOR c = {64, 0, 0};
    SVECTOR d = {-64, 0, 0};

    if (gPadMasks.square & *(volatile s32 *)&gPadHeld) {
        return;
    }
    if (gPadMasks.circle & *(volatile s32 *)&gPadHeld) {
        return;
    }
    if (gPadMasks.triangle & *(volatile s32 *)&gPadHeld) {
        return;
    }
    if (hud->mode != 0) {
        return;
    }
    if (p->freeCam == 0) {
        if ((gPadMasks.cross & gPad2Held) && (gPadMasks.cross & *(volatile s32 *)&gPadHeld)) {
            if (gFrameCount & 8) {
                drawText(0x100, 0x78, "MOVE ALL", 2000, 800, gColorRed, gColorRed);
            }
            if (gPadMasks.up & gPadPressed[0]) {
                moveLevel(0, 0, gEditStep);
                p->pos.vz += gEditStep;
            }
            if (gPadMasks.down & gPadPressed[0]) {
                moveLevel(0, 0, -gEditStep);
                p->pos.vz -= gEditStep;
            }
            if (gPadMasks.right & gPadPressed[0]) {
                moveLevel(-gEditStep, 0, 0);
                p->pos.vx -= gEditStep;
            }
            if (gPadMasks.left & gPadPressed[0]) {
                moveLevel(gEditStep, 0, 0);
                p->pos.vx += gEditStep;
            }
        } else {
            if (gPadMasks.up & *(volatile s32 *)&gPadHeld) {
                p->pos.vz += scaleByFrameStep(gEditStep);
            }
            if (gPadMasks.down & *(volatile s32 *)&gPadHeld) {
                p->pos.vz -= scaleByFrameStep(gEditStep);
            }
            if (gPadMasks.right & *(volatile s32 *)&gPadHeld) {
                p->pos.vx -= scaleByFrameStep(gEditStep);
            }
            if (gPadMasks.left & *(volatile s32 *)&gPadHeld) {
                p->pos.vx += scaleByFrameStep(gEditStep);
            }
        }
    } else {
        if ((gPadMasks.cross & gPad2Held) && (gPadMasks.cross & *(volatile s32 *)&gPadHeld)) {
            if (gFrameCount & 8) {
                drawText(0x100, 0x78, "MOVE UP DOWN", 2000, 800, gColorRed, gColorRed);
            }
            if (gPadMasks.right & gPadPressed[0]) {
                scaleLevel();
            }
            if (gPadMasks.up & gPadPressed[0]) {
                moveLevel(0, gEditStep, 0);
                p->pos.vy += gEditStep;
            }
            if (gPadMasks.down & gPadPressed[0]) {
                moveLevel(0, -gEditStep, 0);
                p->pos.vy -= gEditStep;
            }
        } else if (gEditMode != 0) {
            if (gPadMasks.up & *(volatile s32 *)&gPadHeld) {
                p->pos.vy += gEditStep;
            }
            if (gPadMasks.down & *(volatile s32 *)&gPadHeld) {
                p->pos.vy -= gEditStep;
            }
            if (gPadMasks.triangle & *(volatile s32 *)&gPadHeld) {
                findFloorFace(&p->pos);
            }
        } else {
            if (gPadMasks.up & *(volatile s32 *)&gPadHeld) {
                transformPointZYX(&gCameraRot, &a, &p->pos, &p->pos);
            }
            if (gPadMasks.down & *(volatile s32 *)&gPadHeld) {
                transformPointZYX(&gCameraRot, &b, &p->pos, &p->pos);
            }
            if (gPadMasks.right & *(volatile s32 *)&gPadHeld) {
                transformPointZYX(&gCameraRot, &d, &p->pos, &p->pos);
            }
            if (gPadMasks.left & *(volatile s32 *)&gPadHeld) {
                transformPointZYX(&gCameraRot, &c, &p->pos, &p->pos);
            }
        }
    }
    if (gPadMasks.l2 & *(volatile s32 *)&gPadHeld) {
        p->rot.vy += scaleByFrameStep(32);
    }
    if (gPadMasks.r2 & *(volatile s32 *)&gPadHeld) {
        p->rot.vy -= scaleByFrameStep(32);
    }
    if (gPadMasks.l1 & *(volatile s32 *)&gPadHeld) {
        p->rot.vx += scaleByFrameStep(16);
    }
    if (gPadMasks.r1 & *(volatile s32 *)&gPadHeld) {
        p->rot.vx -= scaleByFrameStep(16);
    }
}

void storeEditCursor(void) {
    EditCursor *src = (EditCursor *)gCurTask->vals;
    RouteEditor *cfg = (RouteEditor *)gTaskPtrs[4]->vals;
    SVECTOR *v;
    SpawnPoint *o;

    if (gEditMode == 1) {
        v = &gEditPathPoints[gEditSpawn];
        v->vx = src->pos.vx;
        v->vy = src->pos.vy;
        v->vz = src->pos.vz;
        v[16].vx = src->rot.vx;
        v[16].vy = src->rot.vy;
        v[16].vz = src->rot.vz;
    }
    if (gEditMode == 2 && gEditHolding != 0) {
        o = &gSpawns[gEditSpawn];
        o->x = src->pos.vx;
        o->y = src->pos.vy;
        o->z = src->pos.vz;
        o->angle = src->rot.vy;
        o->route = cfg->route;
    }
}

void editorTask(void);

void playTask(void) {
    RouteEditor *p = (RouteEditor *)gTaskPtrs[4]->vals;

    if (gQuitRequested != 0) {
        gQuitRequested = 0;
        gOptions->debugMode = 1;
        removeTasksByFlags(0x12);
        initVoices();
        p->mode = 0;
        gEditMode = 0;
        gEditMenuOpen = 0;
        gEditWaitSpawns = 0;
        gDebugValue = 0;
        gEditMenuRow = 0;
        gGameMode = 1;
        if (gCurTask->func == gDeadTaskFunc) {
            TRAP();
        } else {
            gCurTask->func = editorTask;
        }
    }
}

extern void loadPcLevel(s32 n);

void updatePcFiles(void) {
    u16 *key;

    if (((RouteEditor *)gTaskPtrs[4]->vals)->active == 0) {
        if (*(volatile s32 *)&gMenuPressed & *(key = &gPadMasks.r1)) {
            gPcFileSlot = 0;
        }
        if (*key & *(volatile s32 *)&gPad2Held) {
            FntPrint("X TO SAVE %d\n", gPcFileSlot);
            if (gPadMasks.cross & *(volatile s32 *)&gPad2Held) {
                savePcLevel(gPcFileSlot);
            }
        }
        if (gPadMasks.l1 & *(volatile s32 *)&gPad2Held) {
            FntPrint("A TO LOAD %d\n", gPcFileSlot);
            if (gPadMasks.triangle & *(volatile s32 *)&gPad2Held) {
                loadPcLevel(gPcFileSlot);
            }
        }
        if (gPadMasks.right & *(volatile s32 *)&gMenuPressed) {
            gPcFileSlot = (gPcFileSlot + 1) % 9;
        }
        if (gPadMasks.left & *(volatile s32 *)&gMenuPressed) {
            gPcFileSlot = absInt(gPcFileSlot - 1) % 9;
        }
    }
}

void deletePathPoint(idx, n)
s16 idx;
s16 n;
{
    CameraPath *m;
    s16 k;

    m = &gCameraPaths[idx];
    if (n == 0) {
        k = 15;
        do {
            m->v[k].vx = 0;
            m->v[k].vy = 0;
            m->v[k].vz = 0;
            m->rots[k].vx = 0;
            m->rots[k].vy = 0;
            m->rots[k].vz = 0;
            m->used[k] = 0;
            m->speeds[k] = 1;
            m->unk128[k] = 0;
        } while (k--);
        k = 255;
        do {
            if (gSpawns[k].path == idx) {
                gSpawns[k].used = 0;
            }
        } while (k--);
        m->kind = 0;
        return;
    }
    for (k = n; k < 15; k++) {
        m->v[k].vx = m->v[k + 1].vx;
        m->v[k].vy = m->v[k + 1].vy;
        m->v[k].vz = m->v[k + 1].vz;
        m->rots[k].vx = m->rots[k + 1].vx;
        m->rots[k].vy = m->rots[k + 1].vy;
        m->rots[k].vz = m->rots[k + 1].vz;
        m->used[k] = m->used[k + 1];
        m->speeds[k] = m->speeds[k + 1];
        m->unk128[k] = m->unk128[k + 1];
    }
    m->v[k].vx = 0;
    m->v[k].vy = 0;
    m->v[k].vz = 0;
    m->rots[k].vx = 0;
    m->rots[k].vy = 0;
    m->rots[k].vz = 0;
    m->used[k] = 0;
    m->speeds[k] = 1;
    m->unk128[k] = 0;
}

extern s32 gDebugFont;
extern s32 gDebugFont3;
extern s16 gDrawView;
extern s16 gEditHolding;
extern s32 gScore;
extern s32 gPendingScore;
void clearSparePaths(void);
void drawMapTopDown(void);
void drawEditCursor(void);
void drawMap();
void FntFlush();

void editorTask(void) {
    EditCursor *p = (EditCursor *)gCurTask->vals;
    struct Task *t;
    s16 *hud = (s16 *)gTaskPtrs[4]->vals;
    s16 start;

    if (gPadMasks.select & gPadPressed[0]) {
        p->freeCam = p->freeCam == 0;
    }
    if (gDebugFont2 == 0) {
        ResetGraph(1);
        FntLoad(0, 0x100);
        FntOpen(0x18, 0x18, 0x64, 0x40, 1, 200);
        gDebugFont2 = FntOpen(0x14, 0x78, 0x64, 0x58, 1, 0xA0);
        gDebugFont = FntOpen(gScreenWidth - 0x140, 0x78, 0xF0, 0x58, 1, 0xA0);
    }
    FntFlush(gDebugFont3);
    if ((gPadMasks.square & *(volatile s32 *)&gPadHeld) && (gPadMasks.circle & *(volatile s32 *)&gPadHeld) && (gPadMasks.square & gPad2Held) && (gPadMasks.circle & gMenuPressed)) {
        clearSparePaths();
    }
    if (*hud == 0) {
        if (gPadMasks.r2 & *(volatile s32 *)&gPad2Held) {
            p->lastPos.vy += 0x40;
        }
        if (gPadMasks.l2 & *(volatile s32 *)&gPad2Held) {
            p->lastPos.vy -= 0x40;
        }
    }
    if (*hud != 0) {
        if (!(*(volatile s32 *)&gPad2Held & 0xF0F0)) {
            p->repeatDelay = 5;
        } else if (p->repeatDelay-- < 0) {
            p->repeatDelay = 0;
            *(volatile s32 *)&gPad2Held = 0;
        }
    }
    updatePcFiles();
    if (gEditWaitSpawns != 0) {
        drawPathBar(gEditTime, 240000, 0, 0, 0xA0);
    } else {
        drawPathBar(gEditTime, ((CameraPath *)gEditPathPoints)->length, 0, 0xA0, 0);
    }
    if (gEditMode == 1) {
        measurePath();
    }
    if (p->freeCam != 0) {
        if (gDrawView == 1) {
            gDrawView = 2;
        } else {
            gDrawView = 1;
        }
    }
    if (gDrawView != 1) {
        updateEditMode();
    } else {
        updateEditMode();
        drawEditMenuArrow();
    }
    updateEditTime();
    if ((gPadMasks.circle & gPadPressed[0]) && (gPadMasks.cross & *(volatile s32 *)&gPadHeld) && gEditHolding != 0) {
        if (gEditMode == 2) {
            gEditHolding = 0;
            gEditMode = 0;
            gSpawns[gEditSpawn].used = 0;
        }
        if (gEditMode == 1) {
            deletePathPoint(gEditPath, gEditSpawn);
            gEditHolding = 0;
            gEditMode = 0;
            gEditSpawn = 0;
        }
    }
    if (gPadMasks.cross & gPadPressed[0]) {
        if (gEditMode == 0) {
            pickNearestItem();
            loadEditCursor();
            gEditHolding = -1;
        } else if (gEditMode == 1) {
            if (gEditSpawn < 15) {
                ((CameraPath *)gEditPathPoints)->used[gEditSpawn] = 1;
                gEditSpawn++;
                if (((CameraPath *)gEditPathPoints)->used[gEditSpawn] != 0) {
                    p->pos.vx = gEditPathPoints[gEditSpawn].vx;
                    p->pos.vy = gEditPathPoints[gEditSpawn].vy;
                    p->pos.vz = gEditPathPoints[gEditSpawn].vz;
                    p->rot.vx = gEditPathPoints[gEditSpawn + 16].vx;
                    p->rot.vy = gEditPathPoints[gEditSpawn + 16].vy;
                    p->rot.vz = gEditPathPoints[gEditSpawn + 16].vz;
                } else {
                    findFloorFace(&p->pos);
                    gEditPathPoints[gEditSpawn].vx = p->pos.vx;
                    gEditPathPoints[gEditSpawn].vy = p->pos.vy;
                    gEditPathPoints[gEditSpawn].vz = p->pos.vz;
                    gEditPathPoints[gEditSpawn + 16].vx = p->rot.vx;
                    gEditPathPoints[gEditSpawn + 16].vy = p->rot.vy;
                    gEditPathPoints[gEditSpawn + 16].vz = p->rot.vz;
                }
            }
        } else if (gEditMode == 2) {
            addEditSpawn();
        }
    }
    if (!(gPadMasks.cross & *(volatile s32 *)&gPadHeld) && gEditHolding != 0) {
        gEditHolding = 0;
        gEditMode = 0;
        gEditSpawn = 0;
    }
    moveEditCursor();
    storeEditCursor();
    if (gPadTypes == 2) {
        start = gPadPressed[0] & gPadMasks.mouseLeft;
    } else if (gPadTypes == 1) {
        start = gPadPressed[0] & gPadMasks.start;
    } else {
        start = 0;
    }
    if (start) {
        gGameMode = 3;
        createTask(drawMapTask, 3, 4);
        gTaskPtrs[2] = (struct Task *)createTask(initPlayer, 3, 0x3B4);
        t = gCurTask;
        *hud = 0;
        gPadPressed[0] = 0;
        gPadPressedMapped[0] = 0;
        gScore = 0;
        gPendingScore = 0;
        if (t->func == gDeadTaskFunc) {
            TRAP();
        } else {
            t->func = playTask;
        }
    }
    if (p->freeCam == 0) {
        gCameraRot.vy = 0;
        gCameraRot.vx = -0x400;
        gCameraRot.vz = 0;
        gCameraPos.vx = p->lastPos.vx;
        gCameraPos.vy = p->lastPos.vy;
        gCameraPos.vz = p->lastPos.vz;
        updateViewMatrix();
        drawMapTopDown();
        drawEditCursor();
    } else {
        if ((gPadMasks.triangle & *(volatile s32 *)&gPadHeld) && gEditWaitSpawns != 0) {
            evalPath(gEditPathPoints, gEditTime, 1, &gCameraPos, &gCameraRot);
        } else {
            gCameraRot.vx = p->rot.vx;
            gCameraRot.vy = p->rot.vy;
            gCameraRot.vz = p->rot.vz;
            gCameraPos.vx = p->pos.vx;
            gCameraPos.vy = p->pos.vy;
            gCameraPos.vz = p->pos.vz;
        }
        gCameraPos.vy += 0x100;
        updateViewMatrix();
        drawMap();
    }
    drawAllPaths();
    drawPathSpawns();
}

extern CameraKind gCameraKinds[];

extern void FntFlush();

void editPathKind(void) {
    FntPrint(gDebugFont2, "PATH %d\n\n", gEditPath);
    FntPrint(gDebugFont2, "TYPE:\n%s\n", gCameraKinds[((CameraPath *)gEditPathPoints)->kind].name);
    FntFlush(gDebugFont2);
    if (gPadMasks.circle & *(volatile s32 *)&gMenuPressed) {
        ((CameraPath *)gEditPathPoints)->kind = (((CameraPath *)gEditPathPoints)->kind + 1) % 9;
    }
    if (gPadMasks.square & *(volatile s32 *)&gMenuPressed) {
        if (--((CameraPath *)gEditPathPoints)->kind < 0) {
            ((CameraPath *)gEditPathPoints)->kind = 8;
        }
    }
}

typedef struct {
    u8 pad0[0xE];
    s16 page;
} OpMenu;

extern OpPage gOpPages[];
extern s16 gOpMenuLength;

void printOpMenu(void) {
    OpMenu *v;
    s16 i;

    v = (OpMenu *)gCurTask->vals;
    FntPrint(gDebugFont2, "%s\n\n", gOpPages[v->page].name);
    for (i = 0; gOpPages[v->page].items[i].name[0] != 0; i++) {
        FntPrint(gDebugFont2, "%s\n", gOpPages[v->page].items[i].name);
    }
    gOpMenuLength = i - 2;
}

typedef struct {
    u8 pad0[0x80];
    s16 name[0x20];
} RouteName;

void printRouteName(s32 id, s16 row, s16 len) {
    s16 i;
    u16 ch;

    for (i = 0; i < len; i++) {
        ch = ((RouteName *)gRoutes)[row].name[i];
        if (((RouteName *)gRoutes)[row].name[i] == 0) {
            ((RouteName *)gRoutes)[row].name[i] = ' ';
            ch = ' ';
        }
        FntPrint(id, "%c", (u8)ch);
    }
}

typedef struct {
    u8 pad0[0xA];
    s16 top;
    s16 row;
} RouteCursor;

typedef struct {
    s16 code[0x20];
    s16 arg[0x20];
    s16 name[0x20];
} CamScript;

extern s32 gBonusScores[];
extern VehicleKind gVehicleKinds[];
extern char gAttackNames[][16];
extern char gRouteOpNames[][16];
extern char gModelNames[][16];
extern char gGunNames[][12];
extern char gBulletNames[][16];
extern char gCheatNames[][16];
extern MoveKind gMoveKinds[];
extern AnimKind gAnimKinds[];
extern SpinKind gSpinKinds[];
extern char gEffectNames[][16];
extern PathSpeed gPathSpeeds[];
extern PickupKind gPickupKinds[];
extern Look gLooks[];
extern char *gBonusNames[];
extern s16 gRouteOpCount;
extern s16 gUnusedRouteRows;

void printRoute(void) {
    RouteCursor *d = (RouteCursor *)gTaskPtrs[4]->vals;
    s16 row = d->row;
    s16 n;
    s16 code;
    s16 val;
    s16 prev;
    s16 k;

    if (row == 0) {
        FntPrint(gDebugFont, "CAMERA PROGRAM ");
        FntPrint(gDebugFont, "FINAL");
        FntPrint(gDebugFont, "\n\n");
    } else if (row == 0x7F) {
        FntPrint(gDebugFont, "DEMO PROGRAM\n\n");
    } else {
        if (row < 100) {
            FntPrint(gDebugFont, "0");
        }
        if (row < 10) {
            FntPrint(gDebugFont, "0");
        }
        FntPrint(gDebugFont, "%d ", row);
        printRouteName(gDebugFont, d->row, 16);
        FntPrint(gDebugFont, "\n\n");
    }
    n = 0;
    do {
        code = ((CamScript *)gRoutes)[d->row].code[n + d->top];
        val = ((CamScript *)gRoutes)[d->row].arg[n + d->top];
        if ((s16)(n + (s16)(d->top + 1)) < 10) {
            FntPrint(gDebugFont, " %d", n + 1 + d->top);
        } else {
            FntPrint(gDebugFont, "%d", n + 1 + d->top);
        }
        if (code == 0) {
            FntPrint(gDebugFont, " END OF CODE\n");
            break;
        }
        if (prev == 8 || prev == 9 || prev == 0x14 || prev == 0x2C) {
            FntPrint(gDebugFont, " ->%s", gRouteOpNames[code]);
        } else {
            FntPrint(gDebugFont, "%s", gRouteOpNames[code]);
        }
        if (code == 0x32) {
            if (val > 10) {
                val = 10;
            }
            if (val < 0) {
                val = 0;
            }
            FntPrint(gDebugFont, " %d PERCENT\n", val * 10);
            ((CamScript *)gRoutes)[d->row].arg[n + d->top] = val;
        } else if (code == 0x39) {
            k = val % 5;
            FntPrint(gDebugFont, " %s\n", gVehicleKinds[k].name);
            ((CamScript *)gRoutes)[d->row].arg[n + d->top] = k;
        } else if (code == 0x16) {
            FntPrint(gDebugFont, " %s\n", gModelNames[val]);
        } else if (code == 0x1A) {
            if (val == 0) {
                val = 13;
            }
            val = (val - 1) % 13;
            FntPrint(gDebugFont, " %d\n", gBonusScores[val]);
            val++;
            ((CamScript *)gRoutes)[d->row].arg[n + d->top] = val;
        } else if (code == 0x3B) {
            if (val == 0) {
                val = 4;
            }
            val = val % 5;
            FntPrint(gDebugFont, " %s\n", gBulletNames[val]);
            ((CamScript *)gRoutes)[d->row].arg[n + d->top] = val;
        } else if (code == 0x3A) {
            if (val == 0) {
                val = 8;
            }
            if (val == 9) {
                val = 1;
            }
            FntPrint(gDebugFont, " %s\n", gGunNames[val]);
            ((CamScript *)gRoutes)[d->row].arg[n + d->top] = val;
        } else if (code == 0x3C) {
            if (val == 0) {
                val = 1;
            }
            FntPrint(gDebugFont, " %d secs\n", 4800 / (val * 5));
            ((CamScript *)gRoutes)[d->row].arg[n + d->top] = val;
        } else if (code == 0x2D) {
            if (val == 0) {
                val = 6;
            }
            val = (val - 1) % 6;
            FntPrint(gDebugFont, " %s\n", gAttackNames[val]);
            val++;
            ((CamScript *)gRoutes)[d->row].arg[n + d->top] = val;
        } else if (code == 0x2C) {
            if (val == 0) {
                val = 3;
            }
            val = (val - 1) % 3;
            FntPrint(gDebugFont, " %d\n", val + 1);
            val++;
            ((CamScript *)gRoutes)[d->row].arg[n + d->top] = val;
        } else if (code == 0x5) {
            if (val == 0) {
                val = 10;
            }
            val = (val - 1) % 10;
            FntPrint(gDebugFont, " %s\n", gMoveKinds[val].name);
            val++;
            ((CamScript *)gRoutes)[d->row].arg[n + d->top] = val;
        } else if (code == 0x2A) {
            if (val == 0) {
                val = 24;
            }
            k = (val - 1) % 2;
            if (k) {
                FntPrint(gDebugFont, " Off\n");
            } else {
                FntPrint(gDebugFont, " On\n");
            }
            ((CamScript *)gRoutes)[d->row].arg[n + d->top] = k + 1;
        } else if (code == 0x28) {
            if (val == 0) {
                val = 24;
            }
            val = (val - 1) % 24;
            FntPrint(gDebugFont, " %s\n", gLooks[val].name);
            val++;
            ((CamScript *)gRoutes)[d->row].arg[n + d->top] = val;
        } else if (code == 0x31 || code == 0x34 || code == 0x38) {
            FntPrint(gDebugFont, "\n");
        } else if (code == 0x17 || code == 0x19) {
            if (val == 0) {
                val = 88;
            }
            val = (val - 1) % 88;
            FntPrint(gDebugFont, " %s\n", gAnimKinds[val].name);
            val++;
            ((CamScript *)gRoutes)[d->row].arg[n + d->top] = val;
        } else if (code == 0xC || code == 0x22) {
            if (val == 0) {
                val = 8;
            }
            val = (val - 1) % 8;
            FntPrint(gDebugFont, " %s\n", gPathSpeeds[val].name);
            val++;
            ((CamScript *)gRoutes)[d->row].arg[n + d->top] = val;
        } else if (code == 0x23) {
            if (val == 0) {
                val = 24;
            }
            val = (val - 1) % 24;
            FntPrint(gDebugFont, " %s\n", gBonusNames[val]);
            val++;
            ((CamScript *)gRoutes)[d->row].arg[n + d->top] = val;
        } else if (code == 0x1) {
            if (val == 0) {
                val = 28;
            }
            val = (val - 1) % 28;
            FntPrint(gDebugFont, " %s\n", gPickupKinds[val].name);
            val++;
            ((CamScript *)gRoutes)[d->row].arg[n + d->top] = val;
        } else if (code == 0x21) {
            if (val == 0) {
                val = 8;
            }
            val = (val - 1) % 8;
            FntPrint(gDebugFont, " %s\n", gSpinKinds[val].name);
            val++;
            ((CamScript *)gRoutes)[d->row].arg[n + d->top] = val;
        } else if (code == 0x24 || code == 0x25 || code == 0x26) {
            FntPrint(gDebugFont, " %d\n", (val - 1) * 10);
        } else if (code == 0x42 || code == 0x43) {
            FntPrint(gDebugFont, " %d\n", val * 128);
        } else if (code == 0x46) {
            FntPrint(gDebugFont, " %d\n", val * 100);
        } else if (code == 0x1F || code == 0x20) {
            if (val == 0) {
                val = 14;
            }
            val = (val - 1) % 14;
            FntPrint(gDebugFont, " %s\n", gCheatNames[val]);
            val++;
            ((CamScript *)gRoutes)[d->row].arg[n + d->top] = val;
        } else if (code == 0x15) {
            if (val == 0) {
                val = 12;
            }
            val = (val - 1) % 12;
            FntPrint(gDebugFont, " %s\n", gEffectNames[val]);
            val++;
            ((CamScript *)gRoutes)[d->row].arg[n + d->top] = val;
        } else if (code == 0xA) {
            if (val == -1) {
                val = 19;
            }
            k = val % 20;
            if (k == 19) {
                FntPrint(gDebugFont, " WON\n");
            } else if (k == 18) {
                FntPrint(gDebugFont, " DEBUG\n");
            } else {
                FntPrint(gDebugFont, " %d\n", k);
            }
            ((CamScript *)gRoutes)[d->row].arg[n + d->top] = k;
        } else if (code == 0x2) {
            k = val & 0xF;
            FntPrint(gDebugFont, "%dx%d\n", (val & 3) + 1, (k >> 2) + 1);
            ((CamScript *)gRoutes)[d->row].arg[n + d->top] = k;
        } else if (code == 0x7 || code == 0x2E) {
            if (val <= 0) {
                val = 1;
            }
            FntPrint(gDebugFont, " %d\n", val - 1);
        } else if (code == 0x6 || code == 0x30) {
            if (val <= 0) {
                val = 0x80;
            }
            FntPrint(gDebugFont, " %d (", val - 1);
            printRouteName(gDebugFont, val - 1, 8);
            FntPrint(gDebugFont, ")\n");
        } else if (code == 0xD || code == 0x3D) {
            if (val <= 0) {
                val = 0x80;
            }
            FntPrint(gDebugFont, " %d (", val);
            printRouteName(gDebugFont, val, 8);
            FntPrint(gDebugFont, ")\n");
        } else if (code == 0x10) {
            if (val > 0) {
                FntPrint(gDebugFont, " TO FLOOR\n");
            } else {
                FntPrint(gDebugFont, " MOVE %d\n", val * 10);
            }
        } else if (code == 0xF || code == 0x36) {
            FntPrint(gDebugFont, "\n");
        } else {
            FntPrint(gDebugFont, " %d\n", val);
        }
        prev = code;
        if (code == 0) {
            break;
        }
        n++;
    } while (n < 8);
    gUnusedRouteRows = n;
    n = 0;
    while (((CamScript *)gRoutes)[d->row].code[n] != 0) {
        n++;
    }
    gRouteOpCount = n;
}

void printCardMenu(void) {
    RouteEditor *p = (RouteEditor *)gCurTask->vals;
    char name[8];

    strcpy(name, gLevelNames[p->level]);
    name[4] = p->levelPart + '1';
    name[5] = '\0';
    FntPrint(gDebugFont2, "CARD \n\n");
    FntPrint(gDebugFont2, "LOAD %s\n", gCardFiles[p->file]);
    FntPrint(gDebugFont2, "SAVE %s\n", name);
    if (p->verifyState == 0) {
        FntPrint(gDebugFont2, "VERIFY %s\n", name);
    } else if (p->verifyState == 1) {
        FntPrint(gDebugFont2, "VERIFIED OK\n", name);
    } else if (p->verifyState == 2) {
        FntPrint(gDebugFont2, "VERIFY FAIL\n", name);
    }
    FntPrint(gDebugFont2, "UPDATE DIR\n");
    FntPrint(gDebugFont2, "DEL %s\n", gCardFiles[p->file]);
    FntPrint(gDebugFont2, "EXIT\n");
    drawMenuArrow(0xD, p->menuRow * 8 + 0x88, 0, 0xFF, 0);
}

void printGroupMenu(void) {
    RouteEditor *p = (RouteEditor *)gCurTask->vals;
    char name[8];

    strcpy(name, "GROUP");
    name[5] = p->levelPart + 'A';
    name[6] = '\0';
    FntPrint(gDebugFont2, "GROUPS\n\n");
    FntPrint(gDebugFont2, "LOAD %s\n", gCardFiles[p->file]);
    FntPrint(gDebugFont2, "SAVE %s\n", name);
    if (p->verifyState == 0) {
        FntPrint(gDebugFont2, "VRFY %s\n", name);
    } else if (p->verifyState == 1) {
        FntPrint(gDebugFont2, "VERIFIED OK\n", name);
    } else if (p->verifyState == 2) {
        FntPrint(gDebugFont2, "VERIFY FAIL\n", name);
    }
    FntPrint(gDebugFont2, "UPDATE DIR\n");
    FntPrint(gDebugFont2, "DEL %s\n", gCardFiles[p->file]);
    FntPrint(gDebugFont2, "G START %d\n", p->firstRoute);
    FntPrint(gDebugFont2, "G END   %d\n", p->lastRoute);
    FntPrint(gDebugFont2, "EXIT\n");
    drawMenuArrow(0xD, p->menuRow * 8 + 0x88, 0, 0xFF, 0);
}

INCLUDE_RODATA("asm/dh2/nonmatchings/game_3DE84", D_8008839C);

s16 gCopiedRoute = -1;

s16 gUnusedCopyFlag = 0;

extern s32 gDebugFont;
extern char D_8008839C[];

void printCardFiles(void) {
    s16 i;

    FntPrint(gDebugFont, D_8008839C);
    for (i = 0; gCardFiles[i][0] != 0; i++) {
        FntPrint(gDebugFont, "%s\n", gCardFiles[i]);
    }
}

void updateCardMenu(void) {
    RouteEditor *p = (RouteEditor *)gCurTask->vals;
    char name[8];

    strcpy(name, gLevelNames[p->level]);
    name[4] = p->levelPart + '1';
    name[5] = '\0';
    printCardMenu();
    printCardFiles();
    FntFlush(gDebugFont2);
    FntFlush(gDebugFont);
    if (gPadMasks.right & gPadPressed[0]) {
        if (p->menuRow == 0 || p->menuRow == 4) {
            p->file++;
            if (gCardFiles[p->file][0] == 0) {
                p->file--;
            }
        } else {
            p->levelPart++;
            if (p->levelPart == 4) {
                p->level++;
                p->levelPart = 0;
                if (p->level == 8) {
                    p->level = 0;
                }
            }
        }
    }
    if (gPadMasks.left & gPadPressed[0]) {
        if (p->menuRow == 0 || p->menuRow == 4) {
            if (p->file != 0) {
                p->file--;
            }
        } else {
            p->levelPart--;
            if (p->levelPart < 0) {
                p->level--;
                p->levelPart = 0;
                if (p->level == -1) {
                    p->level = 7;
                }
            }
        }
    }
    if (gPadMasks.down & gPadPressed[0]) {
        if (p->menuRow < 5) {
            p->menuRow++;
        }
    }
    if (gPadMasks.up & gPadPressed[0]) {
        if (p->menuRow > 0) {
            p->menuRow--;
        }
    }
    if (gPadMasks.cross & gPadPressed[0]) {
        switch (p->menuRow) {
        case 0:
            if (gCardFiles[p->file][0] != 0) {
                loadLevelFile(gCardFiles[p->file]);
                p->mode = 0;
            }
            break;
        case 1:
            p->file = 0;
            saveLevelFile(name);
            listCardFiles(0);
            break;
        case 2:
            verifyLevelFile(name);
            break;
        case 3:
            p->file = 0;
            listCardFiles(0);
            break;
        case 4:
            if (gCardFiles[p->file][0] != 0) {
                removeCardFile(gCardFiles[p->file], 0);
                listCardFiles(0);
            }
            break;
        case 5:
            p->mode = 0;
            break;
        }
    }
}

void printRoute(void);
void verifyLevelFile(char *name);
void removeCardFile(char *name, s16 n);
void listCardFiles(s16 port);

void updateGroupMenu(void) {
    RouteEditor *p = (RouteEditor *)gCurTask->vals;
    char name[8];

    strcpy(name, "GROUP");
    name[5] = p->levelPart + 'A';
    name[6] = '\0';
    printGroupMenu();
    if (p->menuRow != 5 && p->menuRow != 6) {
        printCardFiles();
    }
    if (p->menuRow == 5) {
        p->routeRow = 0;
        p->route = p->firstRoute;
        printRoute();
    }
    if (p->menuRow == 6) {
        p->routeRow = 0;
        p->route = p->lastRoute;
        printRoute();
    }
    FntFlush(gDebugFont2);
    FntFlush(gDebugFont);
    if (gPadMasks.right & gPadPressed[0]) {
        if (p->menuRow == 5) {
            if (p->firstRoute < p->lastRoute) {
                p->firstRoute++;
            }
        } else if (p->menuRow == 6) {
            if (p->lastRoute < 0x80) {
                p->lastRoute++;
            }
        } else if (p->menuRow == 0 || p->menuRow == 3) {
            p->file++;
            if (gCardFiles[p->file][0] == 0) {
                p->file--;
            }
        } else {
            p->levelPart++;
            if (p->levelPart == 26) {
                p->levelPart = 0;
            }
        }
    }
    if (gPadMasks.left & gPadPressed[0]) {
        if (p->menuRow == 5) {
            if (p->firstRoute > 0) {
                p->firstRoute--;
            }
        } else if (p->menuRow == 6) {
            if (p->firstRoute < p->lastRoute) {
                p->lastRoute--;
            }
        } else if (p->menuRow == 0 || p->menuRow == 3) {
            if (p->file != 0) {
                p->file--;
            }
        } else {
            p->levelPart--;
            if (p->levelPart < 0) {
                p->levelPart = 25;
            }
        }
    }
    if (gPadMasks.down & gPadPressed[0]) {
        if (p->menuRow < 7) {
            p->menuRow++;
        }
    }
    if (gPadMasks.up & gPadPressed[0]) {
        if (p->menuRow > 0) {
            p->menuRow--;
        }
    }
    if (gPadMasks.cross & gPadPressed[0]) {
        switch (p->menuRow) {
        case 0:
            loadGroupFile(gCardFiles[p->file], p->firstRoute, p->lastRoute);
            p->mode = 0;
            break;
        case 1:
            p->file = 0;
            saveGroupFile(name, p->firstRoute, p->lastRoute);
            listCardFiles(0);
            break;
        case 2:
            verifyLevelFile(name);
            break;
        case 3:
            p->file = 0;
            listCardFiles(0);
            break;
        case 4:
            removeCardFile(gCardFiles[p->file], 0);
            listCardFiles(0);
            break;
        case 7:
            p->mode = 0;
            break;
        }
    }
}

typedef struct {
    u16 r[32];
    u16 g[32];
    u16 b[32];
} RouteCopy;

extern RouteCopy gClipRoute;
extern RouteCopy gUndoRoute;
extern u8 gColorGreen[];
extern s16 gUnusedCopyFlag;

s32 copyPasteRoute(void) {
    RouteEditor *d = (RouteEditor *)gTaskPtrs[4]->vals;
    RouteCopy *pal = (RouteCopy *)(gRoutes + d->route * 192);
    s16 i;

    if (gPadMasks.r2 & *(volatile s32 *)&gPad2Held) {
        drawText(0x100, 0x50, "A TO COPY", 0x708, 0x1F4, gColorRed, gColorGreen);
        if (gCopiedRoute == d->route) {
            drawText(0x100, 0x61, "X TO UNDO", 0x708, 0x1F4, gColorRed, gColorGreen);
        } else {
            drawText(0x100, 0x61, "X TO PASTE", 0x708, 0x1F4, gColorRed, gColorGreen);
        }
        if (gPadMasks.triangle & *(volatile s32 *)&gMenuPressed) {
            i = 31;
            do {
                gClipRoute.r[i] = pal->r[i];
                gClipRoute.g[i] = pal->g[i];
                gClipRoute.b[i] = pal->b[i];
            } while (i--);
            gUnusedCopyFlag = 0;
            return -1;
        }
        if (gPadMasks.cross & *(volatile s32 *)&gMenuPressed) {
            i = 31;
            if (gCopiedRoute == d->route) {
                do {
                    pal->r[i] = gUndoRoute.r[i];
                    pal->g[i] = gUndoRoute.g[i];
                    pal->b[i] = gUndoRoute.b[i];
                    gCopiedRoute = -1;
                } while (i--);
            } else {
                do {
                    gUndoRoute.r[i] = pal->r[i];
                    gUndoRoute.g[i] = pal->g[i];
                    gUndoRoute.b[i] = pal->b[i];
                    pal->r[i] = gClipRoute.r[i];
                    pal->g[i] = gClipRoute.g[i];
                    pal->b[i] = gClipRoute.b[i];
                    gCopiedRoute = d->route;
                } while (i--);
            }
        }
        return -1;
    }
    return 0;
}

extern OpPage gOpPages[];
extern u8 gNameChars[];
extern s16 gRouteShootTimes[];
extern s16 gCardListPending;
extern s16 gRouteOpCount;
void editPathKind(void);
void updateCardMenu(void);

void routeEditorTask(void) {
    RouteEditor *p = (RouteEditor *)gCurTask->vals;
    s16 i;
    s16 row;
    s32 x;

    if (p->mode == 1) {
        if (gCardListPending != 0) {
            initCardEvents();
            listCardFiles(0);
            gCardListPending = 0;
        }
        updateCardMenu();
        return;
    }
    if (p->mode == 2) {
        updateGroupMenu();
        return;
    }
    if (gEditMode == 1) {
        editPathKind();
        return;
    }
    if ((gPadMasks.start & *(volatile s32 *)&gMenuPressed) && gOptions->debugMode != 0) {
        p->active = p->active == 0;
    }
    if (p->active == 0) {
        if (gEditMenuRow == 2 || (gEditHolding != 0 && gEditMode == 2)) {
            printRoute();
            FntFlush(gDebugFont);
        }
        return;
    }
    printOpMenu();
    printRoute();
    updateViewMatrix();
    FntFlush(gDebugFont2);
    FntFlush(gDebugFont);
    if (p->routeRow == -1) {
        if (gPadMasks.circle & *(volatile s32 *)&gMenuPressed) {
            if (p->nameCol != 15) {
                p->nameCol++;
            } else {
                p->nameCol = 0;
            }
        }
    } else if (gPadMasks.circle & *(volatile s32 *)&gMenuPressed) {
        p->route = (p->route + 1) % 128;
    }
    if (p->routeRow == -1) {
        if (gPadMasks.square & *(volatile s32 *)&gMenuPressed) {
            if (p->nameCol != 0) {
                p->nameCol--;
            } else {
                p->nameCol = 15;
            }
        }
    } else if (gPadMasks.square & *(volatile s32 *)&gMenuPressed) {
        p->route--;
        if (p->route == -1) {
            p->route = 127;
        }
    }
    if ((s16)copyPasteRoute() != 0) {
        return;
    }
    if (gPadMasks.l2 & *(volatile s32 *)&gPad2Held) {
        p->column = 1;
        if (gPadMasks.right & *(volatile s32 *)&gMenuPressed) {
            p->menuPage++;
            if (p->menuPage == 10) {
                p->menuPage = 0;
            }
        }
        if (gPadMasks.left & *(volatile s32 *)&gMenuPressed) {
            p->menuPage--;
            if (p->menuPage == -1) {
                p->menuPage = 9;
            }
        }
    } else {
        p->column = 2;
    }
    if (p->routeRow != -1) {
        if (p->column == 1) {
            drawMenuArrow(13, p->menuRow * 8 + 0x88, 0xFF, 0, 0);
            drawMenuArrow(gScreenWidth - 0x147, p->routeRow * 8 + 0x88, 0x40, 0, 0);
        } else {
            drawMenuArrow(13, p->menuRow * 8 + 0x88, 0x40, 0, 0);
            drawMenuArrow(gScreenWidth - 0x147, p->routeRow * 8 + 0x88, 0xFF, 0, 0);
        }
    }
    if (p->routeRow == -1) {
        x = p->nameCol * 8 - 0x120;
        drawMenuArrow(gScreenWidth + x, 0x70, 0xFF, 0, 0);
        if (gPadMasks.cross & *(volatile s32 *)&gMenuPressed) {
            for (i = 1; gNameChars[i] != 0; i++) {
                if (gNameChars[i] == ((RouteOps *)gRoutes)[p->route].name[p->nameCol]) {
                    ((RouteOps *)gRoutes)[p->route].name[p->nameCol] = gNameChars[i - 1];
                    i = 0;
                    break;
                }
            }
            if (i != 0) {
                ((RouteOps *)gRoutes)[p->route].name[p->nameCol] = '0';
            }
        }
    } else if (gPadMasks.triangle & *(volatile s32 *)&gMenuPressed) {
        row = p->routeRow + p->scroll;
        i = 31;
        while (i--) {
            if (((RouteOps *)gRoutes)[p->route].op[i] == 0xB || ((RouteOps *)gRoutes)[p->route].op[i] == 0xE || ((RouteOps *)gRoutes)[p->route].op[i] == 0x33 || ((RouteOps *)gRoutes)[p->route].op[i] == 0x45) {
                if (((RouteOps *)gRoutes)[p->route].arg[i] > row) {
                    ((RouteOps *)gRoutes)[p->route].arg[i]++;
                }
            }
        }
        for (i = 31; i > p->routeRow + p->scroll; i--) {
            ((RouteOps *)gRoutes)[p->route].op[i] = ((RouteOps *)gRoutes)[p->route].op[i - 1];
            ((RouteOps *)gRoutes)[p->route].arg[i] = ((RouteOps *)gRoutes)[p->route].arg[i - 1];
        }
        ((RouteOps *)gRoutes)[p->route].op[p->routeRow + p->scroll] = gOpPages[p->menuPage].items[p->menuRow].op;
        if (gOpPages[p->menuPage].items[p->menuRow].op == 0x1C) {
            ((RouteOps *)gRoutes)[p->route].arg[p->routeRow + p->scroll] = 0x52;
        } else if (gOpPages[p->menuPage].items[p->menuRow].op == 0x40) {
            ((RouteOps *)gRoutes)[p->route].arg[p->routeRow + p->scroll] = gRouteShootTimes[p->route];
        } else {
            ((RouteOps *)gRoutes)[p->route].arg[p->routeRow + p->scroll] = 1;
        }
    }
    if ((gPadMasks.right & *(volatile s32 *)&gMenuPressed) && p->column == 2) {
        ((RouteOps *)gRoutes)[p->route].arg[p->routeRow + p->scroll]++;
    }
    if ((gPadMasks.left & *(volatile s32 *)&gMenuPressed) && p->column == 2) {
        ((RouteOps *)gRoutes)[p->route].arg[p->routeRow + p->scroll]--;
    }
    if (gPadMasks.up & *(volatile s32 *)&gMenuPressed) {
        if (p->column == 1) {
            if (p->menuRow != 0) {
                p->menuRow--;
            } else if (p->menuTop != 0) {
                p->menuTop--;
            }
        } else if (p->routeRow > 0) {
            p->routeRow--;
        } else if (p->scroll > 0) {
            p->scroll--;
        } else {
            p->routeRow = -1;
        }
    }
    if (gPadMasks.down & *(volatile s32 *)&gMenuPressed) {
        if (p->column == 1) {
            if (p->menuRow < 8) {
                p->menuRow++;
            } else if (p->menuTop + p->menuRow < gOpMenuLength) {
                p->menuTop++;
            }
        } else if (p->routeRow + p->scroll < gRouteOpCount) {
            if (p->routeRow < 7) {
                p->routeRow++;
            } else {
                p->scroll++;
            }
        }
    }
    if (p->routeRow == -1) {
        if (gPadMasks.triangle & *(volatile s32 *)&gMenuPressed) {
            for (i = 0; gNameChars[i] != 0; i++) {
                if (gNameChars[i] == ((RouteOps *)gRoutes)[p->route].name[p->nameCol]) {
                    ((RouteOps *)gRoutes)[p->route].name[p->nameCol] = gNameChars[i + 1];
                    i = 0;
                    break;
                }
            }
            if (i != 0) {
                ((RouteOps *)gRoutes)[p->route].name[p->nameCol] = '0';
            }
        }
    } else if (gPadMasks.cross & *(volatile s32 *)&gMenuPressed) {
        row = p->routeRow + p->scroll;
        i = 31;
        while (i--) {
            if (((RouteOps *)gRoutes)[p->route].op[i] == 0xB || ((RouteOps *)gRoutes)[p->route].op[i] == 0xE || ((RouteOps *)gRoutes)[p->route].op[i] == 0x33) {
                if (((RouteOps *)gRoutes)[p->route].arg[i] > row) {
                    ((RouteOps *)gRoutes)[p->route].arg[i]--;
                }
            }
        }
        for (i = p->routeRow + p->scroll; i < 32; i++) {
            ((RouteOps *)gRoutes)[p->route].op[i] = ((RouteOps *)gRoutes)[p->route].op[i + 1];
            ((RouteOps *)gRoutes)[p->route].arg[i] = ((RouteOps *)gRoutes)[p->route].arg[i + 1];
        }
        ((RouteOps *)gRoutes)[p->route].op[31] = 0;
    }
}

void routeEditorTask(void);

void routeEditorInitTask(void) {
    struct Task *t = gCurTask;
    RouteEditor *p = (RouteEditor *)t->vals;

    p->menuPage = 0;
    p->active = 0;
    p->route = 0;
    p->menuRow = 0;
    p->menuTop = 0;
    p->routeRow = 0;
    p->scroll = 0;
    p->column = 1;
    p->level = gLoadedLevel;
    p->levelPart = 0;
    p->mode = 0;
    p->file = 0;
    p->nameCol = 0;
    p->firstRoute = 0;
    p->lastRoute = 10;
    if (t->func == gDeadTaskFunc) {
        TRAP();
    } else {
        t->func = routeEditorTask;
    }
}

void deletePathPoint(s32 a, s32 b);

void clearSparePaths(void) {
    s32 i;

    for (i = 0x20; i < 0x40; i++) {
        deletePathPoint(i, 0);
    }
}

void moveLevel(s32 dx, s32 dy, s32 dz) {
    s32 i, j;

    for (i = 255; i != -1; i--) {
        gSpawns[i].x = dx + gSpawns[i].x;
        gSpawns[i].y = dy + gSpawns[i].y;
        gSpawns[i].z = dz + gSpawns[i].z;
    }
    for (i = 63; i != -1; i--) {
        for (j = 15; j != -1; j--) {
            gCameraPaths[i].v[j].vx = dx + gCameraPaths[i].v[j].vx;
            gCameraPaths[i].v[j].vy = dy + gCameraPaths[i].v[j].vy;
            gCameraPaths[i].v[j].vz = dz + gCameraPaths[i].v[j].vz;
        }
    }
}

void scaleLevel(void) {
    s32 i, j;
    s32 scale = 0x1800;

    for (i = 0xFF; i != -1; i--) {
        gSpawns[i].x = (gSpawns[i].x * scale) >> 12;
        gSpawns[i].y = (gSpawns[i].y * scale) >> 12;
        gSpawns[i].z = (gSpawns[i].z * scale) >> 12;
    }
    for (i = 63; i != -1; i--) {
        for (j = 15; j != -1; j--) {
            gCameraPaths[i].v[j].vx = (gCameraPaths[i].v[j].vx * scale) >> 12;
            gCameraPaths[i].v[j].vy = (gCameraPaths[i].v[j].vy * scale) >> 12;
            gCameraPaths[i].v[j].vz = (gCameraPaths[i].v[j].vz * scale) >> 12;
        }
    }
}

void routeEditorInitTask(void);
void playTask(void);

void startPlayTask(void) {
    EditCursor *p;

    gProjDist = 0x100;
    gDrawSteps = gDrawStepsNormal;
    gDrawStep = 0;
    gEnemyTotal = 0;
    gEnemiesKilled = 0;
    gInnocentTotal = 0;
    gInnocentsKilled = 0;
    gEditWaitSpawns = 0;
    gEditTime = 0;
    gDebugValue = 0;
    gEditMenuRow = 0;
    gEditStep = 0x40;
    gEditLevel = 0;
    p = (EditCursor *)gCurTask->vals;
    gDebugValue2[0] = 0;
    gDebugValue2[1] = 1;
    p->lastPos.vx = 0;
    p->lastPos.vz = 0;
    p->lastPos.vy = 0x1000;
    p->pos.vy = 0;
    p->pos.vx = 0;
    p->pos.vz = 0;
    p->rot.vx = 0;
    p->rot.vy = 0;
    p->rot.vz = 0;
    p->freeCam = 0;
    gTaskPtrs[4] = createPlainTask(routeEditorInitTask, 0x20);
    gEditPath = 0;
    gEditPathPoints = (SVECTOR *)gCameraPaths;
    if (gOptions->debugMode != 0) {
        gDebugView = 0xFF;
        if (gCurTask->func == gDeadTaskFunc) {
            TRAP();
        } else {
            gCurTask->func = editorTask;
        }
    } else {
        createTask(drawMapTask, 3, 4);
        gTaskPtrs[2] = (struct Task *)createTask(initPlayer, 3, 0x3B4);
        if (gCurTask->func == gDeadTaskFunc) {
            TRAP();
        } else {
            gCurTask->func = playTask;
        }
    }
}

s16 isAnyPressed(void) {
    if (gPadPressedMapped[0] != 0) {
        return -1;
    }
    if (gPadTypes == 2 || gPadTypes == 4) {
        return gPad2PressedMapped;
    }
    return 0;
}

s32 gBonusScores[] = {
    250, 500, 750, 1000, 2000, 5000, 7500, 10000, 25000, 50000, -5000, -2500, -1000,
};

char gUnusedTeamNames[8][5] = {"FREE", "PLAY", "NME"};

char gLevelNames[][16] = {
    "AIRPORT",
    "ANNEX",
    "TUNNEL",
    "RUNWAY",
    "PLANE",
    "CHURCH",
    "SCOOTER",
    "CHASE",
    "",
    "",
};

RouteOpParam gRouteOps[] = {
    {0, 0, 0},
    {512, 0, 32},
    {32, 512, 8},
    {32, -512, 8},
    {0, 0, 256},
    {0, 0, 0},
    {0, 0, 0},
    {0, 0, 0},
    {0, 0, 128},
    {0, 0, 0},
    {0, 0, 0},
    {0, 0, 0},
    {0, 0, 0},
};

VehicleKind gVehicleKinds[] = {
    {"OFF", {{{0, 0, 0}, {0, 0, 0}}, {{0, 0, 0}, {0, 0, 0}}}, 0},
    {"LORRY", {{{200, 240, -400}, {0, 0, 0}}, {{-200, 240, -400}, {0, 0, 0}}}, 2},
    {"HELI", {{{0, 200, -1200}, {-200, 0, 0}}, {{0, 0, 0}, {0, 0, 0}}}, 1},
    {"TORCH", {{{0, 250, -60}, {-200, 0, 0}}, {{0, 0, 0}, {0, 0, 0}}}, 1},
    {"SNOW SCOO", {{{0, 60, -80}, {0, 0, 0}}, {{0, 0, 0}, {0, 0, 0}}}, 1},
};

char gAttackNames[][16] = {
    "GUN",
    "GRENADE",
    "TRACER",
    "MGUN",
    "ROCKET",
    "KNIFE",
};

char gRouteOpNames[][16] = {
    " END OF CODE",
    " PICKUP",
    ">FLAT",
    " GRAPHICS",
    ">FALL",
    " MOVE",
    " PROG",
    " PATH",
    " IF FLAG",
    " IF NOT FLAG",
    " SET FLAG",
    " GO TO",
    ">VEHICLE",
    " GENERATE",
    " IF HIT GOTO",
    " FINISH",
    ">DIE",
    " PUT",
    " INTO CNT",
    " DEC CNT",
    " IF NOT 0 CNT",
    " START",
    " MODEL",
    " MOTION",
    ">DOANIM",
    ">ONCE",
    " SCORE",
    " SHOTS",
    " ANIM RATE",
    " FIRE REP",
    ">JUMP",
    " ENABLE",
    " DISABLE",
    " TURN",
    ">MANPATH",
    " TEXT",
    " OFFSETX",
    " OFFSETY",
    " OFFSETZ",
    " SFX",
    " CLOTHES",
    " DO DAMAGE",
    " PAUSE",
    ">SLEEP",
    " HOTSPOT",
    " SHOOT",
    " ABSPATH",
    ">OBJECT",
    " GOSUB",
    " RETURN",
    " TIME",
    " IF ALARMED",
    " SHOUT!",
    ">HOLD",
    " ATTACKER",
    " ATTACK AT",
    " UNIMPORTANT",
    " LIGHTS",
    " GIVE GUN",
    " GIVE BULLET",
    " END TIME",
    " GEN LINKED",
    " KILL LINKED",
    " WAIST",
    " LOCKON",
    " TRIGGER",
    " CUR INERTIA",
    " CUR SPEED",
    " HURT BRUCE",
    " IF FAR GOTO",
    " SET PROXIMITY",
    " ROCKET TO",
    " UNLINK ME",
    " SPLATTER",
    "",
};

char gModelNames[][16] = {
    "EMPTY",
    "GUN",
    "AIDCASE",
    "GRENADE",
    "ROCKET",
    "KNIFE",
    "COLA",
    "BEER",
    "HOTDOG",
    "MONITOR",
    "TARGET1",
    "TARGET2",
    "TARGET3",
    "ARROW",
    "PARACHUTE",
    "POLICECAR",
    "TAXI",
    "HOLLYPLANE",
    "TARGET",
    "TARGET",
    "DISH1",
    "DISH2",
    "BOTTOM",
    "HELIPOLE",
    "TOPDISH",
    "LUGGAGE",
    "CAR WRECK",
    "EMPTY",
    "EMPTY",
    "EMPTY",
    "BAD BARREL",
    "BARREL",
    "BIGGESTBOX",
    "BIGBOX",
    "ARMYBOX",
    "BOX",
    "BOX2",
    "GENERATOR",
    "HELI",
    "JEEP",
    "STAIRS",
    "PISTOL",
    "AK47",
    "M16",
    "MP5",
    "STEYR",
    "BAZOOKA",
    "M60",
    "EMPTY",
};

OpPage gOpPages[] = {
    {
        "CAMERA",
        {
            {"PATH", 7},
            {"IF FLAG", 8},
            {"GO TO", 11},
            {"IF NOT FLAG", 9},
            {"TIME", 50},
            {"ATTACK END", 55},
            {"SET FLAG", 10},
            {"END TIME", 60},
        },
    },
    {
        "VEHICLES",
        {
            {"PATH", 7},
            {"VEHICLE", 12},
            {"FALL", 4},
            {"USE MODEL", 22},
            {"ABSPATH", 46},
            {"OBJECT", 47},
            {"LIGHTS", 57},
            {"START", 21},
        },
    },
    {
        "PEOPLE",
        {
            {"MOTI5ON", 23},
            {"DO ANIM", 24},
            {"ONCE", 25},
            {"DIE", 16},
            {"JUMP", 30},
            {"MAN PATH", 34},
            {"WAIST", 63},
            {"CLOTHES", 40},
            {"SPLATTER", 73},
        },
    },
    {
        "BRANCHING",
        {
            {"IF HIT GOTO", 14},
            {"GO TO", 11},
            {"PROG", 6},
            {"GOSUB", 48},
            {"RETURN", 49},
            {"GENERATE", 13},
            {"GEN LINKED", 61},
            {"KILL LINKED", 62},
            {"UNLINK ME", 72},
        },
    },
    {
        "CONTROL",
        {
            {"IF FLAG", 8},
            {"IF NOT FLAG", 9},
            {"SET FLAG", 10},
            {"IF HIT GOTO", 14},
            {"FINISH", 15},
            {"PROG", 6},
            {"GO TO", 11},
            {"PAUSE", 42},
        },
    },
    {
        "COUNTERS",
        {
            {"PUT", 17},
            {"INTO CNT", 18},
            {"DEC CNT", 19},
            {"SLEEP", 43},
            {"CUR INERTIA", 66},
            {"CUR SPEED", 67},
            {"IF NOT 0 CNT", 20},
        },
    },
    {
        "MODIFIERS",
        {
            {"ENABLE", 31},
            {"DISABLE", 32},
            {"SHOTS", 27},
            {"TURN", 33},
            {"MOVE", 5},
            {"ANIM RATE", 28},
            {"HURT BRUCE ", 68},
            {"SET PROXIM ", 70},
            {"IF FAR GOTO ", 69},
        },
    },
    {
        "ODDS N SODS",
        {
            {"PICKUP", 1},
            {"SCORE", 26},
            {"TEXT", 35},
            {"SFX", 39},
            {"OFFSET X", 36},
            {"OFFSET Y", 37},
            {"OFFSET Z", 38},
            {"TRIGGER ", 65},
            {"GENERATE", 13},
        },
    },
    {
        "ODDS N SODS",
        {
            {"FLAT", 2},
            {"GRAPHICS", 3},
            {"SHOUT", 52},
            {"IF ALARMED", 51},
            {"HOLD", 53},
            {"ATTACKER", 54},
            {"UNIMPORTANT", 56},
            {"ROCKET TO", 71},
        },
    },
    {
        "SHOOTING",
        {
            {"SHOOT", 45},
            {"HOTSPOT", 44},
            {"FIRE REP", 29},
            {"DO DAMAGE", 41},
            {"GIVE GUN", 58},
            {"GIVE BULLET", 59},
            {"IF HIT GOTO", 14},
            {"LOCKON", 64},
        },
    },
};

char gGunNames[][12] = {
    "NONE",
    "PISTOL",
    "PISTOLUP",
    "SUBMG",
    "SHOTGUN",
    "M16",
    "STEYR",
    "AK47",
    "M-GUN",
};

char gBulletNames[][16] = {
    "NORMAL",
    "TRACER",
    "PELLET",
    "EXPLOSIVE",
    "ARMOUR",
};

char gCheatNames[][16] = {
    "PISTOL",
    "TRACER",
    "HOME IN",
    "NOTHING",
    "HOSTAGE",
    "TERRORIST",
    "ZOOM",
    "TARGET",
    "BIG GUN",
    "CLIPPING",
    "HOME QUICK",
    "INVISIBILITY",
    "POSH SKY",
    "ROTORS",
};

AnimKind gJumpAnim = {"JUMP", 53, 32, 0};

MoveKind gMoveKinds[] = {
    {"RANDOM", 0, 0, 0, 0, 0, 0, 0},
    {"STILL", 0, 0, 0, 0, 0, 0, 0},
    {"FORWARD", 0, 0, 8, 0, 0, 0, 0},
    {"FORFAST", 0, 0, 16, 0, 0, 0, 0},
    {"SIDE", -6, 0, 0, 0, 0, 0, 0},
    {"TURN", 0, 0, 0, 0, 0, 32, 0},
    {"BACK", 0, 0, -8, 0, 0, 0, 0},
    {"LIMP", 0, 0, 4, 0, 0, 0, 0},
    {"SIDE", 6, 0, 0, 0, 0, 0, 0},
    {"BACKFAST", 0, 0, -24, 0, 0, 0, 0},
    {"SIDEL", 12, 0, 0, 0, 0, 0, 0},
    {"SIDER", -12, 0, 0, 0, 0, 0, 0},
};

AnimKind gAnimKinds[] = {
    {"WALK ROCKL", 0, 2, 0},
    {"W+FIRE ROCK", 1, 2, 0},
    {"WALK MGUN", 2, 2, 0},
    {"W+SGUN FIRE", 3, 2, 0},
    {"WALK SGUN", 4, 2, 0},
    {"WALK PIST", 5, 2, 0},
    {"W+FIRE PIST", 6, 2, 0},
    {"WALK NORM", 7, 2, 0},
    {"WALK 95", 8, 2, 0},
    {"WALK 96", 9, 2, 0},
    {"WALK+RLR", 10, 2, 0},
    {"RUN GUNUP", 11, 3, 0},
    {"RUN GUNAIM", 12, 3, 0},
    {"RUN PISTUP", 13, 3, 0},
    {"RUN RUN", 14, 3, 0},
    {"R+PIST FIRE", 15, 3, 0},
    {"RUN SGUN", 16, 3, 0},
    {"R+SGU FIRE", 17, 3, 0},
    {"R SIDE+PIST", 18, 3, 0},
    {"R SIDE+PIST2", 19, 3, 0},
    {"RUN 94", 20, 3, 0},
    {"RUN MGUNDOWN", 21, 3, 0},
    {"STEP OUT*", 22, 1, 0},
    {"RISE *", 23, 1, 0},
    {"EXECUTION", 24, 1, 0},
    {"GRENADE", 25, 1, 0},
    {"ROCKET STND*", 26, 1, 0},
    {"m60 STND*", 27, 1, 0},
    {"SIT MGUN *", 28, 1, 0},
    {"STAND PIST*", 29, 1, 0},
    {"SIT PIST*", 30, 1, 0},
    {"STND SUBMG*", 31, 1, 0},
    {"SNTD SGUN*", 32, 1, 0},
    {"FIRE 81", 33, 1, 0},
    {"HOST STRUG", 34, 1, 0},
    {"HOST FREE", 35, 1, 0},
    {"HOST KNEESUP", 36, 1, 0},
    {"HOST WALK", 37, 2, 0},
    {"HOST RUN1", 38, 3, 0},
    {"HOST RUN2", 39, 2, 0},
    {"HIT 1", 40, 1, 1},
    {"HIT 2", 41, 1, 1},
    {"HIT 3", 42, 1, 1},
    {"WALK+BAD ARM", 43, 2, 0},
    {"HURT LIMP", 44, 7, 0},
    {"SIDE 30", 45, 4, 0},
    {"SIDE 31", 46, 4, 0},
    {"SIDE 51", 47, 4, 0},
    {"SIDE 52", 48, 4, 0},
    {"SIDE 64", 49, 4, 0},
    {"SIDE 65", 50, 8, 0},
    {"SIDE 89", 51, 4, 0},
    {"SIDE 90 L", 52, 4, 0},
    {"JUMP (WALK)", 53, 2, 0},
    {"JUMP (STILL)", 54, 2, 0},
    {"ARGUE 04", 55, 1, 0},
    {"BOSS 05", 56, 1, 0},
    {"SALUTE 45", 57, 1, 0},
    {"BACK+SGUN", 58, 6, 0},
    {"BACK", 59, 6, 0},
    {"BACKROCK", 60, 6, 0},
    {"BACKFIREROCK", 61, 6, 0},
    {"BACKM60", 62, 6, 0},
    {"BUTT", 63, 1, 0},
    {"THUMP", 64, 1, 0},
    {"KNIFE", 65, 1, 0},
    {"DIE 1", 66, 1, 0},
    {"BOARD", 67, 1, 0},
    {"CALLHELP", 68, 1, 0},
    {"CONFUSED", 69, 1, 0},
    {"HAPPY", 70, 1, 0},
    {"GUIDE", 71, 1, 0},
    {"DRIVE J", 72, 1, 0},
    {"DEAD IN J", 73, 1, 0},
    {"SKI PUSH", 74, 1, 0},
    {"SKI GLIDE", 75, 1, 0},
    {"SKI SHOOT", 76, 1, 0},
    {"SBIKE DRIVE", 77, 1, 0},
    {"SBIKE SHOOTR", 78, 1, 0},
    {"SBIKE STAND", 79, 1, 0},
    {"SBIKE SHOOTL", 80, 1, 0},
    {"SBIKE GREN", 81, 1, 0},
    {"WAITING", 82, 1, 0},
    {"PUSH THINGY", 83, 1, 0},
    {"TUMBLE", 84, 1, 1},
    {"SPIN DIE", 85, 1, 1},
    {"DIVE L", 86, 11, 1},
    {"DIVE R", 87, 10, 1},
};

SpinKind gSpinKinds[] = {
    {"RANDOM", 0, -32, 0},
    {"SLOW R", 0, -32, 0},
    {"SLOW L", 0, 32, 0},
    {"FAST R", 0, -64, 0},
    {"FAST L", 0, 64, 0},
    {"ALL SLOW", 64, 70, 30},
    {"ALL FAST", 164, 170, 130},
    {"STILL", 0, 0, 0},
};

extern char gTextAk47[];
extern char gTextBeretta[];
extern char gTextCool[];
extern char gTextGoodCopBonus[];
extern char gTextGoodShooting[];
extern char gTextGratuitousViolence[];
extern char gTextHeadHoncho[];
extern char gTextLookOut[];
extern char gTextM16[];
extern char gTextMajorDisaster[];
extern char gTextMercyShot[];
extern char gTextMerryChristmas[];
extern char gTextMp5[];
extern char gTextNoOneEscapes[];
extern char gTextReload[];
extern char gTextSecretRoute[];
extern char gTextShortCut[];
extern char gTextShotgun[];
extern char gTextStreyr[];
extern char gTextThatsGottaHurt[];
extern char gTextTooClose[];
extern char gTextUhOh[];
extern char gTextWhoops[];
extern char gTextYippieKiYay[];

char *gBonusNames[] = {
    gTextGoodCopBonus, gTextAk47, gTextMp5, gTextShotgun, gTextM16, gTextStreyr, gTextBeretta,
    gTextShortCut,
    gTextGoodShooting, gTextCool, gTextMajorDisaster, gTextHeadHoncho, gTextWhoops,
    gTextMercyShot, gTextSecretRoute, gTextNoOneEscapes,
    gTextMerryChristmas, gTextYippieKiYay, gTextLookOut, gTextUhOh, gTextThatsGottaHurt,
    gTextTooClose, gTextReload, gTextGratuitousViolence,
};

char gEffectNames[][16] = {
    "EXPLOSION*",
    "SMOKE",
    "FIRE",
    "SHATTER",
    "SNOW",
    "SMALL EXP*",
    "FIREBALL",
    "NOHARM EXP",
    "DAMAGE",
    "SMOKE RING",
    "FIRE RING",
    "CLOUDS",
};

void cameraSlowSmooth(void);
void cameraJump(void);
void cameraWalk(void);
void cameraCreep(void);
void cameraCrawl(void);
void cameraVehicle(void);
void cameraJog(void);

CameraKind gCameraKinds[] = {
    {"CREEP", 4, 0, cameraCreep},
    {"CRAWL", 8, 0, cameraCrawl},
    {"WALK", 12, 0, cameraWalk},
    {"JUMP", 16, 0, cameraJump},
    {"SLOW SMOOTH", 8, 0, cameraSlowSmooth},
    {"FAST SMOOTH", 32, 0, cameraSlowSmooth},
    {"JOG", 32, 0, cameraJog},
    {"SNOW SKI", 64, 0, cameraVehicle},
    {"VERY FAST SKI", 96, 0, cameraVehicle},
};

PathSpeed gPathSpeeds[] = {
    {"STOP", 0},
    {"CRAWL", 4},
    {"WALK", 12},
    {"RUN", 20},
    {"SLOWSMOOTH", 20},
    {"FASTSMOOTH", 32},
    {"SNOWBIKE", 64},
    {"FASTSNOW", 96},
};

PickupKind gPickupKinds[] = {
    {"GRENADE", 3, 0, 0, 3},
    {"ROCKET", 4, 0, 0, 4},
    {"HEALTH", 2, 0, 0, 5},
    {"PISTOL2", 50, 2, 0, 0},
    {"SUB MG", 51, 3, 0, 0},
    {"SHOT GUN", 52, 4, 0, 0},
    {"M16", 53, 5, 0, 0},
    {"MSteyr", 54, 6, 0, 0},
    {"AK47", 55, 7, 0, 0},
    {"RELOAD SAME", 56, 0, -1, 1},
    {"RELOAD NORM", 56, 0, 0, 1},
    {"RELOAD HEAVY", 56, 0, 4, 1},
    {"RELOAD TRACE", 57, 0, 1, 1},
    {"SG PELLET", 52, 4, 2, 2},
    {"AMMO EXPLODE", 52, 4, 3, 2},
    {"SHIELD 5", 2, 5, 0, 6},
    {"SHIELD 10", 2, 10, 0, 6},
    {"HOTDOG", 8, 0, 0, 5},
    {"FIRST AID", 2, 0, 0, 5},
    {"AIDBOX", 2, 0, 0, 5},
    {"COLA", 6, 0, 0, 5},
    {"FOOD BOX", 7, 0, 0, 5},
    {"PISTOL2+TR", 50, 2, 1, 0},
    {"SUB MG+TR", 51, 3, 1, 0},
    {"M16+TR", 53, 5, 1, 0},
    {"MSteyr+TR", 54, 6, 1, 0},
    {"AK47+TR", 55, 7, 1, 0},
    {"EXPSG", 52, 5, 0, 7},
};

Look gLooks[] = {
    {0, 682, 748, 687, 686, 0, "TERR1"},
    {608, 618, 736, 623, 622, 0, "HOST1"},
    {0, 698, 748, 703, 702, 0, "TERR2"},
    {624, 634, 739, 639, 638, 0, "HOST2"},
    {0, 714, 748, 719, 718, 0, "TERR3"},
    {576, 586, 742, 591, 590, 0, "HOST3"},
    {592, 602, 745, 607, 606, 0, "HOST4"},
    {0, 730, 748, 735, 734, 0, "TERR4"},
    {608, 618, 736, 623, 622, 0, "HOST1"},
    {0, 650, 748, 655, 654, 0, "TERR5"},
    {624, 634, 739, 639, 638, 0, "HOST2"},
    {0, 666, 748, 671, 670, 0, "TERR6"},
    {0, 682, 748, 687, 686, 0, "TERR1"},
    {0, 698, 748, 703, 702, 0, "TERR2"},
    {0, 714, 748, 719, 718, 0, "TERR3"},
    {0, 730, 748, 735, 734, 0, "TERR4"},
    {576, 586, 742, 591, 590, 0, "HOST3"},
    {592, 602, 745, 607, 606, 0, "HOST4"},
    {608, 618, 736, 623, 622, 0, "HOST1"},
    {601, 628, 681, 104, 0, 4, "BURNING"},
    {601, 628, 681, 104, 0, 6, "SKELLETON"},
    {96, 106, 48, 111, 0, 0, "BONUSHOST"},
    {112, 122, 56, 127, 126, 0, "BONUSTERR"},
    {96, 106, 56, 111, 0, 0, "BONUSHOST"},
};

u8 gNameChars[] = " 012345679ABCDEFGHIJKLMNOPQRSTUVWXYZ ";
