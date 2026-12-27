#include "common.h"
#include "psyq/libcd.h"
#include "psyq/gpu_env.h"
#include "psyq/stdarg.h"

#define LIMIT(x, lo, hi) ((x) < (lo) ? (lo) : (x) > (hi) ? (hi) : (x))

extern volatile GpuEnv gGpuEnv;
extern int (*gGpuPrintf)(char *fmt, ...);
extern u32 (**gGpuFuncs)();
extern char gPutDispEnvText[];

DISPENV *PutDispEnv(DISPENV *env) {
    int h1, v1, h2, v2;
    int type;
    u32 mode = 0x08000000;

    if (gGpuEnv.debug >= 2) {
        (*gGpuPrintf)(gPutDispEnvText, env);
    }
    type = gGpuEnv.type;
    gGpuFuncs[4]((type == 1 || type == 2 ? ((env->disp.y & 0xFFF) << 12) | (get_dx(&env->disp) & 0xFFF)
                                         : ((env->disp.y & 0x3FF) << 10) | (env->disp.x & 0x3FF)) |
                 0x05000000);
    if (gGpuEnv.disp.screen.x != env->screen.x || gGpuEnv.disp.screen.y != env->screen.y ||
        gGpuEnv.disp.screen.w != env->screen.w || gGpuEnv.disp.screen.h != env->screen.h) {
        env->pad0 = GetVideoMode();
        h1 = env->screen.x * 10 + 0x260;
        v1 = env->screen.y + (env->pad0 ? 0x13 : 0x10);
        h2 = h1 + (env->screen.w ? env->screen.w * 10 : 0xA00);
        v2 = v1 + (env->screen.h ? env->screen.h : 0xF0);
        h1 = LIMIT(h1, 500, 3290);
        h2 = LIMIT(h2, h1 + 80, 3290);
        v1 = LIMIT(v1, 16, env->pad0 ? 310 : 256);
        v2 = LIMIT(v2, v1 + 2, env->pad0 ? 312 : 258);
        gGpuFuncs[4](0x06000000 | ((h2 & 0xFFF) << 12) | (h1 & 0xFFF));
        gGpuFuncs[4](0x07000000 | ((v2 & 0x3FF) << 10) | (v1 & 0x3FF));
    }
    if (*(u32 *)&gGpuEnv.disp.isinter != *(u32 *)&env->isinter || gGpuEnv.disp.disp.x != env->disp.x ||
        gGpuEnv.disp.disp.y != env->disp.y || gGpuEnv.disp.disp.w != env->disp.w || gGpuEnv.disp.disp.h != env->disp.h) {
        env->pad0 = GetVideoMode();
        if (env->pad0 == 1) {
            mode |= 8;
        }
        if (env->isrgb24) {
            mode |= 0x10;
        }
        if (env->isinter) {
            mode |= 0x20;
        }
        if (gGpuEnv.reverse) {
            mode |= 0x80;
        }
        if (env->disp.w <= 280) {
        } else if (env->disp.w <= 352) {
            mode |= 1;
        } else if (env->disp.w <= 400) {
            mode |= 0x40;
        } else if (env->disp.w <= 560) {
            mode |= 2;
        } else {
            mode |= 3;
        }
        if (env->disp.h <= (env->pad0 ? 288 : 256)) {
        } else {
            mode |= 0x24;
        }
        gGpuFuncs[4](mode);
    }
    memcpy(&gGpuEnv.disp, env, sizeof(DISPENV));
    return env;
}

extern u8 gCurDispEnv[];

void *GetDispEnv(void *env) {
    memcpy(env, gCurDispEnv, 0x14);
    return env;
}

extern u32 (**gGpuFuncs)();

u32 GetODE(void) {
    return gGpuFuncs[14]() >> 31;
}

void SetTexWindow(u32 *p, void *tw) {
    setlen(p, 2);
    p[1] = get_tw(tw);
    p[2] = 0;
}

u32 get_cs(s16 x, s16 y);
u32 get_ce(s16 x, s16 y);

void SetDrawArea(DR_AREA *p, RECT *r) {
    setlen(p, 2);
    p->code[0] = get_cs(r->x, r->y);
    p->code[1] = get_ce(r->x + r->w - 1, r->y + r->h - 1);
}

void SetDrawOffset(u32 *p, s16 *ofs) {
    setlen(p, 2);
    p[1] = get_ofs(ofs[0], ofs[1]);
    p[2] = 0;
}

void SetPriority(u32 *p, int pbc, int pbw) {
    setlen(p, 2);
    p[1] = 0xE6000000 | (pbc ? 2 : 0) | (pbw != 0);
    p[2] = 0;
}

u32 get_mode(int dfe, int dtd, u16 tpage);

void SetDrawMode(DR_MODE *p, int dfe, int dtd, int tpage, RECT *tw) {
    setlen(p, 2);
    p->code[0] = get_mode(dfe, dtd, tpage);
    p->code[1] = get_tw(tw);
}

static __inline__ int min(int a, int b) {
    if (a > b) {
        a = b;
    }
    return a;
}

extern volatile GpuEnv gGpuEnv;
u32 get_mode(int dfe, int dtd, u16 tpage);
u32 get_cs(s16 x, s16 y);
u32 get_ce(s16 x, s16 y);
u32 get_ofs(s16 x, s16 y);
u32 get_tw(RECT *tw);

void SetDrawEnv(DR_ENV *packet, DRAWENV *env) {
    u32 *p = (u32 *)packet;
    RECT r;
    int len;

    p[1] = get_cs(env->clip.x, env->clip.y);
    p[2] = get_ce((s16)(env->clip.w + env->clip.x - 1), (s16)(env->clip.y + env->clip.h - 1));
    p[3] = get_ofs(env->ofs[0], env->ofs[1]);
    p[4] = get_mode(env->dfe, env->dtd, env->tpage);
    p[5] = get_tw(&env->tw);
    p[6] = 0xE6000000;
    len = 7;
    if (env->isbg) {
        r.x = env->clip.x;
        r.y = env->clip.y;
        r.w = env->clip.w;
        r.h = env->clip.h;
        r.w = r.w < 0 ? 0 : min(r.w, gGpuEnv.w - 1);
        r.h = r.h < 0 ? 0 : min(r.h, gGpuEnv.h - 1);
        if ((r.x & 0x3F) || (r.w & 0x3F)) {
            r.x -= env->ofs[0];
            r.y -= env->ofs[1];
            p[len++] = 0x60000000 | (env->b0 << 16) | (env->g0 << 8) | env->r0;
            p[len++] = *(u32 *)&r.x;
            p[len++] = *(u32 *)&r.w;
            r.x += env->ofs[0];
            r.y += env->ofs[1];
        } else {
            p[len++] = 0x02000000 | (env->b0 << 16) | (env->g0 << 8) | env->r0;
            p[len++] = *(u32 *)&r.x;
            p[len++] = *(u32 *)&r.w;
        }
    }
    setlen(p, len - 1);
}

extern volatile GpuEnv gGpuEnv;

u32 get_mode(int dfe, int dtd, u16 tpage) {
    u8 type = gGpuEnv.type;

    if (type == 1 || type == 2) {
        return (dtd ? 0xE1000800 : 0xE1000000) | (dfe ? 0x1000 : 0) | (tpage & 0x27FF);
    }
    return (dtd ? 0xE1000200 : 0xE1000000) | (dfe ? 0x400 : 0) | (tpage & 0x9FF);
}

extern volatile GpuEnv gGpuEnv;

u32 get_cs(s16 x, s16 y) {
    u8 type;

    x = x < 0 ? 0 : min(x, gGpuEnv.w - 1);
    y = y < 0 ? 0 : min(y, gGpuEnv.h - 1);
    type = gGpuEnv.type;
    if (type == 1 || type == 2) {
        return 0xE3000000 | ((y & 0xFFF) << 12) | (x & 0xFFF);
    }
    return 0xE3000000 | ((y & 0x3FF) << 10) | (x & 0x3FF);
}

extern volatile GpuEnv gGpuEnv;

u32 get_ce(s16 x, s16 y) {
    u8 type;

    x = x < 0 ? 0 : min(x, gGpuEnv.w - 1);
    y = y < 0 ? 0 : min(y, gGpuEnv.h - 1);
    type = gGpuEnv.type;
    if (type == 1 || type == 2) {
        return 0xE4000000 | ((y & 0xFFF) << 12) | (x & 0xFFF);
    }
    return 0xE4000000 | ((y & 0x3FF) << 10) | (x & 0x3FF);
}

extern volatile GpuEnv gGpuEnv;

u32 get_ofs(s16 x, s16 y) {
    u8 type = gGpuEnv.type;

    if (type == 1 || type == 2) {
        return 0xE5000000 | ((y & 0xFFF) << 12) | (x & 0xFFF);
    }
    return 0xE5000000 | ((y & 0x7FF) << 11) | (x & 0x7FF);
}

u32 get_tw(RECT *tw) {
    int pr[4];

    if (tw) {
        pr[0] = (tw->x & 0xFF) >> 3;
        pr[2] = (-tw->w & 0xFF) >> 3;
        pr[1] = (tw->y & 0xFF) >> 3;
        pr[3] = (-tw->h & 0xFF) >> 3;
        return 0xE2000000 | (pr[1] << 15) | (pr[0] << 10) | (pr[3] << 5) | pr[2];
    }
    return 0;
}

extern volatile GpuEnv gGpuEnv;

int get_dx(RECT *rect) {
    switch (gGpuEnv.type) {
    case 1:
        return gGpuEnv.reverse ? 0x400 - rect->x - rect->w : rect->x;
    case 2:
        return gGpuEnv.reverse ? 0x400 - rect->x - rect->w / 2 : rect->x / 2;
    default:
        return rect->x;
    }
}

extern volatile u32 *gGpuStatusReg;

u32 _status(void) {
    return *gGpuStatusReg;
}

extern volatile u32 *gOtcDmaAddr, *gOtcDmaCount, *gOtcDmaCtrl, *gGpuDmaEnable;
void set_alarm(void);

int _otc(u32 *ot, int n) {
    *gGpuDmaEnable |= 0x08000000;
    *gOtcDmaCtrl = 0;
    *gOtcDmaAddr = (u32)&ot[n - 1];
    *gOtcDmaCount = n;
    *gOtcDmaCtrl = 0x11000002;
    set_alarm();
    while (*gOtcDmaCtrl & 0x01000000) {
        if (get_alarm()) {
            return -1;
        }
    }
    return n;
}

extern volatile GpuEnv gGpuEnv;
extern u32 gClearPacket[], gClearRestorePacket[];

int _clr(RECT *rect, u32 color) {
    rect->w = rect->w < 0 ? 0 : min(rect->w, gGpuEnv.w - 1);
    rect->h = rect->h < 0 ? 0 : min(rect->h, gGpuEnv.h - 1);
    if ((rect->x & 0x3F) || (rect->w & 0x3F)) {
        gClearPacket[0] = 0x07000000 | ((u32)gClearRestorePacket & 0xFFFFFF);
        gClearPacket[1] = 0xE3000000;
        gClearPacket[2] = 0xE4FFFFFF;
        gClearPacket[3] = 0xE5000000;
        gClearPacket[4] = 0xE6000000;
        gClearPacket[5] = 0x60000000 | (color & 0xFFFFFF);
        gClearPacket[6] = *(u32 *)&rect->x;
        gClearPacket[7] = *(u32 *)&rect->w;
        gClearRestorePacket[0] = 0x03FFFFFF;
        gClearRestorePacket[1] = 0xE3000000 | _param(3);
        gClearRestorePacket[2] = 0xE4000000 | _param(4);
        gClearRestorePacket[3] = 0xE5000000 | _param(5);
    } else {
        gClearPacket[0] = 0x04FFFFFF;
        gClearPacket[1] = 0xE6000000;
        gClearPacket[2] = 0x02000000 | (color & 0xFFFFFF);
        gClearPacket[3] = *(u32 *)&rect->x;
        gClearPacket[4] = *(u32 *)&rect->w;
    }
    _cwc(gClearPacket);
    return 0;
}

#define CLAMP(v, hi) ((v) < 0 ? 0 : (hi) < (v) ? (hi) : (v))

extern volatile GpuEnv gGpuEnv;
extern volatile u32 *gGpuStatusReg, *gGpuDataReg, *gGpuDmaAddr, *gGpuDmaCount, *gGpuDmaCtrl;

int _dws(RECT *rect, u32 *p) {
    int n, blocks, size;
    int masked = 0;

    set_alarm();
    rect->w = CLAMP(rect->w, gGpuEnv.w);
    rect->h = CLAMP(rect->h, gGpuEnv.h);
    size = (rect->w * rect->h + 1) / 2;
    if (size <= 0) {
        return -1;
    }
    n = size % 16;
    blocks = size / 16;
    while (!(*gGpuStatusReg & 0x04000000)) {
        if (get_alarm()) {
            return -1;
        }
    }
    *gGpuStatusReg = 0x04000000;
    *gGpuDataReg = 0x01000000;
    *gGpuDataReg = masked ? 0xB0000000 : 0xA0000000;
    *gGpuDataReg = *(u32 *)&rect->x;
    *gGpuDataReg = *(u32 *)&rect->w;
    while (n--) {
        *gGpuDataReg = *p++;
    }
    if (blocks) {
        *gGpuStatusReg = 0x04000002;
        *gGpuDmaAddr = (u32)p;
        *gGpuDmaCount = (blocks << 16) | 0x10;
        *gGpuDmaCtrl = 0x01000201;
    }
    return 0;
}

extern volatile GpuEnv gGpuEnv;
extern volatile u32 *gGpuStatusReg, *gGpuDataReg, *gGpuDmaAddr, *gGpuDmaCount, *gGpuDmaCtrl;

int _drs(RECT *rect, u32 *p) {
    int n, blocks, size;

    set_alarm();
    rect->w = CLAMP(rect->w, gGpuEnv.w);
    rect->h = CLAMP(rect->h, gGpuEnv.h);
    size = (rect->w * rect->h + 1) / 2;
    if (size <= 0) {
        return -1;
    }
    n = size % 16;
    blocks = size / 16;
    while (!(*gGpuStatusReg & 0x04000000)) {
        if (get_alarm()) {
            return -1;
        }
    }
    *gGpuStatusReg = 0x04000000;
    *gGpuDataReg = 0x01000000;
    *gGpuDataReg = 0xC0000000;
    *gGpuDataReg = *(u32 *)&rect->x;
    *gGpuDataReg = *(u32 *)&rect->w;
    while (!(*gGpuStatusReg & 0x08000000)) {
        if (get_alarm()) {
            return -1;
        }
    }
    while (n--) {
        *p++ = *gGpuDataReg;
    }
    if (blocks) {
        *gGpuStatusReg = 0x04000003;
        *gGpuDmaAddr = (u32)p;
        *gGpuDmaCount = (blocks << 16) | 0x10;
        *gGpuDmaCtrl = 0x01000200;
    }
    return 0;
}

extern volatile u32 *gGpuStatusReg;
extern u8 gGpuCtrlShadow[];

void _ctl(u32 n) {
    *gGpuStatusReg = n;
    gGpuCtrlShadow[n >> 24] = n;
}

extern u8 gGpuCtrlShadow[];

int _getctl(int n) {
    return gGpuCtrlShadow[n];
}

extern volatile u32 *gGpuStatusReg, *gGpuDataReg;

int _cwb(u32 *p, int n) {
    *gGpuStatusReg = 0x04000000;
    while (n--) {
        *gGpuDataReg = *p++;
    }
    return 0;
}

extern volatile u32 *gGpuStatusReg, *gGpuDmaAddr, *gGpuDmaCount, *gGpuDmaCtrl;

void _cwc(u32 addr) {
    *gGpuStatusReg = 0x04000002;
    *gGpuDmaAddr = addr;
    *gGpuDmaCount = 0;
    *gGpuDmaCtrl = 0x01000401;
}

extern volatile u32 *gGpuStatusReg;
extern volatile u32 *gGpuDataReg;

u32 _param(u32 n) {
    *gGpuStatusReg = n | 0x10000000;
    return *gGpuDataReg & 0xFFFFFF;
}

int _addque(int a, int b, int c) {
    return _addque2(a, b, 0, c);
}

typedef struct {
    void (*func)();
    u32 arg1;
    u32 arg2;
} GpuJob;

typedef struct {
    void (*func)();
    u32 arg1;
    u32 arg2;
    u32 data[21];
} GpuQueue;

extern volatile GpuEnv gGpuEnv;
extern volatile GpuQueue gGpuQueue[64];
extern volatile GpuJob gGpuLastJob;
extern volatile int gGpuQueueIn, gGpuQueueOut;
extern int gAddQueIntrMask;
extern volatile u32 *gGpuStatusReg, *gGpuDmaCtrl;
int _exeque(void);

int _addque2(void (*func)(), u32 arg1, int size, u32 arg2) {
    int i;

    set_alarm();
    while (((gGpuQueueIn + 1) & 0x3F) == gGpuQueueOut) {
        if (get_alarm()) {
            return -1;
        }
        _exeque();
    }
    gAddQueIntrMask = SetIntrMask(0);
    gGpuEnv.busy = 1;
    if (gGpuEnv.queue == 0 ||
        (gGpuQueueIn == gGpuQueueOut && !(*gGpuDmaCtrl & 0x01000000) && gGpuEnv.syncCallback == 0)) {
        while (!(*gGpuStatusReg & 0x04000000)) {
        }
        func(arg1, arg2);
        gGpuLastJob.func = func;
        gGpuLastJob.arg1 = arg1;
        gGpuLastJob.arg2 = arg2;
        SetIntrMask(gAddQueIntrMask);
        return 0;
    }
    DMACallback(2, _exeque);
    if (size) {
        for (i = 0; i < size / 4; i++) {
            gGpuQueue[gGpuQueueIn].data[i] = ((u32 *)arg1)[i];
        }
        gGpuQueue[gGpuQueueIn].arg1 = (u32)gGpuQueue[gGpuQueueIn].data;
    } else {
        gGpuQueue[gGpuQueueIn].arg1 = arg1;
    }
    gGpuQueue[gGpuQueueIn].arg2 = arg2;
    gGpuQueue[gGpuQueueIn].func = func;
    gGpuQueueIn = (gGpuQueueIn + 1) & 0x3F;
    SetIntrMask(gAddQueIntrMask);
    _exeque();
    return (gGpuQueueIn - gGpuQueueOut) & 0x3F;
}

extern volatile GpuEnv gGpuEnv;
extern volatile GpuQueue gGpuQueue[64];
extern volatile GpuJob gGpuLastJob;
extern volatile int gGpuQueueIn, gGpuQueueOut;
extern int gExeQueIntrMask;
extern volatile u32 *gGpuStatusReg, *gGpuDmaCtrl;

int _exeque(void) {
    if (*gGpuDmaCtrl & 0x01000000) {
        return 1;
    }
    gExeQueIntrMask = SetIntrMask(0);
    while (gGpuQueueIn != gGpuQueueOut && !(*gGpuDmaCtrl & 0x01000000)) {
        if (((gGpuQueueOut + 1) & 0x3F) == gGpuQueueIn && gGpuEnv.syncCallback == 0) {
            DMACallback(2, 0);
        }
        while (!(*gGpuStatusReg & 0x04000000)) {
        }
        gGpuQueue[gGpuQueueOut].func(gGpuQueue[gGpuQueueOut].arg1, gGpuQueue[gGpuQueueOut].arg2);
        gGpuLastJob.func = gGpuQueue[gGpuQueueOut].func;
        gGpuLastJob.arg1 = gGpuQueue[gGpuQueueOut].arg1;
        gGpuLastJob.arg2 = gGpuQueue[gGpuQueueOut].arg2;
        gGpuQueueOut = (gGpuQueueOut + 1) & 0x3F;
    }
    SetIntrMask(gExeQueIntrMask);
    if (gGpuQueueIn == gGpuQueueOut && !(*gGpuDmaCtrl & 0x01000000) && gGpuEnv.busy && gGpuEnv.syncCallback) {
        gGpuEnv.busy = 0;
        gGpuEnv.syncCallback();
    }
    return (gGpuQueueIn - gGpuQueueOut) & 0x3F;
}

extern volatile int gGpuQueueIn, gGpuQueueOut;
extern volatile GpuQueue gGpuQueue[64];
extern int gGpuResetIntrMask;
extern volatile u32 *gGpuStatusReg, *gGpuDmaCtrl, *gGpuDmaEnable;
extern u8 gGpuCtrlShadow[];

int _reset(int mode) {
    gGpuResetIntrMask = SetIntrMask(0);
    gGpuQueueIn = gGpuQueueOut = 0;
    switch (mode & 7) {
    case 0:
        *gGpuDmaCtrl = 0x401;
        *gGpuDmaEnable |= 0x800;
        *gGpuStatusReg = 0;
        memset_80083B40(gGpuCtrlShadow, 0, 0x100);
        memset_80083B40((u8 *)gGpuQueue, 0, sizeof(gGpuQueue));
        break;
    case 1:
        *gGpuDmaCtrl = 0x401;
        *gGpuDmaEnable |= 0x800;
        *gGpuStatusReg = 0x02000000;
        *gGpuStatusReg = 0x01000000;
        break;
    }
    SetIntrMask(gGpuResetIntrMask);
    if ((mode & 7) == 0) {
        return _version(mode);
    }
    return 0;
}

extern volatile int gGpuQueueIn, gGpuQueueOut;
extern volatile u32 *gGpuStatusReg, *gGpuDmaCtrl;

int _sync(int mode) {
    int n;

    if (mode == 0) {
        set_alarm();
        while (gGpuQueueIn != gGpuQueueOut) {
            _exeque();
            if (get_alarm()) {
                return -1;
            }
        }
        while ((*gGpuDmaCtrl & 0x01000000) || !(*gGpuStatusReg & 0x04000000)) {
            if (get_alarm()) {
                return -1;
            }
        }
        return 0;
    }
    n = (gGpuQueueIn - gGpuQueueOut) & 0x3F;
    if (n) {
        _exeque();
    }
    if ((*gGpuDmaCtrl & 0x01000000) || !(*gGpuStatusReg & 0x04000000)) {
        return n ? n : 1;
    }
    return n;
}

extern int gGpuTimeoutVblank;
extern int gGpuTimeoutPolls;

void set_alarm(void) {
    gGpuTimeoutVblank = VSync(-1) + 240;
    gGpuTimeoutPolls = 0;
}

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", get_alarm);

extern volatile u32 *gGpuStatusReg, *gGpuDataReg;

int _version(int mode) {
    *gGpuStatusReg = 0x10000007;
    if ((*gGpuDataReg & 0xFFFFFF) != 2) {
        *gGpuDataReg = (*gGpuStatusReg & 0x3FFF) | 0xE1001000;
        *gGpuDataReg;
        if (!(*gGpuStatusReg & 0x1000)) {
            return 0;
        }
        if (!(mode & 8)) {
            return 1;
        }
        *gGpuStatusReg = 0x20000504;
        return 2;
    }
    if (!(mode & 8)) {
        return 3;
    }
    *gGpuStatusReg = 0x09000001;
    return 4;
}

void memset_80083B40(u8 *p, int c, int n) {
    while (n--) {
        *p++ = c;
    }
}

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", GPU_cw);

u16 GetTPage(int tp, int abr, int x, int y) {
    return (GetGraphType() == 1 || GetGraphType() == 2)
               ? (((tp & 3) << 9) | ((abr & 3) << 7) | ((y & 0x300) >> 3) | ((x & 0x3FF) >> 6))
               : (((tp & 3) << 7) | ((abr & 3) << 5) | ((y & 0x100) >> 4) | ((x & 0x3FF) >> 6) | ((y & 0x200) << 2));
}

u16 GetClut(int x, int y) {
    return (y << 6) | ((x >> 4) & 0x3F);
}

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

extern int gFontCount, gDumpFont;
int FntPrint(int id, ...);

void SetDumpFnt(int id) {
    if (id >= 0 && id <= gFontCount) {
        gDumpFont = id;
        gGpuPrintf = FntPrint;
    }
}

typedef struct {
    TILE tile;
    DR_MODE mode;
    int size;
    SPRT_8 *sprt;
    char *text;
    int len;
    int fit;
} FontStream;
extern u32 gFontImage[];
extern u16 gFontClut, gFontTpage;
extern int gFontCount;
extern FontStream gFontStreams[];
u16 LoadClut2(u32 *clut, int x, int y);

void FntLoad(int tx, int ty) {
    gFontClut = LoadClut2(gFontImage, tx, ty + 0x80);
    gFontTpage = LoadTPage(gFontImage + 0x80, 0, 0, tx, ty, 0x80, 0x20);
    gFontCount = 0;
    memset(gFontStreams, 0, 0x180);
}

extern FontStream gFontStreams[];
extern int gFontCount, gFontSpriteCount, gDumpFont;
extern u16 gFontTpage, gFontClut;
extern char gFontText[];
extern SPRT_8 gFontSprites[];

int FntOpen(int x, int y, int w, int h, int isbg, int size) {
    RECT tw;
    int i;
    SPRT_8 *p;

    if (gFontCount >= 8) {
        return -1;
    }
    if (gFontCount == 0) {
        gFontSpriteCount = 0;
    }
    gFontStreams[gFontCount].fit = w == 0;
    if (size + gFontSpriteCount > 1024) {
        size = 1024 - gFontSpriteCount;
    }
    tw.x = 0;
    tw.y = 0;
    tw.w = 256;
    tw.h = 256;
    SetDrawMode(&gFontStreams[gFontCount].mode, 0, 0, gFontTpage, &tw);
    if (isbg) {
        SetTile(&gFontStreams[gFontCount].tile);
        (&gFontStreams[gFontCount].tile)->r0 = 0;
        (&gFontStreams[gFontCount].tile)->g0 = 0;
        (&gFontStreams[gFontCount].tile)->b0 = 0;
        SetSemiTrans(&gFontStreams[gFontCount].tile, isbg == 2);
    }
    (&gFontStreams[gFontCount].tile)->x0 = x;
    (&gFontStreams[gFontCount].tile)->y0 = y;
    (&gFontStreams[gFontCount].tile)->w = w;
    (&gFontStreams[gFontCount].tile)->h = h;
    gFontStreams[gFontCount].size = size;
    gFontStreams[gFontCount].len = 0;
    gFontStreams[gFontCount].text = &gFontText[gFontSpriteCount];
    gFontStreams[gFontCount].sprt = &gFontSprites[gFontSpriteCount];
    gFontStreams[gFontCount].text[0] = 0;
    p = gFontStreams[gFontCount].sprt;
    for (i = 0; i < size; i++, p++) {
        SetSprt8(p);
        p->clut = gFontClut;
    }
    gFontSpriteCount += size;
    return gFontCount++;
}

void TermPrim(void *p);

void *FntFlush(int id) {
    DR_MODE *ot;
    int maxX = 0, x, y, right, bottom, r = 0x80, g = 0x80, b = 0x80, n, fit, newline, c;
    u8 u, v;
    char *s;
    SPRT_8 *p;
    FontStream *f;

    if (id < 0 || id >= gFontCount) {
        id = gDumpFont;
        if (gFontStreams[id].text == 0) {
            return 0;
        }
    }
    f = &gFontStreams[id];
    ot = &f->mode;
    s = f->text;
    n = f->size;
    x = f->tile.x0;
    y = f->tile.y0;
    right = x + f->tile.w;
    bottom = y + f->tile.h;
    p = f->sprt;
    fit = f->fit;
    TermPrim(ot);
    for (; *(u8 *)s && n; s++, n--) {
        newline = 0;
        switch (*(u8 *)s) {
        case '~':
            if (*(u8 *)++s == 'c') {
                r = (*(u8 *)++s - '0') << 4;
                g = (*(u8 *)++s - '0') << 4;
                b = (*(u8 *)++s - '0') << 4;
            }
            break;
        case '\t':
            x += 32;
            if (x >= right && !fit) {
                newline = 1;
            }
            break;
        default:
            c = *(u8 *)s >= 'a' && *(u8 *)s <= 'z' ? *(u8 *)s - 0x40 : *(u8 *)s - 0x20;
            u = (c % 16) * 8;
            v = (c / 16) * 8;
            p->u0 = u;
            p->v0 = v;
            p->x0 = x;
            p->y0 = y;
            p->r0 = r;
            p->g0 = g;
            p->b0 = b;
            AddPrim(ot, p++);
            x += 8;
            if (x >= right && !fit) {
                newline = 1;
            }
            break;
        case ' ':
            x += 8;
            if (x >= right && !fit) {
                newline = 1;
            }
            break;
        case '\n':
            newline = 1;
            break;
        }
        if (newline) {
            if (maxX < x) {
                maxX = x;
            }
            x = f->tile.x0;
            y += 8;
            if (y >= bottom) {
                break;
            }
        }
    }
    if (f->tile.code) {
        AddPrim(ot, f);
        if (fit) {
            f->tile.w = maxX - f->tile.x0;
            f->tile.h = y - (s16)(f->tile.y0 - 8);
        }
    }
    DrawOTag(ot);
    f->len = 0;
    f->text[0] = 0;
    return ot;
}

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_gpu", gPutDispEnvText);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_gpu", D_800891C8);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_gpu", D_800891FC);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_gpu", gDumpTPageText);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_gpu", gDumpClutText);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_gpu", gDumpClipText);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_gpu", gDumpOfsText);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_gpu", gDumpTwText);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_gpu", gDumpDtdText);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_gpu", gDumpDfeText);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_gpu", gDumpDispText);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_gpu", gDumpScreenText);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_gpu", gDumpInterText);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_gpu", gDumpRgb24Text);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_gpu", D_800892E4);

extern char *gHexDigits;
int strlen(char *s);

#define PUT(c) \
    f->text[f->len++] = c; \
    if (f->len > f->size) { \
        return -1; \
    }

int FntPrint(int id, ...) {
    int c, width, len, sign;
    u32 n;
    char *fmt, *p;
    FontStream *f;
    u8 zero;
    char buf[512];
    va_list ap;

    va_start(ap, id);
    if (id < 0 || id >= gFontCount) {
        fmt = (char *)id;
        id = gDumpFont;
        if (gFontStreams[id].text == 0) {
            return -1;
        }
    } else {
        fmt = va_arg(ap, char *);
    }
    f = &gFontStreams[id];
    if (f->len > f->size) {
        return -1;
    }
    for (; (c = *(u8 *)fmt) != 0; fmt++) {
        if (c == '%') {
            c = *(u8 *)++fmt;
        } else {
            PUT(c);
            continue;
        }
        if (c == '%') {
            PUT(c);
            continue;
        }
        width = 0;
        zero = c == '0';
        while (c >= '0' && c <= '9') {
            width = width * 10 + (c - '0');
            c = *(u8 *)++fmt;
        }
        if (width <= 0) {
            width = 1;
        }
        p = buf + 512;
        switch (c) {
        case 'd':
            n = va_arg(ap, int);
            sign = 0;
            if ((int)n < 0) {
                n = -n;
                sign = '-';
            }
            for (len = 0; len == 0 || n; len++) {
                *--p = n % 10 + '0';
                n /= 10;
            }
            if (sign) {
                *--p = sign;
                len++;
            }
            break;
        case 'x':
        case 'X':
            n = va_arg(ap, u32);
            for (len = 0; len == 0 || n; len++) {
                *--p = gHexDigits[n & 15];
                n >>= 4;
            }
            if (zero) {
                while (len < width) {
                    *--p = '0';
                    len++;
                }
            }
            break;
        case 'c':
            *--p = va_arg(ap, int);
            len = 1;
            break;
        case 's':
            p = va_arg(ap, char *);
            len = strlen(p);
            break;
        }
        while (len < width) {
            PUT(' ');
            width--;
        }
        while (len--) {
            PUT(*p++);
        }
    }
    f->text[f->len] = 0;
    return f->len;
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

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", ReadSZfifo3);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", ReadSZfifo4);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", CompMatrix);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", MulMatrix0);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", MulRotMatrix0);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", MulRotMatrix);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", SetMulMatrix);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", ApplyMatrixLV);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", ApplyRotMatrix);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", ScaleMatrixL);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", PushMatrix);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", PopMatrix);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", ReadRotMatrix);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", ReadLightMatrix);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", ReadColorMatrix);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", gteMIMefunc);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", SetFarColor);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", SquareRoot0);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", ScaleMatrix);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", ApplyMatrix);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", TransMatrix);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", LoadAverage12);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", LoadAverage0);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", LoadAverageShort12);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", LoadAverageShort0);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", LoadAverageByte);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", LoadAverageCol);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", SetRotMatrix);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", RotTransPers);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", RotTransPers3);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", RotTransPers4);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", SetGeomScreen);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", InitGeom);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", _patch_gte);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", func_800863A0);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", SetGeomOffset);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", LocalLight);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", DpqColor);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", NormalColor);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", NormalColor3);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", NormalColorDpq);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", NormalColorDpq3);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", NormalColorCol);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", NormalColorCol3);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", ColorDpq);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", ColorCol);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", AverageSZ3);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", AverageSZ4);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", RotTrans);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", RotNclip3);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", RotNclip4);

void SetFogFar(int a, int h) {
    SetDQA(-a * 64 / h);
    SetDQB(0x1400000);
}

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", SetVertex0);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", SetVertex1);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", SetVertex2);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", SetVertexTri);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", SetRGBfifo);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", SetIR123);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", SetIR0);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", SetSZfifo3);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", SetSZfifo4);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", SetSXSYfifo);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", SetRii);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", SetMAC123);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", SetData32);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", SetDQA);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", SetDQB);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", SetTransMatrix);

void SetFogNear(int a, int h) {
    SetDQA(-(a * 320) / h);
    SetDQB(0x1400000);
}

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", MulMatrix2);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", RotTransSV);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", SquareSS12);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", SquareSS0);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", SquareSL12);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", SquareSL0);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", NormalClip);

void DecDCTReset(int mode) {
    if (mode == 0) {
        ResetCallback();
    }
    MDEC_reset(mode);
}

extern u32 gDctQuantY[], gDctQuantC[], gDctCosTable[];

u32 *DecDCTGetEnv(u32 *env) {
    u32 *d, *s;
    int n;

    d = env;
    s = gDctQuantY;
    n = 16;
    while (n--) {
        *d++ = *s++;
    }
    d = env + 16;
    s = gDctQuantC;
    n = 16;
    while (n--) {
        *d++ = *s++;
    }
    d = env + 32;
    s = gDctCosTable;
    n = 32;
    while (n--) {
        *d++ = *s++;
    }
    return env;
}

extern u32 gMdecQuantTable[], gDctQuantY[], gDctQuantC[], gMdecCosTable[];
void MDEC_in(u32 *buf, u32 size);

u32 *DecDCTPutEnv(u32 *env) {
    int i;
    u32 *src, *dst;

    src = env;
    dst = gDctQuantY;
    i = 16;
    while (i--) {
        *dst++ = *src++;
    }
    dst = gDctQuantC;
    src = env + 16;
    i = 16;
    while (i--) {
        *dst++ = *src++;
    }
    MDEC_in(gMdecQuantTable, 0x20);
    MDEC_in(gMdecCosTable, 0x20);
    return env;
}

int DecDCTBufSize(u32 *bs) {
    return *(u16 *)bs;
}

void DecDCTin(u32 *buf, int mode) {
    if (mode & 1) {
        *buf &= ~0x08000000;
    } else {
        *buf |= 0x08000000;
    }
    if (mode & 2) {
        *buf |= 0x02000000;
    } else {
        *buf &= ~0x02000000;
    }
    MDEC_in(buf, *(u16 *)buf);
}

int DecDCTout(u32 *a, int b) {
    return MDEC_out(a, b);
}

int DecDCTinSync(int a, int b) {
    return MDEC_in_sync(a, b);
}

int DecDCToutSync(int a, int b) {
    return MDEC_out_sync(a, b);
}

void *DecDCTinCallback(void (*func)()) {
    return (void *)DMACallback(0, func);
}

void *DecDCToutCallback(void (*func)()) {
    return (void *)DMACallback(1, func);
}

extern volatile u32 *gMdecInDmaCtrl, *gMdecOutDmaCtrl, *gMdecStatusReg;
extern u32 gMdecQuantTable[], gMdecCosTable[];
extern char gMdecResetText[];

void MDEC_reset(int mode) {
    switch (mode) {
    case 0:
        *gMdecStatusReg = 0x80000000;
        *gMdecInDmaCtrl = 0;
        *gMdecOutDmaCtrl = 0;
        *gMdecStatusReg = 0x60000000;
        MDEC_in(gMdecQuantTable, 32);
        MDEC_in(gMdecCosTable, 32);
        break;
    case 1:
        *gMdecStatusReg = 0x80000000;
        *gMdecInDmaCtrl = 0;
        *gMdecOutDmaCtrl = 0;
        *gMdecOutDmaCtrl;
        *gMdecStatusReg = 0x60000000;
        break;
    default:
        printf(gMdecResetText, mode);
        break;
    }
}

extern volatile u32 *gMdecDmaEnable, *gMdecInDmaAddr, *gMdecInDmaCount, *gMdecDataReg, *gMdecInDmaCtrl;

void MDEC_in(u32 *buf, u32 size) {
    MDEC_in_sync();
    *gMdecDmaEnable |= 0x88;
    *gMdecInDmaAddr = (u32)(buf + 1);
    *gMdecInDmaCount = (size >> 5) << 16 | 0x20;
    *gMdecDataReg = *buf;
    *gMdecInDmaCtrl = 0x01000201;
}

extern volatile u32 *gMdecDmaEnable, *gMdecOutDmaCtrl, *gMdecOutDmaAddr, *gMdecOutDmaCount;

void MDEC_out(u32 *buf, u32 size) {
    MDEC_out_sync();
    *gMdecDmaEnable |= 0x88;
    *gMdecOutDmaCtrl = 0;
    *gMdecOutDmaAddr = (u32)buf;
    *gMdecOutDmaCount = (size >> 5) << 16 | 0x20;
    *gMdecOutDmaCtrl = 0x01000200;
}

extern volatile u32 *gMdecStatusReg;
extern char D_8008939C[];

int MDEC_in_sync(void) {
    volatile int cnt = 0x100000;

    while (*gMdecStatusReg & 0x20000000) {
        if (--cnt == -1) {
            timeout(D_8008939C);
            return -1;
        }
    }
    return 0;
}

extern volatile u32 *gMdecOutDmaCtrl;
extern char D_800893AC[];

int MDEC_out_sync(void) {
    volatile int cnt = 0x100000;

    while (*gMdecOutDmaCtrl & 0x01000000) {
        if (--cnt == -1) {
            timeout(D_800893AC);
            return -1;
        }
    }
    return 0;
}

extern volatile u32 *gMdecInDmaAddr, *gMdecInDmaCtrl, *gMdecOutDmaAddr, *gMdecOutDmaCtrl, *gMdecStatusReg;
extern char gMdecTimeoutText[], gMdecDmaText[], gMdecFifoText[];

int timeout(char *s) {
    u32 st;

    printf(gMdecTimeoutText, s);
    st = *gMdecStatusReg;
    printf(gMdecDmaText, (*gMdecInDmaCtrl >> 24) & 1, (*gMdecOutDmaCtrl >> 24) & 1, *gMdecInDmaAddr, *gMdecOutDmaAddr);
    printf(gMdecFifoText, (~st >> 31) & 1, (st >> 30) & 1, (st >> 29) & 1, (st >> 28) & 1,
           (st >> 27) & 1, (st >> 25) & 1, (st >> 23) & 1);
    *gMdecStatusReg = 0x80000000;
    *gMdecInDmaCtrl = 0;
    *gMdecOutDmaCtrl = 0;
    *gMdecOutDmaCtrl;
    *gMdecStatusReg = 0x60000000;
    return 0;
}

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", func_80087280);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", DecDCTvlcSize);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", DecDCTvlc);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", bzero);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", memset);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", memcpy);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", strcat);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", printf);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", setjmp);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", strlen);

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", strcpy);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_gpu", gMdecResetText);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_gpu", D_8008939C);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_gpu", D_800893AC);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_gpu", gMdecDmaText);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_gpu", gMdecFifoText);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_gpu", gMdecTimeoutText);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_gpu", gUpperHexDigits);

INCLUDE_RODATA("asm/dh2/nonmatchings/psyq_gpu", gLowerHexDigits);

typedef struct {
    u32 left : 1, plus : 1, alt : 1, zero : 1, hasPrecision : 1, isShort : 1, isLong : 1, isLongDouble : 1;
    char sign;
    int width, precision;
} PrintSpec;
extern PrintSpec gPrintSpecInit;
extern u8 gUpperHexDigits[], gLowerHexDigits[];
int strlen(char *s);
char *memchr(char *s, int c, int n);
char *memmove(char *dst, char *src, int n);

int sprintf(char *buf, char *fmt, ...) {
    int ch, count, len;
    u32 n;
    char *p, *end;
    u8 *digits;
    char text[512];
    PrintSpec spec;
    va_list ap;

    va_start(ap, fmt);
    for (count = 0; (ch = *(u8 *)fmt) != 0; fmt++) {
        if (ch != '%') {
            goto literal;
        }
        spec = gPrintSpecInit;
        for (;;) {
            ch = *(u8 *)++fmt;
            if (ch == '-') {
                spec.left = 1;
            } else if (ch == '+') {
                spec.plus = 1;
            } else if (ch == ' ') {
                spec.sign = ch;
            } else if (ch == '#') {
                spec.alt = 1;
            } else if (ch == '0') {
                spec.zero = 1;
            } else {
                break;
            }
        }
        if (ch == '*') {
            spec.width = va_arg(ap, int);
            if (spec.width < 0) {
                spec.width = -spec.width;
                spec.left = 1;
            }
            ch = *(u8 *)++fmt;
        } else {
            while (ch >= '0' && ch <= '9') {
                spec.width = spec.width * 10 + (ch - '0');
                ch = *(u8 *)++fmt;
            }
        }
        if (ch == '.') {
            ch = *(u8 *)++fmt;
            if (ch == '*') {
                spec.precision = va_arg(ap, int);
                ch = *(u8 *)++fmt;
            } else {
                while (ch >= '0' && ch <= '9') {
                    spec.precision = spec.precision * 10 + (ch - '0');
                    ch = *(u8 *)++fmt;
                }
            }
            if (spec.precision >= 0) {
                spec.hasPrecision = 1;
            }
        }
        p = text + 512;
        if (spec.left) {
            spec.zero = 0;
        }
    again:
        switch (ch) {
        case 'h':
            spec.isShort = 1;
            ch = *(u8 *)++fmt;
            goto again;
        case 'l':
            spec.isLong = 1;
            ch = *(u8 *)++fmt;
            goto again;
        case 'L':
            spec.isLongDouble = 1;
            ch = *(u8 *)++fmt;
            goto again;
        case 'd':
        case 'i':
            if (spec.isLong) {
                n = va_arg(ap, long);
            } else {
                n = va_arg(ap, int);
            }
            if (spec.isShort) {
                n = (short)n;
            }
            if ((int)n < 0) {
                n = -n;
                spec.sign = '-';
            } else if (spec.plus) {
                spec.sign = '+';
            }
            goto decimal;
        case 'u':
            if (spec.isLong) {
                n = va_arg(ap, u32);
            } else {
                n = va_arg(ap, u32);
            }
            if (spec.isShort) {
                n = (u16)n;
            }
            spec.sign = 0;
        decimal:
            if (!spec.hasPrecision) {
                if (spec.zero) {
                    spec.precision = spec.width;
                    if (spec.sign) {
                        spec.precision--;
                    }
                }
                if (spec.precision <= 0) {
                    spec.precision = 1;
                }
            }
            for (len = 0; n; n /= 10, len++) {
                *--p = n % 10 + '0';
            }
            while (len < spec.precision) {
                *--p = '0';
                len++;
            }
            if (spec.sign) {
                *--p = spec.sign;
                len++;
            }
            break;
        case 'o':
            if (spec.isLong) {
                n = va_arg(ap, u32);
            } else {
                n = va_arg(ap, u32);
            }
            if (spec.isShort) {
                n = (u16)n;
            }
            if (!spec.hasPrecision) {
                if (spec.zero) {
                    spec.precision = spec.width;
                }
                if (spec.precision <= 0) {
                    spec.precision = 1;
                }
            }
            for (len = 0; n; n >>= 3, len++) {
                *--p = (n & 7) + '0';
            }
            if (spec.alt && len && *(u8 *)p != '0') {
                *--p = '0';
                len++;
            }
            while (len < spec.precision) {
                *--p = '0';
                len++;
            }
            break;
        case 'p':
            spec.precision = 8;
            spec.hasPrecision = 1;
            spec.isLong = 1;
        case 'X':
            digits = gUpperHexDigits;
            goto hex;
        case 'x':
            digits = gLowerHexDigits;
        hex:
            if (spec.isLong) {
                n = va_arg(ap, u32);
            } else {
                n = va_arg(ap, u32);
            }
            if (spec.isShort) {
                n = (u16)n;
            }
            if (!spec.hasPrecision) {
                if (spec.zero) {
                    spec.precision = spec.width;
                    if (spec.alt) {
                        spec.precision -= 2;
                    }
                }
                if (spec.precision <= 0) {
                    spec.precision = 1;
                }
            }
            for (len = 0; n; n >>= 4, len++) {
                *--p = digits[n & 15];
            }
            while (len < spec.precision) {
                *--p = '0';
                len++;
            }
            if (spec.alt) {
                *--p = ch;
                *--p = '0';
                len += 2;
            }
            break;
        case 'c':
            *--p = va_arg(ap, int);
            len = 1;
            break;
        case 's':
            p = va_arg(ap, char *);
            if (spec.alt) {
                len = *(u8 *)p++;
                if (spec.hasPrecision && spec.precision < len) {
                    len = spec.precision;
                }
            } else if (!spec.hasPrecision) {
                len = strlen(p);
            } else {
                end = memchr(p, 0, spec.precision);
                if (end) {
                    len = end - p;
                } else {
                    len = spec.precision;
                }
            }
            break;
        case 'n':
            p = va_arg(ap, char *);
            if (spec.isShort) {
                *(short *)p = count;
            } else if (spec.isLong) {
                *(long *)p = count;
            } else {
                *(int *)p = count;
            }
            continue;
        default:
            if (ch != '%') {
                goto done;
            }
        literal:
            buf[count++] = ch;
            continue;
        }
        if (len < spec.width && !spec.left) {
            do {
                buf[count++] = ' ';
                spec.width--;
            } while (len < spec.width);
        }
        memmove(buf + count, p, len);
        count += len;
        while (len < spec.width) {
            buf[count++] = ' ';
            len++;
        }
    }
done:
    buf[count] = 0;
    return count;
}

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", memchr);

char *memmove(char *dst, char *src, int n) {
    if (dst >= src) {
        while (n-- > 0) {
            dst[n] = src[n];
        }
    } else {
        while (n-- > 0) {
            *dst++ = *src++;
        }
    }
    return dst;
}

INCLUDE_ASM("asm/dh2/nonmatchings/psyq_gpu", puts);
