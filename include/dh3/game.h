#ifndef DH3_GAME_H
#define DH3_GAME_H

/* Variables that several game files use, and what src/dh3/dh3.c shares. */

#include "common.h"
#include "psyq/libgte.h"
#include "task.h"

extern s16 D_80094174[];
extern s32 D_800B5CFC;
extern s16 D_800B5D4C;
extern s16 D_800B5EC4;
extern struct Task *D_800B604C;
extern SVECTOR D_800B6124;
extern s32 D_800B61CC;
extern u32 *D_800B62CC;
extern u8 *D_800B6334;
extern s16 D_800B6394;
extern void *D_800B63AC;
extern s32 D_800B642C;
extern s16 D_800B644C;
extern SVECTOR D_800B6574;
extern MATRIX D_801981D4;
extern VECTOR D_801CA274;
extern MATRIX D_801FA428;

extern int func_80071B7C(s32 a, s32 b, s32 t);
extern s32 func_80071B7C(s32 a, s32 b, s32 t);
extern void func_800728A4(void);
extern MATRIX *func_800749C0(SVECTOR *r, MATRIX *m);
void func_80074BF0(SVECTOR *rot, SVECTOR *v, SVECTOR *base, SVECTOR *out);
extern MATRIX *func_80084978(MATRIX *m, VECTOR *v);
extern void func_80084D78(s32 a);

#endif /* DH3_GAME_H */
