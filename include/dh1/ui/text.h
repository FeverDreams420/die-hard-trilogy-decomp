#ifndef DH1_UI_TEXT_H
#define DH1_UI_TEXT_H

/* Text and numbers (src/dh1/ui/text.c). */

#include "common.h"
#include "psyq/libgte.h"
#include "dh1/prim.h"

extern s32 D_80080F24[];
extern s16 D_800A3104;
extern MATRIX D_801FB868;

void func_80053770(void);
void func_800544A8(s16 x, s16 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);
void func_800544F8(short x, short y, unsigned int value, int d, int a, u8 *b, u8 *c, short len);
void drawNumber(short x, short y, int value, int d, int a, u8 *b, u8 *c);
void func_800546EC(short x, short y, unsigned int value, int d, int a, int b, int c, short len);
void func_800547B0(short x, short y, int value, int d, int a, int b, int c);
void func_80054940(s16 x, s16 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);
void SetPolyGT4(POLY_GT4 *p);

#endif /* DH1_UI_TEXT_H */
