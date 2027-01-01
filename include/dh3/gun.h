#ifndef DH3_GUN_H
#define DH3_GUN_H

/* Light-gun and pad library (src/dh3/gun.c). */

#include "common.h"

extern s32 NEWGUN_OBJ_338[6]; /* [0]: dot count latched by NEWGUN_OBJ_2FC */

void StopPAD(void);

#endif /* DH3_GUN_H */
