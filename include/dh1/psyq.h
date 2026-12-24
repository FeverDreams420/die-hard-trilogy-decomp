#ifndef DH1_PSYQ_H
#define DH1_PSYQ_H

/* PsyQ library functions whose names are not known (src/dh1/psyq.c). */

#include "common.h"
#include "psyq/libgte.h"

void func_8006B340(unsigned long spec, unsigned short target, long mode);
s32 func_8006B350(unsigned long spec);
void func_8006B360(unsigned long spec);
void func_8006B370(unsigned long spec);
void func_8006B3C0(void);
void func_8006B3D0(void);
void func_8006B3E0(s32);
MATRIX *func_80070C9C(MATRIX *m, VECTOR *v);
void func_80070F5C(s32 *sz0, s32 *sz1, s32 *sz2);
void func_80070F7C(s32 *sz0, s32 *sz1, s32 *sz2, s32 *sz3);
void func_80070FBC(s32 a, s32 b);
void func_80070FDC(s32 mask);
s32 func_800711AC(s32 sxy0, s32 sxy1, s32 sxy2);
s32 func_800711DC(void);
void func_80074D48(void);
void func_80076F04(void);
int func_80079E58(char *buf, char *fmt, ...);

#endif /* DH1_PSYQ_H */
