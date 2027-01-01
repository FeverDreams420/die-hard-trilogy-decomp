#ifndef DH3_UI_MENU_H
#define DH3_UI_MENU_H

/* Menus (src/dh3/ui/menu.c). */

#include "common.h"
#include "dh3/game_types.h"

extern StageBackColor gStageBackColors[];
extern ColorPair gSkyColors[];

void updatePedals(void);
void resetMenu(MenuState *p);
void titleMenuInitTask(void);
void pauseInitTask(void);

#endif /* DH3_UI_MENU_H */
