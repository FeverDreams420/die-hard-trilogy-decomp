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
extern s16 gSinTable[];
extern Voice gVoices[];

s16 gGearSoundVolume = 6000;

s16 gIdleRevDelay = 100;

void setSoundPitch(s32 v) {
    if (*(s16 *)&gMaxFrameStep != 1) {
        gVoiceAttr.pitch = v;
    } else {
        gVoiceAttr.pitch = v / 2;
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

    gSoundReq.pan = 0x800;
    gSoundReq.panParam = randRange(0x40) + 0x40;
    gSoundReq.pitchExtra = 5;
    gSoundReq.volume = 3000;
    gSoundReq.volumeParam = 100;
    gSoundReq.pitch = 0x400;
    gSoundReq.bend = -randRange(3) - 3;
    gSoundReq.sound = id;
    playSound(&gSoundReq, (s32)voiceSweep);
    gSoundReq.panParam = -randRange(0x40) - 0x40;
    gSoundReq.bend = -randRange(3) - 3;
    gSoundReq.sound = id;
    playSound(&gSoundReq, (s32)voiceSweep);
}

extern Voice gVoices[];

void sirenVoice(s16 n) {
    Voice *p = &gVoices[n];
    s16 d;
    s16 v;

    if (gEngineOn == 0 || gTaskPtrs1[3] == NULL || gGameMode == 5) {
        stopVoice(n);
        return;
    }
    if ((gMaskR1[2] & gPadMapped[0]) || (gMaskR1[0] & gPadMapped[0])) {
        p->volume = stepTowards(p->volume, p->fade.d.vol, 0xFD0);
        p->pitch = p->pitchParam;
    } else if (p->pitchParam == 0x800) {
        p->pitch = stepTowards((u16)p->pitch, p->pitchParam >> 1, 8);
        p->volume = stepTowards(p->volume, 0, 0x400);
    } else {
        p->volume = 0;
    }
    if (gPlayerCar->externalView != 0) {
        d = distanceXZ32(&gPlayerCar->pos, &gCameraPos);
        if (d > 0x2000) {
            d = 0x2000;
        }
        p->pan = (gSinTable[((u16)gCameraRotY + angleXZ32(&gCameraPos, &gPlayerCar->pos)) & 0xFFF] + 0x1000) >> 1;
        v = lerp12(p->volume, 0, d / 3);
    } else {
        p->pan = p->fade.d.pan;
        v = p->volume;
    }
    setSoundPitch((u16)p->pitch + p->bend);
    setVoiceVolume((s16)((v * (u16)p->pan) >> 12), (s16)((v * (0x1000 - (u16)p->pan)) >> 12), n);
    gVoiceAttr.mask = 0x13;
    gVoiceAttr.voice = 1 << n;
    SpuSetVoiceAttr(&gVoiceAttr);
}

extern s16 gEngineKind;

void startSiren(void) {
    gSoundReq.pan = 0;
    gSoundReq.pitchExtra = 0;
    gSoundReq.volume = 0;
    gSoundReq.pitch = 0x400;
    gSoundReq.bend = 0;
    switch (gEngineKind) {
    case 0:
        gSoundReq.volumeParam = 0x3000;
        gSoundReq.sound = 0x28;
        gSoundReq.pitchParam = 0x800;
        break;
    case 2:
        gSoundReq.bend = 1;
        gSoundReq.volumeParam = 0x2710;
        gSoundReq.sound = 0x36;
        gSoundReq.pitchParam = 0x4C8;
        break;
    case 3:
        gSoundReq.bend = 1;
        gSoundReq.volumeParam = 0x2FA8;
        gSoundReq.sound = 0x35;
        gSoundReq.pitchParam = 0x384;
        break;
    default:
        gSoundReq.bend = 1;
        gSoundReq.volumeParam = 0x2710;
        gSoundReq.sound = 0x35;
        gSoundReq.pitchParam = 0x4C8;
        break;
    }
    gSoundReq.panParam = 0x200;
    playSound(&gSoundReq, (s32)sirenVoice);
    gSoundReq.panParam = 0xE00;
    gSoundReq.bend = 0;
    playSound(&gSoundReq, (s32)sirenVoice);
}

void playBombSpeech(void) {
    gSpeechLocked = randRange(4) + 0x24;
}

void playHitSpeech(void) {
    gSpeechLocked = randRange(4) + 0x20;
}

void hitSpeechTask(void) {
    if (gCurTask->args[0]-- < 0) {
        gSpeechLocked = randRange(4) + 0x20;
        removeCurrentTask();
    }
}

void hitSpeechTask(void);

void queueHitSpeech(void) {
    gTaskArgs[0] = randRange(20) + 30;
    createPlainTask(hitSpeechTask, 0);
}

extern s16 gLastCrashSound;

s16 pickCrashSound(s16 flag) {
    s32 r;

    if (flag) {
        gLastCrashSound = randRange(2) + (s16)(gLastCrashSound + 1);
    }
    r = gLastCrashSound % 6;
    return (r < 0 ? -r : r) + 10;
}

void idleVoice(void) {
}

void playCrashSound(void *p, s16 arg) {
    if (gPlayerCrashed == 0) {
        playSoundFromVaried(pickCrashSound(1), p);
    } else if (gOptions->view == 5) {
        playSoundAtPos(pickCrashSound(1), p);
        playSoundCentered(5);
        playSoundWide(pickCrashSound(1));
    } else {
        playSoundAtPos(pickCrashSound(1), p);
        playSoundFromVaried(pickCrashSound(1), &gPlayerCar->posFx);
    }
}

extern s16 gSoundPan;

void updatePlayerVoice(s16 voice) {
    Voice *e = &gVoices[voice];
    s16 d;
    s16 v;
    s16 l;
    s16 r;

    if (gPlayerCar->externalView != 0) {
        d = distanceXZ32(&gPlayerCar->pos, &gCameraPos);
        if (d > 0x2000) {
            return;
        }
        gSoundPan = (gSinTable[((u16)gCameraRotY + angleXZ32(&gPlayerCar->pos, &gCameraPos)) & 0xFFF] + 0x1000) >> 1;
        v = lerp12(e->volume, 0, d / 2);
        l = (v * gSoundPan) >> 12;
        r = (v * (0x1000 - gSoundPan)) >> 12;
    } else {
        l = (e->volume * (u16)e->pan) >> 12;
        r = (e->volume * (0x1000 - (u16)e->pan)) >> 12;
    }
    setVoiceVolume(l, r, voice);
}

extern s16 gEnginePitchScales[];
extern s16 gEnginePitchBases[];

s32 scaleEnginePitch(s16 a) {
    s32 v = a;

    v *= gEnginePitchScales[gEngineKind];
    v >>= 12;
    v += gEnginePitchBases[gEngineKind];
    return (s16)v;
}

INCLUDE_SDATA("asm/dh3/nonmatchings/engine/sound", gEnginePitchScales);

INCLUDE_SDATA("asm/dh3/nonmatchings/engine/sound", gEnginePitchBases);

extern s16 gGearSoundVolume;
extern u16 gGearSounds[];

void playGearSound(void) {
    gSoundReq.pitchExtra = 0;
    if (gPlayerCar->externalView != 0) {
        gSoundReq.pan = 0x800;
        gSoundReq.volume = gGearSoundVolume / 2;
    } else {
        gSoundReq.pan = 0;
        gSoundReq.pitch = 0x41A;
        gSoundReq.volume = gGearSoundVolume;
        gSoundReq.sound = gGearSounds[gEngineKind];
        playSound(&gSoundReq, 0);
        gSoundReq.pan = 0x1000;
    }
    gSoundReq.pitch = 0x418;
    gSoundReq.sound = gGearSounds[gEngineKind];
    playSound(&gSoundReq, 0);
}

extern s16 gEngineState;
extern s16 gEngineRev;
extern s16 gEngineTime;

void startSkidSound(void) {
    gEngineState = 1;
    gEngineRev = 0x226;
    gEngineTime = 0;
}

extern s16 gEngineVolume;
extern s16 gLastSpeed;
extern s16 gGearTimer;
extern s16 gEngineStartRevs[];
extern s16 gEngineRevs[];
extern s16 gGearTimes[][4];
extern s16 gEngineRevSpeeds[][4];

void engineVoice(voice)
s16 voice;
{
    Voice *e = &gVoices[voice];
    s16 max = *(s16 *)&gCarStats[gPlayerCar->type].pad2E[8];
    s16 speed = vecLength(&((Car *)gPlayerCar)->vel);
    s16 k;
    s16 d;
    s32 limit;
    s32 p;

    if (gEngineOn == 0 || gTaskPtrs1[3] == NULL) {
        stopVoice(voice);
        return;
    }
    k = speed * 4095 / max;
    if (gLastSpeed < speed || ((Car *)gPlayerCar)->speed == max) {
        if (gGearTimer <= 0) {
            playGearSound();
        }
        gGearTimer = 16;
    }
    gLastSpeed = vecLength(&((Car *)gPlayerCar)->vel);
    gGearTimer--;
    if (gGearTimer > 0) {
        gEngineRev = stepTowards(gEngineRev, gEngineRevs[gEngineState], gEngineRevSpeeds[gEngineKind][gEngineState] * gFrameStep);
        if (gEngineRev == gEngineRevs[gEngineState]) {
            gEngineTime += gFrameStep;
            if (gEngineState == 3) {
                gIdleRevDelay--;
                if (gIdleRevDelay < 0) {
                    gIdleRevDelay = randRange(120) + 200;
                    gEngineTime = 0;
                }
            } else if (gGearTimes[gEngineKind][gEngineState] < gEngineTime) {
                gEngineVolume = 0xC78;
                gEngineState++;
                gEngineRev = gEngineStartRevs[gEngineState];
                gEngineTime = 0;
                ((Car *)gPlayerCar)->pitch = 0x1180;
            }
        }
    } else {
        limit = (gEngineRev << 12) / 1200;
        gEngineTime = 0;
        if (k < limit) {
            d = (limit - k) >> 5;
            if (d > 8) {
                d = 8;
            }
            if (d == 0) {
                d = 1;
            }
            gEngineRev = stepTowards(gEngineRev, gEngineStartRevs[gEngineState], d * gFrameStep);
        }
        if (gEngineRev == gEngineStartRevs[gEngineState] && gEngineState != 0) {
            gEngineState--;
        }
    }
    gEngineVolume = stepTowards(gEngineVolume, 6000, gFrameStep << 6);
    e->volume = (gEngineVolume * e->fade.d.vol) >> 12;
    updatePlayerVoice(voice);
    p = scaleEnginePitch((s16)(gEngineRev + e->pitchParam));
    if (gPlayerCar->turbo != 0) {
        gEngineRev = gEngineRevs[gEngineState];
        gEngineState = 3;
        p += gPlayerCar->turbo * 20;
    } else if (gPlayerCar->airTime > 8) {
        p += 0x200;
    }
    setSoundPitch((s16)p);
    gVoiceAttr.mask = 0x13;
    gVoiceAttr.voice = 1 << voice;
    SpuSetVoiceAttr(&gVoiceAttr);
}

INCLUDE_SDATA("asm/dh3/nonmatchings/engine/sound", gEngineStartRevs);

INCLUDE_SDATA("asm/dh3/nonmatchings/engine/sound", gEngineRevs);

INCLUDE_SDATA("asm/dh3/nonmatchings/engine/sound", gEngineVolumes);

INCLUDE_SDATA("asm/dh3/nonmatchings/engine/sound", gEngineSideVolumes);

extern s16 gEngineVolume;

void engineToneVoice(voice)
s16 voice;
{
    Voice *e = &gVoices[voice];
    s32 p;

    if (gEngineOn == 0 || gTaskPtrs1[3] == NULL) {
        stopVoice(voice);
        return;
    }
    e->volume = (gEngineVolume * e->fade.d.vol) >> 12;
    updatePlayerVoice(voice);
    p = scaleEnginePitch((s16)(randRange(8) + (gEngineRev + e->pitchParam)));
    if (gPlayerCar->turbo != 0) {
        p += gPlayerCar->turbo * 15;
    } else if (gPlayerCar->airTime > 8) {
        p += 0x200;
    }
    setSoundPitch((s16)p);
    gVoiceAttr.mask = 0x13;
    gVoiceAttr.voice = 1 << voice;
    SpuSetVoiceAttr(&gVoiceAttr);
}

void voiceFadeOut(s16 voice) {
    Voice *e = &gVoices[voice];
    s16 st;

    if (e->state > 10) {
        st = SpuGetKeyStatus(1 << voice);
        if (st == 0 || st == 3) {
            stopVoice(voice);
            return;
        }
    }
    if (e->pitchParam < e->state) {
        e->volume -= 0x100;
        if (e->volume < 0) {
            e->volume = 0;
        }
        setVoiceVolume((s16)((e->volume * (u16)e->pan) >> 12), (s16)((e->volume * (0x1000 - (u16)e->pan)) >> 12), voice);
        gVoiceAttr.mask = 3;
        gVoiceAttr.voice = 1 << voice;
        SpuSetVoiceAttr(&gVoiceAttr);
    }
    if (e->volume == 0) {
        stopVoice(voice);
    }
}

extern s16 gCarEngineKinds[];
extern s16 gEngineVolumes[];
extern s16 gEngineSideVolumes[];
extern s16 gEngineSounds[];
extern s16 gEngineLeftSounds[];
extern s16 gEngineRightSounds[];
extern s16 gEngineStartSounds[];
void engineToneVoice();
void engineVoice();

void startEngineSounds(void) {
    gEngineKind = gCarEngineKinds[gPlayerCar->type] - 1;
    gEngineOn = 1;
    gEngineVolume = 0xC78;
    gSoundReq.pan = 0x800;
    gSoundReq.pitchExtra = 0;
    gSoundReq.volumeParam = gEngineVolumes[gEngineKind];
    gSoundReq.sound = gEngineSounds[gEngineKind];
    gSoundReq.pitchParam = 2;
    playSound(&gSoundReq, (s32)engineToneVoice);
    gSoundReq.pan = 0x800;
    gSoundReq.pitchExtra = 0;
    gSoundReq.volumeParam = gEngineVolumes[gEngineKind];
    gSoundReq.sound = gEngineSounds[gEngineKind];
    gSoundReq.pitchParam = 3;
    playSound(&gSoundReq, (s32)engineVoice);
    gSoundReq.pan = 0x200;
    gSoundReq.pitchExtra = 0;
    gSoundReq.volumeParam = gEngineSideVolumes[gEngineKind];
    gSoundReq.sound = gEngineLeftSounds[gEngineKind];
    gSoundReq.pitchParam = 0;
    playSound(&gSoundReq, (s32)engineToneVoice);
    gSoundReq.pan = 0xE00;
    gSoundReq.pitchExtra = 0;
    gSoundReq.volumeParam = gEngineSideVolumes[gEngineKind];
    gSoundReq.sound = gEngineRightSounds[gEngineKind];
    gSoundReq.pitchParam = 1;
    playSound(&gSoundReq, (s32)engineToneVoice);
    gSoundReq.pan = 0x1000;
    gSoundReq.pitchExtra = 200;
    gSoundReq.volume = 0x3FFF;
    gSoundReq.pitch = 0x402;
    gSoundReq.sound = gEngineStartSounds[gEngineKind];
    playSound(&gSoundReq, 0);
    gSoundReq.pan = 0;
    gSoundReq.pitchExtra = 0;
    gSoundReq.volume = 0x3FFF;
    gSoundReq.pitch = 0x400;
    playSound(&gSoundReq, 0);
    gSpeechRight = 0x2D;
    startSiren();
}

void stopEngineSounds(void) {
    gEngineOn = 0;
}

extern s16 gSoundVol;

void playSoundAtPos(s16 id, void *pos) {
    u8 unused[8];
    s32 dist = distanceXZ32(pos, &gCameraPos);

    if (dist < 0x2001) {
        s32 ang = angleXZ32(&gCameraPos, pos);

        gSoundPan = (gSinTable[((u16)gCameraRotY + ang) & 0xFFF] + 0x1000) >> 1;
        gSoundVol = lerp12(0x3FFF, 0, dist / 2);
        gSoundReq.pan = gSoundPan;
        gSoundReq.pitchExtra = 0;
        gSoundReq.volume = gSoundVol;
        gSoundReq.pitch = randRange(0x100) + 0x400;
        gSoundReq.sound = id;
        playSound(&gSoundReq, 0);
    }
}

void playSoundFrom(s16 id, VECTOR *pos) {
    u8 unused[8];
    s32 dist = distanceXZ32(pos, &gCameraPos);

    if (dist < 0x2001) {
        s32 ang = angleXZ32(&gCameraPos, pos);

        gSoundPan = (gSinTable[((u16)gCameraRotY + ang) & 0xFFF] + 0x1000) >> 1;
        gSoundVol = lerp12(0x3FFF, 0, dist / 2);
        gSoundReq.pan = gSoundPan;
        gSoundReq.pitchExtra = 0;
        gSoundReq.volume = gSoundVol;
        gSoundReq.pitch = 0x400;
        gSoundReq.sound = id;
        playSound(&gSoundReq, 0);
    }
}

void playSoundFromVaried(s16 id, void *pos) {
    u8 unused[8];
    s32 dist = distanceXZ32(pos, &gCameraPos);

    if (dist < 0x2001) {
        s32 ang = angleXZ32(&gCameraPos, pos);

        gSoundPan = (gSinTable[((u16)gCameraRotY + ang) & 0xFFF] + 0x1000) >> 1;
        gSoundVol = lerp12(0x3FFF, 0, dist / 2);
        gSoundReq.pan = gSoundPan;
        gSoundReq.pitchExtra = 0;
        gSoundReq.volume = gSoundVol;
        gSoundReq.pitch = randRange(0x100) + 0x400;
        gSoundReq.sound = id;
        playSound(&gSoundReq, 0);
    }
}

void playSoundWide(s32 id) {
    u8 unused[8];
    s32 d;

    gSoundReq.pan = 0;
    gSoundReq.pitchExtra = 10;
    gSoundReq.volume = 0x3FFF;
    gSoundReq.pitch = randRange(100) + 0x400;
    gSoundReq.sound = id;
    playSound(&gSoundReq, 0);
    gSoundReq.pan = 0x1000;
    gSoundReq.pitchExtra = 0;
    gSoundReq.volume = 0x3FFF;
    d = randRange(0x20) - 0x10;
    gSoundReq.pitch += d;
    playSound(&gSoundReq, 0);
}

void playSoundPanned(s16 arg0, s16 arg1, s16 arg2) {
    s32 unused[2];

    gSoundReq.pan = arg2;
    gSoundReq.pitchExtra = 0;
    gSoundReq.volume = arg1;
    gSoundReq.pitch = randRange(100) + 0x400;
    gSoundReq.sound = arg0;
    playSound(&gSoundReq, 0);
}

void playSoundCentered(s16 arg0) {
    s32 unused[2];

    gSoundReq.pan = 0x800;
    gSoundReq.pitchExtra = 0;
    gSoundReq.volume = 0x3FFF;
    gSoundReq.pitch = randRange(0x80) + 0x400;
    gSoundReq.sound = arg0;
    playSound(&gSoundReq, 0);
}

void playFadingSoundFrom(s16 id, VECTOR *pos, s16 arg2) {
    u8 unused[8];
    s16 dist = distanceXZ32(pos, &gCameraPos);

    if (dist < 0x2001) {
        s32 ang = angleXZ32(&gCameraPos, pos);
        s16 pan = (gSinTable[((u16)gCameraRotY + ang) & 0xFFF] + 0x1000) >> 1;
        s16 vol = lerp12(0x3FFF, 0, dist / 2);

        gSoundReq.pan = pan;
        gSoundReq.pitchExtra = 0;
        gSoundReq.volume = vol;
        gSoundReq.pitch = randRange(0x200) + 0x300;
        gSoundReq.sound = id;
        gSoundReq.pitchParam = arg2;
        playSound(&gSoundReq, (s32)voiceFadeOut);
    }
}

void playSoundAround(id)
s16 id;
{
    s32 unused[2];
    s16 i = 3;

    do {
        gSoundReq.pan = (i << 12) / 3;
        gSoundReq.pitchExtra = 0;
        gSoundReq.volume = 0x3FFF;
        gSoundReq.pitch = randRange(0x200) + 0x300;
        gSoundReq.sound = id;
        playSound(&gSoundReq, 0);
    } while (i--);
    gSoundReq.pan = 0x800;
    gSoundReq.pitchExtra = 0;
    gSoundReq.volume = 0x3FFF;
    gSoundReq.pitch = 0x100;
    gSoundReq.sound = id;
    playSound(&gSoundReq, 0);
}

extern s32 gSoundAddrs[];
extern s16 gLastSpeechRight;
extern u32 gKeyOnMask;

void SpuSetKey(long on_off, unsigned long voice_bit);

void speechVoiceRight(s16 voice) {
    s32 ch = voice;
    s16 snd = gSpeechRight;
    u32 bit;
    s16 status;

    if (snd != 0) {
        if (snd != gLastSpeechRight) {
            gLastSpeechRight = snd;
            bit = 1 << ch;
            status = SpuGetKeyStatus(bit);
            if (status != 0 && status != 3) {
                return;
            }
            SpuSetKey(0, bit);
            gKeyOnMask |= bit;
            setVoiceVolume(0xFB8, 0x3FFF, ch);
            gVoiceAttr.mask |= 3;
            gVoiceAttr.addr = gSoundAddrs[gSpeechRight];
            gVoiceAttr.mask = 0x83;
            gVoiceAttr.voice = bit;
            SpuSetVoiceAttr(&gVoiceAttr);
        }
        gSpeechRight = 0;
    }
}

void playSpeechRight(s32 n) {
    u8 unused[8];

    gSpeechRight = n;
}

void initSpeechRight(void) {
    gSoundReq.pan = 0x200;
    gSoundReq.pitchExtra = 0;
    gSoundReq.volume = 0;
    gSoundReq.pitch = 0x400;
    gSoundReq.sound = 5;
    gSoundReq.unk18 = 200;
    gSoundReq.unk19 = 120;
    gSoundReq.unk1A = 80;
    gSpeechRight = 0;
    playSound(&gSoundReq, (s32)speechVoiceRight);
}

extern s16 gLastSpeechLeft;

void speechVoiceLeft(s16 voice) {
    s32 ch = voice;
    s16 snd = gSpeechLocked;
    u32 bit;
    s16 status;

    if (snd != 0) {
        if (snd != gLastSpeechLeft) {
            gLastSpeechLeft = snd;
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

void playSpeechLeft(s32 n) {
    u8 unused[8];

    gSpeechLocked = n;
}

void initSpeechLeft(void) {
    gSoundReq.pan = 0x200;
    gSoundReq.pitchExtra = 0;
    gSoundReq.volume = 0;
    gSoundReq.pitch = 0x400;
    gSoundReq.sound = 5;
    gSoundReq.unk18 = 80;
    gSoundReq.unk19 = 30;
    gSoundReq.unk1A = 10;
    gSpeechLocked = 0;
    playSound(&gSoundReq, (s32)speechVoiceLeft);
}

void stopVoice(s16 voice) {
    s32 bit;

    gVoices[voice].callback = 0;
    gVoices[voice].state = -1;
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
        gVoices[i].state = -1;
        gVoices[i].callback = 0;
        gVoiceVols[i].left = 0;
        gVoiceVols[i].right = 0;
    } while (i--);
    gEngineOn = 0;
    gLastSpeechRight = -1;
    gLastSpeechLeft = -1;
    gSpeechRight = 0;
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

void flushKeyOns(void) {
    SpuSetKey(1, gKeyOnMask);
    gKeyOnMask = 0;
}

extern u8 gVoiceLoop;

void updateVoices(void) {
    s32 n;

    if (gSoundsLoaded != 0 && gSoundOff == 0) {
        flushKeyOns();
        n = 0x117;
        gVoiceLoop = n;
        do {
            if (gVoices[gVoiceLoop].callback != 0) {
                gVoices[gVoiceLoop].state += gFrameStep;
                ((void (*)())gVoices[gVoiceLoop].callback)(gVoiceLoop);
            }
        } while (gVoiceLoop--);
    }
}

void voiceStopWhenDone(s16 voice) {
    s16 status = SpuGetKeyStatus(1 << voice);

    if (gVoices[voice].state >= 6 && (status == 0 || status == 3)) {
        stopVoice(voice);
    }
}

void voiceEcho(s16 voice) {
    Voice s;
    Voice *e = &gVoices[voice];

    if (e->state == 8 && e->volume > 0x100) {
        s.pan = 0x1000 - e->pan;
        s.pitchExtra = e->pitchExtra;
        s.volume = e->volume >> 1;
        s.pitch = e->pitch;
        s.sound = e->sound;
        playSound((SoundRequest *)&s, (s32)voiceEcho);
    } else if (e->state > 8) {
        voiceStopWhenDone(voice);
    }
}

void voiceSweep(s16 v) {
    Voice *e = &gVoices[v];
    s32 n;

    gVoiceAttr.mask = 0;
    if (e->fade.d.vol != 0) {
        e->volume += e->fade.d.vol;
        if (e->volume <= 0) {
            e->volume = 0;
            gVoices[v].callback = 0;
        } else if (e->volume > 0x1000) {
            e->volume = 0x1000;
        }
    }
    if (e->fade.any != 0) {
        e->pan += e->fade.d.pan;
        setVoiceVolume((s16)((e->volume * (u16)e->pan) >> 12), (s16)((e->volume * (0x1000 - (u16)e->pan)) >> 12), v);
        gVoiceAttr.mask |= 3;
    }
    if (e->bend != 0) {
        n = (u16)e->pitch + e->bend;
        setSoundPitch((u16)e->pitch);
        gVoiceAttr.mask |= 0x10;
        if (n <= 0) {
            e->volume = 0;
            gVoices[v].callback = 0;
        } else {
            e->pitch = n;
        }
    }
    gVoiceAttr.voice = 1 << v;
    SpuSetVoiceAttr(&gVoiceAttr);
    voiceStopWhenDone(v);
}

typedef struct {
    s16 pan;
    s16 pitchExtra;
    s16 volume;
    s16 pitch;
    s16 sound;
    s16 padA;
    s32 state;
    s16 panParam;
    s16 volumeParam;
    s16 bend;
    s16 pitchParam;
    u8 unk18;
    u8 unk19;
    u8 unk1A;
    u8 pad1B;
    struct Task *task;
    s32 unk20;
    s32 callback;
} SoundRequestIn;

extern s16 gSoundsLoaded;
extern s16 gScoreScreenOn;
extern s16 gSoundOff;

s32 playSound(SoundRequest *e, s32 arg1) {
    SoundRequestIn *p;
    s16 found = 0;
    s16 i;

    if (gSoundsLoaded == 0 || gSoundOff != 0) {
fail:
        return -1;
    }
    i = 24;
    do {
        gVoiceIndex = (gVoiceIndex + 1) % 24;
        if (gVoices[gVoiceIndex].callback == 0) {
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
    setVoiceVolume((s16)((e->volume * (u16)e->pan) >> 12), (s16)((e->volume * (0x1000 - (u16)e->pan)) >> 12), gVoiceIndex);
    setSoundPitch((u16)e->pitch + abs(e->pitchExtra));
    gVoiceAttr.addr = gSoundAddrs[(u16)e->sound];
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
        gVoices[gVoiceIndex].callback = 0;
        gVoices[gVoiceIndex].state = -1;
    } else {
        p = (SoundRequestIn *)&gVoices[gVoiceIndex];
        p->pan = e->pan;
        p->pitchExtra = e->pitchExtra;
        p->volume = e->volume;
        p->pitch = e->pitch;
        p->sound = e->sound;
        p->panParam = e->panParam;
        p->volumeParam = e->volumeParam;
        p->bend = e->bend;
        p->pitchParam = e->pitchParam;
        p->state = 0;
        p->unk18 = e->unk18;
        p->unk19 = e->unk19;
        p->unk1A = e->unk1A;
        p->task = gCurTask;
        p->unk20 = *(s32 *)((u8 *)gCurTask + 0x20);
        gVoices[gVoiceIndex].callback = arg1;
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

extern char gSpuMallocTable[];

void initSpu(void) {
    SpuVoiceAttr v;
    SpuCommonAttr c;
    SpuReverbAttr r;

    SpuInitMalloc(16, gSpuMallocTable);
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
    if (gStageInfo[gStage].enclosed != 0) {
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
} SoundTableEntry;

typedef struct {
    s32 count;
    s32 size;
    SoundTableEntry entries[1];
} SoundTable;

s32 loadSounds(s32 base, SoundTable *bank) {
    s32 count = bank->count;
    SoundTableEntry *e = bank->entries;
    u8 *data = (u8 *)(e + count);
    s32 addr = SpuMalloc(bank->size);
    s32 i;

    if (addr == -1) {
        printf("Cannot Allocate RAM!\n");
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
    gSoundReq.pan = 0x800;
    gSoundReq.pitchExtra = 0;
    gSoundReq.volume = 0x3000;
    gSoundReq.pitch = 0x400;
    gSoundReq.sound = 0x48;
    playSound(&gSoundReq, 0);
}

void playMenuSelectSound(void) {
    gSoundReq.pan = 0x800;
    gSoundReq.pitchExtra = 0;
    gSoundReq.volume = 0x3000;
    gSoundReq.pitch = 0x400;
    gSoundReq.sound = randRange(20) + 20;
    playSound(&gSoundReq, 0);
}

INCLUDE_DATA("asm/dh3/nonmatchings/engine/sound", gGearTimes);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/sound", gEngineRevSpeeds);
