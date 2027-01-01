#ifndef DH1_PSYQ_H
#define DH1_PSYQ_H

/* PsyQ library functions whose names are not known (src/dh1/psyq.c). */

#include "common.h"
#include "psyq/libgte.h"
#include "dh1/gun.h"
#include "dh1/engine/exe_load.h"

typedef struct {
    u8 val0;
    u8 val1;
    u8 val2;
    u8 val3;
} CdlATV;

void SetRCnt(unsigned long spec, unsigned short target, long mode);
s32 GetRCnt(unsigned long spec);
void StartRCnt(unsigned long spec);
void ResetRCnt(unsigned long spec);
void EnterCriticalSection(void);
void ExitCriticalSection(void);
void SetSp(s32);
MATRIX *TransMatrix(MATRIX *m, VECTOR *v);
void ReadSZfifo3(s32 *sz0, s32 *sz1, s32 *sz2);
void ReadSZfifo4(s32 *sz0, s32 *sz1, s32 *sz2, s32 *sz3);
void SetGeomOffset(s32 a, s32 b);
void SetGeomScreen(s32 mask);
s32 NormalClip(s32 sxy0, s32 sxy1, s32 sxy2);
s32 gteNclip(void);
void StUnSetRing(void);
void SpuQuit(void);
int sprintf(char *buf, char *fmt, ...);
int CdMix(CdlATV *vol);
void bzero(void *p, s32 n);
s32 SysEnqIntRP(s32 prio, GunIntRP *rp);
s32 SysDeqIntRP(s32 prio, GunIntRP *rp);
s32 ChangeClearRCnt(s32 t, s32 m);
void SpuSetKey(long on_off, unsigned long voice_bit);
long SpuSetReverbVoice(long on_off, unsigned long voice_bit);
long Exec(EXEC *exec, long argc, char **argv);

#endif /* DH1_PSYQ_H */
