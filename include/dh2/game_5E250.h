#ifndef DH2_GAME_5E250_H
#define DH2_GAME_5E250_H

/* Shared by src/dh2/game_5E250.c. */

#include "common.h"
#include "psyq/libgte.h"
#include "task.h"
#include "dh2/vec.h"
#include "dh2/game_types.h"

extern void createPlume(Unk80048064 *p);
s32 loadCardFile(char *name, u8 *dst, s16 slot);
void createBullet(SVECTOR *pos, SVECTOR *vel, struct Task *owner, s32 arg3, s16 arg4, s16 arg5, struct Task *arg6);
void createExplosiveShot(SVECTOR *pos, SVECTOR *rot, struct Task *owner, s32 a3, s16 a4);
void createShotgunBlast(Unk8002A35C *pos);
s32 isFirePressed(void);

#endif /* DH2_GAME_5E250_H */
