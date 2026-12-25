#include "common.h"

/*
 * Light-gun and pad library: the C for the port. In the original it is not
 * compiled C: the GUN_OBJ_*, *PAD and *Gun functions were built with another
 * compiler and the NEWGUN_OBJ_* module was written in assembly. The matching
 * build links splat's copy (the hasm segment in config/dh1.yaml).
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
    s32 unused;
} GunIntRP;

extern volatile SioPort *gPadSio;
extern volatile u32 *gPadIrq; /* [0]: I_STAT, [1]: I_MASK */
extern volatile u32 *gPadTimer0Mode; /* timer 0 mode */
extern volatile u32 *gPadTimer0Target; /* timer 0 target */
extern volatile u32 *gPadTimer1Count; /* timer 1 count */
extern volatile u16 *gPadIrq10Flags; /* 0x1F802030 */
extern char *gPadVersion;
extern char gPadVersionFormat[];

extern GunIntRP gPadIntRP;
extern s32 gPadSlot;
extern s32 gPadEnabled;    /* pads are read in the interrupt */
extern s32 gPadUnusedReset;
extern s32 gPadUnusedInit;
extern u8 *gPadRecvBuf[2]; /* receive buffer of each port */
extern u8 *gPadSendBuf[2]; /* send buffer of each port */
extern s32 gPadRecvSize[2]; /* receive buffer sizes */
extern s32 gPadSendSize[2]; /* send buffer sizes */
extern s16 *gGunLines;   /* line counts, from read_gun_v */
extern s16 *gGunDots;   /* dot counts, from read_gun_h */
extern u16 gGunLineBase;    /* timer 1 count at the last read */
extern s16 gGunUnusedInit;
extern u8 *gGunBuf[2];
extern s8 *gGunCount[2]; /* sample count of each gun */
extern s8 gGunSelected;     /* selected gun */
extern s8 gGunSampled;
extern s8 gGunEnabled;     /* sampling on */
extern u8 gGunSend0[];
extern u8 gGunSend1[];
extern s32 gGunMachine;    /* machine type from check_machine */
extern s16 *gGunPos[2]; /* (line, dot) pairs of each gun */
extern s32 gGunSampleCount;
extern s32 gGunMode;
extern s32 gGunMaxSamples;
extern s32 gPadClearVblank;
extern s16 gGunDotSamples[];
extern s16 gGunLineSamples[];
extern u32 NEWGUN_OBJ_19C[];
extern u32 NEWGUN_OBJ_328[];

extern void EnterCriticalSection(void);
extern void ExitCriticalSection(void);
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

s32 GUN_OBJ_0(s32 x) {
    s32 old = gPadClearVblank;

    gPadClearVblank = x;
    return old;
}

void GUN_OBJ_18(void) {
    volatile SioPort *sio = gPadSio;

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
    gPadUnusedReset = 0;
}

void GUN_OBJ_8C(volatile s32 n) {
    while (n--) {
    }
}

// Exchanges one packet with the pad or gun on a port: 0x01, 0x42, 0x00, then the device's
// payload. recv[0] becomes 0 on success and 0xFF on failure.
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
    recvp = &gPadRecvBuf[port];
    (*recvp)[0] = 0xFF;
    mask = 0;
    slot = (port == 0) ? 0 : 0x2000;
    sio = gPadSio;
    sendp = &gPadSendBuf[port];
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
    gPadSlot = slot;
    while (!(sio->stat & 1)) {
    }
    sio->data = 0x01;
    GUN_OBJ_8C(20);
    istat = gPadIrq;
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
    sio->ctrl = (sendp == &gPadSendBuf[0]) ? 0x2002 : 2;
    GUN_OBJ_8C(10);
    sio->ctrl = 0;
    return 0xFFFF;
}
#undef GUN_WAIT_ACK
#undef GUN_START_RECV

// Copies the samples taken since the last call to the gun's buffer and rearms the lightpen
// interrupt.
void GUN_OBJ_5D0(s32 port) {
    s32 n;
    s32 i;

    n = _check_gun_flag();
    *gGunCount[port] = n;
    if (n != 0) {
        for (i = 0; i < *gGunCount[port]; i++) {
            gGunPos[port][i * 2] = gGunLines[i] - gGunLineBase;
            gGunPos[port][i * 2 + 1] = gGunDots[i];
        }
        _clear_gun_flag();
    }
    gGunSampled = gGunSelected;
    gPadIrq[0] = ~0x400;
    gPadIrq[1] |= 0x400;
    gGunLineBase = *gPadTimer1Count;
}

// The interrupt handler (func2 of gPadIntRP).
s32 GUN_OBJ_6E4(void) {
    if (gPadEnabled) {
        GUN_OBJ_C8(0);
        GUN_OBJ_C8(1);
        if (gGunEnabled) {
            GUN_OBJ_5D0(gGunSampled);
        }
    }
    if (gPadClearVblank) {
        gPadIrq[0] = ~1;
    }
    return 0;
}

void ResetGun(void) {
    EnterCriticalSection();
    StopGun();
    gPadIrq[1] &= ~0x400;
    gPadIrq[0] &= ~0x400;
    _ExitGun();
    ExitCriticalSection();
}

void InitGun(u8 *buf0, u8 *buf1, s32 max) {
    EnterCriticalSection();
    StopGun();
    gGunDots = read_gun_h();
    gGunLines = read_gun_v();
    gPadIrq[1] &= ~0x400;
    gPadIrq[0] &= ~0x400;
    gGunPos[0] = (s16 *)(buf0 + 2);
    gGunPos[1] = (s16 *)(buf1 + 2);
    gGunBuf[0] = buf0;
    gGunBuf[1] = buf1;
    gGunCount[0] = (s8 *)(buf0 + 1);
    gGunCount[1] = (s8 *)(buf1 + 1);
    _clear_gun_flag();
    gGunLineBase = 0;
    gGunUnusedInit = 0;
    gGunSampled = 0;
    gGunSelected = 0;
    SendPAD(gGunSend0, 6, gGunSend1, 6);
    gGunMachine = check_machine();
    _InitGun(gGunMachine, max);
    StartGun();
    *gPadTimer0Target = 1000;
    *gPadTimer0Mode = 0;
    *gPadTimer0Mode = 0x43;
    ExitCriticalSection();
}

void StartGun(void) {
    gGunEnabled = 1;
}

void StopGun(void) {
    gGunEnabled = 0;
}

void SelectGun(s32 port, u8 on) {
    gPadSendBuf[port][0] = 1;
    gPadSendBuf[port][1] = on << 4;
    if (on) {
        gPadSendBuf[~port & 1][1] = 0;
        gGunSelected = port;
    }
}

// Tells the BIOS whether the interrupt is ours (func1 of gPadIntRP).
s32 GUN_OBJ_970(void) {
    if (!(gPadIrq[1] & 1) || !(gPadIrq[0] & 1)) {
        return 0;
    }
    if (gGunMachine == 2) {
        gPadIrq10Flags[0] = 2;
        gPadIrq10Flags[1] |= 2;
    }
    return 1;
}

s32 GUN_OBJ_6E4(void);
s32 GUN_OBJ_970(void);

void GUN_OBJ_9EC(void) {
    gPadIntRP.func2 = GUN_OBJ_6E4;
    gPadIntRP.func1 = GUN_OBJ_970;
    gPadIntRP.next = NULL;
    gPadIntRP.unused = 0;
}

void GUN_OBJ_9EC(void);

s32 InitPAD(u8 *buf0, s32 len0, u8 *buf1, s32 len1) {
    printf(gPadVersionFormat, gPadVersion);
    gPadUnusedInit = 0;
    GUN_OBJ_BBC();
    SendPAD(NULL, 0, NULL, 0);
    gPadRecvBuf[0] = buf0;
    gPadRecvBuf[1] = buf1;
    gPadRecvSize[0] = len0;
    gPadRecvSize[1] = len1;
    bzero(buf0, len0);
    bzero(buf1, len1);
    GUN_OBJ_9EC();
    GUN_OBJ_BAC();
    return 1;
}

s32 SendPAD(u8 *buf0, s32 len0, u8 *buf1, s32 len1) {
    gPadSendBuf[0] = buf0;
    gPadSendBuf[1] = buf1;
    gPadSendSize[0] = len0;
    gPadSendSize[1] = len1;
    return 1;
}

void GUN_OBJ_18(void);
s32 GUN_OBJ_0(s32 x);

s32 StartPAD(void) {
    GUN_OBJ_18();
    EnterCriticalSection();
    SysDeqIntRP(1, &gPadIntRP);
    SysEnqIntRP(1, &gPadIntRP);
    gPadIrq[0] = ~1;
    gPadIrq[1] |= 1;
    GUN_OBJ_0(0);
    ChangeClearRCnt(3, 0);
    ExitCriticalSection();
    return 1;
}

void StopPAD(void) {
    EnterCriticalSection();
    ChangeClearRCnt(3, 1);
    SysDeqIntRP(1, &gPadIntRP);
    ExitCriticalSection();
}

void GUN_OBJ_BAC(void) {
    gPadEnabled = 1;
}

void GUN_OBJ_BBC(void) {
    gPadEnabled = 0;
}

// Hooks the lightpen code into the exception handling: NEWGUN_OBJ_188 goes into the BIOS
// handler at +0x80, and the vector at 0x80000080 is saved and replaced by NEWGUN_OBJ_2EC.
// The original keeps its return address in gGunSavedRa and stays in the critical section.
void _InitGun(s32 mode, s32 max) {
    u32 *handler;
    s32 i;

    gGunMode = mode;
    gGunMaxSamples = max;
    EnterCriticalSection();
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

// Undoes _InitGun.
void _ExitGun(void) {
    u32 *handler;
    s32 i;

    EnterCriticalSection();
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
    ExitCriticalSection();
}

s32 _check_gun_flag(void) {
    return gGunSampleCount;
}

void _clear_gun_flag(void) {
    gGunSampleCount = 0;
}

// The original is never called: _InitGun copies its four words into the BIOS exception handler.
void NEWGUN_OBJ_188(void) {
    NEWGUN_OBJ_1CC();
}

// A data word that marks the end of NEWGUN_OBJ_188.
u32 NEWGUN_OBJ_198;

// Three data words that _ExitGun writes back into the BIOS exception handler.
u32 NEWGUN_OBJ_19C[3];

// A data word that marks the end of NEWGUN_OBJ_19C.
u32 NEWGUN_OBJ_1A8;

s16 *read_gun_v(void) {
    return gGunLineSamples;
}

s16 *read_gun_h(void) {
    return gGunDotSamples;
}

void gunStub(void) {
}

// After taking a sample the original returns from the exception itself instead of returning
// to the BIOS handler.
extern s32 gGunMode;       /* mode passed to _InitGun */
extern s32 gGunMaxSamples;       /* samples wanted, passed to _InitGun */
extern s32 gGunSampleCount;       /* samples taken */
extern s16 gGunDotSamples[];     /* dot count of each sample */
extern s16 gGunLineSamples[];     /* line count of each sample */
extern s32 NEWGUN_OBJ_338[]; /* [0]: dot count latched by NEWGUN_OBJ_2FC */

void NEWGUN_OBJ_1CC(void) {
    s32 n;
    s16 line;

    if (gGunMode != 1) {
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
    n = gGunSampleCount;
    gGunDotSamples[n] = NEWGUN_OBJ_338[0];
    do {
        line = *(volatile s16 *)0x1F801110; /* timer 1 count */
    } while (line != *(volatile s16 *)0x1F801110);
    gGunLineSamples[n] = line;
    gGunSampleCount = n + 1;
    if (gGunSampleCount >= gGunMaxSamples) {
        *(volatile u32 *)0x1F801074 &= ~0x400;
    }
    *(volatile u32 *)0x1F801070 = ~0x400;
}

// The original is never called: _InitGun copies it over the exception vector at 0x80000080.
void NEWGUN_OBJ_2FC(void);

void NEWGUN_OBJ_2EC(void) {
    NEWGUN_OBJ_2FC();
}

// The original saves and restores v0 and then runs on into the saved exception vector.
extern s32 NEWGUN_OBJ_338[];

void NEWGUN_OBJ_2FC(void) {
    NEWGUN_OBJ_338[0] = *(volatile s16 *)0x1F801100; /* timer 0 count */
}

// Data: the four words of the exception vector at 0x80000080 that _InitGun replaced, or zero.
u32 NEWGUN_OBJ_328[4];

// Data: [0] is the dot count latched by NEWGUN_OBJ_2FC; the original saves v0 in [1].
s32 NEWGUN_OBJ_338[6];

// Tells the machine type from the BIOS word at 0xBFC00104.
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
