#ifndef DH2_GAME_3DE84_H
#define DH2_GAME_3DE84_H

/* Shared by src/dh2/game_3DE84.c. */

#include "common.h"
#include "psyq/libgte.h"
#include "dh2/game_types.h"

extern CameraKind gCameraKinds[];

void getFaceCenter();
void projectPoint(SVECTOR *pos, s16 *sxy);
CollisionFace *findFloorFace(SVECTOR *);
void startPlayTask(void);
s16 isAnyPressed(void);

#endif /* DH2_GAME_3DE84_H */
