#ifndef DH1_LEVEL_FLOOR_INTRO_H
#define DH1_LEVEL_FLOOR_INTRO_H

/* Camera move to the level's floor before it starts (src/dh1/level/floor_intro.c). */

#include "common.h"
#include "psyq/libgte.h"
#include "dh1/prim.h"

extern SVECTOR gCameraPos;
extern SVECTOR gCameraRot;
extern u16 gIntroFloorHeights[];
extern void (*gIntroWireFuncs[])(ModelFace *item, u8 c);
extern void (*gIntroFlatFuncs[])(ModelFace *item, u8 c);

void createFloorIntro(void);

#endif /* DH1_LEVEL_FLOOR_INTRO_H */
