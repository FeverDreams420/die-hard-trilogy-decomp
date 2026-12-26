#include "common.h"
#include "psyq/libgpu.h"
#include "psyq/libcd.h"

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", start);

void __main(void) {
}

void SpuSetVoiceAttr(void *attr) {
    _SpuSetVoiceAttr(attr, 0, 0x17, 0);
}

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", _SpuSetVoiceAttr);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", SpuGetKeyStatus);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", _spu_note2pitch);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", _spu_pitch2note);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", SpuSetReverbModeParam);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", _spu_setReverbAttr);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", _SpuIsInAllocateArea);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", _SpuIsInAllocateArea_);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", SpuSetCommonAttr);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", _spu_reset);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", _spu_init);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", _spu_writeByIO);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", _spu_FiDMA);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", _spu_r_);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", _spu_t);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", _spu_write);

extern u16 gSpuTransferAddr;
extern int gSpuAddrShift;

int _spu_read(int addr, int size) {
    _spu_t(2, gSpuTransferAddr << gSpuAddrShift);
    _spu_t(0);
    _spu_t(3, addr, size);
    return size;
}

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", _spu_FsetRXX);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", _spu_FsetRXXa);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", _spu_FgetRXXa);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", SpuClearReverbWorkArea);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", _SpuInit);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", SpuStart);

void *_SpuDataCallback(void (*func)()) {
    return (void *)DMACallback(4, func);
}

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", SpuSetReverbDepth);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", SpuSetReverbVoice);

void SsUtReverbOff(void) {
    _SpuInit(0);
}

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", SpuSetReverb);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", SpuQuit);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", SpuIsTransferCompleted);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", SpuInitMalloc);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", SpuSetTransferMode);

extern u16 gSpuTransferAddr;

u32 SpuSetTransferStartAddr(u32 addr) {
    gSpuTransferAddr = _spu_FsetRXXa(-1, addr);
    return addr;
}

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", SpuRead);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", SpuSetKey);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", SpuMalloc);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", SpuReserveReverbWorkArea);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", _spu_gcSPU);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", _SpuSetAnyVoice);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", cb_read);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", cd_read_retry);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", CdRead);

/* CdRead state at 0x800A295C */
typedef struct {
    int sectors;
    u32 *buf;
    int unk8;
    volatile int mode;
    int size;
    int remain;
    int last;
    int start;
} CdReadState;
extern CdReadState gCdReadState;

int CdReadSync(int mode, u8 *result) {
    int ret;

    do {
        if (VSync(-1) > gCdReadState.start + 1200) {
            ret = -1;
        } else if (gCdReadState.remain < 0 || VSync(-1) > gCdReadState.last + 60) {
            cd_read_retry(1);
            ret = gCdReadState.sectors;
        } else {
            ret = gCdReadState.remain;
        }
    } while (mode == 0 && ret > 0);
    CdReady(1, result);
    return ret;
}

extern void *gCdReadCallback;

void *CdReadCallback(void (*func)()) {
    void *old = gCdReadCallback;

    gCdReadCallback = func;
    return old;
}

extern u8 gLibCdStatus;

int CdStatus(void) {
    return gLibCdStatus;
}

extern u8 gLibCdMode;

int CdMode(void) {
    return gLibCdMode;
}

extern u8 gLibCdLastCom;

int CdLastCom(void) {
    return gLibCdLastCom;
}

extern u8 gLibCdLastPos[];

u8 *CdLastPos(void) {
    return gLibCdLastPos;
}

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", CdReset);

void CdFlush(void) {
    CD_flush();
}

extern int gLibCdDebug;

int CdSetDebug(int level) {
    int old = gLibCdDebug;

    gLibCdDebug = level;
    return old;
}

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", CdComstr);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", CdIntstr);

int CdSync(int a, u8 *b) {
    return CD_sync(a, b);
}

int CdReady(int a, int b) {
    return CD_ready(a, b);
}

extern void *gLibCdSyncCallback;

void *CdSyncCallback(void *func) {
    void *old = gLibCdSyncCallback;

    gLibCdSyncCallback = func;
    return old;
}

extern void *gLibCdReadyCallback;

void *CdReadyCallback(void (*func)()) {
    void *old = gLibCdReadyCallback;

    gLibCdReadyCallback = func;
    return old;
}

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", CdControl);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", CdControlF);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", CdControlB);

int CdMix(void *vol) {
    CD_vol(vol);
    return 1;
}

int CdGetSector(void *madr, int size) {
    return CD_getsector(madr, size) == 0;
}

void *CdDataCallback(void (*func)()) {
    return (void *)DMACallback(3, func);
}

int CdDataSync(int a, int b) {
    return CD_datasync(a, b);
}

CdlLOC *CdIntToPos(int i, CdlLOC *p) {
    int sec, min;

    i += 150;
    sec = i / 75;
    p->sector = itob(i % 75);
    min = sec / 60;
    sec %= 60;
    p->second = itob(sec);
    p->minute = itob(min);
    return p;
}

int CdPosToInt(CdlLOC *p) {
    return (btoi(p->minute) * 60 + btoi(p->second)) * 75 + btoi(p->sector) - 150;
}

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", getintr);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", CD_sync);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", CD_ready);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", CD_cw);

extern volatile u8 *gCdReg0, *gCdReg1, *gCdReg2, *gCdReg3;

int CD_vol(u8 *vol) {
    *gCdReg0 = 2;
    *gCdReg2 = vol[0];
    *gCdReg3 = vol[1];
    *gCdReg0 = 3;
    *gCdReg1 = vol[2];
    *gCdReg2 = vol[3];
    *gCdReg3 = 0x20;
    return 0;
}

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", CD_flush);

typedef struct {
    u8 val0, val1, val2, val3;
} CdlATV;

extern volatile u16 *gCdSpuRegs;
extern volatile u8 *gCdReg0, *gCdReg1, *gCdReg2, *gCdReg3;

int CD_initvol(void) {
    CdlATV vol;

    if (gCdSpuRegs[0x1B8 / 2] == 0 && gCdSpuRegs[0x1BA / 2] == 0) {
        gCdSpuRegs[0x180 / 2] = 0x3FFF;
        gCdSpuRegs[0x182 / 2] = 0x3FFF;
    }
    gCdSpuRegs[0x1B0 / 2] = 0x3FFF;
    gCdSpuRegs[0x1B2 / 2] = 0x3FFF;
    gCdSpuRegs[0x1AA / 2] = 0xC001;
    vol.val0 = vol.val2 = 0x80;
    vol.val1 = vol.val3 = 0;
    *gCdReg0 = 2;
    *gCdReg2 = vol.val0;
    *gCdReg3 = vol.val1;
    *gCdReg0 = 3;
    *gCdReg1 = vol.val2;
    *gCdReg2 = vol.val3;
    *gCdReg3 = 0x20;
    return 0;
}

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", CD_initintr);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", CD_init);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", CD_datasync);

extern volatile u8 *gCdReg0, *gCdReg3;
extern volatile u32 *gCdComDelay, *gCdBusDelay, *gCdDmaEnable, *gCdDmaAddr, *gCdDmaCount, *gCdDmaCtrl;

int CD_getsector(u32 *madr, int size) {
    *gCdReg0 = 0;
    *gCdReg3 = 0x80;
    *gCdBusDelay = 0x20943;
    *gCdComDelay = 0x1323;
    *gCdDmaEnable |= 0x8000;
    *gCdDmaAddr = (u32)madr;
    *gCdDmaCount = size | 0x10000;
    while (!(*gCdReg0 & 0x40)) {
    }
    *gCdDmaCtrl = 0x11000000;
    while (*gCdDmaCtrl & 0x01000000) {
    }
    *gCdComDelay = 0x1325;
    return 0;
}

extern int gLibCdTestParmNum;

void CD_set_test_parmnum(int n) {
    gLibCdTestParmNum = n;
}

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", callback);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", CdInit);

void def_cbsync(void) {
    DeliverEvent(0xF0000003, 0x20);
}

void def_cbready(void) {
    DeliverEvent(0xF0000003, 0x40);
}

void def_cbread(void) {
    DeliverEvent(0xF0000003, 0x40);
}

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", CdRead2);

void StCdInterrupt2(void) {
    StCdInterrupt();
}

extern int gStreamFromMemory, gStreamRgb24, gStreamChannel, gStreamNextChannel, gStreamFrame;
extern void *gStreamReadyCallback, *gStreamEndCallback;
extern s16 gStreamSector;

void StSetStream(int mode, int start, int end, void (*func1)(), void (*func2)()) {
    setStreamRange(1, start, end);
    gStreamFromMemory = 0;
    gStreamReadyCallback = func1;
    gStreamRgb24 = mode & 1;
    gStreamChannel = 0;
    gStreamNextChannel = 0;
    gStreamSector = 0;
    gStreamFrame = 0;
    gStreamEndCallback = func2;
}

int CdGetToc(void *loc) {
    return CdGetToc2(1, loc);
}

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", CdGetToc2);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", StCdInterrupt);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", mem2mem);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", dma_execute);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", init_ring_status);

extern s32 gStreamStartFrame;
extern s32 gStreamEndFrame;
extern s32 gStreamWaitStart;

void setStreamRange(s32 arg0, s32 arg1, s32 arg2) {
    gStreamWaitStart = arg0;
    gStreamStartFrame = arg1;
    gStreamEndFrame = arg2;
}

extern u32 *gStreamRing;
extern u32 gStreamRingSize;

void StSetRing(u32 *ring_addr, u32 ring_size) {
    gStreamRing = ring_addr;
    gStreamRingSize = ring_size;
    StClearRing();
}

extern int gStreamReadIndex, gStreamFrameIndex, gStreamWriteIndex, gStreamFramePending;
extern u32 gStreamRingSize;
extern int gStreamSkipped, gStreamFrame;
extern s16 gStreamSector;

void StClearRing(void) {
    gStreamReadIndex = 0;
    gStreamFrameIndex = 0;
    gStreamWriteIndex = 0;
    gStreamFramePending = 0;
    init_ring_status(0, gStreamRingSize);
    gStreamSkipped = 0;
    gStreamSector = 0;
    gStreamFrame = 0;
}

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", StGetNext);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", data_ready_callback);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", StGetBackloc);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", StFreeRing);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", _card_info);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", _card_auto);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", StopCARD);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", StartCARD);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", _card_read);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", CloseEvent);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", EnterCriticalSection);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", close);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", write);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", SysDeqIntRP);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", SysEnqIntRP);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", EnableEvent);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", delete);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", format);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", SetRCnt);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", GetRCnt);

extern volatile u32 *gIrqRegs;
extern u32 gRcntIrqMasks[];

int StartRCnt(int spec) {
    spec &= 0xFFFF;
    gIrqRegs[1] |= gRcntIrqMasks[spec];
    return spec < 3;
}

extern volatile u32 *gIrqRegs;
extern u32 gRcntIrqMasks[];

int StopRCnt(int spec) {
    spec &= 0xFFFF;
    gIrqRegs[1] &= ~gRcntIrqMasks[spec];
    return 1;
}

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", ResetRCnt);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", DisableEvent);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", DeliverEvent);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", InitHeap);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", _bu_init);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", Exec);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", OpenEvent);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", read);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", WaitEvent);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", TestEvent);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", ExitCriticalSection);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", ChangeClearRCnt);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", open);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", FlushCache);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", GetSp);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", SetSp);

extern void *gVideoMode;

void *SetVideoMode(void *func) {
    void *old = gVideoMode;

    gVideoMode = func;
    return old;
}

extern void *gVideoMode;

void *GetVideoMode(void) {
    return gVideoMode;
}

extern int gPadInitMode;
extern u32 gPadInitBits;

void PadInit(int mode) {
    gPadInitMode = mode;
    gPadInitBits = -1;
    ResetCallback();
    PAD_init(0x20000001, &gPadInitBits);
    ChangeClearPAD(0);
}

extern u32 gPadInitBits;

u32 PadRead(int id) {
    PAD_dr();
    return ~gPadInitBits;
}

void PadStop(void) {
    StopPAD();
}

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", PAD_dr);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", PAD_init);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", ChangeClearPAD);

extern int (**gCallbackFuncs)();

int ResetCallback(void) {
    return gCallbackFuncs[3]();
}

extern int (**gCallbackFuncs)();

int InterruptCallback(int a, int b) {
    return gCallbackFuncs[2](a, b);
}

extern int (**gCallbackFuncs)();

int DMACallback(int a, int b) {
    return gCallbackFuncs[1](a, b);
}

extern int (**gCallbackFuncs)();

int VSyncCallback(void (*func)()) {
    return gCallbackFuncs[5](0, func);
}

extern int (**gCallbackFuncs)();

int VSyncCallbacks(int a, int b) {
    return gCallbackFuncs[5](a, b);
}

extern int (**gCallbackFuncs)();

int StopCallback(int a, int b) {
    return gCallbackFuncs[4](a, b);
}

extern int (**gCallbackFuncs)();

int RestartCallback(int a, int b) {
    return gCallbackFuncs[6](a, b);
}

extern u16 gInCallback;

int CheckCallback(void) {
    return gInCallback;
}

extern volatile u16 *gIntrMaskReg;

int GetIntrMask(void) {
    return *gIntrMaskReg;
}

extern volatile u16 *gIntrMaskReg;

int SetIntrMask(int mask) {
    int old = *gIntrMaskReg;

    *gIntrMaskReg = mask;
    return old;
}

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", startIntr);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", trapIntr);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", setIntr);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", stopIntr);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", restartIntr);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", memclr_8007FD78);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", HookEntryInt);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", ResetEntryInt);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", _96_remove);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", ReturnFromException);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", startIntrDMA);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", trapIntrDMA);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", setIntrDMA);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", memclr_80080060);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", startIntrVSync);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", trapIntrVSync);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", setIntrVSync);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", memclr_80080188);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", VSync);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", v_wait);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", ResetGraph);

/* libgpu state at 0x8009FDD4, after the debug print function */
typedef struct {
    u8 type;
    u8 queue;
    u8 debug;
    u8 reverse;
    s16 w, h;
    u8 unk8[8];
    DRAWENV draw;
    DISPENV disp;
} GpuEnv;
extern int (*gGpuPrintf)(char *fmt, ...);
extern GpuEnv gGpuEnv;

extern u32 (**gGpuFuncs)();
extern char gGraphReverseText[];

int SetGraphReverse(int mode) {
    u8 old = gGpuEnv.reverse;

    if (gGpuEnv.debug >= 2) {
        (*gGpuPrintf)(gGraphReverseText, mode);
    }
    gGpuEnv.reverse = mode;
    gGpuFuncs[4](gGpuFuncs[10](8) | (gGpuEnv.reverse ? 0x08000080 : 0x08000000));
    if (gGpuEnv.type == 2) {
        gGpuFuncs[4](gGpuEnv.reverse ? 0x20000501 : 0x20000504);
    }
    return old;
}

extern char gGraphDebugText[];

int SetGraphDebug(int level) {
    u8 old = gGpuEnv.debug;

    gGpuEnv.debug = level;
    if (level & 0xFF) {
        (*gGpuPrintf)(gGraphDebugText, gGpuEnv.debug, gGpuEnv.type, gGpuEnv.reverse);
    }
    return old;
}

extern u32 (**gGpuFuncs)();
extern char gGraphQueueText[];

int SetGraphQueue(int mode) {
    u8 old = gGpuEnv.queue;

    if (gGpuEnv.debug >= 2) {
        (*gGpuPrintf)(gGraphQueueText, mode);
    }
    if (mode != gGpuEnv.queue) {
        gGpuFuncs[13](1);
        gGpuEnv.queue = mode;
        DMACallback(2, 0);
    }
    return old;
}

int GetGraphType(void) {
    return gGpuEnv.type;
}

int GetGraphDebug(void) {
    return gGpuEnv.debug;
}

extern char gDrawSyncCallbackText[];
extern void *gGpuSyncCallback;

void *DrawSyncCallback(void (*func)()) {
    void *old;

    if (gGpuEnv.debug >= 2) {
        (*gGpuPrintf)(gDrawSyncCallbackText, func);
    }
    old = gGpuSyncCallback;
    gGpuSyncCallback = func;
    return old;
}

extern u32 (**gGpuFuncs)();
extern char gDispMaskText[];

void SetDispMask(int mask) {
    if (gGpuEnv.debug >= 2) {
        (*gGpuPrintf)(gDispMaskText, mask);
    }
    if (mask == 0) {
        memset_800830B8((u8 *)&gGpuEnv.disp, -1, sizeof(DISPENV));
    }
    gGpuFuncs[4](mask ? 0x03000000 : 0x03000001);
}

extern u32 (**gGpuFuncs)();
extern char gDrawSyncText[];

int DrawSync(int mode) {
    if (gGpuEnv.debug >= 2) {
        (*gGpuPrintf)(gDrawSyncText, mode);
    }
    return gGpuFuncs[15](mode);
}

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", checkRECT);

extern u32 (**gGpuFuncs)();
extern char gClearImageText[];

int ClearImage(RECT *rect, u8 r, u8 g, u8 b) {
    checkRECT(gClearImageText, rect);
    return gGpuFuncs[2](gGpuFuncs[3], rect, 8, (b << 16) | (g << 8) | r);
}

extern u32 (**gGpuFuncs)();
extern char gLoadImageText[];

int LoadImage(RECT *rect, u32 *p) {
    checkRECT(gLoadImageText, rect);
    return gGpuFuncs[2](gGpuFuncs[8], rect, 8, p);
}

extern u32 (**gGpuFuncs)();
extern char gStoreImageText[];

int StoreImage(RECT *rect, u32 *p) {
    checkRECT(gStoreImageText, rect);
    return gGpuFuncs[2](gGpuFuncs[7], rect, 8, p);
}

extern u32 (**gGpuFuncs)();
extern char gMoveImageText[];
extern u32 gMoveImagePacket[5];

int MoveImage(RECT *rect, int x, int y) {
    checkRECT(gMoveImageText, rect);
    if (rect->w == 0 || rect->h == 0) {
        return -1;
    }
    gMoveImagePacket[2] = ((u32 *)rect)[0];
    gMoveImagePacket[3] = (y << 16) | (x & 0xFFFF);
    gMoveImagePacket[4] = ((u32 *)rect)[1];
    return gGpuFuncs[2](gGpuFuncs[6], gMoveImagePacket, 0x14, 0);
}

extern char gClearOTagText[];
extern u32 gOTagEnd;

u32 *ClearOTag(u32 *ot, int n) {
    if (gGpuEnv.debug >= 2) {
        (*gGpuPrintf)(gClearOTagText, ot, n);
    }
    while (--n) {
        setlen(ot, 0);
        setaddr(ot, ot + 1);
        ot++;
    }
    *ot = (u32)&gOTagEnd & 0xFFFFFF;
    return ot;
}

extern u32 (**gGpuFuncs)();
extern char gClearOTagRText[];
extern u32 gOTagEnd;

u32 *ClearOTagR(u32 *ot, int n) {
    if (gGpuEnv.debug >= 2) {
        (*gGpuPrintf)(gClearOTagRText, ot, n);
    }
    gGpuFuncs[11](ot, n);
    *ot = (u32)&gOTagEnd & 0xFFFFFF;
    return ot;
}

extern u32 (**gGpuFuncs)();

void DrawPrim(void *p) {
    int len = ((P_TAG *)p)->len;

    gGpuFuncs[15](0);
    gGpuFuncs[5]((u32 *)p + 1, len);
}

extern u32 (**gGpuFuncs)();
extern char gDrawOTagText[];

void DrawOTag(u32 *p) {
    if (gGpuEnv.debug >= 2) {
        (*gGpuPrintf)(gDrawOTagText, p);
    }
    gGpuFuncs[2](gGpuFuncs[6], p, 0, 0);
}

extern u32 (**gGpuFuncs)();
extern char gPutDrawEnvText[];

DRAWENV *PutDrawEnv(DRAWENV *env) {
    if (gGpuEnv.debug >= 2) {
        (*gGpuPrintf)(gPutDrawEnvText, env);
    }
    SetDrawEnv(&env->dr_env, env);
    env->dr_env.tag |= 0xFFFFFF;
    gGpuFuncs[2](gGpuFuncs[6], &env->dr_env, 0x40, 0);
    memcpy(&gGpuEnv.draw, env, sizeof(DRAWENV));
    return env;
}

extern u32 (**gGpuFuncs)();
extern char gDrawOTagEnvText[];

void DrawOTagEnv(u32 *p, DRAWENV *env) {
    if (gGpuEnv.debug >= 2) {
        (*gGpuPrintf)(gDrawOTagEnvText, p, env);
    }
    SetDrawEnv(&env->dr_env, env);
    setaddr(&env->dr_env, p);
    gGpuFuncs[2](gGpuFuncs[6], &env->dr_env, 0x40, 0);
    memcpy(&gGpuEnv.draw, env, sizeof(DRAWENV));
}

extern u8 gCurDrawEnv[];

void *GetDrawEnv(void *env) {
    memcpy(env, gCurDrawEnv, 0x5C);
    return env;
}

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", PutDispEnv);

extern u8 gCurDispEnv[];

void *GetDispEnv(void *env) {
    memcpy(env, gCurDispEnv, 0x14);
    return env;
}

extern u32 (**gGpuFuncs)();

u32 GetODE(void) {
    return gGpuFuncs[14]() >> 31;
}

void SetTexWindow(u32 *p, void *tw) {
    setlen(p, 2);
    p[1] = get_tw(tw);
    p[2] = 0;
}

u32 get_cs(s16 x, s16 y);
u32 get_ce(s16 x, s16 y);

void SetDrawArea(DR_AREA *p, RECT *r) {
    setlen(p, 2);
    p->code[0] = get_cs(r->x, r->y);
    p->code[1] = get_ce(r->x + r->w - 1, r->y + r->h - 1);
}

void SetDrawOffset(u32 *p, s16 *ofs) {
    setlen(p, 2);
    p[1] = get_ofs(ofs[0], ofs[1]);
    p[2] = 0;
}

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", SetPriority);

u32 get_mode(int dfe, int dtd, u16 tpage);

void SetDrawMode(DR_MODE *p, int dfe, int dtd, int tpage, RECT *tw) {
    setlen(p, 2);
    p->code[0] = get_mode(dfe, dtd, tpage);
    p->code[1] = get_tw(tw);
}

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", SetDrawEnv);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", get_mode);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", get_cs);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", get_ce);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", get_ofs);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", get_tw);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", get_dx);

extern volatile u32 *gGpuStatusReg;

u32 _status(void) {
    return *gGpuStatusReg;
}

extern volatile u32 *gOtcDmaAddr, *gOtcDmaCount, *gOtcDmaCtrl, *gGpuDmaEnable;
void set_alarm(void);

int _otc(u32 *ot, int n) {
    *gGpuDmaEnable |= 0x08000000;
    *gOtcDmaCtrl = 0;
    *gOtcDmaAddr = (u32)&ot[n - 1];
    *gOtcDmaCount = n;
    *gOtcDmaCtrl = 0x11000002;
    set_alarm();
    while (*gOtcDmaCtrl & 0x01000000) {
        if (get_alarm()) {
            return -1;
        }
    }
    return n;
}

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", _clr);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", _dws);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", _drs);

extern volatile u32 *gGpuStatusReg;
extern u8 gGpuCtrlShadow[];

void _ctl(u32 n) {
    *gGpuStatusReg = n;
    gGpuCtrlShadow[n >> 24] = n;
}

extern u8 gGpuCtrlShadow[];

int _getctl(int n) {
    return gGpuCtrlShadow[n];
}

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", _cwb);

extern volatile u32 *gGpuStatusReg, *gGpuDmaAddr, *gGpuDmaCount, *gGpuDmaCtrl;

void _cwc(u32 addr) {
    *gGpuStatusReg = 0x04000002;
    *gGpuDmaAddr = addr;
    *gGpuDmaCount = 0;
    *gGpuDmaCtrl = 0x01000401;
}

extern volatile u32 *gGpuStatusReg;
extern volatile u32 *gGpuDataReg;

u32 _param(u32 n) {
    *gGpuStatusReg = n | 0x10000000;
    return *gGpuDataReg & 0xFFFFFF;
}

int _addque(int a, int b, int c) {
    return _addque2(a, b, 0, c);
}

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", _addque2);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", _exeque);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", _reset);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", _sync);

extern int gGpuTimeoutVblank;
extern int gGpuTimeoutPolls;

void set_alarm(void) {
    gGpuTimeoutVblank = VSync(-1) + 240;
    gGpuTimeoutPolls = 0;
}

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", get_alarm);

extern volatile u32 *gGpuStatusReg, *gGpuDataReg;

int _version(int mode) {
    *gGpuStatusReg = 0x10000007;
    if ((*gGpuDataReg & 0xFFFFFF) != 2) {
        *gGpuDataReg = (*gGpuStatusReg & 0x3FFF) | 0xE1001000;
        *gGpuDataReg;
        if (!(*gGpuStatusReg & 0x1000)) {
            return 0;
        }
        if (!(mode & 8)) {
            return 1;
        }
        *gGpuStatusReg = 0x20000504;
        return 2;
    }
    if (!(mode & 8)) {
        return 3;
    }
    *gGpuStatusReg = 0x09000001;
    return 4;
}

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", memset_800830B8);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", GPU_cw);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", GetTPage);

u16 GetClut(int x, int y) {
    return (y << 6) | ((x >> 4) & 0x3F);
}

extern int (*gGpuPrintf)(char *fmt, ...);
extern char gDumpTPageText[];

void DumpTPage(u16 tpage) {
    if (GetGraphType() == 1 || GetGraphType() == 2) {
        (*gGpuPrintf)(gDumpTPageText, (tpage >> 9) & 3, (tpage >> 7) & 3, (tpage << 6) & 0x7C0, (tpage << 3) & 0x300);
    } else {
        (*gGpuPrintf)(gDumpTPageText, (tpage >> 7) & 3, (tpage >> 5) & 3, (tpage << 6) & 0x7C0,
                          ((tpage << 4) & 0x100) + ((tpage >> 2) & 0x200));
    }
}

extern char gDumpClutText[];
extern int (*gGpuPrintf)(char *fmt, ...);

void DumpClut(u16 clut) {
    (*gGpuPrintf)(gDumpClutText, (clut & 0x3F) << 4, clut >> 6);
}

void *NextPrim(void *p) {
    return (void *)(getaddr(p) | 0x80000000);
}

int IsEndPrim(void *p) {
    return getaddr(p) == 0xFFFFFF;
}

void AddPrim(void *ot, void *p) {
    setaddr(p, getaddr(ot));
    setaddr(ot, p);
}

void AddPrims(void *ot, void *p0, void *p1) {
    setaddr(p1, getaddr(ot));
    setaddr(ot, p0);
}

void CatPrim(void *p0, void *p1) {
    setaddr(p0, p1);
}

void TermPrim(void *p) {
    setaddr(p, 0xFFFFFF);
}

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", SetSemiTrans);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", SetShadeTex);

void SetPolyF3(void *p) {
    setlen(p, 4);
    setcode(p, 0x20);
}

void SetPolyFT3(void *p) {
    setlen(p, 7);
    setcode(p, 0x24);
}

void SetPolyG3(void *p) {
    setlen(p, 6);
    setcode(p, 0x30);
}

void SetPolyGT3(void *p) {
    setlen(p, 9);
    setcode(p, 0x34);
}

void SetPolyF4(void *p) {
    setlen(p, 5);
    setcode(p, 0x28);
}

void SetPolyFT4(void *p) {
    setlen(p, 9);
    setcode(p, 0x2C);
}

void SetPolyG4(void *p) {
    setlen(p, 8);
    setcode(p, 0x38);
}

void SetPolyGT4(void *p) {
    setlen(p, 12);
    setcode(p, 0x3C);
}

void SetSprt8(void *p) {
    setlen(p, 3);
    setcode(p, 0x74);
}

void SetSprt16(void *p) {
    setlen(p, 3);
    setcode(p, 0x7C);
}

void SetSprt(void *p) {
    setlen(p, 4);
    setcode(p, 0x64);
}

void SetTile1(void *p) {
    setlen(p, 2);
    setcode(p, 0x68);
}

void SetTile8(void *p) {
    setlen(p, 2);
    setcode(p, 0x70);
}

void SetTile16(void *p) {
    setlen(p, 2);
    setcode(p, 0x78);
}

void SetTile(TILE *p) {
    setlen(p, 3);
    setcode(p, 0x60);
}

void SetLineF2(LINE_F2 *p) {
    setlen(p, 3);
    setcode(p, 0x40);
}

void SetLineG2(LINE_G2 *p) {
    setlen(p, 4);
    setcode(p, 0x50);
}

void SetLineF3(void *p) {
    setlen(p, 5);
    setcode(p, 0x48);
    ((u32 *)p)[5] = 0x55555555;
}

void SetLineG3(void *p) {
    setlen(p, 7);
    setcode(p, 0x58);
    ((u32 *)p)[7] = 0x55555555;
}

void SetLineF4(void *p) {
    setlen(p, 6);
    setcode(p, 0x4C);
    ((u32 *)p)[6] = 0x55555555;
}

void SetLineG4(void *p) {
    setlen(p, 9);
    setcode(p, 0x5C);
    ((u32 *)p)[9] = 0x55555555;
}

void SetBlockFill(void *p) {
    setlen(p, 3);
    setcode(p, 0x2);
}

void SetDrawMove(u32 *p) {
    setlen(p, 5);
    setcode(p, 1);
    p[2] = 0x80000000;
}

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", SetDrawTPage);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", SetDrawLoad);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", MargePrim);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", DumpDrawEnv);

extern char gDumpDispText[], gDumpScreenText[], gDumpInterText[], gDumpRgb24Text[];

void DumpDispEnv(DISPENV *env) {
    (*gGpuPrintf)(gDumpDispText, env->disp.x, env->disp.y, env->disp.w, env->disp.h);
    (*gGpuPrintf)(gDumpScreenText, env->screen.x, env->screen.y, env->screen.w, env->screen.h);
    (*gGpuPrintf)(gDumpInterText, env->isinter);
    (*gGpuPrintf)(gDumpRgb24Text, env->isrgb24);
}

u16 LoadTPage(u32 *pix, int tp, int abr, int x, int y, int w, int h) {
    RECT rect;

    rect.x = x;
    rect.y = y;
    rect.h = h;
    switch (tp) {
    case 0:
        rect.w = w / 4;
        break;
    case 1:
        rect.w = w / 2;
        break;
    case 2:
        rect.w = w;
        break;
    }
    LoadImage(&rect, pix);
    return GetTPage(tp, abr, x, y);
}

u16 LoadClut(u32 *clut, int x, int y) {
    RECT rect;

    rect.x = x;
    rect.y = y;
    rect.w = 256;
    rect.h = 1;
    LoadImage(&rect, clut);
    return GetClut(x, y);
}

u16 LoadClut2(u32 *clut, int x, int y) {
    RECT rect;

    rect.x = x;
    rect.y = y;
    rect.w = 16;
    rect.h = 1;
    LoadImage(&rect, clut);
    return GetClut(x, y);
}

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", SetDefDrawEnv);

DISPENV *SetDefDispEnv(DISPENV *env, int x, int y, int w, int h) {
    env->disp.x = x;
    env->disp.y = y;
    env->disp.w = w;
    env->screen.x = 0;
    env->screen.y = 0;
    env->screen.w = 0;
    env->screen.h = 0;
    env->isrgb24 = 0;
    env->isinter = 0;
    env->pad1 = 0;
    env->pad0 = 0;
    env->disp.h = h;
    return env;
}

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", ReadSZfifo3);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", ReadSZfifo4);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", CompMatrix);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", MulMatrix0);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", MulRotMatrix0);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", MulRotMatrix);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", SetMulMatrix);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", ApplyMatrixLV);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", ApplyRotMatrix);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", ScaleMatrixL);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", PushMatrix);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", PopMatrix);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", ReadRotMatrix);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", ReadLightMatrix);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", ReadColorMatrix);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", gteMIMefunc);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", SetFarColor);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", SquareRoot0);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", ScaleMatrix);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", ApplyMatrix);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", TransMatrix);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", LoadAverage12);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", LoadAverage0);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", LoadAverageShort12);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", LoadAverageShort0);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", LoadAverageByte);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", LoadAverageCol);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", SetRotMatrix);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", RotTransPers);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", RotTransPers3);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", RotTransPers4);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", SetGeomScreen);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", InitGeom);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", _patch_gte);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", func_80084E78);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", SetGeomOffset);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", LocalLight);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", DpqColor);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", NormalColor);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", NormalColor3);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", NormalColorDpq);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", NormalColorDpq3);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", NormalColorCol);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", NormalColorCol3);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", ColorDpq);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", ColorCol);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", AverageSZ3);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", AverageSZ4);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", RotTrans);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", RotNclip3);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", RotNclip4);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", SetFogFar);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", SetVertex0);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", SetVertex1);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", SetVertex2);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", SetVertexTri);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", SetRGBfifo);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", SetIR123);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", SetIR0);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", SetSZfifo3);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", SetSZfifo4);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", SetSXSYfifo);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", SetRii);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", SetMAC123);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", SetData32);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", SetDQA);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", SetDQB);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", RotMatrix);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", SetTransMatrix);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", SetFogNear);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", MulMatrix2);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", NormalClip);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", DecDCTReset);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", DecDCTGetEnv);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", DecDCTPutEnv);

int DecDCTBufSize(u32 *bs) {
    return *(u16 *)bs;
}

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", DecDCTin);

int DecDCTout(u32 *a, int b) {
    return MDEC_out(a, b);
}

int DecDCTinSync(int a, int b) {
    return MDEC_in_sync(a, b);
}

int DecDCToutSync(int a, int b) {
    return MDEC_out_sync(a, b);
}

void *DecDCTinCallback(void (*func)()) {
    return (void *)DMACallback(0, func);
}

void *DecDCToutCallback(void (*func)()) {
    return (void *)DMACallback(1, func);
}

extern volatile u32 *gMdecInDmaCtrl, *gMdecOutDmaCtrl, *gMdecStatusReg;
extern u32 gMdecQuantTable[], gMdecCosTable[];
extern char gMdecResetText[];

void MDEC_reset(int mode) {
    switch (mode) {
    case 0:
        *gMdecStatusReg = 0x80000000;
        *gMdecInDmaCtrl = 0;
        *gMdecOutDmaCtrl = 0;
        *gMdecStatusReg = 0x60000000;
        MDEC_in(gMdecQuantTable, 32);
        MDEC_in(gMdecCosTable, 32);
        break;
    case 1:
        *gMdecStatusReg = 0x80000000;
        *gMdecInDmaCtrl = 0;
        *gMdecOutDmaCtrl = 0;
        *gMdecOutDmaCtrl;
        *gMdecStatusReg = 0x60000000;
        break;
    default:
        printf(gMdecResetText, mode);
        break;
    }
}

extern volatile u32 *gMdecDmaEnable, *gMdecInDmaAddr, *gMdecInDmaCount, *gMdecDataReg, *gMdecInDmaCtrl;

void MDEC_in(u32 *buf, u32 size) {
    MDEC_in_sync();
    *gMdecDmaEnable |= 0x88;
    *gMdecInDmaAddr = (u32)(buf + 1);
    *gMdecInDmaCount = (size >> 5) << 16 | 0x20;
    *gMdecDataReg = *buf;
    *gMdecInDmaCtrl = 0x01000201;
}

extern volatile u32 *gMdecDmaEnable, *gMdecOutDmaCtrl, *gMdecOutDmaAddr, *gMdecOutDmaCount;

void MDEC_out(u32 *buf, u32 size) {
    MDEC_out_sync();
    *gMdecDmaEnable |= 0x88;
    *gMdecOutDmaCtrl = 0;
    *gMdecOutDmaAddr = (u32)buf;
    *gMdecOutDmaCount = (size >> 5) << 16 | 0x20;
    *gMdecOutDmaCtrl = 0x01000200;
}

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", MDEC_in_sync);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", MDEC_out_sync);

extern volatile u32 *gMdecInDmaAddr, *gMdecInDmaCtrl, *gMdecOutDmaAddr, *gMdecOutDmaCtrl, *gMdecStatusReg;
extern char gMdecTimeoutText[], gMdecDmaText[], gMdecFifoText[];

int timeout(char *s) {
    u32 st;

    printf(gMdecTimeoutText, s);
    st = *gMdecStatusReg;
    printf(gMdecDmaText, (*gMdecInDmaCtrl >> 24) & 1, (*gMdecOutDmaCtrl >> 24) & 1, *gMdecInDmaAddr, *gMdecOutDmaAddr);
    printf(gMdecFifoText, (~st >> 31) & 1, (st >> 30) & 1, (st >> 29) & 1, (st >> 28) & 1,
           (st >> 27) & 1, (st >> 25) & 1, (st >> 23) & 1);
    *gMdecStatusReg = 0x80000000;
    *gMdecInDmaCtrl = 0;
    *gMdecOutDmaCtrl = 0;
    *gMdecOutDmaCtrl;
    *gMdecStatusReg = 0x60000000;
    return 0;
}

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", func_80085EE8);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", DecDCTvlcSize);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", DecDCTvlc);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", bzero);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", memset);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", memcpy);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", printf);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", setjmp);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", strcpy);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", sprintf);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", memchr);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", strlen);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", memmove);

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", puts);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", jtbl_800870D8);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", jtbl_800870F8);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", jtbl_80087118);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", jtbl_80087138);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_80087158);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_80087168);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_80087178);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_8008718C);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_800871A0);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_800871B8);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_800871D0);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_800871E4);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_800871EC);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_800871F8);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_80087204);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_80087210);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_8008721C);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_80087228);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_80087234);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_80087240);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_80087244);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_80087250);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_80087260);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_8008726C);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_80087274);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_80087280);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_8008728C);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_80087294);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_800872A0);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_800872AC);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_800872B8);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_800872C4);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_800872CC);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_800872D8);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_800872E0);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_800872E8);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_800872F4);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_800872FC);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_80087308);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_80087314);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_80087320);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_80087328);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_80087338);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_80087354);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_80087360);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_8008737C);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_80087390);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", jtbl_8008739C);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_800873B0);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_800873B8);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_800873C4);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_800873CC);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_800873DC);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_800873E4);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_80087418);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_80087424);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_80087430);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_8008743C);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_80087454);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_80087464);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_80087480);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_80087494);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_800874AC);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_800874E0);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_800874FC);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_80087518);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_80087534);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_80087544);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_80087554);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_80087588);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_800875A8);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", gGraphReverseText);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", gGraphDebugText);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", gGraphQueueText);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", gDrawSyncCallbackText);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", gDispMaskText);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", gDrawSyncText);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_80087658);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_80087664);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_80087678);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", gClearImageText);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", gLoadImageText);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", gStoreImageText);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", gMoveImageText);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", gClearOTagText);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", gClearOTagRText);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", gDrawOTagText);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", gPutDrawEnvText);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", gDrawOTagEnvText);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_80087724);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_8008773C);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_80087770);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", gDumpTPageText);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", gDumpClutText);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_800877B0);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_800877C8);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_800877D8);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_800877F0);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_800877FC);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", gDumpDispText);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", gDumpScreenText);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", gDumpInterText);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", gDumpRgb24Text);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", gMdecResetText);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_80087874);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_80087884);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", gMdecDmaText);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", gMdecFifoText);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", gMdecTimeoutText);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_80087904);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", D_80087918);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", jtbl_8008792C);
