#include "common.h"
#include "psyq/gpu_env.h"
#include "psyq/libcd.h"

INCLUDE_ASM("asm/dh1/nonmatchings/psyq", start);

INCLUDE_ASM("asm/dh1/nonmatchings/psyq", __main);

INCLUDE_ASM("asm/dh1/nonmatchings/psyq", __do_global_dtors);

INCLUDE_ASM("asm/dh1/nonmatchings/psyq", SetRCnt);

INCLUDE_ASM("asm/dh1/nonmatchings/psyq", GetRCnt);

INCLUDE_ASM("asm/dh1/nonmatchings/psyq", StartRCnt);

INCLUDE_ASM("asm/dh1/nonmatchings/psyq", ResetRCnt);

INCLUDE_ASM("asm/dh1/nonmatchings/psyq", OpenEvent);

INCLUDE_ASM("asm/dh1/nonmatchings/psyq", CloseEvent);

INCLUDE_ASM("asm/dh1/nonmatchings/psyq", TestEvent);

INCLUDE_ASM("asm/dh1/nonmatchings/psyq", EnableEvent);

INCLUDE_ASM("asm/dh1/nonmatchings/psyq", EnterCriticalSection);

INCLUDE_ASM("asm/dh1/nonmatchings/psyq", ExitCriticalSection);

INCLUDE_ASM("asm/dh1/nonmatchings/psyq", SetSp);

INCLUDE_ASM("asm/dh1/nonmatchings/psyq", open);

INCLUDE_ASM("asm/dh1/nonmatchings/psyq", read);

INCLUDE_ASM("asm/dh1/nonmatchings/psyq", write);

INCLUDE_ASM("asm/dh1/nonmatchings/psyq", close);

INCLUDE_ASM("asm/dh1/nonmatchings/psyq", format);

INCLUDE_ASM("asm/dh1/nonmatchings/psyq", delete);

INCLUDE_ASM("asm/dh1/nonmatchings/psyq", StartCARD);

INCLUDE_ASM("asm/dh1/nonmatchings/psyq", StopCARD);

INCLUDE_ASM("asm/dh1/nonmatchings/psyq", _card_read);

INCLUDE_ASM("asm/dh1/nonmatchings/psyq", _bu_init);

INCLUDE_ASM("asm/dh1/nonmatchings/psyq", _card_info);

INCLUDE_ASM("asm/dh1/nonmatchings/psyq", _card_auto);

INCLUDE_ASM("asm/dh1/nonmatchings/psyq", strcpy);

INCLUDE_ASM("asm/dh1/nonmatchings/psyq", bzero);

INCLUDE_ASM("asm/dh1/nonmatchings/psyq", InitHeap);

INCLUDE_ASM("asm/dh1/nonmatchings/psyq", printf);

INCLUDE_ASM("asm/dh1/nonmatchings/psyq", Exec);

INCLUDE_ASM("asm/dh1/nonmatchings/psyq", FlushCache);

INCLUDE_ASM("asm/dh1/nonmatchings/psyq", SysEnqIntRP);

INCLUDE_ASM("asm/dh1/nonmatchings/psyq", SysDeqIntRP);

INCLUDE_ASM("asm/dh1/nonmatchings/psyq", ChangeClearRCnt);

extern int gPadInitMode;
extern u32 gPadInitBits;

void PadInit(int mode) {
    gPadInitMode = mode;
    gPadInitBits = -1;
    ResetCallback();
    PAD_init(0x20000001, &gPadInitBits);
    ChangeClearPAD(0);
}

extern u32 gPadInitBits;

u32 PadRead(int id) {
    PAD_dr();
    return ~gPadInitBits;
}

void PadStop(void) {
    StopPAD();
}

INCLUDE_ASM("asm/dh1/nonmatchings/psyq", PAD_init);

INCLUDE_ASM("asm/dh1/nonmatchings/psyq", PAD_dr);

INCLUDE_ASM("asm/dh1/nonmatchings/psyq", ChangeClearPAD);

extern volatile u32 *gVSyncGpuStat, *gVSyncHCount;
extern int gVSyncLastHCount, gVSyncLastCount;
extern volatile int gVSyncCount;

int VSync(int mode) {
    int stat = *gVSyncGpuStat;
    int h = (*gVSyncHCount - gVSyncLastHCount) & 0xFFFF;

    if (mode < 0) {
        return gVSyncCount;
    }
    if (mode == 1) {
        return h;
    }
    v_wait(mode > 0 ? gVSyncLastCount + (mode - 1) : gVSyncLastCount, mode > 0 ? mode - 1 : 0);
    stat = *gVSyncGpuStat;
    v_wait(gVSyncCount + 1, 1);
    if (stat & 0x80000) {
        while (((stat ^ *gVSyncGpuStat) & 0x80000000) == 0) {
        }
    }
    gVSyncLastCount = gVSyncCount;
    gVSyncLastHCount = *gVSyncHCount;
    return h;
}

extern volatile int gVSyncCount;
extern char D_8007B714[];

void v_wait(int n, int cnt) {
    volatile int c = cnt << 15;

    while (gVSyncCount < n) {
        if (--c == -1) {
            puts(D_8007B714);
            ChangeClearPAD(0);
            ChangeClearRCnt(3, 0);
            return;
        }
    }
}

INCLUDE_ASM("asm/dh1/nonmatchings/psyq", puts);

extern int (**gCallbackFuncs)();

int ResetCallback(void) {
    return gCallbackFuncs[3]();
}

extern int (**gCallbackFuncs)();

int InterruptCallback(int a, int b) {
    return gCallbackFuncs[2](a, b);
}

extern int (**gCallbackFuncs)();

int DMACallback(int a, int b) {
    return gCallbackFuncs[1](a, b);
}

extern int (**gCallbackFuncs)();

int VSyncCallback(void (*func)()) {
    return gCallbackFuncs[5](0, func);
}

extern int (**gCallbackFuncs)();

int VSyncCallbacks(int a, int b) {
    return gCallbackFuncs[5](a, b);
}

extern int (**gCallbackFuncs)();

int StopCallback(int a, int b) {
    return gCallbackFuncs[4](a, b);
}

extern int (**gCallbackFuncs)();

int RestartCallback(int a, int b) {
    return gCallbackFuncs[6](a, b);
}

extern u16 gInCallback;

int CheckCallback(void) {
    return gInCallback;
}

extern volatile u16 *gIntrMaskReg;

int GetIntrMask(void) {
    return *gIntrMaskReg;
}

extern volatile u16 *gIntrMaskReg;

int SetIntrMask(int mask) {
    int old = *gIntrMaskReg;

    *gIntrMaskReg = mask;
    return old;
}

typedef struct {
    u16 started;
    u16 inCallback;
    void (*func[11])();
    u16 mask;
    u16 savedMask;
    u32 savedDpcr;
    int jmpbuf[12];
    int stack[1004];
    int unk1018[20];
} IntrEnv;
extern IntrEnv gIntrState;
extern volatile u16 *gIntrMaskReg, *gIrqStatReg;
extern u16 gInCallback;
extern int gIntrTimeoutCount;
extern char gUnexpectedIntrText[], gIntrTimeoutText[];

extern int (**gCallbackFuncs)();
extern volatile u32 *gDpcrReg;
void trapIntr(void);
void memclr_8006BEE8(u32 *p, int n);
void *startIntrVSync(void);
void *startIntrDMA(void);

void *startIntr(void) {
    if (gIntrState.started) {
        return 0;
    }
    *gIrqStatReg = *gIntrMaskReg = 0;
    *gDpcrReg = 0x33333333;
    memclr_8006BEE8((u32 *)&gIntrState, sizeof(IntrEnv) / 4);
    if (setjmp(gIntrState.jmpbuf)) {
        trapIntr();
    }
    gIntrState.jmpbuf[1] = (int)&gIntrState.stack[1004];
    HookEntryInt(gIntrState.jmpbuf);
    gIntrState.started = 1;
    gCallbackFuncs[5] = startIntrVSync();
    gCallbackFuncs[1] = startIntrDMA();
    _96_remove(gCallbackFuncs);
    ExitCriticalSection();
    return &gIntrState;
}

void trapIntr(void) {
    int i;
    u16 stat;

    if (gIntrState.started == 0) {
        printf(gUnexpectedIntrText, *gIrqStatReg);
        ReturnFromException();
    }
    gInCallback = 1;
    while ((stat = gIntrState.mask & *gIrqStatReg & *gIntrMaskReg) != 0) {
        for (i = 0; stat && i < 11; i++, stat >>= 1) {
            if (stat & 1) {
                *gIrqStatReg = ~(1 << i);
                if (gIntrState.func[i]) {
                    gIntrState.func[i]();
                }
            }
        }
    }
    if (*gIrqStatReg & *gIntrMaskReg) {
        if (gIntrTimeoutCount++ > 0x800) {
            printf(gIntrTimeoutText, *gIrqStatReg, *gIntrMaskReg);
            gIntrTimeoutCount = 0;
            *gIrqStatReg = 0;
        }
    } else {
        gIntrTimeoutCount = 0;
    }
    gInCallback = 0;
    ReturnFromException();
}

extern IntrEnv gIntrState;
extern volatile u16 *gIntrMaskReg;

void *setIntr(int n, void (*func)()) {
    void (*old)() = gIntrState.func[n];
    int mask;

    if (func != old && gIntrState.started) {
        mask = *gIntrMaskReg;
        *gIntrMaskReg = 0;
        if (func) {
            gIntrState.func[n] = func;
            mask |= 1 << n;
            gIntrState.mask |= 1 << n;
        } else {
            gIntrState.func[n] = 0;
            mask &= ~(1 << n);
            gIntrState.mask &= ~(1 << n);
        }
        if (n == 0) {
            ChangeClearPAD(func == 0);
            ChangeClearRCnt(3, func == 0);
        }
        if (n == 4) {
            ChangeClearRCnt(0, func == 0);
        }
        if (n == 5) {
            ChangeClearRCnt(1, func == 0);
        }
        if (n == 6) {
            ChangeClearRCnt(2, func == 0);
        }
        *gIntrMaskReg = mask;
    }
    return old;
}

extern IntrEnv gIntrState;
extern volatile u16 *gIntrMaskReg;
extern volatile u32 *gDpcrReg;
extern volatile u16 *gIrqStatReg;
void ResetEntryInt();

void *stopIntr(void) {
    if (gIntrState.started == 0) {
        return 0;
    }
    EnterCriticalSection();
    gIntrState.savedMask = *gIntrMaskReg;
    gIntrState.savedDpcr = *gDpcrReg;
    *gIrqStatReg = *gIntrMaskReg = 0;
    *gDpcrReg &= 0x77777777;
    ResetEntryInt();
    gIntrState.started = 0;
    return &gIntrState;
}

void *restartIntr(void) {
    if (gIntrState.started) {
        return 0;
    }
    HookEntryInt(gIntrState.jmpbuf);
    gIntrState.started = 1;
    *gIntrMaskReg = gIntrState.savedMask;
    *gDpcrReg = gIntrState.savedDpcr;
    ExitCriticalSection();
    return &gIntrState;
}

void memclr_8006BEE8(u32 *p, int n) {
    while (n--) {
        *p++ = 0;
    }
}

INCLUDE_ASM("asm/dh1/nonmatchings/psyq", ReturnFromException);

INCLUDE_ASM("asm/dh1/nonmatchings/psyq", ResetEntryInt);

INCLUDE_ASM("asm/dh1/nonmatchings/psyq", HookEntryInt);

INCLUDE_ASM("asm/dh1/nonmatchings/psyq", _96_remove);

INCLUDE_ASM("asm/dh1/nonmatchings/psyq", setjmp);

extern void *gVSyncCallbacks[];
extern volatile u32 *gRcnt1ModeReg;
extern volatile int gVSyncCount;
void trapIntrVSync();
void setIntrVSync(int index, void *func);

void *startIntrVSync(void) {
    *gRcnt1ModeReg = 0x107;
    gVSyncCount = 0;
    memclr_8006C060(gVSyncCallbacks, 8);
    InterruptCallback(0, trapIntrVSync);
    return setIntrVSync;
}

extern volatile int gVSyncCount;
extern void *gVSyncCallbacks[];

void trapIntrVSync(void) {
    int i;

    gVSyncCount++;
    for (i = 0; i < 8; i++) {
        if (gVSyncCallbacks[i]) {
            ((void (*)())gVSyncCallbacks[i])();
        }
    }
}

extern void *gVSyncCallbacks[];

void setIntrVSync(int index, void *func) {
    if (func != gVSyncCallbacks[index]) {
        gVSyncCallbacks[index] = func;
    }
}

void memclr_8006C060(u32 *p, int n) {
    while (n--) {
        *p++ = 0;
    }
}

extern u32 gDmaCallbacks[];
extern volatile u32 *gDicrReg;
void trapIntrDMA();
void *setIntrDMA();

void *startIntrDMA(void) {
    memclr_8006C308(gDmaCallbacks, 8);
    *gDicrReg = 0;
    InterruptCallback(3, trapIntrDMA);
    return setIntrDMA;
}

extern u32 gDmaCallbacks[];
extern volatile u32 *gDicrReg, *gDmaRegs;
extern char gDmaBusErrorText[], gDmaMadrText[];

void trapIntrDMA(void) {
    int i;
    u32 stat;

    while ((stat = (*gDicrReg >> 24) & 0x7F) != 0) {
        for (i = 0; stat && i < 7; i++, stat >>= 1) {
            if (stat & 1) {
                *gDicrReg &= (1 << (i + 24)) | 0xFFFFFF;
                if (gDmaCallbacks[i]) {
                    ((void (*)())gDmaCallbacks[i])();
                }
            }
        }
    }
    if ((*gDicrReg & 0xFF000000) == 0x80000000 || (*gDicrReg & 0x8000)) {
        printf(gDmaBusErrorText, *gDicrReg);
        for (i = 0; i < 7; i++) {
            printf(gDmaMadrText, i, gDmaRegs[i * 4]);
        }
    }
}

extern u32 gDmaCallbacks[];
extern volatile u32 *gDicrReg;

void *setIntrDMA(int ch, void (*func)()) {
    void *old = (void *)gDmaCallbacks[ch];

    if (func != old) {
        if (func != 0) {
            gDmaCallbacks[ch] = (u32)func;
            *gDicrReg = (*gDicrReg & 0xFFFFFF) | 0x800000 | (1 << (ch + 16));
        } else {
            gDmaCallbacks[ch] = 0;
            *gDicrReg = ((*gDicrReg & 0xFFFFFF) | 0x800000) & ~(1 << (ch + 16));
        }
    }
    return old;
}

void memclr_8006C308(u32 *p, int n) {
    while (n--) {
        *p++ = 0;
    }
}

u16 LoadTPage(u32 *pix, int tp, int abr, int x, int y, int w, int h) {
    RECT rect;

    rect.x = x;
    rect.y = y;
    rect.h = h;
    switch (tp) {
    case 0:
        rect.w = w / 4;
        break;
    case 1:
        rect.w = w / 2;
        break;
    case 2:
        rect.w = w;
        break;
    }
    LoadImage(&rect, pix);
    return GetTPage(tp, abr, x, y);
}

u16 LoadClut(u32 *clut, int x, int y) {
    RECT rect;

    rect.x = x;
    rect.y = y;
    rect.w = 256;
    rect.h = 1;
    LoadImage(&rect, clut);
    return GetClut(x, y);
}

u16 LoadClut2(u32 *clut, int x, int y) {
    RECT rect;

    rect.x = x;
    rect.y = y;
    rect.w = 16;
    rect.h = 1;
    LoadImage(&rect, clut);
    return GetClut(x, y);
}

#define getTPage(tp, abr, x, y)                                                                     \
    ((GetGraphType() == 1 || GetGraphType() == 2)                                                   \
         ? ((((tp) & 3) << 9) | (((abr) & 3) << 7) | (((y) & 0x300) >> 3) | (((x) & 0x3FF) >> 6)) \
         : ((((tp) & 3) << 7) | (((abr) & 3) << 5) | (((y) & 0x100) >> 4) | (((x) & 0x3FF) >> 6) | \
            (((y) & 0x200) << 2)))

DRAWENV *SetDefDrawEnv(DRAWENV *env, int x, int y, int w, int h) {
    int pal = (int)GetVideoMode();

    env->clip.x = x;
    env->clip.y = y;
    env->clip.w = w;
    env->tw.x = 0;
    env->tw.y = 0;
    env->tw.w = 0;
    env->tw.h = 0;
    env->r0 = 0;
    env->g0 = 0;
    env->b0 = 0;
    env->dtd = 1;
    env->clip.h = h;
    if (pal) {
        env->dfe = h < 289;
    } else {
        env->dfe = h < 257;
    }
    env->ofs[0] = x;
    env->ofs[1] = y;
    env->tpage = getTPage(0, 0, 640, 0);
    env->isbg = 0;
    return env;
}

DISPENV *SetDefDispEnv(DISPENV *env, int x, int y, int w, int h) {
    env->disp.x = x;
    env->disp.y = y;
    env->disp.w = w;
    env->screen.x = 0;
    env->screen.y = 0;
    env->screen.w = 0;
    env->screen.h = 0;
    env->isrgb24 = 0;
    env->isinter = 0;
    env->pad1 = 0;
    env->pad0 = 0;
    env->disp.h = h;
    return env;
}

extern void *gVideoMode;

void *SetVideoMode(void *func) {
    void *old = gVideoMode;

    gVideoMode = func;
    return old;
}

extern void *gVideoMode;

void *GetVideoMode(void) {
    return gVideoMode;
}

u16 GetTPage(int tp, int abr, int x, int y) {
    return (GetGraphType() == 1 || GetGraphType() == 2)
               ? (((tp & 3) << 9) | ((abr & 3) << 7) | ((y & 0x300) >> 3) | ((x & 0x3FF) >> 6))
               : (((tp & 3) << 7) | ((abr & 3) << 5) | ((y & 0x100) >> 4) | ((x & 0x3FF) >> 6) | ((y & 0x200) << 2));
}

u16 GetClut(int x, int y) {
    return (y << 6) | ((x >> 4) & 0x3F);
}

extern int (*gGpuPrintf)(char *fmt, ...);
extern char gDumpTPageText[];

void DumpTPage(u16 tpage) {
    if (GetGraphType() == 1 || GetGraphType() == 2) {
        (*gGpuPrintf)(gDumpTPageText, (tpage >> 9) & 3, (tpage >> 7) & 3, (tpage << 6) & 0x7C0, (tpage << 3) & 0x300);
    } else {
        (*gGpuPrintf)(gDumpTPageText, (tpage >> 7) & 3, (tpage >> 5) & 3, (tpage << 6) & 0x7C0,
                          ((tpage << 4) & 0x100) + ((tpage >> 2) & 0x200));
    }
}

extern char gDumpClutText[];
extern int (*gGpuPrintf)(char *fmt, ...);

void DumpClut(u16 clut) {
    (*gGpuPrintf)(gDumpClutText, (clut & 0x3F) << 4, clut >> 6);
}

void *NextPrim(void *p) {
    return (void *)(getaddr(p) | 0x80000000);
}

int IsEndPrim(void *p) {
    return getaddr(p) == 0xFFFFFF;
}

void AddPrim(void *ot, void *p) {
    setaddr(p, getaddr(ot));
    setaddr(ot, p);
}

void AddPrims(void *ot, void *p0, void *p1) {
    setaddr(p1, getaddr(ot));
    setaddr(ot, p0);
}

void CatPrim(void *p0, void *p1) {
    setaddr(p0, p1);
}

void TermPrim(void *p) {
    setaddr(p, 0xFFFFFF);
}

void SetSemiTrans(void *p, int abe) {
    if (abe) {
        ((P_TAG *)p)->code |= 2;
    } else {
        ((P_TAG *)p)->code &= ~2;
    }
}

void SetShadeTex(void *p, int tge) {
    if (tge) {
        ((P_TAG *)p)->code |= 1;
    } else {
        ((P_TAG *)p)->code &= ~1;
    }
}

void SetPolyF3(void *p) {
    setlen(p, 4);
    setcode(p, 0x20);
}

void SetPolyFT3(void *p) {
    setlen(p, 7);
    setcode(p, 0x24);
}

void SetPolyG3(void *p) {
    setlen(p, 6);
    setcode(p, 0x30);
}

void SetPolyGT3(void *p) {
    setlen(p, 9);
    setcode(p, 0x34);
}

void SetPolyF4(void *p) {
    setlen(p, 5);
    setcode(p, 0x28);
}

void SetPolyFT4(void *p) {
    setlen(p, 9);
    setcode(p, 0x2C);
}

void SetPolyG4(void *p) {
    setlen(p, 8);
    setcode(p, 0x38);
}

void SetPolyGT4(void *p) {
    setlen(p, 12);
    setcode(p, 0x3C);
}

void SetSprt8(void *p) {
    setlen(p, 3);
    setcode(p, 0x74);
}

void SetSprt16(void *p) {
    setlen(p, 3);
    setcode(p, 0x7C);
}

void SetSprt(void *p) {
    setlen(p, 4);
    setcode(p, 0x64);
}

void SetTile1(void *p) {
    setlen(p, 2);
    setcode(p, 0x68);
}

void SetTile8(void *p) {
    setlen(p, 2);
    setcode(p, 0x70);
}

void SetTile16(void *p) {
    setlen(p, 2);
    setcode(p, 0x78);
}

void SetTile(TILE *p) {
    setlen(p, 3);
    setcode(p, 0x60);
}

void SetLineF2(LINE_F2 *p) {
    setlen(p, 3);
    setcode(p, 0x40);
}

void SetLineG2(LINE_G2 *p) {
    setlen(p, 4);
    setcode(p, 0x50);
}

void SetLineF3(void *p) {
    setlen(p, 5);
    setcode(p, 0x48);
    ((u32 *)p)[5] = 0x55555555;
}

void SetLineG3(void *p) {
    setlen(p, 7);
    setcode(p, 0x58);
    ((u32 *)p)[7] = 0x55555555;
}

void SetLineF4(void *p) {
    setlen(p, 6);
    setcode(p, 0x4C);
    ((u32 *)p)[6] = 0x55555555;
}

void SetLineG4(void *p) {
    setlen(p, 9);
    setcode(p, 0x5C);
    ((u32 *)p)[9] = 0x55555555;
}

void SetBlockFill(void *p) {
    setlen(p, 3);
    setcode(p, 0x2);
}

void SetDrawMove(u32 *p) {
    setlen(p, 5);
    setcode(p, 1);
    p[2] = 0x80000000;
}

void SetDrawTPage(u32 *p, int dfe, int dtd, int tpage) {
    setlen(p, 1);
    p[1] = (GetGraphType() == 1 || GetGraphType() == 2)
               ? ((dtd ? 0xE1000800 : 0xE1000000) | (dfe ? 0x1000 : 0) | (tpage & 0x27FF))
               : ((dtd ? 0xE1000200 : 0xE1000000) | (dfe ? 0x400 : 0) | (tpage & 0x9FF));
}

void SetDrawLoad(u32 *p, RECT *r) {
    int n = (r->w * r->h + 1) / 2;
    int len = n + 4;

    if (n <= 0 || n > 11) {
        len = 0;
    }
    setlen(p, len);
    p[1] = 0x01000000;
    p[2] = 0xA0000000;
    p[3] = *(u32 *)&r->x;
    p[4] = *(u32 *)&r->w;
}

int MargePrim(void *p0, void *p1) {
    int len = ((P_TAG *)p0)->len + ((P_TAG *)p1)->len + 1;

    if (len > 0x20) {
        return -1;
    }
    setlen(p0, len);
    *(u32 *)p1 = 0;
    return 0;
}

extern int (*gGpuPrintf)(char *fmt, ...);
extern char gDumpClipText[], gDumpOfsText[], gDumpTwText[], gDumpDtdText[], gDumpDfeText[], gDumpTPageText[];

void DumpDrawEnv(DRAWENV *env) {
    (*gGpuPrintf)(gDumpClipText, env->clip.x, env->clip.y, env->clip.w, env->clip.h);
    (*gGpuPrintf)(gDumpOfsText, env->ofs[0], env->ofs[1]);
    (*gGpuPrintf)(gDumpTwText, env->tw.x, env->tw.y, env->tw.w, env->tw.h);
    (*gGpuPrintf)(gDumpDtdText, env->dtd);
    (*gGpuPrintf)(gDumpDfeText, env->dfe);
    if (GetGraphType() == 1 || GetGraphType() == 2) {
        (*gGpuPrintf)(gDumpTPageText, (env->tpage >> 9) & 3, (env->tpage >> 7) & 3, (env->tpage << 6) & 0x7C0,
                      (env->tpage << 3) & 0x300);
    } else {
        (*gGpuPrintf)(gDumpTPageText, (env->tpage >> 7) & 3, (env->tpage >> 5) & 3, (env->tpage << 6) & 0x7C0,
                      ((env->tpage << 4) & 0x100) + ((env->tpage >> 2) & 0x200));
    }
}

extern char gDumpDispText[], gDumpScreenText[], gDumpInterText[], gDumpRgb24Text[];

void DumpDispEnv(DISPENV *env) {
    (*gGpuPrintf)(gDumpDispText, env->disp.x, env->disp.y, env->disp.w, env->disp.h);
    (*gGpuPrintf)(gDumpScreenText, env->screen.x, env->screen.y, env->screen.w, env->screen.h);
    (*gGpuPrintf)(gDumpInterText, env->isinter);
    (*gGpuPrintf)(gDumpRgb24Text, env->isrgb24);
}

extern GpuEnv gGpuEnv;
extern int (*gGpuPrintf)(char *fmt, ...);
extern u32 (**gGpuFuncs)();
extern u32 gGpuFuncTable[];
extern int gGpuWidths[], gGpuHeights[];
extern char gResetGraphInfoText[], gResetGraphText[];

int ResetGraph(int mode) {
    switch (mode & 7) {
    case 0:
    case 3:
        printf(gResetGraphInfoText, gGpuFuncTable, &gGpuEnv);
        memset((u8 *)&gGpuEnv, 0, sizeof(GpuEnv));
        ResetCallback();
        GPU_cw((u32)gGpuFuncs & 0xFFFFFF);
        gGpuEnv.type = _reset((mode & 7) != 0);
        gGpuEnv.queue = 1;
        gGpuEnv.w = gGpuWidths[gGpuEnv.type];
        gGpuEnv.h = gGpuHeights[gGpuEnv.type];
        memset((u8 *)&gGpuEnv.draw, -1, sizeof(DRAWENV));
        memset((u8 *)&gGpuEnv.disp, -1, sizeof(DISPENV));
        return gGpuEnv.type;
    default:
        if (gGpuEnv.debug >= 2) {
            (*gGpuPrintf)(gResetGraphText, mode);
        }
        return gGpuFuncs[13](1);
    }
}

extern int (*gGpuPrintf)(char *fmt, ...);
extern GpuEnv gGpuEnv;

extern u32 (**gGpuFuncs)();
extern char gGraphReverseText[];

int SetGraphReverse(int mode) {
    u8 old = gGpuEnv.reverse;

    if (gGpuEnv.debug >= 2) {
        (*gGpuPrintf)(gGraphReverseText, mode);
    }
    gGpuEnv.reverse = mode;
    gGpuFuncs[4](gGpuFuncs[10](8) | (gGpuEnv.reverse ? 0x08000080 : 0x08000000));
    if (gGpuEnv.type == 2) {
        gGpuFuncs[4](gGpuEnv.reverse ? 0x20000501 : 0x20000504);
    }
    return old;
}

extern char gGraphDebugText[];

int SetGraphDebug(int level) {
    u8 old = gGpuEnv.debug;

    gGpuEnv.debug = level;
    if (level & 0xFF) {
        (*gGpuPrintf)(gGraphDebugText, gGpuEnv.debug, gGpuEnv.type, gGpuEnv.reverse);
    }
    return old;
}

extern u32 (**gGpuFuncs)();
extern char gGraphQueueText[];

int SetGraphQueue(int mode) {
    u8 old = gGpuEnv.queue;

    if (gGpuEnv.debug >= 2) {
        (*gGpuPrintf)(gGraphQueueText, mode);
    }
    if (mode != gGpuEnv.queue) {
        gGpuFuncs[13](1);
        gGpuEnv.queue = mode;
        DMACallback(2, 0);
    }
    return old;
}

int GetGraphType(void) {
    return gGpuEnv.type;
}

int GetGraphDebug(void) {
    return gGpuEnv.debug;
}

extern char gDrawSyncCallbackText[];
extern void *gGpuSyncCallback;

void *DrawSyncCallback(void (*func)()) {
    void *old;

    if (gGpuEnv.debug >= 2) {
        (*gGpuPrintf)(gDrawSyncCallbackText, func);
    }
    old = gGpuSyncCallback;
    gGpuSyncCallback = func;
    return old;
}

extern u32 (**gGpuFuncs)();
extern char gDispMaskText[];

void SetDispMask(int mask) {
    if (gGpuEnv.debug >= 2) {
        (*gGpuPrintf)(gDispMaskText, mask);
    }
    if (mask == 0) {
        memset((u8 *)&gGpuEnv.disp, -1, sizeof(DISPENV));
    }
    gGpuFuncs[4](mask ? 0x03000000 : 0x03000001);
}

extern u32 (**gGpuFuncs)();
extern char gDrawSyncText[];

int DrawSync(int mode) {
    if (gGpuEnv.debug >= 2) {
        (*gGpuPrintf)(gDrawSyncText, mode);
    }
    return gGpuFuncs[15](mode);
}

extern char gBadRectText[], gRectText[], gRectNameText[];

void checkRECT(char *name, RECT *rect) {
    switch (gGpuEnv.debug) {
    case 1:
        if (rect->w > gGpuEnv.w || rect->w + rect->x > gGpuEnv.w || rect->y > gGpuEnv.h ||
            rect->y + rect->h > gGpuEnv.h || rect->w <= 0 || rect->x < 0 || rect->y < 0 || rect->h <= 0) {
            (*gGpuPrintf)(gBadRectText, name);
            (*gGpuPrintf)(gRectText, rect->x, rect->y, rect->w, rect->h);
        }
        break;
    case 2:
        (*gGpuPrintf)(gRectNameText, name);
        (*gGpuPrintf)(gRectText, rect->x, rect->y, rect->w, rect->h);
        break;
    }
}

extern u32 (**gGpuFuncs)();
extern char gClearImageText[];

int ClearImage(RECT *rect, u8 r, u8 g, u8 b) {
    checkRECT(gClearImageText, rect);
    return gGpuFuncs[2](gGpuFuncs[3], rect, 8, (b << 16) | (g << 8) | r);
}

extern u32 (**gGpuFuncs)();
extern char gLoadImageText[];

int LoadImage(RECT *rect, u32 *p) {
    checkRECT(gLoadImageText, rect);
    return gGpuFuncs[2](gGpuFuncs[8], rect, 8, p);
}

extern u32 (**gGpuFuncs)();
extern char gStoreImageText[];

int StoreImage(RECT *rect, u32 *p) {
    checkRECT(gStoreImageText, rect);
    return gGpuFuncs[2](gGpuFuncs[7], rect, 8, p);
}

extern u32 (**gGpuFuncs)();
extern char gMoveImageText[];
extern u32 gMoveImagePacket[5];

int MoveImage(RECT *rect, int x, int y) {
    checkRECT(gMoveImageText, rect);
    if (rect->w == 0 || rect->h == 0) {
        return -1;
    }
    gMoveImagePacket[2] = ((u32 *)rect)[0];
    gMoveImagePacket[3] = (y << 16) | (x & 0xFFFF);
    gMoveImagePacket[4] = ((u32 *)rect)[1];
    return gGpuFuncs[2](gGpuFuncs[6], gMoveImagePacket, 0x14, 0);
}

extern char gClearOTagText[];
extern u32 gOTagEnd;

u32 *ClearOTag(u32 *ot, int n) {
    if (gGpuEnv.debug >= 2) {
        (*gGpuPrintf)(gClearOTagText, ot, n);
    }
    while (--n) {
        setlen(ot, 0);
        setaddr(ot, ot + 1);
        ot++;
    }
    *ot = (u32)&gOTagEnd & 0xFFFFFF;
    return ot;
}

extern u32 (**gGpuFuncs)();
extern char gClearOTagRText[];
extern u32 gOTagEnd;

u32 *ClearOTagR(u32 *ot, int n) {
    if (gGpuEnv.debug >= 2) {
        (*gGpuPrintf)(gClearOTagRText, ot, n);
    }
    gGpuFuncs[11](ot, n);
    *ot = (u32)&gOTagEnd & 0xFFFFFF;
    return ot;
}

extern u32 (**gGpuFuncs)();

void DrawPrim(void *p) {
    int len = ((P_TAG *)p)->len;

    gGpuFuncs[15](0);
    gGpuFuncs[5]((u32 *)p + 1, len);
}

extern u32 (**gGpuFuncs)();
extern char gDrawOTagText[];

void DrawOTag(u32 *p) {
    if (gGpuEnv.debug >= 2) {
        (*gGpuPrintf)(gDrawOTagText, p);
    }
    gGpuFuncs[2](gGpuFuncs[6], p, 0, 0);
}

extern u32 (**gGpuFuncs)();
extern char gPutDrawEnvText[];

DRAWENV *PutDrawEnv(DRAWENV *env) {
    if (gGpuEnv.debug >= 2) {
        (*gGpuPrintf)(gPutDrawEnvText, env);
    }
    SetDrawEnv(&env->dr_env, env);
    env->dr_env.tag |= 0xFFFFFF;
    gGpuFuncs[2](gGpuFuncs[6], &env->dr_env, 0x40, 0);
    memcpy_8006FC1C(&gGpuEnv.draw, env, sizeof(DRAWENV));
    return env;
}

extern u32 (**gGpuFuncs)();
extern char gDrawOTagEnvText[];

void DrawOTagEnv(u32 *p, DRAWENV *env) {
    if (gGpuEnv.debug >= 2) {
        (*gGpuPrintf)(gDrawOTagEnvText, p, env);
    }
    SetDrawEnv(&env->dr_env, env);
    setaddr(&env->dr_env, p);
    gGpuFuncs[2](gGpuFuncs[6], &env->dr_env, 0x40, 0);
    memcpy_8006FC1C(&gGpuEnv.draw, env, sizeof(DRAWENV));
}

extern u8 gCurDrawEnv[];

void *GetDrawEnv(void *env) {
    memcpy_8006FC1C(env, gCurDrawEnv, 0x5C);
    return env;
}

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq", D_8007B714);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq", D_8007B724);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq", gUnexpectedIntrText);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq", gIntrTimeoutText);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq", gDmaBusErrorText);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq", gDmaMadrText);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq", gDumpTPageText);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq", gDumpClutText);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq", gDumpClipText);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq", gDumpOfsText);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq", gDumpTwText);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq", gDumpDtdText);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq", gDumpDfeText);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq", gDumpDispText);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq", gDumpScreenText);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq", gDumpInterText);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq", gDumpRgb24Text);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq", D_8007B88C);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq", gResetGraphInfoText);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq", gResetGraphText);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq", gGraphReverseText);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq", gGraphDebugText);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq", gGraphQueueText);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq", gDrawSyncCallbackText);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq", gDispMaskText);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq", gDrawSyncText);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq", gBadRectText);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq", gRectText);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq", gRectNameText);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq", gClearImageText);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq", gLoadImageText);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq", gStoreImageText);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq", gMoveImageText);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq", gClearOTagText);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq", gClearOTagRText);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq", gDrawOTagText);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq", gPutDrawEnvText);

INCLUDE_RODATA("asm/dh1/nonmatchings/psyq", gDrawOTagEnvText);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gCtorsDone);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", D_8008B37C);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", D_8008B380);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", D_8008B39C);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", D_8008B3A0);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gVSyncGpuStat);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gVSyncHCount);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gVSyncLastHCount);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gVSyncLastCount);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gIntrState);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", D_8008B3B8);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", D_8008B3E4);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", D_8008B3E8);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", D_8008B3F0);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", D_8008C41C);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gCallbackFuncs);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gIrqStatReg);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gIntrMaskReg);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gDpcrReg);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gIntrTimeoutCount);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gVSyncCallbacks);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gVSyncCount);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gRcnt1ModeReg);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gDicrReg);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gDmaCallbacks);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gDmaRegs);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gVideoMode);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gGpuFuncTable);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gGpuFuncs);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gGpuPrintf);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gGpuEnv);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", D_8008C4F0);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", D_8008C4F4);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gGpuSyncCallback);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gCurDrawEnv);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gCurDispEnv);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", D_8008C55C);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", D_8008C560);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", D_8008C564);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", D_8008C568);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gGpuWidths);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gGpuHeights);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gMoveImagePacket);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", D_8008C59C);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", D_8008C5A0);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", D_8008C5A4);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gOTagEnd);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gGpuDataReg);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gGpuStatusReg);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gGpuDmaAddr);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gGpuDmaCount);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gGpuDmaCtrl);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gOtcDmaAddr);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gOtcDmaCount);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gOtcDmaCtrl);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gGpuDmaEnable);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gGpuLastJob);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", D_8008C5E4);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", D_8008C5E8);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gGpuQueueIn);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gGpuQueueOut);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gAddQueIntrMask);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gExeQueIntrMask);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gGpuResetIntrMask);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gGpuTimeoutVblank);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gGpuTimeoutPolls);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", D_8008C60C);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", D_8008C61C);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", D_8008C79C);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", D_8008C7A8);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", D_8008C7AC);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", D_8008CA2C);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", D_8008CAAC);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gCdComHasParam);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gLibCdSyncCallback);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gLibCdReadyCallback);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gLibCdDebug);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gLibCdStatus);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gLibCdError);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gLibCdShellOpens);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gLibCdLastPos);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gLibCdMode);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gCdComNames);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gCdIntrNames);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gCdComAttr);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", D_80090C80);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", D_80090D00);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", D_80090D80);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gLibCdTestParmNum);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gCdReg0);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gCdReg1);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gCdReg2);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gCdReg3);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gCdComDelay);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gCdSpuRegs);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gCdIntr);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gCdVersionText);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gCdBusDelay);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gCdDmaEnable);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gCdDmaAddr);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gCdDmaCount);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gCdDmaCtrl);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gCdCachedDir);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gCdCachedMedia);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gCdReadCallback);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gCdReadState);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", D_80090E58);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", D_80090E5C);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", D_80090E60);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", D_80090E64);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", D_80090E68);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", D_80090E6C);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", D_80090E70);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", D_80090E74);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", D_80090E78);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", D_80090E7C);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", D_80090E90);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", D_80090E9C);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gStCdReg0);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gStCdReg2);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gStCdReg3);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gStCdDelayReg);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gStComDelayReg);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gStDpcrReg);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gStDicrReg);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gStMdecOutDmaCtrl);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gStCdDmaCtrl);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gStreamIntrResult);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gSpuStartState);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gSpuTransferMode);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gSpuReverbOn);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gSpuReverbAreaOn);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gSpuReverbAreaAddr);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gSpuReverbMode);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gSpuReverbDepthLeft);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gSpuReverbDelay);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gSpuReverbFeedback);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gSpuCentreNotes);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gSpuEvDma);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gSpuKeyStat);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gSpuZeroBlock);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gSpuStarted);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gSpuWaitCount);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gSpuTransferAddr);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gSpuRegs);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gSpuDmaAddr);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gSpuDmaCount);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gSpuDmaCtrl);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gSpuDpcrReg);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gSpuDelayReg);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gSpuTransMode);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", D_800913D8);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gSpuAddrMode);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gSpuAddrShift);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gSpuAddrUnit);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gSpuAddrMask);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gSpuTransferDone);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gSpuTransferCallback);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", D_800913F4);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gSpuStartBlock);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gSpuDmaRead);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gSpuDmaSource);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gSpuDmaBlocks);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gSpuMallocMax);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gSpuMallocUsed);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gSpuMemList);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gSpuReverbAreaAddrs);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gSpuReverbParams);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", D_80091718);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gMdecQuantTable);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gDctQuantY);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gDctQuantC);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gMdecCosTable);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gDctCosTable);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gMdecInDmaAddr);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gMdecInDmaCount);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gMdecInDmaCtrl);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gMdecOutDmaAddr);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gMdecOutDmaCount);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gMdecOutDmaCtrl);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gMdecDataReg);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gMdecStatusReg);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gMdecDmaEnable);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", D_800921E0);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", D_800A21E0);

INCLUDE_DATA("asm/dh1/nonmatchings/psyq", gPrintSpecInit);
