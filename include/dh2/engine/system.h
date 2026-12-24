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

void *func_80072768(void *data, s16 i);
u32 func_80072780(void *data, s16 i);
void func_80072884(void);
void func_80072B00(void *, s32);
struct Task *func_80072F2C(void (*fn)(), s16 size);
struct Task *func_800731DC(void (*fn)(), s16 size);
void func_8007345C(void);
void func_800735F8(s16 mask);
void func_80073980(struct Task *task);
void func_800739C0(void);
void func_800739F8(void);
void func_80073D10(void);
void func_80074AE4(void);
s32 func_800754C8(s32);
extern MATRIX *func_80075578(SVECTOR *r, MATRIX *m);
void func_800757A8(SVECTOR *rot, SVECTOR *v, SVECTOR *base, SVECTOR *out);

#endif /* DH2_ENGINE_SYSTEM_H */
