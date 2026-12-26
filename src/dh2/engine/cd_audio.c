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

static u8 D_800B69E0[8];

void func_8003D858(void) {
    D_800B73C8 = 3;
    func_80034A18();
    D_800B6C10 = 0x19;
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

    D_800B73C8 = 1;
    if (p->unk0 == 0) {
        func_80066474();
        initSound();
        D_800B6C10 = 15;
        setCdVolume(0x3FFF, 0);
        func_8006704C(0, D_800B71F0);
        p->unk0 = 1;
    } else if (SpuIsTransferCompleted(0)) {
        D_800B6C30 = 0xFFFF;
        p->unk0 = 0;
        D_800B73C8 = 2;
        if (D_800B6E68) {
            func_80072B00(D_800B6BC8, D_800B7430 + 0x2D);
            gLoadDoneFunc = func_8003CF4C;
        } else {
            func_80072B00(D_8019B140, 0x45);
            gLoadDoneFunc = func_8003D858;
        }
        if (gCurTask->func == D_800B7350) {
            TRAP();
        } else {
            gCurTask->func = loadFileTask;
        }
    } else if (++p->unkC > 60) {
        D_800B6C30 = 0xFFFF;
        p->unk0 = 0;
        if (D_800B6E68) {
            func_80072B00(D_800B6BC8, D_800B7430 + 0x2D);
            gLoadDoneFunc = func_8003CF4C;
        } else {
            func_80072B00(D_8019B140, 0x45);
            gLoadDoneFunc = func_8003D858;
        }
        if (gCurTask->func == D_800B7350) {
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

    D_800B6C10 = 0;
    D_800B73D0 = 0;
    D_800B63AC = 0;
    gCdFirstLoad = -1;
    D_800B6BC8 = (void *)func_80024F60((s32)D_800BDB04);
    D_800B71F0 = (s32 *)func_80024F60((s32)D_800BDF04);
    func_800336C0();
    func_80072B00(D_800B71F0, D_800B7430 + 0x3D);
    gLoadDoneFunc = func_8003D8D4;
    func_80066474();
    p->unk0 = 0;
    p->unkC = 0;
    D_800B6C30 = 0;
    D_800B73C8 = 0;
    if (gCurTask->func == D_800B7350) {
        TRAP();
    } else {
        gCurTask->func = loadFileTask;
    }
}

extern s16 D_800B6420;
extern s32 D_800B6D80;

void func_8003DBC4(void) {
    if (gCdAudioState == 0) {
        D_800B6420 -= gFrameStep;
        if (D_800B6420-- < 0) {
            CdControlB(0x11, 0, D_800B69E0);
            D_800B6420 = 20;
            if ((u32)(D_800B69E0[5] * 90 + D_800B69E0[6]) >= D_800B6D80) {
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
    D_800B6D80 = gCdToc[t + 1][1] + gCdToc[t + 1][0] * 90 - 2;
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
    playCdTrack(D_800B7430);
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
