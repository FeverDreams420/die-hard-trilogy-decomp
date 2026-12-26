#ifndef DH2_UI_MENU_H
#define DH2_UI_MENU_H

/* Menus (src/dh2/ui/menu.c). */

#include "common.h"
#include "psyq/libgte.h"
#include "dh2/game_types.h"

void resetMenu(Unk8006C64C *p);
void getHueColors(void *a, void *b, s16 c);
void titleMenuInitTask(void);
void pauseInitTask(void);
void showLevelTitle(void);
void startDeathEffect(s16 arg0);
void addThreat(SVECTOR *pos, s32 b, s32 c, s32 d, s16 id, Unk800705A0_Src *src);
void threatInitTask(void);

#endif /* DH2_UI_MENU_H */
