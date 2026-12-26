#ifndef DH2_GFX_MATRIX_H
#define DH2_GFX_MATRIX_H

/* Rotation matrices (src/dh2/gfx/matrix.c). */

#include "common.h"
#include "psyq/libgte.h"

MATRIX *rotMatrixZYX(SVECTOR *r, MATRIX *m);
MATRIX *rotMatrixYZX(SVECTOR *r, MATRIX *m);
MATRIX *setViewRotation(SVECTOR *r, MATRIX *m);
MATRIX *setViewRotationRolled(SVECTOR *rot, MATRIX *m);
MATRIX *rotMatrixXYZ(SVECTOR *r, MATRIX *m);

#endif /* DH2_GFX_MATRIX_H */
