#ifndef DH2_GAME_5E250_H
#define DH2_GAME_5E250_H

/* Shared by src/dh2/game_5E250.c. */

#include "common.h"
#include "psyq/libgte.h"
#include "task.h"
#include "dh2/vec.h"
#include "dh2/game_types.h"

extern void func_8005E6F4(Unk80048064 *p);
s32 func_8005FBB0(char *name, u8 *dst, s16 slot);
void func_80060AEC(SVECTOR *pos, SVECTOR *vel, struct Task *owner, s32 arg3, s16 arg4, s16 arg5, struct Task *arg6);
void func_800618D0(SVECTOR *pos, SVECTOR *rot, struct Task *owner, s32 a3, s16 a4);
void func_800621F0(Unk8002A35C *pos);
s32 func_800622D4(void);

#endif /* DH2_GAME_5E250_H */
