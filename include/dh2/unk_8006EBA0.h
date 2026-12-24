#ifndef DH2_UNK_8006EBA0_H
#define DH2_UNK_8006EBA0_H

#include "types.h"

/* Data of the task func_8006EBA0, a ring of 16 segments around the middle of
 * the screen: angle of each corner, inner and outer radius, and how fast each
 * radius grows. unkA0 turns the ring by unkA2 a frame and unkA4 fades it. */
typedef struct {
    s16 unk0[16];
    s16 unk20[16];
    s16 unk40[16];
    s16 unk60[16];
    s16 unk80[16];
    s16 unkA0;
    s16 unkA2;
    s16 unkA4;
    s16 unkA6;
} Unk8006EBA0;

#endif /* DH2_UNK_8006EBA0_H */
