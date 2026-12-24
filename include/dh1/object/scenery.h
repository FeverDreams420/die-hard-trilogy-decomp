#ifndef DH1_OBJECT_SCENERY_H
#define DH1_OBJECT_SCENERY_H

/* Objects placed on the map (src/dh1/object/scenery.c). */

#include "common.h"
#include "psyq/libgte.h"
#include "dh1/object.h"

extern u32 *gCurOt;
extern PairOffsets gExplosiveModels;
extern s16 gDrawOffscreen;

void drawSkeleton(SVECTOR *pos, SVECTOR *rot, s16 color);
void *loadModel(void *, void *);
s32 drawModel(ModelInst *obj, s16 mode);

#endif /* DH1_OBJECT_SCENERY_H */
