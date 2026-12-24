#ifndef DH1_UI_HUD_H
#define DH1_UI_HUD_H

/* Score and status display (src/dh1/ui/hud.c). */

#include "common.h"
#include "dh1/state.h"

extern GameState gGameState;

void scoreTask(void);
void createHud(void);

#endif /* DH1_UI_HUD_H */
