#include "common.h"
#include "packed_prim.h"
#include "psyq/libetc.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "task.h"
#include "dh2/dh2.h"
#include "dh2/map.h"
#include "dh2/movie.h"
#include "dh2/psyq.h"
#include "dh2/player.h"
#include "dh2/effect/effect.h"
#include "dh2/engine/exe_load.h"
#include "dh2/game_types.h"
#include "dh2/game.h"
#include "dh2/engine/cd_audio.h"
#include "dh2/engine/sound.h"
#include "dh2/engine/system.h"
#include "dh2/engine/volume.h"
#include "dh2/game_3DE84.h"
#include "dh2/gfx/backdrop.h"
#include "dh2/gfx/matrix.h"
#include "dh2/gfx/transform.h"
#include "dh2/level/level_end.h"
#include "dh2/level/level_setup.h"
#include "dh2/ui/menu.h"
#include "dh2/ui/results.h"
#include "dh2/ui/text.h"

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B621C);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", gClutRowRect);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6238);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6240);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6250);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6258);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B625C);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6260);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6268);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B626C);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", gTextBonuses);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6280);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6288);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6290);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6294);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6298);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B62A0);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B62A8);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B62B0);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B62B8);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B62C0);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B62C8);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B62D0);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B62D4);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B62DC);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B62E4);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B62EC);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B62F4);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B62FC);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6304);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B630C);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", gTextReload);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", gTextSafe);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", gTextShield);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", gTextHealth);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6334);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B633C);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6344);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", gTextGrenade);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", gTextRocket);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B635C);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B6364);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", D_800B636C);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", gTextBonus);

void startBootLoadTask(void);
long vblankHandler();
s32 *convertModel();
void func_80031FB4();
void func_80031F90();

extern s16 gScreenWobble[];
extern s16 gScreenWobbleSpeed[];

void shutDown(void);
void cityLightsTask(void);

void createLevelTasks(void) {
    gTaskPtrs[23] = createPlainTask(pauseInitTask, 0x4C);
    if (gLoadedLevel == 5 || gLoadedLevel == 6) {
        createPlainTask(skyTask, 0);
    }
    if (gLoadedLevel == 7) {
        createPlainTask(cityLightsTask, 0x164);
        createPlainTask(cityLightsTask, 0x164);
        createPlainTask(cityLightsTask, 0x164);
        createPlainTask(cityLightsTask, 0x164);
    }
    gTaskPtrs[24] = createPlainTask(startPlayTask, 0x28);
}

void flipFrame(void);

void resultsFrameTask(void) {
    updateCdAudio();
    DrawSync(0);
    flipFrame();
    vblankHandler();
    vblankHandler();
    updateVoices();
    if (gGameMode == 9) {
        startQuit();
    } else if (gLoadState == 6 && gScoreScreenOn == 0) {
        gLoadingTaskDone = 0;
        DrawSync(0);
        VSync(0);
        openVblankEvent();
        startLevel();
        createPlainTask(fadeInInitTask, 0x58);
        openVblankEvent();
        if (gGameMode == 2) {
            resetForMovie();
            startTitleMovie();
            if (gCurTask->func == gDeadTaskFunc) {
                TRAP();
            } else {
                gCurTask->func = titleTask;
            }
        } else {
            initLevel(gLevel);
            if (gCurTask->func == gDeadTaskFunc) {
                TRAP();
            } else {
                gCurTask->func = gameTask;
            }
        }
    }
}

extern s16 gDispOnDelay;

void tickDispDelay(void) {
    if (gDispOnDelay != 0 && --gDispOnDelay == 0) {
        SetDispMask(1);
    }
}

void blankDisplay(s32 mask) {
    VSync(0);
    SetDispMask(0);
    gDispOnDelay = mask;
}

void waitLogoTask(void) {
    s16 i;

    if (gLogoState == 2) {
        gGameMode = 2;
        i = 19;
        resetCdDrive();
        CdControlB(8, 0, 0);
        do {
            VSync(0);
        } while (i--);
        flushICache();
        setCdVolumeFull();
        gGunRequest = 2;
        initPads();
        startTitleMovie();
        if (gCurTask->func == gDeadTaskFunc) {
            TRAP();
        } else {
            gCurTask->func = titleTask;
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
    if (gCurTask->func == gDeadTaskFunc) {
        TRAP();
    } else {
        gCurTask->func = quitTask;
    }
    quitTask();
}

extern SVECTOR D_800B621C;

extern void stopMovie(void);

void quitTask(void) {
    SVECTOR unused = D_800B621C;

    gCurTask->args[0]++;
    setScreenWidth(0x140);
    gFrameCount++;
    gPlayTime++;
    tickDispDelay();
    if (gCurTask->args[0] >= 5) {
        if (gMoviePlaying != 0) {
            stopMovie();
        }
        shutDown();
        if (gEndReason == 4) {
            startNextExe(5);
        } else {
            startNextExe(1);
        }
    } else {
        drawText(0xA0, 0x78, getText("LOADING"), 0x800, 0x400, gColorWhite, gColorBlue);
    }
}

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", gTextEnglish);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", gUnusedGame0);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", gColorGrey);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", gLastFrameCount);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", gFlipCount);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", gDebugFont2);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", gDebugFont);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", gFogR);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", gFogB);

void waitLogoTask(void);

void waitBootLoadTask(void) {
    struct Task *t;

    if (gLoadState == 6) {
        gLogoState = 1;
        t = gCurTask;
        if (t->func == gDeadTaskFunc) {
            TRAP();
        } else {
            t->func = waitLogoTask;
        }
    }
}

void startBootLoadTask(void) {
    struct Task *t;

    createPlainTask(loadLevelTask, 0x10);
    t = gCurTask;
    if (t->func == gDeadTaskFunc) {
        TRAP();
    } else {
        t->func = waitBootLoadTask;
    }
}

extern char gTextReloadingLevel[];
extern s16 gLoadProgressShown;

void loadingScreenTask(void) {
    DrawSync(0);
    VSync(0);
    flipFrame();
    vblankHandler();
    updateVoices();
    *skipToDigit(getText(gTextReloadingLevel)) = (u8)gLevel + '1';
    drawText(0x100, 0x64, getText(gTextReloadingLevel), 0xC00, 0x800, gColorWhite, gColorRed);
    drawNumber(0x100, 0xAA, 100 - gLoadProgressShown / 10, 0xC00, 0x800, gColorWhite, gColorRed);
    gLoadProgressShown = stepTowards(gLoadProgressShown, 1000, 2);
    if (gLoadProgressShown < gLoadProgress * 10) {
        gLoadProgressShown = stepTowards(gLoadProgressShown, gLoadProgress * 10, 20);
    }
    if (gLoadState == 6 && gLoadProgressShown == 1000) {
        removeTasksByFlags(20);
        gLoadingTaskDone = 0;
        DrawSync(0);
        blankDisplay(10);
        openVblankEvent();
        gDrawStep = 0;
        setScreenWidth(0x200);
        gProjDist = 0x100;
        SetGeomOffset(gScreenWidth >> 1, gScreenHeight >> 1);
        gLoadingScreen = 0;
        startLevel();
        openVblankEvent();
        initLevel(gLevel);
        runTask(createPlainTask(fadeInInitTask, 0x58));
        blankDisplay(10);
        playLevelMusic();
        if (gCurTask->func == gDeadTaskFunc) {
            TRAP();
        } else {
            gCurTask->func = gameTask;
        }
    }
}

extern s16 gLoadProgressShown;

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
    if (gCurTask->func == gDeadTaskFunc) {
        TRAP();
    } else {
        gCurTask->func = loadingScreenTask;
    }
}

extern s16 gUnusedPrimInit4;
extern s16 gUnusedPrimInit0;
extern s16 gUnusedPrimInit1;
extern s16 gUnusedPrimInit2;
extern u16 gVblankPaused;
extern s16 gUnusedPrimInit3;
extern s32 gLastFrameCount;
extern s16 gTexAnimOffsets[];
extern u32 *gCurOt2;

void initRawFT4Bufs(void);
void initDrawEnvs(void);

void initPrimBuffers(void) {
    s16 i;

    gFogR = 0;
    gFogG = 0;
    gFogB = 0;
    gDebugStep = 20;
    VSync(0);
    DrawSync(0);
    gDebugStep = 21;
    gUnusedPrimInit0 = 0;
    gDebugStep = 22;
    closeVblankEvent();
    ResetGraph(3);
    gDebugStep = 23;
    removeTasksByFlags(1);
    gDebugStep = 24;
    gUnusedPrimInit1 = 0x4000;
    gUnusedPrimInit2 = 0;
    gDebugStep = 25;
    initRawFT4Bufs();
    gDebugStep = 26;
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
    gRawFT4Start = (u8 *)gNextRawFT4;
    gPrimStart = gNextPrim = gFrameBuffers[gFrameIndex].prim;
    SetGeomScreen(0x100);
    gFrameStep = 1;
    gTaskPtrs[0] = gCurTask;
}

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", gPrevFrameStep);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", gUnusedEditReset);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", gEditSpawn);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", gEditHolding);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", gEditWaitSpawns);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", gStageCenter);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", gVblankEventOpen);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", gColorWhite);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", gColorGreen);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", gColorRed);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", gColorRedDim);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", gColorDarkRed);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", gColorBlue);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", gColorNavy);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", gColorPeach);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", gColorBlack);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", gAimStep);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", gCurAnimId);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", gCdPollTimer);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", gFallAnims);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", gGrenadeFace);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", gLoadingScreen);

INCLUDE_SDATA("asm/dh2/nonmatchings/dh2", gScreenShake);

void startLevel(void) {
    struct Task *t;

    initPrimBuffers();
    if (gLevel != gLoadedLevel) {
        t = createPlainTask(loadLevelTask, 0x10);
        if (t != NULL) {
            gLoadState = 7;
            t->flags = 0;
            gLoadedLevel = gLevel;
            createPlainTask(resultsInitTask, 0x3FF);
            if (gCurTask->func == gDeadTaskFunc) {
                TRAP();
            } else {
                gCurTask->func = resultsFrameTask;
            }
        }
    } else if (gScoreScreenOn == 2) {
        removeTasksByFlags(1);
        if (createPlainTask(resultsInitTask, 0x3FF) != NULL) {
            if (gCurTask->func == gDeadTaskFunc) {
                TRAP();
            } else {
                gCurTask->func = resultsFrameTask;
            }
        }
    } else {
        if (gCurTask->func == gDeadTaskFunc) {
            TRAP();
        } else {
            gCurTask->func = gameTask;
        }
    }
}

typedef struct {
    u8 disp[0x14];
    u8 draw[0x5C];
} BlankDispEnv;

extern BlankDispEnv gBlankDispEnvs[];
extern volatile s16 gUnusedDispSwap;

void showDispBuffer(void) {
    PutDispEnv(&gBlankDispEnvs[(s16)gWantedDispBuffer]);
    gShownDispBuffer = gWantedDispBuffer;
    gUnusedDispSwap = 0;
}

extern TILE gClearTile;

void clearScreenTile(void) {
    DrawSync(-1);
    SetTile(&gClearTile);
    DrawPrim(&gClearTile);
}

extern s32 gVblankSavedSp;
extern s32 gVblankStackTop;
extern s16 gUnusedVblank;
extern s16 gTexAnimOffset;
extern s16 gScrollOffset;
extern DISPENV gDispEnvsUs[];
extern DISPENV gDispEnvsEu[];
s32 GetSp(void);
void SetSp();
void readPads(void);

long vblankHandler(void) {
    s32 n;
    s32 v;

    gVblankSavedSp = GetSp();
    SetSp(&gVblankStackTop);
    gShownDispBuffer = gWantedDispBuffer;
    if (gSaveData->usRelease != 0) {
        v = gSinTable[(gFrameCount * 1024) & 0xFFF] * gScreenShake >> 24;
        gDispEnvsUs[gShownDispBuffer].screen.x = v + 4;
        v = gSinTable[(gFrameCount * 1324) & 0xFFF] * gScreenShake >> 24;
        gDispEnvsUs[gShownDispBuffer].screen.y = v + 8;
        PutDispEnv(&gDispEnvsUs[gShownDispBuffer]);
    } else {
        v = gSinTable[(gFrameCount * 1024) & 0xFFF] * gScreenShake >> 24;
        gDispEnvsEu[gShownDispBuffer].screen.x = v + 4;
        v = gSinTable[(gFrameCount * 1324) & 0xFFF] * gScreenShake >> 24;
        gDispEnvsEu[gShownDispBuffer].screen.y = v + 0x12;
        PutDispEnv(&gDispEnvsEu[gShownDispBuffer]);
    }
    if (gVblankPaused == 0) {
        gScreenShake = stepTowards(gScreenShake, 0, 400);
        gFrameCount++;
        gPlayTime++;
    }
    gUnusedVblank = 0;
    n = gFrameCount >> 2;
    gTexAnimOffset = (n & 3) * 60;
    gScrollOffset = 0x1F - (n & 0x1F);
    readPads();
    tickDispDelay();
    SetSp(gVblankSavedSp);
}

s32 checkDepth(s16 n) {
    if (gGteFlag & 0xFFFFE000) {
        return -1;
    }
    if (gOtz < n) {
        return -1;
    }
    if (gOtz > 6000) {
        return -1;
    }
    return 0;
}

void setScreenWidth(s16 arg0) {
    gScreenWidth = arg0;
    if (gSaveData->usRelease == 0) {
        gScreenHeight = 0x100;
    } else {
        gScreenHeight = 0xF0;
    }
}

s32 sumBytes(u8 *p, s32 n) {
    s32 sum = 0;

    while (n--) {
        sum += *p++;
    }
    return sum;
}

s16 lerpByFrameStep(s16 a, s16 b) {
    s16 t = gFrameStep * 682;

    if (gFrameStep < 3) {
        return a;
    }
    if (t > 0x1000) {
        t = 0x1000;
    }
    return lerp12(a, b, t);
}

s16 clampAbs(s32 v, s32 lim) {
    s32 m = ABS(v);

    lim = ABS(lim);
    if (m < lim) {
        return v;
    }
    if (v < 0) {
        return -lim;
    }
    return lim;
}

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gViewCells);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80089808);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gViewRowStart);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80092B14);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gDispEnvsUs);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800932DC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gDispEnvsEu);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800933B8);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gDrawStepsNormal);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gDrawStepsResults);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gClearTile);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gViewScale);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093520);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093524);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gLevelIsDark);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gLevelTexColumns);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gDepthFades);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gDepthFadesDark);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800935D8);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800935EC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800935F8);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093604);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093610);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gTextDieHard2);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_8009362C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093638);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093648);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093658);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093668);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093674);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093680);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gTextUseSecondControllerToEnter);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800936B8);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800936C4);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800936D0);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800936DC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800936EC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800936FC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_8009370C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_8009371C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_8009372C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093738);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093744);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093750);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093760);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_8009376C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093780);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_8009378C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_8009379C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800937A8);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800937B8);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800937CC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gTextUseLeftAndRightTo);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gTextPressXToSelect);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gTextDieHarder);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093818);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093828);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093834);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093844);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093858);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gTextLevelTitle);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gTextDieHardTrilogy);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gTextPressStartToPlay);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_8009389C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800938AC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800938B8);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800938CC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800938DC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800938EC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gTextYippieKiYay);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_8009390C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093918);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093924);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093934);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80093944);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gTextExplosiveShotGun);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gTextTerroristsKilled);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gTextInnocentsSaved);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gTextMcClaneHealth);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gTextSkipHelp);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gTextGameCompletion);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gTextLevelCompletion);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gTextGameOver);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gTextGameCompleted);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gTextHardestScores);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gTextChooseYourVillains);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gTextReloadingLevel);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gZeroVec32);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gHeadTexs);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gTopDownDrawFuncs);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gNearDrawFuncs);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gFarDrawFuncs);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gTopDownNearDrawFuncs);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gModelDrawFuncs);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gBones1);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gBones2);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gBones3);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gBones4);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gBones5);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gShadowBones);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gBones6);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gBones7);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gBones8);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gHeadFrames);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gHeadMirror);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gBodyShadowVerts);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gBodyBones);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80094BAC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gBonusScores);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gLevelNames);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gRouteOps);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80094CB0);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gVehicleNames);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gAttackNames);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gRouteOpNames);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gModelNames);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gOpPages);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80095630);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gOpPageItems);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gGunNames);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gBulletNames);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gCheatNames);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gStandAnims);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gMoveKinds);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gAnimSteps);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80095F8C);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80095F90);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80095F94);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gAnimNames);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gScriptAnims);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gAnimTurned);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gSpinKinds);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80096734);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80096738);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gBonusNames);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gEffectNames);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gCameraKinds);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gCameraPathFuncs);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800968FC);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gPathSpeeds);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_800969D0);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gPickupNames);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gPickupInfo);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80096A90);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gLooks);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80096CB4);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", D_80096CB8);

INCLUDE_DATA("asm/dh2/nonmatchings/dh2", gNameChars);
