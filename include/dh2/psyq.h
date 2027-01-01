#ifndef DH2_PSYQ_H
#define DH2_PSYQ_H

/* PsyQ library functions whose names are not known (src/dh2/psyq.c). */

#include "common.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"

MATRIX *TransMatrix(MATRIX *m, VECTOR *v);
void SetGeomScreen(s32 a);
long SetRCnt(unsigned long spec, unsigned short target, long mode);
long StartRCnt(unsigned long spec);
long ResetRCnt(unsigned long spec);
long DisableEvent(long event);
s32 GetSp(void);
void SetSp(s32 sp);
void SetDrawOffset(void *p, u16 *ofs);
void FntFlush(s32 id);
void *memcpy(void *dst, const void *src, u32 n);
int FntPrint();
void SetVideoMode(s32 mode);
void startNextExe(s16 arg0);
void __main(void);
DRAWENV *SetDefDrawEnv(DRAWENV *env, s32 x, s32 y, s32 w, s32 h);
s32 GetRCnt(s32 spec);
s32 open(char *name, s32 mode);

#endif /* DH2_PSYQ_H */
