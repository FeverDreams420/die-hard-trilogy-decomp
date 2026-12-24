#ifndef DH1_GFX_GTE_H
#define DH1_GFX_GTE_H

/* GTE helpers, hand-written assembly in the original (src/dh1/gfx/gte.c). */

#include "common.h"

s32 gteMaxSz3(void);
s32 func_80029334(void);
s32 gteMaxSz4(void);
s32 gteMinSz4(void);
int lerp12(s32 a, s32 b, s32 t);

#endif /* DH1_GFX_GTE_H */
