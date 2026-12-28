#include "common.h"
#include "psyq/libcd.h"
#include "psyq/gpu_env.h"

typedef struct {
    u8 sync;
    u8 ready;
    u8 end;
} CdIntr;
extern volatile CdIntr gCdIntr;
extern u8 gCdSyncResult[], gCdReadyResult[], gCdEndResult[];
extern char *gCdComNames[], *gCdIntrNames[];

static __inline__ void copy_result(u8 *dst, u8 *src) {
    int n = 8;

    if (dst) {
        while (n--) {
            *dst++ = *src++;
        }
    }
}

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_cd", D_80088C70);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_cd", D_80088C78);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_cd", D_80088C84);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_cd", D_80088C90);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_cd", D_80088C9C);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_cd", D_80088CA8);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_cd", D_80088CB4);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_cd", D_80088CC0);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_cd", D_80088CCC);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_cd", D_80088CD0);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_cd", D_80088CDC);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_cd", D_80088CEC);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_cd", D_80088CF8);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_cd", D_80088D00);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_cd", D_80088D0C);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_cd", D_80088D18);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_cd", D_80088D20);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_cd", D_80088D2C);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_cd", D_80088D38);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_cd", D_80088D44);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_cd", D_80088D50);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_cd", D_80088D58);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_cd", D_80088D64);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_cd", D_80088D6C);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_cd", D_80088D74);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_cd", D_80088D80);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_cd", D_80088D88);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_cd", D_80088D94);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_cd", D_80088DA0);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_cd", D_80088DAC);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_cd", gCdTimeoutText);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_cd", gCdTimeoutInfoText);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_cd", gCdDiskErrorText);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_cd", gCdDiskErrorInfoText);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_cd", gCdUnknownIntrText);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_cd", gCdUnknownIntrInfoText);

extern volatile u8 *gCdReg0, *gCdReg1, *gCdReg2, *gCdReg3;
extern u8 gLibCdLastCom;
extern int gLibCdStatus, gLibCdError, gLibCdShellOpens, gLibCdDebug, gCdComAttr[4][32];
extern char gCdDiskErrorText[], gCdDiskErrorInfoText[], gCdUnknownIntrText[], gCdUnknownIntrInfoText[];

int getintr(void) {
    volatile u8 intr;
    volatile u8 res[8];
    int i, j, err;

    *gCdReg0 = 1;
    intr = *gCdReg3 & 7;
    err = 0;
    if (intr == 0) {
        return 0;
    }
    while (intr != (*gCdReg3 & 7)) {
        intr = *gCdReg3 & 7;
    }
    for (i = 0; i < 8; i++) {
        if (!(*gCdReg0 & 0x20)) {
            break;
        }
        res[i] = *gCdReg1;
    }
    for (j = i; j < 8; j++) {
        res[j] = 0;
    }
    *gCdReg0 = 1;
    *gCdReg3 = 7;
    *gCdReg2 = 7;
    if (intr != 3 || gCdComAttr[2][gLibCdLastCom]) {
        if (!(gLibCdStatus & 0x10) && (res[0] & 0x10)) {
            gLibCdShellOpens++;
        }
        gLibCdStatus = res[0];
        gLibCdError = res[1];
        err = gLibCdStatus & 0x1D;
    }
    if (intr == 5) {
        puts(gCdDiskErrorText);
        if (gLibCdDebug > 0) {
            printf(gCdDiskErrorInfoText, gCdComNames[gLibCdLastCom], gLibCdStatus, gLibCdError);
        }
    }
    switch (intr) {
    case 3:
        if (err) {
            gCdIntr.sync = 5;
            copy_result(gCdSyncResult, res);
            return 2;
        }
        if (gCdComAttr[0][gLibCdLastCom]) {
            gCdIntr.sync = 3;
            copy_result(gCdSyncResult, res);
            return 1;
        }
        gCdIntr.sync = 2;
        copy_result(gCdSyncResult, res);
        return 2;
    case 2:
        gCdIntr.sync = err ? 5 : 2;
        copy_result(gCdSyncResult, res);
        return 2;
    case 1:
        if (err && i == 1) {
            err = 0;
        }
        gCdIntr.ready = err ? 5 : 1;
        copy_result(gCdReadyResult, res);
        *gCdReg0 = 0;
        *gCdReg3 = 0;
        return 4;
    case 4:
        gCdIntr.ready = gCdIntr.end = 4;
        copy_result(gCdEndResult, res);
        copy_result(gCdReadyResult, res);
        return 4;
    case 5:
        gCdIntr.sync = gCdIntr.ready = 5;
        copy_result(gCdSyncResult, res);
        copy_result(gCdReadyResult, res);
        return 6;
    }
    puts(gCdUnknownIntrText);
    printf(gCdUnknownIntrInfoText, intr);
    return 0;
}

/* timeout of the CD commands at 0x800B78B0 */
typedef struct {
    int limit;
    int count;
    char *name;
} CdAlarm;
extern CdAlarm gCdAlarm;
extern u8 gLibCdLastCom;
extern volatile u8 *gCdReg0;
extern void (*gLibCdSyncCallback)(), (*gLibCdReadyCallback)();
extern char gCdTimeoutText[], gCdTimeoutInfoText[];
void CD_flush(void);

static __inline__ void cd_set_alarm(char *name) {
    gCdAlarm.limit = VSync(-1) + 960;
    gCdAlarm.count = 0;
    gCdAlarm.name = name;
}

static __inline__ int cd_get_alarm(void) {
    if (VSync(-1) > gCdAlarm.limit || gCdAlarm.count++ > 0x3C0000) {
        puts(gCdTimeoutText);
        printf(gCdTimeoutInfoText, gCdAlarm.name, gCdComNames[gLibCdLastCom], gCdIntrNames[gCdIntr.sync],
               gCdIntrNames[gCdIntr.ready]);
        CD_flush();
        return -1;
    }
    return 0;
}

static __inline__ void cd_poll(void) {
    if (CheckCallback()) {
        int index = *gCdReg0 & 3;
        int intr;

        while ((intr = getintr()) != 0) {
            if ((intr & 4) && gLibCdReadyCallback) {
                gLibCdReadyCallback(gCdIntr.ready, gCdReadyResult);
            }
            if ((intr & 2) && gLibCdSyncCallback) {
                gLibCdSyncCallback(gCdIntr.sync, gCdSyncResult);
            }
        }
        *gCdReg0 = index;
    }
}

extern char gCdSyncName[];

int CD_sync(int mode, u8 *result) {
    int intr;

    cd_set_alarm(gCdSyncName);
    while (1) {
        if (cd_get_alarm()) {
            return -1;
        }
        cd_poll();
        intr = gCdIntr.sync;
        if (intr == 2 || intr == 5) {
            gCdIntr.sync = 2;
            copy_result(result, gCdSyncResult);
            return intr;
        }
        if (mode) {
            return 0;
        }
    }
}

extern char gCdReadyName[];

int CD_ready(int mode, u8 *result) {
    int intr;

    cd_set_alarm(gCdReadyName);
    while (1) {
        if (cd_get_alarm()) {
            return -1;
        }
        cd_poll();
        if ((intr = gCdIntr.end) != 0) {
            gCdIntr.end = 0;
            copy_result(result, gCdEndResult);
            return intr;
        }
        if ((intr = gCdIntr.ready) != 0) {
            gCdIntr.ready = 0;
            copy_result(result, gCdReadyResult);
            return intr;
        }
        if (mode) {
            return 0;
        }
    }
}

extern volatile u8 *gCdReg0, *gCdReg1, *gCdReg2;
extern u8 gLibCdLastCom, gLibCdMode, gLibCdLastPos[];
extern int gLibCdDebug, gCdComAttr[4][32];
extern char gCdComText[], gCdNoParamText[], gCdCwName[];

int CD_cw(u8 com, u8 *param, u8 *result, int nowait) {
    int i;

    if (gLibCdDebug >= 2) {
        printf(gCdComText, gCdComNames[com]);
    }
    if (gCdComAttr[3][com] && param == 0) {
        if (gLibCdDebug > 0) {
            printf(gCdNoParamText, gCdComNames[com]);
        }
        return -2;
    }
    CD_sync(0, 0);
    if (com == 2) {
        for (i = 0; i < 4; i++) {
            gLibCdLastPos[i] = param[i];
        }
    }
    gCdIntr.sync = 0;
    if (gCdComAttr[1][com]) {
        gCdIntr.ready = 0;
    }
    *gCdReg0 = 0;
    for (i = 0; i < gCdComAttr[3][com]; i++) {
        *gCdReg2 = param[i];
    }
    gLibCdLastCom = com;
    *gCdReg1 = com;
    if (nowait) {
        return 0;
    }
    cd_set_alarm(gCdCwName);
    while (gCdIntr.sync == 0) {
        if (cd_get_alarm()) {
            return -1;
        }
        cd_poll();
    }
    if (gCdIntr.sync == 2 && com == 0xE) {
        gLibCdMode = param[0];
    }
    copy_result(result, gCdSyncResult);
    return gCdIntr.sync == 5 ? -1 : 0;
}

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

extern volatile u8 *gCdReg0, *gCdReg2, *gCdReg3;
extern volatile u32 *gCdComDelay;

void CD_flush(void) {
    *gCdReg0 = 1;
    while (*gCdReg3 & 7) {
        *gCdReg0 = 1;
        *gCdReg3 = 7;
        *gCdReg2 = 7;
    }
    gCdIntr.ready = gCdIntr.end = 0;
    gCdIntr.sync = 2;
    *gCdReg0 = 0;
    *gCdReg3 = 0;
    *gCdComDelay = 0x1325;
}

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

extern int gLibCdStatus, gLibCdError;
extern void (*gLibCdSyncCallback)(), (*gLibCdReadyCallback)();
void callback(void);

void CD_initintr(void) {
    gLibCdSyncCallback = gLibCdReadyCallback = 0;
    gLibCdStatus = gLibCdError = 0;
    ResetCallback();
    InterruptCallback(2, callback);
}

extern volatile u8 *gCdReg0, *gCdReg2, *gCdReg3;
extern volatile u32 *gCdComDelay;
extern int gLibCdStatus, gLibCdError;
extern u8 gLibCdLastCom, gLibCdMode;
extern void (*gLibCdSyncCallback)(), (*gLibCdReadyCallback)();
extern char gCdInitText[], gCdInitAddrText[], gCdVersionText[];
void callback(void);

int CD_init(void) {
    puts(gCdInitText);
    printf(gCdInitAddrText, gCdVersionText);
    gLibCdLastCom = 0;
    gLibCdMode = 0;
    gLibCdReadyCallback = 0;
    gLibCdSyncCallback = 0;
    gLibCdError = 0;
    gLibCdStatus = 0;
    ResetCallback();
    InterruptCallback(2, callback);
    *gCdReg0 = 1;
    while (*gCdReg3 & 7) {
        *gCdReg0 = 1;
        *gCdReg3 = 7;
        *gCdReg2 = 7;
    }
    gCdIntr.ready = gCdIntr.end = 0;
    gCdIntr.sync = 2;
    *gCdReg0 = 0;
    *gCdReg3 = 0;
    *gCdComDelay = 0x1325;
    CD_cw(1, 0, 0, 0);
    if (gLibCdStatus & 0x10) {
        CD_cw(1, 0, 0, 0);
    }
    if (CD_cw(0xA, 0, 0, 0)) {
        return -1;
    }
    if (CD_cw(0xC, 0, 0, 0)) {
        return -1;
    }
    return CD_sync(0, 0) != 2 ? -1 : 0;
}

extern volatile u32 *gCdDmaCtrl;
extern char gCdDataSyncName[];

int CD_datasync(int mode) {
    cd_set_alarm(gCdDataSyncName);
    while (!cd_get_alarm()) {
        if (!(*gCdDmaCtrl & 0x01000000)) {
            return 0;
        }
        if (mode) {
            return 1;
        }
    }
    return -1;
}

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

extern volatile u8 *gCdReg0;
extern u8 gCdSyncResult[], gCdReadyResult[];
extern void (*gLibCdSyncCallback)(), (*gLibCdReadyCallback)();
int getintr(void);

void callback(void) {
    int index = *gCdReg0 & 3;
    int intr;

    while ((intr = getintr()) != 0) {
        if ((intr & 4) && gLibCdReadyCallback) {
            gLibCdReadyCallback(gCdIntr.ready, gCdReadyResult);
        }
        if ((intr & 2) && gLibCdSyncCallback) {
            gLibCdSyncCallback(gCdIntr.sync, gCdSyncResult);
        }
    }
    *gCdReg0 = index;
}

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

extern int gStreamFromMemory, gStreamRgb24, gStreamChannel, gStreamNextChannel;
extern u32 gStreamFrame;
extern void *gStreamReadyCallback;
extern void (*gStreamEndCallback)();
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

extern int gLibCdDebug;
extern char D_80088EE0[], D_80088EF0[], D_80088F0C[];

int CdGetToc2(int session, CdlLOC *loc) {
    u8 param[8], result[8];
    int track, n, first, last, count;
    void *old;

    param[0] = 1;
    old = (void *)CdSyncCallback(0);
    if (CdControlB(0x13, 0, result) == 0) {
        goto error;
    }
    first = btoi(result[1]);
    last = btoi(result[2]);
    if (gLibCdDebug >= 2) {
        printf(D_80088EE0, first, last);
    }
    param[0] = 0;
    if (CdControlB(0x14, param, result) == 0) {
        goto error;
    }
    loc[0].minute = result[1];
    loc[0].second = result[2];
    loc[0].sector = 0;
    n = 1;
    for (track = first; track <= last; n++, track++) {
        param[0] = itob(track);
        if (CdControlB(0x14, param, result) == 0) {
            goto error;
        }
        loc[n].minute = result[1];
        loc[n].second = result[2];
        loc[n].sector = 0;
    }
    count = n - 1;
    if (gLibCdDebug >= 2) {
        for (n = 0; n <= count; n++) {
            printf(D_80088EF0, loc[n].minute, loc[n].second);
        }
    }
    CdSyncCallback(old);
    return count;

error:
    if (gLibCdDebug) {
        printf(D_80088F0C);
    }
    CdSyncCallback(old);
    return 0;
}

extern int gStreamFramePending, gStreamRgb24, gStreamFromMemory, gStreamSkipped, gStreamNoLoc, gStreamChannel,
    gStreamNextChannel, gStreamFrameIndex, gStreamWriteIndex, gStreamMemSector, gStreamIntrResult;
extern s32 gStreamWaitStart;
extern u32 gStreamStartFrame, gStreamEndFrame, gStreamRingSize, gStreamFrame;
extern s16 gStreamSector;
extern void (*gStreamEndCallback)();
extern u32 *gStreamRing, *gStreamData;
/* sector header: id, type, sector number, sector count, frame number; the position is at [14] */
extern volatile u16 *gStreamHeader;
extern volatile u8 *gStCdReg0, *gStCdReg2, *gStCdReg3;
extern volatile u32 *gStCdDelayReg, *gStComDelayReg, *gStMdecOutDmaCtrl, *gStCdDmaCtrl;

void StCdInterrupt(void) {
    u32 mode;
    volatile u16 unused, status, reason;
    CdlLOC loc;
    u8 result[8];
    u32 i;
    u32 *src, *dst;

    if (gStreamFramePending == 1) {
        return;
    }
    if (gStreamRgb24 && (*gStMdecOutDmaCtrl & 0x1000000)) {
        gStreamSkipped = 1;
        if (gStreamFromMemory) {
            gStreamMemSector++;
        }
        gStreamIntrResult = 1;
        return;
    }
    if (CdReady(1, result) == 5) {
        return;
    }
    status = result[0];
    reason = result[1];
    if (status & 4) {
        gStreamIntrResult = 3;
        return;
    }
    gStreamHeader = (volatile u16 *)&gStreamRing[gStreamWriteIndex * 8];
    if (*gStreamHeader) {
        if (gStreamFromMemory) {
            gStreamMemSector++;
        }
        gStreamIntrResult = 4;
        return;
    }
    /* reset the data request, then ask for the sector */
    *gStCdReg0 = 0;
    *gStCdReg3 = 0;
    *gStCdReg0 = 0;
    *gStCdReg3 = 0x80;
    *gStCdDelayReg = 0x20943;
    *gStComDelayReg = 0x1323;
    if (gStreamNoLoc == 0) {
        for (i = 0; i < 4; i++) {
            ((u8 *)&loc)[i] = *gStCdReg2;
        }
        for (i = 0; i < 8; i++) {
            *gStCdReg2;
        }
    }
    mode = 0x11000000;
    if (gStreamFromMemory) {
        mem2mem(gStreamHeader, gStreamFromMemory + (gStreamMemSector << 11), 8, 0);
    } else {
        dma_execute(3, gStreamHeader, 0, 8, mode, 0, 0);
    }
    while (*gStCdDmaCtrl & 0x1000000)
        ;
    *(CdlLOC *)&gStreamHeader[14] = loc;
    *gStCdDelayReg = 0x20843;
    *gStComDelayReg = 0x1325;
    if (gStreamWaitStart == 1 && gStreamStartFrame) {
        if (gStreamStartFrame != gStreamHeader[4]) {
            *gStreamHeader = 0;
            if (gStreamFromMemory) {
                gStreamMemSector++;
            }
            return;
        }
        gStreamWaitStart = 0;
    }
    if (*gStreamHeader != 0x160 || ((gStreamHeader[1] >> 10) & 0x1F) != gStreamChannel) {
        if (gStreamFromMemory) {
            gStreamMemSector = 0;
        } else {
            // FAKE: unused read; the original reads the header here and drops the value
            *gStreamHeader;
        }
        gStreamIntrResult = 5;
        *gStreamHeader = 0;
        return;
    }
    if (gStreamSector != gStreamHeader[2] || (gStreamFrame && gStreamFrame != gStreamHeader[4])) {
        gStreamFrame = 0;
        gStreamSector = 0;
        init_ring_status(gStreamFrameIndex, gStreamWriteIndex - gStreamFrameIndex);
        gStreamWriteIndex = gStreamFrameIndex;
        *gStreamHeader = 0;
        if (gStreamFromMemory) {
            gStreamMemSector++;
        }
        gStreamIntrResult = 6;
        return;
    }
    if (gStreamHeader[2] == 0) {
        gStreamSector = 0;
        gStreamFrame = gStreamHeader[4];
        if (gStreamEndFrame && gStreamFrame >= gStreamEndFrame) {
            gStreamFrame = 0;
            gStreamSector = 0;
            init_ring_status(gStreamFrameIndex, gStreamWriteIndex - gStreamFrameIndex);
            gStreamWriteIndex = gStreamFrameIndex;
            *gStreamHeader = 0;
            gStreamWaitStart = 1;
            if (gStreamEndCallback) {
                gStreamEndCallback();
            }
            if (gStreamFromMemory) {
                gStreamMemSector++;
            }
            gStreamIntrResult = 7;
            return;
        }
        if (gStreamRingSize - gStreamWriteIndex - 1 < gStreamHeader[3]) {
            if (gStreamEndFrame == 0) {
                *gStreamHeader = 1;
                gStreamWaitStart = 1;
                if (gStreamEndCallback) {
                    gStreamEndCallback();
                }
                if (gStreamFromMemory) {
                    gStreamMemSector++;
                }
                gStreamIntrResult = 8;
                return;
            }
            if (*(s16 *)gStreamRing) {
                *gStreamHeader = 0;
                if (gStreamFromMemory) {
                    gStreamMemSector++;
                }
                gStreamIntrResult = 9;
                return;
            }
            *gStreamHeader = 1;
            gStreamWriteIndex = 0;
            dst = gStreamRing;
            src = (u32 *)gStreamHeader;
            for (i = 0; i < 8; i++) {
                *dst++ = *src++;
            }
            gStreamHeader = (volatile u16 *)gStreamRing;
        }
        gStreamFrameIndex = gStreamWriteIndex;
    }
    gStreamIntrResult = 10;
    gStreamSector++;
    gStreamData = &gStreamRing[gStreamRingSize * 8] + gStreamWriteIndex * 504;
    mode = 0x11000000;
    if (gStreamRgb24) {
        *gStCdDelayReg = 0x20943;
        *gStComDelayReg = 0x1323;
    } else {
        *gStCdDelayReg = 0x21020843;
        mode = 0x11400100;
    }
    if (gStreamHeader[3] - 1 == gStreamHeader[2]) {
        gStreamFramePending = 1;
        if (gStreamFromMemory) {
            mem2mem(gStreamData, gStreamFromMemory + (gStreamMemSector << 11) + 0x20, 0x1F8, 1);
            gStreamMemSector++;
        } else {
            dma_execute(3, gStreamData, 0, 0x1F8, mode, 1, 0);
        }
        gStreamSector = 0;
        gStreamFrame = 0;
        gStreamChannel = gStreamNextChannel;
    } else {
        if (gStreamFromMemory) {
            mem2mem(gStreamData, gStreamFromMemory + (gStreamMemSector << 11) + 0x20, 0x1F8, 0);
            gStreamMemSector++;
        } else {
            dma_execute(3, gStreamData, 0, 0x1F8, mode, 0, 0);
        }
    }
    *gStComDelayReg = 0x1325;
    *gStreamHeader = 3;
    gStreamWriteIndex++;
    if (gStreamFromMemory && gStreamFramePending) {
        data_ready_callback();
    }
}

void mem2mem(u32 *dst, u32 *src, u32 n) {
    u32 i;

    for (i = 0; i < n; i++) {
        *dst++ = *src++;
    }
}

typedef struct {
    u32 madr;
    u32 bcr;
    u32 chcr;
    u32 unkC;
} DmaChannel;
#define DMA_CHANNELS ((volatile DmaChannel *)0x1F801080)

extern u8 *gStDicrReg;
extern volatile u8 *gStCdReg0;
extern volatile u32 *gStDpcrReg;
extern char D_80088F20[];

/* wait for DMA channel ch, set its interrupt enable to irq, then start it once the CD has data */
void dma_execute(int ch, u32 addr, int blocks, int size, u32 ctrl, u8 irq, int unused) {
    volatile u32 dummy;
    volatile u32 *reg;
    int i;
    u32 n, bit;
    u8 enable;

    for (i = 0; DMA_CHANNELS[ch].chcr & 0x01000000; i++) {
        if (i == 0x10000) {
            printf(D_80088F20, DMA_CHANNELS[ch].chcr);
            break;
        }
    }
    if (irq == 1) {
        enable = gStDicrReg[2];
        enable |= 1 << ch;
        gStDicrReg[2] = enable;
        dummy = *(volatile u32 *)gStDicrReg;
    } else {
        enable = gStDicrReg[2];
        enable &= ~(1 << ch);
        gStDicrReg[2] = enable;
        dummy = *(volatile u32 *)gStDicrReg;
    }
    n = ch << 2;
    n += 3;
    bit = 1;
    bit <<= n;
    reg = (volatile u32 *)(0x1F801080 + ch * 16);
    n = *gStDpcrReg;
    n |= bit;
    *gStDpcrReg = n;
    *reg++ = addr;
    *reg++ = (blocks << 16) | size;
    while (!(*gStCdReg0 & 0x40)) {
    }
    *reg = ctrl;
    dummy = *reg;
}

extern u32 *gStreamRing;

int init_ring_status(int start, u32 n) {
    u32 i;
    u32 *p;

    for (i = 0; i < n; i++) {
        p = &gStreamRing[(i + start) * 8];
        *p = 0;
    }
}

extern u32 gStreamStartFrame;
extern u32 gStreamEndFrame;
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
extern int gStreamSkipped;
extern u32 gStreamFrame;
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
extern u32 gStreamEndFrame;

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

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_cd", _card_info);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_cd", _card_auto);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_cd", StopCARD);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_cd", StartCARD);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_cd", _card_read);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_cd", CloseEvent);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_cd", EnterCriticalSection);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_cd", close);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_cd", write);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_cd", SysDeqIntRP);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_cd", SysEnqIntRP);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_cd", EnableEvent);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_cd", delete);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_cd", format);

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

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_cd", DisableEvent);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_cd", DeliverEvent);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_cd", InitHeap);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_cd", _bu_init);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_cd", nextfile);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_cd", Exec);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_cd", OpenEvent);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_cd", read);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_cd", WaitEvent);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_cd", TestEvent);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_cd", ExitCriticalSection);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_cd", ChangeClearRCnt);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_cd", open);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_cd", firstfile);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_cd", FlushCache);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_cd", GetSp);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_cd", SetSp);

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

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_cd", PAD_dr);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_cd", PAD_init);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_cd", ChangeClearPAD);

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

typedef struct {
    u16 started;
    u16 inCallback;
    void (*func[11])();
    u16 mask;
    u16 savedMask;
    u32 savedDpcr;
    int jmpbuf[12];
    int stack[1004];
    int unk1018[20];
} IntrEnv;
extern IntrEnv gIntrState;
extern volatile u16 *gIntrMaskReg, *gIrqStatReg;
extern u16 gInCallback;
extern int gIntrTimeoutCount;
extern char gUnexpectedIntrText[], gIntrTimeoutText[];

extern int (**gCallbackFuncs)();
extern volatile u32 *gDpcrReg;
void trapIntr(void);
void memclr_80080800(u32 *p, int n);
void *startIntrVSync(void);
void *startIntrDMA(void);

void *startIntr(void) {
    if (gIntrState.started) {
        return 0;
    }
    *gIrqStatReg = *gIntrMaskReg = 0;
    *gDpcrReg = 0x33333333;
    memclr_80080800((u32 *)&gIntrState, sizeof(IntrEnv) / 4);
    if (setjmp(gIntrState.jmpbuf)) {
        trapIntr();
    }
    gIntrState.jmpbuf[1] = (int)&gIntrState.stack[1004];
    HookEntryInt(gIntrState.jmpbuf);
    gIntrState.started = 1;
    gCallbackFuncs[5] = startIntrVSync();
    gCallbackFuncs[1] = startIntrDMA();
    _96_remove(gCallbackFuncs);
    ExitCriticalSection();
    return &gIntrState;
}

void trapIntr(void) {
    int i;
    u16 stat;

    if (gIntrState.started == 0) {
        printf(gUnexpectedIntrText, *gIrqStatReg);
        ReturnFromException();
    }
    gInCallback = 1;
    while ((stat = gIntrState.mask & *gIrqStatReg & *gIntrMaskReg) != 0) {
        for (i = 0; stat && i < 11; i++, stat >>= 1) {
            if (stat & 1) {
                *gIrqStatReg = ~(1 << i);
                if (gIntrState.func[i]) {
                    gIntrState.func[i]();
                }
            }
        }
    }
    if (*gIrqStatReg & *gIntrMaskReg) {
        if (gIntrTimeoutCount++ > 0x800) {
            printf(gIntrTimeoutText, *gIrqStatReg, *gIntrMaskReg);
            gIntrTimeoutCount = 0;
            *gIrqStatReg = 0;
        }
    } else {
        gIntrTimeoutCount = 0;
    }
    gInCallback = 0;
    ReturnFromException();
}

extern IntrEnv gIntrState;
extern volatile u16 *gIntrMaskReg;

void *setIntr(int n, void (*func)()) {
    void (*old)() = gIntrState.func[n];
    int mask;

    if (func != old && gIntrState.started) {
        mask = *gIntrMaskReg;
        *gIntrMaskReg = 0;
        if (func) {
            gIntrState.func[n] = func;
            mask |= 1 << n;
            gIntrState.mask |= 1 << n;
        } else {
            gIntrState.func[n] = 0;
            mask &= ~(1 << n);
            gIntrState.mask &= ~(1 << n);
        }
        if (n == 0) {
            ChangeClearPAD(func == 0);
            ChangeClearRCnt(3, func == 0);
        }
        if (n == 4) {
            ChangeClearRCnt(0, func == 0);
        }
        if (n == 5) {
            ChangeClearRCnt(1, func == 0);
        }
        if (n == 6) {
            ChangeClearRCnt(2, func == 0);
        }
        *gIntrMaskReg = mask;
    }
    return old;
}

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
    gIntrState.savedMask = *gIntrMaskReg;
    gIntrState.savedDpcr = *gDpcrReg;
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
    *gIntrMaskReg = gIntrState.savedMask;
    *gDpcrReg = gIntrState.savedDpcr;
    ExitCriticalSection();
    return &gIntrState;
}

void memclr_80080800(u32 *p, int n) {
    while (n--) {
        *p++ = 0;
    }
}

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_cd", HookEntryInt);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_cd", ResetEntryInt);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_cd", _96_remove);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_cd", ReturnFromException);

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

extern u32 gDmaCallbacks[];
extern volatile u32 *gDicrReg, *gDmaRegs;
extern char gDmaBusErrorText[], gDmaMadrText[];

void trapIntrDMA(void) {
    int i;
    u32 stat;

    while ((stat = (*gDicrReg >> 24) & 0x7F) != 0) {
        for (i = 0; stat && i < 7; i++, stat >>= 1) {
            if (stat & 1) {
                *gDicrReg &= (1 << (i + 24)) | 0xFFFFFF;
                if (gDmaCallbacks[i]) {
                    ((void (*)())gDmaCallbacks[i])();
                }
            }
        }
    }
    if ((*gDicrReg & 0xFF000000) == 0x80000000 || (*gDicrReg & 0x8000)) {
        printf(gDmaBusErrorText, *gDicrReg);
        for (i = 0; i < 7; i++) {
            printf(gDmaMadrText, i, gDmaRegs[i * 4]);
        }
    }
}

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

extern volatile u32 *gVSyncGpuStat, *gVSyncHCount;
extern int gVSyncLastHCount, gVSyncLastCount;
extern volatile int gVSyncCount;

int VSync(int mode) {
    int stat = *gVSyncGpuStat;
    int h = (*gVSyncHCount - gVSyncLastHCount) & 0xFFFF;

    if (mode < 0) {
        return gVSyncCount;
    }
    if (mode == 1) {
        return h;
    }
    v_wait(mode > 0 ? gVSyncLastCount + (mode - 1) : gVSyncLastCount, mode > 0 ? mode - 1 : 0);
    stat = *gVSyncGpuStat;
    v_wait(gVSyncCount + 1, 1);
    if (stat & 0x80000) {
        while (((stat ^ *gVSyncGpuStat) & 0x80000000) == 0) {
        }
    }
    gVSyncLastCount = gVSyncCount;
    gVSyncLastHCount = *gVSyncHCount;
    return h;
}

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

extern GpuEnv gGpuEnv;
extern int (*gGpuPrintf)(char *fmt, ...);
extern u32 (**gGpuFuncs)();
extern u32 gGpuFuncTable[];
extern int gGpuWidths[], gGpuHeights[];
extern char gResetGraphInfoText[], gResetGraphText[];

int ResetGraph(int mode) {
    switch (mode & 7) {
    case 0:
    case 3:
        printf(gResetGraphInfoText, gGpuFuncTable, &gGpuEnv);
        memset_80083B40((u8 *)&gGpuEnv, 0, sizeof(GpuEnv));
        ResetCallback();
        GPU_cw((u32)gGpuFuncs & 0xFFFFFF);
        gGpuEnv.type = _reset((mode & 7) != 0);
        gGpuEnv.queue = 1;
        gGpuEnv.w = gGpuWidths[gGpuEnv.type];
        gGpuEnv.h = gGpuHeights[gGpuEnv.type];
        memset_80083B40((u8 *)&gGpuEnv.draw, -1, sizeof(DRAWENV));
        memset_80083B40((u8 *)&gGpuEnv.disp, -1, sizeof(DISPENV));
        return gGpuEnv.type;
    default:
        if (gGpuEnv.debug >= 2) {
            (*gGpuPrintf)(gResetGraphText, mode);
        }
        return gGpuFuncs[13](1);
    }
}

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

extern char gBadRectText[], gRectText[], gRectNameText[];

void checkRECT(char *name, RECT *rect) {
    switch (gGpuEnv.debug) {
    case 1:
        if (rect->w > gGpuEnv.w || rect->w + rect->x > gGpuEnv.w || rect->y > gGpuEnv.h ||
            rect->y + rect->h > gGpuEnv.h || rect->w <= 0 || rect->x < 0 || rect->y < 0 || rect->h <= 0) {
            (*gGpuPrintf)(gBadRectText, name);
            (*gGpuPrintf)(gRectText, rect->x, rect->y, rect->w, rect->h);
        }
        break;
    case 2:
        (*gGpuPrintf)(gRectNameText, name);
        (*gGpuPrintf)(gRectText, rect->x, rect->y, rect->w, rect->h);
        break;
    }
}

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

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_cd", gCdSyncName);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_cd", gCdReadyName);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_cd", gCdComText);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_cd", gCdNoParamText);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_cd", gCdCwName);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_cd", D_80088E70);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_cd", gCdInitText);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_cd", gCdInitAddrText);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_cd", gCdDataSyncName);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_cd", D_80088EC8);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_cd", D_80088EE0);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_cd", D_80088EF0);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_cd", D_80088F0C);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_cd", D_80088F20);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_cd", D_80088F38);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_cd", gUnexpectedIntrText);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_cd", gIntrTimeoutText);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_cd", gDmaBusErrorText);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_cd", gDmaMadrText);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_cd", D_80088FD0);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_cd", D_80088FE0);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_cd", gResetGraphInfoText);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_cd", gResetGraphText);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_cd", gGraphReverseText);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_cd", gGraphDebugText);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_cd", gGraphQueueText);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_cd", gDrawSyncCallbackText);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_cd", gDispMaskText);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_cd", gDrawSyncText);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_cd", gBadRectText);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_cd", gRectText);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_cd", gRectNameText);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_cd", gClearImageText);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_cd", gLoadImageText);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_cd", gStoreImageText);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_cd", gMoveImageText);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_cd", gClearOTagText);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_cd", gClearOTagRText);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_cd", gDrawOTagText);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_cd", gPutDrawEnvText);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_cd", gDrawOTagEnvText);
