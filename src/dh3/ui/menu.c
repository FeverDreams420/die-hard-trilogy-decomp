#include "common.h"
#include "psyq/libetc.h"
#include "psyq/libgpu.h"
#include "task.h"
#include "dh3/game_types.h"
#include "dh3/game.h"
#include "dh3/engine/sound.h"
#include "dh3/engine/system.h"
#include "dh3/gfx/transform.h"
#include "dh3/ui/menu.h"
#include "dh3/ui/results.h"
#include "dh3/ui/text.h"

extern char *getText(char *);
extern s16 drawText(s32 x, s32 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);

s16 gAccelHeld = 0;

s16 gBrakeHeld = 0;

INCLUDE_SDATA("asm/dh3/nonmatchings/ui/menu", D_800B589C);

extern s16 D_800B5DF4;

void func_80051410(void) {
    D_800B5DF4 = -1;
}

void changePlayer(void) {
    if ((gMaskRight & gPadPressed[0]) || (gMaskCross & gPadPressed[0])) {
        playMenuMoveSound();
        gSaveData->currentPlayer++;
    }
    if (gMaskLeft & gPadPressed[0]) {
        playMenuMoveSound();
        gSaveData->currentPlayer--;
    }
    gSaveData->currentPlayer &= 7;
}

extern s16 gPedals;
extern s16 gBrakePedal;
extern s16 gPadTypes[];

void updatePedals(void) {
    if (gPadTypes[0] == 3) {
        if (gPedals > 0x80) {
            if (gAccelHeld != 0) {
                gPadPressed[0] |= gMaskUp[6];
                *(volatile s32 *)gPadPressedMapped |= gMaskUp[6];
            }
            gAccelHeld = 0;
        } else {
            gAccelHeld = -1;
        }
        if (gBrakePedal > 0x80) {
            if (gBrakeHeld != 0) {
                gPadPressed[0] |= gMaskUp[6];
                *(volatile s32 *)gPadPressedMapped |= gMaskUp[6];
            }
            gBrakeHeld = 0;
        } else {
            gBrakeHeld = -1;
        }
    }
}

extern u8 D_80091A28[];
extern u8 D_80091A14[];

u8 *getStartText(void) {
    if (gPadTypes[0] == 3) {
        return D_80091A28;
    }
    return D_80091A14;
}

extern s16 D_800B61C4;

void startNewGame(void) {
    gGameMode = 3;
    gMovieFramesLeft = 1;
    D_800B61C4 = 0;
    gScore = 0;
    gPendingScore = 0;
    gLives = 3;
    gPlayTime = 0;
    gTurbos = 3;
    gStage = 0;
    gLevel = gStageInfo[0].level;
}

typedef struct {
    u8 pad0[0x17];
    u8 lives;
    u8 stage;
    u8 pad19;
    u8 turbos;
    u8 pad1B;
    u16 scoreLo;
    u16 scoreHi;
    u8 pad20[0x2D0];
} Unk800516A0_Map;

typedef struct {
    Unk800516A0_Map maps[8];
} Unk800516A0;

void continueGame(void) {
    gGameMode = 3;
    gMovieFramesLeft = 1;
    D_800B61C4 = 0;
    gTurbos = ((Unk800516A0 *)gSaveData)->maps[gSaveData->currentPlayer].turbos;
    gPendingScore = 0;
    gScore = ((Unk800516A0 *)gSaveData)->maps[gSaveData->currentPlayer].scoreLo;
    gScore += ((Unk800516A0 *)gSaveData)->maps[gSaveData->currentPlayer].scoreHi << 16;
    gLives = ((Unk800516A0 *)gSaveData)->maps[gSaveData->currentPlayer].lives;
    gPlayTime = 0;
    gStage = ((Unk800516A0 *)gSaveData)->maps[gSaveData->currentPlayer].stage;
    gLevel = gStageInfo[gStage].level;
}

void exitGame(void) {
    gGameMode = 9;
}

void resetMenu(Unk800517F0 *p) {
    s16 i;

    p->unk40 = 0;
    i = 5;
    do {
        p->state[i] = 0;
        p->fade[i] = 0x1000;
    } while (i--);
    p->pedalPos = 0;
    p->state[0] = 2;
    p->unk3C = 0;
}

typedef struct {
    u8 pad0[0x1C];
    u8 *page;
} Unk80051864;

extern u8 gPauseMenu[];

void openPauseMenu(Unk80051864 *obj) {
    obj->page = gPauseMenu;
    resetMenu(obj);
}

typedef struct {
    u8 pad0[0x3A];
    s16 open;
} Unk8005185C;

void closeMenu(Unk8005185C *obj) {
    obj->open = 0;
}

extern u8 *gMenuPages[];
typedef struct {
    u8 pad0[0x20];
    struct {
        s32 value;
        u8 pad4[0x10];
    } items[5];
} MenuPage;

extern MenuPage gOptionsMenu;
extern MenuPage gPedalMenu;

void openMenuPage(Unk80051864 *obj, s16 i) {
    u8 *p = gMenuPages[i];

    obj->page = p;
    if (p == (u8 *)&gOptionsMenu && gPadTypes[0] == 3) {
        obj->page = (u8 *)&gPedalMenu;
    }
    resetMenu(obj);
}

void closeMenu2(Unk8005185C *obj) {
    obj->open = 0;
}

void quitToTitle(Unk8005185C *obj, s32 unused) {
    gGameMode = 2;
    obj->open = 0;
}

void updatePedalRange(void);

void drawPedalSlider(s16 t, s32 y) {
    POLY_G4 *p = gNextPrim;
    s16 c;

    if (t == 4) {
        updatePedalRange();
    }
    p->x0 = p->x2 = 0xC0;
    p->x1 = p->x3 = 0x11A;
    p->y0 = p->y1 = y - 8;
    p->y2 = p->y3 = y + 8;
    p->r0 = 100;
    p->g0 = 0;
    p->b0 = 0;
    p->r2 = 100;
    p->g2 = 0;
    p->b2 = 0;
    p->r3 = 160;
    p->g3 = 60;
    p->b3 = 30;
    p->r1 = 160;
    p->g1 = 60;
    p->b1 = 30;
    SetPolyG4(p);
    AddPrim(gCurOt + 2, p);
    p++;
    p->x0 = p->x2 = lerp12(0xC0, 0x11A, gOptions->pedalMin);
    p->x1 = p->x3 = lerp12(0xC4, 0x11E, gOptions->pedalMin);
    p->y0 = p->y1 = y - 9;
    p->y2 = p->y3 = y + 9;
    c = lerp12(0x78, 0xFF, t);
    p->r0 = 0;
    p->g0 = c;
    p->b0 = 0;
    p->r1 = 0;
    p->g1 = c;
    p->b1 = 0;
    c >>= 1;
    p->r2 = c;
    p->g2 = c;
    p->b2 = c;
    p->r3 = c;
    p->g3 = c;
    p->b3 = c;
    SetPolyG4(p);
    AddPrim(gCurOt + 1, p);
    p++;
    p->x0 = p->x2 = lerp12(0xC0, 0x11A, gOptions->pedalMax);
    p->x1 = p->x3 = lerp12(0xC4, 0x11E, gOptions->pedalMax);
    p->y0 = p->y1 = y - 9;
    p->y2 = p->y3 = y + 9;
    c = lerp12(0x78, 0xFF, t);
    p->r0 = 0;
    p->g0 = 0;
    p->b0 = c;
    p->r1 = 0;
    p->g1 = 0;
    p->b1 = c;
    c >>= 1;
    p->r2 = c;
    p->g2 = c;
    p->b2 = c;
    p->r3 = c;
    p->g3 = c;
    p->b3 = c;
    SetPolyG4(p);
    AddPrim(gCurOt + 1, p);
    p++;
    p->x0 = p->x2 = lerp12(0xC0, 0x11A, gOptions->pedalCentre);
    p->x1 = p->x3 = lerp12(0xC2, 0x11C, gOptions->pedalCentre);
    p->y0 = p->y1 = y - 7;
    p->y2 = p->y3 = y + 7;
    c = 255;
    p->r0 = c;
    p->g0 = c;
    p->b0 = c;
    p->r1 = c;
    p->g1 = c;
    p->b1 = c;
    p->r2 = c;
    p->g2 = c;
    p->b2 = c;
    p->r3 = c;
    p->g3 = c;
    p->b3 = c;
    SetPolyG4(p);
    AddPrim(gCurOt + 1, p++);
    gNextPrim = p;
}

void drawSlider(s16 t, s32 y) {
    s16 top = y - 8;
    s16 bottom = y + 8;
    POLY_G4 *p = gNextPrim;
    s16 c;

    p->x0 = p->x2 = 0xC0;
    p->x1 = p->x3 = 0x11A;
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
    AddPrim(gCurOt + 2, p++);
    p->x0 = p->x2 = lerp12(0xC0, 0x106, t);
    p->x1 = p->x3 = lerp12(0xC4, 0x11A, t);
    p->y0 = p->y1 = y - 9;
    p->y2 = p->y3 = y + 9;
    c = lerp12(0x78, 0xFF, t);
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
    AddPrim(gCurOt + 1, p++);
    gNextPrim = p;
}

extern s16 gAimPos;

void updatePedalRange(void) {
    s16 v;

    updatePedals();
    v = gAimPos * 16;
    if (gMaskCross & gPadPressed[0]) {
        gOptions->pedalCentre = v;
        gOptions->pedalMin = v;
        gOptions->pedalMax = v;
    }
    if (v < 0) {
        v = 0;
    }
    if (v >= 0xFFF) {
        v = 0x1000;
    }
    if (v < gOptions->pedalMin) {
        gOptions->pedalMin = v;
    }
    if (gOptions->pedalMax < v) {
        gOptions->pedalMax = v;
    }
}

typedef struct {
    s32 vol;
    u8 pad4[0x10];
} Unk80051E7C_Ch;

typedef struct {
    u8 pad0[0x20];
    Unk80051E7C_Ch ch[1];
} Unk80051E7C_Chs;

typedef struct {
    u8 pad0[0x1C];
    Unk80051E7C_Chs *chs;
    u8 pad20[0x18];
    s16 cur;
} Unk80051E7C;

void updateSlider(Unk80051E7C *s) {
    Unk80051E7C_Chs *chs = s->chs;

    if (gMaskRight & gPadHeld[0]) {
        chs->ch[s->cur].vol = stepTowards((s16)chs->ch[s->cur].vol, 0x1000, 0x80);
        func_80053AA8();
    }
    if (gMaskLeft & gPadHeld[0]) {
        chs->ch[s->cur].vol = stepTowards((s16)chs->ch[s->cur].vol, 0, 0x80);
        func_80053AA8();
    }
}

typedef struct {
    char *text;
    s32 kind;
    s32 unk8;
    s32 unkC;
    s32 value;
} Unk80051F74_Item;

typedef struct {
    s16 x;
    s16 y;
    s16 scale;
    s16 step;
    char *title;
    s16 clut;
    s16 padE;
    Unk80051F74_Item item[1];
} Unk80051F74_Page;

typedef struct {
    u8 pad0[0x1C];
    Unk80051F74_Page *page;
    s16 fade[6];
    s16 state[6];
    s16 pedalPos;
    s16 pad3A;
    s16 ang;
} Unk80051F74;

extern u8 D_800B5704[];
extern u8 D_800B5708[];
extern u8 D_800B570C[];
extern u8 gColorBlack[];
extern s16 gSinTable[];
extern s16 gTextLeftAlign;
extern u8 *skipToDigit(u8 *s);

s16 drawMenu(Unk80051F74 *m, s16 shadow) {
    Unk80051F74_Page *d = m->page;
    CVECTOR a;
    CVECTOR b;
    s16 i = 0;
    s16 x = d->x;
    s16 y = d->y;
    s16 h;
    s16 scale;
    s16 *sin;
    s16 *tab;
    s16 size;
    u8 *top;
    u8 *bottom;

    size = gSinTable[m->ang] * 7 >> 4;
    drawText(gScreenWidth >> 1, y, getText(d->title), size, 0x600, D_800B5704, D_800B570C);
    tab = gSinTable;
    if (shadow) {
        gTextOt = 2;
        drawTextSemi((gScreenWidth >> 1) + 6, y + 3, getText(d->title), size, 0x600, gColorBlack, gColorBlack);
    }
    y += 44;
    sin = tab;
    while (d->item[i].text != NULL) {
        switch (m->state[i]) {
        case 0:
            top = bottom = D_800B5708;
            break;
        case 2:
            m->state[i] = 1;
        case 1:
            top = D_800B5704;
            bottom = D_800B570C;
            break;
        }
        a.r = lerp12(top[0], 255, m->fade[i]);
        a.g = lerp12(top[1], 255, m->fade[i]);
        a.b = lerp12(top[2], 255, m->fade[i]);
        b.r = lerp12(bottom[0], 255, m->fade[i]);
        b.g = lerp12(bottom[1], 255, m->fade[i]);
        b.b = lerp12(bottom[2], 255, m->fade[i]);
        if (m->fade[i] > 0) {
            m->fade[i] -= 0x400;
        } else {
            m->fade[i] = 0;
        }
        if (d->item[i].kind == -2) {
            h = d->step;
            gTextLeftAlign = -1;
            drawText(x, y, getText(d->item[i].text), 0x600, h, (u8 *)&a, (u8 *)&b);
            if (shadow) {
                gTextOt = 2;
                gTextLeftAlign = -1;
                drawTextSemi(x + 6, y + 3, getText(d->item[i].text), 0x600, h, gColorBlack, gColorBlack);
            }
            drawPedalSlider(m->pedalPos, y);
        } else if (d->item[i].kind == -1) {
            scale = sin[m->ang] * d->scale >> 12;
            h = d->step;
            *skipToDigit(getText(d->item[i].text)) = gSaveData->currentPlayer + 0x31;
            drawText(x, y, getText(d->item[i].text), scale, h, (u8 *)&a, (u8 *)&b);
            if (shadow) {
                gTextOt = 2;
                drawTextSemi(x + 6, y + 3, getText(d->item[i].text), scale, h, gColorBlack, gColorBlack);
            }
        } else if (d->item[i].kind == 0) {
            scale = sin[m->ang] * d->scale >> 12;
            h = d->step;
            gTextLeftAlign = -1;
            drawText(x, y, getText(d->item[i].text), scale, h, (u8 *)&a, (u8 *)&b);
            if (shadow) {
                gTextOt = 2;
                gTextLeftAlign = -1;
                drawTextSemi(x + 6, y + 3, getText(d->item[i].text), scale, h, gColorBlack, gColorBlack);
            }
            drawSlider(d->item[i].value, y);
        } else {
            scale = sin[m->ang] * d->scale >> 12;
            h = d->step;
            gTextLeftAlign = d->clut;
            drawText(x, y, getText(d->item[i].text), scale, h, (u8 *)&a, (u8 *)&b);
            if (shadow) {
                gTextOt = 2;
                gTextLeftAlign = d->clut;
                drawTextSemi(x + 6, y + 3, getText(d->item[i].text), scale, h, gColorBlack, gColorBlack);
            }
        }
        i++;
        y += (d->step * 15 >> 9) + 1;
    }
    if (m->ang < 0x400) {
        m->ang += 0x100;
    } else {
        m->ang = 0x400;
    }
    return y;
}

void flipMenuFrame(void) {
    s16 buf;
    s16 idx;
    u8 unused[8];

    gDrawSteps = gDrawStepsNormal;
    flushKeyOns();
    latchPadEvents();
    idx = gDrawStep;
    gDrawStep = gDrawStep + 1;
    buf = gDrawSteps[idx].dispBuffer;
    if (gDrawSteps[gDrawStep].dispBuffer == -1) {
        gDrawStep = 0;
    }
    if (buf != gDrawSteps[gDrawStep].dispBuffer) {
        if (gDrawSteps[gDrawStep].dispBuffer == gShownDispBuffer) {
            VSync(0);
        }
        gWantedDispBuffer = buf;
    }
    PutDrawEnv(&gDrawEnvs[gDrawSteps[gDrawStep].drawEnv].draw);
    DrawOTag(gCurOt + 0x3FF);
    DrawSync(0);
    gFrameIndex = (gFrameIndex + 1) & 1;
    gFlipCount++;
    ClearOTagR(gCurOt, 3);
}

void func_80052818(void) {
    u8 unused[24];
}

typedef struct {
    s32 text;
    s32 kind;
    void (*fn)(void *p, s32 arg);
    s32 arg;
    s32 value;
} Unk80052824_Item;

typedef struct {
    u8 pad0[0xE];
    s16 canGoBack;
    Unk80052824_Item items[1];
} Unk80052824_Page;

typedef struct {
    u8 pad0[0x1C];
    Unk80052824_Page *page;
    s16 fade[6];
    s16 state[6];
    s16 cur;
} Unk80052824;

extern u16 gMaskDown;
extern u16 gMaskTriangle;
extern u8 gTextPressIToSetCentre[];
extern u8 gTextThenTwistToCalibrate[];
extern u8 gTextUseLeftAndRightTo[];
extern u8 gColorPeach[];
extern u8 gColorBlack[];

void updateMenu(p, a, y, c)
Unk80052824 *p;
s16 a;
s16 y;
s32 c;
{
    Unk80052824_Page *page = p->page;
    Unk80052824_Item *item = &page->items[p->cur];
    s32 kind;

    if (gMaskDown & gPadPressed[0]) {
        playMenuMoveSound();
        p->state[p->cur] = 0;
        p->cur++;
        if (page->items[p->cur].text == 0) {
            p->cur = 0;
        }
        p->state[p->cur] = 2;
        p->fade[p->cur] = 0x1000;
    }
    if (gMaskUp[0] & gPadPressed[0]) {
        playMenuMoveSound();
        p->state[p->cur] = 0;
        p->cur--;
        if (p->cur == -1) {
            while (page->items[p->cur + 1].text != 0) {
                p->cur++;
            }
        }
        p->state[p->cur] = 2;
        p->fade[p->cur] = 0x1000;
    }
    if ((gMaskTriangle & gPadPressed[0]) && page->canGoBack != 0) {
        playMenuMoveSound();
        openMenuPage((Unk80051864 *)p, page->canGoBack);
    }
    if (a != 0) {
        if (item->kind == -2) {
            if (gPlayTime & 0x40) {
                drawText(0xA0, y + 4, getText(gTextPressIToSetCentre), 0x500, 0x300, gColorPeach, gColorDarkRed);
            } else {
                drawText(0xA0, y + 4, getText(gTextThenTwistToCalibrate), 0x500, 0x300, gColorPeach, gColorDarkRed);
            }
        } else if (item->kind <= 0) {
            drawText(0xA0, y + 4, getText(gTextUseLeftAndRightTo), 0x400, 0x300, gColorPeach, gColorDarkRed);
            drawTextSemi(0xA6, y + 7, getText(gTextUseLeftAndRightTo), 0x400, 0x300, gColorBlack, gColorBlack);
        } else {
            drawText(0xA0, y + 4, getText(getStartText()), 0x600, 0x300, gColorPeach, gColorDarkRed);
            drawTextSemi(0xA6, y + 7, getText(getStartText()), 0x600, 0x300, gColorBlack, gColorBlack);
        }
    }
    kind = item->kind;
    if (kind == 0) {
        updateSlider((Unk80051E7C *)p);
    } else if (kind == -1) {
        changePlayer();
    } else if (gPadPressed[0] & gMaskUp[kind]) {
        playMenuMoveSound();
        item->fn(p, item->arg);
    }
}

extern s32 gPad2Held;

s16 drawMenu();

void titleMenuTask(void) {
    void *p = gCurTask->vals;

    updatePedals();
    flushKeyOns();
    if (gGameMode == 9) {
        removeCurrentTask();
        return;
    }
    drawText(0xA0, 0x4B, getText(gTextDieHard), 0xA28, 0x800, gColorDarkRed, gColorRed);
    drawText(0xA0, 0x87, getText(gTextWithAVengeance), 0x800, 0x400, gColorRed, gColorDarkRed);
    updateMenu(p, 0, 0, 0);
    drawMenu(p, 0, 0);
    if (*(volatile u32 *)gPadHeld != 0 || gPad2Held != 0) {
        gSaveData->attractMode = 0;
    }
}

typedef struct {
    u8 pad0[0x1C];
    u8 *table;
    u8 pad20[0x26];
    s16 unk46;
} Unk80052DB4;

extern u8 D_8009363C[];
extern u8 D_800935B4[];

void titleMenuTask(void);

void titleMenuInitTask(void) {
    Unk80052DB4 *p = (Unk80052DB4 *)gCurTask->vals;

    restoreMasterVolume();
    initVoices();
    updatePedals();
    if (gSaveData->maps[gSaveData->currentPlayer][0x18]) {
        p->table = D_8009363C;
    } else {
        p->table = D_800935B4;
    }
    p->unk46 = 1;
    resetMenu((Unk800517F0 *)p);
    gCurTask->func = titleMenuTask;
}

typedef struct {
    u8 c[4];
} Color4;

typedef struct {
    u32 ot[0x400];
    u32 ot2[7];
    u8 *prim;
    u8 data[0x13884];
} FrameBuf;

typedef struct {
    u8 *prims[2];
    u8 pad8[8];
    u8 *sprites[2];
    u8 pad18[4];
    void *page;
    s16 unk20[6];
    s16 unk2C[6];
    s16 selected;
    s16 open;
    s16 unk3C;
    s16 holdTimer;
    s16 unk40;
    s16 unk42;
    s16 unk44;
} Unk80052E70;

extern FrameBuf gFrameBuffers[2];
extern Color4 D_800B58A4;
extern Color4 D_800B58A8;
extern Color4 D_800B58AC;
extern s16 gVblankPaused;
extern s16 gCardOverwrite;
extern s16 gSoundOff;
extern s16 D_800B5DF4;
extern u16 gMaskSelect;
extern volatile s32 gPadReleased[];
void pauseTask(void) {
    Unk80052E70 *d = (Unk80052E70 *)gCurTask->vals;
    Color4 c0 = D_800B58A4;
    Color4 c1 = D_800B58A8;
    Color4 c2 = D_800B58AC;
    void *page = d->page;
    s16 i;
    s16 y;
    u16 frame;

    if (gGameMode != 3 || gScoreScreenOn != 0) {
        return;
    }
    if (d->unk42 != 0) {
        if (gPadTypes[0] != 0) {
            if (gMaskSelect & *(volatile u32 *)gPadHeld) {
                if (gMaskStart & *(volatile u32 *)gPadHeld) {
                    d->holdTimer += 2;
                    if ((s16)(d->holdTimer - 1) > 60) {
                        quitToTitle(d, 0);
                    }
                    return;
                }
                d->holdTimer = 0;
                return;
            }
            if (!(gMaskStart & gPadPressed[0])) {
                d->holdTimer = 0;
                return;
            }
        }
        d->page = gPauseMenu;
        resetMenu((Unk800517F0 *)d);
        if (gLoadedLevel == 5) {
            d->unk44 = 8;
            d->unk42 = 0;
            return;
        }
    }
    if (d->unk44 != 0 && gDrawSteps != gDrawStepsNormal) {
        d->unk42 = 0;
        return;
    }
    frame = gFrameIndex;
    d->unk44 = 0;
    DrawSync(0);
    ClearOTagR(gCurOt, 10);
    gFrameIndex ^= 1;
    for (i = 0; i < 0x401; i++) {
        gFrameBuffers[gFrameIndex].ot[i] = gCurOt[i];
    }
    gVblankPaused = -1;
    d->prims[0] = gFrameBuffers[gFrameIndex].prim;
    d->sprites[0] = gFrameBuffers[gFrameIndex].data;
    d->prims[1] = gFrameBuffers[gFrameIndex].prim + 0x7000;
    d->sprites[1] = gFrameBuffers[gFrameIndex].data + 0x9C40;
    gFrameIndex ^= 1;
    d->open = -1;
    d->unk42 = -1;
    muteAllVoices();
    muteCdAudio();
    gCardOverwrite = 0;
    while (d->open != 0 || gFrameIndex == (s16)frame) {
        if (gDebugView != 0 && (gMaskTriangle & gPadPressed[1])) {
            gSaveData->textStyle = (gSaveData->textStyle + 1) % 6;
        }
        flipMenuFrame();
        updatePedals();
        updateCdAudio();
        if ((gMaskTriangle & gPadPressed[0]) && page == gPauseMenu) {
            playMenuMoveSound();
            D_800B5DF4 = 0;
            nextView();
            d->unk44 = 1;
            d->unk42 = 0;
            d->open = 0;
            gFrameStep = 0;
        }
        gRawFT4Start = (u8 *)(gNextRawFT4 = (PackedFT4 *)d->sprites[gFrameIndex]);
        gPrimStart = gNextPrim = d->prims[gFrameIndex];
        gOptionsMenu.items[0].value = gSaveData->musicVolume;
        gOptionsMenu.items[1].value = gSaveData->soundVolume;
        gOptionsMenu.items[3].value = gSaveData->gore;
        gPedalMenu.items[0].value = gSaveData->musicVolume;
        gPedalMenu.items[1].value = gSaveData->soundVolume;
        gPedalMenu.items[3].value = gSaveData->gore;
        y = drawMenu(d, -1, -1);
        updateMenu(d, -1, y, -1);
        if (d->page == &gPedalMenu) {
            gSaveData->musicVolume = gPedalMenu.items[0].value;
            gSaveData->soundVolume = gPedalMenu.items[1].value;
            gSaveData->gore = gPedalMenu.items[3].value;
            if (gPadTypes[0] != 3) {
                d->page = &gOptionsMenu;
                resetMenu((Unk800517F0 *)d);
            }
        }
        if (d->page == &gOptionsMenu) {
            gSaveData->musicVolume = gOptionsMenu.items[0].value;
            gSaveData->soundVolume = gOptionsMenu.items[1].value;
            gSaveData->gore = gOptionsMenu.items[3].value;
            if (gPadTypes[0] == 3) {
                d->page = &gPedalMenu;
                resetMenu((Unk800517F0 *)d);
            }
        }
        if (d->page == &gOptionsMenu || d->page == &gPedalMenu) {
            if (d->selected == 1) {
                if ((gMaskCross & gPadPressed[0]) || (gMaskLeft & gPadReleased[0]) || (gMaskRight & gPadReleased[0])) {
                    playMenuSelectSound();
                }
            } else if (d->selected == 0) {
                restoreVolumes();
                goto done;
            }
        }
        muteCdAudio();
    done:
        if (gGameMode == 9) {
            d->open = 0;
        }
        if (gMaskStart & gPadPressed[0]) {
            d->open = 0;
        }
        if ((s16)readCheatKeys() != 0) {
            d->open = 0;
        }
    }
    flipMenuFrame();
    gVblankPaused = 0;
    gRawFT4Start = (u8 *)(gNextRawFT4 = (PackedFT4 *)gFrameBuffers[gFrameIndex].data);
    gPrimStart = gNextPrim = gFrameBuffers[gFrameIndex].prim;
    if (gGameMode != 2) {
        restoreVoiceVolumes();
        restoreVolumes();
    } else {
        stopCdAudio();
        gSoundOff = -1;
    }
}

INCLUDE_SDATA("asm/dh3/nonmatchings/ui/menu", D_800B58A4);

INCLUDE_SDATA("asm/dh3/nonmatchings/ui/menu", D_800B58A8);

INCLUDE_SDATA("asm/dh3/nonmatchings/ui/menu", D_800B58AC);

typedef struct {
    u8 pad0[0x18];
    s16 unk18;
    u8 pad1A[0x24];
    s16 unk3E;
    u8 pad40[2];
    s16 unk42;
    s16 unk44;
} Unk80053644;

extern s16 D_800B6434;
extern s16 gPauseResult;
extern u8 D_80093284[];
extern u8 D_8009341C[];
extern u8 D_800934A4[];
extern u8 D_8009352C[];
extern u8 *D_800BA6F0;
extern u8 *D_800BA6F4;
extern u8 *D_800BA6F8;
extern u8 *D_800BA6FC;
extern u8 *D_800BA700;
extern u8 *D_800BA704;
extern u8 *D_800BA708;

void pauseTask(void);

void pauseInitTask(void) {
    Unk80053644 *d;

    d = (Unk80053644 *)gCurTask->vals;
    gCurTask->r = 0xFF;
    gCurTask->g = 0;
    gCurTask->b = 0;
    d->unk18 = -1;
    d->unk3E = 0;
    d->unk42 = -1;
    d->unk44 = 0;
    D_800B6434 = 0;
    gPauseResult = 0;
    D_800BA6F0 = gPauseMenu;
    D_800BA6F4 = gPauseMenu;
    D_800BA6F8 = D_80093284;
    D_800BA6FC = (u8 *)&gOptionsMenu;
    D_800BA700 = D_8009341C;
    D_800BA704 = D_800934A4;
    D_800BA708 = D_8009352C;
    gCurTask->func = pauseTask;
}

typedef struct {
    char text[16];
} Unk80053718_Name;

extern s32 gPad2Pressed;

void levelSelectTask(void) {
    Unk80053718_Name names[13] = {
        { "HARLEM" },
        { "WALL STREET" },
        { "CHINA TOWN" },
        { "PARK" },
        { "QUAY" },
        { "SUBWAY" },
        { "HARLEM" },
        { "WALL STREET" },
        { "CHINA TOWN" },
        { "PARK" },
        { "QUAY" },
        { "SUBWAY" },
        { "AQUADUCT" },
    };

    drawText(0xA0, 0x50, "X TO LOAD LEVEL", 2000, 1000, D_800B56E8, gColorRed);
    drawNumber(0xA0, 0x6E, gStage + 1, 2000, 1000, D_800B56E8, gColorRed);
    drawText(0xA0, 0x8C, names[(s16)gStageInfo[gStage].level].text, 3000, 1000, D_800B56E8, gColorRed);
    if (gMaskRight & *(volatile s32 *)&gPad2Pressed) {
        gStage = (gStage + 1) % 16;
    }
    if (gMaskLeft & *(volatile s32 *)&gPad2Pressed) {
        gStage = (gStage + 15) % 16;
    }
    if (gMaskCross & *(volatile s32 *)&gPad2Pressed) {
        gLoadedLevel = -1;
        gLevel = gStageInfo[gStage].level;
        removeCurrentTask();
        gEndReason = 3;
    }
    if (gMaskSelect & *(volatile s32 *)&gPad2Pressed) {
        removeCurrentTask();
    }
    drawText(0xA0, 0x28, "A TO TOGGLE CLOCK", 1400, 1000, gColorGreen, gColorGreen);
    if (gMaskTriangle & *(volatile s32 *)&gPad2Pressed) {
        gOptions->timerOn = gOptions->timerOn == 0;
        removeCurrentTask();
    }
}

void levelSelectTask(void);

void openLevelSelect(void) {
    createPlainTask(levelSelectTask, 2);
}

extern s16 gArrowX;
extern s16 gArrowY;
extern s16 gArrowSize;
extern s16 gScoreScale;
extern s16 D_800B6256;

void func_80053A64(void) {
    gArrowX = 0x30;
    gArrowY = 0x32;
    gArrowSize = 0x190;
    gScoreScale = 0x580;
    D_800B6256 = 0x400;
}

void func_80053AA8(void) {
}
