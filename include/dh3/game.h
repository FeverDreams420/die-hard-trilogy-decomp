#ifndef DH3_GAME_H
#define DH3_GAME_H

/* Variables that several game files use, and what src/dh3/dh3.c shares. */

#include "common.h"
#include "psyq/libgte.h"
#include "task.h"
#include "dh3/game_types.h"

extern s32 D_800B5CFC;
extern s16 D_800B5D0C;
extern s16 D_800B5D4C;
extern s16 D_800B5D64;
extern s16 D_800B5E5C;
extern s16 D_800B5E64;
extern s16 D_800B5EC4;
extern s16 D_800B5EFC[3];
extern s32 D_800B5F0C;
extern s32 D_800B5F64;
extern struct Task *D_800B604C;
extern s16 D_800B60F4;
extern SVECTOR D_800B6124;
extern s16 D_800B6164;
extern s32 D_800B61CC;
extern u32 *D_800B62CC;
extern s16 D_800B62F4;
extern u8 *D_800B6334;
extern s16 D_800B6364;
extern s16 D_800B636C;
extern s16 D_800B6394;
extern void *D_800B63AC;
extern s32 D_800B642C;
extern s16 D_800B644C;
extern s16 D_800B645C;
extern SVECTOR D_800B6574;
extern void (*D_800B657C)(void);
extern s16 D_800B658C;
extern Unk800B6614 *D_800B6614;
extern MATRIX D_801981D4;
extern VECTOR D_801CA274;
extern u8 D_801DAA90[][4];
extern u8 D_801DAC20[];
extern u8 D_801E8C20[];
extern struct Task *D_801F80AC[];

extern struct {
    u8 pad[0x1C];
    Unk80077300 *unk1C;
} *D_801F8100;

extern MATRIX D_801FA428;

extern int CdControlB(unsigned char com, unsigned char *param, unsigned char *result);
extern long StartPAD(void);
extern void func_80078304(s16 arg0);
extern void func_8007B120(void);
extern void func_8007F2B4(void);
extern void func_8007F53C(void);
extern MATRIX *func_80084978(MATRIX *m, VECTOR *v);
extern void func_80084D78(s32 a);
extern void func_80084EA8(s32 a, s32 b);

#endif /* DH3_GAME_H */
