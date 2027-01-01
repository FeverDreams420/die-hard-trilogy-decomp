#include "common.h"
#include "psyq/libcd.h"
#include "psyq/libetc.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "psyq/stdio.h"
#include "task.h"
#include "dh1/cd.h"
#include "dh1/gun.h"
#include "dh1/object.h"
#include "dh1/psyq.h"
#include "dh1/world.h"
#include "dh1/actor/enemy.h"
#include "dh1/engine/exe_load.h"
#include "dh1/engine/sound.h"
#include "dh1/engine/task.h"
#include "dh1/gfx/model.h"
#include "dh1/gfx/tex_info.h"
#include "dh1/level/collision.h"
#include "dh1/level/level_load.h"
#include "dh1/level/path.h"
#include "dh1/main.h"
#include "dh1/object/level_object.h"
#include "dh1/object/scenery.h"
#include "dh1/ui/title.h"

void loadTexturesTask(void);
void loadPalettesTask(void);

long SpuIsTransferCompleted(long flag);
extern s16 gMaxLevelObjects[];
extern volatile s16 gCdDoneDelay;
extern volatile s16 gCdFirstLoad;
extern s16 gCdLoadingFile;
extern u16 *gHeightFile;
extern u16 gSpawnRecordCount;
extern volatile s16 gCdFileIndex;
extern u32 *gCdDest;
extern volatile s16 gCdWaitFrames;
extern u16 gRouteCount;
extern volatile s16 gCdSeekWait;
extern volatile s16 gCdRetries;
void loadLevelStepTask();
void startTextureLoad(void *file);


void resetCdDrive(void) {
    u8 result[8];

    CdSync(0, result);
    CdControl(10, 0, result);
    CdSync(0, result);
    CdInit();
}

typedef struct {
    s32 offset;
    s32 size;
    s32 unused0; /* zero in the files */
    s32 unused1; /* zero in the files */
} PackEntry;

typedef struct {
    s32 count;
    PackEntry entries[1];
} Pack;

void *getPackEntry(void *data, s16 i) {
    Pack *pack = data;
    return (u8 *)pack + pack->entries[i].offset;
}

u32 getPackEntrySize(void *data, s16 i) {
    return ((Pack *)data)->entries[i].size;
}

s32 getPackEntryUnused0(void *data, s16 i) {
    return ((Pack *)data)->entries[i].unused0;
}

s32 getPackEntryUnused1(void *data, s16 i) {
    return ((Pack *)data)->entries[i].unused1;
}

void cdInitStub(void) {
}

void cdReadDone(void) {
    gCdDoneDelay = 20;
}

void reloadLoader(void) {
    printf("Multiple fails, reloading loader\n");
    ResetGraph(3);
    PadStop();
    StopPAD();
    SpuQuit();
    flushICache();
    startNextExe(1);
}

void loadFileTask(void) {
    u8 unused[8];
    u8 result[8];
    CdFileEntry *e;
    s16 r;

    if (gCdSeekWait != 0) {
        r = CdSync(1, result);
        printf("CD Sync Param %d\n", result[0]);
        printf("CD Sync Return %d\n", r);
        if (r == 5) {
            gCdWaitFrames = 601;
        } else if (r == 2) {
            ResetCallback();
            CdReadCallback(cdReadDone);
            CdRead((u32)(((CdFileEntry *)gCdFiles)[gCdFileIndex].size + 0x7FF) >> 11, gCdDest, 0x80);
            gCdSeekWait = 0;
        }
    }
    if (gCdDoneDelay != 0) {
        gCdDoneDelay--;
        if (gCdDoneDelay == 0) {
            flushICache();
            gCdLoadingFile = 0;
            gCurTask->func = gLoadDoneFunc;
            return;
        }
    }
    gCdWaitFrames++;
    if (gCdWaitFrames >= 601) {
        printf("File search time out...\n ");
        gCdRetries++;
        if (gCdRetries >= 4) {
            reloadLoader();
        }
        gCdWaitFrames = 0;
        gCdDoneDelay = 0;
        ResetCallback();
        CdReadCallback(NULL);
        if (gCdFirstLoad != 0) {
            gCdSeekWait = 100;
            gCdFirstLoad = 0;
        } else {
            gCdSeekWait = 25;
        }
        e = &((CdFileEntry *)gCdFiles)[gCdFileIndex];
        resetCdDrive();
        CdControl(0x15, e->loc, 0);
    }
}

void startFileLoad(void *dest, s32 index) {
    s32 file;

    gCdRetries = 0;
    gCdWaitFrames = 0;
    gCdDoneDelay = 0;
    file = index;
    gCdLoadingFile = file;
    ResetCallback();
    if (gCdFirstLoad != 0) {
        gCdSeekWait = 100;
    } else {
        gCdSeekWait = 30;
    }
    gCdFileIndex = file;
    gCdDest = dest;
    if (((CdFileEntry *)gCdFiles)[(s16)file].size == 0) {
        reloadLoader();
    }
    CdControl(0x15, ((CdFileEntry *)gCdFiles)[(s16)file].loc, 0);
    gCdFirstLoad = 0;
}

void loadLevelTask(void) {
    LevelLoader *data;

    gReuseLevel = 0;
    data = (LevelLoader *)gCurTask->vals;
    gLoadState = 7;
    gLoadPtr = gLevelMem;
    gTexInfo = allocLevelMem(0x8400);
    gPathTable = allocLevelMem(0x10000);
    gLooks = allocLevelMem(0xF0);
    gLevelObjects = allocLevelMem(gMaxLevelObjects[gLevel] * 180);
    gCdFirstLoad = -1;
    CdReadCallback(cdReadDone);
    startFileLoad(gLoadPtr, gLevel + 0x55);
    data->step = 0;
    gLoadDoneFunc = loadLevelStepTask;
    gCurTask->func = loadFileTask;
}

void loadModelsTask(void) {
    LevelLoader *data = (LevelLoader *)gCurTask->vals;
    s16 *file = data->models;
    s16 end = *file;
    s16 done = 0;
    s16 i;

    if (data->index + 50 < *file) {
        end = data->index + 50;
    } else {
        done = -1;
    }
    for (i = data->index; i < end; i++) {
        gModels[i] = gLoadPtr;
        gLoadPtr = loadModel(getPackEntry(file, i), gLoadPtr);
    }
    data->index = end;
    if (done) {
        gCurTask->func = loadLevelStepTask;
    }
}

void loadHeights(void *file) {
    u16 *p;

    gHeightFile = p = getPackEntry(file, 0);
    gHeightCells = p + 3;
    gGridHeightsPerRow = *p;
}

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad6;
} MapVert;

typedef struct {
    MapVert *v[4];
    u16 shade;
    u16 flags;
} MapFace;

typedef struct {
    u8 pad0[4];
    u16 w;
    u8 pad6[2];
    u16 h;
    u8 padA[2];
    s32 nfaces;
    s32 nverts;
    MapFace faces[1];
} MapHdr;

void loadGrid(void *file) {
    MapHdr *hdr = getPackEntry(file, 3);
    MapFace *f;
    MapVert *verts;
    GridCell *c;
    MapVert *a;
    MapVert *b;
    s32 i;
    s32 j;
    s16 k;
    s16 dx;
    s16 dz;
    u16 w;
    u16 h;
    s32 nv;
    GridCell *vc;
    s16 t;

    w = hdr->w;
    gGrid.w = w;
    h = hdr->h;
    gGrid.h = h;
    gGrid.nfaces = hdr->nfaces;
    nv = hdr->nverts;
    gGrid.unk0 = 1;
    f = gGrid.faces = hdr->faces;
    gGrid.cells = (GridCell *)&f[gGrid.nfaces];
    vc = &gGrid.cells[gGrid.w * gGrid.h];
    gGrid.z = gGrid.h >> 1;
    gGrid.width = w << 9;
    gGrid.depth = h << 9;
    gGrid.x = gGrid.w >> 1;
    gGrid.nverts = nv;
    gGrid.verts = (MapVert *)vc;
    verts = gGrid.verts;
    c = gGrid.cells;
    for (i = 0; i < gGrid.nverts; i++) {
        verts[i].y += gLevelFloorY[gLevel];
    }
    i = gGrid.w * gGrid.h;
    while (i--) {
        c->handler = 0;
        if ((s32)c->faces == -1) {
            c->faces = NULL;
        } else {
            c->faces = (ModelFace *)&f[(s32)c->faces];
        }
        c++;
    }
    for (i = 0; i < gGrid.nfaces; i++, f++) {
        gFaceTypeCounts[f->flags & 0x1F]++;
        j = (s32)f->v[0];
        f->v[0] = &verts[j];
        j = (s32)f->v[1];
        f->v[1] = &verts[j];
        j = (s32)f->v[2];
        f->v[2] = &verts[j];
        if ((s32)f->v[3] == -1) {
            f->v[3] = f->v[2];
        } else {
            f->v[3] = &verts[(s32)f->v[3]];
        }
        k = (s16)f->flags >> 9;
        if (gLevel == 0) {
            if (k != 0) {
                k--;
            }
        } else if (k == 8) {
            k = 7;
        }
        f->flags = (k << 8) | (f->flags & 0xFF);
        if (f->shade == 0) {
            f->flags |= (randRange(15) << 8) + 4;
            randRange(15);
            f->shade = 0x7F;
            f->flags |= 0x304;
        }
        f->shade *= 44;
        t = f->flags & 0x1F;
        if (t >= 30) {
            a = f->v[1];
            b = f->v[0];
            dx = (a->x - b->x) >> 1;
            dz = (a->z - b->z) >> 1;
            f->v[0]->x += dx;
            f->v[0]->z += dz;
            f->v[1]->x = SquareRoot0(dx * dx + dz * dz);
        } else if (t == 15) {
            f->flags = (f->flags & 0xFF00) | 2;
        }
    }
}

void loadPathNodes(void *file) {
    PathNode *node;
    u32 count;
    u32 n;
    s16 i;

    gPathNodes = getPackEntry(file, 1);
    count = getPackEntrySize(file, 1) >> 5;
    i = 0;
    while (1) {
        n = count--;
        if (n == 0) break;
        node = &gPathNodes[i];
        i++;
        node->x -= gGrid.x << 9;
        node->z -= gGrid.z << 9;
        node->liftYaw = 0;
        node->liftModel = 0;
        node->liftY = 0;
        node->liftBusy = 0;
    }
    gPathNodeCount = i;
}

typedef struct {
    u16 n;
    s32 off;
} PackSection;

void loadSpawns(void *file) {
    PackSection *hdr;
    u16 *src;
    s16 i;

    hdr = getPackEntry(file, 4);
    gSpawnTriggers = (u8 *)hdr + hdr[0].off;
    gSpawnRecords = (u8 *)hdr + hdr[1].off;
    src = (u16 *)((u8 *)hdr + hdr[2].off);
    gRoutes = (u8 *)hdr + hdr[3].off;
    gSpawnTriggerCount = hdr[0].n;
    gSpawnRecordCount = hdr[1].n;
    gRouteCount = hdr[3].n;
    gLookCount = hdr[2].n;
    for (i = 0; i < gLookCount; i++) {
        gLooks[i].headTex = src[0] * 0x2C;
        gLooks[i].shirtTex = src[1] * 0x2C;
        gLooks[i].legsTex = src[2] * 0x2C;
        gLooks[i].shoesTex = src[3] * 0x2C;
        gLooks[i].overlayTex = src[4] * 0x2C;
        gLooks[i].bodyType = src[5];
        src += 6;
    }
}

typedef struct {
    s16 dx, dz;
    s16 w, d;
    s16 yaw;
} PanelBox;

/* LevelObject from 0x2C: a vertical quad, four corner pointers and the corners. */
extern PanelBox gPanelBoxes[];
extern PanelBox gPanelBoxes2[];

#define OBJ gLevelObjects[gLevelObjectIndex]

void loadObjectsTask(void) {
    LevelLoader *vals;
    u16 *script;
    LevelObject *obj;
    WallPanel *quad;
    GridCell *cell;
    s16 left;
    s16 tmp;
    s16 tmp2;
    s16 code;
    s32 type;
    s32 variant;
    s32 hi;
    s16 bits;
    s16 alt;
    u16 shade;
    u16 x, z;
    u16 next;
    s16 done;

    vals = (LevelLoader *)gCurTask->vals;
    script = vals->objects;
    gLevelObjectIndex = vals->index;
    left = 50;
    if (gLevelObjectIndex < gLevelObjectCount) {
        do {
            obj = &OBJ;
            obj->active = -1;
            obj->pos.vx = *script++ - (gGrid.x << 9);
            obj->pos.vy = 0x400;
            obj->pos.vz = *script++ - (gGrid.z << 9);
            code = *script;
            obj->type = code;
            script += 2;
            tmp = obj->pos.vx + (gGrid.x << 9);
            tmp2 = obj->pos.vz + (gGrid.z << 9);
            tmp /= 1024;
            obj->box.cell = tmp + ((tmp2 / 1024) << 5);
            hi = (s16)code >> 8;
            OBJ.pos.vy = getFloorHeight(obj, (s32 *)&tmp, (s32 *)&tmp);
            OBJ.col = (OBJ.pos.vx >> 9) + gGrid.x;
            OBJ.row = (OBJ.pos.vz >> 9) + gGrid.z;
            cell = gGrid.cells + gGrid.w * (u16)OBJ.row + (u16)OBJ.col;
            type = hi;
            cell->handler = gObjectUpdateFuncs[type];
            variant = (u16)code;
            variant &= 0xFF;
            bits = variant;
            cell->object = gLevelObjectIndex;
            OBJ.box.attacker = gLevelObjectIndex;
            code = type;
            if (type < 0x30) {
                alt = type >= 0x20 ? -1 : 0;
                do {
                    shade = OBJ.type >> 12;
                    code &= 0xF;
                    quad = &OBJ.part.panel;
                    x = OBJ.pos.vx & ~0x1FF;
                    OBJ.pos.vx = x + 0x100;
                    z = OBJ.pos.vz & ~0x1FF;
                    OBJ.pos.vz = z + 0x100;
                    if (alt) {
                        tmp = (gPanelShapes2[code].x0 - gPanelShapes2[code].x1) >> 1;
                    } else {
                        tmp = (gPanelShapes[code].x0 - gPanelShapes[code].x1) >> 1;
                    }
                    OBJ.box.h = 0xBD3;
                    OBJ.box.y = OBJ.pos.vy;
                    if (alt) {
                        OBJ.box.x = x + gPanelBoxes2[code].dx;
                        OBJ.box.z = z + gPanelBoxes2[code].dz;
                        OBJ.box.w = gPanelBoxes2[code].w;
                        OBJ.box.d = gPanelBoxes2[code].d;
                        OBJ.box.rot.vy = gPanelBoxes2[code].yaw;
                    } else {
                        OBJ.box.x = x + gPanelBoxes[code].dx;
                        OBJ.box.z = z + gPanelBoxes[code].dz;
                        OBJ.box.w = gPanelBoxes[code].w;
                        OBJ.box.d = gPanelBoxes[code].d;
                        OBJ.box.rot.vy = gPanelBoxes[code].yaw;
                    }
                    OBJ.box.damage = 0;
                    quad->tex = gPanelTextures[(bits >> 4) & 3][shade] * 44;
                    quad->clut = 0x300;
                    quad->strength = bits >> 6;
                    if (alt) {
                        quad->corner[0].vx = quad->corner[3].vx = x + gPanelShapes2[code].x0;
                        quad->corner[0].vz = quad->corner[3].vz = z + gPanelShapes2[code].z0;
                        quad->corner[1].vx = quad->corner[2].vx = x + gPanelShapes2[code].x1;
                        quad->corner[1].vz = quad->corner[2].vz = z + gPanelShapes2[code].z1;
                    } else {
                        quad->corner[0].vx = quad->corner[3].vx = x + gPanelShapes[code].x0;
                        quad->corner[0].vz = quad->corner[3].vz = z + gPanelShapes[code].z0;
                        quad->corner[1].vx = quad->corner[2].vx = x + gPanelShapes[code].x1;
                        quad->corner[1].vz = quad->corner[2].vz = z + gPanelShapes[code].z1;
                    }
                    quad->corner[0].vy = quad->corner[1].vy = OBJ.pos.vy;
                    quad->corner[2].vy = quad->corner[3].vy = gPanelHeights[bits & 0xF] + gLevelFloorY[gLevel];
                    quad->v[0] = &quad->corner[0];
                    quad->v[1] = &quad->corner[1];
                    quad->v[2] = &quad->corner[2];
                    quad->v[3] = &quad->corner[3];
                    quad->paired = 0;
                    OBJ.box.damage = 0;
                    next = alt ? gPanelShapes2[code].next : gPanelShapes[code].next;
                    if (next) {
                        quad->paired = -1;
                        if (alt) {
                            gLevelObjects[gLevelObjectIndex + 1].type = code = gPanelShapes2[code].next | (OBJ.type & 0xF0FF);
                        } else {
                            gLevelObjects[gLevelObjectIndex + 1].type = code = gPanelShapes[code].next | (OBJ.type & 0xF0FF);
                        }
                        code = (s16)code >> 8;
                        done = 0;
                        alt = 0;
                        gLevelObjects[gLevelObjectIndex + 1].active = -1;
                        gLevelObjects[gLevelObjectIndex + 1].pos.vx = OBJ.pos.vx;
                        gLevelObjects[gLevelObjectIndex + 1].pos.vy = OBJ.pos.vy;
                        gLevelObjects[gLevelObjectIndex + 1].pos.vz = OBJ.pos.vz;
                        gLevelObjects[gLevelObjectIndex + 1].col = OBJ.col;
                        gLevelObjects[gLevelObjectIndex + 1].row = OBJ.row;
                        gLevelObjectIndex++;
                        gLevelObjectCount++;
                    } else {
                        done = 1;
                    }
                } while (!done);
            } else {
                gObjectInitFuncs[type - 0x30](&OBJ, type, variant);
                // FAKE: unused result; keeps variant live across the call above (s0)
                if (variant != bits) {
                    type = 0;
                }
            }
            // FAKE: unused result; keeps bits live across the handler call (s4)
            if (bits == 0) {
                type = 0;
            }
            left--;
        } while (left != 0 && ++gLevelObjectIndex < gLevelObjectCount);
    }
    vals->objects = script;
    vals->index = gLevelObjectIndex + 1;
    if (gLevelObjectIndex >= gLevelObjectCount) {
        gCurTask->func = loadLevelStepTask;
    }
}

void loadLevelStepTask(void) {
    LevelLoader *d = (LevelLoader *)gCurTask->vals;
    s16 i;

    switch (d->step) {
    case 0:
        startTextureLoad(gLoadPtr);
        break;
    case 1:
        gLevelSoundMem = loadSounds(0x28, getPackEntry(gLoadPtr, 4));
        break;
    case 2:
        if (SpuIsTransferCompleted(0) == 0) {
            return;
        }
        for (i = 0; i < 32; i++) {
            gFaceTypeCounts[i] = 0;
        }
        d->index = 0;
        d->models = getPackEntry(gLoadPtr, 3);
        gCurTask->func = loadModelsTask;
        break;
    case 3:
        startFileLoad(gLoadPtr, gLevel + 0x6E);
        gLoadDoneFunc = loadLevelStepTask;
        gCurTask->func = loadFileTask;
        break;
    case 4:
        loadHeights(gLoadPtr);
        break;
    case 5:
        loadGrid(gLoadPtr);
        break;
    case 6:
        loadPathNodes(gLoadPtr);
        break;
    case 7:
        gColliderGrid = getPackEntry(gLoadPtr, 6);
        gColliderLists = (s32)getPackEntry(gLoadPtr, 7);
        loadStaticColliders(gLoadPtr);
        break;
    case 8:
        loadSpawns(gLoadPtr);
        break;
    case 9:
        d->index = 0;
        d->objects = getPackEntry(gLoadPtr, 8);
        gLevelObjectCount = *d->objects;
        if (gLevelObjectCount != 0) {
            gLevelObjectIndex = 0;
            d->objects += 2;
            gCurTask->func = loadObjectsTask;
        }
        break;
    case 10:
        gCellNodes = getPackEntry(gLoadPtr, 5);
        gLoadPtr = getPackEntry(gLoadPtr, 8);
        *(s32 *)((struct Task *)gMainTask)->vals = 0;
        gLoadDone = -1;
        gLevelUsed = 0;
        gLoadState = 6;
        removeCurrentTask();
        break;
    }
    d->step++;
}

void loadCommonTextures(void) {
    s16 i;
    s16 x;
    s32 y;
    u8 *pix;

    pix = getPackEntry(gLoadPtr, 3);
    x = 0x280;
    i = 0;
    y = 0x100;
    for (; i < 3; i++) {
        LoadTPage(pix, 0, 0, x, y, 0x100, 0x100);
        pix += 0x8000;
        x -= 0x40;
    }
}

void loadTexturesTask(void) {
    LevelLoader *d = (LevelLoader *)gCurTask->vals;
    TexInfo *e;
    u8 u, v;
    s16 i, j, k;
    s16 idx;

    e = d->tex;
    v = 0;
    if (d->index >= 3) {
        LoadTPage(d->pixels, 0, 0, d->pageX, d->pageY, 0x100, 0x100);
        d->pixels += 0x8000;
    }
    u = 0;
    for (i = 0; i < 64; i++) {
        e->u5 = u;
        e->u4 = u;
        e->u0 = u;
        e->v5 = v;
        e->v4 = v;
        e->v0 = v;
        e->u1 = u + 0x1F;
        e->v1 = v;
        e->u2 = u;
        e->v2 = v + 0x1F;
        e->u3 = u + 0x1F;
        e->v3 = v + 0x1F;
        u += 0x20;
        if (u == 0) {
            v += 0x20;
        }
        idx = d->texClut[d->texIndex];
        d->clutX = (idx & 1) * 160 + 0x2C0;
        d->clutY = (idx >> 1) + 0x100;
        e->clut = GetClut(d->clutX, d->clutY);
        e->clut2 = GetClut(d->clutX + 16, d->clutY);
        e->tpage = GetTPage(0, 0, d->pageX, d->pageY);
        e->tpage2 = GetTPage(0, 2, d->pageX, d->pageY);
        e->tpage1 = GetTPage(0, 1, d->pageX, d->pageY);
        e->u4 = e->u5 = e->u1;
        e->v4 = e->v5 = e->v1;
        for (j = 0, k = 0x20; k < 0xA0; k += 0x10) {
            e->cluts[j++] = GetClut(d->clutX + k, d->clutY);
        }
        e++;
        d->texIndex++;
    }
    d->pageX -= 0x40;
    if (d->pageX < 0) {
        d->pageX = 0x3C0;
        d->pageY = 0;
    }
    d->tex = e;
    d->index++;
    if (d->index >= d->pages) {
        gCurTask->func = loadLevelStepTask;
    }
}

void startTextureLoad(void *file) {
    LevelLoader *data = (LevelLoader *)gCurTask->vals;
    s16 i;
    s16 j;

    data->palette = getPackEntry(file, 0);
    data->texClut = getPackEntry(file, 1);
    data->cluts = getPackEntrySize(file, 0) >> 5;
    data->pages = getPackEntrySize(file, 1) >> 7;
    data->pixels = getPackEntry(file, 2);
    data->pageX = 0x280;
    data->pageY = 0x100;
    data->clutX = 0x2C0;
    data->clutY = 0x100;
    data->index = 0;
    data->texIndex = 0;
    data->tex = gTexInfo;
    gCurTask->func = loadPalettesTask;
    j = data->texClut[5] << 4;
    for (i = 0; i < 16; i++) {
        if (data->palette[j++] == 0xFFFF) {
            gRadarClut[i] = 0x7000;
        } else {
            gRadarClut[i] = 0;
        }
    }
}

void loadPalettesTask(void) {
    LevelLoader *d = (LevelLoader *)gCurTask->vals;
    RECT rect;
    s16 levels[8] = {0xC00, 0x900, 0x600, 0, -0x200, -0x400, -0x600, -0x800};
    s16 n, i, j;

    DrawSync(0);
    rect.w = 16;
    rect.h = 1;
    rect.y = d->clutY;
    n = 0;
    do {
        tintPalette(d->palette, 0, 0x20, 0x20, 0x20, 0);
        rect.x = d->clutX;
        d->clutX += 16;
        LoadImage(&rect, (u32 *)gTempPalette);
        whitenPalette(d->palette);
        rect.x = d->clutX;
        d->clutX += 16;
        LoadImage(&rect, (u32 *)gTempPalette);
        j = 0;
        for (i = 0; i < 8; i++) {
            if (levels[j] < 0) {
                tintPalette(d->palette, -levels[j], 0xFF, 0xFF, 0xFF, 0);
            } else {
                tintPalette(d->palette, levels[j], 0x20, 0x20, 0x20, 0);
            }
            rect.x = d->clutX;
            d->clutX += 16;
            LoadImage(&rect, (u32 *)gTempPalette);
            j++;
        }
        if (d->clutX >= 0x400) {
            d->clutX = 0x2C0;
            rect.y = ++d->clutY;
        }
        d->palette += 16;
        if (++d->index == d->cluts) {
            break;
        }
    } while (++n < 20);
    if (d->index >= d->cluts) {
        d->index = 0;
        SetFarColor(0x60, 0x60, 0x60);
        gCurTask->func = loadTexturesTask;
    }
}

/* per level */
s16 gMaxLevelObjects[25] = {
    200, 100, 500, 100, 500, 200, 550, 500, 100, 600, 500, 300, 200, 100, 500, 500,
    400, 550, 100, 400, 500, 200, 100, 550, 200,
};

u16 gLevelFloorY[25] = {
    0, 512, 0, 1024, 1024, 1024, 0, 0, 1024, 0, 1024, 1024, 1024, 1024, 1024, 0,
    1024, 0, 1024, 0, 1024, 1024, 1024, 0, 0,
};

PanelBox gPanelBoxes[16] = {
    {256, 256, 64, 256, 0},
    {256, 128, 64, 128, 0},
    {256, 384, 64, 128, 0},
    {256, 256, 256, 64, 0},
    {128, 256, 128, 64, 0},
    {384, 256, 128, 64, 0},
    {256, 256, 362, 64, 3584},
    {128, 128, 181, 64, 3584},
    {384, 384, 181, 64, 3584},
    {256, 256, 362, 64, 512},
    {384, 128, 181, 64, 512},
    {128, 384, 181, 64, 512},
    {256, 256, 64, 256, 0},
    {256, 256, 64, 256, 0},
    {256, 256, 256, 64, 0},
    {384, 256, 384, 64, 0},
};

PanelBox gPanelBoxes2[16] = {
    {128, 384, 181, 64, 512},
    {512, 256, 512, 64, 0},
    {128, 256, 384, 64, 0},
    {0, 256, 512, 64, 0},
    {128, 384, 181, 64, 512},
    {384, 384, 181, 64, 3584},
    {384, 128, 181, 64, 512},
    {128, 128, 181, 64, 3584},
    {128, 384, 181, 64, 512},
    {384, 384, 181, 64, 3584},
    {384, 128, 181, 64, 512},
    {128, 128, 181, 64, 3584},
    {256, 128, 64, 384, 0},
    {256, 0, 64, 512, 0},
    {256, 384, 64, 384, 0},
    {256, 512, 64, 512, 0},
};
