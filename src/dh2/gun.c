#include "common.h"

/*
 * Light-gun and pad library. The GUN_OBJ_*, *PAD and *Gun functions listed with
 * INCLUDE_ASM("src/dh2/lib", ...) were built with another compiler and are kept as
 * assembly source (src/dh2/lib/). The C under each #else is for the port.
 */

/* SIO0, the controller port (0x1F801040) */
typedef struct {
    u8 data;
    u8 pad1[3];
    u16 stat; /* 1: ready to send, 2: byte received */
    u16 pad6;
    u16 mode;
    u16 ctrl; /* 2: select, 0x2000: second slot, 0x10: acknowledge */
    u16 padC;
    u16 baud;
} SioPort;

/* Entry for SysEnqIntRP: func1 tells whether the interrupt is ours, func2 handles it */
typedef struct GunIntRP {
    struct GunIntRP *next;
    s32 (*func2)(void);
    s32 (*func1)(void);
    s32 unk;
} GunIntRP;

extern volatile SioPort *D_80089530;
extern volatile u32 *D_80089534; /* [0]: I_STAT, [1]: I_MASK */
extern volatile u32 *D_80089544; /* timer 1 count */
extern volatile u16 *D_80089550; /* 0x1F802030 */
extern GunIntRP D_800B6810;
extern s32 D_800B6820;    /* pads are read in the interrupt */
extern s32 D_800B6828;
extern s16 *D_800B68B8;   /* line counts, from read_gun_v */
extern s16 *D_800B68BC;   /* dot counts, from read_gun_h */
extern u16 D_800B68C0;    /* timer 1 count at the last read */
extern s8 *D_800B68D0[2]; /* sample count of each gun */
extern s8 D_800B68D8;     /* selected gun */
extern s8 D_800B68D9;
extern s8 D_800B68DA;     /* sampling on */
extern s32 D_800B68EC;    /* machine type from check_machine */
extern s16 *D_800B6EA8[2]; /* (line, dot) pairs of each gun */
extern s32 D_800B6A7C;
void GUN_OBJ_8C(s32 n);
s32 GUN_OBJ_C8(s32 port);
void GUN_OBJ_5D0(s32 port);
void GUN_OBJ_BAC(void);
void GUN_OBJ_BBC(void);
s32 _check_gun_flag(void);
void _clear_gun_flag(void);

// OTHER_COMPILER: built with another compiler (src/dh2/lib/GUN_OBJ_0.s); the C is for the port
#ifndef NON_MATCHING
INCLUDE_ASM("src/dh2/lib", GUN_OBJ_0);
#else
s32 GUN_OBJ_0(s32 x) {
    s32 old = D_800B6A7C;

    D_800B6A7C = x;
    return old;
}
#endif

// OTHER_COMPILER: built with another compiler (src/dh2/lib/GUN_OBJ_18.s); the C is for the port
#ifndef NON_MATCHING
INCLUDE_ASM("src/dh2/lib", GUN_OBJ_18);
#else
void GUN_OBJ_18(void) {
    volatile SioPort *sio = D_80089530;

    sio->ctrl = 0x40; /* reset */
    sio->baud = 0x88;
    sio->mode = 0xD;
    sio->ctrl = 0;
    GUN_OBJ_8C(10);
    sio->ctrl = 2;
    GUN_OBJ_8C(10);
    sio->ctrl = 0x2002;
    GUN_OBJ_8C(10);
    sio->ctrl = 0;
    D_800B6828 = 0;
}
#endif

// OTHER_COMPILER: built with another compiler (src/dh2/lib/GUN_OBJ_8C.s); the C is for the port
#ifndef NON_MATCHING
INCLUDE_ASM("src/dh2/lib", GUN_OBJ_8C);
#else
void GUN_OBJ_8C(volatile s32 n) {
    while (n--) {
    }
}
#endif

INCLUDE_ASM("asm/dh2/nonmatchings/gun", GUN_OBJ_C8);

// OTHER_COMPILER: built with another compiler (src/dh2/lib/GUN_OBJ_5D0.s); the C is for the port.
// Copies the samples taken since the last call to the gun's buffer and rearms the lightpen
// interrupt.
#ifndef NON_MATCHING
INCLUDE_ASM("src/dh2/lib", GUN_OBJ_5D0);
#else
void GUN_OBJ_5D0(s32 port) {
    s32 n;
    s32 i;

    n = _check_gun_flag();
    *D_800B68D0[port] = n;
    if (n != 0) {
        for (i = 0; i < *D_800B68D0[port]; i++) {
            D_800B6EA8[port][i * 2] = D_800B68B8[i] - D_800B68C0;
            D_800B6EA8[port][i * 2 + 1] = D_800B68BC[i];
        }
        _clear_gun_flag();
    }
    D_800B68D9 = D_800B68D8;
    D_80089534[0] = ~0x400;
    D_80089534[1] |= 0x400;
    D_800B68C0 = *D_80089544;
}
#endif

// OTHER_COMPILER: built with another compiler (src/dh2/lib/GUN_OBJ_6E4.s); the C is for the port.
// The interrupt handler (func2 of D_800B6810).
#ifndef NON_MATCHING
INCLUDE_ASM("src/dh2/lib", GUN_OBJ_6E4);
#else
s32 GUN_OBJ_6E4(void) {
    if (D_800B6820) {
        GUN_OBJ_C8(0);
        GUN_OBJ_C8(1);
        if (D_800B68DA) {
            GUN_OBJ_5D0(D_800B68D9);
        }
    }
    if (D_800B6A7C) {
        D_80089534[0] = ~1;
    }
    return 0;
}
#endif

INCLUDE_ASM("asm/dh2/nonmatchings/gun", ResetGun);

INCLUDE_ASM("asm/dh2/nonmatchings/gun", InitGun);

INCLUDE_ASM("asm/dh2/nonmatchings/gun", StartGun);

INCLUDE_ASM("asm/dh2/nonmatchings/gun", StopGun);

INCLUDE_ASM("asm/dh2/nonmatchings/gun", SelectGun);

// OTHER_COMPILER: built with another compiler (src/dh2/lib/GUN_OBJ_970.s); the C is for the port.
// Tells the BIOS whether the interrupt is ours (func1 of D_800B6810).
#ifndef NON_MATCHING
INCLUDE_ASM("src/dh2/lib", GUN_OBJ_970);
#else
s32 GUN_OBJ_970(void) {
    if (!(D_80089534[1] & 1) || !(D_80089534[0] & 1)) {
        return 0;
    }
    if (D_800B68EC == 2) {
        D_80089550[0] = 2;
        D_80089550[1] |= 2;
    }
    return 1;
}
#endif

// OTHER_COMPILER: built with another compiler (src/dh2/lib/GUN_OBJ_9EC.s); the C is for the port
#ifndef NON_MATCHING
INCLUDE_ASM("src/dh2/lib", GUN_OBJ_9EC);
#else
s32 GUN_OBJ_6E4(void);
s32 GUN_OBJ_970(void);

void GUN_OBJ_9EC(void) {
    D_800B6810.func2 = GUN_OBJ_6E4;
    D_800B6810.func1 = GUN_OBJ_970;
    D_800B6810.next = NULL;
    D_800B6810.unk = 0;
}
#endif

INCLUDE_ASM("asm/dh2/nonmatchings/gun", InitPAD);

INCLUDE_ASM("asm/dh2/nonmatchings/gun", SendPAD);

INCLUDE_ASM("asm/dh2/nonmatchings/gun", StartPAD);

INCLUDE_ASM("asm/dh2/nonmatchings/gun", StopPAD);

// OTHER_COMPILER: built with another compiler (src/dh2/lib/GUN_OBJ_BAC.s); the C is for the port
#ifndef NON_MATCHING
INCLUDE_ASM("src/dh2/lib", GUN_OBJ_BAC);
#else
void GUN_OBJ_BAC(void) {
    D_800B6820 = 1;
}
#endif

// OTHER_COMPILER: built with another compiler (src/dh2/lib/GUN_OBJ_BBC.s); the C is for the port
#ifndef NON_MATCHING
INCLUDE_ASM("src/dh2/lib", GUN_OBJ_BBC);
#else
void GUN_OBJ_BBC(void) {
    D_800B6820 = 0;
}
#endif

INCLUDE_ASM("asm/dh2/nonmatchings/gun", _InitGun);

INCLUDE_ASM("asm/dh2/nonmatchings/gun", _ExitGun);

INCLUDE_ASM("asm/dh2/nonmatchings/gun", _check_gun_flag);

INCLUDE_ASM("asm/dh2/nonmatchings/gun", _clear_gun_flag);

INCLUDE_ASM("asm/dh2/nonmatchings/gun", func_8001E258);

INCLUDE_ASM("asm/dh2/nonmatchings/gun", NEWGUN_OBJ_198);

INCLUDE_ASM("asm/dh2/nonmatchings/gun", NEWGUN_OBJ_1A8);

INCLUDE_ASM("asm/dh2/nonmatchings/gun", read_gun_v);

INCLUDE_ASM("asm/dh2/nonmatchings/gun", read_gun_h);

void func_8001E294(void) {
}

INCLUDE_ASM("asm/dh2/nonmatchings/gun", NEWGUN_OBJ_1CC);

INCLUDE_ASM("asm/dh2/nonmatchings/gun", NEWGUN_OBJ_2FC);

INCLUDE_ASM("asm/dh2/nonmatchings/gun", NEWGUN_OBJ_338);

INCLUDE_ASM("asm/dh2/nonmatchings/gun", check_machine);

INCLUDE_DATA("asm/dh2/nonmatchings/gun", D_80089508);

INCLUDE_DATA("asm/dh2/nonmatchings/gun", D_8008950C);

INCLUDE_DATA("asm/dh2/nonmatchings/gun", D_80089530);

INCLUDE_DATA("asm/dh2/nonmatchings/gun", D_80089534);

INCLUDE_DATA("asm/dh2/nonmatchings/gun", D_8008953C);

INCLUDE_DATA("asm/dh2/nonmatchings/gun", D_80089540);

INCLUDE_DATA("asm/dh2/nonmatchings/gun", D_80089544);

INCLUDE_DATA("asm/dh2/nonmatchings/gun", D_80089550);

INCLUDE_DATA("asm/dh2/nonmatchings/gun", D_80089554);
