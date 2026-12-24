#ifndef DH2_GAME_H
#define DH2_GAME_H

/* Variables that several game files use, and what src/dh2/dh2.c shares. */

#include "common.h"
#include "psyq/libgte.h"
#include "dh2/game_types.h"

extern s16 D_800B6AF8;
extern s16 D_800B6B18;
extern s16 D_800B6BD8;
extern s16 D_800B6BE0;
extern s16 D_800B6C38;
extern s16 D_800B6E68;
extern s16 D_800B6EB0;
extern s32 D_800B6F30;
extern s16 D_800B7040;
extern s16 D_800B70B8;
extern s16 D_800B70E8;
extern s16 D_800B7110;
extern s16 D_800B71C8;
extern SVECTOR D_800B72C0;
extern void (*D_800B72C8)(void);
extern s16 D_800B72E0;
extern Unk800B7370 *D_800B7370;
extern s16 D_800B7388;
extern u8 D_801DA1CC[][4];
extern u8 D_801DA35C[];
extern u8 D_801E835C[];

extern int CdControlB(unsigned char com, unsigned char *param, unsigned char *result);
extern void StopPAD(void);
extern void StartPAD(void);
extern void func_8007FD1C(void);
extern void func_8007FFB4(void);
void func_800863D0(s32 a, s32 b);

#endif /* DH2_GAME_H */
