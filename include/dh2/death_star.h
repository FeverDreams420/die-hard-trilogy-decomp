#ifndef DH2_DEATH_STAR_H
#define DH2_DEATH_STAR_H

#include "types.h"

/* Data of the task deathStarTask, a ring of 16 segments around the middle of
 * the screen: angle of each corner, inner and outer radius, and how fast each
 * radius grows. angle turns the ring by spin a frame and level fades it. */
typedef struct {
    s16 angles[16];
    s16 innerRadii[16];
    s16 outerRadii[16];
    s16 innerSpeeds[16];
    s16 outerSpeeds[16];
    s16 angle;
    s16 spin;
    s16 level;
    s16 delay;
} DeathStar;

#endif /* DH2_DEATH_STAR_H */
