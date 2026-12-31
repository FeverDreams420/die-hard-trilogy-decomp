#include "common.h"
#include "psyq/libcd.h"
#include "psyq/libetc.h"
#include "psyq/libgpu.h"
#include "psyq/stdio.h"
#include "task.h"
#include "dh2/dh2.h"
#include "dh2/engine/exe_load.h"

u16 gButtonMaps[] = {
    1, 2, 4, 8, 16, 32, 64, 128, 256, 0, 0, 2048, 4096, 8192, 16384, 32768,
    3, 3, 12, 12, 128, 32, 3, 64, 256, 0, 0, 2048, 4096, 8192, 16384, 32768,
    3, 3, 12, 12, 128, 32, 3, 64, 256, 0, 0, 2048, 16384, 8192, 4096, 32768,
    1, 2, 4, 8, 16, 32, 64, 128, 256, 0, 0, 2048, 4096, 8192, 16384, 32768,
    1, 2, 16, 16, 32, 128, 64, 12, 256, 0, 0, 2048, 4096, 8192, 16384, 32768,
    128, 64, 8, 8, 16, 2, 32, 1, 256, 0, 0, 2048, 4096, 8192, 16384, 32768,
    0, 64, 16384, 0, 64, 0, 16448, 0, 16448, 64, 16384, 64,
};

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A1FE4);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A1FE8);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A1FEC);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A1FF0);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A200C);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2190);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gSpuTransferAddr);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gSpuRegs);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A219C);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A21A0);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A21A4);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A21A8);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A21AC);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gSpuTransMode);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A21B4);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A21B8);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gSpuAddrShift);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A21C0);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A21C4);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gSpuTransferDone);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gSpuTransferCallback);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A21D0);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A21D4);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A21E4);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gSpuDmaSource);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gSpuDmaBlocks);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gSpuStartState);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gSpuTransferMode);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A21F8);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gSpuReverbAreaOn);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gSpuReverbAreaAddr);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gSpuReverbMode);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gSpuReverbDepthLeft);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gSpuReverbDelay);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gSpuReverbFeedback);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gSpuCentreNotes);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gSpuEvDma);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gSpuKeyStat);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2250);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gSpuStarted);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gSpuMallocMax);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gSpuMallocUsed);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gSpuMemList);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2660);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gSpuReverbParams);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gCdReadCallback);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gCdReadState);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2960);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2964);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2968);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A296C);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2970);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2974);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2978);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A297C);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2980);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2984);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2988);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gLibCdSyncCallback);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gLibCdReadyCallback);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gLibCdDebug);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gLibCdStatus);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2A1C);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2A20);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gLibCdLastPos);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gLibCdMode);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gCdComNames);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gCdIntrNames);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2ACC);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2B4C);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2BCC);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2C4C);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gLibCdTestParmNum);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gCdReg0);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gCdReg1);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gCdReg2);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gCdReg3);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gCdComDelay);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gCdSpuRegs);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2CE4);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2CE8);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gCdBusDelay);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gCdDmaEnable);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gCdDmaAddr);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gCdDmaCount);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gCdDmaCtrl);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gStCdReg0);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gStCdReg2);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gStCdReg3);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gStCdDelayReg);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gStComDelayReg);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gStDpcrReg);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gStDicrReg);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gStMdecOutDmaCtrl);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gStCdDmaCtrl);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gStreamIntrResult);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gIrqRegs);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gRcntRegs);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gRcntIrqMasks);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gVideoMode);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gIntrState);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2E04);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2E30);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2E34);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2E3C);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A3E68);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gCallbackFuncs);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gIrqStatReg);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gIntrMaskReg);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gDpcrReg);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A3E98);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gDicrReg);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gDmaCallbacks);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A3EC0);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gVSyncCallbacks);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gVSyncCount);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gRcnt1ModeReg);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A3EEC);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A3EF0);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A3EF4);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A3EF8);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A3EFC);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gGpuFuncs);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gGpuPrintf);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gGpuEnv);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A3F48);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A3F4C);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gGpuSyncCallback);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gCurDrawEnv);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gCurDispEnv);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A3FB4);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A3FB8);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A3FBC);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A3FC0);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A3FC4);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A3FD8);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gMoveImagePacket);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A3FF4);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A3FF8);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A3FFC);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gOTagEnd);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gGpuDataReg);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gGpuStatusReg);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gGpuDmaAddr);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gGpuDmaCount);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gGpuDmaCtrl);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gOtcDmaAddr);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gOtcDmaCount);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gOtcDmaCtrl);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gGpuDmaEnable);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A4038);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A403C);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A4040);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A4048);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A404C);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A4050);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A4054);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A4058);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gGpuTimeoutVblank);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gGpuTimeoutPolls);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gFontStreams);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A4074);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A4080);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A4084);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A4088);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A408C);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A4090);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gFontCount);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gDumpFont);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gFontImage);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gFontSpriteCount);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gHexDigits);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A4BF4);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A4C00);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A4C04);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A4E84);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A4F04);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A4F14);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gMdecQuantTable);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gDctQuantY);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gDctQuantC);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gMdecCosTable);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gDctCosTable);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gMdecInDmaAddr);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gMdecInDmaCount);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gMdecInDmaCtrl);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gMdecOutDmaAddr);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gMdecOutDmaCount);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gMdecOutDmaCtrl);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gMdecDataReg);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gMdecStatusReg);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gMdecDmaEnable);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A59D8);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800B59D8);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gPrintSpecInit);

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
