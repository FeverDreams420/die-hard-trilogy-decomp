#ifndef DH3_GUN_H
#define DH3_GUN_H

/* Light-gun and pad library (src/dh3/gun.c). */

#include "common.h"

extern s32 NEWGUN_OBJ_338[6]; /* [0]: dot count latched by NEWGUN_OBJ_2FC */

void StopPAD(void);
s32 InitPAD(u8 *buf0, s32 len0, u8 *buf1, s32 len1);

#endif /* DH3_GUN_H */
