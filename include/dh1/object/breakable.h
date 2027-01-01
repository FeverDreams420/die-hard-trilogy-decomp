#ifndef DH1_OBJECT_BREAKABLE_H
#define DH1_OBJECT_BREAKABLE_H

/* Breakable objects and their debris (src/dh1/object/breakable.c). */

#include "common.h"
#include "dh1/object.h"

extern u8 *gModel82;
extern ModelRef gModel16;
extern u8 *gModel58;
extern DVECTOR gBrokenPanelUvs[8][4];
extern DVECTOR gBrokenPanelVerts[8][4];

void breakWallPanel(LevelObject *obj, SVECTOR *push);
void shedFace(LevelObject *obj);

#endif /* DH1_OBJECT_BREAKABLE_H */
