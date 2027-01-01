#ifndef DH1_PLAYER_PLAYER_STATE_H
#define DH1_PLAYER_PLAYER_STATE_H

/* The player's main update, damage and setup (src/dh1/player/player_state.c). */

#include "common.h"
#include "dh1/state.h"

extern s16 gPlayerAnimDone;
extern s16 gPlayerSlot;
extern Cheats gCheats;
extern s32 gUnusedPlayer0;
extern s32 gUnusedPlayer1;

s16 getPlayerFloor();

#endif /* DH1_PLAYER_PLAYER_STATE_H */
