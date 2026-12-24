#ifndef DH1_UI_MENU_H
#define DH1_UI_MENU_H

/* Menus and the pause screen (src/dh1/ui/menu.c). */

#include "common.h"
#include "psyq/libgte.h"
#include "dh1/menu.h"
#include "dh1/state.h"

extern volatile u16 gPadReleased[];
extern volatile u16 gPadPressed[];
extern SVECTOR D_800A2B24;
extern volatile u16 D_800A32AC[];
extern s16 D_800A3354;
extern Unk800A350C *D_800A350C;
extern s16 D_800A356C;
extern s16 D_801C1ED6;

s32 func_80054990(void *data, Unk800692B4_Arg *arg);
void func_80054FEC(Unk80054FEC *obj);
void func_80055D9C(void);
void func_80055EEC(MenuObj *obj, s16 show, s16 y, s16 canBack);
void func_80056918(void);

#endif /* DH1_UI_MENU_H */
