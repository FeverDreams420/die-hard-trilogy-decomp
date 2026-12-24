#ifndef DH1_OBJECT_LEVEL_OBJECT_H
#define DH1_OBJECT_LEVEL_OBJECT_H

/* Doors, lifts and other objects with their own behaviour (src/dh1/object/level_object.c). */

#include "common.h"
#include "psyq/libgte.h"
#include "task.h"
#include "dh1/object.h"
#include "dh1/vec.h"

extern s16 D_800A3074;
extern s16 D_800A61D0[];
/* A one-member struct rather than a volatile pointer: some functions match
 * only without volatile, others only with it, and the struct suits both
 * (docs/tu-map.md). */
extern struct {
    struct Task *task;
} D_801F7D50; /* the player */
extern struct Task *D_801F7D70; /* its data is a NoiseList */

void func_800569DC(void);
void func_80056ADC(SVECTOR *v, s16 arg1);
s16 func_80056B8C(SVECTOR *from, s16 range);
void func_80058788(void);
s32 open(char *name, s32 mode);

#endif /* DH1_OBJECT_LEVEL_OBJECT_H */
