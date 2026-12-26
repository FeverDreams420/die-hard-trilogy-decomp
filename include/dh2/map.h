#ifndef DH2_MAP_H
#define DH2_MAP_H

/* Map drawing and credits: declared here for other files (src/dh2/map.c). */

#include "common.h"
#include "psyq/libgte.h"

void openVblankEvent(void);
void closeVblankEvent(void);
void func_8001EB8C(void);
s16 func_8001F90C(void *a, SVECTOR *b, SVECTOR *c, s32 d);
void updateViewMatrix(void);

#endif /* DH2_MAP_H */
