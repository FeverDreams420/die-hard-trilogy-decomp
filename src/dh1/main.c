#include "common.h"
#include "psyq/libapi.h"
#include "psyq/libcd.h"
#include "psyq/libetc.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "psyq/strings.h"
#include "task.h"
#include "dh1/gun.h"
#include "dh1/prim.h"
#include "dh1/psyq.h"
#include "dh1/state.h"
#include "dh1/actor/character.h"
#include "dh1/actor/enemy.h"
#include "dh1/actor/hostage.h"
#include "dh1/actor/line_of_sight.h"
#include "dh1/actor/spawn.h"
#include "dh1/effect/effect.h"
#include "dh1/engine/memcard.h"
#include "dh1/engine/movie.h"
#include "dh1/engine/sound.h"
#include "dh1/engine/task.h"
#include "dh1/gfx/camera.h"
#include "dh1/gfx/draw.h"
#include "dh1/gfx/model.h"
#include "dh1/level/bomb.h"
#include "dh1/level/collision.h"
#include "dh1/level/floor_intro.h"
#include "dh1/level/level_flow.h"
#include "dh1/level/level_load.h"
#include "dh1/level/path.h"
#include "dh1/main.h"
#include "dh1/object/item.h"
#include "dh1/object/level_object.h"
#include "dh1/object/scenery.h"
#include "dh1/object/weapon.h"
#include "dh1/player/player_state.h"
#include "dh1/ui/cheat.h"
#include "dh1/ui/hud.h"
#include "dh1/ui/menu.h"
#include "dh1/ui/radar.h"
#include "dh1/ui/text.h"
#include "dh1/ui/title.h"

extern char D_8007A7C8[];
extern char D_8007A7D4[];
extern char D_8007A83C[];
extern s32 D_800A2F8C;
extern s32 D_800A2FCC;
extern s16 D_800A3024;
extern u32 D_800A314C;
extern long D_800A31AC;
extern s16 D_800A3234;
extern s32 D_800A32A4;
extern u8 *D_800A3384[];
extern s16 D_800A33A4;
extern s16 D_800A33BC;
extern s16 D_800A33D4;
extern s16 D_800A3404;
extern s16 D_800A3424;
extern s16 D_800A3444;
extern struct Task D_800A61F0[];
extern s32 D_800A79CC;
extern u8 D_800C38E8[];
extern s16 D_801C1F04[];
extern s16 D_801C2034[];
extern u8 D_801C2058[];
extern u8 D_801D7330[][4];
extern u8 D_801D74C0[];
extern u8 D_801E20A0[];
extern u8 D_801E74C0[];
extern u8 D_801F20A0[];
extern u8 D_801F75A4[];
extern u8 D_801F7624[];
extern u8 D_801F76A4[];
extern u8 *D_801F7724[];
extern u8 *D_801F7924[];
extern u8 *D_801F7B24[];
extern Unk8003BA6C_Task *D_801F7D30;
extern Unk8003BA6C_Task *D_801F7D40;
extern Unk8003BA6C_Task *D_801F7D4C;

/* src/dh1/main.c */
void func_8001E80C(void);
void func_8001EBD4(void);
void func_8001EC50(void);
void func_8001F0F8(void);
void func_8001F37C(void);
void func_8001F970(void);
void func_8001FC20(void);
void func_8001FCB0(void);
long func_8001FE30();
void func_8001FEBC(void);
void func_8001FF14(void);
int func_8002014C(void);
void func_800204F0(void);
void func_80020704(void);
void func_80020E38(s16 ofsx, s16 ofsy, u8 isbg, s16 x, s16 y, s16 w, s16 h);

#define setRGB0(p, _r0, _g0, _b0) ((p)->r0 = _r0, (p)->g0 = _g0, (p)->b0 = _b0)

#define setShadeTex(p, tge) ((tge) ? setcode(p, getcode(p) | 1) : setcode(p, getcode(p) & ~1))

void main(void) {
    RECT rect;
    s32 stage;
    s16 i;

    ResetCallback();
    flushICache();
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
    D_801D2068.unk2E.lives = 1;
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

INCLUDE_SDATA("asm/dh1/nonmatchings/main", D_800A29F6);

void func_8001E80C(void) {
    SetDefDispEnv(&gFrameBuffers[0].disp, 0, 0, 0x140, D_800A33C4);
    gFrameBuffers[0].draw.clip.x = 0;
    gFrameBuffers[0].draw.clip.y = 0;
    gFrameBuffers[0].draw.clip.w = 0x140;
    gFrameBuffers[0].draw.ofs[0] = 0;
    gFrameBuffers[0].draw.ofs[1] = 0;
    gFrameBuffers[0].draw.tw.x = 0;
    gFrameBuffers[0].draw.tw.y = 0;
    gFrameBuffers[0].draw.tw.w = 0xFF;
    gFrameBuffers[0].draw.tw.h = 0xFF;
    gFrameBuffers[0].draw.dtd = 0xFF;
    gFrameBuffers[0].draw.dfe = 0xFF;
    gFrameBuffers[0].draw.isbg = 0xFF;
    gFrameBuffers[0].draw.r0 = 0;
    gFrameBuffers[0].draw.g0 = 0;
    gFrameBuffers[0].draw.b0 = 0;
    gFrameBuffers[0].prims = D_801D74C0;
    gFrameBuffers[0].unk2874 = D_801E20A0;
    gFrameBuffers[0].draw.clip.h = D_800A33C4;
    SetDefDispEnv(&gFrameBuffers[1].disp, 0x140, 0, 0x140, D_800A33C4);
    gFrameBuffers[1].draw.clip.x = 0x140;
    gFrameBuffers[1].draw.clip.y = 0;
    gFrameBuffers[1].draw.clip.w = 0x140;
    gFrameBuffers[1].draw.ofs[0] = 0x140;
    gFrameBuffers[1].draw.ofs[1] = 0;
    gFrameBuffers[1].draw.tw.x = 0;
    gFrameBuffers[1].draw.tw.y = 0;
    gFrameBuffers[1].draw.tw.w = 0xFF;
    gFrameBuffers[1].draw.tw.h = 0xFF;
    gFrameBuffers[1].draw.dtd = 0xFF;
    gFrameBuffers[1].draw.dfe = 0xFF;
    gFrameBuffers[1].draw.isbg = 0xFF;
    gFrameBuffers[1].draw.r0 = 0;
    gFrameBuffers[1].draw.g0 = 0;
    gFrameBuffers[1].draw.b0 = 0;
    gFrameBuffers[1].prims = D_801E74C0;
    gFrameBuffers[1].unk2874 = D_801F20A0;
    gFrameBuffers[1].draw.clip.h = D_800A33C4;
}

s32 randRange(s32 n) {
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

extern s16 func_80054C70(void *data, s32 a1);

void func_8001EA74(void) {
    s16 i;

    D_800A2F44 = 0;
    D_801F7D24 = gCurTask;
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
    createTask(func_8001EBD4, 1, 0x2C);
    D_800A2F0C = 13;
    D_800A2FEC = 0;
    gFrameIndex = 0;
    D_800A31F4 = 3;
    func_8001F37C();
    *(s32 *)gCurTask->vals = 0;
    gCurTask->func = func_8001F0F8;
}

void func_8001EBD4(void) {
    D_800A33E4 = D_800C38E8;
    D_800A3304 = (u8 *)0x80013000;
    createTask(func_80069728, 4, 0x12);
    func_8003E77C(D_800A33E4, 0x87);
    D_800A34A4 = func_8001EC50;
    gCurTask->func = func_8003E4E8;
}

void func_8001EC50(void) {
    func_8003FCC8();
    func_8003219C(getPackEntry(D_800A33E4, 1), D_800A3304);
    func_8001FEBC();
    func_800248D4();
    D_800A2FEC = 0;
    D_800A33F4 = D_800A307C;
    gCurTask->func = func_8003E85C;
}

void func_8001ECC8(void) {
    gFrameIndex = 0;
    D_800A31F4 = 3;
    D_801F7D24 = gCurTask;
    func_8001F37C();
    func_800403C8();
    D_800A2F0C = 1;
    D_800A2FEC = 0;
    createTask(func_8003E85C, 1, 0x2C);
    D_800A33F4 = D_800A307C;
    *(s32 *)gCurTask->vals = 0;
    gCurTask->func = func_8001F0F8;
}

void func_8001ED6C(void) {
    Unk8002CE64_Prim *p0;
    Unk8002CE64_Prim *p1;
    s16 i;

    D_800A3414 = 0;
    D_800A2F34 = 0;
    D_800A3454 = 0;
    D_800A319C = 0;
    D_800A34C4 = 0;
    D_800A322C = randRange(2);
    D_800A304C = randRange(6);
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
    p0 = gFrameBuffers[0].unk2874;
    p1 = gFrameBuffers[1].unk2874;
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
    D_801F7D6C = (struct Task *)createTask(func_80056918, 1, 0x4C);
    func_800569DC();
    LoadClut((u16 *)D_800C38C8, 0x280, 0xFF);
    func_8004BDD0();
    func_8004DFD0();
    func_800411E4();
    func_80036F28();
    func_800498B0();
    func_80051960();
    func_8001FC20();
    D_801F7D30 = createTask(func_80022610, 1, 0);
    func_8006AB40();
    func_8003BB9C();
    func_8003BFA8();
    func_800390B8();
    D_801F7D40 = createTask(func_80031070, 1, 8);
    func_800509D0();
    func_8002214C();
    func_8002A194();
    D_801F7D4C = createTask(func_8004983C, 1, 0);
    if (D_800A329C == 0) {
        D_800A305C[0] = 90;
        createTask(func_800204F0, 1, 0);
    }
    D_800A29F0 = 0;
    func_8006B370(0xF2000001);
    for (i = 0; i < 4; i++) {
        D_8007C4FC[i].x = 0;
    }
    D_800A2A26 = 0;
    D_800A3574 = 0;
    openVblankEvent();
    D_800A2FCC = 0;
    D_800A31F4 = 3;
    D_800A315C = 0;
    D_800A33F4 = D_800A307C;
    func_8006A4C4();
    createTask(func_8003BB20, 1, 0);
    D_800A3184 = 0;
    D_800A2F8C = 0;
    func_80020D60();
    setCdVolume(D_800A350C->unk1784 * 4, 0);
}

void func_8001F0F8(void) {
    D_800A3014 = 12;
    D_800A30DC++;
    if (D_801C1F04[0] != 0 && (D_800A32AC[1] & 0x800)) {
        func_8001FF14();
    }
    switch (D_800A2F0C) {
    case 1:
        func_8001F37C();
        if (D_800A2FEC != 0 && *(s32 *)gCurTask->vals == 0) {
            func_80052E18(3);
            *(s32 *)gCurTask->vals = -1;
        }
        break;
    case 6:
    case 7:
    case 8:
    case 12:
        func_80031070();
        flipFrame();
        break;
    case 11:
        D_800A33A4 = 0;
        func_8001F37C();
        if (D_801C1F04[0] != 0 && D_800A307C == D_800A33F4 && (D_800A32AC[1] & 0x100)) {
            *(s32 *)gCurTask->vals = 0;
            func_80050738(D_800A339C);
            func_80052E18(4);
            D_801C1F04[0] = 0;
            D_800A2F2C = 0;
            D_800A2F74 = 0;
            D_800A33F4 = D_800A307C - 1;
        }
        if (*(s32 *)gCurTask->vals == 0 && D_800A356C == 2) {
            *(s32 *)gCurTask->vals = -1;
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

INCLUDE_RODATA("asm/dh1/nonmatchings/main", D_8007A7C8);

INCLUDE_RODATA("asm/dh1/nonmatchings/main", D_8007A7D4);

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
    PutDispEnv(&gFrameBuffers[gFrameIndex].disp);
    ClearOTagR(gFrameBuffers[gFrameIndex].ot, 0xA00);
    cur = gFrameIndex;
    n = D_800A30A4 - (Unk8002CE64_Prim *)gFrameBuffers[cur].buf;
    gCurOt = gFrameBuffers[cur].ot;
    if (D_800A33BC < n) {
        D_800A33BC = n;
    }
    n = D_800A31C4 - (Unk8002CE64_Prim *)gFrameBuffers[cur].unk2874;
    if (D_800A33D4 < n) {
        D_800A33D4 = n;
    }
    n = (u8 *)gNextPrim - (u8 *)gFrameBuffers[cur].prims;
    if (D_800A2F8C < n) {
        D_800A2F8C = n;
    }
    gFrameIndex = cur ^ 1;
    PutDrawEnv(&gFrameBuffers[gFrameIndex].draw);
    DrawOTag(&gFrameBuffers[gFrameIndex].ot[0x9FF]);
    D_800A30A4 = (Unk8002CE64_Prim *)gFrameBuffers[gFrameIndex].buf;
    D_800A31C4 = gFrameBuffers[gFrameIndex].unk2874;
    gNextPrim = gFrameBuffers[gFrameIndex].prims;
    func_8006B370(0xF2000001);
}

void flipFrame(void) {
    DrawOTag(&gFrameBuffers[gFrameIndex].ot[0x9FF]);
    DrawSync(0);
    VSync(0);
    func_8004FB10();
    if (func_8006B350(0xF2000001) < 0x200) {
        VSync(0);
    }
    func_8004FB10();
    PutDispEnv(&gFrameBuffers[gFrameIndex].disp);
    ClearOTagR(gFrameBuffers[gFrameIndex].ot, 0xA00);
    gCurOt = gFrameBuffers[gFrameIndex].ot;
    gFrameIndex ^= 1;
    PutDrawEnv(&gFrameBuffers[gFrameIndex].draw);
    D_800A30A4 = (Unk8002CE64_Prim *)gFrameBuffers[gFrameIndex].buf;
    D_800A31C4 = gFrameBuffers[gFrameIndex].unk2874;
    gNextPrim = gFrameBuffers[gFrameIndex].prims;
    func_8006B370(0xF2000001);
}

void func_8001F970(void) {
    D_800A30A4 = (Unk8002CE64_Prim *)gFrameBuffers[0].buf;
    D_800A31C4 = (Unk8002CE64_Prim *)gFrameBuffers[1].buf;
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
    D_800A30A4 = gFrameBuffers[0].unk2874;
    D_800A31C4 = gFrameBuffers[1].unk2874;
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

void func_8001FC20(void) {
    s16 i;

    createTask(func_8001FCB0, 1, 0);
    for (i = 0; i < 16; i++) {
        D_801C0B44[i] = randRange(360) - 180;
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

void openVblankEvent(void) {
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

void closeVblankEvent(void) {
    if (D_800A31AC != 0) {
        func_8006B3C0();
        CloseEvent(D_800A31AC);
        D_800A31AC = 0;
        func_8006B3D0();
    }
}

long func_8001FE30() {
    D_800A31F4++;
    D_800A2A68--;
    func_8004FB10();
}

void *func_8001FE84(s32 size) {
    s32 old = (s32)D_800A33E4;

    D_800A33E4 = func_80022600((void *)(size + old));
    return (void *)old;
}

void func_8001FEBC(void) {
    func_80050758();
    func_8004FB38();
    setMasterVolume(0x3FFF, 0);
    D_800A32A4 = func_800504F0(0, getPackEntry(D_800A33E4, 2));
}

extern void drawText(s32 x, s32 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);

void func_8001FF14(void) {
    void *prim = gNextPrim;
    s16 n = D_800A29F2;
    u8 col[4] = {0xFF, 0xFF, 0xFF, 0};

    gNextPrim = prim;
    if (gPadPressed[1] & 0x8000) {
        D_800A33F4 = --D_800A307C;
    }
    if (gPadPressed[1] & 0x2000) {
        D_800A33F4 = ++D_800A307C;
    }
    if (gPadPressed[1] & 0x1000) {
        D_800A29F2 = n - 1;
    }
    if (gPadPressed[1] & 0x4000) {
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
    drawText(40, 224, "LEVEL", 0x600, 0x280, col, col);
    drawText(100, 224, D_8007C268[D_800A307C].name, 0x600, 0x280, col, col);
    drawText(220, 224, D_8007C268[D_800A307C].desc, 0x600, 0x280, col, col);
}

int func_8002014C(void) {
    u8 param[16];

    param[0] = 5;
    CdControlB(0xE, param, 0);
    D_800A3404 = CdGetToc(D_801D7330);
    D_800A3424 = 2;
    return -1;
}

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
        playCdTrack(D_800A3234 - 2);
    }
}

void stopCdAudio(void) {
    u8 result[8];

    if (D_800A3424 != 2) {
        CdControlB(8, 0, result);
        VSync(0);
        D_800A3424 = 2;
    }
}

void resumeCdAudio(void) {
    u8 result[8];

    if (D_800A3424 == 1) {
        CdControlB(3, 0, result);
        D_800A3424 = 0;
    }
}

void pauseCdAudio(void) {
    u8 result[8];

    if (D_800A3424 == 0) {
        CdControlB(9, 0, result);
        D_800A3424 = 1;
    }
}

s32 playCdTrack(s16 track) {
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
    playCdTrack(D_800A307C % 3 + 15);
}

typedef struct {
    u8 val0;
    u8 val1;
    u8 val2;
    u8 val3;
} CdlATV;
extern int CdMix(CdlATV *vol);

void setCdMixVolume(s32 vol) {
    CdlATV atv;

    atv.val0 = vol;
    atv.val1 = vol;
    atv.val2 = 0;
    atv.val3 = 0;
    CdMix(&atv);
}

void func_800204F0(void) {
    char text[32];

    switch (D_800A307C) {
    case 3:
    case 8:
    case 13:
    case 18:
    case 22:
        drawText(160, (D_800A33C4 >> 1) - 30, D_8007A7C8, 0x600, 0x600, D_800A2A3C, D_800A2A30);
        drawText(160, (D_800A33C4 >> 1) + 30, D_8007A7D4, 0x600, 0x600, D_800A2A3C, D_800A2A30);
        break;
    default:
        strcpy(text, "LEVEL ");
        strcpy(text + 6, D_8007C268[D_800A307C].name);
        drawText(160, (D_800A33C4 >> 1) - 30, text, 0x600, 0x600, D_800A2A3C, D_800A2A30);
        drawText(160, (D_800A33C4 >> 1) + 30, D_8007C268[D_800A307C].desc, 0xAF0, 0x600, D_800A2A3C, D_800A2A30);
        break;
    }
    if (gCurTask->unk14 != 0) {
        gCurTask->unk14--;
    } else {
        removeCurrentTask();
    }
}

INCLUDE_SDATA("asm/dh1/nonmatchings/main", D_800A2A0B);

INCLUDE_RODATA("asm/dh1/nonmatchings/main", D_8007A83C);

void flushICache(void) {
    DrawSync(0);
    func_8006B3C0();
    FlushCache();
    func_8006B3D0();
}

void func_80020704(void) {
    volatile u16 *pad;

    if (D_801C1EEE != 0) {
        pad = &gPadPressed[1];
        do {
            func_80031070();
            if (*pad & 0x20) {
                return;
            }
        } while (!(*pad & 0x800));
        D_801C1EEE = 0;
    }
}

void func_8002076C(void) {
    short i = 1;
    int n;

    while (1) {
        gPadPressed[i] = D_800A30F4[i];
        gPadReleased[i] = D_800A31A4[i];
        D_800A30F4[i] = 0;
        D_800A31A4[i] = 0;
        n = i--;
        if (n == 0) break;
    }
}

void func_800207DC(void) {
    s16 i;

    for (i = 0; i < 2; i++) {
        if (D_800A3384[i][0] != 0) {
            D_800A2F9C[i];
            gPadPrev[i] = gPadHeld[i];
            gPadHeld[i] = 0;
            D_800A30F4[i] |= ~gPadPrev[i] & gPadHeld[i];
            D_800A31A4[i] |= gPadPrev[i] & ~gPadHeld[i];
            D_800A2F9C[i] = 0;
        } else if (D_800A3384[i][1] == 0x41) {
            gPadPrev[i] = gPadHeld[i];
            gPadHeld[i] = ~(D_800A3384[i][3] + (D_800A3384[i][2] << 8));
            D_800A30F4[i] |= ~gPadPrev[i] & gPadHeld[i];
            D_800A31A4[i] |= gPadPrev[i] & ~gPadHeld[i];
            D_800A2F9C[i] = 1;
        } else {
            gPadPrev[i] = gPadHeld[i];
            gPadHeld[i] = 0;
            D_800A30F4[i] |= ~gPadPrev[i] & gPadHeld[i];
            D_800A31A4[i] |= gPadPrev[i] & ~gPadHeld[i];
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
    flipFrame();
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

void func_80020D60(void) {
    D_800A3104 = 0x9FE;
    if (gFrameIndex == 0) {
        func_80020E38(320, 0, 0, 320, 0, 320, D_800A33C4);
    } else {
        func_80020E38(0, 0, 0, 0, 0, 320, D_800A33C4);
    }
    drawText(100, 56, D_8007A83C, 0x800, 0x800, D_800A2A34, D_800A2A34);
    func_80020E38(640, 0, 0, 640, 0, 320, 120);
}

void func_80020E38(s16 ofsx, s16 ofsy, u8 isbg, s16 x, s16 y, s16 w, s16 h) {
    DR_ENV *prim = gNextPrim;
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
    addPrim(gCurOt + 0x9FE, prim);
    prim++;
    gNextPrim = prim;
}

/* Separate arrays here, one struct (Pools) in dh1.c: see docs/tu-map.md. */
extern s16 D_801F759C[3];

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
    gCurTask = D_800A61F0;
    D_800A61F0[0].unk2E = 0;
    D_800A61F0[0].unk2F = 0;
    D_801F75A4[0] = 0xFF;
    gFreeTasks = &D_800A61F0[1];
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

INCLUDE_DATA("asm/dh1/nonmatchings/main", D_8007C268);

INCLUDE_DATA("asm/dh1/nonmatchings/main", D_8007C270);

INCLUDE_DATA("asm/dh1/nonmatchings/main", D_8007C394);
