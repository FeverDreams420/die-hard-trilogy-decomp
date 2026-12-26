#ifndef DH2_GFX_MESH_H
#define DH2_GFX_MESH_H

/* Model loading and lookup (src/dh2/gfx/mesh.c). */

#include "common.h"
#include "dh2/game_types.h"
#include "psyq/libgte.h"

void func_80031B9C(void);
void func_80031C00(Unk80031C00 *o);
void turnQuadUpright(SVECTOR **v);
void func_80032E50(s32 *p);
s16 func_80032EEC(s32 v, s16 dir, s32 step);

#endif /* DH2_GFX_MESH_H */
