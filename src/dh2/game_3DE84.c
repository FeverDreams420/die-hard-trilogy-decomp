#include "common.h"
#include "psyq/libetc.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "psyq/strings.h"
#include "task.h"
#include "dh2/dh2.h"
#include "dh2/map.h"
#include "dh2/psyq.h"
#include "dh2/texture.h"
#include "dh2/unk_801F7550.h"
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
} Unk800881B0;

extern Unk800881B0 D_800881B0;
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
} Unk8003E210_Face;

typedef struct {
    u8 pad0[6];
    s16 nfaces;
    Unk8003E210_Face faces[1];
} Unk8003E210_Model;

typedef struct {
    SVECTOR v[4];
} Unk8003E210_Piece;

typedef struct {
    Unk8003E210_Piece pieces[20];
    SVECTOR vel[20];
    u16 tex[20];
    s16 floorY;
    SVECTOR pos;
    SVECTOR rot;
    u8 pad35A[2];
    Unk8003E210_Model *model;
    s16 timer;
} Unk8003E210;

void explodeModelTask(void) {
    Unk8003E210 *d = (Unk8003E210 *)gCurTask->vals;
    VECTOR scale = {0x2000, 0x2000, 0x2000, 0};
    PackedFT4 *prim;
    u16 *tex;
    SVECTOR *v;
    Unk8003E210_Piece *p;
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
extern Unk8003BA6C_Task *createTask(void (*fn)(), s16 flags, s16 size);

void explodeModel(SVECTOR *pos, SVECTOR *rot, s16 model, s16 vx, s16 vy, s16 vz) {
    VECTOR out;
    SVECTOR dir;
    Unk8003BA6C_Task *t;
    Unk8003E210 *d;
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
    d = (Unk8003E210 *)t->data;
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
    d->model = (Unk8003E210_Model *)gModels[model];
    do {
        do {
            idx = randRange(d->model->nfaces);
        } while ((d->model->faces[idx].flags & 0x1F) >= 9 || (d->model->faces[idx].flags & 2) ||
                 d->model->faces[idx].v[3] == (SVECTOR *)-1);
        v = d->model->faces[idx].v;
        getFaceCenter((Unk8003E210_Face *)v, &dir);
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

void getFaceCenter(Unk8004D4A0 *f, SVECTOR *out) {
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
    gOtz = RotTransPers((SVECTOR *)&gZeroVec, (s32 *)sxy, &gGteP, &gGteFlag);
    PopMatrix();
}

// NON_MATCHING: one load lands before the clamp instead of after it
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh2/nonmatchings/game_3DE84", drawPointNumber);
#else
typedef struct {
    u8 c[4];
} Unk8003E9A4_Color;

extern Unk8003E9A4_Color D_800B6464;
int abs(int);

void drawPointNumber(SVECTOR *obj, s16 value) {
    s16 pos[2];
    Unk8003E9A4_Color col = D_800B6464;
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

Unk8002B728_Face *findFloorFace(SVECTOR *p) {
    Unk8002B728_Face *best = NULL;
    s32 min = 0x8000;
    u16 x = gMapOriginX + (p->vx >> 9);
    u16 z = gMapOriginZ + (p->vz >> 9);
    Unk8002B728_Face *f;
    Unk800BD644 *row;
    SVECTOR c;

    if (x < gMapWidth && z < gMapDepth) {
        row = gMapCells + gMapWidth * z;
        row += x;
        f = (Unk8002B728_Face *)row->unk0;
        if (f != NULL) {
            do {
                if (f->v[3] != (SVECTOR *)-1) {
                    getFaceCenter((Unk8004D4A0 *)f, &c);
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

typedef struct {
    u8 pad0[0x18];
    s16 verifyState;
} Unk8003ECAC;

extern u8 *gLevelFileBuf;
extern s32 gSavedFileSize;
extern u8 *gRoutes;
s32 loadCardFile(char *name, u8 *dst, s16 slot);
void closeVblankEvent(void);
void openVblankEvent(void);

void verifyLevelFile(char *name) {
    Unk8003ECAC *d = (Unk8003ECAC *)gTaskPtrs[4]->vals;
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
} Unk8003F134_A;

typedef struct {
    u8 data[0x1C00];
} Unk8003F134_B;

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
    *(Unk8003F134_A *)gRoutes = *(Unk8003F134_A *)(buf + n);
    n += 0x6000;
    src = buf + n;
    *(Unk8003F134_B *)gSpawns = *(Unk8003F134_B *)src;
    ClearOTagR(gFrameBuffers[0].ot, 0x400);
    ClearOTagR(gFrameBuffers[1].ot, 0x400);
    openVblankEvent();
}
#endif

typedef struct {
    u8 ft4[0x960][0x28];
    u8 pad17700[0x1024];
} Unk8016B318;

extern Unk8016B318 D_8016B318[];

void saveGroupFile(char *name, s16 from, s32 to) {
    Unk8016B318 *dst = &D_8016B318[(gFrameIndex + 1) % 2];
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

INCLUDE_RODATA("asm/dh2/nonmatchings/game_3DE84", D_800881C8);

INCLUDE_RODATA("asm/dh2/nonmatchings/game_3DE84", D_800881D4);

INCLUDE_RODATA("asm/dh2/nonmatchings/game_3DE84", D_800881E0);

INCLUDE_RODATA("asm/dh2/nonmatchings/game_3DE84", D_800881EC);

typedef struct {
    u8 pad0[0x10];
    s16 x, y, z;
    u8 pad16[2];
    s16 rotX;
    s16 rotY;
    s16 rotZ;
} Unk8003F6D0_Src;

extern s16 gEditMode;

void loadEditCursor(void) {
    Unk8003F6D0_Src *src = (Unk8003F6D0_Src *)gCurTask->vals;
    Unk801F7550 *cfg = (Unk801F7550 *)gTaskPtrs[4]->vals;
    SVECTOR *v;
    Unk800462F0_Obj *o;

    if (gEditMode == 1) {
        v = &gEditPathPoints[gEditSpawn];
        src->x = v->vx;
        src->y = v->vy;
        src->z = v->vz;
        src->rotX = v[16].vx;
        src->rotY = v[16].vy;
        src->rotZ = v[16].vz;
    }
    if (gEditMode == 2) {
        o = &gSpawns[gEditSpawn];
        src->x = o->x;
        src->y = o->y;
        src->z = o->z;
        src->rotY = o->angle;
        cfg->route = o->route;
    }
}

void drawPathBar(s32 value, s32 total, s8 r, s8 g, s32 b) {
    TILE *prim = gNextPrim;
    s32 x;

    if ((gMaskTriangle & *(volatile s32 *)&gPadHeld) && ((Unk800462F0_Mesh *)gEditPathPoints)->length != 0 && total != 0) {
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

typedef struct {
    u8 pad0[0x10];
    SVECTOR unk10;
} Unk8003FA60;

void pickNearestItem(void) {
    s32 best = 0x8000;
    s32 type = 0;
    s32 idx = 0;
    Unk8003FA60 *p = (Unk8003FA60 *)gCurTask->vals;
    Unk800462F0_Mesh *m;
    Unk800462F0_Obj *o;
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
            d = distanceXZNear(&m->v[j], &p->unk10);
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
                d = distanceXZNear((SVECTOR *)o, &p->unk10);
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

    if (gMaskTriangle & gPadPressed[0]) {
        pickNearestItem();
        loadEditCursor();
        if (gEditMode == 2) {
            gEditTime = gSpawns[gEditSpawn].time;
        }
        gEditTimer = -1;
    }
    if (gMaskTriangle & *(volatile s32 *)&gPadHeld) {
        if (gEditWaitSpawns != 0) {
            step = 0x1D4C;
            max = 0x3A980;
        } else {
            step = gCameraPaths[gEditPath].length / 32;
            max = gCameraPaths[gEditPath].length;
        }
        if (gMaskRight & gPadPressed[0]) {
            gEditTime += step / 4;
        }
        if (gMaskLeft[0] & gPadPressed[0]) {
            gEditTime -= step / 4;
        }
        if (gMaskUp & *(volatile s32 *)&gPadHeld) {
            gEditTime += step;
        }
        if (gMaskDown & *(volatile s32 *)&gPadHeld) {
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
        ((Unk800462F0_Mesh *)gEditPathPoints)->dists[i] = sum;
        if (((Unk800462F0_Mesh *)gEditPathPoints)->used[i + 1] == 0) {
            ((Unk800462F0_Mesh *)gEditPathPoints)->length = sum;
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
    transformPoint(&gTempPos3, &a, (SVECTOR *)&gZeroVec, &gTempPos);
    transformPoint(&gTempPos3, &b, (SVECTOR *)&gZeroVec, &gTempPos2);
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
    transformPoint(&gTempPos2, &a, (SVECTOR *)&gZeroVec, &gTempPos);
    transformPoint(&gTempPos2, &c, (SVECTOR *)&gZeroVec, &gTempPos3);
    transformPoint(&gTempPos2, &b, (SVECTOR *)&gZeroVec, &gTempPos2);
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

INCLUDE_SDATA("asm/dh2/nonmatchings/game_3DE84", D_800B6490);

extern SVECTOR D_800B6490;

void drawCrossMarker(s16 *pos, u8 c) {
    SVECTOR unused = D_800B6490;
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
    SVECTOR unused = D_800B6490;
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
    Unk800462F0_Mesh *mesh = &gCameraPaths[idx];
    Unk800881B0 colours = D_800881B0;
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

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} Unk80040BA4_Vals;

void drawPointNumber();
s32 evalPath(SVECTOR *a, u32 t, s32 unused, SVECTOR *pos, SVECTOR *rot);
void drawDirectionArrow();

void drawPathSpawns(void) {
    Unk80040BA4_Vals *p;
    s16 sxy[4];
    s16 i;
    s16 r;

    p = (Unk80040BA4_Vals *)gCurTask->vals;
    i = 0xFF;
    do {
        if (gSpawns[i].used != 0 && gEditPath == gSpawns[i].path && gEditWaitSpawns == gSpawns[i].waits) {
            projectPoint((SVECTOR *)&gSpawns[i], sxy);
            drawPlusMarker(sxy);
            drawPointNumber(&gSpawns[i], 0x100 - i);
        }
    } while (i--);
    if ((gMaskTriangle & *(volatile s32 *)&gPadHeld) && gEditWaitSpawns == 0) {
        evalPath(gEditPathPoints, gEditTime, 1, &gTempPos, &gTempPos2);
        p->unk0 = gTempPos.vx;
        p->unk4 = gTempPos.vz;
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
} Unk80040D54;

void getFaceCenter32(Unk80040D54 *f, VECTOR *out) {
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
    if (gMaskLeft[1] & *(volatile s32 *)&gMenuPressed) {
        if (++gDebugValue2[i] == 0x100) {
            gDebugValue2[i] = 0;
        }
    }
    if (gMaskLeft[0] & *(volatile s32 *)&gMenuPressed) {
        if (--gDebugValue2[i] == -1) {
            gDebugValue2[i] = 0xFF;
        }
    }
}

extern s16 gDebugValue;

void stepDebugValue2(void) {
    if (gMaskLeft[1] & *(volatile s32 *)&gMenuPressed) {
        if (++gDebugValue == 0x100) {
            gDebugValue = 0;
        }
    }
    if (gMaskLeft[0] & *(volatile s32 *)&gMenuPressed) {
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
    if (gMaskSquare & *(volatile s32 *)&gPadHeld) {
        drawMenuArrow(0x12, gEditMenuRow * 8 + 0x18, 0xFF, 0, 0);
    }
}

extern int FntPrint();

extern char D_800881C8[];
extern char D_800881D4[];
extern char D_800881E0[];
extern char D_800881EC[];
extern char gLevelNames[][16];

void drawEditMenu(void) {
    Unk801F7550 *d = (Unk801F7550 *)gTaskPtrs[4]->vals;

    FntPrint("FREE\n");
    FntPrint(D_800881C8, gEditPath);
    FntPrint(D_800881D4, d->route);
    FntPrint(D_800881E0, gLevelNames[gEditLevel]);
    FntPrint("CARD \n");
    FntPrint("GROUP\n");
    FntPrint(D_800881EC, gEditStep);
}

typedef struct {
    u8 pad0[0xC];
    s16 route;
} Unk80041228;

void updateEditMenu(void) {
    Unk80041228 *p = (Unk80041228 *)gTaskPtrs[4]->vals;

    if ((gMaskUp & gPadPressed[0]) && gEditMenuRow != 0) {
        gEditMenuRow--;
    }
    if ((gMaskDown & gPadPressed[0]) && gEditMenuRow != 6) {
        gEditMenuRow++;
    }
    if (gMaskRight & gPadPressed[0]) {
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
    if (gMaskLeft[0] & gPadPressed[0]) {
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

typedef struct {
    u8 pad0[0x10];
    s16 startPosX;
    s16 startPosY;
    s16 startPosZ;
    u8 pad16[0x2];
    s16 startRotX;
    s16 startRotY;
    s16 startRotZ;
} Unk80041558_P;

typedef struct {
    u8 pad0[0x4];
    s16 menuRow;
    u8 pad6[0x6];
    s16 route;
    u8 padE[0x4];
    s16 levelPart;
    s16 mode;
    u8 pad16[0x2];
    s16 verifyState;
} Unk80041558_T;

extern s16 gEditHolding;
extern s16 gEditMenuOpen;
extern s16 D_800B63C4;

void updateEditMenu(void);

void updateEditMode(void) {
    Unk80041558_P *p = (Unk80041558_P *)gCurTask->vals;
    Unk80041558_T *t = (Unk80041558_T *)gTaskPtrs[4]->vals;
    s32 held = gMaskSquare & *(volatile s32 *)&gPadHeld;

    if ((gMaskCircle & gPadPressed[0]) && gEditHolding == 0) {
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
            p->startPosX = gEditPathPoints[0].vx;
            p->startPosY = gEditPathPoints[0].vy;
            p->startPosZ = gEditPathPoints[0].vz;
            p->startRotX = gEditPathPoints[16].vx;
            p->startRotY = gEditPathPoints[16].vy;
            p->startRotZ = gEditPathPoints[16].vz;
        }
        gEditMenuOpen = 0;
        gEditMenuRow = 0;
        D_800B63C4 = 0;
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

INCLUDE_RODATA("asm/dh2/nonmatchings/game_3DE84", D_80088270);

INCLUDE_RODATA("asm/dh2/nonmatchings/game_3DE84", D_8008827C);

typedef struct {
    u8 pad0[0xC];
    s16 route;
} Unk800418C4_P;

typedef struct {
    u8 pad0[0x10];
    s16 x, y, z;
    u8 pad16[4];
    s16 rotY;
} Unk800418C4_O;

void addEditSpawn(void) {
    Unk800418C4_P *c = (Unk800418C4_P *)gTaskPtrs[4]->vals;
    Unk800418C4_O *o = (Unk800418C4_O *)gCurTask->vals;
    s16 i = 0xFF;
    s16 t;

    do {
        if (gSpawns[i].used == 0) {
            gSpawns[i].x = o->x;
            gSpawns[i].y = o->y;
            gSpawns[i].z = o->z;
            findFloorFace(&gSpawns[i]);
            gSpawns[i].angle = o->rotY;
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
    s16 x;
    s16 y;
    s16 z;
    u8 pad6[0xA];
    s16 tx;
    s16 ty;
    s16 tz;
    u8 pad16[4];
    s16 rotY;
    u8 pad1C[0xA];
    s16 freeCam;
} Unk800419C0;

typedef struct {
    u32 uv0;
    u32 pad4;
    u16 uv2;
    u16 padA;
    u16 uv3;
    u16 padE[11];
    u32 uv1c;
    u8 pad28[0x14];
} Unk800419C0_Tex;

extern SVECTOR gRelPos;

void drawEditCursor(void) {
    Unk800419C0 *d = (Unk800419C0 *)gCurTask->vals;
    DVECTOR xy;
    SVECTOR p;
    POLY_FT4 *prim;
    s32 dx;
    s32 dy;
    s32 dz;
    s16 sx;
    s16 stop;
    s16 sz;

    dx = d->tx - d->x;
    dz = d->tz - d->z;
    dy = d->ty - d->y;
    PushMatrix();
    gRelPos.vx = dx;
    gRelPos.vy = dy;
    gRelPos.vz = dz;
    ApplyMatrix(&gViewMatrix, &gRelPos, &gTempVec);
    SetRotMatrix(&gViewMatrix);
    TransMatrix(&gViewMatrix, &gTempVec);
    SetTransMatrix(&gViewMatrix);
    RotTransPers((SVECTOR *)&gZeroVec, (s32 *)&xy, &gGteP, &gGteFlag);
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
    *(u32 *)&prim->u1 = ((Unk800419C0_Tex *)gTexInfo)[1].uv1c;
    *(u16 *)&prim->u2 = ((Unk800419C0_Tex *)gTexInfo)[1].uv2;
    *(u16 *)&prim->u3 = ((Unk800419C0_Tex *)gTexInfo)[1].uv3;
    AddPrim(gCurOt + 20, gNextRawFT4++);
    drawDirectionArrow(&xy, d->rotY);
    PopMatrix();
    if (d->freeCam == 0) {
        sx = 0x400;
        sz = 0x400;
        do {
            p.vy = d->y;
            p.vx = d->x;
            p.vz = d->z;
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
            gRelPos.vx = d->tx - p.vx;
            gRelPos.vy = d->ty - p.vy;
            gRelPos.vz = d->tz - p.vz;
            ApplyMatrix(&gViewMatrix, &gRelPos, &gTempVec);
            SetRotMatrix(&gViewMatrix);
            TransMatrix(&gViewMatrix, &gTempVec);
            SetTransMatrix(&gViewMatrix);
            RotTransPers((SVECTOR *)&gZeroVec, (s32 *)&xy, &gGteP, &gGteFlag);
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
                p.vx = d->tx;
                d->x = p.vx;
            }
            if (sz == 0) {
                p.vz = d->tz;
                d->z = p.vz;
            }
        } while (stop == 0);
        d->y = p.vy;
        if (sx != 0) {
            d->x = p.vx;
        }
        if (sz != 0) {
            d->z = p.vz;
        }
    }
}

typedef struct {
    u8 pad0[0x10];
    SVECTOR pos;
    SVECTOR rot;
    u8 pad20[6];
    s16 freeCam;
} Unk80041DD8;

typedef struct {
    u8 pad0[0x14];
    s16 mode;
} Unk80041DD8_Hud;

extern SVECTOR D_800B64B0;
extern SVECTOR D_800B64B8;
extern SVECTOR D_800B64C0;
extern SVECTOR D_800B64C8;
extern char D_80088270[];
extern char D_8008827C[];
extern u16 gMaskCircle;
extern u16 gMaskSquare;
extern u16 gMaskR1;
extern u16 gMaskR2;
extern u16 gMaskL1;
extern u16 gMaskL2;
void moveLevel(s32 dx, s32 dy, s32 dz);
void scaleLevel(void);
s16 scaleByFrameStep(s32 n);

void moveEditCursor(void) {
    Unk80041DD8 *p = (Unk80041DD8 *)gCurTask->vals;
    Unk80041DD8_Hud *hud = (Unk80041DD8_Hud *)gTaskPtrs[4]->vals;
    SVECTOR a = D_800B64B0;
    SVECTOR b = D_800B64B8;
    SVECTOR c = D_800B64C0;
    SVECTOR d = D_800B64C8;

    if (gMaskSquare & *(volatile s32 *)&gPadHeld) {
        return;
    }
    if (gMaskCircle & *(volatile s32 *)&gPadHeld) {
        return;
    }
    if (gMaskTriangle & *(volatile s32 *)&gPadHeld) {
        return;
    }
    if (hud->mode != 0) {
        return;
    }
    if (p->freeCam == 0) {
        if ((gMaskCross & gPad2Held) && (gMaskCross & *(volatile s32 *)&gPadHeld)) {
            if (gFrameCount & 8) {
                drawText(0x100, 0x78, D_80088270, 2000, 800, gColorRed, gColorRed);
            }
            if (gMaskUp & gPadPressed[0]) {
                moveLevel(0, 0, gEditStep);
                p->pos.vz += gEditStep;
            }
            if (gMaskDown & gPadPressed[0]) {
                moveLevel(0, 0, -gEditStep);
                p->pos.vz -= gEditStep;
            }
            if (gMaskRight & gPadPressed[0]) {
                moveLevel(-gEditStep, 0, 0);
                p->pos.vx -= gEditStep;
            }
            if (gMaskLeft[0] & gPadPressed[0]) {
                moveLevel(gEditStep, 0, 0);
                p->pos.vx += gEditStep;
            }
        } else {
            if (gMaskUp & *(volatile s32 *)&gPadHeld) {
                p->pos.vz += scaleByFrameStep(gEditStep);
            }
            if (gMaskDown & *(volatile s32 *)&gPadHeld) {
                p->pos.vz -= scaleByFrameStep(gEditStep);
            }
            if (gMaskRight & *(volatile s32 *)&gPadHeld) {
                p->pos.vx -= scaleByFrameStep(gEditStep);
            }
            if (gMaskLeft[0] & *(volatile s32 *)&gPadHeld) {
                p->pos.vx += scaleByFrameStep(gEditStep);
            }
        }
    } else {
        if ((gMaskCross & gPad2Held) && (gMaskCross & *(volatile s32 *)&gPadHeld)) {
            if (gFrameCount & 8) {
                drawText(0x100, 0x78, D_8008827C, 2000, 800, gColorRed, gColorRed);
            }
            if (gMaskRight & gPadPressed[0]) {
                scaleLevel();
            }
            if (gMaskUp & gPadPressed[0]) {
                moveLevel(0, gEditStep, 0);
                p->pos.vy += gEditStep;
            }
            if (gMaskDown & gPadPressed[0]) {
                moveLevel(0, -gEditStep, 0);
                p->pos.vy -= gEditStep;
            }
        } else if (gEditMode != 0) {
            if (gMaskUp & *(volatile s32 *)&gPadHeld) {
                p->pos.vy += gEditStep;
            }
            if (gMaskDown & *(volatile s32 *)&gPadHeld) {
                p->pos.vy -= gEditStep;
            }
            if (gMaskTriangle & *(volatile s32 *)&gPadHeld) {
                findFloorFace(&p->pos);
            }
        } else {
            if (gMaskUp & *(volatile s32 *)&gPadHeld) {
                transformPointZYX(&gCameraRot, &a, &p->pos, &p->pos);
            }
            if (gMaskDown & *(volatile s32 *)&gPadHeld) {
                transformPointZYX(&gCameraRot, &b, &p->pos, &p->pos);
            }
            if (gMaskRight & *(volatile s32 *)&gPadHeld) {
                transformPointZYX(&gCameraRot, &d, &p->pos, &p->pos);
            }
            if (gMaskLeft[0] & *(volatile s32 *)&gPadHeld) {
                transformPointZYX(&gCameraRot, &c, &p->pos, &p->pos);
            }
        }
    }
    if (gMaskL2 & *(volatile s32 *)&gPadHeld) {
        p->rot.vy += scaleByFrameStep(32);
    }
    if (gMaskR2 & *(volatile s32 *)&gPadHeld) {
        p->rot.vy -= scaleByFrameStep(32);
    }
    if (gMaskL1 & *(volatile s32 *)&gPadHeld) {
        p->rot.vx += scaleByFrameStep(16);
    }
    if (gMaskR1 & *(volatile s32 *)&gPadHeld) {
        p->rot.vx -= scaleByFrameStep(16);
    }
}

INCLUDE_SDATA("asm/dh2/nonmatchings/game_3DE84", D_800B64B0);

INCLUDE_SDATA("asm/dh2/nonmatchings/game_3DE84", D_800B64B8);

INCLUDE_SDATA("asm/dh2/nonmatchings/game_3DE84", D_800B64C0);

INCLUDE_SDATA("asm/dh2/nonmatchings/game_3DE84", D_800B64C8);

void storeEditCursor(void) {
    Unk8003F6D0_Src *src = (Unk8003F6D0_Src *)gCurTask->vals;
    Unk801F7550 *cfg = (Unk801F7550 *)gTaskPtrs[4]->vals;
    SVECTOR *v;
    Unk800462F0_Obj *o;

    if (gEditMode == 1) {
        v = &gEditPathPoints[gEditSpawn];
        v->vx = src->x;
        v->vy = src->y;
        v->vz = src->z;
        v[16].vx = src->rotX;
        v[16].vy = src->rotY;
        v[16].vz = src->rotZ;
    }
    if (gEditMode == 2 && gEditHolding != 0) {
        o = &gSpawns[gEditSpawn];
        o->x = src->x;
        o->y = src->y;
        o->z = src->z;
        o->angle = src->rotY;
        o->route = cfg->route;
    }
}

void editorTask(void);

void playTask(void) {
    Unk801F7550 *p = (Unk801F7550 *)gTaskPtrs[4]->vals;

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

extern u16 gMaskR1;
extern u16 gMaskL1;

extern void loadPcLevel(s32 n);

void updatePcFiles(void) {
    u16 *key;

    if (((Unk801F7550 *)gTaskPtrs[4]->vals)->menuOpen == 0) {
        if (*(volatile s32 *)&gMenuPressed & *(key = &gMaskR1)) {
            gPcFileSlot = 0;
        }
        if (*key & *(volatile s32 *)&gPad2Held) {
            FntPrint("X TO SAVE %d\n", gPcFileSlot);
            if (gMaskCross & *(volatile s32 *)&gPad2Held) {
                savePcLevel(gPcFileSlot);
            }
        }
        if (gMaskL1 & *(volatile s32 *)&gPad2Held) {
            FntPrint("A TO LOAD %d\n", gPcFileSlot);
            if (gMaskTriangle & *(volatile s32 *)&gPad2Held) {
                loadPcLevel(gPcFileSlot);
            }
        }
        if (gMaskRight & *(volatile s32 *)&gMenuPressed) {
            gPcFileSlot = (gPcFileSlot + 1) % 9;
        }
        if (gMaskLeft[0] & *(volatile s32 *)&gMenuPressed) {
            gPcFileSlot = absInt(gPcFileSlot - 1) % 9;
        }
    }
}

void deletePathPoint(idx, n)
s16 idx;
s16 n;
{
    Unk800462F0_Mesh *m;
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
extern u16 gMaskCircle;
extern u16 gMaskSquare;
extern u16 gMaskR2;
extern u16 gMaskL2;
extern u16 gMaskSelect;
extern u16 gMaskStart;
extern u16 gMaskMouseLeft;
void clearSparePaths(void);
void drawMapTopDown(void);
void drawEditCursor(void);
void drawMap();
void FntFlush();

typedef struct {
    SVECTOR unk0;
    u8 pad8[8];
    SVECTOR pos;
    SVECTOR rot;
    u8 pad20[2];
    s16 unk22;
    s16 unk24;
    s16 freeCam;
} Unk80042AD8;

void editorTask(void) {
    Unk80042AD8 *p = (Unk80042AD8 *)gCurTask->vals;
    struct Task *t;
    s16 *hud = (s16 *)gTaskPtrs[4]->vals;
    s16 start;

    if (gMaskSelect & gPadPressed[0]) {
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
    if ((gMaskSquare & *(volatile s32 *)&gPadHeld) && (gMaskCircle & *(volatile s32 *)&gPadHeld) && (gMaskSquare & gPad2Held) && (gMaskCircle & gMenuPressed)) {
        clearSparePaths();
    }
    if (*hud == 0) {
        if (gMaskR2 & *(volatile s32 *)&gPad2Held) {
            p->unk0.vy += 0x40;
        }
        if (gMaskL2 & *(volatile s32 *)&gPad2Held) {
            p->unk0.vy -= 0x40;
        }
    }
    if (*hud != 0) {
        if (!(*(volatile s32 *)&gPad2Held & 0xF0F0)) {
            p->unk22 = 5;
        } else if (p->unk22-- < 0) {
            p->unk22 = 0;
            *(volatile s32 *)&gPad2Held = 0;
        }
    }
    updatePcFiles();
    if (gEditWaitSpawns != 0) {
        drawPathBar(gEditTime, 240000, 0, 0, 0xA0);
    } else {
        drawPathBar(gEditTime, ((Unk800462F0_Mesh *)gEditPathPoints)->length, 0, 0xA0, 0);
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
    if ((gMaskCircle & gPadPressed[0]) && (gMaskCross & *(volatile s32 *)&gPadHeld) && gEditHolding != 0) {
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
    if (gMaskCross & gPadPressed[0]) {
        if (gEditMode == 0) {
            pickNearestItem();
            loadEditCursor();
            gEditHolding = -1;
        } else if (gEditMode == 1) {
            if (gEditSpawn < 15) {
                ((Unk800462F0_Mesh *)gEditPathPoints)->used[gEditSpawn] = 1;
                gEditSpawn++;
                if (((Unk800462F0_Mesh *)gEditPathPoints)->used[gEditSpawn] != 0) {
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
    if (!(gMaskCross & *(volatile s32 *)&gPadHeld) && gEditHolding != 0) {
        gEditHolding = 0;
        gEditMode = 0;
        gEditSpawn = 0;
    }
    moveEditCursor();
    storeEditCursor();
    if (gPadTypes == 2) {
        start = gMaskMouseLeft & gPadPressed[0];
    } else if (gPadTypes == 1) {
        start = gMaskStart & gPadPressed[0];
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
        gCameraPos.vx = p->unk0.vx;
        gCameraPos.vy = p->unk0.vy;
        gCameraPos.vz = p->unk0.vz;
        updateViewMatrix();
        drawMapTopDown();
        drawEditCursor();
    } else {
        if ((gMaskTriangle & *(volatile s32 *)&gPadHeld) && gEditWaitSpawns != 0) {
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

extern char gCameraKinds[][24];

extern void FntFlush();

void editPathKind(void) {
    FntPrint(gDebugFont2, "PATH %d\n\n", gEditPath);
    FntPrint(gDebugFont2, "TYPE:\n%s\n", gCameraKinds[((Unk800462F0_Mesh *)gEditPathPoints)->kind]);
    FntFlush(gDebugFont2);
    if (gMaskCircle & *(volatile s32 *)&gMenuPressed) {
        ((Unk800462F0_Mesh *)gEditPathPoints)->kind = (((Unk800462F0_Mesh *)gEditPathPoints)->kind + 1) % 9;
    }
    if (gMaskSquare & *(volatile s32 *)&gMenuPressed) {
        if (--((Unk800462F0_Mesh *)gEditPathPoints)->kind < 0) {
            ((Unk800462F0_Mesh *)gEditPathPoints)->kind = 8;
        }
    }
}

typedef struct {
    char name[0x10];
    char lines[10][18];
} Unk80095620;

typedef struct {
    u8 pad0[0xE];
    s16 unkE;
} Unk800434A4_Vals;

extern Unk80095620 gOpPages[];
extern char D_800B64D0[];
extern char D_800B64D8[];
extern s16 gOpMenuLength;

void printOpMenu(void) {
    Unk800434A4_Vals *v;
    s16 i;

    v = (Unk800434A4_Vals *)gCurTask->vals;
    FntPrint(gDebugFont2, D_800B64D0, gOpPages[v->unkE].name);
    for (i = 0; gOpPages[v->unkE].lines[i][0] != 0; i++) {
        FntPrint(gDebugFont2, D_800B64D8, gOpPages[v->unkE].lines[i]);
    }
    gOpMenuLength = i - 2;
}

INCLUDE_SDATA("asm/dh2/nonmatchings/game_3DE84", D_800B64D0);

INCLUDE_SDATA("asm/dh2/nonmatchings/game_3DE84", D_800B64D8);

typedef struct {
    u8 pad0[0x80];
    s16 name[0x20];
} Unk800435FC;

void printRouteName(s32 id, s16 row, s16 len) {
    s16 i;
    u16 ch;

    for (i = 0; i < len; i++) {
        ch = ((Unk800435FC *)gRoutes)[row].name[i];
        if (((Unk800435FC *)gRoutes)[row].name[i] == 0) {
            ((Unk800435FC *)gRoutes)[row].name[i] = ' ';
            ch = ' ';
        }
        FntPrint(id, "%c", (u8)ch);
    }
}

typedef struct {
    u8 pad0[0xA];
    s16 top;
    s16 row;
} Unk800436BC;

typedef struct {
    s16 code[0x20];
    s16 arg[0x20];
    s16 name[0x20];
} CamScript;

extern s32 gBonusScores[];
extern char D_80094CFC[][52];
extern char gAttackNames[][16];
extern char gRouteOpNames[][16];
extern char gModelNames[][16];
extern char gGunNames[][12];
extern char gBulletNames[][16];
extern char gCheatNames[][16];
extern char gMoveKinds[][32];
extern char D_800960F8[][18];
extern char gSpinKinds[][20];
extern char gEffectNames[][16];
extern char gPathSpeeds[][24];
extern char D_80096A80[][20];
extern char D_80096CBB[][26];
extern char *gBonusNames[];
extern s16 gRouteOpCount;
extern s16 D_800B6B10;
extern struct Task *D_801F7550;

void printRoute(void) {
    Unk800436BC *d = (Unk800436BC *)D_801F7550->vals;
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
            FntPrint(gDebugFont, " %s\n", D_80094CFC[k]);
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
            FntPrint(gDebugFont, " %s\n", gMoveKinds[val]);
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
            FntPrint(gDebugFont, " %s\n", D_80096CBB[val]);
            val++;
            ((CamScript *)gRoutes)[d->row].arg[n + d->top] = val;
        } else if (code == 0x31 || code == 0x34 || code == 0x38) {
            FntPrint(gDebugFont, "\n");
        } else if (code == 0x17 || code == 0x19) {
            if (val == 0) {
                val = 88;
            }
            val = (val - 1) % 88;
            FntPrint(gDebugFont, " %s\n", D_800960F8[val]);
            val++;
            ((CamScript *)gRoutes)[d->row].arg[n + d->top] = val;
        } else if (code == 0xC || code == 0x22) {
            if (val == 0) {
                val = 8;
            }
            val = (val - 1) % 8;
            FntPrint(gDebugFont, " %s\n", gPathSpeeds[val]);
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
            FntPrint(gDebugFont, " %s\n", D_80096A80[val]);
            val++;
            ((CamScript *)gRoutes)[d->row].arg[n + d->top] = val;
        } else if (code == 0x21) {
            if (val == 0) {
                val = 8;
            }
            val = (val - 1) % 8;
            FntPrint(gDebugFont, " %s\n", gSpinKinds[val]);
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
    D_800B6B10 = n;
    n = 0;
    while (((CamScript *)gRoutes)[d->row].code[n] != 0) {
        n++;
    }
    gRouteOpCount = n;
}

typedef struct {
    u8 pad0[4];
    s16 menuRow;
    u8 pad6[0xA];
    s16 level;
    u8 levelPart;
    u8 pad13[3];
    s16 file;
    s16 verifyState;
    u8 pad1A[2];
    s16 firstRoute;
    s16 lastRoute;
} Unk800446B8;

void printCardMenu(void) {
    Unk800446B8 *p = (Unk800446B8 *)gCurTask->vals;
    char name[8];

    strcpy(name, gLevelNames[p->level]);
    name[4] = p->levelPart + '1';
    name[5] = '\0';
    FntPrint(gDebugFont2, "CARD \n\n");
    FntPrint(gDebugFont2, D_800881E0, gCardFiles[p->file]);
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
    Unk800446B8 *p = (Unk800446B8 *)gCurTask->vals;
    char name[8];

    strcpy(name, "GROUP");
    name[5] = p->levelPart + 'A';
    name[6] = '\0';
    FntPrint(gDebugFont2, "GROUPS\n\n");
    FntPrint(gDebugFont2, D_800881E0, gCardFiles[p->file]);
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

s16 D_800B6570 = 0;

INCLUDE_SDATA("asm/dh2/nonmatchings/game_3DE84", D_800B6572);

extern s32 gDebugFont;
extern char D_8008839C[];

void printCardFiles(void) {
    s16 i;

    FntPrint(gDebugFont, D_8008839C);
    for (i = 0; gCardFiles[i][0] != 0; i++) {
        FntPrint(gDebugFont, D_800B64D8, gCardFiles[i]);
    }
}

typedef struct {
    u8 pad0[4];
    s16 menuRow;
    s16 routeRow;
    u8 pad8[4];
    s16 route;
    u8 padE[2];
    s16 level;
    s16 levelPart;
    s16 mode;
    s16 file;
    u8 pad18[4];
    s16 firstRoute;
    s16 lastRoute;
} Unk80044E08;

void updateCardMenu(void) {
    Unk80044E08 *p = (Unk80044E08 *)gCurTask->vals;
    char name[8];

    strcpy(name, gLevelNames[p->level]);
    name[4] = p->levelPart + '1';
    name[5] = '\0';
    printCardMenu();
    printCardFiles();
    FntFlush(gDebugFont2);
    FntFlush(gDebugFont);
    if (gMaskRight & gPadPressed[0]) {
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
    if (gMaskLeft[0] & gPadPressed[0]) {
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
    if (gMaskDown & gPadPressed[0]) {
        if (p->menuRow < 5) {
            p->menuRow++;
        }
    }
    if (gMaskUp & gPadPressed[0]) {
        if (p->menuRow > 0) {
            p->menuRow--;
        }
    }
    if (gMaskCross & gPadPressed[0]) {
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
    Unk80044E08 *p = (Unk80044E08 *)gCurTask->vals;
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
    if (gMaskRight & gPadPressed[0]) {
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
    if (gMaskLeft[0] & gPadPressed[0]) {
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
    if (gMaskDown & gPadPressed[0]) {
        if (p->menuRow < 7) {
            p->menuRow++;
        }
    }
    if (gMaskUp & gPadPressed[0]) {
        if (p->menuRow > 0) {
            p->menuRow--;
        }
    }
    if (gMaskCross & gPadPressed[0]) {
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
} Unk800451F4_Pal;

extern Unk800451F4_Pal gClipRoute;
extern Unk800451F4_Pal gUndoRoute;
extern u8 gColorGreen[];
extern u16 gMaskR2;
extern s16 D_800B6570;

s32 copyPasteRoute(void) {
    Unk801F7550 *d = (Unk801F7550 *)gTaskPtrs[4]->vals;
    Unk800451F4_Pal *pal = (Unk800451F4_Pal *)(gRoutes + d->route * 192);
    s16 i;

    if (gMaskR2 & *(volatile s32 *)&gPad2Held) {
        drawText(0x100, 0x50, "A TO COPY", 0x708, 0x1F4, gColorRed, gColorGreen);
        if (gCopiedRoute == d->route) {
            drawText(0x100, 0x61, "X TO UNDO", 0x708, 0x1F4, gColorRed, gColorGreen);
        } else {
            drawText(0x100, 0x61, "X TO PASTE", 0x708, 0x1F4, gColorRed, gColorGreen);
        }
        if (gMaskTriangle & *(volatile s32 *)&gMenuPressed) {
            i = 31;
            do {
                gClipRoute.r[i] = pal->r[i];
                gClipRoute.g[i] = pal->g[i];
                gClipRoute.b[i] = pal->b[i];
            } while (i--);
            D_800B6570 = 0;
            return -1;
        }
        if (gMaskCross & *(volatile s32 *)&gMenuPressed) {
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

typedef struct {
    s16 active;
    s16 column;
    s16 menuRow;
    s16 routeRow;
    s16 unk8;
    s16 scroll;
    s16 route;
    s16 menuPage;
    s16 level;
    s16 unk12;
    s16 mode;
    s16 file;
    s16 unk18;
    s16 nameCol;
} Unk800454AC;

typedef struct {
    s16 op[32];
    s16 arg[32];
    s16 name[32];
} Unk800454AC_Row;

typedef struct {
    struct {
        s16 op;
        char name[16];
    } items[10];
    u8 padB4[0x10];
} Unk80095640;

extern Unk80095640 gOpPageItems[];
extern u8 gNameChars[];
extern s16 D_801F9784[];
extern s16 gCardListPending;
extern s16 gRouteOpCount;
void editPathKind(void);
void updateCardMenu(void);

void routeEditorTask(void) {
    Unk800454AC *p = (Unk800454AC *)gCurTask->vals;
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
    if ((gMaskStart & *(volatile s32 *)&gMenuPressed) && gOptions->debugMode != 0) {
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
        if (gMaskCircle & *(volatile s32 *)&gMenuPressed) {
            if (p->nameCol != 15) {
                p->nameCol++;
            } else {
                p->nameCol = 0;
            }
        }
    } else if (gMaskCircle & *(volatile s32 *)&gMenuPressed) {
        p->route = (p->route + 1) % 128;
    }
    if (p->routeRow == -1) {
        if (gMaskSquare & *(volatile s32 *)&gMenuPressed) {
            if (p->nameCol != 0) {
                p->nameCol--;
            } else {
                p->nameCol = 15;
            }
        }
    } else if (gMaskSquare & *(volatile s32 *)&gMenuPressed) {
        p->route--;
        if (p->route == -1) {
            p->route = 127;
        }
    }
    if ((s16)copyPasteRoute() != 0) {
        return;
    }
    if (gMaskL2 & *(volatile s32 *)&gPad2Held) {
        p->column = 1;
        if (gMaskRight & *(volatile s32 *)&gMenuPressed) {
            p->menuPage++;
            if (p->menuPage == 10) {
                p->menuPage = 0;
            }
        }
        if (gMaskLeft[0] & *(volatile s32 *)&gMenuPressed) {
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
        if (gMaskCross & *(volatile s32 *)&gMenuPressed) {
            for (i = 1; gNameChars[i] != 0; i++) {
                if (gNameChars[i] == ((Unk800454AC_Row *)gRoutes)[p->route].name[p->nameCol]) {
                    ((Unk800454AC_Row *)gRoutes)[p->route].name[p->nameCol] = gNameChars[i - 1];
                    i = 0;
                    break;
                }
            }
            if (i != 0) {
                ((Unk800454AC_Row *)gRoutes)[p->route].name[p->nameCol] = '0';
            }
        }
    } else if (gMaskTriangle & *(volatile s32 *)&gMenuPressed) {
        row = p->routeRow + p->scroll;
        i = 31;
        while (i--) {
            if (((Unk800454AC_Row *)gRoutes)[p->route].op[i] == 0xB || ((Unk800454AC_Row *)gRoutes)[p->route].op[i] == 0xE || ((Unk800454AC_Row *)gRoutes)[p->route].op[i] == 0x33 || ((Unk800454AC_Row *)gRoutes)[p->route].op[i] == 0x45) {
                if (((Unk800454AC_Row *)gRoutes)[p->route].arg[i] > row) {
                    ((Unk800454AC_Row *)gRoutes)[p->route].arg[i]++;
                }
            }
        }
        for (i = 31; i > p->routeRow + p->scroll; i--) {
            ((Unk800454AC_Row *)gRoutes)[p->route].op[i] = ((Unk800454AC_Row *)gRoutes)[p->route].op[i - 1];
            ((Unk800454AC_Row *)gRoutes)[p->route].arg[i] = ((Unk800454AC_Row *)gRoutes)[p->route].arg[i - 1];
        }
        ((Unk800454AC_Row *)gRoutes)[p->route].op[p->routeRow + p->scroll] = gOpPageItems[p->menuPage].items[p->menuRow].op;
        if (gOpPageItems[p->menuPage].items[p->menuRow].op == 0x1C) {
            ((Unk800454AC_Row *)gRoutes)[p->route].arg[p->routeRow + p->scroll] = 0x52;
        } else if (gOpPageItems[p->menuPage].items[p->menuRow].op == 0x40) {
            ((Unk800454AC_Row *)gRoutes)[p->route].arg[p->routeRow + p->scroll] = D_801F9784[p->route];
        } else {
            ((Unk800454AC_Row *)gRoutes)[p->route].arg[p->routeRow + p->scroll] = 1;
        }
    }
    if ((gMaskRight & *(volatile s32 *)&gMenuPressed) && p->column == 2) {
        ((Unk800454AC_Row *)gRoutes)[p->route].arg[p->routeRow + p->scroll]++;
    }
    if ((gMaskLeft[0] & *(volatile s32 *)&gMenuPressed) && p->column == 2) {
        ((Unk800454AC_Row *)gRoutes)[p->route].arg[p->routeRow + p->scroll]--;
    }
    if (gMaskUp & *(volatile s32 *)&gMenuPressed) {
        if (p->column == 1) {
            if (p->menuRow != 0) {
                p->menuRow--;
            } else if (p->unk8 != 0) {
                p->unk8--;
            }
        } else if (p->routeRow > 0) {
            p->routeRow--;
        } else if (p->scroll > 0) {
            p->scroll--;
        } else {
            p->routeRow = -1;
        }
    }
    if (gMaskDown & *(volatile s32 *)&gMenuPressed) {
        if (p->column == 1) {
            if (p->menuRow < 8) {
                p->menuRow++;
            } else if (p->unk8 + p->menuRow < gOpMenuLength) {
                p->unk8++;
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
        if (gMaskTriangle & *(volatile s32 *)&gMenuPressed) {
            for (i = 0; gNameChars[i] != 0; i++) {
                if (gNameChars[i] == ((Unk800454AC_Row *)gRoutes)[p->route].name[p->nameCol]) {
                    ((Unk800454AC_Row *)gRoutes)[p->route].name[p->nameCol] = gNameChars[i + 1];
                    i = 0;
                    break;
                }
            }
            if (i != 0) {
                ((Unk800454AC_Row *)gRoutes)[p->route].name[p->nameCol] = '0';
            }
        }
    } else if (gMaskCross & *(volatile s32 *)&gMenuPressed) {
        row = p->routeRow + p->scroll;
        i = 31;
        while (i--) {
            if (((Unk800454AC_Row *)gRoutes)[p->route].op[i] == 0xB || ((Unk800454AC_Row *)gRoutes)[p->route].op[i] == 0xE || ((Unk800454AC_Row *)gRoutes)[p->route].op[i] == 0x33) {
                if (((Unk800454AC_Row *)gRoutes)[p->route].arg[i] > row) {
                    ((Unk800454AC_Row *)gRoutes)[p->route].arg[i]--;
                }
            }
        }
        for (i = p->routeRow + p->scroll; i < 32; i++) {
            ((Unk800454AC_Row *)gRoutes)[p->route].op[i] = ((Unk800454AC_Row *)gRoutes)[p->route].op[i + 1];
            ((Unk800454AC_Row *)gRoutes)[p->route].arg[i] = ((Unk800454AC_Row *)gRoutes)[p->route].arg[i + 1];
        }
        ((Unk800454AC_Row *)gRoutes)[p->route].op[31] = 0;
    }
}

void routeEditorTask(void);

typedef struct {
    s16 active;
    s16 column;
    s16 menuRow;
    s16 routeRow;
    s16 unk8;
    s16 scroll;
    s16 route;
    s16 menuPage;
    s16 level;
    s16 unk12;
    s16 mode;
    s16 file;
    s16 unk18;
    s16 nameCol;
    s16 firstRoute;
    s16 lastRoute;
} Unk80046224;

void routeEditorInitTask(void) {
    struct Task *t = gCurTask;
    Unk80046224 *p = (Unk80046224 *)t->vals;

    p->menuPage = 0;
    p->active = 0;
    p->route = 0;
    p->menuRow = 0;
    p->unk8 = 0;
    p->routeRow = 0;
    p->scroll = 0;
    p->column = 1;
    p->level = gLoadedLevel;
    p->unk12 = 0;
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

typedef struct {
    s16 posX;
    s16 posY;
    s16 posZ;
    u8 pad6[0xA];
    s16 unk10;
    s16 unk12;
    s16 unk14;
    u8 pad16[2];
    s16 rotX;
    s16 rotY;
    s16 rotZ;
    u8 pad1E[8];
    s16 freeCam;
} Unk80046498;

void routeEditorInitTask(void);
void playTask(void);

void startPlayTask(void) {
    Unk80046498 *p;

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
    p = (Unk80046498 *)gCurTask->vals;
    gDebugValue2[0] = 0;
    gDebugValue2[1] = 1;
    p->posX = 0;
    p->posZ = 0;
    p->posY = 0x1000;
    p->unk12 = 0;
    p->unk10 = 0;
    p->unk14 = 0;
    p->rotX = 0;
    p->rotY = 0;
    p->rotZ = 0;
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
