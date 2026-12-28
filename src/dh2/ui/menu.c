#include "common.h"
#include "pad_masks.h"
#include "psyq/libetc.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "psyq/strings.h"
#include "task.h"
#include "dh2/dh2.h"
#include "dh2/marker.h"
#include "dh2/movie.h"
#include "dh2/texture.h"
#include "dh2/death_star.h"
#include "dh2/player.h"
#include "dh2/vec.h"
#include "dh2/game_types.h"
#include "dh2/game.h"
#include "dh2/engine/sound.h"
#include "dh2/engine/system.h"
#include "dh2/engine/volume.h"
#include "dh2/game_46C30.h"
#include "dh2/gfx/flat_poly.h"
#include "dh2/gfx/transform.h"
#include "dh2/ui/menu.h"
#include "dh2/ui/results.h"
#include "dh2/ui/text.h"

extern char gTextLevelTitle[];
extern char *gLevelTitles[];
extern s32 gThreatArrowMesh;

void deathStarTask();
void threatTask(void);
void exitGame(s32 arg0, s32 arg1);

extern s16 gMenuPad;

void updateTextStyle(void) {
    if ((gPadMasks.right & gPadPressed[gMenuPad]) || (gPadMasks.cross & gPadPressed[gMenuPad])) {
        playMenuMoveSound();
        gSaveData->textStyle = (gSaveData->textStyle + 1) % 6;
    }
    if (gPadMasks.left & gPadPressed[gMenuPad]) {
        playMenuMoveSound();
        gSaveData->textStyle = (gSaveData->textStyle + 5) % 6;
    }
}

void changePlayer(void) {
    if ((gPadMasks.right & gPadPressed[gMenuPad]) || (gPadMasks.cross & gPadPressed[gMenuPad])) {
        playMenuMoveSound();
        gSaveData->currentPlayer++;
    }
    if (gPadMasks.left & gPadPressed[gMenuPad]) {
        playMenuMoveSound();
        gSaveData->currentPlayer--;
    }
    gSaveData->currentPlayer &= 7;
}

void startNewGame(void) {
    gGameMode = 3;
    gMovieFramesLeft = 1;
    resetWeapons();
    gHealth = 5;
    gLevel = 0;
    gScore = 0;
    gPendingScore = 0;
    gPlayTime = 0;
}

typedef struct {
    u8 pad0[0xD];
    u8 health;
    u8 level;
    u8 padF[3];
    u16 scoreLo;
    u16 scoreHi;
    u8 pad16[0x2F0 - 0x16];
} SavedGame;

typedef struct {
    SavedGame maps[8];
    s16 unk1780;
} SaveReader;

void continueGame(void) {
    gGameMode = 3;
    gMovieFramesLeft = 1;
    resetWeapons();
    gHealth = ((SaveReader *)gSaveData)->maps[gSaveData->currentPlayer].health;
    gLevel = ((SaveReader *)gSaveData)->maps[gSaveData->currentPlayer].level;
    gScore = ((SaveReader *)gSaveData)->maps[gSaveData->currentPlayer].scoreLo;
    gScore += ((SaveReader *)gSaveData)->maps[gSaveData->currentPlayer].scoreHi << 16;
    gPendingScore = 0;
    gPlayTime = 0;
}

void exitGame(s32 arg0, s32 arg1) {
    gGameMode = 9;
}

void resetMenu(MenuState *p) {
    s16 i;

    p->unk44 = 0;
    i = 4;
    do {
        p->itemColor[i] = 0;
        p->flash[i] = 0x1000;
    } while (i--);
    p->selected = 0;
    p->itemColor[0] = 2;
    p->openAngle = 0;
}

extern MenuPage gPauseMenu;

void openPauseMenu(MenuState *obj) {
    gOptions->debugMode = 0;
    obj->page = &gPauseMenu;
    resetMenu(obj);
}

void quitLevel(MenuState *obj) {
    obj->open = 0;
    gQuitRequested = -1;
}

extern MenuPage *gMenuPages[];

void openMenuPage(MenuState *obj, s16 i) {
    obj->page = gMenuPages[i];
    resetMenu(obj);
}

void closeMenu(MenuState *obj) {
    obj->open = 0;
}

void quitToTitle(MenuState *obj, s32 unused) {
    gGameMode = 2;
    obj->open = 0;
}

void drawSlider(s16 t, s32 y) {
    POLY_G4 *p = gNextPrim;
    POLY_G4 *prim = p;
    s16 c;

    if ((u8 *)p - gPrimStart > 0xD7B7) {
        return;
    }
    p->x0 = p->x2 = 0x128;
    p->x1 = p->x3 = 0x1B4;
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
    p++;
    AddPrim(gCurOt + 2, prim);
    p->x0 = p->x2 = lerp12(0x128, 0x1A0, t);
    p->x1 = p->x3 = lerp12(0x12C, 0x1B4, t);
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

void getHueColors(void *p, void *q, s16 ang) {
    u8 *a = p;
    u8 *b = q;
    s32 v;
    u8 c;

    v = (gSinTable[ang & 0xFFF] * 255) >> 12;
    c = v;
    if (v < 0) {
        a[0] = 0;
    } else {
        a[0] = c;
    }
    v = (gSinTable[(ang + 0x400) & 0xFFF] * 255) >> 12;
    c = v;
    if (v < 0) {
        a[1] = 0;
    } else {
        a[1] = c;
    }
    v = (gSinTable[(ang + 0x800) & 0xFFF] * 255) >> 12;
    c = v;
    if (v < 0) {
        a[2] = 0;
    } else {
        a[2] = c;
    }
    v = gSinTable[(ang * 2) & 0xFFF] * 255;
    c = ABS(v) >> 12;
    b[0] = c;
    b[1] = c;
    b[2] = c;
}

void drawHueSlider(s16 t, s32 y) {
    POLY_G4 *p = gNextPrim;
    POLY_G4 *prim = p;
    s16 c;
    SVECTOR unused;

    if ((u8 *)p - gPrimStart > 0xD7B7) {
        return;
    }
    p->x0 = p->x2 = 0x128;
    p->x1 = p->x3 = 0x1B4;
    p->y0 = p->y1 = y - 8;
    p->y2 = p->y3 = y + 8;
    getHueColors(&p->r0, &p->r2, t);
    getHueColors(&p->r1, &p->r3, t);
    SetPolyG4(p);
    p++;
    AddPrim(gCurOt + 2, prim);
    p->x0 = p->x2 = lerp12(0x128, 0x1A0, t);
    p->x1 = p->x3 = lerp12(0x12C, 0x1B4, t);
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

void updateSlider(MenuState *d) {
    MenuPage *page = d->page;

    if ((gPadTypes == 2 && (gPadMasks.mouseLeft & ((volatile s32 *)&gPadHeld)[0])) || (gPadTypes == 4 && (gPadMasks.gunTrigger & gPadPressed[0]))) {
        page->items[d->selected].value = stepTowards((s16)page->items[d->selected].value, 0x107F, 0x80);
        if (page->items[d->selected].value == 0x107F) {
            page->items[d->selected].value = 0;
        }
        applyOptions();
    }
    if (gPadMasks.right & ((volatile s32 *)&gPadHeld)[gMenuPad]) {
        page->items[d->selected].value = stepTowards((s16)page->items[d->selected].value, 0x1000, 0x80);
        applyOptions();
    }
    if (gPadMasks.left & ((volatile s32 *)&gPadHeld)[gMenuPad]) {
        page->items[d->selected].value = stepTowards((s16)page->items[d->selected].value, 0, 0x80);
        applyOptions();
    }
}

extern s16 gTextOt;
extern s16 gTextLeftAlign;
extern u8 gColorBlack[];
extern char gTextEnglish[];
extern s16 drawText(s32 x, s32 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);
void drawTextSemi(s16 x, s16 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);

s32 drawMenu(t, shadow)
    MenuState *t;
    s16 shadow;
{
    MenuPage *page = t->page;
    s16 y = page->y;
    s16 x = page->x;
    Color4 a = {{255, 192, 128, 0}};
    Color4 b = {{64, 32, 32, 0}};
    Color4 c = {{128, 0, 0, 0}};
    Color4 l0;
    Color4 l1;
    s16 i;
    u8 *c0;
    u8 *c1;
    s16 sx;
    s16 sy;

    i = 0;
    sx = gSinTable[t->openAngle] * 3 >> 2;
    drawText(gScreenWidth >> 1, y, getText(page->title), sx, 0x600, a.c, c.c);
    if (shadow) {
        gTextOt = 2;
        drawTextSemi((gScreenWidth >> 1) + 6, y + 3, getText(page->title), sx, 0x600, gColorBlack, gColorBlack);
    }
    y += 0x2C;
    while (page->items[i].text != NULL) {
        switch (t->itemColor[i]) {
        case 0:
            c0 = c1 = b.c;
            break;
        case 2:
            t->itemColor[i] = 1;
        case 1:
            c0 = a.c;
            c1 = c.c;
            break;
        }
        l0.c[0] = lerp12(c0[0], 0xFF, t->flash[i]);
        l0.c[1] = lerp12(c0[1], 0xFF, t->flash[i]);
        l0.c[2] = lerp12(c0[2], 0xFF, t->flash[i]);
        l1.c[0] = lerp12(c1[0], 0xFF, t->flash[i]);
        l1.c[1] = lerp12(c1[1], 0xFF, t->flash[i]);
        l1.c[2] = lerp12(c1[2], 0xFF, t->flash[i]);
        if (t->flash[i] > 0) {
            t->flash[i] -= 0x400;
        } else {
            t->flash[i] = 0;
        }
        if (page->items[i].button == -3) {
            sx = gSinTable[t->openAngle] * page->scaleX >> 12;
            sy = page->scaleY;
            gTextLeftAlign = page->leftAlign;
            drawText(x, y, getText(page->items[i].text), sx, sy, l0.c, l1.c);
            gTextLeftAlign = page->leftAlign;
            drawText(0x128, y, getText(gTextEnglish), sx, sy, l0.c, l1.c);
            if (shadow) {
                gTextOt = 2;
                gTextLeftAlign = page->leftAlign;
                drawTextSemi(x + 6, y + 3, getText(page->items[i].text), sx, sy, gColorBlack, gColorBlack);
                gTextOt = 2;
                gTextLeftAlign = page->leftAlign;
                drawTextSemi(0x128, y + 3, getText(gTextEnglish), sx, sy, gColorBlack, gColorBlack);
            }
        } else if (page->items[i].button == -1) {
            sx = gSinTable[t->openAngle] * page->scaleX >> 12;
            sy = page->scaleY;
            *skipToDigit(getText(page->items[i].text)) = gSaveData->currentPlayer + '1';
            drawText(x, y, getText(page->items[i].text), sx, sy, l0.c, l1.c);
            if (shadow) {
                gTextOt = 2;
                drawTextSemi(x + 6, y + 3, getText(page->items[i].text), sx, sy, gColorBlack, gColorBlack);
            }
        } else if (page->items[i].button == -2) {
            sx = gSinTable[t->openAngle] * page->scaleX >> 12;
            sy = page->scaleY;
            gTextLeftAlign = -1;
            drawText(x, y, getText(page->items[i].text), sx, sy, l0.c, l1.c);
            if (shadow) {
                gTextOt = 2;
                gTextLeftAlign = -1;
                drawTextSemi(x + 6, y + 3, getText(page->items[i].text), sx, sy, gColorBlack, gColorBlack);
            }
            drawHueSlider(page->items[i].value, y);
        } else if (page->items[i].button == 0) {
            sx = gSinTable[t->openAngle] * page->scaleX >> 12;
            sy = page->scaleY;
            gTextLeftAlign = -1;
            drawText(x, y, getText(page->items[i].text), sx, sy, l0.c, l1.c);
            if (shadow) {
                gTextOt = 2;
                gTextLeftAlign = -1;
                drawTextSemi(x + 6, y + 3, getText(page->items[i].text), sx, sy, gColorBlack, gColorBlack);
            }
            drawSlider(page->items[i].value, y);
        } else {
            sx = gSinTable[t->openAngle] * page->scaleX >> 12;
            sy = page->scaleY;
            gTextLeftAlign = page->leftAlign;
            drawText(x, y, getText(page->items[i].text), sx, sy, l0.c, l1.c);
            if (shadow) {
                gTextOt = 2;
                gTextLeftAlign = page->leftAlign;
                drawTextSemi(x + 6, y + 3, getText(page->items[i].text), sx, sy, gColorBlack, gColorBlack);
            }
        }
        i++;
        y += (page->scaleY * 15 >> 9) + 1;
    }
    if (t->openAngle < 0x400) {
        t->openAngle += 0x100;
    } else {
        t->openAngle = 0x400;
    }
    return y;
}

/* never read */
s32 gUnusedInit6778 = 0;

typedef struct {
    DRAWENV draw;
    DISPENV disp;
} FrameDrawEnv;

extern FrameDrawEnv gDrawEnvs[];

void flipMenuFrame(void) {
    s16 buf;
    s16 i;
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
        gWantedDispBuffer = buf;
        if (gShownDispBuffer != (s16)gWantedDispBuffer) {
            i = 3;
            do {
                VSync(0);
                if (gShownDispBuffer == (s16)gWantedDispBuffer) {
                    break;
                }
            } while (i--);
        }
    }
    PutDrawEnv(&gDrawEnvs[gDrawSteps[gDrawStep].drawEnv].draw);
    DrawOTag(gCurOt + 0x3FF);
    gFrameIndex = (gFrameIndex + 1) & 1;
    gFlipCount++;
    DrawSync(0);
    ClearOTagR(gCurOt, 10);
}

extern s16 gMenuPad;
extern char gTextUseLeftAndRightTo[];
extern char gTextPressXToSelect[];
extern u8 gColorBlack[];
void drawTextSemi(s16 x, s16 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);

void updateMenu(m, show, y, c)
MenuState *m;
s16 show;
s16 y;
s16 c;
{
    MenuPage *page = m->page;
    MenuItem *item = &page->items[m->selected];

    if (gPadMasks.down & gPadPressed[gMenuPad]) {
        playMenuMoveSound();
        m->itemColor[m->selected] = 0;
        m->selected++;
        if (page->items[m->selected].text == NULL) {
            m->selected = 0;
        }
        m->itemColor[m->selected] = 2;
        m->flash[m->selected] = 0x1000;
    }
    if (gPadMasks.up & gPadPressed[gMenuPad]) {
        playMenuMoveSound();
        m->itemColor[m->selected] = 0;
        m->selected--;
        if (m->selected == -1) {
            while (page->items[m->selected + 1].text != NULL) {
                m->selected++;
            }
        }
        m->itemColor[m->selected] = 2;
        m->flash[m->selected] = 0x1000;
    }
    if ((gPadMasks.triangle & gPadPressed[gMenuPad]) && page->back != 0) {
        playMenuMoveSound();
        openMenuPage((void *)m, page->back);
    }
    if (show) {
        if (item->button <= 0) {
            drawText(0x100, y, getText(gTextUseLeftAndRightTo), 0x600, 0x300, gColorPeach, gColorDarkRed);
            drawTextSemi(0x106, y + 3, getText(gTextUseLeftAndRightTo), 0x600, 0x300, gColorBlack, gColorBlack);
        } else {
            drawText(0x100, y, getText(gTextPressXToSelect), 0x600, 0x300, gColorPeach, gColorDarkRed);
            drawTextSemi(0x106, y + 3, getText(gTextPressXToSelect), 0x600, 0x300, gColorBlack, gColorBlack);
        }
    }
    if (item->button == 0 || item->button == -2) {
        updateSlider((void *)m);
    } else if (item->button == -1) {
        changePlayer();
    } else if (item->button == -3) {
        updateTextStyle();
    } else if (gPadPressed[gMenuPad] & (&gPadMasks.up)[item->button]) {
        playMenuMoveSound();
        item->func(m, item->arg);
    }
}

s16 readMenuPad(void);

void titleMenuTask(void) {
    void *p = gCurTask->vals;

    if (gGameMode != 9) {
        flushKeyOns();
        gMenuPad = readMenuPad();
        drawText(0xA0, 0x4B, getText(gTextDieHard2), 0xA28, 0x800, gColorDarkRed, gColorRed);
        drawText(0xA0, 0x87, getText(gTextDieHarder), 0xC80, 0x400, gColorRed, gColorDarkRed);
        updateMenu(p, 0, 0, 0);
        drawMenu(p, 0);
        if (*(volatile s32 *)&gPadHeld != 0 || gPad2Held != 0) {
            gSaveData->attractMode = 0;
        }
    }
}

extern MenuPage gTitleContinueMenu;
extern MenuPage gTitleMenu;

void titleMenuTask(void);

void titleMenuInitTask(void) {
    MenuState *p = (MenuState *)gCurTask->vals;

    restoreMasterVolume();
    initVoices();
    if (gSaveData->maps[gSaveData->currentPlayer][0xE] != 0) {
        p->page = &gTitleContinueMenu;
    } else {
        p->page = &gTitleMenu;
    }
    p->unk4A = 1;
    resetMenu(p);
    if (gCurTask->func == gDeadTaskFunc) {
        TRAP();
    } else {
        gCurTask->func = titleMenuTask;
    }
}

s16 readMenuPad(void) {
    if (gPadTypes == 1) {
        return 0;
    }
    if (gPadTypes == 4) {
        if (gPadMasks.gunTrigger & gPadPressed[0]) {
            gMenuPressed |= gPadMasks.cross;
        }
        if (gPadMasks.gunAux & gPadPressed[0]) {
            gMenuPressed |= gPadMasks.down;
        }
        if (gPadMasks.gunStart & gPadPressed[0]) {
            gMenuPressed |= gPadMasks.start;
        }
    }
    if (gPadTypes == 2) {
        if (gPadMasks.mouseLeft & gPadPressed[0]) {
            gMenuPressed |= gPadMasks.cross;
        }
        if (gPadMasks.mouseRight & gPadPressed[0]) {
            gMenuPressed |= gPadMasks.down;
        }
    }
    return 1;
}

extern MenuPage gEditorPauseMenu;
extern MenuPage gCrosshairMenu;
extern MenuPage gVolumeMenu;
extern s16 gVblankPaused;
extern s16 gCardOverwrite;
extern s16 gSoundOff;
extern volatile s32 gPadReleased[];
void updateCdAudio(void);
void stopCdAudio(void);
void muteCdAudio(void);
void flipMenuFrame(void);

void pauseTask(void) {
    MenuState *d = (MenuState *)gCurTask->vals;
    Color4 c0 = {{255, 192, 128, 0}};
    Color4 c1 = {{128, 0, 0, 0}};
    Color4 c2 = {{64, 32, 32, 0}};
    u8 unused[8];
    s16 i;
    s16 y;
    u16 frame;

    if (gGameMode != 3 || gScoreScreenOn != 0) {
        return;
    }
    gMenuPad = readMenuPad();
    if (gPadTypes != 0) {
        if (gPadMasks.select & ((volatile s32 *)&gPadHeld)[gMenuPad]) {
            if (gPadMasks.start & ((volatile s32 *)&gPadHeld)[gMenuPad]) {
                d->holdTimer += 2;
                if ((s16)(d->holdTimer - 1) > 60) {
                    quitToTitle(d, 0);
                }
                return;
            }
            d->holdTimer = 0;
            return;
        }
        if (!(gPadTypes == 4 && (gPadMasks.gunStart & gPadPressed[0])) && !(gPadMasks.start & gPadPressed[gMenuPad])) {
            d->holdTimer = 0;
            return;
        }
    }
    if (gOptions->debugMode != 0) {
        d->page = &gEditorPauseMenu;
    } else {
        d->page = &gPauseMenu;
    }
    frame = gFrameIndex;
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
    d->sprites[1] = gFrameBuffers[gFrameIndex].data + 0xBB80;
    gFrameIndex ^= 1;
    d->open = -1;
    resetMenu(d);
    muteCdAudio();
    muteAllVoices();
    gCardOverwrite = 0;
    while (d->open != 0 || gFrameIndex == (s16)frame) {
        if (gOptions->debugMode != 0 && (gPadMasks.triangle & *(volatile s32 *)&gMenuPressed)) {
            gSaveData->textStyle = (gSaveData->textStyle + 1) % 6;
        }
        flipMenuFrame();
        gMenuPad = readMenuPad();
        updateCdAudio();
        gRawFT4Start = (u8 *)(gNextRawFT4 = (PackedFT4 *)d->sprites[gFrameIndex]);
        gPrimStart = gNextPrim = d->prims[gFrameIndex];
        gVolumeMenu.items[0].value = gSaveData->musicVolume;
        gVolumeMenu.items[1].value = gSaveData->soundVolume;
        gVolumeMenu.items[3].value = gSaveData->gore;
        gCrosshairMenu.items[3].value = gOptions->crosshairColor;
        gCrosshairMenu.items[0].value = gOptions->aimScale;
        gCrosshairMenu.items[1].value = gOptions->aimStep;
        gCrosshairMenu.items[2].value = gOptions->padSpeed;
        y = drawMenu(d, -1);
        updateMenu(d, -1, y, -1);
        gSaveData->musicVolume = gVolumeMenu.items[0].value;
        gSaveData->soundVolume = gVolumeMenu.items[1].value;
        gSaveData->gore = gVolumeMenu.items[3].value;
        gOptions->crosshairColor = gCrosshairMenu.items[3].value;
        gOptions->aimScale = gCrosshairMenu.items[0].value;
        gOptions->aimStep = gCrosshairMenu.items[1].value;
        gOptions->padSpeed = gCrosshairMenu.items[2].value;
        if (d->page == &gVolumeMenu) {
            if (d->selected == 1) {
                if ((gPadMasks.cross & gPadPressed[gMenuPad]) || (gPadMasks.left & gPadReleased[gMenuPad]) || (gPadMasks.right & gPadReleased[gMenuPad])) {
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
        if (gPadTypes == 4 && (gPadMasks.gunStart & gPadPressed[0])) {
            d->open = 0;
        }
        if (gPadMasks.start & gPadPressed[gMenuPad]) {
            d->open = 0;
        }
        if ((s16)readCheatKeys() != 0) {
            d->open = 0;
        }
    }
    flipMenuFrame();
    gRawFT4Start = (u8 *)(gNextRawFT4 = (PackedFT4 *)gFrameBuffers[gFrameIndex].data);
    gPrimStart = gNextPrim = gFrameBuffers[gFrameIndex].prim;
    if (gGameMode != 2) {
        restoreVoiceVolumes();
        restoreVolumes();
    } else {
        stopCdAudio();
        gSoundOff = -1;
    }
    gVblankPaused = 0;
    DrawSync(0);
    VSync(0);
}

extern MenuPage gCrosshairMenu;
extern MenuPage gQuitMenu;
extern MenuPage gVolumeMenu;
extern MenuPage gThinkMenu;
extern MenuPage gGetALifeMenu;
extern MenuPage gSaveMenu;

void pauseTask(void);

void pauseInitTask(void) {
    struct Task *t = gCurTask;
    MenuState *p;

    t->r = 0xFF;
    p = (MenuState *)t->vals;
    gCurTask->g = 0;
    gCurTask->b = 0;
    p->unk18 = -1;
    p->holdTimer = 0;
    gMenuPages[1] = &gPauseMenu;
    gMenuPages[2] = &gCrosshairMenu;
    gMenuPages[3] = &gQuitMenu;
    gMenuPages[4] = &gVolumeMenu;
    gMenuPages[5] = &gThinkMenu;
    gMenuPages[6] = &gGetALifeMenu;
    gMenuPages[7] = &gSaveMenu;
    gUnusedPauseInit = 0;
    gUnusedPlayer0 = 0;
    if (gCurTask->func == gDeadTaskFunc) {
        TRAP();
    } else {
        gCurTask->func = pauseTask;
    }
}

typedef struct {
    s16 endX;
    s16 endY;
    s16 startX;
    s16 startY;
    s16 speed;
    s16 progress;
    s16 delay;
    s16 level;
    s16 height;
    char text[0x20];
    s16 holdTime;
} FlyText;

void flyTextTask(void) {
    FlyText *p = (FlyText *)gCurTask->vals;
    SVECTOR v;

    if (p->delay != 0) {
        p->delay--;
        return;
    }
    v.vx = lerp12(p->endX, p->startX, p->progress);
    v.vy = lerp12(p->endY, p->startY, p->progress);
    drawText(v.vx, v.vy, p->text, 4000, p->height, gColorPeach, gColorRed);
    p->progress -= p->speed;
    if (p->progress <= 0) {
        p->progress = 0;
        if (--p->holdTime < 0 || (gPadMasks.cross & gPadPressed[gMenuPad])) {
            removeCurrentTask();
        }
    }
}

void showLevelTitle(void) {
    struct Task *t;
    FlyText *p;

    t = createPlainTask(flyTextTask, 0x34);
    if (t != NULL) {
        p = (FlyText *)t->vals;
        p->level = gLoadedLevel + 1;
        if (p->level < 10) {
            skipToDigit(getText(gTextLevelTitle))[0] = p->level + '0';
            skipToDigit(getText(gTextLevelTitle))[1] = 0;
        } else {
            skipToDigit(getText(gTextLevelTitle))[0] = p->level % 10 + '0';
            skipToDigit(getText(gTextLevelTitle))[1] = p->level / 10 + '0';
        }
        strcpy(p->text, getText(gTextLevelTitle));
        p->height = 1800;
        p->delay = 10;
        p->startY = 90;
        p->startX = 600;
        p->endY = 90;
        p->endX = 0x100;
        p->holdTime = 30;
        p->speed = 400;
        p->progress = 0x1000;
    }
    t = createPlainTask(flyTextTask, 0x34);
    if (t != NULL) {
        p = (FlyText *)t->vals;
        strcpy(p->text, getText(gLevelTitles[gLoadedLevel]));
        p->height = 1800;
        p->delay = 20;
        p->startY = 140;
        p->startX = -100;
        p->endY = 140;
        p->endX = 0x100;
        p->progress = 0x1000;
        p->speed = 400;
        p->holdTime = 20;
    }
}

void deathStarTask(void) {
    s16 cx = gScreenWidth / 2;
    s16 cy = gScreenHeight / 2;
    POLY_G3 *tri = gNextPrim;
    DeathStar *p = (DeathStar *)gCurTask->vals;
    s16 angle = p->angle;
    s16 level = p->level;
    POLY_G4 *quad;
    s16 i;
    s16 next;
    s32 inner;
    s32 outer;
    s32 turned;

    if ((u8 *)tri - gPrimStart > 0xD38B) {
        p->level = -1;
    }
    if (p->level < 0 || (gPadMasks.start & gPadPressedMapped[0])) {
        gGameMode = 4;
        removeCurrentTask();
        return;
    }
    if (p->delay-- > 0) {
        return;
    }
    p->angle += p->spin;
    i = 15;
    do {
        quad = (POLY_G4 *)(tri + 1);
        next = (i + 1) % 16;
        tri->x0 = cx;
        tri->y0 = cy;
        quad->x2 = tri->x1 = cx + (gSinTable[(p->angles[next] + angle) & 0xFFF] * p->innerRadii[next] >> 12);
        turned = angle + 0x400;
        quad->y2 = tri->y1 = cy + (gSinTable[(p->angles[next] + turned) & 0xFFF] * p->innerRadii[next] >> 12);
        quad->x3 = tri->x2 = cx + (gSinTable[(p->angles[i] + angle) & 0xFFF] * p->innerRadii[i] >> 12);
        quad->y3 = tri->y2 = cy + (gSinTable[(p->angles[i] + turned) & 0xFFF] * p->innerRadii[i] >> 12);
        quad->x0 = cx + (gSinTable[(p->angles[next] + angle) & 0xFFF] * p->outerRadii[next] >> 12);
        quad->y0 = cy + (gSinTable[(p->angles[next] + turned) & 0xFFF] * p->outerRadii[next] >> 12);
        quad->x1 = cx + (gSinTable[(p->angles[i] + angle) & 0xFFF] * p->outerRadii[i] >> 12);
        quad->y1 = cy + (gSinTable[(p->angles[i] + turned) & 0xFFF] * p->outerRadii[i] >> 12);
        tri->r0 = 0xFF;
        tri->g0 = 0xFF;
        tri->b0 = 0xFF;
        inner = lerp12(0xFF, 0x78, level);
        if (level < 0x800) {
            outer = lerp12(0xFF, 0, level * 2);
        } else {
            outer = 0;
        }
        tri->r1 = outer;
        tri->g1 = inner;
        tri->b1 = 0xFF;
        tri->r2 = outer;
        tri->g2 = inner;
        tri->b2 = 0xFF;
        SetPolyG3(tri);
        SetSemiTrans(tri, 1);
        AddPrim(gCurOt, tri);
        quad->r0 = outer;
        quad->g0 = outer;
        quad->b0 = outer;
        quad->r1 = outer;
        quad->g1 = outer;
        quad->b1 = outer;
        quad->r2 = outer;
        quad->g2 = inner;
        quad->b2 = 0xFF;
        quad->r3 = outer;
        quad->g3 = inner;
        quad->b3 = 0xFF;
        SetPolyG4(quad);
        SetSemiTrans(quad, 1);
        AddPrim(gCurOt, quad++);
        tri = (POLY_G3 *)quad;
    } while (i--);
    i = 15;
    do {
        if (p->innerRadii[i] < 0x140) {
            p->innerRadii[i] += p->innerSpeeds[i];
        }
        if (p->outerRadii[i] < 0x280) {
            p->outerRadii[i] += p->outerSpeeds[i];
        }
    } while (i--);
    SetDrawMode(tri, 1, 1, gTexInfo[0].tpage1, 0);
    AddPrim(gCurOt, tri);
    gNextPrim = (DR_MODE *)tri + 1;
    p->level -= 0x40;
}

void startDeathEffect(s16 arg0) {
    Camera *v = (Camera *)gTaskPtrs[1]->vals;
    struct Task *t;
    DeathStar *d;
    s16 i;
    s32 j;

    if (gTaskPtrs[1] != NULL) {
        t = createTaskFirst(deathStarTask, 0xA8);
        if (t != NULL) {
            gGameMode = 8;
            d = (DeathStar *)t->vals;
            i = 15;
            do {
                d->innerRadii[i] = 0;
                d->innerSpeeds[i] = randRange(5) + 2;
                d->outerRadii[i] = 0;
                d->outerSpeeds[i] = randRange(8) + 8;
            } while (i--);
            i = 15;
            do {
                j = i;
                d->angles[j] = j << 8;
            } while (i--);
            d->level = 0x1000;
            d->delay = 0x10;
            d->angle = randRange(0x1000);
            d->spin = arg0;
            v->dropSpeed = 0x60;
            v->rollSpeed = 0x30;
            if ((s16)randRange(2) != 0) {
                v->rollSpeed = -0x30;
            }
            v->roll = 0;
            v->dying = -1;
        }
    }
}

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad6;
    SVECTOR vel;
    s16 rot[20];
    s16 spin[20];
    s16 bright[20];
    s16 texs[20];
    s16 cellW;
    s16 cellH;
    s16 wobbleW;
    s16 wobbleH;
    s16 brightness;
    s16 delay;
    s16 unkBC;
} Cloud;

void cloudTask(void) {
    Cloud *p = (Cloud *)gCurTask->vals;
    POLY_GT4 *quad = gNextPrim;
    DVECTOR sxy;
    s32 w;
    s32 h;
    s32 wx;
    s32 wy;
    s16 d;
    s16 c;
    s16 i;
    s16 j;
    s16 n;
    s16 k;
    s16 m;
    TexInfo *tex;

    if ((u8 *)quad - gPrimStart < 0xD590) {
        if (p->delay-- > 0) {
            return;
        }
        p->y += p->vel.vy;
        p->x += p->vel.vx;
        p->z += p->vel.vz;
        p->y -= 8;
        SetRotMatrix(&gViewMatrix);
        SetTransMatrix(&gViewMatrix);
        gOtz = RotTransPers((SVECTOR *)p, (s32 *)&sxy, &gGteP, &gGteFlag) * 4;
        d = distanceXZ((SVECTOR *)p, &gCameraPos);
        quad = gNextPrim;
        if (d >= 0x100 && d <= 0x4000 && gOtz >= 0x100 && !(gGteFlag & 0xFFFFE000)) {
            goto draw;
        }
    }
    removeCurrentTask();
    return;
draw:
    w = p->cellW * gProjDist / gOtz;
    h = p->cellH * gProjDist / gOtz;
    wx = p->wobbleW * gProjDist / gOtz;
    wy = p->wobbleH * gProjDist / gOtz;
    c = p->brightness;
    gOtz >>= 2;
    if (gOtz < 0x400) {
        c = (u32)(c * (d - 0x800)) >> 10;
    }
    i = 3;
    do {
        j = 2;
        do {
            n = i + j * 5;
            quad->x0 = i * w + (gSinTable[p->rot[n] & 0xFFF] * wx >> 12) + sxy.vx;
            quad->y0 = j * h + (gSinTable[(p->rot[n] + 0x400) & 0xFFF] * wy >> 12) + sxy.vy;
            quad->b0 = quad->g0 = quad->r0 = (u32)(p->bright[n] * c) >> 12;
            k = n + 1;
            quad->x1 = (i + 1) * w + (gSinTable[p->rot[k] & 0xFFF] * wx >> 12) + sxy.vx;
            quad->y1 = j * h + (gSinTable[(p->rot[k] + 0x400) & 0xFFF] * wy >> 12) + sxy.vy;
            quad->b1 = quad->g1 = quad->r1 = (u32)(p->bright[k] * c) >> 12;
            k = n + 5;
            quad->x2 = i * w + (gSinTable[p->rot[k] & 0xFFF] * wx >> 12) + sxy.vx;
            quad->y2 = (j + 1) * h + (gSinTable[(p->rot[k] + 0x400) & 0xFFF] * wy >> 12) + sxy.vy;
            quad->b2 = quad->g2 = quad->r2 = (u32)(p->bright[k] * c) >> 12;
            k = n + 6;
            quad->x3 = (i + 1) * w + (gSinTable[p->rot[k] & 0xFFF] * wx >> 12) + sxy.vx;
            quad->y3 = (j + 1) * h + (gSinTable[(p->rot[k] + 0x400) & 0xFFF] * wy >> 12) + sxy.vy;
            quad->b3 = quad->g3 = quad->r3 = (u32)(p->bright[k] * c) >> 12;
            k = i + j * 4;
            tex = (TexInfo *)(p->texs[k] + (s32)gTexInfo);
            *(u32 *)&quad->u0 = *(u32 *)&tex->u0;
            *(u32 *)&quad->u1 = *(u32 *)&tex->u1c;
            *(u16 *)&quad->u2 = *(u16 *)&tex->u2;
            *(u16 *)&quad->u3 = *(u16 *)&tex->u3;
            SetPolyGT4(quad);
            quad->code |= 2;
            AddPrim(gCurOt + (gOtz >> 3), quad++);
        } while (j--);
    } while (i--);
    m = 19;
    do {
        p->rot[m] += p->spin[m];
    } while (m--);
    p->brightness = stepTowards(p->brightness, 0x1000, 0x80);
    gNextPrim = quad;
}

extern struct Task *createTask(void (*fn)(), s16 flags, s16 size);

void createCloud(SVECTOR *pos, SVECTOR *rot) {
    struct Task *t;
    Cloud *d;
    SVECTOR v;
    s16 i;
    s16 j;
    s16 n;
    s16 r;
    s16 c;

    t = createTask(cloudTask, 0x10, 0xBE);
    if (t == NULL) {
        return;
    }
    d = (Cloud *)t->vals;
    d->x = pos->vx;
    d->y = pos->vy;
    d->z = pos->vz;
    r = randRange(2024);
    c = d->x - 0x400;
    d->x = r + c;
    r = randRange(2024);
    c = d->z - 0x400;
    d->z = r + c;
    r = randRange(2024);
    c = d->y - 0x400;
    d->y = r + c;
    if ((s16)randRange(2) != 0) {
        d->y = gCameraPos.vy + 5024;
    } else {
        d->y = gCameraPos.vy - 0x200;
    }
    r = randRange(0x100);
    c = d->y - 0x80;
    d->y = r + c;
    v.vx = 0;
    v.vy = 0;
    v.vz = randRange(0x10) + 200;
    transformPoint(rot, &v, &gZeroVec, &d->vel);
    i = 19;
    do {
        d->texs[i] = 0x2F1C;
        d->bright[i] = 0;
    } while (i--);
    for (j = 1; j < 4; j++) {
        for (i = 1; i < 3; i++) {
            n = j + i * 5;
            d->bright[n] = randRange(0x60) + 0x20;
        }
    }
    for (j = 1; j < 3; j++) {
        d->texs[j] = 0x2D3C;
        d->texs[j + 8] = 0x30FC;
    }
    for (i = 1; i < 2; i++) {
        d->texs[i * 4] = 0x2EE0;
        d->texs[i * 4 + 3] = 0x2F58;
    }
    d->texs[0] = 0x2D00;
    d->texs[3] = 0x2D78;
    d->texs[8] = 0x30C0;
    d->texs[11] = 0x3138;
    d->cellW = randRange(1200) + 800;
    d->cellH = d->cellW * ((s16)randRange(2024) + 0x418) >> 12;
    d->wobbleW = d->cellW / 3;
    d->wobbleH = d->cellH / 3;
    d->delay = randRange(20);
    d->brightness = 0;
    d->unkBC = randRange(2);
    i = 19;
    do {
        d->rot[i] = randRange(0x1000);
        d->spin[i] = randRange(0x10) - 8;
    } while (i--);
}

s16 getDistanceShade(SVECTOR *v) {
    return 0x1000 - (SquareRoot0((v->vx * v->vx + v->vz * v->vz) >> 4) << 14) / 16000;
}

typedef struct {
    SVECTOR pos[32];
    u8 colour[32];
    u8 dx[32];
    u8 dz[32];
    u8 count;
    s16 offset;
} CityLights;

typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 pad;
} CityLightColor;

extern CityLightColor gCityLightColors[];

void cityLightsTask(void) {
    CityLights *p = (CityLights *)gCurTask->vals;
    s16 i;
    TILE_1 *prim = gNextPrim;
    s16 c;
    s16 k;

    if ((u8 *)prim - gPrimStart > 0xD67F) {
        return;
    }
    SetRotMatrix(&gViewMatrix);
    SetTransMatrix(&gViewMatrix);
    p->offset = (p->offset + 0x30) % 10000;
    i = 31;
    do {
        RotTransPers(&p->pos[i], (s32 *)&prim->x0, &gGteP, &gGteFlag);
        c = getDistanceShade(&p->pos[i]);
        if (c < 0) {
            p->pos[i].vz = -(p->pos[i].vz * 975 >> 10);
            p->pos[i].vx = -(p->pos[i].vx * 975 >> 10);
        } else {
            prim->r0 = gCityLightColors[p->colour[i] & 7].r * c >> 12;
            prim->g0 = gCityLightColors[p->colour[i] & 7].g * c >> 12;
            prim->b0 = gCityLightColors[p->colour[i] & 7].b * c >> 12;
            SetTile1(prim);
            AddPrim(gCurOt + 0x3FF, prim++);
            p->pos[i].vx += p->dx[i];
            p->pos[i].vz += p->dz[i];
        }
    } while (i--);
    gNextPrim = prim;
    i = randRange(32);
    p->colour[i] = randRange(6) + 2;
    p->pos[i].vx = randRange(16000) * 2 - 16000;
    p->pos[i].vy = -4000;
    p->pos[i].vz = randRange(16000) * 2 - 16000;
    k = randRange(4);
    p->dx[i] = 0;
    p->dz[i] = 0x30;
    if (k == 0) {
        if (p->count & 1) {
            p->colour[i] = 0;
            p->pos[i].vx = p->pos[i].vx / 10000 * 10000 + 0x80;
            p->dz[i] -= randRange(4) + 16;
        } else {
            p->colour[i] = 1;
            p->pos[i].vx = p->pos[i].vx / 10000 * 10000 - 0x80;
            p->dz[i] += randRange(4) + 16;
        }
        p->count++;
    } else if (k == 1) {
        if (p->count & 1) {
            p->colour[i] = 0;
            k = (p->pos[i].vz - p->offset) / 10000;
            p->pos[i].vz = k * 10000 + p->offset + 0x80;
            p->dx[i] = randRange(3) + 16;
        } else {
            p->colour[i] = 1;
            k = (p->pos[i].vz - p->offset) / 10000;
            p->pos[i].vz = k * 10000 + p->offset - 0x80;
            p->dx[i] = -16 - randRange(4);
        }
        p->count++;
    }
}

typedef struct {
    u8 pad0[0xF4];
    SVECTOR lockPos;
    s16 offscreenTime;
} LockArrow;

void drawThreatArrow(LockArrow *o) {
    DVECTOR sxy;
    SVECTOR d;
    SVECTOR r;
    Player *t;
    s32 k;

    if (gTaskPtrs[2] == NULL || gGameMode == 5) {
        return;
    }
    t = (Player *)gTaskPtrs[2]->vals;
    SetRotMatrix(&gViewMatrix);
    SetTransMatrix(&gViewMatrix);
    RotTransPers(&o->lockPos, (s32 *)&sxy, &gGteP, &gGteFlag);
    if (sxy.vx > 0x40 && sxy.vx < gScreenWidth - 0x40 && sxy.vy > 0x20 && sxy.vy < gScreenHeight - 0x20) {
        o->offscreenTime = 0;
        return;
    }
    d.vx = sxy.vx;
    d.vz = sxy.vy;
    if (++o->offscreenTime < 15) {
        return;
    }
    gTempPos.vx = t->crosshair.vx;
    gTempPos.vz = t->crosshair.vy;
    gTempPos.vy = 0;
    r.vz = angleXZ((Point3 *)&d, (Point3 *)&gTempPos);
    r.vx = 0;
    r.vy = 0;
    d.vy = 0;
    d.vx -= gTempPos.vx;
    d.vz -= gTempPos.vz;
    if (vecLength(&d) < 0x40) {
        return;
    }
    normalizeVec(&d);
    k = gProjDist / 12;
    sxy.vx = t->crosshair.vx + ((((d.vx * k) >> 12) * 0x19A0) >> 12);
    sxy.vy = t->crosshair.vy + ((d.vz * k) >> 12);
    drawFlatMeshGradient(gThreatArrowMesh, sxy.vx, sxy.vy, &r, ((gFrameCount * 8) & 0xFF) | 0x100, gColorWhite, gColorRed, 1);
}

extern s32 gCrosshairMesh;
extern u8 gColorNavy[];

void addThreat(SVECTOR *pos, s32 b, s32 c, s32 d, s16 id, struct Task *src) {
    SVECTOR unused;
    DVECTOR sxy;
    Threats *p;
    s32 size;

    SetRotMatrix(&gViewMatrix);
    SetTransMatrix(&gViewMatrix);
    if (gTaskPtrs[22] == NULL) {
        return;
    }
    p = (Threats *)gTaskPtrs[22]->vals;
    if (id == -1) {
        p->lockedId = -2;
    }
    RotTrans(pos, &gTempVec2, &gGteFlag);
    if (gTempVec2.vz >= 0x100 && gTempVec2.vz <= 0x4000) {
        gOtz = RotTransPers(pos, &sxy, &gGteP, &gGteFlag) - 0x48;
        if (gOtz > 0x20 && !(gGteFlag & ~0x1FFF)) {
            size = (gProjDist << 11) / gOtz;
            if (size < 0x200) {
                size = 0x200;
            }
            if (size > 0x800) {
                size = 0x800;
            }
            if (sxy.vx >= -0x9F && sxy.vx < 0x320) {
                drawFlatMeshGradient(gCrosshairMesh, sxy.vx, sxy.vy, &gZeroVec, size, gColorBlue, gColorNavy, gOtz);
            }
            (p->points + p->count)->vx = pos->vx;
            (p->points + p->count)->vy = pos->vy;
            (p->points + p->count)->vz = pos->vz;
            p->dists[p->count] = id;
            p->ids[p->count] = src->id;
            p->count++;
        }
    }
}

void threatTask(void) {
    Threats *p = (Threats *)gCurTask->vals;
    DVECTOR sxy;
    s16 best = 0x2000;
    s16 found = -1;
    s16 i;
    s32 dist;
    s32 coord;

    for (i = 0; i < p->count; i++) {
        if (p->ids[i] == p->lockedId) {
            found = i;
            break;
        }
    }
    if (found != -1) {
        PushMatrix();
        SetRotMatrix(&gViewMatrix);
        SetTransMatrix(&gViewMatrix);
        RotTransPers(&p->points[found], (s32 *)&sxy, &gGteP, &gGteFlag);
        PopMatrix();
        if (sxy.vx < 0x20 || sxy.vx > gScreenWidth - 0x20 || sxy.vy < 0x20 || sxy.vy > gScreenHeight - 0x20) {
            found = -1;
        }
    }
    if (found == -1) {
        p->lockedId = -1;
        for (i = 0; i < p->count; i++) {
            if (p->dists[i] < best) {
                best = p->dists[i];
                found = i;
            }
        }
    }
    if (found != -1) {
        p->lockedId = p->ids[found];
        p->lockPos.vx = (p->points + found)->vx;
        p->lockPos.vy = (p->points + found)->vy;
        p->lockPos.vz = (p->points + found)->vz;
        gTempPos.vx = (p->points + found)->vx - p->posX;
        gTempPos.vy = (p->points + found)->vy - p->posY;
        gTempPos.vz = (p->points + found)->vz - p->posZ;
        dist = vecLength(&gTempPos);
        if (dist < 0x140 || p->zoom == 0) {
            p->posX = (p->points + found)->vx;
            p->posY = (p->points + found)->vy;
            p->posZ = (p->points + found)->vz;
        } else {
            coord = p->posX + gTempPos.vx * 0x140 / dist;
            p->posX = coord;
            coord = p->posY + gTempPos.vy * 0x140 / dist;
            p->posY = coord;
            coord = p->posZ + gTempPos.vz * 0x140 / dist;
            p->posZ = coord;
        }
        p->zoom = stepTowards(p->zoom, 0x1000, gFrameStep * 200);
        p->hold = 0x10;
    } else {
        p->zoom = 0;
    }
    if (p->zoom != 0) {
        drawLockMarker((SVECTOR *)p, p->zoom, 0x8FC, 0, p->dists[found]);
        if (gPadTypes != 4) {
            drawThreatArrow(p);
        }
    }
    p->count = 0;
}

void threatInitTask(void) {
    struct Task *t = gCurTask;
    Threats *p = (Threats *)t->vals;

    p->count = 0;
    p->zoom = 0;
    p->hold = 0;
    p->lockedId = -1;
    p->unkFC = 0;
    p->posX = gCameraPos.vx;
    p->posY = gCameraPos.vy;
    p->posZ = gCameraPos.vz;
    if (t->func == gDeadTaskFunc) {
        TRAP();
    } else {
        t->func = threatTask;
    }
}

void closeMenu(MenuState *obj);
extern char gTextContinue[];
extern char gTextEditorOff[];
extern char gTextMappers[];
extern char gTextUseEditor[];
void openPauseMenu(MenuState *obj);
void quitLevel(MenuState *obj);

MenuPage gEditorPauseMenu = {
    256,
    60,
    3072,
    1024,
    gTextMappers,
    0,
    0,
    {
        {gTextUseEditor, 6, quitLevel, 0, 0},
        {gTextEditorOff, 6, openPauseMenu, 0, 0},
        {gTextContinue, 6, closeMenu, 0, 0},
    },
};

extern char gTextOptions[];
extern char gTextPauseMode[];
extern char gTextQuit[];
void openMenuPage(MenuState *obj, s16 i);

MenuPage gPauseMenu = {
    256,
    58,
    3072,
    1024,
    gTextPauseMode,
    0,
    0,
    {
        {gTextContinue, 6, closeMenu, 0, 0},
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
    256,
    60,
    3072,
    1024,
    gTextQuit2,
    0,
    1,
    {
        {gTextNo, 6, closeMenu, 0, 0},
        {gTextYes, 6, quitToTitle, 0, 0},
        {gTextNotReallySure, 6, openMenuPage, 5, 0},
    },
};

extern char gTextBlood[];
extern char gTextControls[];
extern char gTextMusic[];
extern char gTextSaveToSlot[];
extern char gTextSound[];
void updateSlider(MenuState *d);

MenuPage gVolumeMenu = {
    90,
    34,
    3072,
    768,
    gTextOptions,
    -1,
    1,
    {
        {gTextMusic, 0, updateSlider, 0, 0},
        {gTextSound, 0, updateSlider, 1, 0},
        {gTextSaveToSlot, 6, openMenuPage, 7, 0},
        {gTextBlood, 0, updateSlider, 3, 0},
        {gTextControls, 6, openMenuPage, 2, 0},
    },
};

extern char gTextAccel[];
extern char gTextColor[];
extern char gTextManual[];
extern char gTextSpeed[];

MenuPage gCrosshairMenu = {
    90,
    50,
    3072,
    768,
    gTextControls,
    -1,
    4,
    {
        {gTextAccel, 0, updateSlider, 2, 0},
        {gTextSpeed, 0, updateSlider, 3, 0},
        {gTextManual, 0, updateSlider, 5, 0},
        {gTextColor, -2, updateSlider, 0, 0},
    },
};

extern char gTextAskAFriend[];
extern char gTextDoYouWantTo[];
extern char gTextThinkAboutIt[];
extern char gTextTryAgain[];

MenuPage gThinkMenu = {
    256,
    60,
    3072,
    1024,
    gTextDoYouWantTo,
    0,
    3,
    {
        {gTextThinkAboutIt, 6, openMenuPage, 1, 0},
        {gTextAskAFriend, 6, openMenuPage, 6, 0},
        {gTextTryAgain, 6, openMenuPage, 3, 0},
    },
};

extern char gTextBlank[];
extern char gTextGetALife[];

MenuPage gGetALifeMenu = {256, 80, 3072, 1024, gTextGetALife, 0, 5, {{gTextBlank, 6, closeMenu, 0, 0}}};

void changePlayer(void);
extern char gTextSaveGame[];
extern char gTextUseSlot0[];
void saveGame(s32 menu, s16 mode);

MenuPage gSaveMenu = {
    256,
    60,
    3072,
    1024,
    gTextSaveGame,
    0,
    4,
    {
        {gTextNo, 6, closeMenu, 0, 0},
        {gTextYes, 6, saveGame, 0, 0},
        {gTextUseSlot0, -1, changePlayer, 0, 0},
    },
};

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

extern char gTextContinueGame[];
extern char gTextNewGame[];
void continueGame(void);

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

/* never read */
char gUnusedPauseTexts[][32] = {
    "CONTINUE",
    "RESTART",
    "QUICK SAVE",
    "STEP",
};

/* never read */
char gUnusedLevelText[] = "LEVEL xx";

extern char gTextChurch[];
extern char gTextDullesAirport[];
extern char gTextNewWing[];
extern char gTextPlaneIntercept[];
extern char gTextPlaneInterior[];
extern char gTextRunway[];
extern char gTextSnowmobileChase[];
extern char gTextTunnel[];

char *gLevelTitles[] = {
    gTextDullesAirport, gTextNewWing, gTextTunnel, gTextRunway, gTextPlaneInterior, gTextChurch,
    gTextSnowmobileChase, gTextPlaneIntercept,
};

CityLightColor gCityLightColors[] = {
    {255, 255, 255},
    {255, 0, 0},
    {0, 0, 255},
    {0, 255, 0},
    {128, 128, 0},
    {0, 128, 128},
    {64, 0, 0},
    {0, 64, 0},
};

