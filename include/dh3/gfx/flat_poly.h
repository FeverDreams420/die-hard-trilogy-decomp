#ifndef DH3_GFX_FLAT_POLY_H
#define DH3_GFX_FLAT_POLY_H

/* Flat polygons (src/dh3/gfx/flat_poly.c). */

#include "common.h"
#include "psyq/libgte.h"
#include "dh3/game_types.h"

extern s16 gMaxVertexDist;
extern s16 gMinVertexDist;

void shadeFlatMesh();
void drawFlatMeshGradient(FlatPrim *p, s32 x, s32 y, SVECTOR *rot, s32 scale, u8 *a, u8 *b);
void playBigCrash(void *p);

#endif /* DH3_GFX_FLAT_POLY_H */
