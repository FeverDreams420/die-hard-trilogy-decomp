#include "common.h"
#include "psyq/libgte.h"
#include "psyq/libspu.h"
#include "psyq/stdio.h"
#include "task.h"
#include "dh2/dh2.h"
#include "dh2/unk_80063ACC.h"
#include "dh2/vec.h"
#include "dh2/game_types.h"
#include "dh2/game.h"
#include "dh2/engine/sound.h"
#include "dh2/engine/system.h"
#include "dh2/gfx/transform.h"
#include "dh2/ui/text.h"

INCLUDE_RODATA("asm/dh2/nonmatchings/engine/sound", D_800889B8);

extern SpuVoiceAttr gVoiceAttr;

void muteAllVoices(void) {
    gVoiceAttr.volume.left = 0;
    gVoiceAttr.volume.right = 0;
    gVoiceAttr.mask = 3;
    gVoiceAttr.voice = 0xFFFFFF;
    SpuSetVoiceAttr(&gVoiceAttr);
}

extern SpuVolume gVoiceVols[];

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
    gSoundReq.pitch = 0x400;
    gSoundReq.sound = arg0;
    playSound(&gSoundReq, 0);
}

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

void delayedSpeechTask(void) {
    struct Task *t = gCurTask;

    t->args[1] -= gFrameStep;
    if (t->args[1] < 0) {
        playSpeech(t->args[0]);
        removeCurrentTask();
    }
}

void delayedSoundTask(void) {
    struct Task *t = gCurTask;

    t->args[1] -= gFrameStep;
    if (t->args[1] < 0) {
        playSoundStereo(t->args[0]);
        removeCurrentTask();
    }
}

typedef struct {
    s16 pan;
    s16 pitchExtra;
    s16 volume;
    s16 pitch;
    s16 sound;
    s16 padA;
    u32 state;
    union {
        s32 any;
        struct {
            s16 pan;
            s16 vol;
        } d;
    } fade;
    s16 bend;
    u8 pad16[0xA];
    s16 fadeTime;
    u8 pad22[6];
    s32 callback;
} Unk801D9DAC;

extern Unk801D9DAC gVoices[];

void stopVoice(s16 voice);

void voiceFadeOut(s16 voice) {
    Unk801D9DAC *e = &gVoices[voice];
    s16 st;

    if (e->state > 10) {
        st = SpuGetKeyStatus(1 << voice);
        if (st == 0 || st == 3) {
            stopVoice(voice);
            return;
        }
    }
    if (e->fadeTime < e->state) {
        e->volume -= 0x100;
        if (e->volume < 0) {
            e->volume = 0;
        }
        setVoiceVolume((s16)((e->volume * e->pan) >> 12), (s16)((e->volume * (0x1000 - e->pan)) >> 12), voice);
        gVoiceAttr.mask = 3;
        gVoiceAttr.voice = 1 << voice;
        SpuSetVoiceAttr(&gVoiceAttr);
    }
    if (e->volume == 0) {
        stopVoice(voice);
    }
}

void voiceStopWhenDone(s16 voice);

void playGlassSound(Unk8002A35C *pos) {
    s16 dist;
    s16 pan;
    s16 vol;
    SVECTOR unused;

    dist = distanceXZ(pos, (Unk8002A35C *)&gCameraPos);
    pan = (gSinTable[((u16)gCameraRotY + angleXZ((Unk8002A35C *)&gCameraPos, pos)) & 0xFFF] + 0x1000) >> 1;
    vol = lerp12(0x3FFF, 10000, dist / 2);
    if (vol < 0x400) {
        vol = 0x400;
    }
    gSoundReq.volume = vol;
    gSoundReq.pan = pan;
    gSoundReq.pitchExtra = 0;
    gSoundReq.pitch = 0x400;
    gSoundReq.sound = 0x41;
    gSoundReq.fadeTime = 20;
    playSound(&gSoundReq, (s32)voiceFadeOut);
    gSoundReq.pan = pan - 0x200;
    gSoundReq.pitchExtra = randRange(0x200);
    gSoundReq.pitch = randRange(0x3F) + 0x4B0;
    playSound(&gSoundReq, (s32)voiceStopWhenDone);
    gSoundReq.pan = pan + 0x200;
    gSoundReq.pitchExtra = randRange(0x200);
    gSoundReq.pitch = randRange(0x109) + 0x384;
    playSound(&gSoundReq, (s32)voiceStopWhenDone);
}

void playSweepSound(s16 id) {
    s32 unused[2];

    gSoundReq.pan = 0x800;
    gSoundReq.panStep = randRange(0x40) + 0x40;
    gSoundReq.pitchExtra = 5;
    gSoundReq.volume = 9000;
    gSoundReq.volumeStep = 400;
    gSoundReq.pitch = 0x400;
    gSoundReq.pitchStep = -randRange(3) - 3;
    gSoundReq.sound = id;
    playSound(&gSoundReq, (s32)voiceSweep);
    gSoundReq.panStep = -randRange(0x40) - 0x40;
    gSoundReq.pitchStep = -randRange(3) - 3;
    gSoundReq.sound = id;
    playSound(&gSoundReq, (s32)voiceSweep);
}

extern s16 gLevelSpeech[][10];

void playActorSound(s16 id, struct Task *task) {
    s16 i;

    for (i = 0; i < 10; i++) {
        if (gLevelSpeech[gLoadedLevel][i] == id) {
            playSpeech(gLevelSpeech[gLoadedLevel][i]);
            return;
        }
    }
    if (id == 0x37) {
        playFarSound(0x37, task->vals);
        return;
    }
    gSoundReq.pitchExtra = 0;
    gSoundReq.volume = 0;
    if (gLoadedLevel == 0 && id == 0x14) {
        gSoundReq.pitch = 0x800;
    } else {
        gSoundReq.pitch = 0x400;
    }
    gSoundReq.sound = id;
    gSoundReq.task = task;
    gSoundReq.id = task->id;
    gSoundReq.fadeStep = 1;
    playSound(&gSoundReq, (s32)voiceFollowTask);
}

extern s16 gLevelSpeech[][10];

void playScriptSpeech(s16 id) {
    s16 i;
    s16 v;

    for (i = 0; i < 10; i++) {
        v = gLevelSpeech[gLoadedLevel][i];
        if (v == -1) {
            break;
        }
        if (v == id) {
            playSpeech(id);
            return;
        }
    }
    if ((s16)randRange(2)) {
        gSoundReq.pan = 0;
    } else {
        gSoundReq.pan = 0x1000;
    }
    gSoundReq.pitchExtra = 0;
    gSoundReq.volume = 0x3FFF;
    gSoundReq.pitch = 0x400;
    gSoundReq.sound = id;
    playSound(&gSoundReq, (s32)voiceStopWhenDone);
}

void playSoundStereo(s16 id) {
    u8 unused[8];

    gSoundReq.pan = 0;
    gSoundReq.pitchExtra = 5;
    gSoundReq.volume = 0x3FFF;
    gSoundReq.pitch = 0x400;
    gSoundReq.sound = id;
    gSoundReq.fadeTime = 200;
    playSound(&gSoundReq, (s32)voiceFadeOut);
    gSoundReq.pan = 0x1000;
    gSoundReq.pitchExtra = 0;
    gSoundReq.volume = 0x3FFF;
    playSound(&gSoundReq, (s32)voiceFadeOut);
}

extern s16 gSpeechLocked;

void checkSpeechEnd(s16 voice) {
    s16 status = SpuGetKeyStatus(1 << voice);
    Unk801D9DAC *p = &gVoices[voice];

    if (gVoices[voice].state >= 6 && (status == 0 || status == 3) && p->state >= 11) {
        gSpeechLocked = 0;
        stopVoice(voice);
    }
}

extern s16 gSpeechTimer;
extern s16 gLastSpeech;

void playSpeech(s16 voice) {
    s32 unused[2];

    if (gSpeechLocked == 0 && (gSpeechTimer == 0 || voice != gLastSpeech)) {
        gLastSpeech = voice;
        gSpeechTimer = 300;
        gSoundReq.pan = 0;
        gSoundReq.pitchExtra = 5;
        gSoundReq.volume = 0x3FFF;
        gSoundReq.pitch = 0x400;
        gSoundReq.sound = voice;
        playSound(&gSoundReq, (s32)voiceStopWhenDone);
        gSoundReq.pan = 0x1000;
        gSoundReq.pitchExtra = 0;
        gSoundReq.volume = 0x3FFF;
        playSound(&gSoundReq, (s32)checkSpeechEnd);
        gSpeechLocked = -1;
    }
}

void playSoundAtPos(s16 id, void *pos) {
    u8 unused[8];
    s16 dist = distanceXZ(pos, (Unk8002A35C *)&gCameraPos);
    s32 ang = angleXZ((Unk8002A35C *)&gCameraPos, pos);
    s16 pan = (gSinTable[((u16)gCameraRotY + ang) & 0xFFF] + 0x1000) >> 1;
    s16 vol = lerp12(0x3FFF, 0x2710, dist / 2);

    if (vol < 0x400) {
        vol = 0x400;
    }
    gSoundReq.pan = pan;
    gSoundReq.pitchExtra = 0;
    gSoundReq.volume = vol;
    gSoundReq.pitch = 0x400;
    gSoundReq.sound = id;
    playSound(&gSoundReq, 0);
}

void playImpactSound(s16 id, void *pos) {
    u8 unused[8];
    s16 dist = distanceXZ(pos, (Unk8002A35C *)&gCameraPos);
    s32 ang = angleXZ((Unk8002A35C *)&gCameraPos, pos);
    s16 pan = (gSinTable[((u16)gCameraRotY + ang) & 0xFFF] + 0x1000) >> 1;
    s16 vol = lerp12(0x3FFF, 0x2710, dist / 2);

    if (vol < 0x400) {
        vol = 0x400;
    }
    gSoundReq.pan = pan + randRange(0x200) - 0x100;
    gSoundReq.pitchExtra = 0;
    gSoundReq.volume = vol;
    gSoundReq.pitch = randRange(0x100) + 0x380;
    gSoundReq.sound = id;
    playSound(&gSoundReq, 0);
}

void playFarSound(s16 id, void *pos) {
    u8 unused[8];
    s16 dist = distanceXZ(pos, (Unk8002A35C *)&gCameraPos);
    s32 ang = angleXZ((Unk8002A35C *)&gCameraPos, pos);
    s16 pan = (gSinTable[((u16)gCameraRotY + ang) & 0xFFF] + 0x1000) >> 1;
    s16 vol = lerp12(0xFFF, 0x1388, dist);

    if (vol >= 0) {
        gSoundReq.pan = pan;
        gSoundReq.pitchExtra = randRange(0x800);
        gSoundReq.volume = vol;
        gSoundReq.pitch = dist / 256 + 0x400;
        gSoundReq.sound = id;
        playSound(&gSoundReq, 0);
    }
}

typedef struct {
    s16 pan;
    s16 pitchExtra;
    s16 volume;
    s16 pitch;
    s16 sound;
    s16 padA;
    u32 state;
    u8 pad10[8];
    struct Task *task;
    s32 id;
    s16 fadeTime;
    s16 fadeLevel;
    s16 fadeStep;
    s16 pad26;
    s32 callback;
} Unk80066168;

typedef struct {
    Unk8002A35C pos;
    s16 pad6;
    s16 unk8;
} Unk80066168_Obj;

extern void setVoiceVolume(s32 left, s32 right, s16 voice);

void voiceFollowTask(s16 voice) {
    Unk80066168 *p = (Unk80066168 *)&gVoices[voice];
    struct Task *t = p->task;
    s32 unused[2];
    s16 status;
    s16 vol;
    s16 l;
    s16 r;

    if (p->id != -1) {
        if (t->id != p->id) {
            p->fadeStep = 60;
            p->id = -1;
        } else {
            Unk80066168_Obj *o = (Unk80066168_Obj *)t->vals;
            s16 dist;
            s32 ang;

            if (o->unk8 != 0) {
                stopVoice(voice);
                return;
            }
            dist = distanceXZ(&o->pos, (Unk8002A35C *)&gCameraPos);
            ang = angleXZ((Unk8002A35C *)&gCameraPos, &o->pos);
            p->pan = (gSinTable[((u16)gCameraRotY + ang) & 0xFFF] + 0x1000) >> 1;
            p->volume = lerp12(0x3FFF, 0x2710, dist / 4);
        }
    }
    vol = p->volume * p->fadeLevel >> 12;
    p->fadeLevel = stepTowards(p->fadeLevel, 0, p->fadeStep * gFrameStep);
    status = SpuGetKeyStatus(1 << voice);
    if ((status == 0 || status == 3 || p->fadeLevel == 0) && p->state >= 11) {
        stopVoice(voice);
        return;
    }
    l = vol * p->pan >> 12;
    r = vol * (0x1000 - p->pan) >> 12;
    setVoiceVolume(l, r, voice);
    if (gVoiceAttr.volume.left + gVoiceAttr.volume.right == 0) {
        setVoiceVolume(1, 1, voice);
    }
    gVoiceAttr.mask = 3;
    gVoiceAttr.voice = 1 << voice;
    SpuSetVoiceAttr(&gVoiceAttr);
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
extern u8 D_800B7228;
extern u32 gKeyOnMask;

void SpuSetKey(long on_off, unsigned long voice_bit);

void initVoices(void) {
    SpuVoiceAttr attr;
    s16 i;

    gSoundOff = -1;
    gVoiceIndex = 0;
    gKeyOnMask = 0;
    D_800B7228 = 0;
    gLastSpeech = -1;
    gSpeechTimer = 0;
    i = 0x17;
    do {
        gVoices[i].state = -1;
        gVoices[i].callback = 0;
        gVoiceVols[i].left = 0;
        gVoiceVols[i].right = 0;
    } while (i--);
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
        gSpeechTimer = stepTowards(gSpeechTimer, 0, gFrameStep);
    }
}

void voiceStopWhenDone(s16 voice) {
    s16 status = SpuGetKeyStatus(1 << voice);

    if (gVoices[voice].state >= 11 && (status == 0 || status == 3)) {
        stopVoice(voice);
    }
}

typedef struct {
    s16 pan;
    s16 pitchExtra;
    s16 volume;
    s16 pitch;
    s16 sound;
    u8 padA[0x1E];
} Unk80066770;

void voiceEcho(s16 voice) {
    Unk80066770 s;
    Unk801D9DAC *e = &gVoices[voice];

    if (e->state == 8 && e->volume > 0x100) {
        s.pan = 0x1000 - e->pan;
        s.pitchExtra = e->pitchExtra;
        s.volume = e->volume >> 1;
        s.pitch = e->pitch;
        s.sound = e->sound;
        playSound((Unk8015EB3C *)&s, (s32)voiceEcho);
    } else if (e->state > 8) {
        voiceStopWhenDone(voice);
    }
}

void playHitSound(s32 vol, Unk8002A35C *pos) {
    s16 pan;
    s32 dir;
    s16 dist;

    pan = (gSinTable[((u16)gCameraRotY + angleXZ((Unk8002A35C *)&gCameraPos, pos)) & 0xFFF] + 0x1000) >> 1;
    dir = (pan < 0x800) ? 0x100 : -0x100;
    dist = distanceXZ(pos, (Unk8002A35C *)&gCameraPos);
    if (dist < 0) {
        dist = 0;
    }
    if (dist > 0x1000) {
        dist = 0x1000;
    }
    gSoundReq.pan = pan;
    gSoundReq.pitchExtra = 0;
    gSoundReq.volume = lerp12(0x3FFF, 0x400, dist / 2);
    gSoundReq.pitch = randRange(0x200) + 0x300;
    gSoundReq.sound = vol;
    gSoundReq.pitchStep = -randRange(0x10);
    gSoundReq.panStep = dir;
    gSoundReq.volumeStep = 0;
    playSound(&gSoundReq, (s32)voiceSweep);
}

void stopVoice(s16 v);
void voiceStopWhenDone(s16 v);

void voiceSweep(s16 v) {
    Unk801D9DAC *e = &gVoices[v];
    s32 n;

    gVoiceAttr.mask = 0;
    if (e->fade.d.vol != 0) {
        e->volume += e->fade.d.vol;
        if (e->volume <= 0) {
            stopVoice(v);
            return;
        }
        if (e->volume >= 0x4000) {
            e->volume = 0x3FFF;
        }
    }
    if (e->fade.any != 0) {
        e->pan += e->fade.d.pan;
        if (e->pan > 0x1000) {
            e->pan = 0x1000;
            e->fade.d.pan = 0;
        } else if (e->pan < 0) {
            e->pan = 0;
            e->fade.d.pan = 0;
        }
        setVoiceVolume((s16)((e->volume * e->pan) >> 12), (s16)((e->volume * (0x1000 - e->pan)) >> 12), v);
        gVoiceAttr.mask |= 3;
    }
    if (e->bend != 0) {
        n = (u16)e->pitch + e->bend;
        gVoiceAttr.pitch = e->pitch;
        gVoiceAttr.mask |= 0x10;
        if (n <= 0) {
            stopVoice(v);
            return;
        }
        e->pitch = n;
    }
    gVoiceAttr.voice = 1 << v;
    SpuSetVoiceAttr(&gVoiceAttr);
    voiceStopWhenDone(v);
}

extern s32 gSoundAddrs[];
typedef struct {
    s16 pan;
    s16 pitchExtra;
    s16 volume;
    s16 pitch;
    s16 sound;
    s16 padA;
    s32 state;
    s16 panStep;
    s16 volumeStep;
    s16 pitchStep;
    s16 unk16;
    s32 task;
    s32 taskId;
    s16 fadeTime;
    s16 fadeLevel;
    s16 fadeStep;
    s16 unk26;
    s32 unk28;
} Unk80066B70;

void playSound(Unk8015EB3C *e, s32 arg1) {
    Unk80066B70 *p;
    s16 found = 0;
    s16 i;
    s32 bit;
    u32 old;

    if (gSoundsLoaded == 0 || gSoundOff != 0) {
        return;
    }
    i = 23;
    do {
        gVoiceIndex = (gVoiceIndex + 1) % 24;
        if (gVoices[gVoiceIndex].callback == 0) {
            found = -1;
            break;
        }
    } while (i--);
    if (found == 0) {
        return;
    }
    SpuSetKey(0, 1 << gVoiceIndex);
    gVoiceAttr.voice = 1 << gVoiceIndex;
    gVoiceAttr.mask = 0xFF93;
    gVoiceAttr.volmode.left = gVoiceAttr.volmode.right = 1;
    setVoiceVolume((s16)((e->volume * e->pan) >> 12), (s16)((e->volume * (0x1000 - e->pan)) >> 12), i);
    if ((u16)e->sound >= 0x4D) {
        return;
    }
    gVoiceAttr.pitch = e->pitch;
    gVoiceAttr.addr = gSoundAddrs[(u16)e->sound];
    bit = 1 << gVoiceIndex;
    old = gKeyOnMask;
    gKeyOnMask = old | bit;
    gVoiceAttr.a_mode = 1;
    gVoiceAttr.s_mode = 1;
    gVoiceAttr.r_mode = 3;
    gVoiceAttr.ar = 0x20;
    gVoiceAttr.dr = 0;
    gVoiceAttr.sr = 0;
    gVoiceAttr.rr = 2;
    gVoiceAttr.sl = 15;
    gVoiceAttr.voice = bit;
    SpuSetVoiceAttr(&gVoiceAttr);
    if (arg1 == 0) {
        gVoices[gVoiceIndex].callback = 0;
    } else {
        p = (Unk80066B70 *)&gVoices[gVoiceIndex];
        p->pan = e->pan;
        p->pitchExtra = e->pitchExtra;
        p->volume = e->volume;
        p->pitch = e->pitch;
        p->sound = e->sound;
        p->panStep = e->panStep;
        p->volumeStep = e->volumeStep;
        p->pitchStep = e->pitchStep;
        p->state = 0;
        p->task = (s32)e->task;
        p->taskId = e->id;
        p->fadeTime = e->fadeTime;
        p->fadeLevel = 0x1000;
        p->fadeStep = e->fadeStep;
        gVoices[gVoiceIndex].callback = arg1;
    }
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

void initSound(void) {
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
    SpuReserveReverbWorkArea(0);
    r.mode = 5;
    r.mask = 0x1F;
    SpuSetReverbModeParam(&r);
    r.depth.left = 4000;
    r.depth.right = 4000;
    r.mask = 6;
    SpuSetReverb(0);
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

extern char D_800889B8[];
extern s32 gSoundAddrs[];

s32 loadSounds(s32 base, Unk8006704C *bank) {
    s32 count = bank->count;
    Unk8006704C_Entry *e = bank->entries;
    u8 *data = (u8 *)(e + count);
    s32 addr = SpuMalloc(bank->size);
    s32 i;

    if (addr == -1) {
        printf(D_800889B8);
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
    gSoundReq.sound = 0x4C;
    playSound(&gSoundReq, 0);
}

void playMenuSelectSound(void) {
    gSoundReq.pan = 0x800;
    gSoundReq.pitchExtra = 0;
    gSoundReq.volume = 0x3000;
    gSoundReq.pitch = 0x400;
    gSoundReq.sound = randRange(8) + 0x42;
    playSound(&gSoundReq, 0);
}

INCLUDE_DATA("asm/dh2/nonmatchings/engine/sound", gLevelSpeech);
