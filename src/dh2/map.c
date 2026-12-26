#include "common.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "psyq/libspu.h"
#include "task.h"
#include "dh2/dh2.h"
#include "dh2/frame.h"
#include "dh2/map.h"
#include "dh2/psyq.h"
#include "dh2/vec.h"

MATRIX *setViewRotation(SVECTOR *r, MATRIX *m);
s32 stepTowards(s32 value, s32 target, s32 step);

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
} Unk800B6F00;

extern void (*volatile gDeadTaskFunc)(void);

typedef struct {
    u8 pad0[0x38];
    SVECTOR unk38;
} Unk800B7398;

typedef struct {
    SVECTOR v[16];
    u8 pad80[0x80];
    u32 len;
    s32 unk104;
    s16 unk108[16];
    u8 pad128[0x84];
} Unk800462F0_Mesh;

INCLUDE_RODATA("asm/dh2/nonmatchings/map", D_80087F7C);

INCLUDE_RODATA("asm/dh2/nonmatchings/map", D_80087F80);

INCLUDE_SDATA("asm/dh2/nonmatchings/map", D_800B61E4);

s32 D_800B61F0 = 0;

INCLUDE_SDATA("asm/dh2/nonmatchings/map", D_800B61F4);

typedef struct {
    s16 unk0;
    s16 unk2;
    s32 unk4;
    void (*unk8)(void);
    s16 unkC;
    s16 unkE;
} PathNode;

extern PathNode D_8009348C[];

PathNode *gDrawSteps = D_8009348C;

INCLUDE_SDATA("asm/dh2/nonmatchings/map", D_800B6200);

INCLUDE_SDATA("asm/dh2/nonmatchings/map", D_800B6214);

typedef struct {
    char text[32];
    u8 r, g, b, pad;
    u8 r2, g2, b2, pad2;
    s16 unk28;
    s16 unk2A;
} CreditLine;

/* s16 here, s32 in dh2.c: the calls differ. */
s16 lerp12(s16 a, s16 b, s32 t);
extern s16 drawText(s32 x, s32 y, const char *text, s32 a3, s32 a4, u8 *c0, u8 *c1);

void drawCredits(const CreditLine *lines, s16 t) {
    u8 c0[8];
    u8 c1[8];
    s16 y = 0x32;
    s16 i;
    const CreditLine *l;
    s16 sx;
    s16 sy;
    s16 v;
    s32 f;

    for (i = 0; lines[i].text[0] != 0; i++) {
        l = &lines[i];
        sx = l->unk28;
        sy = l->unk2A;
        v = i * 1096 - t * 20;
        if (v < -0x400) {
            v = -0x400;
        }
        if (v > 0xC00) {
            v = 0xC00;
        }
        f = gSinTable[v & 0xFFC];
        f += 0x1000;
        f >>= 1;
        c0[0] = lerp12(l->r, 0xFF, f);
        c0[1] = lerp12(l->g, 0xFF, f);
        c0[2] = lerp12(l->b, 0xFF, f);
        v = (i + 1) * 1096 - t * 20;
        if (v < -0x400) {
            v = -0x400;
        }
        if (v > 0xC00) {
            v = 0xC00;
        }
        f = gSinTable[v & 0xFFC];
        f += 0x1000;
        f >>= 1;
        c1[0] = lerp12(l->r2, 0xFF, f);
        c1[1] = lerp12(l->g2, 0xC0, f);
        c1[2] = lerp12(l->b2, 0x40, f);
        drawText(0xA0, y, l->text, sx, sy, c0, c1);
        sy = lines[i + 1].unk2A;
        y += sy * 15 >> 9;
    }
}

extern CreditLine D_80089568[];

extern CreditLine D_8008969C[];

extern RECT D_800B61E4;
void drawCredits(const CreditLine *lines, s16 t);
void startTitleMovie(void);
void titleTask(void);

void creditsTask(void) {
    RECT r = D_800B61E4;

    if (gCurTask->args[0] == 0) {
        drawCredits(D_80089568, gCurTask->args[1]);
    } else if (gCurTask->args[0] == 1) {
        drawCredits(D_8008969C, gCurTask->args[1]);
    } else if (gCurTask->args[1] >= 6) {
        ClearImage(&r, 0, 0, 0);
        startTitleMovie();
        if (gCurTask->func == gDeadTaskFunc) {
            TRAP();
        } else {
            gCurTask->func = titleTask;
        }
    }
    gCurTask->args[1] = stepTowards(gCurTask->args[1], 0xF0, 1);
    if (gCurTask->args[1] == 0xF0) {
        gCurTask->args[1] = 0;
        gCurTask->args[0]++;
    }
}

void func_8001E834(void) {
}

void func_8001E83C(void) {
}

void exitGame(s32 arg0, s32 arg1);

void delayedQuitTask(void) {
    if (++gCurTask->args[0] > 330) {
        exitGame(0, 0);
    }
}

typedef struct {
    u8 maps[8][0x2F0];
    s16 currentPlayer;
    u8 pad1782[2];
    s16 musicVolume;
    s16 soundVolume;
    s16 gore;
    s16 usRelease;
    s16 mono;
    s16 attractMode;
} Unk800B7370;

void initVoices(void);
void copyToPlayerSave(void);
void applyOptions(void);
void buildDepthClutTable(void);
void resetLevel(void);
void startBootLoadTask(void);
extern s16 gGunStarted;
extern s16 gVblankEventOpen;
extern s16 gJointsReady;
extern s16 gScoreScreenOn;
extern u16 gSoundsLoaded;
extern s16 D_800B6C68;
extern s16 D_800B7030;
extern Unk800B7370 *gSaveData;
extern Unk800B6F00 *gOptions;
extern s16 D_800B6CE0;
extern s32 gPlayTime;
extern s32 gScore;
extern s32 gPendingScore;
extern u8 D_800B71D0;
extern s16 gEndReason;
extern s16 D_800B6AD8;
extern s16 gCdAudioState;
extern s16 D_800B7250;
extern s16 D_800B6E48;
extern s16 gLevel;
extern s16 D_800B73A0;
extern s16 D_800B67DE;
extern s16 gDispOffsetY;
extern s16 gButtonMap;

void initGameTask(void) {
    SVECTOR unused;

    gGunStarted = 0;
    gVblankEventOpen = 0;
    SsUtReverbOff();
    initVoices();
    SetFogFar(0x10400, 0xFF);
    gJointsReady = 0;
    gScoreScreenOn = 0;
    gSoundsLoaded = 0;
    D_800B6C68 = 0;
    D_800B7030 = 0;
    gSaveData = (Unk800B7370 *)0x80011000;
    copyToPlayerSave();
    gOptions = (Unk800B6F00 *)&gSaveData->maps[gSaveData->currentPlayer][0x2B0];
    applyOptions();
    gGameMode = 2;
    D_800B6CE0 = 0;
    gFrameCount = 0;
    gPlayTime = 0;
    gScore = 0;
    gPendingScore = 0;
    D_800B71D0 = 0;
    buildDepthClutTable();
    SetGraphDebug(0);
    gEndReason = 0;
    D_800B6AD8 = 0;
    gCdAudioState = 2;
    D_800B7250 = 1;
    gDeadTaskFunc = (void (*)(void))-1;
    resetLevel();
    D_800B6E48 = -1;
    gLoadedLevel = gLevel;
    gButtonMap = gSaveData->maps[gSaveData->currentPlayer][0xF];
    D_800B73A0 = 2;
    D_800B67DE = 0;
    gDispOffsetY = 0;
    if (gCurTask->func == gDeadTaskFunc) {
        TRAP();
    } else {
        gCurTask->func = startBootLoadTask;
    }
}

s32 func_8001EA74(void) {
    return 0x39;
}

s32 func_8001EA7C(void) {
    return 0xB1;
}

extern void EnterCriticalSection(void);
extern void ExitCriticalSection(void);
extern long SetRCnt(unsigned long spec, unsigned short target, long mode);
extern long StartRCnt(unsigned long spec);
extern long ResetRCnt(unsigned long spec);
extern long gVblankEvent;
long vblankHandler();

void openVblankEvent(void) {
    if (gVblankEventOpen == 0) {
        EnterCriticalSection();
        gVblankEvent = OpenEvent(0xF2000003, 2, 0x1000, vblankHandler);
        EnableEvent(gVblankEvent);
        SetRCnt(0xF2000003, 1, 0x1000);
        StartRCnt(0xF2000003);
        ResetRCnt(0xF2000003);
        ExitCriticalSection();
        gFrameCount = 0;
        gFrameStep = 1;
        gVblankEventOpen = -1;
    }
}

extern long DisableEvent(long event);

void closeVblankEvent(void) {
    if (gVblankEventOpen != 0) {
        EnterCriticalSection();
        CloseEvent(gVblankEvent);
        DisableEvent(gVblankEvent);
        ExitCriticalSection();
        gVblankEventOpen = 0;
    }
}

extern SVECTOR gSavedCameraRot;
extern SVECTOR gSavedCameraPos;
extern s16 D_800B70D0;

void saveCamera(void) {
    SetFogNear(0x7D00, 0x100);
    SetRotMatrix(&gViewMatrix);
    SetTransMatrix(&gViewMatrix);
    D_800B70D0 = 0;
    gSavedCameraRot.vx = gCameraRot.vx;
    gSavedCameraRot.vy = gCameraRot.vy;
    gSavedCameraRot.vz = gCameraRot.vz;
    gSavedCameraPos.vx = gCameraPos.vx;
    gSavedCameraPos.vy = gCameraPos.vy;
    gSavedCameraPos.vz = gCameraPos.vz;
}

void drawMap();

void drawMapTask(void) {
    SVECTOR rot;
    SVECTOR pos;

    rot.vx = gCameraRot.vx;
    rot.vy = gCameraRot.vy;
    rot.vz = gCameraRot.vz;
    pos.vx = gCameraPos.vx;
    pos.vy = gCameraPos.vy;
    pos.vz = gCameraPos.vz;
    gCameraRot.vx = gSavedCameraRot.vx;
    gCameraRot.vy = gSavedCameraRot.vy;
    gCameraRot.vz = gSavedCameraRot.vz;
    gCameraPos.vx = gSavedCameraPos.vx;
    gCameraPos.vy = gSavedCameraPos.vy;
    gCameraPos.vz = gSavedCameraPos.vz;
    drawMap();
    gCameraRot.vx = rot.vx;
    gCameraRot.vy = rot.vy;
    gCameraRot.vz = rot.vz;
    gCameraPos.vx = pos.vx;
    gCameraPos.vy = pos.vy;
    gCameraPos.vz = pos.vz;
}

void resetViewMatrix(void) {
    SetRotMatrix(&gViewMatrix);
    SetTransMatrix(&gViewMatrix);
    D_800B70D0 = 1;
}

typedef struct {
    u8 pad0[0x12];
    u16 flags;
} MapObj;

typedef struct {
    MapObj *objs;
    u8 pad4[8];
} MapCell;

typedef struct {
    s16 unk0;
    u16 x;
    u16 y;
    u16 w;
    u16 h;
    u8 padA[0xE];
    MapCell *cells;
} MapGrid;

extern MapGrid gMap;
extern void (*D_80093A58[])(MapObj *o);
extern u8 *gNextRawFT4;
extern u8 *gRawFT4Start;

typedef struct {
    s16 ang;
    s16 dx;
    s16 dz;
} RingCell;

typedef void (*MapObjFunc)(MapObj *o);

extern RingCell D_80089804[];
extern s16 D_80092AD4[][32];
extern s16 D_8009357C[];
extern s16 D_800897F4[];
extern u16 D_800897A4[];
extern MapObjFunc D_80093B80[];
extern MapObjFunc D_80093C3C[];
extern MapObjFunc D_80093CF4[];
extern s32 D_800B6FC8;
extern s32 func_80080004(void);
extern void func_80080014(s32 sp);

#define DRAW_CELL(cx, cz, tbl)                                    \
    if ((cx) < gMap.w && (cz) < gMap.h) {             \
        row = gMap.cells + gMap.w * (cz);             \
        row += (cx);                                              \
        o = row->objs;                                            \
        if (o != NULL) {                                          \
            do {                                                  \
                (tbl)[o->flags & 0x3F](o);                        \
            } while (!((o++)->flags & 0x80));                     \
        }                                                         \
    }

void drawMap(void) {
    MapObjFunc *near;
    MapObjFunc *far;
    s16 rings;
    u16 x;
    u16 z;
    u16 cx;
    u16 cz;
    s16 lo;
    s16 hi;
    s16 k;
    s16 ring;
    s16 a;
    MapCell *row;
    MapObj *o;

    if (gNextRawFT4 - gRawFT4Start > 0x14EFF) {
        return;
    }
    D_800B6FC8 = func_80080004();
    func_80080014(0x1F800350);
    SetFogNear(0x7D00, 0x100);
    if (gLoadedLevel == 7) {
        rings = 31;
        near = D_80093B80;
        far = D_80093C3C;
    } else if (D_8009357C[gLoadedLevel] != 0) {
        rings = D_800897F4[gLoadedLevel];
        near = D_80093B80;
        far = D_80093C3C;
    } else {
        rings = 25;
        near = D_80093CF4;
        far = D_80093A58;
    }
    SetRotMatrix(&gViewMatrix);
    SetTransMatrix(&gViewMatrix);
    x = gMap.x + (gCameraPos.vx >> 9);
    z = gMap.y + (gCameraPos.vz >> 9);
    DRAW_CELL(x, z, near);

    a = gCameraRot.vy & 0xFFF;
    lo = a - 0x708;
    hi = a + 0x708;
    if (lo < 0) {
        lo += 0x1000;
        hi += 0x1000;
    }
    k = D_80092AD4[0][lo / 128];
    while (D_80089804[k].ang < lo) {
        k++;
    }
    while (D_80089804[k].ang <= hi) {
        if (gNextRawFT4 - gRawFT4Start > 0x14EFF) {
            func_80080014(D_800B6FC8);
            return;
        }
        cx = x + D_80089804[k].dx;
        cz = z + D_80089804[k++].dz;
        DRAW_CELL(cx, cz, near);
    }

    a = gCameraRot.vy & 0xFFF;
    lo = a - 0x37A;
    hi = a + 0x37A;
    if (lo < 0) {
        lo += 0x1000;
        hi += 0x1000;
    }
    k = D_80092AD4[1][lo / 128];
    while (D_80089804[k].ang < lo) {
        k++;
    }
    while (D_80089804[k].ang <= hi) {
        if (gNextRawFT4 - gRawFT4Start > 0x14EFF) {
            func_80080014(D_800B6FC8);
            return;
        }
        cx = x + D_80089804[k].dx;
        cz = z + D_80089804[k++].dz;
        DRAW_CELL(cx, cz, near);
    }

    for (ring = 2; ring < rings; ring++) {
        a = gCameraRot.vy & 0xFFF;
        hi = a + D_800897A4[ring];
        lo = a - D_800897A4[ring];
        if (lo < 0) {
            lo += 0x1000;
            hi += 0x1000;
        }
        k = D_80092AD4[ring][lo / 128];
        while (D_80089804[k].ang < lo) {
            k++;
        }
        while (D_80089804[k].ang <= hi) {
            if (gNextRawFT4 - gRawFT4Start > 0x14EFF) {
                func_80080014(D_800B6FC8);
                return;
            }
            cx = x + D_80089804[k].dx;
            cz = z + D_80089804[k++].dz;
            DRAW_CELL(cx, cz, far);
        }
    }
    func_80080014(D_800B6FC8);
}

void drawMapTopDown(void) {
    s16 i;
    s16 j;
    u16 x;
    u16 y;
    u16 cx;
    u16 cy;
    MapCell *row;
    MapObj *o;

    SetRotMatrix(&gViewMatrix);
    SetTransMatrix(&gViewMatrix);
    x = gMap.x + ((gCameraPos.vx + 0x100) >> 9);
    y = gMap.y + ((gCameraPos.vz + 0x100) >> 9);
    for (i = -12; i < 12; i++) {
        if (gNextRawFT4 - gRawFT4Start > 0x13AFF) {
            return;
        }
        for (j = -8; j < 8; j++) {
            cx = x + i;
            cy = y + j;
            if (cx < gMap.w && cy < gMap.h) {
                row = gMap.cells + gMap.w * cy;
                row += cx;
                o = row->objs;
                if (o != NULL) {
                    do {
                        D_80093A58[o->flags & 0x3F](o);
                    } while (!((o++)->flags & 0x80));
                }
            }
        }
    }
}

extern Unk8002A35C gZeroVec;
extern VECTOR gTempVec2;
extern s16 D_800B6F58;
extern MATRIX *rotMatrixYZX(SVECTOR *r, MATRIX *m);
s32 absInt(s32 x);
void addTarget(void);
extern SVECTOR gRelPos;

typedef struct Unk8001F90C_Part {
    u8 pad0[0x14];
    void (*func)(struct Unk8001F90C_Part *part);
    u8 pad18[4];
} Unk8001F90C_Part;

typedef struct {
    u8 pad0[8];
    Unk8001F90C_Part parts[1];
} Unk8001F90C;

s16 drawModel(void *p, SVECTOR *pos, SVECTOR *ang, s32 flag) {
    u8 unused[8];
    s32 dx;
    s32 dz;

    if (p == NULL) {
        return 2;
    }
    dx = pos->vx - gCameraPos.vx;
    dz = pos->vz - gCameraPos.vz;
    if (dx < -0x7FFF || dx > 0x7FFF) {
        return 3;
    }
    if (dz < -0x7FFF || dz > 0x7FFF) {
        return 3;
    }
    gRelPos.vx = dx;
    gRelPos.vy = pos->vy - gCameraPos.vy;
    gRelPos.vz = dz;
    PushMatrix();
    ApplyMatrix(&gViewMatrix, &gRelPos, &gTempVec);
    rotMatrixYZX(ang, &gTempMatrix);
    MulMatrix2(&gViewMatrix, &gTempMatrix);
    SetRotMatrix(&gTempMatrix);
    TransMatrix(&gTempMatrix, &gTempVec);
    SetTransMatrix(&gTempMatrix);
    RotTrans((SVECTOR *)&gZeroVec, &gTempVec2, &gGteP);
    if (gTempVec2.vz < -0x1000) {
        PopMatrix();
        return 1;
    }
    if (gTempVec2.vz > 0x7FFF) {
        PopMatrix();
        return 3;
    }
    if (absInt(gTempVec2.vx) > gTempVec2.vz * 2) {
        PopMatrix();
        return 2;
    }
    if ((s16)flag) {
        addTarget();
    }
    D_800B6F58 = gTempVec2.vz >> 2;
    if (D_800B6F58 < 0) {
        D_800B6F58 = 0;
    }
    if (gNextRawFT4 - gRawFT4Start <= 0x1599F) {
        p = ((Unk8001F90C *)p)->parts;
        while (((Unk8001F90C_Part *)p)->func != NULL) {
            ((Unk8001F90C_Part *)p)->func(p);
            p = (Unk8001F90C_Part *)p + 1;
        }
    }
    PopMatrix();
    return 6;
}

s32 getModelVisibility(void *p, SVECTOR *pos, SVECTOR *ang, s16 flag) {
    u8 unused[8];
    s32 dx = pos->vx - gCameraPos.vx;
    s32 dz = pos->vz - gCameraPos.vz;

    if (dx < -0x7FFF || dx > 0x7FFF) {
        return 3;
    }
    if (dz < -0x7FFF || dz > 0x7FFF) {
        return 3;
    }
    gRelPos.vx = dx;
    gRelPos.vy = pos->vy - gCameraPos.vy;
    gRelPos.vz = dz;
    PushMatrix();
    ApplyMatrix(&gViewMatrix, &gRelPos, &gTempVec);
    rotMatrixYZX(ang, &gTempMatrix);
    MulMatrix2(&gViewMatrix, &gTempMatrix);
    SetRotMatrix(&gTempMatrix);
    TransMatrix(&gTempMatrix, &gTempVec);
    SetTransMatrix(&gTempMatrix);
    RotTrans((SVECTOR *)&gZeroVec, &gTempVec2, &gGteP);
    if (gTempVec2.vz < -0x1000) {
        PopMatrix();
        return 1;
    }
    if (gTempVec2.vz > 0x4000) {
        PopMatrix();
        return 3;
    }
    if (absInt(gTempVec2.vx) > gTempVec2.vz * 2) {
        PopMatrix();
        return 2;
    }
    if (flag) {
        addTarget();
    }
    D_800B6F58 = gTempVec2.vz >> 2;
    if (D_800B6F58 < 0) {
        D_800B6F58 = 0;
    }
    PopMatrix();
    return 6;
}

typedef struct {
    SVECTOR *v[4];
    u16 tex;
    u16 pad12;
    void (*draw)(void *p);
    s32 unk18;
} Unk80020030_Prim;

s32 drawModelShadow(Unk80020030_Prim *p, SVECTOR *pos, SVECTOR *ang, s16 flag) {
    u8 unused[8];
    s32 dx = pos->vx - gCameraPos.vx;
    s32 dz = pos->vz - gCameraPos.vz;

    if (dx < -0x7FFF || dx > 0x7FFF) {
        return 3;
    }
    if (dz < -0x7FFF || dz > 0x7FFF) {
        return 3;
    }
    gRelPos.vx = dx;
    gRelPos.vy = pos->vy - gCameraPos.vy;
    gRelPos.vz = dz;
    PushMatrix();
    ApplyMatrix(&gViewMatrix, &gRelPos, &gTempVec);
    rotMatrixYZX(ang, &gTempMatrix);
    gTempMatrix.m[1][0] = 0;
    gTempMatrix.m[1][1] = 0;
    gTempMatrix.m[1][2] = 0;
    gTempMatrix.m[0][1] = gSinTable[(-ang->vy + 0x400) & 0xFFF] * 2;
    gTempMatrix.m[2][1] = gSinTable[(-ang->vy + 0x800) & 0xFFF] * 2;
    MulMatrix2(&gViewMatrix, &gTempMatrix);
    SetRotMatrix(&gTempMatrix);
    TransMatrix(&gTempMatrix, &gTempVec);
    SetTransMatrix(&gTempMatrix);
    RotTrans((SVECTOR *)&gZeroVec, &gTempVec2, &gGteP);
    if (gTempVec2.vz < -0x1000) {
        PopMatrix();
        return 1;
    }
    if (gTempVec2.vz > 0x4000) {
        PopMatrix();
        return 3;
    }
    if (absInt(gTempVec2.vx) > gTempVec2.vz * 2) {
        return 2;
    }
    if (flag) {
        addTarget();
    }
    D_800B6F58 = gTempVec2.vz >> 2;
    if (D_800B6F58 < 0) {
        D_800B6F58 = 0;
    }
    p = (Unk80020030_Prim *)((u8 *)p + 8);
    while (p->draw != NULL) {
        p->draw(p);
        p++;
    }
    PopMatrix();
    return 6;
}

extern VECTOR D_80087F80;
extern s32 D_800B63A8;
extern s32 gOtz;
extern void drawModelQuadSemi(Unk80020030_Prim *p);

s32 drawFlatMesh(Unk80020030_Prim *p, SVECTOR *pos, SVECTOR *ang) {
    s16 sxy[2];
    VECTOR scale = D_80087F80;
    MATRIX m;
    SVECTOR rot;

    if ((u8 *)gNextPrim - gPrimStart > 0xD66F) {
        return 0;
    }
    PushMatrix();
    gRelPos.vx = pos->vx - gCameraPos.vx;
    gRelPos.vy = pos->vy - gCameraPos.vy;
    gRelPos.vz = pos->vz - gCameraPos.vz;
    ApplyMatrix(&gViewMatrix, &gRelPos, &gTempVec);
    rot.vx = 0;
    rot.vz = 0;
    rot.vy = D_800B63A8 * 300;
    rotMatrixYZX(ang, &m);
    MulMatrix2(&gViewMatrix, &m);
    setViewRotation(&rot, &gTempMatrix);
    MulMatrix2(&m, &gTempMatrix);
    ScaleMatrix(&gTempMatrix, &scale);
    SetRotMatrix(&gTempMatrix);
    TransMatrix(&gTempMatrix, &gTempVec);
    SetTransMatrix(&gTempMatrix);
    gOtz = RotTransPers((SVECTOR *)&gZeroVec, (s32 *)sxy, &gGteP, &gGteFlag);
    if ((gGteFlag & ~0x1FFF) || gOtz < 0x20 || gOtz >= 0x1771) {
        PopMatrix();
        return -1;
    }
    p = (Unk80020030_Prim *)((u8 *)p + 8);
    while (p->draw != NULL) {
        drawModelQuadSemi(p);
        p++;
    }
    PopMatrix();
    return 0;
}

extern s32 D_800B61F0;
extern s32 *gLoadPtr;
u32 getPackEntrySize(void *data, s16 i);
s32 getPackEntryUnused0(void *data, s16 i);
void *getPackEntry(void *data, s16 i);
s32 *convertModel(void *src, s32 *dst, s32 size);
void func_80031FB4();
void func_80031F90();

s32 loadPackModel(void *bank, s16 n) {
    s16 i;
    s16 same;
    u32 size;
    s32 *a;
    s32 *b;
    s32 *p;

    for (i = 0; i < n; i++) {
        if (getPackEntrySize(bank, i) == getPackEntrySize(bank, n) && getPackEntryUnused0(bank, i) == getPackEntryUnused0(bank, n)) {
            size = getPackEntrySize(bank, n) & 0xFFFC;
            if (size != 0) {
                a = getPackEntry(bank, n);
                b = getPackEntry(bank, i);
                same = -1;
                for (size -= 4; size != 0; size -= 4) {
                    if (*a != *b) {
                        same = 0;
                        break;
                    }
                    a++;
                    b++;
                }
                if (same) {
                    return gModels[i];
                }
            }
        }
    }
    D_800B61F0++;
    p = gLoadPtr;
    gLoadPtr = convertModel(getPackEntry(bank, n), p, getPackEntryUnused0(bank, n));
    func_80031FB4(p);
    func_80031F90(p);
    return (s32)p;
}

s32 align4(s32 size);
s32 loadPackModel(void *, s16);

typedef struct {
    s16 unk0;
    s16 unk2;
    s32 unk4;
    void *unk8;
} Unk80020444;

void loadModelsTask(void) {
    Unk80020444 *p = (Unk80020444 *)gCurTask->vals;
    s16 n = 0;

    do {
        if (getPackEntrySize(p->unk8, p->unk2) < 8) {
            gModels[p->unk2] = 0;
        } else {
            n++;
            gModels[p->unk2] = loadPackModel(p->unk8, p->unk2);
        }
        if (++p->unk2 == *(s32 *)p->unk8) {
            gLoadPtr = (s32 *)align4((s32)gLoadPtr);
            if (gCurTask->func == gDeadTaskFunc) {
                TRAP();
            } else {
                gCurTask->func = gCurTask->saved;
                return;
            }
        }
    } while (n < 20);
}

extern u8 gJointMem[];
extern Unk800B7398 *gJoints;
void loadModelsTask(void);

typedef struct {
    s16 unk0;
    s16 unk2;
    s32 unk4;
    s32 unk8;
} Unk80020560;

void startModelLoad(s32 arg0) {
    Unk80020560 *p = (Unk80020560 *)gCurTask->vals;
    s16 i;

    gJoints = (Unk800B7398 *)align4((s32)gJointMem);
    gLoadPtr = (s32 *)align4((s32)gLoadPtr);
    i = 99;
    do {
        gModels[i] = 0;
    } while (i--);
    p->unk2 = 0;
    p->unk8 = arg0;
    gCurTask->saved = gCurTask->func;
    if (gCurTask->func == gDeadTaskFunc) {
        TRAP();
    } else {
        gCurTask->func = loadModelsTask;
    }
}

extern SVECTOR D_800B6C28;
void updateLogoCamera(void);

void resetCamera(void) {
    gCameraPos.vx = 0;
    gCameraPos.vy = 0;
    gCameraPos.vz = 0;
    D_800B6C28.vx = 0;
    D_800B6C28.vy = 0;
    D_800B6C28.vz = 0;
    gCameraRot.vx = 0;
    gCameraRot.vy = 0;
    gCameraRot.vz = 0;
    updateLogoCamera();
}

extern void scaleViewMatrix(MATRIX *m);

void updateViewMatrix(void) {
    gRelPos.vx = -gCameraPos.vx;
    gRelPos.vy = -gCameraPos.vy;
    gRelPos.vz = -gCameraPos.vz;
    setViewRotation(&gCameraRot, &gViewMatrix);
    scaleViewMatrix(&gViewMatrix);
    ApplyMatrix(&gViewMatrix, &gRelPos, &gTempVec);
    TransMatrix(&gViewMatrix, &gTempVec);
    SetRotMatrix(&gViewMatrix);
    SetTransMatrix(&gViewMatrix);
}

extern s16 D_800B7010;
MATRIX *setViewRotationRolled(SVECTOR *rot, MATRIX *m);

void applyMapView(void) {
    gRelPos.vx = -D_800B6C28.vx;
    gRelPos.vy = -D_800B6C28.vy;
    gRelPos.vz = -D_800B6C28.vz;
    if (D_800B7010 != 0) {
        setViewRotationRolled(&gCameraRot, &gViewMatrix);
    } else {
        setViewRotation(&gCameraRot, &gViewMatrix);
    }
    ApplyMatrix(&gViewMatrix, &gRelPos, &gTempVec);
    TransMatrix(&gViewMatrix, &gTempVec);
    scaleViewMatrix(&gViewMatrix);
    SetRotMatrix(&gViewMatrix);
    SetTransMatrix(&gViewMatrix);
}

void fixedCameraTask(void) {
}

void fixedCameraTask(void);

typedef struct {
    u8 pad0[0x74];
    s16 unk74;
    s16 unk76;
} Unk8002087C;

void initFixedCameraTask(void) {
    Unk8002087C *p = (Unk8002087C *)gCurTask->vals;

    p->unk74 = 0;
    p->unk76 = 1;
    if (p->unk74 == 1) {
        p->unk76 = 2;
    }
    if (gCurTask->func == gDeadTaskFunc) {
        TRAP();
    } else {
        gCurTask->func = fixedCameraTask;
    }
    updateViewMatrix();
    fixedCameraTask();
}

typedef struct {
    s16 x, y, z;
    s16 pad6;
    SVECTOR vel;
    s32 X, Y, Z;
    u8 pad1C[4];
    SVECTOR ang;
    SVECTOR hist[16];
    SVECTOR rhist[16];
    SVECTOR rot;
    s16 idx;
    s16 pad132;
    u32 t;
    s16 mesh;
    s16 unk13A;
} Unk80020AFC;

extern SVECTOR D_800B61F4;
extern Unk800462F0_Mesh *gCameraPaths;
void evalPath(Unk800462F0_Mesh *m, u32 t, s32 a, SVECTOR *pos, SVECTOR *ang);
void transformPointZYX(SVECTOR *rot, SVECTOR *v, SVECTOR *base, SVECTOR *out);
void lookAtAngles(Unk8002A35C *from, Unk8002A35C *to, Unk8002A35C *out);

void initPathFollow(Unk80020AFC *p, SVECTOR *d) {
    u8 unused[8];
    s16 i;
    SVECTOR v = D_800B61F4;

    if (p->unk13A == 0) {
        p->idx = 0;
        p->unk13A = -1;
        gCameraPaths[p->mesh].unk104 = 0;
        evalPath(&gCameraPaths[p->mesh], 0, 1, (SVECTOR *)p, &p->ang);
        p->x += d->vx;
        p->z += d->vz;
        transformPointZYX(&p->ang, &v, (SVECTOR *)&gZeroVec, &gTempPos);
        i = 15;
        do {
            (p->hist + i)->vx = p->x;
            (p->hist + i)->vy = p->y;
            (p->hist + i)->vz = p->z;
            (p->rhist + i)->vx = gTempPos.vx;
            (p->rhist + i)->vy = gTempPos.vy;
            (p->rhist + i)->vz = gTempPos.vz;
        } while (i--);
        p->X = p->x * 16;
        p->Y = p->y * 16;
        p->Z = p->z * 16;
        p->rot.vx = gTempPos.vx * 16;
        p->rot.vy = gTempPos.vy * 16;
        p->rot.vz = gTempPos.vz * 16;
    }
}

void followPath(Unk80020AFC *p, SVECTOR *d) {
    u8 unused[8];
    SVECTOR v = D_800B61F4;

    if (gTaskPtrs[1] == NULL) {
        return;
    }
    if (p->t > gCameraPaths[p->mesh].len) {
        p->t = gCameraPaths[p->mesh].len;
    }
    evalPath(&gCameraPaths[p->mesh], p->t, 1, &p->vel, &p->ang);
    p->vel.vx += d->vx;
    p->vel.vz += d->vz;
    p->X -= p->hist[p->idx].vx;
    p->Y -= p->hist[p->idx].vy;
    p->Z -= p->hist[p->idx].vz;
    p->hist[p->idx].vx = p->vel.vx;
    p->hist[p->idx].vy = p->vel.vy;
    p->hist[p->idx].vz = p->vel.vz;
    p->X += p->vel.vx;
    p->Y += p->vel.vy;
    p->Z += p->vel.vz;
    transformPointZYX(&p->ang, &v, (SVECTOR *)&gZeroVec, &gTempPos);
    p->rot.vx -= p->rhist[p->idx].vx;
    p->rot.vy -= p->rhist[p->idx].vy;
    p->rot.vz -= p->rhist[p->idx].vz;
    p->rhist[p->idx].vx = gTempPos.vx;
    p->rhist[p->idx].vy = gTempPos.vy;
    p->rhist[p->idx].vz = gTempPos.vz;
    p->rot.vx += gTempPos.vx;
    p->rot.vy += gTempPos.vy;
    p->rot.vz += gTempPos.vz;
    p->idx = (p->idx + 1) % 16;
    p->x = p->X / 16;
    p->y = p->Y / 16;
    p->z = p->Z / 16;
    lookAtAngles((Unk8002A35C *)&p->rot, &gZeroVec, (Unk8002A35C *)&p->ang);
}

typedef struct {
    s16 unk0;
    s16 y0;
    u8 pad4[6];
    s16 y1;
    u8 padC[6];
    s16 unk12;
    u8 pad14[0xEC];
    s32 len;
    u8 pad104[0xA4];
    s16 kind;
} Unk800B7318;

typedef struct {
    u8 pad0[0x150];
    s16 unk150;
    u8 pad152[2];
    u32 unk154;
    u8 pad158[6];
    s16 unk15E;
    s16 unk160;
    u8 pad162[0x14];
    s16 unk176;
    s16 unk178;
    s16 unk17A;
    u8 pad17C[8];
    s16 unk184;
} Unk80020E50;

typedef struct {
    s16 op[32];
    s16 arg[64];
} Unk80020E50_Script;

typedef struct {
    u8 pad0[0x100];
    s32 unk100;
    u8 pad104[0xA8];
} Unk80020E50_Mesh;

typedef struct {
    u8 pad0[8];
    u32 unk8;
    u8 padC[6];
    s16 unk12;
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 unk1A;
} Unk80020E50_Obj;

extern Unk80020E50_Obj *gSpawns;
extern SVECTOR gCameraRot;
extern u8 *gRoutes;
extern u8 gColorRed[];
extern u8 gColorWhite[];
typedef struct {
    u8 pad0[0x1C];
    s16 reloads;
    s16 slotState;
    s16 unk20;
    s16 unk22;
    s16 weapon;
    s16 unk26;
    s16 damage;
    s16 fireMode;
    s16 nextWeapon;
    s16 unk2E;
} Unk801F77E8;

extern Unk801F77E8 gWeaponSlots[2];
extern Unk801F77E8 D_801F7818;
extern s16 gCurWeapon;
extern s16 gFireMode;
extern s16 D_800B7390;
extern s16 D_800B6C80;
extern s16 D_800B6F98;
extern u8 gScriptFlags[];
extern s16 D_800B641A;
extern s16 D_800B6418;
extern s16 gCameraPathId;
extern Unk800B7318 *gCurCameraPath;
void showBonusText(s16 arg0);
void playScriptSpeech();

void runCameraOp(Unk80020E50 *p) {
    s16 n = 0;
    s16 more;
    s16 op;
    s16 arg;
    s16 i;
    s32 v;
    Unk80020E50_Script *t;
    Unk801F77E8 *s;

    if (gTaskPtrs[2] == NULL) {
        return;
    }
    do {
        n++;
        t = (Unk80020E50_Script *)gRoutes + p->unk178;
        op = t->op[p->unk160];
        arg = t->arg[p->unk160];
        more = 0;
        if (n > 16) {
            drawText(0x140, 0x78, "CAMERA CRASHED", 2000, 2000, gColorRed, gColorWhite);
            p->unk160 = 0;
            return;
        }
        switch (op) {
        case 60:
            p->unk184 = arg * 5;
            p->unk160++;
            more = -1;
            continue;
        case 39:
            playScriptSpeech(arg, &gCameraPos);
            break;
        case 58:
            if (arg == 2) {
                s = &D_801F7818;
            } else {
                gCurWeapon = arg;
                s = &gWeaponSlots[0];
            }
            s->unk2E = gFireMode;
            s->nextWeapon = arg;
            s->unk22 = -1;
            s->unk20 = 0;
            s->reloads = 0;
            v = 1;
            s->slotState = v;
            break;
        case 59:
            gWeaponSlots[0].unk2E = arg;
            gWeaponSlots[0].slotState = 1;
            gWeaponSlots[0].reloads = 0;
            gWeaponSlots[0].nextWeapon = gCurWeapon;
            gFireMode = arg;
            p->unk160++;
            more = -1;
            continue;
        case 31:
            if (arg == 13) {
                D_800B7390 = -1;
            }
            if (arg == 7) {
                D_800B6C80 = 0;
            }
            break;
        case 32:
            if (arg == 13) {
                D_800B7390 = 0;
            }
            if (arg == 7) {
                D_800B6C80 = -1;
            }
            break;
        case 50:
            v = arg;
            p->unk17A = v * 10;
            break;
        case 55:
            D_800B6F98 = arg;
            p->unk160++;
            more = -1;
            continue;
        case 10:
            gScriptFlags[arg] = 0xFF;
            break;
        case 6:
            p->unk178 = arg - 1;
            p->unk160 = 0;
            more = -1;
            continue;
        case 66:
            D_800B641A = arg << 7;
            p->unk160++;
            more = -1;
            continue;
        case 35:
            showBonusText(arg - 1);
            break;
        case 67:
            D_800B6418 = arg << 7;
            p->unk160++;
            more = -1;
            continue;
        case 7:
            gCurCameraPath = (Unk800B7318 *)&((Unk80020E50_Mesh *)gCameraPaths)[arg - 1];
            p->unk154 = p->unk17A * ((Unk80020E50_Mesh *)gCurCameraPath)->unk100 / 100;
            p->unk17A = 0;
            gCameraPathId = arg - 1;
            i = 0xFF;
            do {
                if (gSpawns[i].unk14 == gCameraPathId && gSpawns[i].unk8 < p->unk154 && gSpawns[i].unk12 == 0) {
                    gSpawns[i].unk18 = -1;
                }
            } while (i--);
            p->unk150 = 0;
            p->unk15E = 0;
            p->unk160++;
            p->unk176 = gCameraRot.vy;
            i = 0xFF;
            do {
                if (gSpawns[i].unk14 == gCameraPathId && gSpawns[i].unk8 >= p->unk154) {
                    gSpawns[i].unk18 = 0;
                }
            } while (i--);
            continue;
        case 11:
            p->unk160 = arg - 1;
            more = -1;
            continue;
        case 8:
            if (gScriptFlags[arg] == 0) {
                p->unk160 += 2;
                more = -1;
                continue;
            }
            break;
        case 9:
            if (gScriptFlags[arg] != 0) {
                p->unk160 += 2;
                more = -1;
                continue;
            }
            break;
        default:
            continue;
        }
        p->unk160++;
        more = -1;
    } while (more != 0);
}

extern SVECTOR gCameraLean;

void setCameraLean(s16 x, s16 y, s16 z) {
    gCameraLean.vx = stepTowards(gCameraLean.vx, x, 1);
    gCameraLean.vy = stepTowards(gCameraLean.vy, y, 1);
    gCameraLean.vz = stepTowards(gCameraLean.vz, z, 1);
}

extern SVECTOR gCameraBob;

void setCameraBob(s16 x, s16 y, s16 z) {
    gCameraBob.vx = stepTowards(gCameraBob.vx, x, 1);
    gCameraBob.vy = stepTowards(gCameraBob.vy, y, 1);
    gCameraBob.vz = stepTowards(gCameraBob.vz, z, 1);
}

void bobCameraRot(s32 angle) {
    s16 scale = 0x1000 - ((gProjDist - 0x100) << 12) / 0x300;

    gCameraRot.vy += (gSinTable[angle & 0xFFF] * (s16)((gCameraBob.vy * (scale / 2)) >> 12)) >> 12;
    gCameraRot.vz += (gSinTable[(angle + 0x400) & 0xFFF] * (s16)((gCameraBob.vz * (scale / 2)) >> 12)) >> 12;
    gCameraRot.vx += absInt(gSinTable[(angle + 0x400) & 0xFFF] * (s16)((gCameraBob.vx * (scale / 2)) >> 12)) >> 12;
}

void bobCameraPos(s32 angle) {
    s16 scale = 0x1000 - ((gProjDist - 0x100) << 12) / 0x300;

    gCameraPos.vy += ABS(gSinTable[angle & 0xFFF] * (s16)((gCameraBob.vy * (scale / 2)) >> 12)) >> 12;
    gCameraPos.vx += ABS(gSinTable[angle & 0xFFF] * (s16)((gCameraBob.vx * (scale / 2)) >> 12)) >> 12;
    gCameraPos.vz += ABS(gSinTable[angle & 0xFFF] * (s16)((gCameraBob.vz * (scale / 2)) >> 12)) >> 12;
}

typedef struct {
    u8 pad0[0x16C];
    s32 unk16C;
} Unk80021780;

void bobCameraRot(s32 arg);
void bobCameraPos(s32 arg);

void cameraSlowSmooth(void) {
    s32 p = ((Unk80021780 *)gTaskPtrs[1]->vals)->unk16C;

    setCameraBob(0, 0, 0);
    setCameraLean(0, 0, 0);
    bobCameraRot(p);
    bobCameraPos(p);
}

typedef struct {
    u8 pad0[0x24];
    s32 unk24;
    u8 pad28[0x10];
    SVECTOR trail[16];
    u8 padB8[0x9C];
    u32 unk154;
    u8 pad158[0xA];
    s16 unk162;
    s16 unk164;
    s16 unk166;
    u8 pad168[4];
    s32 unk16C;
} Unk800217DC;

extern Unk800B7318 *gCurCameraPath;

void cameraJump(void) {
    Unk800217DC *p = (Unk800217DC *)gTaskPtrs[1]->vals;
    s32 t = p->unk154;
    s32 n = gCurCameraPath->len;
    s32 d = -2;
    s32 h = t / 2 * (n * 2 + (t - 1) * d);
    s32 den;
    s32 i;

    if (n == 0) {
        return;
    }
    if (t >= n) {
        t = p->unk16C;
        setCameraBob(0, 0, 0);
    } else {
        den = n / 2 * (n * 2 + (n / 2 - 1) * d);
        p->unk162 = gCameraPos.vx;
        p->unk166 = gCameraPos.vz;
        h = h * (gCurCameraPath->y1 - gCurCameraPath->y0) / den;
        if (h < 0) {
            h = 0;
        }
        t = (p->unk154 << 12) / gCurCameraPath->len;
        gCameraPos.vy = lerp12(gCurCameraPath->y0, gCurCameraPath->unk12, t) + h;
        i = 16;
        while (i-- != 0) {
            p->trail[i].vy = gCameraPos.vy;
        }
        p->unk24 = gCameraPos.vy * 16;
        t = p->unk16C += 0x40;
        setCameraBob(0, 0x20, 0x20);
    }
    setCameraLean(0, 0, 0);
    bobCameraRot(t);
    bobCameraPos(t);
}

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Unk800219ECPos;

typedef struct {
    u8 pad0[0x162];
    Unk800219ECPos unk162;
    u8 pad168[4];
    s32 unk16C;
} Unk800219EC;

void cameraWalk(void) {
    Unk800219EC *p = (Unk800219EC *)gTaskPtrs[1]->vals;
    s32 buf;

    p->unk16C += distanceXZ(&gCameraPos, &p->unk162) * 5;
    p->unk162.x = gCameraPos.vx;
    buf = p->unk16C;
    p->unk162.z = gCameraPos.vz;
    setCameraBob(0x10, 0x10, 0x10);
    setCameraLean(0, 0x10, 0);
    bobCameraRot(buf);
    bobCameraPos(buf);
}

void cameraCreep(void) {
    Unk800219EC *p = (Unk800219EC *)gTaskPtrs[1]->vals;
    s32 buf;

    p->unk16C += distanceXZ(&gCameraPos, &p->unk162) * 5;
    p->unk162.x = gCameraPos.vx;
    buf = p->unk16C;
    p->unk162.z = gCameraPos.vz;
    setCameraBob(0x10, 0x10, 0x10);
    setCameraLean(0, 0x40, 0);
    bobCameraRot(buf);
    bobCameraPos(buf);
}

void cameraCrawl(void) {
    Unk800219EC *p = (Unk800219EC *)gTaskPtrs[1]->vals;
    s32 buf;

    p->unk16C += distanceXZ(&gCameraPos, &p->unk162) * 8;
    p->unk162.x = gCameraPos.vx;
    buf = p->unk16C;
    p->unk162.z = gCameraPos.vz;
    setCameraBob(0x20, 0x20, 0x20);
    setCameraLean(0, 0x40, 0);
    bobCameraRot(buf);
    bobCameraPos(buf);
}

typedef struct {
    u8 pad0[0x170];
    s16 unk170;
    s16 unk172;
    s16 unk174;
    s16 unk176;
} Unk80021BC8;

/* s16 here, s32 in dh2.c: the calls differ. */
s16 randRange(s32 n);

void cameraVehicle(void) {
    Unk80021BC8 *p = (Unk80021BC8 *)gTaskPtrs[1]->vals;
    u8 unused[8];
    s32 old;
    s32 y;
    s32 angle;

    gCameraPos.vy += p->unk170;
    p->unk170 += p->unk172;
    p->unk172 -= gFrameStep * 3;
    if (p->unk170 < 0) {
        p->unk170 = 0;
        if (p->unk172 >= -3) {
            p->unk172 = 0;
        } else {
            p->unk172 = ABS(p->unk172 / 2);
        }
        if (p->unk174-- < 0) {
            p->unk172 = randRange(0x20) + 0x20;
            p->unk174 = randRange(0x32);
        }
    }
    angle = (p->unk172 * 12) & 0xFFF;
    if (p->unk170 != 0) {
        gCameraRot.vx -= gSinTable[angle] >> 7;
    }
    old = p->unk176;
    y = gCameraRot.vy;
    p->unk176 = y;
    gCameraRot.vz -= (old - y) * 4;
    gCameraRot.vy += randRange(8) - 4;
    gCameraRot.vx += randRange(8) - 4;
}

void cameraJog(void) {
    Unk800219EC *p = (Unk800219EC *)gTaskPtrs[1]->vals;
    s32 buf;

    p->unk16C += distanceXZ(&gCameraPos, &p->unk162) * 3;
    p->unk162.x = gCameraPos.vx;
    buf = p->unk16C;
    p->unk162.z = gCameraPos.vz;
    setCameraBob(0x20, 0x20, 0x20);
    setCameraLean(0, 0x20, 0);
    bobCameraRot(buf);
    bobCameraPos(buf);
}

typedef struct {
    u8 pad0[0x188];
    s16 unk188;
    s16 unk18A;
    s16 unk18C;
    s16 unk18E;
} Unk80021E10;

extern s16 D_800B6E94[];

void cameraFall(void) {
    Unk80021E10 *p = (Unk80021E10 *)gCurTask->vals;

    p->unk188 += p->unk18A;
    p->unk18A -= gFrameStep * 4;
    D_800B6E94[0] += p->unk18C;
    p->unk18C += p->unk18E;
    if (p->unk188 <= 0x80) {
        p->unk188 = 0x80;
        p->unk18A = ABS(p->unk18A) / 2;
        p->unk18E = -p->unk18E / 2;
        if (p->unk18A < 0x10) {
            p->unk18A = 0;
            p->unk18E = 0;
        }
    }
}

typedef struct {
    s16 x, y, z;
    s16 pad6;
    s16 unk8, unkA, unkC;
    s16 padE;
    Unk80020AFC cam;
    u8 pad14C[4];
    s16 unk150;
    s16 pad152;
    u32 unk154;
    s32 unk158;
    s16 unk15C;
    s16 unk15E;
    u8 pad160[0x24];
    u16 unk184;
    s16 unk186;
    u16 unk188;
    u8 pad18A[6];
    s16 unk190;
} Unk80021EDC;

typedef struct {
    s16 speed;
    s16 pad2;
    void (*fn)(void);
    u8 pad8[0x10];
} Unk800968F8;

extern Unk800968F8 D_800968F8[];
extern s16 gCameraPathId;
extern s16 gActorCount;
extern u8 gColorGreen[];
void wipeInitTask(void);
void drawNumber();
void runCameraOp();

void cameraTask(void) {
    Unk80021EDC *p = (Unk80021EDC *)gCurTask->vals;

    p->cam.mesh = gCameraPathId;
    p->cam.t = p->unk154;
    followPath(&p->cam, (SVECTOR *)&gZeroVec);
    gCameraRot.vx = p->cam.ang.vx;
    gCameraRot.vy = p->cam.ang.vy;
    gCameraRot.vz = p->cam.ang.vz;
    gCameraPos.vx = p->cam.x;
    gCameraPos.vy = p->cam.y;
    gCameraPos.vz = p->cam.z;
    if (p->unk190) {
        cameraFall();
        gActorCount = -1;
    } else {
        D_800968F8[gCurCameraPath->kind].fn();
    }
    p->x = gCameraRot.vx;
    p->y = gCameraRot.vy;
    p->z = gCameraRot.vz;
    gCameraPos.vy += p->unk188;
    p->unk8 = gCameraPos.vx;
    p->unkA = gCameraPos.vy;
    p->unkC = gCameraPos.vz;
    if (p->unk15E) {
        runCameraOp(p);
    }
    if (gGameMode == 5) {
        p->unk186 += gFrameStep;
        if (p->unk186 > 1000) {
            gEndReason = 2;
            createPlainTask(wipeInitTask, 0x58);
            gScoreScreenOn = 1;
        }
        p->unk150 = 0;
        gActorCount = 0;
        if (p->unk154 >= gCurCameraPath->len) {
            p->unk15E = -1;
            runCameraOp(p);
        }
    }
    if (gActorCount == 0) {
        if (p->unk150 == 0) {
            if (p->unk154 >= gCurCameraPath->len) {
                p->unk150 = -1;
                p->unk15C = 10;
                p->unk158 = 0;
            }
            if (p->unk154 < gCurCameraPath->len) {
                p->unk154 += D_800968F8[gCurCameraPath->kind].speed * gFrameStep;
            }
        } else {
            p->unk158 += p->unk184 * gFrameStep;
        }
    }
    if (gDebugView != 0) {
        drawNumber(220, 180, p->unk154, 2000, 1280, gColorGreen, gColorGreen);
        drawNumber(280, 180, gCameraPathId, 2000, 1280, gColorGreen, gColorGreen);
    }
}

void initPathFollow(Unk80020AFC *, SVECTOR *);
void cameraTask(void);

typedef struct {
    u8 pad0[0x10];
    u8 unk10[0x134];
    s32 unk144;
    s16 unk148;
    s16 unk14A;
    u8 pad14C[8];
    s32 unk154;
    u8 pad158[8];
    s16 unk160;
    u8 pad162[0xE];
    s16 unk170;
    s16 unk172;
    s16 unk174;
    s16 pad176;
    s16 unk178;
    s16 unk17A;
    u8 pad17C[8];
    s16 unk184;
    s16 unk186;
    s16 unk188;
    u8 pad18A[6];
    s16 unk190;
} Unk8002225C;

extern s16 D_800B6F98;

void cameraInitTask(void) {
    Unk8002225C *p = (Unk8002225C *)gCurTask->vals;

    p->unk188 = 400;
    p->unk170 = 0;
    p->unk172 = 0;
    p->unk174 = randRange(50);
    p->unk190 = 0;
    p->unk160 = 0;
    if (gGameMode == 5) {
        p->unk178 = 0x7F;
        p->unk160 = randRange(3);
    } else {
        p->unk178 = 0;
    }
    gCameraPathId = 0;
    p->unk154 = 0;
    p->unk184 = 100;
    p->unk14A = 0;
    p->unk144 = 0;
    p->unk17A = 0;
    p->unk186 = 0;
    D_800B6F98 = 0;
    runCameraOp(p);
    p->unk148 = gCameraPathId;
    gCameraLean.vx = gZeroVec.x;
    gCameraLean.vy = gZeroVec.y;
    gCameraLean.vz = gZeroVec.z;
    gCameraBob.vx = gZeroVec.x;
    gCameraBob.vy = gZeroVec.y;
    gCameraBob.vz = gZeroVec.z;
    initPathFollow((Unk80020AFC *)p->unk10, (SVECTOR *)&gZeroVec);
    if (gCurTask->func == gDeadTaskFunc) {
        TRAP();
    } else {
        gCurTask->func = cameraTask;
    }
}

extern s16 gMoviePlaying;
extern s32 *gMovieImage;

void resetMovie(void) {
    gMoviePlaying = -1;
    gMovieImage = 0;
}

void shutDown(void) {
    closeVblankEvent();
    DrawSync(0);
    VSync(0);
    ResetGraph(3);
    ResetCallback();
    if (gGunStarted != 0) {
        SelectGun(0, 0);
        SelectGun(1, 0);
    }
    StopGun();
    ResetGun();
    StopPAD();
    PadStop();
    stopCdAudio();
    flushICache();
}

void func_80022454(void) {
    u8 unused[16];
}

void initRawFT4Bufs(void) {
    s16 i;
    s16 j;
    POLY_FT4 *p;

    i = 1;
    do {
        j = 2399;
        do {
            p = &((POLY_FT4 *)gFrameBuffers[i].data)[j];
            SetPolyFT4(p);
            SetShadeTex(p, 1);
        } while (j--);
    } while (i--);
}

typedef struct {
    RECT r;
    u8 pad8[0xC];
} MapView;

extern MapView D_800932D4[];
extern MapView D_800933B0[];
extern volatile s16 gDrawStep;
extern void SetDrawOffset(void *p, u16 *ofs);

void addDrawEnv(void) {
    u8 *p;

    if ((u8 *)gNextPrim - gPrimStart > 0xD7FF) {
        return;
    }
    p = gNextPrim;
    if (gSaveData->usRelease != 0) {
        SetDrawArea(p, &D_800932D4[gDrawSteps[gDrawStep].unk0].r);
    } else {
        SetDrawArea(p, &D_800933B0[gDrawSteps[gDrawStep].unk0].r);
    }
    AddPrim(gCurOt, p);
    p += 0xC;
    if (gSaveData->usRelease != 0) {
        SetDrawOffset(p, (u16 *)&D_800932D4[gDrawSteps[gDrawStep].unk0]);
    } else {
        SetDrawOffset(p, (u16 *)&D_800933B0[gDrawSteps[gDrawStep].unk0]);
    }
    AddPrim(gCurOt, p);
    p += 0xC;
    gNextPrim = p;
}

/* One draw environment per map view, picked by PathNode.unk2. */
typedef struct {
    DRAWENV env;
    u8 pad5C[0x14];
} MapScreen;

extern MapScreen gDrawEnvs[];

extern s16 D_800B6430;
extern s16 D_800B63B4;
extern s16 D_800B63B6;
extern s16 D_800B63B8;
extern volatile s16 gShownDispBuffer;
extern volatile s16 gWantedDispBuffer;
extern s16 D_800B6F10;
extern s32 D_800B6434;

void initDrawEnvs(void) {
    s16 i;
    RECT r[4] = { { 0, 0, 512, -1 }, { 512, 0, 512, -1 }, { 0, 0, 320, -1 }, { 320, 0, 320, -1 } };

    if (gSaveData->usRelease != 0) {
        r[3].h = r[2].h = r[1].h = r[0].h = 240;
    } else {
        r[3].h = r[2].h = r[1].h = r[0].h = 256;
    }
    i = 4;
    while (i-- != 0) {
        gDrawEnvs[i].env.dtd = 1;
        gDrawEnvs[i].env.isbg = 1;
        if (D_800B6430 != 0) {
            gDrawEnvs[i].env.r0 = 0;
            gDrawEnvs[i].env.g0 = 0;
            gDrawEnvs[i].env.b0 = 0;
        } else {
            gDrawEnvs[i].env.r0 = D_800B63B4;
            gDrawEnvs[i].env.g0 = D_800B63B6;
            gDrawEnvs[i].env.b0 = D_800B63B8;
        }
        gDrawEnvs[i].env.tw.x = 0;
        gDrawEnvs[i].env.tw.y = 0;
        gDrawEnvs[i].env.tw.w = 255;
        gDrawEnvs[i].env.tw.h = 255;
        gDrawEnvs[i].env.clip.x = r[i].x;
        gDrawEnvs[i].env.clip.y = r[i].y;
        gDrawEnvs[i].env.clip.w = r[i].w;
        gDrawEnvs[i].env.clip.h = r[i].h;
        gDrawEnvs[i].env.ofs[0] = r[i].x;
        gDrawEnvs[i].env.ofs[1] = r[i].y;
    }
    gDrawStep = 1;
    gWantedDispBuffer = 0;
    gShownDispBuffer = 0;
    D_800B6F10 = 0;
    D_800B6434 = 0;
}

INCLUDE_RODATA("asm/dh2/nonmatchings/map", D_800880B8);

void SetGeomOffset(s32 a, s32 b);

void setNextGeomOffset(void) {
    s16 i = gDrawStep + 1;

    if (gDrawSteps[i].unk0 == -1) {
        i = 0;
    }
    SetGeomOffset(gDrawEnvs[gDrawSteps[i].unk2].env.clip.w >> 1, gDrawEnvs[gDrawSteps[i].unk2].env.clip.h >> 1);
}

typedef struct {
    u32 tag;
    u32 code[2];
} DR_OFFSET;

extern u16 D_8015EB9E;
extern TILE D_800934EC;

void drawGunFlash(void) {
    DR_AREA area;
    DR_OFFSET ofs;
    POLY_FT3 tp;

    VSync(0);
    if (gSaveData->usRelease != 0) {
        SetDrawArea(&area, &D_800932D4[gDrawSteps[gDrawStep].unk0].r);
        SetDrawOffset(&ofs, (u16 *)&D_800932D4[gDrawSteps[gDrawStep].unk0]);
    } else {
        SetDrawArea(&area, &D_800933B0[gDrawSteps[gDrawStep].unk0].r);
        SetDrawOffset(&ofs, (u16 *)&D_800933B0[gDrawSteps[gDrawStep].unk0]);
    }
    SetPolyFT3(&tp);
    tp.x0 = 0;
    tp.x1 = 0;
    tp.x2 = 0;
    tp.tpage = D_8015EB9E;
    DrawPrim(&tp);
    DrawPrim(&area);
    DrawPrim(&ofs);
    SetTile(&D_800934EC);
    SetSemiTrans(&D_800934EC, 1);
    DrawPrim(&D_800934EC);
}

extern s16 D_800B70B8;
extern u8 *gPadBuffer0;
extern u8 *gPadBuffer1;

void initPads(void) {
    if (D_800B70B8 == 1) {
        if (gPadTypes == 4) {
            if (gGunStarted != 0) {
                SelectGun(0, 0);
                SelectGun(1, 0);
            }
            StopGun();
            StopPAD();
            if (gGunStarted == 0) {
                ResetCallback();
                InitGun(gPadBuffer0 + 4, gPadBuffer1 + 4, 0x12);
                gGunStarted = -1;
            }
            StartPAD();
            StartGun();
            SelectGun(0, 1);
            D_800B70B8 = 0;
            if (gHealth >= 6) {
                gHealth = 5;
            }
        } else {
            D_800B70B8 = 0;
        }
    } else if (D_800B70B8 == 2) {
        if (gGunStarted != 0) {
            SelectGun(0, 0);
            SelectGun(1, 0);
        }
        StopGun();
        StopCARD();
        D_800B70B8 = 0;
    }
}

extern s16 D_800B7058;
extern s16 D_800B6F08;
extern s32 D_800B6B68;
extern s16 D_800B7078;
extern s16 D_800B7380;
extern s16 D_800B71E0;
extern s16 D_800B7388;
extern s16 D_800B7308;
extern s16 D_800B6EA0;
extern u16 gFrameIndex;
extern u32 *D_800B7060;
extern s32 gLastFrameCount;
extern s32 D_800B63C0;
extern void FntFlush(s32 id);
void latchPadEvents(void);

void flipFrame(void) {
    u8 unused[8];
    s16 next;
    s16 n;
    s32 i;
    s32 id;

    initPads();
    D_800B7058 = 100;
    D_800B6F08 = 120;
    if (gDebugView != 0) {
        FntFlush(D_800B6B68);
    }
    D_800B7078 = 1;
    D_800B7380 = 0x20;
    latchPadEvents();
    next = gDrawSteps[gDrawStep].unk0;
    gDrawStep += 1;
    if (gDrawSteps[gDrawStep].unk0 == -1) {
        gDrawStep = 0;
    }
    if (next != gDrawSteps[gDrawStep].unk0) {
        if (gPadTypes == 4 && D_800B71E0 != 0 && gGameMode == 3 && gScoreScreenOn == 0 && D_800B7388 == 0) {
            drawGunFlash();
            D_800B71E0 = 0;
        }
        if (gVblankEventOpen != 0) {
            n = 4;
            while (gShownDispBuffer != gWantedDispBuffer && n--) {
                VSync(0);
            }
            gWantedDispBuffer = next;
            while (gShownDispBuffer != gWantedDispBuffer && n--) {
                VSync(0);
            }
        } else {
            gWantedDispBuffer = next;
            VSync(0);
        }
    }
    PutDrawEnv(&gDrawEnvs[gDrawSteps[gDrawStep].unk2].env);
    D_800B7308 = gDrawEnvs[gDrawSteps[gDrawStep].unk2].env.clip.x;
    i = gDrawStep + 1;
    if (gDrawSteps[i].unk0 == -1) {
        i = 0;
    }
    D_800B6EA0 = gDrawSteps[i].unkC;
    if (gDrawSteps[gDrawStep].unk8 != NULL) {
        gDrawSteps[gDrawStep].unk8();
    }
    setNextGeomOffset();
    DrawOTag(gCurOt + 0x3FF);
    id = (gFrameIndex + 1) & 1;
    gFrameIndex = id;
    D_800B63A8++;
    gCurOt = gFrameBuffers[id].ot;
    D_800B7060 = gFrameBuffers[id].ot2;
    gRawFT4Start = gNextRawFT4 = gFrameBuffers[id].data;
    gPrimStart = gNextPrim = gFrameBuffers[id].prim;
    ClearOTagR(gCurOt, 0x400);
    ClearOTagR(D_800B7060, 5);
    D_800B63C0 = gFrameStep;
    gFrameStep = gFrameCount - gLastFrameCount;
    gLastFrameCount = gFrameCount;
    if (gFrameStep > 8) {
        gFrameStep = 8;
    }
    if (gFrameStep < 0) {
        gFrameStep = 1;
    }
}

extern RECT D_800B6214;
extern volatile s32 D_800B725C;
extern u16 gMaskSelect;
extern s16 D_800B6390;
extern s16 D_800B72F8;
extern s16 D_800B63A6;
extern s16 D_800BD994[];
extern s16 D_80169F98[];
extern u8 D_801F9A57;
extern u8 D_80169FDC;
void updateWobble(s16 *angle, s16 *speed);
void startLoseMovie(void);
void loseMovieTask(void);
void storeProgress(void);
void copyFromPlayerSave(void);
void startWinMovie(void);
void winMovieTask(void);
void updateCdAudio(void);
void updateVoices(void);
void resetForMovie(void);
void startQuit(void);
void startLevel(void);

void gameTask(void) {
    RECT r = D_800B6214;
    u8 *flag;

    updateCdAudio();
    if (gOptions->unk0 != 0 && (gMaskSelect & *(volatile s32 *)&D_800B725C)) {
        gLevel = (gLoadedLevel + 1) % 8;
        gEndReason = 0;
    }
    gTaskArgs[0] = 100;
    D_800B6390 = 12;
    D_800B72F8 = 0;
    D_800B63A6 = *(volatile s32 *)gPadPressedMapped & gMaskSelect;
    DrawSync(0);
    flipFrame();
    updateVoices();
    updateWobble(D_800BD994, D_80169F98);
    flag = &D_801F9A57;
    if (*flag) {
        *flag = 0;
        if (gLoadedLevel == 7) {
            gGameMode = 11;
        } else {
            gLevel = (gLoadedLevel + 1) % 8;
            gEndReason = 0;
        }
    }
    if (gGameMode == 2) {
        resetForMovie();
        startTitleMovie();
        if (gCurTask->func == gDeadTaskFunc) {
            TRAP();
        } else {
            gCurTask->func = titleTask;
        }
    } else if (gGameMode == 4) {
        startLoseMovie();
        if (gCurTask->func == gDeadTaskFunc) {
            TRAP();
        } else {
            gCurTask->func = loseMovieTask;
        }
    } else if (gGameMode == 11) {
        storeProgress();
        D_80169FDC = 100;
        copyFromPlayerSave();
        startWinMovie();
        if (gCurTask->func == gDeadTaskFunc) {
            TRAP();
        } else {
            gCurTask->func = winMovieTask;
        }
    } else {
        if (gLevel != gLoadedLevel && gScoreScreenOn == 0) {
            createPlainTask(wipeInitTask, 0x3FF);
            gScoreScreenOn = 1;
        }
        if (gScoreScreenOn == 2) {
            if (gCurTask->func == gDeadTaskFunc) {
                TRAP();
            } else {
                gCurTask->func = startLevel;
            }
        }
        if (gGameMode == 9) {
            startQuit();
        }
    }
}

CreditLine D_80089568[] = {
    { "DIE HARD TRILOGY FROM", 0xFF, 0x40, 0x40, 0, 200, 0, 0, 0, 0x600, 0x400 },
    { "FOX INTERACTIVE", 0xFF, 0x40, 0x40, 0, 200, 0, 0, 0, 0x800, 0x400 },
    { "3 EXPLOSIVE ADVENTURES", 0xFF, 0x40, 0x40, 0, 200, 0, 0, 0, 0x600, 0x400 },
    { "ON 1 DISC \\ TAKE AIM AND", 0xFF, 0x40, 0x40, 0, 200, 0, 0, 0, 0x600, 0x400 },
    { "PLAY A SEGMENT FROM", 0xFF, 0x40, 0x40, 0, 200, 0, 0, 0, 0x600, 0x400 },
    { "DIE HARD 2 ^ DIE HARDER", 0xFF, 0x40, 0x40, 0, 200, 0, 0, 0, 0x600, 0x400 },
    { "", 0xFF, 0xFF, 0xFF, 0, 255, 0, 0, 0, 0x640, 0x3E8 },
};
CreditLine D_8008969C[] = {
    { " ", 0xFF, 0x40, 0x40, 0, 200, 0, 0, 0, 0x708, 0x800 },
    { "DIE HARD TRILOGY", 0xFF, 0x40, 0x40, 0, 200, 0, 0, 0, 0x708, 0x400 },
    { "e AND f  1996", 0xFF, 0x40, 0x40, 0, 200, 0, 0, 0, 0x600, 0x400 },
    { "FOX INTERACTIVE", 0xFF, 0x40, 0x40, 0, 200, 0, 0, 0, 0x800, 0x400 },
    { "ALL RIGHTS RESERVED", 0xFF, 0x40, 0x40, 0, 200, 0, 0, 0, 0x600, 0x400 },
    { "", 0xFF, 0xFF, 0xFF, 0, 255, 0, 0, 0, 0x640, 0x3E8 },
};
INCLUDE_DATA("asm/dh2/nonmatchings/map", D_800897A4);
INCLUDE_DATA("asm/dh2/nonmatchings/map", D_800897F4);
