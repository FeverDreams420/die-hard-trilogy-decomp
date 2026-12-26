#ifndef DH2_ENGINE_SOUND_H
#define DH2_ENGINE_SOUND_H

/* Sound effects and SPU voices (src/dh2/engine/sound.c). */

#include "common.h"
#include "dh2/game_types.h"
#include "dh2/vec.h"

void muteAllVoices(void);
void restoreVoiceVolumes(void);
void playSoundPanned(s16 arg0, s16 arg1, s16 arg2);
void playSoundCentered(s16 arg0);
void delayedSpeechTask(void);
void delayedSoundTask(void);
void playGlassSound(Unk8002A35C *pos);
void playSweepSound(s16 id);
void playActorSound(s16 id, struct Task *task);
void playSoundStereo(s16 arg);
void playSpeech(s16 arg);
void playSoundAtPos(s16 id, void *pos);
void playImpactSound(s16 id, void *pos);
void voiceFollowTask(s16 voice);
void initVoices(void);
void flushKeyOns(void);
void updateVoices(void);
void playHitSound();
void voiceSweep(s16 v);
void playSound(Unk8015EB3C *arg0, s32 arg1);
void setCdVolume(s32 vol, s32 pan);
void initSound(void);
s32 loadSounds();
void playMenuMoveSound(void);
void playMenuSelectSound(void);

#endif /* DH2_ENGINE_SOUND_H */
