#ifndef DH1_EFFECT_PARTICLE_H
#define DH1_EFFECT_PARTICLE_H

/* Particles (src/dh1/effect/particle.c). */

#include "common.h"
#include "psyq/libgte.h"

extern u16 gButtonMaps[][16];

void createBloodSpray(SVECTOR *pos, s32 height, s16 amount);
u16 remapButtons();

#endif /* DH1_EFFECT_PARTICLE_H */
