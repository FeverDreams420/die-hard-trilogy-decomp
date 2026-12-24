#ifndef DH1_OBJECT_SCENERY_H
#define DH1_OBJECT_SCENERY_H

/* Objects placed on the map (src/dh1/object/scenery.c). */

#include "common.h"
#include "psyq/libgte.h"
#include "dh1/object.h"

extern u32 *gCurOt;
extern Unk800358F0_Tbl D_800A2A88;
extern s16 D_800A3224;

void func_80031ED0(SVECTOR *pos, SVECTOR *rot, s16 color);
void *func_8003219C(void *, void *);
s32 func_80032344(Unk80032344 *obj, s16 mode);

#endif /* DH1_OBJECT_SCENERY_H */
