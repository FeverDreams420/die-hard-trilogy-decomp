#include "common.h"
#include "psyq/libcd.h"
#include "psyq/libetc.h"
#include "task.h"
#include "dh3/game_types.h"
#include "dh3/game.h"
#include "dh3/engine/cd_audio.h"
#include "dh3/engine/sound.h"
#include "dh3/engine/system.h"
#include "dh3/engine/volume.h"
#include "dh3/gfx/anim.h"
#include "dh3/gfx/transform.h"
#include "dh3/level/level_setup.h"
#include "dh3/ui/results.h"

s16 randRange(s32);

void func_8005CD78(void) {
    gDebugStep = 3;
    func_800484A4();
    gLoadProgress = 0x19;
}

typedef struct {
    s16 state;
    u8 pad2[0xA];
    s16 timer;
} Unk8005CDB0;

void func_8005CD78(void);

void func_8005CDB0(void) {
    Unk8005CDB0 *p = (Unk8005CDB0 *)gCurTask->vals;

    gDebugStep = 2;
    if (p->state == 0) {
        initVoices();
        func_800695DC();
        gLoadProgress = 0xF;
        initVoices();
        loadSounds(0, gLoadPtr);
        p->state = 1;
        return;
    }
    if (SpuIsTransferCompleted(0)) {
        restoreVolumes();
        gSoundsLoaded = -1;
        p->state = 0;
        if (gJointsReady != 0) {
            startFileLoad(gLevelPack, gLoadedLevel + 0x13);
            gLoadDoneFunc = func_8004FCD8;
        } else {
            startFileLoad(D_801C1A34, 0x12);
            gLoadDoneFunc = func_8005CD78;
        }
        gCurTask->func = loadFileTask;
    } else if (++p->timer > 0x3C) {
        gSoundsLoaded = -1;
        p->state = 0;
        if (gJointsReady != 0) {
            startFileLoad(gLevelPack, gLoadedLevel + 0x13);
            gLoadDoneFunc = func_8004FCD8;
        } else {
            startFileLoad(D_801C1A34, 0x12);
            gLoadDoneFunc = func_8005CD78;
        }
        gCurTask->func = loadFileTask;
    }
}

typedef struct {
    s16 unk0;
    u8 pad2[0xA];
    s16 unkC;
} Unk8005CF28;

extern s32 D_800BAB80[];
extern s16 D_800B65CC;

void func_8005CF28(void) {
    Unk8005CF28 *p = (Unk8005CF28 *)gCurTask->vals;
    s16 n;

    gLoadProgress = 0;
    D_800B6684 = 0;
    gCdFirstLoad = -1;
    gLevelPack = (void *)align4((s32)gLevelMem);
    gLoadPtr = (s32 *)align4((s32)D_800BAB80);
    gDebugStep = 1;
    p->unk0 = 0;
    p->unkC = 0;
    if (D_800B65CC == 1 && gStage == 0) {
        D_800B65CC = (D_800B65CC + (s16)randRange(2) + 1) % 5;
    }
    if (gStageInfo[gStage].unkA != 0) {
        D_800B65CC = 5;
    }
    startFileLoad(gLoadPtr, D_800B65CC + 12);
    n = (D_800B65CC + (s16)randRange(2) + 1) % 5;
    gSoundsLoaded = 0;
    gLoadDoneFunc = func_8005CDB0;
    gCurTask->func = loadFileTask;
    D_800B65CC = n;
}

void stopCdAudio(void) {
    u8 result[8];

    if (gCdAudioState != 1) {
        CdControlB(8, 0, result);
        VSync(0);
        gCdAudioState = 1;
    }
}

void resumeCdAudio(void) {
    u8 result[8];

    if (gCdAudioState == 2) {
        CdControlB(3, 0, result);
        gCdAudioState = 0;
    }
}

void pauseCdAudio(void) {
    u8 result[8];

    if (gCdAudioState == 0) {
        CdControlB(9, 0, result);
        gCdAudioState = 2;
    }
}

extern s32 gCdTrackEnd;

s32 playCdTrack(s16 track) {
    u8 unused[56];
    s16 t;

    gCdTrack = t = track + 2;
    gCdTrackEnd = gCdToc[t + 1][1] + gCdToc[t + 1][0] * 90 - 2;
    CdControlB(2, gCdToc[t], 0);
    CdControlB(0xE, (unsigned char *)5, 0);
    CdControl(3, 0, 0);
    gTaskArgs[0] = track;
    gTaskArgs[1] = 30;
    gCdAudioState = 0;
    return -1;
}

typedef struct {
    s16 v;
    u8 pad2[10];
} Unk800936CA;

extern Unk800936CA D_800936CA[];

void func_8005D2B0(void) {
    initCdAudio();
    playCdTrack(D_800936CA[gStage].v + 8);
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

extern s16 gCdPollTimer;
extern u8 gCdPos[];

s32 playCdTrack(s16 track);

void updateCdAudio(void) {
    if (gCdAudioState == 0 && gCdPollTimer < 0) {
        CdControlB(0x11, 0, gCdPos);
        gCdPollTimer = 20;
        if (gCdPos[5] * 90 + gCdPos[6] >= (u32)gCdTrackEnd) {
            playCdTrack(gCdTrack - 2);
        }
    }
}
