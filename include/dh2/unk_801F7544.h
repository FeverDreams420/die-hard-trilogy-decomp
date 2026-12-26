#ifndef DH2_UNK_801F7544_H
#define DH2_UNK_801F7544_H

#include "psyq/libgte.h"
#include "task.h"

/* Data of the task gTaskPtrs[1]. */
typedef struct {
    SVECTOR unk0;
    SVECTOR unk8;
    u8 pad10[0x140];
    s16 stopped;
    s16 unk152;
    u32 pathPos;
    u32 waitTime;
    s16 countdown;
    s16 pathDone;
    u8 pad160[0x2A];
    s16 dropSpeed;
    s16 roll;
    s16 rollSpeed;
    s16 dying;
} Unk801F7544;

#endif /* DH2_UNK_801F7544_H */
