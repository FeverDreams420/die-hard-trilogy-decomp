#ifndef DH2_TABLES_H
#define DH2_TABLES_H

/* Tables (src/dh2/tables.c). */

#include "common.h"
#include "dh2/game_types.h"

extern s16 gVblankEventOpen;
extern MapObjFunc gNearDrawFuncs[];
extern MapObjFunc gFarDrawFuncs[];
extern MapObjFunc gTopDownNearDrawFuncs[];
extern s16 gAimScale;
extern s16 gAimStep;
extern u8 gColorGreen[];
extern s32 gLastFrameCount;
extern s32 gPrevFrameStep;
extern s16 gUnusedGame0;
extern s16 gSelectPressed;
extern u8 gColorRedDim[];
extern u8 gFallAnims[];
extern s16 gCurAnimId;
extern s16 gEditSpawn;
extern s16 gEditWaitSpawns;
extern s16 gEditMode;
extern s16 gEditHolding;
extern s16 gEditMenuOpen;
extern s16 gUnusedEditReset;
extern s32 gDebugFont;
extern u8 gColorBlack[];
extern char gTextEnglish[];
extern u8 gColorNavy[];
extern CollisionFace *gGrenadeFace;
extern s16 gHeadTexs[];
extern s16 gNextLook;
extern SVECTOR gStageCenter;
extern s16 gUnusedPrimInit4;
extern s16 gCdPollTimer;

#endif /* DH2_TABLES_H */
