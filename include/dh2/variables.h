#ifndef DH2_VARIABLES_H
#define DH2_VARIABLES_H

/* Globals of the main game file. */

#include "psyq/libgte.h"
#include "dh2/frame.h"

typedef struct {
    u8 c[4];
} Color4;

typedef struct {
    Color4 c[6];
} Unk800881B0;

extern Unk800881B0 D_800881B0;
extern char D_8009361C[];
extern char D_8009380C[];
extern char D_80093868[];
extern char D_80093874[];
extern char D_80093888[];
extern char D_8009396C[];
extern char D_80093980[];
extern char D_80093990[];
extern VECTOR D_80093A3C;
extern char *D_800967C8[];
extern SVECTOR D_80096F48[4];
extern SVECTOR D_80096F68[2];
extern u16 D_80096F78[];
extern char *D_80097BE4[];
extern s16 D_800982E4[];
extern u16 D_8009B464;
extern u16 D_8009B466;
extern u16 D_8009B468[];
extern u16 D_8009B46A;
extern u16 D_8009B46C;
extern u16 D_8009B470;
extern u16 D_8009B472;
extern u16 D_8009B47E;
extern s16 D_800B639E;
extern s16 D_800B63B4;
extern s16 D_800B63B6;
extern s16 D_800B63B8;
extern s16 D_800B63C8;
extern s16 D_800B63D0;
extern u8 D_800B63E0[];
extern u8 D_800B63E8[];
extern u8 D_800B63EC[];
extern u8 D_800B63F0[];
extern u8 D_800B6424[];
extern Color4 D_800B66DC;
extern Color4 D_800B66E0;
extern Color4 D_800B66E4;
extern Color4 D_800B66E8;
extern char D_800B66EC[];
extern Color4 D_800B66F4;
extern Color4 D_800B66F8;
extern Color4 D_800B6704;
extern Color4 D_800B6708;
extern s16 D_800B6A74;
extern s32 D_800B6A90;
extern s16 D_800B6AA0;
extern s16 D_800B6B70;
extern s16 D_800B6BF0;
extern s16 D_800B6C60[3];
extern s16 D_800B6CA0;
extern s16 D_800B6CB0;
extern s16 D_800B6CC0;
extern s32 D_800B6CC8;
extern s16 D_800B6CF0;
extern s16 D_800B6D28;
extern s32 D_800B6D60;
extern struct Task *D_800B6DE0;
extern SVECTOR D_800B6E00;
extern s32 D_800B6E50;
extern s16 D_800B6E58;
extern SVECTOR D_800B6E90;
extern s16 D_800B6E92;
extern volatile s32 D_800B6FE8[];
extern u32 *D_800B7018;
extern u8 *D_800B70A8;
extern s16 D_800B70E8;
extern u8 *D_800B7100;
extern s16 D_800B7118;
extern void *D_800B7140;
extern s16 D_800B7188;
extern s32 D_800B7198;
extern u16 D_800B71A8;
extern s16 D_800B71C0;
extern s16 D_800B71C8;
extern volatile s32 D_800B7258[];
extern void *D_800B7268;
extern SVECTOR D_800B72E8;
extern SVECTOR *D_800B73B8;
extern SVECTOR D_800B7408;
extern s16 D_800B7430;
extern u8 D_800BD984[];
extern MATRIX D_80169F78;
extern FrameBuf D_8016A2F8[2];
extern VECTOR D_801C9980;
extern MATRIX D_801F9644;
extern volatile u8 D_801F9A56;
extern s32 D_801F9A5C[];
extern s32 D_801F9A90;

#endif /* DH2_VARIABLES_H */
