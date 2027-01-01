#ifndef DH2_ENGINE_SYSTEM_H
#define DH2_ENGINE_SYSTEM_H

/* Start-up, tasks and frame handling (src/dh2/engine/system.c). */

#include "common.h"
#include "psyq/libgte.h"
#include "task.h"
#include "dh2/dh2.h"
#include "dh2/game_types.h"

extern s32 getFileSize(s32 n);

/* s16 in map.c. */
int lerp12(s32 a, s32 b, s32 t);

void *getPackEntry(void *data, s16 i);
u32 getPackEntrySize(void *data, s16 i);
void loadFileTask(void);
void startFileLoad(void *, s32);
struct Task *createTaskFirst(void (*fn)(), s16 size);
void removeTasksByFlags(s16 mask);
void runTask(struct Task *task);
void flushICache(void);
void resetGeomOffset(void);
void createFrameTask(void);
void latchPadEvents(void);
s16 randRange(s32);
extern MATRIX *setViewRotation3(SVECTOR *r, MATRIX *m);
void transformPointView(SVECTOR *rot, SVECTOR *v, SVECTOR *base, SVECTOR *out);
TaskData *createTask(void (*fn)(), s16 flags, s16 size);

#endif /* DH2_ENGINE_SYSTEM_H */
