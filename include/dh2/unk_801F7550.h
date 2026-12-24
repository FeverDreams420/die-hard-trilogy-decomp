#ifndef DH2_UNK_801F7550_H
#define DH2_UNK_801F7550_H

#include "types.h"
#include "task.h"

/* Data of the task D_801F7550. */
typedef struct {
    s16 unk0;
    u8 pad2[0xA];
    s16 unkC;
    u8 padE[6];
    s16 unk14;
} Unk801F7550;

extern struct Task *D_801F7550;

#endif /* DH2_UNK_801F7550_H */
