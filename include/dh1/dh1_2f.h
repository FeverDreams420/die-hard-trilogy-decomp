#ifndef DH1_DH1_2F_H
#define DH1_DH1_2F_H

/* Declared by src/dh1/dh1_2f.c for other files. */

#include "common.h"
#include "psyq/libgte.h"
#include "task.h"
#include "dh1/menu.h"
#include "dh1/object.h"
#include "dh1/state.h"
#include "dh1/vec.h"

extern s32 D_80080F24[];
extern s16 D_800A3074;
extern s16 D_800A3104;
extern volatile u16 D_800A32AC[];
extern volatile u16 gPadPressed[];
extern volatile u16 gPadReleased[];
extern Unk800A350C *D_800A350C;
extern s16 D_800A356C;
extern s16 D_800A61D0[];
extern VECTOR D_801C1EC4;
extern s16 D_801C1ED6;
/* A one-member struct rather than a volatile pointer: some functions match
 * only without volatile, others only with it, and the struct suits both
 * (docs/tu-map.md). */
extern struct {
    struct Task *unk0;
} D_801F7D50;
extern struct {
    u8 pad[0x1C];
    Unk80056ADC *unk1C;
} *D_801F7D70;
extern MATRIX D_801FB868;

void func_80053770(void);
void func_800544A8(s16 x, s16 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);
void func_800544F8(short x, short y, unsigned int value, int d, int a, u8 *b, u8 *c, short len);
void drawNumber(short x, short y, int value, int d, int a, u8 *b, u8 *c);
void func_800546EC(short x, short y, unsigned int value, int d, int a, int b, int c, short len);
void func_800547B0(short x, short y, int value, int d, int a, int b, int c);
void func_80054940(s16 x, s16 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);
s32 func_80054990(void *data, Unk800692B4_Arg *arg);
void func_80054FEC(Unk80054FEC *obj);
void func_80055D9C(void);
void func_80055EEC(MenuObj *obj, s16 show, s16 y, s16 canBack);
void func_80056918(void);
void func_800569DC(void);
void func_80056ADC(SVECTOR *v, s16 arg1);
s16 func_80056B8C(Vec3s *from, s16 range);
void func_80058788(void);

#endif /* DH1_DH1_2F_H */
