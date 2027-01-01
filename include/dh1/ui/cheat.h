#ifndef DH1_UI_CHEAT_H
#define DH1_UI_CHEAT_H

/* Cheat codes (src/dh1/ui/cheat.c). */

#include "common.h"

extern s16 gSwitches[];
extern u8 gCheatKeys[];

void clearCheatKeys(void);
s32 readCheatKeys(void);

#endif /* DH1_UI_CHEAT_H */
