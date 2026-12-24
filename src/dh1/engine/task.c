#include "common.h"
#include "task.h"
#include "dh1/state.h"
#include "dh1/actor/enemy.h"
#include "dh1/engine/task.h"
#include "dh1/main.h"

extern s16 D_800A3294;
extern s16 D_800A32BC;
extern s16 D_800A33CC;
s32 func_8002186C(s16);

typedef struct {
    s16 free[3];
    s16 pad;
    u8 used[3][0x80];
    u8 *ptr[3][0x80];
} Pools;

/* One struct here, separate arrays in main.c: each form is needed to match
 * (docs/tu-map.md). */
extern Pools D_801F759C;

Unk8003BA6C_Task *createTask(void (*fn)(), s16 flags, s16 size) {
    struct Task *t;
    struct Task *next;

    if (gFreeTasks == NULL) {
        return NULL;
    }
    if ((s16)func_8002186C(size) == 0) {
        return NULL;
    }
    t = gFreeTasks;
    t->func = fn;
    next = t->next;
    gCurTask->next->prev = t;
    t->next = gCurTask->next;
    gCurTask->next = t;
    t->prev = gCurTask;
    t->unk14 = D_800A305C[0];
    t->unk16 = D_800A305C[1];
    t->unk18 = D_800A305C[2];
    gFreeTasks = next;
    t->id = D_800A2F7C++;
    t->unk28 = 0xFF;
    t->unk29 = 0xFF;
    t->unk2A = 0xFF;
    t->flags = flags;
    t->cleanup = NULL;
    return (Unk8003BA6C_Task *)t;
}

struct Task *func_80021358(void (*fn)(), s16 flags, s16 size) {
    struct Task *anchor = D_801F7D6C;
    struct Task *t;
    struct Task *next;

    if (gFreeTasks == NULL) {
        return NULL;
    }
    if ((s16)func_8002186C(size) == 0) {
        return NULL;
    }
    t = gFreeTasks;
    t->func = fn;
    next = t->next;
    anchor->prev->next = t;
    t->prev = anchor->prev;
    t->next = anchor;
    anchor->prev = t;
    t->unk14 = D_800A305C[0];
    t->unk16 = D_800A305C[1];
    t->unk18 = D_800A305C[2];
    gFreeTasks = next;
    t->id = D_800A2F7C++;
    t->flags = flags;
    t->cleanup = NULL;
    t->unk28 = 0x80;
    t->unk29 = 0x80;
    t->unk2A = 0x80;
    return t;
}

struct Task *func_80021454(struct Task *parent, void (*fn)(), s16 flags, s16 size) {
    struct Task *t;
    struct Task *next;

    if (gFreeTasks == NULL) {
        return NULL;
    }
    if ((s16)func_8002186C(size) == 0) {
        return NULL;
    }
    t = gFreeTasks;
    t->func = fn;
    next = t->next;
    parent->next->prev = t;
    t->next = parent->next;
    parent->next = t;
    t->prev = parent;
    t->unk14 = D_800A305C[0];
    t->unk16 = D_800A305C[1];
    t->unk18 = D_800A305C[2];
    gFreeTasks = next;
    t->id = D_800A2F7C++;
    t->flags = flags;
    t->cleanup = NULL;
    t->unk28 = 0;
    t->unk29 = 200;
    t->unk2A = 0xFF;
    return t;
}

void removeCurrentTask(void) {
    struct Task *t;
    struct Task *next;

    switch (gCurTask->unk2E) {
    case -1:
        break;
    case 0:
    case 1:
        D_801F759C.used[0][gCurTask->unk2F] = 0;
        D_801F759C.free[0]++;
        break;
    case 2:
        D_801F759C.used[1][gCurTask->unk2F] = 0;
        D_801F759C.free[1]++;
        break;
    case 3:
        D_801F759C.used[2][gCurTask->unk2F] = 0;
        D_801F759C.free[2]++;
        break;
    }
    gCurTask->unk2E = 0xFF;
    gCurTask->unk2F = 0xFF;
    t = gCurTask;
    t->vals = (Unk800A317CVals *)3;
    t->prev->next = t->next;
    t->next->prev = t->prev;
    next = gFreeTasks;
    gFreeTasks = t;
    t->next = next;
    gCurTask = t->prev;
}

extern void removeCurrentTask(void);

void removeTasksByFlags(s16 mask) {
    struct Task *cur = gCurTask;

    for (gCurTask = cur->next; gCurTask != cur; gCurTask = gCurTask->next) {
        if (mask & gCurTask->flags) {
            if (gCurTask->cleanup != NULL) {
                gCurTask->cleanup();
            }
            removeCurrentTask();
        }
    }
    gCurTask = cur;
}

void func_8002174C(void) {
    func_80020F08();
    gCurTask->unk28 = 0xFF;
    gCurTask->unk29 = 0xFF;
    gCurTask->unk2A = 0;
    D_800A3414 = 0;
    D_800A2F34 = 0;
    D_800A3454 = 0;
    D_800A3294 = 0;
    D_800A33CC = 0;
    D_800A32BC = 0;
    gCurTask->func = func_8001EA74;
    for (;;) {
        gCurTask->func();
        D_800A3014 += 5;
        gCurTask = gCurTask->next;
    }
}

void func_8002182C(struct Task *task) {
    struct Task *saved = gCurTask;

    gCurTask = task;
    task->func();
    gCurTask = saved;
}

s32 func_8002186C(s16 size) {
    struct Task *t = gFreeTasks;
    s16 i;

    if (size == 0) {
        t->vals = (Unk800A317CVals *)3;
        t->unk2E = 0xFF;
        t->unk2F = 0xFF;
        return -1;
    }
    if (size <= D_801D20B4.size[2] && D_801F759C.free[2] != 0) {
        for (i = 0; i < D_801D20B4.count[2]; i++) {
            if (D_801F759C.used[2][i] == 0) {
                D_801F759C.used[2][i] = 0xFF;
                D_801F759C.free[2]--;
                t->vals = (Unk800A317CVals *)D_801F759C.ptr[2][i];
                t->unk2E = 3;
                t->unk2F = i;
                if (D_800A31EC < size) {
                    D_800A31EC = size;
                }
                if (size < D_800A332C) {
                    D_800A332C = size;
                }
                return -1;
            }
        }
    }
    if (size <= D_801D20B4.size[1] && D_801F759C.free[1] != 0) {
        for (i = 0; i < D_801D20B4.count[1]; i++) {
            if (D_801F759C.used[1][i] == 0) {
                D_801F759C.used[1][i] = 0xFF;
                D_801F759C.free[1]--;
                t->vals = (Unk800A317CVals *)D_801F759C.ptr[1][i];
                t->unk2E = 2;
                t->unk2F = i;
                if (D_800A3314 < size) {
                    D_800A3314 = size;
                }
                if (size < D_800A3484) {
                    D_800A3484 = size;
                }
                return -1;
            }
        }
    }
    if (size <= D_801D20B4.size[0] && D_801F759C.free[0] != 0) {
        for (i = D_801D20B4.count[0] - 1; i > 0; i--) {
            if (D_801F759C.used[0][i] == 0) {
                D_801F759C.used[0][i] = 0xFF;
                D_801F759C.free[0]--;
                t->vals = (Unk800A317CVals *)D_801F759C.ptr[0][i];
                t->unk2E = 1;
                t->unk2F = i;
                if (D_800A31BC < size) {
                    D_800A31BC = size;
                }
                if (size < D_800A330C) {
                    D_800A330C = size;
                }
                return -1;
            }
        }
    }
    return 0;
}
