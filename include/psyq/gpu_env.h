#ifndef PSYQ_GPU_ENV_H
#define PSYQ_GPU_ENV_H

#include "psyq/libgpu.h"

/* libgpu state at 0x800A3F44, after the debug print function */
typedef struct {
    u8 type;
    u8 queue;
    u8 debug;
    u8 reverse;
    s16 w, h;
    int busy;
    void (*syncCallback)();
    DRAWENV draw;
    DISPENV disp;
} GpuEnv;

#endif
