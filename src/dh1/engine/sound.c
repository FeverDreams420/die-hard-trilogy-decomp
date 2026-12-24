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

extern u16 D_80080DB0[];
extern u16 D_800A33DC;
extern char D_801F97D4[];

INCLUDE_DATA("asm/dh1/nonmatchings/engine/sound", D_80080DB0);

u16 D_800A2AE0 = 0;

u16 func_8004FB10(void) {
    D_800A33DC++;
    return D_800A33DC;
}

typedef struct {
    u16 endTime;
    short priority;
    short sound;
    u16 id;
    short left;
    short right;
} VoiceState;
extern VoiceState D_801C1F14[];

void func_8004FB38(void) {
    VoiceState *v = D_801C1F14;
    s32 i;

    for (i = 0; i < 24; v++, i++) {
        v->endTime = 0;
        v->priority = 0;
        v->id = 0;
    }
    D_800A33DC = 0;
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
extern SoundSlot D_801F985C[];

s32 func_8004FB78(s32 *params) {
    SpuVoiceAttr attr;
    SoundSlot *s;
    VoiceState *v;
    s32 i;
    s32 voice;
    u16 best;
    s32 vol, pan, pitch, d;
    s32 off;
    s16 end;

    if (D_800A350C->mono != 0) {
        params[2] = 0;
    }
    s = &D_801F985C[params[0]];
    if ((u16)D_800A33DC > 0x7FFF) {
        D_800A33DC += 0x8000;
        v = D_801C1F14;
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
    if ((s->flags & 1) && (u16)D_801C1F14[s->voice].sound == params[0]) {
        voice = -1;
        if ((u16)D_801C1F14[s->voice].endTime <= (u16)D_800A33DC) {
            voice = s->voice;
        }
    } else {
        best = s->priority;
        voice = -1;
        for (v = D_801C1F14, i = 0; i < 24; i++, v++) {
            if ((u16)v->endTime <= (u16)D_800A33DC) {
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
        v = &D_801C1F14[voice];
        if (vol == -1) {
            vol = s->volume;
        }
        vol = lerp12(0, vol, D_800A350C->soundVolume);
        pitch = params[3];
        if (pitch == -1) {
            pitch = s->pitch;
        }
        if (s->flags & 4) {
            v->endTime = -1;
        } else if (s->flags & 2) {
            v->endTime = s->length + D_800A33DC;
        } else {
            end = D_800A33DC + (s->length << 12) / pitch;
            v->endTime = end;
            if (params[5] != 0) {
                v->endTime = end + 0x3C;
            }
        }
        v->priority = s->priority;
        v->sound = params[0];
        v->id = D_800A2AE0;
        D_800A2AE0++;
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

    if (D_800A350C->mono != 0) {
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
extern VoiceVol D_801C1F1A[];

void restoreVoiceVolumes() {
    SpuVoiceAttr attr;
    int i;

    for (i = 0; i < 24; i++) {
        attr.mask = SPU_VOICE_VOLL | SPU_VOICE_VOLR;
        attr.volume.left = D_801C1F1A[i].left;
        attr.volume.right = D_801C1F1A[i].right;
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

int func_80050158(int id, int volume, int pan) {
    SpuVoiceAttr attr;
    int voice;
    int d;

    if (D_800A350C->mono != 0) {
        pan = 0;
    }
    volume = lerp12(0, volume, D_800A350C->soundVolume);
    voice = id & 0xFF;
    if (D_801C1F1A[voice].id == ((id >> 8) & 0xFF)) {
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
        D_801C1F1A[voice].left = attr.volume.left;
        D_801C1F1A[voice].right = attr.volume.right;
        return 0;
    }
    return -1;
}

int setVoicePitch(int handle, short pitch) {
    SpuVoiceAttr attr;
    int voice = handle & 0xFF;

    if (D_801C1F1A[voice].id == ((handle >> 8) & 0xFF)) {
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

    if (D_801C1F1A[voice].id == ((handle >> 8) & 0xFF)) {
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

    if ((D_801C1F14[voice].id & 0xFF) == ((handle >> 8) & 0xFF)) {
        SpuSetKey(0, 1 << voice);
        D_801C1F14[voice].priority = 0;
        D_801C1F14[voice].endTime = D_800A33DC;
        func_80050158(handle, 0, 0);
        return 0;
    }
    return -1;
}

int enableVoiceReverb(s32 voice) {
    s32 ch = voice & 0xFF;

    if (D_801C1F1A[ch].id != ((voice >> 8) & 0xFF)) {
        return -1;
    }
    SpuSetReverbVoice(1, 1 << ch);
    return 0;
}

extern long SpuSetReverbVoice(long on_off, unsigned long voice_bit);

int disableVoiceReverb(int handle) {
    int voice = handle & 0xFF;

    if ((D_801C1F14[voice].id & 0xFF) == ((handle >> 8) & 0xFF)) {
        SpuSetReverbVoice(0, 1 << voice);
        D_801C1F14[voice].endTime = D_800A33DC;
        return 0;
    }
    return -1;
}

int func_800504B8(int handle) {
    int voice = handle & 0xFF;

    if (D_801C1F1A[voice].id == ((handle >> 8) & 0xFF)) {
        return voice;
    }
    return -1;
}

/* One sound of a bank file. */
typedef struct {
    s32 unk0; /* only written */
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

s32 func_800504F0(s32 slot, void *arg1) {
    SoundBank *bank = arg1;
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
            D_801F985C[slot].addr = addr + e->offset;
            D_801F985C[slot].priority = D_80080DB0[i];
            D_801F985C[slot].length = e->length;
            D_801F985C[slot].volume = e->volume;
            D_801F985C[slot].pitch = e->pitch;
            D_801F985C[slot].flags = e->flags;
            D_801F985C[slot].voice = 0;
            D_801F985C[slot].ar = e->ar;
            D_801F985C[slot].dr = e->dr;
            D_801F985C[slot].sr = e->sr;
            D_801F985C[slot].sl = e->sl;
            D_801F985C[slot].rr = e->rr;
            if (e->aMode == 0) {
                D_801F985C[slot].aMode = 1;
            } else {
                D_801F985C[slot].aMode = e->aMode;
            }
            if (e->sMode == 0) {
                D_801F985C[slot].sMode = 1;
            } else {
                D_801F985C[slot].sMode = e->sMode;
            }
            if (e->rMode == 0) {
                D_801F985C[slot].rMode = 3;
            } else {
                D_801F985C[slot].rMode = e->rMode;
            }
        }
    }
    return addr;
}

void func_80050738(s32 arg0) {
    SpuFree(arg0);
}

void func_80050758(void) {
    SpuVoiceAttr voice;
    SpuCommonAttr common;
    SpuReverbAttr reverb;

    SsUtReverbOff();
    SpuStart();
    SpuInitMalloc(16, D_801F97D4);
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

void func_80050844(void) {
    VoiceState *v;
    short i;
    short j;

    D_800A33DC = 0;
    v = D_801C1F14;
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

s16 func_800508F0(SVECTOR *pos) {
    s16 ang = angleXZ((SVECTOR *)pos, (SVECTOR *)D_801F7D44->vals) - gCameraRot.vy;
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

s16 func_80050974(SVECTOR *pos, s32 arg1) {
    s32 d = distanceXZ((SVECTOR *)pos, (SVECTOR *)D_801F7D44->vals) >> 1;

    if (d > 0x1000) {
        d = 0x1000;
    }
    return lerp12((s16)arg1, 0, d);
}
