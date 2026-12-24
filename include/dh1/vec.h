#ifndef DH1_VEC_H
#define DH1_VEC_H

/* Small position and table types shared by the DH1 files. */

#include "common.h"
#include "psyq/libgte.h"

typedef struct {
    int *p;
    int pad[3];
} Entry16;

typedef struct {
    u8 c[4];
} Color4;

#endif /* DH1_VEC_H */
