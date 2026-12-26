#include "common.h"
#include "psyq/libcd.h"
#include "psyq/libetc.h"
#include "psyq/libgpu.h"
#include "psyq/stdio.h"
#include "task.h"
#include "dh3/engine/exe_load.h"

INCLUDE_RODATA("asm/dh3/nonmatchings/engine/exe_load", D_8008703C);

INCLUDE_RODATA("asm/dh3/nonmatchings/engine/exe_load", D_80087048);

INCLUDE_RODATA("asm/dh3/nonmatchings/engine/exe_load", D_80087054);

INCLUDE_RODATA("asm/dh3/nonmatchings/engine/exe_load", D_8008706C);

INCLUDE_RODATA("asm/dh3/nonmatchings/engine/exe_load", D_80087088);

INCLUDE_RODATA("asm/dh3/nonmatchings/engine/exe_load", D_800870A0);

INCLUDE_RODATA("asm/dh3/nonmatchings/engine/exe_load", D_800870C0);

INCLUDE_RODATA("asm/dh3/nonmatchings/engine/exe_load", D_800870CC);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gButtonMaps);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009DE74);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009DE78);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009DE7C);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009DE80);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009DE9C);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009E020);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gSpuTransferAddr);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009E028);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009E02C);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009E030);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009E034);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009E038);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009E03C);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009E040);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009E044);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009E048);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gSpuAddrShift);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009E050);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009E054);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009E058);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009E05C);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009E060);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009E064);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009E074);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009E078);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009E07C);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009E080);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009E084);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009E088);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009E08C);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009E090);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009E098);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009E09C);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009E0A0);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009E0A4);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009E0A8);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009E0D8);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009E0DC);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009E0E0);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009E4E0);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009E4E4);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009E4E8);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009E4EC);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009E4F0);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009E540);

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

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009E818);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gLibCdSyncCallback);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gLibCdReadyCallback);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gLibCdDebug);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gLibCdStatus);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009E8AC);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009E8B0);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gLibCdLastPos);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gLibCdMode);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009E8BC);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009E93C);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009E95C);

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

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009EB74);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009EB78);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gCdBusDelay);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gCdDmaEnable);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gCdDmaAddr);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gCdDmaCount);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gCdDmaCtrl);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009EBB4);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009EBBC);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009EBC0);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009EBC4);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009EBC8);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009EBCC);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009EBD0);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009EBD4);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009EBE4);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009EBFC);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009EC74);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009EC78);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009EC7C);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009EC8C);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009EC90);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009EC94);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009ECC0);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009ECC4);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009ECCC);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009FCF8);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gCallbackFuncs);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009FD1C);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gIntrMaskReg);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009FD24);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009FD28);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009FD2C);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009FD30);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009FD50);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009FD54);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009FD74);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009FD78);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009FD7C);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009FD80);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009FD84);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009FD88);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009FD8C);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gGpuFuncs);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gGpuPrintf);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gGpuEnv);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009FDD8);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009FDDC);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gGpuSyncCallback);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009FDE4);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009FE40);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009FE44);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009FE48);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009FE4C);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009FE50);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009FE54);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009FE68);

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

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009FEC8);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009FECC);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009FED0);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009FED8);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009FEDC);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009FEE0);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009FEE4);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_8009FEE8);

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

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_800A4398);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_800A43D8);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", gMdecCosTable);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_800A441C);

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

INCLUDE_DATA("asm/dh3/nonmatchings/engine/exe_load", D_800B54D8);

INCLUDE_SDATA("asm/dh3/nonmatchings/engine/exe_load", D_800B5A94);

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

extern u16 gButtonMaps[];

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

extern char D_8008703C[];
extern u8 gCdResult[];

void resetCdDrive(void) {
    printf(D_8008703C);
    CdSync(0, gCdResult);
    CdControl(0xA, 0, gCdResult);
    CdSync(0, gCdResult);
    CdInit();
}

extern char D_80087048[];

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
    printf(D_80087048);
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
extern char D_80087054[];
extern char D_8008706C[];
extern char D_80087088[];
extern char D_800870A0[];
extern char D_800B5A94[];

typedef struct {
    u8 data[sizeof(XF_HDR)];
} Unk80077F2C;

int loadNextExe(void) {
    CdlFILE file = *(CdlFILE *)0x80012804;
    u32 *p;

    printf(D_80087054, file.pos.minute, file.pos.second, file.pos.track, file.pos.sector);
    if (CdControlB(2, (u8 *)&file.pos, 0) == 0) {
        return 0;
    }
    if (CdRead(1, (u32 *)0x80013000, 0x80) == 0) {
        return 0;
    }
    if ((s16)waitCdRead() == 0) {
        return 0;
    }
    *(Unk80077F2C *)&gNextExeHeader = *(Unk80077F2C *)0x80013000;
    CdIntToPos(CdPosToInt(&file.pos) + 1, &file.pos);
    if (gNextExeHeader.exec.t_addr != 0x80013000) {
        return 0;
    }
    printf(D_8008706C, gNextExeHeader.exec.t_addr, gNextExeHeader.exec.s_addr);
    for (p = (u32 *)gNextExeHeader.exec.t_addr; p < (u32 *)gNextExeHeader.exec.s_addr; p++) {
        *p = 0;
    }
    printf(D_80087088);
    if (CdControlB(2, (u8 *)&file.pos, 0) == 0) {
        return 0;
    }
    printf(D_800870A0);
    if (CdRead((gNextExeHeader.exec.t_size + 0x7FF) >> 11, (u32 *)gNextExeHeader.exec.t_addr, 0x80) == 0) {
        return 0;
    }
    if ((s16)waitCdRead() == 0) {
        return 0;
    }
    printf(D_800B5A94);
    return 1;
}

void resetCd(void) {
    u8 result[8];

    CdSync(0, result);
    CdControl(10, 0, result);
    CdSync(0, result);
}

extern char D_800870C0[];
extern char D_800870CC[];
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
            printf(D_800870C0);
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
            printf(D_800870CC);
        }
        CdReset(0);
    }
}

void runNextExe(s16 arg0);

void startNextExe(s16 arg0) {
    runNextExe(arg0);
}
