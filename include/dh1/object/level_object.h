#ifndef DH1_OBJECT_LEVEL_OBJECT_H
#define DH1_OBJECT_LEVEL_OBJECT_H

/* Doors, lifts and other objects with their own behaviour (src/dh1/object/level_object.c). */

#include "common.h"
#include "psyq/libgte.h"
#include "task.h"
#include "dh1/object.h"
#include "dh1/vec.h"

extern s16 gLevelObjectCount;
extern s16 gPickupEvents[];
/* A one-member struct rather than a volatile pointer: some functions match
 * only without volatile, others only with it, and the struct suits both
 * (docs/tu-map.md). */
extern struct {
    struct Task *task;
} gPlayerTask; /* the player */
extern struct Task *gNoiseTask; /* its data is a NoiseList */

void createNoiseList(void);
void addNoise(SVECTOR *v, s16 loudness);
s16 findNoise(SVECTOR *from, s16 range);
void removePlacedPickups(void);
s32 open(char *name, s32 mode);

#endif /* DH1_OBJECT_LEVEL_OBJECT_H */
