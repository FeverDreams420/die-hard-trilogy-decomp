#ifndef DH2_GAME_46C30_H
#define DH2_GAME_46C30_H

/* Shared by src/dh2/game_46C30.c. */

#include "common.h"
#include "psyq/libgte.h"
#include "dh2/game_types.h"

void drawLockMarker(SVECTOR *pos, s16 a, s16 b, s16 c, s32 d);
void addBlastAt(void *p, s32 a, s32 b, s32 c, s32 d);
void reloadWeapon(WeaponSlot *p);
void resetWeapons(void);
void initPlayer(void);
void setAnimStep(Actor *p, s16 i);
void moveActor();

/* A word in engine/system.c (engine/task_count.h). */
extern s16 gTaskCount;

#endif /* DH2_GAME_46C30_H */
