#ifndef DH2_EFFECT_EFFECT_H
#define DH2_EFFECT_EFFECT_H

/* Effects (src/dh2/effect/effect.c). */

#include "common.h"
#include "dh2/vec.h"
#include "psyq/libgte.h"

s16 stretchUp(s16 v, s16 a, s16 b);
void createFireball(SVECTOR *v);
void initWobble(void);
void updateWobble(s16 *angle, s16 *speed);
void createSmokeWisps(Unk8002A35C *pos);

#endif /* DH2_EFFECT_EFFECT_H */
