#ifndef DH2_GAME_H
#define DH2_GAME_H

/* Variables that several game files use, and what src/dh2/dh2.c shares. */

#include "common.h"
#include "psyq/libgte.h"
#include "dh2/game_types.h"

extern u8 D_8009348C[];
extern u8 *D_800B61FC;
extern u8 D_800B63E8[];
extern u8 D_800B63F0[];
extern s16 D_800B6430;
extern s32 D_800B6A6C;
extern s16 D_800B6AF8;
extern s16 D_800B6B08;
extern s16 D_800B6B18;
extern s16 D_800B6BD8;
extern s16 D_800B6BE0;
extern s16 D_800B6C38;
extern s32 D_800B6C48;
extern s16 D_800B6CB8;
extern s32 D_800B6D08;
extern s16 D_800B6D38;
extern s16 D_800B6E68;
extern s16 D_800B6EB0;
extern Unk800B6F00 *D_800B6F00;
extern s32 D_800B6F30;
extern s16 D_800B7040;
extern s16 D_800B70B8;
extern s16 D_800B70E8;
extern s16 D_800B7110;
extern s16 D_800B71C8;
extern s16 D_800B7260;
extern s16 D_800B72A0;
extern SVECTOR D_800B72C0;
extern void (*D_800B72C8)(void);
extern s16 D_800B72E0;
extern void (*volatile D_800B7350)(void);
extern Unk800B7370 *D_800B7370;
extern s16 D_800B7388;
extern volatile s16 D_800B73D8;
extern s32 D_800BDB04[];
extern u8 D_801DA1CC[][4];
extern u8 D_801DA35C[];
extern u8 D_801E835C[];

extern int CdControlB(unsigned char com, unsigned char *param, unsigned char *result);
extern void StopPAD(void);
extern void StartPAD(void);
void func_80022B58(void);
void func_8002318C(void);
void func_8002359C(void);
void func_8002370C(void);
void func_80023754(s32 mask);
void func_80023858(void);
void func_80023DA0(void);
void func_80024124(void);
void func_800246A8(s16 arg0);
void func_80031B9C(void);
void func_8003D1F8(s16 arg);
void func_8003D750(void);
extern void func_8003DD54(void);
void func_8003DDA0(void);
void func_8003DE20(void);
void func_8004D264(void);
void func_800645F8(void);
void func_80066474(void);
void func_8006C64C(Unk8006C64C *p);
void func_8006DD40(void);
extern void func_8007FD1C(void);
extern void func_8007FFB4(void);
void func_800863D0(s32 a, s32 b);

#endif /* DH2_GAME_H */
