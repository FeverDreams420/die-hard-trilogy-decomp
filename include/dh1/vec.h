#ifndef DH1_VEC_H
#define DH1_VEC_H

/* Small position and table types shared by the DH1 files. */

#include "common.h"
#include "psyq/libgte.h"

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} Vec16;

typedef struct {
    int *p;
    int pad[3];
} Entry16;

typedef struct {
    s16 x;
    s16 pad2;
    s16 z;
} Unk80043930;

typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
} Vec32;

#endif /* DH1_VEC_H */
