#ifndef DH3_GAME_H
#define DH3_GAME_H

/* Variables that several game files use, and what src/dh3/dh3.c shares. */

#include "common.h"
#include "packed_prim.h"
#include "psyq/libgte.h"
#include "task.h"
#include "dh3/game_types.h"

extern DrawStep gDrawStepsNormal[];
extern char gTextDieHard[];
extern char gTextWithAVengeance[];
extern char gTextGameOver[];
extern VECTOR gZeroVec32;
extern SVECTOR gViewScale[];
extern u8 gWalkableCells[];
extern CarStats gCarStats[];
extern Look gLooks[];
extern StageInfo gStageInfo[];
extern s16 gFrameStep;
extern s32 gFlipCount;
extern u8 gColorWhite[];
extern u8 gColorGreen[];
extern u8 gColorRed[];
extern u8 gColorDarkRed[];
extern u8 gColorGold[];
extern u8 gColorBlue[];
extern s16 gDebugView;
extern DrawStep *gNextDrawSteps;
extern s16 gScreenShake;
extern s32 gScore;
extern s16 gSafetyLeft;
extern s32 gGteP;
extern s32 gCopySize;
extern s16 gGameMode;
extern s32 *gCopySrc;
extern s16 gLogoState;
extern SVECTOR gBlastFling;
extern s16 gLoadState;
extern s16 gCdFirstLoad;
extern u8 *gRawFT4Start;
extern s16 gIsSubway;
extern s16 gBlastWaveRadius;
extern s16 gModelLight1;
extern s16 gModelLight2;
extern s16 gChaseState;
extern PackedFT4 *gNextRawFT4;
extern void *gLevelPack;
extern s16 gScreenCenterX;
extern s16 gScreenCenterY;
extern s16 gRoadTrafficCount;
extern s16 gLoadProgress;
extern s16 gSoundsLoaded;
extern s16 gDrawOffsetX;
extern s32 gPendingScore;
extern s32 gSkyBlend;
extern s16 gTaskArgs[3];
extern s32 gRandSeed;
extern DrawStep *gDrawSteps;
extern s16 gLives;
extern s16 gMovieFramesLeft;
extern s32 gFrameCount;
extern s32 gPlayTime;
extern s16 gScoreScreenOn;
extern u32 gPadHeld[];
extern volatile s16 gMaxFrameStep;
extern s32 gSz1;
extern s32 gSz2;
extern s32 gSz3;
extern struct Task *gCurTask;
extern s16 gBlastRadius;
extern s16 gJointsReady;
extern SVECTOR gCameraRot;
extern s16 gCameraRotY;
extern s16 gStartAngle;
extern s16 gDrawView;
extern SpawnerDef *gSpawners;
extern s16 gCdTrack;
extern Options *gOptions;
extern s16 gTurbos;
extern s32 gOtz;
extern s16 gStageOver;
extern s16 gDiceKicks;
extern s16 gDrawOtz;
extern volatile s16 gShownDispBuffer;
extern volatile s32 gPadMapped[];
extern s32 gPad2Mapped;
extern s16 gEngineOn;
extern s32 *gPathData;
extern volatile s32 gPadPressed[];
extern s16 gBombCount;
extern s16 gCitizenCount;
extern MapBlockInfo *gMapBlocks;
extern u32 *gCurOt;
extern s32 *gCopyDest;
extern s16 gLoadingTaskDone;
extern u8 *gPrimStart;
extern s16 gScreenOffsetY;
extern s16 gScreenWidth;
extern s16 gSpeechLocked;
extern s16 gDispOffsetY;
extern void *gNextPrim;
extern s16 gSwapPointCount;
extern s16 gStage;
extern s32 gGteFlag;
extern s16 gProjDist;
extern s16 gTrafficCount;
extern s16 gScreenHeight;
extern s32 *gLoadPtr;
extern s16 gCitizenTotal;
extern s16 gSkyStage;
extern s16 gSpeechRight;
extern s16 gCdAudioState;
extern s16 gPlayerCrashed;
extern s16 gSafetyTotal;
extern s32 gPadPressedMapped[];
extern s16 gLevel;
extern s16 gBombIndex;
extern s32 gCopyPos;
extern s16 gEndReason;
extern SVECTOR gRelPos;
extern void (*gLoadDoneFunc)(void);
extern s16 gMoviePlaying;
extern SVECTOR gTempPos;
extern Car *gPlayerCar;
extern SaveData *gSaveData;
extern s16 gCitizensHit;
extern s16 gFrameIndex;
extern s16 gDebugStep;
extern s16 gMapReady;
extern volatile s16 gDrawStep;
extern Entry16 *gAnims;
extern volatile s16 gWantedDispBuffer;
extern SVECTOR gTempPos2;
extern s16 gLoadedLevel;
extern s16 gProjectedXy[2];
extern s16 gModelKinds[];
extern PathHeader *gPaths[];
extern u8 gPlayerModel[];
extern s16 gPathLengths[];
extern s32 gLevelMem[];
extern s32 gPathTotals[];
extern MATRIX gModelMatrix;
extern SoundRequest gSoundReq;
extern TexInfo gTexInfo[];
extern MATRIX gViewMatrix;
extern VECTOR gCameraPos;
extern VECTOR gBombPoints[];
extern s32 gAnimFile[];
extern VECTOR gTempVec;
extern u8 gCdToc[][4];
extern u8 gPrimBuf0[];
extern u8 gPrimBuf1[];
extern s32 *gPathTimes[];
extern VECTOR gTempVec2;
extern struct Task *gTaskPtrs[];
extern struct Task *gTaskPtrs1[]; /* tasks other code looks up, by slot */

typedef struct {
    u8 pad[0x1C];
    MovieStart *unk1C;
} TargetTask;

extern TargetTask *gTargetTask;

extern struct Task *gPlayerCarTask;
extern MATRIX gScreenModelMatrix;
extern MATRIX gTempMatrix;
extern VECTOR gSwapPoints[];
extern VECTOR gBlastPos;
extern FrameDrawEnv gDrawEnvs[];
extern s32 gModels[];
extern void *gMarkerModel;
extern void *gCarModels[];
extern s16 gBombTimes[];

extern int CdControlB(unsigned char com, unsigned char *param, unsigned char *result);
extern s32 StartPAD(void);
void loadWallLinesTask(void);
void openVblankEvent(void);
void closeVblankEvent(void);
void drawMapTask(void);
extern s32 projectPoint(VECTOR *v);
s16 drawModelAt(void *a, VECTOR *pos, s16 *rot);
s32 drawFlatMesh(FlatPrim *p, VECTOR *pos, SVECTOR *ang);
void drawCarShadow(void *p);
void resetCamera(void);
void updateViewMatrix(void);
void bombCameraTask(void);
void nextView(void);
void cameraInitTask(void);
void introCameraTask(void);
void introHeliInitTask(void);
void createLevelTasks(void);
extern void tickDispDelay(void);
void saveCarCorners(Car *p);
extern void setScreenWidth(s16 arg0);
void copyModel(PackedModel *src, PackedModel *dst);
void createEnemyCar(s16 x, s16 z, s32 a2, s32 n);
extern void startNextExe(s16 arg0);
extern void SpuQuit(void);
extern void EnterCriticalSection(void);
extern void ExitCriticalSection(void);
extern MATRIX *TransMatrix(MATRIX *m, VECTOR *v);
extern void SetGeomScreen(s32 a);
extern void SetGeomOffset(s32 a, s32 b);

/* A file on the disc: position (minute, second, frame) and size. */
typedef struct {
    u8 loc[4];
    s32 size;
    u8 pad8[0x10];
} CdFile;

extern CdFile *gCdFiles;

#endif /* DH3_GAME_H */
