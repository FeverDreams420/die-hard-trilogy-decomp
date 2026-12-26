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
extern s32 *D_800B7088;

INCLUDE_SDATA("asm/dh2/nonmatchings/level/level_end", D_800B678C);

INCLUDE_SDATA("asm/dh2/nonmatchings/level/level_end", D_800B6794);

extern RECT D_800B678C;
extern RECT D_800B6794;
extern s32 D_800B6A80;
extern s32 D_800B6BA8;

s32 func_80071E20(void) {
    RECT rect = D_800B678C;
    RECT unused = D_800B6794;
    s32 ret;

    DrawSync(0);
    StoreImage(&rect, (u32 *)D_800B7088);
    DrawSync(0);
    D_800B6BA8 = func_80077CE0(D_800B7088, 0x28000);
    if (D_800B6BA8 == D_800B6A80) {
        D_800B7088 = 0;
        ret = -1;
    } else {
        D_800B7088 = 0;
        ret = 0;
    }
    return ret;
}

void func_80071EEC(void) {
    SpuCommonAttr attr;

    attr.cd.volume.left = 0x3FFF;
    attr.cd.volume.right = 0x3FFF;
    attr.mask = 0xC0;
    SpuSetCommonAttr(&attr);
}

void func_80071F20(void) {
    flushICache();
    stopCdAudio();
    func_80023754(10);
    DrawSync(0);
    closeVblankEvent();
    removeTasksByFlags(1);
    func_80073D10();
    func_80066474();
    D_800B70B8 = 2;
    func_80022B58();
    ResetCallback();
    func_800246A8(0x140);
    D_800B6BD8 = gScreenWidth >> 1;
    D_800B6BE0 = gScreenHeight >> 1;
    func_800739F8();
    func_80071EEC();
}

void func_80071FDC(void) {
    gScoreScreenOn = 0;
    D_800B6AA0 = 2;
    func_80031B9C();
    gCurTask->args[0] = 0;
    DrawSync(0);
    func_80078430(2, D_800BDB04);
    func_80072F2C(func_8006DD40, 0x4C);
}

void func_80078430(s16 id, u32 *buf);

void func_80072044(void) {
    func_80071F20();
    gScoreScreenOn = 0;
    D_800B6AA0 = 2;
    gCurTask->args[0] = 0;
    func_80078430(4, D_800BDB04);
}

void func_80072094(void) {
    func_80071F20();
    gScoreScreenOn = 0;
    D_800B6AA0 = 2;
    gCurTask->args[0] = 0;
    func_80078430(3, D_800BDB04);
}

extern s32 D_800B6C00;

void func_800720E4(void) {
    RECT r = D_800B678C;

    if (D_800B6AA0 == 9) {
        func_80023858();
        return;
    }
    func_80022B58();
    func_800246A8(0x140);
    gFrameCount++;
    D_800B6D08++;
    gCurTask->args[0]++;
    func_8002370C();
    if (D_800B6AA0 == 3 || D_800B6AA0 == 5) {
        if (gMoviePlaying != 0) {
            return;
        }
        D_800B70B8 = 1;
        func_80022B58();
        if (D_800B6AA0 == 3) {
            D_800B6D08 = 0;
            D_800B6C00 = 0x4650;
            D_800B6AD8++;
        }
        if (D_800B7088 != NULL && (s16)func_80071E20() == 0) {
            D_800B7430 = -1;
        }
        func_8003D750();
        removeTasksByFlags(0x14);
        func_80066474();
        D_800B7040 = 0;
        DrawSync(0);
        func_80023754(0x14);
        func_800246A8(0x200);
        D_800B6BD8 = gScreenWidth >> 1;
        D_800B6BE0 = gScreenHeight >> 1;
        func_800739F8();
        D_800B61FC = D_8009348C;
        D_800B73D8 = 0;
        if (D_800B7260 != D_800B7430) {
            if (gCurTask->func == D_800B7350) {
                TRAP();
            } else {
                gCurTask->func = func_80023DA0;
            }
        } else {
            openVblankEvent();
            func_80024124();
            openVblankEvent();
            func_8003D1F8(D_800B7260);
            func_8003DE20();
            if (gCurTask->func == D_800B7350) {
                TRAP();
            } else {
                gCurTask->func = func_8002318C;
            }
        }
    } else {
        if (gMoviePlaying != 0) {
            return;
        }
        if (D_800B7430 != 0) {
            if (D_800B7088 != NULL && (s16)func_80071E20() == 0) {
                D_800B7430 = -1;
            }
            gScoreScreenOn = 2;
            D_800B6430 = -1;
            gEndReason = 2;
            D_800B6AA0 = 2;
            gLoadState = 6;
            func_80072F2C(resultsInitTask, 1000);
            if (gCurTask->func == D_800B7350) {
                TRAP();
            } else {
                gCurTask->func = func_8002359C;
            }
        } else {
            D_800B6AA0 = 5;
            func_8004D264();
            D_800B6CB0 = 5;
            D_800B7260 = 0;
            gScore = 0;
            gPendingScore = 0;
            D_800B6D08 = 0;
        }
    }
}

void func_80072484(void) {
    RECT unused = D_800B678C;

    func_800246A8(0x140);
    func_8002370C();
    drawText(0xA0, 0x78, func_80078980(D_800939D8), 0x800, 0x400, gColorRed, gColorDarkRed);
    if ((D_8009B47E & D_800B7258[0]) || (D_8009B470 & D_800B7258[0])) {
        gMovieFramesLeft = 1;
    }
    if (gMoviePlaying == 0) {
        if (D_800B7088 != NULL && (s16)func_80071E20() == 0) {
            D_800B7430 = -1;
        }
        func_8003D750();
        removeTasksByFlags(0x14);
        func_80023754(0xA);
        D_800B73D8 = 0;
        gScoreScreenOn = 2;
        gEndReason = 1;
        func_80031B9C();
        func_80024124();
    }
}

extern char D_800939E4[];

void func_800725EC(void) {
    RECT unused = D_800B678C;

    func_800246A8(0x140);
    func_8002370C();
    drawText(0xA0, 0x78, func_80078980(D_800939E4), 0x800, 0x400, gColorRed, gColorDarkRed);
    if (gMoviePlaying == 0) {
        if (D_800B7088 != NULL && (s16)func_80071E20() == 0) {
            D_800B7430 = -1;
        }
        func_8003D750();
        removeTasksByFlags(0x14);
        func_80023754(0xA);
        D_800B73D8 = 0;
        func_80031B9C();
        gScoreScreenOn = 2;
        gEndReason = 4;
        func_80024124();
    }
}
