#ifndef DH1_GUN_H
#define DH1_GUN_H

/* Light-gun and pad library (src/dh1/gun.c). */

#include "common.h"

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

extern s32 NEWGUN_OBJ_338[6]; /* [0]: dot count latched by NEWGUN_OBJ_2FC */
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

s32 InitPAD(u8 *buf0, s32 len0, u8 *buf1, s32 len1);
s32 StartPAD(void);
void StopPAD(void);

#endif /* DH1_GUN_H */
