#ifndef DH1_CD_H
#define DH1_CD_H

/* CD file records used by DH1. */

#include "common.h"
#include "psyq/libcd.h"

typedef struct {
    CdlLOC pos;
    u32 size;
    char name[16];
} CdlFILE;

typedef struct {
    u8 loc[4];
    s32 size;
    u8 pad8[0x10];
} CdFileEntry;

#endif /* DH1_CD_H */
