#ifndef DH1_GFX_DRAW_H
#define DH1_GFX_DRAW_H

/* Textured and lit polygons (src/dh1/gfx/draw.c). */

#include "common.h"
#include "dh1/prim.h"

extern void *gNextPrim;
extern Unk8002CE64_Prim *D_800A30A4;
extern s32 D_800A326C;
extern s32 D_800A3394;

void func_80030154(Unk8002DB90_Face *f);
void func_8003072C(Unk8002DB90_Face *f);
void func_800308F8(Unk8002DB90_Face *f);
void func_80030EA4(Unk8002DB90_Face *f);

#endif /* DH1_GFX_DRAW_H */
