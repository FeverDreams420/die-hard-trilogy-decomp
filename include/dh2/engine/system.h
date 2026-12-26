#ifndef DH2_ENGINE_SYSTEM_H
#define DH2_ENGINE_SYSTEM_H

/* Start-up, tasks and frame handling (src/dh2/engine/system.c). */

#include "common.h"
#include "psyq/libgte.h"
#include "task.h"
#include "dh2/dh2.h"

extern s32 func_8007270C(s32 n);

/* s16 in map.c. */
int func_80072734(s32 a, s32 b, s32 t);

void *getPackEntry(void *data, s16 i);
u32 getPackEntrySize(void *data, s16 i);
void loadFileTask(void);
void func_80072B00(void *, s32);
struct Task *func_80072F2C(void (*fn)(), s16 size);
struct Task *func_800731DC(void (*fn)(), s16 size);
void func_8007345C(void);
void removeTasksByFlags(s16 mask);
void runTask(struct Task *task);
void flushICache(void);
void func_800739F8(void);
void func_80073D10(void);
void func_80074AE4(void);
s16 func_800754C8(s32);
extern MATRIX *setViewRotation3(SVECTOR *r, MATRIX *m);
void transformPointView(SVECTOR *rot, SVECTOR *v, SVECTOR *base, SVECTOR *out);

#endif /* DH2_ENGINE_SYSTEM_H */
