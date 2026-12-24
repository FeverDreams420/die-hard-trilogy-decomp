#ifndef DH1_ENGINE_SOUND_H
#define DH1_ENGINE_SOUND_H

/* Sound effects and voices (src/dh1/engine/sound.c). */

#include "common.h"
#include "psyq/libgte.h"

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
