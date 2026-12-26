#include "common.h"
#include "psyq/libgte.h"
#include "psyq/libspu.h"
#include "psyq/stdio.h"
#include "task.h"
#include "dh3/game_types.h"
#include "dh3/game.h"
#include "dh3/engine/sound.h"
#include "dh3/engine/system.h"
#include "dh3/gfx/transform.h"
#include "dh3/ui/results.h"
#include "dh3/ui/text.h"

s32 randRange(s32);
extern SpuVoiceAttr gVoiceAttr;
extern s16 D_801F76F8;
extern s16 gSinTable[];
extern Unk801DA6D0 gVoices[];

INCLUDE_RODATA("asm/dh3/nonmatchings/engine/sound", D_80086F1C);

s16 D_800B59A4 = 6000;

s16 D_800B59A6 = 100;

extern s16 D_801F76F8;

void func_80066B1C(s32 v) {
    if (*(s16 *)&D_800B5FFC != 1) {
        D_801F76F8 = v;
    } else {
        D_801F76F8 = v / 2;
    }
}

extern SpuVoiceAttr gVoiceAttr;
extern SpuVolume gVoiceVols[];

void setVoiceVolume(s32 left, s32 right, s16 voice) {
    if (gSaveData->mono != 0) {
        left = (left + right) >> 1;
        gVoiceAttr.volume.left = (left * gSaveData->soundVolume) >> 12;
        gVoiceAttr.volume.right = (left * gSaveData->soundVolume) >> 12;
    } else {
        gVoiceAttr.volume.left = (left * gSaveData->soundVolume) >> 12;
        gVoiceAttr.volume.right = (right * gSaveData->soundVolume) >> 12;
    }
    gVoiceVols[voice].left = gVoiceAttr.volume.left;
    gVoiceVols[voice].right = gVoiceAttr.volume.right;
}

void muteAllVoices(void) {
    gVoiceAttr.volume.left = 0;
    gVoiceAttr.volume.right = 0;
    gVoiceAttr.mask = 3;
    gVoiceAttr.voice = 0xFFFFFF;
    SpuSetVoiceAttr(&gVoiceAttr);
}

void restoreVoiceVolumes(void) {
    s16 i = 23;

    do {
        gVoiceAttr.volume.left = gVoiceVols[i].left;
        gVoiceAttr.volume.right = gVoiceVols[i].right;
        gVoiceAttr.mask = 3;
        gVoiceAttr.voice = 1 << i;
        SpuSetVoiceAttr(&gVoiceAttr);
    } while (i-- != 0);
}

void voiceSweep(s16 v);

void playSweepSound(s16 id) {
    s32 unused[2];

    gSoundReq.unk0 = 0x800;
    gSoundReq.unk10 = randRange(0x40) + 0x40;
    gSoundReq.unk2 = 5;
    gSoundReq.unk4 = 3000;
    gSoundReq.unk12 = 100;
    gSoundReq.unk6 = 0x400;
    gSoundReq.unk14 = -randRange(3) - 3;
    gSoundReq.unk8 = id;
    playSound(&gSoundReq, (s32)voiceSweep);
    gSoundReq.unk10 = -randRange(0x40) - 0x40;
    gSoundReq.unk14 = -randRange(3) - 3;
    gSoundReq.unk8 = id;
    playSound(&gSoundReq, (s32)voiceSweep);
}

extern Unk801DA6D0 gVoices[];

void func_80066E0C(s16 n) {
    Unk801DA6D0 *p = &gVoices[n];
    s16 d;
    s16 v;

    if (D_800B622C == 0 || gTaskPtrs1[3] == NULL || gGameMode == 5) {
        stopVoice(n);
        return;
    }
    if ((gMaskR1[2] & gPadMapped[0]) || (gMaskR1[0] & gPadMapped[0])) {
        p->unk4 = stepTowards(p->unk4, p->fade.d.vol, 0xFD0);
        p->unk6 = p->unk16;
    } else if (p->unk16 == 0x800) {
        p->unk6 = stepTowards((u16)p->unk6, p->unk16 >> 1, 8);
        p->unk4 = stepTowards(p->unk4, 0, 0x400);
    } else {
        p->unk4 = 0;
    }
    if (gPlayerCar->unk196 != 0) {
        d = distanceXZ32(&gPlayerCar->pos, &gCameraPos);
        if (d > 0x2000) {
            d = 0x2000;
        }
        p->unk0 = (gSinTable[((u16)gCameraRotY + angleXZ32(&gCameraPos, &gPlayerCar->pos)) & 0xFFF] + 0x1000) >> 1;
        v = lerp12(p->unk4, 0, d / 3);
    } else {
        p->unk0 = p->fade.d.pan;
        v = p->unk4;
    }
    func_80066B1C((u16)p->unk6 + p->bend);
    setVoiceVolume((s16)((v * (u16)p->unk0) >> 12), (s16)((v * (0x1000 - (u16)p->unk0)) >> 12), n);
    gVoiceAttr.mask = 0x13;
    gVoiceAttr.voice = 1 << n;
    SpuSetVoiceAttr(&gVoiceAttr);
}

extern s16 D_800B5748;

void func_800670B8(void) {
    gSoundReq.unk0 = 0;
    gSoundReq.unk2 = 0;
    gSoundReq.unk4 = 0;
    gSoundReq.unk6 = 0x400;
    gSoundReq.unk14 = 0;
    switch (D_800B5748) {
    case 0:
        gSoundReq.unk12 = 0x3000;
        gSoundReq.unk8 = 0x28;
        gSoundReq.unk16 = 0x800;
        break;
    case 2:
        gSoundReq.unk14 = 1;
        gSoundReq.unk12 = 0x2710;
        gSoundReq.unk8 = 0x36;
        gSoundReq.unk16 = 0x4C8;
        break;
    case 3:
        gSoundReq.unk14 = 1;
        gSoundReq.unk12 = 0x2FA8;
        gSoundReq.unk8 = 0x35;
        gSoundReq.unk16 = 0x384;
        break;
    default:
        gSoundReq.unk14 = 1;
        gSoundReq.unk12 = 0x2710;
        gSoundReq.unk8 = 0x35;
        gSoundReq.unk16 = 0x4C8;
        break;
    }
    gSoundReq.unk10 = 0x200;
    playSound(&gSoundReq, (s32)func_80066E0C);
    gSoundReq.unk10 = 0xE00;
    gSoundReq.unk14 = 0;
    playSound(&gSoundReq, (s32)func_80066E0C);
}

void func_80067210(void) {
    gSpeechLocked = randRange(4) + 0x24;
}

void func_8006723C(void) {
    gSpeechLocked = randRange(4) + 0x20;
}

void func_80067268(void) {
    if (gCurTask->args[0]-- < 0) {
        gSpeechLocked = randRange(4) + 0x20;
        removeCurrentTask();
    }
}

void func_80067268(void);

void func_800672BC(void) {
    gTaskArgs[0] = randRange(20) + 30;
    createPlainTask(func_80067268, 0);
}

extern s16 D_800B5D2C;

s16 func_800672F8(s16 flag) {
    s32 r;

    if (flag) {
        D_800B5D2C = randRange(2) + (s16)(D_800B5D2C + 1);
    }
    r = D_800B5D2C % 6;
    return (r < 0 ? -r : r) + 10;
}

void func_8006738C(void) {
}

void func_80067394(void *p, s16 arg) {
    if (D_800B64E4 == 0) {
        func_800683FC(func_800672F8(1), p);
    } else if (gOptions->unk0 == 5) {
        playSoundAtPos(func_800672F8(1), p);
        playSoundCentered(5);
        func_80068500(func_800672F8(1));
    } else {
        playSoundAtPos(func_800672F8(1), p);
        func_800683FC(func_800672F8(1), &gPlayerCar->unk50);
    }
}

extern s16 gSoundPan;

void func_80067470(s16 voice) {
    Unk801DA6D0 *e = &gVoices[voice];
    s16 d;
    s16 v;
    s16 l;
    s16 r;

    if (gPlayerCar->unk196 != 0) {
        d = distanceXZ32(&gPlayerCar->pos, &gCameraPos);
        if (d > 0x2000) {
            return;
        }
        gSoundPan = (gSinTable[((u16)gCameraRotY + angleXZ32(&gPlayerCar->pos, &gCameraPos)) & 0xFFF] + 0x1000) >> 1;
        v = lerp12(e->unk4, 0, d / 2);
        l = (v * gSoundPan) >> 12;
        r = (v * (0x1000 - gSoundPan)) >> 12;
    } else {
        l = (e->unk4 * (u16)e->unk0) >> 12;
        r = (e->unk4 * (0x1000 - (u16)e->unk0)) >> 12;
    }
    setVoiceVolume(l, r, voice);
}

extern s16 D_800B59A8[];
extern s16 D_800B59B0[];

s32 func_800675D8(s16 a) {
    s32 v = a;

    v *= D_800B59A8[D_800B5748];
    v >>= 12;
    v += D_800B59B0[D_800B5748];
    return (s16)v;
}

INCLUDE_SDATA("asm/dh3/nonmatchings/engine/sound", D_800B59A8);

INCLUDE_SDATA("asm/dh3/nonmatchings/engine/sound", D_800B59B0);

extern s16 D_800B59A4;
extern u16 D_800B5764[];

void func_80067630(void) {
    gSoundReq.unk2 = 0;
    if (gPlayerCar->unk196 != 0) {
        gSoundReq.unk0 = 0x800;
        gSoundReq.unk4 = D_800B59A4 / 2;
    } else {
        gSoundReq.unk0 = 0;
        gSoundReq.unk6 = 0x41A;
        gSoundReq.unk4 = D_800B59A4;
        gSoundReq.unk8 = D_800B5764[D_800B5748];
        playSound(&gSoundReq, 0);
        gSoundReq.unk0 = 0x1000;
    }
    gSoundReq.unk6 = 0x418;
    gSoundReq.unk8 = D_800B5764[D_800B5748];
    playSound(&gSoundReq, 0);
}

extern s16 D_800B5736;
extern s16 D_800B5738;
extern s16 D_800B65BC;

void func_8006772C(void) {
    D_800B5736 = 1;
    D_800B5738 = 0x226;
    D_800B65BC = 0;
}

extern s16 D_800B573A;
extern s16 D_800B573C;
extern s16 D_800B66E4;
extern s16 D_800B59B8[];
extern s16 D_800B59C0[];
extern s16 D_80093970[][4];
extern s16 D_80093990[][4];

typedef struct {
    u8 pad0[0x60];
    s16 unk60;
    u8 pad62[0x42];
    SVECTOR vel;
    u8 padAC[0xCA];
    s16 unk176;
} Unk80067754_Car;

void func_80067754(voice)
s16 voice;
{
    Unk801DA6D0 *e = &gVoices[voice];
    s16 max = *(s16 *)&gCarStats[gPlayerCar->unk8].pad2E[8];
    s16 speed = vecLength(&((Unk80067754_Car *)gPlayerCar)->vel);
    s16 k;
    s16 d;
    s32 limit;
    s32 p;

    if (D_800B622C == 0 || gTaskPtrs1[3] == NULL) {
        stopVoice(voice);
        return;
    }
    k = speed * 4095 / max;
    if (D_800B573C < speed || ((Unk80067754_Car *)gPlayerCar)->unk60 == max) {
        if (D_800B66E4 <= 0) {
            func_80067630();
        }
        D_800B66E4 = 16;
    }
    D_800B573C = vecLength(&((Unk80067754_Car *)gPlayerCar)->vel);
    D_800B66E4--;
    if (D_800B66E4 > 0) {
        D_800B5738 = stepTowards(D_800B5738, D_800B59C0[D_800B5736], D_80093990[D_800B5748][D_800B5736] * gFrameStep);
        if (D_800B5738 == D_800B59C0[D_800B5736]) {
            D_800B65BC += gFrameStep;
            if (D_800B5736 == 3) {
                D_800B59A6--;
                if (D_800B59A6 < 0) {
                    D_800B59A6 = randRange(120) + 200;
                    D_800B65BC = 0;
                }
            } else if (D_80093970[D_800B5748][D_800B5736] < D_800B65BC) {
                D_800B573A = 0xC78;
                D_800B5736++;
                D_800B5738 = D_800B59B8[D_800B5736];
                D_800B65BC = 0;
                ((Unk80067754_Car *)gPlayerCar)->unk176 = 0x1180;
            }
        }
    } else {
        limit = (D_800B5738 << 12) / 1200;
        D_800B65BC = 0;
        if (k < limit) {
            d = (limit - k) >> 5;
            if (d > 8) {
                d = 8;
            }
            if (d == 0) {
                d = 1;
            }
            D_800B5738 = stepTowards(D_800B5738, D_800B59B8[D_800B5736], d * gFrameStep);
        }
        if (D_800B5738 == D_800B59B8[D_800B5736] && D_800B5736 != 0) {
            D_800B5736--;
        }
    }
    D_800B573A = stepTowards(D_800B573A, 6000, gFrameStep << 6);
    e->unk4 = (D_800B573A * e->fade.d.vol) >> 12;
    func_80067470(voice);
    p = func_800675D8((s16)(D_800B5738 + e->unk16));
    if (gPlayerCar->unk124 != 0) {
        D_800B5738 = D_800B59C0[D_800B5736];
        D_800B5736 = 3;
        p += gPlayerCar->unk124 * 20;
    } else if (gPlayerCar->unk14C > 8) {
        p += 0x200;
    }
    func_80066B1C((s16)p);
    gVoiceAttr.mask = 0x13;
    gVoiceAttr.voice = 1 << voice;
    SpuSetVoiceAttr(&gVoiceAttr);
}

INCLUDE_SDATA("asm/dh3/nonmatchings/engine/sound", D_800B59B8);

INCLUDE_SDATA("asm/dh3/nonmatchings/engine/sound", D_800B59C0);

INCLUDE_SDATA("asm/dh3/nonmatchings/engine/sound", D_800B59C8);

INCLUDE_SDATA("asm/dh3/nonmatchings/engine/sound", D_800B59D0);

extern s16 D_800B573A;

void func_80067CA8(voice)
s16 voice;
{
    Unk801DA6D0 *e = &gVoices[voice];
    s32 p;

    if (D_800B622C == 0 || gTaskPtrs1[3] == NULL) {
        stopVoice(voice);
        return;
    }
    e->unk4 = (D_800B573A * e->fade.d.vol) >> 12;
    func_80067470(voice);
    p = func_800675D8((s16)(randRange(8) + (D_800B5738 + e->unk16)));
    if (gPlayerCar->unk124 != 0) {
        p += gPlayerCar->unk124 * 15;
    } else if (gPlayerCar->unk14C > 8) {
        p += 0x200;
    }
    func_80066B1C((s16)p);
    gVoiceAttr.mask = 0x13;
    gVoiceAttr.voice = 1 << voice;
    SpuSetVoiceAttr(&gVoiceAttr);
}

void voiceFadeOut(s16 voice) {
    Unk801DA6D0 *e = &gVoices[voice];
    s16 st;

    if (e->unkC > 10) {
        st = SpuGetKeyStatus(1 << voice);
        if (st == 0 || st == 3) {
            stopVoice(voice);
            return;
        }
    }
    if (e->unk16 < e->unkC) {
        e->unk4 -= 0x100;
        if (e->unk4 < 0) {
            e->unk4 = 0;
        }
        setVoiceVolume((s16)((e->unk4 * (u16)e->unk0) >> 12), (s16)((e->unk4 * (0x1000 - (u16)e->unk0)) >> 12), voice);
        gVoiceAttr.mask = 3;
        gVoiceAttr.voice = 1 << voice;
        SpuSetVoiceAttr(&gVoiceAttr);
    }
    if (e->unk4 == 0) {
        stopVoice(voice);
    }
}

extern s16 D_800B6C78[];
extern s16 D_800B59C8[];
extern s16 D_800B59D0[];
extern s16 D_800B574C[];
extern s16 D_800B5754[];
extern s16 D_800B575C[];
extern s16 D_800B576C[];
void func_80067CA8();
void func_80067754();

void func_80067F3C(void) {
    D_800B5748 = D_800B6C78[gPlayerCar->unk8] - 1;
    D_800B622C = 1;
    D_800B573A = 0xC78;
    gSoundReq.unk0 = 0x800;
    gSoundReq.unk2 = 0;
    gSoundReq.unk12 = D_800B59C8[D_800B5748];
    gSoundReq.unk8 = D_800B574C[D_800B5748];
    gSoundReq.unk16 = 2;
    playSound(&gSoundReq, (s32)func_80067CA8);
    gSoundReq.unk0 = 0x800;
    gSoundReq.unk2 = 0;
    gSoundReq.unk12 = D_800B59C8[D_800B5748];
    gSoundReq.unk8 = D_800B574C[D_800B5748];
    gSoundReq.unk16 = 3;
    playSound(&gSoundReq, (s32)func_80067754);
    gSoundReq.unk0 = 0x200;
    gSoundReq.unk2 = 0;
    gSoundReq.unk12 = D_800B59D0[D_800B5748];
    gSoundReq.unk8 = D_800B5754[D_800B5748];
    gSoundReq.unk16 = 0;
    playSound(&gSoundReq, (s32)func_80067CA8);
    gSoundReq.unk0 = 0xE00;
    gSoundReq.unk2 = 0;
    gSoundReq.unk12 = D_800B59D0[D_800B5748];
    gSoundReq.unk8 = D_800B575C[D_800B5748];
    gSoundReq.unk16 = 1;
    playSound(&gSoundReq, (s32)func_80067CA8);
    gSoundReq.unk0 = 0x1000;
    gSoundReq.unk2 = 200;
    gSoundReq.unk4 = 0x3FFF;
    gSoundReq.unk6 = 0x402;
    gSoundReq.unk8 = D_800B576C[D_800B5748];
    playSound(&gSoundReq, 0);
    gSoundReq.unk0 = 0;
    gSoundReq.unk2 = 0;
    gSoundReq.unk4 = 0x3FFF;
    gSoundReq.unk6 = 0x400;
    playSound(&gSoundReq, 0);
    D_800B64CC = 0x2D;
    func_800670B8();
}

void func_800681F0(void) {
    D_800B622C = 0;
}

extern s16 gSoundVol;

void playSoundAtPos(s16 id, void *pos) {
    u8 unused[8];
    s32 dist = distanceXZ32(pos, &gCameraPos);

    if (dist < 0x2001) {
        s32 ang = angleXZ32(&gCameraPos, pos);

        gSoundPan = (gSinTable[((u16)gCameraRotY + ang) & 0xFFF] + 0x1000) >> 1;
        gSoundVol = lerp12(0x3FFF, 0, dist / 2);
        gSoundReq.unk0 = gSoundPan;
        gSoundReq.unk2 = 0;
        gSoundReq.unk4 = gSoundVol;
        gSoundReq.unk6 = randRange(0x100) + 0x400;
        gSoundReq.unk8 = id;
        playSound(&gSoundReq, 0);
    }
}

void func_80068304(s16 id, VECTOR *pos) {
    u8 unused[8];
    s32 dist = distanceXZ32(pos, &gCameraPos);

    if (dist < 0x2001) {
        s32 ang = angleXZ32(&gCameraPos, pos);

        gSoundPan = (gSinTable[((u16)gCameraRotY + ang) & 0xFFF] + 0x1000) >> 1;
        gSoundVol = lerp12(0x3FFF, 0, dist / 2);
        gSoundReq.unk0 = gSoundPan;
        gSoundReq.unk2 = 0;
        gSoundReq.unk4 = gSoundVol;
        gSoundReq.unk6 = 0x400;
        gSoundReq.unk8 = id;
        playSound(&gSoundReq, 0);
    }
}

void func_800683FC(s16 id, void *pos) {
    u8 unused[8];
    s32 dist = distanceXZ32(pos, &gCameraPos);

    if (dist < 0x2001) {
        s32 ang = angleXZ32(&gCameraPos, pos);

        gSoundPan = (gSinTable[((u16)gCameraRotY + ang) & 0xFFF] + 0x1000) >> 1;
        gSoundVol = lerp12(0x3FFF, 0, dist / 2);
        gSoundReq.unk0 = gSoundPan;
        gSoundReq.unk2 = 0;
        gSoundReq.unk4 = gSoundVol;
        gSoundReq.unk6 = randRange(0x100) + 0x400;
        gSoundReq.unk8 = id;
        playSound(&gSoundReq, 0);
    }
}

void func_80068500(s32 id) {
    u8 unused[8];
    s32 d;

    gSoundReq.unk0 = 0;
    gSoundReq.unk2 = 10;
    gSoundReq.unk4 = 0x3FFF;
    gSoundReq.unk6 = randRange(100) + 0x400;
    gSoundReq.unk8 = id;
    playSound(&gSoundReq, 0);
    gSoundReq.unk0 = 0x1000;
    gSoundReq.unk2 = 0;
    gSoundReq.unk4 = 0x3FFF;
    d = randRange(0x20) - 0x10;
    gSoundReq.unk6 += d;
    playSound(&gSoundReq, 0);
}

void playSoundPanned(s16 arg0, s16 arg1, s16 arg2) {
    s32 unused[2];

    gSoundReq.unk0 = arg2;
    gSoundReq.unk2 = 0;
    gSoundReq.unk4 = arg1;
    gSoundReq.unk6 = randRange(100) + 0x400;
    gSoundReq.unk8 = arg0;
    playSound(&gSoundReq, 0);
}

void playSoundCentered(s16 arg0) {
    s32 unused[2];

    gSoundReq.unk0 = 0x800;
    gSoundReq.unk2 = 0;
    gSoundReq.unk4 = 0x3FFF;
    gSoundReq.unk6 = randRange(0x80) + 0x400;
    gSoundReq.unk8 = arg0;
    playSound(&gSoundReq, 0);
}

void func_800686A0(s16 id, VECTOR *pos, s16 arg2) {
    u8 unused[8];
    s16 dist = distanceXZ32(pos, &gCameraPos);

    if (dist < 0x2001) {
        s32 ang = angleXZ32(&gCameraPos, pos);
        s16 pan = (gSinTable[((u16)gCameraRotY + ang) & 0xFFF] + 0x1000) >> 1;
        s16 vol = lerp12(0x3FFF, 0, dist / 2);

        gSoundReq.unk0 = pan;
        gSoundReq.unk2 = 0;
        gSoundReq.unk4 = vol;
        gSoundReq.unk6 = randRange(0x200) + 0x300;
        gSoundReq.unk8 = id;
        gSoundReq.unk16 = arg2;
        playSound(&gSoundReq, (s32)voiceFadeOut);
    }
}

void func_800687A8(id)
s16 id;
{
    s32 unused[2];
    s16 i = 3;

    do {
        gSoundReq.unk0 = (i << 12) / 3;
        gSoundReq.unk2 = 0;
        gSoundReq.unk4 = 0x3FFF;
        gSoundReq.unk6 = randRange(0x200) + 0x300;
        gSoundReq.unk8 = id;
        playSound(&gSoundReq, 0);
    } while (i--);
    gSoundReq.unk0 = 0x800;
    gSoundReq.unk2 = 0;
    gSoundReq.unk4 = 0x3FFF;
    gSoundReq.unk6 = 0x100;
    gSoundReq.unk8 = id;
    playSound(&gSoundReq, 0);
}

extern s32 gSoundAddrs[];
extern s16 D_800B6404;
extern u32 gKeyOnMask;

void SpuSetKey(long on_off, unsigned long voice_bit);

void func_8006889C(s16 voice) {
    s32 ch = voice;
    s16 snd = D_800B64CC;
    u32 bit;
    s16 status;

    if (snd != 0) {
        if (snd != D_800B6404) {
            D_800B6404 = snd;
            bit = 1 << ch;
            status = SpuGetKeyStatus(bit);
            if (status != 0 && status != 3) {
                return;
            }
            SpuSetKey(0, bit);
            gKeyOnMask |= bit;
            setVoiceVolume(0xFB8, 0x3FFF, ch);
            gVoiceAttr.mask |= 3;
            gVoiceAttr.addr = gSoundAddrs[D_800B64CC];
            gVoiceAttr.mask = 0x83;
            gVoiceAttr.voice = bit;
            SpuSetVoiceAttr(&gVoiceAttr);
        }
        D_800B64CC = 0;
    }
}

void func_8006899C(s32 n) {
    u8 unused[8];

    D_800B64CC = n;
}

void func_800689B0(void) {
    gSoundReq.unk0 = 0x200;
    gSoundReq.unk2 = 0;
    gSoundReq.unk4 = 0;
    gSoundReq.unk6 = 0x400;
    gSoundReq.unk8 = 5;
    gSoundReq.unk18 = 200;
    gSoundReq.unk19 = 120;
    gSoundReq.unk1A = 80;
    D_800B64CC = 0;
    playSound(&gSoundReq, (s32)func_8006889C);
}

extern s16 D_800B62DC;

void func_80068A3C(s16 voice) {
    s32 ch = voice;
    s16 snd = gSpeechLocked;
    u32 bit;
    s16 status;

    if (snd != 0) {
        if (snd != D_800B62DC) {
            D_800B62DC = snd;
            bit = 1 << ch;
            status = SpuGetKeyStatus(bit);
            if (status != 0 && status != 3) {
                return;
            }
            SpuSetKey(0, bit);
            gKeyOnMask |= bit;
            setVoiceVolume(0x3FFF, 0xFB8, ch);
            gVoiceAttr.addr = gSoundAddrs[gSpeechLocked];
            gVoiceAttr.mask = 0x83;
            gVoiceAttr.voice = bit;
            SpuSetVoiceAttr(&gVoiceAttr);
        }
        gSpeechLocked = 0;
    }
}

void func_80068B34(s32 n) {
    u8 unused[8];

    gSpeechLocked = n;
}

void func_80068B48(void) {
    gSoundReq.unk0 = 0x200;
    gSoundReq.unk2 = 0;
    gSoundReq.unk4 = 0;
    gSoundReq.unk6 = 0x400;
    gSoundReq.unk8 = 5;
    gSoundReq.unk18 = 80;
    gSoundReq.unk19 = 30;
    gSoundReq.unk1A = 10;
    gSpeechLocked = 0;
    playSound(&gSoundReq, (s32)func_80068A3C);
}

typedef struct {
    u32 unk0;
    u8 pad4[0x14];
    s32 unk18;
    u8 pad1C[0xC];
} Unk801DA6DC;

extern Unk801DA6DC D_801DA6DC[];

void stopVoice(s16 voice) {
    s32 bit;

    D_801DA6DC[voice].unk18 = 0;
    D_801DA6DC[voice].unk0 = -1;
    setVoiceVolume(0, 0, voice);
    gVoiceAttr.mask = 3;
    bit = 1 << voice;
    gVoiceAttr.voice = bit;
    SpuSetVoiceAttr(&gVoiceAttr);
    SpuSetKey(0, bit);
}

extern s16 gSoundOff;
extern s16 gVoiceIndex;
extern u8 gSpeechTimer;

extern long SpuSetReverbVoice(long on_off, unsigned long voice_bit);

void initVoices(void) {
    SpuVoiceAttr attr;
    s16 i;

    gSoundOff = -1;
    gVoiceIndex = 0;
    gKeyOnMask = 0;
    gSpeechTimer = 0;
    i = 0x17;
    do {
        D_801DA6DC[i].unk0 = -1;
        D_801DA6DC[i].unk18 = 0;
        gVoiceVols[i].left = 0;
        gVoiceVols[i].right = 0;
    } while (i--);
    D_800B622C = 0;
    D_800B6404 = -1;
    D_800B62DC = -1;
    D_800B64CC = 0;
    gSpeechLocked = 0;
    SpuSetKey(0, 0xFFFFFF);
    attr.mask = 0xFF93;
    attr.voice = 0xFFFFFF;
    attr.volume.left = 0x3FFF;
    attr.volume.right = 0x3FFF;
    attr.pitch = 0x1000;
    attr.a_mode = 1;
    attr.s_mode = 1;
    attr.r_mode = 3;
    attr.ar = 0;
    attr.dr = 0;
    attr.sr = 0;
    attr.rr = 0;
    attr.sl = 15;
    SpuSetReverbVoice(0, 0xFFFFFF);
    SpuSetVoiceAttr(&attr);
    gSoundOff = 0;
}

void func_80068DCC(void) {
    SpuSetKey(1, gKeyOnMask);
    gKeyOnMask = 0;
}

extern u8 gVoiceLoop;

void updateVoices(void) {
    s32 n;

    if (gSoundsLoaded != 0 && gSoundOff == 0) {
        func_80068DCC();
        n = 0x117;
        gVoiceLoop = n;
        do {
            if (gVoices[gVoiceLoop].unk24 != 0) {
                gVoices[gVoiceLoop].unkC += gFrameStep;
                ((void (*)())gVoices[gVoiceLoop].unk24)(gVoiceLoop);
            }
        } while (gVoiceLoop--);
    }
}

void voiceStopWhenDone(s16 voice) {
    s16 status = SpuGetKeyStatus(1 << voice);

    if (D_801DA6DC[voice].unk0 >= 6 && (status == 0 || status == 3)) {
        stopVoice(voice);
    }
}

void voiceEcho(s16 voice) {
    Unk801DA6D0 s;
    Unk801DA6D0 *e = &gVoices[voice];

    if (e->unkC == 8 && e->unk4 > 0x100) {
        s.unk0 = 0x1000 - e->unk0;
        s.unk2 = e->unk2;
        s.unk4 = e->unk4 >> 1;
        s.unk6 = e->unk6;
        s.unk8 = e->unk8;
        playSound((Unk8015EB3C *)&s, (s32)voiceEcho);
    } else if (e->unkC > 8) {
        voiceStopWhenDone(voice);
    }
}

void voiceSweep(s16 v) {
    Unk801DA6D0 *e = &gVoices[v];
    s32 n;

    gVoiceAttr.mask = 0;
    if (e->fade.d.vol != 0) {
        e->unk4 += e->fade.d.vol;
        if (e->unk4 <= 0) {
            e->unk4 = 0;
            gVoices[v].unk24 = 0;
        } else if (e->unk4 > 0x1000) {
            e->unk4 = 0x1000;
        }
    }
    if (e->fade.any != 0) {
        e->unk0 += e->fade.d.pan;
        setVoiceVolume((s16)((e->unk4 * (u16)e->unk0) >> 12), (s16)((e->unk4 * (0x1000 - (u16)e->unk0)) >> 12), v);
        gVoiceAttr.mask |= 3;
    }
    if (e->bend != 0) {
        n = (u16)e->unk6 + e->bend;
        func_80066B1C((u16)e->unk6);
        gVoiceAttr.mask |= 0x10;
        if (n <= 0) {
            e->unk4 = 0;
            gVoices[v].unk24 = 0;
        } else {
            e->unk6 = n;
        }
    }
    gVoiceAttr.voice = 1 << v;
    SpuSetVoiceAttr(&gVoiceAttr);
    voiceStopWhenDone(v);
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 padA;
    s32 unkC;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    u8 unk18;
    u8 unk19;
    u8 unk1A;
    u8 pad1B;
    struct Task *task;
    s32 unk20;
    s32 unk24;
} Unk800691E8;

extern s16 gSoundsLoaded;
extern s16 gScoreScreenOn;
extern s16 gSoundOff;

s32 playSound(Unk8015EB3C *e, s32 arg1) {
    Unk800691E8 *p;
    s16 found = 0;
    s16 i;

    if (gSoundsLoaded == 0 || gSoundOff != 0) {
fail:
        return -1;
    }
    i = 24;
    do {
        gVoiceIndex = (gVoiceIndex + 1) % 24;
        if (gVoices[gVoiceIndex].unk24 == 0) {
            found = -1;
            break;
        }
    } while (i--);
    if (found == 0) {
        goto fail;
    }
    gSoundOff = -1;
    SpuSetKey(0, 1 << gVoiceIndex);
    gVoiceAttr.voice = 1 << gVoiceIndex;
    gVoiceAttr.mask = 0xFF93;
    gVoiceAttr.volmode.left = gVoiceAttr.volmode.right = 1;
    setVoiceVolume((s16)((e->unk4 * (u16)e->unk0) >> 12), (s16)((e->unk4 * (0x1000 - (u16)e->unk0)) >> 12), gVoiceIndex);
    func_80066B1C((u16)e->unk6 + abs(e->unk2));
    gVoiceAttr.addr = gSoundAddrs[(u16)e->unk8];
    gVoiceAttr.a_mode = 1;
    gVoiceAttr.s_mode = 1;
    gVoiceAttr.r_mode = 3;
    gVoiceAttr.ar = 0x28;
    gVoiceAttr.dr = 0;
    gVoiceAttr.sr = 0;
    gVoiceAttr.rr = 2;
    gVoiceAttr.sl = 15;
    gVoiceAttr.voice = 1 << gVoiceIndex;
    if (gScoreScreenOn == 0) {
        SpuSetReverbVoice(1, 1 << gVoiceIndex);
    }
    SpuSetVoiceAttr(&gVoiceAttr);
    if (arg1 == 0) {
        gVoices[gVoiceIndex].unk24 = 0;
        gVoices[gVoiceIndex].unkC = -1;
    } else {
        p = (Unk800691E8 *)&gVoices[gVoiceIndex];
        p->unk0 = e->unk0;
        p->unk2 = e->unk2;
        p->unk4 = e->unk4;
        p->unk6 = e->unk6;
        p->unk8 = e->unk8;
        p->unk10 = e->unk10;
        p->unk12 = e->unk12;
        p->unk14 = e->unk14;
        p->unk16 = e->unk16;
        p->unkC = 0;
        p->unk18 = e->unk18;
        p->unk19 = e->unk19;
        p->unk1A = e->unk1A;
        p->task = gCurTask;
        p->unk20 = *(s32 *)((u8 *)gCurTask + 0x20);
        gVoices[gVoiceIndex].unk24 = arg1;
    }
    gKeyOnMask |= gVoiceAttr.voice;
    gSoundOff = 0;
    return gVoiceIndex;
}

void setCdVolume(s32 vol, s32 pan) {
    SpuCommonAttr attr;
    s32 d = (vol * pan) >> 14;

    attr.mask = 0x3;
    attr.mvol.left = vol - d;
    attr.mvol.right = vol + d;
    SpuSetCommonAttr(&attr);
}

extern char D_801FA2BC[];

void func_800695DC(void) {
    SpuVoiceAttr v;
    SpuCommonAttr c;
    SpuReverbAttr r;

    SpuInitMalloc(16, D_801FA2BC);
    SpuSetTransferMode(0);
    c.mask = 0x3F3;
    c.mvol.left = 0x3FFF;
    c.mvol.right = 0x3FFF;
    c.mvolx.left = 0x3FFF;
    c.mvolx.right = 0x3FFF;
    c.cd.volume.left = lerp12(0, 0x3FFF, gSaveData->musicVolume);
    c.cd.volume.right = lerp12(0, 0x3FFF, gSaveData->musicVolume);
    c.cd.reverb = 0;
    c.cd.mix = 1;
    SpuSetCommonAttr(&c);
    if (gStageInfo[gStage].unkA != 0) {
        r.mode = 5;
        r.mask = 0x1F;
        SpuSetReverbModeParam(&r);
        r.depth.left = 0;
        r.depth.right = 0;
        r.mask = 6;
        SpuSetReverbDepth(&r);
        SpuReserveReverbWorkArea(1);
        SpuClearReverbWorkArea(5);
        SpuSetReverb(1);
        r.depth.left = 0x2EE0;
        r.depth.right = 0x2EE0;
        r.mask = 6;
        SpuSetReverbDepth(&r);
    } else {
        r.depth.left = 0;
        r.depth.right = 0;
        r.mask = 6;
        SpuSetReverbDepth(&r);
        SpuClearReverbWorkArea(0x100);
        SpuReserveReverbWorkArea(0);
        SpuSetReverb(0);
    }
    v.mask = 0xFF93;
    v.voice = 0xFFFFFF;
    v.volume.left = 0x3FFF;
    v.volume.right = 0x3FFF;
    v.pitch = 0x1000;
    v.a_mode = 1;
    v.s_mode = 1;
    v.r_mode = 3;
    v.ar = 0;
    v.dr = 0;
    v.sr = 0;
    v.rr = 0;
    v.sl = 15;
    SpuSetVoiceAttr(&v);
}

typedef struct {
    u8 pad0[8];
    s32 offset;
    u8 padC[0x2C];
} Unk800697A8_Entry;

typedef struct {
    s32 count;
    s32 size;
    Unk800697A8_Entry entries[1];
} Unk800697A8;

extern char D_80086F1C[];

s32 loadSounds(s32 base, Unk800697A8 *bank) {
    s32 count = bank->count;
    Unk800697A8_Entry *e = bank->entries;
    u8 *data = (u8 *)(e + count);
    s32 addr = SpuMalloc(bank->size);
    s32 i;

    if (addr == -1) {
        printf(D_80086F1C);
    } else {
        SpuSetTransferStartAddr(addr);
        SpuRead(data, bank->size);
        for (i = count - 1; i != -1; i--) {
            gSoundAddrs[base++] = addr + e->offset;
            e++;
        }
    }
    return addr;
}

void playMenuMoveSound(void) {
    gSoundReq.unk0 = 0x800;
    gSoundReq.unk2 = 0;
    gSoundReq.unk4 = 0x3000;
    gSoundReq.unk6 = 0x400;
    gSoundReq.unk8 = 0x48;
    playSound(&gSoundReq, 0);
}

void playMenuSelectSound(void) {
    gSoundReq.unk0 = 0x800;
    gSoundReq.unk2 = 0;
    gSoundReq.unk4 = 0x3000;
    gSoundReq.unk6 = 0x400;
    gSoundReq.unk8 = randRange(20) + 20;
    playSound(&gSoundReq, 0);
}

INCLUDE_DATA("asm/dh3/nonmatchings/engine/sound", D_80093970);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/sound", D_80093990);
