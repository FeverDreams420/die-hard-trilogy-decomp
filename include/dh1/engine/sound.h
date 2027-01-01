#ifndef DH1_ENGINE_SOUND_H
#define DH1_ENGINE_SOUND_H

/* Sound effects and voices (src/dh1/engine/sound.c). */

#include "common.h"
#include "psyq/libgte.h"

typedef struct {
    u16 endTime;
    short priority;
    short sound;
    u16 id;
    short left;
    short right;
} VoiceState;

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

typedef struct {
    u8 id;
    u8 pad1;
    short left;
    short right;
    char pad6[6];
} VoiceVol;

extern u16 gSoundPriorities[];
extern u16 gSoundClock;
extern char gSpuMallocTable[];
extern VoiceState gVoices[];
extern SoundSlot gSounds[];
extern VoiceVol gVoiceVols[];

u16 tickSoundClock(void);
void initVoices(void);
s32 playSound(s32 *params);
void setMasterVolume(int volume, int pan);
void muteAllVoices(void);
void restoreVoiceVolumes();
void setCdVolume(s32 a, s32 b);
int setVoiceVolume(int id, int volume, int pan);
int setVoicePitch(int handle, short pitch);
int stopVoice(int handle);
s32 loadSounds(s32, void *);
void freeSounds(s32 addr);
void initSound(void);
void stopAllVoices(void);
s16 getSoundPan(SVECTOR *pos);
s16 getSoundVolume(SVECTOR *pos, s32 volume);

#endif /* DH1_ENGINE_SOUND_H */
