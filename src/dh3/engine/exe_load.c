#include "common.h"
#include "psyq/libcd.h"
#include "psyq/libetc.h"
#include "psyq/libgpu.h"
#include "psyq/stdio.h"
#include "task.h"
#include "dh3/engine/exe_load.h"

u16 gButtonMaps[] = {
    1, 2, 4, 8, 16, 32, 64, 128, 256, 0, 0, 2048, 4096, 8192, 16384, 32768,
    3, 3, 12, 12, 128, 32, 3, 64, 256, 0, 0, 2048, 4096, 8192, 16384, 32768,
    3, 3, 12, 12, 128, 32, 3, 64, 256, 0, 0, 2048, 16384, 8192, 4096, 32768,
    1, 2, 4, 8, 16, 32, 64, 128, 256, 0, 0, 2048, 4096, 8192, 16384, 32768,
    1, 2, 16, 16, 32, 128, 64, 12, 256, 0, 0, 2048, 4096, 8192, 16384, 32768,
    128, 64, 8, 8, 16, 2, 32, 1, 256, 0, 0, 2048, 4096, 8192, 16384, 32768,
    0, 64, 16384, 0, 64, 0, 16448, 0, 16448, 64, 16384, 64,
};

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009DE74);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009DE78);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009DE7C);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009DE80);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009DE9C);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gSpuWaitCount);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gSpuTransferAddr);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gSpuRegs);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gSpuDmaAddr);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gSpuDmaCount);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gSpuDmaCtrl);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gSpuDpcrReg);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gSpuDelayReg);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gSpuTransMode);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009E044);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gSpuAddrMode);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gSpuAddrShift);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gSpuAddrUnit);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gSpuAddrMask);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gSpuTransferDone);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gSpuTransferCallback);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009E060);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gSpuStartBlock);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gSpuDmaRead);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gSpuDmaSource);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gSpuDmaBlocks);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gSpuStartState);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gSpuTransferMode);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gSpuReverbOn);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gSpuReverbAreaOn);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gSpuReverbAreaAddr);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gSpuReverbMode);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gSpuReverbDepthLeft);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gSpuReverbDelay);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gSpuReverbFeedback);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gSpuCentreNotes);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gSpuEvDma);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gSpuKeyStat);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gSpuZeroBlock);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gSpuStarted);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gSpuMallocMax);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gSpuMallocUsed);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gSpuMemList);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gSpuReverbAreaAddrs);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gSpuReverbParams);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gCdReadCallback);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gCdReadState);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009E7F0);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009E7F4);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009E7F8);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009E7FC);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009E800);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009E804);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009E808);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009E80C);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009E810);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009E814);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gCdComHasParam);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gLibCdSyncCallback);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gLibCdReadyCallback);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gLibCdDebug);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gLibCdStatus);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gLibCdError);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gLibCdShellOpens);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gLibCdLastPos);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gLibCdMode);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gCdComNames);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gCdIntrNames);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gCdComAttr);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009E9DC);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009EA5C);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009EADC);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gLibCdTestParmNum);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gCdReg0);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gCdReg1);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gCdReg2);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gCdReg3);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gCdComDelay);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gCdSpuRegs);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gCdIntr);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gCdVersionText);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gCdBusDelay);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gCdDmaEnable);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gCdDmaAddr);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gCdDmaCount);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gCdDmaCtrl);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gStCdReg0);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gStCdReg2);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gStCdReg3);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gStCdDelayReg);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gStComDelayReg);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gStDpcrReg);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gStDicrReg);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gStMdecOutDmaCtrl);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gStCdDmaCtrl);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gStreamIntrResult);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gIrqRegs);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gRcntRegs);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gRcntIrqMasks);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gVideoMode);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gIntrState);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009EC94);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009ECC0);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009ECC4);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009ECCC);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009FCF8);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gCallbackFuncs);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gIrqStatReg);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gIntrMaskReg);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gDpcrReg);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gIntrTimeoutCount);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gDicrReg);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gDmaCallbacks);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gDmaRegs);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gVSyncCallbacks);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gVSyncCount);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gRcnt1ModeReg);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gVSyncGpuStat);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gVSyncHCount);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gVSyncLastHCount);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gVSyncLastCount);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gGpuFuncTable);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gGpuFuncs);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gGpuPrintf);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gGpuEnv);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009FDD8);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009FDDC);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gGpuSyncCallback);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gCurDrawEnv);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gCurDispEnv);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009FE44);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009FE48);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009FE4C);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009FE50);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gGpuWidths);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gGpuHeights);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gMoveImagePacket);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009FE84);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009FE88);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009FE8C);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gOTagEnd);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gGpuDataReg);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gGpuStatusReg);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gGpuDmaAddr);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gGpuDmaCount);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gGpuDmaCtrl);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gOtcDmaAddr);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gOtcDmaCount);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gOtcDmaCtrl);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gGpuDmaEnable);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gGpuLastJob);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009FECC);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009FED0);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gGpuQueueIn);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gGpuQueueOut);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gAddQueIntrMask);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gExeQueIntrMask);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gGpuResetIntrMask);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gGpuTimeoutVblank);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gGpuTimeoutPolls);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009FEF4);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009FF00);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009FF04);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_800A0184);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_800A0204);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_800A0214);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_800A0394);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gMdecQuantTable);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gDctQuantY);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gDctQuantC);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gMdecCosTable);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gDctCosTable);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gMdecInDmaAddr);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gMdecInDmaCount);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gMdecInDmaCtrl);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gMdecOutDmaAddr);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gMdecOutDmaCount);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gMdecOutDmaCtrl);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gMdecDataReg);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gMdecStatusReg);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gMdecDmaEnable);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_800A4CD8);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_800B4CD8);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gPrintSpecInit);

u16 remapButtons(u16 bits, s16 idx) {
    u16 *tbl = &gButtonMaps[idx * 16];
    u16 r = 0;
    s16 i;

    for (i = 0; i < 16; i++) {
        if ((bits >> i) & 1) {
            r |= tbl[i];
        }
    }
    return r;
}

extern u8 gCdResult[];

void resetCdDrive(void) {
    printf("Safe Init\n");
    CdSync(0, gCdResult);
    CdControl(0xA, 0, gCdResult);
    CdSync(0, gCdResult);
    CdInit();
}

s32 waitCdRead(void) {
    s16 frames;
    s16 status;

    frames = 0;
retry:
    status = CdReadSync(1, 0);
    if (status == 0) {
        return 1;
    }
    if (status == -1) {
        return 0;
    }
    VSync(0);
    if (++frames < 601) {
        goto retry;
    }
    printf("Time Out\n");
    return 0;
}

typedef struct {
    u32 pc0;
    u32 gp0;
    u32 t_addr;
    u32 t_size;
    u32 d_addr;
    u32 d_size;
    u32 b_addr;
    u32 b_size;
    u32 s_addr;
    u32 s_size;
    u32 sp, fp, gp, ret, base;
} EXEC;

typedef struct {
    char key[8];
    u32 text;
    u32 data;
    EXEC exec;
    char title[60];
} XF_HDR;

extern XF_HDR gNextExeHeader;

extern int CdControlB(unsigned char com, unsigned char *param, unsigned char *result);

typedef struct {
    u8 data[sizeof(XF_HDR)];
} ExeFile;

int loadNextExe(void) {
    CdlFILE file = *(CdlFILE *)0x80012804;
    u32 *p;

    printf("File at %d,%d,%d,%d\n", file.pos.minute, file.pos.second, file.pos.track, file.pos.sector);
    if (CdControlB(2, (u8 *)&file.pos, 0) == 0) {
        return 0;
    }
    if (CdRead(1, (u32 *)0x80013000, 0x80) == 0) {
        return 0;
    }
    if ((s16)waitCdRead() == 0) {
        return 0;
    }
    *(ExeFile *)&gNextExeHeader = *(ExeFile *)0x80013000;
    CdIntToPos(CdPosToInt(&file.pos) + 1, &file.pos);
    if (gNextExeHeader.exec.t_addr != 0x80013000) {
        return 0;
    }
    printf("T addr: %x, clear to %x.\n", gNextExeHeader.exec.t_addr, gNextExeHeader.exec.s_addr);
    for (p = (u32 *)gNextExeHeader.exec.t_addr; p < (u32 *)gNextExeHeader.exec.s_addr; p++) {
        *p = 0;
    }
    printf("Reloading whole file.\n");
    if (CdControlB(2, (u8 *)&file.pos, 0) == 0) {
        return 0;
    }
    printf("About to read whole file ... \n");
    if (CdRead((gNextExeHeader.exec.t_size + 0x7FF) >> 11, (u32 *)gNextExeHeader.exec.t_addr, 0x80) == 0) {
        return 0;
    }
    if ((s16)waitCdRead() == 0) {
        return 0;
    }
    printf("Loaded\n");
    return 1;
}

INCLUDE_SDATA("asm/dh3/nonmatchings/engine/exe_load", D_800B5A9C);
INCLUDE_SDATA("asm/dh3/nonmatchings/engine/exe_load", gPadSlot);
INCLUDE_SDATA("asm/dh3/nonmatchings/engine/exe_load", gPadIntRP);
INCLUDE_SDATA("asm/dh3/nonmatchings/engine/exe_load", D_800B5AB8);
INCLUDE_SDATA("asm/dh3/nonmatchings/engine/exe_load", D_800B5ABC);
INCLUDE_SDATA("asm/dh3/nonmatchings/engine/exe_load", D_800B5AC0);
INCLUDE_SDATA("asm/dh3/nonmatchings/engine/exe_load", gPadEnabled);
INCLUDE_SDATA("asm/dh3/nonmatchings/engine/exe_load", gPadUnusedReset);
INCLUDE_SDATA("asm/dh3/nonmatchings/engine/exe_load", gPadUnusedInit);
INCLUDE_SDATA("asm/dh3/nonmatchings/engine/exe_load", gPadRecvBuf);
INCLUDE_SDATA("asm/dh3/nonmatchings/engine/exe_load", D_800B5AD8);
INCLUDE_SDATA("asm/dh3/nonmatchings/engine/exe_load", gPadSendBuf);
INCLUDE_SDATA("asm/dh3/nonmatchings/engine/exe_load", D_800B5AE0);
INCLUDE_SDATA("asm/dh3/nonmatchings/engine/exe_load", gPadRecvSize);
INCLUDE_SDATA("asm/dh3/nonmatchings/engine/exe_load", D_800B5AE8);
INCLUDE_SDATA("asm/dh3/nonmatchings/engine/exe_load", gPadSendSize);
INCLUDE_SDATA("asm/dh3/nonmatchings/engine/exe_load", D_800B5AF0);
INCLUDE_SDATA("asm/dh3/nonmatchings/engine/exe_load", gGunLines);
INCLUDE_SDATA("asm/dh3/nonmatchings/engine/exe_load", gGunDots);
INCLUDE_SDATA("asm/dh3/nonmatchings/engine/exe_load", gGunLineBase);
INCLUDE_SDATA("asm/dh3/nonmatchings/engine/exe_load", gGunBuf);
INCLUDE_SDATA("asm/dh3/nonmatchings/engine/exe_load", D_800B5B70);
INCLUDE_SDATA("asm/dh3/nonmatchings/engine/exe_load", gGunCount);
INCLUDE_SDATA("asm/dh3/nonmatchings/engine/exe_load", D_800B5B78);
INCLUDE_SDATA("asm/dh3/nonmatchings/engine/exe_load", gGunSelected);
INCLUDE_SDATA("asm/dh3/nonmatchings/engine/exe_load", gGunSend0);
INCLUDE_SDATA("asm/dh3/nonmatchings/engine/exe_load", gGunMachine);
INCLUDE_SDATA("asm/dh3/nonmatchings/engine/exe_load", gGunDotSamples);
INCLUDE_SDATA("asm/dh3/nonmatchings/engine/exe_load", gGunLineSamples);
INCLUDE_SDATA("asm/dh3/nonmatchings/engine/exe_load", gGunSampleCount);
INCLUDE_SDATA("asm/dh3/nonmatchings/engine/exe_load", gGunMode);
INCLUDE_SDATA("asm/dh3/nonmatchings/engine/exe_load", D_800B5C74);
INCLUDE_SDATA("asm/dh3/nonmatchings/engine/exe_load", gGunMaxSamples);
INCLUDE_SDATA("asm/dh3/nonmatchings/engine/exe_load", gCardEventEnd);
INCLUDE_SDATA("asm/dh3/nonmatchings/engine/exe_load", gCardEventError);
INCLUDE_SDATA("asm/dh3/nonmatchings/engine/exe_load", gCardEventTimeout);
INCLUDE_SDATA("asm/dh3/nonmatchings/engine/exe_load", gCardEventNew);
INCLUDE_SDATA("asm/dh3/nonmatchings/engine/exe_load", gCardHwEventEnd);
INCLUDE_SDATA("asm/dh3/nonmatchings/engine/exe_load", gCardHwEventError);
INCLUDE_SDATA("asm/dh3/nonmatchings/engine/exe_load", gCardHwEventTimeout);
INCLUDE_SDATA("asm/dh3/nonmatchings/engine/exe_load", gCardHwEventNew);
INCLUDE_SDATA("asm/dh3/nonmatchings/engine/exe_load", D_800B5CC0);
INCLUDE_SDATA("asm/dh3/nonmatchings/engine/exe_load", gScore);
INCLUDE_SDATA("asm/dh3/nonmatchings/engine/exe_load", gLoadProgressShown);
INCLUDE_SDATA("asm/dh3/nonmatchings/engine/exe_load", gHeliModel);
INCLUDE_SDATA("asm/dh3/nonmatchings/engine/exe_load", gSafetyLeft);
INCLUDE_SDATA("asm/dh3/nonmatchings/engine/exe_load", gPadClearVblank);
INCLUDE_SDATA("asm/dh3/nonmatchings/engine/exe_load", gMovieImageSum);
INCLUDE_SDATA("asm/dh3/nonmatchings/engine/exe_load", gGteP);

void resetCd(void) {
    u8 result[8];

    CdSync(0, result);
    CdControl(10, 0, result);
    CdSync(0, result);
}

extern int loadNextExe(void);
extern long Exec(EXEC *exec, long argc, char **argv);

void runNextExe(s16 next) {
    s32 *index = (s32 *)0x80012800;
    s32 i;

    ResetCallback();
    resetCd();
    CdInit();
    while (1) {
        if (loadNextExe()) {
            printf("Executing\n");
            VSyncCallback(0);
            for (i = 59; i != -1; i--) {
                VSync(0);
            }
            flushICache();
            resetCd();
            ResetGraph(3);
            PadStop();
            gNextExeHeader.exec.s_addr = 0x8001D4F0;
            gNextExeHeader.exec.s_size = 0;
            *index = next;
            EnterCriticalSection();
            Exec(&gNextExeHeader.exec, 0, 0);
            printf("Back again\n");
        }
        CdReset(0);
    }
}

void runNextExe(s16 arg0);

void startNextExe(s16 arg0) {
    runNextExe(arg0);
}
