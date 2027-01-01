#ifndef DH1_ENGINE_EXE_LOAD_H
#define DH1_ENGINE_EXE_LOAD_H

/* Loading of the next EXE (src/dh1/engine/exe_load.c). */

#include "common.h"

typedef struct {
    u32 pc0;
    u32 gp0;
    u32 t_addr;
    u32 t_size;
    u32 d_addr;
    u32 d_size;
    u32 b_addr;
    u32 b_size;
    u32 s_addr;
    u32 s_size;
    u32 sp, fp, gp, ret, base;
} EXEC;

typedef struct {
    char key[8];
    u32 text;
    u32 data;
    EXEC exec;
    char title[60];
} XF_HDR;

extern XF_HDR gNextExeHeader;

void startNextExe(s16);

#endif /* DH1_ENGINE_EXE_LOAD_H */
