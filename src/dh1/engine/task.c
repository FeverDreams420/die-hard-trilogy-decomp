#include "common.h"
#include "task.h"
#include "dh1/state.h"
#include "dh1/actor/enemy.h"
#include "dh1/engine/task.h"
#include "dh1/main.h"

extern s16 gUnusedBoot0;
extern s16 gUnusedBoot2;
extern s16 gUnusedBoot1;
s32 allocTaskMem(s16);

typedef struct {
    s16 free[3];
    s16 pad;
    u8 used[3][0x80];
    u8 *ptr[3][0x80];
} Pools;

/* One struct here, separate arrays in main.c: each form is needed to match
 * (docs/tu-map.md). */
extern Pools gPools;

struct Task *createTask(void (*fn)(), s16 flags, s16 size) {
    struct Task *t;
    struct Task *next;

    if (gFreeTasks == NULL) {
        return NULL;
    }
    if ((s16)allocTaskMem(size) == 0) {
        return NULL;
    }
    t = gFreeTasks;
    t->func = fn;
    next = t->next;
    gCurTask->next->prev = t;
    t->next = gCurTask->next;
    gCurTask->next = t;
    t->prev = gCurTask;
    t->args[0] = gTaskArgs[0];
    t->args[1] = gTaskArgs[1];
    t->args[2] = gTaskArgs[2];
    gFreeTasks = next;
    t->id = gNextTaskId++;
    t->r = 0xFF;
    t->g = 0xFF;
    t->b = 0xFF;
    t->flags = flags;
    t->cleanup = NULL;
    return t;
}

struct Task *createTaskBeforePause(void (*fn)(), s16 flags, s16 size) {
    struct Task *anchor = gPauseTask;
    struct Task *t;
    struct Task *next;

    if (gFreeTasks == NULL) {
        return NULL;
    }
    if ((s16)allocTaskMem(size) == 0) {
        return NULL;
    }
    t = gFreeTasks;
    t->func = fn;
    next = t->next;
    anchor->prev->next = t;
    t->prev = anchor->prev;
    t->next = anchor;
    anchor->prev = t;
    t->args[0] = gTaskArgs[0];
    t->args[1] = gTaskArgs[1];
    t->args[2] = gTaskArgs[2];
    gFreeTasks = next;
    t->id = gNextTaskId++;
    t->flags = flags;
    t->cleanup = NULL;
    t->r = 0x80;
    t->g = 0x80;
    t->b = 0x80;
    return t;
}

struct Task *createTaskAfter(struct Task *parent, void (*fn)(), s16 flags, s16 size) {
    struct Task *t;
    struct Task *next;

    if (gFreeTasks == NULL) {
        return NULL;
    }
    if ((s16)allocTaskMem(size) == 0) {
        return NULL;
    }
    t = gFreeTasks;
    t->func = fn;
    next = t->next;
    parent->next->prev = t;
    t->next = parent->next;
    parent->next = t;
    t->prev = parent;
    t->args[0] = gTaskArgs[0];
    t->args[1] = gTaskArgs[1];
    t->args[2] = gTaskArgs[2];
    gFreeTasks = next;
    t->id = gNextTaskId++;
    t->flags = flags;
    t->cleanup = NULL;
    t->r = 0;
    t->g = 200;
    t->b = 0xFF;
    return t;
}

void removeCurrentTask(void) {
    struct Task *t;
    struct Task *next;

    switch (gCurTask->pool) {
    case -1:
        break;
    case 0:
    case 1:
        gPools.used[0][gCurTask->slot] = 0;
        gPools.free[0]++;
        break;
    case 2:
        gPools.used[1][gCurTask->slot] = 0;
        gPools.free[1]++;
        break;
    case 3:
        gPools.used[2][gCurTask->slot] = 0;
        gPools.free[2]++;
        break;
    }
    gCurTask->pool = 0xFF;
    gCurTask->slot = 0xFF;
    t = gCurTask;
    t->vals = 3;
    t->prev->next = t->next;
    t->next->prev = t->prev;
    next = gFreeTasks;
    gFreeTasks = t;
    t->next = next;
    gCurTask = t->prev;
}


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

void runTasks(void) {
    initTasks();
    gCurTask->r = 0xFF;
    gCurTask->g = 0xFF;
    gCurTask->b = 0;
    gUnusedInit0 = 0;
    gUnusedInit1 = 0;
    gUnusedInit2 = 0;
    gUnusedBoot0 = 0;
    gUnusedBoot1 = 0;
    gUnusedBoot2 = 0;
    gCurTask->func = titleInitTask;
    for (;;) {
        gCurTask->func();
        gTaskBarPos += 5;
        gCurTask = gCurTask->next;
    }
}

void runTask(struct Task *task) {
    struct Task *saved = gCurTask;

    gCurTask = task;
    task->func();
    gCurTask = saved;
}

s32 allocTaskMem(s16 size) {
    struct Task *t = gFreeTasks;
    s16 i;

    if (size == 0) {
        t->vals = 3;
        t->pool = 0xFF;
        t->slot = 0xFF;
        return -1;
    }
    if (size <= gPoolInfo.size[2] && gPools.free[2] != 0) {
        for (i = 0; i < gPoolInfo.count[2]; i++) {
            if (gPools.used[2][i] == 0) {
                gPools.used[2][i] = 0xFF;
                gPools.free[2]--;
                t->vals = gPools.ptr[2][i];
                t->pool = 3;
                t->slot = i;
                if (gPool2MaxSize < size) {
                    gPool2MaxSize = size;
                }
                if (size < gPool2MinSize) {
                    gPool2MinSize = size;
                }
                return -1;
            }
        }
    }
    if (size <= gPoolInfo.size[1] && gPools.free[1] != 0) {
        for (i = 0; i < gPoolInfo.count[1]; i++) {
            if (gPools.used[1][i] == 0) {
                gPools.used[1][i] = 0xFF;
                gPools.free[1]--;
                t->vals = gPools.ptr[1][i];
                t->pool = 2;
                t->slot = i;
                if (gPool1MaxSize < size) {
                    gPool1MaxSize = size;
                }
                if (size < gPool1MinSize) {
                    gPool1MinSize = size;
                }
                return -1;
            }
        }
    }
    if (size <= gPoolInfo.size[0] && gPools.free[0] != 0) {
        for (i = gPoolInfo.count[0] - 1; i > 0; i--) {
            if (gPools.used[0][i] == 0) {
                gPools.used[0][i] = 0xFF;
                gPools.free[0]--;
                t->vals = gPools.ptr[0][i];
                t->pool = 1;
                t->slot = i;
                if (gPool0MaxSize < size) {
                    gPool0MaxSize = size;
                }
                if (size < gPool0MinSize) {
                    gPool0MinSize = size;
                }
                return -1;
            }
        }
    }
    return 0;
}
