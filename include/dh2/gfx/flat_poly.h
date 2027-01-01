#ifndef DH2_GFX_FLAT_POLY_H
#define DH2_GFX_FLAT_POLY_H

/* Flat polygons (src/dh2/gfx/flat_poly.c). */

#include "common.h"
#include "dh2/vec.h"
#include "dh2/game_types.h"

typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 pad;
} GradientStep;

typedef struct {
    s16 w;
    s16 h;
    u8 pad4[0x6C];
} MenuDrawEnv;

extern s16 gMaxVertexDist;
extern s16 gMinVertexDist;
extern GradientStep gGradient[];
extern MenuDrawEnv gDrawEnvSizes[];

void shadeFlatMesh(FlatModel *m);
void drawFlatMeshGradient();

#endif /* DH2_GFX_FLAT_POLY_H */
