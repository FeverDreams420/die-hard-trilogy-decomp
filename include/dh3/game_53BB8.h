#ifndef DH3_GAME_53BB8_H
#define DH3_GAME_53BB8_H

/* Shared by src/dh3/game_53BB8.c. */

#include "common.h"
#include "psyq/libgte.h"
#include "task.h"
#include "dh3/game_types.h"

void func_80054C10(s16 i);
void func_80054CE4(s16 i);
void func_80054D3C(void);
void func_800555EC(void);
void func_80055654(void);
void func_80055868(void);
s16 func_800564EC(s16 id, void *p);
s32 func_80056B14(VECTOR *pos);
void func_800570A8();
struct Task *func_80058418(s16 x, s16 z, u8 *obj, s32 type, s16 slot);
void func_80058AEC(void);
void func_800597F8(void);
void func_80059DC0();
void func_8005AD38(void);
void func_8005C1BC(Unk8005C1BC_Src *src, s16 id, s16 a2, s16 a3);
void func_8005CC44(s16 x, s16 z, u8 *obj, s16 d);

#endif /* DH3_GAME_53BB8_H */
