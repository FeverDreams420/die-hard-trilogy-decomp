#ifndef DH3_ENGINE_CD_AUDIO_H
#define DH3_ENGINE_CD_AUDIO_H

/* CD audio (src/dh3/engine/cd_audio.c). */

#include "common.h"

extern s32 gLevelLoadBuf[];
extern s32 gCdTrackEnd;
extern u8 gCdPos[];

void loadLevelTask(void);
extern void stopCdAudio(void);
extern void resumeCdAudio(void);

#endif /* DH3_ENGINE_CD_AUDIO_H */
