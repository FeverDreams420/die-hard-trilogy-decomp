#ifndef DH3_PSYQ_H
#define DH3_PSYQ_H

/* PsyQ library declarations (src/dh3/psyq.c). */

#include "common.h"
#include "psyq/libgpu.h"
#include "dh3/gun.h"
#include "dh3/engine/exe_load.h"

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
void bzero(void *p, s32 n);
s32 SysEnqIntRP(s32 prio, GunIntRP *rp);
s32 SysDeqIntRP(s32 prio, GunIntRP *rp);
s32 ChangeClearRCnt(s32 t, s32 m);
s32 NormalClip(s32 sxy0, s32 sxy1, s32 sxy2);
void ReadSZfifo3(s32 *sz0, s32 *sz1, s32 *sz2);
long SpuSetReverbVoice(long on_off, unsigned long voice_bit);
void MoveImage(RECT *rect, s32 x, s32 y);
long Exec(EXEC *exec, long argc, char **argv);
void SetTile1(void *p);

#endif /* DH3_PSYQ_H */
