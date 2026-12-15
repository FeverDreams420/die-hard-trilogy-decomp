#include "common.h"

/*
 * Light-gun and pad library. The GUN_OBJ_*, *PAD and *Gun functions were built
 * with another compiler and the NEWGUN_OBJ_* module was written in assembly, so
 * all of them are kept as assembly source (src/dh1/lib/, src/dh1/asm/). The C
 * under each #else is for the port.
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

extern volatile SioPort *D_8007C230;
extern volatile u32 *D_8007C234; /* [0]: I_STAT, [1]: I_MASK */
extern volatile u32 *D_8007C23C; /* timer 0 mode */
extern volatile u32 *D_8007C240; /* timer 0 target */
extern volatile u32 *D_8007C244; /* timer 1 count */
extern volatile u16 *D_8007C250; /* 0x1F802030 */
extern char *D_8007C208;
extern char D_8007C254[];

extern GunIntRP D_800A2CB4;
extern s32 D_800A2CAC;
extern s32 D_800A2CC4;    /* pads are read in the interrupt */
extern s32 D_800A2CCC;
extern s32 D_800A2CD0;
extern u8 *D_800A2CD4[2]; /* receive buffer of each port */
extern u8 *D_800A2CDC[2]; /* send buffer of each port */
extern s32 D_800A2CE4[2]; /* receive buffer sizes */
extern s32 D_800A2CEC[2]; /* send buffer sizes */
extern s16 *D_800A2D5C;   /* line counts, from read_gun_v */
extern s16 *D_800A2D60;   /* dot counts, from read_gun_h */
extern u16 D_800A2D64;    /* timer 1 count at the last read */
extern s16 D_800A2D66;
extern u8 *D_800A2D6C[2];
extern s8 *D_800A2D74[2]; /* sample count of each gun */
extern s8 D_800A2D7C;     /* selected gun */
extern s8 D_800A2D7D;
extern s8 D_800A2D7E;     /* sampling on */
extern u8 D_800A2D84[];
extern u8 D_800A2D8A[];
extern s32 D_800A2D90;    /* machine type from check_machine */
extern s16 *D_800A321C[2]; /* (line, dot) pairs of each gun */
extern s32 D_800A2E6C;
extern s32 D_800A2E70;
extern s32 D_800A2E78;
extern s32 D_800A2EF8;
extern s16 D_800A2DAC[];
extern s16 D_800A2E0C[];
extern u32 NEWGUN_OBJ_19C[];
extern u32 NEWGUN_OBJ_328[];

extern void func_8006B3C0(void); /* EnterCriticalSection */
extern void func_8006B3D0(void); /* ExitCriticalSection */
extern void FlushCache(void);
extern s32 printf(const char *fmt, ...);
extern void bzero(void *p, s32 n);
extern s32 SysEnqIntRP(s32 prio, GunIntRP *rp);
extern s32 SysDeqIntRP(s32 prio, GunIntRP *rp);
extern s32 ChangeClearRCnt(s32 t, s32 m);

void GUN_OBJ_8C(s32 n);
s32 GUN_OBJ_C8(s32 port);
void GUN_OBJ_5D0(s32 port);
void StartGun(void);
void StopGun(void);
s32 SendPAD(u8 *buf0, s32 len0, u8 *buf1, s32 len1);
void GUN_OBJ_BAC(void);
void GUN_OBJ_BBC(void);
void _InitGun(s32 mode, s32 max);
void _ExitGun(void);
s32 _check_gun_flag(void);
void _clear_gun_flag(void);
void NEWGUN_OBJ_188(void);
void NEWGUN_OBJ_1CC(void);
void NEWGUN_OBJ_2EC(void);
s16 *read_gun_v(void);
s16 *read_gun_h(void);
s32 check_machine(void);

/* GetC0Table() (BIOS B(56h)) always returns this table; entry 6 is the exception handler. */
#define BIOS_EXCEPTION_HANDLER (((u32 **)0x674)[6])

// OTHER_COMPILER: built with another compiler (src/dh1/lib/GUN_OBJ_0.s); the C is for the port
#ifndef NON_MATCHING
INCLUDE_ASM("src/dh1/lib", GUN_OBJ_0);
#else
s32 GUN_OBJ_0(s32 x) {
    s32 old = D_800A2EF8;

    D_800A2EF8 = x;
    return old;
}
#endif

// OTHER_COMPILER: built with another compiler (src/dh1/lib/GUN_OBJ_18.s); the C is for the port
#ifndef NON_MATCHING
INCLUDE_ASM("src/dh1/lib", GUN_OBJ_18);
#else
void GUN_OBJ_18(void) {
    volatile SioPort *sio = D_8007C230;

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
    D_800A2CCC = 0;
}
#endif

// OTHER_COMPILER: built with another compiler (src/dh1/lib/GUN_OBJ_8C.s); the C is for the port
#ifndef NON_MATCHING
INCLUDE_ASM("src/dh1/lib", GUN_OBJ_8C);
#else
void GUN_OBJ_8C(volatile s32 n) {
    while (n--) {
    }
}
#endif

// OTHER_COMPILER: built with another compiler (src/dh1/lib/GUN_OBJ_C8.s); the C is for the port.
// Exchanges one packet with the pad or gun on a port: 0x01, 0x42, 0x00, then the device's
// payload. recv[0] becomes 0 on success and 0xFF on failure.
#ifndef NON_MATCHING
INCLUDE_ASM("src/dh1/lib", GUN_OBJ_C8);
#else
#define GUN_WAIT_ACK()                                                                             \
    while (!(*istat & 0x80)) {                                                                     \
        if (timeout++ > 80) {                                                                      \
            goto fail;                                                                             \
        }                                                                                          \
    }
#define GUN_START_RECV()                                                                           \
    sio->ctrl |= 0x10;                                                                             \
    *istat = ~0x80;                                                                                \
    timeout = 0

s32 GUN_OBJ_C8(s32 port) {
    volatile s32 timeout;
    volatile SioPort *sio;
    volatile u32 *istat;
    u8 **recvp;
    u8 **sendp;
    u8 *send;
    u8 *recv;
    s32 slot;
    s32 mask;
    s8 c;
    s8 n;

    timeout = 0;
    recvp = &D_800A2CD4[port];
    (*recvp)[0] = 0xFF;
    mask = 0;
    slot = (port == 0) ? 0 : 0x2000;
    sio = D_8007C230;
    sendp = &D_800A2CDC[port];
    sio->ctrl = slot | 2;
    send = *sendp;
    recv = *recvp + 1;
    if (send[0] != 0 && send != NULL) {
        mask = -1;
    }
    (void)sio->data;
    send++;
    GUN_OBJ_8C(40);
    sio->ctrl = slot | 0x1003;
    D_800A2CAC = slot;
    while (!(sio->stat & 1)) {
    }
    sio->data = 0x01;
    GUN_OBJ_8C(20);
    istat = D_8007C234;
    GUN_START_RECV();
    while (!(sio->stat & 2)) {
    }
    (void)sio->data;
    GUN_OBJ_8C(40);
    GUN_WAIT_ACK();

    sio->data = 0x42;
    GUN_OBJ_8C(25);
    GUN_START_RECV();
    while (!(sio->stat & 2)) {
    }
    c = sio->data;
    *recv++ = c;
    n = c & 0xF;
    if (n == 0) {
        n = 16;
    }
    GUN_WAIT_ACK();

    sio->data = 0;
    GUN_OBJ_8C(20);
    GUN_START_RECV();
    while (!(sio->stat & 2)) {
    }
    if ((s8)sio->data != 0x5A) {
        goto fail;
    }

    for (; n > 0; n--) {
        GUN_WAIT_ACK();
        sio->data = *send++ & mask;
        GUN_OBJ_8C(10);
        GUN_START_RECV();
        while (!(sio->stat & 2)) {
            if (*istat & 0x80) {
                while (!(sio->stat & 2)) {
                }
                (void)sio->data;
                goto fail;
            }
        }
        *recv++ = (s8)sio->data;
        GUN_WAIT_ACK();
        sio->data = *send++ & mask;
        GUN_OBJ_8C(10);
        GUN_START_RECV();
        while (!(sio->stat & 2)) {
        }
        *recv++ = (s8)sio->data;
    }
    (*recvp)[0] = 0;
    sio->ctrl = 0;
    return 0;

fail:
    (*recvp)[0] = 0xFF;
    sio->ctrl = (sendp == &D_800A2CDC[0]) ? 0x2002 : 2;
    GUN_OBJ_8C(10);
    sio->ctrl = 0;
    return 0xFFFF;
}
#undef GUN_WAIT_ACK
#undef GUN_START_RECV
#endif

// OTHER_COMPILER: built with another compiler (src/dh1/lib/GUN_OBJ_5D0.s); the C is for the port.
// Copies the samples taken since the last call to the gun's buffer and rearms the lightpen
// interrupt.
#ifndef NON_MATCHING
INCLUDE_ASM("src/dh1/lib", GUN_OBJ_5D0);
#else
void GUN_OBJ_5D0(s32 port) {
    s32 n;
    s32 i;

    n = _check_gun_flag();
    *D_800A2D74[port] = n;
    if (n != 0) {
        for (i = 0; i < *D_800A2D74[port]; i++) {
            D_800A321C[port][i * 2] = D_800A2D5C[i] - D_800A2D64;
            D_800A321C[port][i * 2 + 1] = D_800A2D60[i];
        }
        _clear_gun_flag();
    }
    D_800A2D7D = D_800A2D7C;
    D_8007C234[0] = ~0x400;
    D_8007C234[1] |= 0x400;
    D_800A2D64 = *D_8007C244;
}
#endif

// OTHER_COMPILER: built with another compiler (src/dh1/lib/GUN_OBJ_6E4.s); the C is for the port.
// The interrupt handler (func2 of D_800A2CB4).
#ifndef NON_MATCHING
INCLUDE_ASM("src/dh1/lib", GUN_OBJ_6E4);
#else
s32 GUN_OBJ_6E4(void) {
    if (D_800A2CC4) {
        GUN_OBJ_C8(0);
        GUN_OBJ_C8(1);
        if (D_800A2D7E) {
            GUN_OBJ_5D0(D_800A2D7D);
        }
    }
    if (D_800A2EF8) {
        D_8007C234[0] = ~1;
    }
    return 0;
}
#endif

// OTHER_COMPILER: built with another compiler (src/dh1/lib/ResetGun.s); the C is for the port
#ifndef NON_MATCHING
INCLUDE_ASM("src/dh1/lib", ResetGun);
#else
void ResetGun(void) {
    func_8006B3C0();
    StopGun();
    D_8007C234[1] &= ~0x400;
    D_8007C234[0] &= ~0x400;
    _ExitGun();
    func_8006B3D0();
}
#endif

// OTHER_COMPILER: built with another compiler (src/dh1/lib/InitGun.s); the C is for the port
#ifndef NON_MATCHING
INCLUDE_ASM("src/dh1/lib", InitGun);
#else
void InitGun(u8 *buf0, u8 *buf1, s32 max) {
    func_8006B3C0();
    StopGun();
    D_800A2D60 = read_gun_h();
    D_800A2D5C = read_gun_v();
    D_8007C234[1] &= ~0x400;
    D_8007C234[0] &= ~0x400;
    D_800A321C[0] = (s16 *)(buf0 + 2);
    D_800A321C[1] = (s16 *)(buf1 + 2);
    D_800A2D6C[0] = buf0;
    D_800A2D6C[1] = buf1;
    D_800A2D74[0] = (s8 *)(buf0 + 1);
    D_800A2D74[1] = (s8 *)(buf1 + 1);
    _clear_gun_flag();
    D_800A2D64 = 0;
    D_800A2D66 = 0;
    D_800A2D7D = 0;
    D_800A2D7C = 0;
    SendPAD(D_800A2D84, 6, D_800A2D8A, 6);
    D_800A2D90 = check_machine();
    _InitGun(D_800A2D90, max);
    StartGun();
    *D_8007C240 = 1000;
    *D_8007C23C = 0;
    *D_8007C23C = 0x43;
    func_8006B3D0();
}
#endif

// OTHER_COMPILER: built with another compiler (src/dh1/lib/StartGun.s); the C is for the port
#ifndef NON_MATCHING
INCLUDE_ASM("src/dh1/lib", StartGun);
#else
void StartGun(void) {
    D_800A2D7E = 1;
}
#endif

// OTHER_COMPILER: built with another compiler (src/dh1/lib/StopGun.s); the C is for the port
#ifndef NON_MATCHING
INCLUDE_ASM("src/dh1/lib", StopGun);
#else
void StopGun(void) {
    D_800A2D7E = 0;
}
#endif

// OTHER_COMPILER: built with another compiler (src/dh1/lib/SelectGun.s); the C is for the port
#ifndef NON_MATCHING
INCLUDE_ASM("src/dh1/lib", SelectGun);
#else
void SelectGun(s32 port, u8 on) {
    D_800A2CDC[port][0] = 1;
    D_800A2CDC[port][1] = on << 4;
    if (on) {
        D_800A2CDC[~port & 1][1] = 0;
        D_800A2D7C = port;
    }
}
#endif

// OTHER_COMPILER: built with another compiler (src/dh1/lib/GUN_OBJ_970.s); the C is for the port.
// Tells the BIOS whether the interrupt is ours (func1 of D_800A2CB4).
#ifndef NON_MATCHING
INCLUDE_ASM("src/dh1/lib", GUN_OBJ_970);
#else
s32 GUN_OBJ_970(void) {
    if (!(D_8007C234[1] & 1) || !(D_8007C234[0] & 1)) {
        return 0;
    }
    if (D_800A2D90 == 2) {
        D_8007C250[0] = 2;
        D_8007C250[1] |= 2;
    }
    return 1;
}
#endif

// OTHER_COMPILER: built with another compiler (src/dh1/lib/GUN_OBJ_9EC.s); the C is for the port
#ifndef NON_MATCHING
INCLUDE_ASM("src/dh1/lib", GUN_OBJ_9EC);
#else
s32 GUN_OBJ_6E4(void);
s32 GUN_OBJ_970(void);

void GUN_OBJ_9EC(void) {
    D_800A2CB4.func2 = GUN_OBJ_6E4;
    D_800A2CB4.func1 = GUN_OBJ_970;
    D_800A2CB4.next = NULL;
    D_800A2CB4.unk = 0;
}
#endif

// OTHER_COMPILER: built with another compiler (src/dh1/lib/InitPAD.s); the C is for the port
#ifndef NON_MATCHING
INCLUDE_ASM("src/dh1/lib", InitPAD);
#else
void GUN_OBJ_9EC(void);

s32 InitPAD(u8 *buf0, s32 len0, u8 *buf1, s32 len1) {
    printf(D_8007C254, D_8007C208);
    D_800A2CD0 = 0;
    GUN_OBJ_BBC();
    SendPAD(NULL, 0, NULL, 0);
    D_800A2CD4[0] = buf0;
    D_800A2CD4[1] = buf1;
    D_800A2CE4[0] = len0;
    D_800A2CE4[1] = len1;
    bzero(buf0, len0);
    bzero(buf1, len1);
    GUN_OBJ_9EC();
    GUN_OBJ_BAC();
    return 1;
}
#endif

// OTHER_COMPILER: built with another compiler (src/dh1/lib/SendPAD.s); the C is for the port
#ifndef NON_MATCHING
INCLUDE_ASM("src/dh1/lib", SendPAD);
#else
s32 SendPAD(u8 *buf0, s32 len0, u8 *buf1, s32 len1) {
    D_800A2CDC[0] = buf0;
    D_800A2CDC[1] = buf1;
    D_800A2CEC[0] = len0;
    D_800A2CEC[1] = len1;
    return 1;
}
#endif

// OTHER_COMPILER: built with another compiler (src/dh1/lib/StartPAD.s); the C is for the port
#ifndef NON_MATCHING
INCLUDE_ASM("src/dh1/lib", StartPAD);
#else
void GUN_OBJ_18(void);
s32 GUN_OBJ_0(s32 x);

s32 StartPAD(void) {
    GUN_OBJ_18();
    func_8006B3C0();
    SysDeqIntRP(1, &D_800A2CB4);
    SysEnqIntRP(1, &D_800A2CB4);
    D_8007C234[0] = ~1;
    D_8007C234[1] |= 1;
    GUN_OBJ_0(0);
    ChangeClearRCnt(3, 0);
    func_8006B3D0();
    return 1;
}
#endif

// OTHER_COMPILER: built with another compiler (src/dh1/lib/StopPAD.s); the C is for the port
#ifndef NON_MATCHING
INCLUDE_ASM("src/dh1/lib", StopPAD);
#else
void StopPAD(void) {
    func_8006B3C0();
    ChangeClearRCnt(3, 1);
    SysDeqIntRP(1, &D_800A2CB4);
    func_8006B3D0();
}
#endif

// OTHER_COMPILER: built with another compiler (src/dh1/lib/GUN_OBJ_BAC.s); the C is for the port
#ifndef NON_MATCHING
INCLUDE_ASM("src/dh1/lib", GUN_OBJ_BAC);
#else
void GUN_OBJ_BAC(void) {
    D_800A2CC4 = 1;
}
#endif

// OTHER_COMPILER: built with another compiler (src/dh1/lib/GUN_OBJ_BBC.s); the C is for the port
#ifndef NON_MATCHING
INCLUDE_ASM("src/dh1/lib", GUN_OBJ_BBC);
#else
void GUN_OBJ_BBC(void) {
    D_800A2CC4 = 0;
}
#endif

// HANDWRITTEN: the original is assembly (src/dh1/asm/_InitGun.s); the C is for the port.
// Hooks the lightpen code into the exception handling: NEWGUN_OBJ_188 goes into the BIOS
// handler at +0x80, and the vector at 0x80000080 is saved and replaced by NEWGUN_OBJ_2EC.
// The original keeps its return address in D_800A2E74 and stays in the critical section.
#ifndef NON_MATCHING
INCLUDE_ASM("src/dh1/asm", _InitGun);
#else
void _InitGun(s32 mode, s32 max) {
    u32 *handler;
    s32 i;

    D_800A2E70 = mode;
    D_800A2E78 = max;
    func_8006B3C0();
    handler = BIOS_EXCEPTION_HANDLER;
    for (i = 0; i < 4; i++) {
        handler[0x20 + i] = ((u32 *)NEWGUN_OBJ_188)[i];
    }
    if (NEWGUN_OBJ_328[0] == 0) {
        for (i = 0; i < 4; i++) {
            NEWGUN_OBJ_328[i] = ((u32 *)0x80)[i];
        }
        for (i = 0; i < 4; i++) {
            ((u32 *)0x80)[i] = ((u32 *)NEWGUN_OBJ_2EC)[i];
        }
    }
    FlushCache();
}
#endif

// HANDWRITTEN: the original is assembly (src/dh1/asm/_ExitGun.s); the C is for the port.
// Undoes _InitGun.
#ifndef NON_MATCHING
INCLUDE_ASM("src/dh1/asm", _ExitGun);
#else
void _ExitGun(void) {
    u32 *handler;
    s32 i;

    func_8006B3C0();
    handler = BIOS_EXCEPTION_HANDLER;
    for (i = 0; i < 3; i++) {
        handler[0x20 + i] = NEWGUN_OBJ_19C[i];
    }
    if (NEWGUN_OBJ_328[0] != 0) {
        for (i = 0; i < 4; i++) {
            ((u32 *)0x80)[i] = NEWGUN_OBJ_328[i];
            NEWGUN_OBJ_328[i] = 0;
        }
    }
    FlushCache();
    func_8006B3D0();
}
#endif

// HANDWRITTEN: the original is assembly (src/dh1/asm/_check_gun_flag.s); the C is for the port
#ifndef NON_MATCHING
INCLUDE_ASM("src/dh1/asm", _check_gun_flag);
#else
s32 _check_gun_flag(void) {
    return D_800A2E6C;
}
#endif

// HANDWRITTEN: the original is assembly (src/dh1/asm/_clear_gun_flag.s); the C is for the port
#ifndef NON_MATCHING
INCLUDE_ASM("src/dh1/asm", _clear_gun_flag);
#else
void _clear_gun_flag(void) {
    D_800A2E6C = 0;
}
#endif

// HANDWRITTEN: the original is assembly (src/dh1/asm/NEWGUN_OBJ_188.s); the C is for the port.
// The original is never called: _InitGun copies its four words into the BIOS exception handler.
#ifndef NON_MATCHING
INCLUDE_ASM("src/dh1/asm", NEWGUN_OBJ_188);
#else
void NEWGUN_OBJ_188(void) {
    NEWGUN_OBJ_1CC();
}
#endif

// HANDWRITTEN: the original is assembly (src/dh1/asm/NEWGUN_OBJ_198.s); the C is for the port.
// A data word that marks the end of NEWGUN_OBJ_188.
#ifndef NON_MATCHING
INCLUDE_ASM("src/dh1/asm", NEWGUN_OBJ_198);
#else
u32 NEWGUN_OBJ_198;
#endif

// HANDWRITTEN: the original is assembly (src/dh1/asm/NEWGUN_OBJ_19C.s); the C is for the port.
// Three data words that _ExitGun writes back into the BIOS exception handler.
#ifndef NON_MATCHING
INCLUDE_ASM("src/dh1/asm", NEWGUN_OBJ_19C);
#else
u32 NEWGUN_OBJ_19C[3];
#endif

// HANDWRITTEN: the original is assembly (src/dh1/asm/NEWGUN_OBJ_1A8.s); the C is for the port.
// A data word that marks the end of NEWGUN_OBJ_19C.
#ifndef NON_MATCHING
INCLUDE_ASM("src/dh1/asm", NEWGUN_OBJ_1A8);
#else
u32 NEWGUN_OBJ_1A8;
#endif

// HANDWRITTEN: the original is assembly (src/dh1/asm/read_gun_v.s); the C is for the port
#ifndef NON_MATCHING
INCLUDE_ASM("src/dh1/asm", read_gun_v);
#else
s16 *read_gun_v(void) {
    return D_800A2E0C;
}
#endif

// HANDWRITTEN: the original is assembly (src/dh1/asm/read_gun_h.s); the C is for the port
#ifndef NON_MATCHING
INCLUDE_ASM("src/dh1/asm", read_gun_h);
#else
s16 *read_gun_h(void) {
    return D_800A2DAC;
}
#endif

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

// HANDWRITTEN: the original is assembly (src/dh1/asm/NEWGUN_OBJ_328.s); the C is for the port.
// Data: the four words of the exception vector at 0x80000080 that _InitGun replaced, or zero.
#ifndef NON_MATCHING
INCLUDE_ASM("src/dh1/asm", NEWGUN_OBJ_328);
#else
u32 NEWGUN_OBJ_328[4];
#endif

// HANDWRITTEN: the original is assembly (src/dh1/asm/NEWGUN_OBJ_338.s); the C is for the port.
// Data: [0] is the dot count latched by NEWGUN_OBJ_2FC; the original saves v0 in [1].
#ifndef NON_MATCHING
INCLUDE_ASM("src/dh1/asm", NEWGUN_OBJ_338);
#else
s32 NEWGUN_OBJ_338[6];
#endif

// OTHER_COMPILER: built with another compiler (src/dh1/lib/check_machine.s); the C is for the port.
// Tells the machine type from the BIOS word at 0xBFC00104.
#ifndef NON_MATCHING
INCLUDE_ASM("src/dh1/lib", check_machine);
#else
s32 check_machine(void) {
    s32 v = *(volatile s32 *)0xBFC00104;

    if (v == 3) {
        return 1;
    }
    if (v == 0x2000) {
        return 2;
    }
    if (v == 0x2500) {
        return 1;
    }
    return -1;
}
#endif

INCLUDE_DATA("asm/dh1/nonmatchings/gun", D_8007C208);

INCLUDE_DATA("asm/dh1/nonmatchings/gun", D_8007C20C);

INCLUDE_DATA("asm/dh1/nonmatchings/gun", D_8007C230);

INCLUDE_DATA("asm/dh1/nonmatchings/gun", D_8007C234);

INCLUDE_DATA("asm/dh1/nonmatchings/gun", D_8007C23C);

INCLUDE_DATA("asm/dh1/nonmatchings/gun", D_8007C240);

INCLUDE_DATA("asm/dh1/nonmatchings/gun", D_8007C244);

INCLUDE_DATA("asm/dh1/nonmatchings/gun", D_8007C250);

INCLUDE_DATA("asm/dh1/nonmatchings/gun", D_8007C254);
