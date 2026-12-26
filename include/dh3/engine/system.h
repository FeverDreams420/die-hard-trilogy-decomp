#ifndef DH3_ENGINE_SYSTEM_H
#define DH3_ENGINE_SYSTEM_H

/* Start-up, tasks and frame handling (src/dh3/engine/system.c). */

#include "common.h"
#include "psyq/libgte.h"
#include "task.h"
#include "dh3/game_types.h"

extern s16 gSinTable[];

s32 func_80071B54(s32 arg);
extern int lerp12(s32 a, s32 b, s32 t);
extern s32 lerp12(s32 a, s32 b, s32 t);
u32 getPackEntrySize(void *data, s16 i);
s32 getPackEntryUnused0(void *data, s16 i);
void loadFileTask(void);
void startFileLoad();
struct Task *createPlainTask(void (*fn)(), s16 size);
extern struct Unk8003BA6C_Task *createTask(void (*fn)(), s16 flags, s16 size);
extern Unk8003BA6C_Task *createTask(void (*fn)(), s16 flags, s16 size);
struct Task *createTaskAfter(struct Task *parent, void (*fn)(), s16 size);
extern void removeCurrentTask(void);
void runTask(struct Task *task);
extern void flushICache(void);
void func_80072E40(void);
void latchPadEvents(void);
extern MATRIX *setViewRotation3(SVECTOR *r, MATRIX *m);
void transformPointView(SVECTOR *rot, SVECTOR *v, SVECTOR *base, SVECTOR *out);

#endif /* DH3_ENGINE_SYSTEM_H */
