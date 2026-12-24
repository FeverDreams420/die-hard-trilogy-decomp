#include "common.h"
#include "psyq/libetc.h"
#include "psyq/libgpu.h"
#include "task.h"
#include "dh1/prim.h"
#include "dh1/state.h"
#include "dh1/actor/enemy.h"
#include "dh1/engine/memcard.h"
#include "dh1/engine/movie.h"
#include "dh1/engine/sound.h"
#include "dh1/engine/task.h"
#include "dh1/gfx/draw.h"
#include "dh1/gfx/model.h"
#include "dh1/level/floor_intro.h"
#include "dh1/level/level_flow.h"
#include "dh1/level/level_load.h"
#include "dh1/main.h"
#include "dh1/object/scenery.h"
#include "dh1/ui/high_score.h"
#include "dh1/ui/hud.h"
#include "dh1/ui/menu.h"
#include "dh1/ui/name_entry.h"
#include "dh1/ui/radar.h"
#include "dh1/ui/results.h"
#include "dh1/ui/title.h"

extern char D_8007B034[];
extern char D_8007B040[];
extern void (*D_80080EF4[])(void);
extern RECT D_800A2B14;
extern RECT D_800A2B1C;
void func_80052E88(void);
void func_800534E0(void);
void func_80053538();

INCLUDE_DATA("asm/dh1/nonmatchings/level/level_flow", D_80080EF4);
extern void drawText(s32 x, s32 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);
void removeCurrentTask(void);

INCLUDE_SDATA("asm/dh1/nonmatchings/level/level_flow", D_800A2B14);

INCLUDE_SDATA("asm/dh1/nonmatchings/level/level_flow", D_800A2B1C);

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

void func_80052E18(s32 arg0) {
    Unk8003BA6C_Task *task;
    Unk80052E18 *d;

    task = createTask(func_80052E88, 4, 0x12);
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
    s16 state;
    s16 alpha;
    s16 next;
    u8 pad6[2];
    RECT rect;
    s16 timer;
} Unk80052E88;

void func_80052E88(void) {
    Unk80052E88 *d = (Unk80052E88 *)gCurTask->vals;
    RECT unused = D_800A2B14;
    POLY_F4 *p;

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
        setMasterVolume(0x4000 - (d->alpha << 6), 0);
        break;
    case 1:
        if (d->timer != 0) {
            d->timer--;
            break;
        }
        pauseCdAudio();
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
        muteAllVoices();
        func_80050844();
        break;
    case 2:
        d->alpha -= 16;
        if (d->alpha < 0) {
            d->alpha = 0;
            D_800A347C = 0;
            removeCurrentTask();
        }
        setMasterVolume(0x4000 - (d->alpha << 6), 0);
        break;
    }
    p = gNextPrim;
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
    addPrim(gCurOt, p);
    p++;
    SetDrawMode((DR_MODE *)p, 1, 1, GetTPage(0, 2, 0, 0x100), NULL);
    addPrim(gCurOt, (DR_MODE *)p);
    gNextPrim = (DR_MODE *)p + 1;
}

void func_800531B0(void) {
    RECT rect = D_800A2B1C;

    D_800A3514 = 0;
    removeTasksByFlags(0xF);
    SetDispMask(0);
    DrawSync(0);
    VSync(0);
    ClearOTagR(D_800A80E8, 0xA00);
    ClearOTagR(D_800B5D10, 0xA00);
    ClearImage(&rect, 0, 0, 0);
    DrawSync(0);
    VSync(0);
    SetDispMask(1);
    flipFrame();
    if (D_801D2068.unk2E.lives < 0) {
        D_800A315C = -1;
    }
    func_8001ED6C();
    D_800A2F0C = 11;
    func_80020468();
    D_800A3514 = 0;
    ((struct Task *)D_801F7D24)->vals->pad0 = 0;
}

void func_800532BC(void) {
    s16 r;
    Unk8003BA6C_Task *task;

    removeTasksByFlags(0xF);
    closeVblankEvent();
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
    if (D_801D2068.unk2E.lives >= 0) {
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
            createTask(func_8003E85C, 1, 0x2C);
        } else {
            task = createTask(func_80060370, 1, 0x324);
            if (task != NULL) {
                D_800A2F0C = 6;
                task->data->unk0 = 0;
            }
        }
    } else {
        func_800534E0();
    }
}

INCLUDE_RODATA("asm/dh1/nonmatchings/level/level_flow", D_8007B034);

INCLUDE_RODATA("asm/dh1/nonmatchings/level/level_flow", D_8007B040);

void func_80053464(void) {
    Unk8003BA6C_Data *data;

    removeTasksByFlags(3);
    data = createTask(func_80053538, 1, 4)->data;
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

    task = createTask(func_80053538, 1, 4);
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

void func_80053538(void) {
    Unk80053538 *d = (Unk80053538 *)gCurTask->vals;

    if (d->unk2 != 0) {
        drawText(160, D_800A33C4 >> 1, D_8007B034, 0x800, 0x400, D_800A2A3C, D_800A2A40);
    } else {
        drawText(160, D_800A33C4 >> 1, D_8007B040, 0x800, 0x400, D_800A2A3C, D_800A2A40);
    }
    if (d->unk0 != 0) {
        d->unk0--;
    } else if (D_800A33EC != 0 || (d->unk2 != 0 && ((D_800A32AC[0] & 0x40) || (D_800A32AC[0] & 0x800)))) {
        D_800A30CC = 15;
        func_80052E18(10);
        d->unk0 = -1;
    }
}

void func_8005366C(void) {
    RECT rect = D_800A2B1C;
    Unk8003BA6C_Task *task;

    removeTasksByFlags(3);
    task = createTask(func_80060370, 1, 0x324);
    if (task != NULL) {
        D_800A2F0C = 6;
        task->data->unk0 = 0;
        ClearImage(&rect, 0, 0, 0);
        DrawSync(0);
        func_80020D60();
    }
}

void func_80053710(void) {
    removeTasksByFlags(0xF);
    createTask(func_800619C8, 1, 0x16);
    createTask(func_80063D8C, 3, 0xE);
    D_800A3114 = 2;
    D_800A2F0C = 6;
}
