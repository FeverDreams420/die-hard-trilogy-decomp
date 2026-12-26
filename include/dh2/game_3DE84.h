#ifndef DH2_GAME_3DE84_H
#define DH2_GAME_3DE84_H

/* Shared by src/dh2/game_3DE84.c. */

#include "common.h"
#include "psyq/libgte.h"
#include "dh2/game_types.h"

void getFaceCenter();
void projectPoint(SVECTOR *pos, s16 *sxy);
Unk8002B728_Face *findFloorFace(SVECTOR *);
void func_80046498(void);
s16 func_80046658(void);

#endif /* DH2_GAME_3DE84_H */
