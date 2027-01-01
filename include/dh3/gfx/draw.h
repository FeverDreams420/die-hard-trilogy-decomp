#ifndef DH3_GFX_DRAW_H
#define DH3_GFX_DRAW_H

/* Polygon drawing (src/dh3/gfx/draw.c). */

#include "common.h"
#include "dh3/game_types.h"
#include "packed_prim.h"

extern s32 gUprightFrame;
extern s16 gUprightDy;
extern s16 gUprightDx;
extern s16 gUprightTexOfs;

void drawShadowQuad(FlatPrim *q, s16 z);
void skipModelFace(void);
u8 getGlowShade(s32 z);
void drawQuadClamped(MapFaceUv *f);
void drawTriClamped(MapFaceUv *f, PackedFT3 *prim);

#endif /* DH3_GFX_DRAW_H */
