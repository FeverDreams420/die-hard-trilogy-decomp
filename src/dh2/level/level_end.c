#include "common.h"
#include "psyq/libetc.h"
#include "psyq/libgpu.h"
#include "psyq/libspu.h"
#include "dh2/dh2.h"
#include "dh2/map.h"
#include "dh2/movie.h"
#include "dh2/game.h"
#include "dh2/engine/cd_audio.h"
#include "dh2/engine/sound.h"
#include "dh2/engine/system.h"
#include "dh2/engine/volume.h"
#include "dh2/game_46C30.h"
#include "dh2/gfx/mesh.h"
#include "dh2/level/level_end.h"
#include "dh2/level/level_setup.h"
#include "dh2/ui/menu.h"
#include "dh2/ui/results.h"
#include "dh2/ui/text.h"

extern s16 D_800B6AD8;
extern s32 *gMovieImage;

INCLUDE_SDATA("asm/dh2/nonmatchings/level/level_end", D_800B678C);

INCLUDE_SDATA("asm/dh2/nonmatchings/level/level_end", D_800B6794);

extern RECT D_800B678C;
extern RECT D_800B6794;
extern s32 gMovieImageSum;
extern s32 gScreenSum;

s32 isMovieImageIntact(void) {
    RECT rect = D_800B678C;
    RECT unused = D_800B6794;
    s32 ret;

    DrawSync(0);
    StoreImage(&rect, (u32 *)gMovieImage);
    DrawSync(0);
    gScreenSum = sumWords(gMovieImage, 0x28000);
    if (gScreenSum == gMovieImageSum) {
        gMovieImage = 0;
        ret = -1;
    } else {
        gMovieImage = 0;
        ret = 0;
    }
    return ret;
}

void setCdVolumeFull(void) {
    SpuCommonAttr attr;

    attr.cd.volume.left = 0x3FFF;
    attr.cd.volume.right = 0x3FFF;
    attr.mask = 0xC0;
    SpuSetCommonAttr(&attr);
}

void resetForMovie(void) {
    flushICache();
    stopCdAudio();
    blankDisplay(10);
    DrawSync(0);
    closeVblankEvent();
    removeTasksByFlags(1);
    createFrameTask();
    initVoices();
    D_800B70B8 = 2;
    initPads();
    ResetCallback();
    setScreenWidth(0x140);
    gScreenCenterX = gScreenWidth >> 1;
    gScreenCenterY = gScreenHeight >> 1;
    resetGeomOffset();
    setCdVolumeFull();
}

void startTitleMovie(void) {
    gScoreScreenOn = 0;
    gGameMode = 2;
    resetLevel();
    gCurTask->args[0] = 0;
    DrawSync(0);
    playMovie(2, gLevelMem);
    createPlainTask(titleMenuInitTask, 0x4C);
}

void playMovie(s16 id, u32 *buf);

void startLoseMovie(void) {
    resetForMovie();
    gScoreScreenOn = 0;
    gGameMode = 2;
    gCurTask->args[0] = 0;
    playMovie(4, gLevelMem);
}

void startWinMovie(void) {
    resetForMovie();
    gScoreScreenOn = 0;
    gGameMode = 2;
    gCurTask->args[0] = 0;
    playMovie(3, gLevelMem);
}

extern s32 gTitleTimer;

void titleTask(void) {
    RECT r = D_800B678C;

    if (gGameMode == 9) {
        startQuit();
        return;
    }
    initPads();
    setScreenWidth(0x140);
    gFrameCount++;
    gPlayTime++;
    gCurTask->args[0]++;
    tickDispDelay();
    if (gGameMode == 3 || gGameMode == 5) {
        if (gMoviePlaying != 0) {
            return;
        }
        D_800B70B8 = 1;
        initPads();
        if (gGameMode == 3) {
            gPlayTime = 0;
            gTitleTimer = 0x4650;
            D_800B6AD8++;
        }
        if (gMovieImage != NULL && (s16)isMovieImageIntact() == 0) {
            gLoadedLevel = -1;
        }
        restoreVolumes();
        removeTasksByFlags(0x14);
        initVoices();
        gLoadingTaskDone = 0;
        DrawSync(0);
        blankDisplay(0x14);
        setScreenWidth(0x200);
        gScreenCenterX = gScreenWidth >> 1;
        gScreenCenterY = gScreenHeight >> 1;
        resetGeomOffset();
        gDrawSteps = gDrawStepsNormal;
        gDrawStep = 0;
        if (gLevel != gLoadedLevel) {
            if (gCurTask->func == gDeadTaskFunc) {
                TRAP();
            } else {
                gCurTask->func = startLoadingTask;
            }
        } else {
            openVblankEvent();
            startLevel();
            openVblankEvent();
            initLevel(gLevel);
            playLevelMusic();
            if (gCurTask->func == gDeadTaskFunc) {
                TRAP();
            } else {
                gCurTask->func = gameTask;
            }
        }
    } else {
        if (gMoviePlaying != 0) {
            return;
        }
        if (gLoadedLevel != 0) {
            if (gMovieImage != NULL && (s16)isMovieImageIntact() == 0) {
                gLoadedLevel = -1;
            }
            gScoreScreenOn = 2;
            gLoadingScreen = -1;
            gEndReason = 2;
            gGameMode = 2;
            gLoadState = 6;
            createPlainTask(resultsInitTask, 1000);
            if (gCurTask->func == gDeadTaskFunc) {
                TRAP();
            } else {
                gCurTask->func = resultsFrameTask;
            }
        } else {
            gGameMode = 5;
            resetWeapons();
            gHealth = 5;
            gLevel = 0;
            gScore = 0;
            gPendingScore = 0;
            gPlayTime = 0;
        }
    }
}

void loseMovieTask(void) {
    RECT unused = D_800B678C;

    setScreenWidth(0x140);
    tickDispDelay();
    drawText(0xA0, 0x78, getText(gTextGameOver), 0x800, 0x400, gColorRed, gColorDarkRed);
    if ((gMaskStart & gPadPressedMapped[0]) || (gMaskCross & gPadPressedMapped[0])) {
        gMovieFramesLeft = 1;
    }
    if (gMoviePlaying == 0) {
        if (gMovieImage != NULL && (s16)isMovieImageIntact() == 0) {
            gLoadedLevel = -1;
        }
        restoreVolumes();
        removeTasksByFlags(0x14);
        blankDisplay(0xA);
        gDrawStep = 0;
        gScoreScreenOn = 2;
        gEndReason = 1;
        resetLevel();
        startLevel();
    }
}

extern char gTextGameCompleted[];

void winMovieTask(void) {
    RECT unused = D_800B678C;

    setScreenWidth(0x140);
    tickDispDelay();
    drawText(0xA0, 0x78, getText(gTextGameCompleted), 0x800, 0x400, gColorRed, gColorDarkRed);
    if (gMoviePlaying == 0) {
        if (gMovieImage != NULL && (s16)isMovieImageIntact() == 0) {
            gLoadedLevel = -1;
        }
        restoreVolumes();
        removeTasksByFlags(0x14);
        blankDisplay(0xA);
        gDrawStep = 0;
        resetLevel();
        gScoreScreenOn = 2;
        gEndReason = 4;
        startLevel();
    }
}
