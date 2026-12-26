#include "common.h"
#include "psyq/libgpu.h"
#include "psyq/libcd.h"

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", start);

void __main(void) {
}

void SpuSetVoiceAttr(void *attr) {
    _SpuSetVoiceAttr(attr, 0, 0x17, 0);
}

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", _SpuSetVoiceAttr);

extern volatile u16 *gSpuRegs;
extern u32 gSpuKeyStat;

int SpuGetKeyStatus(u32 voice) {
    int i;
    int ch = -1;
    u16 env;

    for (i = 0; i < 24; i++) {
        if (voice & (1 << i)) {
            ch = i;
            break;
        }
    }
    if (ch == -1) {
        return -1;
    }
    env = gSpuRegs[ch * 8 + 6];
    if (gSpuKeyStat & (1 << ch)) {
        if (env) {
            return 1;
        }
        return 3;
    }
    if (env) {
        return 2;
    }
    return 0;
}

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", _spu_note2pitch);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", _spu_pitch2note);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", SpuSetReverbModeParam);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", _spu_setReverbAttr);

/* One block of the SPU RAM allocation table set up by SpuInitMalloc. The top
 * bits of addr flag the entry: 0x80000000 free, 0x40000000 end of table. */
typedef struct {
    u32 addr;
    u32 size;
} SpuMallocRec;

extern SpuMallocRec *gSpuMemList;

int _SpuIsInAllocateArea(u32 addr) {
    int i;
    u32 a;

    for (i = 0;; i++) {
        a = gSpuMemList[i].addr;
        if (a & 0x80000000) {
            continue;
        }
        if (a & 0x40000000) {
            break;
        }
        a &= 0x0FFFFFFF;
        if (a >= addr || addr < a + gSpuMemList[i].size) {
            return 1;
        }
    }
    return 0;
}

extern SpuMallocRec *gSpuMemList;
extern int gSpuAddrShift;

int _SpuIsInAllocateArea_(u32 addr) {
    int i;
    u32 a;

    addr <<= gSpuAddrShift;
    for (i = 0;; i++) {
        a = gSpuMemList[i].addr;
        if (a & 0x80000000) {
            continue;
        }
        if (a & 0x40000000) {
            break;
        }
        a &= 0x0FFFFFFF;
        if (a >= addr || addr < a + gSpuMemList[i].size) {
            return 1;
        }
    }
    return 0;
}

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", SpuSetCommonAttr);

extern volatile u16 *gSpuRegs;

int _spu_reset(void) {
    volatile int i, n;
    u16 c = gSpuRegs[0xD5];

    gSpuRegs[0xD5] = c & 0x7FCF;
    n = 13;
    for (i = 0; i < 240; i++) {
        n *= 3;
    }
    c &= 0xFFCF;
    gSpuRegs[0xD5] = c;
    return 0;
}

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", _spu_init);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", _spu_writeByIO);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", _spu_FiDMA);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", _spu_r_);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", _spu_t);

extern int gSpuTransMode;
extern u16 gSpuTransferAddr;
extern int gSpuAddrShift;

int _spu_write(u8 *addr, u32 size) {
    if (gSpuTransMode == 0) {
        _spu_t(2, gSpuTransferAddr << gSpuAddrShift);
        _spu_t(1);
        _spu_t(3, addr, size);
    } else {
        _spu_writeByIO(addr, size);
    }
    return size;
}

extern u16 gSpuTransferAddr;
extern int gSpuAddrShift;

int _spu_read(int addr, int size) {
    _spu_t(2, gSpuTransferAddr << gSpuAddrShift);
    _spu_t(0);
    _spu_t(3, addr, size);
    return size;
}

extern volatile u16 *gSpuRegs;
extern int gSpuAddrShift;

void _spu_FsetRXX(int index, u32 value, int mode) {
    if (mode == 0) {
        gSpuRegs[index] = value;
    } else {
        gSpuRegs[index] = value >> gSpuAddrShift;
    }
}

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", _spu_FsetRXXa);

extern volatile u16 *gSpuRegs;
extern int gSpuAddrShift;

int _spu_FgetRXXa(int index, int mode) {
    u16 v = gSpuRegs[index];

    if (mode == -1) {
        return v;
    }
    return v << gSpuAddrShift;
}

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", SpuClearReverbWorkArea);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", _SpuInit);

extern int gSpuStarted, gSpuStartState, gSpuEvDma;
void _spu_FiDMA();

void SpuStart(void) {
    if (gSpuStarted == 0) {
        gSpuStarted = 1;
        EnterCriticalSection();
        gSpuStartState = 0;
        _SpuDataCallback(_spu_FiDMA);
        gSpuEvDma = OpenEvent(0xF0000009, 0x20, 0x2000, 0);
        EnableEvent(gSpuEvDma);
        ExitCriticalSection();
    }
}

void *_SpuDataCallback(void (*func)()) {
    return (void *)DMACallback(4, func);
}

void SsUtReverbOff(void) {
    _SpuInit(0);
}

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", SpuSetReverb);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", SpuQuit);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", SpuIsTransferCompleted);

extern SpuMallocRec *gSpuMemList;
extern int gSpuMallocUsed, gSpuMallocMax;
extern int gSpuAddrShift;

int SpuInitMalloc(int num, SpuMallocRec *top) {
    if (num > 0) {
        top->addr = 0x40001010;
        gSpuMemList = top;
        gSpuMallocUsed = 0;
        gSpuMallocMax = num;
        top->size = (0x10000 << gSpuAddrShift) - 0x1010;
        return num;
    }
    return 0;
}

extern int gSpuTransferMode, gSpuTransMode;

void SpuSetTransferMode(int mode) {
    int m;

    switch (mode) {
    case 0:
        m = 0;
        break;
    case 1:
        m = 1;
        break;
    default:
        m = 0;
        break;
    }
    gSpuTransferMode = mode;
    gSpuTransMode = m;
}

extern u16 gSpuTransferAddr;

u32 SpuSetTransferStartAddr(u32 addr) {
    gSpuTransferAddr = _spu_FsetRXXa(-1, addr);
    return addr;
}

extern int gSpuTransferCallback, gSpuTransferDone;

u32 SpuRead(u8 *addr, u32 size) {
    if (size > 0x7F000) {
        size = 0x7F000;
    }
    _spu_write(addr, size);
    if (gSpuTransferCallback == 0) {
        gSpuTransferDone = 0;
    }
    return size;
}

extern volatile u16 *gSpuRegs;
extern u32 gSpuKeyStat;

void SpuSetKey(int on, u32 voices) {
    u32 v = voices & 0xFFFFFF;
    u16 lo = v;
    u16 hi = v >> 16;
    switch (on) {
    case 1:
        gSpuRegs[0xC4] = lo;
        gSpuRegs[0xC5] = hi;
        gSpuKeyStat |= v;
        break;
    case 0:
        gSpuRegs[0xC6] = lo;
        gSpuRegs[0xC7] = hi;
        gSpuKeyStat &= ~v;
        break;
    }
}

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", SpuMalloc);

extern int gSpuReverbAreaAddr, gSpuReverbAreaOn;

int SpuReserveReverbWorkArea(int on) {
    if (on && !_SpuIsInAllocateArea_(gSpuReverbAreaAddr)) {
        gSpuReverbAreaOn = 1;
        return 1;
    }
    gSpuReverbAreaOn = 0;
    return 0;
}

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", _spu_gcSPU);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", cb_read);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", cd_read_retry);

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
INCLUDE_ASM("asm/dh2/nonmatchings/psyq", CdRead);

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

int CdReset(int mode) {
    if (mode == 2) {
        CD_initintr();
        return 1;
    }
    if (CD_init()) {
        return 0;
    }
    if (mode == 1 && CD_initvol()) {
        return 0;
    }
    return 1;
}

void CdFlush(void) {
    CD_flush();
}

extern int gLibCdDebug;

int CdSetDebug(int level) {
    int old = gLibCdDebug;

    gLibCdDebug = level;
    return old;
}

extern char *gCdComNames[];
extern char D_80088C70[];

char *CdComstr(u8 com) {
    if (com >= 0x1C) {
        return D_80088C70;
    }
    return gCdComNames[com];
}

extern char *gCdIntrNames[];
extern char D_80088C70[];

char *CdIntstr(u8 intr) {
    if (intr >= 7) {
        return D_80088C70;
    }
    return gCdIntrNames[intr];
}

int CdSync(int a, u8 *b) {
    return CD_sync(a, b);
}

int CdReady(int a, int b) {
    return CD_ready(a, b);
}

extern void (*gLibCdSyncCallback)();

void *CdSyncCallback(void *func) {
    void *old = gLibCdSyncCallback;

    gLibCdSyncCallback = func;
    return old;
}

extern void (*gLibCdReadyCallback)();

void *CdReadyCallback(void (*func)()) {
    void *old = gLibCdReadyCallback;

    gLibCdReadyCallback = func;
    return old;
}

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", CdControl);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", CdControlF);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", CdControlB);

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

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", getintr);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", CD_sync);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", CD_ready);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", CD_cw);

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

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", CD_flush);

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

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", CD_initintr);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", CD_init);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", CD_datasync);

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

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", callback);

extern char D_80088EC8[];

void def_cbsync(void);
void def_cbready(void);
void def_cbread(void);

int CdInit(void) {
    int i = 4;

retry:
    if (CdReset(1) != 1) {
        if (i-- != 0) {
            goto retry;
        }
        printf(D_80088EC8);
        return 0;
    }
    CdSyncCallback(def_cbsync);
    CdReadyCallback(def_cbready);
    CdReadCallback(def_cbread);
    return 1;
}

void def_cbsync(void) {
    DeliverEvent(0xF0000003, 0x20);
}

void def_cbready(void) {
    DeliverEvent(0xF0000003, 0x40);
}

void def_cbread(void) {
    DeliverEvent(0xF0000003, 0x40);
}

extern int gStreamNoLoc;
void data_ready_callback(void);
void StCdInterrupt2(void);

int CdRead2(int mode) {
    u8 param[4];

    param[0] = mode;
    CdControl(0xE, param, 0);
    if (mode & 0x100) {
        if (mode & 0x20) {
            gStreamNoLoc = 0;
        } else {
            gStreamNoLoc = 1;
        }
        CdDataCallback(data_ready_callback);
        CdReadyCallback(StCdInterrupt2);
    }
    return CdControl(0x1B, 0, 0);
}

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

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", CdGetToc2);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", StCdInterrupt);

void mem2mem(u32 *dst, u32 *src, u32 n) {
    u32 i;

    for (i = 0; i < n; i++) {
        *dst++ = *src++;
    }
}

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", dma_execute);

extern u32 *gStreamRing;

int init_ring_status(int start, u32 n) {
    u32 i;
    u32 *p;

    for (i = 0; i < n; i++) {
        p = &gStreamRing[(i + start) * 8];
        *p = 0;
    }
}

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

extern u32 *gStreamRing;
extern u32 gStreamRingSize;
extern int gStreamReadIndex;
extern s32 gStreamEndFrame;

int StGetNext(u32 **addr, u32 **header) {
    volatile u16 *p = (u16 *)&gStreamRing[gStreamReadIndex * 8];

    if (*p == 1) {
        gStreamReadIndex = 0;
        if (gStreamEndFrame != 0) {
            *p = 0;
        }
        p = (u16 *)&gStreamRing[gStreamReadIndex * 8];
    }
    if (*p != 2) {
        return 1;
    }
    *p = 4;
    *addr = (u32 *)((u8 *)&gStreamRing[gStreamRingSize * 8] + gStreamReadIndex * 2016);
    *header = (u32 *)p;
    return 0;
}

extern u32 *gStreamRing;
extern int gStreamFrameIndex, gStreamWriteIndex, gStreamFramePending, gStreamLocFrame;
extern u8 gStreamLoc[];
extern void *gStreamReadyCallback;

void data_ready_callback(void) {
    u32 *p = &gStreamRing[gStreamFrameIndex * 8];

    *(u16 *)p = 2;
    *(CdlLOC *)gStreamLoc = *(CdlLOC *)&p[7];
    gStreamLocFrame = p[2];
    gStreamFrameIndex = gStreamWriteIndex;
    if (gStreamReadyCallback) {
        ((void (*)())gStreamReadyCallback)();
    }
    gStreamFramePending = 0;
}

extern int gStreamNoLoc, gStreamLocFrame;
extern u8 gStreamLoc[];

int StGetBackloc(u8 *loc) {
    if (gStreamNoLoc != 0) {
        return -1;
    }
    CdIntToPos(CdPosToInt(gStreamLoc) + 1, loc);
    return gStreamLocFrame;
}

extern u32 *gStreamRing;
extern u32 gStreamRingSize;
extern int gStreamReadIndex;

int StFreeRing(u32 *base) {
    int i, k;
    s16 n;
    s16 *p;

    k = (base - &gStreamRing[gStreamRingSize * 8]) / 504;
    p = (s16 *)&gStreamRing[k * 8];
    n = p[3];
    if (p[0] != 4) {
        return 1;
    }
    for (i = 0; i < n; i++) {
        *(u16 *)&gStreamRing[(i + k) * 8] = 0;
    }
    gStreamReadIndex = i + k;
    return 0;
}

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", _card_info);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", _card_auto);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", StopCARD);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", StartCARD);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", _card_read);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", CloseEvent);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", EnterCriticalSection);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", close);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", write);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", SysDeqIntRP);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", SysEnqIntRP);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", EnableEvent);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", delete);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", format);

extern volatile u16 *gRcntRegs;

int SetRCnt(int spec, u16 target, int mode) {
    int i = spec & 0xFFFF;
    u16 m = 0x48;

    if (i >= 3) {
        return 0;
    }
    gRcntRegs[i * 8 + 2] = 0;
    gRcntRegs[i * 8 + 4] = target;
    if (i == 0 || i == 1) {
        if (mode & 0x10) {
            m = 0x49;
        }
        if (!(mode & 1)) {
            m |= 0x100;
        }
    } else if (i == 2) {
        if (!(mode & 1)) {
            m = 0x248;
        }
    }
    if (mode & 0x1000) {
        m |= 0x10;
    }
    gRcntRegs[i * 8 + 2] = m;
    return 1;
}

extern volatile u16 *gRcntRegs;

int GetRCnt(int spec) {
    int i = spec & 0xFFFF;

    if (i >= 3) {
        return 0;
    }
    return gRcntRegs[i * 8];
}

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

extern volatile u16 *gRcntRegs;

int ResetRCnt(int spec) {
    int i = spec & 0xFFFF;

    if (i >= 3) {
        return 0;
    }
    gRcntRegs[i * 8] = 0;
    return 1;
}

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", DisableEvent);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", DeliverEvent);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", InitHeap);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", _bu_init);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", nextfile);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", Exec);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", OpenEvent);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", read);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", WaitEvent);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", TestEvent);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", ExitCriticalSection);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", ChangeClearRCnt);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", open);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", firstfile);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", FlushCache);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", GetSp);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", SetSp);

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

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", PAD_dr);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", PAD_init);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", ChangeClearPAD);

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

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", startIntr);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", trapIntr);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", setIntr);

typedef struct {
    u16 started;
    u16 unk2[24];
    u16 mask;
    u32 dmask;
    int jmpbuf[12];
    int stack[1004];
    int unk1018[20];
} IntrEnv;
extern IntrEnv gIntrState;
extern volatile u16 *gIntrMaskReg;
extern volatile u32 *gDpcrReg;
extern volatile u16 *gIrqStatReg;
void ResetEntryInt();

void *stopIntr(void) {
    if (gIntrState.started == 0) {
        return 0;
    }
    EnterCriticalSection();
    gIntrState.mask = *gIntrMaskReg;
    gIntrState.dmask = *gDpcrReg;
    *gIrqStatReg = *gIntrMaskReg = 0;
    *gDpcrReg &= 0x77777777;
    ResetEntryInt();
    gIntrState.started = 0;
    return &gIntrState;
}

void *restartIntr(void) {
    if (gIntrState.started) {
        return 0;
    }
    HookEntryInt(gIntrState.jmpbuf);
    gIntrState.started = 1;
    *gIntrMaskReg = gIntrState.mask;
    *gDpcrReg = gIntrState.dmask;
    ExitCriticalSection();
    return &gIntrState;
}

void memclr_80080800(u32 *p, int n) {
    while (n--) {
        *p++ = 0;
    }
}

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", HookEntryInt);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", ResetEntryInt);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", _96_remove);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", ReturnFromException);

extern u32 gDmaCallbacks[];
extern volatile u32 *gDicrReg;
void trapIntrDMA();
void *setIntrDMA();

void *startIntrDMA(void) {
    memclr_80080AE8(gDmaCallbacks, 8);
    *gDicrReg = 0;
    InterruptCallback(3, trapIntrDMA);
    return setIntrDMA;
}

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", trapIntrDMA);

extern u32 gDmaCallbacks[];
extern volatile u32 *gDicrReg;

void *setIntrDMA(int ch, void (*func)()) {
    void *old = (void *)gDmaCallbacks[ch];

    if (func != old) {
        if (func != 0) {
            gDmaCallbacks[ch] = (u32)func;
            *gDicrReg = (*gDicrReg & 0xFFFFFF) | 0x800000 | (1 << (ch + 16));
        } else {
            gDmaCallbacks[ch] = 0;
            *gDicrReg = ((*gDicrReg & 0xFFFFFF) | 0x800000) & ~(1 << (ch + 16));
        }
    }
    return old;
}

void memclr_80080AE8(u32 *p, int n) {
    while (n--) {
        *p++ = 0;
    }
}

extern void *gVSyncCallbacks[];
extern volatile u32 *gRcnt1ModeReg;
extern volatile int gVSyncCount;
void trapIntrVSync();
void setIntrVSync(int index, void *func);

void *startIntrVSync(void) {
    *gRcnt1ModeReg = 0x107;
    gVSyncCount = 0;
    memclr_80080C10(gVSyncCallbacks, 8);
    InterruptCallback(0, trapIntrVSync);
    return setIntrVSync;
}

extern volatile int gVSyncCount;
extern void *gVSyncCallbacks[];

void trapIntrVSync(void) {
    int i;

    gVSyncCount++;
    for (i = 0; i < 8; i++) {
        if (gVSyncCallbacks[i]) {
            ((void (*)())gVSyncCallbacks[i])();
        }
    }
}

extern void *gVSyncCallbacks[];

void setIntrVSync(int index, void *func) {
    if (func != gVSyncCallbacks[index]) {
        gVSyncCallbacks[index] = func;
    }
}

void memclr_80080C10(u32 *p, int n) {
    while (n--) {
        *p++ = 0;
    }
}

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", VSync);

extern volatile int gVSyncCount;
extern char D_80088FD0[];

void v_wait(int n, int cnt) {
    volatile int c = cnt << 15;

    while (gVSyncCount < n) {
        if (--c == -1) {
            puts(D_80088FD0);
            ChangeClearPAD(0);
            ChangeClearRCnt(3, 0);
            return;
        }
    }
}

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", ResetGraph);

/* libgpu state at 0x800A3F44, after the debug print function */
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
        memset_80083B40((u8 *)&gGpuEnv.disp, -1, sizeof(DISPENV));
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

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", checkRECT);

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

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", PutDispEnv);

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

void SetPriority(u32 *p, int pbc, int pbw) {
    setlen(p, 2);
    p[1] = 0xE6000000 | (pbc ? 2 : 0) | (pbw != 0);
    p[2] = 0;
}

u32 get_mode(int dfe, int dtd, u16 tpage);

void SetDrawMode(DR_MODE *p, int dfe, int dtd, int tpage, RECT *tw) {
    setlen(p, 2);
    p->code[0] = get_mode(dfe, dtd, tpage);
    p->code[1] = get_tw(tw);
}

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", SetDrawEnv);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", get_mode);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", get_cs);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", get_ce);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", get_ofs);

u32 get_tw(RECT *tw) {
    int pr[4];

    if (tw) {
        pr[0] = (tw->x & 0xFF) >> 3;
        pr[2] = (-tw->w & 0xFF) >> 3;
        pr[1] = (tw->y & 0xFF) >> 3;
        pr[3] = (-tw->h & 0xFF) >> 3;
        return 0xE2000000 | (pr[1] << 15) | (pr[0] << 10) | (pr[3] << 5) | pr[2];
    }
    return 0;
}

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", get_dx);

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

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", _clr);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", _dws);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", _drs);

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

extern volatile u32 *gGpuStatusReg, *gGpuDataReg;

int _cwb(u32 *p, int n) {
    *gGpuStatusReg = 0x04000000;
    while (n--) {
        *gGpuDataReg = *p++;
    }
    return 0;
}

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

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", _addque2);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", _exeque);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", _reset);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", _sync);

extern int gGpuTimeoutVblank;
extern int gGpuTimeoutPolls;

void set_alarm(void) {
    gGpuTimeoutVblank = VSync(-1) + 240;
    gGpuTimeoutPolls = 0;
}

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", get_alarm);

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

void memset_80083B40(u8 *p, int c, int n) {
    while (n--) {
        *p++ = c;
    }
}

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", GPU_cw);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", GetTPage);

u16 GetClut(int x, int y) {
    return (y << 6) | ((x >> 4) & 0x3F);
}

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

void SetSemiTrans(void *p, int abe) {
    if (abe) {
        ((P_TAG *)p)->code |= 2;
    } else {
        ((P_TAG *)p)->code &= ~2;
    }
}

void SetShadeTex(void *p, int tge) {
    if (tge) {
        ((P_TAG *)p)->code |= 1;
    } else {
        ((P_TAG *)p)->code &= ~1;
    }
}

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

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", SetDrawTPage);

void SetDrawLoad(u32 *p, RECT *r) {
    int n = (r->w * r->h + 1) / 2;
    int len = n + 4;

    if (n <= 0 || n > 11) {
        len = 0;
    }
    setlen(p, len);
    p[1] = 0x01000000;
    p[2] = 0xA0000000;
    p[3] = *(u32 *)&r->x;
    p[4] = *(u32 *)&r->w;
}

int MargePrim(void *p0, void *p1) {
    int len = ((P_TAG *)p0)->len + ((P_TAG *)p1)->len + 1;

    if (len > 0x20) {
        return -1;
    }
    setlen(p0, len);
    *(u32 *)p1 = 0;
    return 0;
}

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", DumpDrawEnv);

extern char gDumpDispText[], gDumpScreenText[], gDumpInterText[], gDumpRgb24Text[];

void DumpDispEnv(DISPENV *env) {
    (*gGpuPrintf)(gDumpDispText, env->disp.x, env->disp.y, env->disp.w, env->disp.h);
    (*gGpuPrintf)(gDumpScreenText, env->screen.x, env->screen.y, env->screen.w, env->screen.h);
    (*gGpuPrintf)(gDumpInterText, env->isinter);
    (*gGpuPrintf)(gDumpRgb24Text, env->isrgb24);
}

extern int gFontCount, gDumpFont;
int FntPrint(char *fmt, ...);

void SetDumpFnt(int id) {
    if (id >= 0 && id <= gFontCount) {
        gDumpFont = id;
        gGpuPrintf = FntPrint;
    }
}

extern u32 gFontImage[];
extern u16 gFontClut, gFontTpage;
extern int gFontCount;
extern u8 gFontStreams[];
u16 LoadClut2(u32 *clut, int x, int y);

void FntLoad(int tx, int ty) {
    gFontClut = LoadClut2(gFontImage, tx, ty + 0x80);
    gFontTpage = LoadTPage(gFontImage + 0x80, 0, 0, tx, ty, 0x80, 0x20);
    gFontCount = 0;
    memset(gFontStreams, 0, 0x180);
}

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", FntOpen);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", FntFlush);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", FntPrint);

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

#define getTPage(tp, abr, x, y)                                                                     \
    ((GetGraphType() == 1 || GetGraphType() == 2)                                                   \
         ? ((((tp) & 3) << 9) | (((abr) & 3) << 7) | (((y) & 0x300) >> 3) | (((x) & 0x3FF) >> 6)) \
         : ((((tp) & 3) << 7) | (((abr) & 3) << 5) | (((y) & 0x100) >> 4) | (((x) & 0x3FF) >> 6) | \
            (((y) & 0x200) << 2)))

DRAWENV *SetDefDrawEnv(DRAWENV *env, int x, int y, int w, int h) {
    int pal = (int)GetVideoMode();

    env->clip.x = x;
    env->clip.y = y;
    env->clip.w = w;
    env->tw.x = 0;
    env->tw.y = 0;
    env->tw.w = 0;
    env->tw.h = 0;
    env->r0 = 0;
    env->g0 = 0;
    env->b0 = 0;
    env->dtd = 1;
    env->clip.h = h;
    if (pal) {
        env->dfe = h < 289;
    } else {
        env->dfe = h < 257;
    }
    env->ofs[0] = x;
    env->ofs[1] = y;
    env->tpage = getTPage(0, 0, 640, 0);
    env->isbg = 0;
    return env;
}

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

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", ReadSZfifo3);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", ReadSZfifo4);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", CompMatrix);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", MulMatrix0);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", MulRotMatrix0);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", MulRotMatrix);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", SetMulMatrix);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", ApplyMatrixLV);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", ApplyRotMatrix);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", ScaleMatrixL);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", PushMatrix);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", PopMatrix);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", ReadRotMatrix);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", ReadLightMatrix);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", ReadColorMatrix);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", gteMIMefunc);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", SetFarColor);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", SquareRoot0);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", ScaleMatrix);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", ApplyMatrix);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", TransMatrix);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", LoadAverage12);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", LoadAverage0);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", LoadAverageShort12);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", LoadAverageShort0);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", LoadAverageByte);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", LoadAverageCol);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", SetRotMatrix);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", RotTransPers);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", RotTransPers3);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", RotTransPers4);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", SetGeomScreen);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", InitGeom);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", _patch_gte);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", func_800863A0);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", SetGeomOffset);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", LocalLight);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", DpqColor);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", NormalColor);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", NormalColor3);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", NormalColorDpq);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", NormalColorDpq3);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", NormalColorCol);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", NormalColorCol3);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", ColorDpq);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", ColorCol);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", AverageSZ3);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", AverageSZ4);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", RotTrans);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", RotNclip3);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", RotNclip4);

void SetFogFar(int a, int h) {
    SetDQA(-a * 64 / h);
    SetDQB(0x1400000);
}

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", SetVertex0);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", SetVertex1);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", SetVertex2);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", SetVertexTri);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", SetRGBfifo);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", SetIR123);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", SetIR0);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", SetSZfifo3);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", SetSZfifo4);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", SetSXSYfifo);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", SetRii);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", SetMAC123);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", SetData32);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", SetDQA);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", SetDQB);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", SetTransMatrix);

void SetFogNear(int a, int h) {
    SetDQA(-(a * 320) / h);
    SetDQB(0x1400000);
}

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", MulMatrix2);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", RotTransSV);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", SquareSS12);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", SquareSS0);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", SquareSL12);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", SquareSL0);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", NormalClip);

void DecDCTReset(int mode) {
    if (mode == 0) {
        ResetCallback();
    }
    MDEC_reset(mode);
}

extern u32 gDctQuantY[], gDctQuantC[], gDctCosTable[];

u32 *DecDCTGetEnv(u32 *env) {
    u32 *d, *s;
    int n;

    d = env;
    s = gDctQuantY;
    n = 16;
    while (n--) {
        *d++ = *s++;
    }
    d = env + 16;
    s = gDctQuantC;
    n = 16;
    while (n--) {
        *d++ = *s++;
    }
    d = env + 32;
    s = gDctCosTable;
    n = 32;
    while (n--) {
        *d++ = *s++;
    }
    return env;
}

extern u32 gMdecQuantTable[], gDctQuantY[], gDctQuantC[], gMdecCosTable[];
void MDEC_in(u32 *buf, u32 size);

u32 *DecDCTPutEnv(u32 *env) {
    int i;
    u32 *src, *dst;

    src = env;
    dst = gDctQuantY;
    i = 16;
    while (i--) {
        *dst++ = *src++;
    }
    dst = gDctQuantC;
    src = env + 16;
    i = 16;
    while (i--) {
        *dst++ = *src++;
    }
    MDEC_in(gMdecQuantTable, 0x20);
    MDEC_in(gMdecCosTable, 0x20);
    return env;
}

int DecDCTBufSize(u32 *bs) {
    return *(u16 *)bs;
}

void DecDCTin(u32 *buf, int mode) {
    if (mode & 1) {
        *buf &= ~0x08000000;
    } else {
        *buf |= 0x08000000;
    }
    if (mode & 2) {
        *buf |= 0x02000000;
    } else {
        *buf &= ~0x02000000;
    }
    MDEC_in(buf, *(u16 *)buf);
}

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

extern volatile u32 *gMdecStatusReg;
extern char D_8008939C[];

int MDEC_in_sync(void) {
    volatile int cnt = 0x100000;

    while (*gMdecStatusReg & 0x20000000) {
        if (--cnt == -1) {
            timeout(D_8008939C);
            return -1;
        }
    }
    return 0;
}

extern volatile u32 *gMdecOutDmaCtrl;
extern char D_800893AC[];

int MDEC_out_sync(void) {
    volatile int cnt = 0x100000;

    while (*gMdecOutDmaCtrl & 0x01000000) {
        if (--cnt == -1) {
            timeout(D_800893AC);
            return -1;
        }
    }
    return 0;
}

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

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", func_80087280);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", DecDCTvlcSize);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", DecDCTvlc);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", bzero);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", memset);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", memcpy);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", strcat);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", printf);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", setjmp);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", strlen);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", strcpy);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", sprintf);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", memchr);

char *memmove(char *dst, char *src, int n) {
    if (dst >= src) {
        while (n-- > 0) {
            dst[n] = src[n];
        }
    } else {
        while (n-- > 0) {
            *dst++ = *src++;
        }
    }
    return dst;
}

INCLUDE_ASM("asm/dh2/nonmatchings/psyq", puts);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", jtbl_80088B64);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", jtbl_80088B84);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", jtbl_80088BA4);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", jtbl_80088BC4);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_80088BE4);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_80088BF4);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_80088C04);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_80088C18);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_80088C2C);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_80088C44);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_80088C5C);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_80088C70);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_80088C78);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_80088C84);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_80088C90);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_80088C9C);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_80088CA8);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_80088CB4);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_80088CC0);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_80088CCC);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_80088CD0);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_80088CDC);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_80088CEC);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_80088CF8);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_80088D00);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_80088D0C);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_80088D18);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_80088D20);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_80088D2C);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_80088D38);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_80088D44);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_80088D50);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_80088D58);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_80088D64);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_80088D6C);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_80088D74);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_80088D80);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_80088D88);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_80088D94);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_80088DA0);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_80088DAC);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_80088DB4);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_80088DC4);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_80088DE0);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_80088DEC);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_80088E08);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_80088E1C);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", jtbl_80088E28);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_80088E3C);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_80088E44);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_80088E50);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_80088E58);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_80088E68);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_80088E70);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_80088EA4);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_80088EB0);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_80088EBC);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_80088EC8);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_80088EE0);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_80088EF0);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_80088F0C);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_80088F20);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_80088F38);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_80088F6C);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_80088F88);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_80088FA4);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_80088FC0);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_80088FD0);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_80088FE0);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_80089014);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_80089034);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", gGraphReverseText);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", gGraphDebugText);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", gGraphQueueText);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", gDrawSyncCallbackText);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", gDispMaskText);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", gDrawSyncText);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_800890E4);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_800890F0);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_80089104);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", gClearImageText);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", gLoadImageText);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", gStoreImageText);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", gMoveImageText);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", gClearOTagText);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", gClearOTagRText);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", gDrawOTagText);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", gPutDrawEnvText);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", gDrawOTagEnvText);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_800891B0);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_800891C8);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_800891FC);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", gDumpTPageText);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", gDumpClutText);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_8008923C);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_80089254);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_80089264);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_8008927C);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_80089288);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", gDumpDispText);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", gDumpScreenText);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", gDumpInterText);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", gDumpRgb24Text);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_800892E4);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", jtbl_800892FC);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", gMdecResetText);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_8008939C);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_800893AC);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", gMdecDmaText);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", gMdecFifoText);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", gMdecTimeoutText);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_8008942C);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", D_80089440);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq", jtbl_80089454);
