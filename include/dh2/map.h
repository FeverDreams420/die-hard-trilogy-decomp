#ifndef DH2_MAP_H
#define DH2_MAP_H

/* Map drawing and credits: declared here for other files (src/dh2/map.c). */

#include "common.h"
#include "psyq/libgte.h"

void openVblankEvent(void);
void closeVblankEvent(void);
void saveCamera(void);
s16 drawModel(void *a, SVECTOR *b, SVECTOR *c, s32 d);
void updateViewMatrix(void);

#endif /* DH2_MAP_H */
