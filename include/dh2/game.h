#ifndef DH2_GAME_H
#define DH2_GAME_H

/* Variables that several game files use, and what src/dh2/dh2.c shares. */

#include "common.h"
#include "packed_prim.h"
#include "psyq/libgte.h"
#include "dh2/dh2.h"
#include "dh2/vec.h"
#include "dh2/game_types.h"

extern u8 D_8009348C[];
extern char D_8009361C[];
extern char D_8009380C[];
extern char D_800939D8[];
extern VECTOR gZeroVec32;
extern u8 *D_800B61FC;
extern u8 D_800B6394[];
extern s32 D_800B63A8;
extern s32 D_800B63AC;
extern s16 D_800B63B4;
extern s16 D_800B63B6;
extern s16 D_800B63B8;
extern u8 gColorWhite[];
extern u8 gColorRed[];
extern u8 gColorDarkRed[];
extern u8 gColorBlue[];
extern u8 gColorPeach[];
extern s16 D_800B6430;
extern s32 D_800B6434;
extern s32 gScore;
extern s16 gLogoState;
extern s16 gLoadState;
extern s16 gCdFirstLoad;
extern u8 *D_800B6B28;
extern u16 D_800B6B88;
extern PackedFT4 *D_800B6B90;
extern void *D_800B6BC8;
extern s16 D_800B6BD8;
extern s16 D_800B6BE0;
extern s16 D_800B6C10;
extern u16 D_800B6C30;
extern s16 D_800B6C38;
extern s32 gPendingScore;
extern SVECTOR gModelRot;
extern s16 gMovieFramesLeft;
extern s16 D_800B6CC0;
extern s16 D_800B6CE0;
extern s32 D_800B6D08;
extern s16 gScoreScreenOn;
extern s32 D_800B6D60;
extern s32 D_800B6D64;
extern u16 D_800B6DF8;
extern s16 D_800B6E58;
extern s16 D_800B6E68;
extern Unk800462F0_Obj *D_800B6E70;
extern s16 gCameraRotY;
extern u16 D_800B6E98;
extern s16 gCdTrack;
extern Unk800B6F00 *gOptions;
extern s32 gOtz;
extern volatile s16 D_800B6F80;
extern volatile s32 gPadPressed[];
extern s32 D_800B6FEC;
extern s32 *D_800B7038;
extern s16 D_800B7040;
extern s16 D_800B70B8;
extern s16 gScreenWidth;
extern u16 D_800B70F0;
extern u8 *D_800B7100;
extern s16 D_800B7110;
extern s16 D_800B7188;
extern s16 D_800B71A0;
extern Unk800462F0_Mesh *D_800B71B8;
extern s16 gScreenHeight;
extern s32 *D_800B71F0;
extern s16 gCdAudioState;
extern volatile s32 D_800B725C;
extern s16 D_800B7260;
extern s32 D_800B7288;
extern s16 gEndReason;
extern SVECTOR gRelPos;
extern void (*gLoadDoneFunc)(void);
extern s16 gMoviePlaying;
extern u32 D_800B72F0;
extern void (*volatile D_800B7350)(void);
extern Unk800B7370 *gSaveData;
extern s16 D_800B7388;
extern Unk800B7398 *gJoints;
extern s16 D_800B73C0;
extern s16 D_800B73C8;
extern s16 D_800B73D0;
extern volatile s16 D_800B73D8;
extern Entry16 *gAnims;
extern SVECTOR gTempPos2;
extern volatile u16 D_800B7400;
extern SVECTOR gTempPos3;
extern s16 D_800B7428;
extern u16 D_800BD632;
extern u16 D_800BD634;
extern Unk800BD644 *D_800BD644;
extern s32 D_800BDB04[];
extern Unk8015EB3C D_8015EB3C;
extern s32 D_8019B140[];
extern u8 gCdToc[][4];
extern u8 D_801DA35C[];
extern u8 D_801E835C[];
extern VECTOR gTempVec2;
extern Unk8005A018 D_801F77E8[2];
extern char D_801F92B8[][16];

extern int CdControlB(unsigned char com, unsigned char *param, unsigned char *result);
extern void StopPAD(void);
extern void StartPAD(void);
void func_80022B58(void);
void func_8002318C(void);
void func_800234D8(void);
void func_8002359C(void);
void func_8002370C(void);
void func_80023754(s32 mask);
void func_80023858(void);
void func_80023DA0(void);
void func_80024124(void);
void func_800246A8(s16 arg0);
s16 func_8002470C(s16 a, s16 b);
s16 func_80024790(s32 v, s32 lim);
u8 func_80024864();
extern void func_8007FD1C(void);
extern void func_8007FFB4(void);
void func_800863D0(s32 a, s32 b);

#endif /* DH2_GAME_H */
