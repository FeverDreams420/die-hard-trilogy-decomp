#include "common.h"
#include "psyq/libgte.h"
#include "task.h"
#include "dh3/game_29F84.h"
#include "dh3/game_3B178.h"
#include "dh3/game_types.h"
#include "dh3/game.h"
#include "dh3/engine/sound.h"
#include "dh3/engine/system.h"
#include "dh3/game_4C828.h"
#include "dh3/game_6B424.h"
#include "dh3/game_6DE04.h"
#include "dh3/game_6E984.h"
#include "dh3/gfx/mesh.h"
#include "dh3/gfx/transform.h"
#include "dh3/level/level_setup.h"
#include "dh3/ui/results.h"

s16 randRange(s32);
void removeTasksByFlags(s16 mask);
void *getPackEntry(void *data, s16 i);

INCLUDE_SDATA("asm/dh3/nonmatchings/level/level_setup", D_800B5880);

s16 clipQuadFT4(POLY_FT4 *p) {
    s32 d;
    s32 n;
    s32 dx;
    s32 dv;
    s32 sx;
    s32 sv;
    s32 den;

    if (p->y0 < 0 && p->y1 < 0 && p->y2 < 0 && p->y3 < 0) {
        return 2;
    }
    if (p->y0 < 0 && p->y1 < 0) {
        if (p->y2 < 0) {
            d = p->y3 - p->y2;
            if (d != 0) {
                d = (p->y2 << 16) / d;
                p->u2 -= d >> 11;
                p->x2 = p->x2 - ((p->x3 - p->x2) * d >> 16) - 1;
            }
            d = p->y3 - p->y1;
            if (d != 0) {
                d = (p->y1 << 16) / d;
                p->v1 -= d >> 11;
                p->x1 = p->x1 - ((p->x3 - p->x1) * d >> 16) + 1;
            }
            p->y1 = 0;
            p->y2 = 0;
            p->x0 = p->x3;
            p->y0 = p->y3;
            p->u0 = p->u3;
            p->v0 = p->v3;
            return 1;
        }
        if (p->y3 < 0) {
            d = p->y2 - p->y3;
            if (d != 0) {
                d = (p->y3 << 16) / d;
                p->u3 += d >> 11;
                p->x3 = p->x3 - ((p->x2 - p->x3) * d >> 16) + 1;
            }
            d = p->y2 - p->y0;
            if (d != 0) {
                d = (p->y0 << 16) / d;
                p->v0 -= d >> 11;
                p->x0 = p->x0 - ((p->x2 - p->x0) * d >> 16) - 1;
            }
            p->y3 = 0;
            p->y0 = 0;
            p->x1 = p->x3;
            p->y1 = p->y3;
            p->u1 = p->u3;
            p->v1 = p->v3;
            return 1;
        }
        d = p->y2 - p->y0;
        if (d != 0) {
            d = (p->y0 << 16) / d;
            p->x0 = p->x0 - ((p->x2 - p->x0) * d >> 16) - 1;
            if (p->v0 < 0xE0) {
                p->v0 -= d >> 11;
            } else {
                p->v0 -= d >> 11;
                if (p->v0 < 0x20) {
                    p->v0 = 0xFF;
                }
            }
        }
        d = p->y3 - p->y1;
        if (d != 0) {
            d = (p->y1 << 16) / d;
            p->x1 = p->x1 - ((p->x3 - p->x1) * d >> 16) + 1;
            if (p->v1 < 0xE0) {
                p->v1 -= d >> 11;
            } else {
                p->v1 -= d >> 11;
                if (p->v1 < 0x20) {
                    p->v1 = 0xFF;
                }
            }
        }
        p->y1 = 0;
        p->y0 = 0;
        if (p->y2 > 240 && p->y3 > 240) {
            n = p->y2 - 240;
            dx = (p->x0 - p->x2) << 16;
            den = p->y0 - p->y2;
            dv = (p->v0 - p->v2) << 16;
            if (den != 0) {
                sx = dx / den;
                sv = dv / den;
            } else {
                sx = 0;
                sv = 0;
            }
            p->x2 -= sx * n >> 16;
            p->y2 = 240;
            p->v2 -= sv * n >> 16;
            n = p->y3 - 240;
            dx = (p->x1 - p->x3) << 16;
            den = p->y1 - p->y3;
            dv = (p->v1 - p->v3) << 16;
            if (den != 0) {
                sx = dx / den;
                sv = dv / den;
            } else {
                sx = 0;
                sv = 0;
            }
            p->x3 -= sx * n >> 16;
            p->y3 = 240;
            p->v3 -= sv * n >> 16;
            return 0;
        }
        return 0;
    }
    if (p->y2 < 0 && p->y3 < 0) {
        if (p->y0 < 0) {
            d = p->y1 - p->y0;
            if (d != 0) {
                d = (p->y0 << 16) / d;
                p->u0 -= d >> 11;
                p->x0 = p->x0 - ((p->x1 - p->x0) * d >> 16) + 1;
            }
            d = p->y1 - p->y3;
            if (d != 0) {
                d = (p->y3 << 16) / d;
                p->v3 += d >> 11;
                p->x3 = p->x3 - ((p->x1 - p->x3) * d >> 16) - 1;
            }
            p->y3 = 0;
            p->y0 = 0;
            p->x2 = p->x3;
            p->y2 = p->y3;
            p->u2 = p->u3;
            p->v2 = p->v3;
            return 1;
        }
        if (p->y1 < 0) {
            d = p->y0 - p->y1;
            if (d != 0) {
                d = (p->y1 << 16) / d;
                p->u1 += d >> 11;
                p->x1 = p->x1 - ((p->x0 - p->x1) * d >> 16) - 1;
            }
            d = p->y0 - p->y2;
            if (d != 0) {
                d = (p->y2 << 16) / d;
                p->v2 += d >> 11;
                p->x2 = p->x2 - ((p->x0 - p->x2) * d >> 16) + 1;
            }
            p->y2 = 0;
            p->y1 = 0;
            return 1;
        }
        d = p->y0 - p->y2;
        if (d != 0) {
            d = (p->y2 << 16) / d;
            p->v2 += d >> 11;
            p->x2 = p->x2 - ((p->x0 - p->x2) * d >> 16) + 1;
        }
        d = p->y1 - p->y3;
        if (d != 0) {
            d = (p->y3 << 16) / d;
            p->v3 += d >> 11;
            p->x3 = p->x3 - ((p->x1 - p->x3) * d >> 16) - 1;
        }
        p->y3 = 0;
        p->y2 = 0;
        if (p->y0 > 240 && p->y1 > 240) {
            n = p->y0 - 240;
            dx = (p->x2 - p->x0) << 12;
            den = p->y2 - p->y0;
            dv = (p->v2 - p->v0) << 12;
            if (den != 0) {
                sx = dx / den;
                sv = dv / den;
            } else {
                sx = 0;
                sv = 0;
            }
            p->x0 -= sx * n / 4096;
            p->y0 = 240;
            p->v0 -= sv * n / 4096;
            n = p->y1 - 240;
            dx = (p->x3 - p->x1) << 12;
            den = p->y3 - p->y1;
            dv = (p->v3 - p->v1) << 12;
            if (den != 0) {
                sx = dx / den;
                sv = dv / den;
            } else {
                sx = 0;
                sv = 0;
            }
            p->x1 -= sx * n / 4096;
            p->y1 = 240;
            p->v1 -= sv * n / 4096;
        }
        return 0;
    }
    if (p->y1 < 0 && p->y3 < 0) {
        d = p->y0 - p->y1;
        if (d != 0) {
            d = (p->y1 << 16) / d;
            p->u1 += d >> 11;
            p->x1 = p->x1 - ((p->x0 - p->x1) * d >> 16) - 1;
        }
        d = p->y2 - p->y3;
        if (d != 0) {
            d = (p->y3 << 16) / d;
            p->u3 += d >> 11;
            p->x3 = p->x3 - ((p->x2 - p->x3) * d >> 16) + 1;
        }
        p->y3 = 0;
        p->y1 = 0;
        return 0;
    }
    if (p->y0 < 0 && p->y2 < 0) {
        d = p->y1 - p->y0;
        if (d != 0) {
            d = (p->y0 << 16) / d;
            p->u0 -= d >> 11;
            p->x0 = p->x0 - ((p->x1 - p->x0) * d >> 16) + 1;
        }
        d = p->y3 - p->y2;
        if (d != 0) {
            d = (p->y2 << 16) / d;
            p->u2 -= d >> 11;
            p->x2 = p->x2 - ((p->x3 - p->x2) * d >> 16) - 1;
        }
        p->y0 = 0;
        p->y2 = 0;
    }
    return 0;
}

void assignBlocksToSwaps(void) {
    VECTOR v;
    s16 i;
    s16 j;
    u8 k;
    s32 d;
    s32 best;
    u8 bestk;

    i = 0x7F;
    do {
        j = 0x3F;
        do {
            k = gSwapPointCount;
            best = 32000;
            bestk = 0xFF;
            while (k--) {
                v.vx = (j << 12) + 0x800;
                v.vz = (i << 12) + 0x800;
                d = distanceXZ32(&v, &gSwapPoints[k]);
                if (d < best) {
                    best = d;
                    bestk = k;
                }
            }
            gMapBlocks[(j & 0x3F) + ((i & 0x7F) << 6)].area = bestk;
        } while (j--);
    } while (i--);
}

extern s32 *gMapData;

void mapLoaded(void) {
    gMapData = gLoadPtr;
    gLoadPtr = (s32 *)((u8 *)gLoadPtr + getFileSize(gLoadedLevel + 0x20));
    gLoadProgress = 100;
    gLoadState = 6;
    removeCurrentTask();
}

extern s16 gMapDepth;
extern s16 gMapWidth;
extern s32 *D_800B65E4;

void loadFarBlocksTask(void);

void unpackLevelTask(void) {
    s16 *state = (s16 *)gCurTask->vals;

    gMapDepth = 7;
    gMapWidth = 10;
    switch (*state) {
    case 0:
        gDebugStep = 4;
        gLoadProgress = 30;
        startTextureLoad();
        break;
    case 1:
        gDebugStep = 5;
        gLoadProgress = 40;
        loadSpawnersTask();
        break;
    case 2:
        gDebugStep = 6;
        loadFarBlocksTask();
        break;
    case 3:
        gDebugStep = 7;
        loadWallLinesTask();
        break;
    case 5:
        gDebugStep = 8;
        loadPathsTask();
        break;
    case 6:
        gDebugStep = 9;
        initPaths();
        break;
    case 8:
        gDebugStep = 10;
        gLoadProgress = 50;
        clearBombPoints();
        startModelLoad(getPackEntry(gLevelPack, 8));
        break;
    case 9:
        gDebugStep = 11;
        gLoadProgress = 75;
        startFileLoad(gLoadPtr, gLoadedLevel + 0x20);
        gLoadDoneFunc = mapLoaded;
        D_800B65E4 = gLoadPtr;
        gCurTask->func = loadFileTask;
        return;
    }
    (*state)++;
}

INCLUDE_RODATA("asm/dh3/nonmatchings/level/level_setup", D_80086DB4);

INCLUDE_RODATA("asm/dh3/nonmatchings/level/level_setup", D_80086DC0);

INCLUDE_RODATA("asm/dh3/nonmatchings/level/level_setup", D_80086DCC);

extern s32 *gFarBlockData;

void loadFarBlocksTask(void) {
    gCopySrc = getPackEntry(gLevelPack, 3);
    gCopyPos = 0;
    gCopyDest = gLoadPtr;
    gCopySize = getPackEntrySize(gLevelPack, 3);
    gFarBlockData = gLoadPtr;
    gLoadPtr = (s32 *)((u8 *)gLoadPtr + gCopySize);
    gCurTask->saved = gCurTask->func;
    gCurTask->func = copyDataTask;
}

void copyDataTask(void) {
    u16 i;

    i = 0x3FF;
    do {
        *gCopyDest++ = *gCopySrc++;
    } while (i--);
    gCopyPos += 0x1000;
    if (gCopyPos >= gCopySize) {
        gCurTask->func = gCurTask->saved;
    }
}

extern s16 gPlayerCarType;
extern s16 gCarDamage;
extern s16 gCurLevel;

void initWallLines(void);
void storeProgress(void);

void initLevel(s16 level) {
    initTexInfo();
    gNextDrawSteps = gDrawStepsNormal;
    if (level == 12) {
        gBombIndex = gBombCount = gStageInfo[gStage].unk2 + 1;
    } else {
        gBombIndex = gBombCount = 1;
    }
    gPlayerCarType = 2;
    resetCamera();
    gBlastWaveRadius = 0;
    gSkyBlend = 0;
    gSafetyTotal = 0;
    gSafetyLeft = 0;
    gCitizenTotal = 0;
    gCitizensHit = 0;
    gCarDamage = 0;
    if (gMapReady == 0) {
        initMap(gMapData);
        initFarBlocks(gFarBlockData);
        initWallLines();
        gMapReady = -1;
    }
    initSpawners();
    assignBlocksToSwaps();
    storeProgress();
    if (gGameMode == 3 || gGameMode == 5) {
        createLevelTasks();
    }
    gCurLevel = level;
    gScreenOffsetY = 24;
    gSkyStage = gStage;
    playLevelMusic();
    gStageOver = 0;
}

extern SVECTOR D_800B5880;
extern s16 D_800B635C;

void circleCameraTask(void) {
    Unk80021FC4 *p = (Unk80021FC4 *)gCurTask->vals;
    Unk80021FC4_Src *src = (Unk80021FC4_Src *)gTaskPtrs1[3]->vals;
    VECTOR unused;
    SVECTOR vel = D_800B5880;

    transformPoint32(&p->rot, &vel, &src->pos, &gCameraPos);
    lookAtAngles32(&src->pos, &gCameraPos, &gCameraRot);
    D_800B635C = -1;
    p->rot.vy += gFrameStep * 4;
    updateViewMatrix();
    drawMapTask();
}

void circleCameraTask(void);

void circleCameraInitTask(void) {
    struct Task *t = gCurTask;
    s16 *d = (s16 *)t->vals;

    d[0xE] = 0;
    d[0xF] = 0;
    d[0x10] = 0;
    t->func = circleCameraTask;
}

void func_80050274(void) {
}

typedef struct {
    u8 pad0[0x20];
    u16 dialSeconds;
    u16 dialMinutes;
    s32 timeLeft;
} Unk8005027C;

extern s16 gTimeWarned;
extern s16 gStageClearPlayed;

void nextBomb(void) {
    Unk8005027C *p;
    s16 n;

    if (gTaskPtrs1[8] == NULL) {
        return;
    }
    p = (Unk8005027C *)gTaskPtrs1[8]->vals;
    if (gLoadedLevel == 5 || gCurLevel == 5) {
        return;
    }
    n = ++gBombIndex;
    gTimeWarned = 0;
    if (D_801984F4[n].unk0 != 0) {
        resetBombTimer();
        resumeBombTimer();
        createEnemyCar(0, 0, 0, gBombPoints[gBombIndex].vx);
    } else if (gBombCount >= n) {
        resetBombTimer();
        resumeBombTimer();
    } else {
        resetBombTimer();
        p->timeLeft = p->dialSeconds * (p->dialMinutes << 6);
        resumeBombTimer();
        if (gStageClearPlayed == 0) {
            gStageClearPlayed = -1;
            gSoundReq.pan = 0;
            gSoundReq.pitchExtra = 0;
            gSoundReq.volume = 0x3FFF;
            gSoundReq.pitch = 0x400;
            gSoundReq.sound = 0x2A;
            gSoundReq.unk16 = 0x400;
            playSound(&gSoundReq, (s32)voiceFadeOut);
            playSound(&gSoundReq, (s32)voiceFadeOut);
            gSoundReq.pan = 0x1000;
            gSoundReq.volume = 0x3FFF;
            gSoundReq.pitchExtra = 10;
            gSoundReq.pitch = 0x400;
            gSoundReq.sound = 0x2A;
            gSoundReq.unk16 = 0x400;
            playSound(&gSoundReq, (s32)voiceFadeOut);
            playSound(&gSoundReq, (s32)voiceFadeOut);
        }
    }
}

extern VECTOR gStartPos;

void skipToNextBomb(void) {
    s16 n = gBombIndex;

    if (n == gBombCount + 1) {
        gLoadedLevel = -1;
        gStage++;
        gLevel = gStageInfo[gStage].level;
    }
    if (gBombPoints[n].vy != 0) {
        gStartPos.vx = gBombPoints[n - 1].vx;
        gStartPos.vy = gBombPoints[n - 1].vy;
        gStartPos.vz = gBombPoints[n - 1].vz;
    } else {
        gStartPos.vx = gBombPoints[n].vx;
        gStartPos.vy = gBombPoints[n].vy;
        gStartPos.vz = gBombPoints[n].vz;
    }
    removeTasksByFlags(0x20);
    clearEnemyIds();
    gBombIndex++;
    placePlayer();
}

void restartStage(void) {
    gBombIndex = 1;
    gStartPos.vx = gBombPoints[0].vx;
    gStartPos.vy = gBombPoints[0].vy;
    gStartPos.vz = gBombPoints[0].vz;
    removeTasksByFlags(0x20);
    clearEnemyIds();
    placePlayer();
}

typedef struct {
    u8 pad0[0x20];
    s16 dialSeconds;
    s16 dialMinutes;
    s32 timeLeft;
    u8 pad28[2];
    s16 unk2A;
    s16 dialSize;
    s16 dialX;
    s16 dialY;
    u8 pad32[0xC2];
    s16 unkF4;
    u8 padF6[2];
    s16 unkF8;
    s16 expired;
    s16 fade;
} Unk80050688;

void resetBombTimer(void) {
    Unk80050688 *p;

    if (gTaskPtrs1[8] != NULL) {
        p = (Unk80050688 *)gTaskPtrs1[8]->vals;
        p->dialSeconds = 60;
        p->dialMinutes = 16;
        p->timeLeft = gBombTimes[gBombIndex] << 6;
        p->unk2A = -1;
        p->dialSize = 32;
        p->dialX = 42;
        if (gSaveData->usRelease == 0) {
            p->dialY = 0xD4;
        } else {
            p->dialY = 0xB8;
        }
        p->unkF4 = 0;
        p->unkF8 = 0;
        p->expired = 0;
        p->fade = 32;
        gStageOver = 0;
    }
}

void pauseBombTimer(void) {
    if (gTaskPtrs1[8] != NULL) {
        ((s16 *)gTaskPtrs1[8]->vals)[0x77] = -1;
    }
}

void resumeBombTimer(void) {
    if (gTaskPtrs1[8] != NULL) {
        ((s16 *)gTaskPtrs1[8]->vals)[0x77] = 0;
    }
}

typedef struct {
    u8 pad0[8];
    s16 wobble[16];
    s16 wobbleSpeed[16];
    s32 size;
    s32 growth;
    s16 yaw;
    s16 life;
} Unk80050780;

void bombFlashTask(void);

void bombFlashInitTask(void) {
    Unk80050780 *p = (Unk80050780 *)gCurTask->vals;
    s16 i;

    playSoundAround(0x11);
    gCurTask->flags = 0x21;
    if (gIsSubway != 0) {
        createFireWalls();
        removeCurrentTask();
        return;
    }
    i = 15;
    p->yaw = -gCameraRotY & 0xFFF;
    do {
        p->wobble[i] = randRange(0xB4);
        p->wobbleSpeed[i] = 0;
    } while (i--);
    p->life = 0x19;
    p->size = 0x2000;
    p->growth = 0x200;
    gCurTask->func = bombFlashTask;
}

s16 createFireWalls(void) {
    s16 r;

    if (gIsSubway) {
        r = createFireWall(0x20C, 0x3E80, 0);
        createFireWall(0x400, 0x4268, 1);
        createFireWall(0x5F4, 0x445C, 2);
        createFireWall(0x7E8, 0x4650, 3);
    } else {
        r = createFireWall(0x400, 0x3E80, 0);
        createFireWall(0x7E8, 0x4268, 1);
        createFireWall(0xFB8, 0x445C, 2);
        createFireWall(0x1788, 0x4650, 3);
    }
    return r;
}

extern u16 D_800B5888[];
extern SVECTOR D_800B5890;
extern SVECTOR gZeroVec;
extern void *gNextPrim;

void bombFlashTask(void) {
    Unk80050780 *p = (Unk80050780 *)gCurTask->vals;
    DVECTOR pos;
    DVECTOR scr;
    SVECTOR rot;
    SVECTOR v = D_800B5890;
    POLY_FT4 *prim;
    Unk8018CDD4 *tex;
    s32 otz;
    s32 d;
    s16 i;

    rot.vx = 0;
    rot.vz = 0;
    rot.vy = p->yaw;
    if ((u8 *)gNextPrim - gPrimStart > 0xD6BFU) {
        if (createFireWalls()) {
            removeCurrentTask();
        }
        return;
    }
    PushMatrix();
    transformPoint(&rot, &v, &gZeroVec, (SVECTOR *)p);
    TransMatrix(&gTempMatrix, &gZeroVec32);
    SetRotMatrix(&gViewMatrix);
    SetTransMatrix(&gTempMatrix);
    otz = RotTransPers((SVECTOR *)p, (s32 *)&scr, &gGteP, &gGteFlag);
    if (p->size < 32) {
        if (p->life < 0) {
            PopMatrix();
            removeCurrentTask();
            return;
        }
        p->size = 31;
    }
    pos.vx = scr.vx;
    pos.vy = scr.vy + (p->size >> 8);
    lerp12(0, 100, p->size / 8);
    prim = gNextPrim;
    if (otz > 32 && scr.vy > -100 && scr.vy < 300 && scr.vx > -160 && scr.vx < 480) {
        i = 7;
        do {
            d = p->size >> 8;
            prim->x0 = scr.vx - d + (p->wobble[i & 7] >> 3);
            prim->y0 = scr.vy - d + (p->wobble[(i & 7) + 1] >> 3);
            prim->x1 = scr.vx + d + (p->wobble[(i & 7) + 2] >> 3);
            prim->y1 = scr.vy - d + (p->wobble[(i & 7) + 3] >> 3);
            prim->x3 = scr.vx + d + (p->wobble[(i & 7) + 4] >> 3);
            prim->y3 = scr.vy;
            prim->x2 = scr.vx - d + (p->wobble[(i & 7) + 6] >> 3);
            prim->y2 = scr.vy;
            tex = (Unk8018CDD4 *)(D_800B5888[i % 3] + (u8 *)gTexInfo);
            *(u32 *)&prim->u0 = ((u32 *)tex)[0];
            *(u32 *)&prim->u1 = ((u32 *)tex)[4];
            *(u16 *)&prim->u2 = ((u16 *)tex)[4];
            *(u16 *)&prim->u3 = ((u16 *)tex)[5];
            SetPolyFT4(prim);
            SetShadeTex(prim, 0);
            prim->r0 = 12;
            prim->g0 = 12;
            prim->b0 = 12;
            SetSemiTrans(prim, 1);
            AddPrim(gCurOt + 1021, prim++);
        } while (i--);
        gNextPrim = prim;
    }
    PopMatrix();
    if (gFrameStep != 0) {
        p->size += p->growth;
        p->growth -= 6;
        if (p->life-- == 0) {
            if (createFireWalls() == 0) {
                p->life = 1;
            }
        }
        updateWobble(p->wobble, p->wobbleSpeed);
    }
}

INCLUDE_SDATA("asm/dh3/nonmatchings/level/level_setup", D_800B5888);

INCLUDE_SDATA("asm/dh3/nonmatchings/level/level_setup", D_800B5890);

void updateWobble(s16 *angle, s16 *speed) {
    s16 i = 15;
    s16 n;

    while (1) {
        *angle += *speed;
        if (*angle > 0) {
            (*speed)--;
            if (*angle > 180) {
                *angle = 180;
            }
        } else {
            (*speed)++;
        }
        angle++;
        speed++;
        n = i--;
        if (n == 0) break;
    }
}

void bombTimerTask(void);

void bombTimerInitTask(void) {
    resetBombTimer();
    resumeBombTimer();
    gCurTask->func = bombTimerTask;
}

typedef struct {
    u8 pad0[0x8];
    s16 type;
    u8 padA[0x1E];
    s32 size;
    u8 pad2C[0x24];
    VECTOR posFx;
    u8 pad60[0xFA];
    s16 path;
    u8 pad15C[0x70];
    s16 sinkTime;
} Unk80050DFC;

extern VECTOR gSubwayStarts[];

void placePlayer(void) {
    Unk80050DFC *p = (Unk80050DFC *)gTaskPtrs1[3]->vals;

    gScreenShake = 0;
    initVoices();
    initSpeechRight();
    initSpeechLeft();
    clearEnemyIds();
    if (gLives <= 0) {
        gGameMode = 4;
        return;
    }
    if (gGameMode == 5) {
        gPlayerCarType = 1;
        if (gLoadedLevel == 0) {
            p->path = 0x38;
        } else {
            p->path = 1;
        }
        p->sinkTime = 0;
        placeOnPath((Unk80040450 *)p);
    } else {
        if (gIsSubway != 0) {
            p->posFx.vx = gSubwayStarts[(s16)gStageInfo[gStage].unk2].vx << 5;
            p->posFx.vy = gSubwayStarts[(s16)gStageInfo[gStage].unk2].vy << 5;
            p->posFx.vz = gSubwayStarts[(s16)gStageInfo[gStage].unk2].vz << 5;
            gPlayerCarType = 2;
            gPlayerCar->rotY = 0x800;
            getModelSize(0x16, &p->size);
        } else {
            p->posFx.vx = gStartPos.vx << 5;
            p->posFx.vy = gStartPos.vy << 5;
            p->posFx.vz = gStartPos.vz << 5;
            gPlayerCar->rotY = gStartAngle;
            getModelSize(gPlayerCarType + 0x14, &p->size);
        }
        initCar(gPlayerCarType, p);
    }
    gPlayerCar->rotX = 0;
    gPlayerCar->rotZ = 0;
    pauseBombTimer();
    showLives();
    if (gIsSubway == 0 && gBombIndex == 1) {
        gTaskPtrs1[9] = createTaskAfter(gTaskPtrs[0], introHeliInitTask, 0xBC);
        gTaskPtrs1[0]->func = introCameraTask;
        getModelSize(gPlayerCarType + 0x14, &p->size);
        initCar(gPlayerCarType, p);
        copyModel((Unk8002BFF4_Model *)gCarModels[p->type], (Unk8002BFF4_Model *)gPlayerModel);
        gTaskPtrs1[3]->func = carHoldTask;
    } else {
        gTaskPtrs1[3]->func = carTask;
        gBombIndex--;
        gTaskPtrs1[0]->func = cameraInitTask;
        nextBomb();
        getModelSize(gPlayerCarType + 0x14, &p->size);
        initCar(gPlayerCarType, p);
        copyModel((Unk8002BFF4_Model *)gCarModels[p->type], (Unk8002BFF4_Model *)gPlayerModel);
    }
    gStageOver = 0;
    gChaseState = 4;
}

void loseLife(void) {
    if (gOptions->infiniteLives == 0) {
        gLives--;
    }
}

s16 drawBombTimer(s32 a, s16 b);

typedef struct {
    u8 pad0[0x24];
    s32 timeLeft;
    u8 pad28[0xC6];
    s16 paused;
    u8 padF0[2];
    s16 zoom;
    u8 padF4[6];
    s16 expired;
    s16 fade;
} Unk800511D8;

void bombTimerTask(void) {
    Unk800511D8 *p = (Unk800511D8 *)gCurTask->vals;
    s32 n;
    s32 sec;

    if (gGameMode == 5 || p->paused != 0 || gOptions->timerOn == 0 || gLoadedLevel == 5) {
        return;
    }
    if (p->timeLeft < 0x780) {
        n = (30 - p->timeLeft / 64) * 136;
        if (n > 0x1000) {
            n = 0x1000;
        }
    } else {
        n = 0;
    }
    if (gFrameStep != 0) {
        p->timeLeft -= lerp12(0x20, 1, n);
    }
    if (p->timeLeft < 0) {
        p->timeLeft = 0;
    }
    if (p->timeLeft < 0x20 && gTimeWarned == 0) {
        gSpeechLocked = 0x2B;
        gTimeWarned = -1;
    }
    if (p->timeLeft < 0x200) {
        p->zoom = (0x200 - p->timeLeft) * 24;
        if (p->zoom > 0x1000) {
            p->zoom = 0x1000;
        }
        p->zoom = lerp12(0, 0x1000, p->zoom);
    } else {
        p->zoom = 0;
    }
    sec = (p->timeLeft + 63) / 64;
    if (p->expired != 0) {
        if (p->fade != 0) {
            drawBombTimer(sec, --p->fade);
        }
    } else if (drawBombTimer(sec, p->fade)) {
        if (createPlainTask(bombFlashInitTask, 0x54) != NULL) {
            p->expired = -1;
            gStageOver = -1;
            loseLife();
        }
    }
}
