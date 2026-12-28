#include "common.h"
#include "pad_masks.h"
#include "packed_prim.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "task.h"
#include "dh3/game_29F84.h"
#include "dh3/game_3B178.h"
#include "dh3/engine/exe_load.h"
#include "dh3/game_types.h"
#include "dh3/game.h"
#include "dh3/effect/particle.h"
#include "dh3/engine/cd_audio.h"
#include "dh3/engine/sound.h"
#include "dh3/engine/system.h"
#include "dh3/engine/volume.h"
#include "dh3/game_4C828.h"
#include "dh3/game_53BB8.h"
#include "dh3/game_6995C.h"
#include "dh3/game_6B424.h"
#include "dh3/game_6DE04.h"
#include "dh3/gfx/anim.h"
#include "dh3/gfx/draw.h"
#include "dh3/gfx/flat_poly.h"
#include "dh3/gfx/matrix.h"
#include "dh3/gfx/mesh.h"
#include "dh3/gfx/transform.h"
#include "dh3/level/level_end.h"
#include "dh3/level/level_setup.h"
#include "dh3/ui/menu.h"
#include "dh3/ui/results.h"
#include "dh3/ui/text.h"

void blankDisplay(s32);

INCLUDE_RODATA("asm/dh3/nonmatchings/dh3", D_80086BD4);

/* never read */
s32 gUnusedInit54E4 = 4;

extern s16 gFirstTurboPickup;
extern s16 gFrameIndex;
extern s16 gIntroFlyPast;
extern s16 gChaseState;
extern SpawnerDef *gSpawners;
extern s16 gJointsReady;
extern s16 gUnusedGameInit0;
extern s16 gSoundsLoaded;
extern s16 gDispOnDelay;
extern s16 gUnusedNewGame;
extern s16 gSoundBank;
extern s16 gLoadingScreen;
extern s32 gGameNumber;
extern s16 gCdAudioState;
extern s16 gDispOffsetY;
extern s16 gButtonMap;
void startBootLoadTask(void);

void initGameTask(void) {
    SVECTOR unused;

    gFirstTurboPickup = -1;
    SsUtReverbOff();
    gFrameIndex = 0;
    SetRCnt(0xF2000001, 0x2000, 0x2000);
    StartRCnt(0xF2000001);
    SetRCnt(0xF2000000, 0x2000, 0x2000);
    StartRCnt(0xF2000000);
    initVoices();
    resetHudScale();
    initGlowTables();
    SetFogFar(0x10400, 0xFF);
    gSaveData = (SaveData *)0x80011000;
    gOptions = (Options *)&gSaveData->maps[gSaveData->currentPlayer][0x2D0];
    copyToPlayerSave();
    func_80053AA8();
    gIntroFlyPast = 0;
    gChaseState = 0;
    gGameMode = 2;
    gSpawners = (SpawnerDef *)0x80013000;
    gJointsReady = 0;
    gUnusedGameInit0 = 0;
    gSoundsLoaded = 0;
    gDispOnDelay = 0;
    resetLevel();
    gLoadedLevel = gLevel;
    StartPAD();
    gMaxFrameStep = 3;
    gUnusedNewGame = -1;
    gSoundBank = randRange(6);
    gLoadingScreen = 0;
    gEndReason = 0;
    gButtonMap = gSaveData->maps[gSaveData->currentPlayer][0x19] + 3;
    gGameNumber = 3;
    gCdAudioState = 1;
    gDispOffsetY = 0;
    gCurTask->func = startBootLoadTask;
}

s32 func_8001E664(void) {
    return 0;
}

s32 func_8001E66C(void) {
    return 0xF0;
}

extern u8 *gWallLineGrid;

void markWallLineCell(s32 x, s32 y, s32 val, s16 dx, s16 dy, s16 cell) {
    s32 cx;
    s32 cy;
    s32 bx;
    s32 by;
    s32 c;
    s32 px;
    s32 py;
    u8 *p;

    cx = x / 0x1300;
    cy = y / 0x1300;
    bx = cx * 0x1300;
    by = cy * 0x1300;
    c = cx + cy * 10;
    if (c != cell) {
        return;
    }
    x += dx;
    y += dy;
    if (c != x / 0x1300 + y / 0x1300 * 10) {
        return;
    }
    x = x - bx - 0x100;
    y = y - by - 0x100;
    if (x < 0) {
        x = 0;
    }
    if (x > 0xFFF) {
        x = 0xFFF;
    }
    if (y < 0) {
        y = 0;
    }
    if (y > 0xFFF) {
        y = 0xFFF;
    }
    px = x >> 8;
    py = y >> 8;
    if (px > 15) {
        px = 15;
    }
    if (py > 15) {
        py = 15;
    }
    p = gWallLineGrid + c * 256 + (px + py * 16);
    if (*p == 0) {
        *p = val + 1;
    }
}

extern s32 *gWallLines;

void loadWallLinesTask(void) {
    gWallLines = gLoadPtr;
    gCopySrc = getPackEntry(gLevelPack, 2);
    gCopyPos = 0;
    gCopyDest = gLoadPtr;
    gCopySize = getPackEntrySize(gLevelPack, 2);
    gLoadPtr = (s32 *)((u8 *)gLoadPtr + gCopySize);
    gCurTask->saved = gCurTask->func;
    gCurTask->func = copyDataTask;
}

typedef struct {
    u16 x0;
    u16 y0;
    u16 x1;
    u16 y1;
    s32 len;
    s32 padC;
} WallLine;

extern s16 gWallLineCount;
s32 SquareRoot0(s32 a);

void initWallLines(void) {
    WallLine *e;
    s32 x0;
    s32 y0;
    s32 t;
    s32 by;
    s16 i;
    s16 k;
    s32 dx;
    s32 dy;
    s32 x;
    s32 y;
    s32 cx;
    s32 cy;
    s32 bx;
    s32 len;
    s32 v;
    s16 cell;

    if (gIsSubway == 0) {
        return;
    }
    gWallLineGrid = (u8 *)gLoadPtr;
    gLoadPtr = (s32 *)((u8 *)gLoadPtr + 0x4600);
    k = 0x45FF;
    do {
        gWallLineGrid[k] = 0;
    } while (k--);
    gWallLineCount = *(u16 *)gWallLines;
    gWallLines++;
    i = gWallLineCount;
    while (i--) {
        e = &((WallLine *)gWallLines)[i];
        x0 = e->x0;
        dx = e->x1 - x0;
        bx = x0 + dx / 2;
        cx = bx / 0x1300;
        y0 = e->y0;
        dy = e->y1 - y0;
        by = y0 + dy / 2;
        cy = by / 0x1300;
        bx = x0 / 0x1300;
        by = y0 / 0x1300;
        cell = cx + cy * 10;
        e->len = (dx * dx + dy * dy) >> 9;
        bx *= 0x1300;
        by *= 0x1300;
        len = SquareRoot0(dx * dx + dy * dy);
        if (len != 0) {
            for (t = 0; t <= len; t += 32) {
                x = x0 + dx * t / len;
                y = y0 + dy * t / len;
                markWallLineCell(x, y, i, 0, 0, cell);
                markWallLineCell(x, y, i, 0x100, 0, cell);
                markWallLineCell(x, y, i, -0x100, 0, cell);
                markWallLineCell(x, y, i, 0, 0x100, cell);
                markWallLineCell(x, y, i, 0, -0x100, cell);
            }
        }
        v = ((WallLine *)gWallLines)[i].x0 - bx - 0x100;
        if (v < 0) {
            ((WallLine *)gWallLines)[i].x0 = 0;
        } else {
            ((WallLine *)gWallLines)[i].x0 = v;
        }
        v = ((WallLine *)gWallLines)[i].x1 - bx - 0x100;
        if (v < 0) {
            ((WallLine *)gWallLines)[i].x1 = 0;
        } else {
            ((WallLine *)gWallLines)[i].x1 = v;
        }
        v = ((WallLine *)gWallLines)[i].y0 - by - 0x100;
        if (v < 0) {
            ((WallLine *)gWallLines)[i].y0 = 0;
        } else {
            ((WallLine *)gWallLines)[i].y0 = v;
        }
        v = ((WallLine *)gWallLines)[i].y1 - by - 0x100;
        if (v < 0) {
            ((WallLine *)gWallLines)[i].y1 = 0;
        } else {
            ((WallLine *)gWallLines)[i].y1 = v;
        }
        if (((WallLine *)gWallLines)[i].x0 > 0xFFF) {
            ((WallLine *)gWallLines)[i].x0 = 0xFFF;
        }
        if (((WallLine *)gWallLines)[i].x1 > 0xFFF) {
            ((WallLine *)gWallLines)[i].x1 = 0xFFF;
        }
        if (((WallLine *)gWallLines)[i].y0 > 0xFFF) {
            ((WallLine *)gWallLines)[i].y0 = 0xFFF;
        }
        if (((WallLine *)gWallLines)[i].y1 > 0xFFF) {
            ((WallLine *)gWallLines)[i].y1 = 0xFFF;
        }
        dx = ((WallLine *)gWallLines)[i].x1 - ((WallLine *)gWallLines)[i].x0;
        dy = ((WallLine *)gWallLines)[i].y1 - ((WallLine *)gWallLines)[i].y0;
        ((WallLine *)gWallLines)[i].len = (dx * dx + dy * dy) >> 12;
    }
}

typedef struct {
    u16 x0;
    u16 z0;
    u16 x1;
    u16 z1;
    s32 length;
    s32 unkC;
} WallEdge;

s16 collideWallLine(s16 id, Car *p, s16 i) {
    VECTOR a;
    VECTOR b;
    s32 x0 = ((WallEdge *)gWallLines)[id].x0;
    s32 z0 = ((WallEdge *)gWallLines)[id].z0;
    s32 x1 = ((WallEdge *)gWallLines)[id].x1;
    s32 z1 = ((WallEdge *)gWallLines)[id].z1;
    s32 fx = p->corners[i].vx & 0xFFF;
    s32 fz = p->corners[i].vz & 0xFFF;
    s32 dist;
    s32 length;
    s32 px;
    s32 pz;
    s16 diff;
    s16 turn;
    s32 step;

    a.vx = x0 + (p->corners[i].vx & ~0xFFF);
    a.vz = z0 + (p->corners[i].vz & ~0xFFF);
    a.vy = (s16)getGroundHeight(&a);
    b.vx = x1 + (p->corners[i].vx & ~0xFFF);
    b.vz = z1 + (p->corners[i].vz & ~0xFFF);
    b.vy = (s16)getGroundHeight(&b);
    if ((z0 - fz) * (x1 - x0) < (x0 - fx) * (z1 - z0)) {
        dist = ((z0 - fz) * (z0 - z1) - (x0 - fx) * (x1 - x0)) >> 12;
        length = ((WallEdge *)gWallLines)[id].length;
        if (dist <= length && dist >= 0) {
            px = x0 + dist * (x1 - x0) / length - fx;
            pz = z0 + dist * (z1 - z0) / length - fz;
            p->posFx.vx = ((px * 4100 >> 12) + p->pos.vx) << 5;
            p->posFx.vz = ((pz * 4100 >> 12) + p->pos.vz) << 5;
            gTempPos.vx = x0;
            gTempPos.vz = z0;
            gTempPos2.vx = x1;
            gTempPos2.vz = z1;
            dist = angleXZ(&gTempPos, &gTempPos2);
            diff = (s32)(((u16)p->rot.vy - dist) << 20) >> 20;
            if (i == 0 || i == 3) {
                turn = 0x80;
            } else {
                turn = -0x80;
            }
            if (absInt(diff) > 0x400) {
                step = turn + 0x800;
                p->rot.vy = stepAngleTowards(p->rot.vy, dist + step, 0x80);
            } else {
                p->rot.vy = stepAngleTowards(p->rot.vy, dist + turn, 0x80);
            }
            playCrashSound(&p->pos, p->state);
            return -1;
        }
    }
    return 0;
}

typedef struct {
    u8 cells[256];
} MapBlock;

extern s16 gIsSubway;
extern SVECTOR gTempPos;

void collideCarWallLines(Car *p) {
    CarStats *m = &gCarStats[p->type];
    s16 n;
    s16 hit;
    s16 i;
    VECTOR unused;
    u8 c;
    s32 x;
    s32 z;

    if (gIsSubway != 0) {
        n = 1;
        do {
            hit = 0;
            i = 4;
            p->pos.vx = p->posFx.vx >> 5;
            p->pos.vy = p->posFx.vy >> 5;
            p->pos.vz = p->posFx.vz >> 5;
            while (i-- != 0 && hit == 0) {
                gTempPos.vx = m->pts[i].vx;
                gTempPos.vy = m->pts[i].vy;
                gTempPos.vz = m->pts[i].vz;
                transformPoint32(&p->rot, &gTempPos, &p->pos, &p->corners[i]);
                x = (p->corners[i].vx & 0xFFF) >> 8;
                z = (p->corners[i].vz & 0xFFF) >> 8;
                c = ((MapBlock *)gWallLineGrid)[gMapBlocks[((p->corners[i].vx >> 12) & 0x3F) + ((p->corners[i].vz >> 6) & 0x1FC0)].id].cells[x + (z << 4)];
                if (c != 0) {
                    hit = collideWallLine(c - 1, p, i);
                }
            }
        } while (hit != 0 && n++ < 8);
    }
}

extern long SetRCnt(unsigned long spec, unsigned short target, long mode);
extern long StartRCnt(unsigned long spec);

extern long gVblankEvent;
extern s16 gVblankEventOpen;

void vblankHandler();

void openVblankEvent(void) {
    if (gVblankEventOpen == 0) {
        EnterCriticalSection();
        gVblankEvent = OpenEvent(0xF2000003, 2, 0x1000, vblankHandler);
        EnableEvent(gVblankEvent);
        SetRCnt(0xF2000003, 1, 0x1000);
        StartRCnt(0xF2000003);
        ExitCriticalSection();
        gFrameCount = 0;
        gPlayTime = 0;
        gFrameStep = 1;
        gVblankEventOpen = -1;
    }
}

void closeVblankEvent(void) {
    if (gVblankEventOpen != 0) {
        EnterCriticalSection();
        CloseEvent(gVblankEvent);
        ExitCriticalSection();
        gVblankEventOpen = 0;
    }
}

extern SVECTOR gMapViewPos;

extern MATRIX gBlockOrigins[];

void setBlockOrigins(void) {
    s32 i, j;

    for (i = 5; i != -1; i--) {
        for (j = 5; j != -1; j--) {
            gRelPos.vx = (j << 12) - gMapViewPos.vx;
            gRelPos.vy = -gMapViewPos.vy;
            gRelPos.vz = (i << 12) - gMapViewPos.vz;
            ApplyMatrix(&gViewMatrix, &gRelPos, (VECTOR *)gBlockOrigins[j + i * 6].t);
        }
    }
}

typedef struct {
    s16 ang;
    s16 dx;
    s16 dz;
} RingCell;

extern RingCell gViewCells[];
extern s16 gViewRowStart[][32];
extern u16 gViewRingAngles[];

void drawFarBlocks(void) {
    s32 cellX = gCameraPos.vx >> 12;
    s32 cellZ = gCameraPos.vz >> 12;
    s16 count = lerp12(0, 7, gOptions->detail);
    s16 i;
    s16 lo;
    s16 hi;
    s16 k;
    MapBlockInfo *cell;
    s32 x;
    s32 z;

    gTempVec2.vx = gCameraPos.vx & ~0xFFF;
    gTempVec2.vy = 0;
    gTempVec2.vz = gCameraPos.vz & ~0xFFF;
    for (i = 1; i < count; i++) {
        hi = (gCameraRotY & 0xFFF) + gViewRingAngles[i];
        lo = (gCameraRotY & 0xFFF) - gViewRingAngles[i];
        if (lo < 0) {
            lo += 0x1000;
            hi += 0x1000;
        }
        k = gViewRowStart[i][lo / 128];
        while (gViewCells[k].ang < lo) {
            k++;
        }
        for (; gViewCells[k].ang <= hi; k++) {
            if ((u32)((u8 *)gNextRawFT4 - gRawFT4Start) > 0x122EF) {
                return;
            }
            x = cellX + gViewCells[k].dx;
            z = cellZ + gViewCells[k].dz;
            gTempVec2.vx = (gCameraPos.vx & ~0xFFF) + (gViewCells[k].dx << 12);
            gTempVec2.vz = (gCameraPos.vz & ~0xFFF) + (gViewCells[k].dz << 12);
            gTempVec2.vy = 0;
            cell = &gMapBlocks[(x & 0x3F) + ((z & 0x7F) << 6)];
            drawFarBlock(cell->id, (s32)cell->block, &gTempVec2, i);
        }
    }
}

extern SVECTOR gCameraRot;
extern s16 gUnusedMapView;
extern s16 gMapPerspective;
extern s32 gFrameCount;
extern SVECTOR gZeroVec;
extern SVECTOR gMapViewPos;
void updateMapView(void) {
    s16 x, y, z;
    SVECTOR v = {0, 0, -6144};

    gCurTask->r = (gFrameCount & 3) * 0x40;
    gTempPos.vx = 0;
    gUnusedMapView = 0;
    gTempPos.vz = 0;
    gTempPos.vy = -gCameraRot.vy;
    transformPoint(&gTempPos, &v, &gZeroVec, &gTempPos2);
    x = ((gTempPos2.vx + 0x3000) & 0x7000) | (gCameraPos.vx & 0xFFF);
    y = gCameraPos.vy;
    z = ((gTempPos2.vz + 0x3000) & 0x7000) | (gCameraPos.vz & 0xFFF);
    gMapViewPos.vx = x;
    gMapViewPos.vy = y;
    gMapViewPos.vz = z;
    applyMapView();
    setBlockOrigins();
    SetGeomScreen(0x100);
    SetFogNear(0x7D00, 0x100);
    gMapPerspective = 1;
    SetRotMatrix(&gViewMatrix);
    SetTransMatrix(&gViewMatrix);
}

extern s16 gUnusedMapView;
extern SVECTOR gTempPos;
extern SVECTOR gCameraRot;
extern SVECTOR gZeroVec;
extern SVECTOR gTempPos2;
extern VECTOR gCameraPos;
extern SVECTOR gMapViewPos;
extern MATRIX gViewMatrix;
extern s16 gMapPerspective;
void applyMapView(void);
void setBlockOrigins(void);
extern void SetGeomScreen(s32 a);
extern void SetFogNear(s32 a, s32 h);
extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);

void updateMapViewTopDown(void) {
    SVECTOR v = {0, 0, -6144};
    s16 x;
    s16 y;
    s16 z;

    gUnusedMapView = 0;
    gTempPos.vx = 0;
    gTempPos.vz = 0;
    gTempPos.vy = -gCameraRot.vy;
    transformPoint(&gTempPos, &v, &gZeroVec, &gTempPos2);
    x = ((gTempPos2.vx + 0x3000) & 0x7000) | (gCameraPos.vx & 0xFFF);
    y = gCameraPos.vy;
    z = ((gTempPos2.vz + 0x3000) & 0x7000) | (gCameraPos.vz & 0xFFF);
    gMapViewPos.vx = x;
    gMapViewPos.vy = y;
    gMapViewPos.vz = z;
    applyMapView();
    setBlockOrigins();
    SetGeomScreen(0x100);
    SetFogNear(0x7D00, 0x100);
    SetRotMatrix(&gViewMatrix);
    SetTransMatrix(&gViewMatrix);
    gMapPerspective = 0;
}

typedef struct {
    MapFaceUv *faces;
    u8 hasSpawner;
    u8 backCount;
    u8 quadCount;
    u8 otherCount;
    s32 pad8;
} MapCellView;

typedef struct {
    MapCellView *cells;
    u8 pad4[2];
    u8 id;
    u8 used;
} MapBlockCells;

extern s16 gUnusedMapView;
extern MapFaceUv *(*gDrawFuncsFaded[])();
extern MapFaceUv *(*gDrawFuncs[])();
extern u16 gViewHalfAnglesNormal[];
extern u16 *gViewHalfAngles;
extern MapBlockCells *gCurMapBlock;
extern s16 gCurMapBlockId;
extern s16 gBlockCell;
MapFaceUv *drawFadedQuads(u8 n, MapFaceUv *f);
MapFaceUv *drawQuads(u8 n, MapFaceUv *f);
MapFaceUv *drawQuadsTwoSidedBack(u8 n, MapFaceUv *f);
void applyMapView(void);
void setBlockOrigins(void);
void runSpawners(s16 x, s16 z, void *arg);

// NON_MATCHING: registers only: ox/oz are spilled to the stack and cellX/cellZ kept in s7/s8, the original does the reverse
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh3/nonmatchings/dh3", drawMapTask);
#else

extern MapFaceUv *(*gNearDrawFuncsFaded[])();
extern MapFaceUv *(*gNearDrawFuncs[])();
extern s32 gMapSavedSp;
extern s16 gMapPerspective;
extern SVECTOR gMapViewOffset;
MapFaceUv *drawFadedQuadsTwoSided(u8 n, MapFaceUv *f);
void drawMapTopDown(void);
void drawFarBlocks(void);
s32 GetSp(void);
void SetSp();

void drawMapTask(void) {
    MapFaceUv *(**draw)();
    u16 cellX;
    u16 cellZ;
    MapFaceUv *(*drawAll)();
    s16 ox;
    s16 oz;
    u16 x;
    u16 z;
    s16 lo;
    s16 hi;
    s16 k;
    s16 ring;
    s16 a;
    s32 px;
    s32 pz;
    MapCellView *cell;
    MapFaceUv *f;
    MapFaceUv *(**near)();

    if ((u32)((u8 *)gNextRawFT4 - gRawFT4Start) > 0xFC7F) {
        return;
    }
    gMapSavedSp = GetSp();
    SetSp(0x1F800350);
    if (gMapPerspective == 0) {
        drawMapTopDown();
    } else {
        gCurTask->r = (gFrameCount & 3) * 0x40;
        gUnusedMapView = 0;
        gTempPos.vx = 0;
        gTempPos.vz = 0;
        gTempPos.vy = -gCameraRotY;
        transformPoint(&gTempPos, &gMapViewOffset, &gZeroVec, &gTempPos2);
        gMapViewPos.vx = ((gTempPos2.vx + 0x3000) & 0x7000) + (gCameraPos.vx & 0xFFF);
        gMapViewPos.vz = ((gTempPos2.vz + 0x3000) & 0x7000) + (gCameraPos.vz & 0xFFF);
        gMapViewPos.vy = gCameraPos.vy;
        ox = gMapViewPos.vx >> 9;
        oz = gMapViewPos.vz >> 9;
        applyMapView();
        setBlockOrigins();
        SetGeomScreen(0x100);
        SetFogNear(0x7D00, 0x100);
        if (gIsSubway != 0) {
            near = gNearDrawFuncsFaded;
            draw = gDrawFuncsFaded;
            drawAll = drawFadedQuads;
        } else {
            near = gNearDrawFuncs;
            draw = gDrawFuncs;
            drawAll = drawQuads;
        }
        gViewHalfAngles = gViewHalfAnglesNormal;
        SetRotMatrix(&gViewMatrix);
        SetTransMatrix(&gViewMatrix);
        cellX = gCameraPos.vx >> 9;
        cellZ = gCameraPos.vz >> 9;
        if (*(s16 *)gOptions != 8) {
            x = cellX;
            z = cellZ;
            SetTransMatrix(&gBlockOrigins[(ox >> 3) + (oz >> 3) * 6]);
            gCurMapBlock = &((MapBlockCells *)gMapBlocks)[((x >> 3) & 0x3F) + ((z & 0x3F8) << 3)];
            cell = &gCurMapBlock->cells[((z & 7) << 3) + (x & 7)];
            if (gCurMapBlock->used != 0) {
                if (cell->hasSpawner != 0) {
                    runSpawners(x, z, cell);
                }
                f = cell->faces;
                if (f != NULL) {
                    do {
                        near[f->clut & 0x3F](f);
                    } while (!((f++)->clut & 0x80));
                }
            }
        }
        if (*(s16 *)gOptions != 8) {
            a = gCameraRotY & 0xFFF;
            lo = a - 0x708;
            hi = a + 0x708;
            if (lo < 0) {
                lo += 0x1000;
                hi += 0x1000;
            }
            k = gViewRowStart[0][lo / 128];
            while (gViewCells[k].ang < lo) {
                k++;
            }
            while (gViewCells[k].ang <= hi) {
                x = cellX + gViewCells[k].dx;
                z = cellZ + gViewCells[k].dz;
                SetTransMatrix(&gBlockOrigins[((ox + gViewCells[k].dx) >> 3) + ((oz + gViewCells[k++].dz) >> 3) * 6]);
                gCurMapBlock = &((MapBlockCells *)gMapBlocks)[((x >> 3) & 0x3F) + ((z & 0x3F8) << 3)];
                cell = &gCurMapBlock->cells[((z & 7) << 3) + (x & 7)];
                if (gCurMapBlock->used != 0) {
                    if (cell->hasSpawner != 0) {
                        runSpawners(x, z, cell);
                    }
                    f = cell->faces;
                    if (f != NULL) {
                        do {
                            near[f->clut & 0x3F](f);
                        } while (!((f++)->clut & 0x80));
                    }
                }
            }
        }
        a = gCameraRotY & 0xFFF;
        lo = a - 0x37A;
        hi = a + 0x37A;
        if (lo < 0) {
            lo += 0x1000;
            hi += 0x1000;
        }
        k = gViewRowStart[1][lo / 128];
        while (gViewCells[k].ang < lo) {
            k++;
        }
        while (gViewCells[k].ang <= hi) {
            x = cellX + gViewCells[k].dx;
            z = cellZ + gViewCells[k].dz;
            SetTransMatrix(&gBlockOrigins[((ox + gViewCells[k].dx) >> 3) + ((oz + gViewCells[k++].dz) >> 3) * 6]);
            gCurMapBlock = &((MapBlockCells *)gMapBlocks)[((x >> 3) & 0x3F) + ((z & 0x3F8) << 3)];
            cell = &gCurMapBlock->cells[((z & 7) << 3) + (x & 7)];
            if (gCurMapBlock->used != 0) {
                if (cell->hasSpawner != 0) {
                    runSpawners(x, z, cell);
                }
                f = cell->faces;
                if (f != NULL) {
                    do {
                        near[f->clut & 0x3F](f);
                    } while (!((f++)->clut & 0x80));
                }
            }
        }
        if (gIsSubway == 0) {
            for (ring = 2; ring < 18; ring++) {
                a = gCameraRotY & 0xFFF;
                hi = a + gViewHalfAngles[ring];
                lo = a - gViewHalfAngles[ring];
                if (lo < 0) {
                    lo += 0x1000;
                    hi += 0x1000;
                }
                k = gViewRowStart[ring][lo / 128];
                while (gViewCells[k].ang < lo) {
                    k++;
                }
                while (gViewCells[k].ang <= hi) {
                    s16 dx;
                    s32 px;
                    s32 pz;

                    dx = gViewCells[k].dx;
                    x = cellX + dx;
                    z = cellZ + gViewCells[k].dz;
                    gCurMapBlock = &((MapBlockCells *)gMapBlocks)[((x >> 3) & 0x3F) + ((z & 0x3F8) << 3)];
                    cell = &gCurMapBlock->cells[((z & 7) << 3) | (x & 7)];
                    gCurMapBlockId = gCurMapBlock->id;
                    gBlockCell = ((z & 7) << 3) + (x & 7);
                    px = (ox + dx) >> 3;
                    pz = (oz + gViewCells[k++].dz) >> 3;
                    if (gCurMapBlock->used != 0) {
                        SetTransMatrix(&gBlockOrigins[px + pz * 6]);
                        if (cell->hasSpawner != 0) {
                            runSpawners(x, z, cell);
                        }
                        if ((u32)((u8 *)gNextRawFT4 - gRawFT4Start) > 0xFC7F) {
                            break;
                        }
                        f = cell->faces;
                        if (f != NULL) {
                            if (cell->backCount != 0) {
                                f = drawQuadsTwoSidedBack(cell->backCount, f);
                            }
                            if (cell->quadCount != 0) {
                                f = drawAll(cell->quadCount, f);
                            }
                            if (cell->otherCount != 0) {
                                do {
                                    draw[f->clut & 0x3F](f);
                                } while (!((f++)->clut & 0x80));
                            }
                        }
                    }
                }
            }
        } else {
            for (ring = 2; ring < 18; ring++) {
                if ((u32)((u8 *)gNextRawFT4 - gRawFT4Start) > 0xFC7F) {
                    break;
                }
                a = gCameraRotY & 0xFFF;
                hi = a + gViewHalfAngles[ring];
                lo = a - gViewHalfAngles[ring];
                if (lo < 0) {
                    lo += 0x1000;
                    hi += 0x1000;
                }
                k = gViewRowStart[ring][lo / 128];
                while (gViewCells[k].ang < lo) {
                    k++;
                }
                while (gViewCells[k].ang <= hi) {
                    s16 dx;
                    s32 px;
                    s32 pz;

                    dx = gViewCells[k].dx;
                    x = cellX + dx;
                    z = cellZ + gViewCells[k].dz;
                    gCurMapBlock = &((MapBlockCells *)gMapBlocks)[((x >> 3) & 0x3F) + ((z & 0x3F8) << 3)];
                    cell = &gCurMapBlock->cells[((z & 7) << 3) | (x & 7)];
                    gCurMapBlockId = gCurMapBlock->id;
                    gBlockCell = ((z & 7) << 3) + (x & 7);
                    px = (ox + dx) >> 3;
                    pz = (oz + gViewCells[k++].dz) >> 3;
                    if (gCurMapBlock->used != 0) {
                        SetTransMatrix(&gBlockOrigins[px + pz * 6]);
                        if (cell->hasSpawner != 0) {
                            runSpawners(x, z, cell);
                        }
                        if ((u32)((u8 *)gNextRawFT4 - gRawFT4Start) > 0xFC7F) {
                            break;
                        }
                        f = cell->faces;
                        if (f != NULL) {
                            if (cell->backCount != 0) {
                                f = drawFadedQuadsTwoSided(cell->backCount, f);
                            }
                            if (cell->quadCount != 0) {
                                f = drawFadedQuads(cell->quadCount, f);
                            }
                            if (cell->otherCount != 0) {
                                do {
                                    draw[f->clut & 0x3F](f);
                                } while (!((f++)->clut & 0x80));
                            }
                        }
                    }
                }
            }
        }
        if (gIsSubway == 0) {
            drawFarBlocks();
        }
    }
    SetSp(gMapSavedSp);
}
#endif

SVECTOR gMapViewOffset = {0, 0, -6144};

/* never read */
s32 gUnusedInit54F8 = 0;

SVECTOR gChaseCamOffset = { 0, 320, -800, 0 };

/* never read */
s32 gUnusedInit5504 = 0;

void drawMapTopDown(void) {
    SVECTOR v = {0, 0, -6144};
    u16 cellX;
    u16 cellZ;
    s16 ox;
    s16 oz;
    s32 baseX;
    s32 baseZ;
    s16 i;
    s16 j;
    u16 x;
    u16 z;
    s32 px;
    s32 pz;
    MapCellView *cell;
    MapFaceUv *f;
    MapFaceUv *(**draw)();
    MapFaceUv *(*drawAll)();

    gUnusedMapView = 0;
    gTempPos.vx = 0;
    gTempPos.vz = 0;
    gTempPos.vy = -gCameraRotY;
    transformPoint(&gTempPos, &v, &gZeroVec, &gTempPos2);
    gMapViewPos.vx = ((gTempPos2.vx + 0x3000) & 0x7000) + (gCameraPos.vx & 0xFFF);
    gMapViewPos.vz = ((gTempPos2.vz + 0x3000) & 0x7000) + (gCameraPos.vz & 0xFFF);
    gMapViewPos.vy = gCameraPos.vy;
    ox = gMapViewPos.vx >> 9;
    oz = gMapViewPos.vz >> 9;
    applyMapView();
    setBlockOrigins();
    SetGeomScreen(0x100);
    SetFogNear(0x7D00, 0x100);
    if (gIsSubway != 0) {
        draw = gDrawFuncsFaded;
        drawAll = drawFadedQuads;
    } else {
        draw = gDrawFuncs;
        drawAll = drawQuads;
    }
    gViewHalfAngles = gViewHalfAnglesNormal;
    SetRotMatrix(&gViewMatrix);
    SetTransMatrix(&gViewMatrix);
    cellX = gCameraPos.vx >> 9;
    cellZ = gCameraPos.vz >> 9;
    for (i = -9; i < 9; i++) {
        baseX = ox;
        baseZ = oz;
        x = cellX + i;
        for (j = -9; j < 9; j++) {
            z = cellZ + j;
            gCurMapBlock = &((MapBlockCells *)gMapBlocks)[((x >> 3) & 0x3F) + ((z & 0x3F8) << 3)];
            gCurMapBlockId = gCurMapBlock->id;
            px = (baseX + i) >> 3;
            pz = (baseZ + j) >> 3;
            cell = &gCurMapBlock->cells[((z & 7) << 3) | (x & 7)];
            gBlockCell = ((z & 7) << 3) + (x & 7);
            if (gCurMapBlock->used != 0) {
                SetTransMatrix(&gBlockOrigins[px + pz * 6]);
                if (cell->hasSpawner != 0) {
                    runSpawners(x, z, cell);
                }
                f = cell->faces;
                if (f != NULL) {
                    if (cell->backCount != 0) {
                        f = drawQuadsTwoSidedBack(cell->backCount, f);
                    }
                    if (cell->quadCount != 0) {
                        f = drawAll(cell->quadCount, f);
                    }
                    if (cell->otherCount != 0) {
                        do {
                            draw[f->clut & 0x1F](f);
                        } while (!((f++)->clut & 0x80));
                    }
                }
            }
        }
    }
}

s32 projectPoint(VECTOR *pos) {
    s32 dx = pos->vx - gCameraPos.vx;
    s32 dz;
    u8 unused[8];

    gRelPos.vx = dx;
    gRelPos.vy = pos->vy - gCameraPos.vy;
    gRelPos.vz = dz = pos->vz - gCameraPos.vz;
    if (ABS(dz) <= 0x4000 && ABS(dx) <= 0x4000) {
        PushMatrix();
        ApplyMatrix(&gViewMatrix, &gRelPos, &gTempVec);
        SetRotMatrix(&gViewMatrix);
        TransMatrix(&gViewMatrix, &gTempVec);
        SetTransMatrix(&gViewMatrix);
        gOtz = RotTransPers(&gZeroVec, (s32 *)gProjectedXy, &gGteP, &gGteFlag);
        gDrawOtz = gOtz;
        PopMatrix();
        if (!(gGteFlag & ~0x1FFF) && (u32)(gOtz - 8) <= 0x1768 && (u16)(gProjectedXy[0] + 0x80) <= 0x240 && (u16)(gProjectedXy[1] + 0x80) <= 0x200) {
            return -1;
        }
    }
    gOtz = 0;
    gDrawOtz = 0;
    return 0;
}

extern SVECTOR gModelCentre;
extern VECTOR gModelScale;
extern VECTOR gBigModelScale;
extern s16 gUprightAxesSet;

typedef struct WorldFace {
    u8 pad0[0x14];
    void (*fn)(struct WorldFace *);
    s32 unk18;
} WorldFace;

typedef struct {
    SVECTOR *verts;
    s16 nvert;
    s16 nface;
    WorldFace faces[1];
} WorldModel;

s16 drawModelAt(void *a, VECTOR *pos, s16 *rot) {
    u8 unused[8];
    SVECTOR r;
    SVECTOR r2;
    s32 dx;
    s32 dz;

    if (a == NULL) {
        missingModelTask();
        gDrawOtz = -1;
        return 0;
    }
    if ((u32)((u8 *)gNextPrim - gPrimStart) >= 0xD800 - (s16)(((WorldModel *)a)->nface + 20) * 40) {
        gDrawOtz = -1;
        return 0;
    }
    dx = pos->vx - gCameraPos.vx;
    dz = pos->vz - gCameraPos.vz;
    if (ABS(dx) > 0x4000 || ABS(dz) > 0x4000) {
        gDrawOtz = -1;
        return 0;
    }
    gRelPos.vx = dx;
    gRelPos.vy = pos->vy - gCameraPos.vy;
    gRelPos.vz = dz;
    PushMatrix();
    ApplyMatrix(&gViewMatrix, &gRelPos, &gTempVec);
    if (gOptions->secretLevel != 0) {
        r2.vx = rot[0];
        r2.vy = rot[1];
        r2.vz = rot[2];
        r2.vy += gFrameCount * 24;
        rotMatrixYZX(&r2, &gScreenModelMatrix);
        a = (void *)gCarModels[9];
    } else {
        rotMatrixYZX((SVECTOR *)rot, &gScreenModelMatrix);
        if (rot[2] != 0) {
            rotMatrixYZX((SVECTOR *)rot, &gModelMatrix);
        } else {
            r.vy = (-angleXZ32(&gCameraPos, pos) - gCameraRotY) & 0xFFF;
            if (r.vy > 0x800) {
                if (r.vy > 0x900) {
                    r.vy = 0x900;
                }
            } else if (r.vy < 0x700) {
                r.vy = 0x700;
            }
            r.vx = rot[0];
            r.vy = rot[1] + r.vy;
            r.vz = rot[2];
            rotMatrixYZX(&r, &gModelMatrix);
        }
    }
    MulMatrix0(&gViewMatrix, &gScreenModelMatrix, &gTempMatrix);
    MulMatrix2(&gViewMatrix, &gModelMatrix);
    gTempVec2.vx = pos->vx >> 4;
    gTempVec2.vz = pos->vz >> 4;
    TransMatrix(&gScreenModelMatrix, &gTempVec2);
    if (gOptions->bigSprites != 0) {
        ScaleMatrix(&gTempMatrix, &gBigModelScale);
    } else {
        ScaleMatrix(&gTempMatrix, &gModelScale);
    }
    SetRotMatrix(&gTempMatrix);
    TransMatrix(&gTempMatrix, &gTempVec);
    SetTransMatrix(&gTempMatrix);
    RotTrans(&gZeroVec, &gTempVec2, &gGteP);
    if (gTempVec2.vz < -0x1000 || gTempVec2.vz + 0x1000 > 0x8000) {
        PopMatrix();
        gDrawOtz = -1;
        return 0;
    }
    RotTransPers(&gModelCentre, (s32 *)gProjectedXy, &gGteP, &gGteFlag);
    gDrawOtz = gTempVec2.vz >> 2;
    if (gDrawOtz < 0) {
        gDrawOtz = 0;
    }
    a = ((WorldModel *)a)->faces;
    gUprightAxesSet = 0;
    while (((WorldFace *)a)->fn != NULL) {
        ((WorldFace *)a)->fn(a);
        a = (WorldFace *)a + 1;
    }
    PopMatrix();
    return gDrawOtz;
}

typedef struct {
    SVECTOR *verts;
    s16 nvert;
    s16 nface;
    ScreenFace faces[1];
} ScreenModel;

extern void (*gScreenDrawFuncs[])(ScreenFace *f);

void drawModelOnScreen(ScreenFace *f, s16 *screen, SVECTOR *rot, u16 scale, s16 flag) {
    VECTOR unused;
    VECTOR sc;
    s16 s = scale;

    if (f == NULL) {
        return;
    }
    if ((u32)((u8 *)gNextPrim - gPrimStart) >= 0xD800 - (s16)(((ScreenModel *)f)->nface + 20) * 40) {
        return;
    }
    SetGeomOffset(screen[0], screen[1]);
    gTempVec.vx = 0;
    gTempVec.vy = 0;
    if (flag) {
        gTempVec.vz = 0x800;
        s = s * 2;
    } else {
        gTempVec.vz = 0x400;
    }
    sc.vx = (s16)s;
    sc.vy = (s16)s;
    sc.vz = (s16)s;
    PushMatrix();
    setViewRotation(rot, &gScreenModelMatrix);
    ScaleMatrix(&gScreenModelMatrix, &sc);
    SetRotMatrix(&gScreenModelMatrix);
    f = ((ScreenModel *)f)->faces;
    TransMatrix(&gTempMatrix, &gTempVec);
    SetTransMatrix(&gTempMatrix);
    gTextOt = flag;
    for (; f->drawFunc != 0; f++) {
        if ((f->flags & 0x7F) == 0xC || (f->flags & 0x7F) == 0xD) {
            continue;
        }
        gScreenDrawFuncs[f->flags & 0x3F](f);
    }
    gTextOt = 0;
    applyGeomOffset();
    PopMatrix();
}

extern s32 **gFarBlocks;
extern void (*gFarDrawFuncs[])(void *);

typedef struct {
    SVECTOR *v[4];
    u16 unk10;
    u16 flags;
} FarFace;

void drawFarBlock(s16 idx, s32 draw, VECTOR *pos) {
    FarFace *f;

    if (draw) {
        gRelPos.vx = pos->vx - gCameraPos.vx;
        gRelPos.vy = pos->vy - gCameraPos.vy;
        gRelPos.vz = pos->vz - gCameraPos.vz;
        PushMatrix();
        ApplyMatrix(&gViewMatrix, &gRelPos, &gTempVec);
        SetRotMatrix(&gViewMatrix);
        TransMatrix(&gTempMatrix, &gTempVec);
        SetTransMatrix(&gTempMatrix);
        f = (FarFace *)gFarBlocks[idx];
        if (f != (FarFace *)-1) {
            do {
                gFarDrawFuncs[f->flags & 0x1F](f);
            } while (!((f++)->flags & 0x80));
        }
        PopMatrix();
    }
}

s32 drawFlatMesh(FlatPrim *p, VECTOR *pos, SVECTOR *ang) {
    s16 sxy[2];
    VECTOR scale = {5000, 5000, 5000};
    MATRIX m;
    SVECTOR rot;

    if (gOptions->secretLevel != 0) {
        return 0;
    }
    if ((u8 *)gNextPrim - gPrimStart > 0xD66FU) {
        return 0;
    }
    PushMatrix();
    gRelPos.vx = pos->vx - gCameraPos.vx;
    gRelPos.vy = pos->vy - gCameraPos.vy;
    gRelPos.vz = pos->vz - gCameraPos.vz;
    ApplyMatrix(&gViewMatrix, &gRelPos, &gTempVec);
    rot.vx = 0;
    rot.vz = 0;
    rot.vy = gFlipCount * 500;
    rotMatrixYZX(ang, &m);
    MulMatrix2(&gViewMatrix, &m);
    setViewRotation(&rot, &gTempMatrix);
    MulMatrix2(&m, &gTempMatrix);
    ScaleMatrix(&gTempMatrix, &scale);
    SetRotMatrix(&gTempMatrix);
    TransMatrix(&gTempMatrix, &gTempVec);
    SetTransMatrix(&gTempMatrix);
    gOtz = RotTransPers(&gZeroVec, (s32 *)sxy, &gGteP, &gGteFlag);
    if ((gGteFlag & ~0x1FFF) || gOtz < 0x20 || gOtz >= 0x1771 || sxy[0] < -0x50 || sxy[0] > 0x190 || sxy[1] < -0x50 || sxy[1] > 0x190) {
        PopMatrix();
        return -1;
    }
    p = (FlatPrim *)((u8 *)p + 8);
    while (p->drawFunc != 0) {
        drawShadowQuad(p, gOtz >> 3);
        p++;
    }
    PopMatrix();
    return 0;
}

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
    SVECTOR rot;
    VECTOR size;
} CarShadow;

extern u16 gShadowTex;
extern s16 gIsSubway;
extern s32 gSz0;
extern void ReadSZfifo4(s32 *sz0, s32 *sz1, s32 *sz2, s32 *sz3);

void drawCarShadow(void *p) {
    POLY_FT4 *prim = gNextPrim;
    POLY_FT4 *next = prim + 1;
    SVECTOR a;
    SVECTOR b;
    SVECTOR v[4];
    u16 *tex;
    s16 h;
    s16 c;
    s16 scale;
    s32 z;

    if (gOptions->secretLevel != 0 || gOptions->detail < 0x400 || gIsSubway != 0 || (u8 *)prim - gPrimStart > 0xD7FDU) {
        gShadowTex = 0x5578;
        return;
    }
    a.vx = ((CarShadow *)p)->size.vx >> 12;
    a.vz = ((CarShadow *)p)->size.vz >> 12;
    a.vy = 0;
    b.vx = ((CarShadow *)p)->size.vx >> 12;
    b.vz = ((CarShadow *)p)->size.vz >> 12;
    h = ((CarShadow *)p)->pos.vy - getGroundHeight(&((CarShadow *)p)->pos);
    if (h > 0x800) {
        gShadowTex = 0x5578;
        return;
    }
    c = lerp12(200, 0, h * 2);
    scale = lerp12(0x10CC, 0x400, h * 2);
    b.vx = b.vx * scale >> 12;
    b.vz = b.vz * scale >> 12;
    v[3].vx = v[2].vx = -b.vx;
    v[1].vx = v[0].vx = b.vx;
    v[0].vy = v[2].vy = 0;
    v[1].vy = v[3].vy = 0;
    v[0].vz = v[2].vz = -b.vz;
    v[1].vz = v[3].vz = b.vz;
    gRelPos.vx = ((CarShadow *)p)->pos.vx - gCameraPos.vx;
    gRelPos.vy = getGroundHeight(&((CarShadow *)p)->pos) - gCameraPos.vy;
    gRelPos.vz = ((CarShadow *)p)->pos.vz - gCameraPos.vz;
    gTempPos.vx = 0;
    gTempPos.vz = 0;
    gTempPos.vy = ((CarShadow *)p)->rot.vy;
    PushMatrix();
    rotMatrixYZX(&gTempPos, &gTempMatrix);
    ApplyMatrix(&gViewMatrix, &gRelPos, &gTempVec);
    MulMatrix2(&gViewMatrix, &gTempMatrix);
    SetRotMatrix(&gTempMatrix);
    TransMatrix(&gTempMatrix, &gTempVec);
    SetTransMatrix(&gTempMatrix);
    z = gOtz = RotTransPers4(&v[0], &v[1], &v[2], &v[3], (s32 *)&prim->x0, (s32 *)&prim->x1, (s32 *)&next->x0, (s32 *)&next->x1, &gGteP, &gGteFlag);
    if ((gGteFlag & ~0x1FFF) || z > 0x800) {
        PopMatrix();
        gShadowTex = 0x5578;
        return;
    }
    prim->x2 = next->x2 = (u32)(prim->x0 + next->x0) >> 1;
    prim->y2 = next->y2 = (u32)(prim->y0 + next->y0) >> 1;
    prim->x3 = next->x3 = (u32)(prim->x1 + next->x1) >> 1;
    prim->y3 = next->y3 = (u32)(prim->y1 + next->y1) >> 1;
    ReadSZfifo4(&gSz0, &gSz1, &gSz2, &gSz3);
    tex = (u16 *)((u8 *)gTexInfo + gShadowTex);
    *(u32 *)&prim->u0 = ((u32 *)tex)[0];
    *(u32 *)&prim->u1 = ((u32 *)tex)[3];
    *(u16 *)&prim->u2 = tex[4];
    *(u16 *)&prim->u3 = tex[5];
    *(u32 *)&next->u0 = ((u32 *)tex)[0];
    *(u32 *)&next->u1 = ((u32 *)tex)[3];
    *(u16 *)&next->u2 = tex[4];
    *(u16 *)&next->u3 = tex[5];
    SetPolyFT4(prim);
    SetPolyFT4(next);
    SetShadeTex(prim, 0);
    SetShadeTex(next, 0);
    prim->r0 = c;
    prim->g0 = c;
    prim->b0 = c;
    next->r0 = c;
    next->g0 = c;
    next->b0 = c;
    SetSemiTrans(prim, 1);
    SetSemiTrans(next, 1);
    AddPrim(gCurOt + 0x3FA, prim);
    AddPrim(gCurOt + 0x3FA, next++);
    gShadowTex = 0x5578;
    gNextPrim = next;
    PopMatrix();
}

void orbitCameraTask(void) {
    Car *src = (Car *)gTaskPtrs1[3]->vals;
    Camera *p = (Camera *)gCurTask->vals;
    VECTOR v;

    v.vx = src->pos.vx;
    v.vy = src->pos.vy;
    v.vz = src->pos.vz;
    transformPoint32(&p->rot1C, &p->v, &v, &gCameraPos);
    p->v.vz -= gFrameStep * 16;
    p->rot1C.vy += gFrameStep * 3;
    gCameraPos.vy = (s16)getGroundHeight(&gCameraPos) + p->camHeight;
    p->camHeight = stepTowards(p->camHeight, 0x200, gFrameStep * 10);
    lookAtAngles32(&v, &gCameraPos, &gCameraRot);
    updateViewMatrix();
    updateMapView();
}

void orbitCameraTask(void);

void startOrbitCamera(void) {
    Camera *p = (Camera *)gTaskPtrs1[0]->vals;

    gTaskPtrs1[0]->saved = gTaskPtrs1[0]->func;
    gTaskPtrs1[0]->func = orbitCameraTask;
    p->unk6A = 0x20;
    p->rot1C.vx = 0;
    p->rot1C.vz = 0;
    p->rot1C.vy = randRange(0x1000);
    p->unk70 = 0;
    p->camHeight = 0x3FF;
    p->v.vx = 0;
    p->v.vy = 0;
    p->v.vz = -0x400;
    p->unk6E = 0x3C;
    p->target = gCurTask;
}

void resetCamera(void) {
    gCameraPos.vx = 0;
    gCameraPos.vy = 0;
    gCameraPos.vz = 0;
    gMapViewPos.vx = 0;
    gMapViewPos.vy = 0;
    gMapViewPos.vz = 0;
    gCameraRot.vx = 0;
    gCameraRot.vy = 0;
    gCameraRot.vz = 0;
    updateViewMatrix();
}

void updateViewMatrix(void) {
    u8 unused[32];

    gRelPos.vx = -gCameraPos.vx;
    gRelPos.vy = -gCameraPos.vy;
    gRelPos.vz = -gCameraPos.vz;
    setViewRotation(&gCameraRot, &gViewMatrix);
    ApplyMatrix(&gViewMatrix, &gRelPos, &gTempVec);
    TransMatrix(&gViewMatrix, &gTempVec);
    SetRotMatrix(&gViewMatrix);
    SetTransMatrix(&gViewMatrix);
}

void applyMapView(void) {
    u8 unused[32];

    gRelPos.vx = -gMapViewPos.vx;
    gRelPos.vy = -gMapViewPos.vy;
    gRelPos.vz = -gMapViewPos.vz;
    setViewRotation(&gCameraRot, &gViewMatrix);
    ApplyMatrix(&gViewMatrix, &gRelPos, &gTempVec);
    TransMatrix(&gViewMatrix, &gTempVec);
    scaleViewMatrix(&gViewMatrix);
    SetRotMatrix(&gViewMatrix);
    SetTransMatrix(&gViewMatrix);
}

void crashCameraHoldTask(void) {
    VECTOR *pos = (VECTOR *)gTaskPtrs1[0]->vals;

    if ((gCurTask->args[0] += gFrameStep) >= 0x79) {
        gTaskPtrs1[0]->func = cameraInitTask;
    } else {
        lookAtAngles32(&gPlayerCar->pos, pos, &gCameraRot);
        gCameraPos.vx = pos->vx;
        gCameraPos.vy = pos->vy;
        gCameraPos.vz = pos->vz;
        updateViewMatrix();
        updateMapView();
        gPlayerCar->externalView = -1;
    }
    if (distanceXZ32(&gPlayerCar->pos, &gCameraPos) < 0x100) {
        gCurTask->args[0] = 200;
    }
}

void startCrashCameraHold(void) {
    u8 pad[16];
    SVECTOR unused = {0, 0, 800};

    gCurTask->func = crashCameraHoldTask;
}

extern s16 isLineClear(VECTOR *a, VECTOR *b);

void crashCameraTask(void) {
    Camera *v = (Camera *)gCurTask->vals;
    VECTOR unused;
    SVECTOR s;

    s.vz = 0x400;
    s.vx = 0;
    s.vy = 0;
    transformPoint32(&v->rot1C, &s, &gPlayerCar->pos, &gCameraPos);
    gCameraPos.vy += gCurTask->args[0] * 8;
    if (isLineClear(&gCameraPos, &gPlayerCar->pos) == 0) {
        crashCameraHoldTask();
        gCurTask->func = crashCameraHoldTask;
        return;
    }
    v->rot1C.vy += gFrameStep * 16;
    lookAtAngles32(&gPlayerCar->pos, &gCameraPos, &gCameraRot);
    gPlayerCar->externalView = -1;
    updateViewMatrix();
    updateMapView();
    if ((gCurTask->args[0] += gFrameStep) >= 0x47) {
        gCurTask->func = crashCameraHoldTask;
    }
}

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
} BombCamera;

void bombCameraTask(void) {
    SVECTOR rot;
    VECTOR v;
    BombCamera *p;

    if (gTaskPtrs1[23] != NULL) {
        p = (BombCamera *)gTaskPtrs1[23]->vals;
        gCameraPos.vy = p->pos.vy + 0x200;
        gCameraPos.vx = p->pos.vx + 0x100;
        gCameraPos.vz = p->pos.vz - 0x800;
        lookAtAngles32(&p->pos, &gCameraPos, &gCameraRot);
    }
    if (gTaskPtrs1[3] != NULL) {
        ((Car *)gTaskPtrs1[3]->vals)->externalView = -1;
    }
    updateViewMatrix();
    updateMapView();
}

typedef struct {
    u8 pad0[0x10];
    VECTOR rotorPos;
    SVECTOR rotorRot;
    s32 sizeX;
    s32 sizeY;
    s32 sizeZ;
    u8 pad34[0x34];
    VECTOR posFx;
    SVECTOR rot;
    SVECTOR moveRot;
    SVECTOR moveVel;
    SVECTOR vel;
    SVECTOR swayAngles;
    s16 slowing;
    s16 turnSpeed;
    s16 climbSpeed;
    s32 landY;
    s16 camHeight;
    s16 time;
    SVECTOR heading;
    s16 unkB8;
    s16 voice;
} IntroHeli;

void heliCameraTask(void) {
    VECTOR unused;
    SVECTOR v;
    Camera *p = (Camera *)gCurTask->vals;
    IntroHeli *t = (IntroHeli *)gTaskPtrs1[9]->vals;

    v.vz = 0x800;
    v.vx = 0;
    v.vy = 0x140;
    transformPoint32(&p->rot1C, &v, &t->rotorPos, &gCameraPos);
    p->rot1C.vy += gFrameStep * 16;
    lookAtAngles32(&t->rotorPos, &gCameraPos, &gCameraRot);
    gPlayerCar->externalView = -1;
    updateViewMatrix();
    updateMapView();
}

void startCrashCamera(void) {
    SVECTOR v = { 0, 0, 0x1000 };
    s32 n;
    VECTOR a;
    VECTOR b;
    Camera *p = (Camera *)gTaskPtrs1[0]->vals;

    p->rot1C.vy = (u16)gPlayerCar->rot.vy + 0x800;
    p->rot1C.vx = 0;
    p->rot1C.vz = 0;
    n = gPlayerCar->vel.vx + gPlayerCar->vel.vz;
    gTempPos.vx = 0;
    v.vz = (abs(n) >> 5) * 130;
    gTempPos.vy = *(s16 *)((u8 *)gPlayerCar + 0x1E2);
    gTempPos.vz = 0;
    transformPoint32(&gTempPos, &v, &gPlayerCar->pos, &a);
    v.vx = randRange(0x1000) - 0x800;
    transformPoint32(&gTempPos, &v, &gPlayerCar->pos, &b);
    a.vy = (s16)getGroundHeight(&a) + 0x80;
    b.vy = (s16)getGroundHeight(&b) + 0x80;
    if (isLineClear(&b, &gPlayerCar->pos) && abs(b.vy - gPlayerCar->pos.vy) < 0x200) {
        p->pos.vx = b.vx;
        p->pos.vy = b.vy;
        p->pos.vz = b.vz;
    } else if (isLineClear(&a, &gPlayerCar->pos) && abs(a.vy - gPlayerCar->pos.vy) < 0x200) {
        p->pos.vx = a.vx;
        p->pos.vy = a.vy;
        p->pos.vz = a.vz;
    } else {
        return;
    }
    gTaskPtrs1[0]->func = crashCameraTask;
    gTaskPtrs1[0]->args[0] = 0;
}

extern VECTOR gLastCameraPos;

void updateChaseCamera(Camera *v, Car *t) {
    s32 a;

    gChaseCamOffset.vz = -(gPlayerCar->size.vz >> 12) - 600;
    gChaseCamOffset.vy = (gPlayerCar->size.vy >> 12) + 100;
    v->aim.vy -= ((s16)((v->aim.vy - (u16)t->rot.vy) << 4) >> 4) / 8;
    transformPoint32(&v->aim, &gChaseCamOffset, &t->pos, &v->pos);
    t->pos.vy += 200;
    if (isLineClear(&v->pos, &t->pos)) {
        gLastCameraPos.vx = v->pos.vx;
        gLastCameraPos.vy = v->pos.vy;
        gLastCameraPos.vz = v->pos.vz;
    } else {
        v->pos.vx = gLastCameraPos.vx;
        v->pos.vy = gLastCameraPos.vy;
        v->pos.vz = gLastCameraPos.vz;
    }
    lookAtAngles32(&t->pos, &v->pos, &v->rot);
    t->pos.vy -= 200;
    a = angleXZ32(&t->pos, &v->pos) & 0xFFF;
    if (a != -1) {
        v->rot.vy = -a;
    }
}

extern VECTOR gTempVec2;

s16 isLineClear(VECTOR *a, VECTOR *b) {
    SVECTOR d;
    s16 n;

    d.vx = (b->vx - a->vx) >> 3;
    d.vy = (b->vy - a->vy) >> 3;
    d.vz = (b->vz - a->vz) >> 3;
    n = 9;
    gTempVec2.vx = a->vx - d.vx;
    gTempVec2.vy = a->vy - d.vy;
    gTempVec2.vz = a->vz - d.vz;
    while (n--) {
        if (gTempVec2.vy < (s16)getGroundHeight(&gTempVec2)) {
            return 0;
        }
        gTempVec2.vx += d.vx;
        gTempVec2.vy += d.vy;
        gTempVec2.vz += d.vz;
    }
    return -1;
}

extern VECTOR gTempVec2;
extern s16 gDrawView;
extern s16 gOrbitCamTime;
extern u16 gPlayerCameraYaw;
extern s16 gLoadedLevel;
extern s32 gCameraTargetTask;
void updateMapViewTopDown(void);
void updateMapView(void);
void scoreTask(void);

void updatePlayerCamera(void) {
    Car *t = (Car *)((struct Task *)gCameraTargetTask)->vals;
    Camera *v = (Camera *)gCurTask->vals;
    CarStats *row = &gCarStats[t->type];
    SVECTOR a = { 0, 0, -1400, 0 };
    SVECTOR b;
    SVECTOR c;
    SVECTOR d;
    s16 n;
    s16 ang;

    c.vx = 0;
    c.vy = 400;
    c.vz = 0x400;
    b.vx = 0;
    b.vy = 0x5F0;
    b.vz = 0x1010;
    if (gDrawView == 7) {
        t->externalView = -1;
        gCameraPos.vx = t->pos.vx;
        gCameraPos.vy = t->pos.vy + 2400;
        gCameraPos.vz = t->pos.vz;
        gCameraRot.vx = -0x400;
        gCameraRot.vz = 0;
        gCameraRot.vy = -(u16)gPlayerCar->rot.vy;
        updateViewMatrix();
        updateMapViewTopDown();
        return;
    }
    transformPoint32(&t->rot, &a, &t->pos, &gTempVec2);
    t->externalView = -1;
    if (gOptions->view == 6) {
        updateChaseCamera(v, t);
        gPlayerCameraYaw = v->rot.vy;
    } else if (gOptions->view == 7) {
        n = 7;
        do {
            gTempPos.vx = 0;
            gTempPos.vz = 0;
            gOrbitCamTime += gFrameStep;
            gTempPos.vy = gOrbitCamTime * 4;
            transformPoint32(&gTempPos, &c, &t->pos, &v->pos);
            if (isLineClear(&v->pos, &gPlayerCar->pos)) {
                break;
            }
            gOrbitCamTime = randRange(0x1000);
            if (n == 0) {
                gOptions->view = 5;
            }
        } while (n--);
        lookAtAngles32(&t->pos, &v->pos, &v->rot);
        if (*(volatile s32 *)&gPad2Mapped & gPadMasks.right) {
            c.vz += 0x10;
        }
        if (*(volatile s32 *)&gPad2Mapped & gPadMasks.left) {
            c.vz -= 0x10;
        }
        if (*(volatile s32 *)&gPad2Mapped & gPadMasks.up) {
            c.vy += 0x10;
        }
        if (*(volatile s32 *)&gPad2Mapped & gPadMasks.down) {
            c.vy -= 0x10;
        }
        gPlayerCameraYaw = v->rot.vy;
    } else if (gOptions->view == 8) {
        ang = v->orbitTarget - 0x800;
        ang -= (u16)gPlayerCar->rot.vy;
        ang = (s16)(ang << 4) >> 4;
        if (ABS(ang) > 0x200) {
            v->orbitTarget = (u16)gPlayerCar->rot.vy + 0x800;
        }
        if ((s16)((v->orbitYaw - v->orbitTarget) << 4) >> 4 > 0) {
            v->orbitTurn -= 2;
        } else {
            v->orbitTurn += 2;
        }
        if (v->orbitTurn > 0x20) {
            v->orbitTurn = 0x20;
        }
        if (v->orbitTurn < -0x20) {
            v->orbitTurn = -0x20;
        }
        v->orbitYaw += v->orbitTurn;
        v->orbitYaw = stepAngleTowards(v->orbitYaw, v->orbitTarget, 8);
        gTempPos.vx = 0;
        gTempPos.vy = v->orbitYaw;
        gTempPos.vz = 0;
        transformPoint32(&gTempPos, &b, &t->pos, &v->pos);
        lookAtAngles32(&t->pos, &v->pos, &v->rot);
        gPlayerCameraYaw = v->rot.vy;
    } else if (gOptions->view == 5) {
        t->externalView = 0;
        d.vx = 0;
        d.vz = (t->size.vz >> 12) - 300;
        if (gLoadedLevel == 12) {
            d.vy = 300;
        } else {
            d.vy = row->cameraHeight;
        }
        transformPoint32(&t->tilt, &d, &t->pos, &v->pos);
        v->rot.vz = -t->tilt.vz;
        v->rot.vx = -t->tilt.vx;
        gPlayerCameraYaw = v->rot.vy = -t->rot.vy;
    }
    gCameraPos.vx = v->pos.vx;
    gCameraPos.vy = v->pos.vy;
    gCameraPos.vz = v->pos.vz;
    gCameraRot.vx = v->rot.vx;
    gCameraRot.vy = v->rot.vy;
    gCameraRot.vz = v->rot.vz;
    updateViewMatrix();
    if (gDrawView != 5) {
        updateMapView();
        scoreTask();
    }
}

void nextView(void) {
    Options *p = gOptions;
    s16 max = 8;

    p->view++;
    if (p->extraView != 0) {
        max = 9;
    }
    if (p->view == max) {
        p->view = 5;
    }
}

extern s32 gCameraTargetTask;
extern char *gViewNames[];

void cameraTask(void) {
    Camera *p = (Camera *)gCurTask->vals;
    s16 y;

    if (gCameraTargetTask != 0) {
        if (p->labelTime != 0) {
            p->labelTime--;
            y = 0xE6;
            if (gSaveData->usRelease != 0) {
                y = 0xD0;
            }
            drawText(0xF0, y, getText(gViewNames[gOptions->view - 5]), 0x708, 0x320, gColorGreen, gColorGreen);
        }
        if (gPadMasks.triangle & ((volatile s32 *)gPadPressedMapped)[0]) {
            nextView();
            p->labelTime = 30;
            p->pos.vx += 5000;
        }
        p->unk66++;
        p->update();
    }
}

void updatePlayerCamera(void);
void cameraTask(void);

void cameraInitTask(void) {
    Camera *d = (Camera *)gCurTask->vals;

    d->aim.vx = 0;
    d->aim.vz = 0;
    d->aim.vy = 0;
    d->unk76 = 1;
    d->update = updatePlayerCamera;
    d->unk66 = 0;
    cameraTask();
    updateViewMatrix();
    gCurTask->func = cameraTask;
}

extern VECTOR gTempPos3;

void updateMapView(void);

void introCameraTask(void) {
    Car *t = (Car *)gTaskPtrs1[3]->vals;
    IntroHeli *p = (IntroHeli *)gTaskPtrs1[9]->vals;
    SVECTOR v = { 0, 0, 0x400 };
    s16 h;
    s32 len;

    p->time++;
    h = 0x200 - ((p->posFx.vy >> 8) - t->pos.vy);
    v.vx = 0;
    v.vy = 0;
    v.vz = 0x400;
    gTempPos.vz = 0;
    gTempPos.vx = 0;
    gTempPos.vy = h;
    transformPoint32(&gTempPos, &v, &t->pos, &gCameraPos);
    gCameraPos.vy += h * 4;
    gTempPos3.vx = p->posFx.vx >> 8;
    gTempPos3.vy = p->posFx.vy >> 8;
    gTempPos3.vz = p->posFx.vz >> 8;
    gTempVec2.vx = t->pos.vx - gTempPos3.vx;
    gTempVec2.vy = t->pos.vy - gTempPos3.vy;
    gTempVec2.vz = t->pos.vz - gTempPos3.vz;
    len = vecLength32(&gTempVec2);
    if (len == 0) {
        return;
    }
    gCameraPos.vx = gTempVec2.vx * -1000 / len + gTempPos3.vx;
    gCameraPos.vz = gTempVec2.vz * -1000 / len + gTempPos3.vz;
    gCameraPos.vy = gTempVec2.vy * -1000 / len + gTempPos3.vy;
    gCameraPos.vy = p->camHeight + t->pos.vy + 0x40;
    p->camHeight = stepTowards(p->camHeight, 0x100, 8);
    gTempVec2.vx = t->pos.vx;
    gTempVec2.vy = t->pos.vy;
    gTempVec2.vz = t->pos.vz;
    lookAtAngles32(&gTempVec2, &gCameraPos, &gCameraRot);
    updateViewMatrix();
    updateMapView();
    scoreTask();
}

extern s16 gIntroFlyPast;

s16 randRange(s32);
void introHeliTask(void);

void introHeliInitTask(void) {
    Car *t = (Car *)gTaskPtrs1[3]->vals;
    IntroHeli *p = (IntroHeli *)gCurTask->vals;
    SVECTOR v = { 200, 0, 0x3000 };

    gPlayerCar->cutscene = -1;
    p->unkB8 = 0x3000;
    p->heading.vy = gStartAngle;
    if (gIntroFlyPast != 0) {
        p->heading.vy = 0x800;
    }
    p->heading.vz = 0;
    p->heading.vx = 0;
    p->rot.vx = 0x100;
    p->rot.vz = 0;
    p->moveRot.vx = 0;
    p->moveRot.vz = 0;
    p->moveVel.vx = 0;
    p->moveVel.vy = 0;
    p->moveVel.vz = 0x7800;
    p->vel.vx = 0;
    p->vel.vy = 0;
    p->vel.vz = 0x7800;
    p->rot.vy = p->heading.vy + 0x800;
    p->moveRot.vy = p->heading.vy + 0x800;
    transformPoint(&p->moveRot, &p->vel, &gZeroVec, &p->vel);
    transformPoint32(&p->heading, &v, &t->pos, &gTempVec2);
    p->posFx.vx = gTempVec2.vx << 8;
    p->posFx.vz = gTempVec2.vz << 8;
    p->posFx.vy = (t->pos.vy + 0x8C8) << 8;
    if (gIntroFlyPast != 0) {
        p->posFx.vx -= 0x100000;
        p->posFx.vz = 0x2580000;
    }
    p->time = 0;
    p->camHeight = 0x400;
    gCameraPos.vy = t->pos.vy + 0x100;
    p->swayAngles.vx = randRange(0xFFF);
    p->swayAngles.vy = randRange(0xFFF);
    p->swayAngles.vz = randRange(0xFFF);
    p->slowing = 0;
    p->swayAngles.pad = 0;
    p->landY = ((s16)getGroundHeight(&t->pos) + 400) << 8;
    p->turnSpeed = 0;
    p->climbSpeed = 0;
    p->sizeX = 0x12C000;
    p->sizeZ = 0x2BC000;
    gSoundReq.pan = 0;
    gSoundReq.pitchExtra = 0;
    gSoundReq.volume = 0;
    gSoundReq.volumeParam = 0x3FFF;
    gSoundReq.pitch = 0x1000;
    gSoundReq.pitchParam = 0;
    gSoundReq.sound = 0x29;
    p->voice = playSound(&gSoundReq, idleVoice);
    gTaskPtrs1[9] = gCurTask;
    gCurTask->func = introHeliTask;
}

typedef struct {
    u8 pad0[0x90];
    VECTOR pos;
    u8 padA0[0x118];
    SVECTOR ang;
} WalkersStart;

extern s16 gSinTable[];
extern SVECTOR gZeroVec;
extern s32 gFlipCount;
extern s16 gAnyPressed;
extern s16 gModelLight1;
extern s16 gModelLight2;
extern s32 gHeliModel;
extern s32 gRotorModel;
void endWalkers(void);
void walkersInitTask(void);

void introHeliTask(void) {
    Car *t = (Car *)gTaskPtrs1[3]->vals;
    IntroHeli *p = (IntroHeli *)gCurTask->vals;
    SVECTOR a = { 0, 500, 0x154 };
    SVECTOR b = { 0, 0, 0x7800 };
    VECTOR out;
    VECTOR pos;
    SVECTOR v = { 0, 0, 0x200 };
    s16 hidden;
    s16 step;
    WalkersStart *q;

    gTempPos.vx = p->rot.vx + (gSinTable[p->swayAngles.vx] >> 6);
    gTempPos.vy = p->rot.vy + (gSinTable[p->swayAngles.vy] >> 6);
    gTempPos.vz = p->rot.vz + (gSinTable[p->swayAngles.vz] >> 6);
    pos.vx = (gSinTable[p->swayAngles.vy] + p->posFx.vx) >> 8;
    pos.vy = (gSinTable[p->swayAngles.vz] + p->posFx.vy) >> 8;
    pos.vz = (gSinTable[p->swayAngles.vx] + p->posFx.vz) >> 8;
    setVoicePos(&pos, gTempPos.vy, p->voice);
    if (!(gFlipCount & 0xF)) {
        gModelLight1 = 2;
    } else {
        gModelLight1 = 0;
    }
    gModelLight2 = 0;
    hidden = drawModelAt((void *)gHeliModel, &pos, (s16 *)&gTempPos) == 0;
    if (!hidden) {
        transformPointYZX32(&gTempPos, &a, &pos, &out);
        drawDotColumn(&out);
        drawFlatMesh((FlatPrim *)gRotorModel, &out, &gTempPos);
        p->rotorPos.vx = out.vx;
        p->rotorPos.vy = out.vy;
        p->rotorPos.vz = out.vz;
        p->rotorRot.vx = gTempPos.vx;
        p->rotorRot.vy = gTempPos.vy;
        p->rotorRot.vz = gTempPos.vz;
        gShadowTex = 0x6388;
        drawCarShadow(p);
    }
    if (gFrameStep == 0) {
        return;
    }
    p->swayAngles.vx = (p->swayAngles.vx + 30) & 0xFFF;
    p->swayAngles.vy = (p->swayAngles.vy + 36) & 0xFFF;
    p->swayAngles.vz = (p->swayAngles.vz + 50) & 0xFFF;
    transformPoint(&p->moveRot, &p->moveVel, &gZeroVec, &gTempPos);
    transformPoint(&p->heading, &v, &gZeroVec, &v);
    p->vel.vx = stepTowards(p->vel.vx, gTempPos.vx, absInt(v.vx));
    p->vel.vz = stepTowards(p->vel.vz, gTempPos.vz, absInt(v.vz));
    p->posFx.vy = stepTowards(p->posFx.vy, p->landY, 400);
    p->posFx.vx += p->vel.vx;
    p->posFx.vz += p->vel.vz;
    gTempVec2.vx = p->posFx.vx >> 8;
    gTempVec2.vy = p->posFx.vy >> 8;
    gTempVec2.vz = p->posFx.vz >> 8;
    if (distanceXZ32(&t->pos, &gTempVec2) < 2400 && gIntroFlyPast == 0) {
        p->slowing = -1;
    }
    if (p->posFx.vy == p->landY && p->swayAngles.pad == 0 && p->moveVel.vz == 0) {
        p->swayAngles.pad = 1;
        q = (WalkersStart *)createPlainTask(walkersInitTask, 0x1C0)->vals;
        q->pos.vx = p->posFx.vx >> 8;
        q->pos.vy = p->posFx.vy >> 8;
        q->pos.vz = p->posFx.vz >> 8;
        q->ang.vy = p->rot.vy;
        q->ang.vx = 0;
        q->ang.vz = 0;
        gTaskPtrs1[9] = NULL;
    }
    if (p->swayAngles.pad != 0) {
        if (p->swayAngles.pad++ > 20) {
            p->rot.vx = stepAngleTowards(p->rot.vx, 0x80, 12);
            p->climbSpeed = stepTowards(p->climbSpeed, 0x1000, 0x100);
            p->posFx.vy = stepTowards(p->posFx.vy, p->landY + 0x80000, p->climbSpeed);
            transformPoint(&p->rot, &b, &gZeroVec, &gTempPos);
            p->vel.vz = stepTowards(p->vel.vz, gTempPos.vz, 0x300);
            p->vel.vx = stepTowards(p->vel.vx, gTempPos.vx, 0x300);
            p->posFx.vx += p->vel.vx * 2;
            p->posFx.vz += p->vel.vz * 2;
            if (hidden && distanceXZ32(&pos, &gCameraPos) > 0x2000) {
                stopVoiceSafe(p->voice);
                removeCurrentTask();
                return;
            }
        }
    } else {
        gCameraPos.vx = p->posFx.vx >> 8;
        gCameraPos.vy = p->posFx.vy >> 8;
        gCameraPos.vz = p->posFx.vz >> 8;
        if (p->slowing != 0) {
            if (absInt((s16)(p->moveRot.vy - p->heading.vy) << 20 >> 20) > 0x80) {
                p->turnSpeed = stepTowards(p->turnSpeed, 0x20, 2);
            } else {
                p->turnSpeed = stepTowards(p->turnSpeed, 0, 2);
            }
            p->moveRot.vy = stepAngleTowards(p->moveRot.vy, p->heading.vy, p->turnSpeed);
            p->rot.vy = stepAngleTowards(p->rot.vy, p->heading.vy, p->turnSpeed);
            p->rot.vx = stepAngleTowards(p->rot.vx, 0, 1);
            p->posFx.vy = stepTowards(p->posFx.vy, p->landY, 0x80);
            p->moveVel.vz = stepTowards(p->moveVel.vz, 0, 0x100);
            p->moveVel.vx = stepTowards(p->moveVel.vx, 0, 0x100);
        } else {
            p->posFx.vy = stepTowards(p->posFx.vy, p->landY + 0x10000, 0x12C0);
        }
    }
    if (gAnyPressed != 0 && p->swayAngles.pad == 0) {
        stopVoiceSafe(p->voice);
        endWalkers();
        removeCurrentTask();
    }
}

void endWalkers(void) {
    gTaskPtrs1[0]->func = cameraInitTask;
    gTaskPtrs1[3]->func = carTask;
    gPlayerCar->cutscene = 0;
    if (gIsSubway == 0) {
        gBombIndex--;
        nextBomb();
    }
}

extern s16 gAnyPressed;

void endWalkers(void);

void walkersTask(void) {
    if (updateWalkers() != 0 || gAnyPressed != 0) {
        endWalkers();
        removeCurrentTask();
    }
}

void walkersTask(void);

void walkersInitTask(void) {
    WalkersCutscene *p = (WalkersCutscene *)gCurTask->vals;
    Car *q = (Car *)gTaskPtrs1[3]->vals;
    Camera *r = (Camera *)gTaskPtrs1[0]->vals;
    SVECTOR a = {200, 0, 0};
    SVECTOR b = {-200, 0, 0};
    s16 i;

    p->v80.vx = q->pos.vx;
    p->v80.vy = q->pos.vy;
    p->v80.vz = q->pos.vz;
    p->unk11C = 0;
    p->unkA4 = 100;
    p->unkA0 = 0;
    p->unkA2 = 0;
    p->unkB4 = 0;
    p->yaws[0].vz = 0;
    p->yaws[0].vx = 0;
    p->unkB4 = 0;
    p->progress = 0;
    p->unkAC = 100;
    p->unkA8 = 0;
    p->unkAA = 0;
    p->unkBC = 0;
    p->unk11A = 0;
    p->yaws[1].vz = 0;
    p->yaws[1].vx = 0;
    p->rot.vy = q->rot.vy;
    transformPoint32(&p->rot, &a, &p->v80, &p->vC0[0]);
    transformPoint32(&p->rot, &b, &p->v80, &p->vC0[1]);
    transformPoint32(&p->rot, &a, &p->v90, &p->v198[0]);
    transformPoint32(&p->rot, &b, &p->v90, &p->v198[1]);
    p->yaws[0].vy = angleXZ32(&p->v198[0], &p->vC0[0]);
    p->yaws[1].vy = angleXZ32(&p->v198[1], &p->vC0[1]);
    p->time = 0x78;
    i = 1;
    do {
        initAnim(p->anim[i]);
        setAnim(p->anim[i], 0, 0, 0x54, 4);
        setAnimLook(p->anim[i], i);
    } while (i--);
    gTaskPtrs1[0]->func = swapCameraTask;
    r->unk6A = 0x20;
    r->base.vx = gPlayerCar->pos.vx;
    r->base.vy = gPlayerCar->pos.vy;
    r->base.vz = gPlayerCar->pos.vz;
    r->rot1C.vx = 0;
    r->rot1C.vz = 0;
    r->rot1C.vy = angleXZ32(&p->v90, &p->v80);
    r->v.vx = 0;
    r->v.vy = 0;
    r->v.vz = -0x400;
    r->unk6E = 0x3C;
    r->unk70 = 5;
    r->camHeight = 0xC8;
    r->orbitYaw = 0;
    r->orbitTurn = 0;
    r->orbitTarget = 0;
    r->target = gCurTask;
    gCurTask->func = walkersTask;
}

/* never read */
s32 gUnusedInit5558 = 0;

/* never read */
s32 gUnusedInit555C = 0;

/* never read */
s32 gUnusedInit5560 = 0;

/* never read */
s32 gUnusedInit5564 = 0;

extern SVECTOR gSlopeAccel;
s16 getPressedButtons(void) {
    return *(volatile s32 *)gPadPressedMapped;
}

typedef struct {
    u8 data[0x28];
} RawBufPoly;

typedef struct {
    u32 unk0;
    RawBufPoly polys[2000];
    u8 pad[0x1020];
} RawBufs;

extern RawBufs gRawFT4Bufs[2];

void initRawFT4Bufs(void) {
    s16 i;
    s16 j;
    RawBufPoly *p;

    i = 1;
    do {
        j = 1999;
        do {
            p = &gRawFT4Bufs[i].polys[j];
            SetPolyFT4(p);
            SetShadeTex(p, 1);
        } while (j--);
    } while (i--);
}

typedef struct {
    s16 x, y, w, h;
    s16 ofs[2];
    s16 tx, ty, tw, th;
} BufferEnvs;

extern BufferEnvs gBufferEnvsUs[];
extern BufferEnvs gBufferEnvsEu[];

extern void SetDrawOffset();

void addDrawEnv(void) {
    DR_MODE *p = gNextPrim;

    if (gSaveData->usRelease != 0) {
        SetDrawArea(p, &gBufferEnvsUs[gDrawSteps[gDrawStep].dispBuffer]);
    } else {
        SetDrawArea(p, &gBufferEnvsEu[gDrawSteps[gDrawStep].dispBuffer]);
    }
    AddPrim(gCurOt, p);
    p++;
    if (gSaveData->usRelease != 0) {
        SetDrawOffset(p, &gBufferEnvsUs[gDrawSteps[gDrawStep].dispBuffer]);
    } else {
        SetDrawOffset(p, &gBufferEnvsEu[gDrawSteps[gDrawStep].dispBuffer]);
    }
    AddPrim(gCurOt, p++);
    gNextPrim = p;
}

void addDrawEnv(void);

void clearScreenTile(void) {
    TILE *t = gNextPrim;

    t->x0 = 0xDF;
    t->y0 = 4;
    t->w = 0x52;
    t->h = 0x66;
    t->r0 = 0x80;
    t->g0 = 0;
    t->b0 = 0;
    SetTile(t);
    AddPrim(gCurOt, t);
    t++;
    gNextPrim = t;
    addDrawEnv();
}

extern StageBackColor gStageBackColors[];
extern s16 gLoadingScreen;
extern s16 gVblanksSinceFlip;

void initDrawEnvs(void) {
    s16 i;
    RECT r[9] = {
        { 0, 0, 320, 240 }, { 320, 0, 320, 240 }, { 640, 0, 320, 240 },
        { 80, 16, 160, 40 }, { 400, 16, 160, 40 }, { 720, 16, 160, 40 },
        { 224, 5, 80, 100 }, { 544, 5, 80, 100 }, { 864, 5, 80, 100 },
    };

    if (gSaveData->usRelease != 0) {
        r[2].h = r[1].h = r[0].h = 240;
    } else {
        r[2].h = r[1].h = r[0].h = 256;
    }
    i = 8;
    do {
        gDrawEnvs[i].draw.dtd = 1;
        gDrawEnvs[i].draw.isbg = 1;
        if (gLoadingScreen != 0) {
            gDrawEnvs[i].draw.r0 = 0;
            gDrawEnvs[i].draw.g0 = 0;
            gDrawEnvs[i].draw.b0 = 0;
        } else {
            gDrawEnvs[i].draw.r0 = gStageBackColors[gStage].r;
            gDrawEnvs[i].draw.g0 = gStageBackColors[gStage].g;
            gDrawEnvs[i].draw.b0 = gStageBackColors[gStage].b;
        }
        gDrawEnvs[i].draw.tw.x = 0;
        gDrawEnvs[i].draw.tw.y = 0;
        gDrawEnvs[i].draw.tw.w = 255;
        gDrawEnvs[i].draw.tw.h = 255;
        gDrawEnvs[i].draw.clip.x = r[i].x;
        gDrawEnvs[i].draw.clip.y = r[i].y;
        gDrawEnvs[i].draw.clip.w = r[i].w;
        gDrawEnvs[i].draw.clip.h = r[i].h;
        gDrawEnvs[i].draw.ofs[0] = r[i].x;
        gDrawEnvs[i].draw.ofs[1] = r[i].y;
    } while (i--);
    gDrawStep = 1;
    gWantedDispBuffer = 0;
    gShownDispBuffer = 0;
    gVblanksSinceFlip = 0;
    gScreenShake = 0;
    gDrawSteps = gDrawStepsNormal;
}

INCLUDE_RODATA("asm/dh3/nonmatchings/dh3", D_80086C30);

typedef struct {
    s16 w;
    s16 h;
    u8 pad4[0x6C];
} DrawEnvSize;

extern DrawEnvSize gDrawEnvSizes[];

void setNextGeomOffset(void) {
    s16 i = gDrawStep + 1;
    s16 a;
    s16 b;

    if (gDrawSteps[i].dispBuffer == -1) {
        i = 0;
    }
    a = gDrawEnvSizes[gDrawSteps[i].drawEnv].w;
    gScreenCenterX = a >> 1;
    b = gDrawEnvSizes[gDrawSteps[i].drawEnv].h;
    gScreenCenterY = b >> 1;
    applyGeomOffset();
}

typedef struct {
    u32 ot[0x400];
    u32 ot2[7];
    u8 *prim;
    u8 data[0x13884];
} FrameBuf;

extern FrameBuf gFrameBuffers[2];

extern s16 gDebugView;
extern s16 gUnusedFrame3;
extern s16 gDebugTextY;
extern s16 gDebugTextY2;
extern s32 gPad2PressedMapped;
extern s16 gUnusedNewGame;
extern volatile s16 gVblanksSinceFlip;
extern s16 gChaseState;
extern s16 gIsSubway;
extern s16 gDebugAngle;
extern s16 gFrameIndex;
extern s32 gFlipCount;
extern s32 gLastFrameCount;
extern s32 gPrevFrameStep;
extern u32 *gCurOt2;
extern u8 *gRawFT4Start;
extern void *gNextPrim;
extern DrawStep gDrawStepsResults[];
void openLevelSelect(void);
void latchPadEvents(void);
void drawDemoText(void);

void flipFrame(void) {
    u8 unused[8];
    s16 next;
    s32 i;
    s16 max;
    DrawStep *t;

    gUnusedFrame3 = 32;
    gDebugTextY = 50;
    gDebugTextY2 = 50;
    if (gDebugView != 0 && (gPadMasks.start & *(volatile s32 *)&gPad2PressedMapped) && gScoreScreenOn == 0) {
        openLevelSelect();
    }
    DrawSync(0);
    ResetRCnt(0xF2000001);
    latchPadEvents();
    if (gGameMode == 5) {
        if (getPressedButtons() != 0) {
            gGameMode = 2;
            gUnusedNewGame = -1;
            gSaveData->attractMode = 0;
        }
        drawDemoText();
    }
    next = gDrawSteps[gDrawStep].dispBuffer;
    gDrawStep += 1;
    if (gDrawSteps[gDrawStep].dispBuffer == -1) {
        gDrawStep = 0;
    }
    if (next != gDrawSteps[gDrawStep].dispBuffer) {
        if (gVblankEventOpen != 0) {
            if (gVblanksSinceFlip == 0) {
                VSync(0);
            }
            gWantedDispBuffer = next;
            gVblanksSinceFlip = 0;
        } else {
            gWantedDispBuffer = next;
            vblankHandler();
        }
        if (gDrawStep == 0 && gChaseState != 3) {
            if (gScoreScreenOn == 2) {
                gDrawSteps = gDrawStepsResults;
            } else if (gIsSubway != 0 && gScoreScreenOn == 0) {
                t = gNextDrawSteps;
                gNextDrawSteps = gDrawStepsNormal;
                gDrawSteps = t;
                if (gTaskPtrs1[22] != NULL && ((s16 *)gTaskPtrs1[22]->vals)[0x22] != 0) {
                    gNextDrawSteps = gDrawStepsNormal;
                    gDrawSteps = gDrawStepsNormal;
                }
            } else {
                gDrawSteps = gDrawStepsNormal;
            }
        }
    }
    PutDrawEnv(&gDrawEnvs[gDrawSteps[gDrawStep].drawEnv].draw);
    i = gDrawStep + 1;
    if (gDrawSteps[i].dispBuffer == -1) {
        i = 0;
    }
    gDrawView = gDrawSteps[i].view;
    if (gDrawSteps[gDrawStep].callback != NULL) {
        gDrawSteps[gDrawStep].callback();
    }
    setNextGeomOffset();
    DrawOTag(gCurOt + 0x3FF);
    if (gPadMasks.l2 & *(volatile s32 *)&gPad2Mapped) {
        gDebugAngle += 0x80;
    }
    if (gPadMasks.r2 & *(volatile s32 *)&gPad2Mapped) {
        gDebugAngle -= 0x80;
        if (gDebugAngle <= 0) {
            gDebugAngle = 0x80;
        }
    }
    gFrameIndex = (gFrameIndex + 1) & 1;
    gFlipCount++;
    gCurOt = gFrameBuffers[gFrameIndex].ot;
    gCurOt2 = gFrameBuffers[gFrameIndex].ot2;
    gRawFT4Start = gNextRawFT4 = gFrameBuffers[gFrameIndex].data;
    gPrimStart = gNextPrim = gFrameBuffers[gFrameIndex].prim;
    ClearOTagR(gCurOt, 0x400);
    ClearOTagR(gCurOt2, 5);
    gPrevFrameStep = gFrameStep;
    gFrameStep = gFrameCount - gLastFrameCount;
    gLastFrameCount = gFrameCount;
    max = *(s16 *)&gMaxFrameStep;
    if (gFrameStep > max) {
        gFrameStep = max;
    }
    if (gFrameStep < 0) {
        gFrameStep = 1;
    }
    if (gTaskPtrs1[22] != NULL && ((s16 *)gTaskPtrs1[22]->vals)[0x21] == 0) {
        gFrameStep = 0;
    }
}

extern s16 gBlastFrames;
extern s16 gBlastRadius;
extern s16 gUnusedGame2;
extern s16 gAnyPressed;
extern s16 gTrafficLightA;
extern s16 gTrafficLightB;
extern s16 gUnusedGame0;
extern s16 gUnusedGame1;
extern s16 gSoundOff;
extern s16 gLoadingScreen;
extern u8 gProgressPercent;
void wipeInitTask(void);
void startLevel(void);

void gameTask(void) {
    RECT r = {0, 0, 1024, 0};

    if (gBlastFrames != 0 && --gBlastFrames == 0) {
        gBlastRadius = 0;
    }
    updateCdAudio();
    if (gGameMode == 9) {
        startQuit();
        return;
    }
    if ((!(gPadMasks.l1 & *(volatile s32 *)gPadMapped) && !(gPadMasks.r1 & *(volatile s32 *)gPadMapped) &&
         !(gPadMasks.down & *(volatile s32 *)gPadMapped)) ||
        (gPlayerCar->cutscene == 0 && gPlayerCar->externalView == 0)) {
        gUnusedGame2 = 0;
    }
    updatePedals();
    gAnyPressed = getPressedButtons();
    gTaskArgs[0] = 100;
    if (gFrameCount & 0x400) {
        gTrafficLightA = 0;
        gTrafficLightB = 1;
    } else {
        gTrafficLightA = 1;
        gTrafficLightB = 0;
    }
    gUnusedGame0 = 12;
    gUnusedGame1 = 0;
    flipFrame();
    if (gSoundOff == 0 && gDrawView != 7) {
        updateVoices();
    }
    SetGeomScreen(0x100);
    if (gGameMode == 2) {
        resetForMovie();
        startTitleMovie();
        gCurTask->func = titleTask;
    } else if (gGameMode == 4) {
        startLoseMovie();
        gCurTask->func = loseMovieTask;
    } else if (gGameMode == 11) {
        storeProgress();
        gProgressPercent = 100;
        copyFromPlayerSave();
        startWinMovie();
        gCurTask->func = winMovieTask;
    } else {
        if (gLevel != gLoadedLevel && gScoreScreenOn == 0 && createPlainTask(wipeInitTask, 0x58) != NULL) {
            gScoreScreenOn = 1;
        }
        if (gScoreScreenOn == 2) {
            gLoadingScreen = -1;
            gCurTask->func = startLevel;
        }
    }
}

extern u8 gSkyMidColor[];

void createLevelTasks(void) {
    gTaskPtrs1[22] = createPlainTask(pauseInitTask, 0x48);
    gTaskPtrs1[24] = createPlainTask(drawMapTask, 4);
    if (gLoadedLevel == 5) {
        gTaskPtrs1[12] = createPlainTask(chaseInitTask, 0x118);
        gSkyMidColor[0] = 0;
        gSkyMidColor[1] = 0;
        gSkyMidColor[2] = 0;
    } else {
        if (gStage < 9) {
            createPlainTask(sunTask, 4);
            if (gStage < 6) {
                createSkyFlyers();
            }
        }
        if (gLoadedLevel == 4 || gLoadedLevel == 10) {
            createPlainTask(motesInitTask, 0x10A);
        }
        gTaskPtrs1[1] = createPlainTask(skyInitTask, 0x228);
    }
    if (gOptions->dice != 0 || gLoadedLevel == 12) {
        gTaskArgs[0] = 0x20;
        gTaskArgs[1] = 4;
        gTaskArgs[2] = 5;
        createPlainTask(hangingDiceInitTask, 0x20);
        gTaskArgs[0] = -0x20;
        gTaskArgs[1] = 6;
        gTaskArgs[2] = 6;
        createPlainTask(hangingDiceInitTask, 0x20);
    }
    if (gLoadedLevel != 5) {
        gTaskPtrs1[8] = createPlainTask(bombTimerInitTask, 0x100);
        runTask(gTaskPtrs1[8]);
        gTaskPtrs1[5] = createPlainTask(radarInitTask, 0xA4);
    } else {
        gTaskPtrs1[8] = createPlainTask(func_80050274, 0x100);
        runTask(gTaskPtrs1[8]);
    }
    gTaskPtrs1[11] = createPlainTask(trafficSpawnInitTask, 0x124);
    runTask(gTaskPtrs1[11]);
    gTaskArgs[0] = 0;
    gTaskPtrs1[3] = gTaskPtrs1[13] = gTaskPtrs1[14] = createPlainTask(initPlayerCar, 0x218);
    gTaskArgs[0] = 0;
    gTaskPtrs1[0] = gTaskPtrs1[15] = gTaskPtrs1[16] = createPlainTask(cameraInitTask, 0x98);
    ((Car *)gTaskPtrs1[3]->vals)->path = 0x38;
    runTask(gTaskPtrs1[3]);
    if (gOptions->clouds != 0) {
        createPlainTask(cloudsTask, 0);
    }
    placePlayer();
}

void flipFrame(void);
void gameTask(void);

void resultsFrameTask(void) {
    updateCdAudio();
    DrawSync(0);
    VSync(0);
    flipFrame();
    gFrameStep = 1;
    updateVoices();
    if (gGameMode == 9) {
        startQuit();
        return;
    }
    if (gLoadState == 6 && gScoreScreenOn == 0) {
        gLoadingTaskDone = 0;
        DrawSync(0);
        VSync(0);
        openVblankEvent();
        gLoadingScreen = 0;
        startLevel();
        createPlainTask(fadeInInitTask, 0x58);
        if (gGameMode == 2) {
            resetForMovie();
            startTitleMovie();
            gCurTask->func = titleTask;
        } else {
            initLevel(gLevel);
            openVblankEvent();
            gCurTask->func = gameTask;
        }
    }
}

void quitTask(void);

void startQuit(void) {
    gCurTask->args[0] = 0;
    if (gMoviePlaying == 0) {
        muteSound();
        gLogoState = 1;
        gScoreScreenOn = 0;
        gGameMode = 2;
        blankDisplay(2);
        DrawSync(0);
        closeVblankEvent();
        StopPAD();
        removeTasksByFlags(1);
        createFrameTask();
    }
    gCurTask->func = quitTask;
}

extern char gTextLoading[];

extern void stopMovie(void);
extern void StopPAD(void);
extern char *getText(char *);
extern s16 drawText(s32 x, s32 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);

void quitTask(void) {
    RECT r = {640, 0, 320, 256};

    tickDispDelay();
    setScreenWidth(0x140);
    if (++gCurTask->args[0] >= 5) {
        if (gMoviePlaying != 0) {
            stopMovie();
        }
        closeVblankEvent();
        DrawSync(0);
        VSync(0);
        ResetGraph(3);
        PadStop();
        StopPAD();
        stopCdAudio();
        SpuQuit();
        flushICache();
        if (gEndReason == 4) {
            startNextExe(5);
        } else {
            startNextExe(1);
        }
    } else {
        drawText(160, 120, getText(gTextLoading), 0x800, 0x400, gColorWhite, gColorBlue);
    }
}

void waitLogoTask(void) {
    RECT rect = {0, 0, 640, 256};
    s16 i;

    if (gLogoState == 2) {
        gGameMode = 2;
        resetCdDrive();
        CdControlB(8, 0, 0);
        i = 0x13;
        do {
            VSync(0);
        } while (i--);
        flushICache();
        setCdVolumeFull();
        startTitleMovie();
        gCurTask->func = titleTask;
    }
}

SVECTOR gGroundPush = {0, 0, 16384};

SVECTOR gSlopeAccel = {0, 0, 0, 0};
void waitLogoTask(void);

void waitBootLoadTask(void) {
    if (gLoadState == 6) {
        gLogoState = 1;
        gCurTask->func = waitLogoTask;
    }
}

extern s16 gLoadProgressShown;

void removeTasksByFlags(s16 mask);
void blankDisplay(s32 mask);
void startLevel(void);

void loadingScreenTask(void) {
    DrawSync(0);
    VSync(0);
    flipFrame();
    tickDispDelay();
    updateVoices();
    drawText(160, 120, getText(gTextLoading), 0x800, 0x400, gColorWhite, gColorRed);
    drawNumber(160, 160, 100 - gLoadProgressShown / 10, 0x800, 0x400, gColorWhite, gColorRed);
    gLoadProgressShown = stepTowards(gLoadProgressShown, 1000, 2);
    if (gLoadProgressShown < gLoadProgress * 10) {
        gLoadProgressShown = stepTowards(gLoadProgressShown, gLoadProgress * 10, 20);
    }
    if (gLoadState == 6 && gLoadProgressShown == 1000) {
        removeTasksByFlags(20);
        gLoadingTaskDone = 0;
        DrawSync(0);
        blankDisplay(10);
        gDrawStep = 0;
        setScreenWidth(320);
        gProjDist = 0x100;
        gLoadingScreen = 0;
        startLevel();
        initLevel(gLevel);
        gDrawSteps = gDrawStepsNormal;
        runTask(createPlainTask(fadeInInitTask, 0x58));
        openVblankEvent();
        blankDisplay(10);
        gCurTask->func = gameTask;
    }
}

void initPrimBuffers(void);
void loadingScreenTask(void);

void startLoadingTask(void) {
    gLoadState = 7;
    gLoadProgressShown = 0;
    gLoadProgress = 0;
    gLoadingScreen = -1;
    gLoadedLevel = gLevel;
    initPrimBuffers();
    createPlainTask(loadLevelTask, 0x10);
    gCurTask->func = loadingScreenTask;
}

void waitBootLoadTask(void);

void startBootLoadTask(void) {
    createPlainTask(loadLevelTask, 0x10);
    gCurTask->func = waitBootLoadTask;
}

extern s16 gFogB;
extern s16 gFogG;
extern s16 gFogR;
extern s16 gVblankPaused;
extern s16 gUnusedPrimInit1;
extern s16 gUnusedPrimInit2;
extern s16 gUnusedPrimInit3;
extern s32 gLastFrameCount;
extern s16 gUnusedPrimInit4;
extern s32 gPad2PressedMapped;
extern s16 gTexAnimOffsets[];
extern u32 *gCurOt2;

void initDrawEnvs(void);

void initPrimBuffers(void) {
    s16 i;

    if ((gIsSubway = gStageInfo[gStage].isSubway) != 0) {
        gFogB = 0;
        gFogG = 0;
        gFogR = 0;
    } else {
        gFogR = 60;
        gFogG = 60;
        gFogB = 90;
    }
    DrawSync(0);
    closeVblankEvent();
    ResetGraph(3);
    removeTasksByFlags(1);
    gVblankPaused = 0;
    gChaseState = 0;
    gUnusedPrimInit1 = 0x4000;
    gUnusedPrimInit2 = 0;
    buildDepthClutTable();
    initRawFT4Bufs();
    gBlastRadius = 0;
    gVblankPaused = 0;
    gUnusedPrimInit3 = 0;
    gFrameCount = 1;
    gLastFrameCount = 1;
    gFrameStep = 1;
    gUnusedPrimInit4 = 0;
    *(volatile s32 *)gPadPressedMapped = 0;
    gPad2PressedMapped = 0;
    i = 7;
    do {
        gTexAnimOffsets[i] = 0;
    } while (i--);
    gFrameIndex = 0;
    gFrameBuffers[0].prim = gPrimBuf0;
    gFrameBuffers[1].prim = gPrimBuf1;
    initDrawEnvs();
    gCurOt = gFrameBuffers[(gFrameIndex + 1) & 1].ot;
    gCurOt2 = gFrameBuffers[(gFrameIndex + 1) & 1].ot2;
    ClearOTagR(gCurOt, 0x400);
    ClearOTagR(gCurOt2, 5);
    gCurOt = gFrameBuffers[gFrameIndex].ot;
    gCurOt2 = gFrameBuffers[gFrameIndex].ot2;
    ClearOTagR(gCurOt, 0x400);
    ClearOTagR(gCurOt2, 5);
    gNextRawFT4 = (PackedFT4 *)gFrameBuffers[gFrameIndex].data;
    gScreenCenterX = gScreenWidth >> 1;
    gScreenCenterY = gScreenHeight >> 1;
    gNextPrim = gFrameBuffers[gFrameIndex].prim;
    applyGeomOffset();
    SetGeomScreen(0x100);
    gFrameStep = 1;
    gTaskPtrs[0] = gCurTask;
}

void resultsInitTask(void);
void resultsFrameTask(void);

void startLevel(void) {
    initPrimBuffers();
    if (gLevel != gLoadedLevel) {
        gLoadedLevel = gLevel;
        gLoadState = 7;
        createPlainTask(loadLevelTask, 0x10)->flags = 0;
        createPlainTask(resultsInitTask, 1000);
        gCurTask->func = resultsFrameTask;
    } else if (gScoreScreenOn == 2) {
        createPlainTask(resultsInitTask, 1000);
        gCurTask->func = resultsFrameTask;
    } else {
        gCurTask->func = gameTask;
    }
}

extern s16 gCdPollTimer;
extern s16 gUnusedVblank;
extern s16 gBlink2;
extern s16 gBlink3;
extern s16 gTexAnimFrame;
extern s16 gBlink5;
extern s16 gPulseShade;
extern s16 gBlinkDown;
extern s16 gPulseLevels[];
extern s32 GetRCnt(s32 spec);
void readPads(void);

void vblankHandler(void) {
    s32 v;

    gCdPollTimer--;
    if (gShownDispBuffer != gWantedDispBuffer) {
        gShownDispBuffer = gWantedDispBuffer;
        gVblanksSinceFlip++;
    }
    if (gSaveData->usRelease != 0) {
        v = gSinTable[(gFrameCount << 10) & 0xFFF] * gScreenShake >> 24;
        gBufferEnvsUs[gShownDispBuffer].ofs[0] = v + 4;
        v = gSinTable[(gFrameCount * 1324) & 0xFFF] * gScreenShake >> 25;
        gBufferEnvsUs[gShownDispBuffer].ofs[1] = v + 8;
        PutDispEnv(&gBufferEnvsUs[gShownDispBuffer]);
    } else {
        v = gSinTable[(gFrameCount << 10) & 0xFFF] * gScreenShake >> 24;
        gBufferEnvsEu[gShownDispBuffer].ofs[0] = v + 4;
        v = gSinTable[(gFrameCount * 1324) & 0xFFF] * gScreenShake >> 25;
        gBufferEnvsEu[gShownDispBuffer].ofs[1] = v + 18;
        PutDispEnv(&gBufferEnvsEu[gShownDispBuffer]);
    }
    gPlayTime++;
    if (*(u16 *)&gVblankPaused == 0) {
        gScreenShake = stepTowards(gScreenShake, 0, 0x200);
        gFrameCount++;
    }
    gUnusedVblank = 0;
    gBlink2 = (gFrameCount >> 2) & 1;
    gTexAnimFrame = (gFrameCount >> 3) & 3;
    gBlink3 = (gFrameCount >> 2) % 3;
    gBlink5 = (gFrameCount >> 2) % 5;
    gPulseShade = gPulseLevels[(gFrameCount >> 2) % 6] * 40;
    gRandSeed += GetRCnt(0xF2000000);
    gTexAnimOffsets[gRandSeed & 7] ^= 0x28;
    gBlinkDown = 0x1F - ((gFrameCount >> 1) & 0x1F);
    readPads();
    tickDispDelay();
}

extern s16 gDispOnDelay;

void tickDispDelay(void) {
    if (gDispOnDelay != 0 && --gDispOnDelay <= 0) {
        SetDispMask(1);
    }
}

void blankDisplay(s32 mask) {
    VSync(0);
    SetDispMask(0);
    gDispOnDelay = mask;
}

s32 min32(s32 a, s32 b) {
    if (a < b) {
        return a;
    }
    return b;
}

s32 max32(s32 a, s32 b) {
    if (b < a) {
        return a;
    }
    return b;
}

s32 angleDiff(s32 a, s32 b) {
    return (a - b) << 20 >> 20;
}

extern s16 gWallBounce;

s32 hitWallLowZ(Car *p, s16 i) {
    s16 v = ((u8)p->corners[i].vz + 0x10) << 6;
    s32 d;
    s16 s;

    if (v < 0x2000) {
        p->corners[i].vz = p->prevCorners[i].vz;
        p->posFx.vz = p->prevPosFx.vz - v;
        p->corners[i].vz -= v;
    }
    if (p == (Car *)gPlayerCar) {
        gPlayerCrashed = -1;
        gDiceKicks = 2;
        startSkidSound();
    }
    playCrashSound(&p->pos, p->state);
    d = angleDiff(p->rot.vy, 0);
    if (i == 1 || i == 2) {
        p->vel.vz = 0;
        p->speed = 0;
        return;
    }
    s = (s16)d < 0 ? -1 : 1;
    if (p->wallHitTimer) {
        p->speed = 0;
        p->rot.vy += (s16)(s * 2) * 64;
    } else {
        s32 t = s;

        if (p->vel.vz >= -gWallBounce) {
            p->vel.vz = -gWallBounce;
        }
        p->spin = (s16)(t * 2) * 32;
        p->rot.vy += (s16)(t * 2) * 64;
    }
    p->wallHitTimer = 10;
}

s32 hitWallLowX(Car *p, s16 i) {
    s16 v = ((u8)p->corners[i].vx + 0x10) << 6;
    s32 d;
    s16 s;

    if (v < 0x2000) {
        p->corners[i].vx = p->prevCorners[i].vx;
        p->posFx.vx = p->prevPosFx.vx - v;
        p->corners[i].vx -= v;
    }
    if (p == (Car *)gPlayerCar) {
        gPlayerCrashed = -1;
        gDiceKicks = 2;
        startSkidSound();
    }
    playCrashSound(&p->pos, p->state);
    d = angleDiff(p->rot.vy, 0xC00);
    if (i == 1 || i == 2) {
        p->vel.vx = 0;
        p->speed = 0;
        return;
    }
    s = (s16)d < 0 ? -1 : 1;
    if (p->wallHitTimer) {
        p->speed = 0;
        p->rot.vy += (s16)(s * 2) * 64;
    } else {
        p->spin = (s16)(s * 2) * 32;
        p->rot.vy += (s16)(s * 2) * 64;
        if (p->vel.vx >= -gWallBounce) {
            p->vel.vx = -gWallBounce;
        }
    }
    p->wallHitTimer = 10;
}

s32 hitWallHighZ(Car *p, s16 i) {
    s16 v = (0x10F - (u8)p->corners[i].vz) << 6;
    s32 d;
    s16 s;

    if (v < 0x2000) {
        p->corners[i].vz = p->prevCorners[i].vz;
        p->posFx.vz = p->prevPosFx.vz + v;
        p->corners[i].vz += v;
    }
    if (p == (Car *)gPlayerCar) {
        gPlayerCrashed = -1;
        gDiceKicks = 2;
        startSkidSound();
    }
    playCrashSound(&p->pos, p->state);
    d = angleDiff(p->rot.vy, 0x800);
    if (i == 1 || i == 2) {
        p->vel.vz = 0;
        p->speed = 0;
        return;
    }
    s = (s16)d < 0 ? -1 : 1;
    if (p->wallHitTimer) {
        p->speed = 0;
        p->rot.vy += (s16)(s * 2) * 64;
    } else {
        p->spin = (s16)(s * 2) * 32;
        p->rot.vy += (s16)(s * 2) * 64;
        if (p->vel.vz < gWallBounce) {
            p->vel.vz = gWallBounce;
        }
    }
    p->wallHitTimer = 10;
}

s32 hitWallHighX(Car *p, s16 i) {
    s16 v = (0x110 - (u8)p->corners[i].vx) << 6;
    s32 d;
    s16 s;

    if (v < 0x2000) {
        p->corners[i].vx = p->prevCorners[i].vx;
        p->posFx.vx = p->prevPosFx.vx + v;
        p->corners[i].vx += v;
    }
    if (p == (Car *)gPlayerCar) {
        gPlayerCrashed = -1;
        gDiceKicks = 2;
        startSkidSound();
    }
    playCrashSound(&p->pos, p->state);
    d = angleDiff(p->rot.vy, 0x400);
    if (i == 1 || i == 2) {
        p->vel.vx = 0;
        p->speed = 0;
        return;
    }
    s = (s16)d < 0 ? -1 : 1;
    if (p->wallHitTimer) {
        p->speed = 0;
        p->rot.vy += (s16)(s * 2) * 64;
    } else {
        p->spin = (s16)(s * 2) * 32;
        p->rot.vy += (s16)(s * 2) * 64;
        if (p->vel.vx < gWallBounce) {
            p->vel.vx = gWallBounce;
        }
    }
    p->wallHitTimer = 10;
}

typedef struct {
    SVECTOR v[4];
    u8 pad20[0x44];
} CarStatsWall;

extern s16 gWallBounce;

void collideCarWalls(Car *p) {
    s16 wall[4];
    CarStatsWall *c = (CarStatsWall *)&gCarStats[p->type];
    s16 n = 0;
    s16 again = -1;
    s16 moved = 0;
    s16 i;
    s16 hit;
    u16 a;
    u16 b;

    if (gLoadedLevel != 12) {
        gWallBounce = 0x200;
    } else {
        gWallBounce = 0;
    }
    i = 3;
    do {
        wall[i] = 0;
    } while (i--);
    while (again && n++ < 8) {
        again = 0;
        p->pos.vx = p->posFx.vx >> 5;
        p->pos.vy = p->posFx.vy >> 5;
        p->pos.vz = p->posFx.vz >> 5;
        i = 4;
        while (i-- && !again) {
            transformPoint32(&p->rot, &c->v[i], &p->pos, &p->corners[i]);
            hit = 0;
            if ((p->prevCorners[i].vx ^ p->corners[i].vx) & 0x100) {
                if (absInt(p->prevCorners[i].vy - (s16)getGroundHeight(&p->prevCorners[i])) < 0x200) {
                    a = (gMapBlocks[((p->prevCorners[i].vx >> 12) & 0x3F) + ((p->prevCorners[i].vz >> 6) & 0x1FC0)].block->cells + (((u32)(p->prevCorners[i].vx & 0xFFF) >> 8) + ((p->prevCorners[i].vz & 0xFFF) >> 8) * 16))->flags;
                } else {
                    a = 0;
                }
                if (absInt(p->corners[i].vy - (s16)getGroundHeight(&p->corners[i])) < 0x200) {
                    b = (gMapBlocks[((p->corners[i].vx >> 12) & 0x3F) + ((p->corners[i].vz >> 6) & 0x1FC0)].block->cells + (((u32)(p->corners[i].vx & 0xFFF) >> 8) + ((p->corners[i].vz & 0xFFF) >> 8) * 16))->flags;
                } else {
                    b = 0;
                }
                if (p->corners[i].vx > p->prevCorners[i].vx) {
                    if ((a & 0x20) || (b & 0x80)) {
                        hitWallLowX(p, i);
                        again = -1;
                        moved = -1;
                        hit = -1;
                    }
                } else {
                    if ((a & 0x80) || (b & 0x20)) {
                        hitWallHighX(p, i);
                        again = -1;
                        moved = -1;
                        hit = -1;
                    }
                }
            }
            if ((p->prevCorners[i].vz ^ p->corners[i].vz) & 0x100) {
                if (absInt(p->prevCorners[i].vy - (s16)getGroundHeight(&p->prevCorners[i])) < 0x200) {
                    a = (gMapBlocks[((p->prevCorners[i].vx >> 12) & 0x3F) + ((p->prevCorners[i].vz >> 6) & 0x1FC0)].block->cells + (((u32)(p->prevCorners[i].vx & 0xFFF) >> 8) + ((p->prevCorners[i].vz & 0xFFF) >> 8) * 16))->flags;
                } else {
                    a = 0;
                }
                if (absInt(p->corners[i].vy - (s16)getGroundHeight(&p->corners[i])) < 0x200) {
                    b = (gMapBlocks[((p->corners[i].vx >> 12) & 0x3F) + ((p->corners[i].vz >> 6) & 0x1FC0)].block->cells + (((u32)(p->corners[i].vx & 0xFFF) >> 8) + ((p->corners[i].vz & 0xFFF) >> 8) * 16))->flags;
                } else {
                    b = 0;
                }
                if ((p->prevCorners[i].vz ^ p->corners[i].vz) & 0x100) {
                    if ((a & 0x40) || (b & 0x10)) {
                        hitWallLowZ(p, i);
                        again = -1;
                        moved = -1;
                        hit = -1;
                    }
                } else {
                    if ((a & 0x10) || (b & 0x40)) {
                        hitWallHighZ(p, i);
                        again = -1;
                        moved = -1;
                        hit = -1;
                    }
                }
            }
            if (hit) {
                wall[i] = -1;
            }
        }
    }
    if (moved && p == gPlayerCar) {
        p->wallHits++;
        if (randRange(3)) {
            queueHitSpeech();
        }
    }
}

void undoCarMove(Car *p) {
    if (p == (Car *)gPlayerCar) {
        p->posFx.vx = p->safePosFx.x;
        p->posFx.vy = p->safePosFx.y;
        p->posFx.vz = p->safePosFx.z;
        p->rot.vy = p->safeYaw;
    }
}

typedef struct {
    SVECTOR v[4];
    u8 pad20[0x44];
} CarStatsGround;

extern s16 gCarDamage;

void collideCarGround(Car *p) {
    VECTOR unused;
    s16 wall[4];
    s16 again = -1;
    s16 moved = 0;
    s16 n = 0;
    s32 i;
    s16 hit;
    u16 flags;
    CarStatsGround *c;

    p->rot.vz = 0;
    p->rot.vx = 0;
    c = (CarStatsGround *)&gCarStats[p->type];
    i = 3;
    do {
        wall[i] = 0;
    } while (i--);
    while (again && n++ < 16) {
        again = 0;
        p->pos.vx = p->posFx.vx >> 5;
        p->pos.vy = p->posFx.vy >> 5;
        p->pos.vz = p->posFx.vz >> 5;
        i = 3;
        do {
            transformPoint32(&p->rot, &c->v[i], &p->pos, &p->corners[i]);
            p->corners[i].vy = p->cornerY[i] >> 5;
            hit = 0;
            if ((s16)getGroundHeight(&p->corners[i]) - p->corners[i].vy > 0x30) {
                if (p == gPlayerCar) {
                    gCarDamage++;
                    resetSteerLoss();
                    dentCar(i);
                }
                flags = (gMapBlocks[((p->corners[i].vx >> 12) & 0x3F) + ((p->corners[i].vz >> 6) & 0x1FC0)].block->cells + (((u32)(p->corners[i].vx & 0xFFF) >> 8) + ((p->corners[i].vz & 0xFFF) >> 8) * 16))->flags;
                if (flags & 2) {
                    hitWallHighX(p, i);
                    again = -1;
                    moved = -1;
                    hit = -1;
                }
                if (flags & 8) {
                    hitWallLowX(p, i);
                    again = -1;
                    moved = -1;
                    hit = -1;
                }
                if (flags & 4) {
                    hitWallHighZ(p, i);
                    again = -1;
                    moved = -1;
                    hit = -1;
                }
                if (flags & 1) {
                    hitWallLowZ(p, i);
                    again = -1;
                    moved = -1;
                    hit = -1;
                }
            }
            if (hit) {
                wall[i] = -1;
            }
        } while (i--);
    }
    if (wall[0] && wall[3]) {
        undoCarMove(p);
    }
    if (wall[2] && wall[1]) {
        undoCarMove(p);
    }
    if (wall[3] && wall[2]) {
        undoCarMove(p);
    }
    if (wall[0] && wall[1]) {
        undoCarMove(p);
    }
    if (moved) {
        p->wallHits++;
    } else if (gLoadedLevel == 5) {
        if (p->wallHitTimer == 0 && p->airTime < 8) {
            p->safePosFx.x = p->posFx.vx;
            p->safePosFx.y = p->posFx.vy;
            p->safePosFx.z = p->posFx.vz;
            p->safeYaw = p->rot.vy;
        }
    } else if (p->wallHitTimer == 0 && p->airTime < 8 && ABS(p->tilt.vx) < 0x40 && ABS(p->tilt.vz) < 0x40) {
        p->safePosFx.x = p->posFx.vx;
        p->safePosFx.y = p->posFx.vy;
        p->safePosFx.z = p->posFx.vz;
        p->safeYaw = p->rot.vy;
    }
    if (n == 16) {
        p->rot.vx = 0;
        p->rot.vz = 0;
        p->tilt.vx = 0;
        p->tilt.vz = 0;
        transformPoint32(&p->rot, &gGroundPush, &p->posFx, &p->posFx);
    }
}

void saveCarCorners(Car *p) {
    s32 i;

    for (i = 3; i != -1; i--) {
        p->prevCorners[i].vx = p->corners[i].vx;
        p->prevCorners[i].vy = p->corners[i].vy;
        p->prevCorners[i].vz = p->corners[i].vz;
    }
    p->prevPosFx.vx = p->posFx.vx;
    p->prevPosFx.vy = p->posFx.vy;
    p->prevPosFx.vz = p->posFx.vz;
}

void slideOnSlope(Car *p) {
    s16 d;
    s16 e;
    s16 t;
    s16 r;

    gTempPos.vx = 0;
    gTempPos.vz = 0;
    gTempPos.vy = -p->rot.vy;
    rotMatrixZYX(&p->rot, &gTempMatrix);
    ApplyMatrix(&gTempMatrix, &p->vel, &gTempVec2);
    if (gPlayerCar->airTime < 9) {
        gSlopeAccel.vx = 0;
        gSlopeAccel.vz = 0;
        d = ABS(((u16)p->tilt.vx << 20) >> 20);
        if (d > 0x80 && ABS(gTempVec2.vz) < 0x200) {
            t = (d - 0x80) * 4;
            if (gLoadedLevel == 4 || gLoadedLevel == 10) {
                r = lerp12(0, 0x200, t);
            } else {
                r = lerp12(0, 0x100, t);
            }
            if ((u16)p->tilt.vx & 0x800) {
                gSlopeAccel.vz = -r;
            } else {
                gSlopeAccel.vz = r;
            }
        }
        if (ABS(gTempVec2.vx) < 0x200) {
            e = ABS(((u16)p->tilt.vz << 20) >> 20);
            if (e > 0x80) {
                t = (e - 0x80) * 4;
                if (t > 0x1000) {
                    t = 0x1000;
                }
                r = lerp12(0, 0x180, t);
                if ((u16)p->tilt.vz & 0x800) {
                    gSlopeAccel.vx = r;
                } else {
                    gSlopeAccel.vx = -r;
                }
                gSlopeAccel.vz = 0;
            }
        }
        if (gSlopeAccel.vx != 0 || gSlopeAccel.vz != 0) {
            gTempPos.vx = 0;
            gTempPos.vz = 0;
            gTempPos.vy = p->rot.vy;
            transformPoint(&gTempPos, &gSlopeAccel, (SVECTOR *)&gPlayerCar->vel.vx, (SVECTOR *)&gPlayerCar->vel.vx);
        }
    }
}

void setScreenWidth(s16 arg0) {
    gScreenWidth = arg0;
    if (gSaveData->usRelease == 0) {
        gScreenHeight = 0x100;
    } else {
        gScreenHeight = 0xF0;
    }
}

u16 gViewHalfAnglesNormal[] = {
    1024, 1024, 1024, 880, 680, 600, 600, 600, 600, 600, 600, 600, 600, 600, 600, 600,
    400, 400, 400, 300, 300, 300, 300, 300, 300, 300, 300, 300, 300, 300, 300, 300,
    880, 880, 880, 640, 640, 512, 512, 512, 680, 680, 680, 680, 512, 512, 512, 512,
    512, 512, 512, 512, 512, 512, 512, 512, 512, 512, 512, 512, 512, 512, 512, 512,
    512, 512, 512, 0,
};

u16 gViewRingAngles[] = {
    1024, 680, 650, 652, 652, 652, 652, 652, 652, 652, 512, 512, 512, 512,
};

VECTOR gModelScale = {4096, 4500, 4096};

VECTOR gBigModelScale = {8192, 12288, 8192};

RingCell gViewCells[] = {
    {0, 0, 1}, {512, 1, 1}, {1024, 1, 0}, {1536, 1, -1}, {2048, 0, -1}, {2560, -1, -1},
    {3072, -1, 0}, {3584, -1, 1}, {4096, 0, 1}, {4608, 1, 1}, {5120, 1, 0}, {5632, 1, -1},
    {6144, 0, -1}, {6656, -1, -1}, {7168, -1, 0}, {7696, -1, 1}, {0, 0, 2}, {307, 1, 2},
    {716, 2, 1}, {1024, 2, 0}, {1331, 2, -1}, {1740, 1, -2}, {2048, 0, -2}, {2356, -1, -2},
    {2765, -2, -1}, {3072, -2, 0}, {3380, -2, 1}, {3789, -1, 2}, {4096, 0, 2}, {4403, 1, 2},
    {4812, 2, 1}, {5120, 2, 0}, {5427, 2, -1}, {5836, 1, -2}, {6144, 0, -2}, {6452, -1, -2},
    {6861, -2, -1}, {7168, -2, 0}, {7476, -2, 1}, {7885, -1, 2}, {0, 0, 3}, {204, 1, 3},
    {386, 2, 3}, {512, 2, 2}, {637, 3, 2}, {819, 3, 1}, {1024, 3, 0}, {1228, 3, -1},
    {1410, 3, -2}, {1536, 2, -2}, {1661, 2, -3}, {1843, 1, -3}, {2048, 0, -3}, {2253, -1, -3},
    {2435, -2, -3}, {2560, -2, -2}, {2686, -3, -2}, {2868, -3, -1}, {3072, -3, 0}, {3277, -3, 1},
    {3459, -3, 2}, {3584, -2, 2}, {3710, -2, 3}, {3892, -1, 3}, {4096, 0, 3}, {4300, 1, 3},
    {4482, 2, 3}, {4608, 2, 2}, {4733, 3, 2}, {4915, 3, 1}, {5120, 3, 0}, {5324, 3, -1},
    {5506, 3, -2}, {5632, 2, -2}, {5757, 2, -3}, {5939, 1, -3}, {6144, 0, -3}, {6349, -1, -3},
    {6531, -2, -3}, {6656, -2, -2}, {6782, -3, -2}, {6964, -3, -1}, {7168, -3, 0}, {7373, -3, 1},
    {7555, -3, 2}, {7680, -2, 2}, {7806, -2, 3}, {7988, -1, 3}, {0, 0, 4}, {159, 1, 4},
    {307, 2, 4}, {512, 3, 3}, {716, 4, 2}, {864, 4, 1}, {1024, 4, 0}, {1183, 4, -1},
    {1331, 4, -2}, {1536, 3, -3}, {1740, 2, -4}, {1888, 1, -4}, {2048, 0, -4}, {2208, -1, -4},
    {2356, -2, -4}, {2560, -3, -3}, {2765, -4, -2}, {2913, -4, -1}, {3072, -4, 0}, {3232, -4, 1},
    {3380, -4, 2}, {3584, -3, 3}, {3789, -2, 4}, {3937, -1, 4}, {4096, 0, 4}, {4255, 1, 4},
    {4403, 2, 4}, {4608, 3, 3}, {4812, 4, 2}, {4960, 4, 1}, {5120, 4, 0}, {5279, 4, -1},
    {5427, 4, -2}, {5632, 3, -3}, {5836, 2, -4}, {5984, 1, -4}, {6144, 0, -4}, {6304, -1, -4},
    {6452, -2, -4}, {6656, -3, -3}, {6861, -4, -2}, {7009, -4, -1}, {7168, -4, 0}, {7328, -4, 1},
    {7476, -4, 2}, {7680, -3, 3}, {7885, -2, 4}, {8033, -1, 4}, {0, 0, 5}, {125, 1, 5},
    {250, 2, 5}, {420, 3, 4}, {512, 4, 4}, {603, 4, 3}, {773, 5, 2}, {898, 5, 1},
    {1024, 5, 0}, {1149, 5, -1}, {1274, 5, -2}, {1444, 4, -3}, {1536, 4, -4}, {1627, 3, -4},
    {1797, 2, -5}, {1922, 1, -5}, {2048, 0, -5}, {2174, -1, -5}, {2299, -2, -5}, {2469, -3, -4},
    {2560, -4, -4}, {2652, -4, -3}, {2822, -5, -2}, {2947, -5, -1}, {3072, -5, 0}, {3198, -5, 1},
    {3323, -5, 2}, {3493, -4, 3}, {3584, -4, 4}, {3676, -3, 4}, {3846, -2, 5}, {3971, -1, 5},
    {4096, 0, 5}, {4221, 1, 5}, {4346, 2, 5}, {4516, 3, 4}, {4608, 4, 4}, {4699, 4, 3},
    {4869, 5, 2}, {4994, 5, 1}, {5120, 5, 0}, {5245, 5, -1}, {5370, 5, -2}, {5540, 4, -3},
    {5632, 4, -4}, {5723, 3, -4}, {5893, 2, -5}, {6018, 1, -5}, {6144, 0, -5}, {6270, -1, -5},
    {6395, -2, -5}, {6565, -3, -4}, {6656, -4, -4}, {6748, -4, -3}, {6918, -5, -2}, {7043, -5, -1},
    {7168, -5, 0}, {7294, -5, 1}, {7419, -5, 2}, {7589, -4, 3}, {7680, -4, 4}, {7772, -3, 4},
    {7942, -2, 5}, {8067, -1, 5}, {0, 0, 6}, {102, 1, 6}, {204, 2, 6}, {352, 3, 5},
    {443, 4, 5}, {580, 5, 4}, {671, 5, 3}, {819, 6, 2}, {921, 6, 1}, {1024, 6, 0},
    {1126, 6, -1}, {1228, 6, -2}, {1376, 5, -3}, {1467, 5, -4}, {1604, 4, -5}, {1695, 3, -5},
    {1843, 2, -6}, {1945, 1, -6}, {2048, 0, -6}, {2151, -1, -6}, {2253, -2, -6}, {2401, -3, -5},
    {2492, -4, -5}, {2629, -5, -4}, {2720, -5, -3}, {2868, -6, -2}, {2970, -6, -1}, {3072, -6, 0},
    {3175, -6, 1}, {3277, -6, 2}, {3425, -5, 3}, {3516, -5, 4}, {3653, -4, 5}, {3744, -3, 5},
    {3892, -2, 6}, {3994, -1, 6}, {4096, 0, 6}, {4198, 1, 6}, {4300, 2, 6}, {4448, 3, 5},
    {4539, 4, 5}, {4676, 5, 4}, {4767, 5, 3}, {4915, 6, 2}, {5017, 6, 1}, {5120, 6, 0},
    {5222, 6, -1}, {5324, 6, -2}, {5472, 5, -3}, {5563, 5, -4}, {5700, 4, -5}, {5791, 3, -5},
    {5939, 2, -6}, {6041, 1, -6}, {6144, 0, -6}, {6247, -1, -6}, {6349, -2, -6}, {6497, -3, -5},
    {6588, -4, -5}, {6725, -5, -4}, {6816, -5, -3}, {6964, -6, -2}, {7066, -6, -1}, {7168, -6, 0},
    {7271, -6, 1}, {7373, -6, 2}, {7521, -5, 3}, {7612, -5, 4}, {7749, -4, 5}, {7840, -3, 5},
    {7988, -2, 6}, {8090, -1, 6}, {0, 0, 7}, {91, 1, 7}, {182, 2, 7}, {261, 3, 7},
    {307, 3, 6}, {386, 4, 6}, {512, 5, 5}, {637, 6, 4}, {716, 6, 3}, {762, 7, 3},
    {841, 7, 2}, {932, 7, 1}, {1024, 7, 0}, {1115, 7, -1}, {1206, 7, -2}, {1285, 7, -3},
    {1331, 6, -3}, {1410, 6, -4}, {1536, 5, -5}, {1661, 4, -6}, {1740, 3, -6}, {1786, 3, -7},
    {1865, 2, -7}, {1956, 1, -7}, {2048, 0, -7}, {2140, -1, -7}, {2231, -2, -7}, {2310, -3, -7},
    {2356, -3, -6}, {2435, -4, -6}, {2560, -5, -5}, {2686, -6, -4}, {2765, -6, -3}, {2811, -7, -3},
    {2890, -7, -2}, {2981, -7, -1}, {3072, -7, 0}, {3164, -7, 1}, {3255, -7, 2}, {3334, -7, 3},
    {3380, -6, 3}, {3459, -6, 4}, {3584, -5, 5}, {3710, -4, 6}, {3789, -3, 6}, {3835, -3, 7},
    {3914, -2, 7}, {4005, -1, 7}, {4096, 0, 7}, {4187, 1, 7}, {4278, 2, 7}, {4357, 3, 7},
    {4403, 3, 6}, {4482, 4, 6}, {4608, 5, 5}, {4733, 6, 4}, {4812, 6, 3}, {4858, 7, 3},
    {4937, 7, 2}, {5028, 7, 1}, {5120, 7, 0}, {5211, 7, -1}, {5302, 7, -2}, {5381, 7, -3},
    {5427, 6, -3}, {5506, 6, -4}, {5632, 5, -5}, {5757, 4, -6}, {5836, 3, -6}, {5882, 3, -7},
    {5961, 2, -7}, {6052, 1, -7}, {6144, 0, -7}, {6236, -1, -7}, {6327, -2, -7}, {6406, -3, -7},
    {6452, -3, -6}, {6531, -4, -6}, {6656, -5, -5}, {6782, -6, -4}, {6861, -6, -3}, {6907, -7, -3},
    {6986, -7, -2}, {7077, -7, -1}, {7168, -7, 0}, {7260, -7, 1}, {7351, -7, 2}, {7430, -7, 3},
    {7476, -6, 3}, {7555, -6, 4}, {7680, -5, 5}, {7806, -4, 6}, {7885, -3, 6}, {7931, -3, 7},
    {8010, -2, 7}, {8101, -1, 7}, {0, 0, 8}, {79, 1, 8}, {159, 2, 8}, {238, 3, 8},
    {341, 4, 7}, {409, 5, 7}, {455, 5, 6}, {512, 6, 6}, {568, 6, 5}, {614, 7, 5},
    {682, 7, 4}, {785, 8, 3}, {864, 8, 2}, {944, 8, 1}, {1024, 8, 0}, {1103, 8, -1},
    {1183, 8, -2}, {1262, 8, -3}, {1365, 7, -4}, {1433, 7, -5}, {1479, 6, -5}, {1536, 6, -6},
    {1592, 5, -6}, {1638, 5, -7}, {1706, 4, -7}, {1809, 3, -8}, {1888, 2, -8}, {1968, 1, -8},
    {2048, 0, -8}, {2128, -1, -8}, {2208, -2, -8}, {2287, -3, -8}, {2390, -4, -7}, {2458, -5, -7},
    {2504, -5, -6}, {2560, -6, -6}, {2617, -6, -5}, {2663, -7, -5}, {2731, -7, -4}, {2834, -8, -3},
    {2913, -8, -2}, {2993, -8, -1}, {3072, -8, 0}, {3152, -8, 1}, {3232, -8, 2}, {3311, -8, 3},
    {3414, -7, 4}, {3482, -7, 5}, {3528, -6, 5}, {3584, -6, 6}, {3641, -5, 6}, {3687, -5, 7},
    {3755, -4, 7}, {3858, -3, 8}, {3937, -2, 8}, {4017, -1, 8}, {4096, 0, 8}, {4175, 1, 8},
    {4255, 2, 8}, {4334, 3, 8}, {4437, 4, 7}, {4505, 5, 7}, {4551, 5, 6}, {4608, 6, 6},
    {4664, 6, 5}, {4710, 7, 5}, {4778, 7, 4}, {4881, 8, 3}, {4960, 8, 2}, {5040, 8, 1},
    {5120, 8, 0}, {5199, 8, -1}, {5279, 8, -2}, {5358, 8, -3}, {5461, 7, -4}, {5529, 7, -5},
    {5575, 6, -5}, {5632, 6, -6}, {5688, 5, -6}, {5734, 5, -7}, {5802, 4, -7}, {5905, 3, -8},
    {5984, 2, -8}, {6064, 1, -8}, {6144, 0, -8}, {6224, -1, -8}, {6304, -2, -8}, {6383, -3, -8},
    {6486, -4, -7}, {6554, -5, -7}, {6600, -5, -6}, {6656, -6, -6}, {6713, -6, -5}, {6759, -7, -5},
    {6827, -7, -4}, {6930, -8, -3}, {7009, -8, -2}, {7089, -8, -1}, {7168, -8, 0}, {7248, -8, 1},
    {7328, -8, 2}, {7407, -8, 3}, {7510, -7, 4}, {7578, -7, 5}, {7624, -6, 5}, {7680, -6, 6},
    {7737, -5, 6}, {7783, -5, 7}, {7851, -4, 7}, {7954, -3, 8}, {8033, -2, 8}, {8113, -1, 8},
    {0, 0, 9}, {68, 1, 9}, {147, 2, 9}, {204, 3, 9}, {307, 4, 8}, {364, 5, 8},
    {466, 6, 7}, {557, 7, 6}, {659, 8, 5}, {716, 8, 4}, {819, 9, 3}, {876, 9, 2},
    {955, 9, 1}, {1024, 9, 0}, {1092, 9, -1}, {1171, 9, -2}, {1228, 9, -3}, {1331, 8, -4},
    {1388, 8, -5}, {1490, 7, -6}, {1581, 6, -7}, {1683, 5, -8}, {1740, 4, -8}, {1843, 3, -9},
    {1900, 2, -9}, {1979, 1, -9}, {2048, 0, -9}, {2117, -1, -9}, {2196, -2, -9}, {2253, -3, -9},
    {2356, -4, -8}, {2413, -5, -8}, {2515, -6, -7}, {2606, -7, -6}, {2708, -8, -5}, {2765, -8, -4},
    {2868, -9, -3}, {2925, -9, -2}, {3004, -9, -1}, {3072, -9, 0}, {3141, -9, 1}, {3220, -9, 2},
    {3277, -9, 3}, {3380, -8, 4}, {3437, -8, 5}, {3539, -7, 6}, {3630, -6, 7}, {3732, -5, 8},
    {3789, -4, 8}, {3892, -3, 9}, {3949, -2, 9}, {4028, -1, 9}, {4096, 0, 9}, {4164, 1, 9},
    {4243, 2, 9}, {4300, 3, 9}, {4403, 4, 8}, {4460, 5, 8}, {4562, 6, 7}, {4653, 7, 6},
    {4755, 8, 5}, {4812, 8, 4}, {4915, 9, 3}, {4972, 9, 2}, {5051, 9, 1}, {5120, 9, 0},
    {5188, 9, -1}, {5267, 9, -2}, {5324, 9, -3}, {5427, 8, -4}, {5484, 8, -5}, {5586, 7, -6},
    {5677, 6, -7}, {5779, 5, -8}, {5836, 4, -8}, {5939, 3, -9}, {5996, 2, -9}, {6075, 1, -9},
    {6144, 0, -9}, {6213, -1, -9}, {6292, -2, -9}, {6349, -3, -9}, {6452, -4, -8}, {6509, -5, -8},
    {6611, -6, -7}, {6702, -7, -6}, {6804, -8, -5}, {6861, -8, -4}, {6964, -9, -3}, {7021, -9, -2},
    {7100, -9, -1}, {7168, -9, 0}, {7237, -9, 1}, {7316, -9, 2}, {7373, -9, 3}, {7476, -8, 4},
    {7533, -8, 5}, {7635, -7, 6}, {7726, -6, 7}, {7828, -5, 8}, {7885, -4, 8}, {7988, -3, 9},
    {8045, -2, 9}, {8124, -1, 9}, {0, 0, 10}, {68, 1, 10}, {125, 2, 10}, {193, 3, 10},
    {273, 4, 9}, {329, 5, 9}, {420, 6, 8}, {466, 7, 8}, {512, 7, 7}, {557, 8, 7},
    {603, 8, 6}, {694, 9, 5}, {750, 9, 4}, {830, 10, 3}, {898, 10, 2}, {955, 10, 1},
    {1024, 10, 0}, {1092, 10, -1}, {1149, 10, -2}, {1217, 10, -3}, {1297, 9, -4}, {1353, 9, -5},
    {1444, 8, -6}, {1490, 8, -7}, {1536, 7, -7}, {1581, 7, -8}, {1627, 6, -8}, {1718, 5, -9},
    {1774, 4, -9}, {1854, 3, -10}, {1922, 2, -10}, {1979, 1, -10}, {2048, 0, -10}, {2117, -1, -10},
    {2174, -2, -10}, {2242, -3, -10}, {2322, -4, -9}, {2378, -5, -9}, {2469, -6, -8}, {2515, -7, -8},
    {2560, -7, -7}, {2606, -8, -7}, {2652, -8, -6}, {2743, -9, -5}, {2799, -9, -4}, {2879, -10, -3},
    {2947, -10, -2}, {3004, -10, -1}, {3072, -10, 0}, {3141, -10, 1}, {3198, -10, 2}, {3266, -10, 3},
    {3346, -9, 4}, {3402, -9, 5}, {3493, -8, 6}, {3539, -8, 7}, {3584, -7, 7}, {3630, -7, 8},
    {3676, -6, 8}, {3767, -5, 9}, {3823, -4, 9}, {3903, -3, 10}, {3971, -2, 10}, {4028, -1, 10},
    {4096, 0, 10}, {4164, 1, 10}, {4221, 2, 10}, {4289, 3, 10}, {4369, 4, 9}, {4425, 5, 9},
    {4516, 6, 8}, {4562, 7, 8}, {4608, 7, 7}, {4653, 8, 7}, {4699, 8, 6}, {4790, 9, 5},
    {4846, 9, 4}, {4926, 10, 3}, {4994, 10, 2}, {5051, 10, 1}, {5120, 10, 0}, {5188, 10, -1},
    {5245, 10, -2}, {5313, 10, -3}, {5393, 9, -4}, {5449, 9, -5}, {5540, 8, -6}, {5586, 8, -7},
    {5632, 7, -7}, {5677, 7, -8}, {5723, 6, -8}, {5814, 5, -9}, {5870, 4, -9}, {5950, 3, -10},
    {6018, 2, -10}, {6075, 1, -10}, {6144, 0, -10}, {6213, -1, -10}, {6270, -2, -10}, {6338, -3, -10},
    {6418, -4, -9}, {6474, -5, -9}, {6565, -6, -8}, {6611, -7, -8}, {6656, -7, -7}, {6702, -8, -7},
    {6748, -8, -6}, {6839, -9, -5}, {6895, -9, -4}, {6975, -10, -3}, {7043, -10, -2}, {7100, -10, -1},
    {7168, -10, 0}, {7237, -10, 1}, {7294, -10, 2}, {7362, -10, 3}, {7442, -9, 4}, {7498, -9, 5},
    {7589, -8, 6}, {7635, -8, 7}, {7680, -7, 7}, {7726, -7, 8}, {7772, -6, 8}, {7863, -5, 9},
    {7919, -4, 9}, {7999, -3, 10}, {8067, -2, 10}, {8124, -1, 10}, {0, 0, 11}, {56, 1, 11},
    {113, 2, 11}, {170, 3, 11}, {250, 4, 10}, {307, 5, 10}, {352, 6, 10}, {386, 6, 9},
    {432, 7, 9}, {512, 8, 8}, {591, 9, 7}, {637, 9, 6}, {671, 10, 6}, {716, 10, 5},
    {773, 10, 4}, {853, 11, 3}, {910, 11, 2}, {967, 11, 1}, {1024, 11, 0}, {1080, 11, -1},
    {1137, 11, -2}, {1194, 11, -3}, {1274, 10, -4}, {1331, 10, -5}, {1376, 10, -6}, {1410, 9, -6},
    {1456, 9, -7}, {1536, 8, -8}, {1615, 7, -9}, {1661, 6, -9}, {1695, 6, -10}, {1740, 5, -10},
    {1797, 4, -10}, {1877, 3, -11}, {1934, 2, -11}, {1991, 1, -11}, {2048, 0, -11}, {2105, -1, -11},
    {2162, -2, -11}, {2219, -3, -11}, {2299, -4, -10}, {2356, -5, -10}, {2401, -6, -10}, {2435, -6, -9},
    {2481, -7, -9}, {2560, -8, -8}, {2640, -9, -7}, {2686, -9, -6}, {2720, -10, -6}, {2765, -10, -5},
    {2822, -10, -4}, {2902, -11, -3}, {2959, -11, -2}, {3016, -11, -1}, {3072, -11, 0}, {3129, -11, 1},
    {3186, -11, 2}, {3243, -11, 3}, {3323, -10, 4}, {3380, -10, 5}, {3425, -10, 6}, {3459, -9, 6},
    {3505, -9, 7}, {3584, -8, 8}, {3664, -7, 9}, {3710, -6, 9}, {3744, -6, 10}, {3789, -5, 10},
    {3846, -4, 10}, {3926, -3, 11}, {3983, -2, 11}, {4040, -1, 11}, {4096, 0, 11}, {4152, 1, 11},
    {4209, 2, 11}, {4266, 3, 11}, {4346, 4, 10}, {4403, 5, 10}, {4448, 6, 10}, {4482, 6, 9},
    {4528, 7, 9}, {4608, 8, 8}, {4687, 9, 7}, {4733, 9, 6}, {4767, 10, 6}, {4812, 10, 5},
    {4869, 10, 4}, {4949, 11, 3}, {5006, 11, 2}, {5063, 11, 1}, {5120, 11, 0}, {5176, 11, -1},
    {5233, 11, -2}, {5290, 11, -3}, {5370, 10, -4}, {5427, 10, -5}, {5472, 10, -6}, {5506, 9, -6},
    {5552, 9, -7}, {5632, 8, -8}, {5711, 7, -9}, {5757, 6, -9}, {5791, 6, -10}, {5836, 5, -10},
    {5893, 4, -10}, {5973, 3, -11}, {6030, 2, -11}, {6087, 1, -11}, {6144, 0, -11}, {6201, -1, -11},
    {6258, -2, -11}, {6315, -3, -11}, {6395, -4, -10}, {6452, -5, -10}, {6497, -6, -10}, {6531, -6, -9},
    {6577, -7, -9}, {6656, -8, -8}, {6736, -9, -7}, {6782, -9, -6}, {6816, -10, -6}, {6861, -10, -5},
    {6918, -10, -4}, {6998, -11, -3}, {7055, -11, -2}, {7112, -11, -1}, {7168, -11, 0}, {7225, -11, 1},
    {7282, -11, 2}, {7339, -11, 3}, {7419, -10, 4}, {7476, -10, 5}, {7521, -10, 6}, {7555, -9, 6},
    {7601, -9, 7}, {7680, -8, 8}, {7760, -7, 9}, {7806, -6, 9}, {7840, -6, 10}, {7885, -5, 10},
    {7942, -4, 10}, {8022, -3, 11}, {8079, -2, 11}, {8136, -1, 11}, {0, 0, 12}, {56, 1, 12},
    {102, 2, 12}, {159, 3, 12}, {227, 4, 11}, {273, 5, 11}, {329, 6, 11}, {398, 7, 10},
    {477, 8, 9}, {546, 9, 8}, {625, 10, 7}, {694, 11, 6}, {750, 11, 5}, {796, 11, 4},
    {864, 12, 3}, {921, 12, 2}, {967, 12, 1}, {1024, 12, 0}, {1080, 12, -1}, {1126, 12, -2},
    {1183, 12, -3}, {1251, 11, -4}, {1297, 11, -5}, {1353, 11, -6}, {1422, 10, -7}, {1501, 9, -8},
    {1570, 8, -9}, {1649, 7, -10}, {1718, 6, -11}, {1774, 5, -11}, {1820, 4, -11}, {1888, 3, -12},
    {1945, 2, -12}, {1991, 1, -12}, {2048, 0, -12}, {2105, -1, -12}, {2151, -2, -12}, {2208, -3, -12},
    {2276, -4, -11}, {2322, -5, -11}, {2378, -6, -11}, {2447, -7, -10}, {2526, -8, -9}, {2595, -9, -8},
    {2674, -10, -7}, {2743, -11, -6}, {2799, -11, -5}, {2845, -11, -4}, {2913, -12, -3}, {2970, -12, -2},
    {3016, -12, -1}, {3072, -12, 0}, {3129, -12, 1}, {3175, -12, 2}, {3232, -12, 3}, {3300, -11, 4},
    {3346, -11, 5}, {3402, -11, 6}, {3471, -10, 7}, {3550, -9, 8}, {3619, -8, 9}, {3698, -7, 10},
    {3767, -6, 11}, {3823, -5, 11}, {3869, -4, 11}, {3937, -3, 12}, {3994, -2, 12}, {4040, -1, 12},
    {4096, 0, 12}, {4152, 1, 12}, {4198, 2, 12}, {4255, 3, 12}, {4323, 4, 11}, {4369, 5, 11},
    {4425, 6, 11}, {4494, 7, 10}, {4573, 8, 9}, {4642, 9, 8}, {4721, 10, 7}, {4790, 11, 6},
    {4846, 11, 5}, {4892, 11, 4}, {4960, 12, 3}, {5017, 12, 2}, {5063, 12, 1}, {5120, 12, 0},
    {5176, 12, -1}, {5222, 12, -2}, {5279, 12, -3}, {5347, 11, -4}, {5393, 11, -5}, {5449, 11, -6},
    {5518, 10, -7}, {5597, 9, -8}, {5666, 8, -9}, {5745, 7, -10}, {5814, 6, -11}, {5870, 5, -11},
    {5916, 4, -11}, {5984, 3, -12}, {6041, 2, -12}, {6087, 1, -12}, {6144, 0, -12}, {6201, -1, -12},
    {6247, -2, -12}, {6304, -3, -12}, {6372, -4, -11}, {6418, -5, -11}, {6474, -6, -11}, {6543, -7, -10},
    {6622, -8, -9}, {6691, -9, -8}, {6770, -10, -7}, {6839, -11, -6}, {6895, -11, -5}, {6941, -11, -4},
    {7009, -12, -3}, {7066, -12, -2}, {7112, -12, -1}, {7168, -12, 0}, {7225, -12, 1}, {7271, -12, 2},
    {7328, -12, 3}, {7396, -11, 4}, {7442, -11, 5}, {7498, -11, 6}, {7567, -10, 7}, {7646, -9, 8},
    {7715, -8, 9}, {7794, -7, 10}, {7863, -6, 11}, {7919, -5, 11}, {7965, -4, 11}, {8033, -3, 12},
    {8090, -2, 12}, {8136, -1, 12}, {0, 0, 13}, {45, 1, 13}, {102, 2, 13}, {147, 3, 13},
    {204, 4, 12}, {261, 5, 12}, {307, 6, 12}, {364, 7, 11}, {409, 8, 11}, {443, 8, 10},
    {477, 9, 10}, {512, 9, 9}, {546, 10, 9}, {580, 10, 8}, {614, 11, 8}, {659, 11, 7},
    {716, 12, 6}, {762, 12, 5}, {819, 12, 4}, {876, 13, 3}, {921, 13, 2}, {978, 13, 1},
    {1024, 13, 0}, {1069, 13, -1}, {1126, 13, -2}, {1171, 13, -3}, {1228, 12, -4}, {1285, 12, -5},
    {1331, 12, -6}, {1388, 11, -7}, {1433, 11, -8}, {1467, 10, -8}, {1501, 10, -9}, {1536, 9, -9},
    {1570, 9, -10}, {1604, 8, -10}, {1638, 8, -11}, {1683, 7, -11}, {1740, 6, -12}, {1786, 5, -12},
    {1843, 4, -12}, {1900, 3, -13}, {1945, 2, -13}, {2002, 1, -13}, {2048, 0, -13}, {2094, -1, -13},
    {2151, -2, -13}, {2196, -3, -13}, {2253, -4, -12}, {2310, -5, -12}, {2356, -6, -12}, {2413, -7, -11},
    {2458, -8, -11}, {2492, -8, -10}, {2526, -9, -10}, {2560, -9, -9}, {2595, -10, -9}, {2629, -10, -8},
    {2663, -11, -8}, {2708, -11, -7}, {2765, -12, -6}, {2811, -12, -5}, {2868, -12, -4}, {2925, -13, -3},
    {2970, -13, -2}, {3027, -13, -1}, {3072, -13, 0}, {3118, -13, 1}, {3175, -13, 2}, {3220, -13, 3},
    {3277, -12, 4}, {3334, -12, 5}, {3380, -12, 6}, {3437, -11, 7}, {3482, -11, 8}, {3516, -10, 8},
    {3550, -10, 9}, {3584, -9, 9}, {3619, -9, 10}, {3653, -8, 10}, {3687, -8, 11}, {3732, -7, 11},
    {3789, -6, 12}, {3835, -5, 12}, {3892, -4, 12}, {3949, -3, 13}, {3994, -2, 13}, {4051, -1, 13},
    {4096, 0, 13}, {4141, 1, 13}, {4198, 2, 13}, {4243, 3, 13}, {4300, 4, 12}, {4357, 5, 12},
    {4403, 6, 12}, {4460, 7, 11}, {4505, 8, 11}, {4539, 8, 10}, {4573, 9, 10}, {4608, 9, 9},
    {4642, 10, 9}, {4676, 10, 8}, {4710, 11, 8}, {4755, 11, 7}, {4812, 12, 6}, {4858, 12, 5},
    {4915, 12, 4}, {4972, 13, 3}, {5017, 13, 2}, {5074, 13, 1}, {5120, 13, 0}, {5165, 13, -1},
    {5222, 13, -2}, {5267, 13, -3}, {5324, 12, -4}, {5381, 12, -5}, {5427, 12, -6}, {5484, 11, -7},
    {5529, 11, -8}, {5563, 10, -8}, {5597, 10, -9}, {5632, 9, -9}, {5666, 9, -10}, {5700, 8, -10},
    {5734, 8, -11}, {5779, 7, -11}, {5836, 6, -12}, {5882, 5, -12}, {5939, 4, -12}, {5996, 3, -13},
    {6041, 2, -13}, {6098, 1, -13}, {6144, 0, -13}, {6190, -1, -13}, {6247, -2, -13}, {6292, -3, -13},
    {6349, -4, -12}, {6406, -5, -12}, {6452, -6, -12}, {6509, -7, -11}, {6554, -8, -11}, {6588, -8, -10},
    {6622, -9, -10}, {6656, -9, -9}, {6691, -10, -9}, {6725, -10, -8}, {6759, -11, -8}, {6804, -11, -7},
    {6861, -12, -6}, {6907, -12, -5}, {6964, -12, -4}, {7021, -13, -3}, {7066, -13, -2}, {7123, -13, -1},
    {7168, -13, 0}, {7214, -13, 1}, {7271, -13, 2}, {7316, -13, 3}, {7373, -12, 4}, {7430, -12, 5},
    {7476, -12, 6}, {7533, -11, 7}, {7578, -11, 8}, {7612, -10, 8}, {7646, -10, 9}, {7680, -9, 9},
    {7715, -9, 10}, {7749, -8, 10}, {7783, -8, 11}, {7828, -7, 11}, {7885, -6, 12}, {7931, -5, 12},
    {7988, -4, 12}, {8045, -3, 13}, {8090, -2, 13}, {8147, -1, 13}, {0, 0, 14}, {45, 1, 14},
    {91, 2, 14}, {136, 3, 14}, {182, 4, 14}, {193, 4, 13}, {238, 5, 13}, {284, 6, 13},
    {341, 7, 12}, {386, 8, 12}, {443, 9, 11}, {512, 10, 10}, {580, 11, 9}, {637, 12, 8},
    {682, 12, 7}, {739, 13, 6}, {785, 13, 5}, {830, 13, 4}, {841, 14, 4}, {887, 14, 3},
    {932, 14, 2}, {978, 14, 1}, {1024, 14, 0}, {1069, 14, -1}, {1115, 14, -2}, {1160, 14, -3},
    {1206, 14, -4}, {1217, 13, -4}, {1262, 13, -5}, {1308, 13, -6}, {1365, 12, -7}, {1410, 12, -8},
    {1467, 11, -9}, {1536, 10, -10}, {1604, 9, -11}, {1661, 8, -12}, {1706, 7, -12}, {1763, 6, -13},
    {1809, 5, -13}, {1854, 4, -13}, {1865, 4, -14}, {1911, 3, -14}, {1956, 2, -14}, {2002, 1, -14},
    {2048, 0, -14}, {2094, -1, -14}, {2140, -2, -14}, {2185, -3, -14}, {2231, -4, -14}, {2242, -4, -13},
    {2287, -5, -13}, {2333, -6, -13}, {2390, -7, -12}, {2435, -8, -12}, {2492, -9, -11}, {2560, -10, -10},
    {2629, -11, -9}, {2686, -12, -8}, {2731, -12, -7}, {2788, -13, -6}, {2834, -13, -5}, {2879, -13, -4},
    {2890, -14, -4}, {2936, -14, -3}, {2981, -14, -2}, {3027, -14, -1}, {3072, -14, 0}, {3118, -14, 1},
    {3164, -14, 2}, {3209, -14, 3}, {3255, -14, 4}, {3266, -13, 4}, {3311, -13, 5}, {3357, -13, 6},
    {3414, -12, 7}, {3459, -12, 8}, {3516, -11, 9}, {3584, -10, 10}, {3653, -9, 11}, {3710, -8, 12},
    {3755, -7, 12}, {3812, -6, 13}, {3858, -5, 13}, {3903, -4, 13}, {3914, -4, 14}, {3960, -3, 14},
    {4005, -2, 14}, {4051, -1, 14}, {4096, 0, 14}, {4141, 1, 14}, {4187, 2, 14}, {4232, 3, 14},
    {4278, 4, 14}, {4289, 4, 13}, {4334, 5, 13}, {4380, 6, 13}, {4437, 7, 12}, {4482, 8, 12},
    {4539, 9, 11}, {4608, 10, 10}, {4676, 11, 9}, {4733, 12, 8}, {4778, 12, 7}, {4835, 13, 6},
    {4881, 13, 5}, {4926, 13, 4}, {4937, 14, 4}, {4983, 14, 3}, {5028, 14, 2}, {5074, 14, 1},
    {5120, 14, 0}, {5165, 14, -1}, {5211, 14, -2}, {5256, 14, -3}, {5302, 14, -4}, {5313, 13, -4},
    {5358, 13, -5}, {5404, 13, -6}, {5461, 12, -7}, {5506, 12, -8}, {5563, 11, -9}, {5632, 10, -10},
    {5700, 9, -11}, {5757, 8, -12}, {5802, 7, -12}, {5859, 6, -13}, {5905, 5, -13}, {5950, 4, -13},
    {5961, 4, -14}, {6007, 3, -14}, {6052, 2, -14}, {6098, 1, -14}, {6144, 0, -14}, {6190, -1, -14},
    {6236, -2, -14}, {6281, -3, -14}, {6327, -4, -14}, {6338, -4, -13}, {6383, -5, -13}, {6429, -6, -13},
    {6486, -7, -12}, {6531, -8, -12}, {6588, -9, -11}, {6656, -10, -10}, {6725, -11, -9}, {6782, -12, -8},
    {6827, -12, -7}, {6884, -13, -6}, {6930, -13, -5}, {6975, -13, -4}, {6986, -14, -4}, {7032, -14, -3},
    {7077, -14, -2}, {7123, -14, -1}, {7168, -14, 0}, {7214, -14, 1}, {7260, -14, 2}, {7305, -14, 3},
    {7351, -14, 4}, {7362, -13, 4}, {7407, -13, 5}, {7453, -13, 6}, {7510, -12, 7}, {7555, -12, 8},
    {7612, -11, 9}, {7680, -10, 10}, {7749, -9, 11}, {7806, -8, 12}, {7851, -7, 12}, {7908, -6, 13},
    {7954, -5, 13}, {7999, -4, 13}, {8010, -4, 14}, {8056, -3, 14}, {8101, -2, 14}, {8147, -1, 14},
    {0, 0, 15}, {45, 1, 15}, {91, 2, 15}, {125, 3, 15}, {170, 4, 15}, {227, 5, 14},
    {261, 6, 14}, {318, 7, 13}, {364, 8, 13}, {420, 9, 12}, {455, 10, 12}, {477, 10, 11},
    {512, 11, 11}, {546, 11, 10}, {568, 12, 10}, {603, 12, 9}, {659, 13, 8}, {705, 13, 7},
    {762, 14, 6}, {796, 14, 5}, {853, 15, 4}, {898, 15, 3}, {932, 15, 2}, {978, 15, 1},
    {1024, 15, 0}, {1069, 15, -1}, {1115, 15, -2}, {1149, 15, -3}, {1194, 15, -4}, {1251, 14, -5},
    {1285, 14, -6}, {1342, 13, -7}, {1388, 13, -8}, {1444, 12, -9}, {1479, 12, -10}, {1501, 11, -10},
    {1536, 11, -11}, {1570, 10, -11}, {1592, 10, -12}, {1627, 9, -12}, {1683, 8, -13}, {1729, 7, -13},
    {1786, 6, -14}, {1820, 5, -14}, {1877, 4, -15}, {1922, 3, -15}, {1956, 2, -15}, {2002, 1, -15},
    {2048, 0, -15}, {2094, -1, -15}, {2140, -2, -15}, {2174, -3, -15}, {2219, -4, -15}, {2276, -5, -14},
    {2310, -6, -14}, {2367, -7, -13}, {2413, -8, -13}, {2469, -9, -12}, {2504, -10, -12}, {2526, -10, -11},
    {2560, -11, -11}, {2595, -11, -10}, {2617, -12, -10}, {2652, -12, -9}, {2708, -13, -8}, {2754, -13, -7},
    {2811, -14, -6}, {2845, -14, -5}, {2902, -15, -4}, {2947, -15, -3}, {2981, -15, -2}, {3027, -15, -1},
    {3072, -15, 0}, {3118, -15, 1}, {3164, -15, 2}, {3198, -15, 3}, {3243, -15, 4}, {3300, -14, 5},
    {3334, -14, 6}, {3391, -13, 7}, {3437, -13, 8}, {3493, -12, 9}, {3528, -12, 10}, {3550, -11, 10},
    {3584, -11, 11}, {3619, -10, 11}, {3641, -10, 12}, {3676, -9, 12}, {3732, -8, 13}, {3778, -7, 13},
    {3835, -6, 14}, {3869, -5, 14}, {3926, -4, 15}, {3971, -3, 15}, {4005, -2, 15}, {4051, -1, 15},
    {4096, 0, 15}, {4141, 1, 15}, {4187, 2, 15}, {4221, 3, 15}, {4266, 4, 15}, {4323, 5, 14},
    {4357, 6, 14}, {4414, 7, 13}, {4460, 8, 13}, {4516, 9, 12}, {4551, 10, 12}, {4573, 10, 11},
    {4608, 11, 11}, {4642, 11, 10}, {4664, 12, 10}, {4699, 12, 9}, {4755, 13, 8}, {4801, 13, 7},
    {4858, 14, 6}, {4892, 14, 5}, {4949, 15, 4}, {4994, 15, 3}, {5028, 15, 2}, {5074, 15, 1},
    {5120, 15, 0}, {5165, 15, -1}, {5211, 15, -2}, {5245, 15, -3}, {5290, 15, -4}, {5347, 14, -5},
    {5381, 14, -6}, {5438, 13, -7}, {5484, 13, -8}, {5540, 12, -9}, {5575, 12, -10}, {5597, 11, -10},
    {5632, 11, -11}, {5666, 10, -11}, {5688, 10, -12}, {5723, 9, -12}, {5779, 8, -13}, {5825, 7, -13},
    {5882, 6, -14}, {5916, 5, -14}, {5973, 4, -15}, {6018, 3, -15}, {6052, 2, -15}, {6098, 1, -15},
    {6144, 0, -15}, {6190, -1, -15}, {6236, -2, -15}, {6270, -3, -15}, {6315, -4, -15}, {6372, -5, -14},
    {6406, -6, -14}, {6463, -7, -13}, {6509, -8, -13}, {6565, -9, -12}, {6600, -10, -12}, {6622, -10, -11},
    {6656, -11, -11}, {6691, -11, -10}, {6713, -12, -10}, {6748, -12, -9}, {6804, -13, -8}, {6850, -13, -7},
    {6907, -14, -6}, {6941, -14, -5}, {6998, -15, -4}, {7043, -15, -3}, {7077, -15, -2}, {7123, -15, -1},
    {7168, -15, 0}, {7214, -15, 1}, {7260, -15, 2}, {7294, -15, 3}, {7339, -15, 4}, {7396, -14, 5},
    {7430, -14, 6}, {7487, -13, 7}, {7533, -13, 8}, {7589, -12, 9}, {7624, -12, 10}, {7646, -11, 10},
    {7680, -11, 11}, {7715, -10, 11}, {7737, -10, 12}, {7772, -9, 12}, {7828, -8, 13}, {7874, -7, 13},
    {7931, -6, 14}, {7965, -5, 14}, {8022, -4, 15}, {8067, -3, 15}, {8101, -2, 15}, {8147, -1, 15},
    {0, 0, 16}, {45, 1, 16}, {79, 2, 16}, {125, 3, 16}, {159, 4, 16}, {204, 5, 15},
    {250, 6, 15}, {284, 7, 15}, {307, 7, 14}, {341, 8, 14}, {375, 9, 14}, {398, 9, 13},
    {432, 10, 13}, {489, 11, 12}, {534, 12, 11}, {591, 13, 10}, {625, 13, 9}, {648, 14, 9},
    {682, 14, 8}, {716, 14, 7}, {739, 15, 7}, {773, 15, 6}, {819, 15, 5}, {864, 16, 4},
    {898, 16, 3}, {944, 16, 2}, {978, 16, 1}, {1024, 16, 0}, {1069, 16, -1}, {1103, 16, -2},
    {1149, 16, -3}, {1183, 16, -4}, {1228, 15, -5}, {1274, 15, -6}, {1308, 15, -7}, {1331, 14, -7},
    {1365, 14, -8}, {1399, 14, -9}, {1422, 13, -9}, {1456, 13, -10}, {1513, 12, -11}, {1558, 11, -12},
    {1615, 10, -13}, {1649, 9, -13}, {1672, 9, -14}, {1706, 8, -14}, {1740, 7, -14}, {1763, 7, -15},
    {1797, 6, -15}, {1843, 5, -15}, {1888, 4, -16}, {1922, 3, -16}, {1968, 2, -16}, {2002, 1, -16},
    {2048, 0, -16}, {2094, -1, -16}, {2128, -2, -16}, {2174, -3, -16}, {2208, -4, -16}, {2253, -5, -15},
    {2299, -6, -15}, {2333, -7, -15}, {2356, -7, -14}, {2390, -8, -14}, {2424, -9, -14}, {2447, -9, -13},
    {2481, -10, -13}, {2538, -11, -12}, {2583, -12, -11}, {2640, -13, -10}, {2674, -13, -9}, {2697, -14, -9},
    {2731, -14, -8}, {2765, -14, -7}, {2788, -15, -7}, {2822, -15, -6}, {2868, -15, -5}, {2913, -16, -4},
    {2947, -16, -3}, {2993, -16, -2}, {3027, -16, -1}, {3072, -16, 0}, {3118, -16, 1}, {3152, -16, 2},
    {3198, -16, 3}, {3232, -16, 4}, {3277, -15, 5}, {3323, -15, 6}, {3357, -15, 7}, {3380, -14, 7},
    {3414, -14, 8}, {3448, -14, 9}, {3471, -13, 9}, {3505, -13, 10}, {3562, -12, 11}, {3607, -11, 12},
    {3664, -10, 13}, {3698, -9, 13}, {3721, -9, 14}, {3755, -8, 14}, {3789, -7, 14}, {3812, -7, 15},
    {3846, -6, 15}, {3892, -5, 15}, {3937, -4, 16}, {3971, -3, 16}, {4017, -2, 16}, {4051, -1, 16},
    {4096, 0, 16}, {4141, 1, 16}, {4175, 2, 16}, {4221, 3, 16}, {4255, 4, 16}, {4300, 5, 15},
    {4346, 6, 15}, {4380, 7, 15}, {4403, 7, 14}, {4437, 8, 14}, {4471, 9, 14}, {4494, 9, 13},
    {4528, 10, 13}, {4585, 11, 12}, {4630, 12, 11}, {4687, 13, 10}, {4721, 13, 9}, {4744, 14, 9},
    {4778, 14, 8}, {4812, 14, 7}, {4835, 15, 7}, {4869, 15, 6}, {4915, 15, 5}, {4960, 16, 4},
    {4994, 16, 3}, {5040, 16, 2}, {5074, 16, 1}, {5120, 16, 0}, {5165, 16, -1}, {5199, 16, -2},
    {5245, 16, -3}, {5279, 16, -4}, {5324, 15, -5}, {5370, 15, -6}, {5404, 15, -7}, {5427, 14, -7},
    {5461, 14, -8}, {5495, 14, -9}, {5518, 13, -9}, {5552, 13, -10}, {5609, 12, -11}, {5654, 11, -12},
    {5711, 10, -13}, {5745, 9, -13}, {5768, 9, -14}, {5802, 8, -14}, {5836, 7, -14}, {5859, 7, -15},
    {5893, 6, -15}, {5939, 5, -15}, {5984, 4, -16}, {6018, 3, -16}, {6064, 2, -16}, {6098, 1, -16},
    {6144, 0, -16}, {6190, -1, -16}, {6224, -2, -16}, {6270, -3, -16}, {6304, -4, -16}, {6349, -5, -15},
    {6395, -6, -15}, {6429, -7, -15}, {6452, -7, -14}, {6486, -8, -14}, {6520, -9, -14}, {6543, -9, -13},
    {6577, -10, -13}, {6634, -11, -12}, {6679, -12, -11}, {6736, -13, -10}, {6770, -13, -9}, {6793, -14, -9},
    {6827, -14, -8}, {6861, -14, -7}, {6884, -15, -7}, {6918, -15, -6}, {6964, -15, -5}, {7009, -16, -4},
    {7043, -16, -3}, {7089, -16, -2}, {7123, -16, -1}, {7168, -16, 0}, {7214, -16, 1}, {7248, -16, 2},
    {7294, -16, 3}, {7328, -16, 4}, {7373, -15, 5}, {7419, -15, 6}, {7453, -15, 7}, {7476, -14, 7},
    {7510, -14, 8}, {7544, -14, 9}, {7567, -13, 9}, {7601, -13, 10}, {7658, -12, 11}, {7703, -11, 12},
    {7760, -10, 13}, {7794, -9, 13}, {7817, -9, 14}, {7851, -8, 14}, {7885, -7, 14}, {7908, -7, 15},
    {7942, -6, 15}, {7988, -5, 15}, {8033, -4, 16}, {8067, -3, 16}, {8113, -2, 16}, {8147, -1, 16},
    {0, 0, 17}, {34, 1, 17}, {79, 2, 17}, {113, 3, 17}, {147, 4, 17}, {193, 5, 16},
    {238, 6, 16}, {273, 7, 16}, {318, 8, 15}, {352, 9, 15}, {409, 10, 14}, {455, 11, 13},
    {512, 12, 12}, {568, 13, 11}, {614, 14, 10}, {671, 15, 9}, {705, 15, 8}, {750, 16, 7},
    {785, 16, 6}, {830, 16, 5}, {876, 17, 4}, {910, 17, 3}, {944, 17, 2}, {989, 17, 1},
    {1024, 17, 0}, {1058, 17, -1}, {1103, 17, -2}, {1137, 17, -3}, {1171, 17, -4}, {1217, 16, -5},
    {1262, 16, -6}, {1297, 16, -7}, {1342, 15, -8}, {1376, 15, -9}, {1433, 14, -10}, {1479, 13, -11},
    {1536, 12, -12}, {1592, 11, -13}, {1638, 10, -14}, {1695, 9, -15}, {1729, 8, -15}, {1774, 7, -16},
    {1809, 6, -16}, {1854, 5, -16}, {1900, 4, -17}, {1934, 3, -17}, {1968, 2, -17}, {2013, 1, -17},
    {2048, 0, -17}, {2083, -1, -17}, {2128, -2, -17}, {2162, -3, -17}, {2196, -4, -17}, {2242, -5, -16},
    {2287, -6, -16}, {2322, -7, -16}, {2367, -8, -15}, {2401, -9, -15}, {2458, -10, -14}, {2504, -11, -13},
    {2560, -12, -12}, {2617, -13, -11}, {2663, -14, -10}, {2720, -15, -9}, {2754, -15, -8}, {2799, -16, -7},
    {2834, -16, -6}, {2879, -16, -5}, {2925, -17, -4}, {2959, -17, -3}, {2993, -17, -2}, {3038, -17, -1},
    {3072, -17, 0}, {3107, -17, 1}, {3152, -17, 2}, {3186, -17, 3}, {3220, -17, 4}, {3266, -16, 5},
    {3311, -16, 6}, {3346, -16, 7}, {3391, -15, 8}, {3425, -15, 9}, {3482, -14, 10}, {3528, -13, 11},
    {3584, -12, 12}, {3641, -11, 13}, {3687, -10, 14}, {3744, -9, 15}, {3778, -8, 15}, {3823, -7, 16},
    {3858, -6, 16}, {3903, -5, 16}, {3949, -4, 17}, {3983, -3, 17}, {4017, -2, 17}, {4062, -1, 17},
    {4096, 0, 17}, {4130, 1, 17}, {4175, 2, 17}, {4209, 3, 17}, {4243, 4, 17}, {4289, 5, 16},
    {4334, 6, 16}, {4369, 7, 16}, {4414, 8, 15}, {4448, 9, 15}, {4505, 10, 14}, {4551, 11, 13},
    {4608, 12, 12}, {4664, 13, 11}, {4710, 14, 10}, {4767, 15, 9}, {4801, 15, 8}, {4846, 16, 7},
    {4881, 16, 6}, {4926, 16, 5}, {4972, 17, 4}, {5006, 17, 3}, {5040, 17, 2}, {5085, 17, 1},
    {5120, 17, 0}, {5154, 17, -1}, {5199, 17, -2}, {5233, 17, -3}, {5267, 17, -4}, {5313, 16, -5},
    {5358, 16, -6}, {5393, 16, -7}, {5438, 15, -8}, {5472, 15, -9}, {5529, 14, -10}, {5575, 13, -11},
    {5632, 12, -12}, {5688, 11, -13}, {5734, 10, -14}, {5791, 9, -15}, {5825, 8, -15}, {5870, 7, -16},
    {5905, 6, -16}, {5950, 5, -16}, {5996, 4, -17}, {6030, 3, -17}, {6064, 2, -17}, {6109, 1, -17},
    {6144, 0, -17}, {6179, -1, -17}, {6224, -2, -17}, {6258, -3, -17}, {6292, -4, -17}, {6338, -5, -16},
    {6383, -6, -16}, {6418, -7, -16}, {6463, -8, -15}, {6497, -9, -15}, {6554, -10, -14}, {6600, -11, -13},
    {6656, -12, -12}, {6713, -13, -11}, {6759, -14, -10}, {6816, -15, -9}, {6850, -15, -8}, {6895, -16, -7},
    {6930, -16, -6}, {6975, -16, -5}, {7021, -17, -4}, {7055, -17, -3}, {7089, -17, -2}, {7134, -17, -1},
    {7168, -17, 0}, {7203, -17, 1}, {7248, -17, 2}, {7282, -17, 3}, {7316, -17, 4}, {7362, -16, 5},
    {7407, -16, 6}, {7442, -16, 7}, {7487, -15, 8}, {7521, -15, 9}, {7578, -14, 10}, {7624, -13, 11},
    {7680, -12, 12}, {7737, -11, 13}, {7783, -10, 14}, {7840, -9, 15}, {7874, -8, 15}, {7919, -7, 16},
    {7954, -6, 16}, {7999, -5, 16}, {8045, -4, 17}, {8079, -3, 17}, {8113, -2, 17}, {8158, -1, 17},
    {0, 0, 18}, {34, 1, 18}, {68, 2, 18}, {102, 3, 18}, {147, 4, 18}, {182, 5, 17},
    {216, 6, 17}, {250, 7, 17}, {307, 8, 16}, {329, 9, 16}, {386, 10, 15}, {409, 11, 15},
    {432, 11, 14}, {466, 12, 14}, {489, 12, 13}, {512, 13, 13}, {534, 13, 12}, {557, 14, 12},
    {591, 14, 11}, {614, 15, 11}, {637, 15, 10}, {694, 16, 9}, {716, 16, 8}, {773, 17, 7},
    {807, 17, 6}, {841, 17, 5}, {876, 18, 4}, {921, 18, 3}, {955, 18, 2}, {989, 18, 1},
    {1024, 18, 0}, {1058, 18, -1}, {1092, 18, -2}, {1126, 18, -3}, {1171, 18, -4}, {1206, 17, -5},
    {1240, 17, -6}, {1274, 17, -7}, {1331, 16, -8}, {1353, 16, -9}, {1410, 15, -10}, {1433, 15, -11},
    {1456, 14, -11}, {1490, 14, -12}, {1513, 13, -12}, {1536, 13, -13}, {1558, 12, -13}, {1581, 12, -14},
    {1615, 11, -14}, {1638, 11, -15}, {1661, 10, -15}, {1718, 9, -16}, {1740, 8, -16}, {1797, 7, -17},
    {1831, 6, -17}, {1865, 5, -17}, {1900, 4, -18}, {1945, 3, -18}, {1979, 2, -18}, {2013, 1, -18},
    {2048, 0, -18}, {2083, -1, -18}, {2117, -2, -18}, {2151, -3, -18}, {2196, -4, -18}, {2231, -5, -17},
    {2265, -6, -17}, {2299, -7, -17}, {2356, -8, -16}, {2378, -9, -16}, {2435, -10, -15}, {2458, -11, -15},
    {2481, -11, -14}, {2515, -12, -14}, {2538, -12, -13}, {2560, -13, -13}, {2583, -13, -12}, {2606, -14, -12},
    {2640, -14, -11}, {2663, -15, -11}, {2686, -15, -10}, {2743, -16, -9}, {2765, -16, -8}, {2822, -17, -7},
    {2856, -17, -6}, {2890, -17, -5}, {2925, -18, -4}, {2970, -18, -3}, {3004, -18, -2}, {3038, -18, -1},
    {3072, -18, 0}, {3107, -18, 1}, {3141, -18, 2}, {3175, -18, 3}, {3220, -18, 4}, {3255, -17, 5},
    {3289, -17, 6}, {3323, -17, 7}, {3380, -16, 8}, {3402, -16, 9}, {3459, -15, 10}, {3482, -15, 11},
    {3505, -14, 11}, {3539, -14, 12}, {3562, -13, 12}, {3584, -13, 13}, {3607, -12, 13}, {3630, -12, 14},
    {3664, -11, 14}, {3687, -11, 15}, {3710, -10, 15}, {3767, -9, 16}, {3789, -8, 16}, {3846, -7, 17},
    {3880, -6, 17}, {3914, -5, 17}, {3949, -4, 18}, {3994, -3, 18}, {4028, -2, 18}, {4062, -1, 18},
    {4096, 0, 18}, {4130, 1, 18}, {4164, 2, 18}, {4198, 3, 18}, {4243, 4, 18}, {4278, 5, 17},
    {4312, 6, 17}, {4346, 7, 17}, {4403, 8, 16}, {4425, 9, 16}, {4482, 10, 15}, {4505, 11, 15},
    {4528, 11, 14}, {4562, 12, 14}, {4585, 12, 13}, {4608, 13, 13}, {4630, 13, 12}, {4653, 14, 12},
    {4687, 14, 11}, {4710, 15, 11}, {4733, 15, 10}, {4790, 16, 9}, {4812, 16, 8}, {4869, 17, 7},
    {4903, 17, 6}, {4937, 17, 5}, {4972, 18, 4}, {5017, 18, 3}, {5051, 18, 2}, {5085, 18, 1},
    {5120, 18, 0}, {5154, 18, -1}, {5188, 18, -2}, {5222, 18, -3}, {5267, 18, -4}, {5302, 17, -5},
    {5336, 17, -6}, {5370, 17, -7}, {5427, 16, -8}, {5449, 16, -9}, {5506, 15, -10}, {5529, 15, -11},
    {5552, 14, -11}, {5586, 14, -12}, {5609, 13, -12}, {5632, 13, -13}, {5654, 12, -13}, {5677, 12, -14},
    {5711, 11, -14}, {5734, 11, -15}, {5757, 10, -15}, {5814, 9, -16}, {5836, 8, -16}, {5893, 7, -17},
    {5927, 6, -17}, {5961, 5, -17}, {5996, 4, -18}, {6041, 3, -18}, {6075, 2, -18}, {6109, 1, -18},
    {6144, 0, -18}, {6179, -1, -18}, {6213, -2, -18}, {6247, -3, -18}, {6292, -4, -18}, {6327, -5, -17},
    {6361, -6, -17}, {6395, -7, -17}, {6452, -8, -16}, {6474, -9, -16}, {6531, -10, -15}, {6554, -11, -15},
    {6577, -11, -14}, {6611, -12, -14}, {6634, -12, -13}, {6656, -13, -13}, {6679, -13, -12}, {6702, -14, -12},
    {6736, -14, -11}, {6759, -15, -11}, {6782, -15, -10}, {6839, -16, -9}, {6861, -16, -8}, {6918, -17, -7},
    {6952, -17, -6}, {6986, -17, -5}, {7021, -18, -4}, {7066, -18, -3}, {7100, -18, -2}, {7134, -18, -1},
    {7168, -18, 0}, {7203, -18, 1}, {7237, -18, 2}, {7271, -18, 3}, {7316, -18, 4}, {7351, -17, 5},
    {7385, -17, 6}, {7419, -17, 7}, {7476, -16, 8}, {7498, -16, 9}, {7555, -15, 10}, {7578, -15, 11},
    {7601, -14, 11}, {7635, -14, 12}, {7658, -13, 12}, {7680, -13, 13}, {7703, -12, 13}, {7726, -12, 14},
    {7760, -11, 14}, {7783, -11, 15}, {7806, -10, 15}, {7863, -9, 16}, {7885, -8, 16}, {7942, -7, 17},
    {7976, -6, 17}, {8010, -5, 17}, {8045, -4, 18}, {8090, -3, 18}, {8124, -2, 18}, {8158, -1, 18},
    {0, 0, 19}, {34, 1, 19}, {68, 2, 19}, {102, 3, 19}, {136, 4, 19}, {182, 5, 18},
    {204, 6, 18}, {238, 7, 18}, {284, 8, 17}, {318, 9, 17}, {364, 10, 16}, {398, 11, 16},
    {443, 12, 15}, {489, 13, 14}, {534, 14, 13}, {580, 15, 12}, {625, 16, 11}, {659, 16, 10},
    {705, 17, 9}, {739, 17, 8}, {785, 18, 7}, {819, 18, 6}, {841, 18, 5}, {887, 19, 4},
    {921, 19, 3}, {955, 19, 2}, {989, 19, 1}, {1024, 19, 0}, {1058, 19, -1}, {1092, 19, -2},
    {1126, 19, -3}, {1160, 19, -4}, {1206, 18, -5}, {1228, 18, -6}, {1262, 18, -7}, {1308, 17, -8},
    {1342, 17, -9}, {1388, 16, -10}, {1422, 16, -11}, {1467, 15, -12}, {1513, 14, -13}, {1558, 13, -14},
    {1604, 12, -15}, {1649, 11, -16}, {1683, 10, -16}, {1729, 9, -17}, {1763, 8, -17}, {1809, 7, -18},
    {1843, 6, -18}, {1865, 5, -18}, {1911, 4, -19}, {1945, 3, -19}, {1979, 2, -19}, {2013, 1, -19},
    {2048, 0, -19}, {2083, -1, -19}, {2117, -2, -19}, {2151, -3, -19}, {2185, -4, -19}, {2231, -5, -18},
    {2253, -6, -18}, {2287, -7, -18}, {2333, -8, -17}, {2367, -9, -17}, {2413, -10, -16}, {2447, -11, -16},
    {2492, -12, -15}, {2538, -13, -14}, {2583, -14, -13}, {2629, -15, -12}, {2674, -16, -11}, {2708, -16, -10},
    {2754, -17, -9}, {2788, -17, -8}, {2834, -18, -7}, {2868, -18, -6}, {2890, -18, -5}, {2936, -19, -4},
    {2970, -19, -3}, {3004, -19, -2}, {3038, -19, -1}, {3072, -19, 0}, {3107, -19, 1}, {3141, -19, 2},
    {3175, -19, 3}, {3209, -19, 4}, {3255, -18, 5}, {3277, -18, 6}, {3311, -18, 7}, {3357, -17, 8},
    {3391, -17, 9}, {3437, -16, 10}, {3471, -16, 11}, {3516, -15, 12}, {3562, -14, 13}, {3607, -13, 14},
    {3653, -12, 15}, {3698, -11, 16}, {3732, -10, 16}, {3778, -9, 17}, {3812, -8, 17}, {3858, -7, 18},
    {3892, -6, 18}, {3914, -5, 18}, {3960, -4, 19}, {3994, -3, 19}, {4028, -2, 19}, {4062, -1, 19},
    {4096, 0, 19}, {4130, 1, 19}, {4164, 2, 19}, {4198, 3, 19}, {4232, 4, 19}, {4278, 5, 18},
    {4300, 6, 18}, {4334, 7, 18}, {4380, 8, 17}, {4414, 9, 17}, {4460, 10, 16}, {4494, 11, 16},
    {4539, 12, 15}, {4585, 13, 14}, {4630, 14, 13}, {4676, 15, 12}, {4721, 16, 11}, {4755, 16, 10},
    {4801, 17, 9}, {4835, 17, 8}, {4881, 18, 7}, {4915, 18, 6}, {4937, 18, 5}, {4983, 19, 4},
    {5017, 19, 3}, {5051, 19, 2}, {5085, 19, 1}, {5120, 19, 0}, {5154, 19, -1}, {5188, 19, -2},
    {5222, 19, -3}, {5256, 19, -4}, {5302, 18, -5}, {5324, 18, -6}, {5358, 18, -7}, {5404, 17, -8},
    {5438, 17, -9}, {5484, 16, -10}, {5518, 16, -11}, {5563, 15, -12}, {5609, 14, -13}, {5654, 13, -14},
    {5700, 12, -15}, {5745, 11, -16}, {5779, 10, -16}, {5825, 9, -17}, {5859, 8, -17}, {5905, 7, -18},
    {5939, 6, -18}, {5961, 5, -18}, {6007, 4, -19}, {6041, 3, -19}, {6075, 2, -19}, {6109, 1, -19},
    {6144, 0, -19}, {6179, -1, -19}, {6213, -2, -19}, {6247, -3, -19}, {6281, -4, -19}, {6327, -5, -18},
    {6349, -6, -18}, {6383, -7, -18}, {6429, -8, -17}, {6463, -9, -17}, {6509, -10, -16}, {6543, -11, -16},
    {6588, -12, -15}, {6634, -13, -14}, {6679, -14, -13}, {6725, -15, -12}, {6770, -16, -11}, {6804, -16, -10},
    {6850, -17, -9}, {6884, -17, -8}, {6930, -18, -7}, {6964, -18, -6}, {6986, -18, -5}, {7032, -19, -4},
    {7066, -19, -3}, {7100, -19, -2}, {7134, -19, -1}, {7168, -19, 0}, {7203, -19, 1}, {7237, -19, 2},
    {7271, -19, 3}, {7305, -19, 4}, {7351, -18, 5}, {7373, -18, 6}, {7407, -18, 7}, {7453, -17, 8},
    {7487, -17, 9}, {7533, -16, 10}, {7567, -16, 11}, {7612, -15, 12}, {7658, -14, 13}, {7703, -13, 14},
    {7749, -12, 15}, {7794, -11, 16}, {7828, -10, 16}, {7874, -9, 17}, {7908, -8, 17}, {7954, -7, 18},
    {7988, -6, 18}, {8010, -5, 18}, {8056, -4, 19}, {8090, -3, 19}, {8124, -2, 19}, {8158, -1, 19},
    {0, 0, 20}, {34, 1, 20}, {68, 2, 20}, {102, 3, 20}, {125, 4, 20}, {170, 5, 19},
    {204, 6, 19}, {227, 7, 19}, {273, 8, 18}, {307, 9, 18}, {329, 10, 18}, {341, 10, 17},
    {375, 11, 17}, {420, 12, 16}, {466, 13, 15}, {489, 14, 15}, {512, 14, 14}, {534, 15, 14},
    {557, 15, 13}, {603, 16, 12}, {648, 17, 11}, {682, 17, 10}, {694, 18, 10}, {716, 18, 9},
    {750, 18, 8}, {796, 19, 7}, {819, 19, 6}, {853, 19, 5}, {898, 20, 4}, {921, 20, 3},
    {955, 20, 2}, {989, 20, 1}, {1024, 20, 0}, {1058, 20, -1}, {1092, 20, -2}, {1126, 20, -3},
    {1149, 20, -4}, {1194, 19, -5}, {1228, 19, -6}, {1251, 19, -7}, {1297, 18, -8}, {1331, 18, -9},
    {1353, 18, -10}, {1365, 17, -10}, {1399, 17, -11}, {1444, 16, -12}, {1490, 15, -13}, {1513, 15, -14},
    {1536, 14, -14}, {1558, 14, -15}, {1581, 13, -15}, {1627, 12, -16}, {1672, 11, -17}, {1706, 10, -17},
    {1718, 10, -18}, {1740, 9, -18}, {1774, 8, -18}, {1820, 7, -19}, {1843, 6, -19}, {1877, 5, -19},
    {1922, 4, -20}, {1945, 3, -20}, {1979, 2, -20}, {2013, 1, -20}, {2048, 0, -20}, {2083, -1, -20},
    {2117, -2, -20}, {2151, -3, -20}, {2174, -4, -20}, {2219, -5, -19}, {2253, -6, -19}, {2276, -7, -19},
    {2322, -8, -18}, {2356, -9, -18}, {2378, -10, -18}, {2390, -10, -17}, {2424, -11, -17}, {2469, -12, -16},
    {2515, -13, -15}, {2538, -14, -15}, {2560, -14, -14}, {2583, -15, -14}, {2606, -15, -13}, {2652, -16, -12},
    {2697, -17, -11}, {2731, -17, -10}, {2743, -18, -10}, {2765, -18, -9}, {2799, -18, -8}, {2845, -19, -7},
    {2868, -19, -6}, {2902, -19, -5}, {2947, -20, -4}, {2970, -20, -3}, {3004, -20, -2}, {3038, -20, -1},
    {3072, -20, 0}, {3107, -20, 1}, {3141, -20, 2}, {3175, -20, 3}, {3198, -20, 4}, {3243, -19, 5},
    {3277, -19, 6}, {3300, -19, 7}, {3346, -18, 8}, {3380, -18, 9}, {3402, -18, 10}, {3414, -17, 10},
    {3448, -17, 11}, {3493, -16, 12}, {3539, -15, 13}, {3562, -15, 14}, {3584, -14, 14}, {3607, -14, 15},
    {3630, -13, 15}, {3676, -12, 16}, {3721, -11, 17}, {3755, -10, 17}, {3767, -10, 18}, {3789, -9, 18},
    {3823, -8, 18}, {3869, -7, 19}, {3892, -6, 19}, {3926, -5, 19}, {3971, -4, 20}, {3994, -3, 20},
    {4028, -2, 20}, {4062, -1, 20}, {4096, 0, 20}, {4130, 1, 20}, {4164, 2, 20}, {4198, 3, 20},
    {4221, 4, 20}, {4266, 5, 19}, {4300, 6, 19}, {4323, 7, 19}, {4369, 8, 18}, {4403, 9, 18},
    {4425, 10, 18}, {4437, 10, 17}, {4471, 11, 17}, {4516, 12, 16}, {4562, 13, 15}, {4585, 14, 15},
    {4608, 14, 14}, {4630, 15, 14}, {4653, 15, 13}, {4699, 16, 12}, {4744, 17, 11}, {4778, 17, 10},
    {4790, 18, 10}, {4812, 18, 9}, {4846, 18, 8}, {4892, 19, 7}, {4915, 19, 6}, {4949, 19, 5},
    {4994, 20, 4}, {5017, 20, 3}, {5051, 20, 2}, {5085, 20, 1}, {5120, 20, 0}, {5154, 20, -1},
    {5188, 20, -2}, {5222, 20, -3}, {5245, 20, -4}, {5290, 19, -5}, {5324, 19, -6}, {5347, 19, -7},
    {5393, 18, -8}, {5427, 18, -9}, {5449, 18, -10}, {5461, 17, -10}, {5495, 17, -11}, {5540, 16, -12},
    {5586, 15, -13}, {5609, 15, -14}, {5632, 14, -14}, {5654, 14, -15}, {5677, 13, -15}, {5723, 12, -16},
    {5768, 11, -17}, {5802, 10, -17}, {5814, 10, -18}, {5836, 9, -18}, {5870, 8, -18}, {5916, 7, -19},
    {5939, 6, -19}, {5973, 5, -19}, {6018, 4, -20}, {6041, 3, -20}, {6075, 2, -20}, {6109, 1, -20},
    {6144, 0, -20}, {6179, -1, -20}, {6213, -2, -20}, {6247, -3, -20}, {6270, -4, -20}, {6315, -5, -19},
    {6349, -6, -19}, {6372, -7, -19}, {6418, -8, -18}, {6452, -9, -18}, {6474, -10, -18}, {6486, -10, -17},
    {6520, -11, -17}, {6565, -12, -16}, {6611, -13, -15}, {6634, -14, -15}, {6656, -14, -14}, {6679, -15, -14},
    {6702, -15, -13}, {6748, -16, -12}, {6793, -17, -11}, {6827, -17, -10}, {6839, -18, -10}, {6861, -18, -9},
    {6895, -18, -8}, {6941, -19, -7}, {6964, -19, -6}, {6998, -19, -5}, {7043, -20, -4}, {7066, -20, -3},
    {7100, -20, -2}, {7134, -20, -1}, {7168, -20, 0}, {7203, -20, 1}, {7237, -20, 2}, {7271, -20, 3},
    {7294, -20, 4}, {7339, -19, 5}, {7373, -19, 6}, {7396, -19, 7}, {7442, -18, 8}, {7476, -18, 9},
    {7498, -18, 10}, {7510, -17, 10}, {7544, -17, 11}, {7589, -16, 12}, {7635, -15, 13}, {7658, -15, 14},
    {7680, -14, 14}, {7703, -14, 15}, {7726, -13, 15}, {7772, -12, 16}, {7817, -11, 17}, {7851, -10, 17},
    {7863, -10, 18}, {7885, -9, 18}, {7919, -8, 18}, {7965, -7, 19}, {7988, -6, 19}, {8022, -5, 19},
    {8067, -4, 20}, {8090, -3, 20}, {8124, -2, 20}, {8158, -1, 20}, {0, 0, 21}, {34, 1, 21},
    {56, 2, 21}, {91, 3, 21}, {125, 4, 21}, {159, 5, 20}, {193, 6, 20}, {216, 7, 20},
    {250, 8, 20}, {261, 8, 19}, {284, 9, 19}, {318, 10, 19}, {352, 11, 18}, {398, 12, 17},
    {420, 13, 17}, {443, 13, 16}, {466, 14, 16}, {512, 15, 15}, {557, 16, 14}, {580, 16, 13},
    {603, 17, 13}, {625, 17, 12}, {671, 18, 11}, {705, 19, 10}, {739, 19, 9}, {762, 19, 8},
    {773, 20, 8}, {807, 20, 7}, {830, 20, 6}, {864, 20, 5}, {898, 21, 4}, {932, 21, 3},
    {967, 21, 2}, {989, 21, 1}, {1024, 21, 0}, {1058, 21, -1}, {1080, 21, -2}, {1115, 21, -3},
    {1149, 21, -4}, {1183, 20, -5}, {1217, 20, -6}, {1240, 20, -7}, {1274, 20, -8}, {1285, 19, -8},
    {1308, 19, -9}, {1342, 19, -10}, {1376, 18, -11}, {1422, 17, -12}, {1444, 17, -13}, {1467, 16, -13},
    {1490, 16, -14}, {1536, 15, -15}, {1581, 14, -16}, {1604, 13, -16}, {1627, 13, -17}, {1649, 12, -17},
    {1695, 11, -18}, {1729, 10, -19}, {1763, 9, -19}, {1786, 8, -19}, {1797, 8, -20}, {1831, 7, -20},
    {1854, 6, -20}, {1888, 5, -20}, {1922, 4, -21}, {1956, 3, -21}, {1991, 2, -21}, {2013, 1, -21},
    {2048, 0, -21}, {2083, -1, -21}, {2105, -2, -21}, {2140, -3, -21}, {2174, -4, -21}, {2208, -5, -20},
    {2242, -6, -20}, {2265, -7, -20}, {2299, -8, -20}, {2310, -8, -19}, {2333, -9, -19}, {2367, -10, -19},
    {2401, -11, -18}, {2447, -12, -17}, {2469, -13, -17}, {2492, -13, -16}, {2515, -14, -16}, {2560, -15, -15},
    {2606, -16, -14}, {2629, -16, -13}, {2652, -17, -13}, {2674, -17, -12}, {2720, -18, -11}, {2754, -19, -10},
    {2788, -19, -9}, {2811, -19, -8}, {2822, -20, -8}, {2856, -20, -7}, {2879, -20, -6}, {2913, -20, -5},
    {2947, -21, -4}, {2981, -21, -3}, {3016, -21, -2}, {3038, -21, -1}, {3072, -21, 0}, {3107, -21, 1},
    {3129, -21, 2}, {3164, -21, 3}, {3198, -21, 4}, {3232, -20, 5}, {3266, -20, 6}, {3289, -20, 7},
    {3323, -20, 8}, {3334, -19, 8}, {3357, -19, 9}, {3391, -19, 10}, {3425, -18, 11}, {3471, -17, 12},
    {3493, -17, 13}, {3516, -16, 13}, {3539, -16, 14}, {3584, -15, 15}, {3630, -14, 16}, {3653, -13, 16},
    {3676, -13, 17}, {3698, -12, 17}, {3744, -11, 18}, {3778, -10, 19}, {3812, -9, 19}, {3835, -8, 19},
    {3846, -8, 20}, {3880, -7, 20}, {3903, -6, 20}, {3937, -5, 20}, {3971, -4, 21}, {4005, -3, 21},
    {4040, -2, 21}, {4062, -1, 21}, {4096, 0, 21}, {4130, 1, 21}, {4152, 2, 21}, {4187, 3, 21},
    {4221, 4, 21}, {4255, 5, 20}, {4289, 6, 20}, {4312, 7, 20}, {4346, 8, 20}, {4357, 8, 19},
    {4380, 9, 19}, {4414, 10, 19}, {4448, 11, 18}, {4494, 12, 17}, {4516, 13, 17}, {4539, 13, 16},
    {4562, 14, 16}, {4608, 15, 15}, {4653, 16, 14}, {4676, 16, 13}, {4699, 17, 13}, {4721, 17, 12},
    {4767, 18, 11}, {4801, 19, 10}, {4835, 19, 9}, {4858, 19, 8}, {4869, 20, 8}, {4903, 20, 7},
    {4926, 20, 6}, {4960, 20, 5}, {4994, 21, 4}, {5028, 21, 3}, {5063, 21, 2}, {5085, 21, 1},
    {5120, 21, 0}, {5154, 21, -1}, {5176, 21, -2}, {5211, 21, -3}, {5245, 21, -4}, {5279, 20, -5},
    {5313, 20, -6}, {5336, 20, -7}, {5370, 20, -8}, {5381, 19, -8}, {5404, 19, -9}, {5438, 19, -10},
    {5472, 18, -11}, {5518, 17, -12}, {5540, 17, -13}, {5563, 16, -13}, {5586, 16, -14}, {5632, 15, -15},
    {5677, 14, -16}, {5700, 13, -16}, {5723, 13, -17}, {5745, 12, -17}, {5791, 11, -18}, {5825, 10, -19},
    {5859, 9, -19}, {5882, 8, -19}, {5893, 8, -20}, {5927, 7, -20}, {5950, 6, -20}, {5984, 5, -20},
    {6018, 4, -21}, {6052, 3, -21}, {6087, 2, -21}, {6109, 1, -21}, {6144, 0, -21}, {6179, -1, -21},
    {6201, -2, -21}, {6236, -3, -21}, {6270, -4, -21}, {6304, -5, -20}, {6338, -6, -20}, {6361, -7, -20},
    {6395, -8, -20}, {6406, -8, -19}, {6429, -9, -19}, {6463, -10, -19}, {6497, -11, -18}, {6543, -12, -17},
    {6565, -13, -17}, {6588, -13, -16}, {6611, -14, -16}, {6656, -15, -15}, {6702, -16, -14}, {6725, -16, -13},
    {6748, -17, -13}, {6770, -17, -12}, {6816, -18, -11}, {6850, -19, -10}, {6884, -19, -9}, {6907, -19, -8},
    {6918, -20, -8}, {6952, -20, -7}, {6975, -20, -6}, {7009, -20, -5}, {7043, -21, -4}, {7077, -21, -3},
    {7112, -21, -2}, {7134, -21, -1}, {7168, -21, 0}, {7203, -21, 1}, {7225, -21, 2}, {7260, -21, 3},
    {7294, -21, 4}, {7328, -20, 5}, {7362, -20, 6}, {7385, -20, 7}, {7419, -20, 8}, {7430, -19, 8},
    {7453, -19, 9}, {7487, -19, 10}, {7521, -18, 11}, {7567, -17, 12}, {7589, -17, 13}, {7612, -16, 13},
    {7635, -16, 14}, {7680, -15, 15}, {7726, -14, 16}, {7749, -13, 16}, {7772, -13, 17}, {7794, -12, 17},
    {7840, -11, 18}, {7874, -10, 19}, {7908, -9, 19}, {7931, -8, 19}, {7942, -8, 20}, {7976, -7, 20},
    {7999, -6, 20}, {8033, -5, 20}, {8067, -4, 21}, {8101, -3, 21}, {8136, -2, 21}, {8158, -1, 21},
    {0, 0, 22}, {34, 1, 22}, {56, 2, 22}, {91, 3, 22}, {113, 4, 22}, {147, 5, 22},
    {147, 5, 21}, {182, 6, 21}, {204, 7, 21}, {238, 8, 21}, {273, 9, 20}, {307, 10, 20},
    {341, 11, 19}, {364, 12, 19}, {386, 12, 18}, {409, 13, 18}, {443, 14, 17}, {489, 15, 16},
    {512, 16, 16}, {534, 16, 15}, {580, 17, 14}, {614, 18, 13}, {637, 18, 12}, {659, 19, 12},
    {682, 19, 11}, {716, 20, 10}, {750, 20, 9}, {785, 21, 8}, {819, 21, 7}, {841, 21, 6},
    {876, 21, 5}, {876, 22, 5}, {910, 22, 4}, {932, 22, 3}, {967, 22, 2}, {989, 22, 1},
    {1024, 22, 0}, {1058, 22, -1}, {1080, 22, -2}, {1115, 22, -3}, {1137, 22, -4}, {1171, 22, -5},
    {1171, 21, -5}, {1206, 21, -6}, {1228, 21, -7}, {1262, 21, -8}, {1297, 20, -9}, {1331, 20, -10},
    {1365, 19, -11}, {1388, 19, -12}, {1410, 18, -12}, {1433, 18, -13}, {1467, 17, -14}, {1513, 16, -15},
    {1536, 16, -16}, {1558, 15, -16}, {1604, 14, -17}, {1638, 13, -18}, {1661, 12, -18}, {1683, 12, -19},
    {1706, 11, -19}, {1740, 10, -20}, {1774, 9, -20}, {1809, 8, -21}, {1843, 7, -21}, {1865, 6, -21},
    {1900, 5, -21}, {1900, 5, -22}, {1934, 4, -22}, {1956, 3, -22}, {1991, 2, -22}, {2013, 1, -22},
    {2048, 0, -22}, {2083, -1, -22}, {2105, -2, -22}, {2140, -3, -22}, {2162, -4, -22}, {2196, -5, -22},
    {2196, -5, -21}, {2231, -6, -21}, {2253, -7, -21}, {2287, -8, -21}, {2322, -9, -20}, {2356, -10, -20},
    {2390, -11, -19}, {2413, -12, -19}, {2435, -12, -18}, {2458, -13, -18}, {2492, -14, -17}, {2538, -15, -16},
    {2560, -16, -16}, {2583, -16, -15}, {2629, -17, -14}, {2663, -18, -13}, {2686, -18, -12}, {2708, -19, -12},
    {2731, -19, -11}, {2765, -20, -10}, {2799, -20, -9}, {2834, -21, -8}, {2868, -21, -7}, {2890, -21, -6},
    {2925, -21, -5}, {2925, -22, -5}, {2959, -22, -4}, {2981, -22, -3}, {3016, -22, -2}, {3038, -22, -1},
    {3072, -22, 0}, {3107, -22, 1}, {3129, -22, 2}, {3164, -22, 3}, {3186, -22, 4}, {3220, -22, 5},
    {3220, -21, 5}, {3255, -21, 6}, {3277, -21, 7}, {3311, -21, 8}, {3346, -20, 9}, {3380, -20, 10},
    {3414, -19, 11}, {3437, -19, 12}, {3459, -18, 12}, {3482, -18, 13}, {3516, -17, 14}, {3562, -16, 15},
    {3584, -16, 16}, {3607, -15, 16}, {3653, -14, 17}, {3687, -13, 18}, {3710, -12, 18}, {3732, -12, 19},
    {3755, -11, 19}, {3789, -10, 20}, {3823, -9, 20}, {3858, -8, 21}, {3892, -7, 21}, {3914, -6, 21},
    {3949, -5, 21}, {3949, -5, 22}, {3983, -4, 22}, {4005, -3, 22}, {4040, -2, 22}, {4062, -1, 22},
    {4096, 0, 22}, {4130, 1, 22}, {4152, 2, 22}, {4187, 3, 22}, {4209, 4, 22}, {4243, 5, 22},
    {4243, 5, 21}, {4278, 6, 21}, {4300, 7, 21}, {4334, 8, 21}, {4369, 9, 20}, {4403, 10, 20},
    {4437, 11, 19}, {4460, 12, 19}, {4482, 12, 18}, {4505, 13, 18}, {4539, 14, 17}, {4585, 15, 16},
    {4608, 16, 16}, {4630, 16, 15}, {4676, 17, 14}, {4710, 18, 13}, {4733, 18, 12}, {4755, 19, 12},
    {4778, 19, 11}, {4812, 20, 10}, {4846, 20, 9}, {4881, 21, 8}, {4915, 21, 7}, {4937, 21, 6},
    {4972, 21, 5}, {4972, 22, 5}, {5006, 22, 4}, {5028, 22, 3}, {5063, 22, 2}, {5085, 22, 1},
    {5120, 22, 0}, {5154, 22, -1}, {5176, 22, -2}, {5211, 22, -3}, {5233, 22, -4}, {5267, 22, -5},
    {5267, 21, -5}, {5302, 21, -6}, {5324, 21, -7}, {5358, 21, -8}, {5393, 20, -9}, {5427, 20, -10},
    {5461, 19, -11}, {5484, 19, -12}, {5506, 18, -12}, {5529, 18, -13}, {5563, 17, -14}, {5609, 16, -15},
    {5632, 16, -16}, {5654, 15, -16}, {5700, 14, -17}, {5734, 13, -18}, {5757, 12, -18}, {5779, 12, -19},
    {5802, 11, -19}, {5836, 10, -20}, {5870, 9, -20}, {5905, 8, -21}, {5939, 7, -21}, {5961, 6, -21},
    {5996, 5, -21}, {5996, 5, -22}, {6030, 4, -22}, {6052, 3, -22}, {6087, 2, -22}, {6109, 1, -22},
    {6144, 0, -22}, {6179, -1, -22}, {6201, -2, -22}, {6236, -3, -22}, {6258, -4, -22}, {6292, -5, -22},
    {6292, -5, -21}, {6327, -6, -21}, {6349, -7, -21}, {6383, -8, -21}, {6418, -9, -20}, {6452, -10, -20},
    {6486, -11, -19}, {6509, -12, -19}, {6531, -12, -18}, {6554, -13, -18}, {6588, -14, -17}, {6634, -15, -16},
    {6656, -16, -16}, {6679, -16, -15}, {6725, -17, -14}, {6759, -18, -13}, {6782, -18, -12}, {6804, -19, -12},
    {6827, -19, -11}, {6861, -20, -10}, {6895, -20, -9}, {6930, -21, -8}, {6964, -21, -7}, {6986, -21, -6},
    {7021, -21, -5}, {7021, -22, -5}, {7055, -22, -4}, {7077, -22, -3}, {7112, -22, -2}, {7134, -22, -1},
    {7168, -22, 0}, {7203, -22, 1}, {7225, -22, 2}, {7260, -22, 3}, {7282, -22, 4}, {7316, -22, 5},
    {7316, -21, 5}, {7351, -21, 6}, {7373, -21, 7}, {7407, -21, 8}, {7442, -20, 9}, {7476, -20, 10},
    {7510, -19, 11}, {7533, -19, 12}, {7555, -18, 12}, {7578, -18, 13}, {7612, -17, 14}, {7658, -16, 15},
    {7680, -16, 16}, {7703, -15, 16}, {7749, -14, 17}, {7783, -13, 18}, {7806, -12, 18}, {7828, -12, 19},
    {7851, -11, 19}, {7885, -10, 20}, {7919, -9, 20}, {7954, -8, 21}, {7988, -7, 21}, {8010, -6, 21},
    {8045, -5, 21}, {8045, -5, 22}, {8079, -4, 22}, {8101, -3, 22}, {8136, -2, 22}, {8158, -1, 22},
    {0, 0, 23}, {22, 1, 23}, {56, 2, 23}, {79, 3, 23}, {113, 4, 23}, {136, 5, 23},
    {170, 6, 22}, {204, 7, 22}, {227, 8, 22}, {261, 9, 21}, {284, 10, 21}, {329, 11, 20},
    {352, 12, 20}, {386, 13, 19}, {432, 14, 18}, {455, 15, 18}, {466, 15, 17}, {489, 16, 17},
    {534, 17, 16}, {557, 17, 15}, {568, 18, 15}, {591, 18, 14}, {637, 19, 13}, {671, 20, 12},
    {694, 20, 11}, {739, 21, 10}, {762, 21, 9}, {796, 22, 8}, {819, 22, 7}, {853, 22, 6},
    {887, 23, 5}, {910, 23, 4}, {944, 23, 3}, {967, 23, 2}, {1001, 23, 1}, {1024, 23, 0},
    {1046, 23, -1}, {1080, 23, -2}, {1103, 23, -3}, {1137, 23, -4}, {1160, 23, -5}, {1194, 22, -6},
    {1228, 22, -7}, {1251, 22, -8}, {1285, 21, -9}, {1308, 21, -10}, {1353, 20, -11}, {1376, 20, -12},
    {1410, 19, -13}, {1456, 18, -14}, {1479, 18, -15}, {1490, 17, -15}, {1513, 17, -16}, {1558, 16, -17},
    {1581, 15, -17}, {1592, 15, -18}, {1615, 14, -18}, {1661, 13, -19}, {1695, 12, -20}, {1718, 11, -20},
    {1763, 10, -21}, {1786, 9, -21}, {1820, 8, -22}, {1843, 7, -22}, {1877, 6, -22}, {1911, 5, -23},
    {1934, 4, -23}, {1968, 3, -23}, {1991, 2, -23}, {2025, 1, -23}, {2048, 0, -23}, {2071, -1, -23},
    {2105, -2, -23}, {2128, -3, -23}, {2162, -4, -23}, {2185, -5, -23}, {2219, -6, -22}, {2253, -7, -22},
    {2276, -8, -22}, {2310, -9, -21}, {2333, -10, -21}, {2378, -11, -20}, {2401, -12, -20}, {2435, -13, -19},
    {2481, -14, -18}, {2504, -15, -18}, {2515, -15, -17}, {2538, -16, -17}, {2583, -17, -16}, {2606, -17, -15},
    {2617, -18, -15}, {2640, -18, -14}, {2686, -19, -13}, {2720, -20, -12}, {2743, -20, -11}, {2788, -21, -10},
    {2811, -21, -9}, {2845, -22, -8}, {2868, -22, -7}, {2902, -22, -6}, {2936, -23, -5}, {2959, -23, -4},
    {2993, -23, -3}, {3016, -23, -2}, {3050, -23, -1}, {3072, -23, 0}, {3095, -23, 1}, {3129, -23, 2},
    {3152, -23, 3}, {3186, -23, 4}, {3209, -23, 5}, {3243, -22, 6}, {3277, -22, 7}, {3300, -22, 8},
    {3334, -21, 9}, {3357, -21, 10}, {3402, -20, 11}, {3425, -20, 12}, {3459, -19, 13}, {3505, -18, 14},
    {3528, -18, 15}, {3539, -17, 15}, {3562, -17, 16}, {3607, -16, 17}, {3630, -15, 17}, {3641, -15, 18},
    {3664, -14, 18}, {3710, -13, 19}, {3744, -12, 20}, {3767, -11, 20}, {3812, -10, 21}, {3835, -9, 21},
    {3869, -8, 22}, {3892, -7, 22}, {3926, -6, 22}, {3960, -5, 23}, {3983, -4, 23}, {4017, -3, 23},
    {4040, -2, 23}, {4074, -1, 23}, {4096, 0, 23}, {4118, 1, 23}, {4152, 2, 23}, {4175, 3, 23},
    {4209, 4, 23}, {4232, 5, 23}, {4266, 6, 22}, {4300, 7, 22}, {4323, 8, 22}, {4357, 9, 21},
    {4380, 10, 21}, {4425, 11, 20}, {4448, 12, 20}, {4482, 13, 19}, {4528, 14, 18}, {4551, 15, 18},
    {4562, 15, 17}, {4585, 16, 17}, {4630, 17, 16}, {4653, 17, 15}, {4664, 18, 15}, {4687, 18, 14},
    {4733, 19, 13}, {4767, 20, 12}, {4790, 20, 11}, {4835, 21, 10}, {4858, 21, 9}, {4892, 22, 8},
    {4915, 22, 7}, {4949, 22, 6}, {4983, 23, 5}, {5006, 23, 4}, {5040, 23, 3}, {5063, 23, 2},
    {5097, 23, 1}, {5120, 23, 0}, {5142, 23, -1}, {5176, 23, -2}, {5199, 23, -3}, {5233, 23, -4},
    {5256, 23, -5}, {5290, 22, -6}, {5324, 22, -7}, {5347, 22, -8}, {5381, 21, -9}, {5404, 21, -10},
    {5449, 20, -11}, {5472, 20, -12}, {5506, 19, -13}, {5552, 18, -14}, {5575, 18, -15}, {5586, 17, -15},
    {5609, 17, -16}, {5654, 16, -17}, {5677, 15, -17}, {5688, 15, -18}, {5711, 14, -18}, {5757, 13, -19},
    {5791, 12, -20}, {5814, 11, -20}, {5859, 10, -21}, {5882, 9, -21}, {5916, 8, -22}, {5939, 7, -22},
    {5973, 6, -22}, {6007, 5, -23}, {6030, 4, -23}, {6064, 3, -23}, {6087, 2, -23}, {6121, 1, -23},
    {6144, 0, -23}, {6167, -1, -23}, {6201, -2, -23}, {6224, -3, -23}, {6258, -4, -23}, {6281, -5, -23},
    {6315, -6, -22}, {6349, -7, -22}, {6372, -8, -22}, {6406, -9, -21}, {6429, -10, -21}, {6474, -11, -20},
    {6497, -12, -20}, {6531, -13, -19}, {6577, -14, -18}, {6600, -15, -18}, {6611, -15, -17}, {6634, -16, -17},
    {6679, -17, -16}, {6702, -17, -15}, {6713, -18, -15}, {6736, -18, -14}, {6782, -19, -13}, {6816, -20, -12},
    {6839, -20, -11}, {6884, -21, -10}, {6907, -21, -9}, {6941, -22, -8}, {6964, -22, -7}, {6998, -22, -6},
    {7032, -23, -5}, {7055, -23, -4}, {7089, -23, -3}, {7112, -23, -2}, {7146, -23, -1}, {7168, -23, 0},
    {7191, -23, 1}, {7225, -23, 2}, {7248, -23, 3}, {7282, -23, 4}, {7305, -23, 5}, {7339, -22, 6},
    {7373, -22, 7}, {7396, -22, 8}, {7430, -21, 9}, {7453, -21, 10}, {7498, -20, 11}, {7521, -20, 12},
    {7555, -19, 13}, {7601, -18, 14}, {7624, -18, 15}, {7635, -17, 15}, {7658, -17, 16}, {7703, -16, 17},
    {7726, -15, 17}, {7737, -15, 18}, {7760, -14, 18}, {7806, -13, 19}, {7840, -12, 20}, {7863, -11, 20},
    {7908, -10, 21}, {7931, -9, 21}, {7965, -8, 22}, {7988, -7, 22}, {8022, -6, 22}, {8056, -5, 23},
    {8079, -4, 23}, {8113, -3, 23}, {8136, -2, 23}, {8170, -1, 23}, {0, 0, 24}, {22, 1, 24},
    {56, 2, 24}, {79, 3, 24}, {102, 4, 24}, {136, 5, 24}, {170, 6, 23}, {193, 7, 23},
    {216, 8, 23}, {250, 9, 22}, {273, 10, 22}, {307, 11, 22}, {318, 11, 21}, {341, 12, 21},
    {375, 13, 20}, {398, 14, 20}, {409, 14, 19}, {432, 15, 19}, {477, 16, 18}, {512, 17, 17},
    {546, 18, 16}, {591, 19, 15}, {614, 19, 14}, {625, 20, 14}, {648, 20, 13}, {682, 21, 12},
    {705, 21, 11}, {716, 22, 11}, {750, 22, 10}, {773, 22, 9}, {807, 23, 8}, {830, 23, 7},
    {853, 23, 6}, {887, 24, 5}, {921, 24, 4}, {944, 24, 3}, {967, 24, 2}, {1001, 24, 1},
    {1024, 24, 0}, {1046, 24, -1}, {1080, 24, -2}, {1103, 24, -3}, {1126, 24, -4}, {1160, 24, -5},
    {1194, 23, -6}, {1217, 23, -7}, {1240, 23, -8}, {1274, 22, -9}, {1297, 22, -10}, {1331, 22, -11},
    {1342, 21, -11}, {1365, 21, -12}, {1399, 20, -13}, {1422, 20, -14}, {1433, 19, -14}, {1456, 19, -15},
    {1501, 18, -16}, {1536, 17, -17}, {1570, 16, -18}, {1615, 15, -19}, {1638, 14, -19}, {1649, 14, -20},
    {1672, 13, -20}, {1706, 12, -21}, {1729, 11, -21}, {1740, 11, -22}, {1774, 10, -22}, {1797, 9, -22},
    {1831, 8, -23}, {1854, 7, -23}, {1877, 6, -23}, {1911, 5, -24}, {1945, 4, -24}, {1968, 3, -24},
    {1991, 2, -24}, {2025, 1, -24}, {2048, 0, -24}, {2071, -1, -24}, {2105, -2, -24}, {2128, -3, -24},
    {2151, -4, -24}, {2185, -5, -24}, {2219, -6, -23}, {2242, -7, -23}, {2265, -8, -23}, {2299, -9, -22},
    {2322, -10, -22}, {2356, -11, -22}, {2367, -11, -21}, {2390, -12, -21}, {2424, -13, -20}, {2447, -14, -20},
    {2458, -14, -19}, {2481, -15, -19}, {2526, -16, -18}, {2560, -17, -17}, {2595, -18, -16}, {2640, -19, -15},
    {2663, -19, -14}, {2674, -20, -14}, {2697, -20, -13}, {2731, -21, -12}, {2754, -21, -11}, {2765, -22, -11},
    {2799, -22, -10}, {2822, -22, -9}, {2856, -23, -8}, {2879, -23, -7}, {2902, -23, -6}, {2936, -24, -5},
    {2970, -24, -4}, {2993, -24, -3}, {3016, -24, -2}, {3050, -24, -1}, {3072, -24, 0}, {3095, -24, 1},
    {3129, -24, 2}, {3152, -24, 3}, {3175, -24, 4}, {3209, -24, 5}, {3243, -23, 6}, {3266, -23, 7},
    {3289, -23, 8}, {3323, -22, 9}, {3346, -22, 10}, {3380, -22, 11}, {3391, -21, 11}, {3414, -21, 12},
    {3448, -20, 13}, {3471, -20, 14}, {3482, -19, 14}, {3505, -19, 15}, {3550, -18, 16}, {3584, -17, 17},
    {3619, -16, 18}, {3664, -15, 19}, {3687, -14, 19}, {3698, -14, 20}, {3721, -13, 20}, {3755, -12, 21},
    {3778, -11, 21}, {3789, -11, 22}, {3823, -10, 22}, {3846, -9, 22}, {3880, -8, 23}, {3903, -7, 23},
    {3926, -6, 23}, {3960, -5, 24}, {3994, -4, 24}, {4017, -3, 24}, {4040, -2, 24}, {4074, -1, 24},
    {4096, 0, 24}, {4118, 1, 24}, {4152, 2, 24}, {4175, 3, 24}, {4198, 4, 24}, {4232, 5, 24},
    {4266, 6, 23}, {4289, 7, 23}, {4312, 8, 23}, {4346, 9, 22}, {4369, 10, 22}, {4403, 11, 22},
    {4414, 11, 21}, {4437, 12, 21}, {4471, 13, 20}, {4494, 14, 20}, {4505, 14, 19}, {4528, 15, 19},
    {4573, 16, 18}, {4608, 17, 17}, {4642, 18, 16}, {4687, 19, 15}, {4710, 19, 14}, {4721, 20, 14},
    {4744, 20, 13}, {4778, 21, 12}, {4801, 21, 11}, {4812, 22, 11}, {4846, 22, 10}, {4869, 22, 9},
    {4903, 23, 8}, {4926, 23, 7}, {4949, 23, 6}, {4983, 24, 5}, {5017, 24, 4}, {5040, 24, 3},
    {5063, 24, 2}, {5097, 24, 1}, {5120, 24, 0}, {5142, 24, -1}, {5176, 24, -2}, {5199, 24, -3},
    {5222, 24, -4}, {5256, 24, -5}, {5290, 23, -6}, {5313, 23, -7}, {5336, 23, -8}, {5370, 22, -9},
    {5393, 22, -10}, {5427, 22, -11}, {5438, 21, -11}, {5461, 21, -12}, {5495, 20, -13}, {5518, 20, -14},
    {5529, 19, -14}, {5552, 19, -15}, {5597, 18, -16}, {5632, 17, -17}, {5666, 16, -18}, {5711, 15, -19},
    {5734, 14, -19}, {5745, 14, -20}, {5768, 13, -20}, {5802, 12, -21}, {5825, 11, -21}, {5836, 11, -22},
    {5870, 10, -22}, {5893, 9, -22}, {5927, 8, -23}, {5950, 7, -23}, {5973, 6, -23}, {6007, 5, -24},
    {6041, 4, -24}, {6064, 3, -24}, {6087, 2, -24}, {6121, 1, -24}, {6144, 0, -24}, {6167, -1, -24},
    {6201, -2, -24}, {6224, -3, -24}, {6247, -4, -24}, {6281, -5, -24}, {6315, -6, -23}, {6338, -7, -23},
    {6361, -8, -23}, {6395, -9, -22}, {6418, -10, -22}, {6452, -11, -22}, {6463, -11, -21}, {6486, -12, -21},
    {6520, -13, -20}, {6543, -14, -20}, {6554, -14, -19}, {6577, -15, -19}, {6622, -16, -18}, {6656, -17, -17},
    {6691, -18, -16}, {6736, -19, -15}, {6759, -19, -14}, {6770, -20, -14}, {6793, -20, -13}, {6827, -21, -12},
    {6850, -21, -11}, {6861, -22, -11}, {6895, -22, -10}, {6918, -22, -9}, {6952, -23, -8}, {6975, -23, -7},
    {6998, -23, -6}, {7032, -24, -5}, {7066, -24, -4}, {7089, -24, -3}, {7112, -24, -2}, {7146, -24, -1},
    {7168, -24, 0}, {7191, -24, 1}, {7225, -24, 2}, {7248, -24, 3}, {7271, -24, 4}, {7305, -24, 5},
    {7339, -23, 6}, {7362, -23, 7}, {7385, -23, 8}, {7419, -22, 9}, {7442, -22, 10}, {7476, -22, 11},
    {7487, -21, 11}, {7510, -21, 12}, {7544, -20, 13}, {7567, -20, 14}, {7578, -19, 14}, {7601, -19, 15},
    {7646, -18, 16}, {7680, -17, 17}, {7715, -16, 18}, {7760, -15, 19}, {7783, -14, 19}, {7794, -14, 20},
    {7817, -13, 20}, {7851, -12, 21}, {7874, -11, 21}, {7885, -11, 22}, {7919, -10, 22}, {7942, -9, 22},
    {7976, -8, 23}, {7999, -7, 23}, {8022, -6, 23}, {8056, -5, 24}, {8090, -4, 24}, {8113, -3, 24},
    {8136, -2, 24}, {8170, -1, 24}, {0, 0, 25}, {22, 1, 25}, {56, 2, 25}, {79, 3, 25},
    {102, 4, 25}, {125, 5, 25}, {159, 6, 24}, {182, 7, 24}, {204, 8, 24}, {238, 9, 23},
    {261, 10, 23}, {295, 11, 23}, {329, 12, 22}, {352, 13, 22}, {364, 13, 21}, {386, 14, 21},
    {420, 15, 20}, {443, 16, 20}, {455, 16, 19}, {477, 17, 19}, {489, 17, 18}, {512, 18, 18},
    {534, 18, 17}, {546, 19, 17}, {568, 19, 16}, {580, 20, 16}, {603, 20, 15}, {637, 21, 14},
    {659, 21, 13}, {671, 22, 13}, {694, 22, 12}, {728, 23, 11}, {762, 23, 10}, {785, 23, 9},
    {819, 24, 8}, {841, 24, 7}, {864, 24, 6}, {898, 25, 5}, {921, 25, 4}, {944, 25, 3},
    {967, 25, 2}, {1001, 25, 1}, {1024, 25, 0}, {1046, 25, -1}, {1080, 25, -2}, {1103, 25, -3},
    {1126, 25, -4}, {1149, 25, -5}, {1183, 24, -6}, {1206, 24, -7}, {1228, 24, -8}, {1262, 23, -9},
    {1285, 23, -10}, {1319, 23, -11}, {1353, 22, -12}, {1376, 22, -13}, {1388, 21, -13}, {1410, 21, -14},
    {1444, 20, -15}, {1467, 20, -16}, {1479, 19, -16}, {1501, 19, -17}, {1513, 18, -17}, {1536, 18, -18},
    {1558, 17, -18}, {1570, 17, -19}, {1592, 16, -19}, {1604, 16, -20}, {1627, 15, -20}, {1661, 14, -21},
    {1683, 13, -21}, {1695, 13, -22}, {1718, 12, -22}, {1752, 11, -23}, {1786, 10, -23}, {1809, 9, -23},
    {1843, 8, -24}, {1865, 7, -24}, {1888, 6, -24}, {1922, 5, -25}, {1945, 4, -25}, {1968, 3, -25},
    {1991, 2, -25}, {2025, 1, -25}, {2048, 0, -25}, {2071, -1, -25}, {2105, -2, -25}, {2128, -3, -25},
    {2151, -4, -25}, {2174, -5, -25}, {2208, -6, -24}, {2231, -7, -24}, {2253, -8, -24}, {2287, -9, -23},
    {2310, -10, -23}, {2344, -11, -23}, {2378, -12, -22}, {2401, -13, -22}, {2413, -13, -21}, {2435, -14, -21},
    {2469, -15, -20}, {2492, -16, -20}, {2504, -16, -19}, {2526, -17, -19}, {2538, -17, -18}, {2560, -18, -18},
    {2583, -18, -17}, {2595, -19, -17}, {2617, -19, -16}, {2629, -20, -16}, {2652, -20, -15}, {2686, -21, -14},
    {2708, -21, -13}, {2720, -22, -13}, {2743, -22, -12}, {2777, -23, -11}, {2811, -23, -10}, {2834, -23, -9},
    {2868, -24, -8}, {2890, -24, -7}, {2913, -24, -6}, {2947, -25, -5}, {2970, -25, -4}, {2993, -25, -3},
    {3016, -25, -2}, {3050, -25, -1}, {3072, -25, 0}, {3095, -25, 1}, {3129, -25, 2}, {3152, -25, 3},
    {3175, -25, 4}, {3198, -25, 5}, {3232, -24, 6}, {3255, -24, 7}, {3277, -24, 8}, {3311, -23, 9},
    {3334, -23, 10}, {3368, -23, 11}, {3402, -22, 12}, {3425, -22, 13}, {3437, -21, 13}, {3459, -21, 14},
    {3493, -20, 15}, {3516, -20, 16}, {3528, -19, 16}, {3550, -19, 17}, {3562, -18, 17}, {3584, -18, 18},
    {3607, -17, 18}, {3619, -17, 19}, {3641, -16, 19}, {3653, -16, 20}, {3676, -15, 20}, {3710, -14, 21},
    {3732, -13, 21}, {3744, -13, 22}, {3767, -12, 22}, {3801, -11, 23}, {3835, -10, 23}, {3858, -9, 23},
    {3892, -8, 24}, {3914, -7, 24}, {3937, -6, 24}, {3971, -5, 25}, {3994, -4, 25}, {4017, -3, 25},
    {4040, -2, 25}, {4074, -1, 25}, {4096, 0, 25}, {4118, 1, 25}, {4152, 2, 25}, {4175, 3, 25},
    {4198, 4, 25}, {4221, 5, 25}, {4255, 6, 24}, {4278, 7, 24}, {4300, 8, 24}, {4334, 9, 23},
    {4357, 10, 23}, {4391, 11, 23}, {4425, 12, 22}, {4448, 13, 22}, {4460, 13, 21}, {4482, 14, 21},
    {4516, 15, 20}, {4539, 16, 20}, {4551, 16, 19}, {4573, 17, 19}, {4585, 17, 18}, {4608, 18, 18},
    {4630, 18, 17}, {4642, 19, 17}, {4664, 19, 16}, {4676, 20, 16}, {4699, 20, 15}, {4733, 21, 14},
    {4755, 21, 13}, {4767, 22, 13}, {4790, 22, 12}, {4824, 23, 11}, {4858, 23, 10}, {4881, 23, 9},
    {4915, 24, 8}, {4937, 24, 7}, {4960, 24, 6}, {4994, 25, 5}, {5017, 25, 4}, {5040, 25, 3},
    {5063, 25, 2}, {5097, 25, 1}, {5120, 25, 0}, {5142, 25, -1}, {5176, 25, -2}, {5199, 25, -3},
    {5222, 25, -4}, {5245, 25, -5}, {5279, 24, -6}, {5302, 24, -7}, {5324, 24, -8}, {5358, 23, -9},
    {5381, 23, -10}, {5415, 23, -11}, {5449, 22, -12}, {5472, 22, -13}, {5484, 21, -13}, {5506, 21, -14},
    {5540, 20, -15}, {5563, 20, -16}, {5575, 19, -16}, {5597, 19, -17}, {5609, 18, -17}, {5632, 18, -18},
    {5654, 17, -18}, {5666, 17, -19}, {5688, 16, -19}, {5700, 16, -20}, {5723, 15, -20}, {5757, 14, -21},
    {5779, 13, -21}, {5791, 13, -22}, {5814, 12, -22}, {5848, 11, -23}, {5882, 10, -23}, {5905, 9, -23},
    {5939, 8, -24}, {5961, 7, -24}, {5984, 6, -24}, {6018, 5, -25}, {6041, 4, -25}, {6064, 3, -25},
    {6087, 2, -25}, {6121, 1, -25}, {6144, 0, -25}, {6167, -1, -25}, {6201, -2, -25}, {6224, -3, -25},
    {6247, -4, -25}, {6270, -5, -25}, {6304, -6, -24}, {6327, -7, -24}, {6349, -8, -24}, {6383, -9, -23},
    {6406, -10, -23}, {6440, -11, -23}, {6474, -12, -22}, {6497, -13, -22}, {6509, -13, -21}, {6531, -14, -21},
    {6565, -15, -20}, {6588, -16, -20}, {6600, -16, -19}, {6622, -17, -19}, {6634, -17, -18}, {6656, -18, -18},
    {6679, -18, -17}, {6691, -19, -17}, {6713, -19, -16}, {6725, -20, -16}, {6748, -20, -15}, {6782, -21, -14},
    {6804, -21, -13}, {6816, -22, -13}, {6839, -22, -12}, {6873, -23, -11}, {6907, -23, -10}, {6930, -23, -9},
    {6964, -24, -8}, {6986, -24, -7}, {7009, -24, -6}, {7043, -25, -5}, {7066, -25, -4}, {7089, -25, -3},
    {7112, -25, -2}, {7146, -25, -1}, {7168, -25, 0}, {7191, -25, 1}, {7225, -25, 2}, {7248, -25, 3},
    {7271, -25, 4}, {7294, -25, 5}, {7328, -24, 6}, {7351, -24, 7}, {7373, -24, 8}, {7407, -23, 9},
    {7430, -23, 10}, {7464, -23, 11}, {7498, -22, 12}, {7521, -22, 13}, {7533, -21, 13}, {7555, -21, 14},
    {7589, -20, 15}, {7612, -20, 16}, {7624, -19, 16}, {7646, -19, 17}, {7658, -18, 17}, {7680, -18, 18},
    {7703, -17, 18}, {7715, -17, 19}, {7737, -16, 19}, {7749, -16, 20}, {7772, -15, 20}, {7806, -14, 21},
    {7828, -13, 21}, {7840, -13, 22}, {7863, -12, 22}, {7897, -11, 23}, {7931, -10, 23}, {7954, -9, 23},
    {7988, -8, 24}, {8010, -7, 24}, {8033, -6, 24}, {8067, -5, 25}, {8090, -4, 25}, {8113, -3, 25},
    {8136, -2, 25}, {8170, -1, 25}, {0, 0, 26}, {22, 1, 26}, {45, 2, 26}, {79, 3, 26},
    {102, 4, 26}, {125, 5, 26}, {147, 6, 25}, {182, 7, 25}, {204, 8, 25}, {238, 9, 24},
    {261, 10, 24}, {284, 11, 24}, {318, 12, 23}, {329, 13, 23}, {364, 14, 22}, {409, 15, 21},
    {420, 16, 21}, {455, 17, 20}, {489, 18, 19}, {534, 19, 18}, {568, 20, 17}, {603, 21, 16},
    {614, 21, 15}, {659, 22, 14}, {694, 23, 13}, {705, 23, 12}, {739, 24, 11}, {762, 24, 10},
    {785, 24, 9}, {819, 25, 8}, {841, 25, 7}, {876, 25, 6}, {898, 26, 5}, {921, 26, 4},
    {944, 26, 3}, {978, 26, 2}, {1001, 26, 1}, {1024, 26, 0}, {1046, 26, -1}, {1069, 26, -2},
    {1103, 26, -3}, {1126, 26, -4}, {1149, 26, -5}, {1171, 25, -6}, {1206, 25, -7}, {1228, 25, -8},
    {1262, 24, -9}, {1285, 24, -10}, {1308, 24, -11}, {1342, 23, -12}, {1353, 23, -13}, {1388, 22, -14},
    {1433, 21, -15}, {1444, 21, -16}, {1479, 20, -17}, {1513, 19, -18}, {1558, 18, -19}, {1592, 17, -20},
    {1627, 16, -21}, {1638, 15, -21}, {1683, 14, -22}, {1718, 13, -23}, {1729, 12, -23}, {1763, 11, -24},
    {1786, 10, -24}, {1809, 9, -24}, {1843, 8, -25}, {1865, 7, -25}, {1900, 6, -25}, {1922, 5, -26},
    {1945, 4, -26}, {1968, 3, -26}, {2002, 2, -26}, {2025, 1, -26}, {2048, 0, -26}, {2071, -1, -26},
    {2094, -2, -26}, {2128, -3, -26}, {2151, -4, -26}, {2174, -5, -26}, {2196, -6, -25}, {2231, -7, -25},
    {2253, -8, -25}, {2287, -9, -24}, {2310, -10, -24}, {2333, -11, -24}, {2367, -12, -23}, {2378, -13, -23},
    {2413, -14, -22}, {2458, -15, -21}, {2469, -16, -21}, {2504, -17, -20}, {2538, -18, -19}, {2583, -19, -18},
    {2617, -20, -17}, {2652, -21, -16}, {2663, -21, -15}, {2708, -22, -14}, {2743, -23, -13}, {2754, -23, -12},
    {2788, -24, -11}, {2811, -24, -10}, {2834, -24, -9}, {2868, -25, -8}, {2890, -25, -7}, {2925, -25, -6},
    {2947, -26, -5}, {2970, -26, -4}, {2993, -26, -3}, {3027, -26, -2}, {3050, -26, -1}, {3072, -26, 0},
    {3095, -26, 1}, {3118, -26, 2}, {3152, -26, 3}, {3175, -26, 4}, {3198, -26, 5}, {3220, -25, 6},
    {3255, -25, 7}, {3277, -25, 8}, {3311, -24, 9}, {3334, -24, 10}, {3357, -24, 11}, {3391, -23, 12},
    {3402, -23, 13}, {3437, -22, 14}, {3482, -21, 15}, {3493, -21, 16}, {3528, -20, 17}, {3562, -19, 18},
    {3607, -18, 19}, {3641, -17, 20}, {3676, -16, 21}, {3687, -15, 21}, {3732, -14, 22}, {3767, -13, 23},
    {3778, -12, 23}, {3812, -11, 24}, {3835, -10, 24}, {3858, -9, 24}, {3892, -8, 25}, {3914, -7, 25},
    {3949, -6, 25}, {3971, -5, 26}, {3994, -4, 26}, {4017, -3, 26}, {4051, -2, 26}, {4074, -1, 26},
    {4096, 0, 26}, {4118, 1, 26}, {4141, 2, 26}, {4175, 3, 26}, {4198, 4, 26}, {4221, 5, 26},
    {4243, 6, 25}, {4278, 7, 25}, {4300, 8, 25}, {4334, 9, 24}, {4357, 10, 24}, {4380, 11, 24},
    {4414, 12, 23}, {4425, 13, 23}, {4460, 14, 22}, {4505, 15, 21}, {4516, 16, 21}, {4551, 17, 20},
    {4585, 18, 19}, {4630, 19, 18}, {4664, 20, 17}, {4699, 21, 16}, {4710, 21, 15}, {4755, 22, 14},
    {4790, 23, 13}, {4801, 23, 12}, {4835, 24, 11}, {4858, 24, 10}, {4881, 24, 9}, {4915, 25, 8},
    {4937, 25, 7}, {4972, 25, 6}, {4994, 26, 5}, {5017, 26, 4}, {5040, 26, 3}, {5074, 26, 2},
    {5097, 26, 1}, {5120, 26, 0}, {5142, 26, -1}, {5165, 26, -2}, {5199, 26, -3}, {5222, 26, -4},
    {5245, 26, -5}, {5267, 25, -6}, {5302, 25, -7}, {5324, 25, -8}, {5358, 24, -9}, {5381, 24, -10},
    {5404, 24, -11}, {5438, 23, -12}, {5449, 23, -13}, {5484, 22, -14}, {5529, 21, -15}, {5540, 21, -16},
    {5575, 20, -17}, {5609, 19, -18}, {5654, 18, -19}, {5688, 17, -20}, {5723, 16, -21}, {5734, 15, -21},
    {5779, 14, -22}, {5814, 13, -23}, {5825, 12, -23}, {5859, 11, -24}, {5882, 10, -24}, {5905, 9, -24},
    {5939, 8, -25}, {5961, 7, -25}, {5996, 6, -25}, {6018, 5, -26}, {6041, 4, -26}, {6064, 3, -26},
    {6098, 2, -26}, {6121, 1, -26}, {6144, 0, -26}, {6167, -1, -26}, {6190, -2, -26}, {6224, -3, -26},
    {6247, -4, -26}, {6270, -5, -26}, {6292, -6, -25}, {6327, -7, -25}, {6349, -8, -25}, {6383, -9, -24},
    {6406, -10, -24}, {6429, -11, -24}, {6463, -12, -23}, {6474, -13, -23}, {6509, -14, -22}, {6554, -15, -21},
    {6565, -16, -21}, {6600, -17, -20}, {6634, -18, -19}, {6679, -19, -18}, {6713, -20, -17}, {6748, -21, -16},
    {6759, -21, -15}, {6804, -22, -14}, {6839, -23, -13}, {6850, -23, -12}, {6884, -24, -11}, {6907, -24, -10},
    {6930, -24, -9}, {6964, -25, -8}, {6986, -25, -7}, {7021, -25, -6}, {7043, -26, -5}, {7066, -26, -4},
    {7089, -26, -3}, {7123, -26, -2}, {7146, -26, -1}, {7168, -26, 0}, {7191, -26, 1}, {7214, -26, 2},
    {7248, -26, 3}, {7271, -26, 4}, {7294, -26, 5}, {7316, -25, 6}, {7351, -25, 7}, {7373, -25, 8},
    {7407, -24, 9}, {7430, -24, 10}, {7453, -24, 11}, {7487, -23, 12}, {7498, -23, 13}, {7533, -22, 14},
    {7578, -21, 15}, {7589, -21, 16}, {7624, -20, 17}, {7658, -19, 18}, {7703, -18, 19}, {7737, -17, 20},
    {7772, -16, 21}, {7783, -15, 21}, {7828, -14, 22}, {7863, -13, 23}, {7874, -12, 23}, {7908, -11, 24},
    {7931, -10, 24}, {7954, -9, 24}, {7988, -8, 25}, {8010, -7, 25}, {8045, -6, 25}, {8067, -5, 26},
    {8090, -4, 26}, {8113, -3, 26}, {8147, -2, 26}, {8170, -1, 26}, {0, 0, 27}, {22, 1, 27},
    {45, 2, 27}, {68, 3, 27}, {91, 4, 27}, {113, 5, 27}, {147, 6, 26}, {170, 7, 26},
    {193, 8, 26}, {216, 9, 26}, {227, 9, 25}, {250, 10, 25}, {273, 11, 25}, {307, 12, 24},
    {318, 13, 24}, {352, 14, 23}, {375, 15, 23}, {386, 15, 22}, {409, 16, 22}, {443, 17, 21},
    {477, 18, 20}, {500, 19, 20}, {512, 19, 19}, {523, 20, 19}, {546, 20, 18}, {580, 21, 17},
    {614, 22, 16}, {637, 22, 15}, {648, 23, 15}, {671, 23, 14}, {705, 24, 13}, {716, 24, 12},
    {750, 25, 11}, {773, 25, 10}, {796, 25, 9}, {807, 26, 9}, {830, 26, 8}, {853, 26, 7},
    {876, 26, 6}, {910, 27, 5}, {932, 27, 4}, {955, 27, 3}, {978, 27, 2}, {1001, 27, 1},
    {1024, 27, 0}, {1046, 27, -1}, {1069, 27, -2}, {1092, 27, -3}, {1115, 27, -4}, {1137, 27, -5},
    {1171, 26, -6}, {1194, 26, -7}, {1217, 26, -8}, {1240, 26, -9}, {1251, 25, -9}, {1274, 25, -10},
    {1297, 25, -11}, {1331, 24, -12}, {1342, 24, -13}, {1376, 23, -14}, {1399, 23, -15}, {1410, 22, -15},
    {1433, 22, -16}, {1467, 21, -17}, {1501, 20, -18}, {1524, 20, -19}, {1536, 19, -19}, {1547, 19, -20},
    {1570, 18, -20}, {1604, 17, -21}, {1638, 16, -22}, {1661, 15, -22}, {1672, 15, -23}, {1695, 14, -23},
    {1729, 13, -24}, {1740, 12, -24}, {1774, 11, -25}, {1797, 10, -25}, {1820, 9, -25}, {1831, 9, -26},
    {1854, 8, -26}, {1877, 7, -26}, {1900, 6, -26}, {1934, 5, -27}, {1956, 4, -27}, {1979, 3, -27},
    {2002, 2, -27}, {2025, 1, -27}, {2048, 0, -27}, {2071, -1, -27}, {2094, -2, -27}, {2117, -3, -27},
    {2140, -4, -27}, {2162, -5, -27}, {2196, -6, -26}, {2219, -7, -26}, {2242, -8, -26}, {2265, -9, -26},
    {2276, -9, -25}, {2299, -10, -25}, {2322, -11, -25}, {2356, -12, -24}, {2367, -13, -24}, {2401, -14, -23},
    {2424, -15, -23}, {2435, -15, -22}, {2458, -16, -22}, {2492, -17, -21}, {2526, -18, -20}, {2549, -19, -20},
    {2560, -19, -19}, {2572, -20, -19}, {2595, -20, -18}, {2629, -21, -17}, {2663, -22, -16}, {2686, -22, -15},
    {2697, -23, -15}, {2720, -23, -14}, {2754, -24, -13}, {2765, -24, -12}, {2799, -25, -11}, {2822, -25, -10},
    {2845, -25, -9}, {2856, -26, -9}, {2879, -26, -8}, {2902, -26, -7}, {2925, -26, -6}, {2959, -27, -5},
    {2981, -27, -4}, {3004, -27, -3}, {3027, -27, -2}, {3050, -27, -1}, {3072, -27, 0}, {3095, -27, 1},
    {3118, -27, 2}, {3141, -27, 3}, {3164, -27, 4}, {3186, -27, 5}, {3220, -26, 6}, {3243, -26, 7},
    {3266, -26, 8}, {3289, -26, 9}, {3300, -25, 9}, {3323, -25, 10}, {3346, -25, 11}, {3380, -24, 12},
    {3391, -24, 13}, {3425, -23, 14}, {3448, -23, 15}, {3459, -22, 15}, {3482, -22, 16}, {3516, -21, 17},
    {3550, -20, 18}, {3573, -20, 19}, {3584, -19, 19}, {3596, -19, 20}, {3619, -18, 20}, {3653, -17, 21},
    {3687, -16, 22}, {3710, -15, 22}, {3721, -15, 23}, {3744, -14, 23}, {3778, -13, 24}, {3789, -12, 24},
    {3823, -11, 25}, {3846, -10, 25}, {3869, -9, 25}, {3880, -9, 26}, {3903, -8, 26}, {3926, -7, 26},
    {3949, -6, 26}, {3983, -5, 27}, {4005, -4, 27}, {4028, -3, 27}, {4051, -2, 27}, {4074, -1, 27},
    {4096, 0, 27}, {4118, 1, 27}, {4141, 2, 27}, {4164, 3, 27}, {4187, 4, 27}, {4209, 5, 27},
    {4243, 6, 26}, {4266, 7, 26}, {4289, 8, 26}, {4312, 9, 26}, {4323, 9, 25}, {4346, 10, 25},
    {4369, 11, 25}, {4403, 12, 24}, {4414, 13, 24}, {4448, 14, 23}, {4471, 15, 23}, {4482, 15, 22},
    {4505, 16, 22}, {4539, 17, 21}, {4573, 18, 20}, {4596, 19, 20}, {4608, 19, 19}, {4619, 20, 19},
    {4642, 20, 18}, {4676, 21, 17}, {4710, 22, 16}, {4733, 22, 15}, {4744, 23, 15}, {4767, 23, 14},
    {4801, 24, 13}, {4812, 24, 12}, {4846, 25, 11}, {4869, 25, 10}, {4892, 25, 9}, {4903, 26, 9},
    {4926, 26, 8}, {4949, 26, 7}, {4972, 26, 6}, {5006, 27, 5}, {5028, 27, 4}, {5051, 27, 3},
    {5074, 27, 2}, {5097, 27, 1}, {5120, 27, 0}, {5142, 27, -1}, {5165, 27, -2}, {5188, 27, -3},
    {5211, 27, -4}, {5233, 27, -5}, {5267, 26, -6}, {5290, 26, -7}, {5313, 26, -8}, {5336, 26, -9},
    {5347, 25, -9}, {5370, 25, -10}, {5393, 25, -11}, {5427, 24, -12}, {5438, 24, -13}, {5472, 23, -14},
    {5495, 23, -15}, {5506, 22, -15}, {5529, 22, -16}, {5563, 21, -17}, {5597, 20, -18}, {5620, 20, -19},
    {5632, 19, -19}, {5643, 19, -20}, {5666, 18, -20}, {5700, 17, -21}, {5734, 16, -22}, {5757, 15, -22},
    {5768, 15, -23}, {5791, 14, -23}, {5825, 13, -24}, {5836, 12, -24}, {5870, 11, -25}, {5893, 10, -25},
    {5916, 9, -25}, {5927, 9, -26}, {5950, 8, -26}, {5973, 7, -26}, {5996, 6, -26}, {6030, 5, -27},
    {6052, 4, -27}, {6075, 3, -27}, {6098, 2, -27}, {6121, 1, -27}, {6144, 0, -27}, {6167, -1, -27},
    {6190, -2, -27}, {6213, -3, -27}, {6236, -4, -27}, {6258, -5, -27}, {6292, -6, -26}, {6315, -7, -26},
    {6338, -8, -26}, {6361, -9, -26}, {6372, -9, -25}, {6395, -10, -25}, {6418, -11, -25}, {6452, -12, -24},
    {6463, -13, -24}, {6497, -14, -23}, {6520, -15, -23}, {6531, -15, -22}, {6554, -16, -22}, {6588, -17, -21},
    {6622, -18, -20}, {6645, -19, -20}, {6656, -19, -19}, {6668, -20, -19}, {6691, -20, -18}, {6725, -21, -17},
    {6759, -22, -16}, {6782, -22, -15}, {6793, -23, -15}, {6816, -23, -14}, {6850, -24, -13}, {6861, -24, -12},
    {6895, -25, -11}, {6918, -25, -10}, {6941, -25, -9}, {6952, -26, -9}, {6975, -26, -8}, {6998, -26, -7},
    {7021, -26, -6}, {7055, -27, -5}, {7077, -27, -4}, {7100, -27, -3}, {7123, -27, -2}, {7146, -27, -1},
    {7168, -27, 0}, {7191, -27, 1}, {7214, -27, 2}, {7237, -27, 3}, {7260, -27, 4}, {7282, -27, 5},
    {7316, -26, 6}, {7339, -26, 7}, {7362, -26, 8}, {7385, -26, 9}, {7396, -25, 9}, {7419, -25, 10},
    {7442, -25, 11}, {7476, -24, 12}, {7487, -24, 13}, {7521, -23, 14}, {7544, -23, 15}, {7555, -22, 15},
    {7578, -22, 16}, {7612, -21, 17}, {7646, -20, 18}, {7669, -20, 19}, {7680, -19, 19}, {7692, -19, 20},
    {7715, -18, 20}, {7749, -17, 21}, {7783, -16, 22}, {7806, -15, 22}, {7817, -15, 23}, {7840, -14, 23},
    {7874, -13, 24}, {7885, -12, 24}, {7919, -11, 25}, {7942, -10, 25}, {7965, -9, 25}, {7976, -9, 26},
    {7999, -8, 26}, {8022, -7, 26}, {8045, -6, 26}, {8079, -5, 27}, {8101, -4, 27}, {8124, -3, 27},
    {8147, -2, 27}, {8170, -1, 27}, {0, 0, 28}, {22, 1, 28}, {45, 2, 28}, {68, 3, 28},
    {91, 4, 28}, {113, 5, 28}, {147, 6, 27}, {170, 7, 27}, {193, 8, 27}, {204, 9, 27},
    {238, 10, 26}, {261, 11, 26}, {295, 12, 25}, {307, 13, 25}, {329, 14, 25}, {341, 14, 24},
    {364, 15, 24}, {398, 16, 23}, {432, 17, 22}, {443, 18, 22}, {466, 18, 21}, {477, 19, 21},
    {512, 20, 20}, {546, 21, 19}, {557, 21, 18}, {580, 22, 18}, {591, 22, 17}, {625, 23, 16},
    {659, 24, 15}, {682, 24, 14}, {694, 25, 14}, {716, 25, 13}, {728, 25, 12}, {762, 26, 11},
    {785, 26, 10}, {819, 27, 9}, {830, 27, 8}, {853, 27, 7}, {876, 27, 6}, {910, 28, 5},
    {932, 28, 4}, {955, 28, 3}, {978, 28, 2}, {1001, 28, 1}, {1024, 28, 0}, {1046, 28, -1},
    {1069, 28, -2}, {1092, 28, -3}, {1115, 28, -4}, {1137, 28, -5}, {1171, 27, -6}, {1194, 27, -7},
    {1217, 27, -8}, {1228, 27, -9}, {1262, 26, -10}, {1285, 26, -11}, {1319, 25, -12}, {1331, 25, -13},
    {1353, 25, -14}, {1365, 24, -14}, {1388, 24, -15}, {1422, 23, -16}, {1456, 22, -17}, {1467, 22, -18},
    {1490, 21, -18}, {1501, 21, -19}, {1536, 20, -20}, {1570, 19, -21}, {1581, 18, -21}, {1604, 18, -22},
    {1615, 17, -22}, {1649, 16, -23}, {1683, 15, -24}, {1706, 14, -24}, {1718, 14, -25}, {1740, 13, -25},
    {1752, 12, -25}, {1786, 11, -26}, {1809, 10, -26}, {1843, 9, -27}, {1854, 8, -27}, {1877, 7, -27},
    {1900, 6, -27}, {1934, 5, -28}, {1956, 4, -28}, {1979, 3, -28}, {2002, 2, -28}, {2025, 1, -28},
    {2048, 0, -28}, {2071, -1, -28}, {2094, -2, -28}, {2117, -3, -28}, {2140, -4, -28}, {2162, -5, -28},
    {2196, -6, -27}, {2219, -7, -27}, {2242, -8, -27}, {2253, -9, -27}, {2287, -10, -26}, {2310, -11, -26},
    {2344, -12, -25}, {2356, -13, -25}, {2378, -14, -25}, {2390, -14, -24}, {2413, -15, -24}, {2447, -16, -23},
    {2481, -17, -22}, {2492, -18, -22}, {2515, -18, -21}, {2526, -19, -21}, {2560, -20, -20}, {2595, -21, -19},
    {2606, -21, -18}, {2629, -22, -18}, {2640, -22, -17}, {2674, -23, -16}, {2708, -24, -15}, {2731, -24, -14},
    {2743, -25, -14}, {2765, -25, -13}, {2777, -25, -12}, {2811, -26, -11}, {2834, -26, -10}, {2868, -27, -9},
    {2879, -27, -8}, {2902, -27, -7}, {2925, -27, -6}, {2959, -28, -5}, {2981, -28, -4}, {3004, -28, -3},
    {3027, -28, -2}, {3050, -28, -1}, {3072, -28, 0}, {3095, -28, 1}, {3118, -28, 2}, {3141, -28, 3},
    {3164, -28, 4}, {3186, -28, 5}, {3220, -27, 6}, {3243, -27, 7}, {3266, -27, 8}, {3277, -27, 9},
    {3311, -26, 10}, {3334, -26, 11}, {3368, -25, 12}, {3380, -25, 13}, {3402, -25, 14}, {3414, -24, 14},
    {3437, -24, 15}, {3471, -23, 16}, {3505, -22, 17}, {3516, -22, 18}, {3539, -21, 18}, {3550, -21, 19},
    {3584, -20, 20}, {3619, -19, 21}, {3630, -18, 21}, {3653, -18, 22}, {3664, -17, 22}, {3698, -16, 23},
    {3732, -15, 24}, {3755, -14, 24}, {3767, -14, 25}, {3789, -13, 25}, {3801, -12, 25}, {3835, -11, 26},
    {3858, -10, 26}, {3892, -9, 27}, {3903, -8, 27}, {3926, -7, 27}, {3949, -6, 27}, {3983, -5, 28},
    {4005, -4, 28}, {4028, -3, 28}, {4051, -2, 28}, {4074, -1, 28}, {4096, 0, 28}, {4118, 1, 28},
    {4141, 2, 28}, {4164, 3, 28}, {4187, 4, 28}, {4209, 5, 28}, {4243, 6, 27}, {4266, 7, 27},
    {4289, 8, 27}, {4300, 9, 27}, {4334, 10, 26}, {4357, 11, 26}, {4391, 12, 25}, {4403, 13, 25},
    {4425, 14, 25}, {4437, 14, 24}, {4460, 15, 24}, {4494, 16, 23}, {4528, 17, 22}, {4539, 18, 22},
    {4562, 18, 21}, {4573, 19, 21}, {4608, 20, 20}, {4642, 21, 19}, {4653, 21, 18}, {4676, 22, 18},
    {4687, 22, 17}, {4721, 23, 16}, {4755, 24, 15}, {4778, 24, 14}, {4790, 25, 14}, {4812, 25, 13},
    {4824, 25, 12}, {4858, 26, 11}, {4881, 26, 10}, {4915, 27, 9}, {4926, 27, 8}, {4949, 27, 7},
    {4972, 27, 6}, {5006, 28, 5}, {5028, 28, 4}, {5051, 28, 3}, {5074, 28, 2}, {5097, 28, 1},
    {5120, 28, 0}, {5142, 28, -1}, {5165, 28, -2}, {5188, 28, -3}, {5211, 28, -4}, {5233, 28, -5},
    {5267, 27, -6}, {5290, 27, -7}, {5313, 27, -8}, {5324, 27, -9}, {5358, 26, -10}, {5381, 26, -11},
    {5415, 25, -12}, {5427, 25, -13}, {5449, 25, -14}, {5461, 24, -14}, {5484, 24, -15}, {5518, 23, -16},
    {5552, 22, -17}, {5563, 22, -18}, {5586, 21, -18}, {5597, 21, -19}, {5632, 20, -20}, {5666, 19, -21},
    {5677, 18, -21}, {5700, 18, -22}, {5711, 17, -22}, {5745, 16, -23}, {5779, 15, -24}, {5802, 14, -24},
    {5814, 14, -25}, {5836, 13, -25}, {5848, 12, -25}, {5882, 11, -26}, {5905, 10, -26}, {5939, 9, -27},
    {5950, 8, -27}, {5973, 7, -27}, {5996, 6, -27}, {6030, 5, -28}, {6052, 4, -28}, {6075, 3, -28},
    {6098, 2, -28}, {6121, 1, -28}, {6144, 0, -28}, {6167, -1, -28}, {6190, -2, -28}, {6213, -3, -28},
    {6236, -4, -28}, {6258, -5, -28}, {6292, -6, -27}, {6315, -7, -27}, {6338, -8, -27}, {6349, -9, -27},
    {6383, -10, -26}, {6406, -11, -26}, {6440, -12, -25}, {6452, -13, -25}, {6474, -14, -25}, {6486, -14, -24},
    {6509, -15, -24}, {6543, -16, -23}, {6577, -17, -22}, {6588, -18, -22}, {6611, -18, -21}, {6622, -19, -21},
    {6656, -20, -20}, {6691, -21, -19}, {6702, -21, -18}, {6725, -22, -18}, {6736, -22, -17}, {6770, -23, -16},
    {6804, -24, -15}, {6827, -24, -14}, {6839, -25, -14}, {6861, -25, -13}, {6873, -25, -12}, {6907, -26, -11},
    {6930, -26, -10}, {6964, -27, -9}, {6975, -27, -8}, {6998, -27, -7}, {7021, -27, -6}, {7055, -28, -5},
    {7077, -28, -4}, {7100, -28, -3}, {7123, -28, -2}, {7146, -28, -1}, {7168, -28, 0}, {7191, -28, 1},
    {7214, -28, 2}, {7237, -28, 3}, {7260, -28, 4}, {7282, -28, 5}, {7316, -27, 6}, {7339, -27, 7},
    {7362, -27, 8}, {7373, -27, 9}, {7407, -26, 10}, {7430, -26, 11}, {7464, -25, 12}, {7476, -25, 13},
    {7498, -25, 14}, {7510, -24, 14}, {7533, -24, 15}, {7567, -23, 16}, {7601, -22, 17}, {7612, -22, 18},
    {7635, -21, 18}, {7646, -21, 19}, {7680, -20, 20}, {7715, -19, 21}, {7726, -18, 21}, {7749, -18, 22},
    {7760, -17, 22}, {7794, -16, 23}, {7828, -15, 24}, {7851, -14, 24}, {7863, -14, 25}, {7885, -13, 25},
    {7897, -12, 25}, {7931, -11, 26}, {7954, -10, 26}, {7988, -9, 27}, {7999, -8, 27}, {8022, -7, 27},
    {8045, -6, 27}, {8079, -5, 28}, {8101, -4, 28}, {8124, -3, 28}, {8147, -2, 28}, {8170, -1, 28},
    {0, 0, 29}, {22, 1, 29}, {45, 2, 29}, {68, 3, 29}, {91, 4, 29}, {113, 5, 29},
    {136, 6, 28}, {159, 7, 28}, {182, 8, 28}, {204, 9, 28}, {227, 10, 27}, {250, 11, 27},
    {273, 12, 27}, {284, 12, 26}, {307, 13, 26}, {318, 14, 26}, {352, 15, 25}, {375, 16, 25},
    {386, 16, 24}, {398, 17, 24}, {409, 17, 23}, {432, 18, 23}, {466, 19, 22}, {500, 20, 21},
    {512, 21, 21}, {523, 21, 20}, {557, 22, 19}, {591, 23, 18}, {614, 23, 17}, {625, 24, 17},
    {637, 24, 16}, {648, 25, 16}, {671, 25, 15}, {705, 26, 14}, {716, 26, 13}, {739, 26, 12},
    {750, 27, 12}, {773, 27, 11}, {796, 27, 10}, {819, 28, 9}, {841, 28, 8}, {864, 28, 7},
    {887, 28, 6}, {910, 29, 5}, {932, 29, 4}, {955, 29, 3}, {978, 29, 2}, {1001, 29, 1},
    {1024, 29, 0}, {1046, 29, -1}, {1069, 29, -2}, {1092, 29, -3}, {1115, 29, -4}, {1137, 29, -5},
    {1160, 28, -6}, {1183, 28, -7}, {1206, 28, -8}, {1228, 28, -9}, {1251, 27, -10}, {1274, 27, -11},
    {1297, 27, -12}, {1308, 26, -12}, {1331, 26, -13}, {1342, 26, -14}, {1376, 25, -15}, {1399, 25, -16},
    {1410, 24, -16}, {1422, 24, -17}, {1433, 23, -17}, {1456, 23, -18}, {1490, 22, -19}, {1524, 21, -20},
    {1536, 21, -21}, {1547, 20, -21}, {1581, 19, -22}, {1615, 18, -23}, {1638, 17, -23}, {1649, 17, -24},
    {1661, 16, -24}, {1672, 16, -25}, {1695, 15, -25}, {1729, 14, -26}, {1740, 13, -26}, {1763, 12, -26},
    {1774, 12, -27}, {1797, 11, -27}, {1820, 10, -27}, {1843, 9, -28}, {1865, 8, -28}, {1888, 7, -28},
    {1911, 6, -28}, {1934, 5, -29}, {1956, 4, -29}, {1979, 3, -29}, {2002, 2, -29}, {2025, 1, -29},
    {2048, 0, -29}, {2071, -1, -29}, {2094, -2, -29}, {2117, -3, -29}, {2140, -4, -29}, {2162, -5, -29},
    {2185, -6, -28}, {2208, -7, -28}, {2231, -8, -28}, {2253, -9, -28}, {2276, -10, -27}, {2299, -11, -27},
    {2322, -12, -27}, {2333, -12, -26}, {2356, -13, -26}, {2367, -14, -26}, {2401, -15, -25}, {2424, -16, -25},
    {2435, -16, -24}, {2447, -17, -24}, {2458, -17, -23}, {2481, -18, -23}, {2515, -19, -22}, {2549, -20, -21},
    {2560, -21, -21}, {2572, -21, -20}, {2606, -22, -19}, {2640, -23, -18}, {2663, -23, -17}, {2674, -24, -17},
    {2686, -24, -16}, {2697, -25, -16}, {2720, -25, -15}, {2754, -26, -14}, {2765, -26, -13}, {2788, -26, -12},
    {2799, -27, -12}, {2822, -27, -11}, {2845, -27, -10}, {2868, -28, -9}, {2890, -28, -8}, {2913, -28, -7},
    {2936, -28, -6}, {2959, -29, -5}, {2981, -29, -4}, {3004, -29, -3}, {3027, -29, -2}, {3050, -29, -1},
    {3072, -29, 0}, {3095, -29, 1}, {3118, -29, 2}, {3141, -29, 3}, {3164, -29, 4}, {3186, -29, 5},
    {3209, -28, 6}, {3232, -28, 7}, {3255, -28, 8}, {3277, -28, 9}, {3300, -27, 10}, {3323, -27, 11},
    {3346, -27, 12}, {3357, -26, 12}, {3380, -26, 13}, {3391, -26, 14}, {3425, -25, 15}, {3448, -25, 16},
    {3459, -24, 16}, {3471, -24, 17}, {3482, -23, 17}, {3505, -23, 18}, {3539, -22, 19}, {3573, -21, 20},
    {3584, -21, 21}, {3596, -20, 21}, {3630, -19, 22}, {3664, -18, 23}, {3687, -17, 23}, {3698, -17, 24},
    {3710, -16, 24}, {3721, -16, 25}, {3744, -15, 25}, {3778, -14, 26}, {3789, -13, 26}, {3812, -12, 26},
    {3823, -12, 27}, {3846, -11, 27}, {3869, -10, 27}, {3892, -9, 28}, {3914, -8, 28}, {3937, -7, 28},
    {3960, -6, 28}, {3983, -5, 29}, {4005, -4, 29}, {4028, -3, 29}, {4051, -2, 29}, {4074, -1, 29},
    {4096, 0, 29}, {4118, 1, 29}, {4141, 2, 29}, {4164, 3, 29}, {4187, 4, 29}, {4209, 5, 29},
    {4232, 6, 28}, {4255, 7, 28}, {4278, 8, 28}, {4300, 9, 28}, {4323, 10, 27}, {4346, 11, 27},
    {4369, 12, 27}, {4380, 12, 26}, {4403, 13, 26}, {4414, 14, 26}, {4448, 15, 25}, {4471, 16, 25},
    {4482, 16, 24}, {4494, 17, 24}, {4505, 17, 23}, {4528, 18, 23}, {4562, 19, 22}, {4596, 20, 21},
    {4608, 21, 21}, {4619, 21, 20}, {4653, 22, 19}, {4687, 23, 18}, {4710, 23, 17}, {4721, 24, 17},
    {4733, 24, 16}, {4744, 25, 16}, {4767, 25, 15}, {4801, 26, 14}, {4812, 26, 13}, {4835, 26, 12},
    {4846, 27, 12}, {4869, 27, 11}, {4892, 27, 10}, {4915, 28, 9}, {4937, 28, 8}, {4960, 28, 7},
    {4983, 28, 6}, {5006, 29, 5}, {5028, 29, 4}, {5051, 29, 3}, {5074, 29, 2}, {5097, 29, 1},
    {5120, 29, 0}, {5142, 29, -1}, {5165, 29, -2}, {5188, 29, -3}, {5211, 29, -4}, {5233, 29, -5},
    {5256, 28, -6}, {5279, 28, -7}, {5302, 28, -8}, {5324, 28, -9}, {5347, 27, -10}, {5370, 27, -11},
    {5393, 27, -12}, {5404, 26, -12}, {5427, 26, -13}, {5438, 26, -14}, {5472, 25, -15}, {5495, 25, -16},
    {5506, 24, -16}, {5518, 24, -17}, {5529, 23, -17}, {5552, 23, -18}, {5586, 22, -19}, {5620, 21, -20},
    {5632, 21, -21}, {5643, 20, -21}, {5677, 19, -22}, {5711, 18, -23}, {5734, 17, -23}, {5745, 17, -24},
    {5757, 16, -24}, {5768, 16, -25}, {5791, 15, -25}, {5825, 14, -26}, {5836, 13, -26}, {5859, 12, -26},
    {5870, 12, -27}, {5893, 11, -27}, {5916, 10, -27}, {5939, 9, -28}, {5961, 8, -28}, {5984, 7, -28},
    {6007, 6, -28}, {6030, 5, -29}, {6052, 4, -29}, {6075, 3, -29}, {6098, 2, -29}, {6121, 1, -29},
    {6144, 0, -29}, {6167, -1, -29}, {6190, -2, -29}, {6213, -3, -29}, {6236, -4, -29}, {6258, -5, -29},
    {6281, -6, -28}, {6304, -7, -28}, {6327, -8, -28}, {6349, -9, -28}, {6372, -10, -27}, {6395, -11, -27},
    {6418, -12, -27}, {6429, -12, -26}, {6452, -13, -26}, {6463, -14, -26}, {6497, -15, -25}, {6520, -16, -25},
    {6531, -16, -24}, {6543, -17, -24}, {6554, -17, -23}, {6577, -18, -23}, {6611, -19, -22}, {6645, -20, -21},
    {6656, -21, -21}, {6668, -21, -20}, {6702, -22, -19}, {6736, -23, -18}, {6759, -23, -17}, {6770, -24, -17},
    {6782, -24, -16}, {6793, -25, -16}, {6816, -25, -15}, {6850, -26, -14}, {6861, -26, -13}, {6884, -26, -12},
    {6895, -27, -12}, {6918, -27, -11}, {6941, -27, -10}, {6964, -28, -9}, {6986, -28, -8}, {7009, -28, -7},
    {7032, -28, -6}, {7055, -29, -5}, {7077, -29, -4}, {7100, -29, -3}, {7123, -29, -2}, {7146, -29, -1},
    {7168, -29, 0}, {7191, -29, 1}, {7214, -29, 2}, {7237, -29, 3}, {7260, -29, 4}, {7282, -29, 5},
    {7305, -28, 6}, {7328, -28, 7}, {7351, -28, 8}, {7373, -28, 9}, {7396, -27, 10}, {7419, -27, 11},
    {7442, -27, 12}, {7453, -26, 12}, {7476, -26, 13}, {7487, -26, 14}, {7521, -25, 15}, {7544, -25, 16},
    {7555, -24, 16}, {7567, -24, 17}, {7578, -23, 17}, {7601, -23, 18}, {7635, -22, 19}, {7669, -21, 20},
    {7680, -21, 21}, {7692, -20, 21}, {7726, -19, 22}, {7760, -18, 23}, {7783, -17, 23}, {7794, -17, 24},
    {7806, -16, 24}, {7817, -16, 25}, {7840, -15, 25}, {7874, -14, 26}, {7885, -13, 26}, {7908, -12, 26},
    {7919, -12, 27}, {7942, -11, 27}, {7965, -10, 27}, {7988, -9, 28}, {8010, -8, 28}, {8033, -7, 28},
    {8056, -6, 28}, {8079, -5, 29}, {8101, -4, 29}, {8124, -3, 29}, {8147, -2, 29}, {8170, -1, 29},
    {0, 0, 30}, {22, 1, 30}, {45, 2, 30}, {68, 3, 30}, {91, 4, 30}, {102, 5, 30},
    {136, 6, 29}, {159, 7, 29}, {170, 8, 29}, {193, 9, 29}, {227, 10, 28}, {238, 11, 28},
    {261, 12, 28}, {295, 13, 27}, {307, 14, 27}, {341, 15, 26}, {364, 16, 26}, {386, 17, 25},
    {420, 18, 24}, {455, 19, 23}, {466, 20, 23}, {477, 20, 22}, {500, 21, 22}, {523, 22, 21},
    {546, 22, 20}, {557, 23, 20}, {568, 23, 19}, {603, 24, 18}, {637, 25, 17}, {659, 26, 16},
    {682, 26, 15}, {716, 27, 14}, {728, 27, 13}, {762, 28, 12}, {785, 28, 11}, {796, 28, 10},
    {830, 29, 9}, {853, 29, 8}, {864, 29, 7}, {887, 29, 6}, {921, 30, 5}, {932, 30, 4},
    {955, 30, 3}, {978, 30, 2}, {1001, 30, 1}, {1024, 30, 0}, {1046, 30, -1}, {1069, 30, -2},
    {1092, 30, -3}, {1115, 30, -4}, {1126, 30, -5}, {1160, 29, -6}, {1183, 29, -7}, {1194, 29, -8},
    {1217, 29, -9}, {1251, 28, -10}, {1262, 28, -11}, {1285, 28, -12}, {1319, 27, -13}, {1331, 27, -14},
    {1365, 26, -15}, {1388, 26, -16}, {1410, 25, -17}, {1444, 24, -18}, {1479, 23, -19}, {1490, 23, -20},
    {1501, 22, -20}, {1524, 22, -21}, {1547, 21, -22}, {1570, 20, -22}, {1581, 20, -23}, {1592, 19, -23},
    {1627, 18, -24}, {1661, 17, -25}, {1683, 16, -26}, {1706, 15, -26}, {1740, 14, -27}, {1752, 13, -27},
    {1786, 12, -28}, {1809, 11, -28}, {1820, 10, -28}, {1854, 9, -29}, {1877, 8, -29}, {1888, 7, -29},
    {1911, 6, -29}, {1945, 5, -30}, {1956, 4, -30}, {1979, 3, -30}, {2002, 2, -30}, {2025, 1, -30},
    {2048, 0, -30}, {2071, -1, -30}, {2094, -2, -30}, {2117, -3, -30}, {2140, -4, -30}, {2151, -5, -30},
    {2185, -6, -29}, {2208, -7, -29}, {2219, -8, -29}, {2242, -9, -29}, {2276, -10, -28}, {2287, -11, -28},
    {2310, -12, -28}, {2344, -13, -27}, {2356, -14, -27}, {2390, -15, -26}, {2413, -16, -26}, {2435, -17, -25},
    {2469, -18, -24}, {2504, -19, -23}, {2515, -20, -23}, {2526, -20, -22}, {2549, -21, -22}, {2572, -22, -21},
    {2595, -22, -20}, {2606, -23, -20}, {2617, -23, -19}, {2652, -24, -18}, {2686, -25, -17}, {2708, -26, -16},
    {2731, -26, -15}, {2765, -27, -14}, {2777, -27, -13}, {2811, -28, -12}, {2834, -28, -11}, {2845, -28, -10},
    {2879, -29, -9}, {2902, -29, -8}, {2913, -29, -7}, {2936, -29, -6}, {2970, -30, -5}, {2981, -30, -4},
    {3004, -30, -3}, {3027, -30, -2}, {3050, -30, -1}, {3072, -30, 0}, {3095, -30, 1}, {3118, -30, 2},
    {3141, -30, 3}, {3164, -30, 4}, {3175, -30, 5}, {3209, -29, 6}, {3232, -29, 7}, {3243, -29, 8},
    {3266, -29, 9}, {3300, -28, 10}, {3311, -28, 11}, {3334, -28, 12}, {3368, -27, 13}, {3380, -27, 14},
    {3414, -26, 15}, {3437, -26, 16}, {3459, -25, 17}, {3493, -24, 18}, {3528, -23, 19}, {3539, -23, 20},
    {3550, -22, 20}, {3573, -22, 21}, {3596, -21, 22}, {3619, -20, 22}, {3630, -20, 23}, {3641, -19, 23},
    {3676, -18, 24}, {3710, -17, 25}, {3732, -16, 26}, {3755, -15, 26}, {3789, -14, 27}, {3801, -13, 27},
    {3835, -12, 28}, {3858, -11, 28}, {3869, -10, 28}, {3903, -9, 29}, {3926, -8, 29}, {3937, -7, 29},
    {3960, -6, 29}, {3994, -5, 30}, {4005, -4, 30}, {4028, -3, 30}, {4051, -2, 30}, {4074, -1, 30},
    {4096, 0, 30}, {4118, 1, 30}, {4141, 2, 30}, {4164, 3, 30}, {4187, 4, 30}, {4198, 5, 30},
    {4232, 6, 29}, {4255, 7, 29}, {4266, 8, 29}, {4289, 9, 29}, {4323, 10, 28}, {4334, 11, 28},
    {4357, 12, 28}, {4391, 13, 27}, {4403, 14, 27}, {4437, 15, 26}, {4460, 16, 26}, {4482, 17, 25},
    {4516, 18, 24}, {4551, 19, 23}, {4562, 20, 23}, {4573, 20, 22}, {4596, 21, 22}, {4619, 22, 21},
    {4642, 22, 20}, {4653, 23, 20}, {4664, 23, 19}, {4699, 24, 18}, {4733, 25, 17}, {4755, 26, 16},
    {4778, 26, 15}, {4812, 27, 14}, {4824, 27, 13}, {4858, 28, 12}, {4881, 28, 11}, {4892, 28, 10},
    {4926, 29, 9}, {4949, 29, 8}, {4960, 29, 7}, {4983, 29, 6}, {5017, 30, 5}, {5028, 30, 4},
    {5051, 30, 3}, {5074, 30, 2}, {5097, 30, 1}, {5120, 30, 0}, {5142, 30, -1}, {5165, 30, -2},
    {5188, 30, -3}, {5211, 30, -4}, {5222, 30, -5}, {5256, 29, -6}, {5279, 29, -7}, {5290, 29, -8},
    {5313, 29, -9}, {5347, 28, -10}, {5358, 28, -11}, {5381, 28, -12}, {5415, 27, -13}, {5427, 27, -14},
    {5461, 26, -15}, {5484, 26, -16}, {5506, 25, -17}, {5540, 24, -18}, {5575, 23, -19}, {5586, 23, -20},
    {5597, 22, -20}, {5620, 22, -21}, {5643, 21, -22}, {5666, 20, -22}, {5677, 20, -23}, {5688, 19, -23},
    {5723, 18, -24}, {5757, 17, -25}, {5779, 16, -26}, {5802, 15, -26}, {5836, 14, -27}, {5848, 13, -27},
    {5882, 12, -28}, {5905, 11, -28}, {5916, 10, -28}, {5950, 9, -29}, {5973, 8, -29}, {5984, 7, -29},
    {6007, 6, -29}, {6041, 5, -30}, {6052, 4, -30}, {6075, 3, -30}, {6098, 2, -30}, {6121, 1, -30},
    {6144, 0, -30}, {6167, -1, -30}, {6190, -2, -30}, {6213, -3, -30}, {6236, -4, -30}, {6247, -5, -30},
    {6281, -6, -29}, {6304, -7, -29}, {6315, -8, -29}, {6338, -9, -29}, {6372, -10, -28}, {6383, -11, -28},
    {6406, -12, -28}, {6440, -13, -27}, {6452, -14, -27}, {6486, -15, -26}, {6509, -16, -26}, {6531, -17, -25},
    {6565, -18, -24}, {6600, -19, -23}, {6611, -20, -23}, {6622, -20, -22}, {6645, -21, -22}, {6668, -22, -21},
    {6691, -22, -20}, {6702, -23, -20}, {6713, -23, -19}, {6748, -24, -18}, {6782, -25, -17}, {6804, -26, -16},
    {6827, -26, -15}, {6861, -27, -14}, {6873, -27, -13}, {6907, -28, -12}, {6930, -28, -11}, {6941, -28, -10},
    {6975, -29, -9}, {6998, -29, -8}, {7009, -29, -7}, {7032, -29, -6}, {7066, -30, -5}, {7077, -30, -4},
    {7100, -30, -3}, {7123, -30, -2}, {7146, -30, -1}, {7168, -30, 0}, {7191, -30, 1}, {7214, -30, 2},
    {7237, -30, 3}, {7260, -30, 4}, {7271, -30, 5}, {7305, -29, 6}, {7328, -29, 7}, {7339, -29, 8},
    {7362, -29, 9}, {7396, -28, 10}, {7407, -28, 11}, {7430, -28, 12}, {7464, -27, 13}, {7476, -27, 14},
    {7510, -26, 15}, {7533, -26, 16}, {7555, -25, 17}, {7589, -24, 18}, {7624, -23, 19}, {7635, -23, 20},
    {7646, -22, 20}, {7669, -22, 21}, {7692, -21, 22}, {7715, -20, 22}, {7726, -20, 23}, {7737, -19, 23},
    {7772, -18, 24}, {7806, -17, 25}, {7828, -16, 26}, {7851, -15, 26}, {7885, -14, 27}, {7897, -13, 27},
    {7931, -12, 28}, {7954, -11, 28}, {7965, -10, 28}, {7999, -9, 29}, {8022, -8, 29}, {8033, -7, 29},
    {8056, -6, 29}, {8090, -5, 30}, {8101, -4, 30}, {8124, -3, 30}, {8147, -2, 30}, {8170, -1, 30},
    {0, 0, 31}, {22, 1, 31}, {45, 2, 31}, {68, 3, 31}, {79, 4, 31}, {102, 5, 31},
    {125, 6, 30}, {147, 7, 30}, {170, 8, 30}, {193, 9, 30}, {216, 10, 29}, {238, 11, 29},
    {250, 12, 29}, {284, 13, 28}, {307, 14, 28}, {329, 15, 27}, {352, 16, 27}, {375, 17, 26},
    {398, 18, 26}, {409, 18, 25}, {420, 19, 25}, {432, 19, 24}, {455, 20, 24}, {477, 21, 23},
    {512, 22, 22}, {546, 23, 21}, {568, 24, 20}, {591, 24, 19}, {603, 25, 19}, {614, 25, 18},
    {625, 26, 18}, {648, 26, 17}, {671, 27, 16}, {694, 27, 15}, {716, 28, 14}, {739, 28, 13},
    {773, 29, 12}, {785, 29, 11}, {807, 29, 10}, {830, 30, 9}, {853, 30, 8}, {876, 30, 7},
    {898, 30, 6}, {921, 31, 5}, {944, 31, 4}, {955, 31, 3}, {978, 31, 2}, {1001, 31, 1},
    {1024, 31, 0}, {1046, 31, -1}, {1069, 31, -2}, {1092, 31, -3}, {1103, 31, -4}, {1126, 31, -5},
    {1149, 30, -6}, {1171, 30, -7}, {1194, 30, -8}, {1217, 30, -9}, {1240, 29, -10}, {1262, 29, -11},
    {1274, 29, -12}, {1308, 28, -13}, {1331, 28, -14}, {1353, 27, -15}, {1376, 27, -16}, {1399, 26, -17},
    {1422, 26, -18}, {1433, 25, -18}, {1444, 25, -19}, {1456, 24, -19}, {1479, 24, -20}, {1501, 23, -21},
    {1536, 22, -22}, {1570, 21, -23}, {1592, 20, -24}, {1615, 19, -24}, {1627, 19, -25}, {1638, 18, -25},
    {1649, 18, -26}, {1672, 17, -26}, {1695, 16, -27}, {1718, 15, -27}, {1740, 14, -28}, {1763, 13, -28},
    {1797, 12, -29}, {1809, 11, -29}, {1831, 10, -29}, {1854, 9, -30}, {1877, 8, -30}, {1900, 7, -30},
    {1922, 6, -30}, {1945, 5, -31}, {1968, 4, -31}, {1979, 3, -31}, {2002, 2, -31}, {2025, 1, -31},
    {2048, 0, -31}, {2071, -1, -31}, {2094, -2, -31}, {2117, -3, -31}, {2128, -4, -31}, {2151, -5, -31},
    {2174, -6, -30}, {2196, -7, -30}, {2219, -8, -30}, {2242, -9, -30}, {2265, -10, -29}, {2287, -11, -29},
    {2299, -12, -29}, {2333, -13, -28}, {2356, -14, -28}, {2378, -15, -27}, {2401, -16, -27}, {2424, -17, -26},
    {2447, -18, -26}, {2458, -18, -25}, {2469, -19, -25}, {2481, -19, -24}, {2504, -20, -24}, {2526, -21, -23},
    {2560, -22, -22}, {2595, -23, -21}, {2617, -24, -20}, {2640, -24, -19}, {2652, -25, -19}, {2663, -25, -18},
    {2674, -26, -18}, {2697, -26, -17}, {2720, -27, -16}, {2743, -27, -15}, {2765, -28, -14}, {2788, -28, -13},
    {2822, -29, -12}, {2834, -29, -11}, {2856, -29, -10}, {2879, -30, -9}, {2902, -30, -8}, {2925, -30, -7},
    {2947, -30, -6}, {2970, -31, -5}, {2993, -31, -4}, {3004, -31, -3}, {3027, -31, -2}, {3050, -31, -1},
    {3072, -31, 0}, {3095, -31, 1}, {3118, -31, 2}, {3141, -31, 3}, {3152, -31, 4}, {3175, -31, 5},
    {3198, -30, 6}, {3220, -30, 7}, {3243, -30, 8}, {3266, -30, 9}, {3289, -29, 10}, {3311, -29, 11},
    {3323, -29, 12}, {3357, -28, 13}, {3380, -28, 14}, {3402, -27, 15}, {3425, -27, 16}, {3448, -26, 17},
    {3471, -26, 18}, {3482, -25, 18}, {3493, -25, 19}, {3505, -24, 19}, {3528, -24, 20}, {3550, -23, 21},
    {3584, -22, 22}, {3619, -21, 23}, {3641, -20, 24}, {3664, -19, 24}, {3676, -19, 25}, {3687, -18, 25},
    {3698, -18, 26}, {3721, -17, 26}, {3744, -16, 27}, {3767, -15, 27}, {3789, -14, 28}, {3812, -13, 28},
    {3846, -12, 29}, {3858, -11, 29}, {3880, -10, 29}, {3903, -9, 30}, {3926, -8, 30}, {3949, -7, 30},
    {3971, -6, 30}, {3994, -5, 31}, {4017, -4, 31}, {4028, -3, 31}, {4051, -2, 31}, {4074, -1, 31},
    {4096, 0, 31}, {4118, 1, 31}, {4141, 2, 31}, {4164, 3, 31}, {4175, 4, 31}, {4198, 5, 31},
    {4221, 6, 30}, {4243, 7, 30}, {4266, 8, 30}, {4289, 9, 30}, {4312, 10, 29}, {4334, 11, 29},
    {4346, 12, 29}, {4380, 13, 28}, {4403, 14, 28}, {4425, 15, 27}, {4448, 16, 27}, {4471, 17, 26},
    {4494, 18, 26}, {4505, 18, 25}, {4516, 19, 25}, {4528, 19, 24}, {4551, 20, 24}, {4573, 21, 23},
    {4608, 22, 22}, {4642, 23, 21}, {4664, 24, 20}, {4687, 24, 19}, {4699, 25, 19}, {4710, 25, 18},
    {4721, 26, 18}, {4744, 26, 17}, {4767, 27, 16}, {4790, 27, 15}, {4812, 28, 14}, {4835, 28, 13},
    {4869, 29, 12}, {4881, 29, 11}, {4903, 29, 10}, {4926, 30, 9}, {4949, 30, 8}, {4972, 30, 7},
    {4994, 30, 6}, {5017, 31, 5}, {5040, 31, 4}, {5051, 31, 3}, {5074, 31, 2}, {5097, 31, 1},
    {5120, 31, 0}, {5142, 31, -1}, {5165, 31, -2}, {5188, 31, -3}, {5199, 31, -4}, {5222, 31, -5},
    {5245, 30, -6}, {5267, 30, -7}, {5290, 30, -8}, {5313, 30, -9}, {5336, 29, -10}, {5358, 29, -11},
    {5370, 29, -12}, {5404, 28, -13}, {5427, 28, -14}, {5449, 27, -15}, {5472, 27, -16}, {5495, 26, -17},
    {5518, 26, -18}, {5529, 25, -18}, {5540, 25, -19}, {5552, 24, -19}, {5575, 24, -20}, {5597, 23, -21},
    {5632, 22, -22}, {5666, 21, -23}, {5688, 20, -24}, {5711, 19, -24}, {5723, 19, -25}, {5734, 18, -25},
    {5745, 18, -26}, {5768, 17, -26}, {5791, 16, -27}, {5814, 15, -27}, {5836, 14, -28}, {5859, 13, -28},
    {5893, 12, -29}, {5905, 11, -29}, {5927, 10, -29}, {5950, 9, -30}, {5973, 8, -30}, {5996, 7, -30},
    {6018, 6, -30}, {6041, 5, -31}, {6064, 4, -31}, {6075, 3, -31}, {6098, 2, -31}, {6121, 1, -31},
    {6144, 0, -31}, {6167, -1, -31}, {6190, -2, -31}, {6213, -3, -31}, {6224, -4, -31}, {6247, -5, -31},
    {6270, -6, -30}, {6292, -7, -30}, {6315, -8, -30}, {6338, -9, -30}, {6361, -10, -29}, {6383, -11, -29},
    {6395, -12, -29}, {6429, -13, -28}, {6452, -14, -28}, {6474, -15, -27}, {6497, -16, -27}, {6520, -17, -26},
    {6543, -18, -26}, {6554, -18, -25}, {6565, -19, -25}, {6577, -19, -24}, {6600, -20, -24}, {6622, -21, -23},
    {6656, -22, -22}, {6691, -23, -21}, {6713, -24, -20}, {6736, -24, -19}, {6748, -25, -19}, {6759, -25, -18},
    {6770, -26, -18}, {6793, -26, -17}, {6816, -27, -16}, {6839, -27, -15}, {6861, -28, -14}, {6884, -28, -13},
    {6918, -29, -12}, {6930, -29, -11}, {6952, -29, -10}, {6975, -30, -9}, {6998, -30, -8}, {7021, -30, -7},
    {7043, -30, -6}, {7066, -31, -5}, {7089, -31, -4}, {7100, -31, -3}, {7123, -31, -2}, {7146, -31, -1},
    {7168, -31, 0}, {7191, -31, 1}, {7214, -31, 2}, {7237, -31, 3}, {7248, -31, 4}, {7271, -31, 5},
    {7294, -30, 6}, {7316, -30, 7}, {7339, -30, 8}, {7362, -30, 9}, {7385, -29, 10}, {7407, -29, 11},
    {7419, -29, 12}, {7453, -28, 13}, {7476, -28, 14}, {7498, -27, 15}, {7521, -27, 16}, {7544, -26, 17},
    {7567, -26, 18}, {7578, -25, 18}, {7589, -25, 19}, {7601, -24, 19}, {7624, -24, 20}, {7646, -23, 21},
    {7680, -22, 22}, {7715, -21, 23}, {7737, -20, 24}, {7760, -19, 24}, {7772, -19, 25}, {7783, -18, 25},
    {7794, -18, 26}, {7817, -17, 26}, {7840, -16, 27}, {7863, -15, 27}, {7885, -14, 28}, {7908, -13, 28},
    {7942, -12, 29}, {7954, -11, 29}, {7976, -10, 29}, {7999, -9, 30}, {8022, -8, 30}, {8045, -7, 30},
    {8067, -6, 30}, {8090, -5, 31}, {8113, -4, 31}, {8124, -3, 31}, {8147, -2, 31}, {8170, -1, 31},
};

s16 gViewRowStart[32][32] = {
    {
        0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 2, 3, 3, 3, 3,
        4, 4, 4, 4, 5, 5, 5, 5, 6, 6, 6, 6, 7, 7, 7, 7,
    },
    {
        16, 16, 16, 17, 17, 17, 18, 18, 19, 19, 19, 20, 20, 20, 21, 21,
        22, 22, 22, 23, 23, 23, 24, 24, 25, 25, 25, 26, 26, 26, 27, 27,
    },
    {
        40, 40, 41, 41, 43, 44, 44, 45, 46, 46, 47, 47, 49, 50, 50, 51,
        52, 52, 53, 53, 55, 56, 56, 57, 58, 58, 59, 59, 61, 62, 62, 63,
    },
    {
        88, 88, 89, 90, 91, 91, 92, 93, 94, 94, 95, 96, 97, 97, 98, 99,
        100, 100, 101, 102, 103, 103, 104, 105, 106, 106, 107, 108, 109, 109, 110, 111,
    },
    {
        136, 137, 138, 138, 140, 141, 141, 142, 144, 145, 146, 146, 148, 149, 149, 150,
        152, 153, 154, 154, 156, 157, 157, 158, 160, 161, 162, 162, 164, 165, 165, 166,
    },
    {
        200, 201, 202, 203, 204, 205, 206, 207, 209, 210, 211, 212, 213, 214, 215, 216,
        218, 219, 220, 221, 222, 223, 224, 225, 227, 228, 229, 230, 231, 232, 233, 234,
    },
    {
        272, 273, 274, 276, 278, 279, 281, 282, 284, 285, 286, 288, 290, 291, 293, 294,
        296, 297, 298, 300, 302, 303, 305, 306, 308, 309, 310, 312, 314, 315, 317, 318,
    },
    {
        368, 369, 371, 372, 375, 377, 378, 380, 382, 383, 385, 386, 389, 391, 392, 394,
        396, 397, 399, 400, 403, 405, 406, 408, 410, 411, 413, 414, 417, 419, 420, 422,
    },
    {
        480, 481, 483, 485, 486, 487, 489, 491, 493, 494, 496, 498, 499, 500, 502, 504,
        506, 507, 509, 511, 512, 513, 515, 517, 519, 520, 522, 524, 525, 526, 528, 530,
    },
    {
        584, 586, 587, 589, 592, 594, 596, 597, 600, 602, 603, 605, 608, 610, 612, 613,
        616, 618, 619, 621, 624, 626, 628, 629, 632, 634, 635, 637, 640, 642, 644, 645,
    },
    {
        712, 714, 716, 718, 721, 723, 725, 727, 730, 732, 734, 736, 739, 741, 743, 745,
        748, 750, 752, 754, 757, 759, 761, 763, 766, 768, 770, 772, 775, 777, 779, 781,
    },
    {
        856, 858, 860, 862, 864, 866, 868, 870, 873, 875, 877, 879, 881, 883, 885, 887,
        890, 892, 894, 896, 898, 900, 902, 904, 907, 909, 911, 913, 915, 917, 919, 921,
    },
    {
        992, 994, 996, 999, 1003, 1006, 1009, 1011, 1014, 1016, 1018, 1021, 1025, 1028, 1031, 1033,
        1036, 1038, 1040, 1043, 1047, 1050, 1053, 1055, 1058, 1060, 1062, 1065, 1069, 1072, 1075, 1077,
    },
    {
        1168, 1170, 1174, 1176, 1179, 1181, 1183, 1187, 1190, 1192, 1196, 1198, 1201, 1203, 1205, 1209,
        1212, 1214, 1218, 1220, 1223, 1225, 1227, 1231, 1234, 1236, 1240, 1242, 1245, 1247, 1249, 1253,
    },
    {
        1344, 1347, 1349, 1352, 1356, 1359, 1362, 1364, 1368, 1371, 1373, 1376, 1380, 1383, 1386, 1388,
        1392, 1395, 1397, 1400, 1404, 1407, 1410, 1412, 1416, 1419, 1421, 1424, 1428, 1431, 1434, 1436,
    },
    {
        1536, 1539, 1542, 1546, 1549, 1552, 1556, 1559, 1563, 1566, 1569, 1573, 1576, 1579, 1583, 1586,
        1590, 1593, 1596, 1600, 1603, 1606, 1610, 1613, 1617, 1620, 1623, 1627, 1630, 1633, 1637, 1640,
    },
    {
        1752, 1755, 1758, 1761, 1764, 1766, 1769, 1772, 1776, 1779, 1782, 1785, 1788, 1790, 1793, 1796,
        1800, 1803, 1806, 1809, 1812, 1814, 1817, 1820, 1824, 1827, 1830, 1833, 1836, 1838, 1841, 1844,
    },
    {
        1944, 1947, 1951, 1953, 1959, 1964, 1966, 1970, 1974, 1977, 1981, 1983, 1989, 1994, 1996, 2000,
        2004, 2007, 2011, 2013, 2019, 2024, 2026, 2030, 2034, 2037, 2041, 2043, 2049, 2054, 2056, 2060,
    },
    {
        2184, 2187, 2191, 2194, 2197, 2200, 2203, 2207, 2211, 2214, 2218, 2221, 2224, 2227, 2230, 2234,
        2238, 2241, 2245, 2248, 2251, 2254, 2257, 2261, 2265, 2268, 2272, 2275, 2278, 2281, 2284, 2288,
    },
    {
        2400, 2404, 2407, 2412, 2416, 2419, 2424, 2427, 2432, 2436, 2439, 2444, 2448, 2451, 2456, 2459,
        2464, 2468, 2471, 2476, 2480, 2483, 2488, 2491, 2496, 2500, 2503, 2508, 2512, 2515, 2520, 2523,
    },
    {
        2656, 2660, 2664, 2668, 2673, 2677, 2681, 2685, 2690, 2694, 2698, 2702, 2707, 2711, 2715, 2719,
        2724, 2728, 2732, 2736, 2741, 2745, 2749, 2753, 2758, 2762, 2766, 2770, 2775, 2779, 2783, 2787,
    },
    {
        2928, 2932, 2937, 2941, 2946, 2950, 2954, 2959, 2964, 2968, 2973, 2977, 2982, 2986, 2990, 2995,
        3000, 3004, 3009, 3013, 3018, 3022, 3026, 3031, 3036, 3040, 3045, 3049, 3054, 3058, 3062, 3067,
    },
    {
        3216, 3220, 3224, 3228, 3233, 3238, 3242, 3246, 3251, 3255, 3259, 3263, 3268, 3273, 3277, 3281,
        3286, 3290, 3294, 3298, 3303, 3308, 3312, 3316, 3321, 3325, 3329, 3333, 3338, 3343, 3347, 3351,
    },
    {
        3496, 3500, 3505, 3510, 3515, 3519, 3524, 3529, 3534, 3538, 3543, 3548, 3553, 3557, 3562, 3567,
        3572, 3576, 3581, 3586, 3591, 3595, 3600, 3605, 3610, 3614, 3619, 3624, 3629, 3633, 3638, 3643,
    },
    {
        3800, 3805, 3809, 3814, 3821, 3827, 3832, 3836, 3842, 3847, 3851, 3856, 3863, 3869, 3874, 3878,
        3884, 3889, 3893, 3898, 3905, 3911, 3916, 3920, 3926, 3931, 3935, 3940, 3947, 3953, 3958, 3962,
    },
    {
        4136, 4141, 4145, 4150, 4154, 4158, 4163, 4167, 4173, 4178, 4182, 4187, 4191, 4195, 4200, 4204,
        4210, 4215, 4219, 4224, 4228, 4232, 4237, 4241, 4247, 4252, 4256, 4261, 4265, 4269, 4274, 4278,
    },
    {
        4432, 4437, 4443, 4448, 4454, 4459, 4464, 4470, 4476, 4481, 4487, 4492, 4498, 4503, 4508, 4514,
        4520, 4525, 4531, 4536, 4542, 4547, 4552, 4558, 4564, 4569, 4575, 4580, 4586, 4591, 4596, 4602,
    },
    {
        4784, 4789, 4794, 4800, 4806, 4811, 4817, 4822, 4828, 4833, 4838, 4844, 4850, 4855, 4861, 4866,
        4872, 4877, 4882, 4888, 4894, 4899, 4905, 4910, 4916, 4921, 4926, 4932, 4938, 4943, 4949, 4954,
    },
    {
        5136, 5141, 5147, 5153, 5160, 5166, 5172, 5178, 5184, 5189, 5195, 5201, 5208, 5214, 5220, 5226,
        5232, 5237, 5243, 5249, 5256, 5262, 5268, 5274, 5280, 5285, 5291, 5297, 5304, 5310, 5316, 5322,
    },
    {
        5520, 5525, 5531, 5536, 5542, 5548, 5553, 5559, 5565, 5570, 5576, 5581, 5587, 5593, 5598, 5604,
        5610, 5615, 5621, 5626, 5632, 5638, 5643, 5649, 5655, 5660, 5666, 5671, 5677, 5683, 5688, 5694,
    },
    {
        5880, 5886, 5892, 5897, 5904, 5910, 5915, 5921, 5928, 5934, 5940, 5945, 5952, 5958, 5963, 5969,
        5976, 5982, 5988, 5993, 6000, 6006, 6011, 6017, 6024, 6030, 6036, 6041, 6048, 6054, 6059, 6065,
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    },
};

VECTOR gLastCameraPos = {0, 0, 0};

extern char gTextInside[];
extern char gTextBehind[];
extern char gTextRevolving[];
extern char gTextChaseCam[];

char *gViewNames[] = {gTextInside, gTextBehind, gTextRevolving, gTextChaseCam};

BufferEnvs gBufferEnvsUs[] = {
    {0, 0, 320, 240, {4, 8}, 0, 240, 0, 0},
    {320, 0, 320, 240, {4, 8}, 0, 240, 0, 0},
    {640, 0, 320, 240, {4, 8}, 0, 240, 0, 0},
    {0, 0, 320, 240, {2, 30}, 0, 180, 0, 0},
    {320, 0, 320, 240, {2, 30}, 0, 180, 0, 0},
    {640, 0, 320, 240, {2, 30}, 0, 180, 0, 0},
};

BufferEnvs gBufferEnvsEu[] = {
    {0, 0, 320, 256, {4, 18}, 314, 256, 0, 0},
    {320, 0, 320, 256, {4, 18}, 314, 256, 0, 0},
    {640, 0, 320, 256, {4, 18}, 314, 256, 0, 0},
    {0, 0, 320, 256, {2, 30}, 314, 180, 0, 0},
    {320, 0, 320, 256, {2, 30}, 314, 180, 0, 0},
    {640, 0, 320, 256, {2, 30}, 314, 180, 0, 0},
};

DrawStep gDrawStepsResults[] = {
    {0, 0, 0, 1, NULL},
    {1, 1, 0, 1, NULL},
    {-1, -1, 0, 0, NULL},
};

DrawStep gDrawStepsNormal[] = {
    {0, 0, 0, 1, NULL},
    {1, 1, 0, 1, NULL},
    {2, 2, 0, 1, NULL},
    {-1, -1, 0, 0, NULL},
};

void clearScreenTile(void);

DrawStep gDrawStepsChase[] = {
    {0, 0, 0, 1, clearScreenTile},
    {0, 6, 4, 7, NULL},
    {1, 1, 0, 1, clearScreenTile},
    {1, 7, 4, 7, NULL},
    {2, 2, 0, 1, clearScreenTile},
    {2, 8, 4, 7, NULL},
    {-1, -1, 0, 0, NULL},
};

s16 gPulseLevels[] = {0, 1, 2, 3, 2, 1};

s16 gDepthFades[] = {
    0, 256, 512, 768, 1824, 2280, 2536, 2792, 0, 0, 1, 1, 0, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 3, 3, 2, 2, 3, 2,
    2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 0,
};

s16 gDepthFadesSubway[] = {0, 256, 512, 700, 1024, 2048, 3072, 3500};

