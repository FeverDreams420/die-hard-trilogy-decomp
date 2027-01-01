#ifndef DH3_TABLES_H
#define DH3_TABLES_H

/* Tables (src/dh3/tables.c). */

#include "common.h"
#include "psyq/libgte.h"
#include "dh3/game_types.h"

extern s16 gLoadingScreen;
extern s16 gUnusedMapView;
extern SVECTOR gModelCentre;
extern u16 gShadowTex;
extern s16 gAnyPressed;
extern s16 gDebugAngle;
extern s32 gLastFrameCount;
extern s32 gPrevFrameStep;
extern s16 gTrafficLightA;
extern s16 gTrafficLightB;
extern s16 gUnusedPrimInit4;
extern u8 gColorLightBlue[];
extern s16 gPigeonTexs[];
extern u8 gColorBrick[];
extern u8 gMenuColorTop[];
extern u8 gMenuColorOff[];
extern u8 gMenuColorBottom[];
extern u8 gColorBlack[];
extern u8 gColorPeach[];
extern s16 gTrafficDelay;
extern s16 gRivalSpeeds[];
extern u8 gDebrisVel[];
extern u8 gRoadCellKinds[];
extern s16 gLevelKeepOnRoad[];
extern CarFloor gCarStartStates[];
extern s16 gUnusedCarInit;
extern s16 gEngineState;
extern s16 gEngineRev;
extern s16 gLastSpeed;
extern DVECTOR gUprightUp;
extern DVECTOR gUprightSide;
extern u16 gUprightTexTable[];
extern s16 gLevelHasBombTimer[];
extern s16 gEngineKind;
extern u16 gGearSounds[];
extern s16 gEngineVolume;
extern s16 gEngineSounds[];
extern s16 gEngineLeftSounds[];
extern s16 gEngineRightSounds[];
extern s16 gEngineStartSounds[];
extern VECTOR gStageCenter;
extern AnimStep gAnimSteps[];
extern WalkerAnim gWalkerAnims[];
extern SVECTOR gBodyCentre;
extern u8 gScoreColor[];
extern u8 gColorRedDim[];

#endif /* DH3_TABLES_H */
