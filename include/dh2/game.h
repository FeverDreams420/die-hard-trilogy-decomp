#ifndef DH2_GAME_H
#define DH2_GAME_H

/* Variables that several game files use, and what src/dh2/dh2.c shares. */

#include "common.h"
#include "packed_prim.h"
#include "psyq/libgte.h"
#include "dh2/dh2.h"
#include "dh2/vec.h"
#include "dh2/game_types.h"

extern DrawStep gDrawStepsNormal[];
extern char gTextDieHard2[];
extern char gTextDieHarder[];
extern char gTextGameOver[];
extern VECTOR gZeroVec32;
extern DrawStep *gDrawSteps;
extern u8 gColorGrey[];
extern s32 gFlipCount;
extern s32 gDebugFont2;
extern s16 gFogR;
extern s16 gFogG;
extern s16 gFogB;
extern u8 gColorWhite[];
extern u8 gColorRed[];
extern u8 gColorDarkRed[];
extern u8 gColorBlue[];
extern u8 gColorPeach[];
extern s16 gLoadingScreen;
extern s32 gScreenShake;
extern s32 gScore;
extern s16 gLogoState;
extern s16 gLoadState;
extern s16 gCdFirstLoad;
extern u8 *gRawFT4Start;
extern u16 gEnemiesKilled;
extern PackedFT4 *gNextRawFT4;
extern void *gLevelPack;
extern s16 gScreenCenterX;
extern s16 gScreenCenterY;
extern s16 gLoadProgress;
extern u16 gSoundsLoaded;
extern s16 gDrawOffsetX;
extern s32 gPendingScore;
extern SVECTOR gModelRot;
extern s16 gMovieFramesLeft;
extern s16 gRockets;
extern s16 gQuitRequested;
extern s32 gPlayTime;
extern s16 gScoreScreenOn;
extern s32 gPadHeld;
extern s32 gPad2Held;
extern u16 gInnocentsKilled;
extern s16 gGrenades;
extern s16 gJointsReady;
extern SpawnPoint *gSpawns;
extern s16 gCameraRotY;
extern u16 gEnemyTotal;
extern s16 gCdTrack;
extern Options *gOptions;
extern s32 gOtz;
extern volatile s16 gShownDispBuffer;
extern volatile s32 gPadPressed[];
extern s32 gMenuPressed;
extern s32 *gCopyDest;
extern s16 gLoadingTaskDone;
extern s16 gGunRequest;
extern s16 gScreenWidth;
extern u16 gInnocentTotal;
extern u8 *gRoutes;
extern s16 gDispOffsetY;
extern s16 gBonusTextShown;
extern s16 gUnusedPauseInit;
extern CameraPath *gCameraPaths;
extern s16 gScreenHeight;
extern s32 *gLoadPtr;
extern s16 gCdAudioState;
extern volatile s32 gPad2PressedMapped;
extern s16 gLevel;
extern s32 gCopyPos;
extern s16 gEndReason;
extern SVECTOR gRelPos;
extern void (*gLoadDoneFunc)(void);
extern s16 gMoviePlaying;
extern u32 gBytesRead;
extern void (*volatile gDeadTaskFunc)(void);
extern SaveData *gSaveData;
extern s16 gGunRead;
extern Joints *gJoints;
extern s16 gFrameIndex;
extern s16 gDebugStep;
extern s16 gMapReady;
extern volatile s16 gDrawStep;
extern Entry16 *gAnims;
extern SVECTOR gTempPos2;
extern volatile s16 gWantedDispBuffer;
extern SVECTOR gTempPos3;
extern s16 gUnusedPlayer0;
extern u16 gMapWidth;
extern u16 gMapDepth;
extern FaceCell *gMapCells;
extern s32 gLevelMem[];
extern SoundRequest gSoundReq;
extern s32 gAnimFile[];
extern u8 gCdToc[][4];
extern u8 gPrimBuf0[];
extern u8 gPrimBuf1[];
extern VECTOR gTempVec2;
extern WeaponSlot gWeaponSlots[2];
extern char gCardFiles[][16];

extern int CdControlB(unsigned char com, unsigned char *param, unsigned char *result);
extern void StopPAD(void);
extern s32 StartPAD(void);
void initPads(void);
void gameTask(void);
void createLevelTasks(void);
void resultsFrameTask(void);
void tickDispDelay(void);
void blankDisplay(s32 mask);
void startQuit(void);
void startLoadingTask(void);
void startLevel(void);
void setScreenWidth(s16 arg0);
s16 lerpByFrameStep(s16 a, s16 b);
s16 clampAbs(s32 v, s32 lim);
u8 getClipCode();
extern void EnterCriticalSection(void);
extern void ExitCriticalSection(void);
void SetGeomOffset(s32 a, s32 b);

/* A file on the disc: position (minute, second, frame) and size. */
typedef struct {
    u8 loc[4];
    s32 size;
    u8 pad8[0x10];
} CdFile;

extern CdFile *gCdFiles;
extern s16 gTitleShowCount;
extern s16 gCrosshairSemi;
extern s16 gCardListPending;
extern s16 gGameNumber;
extern s16 gButtonMap;
extern MapGrid gMap;
extern u8 gJointMem[];
extern s16 gCurWeapon;
extern s16 gFireMode;
extern s16 gGunShotHeld;
extern s16 gAutoZoom;
extern s16 gRouteWaitPath;
extern u8 gScriptFlags[];
extern s16 gCameraPathId;
extern s16 gActorCount;
extern volatile s16 gUnusedDispSwap;
extern u8 *gPadBuffer0;
extern u8 *gPadBuffer1;
extern s32 gDebugFont3;
extern s16 gGunActive;
extern s16 gDrawClipX;
extern s16 gDrawView;
extern u32 *gCurOt2;
extern s16 gScreenWobble[];
extern s16 gScreenWobbleSpeed[];
extern u8 gProgressPercent;
extern s16 gLastDeathSound;
extern s16 gFallAnim;
extern s16 gTexDamaged;
extern MATRIX gModelMatrix;
extern volatile s32 gPadMapped[];
extern DVECTOR gAimPos[];
extern DVECTOR gMouseDelta[];
extern u8 gCrosshairColor1[];
extern u8 gCrosshairColor2[];
extern s32 gCrosshairMesh;
extern volatile s32 gPadReleased[];
extern volatile s32 gPadReleasedMapped[];
extern s16 gGrenadesUntilSpeech;
extern s16 gUnusedPickup;
extern s32 gSz0;
extern s32 gSz1;
extern s32 gSz2;
extern s32 gSz3;
extern u16 gMapOriginX;
extern u16 gMapOriginZ;
extern VECTOR gHandPos2;
extern VECTOR gHandPos1;
extern VECTOR gElbowPos;
extern s16 gRouteShootTimes[];
extern s32 gSavedFileSize;
extern s16 gMovieCdState;
extern FrameTask *gFrameTask;
extern s16 gMenuPad;
extern u16 gVblankPaused;
extern s16 gCardOverwrite;
extern s16 gSoundOff;

#endif /* DH2_GAME_H */
