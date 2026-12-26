#ifndef DH3_ENGINE_SOUND_H
#define DH3_ENGINE_SOUND_H

/* Sound effects and SPU voices (src/dh3/engine/sound.c). */

#include "common.h"
#include "psyq/libgte.h"

void setVoiceVolume(s32 left, s32 right, s16 voice);
void muteAllVoices(void);
void restoreVoiceVolumes(void);
void func_80067210(void);
void func_8006723C(void);
void func_800672BC(void);
void func_8006738C(void);
void playCrashSound(void *p, s16 arg);
void func_80067630(void);
void func_8006772C(void);
void voiceFadeOut(s16 voice);
void func_80067F3C(void);
void playSoundAtPos(s16 id, void *pos);
void func_800683FC(s16 id, void *pos);
void func_80068500(s32 a);
void playSoundPanned(s16 arg0, s16 arg1, s16 arg2);
void playSoundCentered(s16 arg0);
void func_800686A0(s16 id, VECTOR *pos, s16 arg2);
void func_800689B0(void);
void func_80068B48(void);
void stopVoice(s16);
void initVoices(void);
void func_80068DCC(void);
void updateVoices(void);
s32 playSound();
void func_800695DC(void);
void playMenuMoveSound(void);
void playMenuSelectSound(void);

#endif /* DH3_ENGINE_SOUND_H */
