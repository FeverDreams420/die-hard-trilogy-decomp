#include "common.h"
#include "psyq/libapi.h"
#include "psyq/libcd.h"
#include "psyq/libetc.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "psyq/stdio.h"
#include "task.h"
#include "dh2/dh2.h"
#include "dh2/psyq.h"
#include "dh2/engine/exe_load.h"
#include "dh2/game_types.h"
#include "dh2/game.h"
#include "dh2/engine/system.h"
#include "dh2/ui/text.h"

typedef struct {
    s32 loc;
    s32 size;
    u8 unk8[0x10];
} Entry18;

extern u8 *D_800B6C40;
extern u8 *D_800B6C44;

s32 getPackEntryUnused0(void *data, s16 i);

/* defined in map.c */
void func_8001E890(void);

extern Unk8003BA6C_Task *createTask(void (*fn)(), s16 flags, s16 size);

INCLUDE_RODATA("asm/dh2/nonmatchings/engine/system", D_80088A2C);

INCLUDE_RODATA("asm/dh2/nonmatchings/engine/system", D_80088A50);

INCLUDE_RODATA("asm/dh2/nonmatchings/engine/system", D_80088A64);

INCLUDE_RODATA("asm/dh2/nonmatchings/engine/system", D_80088A78);

Entry18 *gCdFiles = (Entry18 *)0x80010000;

extern Entry18 *gCdFiles;

s32 func_8007270C(n)
s16 n;
{
    return gCdFiles[n].size;
}

s32 lerp12(s32 a, s32 b, s32 t) {
    return (a * (0x1000 - t) + t * b) >> 12;
}

typedef struct {
    s32 offset;
    s32 size;
    s32 unused0;
    s32 unused1;
} PackEntry;

typedef struct {
    s32 count;
    PackEntry entries[1];
} Pack;

void *getPackEntry(void *data, s16 i) {
    Pack *pack = data;
    return (u8 *)pack + pack->entries[i].offset;
}

u32 getPackEntrySize(void *data, s16 i) {
    return ((Pack *)data)->entries[i].size;
}

s32 getPackEntryUnused0(void *data, s16 i) {
    return ((Pack *)data)->entries[i].unused0;
}

s32 getPackEntryUnused1(void *data, s16 i) {
    return ((Pack *)data)->entries[i].unused1;
}

extern s16 gCdTrackCount;

s32 initCdAudio(void) {
    u8 param[16];

    param[0] = 5;
    CdControlB(0xE, param, 0);
    gCdTrackCount = CdGetToc(gCdToc);
    return -1;
}

extern volatile s16 gCdDoneDelay;

void cdReadDone(void) {
    gCdDoneDelay = 20;
}

extern char D_80088A2C[];

void func_8007BC3C(void);

void reloadLoader(void) {
    printf(D_80088A2C);
    ResetGraph(3);
    PadStop();
    StopPAD();
    ResetCallback();
    func_8007BC3C();
    flushICache();
    func_80078EBC(1);
}

extern volatile s16 gCdRetries;
extern u32 gCdWaitFrames;
extern s16 gCdLoadingFile;
extern volatile s16 gCdSeekWait;
extern volatile s16 gCdFileIndex;
extern void *gCdDest;
extern Entry18 *D_800B72D0;

void reloadLoader(void);

extern char D_80088A50[];
extern char D_80088A64[];
extern char D_80088A78[];

void cdReadDone(void);

void loadFileTask(void) {
    u8 unused[8];
    u8 result[8];
    s16 status;

    if (gCdSeekWait != 0) {
        status = CdSync(1, result);
        printf(D_80088A50, result[0]);
        printf(D_80088A64, status);
        if (status == 5) {
            gCdWaitFrames = 601;
        } else if (status == 2) {
            ResetCallback();
            CdReadCallback(cdReadDone);
            CdRead(((u32)gCdFiles[gCdFileIndex].size + 0x7FF) >> 11, gCdDest, 0x80);
            gCdSeekWait = 0;
        }
    }
    if (gCdDoneDelay != 0) {
        gCdDoneDelay--;
        if (gCdDoneDelay == 0) {
            flushICache();
            gCdLoadingFile = 0;
            gCurTask->func = gLoadDoneFunc;
            return;
        }
    }
    if (++gCdWaitFrames >= 601) {
        printf(D_80088A78);
        gCdRetries++;
        if (gCdRetries >= 4) {
            reloadLoader();
        }
        gCdWaitFrames = 0;
        gCdDoneDelay = 0;
        ResetCallback();
        CdReadCallback(0);
        if (gCdFirstLoad != 0) {
            gCdSeekWait = 100;
            gCdFirstLoad = 0;
        } else {
            gCdSeekWait = 30;
        }
        D_800B72D0 = &gCdFiles[gCdFileIndex];
        resetCdDrive();
        CdControl(0x15, (unsigned char *)D_800B72D0, 0);
    }
}

void func_80072B00(buf, track)
void *buf;
s16 track;
{
    gCdTrack = -1;
    gCdRetries = 0;
    gCdWaitFrames = 0;
    gCdDoneDelay = 0;
    gCdLoadingFile = -1;
    ResetCallback();
    if (gCdFirstLoad != 0) {
        gCdSeekWait = 100;
        gCdFirstLoad = 0;
    } else {
        gCdSeekWait = 30;
    }
    gCdFileIndex = track;
    gCdDest = buf;
    if (gCdFiles[track].size == 0) {
        reloadLoader();
    }
    D_800B72D0 = &gCdFiles[track];
    CdControl(0x15, (unsigned char *)&gCdFiles[track], 0);
}

extern struct {
    s16 count[3];
    s16 size[3];
    s16 total;
    s16 unkE;
    s32 left;
} gPoolInfo;

extern u8 gTaskMem[];
extern u8 *gPool0Ptrs[];
extern u8 *gPool1Ptrs[];
extern u8 *gPool2Ptrs[];
extern u8 gPool0Used[];
extern u8 gPool1Used[];
extern u8 gPool2Used[];

extern struct {
    s16 free[3];
    s16 pad6;
    u8 used[3][0x80];
    u8 *ptr[3][0x80];
} gPools;

extern struct Task gTasks[];
extern struct Task *gFreeTasks;
extern s32 gNextTaskId;
extern s32 gLastTaskNext;

void initTasks(void) {
    s32 left;
    u8 *p;
    s16 i;

    gPoolInfo.count[0] = 0x20;
    gPoolInfo.count[1] = 0x20;
    gPoolInfo.count[2] = 0x10;
    gPoolInfo.size[0] = 0x400;
    gPoolInfo.size[1] = 0x200;
    gPoolInfo.size[2] = 0x100;
    gPoolInfo.unkE = 0x20;
    left = 0x10000;
    p = gTaskMem;
    for (i = 0; i < gPoolInfo.count[0]; i++) {
        if (left - gPoolInfo.size[0] < 0) {
            gPoolInfo.count[0] = i;
            break;
        }
        gPool0Ptrs[i] = p;
        gPool0Used[i] = 0;
        p += gPoolInfo.size[0];
        left -= gPoolInfo.size[0];
    }
    if (left > 0) {
        for (i = 0; i < gPoolInfo.count[1]; i++) {
            if (left - gPoolInfo.size[1] < 0) {
                gPoolInfo.count[1] = i;
                break;
            }
            gPool1Ptrs[i] = p;
            gPool1Used[i] = 0;
            p += gPoolInfo.size[1];
            left -= gPoolInfo.size[1];
        }
    } else {
        gPoolInfo.count[1] = 0;
    }
    if (left > 0) {
        for (i = 0; ; i++) {
            if (left - gPoolInfo.size[2] < 0) {
                gPoolInfo.count[2] = i;
                break;
            }
            gPool2Ptrs[i] = p;
            gPool2Used[i] = 0;
            p += gPoolInfo.size[2];
            left -= gPoolInfo.size[2];
        }
        gPoolInfo.count[2] = i;
    } else {
        gPoolInfo.count[2] = 0;
    }
    gPoolInfo.left = left;
    gNextTaskId = 0;
    gCurTask = gTasks;
    gTasks[0].pool = 0;
    gTasks[0].slot = 0;
    gPool0Used[0] = 0xFF;
    gFreeTasks = &gTasks[1];
    gTasks[0].next = gTasks;
    gTasks[0].prev = gTasks;
    gPoolInfo.total = gPoolInfo.count[0] + gPoolInfo.count[1] + gPoolInfo.count[2];
    gPools.free[0] = gPoolInfo.count[0];
    gPools.free[1] = gPoolInfo.count[1];
    gPools.free[2] = gPoolInfo.count[2];
    gTasks[0].vals = gPool0Ptrs[0];
    gPools.free[0] = gPoolInfo.count[0] - 1;
    for (i = 1; i < 0x80; i++) {
        gTasks[i].next = &gTasks[i + 1];
        gTaskPtrs[i] = NULL;
    }
    gLastTaskNext = 0;
}

extern struct Task D_801F7868;
extern void (*D_800B6DE8)();

extern s16 allocTaskMem(s16 size, struct Task *t);

struct Task *func_80072F2C(void (*fn)(), s16 size) {
    struct Task *t;

    if (gFreeTasks == NULL) {
        return NULL;
    }
    D_800B6DE8 = fn;
    D_801F7868.flags = 1;
    if (allocTaskMem(size, &D_801F7868) == 0) {
        return NULL;
    }
    t = gFreeTasks;
    t->vals = D_801F7868.vals;
    gFreeTasks = t->next;
    t->pool = D_801F7868.pool;
    t->slot = D_801F7868.slot;
    t->func = fn;
    t->saved = fn;
    gCurTask->next->prev = t;
    t->next = gCurTask->next;
    gCurTask->next = t;
    t->prev = gCurTask;
    t->args[0] = gTaskArgs[0];
    t->args[1] = gTaskArgs[1];
    t->args[2] = gTaskArgs[2];
    t->id = gNextTaskId++;
    t->r = 0xFF;
    t->g = 0xFF;
    t->b = 0xFF;
    t->flags = 1;
    t->cleanup = NULL;
    t->unk2C = 0;
    t->r = 200;
    t->g = 200;
    t->b = 200;
    return t;
}

extern void *D_800B7330;

Unk8003BA6C_Task *createTask(void (*fn)(), s16 flags, s16 size) {
    struct Task *t;
    s16 f;

    if (gFreeTasks == NULL) {
        return NULL;
    }
    D_800B6DE8 = fn;
    GET_RA(D_800B7330); // caller address store, see GET_RA in common.h
    D_801F7868.flags = f = flags | 1;
    if (allocTaskMem(size, &D_801F7868) == 0) {
        return NULL;
    }
    t = gFreeTasks;
    t->vals = D_801F7868.vals;
    gFreeTasks = t->next;
    t->pool = D_801F7868.pool;
    t->slot = D_801F7868.slot;
    t->flags = f;
    t->func = fn;
    t->saved = fn;
    gCurTask->next->prev = t;
    t->next = gCurTask->next;
    gCurTask->next = t;
    t->prev = gCurTask;
    t->args[0] = gTaskArgs[0];
    t->args[1] = gTaskArgs[1];
    t->args[2] = gTaskArgs[2];
    t->id = gNextTaskId++;
    t->r = 0xFF;
    t->g = 0xFF;
    t->b = 0xFF;
    t->cleanup = NULL;
    t->unk2C = 0;
    t->r = 200;
    t->g = 200;
    t->b = 200;
    return (Unk8003BA6C_Task *)t;
}

struct Task *func_800731DC(void (*fn)(), s16 size) {
    struct Task *anchor = gTaskPtrs[0];
    struct Task *t;

    if (gFreeTasks == NULL) {
        return NULL;
    }
    D_800B6DE8 = fn;
    D_801F7868.flags = 1;
    if (allocTaskMem(size, &D_801F7868) == 0) {
        return NULL;
    }
    t = gFreeTasks;
    t->vals = D_801F7868.vals;
    gFreeTasks = t->next;
    t->pool = D_801F7868.pool;
    t->slot = D_801F7868.slot;
    t->flags = 1;
    t->func = fn;
    t->saved = fn;
    anchor->next->prev = t;
    t->next = anchor->next;
    anchor->next = t;
    t->prev = anchor;
    t->args[0] = gTaskArgs[0];
    t->args[1] = gTaskArgs[1];
    t->args[2] = gTaskArgs[2];
    t->id = gNextTaskId++;
    t->cleanup = NULL;
    t->unk2C = 0;
    t->r = 200;
    t->g = 200;
    t->b = 200;
    return t;
}

struct Task *createTaskAfter(struct Task *parent, void (*fn)(), s16 size) {
    struct Task *t;

    if (gFreeTasks == NULL) {
        return NULL;
    }
    D_800B6DE8 = fn;
    D_801F7868.flags = 1;
    if (allocTaskMem(size, &D_801F7868) == 0) {
        return NULL;
    }
    t = gFreeTasks;
    t->vals = D_801F7868.vals;
    gFreeTasks = t->next;
    t->pool = D_801F7868.pool;
    t->slot = D_801F7868.slot;
    t->func = fn;
    t->saved = fn;
    parent->next->prev = t;
    t->next = parent->next;
    parent->next = t;
    t->prev = parent;
    t->args[0] = gTaskArgs[0];
    t->args[1] = gTaskArgs[1];
    t->args[2] = gTaskArgs[2];
    t->id = gNextTaskId++;
    t->flags = 1;
    t->unk2C = 0;
    t->cleanup = NULL;
    t->r = 200;
    t->g = 200;
    t->b = 200;
    return t;
}

void removeCurrentTask(void) {
    struct Task *t;
    struct Task *next;
    s16 i;

    switch (gCurTask->pool) {
    case -1:
        break;
    case 0:
    case 1:
        gPool0Used[gCurTask->slot] = 0;
        gPools.free[0]++;
        break;
    case 2:
        gPool1Used[gCurTask->slot] = 0;
        gPools.free[1]++;
        break;
    case 3:
        gPool2Used[gCurTask->slot] = 0;
        gPools.free[2]++;
        break;
    }
    gCurTask->pool = 0xFF;
    gCurTask->slot = 0xFF;
    gCurTask->vals = NULL;
    gCurTask->id = -1;
    i = 0x7F;
    do {
        if (gTaskPtrs[i] == gCurTask) {
            gTaskPtrs[i] = NULL;
            break;
        }
    } while (i--);
    t = gCurTask;
    t->prev->next = t->next;
    t->next->prev = t->prev;
    next = gFreeTasks;
    gFreeTasks = t;
    t->next = next;
    gCurTask = t->prev;
}

INCLUDE_DATA("asm/dh2/nonmatchings/engine/system", gSinTable);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/system", D_8009A2E4);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/system", D_8009B344);

void removeTasksByFlags(s16 mask) {
    struct Task *cur = gCurTask;

    GET_RA(D_800B7330); // caller address store, see GET_RA in common.h
    for (gCurTask = cur->next; gCurTask != cur; gCurTask = gCurTask->next) {
        if (mask & gCurTask->flags) {
            if (gCurTask->cleanup != NULL) {
                gCurTask->cleanup();
            }
            removeCurrentTask();
        }
    }
}

extern s16 D_801D9B1E[3];

extern void func_80073828(struct Task *task);

s16 func_800736AC(s16 size) {
    struct Task *cur = gCurTask;
    struct Task *t;

    if (D_801D9B1E[2] >= size) {
        for (t = cur->next; t != cur; t = t->next) {
            if ((t->flags & 0x10) && t->pool == 3) {
                func_80073828(t);
                return -1;
            }
        }
    }
    if (D_801D9B1E[1] >= size) {
        for (t = cur->next; t != cur; t = t->next) {
            if ((t->flags & 0x10) && t->pool == 2) {
                func_80073828(t);
                return -1;
            }
        }
    }
    if (D_801D9B1E[0] >= size) {
        for (t = cur->next; t != cur; t = t->next) {
            if ((t->flags & 0x10) && t->pool == 1) {
                func_80073828(t);
                return -1;
            }
        }
    }
    return 0;
}

void func_80073828(struct Task *task) {
    struct Task *saved = gCurTask;
    s16 i;

    if (task->cleanup != NULL) {
        task->cleanup();
    }
    i = 0x7F;
    do {
        if (gTaskPtrs[i] == task) {
            gTaskPtrs[i] = NULL;
            break;
        }
    } while (i-- != 0);
    gCurTask = task;
    removeCurrentTask();
    gCurTask = saved;
}

extern void initTasks(void);
extern void func_80073CF0(void);

extern s16 D_800B6CA8;
extern s16 D_800B6BC0;
extern s32 D_800B7270;
extern u16 D_800B6C88;
extern struct Task *D_800B6FA0;

void func_800738C0(void) {
    initTasks();
    D_800B6CA8 = 0;
    D_800B6BC0 = 0;
    gCurTask->func = func_80073CF0;
    while (D_800B6AA0 != 10) {
        D_800B7270++;
        D_800B6C88++;
        gCurTask->func();
        D_800B6FA0 = gCurTask;
        gCurTask = gCurTask->next;
    }
}

void runTask(struct Task *task) {
    struct Task *saved = gCurTask;

    gCurTask = task;
    task->func();
    gCurTask = saved;
}

void flushICache(void) {
    DrawSync(0);
    func_8007FD1C();
    FlushCache();
    func_8007FFB4();
}

extern s16 D_800B70E0;

void func_800739F8(void) {
    func_800863D0(D_800B6BD8, D_800B6BE0 + D_800B70E0);
}

extern s16 D_800B6FF0;
extern s16 D_800B6B98;

void func_80073A30(void) {
    RECT r;

    CdControlB(8, NULL, NULL);
    PadStop();
    flushICache();
    D_800B6FF0 = 0;
    D_800B6E68 = 0;
    D_800B6B98 = 0;
    ResetGraph(0);
    SetGraphDebug(0);
    DrawSync(0);
    VSync(0);
    SetDispMask(0);
    InitGeom();
    if (gSaveData->usRelease != 0) {
        D_800B6BE0 = 0x78;
    } else {
        D_800B6BE0 = 0x80;
    }
    D_800B6BD8 = 0xA0;
    func_800739F8();
    gProjDist = 0x200;
    func_800862A0(0x200);
    r.x = 0;
    r.y = 0;
    r.w = 0x3FF;
    r.h = 0x100;
    ClearImage(&r, 0, 0, 0);
    D_800B6AA0 = 0;
    VSync(0);
    SetDispMask(1);
}

extern void func_80080024(s32 mode);

extern s16 D_800B7050;
extern s16 D_800B7068;
extern s16 D_800B7160;

extern void func_80078EBC(s16 arg0);
extern void func_80078F5C(void);

void func_80073B44(void) {
    u8 unused[0x78];
    RECT rect;
    u8 unused2[0x28];

    func_80078F5C();
    ResetGraph(0);
    D_800B7110 = 0;
    D_800B7050 = 0;
    gMoviePlaying = 0;
    ResetCallback();
    flushICache();
    D_800B6FF0 = 0;
    D_800B6E68 = 0;
    D_800B6B98 = 0;
    gSaveData = (Unk800B7370 *)0x80011000;
    D_800B7068 = 0;
    CdInit();
    CdSetDebug(0);
    initCdAudio();
    SetGraphDebug(0);
    DrawSync(0);
    VSync(0);
    SetDispMask(0);
    InitGeom();
    if (gSaveData->usRelease != 0) {
        D_800B6BD8 = 0xA0;
        D_800B6BE0 = 0x78;
        func_80080024(0);
    } else {
        D_800B6BD8 = 0xA0;
        D_800B6BE0 = 0x80;
        func_80080024(1);
    }
    func_800739F8();
    gProjDist = 0x200;
    func_800862A0(0x200);
    rect.x = 0;
    rect.y = 0;
    rect.w = 0x3FF;
    rect.h = 0x100;
    ClearImage(&rect, 0, 0, 0);
    initLetterMesh((Unk8007608C *)gLogoMesh, 0);
    initFont();
    D_800B6AA0 = 0;
    VSync(0);
    SetDispMask(1);
    func_800738C0();
    func_80078EBC(D_800B7160);
}

extern s16 D_800B6D30;

extern void func_80073F3C(void);

void func_80073CF0(void) {
    D_800B6D30 = 0;
    gCurTask->func = func_80073F3C;
}

typedef struct {
    DISPENV disp[2];
    DRAWENV draw[2];
    u32 *prim[2];
    u32 *ot[2];
    s16 id;
} Unk80074138;

void func_80074138(void);
void func_800742C4(void);

typedef struct {
    u8 pad[0xF0];
    s16 unkF0;
} Unk80077300;

extern struct {
    u8 pad[0x1C];
    Unk80077300 *unk1C;
} *D_801F7594;

extern DRAWENV *SetDefDrawEnv(DRAWENV *env, s32 x, s32 y, s32 w, s32 h);

void func_80073D10(void) {
    struct Task *t;
    Unk80074138 *db;

    t = func_80074950(func_80074138, 5);
    D_801F7594 = (void *)t;
    db = *(Unk80074138 **)((u8 *)t + 0x1C);
    db->prim[0] = (u32 *)D_801DA35C;
    db->prim[1] = (u32 *)D_801E835C;
    if (gSaveData->usRelease != 0) {
        SetDefDispEnv(&db->disp[0], 0, 0, 0x13A, 0xF0);
        SetDefDrawEnv(&db->draw[0], 0x140, 0, 0x140, 0xF0);
        SetDefDispEnv(&db->disp[1], 0x140, 0, 0x13A, 0xF0);
        SetDefDrawEnv(&db->draw[1], 0, 0, 0x140, 0xF0);
        db->disp[0].screen.y = 0;
        db->disp[1].screen.y = 0;
        db->disp[0].screen.h = 0xF0;
        db->disp[1].screen.h = 0xF0;
    } else {
        SetDefDrawEnv(&db->draw[0], 0x140, 0, 0x140, 0x100);
        SetDefDrawEnv(&db->draw[1], 0, 0, 0x140, 0x100);
        SetDefDispEnv(&db->disp[1], 0x140, 0, 0x13A, 0x100);
        SetDefDispEnv(&db->disp[0], 0, 0, 0x13A, 0x100);
        db->disp[0].screen.y = 0x12;
        db->disp[1].screen.y = 0x12;
        db->disp[0].screen.h = 0x100;
        db->disp[1].screen.h = 0x100;
    }
    db->draw[0].isbg = 0xFF;
    db->draw[1].isbg = 0xFF;
    db->id = 1;
    db->ot[0] = (u32 *)createTask(func_800742C4, 5, 0x400)->data;
    db->ot[1] = (u32 *)createTask(func_800742C4, 5, 0x400)->data;
    ClearOTagR(db->ot[0], 0xFA);
    ClearOTagR(db->ot[1], 0xFA);
    D_800B7018 = db->ot[0];
    D_800B70A8 = gNextPrim = db->prim[0];
    runTask((struct Task *)D_801F7594);
}

void func_80073F00(void) {
    if (gLogoState == 1) {
        gLogoState = 2;
        removeCurrentTask();
    }
}

extern void func_80073A30(void);
extern void func_800742CC(void);
extern void InitPAD(u8 *bufA, s32 lenA, u8 *bufB, s32 lenB);

extern s16 D_800B6B30;
extern s16 D_800B7240;
extern u32 D_8009A2E4[];
extern u32 D_8009B344[][8];

void func_80073F3C(void) {
    RECT rect;
    s16 table[7] = {0x24, 0x48, 0x64, 0xB4, 0xD8, 0xFC, 0x120};
    s16 i;

    i = 0;
    initTasks();
    func_80073A30();
    gLogoState = 0;
    VSync(0);
    DrawSync(0);
    SetDispMask(0);
    ResetGraph(1);
    StopPAD();
    InitPAD((u8 *)0x80012F00, 0x60, (u8 *)0x80012F80, 0x60);
    D_800B6C40 = (u8 *)0x80012F00;
    D_800B6C44 = (u8 *)0x80012F80;
    StartPAD();
    D_800B70B8 = 0;
    D_800B7388 = 0;
    D_800B6B30 = 0;
    initTitleTextures();
    DrawSync(0);
    VSync(0);
    LoadTPage(D_8009A2E4, 0, 0, 0x280, 0, 0x100, 0x100);
    do {
        DrawSync(0);
        VSync(0);
        LoadClut(D_8009B344[i], 0x2C0, i);
        i++;
    } while (i < 7);
    DrawSync(0);
    VSync(0);
    VSync(0);
    SetDispMask(1);
    D_800B7240 = 0;
    gScreenWidth = 0x140;
    gScreenHeight = 0x100;
    func_80074950(logoInitTask, 4);
    func_80073D10();
    gCurTask->func = func_800742CC;
}

void func_80074DFC(void);

void func_80074138(void) {
    Unk80074138 *db = (Unk80074138 *)gCurTask->vals;
    s16 n = 20;

    DrawOTag(db->ot[db->id] + 0xF9);
    while (DrawSync(1) != 0) {
        VSync(0);
        if (n-- == 0) {
            D_800B6AA0 = 9;
            return;
        }
    }
    func_80074DFC();
    func_80074AE4();
    gFrameCount++;
    PutDispEnv(&db->disp[db->id]);
    ClearOTagR(db->ot[db->id], 0xFA);
    D_800B7018 = db->ot[db->id];
    D_800B70A8 = gNextPrim = db->prim[db->id];
    PutDrawEnv(&db->draw[db->id]);
    db->id ^= 1;
    D_800B6C38 = db->draw[db->id].ofs[0];
}

void func_800742C4(void) {
}

void func_800742CC(void) {
    if (D_800B6D30 != -1) {
        D_800B7040 = 1;
        gCurTask->func = func_8001E890;
    }
}

s16 allocTaskMem(s16 size, struct Task *t) {
    s16 i;
    s16 freed = 0;

    do {
        if (size == 0) {
            t->vals = NULL;
            t->pool = 0xFF;
            t->slot = 0xFF;
            return -1;
        }
        if (gPoolInfo.size[2] >= size && gPools.free[2] != 0) {
            for (i = 0; i < gPoolInfo.count[2]; i++) {
                if (gPools.used[2][i] == 0) {
                    gPools.used[2][i] = 0xFF;
                    gPools.free[2]--;
                    t->vals = gPools.ptr[2][i];
                    t->pool = 3;
                    t->slot = i;
                    return -1;
                }
            }
        }
        if (gPoolInfo.size[1] >= size && gPools.free[1] != 0) {
            for (i = 0; i < gPoolInfo.count[1]; i++) {
                if (gPools.used[1][i] == 0) {
                    gPools.used[1][i] = 0xFF;
                    gPools.free[1]--;
                    t->vals = gPools.ptr[1][i];
                    t->pool = 2;
                    t->slot = i;
                    return -1;
                }
            }
        }
        if (gPoolInfo.size[0] >= size && gPools.free[0] != 0) {
            for (i = gPoolInfo.count[0] - 1; i > 0; i--) {
                if (gPools.used[0][i] == 0) {
                    gPools.used[0][i] = 0xFF;
                    gPools.free[0]--;
                    t->vals = gPools.ptr[0][i];
                    t->pool = 1;
                    t->slot = i;
                    return -1;
                }
            }
        }
        if (gCurTask->flags & 0x10) {
            return 0;
        }
        if (!(t->flags & 0x10)) {
            freed = func_800736AC(size);
            if (freed == 0) {
                break;
            }
            D_800B6CA8++;
        }
    } while (freed);
    D_800B6BC0++;
    return 0;
}

void func_80074658(void) {
    s32 left;
    u8 *p;
    s16 i;

    if (gPoolInfo.count[0] < gPoolInfo.unkE) {
        gPoolInfo.count[0] = gPoolInfo.unkE + 1;
    }
    if (gPoolInfo.size[0] & 3) {
        gPoolInfo.size[0] = (gPoolInfo.size[0] + 3) & ~3;
    }
    if (gPoolInfo.size[1] & 3) {
        gPoolInfo.size[1] = (gPoolInfo.size[1] + 3) & ~3;
    }
    if (gPoolInfo.size[2] & 3) {
        gPoolInfo.size[2] = (gPoolInfo.size[2] + 3) & ~3;
    }
    left = 0x10000;
    p = gTaskMem;
    left -= gPoolInfo.size[0] * gPoolInfo.unkE;
    p += gPoolInfo.size[0] * gPoolInfo.unkE;
    for (i = 0; i < gPoolInfo.count[0]; i++) {
        if (i >= gPoolInfo.unkE) {
            if (left - gPoolInfo.size[0] < 0) {
                gPoolInfo.count[0] = i;
                break;
            }
            gPool0Ptrs[i] = p;
            gPool0Used[i] = 0;
            p += gPoolInfo.size[0];
            left -= gPoolInfo.size[0];
        }
    }
    if (left > 0) {
        for (i = 0; i < gPoolInfo.count[1]; i++) {
            if (left - gPoolInfo.size[1] < 0) {
                gPoolInfo.count[1] = i;
                break;
            }
            gPool1Ptrs[i] = p;
            gPool1Used[i] = 0;
            p += gPoolInfo.size[1];
            left -= gPoolInfo.size[1];
        }
    } else {
        gPoolInfo.count[1] = 0;
    }
    if (left > 0) {
        for (i = 0; ; i++) {
            if (left - gPoolInfo.size[2] < 0) {
                gPoolInfo.count[2] = i;
                break;
            }
            gPool2Ptrs[i] = p;
            gPool2Used[i] = 0;
            p += gPoolInfo.size[2];
            left -= gPoolInfo.size[2];
        }
        gPoolInfo.count[2] = i;
    } else {
        gPoolInfo.count[2] = 0;
    }
    gPoolInfo.left = left;
    gPoolInfo.total = gPoolInfo.count[0] + gPoolInfo.count[1] + gPoolInfo.count[2];
    gPools.free[2] = gPoolInfo.count[2];
    gPools.free[1] = gPoolInfo.count[1];
    gPools.free[0] = gPoolInfo.count[0] - gPools.free[0];
}

struct Task *func_80074950(void (*fn)(), s16 flags) {
    struct Task *t;
    struct Task *next;
    s16 found;
    s16 i;

    if (gFreeTasks == NULL) {
        return NULL;
    }
    t = gFreeTasks;
    if (gPools.free[0] == 0) {
        return NULL;
    }
    found = 0;
    for (i = 1; i < gPoolInfo.unkE; i++) {
        if (gPool0Used[i] == 0) {
            gPool0Used[i] = 0xFF;
            gPools.free[0]--;
            t->vals = gPools.ptr[0][i];
            t->pool = 0;
            t->slot = i;
            found = -1;
            break;
        }
    }
    if (found == 0) {
        return NULL;
    }
    next = gFreeTasks->next;
    t->func = fn;
    t->saved = fn;
    gCurTask->next->prev = t;
    t->next = gCurTask->next;
    gCurTask->next = t;
    t->prev = gCurTask;
    t->args[0] = gTaskArgs[0];
    t->args[1] = gTaskArgs[1];
    t->args[2] = gTaskArgs[2];
    gFreeTasks = next;
    t->id = gNextTaskId++;
    t->r = 0xFF;
    t->g = 0xFF;
    t->b = 0xFF;
    t->flags = flags;
    t->cleanup = NULL;
    return t;
}

typedef struct {
    s32 x;
    s32 y;
} GunSum;

extern volatile s32 D_800B7148[];
extern volatile s32 D_800B7310[];
extern volatile s32 D_800B6CF8[];
extern volatile s32 D_800B6E30[];
extern volatile s32 D_800B6FB0[];
extern DVECTOR D_801F6C5C[];
extern DVECTOR D_801F6C6C[];
extern DVECTOR D_8015EB24[];
extern GunSum D_8015EB14;
extern s16 D_800B70C8;
u16 func_80078988(u16 bits, s16 idx);

void func_80074AE4(void) {
    s16 i = 2;

    while (i--) {
        volatile s32 *press = D_800B6CF8;
        s16 *mode = &D_800B6B70;
        DVECTOR *pos = &D_801F6C5C[1];
        GunSum *sum = &D_8015EB14;

        gPadPressed[i] = press[i];
        D_800B7148[i] = D_800B6E30[i];
        if (mode[i] == 3) {
            D_800B7310[i] = D_800B7148[i];
            D_800B7258[i] = gPadPressed[i];
        } else {
            D_800B7310[i] = func_80078988(D_800B7148[i], D_800B70C8);
            D_800B7258[i] = func_80078988(gPadPressed[i], D_800B70C8);
        }
        press[i] = 0;
        D_800B6E30[i] = 0;
        if (mode[i] == 2) {
            u16 x;
            u16 y;

            x = D_801F6C6C[i].vx;
            y = D_801F6C6C[i].vy;
            D_801F6C6C[i].vx = 0;
            D_801F6C6C[i].vy = 0;
            D_8015EB24[i].vx = x;
            D_8015EB24[i].vy = y;
        } else if (mode[i] == 4) {
            s32 x;
            s32 y;

            if (D_800B6B30 != 0) {
                x = sum->x / D_800B6B30;
                y = sum->y / D_800B6B30;
                sum->x = 0;
                sum->y = 0;
                D_800B6B30 = 0;
                D_800B7388 = -1;
                pos->vx = x;
                pos->vy = y;
            } else {
                D_800B7388 = 0;
            }
        }
    }
    if ((&D_800B6B70)[0] == 0) {
        (&D_800B6B70)[1] = 0;
        D_800B6FB0[1] = 0;
        D_800B7258[1] = 0;
        D_800B7310[1] = 0;
        gPadPressed[1] = 0;
        ((volatile s32 *)&D_800B6D60)[1] = 0;
        D_800B7148[1] = 0;
    }
}

typedef struct {
    u8 status;
    u8 id;
    u16 buttons;
    u8 unk4;
    u8 count;
    struct {
        u16 y;
        u16 x;
    } pos[1];
} GunPacket;

typedef struct {
    u8 b[4];
} Unk800B67A0;

extern Unk800B67A0 D_800B67A0;
extern volatile s32 D_800B6FB0[];
extern volatile s32 D_800B6DC0[];
extern volatile s32 D_800B6CF8[];
extern volatile s32 D_800B6E30[];
extern DVECTOR D_801F6C5C[];
extern DVECTOR D_801F6C6C[];
extern s16 D_800B73A0;
extern s16 D_800B70B8;
extern u16 D_8009B47E;
extern u16 D_8009B470;
extern u16 D_8009B484;
extern s16 D_800B70C8;
u16 func_80078988(u16 bits, s16 idx);

void func_80074DFC(void) {
    Unk800B67A0 unused = D_800B67A0;
    s16 i = 2;
    s16 n;
    u32 x;
    u32 y;
    s32 dx;
    GunPacket *gun;

    while (i--) {
        s16 *mode = &D_800B6B70;

        if ((&D_800B6C40)[i][0] != 0) {
            D_800B6FB0[i] = 0;
            ((volatile s32 *)&D_800B6D60)[i] = 0;
            mode[i] = 0;
        } else if ((&D_800B6C40)[i][1] == 0x31) {
            if (D_800B73A0 == 3) {
                D_800B6FB0[i] = 0;
                ((volatile s32 *)&D_800B6D60)[i] = 0;
            } else {
                if (mode[i] != 4) {
                    D_800B70B8 = 1;
                    mode[i] = 4;
                    D_800B7068 = -1;
                } else {
                    gun = (GunPacket *)(&D_800B6C40)[i];
                    D_800B6DC0[i] = ((volatile s32 *)&D_800B6D60)[i];
                    ((volatile s32 *)&D_800B6D60)[i] = (u16)~gun->buttons;
                    D_800B6CF8[i] |= ~D_800B6DC0[i] & ((volatile s32 *)&D_800B6D60)[i];
                    D_800B6E30[i] |= ~((volatile s32 *)&D_800B6D60)[i] & D_800B6DC0[i];
                    D_800B6FB0[i] = ((volatile s32 *)&D_800B6D60)[i];
                    if (gun->count != 0) {
                        x = 0;
                        y = 0;
                        n = gun->count;
                        while (n--) {
                            x += gun->pos[n].x;
                            y += gun->pos[n].y;
                        }
                        x /= gun->count;
                        y /= gun->count;
                        x -= 140;
                        x = (x << 9) / 1650;
                        if (gSaveData->usRelease != 0) {
                            y -= 16;
                        } else {
                            y -= 54;
                        }
                        D_8015EB14.x += x;
                        D_8015EB14.y += y;
                        D_800B6B30++;
                    }
                }
            }
        } else if ((&D_800B6C40)[i][1] == 0x41) {
            if (mode[i] != 1) {
                D_800B7068 = -1;
                D_8009B484 = D_8009B47E + D_8009B470;
            }
            D_800B6DC0[i] = ((volatile s32 *)&D_800B6D60)[i];
            ((volatile s32 *)&D_800B6D60)[i] = ((&D_800B6C40)[i][3] + ((&D_800B6C40)[i][2] << 8)) ^ 0xFFFF;
            D_800B6CF8[i] |= ~D_800B6DC0[i] & ((volatile s32 *)&D_800B6D60)[i];
            D_800B6E30[i] |= ~((volatile s32 *)&D_800B6D60)[i] & D_800B6DC0[i];
            mode[i] = 1;
            D_800B6FB0[i] = func_80078988(((volatile s32 *)&D_800B6D60)[i], D_800B70C8);
        } else if ((&D_800B6C40)[i][1] == 0x12) {
            if (D_800B73A0 == 3) {
                D_800B6FB0[i] = 0;
                ((volatile s32 *)&D_800B6D60)[i] = 0;
            } else {
                if (mode[i] != 2) {
                    D_800B70B8 = 2;
                    D_801F6C5C[i].vx = 0x100;
                    D_801F6C5C[i].vy = 0x78;
                    D_800B7068 = -1;
                }
                mode[i] = 2;
                D_800B6DC0[i] = ((volatile s32 *)&D_800B6D60)[i];
                ((volatile s32 *)&D_800B6D60)[i] = (u8)~(&D_800B6C40)[i][3];
                D_800B6CF8[i] |= ~D_800B6DC0[i] & ((volatile s32 *)&D_800B6D60)[i];
                D_800B6E30[i] |= ~((volatile s32 *)&D_800B6D60)[i] & D_800B6DC0[i];
                D_800B6FB0[i] = ((volatile s32 *)&D_800B6D60)[i];
                dx = (s8)(&D_800B6C40)[i][4];
                D_801F6C6C[i].vx += dx;
                D_801F6C5C[i].vx += dx;
                dx = (s8)(&D_800B6C40)[i][5];
                D_801F6C6C[i].vy += dx;
                D_801F6C5C[i].vy += dx;
            }
        } else if ((&D_800B6C40)[i][1] == 0x23) {
            if (D_800B73A0 == 2) {
                D_800B6FB0[i] = 0;
                ((volatile s32 *)&D_800B6D60)[i] = 0;
            } else {
                if (mode[i] != 3) {
                    D_800B7068 = -1;
                }
                D_800B6DC0[i] = ((volatile s32 *)&D_800B6D60)[i];
                ((volatile s32 *)&D_800B6D60)[i] = ((&D_800B6C40)[i][3] + ((&D_800B6C40)[i][2] << 8)) ^ 0xFFFF;
                D_800B6CF8[i] |= ~D_800B6DC0[i] & ((volatile s32 *)&D_800B6D60)[i];
                D_800B6E30[i] |= ~((volatile s32 *)&D_800B6D60)[i] & D_800B6DC0[i];
                D_800B6FB0[i] = ((volatile s32 *)&D_800B6D60)[i];
                mode[i] = 3;
                D_801F6C5C[0].vx = D_801F6C6C[0].vx = (&D_800B6C40)[i][4];
                D_801F6C5C[1].vx = D_801F6C6C[1].vx = (&D_800B6C40)[i][5];
                D_801F6C5C[2].vx = D_801F6C6C[2].vx = (&D_800B6C40)[i][6];
            }
        } else {
            D_800B6FB0[i] = 0;
            ((volatile s32 *)&D_800B6D60)[i] = 0;
            mode[i] = 0;
        }
    }
}

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/system", D_800B67A0);

extern s32 GetRCnt(s32 spec);

extern s32 gRandSeed;

s16 randRange(s32 range) {
    s32 r;

    r = gRandSeed = GetRCnt(0xF2000000) * 39 + (s16)range + gFrameCount + gRandSeed;
    if ((s16)range == 0) {
        return 0;
    }
    if (r < 0) {
        r = -r;
    }
    return (s16)(r % (s16)range);
}

MATRIX *setViewRotation3(SVECTOR *rot, MATRIX *m) {
    u16 ax, ay, az;
    s16 cx, sx, cy, sy, cz, sz;
    s32 sxsy, sxcy;

    ax = rot->vx;
    ay = rot->vy;
    sx = gSinTable[ax & 0xFFF];
    sy = gSinTable[ay & 0xFFF];
    sxsy = sx * sy;
    cy = gSinTable[(ay + 0x400) & 0xFFF];
    sxcy = sx * cy;
    az = rot->vz;
    cz = gSinTable[(az + 0x400) & 0xFFF];
    sz = gSinTable[az & 0xFFF];
    cx = gSinTable[(ax + 0x400) & 0xFFF];
    m->m[0][0] = -((cy * cz + (s16)(sxsy >> 12) * sz) >> 12);
    m->m[0][1] = -((-cx * sz) >> 12);
    m->m[0][2] = -((-sy * cz + (s16)(sxcy >> 12) * sz) >> 12);
    m->m[1][0] = -((cy * sz - (s16)(sxsy >> 12) * cz) >> 12);
    m->m[1][1] = -((cx * cz) >> 12);
    m->m[1][2] = -((-sy * sz - (s16)(sxcy >> 12) * cz) >> 12);
    m->m[2][1] = sx;
    m->m[2][0] = (u32)(cx * sy) >> 12;
    m->m[2][2] = (u32)(cx * cy) >> 12;
    return m;
}

void transformPointView(SVECTOR *rot, SVECTOR *v, SVECTOR *base, SVECTOR *out) {
    VECTOR tmp;

    setViewRotation3(rot, &gTempMatrix);
    ApplyMatrix(&gTempMatrix, v, &tmp);
    out->vx = base->vx + tmp.vx;
    out->vy = base->vy + tmp.vy;
    out->vz = base->vz + tmp.vz;
}
