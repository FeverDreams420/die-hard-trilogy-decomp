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

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A1F0C);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A1FE4);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A1FE8);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A1FEC);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A1FF0);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A200C);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2190);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2194);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2198);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A219C);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A21A0);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A21A4);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A21A8);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A21AC);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A21B0);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A21B4);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A21B8);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A21BC);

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

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2248);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A224C);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2250);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2650);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2654);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2658);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A265C);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2660);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A26B0);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2958);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A295C);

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

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2A08);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2A0C);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2A14);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2A18);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2A1C);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2A20);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2A24);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2A28);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2A2C);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2AAC);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2ACC);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2B4C);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2BCC);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2C4C);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2CB0);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2CCC);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2CD0);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2CD4);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2CD8);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2CDC);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2CE0);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2CE4);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2CE8);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2D00);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2D04);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2D08);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2D0C);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A2D10);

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

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A3E88);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A3E8C);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A3E90);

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

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A3F3C);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A3F40);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A3F44);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A3F48);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A3F4C);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A3F50);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A3F54);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A3FB0);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A3FB4);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A3FB8);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A3FBC);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A3FC0);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A3FC4);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A3FD8);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A3FEC);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A3FF4);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A3FF8);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A3FFC);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A4000);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A4014);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A4018);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A401C);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A4020);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A4024);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A4028);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A402C);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A4030);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A4034);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A4038);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A403C);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A4040);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A4048);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A404C);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A4050);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A4054);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A4058);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A405C);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A4060);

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

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A5094);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A5098);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A50D8);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A5118);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A511C);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A519C);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A51A0);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A51A4);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A51A8);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A51AC);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A51B0);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A51CC);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A51D0);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A51D4);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800A59D8);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800B59D8);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/exe_load", D_800B61D8);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B67F0);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B67F8);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6808);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6810);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6814);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6818);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B681C);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6820);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6828);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B682C);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6830);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6834);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6838);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B683C);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6840);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6844);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6848);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B684C);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B68B8);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B68BC);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B68C0);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B68C8);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B68CC);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B68D0);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B68D4);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B68D8);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B68E0);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B68EC);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6908);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6968);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B69C8);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B69CC);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B69D0);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B69D4);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B69E0);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B69E8);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B69EA);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B69F0);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B69F2);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6A10);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6A18);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6A20);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6A28);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6A30);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6A38);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6A40);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6A48);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6A54);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6A64);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6A6C);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6A74);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6A7C);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6A80);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6A88);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6A90);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6A98);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6AA0);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6AD8);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6AE8);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6AF8);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6B00);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6B08);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6B10);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6B18);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6B20);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6B28);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6B30);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6B40);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6B48);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6B50);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6B58);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6B60);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6B68);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6B70);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6B78);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6B80);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6B88);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6B90);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6B98);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6BA8);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6BB0);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6BB4);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6BC0);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6BC8);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6BD8);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6BE0);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6BF0);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6C00);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6C10);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6C18);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6C20);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6C28);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6C2C);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6C30);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6C38);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6C40);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6C44);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6C48);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6C50);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6C58);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6C60);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6C64);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6C68);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6C70);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6C80);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6C88);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6C90);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6C98);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6C9C);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6CA0);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6CA8);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6CB0);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6CB8);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6CC0);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6CC8);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6CD0);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6CE0);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6CF0);

INCLUDE_SDATA("asm/dh2/nonmatchings/engine/exe_load", D_800B6CF8);

extern u16 D_800A1F0C[];

u16 func_80078988(u16 bits, s16 idx) {
    u16 *tbl = &D_800A1F0C[idx * 16];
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
extern u8 D_800B6D00[];

void func_800789FC(void) {
    printf(D_80088AC8);
    CdSync(0, D_800B6D00);
    CdControl(0xA, 0, D_800B6D00);
    CdSync(0, D_800B6D00);
    CdInit();
}

extern char D_80088AD4[];

s32 func_80078A60(void) {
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

extern XF_HDR D_801F7740;

extern int CdControlB(unsigned char com, unsigned char *param, unsigned char *result);
extern char D_80088AE0[];
extern char D_80088AF8[];
extern char D_80088B14[];
extern char D_80088B2C[];
extern char D_800B67F0[];

typedef struct {
    u8 data[sizeof(XF_HDR)];
} Unk80078AE4;

int func_80078AE4(void) {
    CdlFILE file = *(CdlFILE *)0x80012804;
    u32 *p;

    printf(D_80088AE0, file.pos.minute, file.pos.second, file.pos.track, file.pos.sector);
    if (CdControlB(2, (u8 *)&file.pos, 0) == 0) {
        return 0;
    }
    if (CdRead(1, (u32 *)0x80013000, 0x80) == 0) {
        return 0;
    }
    if ((s16)func_80078A60() == 0) {
        return 0;
    }
    *(Unk80078AE4 *)&D_801F7740 = *(Unk80078AE4 *)0x80013000;
    CdIntToPos(CdPosToInt(&file.pos) + 1, &file.pos);
    if (D_801F7740.exec.t_addr != 0x80013000) {
        return 0;
    }
    printf(D_80088AF8, D_801F7740.exec.t_addr, D_801F7740.exec.s_addr);
    for (p = (u32 *)D_801F7740.exec.t_addr; p < (u32 *)D_801F7740.exec.s_addr; p++) {
        *p = 0;
    }
    printf(D_80088B14);
    if (CdControlB(2, (u8 *)&file.pos, 0) == 0) {
        return 0;
    }
    printf(D_80088B2C);
    if (CdRead((D_801F7740.exec.t_size + 0x7FF) >> 11, (u32 *)D_801F7740.exec.t_addr, 0x80) == 0) {
        return 0;
    }
    if ((s16)func_80078A60() == 0) {
        return 0;
    }
    printf(D_800B67F0);
    return 1;
}

void func_80078D70(void) {
    u8 result[8];

    CdSync(0, result);
    CdControl(10, 0, result);
    CdSync(0, result);
}

extern char D_80088B4C[];
extern char D_80088B58[];
extern int func_80078AE4(void);
extern long Exec(EXEC *exec, long argc, char **argv);

void func_80078DB0(s16 next) {
    s32 *index = (s32 *)0x80012800;
    s32 i;

    ResetCallback();
    func_80078D70();
    CdInit();
    while (1) {
        if (func_80078AE4()) {
            printf(D_80088B4C);
            VSyncCallback(0);
            for (i = 59; i != -1; i--) {
                VSync(0);
            }
            func_800739C0();
            func_80078D70();
            ResetGraph(3);
            PadStop();
            D_801F7740.exec.s_addr = 0x8001D4F0;
            D_801F7740.exec.s_size = 0;
            *index = next;
            func_8007FD1C();
            Exec(&D_801F7740.exec, 0, 0);
            printf(D_80088B58);
        }
        CdReset(0);
    }
}

void func_80078DB0(s16 arg0);

void func_80078EBC(s16 arg0) {
    func_80078DB0(arg0);
}
