#ifndef DH3_GFX_FLAT_POLY_H
#define DH3_GFX_FLAT_POLY_H

/* Flat polygons (src/dh3/gfx/flat_poly.c). */

#include "common.h"
#include "psyq/libgte.h"

void shadeFlatMesh();
void drawFlatMeshGradient(Unk8005F7EC_Prim *p, s32 x, s32 y, SVECTOR *rot, s32 scale, u8 *a, u8 *b);
void func_8005FFCC(void *p);

#endif /* DH3_GFX_FLAT_POLY_H */
