#ifndef DH2_UNK_801F7544_H
#define DH2_UNK_801F7544_H

#include "psyq/libgte.h"
#include "task.h"

/* Data of the task D_801F7544. */
typedef struct {
    SVECTOR unk0;
    SVECTOR unk8;
    u8 pad10[0x140];
    s16 unk150;
    s16 unk152;
    u32 unk154;
    u32 unk158;
    s16 unk15C;
    s16 unk15E;
    u8 pad160[0x2A];
    s16 unk18A;
    s16 unk18C;
    s16 unk18E;
    s16 unk190;
} Unk801F7544;

extern struct Task *volatile D_801F7544;

#endif /* DH2_UNK_801F7544_H */
