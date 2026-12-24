#ifndef DH1_GFX_DRAW_H
#define DH1_GFX_DRAW_H

/* Textured and lit polygons (src/dh1/gfx/draw.c). */

#include "common.h"
#include "dh1/prim.h"

extern void *gNextPrim;
extern PackedFT4 *gNextShadedFT4;
extern s32 gOtz;
extern s32 gGteFlag;

void drawNearPanelSemi(Face *f);
void drawFarPanelSemi(Face *f);
void drawNearPanel(Face *f);
void drawFarPanel(Face *f);

#endif /* DH1_GFX_DRAW_H */
