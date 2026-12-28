#include "common.h"
#include "pad_masks.h"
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

void openPauseMenu(MenuState *obj);
void closeMenu(MenuState *obj);
void closeMenu2(MenuState *obj);

/* never read */
MenuPage gUnusedMappersMenu = {
    160,
    60,
    2048,
    1024,
    "MAPPERS",
    0,
    0,
    {
        {"USE EDITOR", 6, closeMenu, 0, 0},
        {"EDITOR OFF", 6, openPauseMenu, 0, 0},
        {"CONTINUE", 6, closeMenu2, 0, 0},
    },
};

void closeMenu2(MenuState *obj);
extern char gTextContinue[];
extern char gTextOptions[];
extern char gTextPauseMode[];
extern char gTextQuit[];
void openMenuPage(MenuState *obj, s16 i);

MenuPage gPauseMenu = {
    160,
    58,
    2048,
    1024,
    gTextPauseMode,
    0,
    0,
    {
        {gTextContinue, 6, closeMenu2, 0, 0},
        {gTextQuit, 6, openMenuPage, 3, 0},
        {gTextOptions, 6, openMenuPage, 4, 0},
    },
};

extern char gTextNo[];
extern char gTextNotReallySure[];
extern char gTextQuit2[];
extern char gTextYes[];
void quitToTitle(MenuState *obj, s32 unused);

MenuPage gQuitMenu = {
    160,
    58,
    2048,
    1024,
    gTextQuit2,
    0,
    1,
    {
        {gTextNo, 6, closeMenu2, 0, 0},
        {gTextYes, 6, quitToTitle, 0, 0},
        {gTextNotReallySure, 6, openMenuPage, 5, 0},
    },
};

extern char gTextBlood[];
extern char gTextMusic[];
extern char gTextSaveToSlot[];
extern char gTextSound[];
void updateSlider();

MenuPage gOptionsMenu = {
    60,
    50,
    2048,
    768,
    gTextOptions,
    -1,
    1,
    {
        {gTextMusic, 0, updateSlider, 0, 0},
        {gTextSound, 0, updateSlider, 1, 0},
        {gTextSaveToSlot, 6, openMenuPage, 7, 0},
        {gTextBlood, 0, updateSlider, 3, 0},
    },
};

extern char gTextAnalog[];
void updatePedalRange(void);

MenuPage gPedalMenu = {
    60,
    42,
    2048,
    768,
    gTextOptions,
    -1,
    1,
    {
        {gTextMusic, 0, updateSlider, 0, 0},
        {gTextSound, 0, updateSlider, 1, 0},
        {gTextSaveToSlot, 6, openMenuPage, 7, 0},
        {gTextBlood, 0, updateSlider, 3, 0},
        {gTextAnalog, -2, updatePedalRange, 3, 0},
    },
};

extern char gTextAskAFriend[];
extern char gTextDoYouWantTo[];
extern char gTextThinkAboutIt[];
extern char gTextTryAgain[];

MenuPage gThinkMenu = {
    160,
    58,
    2048,
    1024,
    gTextDoYouWantTo,
    0,
    3,
    {
        {gTextThinkAboutIt, 6, openMenuPage, 2, 0},
        {gTextAskAFriend, 6, openMenuPage, 6, 0},
        {gTextTryAgain, 6, openMenuPage, 3, 0},
    },
};

extern char gTextBlank[];
extern char gTextGetALife[];

MenuPage gGetALifeMenu = {160, 80, 2048, 1024, gTextGetALife, 0, 5, {{gTextBlank, 6, closeMenu2, 0, 0}}};

void changePlayer(void);
extern char gTextSaveGame[];
extern char gTextUseSlot0[];
void saveGame(s32 menu, s16 mode);

MenuPage gSaveMenu = {
    160,
    50,
    2048,
    1024,
    gTextSaveGame,
    0,
    4,
    {
        {gTextNo, 6, closeMenu2, 0, 0},
        {gTextYes, 6, saveGame, 0, 0},
        {gTextUseSlot0, -1, changePlayer, 0, 0},
    },
};

void exitGame(void);
extern char gTextExit[];
extern char gTextPlayGame[];
void startNewGame(void);

MenuPage gTitleMenu = {
    160,
    130,
    1536,
    512,
    gTextBlank,
    0,
    0,
    {{gTextPlayGame, 16, startNewGame, 0, 0}, {gTextExit, 16, exitGame, 0, 0}},
};

void continueGame(void);
extern char gTextContinueGame[];
extern char gTextNewGame[];

MenuPage gTitleContinueMenu = {
    160,
    122,
    1536,
    512,
    gTextBlank,
    0,
    0,
    {
        {gTextContinueGame, 16, continueGame, 0, 0},
        {gTextNewGame, 16, startNewGame, 0, 0},
        {gTextExit, 16, exitGame, 0, 0},
    },
};

StageInfo gStageInfo[] = {
    {0, 0, 0, 0, 1, 0},
    {5, 0, 1, 5, 0, -1},
    {3, 0, 0, 1, 2, 0},
    {5, 1, 1, 5, 0, -1},
    {8, 0, 0, 2, 2, 0},
    {5, 2, 1, 5, 0, -1},
    {7, 0, 0, 3, 2, 0},
    {9, 0, 0, 1, 2, 0},
    {2, 0, 0, 2, 1, 0},
    {5, 3, 1, 5, 0, -1},
    {6, 0, 0, 0, 2, 0},
    {1, 0, 0, 3, 3, 0},
    {12, 0, 1, 6, 0, -1},
    {4, 0, 0, 4, 3, 0},
    {12, 1, 1, 6, 0, -1},
    {10, 0, 0, 4, 4, 0},
};

StageBackColor gStageBackColors[] = {
    {90, 90, 90},
    {0, 0, 0},
    {84, 99, 48},
    {0, 0, 0},
    {32, 32, 32},
    {0, 0, 0},
    {80, 80, 80},
    {84, 99, 48},
    {32, 32, 32},
    {0, 0, 0},
    {70, 70, 70},
    {80, 80, 80},
    {0, 0, 0},
    {30, 36, 38},
    {0, 0, 0},
    {30, 36, 38},
};

ColorPair gSkyColors[] = {
    {58, 89, 219, 0, 198, 198, 255},
    {38, 38, 204, 0, 198, 198, 255},
    {38, 38, 204, 0, 198, 198, 255},
    {25, 25, 219, 0, 198, 198, 255},
    {25, 25, 219, 0, 198, 198, 255},
    {8, 8, 196, 0, 196, 196, 255},
    {8, 8, 196, 0, 196, 196, 255},
    {0, 0, 186, 0, 204, 204, 255},
    {35, 48, 168, 0, 196, 198, 247},
    {68, 84, 150, 0, 186, 192, 242},
    {68, 84, 150, 0, 186, 192, 242},
    {91, 104, 135, 0, 178, 191, 229},
    {0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 12},
    {0, 4, 0, 0, 0, 0, 0, 8},
    {0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0},
};

extern s16 gUnusedViewFlag;

void func_80051410(void) {
    gUnusedViewFlag = -1;
}

void changePlayer(void) {
    if ((gPadMasks.right & gPadPressed[0]) || (gPadMasks.cross & gPadPressed[0])) {
        playMenuMoveSound();
        gSaveData->currentPlayer++;
    }
    if (gPadMasks.left & gPadPressed[0]) {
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
                gPadPressed[0] |= gPadMasks.cross;
                *(volatile s32 *)gPadPressedMapped |= gPadMasks.cross;
            }
            gAccelHeld = 0;
        } else {
            gAccelHeld = -1;
        }
        if (gBrakePedal > 0x80) {
            if (gBrakeHeld != 0) {
                gPadPressed[0] |= gPadMasks.cross;
                *(volatile s32 *)gPadPressedMapped |= gPadMasks.cross;
            }
            gBrakeHeld = 0;
        } else {
            gBrakeHeld = -1;
        }
    }
}

extern u8 gTextPressI[];
extern u8 gTextPressX[];

u8 *getStartText(void) {
    if (gPadTypes[0] == 3) {
        return gTextPressI;
    }
    return gTextPressX;
}

extern s16 gUnusedNewGame;

void startNewGame(void) {
    gGameMode = 3;
    gMovieFramesLeft = 1;
    gUnusedNewGame = 0;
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
} SavedGame;

typedef struct {
    SavedGame maps[8];
} SaveReader;

void continueGame(void) {
    gGameMode = 3;
    gMovieFramesLeft = 1;
    gUnusedNewGame = 0;
    gTurbos = ((SaveReader *)gSaveData)->maps[gSaveData->currentPlayer].turbos;
    gPendingScore = 0;
    gScore = ((SaveReader *)gSaveData)->maps[gSaveData->currentPlayer].scoreLo;
    gScore += ((SaveReader *)gSaveData)->maps[gSaveData->currentPlayer].scoreHi << 16;
    gLives = ((SaveReader *)gSaveData)->maps[gSaveData->currentPlayer].lives;
    gPlayTime = 0;
    gStage = ((SaveReader *)gSaveData)->maps[gSaveData->currentPlayer].stage;
    gLevel = gStageInfo[gStage].level;
}

void exitGame(void) {
    gGameMode = 9;
}

void resetMenu(MenuState *p) {
    s16 i;

    p->unk40 = 0;
    i = 5;
    do {
        p->itemColor[i] = 0;
        p->flash[i] = 0x1000;
    } while (i--);
    p->selected = 0;
    p->itemColor[0] = 2;
    p->openAngle = 0;
}

void openPauseMenu(MenuState *obj) {
    obj->page = &gPauseMenu;
    resetMenu(obj);
}

void closeMenu(MenuState *obj) {
    obj->open = 0;
}

extern MenuPage *gMenuPages[];

void openMenuPage(MenuState *obj, s16 i) {
    MenuPage *p = gMenuPages[i];

    obj->page = p;
    if (p == &gOptionsMenu && gPadTypes[0] == 3) {
        obj->page = &gPedalMenu;
    }
    resetMenu(obj);
}

void closeMenu2(MenuState *obj) {
    obj->open = 0;
}

void quitToTitle(MenuState *obj, s32 unused) {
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
    if (gPadMasks.cross & gPadPressed[0]) {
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
} SoundChannel;

typedef struct {
    u8 pad0[0x20];
    SoundChannel ch[1];
} SoundChannels;

typedef struct {
    u8 pad0[0x1C];
    SoundChannels *chs;
    u8 pad20[0x18];
    s16 cur;
} SoundMenu;

void updateSlider(SoundMenu *s) {
    SoundChannels *chs = s->chs;

    if (gPadMasks.right & gPadHeld[0]) {
        chs->ch[s->cur].vol = stepTowards((s16)chs->ch[s->cur].vol, 0x1000, 0x80);
        func_80053AA8();
    }
    if (gPadMasks.left & gPadHeld[0]) {
        chs->ch[s->cur].vol = stepTowards((s16)chs->ch[s->cur].vol, 0, 0x80);
        func_80053AA8();
    }
}

extern u8 gMenuColorTop[];
extern u8 gMenuColorOff[];
extern u8 gMenuColorBottom[];
extern u8 gColorBlack[];
extern s16 gSinTable[];
extern s16 gTextLeftAlign;
extern u8 *skipToDigit(u8 *s);

s16 drawMenu(MenuState *m, s16 shadow) {
    MenuPage *d = m->page;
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

    size = gSinTable[m->openAngle] * 7 >> 4;
    drawText(gScreenWidth >> 1, y, getText(d->title), size, 0x600, gMenuColorTop, gMenuColorBottom);
    tab = gSinTable;
    if (shadow) {
        gTextOt = 2;
        drawTextSemi((gScreenWidth >> 1) + 6, y + 3, getText(d->title), size, 0x600, gColorBlack, gColorBlack);
    }
    y += 44;
    sin = tab;
    while (d->items[i].text != NULL) {
        switch (m->itemColor[i]) {
        case 0:
            top = bottom = gMenuColorOff;
            break;
        case 2:
            m->itemColor[i] = 1;
        case 1:
            top = gMenuColorTop;
            bottom = gMenuColorBottom;
            break;
        }
        a.r = lerp12(top[0], 255, m->flash[i]);
        a.g = lerp12(top[1], 255, m->flash[i]);
        a.b = lerp12(top[2], 255, m->flash[i]);
        b.r = lerp12(bottom[0], 255, m->flash[i]);
        b.g = lerp12(bottom[1], 255, m->flash[i]);
        b.b = lerp12(bottom[2], 255, m->flash[i]);
        if (m->flash[i] > 0) {
            m->flash[i] -= 0x400;
        } else {
            m->flash[i] = 0;
        }
        if (d->items[i].button == -2) {
            h = d->scaleY;
            gTextLeftAlign = -1;
            drawText(x, y, getText(d->items[i].text), 0x600, h, (u8 *)&a, (u8 *)&b);
            if (shadow) {
                gTextOt = 2;
                gTextLeftAlign = -1;
                drawTextSemi(x + 6, y + 3, getText(d->items[i].text), 0x600, h, gColorBlack, gColorBlack);
            }
            drawPedalSlider(m->selected, y);
        } else if (d->items[i].button == -1) {
            scale = sin[m->openAngle] * d->scaleX >> 12;
            h = d->scaleY;
            *skipToDigit(getText(d->items[i].text)) = gSaveData->currentPlayer + 0x31;
            drawText(x, y, getText(d->items[i].text), scale, h, (u8 *)&a, (u8 *)&b);
            if (shadow) {
                gTextOt = 2;
                drawTextSemi(x + 6, y + 3, getText(d->items[i].text), scale, h, gColorBlack, gColorBlack);
            }
        } else if (d->items[i].button == 0) {
            scale = sin[m->openAngle] * d->scaleX >> 12;
            h = d->scaleY;
            gTextLeftAlign = -1;
            drawText(x, y, getText(d->items[i].text), scale, h, (u8 *)&a, (u8 *)&b);
            if (shadow) {
                gTextOt = 2;
                gTextLeftAlign = -1;
                drawTextSemi(x + 6, y + 3, getText(d->items[i].text), scale, h, gColorBlack, gColorBlack);
            }
            drawSlider(d->items[i].value, y);
        } else {
            scale = sin[m->openAngle] * d->scaleX >> 12;
            h = d->scaleY;
            gTextLeftAlign = d->leftAlign;
            drawText(x, y, getText(d->items[i].text), scale, h, (u8 *)&a, (u8 *)&b);
            if (shadow) {
                gTextOt = 2;
                gTextLeftAlign = d->leftAlign;
                drawTextSemi(x + 6, y + 3, getText(d->items[i].text), scale, h, gColorBlack, gColorBlack);
            }
        }
        i++;
        y += (d->scaleY * 15 >> 9) + 1;
    }
    if (m->openAngle < 0x400) {
        m->openAngle += 0x100;
    } else {
        m->openAngle = 0x400;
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

extern u8 gTextPressIToSetCentre[];
extern u8 gTextThenTwistToCalibrate[];
extern u8 gTextUseLeftAndRightTo[];
extern u8 gColorPeach[];
extern u8 gColorBlack[];

void updateMenu(p, a, y, c)
MenuState *p;
s16 a;
s16 y;
s32 c;
{
    MenuPage *page = p->page;
    MenuItem *item = &page->items[p->selected];
    s32 kind;

    if (gPadMasks.down & gPadPressed[0]) {
        playMenuMoveSound();
        p->itemColor[p->selected] = 0;
        p->selected++;
        if (page->items[p->selected].text == NULL) {
            p->selected = 0;
        }
        p->itemColor[p->selected] = 2;
        p->flash[p->selected] = 0x1000;
    }
    if (gPadMasks.up & gPadPressed[0]) {
        playMenuMoveSound();
        p->itemColor[p->selected] = 0;
        p->selected--;
        if (p->selected == -1) {
            while (page->items[p->selected + 1].text != NULL) {
                p->selected++;
            }
        }
        p->itemColor[p->selected] = 2;
        p->flash[p->selected] = 0x1000;
    }
    if ((gPadMasks.triangle & gPadPressed[0]) && page->back != 0) {
        playMenuMoveSound();
        openMenuPage((MenuState *)p, page->back);
    }
    if (a != 0) {
        if (item->button == -2) {
            if (gPlayTime & 0x40) {
                drawText(0xA0, y + 4, getText(gTextPressIToSetCentre), 0x500, 0x300, gColorPeach, gColorDarkRed);
            } else {
                drawText(0xA0, y + 4, getText(gTextThenTwistToCalibrate), 0x500, 0x300, gColorPeach, gColorDarkRed);
            }
        } else if (item->button <= 0) {
            drawText(0xA0, y + 4, getText(gTextUseLeftAndRightTo), 0x400, 0x300, gColorPeach, gColorDarkRed);
            drawTextSemi(0xA6, y + 7, getText(gTextUseLeftAndRightTo), 0x400, 0x300, gColorBlack, gColorBlack);
        } else {
            drawText(0xA0, y + 4, getText(getStartText()), 0x600, 0x300, gColorPeach, gColorDarkRed);
            drawTextSemi(0xA6, y + 7, getText(getStartText()), 0x600, 0x300, gColorBlack, gColorBlack);
        }
    }
    kind = item->button;
    if (kind == 0) {
        updateSlider((SoundMenu *)p);
    } else if (kind == -1) {
        changePlayer();
    } else if (gPadPressed[0] & ((u16 *)&gPadMasks)[kind]) {
        playMenuMoveSound();
        item->func(p, item->arg);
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

void titleMenuTask(void);

void titleMenuInitTask(void) {
    MenuState *p = (MenuState *)gCurTask->vals;

    restoreMasterVolume();
    initVoices();
    updatePedals();
    if (gSaveData->maps[gSaveData->currentPlayer][0x18]) {
        p->page = &gTitleContinueMenu;
    } else {
        p->page = &gTitleMenu;
    }
    p->unk46 = 1;
    resetMenu(p);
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

extern FrameBuf gFrameBuffers[2];
extern s16 gVblankPaused;
extern s16 gCardOverwrite;
extern s16 gSoundOff;
extern s16 gUnusedViewFlag;
extern volatile s32 gPadReleased[];
void pauseTask(void) {
    MenuState *d = (MenuState *)gCurTask->vals;
    Color4 c0 = {{255, 192, 128, 0}};
    Color4 c1 = {{128, 0, 0, 0}};
    Color4 c2 = {{64, 32, 32, 0}};
    MenuPage *page = d->page;
    s16 i;
    s16 y;
    u16 frame;

    if (gGameMode != 3 || gScoreScreenOn != 0) {
        return;
    }
    if (d->closed != 0) {
        if (gPadTypes[0] != 0) {
            if (gPadMasks.select & *(volatile u32 *)gPadHeld) {
                if (gPadMasks.start & *(volatile u32 *)gPadHeld) {
                    d->holdTimer += 2;
                    if ((s16)(d->holdTimer - 1) > 60) {
                        quitToTitle(d, 0);
                    }
                    return;
                }
                d->holdTimer = 0;
                return;
            }
            if (!(gPadMasks.start & gPadPressed[0])) {
                d->holdTimer = 0;
                return;
            }
        }
        d->page = &gPauseMenu;
        resetMenu(d);
        if (gLoadedLevel == 5) {
            d->waitView = 8;
            d->closed = 0;
            return;
        }
    }
    if (d->waitView != 0 && gDrawSteps != gDrawStepsNormal) {
        d->closed = 0;
        return;
    }
    frame = gFrameIndex;
    d->waitView = 0;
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
    d->closed = -1;
    muteAllVoices();
    muteCdAudio();
    gCardOverwrite = 0;
    while (d->open != 0 || gFrameIndex == (s16)frame) {
        if (gDebugView != 0 && (gPadMasks.triangle & gPadPressed[1])) {
            gSaveData->textStyle = (gSaveData->textStyle + 1) % 6;
        }
        flipMenuFrame();
        updatePedals();
        updateCdAudio();
        if ((gPadMasks.triangle & gPadPressed[0]) && page == &gPauseMenu) {
            playMenuMoveSound();
            gUnusedViewFlag = 0;
            nextView();
            d->waitView = 1;
            d->closed = 0;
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
                resetMenu(d);
            }
        }
        if (d->page == &gOptionsMenu) {
            gSaveData->musicVolume = gOptionsMenu.items[0].value;
            gSaveData->soundVolume = gOptionsMenu.items[1].value;
            gSaveData->gore = gOptionsMenu.items[3].value;
            if (gPadTypes[0] == 3) {
                d->page = &gPedalMenu;
                resetMenu(d);
            }
        }
        if (d->page == &gOptionsMenu || d->page == &gPedalMenu) {
            if (d->selected == 1) {
                if ((gPadMasks.cross & gPadPressed[0]) || (gPadMasks.left & gPadReleased[0]) || (gPadMasks.right & gPadReleased[0])) {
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
        if (gPadMasks.start & gPadPressed[0]) {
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

/* never read */
SVECTOR gUnusedOffset = {0, 0, 512};

/* never read */
SVECTOR gUnusedOffset2 = {0, 0, 0};

extern s16 gUnusedPauseInit;
extern s16 gPauseResult;

void pauseTask(void);

void pauseInitTask(void) {
    MenuState *d;

    d = (MenuState *)gCurTask->vals;
    gCurTask->r = 0xFF;
    gCurTask->g = 0;
    gCurTask->b = 0;
    d->unk18 = -1;
    d->holdTimer = 0;
    d->closed = -1;
    d->waitView = 0;
    gUnusedPauseInit = 0;
    gPauseResult = 0;
    gMenuPages[1] = &gPauseMenu;
    gMenuPages[2] = &gPauseMenu;
    gMenuPages[3] = &gQuitMenu;
    gMenuPages[4] = &gOptionsMenu;
    gMenuPages[5] = &gThinkMenu;
    gMenuPages[6] = &gGetALifeMenu;
    gMenuPages[7] = &gSaveMenu;
    gCurTask->func = pauseTask;
}

typedef struct {
    char text[16];
} LevelName;

extern s32 gPad2Pressed;

void levelSelectTask(void) {
    LevelName names[13] = {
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

    drawText(0xA0, 0x50, "X TO LOAD LEVEL", 2000, 1000, gColorGold, gColorRed);
    drawNumber(0xA0, 0x6E, gStage + 1, 2000, 1000, gColorGold, gColorRed);
    drawText(0xA0, 0x8C, names[(s16)gStageInfo[gStage].level].text, 3000, 1000, gColorGold, gColorRed);
    if (gPadMasks.right & *(volatile s32 *)&gPad2Pressed) {
        gStage = (gStage + 1) % 16;
    }
    if (gPadMasks.left & *(volatile s32 *)&gPad2Pressed) {
        gStage = (gStage + 15) % 16;
    }
    if (gPadMasks.cross & *(volatile s32 *)&gPad2Pressed) {
        gLoadedLevel = -1;
        gLevel = gStageInfo[gStage].level;
        removeCurrentTask();
        gEndReason = 3;
    }
    if (gPadMasks.select & *(volatile s32 *)&gPad2Pressed) {
        removeCurrentTask();
    }
    drawText(0xA0, 0x28, "A TO TOGGLE CLOCK", 1400, 1000, gColorGreen, gColorGreen);
    if (gPadMasks.triangle & *(volatile s32 *)&gPad2Pressed) {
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
extern s16 gUnusedHudScale;

void resetHudScale(void) {
    gArrowX = 0x30;
    gArrowY = 0x32;
    gArrowSize = 0x190;
    gScoreScale = 0x580;
    gUnusedHudScale = 0x400;
}

void func_80053AA8(void) {
}
