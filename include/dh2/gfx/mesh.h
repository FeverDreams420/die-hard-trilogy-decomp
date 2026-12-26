#ifndef DH2_GFX_MESH_H
#define DH2_GFX_MESH_H

/* Model loading and lookup (src/dh2/gfx/mesh.c). */

#include "common.h"
#include "dh2/game_types.h"
#include "psyq/libgte.h"

void resetLevel(void);
void getModelBox(Unk80031C00 *o);
void turnQuadUpright(SVECTOR **v);
void dimFace(s32 *p);
s16 stepBack(s32 v, s16 dir, s32 step);

#endif /* DH2_GFX_MESH_H */
