#ifndef DH3_PSYQ_H
#define DH3_PSYQ_H

/* PsyQ library declarations (src/dh3/psyq.c). */

#include "common.h"
#include "psyq/libgpu.h"

long SetRCnt(unsigned long spec, unsigned short target, long mode);
long StartRCnt(unsigned long spec);
void ReadSZfifo4(s32 *sz0, s32 *sz1, s32 *sz2, s32 *sz3);
void SetDrawOffset();
s32 GetRCnt(s32 spec);
void SetPolyGT4(void *p);
void SetVideoMode(s32 mode);
void __main(void);
DRAWENV *SetDefDrawEnv(DRAWENV *env, s32 x, s32 y, s32 w, s32 h);
s32 open(char *name, s32 mode);

#endif /* DH3_PSYQ_H */
