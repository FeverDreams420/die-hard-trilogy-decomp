#ifndef DH2_GAME_H
#define DH2_GAME_H

/* Variables that several game files use, and what src/dh2/dh2.c shares. */

#include "common.h"
#include "psyq/libgte.h"
#include "dh2/dh2.h"
#include "dh2/vec.h"
#include "dh2/game_types.h"

extern u8 D_8009348C[];
extern char D_8009361C[];
extern char D_8009380C[];
extern u8 *D_800B61FC;
extern s32 D_800B63A8;
extern u8 D_800B63E0[];
extern u8 D_800B63E8[];
extern u8 D_800B63F0[];
extern u8 D_800B63F4[];
extern u8 D_800B6400[];
extern s16 D_800B6430;
extern s32 D_800B6434;
extern s32 D_800B6A6C;
extern s16 D_800B6AF8;
extern s16 D_800B6B08;
extern s16 D_800B6B18;
extern s16 D_800B6BD8;
extern s16 D_800B6BE0;
extern s16 D_800B6C38;
extern s32 D_800B6C48;
extern s16 D_800B6CB8;
extern s16 D_800B6CC0;
extern s16 D_800B6CE0;
extern s32 D_800B6D08;
extern s16 D_800B6D38;
extern s32 D_800B6D60;
extern s32 D_800B6D64;
extern s16 D_800B6E58;
extern s16 D_800B6E68;
extern s16 D_800B6EB0;
extern Unk800B6F00 *D_800B6F00;
extern s32 D_800B6F30;
extern volatile s16 D_800B6F80;
extern volatile s32 D_800B6FE8[];
extern s32 D_800B6FEC;
extern s16 D_800B7040;
extern s16 D_800B70B8;
extern s16 D_800B70E8;
extern s16 D_800B7110;
extern s16 D_800B71A0;
extern s16 D_800B71C8;
extern s16 D_800B7260;
extern s16 D_800B72A0;
extern SVECTOR D_800B72C0;
extern void (*D_800B72C8)(void);
extern s16 D_800B72E0;
extern void (*volatile D_800B7350)(void);
extern Unk800B7370 *D_800B7370;
extern s16 D_800B7388;
extern s16 D_800B73C0;
extern volatile s16 D_800B73D8;
extern volatile u16 D_800B7400;
extern s16 D_800B7428;
extern s32 D_800BDB04[];
extern u8 D_801DA1CC[][4];
extern u8 D_801DA35C[];
extern u8 D_801E835C[];
extern VECTOR D_801F6C7C;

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
s32 func_80025254(Unk8002A35C *a, Unk8002A35C *b);
s32 func_80025570(s32 value, s32 target, s32 step);
void func_80025860(SVECTOR *v);
s32 func_80025998(SVECTOR *v);
void func_80031B9C(void);
void func_8003D1F8(s16 arg);
void func_8003D750(void);
void func_8003D824(void);
extern void func_8003DD54(void);
void func_8003DDA0(void);
void func_8003DE20(void);
void func_800474F0(SVECTOR *pos, s16 a, s16 b, s16 c, s32 d);
void func_8004D264(void);
void func_8005D82C(s32 a, s16 x, s16 y, Unk8002A35C *pos, s32 scale, u8 *c0, u8 *c1, s32 otz);
void func_800645F8(void);
void func_800658EC(s16 id);
void func_80065C10(s16 arg);
void func_80066474(void);
void func_800665B4(void);
void func_80067138(void);
extern void func_8007FD1C(void);
extern void func_8007FFB4(void);
void func_800863D0(s32 a, s32 b);

#endif /* DH2_GAME_H */
