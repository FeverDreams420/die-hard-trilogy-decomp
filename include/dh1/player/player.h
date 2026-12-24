#ifndef DH1_PLAYER_PLAYER_H
#define DH1_PLAYER_PLAYER_H

/* The player's movement and actions (src/dh1/player/player.c). */

#include "common.h"
#include "dh1/object.h"

extern s16 gCameraTargetPitch;

void movePlayer(Actor *obj);
void playerStepLeft(Actor *obj);
void playerStepRight(Actor *obj);
void playerRollLeft(Actor *obj);
void playerRollRight(Actor *obj);
void playerRun(Actor *obj);
void playerJump(Actor *obj);
void playerThrow(Actor *obj);
void nextGrenadeType(Actor *p);
void playerHurt(Actor *obj);
void func_8005CA3C(Actor *obj);
void playerDying(Actor *obj);
void playerDead(Actor *obj);
void playerStand(Actor *obj);

#endif /* DH1_PLAYER_PLAYER_H */
