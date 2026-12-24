#ifndef DH1_GUN_H
#define DH1_GUN_H

/* Light-gun and pad library (src/dh1/gun.c). */

#include "common.h"

void InitPAD(u8 *bufA, s32 lenA, u8 *bufB, s32 lenB);
long StartPAD(void);
void StopPAD(void);

#endif /* DH1_GUN_H */
