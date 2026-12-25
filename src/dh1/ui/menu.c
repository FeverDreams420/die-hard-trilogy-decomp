#include "common.h"
#include "packed_prim.h"
#include "psyq/libetc.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "dh1/menu.h"
#include "dh1/prim.h"
#include "dh1/psyq.h"
#include "dh1/actor/enemy.h"
#include "dh1/effect/effect.h"
#include "dh1/engine/memcard.h"
#include "dh1/engine/sound.h"
#include "dh1/gfx/draw.h"
#include "dh1/gfx/gte.h"
#include "dh1/gfx/model.h"
#include "dh1/level/level_flow.h"
#include "dh1/main.h"
#include "dh1/object/scenery.h"
#include "dh1/ui/cheat.h"
#include "dh1/ui/high_score.h"
#include "dh1/ui/menu.h"
#include "dh1/ui/text.h"
#include "dh1/ui/title.h"

extern MenuPage gPauseMenu;
extern MenuPage gQuitMenu;
extern MenuPage gOptionsMenu;
extern MenuPage gChooseMenu;
extern MenuPage gGetALifeMenu;
extern MenuPage gSaveMenu;
extern MenuPage *gMenuPages[];
extern MenuPage *gMenuPage1;
extern MenuPage *gMenuPage3;
extern MenuPage *gMenuPage4;
extern MenuPage *gMenuPage5;
extern MenuPage *gMenuPage6;
extern MenuPage *gMenuPage7;

void fadeOutMenu(MenuScreen *obj);
void openMenuPage(MenuScreen *obj, s16 i);

MenuPage gPauseMenu = {
    160,
    58,
    2048,
    1024,
    "PAUSE MODE",
    0,
    0,
    {
        {"CONTINUE", 64, {0, 0}, fadeOutMenu, 0, 0},
        {"QUIT", 64, {0, 0}, openMenuPage, 3, 0},
        {"OPTIONS", 64, {0, 0}, openMenuPage, 4, 0},
    },
};

void quitFromMenu(MenuScreen *obj, s32 unused);

MenuPage gQuitMenu = {
    160,
    58,
    2048,
    1024,
    "QUIT GAME",
    0,
    1,
    {
        {"NO", 64, {0, 0}, fadeOutMenu, 0, 0},
        {"YES", 64, {0, 0}, quitFromMenu, 0, 0},
        {"NOT REALLY SURE", 64, {0, 0}, openMenuPage, 5, 0},
    },
};

void menuStub(void);
void updateSlider(MenuScreen *obj);

MenuPage gOptionsMenu = {
    60,
    50,
    2048,
    768,
    "OPTIONS",
    -1,
    1,
    {
        {"MUSIC", 0, {0, 0}, updateSlider, 0, 0},
        {"SOUND", 0, {0, 0}, updateSlider, 1, 0},
        {"SAVE TO SLOT", 64, {0, 0}, openMenuPage, 7, 0},
        {"BLOOD", 0, {0, 0}, updateSlider, 3, 0},
        {"TARGETS", 65535, {0, 0}, menuStub, 14, 0},
    },
};

MenuPage gChooseMenu = {
    160,
    58,
    2048,
    1024,
    "CHOOSE",
    0,
    3,
    {
        {"MAYBE", 64, {0, 0}, openMenuPage, 1, 0},
        {"ASK A FRIEND", 64, {0, 0}, openMenuPage, 6, 0},
        {"TRY AGAIN", 64, {0, 0}, openMenuPage, 3, 0},
    },
};

MenuPage gGetALifeMenu = {160, 80, 2048, 1024, "GET A LIFE", 0, 5, {{" ", 320, {0, 0}, fadeOutMenu, 0, 0}}};

void changePlayer(void);
void saveGame(s32 menu, s16 mode);

MenuPage gSaveMenu = {
    160,
    58,
    2048,
    1024,
    "SAVE GAME",
    0,
    4,
    {
        {"NO", 320, {0, 0}, fadeOutMenu, 0, 0},
        {"YES", 320, {0, 0}, saveGame, 0, 0},
        {"USE SLOT", 65533, {0, 0}, changePlayer, 0, 0},
    },
};


SVECTOR gTextRot = {0, 2048, 0};

s32 drawBlackMesh(void *data, ModelPos *arg) {
    LetterMesh *m = (LetterMesh *)data;
    SVECTOR unused;
    SVECTOR rot = gTextRot;
    VECTOR scale = {32000, 32000, 32000};
    LetterFace *f;
    u32 *ot;
    s16 n;

    if (m == NULL) {
        return 0;
    }
    gTempVec.vx = arg->x - 0xA0;
    gTempVec.vy = arg->y - 0xB4;
    gTempVec.vz = arg->z;
    PushMatrix();
    TransMatrix(&gTempMatrix, &gTempVec);
    SetTransMatrix(&gTempMatrix);
    setViewRotation(&rot, &gTempMatrix);
    ScaleMatrix(&gTempMatrix, &scale);
    SetRotMatrix(&gTempMatrix);
    f = m->faces;
    n = (u16)m->nfaces;
    while (n--) {
        if (f->tri != 0) {
            PackedF3 *p = gNextPrim;

            gOtz = RotTransPers3(f->v[2], f->v[1], f->v[0], &p->xy0, &p->xy1, &p->xy2, &gGteP, &gGteFlag);
            if (!(gGteFlag & ~0x1FFF)) {
                SetPolyF3(p);
                p->b0 = p->g0 = p->r0 = 0;
                ot = gCurOt;
                if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                    AddPrim(ot, p++);
                }
                gNextPrim = p;
            }
        } else {
            PackedF4 *p = gNextPrim;

            gOtz = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &p->xy0, &p->xy1, &p->xy3, &p->xy2, &gGteP, &gGteFlag);
            if (!(gGteFlag & ~0x1FFF)) {
                SetPolyF4(p);
                p->b0 = p->g0 = p->r0 = 0;
                ot = gCurOt;
                if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                    AddPrim(ot, p++);
                }
                gNextPrim = p;
            }
        }
        f++;
    }
    PopMatrix();
    return -1;
}

s16 initLetterMesh(LetterMesh *m, s32 center) {
    s16 minx = 0x4000;
    s16 minz = 0x4000;
    s16 maxx = -0x4000;
    s16 maxz = -0x4000;
    s16 maxy = -0x4000;
    s16 miny = 0x4000;
    s32 n = m->nfaces;
    LetterFace *f = m->faces;
    SVECTOR *verts = (SVECTOR *)&m->faces[n];
    SVECTOR *v;
    s16 width;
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
            f->tri = 0;
        } else {
            f->v[3] = (SVECTOR *)idx;
            f->tri = 1;
        }
        f->unused = 0;
        f++;
    }
    center = (s16)center;
    if (!center) {
        return 0;
    }
    k = m->nverts;
    while (k--) {
        if (verts[k].vx < minx) minx = verts[k].vx;
        if (verts[k].vx > maxx) maxx = verts[k].vx;
        if (verts[k].vz < minz) minz = verts[k].vz;
        if (verts[k].vz > maxz) maxz = verts[k].vz;
        if (verts[k].vy < miny) miny = verts[k].vy;
        if (verts[k].vy > maxy) maxy = verts[k].vy;
    }
    k = m->nverts;
    width = maxx - minx;
    minx = (minx + maxx) >> 1;
    minz = (minz + maxz) >> 1;
    while (k--) {
        verts[k].vx -= minx;
        verts[k].vz -= minz;
    }
    k = m->nverts;
    maxx = (miny + maxy) >> 1;
    while (k--) {
        v = &verts[k];
        s = ((v->vy - miny) * 8) / (maxy - miny);
        if (s < 0) s = 0;
        if (s > 7) s = 7;
        v->pad = s;
        v->vy -= maxx;
    }
    return width;
}

void changePlayer(void) {
    if ((gPadPressed[0] & 0x2000) || (gPadPressed[0] & 0x40)) {
        gSaveData->currentPlayer++;
    }
    if (gPadPressed[0] & 0x8000) {
        gSaveData->currentPlayer--;
    }
    gSaveData->currentPlayer &= 7;
}

void resetMenu(MenuScreen *obj) {
    s16 i;

    obj->unk3A = 0;
    for (i = 0; i < 5; i++) {
        obj->selected[i] = 0;
        obj->flash[i] = 0x1000;
    }
    obj->cursor = 0;
    obj->selected[0] = 2;
    obj->zoom = 0;
}

void openPauseMenu(MenuScreen *obj) {
    gDrawStaticBoxes = 0;
    obj->page = (s32)&gPauseMenu;
    resetMenu(obj);
}

void closeMenu(MenuScreen *obj) {
    obj->open = 0;
}

void openMenuPage(MenuScreen *obj, s16 i) {
    obj->page = gMenuPages[i];
    resetMenu(obj);
}

void fadeOutMenu(MenuScreen *obj) {
    obj->closing = -1;
}

void quitFromMenu(MenuScreen *obj, s32 unused) {
    obj->closing = -1;
    gPauseResult = 2;
}

void menuStub(void) {
}

void drawSlider(s16 t, s32 y) {
    s16 top = y - 8;
    s16 bottom = y + 8;
    POLY_G4 *p = gNextPrim;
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
    ot = gCurOt + 2;
    if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
        AddPrim(ot, p++);
    }
    p->x0 = p->x2 = lerp12(0xD2, 0x116, t);
    p->x1 = p->x3 = lerp12(0xD6, 0x12A, t);
    p->y0 = p->y1 = y2 - 9;
    p->y2 = p->y3 = y2 + 9;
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
    ot = gCurOt + 1;
    if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
        AddPrim(ot, p++);
    }
    gNextPrim = p;
}

void updateSlider(MenuScreen *obj) {
    MenuPage *t = obj->page;
    u16 state = t->items[obj->cursor].arg;
    s32 params[6];

    if (gPadMapped[0] & 0x2000) {
        t->items[obj->cursor].value = stepTowards((s16)t->items[obj->cursor].value, 0x1000, 0x80);
    }
    if (gPadMapped[0] & 0x8000) {
        t->items[obj->cursor].value = stepTowards((s16)t->items[obj->cursor].value, 0, 0x80);
    }
    switch ((s16)state) {
    case 0:
        setCdVolume(gSaveData->musicVolume * 4, 0);
        obj->cdVolumeSet = -1;
        break;
    case 1:
        if ((gPadPressed[0] & 0x40) || (gPadReleased[0] & 0x8000) || (gPadReleased[0] & 0x2000)) {
            params[0] = 6;
            params[1] = 0x3FFF;
            params[2] = 0;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            playSound(params);
        }
        break;
    }
}

s16 drawMenu(MenuScreen *menu, s32 shadow) {
    s16 sh = shadow;
    MenuPage *def = menu->page;
    u8 c0[4];
    u8 c1[4];
    u8 unused[4];
    s32 params[6];
    s16 *scale;
    u8 *a;
    u8 *b;
    s16 x;
    s16 y;
    s16 sc;
    s32 h;
    s16 *cur;
    s16 on;
    s16 i;

    x = def->x;
    y = def->y;
    sc = (gSinTable[menu->zoom] * 7) >> 4;
    drawText(gScreenWidth >> 1, y, def->title, sc, 0x600, gMenuSelectedTop, gMenuSelectedBottom);
    y += 0x2C;
    scale = gSinTable;
    for (i = 0; i < 5; i++) {
        if (&def->items[i] == NULL || def->items[i].name[0] == 0) {
            break;
        }
        switch (menu->selected[i]) {
        case 2:
            menu->selected[i] = 1;
        case 1:
            a = gMenuSelectedTop;
            b = gMenuSelectedBottom;
            break;
        case 0:
        default:
            b = gMenuUnselected;
            a = gMenuUnselected;
            break;
        }
        c0[0] = lerp12(a[0], 0xFF, menu->flash[i]);
        c0[1] = lerp12(a[1], 0xFF, menu->flash[i]);
        c0[2] = lerp12(a[2], 0xFF, menu->flash[i]);
        c1[0] = lerp12(b[0], 0xFF, menu->flash[i]);
        c1[1] = lerp12(b[1], 0xFF, menu->flash[i]);
        c1[2] = lerp12(b[2], 0xFF, menu->flash[i]);
        if (menu->flash[i] > 0) {
            menu->flash[i] -= 0x400;
        } else {
            menu->flash[i] = 0;
        }
        sc = (scale[menu->zoom] * def->scaleX) >> 12;
        switch ((u16)def->items[i].key) {
        case 0xFFFD:
            gTextLeftAlign = def->leftAlign;
            h = def->scaleY;
            drawText(x, y, def->items[i].name, sc, h, c0, c1);
            drawTextSemi(x + 4, y + 2, def->items[i].name, sc, h, gColorBlack, gColorBlack);
            drawNumber(x + 0x78, y, gSaveData->currentPlayer + 1, sc, h, c0, c1);
            drawNumberSemi(x + 0x7C, y + 2, (char *)(gSaveData->currentPlayer + 1), sc, h, gColorBlack, gColorBlack);
            break;
        case 0xFFFE:
            drawText(0xA0, y, def->items[i].name, sc, def->scaleY, c0, c1);
            cur = &gSwitches[10];
            drawNumber(0xFE, y, *cur, sc, def->scaleY, gColorYellow, gColorPeach);
            if (menu->selected[i] == 1) {
                if (*gPadPressed & 0x2000) {
                    gSwitches[def->items[i].arg]++;
                }
                if (*gPadPressed & 0x8000) {
                    gSwitches[def->items[i].arg]--;
                }
                if (*gPadPressed & 0x40) {
                    params[0] = gSwitches[def->items[i].arg];
                    params[1] = 0x3FFF;
                    params[2] = 0;
                    params[3] = gSoundTestPitch;
                    params[4] = 0;
                    params[5] = 0;
                    playSound(params);
                }
            }
            break;
        case 0xFFFF:
            gTextLeftAlign = def->leftAlign;
            drawText(x, y, def->items[i].name, sc, def->scaleY, c0, c1);
            gTextLeftAlign = def->leftAlign;
            drawTextSemi(x + 4, y + 2, def->items[i].name, sc, def->scaleY, gColorBlack, gColorBlack);
            if (gSwitches[def->items[i].arg] != 0) {
                drawText(0xFE, y, "ON", sc, def->scaleY, gColorWhite, gColorBlue);
                drawTextSemi(0x102, y + 2, "ON", sc, def->scaleY, gColorBlack, gColorBlack);
            } else {
                drawText(0xFE, y, "OFF", sc, def->scaleY, gColorWhite, gColorRed);
                drawTextSemi(0x102, y + 2, "OFF", sc, def->scaleY, gColorBlack, gColorBlack);
            }
            if (menu->selected[i] == 1) {
                on = 0;
                if (*gPadPressed & 0x2000) {
                    gSwitches[def->items[i].arg] = -1;
                    on = -1;
                }
                if (*gPadPressed & 0x8000) {
                    gSwitches[def->items[i].arg] = 0;
                    on = -1;
                }
                if (on != 0) {
                    params[0] = 0x1F;
                    params[1] = 0x1000;
                    params[2] = 0;
                    params[3] = 0x400;
                    params[4] = 0;
                    params[5] = 0;
                    playSound(params);
                }
            }
            break;
        case 0:
            gTextLeftAlign = -1;
            drawText(x, y, def->items[i].name, sc, def->scaleY, c0, c1);
            if (sh != 0) {
                gTextLeftAlign = -1;
                drawTextSemi(x + 4, y + 2, def->items[i].name, sc, def->scaleY, gColorBlack, gColorBlack);
            }
            drawSlider(def->items[i].value, y);
            break;
        default:
            gTextLeftAlign = def->leftAlign;
            drawText(x, y, def->items[i].name, sc, def->scaleY, c0, c1);
            if (sh != 0) {
                gTextLeftAlign = def->leftAlign;
                drawTextSemi(x + 4, y + 2, def->items[i].name, sc, def->scaleY, gColorBlack, gColorBlack);
            }
            break;
        }
        y++;
        y += (def->scaleY * 15) >> 9;
    }
    if (menu->closing != 0) {
        if (menu->zoom > 0) {
            menu->zoom -= 0x100;
        } else {
            menu->zoom = 0;
            menu->open = 0;
        }
    } else if (menu->zoom >= 0x400) {
        menu->zoom = 0x400;
    } else {
        menu->zoom += 0x100;
    }
    return y;
}

void flipMenuFrame(void) {
    readPads();
    latchPadEvents();
    gPadMapped[0] = gPadHeld[0];
    DrawOTag(gCurOt + 0x9FF);
    DrawSync(0);
    VSync(0);
    while (gVblankCount < 3) {
        if (GetRCnt(0xF2000001) > 0x400) {
            break;
        }
    }
    ResetRCnt(0xF2000001);
    gVblankCount = 0;
    PutDispEnv(&gFrameBuffers[gFrameIndex].disp);
    ClearOTagR(gCurOt, 3);
    gFrameIndex ^= 1;
    PutDrawEnv(&gFrameBuffers[gFrameIndex].draw);
}

void menuFrameStub(void) {
    u8 unused[24];
}

void updateMenu(MenuScreen *obj, s16 show, s16 y, s16 canBack) {
    MenuPage *m = obj->page;
    MenuItem *item = &m->items[obj->cursor];
    s32 params[6];

    if (item->key == 0) {
        updateSlider(obj);
    }
    if (gPadPressed[0] & 0x4000) {
        obj->selected[obj->cursor] = 0;
        obj->cursor++;
        if (m->items[obj->cursor].name[0] == 0 || obj->cursor >= 5) {
            obj->cursor = 0;
        }
        obj->selected[obj->cursor] = 2;
        obj->flash[obj->cursor] = 0x1000;
        params[0] = 0x1F;
        params[1] = 0x1000;
        params[2] = 0;
        params[3] = 0x400;
        params[4] = 0;
        params[5] = 0;
        playSound(params);
    }
    if (gPadPressed[0] & 0x1000) {
        obj->selected[obj->cursor] = 0;
        obj->cursor--;
        if (obj->cursor == -1) {
            obj->cursor = 4;
            if (m->items[4].name[0] == 0) {
                do {
                    obj->cursor--;
                } while (m->items[obj->cursor].name[0] == 0);
            }
        }
        obj->selected[obj->cursor] = 2;
        obj->flash[obj->cursor] = 0x1000;
        params[0] = 0x1F;
        params[1] = 0x1000;
        params[2] = 0;
        params[3] = 0x400;
        params[4] = 0;
        params[5] = 0;
        playSound(params);
    }
    if ((s16)gPadPressed[0] & item->key) {
        if (item->key != 0xFFFF) {
            params[0] = 0x1F;
            params[1] = 0x1000;
            params[2] = 0;
            params[3] = 0x800;
            params[4] = 0;
            params[5] = 0;
            playSound(params);
        }
        item->func(obj, item->arg);
    }
    if (gPadPressed[0] & 0x10) {
        if (m != &gPauseMenu && canBack && m->back) {
            openMenuPage(obj, m->back);
        }
    }
    if (show) {
        if (item->key == 0 || item->key > 0xFFF0) {
            drawText(160, y, "USE LEFT AND RIGHT TO CHANGE", 0x400, 0x200, gColorPeach, gColorDarkRed);
            drawTextSemi(164, y + 2, "USE LEFT AND RIGHT TO CHANGE", 0x400, 0x200, gColorBlack, gColorBlack);
        } else {
            drawText(160, y, "PRESS X TO SELECT", 0x400, 0x200, gColorPeach, gColorDarkRed);
            drawTextSemi(164, y + 2, "PRESS X TO SELECT", 0x400, 0x200, gColorBlack, gColorBlack);
        }
    }
}

void pauseTask(void) {
    MenuScreen *d = (MenuScreen *)gCurTask->vals;
    u8 c0[4] = {0xFF, 0xC0, 0x80, 0x00};
    u8 c1[4] = {0x80, 0x00, 0x00, 0x00};
    u8 c2[4] = {0x40, 0x20, 0x20, 0x00};
    s16 cur;
    s16 i;
    s16 k;
    s16 y;
    u16 frame;

    if (gTransitionActive != 0 || gGameMode != 11 || gDemoMode != 0) {
        return;
    }
    if (gPadConnected[0] != 0) {
        if (gPadMapped[0] & 0x100) {
            if (gPadMapped[0] & 0x800) {
                d->holdTimer += 2;
                if ((s16)(d->holdTimer - 1) > 60) {
                    quitFromMenu(d, 0);
                }
                return;
            }
            d->holdTimer = 0;
            return;
        }
        if (!(gPadPressed[0] & 0x800)) {
            d->holdTimer = 0;
            return;
        }
    }
    muteAllVoices();
    setCdVolume(0, 0);
    frame = gFrameIndex;
    d->cdVolumeSet = 0;
    d->page = &gPauseMenu;
    DrawSync(0);
    VSync(0);
    ClearOTagR(gCurOt, 10);
    gFrameIndex ^= 1;
    for (i = 0; i < 0xA00; i++) {
        gFrameBuffers[gFrameIndex].ot[i] = gCurOt[i];
    }
    cur = gFrameIndex;
    d->prims[0] = gFrameBuffers[cur].prims;
    d->sprites[0] = gFrameBuffers[cur].sprites;
    d->bufs[0] = gFrameBuffers[cur].buf;
    d->prims[1] = (u8 *)gFrameBuffers[cur].prims + 0x55F0;
    gFrameIndex = cur ^ 1;
    d->sprites[1] = (u8 *)gFrameBuffers[cur].sprites + 0x2710;
    d->bufs[1] = gFrameBuffers[cur].buf + 0x59D8;
    d->closing = 0;
    d->open = -1;
    resetMenu(d);
    clearCheatKeys();
    gCardOverwrite = 0;
    while (d->open != 0 || gFrameIndex == (s16)frame) {
        flipMenuFrame();
        updateCdAudio();
        gNextShadedFT4 = d->bufs[gFrameIndex];
        gNextRawFT4 = d->sprites[gFrameIndex];
        gNextPrim = d->prims[gFrameIndex];
        gOptionsMenu.items[0].value = gSaveData->musicVolume;
        gOptionsMenu.items[1].value = gSaveData->soundVolume;
        gOptionsMenu.items[3].value = gSaveData->gore;
        y = drawMenu(d, -1);
        if (d->closing == 0) {
            updateMenu(d, -1, y, -1);
        }
        gSaveData->musicVolume = gOptionsMenu.items[0].value;
        gSaveData->soundVolume = gOptionsMenu.items[1].value;
        gSaveData->gore = gOptionsMenu.items[3].value;
        if (d->cdVolumeSet == 0) {
            setCdVolume(0, 0);
        }
        d->cdVolumeSet = 0;
        if (gGameMode == 9) {
            d->open = 0;
        }
        if (gPadPressed[0] & 0x800) {
            d->closing = -1;
        }
        if ((s16)readCheatKeys() != 0) {
            d->closing = -1;
        }
    }
    flipMenuFrame();
    DrawOTag(gCurOt + 0x9FF);
    gNextRawFT4 = gFrameBuffers[(s16)(frame ^ 1)].sprites;
    for (i = 0; i < 500; i++) {
        SetPolyFT4(gNextRawFT4);
        gNextRawFT4->code |= 1;
        gNextRawFT4++;
    }
    gNextShadedFT4 = (PackedFT4 *)gFrameBuffers[gFrameIndex].buf;
    gNextRawFT4 = gFrameBuffers[gFrameIndex].sprites;
    gNextPrim = gFrameBuffers[gFrameIndex].prims;
    setCdVolume(gSaveData->musicVolume * 4, 0);
    restoreVoiceVolumes(0);
    resumeCdAudio();
    for (k = 0; k < 2; k++) {
        gPadMapped[k] = 0;
        gPadPressed[k] = 0;
        gPadPressedBuf[k] = 0;
        gPadReleased[k] = 0;
        gPadReleasedBuf[k] = 0;
        gPadHeld[k] = 0;
        gPadPrev[k] = 0;
    }
}

void pauseInitTask(void) {
    MenuScreen *d;

    d = (MenuScreen *)gCurTask->vals;
    gCurTask->r = 0xFF;
    gCurTask->g = 0;
    gCurTask->b = 0xFF;
    d->unk30 = -1;
    d->holdTimer = 0;
    gUnusedPause = 0;
    gPauseResult = 0;
    gMenuPage1 = &gPauseMenu;
    gMenuPage3 = &gQuitMenu;
    gMenuPage4 = &gOptionsMenu;
    gMenuPage5 = &gChooseMenu;
    gMenuPage6 = &gGetALifeMenu;
    gMenuPage7 = &gSaveMenu;
    gCurTask->func = pauseTask;
}
