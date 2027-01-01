#ifndef DH1_OBJECT_SCENERY_H
#define DH1_OBJECT_SCENERY_H

/* Objects placed on the map (src/dh1/object/scenery.c). */

#include "common.h"
#include "psyq/libgte.h"
#include "dh1/object.h"

typedef struct {
    s16 a, b, c;
    u8 hit;
    u8 pad;
} ShardTri;

typedef struct {
    s16 x;
    s16 z;
    s16 angle;
} DoorPlace;

typedef struct {
    s16 angle;
    s16 dir;
    s16 state;
} DoorStart;

extern u32 *gCurOt;
extern PairOffsets gExplosiveModels;
extern s16 gDrawOffscreen;
extern u8 *gDoorModels[];
extern ShardTri gShardTris[];
extern DoorPlace gDoorPlaces[];
extern DoorStart gDoorStarts[];

void drawSkeleton(SVECTOR *pos, SVECTOR *rot, s16 color);
void *loadModel(void *, void *);
s32 drawModel(ModelInst *obj, s16 mode);

#endif /* DH1_OBJECT_SCENERY_H */
