#ifndef DH1_UI_MENU_H
#define DH1_UI_MENU_H

/* Menus and the pause screen (src/dh1/ui/menu.c). */

#include "common.h"
#include "psyq/libgte.h"
#include "dh1/menu.h"
#include "dh1/state.h"

extern volatile u16 gPadReleased[];
extern volatile u16 gPadPressed[];
extern SVECTOR gTextRot;
extern volatile u16 gPadMapped[];
extern s16 gTextLeftAlign;
extern SaveData *gSaveData;
extern s16 gPauseResult;
extern s16 gDrawStaticBoxes;
extern MenuPage gPauseMenu;
extern MenuPage gQuitMenu;
extern MenuPage gOptionsMenu;
extern MenuPage gChooseMenu;
extern MenuPage gGetALifeMenu;
extern MenuPage gSaveMenu;
extern MenuPage *gMenuPages[];
extern MenuPage *gMenuPage1;
extern MenuPage *gMenuPage3;
extern MenuPage *gMenuPage4;
extern MenuPage *gMenuPage5;
extern MenuPage *gMenuPage6;
extern MenuPage *gMenuPage7;

s32 drawBlackMesh(void *data, ModelPos *arg);
void resetMenu(MenuScreen *obj);
void flipMenuFrame(void);
void updateMenu(MenuScreen *obj, s16 show, s16 y, s16 canBack);
void pauseInitTask(void);

#endif /* DH1_UI_MENU_H */
