#ifndef DH3_ENGINE_SYSTEM_H
#define DH3_ENGINE_SYSTEM_H

/* Start-up, tasks and frame handling (src/dh3/engine/system.c). */

#include "common.h"
#include "psyq/libgte.h"
#include "task.h"
#include "dh3/game_types.h"

extern s16 D_80094174[];

s32 func_80071B54(s32 arg);
extern int func_80071B7C(s32 a, s32 b, s32 t);
extern s32 func_80071B7C(s32 a, s32 b, s32 t);
u32 func_80071BC8(void *data, s16 i);
s32 func_80071BE0(void *data, s16 i);
void func_80071CCC(void);
void func_80071F48();
struct Task *func_80072374(void (*fn)(), s16 size);
extern struct Unk8003BA6C_Task *func_800724C4(void (*fn)(), s16 flags, s16 size);
extern Unk8003BA6C_Task *func_800724C4(void (*fn)(), s16 flags, s16 size);
struct Task *func_80072768(struct Task *parent, void (*fn)(), s16 size);
extern void func_800728A4(void);
void func_80072DC8(struct Task *task);
extern void func_80072E08(void);
void func_80072E40(void);
void func_80073F2C(void);
extern MATRIX *func_800749C0(SVECTOR *r, MATRIX *m);
void func_80074BF0(SVECTOR *rot, SVECTOR *v, SVECTOR *base, SVECTOR *out);

#endif /* DH3_ENGINE_SYSTEM_H */
