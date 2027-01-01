#ifndef DH1_GFX_TEX_BASE_H
#define DH1_GFX_TEX_BASE_H

/* The texture table as the field of a struct, for gfx/draw.c and object/scenery.c:
 * they match only in this form. Every other file uses tex_info.h. */

#include "common.h"
#include "dh1/world.h"

extern TexBase gTexInfo;

#endif /* DH1_GFX_TEX_BASE_H */
