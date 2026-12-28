#include "common.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "psyq/stdarg.h"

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

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", D_8007BB18);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", D_8007BB20);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", D_8007BB2C);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", D_8007BB38);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", D_8007BB44);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", D_8007BB50);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", D_8007BB5C);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", D_8007BB68);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", D_8007BB74);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", D_8007BB78);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", D_8007BB84);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", D_8007BB94);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", D_8007BBA0);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", D_8007BBA8);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", D_8007BBB4);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", D_8007BBC0);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", D_8007BBC8);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", D_8007BBD4);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", D_8007BBE0);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", D_8007BBEC);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", D_8007BBF8);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", D_8007BC00);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", D_8007BC0C);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", D_8007BC14);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", D_8007BC1C);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", D_8007BC28);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", D_8007BC30);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", D_8007BC3C);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", D_8007BC48);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", D_8007BC54);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", gCdTimeoutText);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", gCdTimeoutInfoText);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", gCdDiskErrorText);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", gCdDiskErrorInfoText);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", gCdUnknownIntrText);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", gCdUnknownIntrInfoText);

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

extern CdlFILE gCdFileCache[];
extern int gLibCdDebug, gLibCdShellOpens, gCdCachedMedia;
extern char gCdPathLevelText[], gCdDirNotFoundText[], gCdDirDiskErrorText[], gCdSearchFileText[], gCdFileFoundText[],
    gCdFileNotFoundText[];

CdlFILE *CdSearchFile(CdlFILE *fp, char *name) {
    char dir[32];
    int i, parent;
    char *path, *d;

    if (gCdCachedMedia != gLibCdShellOpens) {
        if (CD_newmedia() == 0) {

            return 0;
        }
        gCdCachedMedia = gLibCdShellOpens;
    }
    if (name[0] != '\\') {
        return 0;
    }
    dir[0] = 0;
    parent = 1;
    path = name;
    for (i = 0; i < 8; i++) {
        d = dir;
        while (*path != '\\' && *path) {
            *d++ = *path++;
        }
        if (*path == 0) {
            break;
        }
        path++;
        *d = 0;
        parent = CD_searchdir(parent, dir);
        if (parent == -1) {
            dir[0] = 0;
            break;
        }
    }
    if (i >= 8) {
        if (gLibCdDebug > 0) {
            printf(gCdPathLevelText, name, i);
        }
        return 0;
    }
    if (dir[0] == 0) {
        if (gLibCdDebug > 0) {
            printf(gCdDirNotFoundText, name);
        }
        return 0;
    }
    *d = 0;
    if (CD_cachefile(parent) == 0) {

        if (gLibCdDebug > 0) {
            printf(gCdDirDiskErrorText);
        }
        return 0;
    }
    if (gLibCdDebug >= 2) {
        printf(gCdSearchFileText, dir);
    }
    for (i = 0; i < 64; i++) {
        if (gCdFileCache[i].name[0] == 0) {
            break;
        }
        if (_cmp(gCdFileCache[i].name, dir)) {
            if (gLibCdDebug >= 2) {
                printf(gCdFileFoundText, dir);
            }
            *fp = gCdFileCache[i];
            return &gCdFileCache[i];
        }
    }
    if (gLibCdDebug > 0) {
        printf(gCdFileNotFoundText, dir);
    }
    return 0;
}

int _cmp(char *a, char *b) {
    return strncmp(a, b, 12) == 0;
}

/* 32-bit value at any address */
typedef struct {
    u8 bytes[4];
} Unaligned32;
typedef struct {
    int id, parent, loc;
    char name[32];
} CdPathEntry;
extern CdPathEntry gCdPathTable[];
extern u8 gCdBuffer[];
extern int gLibCdDebug, gCdCachedDir;
extern char gCdPvdDiskErrorText[], gCdVolumeId[], gCdPvdFormatText[], gCdPathDiskErrorText[], gCdNewMediaText[],
    gCdPathEntryText[], gCdPathCountText[];

int CD_newmedia(void) {
    int i, pos;
    u8 *p;

    if (cd_read(1, 16, gCdBuffer) != 1) {
        if (gLibCdDebug > 0) {
            printf(gCdPvdDiskErrorText);
        }
        return 0;
    }
    if (strncmp(&gCdBuffer[1], gCdVolumeId, 5)) {
        if (gLibCdDebug > 0) {
            printf(gCdPvdFormatText);
        }
        return 0;
    }
    *(Unaligned32 *)&pos = *(Unaligned32 *)&gCdBuffer[0x8C];
    if (cd_read(1, pos, gCdBuffer) != 1) {
        if (gLibCdDebug > 0) {
            printf(gCdPathDiskErrorText, pos);
        }
        return 0;
    }
    if (gLibCdDebug >= 2) {
        printf(gCdNewMediaText);
    }
    p = gCdBuffer;
    for (i = 0; p < &gCdBuffer[0x800];) {
        if (*p == 0) {
            break;
        }
        *(Unaligned32 *)&gCdPathTable[i].loc = *(Unaligned32 *)&p[2];
        gCdPathTable[i].parent = p[6];
        gCdPathTable[i].id = i + 1;
        memcpy_800745F8(gCdPathTable[i].name, p + 8, *p);
        gCdPathTable[i].name[*p] = 0;
        p += 8 + *p + *p % 2;
        if (gLibCdDebug >= 2) {
            printf(gCdPathEntryText, gCdPathTable[i].loc, gCdPathTable[i].id, gCdPathTable[i].parent,
                   gCdPathTable[i].name);
        }
        if (++i >= 128) {
            break;
        }
    }
    if (i < 128) {
        gCdPathTable[i].parent = 0;
    }
    gCdCachedDir = 0;
    if (gLibCdDebug >= 2) {
        printf(gCdPathCountText, i);
    }
    return 1;
}

extern CdPathEntry gCdPathTable[];

int CD_searchdir(int parent, char *name) {
    int i;

    for (i = 0; i < 128; i++) {
        if (gCdPathTable[i].parent == 0) {
            return -1;
        }
        if (gCdPathTable[i].parent == parent && strcmp(name, gCdPathTable[i].name) == 0) {
            return i + 1;
        }
    }
    return -1;
}

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", gCdSyncName);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", gCdReadyName);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", gCdComText);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", gCdNoParamText);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", gCdCwName);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", D_8007BD18);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", gCdInitText);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", gCdInitAddrText);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", gCdDataSyncName);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", gCdPathLevelText);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", gCdDirNotFoundText);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", gCdDirDiskErrorText);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", gCdSearchFileText);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", gCdFileFoundText);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", gCdFileNotFoundText);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", gCdPvdDiskErrorText);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", gCdVolumeId);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", gCdPvdFormatText);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", gCdPathDiskErrorText);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", gCdNewMediaText);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", gCdPathEntryText);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", gCdPathCountText);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", gCdCacheDiskErrorText);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", gCdCacheFileText);

extern CdPathEntry gCdPathTable[];
extern CdlFILE gCdFileCache[];
extern u8 gCdBuffer[];
extern int gLibCdDebug, gCdCachedDir;
extern char gCdCacheDiskErrorText[], gCdCacheFileText[], gCdFileEntryText[], gCdFileCountText[];

/* copied inline, not a call */
#define strcpy __builtin_strcpy

int CD_cachefile(int dir) {
    int i, pos;
    u8 *p;

    if (dir == gCdCachedDir) {
        return 1;
    }
    if (cd_read(1, (gCdPathTable + dir - 1)->loc, gCdBuffer) != 1) {
        if (gLibCdDebug > 0) {
            printf(gCdCacheDiskErrorText);
        }
        return -1;
    }
    if (gLibCdDebug >= 2) {
        printf(gCdCacheFileText);
    }
    p = gCdBuffer;
    for (i = 0; p < &gCdBuffer[0x800];) {
        if (*p == 0) {
            break;
        }
        *(Unaligned32 *)&pos = *(Unaligned32 *)&p[2];
        CdIntToPos(pos, &gCdFileCache[i].pos);
        *(Unaligned32 *)&gCdFileCache[i].size = *(Unaligned32 *)&p[10];
        switch (i) {
        case 0:
            strcpy(gCdFileCache[0].name, ".");
            break;
        case 1:
            strcpy(gCdFileCache[1].name, "..");
            break;
        default:
            memcpy_800745F8(gCdFileCache[i].name, p + 33, p[32]);
            gCdFileCache[i].name[p[32]] = 0;
            break;
        }
        if (gLibCdDebug >= 2) {
            printf(gCdFileEntryText, gCdFileCache[i].pos.minute, gCdFileCache[i].pos.second, gCdFileCache[i].pos.sector,
                   gCdFileCache[i].size, gCdFileCache[i].name);
        }
        p += *p;
        if (++i >= 64) {
            break;
        }
    }
    gCdCachedDir = dir;
    if (i < 64) {
        gCdFileCache[i].name[0] = 0;
    }
    if (gLibCdDebug >= 2) {
        printf(gCdFileCountText, i);
    }
    return 1;
}
#undef strcpy

int cd_read(int sectors, int pos, u32 *buf) {
    CdlLOC loc;

    CdIntToPos(pos, &loc);
    CdControl(2, (u8 *)&loc, 0);
    CdRead(sectors, buf, 0x80);
    return CdReadSync(0, 0) == 0;
}

void memcpy_800745F8(u8 *dst, u8 *src, int n) {
    while (n--) {
        *dst++ = *src++;
    }
}

INCLUDE_ASM("asm/dh1/nonmatchings/psyq_cd", strcmp);

INCLUDE_ASM("asm/dh1/nonmatchings/psyq_cd", strncmp);

/* CdRead state at 0x800A295C */
typedef struct {
    int sectors;
    u32 *buf;
    u32 *cur;
    int mode;
    int size;
    int remain;
    int last;
    int start;
    int pos;
    void (*syncCallback)();
    void (*readyCallback)();
} CdReadState;
extern volatile CdReadState gCdReadState;
extern char gCdSectorErrorText[];
extern void (*gCdReadCallback)();

void cb_read(u8 intr, u8 *result) {
    CdlLOC loc[4];

    if (intr == 1) {
        if (gCdReadState.remain > 0) {
            if (gCdReadState.size == 0x200) {
                CdGetSector(loc, 3);
                if (CdPosToInt(loc) != gCdReadState.pos) {
                    puts(gCdSectorErrorText);
                    gCdReadState.remain = -1;
                }
            }
            CdGetSector(gCdReadState.cur, gCdReadState.size);
            gCdReadState.cur += gCdReadState.size;
            gCdReadState.remain--;
            gCdReadState.pos++;
        }
    } else {
        gCdReadState.remain = -1;
    }
    gCdReadState.last = VSync(-1);
    if (gCdReadState.remain < 0) {
        cd_read_retry(1);
    }
    if (VSync(-1) > gCdReadState.start + 1200) {
        gCdReadState.remain = -1;
    }
    if (gCdReadState.remain == 0 || VSync(-1) > gCdReadState.start + 1200) {
        CdSyncCallback(gCdReadState.syncCallback);
        CdReadyCallback(gCdReadState.readyCallback);
        CdControl(9, 0, 0);
        if (gCdReadCallback) {
            gCdReadCallback(gCdReadState.remain == 0 ? 2 : 5, result);
        }
    }
}

extern volatile CdReadState gCdReadState;
extern char gCdShellOpenText[], gCdRetryText[];
void cb_read();

int cd_read_retry(int retry) {
    u8 mode;
    u8 param[4];

    CdSyncCallback(0);
    CdReadyCallback(0);
    if (CdStatus() & 0x10) {
        if ((VSync(-1) & 0x3F) == 0) {
            puts(gCdShellOpenText);
        }
        CdControlF(1, 0);
        gCdReadState.start = VSync(-1);
        gCdReadState.remain = -1;
        return gCdReadState.remain;
    }
    if (retry) {
        puts(gCdRetryText);
        CdControl(9, 0, 0);
        if (CdControl(2, CdLastPos(), 0) == 0) {
            return gCdReadState.remain = -1;
        }
    }
    CdFlush();
    param[0] = mode = gCdReadState.mode;
    if (mode != CdMode() || retry) {
        if (CdControl(0xE, param, 0) == 0) {
            gCdReadState.remain = -1;
            return gCdReadState.remain;
        }
    }
    gCdReadState.pos = CdPosToInt(CdLastPos());
    CdReadyCallback(cb_read);
    gCdReadState.cur = gCdReadState.buf;
    CdControlF(6, 0);
    gCdReadState.remain = gCdReadState.sectors;
    gCdReadState.last = VSync(-1);
    return gCdReadState.remain;
}

extern volatile CdReadState gCdReadState;

int CdRead(int sectors, u32 *buf, int mode) {
    gCdReadState.mode = mode;
    switch (gCdReadState.mode & 0x30) {
    case 0:
        gCdReadState.size = 0x200;
        break;
    case 0x20:
        gCdReadState.size = 0x249;
        break;
    default:
        gCdReadState.size = 0x246;
        break;
    }
    gCdReadState.mode |= 0x20;
    gCdReadState.buf = buf;
    gCdReadState.sectors = sectors;
    gCdReadState.syncCallback = CdSyncCallback(0);
    gCdReadState.readyCallback = CdReadyCallback(0);
    gCdReadState.start = VSync(-1);
    if (CdStatus() & 0xE0) {
        CdControlB(9, 0, 0);
    }
    return cd_read_retry(0) > 0;
}

extern volatile CdReadState gCdReadState;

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

extern void (*gCdReadCallback)();

void *CdReadCallback(void (*func)()) {
    void (*old)() = gCdReadCallback;

    gCdReadCallback = func;
    return old;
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

extern volatile u8 *D_80090E90, *D_80090E9C;

void StUnSetRing(void) {
    EnterCriticalSection();
    CdDataCallback(0);
    CdReadyCallback(0);
    *D_80090E90 = 0;
    *D_80090E9C = 0;
    ExitCriticalSection();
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

extern int gStreamFromMemory, gStreamRgb24, gStreamChannel, gStreamNextChannel;
extern u32 gStreamFrame;
extern void *gStreamReadyCallback;
extern void (*gStreamEndCallback)();
extern s16 gStreamSector;

void StSetStream(int mode, int start, int end, void (*func1)(), void (*func2)()) {
    StSetMask(1, start, end);
    gStreamFromMemory = 0;
    gStreamReadyCallback = func1;
    gStreamRgb24 = mode & 1;
    gStreamChannel = 0;
    gStreamNextChannel = 0;
    gStreamSector = 0;
    gStreamFrame = 0;
    gStreamEndCallback = func2;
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

extern u32 *gStreamRing;

int init_ring_status(int start, u32 n) {
    u32 i;
    u32 *p;

    for (i = 0; i < n; i++) {
        p = &gStreamRing[(i + start) * 8];
        *p = 0;
    }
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

extern s32 gStreamWaitStart;
extern u32 gStreamStartFrame;
extern u32 gStreamEndFrame;

void StSetMask(s32 mask, s32 start, s32 end) {
    gStreamWaitStart = mask;
    gStreamStartFrame = start;
    gStreamEndFrame = end;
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
extern char D_8007BFA0[];

/* wait for DMA channel ch, set its interrupt enable to irq, then start it once the CD has data */
void dma_execute(int ch, u32 addr, int blocks, int size, u32 ctrl, u8 irq, int unused) {
    volatile u32 dummy;
    volatile u32 *reg;
    int i;
    u32 n, bit;
    u8 enable;

    for (i = 0; DMA_CHANNELS[ch].chcr & 0x01000000; i++) {
        if (i == 0x10000) {
            printf(D_8007BFA0, DMA_CHANNELS[ch].chcr);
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

extern u16 gSpuCentreNotes[];
extern u32 gSpuReverbAreaAddrs[];
extern int gSpuReverbOn, gSpuReverbAreaOn, gSpuReverbDelay, gSpuReverbFeedback, gSpuReverbAreaAddr;
extern volatile int gSpuReverbMode;
extern volatile u16 gSpuReverbDepthLeft, gSpuReverbDepthRight;
extern int gSpuTransferMode, gSpuTransMode;
extern u32 gSpuKeyStat;
void SpuStart(void);
void _spu_FsetRXX(int index, u32 value, int mode);

void _SpuInit(int hot) {
    int i;

    ResetCallback();
    _spu_init(hot);
    if (hot == 0) {
        for (i = 0; i < 24; i++) {
            gSpuCentreNotes[i] = 0xC000;
        }
    }
    SpuStart();
    gSpuReverbOn = 0;
    gSpuReverbAreaOn = 0;
    gSpuReverbMode = 0;
    gSpuReverbDepthLeft = 0;
    gSpuReverbDepthRight = 0;
    gSpuReverbDelay = 0;
    gSpuReverbFeedback = 0;
    gSpuReverbAreaAddr = gSpuReverbAreaAddrs[0];
    _spu_FsetRXX(0xD1, gSpuReverbAreaAddr, 0);
    gSpuTransferMode = 0;
    gSpuTransMode = 0;
    gSpuKeyStat = 0;
}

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

static __inline__ void spu_delay(void) {
    volatile int i, n = 13;

    for (i = 0; i < 240; i++) {
        n *= 3;
    }
}

extern volatile u32 *gSpuDpcrReg;
extern int gSpuTransMode, D_800913D8, gSpuWaitCount, gSpuAddrMode, gSpuAddrShift, gSpuAddrUnit, gSpuAddrMask;
extern volatile int gSpuTransferCallback, D_800913F4;
extern int gSpuTransferDone;
extern volatile u16 *gSpuRegs;
extern u16 gSpuTransferAddr;
extern u16 gSpuStartBlock[];
extern char gSpuTimeoutText[], gSpuWaitResetText[];

int _spu_init(int hot) {
    int i;

    *gSpuDpcrReg |= 0xB0000;
    gSpuRegs[0xC0] = 0;
    gSpuRegs[0xC1] = 0;
    gSpuRegs[0xD5] = 0;
    gSpuTransMode = 0;
    D_800913D8 = 0;
    gSpuTransferAddr = 0;
    spu_delay();
    gSpuRegs[0xC0] = 0;
    gSpuRegs[0xC1] = 0;
    gSpuWaitCount = 0;
    while (gSpuRegs[0xD7] & 0x7FF) {
        if (++gSpuWaitCount > 5000) {
            printf(gSpuTimeoutText, gSpuWaitResetText);
            break;
        }
    }
    gSpuAddrMode = 2;
    gSpuAddrShift = 3;
    gSpuAddrUnit = 8;
    gSpuAddrMask = 7;
    gSpuRegs[0xD6] = 4;
    gSpuRegs[0xC2] = 0;
    gSpuRegs[0xC3] = 0;
    gSpuRegs[0xC6] = 0xFFFF;
    gSpuRegs[0xC7] = 0xFFFF;
    gSpuRegs[0xCC] = 0;
    gSpuRegs[0xCD] = 0;
    if (hot == 0) {
        gSpuRegs[0xC8] = 0;
        gSpuRegs[0xC9] = 0;
        gSpuRegs[0xCA] = 0;
        gSpuRegs[0xCB] = 0;
        gSpuRegs[0xD8] = 0;
        gSpuRegs[0xD9] = 0;
        gSpuRegs[0xDA] = 0;
        gSpuRegs[0xDB] = 0;
        gSpuTransferAddr = 0x200;
        _spu_writeByIO(gSpuStartBlock, 16);
        for (i = 0; i < 24; i++) {
            gSpuRegs[i * 8 + 0] = 0;
            gSpuRegs[i * 8 + 1] = 0;
            gSpuRegs[i * 8 + 2] = 0x3FFF;
            gSpuRegs[i * 8 + 3] = 0x200;
            gSpuRegs[i * 8 + 4] = 0;
            gSpuRegs[i * 8 + 5] = 0;
        }
        gSpuRegs[0xC4] |= 0xFFFF;
        gSpuRegs[0xC5] |= 0xFF;
        spu_delay();
        spu_delay();
        spu_delay();
        spu_delay();
        gSpuRegs[0xC6] |= 0xFFFF;
        gSpuRegs[0xC7] |= 0xFF;
        spu_delay();
        spu_delay();
        spu_delay();
        spu_delay();
    }
    gSpuTransferDone = 1;
    gSpuRegs[0xD5] = 0xC000;
    gSpuTransferCallback = 0;
    D_800913F4 = 0;
    return 0;
}

extern volatile u16 *gSpuRegs;
extern u16 gSpuTransferAddr;
extern int gSpuWaitCount;
extern char gSpuTimeoutText[], gSpuWaitReadyText[], gSpuWaitDoneText[];

void _spu_writeByIO(void *addr, u32 size) {
    u16 *p = addr;
    u16 stat = gSpuRegs[0xD7] & 0x7FF;
    u16 c;
    int i, n;

    gSpuRegs[0xD3] = gSpuTransferAddr;
    spu_delay();
    while (size) {
        n = size > 64 ? 64 : size;
        for (i = 0; i < n; i += 2) {
            gSpuRegs[0xD4] = *p++;
        }
        c = gSpuRegs[0xD5];
        c &= ~0x30;
        c |= 0x10;
        gSpuRegs[0xD5] = c;
        spu_delay();
        gSpuWaitCount = 0;
        while (gSpuRegs[0xD7] & 0x400) {
            if (++gSpuWaitCount > 5000) {
                printf(gSpuTimeoutText, gSpuWaitReadyText);
                break;
            }
        }
        spu_delay();
        spu_delay();
        size -= n;
    }
    c = gSpuRegs[0xD5];
    c &= ~0x30;
    gSpuRegs[0xD5] = c;
    gSpuWaitCount = 0;
    while ((gSpuRegs[0xD7] & 0x7FF) != stat) {
        if (++gSpuWaitCount > 5000) {
            printf(gSpuTimeoutText, gSpuWaitDoneText);
            break;
        }
    }
}

#define SPU_DELAY(i, n)           \
    n = 13;                       \
    for (i = 0; i < 240; i++) {   \
        n *= 3;                   \
    }

extern volatile u16 *gSpuRegs;
extern int gSpuDmaRead;
extern volatile int gSpuTransferCallback;

void _spu_FiDMA(void) {
    volatile int i, n;
    int c;

    if (gSpuDmaRead == 0) {
        SPU_DELAY(i, n);
        SPU_DELAY(i, n);
        SPU_DELAY(i, n);
    }
    gSpuRegs[0xD5] &= ~0x30;
    c = 0;
    while (gSpuRegs[0xD5] & 0x30) {
        if (++c > 0xF00) {
            break;
        }
    }
    if (gSpuTransferCallback) {
        ((void (*)())gSpuTransferCallback)();
    } else {
        DeliverEvent(0xF0000009, 0x20);
    }
}

extern volatile u16 *gSpuRegs;
extern int gSpuDmaRead;
extern volatile u32 *gSpuDelayReg, *gSpuDmaAddr, *gSpuDmaCount, *gSpuDmaCtrl;

void _spu_r_(u32 addr, u16 start, int size) {
    volatile int i, n;

    gSpuRegs[0xD3] = start;
    SPU_DELAY(i, n);
    SPU_DELAY(i, n);
    gSpuRegs[0xD5] |= 0x30;
    SPU_DELAY(i, n);
    SPU_DELAY(i, n);
    *gSpuDelayReg = (*gSpuDelayReg & 0xF0FFFFFF) | 0x22000000;
    *gSpuDmaAddr = addr;
    *gSpuDmaCount = (size << 16) | 0x10;
    gSpuDmaRead = 1;
    *gSpuDmaCtrl = 0x01000200;
}

extern volatile u16 *gSpuRegs;
extern int gSpuAddrShift, gSpuDmaRead;
extern u16 gSpuTransferAddr;
extern volatile u32 *gSpuDelayReg, *gSpuDmaAddr, *gSpuDmaCount, *gSpuDmaCtrl;
extern u32 gSpuDmaSource, gSpuDmaBlocks;

/* op 2: set the transfer address, 1: prepare a write, 0: prepare a read, 3: start the DMA (address, size) */
int _spu_t(int op, ...) {
    va_list ap;
    int i;
    u16 c;
    u32 n, ctrl;

    va_start(ap, op);
    switch (op) {
    case 2:
        n = va_next(ap, u32);
        gSpuRegs[0xD3] = gSpuTransferAddr = n >> gSpuAddrShift;
        break;
    case 1:
        gSpuDmaRead = 0;
        i = 0;
        while (gSpuRegs[0xD3] != gSpuTransferAddr) {
            if (++i > 0xF00) {
                return -2;
            }
        }
        c = gSpuRegs[0xD5];
        c &= ~0x30;
        c |= 0x20;
        gSpuRegs[0xD5] = c;
        break;
    case 0:
        gSpuDmaRead = 1;
        i = 0;
        while (gSpuRegs[0xD3] != gSpuTransferAddr) {
            if (++i > 0xF00) {
                return -2;
            }
        }
        c = gSpuRegs[0xD5];
        c |= 0x30;
        gSpuRegs[0xD5] = c;
        break;
    case 3:
        c = gSpuDmaRead == 1 ? 0x30 : 0x20;
        i = 0;
        while ((gSpuRegs[0xD5] & 0x30) != c) {
            if (++i > 0xF00) {
                return -2;
            }
        }
        if (gSpuDmaRead == 1) {
            *gSpuDelayReg = (*gSpuDelayReg & 0xF0FFFFFF) | 0x22000000;
        } else {
            *gSpuDelayReg = (*gSpuDelayReg & 0xF0FFFFFF) | 0x20000000;
        }
        n = va_next(ap, u32);
        gSpuDmaSource = n;
        n = va_next(ap, u32);
        gSpuDmaBlocks = n / 64 + (n % 64 > 0);
        *gSpuDmaAddr = gSpuDmaSource;
        *gSpuDmaCount = (gSpuDmaBlocks << 16) | 0x10;
        ctrl = 0x01000201;
        if (gSpuDmaRead == 1) {
            ctrl = 0x01000200;
        }
        *gSpuDmaCtrl = ctrl;
        break;
    }
    return 0;
}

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

extern int gSpuAddrMode, gSpuAddrUnit, gSpuAddrMask, gSpuAddrShift;
extern volatile u16 *gSpuRegs;

int _spu_FsetRXXa(int index, u32 addr) {
    u32 v;

    if (gSpuAddrMode && addr % gSpuAddrUnit) {
        addr += gSpuAddrUnit;
        addr &= ~gSpuAddrMask;
    }
    v = addr >> gSpuAddrShift;
    switch (index) {
    case -1:
        return v & 0xFFFF;
    case -2:
        return addr;
    default:
        gSpuRegs[index] = v;
        return addr;
    }
}

extern volatile u16 *gSpuRegs;
extern int gSpuAddrShift;

int _spu_FgetRXXa(int index, int mode) {
    u16 v = gSpuRegs[index];

    if (mode == -1) {
        return v;
    }
    return v << gSpuAddrShift;
}

void *_SpuDataCallback(void (*func)()) {
    return (void *)DMACallback(4, func);
}

void SsUtReverbOff(void) {
    _SpuInit(0);
}

extern volatile int gSpuTransferCallback, D_800913F4;
extern int gSpuStarted;
extern int gSpuEvDma;

void SpuQuit(void) {
    if (gSpuStarted == 1) {
        gSpuStarted = 0;
        EnterCriticalSection();
        gSpuTransferCallback = 0;
        D_800913F4 = 0;
        _SpuDataCallback(0);
        CloseEvent(gSpuEvDma);
        DisableEvent(gSpuEvDma);
        ExitCriticalSection();
    }
}

INCLUDE_ASM("asm/dh1/nonmatchings/psyq_cd", DisableEvent);

/* One block of the SPU RAM allocation table set up by SpuInitMalloc. The top
 * bits of addr flag the entry: 0x80000000 free, 0x40000000 end of table. */
typedef struct {
    u32 addr;
    u32 size;
} SpuMallocRec;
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

extern SpuMallocRec *gSpuMemList;
extern int gSpuReverbAreaOn, gSpuReverbAreaAddr, gSpuAddrShift, gSpuAddrMask, gSpuMallocMax, gSpuMallocUsed;
void _spu_gcSPU(void);

int SpuMalloc(int size) {
    int i = 0;
    int k = -1;
    int reserved, n, last;
    u32 addr, rest, oldAddr, oldSize;

    if (!gSpuReverbAreaOn) {
        reserved = 0;
    } else {
        reserved = (0x10000 - gSpuReverbAreaAddr) << gSpuAddrShift;
    }
    size = (size & ~gSpuAddrMask) ? size + gSpuAddrMask : size;
    size >>= gSpuAddrShift;
    size <<= gSpuAddrShift;
    if (gSpuMemList[0].addr & 0x40000000) {
        k = 0;
    } else {
        _spu_gcSPU();
        for (; i < gSpuMallocMax; i++) {
            if ((gSpuMemList[i].addr & 0x40000000) || ((gSpuMemList[i].addr & 0x80000000) && gSpuMemList[i].size >= size)) {
                k = i;
                break;
            }
        }
    }
    if (k == -1) {
        return -1;
    }
    if (gSpuMemList[k].addr & 0x40000000) {
        if (k >= gSpuMallocMax) {
            return -1;
        }
        if (gSpuMemList[k].size - reserved < size) {
            return -1;
        }
        n = k + 1;
        gSpuMallocUsed = n;
        gSpuMemList[n].addr = ((gSpuMemList[k].addr & 0x0FFFFFFF) + size) | 0x40000000;
        gSpuMemList[n].size = gSpuMemList[k].size - size;
        gSpuMemList[k].size = size;
        gSpuMemList[k].addr &= 0x0FFFFFFF;
        _spu_gcSPU();
        return gSpuMemList[k].addr;
    }
    if (size < gSpuMemList[k].size && gSpuMallocUsed < gSpuMallocMax) {
        addr = gSpuMemList[k].addr + size;
        rest = gSpuMemList[k].size - size;
        last = gSpuMallocUsed;
        oldAddr = gSpuMemList[last].addr;
        oldSize = gSpuMemList[last].size;
        gSpuMemList[last].addr = addr | 0x80000000;
        gSpuMemList[last].size = rest;
        gSpuMallocUsed = last + 1;
        gSpuMemList[last + 1].addr = oldAddr;
        gSpuMemList[last + 1].size = oldSize;
    }
    gSpuMemList[k].size = size;
    gSpuMemList[k].addr &= 0x0FFFFFFF;
    _spu_gcSPU();
    return gSpuMemList[k].addr;
}

extern SpuMallocRec *gSpuMemList;
extern int gSpuMallocUsed;

void _spu_gcSPU(void) {
    int i, j;
    u32 addr, size;

    i = 0;
    while (i <= gSpuMallocUsed) {
        if (gSpuMemList[i].addr & 0x80000000) {
            j = i + 1;
            while (1) {
                if (gSpuMemList[j].addr != 0x2FFFFFFF) {
                    break;
                }
                j++;
            }
            if ((gSpuMemList[j].addr & 0x80000000) &&
                (gSpuMemList[j].addr & 0x0FFFFFFF) == (gSpuMemList[i].addr & 0x0FFFFFFF) + gSpuMemList[i].size) {
                gSpuMemList[j].addr = 0x2FFFFFFF;
                gSpuMemList[i].size += gSpuMemList[j].size;
                continue;
            }
        }
        i++;
    }
    for (i = 0; i <= gSpuMallocUsed; i++) {
        if (gSpuMemList[i].size == 0) {
            gSpuMemList[i].addr = 0x2FFFFFFF;
        }
    }
    for (i = 0; i <= gSpuMallocUsed; i++) {
        if (gSpuMemList[i].addr & 0x40000000) {
            break;
        }
        for (j = i + 1; j <= gSpuMallocUsed; j++) {
            if (gSpuMemList[j].addr & 0x40000000) {
                break;
            }
            if ((gSpuMemList[j].addr & 0x0FFFFFFF) < (gSpuMemList[i].addr & 0x0FFFFFFF)) {
                addr = gSpuMemList[i].addr;
                size = gSpuMemList[i].size;
                gSpuMemList[i].addr = gSpuMemList[j].addr;
                gSpuMemList[i].size = gSpuMemList[j].size;
                gSpuMemList[j].addr = addr;
                gSpuMemList[j].size = size;
            }
        }
    }
    for (i = 0; i <= gSpuMallocUsed; i++) {
        if (gSpuMemList[i].addr & 0x40000000) {
            break;
        }
        if (gSpuMemList[i].addr == 0x2FFFFFFF) {
            gSpuMemList[i].addr = gSpuMemList[gSpuMallocUsed].addr;
            gSpuMemList[i].size = gSpuMemList[gSpuMallocUsed].size;
            gSpuMallocUsed = i;
            break;
        }
    }
    for (i = gSpuMallocUsed - 1; i >= 0; i--) {
        if (!(gSpuMemList[i].addr & 0x80000000)) {
            break;
        }
        gSpuMemList[i].addr = (gSpuMemList[i].addr & 0x0FFFFFFF) | 0x40000000;
        gSpuMemList[i].size += gSpuMemList[gSpuMallocUsed].size;
        gSpuMallocUsed = i;
    }
}

extern int gSpuMallocMax;
extern SpuMallocRec *gSpuMemList;
void _spu_gcSPU(void);

void SpuFree(u32 addr) {
    int i;

    for (i = 0; i < gSpuMallocMax; i++) {
        if (gSpuMemList[i].addr & 0x40000000) {
            break;
        }
        if (gSpuMemList[i].addr == addr) {
            gSpuMemList[i].addr = addr | 0x80000000;
            break;
        }
    }
    _spu_gcSPU();
}

extern int gSpuReverbOn, gSpuReverbAreaOn, gSpuReverbAreaAddr;
extern volatile u16 *gSpuRegs;

int SpuSetReverb(int on) {
    u16 c;

    switch (on) {
    case 0:
        gSpuReverbOn = 0;
        c = gSpuRegs[0xD5];
        c &= ~0x80;
        gSpuRegs[0xD5] = c;
        break;
    case 1:
        if (gSpuReverbAreaOn != on && _SpuIsInAllocateArea_(gSpuReverbAreaAddr)) {
            gSpuReverbOn = 0;
            c = gSpuRegs[0xD5];
            c &= ~0x80;
            gSpuRegs[0xD5] = c;
        } else {
            gSpuReverbOn = on;
            c = gSpuRegs[0xD5];
            c |= 0x80;
            gSpuRegs[0xD5] = c;
        }
        break;
    }
    return gSpuReverbOn;
}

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

typedef struct {
    u32 mask;
    u16 dAPF1, dAPF2, vIIR, vCOMB1, vCOMB2, vCOMB3, vCOMB4, vWALL, vAPF1, vAPF2, mLSAME, mRSAME, mLCOMB1, mRCOMB1,
        mLCOMB2, mRCOMB2, dLSAME, dRSAME, mLDIFF, mRDIFF, mLCOMB3, mRCOMB3, mLCOMB4, mRCOMB4, dLDIFF, dRDIFF, mLAPF1,
        mRAPF1, mLAPF2, mRAPF2, vLIN, vRIN;
} SpuReverbRegs;

static __inline__ void copy_bytes(u8 *dst, u8 *src, int n) {
    while (n--) {
        *dst++ = *src++;
    }
}

/* SpuReverbAttr with the depth written out */
typedef struct {
    u32 mask;
    int mode;
    u16 left, right;
    int delay, feedback;
} ReverbAttr;
extern volatile u16 *gSpuRegs;
extern SpuReverbRegs gSpuReverbParams[];
extern u32 gSpuReverbAreaAddrs[];
extern int gSpuReverbAreaAddr;
extern volatile int gSpuReverbMode;
extern volatile u16 gSpuReverbDepthLeft, gSpuReverbDepthRight;
extern int gSpuReverbDelay, gSpuReverbFeedback;

int SpuSetReverbModeParam(ReverbAttr *attr) {
    SpuReverbRegs regs;
    int on = 0, modeSet = 0, delaySet = 0;
    int clear = 0;
    int feedbackSet = 0;
    u32 mask = attr->mask, mode;
    u16 c;
    int all = mask == 0, same, cross, idx;

    regs.mask = 0;
    if (all || (mask & 1)) {
        mode = attr->mode;
        if (mode & 0x100) {
            mode &= ~0x100;
            clear = 1;
        }
        if (mode >= 10 || _SpuIsInAllocateArea_(gSpuReverbAreaAddrs[mode])) {
            return -1;
        }
        modeSet = 1;
        gSpuReverbMode = mode;
        idx = gSpuReverbMode;
        gSpuReverbAreaAddr = gSpuReverbAreaAddrs[idx];
        copy_bytes((u8 *)&regs, (u8 *)&gSpuReverbParams[idx], sizeof(regs));
        switch (gSpuReverbMode) {
        case 7:
            gSpuReverbFeedback = 127;
            gSpuReverbDelay = 127;
            break;
        case 8:
            gSpuReverbFeedback = 0;
            gSpuReverbDelay = 127;
            break;
        default:
            gSpuReverbFeedback = 0;
            gSpuReverbDelay = 0;
            break;
        }
    }
    if (all || (mask & 8)) {
        switch (gSpuReverbMode) {
        case 7:
        case 8:
            delaySet = 1;
            if (!modeSet) {
                copy_bytes((u8 *)&regs, (u8 *)&gSpuReverbParams[gSpuReverbMode], sizeof(regs));
                regs.mask = 0xC011C00;
            }
            gSpuReverbDelay = attr->delay;
            same = (gSpuReverbDelay << 13) / 127;
            cross = (gSpuReverbDelay << 12) / 127;
            regs.mLSAME = same - regs.dAPF1;
            regs.mRSAME = cross - regs.dAPF2;
            regs.mLCOMB1 = cross + regs.mRCOMB1;
            regs.dLSAME = cross + regs.dRSAME;
            regs.mLAPF1 = cross + regs.mLAPF2;
            regs.mRAPF1 = cross + regs.mRAPF2;
            break;
        default:
            gSpuReverbDelay = 0;
            break;
        }
    }
    if (all || (mask & 0x10)) {
        switch (gSpuReverbMode) {
        case 7:
        case 8:
            feedbackSet = 1;
            if (!modeSet) {
                if (!delaySet) {
                    copy_bytes((u8 *)&regs, (u8 *)&gSpuReverbParams[gSpuReverbMode], sizeof(regs));
                    regs.mask = 0x80;
                } else {
                    regs.mask |= 0x80;
                }
            }
            gSpuReverbFeedback = attr->feedback;
            regs.vWALL = gSpuReverbFeedback * 0x8100 / 127;
            break;
        default:
            gSpuReverbFeedback = 0;
            break;
        }
    }
    if (modeSet) {
        on = (gSpuRegs[0xD5] >> 7) & 1;
        if (on) {
            c = gSpuRegs[0xD5];
            c &= ~0x80;
            gSpuRegs[0xD5] = c;
        }
    }
    if (!modeSet) {
        if (all || (mask & 2)) {
            gSpuRegs[0xC2] = attr->left;
            gSpuReverbDepthLeft = attr->left;
        }
        if (all || (mask & 4)) {
            gSpuRegs[0xC3] = attr->right;
            gSpuReverbDepthRight = attr->right;
        }
    } else {
        gSpuRegs[0xC2] = 0;
        gSpuRegs[0xC3] = 0;
        gSpuReverbDepthLeft = 0;
        gSpuReverbDepthRight = 0;
    }
    if (modeSet || delaySet || feedbackSet) {
        _spu_setReverbAttr(&regs);
    }
    if (clear) {
        SpuClearReverbWorkArea(gSpuReverbMode);
    }
    if (modeSet) {
        _spu_FsetRXX(0xD1, gSpuReverbAreaAddr, 0);
        if (on) {
            c = gSpuRegs[0xD5];
            c |= 0x80;
            gSpuRegs[0xD5] = c;
        }
    }
    return 0;
}

extern volatile u16 *gSpuRegs;

void _spu_setReverbAttr(SpuReverbRegs *regs) {
    u32 mask = regs->mask;
    int all = mask == 0;

    if (all || (mask & 0x1)) {
        gSpuRegs[0xE0] = regs->dAPF1;
    }
    if (all || (mask & 0x2)) {
        gSpuRegs[0xE1] = regs->dAPF2;
    }
    if (all || (mask & 0x4)) {
        gSpuRegs[0xE2] = regs->vIIR;
    }
    if (all || (mask & 0x8)) {
        gSpuRegs[0xE3] = regs->vCOMB1;
    }
    if (all || (mask & 0x10)) {
        gSpuRegs[0xE4] = regs->vCOMB2;
    }
    if (all || (mask & 0x20)) {
        gSpuRegs[0xE5] = regs->vCOMB3;
    }
    if (all || (mask & 0x40)) {
        gSpuRegs[0xE6] = regs->vCOMB4;
    }
    if (all || (mask & 0x80)) {
        gSpuRegs[0xE7] = regs->vWALL;
    }
    if (all || (mask & 0x100)) {
        gSpuRegs[0xE8] = regs->vAPF1;
    }
    if (all || (mask & 0x200)) {
        gSpuRegs[0xE9] = regs->vAPF2;
    }
    if (all || (mask & 0x400)) {
        gSpuRegs[0xEA] = regs->mLSAME;
    }
    if (all || (mask & 0x800)) {
        gSpuRegs[0xEB] = regs->mRSAME;
    }
    if (all || (mask & 0x1000)) {
        gSpuRegs[0xEC] = regs->mLCOMB1;
    }
    if (all || (mask & 0x2000)) {
        gSpuRegs[0xED] = regs->mRCOMB1;
    }
    if (all || (mask & 0x4000)) {
        gSpuRegs[0xEE] = regs->mLCOMB2;
    }
    if (all || (mask & 0x8000)) {
        gSpuRegs[0xEF] = regs->mRCOMB2;
    }
    if (all || (mask & 0x10000)) {
        gSpuRegs[0xF0] = regs->dLSAME;
    }
    if (all || (mask & 0x20000)) {
        gSpuRegs[0xF1] = regs->dRSAME;
    }
    if (all || (mask & 0x40000)) {
        gSpuRegs[0xF2] = regs->mLDIFF;
    }
    if (all || (mask & 0x80000)) {
        gSpuRegs[0xF3] = regs->mRDIFF;
    }
    if (all || (mask & 0x100000)) {
        gSpuRegs[0xF4] = regs->mLCOMB3;
    }
    if (all || (mask & 0x200000)) {
        gSpuRegs[0xF5] = regs->mRCOMB3;
    }
    if (all || (mask & 0x400000)) {
        gSpuRegs[0xF6] = regs->mLCOMB4;
    }
    if (all || (mask & 0x800000)) {
        gSpuRegs[0xF7] = regs->mRCOMB4;
    }
    if (all || (mask & 0x1000000)) {
        gSpuRegs[0xF8] = regs->dLDIFF;
    }
    if (all || (mask & 0x2000000)) {
        gSpuRegs[0xF9] = regs->dRDIFF;
    }
    if (all || (mask & 0x4000000)) {
        gSpuRegs[0xFA] = regs->mLAPF1;
    }
    if (all || (mask & 0x8000000)) {
        gSpuRegs[0xFB] = regs->mRAPF1;
    }
    if (all || (mask & 0x10000000)) {
        gSpuRegs[0xFC] = regs->mLAPF2;
    }
    if (all || (mask & 0x20000000)) {
        gSpuRegs[0xFD] = regs->mRAPF2;
    }
    if (all || (mask & 0x40000000)) {
        gSpuRegs[0xFE] = regs->vLIN;
    }
    if (all || (mask & 0x80000000)) {
        gSpuRegs[0xFF] = regs->vRIN;
    }
}

extern int gSpuReverbAreaAddr, gSpuReverbAreaOn;

int SpuReserveReverbWorkArea(int on) {
    if (on && !_SpuIsInAllocateArea_(gSpuReverbAreaAddr)) {
        gSpuReverbAreaOn = 1;
        return 1;
    }
    gSpuReverbAreaOn = 0;
    return 0;
}

u32 _SpuSetAnyVoice(int on, u32 voices, int lo, int hi);

int SpuSetReverbVoice(int on, u32 voices) {
    return _SpuSetAnyVoice(on, voices, 0xCC, 0xCD);
}

extern volatile u16 *gSpuRegs;

u32 _SpuSetAnyVoice(int on, u32 voices, int lo, int hi) {
    u32 v = ((gSpuRegs[hi] & 0xFF) << 16) | gSpuRegs[lo];

    switch (on) {
    case 1:
        v |= voices & 0xFFFFFF;
        gSpuRegs[lo] |= voices;
        gSpuRegs[hi] |= (voices >> 16) & 0xFF;
        break;
    case 0:
        v &= ~(voices & 0xFFFFFF);
        gSpuRegs[lo] &= ~voices;
        gSpuRegs[hi] &= ~((voices >> 16) & 0xFF);
        break;
    }
    return v & 0xFFFFFF;
}

extern u32 gSpuReverbAreaAddrs[];
extern u8 gSpuZeroBlock[];
extern int gSpuAddrShift, gSpuTransMode, gSpuEvDma;
extern volatile int gSpuTransferCallback;

int SpuClearReverbWorkArea(u32 mode) {
    int unused, more, restore = 0, old;
    u32 size, addr, len;
    volatile int callback = 0;

    if (mode >= 10 || _SpuIsInAllocateArea_(gSpuReverbAreaAddrs[mode])) {
        return -1;
    }
    if (mode == 0) {
        size = 0x10 << gSpuAddrShift;
        addr = 0xFFF0 << gSpuAddrShift;
    } else {
        size = (0x10000 - gSpuReverbAreaAddrs[mode]) << gSpuAddrShift;
        addr = gSpuReverbAreaAddrs[mode] << gSpuAddrShift;
    }
    old = gSpuTransMode;
    if (old == 1) {
        gSpuTransMode = 0;
        restore = 1;
    }
    more = 1;
    if (gSpuTransferCallback) {
        callback = gSpuTransferCallback;
        gSpuTransferCallback = 0;
    }
    do {
        if (size > 0x400) {
            len = 0x400;
        } else {
            len = size;
            more = 0;
        }
        _spu_t(2, addr);
        _spu_t(1);
        _spu_t(3, gSpuZeroBlock, len);
        WaitEvent(gSpuEvDma);
        size -= 0x400;
        addr += 0x400;
    } while (more);
    if (restore) {
        gSpuTransMode = old;
    }
    if (callback) {
        gSpuTransferCallback = callback;
    }
    return 0;
}

INCLUDE_ASM("asm/dh1/nonmatchings/psyq_cd", WaitEvent);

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

void SpuSetKeyOnWithAttr(u32 *attr) {
    SpuSetVoiceAttr(attr);
    SpuSetKey(1, *attr);
}

void SpuSetVoiceAttr(void *attr) {
    _SpuSetVoiceAttr(attr, 0, 0x17, 0);
}

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", gCdFileEntryText);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", gCdFileCountText);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", gCdSectorErrorText);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", gCdShellOpenText);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", gCdRetryText);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", D_8007BFA0);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", gSpuTimeoutText);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", gSpuWaitResetText);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", gSpuWaitReadyText);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", gSpuWaitDoneText);

/* SpuVoiceAttr with the volumes written out */
typedef struct {
    u32 voice, mask;
    s16 volLeft, volRight, volmodeLeft, volmodeRight, volxLeft, volxRight;
    u16 pitch, note, sample_note;
    s16 envx;
    u32 addr, loop_addr;
    int a_mode, s_mode, r_mode;
    u16 ar, dr, sr, rr, sl, adsr1, adsr2;
} VoiceAttr;
extern volatile u16 *gSpuRegs;
extern u16 gSpuCentreNotes[];
u16 _spu_note2pitch(u16 centerNote, u16 centerFine, u16 note, u16 fine);

int _SpuSetVoiceAttr(VoiceAttr *attr, int min, int max, int nowait) {
    u16 left = 0, right = 0;
    u32 mask = attr->mask;
    int all = mask == 0;
    int v, reg, mode;
    u16 x, c, centre, note;

    if (min < 0) {
        min = 0;
    }
    if (min >= 24) {
        return -3;
    }
    if (max >= 24) {
        max = 23;
    }
    if (max < 0 || max < min) {
        return -3;
    }
    max++;
    for (v = min; v < max; v++) {
        if (attr->voice & (1 << v)) {
            reg = v * 8;
            if (all || (mask & 0x10)) {
                gSpuRegs[reg + 2] = attr->pitch;
            }
            if (all || (mask & 0x40)) {
                gSpuCentreNotes[v] = attr->sample_note;
            }
            if (all || (mask & 0x20)) {
                centre = gSpuCentreNotes[v];
                note = attr->note;
                gSpuRegs[reg + 2] = _spu_note2pitch(centre >> 8, centre & 0xFF, note >> 8, note & 0xFF);
            }
            if (all || (mask & 0x80)) {
                _spu_FsetRXXa(reg | 3, attr->addr);
            }
            if (all || (mask & 0x800)) {
                if (all || (mask & 0x100)) {
                    switch (attr->a_mode) {
                    case 1:
                        mode = 0;
                        break;
                    case 5:
                        mode = 0x80;
                        break;
                    default:
                        mode = 0;
                        break;
                    }
                } else {
                    mode = 0;
                }
                if (attr->ar > 0x7F) {
                    x = 0x7F;
                } else {
                    x = attr->ar;
                }
                c = gSpuRegs[reg + 4];
                c = (c & 0xFF) | ((x | mode) << 8);
                gSpuRegs[reg + 4] = c;
            }
            if (all || (mask & 0x1000)) {
                if (attr->dr > 0xF) {
                    x = 0xF;
                } else {
                    x = attr->dr;
                }
                c = gSpuRegs[reg + 4];
                c = (c & 0xFF0F) | (x << 4);
                gSpuRegs[reg + 4] = c;
            }
            if (all || (mask & 0x8000)) {
                if (attr->sl > 0xF) {
                    x = 0xF;
                } else {
                    x = attr->sl;
                }
                c = gSpuRegs[reg + 4];
                c = (c & 0xFFF0) | x;
                gSpuRegs[reg + 4] = c;
            }
            if (all || (mask & 0x2000)) {
                if (all || (mask & 0x200)) {
                    switch (attr->s_mode) {
                    case 1:
                        mode = 0;
                        break;
                    case 3:
                        mode = 0x100;
                        break;
                    case 5:
                        mode = 0x200;
                        break;
                    case 7:
                        mode = 0x300;
                        break;
                    default:
                        mode = 0x100;
                        break;
                    }
                } else {
                    mode = 0;
                }
                if (attr->sr > 0x7F) {
                    x = 0x7F;
                } else {
                    x = attr->sr;
                }
                c = gSpuRegs[reg + 5];
                c = (c & 0x3F) | ((x | mode) << 6);
                gSpuRegs[reg + 5] = c;
            }
            if (all || (mask & 0x4000)) {
                if (all || (mask & 0x400)) {
                    switch (attr->r_mode) {
                    case 3:
                        mode = 0;
                        break;
                    case 7:
                        mode = 0x20;
                        break;
                    default:
                        mode = 0;
                        break;
                    }
                } else {
                    mode = 0;
                }
                if (attr->rr > 0x1F) {
                    x = 0x1F;
                } else {
                    x = attr->rr;
                }
                c = gSpuRegs[reg + 5];
                c = (c & 0xFFC0) | (x | mode);
                gSpuRegs[reg + 5] = c;
            }
            if (all || (mask & 0x20000)) {
                gSpuRegs[reg + 4] = attr->adsr1;
            }
            if (all || (mask & 0x40000)) {
                gSpuRegs[reg + 5] = attr->adsr2;
            }
            if (all || (mask & 0x10000)) {
                _spu_FsetRXXa(reg | 7, attr->loop_addr);
            }
            if (all || (mask & 1)) {
                if (all || (mask & 4)) {
                    switch (attr->volmodeLeft) {
                    case 1:
                        mode = 0x8000;
                        break;
                    case 2:
                        mode = 0x9000;
                        break;
                    case 3:
                        mode = 0xA000;
                        break;
                    case 4:
                        mode = 0xB000;
                        break;
                    case 5:
                        mode = 0xC000;
                        break;
                    case 6:
                        mode = 0xD000;
                        break;
                    case 7:
                        mode = 0xE000;
                        break;
                    case 0:
                    default:
                        left = attr->volLeft;
                        mode = 0;
                        break;
                    }
                } else {
                    left = attr->volLeft;
                    mode = 0;
                }
                if (mode) {
                    if (attr->volLeft >= 0x80) {
                        left = 0x7F;
                    } else if (attr->volLeft < 0) {
                        left = 0;
                    } else {
                        left = attr->volLeft;
                    }
                }
                c = left & 0x7FFF;
                gSpuRegs[reg + 0] = c | mode;
            }
            if (all || (mask & 2)) {
                if (all || (mask & 8)) {
                    switch (attr->volmodeRight) {
                    case 1:
                        mode = 0x8000;
                        break;
                    case 2:
                        mode = 0x9000;
                        break;
                    case 3:
                        mode = 0xA000;
                        break;
                    case 4:
                        mode = 0xB000;
                        break;
                    case 5:
                        mode = 0xC000;
                        break;
                    case 6:
                        mode = 0xD000;
                        break;
                    case 7:
                        mode = 0xE000;
                        break;
                    case 0:
                    default:
                        right = attr->volRight;
                        mode = 0;
                        break;
                    }
                } else {
                    right = attr->volRight;
                    mode = 0;
                }
                if (mode) {
                    if (attr->volRight >= 0x80) {
                        right = 0x7F;
                    } else if (attr->volRight < 0) {
                        right = 0;
                    } else {
                        right = attr->volRight;
                    }
                }
                c = right & 0x7FFF;
                gSpuRegs[reg + 1] = c | mode;
            }
        }
    }
    if (nowait == 0) {
        volatile int i, n = 1;
        for (i = 0; i < 2; i++) {
            n *= 13;
        }
    }
    return 0;
}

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

extern volatile int gSpuTransferCallback;
extern int gSpuTransferDone;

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

extern u16 gSpuTransferAddr;

u32 SpuSetTransferStartAddr(u32 addr) {
    gSpuTransferAddr = _spu_FsetRXXa(-1, addr);
    return addr;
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

extern int gSpuTransferMode, gSpuTransferDone;
extern int gSpuEvDma;

int SpuIsTransferCompleted(int wait) {
    int done;

    if (gSpuTransferMode == 1 || gSpuTransferDone == 1) {
        return 1;
    }
    done = TestEvent(gSpuEvDma);
    if (wait == 1) {
        if (done == 0) {
            while (TestEvent(gSpuEvDma) == 0) {
            }
        }
        done = 1;
        gSpuTransferDone = done;
    } else if (done == 1) {
        gSpuTransferDone = 1;
    }
    return done;
}

typedef struct {
    s16 left, right;
} SpuVolume;

typedef struct {
    SpuVolume volume;
    int reverb, mix;
} SpuExtAttr;

typedef struct {
    u32 mask;
    SpuVolume mvol, mvolmode, mvolx;
    SpuExtAttr cd, ext;
} SpuCommonAttr;
extern volatile u16 *gSpuRegs;

void SpuSetCommonAttr(SpuCommonAttr *attr) {
    u16 left = 0, right = 0;
    int mode;
    u16 c;
    u32 mask = attr->mask;
    int all = mask == 0;

    if (all || (mask & 1)) {
        if (all || (mask & 4)) {
            switch (attr->mvolmode.left) {
            case 1:
                mode = 0x8000;
                break;
            case 2:
                mode = 0x9000;
                break;
            case 3:
                mode = 0xA000;
                break;
            case 4:
                mode = 0xB000;
                break;
            case 5:
                mode = 0xC000;
                break;
            case 6:
                mode = 0xD000;
                break;
            case 7:
                mode = 0xE000;
                break;
            case 0:
                left = attr->mvol.left;
                mode = 0;
                break;
            default:
                left = attr->mvol.left;
                mode = 0;
                break;
            }
        } else {
            left = attr->mvol.left;
            mode = 0;
        }
        if (mode) {
            if (attr->mvol.left >= 0x80) {
                left = 0x7F;
            } else if (attr->mvol.left < 0) {
                left = 0;
            } else {
                left = attr->mvol.left;
            }
        }
        gSpuRegs[0xC0] = (left & 0x7FFF) | mode;
    }
    if (all || (mask & 2)) {
        if (all || (mask & 8)) {
            switch (attr->mvolmode.right) {
            case 1:
                mode = 0x8000;
                break;
            case 2:
                mode = 0x9000;
                break;
            case 3:
                mode = 0xA000;
                break;
            case 4:
                mode = 0xB000;
                break;
            case 5:
                mode = 0xC000;
                break;
            case 6:
                mode = 0xD000;
                break;
            case 7:
                mode = 0xE000;
                break;
            case 0:
                right = attr->mvol.right;
                mode = 0;
                break;
            default:
                right = attr->mvol.right;
                mode = 0;
                break;
            }
        } else {
            right = attr->mvol.right;
            mode = 0;
        }
        if (mode) {
            if (attr->mvol.right >= 0x80) {
                right = 0x7F;
            } else if (attr->mvol.right < 0) {
                right = 0;
            } else {
                right = attr->mvol.right;
            }
        }
        gSpuRegs[0xC1] = (right & 0x7FFF) | mode;
    }
    if (all || (mask & 0x40)) {
        gSpuRegs[0xD8] = attr->cd.volume.left;
    }
    if (all || (mask & 0x80)) {
        gSpuRegs[0xD9] = attr->cd.volume.right;
    }
    if (all || (mask & 0x100)) {
        if (attr->cd.reverb == 0) {
            c = gSpuRegs[0xD5];
            c &= ~4;
            gSpuRegs[0xD5] = c;
        } else {
            c = gSpuRegs[0xD5];
            c |= 4;
            gSpuRegs[0xD5] = c;
        }
    }
    if (all || (mask & 0x200)) {
        if (attr->cd.mix == 0) {
            c = gSpuRegs[0xD5];
            c &= ~1;
            gSpuRegs[0xD5] = c;
        } else {
            c = gSpuRegs[0xD5];
            c |= 1;
            gSpuRegs[0xD5] = c;
        }
    }
    if (all || (mask & 0x400)) {
        gSpuRegs[0xDA] = attr->ext.volume.left;
    }
    if (all || (mask & 0x800)) {
        gSpuRegs[0xDB] = attr->ext.volume.right;
    }
    if (all || (mask & 0x1000)) {
        if (attr->ext.reverb == 0) {
            c = gSpuRegs[0xD5];
            c &= ~8;
            gSpuRegs[0xD5] = c;
        } else {
            c = gSpuRegs[0xD5];
            c |= 8;
            gSpuRegs[0xD5] = c;
        }
    }
    if (all || (mask & 0x2000)) {
        if (attr->ext.mix == 0) {
            c = gSpuRegs[0xD5];
            c &= ~2;
            gSpuRegs[0xD5] = c;
        } else {
            c = gSpuRegs[0xD5];
            c |= 2;
            gSpuRegs[0xD5] = c;
        }
    }
}

extern u16 D_80091718[];

u16 _spu_note2pitch(u16 centerNote, u16 centerFine, u16 note, u16 fine) {
    s16 f, i, oct;
    int carry;
    u16 pitch;
    int k;

    f = (fine + centerFine) / 8;
    carry = 0;
    while (f >= 16) {
        f -= 16;
        carry++;
    }
    if (f < 0) {
        f = 0;
    }
    i = carry + (note + 60 - centerNote);
    k = i % 12;
    oct = i / 12 - 5;
    pitch = D_80091718[(k << 4) + f];
    if (oct > 0) {
        pitch = pitch << oct;
    } else if (oct < 0) {
        pitch = pitch >> -oct;
    }
    return pitch;
}

int _spu_pitch2note(u16 centerNote, u16 centerFine, u16 pitch) {
    int i, oct = 0;
    int step, off, note, n, f, fine;

    for (i = 0; i < 16; i++) {
        if ((pitch >> i) & 1) {
            oct = i;
        }
    }
    step = (1 << (oct + 1)) - (1 << oct);
    off = pitch - (1 << oct);
    n = off * 12;
    n = n / step;
    f = centerFine + (off - step * n / 12) * 1536 / step;
    note = centerNote + (oct - 12) * 12 + n;
    fine = f % 128;
    note += f >= 128;
    if (note < 0) {
        return -1;
    }
    if (note >= 128) {
        return -1;
    }
    return (note << 8) | fine;
}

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
extern char D_8007C09C[];

int MDEC_in_sync(void) {
    volatile int cnt = 0x100000;

    while (*gMdecStatusReg & 0x20000000) {
        if (--cnt == -1) {
            timeout(D_8007C09C);
            return -1;
        }
    }
    return 0;
}

extern volatile u32 *gMdecOutDmaCtrl;
extern char D_8007C0AC[];

int MDEC_out_sync(void) {
    volatile int cnt = 0x100000;

    while (*gMdecOutDmaCtrl & 0x01000000) {
        if (--cnt == -1) {
            timeout(D_8007C0AC);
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

INCLUDE_ASM("asm/dh1/nonmatchings/psyq_cd", gVlcTable);

INCLUDE_ASM("asm/dh1/nonmatchings/psyq_cd", DecDCTvlcSize);

INCLUDE_ASM("asm/dh1/nonmatchings/psyq_cd", DecDCTvlc);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", gMdecResetText);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", D_8007C09C);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", D_8007C0AC);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", gMdecDmaText);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", gMdecFifoText);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", gMdecTimeoutText);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", gUpperHexDigits);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq_cd", gLowerHexDigits);

typedef struct {
    u32 left : 1, plus : 1, alt : 1, zero : 1, hasPrecision : 1, isShort : 1, isLong : 1, isLongDouble : 1;
    char sign;
    int width, precision;
} PrintSpec;
extern PrintSpec gPrintSpecInit;
extern u8 gUpperHexDigits[], gLowerHexDigits[];
int strlen(char *s);
char *memchr(char *s, int c, int n);
char *memmove(char *dst, char *src, int n);

int sprintf(char *buf, char *fmt, ...) {
    int ch, count, len;
    u32 n;
    char *p, *end;
    u8 *digits;
    char text[512];
    PrintSpec spec;
    va_list ap;

    va_start(ap, fmt);
    for (count = 0; (ch = *(u8 *)fmt) != 0; fmt++) {
        if (ch != '%') {
            goto literal;
        }
        spec = gPrintSpecInit;
        for (;;) {
            ch = *(u8 *)++fmt;
            if (ch == '-') {
                spec.left = 1;
            } else if (ch == '+') {
                spec.plus = 1;
            } else if (ch == ' ') {
                spec.sign = ch;
            } else if (ch == '#') {
                spec.alt = 1;
            } else if (ch == '0') {
                spec.zero = 1;
            } else {
                break;
            }
        }
        if (ch == '*') {
            spec.width = va_arg(ap, int);
            if (spec.width < 0) {
                spec.width = -spec.width;
                spec.left = 1;
            }
            ch = *(u8 *)++fmt;
        } else {
            while (ch >= '0' && ch <= '9') {
                spec.width = spec.width * 10 + (ch - '0');
                ch = *(u8 *)++fmt;
            }
        }
        if (ch == '.') {
            ch = *(u8 *)++fmt;
            if (ch == '*') {
                spec.precision = va_arg(ap, int);
                ch = *(u8 *)++fmt;
            } else {
                while (ch >= '0' && ch <= '9') {
                    spec.precision = spec.precision * 10 + (ch - '0');
                    ch = *(u8 *)++fmt;
                }
            }
            if (spec.precision >= 0) {
                spec.hasPrecision = 1;
            }
        }
        p = text + 512;
        if (spec.left) {
            spec.zero = 0;
        }
    again:
        switch (ch) {
        case 'h':
            spec.isShort = 1;
            ch = *(u8 *)++fmt;
            goto again;
        case 'l':
            spec.isLong = 1;
            ch = *(u8 *)++fmt;
            goto again;
        case 'L':
            spec.isLongDouble = 1;
            ch = *(u8 *)++fmt;
            goto again;
        case 'd':
        case 'i':
            if (spec.isLong) {
                n = va_arg(ap, long);
            } else {
                n = va_arg(ap, int);
            }
            if (spec.isShort) {
                n = (short)n;
            }
            if ((int)n < 0) {
                n = -n;
                spec.sign = '-';
            } else if (spec.plus) {
                spec.sign = '+';
            }
            goto decimal;
        case 'u':
            if (spec.isLong) {
                n = va_arg(ap, u32);
            } else {
                n = va_arg(ap, u32);
            }
            if (spec.isShort) {
                n = (u16)n;
            }
            spec.sign = 0;
        decimal:
            if (!spec.hasPrecision) {
                if (spec.zero) {
                    spec.precision = spec.width;
                    if (spec.sign) {
                        spec.precision--;
                    }
                }
                if (spec.precision <= 0) {
                    spec.precision = 1;
                }
            }
            for (len = 0; n; n /= 10, len++) {
                *--p = n % 10 + '0';
            }
            while (len < spec.precision) {
                *--p = '0';
                len++;
            }
            if (spec.sign) {
                *--p = spec.sign;
                len++;
            }
            break;
        case 'o':
            if (spec.isLong) {
                n = va_arg(ap, u32);
            } else {
                n = va_arg(ap, u32);
            }
            if (spec.isShort) {
                n = (u16)n;
            }
            if (!spec.hasPrecision) {
                if (spec.zero) {
                    spec.precision = spec.width;
                }
                if (spec.precision <= 0) {
                    spec.precision = 1;
                }
            }
            for (len = 0; n; n >>= 3, len++) {
                *--p = (n & 7) + '0';
            }
            if (spec.alt && len && *(u8 *)p != '0') {
                *--p = '0';
                len++;
            }
            while (len < spec.precision) {
                *--p = '0';
                len++;
            }
            break;
        case 'p':
            spec.precision = 8;
            spec.hasPrecision = 1;
            spec.isLong = 1;
        case 'X':
            digits = gUpperHexDigits;
            goto hex;
        case 'x':
            digits = gLowerHexDigits;
        hex:
            if (spec.isLong) {
                n = va_arg(ap, u32);
            } else {
                n = va_arg(ap, u32);
            }
            if (spec.isShort) {
                n = (u16)n;
            }
            if (!spec.hasPrecision) {
                if (spec.zero) {
                    spec.precision = spec.width;
                    if (spec.alt) {
                        spec.precision -= 2;
                    }
                }
                if (spec.precision <= 0) {
                    spec.precision = 1;
                }
            }
            for (len = 0; n; n >>= 4, len++) {
                *--p = digits[n & 15];
            }
            while (len < spec.precision) {
                *--p = '0';
                len++;
            }
            if (spec.alt) {
                *--p = ch;
                *--p = '0';
                len += 2;
            }
            break;
        case 'c':
            *--p = va_arg(ap, int);
            len = 1;
            break;
        case 's':
            p = va_arg(ap, char *);
            if (spec.alt) {
                len = *(u8 *)p++;
                if (spec.hasPrecision && spec.precision < len) {
                    len = spec.precision;
                }
            } else if (!spec.hasPrecision) {
                len = strlen(p);
            } else {
                end = memchr(p, 0, spec.precision);
                if (end) {
                    len = end - p;
                } else {
                    len = spec.precision;
                }
            }
            break;
        case 'n':
            p = va_arg(ap, char *);
            if (spec.isShort) {
                *(short *)p = count;
            } else if (spec.isLong) {
                *(long *)p = count;
            } else {
                *(int *)p = count;
            }
            continue;
        default:
            if (ch != '%') {
                goto done;
            }
        literal:
            buf[count++] = ch;
            continue;
        }
        if (len < spec.width && !spec.left) {
            do {
                buf[count++] = ' ';
                spec.width--;
            } while (len < spec.width);
        }
        memmove(buf + count, p, len);
        count += len;
        while (len < spec.width) {
            buf[count++] = ' ';
            len++;
        }
    }
done:
    buf[count] = 0;
    return count;
}

INCLUDE_ASM("asm/dh1/nonmatchings/psyq_cd", strlen);

INCLUDE_ASM("asm/dh1/nonmatchings/psyq_cd", memmove);

INCLUDE_ASM("asm/dh1/nonmatchings/psyq_cd", memchr);
