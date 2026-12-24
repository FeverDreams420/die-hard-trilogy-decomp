#ifndef DH2_MARKER_H
#define DH2_MARKER_H

#include "psyq/libgte.h"

/* Data of the task D_801F7598, which draws markers over targets. Each frame
 * func_800705A0 adds up to 16 targets (position, unk8A, id of the target's
 * task); func_800702F0 points to unkF4 from the edge of the screen after it
 * has been off screen for 15 calls. */
typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 pad6[2];
    SVECTOR unk8[16];
    s16 unk88;
    s16 unk8A[16];
    s16 unkAA;
    s16 unkAC;
    s16 padAE;
    s32 unkB0;
    s32 unkB4[16];
    SVECTOR unkF4;
    s16 unkFC;
} Unk80070C08;

#endif /* DH2_MARKER_H */
