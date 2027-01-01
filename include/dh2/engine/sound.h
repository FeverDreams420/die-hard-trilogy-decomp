#ifndef DH2_ENGINE_SOUND_H
#define DH2_ENGINE_SOUND_H

/* Sound effects and SPU voices (src/dh2/engine/sound.c). */

#include "common.h"
#include "dh2/game_types.h"
#include "dh2/vec.h"
#include "psyq/libspu.h"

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
} VoiceState;

extern SpuVoiceAttr gVoiceAttr;
extern SpuVolume gVoiceVols[];
extern VoiceState gVoices[];
extern s16 gLevelSpeech[][10];
extern s16 gSpeechLocked;
extern s16 gSpeechTimer;
extern s16 gLastSpeech;
extern s16 gVoiceIndex;
extern u8 gUnusedVoiceInit;
extern u32 gKeyOnMask;
extern u8 gVoiceLoop;
extern s32 gSoundAddrs[];
extern char gSpuMallocTable[];

void muteAllVoices(void);
void restoreVoiceVolumes(void);
void playSoundPanned(s16 arg0, s16 arg1, s16 arg2);
void playSoundCentered(s16 arg0);
void delayedSpeechTask(void);
void delayedSoundTask(void);
void playGlassSound(Point3 *pos);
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
void playSound(SoundRequest *arg0, s32 arg1);
void setCdVolume(s32 vol, s32 pan);
void initSound(void);
s32 loadSounds();
void playMenuMoveSound(void);
void playMenuSelectSound(void);
void setVoiceVolume(s32 left, s32 right, s16 voice);

#endif /* DH2_ENGINE_SOUND_H */
