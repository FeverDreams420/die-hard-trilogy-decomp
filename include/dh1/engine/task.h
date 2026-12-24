#ifndef DH1_ENGINE_TASK_H
#define DH1_ENGINE_TASK_H

/* Task list and its memory pools (src/dh1/engine/task.c). */

#include "common.h"
#include "task.h"
#include "dh1/state.h"

extern struct Task *gFreeTasks;
extern s32 D_800A2F7C;
extern s16 D_800A31BC;
extern s16 D_800A31EC;
extern s16 D_800A330C;
extern s16 D_800A3314;
extern s16 D_800A332C;
extern s16 D_800A3484;

struct Task *createTask(void (*fn)(), s16, s16);
struct Task *func_80021454(struct Task *parent, void (*fn)(), s16 flags, s16 size);
void removeTasksByFlags(s16);
void func_8002174C(void);
void removeCurrentTask(void);
struct Task *func_80021358(void (*fn)(), s16 flags, s16 size);

#endif /* DH1_ENGINE_TASK_H */
