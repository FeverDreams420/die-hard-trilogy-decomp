#ifndef DH1_GFX_DRAW_H
#define DH1_GFX_DRAW_H

/* Textured and lit polygons (src/dh1/gfx/draw.c). */

#include "common.h"
#include "dh1/prim.h"

extern void *gNextPrim;
extern PackedFT4 *D_800A30A4;
extern s32 D_800A326C;
extern s32 D_800A3394;

void func_80030154(Face *f);
void func_8003072C(Face *f);
void func_800308F8(Face *f);
void func_80030EA4(Face *f);

#endif /* DH1_GFX_DRAW_H */
