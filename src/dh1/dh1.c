#include "common.h"
#include "gte.h"
#include "psyq/libspu.h"

typedef struct {
    struct Player {
        u8 pad0[3];
        u8 unk3;
        u8 unk4;
        u8 unk5;
        u8 unk6;
        u8 unk7;
        u16 unk8;
        u16 unkA;
        u8 unkC;
        u8 padD[9];
        u8 unk16;
        u8 pad17[9];
        u8 unk20[0x274];
        u16 unk294;
        u16 unk296;
        u16 unk298;
        u8 pad29A[0x56];
    } players[8];
    s16 unk1780;
    u8 pad1782[0x2];
    s16 unk1784;
    s16 unk1786;
    s16 unk1788;
    s16 unk178A;
    s16 unk178C;
    s16 unk178E;
} Unk800A350C;

extern Unk800A350C *D_800A350C;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
} Unk801C1EF0;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Unk8002A35C;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
    u16 uv0;
    u16 clut;
    s32 xy1;
    u16 uv1;
    u16 tpage;
    s32 xy2;
    u16 uv2;
    u16 pad1E;
    s32 xy3;
    u16 uv3;
    u16 pad26;
} Unk8002CE64_Prim;

typedef struct {
    unsigned addr : 24;
    unsigned len : 8;
    u8 r0, g0, b0, code;
} P_TAG;

#define setaddr(p, _addr) (((P_TAG *)(p))->addr = (u32)(_addr))
#define getaddr(p) (u32)(((P_TAG *)(p))->addr)
#define setlen(p, _len) (((P_TAG *)(p))->len = (u8)(_len))
#define setcode(p, _code) (((P_TAG *)(p))->code = (u8)(_code))
#define getcode(p) (u8)(((P_TAG *)(p))->code)
#define setSemiTrans(p, abe) ((abe) ? setcode(p, getcode(p) | 0x02) : setcode(p, getcode(p) & ~0x02))
#define addPrim(ot, p) setaddr(p, getaddr(ot)), setaddr(ot, p)
#define setRGB0(p, _r0, _g0, _b0) ((p)->r0 = _r0, (p)->g0 = _g0, (p)->b0 = _b0)
#define setPolyFT4(p) setlen(p, 9), setcode(p, 0x2C)
#define setShadeTex(p, tge) ((tge) ? setcode(p, getcode(p) | 1) : setcode(p, getcode(p) & ~1))

typedef struct {
    s16 x, y, w, h;
} RECT;

extern int ResetCallback(void);
void func_800206CC(void);
extern int ResetGraph(int mode);
extern int SetGraphDebug(int level);
extern void InitGeom(void);
extern void SetDispMask(s32 mask);
extern int DrawSyncCallback(void (*func)(void));
extern void func_80070FBC(s32 a, s32 b);
void func_80070FDC(s32 mask);
extern void SetFogFar(long a, long h);
extern s32 DrawSync(s32 mode);
extern int VSync(int mode);
extern s32 ClearImage(RECT *rect, u8 r, u8 g, u8 b);
extern int CdInit(void);
extern void CdSetDebug(int level);
void func_8003E474(void);
int func_8002014C(void);
void func_8001E80C(void);
extern u32 *ClearOTagR(u32 *ot, s32 n);
void func_8001F970(void);
extern void StopPAD(void);
extern void InitPAD(u8 *bufA, s32 lenA, u8 *bufB, s32 lenB);
extern long StartPAD(void);
void func_8006A468(void);
extern void func_8006B3E0(s32);
extern void func_8006B340(unsigned long spec, unsigned short target, long mode);
extern void func_8006B360(unsigned long spec);
void func_8002174C(void);

extern s16 D_800A3334, D_800A33B4, D_800A33C4, D_800A2FE4, D_800A2FF4;
extern u32 D_800A80E8[];
extern u32 D_800B5D10[];
extern u8 *D_800A3384[];
typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
} Unk801D2096;
typedef struct {
    s16 count;
    s16 idx;
    s16 unk4;
    s16 log[5][2];
} History;
typedef struct {
    s32 unk0[2];
    s16 unk8[4];
    History unk10;
    u8 pad2A[4];
    Unk801D2096 unk2E;
} Unk801D2068;
extern Unk801D2068 D_801D2068;
extern s16 D_800A3444, D_800A33F4, D_800A315C, D_800A34BC, D_800A335C;
extern s16 D_800A32CC, D_800A33AC, D_800A2F74, D_800A2F2C, D_800A30EC, D_800A3104;
extern long D_800A31AC;
extern s16 D_800A34FC, D_800A2FFC, D_800A329C;
extern u16 D_800A2A1C;
extern s16 D_800A3224, D_800A307C, D_800A2EF0, D_800A2F14;
extern s16 D_800A3514, D_800A33BC, D_800A33D4;
extern s32 D_800A2F8C;
extern s16 D_801C1ED4[];
extern s16 D_801C1EE2, D_801C1EE0, D_801C1EEC;
extern Unk801C1EF0 D_801C1EF0;

void main(void) {
    RECT rect;
    s32 stage;
    s16 i;

    ResetCallback();
    func_800206CC();
    ResetGraph(0);
    SetGraphDebug(0);
    InitGeom();
    SetDispMask(1);
    DrawSyncCallback(0);
    D_800A3334 = 320;
    D_800A33B4 = 256;
    D_800A33C4 = 240;
    D_800A2FE4 = 160;
    D_800A2FF4 = 120;
    func_80070FBC(160, 120);
    func_80070FDC(256);
    SetFogFar(0x14000, 256);
    DrawSync(0);
    VSync(0);
    rect.x = 0;
    rect.y = 0;
    rect.w = 1023;
    rect.h = 511;
    ClearImage(&rect, 0, 0, 0);
    DrawSync(0);
    VSync(0);
    CdInit();
    CdSetDebug(0);
    func_8003E474();
    func_8002014C();
    func_8001E80C();
    ClearOTagR(D_800A80E8, 0xA00);
    ClearOTagR(D_800B5D10, 0xA00);
    func_8001F970();
    VSync(0);
    StopPAD();
    InitPAD((u8 *)0x80012F00, 0x60, (u8 *)0x80012F80, 0x60);
    D_800A3384[0] = (u8 *)0x80012F00;
    D_800A3384[1] = (u8 *)0x80012F80;
    StartPAD();
    D_800A350C = (Unk800A350C *)0x80011000;
    func_8006A468();
    D_800A3444 = 1;
    stage = D_800A350C->players[D_800A350C->unk1780].unk4;
    D_800A33F4 = -1;
    D_801D2068.unk2E.unk6 = 1;
    D_800A315C = -1;
    D_800A34BC = 0;
    D_800A335C = 0;
    D_800A32CC = 0;
    D_800A33AC = 0;
    D_800A2F74 = 0;
    D_800A2F2C = 0;
    D_800A30EC = 0;
    D_800A3104 = 1;
    D_800A31AC = 0;
    D_800A34FC = 0;
    D_800A2FFC = 0;
    D_800A329C = 0;
    D_800A2A1C = 0x3EFF;
    D_800A3224 = 0;
    D_800A307C = stage;
    switch (stage) {
    case 3:
    case 8:
    case 13:
    case 18:
    case 22:
        D_800A2EF0 = -1;
        D_800A2F14 = -1;
        break;
    default:
        D_800A2EF0 = 0;
        D_800A2F14 = 0;
        break;
    }
    D_800A3514 = 0;
    D_800A33BC = 0;
    D_800A33D4 = 0;
    D_800A2F8C = 0;
    for (i = 0; i < 32; i++) {
        D_801C1ED4[i] = 0;
    }
    D_801C1EE2 = -1;
    D_801C1EE0 = -1;
    D_801C1EF0.unk0 = -1;
    D_801C1EEC = 0x400;
    func_8006B3E0(0x1F8003FC);
    func_8006B340(0xF2000001, 0x4000, 0x2000);
    func_8006B360(0xF2000001);
    func_8002174C();
}

u16 D_800A29EC = 0xF676;

u16 D_800A29EE = 0x8770;

s16 D_800A29F0 = 0;

s16 D_800A29F2 = 0;
s16 D_800A29F4 = 3;

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A29F6);

extern u8 D_801D74C0[], D_801E20A0[], D_801E74C0[], D_801F20A0[];
typedef struct {
    u32 tag;
    u32 code[15];
} DR_ENV;

typedef struct {
    RECT clip;
    s16 ofs[2];
    RECT tw;
    u16 tpage;
    u8 dtd;
    u8 dfe;
    u8 isbg;
    u8 r0, g0, b0;
    DR_ENV dr_env;
} DRAWENV;

typedef struct {
    RECT disp;
    RECT screen;
    u8 isinter;
    u8 isrgb24;
    u8 pad0;
    u8 pad1;
} DISPENV;

typedef struct {
    DISPENV disp;
    DRAWENV draw;
    u32 ot[0xA00];
    void *prims;
    void *unk2874;
    u8 buf[0xB3B0];
} Unk800A8078;

extern Unk800A8078 D_800A8078[2];
extern s16 D_800A33C4;
extern DISPENV *SetDefDispEnv(DISPENV *env, int x, int y, int w, int h);

void func_8001E80C(void) {
    SetDefDispEnv(&D_800A8078[0].disp, 0, 0, 0x140, D_800A33C4);
    D_800A8078[0].draw.clip.x = 0;
    D_800A8078[0].draw.clip.y = 0;
    D_800A8078[0].draw.clip.w = 0x140;
    D_800A8078[0].draw.ofs[0] = 0;
    D_800A8078[0].draw.ofs[1] = 0;
    D_800A8078[0].draw.tw.x = 0;
    D_800A8078[0].draw.tw.y = 0;
    D_800A8078[0].draw.tw.w = 0xFF;
    D_800A8078[0].draw.tw.h = 0xFF;
    D_800A8078[0].draw.dtd = 0xFF;
    D_800A8078[0].draw.dfe = 0xFF;
    D_800A8078[0].draw.isbg = 0xFF;
    D_800A8078[0].draw.r0 = 0;
    D_800A8078[0].draw.g0 = 0;
    D_800A8078[0].draw.b0 = 0;
    D_800A8078[0].prims = D_801D74C0;
    D_800A8078[0].unk2874 = D_801E20A0;
    D_800A8078[0].draw.clip.h = D_800A33C4;
    SetDefDispEnv(&D_800A8078[1].disp, 0x140, 0, 0x140, D_800A33C4);
    D_800A8078[1].draw.clip.x = 0x140;
    D_800A8078[1].draw.clip.y = 0;
    D_800A8078[1].draw.clip.w = 0x140;
    D_800A8078[1].draw.ofs[0] = 0x140;
    D_800A8078[1].draw.ofs[1] = 0;
    D_800A8078[1].draw.tw.x = 0;
    D_800A8078[1].draw.tw.y = 0;
    D_800A8078[1].draw.tw.w = 0xFF;
    D_800A8078[1].draw.tw.h = 0xFF;
    D_800A8078[1].draw.dtd = 0xFF;
    D_800A8078[1].draw.dfe = 0xFF;
    D_800A8078[1].draw.isbg = 0xFF;
    D_800A8078[1].draw.r0 = 0;
    D_800A8078[1].draw.g0 = 0;
    D_800A8078[1].draw.b0 = 0;
    D_800A8078[1].prims = D_801E74C0;
    D_800A8078[1].unk2874 = D_801F20A0;
    D_800A8078[1].draw.clip.h = D_800A33C4;
}

extern u16 D_800A29EC;
extern u16 D_800A29EE;

s32 func_8001E9DC(s32 n) {
    u16 t, u;

    D_800A29EC = (D_800A29EC ^ D_800A29EE) + 7;
    t = D_800A29EC >> 15;
    D_800A29EC <<= 1;
    D_800A29EE = (D_800A29EE + 0xACB9) ^ 0x7C9F;
    u = D_800A29EE << 15;
    D_800A29EE >>= 1;
    D_800A29EC |= t;
    D_800A29EE |= u;
    return (s16)((D_800A29EC & 0x7FFF) % (s16)n);
}

typedef struct {
    s16 unk0;
    s16 unk2;
} Unk8003BA6C_Data;

typedef struct {
    u8 pad[0x1C];
    Unk8003BA6C_Data *data;
    u8 pad20[8];
    u8 unk28;
    u8 unk29;
    u8 unk2A;
} Unk8003BA6C_Task;

typedef struct {
    s32 pad0;
    s32 vals[3];
} Unk800A317CVals;

extern struct Task {
    void (*func)(void);
    void (*saved)(void);
    void (*cleanup)(void);
    struct Task *next;
    struct Task *prev;
    s16 unk14;
    s16 unk16;
    s16 unk18;
    char pad1A[2];
    Unk800A317CVals *vals;
    s32 id;
    s32 flags;
    u8 unk28;
    u8 unk29;
    u8 unk2A;
    u8 unk2B;
    s16 unk2C;
    u8 unk2E;
    u8 unk2F;
} *D_800A317C;

extern Unk8003BA6C_Task *func_80021264(void (*fn)(), s16, s16);
extern void func_8003E77C(void *, s32);
extern void *D_800A33E4;
extern u8 *D_800A3304;
extern void (*D_800A34A4)(void);
extern u8 D_800C38E8[];
extern void func_8001EC50(void);
extern void func_8003E4E8(void);
extern void func_80069728();

extern s16 D_800A2F44;
extern void *D_801F7D24;
extern u16 D_8008A708[][16];
extern char D_80087CA8[];
extern u8 D_800896A8[];
extern void func_80053770(void);
extern s16 func_80054C70(void *data, s32 a1);
extern void func_800697C0(void);
extern s32 DrawSync(s32 mode);
extern int VSync(int mode);
extern void LoadTPage(void *pix, s32 tp, s32 abr, s16 x, s32 y, s32 w, s32 h);
extern void LoadClut(u16 *clut, s32 x, s32 y);
extern void func_8001EBD4(void);
extern s16 D_800A2F0C;
extern s16 D_800A2FEC;
extern s16 D_800A333C;
extern volatile s32 D_800A31F4;
extern void func_8001F37C(void);
extern void func_8001F0F8(void);

void func_8001EA74(void) {
    s16 i;

    D_800A2F44 = 0;
    D_801F7D24 = D_800A317C;
    func_80053770();
    func_80054C70(D_80087CA8, 0);
    func_800697C0();
    DrawSync(0);
    VSync(0);
    LoadTPage(D_800896A8, 0, 0, 0x2C0, 0, 0x100, 0x100);
    for (i = 0; i < 7; i++) {
        DrawSync(0);
        VSync(0);
        LoadClut(D_8008A708[i], 0x300, i);
    }
    DrawSync(0);
    VSync(0);
    func_80021264(func_8001EBD4, 1, 0x2C);
    D_800A2F0C = 13;
    D_800A2FEC = 0;
    D_800A333C = 0;
    D_800A31F4 = 3;
    func_8001F37C();
    *(s32 *)D_800A317C->vals = 0;
    D_800A317C->func = func_8001F0F8;
}

void func_8001EBD4(void) {
    D_800A33E4 = D_800C38E8;
    D_800A3304 = (u8 *)0x80013000;
    func_80021264(func_80069728, 4, 0x12);
    func_8003E77C(D_800A33E4, 0x87);
    D_800A34A4 = func_8001EC50;
    D_800A317C->func = func_8003E4E8;
}

extern void func_8003FCC8(void);
extern void *func_8003E414(void *, s16);
extern void *func_8003219C(void *, void *);
extern void func_8001FEBC(void);
extern void func_800248D4(void);
extern void func_8003E85C(void);
extern s16 D_800A2FEC;
extern s16 D_800A307C;
extern s16 D_800A33F4;

void func_8001EC50(void) {
    func_8003FCC8();
    func_8003219C(func_8003E414(D_800A33E4, 1), D_800A3304);
    func_8001FEBC();
    func_800248D4();
    D_800A2FEC = 0;
    D_800A33F4 = D_800A307C;
    D_800A317C->func = func_8003E85C;
}

extern s16 D_800A333C;
extern volatile s32 D_800A31F4;
extern void *D_801F7D24;
extern s16 D_800A2F0C;
extern void func_8001F37C(void);
extern void func_800403C8(void);
extern void func_8001F0F8(void);

void func_8001ECC8(void) {
    D_800A333C = 0;
    D_800A31F4 = 3;
    D_801F7D24 = D_800A317C;
    func_8001F37C();
    func_800403C8();
    D_800A2F0C = 1;
    D_800A2FEC = 0;
    func_80021264(func_8003E85C, 1, 0x2C);
    D_800A33F4 = D_800A307C;
    *(s32 *)D_800A317C->vals = 0;
    D_800A317C->func = func_8001F0F8;
}

extern s16 D_800A2F34;
extern s16 D_800A3454;
extern s16 D_800A319C;
extern s16 D_800A34C4;
extern s16 D_800A322C;
extern s16 D_800A304C;
extern s32 D_800A2FBC;
extern Unk8002A35C *D_800A3534;
extern s16 D_800A2F74;
extern s16 D_800A2F2C;
extern s16 D_800A303C;
extern s16 D_800A30EC;
extern s32 D_800A301C;
extern struct Task *D_801F7D6C;
extern Unk8003BA6C_Task *D_801F7D30;
extern Unk8003BA6C_Task *D_801F7D40;
extern Unk8003BA6C_Task *D_801F7D4C;
extern s16 D_800C38C8[];
extern s16 D_800A329C;
extern s16 D_800A305C[3];
extern s16 D_800A29F0;
extern Unk8002A35C D_8007C4FC[];
extern s16 D_800A2A26;
extern s16 D_800A3574;
extern s32 D_800A2FCC;
extern s16 D_800A315C;
extern s16 D_800A33F4;
extern s16 D_800A3184;
extern s32 D_800A2F8C;
extern s16 D_800A3414;
extern Unk800A8078 D_800A8078[2];

void func_80056918(void);
void func_800569DC(void);
void func_8004BDD0(void);
void func_8004DFD0(void);
void func_800411E4(void);
void func_80036F28(void);
void func_800498B0(void);
void func_80051960(void);
void func_8001FC20(void);
void func_80022610(void);
void func_8006AB40(void);
void func_8003BB9C(void);
void func_8003BFA8(void);
void func_800390B8(void);
extern void func_80031070(void);
void func_800509D0(void);
void func_8002214C(void);
void func_8002A194(void);
void func_8004983C(void);
void func_800204F0(void);
extern void func_8006B370(unsigned long spec);
void func_8001FD58(void);
extern void func_8006A4C4(void);
void func_8003BB20(void);
void func_80020D60(void);
void func_8005010C(s32 vol, s32 pan);

void func_8001ED6C(void) {
    Unk8002CE64_Prim *p0;
    Unk8002CE64_Prim *p1;
    s16 i;

    D_800A3414 = 0;
    D_800A2F34 = 0;
    D_800A3454 = 0;
    D_800A319C = 0;
    D_800A34C4 = 0;
    D_800A322C = func_8001E9DC(2);
    D_800A304C = func_8001E9DC(6);
    D_800A303C = -1;
    D_800A2FBC = 0x7FFFFFFF;
    D_800A3534 = NULL;
    switch (D_800A307C) {
    case 0:
    case 4:
    case 9:
    case 14:
    case 19:
    case 23:
        D_800A2F2C = 0;
        D_800A2F74 = 0;
    }
    D_800A30EC = 0;
    p0 = D_800A8078[0].unk2874;
    p1 = D_800A8078[1].unk2874;
    for (D_800A301C = 0; D_800A301C < 500; D_800A301C++) {
        setPolyFT4(p0);
        setPolyFT4(p1);
        setShadeTex(p0, 1);
        setShadeTex(p1, 1);
        p0++;
        p1++;
    }
    for (i = 1; i < 0x80; i++) {
        ((s32 *)&D_801F7D24)[i] = 0;
    }
    D_801F7D6C = (struct Task *)func_80021264(func_80056918, 1, 0x4C);
    func_800569DC();
    LoadClut((u16 *)D_800C38C8, 0x280, 0xFF);
    func_8004BDD0();
    func_8004DFD0();
    func_800411E4();
    func_80036F28();
    func_800498B0();
    func_80051960();
    func_8001FC20();
    D_801F7D30 = func_80021264(func_80022610, 1, 0);
    func_8006AB40();
    func_8003BB9C();
    func_8003BFA8();
    func_800390B8();
    D_801F7D40 = func_80021264(func_80031070, 1, 8);
    func_800509D0();
    func_8002214C();
    func_8002A194();
    D_801F7D4C = func_80021264(func_8004983C, 1, 0);
    if (D_800A329C == 0) {
        D_800A305C[0] = 90;
        func_80021264(func_800204F0, 1, 0);
    }
    D_800A29F0 = 0;
    func_8006B370(0xF2000001);
    for (i = 0; i < 4; i++) {
        D_8007C4FC[i].x = 0;
    }
    D_800A2A26 = 0;
    D_800A3574 = 0;
    func_8001FD58();
    D_800A2FCC = 0;
    D_800A31F4 = 3;
    D_800A315C = 0;
    D_800A33F4 = D_800A307C;
    func_8006A4C4();
    func_80021264(func_8003BB20, 1, 0);
    D_800A3184 = 0;
    D_800A2F8C = 0;
    func_80020D60();
    func_8005010C(D_800A350C->unk1784 * 4, 0);
}

extern u16 D_800A3014;
extern s32 D_800A30DC;
extern s16 D_801C1F04[];
extern volatile u16 D_800A32AC[];
extern s16 D_800A33A4;
extern s32 D_800A339C;
extern s16 D_800A356C;
extern s16 D_800A303C;
extern s16 D_800A2F2C;
extern s16 D_800A2F74;
extern void func_8001FF14(void);
extern void func_80031070(void);
extern void func_80050738(s32 arg0);
extern void func_80052E18(s32 arg0);
extern void func_800683E4(void);

void func_8001F0F8(void) {
    D_800A3014 = 12;
    D_800A30DC++;
    if (D_801C1F04[0] != 0 && (D_800A32AC[1] & 0x800)) {
        func_8001FF14();
    }
    switch (D_800A2F0C) {
    case 1:
        func_8001F37C();
        if (D_800A2FEC != 0 && *(s32 *)D_800A317C->vals == 0) {
            func_80052E18(3);
            *(s32 *)D_800A317C->vals = -1;
        }
        break;
    case 6:
    case 7:
    case 8:
    case 12:
        func_80031070();
        func_8001F778();
        break;
    case 11:
        D_800A33A4 = 0;
        func_8001F37C();
        if (D_801C1F04[0] != 0 && D_800A307C == D_800A33F4 && (D_800A32AC[1] & 0x100)) {
            *(s32 *)D_800A317C->vals = 0;
            func_80050738(D_800A339C);
            func_80052E18(4);
            D_801C1F04[0] = 0;
            D_800A2F2C = 0;
            D_800A2F74 = 0;
            D_800A33F4 = D_800A307C - 1;
        }
        if (*(s32 *)D_800A317C->vals == 0 && D_800A356C == 2) {
            *(s32 *)D_800A317C->vals = -1;
            func_80050738(D_800A339C);
            func_80052E18(7);
        }
        break;
    case 13:
        func_8001F37C();
        if (D_800A2FEC != 0) {
            D_800A303C = 0;
            func_800683E4();
            D_800A2F44 = 1;
            D_800A2F0C = 12;
        }
        break;
    }
}

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007A7C8);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007A7D4);

extern u16 D_8007C42C[];
extern u16 D_800A2A24;
extern s16 D_800A29F0;
extern volatile s32 D_800A31F4;
extern Unk800A8078 D_800A8078[2];
extern Unk8002CE64_Prim *D_800A30A4;
extern Unk8002CE64_Prim *D_800A31C4;
extern void *D_800A3374;
extern u32 *D_800A32E4;
extern s16 D_800A33BC;
extern s16 D_800A33D4;
extern s32 D_800A2F8C;
extern s32 func_8006B350(unsigned long spec);
extern void func_8006B370(unsigned long spec);
extern DISPENV *PutDispEnv(DISPENV *env);
extern DRAWENV *PutDrawEnv(DRAWENV *env);
extern u32 *ClearOTagR(u32 *ot, s32 n);
extern void DrawOTag(u32 *ot);
extern s32 DrawSync(s32 mode);
extern int VSync(int mode);
long func_8001FE30();
int func_800201A0(void);
void func_80020704(void);

void func_8001F37C(void) {
    s16 i;
    s16 cur;
    s32 n;

    for (i = 0; i < 18; i++) {
        D_8007C42C[i] = D_800A2A24 - 1;
    }
    if (D_800A2F0C == 11) {
        func_800201A0();
    }
    if (D_800A2F0C == 1 || D_800A2F0C == 13) {
        DrawSync(0);
        if (func_8006B350(0xF2000001) < 0x100) {
            VSync(0);
        }
        if (func_8006B350(0xF2000001) < 0x1FE) {
            VSync(0);
        }
        func_8001FE30();
        D_800A31F4 = 3;
    } else {
        DrawSync(0);
        n = func_8006B350(0xF2000001);
        if (D_800A29F0 < n) {
            D_800A29F0 = n;
        }
    }
    func_80020704();
    while (D_800A31F4 < 2) {
    }
    D_800A31F4 = 0;
    PutDispEnv(&D_800A8078[D_800A333C].disp);
    ClearOTagR(D_800A8078[D_800A333C].ot, 0xA00);
    cur = D_800A333C;
    n = D_800A30A4 - (Unk8002CE64_Prim *)D_800A8078[cur].buf;
    D_800A32E4 = D_800A8078[cur].ot;
    if (D_800A33BC < n) {
        D_800A33BC = n;
    }
    n = D_800A31C4 - (Unk8002CE64_Prim *)D_800A8078[cur].unk2874;
    if (D_800A33D4 < n) {
        D_800A33D4 = n;
    }
    n = (u8 *)D_800A3374 - (u8 *)D_800A8078[cur].prims;
    if (D_800A2F8C < n) {
        D_800A2F8C = n;
    }
    D_800A333C = cur ^ 1;
    PutDrawEnv(&D_800A8078[D_800A333C].draw);
    DrawOTag(&D_800A8078[D_800A333C].ot[0x9FF]);
    D_800A30A4 = (Unk8002CE64_Prim *)D_800A8078[D_800A333C].buf;
    D_800A31C4 = D_800A8078[D_800A333C].unk2874;
    D_800A3374 = D_800A8078[D_800A333C].prims;
    func_8006B370(0xF2000001);
}

extern Unk800A8078 D_800A8078[2];
extern Unk8002CE64_Prim *D_800A30A4;
extern Unk8002CE64_Prim *D_800A31C4;
extern void *D_800A3374;
extern u32 *D_800A32E4;
extern void DrawOTag(u32 *ot);
extern u32 *ClearOTagR(u32 *ot, s32 n);
extern u16 func_8004FB10(void);
extern s32 func_8006B350(unsigned long spec);
extern DISPENV *PutDispEnv(DISPENV *env);
extern DRAWENV *PutDrawEnv(DRAWENV *env);

void func_8001F778(void) {
    DrawOTag(&D_800A8078[D_800A333C].ot[0x9FF]);
    DrawSync(0);
    VSync(0);
    func_8004FB10();
    if (func_8006B350(0xF2000001) < 0x200) {
        VSync(0);
    }
    func_8004FB10();
    PutDispEnv(&D_800A8078[D_800A333C].disp);
    ClearOTagR(D_800A8078[D_800A333C].ot, 0xA00);
    D_800A32E4 = D_800A8078[D_800A333C].ot;
    D_800A333C ^= 1;
    PutDrawEnv(&D_800A8078[D_800A333C].draw);
    D_800A30A4 = (Unk8002CE64_Prim *)D_800A8078[D_800A333C].buf;
    D_800A31C4 = D_800A8078[D_800A333C].unk2874;
    D_800A3374 = D_800A8078[D_800A333C].prims;
    func_8006B370(0xF2000001);
}

extern s32 D_800A301C;

void func_8001F970(void) {
    D_800A30A4 = (Unk8002CE64_Prim *)D_800A8078[0].buf;
    D_800A31C4 = (Unk8002CE64_Prim *)D_800A8078[1].buf;
    for (D_800A301C = 0; D_800A301C < 0x47E; D_800A301C++) {
        setRGB0(D_800A30A4, 0x80, 0x80, 0x80);
        setRGB0(D_800A31C4, 0x80, 0x80, 0x80);
        setPolyFT4(D_800A30A4);
        setPolyFT4(D_800A31C4);
        setShadeTex(D_800A30A4, 0);
        setShadeTex(D_800A31C4, 0);
        D_800A30A4++;
        D_800A31C4++;
    }
    D_800A301C = 0;
    D_800A30A4 = D_800A8078[0].unk2874;
    D_800A31C4 = D_800A8078[1].unk2874;
    for (; D_800A301C < 0x1F4; D_800A301C++) {
        setRGB0(D_800A30A4, 0x80, 0x80, 0x80);
        setRGB0(D_800A31C4, 0x80, 0x80, 0x80);
        setPolyFT4(D_800A30A4);
        setPolyFT4(D_800A31C4);
        setShadeTex(D_800A30A4, 1);
        setShadeTex(D_800A31C4, 1);
        D_800A30A4++;
        D_800A31C4++;
    }
}

extern s16 D_801C0B44[];
extern s16 D_801C2034[];
s32 func_8001E9DC(s32);
void func_8001FCB0(void);

void func_8001FC20(void) {
    s16 i;

    func_80021264(func_8001FCB0, 1, 0);
    for (i = 0; i < 16; i++) {
        D_801C0B44[i] = func_8001E9DC(360) - 180;
        D_801C2034[i] = 0;
    }
}

void func_8001FCB0(void) {
    s16 i;

    for (i = 0; i < 16; i++) {
        D_801C0B44[i] += D_801C2034[i];
        if (D_801C0B44[i] > 0) {
            D_801C2034[i]--;
            if (D_801C0B44[i] > 180) {
                D_801C0B44[i] = 180;
            }
        } else {
            D_801C2034[i]++;
        }
    }
}

extern long OpenEvent(unsigned long desc, long spec, long mode, long (*func)());
extern long EnableEvent(long event);
extern void func_8006B3C0(void);
extern void func_8006B3D0(void);
extern void func_8006B340(unsigned long spec, unsigned short target, long mode);
extern void func_8006B360(unsigned long spec);
extern void func_8006B370(unsigned long spec);
extern long D_800A31AC;
long func_8001FE30();

void func_8001FD58(void) {
    if (D_800A31AC == 0) {
        func_8006B3C0();
        D_800A31AC = OpenEvent(0xF2000003, 2, 0x1000, func_8001FE30);
        EnableEvent(D_800A31AC);
        func_8006B340(0xF2000003, 1, 0x1000);
        func_8006B360(0xF2000003);
        func_8006B370(0xF2000003);
        func_8006B3D0();
    }
}

extern long CloseEvent(long event);

void func_8001FDE4(void) {
    if (D_800A31AC != 0) {
        func_8006B3C0();
        CloseEvent(D_800A31AC);
        D_800A31AC = 0;
        func_8006B3D0();
    }
}

extern s16 D_800A2A68;

long func_8001FE30() {
    D_800A31F4++;
    D_800A2A68--;
    func_8004FB10();
}

extern void *func_80022600(void *);

void *func_8001FE84(s32 size) {
    s32 old = (s32)D_800A33E4;

    D_800A33E4 = func_80022600((void *)(size + old));
    return (void *)old;
}

extern void func_80050758(void);
extern void func_8004FB38(void);
extern void func_8004FFE0(int volume, int pan);
extern s32 func_800504F0(s32, void *);
extern s32 D_800A32A4;

void func_8001FEBC(void) {
    func_80050758();
    func_8004FB38();
    func_8004FFE0(0x3FFF, 0);
    D_800A32A4 = func_800504F0(0, func_8003E414(D_800A33E4, 2));
}

typedef struct {
    u16 unk0;
    char name[6];
    char *desc;
} Unk8007C268;

extern Unk8007C268 D_8007C268[];
extern s16 D_800A29F2;
extern s16 D_800A29F4;
extern void *D_800A3374;
extern volatile u16 D_800A343C[];
extern void func_80053864(s32 x, s32 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);

void func_8001FF14(void) {
    void *prim = D_800A3374;
    s16 n = D_800A29F2;
    u8 col[4] = {0xFF, 0xFF, 0xFF, 0};

    D_800A3374 = prim;
    if (D_800A343C[1] & 0x8000) {
        D_800A33F4 = --D_800A307C;
    }
    if (D_800A343C[1] & 0x2000) {
        D_800A33F4 = ++D_800A307C;
    }
    if (D_800A343C[1] & 0x1000) {
        D_800A29F2 = n - 1;
    }
    if (D_800A343C[1] & 0x4000) {
        D_800A29F2++;
    }
    if (D_800A29F4 < 0) {
        D_800A29F4 = 0;
    }
    if (D_800A29F4 >= 8) {
        D_800A29F4 = 7;
    }
    if (D_800A29F2 < 0) {
        D_800A29F2 = 11;
    }
    if (D_800A29F2 >= 12) {
        D_800A29F2 = 0;
    }
    if (D_800A307C < 0) {
        D_800A307C = 23;
    }
    if (D_800A307C >= 24) {
        D_800A307C = 0;
    }
    func_80053864(40, 224, "LEVEL", 0x600, 0x280, col, col);
    func_80053864(100, 224, D_8007C268[D_800A307C].name, 0x600, 0x280, col, col);
    func_80053864(220, 224, D_8007C268[D_800A307C].desc, 0x600, 0x280, col, col);
}

extern s16 D_800A3424;
extern u8 D_801D7330[][4];
extern int CdGetToc(u8 (*loc)[4]);
extern s16 D_800A3404;

int func_8002014C(void) {
    u8 param[16];

    param[0] = 5;
    CdControlB(0xE, param, 0);
    D_800A3404 = CdGetToc(D_801D7330);
    D_800A3424 = 2;
    return -1;
}

extern s16 D_800A3234;
extern s16 D_800A3024;
extern u32 D_800A314C;
extern s16 D_800A2A68;
extern s16 D_800A3424;
extern int CdControlB(unsigned char com, unsigned char *param, unsigned char *result);
s32 func_80020380(s16 track);

/* CdlGetlocP result: track, index, min, sec, frame, amin, asec, aframe */
static u8 D_800A2E7C[8];

int func_800201A0(void) {
    s16 track = D_800A3234;

    if (track == -1 || D_800A2A68 >= 0) {
        return;
    }
    D_800A2A68 = 20;
    if (D_800A3424 != 0) {
        return;
    }
    if (track != D_800A3024) {
        D_800A3234 = D_800A3024;
        D_800A314C = D_801D7330[D_800A3024 + 1][1] + D_801D7330[D_800A3024 + 1][0] * 90 - 2;
    }
    CdControlB(0x11, 0, D_800A2E7C);
    if (D_800A2E7C[5] * 90 + D_800A2E7C[6] >= D_800A314C) {
        func_80020380(D_800A3234 - 2);
    }
}

extern s16 D_800A3424;
extern int CdControlB(unsigned char com, unsigned char *param, unsigned char *result);

void func_800202B4(void) {
    u8 result[8];

    if (D_800A3424 != 2) {
        CdControlB(8, 0, result);
        VSync(0);
        D_800A3424 = 2;
    }
}

extern s16 D_800A3424;
extern int CdControlB(unsigned char com, unsigned char *param, unsigned char *result);

void func_80020300(void) {
    u8 result[8];

    if (D_800A3424 == 1) {
        CdControlB(3, 0, result);
        D_800A3424 = 0;
    }
}

void func_80020340(void) {
    u8 result[8];

    if (D_800A3424 == 0) {
        CdControlB(9, 0, result);
        D_800A3424 = 1;
    }
}

extern s16 D_800A3234;
extern s16 D_800A3024;
extern u32 D_800A314C;
extern s16 D_800A305C[3];
extern s16 D_800A2A68;
extern u8 D_801D7330[][4];
extern int CdControl(unsigned char com, unsigned char *param, unsigned char *result);

s32 func_80020380(s16 track) {
    u8 unused[56];

    D_800A3424 = 0;
    D_800A3234 = track + 2;
    D_800A3024 = D_800A3234;
    D_800A314C = D_801D7330[D_800A3024 + 1][1] + D_801D7330[D_800A3024 + 1][0] * 90 - 2;
    CdControlB(2, D_801D7330[track + 2], 0);
    CdControlB(0xE, (unsigned char *)5, 0);
    CdControl(3, 0, 0);
    D_800A305C[0] = track;
    D_800A305C[1] = 30;
    D_800A2A68 = 20;
    return -1;
}

void func_80020468(void) {
    func_80020380(D_800A307C % 3 + 15);
}

typedef struct {
    u8 val0;
    u8 val1;
    u8 val2;
    u8 val3;
} CdlATV;

extern int CdMix(CdlATV *vol);

void func_800204C0(s32 vol) {
    CdlATV atv;

    atv.val0 = vol;
    atv.val1 = vol;
    atv.val2 = 0;
    atv.val3 = 0;
    CdMix(&atv);
}

extern char D_8007A7C8[];
extern char D_8007A7D4[];
extern u8 D_800A2A30[];
extern u8 D_800A2A3C[];
extern char *strcpy(char *dst, const char *src);

void func_800204F0(void) {
    char text[32];

    switch (D_800A307C) {
    case 3:
    case 8:
    case 13:
    case 18:
    case 22:
        func_80053864(160, (D_800A33C4 >> 1) - 30, D_8007A7C8, 0x600, 0x600, D_800A2A3C, D_800A2A30);
        func_80053864(160, (D_800A33C4 >> 1) + 30, D_8007A7D4, 0x600, 0x600, D_800A2A3C, D_800A2A30);
        break;
    default:
        strcpy(text, "LEVEL ");
        strcpy(text + 6, D_8007C268[D_800A307C].name);
        func_80053864(160, (D_800A33C4 >> 1) - 30, text, 0x600, 0x600, D_800A2A3C, D_800A2A30);
        func_80053864(160, (D_800A33C4 >> 1) + 30, D_8007C268[D_800A307C].desc, 0xAF0, 0x600, D_800A2A3C, D_800A2A30);
        break;
    }
    if (D_800A317C->unk14 != 0) {
        D_800A317C->unk14--;
    } else {
        func_80021554();
    }
}

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2A0B);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2A10);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2A18);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2A1C);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2A20);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2A24);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2A30);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2A34);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2A38);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2A3C);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2A40);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2A44);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2A48);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2A4C);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2A50);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2A54);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2A58);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2A5C);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2A60);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2A64);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2A68);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007A83C);

extern void FlushCache(void);

void func_800206CC(void) {
    DrawSync(0);
    func_8006B3C0();
    FlushCache();
    func_8006B3D0();
}

extern s16 D_801C1EEE;
extern volatile u16 D_800A343C[];
extern void func_80031070(void);

void func_80020704(void) {
    volatile u16 *pad;

    if (D_801C1EEE != 0) {
        pad = &D_800A343C[1];
        do {
            func_80031070();
            if (*pad & 0x20) {
                return;
            }
        } while (!(*pad & 0x800));
        D_801C1EEE = 0;
    }
}

extern volatile u16 D_800A343C[];
extern volatile u16 D_800A30F4[];
extern volatile u16 D_800A34CC[];
extern volatile u16 D_800A31A4[];

void func_8002076C(void) {
    short i = 1;
    int n;

    while (1) {
        D_800A343C[i] = D_800A30F4[i];
        D_800A34CC[i] = D_800A31A4[i];
        D_800A30F4[i] = 0;
        D_800A31A4[i] = 0;
        n = i--;
        if (n == 0) break;
    }
}

extern volatile u16 D_800A3144[];
extern volatile u16 D_800A2F9C[];
extern volatile u16 D_800A316C[];
extern u8 *D_800A3384[];

void func_800207DC(void) {
    s16 i;

    for (i = 0; i < 2; i++) {
        if (D_800A3384[i][0] != 0) {
            D_800A2F9C[i];
            D_800A316C[i] = D_800A3144[i];
            D_800A3144[i] = 0;
            D_800A30F4[i] |= ~D_800A316C[i] & D_800A3144[i];
            D_800A31A4[i] |= D_800A316C[i] & ~D_800A3144[i];
            D_800A2F9C[i] = 0;
        } else if (D_800A3384[i][1] == 0x41) {
            D_800A316C[i] = D_800A3144[i];
            D_800A3144[i] = ~(D_800A3384[i][3] + (D_800A3384[i][2] << 8));
            D_800A30F4[i] |= ~D_800A316C[i] & D_800A3144[i];
            D_800A31A4[i] |= D_800A316C[i] & ~D_800A3144[i];
            D_800A2F9C[i] = 1;
        } else {
            D_800A316C[i] = D_800A3144[i];
            D_800A3144[i] = 0;
            D_800A30F4[i] |= ~D_800A316C[i] & D_800A3144[i];
            D_800A31A4[i] |= D_800A316C[i] & ~D_800A3144[i];
            D_800A2F9C[i] = 0;
        }
    }
}

typedef struct {
    u8 *c[10];
} Unk8007C394;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
} Unk800209B8_Tile;

extern Unk8007C394 D_8007C394;
extern s16 D_800A3514;
extern void DrawPrim(void *p);

void func_800209B8(void) {
    Unk800209B8_Tile t;
    Unk8007C394 cols = D_8007C394;
    s16 tens = D_800A3514 / 10;
    s16 ones = D_800A3514 % 10;

    t.x0 = ones * 10 + 40;
    t.y0 = tens * 10 + 40;
    t.r0 = cols.c[ones][0];
    t.g0 = cols.c[ones][1];
    t.b0 = cols.c[ones][2];
    setlen(&t, 2);
    setcode(&t, 0x70);
    DrawPrim(&t);
    t.x0 = 0xA0;
    t.y0 = 0xC8;
    t.r0 = cols.c[tens][0];
    t.g0 = cols.c[tens][1];
    t.b0 = cols.c[tens][2];
    setlen(&t, 2);
    setcode(&t, 0x70);
    DrawPrim(&t);
    func_8001F778();
    if (++D_800A3514 >= 100) {
        D_800A3514 = 0;
    }
}

void func_80020B90(void) {
    Unk800209B8_Tile t;
    Unk8007C394 cols = D_8007C394;
    s16 tens = D_800A3514 / 10;
    s16 ones = D_800A3514 % 10;

    t.x0 = ones * 10 + 40;
    t.y0 = tens * 10 + 40;
    t.r0 = cols.c[ones][0];
    t.g0 = cols.c[ones][1];
    t.b0 = cols.c[ones][2];
    setlen(&t, 2);
    setcode(&t, 0x70);
    DrawPrim(&t);
    t.x0 = 0xA0;
    t.y0 = 0xC8;
    t.r0 = cols.c[tens][0];
    t.g0 = cols.c[tens][1];
    t.b0 = cols.c[tens][2];
    setlen(&t, 2);
    setcode(&t, 0x70);
    DrawPrim(&t);
    if (++D_800A3514 >= 100) {
        D_800A3514 = 0;
    }
}
extern u32 *D_800A32E4;
extern void *D_800A3374;
extern DRAWENV *SetDrawEnv(DR_ENV *dr_env, DRAWENV *env);

extern s16 D_800A3104;
extern s16 D_800A33C4;
extern char D_8007A83C[];
extern u8 D_800A2A34[];
void func_80020E38(s16 ofsx, s16 ofsy, u8 isbg, s16 x, s16 y, s16 w, s16 h);
extern void func_80053864(s32 x, s32 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);

void func_80020D60(void) {
    D_800A3104 = 0x9FE;
    if (D_800A333C == 0) {
        func_80020E38(320, 0, 0, 320, 0, 320, D_800A33C4);
    } else {
        func_80020E38(0, 0, 0, 0, 0, 320, D_800A33C4);
    }
    func_80053864(100, 56, D_8007A83C, 0x800, 0x800, D_800A2A34, D_800A2A34);
    func_80020E38(640, 0, 0, 640, 0, 320, 120);
}

void func_80020E38(s16 ofsx, s16 ofsy, u8 isbg, s16 x, s16 y, s16 w, s16 h) {
    DR_ENV *prim = D_800A3374;
    DRAWENV env;

    env.clip.x = x;
    env.clip.y = y;
    env.clip.w = w;
    env.clip.h = h;
    env.ofs[0] = ofsx;
    env.ofs[1] = ofsy;
    env.tw.x = 0;
    env.tw.y = 0;
    env.tw.w = 255;
    env.tw.h = 255;
    env.dtd = 255;
    env.dfe = 255;
    env.isbg = isbg;
    env.r0 = 0;
    env.g0 = 0;
    env.b0 = 0;
    SetDrawEnv(prim, &env);
    addPrim(D_800A32E4 + 0x9FE, prim);
    prim++;
    D_800A3374 = prim;
}

extern struct {
    s16 count[3];
    s16 size[3];
    s16 total;
    s16 unk8;
    s32 left;
} D_801D20B4;
extern u8 D_801C2058[];
extern u8 *D_801F7724[];
extern u8 *D_801F7924[];
extern u8 *D_801F7B24[];
extern u8 D_801F75A4[];
extern u8 D_801F7624[];
extern u8 D_801F76A4[];
extern s16 D_801F759C[3];
extern struct Task D_800A61F0[];
extern s16 D_800A31EC;
extern s16 D_800A3314;
extern s16 D_800A31BC;
extern s16 D_800A332C;
extern s16 D_800A3484;
extern s16 D_800A330C;
extern s32 D_800A79CC;
extern struct Task *D_800A32C4;
extern s32 D_800A2F7C;

void func_80020F08(void) {
    s32 left;
    u8 *p;
    s16 i;

    D_800A31EC = 0;
    D_800A3314 = 0;
    D_800A31BC = 0;
    D_800A332C = 0x800;
    D_800A3484 = 0x800;
    D_800A330C = 0x800;
    D_801D20B4.count[0] = 0x1C;
    D_801D20B4.count[1] = 0x10;
    D_801D20B4.count[2] = 0x10;
    D_801D20B4.size[0] = 0x400;
    D_801D20B4.size[1] = 0x200;
    D_801D20B4.size[2] = 0x168;
    D_801D20B4.unk8 = 5;
    left = 0x10000;
    p = D_801C2058;
    for (i = 0; i < D_801D20B4.count[0]; i++) {
        if (left - D_801D20B4.size[0] < 0) {
            D_801D20B4.count[0] = i;
            break;
        }
        D_801F7724[i] = p;
        D_801F75A4[i] = 0;
        p += D_801D20B4.size[0];
        left -= D_801D20B4.size[0];
    }
    if (left > 0) {
        for (i = 0; i < D_801D20B4.count[1]; i++) {
            if (left - D_801D20B4.size[1] < 0) {
                D_801D20B4.count[1] = i;
                break;
            }
            D_801F7924[i] = p;
            D_801F7624[i] = 0;
            p += D_801D20B4.size[1];
            left -= D_801D20B4.size[1];
        }
    } else {
        D_801D20B4.count[1] = 0;
    }
    if (left > 0) {
        for (i = 0; ; i++) {
            if (left - D_801D20B4.size[2] < 0) {
                D_801D20B4.count[2] = i;
                break;
            }
            D_801F7B24[i] = p;
            D_801F76A4[i] = 0;
            p += D_801D20B4.size[2];
            left -= D_801D20B4.size[2];
        }
        D_801D20B4.count[2] = i;
    } else {
        D_801D20B4.count[2] = 0;
    }
    D_801D20B4.left = left;
    D_800A2F7C = 0;
    D_800A317C = D_800A61F0;
    D_800A61F0[0].unk2E = 0;
    D_800A61F0[0].unk2F = 0;
    D_801F75A4[0] = 0xFF;
    D_800A32C4 = &D_800A61F0[1];
    D_800A61F0[0].next = D_800A61F0;
    D_800A61F0[0].prev = D_800A61F0;
    D_801D20B4.total = D_801D20B4.count[0] + D_801D20B4.count[1] + D_801D20B4.count[2];
    D_801F759C[0] = D_801D20B4.count[0];
    D_801F759C[1] = D_801D20B4.count[1];
    D_801F759C[2] = D_801D20B4.count[2];
    D_800A61F0[0].vals = (Unk800A317CVals *)D_801F7724[0];
    D_801F759C[0] = D_801D20B4.count[0] - 1;
    for (i = 1; i < 0x80; i++) {
        D_800A61F0[i].next = &D_800A61F0[i + 1];
        ((s32 *)&D_801F7D24)[i] = 3;
    }
    D_800A79CC = 0;
}

extern struct Task *D_800A32C4;
extern s32 D_800A2F7C;
extern s32 func_8002186C(s16);

Unk8003BA6C_Task *func_80021264(void (*fn)(), s16 flags, s16 size) {
    struct Task *t;
    struct Task *next;

    if (D_800A32C4 == NULL) {
        return NULL;
    }
    if ((s16)func_8002186C(size) == 0) {
        return NULL;
    }
    t = D_800A32C4;
    t->func = fn;
    next = t->next;
    D_800A317C->next->prev = t;
    t->next = D_800A317C->next;
    D_800A317C->next = t;
    t->prev = D_800A317C;
    t->unk14 = D_800A305C[0];
    t->unk16 = D_800A305C[1];
    t->unk18 = D_800A305C[2];
    D_800A32C4 = next;
    t->id = D_800A2F7C++;
    t->unk28 = 0xFF;
    t->unk29 = 0xFF;
    t->unk2A = 0xFF;
    t->flags = flags;
    t->cleanup = NULL;
    return (Unk8003BA6C_Task *)t;
}

extern struct Task *D_801F7D6C;

struct Task *func_80021358(void (*fn)(), s16 flags, s16 size) {
    struct Task *anchor = D_801F7D6C;
    struct Task *t;
    struct Task *next;

    if (D_800A32C4 == NULL) {
        return NULL;
    }
    if ((s16)func_8002186C(size) == 0) {
        return NULL;
    }
    t = D_800A32C4;
    t->func = fn;
    next = t->next;
    anchor->prev->next = t;
    t->prev = anchor->prev;
    t->next = anchor;
    anchor->prev = t;
    t->unk14 = D_800A305C[0];
    t->unk16 = D_800A305C[1];
    t->unk18 = D_800A305C[2];
    D_800A32C4 = next;
    t->id = D_800A2F7C++;
    t->flags = flags;
    t->cleanup = NULL;
    t->unk28 = 0x80;
    t->unk29 = 0x80;
    t->unk2A = 0x80;
    return t;
}

struct Task *func_80021454(struct Task *parent, void (*fn)(), s16 flags, s16 size) {
    struct Task *t;
    struct Task *next;

    if (D_800A32C4 == NULL) {
        return NULL;
    }
    if ((s16)func_8002186C(size) == 0) {
        return NULL;
    }
    t = D_800A32C4;
    t->func = fn;
    next = t->next;
    parent->next->prev = t;
    t->next = parent->next;
    parent->next = t;
    t->prev = parent;
    t->unk14 = D_800A305C[0];
    t->unk16 = D_800A305C[1];
    t->unk18 = D_800A305C[2];
    D_800A32C4 = next;
    t->id = D_800A2F7C++;
    t->flags = flags;
    t->cleanup = NULL;
    t->unk28 = 0;
    t->unk29 = 200;
    t->unk2A = 0xFF;
    return t;
}

void func_80021554(void) {
    struct Task *t;
    struct Task *next;

    switch (D_800A317C->unk2E) {
    case -1:
        break;
    case 0:
    case 1:
        D_801F75A4[D_800A317C->unk2F] = 0;
        D_801F759C[0]++;
        break;
    case 2:
        D_801F7624[D_800A317C->unk2F] = 0;
        D_801F759C[1]++;
        break;
    case 3:
        D_801F76A4[D_800A317C->unk2F] = 0;
        D_801F759C[2]++;
        break;
    }
    D_800A317C->unk2E = 0xFF;
    D_800A317C->unk2F = 0xFF;
    t = D_800A317C;
    t->vals = (Unk800A317CVals *)3;
    t->prev->next = t->next;
    t->next->prev = t->prev;
    next = D_800A32C4;
    D_800A32C4 = t;
    t->next = next;
    D_800A317C = t->prev;
}

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007A85C);

extern void func_80021554(void);

void func_80021698(s16 mask) {
    struct Task *cur = D_800A317C;

    for (D_800A317C = cur->next; D_800A317C != cur; D_800A317C = D_800A317C->next) {
        if (mask & D_800A317C->flags) {
            if (D_800A317C->cleanup != NULL) {
                D_800A317C->cleanup();
            }
            func_80021554();
        }
    }
    D_800A317C = cur;
}

extern void func_80020F08(void);
extern void func_8001EA74(void);
extern s16 D_800A3414;
extern s16 D_800A2F34;
extern s16 D_800A3454;
extern s16 D_800A3294;
extern s16 D_800A33CC;
extern s16 D_800A32BC;
extern u16 D_800A3014;

void func_8002174C(void) {
    func_80020F08();
    D_800A317C->unk28 = 0xFF;
    D_800A317C->unk29 = 0xFF;
    D_800A317C->unk2A = 0;
    D_800A3414 = 0;
    D_800A2F34 = 0;
    D_800A3454 = 0;
    D_800A3294 = 0;
    D_800A33CC = 0;
    D_800A32BC = 0;
    D_800A317C->func = func_8001EA74;
    for (;;) {
        D_800A317C->func();
        D_800A3014 += 5;
        D_800A317C = D_800A317C->next;
    }
}

void func_8002182C(struct Task *task) {
    struct Task *saved = D_800A317C;

    D_800A317C = task;
    task->func();
    D_800A317C = saved;
}

// NON_MATCHING: registers in the three pool searches, about 25 lines. One struct at D_801F759C
// (s16 free[3], pad, u8 used[3][0x80], u8 *ptr[3][0x80]) matches this function exactly, but then
// func_80020F08 stores free[0] through lui/at instead of keeping the address in v0 (2 stores);
// *free, free[4] and a one-element struct array don't change that. The two were probably in
// different files with different declarations.
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1", func_8002186C);
#else
s32 func_8002186C(s16 size) {
    struct Task *t = D_800A32C4;
    s16 i;

    if (size == 0) {
        t->vals = (Unk800A317CVals *)3;
        t->unk2E = 0xFF;
        t->unk2F = 0xFF;
        return -1;
    }
    if (size <= D_801D20B4.size[2] && D_801F759C[2] != 0) {
        for (i = 0; i < D_801D20B4.count[2]; i++) {
            if (D_801F76A4[i] == 0) {
                D_801F76A4[i] = 0xFF;
                D_801F759C[2]--;
                t->vals = (Unk800A317CVals *)D_801F7B24[i];
                t->unk2E = 3;
                t->unk2F = i;
                if (D_800A31EC < size) {
                    D_800A31EC = size;
                }
                if (size < D_800A332C) {
                    D_800A332C = size;
                }
                return -1;
            }
        }
    }
    if (size <= D_801D20B4.size[1] && D_801F759C[1] != 0) {
        for (i = 0; i < D_801D20B4.count[1]; i++) {
            if (D_801F7624[i] == 0) {
                D_801F7624[i] = 0xFF;
                D_801F759C[1]--;
                t->vals = (Unk800A317CVals *)D_801F7924[i];
                t->unk2E = 2;
                t->unk2F = i;
                if (D_800A3314 < size) {
                    D_800A3314 = size;
                }
                if (size < D_800A3484) {
                    D_800A3484 = size;
                }
                return -1;
            }
        }
    }
    if (size <= D_801D20B4.size[0] && D_801F759C[0] != 0) {
        for (i = D_801D20B4.count[0] - 1; i > 0; i--) {
            if (D_801F75A4[i] == 0) {
                D_801F75A4[i] = 0xFF;
                D_801F759C[0]--;
                t->vals = (Unk800A317CVals *)D_801F7724[i];
                t->unk2E = 1;
                t->unk2F = i;
                if (D_800A31BC < size) {
                    D_800A31BC = size;
                }
                if (size < D_800A330C) {
                    D_800A330C = size;
                }
                return -1;
            }
        }
    }
    return 0;
}
#endif

typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;

typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX;

typedef struct {
    s32 vx, vy, vz, pad;
} VECTOR;

extern s16 D_800A2A1A;
extern s16 D_800A2A20;
extern SVECTOR D_800A2FC4;
extern SVECTOR D_800A3194;
extern SVECTOR D_800A349C;
extern MATRIX D_801C0B64;
extern VECTOR D_801C1EC4;
extern MATRIX *func_8002384C(SVECTOR *rot, MATRIX *m);
extern void func_800223C8(MATRIX *m, s16 arg1);
extern VECTOR *ApplyMatrix(MATRIX *m, SVECTOR *v0, VECTOR *v1);
extern MATRIX *func_80070C9C(MATRIX *m, VECTOR *v);
extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);

void func_80021BE4(void) {
    if (D_800A2A1A != 0) {
        D_800A2A1A--;
        D_800A3194.vx = func_8001E9DC(0x50) + (s16)(D_800A3194.vx - 0x28);
        D_800A3194.vy = func_8001E9DC(0x50) + (s16)(D_800A3194.vy - 0x28);
        D_800A3194.vz = func_8001E9DC(0x50) + (s16)(D_800A3194.vz - 0x28);
    }
    D_800A349C.vx = -D_800A3194.vx;
    D_800A349C.vy = -D_800A3194.vy;
    D_800A349C.vz = -D_800A3194.vz;
    func_8002384C(&D_800A2FC4, &D_801C0B64);
    func_800223C8(&D_801C0B64, D_800A2A20);
    ApplyMatrix(&D_801C0B64, &D_800A349C, &D_801C1EC4);
    func_80070C9C(&D_801C0B64, &D_801C1EC4);
    SetRotMatrix(&D_801C0B64);
    SetTransMatrix(&D_801C0B64);
}

// NON_MATCHING: the original keeps the addresses of D_800A3120 and D_800A2F64 in saved registers, so its loads and the smoothing calls are scheduled differently (54 lines)
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1", func_80021D44);
#else
typedef struct {
    u8 pad0[8];
    s16 unk8;
    s16 unkA;
    s16 unkC;
    u8 padE[2];
    s16 unk10;
    s16 unk12;
    s16 unk14;
    u8 pad16[2];
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    u8 pad1E[2];
    s16 unk20;
    s16 unk22;
} Unk80021D44_Cam;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 pad6[0xA];
    s16 unk10;
    s16 unk12;
    s16 unk14;
    u8 pad16[0x36];
    s16 unk4C;
    s16 unk4E;
    s16 unk50;
    u8 pad52[0xC2];
    Unk80021D44_Cam cam;
} Unk80021D44;

struct Unk80045164;
extern struct Unk80045164 *D_801FBDC8[];
extern s16 D_800A3174;
extern s16 D_800A311C;
extern s16 D_800A3120;
extern s16 D_800A2F64;
extern s16 D_800A2A18;
extern SVECTOR D_800A34F4;
extern s32 D_800A3264;
extern s16 D_801C1EDE;
extern s16 func_80039458();
extern void func_80043498(s16 n, s16 side);

void func_80021D44(void) {
    Unk80021D44 *target = (Unk80021D44 *)D_801FBDC8[D_800A3574];
    Unk80021D44 *obj = (Unk80021D44 *)D_800A317C->vals;
    Unk80021D44_Cam *cam = &obj->cam;
    s16 rx;
    SVECTOR sv;
    SVECTOR sv2;

    if (D_800A3174 == 0) {
        target = obj;
        target->cam.unk20 = 0;
    }
    while (target == NULL) {
        if (++D_800A3574 >= 0x80) {
            D_800A3574 = 0;
        }
        target = (Unk80021D44 *)D_801FBDC8[D_800A3574];
    }
    obj->unk0 = target->unk0;
    obj->unk2 = target->unk2;
    obj->unk4 = target->unk4;
    obj->unk10 = target->unk10;
    obj->unk12 = target->unk12;
    obj->unk14 = target->unk14;
    obj->unk4C = target->unk4C;
    obj->unk4E = target->unk4E;
    obj->unk50 = target->unk50;

    D_800A3120 = -target->unk14;
    cam->unk18 = D_800A311C;
    cam->unk1A = target->unk12 & 0xFFF;
    if (cam->unk1A - cam->unkA >= 0x800) {
        cam->unkA += 0x1000;
    }
    if (cam->unk1A - cam->unkA < -0x7FF) {
        cam->unkA -= 0x1000;
    }
    cam->unk8 = func_800296F8(cam->unk8, cam->unk18, cam->unk22);
    cam->unkA = func_800296F8(cam->unkA, cam->unk1A, cam->unk22);
    cam->unkC = func_800296F8(cam->unkC, cam->unk1C, cam->unk22);
    D_800A2F64 = func_800296F8(D_800A2F64, D_800A311C, 0x80);
    D_800A2FC4.vz = func_800296F8(D_800A2FC4.vz, D_800A3120, 0x200);
    D_800A2FC4.vy = cam->unkA;
    D_800A2FC4.vy %= 0x1000;
    cam->unk20 += 8;
    if (cam->unk20 >= 0x800) {
        cam->unk20 -= 0x1000;
    }

    func_80023660(&D_800A2FC4, &D_801C0B64);
    ApplyMatrix(&D_801C0B64, &D_800A34F4, &D_801C1EC4);
    cam->unk10 = target->unk0 + D_801C1EC4.vx;
    cam->unk12 = target->unk2 + D_801C1EC4.vy + D_800A2A18 + 0x200 - D_800A2F64 * 8;
    cam->unk14 = target->unk4 + D_801C1EC4.vz;
    D_800A3194.vx = func_800296F8(D_800A3194.vx, cam->unk10, cam->unk22);
    D_800A3194.vy = func_800296F8(D_800A3194.vy, cam->unk12, cam->unk22);
    D_800A3194.vz = func_800296F8(D_800A3194.vz, cam->unk14, cam->unk22);

    rx = D_800A2FC4.vx;
    D_800A2FC4.vx = -rx;
    D_800A2FC4.vy = -D_800A2FC4.vy;
    D_800A2FC4.vx += D_800A2F64 * 2;
    func_80021BE4();
    D_800A3264 = 499;
    D_800A2FC4.vx = -D_800A2FC4.vx;
    D_800A2FC4.vy = -D_800A2FC4.vy;
    D_800A2FC4.vx = rx;

    if (D_801C1EDE != 0) {
        func_80043498(func_80039458(target), 0);
    }
}
#endif

extern s16 D_800A2F64;
typedef struct {
    SVECTOR pos;
    u8 pad8[8];
    SVECTOR rot;
    u8 pad18[0x34];
    s16 unk4C;
    s16 unk4E;
    s16 unk50;
    u8 pad52[0xC2];
    SVECTOR unk114;
    SVECTOR unk11C;
    SVECTOR unk124;
    SVECTOR unk12C;
    s16 unk134;
    s16 unk136;
} Unk8002214C;

// FAKE: volatile forces the reload of D_801F7D44 after the store; the original source file probably declared it this way (see D_801F7D50)
extern struct Task *volatile D_801F7D44;
extern u8 *D_800A3474;
extern s16 D_800A329C;
extern s16 D_800A311C;
extern s16 D_800A311E;
extern s16 D_800A3120;
extern s16 D_800A2A18;
extern s16 D_800A2A22;
extern SVECTOR D_800A34F4;
extern s16 D_800A3174;
extern s32 D_800A3264;
extern void func_80021D44();
extern void func_8004379C(short id, SVECTOR *out);
extern s16 func_80023E80(void *obj, s32 *a, s32 *b);
extern MATRIX *func_80023660(SVECTOR *r, MATRIX *m);

typedef struct {
    s16 pad0[2];
    s16 node;
    s16 pad6[3];
    s16 angle;
    u8 padE[0x12];
} Unk8002214C_Entry;
extern Unk8003BA6C_Task *D_801F7D3C[];
void func_8002214C(void) {
    Unk8002214C *p;
    s32 i;
    s32 tmp;

    D_801F7D44 = (struct Task *)func_80021264(func_80021D44, 1, 0x24);
    i = D_800A329C != 0;
    p = (Unk8002214C *)D_801F7D44->vals;
    func_8004379C(((Unk8002214C_Entry *)D_800A3474)[i].node, &p->pos);
    p->pos.vy = 0x800;
    p->pos.vy = func_80023E80(p, &tmp, &tmp);
    p->rot.vx = 0;
    p->rot.vy = ((Unk8002214C_Entry *)D_800A3474)[i].angle;
    p->rot.vz = 0;
    p->unk4C = 0;
    p->unk4E = 0;
    p->unk50 = 0;
    p->unk114.vx = p->pos.vx;
    p->unk114.vy = p->pos.vy;
    p->unk114.vz = p->pos.vz;
    p->unk11C.vx = p->rot.vx;
    p->unk11C.vy = p->rot.vy;
    p->unk11C.vz = p->rot.vz;
    p->unk124.vx = 0;
    p->unk124.vy = 0;
    p->unk124.vz = 0;
    p->unk12C.vx = 0;
    p->unk12C.vy = 0;
    p->unk12C.vz = 0;
    p->unk134 = 0;
    p->unk136 = 0x400;
    D_800A2FC4.vx = 0x140;
    D_800A2FC4.vy = 0;
    D_800A2FC4.vz = 0;
    ((SVECTOR *)&D_800A311C)->vx = 0;
    ((SVECTOR *)&D_800A311C)->vy = 0;
    ((SVECTOR *)&D_800A311C)->vz = 0;
    ((SVECTOR *)&D_800A2F64)->vx = 0;
    ((SVECTOR *)&D_800A2F64)->vy = 0;
    ((SVECTOR *)&D_800A2F64)->vz = 0;
    D_800A2A18 = 800;
    D_800A34F4.vx = 0;
    D_800A34F4.vy = 0;
    D_800A34F4.vz = -0x900;
    D_800A3174 = 0;
    func_80023660(&D_800A2FC4, &D_801C0B64);
    ApplyMatrix(&D_801C0B64, &D_800A34F4, &D_801C1EC4);
    D_800A3194.vx = p->pos.vx + D_801C1EC4.vx;
    D_800A3194.vy = p->pos.vy + D_801C1EC4.vy + 800;
    D_800A3194.vz = p->pos.vz + D_801C1EC4.vz;
    D_800A2FC4.vx = -D_800A2FC4.vx;
    D_800A2FC4.vy = -D_800A2FC4.vy;
    func_80021BE4();
    D_800A3264 = 500;
    D_800A2A20 = 0x1800;
    D_800A2A22 = 0x480;
    D_800A2FC4.vx = -D_800A2FC4.vx;
    D_800A2FC4.vy = -D_800A2FC4.vy;
}

void func_800223C8(MATRIX *m, s16 scale) {
    m->m[2][0] = (m->m[2][0] * scale) >> 12;
    m->m[2][1] = (m->m[2][1] * scale) >> 12;
    m->m[2][2] = (m->m[2][2] * scale) >> 12;
}

s32 func_80022424(void) {
    return 0;
}

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    s16 w, h;
} TILE;

typedef struct {
    u8 minute, second, sector, track;
} CdlLOC;

typedef struct {
    CdlLOC pos;
    u32 size;
    char name[16];
} CdlFILE;

extern void CdSetDebug(int level);
extern CdlFILE *CdSearchFile(CdlFILE *fp, char *name);
extern int CdRead(int sectors, u32 *buf, int mode);
extern void SetTile(TILE *p);
extern void DrawPrim(void *p);
extern int CdReadSync(int mode, u8 *result);
extern s32 func_80022424();

s32 func_8002242C(u32 *buf, char *name) {
    CdlFILE file;
    TILE tile;
    s32 i;

    CdSetDebug(0);
    if (CdSearchFile(&file, name) == NULL) {
        for (i = 0; i < 201; i++) {
            VSync(0);
            LoadTPage(func_80022424, 0, 0, 0xFA, i & 0xFF, 0x100, 0x100);
        }
        return 0;
    }
    CdControlB(0x15, (unsigned char *)&file.pos, 0);
    CdRead((file.size + 0x7FF) >> 11, buf, 0x80);
    i = 0;
    tile.x0 = 0;
    tile.y0 = 200;
    tile.w = 320;
    tile.h = 15;
    tile.r0 = 0;
    tile.g0 = 0;
    tile.b0 = 0;
    SetTile(&tile);
    DrawPrim(&tile);
    tile.w = 1;
    tile.h = 5;
    tile.r0 = 0xFF;
    tile.g0 = 0xFF;
    tile.b0 = 0;
    while (CdReadSync(1, 0) > 0) {
        VSync(0);
        if (i++ > 300) {
            return 0;
        }
        switch (i % 10) {
        case 0:
            tile.h = 10;
            break;
        case 5:
            tile.h = 5;
            break;
        default:
            tile.h = 1;
            break;
        }
        tile.x0 = i;
        DrawPrim(&tile);
    }
    return file.size;
}

void *func_80022600(void *p) {
    u32 v = (u32)p;
    v += 3;
    v &= ~3;
    return (void *)v;
}

typedef struct {
    u8 pad0[0x12];
    u16 flags;
} Unk80032344_Face;

typedef struct {
    Unk80032344_Face *faces;
    void (*unk4)();
    u8 unk8;
    u8 unk9;
    s16 unkA;
} GridCell;

typedef struct {
    s16 unk0;
    u16 x;
    u16 z;
    u16 w;
    u16 h;
    u16 unkA;
    u16 unkC;
    u16 unkE;
    u8 pad10[4];
    s32 nfaces;
    s32 nverts;
    GridCell *cells;
    void *faces;
    u8 pad24[4];
    void *verts;
} Grid;

// NON_MATCHING: stack slots of the spilled locals, register allocation (24 lines)
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1", func_80022610);
#else
typedef struct {
    s16 ang;
    s16 dx;
    s16 dz;
} Unk80022610_Step;

typedef struct {
    Unk80032344_Face *faces;
    s16 mode;
} Unk80022610_List;

extern Grid D_800A79F0;
extern s16 D_800A2F3C;
extern s16 D_800A2A22;
extern s16 D_800A2FC6;
extern SVECTOR D_800A3194;
extern s16 D_801C1EE2;
extern s16 D_800A342C;
extern s16 D_800A3214;
extern Unk80022610_List D_801C0B84[];
extern s16 D_8007C3CC[];
extern s16 D_8007F528[][32];
extern Unk80022610_Step D_8007C730[];
extern void (*D_8007FF9C[])(Unk80032344_Face *f);
extern void (*D_8008001C[])(Unk80032344_Face *f);

void func_80022610(void) {
    GridCell *cell;
    Unk80032344_Face *f;
    u16 cx;
    u16 cz;
    s16 ang;
    u16 x;
    u16 z;
    s16 n;
    s16 ray;
    s16 far;
    s16 lo;
    s16 hi;
    s16 k;
    s16 j;

    D_800A2F3C = 0;
    D_800A2A22 = 0x480;
    ang = -D_800A2FC6;
    cx = D_800A79F0.x + (D_800A3194.vx >> 9);
    cz = D_800A79F0.z + (D_800A3194.vz >> 9);
    SetRotMatrix(&D_801C0B64);
    n = 0;
    SetTransMatrix(&D_801C0B64);
    if (cx < D_800A79F0.w && cz < D_800A79F0.h) {
        cell = D_800A79F0.cells + D_800A79F0.w * cz + cx;
        cell->unk8 = 0;
        if (D_801C1EE2 != 0 && cell->unk4 != NULL) {
            cell->unk4(cx, cz, cell);
        }
        if (cell->faces != NULL) {
            D_801C0B84[n].faces = cell->faces;
            D_801C0B84[n].mode = 1;
            n++;
        }
    }
    for (ray = 0; ray < 17; ray++) {
        far = ray >= 8;
        hi = (ang & 0xFFF) + D_8007C3CC[ray];
        lo = (ang & 0xFFF) - D_8007C3CC[ray];
        if (lo < 0) {
            lo += 0x1000;
            hi += 0x1000;
        }
        k = D_8007F528[ray][lo / 128];
        while (D_8007C730[k].ang < lo) {
            k++;
        }
        D_800A342C = 0;
        j = k - 1;
        if (j < D_8007F528[ray][0]) {
            j = D_8007F528[ray][31];
        }
        x = cx + D_8007C730[j].dx;
        z = cz + D_8007C730[j].dz;
        if (x < D_800A79F0.w && z < D_800A79F0.h) {
            cell = D_800A79F0.cells + D_800A79F0.w * z + x;
            cell->unk8 = far;
            if (D_801C1EE2 != 0 && cell->unk4 != NULL) {
                cell->unk4(x, z, cell);
            }
        }
        while (D_8007C730[k].ang <= hi) {
            x = cx + D_8007C730[k].dx;
            z = cz + D_8007C730[k].dz;
            k++;
            if (x < D_800A79F0.w && z < D_800A79F0.h) {
                cell = D_800A79F0.cells + D_800A79F0.w * z + x;
                cell->unk8 = far;
                if (D_801C1EE2 != 0 && cell->unk4 != NULL) {
                    cell->unk4(x, z, cell);
                }
                if (cell->faces != NULL && ray != 16) {
                    D_801C0B84[n].faces = cell->faces;
                    if (ray < 8) {
                        D_801C0B84[n].mode = 1;
                    } else {
                        D_801C0B84[n].mode = 0;
                    }
                    n++;
                }
            }
        }
        x = cx + D_8007C730[k].dx;
        z = cz + D_8007C730[k].dz;
        if (x < D_800A79F0.w && z < D_800A79F0.h) {
            cell = D_800A79F0.cells + D_800A79F0.w * z + x;
            cell->unk8 = far;
            if (D_801C1EE2 != 0 && cell->unk4 != NULL) {
                cell->unk4(x, z, cell);
            }
        }
    }
    while (n-- != 0) {
        f = D_801C0B84[n].faces;
        switch (D_801C0B84[n].mode) {
        case 0:
            do {
                D_8007FF9C[f->flags & 0x1F](f);
                D_800A3214++;
            } while (!((f++)->flags & 0x80));
            break;
        case 1:
            do {
                D_8008001C[f->flags & 0x1F](f);
                D_800A3214++;
            } while (!((f++)->flags & 0x80));
            break;
        }
    }
}
#endif

typedef struct {
    s32 end;
    u8 pad4[0xDC24];
} Unk800AA8EC;

extern Unk800AA8EC D_800AA8EC[];

typedef struct {
    SVECTOR *v[4];
    u16 tex;
    u8 type;
    s8 clut;
} Unk80022D60_Face;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
    u16 uv0;
    u16 clut;
    s32 xy1;
    u32 uv1;
    s32 xy2;
    u16 uv2;
    u16 pad;
} Unk80022D60_FT3;

extern u16 D_8007C6F0[];
extern s16 D_800A3224;
extern s16 D_800A2A22;
extern s32 D_800A2EFC;
extern s32 D_800A326C;
extern s32 D_800A3394;
extern void *D_800A3154;
extern s32 func_800292FC(void);
extern s32 func_800293A4(void);
extern s32 RotNclip3(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, s32 *sxy0, s32 *sxy1, s32 *sxy2, s32 *p, s32 *otz, s32 *flag);
extern s32 RotNclip4(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, SVECTOR *v3, s32 *sxy0, s32 *sxy1, s32 *sxy2, s32 *sxy3, s32 *p, s32 *otz, s32 *flag);
extern s32 RotTransPers3(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, s32 *sxy0, s32 *sxy1, s32 *sxy2, s32 *p, s32 *flag);
extern s32 RotTransPers4(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, SVECTOR *v3, s32 *sxy0, s32 *sxy1, s32 *sxy2, s32 *sxy3, s32 *p, s32 *flag);
extern void AddPrim(void *ot, void *p);

void func_80022D60(Unk80022D60_Face *f) {
    Unk80022D60_FT3 *ft;
    Unk8002CE64_Prim *p;
    u16 *tex;
    u32 *ot;
    u16 t;
    s16 c;

    if ((s32)D_800A3374 > D_800AA8EC[D_800A333C].end - 400) {
        return;
    }
    t = D_8007C6F0[*(u16 *)&f->type & 0x1F];
    if (t & 0x100) {
        return;
    }
    if (t & 2) {
        ft = D_800A3374;
        if (t & 1) {
            D_800A326C = RotTransPers3(f->v[2], f->v[1], f->v[0], &ft->xy0, &ft->xy1, &ft->xy2, &D_800A2EFC, &D_800A3394);
        } else if (RotNclip3(f->v[2], f->v[1], f->v[0], &ft->xy0, &ft->xy1, &ft->xy2, &D_800A2EFC, &D_800A326C, &D_800A3394) <= 0) {
            return;
        }
        D_800A326C = func_800292FC();
        if (D_800A3224 != 0 && D_800A326C < 8) {
            return;
        }
        if (D_800A326C > D_800A2A22) {
            c = (0x100 - (D_800A326C - D_800A2A22)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            tex = (u16 *)((u8 *)D_800A3154 + f->tex);
            ft->uv0 = tex[0];
            ft->uv1 = *(u32 *)(tex + 2);
            ft->uv2 = tex[4];
            ft->clut = tex[f->clut + 14];
            ft->r0 = c;
            ft->g0 = c;
            ft->b0 = c;
            if (t & 4) {
                setSemiTrans(ft, 1);
            }
            setlen(ft, 7);
            setcode(ft, 0x24);
            ot = D_800A32E4 + D_800A326C;
            if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                AddPrim(ot, ft);
            }
            ft++;
            D_800A3374 = ft;
        }
    } else {
        p = D_800A3374;
        if (!(t & 4)) {
            p = D_800A30A4;
        }
        if (t & 1) {
            D_800A326C = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &p->xy0, &p->xy1, &p->xy3, &p->xy2, &D_800A2EFC, &D_800A3394);
        } else if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &p->xy0, &p->xy1, &p->xy3, &p->xy2, &D_800A2EFC, &D_800A326C, &D_800A3394) <= 0) {
            return;
        }
        D_800A326C = func_800293A4();
        if (D_800A326C > D_800A2A22) {
            c = (0x100 - (D_800A326C - D_800A2A22)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            tex = (u16 *)((u8 *)D_800A3154 + f->tex);
            if (t & 8) {
                p->uv1 = tex[0];
                p->uv0 = tex[2];
                p->uv3 = tex[4];
                p->uv2 = tex[6];
                p->tpage = tex[3];
            } else {
                p->uv0 = tex[0];
                *(u32 *)&p->uv1 = *(u32 *)(tex + 2);
                p->uv2 = tex[4];
                p->uv3 = tex[6];
            }
            p->clut = tex[f->clut + 14];
            p->r0 = c;
            p->g0 = c;
            p->b0 = c;
            if (t & 4) {
                setlen(p, 9);
                setcode(p, 0x2E);
            }
            ot = D_800A32E4 + D_800A326C;
            if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                AddPrim(ot, p);
            }
            if (t & 4) {
                p++;
                D_800A3374 = p;
            } else {
                D_800A30A4++;
            }
        }
    }
}

extern unsigned short D_801FC0D8[16];
extern void SetFarColor(long r, long g, long b);
extern int func_800296F8(s32 a, s32 b, s32 t);

void func_80023270(unsigned short *src, s16 t, u8 r, u8 g, u8 b, s32 unused) {
    unsigned short *dst;
    u8 col[3];
    unsigned short i;
    int semi;
    unsigned short stp;

    SetFarColor(r, g, b);
    dst = D_801FC0D8;
    i = 0;
    semi = 0;
    for (; i < 16; i++) {
        stp = 0;
        if (*src == 0) {
            col[0] = 0;
            col[1] = 0;
            col[2] = 0;
            src++;
        } else {
            if (semi) {
                stp = (i < 4) << 15;
            } else {
                stp = 0x8000;
            }
            col[0] = (*src & 0x1F) << 3;
            col[1] = ((*src >> 5) & 0x1F) << 3;
            col[2] = ((*src >> 10) & 0x1F) << 3;
            src++;
            col[0] = func_800296F8(col[0], r, t);
            col[1] = func_800296F8(col[1], g, t);
            col[2] = func_800296F8(col[2], b, t);
        }
        *dst++ = stp | (((col[0] >> 3) + ((col[1] >> 3) << 5) + ((col[2] >> 3) << 10)) & 0x7FFF);
    }
}

extern unsigned short D_801FC0D8[16];

void func_80023400(unsigned short *src) {
    unsigned short *dst = D_801FC0D8;
    unsigned short i;
    int unused[2];

    for (i = 0; i < 16; i++) {
        if (*src == 0) {
            *dst = 0;
        } else {
            *dst = 0xFFFF;
        }
        dst++;
        src++;
    }
}

extern s16 D_800854C0[];

MATRIX *func_80023450(SVECTOR *r, MATRIX *m) {
    s16 cx, sx, cy, sy, cz, sz;
    s16 cxsy, sxsy;

    cx = D_800854C0[(-(u16)r->vx + 0x400) & 0xFFF];
    sy = D_800854C0[-(u16)r->vy & 0xFFF];
    sx = D_800854C0[-(u16)r->vx & 0xFFF];
    cxsy = (cx * sy) >> 12;
    sxsy = (sx * sy) >> 12;
    cy = D_800854C0[(-(u16)r->vy + 0x400) & 0xFFF];
    cz = D_800854C0[(-(u16)r->vz + 0x400) & 0xFFF];
    sz = D_800854C0[-(u16)r->vz & 0xFFF];
    m->m[0][0] = (u32)(cy * cz) >> 12;
    m->m[0][1] = (u32)(-cx * sz - sxsy * cz) >> 12;
    m->m[0][2] = (u32)(sx * sz - cxsy * cz) >> 12;
    m->m[1][0] = (u32)(cy * sz) >> 12;
    m->m[1][1] = (u32)(cx * cz - sxsy * sz) >> 12;
    m->m[1][2] = (u32)(-sx * cz - cxsy * sz) >> 12;
    m->m[2][0] = sy;
    m->m[2][1] = (u32)(sx * cy) >> 12;
    m->m[2][2] = (u32)(cx * cy) >> 12;
    return m;
}

MATRIX *func_80023660(SVECTOR *r, MATRIX *m) {
    s16 cx, sx, cy, sy, cz, sz;
    u16 ax, ay, az;
    s32 cxsy, cxcy, sxsy, sxcy;

    ax = r->vx;
    ay = r->vy;
    cx = D_800854C0[(ax + 0x400) & 0xFFF];
    sy = D_800854C0[ay & 0xFFF];
    cxsy = cx * sy;
    cy = D_800854C0[(ay + 0x400) & 0xFFF];
    cxcy = cx * cy;
    sx = D_800854C0[ax & 0xFFF];
    sxsy = sx * sy;
    sxcy = sx * cy;
    az = r->vz;
    cz = D_800854C0[(az + 0x400) & 0xFFF];
    sz = D_800854C0[az & 0xFFF];
    m->m[0][0] = (u32)(cy * cz) >> 12;
    m->m[0][1] = (u32)(-(s16)(cxcy >> 12) * sz - sxsy) >> 12;
    m->m[0][2] = (u32)((s16)(sxcy >> 12) * sz - cxsy) >> 12;
    m->m[1][0] = sz;
    m->m[1][1] = (u32)(cx * cz) >> 12;
    m->m[1][2] = (u32)(-sx * cz) >> 12;
    m->m[2][0] = (u32)(sy * cz) >> 12;
    m->m[2][1] = (u32)(-(s16)(cxsy >> 12) * sz + sxcy) >> 12;
    m->m[2][2] = (u32)((s16)(sxsy >> 12) * sz + cxcy) >> 12;
    return m;
}

MATRIX *func_8002384C(SVECTOR *rot, MATRIX *m) {
    u16 ax, ay, az;
    s16 cx, sx, cy, sy, cz, sz;
    s32 sxsy, sxcy;

    ax = rot->vx;
    ay = rot->vy;
    sx = D_800854C0[ax & 0xFFF];
    sy = D_800854C0[ay & 0xFFF];
    sxsy = sx * sy;
    cy = D_800854C0[(ay + 0x400) & 0xFFF];
    sxcy = sx * cy;
    az = rot->vz;
    cz = D_800854C0[(az + 0x400) & 0xFFF];
    sz = D_800854C0[az & 0xFFF];
    cx = D_800854C0[(ax + 0x400) & 0xFFF];
    m->m[0][0] = -((cy * cz + (s16)(sxsy >> 12) * sz) >> 12);
    m->m[0][1] = -((-cx * sz) >> 12);
    m->m[0][2] = -((-sy * cz + (s16)(sxcy >> 12) * sz) >> 12);
    m->m[1][0] = -((cy * sz - (s16)(sxsy >> 12) * cz) >> 12);
    m->m[1][1] = -((cx * cz) >> 12);
    m->m[1][2] = -((-sy * sz - (s16)(sxcy >> 12) * cz) >> 12);
    m->m[2][1] = sx;
    m->m[2][0] = (u32)(cx * sy) >> 12;
    m->m[2][2] = (u32)(cx * cy) >> 12;
    return m;
}

MATRIX *func_80023A64(SVECTOR *rot, MATRIX *m) {
    u16 ax, ay, az;
    s16 cx, sx, cy, sy, cz, sz;
    s32 sxsy, sxcy;

    ax = rot->vx;
    ay = rot->vy;
    sx = D_800854C0[ax & 0xFFF];
    sy = D_800854C0[ay & 0xFFF];
    sxsy = sx * sy;
    cy = D_800854C0[(ay + 0x400) & 0xFFF];
    sxcy = sx * cy;
    az = rot->vz;
    cz = D_800854C0[(az + 0x400) & 0xFFF];
    sz = D_800854C0[az & 0xFFF];
    cx = D_800854C0[(ax + 0x400) & 0xFFF];
    m->m[0][0] = -((cy * cz + (s16)(sxsy >> 12) * sz) >> 12);
    m->m[0][1] = -((-cx * sz) >> 12);
    m->m[0][2] = -((-sy * cz + (s16)(sxcy >> 12) * sz) >> 12);
    m->m[1][0] = -((cy * sz - (s16)(sxsy >> 12) * cz) >> 12);
    m->m[1][1] = -((cx * cz) >> 12);
    m->m[1][2] = -((-sy * sz - (s16)(sxcy >> 12) * cz) >> 12);
    m->m[2][1] = sx;
    m->m[2][0] = (u32)(cx * sy) >> 12;
    m->m[2][2] = (u32)(cx * cy) >> 12;
    return m;
}

MATRIX *func_80023C7C(SVECTOR *r, MATRIX *m) {
    s16 cx, sx, sy, sz;
    s32 cy, cz;
    u16 ax, ay, az;
    s32 cxsy, sxsy;

    ax = r->vx;
    ay = r->vy;
    cx = D_800854C0[(ax + 0x400) & 0xFFF];
    sy = D_800854C0[ay & 0xFFF];
    cxsy = cx * sy;
    sx = D_800854C0[ax & 0xFFF];
    sxsy = sx * sy;
    az = r->vz;
    cy = D_800854C0[(ay + 0x400) & 0xFFF];
    cz = D_800854C0[(az + 0x400) & 0xFFF];
    sz = D_800854C0[az & 0xFFF];
    m->m[0][2] = -sy;
    m->m[0][0] = (u32)(cy * cz) >> 12;
    m->m[0][1] = (u32)(-cy * sz) >> 12;
    m->m[1][0] = (u32)(cx * sz - (s16)(sxsy >> 12) * cz) >> 12;
    m->m[1][1] = (u32)((s16)(sxsy >> 12) * sz + cx * cz) >> 12;
    m->m[1][2] = (u32)(-sx * cy) >> 12;
    m->m[2][0] = (u32)((s16)(cxsy >> 12) * cz + sx * sz) >> 12;
    m->m[2][1] = (u32)(sx * cz - (s16)(cxsy >> 12) * sz) >> 12;
    m->m[2][2] = (u32)(cx * cy) >> 12;
    return m;
}

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Unk80023E80;

extern u16 D_800A79F2;
extern u16 D_800A79F4;
extern u16 D_800A79FE;
extern u16 *D_800A2F5C;

s16 func_80023E80(void *obj, s32 *a, s32 *b) {
    Unk80023E80 *p = obj;
    s16 *out = (s16 *)a;
    s16 *side = (s16 *)b;
    s16 cx = (p->x >> 8) + D_800A79F2 * 2;
    s16 cz = (p->z >> 8) + D_800A79F4 * 2;
    u16 *c;
    s16 h0, h1, h2, h3;
    s16 alt;
    s16 inv;
    s16 res;
    s16 top, bot;
    s16 v;
    s16 fx;
    s16 fz;

    if ((u16)cx >= 0x7C || (u16)cz >= 0x7C) {
        *out = 0;
        *side = 0;
        return 0;
    }
    inv = 0;
    c = &D_800A2F5C[(cx + D_800A79FE * cz) * 5];
    h0 = c[0];
    h1 = c[1];
    h2 = c[2];
    h3 = c[3];
    alt = 0;
    res = -1;
    *side = -1;
    if (h0 < 0) {
        fx = p->x & 0xFF;
        fz = p->z & 0xFF;
        alt = h2;
        inv = ~h0;
        *side = 0;
        res = inv;
        if (0xFF - fz < fx) {
            res = alt;
        }
    }
    if (h1 < 0) {
        fx = p->x & 0xFF;
        fz = p->z & 0xFF;
        alt = h3;
        inv = ~h1;
        *side = 1;
        res = inv;
        if (fx < fz) {
            res = alt;
        }
    }
    if (h2 < 0) {
        fx = p->x & 0xFF;
        fz = p->z & 0xFF;
        alt = h0;
        inv = ~h2;
        *side = 2;
        res = inv;
        if (fx < 0xFF - fz) {
            res = alt;
        }
    }
    if (h3 < 0) {
        fx = p->x & 0xFF;
        fz = p->z & 0xFF;
        alt = h1;
        inv = ~h3;
        *side = 3;
        res = inv;
        if (fz < fx) {
            res = alt;
        }
    }
    if (res == -1) {
        top = ((0x100 - (p->x & 0xFF)) * h0 + (p->x & 0xFF) * h1) >> 8;
        bot = ((0x100 - (p->x & 0xFF)) * h3 + (p->x & 0xFF) * h2) >> 8;
        res = ((0x100 - (p->z & 0xFF)) * top + (p->z & 0xFF) * bot) >> 8;
        *out = res;
        if ((c[4] & 0x800) && p->y < res - 0x200) {
            res -= (c[4] & 0x700) + 0x500;
            if (p->y < res - 0x80) {
                return 0;
            }
        }
    } else {
        *out = alt;
        if ((c[4] & 0x800) && p->y < res - 0x200) {
            if (res == alt) {
                v = alt - ((c[4] & 0x700) + 0x500);
                if (p->y < v - 0x80) {
                    return 0;
                }
                return v;
            }
            v = alt - ((c[4] & 0x700) + 0x500);
            if (v != inv) {
                return 0;
            }
            return v;
        }
    }
    return res;
}

extern int func_800296F8(s32 a, s32 b, s32 t);

void func_800241BC(s16 *a, s16 *b, s16 t, s16 *out) {
    out[0] = func_800296F8(a[0], b[0], t);
    out[1] = func_800296F8(a[1], b[1], t);
    out[2] = func_800296F8(a[2], b[2], t);
}

typedef struct {
    int *p;
    int pad[3];
} Entry16;

extern Entry16 *D_800A353C;

// NON_MATCHING: registers only: the original keeps prev (anim + offset after the join in loop 3) in a0, ours in v0; with prev in a0 the rest matches, 4 lines
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1", func_80024240);
#else
typedef struct {
    SVECTOR v[27];
} Unk80024240_Frame;

typedef struct {
    s32 unk0;
    u32 count;
    u8 pad8[0x10];
    Unk80024240_Frame frames[1];
} Unk80024240;

extern SVECTOR D_800A34B4;
extern SVECTOR D_800A3544;
extern SVECTOR D_800A354C;
extern VECTOR D_801F74C0;
extern MATRIX D_801FB868;
extern MATRIX *func_80023C7C(SVECTOR *r, MATRIX *m);
extern s32 func_80028B04();

void func_80024240(s16 idx) {
    Unk80024240 *anim = (Unk80024240 *)D_800A353C[idx].p;
    Unk80024240_Frame *f;
    Unk80024240_Frame *prev;
    s32 dz;
    s32 dx;
    s16 acc;
    s16 n;
    s16 j;
    s16 a;
    s32 d;

    dx = 0;
    dz = 0;
    n = anim->count;
    acc = 0;
    while (n--) {
        f = &anim->frames[n];
        dx += f->v[20].vx - f->v[14].vx;
        dz += f->v[20].vz - f->v[14].vz;
    }
    D_800A3544.vx = dx;
    D_800A3544.vz = dz;
    D_800A354C.vx = 0;
    D_800A354C.vz = 0;
    D_800A34B4.vy = a = 0x400 - func_80028B04(&D_800A3544, &D_800A354C);
    D_800A34B4.vx = 0;
    D_800A34B4.vz = 0;
    switch (idx) {
    case 12:
        D_800A34B4.vy = a + 0x200;
        break;
    case 13:
        D_800A34B4.vy = a + 0x200;
        break;
    case 10:
        D_800A34B4.vy = a + 0x96;
        break;
    case 46:
        D_800A34B4.vy = a + 0x800;
        break;
    }
    func_80023C7C(&D_800A34B4, &D_801FB868);
    n = anim->count;
    while (n--) {
        f = &anim->frames[n];
        anim->frames[n].v[26].vx = 0;
        j = 25;
        do {
            ApplyMatrix(&D_801FB868, &f->v[j], &D_801F74C0);
            f->v[j].vx = (u32)(D_801F74C0.vx * 3) >> 1;
            f->v[j].vy = (u32)(D_801F74C0.vy * 3) >> 1;
            f->v[j].vz = (u32)(D_801F74C0.vz * 3) >> 1;
        } while (j--);
        anim->frames[n].v[26].vy = func_80028B04(&f->v[4], &f->v[8]) + 0x400;
    }
    for (n = 0; n < anim->count; n++) {
        f = &anim->frames[n];
        if (n != 0) {
            prev = &anim->frames[n - 1];
        } else {
            prev = &anim->frames[anim->count - 1];
        }
        d = prev->v[19].vz - f->v[19].vz;
        dx = prev->v[25].vz - f->v[25].vz;
        if (dx < d) {
            d = dx;
        }
        acc += d;
        anim->frames[n].v[26].vz = acc;
    }
}
#endif

typedef struct {
    s16 v[27][4];
} Unk800245B8_Frame;

typedef struct {
    s32 unk0;
    u16 count;
    u8 pad6[0x12];
    Unk800245B8_Frame frames[1];
} Unk800245B8;

void func_800245B8(s16 idx) {
    Unk800245B8 *anim = (Unk800245B8 *)D_800A353C[idx].p;
    Unk800245B8_Frame *f;
    s16 tmp[4];
    s16 n = anim->count;

    while (n--) {
        f = &anim->frames[n];
        func_800241BC(f->v[4], f->v[5], 0x800, tmp);
        func_800241BC(f->v[4], tmp, 0x100, f->v[4]);
        func_800241BC(f->v[5], tmp, 0x400, f->v[5]);
        func_800241BC(f->v[6], f->v[7], 0x800, tmp);
        func_800241BC(f->v[6], tmp, 0x400, f->v[6]);
        func_800241BC(f->v[7], tmp, 0x400, f->v[7]);
        func_800241BC(f->v[8], f->v[9], 0x800, tmp);
        func_800241BC(f->v[8], tmp, 0x100, f->v[8]);
        func_800241BC(f->v[9], tmp, 0x400, f->v[9]);
        func_800241BC(f->v[10], f->v[11], 0x800, tmp);
        func_800241BC(f->v[10], tmp, 0x400, f->v[10]);
        func_800241BC(f->v[11], tmp, 0x400, f->v[11]);
        func_800241BC(f->v[4], f->v[8], 0x800, tmp);
        func_800241BC(f->v[4], tmp, -0x7D0, f->v[4]);
        func_800241BC(f->v[8], tmp, -0x7D0, f->v[8]);
        func_800241BC(f->v[14], f->v[15], -0x200, f->v[14]);
        func_800241BC(f->v[20], f->v[21], -0x200, f->v[20]);
    }
}

typedef struct {
    s32 v[3];
    s16 unkC;
    s16 unkE;
    s16 unk10;
    u16 unk12;
    u16 unk14;
    u16 unk16;
    u16 unk18;
    u16 unk1A;
} Unk800247D4;

extern SVECTOR *D_800A351C;

void func_800247D4(u8 *data) {
    Unk800247D4 *tris = (Unk800247D4 *)data;
    s16 i;
    s32 c, e, f;
    s32 t;

    for (i = 0; tris[i].v[0] != -1; i++) {
        t = tris[i].unk14;
        c = tris[i].unkC;
        e = tris[i].unkE;
        f = tris[i].unk10;
        tris[i].v[0] = (s32)&D_800A351C[tris[i].v[0]];
        tris[i].v[1] = (s32)&D_800A351C[tris[i].v[1]];
        tris[i].v[2] = (s32)&D_800A351C[tris[i].v[2]];
        tris[i].unk12 *= 44;
        tris[i].unkE = e;
        tris[i].unk10 = f;
        tris[i].unk16 = tris[i].unk16;
        tris[i].unk18 = tris[i].unk18;
        tris[i].unk1A = tris[i].unk1A;
        tris[i].unk14 = (u16)t * 44;
        tris[i].unkC = c;
    }
}

extern SVECTOR *D_800A351C;
extern void *D_800A310C;
extern u8 D_801FB888[];
extern u8 D_8007F9A8[];
extern u8 D_8007FB14[];
extern u8 D_8007FC48[];
extern u8 D_8007FDB4[];
extern void *func_80022600(void *);
extern void func_800247D4(u8 *);
extern void func_80024240(s16);
extern void func_800245B8(s16);

void func_800248D4(void) {
    s32 *file;
    s32 n;
    Entry16 *e;
    s16 i;

    D_800A351C = func_80022600(D_801FB888);
    func_800247D4(D_8007F9A8);
    func_800247D4(D_8007FC48);
    func_800247D4(D_8007FB14);
    func_800247D4(D_8007FDB4);
    file = func_8003E414(D_800A33E4, 0);
    n = *file;
    D_800A353C = (Entry16 *)(file + 1);
    while (n--) {
        e = D_800A353C++;
        e->p = (int *)((u8 *)file + (s32)e->p);
    }
    D_800A353C = (Entry16 *)(file + 1);
    D_800A33E4 = func_8003E414(D_800A33E4, 1);
    D_800A310C = func_80022600(D_800A33E4);
    i = *file;
    while (i--) {
        func_80024240(i);
    }
    i = *file;
    while (i--) {
        func_800245B8(i);
    }
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
    s16 unk28;
    s16 unk2A;
    u8 unk2C;
    u8 unk2D;
    u8 pad2E[0x14];
    s16 unk42;
    s16 unk44;
    s16 unk46;
    s16 unk48;
} Obj80024D00;

void func_80024A2C(Obj80024D00 *src, Obj80024D00 *dst) {
    dst->unk0 = src->unk0;
    dst->unk2 = src->unk2;
    dst->unk4 = src->unk4;
    dst->unk6 = src->unk6;
    dst->unk8 = src->unk8;
    dst->unkC = src->unkC;
    dst->unk10 = src->unk10;
    dst->unk14 = src->unk14;
    dst->unk16 = src->unk16;
    dst->unk18 = src->unk18;
    dst->unk1A = src->unk1A;
    dst->unk1C = src->unk1C;
    dst->unk1E = src->unk1E;
    dst->unk20 = src->unk20;
    dst->unk22 = src->unk22;
    dst->unk24 = src->unk24;
    dst->unk26 = src->unk26;
    dst->unk28 = src->unk28;
    dst->unk2A = src->unk2A;
    dst->unk2C = src->unk2C;
    dst->unk2D = src->unk2D;
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    u8 unkA;
    u8 padB;
} Unk800A30B4;

extern Unk800A30B4 *D_800A30B4;

void func_80024B28(Obj80024D00 *obj, s16 idx) {
    obj->unk2D = D_800A30B4[idx].unkA;
    obj->unk20 = D_800A30B4[idx].unk0;
    obj->unk22 = D_800A30B4[idx].unk2;
    obj->unk24 = D_800A30B4[idx].unk4;
    obj->unk26 = D_800A30B4[idx].unk6;
    obj->unk28 = D_800A30B4[idx].unk8;
    obj->unk2A = 3500;
}

extern s16 D_800A324C;

void func_80024BA8(Obj80024D00 *obj) {
    s16 idx;

    idx = func_8001E9DC(D_800A324C);
    obj->unk2D = D_800A30B4[idx].unkA;
    obj->unk24 = D_800A30B4[idx].unk4;
    idx = func_8001E9DC(D_800A324C);
    obj->unk20 = D_800A30B4[idx].unk0;
    idx = func_8001E9DC(D_800A324C);
    obj->unk22 = D_800A30B4[idx].unk2;
    idx = func_8001E9DC(D_800A324C);
    obj->unk26 = D_800A30B4[idx].unk6;
    idx = func_8001E9DC(D_800A324C);
    obj->unk28 = D_800A30B4[idx].unk8;
    obj->unk2A = 3500;
}

void func_80024BA8(Obj80024D00 *obj);

void func_80024D00(Obj80024D00 *obj) {
    obj->unk0 = obj->unk2 = 0;
    obj->unk4 = 0;
    obj->unk6 = 0;
    obj->unk8 = 0;
    obj->unkC = 0;
    obj->unk10 = 0;
    obj->unk14 = 0;
    obj->unk16 = 0;
    obj->unk18 = 0;
    obj->unk1A = 0x1000;
    obj->unk1C = 0;
    obj->unk1E = 0;
    obj->unk2A = 3500;
    obj->unk2C = 100;
    func_80024BA8(obj);
}

int func_80024D64(int i) {
    return (s16)func_8001E9DC(*D_800A353C[(s16)i].p);
}

typedef struct {
    u16 prevId;
    u16 id;
    u8 pad4[2];
    s16 unk6;
    u32 prevTime;
    u32 time;
    u32 unk10;
    u16 unk14;
    u16 unk16;
    u8 pad18[2];
    u16 unk1A;
    u16 unk1C;
    u16 unk1E;
} Anim;

extern Entry16 *D_800A353C;

void func_80024DA8(anim, id, time, arg3, blend)
Anim *anim;
s16 id;
s16 time;
s16 arg3;
s16 blend;
{
    if (anim->unk1E != 0) {
        blend = 0;
        anim->unk1E = 0;
    }
    anim->prevId = anim->id;
    anim->prevTime = anim->time;
    if (time != -1) {
        anim->time = time;
    }
    anim->time = anim->time / D_800A353C[id].p[2] * D_800A353C[id].p[2];
    anim->id = id;
    anim->unk6 = arg3;
    if (blend != 0) {
        anim->unk16 = 1;
        anim->unk1A = 0x1000 / blend;
    } else {
        anim->unk16 = 0;
    }
}

void func_80024EA0(Anim *anim, s16 id, s16 time, s16 arg3, s16 blend) {
    if (anim->id != (u16)id) {
        func_80024DA8(anim, id, time, arg3, blend);
    }
}

s16 func_80024EF0(Anim *anim) {
    s16 ret = 0;
    int *info;
    s32 t;

    if (anim->unk16 == 2) {
        anim->unk10 += anim->unk1A;
        if (anim->unk10 >= 0x1000) {
            anim->unk16 = 0;
        }
    } else {
        info = D_800A353C[anim->id].p;
        t = anim->unk6 + anim->time;
        if (t >= info[0]) {
            anim->time = t - info[0];
        } else if (t < 0) {
            anim->time = t + info[0];
        } else {
            anim->time = t;
        }
        if (anim->unk14 & 1) {
            if (info[2] * 2 + anim->time >= info[0]) {
                anim->unk6 = 0;
                ret = -1;
            }
        }
        if (anim->time >= info[0]) {
            ret = -1;
        }
        anim->time %= info[0];
    }
    return ret;
}

s32 func_80024FFC(s16 a, s16 b) {
    return (a + b - 0x100) >> 5;
}

typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
} Vec32;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad1E;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad26;
} Unk80029944_FT4;

// NON_MATCHING: stack layout (frame 0x178, not 0x1A0), registers and scheduling; same stores and calls
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1", func_8002501C);
#else
typedef struct {
    u16 prevId;
    u16 id;
    u8 pad4[4];
    u32 prevTime;
    u32 time;
    u32 unk10;
    u8 pad14[2];
    u16 unk16;
    s16 unk18;
    u8 pad1A[2];
    u16 unk1C;
    u16 unk1E;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
    s16 unk28;
    u8 pad2A[2];
    u8 unk2C;
    u8 unk2D;
} Unk8002501C_Anim;

typedef struct {
    SVECTOR v[26];
    s16 heading;
    u8 padD2[6];
} Unk8002501C_Frame;

typedef struct {
    u32 period;
    u32 frames;
    u32 frameTime;
    u32 scale;
    u8 pad10[8];
    Unk8002501C_Frame frame[1];
} Unk8002501C_AnimData;

typedef struct {
    SVECTOR *a;
    SVECTOR *b;
    SVECTOR *c;
    s16 width;
    s16 unkE;
    s16 wobble;
    s16 tex;
    s16 tex2;
    s16 unk16;
    s16 unk18;
    s16 type;
} Unk8002501C_Bone;

typedef struct {
    u8 r, g, b, cd;
} Unk8002501C_Col;

typedef struct {
    s16 x, y;
} Unk8002501C_Center;

extern SVECTOR *D_800A351C;
extern SVECTOR D_801FBFC8[];
extern Entry16 *D_800A353C;
extern Unk8002A35C D_800A2A10;
extern SVECTOR D_800A30AC;
extern u8 *D_800A2FAC;
extern Unk8002CE64_Prim *D_800A30A4;
extern s16 D_801C1EF2;
extern u8 D_800A2A6C[];
extern u8 D_800A2A74[];
extern Unk8002501C_Col D_800A2A7C;
extern Vec32 D_801D2058;
extern Vec32 D_800A7FD4;
extern Vec32 D_801C0954;
extern u8 D_8007F9A8[];
extern u8 D_8007FB14[];
extern u8 D_8007FC48[];
extern u8 D_8007FDB4[];
extern void gteMIMefunc(SVECTOR *otp, SVECTOR *dfp, s32 n, s32 p);
extern MATRIX *MulMatrix2(MATRIX *m0, MATRIX *m1);
extern s32 RotTrans(SVECTOR *v, VECTOR *r, s32 *flag);
extern s32 RotTransPers(SVECTOR *v, s32 *sxy, s32 *p, s32 *flag);
extern s32 SquareRoot0(s32 a);
extern void SetPolyFT4(void *p);
extern void SetSemiTrans(void *p, s32 abe);
extern s16 func_80028C78(Vec32 *a, Vec32 *b);

s16 func_8002501C(void *obj, void *model, s16 fade, s32 shadow, Anim *animp) {
    VECTOR a;
    VECTOR b;
    VECTOR c;
    u8 col[4];
    VECTOR unused = {0x1800, 0x1800, 0x1800};
    s16 ys[16];
    Unk8002501C_Col shcol;
    Unk8002501C_Center center;
    SVECTOR *pos = (SVECTOR *)obj;
    SVECTOR *rot = (SVECTOR *)model;
    Unk8002501C_Anim *anim = (Unk8002501C_Anim *)animp;
    Unk8002501C_AnimData *data;
    Unk8002501C_AnimData *prev;
    SVECTOR *pose;
    Unk8002501C_Bone *bone;
    Unk80029944_FT4 *p;
    Unk80029944_FT4 *q;
    Unk80029944_FT4 *sh;
    s32 *z;
    u8 *tex;
    u32 *ot;
    u32 t;
    u32 scale;
    u32 headZ;
    u32 headZ2;
    s32 ax0;
    s32 w;
    s32 w2;
    s32 len;
    s32 t0, t1;
    s32 lo, hi;
    s16 *wob;
    s16 i;
    s16 n;
    s16 frame;
    s16 next;
    s16 ret;
    s16 depth;
    s16 sh0;
    s16 relyaw;
    s16 headTex;
    s16 mirror;
    s16 sn, cs;
    s16 limb;
    s16 c0;
    s16 dx, dy;
    s16 dx2, dy2;
    s16 ex, ey;
    s16 fx, fy;
    s16 ax, ay, bx, by;
    s16 k, m;
    s16 h;

    n = 0;
    headZ2 = 0x200;
    shcol = D_800A2A7C;
    headZ = 0x200;
    sh0 = shadow;
    if (anim->unk1E != 0) {
        return 2;
    }
    z = (s32 *)D_800A351C;
    i = 12;
    do {
        *z++ = 0;
        *z++ = 0;
        *z++ = 0;
        *z++ = 0;
    } while (i--);
    if (anim->id >= 0x2F) {
        return 2;
    }
    data = (Unk8002501C_AnimData *)D_800A353C[anim->id].p;
    t = anim->time % data->period;
    frame = (t / data->frameTime) % data->frames;
    pose = data->frame[frame].v;
    D_800A2EFC = ((t % data->frameTime) * data->scale) >> 12;
    next = (u32)(frame + 1) % data->frames;
    if (anim->unk16 == 1) {
        anim->unk16 = 2;
        anim->unk18 = next;
        anim->unk10 = 0;
    }
    if (anim->unk16 == 2) {
        prev = (Unk8002501C_AnimData *)D_800A353C[anim->prevId].p;
        t = anim->prevTime % prev->period;
        frame = (t / prev->frameTime) % prev->frames;
        D_800A2EFC = ((t % prev->frameTime) * prev->scale) >> 12;
        next = (u32)(frame + 1) % prev->frames;
        z = (s32 *)D_801FBFC8;
        i = 12;
        do {
            *z++ = 0;
            *z++ = 0;
            *z++ = 0;
            *z++ = 0;
        } while (i--);
        gteMIMefunc(D_801FBFC8, prev->frame[frame].v, 0x1A, 0x1000 - D_800A2EFC);
        gteMIMefunc(D_801FBFC8, prev->frame[next].v, 0x1A, D_800A2EFC);
        data = (Unk8002501C_AnimData *)D_800A353C[anim->id].p;
        pose = D_801FBFC8;
        D_800A2EFC = anim->unk10;
        next = ((anim->time % data->period) / data->frameTime) % data->frames;
    }
    gteMIMefunc(D_800A351C, pose, 0x1A, 0x1000 - D_800A2EFC);
    gteMIMefunc(D_800A351C, data->frame[next].v, 0x1A, D_800A2EFC);
    D_800A349C.vx = pos->vx - D_800A3194.vx;
    D_800A349C.vy = pos->vy - D_800A3194.vy;
    D_800A349C.vz = pos->vz - D_800A3194.vz;
    ApplyMatrix(&D_801C0B64, &D_800A349C, &D_801C1EC4);
    D_800A30AC.vx = rot->vx;
    D_800A30AC.vz = rot->vz;
    D_800A30AC.vy = rot->vy + 0x800;
    func_80023660(&D_800A30AC, &D_801FB868);
    MulMatrix2(&D_801C0B64, &D_801FB868);
    SetRotMatrix(&D_801FB868);
    func_80070C9C(&D_801FB868, &D_801C1EC4);
    SetTransMatrix(&D_801FB868);
    RotTrans((SVECTOR *)&D_800A2A10, &a, &D_800A3394);
    if (a.vz < 0x100) {
        return 1;
    }
    if (a.vz > 0x3000) {
        return 6;
    }
    ax0 = a.vx;
    if (ax0 < 0) {
        ax0 = -ax0;
    }
    if ((a.vz * 0x2328) >> 12 < ax0) {
        return 3;
    }
    D_800A326C = (a.vz >> 4) - 8;
    depth = a.vz >> 3;
    if (depth - 30 < 8) {
        return 1;
    }
    RotTransPers((SVECTOR *)&D_800A2A10, (s32 *)&D_800A34B4, &D_800A2EFC, &D_800A3394);
    if (D_800A34B4.vy > 400) {
        return 4;
    }
    if (D_800A34B4.vy < -0x20) {
        return 5;
    }
    if (D_800A34B4.vx < -0x80) {
        return 2;
    }
    if (D_800A34B4.vx > D_800A3334 + 0x80) {
        return 2;
    }
    if (D_800A34B4.vx < 0 || D_800A34B4.vx > D_800A3334) {
        ret = 7;
    } else if (D_800A34B4.vx < 0x20 || D_800A34B4.vx > D_800A3334 - 0x20) {
        ret = 8;
    } else {
        ret = 9;
    }
    D_800A2FAC = D_800A3374;
    D_800A3374 = (u32 *)D_800A3374 + 7;
    ClearOTagR((u32 *)D_800A2FAC, 6);
    p = (Unk80029944_FT4 *)D_800A30A4;
    if (D_800A30EC == 0) {
        if (a.vz >> 3 > D_800A2A22) {
            c0 = 0x100 - ((a.vz >> 3) - D_800A2A22);
            if (c0 > 0x80) {
                c0 = 0x80;
            }
            if (c0 <= 0) {
                return 6;
            }
        } else {
            c0 = 0x80;
        }
        col[0] = c0;
        col[1] = c0;
        col[2] = c0;
    } else {
        if (fade < 0x20) {
            return 6;
        }
        col[0] = (u16)fade >> 5;
        col[1] = (u16)fade >> 5;
        col[2] = (u16)fade >> 5;
    }
    scale = ((a.vz >> 1) + 0x1000000) / a.vz;
    relyaw = rot->vy - D_800A2FC6;
    bone = (Unk8002501C_Bone *)D_8007FC48;
    i = (relyaw + (data->frame[frame].heading + 0x800) + (anim->unk1C + 0x100)) >> 9 & 7;
    center.x = D_800A3334 >> 1;
    mirror = D_800A2A74[i];
    center.x = D_800A2FE4;
    center.y = D_800A33C4 >> 1;
    center.y = D_800A2FF4;
    headTex = D_800A2A6C[i] * 44;
    scale = (scale * D_800A33B4 + 0x80) >> 8;
    sn = D_800854C0[(rot->vy + 0x400) & 0xFFF];
    cs = D_800854C0[(rot->vy + 0x800) & 0xFFF];
    if (anim->unk2D == 2) {
        bone = (Unk8002501C_Bone *)D_8007F9A8;
    }
    if (anim->unk2D == 4) {
        bone = (Unk8002501C_Bone *)D_8007FDB4;
    }
    D_800A326C = 0;
    if (D_801C1EF2 != 0) {
        limb = 200;
    } else {
        limb = anim->unk2C;
    }
    wob = &D_800854C0[(relyaw + 0x400) & 0x7FF];
    for (; bone->a != (SVECTOR *)-1; bone++) {
        switch (bone->type - 1) {
        case 1:
            RotTrans(&D_800A351C[4], &c, &D_800A3394);
            RotTrans(&D_800A351C[8], &a, &D_800A3394);
            dx2 = c.vx - a.vx;
            dy2 = c.vy - a.vy;
            RotTrans(&D_800A351C[0], &a, &D_800A3394);
            RotTrans(&D_800A351C[1], &b, &D_800A3394);
            func_800241BC(&D_800A351C[13].vx, &D_800A351C[12].vx, 0x125C, &D_800A34B4.vx);
            q = p;
            RotTrans(&D_800A34B4, &b, &D_800A3394);
            p++;
            if (b.vz == 0) {
                break;
            }
            a.vx = (D_800A33B4 * b.vx) / b.vz + center.x;
            a.vy = (D_800A33B4 * b.vy) / b.vz + center.y;
            func_800241BC(&D_800A351C[13].vx, &D_800A351C[12].vx, 0x658, &D_800A34B4.vx);
            RotTrans(&D_800A34B4, &b, &D_800A3394);
            if (b.vz == 0) {
                break;
            }
            b.vx = (D_800A33B4 * b.vx) / b.vz + center.x;
            b.vy = (D_800A33B4 * b.vy) / b.vz + center.y;
            func_800241BC(&D_800A351C[13].vx, &D_800A351C[12].vx, 0, &D_800A34B4.vx);
            RotTrans(&D_800A34B4, &c, &D_800A3394);
            if (c.vz == 0) {
                break;
            }
            dx = b.vx - a.vx;
            dy = b.vy - a.vy;
            c.vx = (D_800A33B4 * c.vx) / c.vz + center.x;
            c.vy = (D_800A33B4 * c.vy) / c.vz + center.y;
            len = SquareRoot0(dx * dx + dy * dy);
            if (len == 0) {
                break;
            }
            w = (limb * scale + 0x8000) >> 16;
            if (w < 3) {
                w = 3;
            }
            ex = dx * w / len;
            ey = dy * w / len;
            w2 = (SquareRoot0(dx2 * dx2 + dy2 * dy2) * 0xC00) >> 12;
            if (w2 < 100) {
                w2 = 100;
            }
            if (w2 > 160) {
                w2 = 160;
            }
            w2 = (w2 * scale + 0x8000) >> 16;
            if (w2 < 3) {
                w2 = 3;
            }
            fx = dx * w2 / len;
            fy = dy * w2 / len;
            q->x0 = a.vx - fy;
            q->y0 = fx + a.vy;
            q->x1 = a.vx + fy;
            q->y1 = a.vy - fx;
            q->x2 = p->x0 = b.vx - ey;
            q->y2 = p->y0 = b.vy + ex;
            q->x3 = p->x1 = b.vx + ey;
            q->y3 = p->y1 = b.vy - ex;
            k = (ey * 0xDAC0) >> 16;
            p->x2 = c.vx - k;
            m = (ex * 0x36B) >> 10;
            p->y2 = m + c.vy;
            p->x3 = c.vx + k;
            p->y3 = c.vy - m;
            tex = (u8 *)D_800A3154 + anim->unk22;
            *(u32 *)&q->u0 = *(u32 *)tex;
            *(u32 *)&q->u1 = *(u32 *)(tex + 0x14);
            *(u16 *)&q->u2 = *(u16 *)(tex + 8);
            *(u16 *)&q->u3 = *(u16 *)(tex + 0xC);
            tex = (u8 *)D_800A3154 + anim->unk24;
            *(u32 *)&p->u0 = *(u32 *)(tex + 0x58);
            *(u32 *)&p->u1 = *(u32 *)(tex + 0x6C);
            *(u16 *)&p->u2 = *(u16 *)(tex + 0x60);
            *(u16 *)&p->u3 = *(u16 *)(tex + 0x64);
            *(u32 *)&q->r0 = *(u32 *)col;
            SetPolyFT4(q);
            *(u32 *)&p->r0 = *(u32 *)col;
            SetPolyFT4(p);
            AddPrim(D_800A2FAC + 8, p);
            p++;
            relyaw &= 0xFFF;
            if (relyaw > 0x1A8 && relyaw < 0xE58) {
                if (anim->unk28 != 0) {
                    lo = relyaw - 0x258;
                    hi = relyaw + 0x258;
                    if (lo < 0x400) {
                        lo = 0x400;
                    }
                    t0 = (((D_800854C0[lo & 0xFFF] >> 1) * 0x7D) >> 8) + 0x800;
                    if (hi > 0xC00) {
                        hi = 0xC00;
                    }
                    t1 = (((D_800854C0[hi & 0xFFF] >> 1) * 0x7D) >> 8) + 0x800;
                    p->x0 = func_800296F8(q->x0, q->x1, t0);
                    p->y0 = func_800296F8(q->y0, q->y1, t0);
                    p->x1 = func_800296F8(q->x0, q->x1, t1);
                    p->y1 = func_800296F8(q->y0, q->y1, t1);
                    p->x2 = func_800296F8(q->x2, q->x3, t0);
                    p->y2 = func_800296F8(q->y2, q->y3, t0);
                    p->x3 = func_800296F8(q->x2, q->x3, t1);
                    p->y3 = func_800296F8(q->y2, q->y3, t1);
                    tex = (u8 *)D_800A3154 + anim->unk28;
                    *(u32 *)&p->u0 = *(u32 *)tex;
                    *(u32 *)&p->u1 = *(u32 *)(tex + 0x14);
                    *(u16 *)&p->u2 = *(u16 *)(tex + 8);
                    *(u16 *)&p->u3 = *(u16 *)(tex + 0xC);
                    *(u32 *)&p->r0 = *(u32 *)col;
                    SetPolyFT4(p);
                    AddPrim(D_800A2FAC + 8, p);
                    p++;
                }
            }
            AddPrim(D_800A2FAC + 8, q);
            break;
        case 4:
            RotTrans(bone->a, &a, &D_800A3394);
            RotTrans(bone->b, &b, &D_800A3394);
            dx = b.vx - a.vx;
            dy = b.vy - a.vy;
            len = SquareRoot0(dx * dx + dy * dy);
            if (len == 0) {
                break;
            }
            w = ((bone->width + ((*wob * bone->wobble) >> 12)) * scale + 0x8000) >> 16;
            if (w < 3) {
                w = 3;
            }
            if (a.vz == 0) {
                break;
            }
            ax = (D_800A33B4 * a.vx) / a.vz + center.x;
            ay = (D_800A33B4 * a.vy) / a.vz + center.y;
            if (b.vz == 0) {
                break;
            }
            ex = dx * w / len;
            ey = dy * w / len;
            bx = (D_800A33B4 * b.vx) / b.vz + center.x;
            by = (D_800A33B4 * b.vy) / b.vz + center.y;
            p->y0 = ay + ex;
            p->y1 = ay - ex;
            p->y3 = by - ex;
            p->y2 = by + ex;
            p->x0 = ax - ey;
            p->x1 = ax + ey;
            p->x3 = bx + ey;
            p->x2 = bx - ey;
            tex = (u8 *)D_800A3154 + bone->tex + anim->unk24;
            *(u32 *)&p->u0 = *(u32 *)tex;
            *(u32 *)&p->u1 = *(u32 *)(tex + 0x14);
            *(u16 *)&p->u2 = *(u16 *)(tex + 8);
            *(u16 *)&p->u3 = *(u16 *)(tex + 0xC);
            setlen(p, 9);
            *(u32 *)&p->r0 = *(u32 *)col;
            setcode(p, 0x2C);
            ot = (u32 *)D_800A2FAC + D_800A326C;
            addPrim(ot, p);
            p++;
            break;
        case 5:
            RotTrans(bone->a, &a, &D_800A3394);
            RotTrans(bone->b, &b, &D_800A3394);
            dx = b.vx - a.vx;
            dy = b.vy - a.vy;
            len = SquareRoot0(dx * dx + dy * dy);
            if (len == 0) {
                break;
            }
            w = ((bone->width + ((*wob * bone->wobble) >> 12)) * scale + 0x8000) >> 16;
            if (w < 3) {
                w = 3;
            }
            if (a.vz == 0) {
                break;
            }
            ax = (D_800A33B4 * a.vx) / a.vz + center.x;
            ay = (D_800A33B4 * a.vy) / a.vz + center.y;
            if (b.vz == 0) {
                break;
            }
            ex = dx * w / len;
            ey = dy * w / len;
            bx = (D_800A33B4 * b.vx) / b.vz + center.x;
            by = (D_800A33B4 * b.vy) / b.vz + center.y;
            p->y0 = ay + ex;
            p->y1 = ay - ex;
            k = (ex * 0x1CB) >> 9;
            p->y3 = by - k;
            p->y2 = by + k;
            p->x0 = ax - ey;
            p->x1 = ax + ey;
            m = (ey * 0x1CB) >> 9;
            p->x3 = bx + m;
            p->x2 = bx - m;
            tex = (u8 *)D_800A3154 + bone->tex + anim->unk24;
            *(u32 *)&p->u0 = *(u32 *)tex;
            *(u32 *)&p->u1 = *(u32 *)(tex + 0x14);
            *(u16 *)&p->u2 = *(u16 *)(tex + 8);
            *(u16 *)&p->u3 = *(u16 *)(tex + 0xC);
            *(u32 *)&p->r0 = *(u32 *)col;
            SetPolyFT4(p);
            D_800A326C = b.vz;
            if ((u32)b.vz < headZ) {
                D_800A326C = 3;
            } else {
                D_800A326C = 4;
            }
            AddPrim((u32 *)D_800A2FAC + D_800A326C, p);
            p++;
            break;
        case 12:
            RotTrans(bone->a, (VECTOR *)&D_801D2058, &D_800A3394);
            RotTrans(bone->b, (VECTOR *)&D_800A7FD4, &D_800A3394);
            dx = D_800A7FD4.vx - D_801D2058.vx;
            dy = D_800A7FD4.vy - D_801D2058.vy;
            len = SquareRoot0(dx * dx + dy * dy);
            if (len == 0) {
                break;
            }
            w = ((bone->width + ((*wob * bone->wobble) >> 12)) * scale + 0x8000) >> 16;
            if (w < 2) {
                w = 2;
            }
            if (D_801D2058.vz == 0) {
                break;
            }
            ax = (D_800A33B4 * D_801D2058.vx) / D_801D2058.vz + center.x;
            ay = (D_800A33B4 * D_801D2058.vy) / D_801D2058.vz + center.y;
            if (D_800A7FD4.vz == 0) {
                break;
            }
            ex = dx * w / len;
            ey = dy * w / len;
            RotTransPers(bone->b, (s32 *)&D_800A34B4, &D_800A3394, &D_800A2EFC);
            p->x0 = ax + (ey - ex);
            p->y0 = ay - ex - ey;
            p->x1 = ax + (-ey - ex);
            p->y1 = ay + ex - ey;
            p->x2 = D_800A34B4.vx + (ey + ex);
            p->y2 = ey + (D_800A34B4.vy - ex);
            p->x3 = D_800A34B4.vx + (-ey + ex);
            p->y3 = ey + (ex + D_800A34B4.vy);
            tex = (u8 *)D_800A3154 + bone->tex + anim->unk22;
            *(u32 *)&p->u0 = *(u32 *)tex;
            *(u32 *)&p->u1 = *(u32 *)(tex + 0x14);
            *(u16 *)&p->u2 = *(u16 *)(tex + 8);
            *(u16 *)&p->u3 = *(u16 *)(tex + 0xC);
            *(u32 *)&p->r0 = *(u32 *)col;
            SetPolyFT4(p);
            if (D_801D2058.vz < D_800A7FD4.vz) {
                D_800A326C = D_800A7FD4.vz;
            } else {
                D_800A326C = D_801D2058.vz;
            }
            if ((u32)D_800A326C >= headZ2) {
                D_800A326C = 5;
            } else {
                D_800A326C = 1;
            }
            AddPrim((u32 *)D_800A2FAC + D_800A326C, p);
            p++;
            break;
        case 13:
            RotTrans(bone->a, (VECTOR *)&D_801D2058, &D_800A3394);
            RotTrans(bone->b, (VECTOR *)&D_801C0954, &D_800A3394);
            dx = D_801C0954.vx - D_801D2058.vx;
            dy = D_801C0954.vy - D_801D2058.vy;
            len = SquareRoot0(dx * dx + dy * dy);
            if (len == 0) {
                break;
            }
            w = ((bone->width + ((*wob * bone->wobble) >> 12)) * scale + 0x8000) >> 16;
            if (w < 2) {
                w = 2;
            }
            if (D_801D2058.vz == 0) {
                break;
            }
            ax = (D_800A33B4 * D_801D2058.vx) / D_801D2058.vz + center.x;
            ay = (D_800A33B4 * D_801D2058.vy) / D_801D2058.vz + center.y;
            if (D_801C0954.vz == 0) {
                break;
            }
            ex = dx * w / len;
            ey = dy * w / len;
            RotTransPers(bone->b, (s32 *)&D_800A34B4, &D_800A3394, &D_800A2EFC);
            p->x0 = ax + (ey - ex);
            p->y0 = ay - ex - ey;
            p->x1 = ax + (-ey - ex);
            p->y1 = ay + ex - ey;
            p->x2 = D_800A34B4.vx + (ey + ex);
            p->y2 = ey + (D_800A34B4.vy - ex);
            p->x3 = D_800A34B4.vx + (-ey + ex);
            p->y3 = ey + (ex + D_800A34B4.vy);
            tex = (u8 *)D_800A3154 + bone->tex + anim->unk22;
            *(u32 *)&p->u0 = *(u32 *)tex;
            *(u32 *)&p->u1 = *(u32 *)(tex + 0x14);
            *(u16 *)&p->u2 = *(u16 *)(tex + 8);
            *(u16 *)&p->u3 = *(u16 *)(tex + 0xC);
            *(u32 *)&p->r0 = *(u32 *)col;
            SetPolyFT4(p);
            if (D_801D2058.vz < D_801C0954.vz) {
                D_800A326C = D_801C0954.vz;
            } else {
                D_800A326C = D_801D2058.vz;
            }
            if ((u32)D_800A326C >= headZ2) {
                D_800A326C = 5;
            } else {
                D_800A326C = 1;
            }
            AddPrim((u32 *)D_800A2FAC + D_800A326C, p);
            p++;
            break;
        case 2:
            RotTrans(bone->a, &a, &D_800A3394);
            RotTrans(bone->b, &b, &D_800A3394);
            dx = b.vx - a.vx;
            dy = b.vy - a.vy;
            len = SquareRoot0(dx * dx + dy * dy);
            if (len == 0) {
                break;
            }
            w = (bone->width * scale + 0x8000) >> 16;
            if (w < 2) {
                w = 2;
            }
            if (a.vz == 0) {
                break;
            }
            ax = (D_800A33B4 * a.vx) / a.vz + center.x;
            ay = (D_800A33B4 * a.vy) / a.vz + center.y;
            if (b.vz == 0) {
                break;
            }
            ex = dx * w / len;
            ey = dy * w / len;
            k = (ex * 3) >> 2;
            bx = (D_800A33B4 * b.vx) / b.vz + center.x + k;
            p->x0 = ax - ey - ex;
            p->y0 = ay + ex - ey;
            p->x1 = ey + (ax - ex);
            p->y1 = ay - ey - ex;
            m = (ey * 3) >> 2;
            p->x3 = m + bx;
            by = (D_800A33B4 * b.vy) / b.vz + center.y + m;
            p->y3 = by - k;
            p->x2 = bx - m;
            p->y2 = k + by;
            tex = (u8 *)D_800A3154 + anim->unk26;
            *(u32 *)&p->u0 = *(u32 *)tex;
            *(u32 *)&p->u1 = *(u32 *)(tex + 0x14);
            *(u16 *)&p->u2 = *(u16 *)(tex + 8);
            *(u16 *)&p->u3 = *(u16 *)(tex + 0xC);
            *(u32 *)&p->r0 = *(u32 *)col;
            SetPolyFT4(p);
            AddPrim((u32 *)D_800A2FAC + D_800A326C, p);
            p++;
            break;
        case 0:
            RotTrans(bone->a, &a, &D_800A3394);
            RotTrans(bone->b, &b, &D_800A3394);
            a.vz = a.vy;
            b.vz = b.vy;
            h = (func_80028C78((Vec32 *)&a, (Vec32 *)&b) & 0xFFF) + 0x200;
            func_800241BC(&D_800A351C[14].vx, &D_800A351C[20].vx, 0x800, &D_800A34B4.vx);
            RotTrans(&D_800A34B4, &b, &D_800A3394);
            headZ = b.vz;
            func_800241BC(&D_800A351C[13].vx, &D_800A351C[12].vx, 0x1130, &D_800A34B4.vx);
            RotTrans(&D_800A34B4, &b, &D_800A3394);
            headZ2 = b.vz + 0x20;
            if (b.vz == 0) {
                break;
            }
            {
                s16 s = D_800854C0[h & 0xFFF];
                s16 cc = D_800854C0[(h + 0x400) & 0xFFF];
                s16 r = (scale * 0x6E) >> 16;

                bx = (D_800A33B4 * b.vx) / b.vz + center.x - (((s - cc) * r) >> 13);
                by = (D_800A33B4 * b.vy) / b.vz + center.y + (((s + cc) * r) >> 13);
                k = (s * r) >> 12;
                p->x1 = bx - k;
                p->x2 = bx + k;
                p->y3 = by - k;
                p->y0 = by + k;
                m = (cc * r) >> 12;
                p->y1 = by + m;
                p->y2 = by - m;
                p->x3 = bx - m;
                p->x0 = bx + m;
            }
            tex = (u8 *)D_800A3154 + headTex + anim->unk20;
            *(u32 *)&p->u0 = *(u32 *)tex;
            *(u32 *)&p->u1 = *(u32 *)(tex + 0x14);
            *(u16 *)&p->u2 = *(u16 *)(tex + 8);
            *(u16 *)&p->u3 = *(u16 *)(tex + 0xC);
            *(u32 *)&p->r0 = *(u32 *)col;
            SetPolyFT4(p);
            if (mirror != 0) {
                p->u0 ^= 0x1F;
                p->u1 ^= 0x1F;
                p->u2 ^= 0x1F;
                p->u3 ^= 0x1F;
            }
            AddPrim(D_800A2FAC + 4, p);
            p++;
            break;
        case 6:
            RotTrans(bone->a, &a, &D_800A3394);
            RotTrans(bone->b, &b, &D_800A3394);
            dx = b.vx - a.vx;
            dy = b.vy - a.vy;
            len = SquareRoot0(dx * dx + dy * dy);
            if (len == 0) {
                break;
            }
            w = ((bone->width + ((*wob * bone->wobble) >> 12)) * scale + 0x8000) >> 16;
            if (w < 2) {
                w = 2;
            }
            if (a.vz == 0) {
                break;
            }
            ax = (D_800A33B4 * a.vx) / a.vz + center.x;
            ay = (D_800A33B4 * a.vy) / a.vz + center.y;
            if (b.vz == 0) {
                break;
            }
            ex = dx * w / len;
            ey = dy * w / len;
            bx = center.x + (D_800A33B4 * b.vx) / b.vz;
            by = center.y + (D_800A33B4 * b.vy) / b.vz;
            p->x0 = ax + (ey - ex);
            p->y0 = ay - ex - ey;
            p->x1 = ax + (-ey - ex);
            p->y1 = ay + ex - ey;
            if (p->y0 < p->y1) {
                ys[n++] = p->y0;
            } else {
                ys[n++] = p->y1;
            }
            k = (ex * 0x177) >> 9;
            m = (ey * 0x177) >> 9;
            p->x2 = bx + (m + k);
            p->y2 = m + (by - k);
            p->x3 = bx + (k - m);
            p->y3 = m + (by + k);
            tex = (u8 *)D_800A3154 + bone->tex + anim->unk22;
            *(u32 *)&p->u0 = *(u32 *)tex;
            *(u32 *)&p->u1 = *(u32 *)(tex + 0x14);
            *(u16 *)&p->u2 = *(u16 *)(tex + 8);
            *(u16 *)&p->u3 = *(u16 *)(tex + 0xC);
            *(u32 *)&p->r0 = *(u32 *)col;
            SetPolyFT4(p);
            D_800A326C = func_80024FFC(a.vz, b.vz);
            if (a.vz < b.vz) {
                D_800A326C = b.vz;
            } else {
                D_800A326C = a.vz;
            }
            if ((u32)D_800A326C >= headZ2) {
                D_800A326C = 5;
            } else {
                D_800A326C = 1;
            }
            AddPrim((u32 *)D_800A2FAC + D_800A326C, p);
            p++;
            break;
        case 9:
            RotTrans(bone->a, &a, &D_800A3394);
            RotTrans(bone->b, &b, &D_800A3394);
            dx = b.vx - a.vx;
            dy = b.vy - a.vy;
            len = SquareRoot0(dx * dx + dy * dy);
            if (len == 0) {
                break;
            }
            w = ((bone->width + ((*wob * bone->wobble) >> 12)) * scale + 0x8000) >> 16;
            if (w < 3) {
                w = 3;
            }
            if (a.vz == 0) {
                break;
            }
            ax = (D_800A33B4 * a.vx) / a.vz + center.x;
            ay = (D_800A33B4 * a.vy) / a.vz + center.y;
            if (b.vz == 0) {
                break;
            }
            ex = dx * w / len;
            ey = dy * w / len;
            bx = (D_800A33B4 * b.vx) / b.vz + center.x;
            by = (D_800A33B4 * b.vy) / b.vz + center.y;
            p->y0 = ay + ex;
            p->y1 = ay - ex;
            k = (ex * 0x465) >> 9;
            p->y3 = by - k;
            p->y2 = by + k;
            p->x0 = ax - ey;
            p->x1 = ax + ey;
            m = (ey * 0x465) >> 9;
            p->x3 = bx + m;
            p->x2 = bx - m;
            tex = (u8 *)D_800A3154 + bone->tex + anim->unk24;
            *(u32 *)&p->u0 = *(u32 *)tex;
            *(u32 *)&p->u1 = *(u32 *)(tex + 0x14);
            *(u16 *)&p->u2 = *(u16 *)(tex + 8);
            *(u16 *)&p->u3 = *(u16 *)(tex + 0xC);
            *(u32 *)&p->r0 = *(u32 *)col;
            SetPolyFT4(p);
            D_800A326C = a.vz;
            if ((u32)a.vz < headZ) {
                D_800A326C = 3;
            } else {
                D_800A326C = 4;
            }
            AddPrim((u32 *)D_800A2FAC + D_800A326C, p);
            p++;
            break;
        case 10:
            RotTrans(bone->a, &a, &D_800A3394);
            RotTrans(bone->b, &b, &D_800A3394);
            dx = b.vx - a.vx;
            dy = b.vy - a.vy;
            len = SquareRoot0(dx * dx + dy * dy);
            if (len == 0) {
                break;
            }
            w = ((bone->width + ((*wob * bone->wobble) >> 12)) * scale + 0x8000) >> 16;
            if (w < 3) {
                w = 3;
            }
            if (a.vz == 0) {
                break;
            }
            ax = (D_800A33B4 * a.vx) / a.vz + center.x;
            ay = (D_800A33B4 * a.vy) / a.vz + center.y;
            if (b.vz == 0) {
                break;
            }
            ex = dx * w / len;
            ey = dy * w / len;
            bx = (D_800A33B4 * b.vx) / b.vz + center.x;
            by = (D_800A33B4 * b.vy) / b.vz + center.y;
            p->y0 = ay + ex;
            p->y1 = ay - ex;
            k = (ex * 0x177) >> 8;
            p->y3 = by - k;
            p->y2 = by + k;
            p->x0 = ax - ey;
            p->x1 = ax + ey;
            m = (ey * 0x177) >> 8;
            p->x3 = bx + m;
            p->x2 = bx - m;
            tex = (u8 *)D_800A3154 + anim->unk24;
            *(u32 *)&p->u0 = *(u32 *)(tex + 0x2C);
            *(u32 *)&p->u1 = *(u32 *)(tex + 0x40);
            *(u16 *)&p->u2 = *(u16 *)(tex + 0x34);
            *(u16 *)&p->u3 = *(u16 *)(tex + 0x38);
            *(u32 *)&p->r0 = *(u32 *)col;
            SetPolyFT4(p);
            D_800A326C = a.vz;
            if ((u32)a.vz < headZ) {
                D_800A326C = 3;
            } else {
                D_800A326C = 4;
            }
            AddPrim((u32 *)D_800A2FAC + D_800A326C, p);
            p++;
            break;
        }
    }
    if (sh0 != 0) {
        for (bone = (Unk8002501C_Bone *)D_8007FB14; bone->a != (SVECTOR *)-1; bone++) {
            h = sh0 + bone->a->vy;
            D_800A34B4.vx = bone->a->vx + ((h * sn) >> 12);
            sh = D_800A3374;
            D_800A34B4.vy = -sh0;
            D_800A34B4.vz = bone->a->vz + ((h * cs) >> 12);
            RotTrans(&D_800A34B4, &a, &D_800A3394);
            h = sh0 + bone->b->vy;
            D_800A34B4.vx = bone->b->vx + ((h * sn) >> 12);
            D_800A34B4.vz = bone->b->vz + ((h * cs) >> 12);
            RotTrans(&D_800A34B4, &b, &D_800A3394);
            dx = b.vx - a.vx;
            dy = b.vy - a.vy;
            len = SquareRoot0(dx * dx + dy * dy);
            if (len == 0) {
                break;
            }
            w = (bone->width * scale + 0x80) >> 16;
            if (a.vz == 0) {
                break;
            }
            ax = (D_800A33B4 * a.vx) / a.vz + center.x;
            ay = (D_800A33B4 * a.vy) / a.vz + center.y;
            if (b.vz == 0) {
                break;
            }
            ex = dx * w / len;
            ey = dy * w / len;
            bx = (D_800A33B4 * b.vx) / b.vz + center.x;
            by = (D_800A33B4 * b.vy) / b.vz + center.y;
            sh->x0 = ax + (ey - ex);
            sh->y0 = ay - ex - ey;
            sh->x1 = ax + (-ey - ex);
            sh->y1 = ay + ex - ey;
            sh->x2 = bx + (ey + ex);
            sh->y2 = ey + (by - ex);
            sh->x3 = bx + (-ey + ex);
            sh->y3 = ey + (by + ex);
            tex = (u8 *)D_800A3154;
            *(u32 *)&sh->u0 = *(u32 *)(tex + 0xC08);
            *(u32 *)&sh->u1 = *(u32 *)(tex + 0xC18);
            *(u16 *)&sh->u2 = *(u16 *)(tex + 0xC10);
            *(u16 *)&sh->u3 = *(u16 *)(tex + 0xC14);
            *(u32 *)&sh->r0 = *(u32 *)&shcol;
            SetPolyFT4(sh);
            SetSemiTrans(sh, 1);
            a.vz = (a.vz >> 3) - 20;
            if (a.vz > 8) {
                ot = D_800A32E4 + a.vz;
                if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                    AddPrim(ot, sh);
                    sh++;
                }
            }
            D_800A3374 = sh;
        }
    }
    D_800A30A4 = (Unk8002CE64_Prim *)p;
    D_800A326C = depth - 30;
    return ret;
}
#endif

#ifndef NON_MATCHING
INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", jtbl_8007A86C);
#endif

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2A6C);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2A74);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2A7C);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2A80);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2A88);

extern s32 SquareRoot0(s32 a);
extern s16 D_800874C0[];

s32 func_80028B04(Unk8002A35C *a, Unk8002A35C *b) {
    s32 dx = a->x - b->x;
    s32 adx = ABS(dx);
    s32 dz = a->z - b->z;
    s32 adz = ABS(dz);
    s32 dist;
    s32 s;
    s32 c;
    s32 ang;

    dist = (SquareRoot0((adx * adx + adz * adz) >> 4) + 2) << 2;
    if (dist < 2) {
        return -1;
    }
    s = (adx << 10) / dist;
    c = (adz << 10) / dist;
    if (c >= 0x400) {
        c = 0x3FF;
    }
    if (s >= 0x2D5) {
        ang = 0x400 - D_800874C0[c];
    } else {
        ang = D_800874C0[s];
    }
    if (dz < 0) {
        ang = 0x800 - ang;
    }
    if (dx < 0) {
        ang = 0x1000 - ang;
    }
    return (s16)(0x1000 - ang);
}

s16 func_80028C78(Vec32 *a, Vec32 *b) {
    s32 dx = a->vx - b->vx;
    s32 adx = ABS(dx);
    s32 dz = a->vz - b->vz;
    s32 adz = ABS(dz);
    s32 dist;
    s32 s;
    s32 c;
    s32 ang;

    if (adx > 0x8000 || adz > 0x8000) {
        adx >>= 8;
        adz >>= 8;
    }
    dist = (SquareRoot0((adx * adx + adz * adz) >> 4) + 2) << 2;
    if (dist < 2) {
        return -1;
    }
    s = (adx << 10) / dist;
    c = (adz << 10) / dist;
    if (s >= 0x400) {
        s = 0x3FF;
    }
    if (c >= 0x400) {
        c = 0x3FF;
    }
    if (s >= 0x2D5) {
        ang = 0x400 - D_800874C0[c];
    } else {
        ang = D_800874C0[s];
    }
    if (dz < 0) {
        ang = 0x800 - ang;
    }
    if (dx < 0) {
        ang = 0x1000 - ang;
    }
    return (s16)(0x1000 - ang);
}

s32 func_8002A35C(Unk8002A35C *a, Unk8002A35C *b);
s32 func_80028B04(Unk8002A35C *a, Unk8002A35C *b);
extern Unk8002A35C D_800A2A10;

void func_80028E14(Unk8002A35C *from, Unk8002A35C *to, Unk8002A35C *out) {
    Unk8002A35C d;

    out->y = -func_80028B04(from, to);
    d.z = func_8002A35C(from, to);
    d.x = to->y - from->y;
    out->x = func_80028B04(&D_800A2A10, &d) - 0x800;
    out->z = 0;
}

extern s32 SquareRoot0(s32 a);

s32 func_80028E94(Vec32 *a, Vec32 *b) {
    s32 dx = a->vx - b->vx;
    s32 dz;
    s32 sum;

    dx = (dx < 0) ? -dx : dx;
    sum = dx * dx;
    dz = a->vz - b->vz;
    dz = (dz < 0) ? -dz : dz;
    return SquareRoot0(sum + dz * dz);
}

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} Vec16;

extern s16 func_80028C78(Vec32 *from, Vec32 *to);
extern Vec32 D_8007C3BC;

void func_80028F00(Vec32 *from, Vec32 *to, Vec16 *angle) {
    Vec32 d;

    angle->vy = -func_80028C78(from, to);
    d.vz = func_80028E94(from, to);
    d.vx = to->vy - from->vy;
    angle->vx = func_80028C78(&D_8007C3BC, &d) - 0x800;
    angle->vz = 0;
}

extern s32 RotNclip4(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, SVECTOR *v3, s32 *sxy0, s32 *sxy1, s32 *sxy2, s32 *sxy3, s32 *p, s32 *otz, s32 *flag);
extern s32 RotNclip3(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, s32 *sxy0, s32 *sxy1, s32 *sxy2, s32 *p, s32 *otz, s32 *flag);
extern s32 RotTransPers4(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, SVECTOR *v3, s32 *sxy0, s32 *sxy1, s32 *sxy2, s32 *sxy3, s32 *p, s32 *flag);
extern s32 RotTransPers3(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, s32 *sxy0, s32 *sxy1, s32 *sxy2, s32 *p, s32 *flag);
extern s32 func_800292FC(void);
extern s32 func_800293A4(void);
extern s32 D_800A2EFC;
extern s32 D_800A326C;
extern s32 D_800A3394;
extern void *D_800A3154;
extern void AddPrim(void *ot, void *p);

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
    u16 uv0;
    u16 clut;
    s32 xy1;
    u32 uv1;
    s32 xy2;
    u16 uv2;
    u16 pad;
} Unk8002DB90_Prim;

typedef struct {
    SVECTOR *v[4];
    u16 tex;
    u8 unk12;
    s8 clut;
} Unk8002DB90_Face;

extern Unk8002CE64_Prim *D_800A31C4;

void func_80028F80(Unk8002DB90_Face *f) {
    Unk8002CE64_Prim *prim = D_800A3374;
    u16 *tex;
    u32 *ot;

    D_800A326C = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &D_800A2EFC, &D_800A3394);
    D_800A326C = func_800293A4();
    if (D_800A326C < 0x9FF) {
        tex = (u16 *)((u8 *)D_800A3154 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 10);
        prim->uv2 = tex[4];
        prim->uv3 = tex[6];
        prim->clut = tex[f->clut + 14];
        setlen(prim, 9);
        setcode(prim, 0x2F);
        ot = D_800A32E4 + D_800A326C;
        if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
            AddPrim(ot, prim);
        }
        prim++;
        D_800A3374 = prim;
    }
}

extern MATRIX D_801FB868;
extern MATRIX *MulMatrix2(MATRIX *m0, MATRIX *m1);
extern Vec32 D_801C0954;
extern Vec32 D_801D2058;
extern Vec32 D_800A7FD4;
extern s32 D_801D70F0[];
extern s32 D_801D723C[];

extern void (*D_8007FF9C[])(Unk80032344_Face *f);

s16 func_800290D4(s16 idx, s16 mode) {
    SVECTOR unused;
    SVECTOR rot;
    s16 models[7] = { 0, 0x43, 0x47, 0x46, 0x49, 0x48, 0x45 };
    Unk80032344_Face *f;

    if (idx <= 0) {
        return 0;
    }
    switch (idx) {
    case 1:
    case 3:
        func_80028F00(&D_801C0954, &D_801D2058, (Vec16 *)&rot);
        break;
    case 2:
    case 4:
    case 5:
    case 6:
        func_80028F00(&D_800A7FD4, &D_801C0954, (Vec16 *)&rot);
        break;
    }
    rot.vy += D_800A2FC4.vy;
    func_80023660(&rot, &D_801FB868);
    MulMatrix2(&D_801C0B64, &D_801FB868);
    SetRotMatrix(&D_801FB868);
    func_80070C9C(&D_801FB868, (VECTOR *)&D_801C0954);
    SetTransMatrix(&D_801FB868);
    f = (Unk80032344_Face *)(D_801D70F0[models[idx]] + 8);
    do {
        D_8007FF9C[f->flags & 0x1F](f);
    } while (!((f++)->flags & 0x80));
    if (mode != 0) {
        f = (Unk80032344_Face *)(D_801D723C[idx] + 8);
        mode = 0;
        do {
            func_80028F80((Unk8002DB90_Face *)f);
        } while (!((f++)->flags & 0x80));
    }
    return mode;
}

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007A8CC);

// HANDWRITTEN: the original is assembly (src/dh1/asm/func_800292FC.s); the C is for the port
#ifndef NON_MATCHING
INCLUDE_ASM("src/dh1/asm", func_800292FC);
#else
s32 func_800292FC(void) {
    s32 z, z1, z2;

    gte_read_sz1(z);
    gte_read_sz2(z1);
    gte_read_sz3(z2);
    if (z < z1) {
        z = z1;
    }
    if (z < z2) {
        z = z2;
    }
    return z >> 3;
}
#endif

// HANDWRITTEN: the original is assembly (src/dh1/asm/func_80029334.s); the C is for the port
#ifndef NON_MATCHING
INCLUDE_ASM("src/dh1/asm", func_80029334);
#else
s32 func_80029334(void) {
    s32 z, z1, z2;

    gte_read_sz1(z);
    gte_read_sz2(z1);
    gte_read_sz3(z2);
    if (z1 < z) {
        z = z1;
    }
    if (z2 < z) {
        z = z2;
    }
    return z >> 3;
}
#endif

// HANDWRITTEN: the original is assembly (src/dh1/asm/func_8002936C.s); the C is for the port
#ifndef NON_MATCHING
INCLUDE_ASM("src/dh1/asm", func_8002936C);
#else
s32 func_8002936C(void) {
    s32 z, z1, z2;

    gte_read_sz1(z);
    gte_read_sz2(z1);
    gte_read_sz3(z2);
    if (z < z1) {
        z = z1;
    }
    if (z < z2) {
        z = z2;
    }
    return z >> 2;
}
#endif

// HANDWRITTEN: the original is assembly (src/dh1/asm/func_800293A4.s); the C is for the port
#ifndef NON_MATCHING
INCLUDE_ASM("src/dh1/asm", func_800293A4);
#else
s32 func_800293A4(void) {
    s32 z, z1, z2, z3;

    gte_read_sz0(z);
    gte_read_sz1(z1);
    gte_read_sz2(z2);
    gte_read_sz3(z3);
    if (z < z1) {
        z = z1;
    }
    if (z < z2) {
        z = z2;
    }
    if (z < z3) {
        z = z3;
    }
    return z >> 3;
}
#endif

// HANDWRITTEN: the original is assembly (src/dh1/asm/func_800293F0.s); the C is for the port
#ifndef NON_MATCHING
INCLUDE_ASM("src/dh1/asm", func_800293F0);
#else
s16 func_800293F0(void) {
    s32 z, z1, z2, z3;

    gte_read_sz0(z);
    gte_read_sz1(z1);
    gte_read_sz2(z2);
    gte_read_sz3(z3);
    if (z1 < z) {
        z = z1;
    }
    if (z2 < z) {
        z = z2;
    }
    if (z3 < z) {
        z = z3;
    }
    return z >> 3;
}
#endif

// HANDWRITTEN: the original is assembly (src/dh1/asm/func_8002943C.s); the C is for the port
#ifndef NON_MATCHING
INCLUDE_ASM("src/dh1/asm", func_8002943C);
#else
s32 func_8002943C(void) {
    s32 z, z1, z2, z3;

    gte_read_sz0(z);
    gte_read_sz1(z1);
    gte_read_sz2(z2);
    gte_read_sz3(z3);
    if (z < z1) {
        z = z1;
    }
    if (z < z2) {
        z = z2;
    }
    if (z < z3) {
        z = z3;
    }
    return z >> 2;
}
#endif

// HANDWRITTEN: the original is assembly (src/dh1/asm/func_80029488.s); the C is for the port
#ifndef NON_MATCHING
INCLUDE_ASM("src/dh1/asm", func_80029488);
#else
void func_80029488(Unk80022D60_Face *f) {
    Unk8002CE64_Prim *p;
    u32 *ot;
    u32 *tex;
    s32 xy0;
    s32 z, z1, z2, z3;

    gte_ldv3(f->v[3], f->v[2], f->v[1]);
    gte_rtpt();
    gte_read_sxy0(xy0);
    gte_ldv0(f->v[0]);
    gte_rtps();
    p = D_800A30A4;
    p->xy0 = xy0;
    gte_read_sxy0(p->xy1);
    gte_read_sxy1(p->xy3);
    gte_read_sxy2(p->xy2);
    gte_read_sz0(z);
    gte_read_sz1(z1);
    gte_read_sz2(z2);
    gte_read_sz3(z3);
    if (z < z1) {
        z = z1;
    }
    if (z < z2) {
        z = z2;
    }
    if (z < z3) {
        z = z3;
    }
    ot = D_800A32E4 + (z >> 3);
    tex = (u32 *)((u8 *)D_800A3154 + (s16)f->tex);
    p->tag = *ot;
    *ot = (u32)p;
    *(u32 *)&p->r0 = *(u32 *)D_800A2A34;
    ((u8 *)ot)[3] = 9;
    setlen(p, 9);
    setcode(p, 0x2C);
    *(u32 *)&p->uv0 = tex[0];
    *(u32 *)&p->uv1 = tex[1];
    *(u32 *)&p->uv2 = tex[2];
    *(u32 *)&p->uv3 = tex[3];
    D_800A30A4 = p + 1;
}
#endif

// HANDWRITTEN: the original is assembly (src/dh1/asm/func_800295B8.s); the C is for the port
#ifndef NON_MATCHING
INCLUDE_ASM("src/dh1/asm", func_800295B8);
#else
extern s32 func_800711DC(void);

void func_800295B8(Unk80022D60_Face *f) {
    Unk8002CE64_Prim *p;
    u32 *ot;
    u32 *tex;
    s32 xy0;
    s32 z, z1, z2, z3;

    gte_ldv3(f->v[3], f->v[2], f->v[1]);
    gte_rtpt();
    gte_read_sxy0(xy0);
    gte_ldv0(f->v[0]);
    gte_rtps();
    if (func_800711DC() <= 0) {
        return;
    }
    p = D_800A30A4;
    p->xy0 = xy0;
    gte_read_sxy0(p->xy1);
    gte_read_sxy1(p->xy3);
    gte_read_sxy2(p->xy2);
    gte_read_sz0(z);
    gte_read_sz1(z1);
    gte_read_sz2(z2);
    gte_read_sz3(z3);
    if (z < z1) {
        z = z1;
    }
    if (z < z2) {
        z = z2;
    }
    if (z < z3) {
        z = z3;
    }
    ot = D_800A32E4 + (z >> 3);
    tex = (u32 *)((u8 *)D_800A3154 + (s16)f->tex);
    p->tag = *ot;
    *ot = (u32)p;
    *(u32 *)&p->r0 = *(u32 *)D_800A2A34;
    ((u8 *)ot)[3] = 9;
    setlen(p, 9);
    setcode(p, 0x2C);
    *(u32 *)&p->uv0 = tex[0];
    *(u32 *)&p->uv1 = tex[1];
    *(u32 *)&p->uv2 = tex[2];
    *(u32 *)&p->uv3 = tex[3];
    D_800A30A4 = p + 1;
}
#endif

// NON_MATCHING: no nop after the first mflo; GCC leaves it out only when a code label follows the mflo, so the original has control flow there, 1 line
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1", func_800296F8);
#else
int func_800296F8(s32 a, s32 b, s32 t) {
    return (t * b + a * (0x1000 - t)) >> 12;
}
#endif

void func_80029728(s16 ofsx, s16 ofsy, u8 isbg, s16 x, s16 y, s16 w, s16 h) {
    DR_ENV *prim = D_800A3374;
    DRAWENV env;

    env.clip.x = x;
    env.clip.y = y;
    env.clip.w = w;
    env.clip.h = h;
    env.ofs[0] = ofsx;
    env.ofs[1] = ofsy;
    env.tw.x = 0;
    env.tw.y = 0;
    env.tw.w = 255;
    env.tw.h = 255;
    env.dtd = 255;
    env.dfe = 255;
    env.isbg = isbg;
    env.r0 = 0;
    env.g0 = 0;
    env.b0 = 0;
    SetDrawEnv(prim, &env);
    addPrim(D_800A32E4 + 1, prim);
    prim++;
    D_800A3374 = prim;
}

extern VECTOR D_8007A8CC;
extern u16 D_800A2A1C;
extern s16 D_800A2A1E;
extern SVECTOR D_800A2FC4;
extern SVECTOR D_800A349C;
extern MATRIX D_801C0B64;
extern VECTOR D_801C1EC4;
extern MATRIX *ScaleMatrix(MATRIX *m, VECTOR *v);
extern VECTOR *ApplyMatrix(MATRIX *m, SVECTOR *v0, VECTOR *v1);
extern MATRIX *func_80070C9C(MATRIX *m, VECTOR *v);
extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);

void func_800297F8(SVECTOR *pos) {
    SVECTOR rot;
    VECTOR scale = D_8007A8CC;

    if (D_800A2A1E == 0) {
        rot.vx = 0x400;
        rot.vz = 0;
        rot.vy = D_800A2FC4.vy;
        D_800A349C.vx = -pos->vx;
        D_800A349C.vy = 0;
        D_800A349C.vz = -pos->vz;
    } else {
        rot.vx = 0x400;
        rot.vy = 0x800;
        rot.vz = 0;
        D_800A349C.vx = 0;
        D_800A349C.vy = 0;
        D_800A349C.vz = 0;
    }
    func_8002384C(&rot, &D_801C0B64);
    ScaleMatrix(&D_801C0B64, &scale);
    ApplyMatrix(&D_801C0B64, &D_800A349C, &D_801C1EC4);
    D_801C1EC4.vz = (s16)D_800A2A1C;
    func_80070C9C(&D_801C0B64, &D_801C1EC4);
    SetRotMatrix(&D_801C0B64);
    SetTransMatrix(&D_801C0B64);
}

extern struct {
    struct Task *unk0;
} D_801F7D50;
// NON_MATCHING: the original addresses the FT4 from its own pointer, ours from the line before it; registers and scheduling, about 330 lines
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1", func_80029944);
#else
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    s16 x1, y1;
} Unk80029944_Line;

typedef struct {
    s16 count;
    s16 pad2;
    SVECTOR quad[4];
    SVECTOR pos[64];
    u8 col[64][4];
} Unk80029944;

extern s16 D_800A3574;
extern s16 D_800A315C;
extern s16 D_800A329C;
extern s16 D_800A327C;
extern s16 D_800A3174;
extern s16 D_800A33C4;
extern s16 D_800A3334;
extern s32 D_800A326C;
extern s32 D_800A2EFC;
extern s32 D_800A3394;
extern struct Unk80045164 *D_801FBDC8[];
extern void func_80070FBC(s32 a, s32 b);
extern u16 GetClut(s32 x, s32 y);
extern u16 GetTPage(s32 tp, s32 abr, s32 x, s32 y);
extern s32 RotTransPers(SVECTOR *v, s32 *sxy, s32 *p, s32 *flag);
extern s32 RotTransPers4(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, SVECTOR *v3, s32 *sxy0, s32 *sxy1, s32 *sxy2, s32 *sxy3, s32 *p, s32 *flag);

void func_80029944(void) {
    void *target = D_801FBDC8[D_800A3574];
    struct Task *t = D_801F7D50.unk0;
    Unk80029944 *d = (Unk80029944 *)D_800A317C->vals;
    Unk80029944_Line *l;
    Unk80029944_FT4 *p;
    TILE *tile;
    u8 *tex;
    s16 i;
    s16 x;

    if (D_800A315C != 0 || D_800A329C != 0 || D_800A327C == 0) {
        d->count = 0;
        return;
    }
    func_80070FBC(0xA0, 0x78);
    if (D_800A3174 == 0) {
        target = D_801F7D44->vals;
    }
    if (target == NULL) {
        if (t == NULL) {
            target = D_800A317C->vals;
        } else {
            target = t->vals;
        }
    }
    l = D_800A3374;
    setlen(l, 3);
    setcode(l, 0x40);
    l->r0 = 0xFF;
    l->g0 = 0xFF;
    l->b0 = 0xFF;
    l->x1 = 0x2A;
    l->x0 = 0x2A;
    l->y0 = 0xC4;
    l->y1 = 0xC6;
    addPrim(D_800A32E4 + 1, l);
    l++;
    setlen(l, 3);
    setcode(l, 0x40);
    l->r0 = 0xFF;
    l->g0 = 0xFF;
    l->b0 = 0xFF;
    l->x0 = 0x29;
    l->x1 = 0x2B;
    l->y1 = 0xC6;
    l->y0 = 0xC6;
    addPrim(D_800A32E4 + 1, l);
    l++;
    l->x0 = 0x29;
    l->x1 = 0x2B;
    l->y1 = 0xC5;
    setlen(l, 3);
    setcode(l, 0x40);
    l->r0 = 0x80;
    l->g0 = 0x80;
    l->b0 = 0x80;
    l->y0 = 0xC5;
    addPrim(D_800A32E4 + 1, l);
    p = (Unk80029944_FT4 *)(l + 1);
    p->x2 = 0x49;
    p->x0 = 0x49;
    p->x3 = 0xA;
    p->x1 = 0xA;
    p->y1 = 0xE4;
    p->y0 = 0xE4;
    p->y3 = 0xA5;
    p->y2 = 0xA5;
    p->u2 = 0x80;
    p->u0 = 0x80;
    p->u3 = 0xBF;
    p->u1 = 0xBF;
    p->v1 = 0x58;
    p->v0 = 0x58;
    p->v3 = 0x97;
    p->v2 = 0x97;
    setlen(p, 9);
    setcode(p, 0x2F);
    p->tpage = GetTPage(2, 0, 0x280, 0);
    addPrim(D_800A32E4 + 1, p);
    p++;
    D_800A3374 = p;
    if (D_800A333C == 0) {
        x = 0x140;
    } else {
        x = 0;
    }
    func_80029728(x, 0, 0, x, 0, 0x140, D_800A33C4);
    p = D_800A3374;
    tex = D_800A3154;
    p->clut = GetClut(0x280, 0xFF);
    p->u0 = 0x80;
    p->v0 = 0;
    *(u32 *)&p->u1 = *(u32 *)(tex + 0xB4);
    p->u1 = 0xC0;
    p->v1 = 0;
    p->r0 = 0;
    p->g0 = 0;
    p->b0 = 0;
    setlen(p, 9);
    setcode(p, 0x2C);
    p->u2 = p->u0;
    p->v2 = p->v0 + 0x40;
    p->u3 = p->u1;
    p->v3 = p->v1 + 0x40;
    p->x2 = 0x80;
    p->x0 = 0x80;
    p->x3 = 0xC0;
    p->x1 = 0xC0;
    p->y1 = 0x58;
    p->y0 = 0x58;
    p->y3 = 0x98;
    p->y2 = 0x98;
    addPrim(D_800A32E4 + 1, p);
    func_800297F8(target);
    tile = (TILE *)(p + 1);
    for (i = 0; i < d->count; i++) {
        D_800A326C = RotTransPers(&d->pos[i], (s32 *)&tile->x0, &D_800A2EFC, &D_800A3394);
        tile->w = 2;
        tile->h = 2;
        tile->x0--;
        tile->r0 = d->col[i][0];
        tile->g0 = d->col[i][1];
        tile->b0 = d->col[i][2];
        SetTile(tile);
        tile->code |= 1;
        addPrim(D_800A32E4 + 1, tile);
        tile++;
        if (d->col[i][3] == 0) {
            D_800A326C = RotTransPers(&d->pos[i], (s32 *)&tile->x0, &D_800A2EFC, &D_800A3394);
            tile->w = 4;
            tile->h = 4;
            tile->r0 = 0xB;
            tile->g0 = 0xB;
            tile->b0 = 0xB;
            tile->x0 -= 2;
            tile->y0--;
            SetTile(tile);
            tile->code |= 1;
            addPrim(D_800A32E4 + 1, tile);
            tile++;
        }
    }
    p = (Unk80029944_FT4 *)tile;
    D_800A326C = RotTransPers4(&d->quad[0], &d->quad[1], &d->quad[3], &d->quad[2], (s32 *)&p->x0, (s32 *)&p->x1,
                               (s32 *)&p->x3, (s32 *)&p->x2, &D_800A2EFC, &D_800A3394);
    *(u32 *)&p->u0 = *(u32 *)(tex + 0x4200);
    *(u32 *)&p->u1 = *(u32 *)(tex + 0x4204);
    p->u1 += 0x60;
    setlen(p, 9);
    setcode(p, 0x2D);
    p->u2 = p->u0;
    p->v3 = p->v1 + 0x80;
    p->v2 = p->v0 + 0x80;
    p->u3 = p->u1;
    addPrim(D_800A32E4 + 1, p);
    p++;
    *(u32 *)&p->u0 = *(u32 *)(tex + 0x4200);
    p->u3 = 1;
    p->u2 = 1;
    p->u0 = 1;
    *(u32 *)&p->u1 = *(u32 *)(tex + 0x4204);
    p->u1 = 1;
    p->v3 = 1;
    p->v2 = 1;
    p->v1 = 1;
    p->v0 = 1;
    setlen(p, 9);
    setcode(p, 0x2D);
    p->x2 = 0x80;
    p->x0 = 0x80;
    p->y1 = 0x58;
    p->y0 = 0x58;
    p->x3 = 0xC0;
    p->x1 = 0xC0;
    p->y3 = 0x98;
    p->y2 = 0x98;
    addPrim(D_800A32E4 + 1, p);
    p++;
    D_800A3374 = p;
    func_80029728(0x280, 0, 0, 0x300, 0x58, 0x40, 0x40);
    d->count = 0;
    func_80070FBC(D_800A3334 >> 1, D_800A33C4 >> 1);
}
#endif

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    s16 unk22;
    struct {
        s16 unk0;
        s16 unk2;
        s16 unk4;
        s16 unk6;
    } unk24[64];
    struct {
        u8 unk0;
        u8 unk1;
        u8 unk2;
        u8 unk3;
    } unk224[64];
} Unk8002A194_Data;

extern void func_80029944();
extern Unk8003BA6C_Task *D_801F7D48;
extern s16 D_800A2A1E;
extern s16 D_800A327C;

void func_8002A194(void) {
    Unk8002A194_Data *data;
    s16 i;

    D_801F7D48 = func_80021264(func_80029944, 1, 0x324);
    if (D_801F7D48 != NULL) {
        data = (Unk8002A194_Data *)D_801F7D48->data;
        data->unk6 = data->unkE = data->unk16 = data->unk1E = data->unk0 = 0;
        data->unk4 = data->unk8 = data->unk10 = data->unk14 = -0x4100;
        data->unkC = data->unk18 = data->unk1C = data->unk20 = 0x3D00;
        for (i = 0; i < 64; i++) {
            data->unk24[i].unk0 = 0;
            data->unk24[i].unk2 = 0;
            data->unk24[i].unk4 = 0;
            data->unk24[i].unk6 = 0;
            data->unk224[i].unk0 = 0;
            data->unk224[i].unk1 = 0;
            data->unk224[i].unk2 = 0;
        }
        D_800A2A1E = 0;
        D_800A327C = -1;
    }
}

extern u8 D_8007FF40[][4];

void func_8002A270(Unk8002A35C *pos, s16 color) {
    Unk8002A194_Data *data = (Unk8002A194_Data *)D_801F7D48->data;

    if (data->unk0 < 64) {
        data->unk24[data->unk0].unk0 = pos->x;
        data->unk24[data->unk0].unk2 = pos->y;
        data->unk24[data->unk0].unk4 = pos->z;
        data->unk224[data->unk0].unk0 = D_8007FF40[color][0];
        data->unk224[data->unk0].unk1 = D_8007FF40[color][1];
        data->unk224[data->unk0].unk2 = D_8007FF40[color][2];
        data->unk224[data->unk0].unk3 = D_8007FF40[color][3];
        data->unk0++;
    }
}

s32 func_8002A35C(Unk8002A35C *a, Unk8002A35C *b) {
    s16 dx = a->x - b->x;
    s16 dz = a->z - b->z;

    return SquareRoot0(dx * dx + dz * dz);
}

s32 func_8002A3C4(Unk8002A35C *a, Unk8002A35C *b) {
    s16 dx = __builtin_abs(a->x - b->x);
    s16 dz = __builtin_abs(a->z - b->z);

    return dx + dz;
}

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u16 uv0, clut;
    s16 x1, y1;
    u16 uv1, tpage;
    s16 x2, y2;
    u16 uv2, pad1;
    s16 x3, y3;
    u16 uv3, pad2;
} Unk8002B4C0_Prim;

typedef struct {
    Unk8002A35C *pos;
    u8 pad4[8];
    s16 timer;
    u8 padE[2];
    u8 r, g, b;
    u8 pad13;
    s16 x;
    s16 y;
    s16 dx;
    s16 dy;
    s16 size;
    s16 idx;
} Unk8002B4C0;

extern Unk8002A35C D_8007C4FC[];
extern void func_8002A7BC(void);

void func_8002A40C(void) {
    Unk8002B4C0 *obj = (Unk8002B4C0 *)D_800A317C->vals;
    Unk8002B4C0_Prim *prim = D_800A3374;
    Unk8002A35C *pos = obj->pos;
    SVECTOR v;
    u16 *tex;
    s16 found;
    s16 i;

    if (obj->timer == 0) {
        found = 0;
        for (i = 0; i < 4; i++) {
            if (D_8007C4FC[i].x == 0) {
                found = 1;
                obj->idx = i;
                D_8007C4FC[i].x = found;
                break;
            }
        }
        if (!found) {
            func_80021554();
            return;
        }
        SetRotMatrix(&D_801C0B64);
        SetTransMatrix(&D_801C0B64);
        v.vx = pos->x;
        v.vy = pos->y + 0x300;
        v.vz = pos->z;
        RotTransPers(&v, (s32 *)&obj->x, &D_800A2EFC, &D_800A3394);
        obj->r = 0xA0;
        obj->g = 0xA0;
        obj->b = 0xFF;
        obj->dx = (D_8007C4FC[obj->idx].y - obj->x) >> 3;
        obj->dy = (D_8007C4FC[obj->idx].z - obj->y) >> 3;
    }
    prim->x0 = obj->x - obj->size;
    prim->y0 = obj->y - obj->size;
    prim->x1 = obj->x + obj->size;
    prim->y1 = obj->y - obj->size;
    prim->x2 = obj->x - obj->size;
    prim->y2 = obj->y + obj->size;
    prim->x3 = obj->x + obj->size;
    prim->y3 = obj->y + obj->size;
    tex = (u16 *)D_800A3154;
    prim->uv0 = tex[0x84];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 0x86);
    prim->uv2 = tex[0x88];
    prim->uv3 = tex[0x8A];
    prim->clut = tex[0x95];
    prim->r0 = obj->r;
    prim->g0 = obj->g;
    prim->b0 = obj->b;
    setlen(prim, 9);
    setcode(prim, 0x2F);
    addPrim(D_800A32E4, prim);
    D_800A3374 = prim + 1;
    obj->x += obj->dx;
    obj->y += obj->dy;
    obj->size += 2;
    obj->timer += 2;
    if (obj->timer == 0x10) {
        obj->timer = 0;
        obj->x = D_8007C4FC[obj->idx].y;
        obj->y = D_8007C4FC[obj->idx].z;
        D_800A317C->func = func_8002A7BC;
    }
}

typedef struct {
    u32 tag;
    u32 code[2];
} DR_MODE;

typedef struct {
    u32 tag;
    u32 code[2];
} DR_AREA;

// NON_MATCHING: prims are addressed from different base registers and a local is spilled in the original; registers and scheduling, about 400 lines
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1", func_8002A7BC);
#else
typedef struct {
    s16 x, y, z;
    u8 pad6[0xC];
    s16 rotY;
    u8 pad14[0x40];
    s32 unk54;
    s16 zoom;
    s16 swayX;
    s16 swayY;
    s16 swayXStep;
    s16 swayYStep;
} Unk8002A7BC_Shooter;

typedef struct {
    Unk8002A7BC_Shooter *shooter;
    u8 *target;
    u8 pad8[4];
    u16 blink;
    s16 active;
    u8 pad10[4];
    s16 x;
    s16 y;
    u8 pad18[4];
    u16 size;
    s16 view;
} Unk8002A7BC;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 r1, g1, b1, pad1;
    s16 x1, y1;
    u8 r2, g2, b2, pad2;
    s16 x2, y2;
} Unk8002A7BC_G3;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    s16 x1, y1;
} Unk8002A7BC_Line;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad1E;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad26;
} Unk8002A7BC_FT4;

typedef struct {
    u32 tag;
    u32 code[2];
} Unk8002A7BC_Env;

extern Unk801C1EF0 D_801C1EF0;
extern s16 D_8007C4FE[];
extern s16 D_8007C500[];
extern s16 D_800A2FE4;
extern s16 D_800A2FF4;
extern s16 D_800A3334;
extern u8 *D_800A2FAC;
extern void func_8002B4C0(void);
extern void func_80028E14(Unk8002A35C *from, Unk8002A35C *to, Unk8002A35C *out);
extern void func_80070FBC(s32 a, s32 b);
extern s16 func_8002501C(void *obj, void *model, s16 fade, s32 arg3, Anim *anim);
extern void AddPrims(void *ot, void *p0, void *p1);
extern void SetDrawArea(DR_AREA *p, RECT *r);
extern void SetDrawMode(DR_MODE *p, s32 dfe, s32 dtd, s32 tpage, RECT *tw);
extern void PushMatrix(void);
extern void PopMatrix(void);

void func_8002A7BC(void) {
    Unk8002A7BC *d = (Unk8002A7BC *)D_800A317C->vals;
    Unk8002A7BC_Shooter *s = d->shooter;
    u8 *t = d->target;
    Unk8002A7BC_G3 *g;
    Unk8002A7BC_Env *area;
    Unk8002A7BC_Line *l;
    Unk8002A7BC_FT4 *p;
    Unk8002A7BC_Env *mode;
    u8 *tex;
    RECT r;
    Unk8002A35C rot;
    SVECTOR sv;
    s16 savedRotY;
    s16 ang;
    s16 dx, dy;
    s16 len;
    u8 g0, b0;
    u32 *ot;

    if (d->active == 0 || D_801C1EF0.unk0 == 0) {
        s->unk54 = 0;
        d->blink = 0;
        D_800A317C->func = func_8002B4C0;
    }
    d->active = 0;
    dx = ((D_800854C0[s->swayX & 0xFFF] >> 5) * s->zoom) / 4096;
    dy = ((D_800854C0[s->swayY & 0xFFF] >> 5) * s->zoom) / 4096;
    s->swayX = (s->swayX + s->swayXStep) & 0xFFF;
    s->swayY = (s->swayY + s->swayYStep) & 0xFFF;
    ang = *(s16 *)(t + 0x12) - s->rotY;
    g = D_800A3374;
    g->x0 = d->x + (D_800854C0[(ang + 0xC0) & 0xFFF] >> 8);
    g->y0 = d->y + (D_800854C0[(ang + 0x4C0) & 0xFFF] >> 8);
    g->x1 = d->x + ((D_800854C0[ang & 0xFFF] * 3) >> 9);
    g->y1 = d->y + ((D_800854C0[(ang + 0x400) & 0xFFF] * 3) >> 9);
    g->x2 = d->x + (D_800854C0[(ang - 0xC0) & 0xFFF] >> 8);
    g->r0 = 0xFF;
    g->y2 = d->y + (D_800854C0[(ang + 0x340) & 0xFFF] >> 8);
    g->g0 = 0;
    g->b0 = 0;
    g->r1 = 0xFF;
    g->g1 = 0xFF;
    g->b1 = 0;
    g->r2 = 0xFF;
    g->g2 = 0;
    g->b2 = 0;
    setlen(g, 6);
    setcode(g, 0x30);
    addPrim(D_800A32E4 + 5, g);
    area = (Unk8002A7BC_Env *)(g + 1);
    D_800A3374 = area;
    r.x = 0;
    r.y = 0;
    r.w = 0x140;
    r.h = 0xF0;
    if (D_800A333C == 0) {
        r.x = 0x140;
    }
    SetDrawArea((DR_AREA *)area, &r);
    addPrim(D_800A32E4 + 5, area);
    l = (Unk8002A7BC_Line *)(area + 1);
    D_800A3374 = l;
    if (s->zoom > 0xC0) {
        g0 = 0;
        b0 = 0;
        len = (u32)(d->size * s->zoom) >> 11;
    } else {
        len = 0;
        if ((d->blink & 3) < 2) {
            g0 = 0xFF;
            b0 = 0xFF;
        } else {
            g0 = 0;
            b0 = 0;
        }
        d->blink++;
    }
    l->x0 = d->x - len;
    l->r0 = 0xFF;
    l->g0 = g0;
    l->b0 = b0;
    setlen(l, 3);
    setcode(l, 0x40);
    l->y1 = d->y;
    l->y0 = d->y;
    l->x1 = l->x0 - 5;
    addPrim(D_800A32E4 + 5, l);
    l++;
    l->x0 = len + d->x;
    l->r0 = 0xFF;
    l->g0 = g0;
    l->b0 = b0;
    setlen(l, 3);
    setcode(l, 0x40);
    l->y1 = d->y;
    l->y0 = d->y;
    l->x1 = l->x0 + 5;
    addPrim(D_800A32E4 + 5, l);
    l++;
    l->x1 = d->x;
    l->x0 = d->x;
    l->r0 = 0xFF;
    l->g0 = g0;
    l->b0 = b0;
    setlen(l, 3);
    setcode(l, 0x40);
    l->y0 = d->y - len;
    l->y1 = l->y0 - 5;
    addPrim(D_800A32E4 + 5, l);
    l++;
    l->x1 = d->x;
    l->x0 = d->x;
    l->r0 = 0xFF;
    l->g0 = g0;
    l->b0 = b0;
    setlen(l, 3);
    setcode(l, 0x40);
    l->y0 = len + d->y;
    l->y1 = l->y0 + 5;
    addPrim(D_800A32E4 + 5, l);
    p = (Unk8002A7BC_FT4 *)(l + 1);
    p->x2 = p->x0 = d->x - d->size;
    p->y1 = p->y0 = d->y - d->size;
    p->x3 = p->x1 = d->x + d->size;
    D_800A3374 = p;
    p->y3 = p->y2 = d->y + d->size;
    tex = D_800A3154;
    *(u16 *)&p->u0 = *(u16 *)(tex + 0x108);
    *(u32 *)&p->u1 = *(u32 *)(tex + 0x10C);
    *(u16 *)&p->u2 = *(u16 *)(tex + 0x110);
    *(u16 *)&p->u3 = *(u16 *)(tex + 0x114);
    p->u1++;
    p->u3++;
    p->v2++;
    p->v3++;
    p->r0 = 0x20;
    p->g0 = 0x20;
    p->b0 = 0xFF;
    setlen(p, 9);
    setcode(p, 0x2E);
    p->clut = *(u16 *)(tex + 0x12A);
    addPrim(D_800A32E4 + 5, p);
    p++;
    D_800A3374 = p;
    PushMatrix();
    D_800A349C.vx = -s->x;
    D_800A349C.vy = -(s->y + 0x28A);
    D_800A349C.vz = -s->z;
    func_80028E14((Unk8002A35C *)t, (Unk8002A35C *)s, &rot);
    rot.x += dx;
    rot.y += dy;
    func_8002384C((SVECTOR *)&rot, &D_801C0B64);
    func_800223C8(&D_801C0B64, D_800A2A20);
    ApplyMatrix(&D_801C0B64, &D_800A349C, &D_801C1EC4);
    func_80070C9C(&D_801C0B64, &D_801C1EC4);
    SetRotMatrix(&D_801C0B64);
    SetTransMatrix(&D_801C0B64);
    rot.x = D_800A3194.vx;
    rot.y = D_800A3194.vy;
    rot.z = D_800A3194.vz;
    savedRotY = D_800A2FC4.vy;
    D_800A3194.vx = s->x;
    D_800A3194.vy = s->y + 0x28A;
    D_800A3194.vz = s->z;
    D_800A2FC4.vy = dy + func_80028B04((Unk8002A35C *)t, (Unk8002A35C *)s);
    D_800A2FE4 = D_8007C4FE[d->view * 3];
    D_800A2FF4 = D_8007C500[d->view * 3];
    func_80070FBC(D_800A2FE4, D_800A2FF4);
    if (func_8002501C(t, t + 0x10, 0xFFF, 0, (Anim *)(t + 0x64)) > 6 && D_800A326C > 8) {
        ot = D_800A32E4 + 5;
        if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
            AddPrims(ot, D_800A2FAC + 0x14, D_800A2FAC);
        }
    }
    D_800A2FE4 = D_800A3334 >> 1;
    D_800A2FF4 = D_800A33C4 >> 1;
    func_80070FBC(D_800A2FE4, D_800A2FF4);
    D_800A2FC4.vy = savedRotY;
    D_800A3194.vx = rot.x;
    D_800A3194.vy = rot.y;
    D_800A3194.vz = rot.z;
    r.x += D_8007C4FE[d->view * 3] - d->size;
    r.w = 0x22;
    r.h = 0x22;
    r.y += D_8007C500[d->view * 3] - d->size;
    p = D_800A3374;
    p->x2 = p->x0 = d->x - d->size;
    p->y1 = p->y0 = d->y - d->size;
    p->x3 = p->x1 = d->x + d->size;
    p->y3 = p->y2 = d->y + d->size;
    tex = D_800A3154;
    *(u16 *)&p->u0 = *(u16 *)(tex + 0x268);
    *(u32 *)&p->u1 = *(u32 *)(tex + 0x26C);
    *(u16 *)&p->u2 = *(u16 *)(tex + 0x270);
    *(u16 *)&p->u3 = *(u16 *)(tex + 0x274);
    p->v2++;
    p->u1++;
    p->u3++;
    p->v3++;
    p->r0 = 0x40;
    p->g0 = 0x40;
    p->b0 = 0x40;
    setlen(p, 9);
    setcode(p, 0x2E);
    mode = (Unk8002A7BC_Env *)(p + 1);
    p->clut = *(u16 *)(tex + 0x28A);
    addPrim(D_800A32E4 + 5, p);
    D_800A3374 = mode;
    SetDrawMode((DR_MODE *)mode, 1, 1, *(u16 *)((u8 *)D_800A3154 + 6), NULL);
    area = mode + 1;
    D_800A3374 = area;
    addPrim(D_800A32E4 + 5, mode);
    SetDrawArea((DR_AREA *)area, &r);
    addPrim(D_800A32E4 + 5, area);
    area++;
    D_800A3374 = area;
    rot.x = D_800A2FC4.vx;
    D_800A2FC4.vx = -D_800A2FC4.vx;
    D_800A2FC4.vy = -D_800A2FC4.vy;
    D_800A2FC4.vx += D_800A2F64 * 2;
    D_800A349C.vx = -D_800A3194.vx;
    D_800A349C.vy = -D_800A3194.vy;
    D_800A349C.vz = -D_800A3194.vz;
    func_8002384C(&D_800A2FC4, &D_801C0B64);
    func_800223C8(&D_801C0B64, D_800A2A20);
    ApplyMatrix(&D_801C0B64, &D_800A349C, &D_801C1EC4);
    func_80070C9C(&D_801C0B64, &D_801C1EC4);
    SetRotMatrix(&D_801C0B64);
    SetTransMatrix(&D_801C0B64);
    D_800A2FC4.vx = -D_800A2FC4.vx;
    D_800A2FC4.vy = -D_800A2FC4.vy;
    D_800A2FC4.vx = rot.x;
    PopMatrix();
}
#endif

void func_8002B4C0(void) {
    Unk8002B4C0 *obj = (Unk8002B4C0 *)D_800A317C->vals;
    Unk8002B4C0_Prim *prim = D_800A3374;
    u16 *tex;

    prim->x0 = prim->x2 = obj->x - obj->size;
    prim->y0 = prim->y1 = obj->y - obj->size;
    prim->x1 = prim->x3 = obj->x + obj->size;
    prim->y2 = prim->y3 = obj->y + obj->size;
    tex = (u16 *)D_800A3154;
    prim->uv0 = tex[0x84];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 0x86);
    prim->uv2 = tex[0x88];
    prim->uv3 = tex[0x8A];
    prim->clut = tex[0x95];
    prim->r0 = obj->r;
    prim->g0 = obj->g;
    prim->b0 = obj->b;
    setlen(prim, 9);
    setcode(prim, 0x2E);
    addPrim(D_800A32E4, prim);
    D_800A3374 = prim + 1;
    obj->r -= 0x10;
    obj->g -= 0x10;
    obj->b -= 0x10;
    if (++obj->timer == 10) {
        D_8007C4FC[obj->idx].x = 0;
        func_80021554();
    }
}

// NON_MATCHING: registers and scheduling; twin of func_8002CFBC
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1", func_8002B674);
#else
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
    u16 uv0;
    u16 clut;
    u8 r1, g1, b1, p1;
    s32 xy1;
    u32 uv1;
    u8 r2, g2, b2, p2;
    s32 xy2;
    u16 uv2;
    u16 pad2;
    u8 r3, g3, b3, p3;
    s32 xy3;
    u16 uv3;
    u16 pad3;
} Unk8002B674_Prim;

extern s16 func_800293F0(void);
extern void func_80070F7C(s32 *sz0, s32 *sz1, s32 *sz2, s32 *sz3);
extern s32 RotTrans(SVECTOR *v, VECTOR *r, s32 *flag);

void func_8002B674(Unk8002DB90_Face *f) {
    Unk8002CE64_Prim *ft = D_800A31C4;
    Unk8002B674_Prim *gt = D_800A3374;
    Unk8002B674_Prim *gt2 = gt + 1;
    u16 *tex;
    u32 *ot;
    VECTOR v;
    s32 sz[4];
    s32 d0, d1, d2, d3;
    s32 c0, c1, c2, c3;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &ft->xy0, &ft->xy1, &ft->xy3, &ft->xy2, &D_800A2EFC, &D_800A326C, &D_800A3394) > 0 && !(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = func_800293A4();
        sz[0] = func_800293F0();
        if (sz[0] < D_800A3264) {
            func_80070F7C(&sz[0], &sz[1], &sz[2], &sz[3]);
            sz[0] >>= 3;
            sz[1] >>= 3;
            sz[2] >>= 3;
            sz[3] >>= 3;
            RotTrans(f->v[3], &v, &D_800A3394);
            d0 = v.vx;
            if (d0 < 0) {
                d0 = -d0;
            }
            d0 >>= 3;
            RotTrans(f->v[2], &v, &D_800A3394);
            d1 = v.vx;
            if (d1 < 0) {
                d1 = -d1;
            }
            d1 >>= 3;
            RotTrans(f->v[1], &v, &D_800A3394);
            d2 = v.vx;
            if (d2 < 0) {
                d2 = -d2;
            }
            d2 >>= 3;
            RotTrans(f->v[0], &v, &D_800A3394);
            d3 = v.vx;
            if (d3 < 0) {
                d3 = -d3;
            }
            d3 >>= 3;
            sz[0] = 0x80 - (D_800A3264 - sz[0]) * 2;
            sz[1] = 0x80 - (D_800A3264 - sz[1]) * 2;
            c0 = d0 + sz[0];
            c1 = d1 + sz[1];
            sz[2] = 0x80 - (D_800A3264 - sz[2]) * 2;
            sz[3] = 0x80 - (D_800A3264 - sz[3]) * 2;
            c3 = d2 + sz[2];
            c2 = d3 + sz[3];
            if (c0 > 0x80) {
                c0 = 0x80;
            } else if (c0 < 0) {
                c0 = 0;
            }
            if (c1 > 0x80) {
                c1 = 0x80;
            } else if (c1 < 0) {
                c1 = 0;
            }
            if (c2 > 0x80) {
                c2 = 0x80;
            } else if (c2 < 0) {
                c2 = 0;
            }
            if (c3 > 0x80) {
                c3 = 0x80;
            } else if (c3 < 0) {
                c3 = 0;
            }
            if (c0 + c1 + c2 + c3 == 0) {
                return;
            }
            if (c0 + c1 + c2 + c3 < 0x200) {
                gt->xy3 = ft->xy3;
                gt->xy2 = ft->xy2;
                gt->xy1 = ft->xy1;
                tex = (u16 *)((u8 *)D_800A3154 + f->tex);
                gt->xy0 = ft->xy0;
                gt->uv0 = tex[0];
                gt->uv1 = *(u32 *)(tex + 8);
                gt->uv2 = tex[4];
                gt->uv3 = tex[6];
                gt->r0 = c0;
                gt->g0 = c0;
                gt->b0 = c0;
                gt->r1 = c1;
                gt->g1 = c1;
                gt->b1 = c1;
                gt->r2 = c2;
                gt->g2 = c2;
                gt->b2 = c2;
                gt->r3 = c3;
                gt->g3 = c3;
                gt->b3 = c3;
                gt->clut = tex[12];
                *(u32 *)&gt2->r0 = *(u32 *)&gt->r0;
                gt2->xy0 = gt->xy0;
                *(u32 *)&gt2->uv0 = *(u32 *)&gt->uv0;
                *(u32 *)&gt2->r1 = *(u32 *)&gt->r1;
                gt2->xy1 = gt->xy1;
                gt2->uv1 = *(u32 *)(tex + 10);
                *(u32 *)&gt2->r2 = *(u32 *)&gt->r2;
                gt2->xy2 = gt->xy2;
                *(u32 *)&gt2->uv2 = *(u32 *)&gt->uv2;
                *(u32 *)&gt2->r3 = *(u32 *)&gt->r3;
                gt2->xy3 = gt->xy3;
                *(u32 *)&gt2->uv3 = *(u32 *)&gt->uv3;
                gt2->clut = tex[f->clut + 14];
                setlen(gt, 12);
                setcode(gt, 0x3C);
                setlen(gt2, 12);
                setcode(gt2, 0x3C);
                setSemiTrans(gt, 1);
                setSemiTrans(gt2, 1);
                ot = D_800A32E4 + D_800A326C;
                if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                    AddPrim(ot, gt2);
                }
                ot = D_800A32E4 + D_800A326C;
                if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                    AddPrim(ot, gt);
                }
                gt2++;
                D_800A3374 = gt2;
                return;
            }
        }
        tex = (u16 *)((u8 *)D_800A3154 + f->tex);
        ft->uv0 = tex[0];
        *(u32 *)&ft->uv1 = *(u32 *)(tex + 2);
        ft->uv2 = tex[4];
        ft->uv3 = tex[6];
        ot = D_800A32E4 + D_800A326C;
        ft->clut = tex[f->clut + 14];
        if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
            AddPrim(ot, ft);
        }
        D_800A31C4++;
    }
}
#endif

// NON_MATCHING: register allocation and scheduling
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1", func_8002BC04);
#else
void func_8002BC04(Unk8002DB90_Face *f) {
    Unk8002CE64_Prim *ft = D_800A3374;
    Unk8002B674_Prim *gt = D_800A3374;
    Unk8002B674_Prim *gt2 = gt + 1;
    u16 *tex;
    u32 *ot;
    VECTOR v;
    s32 sz[4];
    s32 d0, d1, d2, d3;
    s32 c0, c1, c2, c3;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &ft->xy0, &ft->xy1, &ft->xy3, &ft->xy2, &D_800A2EFC, &D_800A326C, &D_800A3394) > 0 && !(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = func_800293A4();
        sz[0] = func_800293F0();
        if (sz[0] < D_800A3264) {
            func_80070F7C(&sz[0], &sz[1], &sz[2], &sz[3]);
            sz[0] >>= 3;
            sz[1] >>= 3;
            sz[2] >>= 3;
            sz[3] >>= 3;
            RotTrans(f->v[3], &v, &D_800A3394);
            d0 = v.vx;
            if (d0 < 0) {
                d0 = -d0;
            }
            d0 >>= 3;
            RotTrans(f->v[2], &v, &D_800A3394);
            d1 = v.vx;
            if (d1 < 0) {
                d1 = -d1;
            }
            d1 >>= 3;
            RotTrans(f->v[1], &v, &D_800A3394);
            d2 = v.vx;
            if (d2 < 0) {
                d2 = -d2;
            }
            d2 >>= 3;
            RotTrans(f->v[0], &v, &D_800A3394);
            d3 = v.vx;
            if (d3 < 0) {
                d3 = -d3;
            }
            d3 >>= 3;
            sz[0] = 0x80 - (D_800A3264 - sz[0]) * 2;
            sz[1] = 0x80 - (D_800A3264 - sz[1]) * 2;
            c0 = d0 + sz[0];
            c1 = d1 + sz[1];
            sz[2] = 0x80 - (D_800A3264 - sz[2]) * 2;
            sz[3] = 0x80 - (D_800A3264 - sz[3]) * 2;
            c3 = d2 + sz[2];
            c2 = d3 + sz[3];
            if (c0 > 0x40) {
                c0 = 0x40;
            } else if (c0 < 0) {
                c0 = 0;
            }
            if (c1 > 0x40) {
                c1 = 0x40;
            } else if (c1 < 0) {
                c1 = 0;
            }
            if (c2 > 0x40) {
                c2 = 0x40;
            } else if (c2 < 0) {
                c2 = 0;
            }
            if (c3 > 0x40) {
                c3 = 0x40;
            } else if (c3 < 0) {
                c3 = 0;
            }
            if (c0 + c1 + c2 + c3 == 0) {
                return;
            }
            if (c0 + c1 + c2 + c3 < 0x100) {
                gt->xy3 = ft->xy3;
                gt->xy2 = ft->xy2;
                gt->xy1 = ft->xy1;
                tex = (u16 *)((u8 *)D_800A3154 + f->tex);
                gt->xy0 = ft->xy0;
                gt->uv0 = tex[0];
                gt->uv1 = *(u32 *)(tex + 8);
                gt->uv2 = tex[4];
                gt->uv3 = tex[6];
                gt->clut = tex[12];
                *(u32 *)&gt2->r0 = *(u32 *)&gt->r0;
                gt2->xy0 = gt->xy0;
                *(u32 *)&gt2->uv0 = *(u32 *)&gt->uv0;
                *(u32 *)&gt2->r1 = *(u32 *)&gt->r1;
                gt2->xy1 = gt->xy1;
                gt2->uv1 = *(u32 *)(tex + 10);
                *(u32 *)&gt2->r2 = *(u32 *)&gt->r2;
                gt2->xy2 = gt->xy2;
                *(u32 *)&gt2->uv2 = *(u32 *)&gt->uv2;
                *(u32 *)&gt2->r3 = *(u32 *)&gt->r3;
                gt2->xy3 = gt->xy3;
                *(u32 *)&gt2->uv3 = *(u32 *)&gt->uv3;
                gt2->clut = tex[f->clut + 14];
                gt2->r0 = c0;
                gt2->g0 = c0;
                gt2->b0 = c0;
                gt2->r1 = c1;
                gt2->g1 = c1;
                gt2->b1 = c1;
                gt2->r2 = c2;
                gt2->g2 = c2;
                gt2->b2 = c2;
                gt2->r3 = c3;
                gt2->g3 = c3;
                gt2->b3 = c3;
                c0 >>= 2;
                c1 >>= 2;
                c2 >>= 2;
                c3 >>= 2;
                gt->r0 = c0;
                gt->g0 = c0;
                gt->b0 = c0;
                gt->r1 = c1;
                gt->g1 = c1;
                gt->b1 = c1;
                gt->r2 = c2;
                gt->g2 = c2;
                gt->b2 = c2;
                gt->r3 = c3;
                gt->g3 = c3;
                gt->b3 = c3;
                setlen(gt, 12);
                setcode(gt, 0x3C);
                setlen(gt2, 12);
                setcode(gt2, 0x3C);
                setSemiTrans(gt, 1);
                setSemiTrans(gt2, 1);
                ot = D_800A32E4 + D_800A326C;
                if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                    AddPrim(ot, gt2);
                }
                ot = D_800A32E4 + D_800A326C;
                if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                    AddPrim(ot, gt);
                }
                gt2++;
                D_800A3374 = gt2;
                return;
            }
        }
        tex = (u16 *)((u8 *)D_800A3154 + f->tex);
        ft->uv0 = tex[0];
        *(u32 *)&ft->uv1 = *(u32 *)(tex + 2);
        ft->uv2 = tex[4];
        ft->uv3 = tex[6];
        setlen(ft, 9);
        setcode(ft, 0x2F);
        ot = D_800A32E4 + D_800A326C;
        ft->clut = tex[f->clut + 14];
        if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
            AddPrim(ot, ft);
        }
        ft++;
        D_800A3374 = ft;
    }
}
#endif

// NON_MATCHING: registers and scheduling; twin of func_8002B674
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1", func_8002C1D4);
#else
void func_8002C1D4(Unk8002DB90_Face *f) {
    Unk8002CE64_Prim *ft = D_800A31C4;
    Unk8002B674_Prim *gt = D_800A3374;
    Unk8002B674_Prim *gt2 = gt + 1;
    u16 *tex;
    u32 *ot;
    VECTOR v;
    s32 sz[4];
    s32 d0, d1, d2, d3;
    s32 c0, c1, c2, c3;

    D_800A326C = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &ft->xy0, &ft->xy1, &ft->xy3, &ft->xy2, &D_800A2EFC, &D_800A3394);
    if (!(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = func_800293A4();
        sz[0] = func_800293F0();
        if (sz[0] < D_800A3264) {
            func_80070F7C(&sz[0], &sz[1], &sz[2], &sz[3]);
            sz[0] >>= 3;
            sz[1] >>= 3;
            sz[2] >>= 3;
            sz[3] >>= 3;
            RotTrans(f->v[3], &v, &D_800A3394);
            d0 = v.vx;
            if (d0 < 0) {
                d0 = -d0;
            }
            d0 >>= 3;
            RotTrans(f->v[2], &v, &D_800A3394);
            d1 = v.vx;
            if (d1 < 0) {
                d1 = -d1;
            }
            d1 >>= 3;
            RotTrans(f->v[1], &v, &D_800A3394);
            d2 = v.vx;
            if (d2 < 0) {
                d2 = -d2;
            }
            d2 >>= 3;
            RotTrans(f->v[0], &v, &D_800A3394);
            d3 = v.vx;
            if (d3 < 0) {
                d3 = -d3;
            }
            d3 >>= 3;
            sz[0] = 0x80 - (D_800A3264 - sz[0]) * 2;
            sz[1] = 0x80 - (D_800A3264 - sz[1]) * 2;
            c0 = d0 + sz[0];
            c1 = d1 + sz[1];
            sz[2] = 0x80 - (D_800A3264 - sz[2]) * 2;
            sz[3] = 0x80 - (D_800A3264 - sz[3]) * 2;
            c3 = d2 + sz[2];
            c2 = d3 + sz[3];
            if (c0 > 0x80) {
                c0 = 0x80;
            } else if (c0 < 0) {
                c0 = 0;
            }
            if (c1 > 0x80) {
                c1 = 0x80;
            } else if (c1 < 0) {
                c1 = 0;
            }
            if (c2 > 0x80) {
                c2 = 0x80;
            } else if (c2 < 0) {
                c2 = 0;
            }
            if (c3 > 0x80) {
                c3 = 0x80;
            } else if (c3 < 0) {
                c3 = 0;
            }
            if (c0 + c1 + c2 + c3 == 0) {
                return;
            }
            if (c0 + c1 + c2 + c3 < 0x200) {
                gt->xy3 = ft->xy3;
                gt->xy2 = ft->xy2;
                gt->xy1 = ft->xy1;
                tex = (u16 *)((u8 *)D_800A3154 + f->tex);
                gt->xy0 = ft->xy0;
                gt->uv0 = tex[0];
                gt->uv1 = *(u32 *)(tex + 8);
                gt->uv2 = tex[4];
                gt->uv3 = tex[6];
                gt->r0 = c0;
                gt->g0 = c0;
                gt->b0 = c0;
                gt->r1 = c1;
                gt->g1 = c1;
                gt->b1 = c1;
                gt->r2 = c2;
                gt->g2 = c2;
                gt->b2 = c2;
                gt->r3 = c3;
                gt->g3 = c3;
                gt->b3 = c3;
                gt->clut = tex[12];
                *(u32 *)&gt2->r0 = *(u32 *)&gt->r0;
                gt2->xy0 = gt->xy0;
                *(u32 *)&gt2->uv0 = *(u32 *)&gt->uv0;
                *(u32 *)&gt2->r1 = *(u32 *)&gt->r1;
                gt2->xy1 = gt->xy1;
                gt2->uv1 = *(u32 *)(tex + 10);
                *(u32 *)&gt2->r2 = *(u32 *)&gt->r2;
                gt2->xy2 = gt->xy2;
                *(u32 *)&gt2->uv2 = *(u32 *)&gt->uv2;
                *(u32 *)&gt2->r3 = *(u32 *)&gt->r3;
                gt2->xy3 = gt->xy3;
                *(u32 *)&gt2->uv3 = *(u32 *)&gt->uv3;
                gt2->clut = tex[f->clut + 14];
                setlen(gt, 12);
                setcode(gt, 0x3C);
                setlen(gt2, 12);
                setcode(gt2, 0x3C);
                setSemiTrans(gt, 1);
                setSemiTrans(gt2, 1);
                ot = D_800A32E4 + D_800A326C;
                if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                    AddPrim(ot, gt2);
                }
                ot = D_800A32E4 + D_800A326C;
                if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                    AddPrim(ot, gt);
                }
                gt2++;
                D_800A3374 = gt2;
                return;
            }
        }
        tex = (u16 *)((u8 *)D_800A3154 + f->tex);
        ft->uv0 = tex[0];
        *(u32 *)&ft->uv1 = *(u32 *)(tex + 2);
        ft->uv2 = tex[4];
        ft->uv3 = tex[6];
        ot = D_800A32E4 + D_800A326C;
        ft->clut = tex[f->clut + 14];
        if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
            AddPrim(ot, ft);
        }
        D_800A31C4++;
    }
}
#endif

// NON_MATCHING: register allocation and scheduling
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1", func_8002C758);
#else
void func_8002C758(Unk8002DB90_Face *f) {
    Unk8002CE64_Prim *ft = D_800A3374;
    Unk8002B674_Prim *gt = D_800A3374;
    Unk8002B674_Prim *gt2 = gt + 1;
    u16 *tex;
    u32 *ot;
    VECTOR v;
    s32 sz[4];
    s32 d0, d1, d2, d3;
    s32 c0, c1, c2, c3;

    D_800A326C = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &ft->xy0, &ft->xy1, &ft->xy3, &ft->xy2, &D_800A2EFC, &D_800A3394);
    if (!(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = func_800293A4();
        sz[0] = func_800293F0();
        if (sz[0] < D_800A3264) {
            func_80070F7C(&sz[0], &sz[1], &sz[2], &sz[3]);
            sz[0] >>= 3;
            sz[1] >>= 3;
            sz[2] >>= 3;
            sz[3] >>= 3;
            RotTrans(f->v[3], &v, &D_800A3394);
            d0 = v.vx;
            if (d0 < 0) {
                d0 = -d0;
            }
            d0 >>= 3;
            RotTrans(f->v[2], &v, &D_800A3394);
            d1 = v.vx;
            if (d1 < 0) {
                d1 = -d1;
            }
            d1 >>= 3;
            RotTrans(f->v[1], &v, &D_800A3394);
            d2 = v.vx;
            if (d2 < 0) {
                d2 = -d2;
            }
            d2 >>= 3;
            RotTrans(f->v[0], &v, &D_800A3394);
            d3 = v.vx;
            if (d3 < 0) {
                d3 = -d3;
            }
            d3 >>= 3;
            sz[0] = 0x80 - (D_800A3264 - sz[0]) * 2;
            sz[1] = 0x80 - (D_800A3264 - sz[1]) * 2;
            c0 = d0 + sz[0];
            c1 = d1 + sz[1];
            sz[2] = 0x80 - (D_800A3264 - sz[2]) * 2;
            sz[3] = 0x80 - (D_800A3264 - sz[3]) * 2;
            c3 = d2 + sz[2];
            c2 = d3 + sz[3];
            if (c0 > 0x40) {
                c0 = 0x40;
            } else if (c0 < 0) {
                c0 = 0;
            }
            if (c1 > 0x40) {
                c1 = 0x40;
            } else if (c1 < 0) {
                c1 = 0;
            }
            if (c2 > 0x40) {
                c2 = 0x40;
            } else if (c2 < 0) {
                c2 = 0;
            }
            if (c3 > 0x40) {
                c3 = 0x40;
            } else if (c3 < 0) {
                c3 = 0;
            }
            if (c0 + c1 + c2 + c3 == 0) {
                return;
            }
            if (c0 + c1 + c2 + c3 < 0x100) {
                gt->xy3 = ft->xy3;
                gt->xy2 = ft->xy2;
                gt->xy1 = ft->xy1;
                tex = (u16 *)((u8 *)D_800A3154 + f->tex);
                gt->xy0 = ft->xy0;
                gt->uv0 = tex[0];
                gt->uv1 = *(u32 *)(tex + 8);
                gt->uv2 = tex[4];
                gt->uv3 = tex[6];
                gt->clut = tex[12];
                *(u32 *)&gt2->r0 = *(u32 *)&gt->r0;
                gt2->xy0 = gt->xy0;
                *(u32 *)&gt2->uv0 = *(u32 *)&gt->uv0;
                *(u32 *)&gt2->r1 = *(u32 *)&gt->r1;
                gt2->xy1 = gt->xy1;
                gt2->uv1 = *(u32 *)(tex + 10);
                *(u32 *)&gt2->r2 = *(u32 *)&gt->r2;
                gt2->xy2 = gt->xy2;
                *(u32 *)&gt2->uv2 = *(u32 *)&gt->uv2;
                *(u32 *)&gt2->r3 = *(u32 *)&gt->r3;
                gt2->xy3 = gt->xy3;
                *(u32 *)&gt2->uv3 = *(u32 *)&gt->uv3;
                gt2->clut = tex[f->clut + 14];
                gt2->r0 = c0;
                gt2->g0 = c0;
                gt2->b0 = c0;
                gt2->r1 = c1;
                gt2->g1 = c1;
                gt2->b1 = c1;
                gt2->r2 = c2;
                gt2->g2 = c2;
                gt2->b2 = c2;
                gt2->r3 = c3;
                gt2->g3 = c3;
                gt2->b3 = c3;
                c0 >>= 2;
                c1 >>= 2;
                c2 >>= 2;
                c3 >>= 2;
                gt->r0 = c0;
                gt->g0 = c0;
                gt->b0 = c0;
                gt->r1 = c1;
                gt->g1 = c1;
                gt->b1 = c1;
                gt->r2 = c2;
                gt->g2 = c2;
                gt->b2 = c2;
                gt->r3 = c3;
                gt->g3 = c3;
                gt->b3 = c3;
                setlen(gt, 12);
                setcode(gt, 0x3C);
                setlen(gt2, 12);
                setcode(gt2, 0x3C);
                setSemiTrans(gt, 1);
                setSemiTrans(gt2, 1);
                ot = D_800A32E4 + D_800A326C;
                if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                    AddPrim(ot, gt2);
                }
                ot = D_800A32E4 + D_800A326C;
                if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                    AddPrim(ot, gt);
                }
                gt2++;
                D_800A3374 = gt2;
                return;
            }
        }
        tex = (u16 *)((u8 *)D_800A3154 + f->tex);
        ft->uv0 = tex[0];
        *(u32 *)&ft->uv1 = *(u32 *)(tex + 2);
        ft->uv2 = tex[4];
        ft->uv3 = tex[6];
        setlen(ft, 9);
        setcode(ft, 0x2F);
        ot = D_800A32E4 + D_800A326C;
        ft->clut = tex[f->clut + 14];
        if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
            AddPrim(ot, ft);
        }
        ft++;
        D_800A3374 = ft;
    }
}
#endif

void func_8002CD18(Unk8002DB90_Face *f) {
    Unk8002CE64_Prim *prim = D_800A31C4;
    u16 *tex;
    u32 *ot;

    D_800A326C = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &D_800A2EFC, &D_800A3394);
    if (!(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = func_800293A4();
        tex = (u16 *)((u8 *)D_800A3154 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->uv3 = tex[6];
        prim->clut = tex[f->clut + 14];
        ot = D_800A32E4 + D_800A326C;
        if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
            AddPrim(ot, prim);
        }
        D_800A31C4++;
    }
}

void func_8002CE64(Unk8002DB90_Face *f) {
    Unk8002CE64_Prim *prim = D_800A31C4;
    u16 *tex;
    u32 *ot;

    D_800A326C = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &D_800A2EFC, &D_800A3394);
    if (!(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = func_800293A4();
        tex = (u16 *)((u8 *)D_800A3154 + f->tex);
        prim->uv1 = tex[0];
        prim->uv0 = tex[2];
        prim->uv3 = tex[4];
        prim->uv2 = tex[6];
        prim->clut = tex[f->clut + 14];
        prim->tpage = tex[3];
        ot = D_800A32E4 + D_800A326C;
        if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
            AddPrim(ot, prim);
        }
        D_800A31C4++;
    }
}

// NON_MATCHING: register allocation and scheduling in the lighting block, one more saved register
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1", func_8002CFBC);
#else
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
    u16 uv0;
    u16 clut;
    u8 r1, g1, b1, p1;
    s32 xy1;
    u32 uv1;
    u8 r2, g2, b2, p2;
    s32 xy2;
    u16 uv2;
    u16 pad;
} Unk8002CFBC_Prim;

extern s32 func_80029334(void);
extern void func_80070F5C(s32 *sz0, s32 *sz1, s32 *sz2);
extern s32 RotTrans(SVECTOR *v, VECTOR *r, s32 *flag);

void func_8002CFBC(Unk8002DB90_Face *f) {
    Unk8002DB90_Prim *ft = D_800A3374;
    Unk8002CFBC_Prim *gt = D_800A3374;
    Unk8002CFBC_Prim *gt2 = gt + 1;
    u16 *tex;
    u32 *ot;
    VECTOR v;
    s32 sz[3];
    s32 d0, d1, d2;
    s32 c0, c1, c2;

    if (RotNclip3(f->v[2], f->v[1], f->v[0], &ft->xy0, &ft->xy1, &ft->xy2, &D_800A2EFC, &D_800A326C, &D_800A3394) > 0 && !(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = func_800292FC();
        sz[0] = func_80029334();
        if (sz[0] < D_800A3264) {
            func_80070F5C(&sz[0], &sz[1], &sz[2]);
            sz[0] >>= 3;
            sz[1] >>= 3;
            sz[2] >>= 3;
            RotTrans(f->v[2], &v, &D_800A3394);
            d0 = v.vx;
            if (d0 < 0) {
                d0 = -d0;
            }
            d0 >>= 3;
            RotTrans(f->v[1], &v, &D_800A3394);
            d1 = v.vx;
            if (d1 < 0) {
                d1 = -d1;
            }
            d1 >>= 3;
            RotTrans(f->v[0], &v, &D_800A3394);
            d2 = v.vx;
            if (d2 < 0) {
                d2 = -d2;
            }
            d2 >>= 3;
            sz[0] = 0x80 - (D_800A3264 - sz[0]) * 2;
            c0 = d0 + sz[0];
            sz[1] = 0x80 - (D_800A3264 - sz[1]) * 2;
            sz[2] = 0x80 - (D_800A3264 - sz[2]) * 2;
            c1 = d1 + sz[1];
            c2 = d2 + sz[2];
            if (c0 > 0x80) {
                c0 = 0x80;
            } else if (c0 < 0) {
                c0 = 0;
            }
            if (c1 > 0x80) {
                c1 = 0x80;
            } else if (c1 < 0) {
                c1 = 0;
            }
            if (c2 > 0x80) {
                c2 = 0x80;
            } else if (c2 < 0) {
                c2 = 0;
            }
            if (c0 + c1 + c2 == 0) {
                return;
            }
            if (c0 + c1 + c2 < 0x180) {
                gt->xy2 = ft->xy2;
                gt->xy1 = ft->xy1;
                tex = (u16 *)((u8 *)D_800A3154 + f->tex);
                gt->xy0 = ft->xy0;
                gt->uv0 = tex[0];
                gt->uv1 = *(u32 *)(tex + 8);
                gt->uv2 = tex[4];
                gt->r0 = c0;
                gt->g0 = c0;
                gt->b0 = c0;
                gt->r1 = c1;
                gt->g1 = c1;
                gt->b1 = c1;
                gt->r2 = c2;
                gt->g2 = c2;
                gt->b2 = c2;
                gt->clut = tex[12];
                *(u32 *)&gt2->r0 = *(u32 *)&gt->r0;
                gt2->xy0 = gt->xy0;
                *(u32 *)&gt2->uv0 = *(u32 *)&gt->uv0;
                *(u32 *)&gt2->r1 = *(u32 *)&gt->r1;
                gt2->xy1 = gt->xy1;
                gt2->uv1 = *(u32 *)(tex + 10);
                *(u32 *)&gt2->r2 = *(u32 *)&gt->r2;
                gt2->xy2 = gt->xy2;
                *(u32 *)&gt2->uv2 = *(u32 *)&gt->uv2;
                gt2->clut = tex[f->clut + 14];
                setlen(gt, 9);
                setcode(gt, 0x34);
                setlen(gt2, 9);
                setcode(gt2, 0x34);
                setSemiTrans(gt, 1);
                setSemiTrans(gt2, 1);
                ot = D_800A32E4 + D_800A326C;
                if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                    AddPrim(ot, gt2);
                }
                ot = D_800A32E4 + D_800A326C;
                if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                    AddPrim(ot, gt);
                }
                gt2++;
                D_800A3374 = gt2;
                return;
            }
        }
        tex = (u16 *)((u8 *)D_800A3154 + f->tex);
        ft->uv0 = tex[0];
        ft->uv1 = *(u32 *)(tex + 2);
        ft->uv2 = tex[4];
        setlen(ft, 7);
        setcode(ft, 0x25);
        ot = D_800A32E4 + D_800A326C;
        ft->clut = tex[f->clut + 14];
        if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
            AddPrim(ot, ft);
        }
        ft++;
        D_800A3374 = ft;
    }
}
#endif

void func_8002D46C(Unk8002DB90_Face *f) {
    Unk8002DB90_Prim *prim = D_800A3374;
    u16 *tex;
    u32 *ot;

    if (RotNclip3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800A2EFC, &D_800A326C, &D_800A3394) > 0 && !(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = func_800292FC();
        tex = (u16 *)((u8 *)D_800A3154 + f->tex);
        prim->uv0 = tex[0];
        prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->clut = tex[f->clut + 14];
        setlen(prim, 7);
        setcode(prim, 0x27);
        ot = D_800A32E4 + D_800A326C;
        if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
            AddPrim(ot, prim);
        }
        prim++;
        D_800A3374 = prim;
    }
}

// NON_MATCHING: registers and scheduling; twin of func_8002CFBC
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1", func_8002D5B4);
#else
void func_8002D5B4(Unk8002DB90_Face *f) {
    Unk8002DB90_Prim *ft = D_800A3374;
    Unk8002CFBC_Prim *gt = D_800A3374;
    Unk8002CFBC_Prim *gt2 = gt + 1;
    u16 *tex;
    u32 *ot;
    VECTOR v;
    s32 sz[3];
    s32 d0, d1, d2;
    s32 c0, c1, c2;

    D_800A326C = RotTransPers3(f->v[2], f->v[1], f->v[0], &ft->xy0, &ft->xy1, &ft->xy2, &D_800A2EFC, &D_800A3394);
    if (!(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = func_800292FC();
        sz[0] = func_80029334();
        if (sz[0] < D_800A3264) {
            func_80070F5C(&sz[0], &sz[1], &sz[2]);
            sz[0] >>= 3;
            sz[1] >>= 3;
            sz[2] >>= 3;
            RotTrans(f->v[2], &v, &D_800A3394);
            d0 = v.vx;
            if (d0 < 0) {
                d0 = -d0;
            }
            d0 >>= 3;
            RotTrans(f->v[1], &v, &D_800A3394);
            d1 = v.vx;
            if (d1 < 0) {
                d1 = -d1;
            }
            d1 >>= 3;
            RotTrans(f->v[0], &v, &D_800A3394);
            d2 = v.vx;
            if (d2 < 0) {
                d2 = -d2;
            }
            d2 >>= 3;
            sz[0] = 0x80 - (D_800A3264 - sz[0]) * 2;
            c0 = d0 + sz[0];
            sz[1] = 0x80 - (D_800A3264 - sz[1]) * 2;
            sz[2] = 0x80 - (D_800A3264 - sz[2]) * 2;
            c1 = d1 + sz[1];
            c2 = d2 + sz[2];
            if (c0 > 0x80) {
                c0 = 0x80;
            } else if (c0 < 0) {
                c0 = 0;
            }
            if (c1 > 0x80) {
                c1 = 0x80;
            } else if (c1 < 0) {
                c1 = 0;
            }
            if (c2 > 0x80) {
                c2 = 0x80;
            } else if (c2 < 0) {
                c2 = 0;
            }
            if (c0 + c1 + c2 == 0) {
                return;
            }
            if (c0 + c1 + c2 < 0x180) {
                gt->xy2 = ft->xy2;
                gt->xy1 = ft->xy1;
                tex = (u16 *)((u8 *)D_800A3154 + f->tex);
                gt->xy0 = ft->xy0;
                gt->uv0 = tex[0];
                gt->uv1 = *(u32 *)(tex + 8);
                gt->uv2 = tex[4];
                gt->r0 = c0;
                gt->g0 = c0;
                gt->b0 = c0;
                gt->r1 = c1;
                gt->g1 = c1;
                gt->b1 = c1;
                gt->r2 = c2;
                gt->g2 = c2;
                gt->b2 = c2;
                gt->clut = tex[12];
                *(u32 *)&gt2->r0 = *(u32 *)&gt->r0;
                gt2->xy0 = gt->xy0;
                *(u32 *)&gt2->uv0 = *(u32 *)&gt->uv0;
                *(u32 *)&gt2->r1 = *(u32 *)&gt->r1;
                gt2->xy1 = gt->xy1;
                gt2->uv1 = *(u32 *)(tex + 10);
                *(u32 *)&gt2->r2 = *(u32 *)&gt->r2;
                gt2->xy2 = gt->xy2;
                *(u32 *)&gt2->uv2 = *(u32 *)&gt->uv2;
                gt2->clut = tex[f->clut + 14];
                setlen(gt, 9);
                setcode(gt, 0x34);
                setlen(gt2, 9);
                setcode(gt2, 0x34);
                setSemiTrans(gt, 1);
                setSemiTrans(gt2, 1);
                ot = D_800A32E4 + D_800A326C;
                if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                    AddPrim(ot, gt2);
                }
                ot = D_800A32E4 + D_800A326C;
                if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                    AddPrim(ot, gt);
                }
                gt2++;
                D_800A3374 = gt2;
                return;
            }
        }
        tex = (u16 *)((u8 *)D_800A3154 + f->tex);
        ft->uv0 = tex[0];
        ft->uv1 = *(u32 *)(tex + 2);
        ft->uv2 = tex[4];
        setlen(ft, 7);
        setcode(ft, 0x25);
        ot = D_800A32E4 + D_800A326C;
        ft->clut = tex[f->clut + 14];
        if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
            AddPrim(ot, ft);
        }
        ft++;
        D_800A3374 = ft;
    }
}
#endif

void func_8002DA54(Unk8002DB90_Face *f) {
    Unk8002DB90_Prim *prim = D_800A3374;
    u16 *tex;
    u32 *ot;

    D_800A326C = RotTransPers3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800A2EFC, &D_800A3394);
    if (!(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = func_800292FC();
        tex = (u16 *)((u8 *)D_800A3154 + f->tex);
        prim->uv0 = tex[0];
        prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->clut = tex[f->clut + 14];
        setlen(prim, 7);
        setcode(prim, 0x27);
        ot = D_800A32E4 + D_800A326C;
        if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
            AddPrim(ot, prim);
        }
        prim++;
        D_800A3374 = prim;
    }
}

void func_8002DB90(Unk8002DB90_Face *f) {
    Unk8002DB90_Prim *prim = D_800A3374;
    u16 *tex;
    u32 *ot;

    D_800A326C = RotTransPers3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800A2EFC, &D_800A3394);
    if (!(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = func_800292FC();
        tex = (u16 *)((u8 *)D_800A3154 + f->tex);
        prim->uv0 = tex[0];
        prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->clut = tex[f->clut + 14];
        setlen(prim, 7);
        setcode(prim, 0x25);
        ot = D_800A32E4 + D_800A326C;
        if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
            AddPrim(ot, prim);
        }
        prim++;
        D_800A3374 = prim;
    }
}

extern s16 D_800A2A22;
extern Unk8002CE64_Prim *D_800A30A4;

void func_8002DCCC(Unk8002DB90_Face *f) {
    Unk8002CE64_Prim *prim = D_800A30A4;
    u16 *tex;
    u32 *ot;
    s32 z;
    s16 c;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &D_800A2EFC, &D_800A326C, &D_800A3394) > 0 && !(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = z = func_800293A4();
        if (z > D_800A2A22) {
            c = (0x100 - (z - D_800A2A22)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            tex = (u16 *)((u8 *)D_800A3154 + f->tex);
            prim->uv0 = tex[0];
            *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
            prim->uv2 = tex[4];
            prim->uv3 = tex[6];
            prim->clut = tex[f->clut + 14];
            prim->r0 = c;
            prim->g0 = c;
            prim->b0 = c;
            ot = D_800A32E4 + D_800A326C;
            if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                AddPrim(ot, prim);
            }
            D_800A30A4++;
        }
    }
}

void func_8002DE8C(Unk8002DB90_Face *f) {
    Unk8002CE64_Prim *prim = D_800A3374;
    u16 *tex;
    u32 *ot;
    s32 z;
    s16 c;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &D_800A2EFC, &D_800A326C, &D_800A3394) > 0 && !(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = z = func_800293A4();
        if (z > D_800A2A22) {
            c = (0x100 - (z - D_800A2A22)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            tex = (u16 *)((u8 *)D_800A3154 + f->tex);
            prim->uv0 = tex[0];
            *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
            prim->uv2 = tex[4];
            prim->uv3 = tex[6];
            prim->clut = tex[f->clut + 14];
            prim->r0 = c;
            prim->g0 = c;
            prim->b0 = c;
            setlen(prim, 9);
            setcode(prim, 0x2E);
            ot = D_800A32E4 + D_800A326C;
            if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                AddPrim(ot, prim);
            }
            prim++;
            D_800A3374 = prim;
        }
    }
}

void func_8002E050(Unk8002DB90_Face *f) {
    Unk8002CE64_Prim *prim = D_800A30A4;
    u16 *tex;
    u32 *ot;
    s32 z;
    s16 c;

    D_800A326C = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &D_800A2EFC, &D_800A3394);
    if (!(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = z = func_800293A4();
        if (z > D_800A2A22) {
            c = (0x100 - (z - D_800A2A22)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            tex = (u16 *)((u8 *)D_800A3154 + f->tex);
            prim->uv0 = tex[0];
            *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
            prim->uv2 = tex[4];
            prim->uv3 = tex[6];
            prim->clut = tex[f->clut + 14];
            prim->r0 = c;
            prim->g0 = c;
            prim->b0 = c;
            ot = D_800A32E4 + D_800A326C;
            if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                AddPrim(ot, prim);
            }
            D_800A30A4++;
        }
    }
}

void func_8002E204(Unk8002DB90_Face *f) {
    Unk8002CE64_Prim *prim = D_800A3374;
    u16 *tex;
    u32 *ot;
    s32 z;
    s16 c;

    D_800A326C = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &D_800A2EFC, &D_800A3394);
    if (!(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = z = func_800293A4();
        if (z > D_800A2A22) {
            c = (0x100 - (z - D_800A2A22)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            tex = (u16 *)((u8 *)D_800A3154 + f->tex);
            prim->uv0 = tex[0];
            *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
            prim->uv2 = tex[4];
            prim->uv3 = tex[6];
            prim->clut = tex[f->clut + 14];
            prim->r0 = c;
            prim->g0 = c;
            prim->b0 = c;
            setlen(prim, 9);
            setcode(prim, 0x2E);
            ot = D_800A32E4 + D_800A326C;
            if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                AddPrim(ot, prim);
            }
            prim++;
            D_800A3374 = prim;
        }
    }
}

void func_8002E3BC(Unk8002DB90_Face *f) {
    Unk8002CE64_Prim *prim = D_800A30A4;
    u16 *tex;
    u32 *ot;
    s32 z;
    s16 c;

    D_800A326C = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &D_800A2EFC, &D_800A3394);
    if (!(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = z = func_800293A4();
        if (z > D_800A2A22) {
            c = (0x100 - (z - D_800A2A22)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            tex = (u16 *)((u8 *)D_800A3154 + f->tex);
            prim->uv0 = tex[0];
            *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
            prim->uv2 = tex[4];
            prim->uv3 = tex[6];
            prim->clut = tex[f->clut + 14];
            prim->r0 = c;
            prim->g0 = c;
            prim->b0 = c;
            ot = D_800A32E4 + D_800A326C;
            if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                AddPrim(ot, prim);
            }
            D_800A30A4++;
        }
    }
}

void func_8002E570(Unk8002DB90_Face *f) {
    Unk8002CE64_Prim *prim = D_800A30A4;
    u16 *tex;
    u32 *ot;
    s32 z;
    s16 c;

    D_800A326C = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &D_800A2EFC, &D_800A3394);
    if (!(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = z = func_800293A4();
        if (z > D_800A2A22) {
            c = (0x100 - (z - D_800A2A22)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            tex = (u16 *)((u8 *)D_800A3154 + f->tex);
            prim->uv1 = tex[0];
            prim->uv0 = tex[2];
            prim->uv3 = tex[4];
            prim->uv2 = tex[6];
            prim->clut = tex[f->clut + 14];
            prim->tpage = tex[3];
            prim->r0 = c;
            prim->g0 = c;
            prim->b0 = c;
            ot = D_800A32E4 + D_800A326C;
            if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                AddPrim(ot, prim);
            }
            D_800A30A4++;
        }
    }
}

void func_8002E730(Unk8002DB90_Face *f) {
    Unk8002DB90_Prim *prim = D_800A3374;
    u16 *tex;
    u32 *ot;
    s32 z;
    s16 c;

    if (RotNclip3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800A2EFC, &D_800A326C, &D_800A3394) > 0 && !(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = z = func_800292FC();
        if (z > D_800A2A22) {
            c = (0x100 - (z - D_800A2A22)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            tex = (u16 *)((u8 *)D_800A3154 + f->tex);
            prim->uv0 = tex[0];
            prim->uv1 = *(u32 *)(tex + 2);
            prim->uv2 = tex[4];
            prim->clut = tex[f->clut + 14];
            prim->r0 = c;
            prim->g0 = c;
            prim->b0 = c;
            setlen(prim, 7);
            setcode(prim, 0x24);
            ot = D_800A32E4 + D_800A326C;
            if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                AddPrim(ot, prim);
            }
            prim++;
            D_800A3374 = prim;
        }
    }
}

void func_8002E8D4(Unk8002DB90_Face *f) {
    Unk8002DB90_Prim *prim = D_800A3374;
    u16 *tex;
    u32 *ot;
    s32 z;
    s16 c;

    if (RotNclip3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800A2EFC, &D_800A326C, &D_800A3394) > 0 && !(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = z = func_800292FC();
        if (z > D_800A2A22) {
            c = (0x100 - (z - D_800A2A22)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            tex = (u16 *)((u8 *)D_800A3154 + f->tex);
            prim->uv0 = tex[0];
            prim->uv1 = *(u32 *)(tex + 2);
            prim->uv2 = tex[4];
            prim->clut = tex[f->clut + 14];
            prim->r0 = c;
            prim->g0 = c;
            prim->b0 = c;
            setlen(prim, 7);
            setcode(prim, 0x26);
            ot = D_800A32E4 + D_800A326C;
            if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                AddPrim(ot, prim);
            }
            prim++;
            D_800A3374 = prim;
        }
    }
}

void func_8002EA78(Unk8002DB90_Face *f) {
    Unk8002DB90_Prim *prim = D_800A3374;
    u16 *tex;
    u32 *ot;
    s32 z;
    s16 c;

    D_800A326C = RotTransPers3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800A2EFC, &D_800A3394);
    if (!(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = z = func_800292FC();
        if (z > D_800A2A22) {
            c = (0x100 - (z - D_800A2A22)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            tex = (u16 *)((u8 *)D_800A3154 + f->tex);
            prim->uv0 = tex[0];
            prim->uv1 = *(u32 *)(tex + 2);
            prim->uv2 = tex[4];
            prim->clut = tex[f->clut + 14];
            prim->r0 = c;
            prim->g0 = c;
            prim->b0 = c;
            setlen(prim, 7);
            setcode(prim, 0x24);
            ot = D_800A32E4 + D_800A326C;
            if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                AddPrim(ot, prim);
            }
            prim++;
            D_800A3374 = prim;
        }
    }
}

void func_8002EC10(Unk8002DB90_Face *f) {
    Unk8002DB90_Prim *prim = D_800A3374;
    u16 *tex;
    u32 *ot;
    s32 z;
    s16 c;

    D_800A326C = RotTransPers3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800A2EFC, &D_800A3394);
    if (!(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = z = func_800292FC();
        if (z > D_800A2A22) {
            c = (0x100 - (z - D_800A2A22)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            tex = (u16 *)((u8 *)D_800A3154 + f->tex);
            prim->uv0 = tex[0];
            prim->uv1 = *(u32 *)(tex + 2);
            prim->uv2 = tex[4];
            prim->clut = tex[f->clut + 14];
            prim->r0 = c;
            prim->g0 = c;
            prim->b0 = c;
            setlen(prim, 7);
            setcode(prim, 0x26);
            ot = D_800A32E4 + D_800A326C;
            if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                AddPrim(ot, prim);
            }
            prim++;
            D_800A3374 = prim;
        }
    }
}

void func_8002EDA8(Unk8002DB90_Face *f) {
    Unk8002DB90_Prim *prim = D_800A3374;
    u16 *tex;
    u32 *ot;
    s32 z;
    s16 c;

    D_800A326C = RotTransPers3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800A2EFC, &D_800A3394);
    if (!(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = z = func_800292FC();
        if (z > D_800A2A22) {
            c = (0x100 - (z - D_800A2A22)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            tex = (u16 *)((u8 *)D_800A3154 + f->tex);
            prim->uv0 = tex[0];
            prim->uv1 = *(u32 *)(tex + 2);
            prim->uv2 = tex[4];
            prim->clut = tex[f->clut + 14];
            prim->r0 = c;
            prim->g0 = c;
            prim->b0 = c;
            setlen(prim, 7);
            setcode(prim, 0x24);
            ot = D_800A32E4 + D_800A326C;
            if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                AddPrim(ot, prim);
            }
            prim++;
            D_800A3374 = prim;
        }
    }
}

// NON_MATCHING: register allocation and scheduling
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1", func_8002EF40);
#else
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
    u16 uv0;
    u16 clut;
    u8 r1, g1, b1, p1;
    s32 xy1;
    u16 uv1;
    u16 tpage;
    u8 r2, g2, b2, p2;
    s32 xy2;
    u16 uv2;
    u16 pad2;
    u8 r3, g3, b3, p3;
    s32 xy3;
    u16 uv3;
    u16 pad3;
} Unk8002EF40_Prim;

void func_8002EF40(Unk8002DB90_Face *f) {
    Unk8002CE64_Prim *ft = D_800A31C4;
    Unk8002EF40_Prim *gt = D_800A3374;
    Unk8002EF40_Prim *gt2 = gt + 1;
    u16 *tex;
    u32 *ot;
    VECTOR v;
    s32 sz[4];
    s32 d0, d1, d2, d3;
    s32 c0, c1, c2, c3;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &ft->xy0, &ft->xy1, &ft->xy3, &ft->xy2, &D_800A2EFC, &D_800A326C, &D_800A3394) > 0 && !(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = func_800293A4();
        sz[0] = func_800293F0();
        if (sz[0] < D_800A3264) {
            func_80070F7C(&sz[0], &sz[1], &sz[2], &sz[3]);
            sz[0] >>= 3;
            sz[1] >>= 3;
            sz[2] >>= 3;
            sz[3] >>= 3;
            RotTrans(f->v[3], &v, &D_800A3394);
            d0 = v.vx;
            if (d0 < 0) {
                d0 = -d0;
            }
            d0 >>= 3;
            RotTrans(f->v[2], &v, &D_800A3394);
            d1 = v.vx;
            if (d1 < 0) {
                d1 = -d1;
            }
            d1 >>= 3;
            RotTrans(f->v[1], &v, &D_800A3394);
            d2 = v.vx;
            if (d2 < 0) {
                d2 = -d2;
            }
            d2 >>= 3;
            RotTrans(f->v[0], &v, &D_800A3394);
            d3 = v.vx;
            if (d3 < 0) {
                d3 = -d3;
            }
            d3 >>= 3;
            sz[0] = 0x80 - (D_800A3264 - sz[0]) * 2;
            sz[1] = 0x80 - (D_800A3264 - sz[1]) * 2;
            c0 = d0 + sz[0];
            c1 = d1 + sz[1];
            sz[2] = 0x80 - (D_800A3264 - sz[2]) * 2;
            sz[3] = 0x80 - (D_800A3264 - sz[3]) * 2;
            c3 = d2 + sz[2];
            c2 = d3 + sz[3];
            if (c0 > 0x80) {
                c0 = 0x80;
            } else if (c0 < 0) {
                c0 = 0;
            }
            if (c1 > 0x80) {
                c1 = 0x80;
            } else if (c1 < 0) {
                c1 = 0;
            }
            if (c2 > 0x80) {
                c2 = 0x80;
            } else if (c2 < 0) {
                c2 = 0;
            }
            if (c3 > 0x80) {
                c3 = 0x80;
            } else if (c3 < 0) {
                c3 = 0;
            }
            if (c0 + c1 + c2 + c3 == 0) {
                return;
            }
            if (c0 + c1 + c2 + c3 < 0x200) {
                gt->xy3 = ft->xy3;
                gt->xy2 = ft->xy2;
                gt->xy1 = ft->xy1;
                tex = (u16 *)((u8 *)D_800A3154 + f->tex);
                gt->xy0 = ft->xy0;
                gt->uv1 = tex[0];
                gt->uv0 = tex[2];
                gt->uv3 = tex[4];
                gt->uv2 = tex[6];
                gt->tpage = tex[9];
                gt->r0 = c0;
                gt->g0 = c0;
                gt->b0 = c0;
                gt->r1 = c1;
                gt->g1 = c1;
                gt->b1 = c1;
                gt->r2 = c2;
                gt->g2 = c2;
                gt->b2 = c2;
                gt->r3 = c3;
                gt->g3 = c3;
                gt->b3 = c3;
                gt->clut = tex[12];
                *(u32 *)&gt2->r0 = *(u32 *)&gt->r0;
                gt2->xy0 = gt->xy0;
                *(u32 *)&gt2->uv0 = *(u32 *)&gt->uv0;
                *(u32 *)&gt2->r1 = *(u32 *)&gt->r1;
                gt2->xy1 = gt->xy1;
                *(u32 *)&gt2->uv1 = *(u32 *)&gt->uv1;
                *(u32 *)&gt2->r2 = *(u32 *)&gt->r2;
                gt2->xy2 = gt->xy2;
                *(u32 *)&gt2->uv2 = *(u32 *)&gt->uv2;
                *(u32 *)&gt2->r3 = *(u32 *)&gt->r3;
                gt2->xy3 = gt->xy3;
                *(u32 *)&gt2->uv3 = *(u32 *)&gt->uv3;
                gt2->tpage = tex[11];
                gt2->clut = tex[f->clut + 14];
                setlen(gt, 12);
                setcode(gt, 0x3C);
                setlen(gt2, 12);
                setcode(gt2, 0x3C);
                setSemiTrans(gt, 1);
                setSemiTrans(gt2, 1);
                ot = D_800A32E4 + D_800A326C;
                if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                    AddPrim(ot, gt2);
                }
                ot = D_800A32E4 + D_800A326C;
                if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                    AddPrim(ot, gt);
                }
                gt2++;
                D_800A3374 = gt2;
                return;
            }
        }
        tex = (u16 *)((u8 *)D_800A3154 + f->tex);
        ft->uv1 = tex[0];
        ft->uv0 = tex[2];
        ft->uv3 = tex[4];
        ft->uv2 = tex[6];
        ft->clut = tex[f->clut + 14];
        ot = D_800A32E4 + D_800A326C;
        ft->tpage = tex[3];
        if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
            AddPrim(ot, ft);
        }
        D_800A31C4++;
    }
}
#endif

void func_8002F4F4(Unk8002DB90_Face *f) {
    Unk8002CE64_Prim *prim = D_800A30A4;
    u16 *tex;
    u32 *ot;
    s32 z;
    s16 c;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &D_800A2EFC, &D_800A326C, &D_800A3394) > 0 && !(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = z = func_800293A4();
        if (z > D_800A2A22) {
            c = (0x100 - (z - D_800A2A22)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            tex = (u16 *)((u8 *)D_800A3154 + f->tex);
            prim->uv1 = tex[0];
            prim->uv0 = tex[2];
            prim->uv3 = tex[4];
            prim->uv2 = tex[6];
            prim->clut = tex[f->clut + 14];
            prim->tpage = tex[3];
            prim->r0 = c;
            prim->g0 = c;
            prim->b0 = c;
            ot = D_800A32E4 + D_800A326C;
            if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                AddPrim(ot, prim);
            }
            D_800A30A4++;
        }
    }
}

extern void SetSemiTrans(void *p, s32 abe);

void func_8002F6C0(Unk8002DB90_Face *f) {
    Unk8002CE64_Prim *prim = D_800A30A4;
    u16 *tex;
    u32 *ot;
    s32 z;
    s16 c;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &D_800A2EFC, &D_800A326C, &D_800A3394) > 0 && !(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = z = func_800293A4();
        if (z > D_800A2A22) {
            c = (0x100 - (z - D_800A2A22)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            tex = (u16 *)((u8 *)D_800A3154 + f->tex);
            prim->uv1 = tex[0];
            prim->uv0 = tex[2];
            prim->uv3 = tex[4];
            prim->uv2 = tex[6];
            prim->clut = tex[f->clut + 14];
            prim->tpage = tex[3];
            prim->r0 = c;
            prim->g0 = c;
            prim->b0 = c;
            SetSemiTrans(prim, 1);
            ot = D_800A32E4 + D_800A326C;
            if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                AddPrim(ot, prim);
            }
            D_800A30A4++;
        }
    }
}

extern s16 D_800854C0[];

void func_8002F894(Unk8002DB90_Face *f) {
    Unk8002CE64_Prim *prim = D_800A30A4;
    u16 *tex;
    u32 *ot;
    s32 z;
    s16 c;
    s16 a;
    s32 r;
    s32 dx;
    s32 dz;
    SVECTOR p0;
    SVECTOR p1;
    SVECTOR p2;
    SVECTOR p3;
    SVECTOR unused;

    a = -func_80028B04((Unk8002A35C *)&D_800A3194, (Unk8002A35C *)f->v[0]);
    r = f->v[1]->vx;
    dx = (D_800854C0[(a + 0x400) & 0xFFF] * r) >> 12;
    dz = (D_800854C0[a & 0xFFF] * r) >> 12;
    p0.vx = p3.vx = f->v[0]->vx - dx;
    p0.vz = p3.vz = f->v[0]->vz + dz;
    p1.vx = p2.vx = f->v[0]->vx + dx;
    p1.vz = p2.vz = f->v[0]->vz - dz;
    p0.vy = p1.vy = f->v[2]->vy;
    p2.vy = p3.vy = f->v[0]->vy;
    D_800A326C = RotTransPers4(&p0, &p1, &p2, &p3, &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &D_800A2EFC, &D_800A3394);
    if (!(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = z = func_800293A4();
        if (z > D_800A2A22) {
            c = (0x100 - (z - D_800A2A22)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            tex = (u16 *)((u8 *)D_800A3154 + f->tex);
            prim->uv0 = tex[0];
            *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
            prim->uv2 = tex[4];
            prim->uv3 = tex[6];
            prim->clut = tex[f->clut + 14];
            prim->r0 = c;
            prim->g0 = c;
            prim->b0 = c;
            ot = D_800A32E4 + D_800A326C;
            if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                AddPrim(ot, prim);
            }
            D_800A30A4++;
        }
    }
}

typedef struct {
    u8 addr[3];
    u8 len;
    u8 r0, g0, b0, code;
    s32 xy0;
    s32 uv0;
    s32 xy1;
    s32 uv1;
    s32 xy2;
    u8 u2, v2;
    u16 pad2;
    s32 xy3;
    u8 u3, v3;
    u16 pad3;
} Unk8002FB4C_Prim;

void func_8002FB4C(Unk8002DB90_Face *f) {
    u16 *tex;
    u32 *ot;
    s32 z;
    s16 c;
    s16 a;
    s32 r;
    s32 dx;
    s32 dz;
    u8 cr;
    u8 cg;
    u8 cb;
    s16 t;
    SVECTOR p0;
    SVECTOR p1;
    SVECTOR p2;
    SVECTOR p3;
    SVECTOR unused;
    Unk8002FB4C_Prim *prim;

    prim = D_800A3374;
    a = -func_80028B04((Unk8002A35C *)&D_800A3194, (Unk8002A35C *)f->v[0]);
    r = f->v[1]->vx;
    dx = (D_800854C0[(a + 0x400) & 0xFFF] * r) >> 12;
    dz = (D_800854C0[a & 0xFFF] * r) >> 12;
    p0.vx = p3.vx = f->v[0]->vx - dx;
    p0.vz = p3.vz = f->v[0]->vz + dz;
    p1.vx = p2.vx = f->v[0]->vx + dx;
    p1.vz = p2.vz = f->v[0]->vz - dz;
    p0.vy = p1.vy = f->v[2]->vy;
    p2.vy = p3.vy = f->v[0]->vy;
    D_800A326C = RotTransPers4(&p0, &p1, &p2, &p3, &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &D_800A2EFC, &D_800A3394);
    D_800A326C = z = func_800293A4();
    if (z > D_800A2A22) {
        c = (0x100 - (z - D_800A2A22)) >> 1;
        if (c > 0x80) {
            c = 0x80;
        }
    } else {
        c = 0x80;
    }
    if (c > 0) {
        switch (f->tex / 44U) {
        case 0:
            cr = 0x40;
            cg = 0x40;
            cb = 0x40;
            break;
        case 1:
            cr = 0x40;
            cb = 0;
            cg = 0;
            break;
        case 2:
            cg = 0;
            cr = 0;
            cb = 0x40;
            break;
        case 3:
            cb = 0;
            cr = 0;
            cg = 0x40;
            break;
        default:
            cb = 0;
            cr = 0x80;
            cg = 0x40;
            cb = 0x20;
            break;
        }
        t = c << 5;
        cr = func_800296F8(0, cr, t);
        cg = func_800296F8(0, cg, t);
        cb = func_800296F8(0, cb, t);
        tex = (u16 *)((u8 *)D_800A3154 + 0xC34);
        prim->uv0 = *(s32 *)&tex[0];
        prim->uv1 = *(s32 *)&tex[10];
        *(u16 *)&prim->u2 = tex[4];
        *(u16 *)&prim->u3 = tex[6];
        prim->code = 0x2C;
        prim->len = 9;
        prim->r0 = cr;
        prim->g0 = cg;
        prim->b0 = cb;
        prim->code = (prim->code & 0xFE) | 2;
        ot = D_800A32E4 + D_800A326C;
        if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
            AddPrim(ot, prim);
        }
        prim++;
        D_800A3374 = prim;
    }
}

void func_8002FEB8(void) {
}

typedef struct {
    s16 unk0;
    s16 unk2;
} Unk80030090Pt;

typedef struct {
    Unk80030090Pt *p[3];
} Unk80030090;

extern struct Task *D_801F7D44;

typedef struct {
    Unk80030090Pt *p[4];
} Unk8002FEC0;

extern void func_8002B674();
extern void func_8002EF40();

void func_8002FEC0(Unk8002FEC0 *quad) {
    Unk80030090Pt *ref;
    s16 max;

    if (D_801F7D50.unk0 == NULL) {
        ref = (Unk80030090Pt *)D_801F7D44->vals;
    } else {
        ref = (Unk80030090Pt *)D_801F7D50.unk0->vals;
    }
    max = quad->p[0]->unk2;
    if (max < quad->p[1]->unk2) {
        max = quad->p[1]->unk2;
    }
    if (max < quad->p[2]->unk2) {
        max = quad->p[2]->unk2;
    }
    if (max < quad->p[3]->unk2) {
        max = quad->p[3]->unk2;
    }
    if (max - ref->unk2 > 0x200) {
        func_8002B674(quad);
    } else {
        func_8002E3BC((Unk8002DB90_Face *)quad);
    }
}

void func_8002FFA8(Unk8002FEC0 *quad) {
    Unk80030090Pt *ref;
    s16 max;

    if (D_801F7D50.unk0 == NULL) {
        ref = (Unk80030090Pt *)D_801F7D44->vals;
    } else {
        ref = (Unk80030090Pt *)D_801F7D50.unk0->vals;
    }
    max = quad->p[0]->unk2;
    if (max < quad->p[1]->unk2) {
        max = quad->p[1]->unk2;
    }
    if (max < quad->p[2]->unk2) {
        max = quad->p[2]->unk2;
    }
    if (max < quad->p[3]->unk2) {
        max = quad->p[3]->unk2;
    }
    if (max - ref->unk2 > 0x200) {
        func_8002EF40(quad);
    } else {
        func_8002E570((Unk8002DB90_Face *)quad);
    }
}

extern void func_8002CFBC(Unk8002DB90_Face *);

void func_80030090(Unk80030090 *tri) {
    Unk80030090Pt *ref;
    s16 max;

    if (D_801F7D50.unk0 == NULL) {
        ref = (Unk80030090Pt *)D_801F7D44->vals;
    } else {
        ref = (Unk80030090Pt *)D_801F7D50.unk0->vals;
    }
    max = tri->p[0]->unk2;
    if (max < tri->p[1]->unk2) {
        max = tri->p[1]->unk2;
    }
    if (max < tri->p[2]->unk2) {
        max = tri->p[2]->unk2;
    }
    if (max - ref->unk2 > 0x200) {
        func_8002CFBC((Unk8002DB90_Face *)tri);
    } else {
        func_8002EDA8((Unk8002DB90_Face *)tri);
    }
}

// NON_MATCHING: register allocation and scheduling
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1", func_80030154);
#else
void func_80030154(Unk8002DB90_Face *f) {
    Unk8002CE64_Prim *ft = D_800A3374;
    Unk8002B674_Prim *gt = D_800A3374;
    Unk8002B674_Prim *gt2 = gt + 1;
    u16 *tex;
    u32 *ot;
    VECTOR v;
    s32 sz[4];
    s32 d0, d1, d2, d3;
    s32 c0, c1, c2, c3;
    s32 z;

    D_800A326C = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &ft->xy0, &ft->xy1, &ft->xy3, &ft->xy2, &D_800A2EFC, &D_800A3394);
    if (!(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = func_800293A4();
        sz[0] = func_800293F0();
        z = (sz[0] + D_800A326C) >> 1;
        sz[0] = func_800293F0();
        if (sz[0] < D_800A3264) {
            func_80070F7C(&sz[0], &sz[1], &sz[2], &sz[3]);
            sz[0] >>= 3;
            sz[1] >>= 3;
            sz[2] >>= 3;
            sz[3] >>= 3;
            RotTrans(f->v[3], &v, &D_800A3394);
            d0 = v.vx;
            if (d0 < 0) {
                d0 = -d0;
            }
            d0 >>= 3;
            RotTrans(f->v[2], &v, &D_800A3394);
            d1 = v.vx;
            if (d1 < 0) {
                d1 = -d1;
            }
            d1 >>= 3;
            RotTrans(f->v[1], &v, &D_800A3394);
            d2 = v.vx;
            if (d2 < 0) {
                d2 = -d2;
            }
            d2 >>= 3;
            RotTrans(f->v[0], &v, &D_800A3394);
            d3 = v.vx;
            if (d3 < 0) {
                d3 = -d3;
            }
            d3 >>= 3;
            sz[0] = 0x80 - (D_800A3264 - sz[0]) * 2;
            sz[1] = 0x80 - (D_800A3264 - sz[1]) * 2;
            c0 = d0 + sz[0];
            c1 = d1 + sz[1];
            sz[2] = 0x80 - (D_800A3264 - sz[2]) * 2;
            sz[3] = 0x80 - (D_800A3264 - sz[3]) * 2;
            c3 = d2 + sz[2];
            c2 = d3 + sz[3];
            if (c0 > 0x40) {
                c0 = 0x40;
            } else if (c0 < 0) {
                c0 = 0;
            }
            if (c1 > 0x40) {
                c1 = 0x40;
            } else if (c1 < 0) {
                c1 = 0;
            }
            if (c2 > 0x40) {
                c2 = 0x40;
            } else if (c2 < 0) {
                c2 = 0;
            }
            if (c3 > 0x40) {
                c3 = 0x40;
            } else if (c3 < 0) {
                c3 = 0;
            }
            if (c0 + c1 + c2 + c3 == 0) {
                return;
            }
            if (c0 + c1 + c2 + c3 < 0x100) {
                gt->xy3 = ft->xy3;
                gt->xy2 = ft->xy2;
                gt->xy1 = ft->xy1;
                tex = (u16 *)((u8 *)D_800A3154 + f->tex);
                gt->xy0 = ft->xy0;
                gt->uv0 = tex[0];
                gt->uv1 = *(u32 *)(tex + 8);
                gt->uv2 = tex[4];
                gt->uv3 = tex[6];
                gt->clut = tex[12];
                *(u32 *)&gt2->r0 = *(u32 *)&gt->r0;
                gt2->xy0 = gt->xy0;
                *(u32 *)&gt2->uv0 = *(u32 *)&gt->uv0;
                *(u32 *)&gt2->r1 = *(u32 *)&gt->r1;
                gt2->xy1 = gt->xy1;
                gt2->uv1 = *(u32 *)(tex + 10);
                *(u32 *)&gt2->r2 = *(u32 *)&gt->r2;
                gt2->xy2 = gt->xy2;
                *(u32 *)&gt2->uv2 = *(u32 *)&gt->uv2;
                *(u32 *)&gt2->r3 = *(u32 *)&gt->r3;
                gt2->xy3 = gt->xy3;
                *(u32 *)&gt2->uv3 = *(u32 *)&gt->uv3;
                gt2->clut = tex[f->clut + 14];
                gt2->r0 = c0;
                gt2->g0 = c0;
                gt2->b0 = c0;
                gt2->r1 = c1;
                gt2->g1 = c1;
                gt2->b1 = c1;
                gt2->r2 = c2;
                gt2->g2 = c2;
                gt2->b2 = c2;
                gt2->r3 = c3;
                gt2->g3 = c3;
                gt2->b3 = c3;
                c0 >>= 2;
                c1 >>= 2;
                c2 >>= 2;
                c3 >>= 2;
                gt->r0 = c0;
                gt->g0 = c0;
                gt->b0 = c0;
                gt->r1 = c1;
                gt->g1 = c1;
                gt->b1 = c1;
                gt->r2 = c2;
                gt->g2 = c2;
                gt->b2 = c2;
                gt->r3 = c3;
                gt->g3 = c3;
                gt->b3 = c3;
                setlen(gt, 12);
                setcode(gt, 0x3C);
                setlen(gt2, 12);
                setcode(gt2, 0x3C);
                setSemiTrans(gt, 1);
                setSemiTrans(gt2, 1);
                ot = D_800A32E4 + D_800A326C;
                if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                    AddPrim(ot, gt2);
                }
                ot = D_800A32E4 + D_800A326C;
                if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                    AddPrim(ot, gt);
                }
                gt2++;
                D_800A3374 = gt2;
                return;
            }
        }
        tex = (u16 *)((u8 *)D_800A3154 + f->tex);
        ft->uv0 = tex[0];
        *(u32 *)&ft->uv1 = *(u32 *)(tex + 2);
        ft->uv2 = tex[4];
        ft->uv3 = tex[6];
        setlen(ft, 9);
        setcode(ft, 0x2F);
        ot = D_800A32E4 + z;
        ft->clut = tex[f->clut + 14];
        if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
            AddPrim(ot, ft);
        }
        ft++;
        D_800A3374 = ft;
    }
}
#endif

extern s16 func_800293F0(void);

void func_8003072C(Unk8002DB90_Face *f) {
    Unk8002CE64_Prim *prim = D_800A3374;
    u16 *tex;
    u32 *ot;
    s32 mid;
    s16 c;

    D_800A326C = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &D_800A2EFC, &D_800A3394);
    if (!(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = func_800293A4();
        mid = (func_800293F0() + D_800A326C) >> 1;
        if (D_800A326C > D_800A2A22) {
            c = (0x100 - (D_800A326C - D_800A2A22)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            tex = (u16 *)((u8 *)D_800A3154 + f->tex);
            prim->uv0 = tex[0];
            *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
            prim->uv2 = tex[4];
            prim->uv3 = tex[6];
            prim->clut = tex[f->clut + 14];
            prim->r0 = c;
            prim->g0 = c;
            prim->b0 = c;
            setlen(prim, 9);
            setcode(prim, 0x2E);
            ot = D_800A32E4 + mid;
            if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                AddPrim(ot, prim);
            }
            prim++;
            D_800A3374 = prim;
        }
    }
}

// NON_MATCHING: register allocation and scheduling
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1", func_800308F8);
#else
void func_800308F8(Unk8002DB90_Face *f) {
    Unk8002CE64_Prim *ft = D_800A31C4;
    Unk8002B674_Prim *gt = D_800A3374;
    Unk8002B674_Prim *gt2 = gt + 1;
    u16 *tex;
    u32 *ot;
    VECTOR v;
    s32 sz[4];
    s32 d0, d1, d2, d3;
    s32 c0, c1, c2, c3;

    D_800A326C = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &ft->xy0, &ft->xy1, &ft->xy3, &ft->xy2, &D_800A2EFC, &D_800A3394);
    if (!(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = func_800293A4();
        sz[0] = func_800293F0();
        D_800A326C = (sz[0] + D_800A326C) >> 1;
        sz[0] = func_800293F0();
        if (sz[0] < D_800A3264) {
            func_80070F7C(&sz[0], &sz[1], &sz[2], &sz[3]);
            sz[0] >>= 3;
            sz[1] >>= 3;
            sz[2] >>= 3;
            sz[3] >>= 3;
            RotTrans(f->v[3], &v, &D_800A3394);
            d0 = v.vx;
            if (d0 < 0) {
                d0 = -d0;
            }
            d0 >>= 3;
            RotTrans(f->v[2], &v, &D_800A3394);
            d1 = v.vx;
            if (d1 < 0) {
                d1 = -d1;
            }
            d1 >>= 3;
            RotTrans(f->v[1], &v, &D_800A3394);
            d2 = v.vx;
            if (d2 < 0) {
                d2 = -d2;
            }
            d2 >>= 3;
            RotTrans(f->v[0], &v, &D_800A3394);
            d3 = v.vx;
            if (d3 < 0) {
                d3 = -d3;
            }
            d3 >>= 3;
            sz[0] = 0x80 - (D_800A3264 - sz[0]) * 2;
            sz[1] = 0x80 - (D_800A3264 - sz[1]) * 2;
            c0 = d0 + sz[0];
            c1 = d1 + sz[1];
            sz[2] = 0x80 - (D_800A3264 - sz[2]) * 2;
            sz[3] = 0x80 - (D_800A3264 - sz[3]) * 2;
            c3 = d2 + sz[2];
            c2 = d3 + sz[3];
            if (c0 > 0x80) {
                c0 = 0x80;
            } else if (c0 < 0) {
                c0 = 0;
            }
            if (c1 > 0x80) {
                c1 = 0x80;
            } else if (c1 < 0) {
                c1 = 0;
            }
            if (c2 > 0x80) {
                c2 = 0x80;
            } else if (c2 < 0) {
                c2 = 0;
            }
            if (c3 > 0x80) {
                c3 = 0x80;
            } else if (c3 < 0) {
                c3 = 0;
            }
            if (c0 + c1 + c2 + c3 == 0) {
                return;
            }
            if (c0 + c1 + c2 + c3 < 0x200) {
                gt->xy3 = ft->xy3;
                gt->xy2 = ft->xy2;
                gt->xy1 = ft->xy1;
                tex = (u16 *)((u8 *)D_800A3154 + f->tex);
                gt->xy0 = ft->xy0;
                gt->uv0 = tex[0];
                gt->uv1 = *(u32 *)(tex + 8);
                gt->uv2 = tex[4];
                gt->uv3 = tex[6];
                gt->r0 = c0;
                gt->g0 = c0;
                gt->b0 = c0;
                gt->r1 = c1;
                gt->g1 = c1;
                gt->b1 = c1;
                gt->r2 = c2;
                gt->g2 = c2;
                gt->b2 = c2;
                gt->r3 = c3;
                gt->g3 = c3;
                gt->b3 = c3;
                gt->clut = tex[12];
                *(u32 *)&gt2->r0 = *(u32 *)&gt->r0;
                gt2->xy0 = gt->xy0;
                *(u32 *)&gt2->uv0 = *(u32 *)&gt->uv0;
                *(u32 *)&gt2->r1 = *(u32 *)&gt->r1;
                gt2->xy1 = gt->xy1;
                gt2->uv1 = *(u32 *)(tex + 10);
                *(u32 *)&gt2->r2 = *(u32 *)&gt->r2;
                gt2->xy2 = gt->xy2;
                *(u32 *)&gt2->uv2 = *(u32 *)&gt->uv2;
                *(u32 *)&gt2->r3 = *(u32 *)&gt->r3;
                gt2->xy3 = gt->xy3;
                *(u32 *)&gt2->uv3 = *(u32 *)&gt->uv3;
                gt2->clut = tex[f->clut + 14];
                setlen(gt, 12);
                setcode(gt, 0x3C);
                setlen(gt2, 12);
                setcode(gt2, 0x3C);
                setSemiTrans(gt, 1);
                setSemiTrans(gt2, 1);
                ot = D_800A32E4 + D_800A326C;
                if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                    AddPrim(ot, gt2);
                }
                ot = D_800A32E4 + D_800A326C;
                if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                    AddPrim(ot, gt);
                }
                gt2++;
                D_800A3374 = gt2;
                return;
            }
        }
        tex = (u16 *)((u8 *)D_800A3154 + f->tex);
        ft->uv0 = tex[0];
        *(u32 *)&ft->uv1 = *(u32 *)(tex + 2);
        ft->uv2 = tex[4];
        ft->uv3 = tex[6];
        ot = D_800A32E4 + D_800A326C + 20;
        ft->clut = tex[f->clut + 14];
        if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
            AddPrim(ot, ft);
        }
        D_800A31C4++;
    }
}
#endif

void func_80030EA4(Unk8002DB90_Face *f) {
    Unk8002CE64_Prim *prim = D_800A30A4;
    u16 *tex;
    u32 *ot;
    s32 mid;
    s16 c;

    D_800A326C = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &D_800A2EFC, &D_800A3394);
    if (!(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = func_800293A4();
        mid = (func_800293F0() + D_800A326C) >> 1;
        if (D_800A326C > D_800A2A22) {
            c = (0x100 - (D_800A326C - D_800A2A22)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            tex = (u16 *)((u8 *)D_800A3154 + f->tex);
            prim->uv0 = tex[0];
            *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
            prim->uv2 = tex[4];
            prim->uv3 = tex[6];
            prim->clut = tex[f->clut + 14];
            prim->r0 = c;
            prim->g0 = c;
            prim->b0 = c;
            ot = D_800A32E4 + mid + 20;
            if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                AddPrim(ot, prim);
            }
            D_800A30A4++;
        }
    }
}


typedef struct {
    s16 v[3];
} Unk800A2A80;

extern Unk800A2A80 D_800A2A80;
extern volatile u16 D_800A3144[];
extern volatile u16 D_800A32AC[];
extern volatile u16 D_800A3146;
extern volatile u16 D_800A32AE;
extern void func_800207DC();
extern void func_8002076C(void);
extern u16 func_8005AB1C();

void func_80031070(void) {
    s16 config = 0;
    Unk800A2A80 unused = D_800A2A80;

    if (D_800A2F0C == 11) {
        config = D_800A350C->players[D_800A350C->unk1780].unk5;
    }
    func_800207DC();
    func_8002076C();
    D_800A32AC[0] = func_8005AB1C((s16)D_800A3144[0], config);
    D_800A343C[0] = func_8005AB1C((s16)D_800A343C[0], config);
    D_800A32AE = D_800A3146;
    if (D_800A343C[0] & 0x100) {
        D_800A2A1C += 0x2000;
    }
    if ((s16)D_800A2A1C < 0) {
        D_800A2A1C = 0x1EFF;
    }
}

typedef struct {
    Unk8002A35C pos;
    u8 pad6[2];
    Unk8002A35C prev;
    u8 padE[4];
    s16 unk12;
    u8 pad14[0xE];
    s16 unk22;
    u8 pad24[0x18];
    s32 unk3C;
    s32 unk40;
    s32 unk44;
    u8 pad48[4];
    s16 unk4C;
    s16 unk4E;
    s16 unk50;
    u8 pad52[0x12];
    Anim anim;
    u8 pad84[0x50];
    s16 unkD4;
} Unk80045EF4;

extern void func_80039518(Unk80045EF4 *obj);

void func_800311AC(Unk80045EF4 *obj) {
    SVECTOR unused[2];

    func_80039518(obj);
    obj->pos.x += obj->unk3C;
    obj->pos.y += obj->unk40;
    obj->pos.z += obj->unk44;
}

typedef struct {
    s16 x;
    s16 pad2;
    s16 z;
    char pad6[0xBE];
    s16 cell;
} Unk80031200;

extern Grid D_800A79F0;

void func_80031200(Unk80031200 *p) {
    s16 x = p->x + (D_800A79F0.x << 9);
    s16 z = p->z + (D_800A79F0.z << 9);

    p->cell = x / 1024 + (z / 1024) * 32;
}

typedef struct {
    Unk8002A35C pos;
    u8 pad6[0xC];
    u16 unk12;
} Unk80031264_Target;

extern s32 D_800A2FBC;
extern Unk8002A35C *D_800A3534;

void func_80031264(Unk8002A35C *from) {
    Unk80031264_Target *target;
    s32 dist;
    s32 angle;

    if (D_801F7D50.unk0 != NULL) {
        target = (Unk80031264_Target *)D_801F7D50.unk0->vals;
        if (from != &target->pos) {
            dist = func_8002A35C(from, &target->pos);
            if (dist < D_800A2FBC) {
                angle = (func_80028B04(from, &target->pos) - target->unk12) << 20 >> 20;
                if (angle < 0) {
                    angle = -angle;
                }
                if (angle < 0x60) {
                    D_800A2FBC = dist;
                    D_800A3534 = from;
                }
            }
        }
    }
}

typedef struct {
    s16 x, y, z;
    char pad6[4];
    s16 fA;
    char padC[0xC];
    s32 f18;
    s16 f1C;
    char pad1E[2];
    s32 f20;
    char pad24[6];
    short f2A;
    short f2C;
} Obj;

typedef struct {
    SVECTOR rot;
    u8 pad8[0xA];
    s16 unk12;
    u8 pad14[4];
} Unk80045164_Model;

typedef struct {
    void *unk0;
    void *unk4;
    u8 pad8[4];
    s16 unkC;
    s16 unkE;
    u8 pad10[0xC];
    s16 unk1C;
} Unk80045164_54;

typedef struct Unk80045164 {
    Unk8002A35C pos;
    u8 pad6[0xA];
    Unk80045164_Model model;
    s16 unk28;
    u8 pad2A[2];
    s16 state;
    s16 unk2E;
    u8 pad30[0x24];
    Unk80045164_54 *unk54;
    s16 unk58;
    s16 unk5A;
    s16 unk5C;
    s16 unk5E;
    s16 unk60;
    s16 unk62;
    Anim anim;
    u8 pad84[0x10];
    Obj unk94;
    u8 padC4[6];
    u8 unkCA;
    u8 padCB[9];
    s16 unkD4;
    s16 unkD6;
    s16 unkD8;
    s16 unkDA;
    u8 padDC[8];
    s16 unkE4;
    u8 padE6[2];
    s16 unkE8;
    s16 unkEA;
    s16 unkEC;
    s16 unkEE;
    s16 unkF0;
    s16 unkF2;
    s16 unkF4;
    u8 padF6[0xC];
    s16 unk102;
    u8 pad104[0xC];
    s16 unk110;
    u8 pad112[2];
    s16 unk114;
    u8 unk116;
    u8 pad117;
    s16 unk118;
    u8 pad11A[2];
    s16 unk11C;
    u8 pad11E[6];
    struct Task *unk124;
    s16 unk128;
    u8 pad12A[0x22];
    s16 unk14C;
    u8 pad14E[6];
    s16 unk154;
    s16 unk156;
    s16 unk158;
    s16 unk15A;
    s16 unk15C;
    s16 unk15E;
    s16 unk160;
    s16 unk162;
} Unk80045164;

extern u8 *D_800A2FAC;
extern s16 D_801C1F00;
extern s16 D_801C1EDA;
extern s16 func_8002501C(void *obj, void *model, s16 fade, s32 arg3, Anim *anim);
extern void AddPrims(void *ot, void *p0, void *p1);
extern void func_80031ED0(SVECTOR *pos, SVECTOR *rot, s16 color);
extern s16 func_800290D4(s16 a, s16 b);
extern void func_800430AC(Obj *o, s16);

void func_80031320(Unk80045164 *obj) {
    SVECTOR unused[2];
    s16 n;
    u32 *ot;

    if (obj->state == 8 || obj->state == 4) {
        n = func_8002501C(obj, &obj->model, 0xFFF, 0, &obj->anim);
    } else {
        n = func_8002501C(obj, &obj->model, 0xFFF, 1, &obj->anim);
    }
    if (D_800A326C > 8 && n >= 8) {
        if (D_801C1F00 != 0) {
            func_80031ED0((SVECTOR *)obj, (SVECTOR *)&obj->model, obj->unk28);
        } else {
            ot = D_800A32E4 + D_800A326C;
            if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                AddPrims(ot, D_800A2FAC + 0x14, D_800A2FAC);
            }
        }
        obj->unk156 = func_800290D4(obj->unkF4, obj->unk156);
        func_80031264(&obj->pos);
        if (D_801C1EDA != 0) {
            func_800430AC(&obj->unk94, 0);
        }
        obj->unk154 = 0;
    } else {
        obj->unk154 = 1;
    }
}

typedef struct {
    s16 x, y, z;
    u8 pad6[2];
    s16 unk8;
    s16 unkA;
    s16 unkC;
    u8 padE[2];
    s16 unk10;
    s16 unk12;
    s16 unk14;
    u8 pad16[2];
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    u8 pad24[4];
    s16 unk28;
    u8 pad2A[2];
    s16 hit;
    u8 pad2E[4];
    s16 floor;
    s16 unk34;
    u8 unk36;
    u8 pad37;
} Unk800436E4_Probe;

void func_80041C48(Unk800436E4_Probe *probe);
void func_80042570(Unk800436E4_Probe *probe);

typedef struct {
    s16 x, y, z;
    u8 pad6[0x8E];
    Unk800436E4_Probe probe;
    u8 padCC[0x88];
    s16 unk154;
} Unk8003146C;

void func_80041104();

void func_8003146C(Unk8003146C *obj) {
    obj->probe.unk34 = 0;
    obj->probe.unk28 = 0;
    if (obj->unk154 == 0) {
        func_80042570(&obj->probe);
    }
    func_80041C48(&obj->probe);
    if (obj->probe.hit != 0) {
        obj->x += obj->probe.unk10;
        obj->z += obj->probe.unk14;
    }
    obj->probe.hit = 0;
    obj->probe.x = obj->x;
    obj->probe.y = obj->y;
    obj->probe.z = obj->z;
    func_80041104(obj);
}

typedef struct {
    s16 x, y, z;
    u8 pad6[0x4A];
    s16 unk50;
    u8 pad52[0x42];
    Unk800436E4_Probe probe;
} Unk80031500;

void func_80031500(Unk80031500 *obj) {
    obj->probe.unk34 = 0;
    obj->probe.unk28 = 0;
    obj->probe.hit = 0;
    func_80042570(&obj->probe);
    func_80041C48(&obj->probe);
    if (obj->probe.hit != 0) {
        obj->probe.hit = 0;
        obj->x += obj->probe.unk10;
        obj->z += obj->probe.unk14;
        obj->probe.unk10 = 0;
        obj->probe.unk12 = 0;
        obj->probe.unk14 = 0;
        obj->unk50 >>= 1;
    }
    obj->probe.x = obj->x;
    obj->probe.y = obj->y;
    obj->probe.z = obj->z;
}

typedef struct {
    u8 pad0[0x12];
    s16 unk12;
    u8 pad14[0x1C];
    s16 unk30;
    u8 pad32[6];
    void *unk38;
    u8 pad3C[0x10];
    s16 unk4C;
    u8 pad4E[2];
    s16 unk50;
    u8 pad52[0x7A];
    s16 unkCC;
    s16 unkCE;
} Unk800315B0;

s32 func_800437C8(s32 value, s32 target, s32 step);

void func_800315B0(Unk800315B0 *obj) {
    if (obj->unk30 == 0) {
        if (obj->unkCE < 0x20) {
            obj->unkCE = func_800437C8(obj->unkCE, 0x20, 8);
        } else {
            obj->unkCE = func_800437C8(obj->unkCE, 0x40, 2);
        }
    }
}

void func_80031614(Unk800315B0 *obj) {
    if (obj->unk30 == 0) {
        if (obj->unkCE > -0x20) {
            obj->unkCE = func_800437C8(obj->unkCE, -0x20, 8);
        } else {
            obj->unkCE = func_800437C8(obj->unkCE, -0x40, 2);
        }
    }
}

void func_80031678(Unk800315B0 *obj) {
    if (obj->unk30 == 0) {
        obj->unk50 = func_800437C8(obj->unk50, 0, 0x30);
        obj->unk4C = func_800437C8(obj->unk4C, 0, 0x80);
    }
}

extern u8 D_8008011C[];

void func_800316CC(Unk800315B0 *obj) {
    obj->unk38 = D_8008011C;
    if (obj->unk30 == 0) {
        obj->unk50 = func_800437C8(obj->unk50, 0, 0x30);
        obj->unk4C = func_800437C8(obj->unk4C, 0, 0x80);
    }
}

void func_80031728(Unk800315B0 *obj) {
    obj->unk50 = func_800437C8(obj->unk50, -0x40, 0x20);
}

void func_8003175C(Unk800315B0 *obj) {
    if (obj->unk50 < 0x40) {
        obj->unk50 = func_800437C8(obj->unk50, 0x40, 0x18);
    } else {
        obj->unk50 = func_800437C8(obj->unk50, 0x60, 2);
    }
}

extern s16 func_80043814(s32 from, s32 to, s32 step);

void func_800317B0(Unk800315B0 *obj) {
    obj->unk12 = func_80043814(obj->unk12, obj->unkCC, 0x80);
    if (obj->unk12 == obj->unkCC) {
        obj->unk38 = D_8008011C;
    }
}

typedef struct {
    s16 x, y, z;
    u8 pad6[0xC];
    s16 unk12;
    u8 pad14[0x1A];
    s16 unk2E;
    s16 unk30;
    u8 pad32[0x32];
    Anim anim;
    u8 pad84[0x42];
    s16 unkC6;
    u8 padC8[6];
    s16 unkCE;
    u8 padD0[0x24];
    s16 unkF4;
} Unk80031AB8;

extern u16 D_8007C42C[];
extern u16 D_800A2A24;

void func_80031804(s16 i) {
    D_8007C42C[i] = D_800A2A24;
}

typedef struct {
    u8 pad0[0xF0];
    s16 unkF0;
    u8 padF2[2];
    s16 unkF4;
    s16 unkF6;
    u8 padF8[0x5E];
    s16 unk156;
} Unk80031828;

extern volatile u16 D_800A32AC[];
extern void func_80051778(s16 id, s16 flag);

void func_80031828(Unk80031828 *p) {
    u16 pressed = D_800A32AC[0];
    u16 held = D_800A343C[0];

    if (pressed & 0x1000) {
        func_80031804(0xB);
    }
    if (pressed & 0x20) {
        func_80031804(9);
    }
    if (pressed & 0x1000) {
        func_80031804(1);
    }
    if (pressed & 0x8000) {
        func_80031804(3);
    }
    if (pressed & 0x2000) {
        func_80031804(4);
    }
    if (pressed & 0x4000) {
        func_80031804(0xF);
    }
    if (pressed & 0x2000) {
        func_80031804(0x11);
    }
    if (pressed & 0x8000) {
        func_80031804(0x10);
    }
    switch (p->unkF4) {
    case 1:
        if ((held & 0x80) && p->unkF0 >= 3) {
            func_80031804(5);
            p->unkF0 = 0;
            p->unk156 = -1;
        }
        break;
    case 2:
    case 5:
        if ((pressed & 0x80) && p->unkF0 >= 0x1F) {
            func_80031804(5);
            p->unkF0 = 0;
            p->unkF6--;
        }
        break;
    case 3:
        if ((pressed & 0x80) && p->unkF0 >= 3) {
            func_80031804(5);
            p->unkF0 = 0;
            p->unkF6--;
        }
        break;
    case 4:
    case 6:
        if ((pressed & 0x80) && p->unkF0 >= 6) {
            func_80031804(5);
            p->unkF0 = 0;
            p->unkF6--;
        }
        break;
    }
    if (p->unkF6 == 0) {
        if (p->unkF4 != 1) {
            func_80051778(1, -1);
        }
        p->unkF4 = 1;
    }
    if (++p->unkF0 > 0x78) {
        p->unkF0 = 0x78;
    }
    if (pressed & 0x10) {
        func_80031804(6);
    }
    func_80031804(0xA);
}

void func_80031A5C(Unk80031AB8 *obj) {
    u16 *e = (u16 *)D_800A353C[obj->anim.id].p;

    if (obj->unk30 == 0) {
        obj->unk2E = 200;
        func_80024DA8(&obj->anim, 0x12, e[10], 0xB8, 1);
    }
}

extern u16 D_8007C432;
extern u16 D_8007C434;
extern u16 D_800A2A24;
extern const s16 D_8007C560[];
extern s16 func_80023E80(void *obj, s32 *a, s32 *b);

void func_80031AB8(Unk80031AB8 *obj) {
    u16 *e = (u16 *)D_800A353C[obj->anim.id].p;
    s32 tmp;
    s16 floor;

    if (D_8007C432 != D_800A2A24 && D_8007C434 != D_800A2A24) {
        obj->unkCE = func_800437C8(obj->unkCE, 0, 0x10);
    }
    obj->unk12 += obj->unkCE;
    obj->y += obj->unk2E;
    if (obj->unk30 != 0) {
        if (obj->anim.time < e[10]) {
            obj->anim.unk6 = 0xB8;
        } else {
            obj->anim.unk6 = 0x2E;
        }
        if (obj->anim.time >= e[11]) {
            obj->anim.time = e[11];
        }
    }
    obj->unk2E = func_800437C8(obj->unk2E, -0x1F4, 0x18);
    floor = obj->unkC6;
    if (floor == -1) {
        floor = func_80023E80(obj, &tmp, &tmp);
    }
    if (floor >= obj->y) {
        if (obj->unk30 != 0) {
            func_80024DA8(&obj->anim, D_8007C560[obj->unkF4], 0, 0xA4, 4);
        }
        obj->unk2E = 0;
        obj->y = floor;
        obj->unk30 = 0;
    } else if (obj->y - floor > 0x100) {
        obj->unk30++;
    }
    obj->unkC6 = -1;
}

typedef struct {
    SVECTOR v[27];
} AnimFrame;

typedef struct {
    s32 len;
    s32 count;
    u32 step;
    s32 scale;
    s32 unk10;
    s32 unk14;
    AnimFrame frames[1];
} AnimInfo;

s16 func_80031C58(Anim *anim) {
    AnimInfo *info = (AnimInfo *)D_800A353C[anim->id].p;
    s16 t;
    s16 len;
    s16 frame;
    s16 from;
    s16 to;
    s16 a;
    s16 wrap;

    t = ABS((s32)(anim->time % info->len));
    frame = t / info->step;
    D_800A2EFC = (t % info->step) * info->scale >> 12;
    if (frame == 0) {
        from = 0;
        to = info->frames[0].v[26].vz;
    } else {
        from = info->frames[frame - 1].v[26].vz;
        to = info->frames[frame].v[26].vz;
    }
    a = func_800296F8(from, to, D_800A2EFC);
    t = anim->time + anim->unk6;
    len = info->len;
    if (t > len) {
        wrap = info->frames[info->count - 1].v[26].vz;
        t = t - len;
    } else if (t < 0) {
        wrap = -info->frames[info->count - 1].v[26].vz;
        t = len + t;
    } else {
        wrap = 0;
    }
    frame = t / info->step;
    D_800A2EFC = (t % info->step) * info->scale >> 12;
    if (frame == 0) {
        from = 0;
        to = info->frames[0].v[26].vz;
    } else {
        from = info->frames[frame - 1].v[26].vz;
        to = info->frames[frame].v[26].vz;
    }
    return a - (wrap + func_800296F8(from, to, D_800A2EFC));
}

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    s16 x1, y1;
} LINE_F2;

extern SVECTOR D_800A3194;
extern SVECTOR D_800A349C;
extern MATRIX D_801C0B64;
extern VECTOR D_801C1EC4;
extern MATRIX D_801FB868;
extern void PushMatrix(void);
extern void PopMatrix(void);
extern void LoadAverageShort12(SVECTOR *v0, SVECTOR *v1, s32 p0, s32 p1, SVECTOR *v2);
extern MATRIX *RotMatrix(SVECTOR *r, MATRIX *m);
extern MATRIX *MulMatrix2(MATRIX *m0, MATRIX *m1);
extern s32 RotTransPers(SVECTOR *v0, s32 *sxy, s32 *p, s32 *flag);
extern void SetLineF2(LINE_F2 *p);

void func_80031ED0(SVECTOR *pos, SVECTOR *rot, s16 color) {
    LINE_F2 *line = D_800A3374;
    u32 *ot;
    s16 i;
    s16 c;
    u8 unused[0x48];

    PushMatrix();
    rot->vy = -rot->vy + 0x800;
    LoadAverageShort12(pos, &D_800A3194, 0x1000, -0x1000, &D_800A349C);
    ApplyMatrix(&D_801C0B64, &D_800A349C, &D_801C1EC4);
    RotMatrix(rot, &D_801FB868);
    MulMatrix2(&D_801C0B64, &D_801FB868);
    SetRotMatrix(&D_801FB868);
    func_80070C9C(&D_801FB868, &D_801C1EC4);
    SetTransMatrix(&D_801FB868);
    rot->vy -= 0x800;
    rot->vy = -rot->vy;
    for (i = 0; i < 26; i += 2) {
        D_800A326C = RotTransPers((SVECTOR *)D_800A351C + i, (s32 *)&line->x0, &D_800A2EFC, &D_800A3394) >> 1;
        D_800A326C = ((RotTransPers((SVECTOR *)D_800A351C + (i + 1), (s32 *)&line->x1, &D_800A2EFC, &D_800A3394) >> 1) + D_800A326C) >> 1;
        if (D_800A326C > D_800A2A22) {
            c = (0x100 - (D_800A326C - D_800A2A22)) >> 1;
            if (c > 0x7F) {
                c = 0x7F;
            }
        } else {
            c = 0x7F;
        }
        if (c > 0) {
            c <<= 1;
            SetLineF2(line);
            switch (color) {
            case 0:
                line->r0 = c;
                line->g0 = c;
                line->b0 = c;
                break;
            case 4:
                line->r0 = 0;
                line->g0 = 0;
                line->b0 = c;
                break;
            case 20:
                line->r0 = c;
                line->g0 = c;
                line->b0 = 0;
                break;
            default:
                line->r0 = c;
                line->g0 = 0;
                line->b0 = 0;
                break;
            }
            ot = D_800A32E4 + D_800A326C;
            if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                AddPrim(ot, line++);
            }
        }
    }
    D_800A3374 = line;
    PopMatrix();
}

typedef struct {
    SVECTOR *v[4];
    u16 unk10;
    u16 unk12;
} Unk8003219C_Face;

typedef struct {
    u8 pad0[0xC];
    s32 nfaces;
    s32 nverts;
    Unk8003219C_Face faces[1];
} Unk8003219C_Src;

typedef struct {
    SVECTOR *verts;
    s16 nverts;
    s16 nfaces;
    Unk8003219C_Face faces[1];
} Unk8003219C_Dst;

extern s16 D_801D72F0[];
s32 func_80028B04(Unk8002A35C *a, Unk8002A35C *b);
extern Unk8002A35C D_800A2A10;

void *func_8003219C(void *src, void *dst) {
    Unk8003219C_Src *m = src;
    Unk8003219C_Dst *out = dst;
    Unk8003219C_Face *f;
    Unk8003219C_Face *sf;
    s32 n;
    s32 nv;
    SVECTOR *v;
    SVECTOR *sv;
    s32 idx;

    dst = (u8 *)dst + 8;
    n = m->nfaces;
    nv = m->nverts;
    v = (SVECTOR *)((Unk8003219C_Face *)dst + n);
    f = dst;
    sf = m->faces;
    out->verts = v;
    out->nverts = nv;
    out->nfaces = n;
    while (n--) {
        *f = *sf;
        idx = (s32)f->v[0];
        f->v[0] = &v[idx];
        idx = (s32)f->v[1];
        f->v[1] = &v[idx];
        idx = (s32)f->v[2];
        f->v[2] = &v[idx];
        idx = (s32)f->v[3];
        if (idx != -1) {
            f->v[3] = &v[idx];
        }
        f->unk12 |= 0x300;
        f->unk10 *= 44;
        D_801D72F0[f->unk12 & 0x1F]++;
        f++;
        sf++;
    }
    sv = (SVECTOR *)sf;
    while (nv--) {
        *v = *sv;
        v->pad = func_80028B04((Unk8002A35C *)v, &D_800A2A10);
        v++;
        sv++;
    }
    return v;
}

typedef struct {
    SVECTOR pos;
    SVECTOR rot;
    VECTOR scale;
    u8 *data;
} Unk80032344;

extern s16 D_800A3224;
extern void (*D_8007FF9C[])(Unk80032344_Face *f);
extern void (*D_8008001C[])(Unk80032344_Face *f);
extern void func_80022D60();

s32 func_80032344(Unk80032344 *obj, s16 mode) {
    Unk80032344_Face *f = (Unk80032344_Face *)(obj->data + 8);
    s16 xy[2];

    PushMatrix();
    LoadAverageShort12(&obj->pos, &D_800A3194, 0x1000, -0x1000, &D_800A349C);
    ApplyMatrix(&D_801C0B64, &D_800A349C, &D_801C1EC4);
    RotMatrix(&obj->rot, &D_801FB868);
    ScaleMatrix(&D_801FB868, &obj->scale);
    MulMatrix2(&D_801C0B64, &D_801FB868);
    SetRotMatrix(&D_801FB868);
    func_80070C9C(&D_801FB868, &D_801C1EC4);
    SetTransMatrix(&D_801FB868);
    if (mode != 2 || D_800A3224 == 0) {
        D_800A326C = RotTransPers((SVECTOR *)&D_800A2A10, (s32 *)xy, &D_800A2EFC, &D_800A3394) >> 1;
        if ((u32)(D_800A326C - 0x20) >= 0x960 || (u16)(xy[0] + 0x8C) >= 0x259 || (u16)(xy[1] + 0x50) >= 0x245) {
            PopMatrix();
            return 0;
        }
    }
    switch (mode) {
    case 0:
        do {
            D_8008001C[f->flags & 0x1F](f);
        } while (!((f++)->flags & 0x80));
        break;
    case 1:
        do {
            D_8007FF9C[f->flags & 0x1F](f);
        } while (!((f++)->flags & 0x80));
        break;
    case 2:
        do {
            func_80022D60(f);
        } while (!((f++)->flags & 0x80));
        break;
    }
    D_800A3224 = 0;
    PopMatrix();
    return -1;
}

typedef struct Unk800584A4 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 pad6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 padE;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 pad1C;
    s32 unk20;
    s16 unk24;
    s16 unk26;
    u16 unk28;
    s16 unk2A;
    s16 unk2C;
    s16 unk2E;
    s16 unk30;
    u8 pad32[2];
    s16 unk34;
    u8 pad36[2];
    s16 unk38;
    u8 pad3A[2];
    s16 unk3C;
    s16 unk3E;
    s16 unk40;
    s16 unk42;
    s16 unk44;
    s16 unk46;
    s16 unk48;
    s16 unk4A;
    s16 unk4C;
    u8 pad4E[2];
    s16 unk50;
    u8 pad52[2];
    s16 unk54;
    u8 pad56[2];
    s16 unk58;
    s16 unk5A;
    s16 unk5C;
    u8 pad5E[4];
    s16 unk62;
    u8 pad64[0xC];
    s16 unk70;
    s16 unk72;
    s16 unk74;
    s16 unk76;
    u8 pad78[4];
    s16 unk7C;
    s16 unk7E;
    s16 unk80;
    u8 pad82[2];
    s16 unk84;
    s16 unk86;
    s16 unk88;
    u8 pad8A[2];
    s16 unk8C;
    s16 unk8E;
    s16 unk90;
    u8 pad92[2];
    s32 unk94;
    s32 unk98;
    s32 unk9C;
    u8 padA0[6];
    s16 unkA6;
    s16 unkA8;
    u8 padAA[2];
    s16 unkAC;
    u8 padAE[4];
    u8 unkB2;
    u8 padB3;
} Unk800584A4;

extern Unk800584A4 *D_800A3564;

typedef struct {
    u8 pad0[8];
    u8 unk8;
    u8 pad9;
    s16 unkA;
} Unk800325DC_Self;

typedef struct {
    s16 unk0;
    s16 pad2;
    s32 unk4;
    s16 unk8;
    u8 padA[0x2A];
    s16 unk34;
} Unk800308F8;

extern void func_80030154();
extern void func_80032A68(Unk800584A4 *obj);

void func_800325DC(void *arg0, void *arg1, Unk800325DC_Self *self) {
    Unk800584A4 *obj = &D_800A3564[self->unkA];
    Unk800308F8 *part = (Unk800308F8 *)&obj->unk2C;
    Unk800308F8 *first = part;
    s16 limit;
    s16 hit;

    switch (obj->unk62) {
    case 0:
        limit = 1;
        break;
    case 1:
        limit = 15;
        break;
    default:
        limit = 10000;
        break;
    }
    if (obj->unk2A != 0) {
        hit = 0;
        if (obj->unkA6 < 0) {
            obj->unkA6 = 0;
        } else if (obj->unkA6 >= limit) {
            func_80032A68(obj);
            hit = -1;
        }
        if (hit == 0) {
            func_80042538((Obj *)&obj->unk7C);
        }
        if (self->unk8 == 0) {
            func_80030154(part);
        } else {
            func_8003072C((Unk8002DB90_Face *)part);
        }
    }
    obj++;
    if (first->unk34 == -1 && obj->unk2A != 0) {
        hit = 0;
        if (obj->unkA6 < 0) {
            obj->unkA6 = 0;
        } else if (obj->unkA6 >= limit) {
            func_80032A68(obj);
            hit = -1;
        }
        part = (Unk800308F8 *)&obj->unk2C;
        if (hit == 0) {
            func_80042538((Obj *)&obj->unk7C);
        }
        if (self->unk8 == 0) {
            func_80030154(part);
        } else {
            func_8003072C((Unk8002DB90_Face *)part);
        }
    }
}

typedef struct {
    s16 unk0;
    u8 pad2[2];
    s16 unk4;
    u8 pad6[0x16];
} Unk800A7A28;

extern Unk800A7A28 D_800A7A28[];
extern void func_800308F8();
extern void func_80033918(Unk800584A4 *obj, Unk800A7A28 *info);

void func_80032770(void *arg0, void *arg1, Unk800325DC_Self *self) {
    Unk800584A4 *obj = &D_800A3564[self->unkA];
    Unk800308F8 *part = (Unk800308F8 *)&obj->unk2C;
    Unk800308F8 *first = part;
    s16 limit;
    s16 hit;

    if (obj->unk2A == 0) {
        return;
    }
    switch (obj->unk62) {
    case 0:
        limit = 1;
        break;
    case 1:
        limit = 15;
        break;
    default:
        limit = 10000;
        break;
    }
    hit = 0;
    if (obj->unkA6 < 0) {
        obj->unkA6 = 0;
    } else if (obj->unkA6 >= limit) {
        func_80033918(obj, &D_800A7A28[obj->unkB2]);
        hit = -1;
    }
    if (hit == 0) {
        func_80042538((Obj *)&obj->unk7C);
    }
    if (self->unk8 == 0) {
        func_800308F8(part);
    } else {
        func_80030EA4((Unk8002DB90_Face *)part);
    }
    if (first->unk34 == -1) {
        part = (Unk800308F8 *)&obj[1].unk2C;
        if (self->unk8 == 0) {
            func_800308F8(part);
        } else {
            func_80030EA4((Unk8002DB90_Face *)part);
        }
    }
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 pad6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 padE;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 pad1C;
    s32 unk20;
    u8 pad24[6];
    s16 unk2A;
    s16 unk2C;
    s16 unk2E;
    s16 unk30;
    s16 unk32;
    s16 unk34;
    s16 unk36;
    s16 unk38;
    s16 unk3A;
    SVECTOR *unk3C[4];
    u8 pad4C[4];
    SVECTOR unk50[4];
    u8 pad70[0xC];
    s16 unk7C;
    s16 unk7E;
    s16 unk80;
    u8 pad82[4];
    s16 unk86;
    u8 pad88[4];
    s16 unk8C;
    s16 unk8E;
    s16 unk90;
    u8 pad92[2];
    s32 unk94;
    s32 unk98;
    s32 unk9C;
    u8 padA0[6];
    s16 unkA6;
    s16 unkA8;
    u8 padAA[6];
    s16 unkB0;
} Unk80033490;

extern s16 func_80050974(SVECTOR *pos, s32 arg1);
extern s16 func_800508F0(SVECTOR *pos);
extern s32 func_8004FB78(s32 *params);
void func_800335F0(Unk80033490 *obj, s16 speed);
void func_8004DE24(Unk80032344 *obj, s16 arg1);
void func_80042538(Obj *o);

void func_800328C0(s32 a0, s32 a1, Unk800584A4 *src) {
    Unk800584A4 *obj = &D_800A3564[src->unkA];
    s32 params[6];
    SVECTOR unused;
    s32 s;
    s32 c;

    if (obj->unk2A == 0) {
        return;
    }
    if (obj->unkA6 < 0) {
        obj->unkA6 = 0;
    }
    if (obj->unkA8 != 0 && obj->unkA6 == 0) {
        func_800335F0((Unk80033490 *)obj, 0x59);
    }
    s = (D_800854C0[obj->unkA & 0xFFF] * 16) >> 8;
    c = (D_800854C0[(obj->unkA + 0x400) & 0xFFF] * 16) >> 8;
    if (obj->unkA6 >= 16) {
        params[0] = 0x1E;
        params[1] = func_80050974((SVECTOR *)obj, 0x3FFF);
        params[2] = func_800508F0((SVECTOR *)obj) * 4;
        params[3] = 0x200;
        params[4] = 0;
        params[5] = 0;
        func_8004FB78(params);
        func_8004DE24((Unk80032344 *)obj, 0x10);
        obj->unk2A = 0;
    }
    obj->unk7C = obj->unk0 + c;
    obj->unk80 = obj->unk4 - s;
    obj->unk86 = obj->unkA;
    func_80042538((Obj *)&obj->unk7C);
    D_800A32E4 -= 25;
    func_80032344((Unk80032344 *)obj, 1);
    D_800A32E4 += 25;
}

typedef struct {
    SVECTOR pos;
    SVECTOR v[48];
    SVECTOR d[48];
    s16 timer;
    u8 hits[16];
    u16 frame;
} Unk80032FD8;

// NON_MATCHING: register allocation and scheduling
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1", func_80032A68);
#else
typedef struct {
    s16 a, b, c;
    u8 hit;
    u8 pad;
} Unk80032A68_Tri;

extern Unk80032A68_Tri D_80080594[];
extern void func_80032FD8(void);
extern void func_80056ADC(SVECTOR *v, s16 arg1);

void func_80032A68(Unk800584A4 *obj) {
    Unk8003BA6C_Task *task;
    Unk80032FD8 *e;
    SVECTOR v[15];
    s32 params[6];
    s16 x0, z0, x1, z1;
    s16 dy, y;
    s16 cx, cz;
    s16 dx, dz;
    s16 i;
    s16 k;

    if (obj->unk2A == 0) {
        return;
    }
    task = func_80021264(func_80032FD8, 1, 0x31C);
    if (task == NULL) {
        return;
    }
    params[0] = 0x1C;
    params[1] = func_80050974((SVECTOR *)obj, 0x3FFF);
    params[2] = func_800508F0((SVECTOR *)obj) * 4;
    params[3] = 0x400;
    params[4] = 0;
    params[5] = 0;
    func_8004FB78(params);
    func_80056ADC((SVECTOR *)obj, 0x200);
    obj->unk2A = 0;
    obj->unkA6 = 0;
    k = 0;
    e = (Unk80032FD8 *)task->data;
    i = 0;
    e->frame = 0;
    z1 = obj->unk5C;
    z0 = obj->unk54;
    x1 = obj->unk58;
    x0 = obj->unk50;
    dy = obj->unk5A - obj->unk42;
    y = dy;
    cx = (x1 + x0) / 2;
    e->pos.vx = cx;
    cz = (z1 + z0) / 2;
    e->pos.vz = cz;
    e->pos.vy = obj->unk2;
    do {
        v[k].vx = x1 - cx;
        v[k].vy = y;
        v[k].vz = z1 - cz;
        k++;
        v[k].vx = 0;
        v[k].vy = y;
        v[k].vz = 0;
        k++;
        v[k].vx = x0 - cx;
        v[k].vy = y;
        v[k].vz = z0 - cz;
        k++;
        y -= dy >> 2;
        i++;
    } while (i < 5);
    k = 0;
    i = 0;
    do {
        e->hits[i] = D_80080594[i].hit;
        e->v[k].vx = v[D_80080594[i].a].vx;
        e->v[k].vy = v[D_80080594[i].a].vy;
        e->v[k].vz = v[D_80080594[i].a].vz;
        k++;
        e->v[k].vx = v[D_80080594[i].b].vx;
        e->v[k].vy = v[D_80080594[i].b].vy;
        e->v[k].vz = v[D_80080594[i].b].vz;
        k++;
        e->v[k].vx = v[D_80080594[i].c].vx;
        e->v[k].vy = v[D_80080594[i].c].vy;
        e->v[k].vz = v[D_80080594[i].c].vz;
        k++;
        i++;
    } while (i < 16);
    k = 0;
    i = 0;
    do {
        dx = func_8001E9DC(20) - 10;
        e->d[k].vx = dx;
        e->d[k].vy = func_8001E9DC(100);
        dz = func_8001E9DC(20) - 10;
        e->d[k].vz = dz;
        e->d[k + 1].vx = func_8001E9DC(20) - 10;
        e->d[k + 1].vy = func_8001E9DC(100);
        e->d[k + 1].vz = func_8001E9DC(20) - 10;
        e->d[k + 2].vx = func_8001E9DC(20) - 10;
        e->d[k + 2].vy = func_8001E9DC(100);
        e->d[k + 2].vz = func_8001E9DC(20) - 10;
        if (dx < 0) {
            if (e->d[k + 1].vx > 0) {
                e->d[k + 1].vx = -e->d[k + 1].vx;
            }
            if (e->d[k + 2].vx > 0) {
                e->d[k + 2].vx = -e->d[k + 2].vx;
            }
        } else {
            if (e->d[k + 1].vx < 0) {
                e->d[k + 1].vx = -e->d[k + 1].vx;
            }
            if (e->d[k + 2].vx < 0) {
                e->d[k + 2].vx = -e->d[k + 2].vx;
            }
        }
        if (dz < 0) {
            if (e->d[k + 1].vz > 0) {
                e->d[k + 1].vz = -e->d[k + 1].vz;
            }
            if (e->d[k + 2].vz > 0) {
                e->d[k + 2].vz = -e->d[k + 2].vz;
            }
        } else {
            if (e->d[k + 1].vz < 0) {
                e->d[k + 1].vz = -e->d[k + 1].vz;
            }
            if (e->d[k + 2].vz < 0) {
                e->d[k + 2].vz = -e->d[k + 2].vz;
            }
        }
        i++;
        k += 3;
    } while (i < 16);
    e->timer = 0x40;
}
#endif

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
    u8 u0, v0;
    u16 clut;
    s32 xy1;
    u8 u1, v1;
    u16 tpage;
    s32 xy2;
    u8 u2, v2;
    u16 pad;
} Unk80032FD8_FT3;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
    s32 xy1;
    s32 xy2;
} Unk80032FD8_F3;

typedef struct {
    u32 tag;
    u32 code[2];
} Unk80032FD8_Mode;

extern void gteMIMefunc(SVECTOR *otp, SVECTOR *dfp, s32 n, s32 p);
extern void SetDrawMode();

void func_80032FD8(void) {
    Unk80032FD8 *e = (Unk80032FD8 *)D_800A317C->vals;
    Unk80032FD8_FT3 *ft;
    Unk80032FD8_F3 *f3;
    Unk80032FD8_Mode *mode;
    u32 *ot;
    s32 tpage;
    u16 clut;
    s16 i;
    s16 j;

    if (--e->timer < 0) {
        func_80021554();
        return;
    }
    tpage = *(s32 *)((u8 *)D_800A3154 + 0xB5C);
    clut = *(u16 *)((u8 *)D_800A3154 + 0xB7A);
    PushMatrix();
    LoadAverageShort12(&e->pos, &D_800A3194, 0x1000, -0x1000, &D_800A349C);
    ApplyMatrix(&D_801C0B64, &D_800A349C, &D_801C1EC4);
    RotMatrix((SVECTOR *)&D_800A2A10, &D_801FB868);
    MulMatrix2(&D_801C0B64, &D_801FB868);
    SetRotMatrix(&D_801FB868);
    func_80070C9C(&D_801FB868, &D_801C1EC4);
    SetTransMatrix(&D_801FB868);
    ft = D_800A3374;
    D_800A326C = RotTransPers((SVECTOR *)&D_800A2A10, &ft->xy0, &D_800A2EFC, &D_800A3394) >> 1;
    gteMIMefunc(e->v, e->d, 48, 0x800);
    for (i = 0; i < 48; i++) {
        e->d[i].vy -= 0x10;
        if (e->v[i].vy < 0) {
            e->v[i].vy = 0;
            e->d[i].vy = -e->d[i].vy / 2;
            e->hits[i / 3] += 0xFF;
        }
    }
    j = 0;
    if ((u32)D_800A326C >= 0x9FF) {
        e->frame++;
    } else {
        for (i = 0; i < 48; i += 3, j++) {
            if (e->hits[j] < 0x7B) {
                ft = D_800A3374;
                RotTransPers3(&e->v[i], &e->v[i + 1], &e->v[i + 2], &ft->xy0, &ft->xy1, &ft->xy2, &D_800A2EFC, &D_800A3394);
                *(s32 *)&ft->u1 = tpage;
                ft->u0 = 0x40;
                ft->v0 = 0;
                ft->u1 = 0x5F;
                ft->v1 = 0;
                ft->u2 = 0x5F;
                ft->v2 = 0x1F;
                setlen(ft, 7);
                setcode(ft, 0x27);
                ot = D_800A32E4 + D_800A326C;
                ft->clut = clut;
                if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                    AddPrim(ot, ft++);
                }
                D_800A3374 = ft;
            } else {
                f3 = D_800A3374;
                RotTransPers3(&e->v[i], &e->v[i + 1], &e->v[i + 2], &f3->xy0, &f3->xy1, &f3->xy2, &D_800A2EFC, &D_800A3394);
                if ((e->frame >> 1) == j) {
                    f3->r0 = 0xFF;
                    f3->g0 = 0xFF;
                    f3->b0 = 0xFF;
                } else {
                    f3->r0 = 0x4D;
                    f3->g0 = 0x57;
                    f3->b0 = 0x80;
                }
                setlen(f3, 4);
                setcode(f3, 0x22);
                ot = D_800A32E4 + D_800A326C;
                if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                    AddPrim(ot, f3++);
                }
                D_800A3374 = f3;
            }
        }
        mode = D_800A3374;
        SetDrawMode(mode, 1, 1, *(u16 *)((u8 *)D_800A3154 + 6), 0);
        ot = D_800A32E4 + D_800A326C;
        if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
            AddPrim(ot, mode++);
        }
        D_800A3374 = mode;
        e->frame++;
    }
    PopMatrix();
}

typedef struct {
    s16 x;
    s16 z;
    s16 angle;
} Unk80033490_Place;

typedef struct {
    s16 a;
    s16 b;
    s16 c;
} Unk80033490_Size;

extern Unk80033490_Place D_80080614[];
extern Unk80033490_Size D_8008065C[];
extern s32 D_801D7030[];

void func_80033490(Unk80033490 *obj, s16 model, s16 kind) {
    obj->unk0 = (obj->unk0 & ~0x1FF) + D_80080614[kind >> 4].x;
    obj->unk4 = (obj->unk4 & ~0x1FF) + D_80080614[kind >> 4].z;
    obj->unk8 = 0;
    obj->unkA = obj->unk3A = D_80080614[kind >> 4].angle;
    obj->unkC = 0;
    obj->unk10 = 0x1000;
    obj->unk14 = 0x1000;
    obj->unk18 = 0x1000;
    obj->unk20 = D_801D7030[model];
    kind &= 0xF;
    obj->unk30 = obj->unk38 = D_8008065C[kind].a;
    obj->unk2E = obj->unk36 = D_8008065C[kind].b;
    obj->unk2C = obj->unk34 = D_8008065C[kind].c;
    obj->unk32 = 0;
    obj->unk3C[0] = &obj->unk50[0];
    obj->unk3C[1] = &obj->unk50[1];
    obj->unk3C[2] = &obj->unk50[2];
    obj->unk3C[3] = &obj->unk50[3];
    obj->unk7C = obj->unk0;
    obj->unk7E = obj->unk2;
    obj->unk80 = obj->unk4;
    obj->unkA6 = 0;
    obj->unkA8 = 0;
    obj->unkB0 = 0;
    obj->unk94 = 0x100;
    obj->unk98 = 0x400;
    obj->unk9C = 0x60;
    obj->unk8C = 0;
    obj->unk8E = 0;
    obj->unk90 = 0;
    obj->unk86 = obj->unkA;
}

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    char pad6[4];
    s16 unkA;
    char padC[4];
    s16 unk10;
    s16 unk12;
    s16 unk14;
    char pad16[2];
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    char pad24[4];
    s16 unk28;
    s16 unk2A;
    s16 unk2C;
    s16 unk2E;
    char pad30[2];
    s16 unk32;
    s16 unk34;
    s8 unk36;
    u8 unk37;
} Unk80041178;

typedef struct {
    s16 id;
    s16 pad2;
    Unk80041178 *obj;
} Unk80041178Entry;

typedef struct {
    s16 count;
    s16 pad2;
    Unk80041178Entry entries[1];
} Unk80041178List;

extern struct {
    char pad0[0x1C];
    Unk80041178List *list;
} *D_801F7D28;

typedef struct {
    u8 pad0[0xA];
    s16 unkA;
    u8 padC[0x20];
    s16 unk2C;
    u8 pad2E[0x6E];
    s32 unk9C;
} Unk80033820_Obj;

typedef struct {
    s16 speed;
    s16 dir;
    s16 count;
    s16 timer;
    Unk80033820_Obj *obj;
} Unk80033820;

extern s16 func_80050974(SVECTOR *pos, s32 arg1);
extern s16 func_800508F0(SVECTOR *pos);
extern s32 func_8004FB78(s32 *params);
extern void func_80033820(void);

void func_800335F0(Unk80033490 *obj, s16 speed) {
    Unk80041178List *list = D_801F7D28->list;
    Unk8003BA6C_Task *task;
    Unk80033820 *data;
    Unk8002A35C *target;
    s32 params[6];
    SVECTOR unused;
    s32 best;
    s32 dist;
    s16 i;
    s16 nearest;
    s16 dx;
    s16 dz;

    if (obj->unk2C == 1 || obj->unk2C == 5 || obj->unk2A == 0) {
        return;
    }
    params[0] = 0x1D;
    params[1] = func_80050974((SVECTOR *)obj, 0x3FFF);
    params[2] = func_800508F0((SVECTOR *)obj) * 4;
    params[3] = 0x580;
    params[4] = 0;
    params[5] = 0;
    func_8004FB78(params);
    task = func_80021264(func_80033820, 1, 0xC);
    if (task == NULL) {
        return;
    }
    data = (Unk80033820 *)task->data;
    data->speed = speed;
    data->dir = obj->unk2E;
    data->count = 50;
    data->obj = (Unk80033820_Obj *)obj;
    data->timer = obj->unk30;
    obj->unk2C = 1;
    best = 0x7FFFFFFF;
    nearest = 0;
    for (i = 0; i < list->count; i++) {
        dist = func_8002A35C((Unk8002A35C *)list->entries[i].obj, (Unk8002A35C *)obj);
        if (dist < best) {
            best = dist;
            nearest = i;
        }
    }
    target = (Unk8002A35C *)list->entries[nearest].obj;
    dx = obj->unk0 - target->x;
    dz = obj->unk4 - target->z;
    data->timer = 0x400;
    switch (obj->unkA >> 10) {
    case 0:
        if (dz > 0) {
            data->dir = 0;
        }
        if (dz < 0) {
            data->dir = 1;
        }
        break;
    case 1:
        if (dx > 0) {
            data->dir = 0;
        }
        if (dx < 0) {
            data->dir = 1;
        }
        break;
    case 2:
        if (dz > 0) {
            data->dir = 1;
        }
        if (dz < 0) {
            data->dir = 0;
        }
        break;
    case 3:
        if (dx > 0) {
            data->dir = 1;
        }
        if (dx < 0) {
            data->dir = 0;
        }
        break;
    }
}

void func_80033820(void) {
    Unk80033820 *data = (Unk80033820 *)D_800A317C->vals;
    Unk80033820_Obj *obj = data->obj;
    s16 *state = &obj->unk2C;

    if (data->dir != 0) {
        obj->unkA += data->speed;
    } else {
        obj->unkA -= data->speed;
    }
    data->timer -= data->speed;
    if (data->timer < 0) {
        data->speed = 20;
        if (data->dir != 0) {
            data->dir = 0;
        } else {
            data->dir = 1;
        }
        data->count = 5;
        data->timer = 0x400;
    }
    data->speed -= 4;
    data->count--;
    if (data->count < 0) {
        func_80021554();
        obj->unk9C = 32;
        *state = 5;
    }
}

typedef struct {
    s16 x, y, z;
    u8 pad6[2];
    SVECTOR rot;
    SVECTOR v[32];
    SVECTOR vel[32];
    SVECTOR mid[8];
    SVECTOR pos;
    SVECTOR ang;
    u8 pad260[8];
    s32 scale[3];
    u8 pad274[0x14];
    s16 timer[32];
    s16 unk2C8[8];
    s16 unk2D8[8];
    s16 unk2E8[8];
    u8 uv[32][2];
    s16 unk338;
    s16 unk33A;
    s16 unk33C;
    s16 unk33E;
    s16 unk340;
    u16 unk342;
    s16 unk344;
    s16 unk346;
    s16 unk348;
    s16 unk34A;
    s16 unk34C;
    s16 unk34E;
    s16 unk350;
} Unk80033918;

// NON_MATCHING: spilled locals and register allocation (105 lines)
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1", func_80033918);
#else
extern void func_80034194(void);

void func_80033918(Unk800584A4 *obj, Unk800A7A28 *info) {
    Unk8003BA6C_Task *task;
    Unk80033918 *d;
    u8 *tex;
    s16 x0, z0, x1, z1;
    s16 cx, cz;
    s16 y;
    s16 rowh;
    s16 sx0, sx1, sz0, sz1;
    s16 vx0, vx1, vz0;
    s16 t;
    s16 r0, r1;
    s16 spd;
    s16 life;
    s16 i, j, k, r;
    u8 u0, v0;
    u8 vofs, vstep;

    if (obj->unk2A == 0) {
        return;
    }
    task = func_80021264(func_80034194, 1, 0x354);
    if (task == NULL) {
        return;
    }
    obj->unk2A = 0;
    obj->unkA6 = 0;
    vofs = 0;
    life = 30;
    d = (Unk80033918 *)task->data;
    d->unk34A = 1;
    x0 = obj->unk58;
    z0 = obj->unk5C;
    x1 = obj->unk50;
    y = obj->unk5A - obj->unk42;
    rowh = y >> 2;
    z1 = obj->unk54;
    d->unk34E = y >> 4;
    cx = (x0 + x1) / 2;
    d->x = cx;
    d->rot.vx = 0;
    d->rot.vy = 0;
    d->rot.vz = 0;
    cz = (z0 + z1) / 2;
    d->z = cz;
    d->y = obj->unk2;
    x0 -= cx;
    d->unk342 = obj->unk3C;
    vstep = 8;
    z0 -= cz;
    d->unk346 = 4;
    d->unk344 = obj->unk3E;
    tex = (u8 *)D_800A3154 + d->unk342;
    u0 = tex[0];
    z1 -= cz;
    v0 = tex[1];
    x1 -= cx;
    r0 = (s16)func_8001E9DC(10) + 30;
    r1 = (s16)func_8001E9DC(10) + 30;
    if (x0 != x1) {
        d->unk33A = -1;
        d->unk33E = 0;
        if (info->unk4 >= 0) {
            d->unk33C = 1;
        } else {
            d->unk33C = -1;
        }
        sz0 = 0;
        sz1 = 0;
        if (x0 < 0) {
            sx0 = -1;
            sx1 = 1;
        } else {
            sx0 = 1;
            sx1 = -1;
        }
    } else {
        d->unk33A = 0;
        d->unk33E = -1;
        if (info->unk0 < 0) {
            d->unk340 = 1;
        } else {
            d->unk340 = -1;
        }
        sx0 = 0;
        sx1 = 0;
        if (z0 < 0) {
            sz0 = -1;
            sz1 = 1;
        } else {
            sz0 = 1;
            sz1 = -1;
        }
    }
    spd = 5;
    d->unk348 = 0x1000;
    for (i = 0; i < 32; i++) {
        d->vel[i].vx = 0;
        d->vel[i].vy = 0;
        d->vel[i].vz = 0;
    }
    for (r = 0; r < 32; r += 8) {
        vx0 = ((s16)func_8001E9DC(2) + spd) * sx0;
        vx1 = ((s16)func_8001E9DC(2) + spd) * sx1;
        vz0 = ((s16)func_8001E9DC(2) + spd) * sz0;
        t = (s16)func_8001E9DC(2);
        d->v[r + 2].vx = x0;
        d->v[r].vx = x0;
        d->v[r + 6].vx = 0;
        d->v[r + 4].vx = 0;
        d->v[r + 3].vx = 0;
        d->v[r + 1].vx = 0;
        d->v[r + 7].vx = x1;
        d->v[r + 5].vx = x1;
        for (j = 0; j < 2; j++) {
            d->v[r + j].vy = y;
            d->v[r + j + 2].vy = y - rowh;
            d->v[r + j + 4].vy = y;
            d->v[r + j + 6].vy = y - rowh;
        }
        d->v[r + 2].vz = z0;
        d->v[r].vz = z0;
        d->v[r + 6].vz = 0;
        d->v[r + 4].vz = 0;
        d->v[r + 3].vz = 0;
        d->v[r + 1].vz = 0;
        d->v[r + 7].vz = z1;
        d->v[r + 5].vz = z1;
        d->uv[r + 2][0] = u0;
        d->uv[r][0] = u0;
        d->uv[r + 6][0] = u0 + 0x10;
        d->uv[r + 4][0] = u0 + 0x10;
        d->uv[r + 3][0] = u0 + 0x10;
        d->uv[r + 1][0] = u0 + 0x10;
        d->uv[r + 7][0] = u0 + 0x1F;
        d->uv[r + 5][0] = u0 + 0x1F;
        for (j = 0; j < 2; j++) {
            d->uv[r + j][1] = v0 + vofs;
            d->uv[r + j + 2][1] = v0 + vstep;
            d->uv[r + j + 4][1] = v0 + vofs;
            d->uv[r + j + 6][1] = v0 + vstep;
        }
        for (j = 0; j < 4; j++) {
            d->vel[r + j].vy = r0;
            d->vel[r + j].vz = vz0;
            d->vel[r + j].vx = vx0;
            d->vel[r + j + 4].vx = vx1;
            d->vel[r + j + 4].vz = (t + spd) * sz1;
            d->vel[r + j + 4].vy = r1;
        }
        for (k = r; k < r + 8; k++) {
            d->timer[k] = r0 + (s16)func_8001E9DC(20);
        }
        spd--;
        life -= 5;
        r0 = (s16)func_8001E9DC(10) + life;
        r1 = (s16)func_8001E9DC(10) + life;
        vstep += 8;
        vofs += 8;
        if (vstep == 0x20) {
            vstep = 0x1F;
        }
        y -= rowh;
    }
    d->unk34C = ABS(x0) >> 4;
    d->unk350 = ABS(z0) >> 4;
    for (i = 0; i < 8; i++) {
        d->unk2C8[i] = 0;
        d->unk2E8[i] = 1;
        d->unk2D8[i] = (s16)func_8001E9DC(9 - i) + 6;
    }
    d->unk338 = 120;
    d->pos.vx = obj->unk7C;
    d->pos.vy = obj->unk7E;
    d->pos.vz = obj->unk80;
    d->ang.vx = obj->unk84;
    d->ang.vy = obj->unk86;
    d->ang.vz = obj->unk88;
    d->scale[0] = obj->unk94;
    d->scale[1] = obj->unk98;
    d->scale[2] = obj->unk9C;
}
#endif

// NON_MATCHING: the frame is 8 bytes larger (one extra spill); registers and scheduling (about 42 lines)
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1", func_80034194);
#else
typedef struct {
    s16 x, y;
} Unk80034194_Pair;

extern Unk80034194_Pair D_800806BC[8][4];
extern Unk80034194_Pair D_8008073C[8][4];
extern s16 D_801C0B44[];

void func_80034194(void) {
    Unk80033918 *d = (Unk80033918 *)D_800A317C->vals;
    VECTOR out;
    s16 sxy[2];
    s32 sound[6];
    Unk80029944_FT4 *p;
    u8 *tex;
    u32 *ot;
    s16 i;
    s16 step;
    s16 hit;
    s16 a, b, sum;
    s16 c;
    s16 size, ofs;
    u8 u, v;
    s16 k;

    if (--d->unk338 < 0) {
        func_80021554();
        return;
    }
    step = d->unk346 += 2;
    if (d->unk34A == 1) {
        hit = 0;
        if (d->unk33A != 0) {
            if (d->unk33C == 1) {
                d->rot.vx += step;
                if (d->rot.vx > 0x400) {
                    d->rot.vx = 0x400;
                    hit = -1;
                }
            } else {
                d->rot.vx -= step;
                if (d->rot.vx < -0x400) {
                    d->rot.vx = -0x400;
                    hit = -1;
                }
            }
            if (hit) {
                d->unk34A++;
                sound[0] = 0x1B;
                sound[1] = func_80050974((SVECTOR *)d, 0x2000);
                sound[2] = func_800508F0((SVECTOR *)d) * 4;
                sound[3] = 0x400;
                sound[4] = 0;
                sound[5] = 0;
                func_8004FB78(sound);
                func_80056ADC((SVECTOR *)d, 0x200);
                for (i = 0; i < 32; i += 4) {
                    d->v[i].vx = D_8008073C[i >> 2][0].x * d->unk34C;
                    d->v[i + 1].vx = D_8008073C[i >> 2][1].x * d->unk34C;
                    d->v[i + 2].vx = D_8008073C[i >> 2][2].x * d->unk34C;
                    d->v[i + 3].vx = D_8008073C[i >> 2][3].x * d->unk34C;
                }
            }
        } else {
            if (d->unk340 == 1) {
                d->rot.vz += step;
                if (d->rot.vz > 0x400) {
                    d->rot.vz = 0x400;
                    hit = -1;
                }
            } else {
                d->rot.vz -= step;
                if (d->rot.vz < -0x400) {
                    d->rot.vz = -0x400;
                    hit = -1;
                }
            }
            if (hit) {
                d->unk34A++;
                sound[0] = 0x1B;
                sound[1] = func_80050974((SVECTOR *)d, 0x2000);
                sound[2] = func_800508F0((SVECTOR *)d) * 4;
                sound[3] = 0x400;
                sound[4] = 0;
                sound[5] = 0;
                func_8004FB78(sound);
                for (i = 0; i < 32; i += 4) {
                    d->v[i].vz = D_8008073C[i >> 2][0].x * d->unk350;
                    d->v[i + 1].vz = D_8008073C[i >> 2][1].x * d->unk350;
                    d->v[i + 2].vz = D_8008073C[i >> 2][2].x * d->unk350;
                    d->v[i + 3].vz = D_8008073C[i >> 2][3].x * d->unk350;
                }
            }
        }
        if (d->unk34A == 2) {
            u = d->uv[0][0];
            v = d->uv[0][1];
            for (i = 0; i < 32; i += 4) {
                d->v[i].vy = D_8008073C[i >> 2][0].y * d->unk34E;
                d->v[i + 1].vy = D_8008073C[i >> 2][1].y * d->unk34E;
                d->v[i + 2].vy = D_8008073C[i >> 2][2].y * d->unk34E;
                d->v[i + 3].vy = D_8008073C[i >> 2][3].y * d->unk34E;
                d->uv[i][0] = u + D_800806BC[i >> 2][0].x;
                d->uv[i][1] = v + D_800806BC[i >> 2][0].y;
                d->uv[i + 1][0] = u + D_800806BC[i >> 2][1].x;
                d->uv[i + 1][1] = v + D_800806BC[i >> 2][1].y;
                d->uv[i + 2][0] = u + D_800806BC[i >> 2][2].x;
                d->uv[i + 2][1] = v + D_800806BC[i >> 2][2].y;
                d->uv[i + 3][0] = u + D_800806BC[i >> 2][3].x;
                d->uv[i + 3][1] = v + D_800806BC[i >> 2][3].y;
                d->unk2C8[i >> 2] = 1;
            }
        }
    }
    PushMatrix();
    LoadAverageShort12((SVECTOR *)d, &D_800A3194, 0x1000, -0x1000, &D_800A349C);
    ApplyMatrix(&D_801C0B64, &D_800A349C, &D_801C1EC4);
    RotMatrix(&d->rot, &D_801FB868);
    ApplyMatrix(&D_801FB868, &d->v[1], &out);
    MulMatrix2(&D_801C0B64, &D_801FB868);
    SetRotMatrix(&D_801FB868);
    func_80070C9C(&D_801FB868, &D_801C1EC4);
    SetTransMatrix(&D_801FB868);
    if (d->unk34A == 1) {
        a = d->rot.vx;
        b = d->rot.vz;
        if (a < 0) {
            a = -a;
        }
        if (b < 0) {
            b = -b;
        }
        sum = a + b;
        if (sum < 0x300) {
            D_800A34B4.vx = out.vx + d->x;
            if (sum < 0x100) {
                D_800A34B4.vy = d->y - (0x100 - sum) * 4;
            } else {
                D_800A34B4.vy = d->y;
            }
            D_800A34B4.vz = out.vz + d->z;
            func_80036DE8((Unk8002A35C *)&D_800A34B4, 0, 0, 4);
        }
    }
    p = D_800A3374;
    for (i = 0; i < 32; i += 4) {
        if (d->unk2E8[i >> 2] == 0) {
            continue;
        }
        D_800A326C = RotTransPers4(&d->v[i], &d->v[i + 1], &d->v[i + 2], &d->v[i + 3],
                                   (s32 *)&p->x0, (s32 *)&p->x1, (s32 *)&p->x2, (s32 *)&p->x3,
                                   &D_800A2EFC, &D_800A3394);
        D_800A326C = func_800293A4();
        if (D_800A326C < 8 || D_800A326C >= 0x9FF) {
            continue;
        }
        tex = (u8 *)D_800A3154 + d->unk342;
        *(u32 *)&p->u1 = *(u32 *)(tex + 4);
        p->u0 = d->uv[i][0];
        p->v0 = d->uv[i][1];
        p->u1 = d->uv[i + 1][0];
        p->v1 = d->uv[i + 1][1];
        p->u2 = d->uv[i + 2][0];
        p->v2 = d->uv[i + 2][1];
        p->u3 = d->uv[i + 3][0];
        p->v3 = d->uv[i + 3][1];
        p->clut = ((u16 *)tex)[(d->unk344 >> 8) + 14];
        if (D_800A326C > D_800A2A22) {
            c = (0x100 - (D_800A326C - D_800A2A22)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            p->r0 = c;
            p->g0 = c;
            p->b0 = c;
            setlen(p, 9);
            setcode(p, 0x2C);
            ot = D_800A32E4 + D_800A326C;
            if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                AddPrim(ot, p);
            }
            p++;
        }
    }
    for (i = 0; i < 8; i++) {
        if (d->unk2C8[i] <= 0x80) {
            continue;
        }
        D_800A326C = RotTransPers(&d->mid[i], (s32 *)sxy, &D_800A2EFC, &D_800A3394) >> 1;
        if (D_800A326C < 8 || D_800A326C >= 0x9FF) {
            continue;
        }
        tex = (u8 *)D_800A3154;
        *(u16 *)&p->u0 = *(u16 *)(tex + 0xBDC);
        *(u32 *)&p->u1 = *(u32 *)(tex + 0xBF0);
        *(u16 *)&p->u2 = *(u16 *)(tex + 0xBE4);
        *(u16 *)&p->u3 = *(u16 *)(tex + 0xBE8);
        p->clut = *(u16 *)(tex + 0xBFE);
        size = (d->unk2C8[i] - 0x80) >> 1;
        ofs = 0x28 - (size >> 1);
        p->x0 = sxy[0] - ofs + (D_801C0B44[i] >> 4);
        p->y0 = sxy[1] - ofs + (D_801C0B44[i + 1] >> 4);
        p->x1 = sxy[0] + ofs + (D_801C0B44[i + 2] >> 4);
        p->y1 = sxy[1] - ofs + (D_801C0B44[i + 3] >> 4);
        p->x2 = sxy[0] - ofs + (D_801C0B44[i + 4] >> 4);
        p->y2 = sxy[1] + ofs + (D_801C0B44[i + 5] >> 4);
        p->x3 = sxy[0] + ofs + (D_801C0B44[i + 6] >> 4);
        p->y3 = sxy[1] + ofs + (D_801C0B44[i + 7] >> 4);
        p->r0 = size;
        p->g0 = size;
        p->b0 = size;
        setlen(p, 9);
        setcode(p, 0x2E);
        ot = D_800A32E4 + D_800A326C;
        if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
            AddPrim(ot, p);
        }
        p++;
    }
    D_800A3374 = p;
    PopMatrix();
    if (d->unk34A == 1) {
        return;
    }
    for (i = 0; i < 32; i++) {
        if (d->unk2E8[i >> 2] == 0) {
            continue;
        }
        LoadAverageShort12(&d->v[i], &d->vel[i], 0x1000, d->unk348, &d->v[i]);
        hit = 0;
        if (d->unk33A != -1) {
            if (d->unk340 == 1) {
                d->v[i].vx += d->timer[i];
                if (d->v[i].vx < 0) {
                    d->v[i].vx = 0;
                    hit = -1;
                }
            } else {
                d->v[i].vx -= d->timer[i];
                if (d->v[i].vx > 0) {
                    d->v[i].vx = 0;
                    hit = -1;
                }
            }
        } else {
            if (d->unk33C == 1) {
                d->v[i].vz -= d->timer[i];
                if (d->v[i].vz > 0) {
                    d->v[i].vz = 0;
                    hit = -1;
                }
            } else {
                d->v[i].vz += d->timer[i];
                if (d->v[i].vz < 0) {
                    d->v[i].vz = 0;
                    hit = -1;
                }
            }
        }
        if (hit) {
            d->timer[i] = -d->timer[i] / 2;
            if (d->timer[i] < 3) {
                d->unk2E8[i >> 2] = 0;
            }
        }
        d->timer[i] -= 5;
    }
    for (i = 0; i < 8; i++) {
        if (d->unk2C8[i] == 1) {
            k = i * 4;
            d->mid[i].vx = (d->v[k].vx + d->v[k + 1].vx + d->v[k + 2].vx + d->v[k + 3].vx) / 4;
            d->mid[i].vy = (d->v[k].vy + d->v[k + 1].vy + d->v[k + 2].vy + d->v[k + 3].vy) / 4;
            d->mid[i].vz = (d->v[k].vz + d->v[k + 1].vz + d->v[k + 2].vz + d->v[k + 3].vz) / 4;
            d->unk2C8[i] = (s16)func_8001E9DC(7) * 4 + 0xE0;
        }
        if (d->unk2C8[i] != 0) {
            d->mid[i].vy += 3;
            if (d->unk33A != 0) {
                d->mid[i].vz -= d->unk2D8[i] * d->unk33C;
            } else {
                d->mid[i].vx += d->unk2D8[i] * d->unk340;
            }
            d->unk2C8[i]--;
        }
    }
    d->unk348 -= 0x80;
    if (d->unk348 < 0) {
        d->unk348 = 0;
    }
}
#endif

typedef struct {
    SVECTOR *v[3];
    s32 unkC;
    u16 unk10;
    u16 unk12;
} Unk8003516C_Face;

typedef struct {
    u8 *data;
    s16 used[10];
    s16 count;
    s16 timer;
    s16 state;
    s16 pad1E;
    s16 left;
} Unk8003516C_Faces;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad6;
    s16 rx;
    s16 ry;
    s16 rz;
    s16 padE;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    u8 pad1C[0x10];
    Unk8003516C_Faces faces;
} Unk8003516C;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad6;
    s16 rx;
    s16 ry;
    s16 rz;
    s16 padE;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 pad1C;
    s16 v0[4];
    s16 v1[4];
    s16 v2[4];
    s16 unk38;
    s16 unk3A;
    s16 unk3C;
    s16 pad3E;
    s16 unk40;
    s16 unk42;
    s16 unk44;
    s16 pad46;
    s16 unk48;
    s16 unk4A;
    s16 unk4C;
    u8 pad4E[0xA];
    s16 unk58;
    s16 unk5A;
    s16 unk5C;
    s16 pad5E;
    s16 unk60;
    s16 unk62;
    s16 unk64;
    s16 pad66;
    s16 unk68;
    s16 pad6A;
    s16 unk6C;
    u8 pad6E[0xA];
    s16 unk78[4];
    s16 unk80[4];
    u16 unk88;
    u16 unk8A;
    s16 unk8C;
    s16 unk8E;
    s16 unk90;
} Unk8003516C_Debris;

extern void func_800354B0();

void func_8003516C(Unk8003516C *obj) {
    Unk8003516C_Debris *d;
    Unk8003516C_Faces *faces;
    Unk8003BA6C_Task *task;
    Unk8003516C_Face *f;
    s16 i;
    s16 found;
    s16 v;

    obj->faces.state = 9;
    faces = &obj->faces;
    if (obj->faces.left == 0 || obj->faces.timer != 0) {
        return;
    }
    task = func_80021264(func_800354B0, 1, 0x94);
    if (task == NULL) {
        return;
    }
    d = (Unk8003516C_Debris *)task->data;
    i = func_8001E9DC(obj->faces.count);
    obj->faces.timer = 10;
    found = 0;
    obj->faces.left--;
    do {
        if (faces->used[i] != 0) {
            faces->used[i] = 0;
            found = 1;
        } else if (++i >= faces->count) {
            i = 0;
        }
    } while (!found);
    d->x = obj->x;
    d->y = obj->y;
    d->z = obj->z;
    d->rx = obj->rx;
    d->ry = obj->ry;
    d->rz = obj->rz;
    d->unk10 = obj->unk10;
    d->unk14 = obj->unk14;
    d->unk18 = obj->unk18;
    f = (Unk8003516C_Face *)(faces->data + 8);
    f += i;
    d->v0[0] = f->v[0]->vx;
    d->v0[1] = f->v[0]->vy;
    d->v0[2] = f->v[0]->vz;
    d->v1[0] = f->v[1]->vx;
    d->v1[1] = f->v[1]->vy;
    d->v1[2] = f->v[1]->vz;
    d->v2[0] = f->v[2]->vx;
    d->v2[1] = f->v[2]->vy;
    d->v2[2] = f->v[2]->vz;
    d->unk88 = f->unk10;
    d->unk8A = f->unk12;
    d->unk38 = d->unk40 = v = func_8001E9DC(30) - 15;
    d->unk48 = -v;
    d->unk3C = d->unk44 = d->unk4C = func_8001E9DC(30) - 15;
    d->unk3A = 20;
    d->unk42 = 20;
    d->unk4A = d->unk3A;
    if (d->unk38 < 0) {
        d->unk58 = d->unk60 = d->unk68 = 2;
    } else {
        d->unk58 = d->unk60 = d->unk68 = -2;
    }
    if (d->unk3C < 0) {
        d->unk5C = d->unk64 = d->unk6C = 2;
    } else {
        d->unk5C = d->unk64 = d->unk6C = -2;
    }
    d->unk62 = 0;
    d->unk5A = 0;
    d->unk8C = 10;
    d->unk8E = 600;
    for (i = 0; i < 3; i++) {
        d->unk78[i] = func_8001E9DC(14) - 7;
        if (d->unk78[i] < 0) {
            d->unk80[i] = -1;
        } else {
            d->unk80[i] = 1;
        }
    }
    d->unk90 = 0;
}

typedef struct {
    SVECTOR pos;
    SVECTOR rot;
    VECTOR scale;
    SVECTOR v[3];
    SVECTOR vel[3];
    u8 pad50[8];
    SVECTOR acc[3];
    u8 pad70[8];
    s16 wob[3];
    u8 pad7E[2];
    s16 wobv[3];
    u8 pad86[2];
    u16 unk88;
    u16 unk8A;
    u8 pad8C[2];
    s16 timer;
    s16 state;
} Obj800354B0;

typedef struct {
    SVECTOR *v0;
    SVECTOR *v1;
    SVECTOR *v2;
    u32 pad;
    u16 unk10;
    u16 unk12;
} Unk800354B0_Tri;

extern void (*D_8007FFB4)(Unk800354B0_Tri *tri);
extern MATRIX *RotMatrix(SVECTOR *r, MATRIX *m);

void func_800354B0(void) {
    Obj800354B0 *obj = (Obj800354B0 *)D_800A317C->vals;
    Unk800354B0_Tri tri;
    s16 i;

    PushMatrix();
    LoadAverageShort12(&obj->pos, &D_800A3194, 0x1000, -0x1000, &D_800A349C);
    ApplyMatrix(&D_801C0B64, &D_800A349C, &D_801C1EC4);
    RotMatrix(&obj->rot, &D_801FB868);
    ScaleMatrix(&D_801FB868, &obj->scale);
    MulMatrix2(&D_801C0B64, &D_801FB868);
    SetRotMatrix(&D_801FB868);
    func_80070C9C(&D_801FB868, &D_801C1EC4);
    SetTransMatrix(&D_801FB868);
    tri.v0 = &obj->v[0];
    tri.v1 = &obj->v[1];
    tri.v2 = &obj->v[2];
    tri.unk10 = obj->unk88;
    tri.unk12 = obj->unk8A;
    D_8007FFB4(&tri);
    PopMatrix();

    if (obj->state != 1) {
        obj->v[0].vy -= obj->vel[0].vy;
        obj->v[1].vy -= obj->vel[1].vy;
        obj->v[2].vy -= obj->vel[2].vy;
        obj->v[0].vx -= obj->vel[0].vx;
        obj->v[0].vz -= obj->vel[0].vz;
        obj->v[1].vx -= obj->vel[1].vx;
        obj->v[1].vz -= obj->vel[1].vz;
        obj->v[2].vx -= obj->vel[2].vx;
        obj->v[2].vz -= obj->vel[2].vz;
        obj->v[0].vy += obj->wob[0];
        obj->v[1].vy += obj->wob[1];
        obj->v[2].vy += obj->wob[2];
        for (i = 0; i < 3; i++) {
            obj->vel[i].vx += obj->acc[i].vx;
            obj->vel[i].vz += obj->acc[i].vz;
            if (obj->vel[i].vx < -15) {
                obj->vel[i].vx = -15;
                obj->acc[i].vx = 2;
            } else if (obj->vel[i].vx > 15) {
                obj->vel[i].vx = 15;
                obj->acc[i].vx = -2;
            }
            if (obj->vel[i].vz < -15) {
                obj->vel[i].vz = -15;
                obj->acc[i].vz = 2;
            } else if (obj->vel[i].vz > 15) {
                obj->vel[i].vz = 15;
                obj->acc[i].vz = -2;
            }
        }
        if (obj->v[0].vy < 10) {
            obj->v[0].vy = 10;
            obj->vel[0].vx = 0;
            obj->vel[0].vz = 0;
            obj->acc[0].vx = 0;
            obj->acc[0].vz = 0;
        }
        if (obj->v[1].vy < 10) {
            obj->v[1].vy = 10;
            obj->vel[1].vx = 0;
            obj->vel[1].vz = 0;
            obj->acc[1].vx = 0;
            obj->acc[1].vz = 0;
        }
        if (obj->v[2].vy < 10) {
            obj->v[2].vy = 10;
            obj->vel[2].vx = 0;
            obj->vel[2].vz = 0;
            obj->acc[2].vx = 0;
            obj->acc[2].vz = 0;
        }
        for (i = 0; i < 3; i++) {
            obj->wob[i] += obj->wobv[i];
            if (obj->wob[i] < -7) {
                obj->wob[i] = -7;
                obj->wobv[i] = 1;
            } else if (obj->wob[i] > 7) {
                obj->wob[i] = 7;
                obj->wobv[i] = -1;
            }
        }
        if (obj->v[0].vy == 10 && obj->v[1].vy == obj->v[0].vy && obj->v[2].vy == obj->v[1].vy) {
            obj->timer = 10;
            obj->state = 1;
        }
    }
    if (--obj->timer == 0) {
        func_80021554();
    }
}

typedef struct {
    SVECTOR *parts[4];
    u8 pad10[4];
    SVECTOR part[4];
    u8 pad34[0x12];
    s16 unk46;
    s16 unk48;
    s16 type;
} Unk800358F0_Parts;

typedef struct {
    SVECTOR pos;
    SVECTOR rot;
    s32 scale[3];
    u8 pad1C[4];
    s32 unk20;
    u8 pad24[4];
    u16 unk28;
    u8 pad2A[2];
    Unk800358F0_Parts sub;
    u8 pad78[4];
    SVECTOR unk7C;
    SVECTOR unk84;
    u8 pad8C[8];
    s32 unk94;
    s32 unk98;
    s32 unk9C;
    u8 padA0[6];
    s16 unkA6;
    s16 unkA8;
    u8 padAA[0xA];
} Unk800358F0_Body;

typedef struct {
    s16 v[4];
} Unk800358F0_Tbl;

typedef struct {
    Unk800358F0_Body a;
    Unk800358F0_Body b;
} Unk800358F0;

extern Unk800358F0_Tbl D_800A2A88;
extern s16 D_800A2FFC;
extern s32 D_800A301C;
extern s16 D_800A3074;

void func_800358F0(Unk800358F0 *obj, s16 type, s32 dir) {
    Unk800358F0_Tbl tbl = D_800A2A88;
    Unk800358F0_Parts *s;
    Unk800358F0_Body *b;
    s16 k;
    s16 r;
    s32 sn;
    s32 cs;

    s = &obj->a.sub;
    b = &obj->b;
    s->unk46 = 0;
    s->unk48 = 0;
    s->parts[0] = &s->part[0];
    s->parts[1] = &s->part[1];
    s->parts[2] = &s->part[2];
    s->parts[3] = &s->part[3];
    if (type == 0x62) {
        k = 3;
    } else {
        k = type - 0x3E;
    }
    s->type = k;
    b->pos.vx = obj->a.pos.vx;
    b->pos.vy = obj->a.pos.vy;
    b->pos.vz = obj->a.pos.vz;
    obj->a.rot.vx = b->rot.vx = 0;
    obj->a.rot.vy = b->rot.vy = dir << 9;
    obj->a.rot.vz = b->rot.vz = 0;
    obj->a.scale[0] = b->scale[0] = 0x3000;
    obj->a.scale[1] = b->scale[1] = 0x3000;
    obj->a.scale[2] = b->scale[2] = 0x3000;
    obj->a.unk20 = D_801D70F0[tbl.v[k]];
    b->unk20 = D_801D70F0[59];
    obj->a.unk7C.vx = b->unk7C.vx = obj->a.pos.vx;
    obj->a.unk7C.vy = b->unk7C.vy = obj->a.pos.vy;
    obj->a.unk7C.vz = b->unk7C.vz = obj->a.pos.vz;
    obj->a.unk84.vx = b->unk84.vx = obj->a.rot.vx;
    obj->a.unk84.vy = b->unk84.vy = obj->a.rot.vy;
    obj->a.unk84.vz = b->unk84.vz = obj->a.rot.vz;
    obj->a.unkA6 = b->unkA6 = 0;
    obj->a.unkA8 = b->unkA8 = 0;
    obj->a.unk94 = 0x180;
    obj->a.unk98 = 0x180;
    obj->a.unk9C = 0x460;
    b->unk94 = 0x180;
    b->unk98 = 0x100;
    b->unk9C = 0x180;
    b->unk7C.vy += obj->a.unk98;
    if (D_800A2FFC == 0) {
        D_800A301C++;
        D_800A3074++;
    }
    r = obj->a.rot.vy;
    sn = D_800854C0[r & 0xFFF];
    cs = D_800854C0[(r + 0x400) & 0xFFF];
    b->unk28 = 0xFFFF;
    b->unk7C.vx -= (sn * 128) >> 12;
    b->unk7C.vz -= (cs * 128) >> 12;
}

// NON_MATCHING: the original computes &obj->unk8 again for the second call in the first effect branch, so s0 and s1 swap there (12 lines)
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1", func_80035B38);
#else
extern Unk800358F0_Tbl D_800A2A90;

typedef struct {
    u8 pad0[0x44];
    s16 unk44;
    s16 unk46;
    s16 unk48;
    s16 unk4A;
} Sub80035B38;

void func_80035B38(void *arg0, void *arg1, Unk800584A4 *self) {
    Unk800584A4 *obj = &D_800A3564[self->unkA];
    Sub80035B38 *sub;
    Unk800584A4 *b;
    s32 params[6];
    Unk800358F0_Tbl ta = D_800A2A88;
    Unk800358F0_Tbl tb = D_800A2A90;
    SVECTOR sv;

    b = obj + 1;
    sub = (Sub80035B38 *)&obj->unk2C;
    if (obj->unk2A == 0) {
        return;
    }
    func_80032344((Unk80032344 *)obj, 1);
    if (obj->unkA6 < 0) {
        obj->unkA6 = 0;
    }
    if (b->unkA6 < 0) {
        b->unkA6 = 0;
    }
    switch (sub->unk48) {
    case 0:
    case 5:
    case 10:
        if (obj->unkA6 != 0 || b->unkA6 != 0) {
            sub->unk46 += obj->unkA6;
            sub->unk46 += b->unkA6;
            if (sub->unk46 >= 7) {
                sub->unk44 = 2;
                sub->unk48++;
            }
        }
        obj->unkA6 = 0;
        b->unkA6 = 0;
        func_80042538((Obj *)&obj->unk7C);
        func_80042538((Obj *)&b->unk7C);
        break;
    case 1:
    case 6:
    case 11:
        if (sub->unk44 != 0) {
            sub->unk44--;
        } else {
            sub->unk48++;
        }
        func_80042538((Obj *)&obj->unk7C);
        func_80042538((Obj *)&b->unk7C);
        break;
    case 2:
    case 7:
    case 12:
        (s16)func_8001E9DC(0x40);
        func_8004ACD4((SVECTOR *)obj);
        params[0] = (s16)func_8001E9DC(3) + 16;
        params[1] = func_80050974((SVECTOR *)obj, 0x3FFF);
        if (params[1] < 0x2800) {
            params[1] = 0x2800;
        }
        params[2] = func_800508F0((SVECTOR *)obj) * 4;
        params[3] = 0x400 - (s16)func_8001E9DC(0x180);
        params[4] = 0;
        params[5] = 0;
        func_8004FB78(params);
        params[0] = 0x15;
        params[1] = func_80050974((SVECTOR *)obj, 0x3FFF);
        if (params[1] < 0x2800) {
            params[1] = 0x2800;
        }
        params[2] = func_800508F0((SVECTOR *)obj) * 4;
        params[3] = 0x200;
        params[4] = 0;
        params[5] = 0;
        func_8004FB78(params);
        (s16)func_8001E9DC(0x40);
        sub->unk44 = 4;
        D_800A2A1A += 10;
        func_8003768C((SVECTOR *)obj, 0);
        func_80056ADC((SVECTOR *)obj, 0x1200);
        if (sub->unk48 == 2) {
            if ((s16)func_8001E9DC(20) < 16) {
                func_8004F364((Unk8002A35C *)obj, (s32)obj);
            } else {
                func_8004FA1C((SVECTOR *)obj);
            }
            obj->unk20 = D_801D70F0[tb.v[sub->unk4A]];
            func_8004DA48(obj, &obj->unk8, ta.v[sub->unk4A], 0, 0x40, 0, 0x1000, 0x20, 0);
            func_8004DA48(obj, &obj->unk8, ta.v[sub->unk4A], 0, 0x80, 0, 0x1000, 0x18, 0);
            func_8004DA48(obj, &obj->unk8, ta.v[sub->unk4A], 0, 0xC0, 0, 0x1000, 0x20, 0x200);
        } else if (sub->unk48 == 7) {
            obj->unk20 = D_801D723C[0];
            func_8004DA48(obj, &obj->unk8, tb.v[sub->unk4A], 0, 0x40, 0, 0x1000, 0x20, 0);
            func_8004DA48(obj, &obj->unk8, tb.v[sub->unk4A], 0, 0x80, 0, 0x1000, 0x18, 0);
            func_8004DA48(obj, &obj->unk8, tb.v[sub->unk4A], 0, 0xC0, 0, 0x1000, 0x20, 0x200);
        } else {
            func_8004DE24((Unk80032344 *)obj, 100);
            obj->unk2A = 0;
        }
        sub->unk48++;
        return;
    case 3:
    case 8:
    case 13:
        if (sub->unk44 == 0) {
            sub->unk44 = 20;
            sub->unk48++;
        } else {
            sub->unk44--;
        }
        return;
    case 4:
    case 9:
    case 14:
        obj->unkA6 = 0;
        b->unkA6 = 0;
        func_80042538((Obj *)&obj->unk7C);
        func_80042538((Obj *)&b->unk7C);
        if (sub->unk44 != 0) {
            sub->unk44--;
        } else {
            sub->unk46 = 0;
            sub->unk48++;
        }
        return;
    case 15:
        func_80042538((Obj *)&obj->unk7C);
        func_80042538((Obj *)&b->unk7C);
        break;
    }
}
#endif

#ifndef NON_MATCHING
INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", jtbl_8007A8F4);
#endif

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2A90);

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 pad6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 padE;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 pad1C;
    s32 unk20;
    u8 pad24[8];
    s16 unk2C;
    s16 pad2E;
    s16 unk30;
    u8 pad32[0xC];
    s16 unk3E;
    s16 unk40;
    s16 pad42;
    s16 unk44;
    s16 pad46;
    s16 unk48;
    s16 unk4A;
    s16 unk4C;
    u8 pad4E[0x24];
    s16 unk72;
    s16 unk74;
    u8 pad76[6];
    s16 unk7C;
    s16 unk7E;
    s16 unk80;
    s16 pad82;
    s16 unk84;
    s16 unk86;
    s16 unk88;
    u8 pad8A[0xA];
    s32 unk94;
    s32 unk98;
    s32 unk9C;
    u8 padA0[6];
    s16 unkA6;
    s16 unkA8;
} Unk800360C8;

extern struct {
    s32 unk0;
} D_801D7130;

void func_800360C8(Unk800360C8 *obj, s32 unused, s32 angle) {
    obj->unk2 = 0x480;
    obj->unk8 = 0;
    obj->unkA = angle << 9;
    obj->unkC = 0;
    obj->unk10 = 0x3000;
    obj->unk14 = 0x3000;
    obj->unk18 = 0x3000;
    obj->unk84 = 0;
    obj->unk86 = angle << 9;
    obj->unk88 = 0;
    obj->unkA6 = 0;
    obj->unkA8 = 0;
    obj->unk94 = 0x200;
    obj->unk98 = 0x400;
    obj->unk9C = 0x480;
    obj->unk7C = obj->unk0;
    obj->unk7E = obj->unk2;
    obj->unk80 = obj->unk4;
    obj->unk20 = D_801D7130.unk0;
    obj->unk74 = 0;
    obj->unk72 = 0;
}

extern s32 D_801D7238;
extern s32 D_801D71D8;

typedef struct {
    u8 pad0[0x44];
    s16 timer;
    s16 count;
    s16 state;
} Unk8003614C_State;

void func_8003614C(void *arg0, void *arg1, Unk800584A4 *self) {
    Unk800584A4 *obj = &D_800A3564[self->unkA];
    Unk8003614C_State *st = (Unk8003614C_State *)&obj->unk2C;
    s32 params[6];

    if (obj->unk2A == 0) {
        return;
    }
    func_80032344((Unk80032344 *)obj, 1);
    if (obj->unkA6 < 0) {
        obj->unkA6 = 0;
    }
    switch (st->state) {
    case 0:
    case 5:
    case 10:
        if (obj->unkA6 != 0) {
            st->count += obj->unkA6;
            if (st->count >= 7) {
                st->timer = 2;
                st->state++;
            }
        }
        obj->unkA6 = 0;
        func_80042538((Obj *)&obj->unk7C);
        break;
    case 1:
    case 6:
    case 11:
        if (st->timer != 0) {
            st->timer--;
        } else {
            st->state++;
        }
        func_80042538((Obj *)&obj->unk7C);
        break;
    case 2:
    case 7:
    case 12:
        func_8001E9DC(0x40);
        func_8004ACD4((SVECTOR *)obj);
        params[0] = (s16)func_8001E9DC(3) + 16;
        params[1] = func_80050974((SVECTOR *)obj, 0x3FFF);
        if (params[1] < 0x2800) {
            params[1] = 0x2800;
        }
        params[2] = func_800508F0((SVECTOR *)obj) * 4;
        params[3] = 0x400 - (s16)func_8001E9DC(0x180);
        params[4] = 0;
        params[5] = 0;
        func_8004FB78(params);
        params[0] = 0x15;
        params[1] = func_80050974((SVECTOR *)obj, 0x3FFF);
        if (params[1] < 0x2800) {
            params[1] = 0x2800;
        }
        params[2] = func_800508F0((SVECTOR *)obj) * 4;
        params[3] = 0x200;
        params[4] = 0;
        params[5] = 0;
        func_8004FB78(params);
        func_8001E9DC(0x40);
        st->timer = 4;
        D_800A2A1A += 10;
        func_8003768C((SVECTOR *)obj, 0);
        func_80056ADC((SVECTOR *)obj, 0x1200);
        if (st->state == 2) {
            if ((s16)func_8001E9DC(20) < 16) {
                func_8004F364((Unk8002A35C *)obj, (s32)obj);
            } else {
                func_8004FA1C((SVECTOR *)obj);
            }
            obj->unk20 = D_801D7238;
            func_8004DA48(obj, &obj->unk8, 0x10, 0, 0x40, 0, 0x2000, 0x20, 0);
            func_8004DA48(obj, &obj->unk8, 0x10, 0, 0x80, 0, 0x2000, 0x18, 0);
            func_8004DA48(obj, &obj->unk8, 0x10, 0, 0xC0, 0, 0x2000, 0x20, 0x200);
        } else if (st->state == 7) {
            obj->unk20 = D_801D71D8;
            func_8004DA48(obj, &obj->unk8, 0x52, 0, 0x40, 0, 0x2000, 0x20, 0);
            func_8004DA48(obj, &obj->unk8, 0x52, 0, 0x80, 0, 0x2000, 0x18, 0);
            func_8004DA48(obj, &obj->unk8, 0x52, 0, 0xC0, 0, 0x2000, 0x20, 0x200);
        } else {
            func_8004DE24((Unk80032344 *)obj, 100);
            obj->unk2A = 0;
        }
        st->state++;
        return;
    case 3:
    case 8:
    case 13:
        if (st->timer == 0) {
            st->timer = 20;
            st->state++;
        } else {
            st->timer--;
        }
        return;
    case 4:
    case 9:
    case 14:
        obj->unkA6 = 0;
        func_80042538((Obj *)&obj->unk7C);
        if (st->timer != 0) {
            st->timer--;
        } else {
            st->count = 0;
            st->state++;
        }
        return;
    case 15:
        func_80042538((Obj *)&obj->unk7C);
        break;
    }
}

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007A974);

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 pad6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 padE;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 pad1C;
    s32 unk20;
} Unk80036918;

extern s32 D_801D70F0[];

void func_800365C0(Unk80036918 *p, s16 type) {
    s16 idx;

    p->unk2 = 0x400;
    p->unk8 = 0;
    p->unkA = 0;
    p->unkC = 0;
    p->unk10 = 0x1000;
    p->unk14 = 0x1000;
    p->unk18 = 0x1000;
    idx = type - 7;
    p->unk0 = (p->unk0 & ~0x1FF) + 0x100;
    p->unk4 = (p->unk4 & ~0x1FF) + 0x100;
    if (idx < 92 || idx > 102) {
        idx = 0;
    }
    p->unk20 = D_801D70F0[idx];
}

void func_80036644(void *arg0, void *arg1, Unk800584A4 *self) {
    func_80032344((Unk80032344 *)&D_800A3564[self->unkA], 1);
}

// NON_MATCHING: registers and scheduling in both loops; the original reads the row width through a pointer, about 115 lines
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1", func_80036688);
#else
extern u16 *D_800A2F5C;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u8 pad6[0x1E];
    u16 col;
    u16 row;
} Unk80036688;

extern u16 D_800A79FE;

void func_80036688(Unk80036688 *obj) {
    u16 *cell;
    s16 col, row, h, i;

    obj->x &= ~0x1FF;
    obj->z &= ~0x1FF;
    D_800A79F0.cells[D_800A79F0.w * obj->row + obj->col].unk4 = NULL;
    col = (obj->x >> 8) + D_800A79F0.x * 2;
    row = (obj->z >> 8) + D_800A79F0.z * 2;
    h = 0xE80;
    for (i = 0; i < 6; i++) {
        cell = D_800A2F5C + (col + D_800A79FE * (row - 1)) * 5;
        cell[3] = h;
        cell[0] = h;
        cell[2] = h + 0x100;
        cell[1] = h + 0x100;
        cell = D_800A2F5C + (col + D_800A79FE * row) * 5;
        cell[3] = h;
        cell[0] = h;
        cell[2] = h + 0x100;
        cell[1] = h + 0x100;
        cell = D_800A2F5C + (col + D_800A79FE * (row + 1)) * 5;
        cell[3] = h;
        cell[0] = h;
        cell[2] = h + 0x100;
        cell[1] = h + 0x100;
        col++;
        h += 0x100;
    }
    for (i = 0; i < 2; i++) {
        cell = D_800A2F5C + (col + D_800A79FE * (row - 1)) * 5;
        cell[2] = cell[1] = cell[3] = cell[0] = h;
        cell = D_800A2F5C + (col + D_800A79FE * row) * 5;
        cell[2] = cell[1] = cell[3] = cell[0] = h;
        cell = D_800A2F5C + (col + D_800A79FE * (row + 1)) * 5;
        cell[2] = cell[1] = cell[3] = cell[0] = h;
        col++;
    }
}
#endif

void func_80036918(Unk80036918 *p, s16 type, s16 flag) {
    s16 idx;

    p->unk8 = 0;
    p->unkA = 0;
    p->unkC = 0;
    p->unk10 = 0x1000;
    p->unk14 = 0x1000;
    p->unk18 = 0x1000;
    idx = type - 19;
    p->unk0 = (p->unk0 & ~0x1FF) + 0x100;
    p->unk4 = (p->unk4 & ~0x1FF) + 0x100;
    if (idx < 92 || idx > 102) {
        idx = 0;
    }
    p->unk20 = D_801D70F0[idx];
    if (flag) {
        p->unk0 += 0x100;
    }
}

void func_800369B8(void *arg0, void *arg1, Unk800584A4 *self) {
    func_80032344((Unk80032344 *)&D_800A3564[self->unkA], 1);
}

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    char pad6[2];
    s16 unk8;
    s16 unkA;
    s16 unkC;
    char padE[2];
    s16 unk10;
    s16 state;
    s16 unk14;
    s16 id;
    s16 unk18;
    s16 unk1A;
} Unk800A7A20;

extern Unk800A7A20 D_800A7A20[50];
extern s16 D_800A30D4;
extern s16 D_800A3244;
extern SVECTOR D_800A30AC;

typedef struct {
    Unk8002A35C pos;
    u8 pad6[0xA];
    s16 unk10;
    s16 unk12;
    s16 unk14;
    u8 pad16[0x4C];
    s16 unk62;
} Unk800369FC;

void func_800369FC(Unk800369FC *obj, s16 arg1, s16 spread, s16 flag, s16 arg4) {
    SVECTOR v;
    SVECTOR r;
    VECTOR out;
    MATRIX m;
    s16 i;

    if (D_800A30D4 >= 50) {
        return;
    }
    if (flag != 0) {
        D_800A3244++;
    }
    if (spread == 0) {
        spread = 16;
    }
    for (i = 0; i < 50; i++) {
        if (D_800A7A20[i].state == -1) {
            continue;
        }
        D_800A7A20[i].x = obj->pos.x;
        D_800A7A20[i].y = obj->pos.y + 0x276;
        D_800A7A20[i].z = obj->pos.z;
        D_800A7A20[i].id = obj->unk62;
        D_800A7A20[i].unk14 = obj->unk12;
        v.vx = -0x6E;
        v.vy = 0;
        v.vz = 0x258;
        r.vx = 0;
        r.vy = obj->unk12;
        r.vz = 0;
        func_80023C7C(&D_800A30AC, &D_801FB868);
        ApplyMatrix(&D_801FB868, (SVECTOR *)D_800A351C + 7, &out);
        D_800A7A20[i].x = obj->pos.x + out.vx;
        D_800A7A20[i].y = obj->pos.y + out.vy;
        D_800A7A20[i].z = obj->pos.z + out.vz;
        v.vx = 0;
        v.vy = 0;
        v.vz = func_8001E9DC(0x40) + 0x1A4;
        r.vx = obj->unk10 + (func_8001E9DC(spread * 2) - spread);
        r.vx = arg4 + (func_8001E9DC(spread * 2) - spread);
        r.vy = obj->unk12 + (func_8001E9DC(spread * 2) - spread);
        r.vz = obj->unk14;
        func_80023660(&r, &D_801FB868);
        ApplyMatrix(&D_801FB868, &v, &out);
        D_800A7A20[i].unk8 = out.vx;
        D_800A7A20[i].unkA = out.vy;
        D_800A7A20[i].unkC = out.vz;
        if (flag != 0) {
            D_800A7A20[i].unk18 = 2;
        } else {
            D_800A7A20[i].unk18 = 0;
        }
        D_800A7A20[i].unk10 = 20;
        D_800A7A20[i].state = -1;
        D_800A7A20[i].unk1A = arg1;
        D_800A7A20[i].x -= D_800A7A20[i].unk8 >> 1;
        D_800A7A20[i].y -= D_800A7A20[i].unkA >> 1;
        D_800A7A20[i].z -= D_800A7A20[i].unkC >> 1;
        D_800A30D4++;
        return;
    }
}

extern s16 D_800A336C;

s16 func_80036DE8(Unk8002A35C *pos, s16 type, s16 arg2, s16 arg3) {
    s16 i;

    if (D_800A30D4 >= 50) {
        return 0xFF;
    }
    for (i = 0; i < 50; i++) {
        if (D_800A7A20[i].state != -1) {
            D_800A7A20[i].x = pos->x;
            D_800A7A20[i].y = pos->y;
            D_800A7A20[i].z = pos->z;
            D_800A30D4++;
            D_800A7A20[i].unk8 = type;
            D_800A7A20[i].unkA = 0;
            D_800A7A20[i].unkC = arg2;
            D_800A7A20[i].unk18 = 1;
            D_800A7A20[i].unk10 = 2;
            D_800A7A20[i].state = -1;
            D_800A7A20[i].unk1A = arg3;
            D_800A7A20[i].id = D_800A336C;
            return i;
        }
    }
    return 0xFF;
}

extern void *D_801F7D34;
extern void func_80037D64();

void func_80036F28(void) {
    s16 i;

    D_800A3244 = 0;
    D_801F7D34 = func_80021264(func_80037D64, 1, 6);
    for (i = 0; i < 50; i++) {
        D_800A7A20[i].state = 0;
    }
    D_800A30D4 = 0;
}

typedef struct {
    u8 unk0;
    u8 unk1;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    u8 pad10[0x12];
    s16 unk22;
    u8 pad24[0x1A];
    s16 unk3E;
    u8 pad40[2];
    s16 unk42;
} Unk8005B554_114;

typedef struct {
    s16 pad0;
    s16 unk2;
    s16 unk4;
    u8 pad6[0xA];
    s16 unk10;
    u16 unk12;
    s16 unk14;
    u8 pad16[0x16];
    s16 unk2C;
    s16 unk2E;
    s16 unk30;
    s16 unk32;
    u16 unk34;
    u8 pad36[0x16];
    s16 unk4C;
    s16 unk4E;
    s16 unk50;
    u8 pad52[0x10];
    s16 unk62;
    u8 unk64[2];
    u16 unk66;
    u8 pad68[2];
    s16 unk6A;
    s32 unk6C;
    u32 unk70;
    u8 pad74[4];
    u16 unk78;
    u8 pad7A[0x1A];
    u8 unk94[0x1C];
    s32 unkB0;
    u8 padB4[0xA];
    s16 unkBE;
    u8 padC0[6];
    s16 unkC6;
    u8 padC8[6];
    s16 unkCE;
    u8 padD0[0x20];
    s16 unkF0;
    s16 unkF2;
    s16 unkF4;
    s16 unkF6;
    s16 unkF8[3];
    s16 unkFE;
    s16 unk100;
    u8 pad102[0x12];
    Unk8005B554_114 unk114;
} Unk8005B554;

typedef struct {
    SVECTOR pos;
    SVECTOR rot;
    SVECTOR vel;
    VECTOR scale;
    u8 *model;
    s16 vy;
    s16 unk2E;
    s16 timer;
    s16 kind;
    s16 bounces;
} Unk800371CC;

extern void func_800371CC();
extern MATRIX *func_80023C7C(SVECTOR *r, MATRIX *m);

void func_80036FAC(Unk8005B554 *obj, s16 i) {
    Unk800436E4_Probe probe;
    SVECTOR ofs;
    VECTOR v;
    s16 models[3] = {30, 25, 26};
    Unk8003BA6C_Task *t;
    Unk800371CC *d;

    t = func_80021264(func_800371CC, 1, 0x38);
    if (t == NULL) {
        return;
    }
    d = (Unk800371CC *)t->data;
    d->pos.vx = obj->pad0;
    d->pos.vy = obj->unk2 + 0x100;
    d->pos.vz = obj->unk4;
    d->rot.vx = obj->unk10;
    d->rot.vy = obj->unk12;
    d->rot.vz = obj->unk14;
    ofs.vx = -0x100;
    ofs.vy = 0;
    ofs.vz = 0x10E;
    func_80023C7C(&d->rot, &D_801FB868);
    ApplyMatrix(&D_801FB868, &ofs, &v);
    d->pos.vx += v.vx;
    d->pos.vy += v.vy;
    d->pos.vz += v.vz;
    d->vel.vx = 0;
    d->vel.vy = 0;
    d->vel.vz = 0x40;
    d->scale.vx = 0x800;
    d->scale.vy = 0x800;
    d->scale.vz = 0x800;
    d->vy = 100;
    d->unk2E = 0;
    d->timer = 0x30;
    d->model = (u8 *)D_801D70F0[models[i]];
    d->kind = i;
    d->bounces = 2;
    probe.x = d->pos.vx;
    probe.y = d->pos.vy;
    probe.z = d->pos.vz;
    probe.unk8 = 0;
    probe.unkA = 0;
    probe.unkC = 0;
    probe.unk10 = 0;
    probe.unk12 = 0;
    probe.unk14 = 0;
    probe.unk18 = 0x40;
    probe.unk1C = 0x80;
    probe.unk20 = 0x40;
    probe.hit = 0;
    probe.unk28 = 1;
    probe.unk34 = 0;
    probe.floor = -1;
    func_80041C48(&probe);
    func_80042570(&probe);
    if (probe.hit != 0) {
        d->vel.vz = 0;
    }
}

extern void func_8003768C(SVECTOR *pos, s16 arg1);
extern void func_8004ACD4(SVECTOR *pos);
extern void func_8004B3C8(SVECTOR *pos);
extern void func_8004BBF8(SVECTOR *pos);
extern void func_80056ADC(SVECTOR *v, s16 arg1);
extern MATRIX *func_80023C7C(SVECTOR *r, MATRIX *m);

void func_800371CC(void) {
    Unk800371CC *obj = (Unk800371CC *)D_800A317C->vals;
    Unk80032344_Face *f;
    VECTOR v;
    SVECTOR rot;
    s16 floor[2];
    Unk800436E4_Probe probe;
    s32 params[6];

    PushMatrix();
    LoadAverageShort12(&obj->pos, &D_800A3194, 0x1000, -0x1000, &D_800A349C);
    ApplyMatrix(&D_801C0B64, &D_800A349C, &D_801C1EC4);
    RotMatrix(&obj->rot, &D_801FB868);
    ScaleMatrix(&D_801FB868, &obj->scale);
    MulMatrix2(&D_801C0B64, &D_801FB868);
    SetRotMatrix(&D_801FB868);
    func_80070C9C(&D_801FB868, &D_801C1EC4);
    SetTransMatrix(&D_801FB868);
    f = (Unk80032344_Face *)(obj->model + 8);
    do {
        D_8007FF9C[f->flags & 0x1F](f);
    } while (!(f++->flags & 0x80));
    rot.vx = 0;
    rot.vy = obj->rot.vy;
    rot.vz = 0;
    func_80023C7C(&rot, &D_801FB868);
    ApplyMatrix(&D_801FB868, &obj->vel, &v);
    PopMatrix();
    obj->vy -= 8;
    obj->pos.vx += v.vx;
    obj->pos.vy += obj->vy;
    obj->pos.vz += v.vz;
    obj->rot.vx += 0x80;
    obj->rot.vz += 0x20;
    probe.x = obj->pos.vx;
    probe.y = obj->pos.vy;
    probe.z = obj->pos.vz;
    probe.unk8 = 0;
    probe.unkA = 0;
    probe.unkC = 0;
    probe.unk10 = 0;
    probe.unk12 = 0;
    probe.unk14 = 0;
    probe.unk18 = 0x40;
    probe.unk1C = 0x80;
    probe.unk20 = 0x40;
    probe.hit = 0;
    probe.unk28 = 1;
    probe.unk34 = 0;
    probe.floor = -1;
    func_80041C48(&probe);
    func_80042570(&probe);
    if (probe.hit != 0) {
        obj->vel.vz >>= 1;
        obj->pos.vx += probe.unk10;
        obj->pos.vz += probe.unk14;
    }
    floor[0] = probe.floor;
    floor[1] = func_80023E80(obj, (s32 *)&floor[1], (s32 *)&floor[1]);
    if (floor[0] == -1) {
        floor[0] = floor[1];
    }
    if (floor[0] >= obj->pos.vy) {
        obj->pos.vy = floor[0];
        obj->vy = -(obj->vy / 2);
        if (obj->bounces != 0) {
            params[0] = 0x27;
            params[1] = func_80050974(&obj->pos, obj->bounces << 12);
            params[2] = func_800508F0(&obj->pos) * 4;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            func_8004FB78(params);
            obj->bounces--;
        }
    }
    if (--obj->timer <= 0) {
        func_80056ADC(&obj->pos, 0xE00);
        switch (obj->kind) {
        case 0:
            params[0] = 0x11;
            params[1] = func_80050974(&obj->pos, 0x3FFF);
            if (params[1] < 0x2000) {
                params[1] = 0x2000;
            }
            params[2] = func_800508F0(&obj->pos) * 4;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            func_8004FB78(params);
            func_8004ACD4(&obj->pos);
            func_8003768C(&obj->pos, obj->kind);
            break;
        case 1:
            params[0] = 0x13;
            params[1] = func_80050974(&obj->pos, 0x3FFF);
            params[2] = func_800508F0(&obj->pos) * 4;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            func_8004FB78(params);
            func_8004B3C8(&obj->pos);
            func_8003768C(&obj->pos, obj->kind);
            break;
        case 2:
            func_8004BBF8(&obj->pos);
            break;
        }
        obj->timer = 0x1E;
        obj->vy = 0x400;
        obj->rot.vx = 0;
        obj->rot.vz = 0;
        D_800A2A1A += 10;
        func_80021554();
    }
}

typedef struct {
    Unk8002A35C pos;
    u8 pad6[2];
    u8 unk8[64];
    u8 unk48[64];
    s16 unk88;
    s16 unk8A;
    s16 unk8C;
    s16 unk8E;
    s16 unk90;
    s16 unk92;
    s16 unk94;
    s16 unk96;
    s16 unk98;
} Unk8003768C;

extern void func_80037790();

void func_8003768C(SVECTOR *pos, s16 arg1) {
    Unk8003BA6C_Task *task;
    Unk8003768C *d;
    s16 i;

    task = func_80021264(func_80037790, 1, 0x9A);
    if (task == NULL) {
        return;
    }
    d = (Unk8003768C *)task->data;
    for (i = 0; i < 64; i++) {
        d->unk8[i] = 0;
        d->unk48[i] = 0;
    }
    d->pos.x = pos->vx;
    d->pos.y = pos->vy;
    d->pos.z = pos->vz;
    d->unk88 = (pos->vx >> 8) + D_800A79F0.x * 2;
    d->unk8A = (pos->vz >> 8) + D_800A79F0.z * 2;
    d->unk8C = 2;
    d->unk8E = 2;
    d->unk90 = 3;
    d->unk94 = 7;
    d->unk92 = pos->vy + 0x200;
    d->unk96 = 20;
    d->unk98 = arg1;
}

// NON_MATCHING: register allocation and scheduling
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1", func_80037790);
#else
typedef struct {
    s16 x, y, z;
    u8 pad6[2];
    u8 grid[2][0x40];
    u8 pad88[4];
    s16 x0;
    s16 z0;
    s16 len;
    u8 pad92[2];
    s16 count;
    s16 unk96;
    s16 unk98;
} Unk80037790;

typedef struct {
    s16 d[4][2];
} Unk80037790_Dirs;

extern Unk80037790_Dirs D_8007A974;
extern u8 D_8007C450[];
extern s16 D_801C1EDC;

void func_80037790(void) {
    Unk80037790 *d = (Unk80037790 *)D_800A317C->vals;
    Unk80037790_Dirs dirs = D_8007A974;
    Unk800436E4_Probe probe;
    u8 *grid;
    s32 px;
    s32 pz;
    s16 x;
    s16 z;
    s16 len;
    SVECTOR sv;
    s16 type;
    s16 yoff;
    s16 dir;
    s16 dx;
    s16 dz;
    s16 k;
    s16 i;

    x = d->x0;
    z = d->z0;
    len = d->len;
    if (d->unk98 != 0) {
        type = -0x400;
    } else {
        type = d->unk96;
    }
    probe.unk18 = 0xFA;
    probe.unk1C = 0x200;
    probe.unk20 = 0xFA;
    probe.unkA = 0;
    probe.unk28 = 0;
    probe.unk34 = type;
    if (d->count == 7) {
        probe.x = d->x;
        probe.y = d->y - 300;
        probe.unk10 = 0;
        probe.unk12 = 0;
        probe.unk14 = 0;
        probe.unk1C = 0x72C;
        probe.hit = 0;
        probe.z = d->z;
        func_80041C48(&probe);
        probe.x = d->x;
        probe.y = d->y - 300;
        probe.z = d->z;
        probe.unk36 = func_80036DE8((Unk8002A35C *)&probe, x - 3, z - 3, type);
        if (probe.unk36 != 0xFF) {
            func_80042570(&probe);
            if (D_801C1EDC != 0 && probe.hit == 0) {
                func_800430AC((Obj *)&probe, 0);
            }
        }
        if (probe.hit != 0) {
            d->x += probe.unk10;
            d->z += probe.unk14;
            if (probe.unk10 > 0) {
                i = 0;
                do {
                    d->grid[0][i * 7 + 2] = 1;
                    d->grid[1][i * 7 + 2] = 1;
                    i++;
                } while (i < 7);
            } else if (probe.unk10 < 0) {
                i = 0;
                do {
                    d->grid[0][i * 7 + 4] = 1;
                    d->grid[1][i * 7 + 4] = 1;
                    i++;
                } while (i < 7);
            }
            i = 0;
            if (probe.unk14 > 0) {
                do {
                    d->grid[0][14 + i] = 1;
                    d->grid[1][14 + i] = 1;
                    i++;
                } while (i < 7);
            } else if (probe.unk14 < 0) {
                do {
                    d->grid[0][28 + i] = 1;
                    d->grid[1][28 + i] = 1;
                    i++;
                } while (i < 7);
            }
        }
        d->count--;
        return;
    }
    if (!(d->count & 1)) {
        yoff = 0;
        grid = d->grid[0];
    } else {
        yoff = 0x300;
        grid = d->grid[1];
    }
    dir = 0;
    do {
        dx = dirs.d[dir][0];
        dz = dirs.d[dir][1];
        for (i = 1; i < len; i++) {
            k = x + z * 7;
            if (grid[D_8007C450[k]] != 0) {
                grid[k] = 3;
            } else {
                probe.y = yoff + d->y;
                px = (x - 3) << 9;
                probe.x = d->x + px;
                pz = (z - 3) << 9;
                probe.hit = 0;
                probe.z = d->z + pz;
                func_80041C48(&probe);
                if (probe.hit != 0) {
                    grid[k] = 4;
                }
                probe.y = yoff + d->y;
                probe.x = d->x + px;
                probe.z = d->z + pz;
                probe.unk36 = func_80036DE8((Unk8002A35C *)&probe, x - 3, z - 3, type);
                if (probe.unk36 != 0xFF) {
                    func_80042570(&probe);
                    if (probe.hit != 0) {
                        grid[k] = 1;
                    } else if (D_801C1EDC != 0) {
                        func_800430AC((Obj *)&probe, 3);
                    }
                }
            }
            x += dx;
            z += dz;
        }
        dir++;
    } while (dir < 4);
    if (d->count & 1) {
        d->x0--;
        d->z0--;
        d->unk96--;
        d->len += 2;
    }
    if (--d->count == 0) {
        func_80021554();
    }
}
#endif

int abs(int);

// NON_MATCHING: the deactivation blocks share one copy at the loop end in the original, registers (155 lines)
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1", func_80037D64);
#else
typedef struct {
    Unk80041178 o;
    SVECTOR pos;
} Unk80037D64_Probe;

extern Grid D_800A79F0;
extern s16 D_800A30D4;
extern s32 func_80043930();
extern void func_8005A42C(SVECTOR *pos, s32 arg1, s16 arg2);
extern void func_8004D1D8(SVECTOR *pos, SVECTOR *dir, s16 arg2);
extern s32 func_800385F4(SVECTOR *pos, SVECTOR *d);
extern s32 func_80038B00(SVECTOR *pos, SVECTOR *d, s16 kind, s16 damage);

void func_80037D64(void) {
    Unk80041178List *list = D_801F7D28->list;
    Unk80037D64_Probe probe;
    VECTOR unused;
    SVECTOR unused2;
    Unk80041178 *o;
    s16 wx;
    s16 wz;
    s32 dx;
    s32 dz;
    s32 ox;
    s32 oz;
    s16 i;
    s16 j;
    s16 k;

    if (D_800A30D4 == 0) {
        return;
    }
    wz = (D_800A79F0.unkC >> 1) + 0x100;
    wx = (D_800A79F0.unkA >> 1) + 0x100;
    SetRotMatrix(&D_801C0B64);
    SetTransMatrix(&D_801C0B64);
    for (i = 0; i < 50; i++) {
        if (D_800A7A20[i].state == 0) {
            continue;
        }
        if (D_800A7A20[i].unk18 == 1) {
            if (--D_800A7A20[i].unk10 == 0) {
                D_800A7A20[i].state = 0;
                D_800A30D4--;
                continue;
            }
            for (j = 0; j < list->count; j++) {
                o = list->entries[j].obj;
                if (D_800A7A20[i].y + 0x200 < o->y) {
                    continue;
                }
                dx = D_800A7A20[i].x - o->x;
                dz = D_800A7A20[i].z - o->z;
                ox = o->unk18 - (abs(dx) - 0x78);
                oz = o->unk20 - (abs(dz) - 0x78);
                if (ox > 0 && oz > 0 && D_800A7A20[i].y < o->y + o->unk1C) {
                    o->unk2C++;
                    o->unk36 = i;
                    o->unk2A += D_800A7A20[i].unk1A;
                    if (D_800A7A20[i].unk1A > 0) {
                        func_8005A42C((SVECTOR *)o, 600, 0x1000);
                    }
                }
            }
            continue;
        }
        probe.o.unk18 = 0x10;
        probe.o.unk1C = 0x20;
        probe.o.unk20 = 0xFA;
        probe.o.unk10 = 0;
        probe.o.unk12 = 0;
        probe.o.unk14 = 0;
        probe.o.unkA = -D_800A7A20[i].unk14;
        probe.o.unk36 = i;
        probe.o.unk2C = 0;
        probe.o.unk28 = 0;
        probe.o.unk34 = D_800A7A20[i].unk1A;
        probe.pos.vx = D_800A7A20[i].x;
        probe.pos.vy = D_800A7A20[i].y;
        probe.pos.vz = D_800A7A20[i].z;
        probe.o.x = D_800A7A20[i].x + (D_800A7A20[i].unk8 >> 1);
        probe.o.y = D_800A7A20[i].y - 0x10;
        probe.o.z = D_800A7A20[i].z + (D_800A7A20[i].unkC >> 1);
        D_800A7A20[i].x += D_800A7A20[i].unk8;
        D_800A7A20[i].y += D_800A7A20[i].unkA;
        D_800A7A20[i].z += D_800A7A20[i].unkC;
        if (D_800A7A20[i].x < -wx || D_800A7A20[i].z < -wz || D_800A7A20[i].x > wx || D_800A7A20[i].z > wz) {
            D_800A7A20[i].state = 0;
            D_800A30D4--;
            continue;
        }
        for (j = 0; j < list->count; j++) {
            o = list->entries[j].obj;
            if (D_800A7A20[i].id == o->unk37) {
                continue;
            }
            if ((s16)(probe.o.y + probe.o.unk1C) < o->y) {
                continue;
            }
            dx = probe.o.x - o->x;
            dz = probe.o.z - o->z;
            if (probe.o.unk18 + o->unk18 - abs(dx) > 0 && probe.o.unk20 + o->unk20 - abs(dz) > 0 &&
                probe.o.y < o->y + o->unk1C && func_80043930(&probe, &D_800A7A20[i], o) <= 0xFA) {
                o->unk2C++;
                o->unk36 = i;
                o->unk2A += D_800A7A20[i].unk1A;
                D_800A7A20[i].state = 0;
                D_800A30D4--;
                if (D_800A7A20[i].unk18 != 2) {
                    func_8005A42C((SVECTOR *)o, D_800A7A20[i].y - o->y, 0x200);
                } else {
                    func_80038554((SVECTOR *)&D_800A7A20[i]);
                }
                break;
            }
        }
        if (D_800A7A20[i].state == 0) {
            continue;
        }
        for (k = 0; k < 2; k++) {
            if (k == 0) {
                probe.o.unk2C = func_80038B00(&probe.pos, (SVECTOR *)&D_800A7A28[i], i, D_800A7A20[i].unk1A);
            } else if (D_800A7A20[i].unk10 != 0x14) {
                probe.o.unk2C = func_800385F4(&probe.pos, (SVECTOR *)&D_800A7A28[i]);
            }
            if (probe.o.unk2C != 0) {
                D_800A7A20[i].unk10 = 0;
                if (D_800A7A20[i].unk18 != 0) {
                    func_80038554((SVECTOR *)&D_800A7A20[i]);
                } else {
                    func_8004D1D8((SVECTOR *)&D_800A7A20[i], (SVECTOR *)&D_800A7A28[i], 0);
                }
                break;
            }
        }
        if (--D_800A7A20[i].unk10 < 0) {
            D_800A7A20[i].state = 0;
            D_800A30D4--;
        }
    }
}
#endif

extern void func_8004ACD4(SVECTOR *pos);
extern void func_80056ADC(SVECTOR *v, s16 arg1);

void func_80038554(SVECTOR *pos) {
    s32 params[6];

    D_800A3244--;
    func_8003768C(pos, 0);
    func_8004ACD4(pos);
    func_80056ADC(pos, 0xE00);
    params[0] = 0x10;
    params[1] = func_80050974(pos, 0x3FFF);
    params[2] = func_800508F0(pos) * 4;
    params[3] = 0x400;
    params[4] = 0;
    params[5] = 0;
    func_8004FB78(params);
}

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u8 pad6[4];
    s16 angle;
    u8 padC[4];
    s16 unk10;
    u8 pad12[2];
    s16 unk14;
    u8 pad16[2];
    s32 w;
    s32 h;
    s32 d;
    u8 pad24[6];
    s16 unk2A;
    s16 unk2C;
    u8 pad2E[8];
    s8 unk36;
    u8 pad37;
} Unk800418DC;

// NON_MATCHING: registers; the original hoists y + 10 and the segment ends out of the box loop
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1", func_800385F4);
#else
typedef struct {
    s32 x;
    s32 z;
} Unk800385F4_Pt;

extern u16 D_800A79F2;
extern u16 D_800A79F4;
extern s32 *D_800A32B4;
extern Unk800418DC *D_800A300C;

s32 func_800385F4(SVECTOR *pos, SVECTOR *d) {
    Unk800385F4_Pt pt[4];
    SVECTOR mid;
    s16 *cell;
    Unk800418DC *b;
    s16 y;
    s32 x0, z0, x1, z1;
    s32 dx, dz;
    s32 ax, az;
    s32 a, bb;
    s32 cw, sh, ch, sw;
    s32 ox, oz;
    s16 hit;
    s16 n;
    s16 i;
    s16 idx;

    if ((pos->vx < 0 ? -pos->vx : pos->vx) < 0x4000 && (pos->vz < 0 ? -pos->vz : pos->vz) < 0x4000) {
        cell = (s16 *)D_800A32B4[(pos->vx + (D_800A79F2 << 9)) / 1024 + ((pos->vz + (D_800A79F4 << 9)) / 1024 << 5)];
        y = pos->vy;
        mid.vx = pos->vx + (d->vx >> 1);
        mid.vz = pos->vz + (d->vz >> 1);
        x0 = pos->vx;
        z0 = pos->vz;
        dx = d->vx;
        dz = d->vz;
        x1 = x0 + dx;
        z1 = z0 + dz;
        while ((idx = *cell++) != -1) {
            b = &D_800A300C[idx];
            if ((s16)(y + 10) >= b->y && (s16)(y - 10) < b->y + b->h) {
                hit = 0;
                if (!(b->angle & 0x7FF)) {
                    ax = mid.vx - b->x;
                    az = mid.vz - b->z;
                    if (ax < 0) {
                        ax = -ax;
                    }
                    if (az < 0) {
                        az = -az;
                    }
                    if (b->w - (ax - 250) > 0 && b->d - (az - 250) > 0) {
                        hit = -1;
                    }
                } else {
                    hit = -1;
                }
                if (hit) {
                    a = D_800854C0[(b->angle + 0x400) & 0xFFF];
                    bb = D_800854C0[(b->angle + 0x800) & 0xFFF];
                    cw = a * b->w;
                    sh = bb * b->d;
                    ch = a * b->d;
                    sw = bb * b->w;
                    ox = (cw + sh) >> 12;
                    oz = (sw - ch) >> 12;
                    pt[0].x = b->x - ox;
                    pt[0].z = b->z - oz;
                    pt[2].x = b->x + ox;
                    pt[2].z = b->z + oz;
                    ox = (cw - sh) >> 12;
                    oz = (sw + ch) >> 12;
                    pt[1].x = b->x - ox;
                    pt[1].z = b->z - oz;
                    pt[3].x = b->x + ox;
                    pt[3].z = b->z + oz;
                    n = 0;
                    for (i = 0; i < 4; i++) {
                        if ((z0 - pt[i].z) * (x1 - x0) >= (x0 - pt[i].x) * (z1 - z0)) {
                            n++;
                        } else {
                            n--;
                        }
                    }
                    if ((n < 0 ? -n : n) == 4) {
                        continue;
                    }
                    n = 0;
                    for (i = 0; i < 4; i++) {
                        if ((z1 - pt[i].z) * ((x1 - dz) - x1) >= (x1 - pt[i].x) * ((z1 + dx) - z1)) {
                            n++;
                        } else {
                            n--;
                        }
                    }
                    if (n == 4) {
                        continue;
                    }
                    if (n == -4) {
                        n = 0;
                        for (i = 0; i < 4; i++) {
                            if ((z0 - pt[i].z) * ((x0 - dz) - x0) >= (x0 - pt[i].x) * ((z0 + dx) - z0)) {
                                n++;
                            } else {
                                n--;
                            }
                        }
                        if (n == -4) {
                            continue;
                        }
                    }
                    return -1;
                }
            }
        }
    }
    return 0;
}
#endif

// NON_MATCHING: registers, scheduling and branch layout
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1", func_80038B00);
#else
extern Obj *D_800A5E90[];
extern s16 D_800A2F3C;
extern s32 func_8002A3C4();

s32 func_80038B00(SVECTOR *pos, SVECTOR *d, s16 kind, s16 damage) {
    Unk800385F4_Pt pt[4];
    SVECTOR mid;
    Unk800418DC *b;
    s16 top, bot;
    s32 range;
    s32 x0, z0, x1, z1, x2, z2, x3, z3;
    s32 dx, dz;
    s32 ax, az;
    s32 a, bb;
    s32 cw, sh, ch, sw;
    s32 ox, oz;
    s16 hit;
    s16 n;
    s16 i;
    s16 k;

    if (D_800A2F3C == 0) {
        return 0;
    }
    if ((pos->vx < 0 ? -pos->vx : pos->vx) >= 0x4000 || (pos->vz < 0 ? -pos->vz : pos->vz) >= 0x4000) {
        return 0;
    }
    mid.vx = pos->vx + (d->vx >> 1);
    mid.vy = pos->vy;
    top = pos->vy + 10;
    bot = pos->vy - 10;
    mid.vz = pos->vz + (d->vz >> 1);
    switch (D_800A307C) {
    case 0:
        range = 0x800;
        break;
    case 3:
    case 8:
    case 13:
    case 18:
    case 22:
        range = 9999;
        break;
    default:
        range = 0x500;
        break;
    }
    x0 = pos->vx;
    z0 = pos->vz;
    dx = d->vx;
    dz = d->vz;
    x1 = x0 + dx;
    z1 = z0 + dz;
    x2 = x1 - dz;
    z2 = z1 + dx;
    x3 = x0 - dz;
    z3 = z0 + dx;
    for (i = 0; i < D_800A2F3C; i++) {
        b = (Unk800418DC *)D_800A5E90[i];
        if (top < b->y || b->y + b->h < bot) {
            continue;
        }
        if (func_8002A3C4(&mid, b) > range) {
            continue;
        }
        hit = 0;
        if (!(b->angle & 0x7FF)) {
            ax = mid.vx - b->x;
            az = mid.vz - b->z;
            if (ax < 0) {
                ax = -ax;
            }
            if (az < 0) {
                az = -az;
            }
            if (b->w - (ax - 250) > 0 && b->d - (az - 250) > 0) {
                hit = -1;
            }
        } else {
            hit = -1;
        }
        if (!hit) {
            continue;
        }
        a = D_800854C0[(b->angle + 0x400) & 0xFFF];
        bb = D_800854C0[(b->angle + 0x800) & 0xFFF];
        cw = a * b->w;
        sh = bb * b->d;
        ch = a * b->d;
        sw = bb * b->w;
        ox = (cw + sh) >> 12;
        oz = (sw - ch) >> 12;
        pt[0].x = b->x - ox;
        pt[0].z = b->z - oz;
        pt[2].x = b->x + ox;
        pt[2].z = b->z + oz;
        ox = (cw - sh) >> 12;
        oz = (sw + ch) >> 12;
        pt[1].x = b->x - ox;
        pt[1].z = b->z - oz;
        pt[3].x = b->x + ox;
        pt[3].z = b->z + oz;
        n = 0;
        for (k = 0; k < 4; k++) {
            if ((z0 - pt[k].z) * (x1 - x0) >= (x0 - pt[k].x) * (z1 - z0)) {
                n++;
            } else {
                n--;
            }
        }
        if ((n < 0 ? -n : n) == 4) {
            continue;
        }
        n = 0;
        for (k = 0; k < 4; k++) {
            if ((z1 - pt[k].z) * (x2 - x1) >= (x1 - pt[k].x) * (z2 - z1)) {
                n++;
            } else {
                n--;
            }
        }
        if (n == 4) {
            continue;
        }
        if (n == -4) {
            n = 0;
            for (k = 0; k < 4; k++) {
                if ((z0 - pt[k].z) * (x3 - x0) >= (x0 - pt[k].x) * (z3 - z0)) {
                    n++;
                } else {
                    n--;
                }
            }
            if (n == -4) {
                continue;
            }
        }
        b->unk36 = kind;
        b->unk2C++;
        b->unk2A += damage;
        return -1;
    }
    return 0;
}
#endif

#ifndef NON_MATCHING
INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", jtbl_8007A984);
#endif

typedef struct {
    s16 x;
    s16 z;
    s16 unk4;
    s16 links[4];
    s16 unkE[4];
    s16 unk16;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
} Unk80043CC4;

extern Unk80043CC4 *D_800A3084;
extern s16 D_800A31DC;

extern s16 D_800A3464;
extern s16 D_800A7F98[];
extern u8 *D_800A340C;
void func_800391E0(s16 i);

void func_800390B8(void) {
    s16 i;
    s16 j;
    Unk80043CC4 *node;
    u8 unused[16];

    D_800A3464 = 0;
    for (i = 0; i < D_800A31DC; i++) {
        node = &D_800A3084[i];
        if (node->unk16 != 0) {
            D_800A7F98[node->unk18] = i;
            D_800A3464++;
        }
        func_800391E0(i);
        for (j = 0; j < D_800A31DC; j++) {
            D_800A340C[j * 256 + i] = D_800A3084[j].unk1C;
        }
    }
}

extern s16 D_800A31D4;
typedef struct {
    s16 node;
    s16 dist;
} PathStep;

extern PathStep D_801FB9C8[];

void func_800391E0(s16 start) {
    volatile s16 count;
    PathStep *queue;
    s32 i;
    s32 head;
    s32 tail;
    s32 cur;
    s32 dist;
    s32 next;
    s16 found;

    queue = D_801FB9C8;
    D_800A31D4++;
    for (i = 0; i < D_800A31DC; i++) {
        queue[i].node = -1;
        queue[i].dist = -1;
    }
    queue[0].node = start;
    queue[0].dist = 1;
    count = D_800A31DC;
    D_800A3084[start].unk1C = start;
    D_800A3084[start].unk1A = D_800A31D4;
    D_800A3084[start].unk4 = 1;
    head = 0;
    tail = 1;
    while (tail + 1 < count) {
        for (i = head; i < tail; i++) {
            cur = queue[i].node;
            dist = queue[i].dist;
            found = 0;
            head++;
            next = D_800A3084[cur].links[0];
            if (next != -1 && D_800A3084[next].unk1A != D_800A31D4) {
                D_800A3084[next].unk1A = D_800A31D4;
                D_800A3084[next].unk1C = cur;
                D_800A3084[next].unk4 = dist + 1;
                queue[tail].node = next;
                queue[tail].dist = dist + 1;
                found = -1;
                tail++;
            }
            next = D_800A3084[cur].links[1];
            if (next != -1 && D_800A3084[next].unk1A != D_800A31D4) {
                D_800A3084[next].unk1A = D_800A31D4;
                D_800A3084[next].unk1C = cur;
                D_800A3084[next].unk4 = dist + 1;
                queue[tail].node = next;
                queue[tail].dist = dist + 1;
                found = -1;
                tail++;
            }
            next = D_800A3084[cur].links[2];
            if (next != -1 && D_800A3084[next].unk1A != D_800A31D4) {
                D_800A3084[next].unk1A = D_800A31D4;
                D_800A3084[next].unk1C = cur;
                D_800A3084[next].unk4 = dist + 1;
                queue[tail].node = next;
                queue[tail].dist = dist + 1;
                found = -1;
                tail++;
            }
            next = D_800A3084[cur].links[3];
            if (next != -1 && D_800A3084[next].unk1A != D_800A31D4) {
                D_800A3084[next].unk1A = D_800A31D4;
                D_800A3084[next].unk1C = cur;
                D_800A3084[next].unk4 = dist + 1;
                queue[tail].node = next;
                queue[tail].dist = dist + 1;
                found = -1;
                tail++;
            }
            if (!found) {
                count--;
            }
        }
    }
}

extern s16 *D_800A31B4;

s16 func_80039458(Unk80045164 *obj) {
    SVECTOR *p = (SVECTOR *)obj;
    s16 x = (p->vx >> 9) + D_800A79F0.x;
    s16 z = (p->vz >> 9) + D_800A79F0.z;

    return D_800A31B4[z * 64 + x];
}

s16 func_800394B8(SVECTOR *p) {
    s16 x = (p->vx >> 9) + D_800A79F0.x;
    s16 z = (p->vz >> 9) + D_800A79F0.z;

    return D_800A31B4[z * 64 + x];
}

extern MATRIX D_801FB868;
extern MATRIX *func_80023C7C(SVECTOR *r, MATRIX *m);

void func_80039518(Unk80045EF4 *obj) {
    SVECTOR unused[2];

    func_80023C7C((SVECTOR *)&obj->padE[2], &D_801FB868);
    ApplyMatrix(&D_801FB868, (SVECTOR *)&obj->unk4C, (VECTOR *)&obj->unk3C);
}

void func_8003955C(Unk80045164 *obj) {
    obj->anim.unk6 = 0xA4;
    func_80024EF0(&obj->anim);
}

void func_80039584(Unk80045164 *obj) {
    func_80031200((Unk80031200 *)obj);
    func_80024EF0(&obj->anim);
    func_8003146C((Unk8003146C *)obj);
    func_80031320(obj);
}

s16 func_800395C0(s16 from, s16 to) {
    s16 d = to - from;
    s32 step;

    if (d == 0) {
        return 0;
    }
    step = d >> 2;
    if (step == 0) {
        if (d > 0) {
            return 1;
        }
        return -1;
    }
    if (step > 0x48) {
        return 0x48;
    }
    if (step < -0x48) {
        return -0x48;
    }
    return step;
}

extern void func_8003D8EC(Unk80045164 *obj, s16 arg1);
extern void func_8003BAD8(void);
void func_8003BE8C();

void func_8003961C(void) {
    Unk80045164 *obj = (Unk80045164 *)D_800A317C->vals;
    s16 time;
    s16 done;

    func_80031320(obj);
    time = obj->anim.time;
    done = func_80024EF0(&obj->anim);
    obj->unkD4++;
    if (obj->unk116 != 0) {
        obj->model.rot.vy += 0x80;
        obj->pos.y += 0x40;
        if (done) {
            obj->anim.time = time;
            done = 0;
        }
        obj->unk116--;
        if (obj->unk116 == 0) {
            func_8003D8EC(obj, -1);
            D_800A317C->vals->vals[1] = 5;
            D_800A317C->func = func_8003BAD8;
        }
    }
    if (obj->unkD4 < 10) {
        obj->unk94.x = obj->pos.x;
        obj->unk94.y = obj->pos.y;
        obj->unk94.z = obj->pos.z;
        func_80041104(obj);
    }
    if (done) {
        obj->anim.time = time;
        func_8003D8EC(obj, -1);
        func_8003BE8C(obj);
        D_800A317C->vals->vals[1] = 5;
        D_800A317C->func = func_8003BAD8;
    }
}

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u8 pad6[0xA];
    SVECTOR rot;
    u8 pad18[0x10];
    s16 unk28;
    u8 pad2A[0x38];
    s16 unk62;
    u8 unk64[0x48];
    s32 unkAC;
    s32 unkB0;
    s32 unkB4;
    u8 padB8[0x3C];
    s16 unkF4;
    u8 padF6[0xC];
    s16 unk102;
    u8 pad104[0x60];
} Unk80039778;

extern void func_80039858();

void func_80039778(SVECTOR *pos, SVECTOR *rot, void *model, s16 kind) {
    Unk8003BA6C_Task *task = func_80021264(func_80039858, 1, sizeof(Unk80039778));
    Unk80039778 *data;

    if (task != NULL) {
        data = (Unk80039778 *)task->data;
        data->x = pos->vx;
        data->y = pos->vy;
        data->z = pos->vz;
        data->rot.vx = rot->vx;
        data->rot.vy = rot->vy;
        data->rot.vz = rot->vz;
        data->unk28 = kind;
        data->unk102 = 0;
        data->unkF4 = 0;
        data->unkAC = 200;
        data->unkB0 = 0x400;
        data->unkB4 = 200;
        func_80024A2C((Obj80024D00 *)model, (Obj80024D00 *)data->unk64);
        data->unk62 = -1;
    }
}

extern s16 D_801C1EF6;
extern s16 D_800A61B0[];
extern s16 D_800A328C;
extern struct Task *volatile D_801F7D58;
extern s16 D_801C1EF4;
void func_8003BA6C(void);

void func_80039858(void) {
    Unk80045164 *obj = (Unk80045164 *)D_800A317C->vals;
    s16 anims[5] = { 0x1B, 0x18, 0x19, 0x1A, 0x1C };
    s32 params[6];
    s16 *ids;
    Unk80045164 *o;
    s16 id;
    s16 n;
    s16 speed;

    func_80031320(obj);
    func_800514D8((SVECTOR *)obj, &obj->model.rot, obj->unk102);
    obj->unk94.x = obj->pos.x;
    obj->unk94.y = obj->pos.y;
    obj->unk94.z = obj->pos.z;
    ids = &obj->unk114;
    if (obj->unk28 == 15 || obj->unk28 == 17) {
        func_8003BA6C();
    }
    func_80024DA8(&obj->anim, anims[(s16)func_8001E9DC(5)], 0, 0xA4, 1);
    obj->anim.unk14 = 1;
    obj->unk2E = 100;
    obj->unkD4 = 0;
    switch (obj->unk28) {
    case 4:
        id = ids[2];
        break;
    case 8:
    case 18:
        id = ids[1];
        break;
    case 1:
        if (obj->unk124 != NULL) {
            o = (Unk80045164 *)obj->unk124->vals;
            o->unk114 = obj->unk11C;
            o->unk14C = -1;
            o->unk124 = NULL;
        }
        id = 0;
        break;
    case 6:
    case 12:
    case 15:
    case 16:
    case 17:
        D_801F7D58 = NULL;
        D_800A328C = 0;
    default:
        id = 0;
        break;
    }
    if (id != 0) {
        D_800A61B0[id] = -1;
    }
    if (obj->unk94.f2A > 20) {
        params[0] = 0x22;
        params[1] = func_80050974((SVECTOR *)obj, 0x3000);
        params[2] = func_800508F0((SVECTOR *)obj) * 4;
        params[3] = 0x580;
        params[4] = 0;
        params[5] = 0;
        func_8004FB78(params);
        func_8003D8EC(obj, -1);
        func_8005A22C((SVECTOR *)obj, 0x800);
        D_800A317C->vals->vals[1] = 3;
        D_800A317C->func = func_8003BAD8;
    } else {
        func_80041104(obj);
        if (obj->unk15A == 1) {
            n = 0x2B;
        } else {
            n = func_8001E9DC(2) + 0x29;
        }
        speed = func_8001E9DC(0xC0) + 0x3A0;
        speed += D_801C1EF0.unk6;
        params[0] = n;
        params[1] = func_80050974((SVECTOR *)obj, 0x3FFF);
        params[2] = func_800508F0((SVECTOR *)obj) * 4;
        params[3] = speed;
        params[4] = 0;
        params[5] = 0;
        func_8004FB78(params);
        func_8005A22C((SVECTOR *)obj, 0);
        D_800A317C->func = func_8003961C;
    }
    if (D_801C1EF4 != 0) {
        obj->unk116 = 100;
        obj->state = 8;
    } else {
        obj->unk116 = 0;
    }
}

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007AA38);

extern Unk801C1EF0 D_801C1EF0;

typedef struct {
    u8 pad0[2];
    s16 unk2;
    u8 pad4[0xE];
    s16 unk12;
    u8 pad14[0xE];
    s16 unk22;
    u8 pad24[0x3E];
    s16 unk62;
    u8 pad64[0x5A];
    s16 unkBE;
    u8 padC0[0xA];
    u8 unkCA;
    u8 padCB[9];
    s16 unkD4;
    s16 unkD6;
    s16 unkD8;
    s16 unkDA;
    s16 unkDC;
    u8 padDE[0xA];
    s16 unkE8;
    s16 unkEA;
    u8 padEC[6];
    s16 unkF2;
    u8 padF4[0x64];
    s16 unk158;
} Obj80039B80;

struct Unk8003A790;
extern void func_8003A790(struct Unk8003A790 *obj, s16 type);
extern s32 func_80043B6C();
extern s16 func_80043770(s16 x, s16 z);
extern s16 func_800439A4(s16 exclude);
extern void func_8004379C(short id, SVECTOR *out);
extern void func_8003B850(void);
extern void func_80039858(void);
extern s16 D_800A61B0[];

extern Unk80045164 *D_801FBDC8[];
extern s16 func_80045EF4();
void func_80039B80(void) {
    Obj80039B80 *obj = (Obj80039B80 *)D_800A317C->vals;
    Unk80043CC4 *node;
    SVECTOR pos;
    VECTOR unused;
    s32 params[6];
    s16 dist;
    s32 step;
    s16 next;
    s16 a;
    s16 i;

    func_8003E384((Unk80045164 *)obj);
    func_8002A270((Unk8002A35C *)obj, 0);
    dist = func_80043B6C(&pos, obj);
    a = func_80028B04((Unk8002A35C *)&pos, (Unk8002A35C *)obj) & 0xFFF;
    obj->unk22 = a;
    obj->unk12 = func_80043814(obj->unk12, a, 0x80) & 0xFFF;
    if (obj->unkEA != 0) {
        obj->unkEA--;
    }
    if ((dist > 0x600 && obj->unkEA == 0) || (obj->unkDA > 90 && obj->unkEA == 0)) {
        obj->unkEA = func_8001E9DC(20) + 50;
        obj->unkE8++;
        obj->unkDA = 0;
        if (obj->unkE8 & 1) {
            i = 0;
            do {
                next = D_800A3084[obj->unkD6].links[i++];
            } while (next == obj->unkD8);
            obj->unkD8 = next;
            obj->unkD4 = 0x1000 - obj->unkD4;
        } else {
            obj->unkD6 = func_80039458(obj);
            obj->unkD4 = 0;
            obj->unkDC = func_800439A4(obj->unkDC);
            obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
        }
    }

    step = func_80045EF4((Unk80045EF4 *)obj, dist);
    if (obj->unkD8 == obj->unkDC) {
        func_8004379C(obj->unkD8, &pos);
        if (func_8002A35C((Unk8002A35C *)obj, (Unk8002A35C *)&pos) < 0x100) {
            func_80049820(10000);
            func_8003A790((struct Unk8003A790 *)obj, 0);
            D_801FBDC8[obj->unk62] = NULL;
            func_8003D8EC((Unk80045164 *)obj, 0);
            D_800A61B0[5] = obj->unkDC;
            func_80021554();
        }
    }
    if (obj->unkD4 >= 0x1000) {
        node = &D_800A3084[obj->unkD8];
        if (node->unk18 != 0 && node->unk16 == 0 && dist > 0x80) {
            obj->unkD4 -= step;
            obj->unkDA++;
        } else if (dist > 0x140) {
            obj->unkD4 = 0x1000;
            obj->unkDA++;
        } else {
            obj->unkD4 = 0;
            obj->unkD6 = obj->unkD8;
            obj->unkD8 = func_80043770(obj->unkD8, obj->unkDC);
            obj->unkEA = func_8001E9DC(20) + 50;
            obj->unkDA = 0;
        }
    }
    func_80031200((Unk80031200 *)obj);
    func_8003146C((Unk8003146C *)obj);
    obj->unk2 = func_80023E80(obj, (s32 *)&next, (s32 *)&next);
    func_80031320((Unk80045164 *)obj);

    if (obj->unkBE != 0) {
        if (obj->unkBE < 0) {
            obj->unk158 = 200;
            obj->unkBE = 0;
            D_800A317C->saved = D_800A317C->func;
            D_800A317C->func = func_8003B850;
            return;
        }
        obj->unkF2 -= obj->unkBE;
        if (obj->unkF2 <= 0) {
            if (D_800A7A20[obj->unkCA].id == D_800A336C) {
                func_80049820(-10000);
                params[0] = 0x2F;
                params[1] = 0x3FFF;
                params[2] = 0;
                params[3] = 0x400;
                params[4] = 0;
                params[5] = 1;
                params[3] += D_801C1EF0.unk6;
                func_8004FB78(params);
            }
            func_8003A790((struct Unk8003A790 *)obj, 1);
            D_800A317C->func = func_80039858;
        }
        obj->unkBE = 0;
    }
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    u8 padA[4];
    s16 unkE;
} Unk80039F98_Sub;

typedef struct {
    u8 pad0[2];
    s16 unk2;
    u8 pad4[0x24];
    s16 unk28;
    u8 pad2A[0x3A];
    Anim anim;
    u8 pad84[0x3A];
    s16 unkBE;
    u8 padC0[0xA];
    u8 unkCA;
    u8 padCB[9];
    s16 unkD4;
    s16 unkD6;
    s16 unkD8;
    u8 padDA[2];
    s16 unkDC;
    u8 padDE[6];
    s16 unkE4;
    u8 padE6[0xC];
    s16 unkF2;
    s16 unkF4;
    u8 padF6[0x1E];
    Unk80039F98_Sub sub;
    u8 pad124[0x30];
    s16 unk154;
    u8 pad156[4];
    s16 unk15A;
    u8 pad15C[2];
    s16 unk15E;
} Obj80039F98;

struct Unk8003A790;
extern void func_8003A790(struct Unk8003A790 *obj, s16 type);
extern s16 func_80043770(s16 x, s16 z);
extern s16 func_800439A4(s16 exclude);
extern void func_8005217C();
extern void func_80039858(void);
extern void func_80039B80(void);
extern s16 D_801C1EF6;
extern s16 D_800A61B0[];
extern s16 D_800A3054;
extern s16 D_800A32F4;
extern s16 D_800A32DC;
extern s32 D_801C08F8[];
extern void func_80047F7C(void);

void func_80039F98(void) {
    Obj80039F98 *obj = (Obj80039F98 *)D_800A317C->vals;
    s16 anims[3] = { 0x20, 0x21, 3 };
    s32 params[6];
    Unk80039F98_Sub *sub;
    Unk8002A35C *target;
    s16 tmp;
    s32 sound;

    func_8003E384((Unk80045164 *)obj);
    func_8002A270((Unk8002A35C *)obj, 0);
    func_80039584((Unk80045164 *)obj);
    obj->unk2 = func_80023E80(obj, &tmp, &tmp);
    sub = &obj->sub;
    if (D_801F7D50.unk0 == NULL) {
        return;
    }
    target = (Unk8002A35C *)D_801F7D50.unk0->vals;
    obj->anim.unk6 = 0xA4;
    if (obj->unkBE != 0) {
        if (obj->unkBE < 0) {
            obj->unkBE = 0;
        } else {
            obj->unkF2 -= obj->unkBE;
            if (obj->unkF2 <= 0) {
                if (D_800A7A20[obj->unkCA].id == D_800A336C) {
                    func_80049820(-10000);
                    params[0] = 0x2F;
                    params[1] = 0x3FFF;
                    params[2] = 0;
                    params[3] = 0x400;
                    params[4] = 0;
                    params[5] = 1;
                    params[3] += D_801C1EF0.unk6;
                    func_8004FB78(params);
                }
                func_8003A790((struct Unk8003A790 *)obj, 1);
                D_800A317C->func = func_80039858;
            }
        }
        obj->unkBE = 0;
    }
    if (func_8002A35C(target, (Unk8002A35C *)obj) < 0x200) {
        D_800A61B0[4] = -1;
        if (sub->unk4 != 0) {
            D_800A61B0[sub->unk4] = -1;
        }
        obj->unk15E = 0;
        if (sub->unk6 != 0) {
            obj->unkE4 = 0;
            obj->unkD6 = func_80039458(obj);
            obj->unkDC = func_80039458(target);
            obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
            obj->unkD4 = 0;
            obj->unkF4 = 1;
            obj->unk28 = 2;
            sub->unk0 = 900;
            sub->unk2 = 0;
            sub->unk4 = 0;
            func_80024DA8(&obj->anim, D_8007C560[obj->unkF4], 0, 0x52, 3);
            D_800A317C->func = func_80047F7C;
            D_801C08F8[sub->unkE] = 0;
            D_800A3054++;
            D_800A32F4--;
        } else {
            obj->unkD6 = func_80039458(obj);
            obj->unkDC = func_800439A4(obj->unkD6);
            obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
            obj->unkD4 = 0;
            params[0] = 0x2E;
            params[1] = 0x3FFF;
            params[2] = 0;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 1;
            params[3] += D_801C1EF0.unk6;
            func_8004FB78(params);
            func_80024DA8(&obj->anim, anims[(s16)func_8001E9DC(3)], 0, 0x52, 3);
            func_80049820(5000);
            if (D_800A307C >= 10 || !(D_800A32DC & 1)) {
                func_8005217C(target, 1);
            }
            D_800A317C->func = func_80039B80;
        }
        D_800A32DC++;
        return;
    }
    if (sub->unk8 == 0 && obj->unk154 == 0) {
        sound = 0x2C;
        if (obj->unk15A == 1) {
            sound = 0x2D;
        }
        params[0] = sound;
        params[1] = func_80050974((SVECTOR *)obj, 0x3FFF);
        params[2] = func_800508F0((SVECTOR *)obj) * 4;
        params[3] = (s16)func_8001E9DC(0x100) + 0x380;
        params[4] = 0;
        params[5] = 1;
        params[3] += D_801C1EF0.unk6;
        func_8004FB78(params);
    }
    if (sub->unk8 != 0) {
        sub->unk8--;
    } else {
        sub->unk8 = func_8001E9DC(0x100) + 0x80;
    }
}

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2AA8);

extern s32 D_801C08F8[];

s16 func_8003A430(void *obj) {
    s16 i;

    for (i = 0; i < 0x14; i++) {
        if (D_801C08F8[i] == 0) {
            D_801C08F8[i] = (s32)obj;
            return i;
        }
    }
    return -1;
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 padA;
    s16 unkC;
    s16 unkE;
    u8 pad10[4];
    s16 unk14;
    u8 pad16[2];
    u8 unk18[2];
} Unk8003A48C_Sub;

typedef struct {
    s16 x, y, z;
    u8 pad6[2];
    s16 unk8;
    s16 unkA;
    s16 unkC;
    u8 padE[0x2A];
    void *unk38;
    u8 pad3C[0x10];
    s16 unk4C;
    s16 unk4E;
    s16 unk50;
    u8 pad52[0x12];
    Anim anim;
    u8 pad84[0x10];
    s16 unk94;
    s16 unk96;
    s16 unk98;
    u8 pad9A[0x26];
    s16 unkC0;
    u8 padC2[0x10];
    s16 unkD2;
    s16 unkD4;
    s16 unkD6;
    s16 unkD8;
    s16 unkDA;
    s16 unkDC;
    s16 unkDE;
    s16 unkE0;
    s16 unkE2;
    s16 unkE4;
    s16 unkE6;
    u8 padE8[2];
    s16 unkEA;
    u8 padEC[0x28];
    Unk8003A48C_Sub sub;
    u8 pad12E[0x30];
    s16 unk15E;
} Unk8003A48C;

extern u8 D_800807BC[];
extern u8 *D_800A32EC;
extern s16 D_800A2F14;
extern s16 func_80043770(s16, s16);
extern s16 func_8003A430(void *);
extern void func_8003B04C(void);
extern void func_80039F98(void);

void func_8003A48C(void) {
    Unk8003A48C *obj = (Unk8003A48C *)D_800A317C->vals;
    Unk8003A48C_Sub *sub;
    SVECTOR unused[2];
    s16 tmp;
    s16 cnt;
    s16 ofs;
    u8 *src;
    s16 n;
    s32 *tbl;

    obj->unkDE = 0;
    obj->unkE0 = 0;
    obj->unk4C = 0;
    obj->unk4E = 0;
    obj->unk50 = 0;
    obj->unk8 = obj->x;
    obj->y = func_80023E80(obj, (s32 *)&tmp, (s32 *)&tmp);
    obj->unkA = obj->y;
    obj->unkC = obj->z;
    obj->unkE2 = func_8001E9DC(20) + 20;
    obj->unkE4 = 0;
    obj->unkEA = 100;
    func_80031320((Unk80045164 *)obj);
    sub = &obj->sub;
    if (obj->sub.unk4 >= 0) {
        obj->sub.unk4 += 16;
    } else {
        obj->sub.unk4 = 0;
    }
    sub->unk8 = func_8001E9DC(0x100) + 100;
    if (sub->unk6 == -1) {
        sub->unk6 = 0;
    }
    if (sub->unk0 == -1) {
        obj->unk38 = D_800807BC;
        obj->unk15E = -1;
        func_8004379C(obj->unkD6, (SVECTOR *)obj);
        switch (sub->unk2) {
        case 0:
            tmp = 0x1D;
            break;
        case 1:
            tmp = 0x24;
            break;
        case 2:
            tmp = 0x25;
            break;
        }
        D_800A317C->func = func_80039F98;
    } else {
        n = sub->unk0;
        ofs = n << 1;
        cnt = ofs + 1;
        src = D_800A32EC;
        tbl = (s32 *)src;
        src += tbl[ofs];
        sub->unk14 = tbl[cnt];
        for (tmp = 0; tmp < ((s32 *)D_800A32EC)[cnt]; tmp++) {
            sub->unk18[tmp] = *src++;
        }
        obj->unkEA = func_8001E9DC(20) + 50;
        obj->unkE6 = 1;
        obj->unkD6 = sub->unk18[0];
        obj->unkDC = sub->unk18[1];
        obj->unkE6 = 1;
        obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
        obj->unkD4 = 0;
        obj->unkDA = func_80043D68(obj->unkD6, obj->unkD8, obj->unkD2);
        if (D_800A2F14 != 0) {
            tmp = 0x21;
            sub->unkC = -1;
        } else {
            tmp = 0x22;
            sub->unkC = 0;
        }
        D_800A317C->func = func_8003B04C;
    }
    func_80024DA8(&obj->anim, tmp, (s16)func_8001E9DC(*D_800A353C[tmp].p), 0x52, 8);
    obj->unkDA = 0;
    sub->unkE = func_8003A430(obj);
    obj->unkC0 = 0;
    obj->unk94 = obj->x;
    obj->unk96 = obj->y;
    obj->unk98 = obj->z;
    func_80041104(obj);
}

typedef struct Unk8003A790 {
    u8 pad0[0x122];
    s16 unk122;
} Unk8003A790;

extern s32 D_801C08F8[];
extern s16 D_800A2F14;
extern s16 D_800A2F74;
extern s16 D_800A3184;
extern s16 D_800A61B0[];


void func_8003A790(Unk8003A790 *obj, s16 type) {
    if (obj->unk122 != -1) {
        D_801C08F8[obj->unk122] = 0;
    }
    if (type == 0) {
        D_800A61B0[0] = -1;
        D_800A3184 += 60;
        if (D_800A2F14 == 0) {
            D_800A2F74++;
        }
    }
    if (type == 1) {
        D_800A61B0[1] = -1;
    }
    if (++D_801D2068.unk10.idx >= 5) {
        D_801D2068.unk10.idx = 0;
    }
    D_801D2068.unk10.log[D_801D2068.unk10.idx][0] = D_801D2068.unk10.count;
    D_801D2068.unk10.log[D_801D2068.unk10.idx][1] = type;
    D_801D2068.unk10.count++;
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    u8 pad8[4];
    s16 unkC;
    s16 unkE;
    struct Task *unk10;
    s16 count;
    s16 state;
    u8 path[0x20];
    s16 unk38;
    s16 unk3A;
    s16 unk3C;
    s16 unk3E;
} Unk8003A8A4_Sub;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 pad6[2];
    s16 unk8;
    s16 unkA;
    s16 unkC;
    u8 padE[4];
    s16 unk12;
    u8 pad14[0xE];
    s16 unk22;
    u8 pad24[4];
    s16 unk28;
    u8 pad2A[0xE];
    u8 *unk38;
    s16 unk3C;
    u8 pad3E[2];
    s16 unk40;
    u8 pad42[2];
    s16 unk44;
    u8 pad46[6];
    s16 unk4C;
    s16 unk4E;
    s16 unk50;
    u8 pad52[0x10];
    s16 unk62;
    Anim anim;
    u8 pad84[0x28];
    s32 unkAC;
    u8 padB0[0xE];
    s16 unkBE;
    u8 padC0[0xA];
    u8 unkCA;
    u8 padCB[7];
    s16 unkD2;
    s16 unkD4;
    s16 unkD6;
    s16 unkD8;
    s16 unkDA;
    s16 unkDC;
    u8 padDE[6];
    s16 unkE4;
    s16 unkE6;
    s16 unkE8;
    s16 unkEA;
    u8 padEC[6];
    s16 unkF2;
    s16 unkF4;
    u8 padF6[0x1E];
    Unk8003A8A4_Sub sub;
    u8 pad154[4];
    s16 unk158;
    u8 pad15A[6];
    s16 unk160;
} Obj8003A8A4;

extern s16 func_80043D68(s16 from, s16 to, s16 arg2);
extern void func_8003BA6C(void);
extern void func_8003B04C(void);
extern s32 func_80043B6C();
extern u8 *D_800A32EC;

// NON_MATCHING: case 3: the original copies sub->unk0 into a0 (move in the beq delay slot) before the e*2 index math; ours reuses the load register
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1", func_8003A8A4);
#else
void func_8003A8A4(void) {
    Obj8003A8A4 *obj = (Obj8003A8A4 *)D_800A317C->vals;
    Unk8003A8A4_Sub *sub;
    Obj8003A8A4 *other;
    Unk80043CC4 *node;
    VECTOR pos;
    VECTOR unused;
    s32 params[6];
    s32 *hdr;
    u8 *src;
    s32 dist;
    s32 step;
    s32 tmp[2];
    SVECTOR unused2;
    s16 a;
    s16 e;
    s16 n;
    s16 k;
    s16 i;

    step = 0;
    func_8003E384((Unk80045164 *)obj);
    sub = &obj->sub;
    switch (sub->state) {
    case 0:
        func_8002A270((Unk8002A35C *)obj, 3);
        dist = func_80043B6C(&pos, obj);
        a = func_80028B04((Unk8002A35C *)&pos, (Unk8002A35C *)obj) & 0xFFF;
        obj->unk22 = a;
        obj->unk12 = func_80043814(obj->unk12, a, 0x80) & 0xFFF;
        if (obj->unkEA != 0) {
            obj->unkEA--;
        }
        if (dist > 0x600 && obj->unkEA == 0) {
            if (--obj->unkE6 < 0) {
                obj->unkE6 = 0;
            }
            obj->unkDC = sub->path[obj->unkE6];
            obj->unkEA = func_8001E9DC(20) + 50;
            obj->unkE8++;
            obj->unkD6 = func_80039458((Unk80045164 *)obj);
            obj->unkD4 = 0;
            obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
            obj->unkDA = func_80043D68(obj->unkD6, obj->unkD8, obj->unkD2);
        }
        if (obj->unk12 == obj->unk22 && sub->unk3E == 0) {
            obj->anim.unk6 = 0xA4;
            obj->unk4C = 0;
            obj->unk4E = 0;
            obj->unk50 = func_80031C58(&obj->anim);
            func_80039518((Unk80045EF4 *)obj);
            obj->unk0 += obj->unk3C;
            obj->unk2 += obj->unk40;
            obj->unk4 += obj->unk44;
            obj->unk8 = obj->unk0;
            obj->unkA = obj->unk2;
            obj->unkC = obj->unk4;
            func_80024EF0(&obj->anim);
            step = (dist << 12) / 1536;
            step = func_800296F8(obj->anim.unk6 * 4, 1, step);
            if (step < 0) {
                step = 0;
            }
            obj->unkD4 += step;
        }
        if (obj->unkD4 >= 0x1000) {
            node = &D_800A3084[obj->unkD8];
            if (node->unk18 != 0 && node->unk16 == 0 && dist > 0x80) {
                obj->unkD4 -= step;
                obj->unkDA++;
            } else if (dist > 0x140) {
                obj->unkD4 = 0x1000;
                obj->unkDA++;
            } else {
                if (obj->unkD8 == obj->unkDC) {
                    if (++obj->unkE6 >= sub->count) {
                        func_8004379C(obj->unkD8, (SVECTOR *)&pos);
                        if (func_8002A35C((Unk8002A35C *)obj, (Unk8002A35C *)&pos) > 0x80) {
                            obj->unkD4 -= step;
                            obj->unkE6--;
                        } else {
                            sub->unk0 = -1;
                            sub->state++;
                            func_80024DA8(&obj->anim, 0x1F, 0, 0xA4, 0x10);
                        }
                        break;
                    }
                    obj->unkDC = sub->path[obj->unkE6];
                    obj->unkD4 = 0;
                    obj->unkD6 = obj->unkD8;
                    obj->unkD8 = func_80043770(obj->unkD8, obj->unkDC);
                    obj->unkDA = func_80043D68(obj->unkD6, obj->unkD8, obj->unkD2);
                } else {
                    obj->unkD4 = 0;
                    obj->unkD6 = obj->unkD8;
                    obj->unkD8 = func_80043770(obj->unkD8, obj->unkDC);
                    obj->unkDA = func_80043D68(obj->unkD6, obj->unkD8, obj->unkD2);
                }
            }
        }
        break;
    case 1:
        func_80024EF0(&obj->anim);
        if (obj->anim.time >= 0x400) {
            obj->anim.time = 0x400;
            obj->anim.unk6 = 0;
            sub->state++;
        }
        break;
    case 2:
        if (sub->unk3C != -1) {
            func_8002A270((Unk8002A35C *)obj, sub->unk3C);
        }
        break;
    case 3:
        func_80024EF0(&obj->anim);
        func_8002A270((Unk8002A35C *)obj, 0);
        if (--sub->count < 0) {
            func_8003BA6C();
            if (sub->unk0 != -1) {
                e = sub->unk0;
                n = e * 2 + 1;
                k = e * 2;
                src = D_800A32EC;
                hdr = (s32 *)src;
                src += hdr[k];
                sub->count = hdr[n];
                for (i = 0; i < ((s32 *)D_800A32EC)[n]; i++) {
                    sub->path[i] = *src++;
                }
                obj->unkD6 = sub->path[0];
                obj->unkDC = sub->path[1];
                obj->unkE6 = 1;
                D_800A317C->func = func_8003B04C;
            } else {
                obj->unkD6 = func_80039458((Unk80045164 *)obj);
                obj->unkDC = func_800439A4(obj->unkD6);
                D_800A317C->func = func_80039B80;
            }
            obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
            obj->unkD4 = 0;
            obj->unkDA = func_80043D68(obj->unkD6, obj->unkD8, obj->unkD2);
            obj->unk38 = D_8008011C;
            obj->unkEA = func_8001E9DC(20) + 50;
            func_80024DA8(&obj->anim, 4, 0, 0x52, 3);
            func_80049820(5000);
        }
        break;
    }
    if (sub->unk38 != 0) {
        sub->state = 3;
        sub->unk38 = 0;
        sub->unk3A = 0;
        sub->count = 60;
        D_800A61B0[4] = -1;
        obj->anim.unk6 = 0xA4;
        func_80024DA8(&obj->anim, 0x23, 0, 0xF6, 3);
        if (sub->unk4 != 0) {
            D_800A61B0[sub->unk4] = -1;
        }
    }
    func_80031200((Unk80031200 *)obj);
    func_8003146C((Unk8003146C *)obj);
    obj->unk2 = func_80023E80(obj, tmp, tmp);
    func_80031320((Unk80045164 *)obj);
    if (obj->unkBE != 0 || sub->unk3A != 0) {
        if (obj->unkBE >= 0) {
            obj->unkF2 -= obj->unkBE;
            if (obj->unkF2 <= 0) {
                D_800A317C->func = func_80039858;
                D_800A61B0[1] = -1;
                if (D_800A7A20[obj->unkCA].id == D_800A336C) {
                    func_80049820(-10000);
                    params[0] = 0x2F;
                    params[1] = 0x3FFF;
                    params[2] = 0;
                    params[3] = 0x400;
                    params[4] = 0;
                    params[5] = 1;
                    params[3] += D_801C1EF0.unk6;
                    func_8004FB78(params);
                }
                func_8003A790((struct Unk8003A790 *)obj, 1);
                sub->state = -1;
                sub->unk3A = -1;
                if (sub->unk10 != NULL) {
                    other = (Obj8003A8A4 *)sub->unk10->vals;
                    other->sub.unk10 = NULL;
                    other->sub.unk3E = -1;
                }
            }
        }
        obj->unkBE = 0;
    }
}
#endif

extern const s16 D_8007C550[];
extern void func_800495F8(void);
extern void func_80047F7C(void);
extern void func_8005217C();
extern s16 func_80045EF4();
extern s16 D_800A32DC;
extern s16 D_800A3054;
extern s16 D_800A32F4;
extern s32 D_801C08F8[];

void func_8003B04C(void) {
    Obj8003A8A4 *obj = (Obj8003A8A4 *)D_800A317C->vals;
    Unk8003A8A4_Sub *sub;
    Unk80043CC4 *node;
    Unk8002A35C *target;
    VECTOR pos;
    VECTOR at;
    s32 params[6];
    s32 dist;
    s32 step;
    s16 tmp;
    s16 a;
    s16 j;

    func_8003E384((Unk80045164 *)obj);
    func_8002A270((Unk8002A35C *)obj, 0);
    dist = func_80043B6C(&pos, obj);
    a = func_80028B04((Unk8002A35C *)&pos, (Unk8002A35C *)obj) & 0xFFF;
    obj->unk22 = a;
    obj->unk12 = func_80043814(obj->unk12, a, 0x80) & 0xFFF;
    sub = &obj->sub;
    if (obj->unkEA != 0) {
        obj->unkEA--;
    }
    if ((dist > 0x600 && obj->unkEA == 0) || (obj->unkDA > obj->unk160 && obj->unkEA == 0)) {
        obj->unkEA = func_8001E9DC(20) + 50;
        obj->unkDA = 0;
        obj->unk160 = func_8001E9DC(20) + 90;
        switch (obj->unkE8) {
        case 0:
            if (--obj->unkE6 < 0) {
                obj->unkE6 = 0;
            }
            obj->unkDC = sub->path[obj->unkE6];
            obj->unkD6 = func_80039458((Unk80045164 *)obj);
            obj->unkD4 = 0;
            obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
            break;
        case 1:
            j = 0;
            do {
                tmp = D_800A3084[obj->unkD6].links[j++];
            } while (tmp == obj->unkD8);
            obj->unkD8 = tmp;
            obj->unkD4 = 0x1000 - obj->unkD4;
            break;
        case 2:
            func_80024DA8(&obj->anim, D_8007C550[obj->unkF4], 0, 0x52, 8);
            obj->unkE8 = func_8001E9DC(60) + 15;
            obj->unkAC = 100;
            D_800A317C->saved = D_800A317C->func;
            D_800A317C->func = func_800495F8;
            return;
        }
        obj->unkE8++;
    }
    step = func_80045EF4((Unk80045EF4 *)obj, dist);
    if (sub->unkC != 0 && obj->unkD8 == obj->unkDC && obj->unkE6 == sub->count - 1) {
        func_8004379C(obj->unkD8, (SVECTOR *)&at);
        if (func_8002A35C((Unk8002A35C *)&at, (Unk8002A35C *)obj) < 0x400) {
            obj->unkD4 = 0x1000;
            dist = 0;
        }
    }
    if (obj->unkD4 >= 0x1000) {
        node = &D_800A3084[obj->unkD8];
        if (node->unk18 != 0 && node->unk16 == 0 && dist > 0x80) {
            obj->unkD4 -= step;
            obj->unkDA++;
        } else if (dist > 0x140) {
            obj->unkD4 = 0x1000;
            obj->unkDA++;
        } else {
            obj->unkDA = 0;
            obj->unkD4 = 0;
            if (obj->unkD8 == obj->unkDC) {
                if (++obj->unkE6 >= sub->count) {
                    if (sub->unkC == 0) {
                        obj->unk4C = 0;
                        obj->unk4E = 0;
                        obj->unk50 = 0;
                        func_80024DA8(&obj->anim, 0x1D, 0, 0x52, 8);
                        D_800A317C->func = func_80039F98;
                    } else {
                        func_80049820(10000);
                        func_8003A790((struct Unk8003A790 *)obj, 0);
                        D_801FBDC8[obj->unk62] = NULL;
                        func_8003D8EC((Unk80045164 *)obj, 0);
                        D_800A61B0[5] = obj->unkDC;
                        func_80021554();
                    }
                }
                obj->unkDC = sub->path[obj->unkE6];
            }
            obj->unkD6 = obj->unkD8;
            obj->unkD8 = func_80043770(obj->unkD8, obj->unkDC);
            obj->unkEA = func_8001E9DC(20) + 50;
        }
    }
    if (sub->unkC == 0 && D_801F7D50.unk0 != NULL) {
        target = (Unk8002A35C *)D_801F7D50.unk0->vals;
        if (func_8002A35C(target, (Unk8002A35C *)obj) < 0x200) {
            D_800A61B0[4] = -1;
            if (sub->unk4 != 0) {
                D_800A61B0[sub->unk4] = -1;
            }
            if (sub->unk6 != 0) {
                obj->unkE4 = 0;
                obj->unkD6 = func_80039458((Unk80045164 *)obj);
                obj->unkDC = func_80039458((Unk80045164 *)target);
                obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
                obj->unkD4 = 0;
                obj->unkF4 = 1;
                obj->unk28 = 2;
                sub->unk0 = 900;
                sub->unk2 = 0;
                sub->unk4 = 0;
                func_80024DA8(&obj->anim, D_8007C560[obj->unkF4], 0, 0x52, 3);
                D_800A317C->func = func_80047F7C;
                D_801C08F8[sub->unkE] = 0;
                D_800A3054++;
                D_800A32F4--;
            } else {
                obj->unkD6 = func_80039458((Unk80045164 *)obj);
                obj->unkDC = func_800439A4(obj->unkD6);
                obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
                obj->unkD4 = 0;
                params[0] = 0x2E;
                params[1] = 0x3FFF;
                params[2] = 0;
                params[3] = 0x400;
                params[4] = 0;
                params[5] = 1;
                params[3] += D_801C1EF0.unk6;
                func_8004FB78(params);
                func_80024DA8(&obj->anim, 0x20, 0, 0x52, 3);
                func_80049820(5000);
                if (D_800A307C >= 10 || D_800A32DC == 0) {
                    func_8005217C(target, 1);
                }
                D_800A32DC++;
                D_800A317C->func = func_80039B80;
            }
        }
    }
    func_80031200((Unk80031200 *)obj);
    func_8003146C((Unk8003146C *)obj);
    obj->unk2 = func_80023E80(obj, (s32 *)&tmp, (s32 *)&tmp);
    func_80031320((Unk80045164 *)obj);
    if (obj->unkBE != 0 || sub->unk3A != 0) {
        if (obj->unkBE < 0) {
            obj->unk158 = 200;
            obj->unkBE = 0;
            D_800A317C->saved = D_800A317C->func;
            D_800A317C->func = func_8003B850;
            return;
        }
        obj->unkF2 -= obj->unkBE;
        if (obj->unkF2 <= 0) {
            if (D_800A7A20[obj->unkCA].id == D_800A336C) {
                func_80049820(-10000);
                params[0] = 0x2F;
                params[1] = 0x3FFF;
                params[2] = 0;
                params[3] = 0x400;
                params[4] = 0;
                params[5] = 1;
                params[3] += D_801C1EF0.unk6;
                func_8004FB78(params);
            }
            D_800A317C->func = func_80039858;
            D_800A61B0[1] = -1;
            sub->state = -1;
            func_8003A790((struct Unk8003A790 *)obj, 1);
        }
        obj->unkBE = 0;
    }
}

extern void func_8003E384(Unk80045164 *obj);
extern s16 func_80023E80(void *obj, s32 *a, s32 *b);
extern void func_80039858(void);
extern void func_80049820(u32);

void func_8003B850(void) {
    Unk80045164 *obj = (Unk80045164 *)D_800A317C->vals;
    s32 tmp;

    func_8003E384(obj);
    func_8003146C((Unk8003146C *)obj);
    obj->pos.y = func_80023E80(obj, &tmp, &tmp);
    func_80031320(obj);
    func_8002A270(&obj->pos, obj->unk28 != 4 ? 4 : 0);
    if (obj->unk158 == 0) {
        D_800A317C->func = D_800A317C->saved;
        return;
    }
    obj->unk158--;
    if (obj->unk94.f2A != 0) {
        if (obj->unk94.f2A < 0) {
            obj->unk158 = 200;
        } else {
            obj->unkF2 -= obj->unk94.f2A;
            if (obj->unkF2 <= 0) {
                if (D_800A7A20[obj->unkCA].id == D_800A336C) {
                    if (obj->unk28 == 4) {
                        func_80049820(-10000);
                    } else {
                        func_80049820(5000);
                    }
                } else {
                    func_80049820(5);
                }
                D_800A317C->func = func_80039858;
            }
        }
        obj->unk94.f2A = 0;
    }
}

typedef struct {
    u8 top[4];
    u8 bottom[4];
} Unk800A2AA8;

extern Unk800A2AA8 D_800A2AA8;
extern char D_8008B36C[];
extern s16 D_800A33C4;
extern void func_80053864(s32 x, s32 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);

void func_8003B9B0(void) {
    Unk8003BA6C_Data *data = (Unk8003BA6C_Data *)D_800A317C->vals;
    Unk800A2AA8 colors = D_800A2AA8;

    if (data->unk2 & 8) {
        func_80053864(160, D_800A33C4 - 30, D_8008B36C, 0x600, 0x3C0, colors.top, colors.bottom);
    }
    if (data->unk2 != 0) {
        data->unk2--;
    } else {
        func_80021554();
    }
}

extern void func_8003B9B0();

void func_8003BA6C(void) {
    Unk8003BA6C_Task *task;
    Unk8003BA6C_Data *data;
    s16 *count = &D_801D2068.unk2E.unk6;

    if (*count != 15) {
        task = func_80021264(func_8003B9B0, 1, 4);
        if (task != NULL) {
            data = task->data;
            data->unk2 = 0x70;
            data->unk0 = 0;
            (*count)++;
        }
    }
}

void func_8003BAD8(void) {
    s32 *t = (s32 *)D_800A317C->vals;

    if (t[2] != 0) {
        t[2]--;
    } else {
        func_80021554();
    }
}

extern s16 D_800A3184;
extern s16 D_800A33C4;
extern char D_8007AA38[];
extern u8 D_800A2A30[];
extern u8 D_800A2A38[];

extern void func_80053864(s32 x, s32 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);

void func_8003BB20(void) {
    if (D_800A3184 != 0) {
        func_80053864(160, D_800A33C4 - 50, D_8007AA38, 0x300, 0x200, D_800A2A30, D_800A2A38);
        D_800A3184--;
    }
}

typedef struct {
    s16 vals[10][4];
    s16 unk50[10];
    s16 unk64[10];
    s16 unk78[10];
    s16 unk8C[10];
    s16 unkA0[10];
    s16 unkB4[10];
    s16 unkC8[10];
    s16 unkDC[10];
    u8 unkF0[10];
    u8 unkFA[10];
    s16 unk104;
    s16 unk106;
} Unk8003BB9C_Data;

extern void *D_801F7D38;

void func_8003BC64(void);
extern int VSync(int mode);

void func_8003BB9C(void) {
    void *task;
    Unk8003BB9C_Data *data;
    s16 i;

    task = func_80021264(func_8003BC64, 1, 0x108);
    if (task == NULL) {
        while (1) {
            VSync(0);
        }
    }
    D_801F7D38 = task;
    data = *(Unk8003BB9C_Data **)((u8 *)task + 0x1C);
    data->unk104 = 0;
    data->unk106 = 1;
    for (i = 0; i < 10; i++) {
        data->unkFA[i] = 0;
        data->vals[i][0] = 0;
        data->vals[i][1] = 0;
        data->vals[i][2] = 0;
        data->vals[i][3] = 0;
        data->unk64[i] = 0;
        data->unk78[i] = 0;
        data->unk8C[i] = 0;
        data->unkA0[i] = 0;
        data->unkB4[i] = 0;
        data->unkC8[i] = 0;
        data->unkF0[i] = 0;
        data->unkDC[i] = 0;
    }
}

typedef struct {
    SVECTOR pos[10];
    s16 rotY[10];
    s16 unk64[10];
    s16 unk78[10];
    s16 unk8C[10];
    s16 unkA0[10];
    s16 unkB4[10];
    s16 unkC8[10];
    s16 unkDC[10];
    u8 animId[10];
    u8 active[10];
} Unk8003BC64;

typedef struct {
    SVECTOR rot;
    Anim anim;
    s16 unk28[5];
    s16 unk32;
    u8 unk34;
    u8 unk35;
} Unk8003BC64_Part;

void func_8003BC64(void) {
    Unk8003BC64 *obj = (Unk8003BC64 *)D_800A317C->vals;
    SVECTOR unused;
    Unk8003BC64_Part part;
    s32 *m;
    s16 i;

    part.anim.id = 0x1B;
    m = D_800A353C[part.anim.id].p;
    part.anim.time = ((u16 *)m)[11];
    part.anim.unk16 = 0;
    part.unk32 = 0xDAC;
    part.anim.unk1A = 0x1000;
    part.unk34 = 100;
    part.anim.unk1E = 0;
    part.anim.unk1C = 0;
    for (i = 0; i < 10; i++) {
        if (obj->active[i] == 0) {
            continue;
        }
        part.rot.vx = 0;
        part.rot.vy = obj->rotY[i];
        part.rot.vz = 0;
        part.unk28[0] = obj->unk64[i];
        part.unk28[1] = obj->unk78[i];
        part.unk28[2] = obj->unk8C[i];
        part.unk28[3] = obj->unkA0[i];
        part.unk28[4] = obj->unkB4[i];
        part.unk35 = obj->unkC8[i];
        part.anim.id = obj->animId[i];
        m = D_800A353C[part.anim.id].p;
        part.anim.time = m[0] - m[2];
        if (func_8002501C(&obj->pos[i], &part, 0xFFF, 0, &part.anim) >= 8 && D_800A326C > 8) {
            if (D_801C1F00 != 0) {
                func_80031ED0((SVECTOR *)&obj->pos[i], (SVECTOR *)&part, 0x14);
            } else {
                u32 *ot = D_800A32E4 + D_800A326C;
                if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                    AddPrims(ot, D_800A2FAC + 0x14, D_800A2FAC);
                }
            }
        } else {
            obj->active[i] = 0;
            obj->unkDC[i] = 0;
        }
    }
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 pad6[0xC];
    s16 unk12;
    u8 pad14[0x52];
    u8 unk66;
    u8 pad67[0x1D];
    s16 unk84;
    s16 unk86;
    s16 unk88;
    s16 unk8A;
    s16 unk8C;
    u8 pad8E[3];
    u8 unk91;
} Unk8003BE8C;

void func_8003BE8C(Unk8003BE8C *src) {
    Unk8003BB9C_Data *data;
    s16 slot;
    s16 best;
    s16 i;

    slot = 0;
    data = *(Unk8003BB9C_Data **)((u8 *)D_801F7D38 + 0x1C);
    best = 0x7FFF;
    for (i = 0; i < 10; i++) {
        if (data->unkDC[i] < best) {
            slot = i;
            best = data->unkDC[0];
        }
    }
    data->vals[slot][0] = src->unk0;
    data->vals[slot][1] = src->unk2;
    data->vals[slot][2] = src->unk4;
    data->unk50[slot] = src->unk12;
    data->unk64[slot] = src->unk84;
    data->unk78[slot] = src->unk86;
    data->unk8C[slot] = src->unk88;
    data->unkA0[slot] = src->unk8A;
    data->unkB4[slot] = src->unk8C;
    data->unkC8[slot] = src->unk91;
    data->unkF0[slot] = src->unk66;
    data->unkDC[slot] = data->unk106;
    data->unkFA[slot] = 0xFF;
    data->unk106++;
}

typedef struct {
    s16 used;
    u16 timer;
    s16 pad4;
    s16 state;
    u8 pad8[0x18];
} Unk8003BFA8_Entry;

typedef struct {
    u8 pad0[0x18];
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
} Unk8003BFA8_Data;

extern u8 *D_800A3474;
extern s16 D_800A2F6C;
extern Unk8003BA6C_Task *D_801F7D3C[];
extern s16 D_800A329C;
extern s16 D_800A2EF0;
extern s16 D_800A3274;
extern Unk80045164 *D_801FBDC8[];
extern s16 D_800A31CC;
extern s16 D_800A3054;
extern s16 D_800A2FD4;
extern s16 D_800A3324;
extern s16 D_800A32F4;
extern s16 D_800A318C;
extern s16 D_800A2EE8;
extern s16 D_800A34AC;
extern s16 D_800A32DC;
extern s16 D_800A31FC;
extern s16 D_800A3504;
extern s16 D_800A344C;
extern s16 D_800A30C4;
extern void func_8003C1C4();

void func_8003BFA8(void) {
    Unk8003BFA8_Entry *e = (Unk8003BFA8_Entry *)D_800A3474;
    Unk8003BA6C_Task *task;
    Unk8003BFA8_Data *d;
    s16 i;
    s16 last;
    s16 reset = 0;

    task = func_80021264(func_8003C1C4, 1, 0x20);
    D_801F7D3C[0] = task;
    d = (Unk8003BFA8_Data *)task->data;
    d->unk18 = 0;
    if (D_800A329C != 0) {
        d->unk1A = 1;
    } else {
        d->unk1A = 0;
    }
    d->unk1C = 0;
    for (i = 0; i < 0x80; i++) {
        D_801FBDC8[i] = 0;
    }
    D_800A31CC = 0;
    D_800A3054 = 0;
    D_800A2FD4 = 0;
    D_800A3324 = 0;
    D_800A32F4 = 0;
    D_800A318C = 0;
    D_800A2EE8 = 0;
    D_800A34AC = 0;
    D_800A32DC = 0;
    D_800A31FC = 0;
    D_800A3504 = 0;
    D_800A344C = 0;
    D_800A30C4 = 0;
    D_800A3274 = 0;
    last = 99;
    for (i = 0; i < D_800A2F6C; e++, i++) {
        if (e->used == 0) {
            if (e->timer < 30) {
                last = i;
            }
            if (e->timer != 1) {
                e->timer *= 30;
            }
        }
        if (e->state == 4) {
            if (D_800A2EF0 != 0) {
                e->state = 2;
                reset = -1;
            } else {
                e->state = 1;
                reset = 0;
            }
        }
    }
    d->unk1E = last;
    if (reset) {
        D_800A2EF0 = 0;
    }
    for (i = 0; i < 20; i++) {
        D_801C08F8[i] = 0;
    }
}

// NON_MATCHING: the case blocks' joins and the search loop's registers differ (72 lines)
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1", func_8003C1C4);
#else
typedef struct {
    s16 type;
    u16 arg;
    s16 node;
    s16 state;
    s16 once;
    s16 reset;
    u8 padC[4];
    s16 ids[8];
} Unk8003C1C4_Entry;

extern s16 D_800A61B0[];
extern s16 D_800A61D0[];
extern s16 D_801C1EE0;
extern s16 D_800A328C;
extern s16 D_800A3464;
extern s16 D_800A7F98[];
extern s16 func_8003CB90();
extern void func_8005E260(s16 arg0, s16 seconds);

void func_8003C1C4(void) {
    Unk8003BFA8_Data *d = (Unk8003BFA8_Data *)D_800A317C->vals;
    Unk8003C1C4_Entry *e = (Unk8003C1C4_Entry *)D_800A3474;
    s16 none = 0;
    s16 busy;
    s16 fire;
    s16 slot;
    s16 i;
    s16 k;
    s16 n;

    if (d->unk1C != 0) {
        return;
    }
    if (D_801C1EE0 == 0) {
        d->unk1C = -1;
    }
    busy = 0;
    if (D_800A329C != 0) {
        e++;
    }
    for (i = d->unk1A; i < D_800A2F6C; i++, e++) {
        fire = 0;
        slot = -1;
        if (d->unk1E < i) {
            if (!(((Unk8003C1C4_Entry *)D_800A3474)[d->unk1E].type & 0x80)) {
                break;
            }
            d->unk1E = D_800A2F6C + 1;
        }
        if (D_800A61B0[6] != 0 && e->type != 12) {
            continue;
        }
        switch (e->type) {
        case 0:
            if ((u16)d->unk18 >= e->arg) {
                fire = -1;
            }
            break;
        case 4:
            if (e->arg >= (u16)D_800A3054) {
                fire = -1;
            }
            break;
        case 20:
            if (e->arg >= (u16)D_800A3054) {
                fire = -1;
                D_800A61B0[11] = fire;
            }
            break;
        case 5:
            if ((u16)D_800A2FD4 >= e->arg) {
                fire = -1;
            }
            break;
        case 2:
            if (e->arg >= (u16)D_800A32F4 && D_800A2F74 != 0) {
                fire = -1;
            }
            break;
        case 1:
            slot = 0;
            if (D_800A61B0[0] != 0) {
                fire = -1;
            }
            break;
        case 3:
            slot = 1;
            if (D_800A61B0[1] != 0) {
                fire = -1;
            }
            break;
        case 8:
            slot = 4;
            if (D_800A61B0[4] != 0) {
                fire = -1;
            }
            break;
        case 6:
            slot = 3;
            if (D_800A61B0[3] != 0) {
                fire = -1;
            }
            break;
        case 7:
            if (D_800A61D0[e->arg] != 0) {
                for (k = 0; k < 8; k++) {
                    if (e->ids[k] == -1) {
                        break;
                    }
                }
                if (D_800A31CC + k < 21) {
                    fire = -1;
                    slot = e->arg + 16;
                }
            }
            break;
        case 9:
            if (e->arg >= D_800A3054 + D_800A32F4) {
                fire = -1;
            }
            break;
        case 22:
            if (e->arg >= D_800A3054 + D_800A32F4) {
                fire = -1;
                D_800A61B0[12] = fire;
            }
            break;
        case 10:
            if ((u16)D_800A2EE8 >= e->arg) {
                fire = -1;
            }
            break;
        case 11:
            slot = 5;
            if ((u16)D_800A61B0[5] == e->arg) {
                fire = -1;
            }
            break;
        case 12:
            if (D_800A61B0[6] != 0) {
                if (D_800A344C >= 3 || D_800A3084[e->node].unkE[3] != 0) {
                    busy = -1;
                    break;
                }
                d->unk1C = -1;
                fire = -1;
                func_8005E260(e->node, e->arg);
            }
            slot = 6;
            break;
        case 13:
            slot = 8;
            if (D_800A61B0[8] != 0 && e->arg >= D_800A3054 + D_800A32F4) {
                fire = -1;
            }
            break;
        case 18:
            slot = 9;
            if (D_800A61B0[9] != 0 && e->arg >= D_800A3054 + D_800A32F4) {
                fire = -1;
                D_800A61B0[10] = fire;
            }
            break;
        case 19:
            if (D_800A61B0[10] != 0) {
                fire = -1;
                slot = 10;
            }
            break;
        case 21:
            if (D_800A61B0[11] != 0) {
                fire = -1;
                slot = 11;
            }
            break;
        case 23:
            if (D_800A61B0[12] != 0) {
                fire = -1;
                slot = 12;
            }
            break;
        case 14:
            slot = 7;
            if (D_800A61B0[7] != 0) {
                fire = -1;
                n = func_8001E9DC(D_800A3464);
                k = 0;
                while (D_800A3084[n].unk16 != 3 || D_800A3084[n].unkE[3] != 0) {
                    if (++n >= D_800A3464) {
                        n = 0;
                    }
                    if (++k == D_800A3464) {
                        none = -1;
                        break;
                    }
                }
                e->node = D_800A7F98[n];
            }
            break;
        case 15:
            if (e->arg >= (u16)D_800A31FC) {
                fire = -1;
            }
            break;
        case 16:
            if ((u16)D_800A3504 >= e->arg) {
                fire = -1;
            }
            break;
        case 17:
            if (D_800A329C != 0) {
                fire = -1;
            }
            break;
        case 24:
            if (D_800A328C == 0 && e->arg >= D_800A3054 + D_800A32F4) {
                fire = -1;
                D_800A61B0[13] = fire;
                slot = 13;
            }
            break;
        case 25:
            if (D_800A61B0[13] != 0) {
                fire = -1;
                slot = 13;
            }
            break;
        case 26:
            if (D_800A318C + D_800A2EE8 >= e->arg) {
                fire = -1;
            }
            break;
        case 27:
            if (e->arg >= (u16)D_800A32F4 && D_800A2F74 != 0) {
                fire = -1;
                D_800A61B0[14] = fire;
            }
            break;
        case 28:
            if (D_800A61B0[14] != 0) {
                fire = -1;
                slot = 14;
            }
            break;
        default:
            if (!(e->type & 0x80) && (e->type & 0x40)) {
                for (k = 0; k < 8; k++) {
                    if (e->ids[k] == -1) {
                        break;
                    }
                }
                if (D_800A31CC + k < 21) {
                    fire = -1;
                }
            }
            break;
        }
        if (fire != -1) {
            continue;
        }
        if (func_8003CB90(e) != 0) {
            if (e->once != 0) {
                e->type |= 0x80;
            }
            if (slot != -1 && e->reset != 0) {
                D_800A61B0[slot] = 0;
            }
        } else if (e->once != 0) {
            if ((e->type == 0x13 || e->type == 0x15 || e->type == 0x17) && e->reset != 0) {
                D_800A61B0[slot] = 0;
            }
            e->type |= 0x40;
        }
    }
    if ((u16)++d->unk18 >= 0x4000) {
        d->unk18 = 0x3FFF;
    }
    for (k = 0; k < 16; k++) {
        D_800A61B0[k] = 0;
    }
    D_800A61B0[5] = -1;
    if (none != 0) {
        D_800A61B0[7] = -1;
    }
    if (busy != 0) {
        D_800A61B0[6] = -1;
    }
    if (D_800A3054 == 1) {
        D_800A3274++;
    } else {
        D_800A3274 = 0;
    }
}
#endif

#ifndef NON_MATCHING
INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", jtbl_8007AA48);
#endif

typedef struct {
    u8 pad0[0xA];
    s16 unkA;
    u8 padC[0x40];
    s16 unk4C;
} Unk8003D280_Door;

typedef struct {
    SVECTOR center;
    SVECTOR pos[8];
    SVECTOR rot[8];
    s16 ids[8];
    s16 count;
    u8 pad9A[2];
    s16 node;
    s16 unk9E;
    s16 unkA0;
    s16 unkA2;
    s16 unkA4;
    u8 padA6[2];
    Unk8003D280_Door *unkA8;
    Unk800358F0_Body body[2];
    s16 unk214;
    s16 unk216;
    s16 unk218;
    s16 unk21A;
    s16 unk21C;
    s16 unk21E;
    s32 unk220;
} Unk8003D280;

// NON_MATCHING: register allocation, branch layout of the early returns (57 lines)
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1", func_8003CB90);
#else
typedef struct {
    u8 pad0[4];
    s16 node;
    s16 type;
    u8 pad8[4];
    s16 dir;
    s16 formation;
    s16 ids[8];
} Unk8003CB90;

extern void (*D_800807C4[])();
extern SVECTOR D_800807D4[][8];
extern s16 D_800A344C;
extern s16 D_800A2F14;
extern s16 D_800A2F74;
extern u8 *D_800A2F1C;
extern s16 D_800A31FC;
extern s16 D_800A3054;
extern s16 D_800A31CC;
extern s16 D_800A32F4;
extern s16 D_800A2F2C;
extern s16 D_800A34AC;
extern s32 D_801D70F0[];

s16 func_8003CB90(Unk8003CB90 *g) {
    VECTOR sv;
    s32 params[6];
    Unk8003D280 *d;
    Unk80043CC4 *node;
    struct Task *task;
    s32 tmp;
    s16 id;
    s16 i;
    u8 t;

    if (g->type == 1 || g->type == 2) {
        if (D_800A344C >= 3) {
            return 0;
        }
        if (D_800A3084[g->node].unkE[3] != 0) {
            return 0;
        }
    }
    task = (struct Task *)func_80021264(D_800807C4[g->type], 1, 0x224);
    if (task == NULL) {
        return 0;
    }
    d = (Unk8003D280 *)task->vals;
    d->node = g->node;
    node = &D_800A3084[d->node];
    d->center.vy = 0x800;
    d->center.vx = node->x;
    d->center.vz = node->z;
    d->center.vy = func_80023E80(d, &tmp, &tmp);
    d->unk21C = 0;
    if (g->type == 1 || g->type == 2) {
        params[0] = 0x16;
        params[1] = func_80050974((SVECTOR *)d, 0x3FFF);
        params[2] = func_800508F0((SVECTOR *)d) * 4;
        params[3] = 0x800;
        params[4] = 0;
        params[5] = 0;
        d->unk220 = func_8004FB78(params);
    }
    for (i = 0; i < 8; i++) {
        id = g->ids[i];
        if (D_800A2F14 != 0 && D_800A2F1C[id * 0x1C] == 4) {
            if (D_800A2F74 != 0) {
                D_800A2F74--;
            } else {
                id = -1;
            }
        }
        if (id == -1) {
            break;
        }
        d->ids[i] = id;
        d->pos[i].vx = d->center.vx + D_800807D4[g->formation][i].vx;
        d->pos[i].vy = d->center.vy;
        d->rot[i].vx = 0;
        d->pos[i].vz = d->center.vz + D_800807D4[g->formation][i].vz;
        d->rot[i].vz = 0;
        d->rot[i].vy = g->dir;
        switch (D_800A2F1C[id * 0x1C]) {
        case 18:
            D_800A31FC++;
        case 2:
        case 3:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
            D_800A3054++;
            D_800A31CC++;
            break;
        case 1:
            D_800A3054++;
            D_800A32F4++;
            D_800A2F2C++;
            D_800A34AC++;
            D_800A31CC += 2;
            break;
        case 6:
        case 12:
        case 15:
        case 16:
        case 17:
            D_800A3054 += 6;
            D_800A31CC += 6;
            break;
        case 0:
            D_800A31CC++;
            break;
        case 4:
            D_800A32F4++;
            D_800A2F2C++;
            D_800A34AC++;
            D_800A31CC++;
            break;
        case 5:
        case 13:
        case 14:
            break;
        }
    }
    d->count = i;
    if (g->type == 1 || g->type == 2) {
        D_800A3084[g->node].unkE[3] = -1;
        d->unkA0 = 0;
        d->node = g->node;
        d->unkA4 = D_800A3084[g->node].unkE[1];
        d->body[0].pos.vx = D_800A3084[g->node].x;
        d->unk9E = D_800A3084[g->node].unkE[2];
        d->body[0].pos.vy = d->unk9E;
        d->body[0].rot.vx = 0;
        d->body[0].pos.vz = D_800A3084[g->node].z;
        d->body[0].scale[0] = 0x1000;
        d->body[0].scale[1] = 0x1000;
        d->body[0].scale[2] = 0x1000;
        d->body[0].rot.vz = 0;
        d->body[0].rot.vy = D_800A3084[g->node].unkE[0];
        D_800A344C++;
        d->body[0].unk20 = D_801D70F0[18 + d->unkA4];
        d->unk214 = 0;
        d->unk216 = 0;
        d->unkA8 = (Unk8003D280_Door *)&D_800A3564[D_800A3084[g->node].unk1E].unk2C;
        if (g->type == 1) {
            d->unk218 = 0x20;
            d->unkA2 = -0x1000;
        } else {
            d->unk218 = -0x20;
            d->unkA2 = 0x1000;
        }
        d->unk21A = d->unkA2;
        d->body[0].pos.vy = d->unk9E + d->unkA2;
        for (i = 0; i < d->count; i++) {
            t = D_800A2F1C[d->ids[i] * 0x1C];
            if (t == 13 || t == 14) {
                d->body[1].pos.vy = d->body[0].pos.vy;
                d->body[1].pos.vx = D_800A3084[g->node].x;
                d->body[1].rot.vx = 0;
                d->body[1].pos.vz = D_800A3084[g->node].z;
                d->body[1].rot.vz = 0;
                d->body[1].scale[0] = 0x1000;
                d->body[1].scale[1] = 0x1000;
                d->body[1].scale[2] = 0x1000;
                d->body[1].rot.vy = D_800A3084[g->node].unkE[0];
                d->body[1].unk20 = D_801D70F0[38];
            }
            if (t == 14) {
                d->unk21C = -1;
                d->body[1].unk20 = D_801D70F0[77];
            }
        }
    }
    return -1;
}
#endif

#ifndef NON_MATCHING
INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", jtbl_8007AAC0);
#endif

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007AB0C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007AB28);

// NON_MATCHING: registers in the memset loop, store order in the spawn setup and one address operand order, about 22 lines
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1", func_8003D280);
#else
typedef struct {
    s16 x, y, z;
    u8 pad6[2];
    s16 unk8, unkA, unkC;
    u8 padE[2];
    s16 unk10, unk12, unk14;
    u8 pad16[2];
    s16 unk18, unk1A, unk1C;
    u8 pad1E[0xA];
    s16 type;
    u8 pad2A[2];
    s16 unk2C;
    u8 pad2E[2];
    s16 unk30;
    u8 pad32[0x1A];
    s16 unk4C, unk4E, unk50;
    u8 pad52[0x10];
    s16 unk62;
    u8 anim[2];
    s16 unk66;
    u8 pad68[2];
    s16 unk6A;
    u8 pad6C[4];
    s32 unk70;
    u8 pad74[6];
    s16 unk7A;
    u8 pad7C[8];
    s16 unk84, unk86, unk88, unk8A, unk8C;
    u8 pad8E[3];
    u8 unk91;
    s16 unk92;
    s16 unk94, unk96, unk98;
    u8 pad9A[2];
    s16 unk9C, unk9E, unkA0;
    u8 padA2[2];
    s16 unkA4, unkA6, unkA8;
    u8 padAA[2];
    s32 unkAC, unkB0, unkB4;
    u8 padB8[6];
    s16 unkBE;
    s16 unkC0;
    u8 padC2[6];
    s16 unkC8;
    u8 padCA;
    u8 unkCB;
    u8 padCC[6];
    s16 unkD2, unkD4, unkD6;
    u8 padD8[6];
    s16 unkDE, unkE0;
    u8 padE2[8];
    s16 unkEA;
    s16 unkEC;
    u8 padEE[2];
    s16 unkF0, unkF2, unkF4, unkF6;
    s16 unkF8[3];
    s16 unkFE, unk100, unk102, unk104, unk106, unk108, unk10A, unk10C, unk10E, unk110, unk112;
    s16 vals[8];
    u8 pad124[0x34];
    s16 unk158, unk15A, unk15C, unk15E, unk160;
    u8 pad162[2];
} Unk8003D280_Obj;

typedef struct {
    u8 type;
    u8 unk1, unk2, unk3, unk4, unk5, unk6;
    u8 pad7[2];
    u8 unk9, unkA, unkB;
    s16 vals[8];
} Unk8003D280_Spawn;

typedef struct {
    u8 v[5];
} Unk8003D280_Tbl;

extern Unk8003D280_Tbl D_800A2AB0;
extern u8 *D_800A2F1C;
extern void (*D_80080994[])();
extern char D_8007AB0C[];
extern char D_8007AB28[];
extern struct Task *volatile D_801F7D58;
extern void func_80067670();
extern int printf(const char *fmt, ...);
extern void func_8003E1D0(void);

void func_8003D280(void) {
    Unk8003D280 *d = (Unk8003D280 *)D_800A317C->vals;
    SVECTOR sv;
    Unk8003D280_Tbl tbl = D_800A2AB0;
    Unk8003D280_Spawn *spawn;
    Unk8003D280_Obj *obj;
    struct Task *task;
    struct Task *self;
    Unk800A30B4 *e;
    u32 *p;
    u16 t;
    s16 i;
    s16 j;
    s16 *vals;

    for (i = 0; i < d->count; i++) {
        spawn = (Unk8003D280_Spawn *)(D_800A2F1C + d->ids[i] * 0x1C);
        if (spawn->type == 0x13) {
            func_80067670(spawn);
            continue;
        }
        if (D_800A3084[d->node].unk16 == 3) {
            task = (struct Task *)func_80021264(func_8003E1D0, 1, 0x164);
            if (task == NULL) {
                printf(D_8007AB0C);
                return;
            }
            task->saved = D_80080994[spawn->type];
        } else {
            task = (struct Task *)func_80021264(D_80080994[spawn->type], 1, 0x164);
            if (task == NULL) {
                printf(D_8007AB28);
                return;
            }
        }
        obj = (Unk8003D280_Obj *)task->vals;
        p = (u32 *)obj;
        t = 0;
        do {
            *p++ = 0;
            t++;
        } while (t < 0x59);
        obj->type = spawn->type;
        obj->x = d->pos[i].vx;
        obj->y = d->pos[i].vy;
        obj->z = d->pos[i].vz;
        obj->unk62 = func_8003D890((Unk80045164 *)obj);
        if (obj->unk62 == -1) {
            self = D_800A317C;
            D_800A317C = task;
            func_80021554();
            D_800A317C = self;
            return;
        }
        obj->unkBE = 0;
        obj->unk10 = 0;
        obj->unk12 = d->rot[i].vy;
        obj->unk14 = 0;
        obj->unk18 = 0;
        obj->unk1A = 0;
        obj->unk1C = 0;
        obj->unk4C = 0;
        obj->unk4E = 0;
        obj->unk50 = 0;
        obj->unk30 = 0;
        obj->unk2C = 0;
        obj->unkA = obj->y;
        obj->unkC = obj->z;
        vals = obj->vals;
        obj->unk112 = obj->unk12;
        obj->unk8 = obj->x;
        obj->unk70 = (s16)func_8001E9DC(0x1000);
        obj->unk6A = 0xA4;
        obj->unk66 = 0;
        obj->unk7A = 0;
        obj->unkD4 = 0;
        obj->unkEA = func_8001E9DC(50) + 20;
        obj->unk160 = func_8001E9DC(70) + 20;
        obj->unk10E = 10;
        obj->unk9C = 0;
        obj->unk9E = 0;
        obj->unkA0 = 0;
        obj->unkA4 = 0;
        obj->unkA6 = 0;
        obj->unkA8 = 0;
        obj->unkAC = 200;
        obj->unkB0 = 0x380;
        obj->unkB4 = 200;
        obj->unkC0 = 0;
        obj->unkBE = 0;
        obj->unkC8 = 0;
        obj->unkDE = 0;
        obj->unkE0 = 0;
        obj->unk104 = 0;
        obj->unk106 = 0;
        obj->unk108 = 1;
        obj->unk94 = obj->x;
        obj->unk96 = obj->y;
        obj->unk98 = obj->z;
        obj->unkCB = obj->unk62;
        obj->unk100 = spawn->unk2 * 5;
        obj->unkFE = 0;
        for (j = 0; j < 3; j++) {
            obj->unkF8[i] = 0;
        }
        obj->unkF4 = spawn->unk3 - 1;
        if (obj->unkF4 < 0) {
            obj->unkF4 = 0;
        }
        if (spawn->unkA != 0) {
            (&obj->unkF6)[spawn->unkA] = spawn->unkB;
        }
        obj->unk102 = spawn->unk4;
        obj->unkD2 = spawn->unk5;
        obj->unk10A = 0x352;
        obj->unk10C = 0x1400;
        obj->unkF2 = spawn->unk6 + 1;
        obj->unk110 = tbl.v[spawn->unk9];
        obj->unkF0 = 0;
        obj->unkEC = 3;
        obj->unk158 = 0;
        obj->unk15C = 0;
        obj->unk15E = 0;
        obj->unkD6 = d->node;
        func_80024D00((Obj80024D00 *)obj->anim);
        func_80024DA8((Anim *)obj->anim, 8, 0, 0xA4, 4);
        func_80024DA8((Anim *)obj->anim, D_8007C560[obj->unkF4], 0, 0xA4, 4);
        if (spawn->unk1 >= 4 && spawn->unk1 < 9) {
            obj->unk15A = 1;
        } else {
            obj->unk15A = 0;
        }
        e = &D_800A30B4[spawn->unk1];
        obj->unk84 = e->unk0;
        obj->unk86 = e->unk2;
        obj->unk88 = e->unk4;
        obj->unk8A = e->unk6;
        obj->unk8C = e->unk8;
        obj->unk91 = e->unkA;
        obj->unk92 = 0;
        switch (obj->type) {
        case 0:
            D_801F7D50.unk0 = task;
            obj->unkF2 = D_801D2068.unk2E.unkC;
            obj->unkF4 = D_801D2068.unk2E.unk8;
            obj->unkF6 = D_801D2068.unk2E.unkA;
            obj->unk100 = D_801D2068.unk2E.unk0;
            obj->unkF8[0] = D_801D2068.unk2E.unk10;
            obj->unkF8[1] = D_801D2068.unk2E.unk12;
            obj->unkF8[2] = D_801D2068.unk2E.unk14;
            break;
        case 6:
        case 12:
        case 15:
        case 16:
        case 17:
            D_801F7D58 = task;
            /* fallthrough */
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 7:
        case 8:
        case 9:
        case 11:
        case 18:
            for (j = 0; j < 8; j++) {
                vals[j] = spawn->vals[j];
            }
            break;
        }
    }
}
#endif

#ifndef NON_MATCHING
INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", jtbl_8007AB40);
#endif

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007AB8C);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2AB0);

s16 func_8003D890(Unk80045164 *obj) {
    s16 i;

    for (i = 0; i < 0x80; i++) {
        if (D_801FBDC8[i] == 0) {
            D_801FBDC8[i] = obj;
            return i;
        }
    }
    return -1;
}

extern s16 D_801C1EF6;
extern s16 D_800A61B0[];

void func_8003D8EC(Unk80045164 *obj, s16 arg1) {
    s32 params[6];

    if (obj->unk62 != -1) {
        D_801FBDC8[obj->unk62] = NULL;
    }
    switch (obj->unk28) {
    case 13:
        break;
    case 4:
        D_800A31CC--;
        D_800A32F4--;
        if (arg1) {
            D_800A318C++;
        } else {
            D_800A2EE8++;
        }
        if (D_800A32F4 == 0 && D_800A2F14 != 0 && D_800A2F74 == 0) {
            if (arg1) {
                params[0] = 0x33;
                params[1] = 0x3FFF;
                params[2] = 0;
                params[3] = 0x400;
                params[4] = 0;
                params[5] = 1;
                params[3] = D_801C1EF6 + 0x400;
                func_8004FB78(params);
            }
            D_800A61B0[6] = -1;
        }
        break;
    case 18:
        D_800A31FC--;
        D_800A3504++;
    default:
        D_800A31CC--;
        D_800A3054--;
        D_800A2FD4++;
        if (D_800A3054 == 0 && D_800A2F14 == 0) {
            params[0] = 0x33;
            params[1] = 0x3FFF;
            params[2] = 0;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 1;
            params[3] = D_801C1EF6 + 0x400;
            func_8004FB78(params);
            D_800A61B0[6] = -1;
        }
        break;
    }
}

extern void func_8003D280(void);

void func_8003DAE8(void) {
    func_8003D280();
    func_80021554();
}

void func_8003DB10(void) {
    func_8003D280();
    func_80021554();
}

// NON_MATCHING: the call arguments in the effect loop are set up earlier in the original, and the sine read is scheduled differently (33 lines)
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1", func_8003DB38);
#else
typedef struct {
    s16 x, y, z;
    u8 pad6[2];
    s16 unk8, unkA, unkC;
    u8 padE[2];
    SVECTOR rot;
    u8 pad18[0xA];
    s16 unk22;
    u8 pad24[4];
    s16 type;
    u8 pad2A[0x22];
    s16 unk4C, unk4E, unk50;
    u8 pad52[0x12];
    u8 anim[6];
    s16 unk6A;
    u8 pad6C[0x28];
    s16 unk94, unk96, unk98;
    u8 pad9A[4];
    s16 unk9E;
    u8 padA0[4];
    s16 unkA4, unkA6, unkA8;
    u8 padAA[0x12];
    s16 unkBC, unkBE, unkC0, unkC2;
    u8 padC4[4];
    s16 unkC8;
    u8 padCA[8];
    s16 unkD2, unkD4, unkD6, unkD8, unkDA, unkDC;
    u8 padDE[0x36];
    s16 unk114, unk116, unk118;
} Unk8003DB38;

typedef struct {
    Anim anim;
    s16 unk20[5];
    s16 unk2A;
    s8 unk2C;
    u8 unk2D;
    s16 unk2E;
} Unk8003DB38_Part;

typedef struct {
    s16 v[20];
} Unk8003DB38_Tbl;

extern Unk8003DB38_Tbl D_8007AB8C;
extern s16 func_800395C0(s16 a, s16 b);
extern s32 func_80043A90(SVECTOR *a, SVECTOR *b);
extern short func_80043D68(short a, short b, short scale);
extern SVECTOR D_800A34B4;

void func_8003DB38(void) {
    s16 c;
    Unk8003DB38 *obj = (Unk8003DB38 *)D_800A317C->vals;
    SVECTOR *sub = (SVECTOR *)&obj->unk114;
    SVECTOR *pt = sub;
    Unk8003DB38_Part part;
    Unk8002A35C pos;
    Unk8003DB38_Tbl tbl = D_8007AB8C;
    Unk800A30B4 *e;
    u32 *ot;
    s32 tmp;
    s32 dist;
    s16 a;
    s16 r;
    s16 j;

    dist = func_80043B6C(&pos, obj);
    a = func_80028B04(&pos, (Unk8002A35C *)obj) & 0xFFF;
    obj->unk22 = a;
    obj->rot.vy = func_80043814(obj->rot.vy, a, 0x80) & 0xFFF;
    if (obj->rot.vy == obj->unk22) {
        obj->unk4C = func_800395C0(obj->x, pos.x);
        obj->unk50 = func_800395C0(obj->z, pos.z);
        obj->unk4E = 0;
        obj->x += obj->unk4C;
        obj->z += obj->unk50;
        obj->unk6A = func_80043A90((SVECTOR *)&obj->unk8, (SVECTOR *)obj) * 4;
        obj->unk8 = obj->x;
        obj->unkA = obj->y;
        obj->unkC = obj->z;
        func_80024EF0((Anim *)obj->anim);
        obj->unkD4 += obj->unkDA;
    }
    func_80031200((Unk80031200 *)obj);
    obj->unkC8 = 0;
    obj->unkBC = 0;
    func_80041C48((Unk800436E4_Probe *)&obj->unk94);
    if (obj->unkC0 != 0) {
        obj->x += obj->unkA4;
        obj->y += obj->unkA6;
        obj->z += obj->unkA8;
        obj->unk50 >>= 1;
    }
    obj->unkA4 = 0;
    obj->unkA6 = 0;
    obj->unkA8 = 0;
    obj->unkC0 = 0;
    obj->unkC2 = 0;
    obj->unk94 = obj->x;
    obj->unk96 = obj->y;
    obj->unk98 = obj->z;
    obj->unk9E = -obj->rot.vy;
    obj->y = func_80023E80(obj, &tmp, &tmp);
    if (obj->type == 13) {
        pt->vx = obj->x;
        pt->vy = obj->y;
        pt->vz = obj->z;
        func_80032344((Unk80032344 *)pt, 1);
    } else {
        func_80031320((Unk80045164 *)obj);
    }
    switch (obj->type) {
    case 6:
    case 12:
    case 15:
    case 16:
    case 17:
        func_80024A2C((Obj80024D00 *)obj->anim, (Obj80024D00 *)&part);
        e = &D_800A30B4[tbl.v[obj->type]];
        part.unk20[0] = e->unk0;
        part.unk20[1] = e->unk2;
        part.unk20[2] = e->unk4;
        part.unk20[3] = e->unk6;
        part.unk20[4] = e->unk8;
        part.unk2D = e->unkA;
        for (j = 0; j < 5; j++) {
            pos.x = ((D_800854C0[(j << 9) & 0xFFF] * 3) >> 5) + obj->x;
            pos.y = obj->y;
            pos.z = ((D_800854C0[((j << 9) + 0x400) & 0xFFF] * 3) >> 5) + obj->z;
            if (func_8002501C(&pos, &obj->rot, 0xFFF, 0, &part.anim) == 9 && D_800A326C >= 9) {
                ot = &D_800A32E4[D_800A326C];
                if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                    AddPrims(ot, D_800A2FAC + 0x14, D_800A2FAC);
                }
            }
        }
        break;
    case 1:
        func_80024A2C((Obj80024D00 *)obj->anim, (Obj80024D00 *)&part);
        e = &D_800A30B4[sub->vy];
        part.unk20[0] = e->unk0;
        part.unk20[1] = e->unk2;
        part.unk20[2] = e->unk4;
        part.unk20[3] = e->unk6;
        part.unk20[4] = e->unk8;
        part.unk2D = e->unkA;
        r = obj->rot.vy;
        c = D_800854C0[(r + 0x400) & 0xFFF];
        D_800A34B4.vx = (-(D_800854C0[r] << 9) >> 12) + obj->x;
        D_800A34B4.vy = obj->y;
        D_800A34B4.vz = (c >> 3) + obj->z;
        if (func_8002501C(&D_800A34B4, &obj->rot, 0xFFF, 0, &part.anim) == 9) {
            ot = &D_800A32E4[D_800A326C];
            if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                AddPrims(ot, D_800A2FAC + 0x14, D_800A2FAC);
            }
        }
        break;
    }
    if (obj->unkD4 >= 0x1000) {
        if (dist > 0x140) {
            obj->unkD4 -= obj->unkDA;
            return;
        }
        obj->unkD4 = 0;
        obj->unkD6 = obj->unkD8;
        obj->unkD8 = func_80043770(obj->unkD8, obj->unkDC);
        obj->unkDA = func_80043D68(obj->unkD6, obj->unkD8, obj->unkD2);
        obj->unkA4 = 0;
        obj->unkA6 = 0;
        obj->unkA8 = 0;
        obj->unkC0 = 0;
        obj->unkBE = 0;
        obj->unkC8 = 0;
        obj->unk4C = 0;
        obj->unk4E = 0;
        obj->unk50 = 0;
        D_800A317C->func = D_800A317C->saved;
    }
}
#endif

#ifndef NON_MATCHING
INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", jtbl_8007ABB8);
#endif

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007ABFC);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007AC20);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007AC34);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007AC48);

typedef struct {
    s16 x, y, z;
    s16 pad6;
    s16 rx, ry, rz;
    s16 padE;
    s32 sx, sy, sz;
    s32 pad1C;
    s32 unk20;
} Unk8003E1D0_Model;

typedef struct {
    s16 x, y, z;
    s16 pad6;
    s16 unk8, unkA, unkC;
    s16 padE[2];
    s16 unk12;
    u8 pad14[0x14];
    s16 unk28;
    u8 pad2A[0x22];
    s16 unk4C, unk4E, unk50;
    u8 pad52[0x5A];
    s32 unkAC;
    s32 padB0;
    s32 unkB4;
    u8 padB8[0x1C];
    s16 unkD4, unkD6, unkD8, unkDA, unkDC;
    u8 padDE[4];
    s16 unkE2, unkE4;
    u8 padE6[0x2E];
    Unk8003E1D0_Model model;
} Unk8003E1D0;

extern SVECTOR D_800A34B4;
extern SVECTOR D_800A3544;
extern s16 func_80043CC4(s16 id);
extern short func_80043D68(short a, short b, short scale);
extern void func_8004379C(short id, SVECTOR *out);
extern void func_8003DB38(void);

void func_8003E1D0(void) {
    Unk8003E1D0 *obj = (Unk8003E1D0 *)D_800A317C->vals;
    Unk8003E1D0_Model *m = &obj->model;
    s32 d, e;

    obj->unkD8 = obj->unkDC = func_80043CC4(obj->unkD6);
    func_8004379C(obj->unkD6, &D_800A34B4);
    func_8004379C(obj->unkD8, &D_800A3544);
    d = func_8002A35C((Unk8002A35C *)&D_800A34B4, (Unk8002A35C *)&D_800A3544);
    e = func_8002A35C((Unk8002A35C *)obj, (Unk8002A35C *)&D_800A3544);
    obj->unkD4 = (d < e ? 0x200000 : 0x400000) / d;
    obj->unkDA = func_80043D68(obj->unkD6, obj->unkD8, 0x40);
    obj->unk4C = 0;
    obj->unk4E = 0;
    obj->unk50 = 0;
    obj->unk8 = obj->x;
    obj->unkA = obj->y;
    obj->unkC = obj->z;
    obj->unkE2 = func_8001E9DC(20) + 20;
    obj->unkE4 = 0;
    obj->unkAC = 100;
    obj->unkB4 = 100;
    if (obj->unk28 == 13) {
        m->x = obj->x;
        m->y = obj->y;
        m->z = obj->z;
        m->rx = 0;
        m->ry = obj->unk12;
        m->rz = 0;
        m->sx = 0x1000;
        m->sy = 0x1000;
        m->sz = 0x1000;
        m->unk20 = D_801D70F0[38];
        obj->unkD4 = 0;
    }
    D_800A317C->func = func_8003DB38;
}

void func_8003E384(Unk80045164 *obj) {
    obj->unk94.f18 = func_800437C8(obj->unk94.f18, 200, 2);
    obj->unk94.f20 = func_800437C8(obj->unk94.f20, 200, 2);
}

extern int CdSync(int mode, unsigned char *result);
extern int CdInit(void);

void func_8003E3CC(void) {
    u8 result[8];

    CdSync(0, result);
    CdControl(10, 0, result);
    CdSync(0, result);
    CdInit();
}

typedef struct {
    s32 offset;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} PackEntry;

typedef struct {
    s32 count;
    PackEntry entries[1];
} Pack;

void *func_8003E414(void *data, s16 i) {
    Pack *pack = data;
    return (u8 *)pack + pack->entries[i].offset;
}

u32 func_8003E42C(void *data, s16 i) {
    return ((Pack *)data)->entries[i].unk4;
}

s32 func_8003E444(void *data, s16 i) {
    return ((Pack *)data)->entries[i].unk8;
}

s32 func_8003E45C(void *data, s16 i) {
    return ((Pack *)data)->entries[i].unkC;
}

void func_8003E474(void) {
}

extern volatile s16 D_800A2F84;

void func_8003E47C(void) {
    D_800A2F84 = 20;
}

extern char D_8007ABFC[];
extern int printf(const char *fmt, ...);
extern int ResetGraph(int mode);
extern void PadStop(void);
extern void StopPAD(void);
extern void func_80076F04(void);
extern void func_8006B188(s16);

void func_8003E490(void) {
    printf(D_8007ABFC);
    ResetGraph(3);
    PadStop();
    StopPAD();
    func_80076F04();
    func_800206CC();
    func_8006B188(1);
}

typedef struct {
    u8 loc[4];
    s32 size;
    u8 pad8[0x10];
} CdFileEntry;

extern volatile s16 D_800A345C;
extern volatile s16 D_800A334C;
extern volatile s16 D_800A34E4;
extern volatile s16 D_800A3124;
extern volatile s16 D_800A2F94;
extern s16 D_800A2FA4;
extern u32 *D_800A3254;
extern u8 *D_800A2C0C;
extern char D_8007AC20[];
extern char D_8007AC34[];
extern char D_8007AC48[];
extern int ResetCallback(void);
extern void CdReadCallback(void (*func)());
extern int printf(const char *fmt, ...);
extern void func_8003E3CC(void);
extern void func_8003E490(void);

void func_8003E4E8(void) {
    u8 unused[8];
    u8 result[8];
    CdFileEntry *e;
    s16 r;

    if (D_800A345C != 0) {
        r = CdSync(1, result);
        printf(D_8007AC20, result[0]);
        printf(D_8007AC34, r);
        if (r == 5) {
            D_800A334C = 601;
        } else if (r == 2) {
            ResetCallback();
            CdReadCallback(func_8003E47C);
            CdRead((u32)(((CdFileEntry *)D_800A2C0C)[D_800A3124].size + 0x7FF) >> 11, D_800A3254, 0x80);
            D_800A345C = 0;
        }
    }
    if (D_800A2F84 != 0) {
        D_800A2F84--;
        if (D_800A2F84 == 0) {
            func_800206CC();
            D_800A2FA4 = 0;
            D_800A317C->func = D_800A34A4;
            return;
        }
    }
    D_800A334C++;
    if (D_800A334C >= 601) {
        printf(D_8007AC48);
        D_800A34E4++;
        if (D_800A34E4 >= 4) {
            func_8003E490();
        }
        D_800A334C = 0;
        D_800A2F84 = 0;
        ResetCallback();
        CdReadCallback(NULL);
        if (D_800A2F94 != 0) {
            D_800A345C = 100;
            D_800A2F94 = 0;
        } else {
            D_800A345C = 25;
        }
        e = &((CdFileEntry *)D_800A2C0C)[D_800A3124];
        func_8003E3CC();
        CdControl(0x15, e->loc, 0);
    }
}

void func_8003E77C(void *dest, s32 arg1) {
    s32 file;

    D_800A34E4 = 0;
    D_800A334C = 0;
    D_800A2F84 = 0;
    file = arg1;
    D_800A2FA4 = file;
    ResetCallback();
    if (D_800A2F94 != 0) {
        D_800A345C = 100;
    } else {
        D_800A345C = 30;
    }
    D_800A3124 = file;
    D_800A3254 = dest;
    if (((CdFileEntry *)D_800A2C0C)[(s16)file].size == 0) {
        func_8003E490();
    }
    CdControl(0x15, ((CdFileEntry *)D_800A2C0C)[(s16)file].loc, 0);
    D_800A2F94 = 0;
}

typedef struct {
    s16 unk0;
    s16 next;
    u8 pad4[0x20];
    s16 *file;
} Unk8003E970;

extern s16 D_800A2FFC;
extern s16 D_800A2F54;
extern void *D_800A310C;
extern void *D_800A3154;
extern s16 D_800809E4[];
extern struct Unk800584A4 *D_800A3564;
extern volatile s16 D_800A2F94;
extern void *func_8001FE84(s32 size);
extern void CdReadCallback(void (*func)());
extern void func_8003E47C();
extern void func_8003F9F8();

void func_8003E85C(void) {
    Unk8003E970 *data;

    D_800A2FFC = 0;
    data = (Unk8003E970 *)D_800A317C->vals;
    D_800A2F54 = 7;
    D_800A33E4 = D_800A310C;
    D_800A3154 = func_8001FE84(0x8400);
    D_800A340C = func_8001FE84(0x10000);
    D_800A30B4 = func_8001FE84(0xF0);
    D_800A3564 = func_8001FE84(D_800809E4[D_800A307C] * 180);
    D_800A2F94 = -1;
    CdReadCallback(func_8003E47C);
    func_8003E77C(D_800A33E4, D_800A307C + 0x55);
    data->unk0 = 0;
    D_800A34A4 = func_8003F9F8;
    D_800A317C->func = func_8003E4E8;
}

void func_8003E970(void) {
    Unk8003E970 *data = (Unk8003E970 *)D_800A317C->vals;
    s16 *file = data->file;
    s16 end = *file;
    s16 done = 0;
    s16 i;

    if (data->next + 50 < *file) {
        end = data->next + 50;
    } else {
        done = -1;
    }
    for (i = data->next; i < end; i++) {
        D_801D70F0[i] = (s32)D_800A33E4;
        D_800A33E4 = func_8003219C(func_8003E414(file, i), D_800A33E4);
    }
    data->next = end;
    if (done) {
        D_800A317C->func = func_8003F9F8;
    }
}

extern u16 *D_800A3004;
extern u16 *D_800A2F5C;
extern u16 D_800A79FE;

void func_8003EA9C(void *file) {
    u16 *p;

    D_800A3004 = p = func_8003E414(file, 0);
    D_800A2F5C = p + 3;
    D_800A79FE = *p;
}

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad6;
} MapVert;

typedef struct {
    MapVert *v[4];
    u16 shade;
    u16 flags;
} MapFace;

typedef struct {
    u8 pad0[4];
    u16 w;
    u8 pad6[2];
    u16 h;
    u8 padA[2];
    s32 nfaces;
    s32 nverts;
    MapFace faces[1];
} MapHdr;

extern s16 D_801D72F0[];
extern u16 D_80080A18[];

void func_8003EAE0(void *file) {
    MapHdr *hdr = func_8003E414(file, 3);
    MapFace *f;
    MapVert *verts;
    GridCell *c;
    MapVert *a;
    MapVert *b;
    s32 i;
    s32 j;
    s16 k;
    s16 dx;
    s16 dz;
    u16 w;
    u16 h;
    s32 nv;
    GridCell *vc;
    s16 t;

    w = hdr->w;
    D_800A79F0.w = w;
    h = hdr->h;
    D_800A79F0.h = h;
    D_800A79F0.nfaces = hdr->nfaces;
    nv = hdr->nverts;
    D_800A79F0.unk0 = 1;
    f = D_800A79F0.faces = hdr->faces;
    D_800A79F0.cells = (GridCell *)&f[D_800A79F0.nfaces];
    vc = &D_800A79F0.cells[D_800A79F0.w * D_800A79F0.h];
    D_800A79F0.z = D_800A79F0.h >> 1;
    D_800A79F0.unkA = w << 9;
    D_800A79F0.unkC = h << 9;
    D_800A79F0.x = D_800A79F0.w >> 1;
    D_800A79F0.nverts = nv;
    D_800A79F0.verts = (MapVert *)vc;
    verts = D_800A79F0.verts;
    c = D_800A79F0.cells;
    for (i = 0; i < D_800A79F0.nverts; i++) {
        verts[i].y += D_80080A18[D_800A307C];
    }
    i = D_800A79F0.w * D_800A79F0.h;
    while (i--) {
        c->unk4 = 0;
        if ((s32)c->faces == -1) {
            c->faces = NULL;
        } else {
            c->faces = (Unk80032344_Face *)&f[(s32)c->faces];
        }
        c++;
    }
    for (i = 0; i < D_800A79F0.nfaces; i++, f++) {
        D_801D72F0[f->flags & 0x1F]++;
        j = (s32)f->v[0];
        f->v[0] = &verts[j];
        j = (s32)f->v[1];
        f->v[1] = &verts[j];
        j = (s32)f->v[2];
        f->v[2] = &verts[j];
        if ((s32)f->v[3] == -1) {
            f->v[3] = f->v[2];
        } else {
            f->v[3] = &verts[(s32)f->v[3]];
        }
        k = (s16)f->flags >> 9;
        if (D_800A307C == 0) {
            if (k != 0) {
                k--;
            }
        } else if (k == 8) {
            k = 7;
        }
        f->flags = (k << 8) | (f->flags & 0xFF);
        if (f->shade == 0) {
            f->flags |= (func_8001E9DC(15) << 8) + 4;
            func_8001E9DC(15);
            f->shade = 0x7F;
            f->flags |= 0x304;
        }
        f->shade *= 44;
        t = f->flags & 0x1F;
        if (t >= 30) {
            a = f->v[1];
            b = f->v[0];
            dx = (a->x - b->x) >> 1;
            dz = (a->z - b->z) >> 1;
            f->v[0]->x += dx;
            f->v[0]->z += dz;
            f->v[1]->x = SquareRoot0(dx * dx + dz * dz);
        } else if (t == 15) {
            f->flags = (f->flags & 0xFF00) | 2;
        }
    }
}

extern u32 func_8003E42C(void *, s16);

void func_8003EEA8(void *file) {
    Unk80043CC4 *node;
    u32 count;
    u32 n;
    s16 i;

    D_800A3084 = func_8003E414(file, 1);
    count = func_8003E42C(file, 1) >> 5;
    i = 0;
    while (1) {
        n = count--;
        if (n == 0) break;
        node = &D_800A3084[i];
        i++;
        node->x -= D_800A79F0.x << 9;
        node->z -= D_800A79F0.z << 9;
        node->unkE[0] = 0;
        node->unkE[1] = 0;
        node->unkE[2] = 0;
        node->unkE[3] = 0;
    }
    D_800A31DC = i;
}

typedef struct {
    u16 n;
    s32 off;
} Unk8003EF64_Entry;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    u16 unkA;
} Unk8003EF64_Def;

extern u8 *D_800A2F1C;
extern u8 *D_800A32EC;
extern u16 D_800A30BC;
extern u16 D_800A3434;

void func_8003EF64(void *file) {
    Unk8003EF64_Entry *hdr;
    u16 *src;
    s16 i;

    hdr = func_8003E414(file, 4);
    D_800A3474 = (u8 *)hdr + hdr[0].off;
    D_800A2F1C = (u8 *)hdr + hdr[1].off;
    src = (u16 *)((u8 *)hdr + hdr[2].off);
    D_800A32EC = (u8 *)hdr + hdr[3].off;
    D_800A2F6C = hdr[0].n;
    D_800A30BC = hdr[1].n;
    D_800A3434 = hdr[3].n;
    D_800A324C = hdr[2].n;
    for (i = 0; i < D_800A324C; i++) {
        ((Unk8003EF64_Def *)D_800A30B4)[i].unk0 = src[0] * 0x2C;
        ((Unk8003EF64_Def *)D_800A30B4)[i].unk2 = src[1] * 0x2C;
        ((Unk8003EF64_Def *)D_800A30B4)[i].unk4 = src[2] * 0x2C;
        ((Unk8003EF64_Def *)D_800A30B4)[i].unk6 = src[3] * 0x2C;
        ((Unk8003EF64_Def *)D_800A30B4)[i].unk8 = src[4] * 0x2C;
        ((Unk8003EF64_Def *)D_800A30B4)[i].unkA = src[5];
        src += 6;
    }
}

// NON_MATCHING: register allocation and instruction order throughout, about 360 lines
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1", func_8003F0E4);
#else
typedef struct {
    s16 unk0;
    s16 index;
    u8 pad4[0x24];
    u16 *script;
} Unk8003F0E4_Vals;

typedef struct {
    s32 unk0;
    s32 unk4;
    s16 unk8;
    u16 unkA;
} Unk800A7A0C_Cell;

/* One wall piece: its corners relative to the cell, and the code of the piece chained after it. */
typedef struct {
    s16 x0, z0, x1, z1;
    u16 next;
} Unk8008041C_Wall;

typedef struct {
    s16 dx, dz;
    s16 unk4, unk6;
    s16 unk8;
} Unk80080A4C_Box;

/* Unk800584A4 from 0x2C: a vertical quad, four corner pointers and the corners. */
typedef struct {
    SVECTOR *v[4];
    s16 unk10;
    s16 unk12;
    SVECTOR p[4];
    s16 unk34;
    s16 unk36;
} Unk8003F0E4_Quad;

extern u16 D_800A79F6;
extern Unk800A7A0C_Cell *D_800A7A0C;
extern s32 D_80080254[];
extern Unk8008041C_Wall D_8008041C[], D_800804BC[];
extern Unk80080A4C_Box D_80080A4C[], D_80080AEC[];
extern s16 D_8008055C[][3];
extern u16 D_80080574[];
extern void (*D_8008008C[])(Unk800584A4 *obj, s32 type, s32 variant);

void func_8003F0E4(void) {
    Unk8003F0E4_Vals *vals;
    u16 *script;
    Unk800584A4 *obj;
    Unk800584A4 *cur;
    Unk8003F0E4_Quad *quad;
    Unk800A7A0C_Cell *cell;
    s16 left;
    s16 tmp;
    s16 alt;
    s16 h;
    u16 code;
    u16 next;
    s32 type;
    s32 variant;
    s32 kind;
    s32 shade;
    s32 x, z;
    s32 done;

    vals = (Unk8003F0E4_Vals *)D_800A317C->vals;
    script = vals->script;
    D_800A301C = vals->index;
    left = 50;
    if (D_800A301C < D_800A3074) {
        do {
            obj = &D_800A3564[D_800A301C];
            obj->unk2A = -1;
            obj->unk2 = 0x400;
            obj->unk0 = *script++ - (D_800A79F2 << 9);
            obj->unk4 = *script++ - (D_800A79F4 << 9);
            code = *script;
            obj->unk28 = code;
            script += 2;
            tmp = obj->unk0 + (D_800A79F2 << 9);
            tmp /= 1024;
            obj->unkAC = tmp + (((s16)(obj->unk4 + (D_800A79F4 << 9)) / 1024) << 5);
            type = (s16)code >> 8;
            obj = &D_800A3564[D_800A301C];
            obj->unk2 = func_80023E80(obj, (s32 *)&tmp, (s32 *)&tmp);
            obj->unk24 = (obj->unk0 >> 9) + D_800A79F2;
            obj->unk26 = (obj->unk4 >> 9) + D_800A79F4;
            cell = &D_800A7A0C[D_800A79F6 * obj->unk26 + obj->unk24];
            cell->unk4 = D_80080254[type];
            variant = code & 0xFF;
            cell->unkA = D_800A301C;
            obj->unkB2 = D_800A301C;
            if (type < 0x30) {
                alt = type >= 0x20 ? -1 : 0;
                kind = type;
                do {
                    kind &= 0xF;
                    obj = &D_800A3564[D_800A301C];
                    quad = (Unk8003F0E4_Quad *)&obj->unk2C;
                    shade = obj->unk28 >> 12;
                    x = obj->unk0 & ~0x1FF;
                    obj->unk0 = x + 0x100;
                    z = obj->unk4 & ~0x1FF;
                    obj->unk4 = z + 0x100;
                    if (alt) {
                        tmp = (D_800804BC[kind].x0 - D_800804BC[kind].x1) >> 1;
                    } else {
                        tmp = (D_8008041C[kind].x0 - D_8008041C[kind].x1) >> 1;
                    }
                    cur = &D_800A3564[D_800A301C];
                    cur->unk98 = 0xBD3;
                    cur->unk7E = cur->unk2;
                    if (alt) {
                        cur->unk7C = x + D_80080AEC[kind].dx;
                        cur->unk80 = z + D_80080AEC[kind].dz;
                        cur->unk94 = D_80080AEC[kind].unk4;
                        cur->unk9C = D_80080AEC[kind].unk6;
                        cur->unk86 = D_80080AEC[kind].unk8;
                    } else {
                        cur->unk7C = x + D_80080A4C[kind].dx;
                        cur->unk80 = z + D_80080A4C[kind].dz;
                        cur->unk94 = D_80080A4C[kind].unk4;
                        cur->unk9C = D_80080A4C[kind].unk6;
                        cur->unk86 = D_80080A4C[kind].unk8;
                    }
                    D_800A3564[D_800A301C].unkA6 = 0;
                    quad->unk12 = 0x300;
                    quad->unk36 = variant >> 6;
                    quad->unk10 = D_8008055C[(variant >> 4) & 3][shade] * 44;
                    if (alt) {
                        quad->p[3].vx = quad->p[0].vx = x + D_800804BC[kind].x0;
                        quad->p[3].vz = quad->p[0].vz = z + D_800804BC[kind].z0;
                        quad->p[2].vx = quad->p[1].vx = x + D_800804BC[kind].x1;
                        h = z + D_800804BC[kind].z1;
                    } else {
                        quad->p[3].vx = quad->p[0].vx = x + D_8008041C[kind].x0;
                        quad->p[3].vz = quad->p[0].vz = z + D_8008041C[kind].z0;
                        quad->p[2].vx = quad->p[1].vx = x + D_8008041C[kind].x1;
                        h = z + D_8008041C[kind].z1;
                    }
                    quad->p[2].vz = quad->p[1].vz = h;
                    cur = &D_800A3564[D_800A301C];
                    quad->p[1].vy = quad->p[0].vy = cur->unk2;
                    quad->v[0] = &quad->p[0];
                    quad->v[1] = &quad->p[1];
                    quad->v[2] = &quad->p[2];
                    quad->v[3] = &quad->p[3];
                    quad->unk34 = 0;
                    h = D_80080574[variant & 0xF] + D_80080A18[D_800A307C];
                    quad->p[3].vy = quad->p[2].vy = h;
                    cur->unkA6 = 0;
                    next = alt ? D_800804BC[kind].next : D_8008041C[kind].next;
                    if (next != 0) {
                        quad->unk34 = -1;
                        cur = &D_800A3564[D_800A301C];
                        code = next | (cur->unk28 & 0xF0FF);
                        cur[1].unk28 = code;
                        kind = (s16)code >> 8;
                        done = 0;
                        cur = &D_800A3564[D_800A301C];
                        alt = 0;
                        cur[1].unk2A = -1;
                        D_800A301C++;
                        D_800A3074++;
                        cur[1].unk0 = cur->unk0;
                        cur[1].unk2 = cur->unk2;
                        cur[1].unk4 = cur->unk4;
                        cur[1].unk24 = cur->unk24;
                        cur[1].unk26 = cur->unk26;
                    } else {
                        done = 1;
                    }
                } while (!done);
            } else {
                D_8008008C[type](&D_800A3564[D_800A301C], type, variant);
            }
            left--;
        } while (left != 0 && ++D_800A301C < D_800A3074);
    }
    vals->script = script;
    vals->index = D_800A301C + 1;
    if (D_800A301C >= D_800A3074) {
        D_800A317C->func = func_8003F9F8;
    }
}
#endif

typedef struct {
    s16 step;
    s16 unk2;
    u8 pad4[0x20];
    void *unk24;
    u16 *unk28;
} Unk8003F9F8;

extern void func_80040010(void *file);
extern s32 SpuIsTransferCompleted(s32 flag);
extern s16 D_801D72F0[];
extern void func_8003EAE0(void *file);
extern s32 *D_800A32B4;
extern s32 D_800A2FDC;
extern void func_800418DC(void *file);
extern s16 D_800A3074;
extern void func_8003F0E4(void);

void func_8003F9F8(void) {
    Unk8003F9F8 *d = (Unk8003F9F8 *)D_800A317C->vals;
    s16 i;

    switch (d->step) {
    case 0:
        func_80040010(D_800A33E4);
        break;
    case 1:
        D_800A339C = func_800504F0(0x28, func_8003E414(D_800A33E4, 4));
        break;
    case 2:
        if (SpuIsTransferCompleted(0) == 0) {
            return;
        }
        for (i = 0; i < 32; i++) {
            D_801D72F0[i] = 0;
        }
        d->unk2 = 0;
        d->unk24 = func_8003E414(D_800A33E4, 3);
        D_800A317C->func = func_8003E970;
        break;
    case 3:
        func_8003E77C(D_800A33E4, D_800A307C + 0x6E);
        D_800A34A4 = func_8003F9F8;
        D_800A317C->func = func_8003E4E8;
        break;
    case 4:
        func_8003EA9C(D_800A33E4);
        break;
    case 5:
        func_8003EAE0(D_800A33E4);
        break;
    case 6:
        func_8003EEA8(D_800A33E4);
        break;
    case 7:
        D_800A32B4 = func_8003E414(D_800A33E4, 6);
        D_800A2FDC = (s32)func_8003E414(D_800A33E4, 7);
        func_800418DC(D_800A33E4);
        break;
    case 8:
        func_8003EF64(D_800A33E4);
        break;
    case 9:
        d->unk2 = 0;
        d->unk28 = func_8003E414(D_800A33E4, 8);
        D_800A3074 = *d->unk28;
        if (D_800A3074 != 0) {
            D_800A301C = 0;
            d->unk28 += 2;
            D_800A317C->func = func_8003F0E4;
        }
        break;
    case 10:
        D_800A31B4 = func_8003E414(D_800A33E4, 5);
        D_800A33E4 = func_8003E414(D_800A33E4, 8);
        *(s32 *)((struct Task *)D_801F7D24)->vals = 0;
        D_800A2FEC = -1;
        D_800A303C = 0;
        D_800A2F54 = 6;
        func_80021554();
        break;
    }
    d->step++;
}

extern void LoadTPage(void *pix, s32 tp, s32 abr, s16 x, s32 y, s32 w, s32 h);

void func_8003FCC8(void) {
    s16 i;
    s16 x;
    s32 y;
    u8 *pix;

    pix = func_8003E414(D_800A33E4, 3);
    x = 0x280;
    i = 0;
    y = 0x100;
    for (; i < 3; i++) {
        LoadTPage(pix, 0, 0, x, y, 0x100, 0x100);
        pix += 0x8000;
        x -= 0x40;
    }
}

typedef struct {
    u8 u0, v0;
    u16 clut;
    u8 u1, v1;
    u16 tpage;
    u8 u2, v2;
    u16 padA;
    u8 u3, v3;
    u16 padE;
    u8 u4, v4;
    u16 tpage2;
    u8 u5, v5;
    u16 tpage1;
    u16 clut2;
    u16 pad1A;
    u16 cluts[8];
} Unk8003FD70_Tex;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    Unk8003FD70_Tex *unk14;
    u16 *unk18;
    u16 *unk1C;
    u8 *unk20;
} Unk8003FD70;

extern u16 GetClut(s32 x, s32 y);
extern u16 GetTPage(s32 tp, s32 abr, s32 x, s32 y);

void func_8003FD70(void) {
    Unk8003FD70 *d = (Unk8003FD70 *)D_800A317C->vals;
    Unk8003FD70_Tex *e;
    u8 u, v;
    s16 i, j, k;
    s16 idx;

    e = d->unk14;
    v = 0;
    if (d->unk2 >= 3) {
        LoadTPage(d->unk20, 0, 0, d->unk8, d->unkA, 0x100, 0x100);
        d->unk20 += 0x8000;
    }
    u = 0;
    for (i = 0; i < 64; i++) {
        e->u5 = u;
        e->u4 = u;
        e->u0 = u;
        e->v5 = v;
        e->v4 = v;
        e->v0 = v;
        e->u1 = u + 0x1F;
        e->v1 = v;
        e->u2 = u;
        e->v2 = v + 0x1F;
        e->u3 = u + 0x1F;
        e->v3 = v + 0x1F;
        u += 0x20;
        if (u == 0) {
            v += 0x20;
        }
        idx = d->unk18[d->unk6];
        d->unkC = (idx & 1) * 160 + 0x2C0;
        d->unkE = (idx >> 1) + 0x100;
        e->clut = GetClut(d->unkC, d->unkE);
        e->clut2 = GetClut(d->unkC + 16, d->unkE);
        e->tpage = GetTPage(0, 0, d->unk8, d->unkA);
        e->tpage2 = GetTPage(0, 2, d->unk8, d->unkA);
        e->tpage1 = GetTPage(0, 1, d->unk8, d->unkA);
        e->u4 = e->u5 = e->u1;
        e->v4 = e->v5 = e->v1;
        for (j = 0, k = 0x20; k < 0xA0; k += 0x10) {
            e->cluts[j++] = GetClut(d->unkC + k, d->unkE);
        }
        e++;
        d->unk6++;
    }
    d->unk8 -= 0x40;
    if (d->unk8 < 0) {
        d->unk8 = 0x3C0;
        d->unkA = 0;
    }
    d->unk14 = e;
    d->unk2++;
    if (d->unk2 >= d->unk10) {
        D_800A317C->func = func_8003F9F8;
    }
}

typedef struct {
    u8 pad0[0xA];
    u16 unkA;
} Unk80040010_Hdr;

typedef struct {
    s16 pad0;
    s16 unk2;
    s16 pad4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    void *unk14;
    Unk80040010_Hdr *hdr;
    u16 *map;
    void *unk20;
} Unk80040010;

extern s16 D_800C38C8[];
extern void func_80040160(void);

void func_80040010(void *file) {
    Unk80040010 *data = (Unk80040010 *)D_800A317C->vals;
    s16 i;
    s16 j;

    data->map = func_8003E414(file, 0);
    data->hdr = func_8003E414(file, 1);
    data->unk12 = func_8003E42C(file, 0) >> 5;
    data->unk10 = func_8003E42C(file, 1) >> 7;
    data->unk20 = func_8003E414(file, 2);
    data->unk8 = 0x280;
    data->unkA = 0x100;
    data->unkC = 0x2C0;
    data->unkE = 0x100;
    data->unk2 = 0;
    data->unk6 = 0;
    data->unk14 = D_800A3154;
    D_800A317C->func = func_80040160;
    j = data->hdr->unkA << 4;
    for (i = 0; i < 16; i++) {
        if (data->map[j++] == 0xFFFF) {
            D_800C38C8[i] = 0x7000;
        } else {
            D_800C38C8[i] = 0;
        }
    }
}

void func_80040160(void) {
    Unk8003FD70 *d = (Unk8003FD70 *)D_800A317C->vals;
    RECT rect;
    s16 levels[8] = {0xC00, 0x900, 0x600, 0, -0x200, -0x400, -0x600, -0x800};
    s16 n, i, j;

    DrawSync(0);
    rect.w = 16;
    rect.h = 1;
    rect.y = d->unkE;
    n = 0;
    do {
        func_80023270(d->unk1C, 0, 0x20, 0x20, 0x20, 0);
        rect.x = d->unkC;
        d->unkC += 16;
        LoadImage(&rect, (u32 *)D_801FC0D8);
        func_80023400(d->unk1C);
        rect.x = d->unkC;
        d->unkC += 16;
        LoadImage(&rect, (u32 *)D_801FC0D8);
        j = 0;
        for (i = 0; i < 8; i++) {
            if (levels[j] < 0) {
                func_80023270(d->unk1C, -levels[j], 0xFF, 0xFF, 0xFF, 0);
            } else {
                func_80023270(d->unk1C, levels[j], 0x20, 0x20, 0x20, 0);
            }
            rect.x = d->unkC;
            d->unkC += 16;
            LoadImage(&rect, (u32 *)D_801FC0D8);
            j++;
        }
        if (d->unkC >= 0x400) {
            d->unkC = 0x2C0;
            rect.y = ++d->unkE;
        }
        d->unk1C += 16;
        if (++d->unk2 == d->unk12) {
            break;
        }
    } while (++n < 20);
    if (d->unk2 >= d->unk12) {
        d->unk2 = 0;
        SetFarColor(0x60, 0x60, 0x60);
        D_800A317C->func = func_8003FD70;
    }
}

typedef struct {
    SVECTOR pos;
    SVECTOR rot;
    SVECTOR unk10;
    VECTOR scale;
    s16 unk28;
    s16 unk2A;
    s16 unk2C;
    s16 unk2E;
    s16 unk30;
    s16 unk32;
    s16 unk34;
    s16 unk36;
} Unk800403C8;

extern Unk8007C268 D_8007C268[];
extern u16 D_80080B8C[];
extern void func_80040620();

void func_800403C8(void) {
    Unk800403C8 *d = (Unk800403C8 *)func_80021264(func_80040620, 2, 0x38)->data;

    d->pos.vx = 0;
    d->pos.vy = 0x56;
    d->pos.vz = 0;
    d->rot.vx = 0;
    d->rot.vy = 0;
    d->rot.vz = 0;
    d->unk10.vx = 0;
    d->unk10.vy = 0;
    d->unk10.vz = 0;
    d->scale.vx = 0x2000;
    d->scale.vy = 0x2000;
    d->scale.vz = 0x2000;
    d->unk30 = 0;
    d->unk32 = 0;
    d->unk34 = 0;
    if (D_800A307C == 0) {
        d->unk28 = 10;
    } else {
        d->unk28 = D_8007C268[D_800A307C - 1].unk0;
    }
    if (D_800A2F14 != 0) {
        d->unk2A = 21;
    } else {
        d->unk2A = D_8007C268[D_800A307C].unk0;
    }
    d->unk2C = 10;
    d->unk2E = 0;
    D_800A3194.vx = 0x800;
    D_800A3194.vy = 0x137C - D_80080B8C[d->unk2A] * 2;
    if (d->unk2A >= 10) {
        D_800A3194.vy = D_80080B8C[d->unk2A] * 2 - 0x800;
    } else {
        D_800A3194.vy = D_80080B8C[d->unk2A] * 2 + 0x800;
    }
    D_800A3194.vz = 0;
    D_800A34B4.vx = 0;
    D_800A34B4.vy = D_80080B8C[d->unk2A] * 2;
    D_800A34B4.vz = 0;
    func_80028E14((Unk8002A35C *)&D_800A34B4, (Unk8002A35C *)&D_800A3194, (Unk8002A35C *)&D_800A3544);
    D_800A3194.vx = 0;
    D_800A3194.vz = -7000;
    D_800A2A20 = 0x1800;
    d->unk36 = D_800A3544.vx;
    D_800A2FC4.vx = 0;
    D_800A2FC4.vy = 0;
    D_800A2FC4.vz = 0;
    D_800A2FC4.vy = 0;
    D_800A2FC4.vz = 0;
    func_80021BE4();
    D_800A2FC4.vy = -D_800A2FC4.vy;
    D_800A2FC4.vz = -D_800A2FC4.vz;
}

// NON_MATCHING: register allocation, scheduling and branch layout
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1", func_80040620);
#else
typedef struct {
    SVECTOR pos;
    SVECTOR rot;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    u8 pad16[2];
    VECTOR scale;
    s16 floor;
    s16 target;
    s16 timer;
    s16 unk2E;
    s16 state;
    s16 unk32;
    s16 unk34;
    s16 unk36;
} Unk80040620;

extern void (*D_80080C38[])(u8 *item, u8 c);
extern void (*D_80080BB8[])(u8 *item, u8 c);

void func_80040620(void) {
    Unk80040620 *obj = (Unk80040620 *)D_800A317C->vals;
    u8 *item = D_800A3304 + 8;
    u32 *mode;
    u32 *ot;
    u8 flags;
    u8 t;
    u8 c;

    if (D_800A3194.vz > -0x800) {
        obj->unk32 = func_800437C8(obj->unk32, 2, 1);
        D_800A3194.vx = D_800A3194.vz + 0x800;
    } else {
        obj->unk32 = func_800437C8(obj->unk32, 0x40, 2);
    }
    D_800A3194.vz += obj->unk32;
    if (D_800A3194.vz >= 0) {
        D_800A3194.vz = 0;
    }
    switch (obj->state) {
    case 0:
        if (D_800A3194.vz >= -0xBFF) {
            obj->state++;
        }
        break;
    case 1:
        obj->unk12 = func_800437C8(obj->unk12, 0x10, 2);
        obj->unk14 = func_800437C8(obj->unk14, 8, 1);
        D_800A2FC4.vy += obj->unk12;
        D_800A2FC4.vz += obj->unk14;
        if (D_800A2FC4.vz > 0x200) {
            D_800A2FC4.vz = 0x200;
        }
        if (D_800A2FC4.vy >= 0x378) {
            obj->state++;
        }
        break;
    case 2:
        obj->unk10 += obj->unk34;
        D_800A2FC4.vx = func_800296F8(0, obj->unk36, obj->unk10);
        obj->unk34 = func_800437C8(obj->unk34, obj->unk10 < 0xC20 ? 0x40 : 0, 2);
        if (obj->unk10 >= 0x1000) {
            obj->unk10 = 0x1000;
        }
        obj->unk14 = func_800437C8(obj->unk14, -8, 1);
        D_800A2FC4.vz += obj->unk14;
        if (D_800A2FC4.vz < 0) {
            D_800A2FC4.vz = 0;
        }
        obj->unk12 = func_800437C8(obj->unk12, 1, 1);
        D_800A2FC4.vy += obj->unk12;
        if (D_800A2FC4.vy >= 0x400) {
            obj->state++;
        }
        break;
    case 3:
        obj->unk14 = func_800437C8(obj->unk14, -8, 1);
        D_800A2FC4.vz += obj->unk14;
        if (D_800A2FC4.vz < 0) {
            D_800A2FC4.vz = 0;
        }
        obj->rot.vy += obj->unk12;
        obj->unk12 = func_800437C8(obj->unk12, 0x10, 1);
        obj->unk10 += obj->unk34;
        D_800A2FC4.vx = func_800296F8(0, obj->unk36, obj->unk10);
        obj->unk34 = func_800437C8(obj->unk34, obj->unk10 < 0xC20 ? 0x40 : 0, 2);
        if (obj->unk10 >= 0x1000) {
            obj->state++;
        }
        break;
    case 4:
        obj->rot.vy += obj->unk12;
        obj->unk12 = func_800437C8(obj->unk12, 0x10, 1);
        break;
    }
    D_800A2FC4.vy = -D_800A2FC4.vy;
    D_800A2FC4.vz = -D_800A2FC4.vz;
    func_80021BE4();
    D_800A2FC4.vy = -D_800A2FC4.vy;
    D_800A2FC4.vz = -D_800A2FC4.vz;
    PushMatrix();
    LoadAverageShort12(&obj->pos, &D_800A3194, 0x1000, -0x1000, &D_800A349C);
    ApplyMatrix(&D_801C0B64, &D_800A349C, &D_801C1EC4);
    RotMatrix(&obj->rot, &D_801FB868);
    ScaleMatrix(&D_801FB868, &obj->scale);
    MulMatrix2(&D_801C0B64, &D_801FB868);
    SetRotMatrix(&D_801FB868);
    func_80070C9C(&D_801FB868, &D_801C1EC4);
    SetTransMatrix(&D_801FB868);
    mode = D_800A3374;
    SetDrawMode(mode, 1, 1, GetTPage(0, 1, 0, 0), 0);
    ot = D_800A32E4 + 0x9FE;
    if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
        AddPrim(ot, mode);
    }
    D_800A3374 = mode + 3;
    do {
        t = *(u16 *)(item + 0x10) / 44U;
        if (t == obj->floor) {
            c = 0x40;
            if (t == obj->target && (obj->unk2E & 8)) {
                c = 0x80;
            }
            D_80080C38[item[0x12] & 0x1F](item, c);
        } else {
            D_80080BB8[item[0x12] & 0x1F](item, t * 2);
        }
        flags = item[0x12];
        item += 0x14;
    } while (!(flags & 0x80));
    PopMatrix();
    if (obj->timer != 0) {
        obj->timer--;
    }
    if (obj->timer == 0) {
        obj->timer = 10;
        if (obj->floor != obj->target) {
            if (obj->floor < obj->target) {
                obj->floor++;
            } else {
                obj->floor--;
            }
        }
    }
    if (obj->floor == obj->target) {
        obj->unk2E++;
    }
}
#endif

#ifndef NON_MATCHING
INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", jtbl_8007ACA0);
#endif

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
    s32 xy1;
    s32 xy2;
} POLY_F3;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
    s32 xy1;
    s32 xy2;
    s32 xy3;
} POLY_F4;

extern s32 func_800711AC(s32 sxy0, s32 sxy1, s32 sxy2);

void func_80040C68(SVECTOR **v, s16 shade) {
    POLY_F4 *prim = D_800A3374;
    u32 *ot;

    D_800A326C = RotTransPers4(v[3], v[2], v[1], v[0], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &D_800A2EFC, &D_800A3394);
    D_800A326C = func_800293A4();
    if (D_800A326C >= 8) {
        if (func_800711AC(prim->xy0, prim->xy1, prim->xy3) <= 0) {
            shade >>= 1;
        }
        prim->r0 = shade;
        prim->g0 = shade;
        prim->b0 = shade;
        setlen(prim, 5);
        setcode(prim, 0x2A);
        ot = D_800A32E4 + D_800A326C;
        if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
            AddPrim(ot, prim);
        }
        prim++;
        D_800A3374 = prim;
    }
}

void func_80040D98(SVECTOR **v, u8 shade) {
    POLY_F3 *prim = D_800A3374;
    u32 *ot;

    if (RotNclip3(v[2], v[1], v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800A2EFC, &D_800A326C, &D_800A3394) > 0) {
        D_800A326C = func_800292FC();
        if (D_800A326C >= 8) {
            prim->r0 = shade;
            prim->g0 = shade;
            prim->b0 = shade;
            setlen(prim, 4);
            setcode(prim, 0x20);
            ot = D_800A32E4 + D_800A326C;
            if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                AddPrim(ot, prim);
            }
            prim++;
            D_800A3374 = prim;
        }
    }
}

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
    s32 xy1;
    s32 xy2;
    s32 xy3;
    u32 pad;
} LINE_F4;

void func_80040E94(SVECTOR **v, s16 shade) {
    LINE_F4 *prim = D_800A3374;
    u32 *ot;

    D_800A326C = RotTransPers4(v[3], v[2], v[1], v[0], &prim->xy0, &prim->xy1, &prim->xy2, &prim->xy3, &D_800A2EFC, &D_800A3394);
    D_800A326C = func_800293A4();
    if (D_800A326C >= 8) {
        if (func_800711AC(prim->xy0, prim->xy1, prim->xy2) > 0) {
            prim->r0 = 0;
            prim->g0 = 0x40 - shade;
            prim->b0 = shade;
        } else {
            prim->r0 = 0;
            prim->g0 = 0x20 - (shade >> 1);
            prim->b0 = shade >> 1;
        }
        setcode(prim, 0x4C);
        setlen(prim, 6);
        setSemiTrans(prim, 1);
        prim->pad = 0x55555555;
        ot = D_800A32E4 + D_800A326C;
        if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
            AddPrim(ot, prim);
        }
        prim++;
        D_800A3374 = prim;
    }
}

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
    s32 xy1;
    s32 xy2;
    u32 pad;
} LINE_F3;

void func_80040FF4(SVECTOR **v, u8 shade) {
    LINE_F3 *prim = D_800A3374;
    u32 *ot;

    if (RotNclip3(v[2], v[1], v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800A2EFC, &D_800A326C, &D_800A3394) > 0) {
        D_800A326C = func_800292FC();
        if (D_800A326C >= 8) {
            s16 c = shade;
            prim->r0 = 0;
            prim->g0 = ~c;
            prim->b0 = c;
            setlen(prim, 5);
            setcode(prim, 0x48);
            prim->pad = 0x55555555;
            ot = D_800A32E4 + D_800A326C;
            if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                AddPrim(ot, prim);
            }
            prim++;
            D_800A3374 = prim;
        }
    }
}

typedef struct {
    char pad0[0x12];
    s16 unk12;
    char pad14[0x80];
    Unk80041178 sub;
} Unk80041104;

void func_80041104(Unk80041104 *p) {
    Unk80041178List *list = D_801F7D28->list;

    list->entries[list->count].id = D_800A317C->id;
    list->entries[list->count].obj = &p->sub;
    list->count++;
    p->sub.unk10 = 0;
    p->sub.unk12 = 0;
    p->sub.unk14 = 0;
    p->sub.unk2C = 0;
    p->sub.unk2E = 0;
    p->sub.unkA = -p->unk12;
}

void func_80041178(Unk80041178 *o) {
    Unk80041178List *list = D_801F7D28->list;

    list->entries[list->count].id = D_800A317C->id;
    list->entries[list->count].obj = o;
    list->count++;
    o->unk2A = 0;
    o->unk10 = 0;
    o->unk12 = 0;
    o->unk14 = 0;
    o->unk2C = 0;
    o->unkA = 0;
}

void func_8004121C(void);

void func_800411E4(void) {
    void *task = func_80021264(func_8004121C, 1, 0x144);
    Unk80041178List *list;

    D_801F7D28 = task;
    list = *(Unk80041178List **)((u8 *)task + 0x1C);
    list->count = 0;
}

// NON_MATCHING: registers throughout and the list->count reload for the outer loop, about 67 lines
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1", func_8004121C);
#else
void func_8004121C(void) {
    Unk80041178List *list = (Unk80041178List *)D_800A317C->vals;
    Unk80041178 *a;
    Unk80041178 *b;
    u32 dist;
    u32 ra;
    u32 rb;
    u32 d;
    s16 dx;
    u32 dz;
    s16 c;
    s16 i;
    s32 j;
    s16 ay;
    s16 atop;
    s32 ang;
    s16 t;

    if (list->count >= 2) {
        for (i = 0; i < list->count - 1; i++) {
            a = list->entries[i].obj;
            ay = a->y;
            atop = ay + a->unk1C;
            j = i + 1;
            goto check;
        loop:
            {
                b = list->entries[j].obj;
                if (atop < b->y) {
                    goto next;
                }
                dist = func_8002A35C((Unk8002A35C *)a, (Unk8002A35C *)b);
                if (dist > 800) {
                    goto next;
                }
                ang = func_80028B04((Unk8002A35C *)a, (Unk8002A35C *)b);
                t = ang + a->unkA;
                c = D_800854C0[t & 0x7FF];
                ra = c != 0 ? ((u32)a->unk18 << 12) / c : 0x200;
                c = D_800854C0[(t + 0x400) & 0x7FF];
                rb = c != 0 ? ((u32)a->unk20 << 12) / c : 0x200;
                if (rb < ra) {
                    ra = rb;
                    a->unk2E = ((t + 0x400) & 0x7FF) - 0x400;
                } else {
                    a->unk2E = (t & 0x7FF) - 0x400;
                }
                t = ang + b->unkA;
                c = D_800854C0[t & 0x7FF];
                rb = c != 0 ? ((u32)b->unk18 << 12) / c : 0x200;
                c = D_800854C0[(t + 0x400) & 0x7FF];
                d = c != 0 ? ((u32)b->unk20 << 12) / c : 0x200;
                if (d < rb) {
                    rb = d;
                    b->unk2E = ((t + 0x400) & 0x7FF) - 0x400;
                } else {
                    b->unk2E = (t & 0x7FF) - 0x400;
                }
                rb += ra;
                if (dist >= rb) {
                    goto next;
                }
                if (ay >= b->y + b->unk1C) {
                    if (a->unk32 < b->y + b->unk1C) {
                        a->unk32 = b->y + b->unk1C;
                    }
                } else {
                    d = (rb - dist) >> 1;
                    dx = (D_800854C0[ang & 0xFFF] * d) >> 12;
                    dz = (D_800854C0[(ang + 0x400) & 0xFFF] * d) >> 12;
                    a->unk2C++;
                    a->unkA += a->unk2E;
                    a->unk10 -= dx;
                    a->unk14 += dz;
                    b->unk10 += dx;
                    b->unk14 -= dz;
                    b->unk2C++;
                    b->unkA += b->unk2E;
                }
            }
        next:
            j++;
        check:
            if (j < list->count) {
                goto loop;
            }
        }
    }
    list->count = 0;
}
#endif

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 r1, g1, b1, p1;
    s16 x1, y1;
} LINE_G2;

extern void SetLineG2(LINE_G2 *p);

void func_8004161C(SVECTOR *a, SVECTOR *b, s16 color) {
    LINE_G2 *line = D_800A3374;
    SVECTOR d;
    s16 dx;
    s16 dz;
    u32 *ot;

    dx = a->vx - D_800A3194.vx;
    dz = a->vz - D_800A3194.vz;
    if ((dx < 0 ? -dx : dx) > 0x3000 || (dz < 0 ? -dz : dz) > 0x3000) {
        return;
    }
    PushMatrix();
    D_800A349C.vx = a->vx - D_800A3194.vx;
    D_800A349C.vy = a->vy - D_800A3194.vy;
    D_800A349C.vz = a->vz - D_800A3194.vz;
    ApplyMatrix(&D_801C0B64, &D_800A349C, &D_801C1EC4);
    SetRotMatrix(&D_801C0B64);
    func_80070C9C(&D_801FB868, &D_801C1EC4);
    SetTransMatrix(&D_801FB868);
    RotTransPers((SVECTOR *)&D_800A2A10, (s32 *)&line->x0, &D_800A2EFC, &D_800A3394);
    d.vx = b->vx - a->vx;
    d.vy = b->vy - a->vy;
    d.vz = b->vz - a->vz;
    RotTransPers(&d, (s32 *)&line->x1, &D_800A2EFC, &D_800A3394);
    PopMatrix();
    SetLineG2(line);
    switch (color) {
    case 0:
        line->r0 = 0xFF;
        line->g0 = 0xFF;
        line->b0 = 0xFF;
        break;
    case 1:
        line->r0 = 0xFF;
        line->g0 = 0;
        line->b0 = 0;
        break;
    case 2:
        line->r0 = 0;
        line->g0 = 0xFF;
        line->b0 = 0;
        break;
    case 3:
        line->r0 = 0;
        line->g0 = 0;
        line->b0 = 0xFF;
        break;
    case 4:
        line->r0 = 0xFF;
        line->g0 = 0xFF;
        line->b0 = 0;
        break;
    case 5:
        line->r0 = 0;
        line->g0 = 0xFF;
        line->b0 = 0xFF;
        break;
    default:
        line->r0 = 0xFF;
        line->g0 = 0;
        line->b0 = 0xFF;
        break;
    }
    line->r1 = 0x40;
    line->g1 = 0x40;
    line->b1 = 0x40;
    ot = D_800A32E4 + 12;
    if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
        AddPrim(ot, line++);
    }
    D_800A3374 = line;
}


extern Unk800418DC *D_800A300C;
extern s16 D_800A32FC;
extern u16 D_80080A18[];
extern s32 *D_800A32B4;
extern s32 D_800A2FDC;

void func_800418DC(void *file) {
    s16 corners[8][2] = {
        { 64, 64 }, { -64, 64 }, { -64, -64 }, { 64, -64 },
        { 128, 128 }, { -128, 128 }, { -128, -128 }, { 128, -128 },
    };
    u8 *hdr;
    s16 dx, dy, dz;
    u32 i;

    hdr = func_8003E414(file, 2);
    D_800A300C = (Unk800418DC *)(hdr + 0x28);
    D_800A32FC = ((s16 *)hdr)[2];
    switch (D_800A307C) {
    case 6:
    case 17:
    case 23:
        dx = 0;
        dy = 0x600;
        dz = 0;
        break;
    case 4:
    case 10:
    case 14:
    case 20:
        dx = 0;
        dy = 0;
        dz = 0x200;
        break;
    default:
        dx = 0;
        dy = 0;
        dz = 0;
        break;
    }
    dy += D_80080A18[D_800A307C];
    for (i = 0; i < D_800A32FC; i++) {
        D_800A300C[i].x += dx;
        D_800A300C[i].y += dy;
        D_800A300C[i].z += dz;
    }
    for (i = 0; i < 0x400; i++) {
        D_800A32B4[i] += D_800A2FDC;
    }
}

void func_80041AB4(void) {
    s16 n = 0;
    char nl[2] = "\r\n";
    char pad[0x98];
    s16 *list;
    s16 gx, gz, k;
    s32 half = 0x200;
    s32 zr = 0x400;
    s32 xr = 0x400;
    Unk800418DC *e;
    s32 cx, cz, dx, dz;
    s32 ox, oz;

    list = (s16 *)D_800A2FDC;
    for (gz = 0; gz < 32; gz++) {
        for (gx = 0; gx < 32; gx++) {
            cz = (gz << 10) + half;
            cx = (gx << 10) + half;
            cx -= D_800A79F0.x << 9;
            cz -= D_800A79F0.z << 9;
            D_800A32B4[n++] = (s32)list;
            for (k = 0; k < D_800A32FC; k++) {
                e = &D_800A300C[k];
                dx = cx - e->x;
                dz = cz - e->z;
                ox = xr + e->w - ABS(dx);
                oz = zr + e->d - ABS(dz);
                if (ox > 0 && oz > 0) {
                    *list++ = k;
                }
            }
            *list++ = -1;
        }
    }
}

// NON_MATCHING: registers and spill slots; the axis-aligned overlap negates a copy of dx/dz in the original (135 lines)
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1", func_80041C48);
#else
extern Grid D_800A79F0;

void func_80041C48(Unk800436E4_Probe *probe) {
    s32 len[4];
    s32 dist[4];
    Unk800385F4_Pt pt[4];
    Unk800385F4_Pt push[4];
    Unk800385F4_Pt *p;
    Unk800385F4_Pt *q;
    Unk800418DC *b;
    s16 *list;
    s32 gx, gz;
    s32 dx, dz;
    s32 ox, oz;
    s32 a, c;
    s32 cw, sd, cd, sw;
    s32 ex, ez;
    s32 t;
    s32 px, pz;
    u32 cell;
    s16 top, bot, h;
    s16 best;
    s16 bi;
    s16 inside;
    s16 id;
    s16 k;

    if (abs(probe->x) >= 0x4000 || abs(probe->z) >= 0x4000) {
        return;
    }
    gx = probe->x + (D_800A79F0.x << 9);
    gz = probe->z + (D_800A79F0.z << 9);
    cell = gx / 1024 + (gz / 1024) * 32;
    if (cell >= 0x400) {
        return;
    }
    list = (s16 *)D_800A32B4[cell];
    bot = probe->y;
    top = probe->y + probe->unk1C;
    for (id = *list++; id != -1; id = *list++) {
        b = &D_800A300C[id];
        if (top < b->y) {
            continue;
        }
        h = b->y + b->h;
        if (b->angle == 0) {
            dx = probe->x - b->x;
            dz = probe->z - b->z;
            ox = probe->unk18 + b->w - abs(dx);
            oz = probe->unk20 + b->d - abs(dz);
            if (ox <= 0 || oz <= 0) {
                continue;
            }
            if (bot >= h) {
                if (probe->floor < h) {
                    probe->floor = h;
                }
                continue;
            }
            if (h - bot < 0x80) {
                if (probe->floor < h) {
                    probe->floor = h;
                }
                probe->unk12 = h - bot;
                continue;
            }
            if (oz < ox) {
                if (b->z >= probe->z) {
                    oz = -oz;
                }
                probe->unk14 += oz;
                probe->z += oz;
            } else {
                if (b->x >= probe->x) {
                    ox = -ox;
                }
                probe->unk10 += ox;
                probe->x += ox;
            }
            if (bot < b->y && top < h) {
                probe->unk12 = b->y - top;
            }
            probe->hit++;
            b->unk2C++;
        } else {
            a = D_800854C0[(b->angle + 0x400) & 0xFFF];
            c = D_800854C0[(b->angle + 0x800) & 0xFFF];
            cw = a * (b->w + 0xA0);
            sd = c * (b->d + 0xA0);
            cd = a * (b->d + 0xA0);
            sw = c * (b->w + 0xA0);
            ox = (cw + sd) >> 12;
            oz = (sw - cd) >> 12;
            pt[0].x = b->x - ox;
            pt[0].z = b->z - oz;
            pt[2].x = b->x + ox;
            pt[2].z = b->z + oz;
            ox = (cw - sd) >> 12;
            oz = (sw + cd) >> 12;
            pt[1].x = b->x - ox;
            pt[1].z = b->z - oz;
            pt[3].x = b->x + ox;
            pt[3].z = b->z + oz;
            bi = 0;
            best = 0x7FFF;
            inside = -1;
            px = probe->x;
            pz = probe->z;
            for (k = 0; k < 4; k++) {
                if ((pt[k].z - pz) * (pt[(k + 1) % 4].x - pt[k].x) >= (pt[k].x - px) * (pt[(k + 1) % 4].z - pt[k].z)) {
                    inside = 0;
                    break;
                }
                ex = abs(pt[k].x - pt[(k + 1) % 4].x);
                ez = abs(pt[k].z - pt[(k + 1) % 4].z);
                len[k] = (ex * ex + ez * ez) >> 9;
                t = ((pt[k].z - probe->z) * (pt[k].z - pt[(k + 1) % 4].z) - (pt[k].x - probe->x) * (pt[(k + 1) % 4].x - pt[k].x)) >> 9;
                push[k].x = t * (pt[(k + 1) % 4].x - pt[k].x) / len[k] + pt[k].x - probe->x;
                push[k].z = t * (pt[(k + 1) % 4].z - pt[k].z) / len[k] + pt[k].z - probe->z;
                dist[k] = SquareRoot0(push[k].x * push[k].x + push[k].z * push[k].z);
                if (dist[k] < best) {
                    best = dist[k];
                    bi = k;
                }
            }
            if (!inside) {
                continue;
            }
            if (bot >= h) {
                if (probe->floor < h) {
                    probe->floor = h;
                }
                continue;
            }
            if (h - bot < 0x80) {
                if (probe->floor < h) {
                    probe->floor = h;
                }
                probe->unk12 = h - bot;
                continue;
            }
            probe->x += push[bi].x;
            probe->z += push[bi].z;
            probe->unk10 += push[bi].x;
            probe->unk14 += push[bi].z;
            if (push[bi].x < 0) {
                probe->x--;
                probe->unk10--;
            } else {
                probe->x++;
                probe->unk10++;
            }
            if (push[bi].z < 0) {
                probe->z--;
                probe->unk14--;
            } else {
                probe->z++;
                probe->unk14++;
            }
            probe->hit++;
            if (bot < b->y && top < h) {
                probe->unk12 = b->y - top;
            }
        }
    }
}
#endif

extern short D_800A2F3C;
extern Obj *D_800A5E90[];

void func_80042538(Obj *o) {
    D_800A5E90[D_800A2F3C] = o;
    o->f2C = 0;
    o->f2A = 0;
    D_800A2F3C++;
}

// NON_MATCHING: registers and spill slots; the axis-aligned overlap negates a copy of dx/dz in the original (97 lines)
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1", func_80042570);
#else
extern s32 func_8002A3C4();

void func_80042570(Unk800436E4_Probe *probe) {
    s32 len[4];
    s32 dist[4];
    Unk800385F4_Pt pt[4];
    Unk800385F4_Pt push[4];
    Unk800385F4_Pt *p;
    Unk800385F4_Pt *q;
    Unk800418DC *b;
    s32 range;
    s32 dx, dz;
    s32 ox, oz;
    s32 a, c;
    s32 cw, sd, cd, sw;
    s32 ex, ez;
    s32 t;
    s32 px, pz;
    s16 top, bot;
    s16 best;
    s16 bi;
    s16 inside;
    s16 i;
    s16 k;

    switch (D_800A307C) {
    case 0:
        range = 0x800;
        break;
    case 3:
    case 8:
    case 13:
    case 18:
    case 22:
        range = 9999;
        break;
    default:
        range = 0x500;
        break;
    }
    if (D_800A2F3C == 0) {
        return;
    }
    if (abs(probe->x) >= 0x4000 || abs(probe->z) >= 0x4000) {
        return;
    }
    top = probe->y + probe->unk1C;
    bot = probe->y;
    for (i = 0; i < D_800A2F3C; i++) {
        b = (Unk800418DC *)D_800A5E90[i];
        if (top < b->y || func_8002A3C4(probe, b) > range) {
            continue;
        }
        if (!(b->angle & 0x7FF)) {
            dx = probe->x - b->x;
            dz = probe->z - b->z;
            ox = probe->unk18 + b->w - abs(dx);
            oz = probe->unk20 + b->d - abs(dz);
            if (ox <= 0 || oz <= 0) {
                continue;
            }
            if (bot >= b->y + b->h) {
                if (probe->floor < b->y + b->h) {
                    probe->floor = b->y + b->h;
                }
                continue;
            }
            if (oz < ox) {
                if (b->z >= probe->z) {
                    oz = -oz;
                }
                probe->unk14 += oz;
                probe->z += oz;
                b->unk14 -= oz;
            } else {
                if (b->x >= probe->x) {
                    ox = -ox;
                }
                probe->unk10 += ox;
                probe->x += ox;
                b->unk10 -= ox;
            }
        } else {
            a = D_800854C0[(b->angle + 0x400) & 0xFFF];
            c = D_800854C0[(b->angle + 0x800) & 0xFFF];
            cw = a * (b->w + 200);
            sd = c * (b->d + 200);
            cd = a * (b->d + 200);
            sw = c * (b->w + 200);
            ox = (cw + sd) >> 12;
            oz = (sw - cd) >> 12;
            pt[0].x = b->x - ox;
            pt[0].z = b->z - oz;
            pt[2].x = b->x + ox;
            pt[2].z = b->z + oz;
            ox = (cw - sd) >> 12;
            oz = (sw + cd) >> 12;
            pt[1].x = b->x - ox;
            pt[1].z = b->z - oz;
            pt[3].x = b->x + ox;
            pt[3].z = b->z + oz;
            bi = 0;
            best = 0x7FFF;
            inside = -1;
            px = probe->x;
            pz = probe->z;
            for (k = 0; k < 4; k++) {
                if ((pt[k].z - pz) * (pt[(k + 1) % 4].x - pt[k].x) >= (pt[k].x - px) * (pt[(k + 1) % 4].z - pt[k].z)) {
                    inside = 0;
                    break;
                }
                ex = abs(pt[k].x - pt[(k + 1) % 4].x);
                ez = abs(pt[k].z - pt[(k + 1) % 4].z);
                len[k] = (ex * ex + ez * ez) >> 9;
                t = ((pt[k].z - probe->z) * (pt[k].z - pt[(k + 1) % 4].z) - (pt[k].x - probe->x) * (pt[(k + 1) % 4].x - pt[k].x)) >> 9;
                push[k].x = t * (pt[(k + 1) % 4].x - pt[k].x) / len[k] + pt[k].x - probe->x;
                push[k].z = t * (pt[(k + 1) % 4].z - pt[k].z) / len[k] + pt[k].z - probe->z;
                dist[k] = SquareRoot0(push[k].x * push[k].x + push[k].z * push[k].z);
                if (dist[k] < best) {
                    best = dist[k];
                    bi = k;
                }
            }
            if (!inside) {
                continue;
            }
            if (bot >= b->y + b->h) {
                if (probe->floor < b->y + b->h) {
                    probe->floor = b->y + b->h;
                }
                continue;
            }
            probe->x += push[bi].x;
            probe->z += push[bi].z;
            probe->unk10 += push[bi].x;
            probe->unk14 += push[bi].z;
            b->unk10 -= push[bi].x;
            b->unk14 -= push[bi].z;
        }
        probe->hit++;
        if (probe->unk28 == 0) {
            b->unk2C++;
        }
        if (probe->unk34 != 0) {
            b->unk2C++;
            b->unk36 = probe->unk36;
            b->unk2A += probe->unk34;
        }
    }
}
#endif

#ifndef NON_MATCHING
INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", jtbl_8007AD3C);
#endif

// NON_MATCHING: the distance test's return 0 keeps its own block and the strict test's return 0 jumps to it; the original does the reverse, 6 lines
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1", func_80042DD0);
#else
extern s16 D_80080CB8[];
extern Grid D_800A79F0;

s16 func_80042DD0(Unk8002A35C *from, Unk8002A35C *to, s32 strict) {
    Unk800436E4_Probe probe;
    SVECTOR unused[3];
    GridCell *cell;
    Unk800584A4 *e;
    u32 dist;
    s32 steps;
    s16 dx, dy, dz;
    s16 i, f;
    s16 st;
    s16 gx, gz;
    s16 hi;

    st = strict;
    probe.unk18 = 200;
    probe.unk1C = 100;
    probe.unk20 = 200;
    probe.unkA = 0;
    probe.hit = 0;
    probe.unk28 = 1;
    probe.unk34 = 0;
    dx = from->x - to->x;
    dy = from->y - to->y;
    dz = from->z - to->z;
    dist = SquareRoot0(dx * dx + dz * dz);
    if (dist > 0x1800) {
        return 0;
    }
    steps = 1;
    if (dist > 1000) {
        steps = 3;
    }
    if (dist > 2400) {
        steps = 7;
    }
    if (dist > 5000) {
        steps = 15;
    }
    for (i = 0; i < steps; i++) {
        f = D_80080CB8[i];
        probe.x = from->x - ((dx * f) >> 12);
        probe.y = from->y - ((dy * f) >> 12) + 0x280;
        probe.z = from->z - ((dz * f) >> 12);
        probe.hit = 0;
        func_80041C48(&probe);
        if (probe.hit != 0) {
            return 0;
        }
        func_80042570(&probe);
        if (probe.hit != 0) {
            gx = (probe.x >> 9) + D_800A79F0.x;
            gz = (probe.z >> 9) + D_800A79F0.z;
            cell = D_800A79F0.cells + D_800A79F0.w * gz + gx;
            if (cell->unk4 != NULL) {
                e = &D_800A3564[cell->unkA];
                if (e->unk2A != 0) {
                    hi = e->unk28 >> 8;
                    if (st == 0 || hi >= 0x10) {
                        return 0;
                    }
                }
            }
        }
    }
    return -1;
}
#endif

extern void func_8004161C(SVECTOR *a, SVECTOR *b, s16 c);

void func_800430AC(Obj *obj, s16 arg1) {
    struct { s32 x; s32 z; } p[4];
    SVECTOR a;
    SVECTOR b;
    SVECTOR c;
    SVECTOR d;
    s16 ang;
    s32 w;
    s32 h;
    s16 cs;
    s16 sn;
    s32 cw;
    s32 sh;
    s32 ch;
    s32 sw;
    s32 dx;
    s32 dz;
    s16 i;

    ang = obj->fA;
    w = obj->f18;
    cs = D_800854C0[(ang + 0x400) & 0xFFF];
    cw = cs * w;
    sn = D_800854C0[(ang + 0x800) & 0xFFF];
    sh = sn * obj->f20;
    ch = cs * obj->f20;
    sw = sn * w;
    dx = (cw + sh) >> 12;
    p[0].x = obj->x - dx;
    dz = (sw - ch) >> 12;
    p[0].z = obj->z - dz;
    p[2].x = obj->x + dx;
    p[2].z = obj->z + dz;
    dx = (cw - sh) >> 12;
    p[1].x = obj->x - dx;
    dz = (sw + ch) >> 12;
    p[1].z = obj->z - dz;
    p[3].x = obj->x + dx;
    p[3].z = obj->z + dz;
    i = 0;
    do {
        a.vy = b.vy = obj->y;
        c.vy = d.vy = obj->y + obj->f1C;
        a.vx = c.vx = p[i].x;
        a.vz = c.vz = p[i].z;
        b.vx = d.vx = p[(i + 1) % 4].x;
        b.vz = d.vz = p[(i + 1) % 4].z;
        func_8004161C(&a, &b, arg1);
        func_8004161C(&a, &c, arg1);
        func_8004161C(&c, &d, arg1);
        i++;
    } while (i < 4);
}

// NON_MATCHING: the argument is not copied to s1 (the original keeps it live across a call), so one saved register less, about 23 lines
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1", func_80043308);
#else
extern u16 D_800A79F4;
extern u16 D_800A79F2;
void func_80043308(Unk8002A35C *pos) {
    s16 *list;
    s16 id;
    s32 x = pos->x + (D_800A79F2 << 9);
    s32 z = pos->z + (D_800A79F4 << 9);

    x /= 1024;
    z /= 1024;

    list = (s16 *)D_800A32B4[x + z * 32];
    while ((id = *list++) != -1) {
        func_800430AC((Obj *)&D_800A300C[id], 1);
    }
}
#endif

extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);
extern void func_800430AC(Obj *o, s16);
extern MATRIX D_801C0B64;

void func_800433F4(void) {
    SVECTOR unused;
    short i;

    if (D_800A2F3C != 0) {
        SetRotMatrix(&D_801C0B64);
        SetTransMatrix(&D_801C0B64);
        for (i = 0; i < D_800A2F3C; i++) {
            func_800430AC(D_800A5E90[i], 2);
        }
    }
}

typedef struct {
    s16 x, y, z;
    u8 pad6[4];
    s16 angle;
    u8 padC[0xC];
    s32 w;
    s32 h;
    s32 d;
    u8 pad24[0x14];
} Unk80043498_Box;

extern Unk80043CC4 *D_800A3084;
extern u8 D_800A2A34[];
extern u8 D_800A2A38[];
extern u8 D_800A2A3C[];
extern u8 D_800A2A4C[];
extern s16 func_80023E80(void *obj, s32 *a, s32 *b);
extern void func_800545BC(short x, short y, int value, int d, int a, u8 *b, u8 *c);

void func_80043498(s16 n, s16 side) {
    Unk80043498_Box box;
    SVECTOR from;
    s16 x[2] = {280, 40};
    u8 *col[2] = {D_800A2A3C, D_800A2A4C};
    s16 kind[2] = {1, 4};
    s32 tmp;
    s16 i;
    s16 k;

    box.x = from.vx = D_800A3084[n].x;
    box.y = 0x400;
    box.z = from.vz = D_800A3084[n].z;
    box.y = from.vy = func_80023E80(&box, &tmp, &tmp);
    box.w = 0x40 << side;
    box.h = 0x400;
    box.d = 0x40 << side;
    box.angle = 0;
    from.vy += 0x200;
    func_800430AC((Obj *)&box, kind[side]);
    func_800545BC(x[side], 0x40, n, 0x600, 0x200, col[side], D_800A2A34);
    if (side == 0) {
        for (i = 0; i < 4; i++) {
            k = D_800A3084[n].links[i];
            if (k != -1) {
                func_800545BC(x[side], i * 16 + 0x50, k, 0x600, 0x200, D_800A2A38, D_800A2A34);
                box.x = D_800A3084[k].x;
                box.y = 0x400;
                box.z = D_800A3084[k].z;
                box.y = func_80023E80(&box, &tmp, &tmp);
                box.angle = 0;
                func_800430AC((Obj *)&box, 2);
                box.y += 0x200;
                func_8004161C(&from, (SVECTOR *)&box, 0);
            }
        }
    }
}

int func_800436E4(SVECTOR *pos, s16 arg1) {
    Unk800436E4_Probe probe;

    probe.x = pos->vx;
    probe.y = pos->vy;
    probe.z = pos->vz;
    probe.unkA = 0;
    probe.unk18 = arg1;
    probe.unk1C = 0x400;
    probe.unk20 = arg1;
    probe.hit = 0;
    probe.unk34 = 0;
    func_80042570(&probe);
    if (probe.hit != 0) {
        return -1;
    }
    func_80041C48(&probe);
    return -(probe.hit != 0);
}

s16 func_80043770(s16 x, s16 z) {
    return D_800A340C[(x << 8) + z];
}

void func_8004379C(short id, SVECTOR *out) {
    Unk80043CC4 *node = &D_800A3084[id];

    out->vx = node->x;
    out->vy = 0;
    out->vz = node->z;
}

s32 func_800437C8(s32 value, s32 target, s32 step) {
    s32 d = value - target;

    if (d == 0) {
        return value;
    }
    if (d < 0) {
        if (-d < step) {
            return target;
        }
        return value + step;
    }
    if (d < step) {
        return target;
    }
    return value - step;
}

s16 func_80043814(s32 from, s32 to, s32 step) {
    s32 d = (from - to) << 20 >> 20;
    s32 r;

    if (ABS(d) <= (s16)step) {
        return to & 0xFFF;
    }
    if (d >= 0) {
        r = from - step;
    } else {
        r = from + step;
    }
    return r & 0xFFF;
}

s32 func_80043858(SVECTOR *p, SVECTOR *a, SVECTOR *b) {
    s32 dot;
    s32 len;

    dot = ((p->vz - b->vz) * (p->vz - a->vz) - (p->vx - b->vx) * (a->vx - p->vx) + 0x800) >> 12;
    len = ((p->vx - a->vx) * (p->vx - a->vx) + (p->vz - a->vz) * (p->vz - a->vz) + 0x800) >> 12;
    if (len == 0) {
        return 0;
    }
    if (len + 0x800 < dot) {
        return -1;
    }
    if (dot < -0x800) {
        return -1;
    }
    return (dot << 12) / len;
}

typedef struct {
    s16 x;
    s16 pad2;
    s16 z;
} Unk80043930;

s32 func_80043930(Unk80043930 *a, Unk80043930 *b, Unk80043930 *c) {
    s32 ax = a->x;
    s32 az = a->z;
    s32 cross = (az - c->z) * (b->x - ax) - (ax - c->x) * (b->z - az);

    if (cross < 0) {
        cross = -cross;
    }
    return SquareRoot0(cross);
}

extern s16 D_800A3464;
extern s16 D_800A7F98[];

s16 func_800439A4(s16 exclude) {
    s16 i = 0;
    s16 idx = func_8001E9DC(D_800A3464);
    s16 id;

    while (1) {
        id = D_800A7F98[idx];
        if (id != exclude && D_800A3084[id].unk16 == 2) {
            return id;
        }
        idx = (idx + 1) % D_800A3464;
        if (++i >= 51) {
            return D_800A7F98[0];
        }
    }
}

s32 func_80043A90(SVECTOR *a, SVECTOR *b) {
    s32 dx = (a->vx - b->vx) >> 4;
    s32 dy = (a->vy - b->vy) >> 4;
    s32 dz = (a->vz - b->vz) >> 4;

    return SquareRoot0(dx * dx + dy * dy + dz * dz) << 4;
}

s32 func_80043B0C(SVECTOR *v) {
    return SquareRoot0(v->vx * v->vx + v->vy * v->vy + v->vz * v->vz);
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 pad6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 padE[2];
    s16 unk12;
    u8 pad14[0xE];
    s16 unk22;
    u8 pad24[4];
    s16 unk28;
    u8 pad2A[0x22];
    s16 unk4C;
    s16 unk4E;
    s16 unk50;
    u8 pad52[2];
    struct {
        u8 pad0[0xE];
        s16 unkE;
    } *unk54;
    s16 unk58;
    u8 pad5A[0xA];
    u8 unk64[2];
    s16 unk66;
    u8 pad68[8];
    u32 unk70;
    u8 pad74[0xC];
    s16 unk80;
    u8 pad82[0x3C];
    s16 unkBE;
    u8 padC0[0xA];
    u8 unkCA;
    u8 padCB[7];
    s16 unkD2;
    s16 unkD4;
    s16 unkD6;
    s16 unkD8;
    s16 unkDA;
    s16 unkDC;
    s16 unkDE;
    s16 unkE0;
    s16 unkE2;
    s16 unkE4;
    s16 unkE6;
    u8 padE8[2];
    s16 unkEA;
    s16 unkEC;
    u8 padEE[2];
    s16 unkF0;
    s16 unkF2;
    s16 unkF4;
    u8 padF6[0xE];
    s16 unk104;
    u8 pad106[4];
    s16 unk10A;
    s16 unk10C;
    s16 unk10E;
    u8 pad110[2];
    s16 unk112;
    s16 unk114;
    s16 unk116;
    s16 unk118;
    s16 unk11A;
    u8 pad11C[2];
    s16 unk11E;
    s16 unk120;
    s16 unk122;
    s16 unk124;
    s16 unk126;
    s16 unk128;
    u8 pad12A[0x28];
    s16 unk152;
    u8 pad154[4];
    s16 unk158;
    u8 pad15A[2];
    s16 unk15C;
    s16 unk15E;
} Obj80047314;

void func_8004379C(short id, SVECTOR *out);

s32 func_80043B6C(Unk8002A35C *out, Obj80047314 *obj) {
    SVECTOR b;
    SVECTOR a;
    s32 dist;

    func_8004379C(obj->unkD6, &a);
    func_8004379C(obj->unkD8, &b);
    out->x = func_800296F8(a.vx, b.vx, obj->unkD4);
    out->y = func_800296F8(a.vy, b.vy, obj->unkD4);
    out->z = func_800296F8(a.vz, b.vz, obj->unkD4);
    dist = func_8002A35C(out, (Unk8002A35C *)obj);
    out->x += func_800296F8(obj->unkDE, 0, dist * 2);
    out->z += func_800296F8(obj->unkE0, 0, dist * 2);
    return dist;
}

s16 func_80043C60(s16 exclude) {
    s16 idx;

    do {
        do {
            idx = func_8001E9DC(D_800A31DC);
        } while (idx == exclude);
    } while (D_800A3084[idx].unk16 == 3);
    return idx;
}

s16 func_80043CC4(s16 idx) {
    Unk80043CC4 *node;
    Unk80043CC4 *nodes;
    s16 tries = 0;
    s16 dir = func_8001E9DC(4);
    s16 next;

    nodes = D_800A3084;
    node = &D_800A3084[idx];
retry:
    next = node->links[dir];
    if (next != -1 && nodes[next].unk16 != 3) {
        return next;
    }
    dir = (dir + 1) & 3;
    if (++tries < 7) {
        goto retry;
    }
    return node->links[0];
}

short func_80043D68(short a, short b, short scale) {
    SVECTOR va;
    SVECTOR vb;
    int d;

    func_8004379C(a, &va);
    func_8004379C(b, &vb);
    d = func_80043A90(&vb, &va);
    return d != 0 ? (scale << 12) / d : 0x1000;
}

extern MATRIX *RotMatrix(SVECTOR *r, MATRIX *m);
extern VECTOR *ApplyMatrix(MATRIX *m, SVECTOR *v0, VECTOR *v1);
extern MATRIX D_801FB868;
extern MATRIX *func_80023C7C(SVECTOR *r, MATRIX *m);

void func_80043E14(SVECTOR *rot, SVECTOR *v, SVECTOR *base, SVECTOR *out) {
    VECTOR tmp;

    func_80023C7C(rot, &D_801FB868);
    ApplyMatrix(&D_801FB868, v, &tmp);
    out->vx = base->vx + tmp.vx;
    out->vy = base->vy + tmp.vy;
    out->vz = base->vz + tmp.vz;
}

// NON_MATCHING: register allocation, scheduling and block order
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1", func_80043EA8);
#else
extern void func_80044470(void);
extern void func_8004475C(void);
extern void func_80044B74(void);
extern void func_80049064(Unk80045164 *obj, s16 flag);
extern s32 D_801C08F8[];
extern void func_8004BFB8(void);
extern const s16 D_8007C550[];

void func_80043EA8(void) {
    Obj80047314 *obj = (Obj80047314 *)D_800A317C->vals;
    Unk8002A35C *target;
    u16 *info;
    s32 params[6];
    s16 tmp;
    s32 ang;
    s32 d;

    func_8003E384((Unk80045164 *)obj);
    func_8002A270((Unk8002A35C *)obj, 4);
    if (obj->unk158 == 0) {
        func_80024EF0((Anim *)obj->unk64);
    }
    func_8003146C((Unk8003146C *)obj);
    obj->unk2 = func_80023E80(obj, (s32 *)&tmp, (s32 *)&tmp);
    func_80031320((Unk80045164 *)obj);
    if (obj->unk158 == 0 && (s16)func_8004BF0C((Unk8002A35C *)obj) != 0) {
        if ((s16)func_8001E9DC(2) != 0) {
            tmp = 0x2A;
        } else {
            tmp = 0x2B;
        }
        func_80024DA8(obj->unk64, tmp, 0, 0x52, 8);
        D_800A317C->func = func_8004BFB8;
        obj->unk15E = 0;
        return;
    }
    info = (u16 *)D_800A353C[obj->unk66].p;
    func_80049064((Unk80045164 *)obj, 0);
    if (obj->unk158 != 0) {
        obj->unk158--;
        return;
    }
    if (D_801F7D50.unk0 == NULL) {
        goto lost;
    }
    target = (Unk8002A35C *)D_801F7D50.unk0->vals;
    if (obj->unk28 == 0x12) {
        target = (Unk8002A35C *)D_801C08F8[obj->unk128];
        if (target == NULL) {
            func_80024DA8(obj->unk64, D_8007C550[obj->unkF4], 0, 0x52, 8);
            D_800A317C->func = D_800A317C->saved;
            return;
        }
    }
    if (obj->unkF0 != 0) {
        obj->unkF0--;
    }
    ang = func_80028B04(target, (Unk8002A35C *)obj);
    if (info[10] < obj->unk70) {
        d = ((ang - (obj->unk12 + obj->unk104)) << 20) >> 20;
        if (d < 0) {
            d = -d;
        }
        if (d >= obj->unk10A || (s16)func_80042DD0(obj, target, -1) == 0 || obj->unk15C == 0) {
            goto lost;
        }
        if (D_800A304C != 0) {
            D_800A304C--;
        }
        if (D_800A304C == 0) {
            params[0] = (s16)func_8001E9DC(2) + 0x3B;
            params[1] = func_80050974((SVECTOR *)obj, 0x3FFF);
            params[2] = func_800508F0((SVECTOR *)obj) * 4;
            params[3] = (s16)func_8001E9DC(0x100) + 0x380;
            params[4] = 0;
            params[5] = 1;
            params[3] += D_801C1EF0.unk6;
            func_8004FB78(params);
            D_800A304C = (s16)func_8001E9DC(0x18);
        }
        switch (obj->unkF4) {
        case 1:
            D_800A317C->func = func_80044470;
            break;
        case 3:
            obj->unkF0 = 0;
            obj->unkEC = 2;
            D_800A317C->func = func_8004475C;
            break;
        case 4:
            obj->unkF0 = 0;
            obj->unkEC = 5;
            D_800A317C->func = func_8004475C;
            break;
        case 6:
            obj->unkF0 = 0;
            obj->unkEC = 9;
            D_800A317C->func = func_8004475C;
            break;
        case 2:
        case 5:
            D_800A317C->func = func_80044B74;
            break;
        }
    }
    if ((s16)func_80042DD0(obj, target, -1) != 0) {
        obj->unk12 = func_80043814(obj->unk12, ang, 0xA0);
        if (obj->unk54 != NULL) {
            obj->unk58 = func_800437C8(obj->unk58, 0xC0, 0x80);
            obj->unk54->unkE = -1;
        }
        return;
    }
    if (obj->unk54 != NULL) {
        obj->unk54->unkE = 0;
    }
    if (obj->unk28 == 8 || obj->unk28 == 0x12) {
        func_80024DA8(obj->unk64, D_8007C550[obj->unkF4], 0, 0x52, 8);
    } else {
        func_80024DA8(obj->unk64, D_8007C560[obj->unkF4], 0, 0x52, 3);
    }
    obj->unk15E = 0;
    D_800A317C->func = D_800A317C->saved;
    return;

lost:
    if (obj->unk28 == 8 || obj->unk28 == 0x12) {
        func_80024DA8(obj->unk64, D_8007C550[obj->unkF4], 0, 0x52, 8);
    } else {
        func_80024DA8(obj->unk64, D_8007C560[obj->unkF4], 0, 0x52, 8);
    }
    if (obj->unk54 != NULL) {
        obj->unk54->unkE = 0;
    }
    obj->unk15E = 0;
    D_800A317C->func = D_800A317C->saved;
}
#endif

#ifndef NON_MATCHING
INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", jtbl_8007AD98);
#endif

extern void func_80031320(Unk80045164 *obj);
extern s32 func_8004BF0C(Unk8002A35C *pos);
extern void func_8004BFB8(void);
extern void func_80049064(Unk80045164 *obj, s16 flag);
extern s16 func_80042DD0();
extern s16 func_80048BD4(Unk80045164 *obj);
extern void func_80043EA8(void);
extern const s16 D_8007C550[];
extern const s16 D_8007C560[];
extern const s16 D_8007C580[];

void func_80044470(void) {
    Unk80045164 *obj = (Unk80045164 *)D_800A317C->vals;
    void *target;
    s16 tmp;

    func_8003E384(obj);
    func_8002A270(&obj->pos, 4);
    if (obj->unk158 == 0) {
        func_80024EF0(&obj->anim);
    }
    func_8003146C((Unk8003146C *)obj);
    obj->pos.y = func_80023E80(obj, &tmp, &tmp);
    func_80031320(obj);
    if (D_801F7D50.unk0 == NULL) {
        if (obj->unk28 == 8 || obj->unk28 == 0x12) {
            func_80024DA8(&obj->anim, D_8007C550[obj->unkF4], 0, 0x52, 8);
        } else {
            func_80024DA8(&obj->anim, D_8007C560[obj->unkF4], 0, 0x52, 8);
        }
        if (obj->unk54 != NULL) {
            obj->unk54->unkE = 0;
        }
        obj->unk15E = 0;
        D_800A317C->func = D_800A317C->saved;
        return;
    }
    target = D_801F7D50.unk0->vals;
    if (obj->unk158 == 0 && (s16)func_8004BF0C(&obj->pos) != 0) {
        if ((s16)func_8001E9DC(2) != 0) {
            tmp = 0x2A;
        } else {
            tmp = 0x2B;
        }
        func_80024DA8(&obj->anim, tmp, 0, 0x52, 8);
        D_800A317C->func = func_8004BFB8;
        return;
    }
    func_80049064(obj, 0);
    if (obj->unk158 != 0) {
        obj->unk158--;
        return;
    }
    obj->unkF0 = 0;
    obj->unkEE = func_80048BD4(obj);
    if (obj->unk28 == 0x12) {
        target = (void *)D_801C08F8[obj->unk128];
        if (target == NULL) {
            func_80024DA8(&obj->anim, D_8007C550[obj->unkF4], 0, 0x52, 8);
            D_800A317C->func = D_800A317C->saved;
            return;
        }
    }
    if (func_80042DD0(obj, target, -1) != 0) {
        func_80024DA8(&obj->anim, D_8007C580[obj->unkF4], 0, 0x28, 3);
        if (obj->unk54 != NULL) {
            obj->unk54->unkE = -1;
        }
        D_800A317C->func = func_80043EA8;
        return;
    }
    if (obj->unk28 == 8 || obj->unk28 == 0x12) {
        func_80024DA8(&obj->anim, D_8007C550[obj->unkF4], 0, 0x52, 8);
    } else {
        func_80024DA8(&obj->anim, D_8007C560[obj->unkF4], 0, 0x52, 8);
    }
    if (obj->unk54 != NULL) {
        obj->unk54->unkE = 0;
    }
    obj->unk15E = 0;
    D_800A317C->func = D_800A317C->saved;
}

extern const s16 D_8007C550[];
extern const s16 D_8007C580[];
extern s16 func_80048BD4();
extern void func_80043EA8(void);
extern void func_8004BFB8(void);
extern s32 func_8004BF0C(Unk8002A35C *pos);
extern s16 func_80042DD0();
extern void func_80049064(Unk80045164 *obj, s16 flag);

void func_8004475C(void) {
    Unk80045164 *obj = (Unk80045164 *)D_800A317C->vals;
    Unk8002A35C *target;
    u16 *anim;
    s16 speed;
    s16 tmp;
    s16 id;

    func_8003E384(obj);
    func_8002A270(&obj->pos, 4);
    if (obj->unk158 == 0) {
        func_80024EF0(&obj->anim);
    }
    func_8003146C((Unk8003146C *)obj);
    obj->pos.y = func_80023E80(obj, &tmp, &tmp);
    func_80031320(obj);
    if (D_801F7D50.unk0 == NULL) {
        if (obj->unk28 == 8 || obj->unk28 == 0x12) {
            func_80024DA8(&obj->anim, D_8007C550[obj->unkF4], 0, 0x52, 8);
        } else {
            func_80024DA8(&obj->anim, D_8007C560[obj->unkF4], 0, 0x52, 8);
        }
        if (obj->unk54 != NULL) {
            obj->unk54->unkE = 0;
        }
        obj->unk15E = 0;
        D_800A317C->func = D_800A317C->saved;
        return;
    }
    target = (Unk8002A35C *)D_801F7D50.unk0->vals;
    if (obj->unk158 == 0 && (s16)func_8004BF0C(&obj->pos) != 0) {
        if ((s16)func_8001E9DC(2) != 0) {
            tmp = 0x2A;
        } else {
            tmp = 0x2B;
        }
        func_80024DA8(&obj->anim, tmp, 0, 0x52, 8);
        D_800A317C->func = func_8004BFB8;
        return;
    }
    anim = (u16 *)D_800A353C[obj->anim.id].p;
    func_80049064(obj, 0);
    if (obj->unk158 != 0) {
        obj->unk158--;
        return;
    }
    obj->unkEE = func_80048BD4(obj);
    if (obj->unkEE != 0) {
        if (obj->unk28 == 0x12) {
            target = (Unk8002A35C *)D_801C08F8[obj->unk128];
            if (target == NULL) {
                func_80024DA8(&obj->anim, D_8007C550[obj->unkF4], 0, 0x52, 8);
                D_800A317C->func = D_800A317C->saved;
                return;
            }
        }
        obj->model.rot.vy = func_80043814(obj->model.rot.vy, (s16)func_80028B04(target, &obj->pos), 0xA0);
        if (obj->unkEC != 0) {
            func_80024DA8(&obj->anim, D_8007C580[obj->unkF4], anim[10] - 600, 0x28, 0);
            if (obj->unk54 != NULL) {
                obj->unk54->unkE = -1;
            }
            obj->unkEC--;
            return;
        }
        if (obj->unkF4 == 4) {
            speed = 0x3C;
        } else if (obj->unkF4 == 3) {
            speed = 0x50;
        } else {
            speed = 0x50;
        }
        if ((s16)func_80042DD0(obj, target, -1) != 0) {
            func_80024DA8(&obj->anim, D_8007C580[obj->unkF4], 0, speed, 4);
            if (obj->unk54 != NULL) {
                obj->unk54->unkE = -1;
            }
            D_800A317C->func = func_80043EA8;
            return;
        }
        if (obj->unk28 == 8 || obj->unk28 == 0x12) {
            func_80024DA8(&obj->anim, D_8007C550[obj->unkF4], 0, 0x52, 8);
        } else {
            func_80024DA8(&obj->anim, D_8007C560[obj->unkF4], 0, 0x52, 8);
        }
        if (obj->unk54 != NULL) {
            obj->unk54->unkE = 0;
        }
        D_800A317C->func = D_800A317C->saved;
        return;
    }
    if (obj->unkF0 != 0) {
        obj->unkF0--;
    }
    if (obj->unk54 != NULL) {
        obj->unk54->unkE = -1;
    }
}

extern void func_80031320(Unk80045164 *obj);
extern s32 func_8004BF0C(Unk8002A35C *pos);
extern void func_8004BFB8(void);
extern void func_80049064(Unk80045164 *obj, s16 flag);
extern s16 func_80042DD0();
extern s16 func_80048BD4(Unk80045164 *obj);
extern void func_80043EA8(void);
extern const s16 D_8007C550[];
extern const s16 D_8007C560[];
extern const s16 D_8007C580[];

void func_80044B74(void) {
    Unk80045164 *obj = (Unk80045164 *)D_800A317C->vals;
    void *target;
    s16 tmp;

    func_8003E384(obj);
    func_8002A270(&obj->pos, 4);
    if (obj->unk158 == 0) {
        func_80024EF0(&obj->anim);
    }
    func_8003146C((Unk8003146C *)obj);
    obj->pos.y = func_80023E80(obj, &tmp, &tmp);
    func_80031320(obj);
    if (D_801F7D50.unk0 == NULL) {
        if (obj->unk28 == 8 || obj->unk28 == 0x12) {
            func_80024DA8(&obj->anim, D_8007C550[obj->unkF4], 0, 0x52, 8);
        } else {
            func_80024DA8(&obj->anim, D_8007C560[obj->unkF4], 0, 0x52, 8);
        }
        if (obj->unk54 != NULL) {
            obj->unk54->unkE = 0;
        }
        obj->unk15E = 0;
        D_800A317C->func = D_800A317C->saved;
        return;
    }
    target = D_801F7D50.unk0->vals;
    if (obj->unk158 == 0 && (s16)func_8004BF0C(&obj->pos) != 0) {
        if ((s16)func_8001E9DC(2) != 0) {
            tmp = 0x2A;
        } else {
            tmp = 0x2B;
        }
        func_80024DA8(&obj->anim, tmp, 0, 0x52, 8);
        D_800A317C->func = func_8004BFB8;
        return;
    }
    func_80049064(obj, 0);
    if (obj->unk158 != 0) {
        obj->unk158--;
        return;
    }
    obj->unkF0 = 0;
    obj->unkEE = func_80048BD4(obj);
    if (obj->unk28 == 0x12) {
        target = (void *)D_801C08F8[obj->unk128];
        if (target == NULL) {
            func_80024DA8(&obj->anim, D_8007C550[obj->unkF4], 0, 0x52, 8);
            D_800A317C->func = D_800A317C->saved;
            return;
        }
    }
    if (func_80042DD0(obj, target, -1) != 0) {
        func_80024DA8(&obj->anim, D_8007C580[obj->unkF4], 0, 0xA0, 3);
        if (obj->unk54 != NULL) {
            obj->unk54->unkE = -1;
        }
        D_800A317C->func = func_80043EA8;
        return;
    }
    if (obj->unk28 == 8 || obj->unk28 == 0x12) {
        func_80024DA8(&obj->anim, D_8007C550[obj->unkF4], 0, 0x52, 8);
    } else {
        func_80024DA8(&obj->anim, D_8007C560[obj->unkF4], 0, 0x52, 8);
    }
    if (obj->unk54 != NULL) {
        obj->unk54->unkE = 0;
    }
    D_800A317C->func = D_800A317C->saved;
}

extern void func_80031320(Unk80045164 *obj);
extern s32 func_8004BF0C(Unk8002A35C *pos);
extern void func_8004BFB8(void);
extern void func_80049064(Unk80045164 *obj, s16 flag);
extern s16 func_80042DD0();
extern s16 func_80048BD4(Unk80045164 *obj);
extern void func_80043EA8(void);
extern const s16 D_8007C550[];
extern const s16 D_8007C560[];
extern const s16 D_8007C580[];
extern void func_8002A40C(void);

void func_80044E9C(void) {
    Unk80045164 *obj = (Unk80045164 *)D_800A317C->vals;
    Unk8002A35C *target;
    Unk8003BA6C_Task *task;
    Unk80045164_54 *sub;
    s32 unused;
    s16 tmp;
    s16 anim;
    s16 speed;

    func_8003E384(obj);
    func_8002A270(&obj->pos, 4);
    func_8003146C((Unk8003146C *)obj);
    obj->pos.y = func_80023E80(obj, &tmp, &tmp);
    func_80031320(obj);
    if (D_801F7D50.unk0 == NULL) {
        if (obj->unk28 == 8 || obj->unk28 == 0x12) {
            func_80024DA8(&obj->anim, D_8007C550[obj->unkF4], 0, 0x52, 8);
        } else {
            func_80024DA8(&obj->anim, D_8007C560[obj->unkF4], 0, 0x52, 8);
        }
        if (obj->unk54 != NULL) {
            obj->unk54->unkE = 0;
        }
        obj->unk15E = 0;
        D_800A317C->func = D_800A317C->saved;
        return;
    }
    target = (Unk8002A35C *)D_801F7D50.unk0->vals;
    if (obj->unk158 == 0 && (s16)func_8004BF0C(&obj->pos) != 0) {
        if ((s16)func_8001E9DC(2) == 0) {
            tmp = 0x2B;
        } else {
            tmp = 0x2A;
        }
        func_80024DA8(&obj->anim, tmp, 0, 0x52, 8);
        D_800A317C->func = func_8004BFB8;
        obj->unk15E = 0;
        return;
    }
    obj->unkE4 = 0;
    obj->unkEE = 0;
    anim = D_8007C580[obj->unkF4];
    switch (obj->unkF4) {
    case 3:
        speed = 0xF6;
        break;
    case 2:
    case 4:
    case 5:
    case 6:
        speed = 0x19A;
        break;
    case 1:
    default:
        speed = 0x52;
        break;
    }
    func_80024DA8(&obj->anim, anim, 0, speed, obj->unk110);
    if (obj->unk28 == 0x12) {
        D_800A317C->func = func_80043EA8;
        obj->unk54 = NULL;
        return;
    }
    if (D_801C1EF0.unk0 != 0 && (task = func_80021264(func_8002A40C, 1, 0x20)) != NULL) {
        sub = (Unk80045164_54 *)task->data;
        obj->unk54 = sub;
        sub->unk0 = obj;
        sub->unk4 = target;
        sub->unkC = 0;
        sub->unk1C = 1;
        sub->unkE = -1;
        obj->unk5E = func_8001E9DC(0x40) - 0x20;
        obj->unk60 = func_8001E9DC(0x80) + 0x40;
        obj->unk5A = 0;
        obj->unk5C = 0;
        obj->unk58 = 0x1000;
    } else {
        obj->unk54 = NULL;
    }
    D_800A317C->func = func_80043EA8;
}

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007ADC8);

extern void func_8003E384(Unk80045164 *obj);
extern void func_80031320(Unk80045164 *obj);
extern s16 func_80023E80(void *obj, s32 *a, s32 *b);
extern s32 func_8004BF0C(Unk8002A35C *pos);
extern void func_8004525C(void);
extern void func_8004BFB8(void);

void func_80045164(void) {
    Unk80045164 *obj = (Unk80045164 *)D_800A317C->vals;
    s16 tmp;

    func_8003E384(obj);
    func_8002A270(&obj->pos, 4);
    func_8003146C((Unk8003146C *)obj);
    obj->pos.y = func_80023E80(obj, &tmp, &tmp);
    func_80031320(obj);
    obj->unkEC = func_8001E9DC(4) + 1;
    obj->unkEE = 0;
    D_800A317C->func = func_8004525C;
    if (obj->unk158 == 0 && (s16)func_8004BF0C(&obj->pos) != 0) {
        if ((s16)func_8001E9DC(2) != 0) {
            tmp = 0x2A;
        } else {
            tmp = 0x2B;
        }
        func_80024DA8(&obj->anim, tmp, 0, 0x52, 8);
        D_800A317C->func = func_8004BFB8;
    }
}

extern void func_80049064(Unk80045164 *obj, s16 flag);
extern s16 func_80042DD0();
extern s16 func_80043814(s32 from, s32 to, s32 step);
extern void func_80045478(void);

void func_8004525C(void) {
    Unk80045164 *obj = (Unk80045164 *)D_800A317C->vals;
    Unk8002A35C *target;
    u16 *anim;
    s16 angle;
    s16 tmp;

    func_8003E384(obj);
    func_8002A270(&obj->pos, 4);
    if (obj->unk158 == 0) {
        func_80024EF0(&obj->anim);
    }
    func_8003146C((Unk8003146C *)obj);
    obj->pos.y = func_80023E80(obj, &tmp, &tmp);
    func_80031320(obj);
    if (obj->unk124 == NULL) {
        D_800A317C->func = D_800A317C->saved;
        return;
    }
    target = (Unk8002A35C *)obj->unk124->vals;
    if (obj->unk158 == 0 && (s16)func_8004BF0C(&obj->pos) != 0) {
        if ((s16)func_8001E9DC(2) != 0) {
            tmp = 0x2A;
        } else {
            tmp = 0x2B;
        }
        func_80024DA8(&obj->anim, tmp, 0, 0x52, 8);
        D_800A317C->func = func_8004BFB8;
        return;
    }
    anim = (u16 *)D_800A353C[obj->anim.id].p;
    func_80049064(obj, 0);
    if (obj->unk158 != 0) {
        obj->unk158--;
        return;
    }
    if (obj->unkF0 != 0) {
        obj->unkF0--;
    }
    angle = func_80028B04(target, &obj->pos) - 0x400;
    obj->model.unk12 = angle & 0xFFF;
    if (obj->model.rot.vy == obj->model.unk12 && obj->anim.time >= anim[11]) {
        if (func_80042DD0(obj, target, -1) == 0) {
            func_80024DA8(&obj->anim, 0xF, 0, 0xA4, 3);
            D_800A317C->func = D_800A317C->saved;
        } else {
            D_800A317C->func = func_80045478;
        }
        return;
    }
    obj->model.rot.vy = func_80043814(obj->model.rot.vy, angle, 0xA0);
}


void func_80045478(void) {
    Unk80045164 *obj = (Unk80045164 *)D_800A317C->vals;
    s32 params[6];
    s16 tmp;

    func_8003E384(obj);
    obj->model.rot.vy = func_80043814(obj->model.rot.vy, obj->model.unk12, 0xA0);
    func_8002A270(&obj->pos, 4);
    if (obj->unk158 == 0) {
        func_80024EF0(&obj->anim);
    }
    func_8003146C((Unk8003146C *)obj);
    obj->pos.y = func_80023E80(obj, &tmp, &tmp);
    func_80031320(obj);
    if (obj->unk158 == 0 && (s16)func_8004BF0C(&obj->pos) != 0) {
        if ((s16)func_8001E9DC(2) != 0) {
            tmp = 0x2A;
        } else {
            tmp = 0x2B;
        }
        func_80024DA8(&obj->anim, tmp, 0, 0x52, 8);
        D_800A317C->func = func_8004BFB8;
        return;
    }
    func_80049064(obj, 0);
    if (obj->unk158 != 0) {
        obj->unk158--;
        return;
    }
    obj->unkF0 = 2;
    obj->unkEE = -1;
    obj->unk156 = -1;
    func_80056ADC((SVECTOR *)obj, 0x800);
    obj->model.rot.vy += 0x400;
    func_800369FC(obj, 1, 0, 0, 0);
    obj->model.rot.vy -= 0x400;
    params[0] = 6;
    params[1] = func_80050974((SVECTOR *)obj, 0x3FFF);
    params[2] = func_800508F0((SVECTOR *)obj) * 4;
    params[3] = 0x400;
    params[4] = 0;
    params[5] = 0;
    func_8004FB78(params);
    func_80024DA8(&obj->anim, 0xF, 0, 0xA4, 3);
    D_800A317C->func = D_800A317C->saved;
}

void func_80046030(void);
typedef struct {
    s16 v[8];
} Unk8004566C_Ranges;

extern Unk8004566C_Ranges D_8007ADC8;
extern void func_80044E9C(void);
extern void func_80065110(void);
extern void func_8004667C(void);
extern void func_80046ED4(void);
extern void func_80047F7C(void);
extern s16 D_800A61B0[];

typedef struct {
    s16 unk0;
    u8 pad2[0x10];
    s16 count;
    u8 path[0x20];
} Unk8004566C_Route;

void func_8004566C(void) {
    Obj80047314 *obj = (Obj80047314 *)D_800A317C->vals;
    Unk8002A35C *player;
    Unk8002A35C pos;
    VECTOR unused;
    SVECTOR d;
    Unk8004566C_Ranges ranges = D_8007ADC8;
    Unk8004566C_Route *route;
    s32 diff;
    s16 tmp;
    s16 dist;
    s16 a;

    func_8003E384((Unk80045164 *)obj);
    func_8002A270((Unk8002A35C *)obj, 4);
    route = (Unk8004566C_Route *)&obj->unk114;
    if (D_801F7D50.unk0 == NULL) {
        func_80031200((Unk80031200 *)obj);
        func_8003146C((Unk8003146C *)obj);
        obj->unk2 = func_80023E80(obj, (s32 *)&tmp, (s32 *)&tmp);
        func_80031320((Unk80045164 *)obj);
        obj->unkE4 = 0;
        obj->unkEA = func_8001E9DC(20) + 40;
        switch (obj->unk28) {
        case 7:
        case 11:
            D_800A317C->func = func_80046030;
            break;
        case 8:
            D_800A317C->func = func_80046ED4;
            break;
        case 2:
            D_800A317C->func = func_80047F7C;
            break;
        case 9:
            obj->unkE6 = func_8001E9DC(4) + (s16)(obj->unkE6 - 2);
            if (obj->unkE6 < 0) {
                obj->unkE6 += route->count;
            }
            if (obj->unkE6 >= route->count) {
                obj->unkE6 -= route->count;
            }
            obj->unkDC = route->path[obj->unkE6];
            obj->unkD4 = 0;
            obj->unkD6 = func_80039458((Unk80045164 *)obj);
            obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
            obj->unkDA = 0;
            D_800A317C->func = func_8004667C;
            break;
        case 10:
            D_800A317C->func = func_80065110;
            break;
        }
        return;
    }
    player = (Unk8002A35C *)D_801F7D50.unk0->vals;
    if (obj->unkE4 != 0) {
        d.vx = obj->unk0 - player->x;
        d.vy = obj->unk2 - player->y;
        d.vz = obj->unk4 - player->z;
        dist = func_80043B0C(&d);
        if (dist < ranges.v[obj->unkF4]) {
            obj->unkDA = 0;
            func_80031200((Unk80031200 *)obj);
            func_8003146C((Unk8003146C *)obj);
            obj->unk2 = func_80023E80(obj, (s32 *)&tmp, (s32 *)&tmp);
            func_80031320((Unk80045164 *)obj);
            D_800A317C->saved = D_800A317C->func;
            D_800A317C->func = func_80044E9C;
            return;
        }
        pos.x = player->x + (d.vx << 11) / dist;
        pos.y = player->y + (d.vy << 11) / dist;
        pos.z = player->z + (d.vz << 11) / dist;
    } else {
        dist = func_80043B6C(&pos, obj);
    }
    a = func_80028B04(&pos, (Unk8002A35C *)obj) & 0xFFF;
    obj->unk22 = a;
    obj->unk12 = func_80043814(obj->unk12, a, 0x80) & 0xFFF;
    func_80045EF4((Unk80045EF4 *)obj, dist);
    if (obj->unkEA != 0) {
        obj->unkEA--;
    }
    if ((dist > 0x600 && obj->unkEA == 0) || (obj->unkDA > 90 && obj->unkEA == 0)) {
        obj->unkEA = func_8001E9DC(20) + 40;
        obj->unkD4 = 0;
        obj->unkDA = 0;
        obj->unkDC = func_80039458((Unk80045164 *)player);
        obj->unkD6 = func_80039458((Unk80045164 *)obj);
        obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
    }
    if (obj->unkD4 >= 0x1000 && obj->unkE4 == 0) {
        if (dist > 0x140) {
            obj->unkD4 = 0x1000;
            obj->unkDA++;
        } else {
            obj->unkD4 = 0;
            obj->unkDC = func_80039458((Unk80045164 *)player);
            obj->unkD6 = obj->unkD8;
            obj->unkD8 = func_80043770(obj->unkD8, obj->unkDC);
        }
    }
    if (--obj->unkE2 < 0) {
        obj->unkE2 = func_8001E9DC(10) + 10;
        a = func_80028B04(player, (Unk8002A35C *)obj) - (obj->unk12 + obj->unk104);
        diff = (a << 20) >> 20;
        if (obj->unk10A > ABS(diff) && (s16)func_80042DD0(obj, player, 0) != 0) {
            obj->unkE4 = -1;
        } else {
            obj->unkEA = func_8001E9DC(20) + 40;
            switch (obj->unk28) {
            case 7:
            case 11:
                D_800A317C->func = func_80046030;
                break;
            case 8:
                D_800A317C->func = func_80046ED4;
                break;
            case 2:
                D_800A317C->func = func_80047F7C;
                break;
            case 9:
                obj->unkE6 = func_8001E9DC(4) + (s16)(obj->unkE6 - 2);
                if (obj->unkE6 < 0) {
                    obj->unkE6 += route->count;
                }
                if (obj->unkE6 >= route->count) {
                    obj->unkE6 -= route->count;
                }
                obj->unkDC = route->path[obj->unkE6];
                obj->unkD4 = 0;
                obj->unkD6 = func_80039458((Unk80045164 *)obj);
                obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
                obj->unkDA = 0;
                D_800A317C->func = func_8004667C;
                break;
            case 10:
                D_800A317C->func = func_80065110;
                break;
            }
        }
    }
    func_80031200((Unk80031200 *)obj);
    func_8003146C((Unk8003146C *)obj);
    obj->unk2 = func_80023E80(obj, (s32 *)&tmp, (s32 *)&tmp);
    func_80031320((Unk80045164 *)obj);
    if (obj->unk158 == 0 && (s16)func_8004BF0C((Unk8002A35C *)obj) != 0) {
        if ((s16)func_8001E9DC(2) != 0) {
            tmp = 0x2A;
        } else {
            tmp = 0x2B;
        }
        func_80024DA8(obj->unk64, tmp, 0, 0x52, 8);
        D_800A317C->saved = D_800A317C->func;
        D_800A317C->func = func_8004BFB8;
        return;
    }
    if (obj->unkBE != 0) {
        if (obj->unkBE < 0) {
            obj->unk158 = 200;
            obj->unkBE = 0;
            D_800A317C->saved = D_800A317C->func;
            D_800A317C->func = func_8003B850;
            return;
        }
        obj->unkF2 -= obj->unkBE;
        if (obj->unkF2 <= 0) {
            if (D_800A7A20[obj->unkCA].id == D_800A336C) {
                func_80049820(5000);
            } else {
                func_80049820(5);
            }
            D_800A61B0[2] = -1;
            D_800A317C->func = func_80039858;
        }
        obj->unkBE = 0;
    }
}

extern void func_80039518(Unk80045EF4 *obj);
extern s16 func_80024EF0(Anim *anim);

s16 func_80045EF4(Unk80045EF4 *obj, s32 speed) {
    s16 step;

    if (obj->unk12 == obj->unk22) {
        obj->anim.unk6 = 0xA4;
        obj->unk4C = 0;
        obj->unk4E = 0;
        obj->unk50 = func_80031C58(&obj->anim);
        func_80039518(obj);
        obj->pos.x += obj->unk3C;
        obj->pos.y += obj->unk40;
        obj->pos.z += obj->unk44;
        obj->prev.x = obj->pos.x;
        obj->prev.y = obj->pos.y;
        obj->prev.z = obj->pos.z;
        func_80024EF0(&obj->anim);
        step = func_800296F8(obj->anim.unk6 * 4, 1, (s16)((speed << 12) / 0x600));
        if (step < 0) {
            step = 0;
        }
        obj->unkD4 += step;
    } else {
        step = 0;
    }
    return step;
}

typedef struct {
    SVECTOR pos[20];
    s16 unkA0[20];
    s16 unkC8[20];
    s16 count;
} Unk80056ADC;

extern struct {
    u8 pad[0x1C];
    Unk80056ADC *unk1C;
} *D_801F7D70;

extern s32 func_800493D0();
extern void func_800492F8(SVECTOR *pos);
extern void func_8004566C(void);
extern void func_800483C8(void);
extern void func_80049744(Obj80047314 *obj);
extern s16 func_80056B8C(Unk8002A35C *from, s16 range);
extern s16 D_800A61B0[];

void func_80046030(void) {
    Obj80047314 *obj = (Obj80047314 *)D_800A317C->vals;
    Unk80056ADC *path = D_801F7D70->unk1C;
    Unk80043CC4 *node;
    SVECTOR *p;
    Unk8002A35C pos;
    SVECTOR from;
    SVECTOR to;
    SVECTOR unused;
    Unk8004566C_Route *route;
    s16 tmp;
    s32 step;
    s16 a;
    s16 x;
    s16 z;
    s32 dist;

    func_8003E384((Unk80045164 *)obj);
    func_8002A270((Unk8002A35C *)obj, 4);
    route = (Unk8004566C_Route *)&obj->unk114;
    step = 0;
    if (D_800A3084[obj->unkD8].unk18 != 0) {
        func_8004379C(obj->unkD6, &from);
        func_8004379C(obj->unkD8, &to);
        pos.x = func_800296F8(from.vx, to.vx, obj->unkD4);
        pos.y = func_800296F8(from.vy, to.vy, obj->unkD4);
        pos.z = func_800296F8(from.vz, to.vz, obj->unkD4);
        dist = func_8002A35C(&pos, (Unk8002A35C *)obj);
    } else {
        dist = func_80043B6C(&pos, obj);
    }
    if (route->unk0 == 0) {
        a = func_80028B04(&pos, (Unk8002A35C *)obj) & 0xFFF;
        obj->unk22 = a;
        obj->unk12 = func_80043814(obj->unk12, a, 0x80) & 0xFFF;
        func_8004916C((Unk80045164 *)obj, dist);
        step = func_80045EF4((Unk80045EF4 *)obj, dist);
    } else {
        func_80024EF0((Anim *)obj->unk64);
    }
    if (obj->unkD4 >= 0x1000) {
        node = &D_800A3084[obj->unkD8];
        if (node->unk18 != 0 && node->unk16 == 0 && dist > 0x80) {
            obj->unkD4 -= step;
            obj->unkDA++;
        } else if (dist > 0x140) {
            obj->unkD4 = 0x1000;
            obj->unkDA++;
        } else {
            obj->unkD4 = 0;
            obj->unkDA = 0;
            obj->unkEA = func_8001E9DC(20) + 40;
            if (obj->unkD8 == obj->unkDC) {
                obj->unkDC = func_80043C60(obj->unkD8);
            }
            obj->unkD6 = obj->unkD8;
            obj->unkD8 = func_80043770(obj->unkD8, obj->unkDC);
        }
    }
    if (obj->unk158 == 0 && (s16)func_8004BF0C((Unk8002A35C *)obj) != 0) {
        if ((s16)func_8001E9DC(2) != 0) {
            tmp = 0x2A;
        } else {
            tmp = 0x2B;
        }
        func_80024DA8(obj->unk64, tmp, 0, 0x52, 8);
        D_800A317C->saved = D_800A317C->func;
        D_800A317C->func = func_8004BFB8;
        return;
    }
    tmp = func_80056B8C((Unk8002A35C *)obj, obj->unk10C);
    if (tmp != -1 && D_801F7D50.unk0 != NULL) {
        if ((s16)func_80042DD0(obj, D_801F7D50.unk0->vals, 0) != 0) {
            if (route->unk0 != 0) {
                route->unk0 = 0;
                func_80024DA8(obj->unk64, D_8007C560[obj->unkF4], 0, 0x52, 4);
            }
            func_800492F8((SVECTOR *)obj);
            obj->unkE4 = -1;
            D_800A317C->func = func_8004566C;
        } else {
            p = &path->pos[tmp];
            x = (p->vx >> 9) + D_800A79F0.x;
            z = (p->vz >> 9) + D_800A79F0.z;
            obj->unkDC = D_800A31B4[z * 64 + x];
            obj->unkEA = func_8001E9DC(20) + 40;
            obj->unkD4 = 0;
            obj->unkDA = 0;
            if (route->unk0 != 0) {
                route->unk0 = 0;
                func_80024DA8(obj->unk64, D_8007C560[obj->unkF4], 0, 0x52, 4);
            }
            obj->unk10E = 10;
            D_800A317C->func = func_800483C8;
        }
    }
    if ((s16)func_800493D0(obj) != 0 && route->unk0 != 0) {
        route->unk0 = 0;
        func_80024DA8(obj->unk64, D_8007C560[obj->unkF4], 0, 0x52, 8);
    }
    func_80031200((Unk80031200 *)obj);
    func_8003146C((Unk8003146C *)obj);
    obj->unk2 = func_80023E80(obj, (s32 *)&tmp, (s32 *)&tmp);
    func_80031320((Unk80045164 *)obj);
    if (obj->unkBE != 0) {
        if (obj->unkBE < 0) {
            obj->unk158 = 200;
            obj->unkBE = 0;
            D_800A317C->saved = D_800A317C->func;
            D_800A317C->func = func_8003B850;
            return;
        }
        obj->unkF2 -= obj->unkBE;
        if (obj->unkF2 <= 0) {
            D_800A317C->func = func_80039858;
            D_800A61B0[2] = -1;
            if (obj->unk28 == 11) {
                D_800A61B0[3] = -1;
            }
        }
        obj->unkBE = 0;
    }
    func_80049744(obj);
}

extern const s16 D_8007C550[];
s16 func_80043C60(s16 exclude);
void func_80046030(void);

void func_80046598(void) {
    Obj80047314 *obj = (Obj80047314 *)D_800A317C->vals;
    SVECTOR unused[2];

    obj->unk12 = obj->unk112 = obj->unk116 << 9;
    obj->unkDC = func_80043C60(-1);
    obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
    obj->unkE2 = func_8001E9DC(0x14) + 0x14;
    obj->unkE4 = 0;
    if (obj->unk114 != 0) {
        if (obj->unk28 == 11) {
            func_80024DA8(obj->unk64, 0x28, 0, 0xF6, 0);
            obj->unk28 = 7;
        } else {
            func_80024DA8(obj->unk64, D_8007C550[obj->unkF4], 0, 0x52, 0);
        }
    }
    D_800A317C->func = func_80046030;
}

// NON_MATCHING: registers and instruction order throughout, the route copy loop differs (about 100 lines)
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1", func_8004667C);
#else
extern void func_80064088(void);
void func_80046ED4(void);
void func_800487B4(void);
void func_800666C4(void);

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    u8 pad8[2];
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    u8 unk14[0x28];
    u8 pad3C[2];
    s16 unk3E;
} Unk8004667C_Sub2;
void func_8004667C(void) {
    Obj80047314 *obj = (Obj80047314 *)D_800A317C->vals;
    Unk8004667C_Sub2 *sub = (Unk8004667C_Sub2 *)&obj->unk114;
    Unk80056ADC *path = D_801F7D70->unk1C;
    Unk80043CC4 *node;
    Unk8002A35C pos;
    VECTOR unused;
    SVECTOR unused2;
    s32 *hdr;
    u8 *src;
    s16 tmp;
    SVECTOR unused3;
    s16 step;
    s16 wrap;
    s16 a;
    s16 i;
    s16 e;
    s32 dist;

    step = 0;
    func_8003E384((Unk80045164 *)obj);
    func_8002A270((Unk8002A35C *)obj, 4);
    a = sub->unkC;
    dist = func_80043B6C(&pos, obj);
    if (a != 0) {
        sub->unkC = a - 1;
        obj->unk12 = func_80043814(obj->unk12, obj->unk22, 0x80) & 0xFFF;
    } else {
        a = func_80028B04(&pos, (Unk8002A35C *)obj) & 0xFFF;
        obj->unk22 = a;
        obj->unk12 = func_80043814(obj->unk12, a, 0x80) & 0xFFF;
        func_8004916C((Unk80045164 *)obj, dist);
        step = func_80045EF4((Unk80045EF4 *)obj, dist);
    }
    if (obj->unkD4 >= 0x1000) {
        node = &D_800A3084[obj->unkD8];
        if (node->unk18 != 0 && node->unk16 == 0 && dist > 0x80) {
            obj->unkD4 -= step;
            obj->unkDA++;
        } else if (dist > 0x140) {
            obj->unkD4 = 0x1000;
            obj->unkDA++;
        } else {
            obj->unkD4 = 0;
            obj->unkDA = 0;
            wrap = 0;
            if (obj->unkD8 == obj->unkDC) {
                obj->unkE6 += sub->unk4;
                if (obj->unkE6 < 0) {
                    if (sub->unk6 == 0) {
                        obj->unkE6 = 1;
                        sub->unk4 = -sub->unk4;
                    } else {
                        obj->unkE6 = sub->unk12 - 1;
                    }
                    wrap = -1;
                }
                if (obj->unkE6 >= sub->unk12) {
                    if (sub->unk6 == 0) {
                        obj->unkE6 = sub->unk12 - 2;
                        sub->unk4 = -sub->unk4;
                    } else {
                        obj->unkE6 = 0;
                    }
                    wrap = -1;
                }
                obj->unkDC = sub->unk14[obj->unkE6];
                if (wrap == -1 && sub->unk6 == 2) {
                    switch (sub->unkA) {
                    case 0:
                        obj->unk28 = 7;
                        sub->unk0 = 0;
                        sub->unk2 = 0;
                        D_800A317C->func = func_80046030;
                        break;
                    case 1:
                        obj->unk28 = 8;
                        sub->unk2 = 0;
                        sub->unk10 = 0;
                        sub->unk12 = 1;
                        sub->unk0 = (sub->unkE << 9) & 0xFFF;
                        func_80024DA8(obj->unk64, D_8007C550[obj->unkF4], 0, 0x52, 8);
                        D_800A317C->func = func_80046ED4;
                        break;
                    case 2:
                        obj->unk28 = 11;
                        D_800A317C->func = func_80046030;
                        break;
                    case 3:
                        obj->unk28 = 6;
                        D_800A317C->func = func_80064088;
                        break;
                    case 5:
                        obj->unk28 = 2;
                        sub->unk0 = sub->unkE * 30;
                        sub->unk4 = 0;
                        D_800A317C->func = func_80047F7C;
                        break;
                    case 6:
                        obj->unk28 = 3;
                        sub->unk12 = 0;
                        sub->unk0 = sub->unkE * 30;
                        obj->unk152 = obj->unk12;
                        D_800A317C->func = func_800487B4;
                        break;
                    case 7:
                        e = sub->unkE * 2;
                        hdr = (s32 *)D_800A32EC;
                        sub->unk12 = hdr[e + 1];
                        src = D_800A32EC + hdr[e];
                        for (i = 0; i < hdr[e + 1]; i++) {
                            sub->unk14[i] = *src++;
                        }
                        sub->unkA = -1;
                        sub->unkC = 0;
                        sub->unk4 = 1;
                        sub->unk6 = 1;
                        obj->unkE6 = 1;
                        obj->unkDC = sub->unk14[0];
                        break;
                    case 8:
                        obj->unk28 = 0x12;
                        sub->unk0 = 0;
                        sub->unk12 = 0;
                        obj->unk128 = 0;
                        D_800A317C->func = func_800666C4;
                        break;
                    }
                }
            }
            obj->unkD6 = obj->unkD8;
            obj->unkD8 = func_80043770(obj->unkD8, obj->unkDC);
            obj->unkEA = func_8001E9DC(20) + 40;
        }
    }
    if (obj->unk158 == 0 && (s16)func_8004BF0C((Unk8002A35C *)obj) != 0) {
        if ((s16)func_8001E9DC(2) != 0) {
            tmp = 0x2A;
        } else {
            tmp = 0x2B;
        }
        func_80024DA8(obj->unk64, tmp, 0, 0x52, 8);
        D_800A317C->saved = D_800A317C->func;
        D_800A317C->func = func_8004BFB8;
        return;
    }
    if (obj->unk10E == 0) {
        tmp = func_80056B8C((Unk8002A35C *)obj, obj->unk10C);
        if (tmp != -1 && D_801F7D50.unk0 != NULL) {
            void *player = D_801F7D50.unk0->vals;

            obj->unk10E = func_8001E9DC(3) + 5;
            obj->unkEA = func_8001E9DC(20) + 40;
            if ((s16)func_80042DD0(obj, player, 0) != 0) {
                func_800492F8((SVECTOR *)obj);
                obj->unkE4 = -1;
                tmp = -1;
                D_800A317C->func = func_8004566C;
            } else {
                sub->unkC = 20;
                obj->unk10E = sub->unkC + func_8001E9DC(10) + 20;
                obj->unk22 = func_80028B04((Unk8002A35C *)&path->pos[tmp], (Unk8002A35C *)obj);
            }
        }
    } else {
        obj->unk10E--;
    }
    func_800493D0(obj);
    func_80031200((Unk80031200 *)obj);
    func_8003146C((Unk8003146C *)obj);
    obj->unk2 = func_80023E80(obj, (s32 *)&tmp, (s32 *)&tmp);
    func_80031320((Unk80045164 *)obj);
    func_80049064((Unk80045164 *)obj, -1);
    func_80049744(obj);
}
#endif

#ifndef NON_MATCHING
INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", jtbl_8007AE28);
#endif

typedef struct {
    u16 id;
    s16 cur;
    s16 dir;
    u8 pad6[6];
    s16 wait;
    u8 padE[4];
    s16 count;
    u8 nodes[0x20];
} Unk80046D2C_Path;

typedef struct {
    u8 pad0[0xD6];
    s16 unkD6;
    s16 unkD8;
    s16 padDA;
    s16 unkDC;
    s16 padDE;
    s16 padE0;
    s16 unkE2;
    s16 unkE4;
    s16 unkE6;
    u8 padE8[0x2C];
    Unk80046D2C_Path path;
} Unk80046D2C;

extern void func_8004667C(void);

void func_80046D2C(void) {
    Unk80046D2C *obj = (Unk80046D2C *)D_800A317C->vals;
    Unk80046D2C_Path *path = &obj->path;
    s16 off = path->id * 2;
    s16 len = path->id * 2 + 1;
    u8 *src = D_800A32EC;
    s32 *tbl = (s32 *)src;
    s16 i;
    s16 next;

    src += tbl[off];
    path->count = tbl[len];
    for (i = 0; i < ((s32 *)D_800A32EC)[len]; i++) {
        path->nodes[i] = *src++;
    }
    if (path->wait == -1) {
        path->wait = 0;
    } else {
        path->wait *= 30;
    }
    if (path->dir == 1) {
        next = path->cur + 1;
    } else {
        next = path->cur - 1;
    }
    if (next < 0) {
        next = path->count - 1;
    }
    if (next >= path->count) {
        next = 0;
    }
    obj->unkD6 = path->nodes[path->cur];
    obj->unkDC = path->nodes[next];
    obj->unkE6 = next;
    obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
    obj->unkE2 = func_8001E9DC(20) + 20;
    obj->unkE4 = 0;
    D_800A317C->func = func_8004667C;
}

typedef struct {
    s16 heading;
    u8 pad2[0xE];
    s16 angle;
    s16 state;
} Unk80046ED4_Think;

typedef struct {
    Unk8002A35C pos;
    u8 pad6[0xC];
    s16 rotY;
    u8 pad14[0x50];
    Anim anim;
    u8 pad84[0x5E];
    s16 unkE2;
    u8 padE4[0x20];
    s16 unk104;
    s16 unk106;
    s16 unk108;
    u8 pad10A[2];
    s16 unk10C;
    s16 unk10E;
    u8 pad110[4];
    Unk80046ED4_Think th;
    u8 pad128[0x30];
    s16 unk158;
} Unk80046ED4;

extern s16 func_80056B8C(Unk8002A35C *from, s16 range);
extern void func_80044E9C(void);
extern void func_80046ED4(void);

void func_80046ED4(void) {
    Unk80046ED4 *obj = (Unk80046ED4 *)D_800A317C->vals;
    SVECTOR *pts = D_801F7D70->unk1C->pos;
    Unk80046ED4_Think *th;
    Unk8002A35C *target;
    struct Task *t;
    s16 tmp;

    func_8003E384((Unk80045164 *)obj);
    func_8002A270(&obj->pos, 4);
    func_80031200((Unk80031200 *)obj);
    func_8003146C((Unk8003146C *)obj);
    obj->pos.y = func_80023E80(obj, &tmp, &tmp);
    func_80031320((Unk80045164 *)obj);
    th = &obj->th;
    if ((s16)func_800493D0(obj) != 0) {
        obj->unk104 = 0;
        obj->unkE2 = 5;
        obj->unk106 = 0;
        obj->unk108 = 100;
        th->state = 1;
        obj->anim.unk1C = obj->unk104;
        D_800A317C->func = func_80046ED4;
        t = D_800A317C;
        D_800A317C->saved = t->func;
        D_800A317C->func = func_80044E9C;
        return;
    }
    func_80024EF0(&obj->anim);
    if (obj->unk158 == 0 && (s16)func_8004BF0C(&obj->pos) != 0) {
        if ((s16)func_8001E9DC(2) != 0) {
            tmp = 0x2A;
        } else {
            tmp = 0x2B;
        }
        func_80024DA8(&obj->anim, tmp, 0, 0x52, 8);
        D_800A317C->saved = D_800A317C->func;
        D_800A317C->func = func_8004BFB8;
        return;
    }
    switch (th->state) {
    case 0:
        if (obj->unk108 != 0) {
            obj->unk108--;
        } else {
            if (obj->unk104 != obj->unk106) {
                obj->unk104 = func_800437C8(obj->unk104, obj->unk106, 0x40);
            } else {
                obj->unk106 = (func_8001E9DC(3) - 1) << 10;
                obj->unk108 = func_8001E9DC(16) + 16;
            }
            obj->anim.unk1C = obj->unk104;
        }
        if (obj->unk10E == 0) {
            tmp = func_80056B8C(&obj->pos, obj->unk10C);
            if (tmp != -1 && D_801F7D50.unk0 != NULL) {
                target = (Unk8002A35C *)D_801F7D50.unk0->vals;
                if ((s16)func_80042DD0(obj, target, 0) != 0) {
                    th->angle = func_80028B04(target, &obj->pos);
                    obj->unk10E = 30;
                } else {
                    th->angle = func_80028B04((Unk8002A35C *)&pts[tmp], &obj->pos);
                    obj->unk10E = 60;
                }
                th->state = 2;
                obj->unk104 = 0;
                obj->unk106 = 0;
                obj->unk108 = 32;
                obj->anim.unk1C = obj->unk104;
            } else if (obj->rotY != th->heading) {
                th->state = 1;
            }
        }
        break;
    case 1:
        obj->rotY = func_80043814(obj->rotY, th->heading, 0x40);
        if (obj->rotY == th->heading) {
            th->state = 0;
        }
        break;
    case 2:
        obj->rotY = func_80043814(obj->rotY, th->angle, 0x80);
        if (obj->rotY == th->angle) {
            th->state = 0;
        }
        break;
    }
    if (obj->unk10E != 0) {
        obj->unk10E--;
    } else {
        obj->unk10E = func_8001E9DC(4);
    }
    func_80049064((Unk80045164 *)obj, -1);
    func_80049744((Obj80047314 *)obj);
}

void func_80046ED4(void);

void func_80047258(void) {
    Obj80047314 *obj = (Obj80047314 *)D_800A317C->vals;
    SVECTOR unused[2];

    obj->unk126 = 0;
    obj->unk114 <<= 9;
    if (obj->unk116 >= 0) {
        obj->unk116 += 0x10;
    } else {
        obj->unk116 = 0;
    }
    obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
    obj->unkE2 = func_8001E9DC(0x14) + 0x14;
    obj->unkE4 = 0;
    func_80024DA8(obj->unk64, D_8007C550[obj->unkF4], 0, 0x52, 0);
    D_800A317C->func = func_80046ED4;
}

s16 func_80043770(s16, s16);

void func_80047314(void) {
    Obj80047314 *obj = (Obj80047314 *)D_800A317C->vals;
    SVECTOR unused[2];

    obj->unk12 = obj->unk112 = obj->unk116 << 9;
    obj->unkDC = func_80043C60(-1);
    obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
    obj->unkD4 = 0;
    obj->unkDA = func_80043D68(obj->unkD6, obj->unkD8, obj->unkD2);
    obj->unkDE = 0;
    obj->unkE0 = 0;
    obj->unk4C = 0;
    obj->unk4E = 0;
    obj->unk50 = 0;
    obj->unk8 = obj->unk0;
    obj->unkA = obj->unk2;
    obj->unkC = obj->unk4;
    obj->unkE2 = func_8001E9DC(0x14) + 0x14;
    obj->unkE4 = 0;
    func_80021554();
}

s32 func_800473CC(SVECTOR *out, Obj80047314 *obj, SVECTOR *target) {
    s32 dist;
    s32 t;

    out->vx = func_800296F8(obj->unk0, target->vx, obj->unkD4);
    out->vy = func_800296F8(obj->unk2, target->vy, obj->unkD4);
    out->vz = func_800296F8(obj->unk4, target->vz, obj->unkD4);
    dist = func_80043A90(out, (SVECTOR *)obj);
    t = dist * 2;
    out->vx += func_800296F8(obj->unkDE, 0, t);
    out->vz += func_800296F8(obj->unkE0, 0, t);
    return dist;
}

// NON_MATCHING: the obj+0x114 pointer folds back into s0 offsets in ours, and some stores are ordered differently (43 lines)
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1", func_800474AC);
#else
typedef struct Obj800474AC {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 pad6[2];
    s16 unk8;
    s16 unkA;
    s16 unkC;
    u8 padE[4];
    s16 unk12;
    u8 pad14[0xE];
    s16 unk22;
    u8 pad24[4];
    s16 unk28;
    u8 pad2A[0x22];
    s16 unk4C;
    s16 unk4E;
    s16 unk50;
    u8 pad52[0x12];
    u8 unk64[6];
    s16 unk6A;
    u8 pad6C[4];
    u32 unk70;
    u8 pad74[0x4A];
    s16 unkBE;
    u8 padC0[0xA];
    u8 unkCA;
    u8 padCB[9];
    s16 unkD4;
    u8 padD6[6];
    s16 unkDC;
    u8 padDE[8];
    s16 unkE6;
    u8 padE8[2];
    s16 unkEA;
    u8 padEC[6];
    s16 unkF2;
    s16 unkF4;
    u8 padF6[0x1E];
    s16 unk114;
    s16 unk116;
    s16 unk118;
    u8 pad11A[0xA];
    struct Task *unk124;
    s16 unk128;
    s16 unk12A;
    u8 pad12C[0x22];
    s16 unk14E;
    s16 unk150;
    s16 unk152;
    u8 pad154[4];
    s16 unk158;
} Obj800474AC;

extern s16 D_800A61B0[];
extern void func_80045164(void);

typedef struct {
    s16 unk0, unk2, unk4;
    u8 pad6[0xE];
    s16 unk14, unk16;
    u8 pad18[0x22];
    s16 unk3A, unk3C, unk3E;
} Sub800474AC;

void func_800474AC(void) {
    Obj800474AC *obj = (Obj800474AC *)D_800A317C->vals;
    Obj800474AC *lead;
    Sub800474AC *sub;
    Sub800474AC *lsub;
    VECTOR unused;
    SVECTOR unused2;
    SVECTOR pos;
    s32 params[6];
    s16 tmp;
    s16 a;
    s16 mask;
    s16 color;

    sub = (Sub800474AC *)&obj->unk114;
    func_8003E384((Unk80045164 *)obj);
    if (obj->unk124 != NULL) {
        lead = (Obj800474AC *)obj->unk124->vals;
        lsub = (Sub800474AC *)&lead->unk114;
        lsub->unk3E = 0;
        switch (sub->unk16) {
        case 0:
            func_8002A270((Unk8002A35C *)obj, 3);
            if (func_80043A90((SVECTOR *)obj, (SVECTOR *)lead) < 0x180) {
                obj->unkD4 = 0x200;
            } else {
                obj->unkD4 = 0x400;
            }
            func_800473CC(&pos, (Obj80047314 *)obj, (SVECTOR *)lead);
            a = func_80028B04((Unk8002A35C *)&pos, (Unk8002A35C *)obj) & 0xFFF;
            obj->unk22 = a;
            obj->unk12 = func_80043814(obj->unk12, a, 0x80) & 0xFFF;
            if (obj->unkEA != 0) {
                obj->unkEA--;
            }
            if (func_80043A90((SVECTOR *)obj, (SVECTOR *)lead) > 0x600) {
                lsub->unk3E = -1;
            }
            if (obj->unk12 == obj->unk22) {
                obj->unk4C = func_800395C0(obj->unk0, pos.vx);
                obj->unk50 = func_800395C0(obj->unk4, pos.vz);
                obj->unk4E = 0;
                obj->unk0 += obj->unk4C;
                obj->unk4 += obj->unk50;
                obj->unk6A = func_80043A90((SVECTOR *)&obj->unk8, (SVECTOR *)obj) * 4;
                obj->unk8 = obj->unk0;
                obj->unkA = obj->unk2;
                obj->unkC = obj->unk4;
                func_80024EF0((Anim *)obj->unk64);
            }
            if (lead->unkE6 == lsub->unk14 - 1) {
                func_8004379C(lead->unkDC, &pos);
                if (func_8002A35C((Unk8002A35C *)obj, (Unk8002A35C *)&pos) < 0x400) {
                    sub->unk16 = 1;
                    func_80024DA8(obj->unk64, 0xF, 0, 0xA4, 4);
                }
            }
            break;
        case 1:
            func_80024EF0((Anim *)obj->unk64);
            if (obj->unk70 >= 0x400) {
                obj->unk70 = 0x400;
                obj->unk6A = 0;
                sub->unk16++;
            }
            break;
        case 2:
            if (sub->unk4 > 0x100) {
                mask = 8;
                color = 3;
            } else if (sub->unk4 > 0x80) {
                mask = 4;
                color = 6;
            } else {
                mask = 2;
                color = 4;
            }
            if (mask & sub->unk4) {
                func_8002A270((Unk8002A35C *)obj, color);
                lsub->unk3C = color;
            } else {
                lsub->unk3C = -1;
            }
            if (--sub->unk4 < 0) {
                sub->unk4 = 0x1E;
                sub->unk16++;
                obj->unk6A = 0xA4;
            }
            break;
        case 3:
            if (lsub->unk3A != 0) {
                sub->unk16++;
                break;
            }
            func_80031200((Unk80031200 *)obj);
            func_8003146C((Unk8003146C *)obj);
            obj->unk2 = func_80023E80(obj, (s32 *)&tmp, (s32 *)&tmp);
            func_80031320((Unk80045164 *)obj);
            D_800A317C->saved = D_800A317C->func;
            D_800A317C->func = func_80045164;
            return;
        case 4:
            func_8002A270((Unk8002A35C *)obj, 3);
            if (--sub->unk4 < 0) {
                sub->unk0 = 0;
                sub->unk2 = 0;
                sub->unk4 = 0;
                obj->unkD4 = 0x1000;
                obj->unk28 = 7;
                func_80024DA8(obj->unk64, D_8007C560[obj->unkF4], 0, 0xA4, 3);
                D_800A317C->func = func_80046030;
            }
            break;
        case 5:
            sub->unk16 = 0;
            break;
        case 6:
            func_80024DA8(obj->unk64, 0xF, 0, 0xA4, 8);
            sub->unk16 = 1;
            break;
        case 7:
            func_80024DA8(obj->unk64, 0xF, 0, 0xA4, 8);
            sub->unk16 = 1;
            break;
        case 8:
            func_80024DA8(obj->unk64, 0xF, 0, 0xA4, 8);
            sub->unk16 = 1;
            break;
        case 9:
            func_80024DA8(obj->unk64, 0xF, 0, 0xA4, 8);
            sub->unk16 = 4;
            break;
        }
    }
    func_80031200((Unk80031200 *)obj);
    func_8003146C((Unk8003146C *)obj);
    obj->unk2 = func_80023E80(obj, (s32 *)&tmp, (s32 *)&tmp);
    func_80031320((Unk80045164 *)obj);
    if (obj->unk158 == 0 && (s16)func_8004BF0C((Unk8002A35C *)obj) != 0) {
        if ((s16)func_8001E9DC(2) != 0) {
            tmp = 0x2A;
        } else {
            tmp = 0x2B;
        }
        func_80024DA8(obj->unk64, tmp, 0, 0x52, 8);
        sub->unk16 += 5;
        if (obj->unk124 != NULL) {
            ((Obj800474AC *)obj->unk124->vals)->unk152 = -1;
        }
        D_800A317C->saved = D_800A317C->func;
        D_800A317C->func = func_8004BFB8;
        return;
    }
    if (obj->unk124 == NULL) {
        sub->unk0 = 0;
        sub->unk2 = 0;
        sub->unk4 = 0;
        obj->unkD4 = 0x1000;
        obj->unk28 = 7;
        func_80024DA8(obj->unk64, D_8007C560[obj->unkF4], 0, 0xA4, 3);
        D_800A317C->func = func_80046030;
    }
    if (obj->unkBE != 0) {
        if (obj->unkBE < 0) {
            obj->unk158 = 200;
            obj->unkBE = 0;
            if (obj->unk124 != NULL) {
                ((Obj800474AC *)obj->unk124->vals)->unkBE = 0;
            }
            D_800A317C->saved = D_800A317C->func;
            D_800A317C->func = func_8003B850;
            return;
        }
        obj->unkF2 -= obj->unkBE;
        if (obj->unkF2 <= 0) {
            if (D_800A7A20[obj->unkCA].id == D_800A336C) {
                params[0] = 0x36;
                params[1] = 0x3FFF;
                params[2] = 0;
                params[3] = 0x400;
                params[4] = 0;
                params[5] = 1;
                params[3] += D_801C1EF0.unk6;
                func_8004FB78(params);
            }
            D_800A61B0[2] = -1;
            D_800A317C->func = func_80039858;
            return;
        }
        obj->unkBE = 0;
    }
}
#endif

#ifndef NON_MATCHING
INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", jtbl_8007AE50);
#endif

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007AE78);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007AE88);

// NON_MATCHING: registers in the path-table copy and the struct copy loop; the original loads the step offsets with lhu and schedules the unkE6 store later (38 lines)
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1", func_80047B68);
#else
typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    u8 pad8[6];
    s16 unkE;
    struct Task *unk10;
    s16 unk14;
    s16 unk16;
    u8 path[0x20];
    s16 unk38;
    s16 unk3A;
    s16 unk3C;
    s16 unk3E;
    u8 pad40[0x10];
} Unk80047B68_Sub;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 pad6[0xC];
    s16 unk12;
    u8 pad14[0x14];
    s16 unk28;
    u8 pad2A[0x38];
    s16 unk62;
    Anim anim;
    s16 unk84;
    s16 unk86;
    s16 unk88;
    s16 unk8A;
    s16 unk8C;
    u8 pad8E[3];
    u8 unk91;
    u8 pad92[2];
    s16 unk94;
    u8 pad96[2];
    s16 unk98;
    u8 pad9A[0x31];
    u8 unkCB;
    u8 padCC[8];
    s16 unkD4;
    s16 unkD6;
    s16 unkD8;
    u8 padDA[2];
    s16 unkDC;
    u8 padDE[4];
    s16 unkE2;
    s16 unkE4;
    s16 unkE6;
    u8 padE8[0xA];
    s16 unkF2;
    s16 unkF4;
    u8 padF6[0xC];
    s16 unk102;
    u8 pad104[0x10];
    Unk80047B68_Sub sub;
} Obj80047B68;

extern u8 *D_800A32EC;
extern void func_8003A8A4(void);
extern void func_800474AC(void);

void func_80047B68(void) {
    s16 ox;
    s16 oz;
    s16 n;
    s16 ofs;
    s16 cnt;
    Obj80047B68 *obj = (Obj80047B68 *)D_800A317C->vals;
    s16 dx[8] = { 0, -364, -512, -364, 0, 364, 512, 364 };
    s16 dz[8] = { 512, 364, 0, -364, -512, -364, 0, 364 };
    Unk80047B68_Sub *sub = &obj->sub;
    Unk8003BA6C_Task *task;
    Obj80047B68 *child;
    Unk80047B68_Sub *csub;
    Unk800A30B4 *tex;
    u8 *path;
    s32 *src;
    s32 *dst;
    u16 k;
    s16 dir;
    s16 i;

    task = func_80021264(func_8003A8A4, 1, sizeof(Obj80047B68));
    if (task == NULL) {
        func_80021554();
        return;
    }
    child = (Obj80047B68 *)task->data;
    csub = &child->sub;

    if (sub->unk0 == -1) {
        sub->unk16 = 1;
        func_80024DA8(&obj->anim, 0xF, 0, 0xA4, 4);
    } else {
        sub->unk16 = 0;
        n = sub->unk0;
        ofs = n << 1;
        cnt = ofs + 1;
        sub->unk14 = ((s32 *)D_800A32EC)[cnt];
        path = D_800A32EC + ((s32 *)D_800A32EC)[ofs];
        for (i = 0; i < ((s32 *)D_800A32EC)[cnt]; i++) {
            sub->path[i] = *path++;
        }
        obj->unkD6 = sub->path[0];
        obj->unkE6 = 1;
        obj->unkDC = sub->path[1];
    }
    func_8004379C(obj->unkD6, (SVECTOR *)obj);
    sub->unk4 *= 30;
    obj->unkD4 = 0x400;
    obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
    obj->unkE2 = func_8001E9DC(10) + 10;
    obj->unkE4 = 0;

    src = (s32 *)obj;
    dst = (s32 *)child;
    for (k = 0; k < sizeof(Obj80047B68) / 4; k++) {
        *dst++ = *src++;
    }
    sub->unk10 = (struct Task *)task;
    sub->unk3E = 0;
    csub->unk3A = 0;
    csub->unk38 = 0;
    csub->unk3E = 0;
    csub->unk10 = D_800A317C;
    if (sub->unk0 == -1) {
        csub->unk16 = 2;
        csub->unk3C = 3;
        func_80024DA8(&child->anim, 0x1F, 0, 0, 0);
    } else {
        csub->unk16 = 0;
        func_80024DA8(&child->anim, 0x20, 0, 0xA4, 0);
    }

    dir = obj->unk12 >> 9;
    ox = dx[dir];
    oz = dz[dir];
    child->unk28 = 4;
    child->unkF2 = 1;
    child->unk0 += ox;
    child->unk4 += oz;
    child->unk94 += ox;
    child->unk98 += oz;
    child->unk62 = func_8003D890((Unk80045164 *)child);
    child->unk102 = 0;
    child->unkF4 = 0;
    child->unkCB = child->unk62;
    tex = &D_800A30B4[sub->unk2];
    child->unk84 = tex->unk0;
    child->unk86 = tex->unk2;
    child->unk88 = tex->unk4;
    child->unk8A = tex->unk6;
    child->unk8C = tex->unk8;
    child->unk91 = tex->unkA;
    csub->unkE = func_8003A430(child);
    if (sub->unk6 >= 0) {
        sub->unk6 += 16;
        csub->unk4 = sub->unk6;
    } else {
        sub->unk6 = 0;
        csub->unk4 = 0;
    }
    D_800A317C->func = func_800474AC;
}
#endif

extern void func_8004916C(Unk80045164 *obj, s32 dist);

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} Unk80047F7C_Sub;

void func_80047F7C(void) {
    Obj80047314 *obj = (Obj80047314 *)D_800A317C->vals;
    s32 step = 0;
    s32 dist;
    Unk80047F7C_Sub *t;
    Unk80043CC4 *node;
    SVECTOR pos;
    SVECTOR unused[3];
    s16 tmp;
    s16 a;
    struct Task *task;

    func_8003E384((Unk80045164 *)obj);
    func_8002A270((Unk8002A35C *)obj, 4);
    t = (Unk80047F7C_Sub *)&obj->unk114;
    dist = func_80043B6C((Unk8002A35C *)&pos, obj);
    if (t->unk4 == 0) {
        a = func_80028B04((Unk8002A35C *)&pos, (Unk8002A35C *)obj) & 0xFFF;
        obj->unk22 = a;
        obj->unk12 = func_80043814(obj->unk12, a, 0x80) & 0xFFF;
        func_8004916C((Unk80045164 *)obj, dist);
        step = func_80045EF4((Unk80045EF4 *)obj, dist);
    } else {
        func_80024EF0((Anim *)obj->unk64);
    }
    if (obj->unkD4 >= 0x1000) {
        node = &D_800A3084[obj->unkD8];
        if (node->unk18 != 0 && node->unk16 == 0 && dist > 0x80) {
            obj->unkD4 -= step;
            obj->unkDA++;
        } else if (dist > 0x140) {
            obj->unkD4 = 0x1000;
            obj->unkDA++;
        } else {
            obj->unkD4 = 0;
            if ((task = D_801F7D50.unk0) != NULL) {
                obj->unkDC = func_80039458((Unk80045164 *)task->vals);
                if (obj->unkDC == obj->unkD8) {
                    obj->unkDC = func_80043C60(obj->unkDC);
                }
            } else {
                obj->unkDC = func_80043C60(obj->unkD8);
            }
            obj->unkD6 = obj->unkD8;
            obj->unkD8 = func_80043770(obj->unkD8, obj->unkDC);
            obj->unkDA = func_80043D68(obj->unkD6, obj->unkD8, obj->unkD2);
        }
    }
    if ((s16)func_800493D0(obj) != 0 && t->unk4 != 0) {
        t->unk4 = 0;
        func_80024DA8(obj->unk64, D_8007C560[obj->unkF4], 0, 0x52, 8);
    }
    if (t->unk4 == 0) {
        if (--t->unk0 <= 0) {
            t->unk0 = 0;
            t->unk2 = 0;
            t->unk4 = 0;
            D_800A317C->func = func_80046030;
        }
    } else {
        tmp = func_80056B8C((Unk8002A35C *)obj, obj->unk10C);
        if (tmp != -1) {
            t->unk4 = 0;
            func_80024DA8(obj->unk64, D_8007C560[obj->unkF4], 0, 0x52, 8);
        }
    }
    func_80031200((Unk80031200 *)obj);
    func_8003146C((Unk8003146C *)obj);
    obj->unk2 = func_80023E80(obj, &tmp, &tmp);
    func_80031320((Unk80045164 *)obj);
    if (obj->unk158 == 0 && (s16)func_8004BF0C((Unk8002A35C *)obj) != 0) {
        if ((s16)func_8001E9DC(2) != 0) {
            tmp = 0x2A;
        } else {
            tmp = 0x2B;
        }
        func_80024DA8(obj->unk64, tmp, 0, 0x52, 8);
        D_800A317C->saved = D_800A317C->func;
        D_800A317C->func = func_8004BFB8;
        return;
    }
    func_80049064((Unk80045164 *)obj, -1);
}

void func_80047F7C(void);

void func_800482FC(void) {
    Obj80047314 *obj = (Obj80047314 *)D_800A317C->vals;

    obj->unk116 = 0;
    obj->unk114 *= 30;
    if (obj->unk118 > 0) {
        func_80024DA8(obj->unk64, D_8007C550[obj->unkF4], 0, 0x52, 0);
    } else {
        obj->unk118 = 0;
    }
    obj->unkDC = func_80043C60(obj->unkD6);
    obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
    obj->unkE2 = func_8001E9DC(0x14) + 0x14;
    obj->unkE4 = 0;
    D_800A317C->func = func_80047F7C;
}

extern s16 func_80056B8C(Unk8002A35C *from, s16 range);

extern void func_8004566C(void);

void func_800483C8(void) {
    Obj80047314 *obj = (Obj80047314 *)D_800A317C->vals;
    SVECTOR *pts = (SVECTOR *)D_801F7D70->unk1C;
    Unk80043CC4 *node;
    Unk8002A35C *target;
    SVECTOR *p;
    s32 dist;
    SVECTOR pos;
    SVECTOR unused[3];
    s32 step;
    s16 a;
    s16 x;
    s16 z;
    s16 tmp;

    func_8003E384((Unk80045164 *)obj);
    func_8002A270((Unk8002A35C *)obj, 4);
    dist = func_80043B6C((Unk8002A35C *)&pos, obj);
    a = func_80028B04((Unk8002A35C *)&pos, (Unk8002A35C *)obj) & 0xFFF;
    obj->unk22 = a;
    obj->unk12 = func_80043814(obj->unk12, a, 0x80) & 0xFFF;
    func_8004916C((Unk80045164 *)obj, dist);
    step = func_80045EF4((Unk80045EF4 *)obj, dist);
    if (obj->unkD4 >= 0x1000) {
        node = &D_800A3084[obj->unkD8];
        if (node->unk18 != 0 && node->unk16 == 0 && dist > 0x80) {
            obj->unkD4 -= step;
            obj->unkDA++;
        } else if (dist > 0x140) {
            obj->unkD4 = 0x1000;
            obj->unkDA++;
        } else {
            obj->unkD4 = 0;
            if (obj->unkD8 == obj->unkDC) {
                obj->unkEA = func_8001E9DC(20) + 40;
                if (obj->unk28 == 7) {
                    obj->unkDC = func_80043C60(obj->unkD8);
                    obj->unkD4 = 0;
                    D_800A317C->func = func_80046030;
                }
            }
            obj->unkD6 = obj->unkD8;
            obj->unkD8 = func_80043770(obj->unkD8, obj->unkDC);
        }
    }
    if (obj->unk10E != 0) {
        obj->unk10E--;
    } else {
        tmp = func_80056B8C((Unk8002A35C *)obj, obj->unk10C);
        if (tmp != -1) {
            p = &pts[tmp];
            x = (p->vx >> 9) + D_800A79F0.x;
            z = (p->vz >> 9) + D_800A79F0.z;
            obj->unkDC = D_800A31B4[z * 64 + x];
            obj->unkD4 = 0;
            obj->unkD6 = obj->unkD8;
            obj->unkD8 = func_80043770(obj->unkD8, obj->unkDC);
        }
        obj->unk10E = func_8001E9DC(10) + 10;
    }
    obj->unkE2--;
    if (D_801F7D50.unk0 == NULL) {
        obj->unkE2 = 1;
    }
    if (obj->unkE2 < 0) {
        target = (Unk8002A35C *)D_801F7D50.unk0->vals;
        obj->unkE2 = func_8001E9DC(10) + 10;
        tmp = func_80028B04(target, (Unk8002A35C *)obj);
        tmp = (s16)((tmp - (obj->unk12 + obj->unk104)) << 4) >> 4;
        if (ABS(tmp) < obj->unk10A && (s16)func_80042DD0(obj, target, 0) != 0) {
            obj->unkE4 = -1;
            D_800A317C->func = func_8004566C;
        }
    }
    func_80031200((Unk80031200 *)obj);
    func_8003146C((Unk8003146C *)obj);
    obj->unk2 = func_80023E80(obj, &tmp, &tmp);
    func_80031320((Unk80045164 *)obj);
    if (obj->unk158 == 0 && (s16)func_8004BF0C((Unk8002A35C *)obj) != 0) {
        if ((s16)func_8001E9DC(2) != 0) {
            tmp = 0x2A;
        } else {
            tmp = 0x2B;
        }
        func_80024DA8(obj->unk64, tmp, 0, 0x52, 8);
        D_800A317C->saved = D_800A317C->func;
        D_800A317C->func = func_8004BFB8;
        return;
    }
    func_80049064((Unk80045164 *)obj, -1);
}

extern void func_80044E9C(void);

typedef struct {
    s16 timer;
    u8 pad2[0xE];
    s16 angle;
    s16 state;
    u8 pad14[0x2A];
    s16 heading;
} Unk800487B4_Sub;

typedef struct {
    Unk8002A35C pos;
    u8 pad6[0xC];
    s16 rotY;
    u8 pad14[0x14];
    s16 unk28;
    u8 pad2A[0x3A];
    Anim anim;
    u8 pad84[0x5E];
    s16 unkE2;
    u8 padE4[0x20];
    s16 unk104;
    s16 unk106;
    s16 unk108;
    u8 pad10A[2];
    s16 unk10C;
    s16 unk10E;
    u8 pad110[4];
    union {
        Unk800487B4_Sub sub;
        u8 bytes[16];
    } u;
    u8 pad154[4];
    s16 unk158;
} Unk800487B4;

void func_800487B4(void) {
    Unk800487B4 *obj = (Unk800487B4 *)D_800A317C->vals;
    SVECTOR *pts = (SVECTOR *)D_801F7D70->unk1C;
    Unk800487B4_Sub *sub;
    s16 tmp;

    func_8003E384((Unk80045164 *)obj);
    func_8002A270(&obj->pos, 4);
    func_80031200((Unk80031200 *)obj);
    func_8003146C((Unk8003146C *)obj);
    obj->pos.y = func_80023E80(obj, &tmp, &tmp);
    func_80031320((Unk80045164 *)obj);
    sub = &obj->u.sub;
    if (obj->unk158 == 0 && (s16)func_8004BF0C(&obj->pos) != 0) {
        if ((s16)func_8001E9DC(2) != 0) {
            tmp = 0x2A;
        } else {
            tmp = 0x2B;
        }
        func_80024DA8(&obj->anim, tmp, 0, 0x52, 8);
        D_800A317C->saved = D_800A317C->func;
        D_800A317C->func = func_8004BFB8;
        return;
    }
    if ((s16)func_800493D0(obj) != 0) {
        obj->unk104 = 0;
        obj->unkE2 = 5;
        obj->unk106 = 0;
        obj->unk108 = 100;
        obj->anim.unk1C = obj->unk104;
        sub->state = 1;
        D_800A317C->func = func_800487B4;
        D_800A317C->saved = D_800A317C->func;
        D_800A317C->func = func_80044E9C;
        return;
    }
    switch (sub->state) {
    case 0:
        if (obj->unk108 != 0) {
            obj->unk108--;
        } else {
            if (obj->unk104 != obj->unk106) {
                obj->unk104 = func_800437C8(obj->unk104, obj->unk106, 0x40);
            } else {
                obj->unk106 = (func_8001E9DC(3) - 1) << 10;
                obj->unk108 = func_8001E9DC(16) + 16;
            }
            obj->anim.unk1C = obj->unk104;
        }
        if (obj->unk10E == 0) {
            tmp = func_80056B8C(&obj->pos, obj->unk10C);
            if (tmp != -1) {
                obj->unk10E = 100;
                sub->angle = func_80028B04((Unk8002A35C *)&pts[tmp], &obj->pos);
                sub->state = 2;
                obj->unk104 = 0;
                obj->unk106 = 0;
                obj->unk108 = 32;
                obj->anim.unk1C = obj->unk104;
            } else if (obj->rotY != sub->heading) {
                sub->state = 1;
            }
        }
        break;
    case 1:
        obj->rotY = func_80043814(obj->rotY, sub->heading, 0x40);
        if (obj->rotY == sub->heading) {
            sub->state = 0;
        }
        break;
    case 2:
        obj->rotY = func_80043814(obj->rotY, sub->angle, 0x80);
        if (obj->rotY == sub->angle) {
            sub->state = 0;
        }
        break;
    }
    if (obj->unk10E != 0) {
        obj->unk10E--;
    } else {
        obj->unk10E = func_8001E9DC(4);
    }
    if (sub->timer != 0) {
        sub->timer--;
    } else {
        obj->unk28 = 7;
        for (tmp = 0; tmp < 16; tmp++) {
            obj->u.bytes[tmp] = 0;
        }
        obj->unk104 = 0;
        obj->anim.unk1C = 0;
        D_800A317C->func = func_80046030;
    }
    func_80049064((Unk80045164 *)obj, -1);
    func_80049744((Obj80047314 *)obj);
}

void func_800487B4();

void func_80048B50(void) {
    Obj80047314 *obj = (Obj80047314 *)D_800A317C->vals;

    obj->unk126 = 0;
    obj->unk152 = obj->unk12;
    obj->unk114 *= 30;
    obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
    obj->unkE2 = func_8001E9DC(0x14) + 0x14;
    obj->unkE4 = 0;
    D_800A317C->func = func_800487B4;
}

s16 func_80048BD4(Unk80045164 *obj) {
    Unk8002A35C out;
    s32 params[6];
    SVECTOR unused;
    Unk8002A35C *target;
    s16 angle;

    if (obj->unkF0 != 0) {
        return 0;
    }
    if (D_801F7D50.unk0 == NULL) {
        angle = 0;
    } else {
        target = (Unk8002A35C *)D_801F7D50.unk0->vals;
        D_800A34B4.vx = target->x;
        D_800A34B4.vy = target->y;
        D_800A34B4.vz = target->z;
        func_80028E14((Unk8002A35C *)&D_800A34B4, &obj->pos, &out);
        angle = -out.x;
    }
    obj->unk156 = -1;
    switch (obj->unkF4) {
    case 1:
        params[0] = 6;
        params[1] = func_80050974((SVECTOR *)obj, 0x3FFF);
        params[2] = func_800508F0((SVECTOR *)obj) * 4;
        params[3] = 0x400;
        params[4] = 0;
        params[5] = 0;
        func_8004FB78(params);
        func_80056ADC((SVECTOR *)obj, 0x800);
        func_800369FC((Unk800369FC *)obj, 1, 0, 0, angle);
        return -1;
    case 3:
        params[0] = 8;
        params[1] = func_80050974((SVECTOR *)obj, 0x3FFF);
        params[2] = func_800508F0((SVECTOR *)obj) * 4;
        params[3] = 0x400;
        params[4] = 0;
        params[5] = 0;
        func_8004FB78(params);
        func_80056ADC((SVECTOR *)obj, 0xA00);
        func_800369FC((Unk800369FC *)obj, 1, 0, 0, angle);
        obj->unkF0 = 1;
        return -1;
    case 2:
        params[0] = 7;
        params[1] = func_80050974((SVECTOR *)obj, 0x3FFF);
        params[2] = func_800508F0((SVECTOR *)obj) * 4;
        params[3] = 0x400;
        params[4] = 0;
        params[5] = 0;
        func_8004FB78(params);
        func_80056ADC((SVECTOR *)obj, 0xA00);
        func_800369FC((Unk800369FC *)obj, 1, 0x40, 0, angle);
        func_800369FC((Unk800369FC *)obj, 1, 0x40, 0, angle);
        func_800369FC((Unk800369FC *)obj, 1, 0x40, 0, angle);
        func_800369FC((Unk800369FC *)obj, 1, 0x40, 0, angle);
        func_800369FC((Unk800369FC *)obj, 1, 0x40, 0, angle);
        func_800369FC((Unk800369FC *)obj, 1, 0x40, 0, angle);
        func_800369FC((Unk800369FC *)obj, 1, 0x40, 0, angle);
        func_800369FC((Unk800369FC *)obj, 1, 0x40, 0, angle);
        obj->unkF0 = 10;
        return -1;
    case 4:
        params[0] = 9;
        params[1] = func_80050974((SVECTOR *)obj, 0x3FFF);
        params[2] = func_800508F0((SVECTOR *)obj) * 4;
        params[3] = 0x400;
        params[4] = 0;
        params[5] = 0;
        func_8004FB78(params);
        func_80056ADC((SVECTOR *)obj, 0xC00);
        func_800369FC((Unk800369FC *)obj, 2, 0, 0, angle);
        obj->unkF0 = 2;
        return -1;
    case 5:
        params[0] = 7;
        params[1] = func_80050974((SVECTOR *)obj, 0x3FFF);
        params[2] = func_800508F0((SVECTOR *)obj) * 4;
        params[3] = 0x400;
        params[4] = 0;
        params[5] = 0;
        func_8004FB78(params);
        func_80056ADC((SVECTOR *)obj, 0xC00);
        func_800369FC((Unk800369FC *)obj, 3, 0, -1, angle);
        obj->unkF0 = 30;
        return -1;
    case 6:
        params[0] = 10;
        params[1] = func_80050974((SVECTOR *)obj, 0x3FFF);
        params[2] = func_800508F0((SVECTOR *)obj) * 4;
        params[3] = 0x400;
        params[4] = 0;
        params[5] = 0;
        func_8004FB78(params);
        func_80056ADC((SVECTOR *)obj, 0xE00);
        func_800369FC((Unk800369FC *)obj, 3, 0, 0, angle);
        obj->unkF0 = 4;
        return -1;
    }
    return -1;
}


INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007AEB0);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007AEC0);

extern s16 D_800A336C;
extern s16 D_800A61B0[];
extern void func_80039858(void);
extern void func_8003B850(void);
extern void func_80049820(u32);

void func_80049064(Unk80045164 *obj, s16 flag) {
    s16 hit = obj->unk94.f2A;
    void (*prev)(void);

    if (hit == 0) {
        return;
    }
    if (hit < 0) {
        obj->unk158 = 200;
        if (flag != 0) {
            obj->unk94.f2A = 0;
            prev = D_800A317C->func;
            D_800A317C->func = func_8003B850;
            D_800A317C->saved = prev;
            return;
        }
    } else {
        obj->unkF2 -= hit;
        if (obj->unkF2 <= 0) {
            if (D_800A7A20[obj->unkCA].id == D_800A336C) {
                func_80049820(5000);
            } else {
                func_80049820(5);
            }
            D_800A61B0[2] = -1;
            D_800A317C->func = func_80039858;
            return;
        }
        if (obj->unk158 != 0) {
            obj->unk158 = 0;
        }
    }
    obj->unk94.f2A = 0;
}

extern s16 func_80039458(Unk80045164 *obj);
extern void func_800495F8(void);

void func_8004916C(Unk80045164 *obj, s32 dist) {
    s16 prev;

    if (obj->unkEA != 0) {
        obj->unkEA--;
    }
    if ((dist > 0x600 && obj->unkEA == 0) || (obj->unkDA > obj->unk160 && obj->unkEA == 0)) {
        obj->unkEA = func_8001E9DC(0x14) + 0x32;
        obj->unkD4 = 0;
        obj->unkDA = 0;
        obj->unk160 = func_8001E9DC(0x14) + 0x5A;
        prev = obj->unkD6;
        obj->unkD6 = func_80039458(obj);
        obj->unkD8 = func_80043770(obj->unkD6, func_80043CC4(obj->unkD6));
        if (prev == obj->unk162 && obj->unkD6 == prev) {
            if (++obj->unkE8 >= 2) {
                func_80024DA8(&obj->anim, D_8007C550[obj->unkF4], 0, 0x52, 8);
                obj->unkE8 = func_8001E9DC(0x3C) + 0xF;
                obj->unk94.f18 = 100;
                D_800A317C->saved = D_800A317C->func;
                D_800A317C->func = func_800495F8;
                return;
            }
        }
        obj->unk162 = prev;
    }
}

extern s16 D_800A322C;
extern s16 D_801C1EF6;

void func_800492F8(SVECTOR *pos) {
    s32 params[6];

    if (D_800A322C == 0 || --D_800A322C == 0) {
        params[0] = (s16)func_8001E9DC(2) + 0x39;
        params[1] = func_80050974(pos, 0x3FFF);
        params[2] = func_800508F0(pos) * 4;
        params[3] = (s16)func_8001E9DC(0x100) + 0x380;
        params[3] += D_801C1EF6;
        params[4] = 0;
        params[5] = 1;
        func_8004FB78(params);
        D_800A322C = func_8001E9DC(4);
    }
}

typedef struct {
    Unk8002A35C pos;
    u8 pad6[0xC];
    u16 unk12;
    u8 pad14[0x14];
    s16 unk28;
    u8 pad2A[0xB8];
    s16 unkE2;
    s16 unkE4;
    u8 padE6[0x1E];
    u16 unk104;
    u8 pad106[4];
    s16 unk10A;
    u8 pad10C[0x1C];
    s16 unk128;
    u8 pad12A[0x2A];
    s16 unk154;
} Unk800493D0;

extern s16 func_80042DD0();
extern void func_8004566C(void);

s32 func_800493D0(Unk800493D0 *obj) {
    Unk8002A35C *target;
    s32 angle;

    if (D_801F7D50.unk0 != NULL) {
        target = (Unk8002A35C *)D_801F7D50.unk0->vals;
        if (--obj->unkE2 >= 0) {
            return 0;
        }
        obj->unkE2 = func_8001E9DC(10) + 10;
        if (obj->unk154 != 0 && obj->unk28 != 0x12) {
            return 0;
        }
        if (obj->unk28 == 0x12) {
            target = (Unk8002A35C *)D_801C08F8[obj->unk128];
        }
        angle = (func_80028B04(target, &obj->pos) - (obj->unk12 + obj->unk104)) << 20 >> 20;
        if (ABS(angle) < obj->unk10A) {
            if (func_80042DD0(obj, target, 0) == 0) {
                return 0;
            }
            func_800492F8((SVECTOR *)obj);
            obj->unkE4 = -1;
            D_800A317C->func = func_8004566C;
            return -1;
        }
    }
    return 0;
}

typedef struct {
    Unk80043930 pos;
    u8 pad6[0x5C];
    s16 unk62;
} Unk80049510;

s32 func_80049510(Unk80049510 *self) {
    Unk80041178List *list = D_801F7D28->list;
    Unk80043930 *ref;
    Unk80041178 *obj;
    s16 i;

    if (D_801F7D50.unk0 == NULL) {
        return 0;
    }
    ref = (Unk80043930 *)D_801F7D50.unk0->vals;
    func_8002A35C((Unk8002A35C *)ref, (Unk8002A35C *)self);
    for (i = 0; i < list->count; i++) {
        obj = list->entries[i].obj;
        if (((u8 *)obj)[0x37] != self->unk62 && func_80043930(&self->pos, ref, (Unk80043930 *)obj) < 0x400) {
            return -1;
        }
    }
    return 0;
}

extern const s16 D_8007C560[];

void func_800495F8(void) {
    Unk80045164 *obj = (Unk80045164 *)D_800A317C->vals;
    Anim *anim;
    s32 tmp;

    func_8003E384(obj);
    obj->pos.y = func_80023E80(obj, &tmp, &tmp);
    func_80031200((Unk80031200 *)obj);
    func_8003146C((Unk8003146C *)obj);
    obj->pos.y = func_80023E80(obj, &tmp, &tmp);
    func_8002A270(&obj->pos, obj->unk28 != 4 ? 4 : 0);
    anim = &obj->anim;
    func_80024EF0(anim);
    func_80031320(obj);
    if (obj->unk158 == 0 && (s16)func_8004BF0C(&obj->pos) != 0) {
        obj->unkE8 = 0;
        func_80024DA8(anim, D_8007C560[obj->unkF4], 0, 0x52, 8);
        obj->unk94.f18 = 200;
        D_800A317C->func = D_800A317C->saved;
    } else if (obj->unk94.f2A != 0) {
        obj->unkE8 = 0;
        func_80024DA8(&obj->anim, D_8007C560[obj->unkF4], 0, 0x52, 8);
        obj->unk94.f18 = 200;
        D_800A317C->func = D_800A317C->saved;
    } else if (--obj->unkE8 == 0) {
        func_80024DA8(&obj->anim, D_8007C560[obj->unkF4], 0, 0x52, 8);
        obj->unk94.f18 = 200;
        D_800A317C->func = D_800A317C->saved;
    }
}

extern s16 D_800A3274;
extern const s16 D_8007C560[];
void func_80047F7C(void);

void func_80049744(Obj80047314 *obj) {
    if (D_800A3274 >= 600) {
        obj->unk28 = 2;
        obj->unk114 = 0x7D00;
        obj->unk116 = 0;
        obj->unk118 = 0;
        if ((u16)obj->unk66 != (u16)D_8007C560[obj->unkF4]) {
            func_80024DA8(obj->unk64, D_8007C560[obj->unkF4], 0, 0x52, 8);
        }
        obj->unkDC = func_80043C60(obj->unkD6);
        obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
        obj->unkE2 = func_8001E9DC(0x14) + 0x14;
        obj->unkE4 = 0;
        obj->unk104 = 0;
        obj->unk80 = 0;
        D_800A317C->func = func_80047F7C;
    }
}


void func_80049820(u32 arg0) {
    D_801D2068.unk0[1] += arg0;
}

void func_8004983C(void) {
    s32 step;

    if (D_801D2068.unk0[1] != 0) {
        step = D_801D2068.unk0[1] / 2;
        if (step == 0) {
            step = D_801D2068.unk0[1] > 0 ? 1 : -1;
        }
        D_801D2068.unk0[0] += step;
        D_801D2068.unk0[1] -= step;
        if (D_801D2068.unk0[0] < 0) {
            D_801D2068.unk0[0] = 0;
            D_801D2068.unk0[1] = 0;
        }
    }
}

typedef struct {
    u8 pad[0x44];
    s16 unk44;
} Unk800498B0_Data;

extern void func_80049C9C();
extern s16 D_800A315C;

void func_800498B0(void) {
    Unk800498B0_Data *data;

    data = (Unk800498B0_Data *)func_80021264(func_80049C9C, 1, 0x48)->data;
    if (D_800A315C != 0) {
        D_801D2068.unk0[0] = 0;
        D_801D2068.unk8[0] = 0;
        D_801D2068.unk8[1] = 0;
        D_801D2068.unk8[2] = 0;
        D_801D2068.unk8[3] = 0;
        D_801D2068.unk2E.unkC = 12;
        D_801D2068.unk2E.unk8 = 1;
        D_801D2068.unk2E.unkA = 15;
        D_801D2068.unk2E.unk0 = 0;
        D_801D2068.unk2E.unk6 = 2;
        D_801D2068.unk2E.unk10 = 2;
        D_801D2068.unk2E.unk12 = 0;
        D_801D2068.unk2E.unk14 = 0;
    }
    D_801D2068.unk2E.unk2 = 0;
    D_801D2068.unk2E.unk4 = 0x40;
    D_801D2068.unk0[1] = 0;
    D_801D2068.unk10.count = 0;
    D_801D2068.unk10.idx = 0;
    D_801D2068.unk10.unk4 = 0;
    D_801D2068.unk2E.unkE = 0;
    data->unk44 = 15;
}

typedef struct {
    u8 addr[3];
    u8 len;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 r1, g1, b1, p1;
    s16 x1, y1;
} Unk800499A4_Line;

void func_800499A4(u8 *c0, u8 *c1) {
    Unk800499A4_Line *p = D_800A3374;
    u32 *ot;
    s16 y = 0x25;

    p->x0 = 0x2C;
    p->y0 = y;
    p->x1 = 0x32;
    p->y1 = y + 6;
    p->r0 = c0[0];
    p->g0 = c0[1];
    p->b0 = c0[2];
    p->r1 = c1[0];
    p->g1 = c1[1];
    p->b1 = c1[2];
    p->len = 4;
    p->code = 0x50;
    ot = D_800A32E4 + D_800A3104;
    if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
        AddPrim(ot, p++);
    }
    p->x0 = 0x2D;
    p->y0 = y;
    p->x1 = 0x33;
    p->y1 = y + 6;
    p->r0 = c0[0];
    p->g0 = c0[1];
    p->b0 = c0[2];
    p->r1 = c1[0];
    p->g1 = c1[1];
    p->b1 = c1[2];
    p->len = 4;
    p->code = 0x50;
    ot = D_800A32E4 + D_800A3104;
    if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
        AddPrim(ot, p++);
    }
    p->x0 = 0x32;
    p->y0 = y;
    p->x1 = 0x2C;
    p->y1 = y + 6;
    p->r0 = c0[0];
    p->g0 = c0[1];
    p->b0 = c0[2];
    p->r1 = c1[0];
    p->g1 = c1[1];
    p->b1 = c1[2];
    p->len = 4;
    p->code = 0x50;
    ot = D_800A32E4 + D_800A3104;
    if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
        AddPrim(ot, p++);
    }
    p->x0 = 0x33;
    p->y0 = y;
    p->x1 = 0x2D;
    p->y1 = y + 6;
    p->r0 = c0[0];
    p->g0 = c0[1];
    p->b0 = c0[2];
    p->r1 = c1[0];
    p->g1 = c1[1];
    p->b1 = c1[2];
    p->len = 4;
    p->code = 0x50;
    ot = D_800A32E4 + D_800A3104;
    if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
        AddPrim(ot, p++);
    }
    D_800A3374 = p;
}

// NON_MATCHING: registers, instruction order and stack layout throughout; the original reaches D_801D2068.unk2E..D_801D2068.unk2E.unkE through one base register
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1", func_80049C9C);
#else
/* A texture entry: 44 bytes, clut at +2 and tpage at +6. */
typedef struct {
    u16 unk0;
    u16 clut;
    u16 unk4;
    u16 tpage;
    u8 pad8[0x24];
} Unk800A3154_Tex;

extern u8 D_800A2ACC[], D_800A2AD0[];
extern s16 D_80080D38[][4];
extern s16 D_80080CD8[];
extern void func_800547B0(short x, short y, int value, int d, int a, int b, int c);
void func_800546EC(short x, short y, unsigned int value, int d, int a, int b, int c, short len);

void func_80049C9C(void) {
    s16 pos[4][2] = { { 10, 10 }, { 26, 10 }, { 10, 26 }, { 26, 26 } };
    s16 uv[4][2] = { { 0x60, 0x80 }, { 0x70, 0x80 }, { 0x60, 0x90 }, { 0x70, 0x90 } };
    u8 c0[4] = { 0xC0, 0xC0, 0xFF, 0 };
    u8 c1[4] = { 0x10, 0x10, 0xC0, 0 };
    Unk800498B0_Data *data;
    Unk8005B554 *player;
    Unk800A3154_Tex *tex;
    Unk80029944_FT4 *p;
    s16 r, g, b;
    s16 i, n, idx;
    s16 x, y, u, v;
    s32 s, c, a;
    SVECTOR unused;

    data = (Unk800498B0_Data *)D_800A317C->vals;
    if (D_801F7D50.unk0 == NULL) {
        return;
    }
    player = (Unk8005B554 *)D_801F7D50.unk0->vals;
    D_801D2068.unk2E.unk2 += D_801D2068.unk2E.unk4;
    if (D_801D2068.unk2E.unk2 >= 0xFFF) {
        D_801D2068.unk2E.unk2 = 0xFFF;
        D_801D2068.unk2E.unk4 = -D_801D2068.unk2E.unk4;
    }
    if (D_801D2068.unk2E.unk2 <= 0) {
        D_801D2068.unk2E.unk2 = 0;
        D_801D2068.unk2E.unk4 = -D_801D2068.unk2E.unk4;
    }
    if (D_800A315C != 0) {
        return;
    }
    func_800499A4(D_800A2ACC, D_800A2AD0);
    func_800547B0(0x3C, 0x22, D_801D2068.unk2E.unk6 < 0 ? 0 : D_801D2068.unk2E.unk6, 0x600, 0x300, (int)D_800A2ACC, (int)D_800A2AD0);
    if (D_801D2068.unk2E.unkE != 0) {
        D_801D2068.unk2E.unkE--;
    }
    tex = (Unk800A3154_Tex *)D_800A3154;
    p = D_800A3374;
    if (player->unk100 != 0 || D_801D2068.unk2E.unk0 != 0) {
        p->u0 = 0xC0;
        p->u2 = 0xC0;
        p->u1 = 0xE0;
        p->u3 = 0xE0;
        p->v0 = 0x20;
        p->v1 = 0x20;
        p->v2 = 0x40;
        p->v3 = 0x40;
        p->x0 = 6;
        p->x2 = 6;
        p->x1 = 0x2E;
        p->x3 = 0x2E;
        p->y0 = 0xF;
        p->y1 = 0xF;
        p->y2 = 0x37;
        p->y3 = 0x37;
        p->tpage = tex[14].tpage;
        p->clut = tex[14].clut;
        setPolyFT4(p);
        r = func_800296F8(0xFF, 0, player->unk100 * 0x333);
        g = func_800296F8(0, 0xFF, player->unk100 * 0x333);
        if (player->unk100 == 0) {
            r = 0;
            g = 0;
        }
        b = 0;
        if (D_801D2068.unk2E.unk0 != 0) {
            r = func_800296F8(r, 0xFF, D_801D2068.unk2E.unk0 << 9);
            g = func_800296F8(g, 0xFF, D_801D2068.unk2E.unk0 << 9);
            b = D_801D2068.unk2E.unk0 << 5;
            D_801D2068.unk2E.unk0--;
        }
        p->r0 = r;
        p->g0 = g;
        p->b0 = b;
        setSemiTrans(p, 1);
        addPrim(D_800A32E4, p);
        p++;
    }
    if (player->unkF2 != 0 || (data->unk44 & 4)) {
        for (i = 0; i < 4; i++) {
            n = D_80080D38[player->unkF2][i];
            x = pos[i][0];
            y = pos[i][1];
            u = uv[i][0];
            v = uv[i][1];
            p->x0 = p->x2 = x;
            p->x1 = p->x3 = x + 16;
            p->v0 = p->v1 = v;
            p->v2 = p->v3 = v + 16;
            p->y0 = p->y1 = y + 8;
            p->y2 = p->y3 = y + 24;
            p->u0 = p->u2 = u + (n << 5);
            p->u1 = p->u3 = u + (n << 5) + 16;
            p->tpage = tex[35 + n].tpage;
            p->clut = tex[35 + n].clut;
            setlen(p, 9);
            setcode(p, 0x2D);
            addPrim(D_800A32E4, p);
            p++;
        }
    }
    if (player->unkF2 != 0) {
        data->unk44 = 15;
    } else if (--data->unk44 < 0) {
        data->unk44 = 15;
    }
    D_800A3374 = p;

    func_800547B0(0x124, 0x22, D_800A3054, 0x600, 0x280, (int)D_800A2A30, (int)D_800A2A3C);
    p = D_800A3374;
    p->u0 = p->u2 = 0;
    p->u1 = p->u3 = 0x20;
    p->v0 = p->v1 = 0x80;
    p->v2 = p->v3 = 0xA0;
    p->x0 = p->x2 = 0xFE;
    p->x1 = p->x3 = 0x118;
    p->y0 = p->y1 = 0x14;
    p->y2 = p->y3 = 0x30;
    p->tpage = tex[32].tpage;
    p->clut = tex[32].clut;
    setlen(p, 9);
    setcode(p, 0x2D);
    addPrim(&D_800A32E4[1], p);
    p++;
    p->x0 = p->x2 = 0x118;
    p->x1 = p->x3 = 0x132;
    p->u0 = p->u2 = 0x20;
    p->u1 = p->u3 = 0x40;
    p->v0 = p->v1 = 0x80;
    p->v2 = p->v3 = 0xA0;
    p->y0 = p->y1 = 0x14;
    p->y2 = p->y3 = 0x30;
    p->tpage = tex[33].tpage;
    p->clut = tex[33].clut;
    setlen(p, 9);
    setcode(p, 0x2D);
    addPrim(&D_800A32E4[1], p);
    p++;
    D_800A3374 = p;

    c0[0] = func_800296F8(0xC0, 0x10, D_801D2068.unk2E.unk2);
    c0[1] = func_800296F8(0xC0, 0x10, D_801D2068.unk2E.unk2);
    c0[2] = func_800296F8(0xFF, 0xC0, D_801D2068.unk2E.unk2);
    c1[0] = func_800296F8(0x10, 0xC0, D_801D2068.unk2E.unk2);
    c1[1] = func_800296F8(0x10, 0xC0, D_801D2068.unk2E.unk2);
    c1[2] = func_800296F8(0xC0, 0xFF, D_801D2068.unk2E.unk2);
    func_800546EC(0xA0, 0x22, D_801D2068.unk0[0], 0x600, 0x4B0, (int)c0, (int)c1, 8);

    p = D_800A3374;
    if (D_801D2068.unk10.count == 0) {
        return;
    }
    n = D_801D2068.unk10.count;
    if (n >= 6) {
        n = 5;
    }
    idx = D_801D2068.unk10.idx;
    if (n != 0) {
        do {
            a = D_80080CD8[idx];
            s = (D_800854C0[(a + 0x200) & 0xFFF] * 5) >> 10;
            c = (D_800854C0[(a + 0x600) & 0xFFF] * 5) >> 10;
            if (D_801D2068.unk10.log[idx][1] != 0) {
                p->u1 = p->u3 = 0x40;
                p->u0 = p->u2 = 0x60;
                p->v0 = p->v1 = 0x80;
                p->v2 = p->v3 = 0xA0;
                p->x3 = 0x108 - s;
                p->x2 = 0x108 + c;
                p->x1 = 0x108 - c;
                p->x0 = 0x108 + s;
                p->y3 = 0x22 + c;
                p->y2 = 0x22 + s;
                p->y1 = 0x22 - s;
                p->y0 = 0x22 - c;
                p->tpage = tex[34].tpage;
                p->clut = tex[34].clut;
                setlen(p, 9);
                setcode(p, 0x2D);
                addPrim(D_800A32E4, p);
                p++;
            }
            p->x3 = 0x108 - s;
            p->x2 = 0x108 + c;
            p->x1 = 0x108 - c;
            p->x0 = 0x108 + s;
            p->y3 = 0x22 + c;
            p->y2 = 0x22 + s;
            p->y1 = 0x22 - s;
            p->y0 = 0x22 - c;
            a = D_801D2068.unk10.log[idx][0] % 11;
            p->u1 = p->u3 = (a & 7) << 5;
            p->u0 = p->u2 = ((a & 7) << 5) | 0x1F;
            p->v0 = p->v1 = ((a >> 3) << 5) - 0x60;
            p->v2 = p->v3 = (((a >> 3) << 5) - 0x60) | 0x1F;
            p->tpage = tex[a + 40].tpage;
            p->clut = tex[a + 40].clut;
            setlen(p, 9);
            setcode(p, 0x2D);
            addPrim(D_800A32E4, p);
            p++;
            if (--idx < 0) {
                idx = 4;
            }
        } while (--n != 0);
    }
    D_800A3374 = p;
}
#endif

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2ACC);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2AD0);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2AD4);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2AD8);

int func_8004A7C4(int a, int b, int c) {
    int t;

    if (b <= 0) {
        t = (b * c) >> 12;
    } else {
        t = b >> 2;
    }
    return a + t;
}

typedef struct {
    SVECTOR pos[12];
    s16 unk60;
    s16 pad62;
    s32 unk64[12];
    s32 unk94[12];
    s16 unkC4[12];
    s16 unkDC[12];
    s16 unkF4[12];
    s16 unk10C[12];
    s16 unk124[12];
    s16 unk13C[12];
} Unk8004ACD4;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u32 uvc0;
    s16 x1, y1;
    u32 uvt1;
    s16 x2, y2;
    u16 uv2;
    u16 pad1E;
    s16 x3, y3;
    u16 uv3;
    u16 pad26;
} Unk8004A7E8_Prim;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u16 uv0, clut;
    s16 x1, y1;
    u16 uv1, tpage;
    s16 x2, y2;
    u16 uv2, pad1E;
    s16 x3, y3;
    u16 uv3, pad26;
} Unk8004A7E8_FT4;

extern s16 D_800A333C;
extern s16 D_800A33B4;
extern void SetPolyFT4(void *p);
extern void SetShadeTex(void *p, s32 tge);

void func_8004A7E8(void) {
    s32 end = (s32)D_800A8078[D_800A333C].unk2874;
    Unk8004ACD4 *d = (Unk8004ACD4 *)D_800A317C->vals;
    SVECTOR unused;
    s16 sxy[2];
    s16 done;
    Unk8004A7E8_FT4 *prim;
    u16 *tex;
    u32 *ot;
    s32 z;
    s32 dx;
    s32 dz;
    s32 sx;
    s32 sz;
    s16 i;

    done = -1;
    PushMatrix();
    i = 0;
    SetRotMatrix(&D_801C0B64);
    end -= 0x320;
    SetTransMatrix(&D_801C0B64);
    prim = D_800A3374;
    for (; i < 12; i++) {
        if (d->unk10C[i] != 0) {
            d->unk10C[i]--;
            done = 0;
            D_800A326C = z = RotTransPers(&d->pos[i], (s32 *)sxy, &D_800A2EFC, &D_800A3394);
            if (z >= 0x20 && sxy[1] >= -100 && sxy[1] <= 300 && sxy[0] >= -160 && sxy[0] <= 480 && z <= 5000) {
                d->pos[i].vy += d->unk13C[i];
                if (d->unkC4[i] > 0) {
                    d->unk94[i] += d->unkC4[i];
                    d->unkC4[i] -= d->unkC4[i] / 20;
                } else {
                    d->unk94[i] -= 0x20;
                }
                d->unkDC[i] += d->unkF4[i];
                if ((s32)prim < end) {
                    sx = D_800854C0[d->unkDC[i] & 0xFFF] * d->unk64[i];
                    sz = D_800854C0[(d->unkDC[i] + 0x400) & 0xFFF] * d->unk64[i];
                    dx = (sx >> 12) * D_800A33B4 / D_800A326C;
                    dz = (sz >> 12) * D_800A33B4 / D_800A326C;
                    prim->y0 = func_8004A7C4(sxy[1], dx, d->unk94[i]);
                    prim->y1 = func_8004A7C4(sxy[1], dz, d->unk94[i]);
                    prim->y2 = func_8004A7C4(sxy[1], -dz, d->unk94[i]);
                    prim->y3 = func_8004A7C4(sxy[1], -dx, d->unk94[i]);
                    prim->x0 = sxy[0] - dz;
                    prim->x1 = sxy[0] + dx;
                    prim->x2 = sxy[0] - dx;
                    prim->x3 = sxy[0] + dz;
                    tex = (u16 *)((u8 *)D_800A3154 + 0xCE4);
                    *(u32 *)&prim->uv0 = *(u32 *)tex;
                    *(u32 *)&prim->uv1 = *(u32 *)(tex + 10);
                    prim->uv2 = tex[4];
                    prim->uv3 = tex[6];
                    SetPolyFT4(prim);
                    SetShadeTex(prim, 1);
                    SetSemiTrans(prim, 1);
                    if (d->unk10C[i] < 0x20) {
                        SetShadeTex(prim, 0);
                        prim->b0 = prim->g0 = prim->r0 = d->unk10C[i] * 4;
                    }
                    ot = D_800A32E4 + (D_800A326C >> 1);
                    if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                        AddPrim(ot, prim++);
                    }
                    D_800A326C -= 4;
                }
            }
        }
    }
    D_800A3374 = prim;
    PopMatrix();
    if (done) {
        func_80021554();
    }
}

extern void func_8004A7E8();

void func_8004ACD4(SVECTOR *pos) {
    Unk8003BA6C_Task *task;
    Unk8004ACD4 *d;
    s16 i;
    s16 t;
    s16 r;
    s16 ang;

    task = (Unk8003BA6C_Task *)func_80021358(func_8004A7E8, 1, 0x158);
    if (task == NULL) {
        return;
    }
    task->unk28 = 0xFF;
    task->unk29 = 0xFF;
    task->unk2A = 0xFF;
    i = 11;
    d = (Unk8004ACD4 *)task->data;
    do {
        if (i < 4) {
            t = func_8001E9DC(0x400);
        } else {
            t = func_8001E9DC(3000) + 0x400;
        }
        ang = i * 0x155;
        r = func_800296F8(0, 1000, t);
        d->unk94[i] = func_800296F8(0x1000, 0x1000, t);
        d->unkC4[i] = func_800296F8(0x800, 0x100, t);
        d->unk64[i] = func_800296F8(120, 300, t);
        if (t < 0x800) {
            d->unk13C[i] = 0;
        } else {
            d->unk13C[i] = func_800296F8(0, 0x30, t);
        }
        d->unk10C[i] = func_800296F8(0x30, 0x30, t);
        d->pos[i].vx = pos->vx + ((D_800854C0[ang & 0xFFF] * r) >> 12);
        d->pos[i].vy = pos->vy;
        d->pos[i].vz = pos->vz + ((D_800854C0[(ang + 0x400) & 0xFFF] * r) >> 12);
        d->unkDC[i] = func_8001E9DC(800) + 100;
        d->unkF4[i] = func_8001E9DC(8) + 16;
        if ((s16)func_8001E9DC(2)) {
            d->unkF4[i] = -d->unkF4[i];
        }
    } while (i--);
    d->unk60 = 0xFF;
}

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u16 uv0, clut;
    s16 x1, y1;
    u16 uv1, tpage;
    s16 x2, y2;
    u16 uv2, pad1E;
    s16 x3, y3;
    u16 uv3, pad26;
} Unk8004AF54_Prim;

extern void SetPolyFT4(void *p);
extern s16 D_800A33B4;

void func_8004AF54(void) {
    Unk8004ACD4 *d = (Unk8004ACD4 *)D_800A317C->vals;
    SVECTOR unused;
    s16 sxy[2];
    Unk8004AF54_Prim *prim;
    u16 *tex;
    u32 *ot;
    s32 z;
    s32 dx;
    s32 dz;
    s32 sx;
    s32 sz;
    s16 done;
    s16 c;
    s16 i;

    done = -1;
    PushMatrix();
    i = 12;
    SetRotMatrix(&D_801C0B64);
    SetTransMatrix(&D_801C0B64);
    prim = D_800A3374;
    while (i--) {
        D_800A326C = z = RotTransPers(&d->pos[i], (s32 *)sxy, &D_800A2EFC, &D_800A3394);
        if (z >= 0x20 && sxy[1] >= -100 && sxy[1] <= 300 && sxy[0] >= -160 && sxy[0] <= 480 && z <= 5000) {
            d->pos[i].vy += d->unk13C[i];
            if (d->unk10C[i] != 0) {
                d->unk10C[i]--;
                done = 0;
                if (d->unkC4[i] > 0) {
                    d->unk94[i] += d->unkC4[i];
                    d->unkC4[i] -= d->unkC4[i] / 20;
                } else {
                    d->unk94[i] -= 0x20;
                }
                d->unkDC[i] += d->unkF4[i];
                sx = D_800854C0[d->unkDC[i] & 0xFFF] * d->unk64[i];
                sz = D_800854C0[(d->unkDC[i] + 0x400) & 0xFFF] * d->unk64[i];
                dx = (sx >> 12) * D_800A33B4 / D_800A326C;
                dz = (sz >> 12) * D_800A33B4 / D_800A326C;
                prim->y0 = func_8004A7C4(sxy[1], dx, d->unk94[i]);
                prim->y1 = func_8004A7C4(sxy[1], dz, d->unk94[i]);
                prim->y2 = func_8004A7C4(sxy[1], -dz, d->unk94[i]);
                prim->y3 = func_8004A7C4(sxy[1], -dx, d->unk94[i]);
                prim->x0 = sxy[0] - dz;
                prim->x1 = sxy[0] + dx;
                prim->x2 = sxy[0] - dx;
                prim->x3 = sxy[0] + dz;
                tex = (u16 *)((u8 *)D_800A3154 + 0xBDC);
                *(u32 *)&prim->uv0 = *(u32 *)tex;
                *(u32 *)&prim->uv1 = *(u32 *)(tex + 10);
                prim->uv2 = tex[4];
                prim->uv3 = tex[6];
                SetPolyFT4(prim);
                SetSemiTrans(prim, 1);
                if (d->unk10C[i] < 0x20) {
                    c = d->unk10C[i] * 4;
                    prim->r0 = 0;
                } else {
                    prim->r0 = 0;
                    c = 0x80;
                }
                prim->g0 = c;
                prim->b0 = 0;
                D_800A326C >>= 1;
                ot = D_800A32E4 + D_800A326C;
                if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                    AddPrim(ot, prim++);
                }
            }
        }
    }
    D_800A3374 = prim;
    PopMatrix();
    if (done) {
        func_80021554();
    }
}

extern void func_8004AF54();

void func_8004B3C8(SVECTOR *pos) {
    Unk8003BA6C_Task *task;
    Unk8004ACD4 *d;
    s16 i;
    s16 t;
    s16 r;
    s16 ang;

    task = func_80021264(func_8004AF54, 1, 0x158);
    if (task == NULL) {
        return;
    }
    task->unk28 = 0xFF;
    task->unk29 = 0xFF;
    task->unk2A = 0xFF;
    i = 11;
    d = (Unk8004ACD4 *)task->data;
    do {
        if (i < 4) {
            t = func_8001E9DC(0x400);
        } else {
            t = func_8001E9DC(3000) + 0x400;
        }
        ang = i * 0x155;
        r = func_800296F8(0, 0x800, t);
        d->unk94[i] = 0x400;
        d->unkC4[i] = func_800296F8(0xC0, 0x20, t);
        d->unk64[i] = func_800296F8(240, 500, t);
        if (t < 0x800) {
            d->unk13C[i] = 0;
        } else {
            d->unk13C[i] = func_800296F8(10, 12, t);
        }
        d->unk10C[i] = func_800296F8(0x60, 0x60, t);
        d->pos[i].vx = pos->vx + ((D_800854C0[ang & 0xFFF] * r) >> 12);
        d->pos[i].vy = pos->vy;
        d->pos[i].vz = pos->vz + ((D_800854C0[(ang + 0x400) & 0xFFF] * r) >> 12);
        d->unkDC[i] = func_8001E9DC(800) + 100;
        d->unkF4[i] = func_8001E9DC(8) + 16;
        if ((s16)func_8001E9DC(2)) {
            d->unkF4[i] = -d->unkF4[i];
        }
    } while (i--);
    d->unk60 = 0xFF;
}

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u16 uv0;
    u16 clut;
    s16 x1, y1;
    u32 uvt1;
    s16 x2, y2;
    u16 uv2;
    u16 pad1E;
    s16 x3, y3;
    u16 uv3;
    u16 pad26;
} Unk80059DB8_Prim;

// NON_MATCHING: the original copies life before shifting it into the delay slot, and fills the first life test's delay slot with i + 1 (3 lines)
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1", func_8004B63C);
#else
typedef struct {
    s16 x, y, z, pad6;
    s16 rot;
    s16 angle;
    s16 unkC;
    s16 padE;
    s16 life;
    s16 speed;
    s32 size;
} Unk8004B63C_Part;

typedef struct {
    s16 x, y, z;
    u8 pad6[4];
    s16 unkA;
    u8 padC[4];
    Unk8004B63C_Part part[32];
    s16 timer;
    s16 count;
    s16 spin;
    s16 unk316;
    s32 sound;
} Unk8004B63C;

extern int func_80050158(int id, int volume, int pan);
extern int func_80050358(int handle);
extern void func_8004BED8(s16 i);

void func_8004B63C(void) {
    Unk8004B63C *d = (Unk8004B63C *)D_800A317C->vals;
    Unk80059DB8_Prim *prim = D_800A3374;
    Unk8004B63C_Part *p;
    SVECTOR r;
    VECTOR out;
    VECTOR unused;
    SVECTOR unused2;
    s16 sxy[2];
    SVECTOR unused3;
    u8 *tex;
    u32 *ot;
    s32 z;
    s32 cs;
    s32 sn;
    s16 size;
    s16 vol;
    s16 pan;
    s16 cx;
    s8 c;
    s16 i;

    if (d->count < 32 && d->timer != 0) {
        if (d->sound != -1) {
            vol = func_80050974((SVECTOR *)d, 0x2000);
            pan = func_800508F0((SVECTOR *)d);
            if (vol < 0x800) {
                vol = 0x800;
            }
            func_80050158(d->sound, vol, pan);
        }
        if (!(d->timer & 1)) {
            for (i = 0; i < 32; i++) {
                if (d->part[i].life == 0) {
                    break;
                }
            }
            p = &d->part[i];
            p->x = d->x;
            p->y = d->y;
            p->z = d->z;
            p->rot = 0;
            p->angle = d->unkA;
            p->unkC = 0;
            p->speed = func_8001E9DC(8) + 0x20;
            p->life = 0x40;
            p->size = 0x180;
            d->count++;
        }
    }
    if (d->timer != 0) {
        d->timer--;
    } else if (d->count == 0) {
        func_80050358(d->sound);
        func_8004BED8(d->unk316);
        func_80021554();
    }
    d->unkA += d->spin;
    PushMatrix();
    i = 0;
    do {
        p = &d->part[i];
        r.vx = 0;
        r.vy = p->angle;
        r.vz = 0;
        RotMatrix(&r, &D_801FB868);
        r.vx = 0;
        r.vy = 0;
        r.vz = p->speed;
        ApplyMatrix(&D_801FB868, &r, &out);
        p->x += out.vx;
        p->y += out.vy;
        p->z += out.vz;
        i++;
    } while (i < 32);
    PopMatrix();
    SetRotMatrix(&D_801C0B64);
    SetTransMatrix(&D_801C0B64);
    RotTransPers((SVECTOR *)d, (s32 *)sxy, &D_800A2EFC, &D_800A3394);
    cx = sxy[0];
    i = 0;
    do {
        p = &d->part[i];
        if (p->life != 0) {
            z = RotTransPers((SVECTOR *)p, (s32 *)sxy, &D_800A2EFC, &D_800A3394) >> 1;
            D_800A326C = z;
            if (z > 8 && z < 0x600) {
                size = p->size / z;
                p->rot -= sxy[0] - cx;
                sxy[1] -= size;
                sn = (size * D_800854C0[p->rot & 0xFFF]) >> 12;
                cs = (size * D_800854C0[(p->rot + 0x400) & 0xFFF]) >> 12;
                prim->x0 = sxy[0] - cs;
                prim->y0 = sn + sxy[1];
                prim->x1 = sn + sxy[0];
                prim->y1 = cs + sxy[1];
                prim->x2 = sxy[0] - sn;
                prim->y2 = sxy[1] - cs;
                prim->x3 = cs + sxy[0];
                prim->y3 = sxy[1] - sn;
                tex = (u8 *)D_800A3154 + 0x294;
                *(u32 *)&prim->uv0 = *(u32 *)(tex + 0);
                prim->uvt1 = *(u32 *)(tex + 0x14);
                prim->uv2 = *(u16 *)(tex + 8);
                prim->uv3 = *(u16 *)(tex + 0xC);
                setlen(prim, 9);
                prim->code = 0x2C;
                c = p->life * 4;
                if (p->life > 16) {
                    c = 0x40;
                }
                prim->r0 = c;
                prim->g0 = c;
                prim->b0 = c;
                prim->code |= 2;
                ot = &D_800A32E4[D_800A326C];
                if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                    AddPrim(ot, prim);
                }
                prim++;
            }
            if (p->life != 0) {
                p->life--;
            }
            if (p->life == 0) {
                d->count--;
            }
            p->size += 0x300;
        }
        i++;
    } while (i < 32);
    D_800A3374 = prim;
}
#endif

typedef struct {
    u8 pad0[8];
    s16 x, y, z;
    u8 padE[2];
    s16 unk10;
    u8 pad12[6];
} Unk8004BBF8_Part;

typedef struct {
    SVECTOR pos;
    SVECTOR rot;
    Unk8004BBF8_Part parts[32];
    s16 unk310;
    s16 unk312;
    s16 unk314;
    s16 unk316;
    s32 unk318;
} Unk8004BBF8;

extern void func_8004B63C();
s16 func_8004BE4C(void *item);

void func_8004BBF8(SVECTOR *pos) {
    Unk8003BA6C_Task *task = func_80021264(func_8004B63C, 1, sizeof(Unk8004BBF8));
    Unk8004BBF8 *obj;
    struct Task *saved;
    s32 params[6];
    s16 i;

    if (task == NULL) {
        return;
    }
    obj = (Unk8004BBF8 *)task->data;
    obj->unk316 = func_8004BE4C(obj);
    if (obj->unk316 == -1) {
        saved = D_800A317C;
        D_800A317C = (struct Task *)task;
        func_80021554();
        D_800A317C = saved;
        return;
    }
    obj->pos.vx = pos->vx;
    obj->pos.vy = pos->vy;
    obj->pos.vz = pos->vz;
    obj->rot.vx = 0;
    obj->rot.vy = func_8001E9DC(0x1000);
    obj->rot.vz = 0;
    obj->unk310 = 0x100;
    obj->unk312 = 0;
    if ((s16)func_8001E9DC(2) != 0) {
        obj->unk314 = 0x78;
    } else {
        obj->unk314 = -0x78;
    }
    for (i = 0; i < 32; i++) {
        obj->parts[i].x = 0;
        obj->parts[i].y = 0;
        obj->parts[i].z = 0;
        obj->parts[i].unk10 = 0;
    }
    params[0] = 0x19;
    params[1] = func_80050974(&obj->pos, 0x3FFF);
    params[2] = func_800508F0(&obj->pos) * 4;
    params[3] = 0x400;
    params[4] = 0;
    params[5] = 0;
    obj->unk318 = func_8004FB78(params);
    params[0] = 0x1A;
    params[1] = func_80050974(&obj->pos, 0x3FFF);
    params[2] = func_800508F0(&obj->pos) * 4;
    params[3] = 0x400;
    params[4] = 0;
    params[5] = 0;
    obj->unk318 = func_8004FB78(params);
}

typedef struct {
    void *slots[16];
    s16 count;
} SlotTable;

typedef struct {
    u8 pad0[0x1C];
    SlotTable *table;
} Unk801F7D80;

extern Unk801F7D80 *D_801F7D80;

extern void func_8004BE44();

void func_8004BDD0(void) {
    Unk801F7D80 *task;
    SlotTable *table;
    s16 i;

    task = (Unk801F7D80 *)func_80021264(func_8004BE44, 1, 0x44);
    if (task != NULL) {
        D_801F7D80 = task;
        table = *(SlotTable **)((u8 *)task + 0x1C);
        table->count = 0;
        for (i = 0; i < 16; i++) {
            table->slots[i] = NULL;
        }
    }
}

void func_8004BE44(void) {
}

s16 func_8004BE4C(void *item) {
    SlotTable *table = D_801F7D80->table;
    s16 i;

    if (table->count >= 16) {
        return -1;
    }
    for (i = 0; i < 16; i++) {
        if (table->slots[i] == 0) {
            table->slots[i] = item;
            table->count++;
            return i;
        }
    }
    return -1;
}

void func_8004BED8(s16 i) {
    SlotTable *table = D_801F7D80->table;

    table->slots[i] = 0;
    table->count--;
}

s32 func_8004BF0C(Unk8002A35C *pos) {
    SlotTable *table = D_801F7D80->table;
    s16 i;

    if (table->count == 0) {
        return 0;
    }
    for (i = 0; i < 16; i++) {
        if (table->slots[i] != NULL && func_8002A35C(table->slots[i], pos) < 0xA00) {
            return -1;
        }
    }
    return 0;
}

void func_8004BFB8(void) {
    Unk80045164 *obj = (Unk80045164 *)D_800A317C->vals;
    s32 tmp;

    func_8003E384(obj);
    if (obj->unk28 == 4) {
        func_8002A270(&obj->pos, 0);
    } else {
        func_8002A270(&obj->pos, 4);
    }
    func_80024EF0(&obj->anim);
    func_80031200((Unk80031200 *)obj);
    func_8003146C((Unk8003146C *)obj);
    obj->pos.y = func_80023E80(obj, &tmp, &tmp);
    func_80031320(obj);
    func_80049064(obj, 0);
    if ((s16)func_8004BF0C(&obj->pos) == 0) {
        switch (obj->unk28) {
        case 3:
        case 8:
        case 0x12:
            func_80024DA8(&obj->anim, D_8007C550[obj->unkF4], 0, 0x52, 8);
            break;
        default:
            func_80024DA8(&obj->anim, D_8007C560[obj->unkF4], 0, 0x52, 8);
            break;
        }
        D_800A317C->func = D_800A317C->saved;
    }
}

typedef struct {
    s16 x;
    s16 pad2;
    s16 z;
    u8 pad6[0x42];
    s16 ang[16];
    s16 spin[16];
    s16 phase[16];
    s16 unkA8;
    s16 padAA;
    s16 fade[16];
    u8 padCC[0x40];
    s16 orbit[16];
    u8 pad12C[4];
    s16 unk130;
    s16 unk132;
    s16 pad134;
    s16 unk136;
} Unk8004C38C;

// NON_MATCHING: registers only (pos, d, vals and phase in different saved registers), and a dead dist * 2 in the delay slot of the range test, 11 lines
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1", func_8004C104);
#else
s32 func_8004C104(SVECTOR *pos, Unk8004C38C *d, s16 phase) {
    Unk8004C38C *vals = (Unk8004C38C *)D_800A317C->vals;
    s16 dist = func_8002A35C((Unk8002A35C *)pos, (Unk8002A35C *)d);

    if (dist <= 200) {
        pos->vy = d->pad2 + ((vals->unk132 * phase) >> 12);
        return 0;
    }
    return -1;
}
#endif

// NON_MATCHING: the level * 255 subtraction is scheduled after the D_800A3374 load, 2 lines
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1", func_8004C19C);
#else
extern void SetDrawMode(DR_MODE *p, s32 dfe, s32 dtd, s32 tpage, RECT *tw);
extern u16 D_801C098A;
extern u16 D_801C0986;

void func_8004C19C(s32 level) {
    TILE *tile = D_800A3374;
    DR_MODE *mode;
    u32 *ot;
    s32 t = ((s16)level * 255) >> 12;
    u8 c;

    if (t < 0) {
        return;
    }
    c = t;
    if (t > 255) {
        c = 255;
    }
    tile->x0 = 0;
    tile->y0 = 0;
    tile->w = 0x13F;
    tile->h = D_800A33C4;
    SetTile(tile);
    tile->r0 = c;
    tile->g0 = 0;
    tile->b0 = 0;
    SetSemiTrans(tile, 1);
    ot = D_800A32E4 + 1;
    if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
        AddPrim(ot, tile++);
    }
    mode = (DR_MODE *)tile;
    SetDrawMode(mode, 1, 1, D_801C098A, NULL);
    ot = D_800A32E4 + 1;
    if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
        AddPrim(ot, mode++);
    }
    tile = (TILE *)mode;
    tile->x0 = 0;
    tile->y0 = 0;
    tile->w = 0x13F;
    tile->h = D_800A33C4;
    SetTile(tile);
    tile->r0 = c;
    tile->g0 = c;
    tile->b0 = c;
    SetSemiTrans(tile, 1);
    ot = D_800A32E4 + 1;
    if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
        AddPrim(ot, tile++);
    }
    mode = (DR_MODE *)tile;
    SetDrawMode(mode, 1, 1, D_801C0986, NULL);
    ot = D_800A32E4 + 1;
    if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
        AddPrim(ot, mode++);
    }
    D_800A3374 = mode;
}
#endif

// NON_MATCHING: registers, the sine reads are narrowed to 16 bits in ours, and the |c| / 2 branch is laid out differently (about 55 lines)
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1", func_8004C38C);
#else

extern s32 func_8004C104(SVECTOR *pos, Unk8004C38C *d, s16 phase);
extern s32 D_801C0B08;
extern s32 D_801C0B2C;
extern u16 D_801C0B10;
extern u16 D_801C0B14;
extern s32 D_801C0A54;
extern s32 D_801C0A74;
extern u16 D_801C0A5C;
extern u16 D_801C0A60;
extern s16 D_800A34FC;

extern s32 func_8004C104(SVECTOR *pos, Unk8004C38C *d, s16 phase);
extern s32 D_801C0B08;
extern s32 D_801C0B2C;
extern u16 D_801C0B10;
extern u16 D_801C0B14;
extern s32 D_801C0A54;
extern s32 D_801C0A74;
extern u16 D_801C0A5C;
extern u16 D_801C0A60;
extern s16 D_800A34FC;

void func_8004C38C(void) {
    Unk8004C38C *d = (Unk8004C38C *)D_800A317C->vals;
    Unk80059DB8_Prim *prim;
    VECTOR unused;
    SVECTOR pos;
    VECTOR unused2;
    VECTOR unused3;
    SVECTOR unused4;
    s16 sxy[2];
    u32 *ot;
    s32 ox;
    s32 oz;
    s32 cx;
    s32 cz;
    s32 z;
    s32 size;
    s32 sn;
    s32 cs;
    s32 m;
    s32 c;
    s16 a;
    s16 ph;
    s16 row;
    s16 col;
    u16 k;
    s16 i;

    k = 0;
    row = 5;
    D_800A33B4 = d->unk136;
    func_80070FDC(d->unk136);
    prim = D_800A3374;
    PushMatrix();
    SetRotMatrix(&D_801C0B64);
    SetTransMatrix(&D_801C0B64);
    do {
        col = 5;
        do {
            k = (k + 1) & 0xF;
            if (d->phase[k] != -1) {
                a = d->orbit[k];
                ox = D_800854C0[a] >> 7;
                cx = row - 3;
                pos.vx = ox + (cx * 16 + d->x);
                oz = D_800854C0[(a + 0x400) & 0xFFF] >> 7;
                cz = col - 3;
                pos.vz = oz + (cz * 16 + d->z);
                if ((s16)func_8004C104(&pos, d, d->phase[k]) == 0) {
                    pos.vx = ox + (cx * d->unk130 + d->x);
                    pos.vz = oz + (cz * d->unk130 + d->z);
                    z = RotTransPers(&pos, (s32 *)sxy, &D_800A2EFC, &D_800A3394);
                    D_800A326C = z;
                    if (z >= 0x20 && z < 0x13FE && !(D_800A3394 & 0xFFFE0000)) {
                        a = d->ang[k];
                        func_800296F8(8, 0x20, d->phase[k]);
                        size = func_800296F8(0x18, 0x38, d->phase[k]) * D_800A33B4 / D_800A326C;
                        sn = (D_800854C0[a & 0xFFF] * size) >> 12;
                        prim->y0 = sn + sxy[1];
                        cs = (D_800854C0[(a + 0x400) & 0xFFF] * size) >> 12;
                        prim->y1 = cs + sxy[1];
                        prim->y2 = sxy[1] - cs;
                        prim->y3 = sxy[1] - sn;
                        prim->x0 = sxy[0] - cs;
                        prim->x1 = sn + sxy[0];
                        prim->x2 = sxy[0] - sn;
                        prim->x3 = cs + sxy[0];
                        SetPolyFT4(prim);
                        SetShadeTex(prim, 0);
                        ph = d->phase[k];
                        m = (D_800854C0[d->fade[k]] * 0xFF) >> 12;
                        if (ph < 0x100) {
                            c = func_800296F8(0, m, ph * 16);
                        } else {
                            c = func_800296F8(m, 0, ph);
                        }
                        if ((s16)c > 0) {
                            *(s32 *)&prim->uv0 = D_801C0B08;
                            prim->uvt1 = D_801C0B2C;
                            prim->uv2 = D_801C0B10;
                            prim->uv3 = D_801C0B14;
                        } else {
                            *(s32 *)&prim->uv0 = D_801C0A54;
                            prim->uvt1 = D_801C0A74;
                            c = (s16)c;
                            if (c < 0) {
                                c = -c;
                            }
                            c /= 2;
                            prim->uv2 = D_801C0A5C;
                            prim->uv3 = D_801C0A60;
                        }
                        SetSemiTrans(prim, 1);
                        prim->r0 = c;
                        prim->g0 = c;
                        prim->b0 = c;
                        D_800A326C = 0x400;
                        ot = D_800A32E4 + 0x400;
                        if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                            AddPrim(ot, prim++);
                        }
                    }
                }
            }
        } while (col-- != 0);
    } while (row-- != 0);
    i = 15;
    do {
        d->orbit[i] = (d->orbit[i] + 0x30) & 0xFFF;
        d->ang[i] = (d->ang[i] + d->spin[i]) & 0xFFF;
        if (d->phase[i] != -1) {
            d->phase[i] += 0x82;
        }
        if (d->phase[i] > 0x1000) {
            d->phase[i] = 0;
        }
    } while (i-- != 0);
    D_800A3374 = prim;
    PopMatrix();
    d->unk130 = 0xAA;
    d->unk132 = func_800296F8(-100, 400, d->unkA8);
    if (d->unkA8 < 0xFFF) {
        d->unkA8 += 0x10;
    }
    D_800A33B4 = 0x100;
    if (D_800A2F44 == 2) {
        D_800A34FC++;
        func_80021554();
    }
}
#endif

typedef struct {
    s16 pos[3];
    u8 pad6[0x22];
    s16 unk28[16];
    s16 unk48[16];
    s16 unk68[16];
    s16 unk88[16];
    s16 unkA8;
    s16 unkAA;
    s16 unkAC[16];
    s16 unkCC[16];
    s16 unkEC[16];
    s16 unk10C[16];
    s16 unk12C;
    s16 unk12E;
    s16 unk130;
    s16 unk132;
    s16 unk134;
    s16 unk136;
} Unk8004C97C_Data;

void func_8004C38C();

void func_8004C97C(s16 *pos) {
    Unk8003BA6C_Task *task;
    Unk8004C97C_Data *d;
    s16 i;

    task = func_80021264(func_8004C38C, 5, 0x138);
    if (task != NULL) {
        d = (Unk8004C97C_Data *)task->data;
        d->pos[0] = pos[0];
        d->pos[1] = pos[1];
        d->pos[2] = pos[2];
        i = 15;
        do {
            func_8001E9DC(0x1000);
            d->unk28[i] = func_8001E9DC(0x1000);
            d->unk12C = 0;
            d->unk12E = 0x20;
        } while (i--);
        i = 15;
        do {
            d->unk48[i] = func_8001E9DC(0x1000);
            d->unkAC[i] = func_8001E9DC(0x1000);
            d->unk10C[i] = func_8001E9DC(0x1000);
            d->unk68[i] = func_8001E9DC(0x80) - 0x40;
            d->unk88[i] = func_8001E9DC(0x1000);
        } while (i--);
        d->unkA8 = 0;
        d->unkAA = 0x1E;
        d->unk130 = 0x10;
        d->unk132 = 0x80;
        d->unk134 = 0x1E;
        d->unk136 = 0x200;
    }
}

typedef struct {
    SVECTOR pos[32];
    SVECTOR vel[32];
    SVECTOR origin;
    u8 pad208[8];
    SVECTOR dir;
    u8 unk218[32];
    s16 unk238;
    s16 unk23A;
    s16 unk23C;
    s16 unk23E;
    s16 unk240;
} Unk8004CAB0;

void func_8004CAB0(s16 i) {
    Unk8004CAB0 *d = (Unk8004CAB0 *)D_800A317C->vals;

    d->pos[i].vx = func_8001E9DC(8) - 4;
    d->pos[i].vy = func_8001E9DC(8) - 4;
    d->pos[i].vz = func_8001E9DC(8) - 4;
    d->vel[i].vx = -d->dir.vx >> 2;
    d->vel[i].vy = -d->dir.vy >> 2;
    d->vel[i].vz = -d->dir.vz >> 2;
    d->vel[i].vz = func_8001E9DC(16) + (s16)(d->vel[i].vz - 8);
    d->vel[i].vx = func_8001E9DC(16) + (s16)(d->vel[i].vx - 8);
    d->vel[i].vy = func_8001E9DC(16) + (s16)(d->vel[i].vy - 8);
    d->unk218[i] = 0xFF;
}

void func_8004CBB8(s16 i) {
    Unk8004CAB0 *d = (Unk8004CAB0 *)D_800A317C->vals;
    s16 j;
    s16 dx, dy, dz;

    j = func_8001E9DC(0x20);
    if (d->unk218[i] != 0) {
        d->pos[j].vx = d->pos[i].vx;
        d->pos[j].vy = d->pos[i].vy;
        d->pos[j].vz = d->pos[i].vz;
        dx = func_8001E9DC(0x20) - 0x10;
        dy = func_8001E9DC(0x20) - 0x10;
        dz = func_8001E9DC(0x20) - 0x10;
        d->vel[j].vx = dx + d->vel[i].vx;
        d->vel[j].vy = dy + d->vel[i].vy;
        d->vel[j].vz = dz + d->vel[i].vz;
        d->vel[i].vx -= dx;
        d->vel[i].vy -= dy;
        d->vel[i].vz -= dz;
        d->unk218[j] = d->unk218[i];
    }
}

// NON_MATCHING: the original steps p before prim around AddPrim and puts prim's step in the delay slot, 2 lines
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1", func_8004CCE8);
#else
extern void SetDrawMode();

void func_8004CCE8(void) {
    LINE_G2 *prim = D_800A3374;
    Unk8004CAB0 *d = (Unk8004CAB0 *)D_800A317C->vals;
    LINE_G2 *p;
    u32 *ot;
    s16 b;
    s16 i;

    PushMatrix();
    d->unk23A = 0;
    D_800A349C.vx = d->origin.vx - D_800A3194.vx;
    D_800A349C.vy = d->origin.vy - D_800A3194.vy;
    D_800A349C.vz = d->origin.vz - D_800A3194.vz;
    ApplyMatrix(&D_801C0B64, &D_800A349C, &D_801C1EC4);
    SetRotMatrix(&D_801C0B64);
    func_80070C9C(&D_801FB868, &D_801C1EC4);
    SetTransMatrix(&D_801FB868);
    D_800A326C = RotTransPers((SVECTOR *)&D_800A2A10, (s32 *)&prim->x1, &D_800A2EFC, &D_800A3394) >> 1;
    if (D_800A326C < 8 || D_800A326C >= 0x9FF || (D_800A3394 & ~0x1FFF) != 0) {
        PopMatrix();
        func_80021554();
        return;
    }
    i = 31;
    p = prim;
    do {
        if (d->unk218[i] != 0) {
            b = d->unk218[i];
            b -= 20;
            if (b < 0) {
                d->unk218[i] = 0;
            } else {
                d->unk218[i] = b;
                RotTransPers(&d->pos[i], (s32 *)&prim->x0, &D_800A2EFC, &D_800A3394);
                if (!(D_800A3394 & ~0x1FFF)) {
                    LoadAverageShort12(&d->pos[i], &d->vel[i], 0x1000, b * 16, &d->pos[i]);
                    d->vel[i].vy -= 2;
                    if (d->pos[i].vy < d->unk23C) {
                        d->vel[i].vy = (s16)func_8001E9DC(0x20);
                    }
                    RotTransPers(&d->pos[i], (s32 *)&prim->x1, &D_800A2EFC, &D_800A3394);
                    if (!(D_800A3394 & ~0x1FFF)) {
                        SetLineG2(prim);
                        SetSemiTrans(prim, 1);
                        p->r0 = 0;
                        p->g0 = 0;
                        p->b0 = 0;
                        p->r1 = b;
                        p->g1 = b >> 1;
                        p->b1 = b >> 2;
                        if (D_800A326C != 0) {
                            ot = D_800A32E4 + D_800A326C;
                            if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                                prim++;
                                AddPrim(ot, p++);
                            }
                        }
                        d->unk23A = -1;
                    }
                }
            }
        }
    } while (i--);
    p = prim;
    SetDrawMode(p, 1, 1, *(u16 *)((u8 *)D_800A3154 + 0x16), 0);
    ot = D_800A32E4 + D_800A326C;
    if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
        p = (LINE_G2 *)((u8 *)prim + 0xC);
        AddPrim(ot, prim);
    }
    D_800A3374 = p;
    func_8004CBB8((s16)func_8001E9DC(0x20));
    func_8004CBB8((s16)func_8001E9DC(0x20));
    if (d->unk238 != 0) {
        if (--d->unk238 == 0) {
            d->unk238 = (s16)func_8001E9DC(40) + 1;
            d->unk240 = (s16)func_8001E9DC(10) + 1;
        }
    }
    if (d->unk238 < d->unk240 && d->unk23E != 0) {
        func_8004CAB0((s16)func_8001E9DC(0x20));
        func_8004CAB0((s16)func_8001E9DC(0x20));
    }
    PopMatrix();
    if (d->unk23A == 0 && d->unk23E == 0) {
        func_80021554();
    }
}
#endif

typedef struct {
    char pad0[0x200];
    s16 x;
    s16 y;
    s16 z;
    char pad206[0xA];
    s16 dx;
    s16 dy;
    s16 dz;
    char pad216[0x22];
    s16 unk238;
    s16 unk23A;
    s16 unk23C;
    s16 unk23E;
    s16 unk240;
} Unk8004D15C;

extern void func_8004CAB0(s16 i);
extern void func_8004CCE8(void);

void func_8004D15C(void) {
    Unk8004D15C *d = (Unk8004D15C *)D_800A317C->vals;
    s16 i = 31;

    do {
        func_8004CAB0(i);
    } while (i--);
    d->unk238 = 1;
    d->unk23A = 0;
    d->unk23C = -0x400;
    d->unk240 = 1;
    D_800A317C->func = func_8004CCE8;
}

void func_8004D1D8(SVECTOR *pos, SVECTOR *dir, s16 arg2) {
    s32 params[8];
    Unk8003BA6C_Task *task;
    Unk8004D15C *d;

    params[0] = (s16)func_8001E9DC(3);
    params[1] = func_80050974(pos, 0x1000);
    params[2] = func_800508F0(pos) * 4;
    params[3] = 0x400;
    params[4] = 0;
    params[5] = 0;
    func_8004FB78(params);
    if ((s16)func_8001E9DC(0x100) > 0x80) {
        params[0] = (s16)func_8001E9DC(2) + 3;
        params[1] = func_80050974(pos, 0x1000);
        params[2] = func_800508F0(pos) * 4;
        params[3] = 0x400 - (s16)func_8001E9DC(0xC0);
        params[4] = 0;
        params[5] = 0;
        func_8004FB78(params);
    }
    task = func_80021264(func_8004D15C, 3, 0x242);
    if (task != NULL) {
        d = *(Unk8004D15C **)((u8 *)task + 0x1C);
        d->x = pos->vx;
        d->y = pos->vy;
        d->z = pos->vz;
        d->dx = dir->vx;
        d->dy = dir->vy;
        d->dz = dir->vz;
        d->unk23E = arg2;
    }
}

void func_8004D360(SVECTOR *v) {
    s16 x = v->vx;
    s16 y = v->vy;
    s16 z = v->vz;
    s32 len = SquareRoot0(x * x + y * y + z * z);

    if (len != 0) {
        x = (x << 12) / len;
        y = (y << 12) / len;
        z = (z << 12) / len;
        v->vx = x;
        v->vy = y;
        v->vz = z;
    } else {
        v->vx = 0;
        v->vy = 0x1000;
        v->vz = 0;
    }
}

typedef struct {
    SVECTOR *v[4];
} Unk8004D4A0;

void func_8004D4A0(Unk8004D4A0 *f, SVECTOR *out) {
    if (f->v[3] != (SVECTOR *)-1) {
        out->vx = (f->v[0]->vx + f->v[1]->vx + f->v[2]->vx + f->v[3]->vx) >> 2;
        out->vy = (f->v[0]->vy + f->v[1]->vy + f->v[2]->vy + f->v[3]->vy) >> 2;
        out->vz = (f->v[0]->vz + f->v[1]->vz + f->v[2]->vz + f->v[3]->vz) >> 2;
    } else {
        out->vx = (f->v[0]->vx + f->v[1]->vx + f->v[2]->vx) / 3;
        out->vy = (f->v[0]->vy + f->v[1]->vy + f->v[2]->vy) / 3;
        out->vz = (f->v[0]->vz + f->v[1]->vz + f->v[2]->vz) / 3;
    }
}

typedef struct {
    SVECTOR v[4];
} Unk8004D650_Piece;

typedef struct {
    Unk8004D650_Piece pieces[20];
    SVECTOR vel[20];
    u16 tex[20];
    s16 ground;
    s16 pad34A;
    VECTOR pos;
    u8 pad35C[8];
    u8 *model;
    s16 timer;
} Unk8004D650;

extern s16 D_800A333C;
extern SVECTOR D_800A34B4;

void func_8004D650(void) {
    Unk8004D650 *d = (Unk8004D650 *)D_800A317C->vals;
    s32 unused[4] = { 0x2000, 0x2000, 0x2000, 0 };
    Unk8002CE64_Prim *prim;
    Unk8002CE64_Prim *p;
    Unk8002CE64_Prim *t;
    s32 limit;
    Unk8004D650_Piece *e;
    SVECTOR *v;
    u16 *tex;
    u32 *ot;
    s32 x;
    s32 z;
    s16 c;
    s16 i;
    s16 k;

    i = 0;
    prim = D_800A3374;
    p = prim;
    x = d->pos.vx - D_800A3194.vx;
    z = d->pos.vz - D_800A3194.vz;
    limit = (s32)D_800A8078[D_800A333C].unk2874;
    PushMatrix();
    D_800A349C.vx = x;
    D_800A349C.vy = d->pos.vy - D_800A3194.vy;
    limit -= 0x320;
    D_800A349C.vz = z;
    SetRotMatrix(&D_801C0B64);
    SetTransMatrix(&D_801C0B64);
    e = d->pieces;
    do {
        D_800A326C = RotTransPers4(&e->v[0], &e->v[1], &e->v[2], &e->v[3], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &D_800A2EFC, &D_800A3394);
        if ((s32)prim < limit) {
            D_800A326C = func_800293A4();
            if ((D_800A3394 & 0xFFFFE000) == 0 && D_800A326C > 0x20 && D_800A326C < 0x9FF) {
                tex = (u16 *)((u8 *)D_800A3154 + d->tex[i]);
                *(u32 *)&p->uv0 = *(u32 *)tex;
                *(u32 *)&p->uv1 = *(u32 *)(tex + 10);
                p->uv2 = tex[4];
                *(s16 *)&p->uv3 = tex[6];
                if (D_800A326C > D_800A2A22) {
                    c = (0x100 - (D_800A326C - D_800A2A22)) >> 1;
                    if (c > 0x80) {
                        c = 0x80;
                    }
                } else {
                    c = 0x80;
                }
                if (c > 0) {
                    setlen(p, 9);
                    setcode(p, 0x2C);
                    p->r0 = c;
                    p->g0 = c;
                    p->b0 = c;
                    ot = D_800A32E4 + D_800A326C;
                    if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                        t = p;
                        p++;
                        prim++;
                        AddPrim(ot, t);
                    }
                }
            }
        }
        D_800A34B4.vx = e->v[0].vx;
        D_800A34B4.vy = e->v[0].vy;
        D_800A34B4.vz = e->v[0].vz;
        func_8004D360(&D_800A34B4);
        k = 4;
        while (k--) {
            v = &e->v[k];
            v->vx += d->vel[i].vx;
            v->vy += v->pad;
            v->vz += d->vel[i].vz;
            v->pad -= 8;
            if (v->vy < d->ground) {
                v->pad = ABS(v->pad) >> 1;
                v->vy = d->ground;
            }
        }
        i++;
        e++;
    } while (i < 20);
    D_800A3374 = prim;
    PopMatrix();
    if (++d->timer > 0x40) {
        func_80021554();
    }
}

// NON_MATCHING: face fields are addressed from the model base in the original; stack slots and registers, about 125 lines
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1", func_8004DA48);
#else
extern void func_8004D650(void);
extern s32 D_801D70F0[];
extern s16 func_80023E80(void *obj, s32 *a, s32 *b);
extern struct Task *func_80021358(void (*fn)(), s16 flags, s16 size);

void func_8004DA48(void *obj, s16 *rot, s32 model, s32 vx, s32 vy, s32 vz, s32 scale, s32 speed, s32 tilt) {
    Unk8002A35C *pos = obj;
    VECTOR out;
    VECTOR sc;
    SVECTOR dir;
    s32 tmp;
    s16 ty = vy;
    s16 tz = vz;
    struct Task *t;
    Unk8004D650 *d;
    Unk80022D60_Face *f;
    SVECTOR **v;
    s16 idx;
    s16 i, k, sp;

    t = func_80021358(func_8004D650, 3, 0x36C);
    if (t == NULL) {
        return;
    }
    i = 19;
    PushMatrix();
    dir.vx = rot[0];
    dir.vy = -(tilt + rot[1]);
    dir.vz = rot[2];
    func_80023660(&dir, &D_801FB868);
    sc.vx = (s16)scale;
    sc.vy = (s16)scale;
    sc.vz = (s16)scale;
    ScaleMatrix(&D_801FB868, &sc);
    d = (Unk8004D650 *)t->vals;
    d->pos.vx = pos->x;
    d->pos.vy = pos->y;
    d->pos.vz = pos->z;
    d->ground = func_80023E80(obj, &tmp, &tmp);
    d->timer = 0;
    d->model = (u8 *)D_801D70F0[(s16)model];
    do {
        do {
            idx = func_8001E9DC(*(s16 *)(d->model + 6));
            f = (Unk80022D60_Face *)(d->model + 8) + idx;
        } while ((*(u16 *)&f->type & 0x1F) >= 9 || (*(u16 *)&f->type & 2) || f->v[3] == (SVECTOR *)-1);
        v = f->v;
        func_8004D4A0((Unk8004D4A0 *)v, &dir);
        func_8004D360(&dir);
        for (k = 0; k < 4; k++) {
            ApplyMatrix(&D_801FB868, *v++, &out);
            d->pieces[i].v[k].vx = out.vx + pos->x;
            d->pieces[i].v[k].vy = out.vy + pos->y;
            d->pieces[i].v[k].vz = out.vz + pos->z;
        }
        d->tex[i] = ((Unk80022D60_Face *)(d->model + 8))[idx].tex;
        sp = (s16)speed + func_8001E9DC((s16)speed);
        d->vel[i].vx = vx + ((dir.vx * sp) >> 12);
        d->vel[i].vy = ty + ((dir.vy * sp) >> 12);
        d->vel[i].vz = tz + ((dir.vz * sp) >> 12);
        k = 3;
        do {
            d->pieces[i].v[k].pad = d->vel[i].vy + func_8001E9DC(10);
        } while (k--);
    } while (--i != 0);
    PopMatrix();
}
#endif

void func_8004DDB4(u8 *a, u8 *b, s16 t, u8 *out) {
    out[0] = func_800296F8(a[0], b[0], t);
    out[1] = func_800296F8(a[1], b[1], t);
}

typedef struct {
    SVECTOR *v[4];
    u16 unk10;
    u16 flags;
} Unk8004DE24_Face;

typedef struct {
    SVECTOR *p[4];
    u16 unk10;
    u16 unk12;
} Unk8004DE24_Quad;

extern void RotTransSV(SVECTOR *v, SVECTOR *out, s32 *flag);
extern void func_8004E570(Unk8004DE24_Quad *q, s16 y, s16 arg2);

void func_8004DE24(Unk80032344 *obj, s16 arg1) {
    Unk8004DE24_Face *f;
    Unk8004DE24_Quad q;
    SVECTOR v[4];
    SVECTOR unused[2];

    PushMatrix();
    RotMatrix(&obj->rot, &D_801FB868);
    ScaleMatrix(&D_801FB868, &obj->scale);
    SetRotMatrix(&D_801FB868);
    D_801C1EC4.vx = obj->pos.vx;
    D_801C1EC4.vy = obj->pos.vy;
    D_801C1EC4.vz = obj->pos.vz;
    func_80070C9C(&D_801FB868, &D_801C1EC4);
    SetTransMatrix(&D_801FB868);
    f = (Unk8004DE24_Face *)(obj->data + 8);
    q.p[0] = &v[0];
    q.p[1] = &v[1];
    q.p[2] = &v[2];
    q.p[3] = &v[3];
    do {
        if ((s32)f->v[3] != -1) {
            RotTransSV(f->v[0], &v[0], &D_800A3394);
            RotTransSV(f->v[1], &v[1], &D_800A3394);
            RotTransSV(f->v[2], &v[2], &D_800A3394);
            RotTransSV(f->v[3], &v[3], &D_800A3394);
            q.unk10 = f->unk10;
            q.unk12 = f->flags;
            func_8004E570(&q, obj->pos.vy, arg1);
        }
    } while (!((f++)->flags & 0x80));
    PopMatrix();
    SetRotMatrix(&D_801C0B64);
    SetTransMatrix(&D_801C0B64);
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 vals[64];
} Unk8004DFD0_Data;

extern void *D_801F7D7C;
extern void func_8004E04C();

void func_8004DFD0(void) {
    void *task;
    Unk8004DFD0_Data *data;
    s16 i;

    task = func_80021358(func_8004E04C, 1, 0x86);
    if (task != NULL) {
        D_801F7D7C = task;
        data = *(Unk8004DFD0_Data **)((u8 *)task + 0x1C);
        data->unk0 = 0;
        data->unk2 = 0;
        data->unk4 = 0;
        for (i = 0; i < 64; i++) {
            data->vals[i] = 0;
        }
    }
}

// NON_MATCHING: registers, scheduling and loop counter layout
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1", func_8004E04C);
#else
typedef struct {
    SVECTOR pos;
    SVECTOR v[4];
    u8 u0, v0;
    u8 u1, v1;
    u8 u3, v3;
    u8 u2, v2;
    u16 tpage;
    u16 clut;
    SVECTOR rot;
    s16 drx, dry, drz;
    s16 pad42;
    s16 vx, vy, vz;
    s16 pad4A;
    s16 bounces;
    s16 floor;
} Unk8004E04C_Piece;

typedef struct {
    Unk8004E04C_Piece piece[4];
} Unk8004E04C_Debris;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
    u8 u0, v0;
    u16 clut;
    s32 xy1;
    u8 u1, v1;
    u16 tpage;
    s32 xy2;
    u8 u2, v2;
    u16 pad1E;
    s32 xy3;
    u8 u3, v3;
    u16 pad26;
} Unk8004E04C_Prim;

typedef struct {
    s16 count;
    u8 pad2[4];
    s16 active[64];
} Unk8004E04C;

extern Unk8004E04C_Debris D_801D20F0[];
extern SVECTOR D_800A3194;
extern SVECTOR D_800A349C;
extern MATRIX D_801C0B64;
extern VECTOR D_801C1EC4;
extern MATRIX D_801FB868;

void func_8004E04C(void) {
    Unk8004E04C *d = (Unk8004E04C *)D_800A317C->vals;
    Unk8004E04C_Prim *prim = D_800A3374;
    Unk8004E04C_Debris *deb;
    Unk8004E04C_Piece *p;
    s32 limit;
    s16 visible;
    s16 c;
    s16 i;
    s16 k;
    SVECTOR sv;
    u32 *ot;

    if (d->count == 0) {
        return;
    }
    limit = D_800AA8EC[D_800A333C].end;
    PushMatrix();
    limit -= 0x320;
    for (i = 0; i < 64; i++) {
        if (d->active[i] == 0) {
            continue;
        }
        deb = &D_801D20F0[i];
        visible = 0;
        k = 3;
        do {
            p = &deb->piece[k];
            if (p->bounces < 2) {
                D_800A349C.vx = p->pos.vx - D_800A3194.vx;
                D_800A349C.vy = p->pos.vy - D_800A3194.vy;
                D_800A349C.vz = p->pos.vz - D_800A3194.vz;
                ApplyMatrix(&D_801C0B64, &D_800A349C, &D_801C1EC4);
                func_80023660(&p->rot, &D_801FB868);
                MulMatrix2(&D_801C0B64, &D_801FB868);
                SetRotMatrix(&D_801FB868);
                func_80070C9C(&D_801FB868, &D_801C1EC4);
                SetTransMatrix(&D_801FB868);
                if ((s32)prim < limit) {
                    D_800A326C = (RotTransPers4(&p->v[0], &p->v[1], &p->v[2], &p->v[3], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &D_800A2EFC, &D_800A3394) - 0xA0) >> 1;
                    if (D_800A326C > 8 && D_800A326C < 0x9FF && !(D_800A3394 & 0xFFFFE000)) {
                        prim->u0 = p->u0;
                        prim->v0 = p->v0;
                        prim->u1 = p->u1;
                        prim->v1 = p->v1;
                        prim->u3 = p->u3;
                        prim->v3 = p->v3;
                        prim->u2 = p->u2;
                        prim->v2 = p->v2;
                        prim->clut = p->clut;
                        visible = -1;
                        prim->tpage = p->tpage;
                        if (D_800A326C > D_800A2A22) {
                            c = (0x100 - (D_800A326C - D_800A2A22)) >> 1;
                            if (c > 0x80) {
                                c = 0x80;
                            }
                        } else {
                            c = 0x80;
                        }
                        if (c > 0) {
                            prim->r0 = c;
                            prim->g0 = c;
                            prim->b0 = c;
                            setlen(prim, 9);
                            setcode(prim, 0x2C);
                            ot = D_800A32E4 + D_800A326C;
                            if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                                AddPrim(ot, prim);
                                prim++;
                            }
                        }
                    }
                }
                p = &deb->piece[k];
                p->pos.vy += p->vy;
                p->pos.vx += p->vx;
                p->pos.vz += p->vz;
                if (p->pos.vy < p->floor) {
                    p->vy = func_8001E9DC(0x30);
                    p->vx = func_8001E9DC(0x30) - 0x18;
                    p->vz = func_8001E9DC(0x30) - 0x18;
                    p->drx = func_8001E9DC(0x100) - 0x80;
                    p->dry = func_8001E9DC(0x100) - 0x80;
                    p->drz = func_8001E9DC(0x100) - 0x80;
                    p->pos.vy = p->floor;
                    p->bounces++;
                }
                p->vy -= 4;
                p->rot.vx += p->drx;
                p->rot.vy += p->dry;
                p->rot.vz += p->drz;
            }
        } while (k--);
        if (!visible) {
            d->active[i] = 0;
            d->count--;
        }
    }
    PopMatrix();
    D_800A3374 = prim;
}
#endif

// NON_MATCHING: the vertical speed stays in a saved register in the original, registers (99 lines)
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1", func_8004E570);
#else
typedef struct {
    u8 c[4];
} Unk8004E570_Init;

extern Unk8004E570_Init D_800A2ADC;
extern VECTOR D_801F74C0;
extern u8 D_80080DA0[4][4];

void func_8004E570(Unk8004DE24_Quad *q, s16 floor, s16 vy) {
    Unk8004E04C *d = (Unk8004E04C *)((struct Task *)D_801F7D7C)->vals;
    SVECTOR pts[9];
    u8 uv[9][2];
    u16 t[7];
    Unk8004E570_Init unused = D_800A2ADC;
    Unk8004E04C_Debris *deb;
    Unk8004E04C_Piece *p;
    u8 *tex;
    u8 *puv;
    SVECTOR *pt;
    u16 idx;
    s16 type;
    s16 i;
    s16 j;
    s16 n;

    if (d->count >= 0x40) {
        return;
    }
    if (q->p[3] == (SVECTOR *)-1) {
        return;
    }
    deb = NULL;
    if (q->p[3] == q->p[2]) {
        return;
    }
    for (i = 0; i < 0x40; i++) {
        if (d->active[i] == 0) {
            deb = &D_801D20F0[i];
            d->count++;
            d->active[i] = -1;
            break;
        }
    }
    if (deb == NULL) {
        return;
    }
    i = 6;
    do {
        t[i] = func_8001E9DC(0x800) + 0x400;
    } while (i--);
    pts[0].vx = q->p[3]->vx;
    pts[0].vy = q->p[3]->vy;
    pts[0].vz = q->p[3]->vz;
    pts[2].vx = q->p[2]->vx;
    pts[2].vy = q->p[2]->vy;
    pts[2].vz = q->p[2]->vz;
    pts[8].vx = q->p[1]->vx;
    pts[8].vy = q->p[1]->vy;
    pts[8].vz = q->p[1]->vz;
    pts[6].vx = q->p[0]->vx;
    pts[6].vy = q->p[0]->vy;
    pts[6].vz = q->p[0]->vz;
    func_800241BC(&pts[0].vx, &pts[2].vx, t[0], &pts[1].vx);
    func_800241BC(&pts[0].vx, &pts[6].vx, t[1], &pts[3].vx);
    func_800241BC(&pts[2].vx, &pts[8].vx, t[2], &pts[5].vx);
    func_800241BC(&pts[6].vx, &pts[8].vx, t[3], &pts[7].vx);
    func_800241BC(&pts[0].vx, &pts[8].vx, t[4], &D_800A34B4.vx);
    func_800241BC(&pts[2].vx, &pts[6].vx, t[5], &D_800A3544.vx);
    func_800241BC(&D_800A34B4.vx, &D_800A3544.vx, t[6], &pts[4].vx);
    idx = q->unk10 / 44U;
    type = q->unk12 & 0x1F;
    switch (type) {
    case 0xB:
    case 0xE:
    case 0xF:
    case 0x11:
        uv[2][0] = ((u8 *)D_800A3154 + idx * 0x2C)[0];
        uv[2][1] = ((u8 *)D_800A3154 + idx * 0x2C)[1];
        uv[0][0] = ((u8 *)D_800A3154 + idx * 0x2C)[4];
        uv[0][1] = ((u8 *)D_800A3154 + idx * 0x2C)[5];
        uv[6][0] = ((u8 *)D_800A3154 + idx * 0x2C)[0xC];
        uv[6][1] = ((u8 *)D_800A3154 + idx * 0x2C)[0xD];
        uv[8][0] = ((u8 *)D_800A3154 + idx * 0x2C)[8];
        uv[8][1] = ((u8 *)D_800A3154 + idx * 0x2C)[9];
        break;
    default:
        uv[0][0] = ((u8 *)D_800A3154 + idx * 0x2C)[0];
        uv[0][1] = ((u8 *)D_800A3154 + idx * 0x2C)[1];
        uv[2][0] = ((u8 *)D_800A3154 + idx * 0x2C)[4];
        uv[2][1] = ((u8 *)D_800A3154 + idx * 0x2C)[5];
        uv[8][0] = ((u8 *)D_800A3154 + idx * 0x2C)[0xC];
        uv[8][1] = ((u8 *)D_800A3154 + idx * 0x2C)[0xD];
        uv[6][0] = ((u8 *)D_800A3154 + idx * 0x2C)[8];
        uv[6][1] = ((u8 *)D_800A3154 + idx * 0x2C)[9];
        break;
    }
    func_8004DDB4(((u8 *)D_800A3154 + idx * 0x2C), ((u8 *)D_800A3154 + idx * 0x2C) + 4, t[0], uv[1]);
    func_8004DDB4(((u8 *)D_800A3154 + idx * 0x2C), ((u8 *)D_800A3154 + idx * 0x2C) + 8, t[1], uv[3]);
    func_8004DDB4(((u8 *)D_800A3154 + idx * 0x2C) + 4, ((u8 *)D_800A3154 + idx * 0x2C) + 0xC, t[2], uv[5]);
    func_8004DDB4(((u8 *)D_800A3154 + idx * 0x2C) + 8, ((u8 *)D_800A3154 + idx * 0x2C) + 0xC, t[3], uv[7]);
    func_8004DDB4(((u8 *)D_800A3154 + idx * 0x2C), ((u8 *)D_800A3154 + idx * 0x2C) + 0xC, t[4], (u8 *)&D_800A34B4);
    func_8004DDB4(((u8 *)D_800A3154 + idx * 0x2C) + 4, ((u8 *)D_800A3154 + idx * 0x2C) + 8, t[5], (u8 *)&D_800A3544);
    func_8004DDB4((u8 *)&D_800A34B4, (u8 *)&D_800A3544, t[6], uv[4]);
    i = 3;
    do {
        D_801F74C0.vx = 0;
        D_801F74C0.vy = 0;
        D_801F74C0.vz = 0;
        j = 3;
        do {
            pt = &pts[D_80080DA0[i][j]];
            D_801F74C0.vx += pt->vx;
            D_801F74C0.vy += pt->vy;
            D_801F74C0.vz += pt->vz;
        } while (j--);
        D_801F74C0.vx >>= 2;
        D_801F74C0.vy >>= 2;
        D_801F74C0.vz >>= 2;
        p = &deb->piece[i];
        p->pos.vx = D_801F74C0.vx;
        p->pos.vy = D_801F74C0.vy;
        p->pos.vz = D_801F74C0.vz;
        D_800A34B4.vx = D_801F74C0.vx;
        D_800A34B4.vy = D_801F74C0.vy;
        D_800A34B4.vz = D_801F74C0.vz;
        p->floor = floor;
        puv = &p->u0;
        j = 3;
        do {
            n = D_80080DA0[i][j];
            p->v[j].vx = pts[n].vx - p->pos.vx;
            p->v[j].vy = pts[n].vy - p->pos.vy;
            p->v[j].vz = pts[n].vz - p->pos.vz;
            puv[j * 2] = uv[n][0];
            puv[j * 2 + 1] = uv[n][1];
        } while (j--);
        tex = (u8 *)D_800A3154 + idx * 0x2C;
        p->tpage = *(u16 *)(tex + 6);
        p->rot.vx = 0;
        p->rot.vy = 0;
        p->rot.vz = 0;
        p->clut = ((u16 *)(tex + 0x1C))[q->unk12 >> 8];
        p->drx = func_8001E9DC(0x20) - 0x10;
        p->dry = func_8001E9DC(0x20) - 0x10;
        p->drz = func_8001E9DC(0x20) - 0x10;
        p->vx = 0;
        p->vy = vy - func_8001E9DC(0x10);
        p->vz = 0;
        p->bounces = 0;
    } while (i--);
}
#endif

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2ADC);

u16 D_800A2AE0 = 0;

void func_8004ED2C(s16 *angle, s16 *speed) {
    s16 i = 15;
    s16 n;

    while (1) {
        *angle += *speed;
        if (*angle > 0) {
            (*speed)--;
            if (*angle > 180) {
                *angle = 180;
            }
        } else {
            (*speed)++;
        }
        angle++;
        speed++;
        n = i--;
        if (n == 0) break;
    }
}

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} Unk8004F364_Pt;

typedef struct {
    Unk8002A35C pos;
    u8 pad6[2];
    Unk8004F364_Pt pts[8];
    u8 pad48[0x44];
    s32 unk8C;
    s16 unk90[8];
    s16 pad9[8];
    s16 unkB0[16];
    s16 unkD0[16];
    s16 padF0;
    s16 unkF2;
    s16 padF4[2];
    s16 unkF8;
    s16 unkFA[8];
    s16 unk10A;
} Unk8004F364;

// NON_MATCHING: register allocation and scheduling
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1", func_8004EDB0);
#else
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u16 uv0;
    u16 clut;
    s16 x1, y1;
    u32 uvt1;
    s16 x2, y2;
    u16 uv2;
    u16 pad1E;
    s16 x3, y3;
    u16 uv3;
    u16 pad26;
} Unk8004EDB0_Prim;

void func_8004EDB0(void) {
    Unk8004EDB0_Prim *prim = D_800A3374;
    Unk8004F364 *obj = (Unk8004F364 *)D_800A317C->vals;
    s32 limit = D_800AA8EC[D_800A333C].end;
    s16 sxy[2];
    VECTOR v;
    u8 *tex;
    s16 *j;
    u32 *ot;
    s32 ax;
    s32 z;
    s32 r;
    s16 c;
    s16 k;
    s16 i;

    D_800A317C->unk28 = 0xFF;
    D_800A317C->unk29 = 0xFF;
    D_800A317C->unk2A = 0xFF;
    PushMatrix();
    D_800A349C.vx = obj->pos.x - D_800A3194.vx;
    D_800A349C.vz = obj->pos.z - D_800A3194.vz;
    D_800A349C.vy = obj->pos.y - D_800A3194.vy;
    ApplyMatrix(&D_801C0B64, &D_800A349C, &D_801C1EC4);
    SetRotMatrix(&D_801C0B64);
    func_80070C9C(&D_801FB868, &D_801C1EC4);
    SetTransMatrix(&D_801FB868);
    RotTrans((SVECTOR *)&D_800A2A10, &v, &D_800A3394);
    ax = v.vx;
    if (ax < 0) {
        ax = -ax;
    }
    if (v.vz >= ax && v.vz >= 0x20) {
        i = 7;
        do {
            if (obj->unk90[i] < 0x40 && obj->unkFA[i] == 0) {
                obj->pts[i].y += 0x10 + (obj->unk90[i] >> 1);
                z = RotTransPers((SVECTOR *)&obj->pts[i], (s32 *)sxy, &D_800A2EFC, &D_800A3394) * 4;
                if (z > 0x50 && z < 0x27D8) {
                    if ((u16)(sxy[1] + 0x1F) < 0x11F && sxy[1] < 0xC00) {
                        r = ((obj->unk90[i] * 8 + 0xFA) << 8) / z;
                        if ((s32)prim < limit - 0x50) {
                            j = &obj->unkB0[i & 7];
                            prim->x0 = sxy[0] - r + (j[0] >> 4);
                            prim->y0 = sxy[1] - r + (j[1] >> 4);
                            prim->x1 = sxy[0] + r + (j[2] >> 4);
                            prim->y1 = sxy[1] - r + (j[3] >> 4);
                            prim->x3 = sxy[0] + r + (j[4] >> 4);
                            prim->y3 = sxy[1] + r + (j[5] >> 4);
                            prim->x2 = sxy[0] - r + (j[6] >> 4);
                            prim->y2 = sxy[1] + r + (j[7] >> 4);
                            tex = (u8 *)D_800A3154 + 0xBDC;
                            *(u32 *)&prim->uv0 = *(u32 *)(tex + 0);
                            prim->uvt1 = *(u32 *)(tex + 0x10);
                            prim->uv2 = *(u16 *)(tex + 8);
                            prim->uv3 = *(u16 *)(tex + 0xC);
                            setlen(prim, 9);
                            prim->code = 0x2E;
                            c = obj->unk90[i];
                            if (c < 0x10) {
                                c *= 8;
                            } else {
                                c = 0x40 - c;
                                if (c < 0x10) {
                                    c *= 8;
                                } else {
                                    c = 0x80;
                                }
                            }
                            if (c > 0x80) {
                                c = 0x80;
                            }
                            prim->code &= ~1;
                            prim->r0 = c;
                            prim->g0 = c;
                            prim->b0 = c;
                            prim->code |= 2;
                            ot = &D_800A32E4[z >> 3];
                            if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                                AddPrim(ot, prim);
                            }
                            prim++;
                        }
                    }
                }
                obj->unk90[i]++;
            }
        } while (i-- != 0);
        D_800A3374 = prim;
        if (((Unk800584A4 *)obj->unk8C)->unk2A == 0) {
            obj->unkF8 = 0;
        }
        obj->unkF8--;
        func_8004ED2C(obj->unkB0, obj->unkD0);
        k = func_8001E9DC(8);
        if (obj->unkF2 != 0) {
            obj->unkF2--;
        } else if (obj->unk90[k] == 0x40) {
            if (obj->unkF8 > 0) {
                obj->unkF2 = 8;
                obj->unk90[k] = 0;
                obj->pts[k].x = func_8001E9DC(0x40) - 0x20;
                obj->pts[k].y = func_8001E9DC(0x40) - 0x20;
                obj->pts[k].z = func_8001E9DC(0x40) - 0x20;
            } else {
                obj->unkF2 = 8;
                obj->unk90[k] = 0;
                obj->unkFA[k] = 1;
                if (++obj->unk10A == 8) {
                    func_80021554();
                }
            }
        }
    }
    PopMatrix();
}
#endif

extern void func_8004EDB0();

void func_8004F364(Unk8002A35C *pos, s32 arg1) {
    struct Task *task = func_80021358(func_8004EDB0, 3, sizeof(Unk8004F364));
    Unk8004F364 *data;
    s16 i;

    if (task != NULL) {
        data = (Unk8004F364 *)task->vals;
        data->pos.x = pos->x;
        data->pos.y = pos->y;
        data->pos.z = pos->z;
        i = 15;
        do {
            data->unkB0[i] = func_8001E9DC(180);
            data->unkD0[i] = 0;
        } while (i-- != 0);
        i = 7;
        do {
            data->unk90[i] = 0x40;
            data->pts[i].x = func_8001E9DC(0x40) - 0x20;
            data->pts[i].z = func_8001E9DC(0x40) - 0x20;
            data->pts[i].y = i * 8;
            data->unkFA[i] = 0;
        } while (i-- != 0);
        data->unkF2 = 0;
        data->unkF8 = func_8001E9DC(0x100) + 0x180;
        data->unk10A = 0;
        data->unk8C = arg1;
    }
}

typedef struct {
    SVECTOR v[9][5];
    SVECTOR pos;
    s16 unk170;
    s16 unk172;
    s16 unk174;
    s16 unk176;
    s16 unk178;
    u8 pad17A[2];
    s32 unk17C;
    s16 unk180;
    u8 pad182[2];
} Unk8004FA1C;

s16 func_8004F498(Unk8004FA1C *obj, s16 dstep, s16 step, s16 y) {
    s16 i;
    s16 j;
    s16 k;
    s16 r;
    s16 prev;
    s32 x;
    s32 z;

    for (i = 0; i < 5; i++) {
        r = i * 250 + 0x80;
        j = 8;
        do {
            k = j;
            if (j == 8) {
                k = 0;
            }
            k *= 2;
            r -= 0x20;
            x = D_800854C0[(k * 0x200) & 0xFFF] * r;
            z = D_800854C0[(k * 0x200 + 0x400) & 0xFFF] * r;
            obj->v[j][i].vx = (x >> 12) + obj->pos.vx;
            obj->v[j][i].vz = (z >> 12) + obj->pos.vz;
            obj->v[j][i].vy = y + func_8001E9DC(0x40);
        } while (j-- != 0);
        prev = y;
        y -= step;
        step += dstep;
    }
    return prev;
}

typedef struct {
    u8 pad0[3];
    u8 len;
    u8 r0, g0, b0, code;
    s32 xy0;
    u32 uvc0;
    s32 xy1;
    u32 uvt1;
    s32 xy2;
    u16 uv2;
    u16 pad1E;
    s32 xy3;
    u16 uv3;
    u16 pad26;
} Unk8004F634_Prim;

typedef struct {
    u8 pad0[0x84];
    u8 u0, v0;
    u16 clut;
    u8 u1, v1;
    u16 pad8A;
    u8 u2, v2;
    u16 pad8E;
    u8 u3, v3;
    u16 pad92;
    u8 u4, v4;
    u16 pad96;
    u8 u5, v5;
    u16 tpage;
} Unk8004F634_Tex;

extern int func_80050158(int id, int volume, int pan);
extern int func_80050358(int handle);

void func_8004F634(void) {
    Unk8004FA1C *obj = (Unk8004FA1C *)D_800A317C->vals;
    Unk8002CE64_Prim *prim = D_800A3374;
    s32 params[6];
    s16 vol;
    s16 pan;
    s16 i;
    s16 j;
    u16 *tex;
    u32 *ot;
    s32 z;

    vol = func_80050974(&obj->pos, 0x2000);
    pan = func_800508F0(&obj->pos);
    if (vol < 0x800) {
        vol = 0x800;
    }
    func_80050158(obj->unk17C, vol, pan);
    if (obj->unk172 != 0) {
        i = func_8004F498(obj, obj->unk174, 0, obj->unk176);
        if (i < obj->unk178) {
            obj->unk172 = 0;
        } else {
            obj->unk174 += 0x10;
        }
    }
    if (obj->unk180 != 0) {
        func_8004F498(obj, obj->unk174, 0, obj->unk176);
        obj->unk176 -= 0x40;
        if (obj->unk176 < obj->unk178) {
            func_80021554();
        }
    }
    SetRotMatrix(&D_801C0B64);
    SetTransMatrix(&D_801C0B64);
    i = 0x1F - ((D_800A30DC * 2) & 0x1F);
    ((u8 *)D_800A3154)[0x85] = i;
    ((u8 *)D_800A3154)[0x95] = i;
    ((u8 *)D_800A3154)[0x99] = i;
    ((u8 *)D_800A3154)[0x89] = i;
    ((u8 *)D_800A3154)[0x8D] = i + 0x1F;
    ((u8 *)D_800A3154)[0x91] = i + 0x1F;
    i = 3;
    do {
        j = 8;
        while (j--) {
            D_800A326C = z = RotTransPers4(&obj->v[j][i], &obj->v[j + 1][i], &obj->v[j + 1][i + 1], &obj->v[j][i + 1], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &D_800A2EFC, &D_800A3394);
            if ((z > 0x20 & !(D_800A3394 & 0xFFFFE000)) && z < 0xBE8) {
                tex = (u16 *)((u8 *)D_800A3154 + 0x84);
                *(u32 *)&prim->uv0 = *(u32 *)tex;
                *(u32 *)&prim->uv1 = *(u32 *)(tex + 10);
                prim->uv2 = tex[4];
                *(s16 *)&prim->uv3 = tex[6];
                setlen(prim, 9);
                setcode(prim, 0x2C);
                prim->r0 = 0x20;
                prim->g0 = 0x20;
                prim->b0 = 0x20;
                prim->code |= 2;
                ot = D_800A32E4 + (D_800A326C >> 1);
                if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                    AddPrim(ot, prim);
                }
                prim++;
            }
        }
    } while (i--);
    if (--obj->unk170 <= 0) {
        obj->unk170 = 3000;
        func_80050358(obj->unk17C);
        params[0] = 0x15;
        params[1] = vol;
        params[2] = func_800508F0(&obj->pos) * 4;
        params[3] = 0x400;
        params[4] = 0;
        params[5] = 0;
        obj->unk17C = func_8004FB78(params);
        obj->unk180 = -1;
    }
    D_800A3374 = prim;
}

extern void func_8004F634();
extern s16 func_80023E80(void *obj, s32 *a, s32 *b);

void func_8004FA1C(SVECTOR *pos) {
    Unk8003BA6C_Task *task;
    Unk8004FA1C *p;
    s32 params[6];
    s32 tmp;

    task = func_80021264(func_8004F634, 3, sizeof(Unk8004FA1C));
    if (task != NULL) {
        p = (Unk8004FA1C *)task->data;
        p->pos.vx = pos->vx;
        p->pos.vy = pos->vy;
        p->pos.vz = pos->vz;
        p->unk178 = func_80023E80(&p->pos, &tmp, &tmp);
        p->unk176 = 0xE00;
        p->unk172 = -1;
        p->unk180 = 0;
        p->unk174 = 0x40;
        p->unk170 = 600;
        func_8004F498(p, p->unk174, 0x40, p->unk176);
        params[0] = 0x14;
        params[1] = 0x2000;
        params[2] = func_800508F0(&p->pos) * 4;
        params[3] = 0x400;
        params[4] = 0;
        params[5] = 0;
        p->unk17C = func_8004FB78(params);
    }
}

extern u16 D_800A33DC;

u16 func_8004FB10(void) {
    D_800A33DC++;
    return D_800A33DC;
}

typedef struct {
    u16 unk0;
    short unk2;
    short unk4;
    u16 id;
    short left;
    short right;
} VoiceState;

extern VoiceState D_801C1F14[];

void func_8004FB38(void) {
    VoiceState *v = D_801C1F14;
    s32 i;

    for (i = 0; i < 24; v++, i++) {
        v->unk0 = 0;
        v->unk2 = 0;
        v->id = 0;
    }
    D_800A33DC = 0;
}

typedef struct {
    s32 addr;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u16 unkA;
    u16 unkC;
    u8 unkE;
    u8 padF;
    u16 unk10;
    u16 unk12;
    u16 unk14;
    u16 unk16;
    u16 unk18;
    u16 unk1A;
    u16 unk1C;
    u16 unk1E;
} SoundSlot;

// NON_MATCHING: scheduling: the two 0x8000 constants and the volume stores around func_800296F8
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1", func_8004FB78);
#else
extern SoundSlot D_801F985C[];
extern u16 D_800A2AE0;

s32 func_8004FB78(s32 *params) {
    SpuVoiceAttr attr;
    SoundSlot *s;
    VoiceState *v;
    s32 i;
    s32 voice;
    u16 best;
    s32 vol, pan, pitch, half, d;
    s16 end;

    if (D_800A350C->unk178C != 0) {
        params[2] = 0;
    }
    s = &D_801F985C[params[0]];
    if ((u16)D_800A33DC > 0x7FFF) {
        v = D_801C1F14;
        D_800A33DC += 0x8000;
        for (i = 0; i < 24; i++) {
            if ((u16)v->unk0 > 0x7FFF) {
                if ((u16)v->unk0 != 0xFFFF) {
                    v->unk0 += 0x8000;
                }
            } else {
                v->unk0 = 0;
            }
        }
    }
    if ((s->unkC & 1) && (u16)D_801C1F14[s->unkE].unk4 == params[0]) {
        voice = -1;
        if ((u16)D_801C1F14[s->unkE].unk0 <= (u16)D_800A33DC) {
            voice = s->unkE;
        }
    } else {
        best = s->unk4;
        voice = -1;
        for (i = 0, v = D_801C1F14; i < 24; i++, v++) {
            if ((u16)v->unk0 <= (u16)D_800A33DC) {
                break;
            }
            if ((u16)v->unk0 == 0xFFFF) {
                d = SpuGetKeyStatus(1 << i);
                if (d == 3 || d == 0) {
                    break;
                }
            }
            if ((u16)v->unk2 < best) {
                best = v->unk2;
                voice = i;
            }
        }
        if (i < 24) {
            voice = i;
        }
    }
    if (voice != -1) {
        s->unkE = voice;
        vol = params[1];
        pan = params[2];
        v = &D_801C1F14[voice];
        if (vol == -1) {
            vol = s->unk8;
        }
        vol = func_800296F8(0, vol, D_800A350C->unk1786);
        pitch = params[3];
        if (pitch == -1) {
            pitch = s->unkA;
        }
        if (s->unkC & 4) {
            v->unk0 = -1;
        } else if (s->unkC & 2) {
            v->unk0 = s->unk6 + D_800A33DC;
        } else {
            end = D_800A33DC + (s->unk6 << 12) / pitch;
            v->unk0 = end;
            if (params[5] != 0) {
                v->unk0 = end + 0x3C;
            }
        }
        v->unk2 = s->unk4;
        v->unk4 = params[0];
        v->id = D_800A2AE0;
        D_800A2AE0++;
        SpuSetKey(0, 1 << voice);
        half = vol >> 1;
        attr.mask = 0xFF93;
        d = func_800296F8(0, half, pan < 0 ? -pan : pan);
        attr.volume.right = half;
        attr.volume.left = half;
        if (pan < 0) {
            attr.volume.left += d;
            attr.volume.right -= d;
        } else {
            attr.volume.left -= d;
            attr.volume.right += d;
        }
        attr.voice = 1 << voice;
        attr.addr = s->addr;
        if (s->unkC & 4) {
            attr.loop_addr = s->addr;
            attr.mask |= 0x10000;
        }
        attr.pitch = pitch;
        attr.a_mode = 1;
        attr.s_mode = 1;
        attr.r_mode = 3;
        attr.ar = 0x20;
        attr.dr = 0;
        attr.sr = 0;
        attr.rr = 2;
        attr.sl = 0xF;
        SpuSetKeyOnWithAttr(&attr);
        v->left = attr.volume.left;
        v->right = attr.volume.right;
        if (params[4] != 0) {
            SpuSetReverbVoice(1, 1 << voice);
        } else {
            SpuSetReverbVoice(0, 1 << voice);
        }
        return voice | (v->id << 8);
    }
    return -1;
}
#endif

void func_8004FFE0(int volume, int pan) {
    SpuCommonAttr attr;

    if (D_800A350C->unk178C != 0) {
        pan = 0;
    }
    attr.mask = SPU_COMMON_MVOLL | SPU_COMMON_MVOLR;
    attr.mvol.left = volume - ((volume * pan) >> 14);
    attr.mvol.right = volume + ((volume * pan) >> 14);
    SpuSetCommonAttr(&attr);
}

void func_80050044(void) {
    SpuVoiceAttr attr;

    attr.mask = SPU_VOICE_VOLL | SPU_VOICE_VOLR;
    attr.voice = 0xFFFFFF;
    attr.volume.left = 0;
    attr.volume.right = 0;
    SpuSetVoiceAttr(&attr);
}

typedef struct {
    u8 id;
    u8 pad1;
    short left;
    short right;
    char pad6[6];
} VoiceVol;

extern VoiceVol D_801C1F1A[];

void func_80050080(void) {
    SpuVoiceAttr attr;
    int i;

    for (i = 0; i < 24; i++) {
        attr.mask = SPU_VOICE_VOLL | SPU_VOICE_VOLR;
        attr.volume.left = D_801C1F1A[i].left;
        attr.volume.right = D_801C1F1A[i].right;
        attr.voice = 1 << i;
        SpuSetVoiceAttr(&attr);
    }
}

void func_8005010C(s32 vol, s32 pan) {
    SpuCommonAttr attr;
    s32 d = (vol * pan) >> 14;

    attr.mask = 0xC0;
    attr.cd.volume.left = vol - d;
    attr.cd.volume.right = vol + d;
    SpuSetCommonAttr(&attr);
}

int func_80050158(int id, int volume, int pan) {
    SpuVoiceAttr attr;
    int voice;
    int d;

    if (D_800A350C->unk178C != 0) {
        pan = 0;
    }
    volume = func_800296F8(0, volume, D_800A350C->unk1786);
    voice = id & 0xFF;
    if (D_801C1F1A[voice].id == ((id >> 8) & 0xFF)) {
        attr.mask = SPU_VOICE_VOLL | SPU_VOICE_VOLR;
        volume >>= 1;
        d = func_800296F8(0, volume, ABS(pan));
        attr.volume.left = volume;
        attr.volume.right = volume;
        if (pan < 0) {
            attr.volume.left = d + volume;
            attr.volume.right = volume - d;
        } else {
            attr.volume.left = volume - d;
            attr.volume.right = d + volume;
        }
        attr.voice = 1 << voice;
        SpuSetVoiceAttr(&attr);
        D_801C1F1A[voice].left = attr.volume.left;
        D_801C1F1A[voice].right = attr.volume.right;
        return 0;
    }
    return -1;
}

int func_80050288(int handle, short pitch) {
    SpuVoiceAttr attr;
    int voice = handle & 0xFF;

    if (D_801C1F1A[voice].id == ((handle >> 8) & 0xFF)) {
        attr.mask = SPU_VOICE_PITCH;
        attr.pitch = pitch;
        attr.voice = 1 << voice;
        SpuSetVoiceAttr(&attr);
        return 0;
    }
    return -1;
}

int func_800502F0(int handle, short note) {
    SpuVoiceAttr attr;
    int voice = handle & 0xFF;

    if (D_801C1F1A[voice].id == ((handle >> 8) & 0xFF)) {
        attr.mask = SPU_VOICE_NOTE;
        attr.note = note;
        attr.voice = 1 << voice;
        SpuSetVoiceAttr(&attr);
        return 0;
    }
    return -1;
}

extern u16 D_800A33DC;
extern void SpuSetKey(long on_off, unsigned long voice_bit);

int func_80050358(int handle) {
    int voice = handle & 0xFF;

    if ((D_801C1F14[voice].id & 0xFF) == ((handle >> 8) & 0xFF)) {
        SpuSetKey(0, 1 << voice);
        D_801C1F14[voice].unk2 = 0;
        D_801C1F14[voice].unk0 = D_800A33DC;
        func_80050158(handle, 0, 0);
        return 0;
    }
    return -1;
}

int func_800503F0(s32 voice) {
    s32 ch = voice & 0xFF;

    if (D_801C1F1A[ch].id != ((voice >> 8) & 0xFF)) {
        return -1;
    }
    SpuSetReverbVoice(1, 1 << ch);
    return 0;
}

extern long SpuSetReverbVoice(long on_off, unsigned long voice_bit);

int func_80050448(int handle) {
    int voice = handle & 0xFF;

    if ((D_801C1F14[voice].id & 0xFF) == ((handle >> 8) & 0xFF)) {
        SpuSetReverbVoice(0, 1 << voice);
        D_801C1F14[voice].unk0 = D_800A33DC;
        return 0;
    }
    return -1;
}

int func_800504B8(int handle) {
    int voice = handle & 0xFF;

    if (D_801C1F1A[voice].id == ((handle >> 8) & 0xFF)) {
        return voice;
    }
    return -1;
}

extern SoundSlot D_801F985C[];
typedef struct {
    s32 v[14];
} Unk800504F0_Entry;

typedef struct {
    s32 count;
    s32 size;
    Unk800504F0_Entry entries[1];
} Unk800504F0;

extern u16 D_80080DB0[];

s32 func_800504F0(s32 slot, void *arg1) {
    Unk800504F0 *bank = arg1;
    s32 count = bank->count;
    Unk800504F0_Entry *e = bank->entries;
    u8 *data = (u8 *)(e + count);
    s32 addr;
    s32 i;

    addr = SpuMalloc(bank->size);
    if (addr != -1) {
        SpuSetTransferStartAddr(addr);
        SpuRead(data, bank->size);
        for (i = 0; i < count; e++, slot++, i++) {
            D_801F985C[slot].addr = addr + e->v[2];
            D_801F985C[slot].unk4 = D_80080DB0[i];
            D_801F985C[slot].unk6 = e->v[1];
            D_801F985C[slot].unk8 = e->v[4];
            D_801F985C[slot].unkA = e->v[5];
            D_801F985C[slot].unkC = e->v[3];
            D_801F985C[slot].unkE = 0;
            D_801F985C[slot].unk16 = e->v[6];
            D_801F985C[slot].unk18 = e->v[8];
            D_801F985C[slot].unk1A = e->v[9];
            D_801F985C[slot].unk1E = e->v[11];
            D_801F985C[slot].unk1C = e->v[12];
            if (e->v[7] == 0) {
                D_801F985C[slot].unk10 = 1;
            } else {
                D_801F985C[slot].unk10 = e->v[7];
            }
            if (e->v[10] == 0) {
                D_801F985C[slot].unk12 = 1;
            } else {
                D_801F985C[slot].unk12 = e->v[10];
            }
            if (e->v[13] == 0) {
                D_801F985C[slot].unk14 = 3;
            } else {
                D_801F985C[slot].unk14 = e->v[13];
            }
        }
    }
    return addr;
}

extern void SpuFree(s32 addr);

void func_80050738(s32 arg0) {
    SpuFree(arg0);
}

extern char D_801F97D4[];

void func_80050758(void) {
    SpuVoiceAttr voice;
    SpuCommonAttr common;
    SpuReverbAttr reverb;

    SsUtReverbOff();
    SpuStart();
    SpuInitMalloc(16, D_801F97D4);
    SpuSetTransferMode(SPU_TRANSFER_BY_DMA);

    common.mask = SPU_COMMON_MVOLL | SPU_COMMON_MVOLR | SPU_COMMON_CDVOLL | SPU_COMMON_CDVOLR |
                  SPU_COMMON_CDREV | SPU_COMMON_CDMIX;
    common.mvol.left = 0x3FFF;
    common.mvol.right = 0x3FFF;
    common.cd.volume.left = 0x3FFF;
    common.cd.volume.right = 0x3FFF;
    common.cd.reverb = SPU_OFF;
    common.cd.mix = SPU_ON;
    SpuSetCommonAttr(&common);

    SpuReserveReverbWorkArea(SPU_ON);
    reverb.mask = SPU_REV_MODE | SPU_REV_DEPTHL | SPU_REV_DEPTHR | SPU_REV_DELAYTIME | SPU_REV_FEEDBACK;
    reverb.mode = SPU_REV_MODE_OFF;
    SpuSetReverbModeParam(&reverb);
    SpuSetReverb(SPU_ON);

    voice.mask = SPU_VOICE_VOLL | SPU_VOICE_VOLR | SPU_VOICE_PITCH | SPU_VOICE_WDSA | SPU_VOICE_ADSR_AMODE |
                 SPU_VOICE_ADSR_SMODE | SPU_VOICE_ADSR_RMODE | SPU_VOICE_ADSR_AR | SPU_VOICE_ADSR_DR |
                 SPU_VOICE_ADSR_SR | SPU_VOICE_ADSR_RR | SPU_VOICE_ADSR_SL;
    voice.voice = SPU_ALLCH;
    voice.volume.left = 0x3FFF;
    voice.volume.right = 0x3FFF;
    voice.pitch = 0x1000;
    voice.a_mode = SPU_VOICE_LINEARIncN;
    voice.s_mode = SPU_VOICE_LINEARIncN;
    voice.r_mode = SPU_VOICE_LINEARDecN;
    voice.ar = 0;
    voice.dr = 0;
    voice.sr = 0;
    voice.rr = 0;
    voice.sl = 0xF;
    SpuSetVoiceAttr(&voice);
}

void func_80050844(void) {
    VoiceState *v;
    short i;
    short j;

    D_800A33DC = 0;
    v = D_801C1F14;
    for (i = 0; i < 24; i++) {
        for (j = 0; j < 24; j++) {
            func_80050358((v->id << 8) | j);
        }
        v->unk0 = 0;
        v->unk2 = 0;
        v->id = 0;
        v++;
    }
}

s16 func_800508F0(SVECTOR *pos) {
    s16 ang = func_80028B04((Unk8002A35C *)pos, (Unk8002A35C *)D_801F7D44->vals) - D_800A2FC4.vy;
    s16 d = ang << 20 >> 20;
    s16 r = d;
    s32 ad = ABS(d);
    s32 over = ad - 0x400;

    if (d > 0x400) {
        r = 0x400 - over;
    } else if (d < -0x400) {
        r = ad - 0x800;
    }
    return r;
}

s16 func_80050974(SVECTOR *pos, s32 arg1) {
    s32 d = func_8002A35C((Unk8002A35C *)pos, (Unk8002A35C *)D_801F7D44->vals) >> 1;

    if (d > 0x1000) {
        d = 0x1000;
    }
    return func_800296F8((s16)arg1, 0, d);
}

typedef struct {
    s16 unk0;
    s16 unk2;
    SVECTOR unk4[20];
    SVECTOR unkA4[20];
    s32 unk144[20];
    s16 unk194[20];
    s16 unk1BC[20];
    s16 unk1E4[20];
    s16 unk20C[20];
    s16 unk234[20];
    s16 unk25C[20];
} Unk800509D0_Data;

extern void *D_801F7D5C;
extern s16 D_800A320C;
void func_80050A98(void);

void func_800509D0(void) {
    void *task;
    Unk800509D0_Data *data;
    s16 i;

    task = func_80021264(func_80050A98, 1, 0x284);
    if (task != NULL) {
        D_801F7D5C = task;
        data = *(Unk800509D0_Data **)((u8 *)task + 0x1C);
        data->unk0 = 0;
        data->unk2 = -1;
        for (i = 0; i < 20; i++) {
            data->unk4[i].vx = 0;
            data->unk4[i].vy = 0;
            data->unk4[i].vz = 0;
            data->unkA4[i].vx = 0;
            data->unkA4[i].vy = 0;
            data->unkA4[i].vz = 0;
            data->unk1BC[i] = 0;
            data->unk234[i] = 0;
            data->unk194[i] = 0x1000;
            data->unk144[i] = 0;
            data->unk20C[i] = 0;
            data->unk1E4[i] = 0;
            data->unk25C[i] = 0;
        }
        D_800A320C = 0;
    }
}

typedef struct {
    s16 x, y, z;
    u8 pad6[0xEE];
    s16 unkF4;
    u8 padF6[2];
    s16 unkF8[3];
    u8 padFE[2];
    s16 unk100;
} Unk80050A98_Player;

extern s16 D_80080E32[];
extern u16 D_801F9EE6;
extern s16 D_801C0B44[];
extern Unk800AA8EC D_800AA8EC[];
extern void (*D_8008009C[])();
extern void (*D_8007FF9C[])(Unk80032344_Face *f);
extern void func_80051778(s16 id, s16 flag);
extern void func_8005217C();

// NON_MATCHING: case 1 break threads straight to the loop tail (the original branches to the j), s2/s3 swapped for f and i, D_800AAD64 base loaded before the row index
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1", func_80050A98);
#else
void func_80050A98(void) {
    Unk800509D0_Data *d = (Unk800509D0_Data *)D_800A317C->vals;
    Unk80050A98_Player *p;
    Unk80032344_Face *f;
    VECTOR scale;
    s16 xy[2];
    s32 params[6];
    s32 limit;
    s32 snd;
    s16 pitch;
    s16 vol;
    s16 draw;
    s16 big;
    s16 glow;
    s16 kind;
    s16 i;

    if (d->unk0 == 0) {
        return;
    }
    PushMatrix();
    pitch = 0x400;
    vol = 0x3FFF;
    for (i = 0; i < 20; i++) {
        d->unk25C[i]++;
        draw = 0;
        switch (d->unk20C[i]) {
        case 0:
            continue;
        case 1:
            d->unk4[i].vy += d->unk1BC[i];
            d->unk1BC[i] -= 4;
            d->unk194[i] += 0x48;
            draw = -1;
            if (d->unk4[i].pad >= d->unk4[i].vy) {
                d->unk4[i].vy = d->unk4[i].pad;
                d->unk20C[i] = 2;
            }
            break;
        case 2:
            d->unk194[i] = 0x1000;
            d->unkA4[i].vy += 0x20;
            d->unk4[i].vy = d->unk4[i].pad + D_801C0B44[i & 0xF];
            d->unk1E4[i]--;
            draw = -1;
            if (d->unk2 == 0 || D_801F7D50.unk0 == NULL) {
                break;
            }
            p = (Unk80050A98_Player *)D_801F7D50.unk0->vals;
            if (func_8002A35C((Unk8002A35C *)p, (Unk8002A35C *)&d->unk4[i]) < 0x180 && p->y - d->unk4[i].pad < 0x200) {
                kind = d->unk234[i];
                big = 0;
                func_80049820(D_80080E32[kind * 2]);
                d->unk20C[i] = 3;
                d->unk1E4[i] = 3;
                d->unk194[i] = 0x100;
                d->unkA4[i].vy = 0;
                d->unk2 = 0;
                switch (kind) {
                case 0:
                    p->unkF4 = 3;
                    func_80051778(3, -1);
                    snd = 0xD;
                    break;
                case 1:
                    p->unkF4 = 4;
                    func_80051778(4, -1);
                    snd = 0xE;
                    break;
                case 2:
                    if (p->unkF8[0] < 50) {
                        p->unkF8[0]++;
                    }
                    snd = 0x32;
                    big = -1;
                    break;
                case 3:
                    func_8005217C(p, 3);
                    snd = 0x25;
                    big = -1;
                    break;
                case 4:
                    func_8005217C(p, 12);
                    snd = 0x25;
                    big = -1;
                    break;
                case 5:
                    p->unk100 = 5;
                    snd = 0x1F;
                    vol = 0x2000;
                    break;
                case 6:
                    if (p->unkF8[1] < 50) {
                        p->unkF8[1]++;
                    }
                    snd = 0x32;
                    big = -1;
                    break;
                case 7:
                    if (p->unkF8[2] < 50) {
                        p->unkF8[2]++;
                    }
                    snd = 0x32;
                    big = -1;
                    break;
                case 8:
                    func_8005217C(p, 1);
                    snd = 0x34;
                    pitch = -1;
                    if (D_801F9EE6 == 0x400) {
                        big = -1;
                    }
                    break;
                case 9:
                case 10:
                    func_8005217C(p, 1);
                    snd = 0x20;
                    break;
                case 11:
                    p->unkF4 = 2;
                    func_80051778(2, -1);
                    snd = 0xC;
                    break;
                case 12:
                    p->unkF4 = 6;
                    func_80051778(6, -1);
                    params[0] = 0x26;
                    params[1] = 0x3FFF;
                    params[2] = 0;
                    params[3] = 0x400;
                    params[4] = 0;
                    params[5] = 1;
                    params[3] += D_801C1EF0.unk6;
                    func_8004FB78(params);
                    snd = 0xF;
                    break;
                case 13:
                    p->unkF4 = 5;
                    func_80051778(5, -1);
                    snd = 0xC;
                    break;
                default:
                    snd = 0x1F;
                    break;
                }
                if (big != 0) {
                    params[0] = snd;
                    params[1] = 0x3FFF;
                    params[2] = 0;
                    params[3] = 0x400;
                    params[4] = 0;
                    params[5] = 1;
                    params[3] += D_801C1EF0.unk6;
                    func_8004FB78(params);
                } else {
                    params[1] = vol;
                    params[0] = snd;
                    params[2] = 0;
                    params[4] = 0;
                    params[5] = 0;
                    params[3] = pitch;
                    func_8004FB78(params);
                }
            } else if (d->unk1E4[i] <= 0) {
                d->unk20C[i] = 6;
                d->unk1E4[i] = 3;
            }
            break;
        case 3:
            if (D_801F7D50.unk0 == NULL) {
                d->unk20C[i] = 0;
                break;
            }
            p = (Unk80050A98_Player *)D_801F7D50.unk0->vals;
            d->unk4[i].vx = p->x;
            d->unk4[i].vy = p->y + ((D_800A3194.vy - p->y) >> 1);
            d->unk4[i].vz = p->z;
            d->unk194[i] += 0x400;
            d->unk1E4[i] += 0x100;
            d->unkA4[i].vy += 0x40;
            if (d->unk1E4[i] >= 0x1000) {
                d->unk20C[i] = 4;
                d->unk1E4[i] = 3;
                d->unk2 = -1;
            }
            break;
        case 4:
            if (D_801F7D50.unk0 == NULL) {
                d->unk20C[i] = 0;
                break;
            }
            p = (Unk80050A98_Player *)D_801F7D50.unk0->vals;
            d->unk4[i].vx = p->x;
            d->unk4[i].vy = p->y + ((D_800A3194.vy - p->y) >> 1);
            d->unk4[i].vz = p->z;
            d->unk1E4[i] += 0x80;
            d->unkA4[i].vy += 0x40;
            if (d->unk1E4[i] >= 0x1000 || d->unk2 == 0) {
                d->unk20C[i] = 5;
                d->unk1E4[i] = 3;
            }
            break;
        case 5:
            if (D_801F7D50.unk0 == NULL) {
                d->unk20C[i] = 0;
                break;
            }
            p = (Unk80050A98_Player *)D_801F7D50.unk0->vals;
            d->unk4[i].vx = p->x;
            d->unk4[i].vy = p->y + ((D_800A3194.vy - p->y) >> 1);
            d->unk4[i].vz = p->z;
            d->unk1E4[i] += 0x80;
            d->unk4[i].vy += d->unk1E4[i];
            d->unkA4[i].vy += 0x40;
            if (d->unk1E4[i] >= 0x800) {
                d->unk20C[i] = 0;
                d->unk0--;
                continue;
            }
            break;
        case 6:
            d->unk194[i] -= 0x100;
            draw = -1;
            if (d->unk194[i] <= 0) {
                d->unk20C[i] = 0;
                d->unk0--;
                continue;
            }
            break;
        }
        scale.vx = scale.vy = scale.vz = d->unk194[i];
        f = (Unk80032344_Face *)(d->unk144[i] + 8);
        if (draw != 0 && (d->unk1E4[i] > 100 || (d->unk1E4[i] < 100 && (d->unk1E4[i] & 4)))) {
            func_8002A270((Unk8002A35C *)&d->unk4[i], 2);
        }
        LoadAverageShort12(&d->unk4[i], &D_800A3194, 0x1000, -0x1000, &D_800A349C);
        ApplyMatrix(&D_801C0B64, &D_800A349C, &D_801C1EC4);
        RotMatrix(&d->unkA4[i], &D_801FB868);
        ScaleMatrix(&D_801FB868, &scale);
        MulMatrix2(&D_801C0B64, &D_801FB868);
        SetRotMatrix(&D_801FB868);
        func_80070C9C(&D_801FB868, &D_801C1EC4);
        SetTransMatrix(&D_801FB868);
        D_800A326C = RotTransPers(&D_800A2A10, (s32 *)xy, (s32 *)&D_800A2EFC, &D_800A3394) * 4;
        if (D_800A326C < 0x80 || (u16)(xy[0] + 0x50) >= 0x1E1 || (u16)(xy[1] + 0x50) >= 0x1E1) {
            continue;
        }
        glow = d->unk1E4[i] & 0xF;
        if (glow >= 8) {
            glow = 15 - glow;
        }
        glow <<= 8;
        if ((u16)(d->unk20C[i] - 3) < 3) {
            do {
                D_8008009C[f->flags & 0x1F](f);
            } while (!((f++)->flags & 0x80));
        } else if (!(d->unk25C[i] & 1)) {
            limit = (s32)((u8 *)&D_800AA8EC[D_800A333C] + 0x478);
            do {
                if ((s32)D_800A30A4 >= limit) {
                    break;
                }
                f->flags = glow | (u8)f->flags;
                D_8007FF9C[f->flags & 0x1F](f);
                f->flags = (u8)f->flags | 0x300;
            } while (!((f++)->flags & 0x80));
        }
    }
    PopMatrix();
}
#endif

#ifndef NON_MATCHING
INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", jtbl_8007AEE0);
#endif

#ifndef NON_MATCHING
INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", jtbl_8007AF00);
#endif

typedef struct {
    s16 count;
    s16 pad2;
    SVECTOR pos[20];
    SVECTOR rot[20];
    s32 model[20];
    s16 unk194[20];
    s16 unk1BC[20];
    s16 unk1E4[20];
    s16 active[20];
    s16 type[20];
    s16 serial[20];
} Unk800514D8;

extern struct {
    s16 model;
    s16 pad;
} D_80080E30[];

void func_800514D8(SVECTOR *pos, SVECTOR *rot, s16 type) {
    Unk800514D8 *list = (Unk800514D8 *)((struct Task *)D_801F7D5C)->vals;
    s16 t1[5] = { 0, 1, 0xB, 0xD, 0xC };
    s16 t2[3] = { 2, 6, 7 };
    s16 t3[3] = { 8, 9, 0xA };
    s16 t4[2] = { 3, 4 };
    s16 v, i, serial;

    if (list->count == 20) {
        return;
    }
    switch (type) {
    case 0:
        return;
    case 1:
        v = t1[(s16)func_8001E9DC(5)];
        break;
    case 2:
        v = t2[(s16)func_8001E9DC(3)];
        break;
    case 3:
        v = t3[(s16)func_8001E9DC(3)];
        break;
    case 4:
        v = t4[(s16)func_8001E9DC(2)];
        break;
    default:
        v = type - 5;
        break;
    }
    for (i = 0; i < 20; i++) {
        if (list->active[i] == 0) {
            break;
        }
    }
    list->count++;
    list->pos[i].vx = pos->vx;
    list->pos[i].vy = pos->vy + 0x100;
    list->pos[i].vz = pos->vz;
    serial = D_800A320C;
    list->pos[i].pad = pos->vy + 0x100;
    list->rot[i].vx = rot->vx;
    list->rot[i].vy = rot->vy;
    list->rot[i].vz = rot->vz;
    D_800A320C = serial + 1;
    list->model[i] = D_801D70F0[D_80080E30[v].model];
    list->type[i] = v;
    list->unk194[i] = 0x80;
    list->unk1BC[i] = 100;
    list->active[i] = 1;
    list->unk1E4[i] = 300;
    list->serial[i] = serial;
}

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2AF8);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2AFC);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2B04);

typedef struct {
    s16 unk0;
    s16 pad2[2];
    s16 unk6;
    s16 pad8[14];
    s16 unk24;
    s16 pad26[2];
    s16 unk2A;
} Unk80051778_Ctl;

typedef struct {
    u8 pad0[0x2C];
    s16 unk2C;
    u8 pad2E[0x64 - 0x2E];
    Anim anim;
} Unk80051778_Obj;

extern void *D_801F7D60;
extern const s16 D_8007C570[];
extern const s16 D_8007C590[];

void func_80051778(s16 id, s16 flag) {
    Unk80051778_Ctl *c = (Unk80051778_Ctl *)((struct Task *)D_801F7D60)->vals;
    Unk80051778_Obj *obj;
    s16 *p;

    if (D_801F7D50.unk0 == NULL) {
        return;
    }
    obj = (Unk80051778_Obj *)D_801F7D50.unk0->vals;
    p = (s16 *)((u8 *)obj + 0x114);
    if (flag) {
        if (c->unk6 != id) {
            if (obj->unk2C == 12) {
                func_80024DA8(&obj->anim, D_8007C550[id], -1, 0x52, 3);
            } else if (obj->unk2C == 1) {
                func_80024DA8(&obj->anim, D_8007C590[id], -1, -0x15E, 3);
            } else if (obj->unk2C == 2) {
                func_80024DA8(&obj->anim, D_8007C590[id], -1, 0x15E, 3);
            } else if (obj->unk2C != 5 && obj->unk2C != 6) {
                func_80024DA8(&obj->anim, D_8007C570[id], -1, 0x52, 3);
            }
            c->unk6 = id;
            c->unk0 = 1;
            if (c->unk6 == 3 || c->unk6 == 4 || c->unk6 == 6) {
                p[5] = -1;
            }
            *(s16 *)((u8 *)obj + 0xF6) = 30;
        } else {
            if (c->unk6 == 3 || c->unk6 == 4 || c->unk6 == 6) {
                *(s16 *)((u8 *)obj + 0x11E) = -1;
            }
            *(s16 *)((u8 *)obj + 0xF6) += 30;
        }
    } else if (c->unk2A != id) {
        c->unk2A = id;
        c->unk24 = 1;
    }
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 padE;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 pad1C;
    s32 unk20;
    s16 unk24;
    s16 unk26;
    s16 unk28;
    s16 unk2A;
    s16 unk2C;
    s16 unk2E;
    s16 unk30;
    s16 pad32;
    s32 unk34;
    s32 unk38;
    s32 unk3C;
    s32 pad40;
    s32 unk44;
} Unk80051960;

extern void *D_801F7D60;
extern s16 D_80080E68[];
extern s16 D_80080E78[];
extern void func_80051AC0(void);

void func_80051960(void) {
    void *task;
    Unk80051960 *data;

    task = func_80021264(func_80051AC0, 1, 0x48);
    if (task != NULL) {
        D_801F7D60 = task;
        data = *(Unk80051960 **)((u8 *)task + 0x1C);
        data->unk0 = 0;
        data->unk2 = D_80080E78[D_801D2068.unk2E.unk8];
        data->unk4 = D_801D2068.unk2E.unk8;
        data->unk6 = D_801D2068.unk2E.unk8;
        data->unk10 = D_80080E78[D_801D2068.unk2E.unk8];
        data->unk14 = D_80080E78[D_801D2068.unk2E.unk8];
        data->unk18 = D_80080E78[D_801D2068.unk2E.unk8];
        data->unk8 = 0x800;
        data->unkA = 0;
        data->unkC = 0;
        data->unk20 = D_801D70F0[D_80080E68[D_801D2068.unk2E.unk8]];
        data->unk24 = 0;
        data->unk26 = 0x2000;
        data->unk28 = 0;
        data->unk2A = 0;
        data->unk34 = 0x2000;
        data->unk38 = 0x2000;
        data->unk3C = 0x2000;
        data->unk2C = 0x800;
        data->unk2E = 0;
        data->unk30 = -0x200;
        data->unk44 = D_801D70F0[30];
    }
}

typedef struct {
    s16 state;
    s16 val;
    s16 cur;
    s16 idx;
    SVECTOR rot;
    VECTOR scale;
    u8 *model;
} Unk80051AC0_Part;

typedef struct {
    Unk80051AC0_Part part[2];
} Unk80051AC0;

typedef struct {
    u8 pad0[0xF6];
    s16 unkF6;
    s16 unkF8[3];
    s16 unkFE;
} Unk80051AC0_Owner;

typedef struct {
    u8 r, g, b, a;
} Unk80051AC0_Color;

typedef struct {
    s16 v[3];
} Unk80051AC0_Tbl;

extern Unk80051AC0_Color D_800A2AF8;
extern Unk80051AC0_Tbl D_800A2AFC;
extern Unk80051AC0_Tbl D_800A2B04;
extern s16 D_80080E68[];
extern s16 D_80080E78[];
extern void func_800547B0(short x, short y, int value, int d, int a, int b, int c);
extern void func_80051DF8(u8 *model, SVECTOR *rot, VECTOR *scale);
extern void func_80070FBC(s32 a, s32 b);

void func_80051AC0(void) {
    Unk80051AC0 *d = (Unk80051AC0 *)D_800A317C->vals;
    Unk80051AC0_Color c = D_800A2AF8;
    Unk80051AC0_Tbl start = D_800A2AFC;
    Unk80051AC0_Tbl end = D_800A2B04;
    Unk80051AC0_Owner *o;
    s16 h;

    if (D_801F7D50.unk0 == NULL) {
        return;
    }
    o = (Unk80051AC0_Owner *)D_801F7D50.unk0->vals;
    switch (d->part[0].state) {
    case 1:
        d->part[0].val -= 0x400;
        if (d->part[0].val < 0x400) {
            d->part[0].val = 0x200;
            d->part[0].state++;
            d->part[0].model = (u8 *)D_801D70F0[D_80080E68[d->part[0].idx]];
            d->part[0].cur = d->part[0].idx;
        }
        break;
    case 2:
        d->part[0].val += 0x400;
        if (D_80080E78[d->part[0].idx] < d->part[0].val) {
            d->part[0].val = D_80080E78[d->part[0].idx];
            d->part[0].state = 0;
        }
        break;
    }
    d->part[0].scale.vx = d->part[0].scale.vy = d->part[0].scale.vz = d->part[0].val;
    switch (d->part[1].state) {
    case 1:
        d->part[1].val -= 0x400;
        if (d->part[1].val < 0x400) {
            d->part[1].val = 0x200;
            d->part[1].state++;
            d->part[1].model = (u8 *)D_801D70F0[start.v[d->part[1].idx]];
            d->part[1].cur = d->part[1].idx;
        }
        break;
    case 2:
        d->part[1].val += 0x400;
        if (end.v[d->part[1].idx] < d->part[1].val) {
            d->part[1].val = end.v[d->part[1].idx];
            d->part[1].state = 0;
        }
        break;
    }
    d->part[1].scale.vx = d->part[1].scale.vy = d->part[1].scale.vz = d->part[1].val;
    func_800547B0(0x5E, 0x20, o->unkF8[o->unkFE], 0x300, 0x140, (int)&c, (int)&c);
    func_800547B0(0xE6, 0x20, o->unkF6, 0x300, 0x140, (int)&c, (int)&c);
    PushMatrix();
    func_80070FBC(0xE6, 0x22);
    func_80051DF8(d->part[0].model + 8, &d->part[0].rot, &d->part[0].scale);
    func_80070FBC(0x5E, 0x22);
    func_80051DF8(d->part[1].model + 8, &d->part[1].rot, &d->part[1].scale);
    PopMatrix();
    h = D_800A33C4;
    func_80070FBC(0xA0, h >> 1);
    d->part[0].rot.vy += 0x20;
    d->part[1].rot.vy -= 0x20;
}

// NON_MATCHING: the copy of scale into s0 is scheduled first instead of into the RotMatrix delay slot, 3 lines
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1", func_80051DF8);
#else
extern s32 D_800A2EFC;
extern s32 D_800A326C;
extern s32 D_800A3394;

void func_80051DF8(u8 *model, SVECTOR *rot, VECTOR *scale) {
    Unk80022D60_Face *f = (Unk80022D60_Face *)model;
    VECTOR pos;
    Unk8002CE64_Prim *p;
    Unk80022D60_FT3 *ft;
    u16 *tex;
    s16 mirror;

    pos.vy = 0;
    pos.vz = 0x1000;
    pos.vx = 0;
    RotMatrix(rot, &D_801FB868);
    ScaleMatrix(&D_801FB868, scale);
    SetRotMatrix(&D_801FB868);
    func_80070C9C(&D_801FB868, &pos);
    SetTransMatrix(&D_801FB868);
    do {
        mirror = 0;
        switch (*(u16 *)&f->type & 0x1F) {
        case 11:
        case 14:
        case 15:
            mirror = -1;
        case 0:
        case 1:
        case 4:
        case 5:
        case 8:
        case 9:
        case 10:
        case 12:
        case 13:
        case 16:
        case 17:
        case 20:
        case 21:
        case 24:
        case 25:
        case 26:
        case 27:
        case 28:
        case 29:
        case 30:
        case 31:
            p = D_800A3374;
            if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &p->xy0, &p->xy1, &p->xy3, &p->xy2,
                          &D_800A2EFC, &D_800A326C, &D_800A3394) > 0) {
                if (mirror == -1) {
                    tex = (u16 *)((u8 *)D_800A3154 + f->tex);
                    p->uv1 = tex[0];
                    p->uv0 = tex[2];
                    p->uv3 = tex[4];
                    p->uv2 = tex[6];
                    p->clut = tex[f->clut + 14];
                    p->tpage = tex[3];
                } else {
                    tex = (u16 *)((u8 *)D_800A3154 + f->tex);
                    p->uv0 = tex[0];
                    *(u32 *)&p->uv1 = *(u32 *)(tex + 2);
                    p->uv2 = tex[4];
                    p->uv3 = tex[6];
                    p->clut = tex[f->clut + 14];
                }
                setlen(p, 9);
                setcode(p, 0x2D);
                addPrim(D_800A32E4 + 2, p);
                p++;
                D_800A3374 = p;
            }
            break;
        case 2:
        case 3:
        case 6:
        case 7:
        case 18:
        case 19:
        case 22:
        case 23:
            ft = D_800A3374;
            if (RotNclip3(f->v[2], f->v[1], f->v[0], &ft->xy0, &ft->xy1, &ft->xy2,
                          &D_800A2EFC, &D_800A326C, &D_800A3394) > 0) {
                tex = (u16 *)((u8 *)D_800A3154 + f->tex);
                ft->uv0 = tex[0];
                ft->uv1 = *(u32 *)(tex + 2);
                ft->uv2 = tex[4];
                ft->clut = tex[f->clut + 14];
                setlen(ft, 7);
                setcode(ft, 0x25);
                addPrim(D_800A32E4 + 2, ft);
                ft++;
                D_800A3374 = ft;
            }
            break;
        }
    } while (!(*(u16 *)&(f++)->type & 0x80));
}
#endif

#ifndef NON_MATCHING
INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", jtbl_8007AF60);
#endif

void func_8005217C(obj, n)
Unk80045164 *obj;
s16 n;
{
    s16 i;

    obj->unkF2 += n;
    if (obj->unkF2 >= 12) {
        D_801D2068.unk8[0] = 0;
        D_801D2068.unk8[1] = 0;
        D_801D2068.unk8[2] = 0;
        D_801D2068.unk8[3] = 0;
        obj->unkF2 = 12;
        return;
    }
    if (n != 0) {
        i = 3;
        do {
            if (D_801D2068.unk8[i] != 0) {
                D_801D2068.unk8[i]--;
                n--;
            } else if (--i < 0) {
                break;
            }
        } while (n != 0);
    }
}

typedef struct {
    RECT rect[2];
    s16 file;
    u8 pad12[6];
    u32 start;
    u32 end;
    s16 mode;
} Unk8005231C_Info;

typedef struct {
    u32 *vlcbuf[2];
    u32 *imgbuf[2];
    u32 *ring;
    u8 loc[4];
    RECT rect[2];
    RECT slice;
    s32 unk30;
    s32 unk34;
    s32 unk38;
    s32 unk3C;
    s32 unk40;
    s32 unk44;
    s32 unk48;
    s32 unk4C;
    s32 unk50;
    s32 unk54;
    s32 unk58;
    s32 unk5C;
    s32 unk60;
    Unk8005231C_Info *info;
    s32 pad68;
    s16 unk6C;
    s16 unk6E;
    s16 unk70;
    u16 unk72;
    s16 unk74;
} Unk8005231C;

extern int CdRead2(long mode);
extern void func_8003E3CC(void);
extern void func_80052DB8(void);
extern u8 *D_800A2C0C;

s16 func_80052234(Unk8005231C *movie) {
    u8 result[8];
    s16 fail = -1;
    s16 i = 59;

    do {
        if (CdControl(0x15, movie->loc, 0) != 0) {
            fail = 0;
            break;
        }
        if (CdControl(0x15, D_800A2C0C + 0xCA8, 0) == 0) {
            func_8003E3CC();
        }
    } while (i--);

    if (fail) {
        func_80052DB8();
        func_8003E3CC();
        return 0;
    }

    fail = -1;
    i = 59;
    do {
        if (CdRead2(0x1C0) != 0) {
            fail = 0;
            break;
        }
    } while (i--);

    if (fail) {
        func_80052DB8();
        func_8003E3CC();
        return 0;
    }
    return -1;
}

extern void CdReadCallback(void (*func)());
extern void DecDCTReset(s32 mode);
extern void DecDCToutCallback(void (*func)());
extern void StSetRing(u32 *ring_addr, u32 ring_size);
extern void StSetStream(u32 mode, u32 start_frame, u32 end_frame, void (*func1)(), void (*func2)());

s16 func_8005231C(void (*outFunc)(), void (*endFunc)(), Unk8005231C *movie) {
    movie->unk4C = 0;
    CdReadCallback(0);
    DecDCTReset(0);
    DecDCToutCallback(outFunc);
    StSetRing(movie->ring, 0x23);
    StSetStream(movie->info->mode, movie->info->start, movie->info->end, 0, endFunc);
    return func_80052234(movie);
}

void func_800523AC(Unk8005231C *movie) {
    Unk8005231C_Info *info = movie->info;

    movie->unk40 = info->mode;
    movie->unk34 = movie->unk30 = D_800A333C;
    movie->unk74 = 0;
    movie->unk38 = 0;
    movie->unk3C = -1;
    movie->rect[0].x = info->rect[0].x;
    movie->rect[0].y = info->rect[0].y;
    movie->rect[0].w = info->rect[0].w;
    movie->rect[0].h = info->rect[0].h;
    movie->rect[1].x = info->rect[1].x;
    movie->rect[1].y = info->rect[1].y;
    movie->rect[1].w = info->rect[1].w;
    movie->rect[1].h = info->rect[1].h;
    if (movie->unk34 == 0) {
        movie->slice.x = info->rect[0].x;
        movie->slice.y = info->rect[0].y;
        movie->slice.w = 16;
        movie->slice.h = info->rect[0].h;
    } else {
        movie->slice.x = info->rect[1].x;
        movie->slice.y = info->rect[1].y;
        movie->slice.w = 16;
        movie->slice.h = info->rect[1].h;
    }
}

typedef struct {
    s16 x, y;
    s32 pad;
} Unk8005286C_Entry;

typedef struct {
    u8 pad0[0x18];
    Unk8005286C_Entry unk18[2];
    s16 unk28;
    s16 unk2A;
    u8 pad2C[8];
    s32 unk34;
    s32 unk38;
    u8 pad3C[0x10];
    s32 unk4C;
} Unk8005286C;

extern struct {
    u8 pad[0x1C];
    Unk8005286C *unk1C;
} *D_801F7D64;

extern void LoadImage(RECT *rect, u32 *p);
extern void DecDCTout(u32 *buf, s32 size);

void func_80052488(void) {
    Unk8005231C *movie = (Unk8005231C *)D_801F7D64->unk1C;
    int rem;

    LoadImage(&movie->slice, movie->imgbuf[movie->unk74]);
    movie->unk74 = !movie->unk74;
    rem = movie->rect[movie->unk34].w % 16;
    if (movie->unk50 && rem) {
        movie->slice.x += rem;
        movie->unk50 = 0;
    } else {
        movie->slice.x += 16;
    }
    if (movie->slice.x < movie->rect[movie->unk34].x + movie->rect[movie->unk34].w) {
        DecDCTout(movie->imgbuf[movie->unk74], ((movie->slice.w - 1) / 16 + 1) * (((movie->slice.h - 1) / 16 + 1) << 8) >> 1);
    } else {
        movie->unk38 = 1;
        movie->unk50 = 1;
        movie->unk34 = !movie->unk34;
        movie->slice.x = movie->rect[movie->unk34].x;
        movie->slice.y = 31;
    }
}

typedef struct {
    u16 id;
    u16 type;
    u16 secCount;
    u16 nSectors;
    u32 frameCount;
    u32 frameSize;
    u16 width;
    u16 height;
    u32 headm;
    u32 headv;
} StHEADER;

extern s32 StGetNext(u32 **addr, u32 **header);
extern s32 StFreeRing(u32 *base);
extern s16 D_800A33EC;

u32 *func_800525F8(Unk8005231C *dec) {
    RECT rect;
    u32 *addr;
    StHEADER *sector;
    s32 cnt = 60000;

    while (StGetNext(&addr, (u32 **)&sector)) {
        if (--cnt == 0) {
            return NULL;
        }
    }
    dec->unk72++;
    if (addr[0] != sector->headm || addr[1] != sector->headv) {
        StFreeRing(addr);
        return NULL;
    }
    if (!dec->unk54) {
        dec->unk44 = dec->unk48 / 2048;
        dec->unk44 = dec->unk44 / sector->nSectors;
        dec->unk54 = 1;
    }
    if (sector->frameCount >= dec->info->end || sector->frameCount < dec->unk70) {
        dec->unk4C = 1;
    }
    if (sector->frameCount >= dec->info->end - 20) {
        D_800A33EC = -1;
    }
    dec->unk70 = sector->frameCount;
    if (dec->unk58 != sector->width || dec->unk5C != sector->height) {
        dec->unk58 = sector->width;
        dec->unk5C = sector->height;
        rect.x = 0;
        rect.y = 0;
        rect.w = dec->unk58;
        rect.h = dec->unk5C;
    }
    dec->rect[0].w = dec->rect[1].w = dec->unk58;
    dec->rect[0].h = dec->rect[1].h = dec->unk5C;
    dec->slice.h = dec->unk5C;
    return addr;
}

typedef struct {
    u32 *vlcbuf[2];
    u8 pad8[0x28];
    s32 vlcid;
} Unk800527E8;

extern s32 DecDCTvlc(u32 *bs, u32 *buf);
extern s32 StFreeRing(u32 *base);
u32 *func_800525F8(Unk8005231C *dec);

s32 func_800527E8(Unk800527E8 *dec) {
    u32 *frame;
    s32 tries;

    for (tries = 100; tries != 0;) {
        frame = func_800525F8((Unk8005231C *)dec);
        tries--;
        if (frame != NULL) {
            dec->vlcid ^= 1;
            DecDCTvlc(frame, dec->vlcbuf[dec->vlcid]);
            StFreeRing(frame);
            return 0;
        }
    }
    return -1;
}

void func_8005286C(void) {
    Unk8005286C *p = D_801F7D64->unk1C;
    volatile s32 timeout = 60000;

    while (p->unk38 == 0) {
        if (--timeout == 0) {
            p->unk38 = 1;
            p->unk34 = !p->unk34;
            p->unk28 = p->unk18[p->unk34].x;
            p->unk2A = p->unk18[p->unk34].y;
        }
    }
    p->unk38 = 0;
}

s32 func_80052910(void) {
    D_801F7D64->unk1C->unk4C = -1;
    return 0;
}

// NON_MATCHING: the original keeps the dead first store to unk60 (movie->info->mode != 0), 6 lines; a volatile unk60 keeps it
// but lets the func_8005231C argument setup move into the load-delay slots (12 lines), and an empty loop does not keep it
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1", func_80052930);
#else
extern Unk8005231C_Info D_80080E88[];
extern RECT D_800A2B0C;
extern void *D_800A3094;
extern s16 D_800A335C;
extern s16 D_800A34BC;
extern s16 D_800A30CC;
extern void func_80052C14(void);
extern void func_8005010C(s32 a, s32 b);

extern Unk8003BA6C_Task *D_801F7D3C[];

void func_80052930(s16 id, s16 arg1) {
    RECT rect = D_800A2B0C;
    SVECTOR unused[3];
    Unk8005231C *movie;
    Unk8003BA6C_Task *task;
    s16 i;

    D_800A34BC = 0;
    D_800A33EC = -1;
    task = func_80021264(func_80052C14, 1, 0x78);
    if (task == NULL) {
        return;
    }
    D_801F7D3C[10] = task;
    movie = (Unk8005231C *)task->data;
    D_800A30CC = 0;
    LoadImage(&rect, (u32 *)D_800A30B4);
    DrawSync(0);
    movie->info = &D_80080E88[id];
    movie->unk50 = 1;
    movie->unk54 = 0;
    movie->unk58 = 0;
    movie->unk5C = 0;
    D_800A335C = -1;
    D_800A3094 = D_800A33E4;
    D_800A33E4 = D_800A30B4;
    movie->loc[0] = ((CdFileEntry *)D_800A2C0C)[movie->info->file].loc[0];
    movie->loc[1] = ((CdFileEntry *)D_800A2C0C)[movie->info->file].loc[1];
    movie->loc[2] = ((CdFileEntry *)D_800A2C0C)[movie->info->file].loc[2];
    movie->unk48 = ((CdFileEntry *)D_800A2C0C)[movie->info->file].size;
    for (i = 0; i < 2; i++) {
        if ((movie->vlcbuf[i] = func_8001FE84(0x9400)) == NULL ||
            (movie->imgbuf[i] = func_8001FE84(movie->info->rect[0].h << 5)) == NULL) {
            goto nomem;
        }
    }
    if ((movie->ring = func_8001FE84(0x11800)) != NULL) {
        func_800523AC(movie);
        movie->unk60 = movie->info->mode != 0;
        movie->unk60 = 0;
        movie->unk6C = 0;
        movie->unk6E = arg1;
        if (func_8005231C(func_80052488, func_80052910, movie) == 0 ||
            (movie->unk70 = 0, movie->unk72 = 0, func_8005010C(0x3FFF, 0), func_800527E8((Unk800527E8 *)movie) == -1)) {
            D_800A34BC = 0;
            D_800A33EC = -1;
            return;
        }
    } else {
    nomem:
        D_800A30CC = 1;
        return;
    }
    D_800A34BC = -1;
    D_800A33EC = 0;
}
#endif

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2B0C);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2B14);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2B1C);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2B24);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2B2C);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2B30);

extern s16 D_800A34BC;
extern s16 D_800A30CC;
extern void DecDCTin(u32 *buf, s32 mode);
extern void func_80074D48(void);
extern void CdDataCallback(void (*func)());
extern void CdReadyCallback(void (*func)());

void func_80052C14(void) {
    Unk8005231C *movie = (Unk8005231C *)D_800A317C->vals;
    s16 ok;
    u8 param[8];

    if (D_800A34BC != 0) {
        ok = -1;
        D_800A34BC = ok;
        if (D_800A30CC != 0) {
            ok = --D_800A30CC != 0 ? -1 : 0;
        }
        if (movie->unk4C == 0 && ok) {
            DecDCTin(movie->vlcbuf[movie->unk30], movie->unk60);
            DecDCTout(movie->imgbuf[movie->unk74], ((movie->slice.w - 1) / 16 + 1) * (((movie->slice.h - 1) / 16 + 1) << 8) >> 1);
            if (func_800527E8((Unk800527E8 *)movie) == -1) {
                func_80052DB8();
                func_8003E3CC();
            } else {
                func_8005286C();
                movie->unk3C = 0;
                return;
            }
        } else {
            param[0] = 0x80;
            CdControlB(0xE, param, 0);
            DecDCToutCallback(0);
            func_80074D48();
            CdDataCallback(0);
            CdReadyCallback(0);
            CdControlB(9, 0, 0);
            func_8005010C(D_800A350C->unk1784 * 4, 0);
        }
        D_800A34BC = 0;
    }
    func_80021554();
}

void func_80052DB8(void) {
    u8 param[4];

    DecDCTReset(0);
    param[0] = 0x80;
    CdControlB(0xE, param, 0);
    DecDCToutCallback(0);
    CdDataCallback(0);
    CdReadyCallback(0);
    CdControlB(9, 0, 0);
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 pad6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
} Unk80052E18;

extern s16 D_800A347C;
void func_80052E88(void);

void func_80052E18(s32 arg0) {
    Unk8003BA6C_Task *task;
    Unk80052E18 *d;

    task = func_80021264(func_80052E88, 4, 0x12);
    if (task != NULL) {
        d = (Unk80052E18 *)task->data;
        D_800A347C = -1;
        d->unk0 = 0;
        d->unk2 = 0;
        d->unk4 = arg0;
        d->unk8 = 0x280;
        d->unkA = 0;
        d->unkC = 0x140;
        d->unkE = 0x100;
    }
}

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    s16 x1, y1;
    s16 x2, y2;
    s16 x3, y3;
} Unk80052E88_Prim;

typedef struct {
    s16 state;
    s16 alpha;
    s16 next;
    u8 pad6[2];
    RECT rect;
    s16 timer;
} Unk80052E88;

extern RECT D_800A2B14;
extern void (*D_80080EF4[])(void);
extern void *D_800A3094;
extern s16 D_800A335C;
extern s16 D_800A327C;
extern void StoreImage(RECT *rect, u32 *p);
extern void func_80050044(void);
extern void func_80050844(void);
extern void func_800689BC(void);
extern u16 GetTPage(s32 tp, s32 abr, s32 x, s32 y);
extern void SetDrawMode(DR_MODE *p, s32 dfe, s32 dtd, s32 tpage, RECT *tw);

void func_80052E88(void) {
    Unk80052E88 *d = (Unk80052E88 *)D_800A317C->vals;
    RECT unused = D_800A2B14;
    Unk80052E88_Prim *p;

    switch (d->state) {
    case 0:
        d->alpha += 16;
        if (d->alpha == 0x100) {
            d->alpha = 0xFF;
        }
        if (d->alpha > 0x100) {
            D_800A327C = 0;
            d->alpha = 0xFF;
            d->timer = 2;
            d->state++;
        }
        func_8004FFE0(0x4000 - (d->alpha << 6), 0);
        break;
    case 1:
        if (d->timer != 0) {
            d->timer--;
            break;
        }
        func_80020340();
        if (D_800A335C != 0) {
            DrawSync(0);
            StoreImage(&d->rect, (u32 *)D_800A30B4);
            DrawSync(0);
            D_800A335C = 0;
            D_800A33E4 = D_800A3094;
        }
        if (D_800A2FFC != 0) {
            func_800689BC();
            D_800A2FFC = 0;
        }
        D_80080EF4[d->next]();
        d->state++;
        func_80050044();
        func_80050844();
        break;
    case 2:
        d->alpha -= 16;
        if (d->alpha < 0) {
            d->alpha = 0;
            D_800A347C = 0;
            func_80021554();
        }
        func_8004FFE0(0x4000 - (d->alpha << 6), 0);
        break;
    }
    p = D_800A3374;
    p->x0 = 0;
    p->y0 = 0;
    p->x1 = 320;
    p->y1 = 0;
    p->x2 = 0;
    p->y2 = D_800A33C4;
    p->x3 = 320;
    p->y3 = D_800A33C4;
    p->r0 = d->alpha;
    p->g0 = d->alpha;
    p->b0 = d->alpha;
    setlen(p, 5);
    setcode(p, 0x2A);
    addPrim(D_800A32E4, p);
    p++;
    SetDrawMode((DR_MODE *)p, 1, 1, GetTPage(0, 2, 0, 0x100), NULL);
    addPrim(D_800A32E4, (DR_MODE *)p);
    D_800A3374 = (DR_MODE *)p + 1;
}

extern RECT D_800A2B1C;
extern s32 ClearImage(RECT *rect, u8 r, u8 g, u8 b);
extern s32 DrawSync(s32 mode);
extern void SetDispMask(s32 mask);
extern u32 *ClearOTagR(u32 *ot, s32 n);
extern u32 D_800A80E8[];
extern u32 D_800B5D10[];
extern s16 D_800A3514;
extern s16 D_800A315C;
extern void func_8001F778(void);
extern void func_8001ED6C(void);
extern void func_80020468(void);

void func_800531B0(void) {
    RECT rect = D_800A2B1C;

    D_800A3514 = 0;
    func_80021698(0xF);
    SetDispMask(0);
    DrawSync(0);
    VSync(0);
    ClearOTagR(D_800A80E8, 0xA00);
    ClearOTagR(D_800B5D10, 0xA00);
    ClearImage(&rect, 0, 0, 0);
    DrawSync(0);
    VSync(0);
    SetDispMask(1);
    func_8001F778();
    if (D_801D2068.unk2E.unk6 < 0) {
        D_800A315C = -1;
    }
    func_8001ED6C();
    D_800A2F0C = 11;
    func_80020468();
    D_800A3514 = 0;
    ((struct Task *)D_801F7D24)->vals->pad0 = 0;
}

extern s16 D_800A34C4;
extern s16 D_800A346C;
extern void func_800534E0(void);
extern void func_80060370();

void func_800532BC(void) {
    s16 r;
    Unk8003BA6C_Task *task;

    func_80021698(0xF);
    func_8001FDE4();
    D_800A2F14 = 0;
    switch (D_800A307C) {
    case 3:
    case 8:
    case 13:
    case 18:
    case 22:
        if (D_800A2F74 == 0) {
            D_800A2EF0 = 0;
            D_800A307C++;
            r = 0;
        } else {
            D_800A2F14 = -1;
            D_800A2EF0 = -1;
            r = 0;
        }
        break;
    case 4:
    case 9:
    case 14:
    case 19:
    case 23:
        r = -(D_800A2EF0 != 0);
        break;
    default:
        r = 0;
        break;
    }
    if (D_801D2068.unk2E.unk6 >= 0) {
        if (D_800A34C4 == 0) {
            D_800A346C = 0;
        } else {
            D_800A346C = 4;
        }
    } else {
        D_800A346C = 1;
    }
    if (D_800A346C != 1) {
        if (r == 0) {
            func_800403C8();
            D_800A2F0C = 1;
            D_800A2FEC = 0;
            func_80021264(func_8003E85C, 1, 0x2C);
        } else {
            task = func_80021264(func_80060370, 1, 0x324);
            if (task != NULL) {
                D_800A2F0C = 6;
                task->data->unk0 = 0;
            }
        }
    } else {
        func_800534E0();
    }
}

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007B034);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007B040);


extern void func_80021698(s16);
extern void func_80052930(s16, s16);
extern void func_8006A4C4(void);
extern void func_8006A6A8(void);
extern void func_80053538();
extern s16 D_800A2F0C;
extern u8 D_801C1B9E;

void func_80053464(void) {
    Unk8003BA6C_Data *data;

    func_80021698(3);
    data = func_80021264(func_80053538, 1, 4)->data;
    D_800A2F0C = 7;
    func_8006A4C4();
    D_801C1B9E = 100;
    func_8006A6A8();
    data->unk0 = 16;
    data->unk2 = 0;
    func_80052930(1, -1);
}

void func_800534E0(void) {
    Unk8003BA6C_Task *task;
    Unk8003BA6C_Data *data;

    task = func_80021264(func_80053538, 1, 4);
    D_800A2F0C = 8;
    data = task->data;
    data->unk0 = 0x10;
    data->unk2 = 1;
    func_80052930(2, -1);
}

typedef struct {
    s16 unk0;
    s16 unk2;
} Unk80053538;

extern char D_8007B034[];
extern char D_8007B040[];
extern u8 D_800A2A3C[];
extern u8 D_800A2A40[];
extern s16 D_800A33EC;
extern volatile u16 D_800A32AC[];
extern s16 D_800A30CC;

void func_80053538(void) {
    Unk80053538 *d = (Unk80053538 *)D_800A317C->vals;

    if (d->unk2 != 0) {
        func_80053864(160, D_800A33C4 >> 1, D_8007B034, 0x800, 0x400, D_800A2A3C, D_800A2A40);
    } else {
        func_80053864(160, D_800A33C4 >> 1, D_8007B040, 0x800, 0x400, D_800A2A3C, D_800A2A40);
    }
    if (d->unk0 != 0) {
        d->unk0--;
    } else if (D_800A33EC != 0 || (d->unk2 != 0 && ((D_800A32AC[0] & 0x40) || (D_800A32AC[0] & 0x800)))) {
        D_800A30CC = 15;
        func_80052E18(10);
        d->unk0 = -1;
    }
}

extern RECT D_800A2B1C;
extern s32 ClearImage(RECT *rect, u8 r, u8 g, u8 b);
extern s32 DrawSync(s32 mode);
extern void func_80020D60(void);
extern void func_80060370();

void func_8005366C(void) {
    RECT rect = D_800A2B1C;
    Unk8003BA6C_Task *task;

    func_80021698(3);
    task = func_80021264(func_80060370, 1, 0x324);
    if (task != NULL) {
        D_800A2F0C = 6;
        task->data->unk0 = 0;
        ClearImage(&rect, 0, 0, 0);
        DrawSync(0);
        func_80020D60();
    }
}

extern void func_800619C8(void);
extern void func_80063D8C(void);
extern s16 D_800A3114;

void func_80053710(void) {
    func_80021698(0xF);
    func_80021264(func_800619C8, 1, 0x16);
    func_80021264(func_80063D8C, 3, 0xE);
    D_800A3114 = 2;
    D_800A2F0C = 6;
}

extern s32 D_80080F24[];
extern s8 D_801FC098[];
extern s16 func_80054C70(void *data, s32 a1);

void func_80053770(void) {
    s16 i;

    for (i = 0; i < D_80080F24[0]; i++) {
        D_801FC098[i] = (func_80054C70(func_8003E414(D_80080F24, i), -1) << 5) / 200;
    }
    i = 9;
    do {
        D_801FC098[i] = 30;
    } while (i--);
}

// NON_MATCHING: glyph index kept as s16, register allocation (62 lines)
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1", func_80053864);
#else
typedef struct {
    SVECTOR *v[4];
    u16 unk10;
    s16 tri;
} Unk80053864_Face;

typedef struct {
    u8 pad0[0xC];
    u16 count;
    u8 padE[6];
    Unk80053864_Face faces[1];
} Unk80053864_Mesh;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
    u8 r1, g1, b1, pad1;
    s32 xy1;
    u8 r2, g2, b2, pad2;
    s32 xy2;
    u8 r3, g3, b3, pad3;
    s32 xy3;
} Unk80053864_Prim;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad1E;
} Unk80053864_FT3;

extern SVECTOR D_800A2B24;
extern s16 D_800A3354;
extern s16 D_800A3334;
extern s16 D_800A3494;
extern u8 D_801FC0B8;
extern void SetPolyG3(void *p);
extern void SetPolyG4(void *p);
extern void SetPolyFT3(void *p);

void func_80053864(s32 x, s32 y, char *text, s32 sx, s32 sy, u8 *top, u8 *bottom) {
    u8 grad[8][4];
    VECTOR scale;
    SVECTOR rot = D_800A2B24;
    s32 xy;
    u16 x16 = x;
    u16 y16 = y;
    Unk80053864_Mesh *mesh;
    Unk80053864_Face *f;
    Unk80053864_Prim *p;
    Unk80053864_FT3 *ft;
    u32 *ot;
    s32 w;
    s32 dy;
    s32 t;
    s16 k;
    s16 i;
    s16 n;
    s16 c;
    u8 gl;

    k = 7;
    do {
        t = k * 0x249;
        grad[k][0] = func_800296F8(bottom[0], top[0], t);
        grad[k][1] = func_800296F8(bottom[1], top[1], t);
        grad[k][2] = func_800296F8(bottom[2], top[2], t);
    } while (k-- != 0);
    w = 0;
    if (D_800A3354 == 0) {
        for (i = 0; text[i] != 0; i++) {
            c = text[i];
            if (c == ' ') {
                w += sx * 24;
            } else {
                if (c >= 0x20) {
                    if (c < 0x3A) {
                        w += (u8)D_801FC098[c - 0x30] * sx;
                    } else {
                        w += (u8)D_801FC098[c - 0x37] * sx;
                    }
                }
                w += 0x1000;
            }
        }
    }
    D_801C1EC4.vz = 0x100;
    D_801C1EC4.vx = (s16)x16 - (D_800A3334 >> 1) - (w >> 12) / 2;
    D_800A3354 = 0;
    D_801C1EC4.vy = (s16)y16 - (D_800A33C4 >> 1);
    w = 0;
    PushMatrix();
    func_80070FDC(0x100);
    func_80070FBC(D_800A3334 >> 1, D_800A33C4 >> 1);
    scale.vx = (sx * 600) >> 12;
    scale.vy = (sy * 0x555) >> 12;
    scale.vz = 0x1000;
    func_80070C9C(&D_801FB868, &D_801C1EC4);
    func_8002384C(&rot, &D_801FB868);
    ScaleMatrix(&D_801FB868, &scale);
    SetRotMatrix(&D_801FB868);
    D_800A326C = RotTransPers(&D_800A2A10, &xy, (s32 *)&D_800A3394, &D_800A3394);
    for (i = 0; text[i] != 0; i++) {
        c = text[i];
        if (c == ' ') {
            D_801FB868.t[0] = ((w + 0x800) >> 12) + D_801C1EC4.vx + ((D_801FC0B8 * sx + 0x1000) >> 13);
            w += sx * 3 * 8;
            continue;
        }
        if (c < 0x20) {
            dy = (sy * 0x50) >> 12;
            D_801FB868.t[1] -= dy;
            SetTransMatrix(&D_801FB868);
            D_801FB868.t[1] += dy;
            gl = c + 0x32;
        } else {
            if (c < 0x3A) {
                gl = c - 0x30;
            } else {
                gl = c - 0x37;
            }
            D_801FB868.t[0] = ((w + 0x800) >> 12) + D_801C1EC4.vx + (((u8)D_801FC098[gl] * sx + 0x1000) >> 13);
            SetTransMatrix(&D_801FB868);
            w = w + (u8)D_801FC098[gl] * sx + 0x17A0;
        }
        mesh = func_8003E414(D_80080F24, gl);
        n = mesh->count;
        f = mesh->faces;
        while (n-- != 0) {
            if (f->tri != 0) {
                p = D_800A3374;
                D_800A326C = RotTransPers3(f->v[2], f->v[1], f->v[0], &p->xy0, &p->xy1, &p->xy2, (s32 *)&D_800A2EFC, &D_800A3394);
                if (D_800A326C < 0x20 || !(D_800A3394 & 0xFFFE0000)) {
                    *(u32 *)&p->r0 = *(u32 *)grad[f->v[2]->pad];
                    *(u32 *)&p->r1 = *(u32 *)grad[f->v[1]->pad];
                    *(u32 *)&p->r2 = *(u32 *)grad[f->v[0]->pad];
                    SetPolyG3(p);
                    if (D_800A3494 != 0) {
                        SetSemiTrans(p, 1);
                    }
                    ot = &D_800A32E4[D_800A3104];
                    if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                        AddPrim(ot, p);
                        p = (Unk80053864_Prim *)((u8 *)p + 0x1C);
                    }
                    D_800A3374 = p;
                }
            } else {
                p = D_800A3374;
                D_800A326C = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &p->xy0, &p->xy1, &p->xy3, &p->xy2, &D_800A2EFC, &D_800A3394);
                if (D_800A326C < 0x20 || !(D_800A3394 & 0xFFFE0000)) {
                    *(u32 *)&p->r0 = *(u32 *)grad[f->v[3]->pad];
                    *(u32 *)&p->r1 = *(u32 *)grad[f->v[2]->pad];
                    *(u32 *)&p->r2 = *(u32 *)grad[f->v[0]->pad];
                    *(u32 *)&p->r3 = *(u32 *)grad[f->v[1]->pad];
                    SetPolyG4(p);
                    if (D_800A3494 != 0) {
                        SetSemiTrans(p, 1);
                    }
                    ot = &D_800A32E4[D_800A3104];
                    if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                        AddPrim(ot, p);
                        p++;
                    }
                    D_800A3374 = p;
                }
            }
            f++;
        }
    }
    if (D_800A3494 != 0) {
        ft = D_800A3374;
        D_800A3494 = 0;
        SetPolyFT3(ft);
        ft->y0 = 0;
        ft->y1 = 0;
        ft->y2 = 0;
        ot = &D_800A32E4[D_800A3104];
        ft->tpage = *(u16 *)((u8 *)D_800A3154 + 6);
        if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
            AddPrim(ot, ft);
            ft++;
        }
        D_800A3374 = ft;
    }
    PopMatrix();
    func_80070FDC(D_800A33B4);
    D_800A3104 = 1;
}
#endif

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    u8 r1, g1, b1, p1;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    u8 r2, g2, b2, p2;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad2;
    u8 r3, g3, b3, p3;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad3;
} POLY_GT4;

extern s16 D_800A3354;
extern s16 D_800A3494;
extern void SetPolyGT4(POLY_GT4 *p);

extern s16 D_800A3354;
extern s16 D_800A3494;
extern void SetPolyGT4(POLY_GT4 *p);

void func_800540F4(short x, short y, char *str, int d, int a, u8 *c0, u8 *c1) {
    u8 digits[10][2] = {
        {0x14, 0}, {0x24, 0}, {0x35, 0}, {0x45, 0}, {0x56, 0},
        {0x66, 0}, {0x77, 0}, {0x87, 0}, {0x98, 0}, {0xA8, 0},
    };
    int w;
    int h;
    int px;
    POLY_GT4 *p;
    u32 *ot;
    short len;
    short i;
    u8 u;
    short c;

    len = 0;
    if (D_800A3354 == 0) {
        for (i = 0; str[i] != 0; i++) {
            if (str[i] == ' ') {
                len++;
            } else {
                len++;
            }
        }
    }
    d *= 2;
    a *= 2;
    w = func_800296F8(0, 0x10800, d);
    h = func_800296F8(0, 0x1B000, a);
    y -= h >> 12;
    px = x << 12;
    if (D_800A3354 == 0) {
        px -= (w * len) >> 1;
    }
    w = func_800296F8(0, 0x11000, d);
    p = D_800A3374;
    for (i = 0; str[i] != 0; i++) {
        c = str[i];
        if (c != ' ' && c <= '9') {
            p->x0 = p->x2 = px >> 12;
            p->x1 = p->x3 = ((px + w) >> 12) - 1;
            p->y0 = p->y1 = y;
            p->y2 = p->y3 = y + (h >> 11) + 1;
            c -= '0';
            u = digits[c][0];
            p->v0 = p->v1 = 0x1C;
            p->v2 = p->v3 = 0x52;
            p->u0 = p->u2 = u;
            p->u1 = p->u3 = u + 0x10;
            p->tpage = GetTPage(2, 0, 0x280, 0);
            SetPolyGT4(p);
            p->r0 = c0[0];
            p->g0 = c0[1];
            p->b0 = c0[2];
            p->r1 = c0[0];
            p->g1 = c0[1];
            p->b1 = c0[2];
            p->r2 = c1[0];
            p->g2 = c1[1];
            p->b2 = c1[2];
            p->r3 = c1[0];
            p->g3 = c1[1];
            p->b3 = c1[2];
            if (D_800A3494 != 0) {
                SetSemiTrans(p, 1);
            }
            ot = D_800A32E4 + D_800A3104;
            if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                AddPrim(ot, p++);
            }
            px += w;
        }
    }
    D_800A3374 = p;
    D_800A3104 = 1;
}

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007B060);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007B070);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007B090);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007B0A4);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007B0B4);

extern s16 D_800A3494;

void func_800544A8(s16 x, s16 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6) {
    D_800A3494 = -1;
    func_80053864(x, y, text, a3, a4, a5, a6);
}

extern char D_801C1B8C[];

void func_800544F8(short x, short y, unsigned int value, int d, int a, u8 *b, u8 *c, short len) {
    short i, j;

    i = len - 1;
    if (len != 0) {
        do {
            D_801C1B8C[i] = value % 10 + '0';
            value /= 10;
            j = i;
            i--;
        } while (j != 0);
    }
    D_801C1B8C[len] = 0;
    func_80053864(x, y, D_801C1B8C, d, a, b, c);
}

void func_800545BC(short x, short y, int value, int d, int a, u8 *b, u8 *c) {
    short i, j;

    value = ABS(value);
    i = 9;
    do {
        D_801C1B8C[i] = value % 10 + '0';
        value /= 10;
        j = i;
        i--;
    } while (j != 0);
    for (i = 0; i < 10; i++) {
        if (D_801C1B8C[i] != '0') {
            func_80053864(x, y, &D_801C1B8C[i], d, a, b, c);
            return;
        }
    }
    func_80053864(x, y, &D_801C1B8C[9], d, a, b, c);
}

void func_800540F4(short x, short y, char *str, int d, int a, u8 *c0, u8 *c1);

void func_800546EC(short x, short y, unsigned int value, int d, int a, int b, int c, short len) {
    short i, j;

    i = len - 1;
    if (len != 0) {
        do {
            D_801C1B8C[i] = value % 10 + '0';
            value /= 10;
            j = i;
            i--;
        } while (j != 0);
    }
    D_801C1B8C[len] = 0;
    func_800540F4(x, y, D_801C1B8C, d, a, b, c);
}

void func_800547B0(short x, short y, int value, int d, int a, int b, int c) {
    short i, j;

    value = ABS(value);
    i = 9;
    do {
        D_801C1B8C[i] = value % 10 + '0';
        value /= 10;
        j = i;
        i--;
    } while (j != 0);
    for (i = 0; i < 10; i++) {
        if (D_801C1B8C[i] != '0') {
            func_800540F4(x, y, &D_801C1B8C[i], d, a, b, c);
            return;
        }
    }
    func_800540F4(x, y, &D_801C1B8C[9], d, a, b, c);
}

void func_800548E0(short x, short y, unsigned int value, int d, int a, u8 *b, u8 *c, short len) {
    D_800A3494 = -1;
    func_800544F8(x, y, value, d, a, b, c, len);
}

void func_80054940(s16 x, s16 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6) {
    D_800A3494 = -1;
    func_800545BC(x, y, text, a3, a4, a5, a6);
}

typedef struct {
    s16 x;
    s16 y;
    s16 val;
} Unk800692B4_Arg;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
    s32 xy1;
    s32 xy2;
} Unk80054990_F3;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
    s32 xy1;
    s32 xy2;
    s32 xy3;
} Unk80054990_F4;

typedef struct {
    SVECTOR *v[4];
    u16 unk10;
    s16 tri;
} Unk80054990_Face;

typedef struct {
    u8 pad[0xC];
    u16 count;
    u8 padE[6];
    Unk80054990_Face face[1];
} Unk80054990_Model;

extern SVECTOR D_800A2B24;
extern VECTOR D_8007B060;
extern void SetPolyF3(void *p);
extern void SetPolyF4(void *p);

s32 func_80054990(void *data, Unk800692B4_Arg *arg) {
    Unk80054990_Model *m = (Unk80054990_Model *)data;
    SVECTOR unused;
    SVECTOR rot = D_800A2B24;
    VECTOR scale = D_8007B060;
    Unk80054990_Face *f;
    u32 *ot;
    s16 n;

    if (m == NULL) {
        return 0;
    }
    D_801C1EC4.vx = arg->x - 0xA0;
    D_801C1EC4.vy = arg->y - 0xB4;
    D_801C1EC4.vz = arg->val;
    PushMatrix();
    func_80070C9C(&D_801FB868, &D_801C1EC4);
    SetTransMatrix(&D_801FB868);
    func_8002384C(&rot, &D_801FB868);
    ScaleMatrix(&D_801FB868, &scale);
    SetRotMatrix(&D_801FB868);
    f = m->face;
    n = m->count;
    while (n--) {
        if (f->tri != 0) {
            Unk80054990_F3 *p = D_800A3374;

            D_800A326C = RotTransPers3(f->v[2], f->v[1], f->v[0], &p->xy0, &p->xy1, &p->xy2, &D_800A2EFC, &D_800A3394);
            if (!(D_800A3394 & ~0x1FFF)) {
                SetPolyF3(p);
                p->b0 = p->g0 = p->r0 = 0;
                ot = D_800A32E4;
                if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                    AddPrim(ot, p++);
                }
                D_800A3374 = p;
            }
        } else {
            Unk80054990_F4 *p = D_800A3374;

            D_800A326C = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &p->xy0, &p->xy1, &p->xy3, &p->xy2, &D_800A2EFC, &D_800A3394);
            if (!(D_800A3394 & ~0x1FFF)) {
                SetPolyF4(p);
                p->b0 = p->g0 = p->r0 = 0;
                ot = D_800A32E4;
                if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                    AddPrim(ot, p++);
                }
                D_800A3374 = p;
            }
        }
        f++;
    }
    PopMatrix();
    return -1;
}

// NON_MATCHING: registers throughout (the original keeps center in a1 and -1 in s0) and two subu scheduled later, about 40 lines
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1", func_80054C70);
#else
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 shade;
} ModelVert;

typedef struct {
    ModelVert *v[4];
    s16 unk10;
    s16 unk12;
} ModelFace;

typedef struct {
    u8 pad0[0xC];
    s32 nfaces;
    s32 nverts;
    ModelFace faces[1];
} ModelHdr;

s16 func_80054C70(void *data, s32 center) {
    ModelHdr *m = data;
    s16 minx = 0x4000;
    s16 minz = 0x4000;
    s16 maxx = -0x4000;
    s16 maxz = -0x4000;
    s16 maxy = -0x4000;
    s16 miny = 0x4000;
    s32 n = m->nfaces;
    ModelFace *f = m->faces;
    ModelVert *verts = (ModelVert *)&m->faces[n];
    ModelVert *v;
    s16 width;
    s16 cx;
    s16 cz;
    s16 cy;
    s32 range;
    s32 s;
    s32 idx;
    s32 k;

    while (n--) {
        idx = (s32)f->v[0];
        f->v[0] = &verts[idx];
        idx = (s32)f->v[1];
        f->v[1] = &verts[idx];
        idx = (s32)f->v[2];
        f->v[2] = &verts[idx];
        idx = (s32)f->v[3];
        if (idx != -1) {
            f->v[3] = &verts[idx];
            f->unk12 = 0;
        } else {
            f->v[3] = (ModelVert *)idx;
            f->unk12 = 1;
        }
        f->unk10 = 0;
        f++;
    }
    if (!(s16)center) {
        return 0;
    }
    k = m->nverts;
    while (k--) {
        v = &verts[k];
        if (v->x < minx) minx = v->x;
        if (v->x > maxx) maxx = v->x;
        if (v->z < minz) minz = v->z;
        if (v->z > maxz) maxz = v->z;
        if (v->y < miny) miny = v->y;
        if (v->y > maxy) maxy = v->y;
    }
    k = m->nverts;
    width = maxx - minx;
    cx = (minx + maxx) >> 1;
    cz = (minz + maxz) >> 1;
    while (k--) {
        verts[k].x -= cx;
        verts[k].z -= cz;
    }
    k = m->nverts;
    cy = (miny + maxy) >> 1;
    range = maxy - miny;
    while (k--) {
        v = &verts[k];
        s = ((v->y - miny) * 8) / range;
        if (s < 0) s = 0;
        if (s > 7) s = 7;
        v->shade = s;
        v->y -= cy;
    }
    return width;
}
#endif

extern volatile u16 D_800A343C[];

void func_80054F48(void) {
    if ((D_800A343C[0] & 0x2000) || (D_800A343C[0] & 0x40)) {
        D_800A350C->unk1780++;
    }
    if (D_800A343C[0] & 0x8000) {
        D_800A350C->unk1780--;
    }
    D_800A350C->unk1780 &= 7;
}

typedef struct {
    u8 pad0[0x1C];
    s16 unk1C[5];
    s16 unk26[5];
    s16 unk30;
    s16 unk32;
    s16 unk34;
    s16 unk36;
    s16 unk38;
    s16 unk3A;
} Unk80054FEC;

void func_80054FEC(Unk80054FEC *obj) {
    s16 i;

    obj->unk3A = 0;
    for (i = 0; i < 5; i++) {
        obj->unk26[i] = 0;
        obj->unk1C[i] = 0x1000;
    }
    obj->unk32 = 0;
    obj->unk26[0] = 2;
    obj->unk36 = 0;
}

typedef struct {
    u8 pad0[0x18];
    s32 unk18;
} Unk8005503C;

extern s16 D_801C1ED6;
extern u8 D_80084B64[];
extern void func_80054FEC();

void func_8005503C(Unk8005503C *obj) {
    D_801C1ED6 = 0;
    obj->unk18 = (s32)D_80084B64;
    func_80054FEC(obj);
}

typedef struct {
    u8 pad0[0x34];
    s16 unk34;
    u8 pad36[8];
    s16 unk3E;
} Unk8005506C;

void func_8005506C(Unk8005506C *obj) {
    obj->unk34 = 0;
}

typedef struct {
    u8 pad0[0x18];
    s32 unk18;
} Unk80055074;

extern s32 D_800A8034[];
extern void func_80054FEC();

void func_80055074(Unk80055074 *obj, s16 i) {
    obj->unk18 = D_800A8034[i];
    func_80054FEC(obj);
}

void func_800550A8(Unk8005506C *obj) {
    obj->unk3E = -1;
}

extern s16 D_800A356C;

void func_800550B4(Unk8005506C *obj) {
    obj->unk3E = -1;
    D_800A356C = 2;
}

void func_800550D0(void) {
}

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 r1, g1, b1, pad1;
    s16 x1, y1;
    u8 r2, g2, b2, pad2;
    s16 x2, y2;
    u8 r3, g3, b3, pad3;
    s16 x3, y3;
} Unk800550D8_Prim;

extern void SetPolyG4(void *p);

void func_800550D8(s16 t, s32 y) {
    s16 top = y - 8;
    s16 bottom = y + 8;
    Unk800550D8_Prim *p = D_800A3374;
    s32 y2 = y;
    u32 *ot;
    s16 c;

    p->x0 = p->x2 = 0xD2;
    p->x1 = p->x3 = 0x12A;
    p->y0 = p->y1 = top;
    p->y2 = p->y3 = bottom;
    p->r0 = 0x64;
    p->g0 = 0;
    p->b0 = 0;
    p->r2 = 0x64;
    p->g2 = 0;
    p->b2 = 0;
    p->r3 = 0xA0;
    p->g3 = 0x3C;
    p->b3 = 0x1E;
    p->r1 = 0xA0;
    p->g1 = 0x3C;
    p->b1 = 0x1E;
    SetPolyG4(p);
    ot = D_800A32E4 + 2;
    if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
        AddPrim(ot, p++);
    }
    p->x0 = p->x2 = func_800296F8(0xD2, 0x116, t);
    p->x1 = p->x3 = func_800296F8(0xD6, 0x12A, t);
    p->y0 = p->y1 = y2 - 9;
    p->y2 = p->y3 = y2 + 9;
    c = func_800296F8(0x78, 0xFF, t);
    p->r0 = c;
    p->g0 = c;
    p->b0 = c;
    p->r1 = c;
    p->g1 = c;
    p->b1 = c;
    c >>= 1;
    p->r2 = c;
    p->g2 = c;
    p->b2 = c;
    p->r3 = c;
    p->g3 = c;
    p->b3 = c;
    SetPolyG4(p);
    ot = D_800A32E4 + 1;
    if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
        AddPrim(ot, p++);
    }
    D_800A3374 = p;
}

typedef struct {
    u8 pad0[0x48];
    struct {
        u16 unk48;
        u8 pad4A[2];
        s32 unk4C;
        u8 pad50[0x28];
    } e[1];
} Unk80055298_Table;

typedef struct {
    u8 pad0[0x18];
    Unk80055298_Table *unk18;
    u8 pad1C[0x16];
    s16 unk32;
    u8 pad34[0x12];
    s16 unk46;
} Unk80055298;

void func_80055298(Unk80055298 *obj) {
    Unk80055298_Table *t = obj->unk18;
    u16 state = t->e[obj->unk32].unk48;
    s32 params[6];

    if (D_800A32AC[0] & 0x2000) {
        t->e[obj->unk32].unk4C = func_800437C8((s16)t->e[obj->unk32].unk4C, 0x1000, 0x80);
    }
    if (D_800A32AC[0] & 0x8000) {
        t->e[obj->unk32].unk4C = func_800437C8((s16)t->e[obj->unk32].unk4C, 0, 0x80);
    }
    switch ((s16)state) {
    case 0:
        func_8005010C(D_800A350C->unk1784 * 4, 0);
        obj->unk46 = -1;
        break;
    case 1:
        if ((D_800A343C[0] & 0x40) || (D_800A34CC[0] & 0x8000) || (D_800A34CC[0] & 0x2000)) {
            params[0] = 6;
            params[1] = 0x3FFF;
            params[2] = 0;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            func_8004FB78(params);
        }
        break;
    }
}

// NON_MATCHING: y is kept on the stack in the original, registers and scheduling (255 lines)
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1", func_8005543C);
#else
typedef struct {
    char text[0x20];
    s16 type;
    u8 pad22[6];
    s32 unk28;
    s32 unk2C;
} Unk8005543C_Item;

typedef struct {
    s16 x;
    s16 y;
    s16 unk4;
    s16 unk6;
    char title[0x14];
    s16 unk1C;
    u8 pad1E[2];
    Unk8005543C_Item items[5];
} Unk8005543C_Def;

typedef struct {
    u8 pad0[0x18];
    Unk8005543C_Def *def;
    s16 flash[5];
    s16 sel[5];
    u8 pad30[4];
    s16 unk34;
    s16 unk36;
    u8 pad38[6];
    s16 unk3E;
} Unk8005543C;

extern u8 D_800A2A5C[];
extern u8 D_800A2A60[];
extern u8 D_800A2A64[];
extern u8 D_800A2A58[];
extern u8 D_800A2A4C[];
extern u8 D_800A2A54[];
extern u8 D_800A2A30[];
extern u8 D_800A2A48[];
extern u8 D_800A2A3C[];
extern char D_800A2B2C[];
extern char D_800A2B30[];
extern s16 D_801C1ED4[];
extern s16 D_801C1EE8;
extern s16 D_801C1EEC;
extern s16 D_800A3354;
extern s16 D_800A3334;
extern void func_80054940(s16 x, s16 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);
extern void func_800545BC(short x, short y, int value, int d, int a, u8 *b, u8 *c);

s16 func_8005543C(void *arg, s32 shadow) {
    Unk8005543C *menu = arg;
    Unk8005543C_Def *def = menu->def;
    u8 c0[4];
    u8 c1[4];
    s32 params[6];
    VECTOR unused;
    u8 *a;
    u8 *b;
    char *s;
    s16 x;
    s16 y;
    s16 sc;
    s16 h;
    s16 on;
    s16 i;
    s16 sh = shadow;

    x = def->x;
    y = def->y;
    func_80053864(D_800A3334 >> 1, y, def->title, (D_800854C0[menu->unk36] * 7) >> 4, 0x600, D_800A2A5C, D_800A2A64);
    y += 0x2C;
    for (i = 0; i < 5; i++) {
        if (&def->items[i] == NULL || def->items[i].text[0] == 0) {
            break;
        }
        switch (menu->sel[i]) {
        case 2:
            menu->sel[i] = 1;
        case 1:
            a = D_800A2A5C;
            b = D_800A2A64;
            break;
        default:
            b = D_800A2A60;
            a = D_800A2A60;
            break;
        }
        c0[0] = func_800296F8(a[0], 0xFF, menu->flash[i]);
        c0[1] = func_800296F8(a[1], 0xFF, menu->flash[i]);
        c0[2] = func_800296F8(a[2], 0xFF, menu->flash[i]);
        c1[0] = func_800296F8(b[0], 0xFF, menu->flash[i]);
        c1[1] = func_800296F8(b[1], 0xFF, menu->flash[i]);
        c1[2] = func_800296F8(b[2], 0xFF, menu->flash[i]);
        if (menu->flash[i] > 0) {
            menu->flash[i] -= 0x400;
        } else {
            menu->flash[i] = 0;
        }
        sc = (D_800854C0[menu->unk36] * def->unk4) >> 12;
        switch ((u16)def->items[i].type) {
        case -3:
            h = def->unk6;
            D_800A3354 = def->unk1C;
            func_80053864(x, y, def->items[i].text, sc, h, c0, c1);
            func_800544A8(x + 4, y + 2, def->items[i].text, sc, h, D_800A2A58, D_800A2A58);
            func_800545BC(x + 0x78, y, D_800A350C->unk1780 + 1, sc, h, c0, c1);
            func_80054940(x + 0x7C, y + 2, (char *)(D_800A350C->unk1780 + 1), sc, h, D_800A2A58, D_800A2A58);
            break;
        case -2:
            func_80053864(0xA0, y, def->items[i].text, sc, def->unk6, c0, c1);
            func_800545BC(0xFE, y, D_801C1EE8, sc, def->unk6, D_800A2A4C, D_800A2A54);
            if (menu->sel[i] == 1) {
                if (*D_800A343C & 0x2000) {
                    D_801C1ED4[def->items[i].unk28]++;
                }
                if (*D_800A343C & 0x8000) {
                    D_801C1ED4[def->items[i].unk28]--;
                }
                if (*D_800A343C & 0x40) {
                    params[1] = 0x3FFF;
                    params[2] = 0;
                    params[3] = D_801C1EEC;
                    params[4] = 0;
                    params[5] = 0;
                    params[0] = D_801C1ED4[def->items[i].unk28];
                    func_8004FB78(params);
                }
            }
            break;
        case -1:
            D_800A3354 = def->unk1C;
            func_80053864(x, y, def->items[i].text, sc, def->unk6, c0, c1);
            D_800A3354 = def->unk1C;
            func_800544A8(x + 4, y + 2, def->items[i].text, sc, def->unk6, D_800A2A58, D_800A2A58);
            if (D_801C1ED4[def->items[i].unk28] != 0) {
                func_80053864(0xFE, y, D_800A2B2C, sc, def->unk6, D_800A2A30, D_800A2A48);
                s = D_800A2B2C;
            } else {
                func_80053864(0xFE, y, D_800A2B30, sc, def->unk6, D_800A2A30, D_800A2A3C);
                s = D_800A2B30;
            }
            func_800544A8(0x102, y + 2, s, sc, def->unk6, D_800A2A58, D_800A2A58);
            if (menu->sel[i] == 1) {
                on = 0;
                if (*D_800A343C & 0x2000) {
                    on = -1;
                    D_801C1ED4[def->items[i].unk28] = -1;
                }
                if (*D_800A343C & 0x8000) {
                    on = -1;
                    D_801C1ED4[def->items[i].unk28] = 0;
                }
                if (on != 0) {
                    params[0] = 0x1F;
                    params[1] = 0x1000;
                    params[2] = 0;
                    params[3] = 0x400;
                    params[4] = 0;
                    params[5] = 0;
                    func_8004FB78(params);
                }
            }
            break;
        case 0:
            D_800A3354 = -1;
            func_80053864(x, y, def->items[i].text, sc, def->unk6, c0, c1);
            if (sh != 0) {
                D_800A3354 = -1;
                func_800544A8(x + 4, y + 2, def->items[i].text, sc, def->unk6, D_800A2A58, D_800A2A58);
            }
            func_800550D8(def->items[i].unk2C, y);
            break;
        default:
            D_800A3354 = def->unk1C;
            func_80053864(x, y, def->items[i].text, sc, def->unk6, c0, c1);
            if (sh != 0) {
                D_800A3354 = def->unk1C;
                func_800544A8(x + 4, y + 2, def->items[i].text, sc, def->unk6, D_800A2A58, D_800A2A58);
            }
            break;
        }
        y = y + 1 + ((def->unk6 * 15) >> 9);
    }
    if (menu->unk3E != 0) {
        if (menu->unk36 > 0) {
            menu->unk36 -= 0x100;
        } else {
            menu->unk36 = 0;
            menu->unk34 = 0;
        }
    } else if (menu->unk36 >= 0x400) {
        menu->unk36 = 0x400;
    } else {
        menu->unk36 += 0x100;
    }
    return y;
}
#endif

extern Unk800A8078 D_800A8078[2];
extern volatile s32 D_800A31F4;
extern void func_800207DC();
extern void func_8002076C(void);
extern void DrawOTag(u32 *ot);
extern s32 func_8006B350(unsigned long spec);
extern void func_8006B370(unsigned long spec);
extern DISPENV *PutDispEnv(DISPENV *env);
extern DRAWENV *PutDrawEnv(DRAWENV *env);

void func_80055D9C(void) {
    func_800207DC();
    func_8002076C();
    D_800A32AC[0] = D_800A3144[0];
    DrawOTag(D_800A32E4 + 0x9FF);
    DrawSync(0);
    VSync(0);
    while (D_800A31F4 < 3) {
        if (func_8006B350(0xF2000001) > 0x400) {
            break;
        }
    }
    func_8006B370(0xF2000001);
    D_800A31F4 = 0;
    PutDispEnv(&D_800A8078[D_800A333C].disp);
    ClearOTagR(D_800A32E4, 3);
    D_800A333C ^= 1;
    PutDrawEnv(&D_800A8078[D_800A333C].draw);
}

void func_80055EE0(void) {
    u8 unused[24];
}

typedef struct {
    char name[0x20];
    u16 key;
    u8 pad22[2];
    void (*func)(void *obj, s32 arg);
    s32 arg;
    u8 pad2C[4];
} MenuItem;

typedef struct {
    u8 pad0[0x1E];
    s16 back;
    MenuItem items[5];
} Menu;

typedef struct {
    u8 pad0[0x18];
    Menu *menu;
    s16 scale[5];
    s16 state[5];
    s16 unk30;
    s16 cursor;
} MenuObj;

extern u8 D_80084B64[];
extern char D_8007B070[];
extern char D_8007B090[];
extern u8 D_800A2A54[];
extern u8 D_800A2A58[];

void func_80055EEC(MenuObj *obj, s16 show, s16 y, s16 canBack) {
    Menu *m = obj->menu;
    MenuItem *item = &m->items[obj->cursor];
    s32 params[6];

    if (item->key == 0) {
        func_80055298((Unk80055298 *)obj);
    }
    if (D_800A343C[0] & 0x4000) {
        obj->state[obj->cursor] = 0;
        obj->cursor++;
        if (m->items[obj->cursor].name[0] == 0 || obj->cursor >= 5) {
            obj->cursor = 0;
        }
        obj->state[obj->cursor] = 2;
        obj->scale[obj->cursor] = 0x1000;
        params[0] = 0x1F;
        params[1] = 0x1000;
        params[2] = 0;
        params[3] = 0x400;
        params[4] = 0;
        params[5] = 0;
        func_8004FB78(params);
    }
    if (D_800A343C[0] & 0x1000) {
        obj->state[obj->cursor] = 0;
        obj->cursor--;
        if (obj->cursor == -1) {
            obj->cursor = 4;
            if (m->items[4].name[0] == 0) {
                do {
                    obj->cursor--;
                } while (m->items[obj->cursor].name[0] == 0);
            }
        }
        obj->state[obj->cursor] = 2;
        obj->scale[obj->cursor] = 0x1000;
        params[0] = 0x1F;
        params[1] = 0x1000;
        params[2] = 0;
        params[3] = 0x400;
        params[4] = 0;
        params[5] = 0;
        func_8004FB78(params);
    }
    if ((s16)D_800A343C[0] & item->key) {
        if (item->key != 0xFFFF) {
            params[0] = 0x1F;
            params[1] = 0x1000;
            params[2] = 0;
            params[3] = 0x800;
            params[4] = 0;
            params[5] = 0;
            func_8004FB78(params);
        }
        item->func(obj, item->arg);
    }
    if (D_800A343C[0] & 0x10) {
        if (m != (Menu *)D_80084B64 && canBack && m->back) {
            func_80055074((Unk80055074 *)obj, m->back);
        }
    }
    if (show) {
        if (item->key == 0 || item->key > 0xFFF0) {
            func_80053864(160, y, D_8007B070, 0x400, 0x200, D_800A2A54, D_800A2A40);
            func_800544A8(164, y + 2, D_8007B070, 0x400, 0x200, D_800A2A58, D_800A2A58);
        } else {
            func_80053864(160, y, D_8007B090, 0x400, 0x200, D_800A2A54, D_800A2A40);
            func_800544A8(164, y + 2, D_8007B090, 0x400, 0x200, D_800A2A58, D_800A2A58);
        }
    }
}

// NON_MATCHING: registers and scheduling, about 75 lines
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1", func_800562CC);
#else
typedef struct {
    void *prims[2];
    void *ends[2];
    void *bufs[2];
    u8 *text;
    u8 pad1C[0x18];
    s16 unk34;
    u8 pad36[2];
    s16 unk38;
    u8 pad3A[4];
    s16 unk3E;
    u8 pad40[6];
    s16 unk46;
} Unk800562CC;

extern s16 D_800A2F0C;
extern s16 D_800A347C;
extern s16 D_800A329C;
extern s16 D_800A323C;
extern s32 D_80084DD0[];
extern u8 D_80084B64[];
extern void func_80067E20(void);
extern s32 func_80067EA0(void);
extern s16 func_8005543C(void *arg, s32 shadow);

void func_800562CC(void) {
    Unk800562CC *d = (Unk800562CC *)D_800A317C->vals;
    u8 c0[4] = {0xFF, 0xC0, 0x80, 0x00};
    u8 c1[4] = {0x80, 0x00, 0x00, 0x00};
    u8 c2[4] = {0x40, 0x20, 0x20, 0x00};
    s16 cur;
    s16 i;
    s16 y;
    u16 frame;

    if (D_800A347C != 0 || D_800A2F0C != 11 || D_800A329C != 0) {
        return;
    }
    if (D_800A2F9C[0] != 0) {
        if (D_800A32AC[0] & 0x100) {
            if (D_800A32AC[0] & 0x800) {
                d->unk38 += 2;
                if ((s16)(d->unk38 - 1) > 60) {
                    func_800550B4((Unk8005506C *)d);
                }
                return;
            }
            d->unk38 = 0;
            return;
        }
        if (!(D_800A343C[0] & 0x800)) {
            d->unk38 = 0;
            return;
        }
    }
    func_80050044();
    func_8005010C(0, 0);
    frame = D_800A333C;
    d->unk46 = 0;
    d->text = D_80084B64;
    DrawSync(0);
    VSync(0);
    ClearOTagR(D_800A32E4, 10);
    D_800A333C ^= 1;
    for (i = 0; i < 0xA00; i++) {
        D_800A8078[D_800A333C].ot[i] = D_800A32E4[i];
    }
    cur = D_800A333C;
    d->prims[0] = D_800A8078[cur].prims;
    d->bufs[0] = D_800A8078[cur].buf;
    d->ends[0] = D_800A8078[cur].unk2874;
    d->prims[1] = (u8 *)D_800A8078[cur].prims + 0x55F0;
    D_800A333C = cur ^ 1;
    d->bufs[1] = D_800A8078[cur].buf + 0x59D8;
    d->unk3E = 0;
    d->unk34 = -1;
    d->ends[1] = (u8 *)D_800A8078[cur].unk2874 + 0x2710;
    func_80054FEC((Unk80054FEC *)d);
    func_80067E20();
    D_800A323C = 0;
    while (d->unk34 != 0 || D_800A333C == (s16)frame) {
        func_80055D9C();
        func_800201A0();
        D_80084DD0[0] = D_800A350C->unk1784;
        D_80084DD0[12] = D_800A350C->unk1786;
        D_800A30A4 = d->bufs[D_800A333C];
        D_800A31C4 = d->ends[D_800A333C];
        D_800A3374 = d->prims[D_800A333C];
        D_80084DD0[36] = D_800A350C->unk1788;
        y = func_8005543C(d, -1);
        if (d->unk3E == 0) {
            func_80055EEC((MenuObj *)d, -1, y, -1);
        }
        D_800A350C->unk1784 = D_80084DD0[0];
        D_800A350C->unk1786 = D_80084DD0[12];
        D_800A350C->unk1788 = D_80084DD0[36];
        if (d->unk46 == 0) {
            func_8005010C(0, 0);
        }
        d->unk46 = 0;
        if (D_800A2F0C == 9) {
            d->unk34 = 0;
        }
        if (D_800A343C[0] & 0x800) {
            d->unk3E = -1;
        }
        if ((s16)func_80067EA0() != 0) {
            d->unk3E = -1;
        }
    }
    func_80055D9C();
    DrawOTag(D_800A32E4 + 0x9FF);
    D_800A31C4 = D_800A8078[(s16)(frame ^ 1)].unk2874;
    for (i = 0; i < 500; i++) {
        SetPolyFT4(D_800A31C4);
        D_800A31C4->code |= 1;
        D_800A31C4++;
    }
    D_800A30A4 = (Unk8002CE64_Prim *)D_800A8078[D_800A333C].buf;
    D_800A31C4 = D_800A8078[D_800A333C].unk2874;
    D_800A3374 = D_800A8078[D_800A333C].prims;
    func_8005010C(D_800A350C->unk1784 * 4, 0);
    func_80050080();
    func_80020300();
    for (i = 0; i < 2; i++) {
        D_800A32AC[i] = 0;
        D_800A343C[i] = 0;
        D_800A30F4[i] = 0;
        D_800A34CC[i] = 0;
        D_800A31A4[i] = 0;
        D_800A3144[i] = 0;
        D_800A316C[i] = 0;
    }
}
#endif

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2B34);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2B38);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2B3C);

typedef struct {
    u8 pad0[0x30];
    s16 unk30;
    u8 pad32[6];
    s16 unk38;
} Unk80056918;

extern s16 D_800A33AC;
extern s16 D_800A356C;
extern u8 D_80084B64[];
extern u8 D_80084C74[];
extern u8 D_80084D84[];
extern u8 D_80084E94[];
extern u8 D_80084FA4[];
extern u8 D_800850B4[];
extern u8 *D_800A8038;
extern u8 *D_800A8040;
extern u8 *D_800A8044;
extern u8 *D_800A8048;
extern u8 *D_800A804C;
extern u8 *D_800A8050;
void func_800562CC(void);

void func_80056918(void) {
    Unk80056918 *d;

    d = (Unk80056918 *)D_800A317C->vals;
    D_800A317C->unk28 = 0xFF;
    D_800A317C->unk29 = 0;
    D_800A317C->unk2A = 0xFF;
    d->unk30 = -1;
    d->unk38 = 0;
    D_800A33AC = 0;
    D_800A356C = 0;
    D_800A8038 = D_80084B64;
    D_800A8040 = D_80084C74;
    D_800A8044 = D_80084D84;
    D_800A8048 = D_80084E94;
    D_800A804C = D_80084FA4;
    D_800A8050 = D_800850B4;
    D_800A317C->func = func_800562CC;
}


void func_80056A64(void);

void func_800569DC(void) {
    void *task;
    Unk80056ADC *p;
    s16 i;

    task = func_80021264(func_80056A64, 1, 0xF2);
    if (task != NULL) {
        D_801F7D70 = task;
        p = D_801F7D70->unk1C;
        for (i = 0; i < 20; i++) {
            p->pos[i].vx = 0;
            p->pos[i].vy = 0;
            p->pos[i].vz = 0;
            p->unkA0[i] = 0;
            p->unkC8[i] = 0;
        }
        p->count = 0;
    }
}

typedef struct {
    char pad0[0xC8];
    s16 timers[20];
    s16 active;
} Unk80056A64;

void func_80056A64(void) {
    Unk80056A64 *d = (Unk80056A64 *)D_800A317C->vals;
    s16 i;
    int unused[4];

    for (i = 0; i < 20; i++) {
        if (d->timers[i] != 0) {
            if (--d->timers[i] == 0) {
                d->active--;
            }
        }
    }
}

void func_80056ADC(SVECTOR *v, s16 arg1) {
    Unk80056ADC *p = D_801F7D70->unk1C;
    s16 i;

    if (p->count == 20) {
        return;
    }
    for (i = 0; i < 20; i++) {
        if (p->unkC8[i] == 0) {
            p->pos[i].vx = v->vx;
            p->pos[i].vy = v->vy;
            p->pos[i].vz = v->vz;
            p->unkA0[i] = arg1;
            p->unkC8[i] = 3;
            p->count++;
            return;
        }
    }
}

s16 func_80056B8C(Unk8002A35C *from, s16 range) {
    Unk80056ADC *p = D_801F7D70->unk1C;
    s32 best;
    s16 found;
    s16 i;
    s32 d;

    if (p->count == 0) {
        return -1;
    }
    best = 0x7FFF0000;
    found = -1;
    for (i = 0; i < p->count; i++) {
        d = func_8002A35C(from, (Unk8002A35C *)&p->pos[i]) - p->unkA0[i];
        if (d < 0) {
            d = 0;
        }
        if (d < range && d < best) {
            best = d;
            found = i;
        }
    }
    return found;
}

typedef struct {
    s16 v[4][2];
} Unk8007B0A4;

typedef struct {
    s16 vx, vy, vz, pad;
} Unk80056C94_Vtx;

typedef struct {
    s16 unk0;
    s16 side;
    s16 pad4[2];
    s16 unk8;
    s16 unkA;
    Unk80056C94_Vtx v[8];
    s16 unk4C;
} Unk80056C94_Wall;

extern Unk8007B0A4 D_8007B0A4;
extern s16 D_800A2FFC;
extern s16 D_800A3074;

void func_80056C94(Unk800584A4 *p, s16 arg1, u16 flags) {
    Unk8007B0A4 off = D_8007B0A4;
    s16 open = arg1 - 0x3C;
    Unk800584A4 *q;
    Unk80056C94_Wall *w;
    s16 dx, dz, a, b;
    s16 i;
    s16 side;
    s16 *s0;
    s16 *s1;

    p[1].unk28 = 0xFFFF;
    p->unkA = 0x800 - ((flags << 6) & 0xC00);
    w = (Unk80056C94_Wall *)&p->unk2C;
    q = p + 1;
    p->unk0 = (p->unk0 & ~0x1FF) + 0x100;
    p->unk4 = (p->unk4 & ~0x1FF) + 0x100;
    if (flags & 0x10) {
        dx = 0x200;
        dz = 0;
        a = 0x200;
        b = 0x300;
    } else {
        dx = 0;
        dz = 0x200;
        a = 0x300;
        b = 0x200;
    }
    p->unk94 = a;
    p->unk98 = 0x800;
    p->unk9C = b;
    p->unk86 = 0;
    p->unk7C = p->unk0 - dx;
    p->unk7E = p->unk2;
    p->unk80 = p->unk4 - dz;
    q->unk7C = dx + p->unk0;
    q->unk7E = p->unk2;
    q->unk80 = dz + p->unk4;
    q->unk94 = a;
    q->unk98 = 0x800;
    q->unk9C = b;
    q->unk86 = 0;
    for (i = 0; i < D_800A31DC; i++) {
        if (D_800A3084[i].unk16 == 3 && D_800A3084[i].unk18 == (s16)(flags & 0xF)) {
            D_800A3084[i].unkE[0] = p->unkA;
            if (open) {
                D_800A3084[i].unkE[1] = 1;
            } else {
                D_800A3084[i].unkE[1] = 0;
            }
            D_800A3084[i].x = p->unk0;
            D_800A3084[i].unkE[2] = p->unk2;
            D_800A3084[i].z = p->unk4;
            D_800A3084[i].unk1E = p - D_800A3564;
            break;
        }
    }
    w->unk8 = open;
    side = (flags >> 4) & 3;
    w->side = side;
    w->unkA = 0x1F;
    w->unk4C = 0;
    w->v[0].vx = w->v[1].vx = p->unk0 + off.v[side][0];
    w->v[0].vz = w->v[1].vz = p->unk4 + off.v[(side - 1) & 3][0];
    w->v[2].vx = w->v[3].vx = p->unk0 + off.v[side][1];
    w->v[2].vz = w->v[3].vz = p->unk4 + off.v[(side - 1) & 3][1];
    w->v[0].vy = w->v[2].vy = p->unk2 + 0x500;
    w->v[1].vy = w->v[3].vy = p->unk2;
    side = (side + 2) & 3;
    w->v[4].vx = w->v[5].vx = p->unk0 + off.v[side][0];
    w->v[4].vz = w->v[5].vz = p->unk4 + off.v[(side - 1) & 3][0];
    w->v[6].vx = w->v[7].vx = p->unk0 + off.v[side][1];
    w->v[6].vz = w->v[7].vz = p->unk4 + off.v[(side - 1) & 3][1];
    w->v[4].vy = w->v[6].vy = p->unk2 + 0x500;
    w->v[5].vy = w->v[7].vy = p->unk2;
    if (D_800A2FFC == 0) {
        D_800A301C++;
        D_800A3074++;
    }
}

typedef struct {
    u8 pad0[8];
    u8 unk8;
    u8 pad9;
    s16 unkA;
} Unk8005704C_Self;

typedef struct {
    s16 unk0;
    s16 side;
    u8 pad4[4];
    s16 full;
    u16 width;
    SVECTOR p[8];
} Unk8005704C_Wall;

typedef struct {
    u8 pad0[0x2C];
    Unk8005704C_Wall wall;
    s16 unk78;
    u8 pad7A[2];
    Obj unk7C;
    u8 padAA[0x130 - 0x7C - sizeof(Obj)];
    Obj unk130;
} Unk8005704C;

typedef struct {
    SVECTOR *v[4];
    u16 tex;
    u16 unk12;
} Unk8005704C_Face;


void func_8005704C(void *arg0, void *arg1, Unk8005704C_Self *self) {
    Unk8005704C *obj = (Unk8005704C *)&D_800A3564[self->unkA];
    Unk8005704C_Wall *wall = &obj->wall;
    SVECTOR a;
    SVECTOR b;
    Unk8005704C_Face f;
    s16 w;
    s16 dx;
    s16 dz;

    if (obj->unk78 == 0) {
        func_80042538(&obj->unk7C);
        func_80042538(&obj->unk130);
    }
    f.v[1] = &b;
    f.v[2] = &a;
    f.tex = 0xE18;
    f.unk12 = 0x300;
    a.vy = wall->p[0].vy;
    b.vy = wall->p[1].vy;
    w = wall->width * 16 + 0x20;
    switch (wall->side) {
    case 0:
        dx = -w;
        dz = 0;
        break;
    case 2:
        dx = w;
        dz = 0;
        break;
    case 3:
        dx = 0;
        dz = w;
        break;
    case 1:
        dx = 0;
        dz = -w;
        break;
    default:
        dx = 0;
        dz = 0;
        break;
    }
    a.vx = b.vx = dx + wall->p[0].vx;
    a.vz = b.vz = dz + wall->p[0].vz;
    f.v[0] = &wall->p[1];
    f.v[3] = &wall->p[0];
    if (self->unk8 == 0) {
        func_800308F8((Unk8002DB90_Face *)&f);
    } else {
        func_80030EA4((Unk8002DB90_Face *)&f);
    }
    a.vx = b.vx = wall->p[2].vx - dx;
    a.vz = b.vz = wall->p[2].vz - dz;
    f.v[0] = &wall->p[3];
    f.v[3] = &wall->p[2];
    if (self->unk8 == 0) {
        func_800308F8((Unk8002DB90_Face *)&f);
    } else {
        func_80030EA4((Unk8002DB90_Face *)&f);
    }
    if (wall->full != 0) {
        a.vx = b.vx = wall->p[4].vx - dx;
        a.vz = b.vz = wall->p[4].vz - dz;
        f.v[0] = &wall->p[5];
        f.v[3] = &wall->p[4];
        if (self->unk8 == 0) {
            func_800308F8((Unk8002DB90_Face *)&f);
        } else {
            func_80030EA4((Unk8002DB90_Face *)&f);
        }
        a.vx = b.vx = dx + wall->p[6].vx;
        a.vz = b.vz = dz + wall->p[6].vz;
        f.v[0] = &wall->p[7];
        f.v[3] = &wall->p[6];
        if (self->unk8 == 0) {
            func_800308F8((Unk8002DB90_Face *)&f);
        } else {
            func_80030EA4((Unk8002DB90_Face *)&f);
        }
    }
}

typedef struct {
    u8 type;
    u8 unk1;
    u8 pad2;
    u8 unk3;
    u8 pad4[0xA];
    s16 unkE;
} Unk800572F4_Spawn;

typedef struct {
    u8 pad0[8];
    SVECTOR pos[8];
    SVECTOR rot[8];
    s16 ids[8];
    s16 count;
    u8 pad9A[0x14];
    s16 unkAE;
    u8 padB0[0xB0];
    s16 unk160;
    s16 unk162;
} Unk800572F4;

typedef struct {
    Anim anim;
    s16 unk20[5];
    s16 unk2A;
    s8 unk2C;
    u8 unk2D;
    s16 unk2E;
} Unk800572F4_Part;

typedef struct {
    s16 v[21];
} Unk800572F4_Tbl;

// NON_MATCHING: the cosine in the case 1 effect is read late and narrowed to 16 bits in ours, and d->pos[i] gets a different register (about 25 lines)
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1", func_800572F4);
#else
extern Unk800572F4_Tbl D_8007B0B4;
extern u8 *D_800A2F1C;
extern const s16 D_8007C550[];

void func_800572F4(Unk800572F4 *d) {
    s32 c;
    Unk800572F4_Part part;
    SVECTOR pos;
    Unk800572F4_Tbl tbl = D_8007B0B4;
    Unk800572F4_Spawn *spawn;
    Unk800A30B4 *e;
    u32 *ot;
    s32 r;
    s16 a;
    s16 i;
    s16 j;

    part.anim.unk14 = 0;
    part.anim.id = 0;
    part.anim.time = 1;
    part.anim.unk16 = 0;
    part.unk2A = 0xDAC;
    part.anim.unk1A = 0x1000;
    part.anim.id = 4;
    part.unk2C = 100;
    part.anim.unk1E = 0;
    part.anim.unk1C = 0;
    for (i = 0; i < d->count; i++) {
        spawn = (Unk800572F4_Spawn *)(D_800A2F1C + d->ids[i] * 0x1C);
        e = &D_800A30B4[spawn->unk1];
        a = spawn->unk3 - 1;
        if (a < 0) {
            a = 0;
        }
        part.unk20[0] = e->unk0;
        part.unk20[1] = e->unk2;
        part.unk20[2] = e->unk4;
        part.unk20[3] = e->unk6;
        part.unk20[4] = e->unk8;
        part.unk2D = e->unkA;
        part.unk2E = 0;
        part.anim.id = D_8007C550[a];
        d->pos[i].vy = d->unkAE;
        if (spawn->type == 13 || spawn->type == 14) {
            d->unk162 = d->unkAE;
            func_80032344((Unk80032344 *)&d->unk160, 1);
        } else if (func_8002501C(&d->pos[i], &d->rot[i], 0xFFF, 0, &part.anim) == 9 && D_800A326C >= 9) {
            if (D_801C1F00 != 0) {
                func_80031ED0(&d->pos[i], &d->rot[i], spawn->type);
            } else {
                ot = &D_800A32E4[D_800A326C];
                if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                    AddPrims(ot, D_800A2FAC + 0x14, D_800A2FAC);
                }
            }
        }
        switch (spawn->type) {
        case 6:
        case 12:
        case 15:
        case 16:
        case 17:
            e = &D_800A30B4[tbl.v[spawn->type]];
            part.unk20[0] = e->unk0;
            part.unk20[1] = e->unk2;
            part.unk20[2] = e->unk4;
            part.unk20[3] = e->unk6;
            part.unk20[4] = e->unk8;
            part.unk2D = e->unkA;
            for (j = 0; j < 5; j++) {
                c = D_800854C0[((j << 9) + 0x400) & 0xFFF];
                pos.vx = ((D_800854C0[(j << 9) & 0xFFF] * 3) >> 5) + d->pos[0].vx;
                pos.vy = d->unkAE;
                pos.vz = ((c * 3) >> 5) + d->pos[0].vz;
                if (func_8002501C(&pos, &d->rot[0], 0xFFF, 0, &part.anim) == 9) {
                    ot = &D_800A32E4[D_800A326C];
                    if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                        AddPrims(ot, D_800A2FAC + 0x14, D_800A2FAC);
                    }
                }
            }
            break;
        case 1:
            e = &D_800A30B4[spawn->unkE];
            part.unk20[0] = e->unk0;
            part.unk20[1] = e->unk2;
            part.unk20[2] = e->unk4;
            part.unk20[3] = e->unk6;
            part.unk20[4] = e->unk8;
            r = d->rot[i].vy;
            part.unk2D = e->unkA;
            pos.vx = (-(D_800854C0[r] << 9) >> 12) + d->pos[i].vx;
            pos.vy = d->unkAE;
            pos.vz = (D_800854C0[(r + 0x400) & 0xFFF] >> 3) + d->pos[i].vz;
            if (func_8002501C(&pos, &d->rot[0], 0xFFF, 0, &part.anim) == 9) {
                ot = &D_800A32E4[D_800A326C];
                if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                    AddPrims(ot, D_800A2FAC + 0x14, D_800A2FAC);
                }
            }
            break;
        }
    }
}
#endif

#ifndef NON_MATCHING
INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", jtbl_8007B0E4);
#endif

typedef struct {
    Unk8002A35C pos;
    u8 pad6[0x218];
    s16 radius;
} Unk80057918;

extern s16 D_800854C0[];

void func_80057918(Unk80057918 *p, s16 color) {
    Unk8002A35C v;
    s16 a;
    s16 r;
    s32 dx, dz;

    func_8002A270(&p->pos, color);
    for (a = 0; a < 0x1000; a += 0x80) {
        r = p->radius;
        dx = D_800854C0[a & 0xFFF] * r;
        dz = D_800854C0[(a + 0x400) & 0xFFF] * r;
        v.x = (dx >> 12) + p->pos.x;
        v.y = p->pos.y;
        v.z = p->pos.z - (dz >> 12);
        func_8002A270(&v, (p->radius >> 7) + 7);
    }
}

typedef struct {
    s16 x, y, z;
    u8 pad6[0xC];
    s16 unk12;
    u8 pad14[0xDE];
    s16 unkF2;
    s16 unkF4;
    s16 unkF6;
    s16 unkF8[3];
    u8 padFE[2];
    s16 unk100;
} Unk80057A10_Player;

extern void func_80060A80(Unk8002A35C *, s16, s16);
extern s16 D_800A344C;
extern s16 D_800A32CC;
extern s16 D_800A3174;

void func_80057A10(void) {
    Unk8003D280 *d = (Unk8003D280 *)D_800A317C->vals;
    Unk80057A10_Player *player;
    struct Task *self;
    s32 params[6];
    s32 xy;
    s16 vol;
    s16 vpan;
    s16 pan;
    s16 big;
    s16 any;
    s16 i;

    PushMatrix();
    SetRotMatrix(&D_801C0B64);
    SetTransMatrix(&D_801C0B64);
    D_800A326C = RotTransPers((SVECTOR *)d, &xy, (s32 *)&D_800A2EFC, &D_800A3394) >> 1;
    D_800A32E4 -= 30;
    if (D_800A326C > D_800A2A22) {
        func_80032344((Unk80032344 *)&d->body[0], 1);
    } else {
        func_80032344((Unk80032344 *)&d->body[0], 0);
    }
    D_800A32E4 += 30;
    PopMatrix();
    d->unk21E = (d->unk21E + 0x80) & 0x7FF;
    switch (d->unkA0) {
    case 0:
        func_800572F4((Unk800572F4 *)d);
        d->body[0].pos.vy = d->unk9E + d->unkA2;
        d->unkA2 += d->unk218;
        vol = func_800296F8(0x400, 0x480, d->unkA2 < 0 ? -d->unkA2 : d->unkA2);
        vpan = func_800508F0(&d->body[0].pos);
        pan = func_80050974(&d->body[0].pos, 0x3FFF);
        func_80050288(d->unk220, vol);
        func_80050158(d->unk220, pan, vpan);
        if (d->unkA2 == 0) {
            d->unkA0++;
            d->unkA8->unkA = 0x1F;
            func_80050358(d->unk220);
            params[0] = 0x17;
            params[1] = func_80050974(&d->body[0].pos, 0x3FFF);
            params[2] = func_800508F0(&d->body[0].pos) * 4;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            d->unk220 = func_8004FB78(params);
            params[0] = 0x18;
            params[1] = func_80050974(&d->body[0].pos, 0x3FFF);
            params[2] = func_800508F0(&d->body[0].pos) * 4;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            d->unk220 = func_8004FB78(params);
        }
        if (d->unk21C != 0) {
            func_80057918((Unk80057918 *)d, 6);
        }
        break;
    case 1:
        func_800572F4((Unk800572F4 *)d);
        d->body[0].pos.vy = d->unk9E;
        d->unkA8->unkA--;
        d->unkA2++;
        if (d->unk21C != 0) {
            func_80057918((Unk80057918 *)d, 6);
        }
        if (d->unkA2 == 0x20) {
            if (d->unk21C == 0) {
                func_8003D280();
            } else {
                d->unkA8->unk4C = -1;
            }
            any = 0;
            d->unkA0++;
            d->unkA8->unkA = 0;
            big = 0;
            for (i = 0; i < d->count; i++) {
                switch (D_800A2F1C[d->ids[i] * 0x1C]) {
                case 0:
                case 4:
                case 13:
                case 14:
                    break;
                case 6:
                case 12:
                case 15:
                case 16:
                case 17:
                    big = -1;
                default:
                    any = -1;
                    break;
                }
            }
            if (big != 0) {
                params[0] = 0x3D;
            } else if (any != 0) {
                params[0] = 0x38;
            } else {
                break;
            }
            params[1] = func_80050974((SVECTOR *)d, 0x3FFF);
            params[2] = func_800508F0((SVECTOR *)d) * 4;
            params[3] = (s16)func_8001E9DC(0x100) + 0x380;
            params[4] = 0;
            params[5] = 1;
            params[3] += D_801C1EF0.unk6;
            func_8004FB78(params);
        }
        break;
    case 2:
        if (d->unk21C == 0) {
            if (++d->unkA2 >= 0x78) {
                d->unkA2 = 0;
                d->unkA0++;
                params[0] = 0x18;
                params[1] = func_80050974(&d->body[0].pos, 0x3FFF);
                params[2] = func_800508F0(&d->body[0].pos) * 4;
                params[3] = 0x400;
                params[4] = 0;
                params[5] = 0;
                d->unk220 = func_8004FB78(params);
            }
            break;
        }
        func_80057918((Unk80057918 *)d, 4);
        func_800572F4((Unk800572F4 *)d);
        if (D_800A32CC == 0) {
            if (D_801F7D50.unk0 != NULL) {
                player = (Unk80057A10_Player *)D_801F7D50.unk0->vals;
                xy = func_8002A35C((Unk8002A35C *)player, (Unk8002A35C *)d);
                if ((u32)xy < 0x200) {
                    params[0] = 0x28;
                    params[1] = 0x3FFF;
                    params[2] = 0;
                    params[3] = 0x400;
                    params[4] = 0;
                    params[5] = 1;
                    params[3] += D_801C1EF0.unk6;
                    d->unk220 = func_8004FB78(params);
                    d->unkA2 = 0;
                    d->ids[1] = 0;
                    d->unkA0++;
                    d->count++;
                    d->pos[1].vx = player->x;
                    d->pos[1].vy = player->y;
                    d->pos[1].vz = player->z;
                    d->rot[1].vx = 0;
                    d->rot[1].vy = player->unk12;
                    d->rot[1].vz = 0;
                    D_801D2068.unk2E.unk8 = player->unkF4;
                    D_801D2068.unk2E.unkC = player->unkF2;
                    D_801D2068.unk2E.unkA = player->unkF6;
                    D_801D2068.unk2E.unk0 = player->unk100;
                    D_801D2068.unk2E.unk10 = player->unkF8[0];
                    D_801D2068.unk2E.unk12 = player->unkF8[1];
                    self = D_800A317C;
                    D_801D2068.unk2E.unk14 = player->unkF8[2];
                    D_800A317C = D_801F7D50.unk0;
                    func_80021554();
                    D_800A317C = self;
                    D_801F7D50.unk0 = NULL;
                    D_800A3174 = 0;
                    D_800A32CC = -1;
                }
            }
        } else if ((++d->unkA2 & 0xF) == 3) {
            d->center.vy += 0x400;
            func_80060A80((Unk8002A35C *)d, 0, 0);
            d->center.vy -= 0x400;
        }
        break;
    case 3:
        if (d->unk21C != 0) {
            func_800572F4((Unk800572F4 *)d);
        }
        d->unkA8->unkA++;
        if (++d->unkA2 == 0x20) {
            d->unkA0++;
            d->unkA8->unkA = 0x1F;
            params[0] = 0x16;
            params[1] = func_80050974(&d->body[0].pos, 0x3FFF);
            params[2] = func_800508F0(&d->body[0].pos) * 4;
            params[3] = 0x200;
            params[4] = 0;
            params[5] = 0;
            d->unk220 = func_8004FB78(params);
        }
        break;
    case 4:
        vol = func_800296F8(0x400, 0x480, d->unkA2 < 0 ? -d->unkA2 : d->unkA2);
        vpan = func_800508F0(&d->body[0].pos);
        pan = func_80050974(&d->body[0].pos, 0x3FFF);
        func_80050288(d->unk220, vol);
        func_80050158(d->unk220, pan, vpan);
        if (d->unk21C != 0) {
            func_800572F4((Unk800572F4 *)d);
        }
        d->body[0].pos.vy = d->unk9E + d->unkA2;
        d->unkA2 -= d->unk218;
        if (d->unkA2 == d->unk21A) {
            func_80050358(d->unk220);
            d->unkA0 = 0;
            D_800A3084[d->node].unkE[3] = 0;
            func_80021554();
            D_800A344C--;
        }
        break;
    }
}

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007B18C);

typedef struct {
    s16 v[5];
} Unk800582A0_Models;

extern Unk800582A0_Models D_8007B18C;

void func_800582A0(Unk800584A4 *obj, s16 type, s16 arg2) {
    Unk800582A0_Models models = D_8007B18C;

    obj->unk8 = 0;
    obj->unkA = func_8001E9DC(0x1000);
    obj->unkC = 0;
    obj->unk10 = 0x1000;
    obj->unk14 = 0x1000;
    obj->unk18 = 0x1000;
    obj->unk94 = 0x100;
    obj->unk98 = 0x200;
    obj->unk9C = 0x100;
    obj->unk7C = obj->unk0;
    obj->unk7E = obj->unk2;
    obj->unk80 = obj->unk4;
    obj->unk86 = obj->unkA;
    obj->unk20 = D_801D70F0[models.v[type - 66]];
    obj->unk2C = arg2 & 0x1F;
    obj->unk30 = arg2 >> 5;
    obj->unk2E = models.v[type - 66];
}

extern void func_800514D8();
extern s16 D_800A61D0[];

void func_800583AC(void *arg0, void *arg1, Unk800584A4 *self) {
    Unk800584A4 *obj = &D_800A3564[self->unkA];
    Unk8002A35C *target;

    if (obj->unk2A != 0) {
        obj->unk86 = obj->unkA = (obj->unkA + 0x10) & 0xFFF;
        func_80032344((Unk80032344 *)obj, 1);
        if (D_801F7D50.unk0 != NULL) {
            target = (Unk8002A35C *)D_801F7D50.unk0->vals;
            if (func_8002A35C((Unk8002A35C *)obj, target) < 0x180 && target->y - obj->unk2 < 0x200) {
                func_8004DE24((Unk80032344 *)obj, 0x50);
                func_800514D8(obj, &obj->unk8, obj->unk2C);
                if (obj->unk30 != 0) {
                    D_800A61D0[obj->unk30] = -1;
                }
                obj->unk2A = 0;
            }
        }
    }
}

extern struct {
    s32 unk0;
} D_801D7184;

void func_800584A4(Unk800584A4 *obj) {
    obj->unk8 = 0;
    obj->unk0 = (obj->unk0 & ~0x1FF) + 0x100;
    obj->unk4 = (obj->unk4 & ~0x1FF) + 0x100;
    obj->unkA = func_8001E9DC(0x1000);
    obj->unkC = 0;
    obj->unk10 = 0x1000;
    obj->unk14 = 0x1000;
    obj->unk18 = 0x1000;
    obj->unk20 = D_801D7184.unk0;
    obj->unk2C = 1;
}

extern Unk800584A4 *D_800A3564;
extern void func_8004DA48(void *obj, s16 *pos, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8);

void func_80058520(void *arg0, void *arg1, Unk800584A4 *self) {
    Unk800584A4 *obj = &D_800A3564[self->unkA];

    if (--obj->unk2C <= 0) {
        obj->unkA += 0x20;
        func_8004DA48(obj, &obj->unk8, 0x25, 0, 0x40, 0, 0x1000, 0x10, (s16)func_8001E9DC(0x200));
        obj->unk2C = 10;
    }
}

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u8 pad6[0xA];
    s16 unk10;
    u8 pad12[2];
    s16 unk14;
    u8 pad16[0xEC];
    s16 unk102;
    u8 pad104[0xE];
    s16 unk112;
} Unk800585D4;

extern void func_800583AC();

void func_800585D4(void) {
    Unk800585D4 *src = (Unk800585D4 *)D_800A317C->vals;
    Unk800584A4 *obj;
    GridCell *cell;
    s16 gx, gz;

    gx = (src->x >> 9) + D_800A79F0.x;
    gz = (src->z >> 9) + D_800A79F0.z;
    cell = D_800A79F0.cells + D_800A79F0.w * gz + gx;
    cell->unk4 = func_800583AC;
    cell->unkA = D_800A3074;
    obj = &D_800A3564[D_800A3074];
    obj->unk2A = -1;
    obj->unk0 = src->x;
    obj->unk2 = src->y;
    obj->unk4 = src->z;
    obj->unk8 = src->unk10;
    obj->unkA = src->unk112;
    obj->unkC = src->unk14;
    obj->unk10 = 0x1000;
    obj->unk14 = 0x1000;
    obj->unk18 = 0x1000;
    obj->unk20 = D_801D70F0[38];
    obj->unk7C = obj->unk0;
    obj->unk7E = obj->unk2;
    obj->unk94 = 0x100;
    obj->unk98 = 0x200;
    obj->unk9C = 0x100;
    obj->unk28 = 0xFF00;
    obj->unk30 = 0;
    obj->unk2E = 0x26;
    obj->unk80 = obj->unk4;
    obj->unk86 = obj->unkA;
    obj->unk2C = src->unk102;
    D_800A3074++;
    func_8003D8EC((Unk80045164 *)src, -1);
    func_80021554();
}

extern s16 D_800A3074;

void func_80058788(void) {
    s16 i;
    s16 count;
    Unk800584A4 *obj;
    GridCell *cell;
    s16 col;
    s16 row;

    count = 0;
    for (i = 0; i < D_800A3074; i++) {
        obj = &D_800A3564[i];
        if (obj->unk28 == 0xFF00) {
            col = (obj->unk0 >> 9) + D_800A79F0.x;
            row = (obj->unk4 >> 9) + D_800A79F0.z;
            count++;
            cell = D_800A79F0.cells + D_800A79F0.w * row + col;
            cell->unk4 = 0;
            cell->unkA = 0;
            obj->unk2A = 0;
        }
    }
    D_800A3074 -= count;
}

typedef struct {
    s16 model;
    s16 animModel;
    s16 frames;
    s16 unk6;
} Unk80058898_Def;

typedef struct {
    s32 model;
    s16 flags[10];
    s16 frames;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
} Unk80058898_Anim;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 pad6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 padE;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 pad1C;
    s32 unk20;
    u8 pad24[8];
    Unk80058898_Anim anim;
    u8 pad50[0x2C];
    s16 unk7C;
    s16 unk7E;
    s16 unk80;
    u8 pad82[0x12];
    s32 unk94;
    s32 unk98;
    s32 unk9C;
    u8 padA0[6];
    s16 unkA6;
} Unk80058898;

extern Unk80058898_Def D_800851C4[];

void func_80058898(Unk80058898 *obj, s16 type) {
    s16 idx = type - 72;
    s16 model = D_800851C4[idx].model;
    s16 animModel = D_800851C4[idx].animModel;
    Unk80058898_Anim *anim;
    s16 i;

    obj->unkC = 0;
    obj->unkA = 0;
    obj->unk8 = 0;
    obj->unk18 = 0x1000;
    obj->unk14 = 0x1000;
    obj->unk10 = 0x1000;
    obj->unk20 = D_801D70F0[model];
    obj->unk7C = obj->unk0;
    obj->unk7E = obj->unk2;
    obj->unk94 = 0x80;
    obj->unk80 = obj->unk4;
    obj->unk98 = D_800851C4[idx].unk6;
    obj->unk9C = 0x80;
    obj->unkA6 = 0;
    obj->anim.unk1A = 0;
    obj->anim.unk1C = 0;
    anim = &obj->anim;
    if (animModel != -1) {
        anim->model = D_801D70F0[animModel];
        anim->unk20 = anim->frames = D_800851C4[idx].frames;
        anim->unk1E = -1;
        for (i = 0; i < anim->frames; i++) {
            anim->flags[i] = 1;
        }
    } else {
        anim->unk1E = 0;
        anim->frames = 0;
        anim->unk1A = 0;
        anim->unk20 = 0;
    }
}

extern s16 D_801C1EFC;
extern u16 D_8008523C[];

void func_800589E8(void *arg0, void *arg1, Unk800584A4 *self) {
    Unk800584A4 *obj = &D_800A3564[self->unkA];
    Unk8003516C_Faces *faces = &((Unk8003516C *)obj)->faces;
    Unk80032344_Face *f;
    s32 params[6];
    s16 i;

    if (obj->unk2A == 0) {
        return;
    }
    if (obj->unkA6 != 0) {
        func_8003516C((Unk8003516C *)obj);
        if (D_801C1EFC != 0) {
            params[0] = 0x2B;
            params[1] = func_80050974((SVECTOR *)obj, 0x3FFF);
            params[2] = func_800508F0((SVECTOR *)obj) * 4;
            params[3] = 0x500;
            params[4] = 0;
            params[5] = 0;
            func_8004FB78(params);
        }
    }
    obj->unkA6 = 0;
    obj->unk86 = obj->unkA;
    func_80042538((Obj *)&obj->unk7C);
    func_80032344((Unk80032344 *)obj, 1);
    if (faces->state != 0) {
        obj->unk8 = D_8008523C[faces->state];
        obj->unkA += 0x10;
        faces->state--;
    }
    if (faces->left == 0) {
        return;
    }
    if (faces->timer != 0) {
        faces->timer--;
    }
    SetRotMatrix(&D_801FB868);
    SetTransMatrix(&D_801FB868);
    f = (Unk80032344_Face *)(faces->data + 8);
    for (i = 0; i < faces->count; i++, f++) {
        if (faces->used[i] != 0) {
            D_8007FF9C[f->flags & 0x1F](f);
        }
    }
    SetRotMatrix(&D_801C0B64);
    SetTransMatrix(&D_801C0B64);
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 pad4;
    s16 unk6;
    u8 r;
    u8 g;
    u8 b;
    u8 pad9;
    s16 unkC;
} Unk80058C04_Glow;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 pad6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 padE;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 pad1C;
    s32 unk20;
    u8 pad24[8];
    Unk80058C04_Glow glow;
    u8 pad3A[0x42];
    s16 unk7C;
    s16 unk7E;
    s16 unk80;
    u8 pad82[4];
    s16 unk86;
    u8 pad88[0xC];
    s32 unk94;
    s32 unk98;
    s32 unk9C;
    u8 padA0[6];
    s16 unkA6;
} Unk80058C04;

void func_80058C04(Unk80058C04 *obj, s16 type, s16 flags) {
    s16 idx;
    s16 on;
    s16 dir;
    Unk80058C04_Glow *glow;

    obj->unk2 = (flags & 0x3F) << 6;
    on = flags & 0x80;
    dir = (flags & 0xC0) << 4;
    idx = type - 0x30;
    glow = &obj->glow;
    obj->unk2 += D_80080A18[D_800A307C];
    obj->unkC = 0;
    obj->unkA = 0;
    obj->unk8 = 0;
    obj->unk18 = 0x1000;
    obj->unk14 = 0x1000;
    obj->unk10 = 0x1000;
    obj->unk20 = D_801D70F0[idx];
    obj->unk7C = obj->unk0;
    obj->unk7E = obj->unk2 - 0x180;
    obj->unk80 = obj->unk4;
    obj->unkA6 = 0;
    obj->unk86 = 0;
    obj->unk94 = 0x60;
    obj->unk98 = 0x800;
    obj->unk9C = 0x60;
    obj->glow.unk0 = func_8001E9DC(0x1000);
    obj->glow.unk6 = 0x2FD4;
    if (idx == 11) {
        obj->glow.unk2 = -1;
    } else {
        obj->glow.unk2 = 0;
    }
    glow->unkC = 0;
    switch (idx) {
    case 0:
        if (on) {
            glow->r = 0x40;
            glow->g = 0x40;
            glow->b = 0x40;
        } else {
            glow->r = 0x10;
            glow->g = 0x10;
            glow->b = 0x40;
        }
        break;
    case 1:
        if (on) {
            glow->r = 0x40;
            glow->g = 0x10;
            glow->b = 0x40;
        } else {
            glow->r = 0x50;
            glow->g = 0x10;
            glow->b = 0x10;
        }
        break;
    case 2:
        if (on) {
            glow->r = 0x10;
            glow->g = 0x40;
            glow->b = 0x10;
            break;
        }
    case 11:
        glow->r = 0x40;
        glow->g = 0x40;
        glow->b = 0x10;
        break;
    case 42:
        glow->r = 0x10;
        glow->g = 0x40;
        glow->b = 0x10;
        glow->unk6 = 0x4000;
        obj->unk20 = D_801D70F0[62];
        obj->unkA = dir;
        glow->unkC = 999;
        break;
    case 43:
        glow->r = 0x10;
        glow->g = 0x40;
        glow->b = 0x10;
        glow->unk6 = 0x4000;
        obj->unk20 = D_801D70F0[63];
        obj->unkA = dir;
        glow->unkC = 999;
        break;
    case 44:
        glow->r = 0x40;
        glow->g = 0x10;
        glow->b = 0x10;
        glow->unk6 = 0x4000;
        obj->unk20 = D_801D70F0[64];
        obj->unkA = dir;
        glow->unkC = 999;
        break;
    }
}

// NON_MATCHING: register allocation and scheduling
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1", func_80058E74);
#else
typedef struct {
    s16 unk0, unk2, unk4, unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    u8 padE[0x1E];
    s16 unk2C;
    s16 unk2E;
    u8 pad30[2];
    s16 unk32;
    u8 r, g, b, pad37;
    s16 unk38;
    s16 unk3A;
    s16 unk3C;
    u8 pad3E[0x68];
    s16 unkA6;
} Unk80058E74;

void func_80058E74(void *arg0, void *arg1, Unk800584A4 *self) {
    Unk80058E74 *obj = (Unk80058E74 *)&D_800A3564[self->unkA];
    Unk8004EDB0_Prim *prim;
    SVECTOR v;
    Unk8002A35C p;
    s16 sxy[2];
    u8 *tex;
    u32 *ot;
    s32 z;
    s32 cs;
    s32 sn;
    s16 size;
    s16 c;
    s16 t;
    s16 a;
    u8 r, g, b;

    v.vx = 0;
    v.vy = -0xE0;
    v.vz = 0;
    switch (obj->unk38) {
    case 1:
        obj->unk8 += obj->unk3A;
        if (obj->unk8 >= 0) {
            obj->unk3A -= 5;
            obj->unk8 -= 4;
        } else {
            obj->unk3A += 5;
            obj->unk8 += 4;
        }
        obj->unkC += obj->unk3C;
        if (obj->unkC >= 0) {
            obj->unk3C -= 5;
            obj->unkC -= 4;
        } else {
            obj->unk3C += 5;
            obj->unkC += 4;
        }
        if ((obj->unk8 < 0 ? -obj->unk8 : obj->unk8) < 10 && (obj->unk3A < 0 ? -obj->unk3A : obj->unk3A) < 5 &&
            (obj->unkC < 0 ? -obj->unkC : obj->unkC) < 10 && (obj->unk3C < 0 ? -obj->unk3C : obj->unk3C) < 5) {
            obj->unk38++;
        }
        break;
    case 2:
        obj->unkA6 = 0;
        obj->unk8 = 0;
        obj->unkC = 0;
        obj->unk38 = 0;
        break;
    case 999:
        v.vy = 0;
        break;
    }
    func_80032344((Unk80032344 *)obj, 1);
    SetRotMatrix(&D_801FB868);
    SetTransMatrix(&D_801FB868);
    prim = D_800A3374;
    z = RotTransPers(&v, (s32 *)sxy, &D_800A2EFC, &D_800A3394) >> 1;
    D_800A326C = z - 20;
    if (D_800A326C > 8 && D_800A326C < 0x600) {
        r = obj->r;
        g = obj->g;
        b = obj->b;
        if (obj->unk2E != 0) {
            size = (s16)(func_8001E9DC(0x200) + (obj->unk32 - 0x100)) / D_800A326C;
            g = func_800296F8(0x10, 0x40, func_8001E9DC(0x1000));
        } else {
            size = obj->unk32 / D_800A326C;
        }
        if (D_800A326C > D_800A2A22) {
            c = (0x100 - (D_800A326C - D_800A2A22)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            t = c << 5;
            r = func_800296F8(0, r, t);
            g = func_800296F8(0, g, t);
            b = func_800296F8(0, b, t);
            v.vx = 0xA0;
            v.vy = 0;
            v.vz = 0x78;
            p.y = 0;
            p.x = sxy[0];
            p.z = sxy[1];
            a = 0x200 - func_80028B04((Unk8002A35C *)&v, &p);
            cs = (size * D_800854C0[(a + 0x400) & 0xFFF]) >> 12;
            sn = (size * D_800854C0[a & 0xFFF]) >> 12;
            prim->x0 = sxy[0] - cs;
            prim->y0 = sn + sxy[1];
            prim->x1 = sn + sxy[0];
            prim->y1 = cs + sxy[1];
            prim->x2 = sxy[0] - sn;
            prim->y2 = sxy[1] - cs;
            prim->x3 = cs + sxy[0];
            prim->y3 = sxy[1] - sn;
            tex = (u8 *)D_800A3154 + 0xC34;
            *(u32 *)&prim->uv0 = *(u32 *)(tex + 0);
            prim->uvt1 = *(u32 *)(tex + 0x14);
            prim->uv2 = *(u16 *)(tex + 8);
            prim->code = 0x2C;
            setlen(prim, 9);
            prim->r0 = r;
            prim->g0 = g;
            prim->b0 = b;
            prim->uv3 = *(u16 *)(tex + 0xC);
            prim->code = (prim->code & ~1) | 2;
            ot = &D_800A32E4[D_800A326C];
            if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                AddPrim(ot, prim);
            }
            prim++;
        }
    }
    D_800A3374 = prim;
    obj->unk2C += 0x10;
    SetRotMatrix(&D_801C0B64);
    SetTransMatrix(&D_801C0B64);
}
#endif

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 pad4[2];
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 padE;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 pad1C;
    s32 unk20;
    s32 pad24[2];
    s16 unk2C;
} Unk8005942C;

extern u16 D_80080A18[];
extern s32 D_801D7084[];

void func_8005942C(Unk8005942C *obj, s16 idx, s32 angle) {
    s16 speed;
    s32 off;

    angle *= 64;
    obj->unk2 = angle;
    off = D_80080A18[D_800A307C];
    obj->unkC = 0;
    obj->unkA = 0;
    obj->unk8 = 0;
    obj->unk18 = 0x1000;
    obj->unk14 = 0x1000;
    obj->unk10 = 0x1000;
    obj->unk2 = angle + off;
    obj->unk20 = D_801D7084[idx];
    speed = func_8001E9DC(16) + 48;
    if ((s16)func_8001E9DC(2)) {
        speed = -speed;
    }
    obj->unk2C = speed;
}

void func_800594E4(void *arg0, void *arg1, Unk800584A4 *self) {
    Unk800584A4 *obj = &D_800A3564[self->unkA];

    obj->unkA = (obj->unkA + obj->unk2C) & 0xFFF;
    func_80032344((Unk80032344 *)obj, 1);
}

void func_80059540(Unk800360C8 *obj, s16 idx, s16 arg) {
    s16 models[5] = { 0x0C, 0x4E, 0x4F, 0x50, 0x51 };
    s16 angle = arg & 7;

    obj->unkA = angle << 9;
    obj->unkC = 0;
    obj->unk8 = 0;
    obj->unk94 = 0x80;
    obj->unk98 = 0x190;
    obj->unk9C = 0x280;
    obj->unkA6 = 0;
    obj->unk18 = 0x1000;
    obj->unk14 = 0x1000;
    obj->unk10 = 0x1000;
    obj->unk7C = obj->unk0;
    obj->unk7E = obj->unk2;
    obj->unk80 = obj->unk4;
    obj->unk86 = obj->unkA;
    obj->unk20 = D_801D70F0[models[arg >> 3]];
    obj->unk4C = models[arg >> 3];
    obj->unk40 = 0;
    obj->unk44 = obj->unk2;
    obj->unk2C = obj->unk0;
    obj->unk30 = obj->unk4;
    obj->unk3E = angle;
    obj->unk48 = 2;
    obj->unk4A = 0;
}

// NON_MATCHING: the sign test of D_800A7A28.unk0 reads with lhu and shifts by 15 instead of lh and 31 (2 lines)
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1", func_8005963C);
#else
typedef struct {
    s16 dx, dz, ang;
} Unk8005963C_Off;

extern Unk8005963C_Off D_80085250[][4];

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 pad6[2];
    s16 unk8;
    u8 padA[2];
    s16 unkC;
    u8 padE[2];
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
} Sub8005963C;

void func_8005963C(void *arg0, void *arg1, Unk800584A4 *self) {
    Unk800584A4 *obj = &D_800A3564[self->unkA];
    Sub8005963C *sub = (Sub8005963C *)&obj->unk2C;
    s32 params[6];
    SVECTOR unused;
    s32 i;
    s16 a;

    if (obj->unk2A == 0) {
        return;
    }
    obj->unk8C = 0;
    obj->unk8E = 0;
    obj->unk90 = 0;
    func_80032344((Unk80032344 *)obj, 1);
    if (obj->unkA6 < 0) {
        obj->unkA6 = 0;
    }
    switch (sub->unk14) {
    case 0:
        if (obj->unkA6 == 0) {
            break;
        }
        if (obj->unkA6 >= 3) {
            func_8004ACD4((SVECTOR *)obj);
            params[0] = (s16)func_8001E9DC(2) + 16;
            params[1] = func_80050974((SVECTOR *)obj, 0x3FFF);
            params[2] = func_800508F0((SVECTOR *)obj) * 4;
            params[3] = -1;
            params[4] = 0;
            params[5] = 0;
            func_8004FB78(params);
            D_800A2A1A += 10;
            func_80056ADC((SVECTOR *)obj, 0x1200);
            if (sub->unk1E != 0) {
                func_8004DE24((Unk80032344 *)obj, 100);
                obj->unk2A = 0;
                break;
            }
            func_8004DA48(obj, &obj->unk8, sub->unk20, 0, 0x40, 0, 0x1000, 0x20, 0);
            obj->unk20 = D_801D7184.unk0;
            obj->unk18 = 0x4000;
            obj->unk14 = 0x4000;
            obj->unk10 = 0x4000;
            obj->unk4A = 1;
            if ((s16)func_8001E9DC(2) == 0) {
                break;
            }
        }
        sub->unk10 = 0x80;
        sub->unk16 = 0x80;
        sub->unk14++;
        a = D_800A7A28[obj->unkB2].unk0 < 0;
        i = a;
        if (D_800A7A28[obj->unkB2].unk4 < 0) {
            i = a | 2;
        }
        sub->unk8 = sub->unk0 + D_80085250[sub->unk12 & 3][i].dx;
        sub->unkC = sub->unk4 + D_80085250[sub->unk12 & 3][i].dz;
        if (sub->unk12 >= 4) {
            sub->unk1A = -D_80085250[sub->unk12 & 3][i].ang;
        } else {
            sub->unk1A = D_80085250[sub->unk12 & 3][i].ang;
        }
        obj->unkC = func_800296F8(0, sub->unk1A, sub->unk10);
        a = sub->unk18;
        obj->unk2 = func_800296F8(a, a + 0x80, sub->unk10);
        obj->unk7C = func_800296F8(sub->unk0, sub->unk8, sub->unk10);
        obj->unk80 = func_800296F8(sub->unk4, sub->unkC, sub->unk10);
        obj->unk94 = func_800296F8(0x80, 200, sub->unk10);
        obj->unk98 = func_800296F8(400, 0x100, sub->unk10);
        break;
    case 1:
        sub->unk10 += sub->unk16;
        sub->unk16 += 30;
        if (sub->unk10 >= 0x1000) {
            sub->unk10 = 0x1000;
            sub->unk16 = -(sub->unk16 >> 2);
            sub->unk1C--;
        }
        obj->unkC = func_800296F8(0, sub->unk1A, sub->unk10);
        a = sub->unk18;
        obj->unk2 = func_800296F8(a, a + 0x80, sub->unk10);
        obj->unk7C = func_800296F8(sub->unk0, sub->unk8, sub->unk10);
        obj->unk80 = func_800296F8(sub->unk4, sub->unkC, sub->unk10);
        obj->unk94 = func_800296F8(0x80, 200, sub->unk10);
        obj->unk98 = func_800296F8(400, 0x100, sub->unk10);
        if (sub->unk1C == 0) {
            obj->unkA6 = 0;
            sub->unk14++;
        }
        break;
    case 2:
        if (obj->unkA6 >= 3) {
            func_8004ACD4((SVECTOR *)obj);
            params[0] = (s16)func_8001E9DC(2) + 16;
            params[1] = func_80050974((SVECTOR *)obj, 0x3FFF);
            params[2] = func_800508F0((SVECTOR *)obj) * 4;
            params[3] = -1;
            params[4] = 0;
            params[5] = 0;
            func_8004FB78(params);
            D_800A2A1A += 10;
            func_80056ADC((SVECTOR *)obj, 0x1200);
            if (sub->unk1E == 0) {
                func_8004DA48(obj, &obj->unk8, sub->unk20, 0, 0x40, 0, 0x1000, 0x20, 0);
                obj->unk18 = 0x4000;
                obj->unk14 = 0x4000;
                obj->unk10 = 0x4000;
                obj->unk20 = D_801D7184.unk0;
                obj->unk4A = 1;
            } else {
                func_8004DE24((Unk80032344 *)obj, 100);
                obj->unk2A = 0;
            }
        }
        obj->unkA6 = 0;
        break;
    }
    func_80042538((Obj *)&obj->unk7C);
}
#endif

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 pad6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 padE;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 pad1C;
    s32 unk20;
    u8 pad24[0x58];
    s16 unk7C;
    s16 unk7E;
    s16 unk80;
    s16 pad82[2];
    s16 unk86;
    u8 pad88[0xC];
    s32 unk94;
    s32 unk98;
    s32 unk9C;
    u8 padA0[6];
    s16 unkA6;
} Unk80059BC4;

extern s32 D_801D70B8[];

void func_80059BC4(Unk80059BC4 *obj, s16 idx, s32 angle) {
    s16 scale[5] = { 0x1800, 0x1000, 0x1000, 0x1000, 0x1800 };
    SVECTOR ofs[5] = {
        { 0x280, 0x80, 0x80, 0 },
        { 0x100, 0x80, 0x300, 0 },
        { 0x100, 0x7E, 0x100, 0 },
        { 0x90, 0x340, 0x90, 0 },
        { 0xA0, 0x200, 0xA0, 0 },
    };

    obj->unkC = 0;
    obj->unk8 = 0;
    obj->unkA = angle << 9;
    obj->unk7C = obj->unk0;
    obj->unk7E = obj->unk2;
    obj->unk80 = obj->unk4;
    obj->unk94 = ofs[idx - 0x5D].vx;
    obj->unk98 = ofs[idx - 0x5D].vy;
    obj->unk9C = ofs[idx - 0x5D].vz;
    obj->unkA6 = 0;
    obj->unk86 = obj->unkA;
    obj->unk10 = obj->unk14 = obj->unk18 = scale[idx - 0x5D];
    obj->unk20 = D_801D70B8[idx];
}

void func_80059D64(void *arg0, void *arg1, Unk800584A4 *self) {
    Unk800584A4 *obj = &D_800A3564[self->unkA];

    func_80032344((Unk80032344 *)obj, 1);
    func_80042538((Obj *)&obj->unk7C);
}

typedef struct {
    SVECTOR pos[4][4];
    SVECTOR vel[4][4];
    s16 unk100;
    s16 unk102;
    s16 unk104;
} Unk8005A22C;

extern void SetPolyFT4(void *p);

void func_80059DB8(void) {
    Unk8005A22C *d = (Unk8005A22C *)D_800A317C->vals;
    SVECTOR v[4];
    s32 sxy;
    Unk80059DB8_Prim *p;
    u8 *tex;
    u32 *ot;
    s16 visible = 0;
    s16 scale;
    s16 n;
    s16 c;
    s16 far;
    s16 i;
    s16 j;

    SetRotMatrix(&D_801C0B64);
    SetTransMatrix(&D_801C0B64);
    n = func_800296F8(0, 4, D_800A350C->unk1788);
    scale = d->unk102;
    if (d->unk102 > 0x1000) {
        scale = 0x1000;
    }
    for (i = 0; i < n; i++) {
        for (j = 0; j < 4; j++) {
            v[j].vx = d->pos[j][i].vx + ((d->vel[j][i].vx * scale) >> 12);
            v[j].vz = d->pos[j][i].vz + ((d->vel[j][i].vz * scale) >> 12);
            v[j].vy = d->pos[j][i].vy;
            if (ABS(d->vel[j][i].vx) > 0x100 || d->vel[j][i].vz > 0x100) {
                d->vel[j][i].vx %= 0x100;
                d->vel[j][i].vz %= 0x100;
            }
        }
        D_800A326C = RotTransPers(&v[3], &sxy, &D_800A2EFC, &D_800A3394) >> 1;
        p = D_800A3374;
        far = D_800A2A22 < D_800A326C ? -1 : 0;
        RotTransPers4(&v[3], &v[2], &v[1], &v[0], (s32 *)&p->x0, (s32 *)&p->x1, (s32 *)&p->x2, (s32 *)&p->x3,
                      &D_800A2EFC, &D_800A3394);
        if ((D_800A3394 & ~0x1FFF) || p->x0 < -60 || p->x0 > 400) {
            continue;
        }
        D_800A326C = func_800293A4() - 32;
        if (D_800A326C < 32 || D_800A326C >= 32 + 0x9DE) {
            continue;
        }
        if (D_800A326C > D_800A2A22) {
            c = (0x100 - (D_800A326C - D_800A2A22)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            tex = D_800A3154;
            p->uv0 = *(u16 *)(tex + 0x1B8);
            p->uvt1 = *(u32 *)(tex + 0x1BC);
            p->uv2 = *(u16 *)(tex + 0x1C0);
            p->uv3 = *(u16 *)(tex + 0x1C4);
            p->clut = *(u16 *)(tex + 0x1DA);
            visible = -1;
            if (!far) {
                SetPolyFT4(p);
                p->code |= 3;
            } else {
                SetPolyFT4(p);
                p->r0 = c;
                p->g0 = c;
                p->b0 = c;
                p->code |= 2;
            }
            ot = D_800A32E4 + D_800A326C;
            if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                AddPrim(ot, p++);
            }
            D_800A3374 = p;
        }
    }
    if (d->unk104 != 0) {
        d->unk102 = func_800437C8(d->unk102, 0, 4);
        if (d->unk102 == 0) {
            func_80021554();
            return;
        }
    } else {
        d->unk102 = func_800437C8(d->unk102, 0x1000, 25);
        if (d->unk102 == 0x1000) {
            d->unk104 = -1;
            d->unk102 = 0x2000;
        }
    }
    if (visible == 0) {
        func_80021554();
    }
}

void func_80059DB8(void);

void func_8005A22C(SVECTOR *pos, s16 arg1) {
    s16 dx[4] = {-1, 1, -1, 1};
    s16 dz[4] = {-1, -1, 1, 1};
    Unk8003BA6C_Task *t;
    Unk8005A22C *p;
    s16 i;
    s16 j;

    if (D_800A350C->unk1788 == 0) {
        return;
    }
    t = func_80021264(func_80059DB8, 3, 0x106);
    if (t == NULL) {
        return;
    }
    p = (Unk8005A22C *)t->data;
    for (i = 0; i < 4; i++) {
        D_800A34B4.vx = pos->vx + func_8001E9DC(0x100) - 0x80;
        D_800A34B4.vz = pos->vz + func_8001E9DC(0x100) - 0x80;
        for (j = 0; j < 4; j++) {
            p->vel[j][i].vx = ((s16)func_8001E9DC(0x80) + 0x80) * dx[j];
            p->vel[j][i].vz = ((s16)func_8001E9DC(0x80) + 0x80) * dz[j];
            p->pos[j][i].vx = D_800A34B4.vx;
            p->pos[j][i].vy = pos->vy;
            p->pos[j][i].vz = D_800A34B4.vz;
        }
    }
    p->unk102 = arg1;
    p->unk100 = 0x4000;
    p->unk104 = 0;
}

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2B50);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2B58);

typedef struct {
    SVECTOR pos;
    SVECTOR vel[16];
    SVECTOR out[16];
    s16 angle[16];
    s16 unk128[16];
    s16 unk148;
    u8 unk14A[16];
    u8 pad15A[0x10];
    s16 unk16A;
    s16 unk16C;
} Unk8005A42C;

extern SVECTOR D_800A2B50;
extern void func_8005A670();

void func_8005A42C(SVECTOR *pos, s32 arg1, s16 arg2) {
    s32 y;
    SVECTOR v = D_800A2B50;
    Unk8005A42C *d;
    Unk8003BA6C_Task *task;
    s16 n;
    s16 i;

    y = arg1;
    n = func_800296F8(0, arg2, D_800A350C->unk1788);
    if (n == 0) {
        return;
    }
    task = func_80021264(func_8005A670, 3, 0x16E);
    if (task == NULL) {
        return;
    }
    d = (Unk8005A42C *)task->data;
    d->unk16C = func_800296F8(4, 0x10, n);
    d->unk148 = func_800296F8(30, 100, n);
    d->unk16A = 0x1000;
    d->pos.vx = pos->vx;
    d->pos.vy = pos->vy;
    d->pos.vz = pos->vz;
    d->unk16C = 1;
    i = 15;
    PushMatrix();
    do {
        D_800A34B4.vx = func_8001E9DC(0x1000);
        D_800A34B4.vy = func_8001E9DC(0x1000);
        D_800A34B4.vz = func_8001E9DC(0x1000);
        func_80043E14(&D_800A34B4, &v, (SVECTOR *)&D_800A2A10, &d->out[i]);
        d->out[i].vx >>= 1;
        d->out[i].vz >>= 1;
        d->vel[i].vx = func_8001E9DC(15) - 7;
        d->vel[i].vy = func_8001E9DC(15) - 7 + y;
        d->vel[i].vz = func_8001E9DC(15) - 7;
        d->angle[i] = func_8001E9DC(0x1000);
        d->unk128[i] = func_800296F8((s16)(func_8001E9DC(0x300) - 0x180), 0, n);
        if ((s16)func_8001E9DC(2)) {
            d->unk14A[i] = 8;
        } else {
            d->unk14A[i] = 9;
        }
    } while (i--);
    PopMatrix();
}

extern s16 D_800A33B4;

void func_8005A670(void) {
    Unk8005A42C *d = (Unk8005A42C *)D_800A317C->vals;
    s16 sxy[2];
    Unk80059DB8_Prim *p;
    u8 *tex;
    u32 *ot;
    s32 r;
    s32 s;
    s32 c;
    s16 far;
    s16 col;
    s16 i;

    PushMatrix();
    D_800A349C.vx = d->pos.vx - D_800A3194.vx;
    D_800A349C.vy = d->pos.vy - D_800A3194.vy;
    D_800A349C.vz = d->pos.vz - D_800A3194.vz;
    ApplyMatrix(&D_801C0B64, &D_800A349C, &D_801C1EC4);
    SetRotMatrix(&D_801C0B64);
    func_80070C9C(&D_801FB868, &D_801C1EC4);
    SetTransMatrix(&D_801FB868);
    i = d->unk16C;
    while (i-- != 0) {
        D_800A326C = RotTransPers(&d->vel[i], (s32 *)sxy, &D_800A2EFC, &D_800A3394) >> 1;
        if (!(D_800A3394 & ~0x1FFF)) {
            d->vel[i].vx += d->out[i].vx;
            d->vel[i].vy += d->out[i].vy;
            d->vel[i].vz += d->out[i].vz;
            p = D_800A3374;
            far = D_800A2A22 < D_800A326C ? -1 : 0;
            r = func_800296F8(D_800A33B4 * 10, d->unk148 * D_800A33B4, d->unk16A) / D_800A326C;
            d->angle[i] += d->unk128[i];
            s = (D_800854C0[d->angle[i] & 0xFFF] * (s16)r) >> 12;
            c = (D_800854C0[(d->angle[i] + 0x400) & 0xFFF] * (s16)r) >> 12;
            p->x1 = sxy[0] - s;
            p->y1 = c + sxy[1];
            p->x2 = s + sxy[0];
            p->y2 = sxy[1] - c;
            p->x3 = sxy[0] - c;
            p->y3 = sxy[1] - s;
            p->x0 = c + sxy[0];
            p->y0 = s + sxy[1];
            if (D_800A326C > D_800A2A22) {
                col = (0x100 - (D_800A326C - D_800A2A22)) >> 1;
                if (col > 0x80) {
                    col = 0x80;
                }
            } else {
                col = 0x80;
            }
            tex = (u8 *)D_800A3154 + d->unk14A[i] * 0x2C;
            p->uv0 = *(u16 *)(tex + 0);
            p->uvt1 = *(u32 *)(tex + 4);
            p->uv2 = *(u16 *)(tex + 8);
            p->uv3 = *(u16 *)(tex + 0xC);
            p->clut = *(u16 *)(tex + 0x22);
            if (!far) {
                SetPolyFT4(p);
                p->code |= 3;
            } else {
                SetPolyFT4(p);
                p->r0 = col;
                p->g0 = col;
                p->b0 = col;
                p->code |= 2;
            }
            if (d->vel[i].vy < 0) {
                d->vel[i].vy = 0;
            }
            d->out[i].vy -= 4;
            if (D_800A326C > 8 && col > 0) {
                ot = D_800A32E4 + D_800A326C;
                if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                    AddPrim(ot, p++);
                }
                D_800A3374 = p;
            }
        }
    }
    PopMatrix();
    d->unk16A -= 200;
    if (d->unk16A <= 0) {
        func_80021554();
    }
}

extern s16 D_801C1EFE;
extern u16 D_800852B0[][16];

u16 func_8005AB1C(buttons, config)
u16 buttons;
s16 config;
{
    u16 *map;
    u16 out;
    s16 i;

    if (D_801C1EFE != 0) {
        config += 3;
    }
    map = D_800852B0[config];
    out = 0;
    for (i = 0; i < 16; i++) {
        if ((buttons >> i) & 1) {
            out |= map[i];
        }
    }
    return out;
}

// NON_MATCHING: the original clears landed inside the airborne block yet still gives it the last saved register; ours clears it at the top, plus scheduling of the probe copies (26 lines)
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1", func_8005ABA8);
#else
typedef struct {
    s16 x, y, z;
    u8 pad6[2];
    s16 prevx, prevy, prevz;
    u8 padE[4];
    s16 unk12;
    u8 pad14[0x18];
    s16 unk2C;
    s16 unk2E;
    u8 pad30[0xC];
    s32 unk3C;
    u8 pad40[4];
    s32 unk44;
    u8 pad48[4];
    s16 unk4C;
    u8 pad4E[2];
    s16 unk50;
    u8 pad52[0x12];
    Anim anim;
    u8 pad84[0x10];
    s16 probex, probey, probez;
    u8 pad9A[4];
    s16 unk9E;
    u8 padA0[4];
    s16 unkA4;
    s16 unkA6;
    s16 unkA8;
    u8 padAA[6];
    s32 unkB0;
    u8 padB4[8];
    s16 unkBC;
    u8 padBE[2];
    s16 unkC0;
    u8 padC2[4];
    s16 unkC6;
    s16 unkC8;
    u8 padCA[4];
    s16 unkCE;
    u8 padD0[0x24];
    s16 unkF4;
    u8 padF6[0x5C];
    s16 unk152;
} Unk8005ABA8;

extern s16 D_801C1EF2;
extern const s16 D_8007C570[];
extern s16 func_8005D780();

void func_8005ABA8(Unk8005ABA8 *obj) {
    Unk80041178List *list = D_801F7D28->list;
    Unk800436E4_Probe *probe;
    s32 a;
    s16 floor;
    s16 ground;
    s16 landed = 0;
    SVECTOR unused[3];
    char nl[2] = "\r\n";

    func_80039518((Unk80045EF4 *)obj);
    obj->x += obj->unk3C;
    obj->z += obj->unk44;
    obj->unk12 += obj->unkCE;
    func_80031200((Unk80031200 *)obj);
    obj->unkC6 = -1;
    obj->unkC8 = 0;
    obj->unkBC = 0;
    probe = (Unk800436E4_Probe *)&obj->probex;
    obj->probex = obj->x;
    obj->probey = obj->y;
    obj->probez = obj->z;
    func_80042570(probe);
    func_80041C48(probe);
    if (obj->unkC0 != 0) {
        obj->x += obj->unkA4;
        obj->z += obj->unkA8;
    }
    obj->unkC0 = 0;
    if (obj->unk152 == 0) {
        list->entries[list->count].id = D_800A317C->id;
        list->entries[list->count].obj = (Unk80041178 *)probe;
        list->count++;
    }
    obj->unk9E = -obj->unk12;
    floor = obj->unkC6;
    ground = func_8005D780(obj);
    func_80023E80(obj, &a, &a);
    if (floor == -1 || floor < ground) {
        floor = ground;
    }
    if (obj->unk2C != 4) {
        if (floor + 0x80 < obj->y) {
            obj->unk2C = 8;
            obj->anim.unk14 = 0;
        }
        if (obj->unkA6 > 0) {
            obj->y += obj->unkA6;
        }
        if (obj->unk2C != 8 && floor < obj->y) {
            obj->y = floor;
        }
    } else if (obj->unkA6 < 0 && obj->unkA6 > -0x100) {
        obj->x = obj->prevx;
        obj->y = obj->prevy;
        obj->y = obj->prevy + obj->unkA6 - 10;
        obj->z = obj->prevz;
        obj->unk4C = 0;
        obj->unk50 = 0;
        obj->unk2E = -0x18;
        obj->unk2C = 8;
        obj->probex = obj->x;
        obj->probey = obj->y;
        obj->probez = obj->z;
    }
    obj->y += obj->unk2E;
    if (obj->unk2C == 8) {
        if (obj->y <= floor) {
            if (ground < floor) {
                landed = -1;
                if (obj->y < ground) {
                    floor = ground;
                }
            } else if (floor - obj->y < 0x100) {
                landed = -1;
            }
        }
        if (landed == -1) {
            obj->unkB0 = 0x380;
            obj->unk2C = 0;
            if (obj->unk50 < 0) {
                func_80024DA8(&obj->anim, D_8007C570[obj->unkF4], 0, -200, 3);
            } else if (obj->unk50 > 0) {
                func_80024DA8(&obj->anim, D_8007C570[obj->unkF4], 0, 200, 3);
            } else {
                func_80024DA8(&obj->anim, D_8007C550[obj->unkF4], 0, 0, 3);
                obj->unk2C = 0xC;
            }
            obj->unk2E = 0;
            obj->y = floor;
            obj->unk4C = 0;
        }
        if (landed == 0) {
            if (D_801C1EF2 != 0) {
                obj->unk2E = func_800437C8(obj->unk2E, -0x100, 8);
            } else {
                obj->unk2E = func_800437C8(obj->unk2E, -0x100, 0x18);
            }
        }
    }
    if (obj->unk2C != 4 && obj->unk2C != 8 && obj->y < floor + 0x80) {
        obj->y = floor;
    }
    obj->unkA4 = 0;
    obj->unkA6 = 0;
    obj->unkA8 = 0;
    obj->unkC0 = 0;
    if (obj->y < 0) {
        obj->y = func_80023E80(obj, &a, &a);
        if (obj->unk2C == 8) {
            obj->unk2C = 0;
            if (obj->unk50 < 0) {
                func_80024DA8(&obj->anim, D_8007C570[obj->unkF4], 0, -200, 3);
            } else if (obj->unk50 > 0) {
                func_80024DA8(&obj->anim, D_8007C570[obj->unkF4], 0, 200, 3);
            } else {
                func_80024DA8(&obj->anim, D_8007C550[obj->unkF4], 0, 0, 3);
                obj->unk2C = 0xC;
            }
            obj->unk2E = 0;
            obj->y = floor;
            obj->unk4C = 0;
        }
    }
    obj->prevx = obj->x;
    obj->prevy = obj->y;
    obj->prevz = obj->z;
}
#endif

void func_8005B0F0(Unk8005B554 *obj) {
    if (obj->unkCE > -0x20) {
        obj->unkCE = func_800437C8(obj->unkCE, -0x20, 8);
    } else {
        obj->unkCE = func_800437C8(obj->unkCE, -0x40, 2);
    }
}

void func_8005B144(Unk8005B554 *obj) {
    if (obj->unkCE < 0x20) {
        obj->unkCE = func_800437C8(obj->unkCE, 0x20, 8);
    } else {
        obj->unkCE = func_800437C8(obj->unkCE, 0x40, 2);
    }
}

void func_8005B198(Unk8005B554 *obj) {
    obj->unkCE = func_800437C8(obj->unkCE, 0, 0x10);
}

void func_8005B1CC(Unk8005B554 *obj) {
    obj->unk6A = func_800437C8(obj->unk6A, 200, 24);
    obj->unk50 = func_80031C58((Anim *)obj->unk64) << 1;
}

void func_8005B210(Unk8005B554 *obj) {
    obj->unk6A = func_800437C8(obj->unk6A, -200, 24);
    obj->unk50 = func_80031C58((Anim *)obj->unk64);
}

void func_8005B250(Unk8005B554 *obj) {
    Unk8005B554_114 *p = &obj->unk114;

    if (obj->unk6A != 0) {
        obj->unk6A = func_800437C8(obj->unk6A, 0, 24);
    }
    obj->unk50 = func_80031C58((Anim *)obj->unk64);
    if (obj->unk4C > 0) {
        obj->unk4C -= 8;
        if (obj->unk4C < 0) {
            obj->unk4C = 0;
        }
    } else if (obj->unk4C < 0) {
        obj->unk4C += 8;
        if (obj->unk4C > 0) {
            obj->unk4C = 0;
        }
    }
    if (obj->unk6A == 0 && (p->unkC != 0 || obj->unkF0 == 0)) {
        func_80024DA8(obj->unk64, D_8007C550[obj->unkF4], 0, 0, 8);
        obj->unk2C = 12;
    }
}

extern s16 D_800A2E84;

extern Entry16 *D_800A353C;

extern volatile u16 D_800A32AC[];

void func_8005B34C(Unk8005B554 *obj) {
    if (obj->unk2C == 9) {
        return;
    }
    if (obj->unk2C == 0) {
        if (D_800A32AC[0] & 0x1000) {
            obj->unk50 = 100;
        } else if (D_800A32AC[0] & 0x4000) {
            obj->unk50 = -50;
        } else {
            obj->unk50 = 0;
        }
    }
    obj->unk2C = 4;
    obj->unk2E = 200;
    if (obj->unk50 == 0) {
        func_80024DA8(obj->unk64, 0x13, 0, 0xB8, 1);
    } else {
        func_80024DA8(obj->unk64, 0x12, ((u16 *)D_800A353C[18].p)[10], 0xB8, 8);
    }
}

extern const s16 D_8007C590[];

void func_8005B428(Unk8005B554 *obj) {
    obj->unk2C = 1;
    func_80024DA8(obj->unk64, D_8007C590[obj->unkF4], 0, -350, 3);
    obj->unk4C = 0x30;
    obj->unk50 = 0;
}

void func_8005B488(Unk8005B554 *obj) {
    obj->unk2C = 2;
    func_80024DA8(obj->unk64, D_8007C590[obj->unkF4], 0, 350, 3);
    obj->unk4C = -0x30;
    obj->unk50 = 0;
}

void func_8005B4E8(Unk8005B554 *obj) {
    D_800A2E84 = 0;
    obj->unk2C = 5;
    func_80024DA8(obj->unk64, 0x14, 2000, 500, 3);
    obj->unk4C = 0x60;
    obj->unk50 = 0;
    obj->unkB0 = 0x1C0;
    obj->unk78 |= 1;
}

void func_8005B554(Unk8005B554 *obj) {
    D_800A2E84 = 0;
    obj->unk2C = 6;
    func_80024DA8(obj->unk64, 0x15, 2000, 500, 3);
    obj->unk4C = -0x60;
    obj->unk50 = 0;
    obj->unkB0 = 0x1C0;
    obj->unk78 |= 1;
}

void func_8005B5C0(Unk8005B554 *obj) {
    s32 params[6];

    if (obj->unkF8[obj->unkFE] != 0) {
        obj->unk2C = 7;
        obj->unk32 = 0x18;
        obj->unk4C = 0;
        obj->unk50 = 0;
        obj->unk34 = obj->unk12;
        func_80024DA8(obj->unk64, 0x16, 0x800, 0xA4, 4);
        if (obj->unk114.unk8 == 0 || --obj->unk114.unk8 == 0) {
            params[0] = 0x30;
            params[1] = 0x3FFF;
            params[2] = 0;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 1;
            params[3] += D_801C1EF6;
            func_8004FB78(params);
            obj->unk114.unk8 = func_8001E9DC(3) + 3;
        }
    }
}

extern s16 D_801C1EF8;

void func_8005B6AC(Unk8005B554 *obj) {
    Unk8005B554_114 *st = &obj->unk114;
    s32 params[6];
    SVECTOR unused;
    s16 fired;
    s16 aim;

    fired = 0;
    if (obj->unkF0 != 0) {
        obj->unkF0--;
    }
    if (obj->unk114.unkC != 0) {
        return;
    }
    aim = 0;
    if (D_800A3534 != NULL) {
        func_80028E14((Unk8002A35C *)obj, D_800A3534, (Unk8002A35C *)&D_800A34B4);
        aim = D_800A34B4.vx;
        if (ABS(D_800A34B4.vx) > 0x180) {
            aim = 0;
        }
    }
    switch (obj->unkF4) {
    case 1:
        if (obj->unkF0 != 0) {
            if (!(*D_800A32AC & 0x40)) {
                obj->unkF0 = 0;
            }
            if (obj->unkF0 > 10) {
                obj->unkF0 = 10;
            }
        } else if (*D_800A32AC & 0x40) {
            params[0] = 6;
            params[1] = 0x3FFF;
            params[2] = 0;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            func_8004FB78(params);
            func_80056ADC((SVECTOR *)obj, 0x800);
            func_800369FC((Unk800369FC *)obj, 1, 0, 0, aim);
            fired = -1;
            obj->unkF0 = 10;
            obj->unk114.unk42 = -1;
            if (--obj->unkF6 == 0) {
                st->unkA = 0;
                st->unkC = 10;
                st->unkE = -1;
            }
        }
        break;
    case 2:
        if (obj->unkF0 == 0) {
            if (*D_800A32AC & 0x40) {
                params[0] = 7;
                params[1] = 0x3FFF;
                params[2] = 0;
                params[3] = 0x400;
                params[4] = 0;
                params[5] = 0;
                func_8004FB78(params);
                func_80056ADC((SVECTOR *)obj, 0xA00);
                func_800369FC((Unk800369FC *)obj, 1, 0x40, 0, aim);
                func_800369FC((Unk800369FC *)obj, 1, 0x40, 0, aim);
                func_800369FC((Unk800369FC *)obj, 1, 0x40, 0, aim);
                func_800369FC((Unk800369FC *)obj, 1, 0x40, 0, aim);
                func_800369FC((Unk800369FC *)obj, 1, 0x40, 0, aim);
                func_800369FC((Unk800369FC *)obj, 1, 0x40, 0, aim);
                func_800369FC((Unk800369FC *)obj, 1, 0x40, 0, aim);
                func_800369FC((Unk800369FC *)obj, 1, 0x40, 0, aim);
                fired = -1;
                obj->unk114.unk42 = -1;
                obj->unkF0 = 0x1E;
                if (--obj->unkF6 != 0) {
                    st->unkA = 0;
                    st->unkC = 10;
                    st->unkE = -1;
                }
            }
        } else if (!(*D_800A32AC & 0x40)) {
            obj->unkF0 = 0;
        }
        break;
    case 3:
        if (obj->unkF0 == 0 && (*D_800A32AC & 0x40)) {
            params[0] = 8;
            params[1] = 0x3FFF;
            params[2] = 0;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            func_8004FB78(params);
            func_80056ADC((SVECTOR *)obj, 0xA00);
            func_800369FC((Unk800369FC *)obj, 1, 0, 0, aim);
            fired = -1;
            obj->unk114.unk42 = -1;
            obj->unkF0 = 2;
            if (--obj->unkF6 == 0 && st->unkA != 0) {
                st->unkA = 0;
                st->unkC = 10;
                st->unkE = -1;
            }
        }
        break;
    case 4:
        if (obj->unkF0 == 0 && (*D_800A32AC & 0x40)) {
            params[0] = 9;
            params[1] = 0x3FFF;
            params[2] = 0;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            func_8004FB78(params);
            func_80056ADC((SVECTOR *)obj, 0xC00);
            func_800369FC((Unk800369FC *)obj, 2, 0, 0, aim);
            fired = -1;
            obj->unk114.unk42 = -1;
            obj->unkF0 = 3;
            if (--obj->unkF6 == 0 && st->unkA != 0) {
                st->unkA = 0;
                st->unkC = 10;
                st->unkE = -1;
            }
        }
        break;
    case 5:
        if (obj->unkF0 != 0) {
            if (!(*D_800A32AC & 0x40)) {
                obj->unkF0 = 0;
            }
        } else if (*D_800A32AC & 0x40) {
            params[0] = 7;
            params[1] = 0x3FFF;
            params[2] = 0;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            func_8004FB78(params);
            func_80056ADC((SVECTOR *)obj, 0xC00);
            func_800369FC((Unk800369FC *)obj, 10, 0, -1, aim);
            fired = -1;
            obj->unk114.unk42 = -1;
            obj->unkF0 = 0x1E;
            if (--obj->unkF6 != 0) {
                st->unkA = 0;
                st->unkC = 10;
                st->unkE = -1;
            }
        }
        break;
    case 6:
        if (obj->unkF0 == 0 && (*D_800A32AC & 0x40)) {
            params[0] = 10;
            params[1] = 0x3FFF;
            params[2] = 0;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            func_8004FB78(params);
            func_80056ADC((SVECTOR *)obj, 0xE00);
            func_800369FC((Unk800369FC *)obj, 3, 0, 0, aim);
            fired = -1;
            obj->unk114.unk42 = -1;
            obj->unkF0 = 4;
            if (--obj->unkF6 == 0 && st->unkA != 0) {
                st->unkA = 0;
                st->unkC = 10;
                st->unkE = -1;
            }
        }
        break;
    }
    if (fired != 0 && obj->unkF4 != 1 && obj->unkF6 <= 0 && st->unkC == 0) {
        func_80051778(1, -1);
        obj->unkF4 = 1;
        obj->unkF6 = 0xF;
        st->unkA = 0;
        st->unkC = 10;
        st->unkE = -1;
    }
    if (D_801C1EF8 != 0) {
        obj->unkF6 = 999;
    }
    if (*D_800A343C & 0x80) {
        func_8005B5C0(obj);
    }
}

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007B2A8);

extern void func_8005B6AC(Unk8005B554 *obj);

void func_8005BD54(Unk8005B554 *obj) {
    u16 *e = (u16 *)D_800A353C[obj->unk66].p;
    s32 params[6];

    switch (obj->unk114.unk6) {
    case 0:
        if (e[10] < obj->unk70) {
            params[0] = 0x21;
            params[1] = 0x800;
            params[2] = -0x400;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            func_8004FB78(params);
            func_80056ADC((SVECTOR *)obj, 1);
            obj->unk114.unk6 = 1;
        }
        break;
    case 1:
        if (obj->unk70 < e[10]) {
            params[0] = 0x21;
            params[1] = 0x800;
            params[2] = 0x400;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            func_8004FB78(params);
            func_80056ADC((SVECTOR *)obj, 1);
            obj->unk114.unk6 = 0;
        }
        break;
    }
    func_8005B6AC(obj);
    if (obj->unk2C == 7) {
        return;
    }
    if (D_800A343C[0] & 0x10) {
        func_8005B34C(obj);
    } else if (D_800A32AC[0] & 2) {
        func_8005B554(obj);
    } else if (D_800A32AC[0] & 1) {
        func_8005B4E8(obj);
    } else if (!(D_800A32AC[0] & 4) && (D_800A32AC[0] & 8)) {
        func_8005B488(obj);
    } else if (!(D_800A32AC[0] & 4)) {
        func_80024DA8(obj->unk64, D_8007C550[obj->unkF4], 0, 0, 8);
        obj->unk2C = 12;
        obj->unk4C = 0;
    }
    if (D_800A32AC[0] & 0x8000) {
        func_8005B0F0(obj);
    } else if (D_800A32AC[0] & 0x2000) {
        func_8005B144(obj);
    } else {
        func_8005B198(obj);
    }
}

extern void func_8005B428(Unk8005B554 *obj);
extern void func_8005B0F0(Unk8005B554 *obj);
extern void func_8005B144(Unk8005B554 *obj);
extern void func_8005B198(Unk8005B554 *obj);

void func_8005BFCC(Unk8005B554 *obj) {
    u16 *e = (u16 *)D_800A353C[obj->unk66].p;
    s32 params[6];

    switch (obj->unk114.unk6) {
    case 0:
        if (e[10] < obj->unk70) {
            params[0] = 0x21;
            params[1] = 0x800;
            params[2] = -0x400;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            func_8004FB78(params);
            func_80056ADC((SVECTOR *)obj, 1);
            obj->unk114.unk6 = 1;
        }
        break;
    case 1:
        if (obj->unk70 < e[10]) {
            params[0] = 0x21;
            params[1] = 0x800;
            params[2] = 0x400;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            func_8004FB78(params);
            func_80056ADC((SVECTOR *)obj, 1);
            obj->unk114.unk6 = 0;
        }
        break;
    }
    func_8005B6AC(obj);
    if (obj->unk2C == 7) {
        return;
    }
    if (D_800A343C[0] & 0x10) {
        func_8005B34C(obj);
    } else if (D_800A32AC[0] & 1) {
        func_8005B4E8(obj);
    } else if (D_800A32AC[0] & 2) {
        func_8005B554(obj);
    } else if (!(D_800A32AC[0] & 8) && (D_800A32AC[0] & 4)) {
        func_8005B428(obj);
    } else if (!(D_800A32AC[0] & 8)) {
        func_80024DA8(obj->unk64, D_8007C550[obj->unkF4], 0, 0, 8);
        obj->unk2C = 12;
        obj->unk4C = 0;
    }
    if (D_800A32AC[0] & 0x8000) {
        func_8005B0F0(obj);
    } else if (D_800A32AC[0] & 0x2000) {
        func_8005B144(obj);
    } else {
        func_8005B198(obj);
    }
}

extern const s16 D_8007C570[];
extern volatile u16 D_800A32AC[];

void func_8005C244(Unk8005B554 *obj) {
    if (D_800A2E84 != 0) {
        func_80024DA8(obj->unk64, D_8007C570[obj->unkF4], 0, 0, 0);
        obj->unk2C = 0;
        obj->unk4C = 0;
        obj->unkB0 = 0x380;
        obj->unk78 &= ~1;
    }
    if (D_800A32AC[0] & 0x8000) {
        func_8005B0F0(obj);
    } else {
        func_8005B198(obj);
    }
}

void func_8005C2E8(Unk8005B554 *obj) {
    if (D_800A2E84 != 0) {
        func_80024DA8(obj->unk64, D_8007C570[obj->unkF4], 0, 0, 0);
        obj->unk2C = 0;
        obj->unk4C = 0;
        obj->unkB0 = 0x380;
        obj->unk78 &= ~1;
    }
    if (D_800A32AC[0] & 0x2000) {
        func_8005B144(obj);
    } else {
        func_8005B198(obj);
    }
}

extern s16 D_800A311C;
extern void func_8005B1CC(Unk8005B554 *obj);
extern void func_8005B210(Unk8005B554 *obj);
extern void func_8005B488(Unk8005B554 *obj);

void func_8005C38C(Unk8005B554 *obj) {
    u16 *e = (u16 *)D_800A353C[obj->unk66].p;
    s32 params[6];

    switch (obj->unk114.unk6) {
    case 0:
        if (e[10] < obj->unk70) {
            params[0] = 0x21;
            params[1] = 0x800;
            params[2] = -0x400;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            func_8004FB78(params);
            func_80056ADC((SVECTOR *)obj, 1);
            obj->unk114.unk6 = 1;
        }
        break;
    case 1:
        if (obj->unk70 < e[10]) {
            params[0] = 0x21;
            params[1] = 0x800;
            params[2] = 0x400;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            func_8004FB78(params);
            func_80056ADC((SVECTOR *)obj, 1);
            obj->unk114.unk6 = 0;
        }
        break;
    }
    func_8005B6AC(obj);
    if (obj->unk2C == 7) {
        return;
    }
    if (D_800A343C[0] & 0x10) {
        func_8005B34C(obj);
    } else if (D_800A32AC[0] & 1) {
        func_8005B4E8(obj);
    } else if (D_800A32AC[0] & 2) {
        func_8005B554(obj);
    } else if (D_800A32AC[0] & 0x1000) {
        func_8005B1CC(obj);
        D_800A311C = 0x80;
    } else if (D_800A32AC[0] & 0x4000) {
        func_8005B210(obj);
        D_800A311C = -0x40;
    } else if (!(D_800A32AC[0] & 8) && (D_800A32AC[0] & 4)) {
        func_8005B428(obj);
    } else if (!(D_800A32AC[0] & 4) && (D_800A32AC[0] & 8)) {
        func_8005B488(obj);
    } else {
        func_8005B250(obj);
    }
    if (D_800A32AC[0] & 0x8000) {
        func_8005B0F0(obj);
    } else if (D_800A32AC[0] & 0x2000) {
        func_8005B144(obj);
    } else {
        func_8005B198(obj);
    }
}

void func_8005C658(Unk8005B554 *obj) {
    if (D_800A32AC[0] & 0x8000) {
        func_8005B0F0(obj);
    } else if (D_800A32AC[0] & 0x2000) {
        func_8005B144(obj);
    } else {
        func_8005B198(obj);
    }
    obj->unk2E = func_800437C8(obj->unk2E, -500, 24);
    if (obj->unk2E <= 0) {
        obj->unk2C = 8;
    }
}

extern s16 func_80023E80(void *obj, s32 *a, s32 *b);

void func_8005C6F0(Unk8005B554 *obj) {
    s16 y = obj->unkC6;
    s16 h;
    s32 tmp;

    h = func_80023E80(obj, &tmp, &tmp);
    if (y == -1) {
        y = h;
    } else if (y < h) {
        y = h;
    }
    if (y >= obj->unk2) {
        func_80024DA8(obj->unk64, D_8007C570[obj->unkF4], 0, 200, 3);
        obj->unk2C = 0;
        obj->unk2E = 0;
        obj->unk2 = y;
        obj->unk4C = 0;
    } else {
        obj->unk2E = func_800437C8(obj->unk2E, -500, 24);
    }
    obj->unkC6 = -1;
}

typedef struct {
    u8 pad[0xFA];
    s16 unkFA;
    s16 unkFC;
    s16 unkFE;
} Unk8005C8D0;

extern void func_80036FAC(Unk8005B554 *obj, s16 i);
void func_8005C8D0(Unk8005C8D0 *p);

void func_8005C7C4(Unk8005B554 *obj) {
    int *info = D_800A353C[obj->unk66].p;

    obj->unk12 = obj->unk34;
    if (obj->unk32 != 0) {
        if (obj->unk70 >= ((u16 *)info)[10]) {
            func_80036FAC(obj, obj->unkFE);
            obj->unkF8[obj->unkFE]--;
            if (obj->unkF8[obj->unkFE] == 0) {
                func_8005C8D0((Unk8005C8D0 *)obj);
            }
            obj->unk32 = 0;
        }
    } else if (obj->unk6A + obj->unk70 >= info[0]) {
        obj->unk12 = obj->unk34;
        func_80024DA8(obj->unk64, D_8007C570[obj->unkF4], 0, 0, 0);
        obj->unk2C = 0;
    }
}

void func_80051778(s16, s16);

void func_8005C8D0(Unk8005C8D0 *p) {
    if (++p->unkFE >= 3) {
        p->unkFE = 0;
    }
    switch (p->unkFE) {
        case 1:
            if (p->unkFA == 0) {
                if (p->unkFC != 0) {
                    p->unkFE = 2;
                } else {
                    p->unkFE = 0;
                }
            }
            break;
        case 2:
            if (p->unkFC == 0) {
                p->unkFE = 0;
            }
            break;
    }
    func_80051778(p->unkFE, 0);
}

extern const s16 D_8007C550[];

void func_8005C978(Unk8005B554 *obj) {
    Unk8005B554_114 *p = &obj->unk114;

    if (obj->unk70 > 0x400) {
        if (obj->unk50 != 0) {
            func_80024DA8(obj->unk64, D_8007C570[obj->unkF4], 0, 0, 0);
            obj->unk2C = 0;
        } else {
            func_80024DA8(obj->unk64, D_8007C550[obj->unkF4], 0, 0, 0);
            obj->unk2C = 12;
        }
        obj->unk4C = 0;
        obj->unk78 &= ~1;
        p->unk2 = 20;
    }
    func_8005B198(obj);
}

void func_8005CA3C(Unk8005B554 *obj) {
}

void func_8005CA44(Unk8005B554 *obj) {
    if (D_800A2E84 != 0) {
        obj->unk70 = obj->unk6C;
        obj->unk2C = 11;
        obj->unk6A = 0;
        obj->unk114.unk0 = 60;
        D_801F7D50.unk0 = NULL;
    }
    obj->unk6C = obj->unk70;
    func_8005B198(obj);
}

typedef struct {
    u8 pad0[0x114];
    u8 unk114;
} Unk8005CA98;

extern s16 D_800A32CC;
extern s32 D_800A339C;
void func_80050738(s32 arg0);
void func_80052E18(s32 arg0);

void func_8005CA98(Unk8005CA98 *obj) {
    if (obj->unk114 != 0) {
        obj->unk114--;
    } else {
        D_800A32CC = -1;
        func_80050738(D_800A339C);
        func_80052E18(4);
        obj->unk114 = 0xFF;
    }
}

void func_8005CB00(Unk8005B554 *obj) {
    Unk8005B554_114 *p = &obj->unk114;

    if (D_800A343C[0] & 0x80) {
        func_8005B5C0(obj);
        return;
    }
    if (D_800A343C[0] & 0x10) {
        func_8005B34C(obj);
    } else if (D_800A32AC[0] & 1) {
        func_8005B4E8(obj);
    } else if (D_800A32AC[0] & 2) {
        func_8005B554(obj);
    } else if (D_800A32AC[0] & 0x1000) {
        func_80024DA8(obj->unk64, D_8007C570[obj->unkF4], 0, 24, 8);
        obj->unk2C = 0;
    } else if (D_800A32AC[0] & 0x4000) {
        func_80024DA8(obj->unk64, D_8007C570[obj->unkF4], 0, -24, 8);
        obj->unk2C = 0;
    } else if (!(D_800A32AC[0] & 8) && (D_800A32AC[0] & 4)) {
        func_8005B428(obj);
    } else if (!(D_800A32AC[0] & 4) && (D_800A32AC[0] & 8)) {
        func_8005B488(obj);
    } else if ((D_800A32AC[0] & 0x40) && p->unkC == 0) {
        func_80024DA8(obj->unk64, D_8007C570[obj->unkF4], 0, 0, 0);
        obj->unk2C = 0;
        obj->unkF0 = 0;
        func_8005B6AC(obj);
    }
    if (D_800A32AC[0] & 0x8000) {
        func_8005B0F0(obj);
        return;
    }
    if (D_800A32AC[0] & 0x2000) {
        func_8005B144(obj);
        return;
    }
    func_8005B198(obj);
}

void func_8005CD64(Unk8005B554 *obj) {
}

// NON_MATCHING: matches (score 0) once dh1.c is split: its anims initializer is identical to the one in func_80039858, and GCC emits one copy per file, so ours reads 0x8007A9E0 instead of D_8007B2A8, 1 line
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1", func_8005CD6C);
#else
extern s16 D_801C1ED4[];

void func_8005CD6C(Unk8005B554 *obj) {
    s16 anims[5] = { 0x1B, 0x18, 0x19, 0x1A, 0x1C };
    Unk8005B554_114 *st = &obj->unk114;
    s32 params[6];
    s16 id = 5;
    s16 sound = 0;
    s16 i;

    if (obj->unkBE == 0) {
        return;
    }
    D_800A2E84 = 0;
    obj->unk4C = 0;
    obj->unk50 = 0;
    obj->unk2C = 9;
    obj->unk78 |= 1;
    func_80024DA8(obj->unk64, 0x27, 0, 0x148, 0);
    if (D_801C1ED4[0] != 0) {
        obj->unkBE = 0;
    }
    if (obj->unkBE < 0) {
        obj->unkBE = 0;
    }
    if (obj->unk100 != 0) {
        D_801D2068.unk2E.unk0 = 7;
        obj->unk100 -= obj->unkBE;
        if (obj->unk100 > 0) {
            obj->unkBE = 0;
            return;
        }
        obj->unkBE += obj->unk100;
        obj->unk100 = 0;
    }
    obj->unkF2 -= obj->unkBE;
    if (obj->unkF2 < 0) {
        if (D_801D2068.unk2E.unk6 == 0) {
            func_80024DA8(obj->unk64, anims[(s16)func_8001E9DC(5)], 0, 0xA4, 1);
            obj->unk78 = 1;
            func_8005A22C((SVECTOR *)obj, 0);
            obj->unk2C = 10;
            obj->unkF2 = 0;
            D_801D2068.unk8[0] = 3;
            D_801D2068.unk8[1] = 3;
            D_801D2068.unk8[2] = 3;
            D_801D2068.unk8[3] = 3;
            D_801D2068.unk2E.unk6--;
            sound = -1;
            id = 0x29;
            obj->unk6C = obj->unk70;
        } else {
            D_801D2068.unk2E.unk6--;
            D_801D2068.unk2E.unkE = 5;
            obj->unkF2 = 12;
            for (i = 0; i < 4; i++) {
                D_801D2068.unk8[i] = 0;
            }
            st->unk3E = 150;
        }
    } else {
        if (D_801D2068.unk2E.unk6 == 0 && obj->unkF2 == 0) {
            params[0] = 0x23;
            params[1] = 0x3FFF;
            params[2] = 0;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 1;
            params[3] += D_801C1EF0.unk6;
            func_8004FB78(params);
        } else if (D_801D2068.unk2E.unk6 == 0 && obj->unkF2 == 1) {
            params[0] = 0x31;
            params[1] = 0x3FFF;
            params[2] = 0;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 1;
            params[3] += D_801C1EF0.unk6;
            func_8004FB78(params);
        } else if (st->unk4 != 0) {
            params[0] = 0x24;
            params[1] = 0x3FFF;
            params[2] = 0;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 1;
            params[3] += D_801C1EF0.unk6;
            func_8004FB78(params);
            st->unk4 = 0;
        } else {
            sound = -1;
            id = 5;
        }
        i = 0;
        while (obj->unkBE != 0) {
            if (D_801D2068.unk8[i] != 3) {
                D_801D2068.unk8[i]++;
                obj->unkBE--;
            } else {
                i++;
            }
        }
    }
    obj->unkBE = 0;
    if (sound != 0) {
        params[0] = id;
        params[1] = 0x3FFF;
        params[2] = 0;
        params[3] = (s16)func_8001E9DC(0xC0) + 0x3A0;
        params[4] = 0;
        params[5] = 0;
        func_8004FB78(params);
    }
}
#endif

s32 func_8005D170(Unk8005B554 *obj) {
    switch (obj->unk2C) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 12:
        return -1;
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
        return 0;
    }
    return 0;
}

extern s16 D_801C1ED8;
extern void func_80043308();
extern void func_8005ABA8();
extern void func_8005CA44();

void func_8005D1B4(void) {
    Unk8005B554 *obj = (Unk8005B554 *)D_800A317C->vals;
    s32 params[6];
    s16 sounds[7] = { 11, 11, 12, 13, 14, 12, 15 };
    s16 weapons[7] = { 0, 15, -1, 30, 30, -1, 30 };
    Unk8005B554_114 *st;
    s16 hit;
    VECTOR unused[3];

    func_8003E384((Unk80045164 *)obj);
    func_8006B350(0xF2000001);
    st = &obj->unk114;
    if (st->unk3E != 0) {
        st->unk3E--;
    }
    if (!(st->unk3E & 1)) {
        func_80031320((Unk80045164 *)obj);
    }
    if ((D_800A343C[0] & 0x20) && obj->unk2C != 7) {
        func_8005C8D0((Unk8005C8D0 *)obj);
    }
    if (D_800A343C[0] & 0x800) {
        func_8005CD64(obj);
    }
    switch (obj->unk2C) {
    case 0:
        func_8005C38C(obj);
        break;
    case 1:
        func_8005BD54(obj);
        break;
    case 2:
        func_8005BFCC(obj);
        break;
    case 3:
        func_8005CA3C(obj);
        break;
    case 4:
        func_8005C658(obj);
        break;
    case 5:
        func_8005C244(obj);
        break;
    case 6:
        func_8005C2E8(obj);
        break;
    case 7:
        func_8005C7C4(obj);
        break;
    case 9:
        func_8005C978(obj);
        break;
    case 10:
        func_8005CA44(obj);
        break;
    case 11:
        func_8005CA98((Unk8005CA98 *)obj);
        break;
    case 12:
    case 13:
        func_8005CB00(obj);
        break;
    }
    if (obj->unk2C != 0) {
        D_800A311C = 0;
    }
    hit = func_8005D170(obj);
    func_8005ABA8(obj);
    if (D_801C1ED6 != 0) {
        func_80043308(obj->unk94);
    }
    if (D_801C1ED8 != 0) {
        func_800433F4();
    }
    if (st->unk2 != 0) {
        st->unk2--;
    }
    if (hit != 0 && st->unk2 == 0) {
        func_8005CD6C(obj);
    } else {
        obj->unkBE = 0;
    }
    if ((s16)func_80024EF0((Anim *)obj->unk64) != 0) {
        D_800A2E84 = -1;
    }
    D_800A2FBC = 0x7FFFFFFF;
    D_800A3534 = NULL;
    if (st->unkC != 0) {
        if (--st->unkC == 0) {
            if (st->unkE != 0) {
                st->unkC = 15;
                st->unkE = 0;
                params[0] = sounds[obj->unkF4];
                params[1] = 0x3FFF;
                params[2] = 0;
                params[3] = 0x400;
                params[4] = 0;
                params[5] = 0;
                func_8004FB78(params);
            }
            if (st->unkC == 0 && st->unkE == 0 && weapons[obj->unkF4] != -1) {
                obj->unkF6 = weapons[obj->unkF4];
            }
        }
    }
    if (D_801C1EF0.unk8 != 0 && obj->unkF4 != D_801C1EF0.unk8) {
        func_80051778(D_801C1EF0.unk8, -1);
        obj->unkF6 = 999;
        obj->unkF4 = D_801C1EF0.unk8;
        if (D_801C1EF0.unk8 == 1) {
            D_801C1EF0.unk8 = 0;
        }
    }
    if (D_801C1EF0.unkA != 0) {
        obj->unkF8[0] = 50;
        obj->unkF8[1] = 50;
        obj->unkF8[2] = 50;
        D_801C1EF0.unkA = 0;
    }
}

extern s32 D_800A2EE0;
extern s32 D_800A3034;
extern s16 D_800A3174;
extern s16 D_800A3574;
extern s16 D_800A336C;
extern s16 D_801C1EF6;
extern s32 func_8004FB78(s32 *params);
extern s16 func_8003A430(void *);
extern void func_8005D1B4(void);

void func_8005D610(void) {
    Unk8005B554 *obj = (Unk8005B554 *)D_800A317C->vals;
    s32 params[6];

    D_800A2E84 = 0;
    D_800A2EE0 = 0;
    D_800A3034 = 0;
    obj->unk114.unk2 = 0;
    obj->unk2C = 0;
    obj->unk6A = 0;
    obj->unk4C = 0;
    obj->unk4E = 0;
    obj->unk50 = 0;
    func_80024DA8((Anim *)obj->unk64, D_8007C570[obj->unkF4], 0, 200, 3);
    obj->unkBE = 0;
    obj->unk30 = 0;
    obj->unk2E = 0;
    obj->unk114.unk4 = -1;
    obj->unk114.unk6 = 0;
    obj->unk114.unkA = 0;
    obj->unk114.unkC = 0;
    obj->unk114.unkE = 0;
    func_80031320((Unk80045164 *)obj);
    D_800A317C->func = func_8005D1B4;
    D_800A3174 = -1;
    obj->unkC6 = -1;
    D_800A3574 = obj->unk62;
    switch (D_800A307C) {
    case 0:
    case 3:
    case 8:
    case 13:
    case 18:
    case 22:
        params[0] = 0x35;
        params[1] = 0x3FFF;
        params[2] = 0;
        params[3] = 0x400;
        params[4] = 0;
        params[5] = 1;
        params[3] = D_801C1EF6 + 0x400;
        func_8004FB78(params);
        break;
    }
    D_800A336C = obj->unk62;
    func_8003A430(obj);
}

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u8 pad6[0x8E];
    s16 unk94;
    s16 unk96;
    s16 unk98;
    s16 pad9A[2];
    s16 unk9E;
} Unk8005D780;

s16 func_8005D780(Unk8005D780 *obj) {
    MATRIX unused;
    SVECTOR v[4];
    s32 tmp[2];
    s32 c;
    s32 s;
    s32 dx;
    s32 dz;
    s16 h0;
    s16 h1;
    s16 h2;
    s16 h3;
    s16 best;
    s16 d0;
    s16 d1;
    s16 d2;
    s16 d3;

    c = D_800854C0[(obj->unk9E + 0x400) & 0xFFF] * 100;
    s = D_800854C0[(obj->unk9E + 0x800) & 0xFFF] * 100;
    v[0].vy = v[1].vy = v[2].vy = v[3].vy = obj->y;
    dx = (c + s) >> 12;
    dz = (s - c) >> 12;
    v[0].vx = obj->unk94 - dx;
    v[0].vz = obj->unk98 - dz;
    v[2].vx = obj->unk94 + dx;
    v[2].vz = obj->unk98 + dz;
    dx = (c - s) >> 12;
    dz = (c + s) >> 12;
    v[1].vx = obj->unk94 - dx;
    v[1].vz = obj->unk98 - dz;
    v[3].vx = obj->unk94 + dx;
    v[3].vz = obj->unk98 + dz;
    h0 = func_80023E80(&v[0], tmp, tmp);
    h1 = func_80023E80(&v[1], tmp, tmp);
    h2 = func_80023E80(&v[2], tmp, tmp);
    h3 = func_80023E80(&v[3], tmp, tmp);
    d0 = obj->y - h0;
    d1 = obj->y - h1;
    d2 = obj->y - h2;
    d3 = obj->y - h3;
    best = h0;
    if (ABS(d0) > ABS(d1)) {
        best = h1;
        d0 = d1;
    }
    if (ABS(d0) > ABS(d2)) {
        best = h2;
        d0 = d2;
    }
    if (ABS(d0) > ABS(d3)) {
        best = h3;
    }
    return best;
}

extern char *strcpy(char *dst, const char *src);

void func_8005D9D4(s16 value, char *out) {
    char buf[20];
    s16 div = 10000;
    char *p = buf;
    s16 neg = 0;
    s16 i;
    s16 d;

    if (value < 0) {
        value = ABS(value);
        neg = -1;
    }
    for (i = 0; i < 5; i++) {
        d = value / div;
        *p++ = d + '0';
        value -= d * div;
        div /= 10;
    }
    *p = 0;
    for (i = 0; i < 4; i++) {
        if (buf[i] != '0') {
            break;
        }
        buf[i] = ' ';
    }
    if (neg) {
        *out = '-';
        strcpy(out + 1, buf);
    } else {
        strcpy(out, buf);
    }
}

typedef struct {
    s16 state;
    s16 timer;
    s16 node;
    s16 fade;
} Unk8005DB40;

extern char D_800A2B5C[];
extern u8 D_800A2A48[];
extern s16 D_800A2F2C;
extern s16 D_800A2F74;
extern s16 D_800A34AC;
extern void func_8005E478(SVECTOR *pos);

void func_8005DB40(void) {
    Unk8005DB40 *self = (Unk8005DB40 *)D_800A317C->vals;
    Unk8005B554 *obj = (Unk8005B554 *)D_801F7D44->vals;
    Unk8005B554_114 *sub = &obj->unk114;
    s32 params[6];
    s16 tmp;
    s16 w;
    s16 h;
    s16 t;
    s32 r;

    switch (self->state) {
    case 0:
        if (self->fade > 0) {
            self->fade -= 0x18;
            if (self->fade < 0) {
                self->fade = 0;
            }
            func_8005010C((s16)func_800296F8(0, D_800A350C->unk1784 * 4, self->fade), 0);
        }
        if (self->timer == 0x2B2) {
            func_80020380(0x12);
            func_8005010C(D_800A350C->unk1784 * 4, 0);
        }
        tmp = func_800296F8(0, 0xAF0, (0x1F - (self->timer & 0x1F)) << 7);
        func_800296F8(0, 0xA00, (0x1F - (self->timer & 0x1F)) << 7);
        w = func_800296F8(0x4000, 0x600, (self->timer / 30) << 7);
        h = func_800296F8(0x1E00, 0x280, (self->timer / 30) << 7);
        func_800544A8(0xA0, D_800A33C4 - 0x20, "BOMB TRIGGERED", 0x600, 0x280, D_800A2A3C, D_800A2A30);
        func_80054940(0xA0, D_800A33C4 >> 1, (char *)(self->timer / 30 + 1), w, h, D_800A2A30, D_800A2A48);
        t = self->timer;
        if (t != 0) {
            self->timer = t - 1;
            if (D_800A32CC != 0) {
                if (D_801D2068.unk2E.unk6 >= 0) {
                    self->state = 2;
                    self->timer = 150;
                } else {
                    self->timer = t;
                }
            }
            return;
        }
        D_800A3174 = 0;
        func_8004379C(self->node, (SVECTOR *)obj);
        obj->unk2 = func_80023E80(obj, (s32 *)&tmp, (s32 *)&tmp);
        obj->unk10 = 0;
        obj->unk12 = func_80028B04((Unk8002A35C *)obj, (Unk8002A35C *)&D_800A3194);
        obj->unk14 = 0;
        obj->unk4C = 0;
        obj->unk4E = 0;
        obj->unk50 = 0;
        sub->unk22 = 0x80;
        self->state = 1;
        self->timer = 30;
        D_800A32CC = -1;
        obj->unk2 += 0x400;
        func_8005E478((SVECTOR *)obj);
        obj->unk2 -= 0x400;
        return;
    case 1:
        D_800A2A1A = 0x14;
        func_80053864(0xA0, D_800A33C4 >> 1, "TOO LATE", 0x800, 0x400, D_800A2A3C, D_800A2A30);
        if (self->timer != 0) {
            if ((--self->timer & 7) == 0) {
                r = (s16)(func_8001E9DC(3) - 1);
                params[0] = (s16)func_8001E9DC(3) + 0x10;
                params[1] = 0x3FFF;
                params[2] = (s16)(r << 10);
                params[3] = 0x400;
                params[4] = 0;
                params[5] = 0;
                func_8004FB78(params);
            }
            return;
        }
        func_80021554();
        D_800A34C4 = -1;
        D_801D2068.unk2E.unk6--;
        if (D_801F7D50.unk0 != NULL) {
            obj = (Unk8005B554 *)D_801F7D50.unk0->vals;
            D_801D2068.unk2E.unk8 = obj->unkF4;
            D_801D2068.unk2E.unkA = obj->unkF6;
            D_801D2068.unk2E.unkC = obj->unkF2;
            D_801D2068.unk2E.unk0 = obj->unk100;
            D_801D2068.unk2E.unk10 = obj->unkF8[0];
            D_801D2068.unk2E.unk12 = obj->unkF8[1];
            D_801D2068.unk2E.unk14 = obj->unkF8[2];
        }
        func_80050738(D_800A339C);
        *(s32 *)((struct Task *)D_801F7D24)->vals = 0;
        func_80052E18(4);
        switch (D_800A307C) {
        case 3:
        case 8:
        case 13:
        case 18:
        case 22:
            D_800A2F2C = 0;
            D_800A2F74 = 0;
            D_800A307C++;
            break;
        default:
            D_800A2F2C -= D_800A34AC;
            D_800A2F74 -= D_800A2EE8;
            break;
        }
        break;
    case 2:
        func_80053864(0xA0, (D_800A33C4 >> 1) - 0x10, D_800A2B5C, 0x800, 0x400, D_800A2A38, D_800A2A30);
        func_80053864(0xA0, (D_800A33C4 >> 1) + 0x10, "COMPLETE", 0x800, 0x400, D_800A2A38, D_800A2A30);
        if (self->timer != 0) {
            self->timer--;
            return;
        }
        func_80021554();
        *(s32 *)((struct Task *)D_801F7D24)->vals = 0;
        D_800A307C++;
        func_80050738(D_800A339C);
        if (D_800A307C >= 0x18) {
            D_800A346C = 5;
            D_800A319C = -1;
            D_800A307C = 0x17;
            func_80052E18(5);
            return;
        }
        func_80052E18(4);
        break;
    }
}

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007B41C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007B42C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007B440);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007B450);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007B464);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2B5C);

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Unk8005E260_Data;

extern s16 D_800A329C;
void func_8005DB40();

void func_8005E260(s16 arg0, s16 seconds) {
    Unk8003BA6C_Task *task;
    Unk8005E260_Data *data;

    if (D_800A329C == 0) {
        task = func_80021264(func_8005DB40, 1, 8);
        if (task != NULL) {
            task->unk28 = 0;
            task->unk29 = 0x80;
            task->unk2A = 0xFF;
            data = (Unk8005E260_Data *)task->data;
            data->unk0 = 0;
            data->unk2 = seconds * 30 - 1;
            data->unk4 = arg0;
            data->unk6 = 0x1000;
            D_800A32CC = 0;
        }
    }
}

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad6;
    s16 unk8[12];
    s16 unk20;
    s16 unk22;
    s16 unk24;
} Unk8005E478_Data;

extern void func_80060A80(Unk8002A35C *, s16, s16);

void func_8005E300(void) {
    Unk8005E478_Data *d = (Unk8005E478_Data *)D_800A317C->vals;
    Unk8002A35C v;
    s16 i;
    s16 a = d->unk22;
    s16 r;
    s32 dx, dz;

    for (i = 0; i < 12; i++, a += 0x55) {
        if (d->unk8[i] == 0) {
            r = d->unk20; dx = D_800854C0[a & 0xFFF] * r; dz = D_800854C0[(u16)(a + 0x400) & 0xFFF] * r;
            v.x = (dx >> 12) + d->x;
            v.y = d->y + 0x200;
            v.z = (dz >> 12) + d->z;
            func_80060A80(&v, a, 0xC0);
            d->unk8[i] = 6;
        } else {
            d->unk8[i]--;
        }
    }
    if ((d->unk20 += 0xC0) > d->unk24) {
        d->unk20 = d->unk24 - 0x800;
        d->unk24 -= 0x400;
        if (d->unk24 < 0x800) {
            d->unk24 = 0x800;
        }
    }
}

extern SVECTOR D_800A3194;

void func_8005E478(SVECTOR *pos) {
    Unk8002A35C *from = (Unk8002A35C *)D_801F7D44->vals;
    Unk8003BA6C_Task *task;
    Unk8005E478_Data *data;
    s16 i;

    task = func_80021264(func_8005E300, 1, 0x304);
    if (task != NULL) {
        data = *(Unk8005E478_Data **)((u8 *)task + 0x1C);
        data->x = pos->vx;
        data->y = pos->vy;
        data->z = pos->vz;
        data->unk20 = 0;
        data->unk22 = -func_80028B04(from, (Unk8002A35C *)&D_800A3194) + 0x600;
        data->unk24 = 0x1400;
        for (i = 0; i < 12; i++) {
            /* ABS(i - 6) would fold -(i - 6) into 6 - i first and lose the abs */
            data->unk8[i] = ABS(i + -6);
        }
    }
}

typedef struct {
    u8 pad0[0x14];
    s16 unk14;
    u8 pad16[6];
    s16 unk1C;
    u8 pad1E[0x12];
} Unk8005E91C_Anim;

typedef struct {
    SVECTOR pos[6];
    SVECTOR unk30[6];
    SVECTOR rot[6];
    SVECTOR out[6];
    Unk8005E91C_Anim anim[6];
    s16 unk1E0[6];
    s16 state[6];
    s16 unk1F8[6];
    s16 unk204;
    s16 unk206;
    u8 pad208[2];
    s16 unk20A;
    s16 unk20C[6];
} Unk8005E91C;

extern int func_800296F8(s32 a, s32 b, s32 t);
extern s32 func_800437C8(s32 value, s32 target, s32 step);
extern s16 func_80024EF0(Anim *anim);
extern s16 func_8002501C(void *obj, void *model, s16 fade, s32 arg3, Anim *anim);
extern void AddPrims(void *ot, void *p0, void *p1);
extern u8 *D_800A2FAC;
extern s32 D_800A326C;

void func_8005E55C(void) {
    Unk8005E91C *obj = (Unk8005E91C *)D_800A317C->vals;
    SVECTOR offset = { 0, 0, -3200, 0 };
    SVECTOR zero = { 0, 0, 0, 0 };
    SVECTOR pos;
    s16 alive;
    s16 i;
    s16 fade;
    s16 t;
    s16 id;
    s16 z;
    u32 *ot;

    fade = 0;
    t = 0;
    alive = 0;
    i = 5;
    do {
        if (obj->state[i] != 5) {
            alive = -1;
            switch (obj->state[i]) {
            case 0:
                t = obj->unk1E0[i] += 0x48;
                fade = func_800296F8(0, 0xFE5, (s16)t);
                if (obj->unk1E0[i] > 0x1000) {
                    obj->state[i] = 2;
                    id = 0x26;
                    if (obj->unk20C[i] == 2) {
                        id = 0x1D;
                    } else if (obj->unk20C[i] == 0) {
                        id = 0x28;
                    }
                    func_80024DA8((Anim *)&obj->anim[i], id, 0, 0xF6, 8);
                }
                func_80024EF0((Anim *)&obj->anim[i]);
                break;
            case 2:
                t = 0x1000;
                fade = 0x1000;
                func_80024EF0((Anim *)&obj->anim[i]);
                break;
            case 3:
                obj->rot[i].vx = func_800437C8(obj->rot[i].vx, -0x400, 0x10);
                obj->rot[i].vy = func_80043814(obj->rot[i].vy, 0, 0x10);
                obj->rot[i].vz += 0x40;
                obj->unk1F8[i] += 0x20;
                t = 0x1000;
                obj->unk30[i].vy -= 6;
                if (obj->pos[i].vy < 0) {
                    obj->state[i] = 5;
                }
                fade = 0x1000;
                if (func_80024EF0((Anim *)&obj->anim[i]) != 0) {
                    obj->state[i] = 5;
                }
                break;
            case 4:
                t = obj->unk1E0[i] += 0x48;
                fade = func_800296F8(0x1000, 0, (s16)t - 0x1000);
                if ((s16)fade == 0) {
                    obj->state[i] = 5;
                }
                func_80024EF0((Anim *)&obj->anim[i]);
                break;
            }
            func_800241BC(&obj->out[i].vx, &obj->pos[i].vx, t, &pos.vx);
            z = func_8002501C(&pos, &obj->rot[i], fade, 0, (Anim *)&obj->anim[i]);
            if (D_800A326C > 8 && z > 7) {
                ot = D_800A32E4 + D_800A326C;
                if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                    AddPrims(ot, D_800A2FAC + 0x14, D_800A2FAC);
                }
            }
        }
    } while (i-- != 0);
    if (alive == 0) {
        func_80021554();
    }
}

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2B74);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2B7C);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2B80);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2B84);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2B88);

extern SVECTOR D_800A2B74;
extern void func_80043E14(SVECTOR *rot, SVECTOR *v, SVECTOR *base, SVECTOR *out);
extern int func_80024D64(int);

void func_8005E91C(Unk8005E91C *obj, s16 idx, s16 arg2) {
    SVECTOR v = D_800A2B74;

    obj->pos[idx].vx = idx * 600 - 2100;
    obj->pos[idx].vy = 0;
    obj->pos[idx].vz = obj->unk20A;
    obj->rot[idx].vx = 0;
    obj->rot[idx].vy = func_8001E9DC(0x1000);
    obj->rot[idx].vz = 0;
    obj->state[idx] = 0;
    obj->unk1E0[idx] = func_8001E9DC(0x800);
    obj->unk1F8[idx] = 0;
    func_80043E14(&obj->rot[idx], &v, &obj->pos[idx], &obj->out[idx]);
    func_80024D00((Obj80024D00 *)&obj->anim[idx]);
    func_80024B28((Obj80024D00 *)&obj->anim[idx], arg2);
    func_80024DA8(&obj->anim[idx], 7, func_80024D64(7), 0xF6, 8);
    obj->anim[idx].unk1C = 0;
    obj->anim[idx].unk14 = 0;
    obj->unk20C[idx] = arg2;
}

typedef struct {
    u8 pad0[0x204];
    s16 unk204;
    s16 unk206;
    u8 pad208[2];
    s16 unk20A;
} Unk8005EA78;

typedef struct {
    u8 pad[0x1C];
    Unk8005EA78 *data;
} Unk8005EA78_Task;

extern void func_8005E55C();
extern void func_8005E91C();

s32 func_8005EA78(s16 a, s16 b) {
    Unk8005EA78_Task *task;
    Unk8005EA78 *obj;
    s16 i;
    s16 n;

    task = (Unk8005EA78_Task *)func_80021264(func_8005E55C, 9, 0x218);
    i = 5;
    if (task != NULL) {
        obj = task->data;
        obj->unk20A = a;
        while (1) {
            func_8005E91C(obj, i, b);
            n = i--;
            if (n == 0) break;
        }
        obj->unk206 = 0;
        obj->unk204 = 0;
        return (s32)obj;
    }
    return 0;
}

typedef struct {
    u8 pad0[0xC0];
    u8 unkC0[6][0x30];
    s16 unk1E0[6];
    s16 state[6];
} Unk8005EB14_Item;

typedef struct {
    s32 pad0;
    Unk8005EB14_Item *items[3];
} Unk8005EB14;

extern int func_80024D64(int);

void func_8005EB14(void) {
    Unk8005EB14 *obj = (Unk8005EB14 *)D_800A317C->vals;
    Unk8005EB14_Item *item;
    s16 i;
    s16 j;

    i = 2;
    do {
        item = obj->items[i];
        j = 5;
        do {
            if (item->state[j] == 2) {
                item->state[j] = 4;
                func_80024DA8(item->unkC0[j], 7, func_80024D64(7), 0xF6, 8);
            }
        } while (j-- != 0);
    } while (i-- != 0);
}

void func_8005EBF4(s16 arg0) {
    s16 v = 600;
    s16 i = 2;
    Unk800A317CVals *vals = D_800A317C->vals;

    do {
        vals->vals[i] = func_8005EA78(v, arg0);
        v -= 600;
    } while (i--);
}

typedef struct {
    s16 unk0;
    s16 unk2;
} Unk8005EC74;

extern void func_80062F8C(s16 a, s16 b);
extern void func_800627B8(void);
extern u8 D_800A2A48[];
extern s16 D_800A2F54;
extern s16 D_800A346C;
extern s16 D_800A3114;
extern void func_80063E0C(void);

void func_8005EC74(void) {
    Unk8005EC74 *d = (Unk8005EC74 *)D_800A317C->vals;

    d->unk2 = func_800437C8(d->unk2, 0xC00, 0x40);
    func_80062F8C(d->unk0, d->unk2);
    d->unk0 += 8;
    func_800627B8();
    func_8004983C();
    func_800544F8(160, 34, D_801D2068.unk0[0], 0x600, 1200, D_800A2A48, D_800A2A30, 8);
    if (D_800A2F54 == 6) {
        if (D_800A346C == 1 || D_800A346C == 5) {
            func_80021698(8);
            D_800A3114 = 2;
            D_800A317C->func = func_80063E0C;
        } else {
            D_800A3114 = 0;
            D_800A2F54 = 7;
            func_80052E18(3);
        }
    }
}

void func_8005ED94(void) {
}

typedef struct {
    u8 c[4];
} Color4;

extern Color4 D_800A2B7C;
extern Color4 D_800A2B80;
extern Color4 D_800A2B84;
extern Color4 D_800A2B88;
extern char D_8007B41C[];
extern char D_800A2B8C[];

typedef struct {
    u8 pad0[0x22];
    s16 unk22;
    u8 pad24[6];
    s16 unk2A;
    s16 unk2C;
    u8 pad2E[0x18];
    s16 unk46;
    s16 unk48;
} Unk8005ED9C;

void func_8005ED9C(Unk8005ED9C *p) {
    Color4 top = D_800A2B7C;
    Color4 bottom = D_800A2B80;
    Color4 top2 = D_800A2B84;
    Color4 bottom2 = D_800A2B88;
    s16 w;
    s16 h;
    s32 n;

    n = p->unk46 / 100;
    if (n < 10) {
        D_800A2B8C[1] = n + '0';
        D_800A2B8C[4] = '\0';
    } else {
        D_800A2B8C[1] = p->unk46 / 1000 + '0';
        D_800A2B8C[2] = p->unk46 / 100 % 10 + '0';
        D_800A2B8C[4] = '0';
        D_800A2B8C[5] = '\0';
    }
    if (p->unk48 < 0x100) {
        p->unk48 += 20;
        if (p->unk48 >= 0x100) {
            top.c[0] = 0xFF;
            top.c[1] = 0xFF;
            top.c[2] = 0xFF;
            bottom.c[0] = 0xFF;
            bottom.c[1] = 0xFF;
            bottom.c[2] = 0xFF;
            p->unk48 = 0x100;
            func_80053864(160, 96, D_800A2B8C, 0xEA6, 600, top.c, bottom.c);
        }
    } else {
        p->unk48 = 0x100;
        func_80053864(160, 96, D_800A2B8C, 0xEA6, 600, top2.c, bottom2.c);
    }
    w = 0x75300 / p->unk48;
    h = 0x38400 / p->unk48;
    if (p->unk2C == 1) {
        func_80053864(160, 72, D_8007B41C, w, h, top.c, bottom.c);
        p->unk2A = 100 - p->unk22;
    }
}

char D_800A2B8C[8] = "X100";

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2B94);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2B98);

typedef struct {
    u8 pad0[0x48];
    s16 unk48;
    s16 pad4A;
    s16 unk4C;
} Unk8005F098;


void func_8005F098(Unk8005F098 *p) {
    Color4 top = D_800A2B7C;
    Color4 bottom = D_800A2B80;
    Color4 unused0 = D_800A2B84;
    Color4 unused1 = D_800A2B88;
    s16 w;
    s16 h;

    if (p->unk48 <= 0x300) {
        p->unk48 += 0x20;
        w = 0x75300 / p->unk48;
        h = 0x38400 / p->unk48;
        if (p->unk4C == 1) {
            func_80053864(160, 72, D_8007B41C, w, h, top.c, bottom.c);
        }
    }
}

typedef struct {
    u8 pad0[4];
    Unk8005E91C *subs[6];
    s16 unk1C;
    s16 unk1E;
    u8 pad20[2];
    s16 unk22;
    u8 pad24[0x10];
    s16 unk34;
    u8 pad36[0xA];
    s16 unk40;
    u8 pad42[2];
    s16 unk44;
} Unk8005F1F0;

void func_8005F1F0(Unk8005F1F0 *obj) {
    Unk8005E91C *sub;
    s32 params[6];
    s16 n;
    s16 idx;

    if (obj->unk1E < 0 && obj->unk22 != obj->unk44) {
        obj->unk1E = 1;
        n = obj->unk22 * 18 / 100;
        obj->unk1C = n;
        sub = obj->subs[n / 6];
        obj->unk34 = idx = n % 6;
        if (sub->state[idx] != 3) {
            params[0] = (s16)func_8001E9DC(3) + 41;
            params[1] = 0x2000;
            params[2] = ((s16)func_8001E9DC(5) << 10) - 0x800;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            func_8004FB78(params);
            params[0] = 0x11;
            params[1] = 0x17D0;
            params[2] = ((s16)func_8001E9DC(5) << 10) - 0x800;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            func_8004FB78(params);
            sub->state[idx] = 3;
            sub->unk1F8[idx] = 0x800;
            sub->unk30[idx].vx = func_8001E9DC(0x40) - 0x20;
            sub->unk30[idx].vz = func_8001E9DC(0x40) - 0x20;
            sub->unk30[idx].vy = 0xC0;
            func_80024DA8(&sub->anim[idx], 0x1C, 0, 0xF6, 8);
            sub->anim[idx].unk14 = 1;
            func_80060A80((Unk8002A35C *)&sub->pos[idx], 0, 0);
        }
        obj->unk40 = 0;
        obj->unk22++;
    }
}

typedef struct {
    u8 pad0[0x2A];
    s16 value;
    u8 pad2C[0x1C];
    s16 unk48;
    s16 size;
} Unk8005F438;

extern Color4 D_800A2B94;
extern Color4 D_800A2B98;
extern char D_800A2B9C[];
extern void func_800545BC(short x, short y, int value, int d, int a, u8 *b, u8 *c);

void func_8005F438(Unk8005F438 *p) {
    Color4 top = D_800A2B94;
    Color4 bottom = D_800A2B98;
    s32 params[6];
    s32 w;
    s32 h;

    if (p->size < 0x150) {
        p->size += 0x10;
        if (p->size >= 0x100) {
            top.c[0] = 0xFF;
            top.c[1] = 0xFF;
            top.c[2] = 0xFF;
            bottom.c[0] = 0xFF;
            bottom.c[1] = 0xFF;
            bottom.c[2] = 0xFF;
        }
        if (p->size == 0x100) {
            params[0] = 0x1B;
            params[1] = 0x3FFF;
            params[2] = 0;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            func_8004FB78(params);
        }
    } else {
        p->unk48 = 0x100;
    }
    w = 0x271000 / p->size;
    h = 0xAF000 / p->size;
    func_800545BC(0xA0, 0x8C, p->value, w, h, top.c, bottom.c);
    if (p->value == 100) {
        func_80053864(0x104, 0x8C, D_800A2B9C, w / 3, h / 2, top.c, bottom.c);
    } else {
        func_80053864(0xF0, 0x8C, D_800A2B9C, w / 3, h / 2, top.c, bottom.c);
    }
}

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2B9C);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2BA0);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2BA4);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2BA8);

typedef struct {
    u8 pad0[0x2A];
    s16 unk2A;
    u8 pad2C[0x1E];
    s16 unk4A;
} Unk8005F688;

extern Color4 D_800A2B94;
extern Color4 D_800A2B98;
extern void func_800545BC(short x, short y, int value, int d, int a, u8 *b, u8 *c);

void func_8005F688(Unk8005F688 *p) {
    Color4 top = D_800A2B94;
    Color4 bottom = D_800A2B98;

    if (p->unk4A >= 0x30) {
        p->unk4A -= 0x10;
        if (p->unk4A >= 0x30) {
            func_800545BC(160, 140, p->unk2A, 0x271000 / p->unk4A, 0xAF000 / p->unk4A, top.c, bottom.c);
        }
    }
}

typedef struct {
    u8 pad0[0x38];
    s32 value;
} Unk8005F790;

extern Color4 D_800A2B84;
extern Color4 D_800A2B88;
extern Color4 D_800A2BA0;
extern Color4 D_800A2BA4;
extern char D_800A2BA8[];

void func_8005F790(Unk8005F790 *p) {
    Color4 top1 = D_800A2BA0;
    Color4 bottom1 = D_800A2BA4;
    Color4 top2 = D_800A2B84;
    Color4 bottom2 = D_800A2B88;

    func_80053864(83, 198, D_800A2BA8, 0xC00, 1200, top1.c, bottom1.c);
    func_800545BC(237, 198, p->value, 0xC00, 1200, top2.c, bottom2.c);
}

typedef struct {
    u8 pad0[0x38];
    u32 unk38;
    u32 unk3C;
} Unk8005F880;

extern void func_80049820(u32);

void func_8005F880(Unk8005F880 *arg0) {
    if (arg0->unk38 != 0) {
        if (arg0->unk38 < arg0->unk3C) {
            func_80049820(arg0->unk38);
            arg0->unk38 = 0;
        } else {
            func_80049820(arg0->unk3C);
            arg0->unk38 -= arg0->unk3C;
        }
    }
}

typedef struct {
    u8 pad0[0x2A];
    s16 unk2A;
    u8 pad2C[0xC];
    u32 unk38;
    u32 unk3C;
    u8 pad40[6];
    s16 unk46;
} Unk8005F8F0;

void func_8005F8F0(Unk8005F8F0 *obj) {
    obj->unk38 = obj->unk2A * obj->unk46;
    obj->unk3C = obj->unk38 >> 6;
    if (obj->unk3C == 0) {
        obj->unk3C = 1;
    }
}

extern char D_8007B42C[];

void func_8005F92C(void) {
    if (D_800A30DC & 8) {
        func_80053864(160, 226, D_8007B42C, 0x320, 0x12C, D_800A2A3C, D_800A2A30);
    }
}

// NON_MATCHING: title switch layout, sine table address kept in a register (32 lines)
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1", func_8005F98C);
#else
typedef struct {
    s16 unk0;
    s16 unk2;
    u8 pad4[0x1A];
    u16 unk1E;
    u8 pad20[2];
    s16 unk22;
    u8 pad24[2];
    u16 unk26;
    s16 unk28;
    u8 pad2A[2];
    s16 unk2C;
    u8 pad2E[2];
    s16 unk30;
    u8 pad32[6];
    s32 unk38;
    u8 pad3C[6];
    s16 unk42;
    s16 unk44;
    u8 pad46[2];
    s16 unk48;
    s16 unk4A;
    s16 unk4C;
    u8 pad4E[2];
    s32 unk50;
} Unk8005F98C;

extern Color4 D_800A2BB0;
extern Color4 D_800A2BB4;
extern Color4 D_800A2BB8;
extern Color4 D_800A2B98;
extern char D_800A2BA8[];
extern s16 D_800A346C;
extern void func_8005F92C(void);

void func_8005F98C(void) {
    Unk8005F98C *self = (Unk8005F98C *)D_800A317C->vals;
    Color4 c0 = D_800A2BB0;
    Color4 c1 = D_800A2BB4;
    Color4 c2 = D_800A2BB8;
    Color4 c3 = D_800A2B80;
    Color4 c4 = D_800A2B94;
    Color4 c5 = D_800A2B98;
    s32 params[6];
    char *title;
    s16 s;
    s16 t;

    func_80062F8C(self->unk0, self->unk2);
    self->unk0 += 8;
    func_800627B8();
    func_8004983C();
    func_800544F8(0xA0, 0x22, D_801D2068.unk0[0], 0x600, 0x4B0, D_800A2A48, D_800A2A30, 8);
    if (D_800A2F54 == 6) {
        func_8005F92C();
        if (*D_800A343C & 0x800) {
            D_801D2068.unk0[1] = 0;
            D_801D2068.unk0[0] = self->unk50;
            func_8005EB14();
            D_800A317C->func = func_8005EC74;
        }
    }
    switch (self->unk42) {
    case 4:
        self->unk48 = 0x10;
        s = D_800854C0[((self->unk30 << 5) + 0x400) & 0xFFF];
        if (s < 0) {
            s = -s;
        }
        c4.c[0] = func_800296F8(0xC8, c4.c[0], s);
        c4.c[1] = func_800296F8(0, c4.c[1], s);
        c4.c[2] = func_800296F8(0, c4.c[2], s);
        s = D_800854C0[((self->unk30 << 5) + 0x800) & 0xFFF];
        if (s < 0) {
            s = -s;
        }
        c5.c[0] = func_800296F8(0xC8, c5.c[0], s);
        c5.c[1] = func_800296F8(0, c5.c[1], s);
        c5.c[2] = func_800296F8(0, c5.c[2], s);
        switch (D_800A346C) {
        case 5:
            title = "GAME COMPLETION";
            goto draw;
        case 0:
        case 4:
            title = "LEVEL COMPLETION";
        draw:
            func_80053864(0xA0, 0x44, title, 0x5DC, 0x3E8, c3.c, c2.c);
            func_80053864(0xA0, 0x78, D_800A2BA8, 0x1388, 0x960, c4.c, c5.c);
            break;
        default:
            func_80053864(0xA0, 0x78, "GAME OVER", 0x753, 0x7D0, c0.c, c1.c);
            break;
        }
        self->unk2 = func_800437C8(self->unk2, 0x400, 0x40);
        if (self->unk30-- < 0) {
            self->unk1E = 1;
            self->unk42 = 0;
            self->unk30 = 10;
            self->unk48 = 0x10;
        }
        break;
    case 0:
        func_8005ED9C((Unk8005ED9C *)self);
        self->unk2 = func_800437C8(self->unk2, 0x400, 0x40);
        if (self->unk30-- < 0) {
            self->unk42 = 5;
            self->unk30 = 14;
            self->unk4A = 0x30;
        }
        break;
    case 5:
        func_8005ED9C((Unk8005ED9C *)self);
        func_8005F438((Unk8005F438 *)self);
        self->unk2 = func_800437C8(self->unk2, 0x400, 0x40);
        if (self->unk30-- < 0) {
            self->unk1E = 1;
            self->unk42 = 1;
        }
        break;
    case 1:
        self->unk1E--;
        self->unk2 = func_800437C8(self->unk2, 0x400, 0x40);
        func_8005F1F0((Unk8005F1F0 *)self);
        func_8005ED9C((Unk8005ED9C *)self);
        func_8005F438((Unk8005F438 *)self);
        func_8005F8F0((Unk8005F8F0 *)self);
        func_8005F790((Unk8005F790 *)self);
        if (self->unk22 == self->unk44) {
            self->unk42 = 2;
            self->unk30 = 10;
        }
        break;
    case 2:
        func_8005ED9C((Unk8005ED9C *)self);
        func_8005F438((Unk8005F438 *)self);
        func_8005F790((Unk8005F790 *)self);
        self->unk2 = func_800437C8(self->unk2, 0x400, 0x40);
        if (self->unk30-- < 0) {
            func_8005EB14();
            t = self->unk2C;
            self->unk1E = 1;
            self->unk42 = 3;
            self->unk30 = 10;
            self->unk22 = 0;
            self->unk4C = self->unk2C;
            switch (t) {
            case 0:
                func_8005EBF4(2);
                self->unk2C = 1;
                self->unk44 = self->unk26;
                break;
            case 1:
                if (self->unk28 != 0) {
                    func_8005EBF4(0);
                    self->unk2C = 2;
                    self->unk44 = self->unk28;
                    break;
                }
            case 2:
                self->unk2C = 3;
                break;
            }
        }
        break;
    case 3:
        func_8005F098((Unk8005F098 *)self);
        func_8005F688((Unk8005F688 *)self);
        if (self->unk2C == 3) {
            self->unk2 = func_800437C8(self->unk2, 0xC00, 0x40);
        }
        if (self->unk38 != 0) {
            params[0] = 0x1F;
            params[1] = 0x1000;
            params[2] = 0;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            func_8004FB78(params);
            func_8005F880((Unk8005F880 *)self);
            func_8005F790((Unk8005F790 *)self);
            return;
        }
        if (self->unk30-- < 0) {
            if (self->unk2C != 3) {
                params[0] = 7;
                params[1] = 0x3FFF;
                params[2] = 0;
                params[3] = 0x400;
                params[4] = 0;
                params[5] = 0;
                func_8004FB78(params);
                self->unk42 = 0;
                self->unk30 = 10;
                self->unk48 = 0x10;
                return;
            }
            D_800A317C->func = func_8005EC74;
        }
        break;
    }
}
#endif

#ifndef NON_MATCHING
INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", jtbl_8007B474);
#endif

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007B48C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007B49C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007B4AC);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007B4C0);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2BB0);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2BB4);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2BB8);

extern void SetTile(TILE *p);
extern void SetSemiTrans(void *p, s32 abe);
extern u16 GetTPage(s32 tp, s32 abr, s32 x, s32 y);
extern void SetDrawMode(DR_MODE *p, s32 dfe, s32 dtd, s32 tpage, RECT *tw);

void func_80060064(u8 shade) {
    TILE *tile = D_800A3374;
    DR_MODE *mode;
    u32 *ot;

    tile->x0 = 0;
    tile->y0 = 0;
    tile->w = 0x1FF;
    tile->h = 0xFF;
    SetTile(tile);
    tile->r0 = shade;
    tile->g0 = shade;
    tile->b0 = shade;
    SetSemiTrans(tile, 1);
    ot = D_800A32E4 + 1;
    if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
        AddPrim(ot, tile++);
    }
    mode = (DR_MODE *)tile;
    SetDrawMode(mode, 1, 1, GetTPage(0, 2, 0, 0), NULL);
    ot = D_800A32E4 + 1;
    if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
        AddPrim(ot, mode++);
    }
    D_800A3374 = mode;
}

typedef struct {
    u8 pad0[0x32];
    s16 unk32;
} Unk80060168;

void func_80060168(void) {
    Unk80060168 *obj = (Unk80060168 *)D_800A317C->vals;

    func_80060064(obj->unk32);
    obj->unk32 -= 0x20;
    if (obj->unk32 < 0) {
        func_80021554();
    }
}

typedef struct {
    u8 pad0[0x32];
    s16 unk32;
} Unk80060200;

void func_80060168(void);

void func_800601C4(void) {
    ((Unk80060200 *)D_800A317C->vals)->unk32 = 0xFF;
    D_800A317C->func = func_80060168;
    func_80060168();
}

extern s16 D_800A3334;

void func_80060200(void) {
    Unk80060200 *data = (Unk80060200 *)D_800A317C->vals;
    TILE *tile = D_800A3374;
    s16 w, h;
    u32 *ot;

    data->unk32 += 0x100;
    w = func_800296F8(0, D_800A3334 / 2, data->unk32);
    h = func_800296F8(0, D_800A33C4 / 2, data->unk32);
    tile->w = w * 2;
    tile->h = h * 2;
    tile->x0 = D_800A3334 / 2 - w;
    tile->y0 = D_800A33C4 / 2 - h;
    SetTile(tile);
    tile->r0 = 0;
    tile->g0 = 0;
    tile->b0 = 0;
    ot = D_800A32E4 + 1;
    if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
        AddPrim(ot, tile++);
    }
    D_800A3374 = tile;
    if (data->unk32 > 0x1068) {
        D_800A3114 = 2;
    }
}

void func_80060348(void) {
    ((Unk80060200 *)D_800A317C->vals)->unk32 = 0;
    D_800A317C->func = func_80060200;
}

typedef struct {
    s16 unk0;
    s16 unk2;
    u8 pad4[0x18];
    s16 unk1C;
    u8 pad1E[4];
    s16 unk22;
    u8 pad24[2];
    s16 unk26;
    s16 unk28;
    s16 unk2A;
    s16 unk2C;
    s16 unk2E;
    s16 unk30;
    u8 pad32[2];
    s16 unk34;
    u8 pad36[2];
    s32 unk38;
    u8 pad3C[4];
    s16 unk40;
    s16 unk42;
    s16 unk44;
    s16 unk46;
    u8 pad48[8];
    s32 unk50;
} Unk80060370;

extern void func_80063DEC(void);
extern void func_8005F98C(void);

void func_80060370(void) {
    Unk80060370 *obj = (Unk80060370 *)D_800A317C->vals;

    D_800A2FEC = 0;
    func_80021264(func_8003E85C, 1, 0x2C);
    D_800A30EC = -1;
    D_800A305C[0] = 0;
    D_800A305C[1] = 0;
    func_80063DEC();
    obj->unk2 = 8000;
    obj->unk0 = 0;
    if (D_800A346C == 2) {
        func_80021264(func_80063D8C, 3, 0xE);
        D_800A3114 = 2;
        D_800A317C->func = func_800619C8;
        return;
    }
    obj->unk1C = 0;
    obj->unk30 = 50;
    if (D_800A34AC != 0) {
        obj->unk26 = 100 - (D_800A2EE8 * 100) / D_800A34AC;
    } else {
        obj->unk26 = 100;
    }
    obj->unk28 = 0;
    obj->unk40 = -1;
    obj->unk38 = 0;
    obj->unk46 = ((s16)D_8007C268[D_800A307C].unk0 + 1) * 100;
    obj->unk50 = D_801D2068.unk0[0] + D_801D2068.unk0[1];
    obj->unk50 += (100 - obj->unk26) * obj->unk46;
    obj->unk22 = 0;
    obj->unk2C = 1;
    obj->unk2E = 1;
    obj->unk2A = -1;
    obj->unk34 = -1;
    obj->unk44 = obj->unk26;
    obj->unk42 = 4;
    func_8005EBF4(2);
    D_800A317C->func = func_8005F98C;
    func_8005F98C();
}

// NON_MATCHING: registers and scheduling (28 lines): the original keeps the depth in $a0 for the range checks and a copy in $s7 for the size divide, and stores uv2 before setcode
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1", func_8006057C);
#else
typedef struct {
    SVECTOR pos;
    s16 dist[16];
    s16 angle[16];
    s16 speed[16];
    s16 pad68[16];
    s16 size[16];
    s16 grow[16];
    s16 rot[16];
    s16 spin[16];
    s16 time;
    s16 pad10A;
    s16 unk10C;
    u8 pad10E[0xA];
    s16 vx;
    s16 pad11A;
    s16 vz;
} Obj8006057C;

void func_8006057C(void) {
    Unk8004A7E8_Prim *prim = D_800A3374;
    Obj8006057C *obj = (Obj8006057C *)D_800A317C->vals;
    s32 end = D_800AA8EC[D_800A333C].end;
    Unk8004A7E8_Prim *p;
    u8 *tex;
    u32 *ot;
    s16 sxy[2];
    s32 otz;
    s32 shade;
    s16 size;
    s16 a;
    s32 s;
    s32 c;
    s32 x;
    s32 y;
    s16 i;

    obj->unk10C += 0x20;
    SetRotMatrix(&D_801C0B64);
    end -= 0x320;
    SetTransMatrix(&D_801C0B64);
    otz = RotTransPers(&obj->pos, (s32 *)sxy, &D_800A2EFC, &D_800A3394) >> 1;
    D_800A326C = otz;
    if (sxy[0] >= -100 && sxy[0] <= 420) {
        obj->time += 0x20;
        if (obj->time > 0x280) {
            func_80021554();
            return;
        }
        if (D_800A326C > 0x40 && D_800A326C < 0x9FF && !(D_800A3394 & 0xFFFFE000)) {
            D_800A326C -= 0x40;
            shade = 0x80;
            if (obj->time > 0x180) {
                shade = (u32)(0x280 - obj->time) >> 1;
            }
            i = 15;
            p = prim;
            do {
                size = (obj->size[i] * D_800A33B4) / (s16)otz;
                x = (D_800854C0[obj->angle[i] & 0xFFF] * obj->dist[i] * 4) >> 16;
                y = (D_800854C0[(obj->angle[i] + 0x400) & 0xFFF] * obj->dist[i] * 4) >> 16;
                x = (x * D_800A33B4) / D_800A326C;
                y = (y * D_800A33B4) / D_800A326C;
                p->x0 = x + sxy[0];
                p->y0 = y + sxy[1];
                a = obj->rot[i];
                s = (D_800854C0[a & 0xFFF] * size) >> 12;
                c = (D_800854C0[(a + 0x400) & 0xFFF] * size) >> 12;
                obj->rot[i] = a + obj->spin[i];
                if ((s32)prim < end) {
                    p->x1 = s + p->x0;
                    p->y1 = c + p->y0;
                    p->x2 = p->x0 - s;
                    p->y2 = p->y0 - c;
                    p->x3 = c + p->x0;
                    p->y3 = p->y0 - s;
                    p->x0 = p->x0 - c;
                    p->y0 = s + p->y0;
                    tex = D_800A3154;
                    p->uvc0 = *(u32 *)(tex + 0xCE4);
                    p->uvt1 = *(u32 *)(tex + 0xCF8);
                    p->uv2 = *(u16 *)(tex + 0xCEC);
                    setcode(p, 0x2C);
                    setlen(p, 9);
                    p->r0 = shade;
                    p->g0 = shade;
                    p->b0 = shade;
                    p->uv3 = *(u16 *)(tex + 0xCF0);
                    setSemiTrans(p, 1);
                    ot = D_800A32E4 + D_800A326C;
                    if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                        AddPrim(ot, p++);
                        prim++;
                    }
                }
                obj->dist[i] += obj->speed[i] * 3;
                obj->size[i] += obj->grow[i] * 3;
                if (obj->speed[i] != 0 && obj->time > 0x180) {
                    obj->speed[i]--;
                }
            } while (i--);
            D_800A3374 = prim;
            obj->pos.vx += obj->vx;
            obj->pos.vz += obj->vz;
        }
    }
}
#endif

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad6;
    s16 size[16];
    s16 rotA[16];
    s16 life[16];
    s16 velX[16];
    s16 velY[16];
    s16 velZ[16];
    s16 rotB[16];
    s16 spin[16];
    s16 unk108;
    s16 pad10A;
    s16 unk10C;
    s16 pad10E[5];
    s16 dx;
    s16 pad11A;
    s16 dz;
    s16 pad11E;
} Unk80060A80_Data;

extern void func_8006057C();

void func_80060A80(Unk8002A35C *pos, s16 angle, s16 speed) {
    struct Task *t;
    Unk80060A80_Data *d;
    s16 i;

    if (D_800A2F0C == 11) {
        t = func_80021358(func_8006057C, 3, 0x120);
    } else {
        t = func_80021454(D_800A317C, func_8006057C, 3, 0x120);
    }
    if (t != NULL) {
        d = (Unk80060A80_Data *)t->vals;
        d->unk108 = 0;
        d->unk10C = 0x140;
        d->dx = (D_800854C0[angle & 0xFFF] * speed) >> 12;
        d->dz = (D_800854C0[(u16)(angle + 0x400) & 0xFFF] * speed) >> 12;
        d->x = pos->x;
        d->y = pos->y;
        d->z = pos->z;
        i = 15;
        do {
            d->size[i] = func_8001E9DC(0x10) + 0x10;
            d->rotA[i] = func_8001E9DC(0x1000);
            d->rotB[i] = func_8001E9DC(0x1000);
            d->spin[i] = func_8001E9DC(0x40) - 0x20;
            d->life[i] = func_8001E9DC(4) + 6;
            d->velX[i] = func_8001E9DC(0x40) - 0x20;
            d->velY[i] = func_8001E9DC(0x30) + 0x20;
            d->velZ[i] = func_8001E9DC(2) + 1;
        } while (i--);
    }
}

typedef struct {
    s16 next;
    u32 score;
    char name[12];
} Unk80060C3C_Entry;

typedef struct {
    Unk80060C3C_Entry e[10];
    s16 free;
    s16 head;
    s16 last;
} Unk80060C3C_Table;

s16 func_80060C3C(Unk80060C3C_Table *t, u32 score, char *name) {
    Unk80060C3C_Entry *e;
    s16 ret = 0;
    s16 prev = -1;
    s16 n = 9;
    s16 cur = t->head;
    s16 i;

    do {
        e = &t->e[cur];
        if (e->score < score) {
            if (name == NULL) {
                return -1;
            }
            strcpy(t->e[t->free].name, name);
            t->e[t->free].score = score;
            t->last = t->free;
            if (prev == -1) {
                t->head = t->free;
                t->e[t->free].next = cur;
            } else {
                t->e[prev].next = t->free;
                t->e[t->free].next = cur;
            }
            ret = -1;
            break;
        }
        prev = cur;
        cur = e->next;
    } while (n--);
    cur = t->head;
    for (i = 0; i < 9; i++) {
        cur = t->e[cur].next;
    }
    t->free = cur;
    return ret;
}

// NON_MATCHING: spill slots of the locals, registers and scheduling, about 125 lines
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1", func_80060DCC);
#else
extern s32 D_800A30DC;
extern s16 D_800854C0[];
extern u8 D_800A2A30[];
extern void func_800547B0(short x, short y, int value, int d, int a, int b, int c);
extern void func_800546EC(short x, short y, unsigned int value, int d, int a, int b, int c, short len);
extern void func_80053864(s32 x, s32 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);

void func_80060DCC(Unk80060C3C_Table *t, s16 time) {
    u8 top[3];
    u8 bottom[3];
    s16 n;
    s16 i;
    s16 y0;
    s16 rank;
    s32 h;
    s32 sy;
    s32 sy2;
    Unk80060C3C_Entry *e;
    s16 cur;
    s16 a, b;
    s16 y;

    i = 0;
    rank = 1;
    y0 = func_800296F8(0x38, 0x10E, time);
    h = (s16)func_800296F8(0x400, 0x1FA0, time);
    cur = t->head;
    n = 0;
    sy = h >> 1;
    sy2 = sy;
    do {
        a = i * 17 + D_800A30DC;
        b = (i + 1) * 17 + D_800A30DC;
        top[0] = ((D_800854C0[(a * 16) & 0xFF0] * 127) >> 12) + 127;
        top[1] = ((D_800854C0[(a * 19) & 0xFFF] * 127) >> 12) + 127;
        top[2] = ((D_800854C0[(a * 6) & 0xFFE] * 127) >> 12) + 127;
        bottom[0] = ((D_800854C0[(b * 16) & 0xFF0] * 127) >> 12) + 127;
        bottom[1] = ((D_800854C0[(b * 19) & 0xFFF] * 127) >> 12) + 127;
        bottom[2] = ((D_800854C0[(b * 6) & 0xFFE] * 127) >> 12) + 127;
        y = y0 + ((h * i << 6) >> 12);
        func_800547B0(0x23, y + 8, rank, 0x753, sy, (int)top, (int)bottom);
        e = &t->e[cur];
        func_800546EC(0x5C, y + 8, e->score, 0x3F7, sy, (int)top, (int)bottom, 8);
        rank++;
        if (cur == t->last && (D_800A30DC & 8)) {
            func_80053864(0xDA, y + 10, e->name, 0x800, sy, D_800A2A30, D_800A2A30);
        } else {
            func_80053864(0xDA, y + 10, t->e[cur].name, 0x800, sy2, top, bottom);
        }
        i++;
        cur = t->e[cur].next;
    } while (++n < 10);
}
#endif

// NON_MATCHING: the unk0 + 1 is scheduled after the abs operand instead of right after the unk2 store, 2 lines
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1", func_80061174);
#else
typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    u8 pad8[2];
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
} Unk80061174;

extern RECT D_800A2BBC;
extern char D_8007B48C[];
extern u8 D_800A2A54[];
extern s16 D_800A319C;
extern s16 D_800A30E4;
extern void func_80052E18(s32);
extern void func_80061988();
extern void func_80060DCC(Unk80060C3C_Table *t, s16 time);
extern void func_80062F8C(s16, s16);
extern void func_800627B8(void);
extern void func_8005F92C(void);
extern void func_80050738(s32);

void func_80061174(void) {
    Unk80061174 *d = (Unk80061174 *)D_800A317C->vals;
    RECT unused = D_800A2BBC;
    u8 *p = D_800A350C->players[D_800A350C->unk1780].unk20;
    s16 y;
    s32 dy;
    s16 x;

    if (d->unk12-- < 0 && d->unk10 != 0) {
        func_80061988();
        d->unk12 = 2;
        d->unk10--;
    }
    func_80053864(0xA0, 0x22, D_8007B48C, 0x753, 0x578, D_800A2A54, D_800A2A3C);
    func_80060DCC(p, d->unk4);
    d->unk4 = func_800437C8(d->unk4, 0, 0x40);
    func_80062F8C(d->unk0, d->unk2);
    y = d->unk2;
    d->unk2 = y + d->unkC;
    dy = (y - d->unk2) >> 1;
    x = d->unk0 + 1;
    d->unk0 = x + ABS(dy);
    if (d->unk2 < 0xC8) {
        d->unk2 = 0xC8;
    }
    if (d->unk2 > d->unk6 && d->unkC >= -0x3F) {
        d->unkC--;
    }
    y = d->unk6;
    if (d->unk2 < y && d->unkC < 0x40) {
        d->unkC++;
    }
    if (d->unkC == 0 && d->unkE == 0) {
        d->unkE = -1;
        d->unk6 = d->unk2;
    }
    if (d->unkA-- < 0) {
        d->unkA = func_8001E9DC(60) + 30;
        d->unk6 = func_8001E9DC(3048) + 200;
        d->unkE = 0;
    }
    func_800627B8();
    func_8005F92C();
    if (D_800A3114 != 0 && ((D_800A343C[0] & 0x800) || d->unk14-- < 0)) {
        D_800A3114 = 0;
        D_800A2F54 = 6;
        if (D_800A329C != 0) {
            if (D_800A343C[0] & 0x800) {
                D_800A350C->unk178E = 0;
            }
            if (D_800A350C->unk178E != 0) {
                func_80052E18(9);
            } else {
                func_80052E18(7);
            }
        } else if (D_800A319C != 0 && D_800A350C->players[D_800A350C->unk1780].unkC == 100
                   && D_800A350C->players[D_800A350C->unk1780].unk16 == D_800A350C->players[D_800A350C->unk1780].unkC) {
            func_80052E18(11);
        } else {
            func_80052E18(7);
        }
        func_80050738(D_800A339C);
        D_800A30E4 = -1;
    }
}
#endif

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2BBC);

typedef struct {
    SVECTOR rot;
    u8 pad8[0x16C];
} Unk80061844_Model;

typedef struct {
    Unk8002A35C pos;
    u8 pad6[0x26];
    Unk80061844_Model model;
    Anim anim;
    u8 pad1C0[0x10];
    SVECTOR vel;
    SVECTOR unk1D8;
    SVECTOR v1E0;
    SVECTOR v1E8;
    u8 pad1F0[0xC];
    struct Task *unk1FC;
    s32 unk200;
} Unk80061844;

void func_80061524(Unk80061844 *obj, s32 unused) {
    obj->v1E8.vx = 0;
    obj->v1E8.vy = 0;
    obj->v1E8.vz = 0x20;
    obj->vel.vx = 0;
    obj->vel.vy = 0;
    obj->vel.vz = 0;
}

void func_80061544(Unk80061844 *obj) {
    s16 id = func_8001E9DC(0x2E);

    func_80024EA0(&obj->anim, id, 0, 0xF6, 0x10);
    func_80061524(obj, 0);
    obj->vel.vx = 0;
    obj->vel.vz = 0;
}

extern SVECTOR D_800A2F04;
extern SVECTOR D_800A34B4;
extern SVECTOR D_800A3544;
extern s16 D_800A324C;

void func_800615A0(Unk80061844 *obj) {
    D_800A34B4.vx = 0;
    D_800A34B4.vz = 0;
    D_800A34B4.vy = func_8001E9DC(0x1000);
    D_800A3544.vx = 0;
    D_800A3544.vz = 0xAF0;
    D_800A3544.vy = 0;
    func_80043E14(&D_800A34B4, &D_800A3544, &D_800A2F04, (SVECTOR *)obj);
    obj->model.rot.vx = 0;
    obj->model.rot.vz = 0;
    obj->model.rot.vy = D_800A34B4.vy + 0x800;
    obj->unk1FC = 0;
    func_80024D00((Obj80024D00 *)&obj->anim);
    func_80024DA8(&obj->anim, 0, 0, 0xF6, 0x10);
    func_80024DA8(&obj->anim, 0, 0, 0xF6, 0x10);
    func_80024B28((Obj80024D00 *)&obj->anim, (s16)func_8001E9DC(D_800A324C));
    func_80061544(obj);
}

void func_800616AC(Unk80061844 *obj) {
    VECTOR tmp;
    s16 saved;
    Unk80061844 *src;

    obj->model.rot.vx += obj->vel.vx;
    obj->model.rot.vy += obj->vel.vy;
    obj->model.rot.vz += obj->vel.vz;
    saved = obj->v1E8.vz;
    if (saved > 0) {
        if (obj->anim.unk16 == 0) {
            obj->v1E8.vz = func_80031C58(&obj->anim);
        }
        func_80043E14(&obj->model.rot, &obj->v1E8, (SVECTOR *)obj, (SVECTOR *)obj);
    } else {
        func_80023C7C(&obj->model.rot, &D_801FB868);
        ApplyMatrix(&D_801FB868, &obj->v1E8, &tmp);
        obj->pos.x += tmp.vx * 3;
        obj->pos.y += tmp.vy * 3;
        obj->pos.z += tmp.vz * 3;
    }
    obj->v1E8.vz = saved;
    if (obj->unk1FC != NULL) {
        if (obj->unk200 == obj->unk1FC->id) {
            src = (Unk80061844 *)obj->unk1FC->vals;
            obj->pos.x = src->pos.x;
            obj->pos.y = src->pos.y;
            obj->pos.z = src->pos.z;
            obj->model.rot.vx = src->model.rot.vx;
            obj->model.rot.vy = src->model.rot.vy;
            obj->model.rot.vz = src->model.rot.vz;
            func_80043E14(&obj->model.rot, &obj->v1E0, (SVECTOR *)obj, (SVECTOR *)obj);
        } else {
            obj->unk1FC = NULL;
            obj->unk200 = -1;
        }
    }
}

extern SVECTOR D_800A2F04;
extern u8 *D_800A2FAC;
extern s16 func_8002501C(void *obj, void *model, s16 fade, s32 arg3, Anim *anim);
extern void AddPrims(void *ot, void *p0, void *p1);
extern void func_80061544(Unk80061844 *obj);
extern void func_800615A0(Unk80061844 *obj);
extern void func_800616AC(Unk80061844 *obj);

void func_80061844(void) {
    Unk80061844 *obj = (Unk80061844 *)D_800A317C->vals;
    s16 fade = 0xFFF;
    s16 dist = func_8002A35C(&obj->pos, (Unk8002A35C *)&D_800A2F04);
    s16 n;
    u32 *ot;

    if (dist > 0x9F0) {
        fade = 0x1000 - (dist - 0x9F0) * 16;
        if (fade < 0) {
            fade = 0;
        }
    }
    n = func_8002501C(obj, &obj->model, fade, 0, &obj->anim);
    if (D_800A326C > 8 && n >= 8) {
        ot = D_800A32E4 + D_800A326C;
        if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
            AddPrims(ot, D_800A2FAC + 0x14, D_800A2FAC);
        }
    }
    func_800616AC(obj);
    if (func_80024EF0(&obj->anim) != 0) {
        func_80061544(obj);
    }
    if (dist > 0xAF1) {
        func_800615A0(obj);
    }
}

void func_80061988(void) {
    Unk8003BA6C_Task *task;

    task = func_80021264(func_80061844, 3, 0x298);
    if (task != NULL) {
        func_800615A0((Unk80061844 *)task->data);
    }
}

typedef struct {
    s16 pad0[2];
    s16 unk4;
    s16 unk6;
    s16 pad8;
    s16 unkA;
    s16 unkC;
    s16 padE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
} Unk800619C8;

void func_80061174(void);

void func_800619C8(void) {
    Unk800619C8 *d = (Unk800619C8 *)D_800A317C->vals;

    d->unk4 = 0x1000;
    d->unkA = 30;
    d->unk6 = 1488;
    d->unkC = 0;
    d->unk14 = 300;
    d->unk10 = 20;
    d->unk12 = 30;
    func_80061174();
    D_800A317C->func = func_80061174;
}

int func_80061A30(short i) {
    return *D_800A353C[i].p - 1;
}

extern s16 D_800A3554;
extern s16 D_800A3558;

s16 func_80061A58(SVECTOR *pos) {
    s16 dx = pos->vx - D_800A3554;
    s16 dz = pos->vz - D_800A3558;
    s16 dist = SquareRoot0(dx * dx + dz * dz);

    if (dist > 3000) {
        dist = 3000;
    }
    return 0x1000 - dist;
}

typedef struct {
    u8 pad0[0x292];
    u8 unk292[1];
} Unk80061AF0_Owner;

typedef struct {
    Anim anim;
    u8 pad20[0x10];
    SVECTOR pos;
    SVECTOR rot;
    s16 unk40;
    s16 unk42;
    s16 unk44;
    s16 pad46[2];
    s16 unk4A;
} Unk80061AF0;

extern struct Task *volatile D_801F7D74;
extern s16 D_800A3344;
extern void func_800620A8(SVECTOR *pos, s32 arg1, s32 arg2, u16 arg3, s16 arg4);

void func_80061AF0(void) {
    Unk80061AF0 *p = (Unk80061AF0 *)D_800A317C->vals;
    s16 fade = func_80061A58(&p->pos);
    Unk80061AF0_Owner *owner;
    SVECTOR pos;
    s16 n;
    u32 *ot;

    if (D_801F7D74 != NULL) {
        owner = (Unk80061AF0_Owner *)D_801F7D74->vals;
        if (p->unk4A != 0) {
            p->unk4A--;
            return;
        }
        pos.vx = p->pos.vx;
        pos.vy = p->pos.vy;
        pos.vz = p->pos.vz;
        pos.vy += p->unk44;
        SetRotMatrix(&D_801C0B64);
        SetTransMatrix(&D_801C0B64);
        n = func_8002501C(&pos, &p->rot, fade, 0, &p->anim);
        if (D_800A326C > 8 && n >= 8) {
            ot = D_800A32E4 + D_800A326C;
            if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                AddPrims(ot, D_800A2FAC + 0x14, D_800A2FAC);
            }
        }
        func_800620A8(&pos, p->unk42 + 0x41, -0x200, D_800A3344, 0);
        p->unk44 += p->unk40;
        p->unk40 -= 8;
        if (p->unk44 >= 0) {
            return;
        }
        owner->unk292[p->unk42] = 0;
    }
    func_80021554();
}

void func_80061C90(s16 arg0, s16 arg1) {
    Unk80061AF0 *p;
    s16 n;
    struct Task *task = (struct Task *)func_80021264(func_80061AF0, 1, 0x4C);

    if (task != NULL) {
        p = (Unk80061AF0 *)task->vals;
        n = arg0;
        if (arg0 <= 0 || arg0 >= D_800A324C) {
            n = func_8001E9DC(D_800A324C - 1) + 1;
        }
        func_80024D00((Obj80024D00 *)&p->anim);
        func_80024DA8(&p->anim, 0x16, 0, 0xF6, 8);
        func_80024DA8(&p->anim, 0x16, 0, 0xF6, 8);
        func_80024B28((Obj80024D00 *)&p->anim, n);
        p->unk4A = arg1;
        p->unk40 = -0x30;
        p->unk42 = arg0;
        p->unk44 = D_800A3194.vy + 0x80;
        D_800A34B4.vz = 0x780;
        D_800A34B4.vy = 0;
        D_800A34B4.vx = 0;
        p->rot.vx = 0;
        p->rot.vz = 0;
        p->rot.vy = -arg0 * 0x9D;
        func_80043E14(&p->rot, &D_800A34B4, &D_800A2F04, &p->pos);
        SetRotMatrix(&D_801C0B64);
        SetTransMatrix(&D_801C0B64);
    }
}

typedef struct {
    Anim anim;
    u8 pad20[0x22];
    s16 unk42;
    u8 pad44[2];
    s16 unk46;
    s16 unk48;
} Unk80061E20;

extern s16 D_800A3344;
extern void func_800620A8(SVECTOR *pos, s32 size, s32 scale, u16 arg3, s16 arg4);

void func_80061E20(void) {
    Unk80061E20 *obj = (Unk80061E20 *)D_800A317C->vals;
    SVECTOR pos;
    u32 *ot;
    s16 vis;

    obj->unk46 -= 0x20;
    if (obj->unk46 < -0x1068) {
        func_80021554();
        return;
    }
    D_800A34B4.vz = obj->unk46;
    D_800A34B4.vy = 0;
    D_800A34B4.vx = 0;
    D_800A3544.vx = 0;
    D_800A3544.vz = 0;
    D_800A3544.vy = obj->unk48;
    func_80043E14(&D_800A3544, &D_800A34B4, &D_800A2F04, &pos);
    SetRotMatrix(&D_801C0B64);
    SetTransMatrix(&D_801C0B64);
    D_800A3544.vy += 0x800;
    func_80024B28((Obj80024D00 *)obj, obj->unk42 % D_800A324C);
    vis = func_8002501C(&pos, &D_800A3544, 0xFFF, 0, &obj->anim);
    if (D_800A326C > 8 && vis >= 8) {
        ot = D_800A32E4 + D_800A326C;
        if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
            AddPrims(ot, D_800A2FAC + 0x14, D_800A2FAC);
        }
    }
    func_800620A8(&pos, obj->unk42 + 0x41, 0x400, D_800A3344, 0);
    func_80024EF0(&obj->anim);
}

void func_80061E20();

void func_80061FF4(s32 arg0, s16 arg1, s16 arg2) {
    Unk8003BA6C_Task *task;
    Obj80024D00 *obj;

    task = func_80021264(func_80061E20, 1, 0x4C);
    if (task != NULL) {
        obj = (Obj80024D00 *)task->data;
        func_80024D00(obj);
        func_80024DA8(obj, 4, 0, 0xF6, 8);
        func_80024DA8(obj, 4, 0, 0xF6, 8);
        obj->unk46 = arg1;
        obj->unk48 = arg2;
        obj->unk42 = arg0 - 0x41;
    }
}

// NON_MATCHING: arg1 and arg3 take each other's saved registers, and the face count reuses arg1's; two call setups are scheduled later (14 lines)
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1", func_800620A8);
#else
typedef struct {
    SVECTOR *v[4];
    u8 pad10[2];
    s16 tri;
} Unk800620A8_Face;

typedef struct {
    u8 pad0[0xC];
    u16 count;
    u8 padE[6];
    Unk800620A8_Face faces[1];
} Unk800620A8_Mesh;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
    u8 r1, g1, b1, pad1;
    s32 xy1;
    u8 r2, g2, b2, pad2;
    s32 xy2;
    u8 r3, g3, b3, pad3;
    s32 xy3;
} Unk800620A8_Prim;

extern VECTOR D_8007B49C;
extern SVECTOR D_80085370[];
extern u8 D_800A2A40[];
extern u8 D_800A2A44[];
extern u8 D_800A2A48[];
extern u8 D_800A2A50[];
extern s32 D_80080F24[];
extern void SetPolyG3(void *p);
extern void SetPolyG4(void *p);

void func_800620A8(SVECTOR *pos, s32 arg1, s32 arg2, u16 arg3, s16 arg4) {
    SVECTOR unused[5];
    Vec16 ang;
    VECTOR a;
    VECTOR b;
    VECTOR c;
    u8 grad[8][4];
    VECTOR scale = D_8007B49C;
    Unk800620A8_Mesh *mesh;
    Unk800620A8_Face *f;
    Unk800620A8_Prim *p;
    u8 *from;
    u8 *to;
    u32 *ot;
    s32 t;
    s32 z;
    s16 id;
    s16 n;
    s16 k;

    func_80023C7C(&D_800A30AC, &D_801FB868);
    ApplyMatrix(&D_801FB868, (SVECTOR *)((u8 *)D_800A351C + 0x38), &a);
    ApplyMatrix(&D_801FB868, (SVECTOR *)((u8 *)D_800A351C + 0x58), &b);
    c.vx = pos->vx + ((a.vx + b.vx) >> 1);
    c.vy = pos->vy + ((a.vy + b.vy) >> 1);
    c.vz = pos->vz + ((a.vz + b.vz) >> 1);
    D_800A349C.vx = c.vx - D_800A3194.vx;
    D_800A349C.vy = c.vy - D_800A3194.vy;
    D_800A349C.vz = c.vz - D_800A3194.vz;
    ApplyMatrix(&D_801C0B64, &D_800A349C, &D_801C1EC4);
    func_80028F00((Vec32 *)&a, (Vec32 *)&b, &ang);
    ang.vy = 0xC00 - ang.vy;
    func_80023660((SVECTOR *)&ang, &D_801FB868);
    ScaleMatrix(&D_801FB868, &scale);
    MulMatrix2(&D_801C0B64, &D_801FB868);
    SetRotMatrix(&D_801FB868);
    func_80070C9C(&D_801FB868, &D_801C1EC4);
    SetTransMatrix(&D_801FB868);
    if (RotNclip3(&D_80085370[0], &D_80085370[1], &D_80085370[2], (s32 *)&D_800A34B4, (s32 *)&D_800A34B4,
                  (s32 *)&D_800A34B4, (s32 *)&D_800A2EFC, (s32 *)&D_800A2EFC, &D_800A3394) <= 0) {
        to = D_800A2A30;
        from = D_800A2A50;
    } else {
        to = D_800A2A40;
        from = D_800A2A44;
    }
    if (arg4 != 0) {
        to = D_800A2A48;
        from = D_800A2A30;
    }
    k = 7;
    do {
        t = k * 0x249;
        grad[k][0] = func_800296F8(from[0], to[0], t);
        grad[k][1] = func_800296F8(from[1], to[1], t);
        grad[k][2] = func_800296F8(from[2], to[2], t);
    } while (k-- != 0);
    z = RotTransPers(&D_800A2A10, (s32 *)&D_800A34B4, &D_800A2EFC, &D_800A3394);
    D_800A326C = z;
    if (z < (s16)arg3) {
        D_800A326C = z - 0x60;
    } else {
        D_800A326C = z + 0x80;
    }
    D_800A326C >>= 1;
    if (D_800A326C >= 8 && (u16)(id = arg1 - 0x37) < 0x24) {
        mesh = func_8003E414(D_80080F24, id);
        n = mesh->count;
        f = mesh->faces;
        while (n-- != 0) {
            if (f->tri != 0) {
                p = D_800A3374;
                RotTransPers3(f->v[2], f->v[1], f->v[0], &p->xy0, &p->xy1, &p->xy2, (s32 *)&D_800A2EFC, &D_800A3394);
                if (!(D_800A3394 & 0xFFFE0000)) {
                    *(u32 *)&p->r0 = *(u32 *)grad[f->v[2]->pad];
                    *(u32 *)&p->r1 = *(u32 *)grad[f->v[1]->pad];
                    *(u32 *)&p->r2 = *(u32 *)grad[f->v[0]->pad];
                    SetPolyG3(p);
                    ot = &D_800A32E4[D_800A326C];
                    if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                        AddPrim(ot, p);
                        p = (Unk800620A8_Prim *)((u8 *)p + 0x1C);
                    }
                    D_800A3374 = p;
                }
            } else {
                p = D_800A3374;
                RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &p->xy0, &p->xy1, &p->xy3, &p->xy2, &D_800A2EFC, &D_800A3394);
                if (!(D_800A3394 & 0xFFFE0000)) {
                    *(u32 *)&p->r0 = *(u32 *)grad[f->v[3]->pad];
                    *(u32 *)&p->r1 = *(u32 *)grad[f->v[2]->pad];
                    *(u32 *)&p->r2 = *(u32 *)grad[f->v[0]->pad];
                    *(u32 *)&p->r3 = *(u32 *)grad[f->v[1]->pad];
                    SetPolyG4(p);
                    ot = &D_800A32E4[D_800A326C];
                    if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                        AddPrim(ot, p);
                        p++;
                    }
                    D_800A3374 = p;
                }
            }
            f++;
        }
    }
}
#endif

void func_80062700(u8 *rgb, s16 x, s16 z) {
    s32 dx = (x - D_800A3554) >> 3;
    s32 dz = (z - D_800A3558) >> 3;
    s32 dist = SquareRoot0(dx * dx + dz * dz);
    s32 c;

    if (dist > 250) {
        dist = 250;
    }
    c = ((255 - dist) * 3800) >> 12;
    rgb[0] = c;
    rgb[1] = c;
    rgb[2] = 255 - dist;
}

extern void SetShadeTex(void *p, s32 tge);
extern void SetPolyGT4(POLY_GT4 *p);
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
    s32 uv0;
    u8 r1, g1, b1, p1;
    s32 xy1;
    s32 uv1;
    u8 r2, g2, b2, p2;
    s32 xy2;
    u16 uv2;
    u16 pad2;
    u8 r3, g3, b3, p3;
    s32 xy3;
    u16 uv3;
    u16 pad3;
} Unk800627B8_Prim;

typedef struct {
    u8 pad0[0x2C];
    s32 uv0;
    u8 pad30[4];
    u16 uv2;
    u8 pad36[2];
    u16 uv3;
    u8 pad3A[6];
    s32 uv1;
} Unk800627B8_Tex;


void func_800627B8(void) {
    SVECTOR v[4];
    Unk800627B8_Prim *p;
    Unk800627B8_Prim *q;
    Unk800627B8_Prim *t;
    u32 *ot;
    s32 cx;
    s32 cz;
    s16 i;
    s16 j;
    s16 x0;
    s16 x1;
    s16 z0;
    s16 z1;

    v[0].vy = 0;
    v[1].vy = 0;
    v[2].vy = 0;
    v[3].vy = 0;
    p = D_800A3374;
    cx = (D_800A3554 / 640) * 640;
    cz = (D_800A3558 / 640) * 640;
    for (i = -6; i < 5; i++) {
        x0 = cx + i * 640;
        v[0].vx = x0;
        x1 = cx + (i + 1) * 640;
        v[1].vx = x1;
        v[2].vx = x0;
        v[3].vx = x1;
        q = p;
        for (j = -6; j < 5; j++) {
            z0 = cz + j * 640;
            v[0].vz = z0;
            v[1].vz = z0;
            z1 = cz + (j + 1) * 640;
            v[2].vz = z1;
            v[3].vz = z1;
            RotTransPers4(&v[0], &v[1], &v[2], &v[3], &p->xy0, &p->xy1, &p->xy2, &p->xy3, &D_800A2EFC, &D_800A3394);
            SetPolyGT4((POLY_GT4 *)p);
            SetShadeTex(p, 0);
            func_80062700(&p->r0, v[0].vx, v[0].vz);
            func_80062700(&p->r1, v[1].vx, v[1].vz);
            func_80062700(&p->r2, v[2].vx, v[2].vz);
            func_80062700(&p->r3, v[3].vx, v[3].vz);
            q->uv0 = ((Unk800627B8_Tex *)D_800A3154)->uv0;
            q->uv1 = ((Unk800627B8_Tex *)D_800A3154)->uv1;
            q->uv2 = ((Unk800627B8_Tex *)D_800A3154)->uv2;
            *(s16 *)&q->uv3 = ((Unk800627B8_Tex *)D_800A3154)->uv3;
            ot = D_800A32E4 + 0x9FD;
            if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                t = q;
                q++;
                p++;
                AddPrim(ot, t);
            }
        }
    }
    D_800A3374 = p;
}

// NON_MATCHING: registers and scheduling
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1", func_80062A78);
#else
typedef struct {
    s16 a;
    s16 b;
    u8 pad4[4];
} Unk80062A78_Seg;

typedef struct {
    u8 pad0[0x38];
    Anim anim0;
    u8 pad58[0x40];
    Unk8005E91C_Anim anim[8];
    Unk80062A78_Seg seg[8];
    s16 unk258;
    s16 unk25A;
    u8 pad25C[0x6A];
    u8 unk2C6[8];
    s16 unk2CE[8];
    u16 count;
    s16 mode;
    s16 unk2E2;
    u8 pad2E4[4];
    s16 unk2E8;
} Unk80062A78;

extern SVECTOR D_800A2BC4;
extern SVECTOR D_800A2BCC;

void func_80062A78(void) {
    Unk80062A78 *v = (Unk80062A78 *)D_800A317C->vals;
    SVECTOR rot;
    SVECTOR p1;
    SVECTOR off = D_800A2BC4;
    SVECTOR unused = D_800A2BCC;
    SVECTOR p2;
    s16 fade;
    s16 dist;
    s16 r;
    s16 i;
    Unk8005E91C_Anim *a;

    rot.vx = 0;
    rot.vz = 0;
    off.vz = -0xC4E;
    rot.vy = v->unk258;
    func_80043E14(&rot, &off, &D_800A2F04, &D_800A34B4);
    D_800A3544.vx = 0;
    D_800A3544.vz = 0;
    D_800A3544.vy = v->unk25A + rot.vy;
    dist = func_80061A58(&D_800A34B4);
    if (dist < 0xC00) {
        dist = 0xC00;
    }
    r = func_8002501C(&D_800A34B4, &D_800A3544, dist, 0, &v->anim0);
    if (D_800A326C > 8 && r >= 8) {
        u32 *ot = D_800A32E4 + D_800A326C;
        if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
            AddPrims(ot, D_800A2FAC + 0x14, D_800A2FAC);
        }
    }
    off.vz = -0xA8C;
    if (v->unk2E8 > 0x10C0) {
        fade = 0x1000 - (v->unk2E2 - 0x10C0) * 8;
        if (fade > 0x1000) {
            fade = 0x1000;
        }
    } else {
        fade = 0x1000;
    }
    i = v->count;
    while (i--) {
        rot.vy += 100;
        func_80043E14(&rot, &off, &D_800A2F04, &p1);
        D_800A34B4.vx = 0;
        D_800A34B4.vy = 0;
        D_800A3544.vx = 0;
        D_800A3544.vz = 0;
        D_800A34B4.vz = v->seg[i].a;
        D_800A3544.vy = v->seg[i].b;
        func_80043E14(&D_800A3544, &D_800A34B4, &D_800A2F04, &p2);
        v->seg[i].a = func_800437C8(v->seg[i].a, v->unk2E8, 0x28);
        v->seg[i].b = func_80043814(v->seg[i].b, rot.vy, 0x20);
        if (v->mode == 2) {
            D_800A3544.vy = rot.vy + 0x800;
        } else {
            D_800A3544.vy = func_80028B04((Unk8002A35C *)&p1, (Unk8002A35C *)&p2);
        }
        if (func_8002A35C((Unk8002A35C *)&p1, (Unk8002A35C *)&p2) > 10) {
            func_80024EA0((Anim *)&v->anim[i], 7, func_80024D64(7), (func_8001E9DC(0x14) + 0x52) * 3, 8);
        } else {
            D_800A3544.vy = rot.vy + 0x800;
            func_80024DA8(&v->anim[i], 0, 0, 0, 8);
        }
        a = &v->anim[i];
        func_80024EF0((Anim *)a);
        D_800A3544.vy = v->unk2CE[i] = func_80043814(v->unk2CE[i], D_800A3544.vy, 0xA0);
        func_80024B28((Obj80024D00 *)a, (v->unk2C6[i] - 0x41) % D_800A324C);
        r = func_8002501C(&p2, &D_800A3544, fade, 0, (Anim *)a);
        if (D_800A326C > 8 && r >= 8) {
            u32 *ot = D_800A32E4 + D_800A326C;
            if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                AddPrims(ot, D_800A2FAC + 0x14, D_800A2FAC);
            }
        }
        func_800620A8(&p2, v->unk2C6[i], 0x400, D_800A3344, 0);
    }
}
#endif

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2BC4);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2BCC);

extern SVECTOR D_800A34B4;
extern SVECTOR D_800A3544;
extern SVECTOR D_800A2FC4;
extern SVECTOR D_800A3194;
extern s16 D_800A3334;
extern s16 D_800A33C4;
extern s16 D_800A33B4;
extern void func_80070FBC(s32 a, s32 b);
extern void SetFogNear(s32 a, s32 h);
extern void func_80021BE4(void);

void func_80062F8C(s16 angle, s16 height) {
    D_800A34B4.vx = 0;
    D_800A34B4.vz = 0;
    D_800A34B4.vy = angle;
    D_800A3544.vx = 0;
    D_800A3544.vz = -0x1130;
    D_800A3544.vy = height;
    func_80043E14(&D_800A34B4, &D_800A3544, &D_800A2F04, &D_800A3194);
    func_80028E14((Unk8002A35C *)&D_800A2F04, (Unk8002A35C *)&D_800A3194, (Unk8002A35C *)&D_800A2FC4);
    if (height > 1500) {
        height = 1500;
    }
    D_800A2FC4.vx -= func_800296F8(-0x80, 0x1B8, height);
    func_80070FBC(D_800A3334 / 2, D_800A33C4 / 2);
    SetFogNear(0x7D00, 0x100);
    func_80070FDC(0x100);
    D_800A33B4 = 0x100;
    func_80021BE4();
    D_800A2FC4.vy = -D_800A2FC4.vy;
}

/* The high-score name entry: a wheel of 26 letters. */
typedef struct {
    s16 unk0;
    s16 unk2;
    s32 unk4;
    Unk8005E91C_Anim anim0;
    Unk8005E91C_Anim anim1;
    Unk8005E91C_Anim anim2;
    Unk8005E91C_Anim anims[8];
    struct {
        s16 unk0;
        s16 unk2;
        s32 pad4;
    } unk218[8];
    s16 unk258;
    s16 unk25A;
    s16 unk25C;
    s16 unk25E[26];
    u8 unk292[26];
    u8 unk2AC[26];
    char unk2C6[8];
    s16 unk2CE[8];
    s16 unk2DE;
    s16 unk2E0;
    s16 unk2E2;
    s16 unk2E4;
    s16 unk2E6;
    s16 unk2E8;
    s16 unk2EA[26];
    s16 unk31E;
    s16 unk320;
} Unk80063E0C;

// NON_MATCHING: registers and scheduling (66 lines)
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1", func_800630D0);
#else
extern s16 D_800A2BDC;
extern char D_800A2BE0[];
extern char D_8007B4AC[], D_8007B4C0[];
extern u8 D_800A2A40[];
extern void func_800619C8(void);
extern void func_800627B8(void);
extern void func_80062A78(void);

void func_800630D0(void) {
    s16 on;
    SVECTOR rot;
    SVECTOR pos = { 0, 0, 0x780, 0 };
    SVECTOR v;
    SVECTOR selPos;
    s32 sound[6];
    s16 selAngle;
    Unk80063E0C *d;
    Anim *walk;
    s16 sel;
    s16 i;
    s16 n;
    s16 scale;
    s16 z;
    s16 moving;
    s16 r;
    s32 delta;
    s32 step;
    u32 *ot;

    d = (Unk80063E0C *)D_800A317C->vals;
    selAngle = 0;
    sel = -1;
    if (--d->unk320 < 0) {
        D_801F7D74 = NULL;
        D_800A317C->func = func_800619C8;
        return;
    }
    func_800545BC(0xA0, 0x40, d->unk320 / 90, 0x800, 0x400, D_800A2A3C, D_800A2A40);
    D_801F7D74 = D_800A317C;
    if (D_800A343C[0] & 0x800) {
        if (d->unk2E0 == 1) {
            d->unk2E0 = 0;
            i = 25;
            do {
                d->unk292[i] = 0;
            } while (i-- != 0);
            D_801F7D74 = NULL;
        } else if (d->unk2E0 == 2) {
            D_801F7D74 = NULL;
            D_800A317C->func = func_800619C8;
            return;
        } else {
            d->unk2E8 = -0x12C0;
            d->unk2E0 = 2;
            func_80024DA8((Anim *)&d->anim0, 4, func_80024D64(4), 0xF6, 8);
            if (d->unk2DE != 0) {
                d->unk2C6[d->unk2DE] = '\0';
                func_80060C3C((Unk80060C3C_Table *)&D_800A350C->players[D_800A350C->unk1780].unk20, d->unk4, d->unk2C6);
            } else {
                func_80060C3C((Unk80060C3C_Table *)&D_800A350C->players[D_800A350C->unk1780].unk20, d->unk4, D_800A2BE0);
            }
            sound[0] = 0x28;
            sound[1] = 0x3FFF;
            sound[2] = 0;
            sound[3] = 0x400;
            sound[4] = 0;
            sound[5] = 1;
            sound[3] = D_801C1EF6 + 0x400;
            func_8004FB78(sound);
        }
    }
    if (d->unk2E0 == 1) {
        func_80053864(0xA0, 0x78, D_8007B4AC, 0x753, 0x708, D_800A2A30, D_800A2A3C);
        if (d->unk2E6-- < 0) {
            d->unk2E0 = 0;
            func_80024DA8((Anim *)&d->anim0, 0x16, 0, 0, 8);
            func_80024DA8((Anim *)&d->anim0, 0x26, 0, 0, 8);
        }
    } else if (d->unk2E0 == 2) {
        d->unk2E2 += 0x20;
        if (d->unk2E2 > 0x12C0) {
            D_801F7D74 = NULL;
            D_800A317C->func = func_800619C8;
        }
    } else {
        func_80053864(0xA0, 0x1E, D_8007B4C0, 0x753, 0x400, D_800A2A30, D_800A2A3C);
    }
    func_80024EF0((Anim *)&d->anim0);
    rot.vx = 0;
    rot.vz = 0;
    walk = (Anim *)&d->anim1;
    moving = 0;
    if (D_800A32AC[0] & 0x8000) {
        moving = -1;
        if (d->unk25C < 6) {
            d->unk25C = 6;
        } else {
            d->unk25C = func_800437C8(d->unk25C, 0x20, 4);
        }
        func_80024EF0(walk);
        func_80024EF0((Anim *)&d->anim2);
        d->unk258 += d->unk25C;
        d->unk25A = func_80043814(d->unk25A, 0xD90, 0x80);
        func_80024EA0(walk, 7, 0, 0xF6, 8);
    } else if (D_800A32AC[0] & 0x2000) {
        moving = -1;
        if (d->unk25C < -5) {
            d->unk25C = func_800437C8(d->unk25C, -0x20, 4);
        } else {
            d->unk25C = -6;
        }
        d->unk258 += d->unk25C;
        func_80024EF0(walk);
        func_80024EF0((Anim *)&d->anim2);
        d->unk25A = func_80043814(d->unk25A, 0x270, 0x80);
        func_80024EA0(walk, 7, 0, 0xF6, 8);
    } else {
        d->unk25C = func_800437C8(d->unk25C, 0, 8);
        d->unk258 += d->unk25C;
        d->unk25A = func_80043814(d->unk25A, -0x80, 0x80);
        func_80024EA0(walk, 8, 0, 0, 8);
        func_80024EF0(walk);
    }
    if (moving) {
        u16 frame = ((u16 *)D_800A353C[walk->id].p)[10];

        if (D_800A2BDC == 0) {
            if (frame < walk->time) {
                sound[0] = 0x21;
                sound[1] = 0x800;
                sound[2] = -0x400;
                sound[3] = 0x400;
                sound[4] = 0;
                sound[5] = 0;
                func_8004FB78(sound);
                D_800A2BDC = 1;
            }
        } else if (D_800A2BDC == 1) {
            if (walk->time < frame) {
                sound[0] = 0x21;
                sound[1] = 0x800;
                sound[2] = 0x400;
                sound[3] = 0x400;
                sound[4] = 0;
                sound[5] = 0;
                func_8004FB78(sound);
                D_800A2BDC = 0;
            }
        }
    }
    d->unk2 = func_800437C8(d->unk2, 0x800, 0x40);
    delta = (s32)((d->unk0 - d->unk258 - d->unk2DE * 50) << 20) >> 20;
    if (delta != 0) {
        step = delta >> 3;
        if (step == 0) {
            step = delta < 0 ? -1 : 0;
            if (delta >= 2) {
                step = 1;
            }
        }
        d->unk0 -= step;
    }
    func_80062F8C(d->unk0, d->unk2);
    D_800A3344 = RotTransPers(&D_800A2F04, (s32 *)&v, &D_800A2EFC, &D_800A3394);
    func_800627B8();
    func_80062A78();
    pos.vy = 0;
    pos.vz = d->unk2E2;
    scale = 0x1000;
    if (d->unk2E2 > 0x10C0) {
        scale = 0x1000 - (d->unk2E2 - 0x10C0) * 8;
        if (scale > 0x1000) {
            scale = 0x1000;
        }
    }
    i = 25;
    do {
        if (d->unk292[i] == 0) {
            rot.vy = -i * 0x9D;
            func_80043E14(&rot, &pos, &D_800A2F04, &v);
            z = func_80061A58(&v);
            if (z < 0x800) {
                z = 0x800;
            }
            z = (z * scale) >> 12;
            if (d->unk2E0 == 0) {
                ((Anim *)&d->anim0)->time = d->unk2EA[i];
            }
            delta = (s32)((rot.vy - d->unk258 + 0x800) << 20) >> 20;
            if (delta < 0) {
                delta = -delta;
            }
            if (delta < 0x4E) {
                d->unk2AC[i] = 0xFF;
                sel = i;
                selAngle = rot.vy;
                selPos.vx = v.vx;
                selPos.vy = v.vy;
                selPos.vz = v.vz;
            }
            func_80024B28((Obj80024D00 *)&d->anim0, i % D_800A324C);
            r = func_8002501C(&v, &rot, z, 0, (Anim *)&d->anim0);
            if (D_800A326C >= 9 && r >= 8) {
                ot = &D_800A32E4[D_800A326C];
                if (ot >= D_800A32E4 && ot < &D_800A32E4[0x9FF]) {
                    AddPrims(ot, D_800A2FAC + 0x14, D_800A2FAC);
                }
                on = sel == i;
                func_800620A8(&v, i + 0x41, d->unk25E[i], D_800A3344, -on);
            }
            if (d->unk2AC[i] != 0) {
                d->unk2EA[i] = func_800437C8(d->unk2EA[i], func_80061A30(((Anim *)&d->anim0)->id) / 2, 0x300);
                if (d->unk2EA[i] == func_80061A30(((Anim *)&d->anim0)->id) / 2) {
                    d->unk2AC[i] = 0;
                }
            } else {
                d->unk2EA[i] = func_800437C8(d->unk2EA[i], 0, 0x200);
            }
        }
    } while (i-- != 0);
    if ((D_800A343C[0] & 0x40) && d->unk2E0 != 2) {
        d->unk2E0 = 0;
        if (sel != -1 && d->unk2DE != 8) {
            d->unk2C6[d->unk2DE] = sel + 'A';
            d->unk2CE[d->unk2DE] = selAngle;
            d->unk292[sel] = 0xFF;
            d->unk2AC[sel] = 0;
            d->unk2EA[sel] = 0;
            d->unk218[d->unk2DE].unk2 = selAngle + 0x800;
            d->unk218[d->unk2DE].unk0 = -0x780;
            func_80061C90(sel, 0);
            d->unk2DE++;
            sound[0] = 6;
            sound[1] = 0x3FFF;
            sound[2] = 0x400;
            sound[3] = 0x400;
            sound[4] = 0;
            sound[5] = 0;
            func_8004FB78(sound);
        }
    }
    if ((D_800A343C[0] & 0x20) || (D_800A343C[0] & 0x10)) {
        if (d->unk2DE != 0) {
            n = --d->unk2DE;
            func_80061FF4(d->unk2C6[n], d->unk218[n].unk0, d->unk218[n].unk2);
            sound[0] = (s16)func_8001E9DC(3) + 0x29;
            sound[1] = 0x3FFF;
            sound[2] = 0x400;
            sound[3] = (s16)func_8001E9DC(0xC0) + 0x3A0;
            sound[4] = 0;
            sound[5] = 0;
            func_8004FB78(sound);
        }
    }
}
#endif

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2BD4);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2BDC);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2BE0);

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
} Unk80063C60;

extern SVECTOR D_800A2F04;

void func_80063C60(void) {
    Unk80063C60 *p = (Unk80063C60 *)D_800A317C->vals;
    SVECTOR v;
    SVECTOR rot;

    v.vz = p->unk0;
    v.vy = 0;
    v.vx = 0;
    rot.vy = p->unk2;
    rot.vx = 0;
    rot.vz = 0;
    func_80043E14(&rot, &v, &D_800A2F04, (SVECTOR *)&D_800A3554);
    SetRotMatrix(&D_801C0B64);
    SetTransMatrix(&D_801C0B64);
    p->unk0 += p->unk4;
    p->unk2 += p->unk6;
    if (p->unkC-- < 0) {
        p->unkC = func_8001E9DC(0x20);
        p->unkA = func_8001E9DC(0x80) - 0x40;
        p->unk8 = func_8001E9DC(0xC4E);
    }
    p->unk6 = func_800437C8(p->unk6, p->unkA, 1);
    if (p->unk0 < p->unk8) {
        p->unk4 = func_800437C8(p->unk4, 0x40, 2);
    } else {
        p->unk4 = func_800437C8(p->unk4, -0x40, 2);
    }
}

void func_80063D8C(void) {
    Unk80063C60 *p = (Unk80063C60 *)D_800A317C->vals;

    p->unk0 = 0;
    p->unk8 = 0x500;
    p->unk4 = 0;
    p->unk6 = 0x20;
    p->unkC = func_8001E9DC(0x20);
    D_800A317C->func = func_80063C60;
}

extern s16 D_800A3556;

void func_80063DEC(void) {
    D_800A3554 = 0;
    D_800A3556 = 0;
    D_800A3558 = 0;
}

extern void func_800630D0(void);

void func_80063E0C(void) {
    Unk80063E0C *d = (Unk80063E0C *)D_800A317C->vals;
    s16 i;
    s16 found;

    *(s16 *)((u8 *)d + 0x320) = 3600;
    D_801F7D74 = D_800A317C;
    func_80021264(func_80063D8C, 3, 0xE);
    func_80024D00((Obj80024D00 *)&d->anim0);
    func_80024B28((Obj80024D00 *)&d->anim0, 1);
    func_80024DA8(&d->anim0, 0x16, 0, 0, 8);
    func_80024DA8(&d->anim0, 0x26, 0, 0, 8);
    i = 7;
    do {
        func_80024D00((Obj80024D00 *)&d->anims[i]);
        func_80024B28((Obj80024D00 *)&d->anims[i], 1);
        func_80024DA8(&d->anims[i], 0x16, 0, 0xF6, 8);
        func_80024DA8(&d->anim0, 0x26, 0, 0, 8);
    } while (i--);
    func_80024D00((Obj80024D00 *)&d->anim1);
    func_80024B28((Obj80024D00 *)&d->anim1, 0);
    func_80024DA8(&d->anim1, 4, func_80024D64(4), 0xF6, 8);
    d->unk25A = -0x80;
    d->unk0 = 0x800;
    d->unk258 = 0x800;
    d->unk2E8 = -0xA8C;
    d->unk31E = 0x5D0;
    d->unk4 = D_801D2068.unk0[0];
    d->unk2DE = 0;
    d->unk2E2 = 0x780;
    d->unk25C = 0;
    d->unk2E0 = 1;
    d->unk2E4 = 26;
    d->unk2E6 = 60;
    found = func_80060C3C((Unk80060C3C_Table *)((u8 *)&D_800A350C->players[D_800A350C->unk1780] + 0x20), d->unk4, NULL);
    if (found) {
        i = 25;
        do {
            d->unk292[i] = 0xFF;
            d->unk2EA[i] = 0;
            d->unk2AC[i] = 0;
            func_80061C90(i, i * 3);
        } while (i--);
        func_800630D0();
        D_800A317C->func = func_800630D0;
    } else {
        func_800619C8();
        D_800A317C->func = func_800619C8;
    }
}

typedef struct {
    s16 x, y, z;
    u8 pad6[2];
    s16 unk8, unkA, unkC;
    u8 padE[2];
    s16 unk10, unk12, unk14;
    u8 pad16[2];
    s16 unk18, unk1A, unk1C;
    u8 pad1E[0xA];
    s16 unk28;
    u8 pad2A[2];
    s16 unk2C;
    u8 pad2E[2];
    s16 unk30;
    u8 pad32[0x1A];
    s16 unk4C, unk4E, unk50;
    u8 pad52[0x10];
    s16 unk62;
    Anim anim;
    u8 pad84[0x10];
    s16 unk94, unk96, unk98;
    u8 pad9A[2];
    s16 unk9C, unk9E, unkA0;
    u8 padA2[2];
    s16 unkA4, unkA6, unkA8;
    u8 padAA[2];
    s32 unkAC, unkB0, unkB4;
    u8 padB8[6];
    s16 unkBE, unkC0;
    u8 padC2[6];
    s16 unkC8;
    u8 padCA;
    u8 unkCB;
    u8 padCC[6];
    s16 unkD2;
    u8 padD4[2];
    s16 unkD6;
    u8 padD8[6];
    s16 unkDE, unkE0;
    u8 padE2[6];
    s16 unkE8, unkEA, unkEC;
    u8 padEE[2];
    s16 unkF0, unkF2, unkF4;
    u8 padF6[2];
    s16 unkF8[3];
    s16 unkFE;
    s16 unk100;
    s16 unk102;
    s16 unk104, unk106, unk108, unk10A, unk10C;
    u8 pad10E[2];
    s16 unk110, unk112;
    u8 pad114[2];
    s16 unk116, unk118, unk11A;
    u8 pad11C[8];
    void *parent;
    s16 radius, angle, unk12C;
    s16 unk12E;
    s16 unk130, unk132;
    u8 pad134[0x24];
    s16 unk158, unk15A, unk15C, unk15E;
    u8 pad160[4];
} Unk80065B74;

// NON_MATCHING: registers and scheduling; the angle check and the label size sign-extend in different places
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1", func_80064088);
#else
typedef struct {
    u8 pad0[0xE];
    s16 wait;
    s16 mode;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 count;
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    u8 path[1];
} Unk80064088_Route;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u8 pad6[2];
    s16 unk8;
    s16 unkA;
    s16 unkC;
    u8 padE[2];
    SVECTOR rot;
    u8 pad18[0xA];
    s16 unk22;
    u8 pad24[0x18];
    s16 unk3C;
    u8 pad3E[2];
    s16 unk40;
    u8 pad42[2];
    s16 unk44;
    u8 pad46[6];
    s16 unk4C;
    s16 unk4E;
    s16 unk50;
    u8 pad52[0x12];
    Anim anim;
    u8 pad84[0x3A];
    s16 unkBE;
    u8 padC0[0x14];
    s16 unkD4;
    s16 unkD6;
    s16 unkD8;
    s16 unkDA;
    s16 unkDC;
    u8 padDE[4];
    s16 unkE2;
    u8 padE4[2];
    s16 unkE6;
    s16 unkE8;
    s16 unkEA;
    u8 padEC[6];
    s16 unkF2;
    u8 padF4[0x10];
    s16 unk104;
    u8 pad106[4];
    s16 unk10A;
    s16 unk10C;
    s16 unk10E;
    u8 pad110[4];
    Unk80064088_Route route;
} Unk80064088;

extern s16 D_800A2A22;
extern s32 D_800A2EFC;
extern s32 D_800A3394;
extern s32 D_800A326C;
extern s16 D_800A3104;
extern s16 D_800A328C;
extern SVECTOR D_800A34B4;
extern u8 D_800A2A3C[];
extern u8 D_800A2A40[];
extern s16 D_800A61B0[];
extern struct Task *volatile D_801F7D58;
extern s32 RotTransPers(SVECTOR *v, s32 *sxy, s32 *p, s32 *flag);
extern void func_80053864(s32 x, s32 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);
extern s32 func_8004FB78(s32 *params);
extern void func_80049820(u32);
extern void func_80039858();
extern s16 func_80043C60(s16 exclude);
extern s16 func_80043770(s16 x, s16 z);
extern void func_80065F10(Unk80065B74 *leader, s16 circle);

void func_80064088(void) {
    Unk80064088 *obj = (Unk80064088 *)D_800A317C->vals;
    Unk80056ADC *path = D_801F7D70->unk1C;
    Unk8002A35C pos;
    VECTOR unused;
    SVECTOR d;
    s32 sound[6];
    s16 sxy[2];
    s32 z;
    s16 tmp;
    Unk80064088_Route *route;
    Unk8002A35C *target;
    Unk80043CC4 *node;
    s16 dist;
    s16 circle;
    s32 step;
    s32 lim;
    s32 diff;
    s16 next;
    s16 speed;

    func_8003E384((Unk80045164 *)obj);
    step = 0;
    D_800A61B0[9] = -1;
    route = &obj->route;
    if (D_801F7D50.unk0 == NULL) {
        target = (Unk8002A35C *)D_801F7D44->vals;
    } else {
        target = (Unk8002A35C *)D_801F7D50.unk0->vals;
    }
    func_8002A270((Unk8002A35C *)obj, 4);
    dist = 0;
    if (route->wait != 0) {
        route->wait--;
    } else if (route->unk18 != route->unk1E) {
        route->unk18 = route->unk1E;
    }
    switch (route->mode) {
    case 0:
        tmp = func_80056B8C((Unk8002A35C *)obj, obj->unk10C);
        if (tmp != -1) {
            obj->unkEA = (s16)func_8001E9DC(20) + 40;
            obj->unk10E = 10;
            route->mode = 3;
            route->unk12 = 5;
            obj->unk22 = func_80028B04((Unk8002A35C *)&path->pos[tmp], (Unk8002A35C *)obj) & 0xFFF;
        } else {
            dist = func_80043B6C(&pos, obj);
            obj->unk22 = func_80028B04(&pos, (Unk8002A35C *)obj) & 0xFFF;
        }
        break;
    case 1:
        d.vx = obj->x - target->x;
        d.vy = obj->y - target->y;
        d.vz = obj->z - target->z;
        dist = func_80043B0C(&d);
        pos.x = target->x + (d.vx << 10) / dist;
        pos.y = target->y + (d.vy << 10) / dist;
        pos.z = target->z + (d.vz << 10) / dist;
        obj->unk22 = func_80028B04(&pos, (Unk8002A35C *)obj) & 0xFFF;
        break;
    case 2:
        pos.x = target->x;
        pos.y = target->y;
        pos.z = target->z;
        obj->unk22 = func_80028B04(&pos, (Unk8002A35C *)obj) & 0xFFF;
        break;
    case 3:
        route->unk12 = 5;
        obj->unkE2 = 0;
        if (obj->rot.vy == obj->unk22) {
            route->mode = 0;
        }
        break;
    default:
        dist = 0x1000;
        obj->unkDA = 999;
        obj->unkEA = 0;
        break;
    }
    node = &D_800A3084[obj->unkD8];
    circle = 0;
    if (node->unk18 != 0 && node->unk16 == 0) {
        circle = -(route->mode != 2);
    }
    func_80065F10((Unk80065B74 *)obj, circle);
    obj->rot.vy = func_80043814(obj->rot.vy, obj->unk22, 0x80) & 0xFFF;
    if (route->mode != 2) {
        if ((dist > 0x600 && obj->unkEA == 0) || (obj->unkDA > 90 && obj->unkEA == 0)) {
            obj->unkEA = (s16)func_8001E9DC(20) + 50;
            obj->unkD4 = 0;
            obj->unkDA = 0;
            obj->unkE8++;
            obj->unkD6 = func_80039458((Unk80045164 *)obj);
            obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
        }
        if (route->unk16 >> 1 >= route->unk12) {
            route->unk12 = 0;
        }
        if (obj->rot.vy == obj->unk22 && route->unk12 == 0) {
            if (obj->unkEA != 0) {
                obj->unkEA--;
            }
            speed = 0xA4;
            if (route->unk18 == 5) {
                speed = 0x100;
            }
            obj->anim.unk6 = speed;
            obj->unk4C = 0;
            obj->unk4E = 0;
            obj->unk50 = func_80031C58(&obj->anim);
            func_80039518((Unk80045EF4 *)obj);
            obj->x += obj->unk3C;
            obj->y += obj->unk40;
            obj->z += obj->unk44;
            obj->unk8 = obj->x;
            obj->unkA = obj->y;
            obj->unkC = obj->z;
            func_80024EF0(&obj->anim);
            step = func_800296F8(obj->anim.unk6 * 4, 1, (dist << 12) / 1536);
            if (step < 0) {
                step = 0;
            }
            obj->unkD4 += step;
        }
        if (obj->unkD4 >= 0x1000) {
            node = &D_800A3084[obj->unkD8];
            if (node->unk18 != 0 && node->unk16 == 0 && dist > 0x80) {
                obj->unkD4 -= step;
                obj->unkDA++;
            } else if (dist > 0x140) {
                obj->unkD4 = 0x1000;
                obj->unkDA++;
            } else {
                obj->unkD4 = 0;
                obj->unkDA = 0;
                obj->unkEA = (s16)func_8001E9DC(20) + 40;
                if (obj->unkD8 == obj->unkDC) {
                    switch (route->unk18) {
                    case 1:
                        obj->unkDC = func_80043C60(obj->unkD8);
                        break;
                    case 2:
                    case 5:
                        if (D_801F7D50.unk0 == NULL) {
                            obj->unkDC = func_80043C60(obj->unkD8);
                        } else {
                            obj->unkDC = func_80039458((Unk80045164 *)target);
                        }
                        break;
                    case 3:
                        if (++obj->unkE6 >= route->count) {
                            obj->unkE6 = 0;
                        }
                        obj->unkDC = route->path[obj->unkE6];
                        break;
                    }
                }
                obj->unkD6 = obj->unkD8;
                obj->unkD8 = func_80043770(obj->unkD8, obj->unkDC);
            }
        }
    }
    obj->unkE2--;
    if (D_801F7D50.unk0 == NULL) {
        obj->unkE2++;
    }
    if (obj->unkE2 < 0) {
        obj->unkE2 = (s16)func_8001E9DC(10) + 10;
        tmp = func_80028B04(target, (Unk8002A35C *)obj);
        diff = ((tmp - (obj->rot.vy + obj->unk104)) << 20) >> 20;
        tmp = diff;
        if (diff < 0) {
            diff = -diff;
        }
        if (diff < obj->unk10A) {
            if (func_80042DD0((Unk8002A35C *)obj, target, 0)) {
                switch (route->mode) {
                case 0:
                    route->mode = 1;
                    break;
                case 1:
                    lim = 0xC00;
                    if (route->unk18 == 5) {
                        lim = 0x800;
                    }
                    if (func_8002A35C(target, (Unk8002A35C *)obj) < lim) {
                        route->mode = 2;
                    }
                    break;
                case 2:
                    lim = 0x1000;
                    if (route->unk18 == 5) {
                        lim = 0xC00;
                    }
                    if (func_8002A35C(target, (Unk8002A35C *)obj) > lim) {
                        route->mode = 1;
                    } else if (route->unk16 == 0) {
                        D_800A317C->saved = D_800A317C->func;
                        D_800A317C->func = func_80044E9C;
                        return;
                    }
                    break;
                }
            } else if (route->mode != 0) {
                switch (route->unk18) {
                case 1:
                    obj->unkD4 = 0;
                    obj->unkEA = (s16)func_8001E9DC(20) + 40;
                    obj->unkDA = 0;
                    obj->unkD6 = func_80039458((Unk80045164 *)obj);
                    obj->unkDC = func_80043C60(obj->unkD6);
                    obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
                    route->mode = 0;
                    break;
                case 2:
                case 5:
                    obj->unkD4 = 0;
                    obj->unkEA = (s16)func_8001E9DC(20) + 40;
                    obj->unkDA = 0;
                    obj->unkD6 = func_80039458((Unk80045164 *)obj);
                    obj->unkDC = func_80039458((Unk80045164 *)target);
                    obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
                    route->mode = 0;
                    break;
                case 3:
                    obj->unkD4 = 0;
                    obj->unkEA = (s16)func_8001E9DC(20) + 40;
                    obj->unkDA = 0;
                    obj->unkD6 = func_80039458((Unk80045164 *)obj);
                    next = route->path[(s16)func_8001E9DC(route->count)];
                    obj->unkDC = next;
                    obj->unkD8 = func_80043770(obj->unkD6, next);
                    route->mode = 0;
                    break;
                }
            }
        }
    }
    func_80031200((Unk80031200 *)obj);
    if (route->mode == 2 || route->unk16 == 0) {
        func_8003146C((Unk8003146C *)obj);
    } else {
        func_80031500((Unk80031500 *)obj);
    }
    obj->y = func_80023E80(obj, (s32 *)&tmp, (s32 *)&tmp);
    func_80031320((Unk80045164 *)obj);
    LoadAverageShort12((SVECTOR *)obj, &D_800A3194, 0x1000, -0x1000, &D_800A349C);
    ApplyMatrix(&D_801C0B64, &D_800A349C, &D_801C1EC4);
    RotMatrix(&obj->rot, &D_801FB868);
    SetRotMatrix(&D_801FB868);
    func_80070C9C(&D_801FB868, &D_801C1EC4);
    SetTransMatrix(&D_801FB868);
    D_800A34B4.vx = 0;
    D_800A34B4.vy = -0x600;
    D_800A34B4.vz = 0;
    z = RotTransPers(&D_800A34B4, (s32 *)sxy, &D_800A2EFC, &D_800A3394) >> 1;
    D_800A326C = z;
    if (z > 8 && z < D_800A2A22 + 0x200) {
        D_800A3104 = D_800A326C;
        func_80053864(sxy[0], sxy[1], "BOSS", (s16)func_800296F8(0xC00, 0x600, z * 4),
                      func_800296F8(0x600, 0x300, D_800A326C * 4), D_800A2A3C, D_800A2A40);
    }
    route->unk12 = 0;
    if (route->unk14 != 0) {
        switch (route->unk20) {
        case 0:
        case 2:
        case 3:
            break;
        case 1:
            route->wait = route->unk1C;
            route->unk18 = route->unk20;
            break;
        case 5:
            route->mode = 1;
            route->wait = route->unk1C;
            route->unk18 = route->unk20;
            break;
        case 4:
            D_800A61B0[8] = -1;
            break;
        case 6:
            D_800A61B0[7] = -1;
            break;
        }
        route->unk14--;
    }
    if (route->unk16 == 0 && obj->unkBE > 0) {
        obj->unkF2 -= obj->unkBE;
        if (obj->unkF2 <= 0) {
            sound[0] = 0x37;
            sound[1] = 0x3FFF;
            sound[2] = 0;
            sound[3] = 0x400;
            sound[4] = 0;
            sound[5] = 1;
            sound[3] = D_801C1EF6 + 0x400;
            func_8004FB78(sound);
            func_80049820(100000);
            D_800A328C = 0;
            D_800A317C->func = func_80039858;
            D_801F7D58 = NULL;
            D_800A61B0[2] = -1;
        }
    }
    obj->unkBE = 0;
}
#endif

#ifndef NON_MATCHING
INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", jtbl_8007B4D0);
#endif

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2BE8);

// NON_MATCHING: the unkDC store is shared between switch cases in the original; registers and scheduling, about 95 lines
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1", func_80064D80);
#else
typedef struct {
    u16 unk0;
    s16 unk2;
    s16 unk4;
    u8 pad6[8];
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    u8 path[2];
} Unk80064D80_Sub;

typedef struct {
    u8 pad0[0x28];
    s16 unk28;
    u8 pad2A[0x82];
    s32 unkAC;
    u8 padB0[4];
    s32 unkB4;
    u8 padB8[0x1E];
    s16 unkD6;
    s16 unkD8;
    u8 padDA[2];
    s16 unkDC;
    u8 padDE[4];
    s16 unkE2;
    s16 unkE4;
    u8 padE6[0x2E];
    Unk80064D80_Sub sub;
} Unk80064D80;

extern u8 *D_800A32EC;
extern s16 D_800A328C;
extern s16 func_80043C60(s16 exclude);
extern s16 func_80043770(s16 x, s16 z);
extern s16 func_80039458(Unk80045164 *obj);
extern void func_80065B74(Unk80065B74 *parent, s16 anim, s16 f2, s16 f4, s16 f102);
extern void func_80065F10(Unk80065B74 *leader, s16 circle);
extern void func_80064088(void);

void func_80064D80(void) {
    SVECTOR sv;
    Unk80064D80 *obj = (Unk80064D80 *)D_800A317C->vals;
    Unk80064D80_Sub *sub = &obj->sub;
    struct Task *target;
    Unk80045164 *tv;
    u8 *src;
    s16 anim, f2, f4;
    s16 n, cnt, i;

    anim = 10;
    f2 = 4;
    f4 = 1;
    target = D_801F7D50.unk0;
    if (target == NULL) {
        target = D_801F7D44;
    }
    tv = (Unk80045164 *)target->vals;
    switch (obj->unk28) {
    case 6:
        sub->unk18 = 1;
        sub->unk1C = 0;
        sub->unk1E = 1;
        sub->unk20 = 0;
        obj->unkDC = func_80043C60(obj->unkD6);
        break;
    case 12:
        anim = 11;
        f2 = 6;
        sub->unk18 = 2;
        sub->unk1C = 600;
        sub->unk1E = 2;
        sub->unk20 = 1;
        f4 = 3;
        if (D_801F7D50.unk0 == NULL) {
            obj->unkDC = func_80043C60(obj->unkD6);
        } else {
            obj->unkDC = func_80039458(tv);
        }
        break;
    case 15:
        anim = 13;
        f2 = 6;
        sub->unk18 = 1;
        sub->unk1C = 600;
        sub->unk1E = 1;
        sub->unk20 = 5;
        f4 = 2;
        obj->unkDC = func_80043C60(obj->unkD6);
        break;
    case 16:
        n = sub->unk0 * 2;
        cnt = sub->unk0 * 2 + 1;
        sub->unk1A = ((s32 *)D_800A32EC)[cnt];
        src = D_800A32EC + ((s32 *)D_800A32EC)[n];
        for (i = 0; i < ((s32 *)D_800A32EC)[cnt]; i++) {
            sub->path[i] = *src++;
        }
        anim = 13;
        f4 = 4;
        sub->unk18 = 3;
        sub->unk1C = 900;
        sub->unk1E = 3;
        sub->unk20 = 4;
        obj->unkD6 = sub->path[0];
        obj->unkDC = sub->path[1];
        f2 = 6;
        break;
    case 17:
        anim = 15;
        f4 = 2;
        sub->unk18 = 1;
        sub->unk1C = 600;
        sub->unk1E = 2;
        sub->unk20 = 6;
        f2 = 10;
        obj->unkDC = func_80043C60(obj->unkD6);
        break;
    }
    func_80065B74((Unk80065B74 *)obj, anim, f2, f4, 0);
    sub->unk16 = 5;
    sub->unk14 = 0;
    sub->unk10 = 0;
    sub->unk12 = 0;
    sub->unkE = 0;
    sub->unk2 = 0;
    sub->unk4 = 30;
    obj->unkAC = 140;
    obj->unkB4 = 140;
    obj->unkE2 = func_8001E9DC(20) + 20;
    obj->unkE4 = 0;
    obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
    D_800A328C = -1;
    func_80065F10((Unk80065B74 *)obj, 0);
    D_800A317C->func = func_80064088;
}
#endif

#ifndef NON_MATCHING
INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", jtbl_8007B4F0);
#endif

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007B520);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007B52C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007B538);

typedef struct {
    u8 pad0[0x16];
    s16 unk16;
    u8 pad18[6];
    s16 unk1E;
} Unk80065094_Sub;

typedef struct {
    u8 pad0[0x114];
    Unk80065094_Sub sub;
} Unk80065094_Obj;

typedef struct {
    u8 pad0[0x16];
    s16 count;
} Unk80065094_Owner;

extern Unk80065094_Obj *D_801D20CC[];

void func_80065094(Unk80065094_Owner *owner, Unk80065094_Obj *obj) {
    Unk80065094_Sub *sub = &obj->sub;
    s16 i = 4;
    s16 n;

    while (1) {
        if (D_801D20CC[i] == NULL) {
            sub->unk1E = 0;
            sub->unk16 = i * 0x333;
            D_801D20CC[i] = obj;
            owner->count++;
            return;
        }
        n = i--;
        if (n == 0) break;
    }
}

typedef struct {
    u8 pad0[0x10];
    s16 state;
    s16 unk12;
} Unk80065110_LeaderSub;

typedef struct {
    s16 x, y, z;
    u8 pad6[0xD2];
    s16 unkD8;
    u8 padDA[0x3A];
    Unk80065110_LeaderSub sub;
} Unk80065110_Leader;

typedef struct {
    s16 unk0;
    s16 state;
    s16 unk4;
    s16 unk6;
    u8 pad8[2];
    s16 unkA;
    s16 unkC;
    u8 padE[2];
    Unk80065110_Leader *leader;
    s16 radius;
    s16 angle;
    u8 pad18[2];
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
} Unk80065110_Sub;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 pad6[2];
    s16 unk8;
    s16 unkA;
    s16 unkC;
    u8 padE[4];
    s16 unk12;
    u8 pad14[0xE];
    s16 unk22;
    u8 pad24[4];
    s16 unk28;
    u8 pad2A[0x12];
    s16 unk3C;
    u8 pad3E[2];
    s16 unk40;
    u8 pad42[2];
    s16 unk44;
    u8 pad46[6];
    s16 unk4C;
    s16 unk4E;
    s16 unk50;
    u8 pad52[0x12];
    Anim anim;
    u8 pad84[0x3A];
    s16 unkBE;
    u8 padC0[0x14];
    s16 unkD4;
    s16 unkD6;
    s16 unkD8;
    s16 unkDA;
    s16 unkDC;
    u8 padDE[4];
    s16 unkE2;
    s16 unkE4;
    u8 padE6[4];
    s16 unkEA;
    u8 padEC[6];
    s16 unkF2;
    s16 unkF4;
    u8 padF6[0x1E];
    Unk80065110_Sub sub;
    u8 pad134[0x24];
    s16 unk158;
} Unk80065110;

extern struct Task *volatile D_801F7D58;
extern s16 D_800A61B0[];
extern const s16 D_8007C550[];
extern void func_80044E9C(void);

void func_80065110(void) {
    Unk80065110 *obj = (Unk80065110 *)D_800A317C->vals;
    Unk80065110_Leader *leader = obj->sub.leader;
    Unk80065110_Sub *sub = &obj->sub;
    Unk80065110_LeaderSub *lsub;
    Unk80043CC4 *node;
    SVECTOR unused;
    SVECTOR at;
    Unk8002A35C pos;
    s32 tmp;
    s32 dist;
    s16 step;
    s16 a;

    func_8003E384((Unk80045164 *)obj);
    func_8002A270((Unk8002A35C *)obj, 4);
    if (D_801F7D58 == NULL) {
        obj->unkDC = func_80043C60(-1);
        obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
        obj->unkE2 = func_8001E9DC(20) + 20;
        obj->unkE4 = 0;
        obj->unk28 = 7;
        obj->sub.unk0 = 0;
        obj->sub.state = 0;
        obj->sub.unk4 = 0;
        D_800A317C->func = func_80046030;
        obj->unk2 = func_80023E80(obj, &tmp, &tmp);
        func_80031200((Unk80031200 *)obj);
        func_8003146C((Unk8003146C *)obj);
        obj->unk2 = func_80023E80(obj, &tmp, &tmp);
        func_80031320((Unk80045164 *)obj);
        func_80024DA8(&obj->anim, D_8007C560[obj->unkF4], -1, 0x52, 4);
        return;
    }
    lsub = &leader->sub;
    switch (obj->sub.state) {
    case 0:
        obj->unk12 = func_80043814(obj->unk12, obj->sub.angle, 0x50) & 0xFFF;
        if (leader->sub.unk12 == 0 && leader->sub.state != 2) {
            func_80024DA8(&obj->anim, D_8007C560[obj->unkF4], 0, 0x52, 8);
            obj->sub.state = 1;
        } else if (sub->unk1A != 0 && lsub->state == 2) {
            func_80024DA8(&obj->anim, D_8007C560[obj->unkF4], 0, 0x52, 8);
            sub->state = 1;
        }
        func_80024EF0(&obj->anim);
        break;
    case 1:
        pos.x = leader->x + ((D_800854C0[obj->sub.angle & 0xFFF] * obj->sub.radius) >> 12);
        pos.y = leader->y;
        pos.z = leader->z + ((D_800854C0[(obj->sub.angle + 0x400) & 0xFFF] * obj->sub.radius) >> 12);
        dist = func_8002A35C((Unk8002A35C *)obj, &pos);
        a = func_80028B04(&pos, (Unk8002A35C *)obj) & 0xFFF;
        obj->unk22 = a;
        obj->unk12 = func_80043814(obj->unk12, a, 0xA0) & 0xFFF;
        if (obj->sub.radius + 0x200 < dist) {
            obj->unkD6 = func_80039458((Unk80045164 *)obj);
            obj->unkDC = leader->unkD8;
            obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
            obj->unkD4 = 0;
            obj->unkEA = func_8001E9DC(20) + 50;
            obj->unkDA = 0;
            obj->sub.unk4 = func_8001E9DC(20) + 90;
            obj->sub.unk1C = -1;
            obj->sub.state = 2;
            obj->sub.unkA = 0;
        }
        obj->anim.unk6 = func_800296F8(0x84, 0x108, dist * 4);
        if (obj->anim.unk6 > 300) {
            obj->anim.unk6 = 300;
        }
        obj->unk4C = 0;
        obj->unk4E = 0;
        obj->unk50 = func_80031C58(&obj->anim);
        func_80039518((Unk80045EF4 *)obj);
        obj->unk0 += obj->unk3C;
        obj->unk2 += obj->unk40;
        obj->unk4 += obj->unk44;
        obj->unk8 = obj->unk0;
        obj->unkA = obj->unk2;
        obj->unkC = obj->unk4;
        func_80024EF0(&obj->anim);
        if (leader->sub.state == 2) {
            if (obj->sub.unk1A != 0) {
                if (dist < 0x200) {
                    D_800A317C->saved = D_800A317C->func;
                    D_800A317C->func = func_80044E9C;
                    return;
                }
            } else {
                func_80024DA8(&obj->anim, D_8007C550[obj->unkF4], 0, 0x52, 8);
                obj->sub.state = 0;
            }
        }
        break;
    case 2:
        pos.x = leader->x + ((D_800854C0[obj->sub.angle & 0xFFF] * obj->sub.radius) >> 12);
        pos.y = leader->y;
        pos.z = leader->z + ((D_800854C0[(obj->sub.angle + 0x400) & 0xFFF] * obj->sub.radius) >> 12);
        func_8004379C(obj->unkD8, &at);
        dist = func_8002A35C((Unk8002A35C *)obj, (Unk8002A35C *)&at);
        a = func_80028B04((Unk8002A35C *)&at, (Unk8002A35C *)obj) & 0xFFF;
        obj->unk22 = a;
        obj->unk12 = func_80043814(obj->unk12, a, 0xA0) & 0xFFF;
        leader->sub.unk12++;
        if (obj->unkEA != 0) {
            obj->unkEA--;
        }
        if ((dist > 0x600 && obj->unkEA == 0) || obj->unkDA > obj->sub.unk4) {
            obj->unkD6 = func_80039458((Unk80045164 *)obj);
            obj->unkDC = leader->unkD8;
            obj->unkD8 = func_80043770(obj->unkD6, func_80043CC4(obj->unkD8));
            obj->unkD4 = 0;
            obj->unkEA = func_8001E9DC(20) + 50;
            obj->unkDA = 0;
            sub->unk4 = func_8001E9DC(20) + 90;
            if (++sub->unkA >= 2) {
                func_80024DA8(&obj->anim, D_8007C550[obj->unkF4], 0, 0x52, 8);
                sub->state = 3;
                sub->unkC = func_8001E9DC(30) + 15;
            }
            break;
        }
        if (obj->unk12 == obj->unk22) {
            obj->anim.unk6 = func_800296F8(0x84, 0x108, dist * 4);
            if (obj->sub.unk6 < obj->anim.unk6) {
                obj->anim.unk6 = obj->sub.unk6;
            }
            obj->unk4C = 0;
            obj->unk4E = 0;
            obj->unk50 = func_80031C58(&obj->anim);
            func_80039518((Unk80045EF4 *)obj);
            obj->unk0 += obj->unk3C;
            obj->unk2 += obj->unk40;
            obj->unk4 += obj->unk44;
            obj->unk8 = obj->unk0;
            obj->unkA = obj->unk2;
            obj->unkC = obj->unk4;
            func_80024EF0(&obj->anim);
            step = func_800296F8(obj->anim.unk6 * 4, 1, (s16)((dist << 12) / 1536));
            if (step < 0) {
                step = 0;
            }
            obj->unkD4 += step;
        } else {
            step = 0;
        }
        if (func_8002A35C((Unk8002A35C *)obj, (Unk8002A35C *)leader) < 0x180) {
            sub->unk1C = 0;
            sub->state = 1;
            obj->unkDA = 0;
            sub->unk4 = func_8001E9DC(20) + 90;
            obj->unkEA = func_8001E9DC(20) + 50;
            if (sub->unk1E != 0) {
                func_80065094((Unk80065094_Owner *)lsub, (Unk80065094_Obj *)obj);
            }
        }
        if (obj->unkD4 >= 0x1000) {
            node = &D_800A3084[obj->unkD8];
            if (node->unk18 != 0 && node->unk16 == 0 && dist > 0x80) {
                obj->unkD4 -= step;
                obj->unkDA++;
            }
            if (dist > 0x140) {
                obj->unkD4 = 0x1000;
                obj->unkDA++;
            } else {
                obj->unkD4 = 0;
                obj->unkEA = func_8001E9DC(20) + 50;
                obj->unkDA = 0;
                sub->unk4 = func_8001E9DC(20) + 90;
                obj->unkDC = func_80039458((Unk80045164 *)leader);
                if (obj->unkD8 == obj->unkDC) {
                    sub->unk1C = 0;
                    sub->state = 1;
                    if (sub->unk1E != 0) {
                        func_80065094((Unk80065094_Owner *)lsub, (Unk80065094_Obj *)obj);
                    }
                }
                obj->unkD6 = obj->unkD8;
                obj->unkD8 = func_80043770(obj->unkD8, obj->unkDC);
            }
        }
        break;
    case 3:
        func_80024EF0(&obj->anim);
        if (--obj->sub.unkC == 0) {
            obj->sub.state = 2;
            obj->sub.unkA = 0;
            func_80024DA8(&obj->anim, D_8007C560[obj->unkF4], 0, 0x52, 8);
        }
        break;
    }
    obj->unk2 = func_80023E80(obj, &tmp, &tmp);
    func_80031200((Unk80031200 *)obj);
    func_8003146C((Unk8003146C *)obj);
    obj->unk2 = func_80023E80(obj, &tmp, &tmp);
    func_80031320((Unk80045164 *)obj);
    if (obj->unkBE != 0) {
        if (obj->unkBE < 0) {
            obj->unk158 = 200;
            obj->unkBE = 0;
            D_800A317C->saved = D_800A317C->func;
            D_800A317C->func = func_8003B850;
            return;
        }
        obj->unkF2 -= obj->unkBE;
        if (obj->unkF2 <= 0) {
            D_800A317C->func = func_80039858;
            D_800A61B0[2] = -1;
        }
        obj->unkBE = 0;
    }
}

extern void func_80065110(void);

void func_80065B74(Unk80065B74 *parent, s16 anim, s16 f2, s16 f4, s16 f102) {
    Unk80065B74 *obj;
    Unk8003BA6C_Task *t;
    s16 i = 4;
    s16 j;

    do {
        t = func_80021264(func_80065110, 1, 0x164);
        if (t == NULL) {
            return;
        }
        obj = (Unk80065B74 *)t->data;
        obj->unk28 = 10;
        obj->unk62 = func_8003D890((Unk80045164 *)obj);
        D_801D20CC[i] = (Unk80065094_Obj *)obj;
        obj->parent = parent;
        obj->radius = 0x180;
        obj->angle = i * 0x333;
        obj->unk12C = 0;
        obj->unk130 = 0;
        obj->unk132 = 0;
        obj->unk116 = 1;
        obj->unk118 = func_8001E9DC(20) + 90;
        obj->unk11A = func_8001E9DC(40) + 280;
        obj->x = parent->x + ((D_800854C0[obj->angle & 0xFFF] * obj->radius) >> 12);
        obj->y = parent->y;
        obj->z = parent->z + ((D_800854C0[(obj->angle + 0x400) & 0xFFF] * obj->radius) >> 12);
        obj->unk10 = 0;
        obj->unk12 = parent->unk12;
        obj->unk14 = 0;
        obj->unk18 = 0;
        obj->unk1A = 0;
        obj->unk1C = 0;
        obj->unk4C = 0;
        obj->unk4E = 0;
        obj->unk50 = 0;
        obj->unk30 = 0;
        obj->unk2C = 0;
        obj->unkA = obj->y;
        obj->unkC = obj->z;
        obj->unk112 = obj->unk12;
        obj->unk8 = obj->x;
        obj->anim.time = (s16)func_8001E9DC(0x1000);
        obj->anim.unk6 = 0xA4;
        obj->anim.id = 0;
        obj->anim.unk16 = 0;
        obj->unk9C = 0;
        obj->unk9E = 0;
        obj->unkA0 = 0;
        obj->unkA4 = 0;
        obj->unkA6 = 0;
        obj->unkA8 = 0;
        obj->unkAC = 200;
        obj->unkB0 = 0x340;
        obj->unkB4 = 200;
        obj->unkC0 = 0;
        obj->unkBE = 0;
        obj->unkC8 = 0;
        obj->unk104 = 0;
        obj->unk106 = 0;
        obj->unk108 = 1;
        obj->unkFE = 0;
        obj->unk94 = obj->x;
        obj->unk96 = obj->y;
        obj->unk98 = obj->z;
        obj->unkCB = obj->unk62;
        for (j = 0; j < 3; j++) {
            obj->unkF8[i] = 0;
        }
        obj->unkF4 = f4;
        obj->unkD2 = 0x40;
        obj->unkF2 = f2;
        obj->unk102 = f102;
        obj->unk10A = 0x2A8;
        obj->unk10C = 0x1000;
        obj->unk110 = 8;
        obj->unkD6 = parent->unkD6;
        obj->unkF0 = 0;
        obj->unkEC = 3;
        obj->unk158 = 0;
        obj->unkF8[0] = 100;
        obj->unkF8[1] = 100;
        obj->unkF8[2] = 100;
        func_80024D00((Obj80024D00 *)&obj->anim);
        func_80024DA8(&obj->anim, 8, 0, 0xA4, 4);
        func_80024DA8(&obj->anim, D_8007C560[obj->unkF4], 0, 0xA4, 4);
        func_80024B28((Obj80024D00 *)&obj->anim, anim);
        obj->unkDE = 0;
        obj->unkE0 = 0;
        obj->unkE8 = -1;
        obj->unk15C = 0;
        obj->unk15E = 0;
        obj->unk15A = 0;
        obj->unkEA = func_8001E9DC(20) + 50;
    } while (i--);
}

typedef struct {
    u8 pad0[0x14];
    s16 radius;
    s16 angle;
    s16 ca;
} Unk80065F10_Sub;

void func_80065F10(Unk80065B74 *leader, s16 circle) {
    Unk80065B74 *e;
    Unk80065B74 *t;
    Unk80065B74 *m;
    Unk8002A35C *player;
    s16 angle;
    s16 ca;
    s16 step;
    s16 alive;
    s16 i;
    s16 n;
    s16 dist;
    s32 best;
    s32 d;
    s16 nearest;
    SVECTOR pos;
    SVECTOR rot;
    SVECTOR unused2;
    VECTOR scale;
    Unk80065F10_Sub *es;
    VECTOR unused;
    Unk80065F10_Sub *sub = (Unk80065F10_Sub *)&leader->pad114;

    if (D_801F7D50.unk0 == NULL) {
        player = (Unk8002A35C *)D_801F7D44->vals;
    } else {
        player = (Unk8002A35C *)D_801F7D50.unk0->vals;
    }
    angle = (0x800 - func_80028B04((Unk8002A35C *)leader, player)) & 0xFFF;
    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    scale.vx = 100;
    scale.vy = 0x200;
    scale.vz = 100;
    pos.vx = leader->x;
    pos.vy = leader->y;
    pos.vz = leader->z;
    alive = 0;
    for (i = 0; i < 5; i++) {
        m = (Unk80065B74 *)D_801D20CC[i];
        if (m != NULL && m->unk12C == 0) {
            if (m->unkF2 <= 0) {
                m->unk12C = -1;
                sub->radius++;
                sub->angle--;
                D_801D20CC[i] = NULL;
            } else if (m->unk116 != 2) {
                alive++;
            }
        }
    }
    if (alive != 0) {
        step = 0x1000 / alive;
    } else {
        step = 0x200;
    }
    if (step > 0x400) {
        step = 0x200;
    }
    if (circle) {
        ca = -leader->unk12 & 0xFFF;
        for (i = 0; i < 5; i++) {
            e = (Unk80065B74 *)D_801D20CC[i];
            if (e != NULL) {
                if (e->unk116 == 2) {
                    e->angle = ca;
                } else {
                    e->angle = func_80043814(e->angle, ca, 0xC0);
                    ca = (ca + 0x800) & 0xFFF;
                }
            }
        }
    } else {
        for (i = 0; i < 5; i++) {
            m = (Unk80065B74 *)D_801D20CC[i];
            if (m != NULL) {
                if (m->unk116 == 2) {
                    m->angle = 0;
                } else {
                    m->angle = angle;
                    angle += step;
                }
            }
        }
    }
    nearest = 0;
    best = 0x7FFFFFFF;
    n = 0;
    dist = 400;
    i = 4;
    do {
        e = (Unk80065B74 *)D_801D20CC[i];
        if (e != NULL) {
            es = (Unk80065F10_Sub *)&e->pad114;
            if (e->unk12C == 0) {
                if (e->unk116 == 2) {
                    e->radius = 0;
                } else {
                    e->unk12E = 0;
                    if (circle && e->unk116 != 2) {
                        e->radius = func_800437C8(e->radius, dist, 0x50);
                        if (n & 1) {
                            dist += 0x140;
                        }
                        n++;
                    } else if ((s16)func_800436E4((SVECTOR *)&((Unk80065B74 *)D_801D20CC[i])->unk94, 0x100) || alive < 4) {
                        es->radius = func_800437C8(es->radius, 0x140, 0x50);
                    } else {
                        es->radius = func_800437C8(es->radius, 0x200, 0x10);
                    }
                    d = func_8002A35C(player, (Unk8002A35C *)D_801D20CC[i]);
                    if (d < best) {
                        best = d;
                        nearest = i;
                    }
                }
    }
        }
    } while (i--);
    ((Unk80065B74 *)D_801D20CC[nearest])->unk12E = -1;
    for (i = 0; i < 5; i++) {
        t = (Unk80065B74 *)D_801D20CC[i];
        if (t != NULL && t->unk12C == 0 && t->unk116 != 2) {
            pos.vx = leader->x + ((D_800854C0[t->angle & 0xFFF] * t->radius) >> 12);
            pos.vz = leader->z + ((D_800854C0[(t->angle + 0x400) & 0xFFF] * t->radius) >> 12);
        }
    }
}

typedef struct Unk80066474 {
    u8 pad0[0x28];
    s16 unk28;
    u8 pad2A[0xAA];
    s16 unkD4;
    s16 unkD6;
    s16 unkD8;
    s16 unkDA;
    s16 unkDC;
    u8 padDE[4];
    s16 unkE2;
    s16 unkE4;
    u8 padE6[4];
    s16 unkEA;
    u8 padEC[0x28];
    s16 unk114;
    s16 unk116;
    s16 unk118;
    s16 unk11A;
    u8 pad11C[8];
    struct Unk80066474 *unk124;
    s16 unk128;
    s16 unk12A;
    s16 unk12C;
    u8 pad12E[2];
    s16 unk130;
    s16 unk132;
} Unk80066474;

extern struct Task *volatile D_801F7D58;
void func_80065110(void);

void func_80066474(void) {
    Unk80066474 *obj = (Unk80066474 *)D_800A317C->vals;
    Unk80066474 *other;
    SVECTOR unused[2];

    if (D_801F7D58 == NULL) {
        obj->unkDC = func_80043C60(-1);
        obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
        obj->unkE2 = func_8001E9DC(20) + 20;
        obj->unkE4 = 0;
        obj->unk28 = 7;
        obj->unk114 = 0;
        obj->unk116 = 0;
        obj->unk118 = 0;
        D_800A317C->func = func_80046030;
    } else {
        other = (Unk80066474 *)D_801F7D58->vals;
        obj->unk128 = 0x180;
        obj->unk124 = other;
        obj->unk12A = (s16)func_8001E9DC(5) * 819;
        obj->unk12C = 0;
        obj->unkDC = other->unkD8;
        obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
        obj->unkD4 = 0;
        obj->unkEA = func_8001E9DC(20) + 50;
        obj->unkDA = 0;
        obj->unk118 = func_8001E9DC(20) + 90;
        obj->unk130 = -1;
        obj->unk132 = -1;
        obj->unk116 = 1;
        obj->unk11A = func_8001E9DC(40) + 280;
        obj->unkE2 = func_8001E9DC(10) + 10;
        D_800A317C->func = func_80065110;
    }
}

void func_800666C4(void);

void func_800665E8(void) {
    Obj80047314 *obj = (Obj80047314 *)D_800A317C->vals;
    s16 *speed = &obj->unk114;
    SVECTOR unused[2];

    if (obj->unk116 >= 0) {
        obj->unk116 += 0x10;
    } else {
        obj->unk116 = 0;
    }
    speed[0] <<= 9;
    speed[9] = 0;
    obj->unk12 = speed[0];
    obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
    obj->unkDA = func_80043D68(obj->unkD6, obj->unkD8, obj->unkD2);
    obj->unkE2 = func_8001E9DC(0x14) + 0x14;
    obj->unkE4 = 0;
    func_80024DA8(obj->unk64, D_8007C550[obj->unkF4], 0, 0x52, 0);
    D_800A317C->func = func_800666C4;
}

typedef struct {
    s16 unk0;
    u8 pad2[0xE];
    s16 unk10;
    s16 unk12;
    s16 unk14;
} Unk800666C4_State;

typedef struct {
    u8 pad0[2];
    s16 unk2;
    u8 pad4[0xE];
    s16 unk12;
    u8 pad14[0x6C];
    s16 unk80;
    u8 pad82[0x82];
    s16 unk104;
    s16 unk106;
    s16 unk108;
    s16 unk10A;
    s16 unk10C;
    s16 unk10E;
    u8 pad110[4];
    Unk800666C4_State state;
} Obj800666C4;

extern void func_80031200();
extern void func_8003146C();

void func_800666C4(void) {
    Obj800666C4 *obj = (Obj800666C4 *)D_800A317C->vals;
    Unk80056ADC *pts = D_801F7D70->unk1C;
    Unk800666C4_State *st = &obj->state;
    s32 best_dist = 0x1000;
    s16 best = -1;
    s32 dist;
    s16 tmp;
    s16 i;

    func_8003E384((Unk80045164 *)obj);
    func_8002A270((Unk8002A35C *)obj, 4);
    func_80031200(obj);
    func_8003146C(obj);
    obj->unk2 = func_80023E80(obj, (s32 *)&tmp, (s32 *)&tmp);
    func_80031320((Unk80045164 *)obj);

    for (i = 0; i < 20; i++) {
        if (D_801C08F8[i] != 0) {
            dist = func_8002A35C((Unk8002A35C *)obj, (Unk8002A35C *)D_801C08F8[i]);
            if (dist < best_dist) {
                tmp = func_80028B04((Unk8002A35C *)D_801C08F8[i], (Unk8002A35C *)obj);
                tmp -= obj->unk12 + obj->unk104;
                tmp = (tmp << 20) >> 20;
                if (ABS(tmp) < obj->unk10A) {
                    tmp = func_80042DD0(obj, D_801C08F8[i], 0);
                    if (tmp != 0) {
                        best = i;
                        best_dist = dist;
                    }
                }
            }
        }
    }

    if (best != -1) {
        st->unk14 = best;
        obj->unk104 = 0;
        obj->unk106 = 0;
        obj->unk108 = 100;
        obj->unk80 = obj->unk104;
        st->unk12 = 3;
    } else if (st->unk12 == 3) {
        st->unk12 = 1;
    }

    switch (st->unk12) {
    case 0:
        if (obj->unk108 != 0) {
            obj->unk108--;
        } else {
            if (obj->unk104 != obj->unk106) {
                obj->unk104 = func_800437C8(obj->unk104, obj->unk106, 0x40);
            } else {
                obj->unk106 = (func_8001E9DC(3) - 1) << 10;
                obj->unk108 = func_8001E9DC(16) + 16;
            }
            obj->unk80 = obj->unk104;
        }
        if (obj->unk10E == 0) {
            tmp = func_80056B8C((Unk8002A35C *)obj, obj->unk10C);
            if (tmp != -1) {
                obj->unk10E = func_8001E9DC(10) + 10;
                st->unk10 = func_80028B04((Unk8002A35C *)&pts->pos[tmp], (Unk8002A35C *)obj);
                st->unk12 = 2;
                obj->unk104 = 0;
                obj->unk106 = 0;
                obj->unk108 = 0x20;
                obj->unk80 = obj->unk104;
            } else if (obj->unk12 != st->unk0) {
                st->unk12 = 1;
            }
        }
        break;
    case 1:
        obj->unk12 = func_80043814(obj->unk12, st->unk0, 0x40);
        if (obj->unk12 == st->unk0) {
            st->unk12 = 0;
        }
        break;
    case 2:
        obj->unk12 = func_80043814(obj->unk12, st->unk10, 0x80);
        if (obj->unk12 == st->unk10) {
            st->unk12 = 0;
        }
        break;
    case 3:
        if (D_801C08F8[st->unk14] != 0) {
            D_800A317C->saved = D_800A317C->func;
            D_800A317C->func = func_80044E9C;
            return;
        }
        st->unk12 = 1;
        break;
    }

    if (obj->unk10E != 0) {
        obj->unk10E--;
    } else {
        obj->unk10E = func_8001E9DC(4);
    }
    func_80049064((Unk80045164 *)obj, -1);
}

extern MATRIX *func_80023450(SVECTOR *r, MATRIX *m);

void func_80066AB0(SVECTOR *rot, SVECTOR *v, SVECTOR *base, SVECTOR *out) {
    VECTOR tmp;

    func_80023450(rot, &D_801FB868);
    ApplyMatrix(&D_801FB868, v, &tmp);
    out->vx = base->vx + tmp.vx;
    out->vy = base->vy + tmp.vy;
    out->vz = base->vz + tmp.vz;
}

extern MATRIX *func_80023660(SVECTOR *r, MATRIX *m);

void func_80066B44(SVECTOR *rot, SVECTOR *v, SVECTOR *base, SVECTOR *out) {
    VECTOR tmp;

    func_80023660(rot, &D_801FB868);
    ApplyMatrix(&D_801FB868, v, &tmp);
    out->vx = base->vx + tmp.vx;
    out->vy = base->vy + tmp.vy;
    out->vz = base->vz + tmp.vz;
}

void func_80066BD8(SVECTOR *rot, SVECTOR *v, SVECTOR *base, SVECTOR *out) {
    VECTOR tmp;

    RotMatrix(rot, &D_801FB868);
    ApplyMatrix(&D_801FB868, v, &tmp);
    out->vx = base->vx + tmp.vx;
    out->vy = base->vy + tmp.vy;
    out->vz = base->vz + tmp.vz;
}

typedef struct {
    u8 pad0[4];
    s32 unk4;
    u8 pad8[0xAC];
    s32 unkB4;
    s32 unkB8;
    s32 unkBC;
    u8 padC0[0x5A];
    s16 unk11A;
} Unk80066C6C;

void func_80066C6C(Unk80066C6C *obj) {
    s32 step;
    s32 limit;

    switch (obj->unk11A) {
    case 2:
    case 3:
        step = 0x300;
        limit = 30;
        obj->unkB8 = obj->unkB4 + 0x10000;
        break;
    case 1:
    case 4:
        step = 0xC00;
        limit = 120;
        obj->unkB8 = obj->unkB4 + 0x30000;
        break;
    default:
        step = 0;
        limit = 0;
        break;
    }
    obj->unk4 += obj->unkBC;
    if (obj->unk4 < obj->unkB8) {
        obj->unkBC = func_800437C8(obj->unkBC, step, limit);
    } else {
        obj->unkBC = func_800437C8(obj->unkBC, -step, limit);
    }
}

// NON_MATCHING: register allocation, sine loads (97 lines)
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1", func_80066D40);
#else
typedef struct {
    SVECTOR pos;
    u8 pad8[8];
    SVECTOR rot;
} Unk80066D40_Model;

typedef struct {
    s32 x, y, z;
    u8 padC[4];
    SVECTOR target;
    u8 pad18[8];
    SVECTOR rot;
    SVECTOR ang;
    SVECTOR vel;
    u8 pad38[8];
    Unk80066D40_Model *model;
    Obj part0;
    u8 pad74[8];
    Obj part1;
    u8 padAC[0x14];
    s32 snd;
    s16 idx;
    u8 padC6[0xA];
    s16 path[32];
    s16 count;
    s16 unk112;
    s16 unk114;
    s16 unk116;
    s16 unk118;
    s16 state;
    s16 unk11C;
    u16 unk11E;
    s16 unk120;
    u8 pad122[6];
    s32 unk128;
    s32 unk12C;
    s32 unk130;
    u8 pad134[8];
    s16 unk13C;
} Unk80066D40;

extern SVECTOR D_800A2BF0;
extern SVECTOR D_800A2BF8;
extern SVECTOR D_800A2C00;
extern s32 D_801D7228;
extern s32 D_801D7238;
extern s16 D_800A347C;
extern s16 D_800A2F14;
extern s16 D_800A3224;
extern s16 D_800A2F74;
extern s16 D_800A32F4;
extern u8 D_800A2A40[];
extern s32 func_80067A30();
extern void func_80066B44(SVECTOR *rot, SVECTOR *v, SVECTOR *base, SVECTOR *out);

void func_80066D40(void) {
    Unk80066D40 *obj = (Unk80066D40 *)D_800A317C->vals;
    Unk80066D40_Model *model = obj->model;
    SVECTOR off = D_800A2BF0;
    SVECTOR unused = D_800A2BF8;
    SVECTOR base = D_800A2C00;
    SVECTOR mv;
    SVECTOR tgt;
    SVECTOR out;
    Unk80032344 m;
    SVECTOR *p;
    char *s;
    s32 a;
    s32 t;
    s32 dist;
    s16 roll;
    s16 d;
    s16 e;
    s16 k;
    s16 c;
    s32 s5;

    m.rot.vx = obj->rot.vx;
    m.rot.vy = obj->rot.vy;
    m.rot.vz = obj->rot.vz + obj->unk114;
    m.pos.vx = obj->x >> 8;
    m.pos.vy = obj->y >> 8;
    m.scale.vx = 0x5FFF;
    m.scale.vy = 0x5FFF;
    m.scale.vz = 0x5FFF;
    m.pos.vz = obj->z >> 8;
    if (obj->state == 3) {
        func_8004379C(obj->path[obj->idx - 1], &tgt);
        p = &tgt;
    } else {
        p = &obj->target;
    }
    a = func_80028B04((Unk8002A35C *)p, (Unk8002A35C *)&m.pos);
    obj->ang.vy = func_80043814(obj->ang.vy, a, 0x10);
    t = ((obj->rot.vy - a) << 20) >> 4;
    roll = -(t >> 18);
    d = roll - obj->unk114;
    if (d < 0) {
        d = -d;
    }
    e = t >> 16;
    obj->unk116 = func_800437C8(obj->unk116, d >> 5, 2);
    obj->unk114 = func_800437C8(obj->unk114, roll, obj->unk116);
    if (e < 0) {
        e = -e;
    }
    obj->unk112 = func_800437C8(obj->unk112, func_800296F8(2, 0x40, e), 4);
    obj->rot.vy = func_80043814(obj->rot.vy, (a << 20) >> 20, obj->unk112);
    dist = func_8002A35C((Unk8002A35C *)&obj->target, (Unk8002A35C *)&m.pos);
    switch (obj->state) {
    case 0:
        if (obj->unk11E & 0x80) {
            func_80053864(0xA0, (D_800A33C4 >> 1) - 0x20, "PART ONE", 0x600, 0x140, D_800A2A40, D_800A2A3C);
            s = "DIE HARD";
        } else {
            s = "DIE HARD TRILOGY";
        }
        func_80053864(0xA0, D_800A33C4 >> 1, s, 0x800, 0x780, D_800A2A40, D_800A2A3C);
        obj->unk11E++;
        if (dist < 0x800) {
            if (++obj->idx == obj->count) {
                obj->idx = 0;
            }
            func_8004379C(obj->path[obj->idx], &obj->target);
            obj->unk11C--;
        }
        obj->vel.vz = func_800437C8(obj->vel.vz, dist > 0xBE8 ? 0x5DC0 : 0x800, 0x200);
        func_80043E14(&obj->ang, &obj->vel, &base, &mv);
        obj->x += mv.vx;
        obj->z += mv.vz;
        if (obj->unk120 != 0) {
            if (obj->unk11C == 0) {
                func_80052E18(8);
                obj->unk120 = 0;
            }
            if (*D_800A32AC != 0 && D_800A347C == 0) {
                D_800A350C->unk178E = 0;
                func_80052E18(7);
                obj->unk120 = 0;
            }
        }
        break;
    case 1:
        if (dist < 0x800) {
            k = obj->idx;
            if (++obj->idx == obj->count) {
                obj->idx = k;
                obj->state = 2;
            }
            func_8004379C(obj->path[obj->idx], &obj->target);
        }
        obj->vel.vz = func_800437C8(obj->vel.vz, dist > 0xBE8 ? 0x5DC0 : 0x800, 0x200);
        func_80043E14(&obj->ang, &obj->vel, &base, &mv);
        obj->x += mv.vx;
        obj->z += mv.vz;
        break;
    case 2:
        if (dist < 0x80) {
            obj->state = 3;
            obj->unk118 = 500;
        } else {
            obj->vel.vz = func_800437C8(obj->vel.vz, 0x800, 0x100);
            func_80043E14(&obj->ang, &obj->vel, &base, &mv);
            obj->x += mv.vx;
            obj->z += mv.vz;
        }
        break;
    case 3:
        if (D_800A2F74 == 0 && D_800A32F4 == 0) {
            obj->unk118 = 0;
            obj->state = 4;
            obj->idx--;
            func_8004379C(obj->path[obj->idx], &obj->target);
        }
        obj->vel.vz = func_800437C8(obj->vel.vz, 0, 0x100);
        obj->unk114 = func_800437C8(obj->unk114, 0, 8);
        obj->x = func_800437C8(obj->x, obj->target.vx << 8, 0x100);
        obj->x = func_800437C8(obj->z, obj->target.vz << 8, 0x100);
        break;
    case 4:
        if (dist < 0x800) {
            if (--obj->idx < 0) {
                func_80050358(obj->snd);
                obj->unk13C = -1;
                func_80021554();
                return;
            }
            func_8004379C(obj->path[obj->idx], &obj->target);
        }
        obj->vel.vz = func_800437C8(obj->vel.vz, dist > 0xBE8 ? 0x5DC0 : 0x800, 0x200);
        func_80043E14(&obj->ang, &obj->vel, &base, &mv);
        obj->x += mv.vx;
        obj->z += mv.vz;
        break;
    }
    m.data = (u8 *)D_801D7228;
    model->pos.vx = m.pos.vx;
    model->pos.vy = m.pos.vy;
    model->pos.vz = m.pos.vz;
    model->rot.vx = m.rot.vx;
    model->rot.vy = m.rot.vy;
    model->rot.vz = m.rot.vz;
    m.rot.vy = -m.rot.vy;
    if (obj->unk13C == 0) {
        D_800A2F14 = -1;
        D_800A3224 = -1;
        m.pos.vy += 0x700;
        func_80032344(&m, 2);
        m.pos.vy -= 0x700;
    }
    m.rot.vy = -m.rot.vy;
    func_80066B44(&m.rot, &off, &m.pos, &out);
    m.rot.vx = 0;
    if (obj->unk13C == 0) {
        func_80067A30(D_801D7238, &out, &m.rot);
    }
    func_80066C6C((Unk80066C6C *)obj);
    a = obj->rot.vy;
    obj->part0.fA = obj->part1.fA = -a;
    c = D_800854C0[(-a + 0x400) & 0xFFF];
    obj->part0.x = m.pos.vx + (D_800854C0[obj->part1.fA & 0xFFF] >> 5);
    obj->part0.y = m.pos.vy + 0x100;
    obj->part0.z = m.pos.vz + (c >> 5);
    func_80042538(&obj->part0);
    s5 = D_800854C0[obj->part1.fA & 0xFFF] * 5;
    c = D_800854C0[(obj->part1.fA + 0x400) & 0xFFF];
    obj->part1.x = m.pos.vx - (s5 >> 3);
    obj->part1.y = m.pos.vy + 0x348;
    obj->part1.z = m.pos.vz - ((c * 5) >> 3);
    func_80042538(&obj->part1);
    if (obj->unk13C == 0) {
        obj->unk128 = func_80050974(&m.pos, 0x2000);
        obj->unk12C = func_800508F0(&m.pos);
        if (obj->unk128 < 0x800) {
            obj->unk128 = 0x800;
        }
        if (obj->state == 3) {
            obj->unk130 = func_800437C8(obj->unk130, 0x400, 8);
        } else {
            obj->unk130 = func_800437C8(obj->unk130, 0x800, 0x20);
        }
        func_80050288(obj->snd, obj->unk130);
        func_80050158(obj->snd, obj->unk128, obj->unk12C);
    }
}
#endif

#ifndef NON_MATCHING
INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", jtbl_8007B550);
#endif

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007B564);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007B574);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2BF0);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2BF8);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2C00);

u8 D_800A2C08 = 0;

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2C0C);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2C10);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2C18);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2C20);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2C28);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2C30);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2C38);

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u8 pad6[2];
    s16 unk8;
    s16 unkA;
    s16 unkC;
    u8 padE[0xA];
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    u8 pad24[6];
    s16 unk2A;
    s16 unk2C;
    u8 pad2E[0xA];
} Unk80067670_Sub;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    u8 padC[4];
    SVECTOR unk10;
    u8 pad18[2];
    s16 unk1A;
    u8 pad1C[4];
    s16 unk20;
    s16 unk22;
    s16 unk24;
    u8 pad26[2];
    s16 unk28;
    s16 unk2A;
    s16 unk2C;
    u8 pad2E[2];
    s16 unk30;
    s16 unk32;
    s16 unk34;
    u8 pad36[0xA];
    void *unk40;
    Unk80067670_Sub a;
    Unk80067670_Sub b;
    s32 unkB4;
    s32 unkB8;
    s32 unkBC;
    s32 unkC0;
    s16 unkC4;
    u8 padC6[6];
    s16 unkCC;
    s16 unkCE;
    s16 path[32];
    s16 count;
    s16 unk112;
    s16 unk114;
    s16 unk116;
    u8 pad118[2];
    s16 unk11A;
    s16 unk11C;
    s16 unk11E;
    s16 unk120;
    u8 pad122[2];
    s32 params[6];
    s16 unk13C;
} Unk80067670;

typedef struct {
    u8 pad0[0x114];
    s16 unk114[0x12];
} Unk80067670_Player;

typedef struct {
    u8 pad0[0xC];
    u16 unkC;
} Unk80067670_Arg;

extern s16 D_800A34F8;
extern void func_80066D40();
extern void func_80067A28();

extern Unk8003BA6C_Task *D_801F7D78;

void func_80067670(Unk80067670_Arg *arg) {
    s16 *ps = ((Unk80067670_Player *)D_801F7D44->vals)->unk114;
    Unk8003BA6C_Task *task;
    Unk80067670 *d;
    Unk80045164 *e;
    SVECTOR v;
    s32 tmp;
    u8 *src;
    s16 i;
    s16 j;
    s16 start;

    task = func_80021264(func_80066D40, 1, 0x140);
    if (task == NULL) {
        return;
    }
    task->unk28 = 0xFF;
    task->unk29 = 0x80;
    task->unk2A = 0;
    d = (Unk80067670 *)task->data;
    task = func_80021264(func_80067A28, 1, 0x164);
    if (task == NULL) {
        return;
    }
    D_801F7D78 = task;
    e = *(Unk80045164 **)((u8 *)task + 0x1C);
    e->unk28 = -1;
    e->unk62 = func_8003D890(e);
    d->unk40 = e;
    i = arg->unkC * 2;
    src = D_800A32EC;
    src += ((s32 *)D_800A32EC)[i++];
    d->count = ((s32 *)D_800A32EC)[i];
    if (D_800A329C != 0) {
        start = 0;
    } else {
        start = d->count - 3;
    }
    for (j = 0; j < ((s32 *)D_800A32EC)[i]; j++) {
        d->path[j] = *src++;
    }
    func_8004379C(d->path[start], &v);
    d->unk0 = v.vx << 8;
    d->unk8 = v.vz << 8;
    func_8004379C(d->path[start + 1], &d->unk10);
    d->unkC4 = start + 1;
    d->unk20 = 0;
    d->unk22 = func_80028B04((Unk8002A35C *)&d->unk10, (Unk8002A35C *)&v);
    d->unk24 = 0;
    func_8004379C(d->path[d->count - 1], &v);
    d->unkB4 = (s16)func_80023E80(&v, &tmp, &tmp) << 8;
    d->unkB8 = d->unk4 = d->unkB4 + 0x80000;
    d->unkCC = 0;
    d->unkBC = 0;
    d->unkCE = 0xC00;
    d->unk30 = 0;
    d->unk32 = 0;
    d->unk34 = 0;
    d->unk28 = 0;
    d->unk2A = 0;
    d->unk2C = 0;
    d->unk112 = 0;
    d->unk114 = 0;
    d->unk116 = 0;
    d->unk13C = 0;
    if (D_800A329C != 0 && D_800A30C4 == 0) {
        d->unk11A = 0;
        d->unk11C = 0x708;
        d->unk11E = 0;
        d->unk120 = -1;
        d->unk13C = -1;
        d->unk11C = d->count + 2;
        D_800A3174 = -1;
        D_800A30C4 = -1;
        D_800A34F8 = 0x600;
        D_800A3574 = e->unk62;
        ps[0x11] = 0x100;
    } else {
        d->unk11A = 1;
    }
    d->a.x = d->unk0;
    d->a.y = d->unk4 + 0x100;
    d->a.z = d->unk8;
    d->a.unk8 = 0;
    d->a.unkA = d->unk1A;
    d->a.unkC = 0;
    d->a.unk2A = 0;
    d->a.unk2C = 0;
    d->a.unk18 = 0x280;
    d->a.unk1C = 0x400;
    d->a.unk20 = 0x5C8;
    d->b.x = d->unk0;
    d->b.y = d->unk4 + 0x100;
    d->b.z = d->unk8;
    d->b.unk8 = 0;
    d->b.unkA = d->unk1A;
    d->b.unkC = 0;
    d->b.unk2A = 0;
    d->b.unk2C = 0;
    d->b.unk18 = 0x100;
    d->b.unk1C = 0x200;
    d->b.unk20 = 0x600;
    if (d->unk13C == 0) {
        d->params[0] = 0x3E;
        d->params[1] = 0x3FFF;
        d->params[2] = 0;
        d->params[3] = 0x400;
        d->params[4] = 0;
        d->params[5] = 0;
        d->unkC0 = func_8004FB78(d->params);
    }
}

void func_80067A28(void) {
}

typedef struct {
    u8 pad0[0x12];
    u16 type;
} Unk80067A30_Prim;

typedef struct {
    s16 x, y, z;
    char pad6[2];
    s16 rx, ry, rz;
    char padE[0xA];
    s32 sx, sy, sz;
} Unk80067A30_Obj;

extern VECTOR D_8007B564;
extern SVECTOR D_800A3194;
extern Unk80067A30_Obj D_800A8000;
extern s32 D_800A30DC;
extern void (*D_8008009C[])(Unk80067A30_Prim *);

s32 func_80067A30(Unk80067A30_Prim *p, SVECTOR *pos, SVECTOR *ang) {
    s16 sxy[2];
    VECTOR scale = D_8007B564;
    MATRIX m;
    SVECTOR rot;
    s16 z;

    PushMatrix();
    D_800A349C.vx = pos->vx - D_800A3194.vx;
    D_800A349C.vy = pos->vy - D_800A3194.vy;
    D_800A349C.vz = pos->vz - D_800A3194.vz;
    ApplyMatrix(&D_801C0B64, &D_800A349C, &D_801C1EC4);
    rot.vx = 0;
    rot.vz = 0;
    rot.vy = D_800A30DC * 500;
    D_800A8000.x = pos->vx;
    D_800A8000.y = pos->vy - 0x40;
    D_800A8000.z = pos->vz;
    D_800A8000.rx = 0;
    D_800A8000.ry = -rot.vy;
    D_800A8000.rz = 0;
    D_800A8000.sx = 0x800;
    D_800A8000.sy = 0x80;
    D_800A8000.sz = 0x800;
    func_80042538((Obj *)&D_800A8000);
    func_80023660(ang, &m);
    MulMatrix2(&D_801C0B64, &m);
    func_8002384C(&rot, &D_801FB868);
    MulMatrix2(&m, &D_801FB868);
    ScaleMatrix(&D_801FB868, &scale);
    SetRotMatrix(&D_801FB868);
    func_80070C9C(&D_801FB868, &D_801C1EC4);
    SetTransMatrix(&D_801FB868);
    z = RotTransPers((SVECTOR *)&D_800A2A10, (s32 *)sxy, &D_800A2EFC, &D_800A3394) >> 1;
    if ((D_800A3394 & ~0x1FFF) || z < 0x20 || z >= 0x980 || sxy[0] < -0x50 || sxy[0] > 0x190 || sxy[1] < -0x50 || sxy[1] > 0x190) {
        PopMatrix();
        return -1;
    }
    p = (Unk80067A30_Prim *)((u8 *)p + 8);
    do {
        D_8008009C[p->type & 0x1F](p);
    } while (!(p++->type & 0x80));
    PopMatrix();
    return 0;
}

extern s16 D_801C1ED4[];

void func_80067D08(s16 i) {
    D_801C1ED4[i] = -1;
}

void func_80067D28(s16 i) {
    D_801C1ED4[i] = D_801C1ED4[i] == 0;
}

extern s16 D_8007C582;
extern s16 D_8007C552;

void func_80067D50(void) {
    s16 *p = &D_8007C582;

    if (*p == 11) {
        *p = 0x2E;
        D_8007C552 = 0x29;
    } else {
        *p = 11;
        D_8007C552 = 0;
    }
}

void func_80067D98(void) {
    s16 *p = &D_801C1EF6;

    if (*p == 0) {
        *p = 0x400;
    } else if (*p == 0x400) {
        *p = -0x180;
    } else {
        *p = 0;
    }
}

extern s16 D_801C1EF8;

void func_80067DD8(void) {
    s16 *p = &D_801C1EF8;
    s16 v = ++*p;

    if (v >= 7) {
        *p = 1;
    } else if (v == 1) {
        *p = 2;
    }
}

extern u8 D_800A2C08;
extern u8 D_800A7FF0[];

void func_80067E20(void) {
    s16 i;

    for (i = 0; i < 16; i++) {
        D_800A7FF0[i] = 0;
    }
    D_800A2C08 = 0;
}

void func_80067E60(u8 c) {
    D_800A2C08 = (D_800A2C08 + 1) % 16;
    D_800A7FF0[D_800A2C08] = c;
}

typedef struct {
    u8 code[16];
    void (*func)(s16 arg);
    s16 arg;
} Unk80085388;

extern Unk80085388 D_80085388[];

s32 func_80067EA0(void) {
    s16 pad = D_800A343C[0];
    s16 hit = 0;
    s16 i, j, k;

    if (!(D_800A32AC[0] & 2)) {
        return 0;
    }
    if (pad & 0xF0) {
        if (pad & 0x10) {
            func_80067E60('A');
        } else if (pad & 0x80) {
            func_80067E60('E');
        } else if (pad & 0x20) {
            func_80067E60('O');
        } else if (pad & 0x40) {
            func_80067E60('X');
        }
        hit = -1;
    }
    if (pad & 0xF000) {
        if (pad & 0x1000) {
            func_80067E60('U');
        } else if (pad & 0x4000) {
            func_80067E60('D');
        } else if (pad & 0x8000) {
            func_80067E60('L');
        } else if (pad & 0x2000) {
            func_80067E60('R');
        }
        hit = -1;
    }
    if (hit == 0) {
        return 0;
    }
    i = 0;
    while (1) {
        k = D_800A2C08;
        if (D_80085388[i].code[0] == 0) {
            return 0;
        }
        for (j = 0; j < 16; j++) {
            if (D_80085388[i].code[j] == 0) {
                D_80085388[i].func(D_80085388[i].arg);
                return -1;
            }
            if (D_80085388[i].code[j] != D_800A7FF0[k]) {
                break;
            }
            k = (k - 1) % 16;
        }
        i++;
    }
}

typedef struct {
    u8 pad0[0x18];
    void *unk18;
    u8 pad1C[0x20];
    s16 unk3C;
    s16 unk3E;
    s16 unk40;
    s16 unk42;
    s16 unk44;
    s16 pad46;
    s16 unk48;
} Unk800683E4;

extern s16 D_800A34FC;
extern s16 D_800A303C;
extern s16 D_800A2FFC;
extern s16 D_800A30CC;
extern s16 D_800A329C;
extern char D_8007B574[];
extern void func_80052E18(s32);
extern void func_80055EEC(MenuObj *, s16, s16, s16);
extern s16 func_8005543C(void *, s32);

void func_800680A4(void) {
    Unk800683E4 *data = (Unk800683E4 *)D_800A317C->vals;
    u16 c = 0;
    s16 hold;
    s16 draw;
    s16 text;
    s16 on;
    Unk80052E88_Prim *p;
    s16 h;

    if (D_800A350C->unk178E != 0 && D_800A32AC[0] != 0) {
        D_800A350C->unk178E = 0;
    }
    hold = 0;
    draw = 0;
    on = -1;
    switch (data->unk3C) {
    case 0:
        if (D_800A34FC == 3) {
            data->unk3C++;
            data->unk40 = 0xFF;
            data->unk42 = 0;
            draw = on;
        }
        c = 0xFF;
        break;
    case 1:
        func_80052930(0, -1);
        c = 0xFF;
        draw = on;
        data->unk3C++;
        break;
    case 2:
        data->unk40 -= 8;
        draw = on;
        if (data->unk40 < 0) {
            data->unk40 = 0;
            data->unk3C++;
        }
        c = data->unk40;
        break;
    case 3:
        if (D_800A33EC != 0 || data->unk44 == 0) {
            D_800A30CC = 15;
            D_800A329C = on;
            if (D_800A303C != 0) {
                D_800A2FFC = on;
            }
            func_80052E18(3);
            data->unk3C++;
        } else {
            data->unk44--;
            hold = on;
        }
        break;
    }
    text = on;
    if (text) {
        func_80053864(160, 105, D_8007B574, 0xA28, 0x800, D_800A2A40, D_800A2A3C);
    }
    if (hold) {
        func_80055EEC(data, 0, 0, 0);
    }
    func_8005543C(data, 0);
    if (draw) {
        p = D_800A3374;
        h = D_800A33C4;
        p->r0 = c;
        p->g0 = c;
        p->b0 = c;
        setlen(p, 5);
        setcode(p, 0x2A);
        p->x0 = p->x2 = 0;
        p->y0 = p->y1 = 0;
        p->x1 = p->x3 = 320;
        p->y2 = p->y3 = h;
        addPrim(D_800A32E4 + 0x9FE, p);
        p++;
        SetDrawMode((DR_MODE *)p, 1, 1, GetTPage(0, 2, 0, 0x100), NULL);
        addPrim(D_800A32E4 + 0x9FE, (DR_MODE *)p);
        D_800A3374 = (DR_MODE *)p + 1;
    }
}

extern u8 D_80087A88[];
extern u8 D_80087B98[];
extern s16 D_801F97BC;
extern s16 D_800A34FC;
extern s16 D_800A34BC;
extern void func_800680A4(void);
extern void func_80054FEC();

void func_800683E4(void) {
    Unk800683E4 *data;

    if (D_800A2F0C != 13) {
        func_80021698(15);
    }
    D_800A30CC = 1;
    D_800A329C = 0;
    data = (Unk800683E4 *)func_80021264(func_800680A4, 1, 0x4C)->data;
    if (D_800A350C->players[D_800A350C->unk1780].unk4) {
        data->unk18 = D_80087B98;
    } else {
        data->unk18 = D_80087A88;
    }
    func_80054FEC(data);
    D_801F97BC = 0;
    data->unk44 = 600;
    if (D_800A2F0C == 13) {
        D_800A34FC = 0;
        data->unk3C = 0;
        if (D_800A333C) {
            data->unk48 = 10;
        } else {
            data->unk48 = 11;
        }
    } else {
        data->unk3C = 2;
        data->unk48 = 2;
        data->unk40 = 0xFF;
        func_80052930(0, -1);
        if (!D_800A34BC) {
            data->unk44 = 0;
        }
    }
    D_800A2F0C = 12;
    data->unk3E = 0;
    D_801D2068.unk2E.unk6 = 0;
}

typedef struct {
    u8 pad0[0x3C];
    s16 state;
} Unk80068540;

extern s16 D_800A315C;
extern s16 D_800A2EF0;
extern s16 D_800A2F14;
extern s16 D_800A303C;
extern s16 D_800A2FFC;
extern s16 D_800A30CC;
extern void func_80052E18(s32);
extern void func_80068DD0(void);

void func_80068540(void) {
    Unk80068540 *d = (Unk80068540 *)D_800A317C->vals;

    D_800A315C = -1;
    D_800A2EF0 = 0;
    D_800A2F14 = 0;
    d->state = 5;
    if (D_800A307C == 0) {
        if (D_800A303C != 0) {
            D_800A2FFC = -1;
        }
        func_80052E18(3);
    } else {
        D_800A307C = 0;
        func_80052E18(4);
        D_800A33F4 = D_800A307C - 1;
    }
    D_800A30CC = 15;
    func_80068DD0();
}

void func_800685FC(void) {
    struct Player *p = &D_800A350C->players[D_800A350C->unk1780];

    D_800A315C = 0;
    ((Unk80068540 *)D_800A317C->vals)->state = 5;
    switch (D_800A307C) {
    case 3:
    case 8:
    case 13:
    case 18:
    case 22:
        D_800A2EF0 = -1;
        D_800A2F14 = -1;
        break;
    default:
        D_800A2EF0 = 0;
        D_800A2F14 = 0;
        break;
    }
    if (D_800A307C == p->unk4) {
        if (D_800A303C != 0) {
            D_800A2FFC = -1;
        }
        func_80052E18(3);
    } else {
        D_800A307C = p->unk4;
        func_80052E18(4);
        D_800A33F4 = D_800A307C - 1;
    }
    D_801D2068.unk0[0] = p->unk8 + ((p->unkA & 0xFFF) << 16);
    D_801D2068.unk8[0] = 0;
    D_801D2068.unk8[1] = 0;
    D_801D2068.unk8[2] = 0;
    D_801D2068.unk8[3] = 0;
    D_801D2068.unk2E.unkC = 12;
    D_801D2068.unk2E.unk8 = p->unk6 & 7;
    if (D_801D2068.unk2E.unk8 == 1) {
        D_801D2068.unk2E.unkA = 15;
    } else {
        D_801D2068.unk2E.unkA = 30;
    }
    D_801D2068.unk2E.unk0 = p->unk7 & 7;
    D_801D2068.unk2E.unk6 = p->unk3 & 7;
    D_801D2068.unk2E.unk10 = p->unk3 >> 3;
    D_801D2068.unk2E.unk12 = p->unk6 >> 3;
    D_801D2068.unk2E.unk14 = p->unk7 >> 3;
    D_800A2F2C = p->unk294;
    D_800A2F74 = p->unk296;
    D_801D2068.unk2E.unkA = p->unk298;
    D_800A30CC = 15;
    if (p->unkA & 0x8000) {
        D_801D2068.unk2E.unk6 += 8;
    }
    if (p->unkA & 0x4000) {
        D_801D2068.unk2E.unk10 += 0x20;
    }
    if (p->unkA & 0x2000) {
        D_801D2068.unk2E.unk12 += 0x20;
    }
    if (p->unkA & 0x1000) {
        D_801D2068.unk2E.unk14 += 0x20;
    }
    func_80068DD0();
}

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007B5D4);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007B5E0);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007B5FC);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007B618);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007B634);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007B650);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007B668);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007B674);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007B684);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007B690);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007B6A8);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007B6C4);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007B6DC);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007B6FC);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007B708);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007B714);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007B724);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007B758);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007B774);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007B790);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007B7AC);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007B7BC);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007B7D4);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007B7E4);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007B7FC);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007B80C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007B824);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007B830);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007B83C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007B858);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007B874);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007B880);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007B88C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007B8C0);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007B8E0);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007B8F4);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007B90C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007B938);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007B94C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007B968);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007B97C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007B990);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007B99C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007B9B0);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007B9B4);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007B9C0);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007B9CC);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007B9D8);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007B9E4);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007B9FC);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BA14);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BA28);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BA40);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BA5C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BA74);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BAA8);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BAC0);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BAD0);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BAEC);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BB00);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BB18);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BB20);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BB2C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BB38);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BB44);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BB50);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BB5C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BB68);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BB74);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BB78);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BB84);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BB94);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BBA0);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BBA8);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BBB4);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BBC0);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BBC8);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BBD4);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BBE0);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BBEC);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BBF8);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BC00);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BC0C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BC14);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BC1C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BC28);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BC30);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BC3C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BC48);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BC54);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BC5C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BC6C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BC88);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BC94);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BCB0);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BCC4);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", jtbl_8007BCD0);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BCE4);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BCEC);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BCF8);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BD00);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BD10);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BD18);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BD4C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BD58);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BD64);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BD70);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BD8C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BDA4);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BDC0);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BDE0);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BDEC);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BDFC);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BE28);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BE30);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BE60);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BE84);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BEA4);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BEB8);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BEDC);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BEFC);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BF18);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BF1C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BF20);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BF3C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BF5C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BF74);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BF8C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BFA0);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BFB8);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BFC8);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BFD8);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007BFEC);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", jtbl_8007C000);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", jtbl_8007C020);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", jtbl_8007C040);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", jtbl_8007C060);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007C080);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007C09C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007C0AC);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007C0BC);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007C0E4);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007C11C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007C12C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007C140);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", jtbl_8007C154);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007C208);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007C20C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007C230);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007C234);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007C23C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007C240);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007C244);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007C250);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007C254);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007C268);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007C270);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007C394);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007C3BC);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007C3CC);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007C42C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007C434);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007C450);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007C4FC);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007C500);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007C550);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007C560);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007C570);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007C580);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007C590);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007C6F0);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007C730);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007C734);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007F528);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007F9A8);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007FB14);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007FC48);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007FDB4);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007FF40);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007FF9C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8007FFB4);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80080000);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008001C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008008C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008009C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008011C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80080254);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008041C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80080420);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80080424);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_800804BC);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_800804C0);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_800804C4);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008055C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80080574);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80080594);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80080598);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80080614);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80080618);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008065C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80080660);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_800806BC);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_800806C0);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_800806C4);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_800806C8);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008073C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80080740);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80080744);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80080748);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_800807BC);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_800807C4);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_800807D4);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_800807D8);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80080994);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_800809E4);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80080A18);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80080A4C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80080A50);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80080A54);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80080AEC);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80080AF0);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80080AF4);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80080B8C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80080BB8);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80080C38);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80080CB8);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80080CD8);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80080D38);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80080DA0);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80080DB0);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80080E30);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80080E68);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80080E78);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80080E88);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80080EF4);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80080F24);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80084B64);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80084C74);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80084D84);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80084DD0);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80084E94);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80084FA4);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_800850B4);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_800851C4);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_800851C8);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008523C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80085250);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80085254);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_800852B0);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80085370);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80085388);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80085398);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008539C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_800854C0);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_800874C0);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80087A88);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80087B98);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80087CA8);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_800896A8);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008A708);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008A808);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008A828);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008A868);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008A8E8);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008A968);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008A9E8);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008AA08);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008AB18);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008AC28);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008AD38);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008AE48);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008AF58);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008B068);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008B178);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008B288);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008B294);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008B2A4);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008B2B4);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008B2C4);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008B2D0);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008B2DC);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008B2E8);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008B2F4);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008B304);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008B314);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008B324);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008B330);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008B33C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008B348);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008B354);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008B360);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008B36C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008B378);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008B37C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008B380);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008B39C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008B3A0);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008B3A4);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008B3A8);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008B3AC);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008B3B0);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008B3B4);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008B3B8);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008B3E4);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008B3E8);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008B3F0);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008C41C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008C43C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008C440);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008C444);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008C448);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008C44C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008C450);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008C470);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008C474);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008C478);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008C47C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008C49C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008C4A0);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008C4A4);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008C4E4);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008C4E8);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008C4EC);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008C4F0);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008C4F4);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008C4F8);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008C4FC);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008C558);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008C55C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008C560);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008C564);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008C568);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008C56C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008C580);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008C594);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008C59C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008C5A0);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008C5A4);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008C5A8);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008C5BC);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008C5C0);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008C5C4);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008C5C8);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008C5CC);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008C5D0);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008C5D4);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008C5D8);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008C5DC);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008C5E0);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008C5E4);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008C5E8);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008C5F0);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008C5F4);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008C5F8);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008C5FC);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008C600);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008C604);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008C608);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008C60C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008C61C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008C79C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008C7A8);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008C7AC);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008CA2C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8008CAAC);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80090ABC);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80090B3C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80090B40);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80090B48);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80090B4C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80090B50);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80090B54);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80090B58);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80090B5C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80090B60);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80090BE0);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80090C00);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80090C80);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80090D00);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80090D80);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80090DE4);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80090E00);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80090E04);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80090E08);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80090E0C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80090E10);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80090E14);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80090E18);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80090E1C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80090E34);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80090E38);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80090E3C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80090E40);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80090E44);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80090E48);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80090E4C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80090E50);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80090E54);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80090E58);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80090E5C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80090E60);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80090E64);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80090E68);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80090E6C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80090E70);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80090E74);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80090E78);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80090E7C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80090E90);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80090E9C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80090F00);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80090F08);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80090F0C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80090F10);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80090F14);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80090F18);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80090F1C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80090F20);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80090F30);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80090F48);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80090F50);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80090F54);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80090F58);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80090F5C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80090F60);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80090F68);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80090F6C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80090F70);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80090F74);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80090F78);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80090FA8);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80090FAC);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80090FB0);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_800913B0);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_800913B4);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_800913B8);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_800913BC);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_800913C0);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_800913C4);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_800913C8);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_800913CC);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_800913D0);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_800913D4);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_800913D8);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_800913DC);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_800913E0);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_800913E4);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_800913E8);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_800913EC);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_800913F0);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_800913F4);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_800913F8);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80091408);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8009140C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80091410);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80091414);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80091418);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8009141C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80091420);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80091470);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80091718);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_8009189C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_800918A0);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_800918E0);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80091920);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_80091924);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_800919A4);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_800919A8);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_800919AC);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_800919B0);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_800919B4);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_800919B8);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_800919D4);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_800919D8);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_800919DC);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_800921E0);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_800A21E0);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1", D_800A29E0);

typedef struct {
    u8 pad0[0x3C];
    s16 timer;
} Unk800688DC;

void func_800688DC(void);

void func_800688B4(void) {
    ((Unk800688DC *)D_800A317C->vals)->timer = 5;
    D_800A317C->func = func_800688DC;
}

extern u8 D_800A2A48[];
extern char D_800A2C10[];
extern int VSync(int mode);
extern void StopPAD(void);
extern void func_8001FDE4(void);
extern void func_800206CC(void);
extern void func_80076F04(void);
extern void func_8006B188(s16);

extern s16 D_800A34BC;
extern void func_80052DB8(void);

void func_800688DC(void) {
    s16 *timer = &((Unk800688DC *)D_800A317C->vals)->timer;

    if (*timer != 0) {
        (*timer)--;
        func_80053864(160, D_800A33C4 >> 1, D_800A2C10, 0x800, 0x400, D_800A2A30, D_800A2A48);
    } else {
        if (D_800A34BC != 0) {
            func_80052DB8();
        }
        func_8001FDE4();
        DrawSync(0);
        VSync(0);
        StopPAD();
        func_80076F04();
        func_800206CC();
        func_8006B188(1);
    }
}

extern void (*D_8008008C[])(Unk800584A4 *, s32, s32);

void func_800689BC(void) {
    Unk8003BFA8_Entry *e = (Unk8003BFA8_Entry *)D_800A3474;
    Unk800584A4 *p;
    s16 v;
    s32 hi;
    s32 lo;
    s16 i;

    for (i = 0; i < D_800A2F6C; e++, i++) {
        if ((e->used &= 0x3F) == 0 && e->timer != 1) {
            e->timer /= 30;
        }
    }
    for (i = 0; i < D_800A31DC; i++) {
        D_800A3084[i].unkE[0] = 0;
        D_800A3084[i].unkE[1] = 0;
        D_800A3084[i].unkE[2] = 0;
        D_800A3084[i].unkE[3] = 0;
    }
    func_80058788();
    for (i = 0; i < D_800A3074; i++) {
        p = &D_800A3564[i];
        v = p->unk28;
        if (v != -1) {
            hi = (v >> 8) & 0xFF;
            lo = v & 0xFF;
            if (hi >= 0x30) {
                D_8008008C[hi](p, hi, lo);
            }
            D_800A3564[i].unk2A = -1;
            D_800A3564[i].unkA6 = 0;
        }
    }
}

void func_80068BA4(void) {
    s32 *timer = (s32 *)D_800A317C->vals;

    if (*timer != 0) {
        (*timer)--;
        func_80053864(160, D_800A33C4 >> 1, D_800A2C10, 0x800, 0x400, D_800A2A30, D_800A2A48);
    } else {
        if (D_800A34BC != 0) {
            func_80052DB8();
        }
        func_8001FDE4();
        DrawSync(0);
        VSync(0);
        StopPAD();
        func_80076F04();
        func_800206CC();
        func_8006B188(1);
    }
}

void func_80068C80(void) {
    Unk8003BA6C_Task *task;

    func_80021698(15);
    task = func_80021264(func_80068BA4, 1, 4);
    if (task != NULL) {
        *(s32 *)task->data = 0x11;
    }
}

void func_80068CC8(void) {
    s32 *timer = (s32 *)D_800A317C->vals;

    if (*timer != 0) {
        (*timer)--;
        func_80053864(160, D_800A33C4 >> 1, D_800A2C10, 0x800, 0x400, D_800A2A30, D_800A2A48);
    } else {
        func_8001FDE4();
        DrawSync(0);
        VSync(0);
        StopPAD();
        func_80076F04();
        func_800206CC();
        func_8006B188(5);
    }
}

void func_80068D88(void) {
    Unk8003BA6C_Task *task;

    func_80021698(15);
    task = func_80021264(func_80068CC8, 1, 4);
    if (task != NULL) {
        *(s32 *)task->data = 0x11;
    }
}

extern s16 D_801C1ED4[];
extern s16 D_801C1ED6;
extern s16 D_801C1ED8;
extern s16 D_801C1EDA;
extern s16 D_801C1EDC;
extern s16 D_801C1EDE;
extern s16 D_801C1EE4;
extern s16 D_801C1EE6;
extern s16 D_801C1EE8;
extern s16 D_801C1EEA;
extern s16 D_801C1EEC;
extern s16 D_801C1EEE;
extern s16 D_801C1EF2;
extern s16 D_801C1EF4;
extern s16 D_801C1EF6;
extern s16 D_801C1EF8;
extern s16 D_801C1EFA;
extern s16 D_801C1EFC;
extern s16 D_801C1F00;
extern s16 D_801C1F02;

void func_80068DD0(void) {
    D_801C1ED4[0] = 0;
    D_801C1ED6 = 0;
    D_801C1ED8 = 0;
    D_801C1EDA = 0;
    D_801C1EDC = 0;
    D_801C1EDE = 0;
    D_801C1EE4 = 0;
    D_801C1EE6 = 0;
    D_801C1EE8 = 0;
    D_801C1EEA = 0;
    D_801C1EEC = 0;
    D_801C1EEE = 0;
    D_801C1EF2 = 0;
    D_801C1EF4 = 0;
    D_801C1EF6 = 0;
    D_801C1EF8 = 0;
    D_801C1EFA = 0;
    D_801C1EFC = 0;
    D_801C1EFE = 0;
    D_801C1F00 = 0;
    D_801C1F02 = 0;
}

MATRIX *func_80068E80(SVECTOR *rot, MATRIX *m) {
    u16 ax, ay, az;
    s16 cx, sx, cy, sy, cz, sz;
    s32 sxsy, sxcy;

    ax = rot->vx;
    ay = rot->vy;
    sx = D_800854C0[ax & 0xFFF];
    sy = D_800854C0[ay & 0xFFF];
    sxsy = sx * sy;
    cy = D_800854C0[(ay + 0x400) & 0xFFF];
    sxcy = sx * cy;
    az = rot->vz;
    cz = D_800854C0[(az + 0x400) & 0xFFF];
    sz = D_800854C0[az & 0xFFF];
    cx = D_800854C0[(ax + 0x400) & 0xFFF];
    m->m[0][0] = -((cy * cz + (s16)(sxsy >> 12) * sz) >> 12);
    m->m[0][1] = -((-cx * sz) >> 12);
    m->m[0][2] = -((-sy * cz + (s16)(sxcy >> 12) * sz) >> 12);
    m->m[1][0] = -((cy * sz - (s16)(sxsy >> 12) * cz) >> 12);
    m->m[1][1] = -((cx * cz) >> 12);
    m->m[1][2] = -((-sy * sz - (s16)(sxcy >> 12) * cz) >> 12);
    m->m[2][1] = sx;
    m->m[2][0] = (u32)(cx * sy) >> 12;
    m->m[2][2] = (u32)(cx * cy) >> 12;
    return m;
}

extern MATRIX *func_80068E80(SVECTOR *r, MATRIX *m);

void func_80069098(SVECTOR *rot, SVECTOR *v, SVECTOR *base, SVECTOR *out) {
    VECTOR tmp;

    func_80068E80(rot, &D_801FB868);
    ApplyMatrix(&D_801FB868, v, &tmp);
    out->vx = base->vx + tmp.vx;
    out->vy = base->vy + tmp.vy;
    out->vz = base->vz + tmp.vz;
}

extern SVECTOR D_800A2FC4;
extern SVECTOR D_800A3194;
extern SVECTOR D_800A349C;
extern VECTOR D_801C1EC4;
extern MATRIX *func_80070C9C(MATRIX *m, VECTOR *v);

void func_8006912C(void) {
    D_800A349C.vx = -D_800A3194.vx;
    D_800A349C.vy = -D_800A3194.vy;
    D_800A349C.vz = -D_800A3194.vz;
    func_80068E80(&D_800A2FC4, &D_801C0B64);
    ApplyMatrix(&D_801C0B64, &D_800A349C, &D_801C1EC4);
    func_80070C9C(&D_801C0B64, &D_801C1EC4);
    SetRotMatrix(&D_801C0B64);
    SetTransMatrix(&D_801C0B64);
}

typedef struct {
    s16 clipX;
    u8 pad[0xDC26];
} Unk800A8094;

extern Unk800A8094 D_800A8094[];
extern u32 *D_800A32E4;
extern void *D_800A3374;
extern void SetDrawArea(DR_AREA *p, RECT *r);
extern void AddPrim(void *ot, void *p);

void func_800691F0(s16 top, s32 bottom) {
    DR_AREA *prim = D_800A3374;
    RECT r;
    u32 *ot;

    r.x = D_800A8094[(s16)(D_800A333C ^ 1)].clipX;
    r.y = top;
    r.w = 320;
    r.h = bottom - top;
    SetDrawArea(prim, &r);
    ot = D_800A32E4 + 0x9FE;
    if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
        AddPrim(ot, prim++);
    }
    D_800A3374 = prim;
}

typedef struct {
    s16 unk0;
    s16 unk2;
    u8 pad4[6];
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
} Unk800692B4;

extern char D_80087CA8[];
extern s16 D_800A2F44;
void func_80070FDC(s32 mask);
void func_8004C19C(s32 level);
s32 func_80054990(void *data, Unk800692B4_Arg *arg);

void func_800692B4(void) {
    Unk800692B4 *d = (Unk800692B4 *)D_800A317C->vals;
    Unk800692B4_Arg arg;

    func_80070FDC(0x200);
    arg.x = 0x302;
    arg.y = 0x4C4;
    arg.val = d->unkC;
    if (d->unk10 < 0x1000) {
        d->unk10 += 0x100;
        func_8004C19C(0x1000 - d->unk10);
    }
    if (d->unkC > 0) {
        d->unkC -= 0x400;
        func_80054990(D_80087CA8, &arg);
    } else {
        D_800A2F44 = 3;
        func_80021554();
    }
    func_80070FDC(0x100);
}

extern SVECTOR D_800A2C18;
extern SVECTOR D_800A2C20;
extern SVECTOR D_800A2C28;
extern SVECTOR D_800A2C30;

void func_8006937C(void) {
    Unk800692B4 *d = (Unk800692B4 *)D_800A317C->vals;
    SVECTOR rot = D_800A2C18;
    SVECTOR v = D_800A2C20;
    SVECTOR base = D_800A2C28;
    Unk800692B4_Arg arg;
    SVECTOR unused;
    SVECTOR end = D_800A2C30;

    func_80070FDC(0x200);
    D_800A2FC4.vz = 0;
    D_800A2FC4.vy = d->unk2;
    D_800A2FC4.vx = 0;
    v.vz = -1000;
    v.vy = -40;
    v.vx = 0;
    func_80069098(&D_800A2FC4, &v, &base, &D_800A3194);
    func_8006912C();
    arg.x = 0x302;
    arg.y = 0x4C4;
    arg.val = d->unkC;
    func_80054990(D_80087CA8, &arg);
    d->unk10 -= 0x200;
    func_8004C19C(0x1000 - d->unk10);
    if (d->unk10 < 0) {
        D_800A2F44 = 2;
        D_800A317C->func = func_800692B4;
        func_80070FDC(0x100);
    }
    func_80070FDC(0x100);
}

typedef struct {
    u8 r, g, b, cd;
} CVECTOR;

extern CVECTOR D_800A2C38;

void func_80069520(void) {
    Unk800692B4 *d = (Unk800692B4 *)D_800A317C->vals;
    SVECTOR rot = D_800A2C18;
    SVECTOR v = D_800A2C20;
    SVECTOR base = D_800A2C28;
    Unk800692B4_Arg arg;
    SVECTOR unused;
    SVECTOR end = D_800A2C30;
    CVECTOR col = D_800A2C38;
    s16 t;

    func_80070FDC(0x200);
    D_800A2FC4.vz = 0;
    D_800A2FC4.vy = d->unk2;
    D_800A2FC4.vx = 0;
    t = d->unkA;
    v.vz = func_800296F8(-1200, -800, t);
    v.vy = func_800296F8(-120, -40, t);
    v.vz = -2000;
    v.vy = -50;
    v.vx = 0;
    if (d->unkE != 0) {
        d->unkE--;
    } else if (d->unkA < 0x1000) {
        d->unkA += 0x40;
    }
    func_80069098(&D_800A2FC4, &v, &base, &D_800A3194);
    func_8006912C();
    if (D_800A2F44 == 1) {
        d->unk10 = 0x1000;
        D_800A317C->func = func_8006937C;
    }
    arg.x = 0x302;
    arg.y = 0x4C4;
    arg.val = d->unkC;
    func_80054990(D_80087CA8, &arg);
    func_80070FDC(0x100);
}

typedef struct {
    u8 pad[0xA];
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
} Unk80069728Vals;

typedef struct {
    char str[8];
} Unk80069728Name;

extern void func_8004C97C(s16 *);
extern void func_80069520(void);

void func_80069728(void) {
    Unk80069728Vals *v = (Unk80069728Vals *)D_800A317C->vals;
    Unk80069728Name name = { "d" };

    v->unkC = 0x7210;
    v->unkA = 0;
    v->unkE = 10;
    v->unk10 = 0;
    func_8004C97C((s16 *)name.str);
    func_8004C97C((s16 *)name.str);
    func_8004C97C((s16 *)name.str);
    D_800A317C->func = func_80069520;
}

typedef struct {
    u8 u0, v0;
    u16 clut;
    u8 u1, v1;
    u16 tpage;
    u8 u2, v2;
    u16 pad0;
    u8 u3, v3;
    u16 pad1;
    u8 unk10[0x10];
    u8 u4, v4;
    u16 tpage2;
    u8 u5, v5;
    u16 tpage3;
    u8 unk28[0x14];
} Unk801C0964;

extern Unk801C0964 D_801C0964[8];
extern u16 D_8008A808[];

void func_800697C0(void) {
    u16 *clut = D_8008A808;
    s16 i;

    for (i = 0; i < 8; i++) {
        s16 u = (i & 7) << 5;
        s16 v = ((i >> 3) & 7) << 5;

        D_801C0964[i].u0 = u;
        D_801C0964[i].v0 = v;
        D_801C0964[i].u1 = u + 0x1F;
        D_801C0964[i].v1 = v;
        D_801C0964[i].u4 = u + 0x1F;
        D_801C0964[i].v4 = v;
        D_801C0964[i].u5 = u + 0x1F;
        D_801C0964[i].v5 = v;
        D_801C0964[i].u2 = u;
        D_801C0964[i].v2 = v | 0x1F;
        D_801C0964[i].u3 = u + 0x1F;
        D_801C0964[i].v3 = v | 0x1F;
        D_801C0964[i].tpage = GetTPage(0, 0, 0x2C0, 0);
        D_801C0964[i].tpage2 = GetTPage(0, 2, 0x2C0, 0);
        D_801C0964[i].tpage3 = GetTPage(0, 1, 0x2C0, 0);
        D_801C0964[i].clut = GetClut(0x300, *clut++);
    }
}

u8 func_8006994C(u8 *data, s32 len) {
    s32 sum = 5;

    while (len != 0) {
        sum = sum + *data++ + 1;
        len--;
    }
    return sum;
}

u8 func_8006994C(u8 *data, s32 len);

s32 func_80069974(u8 *data, s32 len, u8 *out) {
    s32 n = 0;

    while (len > 0x400) {
        out[n++] = func_8006994C(data, 0x400);
        len -= 0x400;
        data += 0x400;
    }
    if (len != 0) {
        out[n++] = func_8006994C(data, len);
    }
    return n;
}

extern void StartCARD(void);
extern void _bu_init(void);
extern void _card_auto(long val);
extern long D_800A2E8C;
extern long D_800A2E94;
extern long D_800A2E9C;
extern long D_800A2EA4;

void func_80069A14(void) {
    StopPAD();
    StartCARD();
    _bu_init();
    func_8006B3C0();
    D_800A2E8C = OpenEvent(0xF4000001, 0x0004, 0x2000, NULL);
    D_800A2E94 = OpenEvent(0xF4000001, 0x8000, 0x2000, NULL);
    D_800A2E9C = OpenEvent(0xF4000001, 0x0100, 0x2000, NULL);
    D_800A2EA4 = OpenEvent(0xF4000001, 0x2000, 0x2000, NULL);
    func_8006B3D0();
    EnableEvent(D_800A2E8C);
    EnableEvent(D_800A2E94);
    EnableEvent(D_800A2E9C);
    EnableEvent(D_800A2EA4);
    _card_auto(0);
}

extern long D_800A2E8C;
extern long D_800A2E94;
extern long D_800A2E9C;
extern long D_800A2EA4;
extern long TestEvent(long event);
extern long _card_info(long chan);

long func_80069B1C(s16 chan) {
    s32 i = 0;

    if (_card_info(chan) != 0) {
        for (; i < 120; i++) {
            if (TestEvent(D_800A2E8C) == 1) {
                return -1;
            }
            if (TestEvent(D_800A2E94) == 1) {
                return 0;
            }
            if (TestEvent(D_800A2E9C) == 1) {
                return 0;
            }
            if (TestEvent(D_800A2EA4) == 1) {
                return -1;
            }
            VSync(0);
        }
    }
    return 0;
}

extern long CloseEvent(long event);
extern long StartPAD(void);
extern long StopCARD(void);

void func_80069BD4(void) {
    StopCARD();
    CloseEvent(D_800A2E8C);
    CloseEvent(D_800A2E94);
    CloseEvent(D_800A2E9C);
    CloseEvent(D_800A2EA4);
    StartPAD();
}

extern char D_800A389C[];
extern char D_8007B5D4[];
extern int func_80079E58(char *buf, char *fmt, ...);
extern int delete(char *name);

void func_80069C3C(s32 arg0, s32 arg1) {
    func_80079E58(D_800A389C, D_8007B5D4, arg1, arg0);
    delete(D_800A389C);
}

typedef struct {
    char d[64];
} McTitle;

typedef struct {
    char d[32];
} McClut;

typedef struct {
    char d[128];
} McIcon;

typedef struct {
    u8 id0;
    u8 id1;
    u8 type;
    u8 blocks;
    McTitle title;
    u8 pad44[0x1C];
    McClut clut;
    McIcon icon[3];
} McHeader;

typedef struct {
    s32 size;
    u8 sum[0xFC];
} McData;

extern McHeader D_800A357C;
extern McData D_800A377C;
extern char D_8008A828[];
extern McClut D_8008A9E8;
extern McIcon D_8008A868;
extern McIcon D_8008A8E8;
extern McIcon D_8008A968;
extern s32 open(char *name, s32 mode);
extern s32 close(s32 fd);
extern s32 write(s32 fd, void *buf, s32 n);
extern char *strcpy(char *dst, const char *src);

s32 func_80069C84(s32 arg0, u8 *data, s32 size, s32 arg3) {
    s32 n;
    s32 fd;

    func_80020340();
    D_800A357C.id0 = 'S';
    D_800A357C.id1 = 'C';
    D_800A357C.type = 0x13;
    strcpy(D_800A357C.title.d, D_8008A828);
    D_800A357C.clut = D_8008A9E8;
    D_800A357C.icon[0] = D_8008A868;
    D_800A357C.icon[1] = D_8008A8E8;
    D_800A357C.icon[2] = D_8008A968;
    n = size + 0x300;
    n = n / 0x2000 * 0x2000 + ((n & 0x1FFF) ? 0x2000 : 0);
    D_800A357C.blocks = n / 0x2000 + ((n & 0x1FFF) != 0);
    D_800A377C.size = size;
    func_80069974(data, size, D_800A377C.sum);
    func_80079E58(D_800A389C, D_8007B5D4, arg3, arg0);
    fd = open(D_800A389C, 2);
    if (fd >= 0) {
        close(fd);
        func_80020300();
        return 0;
    }
    fd = open(D_800A389C, (D_800A357C.blocks << 16) | 0x200);
    if (fd == -1) {
        func_80020300();
        return 0;
    }
    close(fd);
    fd = open(D_800A389C, 2);
    if (fd == -1) {
        func_80020300();
        return 0;
    }
    if (write(fd, &D_800A357C, 0x200) == 0x200 && write(fd, &D_800A377C, 0x100) == 0x100 && write(fd, data, size) == size) {
        close(fd);
        func_80020300();
        return -1;
    }
    close(fd);
    delete(D_800A389C);
    func_80020300();
    return 0;
}

extern s16 D_800A323C;
extern s16 D_800A337C;
extern void func_8006A290(s32, s16);

void func_8006A108(s32 arg0) {
    D_800A323C = -1;
    func_8006A290(arg0, D_800A337C);
}

extern char D_8007B5E0[];
extern char D_8007B5FC[];
extern char D_8007B618[];
extern char D_8007B634[];

char *func_8006A13C(s16 arg0) {
    if (arg0 == 0) {
        if (D_800A350C->unk178A != 0) {
            return D_8007B5E0;
        }
        return D_8007B5FC;
    }
    if (D_800A350C->unk178A != 0) {
        return D_8007B618;
    }
    return D_8007B634;
}

extern s32 open(char *name, s32 mode);
extern s32 read(s32 fd, void *buf, s32 n);
extern s32 close(s32 fd);

s32 func_8006A1A8(s16 slot) {
    char *name;
    s32 fd;

    if (slot == 0) {
        name = func_8006A13C(0);
    } else {
        name = func_8006A13C(1);
    }
    fd = open(name, 1);
    if (fd == -1) {
        close(fd);
        return 0;
    }
    if (read(fd, &D_800A357C, 0x200) != 0x200) {
        close(fd);
        return 0;
    }
    close(fd);
    return -1;
}

extern u8 D_8008AC28[];

void func_8006A248(Unk80055074 *obj) {
    func_8006A6A8();
    obj->unk18 = (s32)D_8008AC28;
    func_80054FEC(obj);
    func_8001FD58();
    func_80020300();
}

extern long func_8006A920(s16 chan);
extern u8 D_8007B650[];
extern u8 D_8008AB18[];
extern u8 D_8008AD38[];
extern u8 D_8008B068[];
extern u8 D_8008B178[];

void func_8006A290(s32 arg0, s16 mode) {
    Unk80055074 *obj;
    s16 card0;
    s16 card1;
    s16 port;
    s16 ok;

    func_8001FDE4();
    func_80020340();
    func_80069A14();
    obj = (Unk80055074 *)arg0;
    card0 = func_80069B1C(0);
    card1 = func_80069B1C(0x10);
    D_800A337C = mode;
    if (mode == 1) {
        card1 = 0;
    } else if (mode == 2) {
        card0 = 0;
    }
    if (card0 && card1) {
        func_80069BD4();
        obj->unk18 = (s32)D_8008AB18;
    } else if (!card0 && !card1) {
        func_80069BD4();
        obj->unk18 = (s32)D_8008AD38;
    } else {
        port = (card0 == 0) << 4;
        if ((s16)func_8006A920(port) == 0) {
            func_80069BD4();
            obj->unk18 = (s32)D_8008B068;
        } else if (D_800A323C == 0 && (s16)func_8006A1A8(port) != 0) {
            func_80069BD4();
            obj->unk18 = (s32)D_8008B178;
        } else {
            D_800A323C = 0;
            func_8006A6A8();
            func_80069C3C((s32)D_8007B650, port);
            ok = func_80069C84((s32)D_8007B650, (u8 *)D_800A350C, 0x1800, port);
            func_80069BD4();
            if (ok != 0) {
                obj->unk18 = (s32)D_8008AC28;
            } else {
                obj->unk18 = (s32)D_8008AD38;
            }
        }
    }
    func_80054FEC(obj);
    func_8001FD58();
    func_80020300();
}

extern u8 D_801C1B9C[];

void func_8006A468(void) {
    u8 *src = (u8 *)&D_800A350C->players[D_800A350C->unk1780];
    u8 *dst = D_801C1B9C;
    u16 i;

    for (i = 0; i < 0x2F0; i++) {
        *dst++ = *src++;
    }
}

// NON_MATCHING: the original keeps &D_801D2068.unk2E.unk6 in a3 and loads words 5 and 6 after the D_801C1BA6 store, about 100 lines
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1", func_8006A4C4);
#else
extern u8 D_801C1B9F;
extern u8 D_801C1BA0;
extern u8 D_801C1BA2;
extern u8 D_801C1BA3;
extern u16 D_801C1BA4;
extern s16 D_801C1BA6;
extern u16 D_801C1E2C;
extern u16 D_801C1E2E;
extern u16 D_801C1E30;
extern u16 D_801C1E32;
extern u16 D_801C1E34;
extern s16 D_801D206A;

void func_8006A4C4(void) {
    u16 *pad = (u16 *)&D_801D2068.unk2E.unk6;
    s32 flags = 0;

    func_8006A468();
    if (pad[0] & 8) {
        flags |= -0x8000;
    }
    if (pad[5] & 0x20) {
        flags |= 0x4000;
    }
    if (pad[6] & 0x20) {
        flags |= 0x2000;
    }
    if (pad[7] & 0x20) {
        flags |= 0x1000;
    }
    D_801C1BA4 = D_801D2068.unk0[0];
    D_801C1BA6 = flags | D_801D206A;
    D_801C1BA0 = D_800A307C;
    D_801C1B9F = (pad[0] & 7) + (pad[5] << 3);
    D_801C1BA2 = D_801D2068.unk2E.unk8 + (pad[6] << 3);
    D_801C1BA3 = D_801D2068.unk2E.unk0 + (pad[7] << 3);
    D_801C1B9E = (s16)D_8007C268[D_800A307C].unk0 * 100 / 19;
    D_801C1E2C = D_800A34AC;
    D_801C1E2E = D_800A2EE8;
    D_801C1E30 = D_800A2F2C;
    D_801C1E32 = D_800A2F74;
    D_801C1E34 = D_801D2068.unk2E.unkA;
}
#endif

void func_8006A6A8(void) {
    u8 *dst = (u8 *)&D_800A350C->players[D_800A350C->unk1780];
    u8 *src = D_801C1B9C;
    u16 i;

    for (i = 0; i < 0x2F0; i++) {
        *dst++ = *src++;
    }
}

extern s32 func_8006A72C();

void func_8006A704(s32 arg0, s16 arg1) {
    D_800A337C = arg1;
    func_8006A72C(arg0, 0);
}

typedef struct {
    void *prims[2];
    u8 pad8[8];
    void *buf[2];
    s32 unk18;
} Unk8006A72C;

extern char D_8007B668[];
extern char D_8007B674[];
extern char D_800A2C44[];
extern char D_800A2C4C[];
extern u8 D_8008AA08[];
extern u8 D_8008AF58[];
extern u8 D_8008AE48[];
extern u8 D_800A2A5C[];
extern u8 D_800A2A64[];
extern long format(char *fs);

#define SET_MENU(obj, menu) do { (obj)->unk18 = (s32)(menu); func_80054FEC(obj); } while (0)

s32 func_8006A72C(Unk8006A72C *obj, s32 unused) {
    char buf[128];
    s16 i = 3;
    s16 card0;
    s16 card1;
    long r;

    do {
        func_80055D9C();
        D_800A30A4 = (Unk8002CE64_Prim *)obj->buf[D_800A333C];
        D_800A3374 = obj->prims[D_800A333C];
        func_80053864(160, 90, D_8007B668, 0x800, 0x400, D_800A2A5C, D_800A2A64);
        func_80053864(160, 120, D_8007B674, 0x800, 0x400, D_800A2A5C, D_800A2A64);
    } while (i--);
    func_8001FDE4();
    func_80069A14();
    card0 = func_80069B1C(0);
    card1 = func_80069B1C(0x10);
    if (D_800A337C == 1) {
        card1 = 0;
    } else if (D_800A337C == 2) {
        card0 = 0;
    }
    if (!card0 && !card1) {
        goto fail;
    }
    if (card0 && card1) {
        func_80069BD4();
        SET_MENU(obj, D_8008AA08);
        func_8001FD58();
        return 0;
    }
    if (card0) {
        r = format(D_800A2C44);
    } else {
        r = format(D_800A2C4C);
    }
    if (r) {
        SET_MENU(obj, D_8008AF58);
        func_8001FD58();
        func_80069BD4();
        return -1;
    }
fail:
    func_80069BD4();
    SET_MENU(obj, D_8008AE48);
    func_8001FD58();
    return 0;
}

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2C44);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2C4C);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2C54);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2C5C);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2C64);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2C6C);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2C74);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2C7C);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2C84);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2C8C);

extern long D_800A2EAC;
extern long D_800A2EB4;
extern long D_800A2EBC;
extern long D_800A2EC4;
extern long TestEvent(long event);
extern long _card_info(long chan);
extern long _card_read(long chan, long block, unsigned char *buf);

long func_8006A920(s16 chan) {
    unsigned char buf[128];
    s32 i = 120;

    func_8006B3C0();
    D_800A2EAC = OpenEvent(0xF0000011, 0x0004, 0x2000, NULL);
    D_800A2EB4 = OpenEvent(0xF0000011, 0x8000, 0x2000, NULL);
    D_800A2EBC = OpenEvent(0xF0000011, 0x0100, 0x2000, NULL);
    D_800A2EC4 = OpenEvent(0xF0000011, 0x2000, 0x2000, NULL);
    func_8006B3D0();
    EnableEvent(D_800A2EAC);
    EnableEvent(D_800A2EB4);
    EnableEvent(D_800A2EBC);
    EnableEvent(D_800A2EC4);
    buf[0] = 0;
    _card_read(chan, 0, buf);
    while (i--) {
        VSync(0);
    }
    if (_card_info(chan) != 0) {
        for (; i < 600; i++) {
            if (TestEvent(D_800A2EAC) == 1) {
                break;
            }
            if (TestEvent(D_800A2EB4) == 1) {
                break;
            }
            if (TestEvent(D_800A2EBC) == 1) {
                break;
            }
            if (TestEvent(D_800A2EC4) == 1) {
                break;
            }
            VSync(0);
        }
    }
    CloseEvent(D_800A2EAC);
    CloseEvent(D_800A2EB4);
    CloseEvent(D_800A2EBC);
    CloseEvent(D_800A2EC4);
    if (buf[0] != 'M' || buf[1] != 'C') {
        return 0;
    }
    return -1;
}

void func_8006AB6C(void);

void func_8006AB40(void) {
    func_80021264(func_8006AB6C, 1, 0);
}

extern Unk80045164 *D_801FBDC8[];

void func_8006AB6C(void) {
    Unk8002A35C *player;
    Unk80045164 *a;
    Unk80045164 *b;
    s16 i;
    s16 j;
    s32 dist;

    if (D_801F7D50.unk0 == NULL) {
        return;
    }
    player = (Unk8002A35C *)D_801F7D50.unk0->vals;
    for (i = 0; i < 0x80; i++) {
        a = D_801FBDC8[i];
        if (a == NULL) {
            continue;
        }
        if (a->unk28 == 0 || a->unk28 == 4 || (a->unk154 != 0 && a->unk28 != 0x12)) {
        hide:
            a->unk15C = 0;
        } else {
            dist = func_8002A35C(player, &a->pos);
            a->unk15C = -1;
            for (j = 0; j < 0x80; j++) {
                b = D_801FBDC8[j];
                if (b == NULL || j == i) {
                    continue;
                }
                if (b->unk28 == 0 || b->unk28 == 4) {
                    continue;
                }
                if (func_8002A35C(&b->pos, player) < dist && func_8002A35C(&b->pos, &a->pos) <= dist) {
                    if (func_80043930((Unk80043930 *)a, (Unk80043930 *)player, (Unk80043930 *)b) < 0x400) {
                        goto hide;
                    }
                }
            }
        }
    }
}

extern int CdReadSync(int mode, u8 *result);
extern int VSync(int mode);
extern int printf(const char *fmt, ...);
extern char D_8007B684[];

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

extern int CdControlB(unsigned char com, unsigned char *param, unsigned char *result);
extern int CdRead(int sectors, u32 *buf, int mode);
extern int CdPosToInt(CdlLOC *p);
extern CdlLOC *CdIntToPos(int i, CdlLOC *p);
extern char D_8007B690[];
extern char D_8007B6A8[];
extern char D_8007B6C4[];
extern char D_8007B6DC[];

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

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2C9C);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2CAC);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2CB4);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2CB8);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2CBC);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2CC0);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2CC4);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2CCC);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2CD0);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2CD4);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2CD8);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2CDC);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2CE0);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2CE4);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2CE8);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2CEC);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1", D_800A2CF0);

extern int CdSync(int mode, unsigned char *result);

void func_8006B03C(void) {
    u8 result[8];

    CdSync(0, result);
    CdControl(10, 0, result);
    CdSync(0, result);
}

extern char D_8007B6FC[];
extern char D_8007B708[];
extern int ResetCallback(void);
extern int func_8006ADB0(void);
extern int VSyncCallback(void (*f)(void));
extern void func_8006B03C(void);
extern int ResetGraph(int mode);
extern void PadStop(void);
extern long Exec(EXEC *exec, long argc, char **argv);
extern int CdReset(int mode);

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
            func_800206CC();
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

extern void func_8006B3E0(s32);

void func_8006B188(s16 arg0) {
    func_8006B3E0(0x801FFF00);
    func_8006B07C(arg0);
}
