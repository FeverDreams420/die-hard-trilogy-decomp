#ifndef DH1_LIBS_H
#define DH1_LIBS_H

/* PsyQ and pad library functions called by DH1's game code. */

#include "common.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/libapi.h"
#include "psyq/libcd.h"
#include "psyq/libetc.h"
#include "psyq/libpress.h"
#include "psyq/libspu.h"
#include "psyq/stdio.h"
#include "psyq/strings.h"
#include "task.h"
#include "dh1/cd.h"
#include "dh1/menu.h"
#include "dh1/object.h"
#include "dh1/prim.h"
#include "dh1/state.h"
#include "dh1/vec.h"
#include "dh1/world.h"

extern void InitPAD(u8 *bufA, s32 lenA, u8 *bufB, s32 lenB);
extern long StartPAD(void);
extern void StopPAD(void);
extern void func_8006B340(unsigned long spec, unsigned short target, long mode);
extern s32 func_8006B350(unsigned long spec);
extern void func_8006B360(unsigned long spec);
extern void func_8006B370(unsigned long spec);
extern void func_8006B3C0(void);
extern void func_8006B3D0(void);
extern void func_8006B3E0(s32);
extern MATRIX *func_80070C9C(MATRIX *m, VECTOR *v);
extern void func_80070F5C(s32 *sz0, s32 *sz1, s32 *sz2);
extern void func_80070F7C(s32 *sz0, s32 *sz1, s32 *sz2, s32 *sz3);
extern void func_80070FBC(s32 a, s32 b);
extern void func_80070FDC(s32 mask);
extern s32 func_800711AC(s32 sxy0, s32 sxy1, s32 sxy2);
extern s32 func_800711DC(void);
extern void func_80074D48(void);
extern void func_80076F04(void);
extern int func_80079E58(char *buf, char *fmt, ...);

#endif /* DH1_LIBS_H */
