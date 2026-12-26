#ifndef DH2_UNK_801F7550_H
#define DH2_UNK_801F7550_H

#include "types.h"
#include "task.h"

/* Data of the task gTaskPtrs[4]. */
typedef struct {
    s16 menuOpen;
    u8 pad2[0xA];
    s16 route;
    u8 padE[6];
    s16 mode;
} Unk801F7550;

#endif /* DH2_UNK_801F7550_H */
