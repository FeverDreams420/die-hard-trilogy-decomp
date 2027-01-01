#ifndef DH3_ENGINE_SOUND_H
#define DH3_ENGINE_SOUND_H

/* Sound effects and SPU voices (src/dh3/engine/sound.c). */

#include "common.h"
#include "psyq/libgte.h"
#include "psyq/libspu.h"

extern SpuVolume gVoiceVols[];
extern s16 gLastCrashSound;
extern s16 gSoundPan;
extern s16 gEnginePitchScales[];
extern s16 gEnginePitchBases[];
extern s16 gGearSoundVolume;
extern s16 gGearTimer;
extern s16 gEngineStartRevs[];
extern s16 gEngineRevs[];
extern s16 gGearTimes[][4];
extern s16 gEngineRevSpeeds[][4];
extern s16 gCarEngineKinds[];
extern s16 gSoundVol;
extern s32 gSoundAddrs[];
extern s16 gLastSpeechRight;
extern u32 gKeyOnMask;
extern s16 gLastSpeechLeft;
extern s16 gVoiceIndex;
extern u8 gSpeechTimer;
extern u8 gVoiceLoop;
extern char gSpuMallocTable[];

void setVoiceVolume(s32 left, s32 right, s16 voice);
void muteAllVoices(void);
void restoreVoiceVolumes(void);
void playBombSpeech(void);
void playHitSpeech(void);
void queueHitSpeech(void);
void idleVoice(void);
void playCrashSound(void *p, s16 arg);
void playGearSound(void);
void startSkidSound(void);
void voiceFadeOut(s16 voice);
void startEngineSounds(void);
void playSoundAtPos(s16 id, void *pos);
void playSoundFromVaried(s16 id, void *pos);
void playSoundWide(s32 a);
void playSoundPanned(s16 arg0, s16 arg1, s16 arg2);
void playSoundCentered(s16 arg0);
void playFadingSoundFrom(s16 id, VECTOR *pos, s16 arg2);
void initSpeechRight(void);
void initSpeechLeft(void);
void stopVoice(s16);
void initVoices(void);
void flushKeyOns(void);
void updateVoices(void);
s32 playSound();
void initSpu(void);
void playMenuMoveSound(void);
void playMenuSelectSound(void);

#endif /* DH3_ENGINE_SOUND_H */
