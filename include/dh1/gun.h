#ifndef DH1_GUN_H
#define DH1_GUN_H

/* Light-gun and pad library (src/dh1/gun.c). */

#include "common.h"

extern s32 NEWGUN_OBJ_338[6]; /* [0]: dot count latched by NEWGUN_OBJ_2FC */

s32 InitPAD(u8 *buf0, s32 len0, u8 *buf1, s32 len1);
s32 StartPAD(void);
void StopPAD(void);

#endif /* DH1_GUN_H */
