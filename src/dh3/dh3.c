#include "common.h"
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

INCLUDE_RODATA("asm/dh3/nonmatchings/dh3", D_80086BD8);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B54E4);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B54E8);

extern s16 D_800B5D84;
extern s16 gFrameIndex;
extern s16 D_800B631C;
extern s16 gChaseState;
extern Unk800B615C *gSpawners;
extern s16 gJointsReady;
extern s16 D_800B5F04;
extern s16 gSoundsLoaded;
extern s16 gDispOnDelay;
extern s16 D_800B61C4;
extern s16 gSoundBank;
extern s16 gLoadingScreen;
extern s32 D_800B6644;
extern s16 gCdAudioState;
extern s16 gDispOffsetY;
extern s16 gButtonMap;
void startBootLoadTask(void);

void initGameTask(void) {
    SVECTOR unused;

    D_800B5D84 = -1;
    SsUtReverbOff();
    gFrameIndex = 0;
    SetRCnt(0xF2000001, 0x2000, 0x2000);
    StartRCnt(0xF2000001);
    SetRCnt(0xF2000000, 0x2000, 0x2000);
    StartRCnt(0xF2000000);
    initVoices();
    func_80053A64();
    initGlowTables();
    SetFogFar(0x10400, 0xFF);
    gSaveData = (Unk800B6614 *)0x80011000;
    gOptions = (Unk800B61A4 *)&gSaveData->maps[gSaveData->currentPlayer][0x2D0];
    copyToPlayerSave();
    func_80053AA8();
    D_800B631C = 0;
    gChaseState = 0;
    gGameMode = 2;
    gSpawners = (Unk800B615C *)0x80013000;
    gJointsReady = 0;
    D_800B5F04 = 0;
    gSoundsLoaded = 0;
    gDispOnDelay = 0;
    resetLevel();
    gLoadedLevel = gLevel;
    StartPAD();
    gMaxFrameStep = 3;
    D_800B61C4 = -1;
    gSoundBank = randRange(6);
    gLoadingScreen = 0;
    gEndReason = 0;
    gButtonMap = gSaveData->maps[gSaveData->currentPlayer][0x19] + 3;
    D_800B6644 = 3;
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
} Unk8001E8D8;

extern s16 gWallLineCount;
s32 SquareRoot0(s32 a);

void initWallLines(void) {
    Unk8001E8D8 *e;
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
        e = &((Unk8001E8D8 *)gWallLines)[i];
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
        v = ((Unk8001E8D8 *)gWallLines)[i].x0 - bx - 0x100;
        if (v < 0) {
            ((Unk8001E8D8 *)gWallLines)[i].x0 = 0;
        } else {
            ((Unk8001E8D8 *)gWallLines)[i].x0 = v;
        }
        v = ((Unk8001E8D8 *)gWallLines)[i].x1 - bx - 0x100;
        if (v < 0) {
            ((Unk8001E8D8 *)gWallLines)[i].x1 = 0;
        } else {
            ((Unk8001E8D8 *)gWallLines)[i].x1 = v;
        }
        v = ((Unk8001E8D8 *)gWallLines)[i].y0 - by - 0x100;
        if (v < 0) {
            ((Unk8001E8D8 *)gWallLines)[i].y0 = 0;
        } else {
            ((Unk8001E8D8 *)gWallLines)[i].y0 = v;
        }
        v = ((Unk8001E8D8 *)gWallLines)[i].y1 - by - 0x100;
        if (v < 0) {
            ((Unk8001E8D8 *)gWallLines)[i].y1 = 0;
        } else {
            ((Unk8001E8D8 *)gWallLines)[i].y1 = v;
        }
        if (((Unk8001E8D8 *)gWallLines)[i].x0 > 0xFFF) {
            ((Unk8001E8D8 *)gWallLines)[i].x0 = 0xFFF;
        }
        if (((Unk8001E8D8 *)gWallLines)[i].x1 > 0xFFF) {
            ((Unk8001E8D8 *)gWallLines)[i].x1 = 0xFFF;
        }
        if (((Unk8001E8D8 *)gWallLines)[i].y0 > 0xFFF) {
            ((Unk8001E8D8 *)gWallLines)[i].y0 = 0xFFF;
        }
        if (((Unk8001E8D8 *)gWallLines)[i].y1 > 0xFFF) {
            ((Unk8001E8D8 *)gWallLines)[i].y1 = 0xFFF;
        }
        dx = ((Unk8001E8D8 *)gWallLines)[i].x1 - ((Unk8001E8D8 *)gWallLines)[i].x0;
        dy = ((Unk8001E8D8 *)gWallLines)[i].y1 - ((Unk8001E8D8 *)gWallLines)[i].y0;
        ((Unk8001E8D8 *)gWallLines)[i].len = (dx * dx + dy * dy) >> 12;
    }
}

typedef struct {
    u8 pad0[8];
    s16 type;
    u8 padA[6];
    VECTOR pos;
    SVECTOR rot;
    u8 pad28[0x28];
    VECTOR world;
    u8 pad60[4];
    VECTOR probe[4];
} Unk8001EECC;

typedef struct {
    u16 x0;
    u16 z0;
    u16 x1;
    u16 z1;
    s32 length;
    s32 unkC;
} Unk8001EECC_Edge;

s16 collideWallLine(s16 id, Unk8001EECC *p, s16 i) {
    VECTOR a;
    VECTOR b;
    s32 x0 = ((Unk8001EECC_Edge *)gWallLines)[id].x0;
    s32 z0 = ((Unk8001EECC_Edge *)gWallLines)[id].z0;
    s32 x1 = ((Unk8001EECC_Edge *)gWallLines)[id].x1;
    s32 z1 = ((Unk8001EECC_Edge *)gWallLines)[id].z1;
    s32 fx = p->probe[i].vx & 0xFFF;
    s32 fz = p->probe[i].vz & 0xFFF;
    s32 dist;
    s32 length;
    s32 px;
    s32 pz;
    s16 diff;
    s16 turn;
    s32 step;

    a.vx = x0 + (p->probe[i].vx & ~0xFFF);
    a.vz = z0 + (p->probe[i].vz & ~0xFFF);
    a.vy = (s16)getGroundHeight(&a);
    b.vx = x1 + (p->probe[i].vx & ~0xFFF);
    b.vz = z1 + (p->probe[i].vz & ~0xFFF);
    b.vy = (s16)getGroundHeight(&b);
    if ((z0 - fz) * (x1 - x0) < (x0 - fx) * (z1 - z0)) {
        dist = ((z0 - fz) * (z0 - z1) - (x0 - fx) * (x1 - x0)) >> 12;
        length = ((Unk8001EECC_Edge *)gWallLines)[id].length;
        if (dist <= length && dist >= 0) {
            px = x0 + dist * (x1 - x0) / length - fx;
            pz = z0 + dist * (z1 - z0) / length - fz;
            p->world.vx = ((px * 4100 >> 12) + p->pos.vx) << 5;
            p->world.vz = ((pz * 4100 >> 12) + p->pos.vz) << 5;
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
            playCrashSound(&p->pos, *(s16 *)&p->padA[4]);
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

void collideCarWallLines(Unk8001F1DC *p) {
    Unk80092480 *m = &gCarStats[p->type];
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
            p->pos.vx = p->world.vx >> 5;
            p->pos.vy = p->world.vy >> 5;
            p->pos.vz = p->world.vz >> 5;
            while (i-- != 0 && hit == 0) {
                gTempPos.vx = m->pts[i].vx;
                gTempPos.vy = m->pts[i].vy;
                gTempPos.vz = m->pts[i].vz;
                transformPoint32(&p->rot, &gTempPos, &p->pos, &p->probe[i]);
                x = (p->probe[i].vx & 0xFFF) >> 8;
                z = (p->probe[i].vz & 0xFFF) >> 8;
                c = ((MapBlock *)gWallLineGrid)[gMapBlocks[((p->probe[i].vx >> 12) & 0x3F) + ((p->probe[i].vz >> 6) & 0x1FC0)].id].cells[x + (z << 4)];
                if (c != 0) {
                    hit = collideWallLine(c - 1, (Unk8001EECC *)p, i);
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

typedef struct {
    VECTOR pos;
    u8 pad10[0x10];
} Unk801F83F8;

extern Unk801F83F8 D_801F83F8[];
extern SVECTOR gMapViewPos;

void setBlockOrigins(void) {
    s32 i, j;

    for (i = 5; i != -1; i--) {
        for (j = 5; j != -1; j--) {
            gRelPos.vx = (j << 12) - gMapViewPos.vx;
            gRelPos.vy = -gMapViewPos.vy;
            gRelPos.vz = (i << 12) - gMapViewPos.vz;
            ApplyMatrix(&gViewMatrix, &gRelPos, &D_801F83F8[j + i * 6].pos);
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
    Unk800B62C4 *cell;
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
extern s16 D_800B56A0;
extern s16 D_800B6354;
extern s32 gFrameCount;
extern SVECTOR D_800B54E8;
extern SVECTOR gZeroVec;
extern SVECTOR gMapViewPos;
void updateMapView(void) {
    s16 x, y, z;
    SVECTOR v = D_800B54E8;

    gCurTask->r = (gFrameCount & 3) * 0x40;
    gTempPos.vx = 0;
    D_800B56A0 = 0;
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
    D_800B6354 = 1;
    SetRotMatrix(&gViewMatrix);
    SetTransMatrix(&gViewMatrix);
}

extern SVECTOR D_800B54E8;
extern s16 D_800B56A0;
extern SVECTOR gTempPos;
extern SVECTOR gCameraRot;
extern SVECTOR gZeroVec;
extern SVECTOR gTempPos2;
extern VECTOR gCameraPos;
extern SVECTOR gMapViewPos;
extern MATRIX gViewMatrix;
extern s16 D_800B6354;
void applyMapView(void);
void setBlockOrigins(void);
extern void SetGeomScreen(s32 a);
extern void SetFogNear(s32 a, s32 h);
extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);

void updateMapViewTopDown(void) {
    SVECTOR v = D_800B54E8;
    s16 x;
    s16 y;
    s16 z;

    D_800B56A0 = 0;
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
    D_800B6354 = 0;
}

typedef struct {
    Unk80030328_Face *faces;
    u8 hasSpawner;
    u8 backCount;
    u8 quadCount;
    u8 otherCount;
    s32 pad8;
} Unk80020B40_Cell;

typedef struct {
    Unk80020B40_Cell *cells;
    u8 pad4[2];
    u8 id;
    u8 used;
} Unk80020B40_Block;

typedef struct {
    MATRIX m;
} Unk801F83E4;

extern SVECTOR D_800B54E8;
extern s16 D_800B56A0;
extern Unk80030328_Face *(*gDrawFuncsFaded[])();
extern Unk80030328_Face *(*gDrawFuncs[])();
extern u16 gViewHalfAnglesNormal[];
extern u16 *gViewHalfAngles;
extern Unk80020B40_Block *gCurMapBlock;
extern s16 D_800B6094;
extern s16 gBlockCell;
extern MATRIX gBlockOrigins[];
Unk80030328_Face *drawFadedQuads(u8 n, Unk80030328_Face *f);
Unk80030328_Face *drawQuads(u8 n, Unk80030328_Face *f);
Unk80030328_Face *drawQuadsTwoSidedBack(u8 n, Unk80030328_Face *f);
void applyMapView(void);
void setBlockOrigins(void);
void runSpawners(s16 x, s16 z, void *arg);

// NON_MATCHING: registers only: ox/oz are spilled to the stack and cellX/cellZ kept in s7/s8, the original does the reverse
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh3/nonmatchings/dh3", drawMapTask);
#else

extern Unk80030328_Face *(*gNearDrawFuncsFaded[])();
extern Unk80030328_Face *(*gNearDrawFuncs[])();
extern s32 D_800B6244;
extern s16 D_800B6354;
extern u8 D_800B54F0[];
Unk80030328_Face *drawFadedQuadsTwoSided(u8 n, Unk80030328_Face *f);
void drawMapTopDown(void);
void drawFarBlocks(void);
s32 func_8007F57C(void);
void func_8007F58C();

void drawMapTask(void) {
    Unk80030328_Face *(**draw)();
    u16 cellX;
    u16 cellZ;
    Unk80030328_Face *(*drawAll)();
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
    Unk80020B40_Cell *cell;
    Unk80030328_Face *f;
    Unk80030328_Face *(**near)();

    if ((u32)((u8 *)gNextRawFT4 - gRawFT4Start) > 0xFC7F) {
        return;
    }
    D_800B6244 = func_8007F57C();
    func_8007F58C(0x1F800350);
    if (D_800B6354 == 0) {
        drawMapTopDown();
    } else {
        gCurTask->r = (gFrameCount & 3) * 0x40;
        D_800B56A0 = 0;
        gTempPos.vx = 0;
        gTempPos.vz = 0;
        gTempPos.vy = -gCameraRotY;
        transformPoint(&gTempPos, (SVECTOR *)D_800B54F0, &gZeroVec, &gTempPos2);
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
            gCurMapBlock = &((Unk80020B40_Block *)gMapBlocks)[((x >> 3) & 0x3F) + ((z & 0x3F8) << 3)];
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
                gCurMapBlock = &((Unk80020B40_Block *)gMapBlocks)[((x >> 3) & 0x3F) + ((z & 0x3F8) << 3)];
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
            gCurMapBlock = &((Unk80020B40_Block *)gMapBlocks)[((x >> 3) & 0x3F) + ((z & 0x3F8) << 3)];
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
                    gCurMapBlock = &((Unk80020B40_Block *)gMapBlocks)[((x >> 3) & 0x3F) + ((z & 0x3F8) << 3)];
                    cell = &gCurMapBlock->cells[((z & 7) << 3) | (x & 7)];
                    D_800B6094 = gCurMapBlock->id;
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
                    gCurMapBlock = &((Unk80020B40_Block *)gMapBlocks)[((x >> 3) & 0x3F) + ((z & 0x3F8) << 3)];
                    cell = &gCurMapBlock->cells[((z & 7) << 3) | (x & 7)];
                    D_800B6094 = gCurMapBlock->id;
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
    func_8007F58C(D_800B6244);
}
#endif

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B54F0);

SVECTOR gChaseCamOffset = { 0, 320, -800, 0 };

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5504);

void drawMapTopDown(void) {
    SVECTOR v = D_800B54E8;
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
    Unk80020B40_Cell *cell;
    Unk80030328_Face *f;
    Unk80030328_Face *(**draw)();
    Unk80030328_Face *(*drawAll)();

    D_800B56A0 = 0;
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
            gCurMapBlock = &((Unk80020B40_Block *)gMapBlocks)[((x >> 3) & 0x3F) + ((z & 0x3F8) << 3)];
            D_800B6094 = gCurMapBlock->id;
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

extern SVECTOR D_800B56C0;
extern VECTOR D_80087AE4;
extern VECTOR D_80087AF4;
extern s16 gUprightAxesSet;

typedef struct Unk800210B8_Face {
    u8 pad0[0x14];
    void (*fn)(struct Unk800210B8_Face *);
    s32 unk18;
} Unk800210B8_Face;

typedef struct {
    SVECTOR *verts;
    s16 nvert;
    s16 nface;
    Unk800210B8_Face faces[1];
} Unk800210B8_Model;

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
    if ((u32)((u8 *)gNextPrim - gPrimStart) >= 0xD800 - (s16)(((Unk800210B8_Model *)a)->nface + 20) * 40) {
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
        a = (void *)D_801FAB9C;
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
        ScaleMatrix(&gTempMatrix, &D_80087AF4);
    } else {
        ScaleMatrix(&gTempMatrix, &D_80087AE4);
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
    RotTransPers(&D_800B56C0, (s32 *)gProjectedXy, &gGteP, &gGteFlag);
    gDrawOtz = gTempVec2.vz >> 2;
    if (gDrawOtz < 0) {
        gDrawOtz = 0;
    }
    a = ((Unk800210B8_Model *)a)->faces;
    gUprightAxesSet = 0;
    while (((Unk800210B8_Face *)a)->fn != NULL) {
        ((Unk800210B8_Face *)a)->fn(a);
        a = (Unk800210B8_Face *)a + 1;
    }
    PopMatrix();
    return gDrawOtz;
}

typedef struct {
    SVECTOR *v[4];
    u16 col;
    u16 flags;
    s32 drawFunc;
    s32 unk18;
} Unk80021518_Face;

typedef struct {
    SVECTOR *verts;
    s16 nvert;
    s16 nface;
    Unk80021518_Face faces[1];
} Unk80021518_Model;

extern void (*gScreenDrawFuncs[])(Unk80021518_Face *f);

void drawModelOnScreen(Unk80021518_Face *f, s16 *screen, SVECTOR *rot, u16 scale, s16 flag) {
    VECTOR unused;
    VECTOR sc;
    s16 s = scale;

    if (f == NULL) {
        return;
    }
    if ((u32)((u8 *)gNextPrim - gPrimStart) >= 0xD800 - (s16)(((Unk80021518_Model *)f)->nface + 20) * 40) {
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
    f = ((Unk80021518_Model *)f)->faces;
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
} Unk80021704_Face;

void drawFarBlock(s16 idx, s32 draw, VECTOR *pos) {
    Unk80021704_Face *f;

    if (draw) {
        gRelPos.vx = pos->vx - gCameraPos.vx;
        gRelPos.vy = pos->vy - gCameraPos.vy;
        gRelPos.vz = pos->vz - gCameraPos.vz;
        PushMatrix();
        ApplyMatrix(&gViewMatrix, &gRelPos, &gTempVec);
        SetRotMatrix(&gViewMatrix);
        TransMatrix(&gTempMatrix, &gTempVec);
        SetTransMatrix(&gTempMatrix);
        f = (Unk80021704_Face *)gFarBlocks[idx];
        if (f != (Unk80021704_Face *)-1) {
            do {
                gFarDrawFuncs[f->flags & 0x1F](f);
            } while (!((f++)->flags & 0x80));
        }
        PopMatrix();
    }
}

extern VECTOR D_80086BD8;

s32 drawFlatMesh(Unk80021854_Prim *p, VECTOR *pos, SVECTOR *ang) {
    s16 sxy[2];
    VECTOR scale = D_80086BD8;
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
    p = (Unk80021854_Prim *)((u8 *)p + 8);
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
} Unk80021AFC;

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
    a.vx = ((Unk80021AFC *)p)->size.vx >> 12;
    a.vz = ((Unk80021AFC *)p)->size.vz >> 12;
    a.vy = 0;
    b.vx = ((Unk80021AFC *)p)->size.vx >> 12;
    b.vz = ((Unk80021AFC *)p)->size.vz >> 12;
    h = ((Unk80021AFC *)p)->pos.vy - getGroundHeight(&((Unk80021AFC *)p)->pos);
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
    gRelPos.vx = ((Unk80021AFC *)p)->pos.vx - gCameraPos.vx;
    gRelPos.vy = getGroundHeight(&((Unk80021AFC *)p)->pos) - gCameraPos.vy;
    gRelPos.vz = ((Unk80021AFC *)p)->pos.vz - gCameraPos.vz;
    gTempPos.vx = 0;
    gTempPos.vz = 0;
    gTempPos.vy = ((Unk80021AFC *)p)->rot.vy;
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
    Unk80021FC4_Src *src = (Unk80021FC4_Src *)gTaskPtrs1[3]->vals;
    Unk80021FC4 *p = (Unk80021FC4 *)gCurTask->vals;
    VECTOR v;

    v.vx = src->pos.vx;
    v.vy = src->pos.vy;
    v.vz = src->pos.vz;
    transformPoint32(&p->rot, &p->vel, &v, &gCameraPos);
    p->vel.vz -= gFrameStep * 16;
    p->rot.vy += gFrameStep * 3;
    gCameraPos.vy = (s16)getGroundHeight(&gCameraPos) + p->camHeight;
    p->camHeight = stepTowards(p->camHeight, 0x200, gFrameStep * 10);
    lookAtAngles32(&v, &gCameraPos, &gCameraRot);
    updateViewMatrix();
    updateMapView();
}

typedef struct {
    u8 pad0[0x1C];
    s16 orbitRotX;
    s16 orbitRotY;
    s16 orbitRotZ;
    s16 pad22;
    s16 orbitOfsX;
    s16 orbitOfsY;
    s16 orbitOfsZ;
    s16 pad2A;
    struct Task *target;
    u8 pad30[0x3A];
    s16 unk6A;
    s16 pad6C;
    s16 unk6E;
    s16 unk70;
    s16 camHeight;
} Unk800220D0;

void orbitCameraTask(void);

void startOrbitCamera(void) {
    Unk800220D0 *p = (Unk800220D0 *)gTaskPtrs1[0]->vals;

    gTaskPtrs1[0]->saved = gTaskPtrs1[0]->func;
    gTaskPtrs1[0]->func = orbitCameraTask;
    p->unk6A = 0x20;
    p->orbitRotX = 0;
    p->orbitRotZ = 0;
    p->orbitRotY = randRange(0x1000);
    p->unk70 = 0;
    p->camHeight = 0x3FF;
    p->orbitOfsX = 0;
    p->orbitOfsY = 0;
    p->orbitOfsZ = -0x400;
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

typedef struct {
    u8 pad0[0x1C];
    SVECTOR rot;
} Unk800224B4;

extern s16 isLineClear(VECTOR *a, VECTOR *b);

void crashCameraTask(void) {
    Unk800224B4 *v = (Unk800224B4 *)gCurTask->vals;
    VECTOR unused;
    SVECTOR s;

    s.vz = 0x400;
    s.vx = 0;
    s.vy = 0;
    transformPoint32(&v->rot, &s, &gPlayerCar->pos, &gCameraPos);
    gCameraPos.vy += gCurTask->args[0] * 8;
    if (isLineClear(&gCameraPos, &gPlayerCar->pos) == 0) {
        crashCameraHoldTask();
        gCurTask->func = crashCameraHoldTask;
        return;
    }
    v->rot.vy += gFrameStep * 16;
    lookAtAngles32(&gPlayerCar->pos, &gCameraPos, &gCameraRot);
    gPlayerCar->externalView = -1;
    updateViewMatrix();
    updateMapView();
    if ((gCurTask->args[0] += gFrameStep) >= 0x47) {
        gCurTask->func = crashCameraHoldTask;
    }
}

typedef struct {
    u8 pad0[0x196];
    s16 externalView;
} Unk80022604_Obj;

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
} Unk80022604;

void bombCameraTask(void) {
    SVECTOR rot;
    VECTOR v;
    Unk80022604 *p;

    if (gTaskPtrs1[23] != NULL) {
        p = (Unk80022604 *)gTaskPtrs1[23]->vals;
        gCameraPos.vy = p->pos.vy + 0x200;
        gCameraPos.vx = p->pos.vx + 0x100;
        gCameraPos.vz = p->pos.vz - 0x800;
        lookAtAngles32(&p->pos, &gCameraPos, &gCameraRot);
    }
    if (gTaskPtrs1[3] != NULL) {
        ((Unk80022604_Obj *)gTaskPtrs1[3]->vals)->externalView = -1;
    }
    updateViewMatrix();
    updateMapView();
}

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
} Unk800226B4_T;

typedef struct {
    u8 pad0[0x1C];
    SVECTOR rot;
} Unk800226B4;

void heliCameraTask(void) {
    VECTOR unused;
    SVECTOR v;
    Unk800226B4 *p = (Unk800226B4 *)gCurTask->vals;
    Unk800226B4_T *t = (Unk800226B4_T *)gTaskPtrs1[9]->vals;

    v.vz = 0x800;
    v.vx = 0;
    v.vy = 0x140;
    transformPoint32(&p->rot, &v, &t->pos, &gCameraPos);
    p->rot.vy += gFrameStep * 16;
    lookAtAngles32(&t->pos, &gCameraPos, &gCameraRot);
    gPlayerCar->externalView = -1;
    updateViewMatrix();
    updateMapView();
}

typedef struct {
    VECTOR pos;
    u8 pad10[0xC];
    SVECTOR rot;
} Unk8002276C;

void startCrashCamera(void) {
    SVECTOR v = { 0, 0, 0x1000 };
    s32 n;
    VECTOR a;
    VECTOR b;
    Unk8002276C *p = (Unk8002276C *)gTaskPtrs1[0]->vals;

    p->rot.vy = gPlayerCar->rotY + 0x800;
    p->rot.vx = 0;
    p->rot.vz = 0;
    n = gPlayerCar->velX + gPlayerCar->velZ;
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

typedef struct {
    VECTOR pos;
    SVECTOR rot;
    u8 pad18[0x68];
    SVECTOR aim;
} Unk800229C4;

extern VECTOR gLastCameraPos;

void updateChaseCamera(Unk800229C4 *v, Unk800B659C *t) {
    s32 a;

    gChaseCamOffset.vz = -(gPlayerCar->sizeZ >> 12) - 600;
    gChaseCamOffset.vy = (gPlayerCar->sizeY >> 12) + 100;
    v->aim.vy -= ((s16)((v->aim.vy - t->rotY) << 4) >> 4) / 8;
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

typedef struct {
    u8 pad0[8];
    s16 type;
    u8 padA[6];
    VECTOR pos;
    SVECTOR rot;
    u8 pad28[8];
    s32 sizeZ;
    u8 pad34[0x78];
    SVECTOR tilt;
    u8 padB4[0xE2];
    s16 externalView;
} Unk80022C50_T;

typedef struct {
    VECTOR pos;
    SVECTOR rot;
    u8 pad18[0x60];
    s16 orbitYaw;
    s16 orbitTurn;
    s16 orbitTarget;
} Unk80022C50;

extern VECTOR gTempVec2;
extern s16 gDrawView;
extern s16 D_800B5FE4;
extern u16 gPlayerCameraYaw;
extern s16 gLoadedLevel;
extern s32 gCameraTargetTask;
void updateMapViewTopDown(void);
void updateMapView(void);
void scoreTask(void);

void updatePlayerCamera(void) {
    Unk80022C50_T *t = (Unk80022C50_T *)((struct Task *)gCameraTargetTask)->vals;
    Unk80022C50 *v = (Unk80022C50 *)gCurTask->vals;
    Unk80092480 *row = &gCarStats[t->type];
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
        gCameraRot.vy = -gPlayerCar->rotY;
        updateViewMatrix();
        updateMapViewTopDown();
        return;
    }
    transformPoint32(&t->rot, &a, &t->pos, &gTempVec2);
    t->externalView = -1;
    if (gOptions->view == 6) {
        updateChaseCamera((Unk800229C4 *)v, (Unk800B659C *)t);
        gPlayerCameraYaw = v->rot.vy;
    } else if (gOptions->view == 7) {
        n = 7;
        do {
            gTempPos.vx = 0;
            gTempPos.vz = 0;
            D_800B5FE4 += gFrameStep;
            gTempPos.vy = D_800B5FE4 * 4;
            transformPoint32(&gTempPos, &c, &t->pos, &v->pos);
            if (isLineClear(&v->pos, &gPlayerCar->pos)) {
                break;
            }
            D_800B5FE4 = randRange(0x1000);
            if (n == 0) {
                gOptions->view = 5;
            }
        } while (n--);
        lookAtAngles32(&t->pos, &v->pos, &v->rot);
        if (*(volatile s32 *)&gPad2Mapped & gMaskUp[3]) {
            c.vz += 0x10;
        }
        if (*(volatile s32 *)&gPad2Mapped & gMaskUp[2]) {
            c.vz -= 0x10;
        }
        if (*(volatile s32 *)&gPad2Mapped & gMaskUp[0]) {
            c.vy += 0x10;
        }
        if (*(volatile s32 *)&gPad2Mapped & gMaskUp[1]) {
            c.vy -= 0x10;
        }
        gPlayerCameraYaw = v->rot.vy;
    } else if (gOptions->view == 8) {
        ang = v->orbitTarget - 0x800;
        ang -= gPlayerCar->rotY;
        ang = (s16)(ang << 4) >> 4;
        if (ABS(ang) > 0x200) {
            v->orbitTarget = gPlayerCar->rotY + 0x800;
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
        d.vz = (t->sizeZ >> 12) - 300;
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
    Unk800B61A4 *p = gOptions;
    s16 max = 8;

    p->view++;
    if (p->extraView != 0) {
        max = 9;
    }
    if (p->view == max) {
        p->view = 5;
    }
}

typedef struct {
    s32 unk0;
    u8 pad4[0x14];
    void (*update)();
    u8 pad1C[0x4A];
    s16 unk66;
    u8 pad68[0x16];
    s16 labelTime;
} Unk800231EC;

extern s32 gCameraTargetTask;
extern char *D_800915D0[];

void cameraTask(void) {
    Unk800231EC *p = (Unk800231EC *)gCurTask->vals;
    s16 y;

    if (gCameraTargetTask != 0) {
        if (p->labelTime != 0) {
            p->labelTime--;
            y = 0xE6;
            if (gSaveData->usRelease != 0) {
                y = 0xD0;
            }
            drawText(0xF0, y, getText(D_800915D0[gOptions->view]), 0x708, 0x320, gColorGreen, gColorGreen);
        }
        if (gMaskTriangle & ((volatile s32 *)gPadPressedMapped)[0]) {
            nextView();
            p->labelTime = 30;
            p->unk0 += 5000;
        }
        p->unk66++;
        p->update();
    }
}

typedef struct {
    u8 pad0[0x18];
    void (*update)(void);
    u8 pad1C[0x4A];
    s16 unk66;
    u8 pad68[0xE];
    s16 unk76;
    u8 pad78[8];
    s16 unk80;
    s16 unk82;
    s16 unk84;
} Unk80023310;

void updatePlayerCamera(void);
void cameraTask(void);

void cameraInitTask(void) {
    Unk80023310 *d = (Unk80023310 *)gCurTask->vals;

    d->unk80 = 0;
    d->unk84 = 0;
    d->unk82 = 0;
    d->unk76 = 1;
    d->update = updatePlayerCamera;
    d->unk66 = 0;
    cameraTask();
    updateViewMatrix();
    gCurTask->func = cameraTask;
}

typedef struct {
    u8 pad0[0x68];
    VECTOR posFx;
    u8 pad78[0x34];
    s16 camHeight;
    s16 time;
} Unk80023374;

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
} Unk80023374_T;

extern VECTOR gTempPos3;

void updateMapView(void);

void introCameraTask(void) {
    Unk80023374_T *t = (Unk80023374_T *)gTaskPtrs1[3]->vals;
    Unk80023374 *p = (Unk80023374 *)gTaskPtrs1[9]->vals;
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
    s16 padA6;
    s32 landY;
    s16 camHeight;
    s16 time;
    SVECTOR heading;
    s16 unkB8;
    s16 voice;
} Unk80023694;

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
} Unk80023694_T;

extern s16 D_800B631C;

s16 randRange(s32);
void introHeliTask(void);

void introHeliInitTask(void) {
    Unk80023694_T *t = (Unk80023694_T *)gTaskPtrs1[3]->vals;
    Unk80023694 *p = (Unk80023694 *)gCurTask->vals;
    SVECTOR v = { 200, 0, 0x3000 };

    gPlayerCar->cutscene = -1;
    p->unkB8 = 0x3000;
    p->heading.vy = gStartAngle;
    if (D_800B631C != 0) {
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
    if (D_800B631C != 0) {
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
    gSoundReq.unk12 = 0x3FFF;
    gSoundReq.pitch = 0x1000;
    gSoundReq.unk16 = 0;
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
} Unk8002391C_Child;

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
    Unk80023694_T *t = (Unk80023694_T *)gTaskPtrs1[3]->vals;
    Unk80023694 *p = (Unk80023694 *)gCurTask->vals;
    SVECTOR a = { 0, 500, 0x154 };
    SVECTOR b = { 0, 0, 0x7800 };
    VECTOR out;
    VECTOR pos;
    SVECTOR v = { 0, 0, 0x200 };
    s16 hidden;
    s16 step;
    Unk8002391C_Child *q;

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
        drawFlatMesh((Unk80021854_Prim *)gRotorModel, &out, &gTempPos);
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
    if (distanceXZ32(&t->pos, &gTempVec2) < 2400 && D_800B631C == 0) {
        p->slowing = -1;
    }
    if (p->posFx.vy == p->landY && p->swayAngles.pad == 0 && p->moveVel.vz == 0) {
        p->swayAngles.pad = 1;
        q = (Unk8002391C_Child *)createPlainTask(walkersInitTask, 0x1C0)->vals;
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

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
    SVECTOR rot;
} Unk80024150_Q;

typedef struct {
    u8 pad0[0x1C];
    s16 orbitRotX;
    s16 orbitRotY;
    s16 orbitRotZ;
    s16 pad22;
    s16 orbitOfsX;
    s16 orbitOfsY;
    s16 orbitOfsZ;
    s16 pad2A;
    struct Task *target;
    u8 pad30[0x3A];
    s16 unk6A;
    s16 pad6C;
    s16 unk6E;
    s16 unk70;
    s16 camHeight;
    s16 pad74[2];
    s16 orbitYaw;
    s16 orbitTurn;
    s16 orbitTarget;
    s16 pad7E;
    u8 pad80[8];
    s32 targetPosX;
    s32 targetPosY;
    s32 targetPosZ;
} Unk80024150_R;

extern SVECTOR D_800B5548;
extern SVECTOR D_800B5550;

void walkersTask(void);

void walkersInitTask(void) {
    Unk80024150 *p = (Unk80024150 *)gCurTask->vals;
    Unk80024150_Q *q = (Unk80024150_Q *)gTaskPtrs1[3]->vals;
    Unk80024150_R *r = (Unk80024150_R *)gTaskPtrs1[0]->vals;
    SVECTOR a = D_800B5548;
    SVECTOR b = D_800B5550;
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
    r->targetPosX = gPlayerCar->pos.vx;
    r->targetPosY = gPlayerCar->pos.vy;
    r->targetPosZ = gPlayerCar->pos.vz;
    r->orbitRotX = 0;
    r->orbitRotZ = 0;
    r->orbitRotY = angleXZ32(&p->v90, &p->v80);
    r->orbitOfsX = 0;
    r->orbitOfsY = 0;
    r->orbitOfsZ = -0x400;
    r->unk6E = 0x3C;
    r->unk70 = 5;
    r->camHeight = 0xC8;
    r->orbitYaw = 0;
    r->orbitTurn = 0;
    r->orbitTarget = 0;
    r->target = gCurTask;
    gCurTask->func = walkersTask;
}

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5548);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5550);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5568);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5570);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5578);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5580);

SVECTOR gSlopeAccel = {0, 0, 0, 0};

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5590);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", gTextN);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", gTextBonuses);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B55AC);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B55B4);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B55BC);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B55C4);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B55C8);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B55CC);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B55D4);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B55DC);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5604);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5608);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5610);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5618);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5620);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5628);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5630);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", gTextBonus);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5640);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5648);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", gTextTime);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5658);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5660);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5668);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5670);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5674);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B567C);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", gTextNewCar);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", gTextLoading);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", gTrafficLightA);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B56A0);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", gLastFrameCount);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", gFlipCount);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B56B0);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", gTrafficDelay);

s16 getPressedButtons(void) {
    return *(volatile s32 *)gPadPressedMapped;
}

typedef struct {
    u8 data[0x28];
} Unk8019990C_Poly;

typedef struct {
    u32 unk0;
    Unk8019990C_Poly polys[2000];
    u8 pad[0x1020];
} Unk80199908;

extern Unk80199908 D_80199908[2];

void initRawFT4Bufs(void) {
    s16 i;
    s16 j;
    Unk8019990C_Poly *p;

    i = 1;
    do {
        j = 1999;
        do {
            p = &D_80199908[i].polys[j];
            SetPolyFT4(p);
            SetShadeTex(p, 1);
        } while (j--);
    } while (i--);
}

typedef struct {
    s16 x, y, w, h;
    s16 ofs[2];
    s16 tx, ty, tw, th;
} Unk800915F4;

extern Unk800915F4 gBufferEnvsUs[];
extern Unk800915F4 gBufferEnvsEu[];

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

typedef struct {
    u8 r, g, b, pad3;
} Unk80093784;

extern Unk80093784 gStageBackColors[];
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
    s16 unk0;
    s16 unk2;
    u8 pad4[0x6C];
} Unk801FA65C;

extern Unk801FA65C D_801FA65C[];

void setNextGeomOffset(void) {
    s16 i = gDrawStep + 1;
    s16 a;
    s16 b;

    if (gDrawSteps[i].dispBuffer == -1) {
        i = 0;
    }
    a = D_801FA65C[gDrawSteps[i].drawEnv].unk0;
    gScreenCenterX = a >> 1;
    b = D_801FA65C[gDrawSteps[i].drawEnv].unk2;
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
extern s16 D_800B662C;
extern s16 gDebugTextY;
extern s16 gDebugTextY2;
extern s32 gPad2PressedMapped;
extern u16 gMaskStart;
extern u16 gMaskL2;
extern u16 gMaskR2;
extern s16 D_800B61C4;
extern volatile s16 gVblanksSinceFlip;
extern s16 gChaseState;
extern s16 gIsSubway;
extern s16 D_800B5718;
extern s16 gFrameIndex;
extern s32 gFlipCount;
extern s32 gLastFrameCount;
extern s32 D_800B56BC;
extern u32 *gCurOt2;
extern u8 *gRawFT4Start;
extern void *gNextPrim;
extern Unk800B5F34 gDrawStepsResults[];
void openLevelSelect(void);
void latchPadEvents(void);
void drawDemoText(void);

void flipFrame(void) {
    u8 unused[8];
    s16 next;
    s32 i;
    s16 max;
    Unk800B5F34 *t;

    D_800B662C = 32;
    gDebugTextY = 50;
    gDebugTextY2 = 50;
    if (gDebugView != 0 && (gMaskStart & *(volatile s32 *)&gPad2PressedMapped) && gScoreScreenOn == 0) {
        openLevelSelect();
    }
    DrawSync(0);
    ResetRCnt(0xF2000001);
    latchPadEvents();
    if (gGameMode == 5) {
        if (getPressedButtons() != 0) {
            gGameMode = 2;
            D_800B61C4 = -1;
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
    if (gMaskL2 & *(volatile s32 *)&gPad2Mapped) {
        D_800B5718 += 0x80;
    }
    if (gMaskR2 & *(volatile s32 *)&gPad2Mapped) {
        D_800B5718 -= 0x80;
        if (D_800B5718 <= 0) {
            D_800B5718 = 0x80;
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
    D_800B56BC = gFrameStep;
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

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B56BC);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B56C0);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B56C8);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", gColorWhite);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", gColorGreen);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", gColorRed);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B56DC);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B56E0);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", gColorDarkRed);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B56E8);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", gColorBlue);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B56F0);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", gColorPeach);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", gColorBlack);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B56FC);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5704);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5708);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B570C);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", gUprightUp);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", gUprightSide);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5718);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", gDebrisVel);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", gLoadingScreen);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", gNextDrawSteps);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", gShadowTex);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5734);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", gEngineRev);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", gLastSpeed);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", gEngineKind);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B574C);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B5754);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B575C);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", gGearSounds);

INCLUDE_SDATA("asm/dh3/nonmatchings/dh3", D_800B576C);

extern RECT D_800B5568;
extern s16 gBlastFrames;
extern s16 gBlastRadius;
extern u16 gMaskL1;
extern u16 gMaskDown;
extern s16 D_800B63D4;
extern s16 gAnyPressed;
extern s16 gTrafficLightA;
extern s16 gTrafficLightB;
extern s16 D_800B5E94;
extern s16 D_800B65A4;
extern s16 gSoundOff;
extern s16 gLoadingScreen;
extern u8 gProgressPercent;
void wipeInitTask(void);
void startLevel(void);

void gameTask(void) {
    RECT r = D_800B5568;

    if (gBlastFrames != 0 && --gBlastFrames == 0) {
        gBlastRadius = 0;
    }
    updateCdAudio();
    if (gGameMode == 9) {
        startQuit();
        return;
    }
    if ((!(gMaskL1 & *(volatile s32 *)gPadMapped) && !(gMaskR1[0] & *(volatile s32 *)gPadMapped) &&
         !(gMaskDown & *(volatile s32 *)gPadMapped)) ||
        (gPlayerCar->cutscene == 0 && gPlayerCar->externalView == 0)) {
        D_800B63D4 = 0;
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
    D_800B5E94 = 12;
    D_800B65A4 = 0;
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

typedef struct {
    u8 pad0[0x15A];
    s16 unk15A;
} Unk80025460;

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
    ((Unk80025460 *)gTaskPtrs1[3]->vals)->unk15A = 0x38;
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

extern RECT D_800B5570;
extern char gTextLoading[];

extern void stopMovie(void);
extern void StopPAD(void);
extern char *getText(char *);
extern s16 drawText(s32 x, s32 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);

void quitTask(void) {
    RECT r = D_800B5570;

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
        func_8007B120();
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

extern RECT D_800B5578;

void waitLogoTask(void) {
    RECT rect = D_800B5578;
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

typedef struct {
    u16 isSubway;
    u8 pad2[10];
} Unk800936C8;

extern Unk800936C8 D_800936C8[];
extern s16 gFogB;
extern s16 gFogG;
extern s16 gFogR;
extern s16 gVblankPaused;
extern s16 D_800B5DAC;
extern s16 D_800B5DB4;
extern s16 D_800B63C4;
extern s32 gLastFrameCount;
extern s16 D_800B56B0;
extern s32 gPad2PressedMapped;
extern s16 gTexAnimOffsets[];
extern u32 *gCurOt2;

void initDrawEnvs(void);

void initPrimBuffers(void) {
    s16 i;

    if ((gIsSubway = D_800936C8[gStage].isSubway) != 0) {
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
    D_800B5DAC = 0x4000;
    D_800B5DB4 = 0;
    buildDepthClutTable();
    initRawFT4Bufs();
    gBlastRadius = 0;
    gVblankPaused = 0;
    D_800B63C4 = 0;
    gFrameCount = 1;
    gLastFrameCount = 1;
    gFrameStep = 1;
    D_800B56B0 = 0;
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
extern s16 D_800B5F6C;
extern s16 D_800B60B4;
extern s16 D_800B60C4;
extern s16 gTexAnimFrame;
extern s16 D_800B60D4;
extern s16 D_800B62AC;
extern s16 D_800B66A4;
extern s16 D_8009178C[];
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
    D_800B5F6C = 0;
    D_800B60B4 = (gFrameCount >> 2) & 1;
    gTexAnimFrame = (gFrameCount >> 3) & 3;
    D_800B60C4 = (gFrameCount >> 2) % 3;
    D_800B60D4 = (gFrameCount >> 2) % 5;
    D_800B62AC = D_8009178C[(gFrameCount >> 2) % 6] * 40;
    gRandSeed += GetRCnt(0xF2000000);
    gTexAnimOffsets[gRandSeed & 7] ^= 0x28;
    D_800B66A4 = 0x1F - ((gFrameCount >> 1) & 0x1F);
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

typedef struct {
    u8 pad0[0xE];
    s16 state;
    VECTOR pos;
    s16 rotX;
    s16 rotY;
    u8 pad24[0x2C];
    VECTOR posFx;
    s16 speed;
    s16 pad62;
    VECTOR corners[4];
    s16 velX;
    s16 padA6;
    s16 velZ;
    u8 padAA[0xA];
    VECTOR prevCorners[6];
    s16 pad114[2];
    s16 spin;
    u8 pad11A[0x9A];
    VECTOR prevPosFx;
    u8 pad1C4[0x18];
    s16 wallHitTimer;
} Unk80026908;

extern s16 gWallBounce;

s32 hitWallLowZ(Unk80026908 *p, s16 i) {
    s16 v = ((u8)p->corners[i].vz + 0x10) << 6;
    s32 d;
    s16 s;

    if (v < 0x2000) {
        p->corners[i].vz = p->prevCorners[i].vz;
        p->posFx.vz = p->prevPosFx.vz - v;
        p->corners[i].vz -= v;
    }
    if (p == (Unk80026908 *)gPlayerCar) {
        gPlayerCrashed = -1;
        gDiceKicks = 2;
        startSkidSound();
    }
    playCrashSound(&p->pos, p->state);
    d = angleDiff(p->rotY, 0);
    if (i == 1 || i == 2) {
        p->velZ = 0;
        p->speed = 0;
        return;
    }
    s = (s16)d < 0 ? -1 : 1;
    if (p->wallHitTimer) {
        p->speed = 0;
        p->rotY += (s16)(s * 2) * 64;
    } else {
        s32 t = s;

        if (p->velZ >= -gWallBounce) {
            p->velZ = -gWallBounce;
        }
        p->spin = (s16)(t * 2) * 32;
        p->rotY += (s16)(t * 2) * 64;
    }
    p->wallHitTimer = 10;
}

s32 hitWallLowX(Unk80026908 *p, s16 i) {
    s16 v = ((u8)p->corners[i].vx + 0x10) << 6;
    s32 d;
    s16 s;

    if (v < 0x2000) {
        p->corners[i].vx = p->prevCorners[i].vx;
        p->posFx.vx = p->prevPosFx.vx - v;
        p->corners[i].vx -= v;
    }
    if (p == (Unk80026908 *)gPlayerCar) {
        gPlayerCrashed = -1;
        gDiceKicks = 2;
        startSkidSound();
    }
    playCrashSound(&p->pos, p->state);
    d = angleDiff(p->rotY, 0xC00);
    if (i == 1 || i == 2) {
        p->velX = 0;
        p->speed = 0;
        return;
    }
    s = (s16)d < 0 ? -1 : 1;
    if (p->wallHitTimer) {
        p->speed = 0;
        p->rotY += (s16)(s * 2) * 64;
    } else {
        p->spin = (s16)(s * 2) * 32;
        p->rotY += (s16)(s * 2) * 64;
        if (p->velX >= -gWallBounce) {
            p->velX = -gWallBounce;
        }
    }
    p->wallHitTimer = 10;
}

s32 hitWallHighZ(Unk80026908 *p, s16 i) {
    s16 v = (0x10F - (u8)p->corners[i].vz) << 6;
    s32 d;
    s16 s;

    if (v < 0x2000) {
        p->corners[i].vz = p->prevCorners[i].vz;
        p->posFx.vz = p->prevPosFx.vz + v;
        p->corners[i].vz += v;
    }
    if (p == (Unk80026908 *)gPlayerCar) {
        gPlayerCrashed = -1;
        gDiceKicks = 2;
        startSkidSound();
    }
    playCrashSound(&p->pos, p->state);
    d = angleDiff(p->rotY, 0x800);
    if (i == 1 || i == 2) {
        p->velZ = 0;
        p->speed = 0;
        return;
    }
    s = (s16)d < 0 ? -1 : 1;
    if (p->wallHitTimer) {
        p->speed = 0;
        p->rotY += (s16)(s * 2) * 64;
    } else {
        p->spin = (s16)(s * 2) * 32;
        p->rotY += (s16)(s * 2) * 64;
        if (p->velZ < gWallBounce) {
            p->velZ = gWallBounce;
        }
    }
    p->wallHitTimer = 10;
}

s32 hitWallHighX(Unk80026908 *p, s16 i) {
    s16 v = (0x110 - (u8)p->corners[i].vx) << 6;
    s32 d;
    s16 s;

    if (v < 0x2000) {
        p->corners[i].vx = p->prevCorners[i].vx;
        p->posFx.vx = p->prevPosFx.vx + v;
        p->corners[i].vx += v;
    }
    if (p == (Unk80026908 *)gPlayerCar) {
        gPlayerCrashed = -1;
        gDiceKicks = 2;
        startSkidSound();
    }
    playCrashSound(&p->pos, p->state);
    d = angleDiff(p->rotY, 0x400);
    if (i == 1 || i == 2) {
        p->velX = 0;
        p->speed = 0;
        return;
    }
    s = (s16)d < 0 ? -1 : 1;
    if (p->wallHitTimer) {
        p->speed = 0;
        p->rotY += (s16)(s * 2) * 64;
    } else {
        p->spin = (s16)(s * 2) * 32;
        p->rotY += (s16)(s * 2) * 64;
        if (p->velX < gWallBounce) {
            p->velX = gWallBounce;
        }
    }
    p->wallHitTimer = 10;
}

typedef struct {
    SVECTOR v[4];
    u8 pad20[0x44];
} Unk80026D44_Stats;

extern s16 gWallBounce;

void collideCarWalls(Unk80026D44 *p) {
    s16 wall[4];
    Unk80026D44_Stats *c = (Unk80026D44_Stats *)&gCarStats[p->type];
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
                        hitWallLowX((Unk80026908 *)p, i);
                        again = -1;
                        moved = -1;
                        hit = -1;
                    }
                } else {
                    if ((a & 0x80) || (b & 0x20)) {
                        hitWallHighX((Unk80026908 *)p, i);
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
                        hitWallLowZ((Unk80026908 *)p, i);
                        again = -1;
                        moved = -1;
                        hit = -1;
                    }
                } else {
                    if ((a & 0x10) || (b & 0x40)) {
                        hitWallHighZ((Unk80026908 *)p, i);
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
    if (moved && p == (Unk80026D44 *)gPlayerCar) {
        p->wallHits++;
        if (randRange(3)) {
            queueHitSpeech();
        }
    }
}

typedef struct {
    u8 pad0[0x22];
    s16 rotY;
    u8 pad24[0x2C];
    Unk800272A0Pos posFx;
    u8 pad5C[0x1A8];
    Unk800272A0Pos prevPosFx;
    u8 pad210[4];
    s16 prevRotY;
} Unk800272A0;

void undoCarMove(Unk800272A0 *p) {
    if (p == (Unk800272A0 *)gPlayerCar) {
        p->posFx.x = p->prevPosFx.x;
        p->posFx.y = p->prevPosFx.y;
        p->posFx.z = p->prevPosFx.z;
        p->rotY = p->prevRotY;
    }
}

typedef struct {
    SVECTOR v[4];
    u8 pad20[0x44];
} Unk800272DC_Stats;

extern s16 gCarDamage;
extern SVECTOR D_800B5580;

void collideCarGround(Unk800272DC *p) {
    VECTOR unused;
    s16 wall[4];
    s16 again = -1;
    s16 moved = 0;
    s16 n = 0;
    s32 i;
    s16 hit;
    u16 flags;
    Unk800272DC_Stats *c;

    p->rot.vz = 0;
    p->rot.vx = 0;
    c = (Unk800272DC_Stats *)&gCarStats[p->type];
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
                if (p == (Unk800272DC *)gPlayerCar) {
                    gCarDamage++;
                    func_8002C640();
                    dentCar(i);
                }
                flags = (gMapBlocks[((p->corners[i].vx >> 12) & 0x3F) + ((p->corners[i].vz >> 6) & 0x1FC0)].block->cells + (((u32)(p->corners[i].vx & 0xFFF) >> 8) + ((p->corners[i].vz & 0xFFF) >> 8) * 16))->flags;
                if (flags & 2) {
                    hitWallHighX((Unk80026908 *)p, i);
                    again = -1;
                    moved = -1;
                    hit = -1;
                }
                if (flags & 8) {
                    hitWallLowX((Unk80026908 *)p, i);
                    again = -1;
                    moved = -1;
                    hit = -1;
                }
                if (flags & 4) {
                    hitWallHighZ((Unk80026908 *)p, i);
                    again = -1;
                    moved = -1;
                    hit = -1;
                }
                if (flags & 1) {
                    hitWallLowZ((Unk80026908 *)p, i);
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
        undoCarMove((Unk800272A0 *)p);
    }
    if (wall[2] && wall[1]) {
        undoCarMove((Unk800272A0 *)p);
    }
    if (wall[3] && wall[2]) {
        undoCarMove((Unk800272A0 *)p);
    }
    if (wall[0] && wall[1]) {
        undoCarMove((Unk800272A0 *)p);
    }
    if (moved) {
        p->wallHits++;
    } else if (gLoadedLevel == 5) {
        if (p->wallHitTimer == 0 && p->airTime < 8) {
            p->prevCornerY.x = p->posFx.vx;
            p->prevCornerY.y = p->posFx.vy;
            p->prevCornerY.z = p->posFx.vz;
            p->prevRotY = p->rot.vy;
        }
    } else if (p->wallHitTimer == 0 && p->airTime < 8 && ABS(p->tilt.vx) < 0x40 && ABS(p->tilt.vz) < 0x40) {
        p->prevCornerY.x = p->posFx.vx;
        p->prevCornerY.y = p->posFx.vy;
        p->prevCornerY.z = p->posFx.vz;
        p->prevRotY = p->rot.vy;
    }
    if (n == 16) {
        p->rot.vx = 0;
        p->rot.vz = 0;
        p->tilt.vx = 0;
        p->tilt.vz = 0;
        transformPoint32(&p->rot, &D_800B5580, &p->posFx, &p->posFx);
    }
}

void saveCarCorners(Unk80027744 *p) {
    s32 i;

    for (i = 3; i != -1; i--) {
        p->prevCorners[i].x = p->corners[i].x;
        p->prevCorners[i].y = p->corners[i].y;
        p->prevCorners[i].z = p->corners[i].z;
    }
    p->prevPosFxX = p->posFxX;
    p->prevPosFxY = p->posFxY;
    p->prevPosFxZ = p->posFxZ;
}

extern SVECTOR gSlopeAccel;

void slideOnSlope(Unk80027794 *p) {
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
        d = ABS((p->tiltX << 20) >> 20);
        if (d > 0x80 && ABS(gTempVec2.vz) < 0x200) {
            t = (d - 0x80) * 4;
            if (gLoadedLevel == 4 || gLoadedLevel == 10) {
                r = lerp12(0, 0x200, t);
            } else {
                r = lerp12(0, 0x100, t);
            }
            if (p->tiltX & 0x800) {
                gSlopeAccel.vz = -r;
            } else {
                gSlopeAccel.vz = r;
            }
        }
        if (ABS(gTempVec2.vx) < 0x200) {
            e = ABS((p->tiltZ << 20) >> 20);
            if (e > 0x80) {
                t = (e - 0x80) * 4;
                if (t > 0x1000) {
                    t = 0x1000;
                }
                r = lerp12(0, 0x180, t);
                if (p->tiltZ & 0x800) {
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
            transformPoint(&gTempPos, &gSlopeAccel, (SVECTOR *)&gPlayerCar->velX, (SVECTOR *)&gPlayerCar->velX);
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

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", gViewHalfAnglesNormal);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", gViewRingAngles);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80087AE4);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80087AF4);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", gViewCells);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80087B08);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", gViewRowStart);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80090E14);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", gViewRowStart2);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800915D0);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", gLastCameraPos);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800915D8);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800915DC);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", gBufferEnvsUs);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800915FC);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", gBufferEnvsEu);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091674);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", gDrawStepsResults);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", gDrawStepsNormal);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", gDrawStepsChase);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009178C);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091798);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800917F0);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091800);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091814);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091844);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091850);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091860);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091870);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091880);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009188C);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091898);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", gTextTimeCar);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800918B0);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800918BC);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800918C8);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800918D8);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800918E8);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800918F8);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091908);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091918);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091924);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091930);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009193C);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009194C);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091958);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009196C);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091978);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091988);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091994);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800919A4);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800919B8);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", gTextPressIToSetCentre);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", gTextThenTwistToCalibrate);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", gTextUseLeftAndRightTo);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091A14);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091A28);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", gTextDieHard);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", gTextDieHardTrilogy);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", gTextWithAVengeance);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", gTextPressStartToPlay);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", gTextLastChance);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", gTextLivesLeft);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", gTextYippieKiYay);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", gTextChooseYourVillains);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", gTextHardestScores);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", gTextSafetyMargin);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", gTextCitizensSaved);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", gTextCarDamage);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", gTextPressStartToSkip);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", gTextGameCompletion);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091B38);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", gTextLevelCompletion);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", gTextGameOver);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091B68);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091B74);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", gTextHeliCam);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", gTextBombCar);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", gTextSimonGruber);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", gZeroVec32);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", gStageCenter);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091BBC);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091BC0);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", gWalkerAnims);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", gAnimSteps);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091CAC);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091CB0);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091CB4);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", gPigeonTexs);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", gViewScale);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091DE8);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091E04);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", gWalkableCells);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091E20);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091E54);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80091E70);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", gFarDrawFuncs);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", gDrawFuncs);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", gNearDrawFuncsFaded);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", gDrawFuncsFaded);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", gNearDrawFuncs);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80092238);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800922B8);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", gScreenDrawFuncs);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800923A8);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", gLevelSkyHeights);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800923E0);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800923E8);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", gSkyVerts);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", gPosedAnims);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", gSteamQuad);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80092428);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", gPickupTexts);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80092460);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80092474);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", gCarStats);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80092484);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800924CC);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800924D0);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80092530);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80092594);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800925F8);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009265C);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800926C0);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", gLooks);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800928D0);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800928D4);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", gBones1);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", gBones2);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", gBones4);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", gBones5);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", gBones6);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", gBones7);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", gBones3);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", gBodyBones);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", gPauseMenu);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80093284);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", gOptionsMenu);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009332C);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80093340);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_80093368);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", gPedalMenu);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800933B4);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800933C8);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800933F0);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009341C);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800934A4);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009352C);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800935B4);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_8009363C);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", gStageInfo);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800936C8);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800936CC);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800936DC);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", gStageBackColors);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", gSkyColors);

INCLUDE_DATA("asm/dh3/nonmatchings/dh3", D_800937C8);
