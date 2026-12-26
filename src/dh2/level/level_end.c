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

void func_80071F20(void) {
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
    D_800B6BD8 = gScreenWidth >> 1;
    D_800B6BE0 = gScreenHeight >> 1;
    resetGeomOffset();
    setCdVolumeFull();
}

void func_80071FDC(void) {
    gScoreScreenOn = 0;
    gGameMode = 2;
    func_80031B9C();
    gCurTask->args[0] = 0;
    DrawSync(0);
    playMovie(2, gLevelMem);
    createPlainTask(func_8006DD40, 0x4C);
}

void playMovie(s16 id, u32 *buf);

void func_80072044(void) {
    func_80071F20();
    gScoreScreenOn = 0;
    gGameMode = 2;
    gCurTask->args[0] = 0;
    playMovie(4, gLevelMem);
}

void func_80072094(void) {
    func_80071F20();
    gScoreScreenOn = 0;
    gGameMode = 2;
    gCurTask->args[0] = 0;
    playMovie(3, gLevelMem);
}

extern s32 D_800B6C00;

void func_800720E4(void) {
    RECT r = D_800B678C;

    if (gGameMode == 9) {
        func_80023858();
        return;
    }
    initPads();
    setScreenWidth(0x140);
    gFrameCount++;
    D_800B6D08++;
    gCurTask->args[0]++;
    tickDispDelay();
    if (gGameMode == 3 || gGameMode == 5) {
        if (gMoviePlaying != 0) {
            return;
        }
        D_800B70B8 = 1;
        initPads();
        if (gGameMode == 3) {
            D_800B6D08 = 0;
            D_800B6C00 = 0x4650;
            D_800B6AD8++;
        }
        if (gMovieImage != NULL && (s16)isMovieImageIntact() == 0) {
            gLoadedLevel = -1;
        }
        restoreVolumes();
        removeTasksByFlags(0x14);
        initVoices();
        D_800B7040 = 0;
        DrawSync(0);
        blankDisplay(0x14);
        setScreenWidth(0x200);
        D_800B6BD8 = gScreenWidth >> 1;
        D_800B6BE0 = gScreenHeight >> 1;
        resetGeomOffset();
        gDrawSteps = D_8009348C;
        gDrawStep = 0;
        if (gLevel != gLoadedLevel) {
            if (gCurTask->func == gDeadTaskFunc) {
                TRAP();
            } else {
                gCurTask->func = func_80023DA0;
            }
        } else {
            openVblankEvent();
            func_80024124();
            openVblankEvent();
            func_8003D1F8(gLevel);
            func_8003DE20();
            if (gCurTask->func == gDeadTaskFunc) {
                TRAP();
            } else {
                gCurTask->func = func_8002318C;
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
            D_800B6430 = -1;
            gEndReason = 2;
            gGameMode = 2;
            gLoadState = 6;
            createPlainTask(resultsInitTask, 1000);
            if (gCurTask->func == gDeadTaskFunc) {
                TRAP();
            } else {
                gCurTask->func = func_8002359C;
            }
        } else {
            gGameMode = 5;
            func_8004D264();
            gHealth = 5;
            gLevel = 0;
            gScore = 0;
            gPendingScore = 0;
            D_800B6D08 = 0;
        }
    }
}

void func_80072484(void) {
    RECT unused = D_800B678C;

    setScreenWidth(0x140);
    tickDispDelay();
    drawText(0xA0, 0x78, getText(D_800939D8), 0x800, 0x400, gColorRed, gColorDarkRed);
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
        func_80031B9C();
        func_80024124();
    }
}

extern char D_800939E4[];

void func_800725EC(void) {
    RECT unused = D_800B678C;

    setScreenWidth(0x140);
    tickDispDelay();
    drawText(0xA0, 0x78, getText(D_800939E4), 0x800, 0x400, gColorRed, gColorDarkRed);
    if (gMoviePlaying == 0) {
        if (gMovieImage != NULL && (s16)isMovieImageIntact() == 0) {
            gLoadedLevel = -1;
        }
        restoreVolumes();
        removeTasksByFlags(0x14);
        blankDisplay(0xA);
        gDrawStep = 0;
        func_80031B9C();
        gScoreScreenOn = 2;
        gEndReason = 4;
        func_80024124();
    }
}
