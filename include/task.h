#ifndef TASK_H
#define TASK_H

/* Task list entry shared by the DH2 and DH3 engines. */

#include "common.h"

struct Task {
    void (*func)(void);
    void (*saved)(void);
    void (*cleanup)(void);
    struct Task *next;
    struct Task *prev;
    s16 args[3]; /* copied from D_800A305C when the task starts */
    char pad1A[2];
    void *vals; /* the task's own data */
    s32 id;
    s32 flags;
    u8 r, g, b; /* only written; a color for each kind of task */
    u8 pad2B;
    s16 offscreenTime;
    u8 pool; /* where vals comes from: 1 to 3, 0xFF for none */
    u8 slot;
};

#endif
