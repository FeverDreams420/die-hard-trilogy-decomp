#ifndef DH3_GFX_MATRIX_H
#define DH3_GFX_MATRIX_H

/* Rotation matrices (src/dh3/gfx/matrix.c). */

#include "common.h"
#include "psyq/libgte.h"

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SinkEntry;

typedef struct {
    SinkEntry *ent;
} SinkState;

extern SinkState gMapVerts;
extern s32 gMapVertCount;

MATRIX *rotMatrixZYX(SVECTOR *r, MATRIX *m);
MATRIX *rotMatrixYZX(SVECTOR *r, MATRIX *m);
MATRIX *setViewRotation(SVECTOR *r, MATRIX *m);
MATRIX *rotMatrixXYZ(SVECTOR *r, MATRIX *m);
void sinkCityInitTask(void);
void drawRotatedTile(s16 *pos, s16 tex, s16 z, s16 size, s16 ang);
void drawRotatedSprite(s16 *pos, s16 tex, s16 z, s16 size, s16 ang);

#endif /* DH3_GFX_MATRIX_H */
