#ifndef DH2_UI_CHEAT_H
#define DH2_UI_CHEAT_H

/* Cheat codes (src/dh2/ui/cheat.c). */

#include "common.h"

typedef struct {
    u8 code[16];
    void (*func)(void);
} CheatCode;

extern u8 gCheatKeys[];
extern CheatCode gCheatCodes[];

#endif /* DH2_UI_CHEAT_H */
