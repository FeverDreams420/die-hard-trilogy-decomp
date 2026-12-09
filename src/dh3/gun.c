#include "common.h"

/*
 * Light-gun and pad library. The GUN_OBJ_*, *PAD and *Gun functions listed with
 * INCLUDE_ASM("src/dh3/lib", ...) were built with another compiler and are kept as
 * assembly source (src/dh3/lib/). The C under each #else is for the port.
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

extern volatile SioPort *D_80087A08;
extern volatile u32 *D_80087A0C; /* [0]: I_STAT, [1]: I_MASK */
extern volatile u32 *D_80087A14; /* timer 0 mode */
extern volatile u32 *D_80087A18; /* timer 0 target */
extern volatile u32 *D_80087A1C; /* timer 1 count */
extern volatile u16 *D_80087A28; /* 0x1F802030 */
extern char *D_800879E0;
extern char D_80087A2C[];
extern GunIntRP D_800B5AB4;
extern s32 D_800B5AAC;
extern s32 D_800B5AC4;    /* pads are read in the interrupt */
extern s32 D_800B5ACC;
extern s32 D_800B5AD0;
extern u8 *D_800B5AD4[2]; /* receive buffer of each port */
extern u8 *D_800B5ADC[2]; /* send buffer of each port */
extern s32 D_800B5AE4[2]; /* receive buffer sizes */
extern s32 D_800B5AEC[2]; /* send buffer sizes */
extern s16 *D_800B5B5C;   /* line counts, from read_gun_v */
extern s16 *D_800B5B60;   /* dot counts, from read_gun_h */
extern u16 D_800B5B64;    /* timer 1 count at the last read */
extern s16 D_800B5B66;
extern u8 *D_800B5B6C[2];
extern s8 *D_800B5B74[2]; /* sample count of each gun */
extern s8 D_800B5B7C;     /* selected gun */
extern s8 D_800B5B7D;
extern s8 D_800B5B7E;     /* sampling on */
extern u8 D_800B5B84[];
extern u8 D_800B5B8A[];
extern s32 D_800B5B90;    /* machine type from check_machine */
extern s16 *D_800B614C[2]; /* (line, dot) pairs of each gun */
extern s32 D_800B5CF0;
extern void func_8007F2B4(void); /* EnterCriticalSection */
extern void func_8007F53C(void); /* ExitCriticalSection */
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
s16 *read_gun_v(void);
s16 *read_gun_h(void);
s32 check_machine(void);

// OTHER_COMPILER: built with another compiler (src/dh3/lib/GUN_OBJ_0.s); the C is for the port
#ifndef NON_MATCHING
INCLUDE_ASM("src/dh3/lib", GUN_OBJ_0);
#else
s32 GUN_OBJ_0(s32 x) {
    s32 old = D_800B5CF0;

    D_800B5CF0 = x;
    return old;
}
#endif

// OTHER_COMPILER: built with another compiler (src/dh3/lib/GUN_OBJ_18.s); the C is for the port
#ifndef NON_MATCHING
INCLUDE_ASM("src/dh3/lib", GUN_OBJ_18);
#else
void GUN_OBJ_18(void) {
    volatile SioPort *sio = D_80087A08;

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
    D_800B5ACC = 0;
}
#endif

// OTHER_COMPILER: built with another compiler (src/dh3/lib/GUN_OBJ_8C.s); the C is for the port
#ifndef NON_MATCHING
INCLUDE_ASM("src/dh3/lib", GUN_OBJ_8C);
#else
void GUN_OBJ_8C(volatile s32 n) {
    while (n--) {
    }
}
#endif

// OTHER_COMPILER: built with another compiler (src/dh3/lib/GUN_OBJ_C8.s); the C is for the port.
// Exchanges one packet with the pad or gun on a port: 0x01, 0x42, 0x00, then the device's
// payload. recv[0] becomes 0 on success and 0xFF on failure.
#ifndef NON_MATCHING
INCLUDE_ASM("src/dh3/lib", GUN_OBJ_C8);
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
    recvp = &D_800B5AD4[port];
    (*recvp)[0] = 0xFF;
    mask = 0;
    slot = (port == 0) ? 0 : 0x2000;
    sio = D_80087A08;
    sendp = &D_800B5ADC[port];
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
    D_800B5AAC = slot;
    while (!(sio->stat & 1)) {
    }
    sio->data = 0x01;
    GUN_OBJ_8C(20);
    istat = D_80087A0C;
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
    sio->ctrl = (sendp == &D_800B5ADC[0]) ? 0x2002 : 2;
    GUN_OBJ_8C(10);
    sio->ctrl = 0;
    return 0xFFFF;
}
#undef GUN_WAIT_ACK
#undef GUN_START_RECV
#endif

// OTHER_COMPILER: built with another compiler (src/dh3/lib/GUN_OBJ_5D0.s); the C is for the port.
// Copies the samples taken since the last call to the gun's buffer and rearms the lightpen
// interrupt.
#ifndef NON_MATCHING
INCLUDE_ASM("src/dh3/lib", GUN_OBJ_5D0);
#else
void GUN_OBJ_5D0(s32 port) {
    s32 n;
    s32 i;

    n = _check_gun_flag();
    *D_800B5B74[port] = n;
    if (n != 0) {
        for (i = 0; i < *D_800B5B74[port]; i++) {
            D_800B614C[port][i * 2] = D_800B5B5C[i] - D_800B5B64;
            D_800B614C[port][i * 2 + 1] = D_800B5B60[i];
        }
        _clear_gun_flag();
    }
    D_800B5B7D = D_800B5B7C;
    D_80087A0C[0] = ~0x400;
    D_80087A0C[1] |= 0x400;
    D_800B5B64 = *D_80087A1C;
}
#endif

// OTHER_COMPILER: built with another compiler (src/dh3/lib/GUN_OBJ_6E4.s); the C is for the port.
// The interrupt handler (func2 of D_800B5AB4).
#ifndef NON_MATCHING
INCLUDE_ASM("src/dh3/lib", GUN_OBJ_6E4);
#else
s32 GUN_OBJ_6E4(void) {
    if (D_800B5AC4) {
        GUN_OBJ_C8(0);
        GUN_OBJ_C8(1);
        if (D_800B5B7E) {
            GUN_OBJ_5D0(D_800B5B7D);
        }
    }
    if (D_800B5CF0) {
        D_80087A0C[0] = ~1;
    }
    return 0;
}
#endif

// OTHER_COMPILER: built with another compiler (src/dh3/lib/ResetGun.s); the C is for the port
#ifndef NON_MATCHING
INCLUDE_ASM("src/dh3/lib", ResetGun);
#else
void ResetGun(void) {
    func_8007F2B4();
    StopGun();
    D_80087A0C[1] &= ~0x400;
    D_80087A0C[0] &= ~0x400;
    _ExitGun();
    func_8007F53C();
}
#endif

// OTHER_COMPILER: built with another compiler (src/dh3/lib/InitGun.s); the C is for the port
#ifndef NON_MATCHING
INCLUDE_ASM("src/dh3/lib", InitGun);
#else
void InitGun(u8 *buf0, u8 *buf1, s32 max) {
    func_8007F2B4();
    StopGun();
    D_800B5B60 = read_gun_h();
    D_800B5B5C = read_gun_v();
    D_80087A0C[1] &= ~0x400;
    D_80087A0C[0] &= ~0x400;
    D_800B614C[0] = (s16 *)(buf0 + 2);
    D_800B614C[1] = (s16 *)(buf1 + 2);
    D_800B5B6C[0] = buf0;
    D_800B5B6C[1] = buf1;
    D_800B5B74[0] = (s8 *)(buf0 + 1);
    D_800B5B74[1] = (s8 *)(buf1 + 1);
    _clear_gun_flag();
    D_800B5B64 = 0;
    D_800B5B66 = 0;
    D_800B5B7D = 0;
    D_800B5B7C = 0;
    SendPAD(D_800B5B84, 6, D_800B5B8A, 6);
    D_800B5B90 = check_machine();
    _InitGun(D_800B5B90, max);
    StartGun();
    *D_80087A18 = 1000;
    *D_80087A14 = 0;
    *D_80087A14 = 0x43;
    func_8007F53C();
}
#endif

// OTHER_COMPILER: built with another compiler (src/dh3/lib/StartGun.s); the C is for the port
#ifndef NON_MATCHING
INCLUDE_ASM("src/dh3/lib", StartGun);
#else
void StartGun(void) {
    D_800B5B7E = 1;
}
#endif

INCLUDE_ASM("asm/dh3/nonmatchings/gun", StopGun);

// OTHER_COMPILER: built with another compiler (src/dh3/lib/SelectGun.s); the C is for the port
#ifndef NON_MATCHING
INCLUDE_ASM("src/dh3/lib", SelectGun);
#else
void SelectGun(s32 port, u8 on) {
    D_800B5ADC[port][0] = 1;
    D_800B5ADC[port][1] = on << 4;
    if (on) {
        D_800B5ADC[~port & 1][1] = 0;
        D_800B5B7C = port;
    }
}
#endif

// OTHER_COMPILER: built with another compiler (src/dh3/lib/GUN_OBJ_970.s); the C is for the port.
// Tells the BIOS whether the interrupt is ours (func1 of D_800B5AB4).
#ifndef NON_MATCHING
INCLUDE_ASM("src/dh3/lib", GUN_OBJ_970);
#else
s32 GUN_OBJ_970(void) {
    if (!(D_80087A0C[1] & 1) || !(D_80087A0C[0] & 1)) {
        return 0;
    }
    if (D_800B5B90 == 2) {
        D_80087A28[0] = 2;
        D_80087A28[1] |= 2;
    }
    return 1;
}
#endif

// OTHER_COMPILER: built with another compiler (src/dh3/lib/GUN_OBJ_9EC.s); the C is for the port
#ifndef NON_MATCHING
INCLUDE_ASM("src/dh3/lib", GUN_OBJ_9EC);
#else
s32 GUN_OBJ_6E4(void);
s32 GUN_OBJ_970(void);

void GUN_OBJ_9EC(void) {
    D_800B5AB4.func2 = GUN_OBJ_6E4;
    D_800B5AB4.func1 = GUN_OBJ_970;
    D_800B5AB4.next = NULL;
    D_800B5AB4.unk = 0;
}
#endif

// OTHER_COMPILER: built with another compiler (src/dh3/lib/InitPAD.s); the C is for the port
#ifndef NON_MATCHING
INCLUDE_ASM("src/dh3/lib", InitPAD);
#else
void GUN_OBJ_9EC(void);

s32 InitPAD(u8 *buf0, s32 len0, u8 *buf1, s32 len1) {
    printf(D_80087A2C, D_800879E0);
    D_800B5AD0 = 0;
    GUN_OBJ_BBC();
    SendPAD(NULL, 0, NULL, 0);
    D_800B5AD4[0] = buf0;
    D_800B5AD4[1] = buf1;
    D_800B5AE4[0] = len0;
    D_800B5AE4[1] = len1;
    bzero(buf0, len0);
    bzero(buf1, len1);
    GUN_OBJ_9EC();
    GUN_OBJ_BAC();
    return 1;
}
#endif

// OTHER_COMPILER: built with another compiler (src/dh3/lib/SendPAD.s); the C is for the port
#ifndef NON_MATCHING
INCLUDE_ASM("src/dh3/lib", SendPAD);
#else
s32 SendPAD(u8 *buf0, s32 len0, u8 *buf1, s32 len1) {
    D_800B5ADC[0] = buf0;
    D_800B5ADC[1] = buf1;
    D_800B5AEC[0] = len0;
    D_800B5AEC[1] = len1;
    return 1;
}
#endif

// OTHER_COMPILER: built with another compiler (src/dh3/lib/StartPAD.s); the C is for the port
#ifndef NON_MATCHING
INCLUDE_ASM("src/dh3/lib", StartPAD);
#else
void GUN_OBJ_18(void);
s32 GUN_OBJ_0(s32 x);

s32 StartPAD(void) {
    GUN_OBJ_18();
    func_8007F2B4();
    SysDeqIntRP(1, &D_800B5AB4);
    SysEnqIntRP(1, &D_800B5AB4);
    D_80087A0C[0] = ~1;
    D_80087A0C[1] |= 1;
    GUN_OBJ_0(0);
    ChangeClearRCnt(3, 0);
    func_8007F53C();
    return 1;
}
#endif

// OTHER_COMPILER: built with another compiler (src/dh3/lib/StopPAD.s); the C is for the port
#ifndef NON_MATCHING
INCLUDE_ASM("src/dh3/lib", StopPAD);
#else
void StopPAD(void) {
    func_8007F2B4();
    ChangeClearRCnt(3, 1);
    SysDeqIntRP(1, &D_800B5AB4);
    func_8007F53C();
}
#endif

// OTHER_COMPILER: built with another compiler (src/dh3/lib/GUN_OBJ_BAC.s); the C is for the port
#ifndef NON_MATCHING
INCLUDE_ASM("src/dh3/lib", GUN_OBJ_BAC);
#else
void GUN_OBJ_BAC(void) {
    D_800B5AC4 = 1;
}
#endif

// OTHER_COMPILER: built with another compiler (src/dh3/lib/GUN_OBJ_BBC.s); the C is for the port
#ifndef NON_MATCHING
INCLUDE_ASM("src/dh3/lib", GUN_OBJ_BBC);
#else
void GUN_OBJ_BBC(void) {
    D_800B5AC4 = 0;
}
#endif

INCLUDE_ASM("asm/dh3/nonmatchings/gun", _InitGun);

INCLUDE_ASM("asm/dh3/nonmatchings/gun", _ExitGun);

INCLUDE_ASM("asm/dh3/nonmatchings/gun", _check_gun_flag);

INCLUDE_ASM("asm/dh3/nonmatchings/gun", _clear_gun_flag);

INCLUDE_ASM("asm/dh3/nonmatchings/gun", NEWGUN_OBJ_188);

INCLUDE_ASM("asm/dh3/nonmatchings/gun", NEWGUN_OBJ_198);

INCLUDE_ASM("asm/dh3/nonmatchings/gun", NEWGUN_OBJ_19C);

INCLUDE_ASM("asm/dh3/nonmatchings/gun", NEWGUN_OBJ_1A8);

INCLUDE_ASM("asm/dh3/nonmatchings/gun", read_gun_v);

INCLUDE_ASM("asm/dh3/nonmatchings/gun", read_gun_h);

void func_8001E294(void) {
}

INCLUDE_ASM("asm/dh3/nonmatchings/gun", NEWGUN_OBJ_1CC);

INCLUDE_ASM("asm/dh3/nonmatchings/gun", NEWGUN_OBJ_2EC);

INCLUDE_ASM("asm/dh3/nonmatchings/gun", NEWGUN_OBJ_2FC);

INCLUDE_ASM("asm/dh3/nonmatchings/gun", NEWGUN_OBJ_328);

INCLUDE_ASM("asm/dh3/nonmatchings/gun", NEWGUN_OBJ_338);

// OTHER_COMPILER: built with another compiler (src/dh3/lib/check_machine.s); the C is for the port.
// Tells the machine type from the BIOS word at 0xBFC00104.
#ifndef NON_MATCHING
INCLUDE_ASM("src/dh3/lib", check_machine);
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

INCLUDE_DATA("asm/dh3/nonmatchings/gun", D_800879E0);

INCLUDE_DATA("asm/dh3/nonmatchings/gun", D_800879E4);

INCLUDE_DATA("asm/dh3/nonmatchings/gun", D_80087A08);

INCLUDE_DATA("asm/dh3/nonmatchings/gun", D_80087A0C);

INCLUDE_DATA("asm/dh3/nonmatchings/gun", D_80087A14);

INCLUDE_DATA("asm/dh3/nonmatchings/gun", D_80087A18);

INCLUDE_DATA("asm/dh3/nonmatchings/gun", D_80087A1C);

INCLUDE_DATA("asm/dh3/nonmatchings/gun", D_80087A28);

INCLUDE_DATA("asm/dh3/nonmatchings/gun", D_80087A2C);
