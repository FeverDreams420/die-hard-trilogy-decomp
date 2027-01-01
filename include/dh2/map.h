#ifndef DH2_MAP_H
#define DH2_MAP_H

/* Map drawing and credits: declared here for other files (src/dh2/map.c). */

#include "common.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"

void openVblankEvent(void);
void closeVblankEvent(void);
void saveCamera(void);
s16 drawModel(void *a, SVECTOR *b, SVECTOR *c, s32 d);
void updateViewMatrix(void);

/* One draw environment per map view, picked by DrawStep.drawEnv. */
typedef struct {
    DRAWENV env;
    u8 pad5C[0x14];
} MapScreen;

extern MapScreen gDrawEnvs[];

#endif /* DH2_MAP_H */
