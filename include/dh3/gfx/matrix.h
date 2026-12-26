#ifndef DH3_GFX_MATRIX_H
#define DH3_GFX_MATRIX_H

/* Rotation matrices (src/dh3/gfx/matrix.c). */

#include "common.h"
#include "psyq/libgte.h"

MATRIX *func_8002C658(SVECTOR *r, MATRIX *m);
MATRIX *func_8002C880(SVECTOR *r, MATRIX *m);
MATRIX *func_8002CA84(SVECTOR *r, MATRIX *m);
MATRIX *func_8002CCB4(SVECTOR *r, MATRIX *m);
void func_8002CF80(void);
void func_8002CFF8(s16 *pos, s16 tex, s16 z, s16 size, s16 ang);
void func_8002D190(s16 *pos, s16 tex, s16 z, s16 size, s16 ang);

#endif /* DH3_GFX_MATRIX_H */
