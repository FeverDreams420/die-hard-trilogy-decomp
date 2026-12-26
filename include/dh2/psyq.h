#ifndef DH2_PSYQ_H
#define DH2_PSYQ_H

/* PsyQ library functions whose names are not known (src/dh2/psyq.c). */

#include "common.h"
#include "psyq/libgte.h"

MATRIX *TransMatrix(MATRIX *m, VECTOR *v);
void SetGeomScreen(s32 a);

#endif /* DH2_PSYQ_H */
