#ifndef DH1_OBJECT_ITEM_H
#define DH1_OBJECT_ITEM_H

/* Dropped items, grenades, blasts and bullet hits (src/dh1/object/item.c). */

#include "common.h"
#include "dh1/object.h"

extern PairOffsets D_800A2A90;
extern Shot D_800A7A20[50];

void func_800369FC(Actor *obj, s16 arg1, s16 spread, s16 flag, s16 arg4);
void func_80036F28(void);
void func_80036FAC(Actor *obj, s16 i);

#endif /* DH1_OBJECT_ITEM_H */
