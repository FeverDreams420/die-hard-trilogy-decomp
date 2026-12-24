#ifndef DH2_DH2_H
#define DH2_DH2_H

/* Main game file: declared here for other files (src/dh2/dh2.c). */

#include "common.h"
#include "psyq/libgte.h"
#include "task.h"
#include "dh2/frame.h"

extern s16 D_800982E4[];
extern s16 D_800B639E;
extern s32 D_800B6A90;
extern s16 D_800B6AA0;
extern s16 D_800B6B70;
extern s16 D_800B6C60[3];
extern s16 D_800B6CB0;
extern s32 D_800B6CC8;
extern struct Task *D_800B6DE0;
extern SVECTOR D_800B6E00;
extern SVECTOR D_800B6E90;
extern u32 *D_800B7018;
extern u8 *D_800B70A8;
extern void *D_800B7140;
extern s32 D_800B7198;
extern s16 D_800B71C0;
extern volatile s32 D_800B7258[];
extern SVECTOR D_800B72E8;
extern s16 D_800B7430;
extern MATRIX D_80169F78;
extern FrameBuf D_8016A2F8[2];
extern VECTOR D_801C9980;
extern struct Task *D_801F7540[]; /* tasks other code looks up, by slot */
extern MATRIX D_801F9644;
extern volatile u8 D_801F9A56;
extern s32 D_801F9A5C[];

s32 func_80025570(s32 value, s32 target, s32 step);
MATRIX *func_80027444(SVECTOR *r, MATRIX *m);
struct Task *func_80072F2C(void (*fn)(), s16 size);
void func_8007345C(void);

#endif /* DH2_DH2_H */
