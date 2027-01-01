#ifndef DH1_GFX_TEX_INFO_H
#define DH1_GFX_TEX_INFO_H

/* The texture table. gfx/draw.c and object/scenery.c read it through a struct
 * instead (tex_base.h); include only one of the two. */

#include "common.h"
#include "dh1/world.h"

extern PackedTex *gTexInfo;

#endif /* DH1_GFX_TEX_INFO_H */
