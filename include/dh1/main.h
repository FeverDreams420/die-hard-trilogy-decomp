#ifndef DH1_MAIN_H
#define DH1_MAIN_H

/* Start-up, main loop, frame, pads and CD audio (src/dh1/main.c). */

#include "common.h"
#include "task.h"
#include "dh1/prim.h"
#include "dh1/state.h"
#include "dh1/vec.h"

extern s16 gFrameIndex;
extern volatile u16 gPadPrev[];
extern FrameBuffer gFrameBuffers[2];
extern volatile u16 gPadHeld[];
extern LevelInfo gLevelInfo[];
extern s16 gHostagesSeen;
/* gUnused*: written, never read. */
extern s16 gUnusedInit1;
extern s16 gHostagesFreed;
extern volatile u16 gPadConnected[];
extern s16 gLoadDone;
extern u16 gTaskBarPos;
extern s32 gLevelObjectIndex;
extern s16 gLevelUsed;
extern s16 gTaskArgs[3];
extern s16 gLevel;
extern s32 gFrameCount;
extern s16 gNoCharacterFog;
extern volatile u16 gPadPressedBuf[];
extern s16 gNewGame;
extern s16 gGameComplete;
extern volatile u16 gPadReleasedBuf[];
extern PackedFT4 *gNextRawFT4;
extern volatile s32 gVblankCount;
extern u8 *gBuildingModel;
extern s16 gScreenWidth;
extern s16 gUnusedPause;
extern s16 gScreenHeight;
extern s16 gLoadedLevel;
extern s16 gUnusedInit0;
extern s16 gUnusedInit2;
extern s16 gFloorFailed;
extern s16 gLoadProgress;
extern SVECTOR *gAimTarget;
extern u32 gOt0[];
extern u32 gOt1[];
extern s16 gWobble[];
extern s16 gSpawnerOn;
extern s16 gObjectsOn;
extern s16 gSoundTestPitch;
extern s16 gFrameStep;
extern struct {
    s16 count[3];
    s16 size[3];
    s16 total;
    s16 unk8; /* only set to 5; 32 in DH2 */
    s32 left;
} gPoolInfo;
extern void *gMainTask;
extern struct Task *gPauseTask;
extern s32 gMaxPrimBytes;
extern s32 gUnusedVblank;
extern s16 gCdNextTrack;
extern u32 gCdTrackEnd;
extern long gVblankEvent;
extern s16 gCdTrack;
extern s32 gCommonSoundMem;
extern u8 *gPadBuffers[];
extern s16 gUnusedFrame;
extern s16 gMaxShadedFT4s;
extern s16 gMaxRawFT4s;
extern s16 gCdTrackCount;
extern s16 gCdAudioState;
extern s16 gUnusedStart;
extern struct Task gTasks[];
extern s32 gLastTaskNext;
extern u8 gLevelBuffer[];
extern s16 gLevelSelectOn[];
extern s16 gWobbleSpeed[];
extern u8 gTaskMem[];
extern u8 gCdToc[][4];
extern u8 gPrimBuf0[];
extern u8 gRawFT4Buf0[];
extern u8 gPrimBuf1[];
extern u8 gRawFT4Buf1[];
extern u8 gPool0Used[];
extern u8 gPool1Used[];
extern u8 gPool2Used[];
extern u8 *gPool0Ptrs[];
extern u8 *gPool1Ptrs[];
extern u8 *gPool2Ptrs[];
extern struct Task *gMapTask;
extern struct Task *gPadTask;
extern struct Task *gHudTask;

s32 randRange(s32 n);
void titleInitTask(void);
void initLevel(void);
void flipFrame(void);
void openVblankEvent(void);
void closeVblankEvent(void);
void *allocLevelMem(s32 size);
int updateCdAudio(void);
void resumeCdAudio(void);
void pauseCdAudio(void);
s32 playCdTrack(s16 track);
void playLevelMusic(void);
void flushICache(void);
void latchPadEvents(void);
void readPads(void);
void renderDigits(void);
void initTasks(void);
int CdControlB(unsigned char com, unsigned char *param, unsigned char *result);

#endif /* DH1_MAIN_H */
