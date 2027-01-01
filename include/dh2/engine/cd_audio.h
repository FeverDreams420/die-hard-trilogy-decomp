#ifndef DH2_ENGINE_CD_AUDIO_H
#define DH2_ENGINE_CD_AUDIO_H

/* CD audio (src/dh2/engine/cd_audio.c). */

#include "common.h"

extern s32 gLevelLoadBuf[];
extern s32 gCdTrackEnd;

void loadLevelTask(void);
void updateCdAudio(void);
s32 playCdTrack(s16 track);
extern void stopCdAudio(void);
void resumeCdAudio(void);
void playLevelMusic(void);

#endif /* DH2_ENGINE_CD_AUDIO_H */
