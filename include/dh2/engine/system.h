#ifndef DH2_ENGINE_SYSTEM_H
#define DH2_ENGINE_SYSTEM_H

/* Start-up, tasks and frame handling (src/dh2/engine/system.c). */

#include "common.h"
#include "psyq/libgte.h"
#include "task.h"
#include "dh2/dh2.h"
#include "dh2/game_types.h"
#include "dh2/game.h"

typedef struct {
    s16 count[3];
    s16 size[3];
    s16 total;
    s16 minCount;
    s32 left;
} PoolInfo;

typedef struct {
    s16 free[3];
    s16 pad6;
    u8 used[3][0x80];
    u8 *ptr[3][0x80];
} Pools;

typedef struct {
    s32 x;
    s32 y;
} GunSum;

extern s16 gCdTrackCount;
extern volatile s16 gCdDoneDelay;
extern volatile s16 gCdRetries;
extern u32 gCdWaitFrames;
extern s16 gCdLoadingFile;
extern volatile s16 gCdSeekWait;
extern volatile s16 gCdFileIndex;
extern void *gCdDest;
extern CdFile *gCdFile;
extern PoolInfo gPoolInfo;
extern u8 gTaskMem[];
extern u8 *gPool0Ptrs[];
extern u8 *gPool1Ptrs[];
extern u8 *gPool2Ptrs[];
extern u8 gPool0Used[];
extern u8 gPool1Used[];
extern u8 gPool2Used[];
extern Pools gPools;
extern struct Task gTasks[];
extern struct Task *gFreeTasks;
extern s32 gNextTaskId;
extern s32 gLastTaskNext;
extern struct Task gNewTask;
extern void (*gNewTaskFunc)();
extern void *D_800B7330;
extern s16 gTaskEvictions;
extern s16 gTaskAllocFails;
extern u16 gTaskLoops;
extern struct Task *gLastRunTask;
extern s16 gScreenOffsetY;
extern s16 gUnusedReset0;
extern s16 gUnusedReset1;
extern s16 gPadChanged;
extern s16 gNextExeId;
extern s16 gBootWait;
extern s16 gPadReadCount;
extern s16 gUnusedBoot;
extern volatile s32 gPadPressedBuf[];
extern volatile s32 gPadReleasedBuf[];
extern DVECTOR gMouseMove[];
extern GunSum gGunSum;
extern volatile s32 gPadPrev[];
extern s32 gRandSeed;

extern s32 getFileSize(s32 n);

/* s16 in map.c. */
int lerp12(s32 a, s32 b, s32 t);

void *getPackEntry(void *data, s16 i);
u32 getPackEntrySize(void *data, s16 i);
void loadFileTask(void);
void startFileLoad(void *, s32);
struct Task *createTaskFirst(void (*fn)(), s16 size);
void removeTasksByFlags(s16 mask);
void runTask(struct Task *task);
void flushICache(void);
void resetGeomOffset(void);
void createFrameTask(void);
void latchPadEvents(void);
s16 randRange(s32);
extern MATRIX *setViewRotation3(SVECTOR *r, MATRIX *m);
void transformPointView(SVECTOR *rot, SVECTOR *v, SVECTOR *base, SVECTOR *out);
TaskData *createTask(void (*fn)(), s16 flags, s16 size);
s16 allocTaskMem(s16 size, struct Task *t);
void killTask(struct Task *task);
void initTasks(void);
void rebootTask(void);
void bootTask(void);
void resetHardware(void);
void waitBootTask(void);
struct Task *createTaskAfterCurrent(void (*func)(void), s16 flags);

#endif /* DH2_ENGINE_SYSTEM_H */
