#ifndef DH1_ENGINE_TASK_H
#define DH1_ENGINE_TASK_H

/* Task list and its memory pools (src/dh1/engine/task.c). */

#include "common.h"
#include "task.h"
#include "dh1/state.h"

extern struct Task *gFreeTasks;
extern s32 gNextTaskId;
extern s16 gPool0MaxSize;
extern s16 gPool2MaxSize;
extern s16 gPool0MinSize;
extern s16 gPool1MaxSize;
extern s16 gPool2MinSize;
extern s16 gPool1MinSize;

struct Task *createTask(void (*fn)(), s16, s16);
struct Task *createTaskAfter(struct Task *parent, void (*fn)(), s16 flags, s16 size);
void removeTasksByFlags(s16);
void runTasks(void);
void removeCurrentTask(void);
struct Task *createTaskBeforePause(void (*fn)(), s16 flags, s16 size);

typedef struct {
    s16 free[3];
    s16 pad;
    u8 used[3][0x80];
    u8 *ptr[3][0x80];
} Pools;

extern Pools gPools;
extern s16 gUnusedBoot0;
extern s16 gUnusedBoot2;
extern s16 gUnusedBoot1;

#endif /* DH1_ENGINE_TASK_H */
