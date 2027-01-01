#ifndef DH2_GFX_BACKDROP_H
#define DH2_GFX_BACKDROP_H

/* Backdrops (src/dh2/gfx/backdrop.c). */

#include "common.h"
#include "psyq/libgte.h"

extern SVECTOR gBackdropVerts[4];
extern SVECTOR gSkyQuad[2];

void skyTask(void);

#endif /* DH2_GFX_BACKDROP_H */
