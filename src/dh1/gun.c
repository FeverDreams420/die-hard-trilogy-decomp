#include "common.h"

INCLUDE_ASM("asm/dh1/nonmatchings/gun", GUN_OBJ_0);

INCLUDE_ASM("asm/dh1/nonmatchings/gun", GUN_OBJ_18);

INCLUDE_ASM("asm/dh1/nonmatchings/gun", GUN_OBJ_8C);

INCLUDE_ASM("asm/dh1/nonmatchings/gun", GUN_OBJ_C8);

INCLUDE_ASM("asm/dh1/nonmatchings/gun", GUN_OBJ_5D0);

INCLUDE_ASM("asm/dh1/nonmatchings/gun", GUN_OBJ_6E4);

INCLUDE_ASM("asm/dh1/nonmatchings/gun", ResetGun);

INCLUDE_ASM("asm/dh1/nonmatchings/gun", InitGun);

INCLUDE_ASM("asm/dh1/nonmatchings/gun", StartGun);

INCLUDE_ASM("asm/dh1/nonmatchings/gun", StopGun);

INCLUDE_ASM("asm/dh1/nonmatchings/gun", SelectGun);

INCLUDE_ASM("asm/dh1/nonmatchings/gun", GUN_OBJ_970);

INCLUDE_ASM("asm/dh1/nonmatchings/gun", GUN_OBJ_9EC);

INCLUDE_ASM("asm/dh1/nonmatchings/gun", InitPAD);

INCLUDE_ASM("asm/dh1/nonmatchings/gun", SendPAD);

INCLUDE_ASM("asm/dh1/nonmatchings/gun", StartPAD);

INCLUDE_ASM("asm/dh1/nonmatchings/gun", StopPAD);

INCLUDE_ASM("asm/dh1/nonmatchings/gun", GUN_OBJ_BAC);

INCLUDE_ASM("asm/dh1/nonmatchings/gun", GUN_OBJ_BBC);

INCLUDE_ASM("asm/dh1/nonmatchings/gun", _InitGun);

INCLUDE_ASM("asm/dh1/nonmatchings/gun", _ExitGun);

INCLUDE_ASM("asm/dh1/nonmatchings/gun", _check_gun_flag);

INCLUDE_ASM("asm/dh1/nonmatchings/gun", _clear_gun_flag);

INCLUDE_ASM("asm/dh1/nonmatchings/gun", NEWGUN_OBJ_188);

INCLUDE_ASM("asm/dh1/nonmatchings/gun", NEWGUN_OBJ_198);

INCLUDE_ASM("asm/dh1/nonmatchings/gun", NEWGUN_OBJ_19C);

INCLUDE_ASM("asm/dh1/nonmatchings/gun", NEWGUN_OBJ_1A8);

INCLUDE_ASM("asm/dh1/nonmatchings/gun", read_gun_v);

INCLUDE_ASM("asm/dh1/nonmatchings/gun", read_gun_h);

void func_8001E294(void) {
}

// HANDWRITTEN: the original is assembly (src/dh1/asm/NEWGUN_OBJ_1CC.s); the C is for the port.
// After taking a sample the original returns from the exception itself instead of returning
// to the BIOS handler.
#ifndef NON_MATCHING
INCLUDE_ASM("src/dh1/asm", NEWGUN_OBJ_1CC);
#else
extern s32 D_800A2E70;       /* mode passed to _InitGun */
extern s32 D_800A2E78;       /* samples wanted, passed to _InitGun */
extern s32 D_800A2E6C;       /* samples taken */
extern s16 D_800A2DAC[];     /* dot count of each sample */
extern s16 D_800A2E0C[];     /* line count of each sample */
extern s32 NEWGUN_OBJ_338[]; /* [0]: dot count latched by NEWGUN_OBJ_2FC */

void NEWGUN_OBJ_1CC(void) {
    s32 n;
    s16 line;

    if (D_800A2E70 != 1) {
        if (!(*(volatile u32 *)0x1F802030 & 2)) {
            return;
        }
        *(volatile u32 *)0x1F802030 = 2;
    }
    if (!(*(volatile u32 *)0x1F801070 & 0x400)) { /* I_STAT: IRQ 10, lightpen */
        return;
    }
    *(volatile u32 *)0x1F801070 = ~0x400;
    if (!(*(volatile u32 *)0x1F801074 & 0x400)) { /* I_MASK */
        return;
    }
    n = D_800A2E6C;
    D_800A2DAC[n] = NEWGUN_OBJ_338[0];
    do {
        line = *(volatile s16 *)0x1F801110; /* timer 1 count */
    } while (line != *(volatile s16 *)0x1F801110);
    D_800A2E0C[n] = line;
    D_800A2E6C = n + 1;
    if (D_800A2E6C >= D_800A2E78) {
        *(volatile u32 *)0x1F801074 &= ~0x400;
    }
    *(volatile u32 *)0x1F801070 = ~0x400;
}
#endif

// HANDWRITTEN: the original is assembly (src/dh1/asm/NEWGUN_OBJ_2EC.s); the C is for the port.
// The original is never called: _InitGun copies it over the exception vector at 0x80000080.
#ifndef NON_MATCHING
INCLUDE_ASM("src/dh1/asm", NEWGUN_OBJ_2EC);
#else
void NEWGUN_OBJ_2FC(void);

void NEWGUN_OBJ_2EC(void) {
    NEWGUN_OBJ_2FC();
}
#endif

// HANDWRITTEN: the original is assembly (src/dh1/asm/NEWGUN_OBJ_2FC.s); the C is for the port.
// The original saves and restores v0 and then runs on into the saved exception vector.
#ifndef NON_MATCHING
INCLUDE_ASM("src/dh1/asm", NEWGUN_OBJ_2FC);
#else
extern s32 NEWGUN_OBJ_338[];

void NEWGUN_OBJ_2FC(void) {
    NEWGUN_OBJ_338[0] = *(volatile s16 *)0x1F801100; /* timer 0 count */
}
#endif

INCLUDE_ASM("asm/dh1/nonmatchings/gun", NEWGUN_OBJ_328);

INCLUDE_ASM("asm/dh1/nonmatchings/gun", NEWGUN_OBJ_338);

INCLUDE_ASM("asm/dh1/nonmatchings/gun", check_machine);
