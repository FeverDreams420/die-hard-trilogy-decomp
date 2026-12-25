#include "common.h"
#include "psyq/libgte.h"
#include "psyq/libspu.h"
#include "dh1/vec.h"
#include "dh1/actor/boss.h"
#include "dh1/engine/sound.h"
#include "dh1/gfx/gte.h"
#include "dh1/gfx/model.h"
#include "dh1/level/floor_intro.h"
#include "dh1/ui/menu.h"
#include "dh1/ui/radar.h"

extern u16 gSoundPriorities[];
extern u16 gSoundClock;
extern char gSpuMallocTable[];

u16 gSoundPriorities[64] = {
    0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0,
    5, 5, 5, 5, 20, 19, 18, 1, 1, 5, 20, 4, 4, 4, 5, 0,
    0, 0, 0, 10, 10, 10, 10, 0, 10, 10, 10, 10, 10, 10, 10, 10,
    10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 50, 0,
};

u16 gNextVoiceId = 0;

u16 tickSoundClock(void) {
    gSoundClock++;
    return gSoundClock;
}

typedef struct {
    u16 endTime;
    short priority;
    short sound;
    u16 id;
    short left;
    short right;
} VoiceState;
extern VoiceState gVoices[];

void initVoices(void) {
    VoiceState *v = gVoices;
    s32 i;

    for (i = 0; i < 24; v++, i++) {
        v->endTime = 0;
        v->priority = 0;
        v->id = 0;
    }
    gSoundClock = 0;
}

typedef struct {
    s32 addr;
    u16 priority;
    u16 length;
    u16 volume;
    u16 pitch;
    u16 flags;
    u8 voice;
    u8 padF;
    u16 aMode;
    u16 sMode;
    u16 rMode;
    u16 ar;
    u16 dr;
    u16 sr;
    u16 rr;
    u16 sl;
} SoundSlot;
extern SoundSlot gSounds[];

s32 playSound(s32 *params) {
    SpuVoiceAttr attr;
    SoundSlot *s;
    VoiceState *v;
    s32 i;
    s32 voice;
    u16 best;
    s32 vol, pan, pitch, d;
    s32 off;
    s16 end;

    if (gSaveData->mono != 0) {
        params[2] = 0;
    }
    s = &gSounds[params[0]];
    if ((u16)gSoundClock > 0x7FFF) {
        gSoundClock += 0x8000;
        v = gVoices;
        for (i = 0; i < 24; i++) {
            if ((u16)v->endTime > 0x7FFF) {
                if ((u16)v->endTime != 0xFFFF) {
                    v->endTime += 0x8000;
                }
            } else {
                if (v->endTime == 0) {
                    voice = i;
                }
                v->endTime = 0;
            }
        }
    }
    if ((s->flags & 1) && (u16)gVoices[s->voice].sound == params[0]) {
        voice = -1;
        if ((u16)gVoices[s->voice].endTime <= (u16)gSoundClock) {
            voice = s->voice;
        }
    } else {
        best = s->priority;
        voice = -1;
        for (v = gVoices, i = 0; i < 24; i++, v++) {
            if ((u16)v->endTime <= (u16)gSoundClock) {
                break;
            }
            if ((u16)v->endTime == 0xFFFF) {
                d = SpuGetKeyStatus(1 << i);
                if (d == 3 || d == 0) {
                    break;
                }
            }
            if ((u16)v->priority < best) {
                best = v->priority;
                voice = i;
            }
        }
        if (i < 24) {
            voice = i;
        }
    }
    if (voice != -1) {
        s->voice = voice;
        vol = params[1];
        pan = params[2];
        v = &gVoices[voice];
        if (vol == -1) {
            vol = s->volume;
        }
        vol = lerp12(0, vol, gSaveData->soundVolume);
        pitch = params[3];
        if (pitch == -1) {
            pitch = s->pitch;
        }
        if (s->flags & 4) {
            v->endTime = -1;
        } else if (s->flags & 2) {
            v->endTime = s->length + gSoundClock;
        } else {
            end = gSoundClock + (s->length << 12) / pitch;
            v->endTime = end;
            if (params[5] != 0) {
                v->endTime = end + 0x3C;
            }
        }
        v->priority = s->priority;
        v->sound = params[0];
        v->id = gNextVoiceId;
        gNextVoiceId++;
        SpuSetKey(0, 1 << voice);
        vol >>= 1;
        attr.mask = 0xFF93;
        off = lerp12(0, vol, pan < 0 ? -pan : pan);
        attr.volume.left = vol;
        attr.volume.right = vol;
        if (pan < 0) {
            attr.volume.left += off;
            attr.volume.right -= off;
        } else {
            attr.volume.left -= off;
            attr.volume.right += off;
        }
        attr.voice = 1 << voice;
        attr.addr = s->addr;
        if (s->flags & 4) {
            attr.loop_addr = s->addr;
            attr.mask |= 0x10000;
        }
        attr.pitch = pitch;
        attr.a_mode = 1;
        attr.s_mode = 1;
        attr.r_mode = 3;
        attr.ar = 0x20;
        attr.dr = 0;
        attr.sr = 0;
        attr.rr = 2;
        attr.sl = 0xF;
        SpuSetKeyOnWithAttr(&attr);
        v->left = attr.volume.left;
        v->right = attr.volume.right;
        if (params[4] != 0) {
            SpuSetReverbVoice(1, 1 << voice);
        } else {
            SpuSetReverbVoice(0, 1 << voice);
        }
        return voice | (v->id << 8);
    }
    return -1;
}

void setMasterVolume(int volume, int pan) {
    SpuCommonAttr attr;

    if (gSaveData->mono != 0) {
        pan = 0;
    }
    attr.mask = SPU_COMMON_MVOLL | SPU_COMMON_MVOLR;
    attr.mvol.left = volume - ((volume * pan) >> 14);
    attr.mvol.right = volume + ((volume * pan) >> 14);
    SpuSetCommonAttr(&attr);
}

void muteAllVoices(void) {
    SpuVoiceAttr attr;

    attr.mask = SPU_VOICE_VOLL | SPU_VOICE_VOLR;
    attr.voice = 0xFFFFFF;
    attr.volume.left = 0;
    attr.volume.right = 0;
    SpuSetVoiceAttr(&attr);
}

typedef struct {
    u8 id;
    u8 pad1;
    short left;
    short right;
    char pad6[6];
} VoiceVol;
extern VoiceVol gVoiceVols[];

void restoreVoiceVolumes() {
    SpuVoiceAttr attr;
    int i;

    for (i = 0; i < 24; i++) {
        attr.mask = SPU_VOICE_VOLL | SPU_VOICE_VOLR;
        attr.volume.left = gVoiceVols[i].left;
        attr.volume.right = gVoiceVols[i].right;
        attr.voice = 1 << i;
        SpuSetVoiceAttr(&attr);
    }
}

void setCdVolume(s32 vol, s32 pan) {
    SpuCommonAttr attr;
    s32 d = (vol * pan) >> 14;

    attr.mask = 0xC0;
    attr.cd.volume.left = vol - d;
    attr.cd.volume.right = vol + d;
    SpuSetCommonAttr(&attr);
}

int setVoiceVolume(int id, int volume, int pan) {
    SpuVoiceAttr attr;
    int voice;
    int d;

    if (gSaveData->mono != 0) {
        pan = 0;
    }
    volume = lerp12(0, volume, gSaveData->soundVolume);
    voice = id & 0xFF;
    if (gVoiceVols[voice].id == ((id >> 8) & 0xFF)) {
        attr.mask = SPU_VOICE_VOLL | SPU_VOICE_VOLR;
        volume >>= 1;
        d = lerp12(0, volume, ABS(pan));
        attr.volume.left = volume;
        attr.volume.right = volume;
        if (pan < 0) {
            attr.volume.left = d + volume;
            attr.volume.right = volume - d;
        } else {
            attr.volume.left = volume - d;
            attr.volume.right = d + volume;
        }
        attr.voice = 1 << voice;
        SpuSetVoiceAttr(&attr);
        gVoiceVols[voice].left = attr.volume.left;
        gVoiceVols[voice].right = attr.volume.right;
        return 0;
    }
    return -1;
}

int setVoicePitch(int handle, short pitch) {
    SpuVoiceAttr attr;
    int voice = handle & 0xFF;

    if (gVoiceVols[voice].id == ((handle >> 8) & 0xFF)) {
        attr.mask = SPU_VOICE_PITCH;
        attr.pitch = pitch;
        attr.voice = 1 << voice;
        SpuSetVoiceAttr(&attr);
        return 0;
    }
    return -1;
}

int setVoiceNote(int handle, short note) {
    SpuVoiceAttr attr;
    int voice = handle & 0xFF;

    if (gVoiceVols[voice].id == ((handle >> 8) & 0xFF)) {
        attr.mask = SPU_VOICE_NOTE;
        attr.note = note;
        attr.voice = 1 << voice;
        SpuSetVoiceAttr(&attr);
        return 0;
    }
    return -1;
}

extern void SpuSetKey(long on_off, unsigned long voice_bit);

int stopVoice(int handle) {
    int voice = handle & 0xFF;

    if ((gVoices[voice].id & 0xFF) == ((handle >> 8) & 0xFF)) {
        SpuSetKey(0, 1 << voice);
        gVoices[voice].priority = 0;
        gVoices[voice].endTime = gSoundClock;
        setVoiceVolume(handle, 0, 0);
        return 0;
    }
    return -1;
}

int enableVoiceReverb(s32 voice) {
    s32 ch = voice & 0xFF;

    if (gVoiceVols[ch].id != ((voice >> 8) & 0xFF)) {
        return -1;
    }
    SpuSetReverbVoice(1, 1 << ch);
    return 0;
}

extern long SpuSetReverbVoice(long on_off, unsigned long voice_bit);

int disableVoiceReverb(int handle) {
    int voice = handle & 0xFF;

    if ((gVoices[voice].id & 0xFF) == ((handle >> 8) & 0xFF)) {
        SpuSetReverbVoice(0, 1 << voice);
        gVoices[voice].endTime = gSoundClock;
        return 0;
    }
    return -1;
}

int getVoice(int handle) {
    int voice = handle & 0xFF;

    if (gVoiceVols[voice].id == ((handle >> 8) & 0xFF)) {
        return voice;
    }
    return -1;
}

/* One sound of a bank file. */
typedef struct {
    s32 unk0; /* never read */
    s32 length;
    s32 offset;
    s32 flags;
    s32 volume;
    s32 pitch;
    s32 ar;
    s32 aMode;
    s32 dr;
    s32 sr;
    s32 sMode;
    s32 sl;
    s32 rr;
    s32 rMode;
} SoundEntry;

typedef struct {
    s32 count;
    s32 size;
    SoundEntry entries[1];
} SoundBank;

s32 loadSounds(s32 slot, void *file) {
    SoundBank *bank = file;
    s32 count = bank->count;
    SoundEntry *e = bank->entries;
    u8 *data = (u8 *)(e + count);
    s32 addr;
    s32 i;

    addr = SpuMalloc(bank->size);
    if (addr != -1) {
        SpuSetTransferStartAddr(addr);
        SpuRead(data, bank->size);
        for (i = 0; i < count; e++, slot++, i++) {
            gSounds[slot].addr = addr + e->offset;
            gSounds[slot].priority = gSoundPriorities[i];
            gSounds[slot].length = e->length;
            gSounds[slot].volume = e->volume;
            gSounds[slot].pitch = e->pitch;
            gSounds[slot].flags = e->flags;
            gSounds[slot].voice = 0;
            gSounds[slot].ar = e->ar;
            gSounds[slot].dr = e->dr;
            gSounds[slot].sr = e->sr;
            gSounds[slot].sl = e->sl;
            gSounds[slot].rr = e->rr;
            if (e->aMode == 0) {
                gSounds[slot].aMode = 1;
            } else {
                gSounds[slot].aMode = e->aMode;
            }
            if (e->sMode == 0) {
                gSounds[slot].sMode = 1;
            } else {
                gSounds[slot].sMode = e->sMode;
            }
            if (e->rMode == 0) {
                gSounds[slot].rMode = 3;
            } else {
                gSounds[slot].rMode = e->rMode;
            }
        }
    }
    return addr;
}

void freeSounds(s32 addr) {
    SpuFree(addr);
}

void initSound(void) {
    SpuVoiceAttr voice;
    SpuCommonAttr common;
    SpuReverbAttr reverb;

    SsUtReverbOff();
    SpuStart();
    SpuInitMalloc(16, gSpuMallocTable);
    SpuSetTransferMode(SPU_TRANSFER_BY_DMA);

    common.mask = SPU_COMMON_MVOLL | SPU_COMMON_MVOLR | SPU_COMMON_CDVOLL | SPU_COMMON_CDVOLR |
                  SPU_COMMON_CDREV | SPU_COMMON_CDMIX;
    common.mvol.left = 0x3FFF;
    common.mvol.right = 0x3FFF;
    common.cd.volume.left = 0x3FFF;
    common.cd.volume.right = 0x3FFF;
    common.cd.reverb = SPU_OFF;
    common.cd.mix = SPU_ON;
    SpuSetCommonAttr(&common);

    SpuReserveReverbWorkArea(SPU_ON);
    reverb.mask = SPU_REV_MODE | SPU_REV_DEPTHL | SPU_REV_DEPTHR | SPU_REV_DELAYTIME | SPU_REV_FEEDBACK;
    reverb.mode = SPU_REV_MODE_OFF;
    SpuSetReverbModeParam(&reverb);
    SpuSetReverb(SPU_ON);

    voice.mask = SPU_VOICE_VOLL | SPU_VOICE_VOLR | SPU_VOICE_PITCH | SPU_VOICE_WDSA | SPU_VOICE_ADSR_AMODE |
                 SPU_VOICE_ADSR_SMODE | SPU_VOICE_ADSR_RMODE | SPU_VOICE_ADSR_AR | SPU_VOICE_ADSR_DR |
                 SPU_VOICE_ADSR_SR | SPU_VOICE_ADSR_RR | SPU_VOICE_ADSR_SL;
    voice.voice = SPU_ALLCH;
    voice.volume.left = 0x3FFF;
    voice.volume.right = 0x3FFF;
    voice.pitch = 0x1000;
    voice.a_mode = SPU_VOICE_LINEARIncN;
    voice.s_mode = SPU_VOICE_LINEARIncN;
    voice.r_mode = SPU_VOICE_LINEARDecN;
    voice.ar = 0;
    voice.dr = 0;
    voice.sr = 0;
    voice.rr = 0;
    voice.sl = 0xF;
    SpuSetVoiceAttr(&voice);
}

void stopAllVoices(void) {
    VoiceState *v;
    short i;
    short j;

    gSoundClock = 0;
    v = gVoices;
    for (i = 0; i < 24; i++) {
        for (j = 0; j < 24; j++) {
            stopVoice((v->id << 8) | j);
        }
        v->endTime = 0;
        v->priority = 0;
        v->id = 0;
        v++;
    }
}

s16 getSoundPan(SVECTOR *pos) {
    s16 ang = angleXZ((SVECTOR *)pos, (SVECTOR *)gCameraTask->vals) - gCameraRot.vy;
    s16 d = ang << 20 >> 20;
    s16 r = d;
    s32 ad = ABS(d);
    s32 over = ad - 0x400;

    if (d > 0x400) {
        r = 0x400 - over;
    } else if (d < -0x400) {
        r = ad - 0x800;
    }
    return r;
}

s16 getSoundVolume(SVECTOR *pos, s32 volume) {
    s32 d = distanceXZ((SVECTOR *)pos, (SVECTOR *)gCameraTask->vals) >> 1;

    if (d > 0x1000) {
        d = 0x1000;
    }
    return lerp12((s16)volume, 0, d);
}
