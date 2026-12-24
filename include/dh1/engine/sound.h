#ifndef DH1_ENGINE_SOUND_H
#define DH1_ENGINE_SOUND_H

/* Sound effects and voices (src/dh1/engine/sound.c). */

#include "common.h"
#include "psyq/libgte.h"

u16 func_8004FB10(void);
void func_8004FB38(void);
s32 func_8004FB78(s32 *params);
void setMasterVolume(int volume, int pan);
void muteAllVoices(void);
void restoreVoiceVolumes();
void setCdVolume(s32 a, s32 b);
int func_80050158(int id, int volume, int pan);
int setVoicePitch(int handle, short pitch);
int stopVoice(int handle);
s32 func_800504F0(s32, void *);
void func_80050738(s32 arg0);
void func_80050758(void);
void func_80050844(void);
s16 func_800508F0(SVECTOR *pos);
s16 func_80050974(SVECTOR *pos, s32 arg1);

#endif /* DH1_ENGINE_SOUND_H */
