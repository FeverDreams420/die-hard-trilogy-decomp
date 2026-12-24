#ifndef LIBCD_H
#define LIBCD_H

#include "types.h"

/* CD-ROM position in BCD minutes, seconds and sectors (75 per second). */
typedef struct {
    u8 minute;
    u8 second;
    u8 sector;
    u8 track;
} CdlLOC;

typedef struct {
    CdlLOC pos;
    u32 size;
    char name[16];
} CdlFILE;

#define btoi(b) ((b) / 16 * 10 + (b) % 16)
#define itob(i) ((i) / 10 * 16 + (i) % 10)

int CdControl(u8 com, u8 *param, u8 *result);
void *CdDataCallback(void (*func)());
int CdGetToc(void *loc);
int CdInit(void);
CdlLOC *CdIntToPos(int i, CdlLOC *p);
int CdPosToInt(CdlLOC *p);
int CdRead(int sectors, u32 *buf, int mode);
int CdRead2(int mode);
void *CdReadCallback(void (*func)());
int CdReadSync(int mode, u8 *result);
void *CdReadyCallback(void (*func)());
int CdReset(int mode);
CdlFILE *CdSearchFile(CdlFILE *fp, char *name);
int CdSetDebug(int level);
int CdSync(int mode, u8 *result);
int StFreeRing(u32 *base);
int StGetNext(u32 **addr, u32 **header);
void StSetRing(u32 *ring_addr, u32 ring_size);
void StSetStream(int mode, int start, int end, void (*func1)(), void (*func2)());

#endif /* LIBCD_H */
