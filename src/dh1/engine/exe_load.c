#include "common.h"
#include "psyq/libcd.h"
#include "psyq/libetc.h"
#include "psyq/libgpu.h"
#include "psyq/stdio.h"
#include "dh1/psyq.h"
#include "dh1/engine/exe_load.h"
#include "dh1/level/level_load.h"
#include "dh1/main.h"

extern char D_8007B684[];
extern char D_8007B690[];
extern char D_8007B6A8[];
extern char D_8007B6C4[];
extern char D_8007B6DC[];
extern char D_8007B6FC[];
extern char D_8007B708[];

INCLUDE_RODATA("asm/dh1/nonmatchings/engine/exe_load", D_8007B684);

INCLUDE_RODATA("asm/dh1/nonmatchings/engine/exe_load", D_8007B690);

INCLUDE_RODATA("asm/dh1/nonmatchings/engine/exe_load", D_8007B6A8);

INCLUDE_RODATA("asm/dh1/nonmatchings/engine/exe_load", D_8007B6C4);

INCLUDE_RODATA("asm/dh1/nonmatchings/engine/exe_load", D_8007B6DC);

INCLUDE_RODATA("asm/dh1/nonmatchings/engine/exe_load", D_8007B6FC);

INCLUDE_RODATA("asm/dh1/nonmatchings/engine/exe_load", D_8007B708);

s32 func_8006AD2C(void) {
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
    printf(D_8007B684);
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
extern XF_HDR D_801F7F24;

typedef struct {
    u8 data[sizeof(XF_HDR)];
} Unk8006ADB0;

int func_8006ADB0(void) {
    CdlFILE file = *(CdlFILE *)0x80012804;
    u32 *p;

    printf(D_8007B690, file.pos.minute, file.pos.second, file.pos.track, file.pos.sector);
    if (CdControlB(2, (u8 *)&file.pos, 0) == 0) {
        return 0;
    }
    if (CdRead(1, (u32 *)0x80013000, 0x80) == 0) {
        return 0;
    }
    if ((s16)func_8006AD2C() == 0) {
        return 0;
    }
    *(Unk8006ADB0 *)&D_801F7F24 = *(Unk8006ADB0 *)0x80013000;
    CdIntToPos(CdPosToInt(&file.pos) + 1, &file.pos);
    if (D_801F7F24.exec.t_addr != 0x80013000) {
        return 0;
    }
    printf(D_8007B6A8, D_801F7F24.exec.t_addr, D_801F7F24.exec.s_addr);
    for (p = (u32 *)D_801F7F24.exec.t_addr; p < (u32 *)D_801F7F24.exec.s_addr; p++) {
        *p = 0;
    }
    printf(D_8007B6C4);
    if (CdControlB(2, (u8 *)&file.pos, 0) == 0) {
        return 0;
    }
    printf(D_8007B6DC);
    if (CdRead((D_801F7F24.exec.t_size + 0x7FF) >> 11, (u32 *)D_801F7F24.exec.t_addr, 0x80) == 0) {
        return 0;
    }
    if ((s16)func_8006AD2C() == 0) {
        return 0;
    }
    printf("Loaded\n");
    return 1;
}

void func_8006B03C(void) {
    u8 result[8];

    CdSync(0, result);
    CdControl(10, 0, result);
    CdSync(0, result);
}

extern long Exec(EXEC *exec, long argc, char **argv);

void func_8006B07C(s16 next) {
    s32 *index = (s32 *)0x80012800;
    s16 i;

    ResetCallback();
    func_8003E3CC();
    while (1) {
        if (func_8006ADB0()) {
            printf(D_8007B6FC);
            VSyncCallback(0);
            for (i = 0; i < 60; i++) {
                VSync(0);
            }
            flushICache();
            func_8006B03C();
            ResetGraph(3);
            PadStop();
            D_801F7F24.exec.s_addr = 0x8001D4F0;
            D_801F7F24.exec.s_size = 0;
            *index = next;
            func_8006B3C0();
            Exec(&D_801F7F24.exec, 0, 0);
            printf(D_8007B708);
        }
        CdReset(0);
    }
}

void func_8006B188(s16 arg0) {
    func_8006B3E0(0x801FFF00);
    func_8006B07C(arg0);
}

/* The small data of the libraries (PsyQ, then the pad library) follows the game's. */
INCLUDE_SDATA("asm/dh1/nonmatchings/engine/exe_load", D_800A2C9C);

INCLUDE_SDATA("asm/dh1/nonmatchings/engine/exe_load", D_800A2CAC);

INCLUDE_SDATA("asm/dh1/nonmatchings/engine/exe_load", D_800A2CB4);

INCLUDE_SDATA("asm/dh1/nonmatchings/engine/exe_load", D_800A2CB8);

INCLUDE_SDATA("asm/dh1/nonmatchings/engine/exe_load", D_800A2CBC);

INCLUDE_SDATA("asm/dh1/nonmatchings/engine/exe_load", D_800A2CC0);

INCLUDE_SDATA("asm/dh1/nonmatchings/engine/exe_load", D_800A2CC4);

INCLUDE_SDATA("asm/dh1/nonmatchings/engine/exe_load", D_800A2CCC);

INCLUDE_SDATA("asm/dh1/nonmatchings/engine/exe_load", D_800A2CD0);

INCLUDE_SDATA("asm/dh1/nonmatchings/engine/exe_load", D_800A2CD4);

INCLUDE_SDATA("asm/dh1/nonmatchings/engine/exe_load", D_800A2CD8);

INCLUDE_SDATA("asm/dh1/nonmatchings/engine/exe_load", D_800A2CDC);

INCLUDE_SDATA("asm/dh1/nonmatchings/engine/exe_load", D_800A2CE0);

INCLUDE_SDATA("asm/dh1/nonmatchings/engine/exe_load", D_800A2CE4);

INCLUDE_SDATA("asm/dh1/nonmatchings/engine/exe_load", D_800A2CE8);

INCLUDE_SDATA("asm/dh1/nonmatchings/engine/exe_load", D_800A2CEC);

INCLUDE_SDATA("asm/dh1/nonmatchings/engine/exe_load", D_800A2CF0);
