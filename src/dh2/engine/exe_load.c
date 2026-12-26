#include "common.h"
#include "psyq/libcd.h"
#include "psyq/libetc.h"
#include "psyq/libgpu.h"
#include "psyq/stdio.h"
#include "task.h"
#include "dh2/dh2.h"
#include "dh2/engine/exe_load.h"

INCLUDE_RODATA("asm/dh2/nonmatchings/engine/exe_load", D_80088AC8);

INCLUDE_RODATA("asm/dh2/nonmatchings/engine/exe_load", D_80088AD4);

INCLUDE_RODATA("asm/dh2/nonmatchings/engine/exe_load", D_80088AE0);

INCLUDE_RODATA("asm/dh2/nonmatchings/engine/exe_load", D_80088AF8);

INCLUDE_RODATA("asm/dh2/nonmatchings/engine/exe_load", D_80088B14);

INCLUDE_RODATA("asm/dh2/nonmatchings/engine/exe_load", D_80088B2C);

INCLUDE_RODATA("asm/dh2/nonmatchings/engine/exe_load", D_80088B4C);

INCLUDE_RODATA("asm/dh2/nonmatchings/engine/exe_load", D_80088B58);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gButtonMaps);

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

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A21C8);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A21CC);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A21D0);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A21D4);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A21E4);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A21E8);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A21EC);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A21F0);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A21F4);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A21F8);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A21FC);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2200);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2208);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A220C);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2210);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2214);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2218);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gSpuEvDma);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gSpuKeyStat);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2250);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2650);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2654);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2658);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gSpuMemList);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2660);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A26B0);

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

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2A2C);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2AAC);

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

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2D24);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2D2C);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2D30);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2D34);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2D38);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2D3C);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2D40);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2D44);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2D54);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2D6C);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2DE4);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2DE8);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2DEC);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2DFC);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2E00);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2E04);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2E30);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2E34);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2E3C);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A3E68);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gCallbackFuncs);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A3E8C);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gIntrMaskReg);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A3E94);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A3E98);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A3E9C);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A3EA0);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A3EC0);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A3EC4);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A3EE4);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A3EE8);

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

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A3F54);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A3FB0);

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

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A4064);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A4074);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A4080);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A4084);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A4088);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A408C);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A4090);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A41E4);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A41E8);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A41EC);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A4BEC);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A4BF0);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A4BF4);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A4C00);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A4C04);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A4E84);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A4F04);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A4F14);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gMdecQuantTable);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A5098);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A50D8);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", gMdecCosTable);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A511C);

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

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800B61D8);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B67F0);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B67F8);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gPadSlot);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gPadIntRP);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6814);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6818);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B681C);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gPadEnabled);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gPadUnusedReset);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gPadUnusedInit);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gPadRecvBuf);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6834);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gPadSendBuf);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B683C);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gPadRecvSize);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6844);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gPadSendSize);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B684C);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gGunLines);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gGunDots);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gGunLineBase);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gGunBuf);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B68CC);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gGunCount);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B68D4);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gGunSelected);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gGunSend0);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gGunMachine);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gGunDotSamples);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gGunLineSamples);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gGunSampleCount);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gGunMode);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B69D0);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gGunMaxSamples);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gCdPos);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gEditTimer);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B69EA);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gPcFileSlot);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B69F2);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gCardEventEnd);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gCardEventError);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gCardEventTimeout);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gCardEventNew);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gCardHwEventEnd);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gCardHwEventError);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gCardHwEventTimeout);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gCardHwEventNew);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6A54);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gLoadProgressShown);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gScore);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gLastDeathSound);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gPadClearVblank);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gMovieImageSum);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gCopySize);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gGteP);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gRouteOpCount);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gGameMode);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6AD8);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gCopySrc);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gLogoState);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gAlertTimer);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gLoadState);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6B10);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gCdFirstLoad);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6B20);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gRawFT4Start);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gPadReadCount);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gOpMenuLength);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gNextTaskId);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gCdDoneDelay);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6B58);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6B60);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gDebugFont3);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gPadTypes);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gCdLoadingFile);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gBodyOt);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gEnemiesKilled);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gNextRawFT4);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6B98);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gScreenSum);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gLogoCameraPos);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6BB4);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6BC0);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gLevelPack);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gScreenCenterX);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gScreenCenterY);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gActorCount);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gTitleTimer);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gLoadProgress);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6C18);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gJustFired);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gMapViewPos);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6C2C);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gSoundsLoaded);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6C38);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gPadBuffer0);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gPadBuffer1);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gPendingScore);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gVoiceIndex);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gGrenadesUntilSpeech);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gTaskArgs);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6C64);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6C68);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gRandSeed);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gAutoZoom);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6C88);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gCameraPathId);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gModelRot);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6C9C);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gEditStep);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6CA8);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gHealth);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gMovieFramesLeft);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gRockets);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gFrameCount);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6CD0);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gQuitRequested);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gEditPath);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", gPadPressedBuf);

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

extern char D_80088AC8[];
extern u8 gCdResult[];

void resetCdDrive(void) {
    printf(D_80088AC8);
    CdSync(0, gCdResult);
    CdControl(0xA, 0, gCdResult);
    CdSync(0, gCdResult);
    CdInit();
}

extern char D_80088AD4[];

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
    printf(D_80088AD4);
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
extern char D_80088AE0[];
extern char D_80088AF8[];
extern char D_80088B14[];
extern char D_80088B2C[];
extern char D_800B67F0[];

typedef struct {
    u8 data[sizeof(XF_HDR)];
} Unk80078AE4;

int loadNextExe(void) {
    CdlFILE file = *(CdlFILE *)0x80012804;
    u32 *p;

    printf(D_80088AE0, file.pos.minute, file.pos.second, file.pos.track, file.pos.sector);
    if (CdControlB(2, (u8 *)&file.pos, 0) == 0) {
        return 0;
    }
    if (CdRead(1, (u32 *)0x80013000, 0x80) == 0) {
        return 0;
    }
    if ((s16)waitCdRead() == 0) {
        return 0;
    }
    *(Unk80078AE4 *)&gNextExeHeader = *(Unk80078AE4 *)0x80013000;
    CdIntToPos(CdPosToInt(&file.pos) + 1, &file.pos);
    if (gNextExeHeader.exec.t_addr != 0x80013000) {
        return 0;
    }
    printf(D_80088AF8, gNextExeHeader.exec.t_addr, gNextExeHeader.exec.s_addr);
    for (p = (u32 *)gNextExeHeader.exec.t_addr; p < (u32 *)gNextExeHeader.exec.s_addr; p++) {
        *p = 0;
    }
    printf(D_80088B14);
    if (CdControlB(2, (u8 *)&file.pos, 0) == 0) {
        return 0;
    }
    printf(D_80088B2C);
    if (CdRead((gNextExeHeader.exec.t_size + 0x7FF) >> 11, (u32 *)gNextExeHeader.exec.t_addr, 0x80) == 0) {
        return 0;
    }
    if ((s16)waitCdRead() == 0) {
        return 0;
    }
    printf(D_800B67F0);
    return 1;
}

void resetCd(void) {
    u8 result[8];

    CdSync(0, result);
    CdControl(10, 0, result);
    CdSync(0, result);
}

extern char D_80088B4C[];
extern char D_80088B58[];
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
            printf(D_80088B4C);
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
            printf(D_80088B58);
        }
        CdReset(0);
    }
}

void runNextExe(s16 arg0);

void startNextExe(s16 arg0) {
    runNextExe(arg0);
}
