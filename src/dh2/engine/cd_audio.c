#include "common.h"
#include "psyq/libcd.h"
#include "psyq/libetc.h"
#include "dh2/dh2.h"
#include "dh2/game_types.h"
#include "dh2/game.h"
#include "dh2/effect/effect.h"
#include "dh2/engine/cd_audio.h"
#include "dh2/engine/sound.h"
#include "dh2/engine/system.h"
#include "dh2/gfx/anim.h"
#include "dh2/gfx/transform.h"
#include "dh2/level/level_setup.h"
#include "dh2/ui/results.h"

long SpuIsTransferCompleted(long flag);

static u8 gCdPos[8];

void func_8003D858(void) {
    gDebugStep = 3;
    func_80034A18();
    gLoadProgress = 0x19;
}

void func_8003D890(s16 n) {
    while (n--) {
        VSync(0);
    }
}

typedef struct {
    s16 unk0;
    u8 pad2[0xA];
    s16 unkC;
} Unk8003D8D4;

void func_8003D8D4(void) {
    Unk8003D8D4 *p = (Unk8003D8D4 *)gCurTask->vals;

    gDebugStep = 1;
    if (p->unk0 == 0) {
        initVoices();
        initSound();
        gLoadProgress = 15;
        setCdVolume(0x3FFF, 0);
        loadSounds(0, gLoadPtr);
        p->unk0 = 1;
    } else if (SpuIsTransferCompleted(0)) {
        gSoundsLoaded = 0xFFFF;
        p->unk0 = 0;
        gDebugStep = 2;
        if (gJointsReady) {
            startFileLoad(gLevelPack, gLoadedLevel + 0x2D);
            gLoadDoneFunc = func_8003CF4C;
        } else {
            startFileLoad(D_8019B140, 0x45);
            gLoadDoneFunc = func_8003D858;
        }
        if (gCurTask->func == gDeadTaskFunc) {
            TRAP();
        } else {
            gCurTask->func = loadFileTask;
        }
    } else if (++p->unkC > 60) {
        gSoundsLoaded = 0xFFFF;
        p->unk0 = 0;
        if (gJointsReady) {
            startFileLoad(gLevelPack, gLoadedLevel + 0x2D);
            gLoadDoneFunc = func_8003CF4C;
        } else {
            startFileLoad(D_8019B140, 0x45);
            gLoadDoneFunc = func_8003D858;
        }
        if (gCurTask->func == gDeadTaskFunc) {
            TRAP();
        } else {
            gCurTask->func = loadFileTask;
        }
    }
}

extern s32 D_800BDF04[];

void func_8003D8D4(void);

typedef struct {
    s16 unk0;
    u8 pad2[0xA];
    s16 unkC;
} Unk8003DAC4;

void func_8003DAC4(void) {
    Unk8003DAC4 *p = (Unk8003DAC4 *)gCurTask->vals;

    gLoadProgress = 0;
    D_800B73D0 = 0;
    gDebugFont2 = 0;
    gCdFirstLoad = -1;
    gLevelPack = (void *)align4((s32)gLevelMem);
    gLoadPtr = (s32 *)align4((s32)D_800BDF04);
    func_800336C0();
    startFileLoad(gLoadPtr, gLoadedLevel + 0x3D);
    gLoadDoneFunc = func_8003D8D4;
    initVoices();
    p->unk0 = 0;
    p->unkC = 0;
    gSoundsLoaded = 0;
    gDebugStep = 0;
    if (gCurTask->func == gDeadTaskFunc) {
        TRAP();
    } else {
        gCurTask->func = loadFileTask;
    }
}

extern s16 gCdPollTimer;
extern s32 gCdTrackEnd;

void updateCdAudio(void) {
    if (gCdAudioState == 0) {
        gCdPollTimer -= gFrameStep;
        if (gCdPollTimer-- < 0) {
            CdControlB(0x11, 0, gCdPos);
            gCdPollTimer = 20;
            if ((u32)(gCdPos[5] * 90 + gCdPos[6]) >= gCdTrackEnd) {
                playCdTrack(gCdTrack - 2);
            }
        }
    }
}

s32 playCdTrack(s16 track) {
    u8 unused[56];
    s16 t;

    gCdAudioState = 0;
    gCdTrack = t = track + 2;
    gCdTrackEnd = gCdToc[t + 1][1] + gCdToc[t + 1][0] * 90 - 2;
    CdControlB(2, gCdToc[t], 0);
    CdControlB(0xE, (unsigned char *)5, 0);
    CdControl(3, 0, 0);
    gTaskArgs[0] = track;
    gTaskArgs[1] = 30;
    return -1;
}

void stopCdAudio(void) {
    u8 result[8];

    if (gCdAudioState != 2) {
        CdControlB(8, 0, result);
        VSync(0);
        gCdAudioState = 2;
    }
}

void resumeCdAudio(void) {
    u8 result[8];

    if (gCdAudioState == 1) {
        CdControlB(3, 0, result);
        gCdAudioState = 0;
    }
}

void pauseCdAudio(void) {
    u8 result[8];

    if (gCdAudioState == 0) {
        CdControlB(9, 0, result);
        gCdAudioState = 1;
    }
}

void func_8003DE20(void) {
    playCdTrack(gLoadedLevel);
    setCdMixVolume(0x3FF);
}

typedef struct {
    u8 val0;
    u8 val1;
    u8 val2;
    u8 val3;
} CdlATV;

int CdMix(CdlATV *vol);

void setCdMixVolume(void) {
    CdlATV atv;

    atv.val0 = 0xFF;
    atv.val2 = 0xFF;
    atv.val3 = 0;
    atv.val1 = 0;
    CdMix(&atv);
}
