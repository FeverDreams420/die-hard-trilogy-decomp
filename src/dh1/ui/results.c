#include "common.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "task.h"
#include "dh1/object.h"
#include "dh1/prim.h"
#include "dh1/vec.h"
#include "dh1/actor/enemy.h"
#include "dh1/actor/spawn.h"
#include "dh1/effect/effect.h"
#include "dh1/engine/sound.h"
#include "dh1/engine/task.h"
#include "dh1/gfx/draw.h"
#include "dh1/gfx/gte.h"
#include "dh1/gfx/model.h"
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
#include "dh1/ui/text.h"

extern char gHostagesSavedText[];
extern char gSkipHelpText[];
extern SVECTOR gResultsWalkIn;
extern char gMultiplierText[];
extern char gPercentText[];
extern char gBonusText[];
extern PackedTex *gTexInfo;

#ifdef NON_MATCHING
s16 drawCharacter(void *obj, void *model, s16 fade, s32 shadow, Anim *animp);
#endif

extern s16 drawCharacter(void *obj, void *model, s16 fade, s32 shadow, Anim *anim);

INCLUDE_RODATA("asm/dh1/nonmatchings/ui/results", gHostagesSavedText);

INCLUDE_RODATA("asm/dh1/nonmatchings/ui/results", gSkipHelpText);

void resultsRowTask(void) {
    ResultsRow *obj = (ResultsRow *)gCurTask->vals;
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
                t = obj->walk[i] += 0x48;
                fade = lerp12(0, 0xFE5, (s16)t);
                if (obj->walk[i] > 0x1000) {
                    obj->state[i] = 2;
                    id = 0x26;
                    if (obj->kind[i] == 2) {
                        id = 0x1D;
                    } else if (obj->kind[i] == 0) {
                        id = 0x28;
                    }
                    setAnim(&obj->anim[i], id, 0, 0xF6, 8);
                }
                advanceAnim(&obj->anim[i]);
                break;
            case 2:
                t = 0x1000;
                fade = 0x1000;
                advanceAnim(&obj->anim[i]);
                break;
            case 3:
                obj->rot[i].vx = stepTowards(obj->rot[i].vx, -0x400, 0x10);
                obj->rot[i].vy = stepAngleTowards(obj->rot[i].vy, 0, 0x10);
                obj->rot[i].vz += 0x40;
                obj->knockPhase[i] += 0x20;
                t = 0x1000;
                obj->vel[i].vy -= 6;
                if (obj->pos[i].vy < 0) {
                    obj->state[i] = 5;
                }
                fade = 0x1000;
                if (advanceAnim(&obj->anim[i]) != 0) {
                    obj->state[i] = 5;
                }
                break;
            case 4:
                t = obj->walk[i] += 0x48;
                fade = lerp12(0x1000, 0, (s16)t - 0x1000);
                if ((s16)fade == 0) {
                    obj->state[i] = 5;
                }
                advanceAnim(&obj->anim[i]);
                break;
            }
            lerpVec3(&obj->start[i].vx, &obj->pos[i].vx, t, &pos.vx);
            z = drawCharacter(&pos, &obj->rot[i], fade, 0, &obj->anim[i]);
            if (gOtz > 8 && z > 7) {
                ot = gCurOt + gOtz;
                if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                    AddPrims(ot, gBodyOt + 0x14, gBodyOt);
                }
            }
        }
    } while (i-- != 0);
    if (alive == 0) {
        removeCurrentTask();
    }
}

INCLUDE_SDATA("asm/dh1/nonmatchings/ui/results", gResultsWalkIn);

INCLUDE_SDATA("asm/dh1/nonmatchings/ui/results", gMultiplierTop);

INCLUDE_SDATA("asm/dh1/nonmatchings/ui/results", gMultiplierBottom);

INCLUDE_SDATA("asm/dh1/nonmatchings/ui/results", gMultiplierTop2);

INCLUDE_SDATA("asm/dh1/nonmatchings/ui/results", gMultiplierBottom2);

void initResultsMan(ResultsRow *obj, s16 idx, s16 look) {
    SVECTOR v = gResultsWalkIn;

    obj->pos[idx].vx = idx * 600 - 2100;
    obj->pos[idx].vy = 0;
    obj->pos[idx].vz = obj->z;
    obj->rot[idx].vx = 0;
    obj->rot[idx].vy = randRange(0x1000);
    obj->rot[idx].vz = 0;
    obj->state[idx] = 0;
    obj->walk[idx] = randRange(0x800);
    obj->knockPhase[idx] = 0;
    transformPoint(&obj->rot[idx], &v, &obj->pos[idx], &obj->start[idx]);
    initAnim(&obj->anim[idx]);
    setAnimLook(&obj->anim[idx], look);
    setAnim(&obj->anim[idx], 7, randomAnimTime(7), 0xF6, 8);
    obj->anim[idx].headTurn = 0;
    obj->anim[idx].flags = 0;
    obj->kind[idx] = look;
}

extern void initResultsMan();

s32 createResultsRow(s16 a, s16 b) {
    struct Task *task;
    ResultsRow *obj;
    s16 i;
    s16 n;

    task = createTask(resultsRowTask, 9, 0x218);
    i = 5;
    if (task != NULL) {
        obj = task->vals;
        obj->z = a;
        while (1) {
            initResultsMan(obj, i, b);
            n = i--;
            if (n == 0) break;
        }
        obj->unk206 = 0;
        obj->unk204 = 0;
        return (s32)obj;
    }
    return 0;
}

void dismissResultsRows(void) {
    ResultsScreen *obj = (ResultsScreen *)gCurTask->vals;
    ResultsRow *item;
    s16 i;
    s16 j;

    i = 2;
    do {
        item = obj->rows[i];
        j = 5;
        do {
            if (item->state[j] == 2) {
                item->state[j] = 4;
                setAnim(&item->anim[j], 7, randomAnimTime(7), 0xF6, 8);
            }
        } while (j-- != 0);
    } while (i-- != 0);
}

void createResultsRows(s16 look) {
    s16 v = 600;
    s16 i = 2;
    ResultsScreen *obj = gCurTask->vals;

    do {
        obj->rows[i] = (ResultsRow *)createResultsRow(v, look);
        v -= 600;
    } while (i--);
}

void resultsEndTask(void) {
    ResultsScreen *d = (ResultsScreen *)gCurTask->vals;

    d->camHeight = stepTowards(d->camHeight, 0xC00, 0x40);
    setOrbitCamera(d->camAngle, d->camHeight);
    d->camAngle += 8;
    drawSpotlitFloor();
    scoreTask();
    drawPaddedNumber(160, 34, gGameState.score, 0x600, 1200, gColorBlue, gColorWhite, 8);
    if (gLoadState == 6) {
        if (gEndReason == 1 || gEndReason == 5) {
            removeTasksByFlags(8);
            gScoreScreenOn = 2;
            gCurTask->func = nameEntryInitTask;
        } else {
            gScoreScreenOn = 0;
            gLoadState = 7;
            startTransition(3);
        }
    }
}

void resultsStub(void) {
}

extern Color4 gMultiplierTop;
extern Color4 gMultiplierBottom;
extern Color4 gMultiplierTop2;
extern Color4 gMultiplierBottom2;

void drawMultiplier(ResultsScreen *p) {
    Color4 top = gMultiplierTop;
    Color4 bottom = gMultiplierBottom;
    Color4 top2 = gMultiplierTop2;
    Color4 bottom2 = gMultiplierBottom2;
    s16 w;
    s16 h;
    s32 n;

    n = p->perPercent / 100;
    if (n < 10) {
        gMultiplierText[1] = n + '0';
        gMultiplierText[4] = '\0';
    } else {
        gMultiplierText[1] = p->perPercent / 1000 + '0';
        gMultiplierText[2] = p->perPercent / 100 % 10 + '0';
        gMultiplierText[4] = '0';
        gMultiplierText[5] = '\0';
    }
    if (p->multiplierZoom < 0x100) {
        p->multiplierZoom += 20;
        if (p->multiplierZoom >= 0x100) {
            top.c[0] = 0xFF;
            top.c[1] = 0xFF;
            top.c[2] = 0xFF;
            bottom.c[0] = 0xFF;
            bottom.c[1] = 0xFF;
            bottom.c[2] = 0xFF;
            p->multiplierZoom = 0x100;
            drawText(160, 96, gMultiplierText, 0xEA6, 600, top.c, bottom.c);
        }
    } else {
        p->multiplierZoom = 0x100;
        drawText(160, 96, gMultiplierText, 0xEA6, 600, top2.c, bottom2.c);
    }
    w = 0x75300 / p->multiplierZoom;
    h = 0x38400 / p->multiplierZoom;
    if (p->tally == 1) {
        drawText(160, 72, gHostagesSavedText, w, h, top.c, bottom.c);
        p->percentLeft = 100 - p->count;
    }
}

char gMultiplierText[8] = "X100";

INCLUDE_SDATA("asm/dh1/nonmatchings/ui/results", gPercentTop);

INCLUDE_SDATA("asm/dh1/nonmatchings/ui/results", gPercentBottom);

void drawMultiplierLeaving(ResultsScreen *p) {
    Color4 top = gMultiplierTop;
    Color4 bottom = gMultiplierBottom;
    Color4 unused0 = gMultiplierTop2;
    Color4 unused1 = gMultiplierBottom2;
    s16 w;
    s16 h;

    if (p->multiplierZoom <= 0x300) {
        p->multiplierZoom += 0x20;
        w = 0x75300 / p->multiplierZoom;
        h = 0x38400 / p->multiplierZoom;
        if (p->prevTally == 1) {
            drawText(160, 72, gHostagesSavedText, w, h, top.c, bottom.c);
        }
    }
}

void knockDownMan(ResultsScreen *obj) {
    ResultsRow *sub;
    s32 params[6];
    s16 n;
    s16 idx;

    if (obj->knockDelay < 0 && obj->count != obj->target) {
        obj->knockDelay = 1;
        n = obj->count * 18 / 100;
        obj->knocked = n;
        sub = obj->rows[n / 6];
        obj->slot = idx = n % 6;
        if (sub->state[idx] != 3) {
            params[0] = (s16)randRange(3) + 41;
            params[1] = 0x2000;
            params[2] = ((s16)randRange(5) << 10) - 0x800;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            playSound(params);
            params[0] = 0x11;
            params[1] = 0x17D0;
            params[2] = ((s16)randRange(5) << 10) - 0x800;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            playSound(params);
            sub->state[idx] = 3;
            sub->knockPhase[idx] = 0x800;
            sub->vel[idx].vx = randRange(0x40) - 0x20;
            sub->vel[idx].vz = randRange(0x40) - 0x20;
            sub->vel[idx].vy = 0xC0;
            setAnim(&sub->anim[idx], 0x1C, 0, 0xF6, 8);
            sub->anim[idx].flags = 1;
            createSmokePuff(&sub->pos[idx], 0, 0);
        }
        obj->unk40 = 0;
        obj->count++;
    }
}

extern Color4 gPercentTop;
extern Color4 gPercentBottom;

void drawPercent(ResultsScreen *p) {
    Color4 top = gPercentTop;
    Color4 bottom = gPercentBottom;
    s32 params[6];
    s32 w;
    s32 h;

    if (p->percentZoom < 0x150) {
        p->percentZoom += 0x10;
        if (p->percentZoom >= 0x100) {
            top.c[0] = 0xFF;
            top.c[1] = 0xFF;
            top.c[2] = 0xFF;
            bottom.c[0] = 0xFF;
            bottom.c[1] = 0xFF;
            bottom.c[2] = 0xFF;
        }
        if (p->percentZoom == 0x100) {
            params[0] = 0x1B;
            params[1] = 0x3FFF;
            params[2] = 0;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            playSound(params);
        }
    } else {
        p->multiplierZoom = 0x100;
    }
    w = 0x271000 / p->percentZoom;
    h = 0xAF000 / p->percentZoom;
    drawNumber(0xA0, 0x8C, p->percentLeft, w, h, top.c, bottom.c);
    if (p->percentLeft == 100) {
        drawText(0x104, 0x8C, gPercentText, w / 3, h / 2, top.c, bottom.c);
    } else {
        drawText(0xF0, 0x8C, gPercentText, w / 3, h / 2, top.c, bottom.c);
    }
}

INCLUDE_SDATA("asm/dh1/nonmatchings/ui/results", gPercentText);

INCLUDE_SDATA("asm/dh1/nonmatchings/ui/results", gBonusTop);

INCLUDE_SDATA("asm/dh1/nonmatchings/ui/results", gBonusBottom);

INCLUDE_SDATA("asm/dh1/nonmatchings/ui/results", gBonusText);

void drawPercentLeaving(ResultsScreen *p) {
    Color4 top = gPercentTop;
    Color4 bottom = gPercentBottom;

    if (p->percentZoom >= 0x30) {
        p->percentZoom -= 0x10;
        if (p->percentZoom >= 0x30) {
            drawNumber(160, 140, p->percentLeft, 0x271000 / p->percentZoom, 0xAF000 / p->percentZoom, top.c, bottom.c);
        }
    }
}

extern Color4 gBonusTop;
extern Color4 gBonusBottom;

void drawBonus(ResultsScreen *p) {
    Color4 top1 = gBonusTop;
    Color4 bottom1 = gBonusBottom;
    Color4 top2 = gMultiplierTop2;
    Color4 bottom2 = gMultiplierBottom2;

    drawText(83, 198, gBonusText, 0xC00, 1200, top1.c, bottom1.c);
    drawNumber(237, 198, p->bonus, 0xC00, 1200, top2.c, bottom2.c);
}

void countBonus(ResultsScreen *screen) {
    if (screen->bonus != 0) {
        if (screen->bonus < screen->bonusStep) {
            addScore(screen->bonus);
            screen->bonus = 0;
        } else {
            addScore(screen->bonusStep);
            screen->bonus -= screen->bonusStep;
        }
    }
}

void setBonus(ResultsScreen *obj) {
    obj->bonus = obj->percentLeft * obj->perPercent;
    obj->bonusStep = obj->bonus >> 6;
    if (obj->bonusStep == 0) {
        obj->bonusStep = 1;
    }
}

void drawSkipHelp(void) {
    if (gFrameCount & 8) {
        drawText(160, 226, gSkipHelpText, 0x320, 0x12C, gColorRed, gColorWhite);
    }
}

extern Color4 gGameOverTop;
extern Color4 gGameOverBottom;
extern Color4 gCompletionBottom;

void resultsTask(void) {
    ResultsScreen *self = (ResultsScreen *)gCurTask->vals;
    Color4 c0 = gGameOverTop;
    Color4 c1 = gGameOverBottom;
    Color4 c2 = gCompletionBottom;
    Color4 c3 = gMultiplierBottom;
    Color4 c4 = gPercentTop;
    Color4 c5 = gPercentBottom;
    s32 params[6];
    s16 s;
    setOrbitCamera(self->camAngle, self->camHeight);
    self->camAngle += 8;
    drawSpotlitFloor();
    scoreTask();
    drawPaddedNumber(0xA0, 0x22, gGameState.score, 0x600, 0x4B0, gColorBlue, gColorWhite, 8);
    if (gLoadState == 6) {
        drawSkipHelp();
        if (*gPadPressed & 0x800) {
            gGameState.score = self->finalScore;
            gGameState.pendingScore = 0;
            dismissResultsRows();
            gCurTask->func = resultsEndTask;
        }
    }
    switch (self->state) {
    case 4:
        self->multiplierZoom = 0x10;
        s = gSinTable[((self->timer << 5) + 0x400) & 0xFFF];
        s = abs(s);
        c4.c[0] = lerp12(0xC8, c4.c[0], s);
        c4.c[1] = lerp12(0, c4.c[1], s);
        c4.c[2] = lerp12(0, c4.c[2], s);
        s = gSinTable[((self->timer << 5) + 0x800) & 0xFFF];
        s = abs(s);
        c5.c[0] = lerp12(0xC8, c5.c[0], s);
        c5.c[1] = lerp12(0, c5.c[1], s);
        c5.c[2] = lerp12(0, c5.c[2], s);
        switch (gEndReason) {
        case 5:
            drawText(0xA0, 0x44, "GAME COMPLETION", 0x5DC, 0x3E8, c3.c, c2.c);
            goto draw;
        case 0:
        case 4:
            drawText(0xA0, 0x44, "LEVEL COMPLETION", 0x5DC, 0x3E8, c3.c, c2.c);
        draw:
            drawText(0xA0, 0x78, gBonusText, 0x1388, 0x960, c4.c, c5.c);
            break;
        default:
            drawText(0xA0, 0x78, "GAME OVER", 0x753, 0x7D0, c0.c, c1.c);
            break;
        }
        self->camHeight = stepTowards(self->camHeight, 0x400, 0x40);
        if (self->timer-- < 0) {
            self->knockDelay = 1;
            self->state = 0;
            self->timer = 10;
            self->multiplierZoom = 0x10;
        }
        break;
    case 0:
        drawMultiplier(self);
        self->camHeight = stepTowards(self->camHeight, 0x400, 0x40);
        if (self->timer-- < 0) {
            self->state = 5;
            self->timer = 14;
            self->percentZoom = 0x30;
        }
        break;
    case 5:
        drawMultiplier(self);
        drawPercent(self);
        self->camHeight = stepTowards(self->camHeight, 0x400, 0x40);
        if (self->timer-- < 0) {
            self->knockDelay = 1;
            self->state = 1;
        }
        break;
    case 1:
        self->knockDelay--;
        self->camHeight = stepTowards(self->camHeight, 0x400, 0x40);
        knockDownMan(self);
        drawMultiplier(self);
        drawPercent(self);
        setBonus(self);
        drawBonus(self);
        if (self->count == self->target) {
            self->state = 2;
            self->timer = 10;
        }
        break;
    case 2:
        drawMultiplier(self);
        drawPercent(self);
        drawBonus(self);
        self->camHeight = stepTowards(self->camHeight, 0x400, 0x40);
        if (self->timer-- < 0) {
            dismissResultsRows();
            self->knockDelay = 1;
            self->state = 3;
            self->timer = 10;
            self->count = 0;
            self->prevTally = self->tally;
            switch (self->tally) {
            case 0:
                createResultsRows(2);
                self->tally = 1;
                self->target = self->killPercent;
                break;
            case 1:
                if (self->percent2 != 0) {
                    createResultsRows(0);
                    self->tally = 2;
                    self->target = self->percent2;
                } else {
                    self->tally = 3;
                }
                break;
            case 2:
                self->tally = 3;
                break;
            }
        }
        break;
    case 3:
        drawMultiplierLeaving(self);
        drawPercentLeaving(self);
        if (self->tally == 3) {
            self->camHeight = stepTowards(self->camHeight, 0xC00, 0x40);
        }
        if (self->bonus != 0) {
            params[0] = 0x1F;
            params[1] = 0x1000;
            params[2] = 0;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            playSound(params);
            countBonus(self);
            drawBonus(self);
            return;
        }
        if (self->timer-- < 0) {
            if (self->tally != 3) {
                params[0] = 7;
                params[1] = 0x3FFF;
                params[2] = 0;
                params[3] = 0x400;
                params[4] = 0;
                params[5] = 0;
                playSound(params);
                self->state = 0;
                self->timer = 10;
                self->multiplierZoom = 0x10;
                return;
            }
            gCurTask->func = resultsEndTask;
        }
        break;
    }
}

INCLUDE_SDATA("asm/dh1/nonmatchings/ui/results", gGameOverTop);

INCLUDE_SDATA("asm/dh1/nonmatchings/ui/results", gGameOverBottom);

INCLUDE_SDATA("asm/dh1/nonmatchings/ui/results", gCompletionBottom);

void drawWhiteFade(u8 shade) {
    TILE *tile = gNextPrim;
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
    ot = gCurOt + 1;
    if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
        AddPrim(ot, tile++);
    }
    mode = (DR_MODE *)tile;
    SetDrawMode(mode, 1, 1, GetTPage(0, 2, 0, 0), NULL);
    ot = gCurOt + 1;
    if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
        AddPrim(ot, mode++);
    }
    gNextPrim = mode;
}

typedef struct {
    u8 pad0[0x32];
    s16 level;
} ScreenFade;

void fadeInTask(void) {
    ScreenFade *obj = (ScreenFade *)gCurTask->vals;

    drawWhiteFade(obj->level);
    obj->level -= 0x20;
    if (obj->level < 0) {
        removeCurrentTask();
    }
}

void fadeInInitTask(void) {
    ((ScreenFade *)gCurTask->vals)->level = 0xFF;
    gCurTask->func = fadeInTask;
    fadeInTask();
}

void wipeTask(void) {
    ScreenFade *data = (ScreenFade *)gCurTask->vals;
    TILE *tile = gNextPrim;
    s16 w, h;
    u32 *ot;

    data->level += 0x100;
    w = lerp12(0, gScreenWidth / 2, data->level);
    h = lerp12(0, gScreenHeight / 2, data->level);
    tile->w = w * 2;
    tile->h = h * 2;
    tile->x0 = gScreenWidth / 2 - w;
    tile->y0 = gScreenHeight / 2 - h;
    SetTile(tile);
    tile->r0 = 0;
    tile->g0 = 0;
    tile->b0 = 0;
    ot = gCurOt + 1;
    if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
        AddPrim(ot, tile++);
    }
    gNextPrim = tile;
    if (data->level > 0x1068) {
        gScoreScreenOn = 2;
    }
}

void wipeInitTask(void) {
    ((ScreenFade *)gCurTask->vals)->level = 0;
    gCurTask->func = wipeTask;
}

void resultsInitTask(void) {
    ResultsScreen *obj = (ResultsScreen *)gCurTask->vals;

    gLoadDone = 0;
    createTask(loadLevelTask, 1, 0x2C);
    gFadeCharacters = -1;
    gTaskArgs[0] = 0;
    gTaskArgs[1] = 0;
    resetSpotlight();
    obj->camHeight = 8000;
    obj->camAngle = 0;
    if (gEndReason == 2) {
        createTask(spotlightInitTask, 3, 0xE);
        gScoreScreenOn = 2;
        gCurTask->func = highScoreInitTask;
        return;
    }
    obj->knocked = 0;
    obj->timer = 50;
    if (gFloorHostages != 0) {
        obj->killPercent = 100 - (gFloorHostagesFreed * 100) / gFloorHostages;
    } else {
        obj->killPercent = 100;
    }
    obj->percent2 = 0;
    obj->unk40 = -1;
    obj->bonus = 0;
    obj->perPercent = ((s16)gLevelInfo[gLevel].progress + 1) * 100;
    obj->finalScore = gGameState.score + gGameState.pendingScore;
    obj->finalScore += (100 - obj->killPercent) * obj->perPercent;
    obj->count = 0;
    obj->tally = 1;
    obj->unk2E = 1;
    obj->percentLeft = -1;
    obj->slot = -1;
    obj->target = obj->killPercent;
    obj->state = 4;
    createResultsRows(2);
    gCurTask->func = resultsTask;
    resultsTask();
}

/* Sixteen smoke sprites that spread out from pos. */
typedef struct {
    SVECTOR pos;
    s16 dist[16];
    s16 angle[16];
    s16 speed[16];
    s16 drift[16]; /* only written */
    s16 size[16];
    s16 grow[16];
    s16 rot[16];
    s16 spin[16];
    s16 time;
    s16 pad10A;
    s16 time2; /* like time; only written */
    u8 pad10E[0xA];
    s16 vx;
    s16 pad11A;
    s16 vz;
    s16 pad11E;
} SmokePuff;

void smokePuffTask(void) {
    HalfUvFT4ClutTp *prim = gNextPrim;
    SmokePuff *obj = (SmokePuff *)gCurTask->vals;
    s32 end = gPrimLimits[gFrameIndex].end;
    HalfUvFT4ClutTp *p;
    HalfUvFT4ClutTp *q;
    PackedTex *tex;
    u32 *ot;
    s16 sxy[2];
    s32 otz;
    s32 shade;
    s16 size;
    s16 z;
    s16 a;
    s32 s;
    s32 c;
    s32 x;
    s32 y;
    s16 i;

    obj->time2 += 0x20;
    SetRotMatrix(&gViewMatrix);
    end -= 0x320;
    SetTransMatrix(&gViewMatrix);
    otz = RotTransPers(&obj->pos, (s32 *)sxy, &gGteP, &gGteFlag) >> 1;
    gOtz = otz;
    z = otz;
    if (sxy[0] >= -100 && sxy[0] <= 420) {
        obj->time += 0x20;
        if (obj->time > 0x280) {
            removeCurrentTask();
            return;
        }
        if (gOtz > 0x40 && gOtz < 0x9FF && !(gGteFlag & 0xFFFFE000)) {
            gOtz -= 0x40;
            shade = 0x80;
            if (obj->time > 0x180) {
                shade = (u32)(0x280 - obj->time) >> 1;
            }
            i = 15;
            p = prim;
            do {
                size = (obj->size[i] * gProjDist) / z;
                x = (gSinTable[obj->angle[i] & 0xFFF] * obj->dist[i] * 4) >> 16;
                y = (gSinTable[(obj->angle[i] + 0x400) & 0xFFF] * obj->dist[i] * 4) >> 16;
                x = (x * gProjDist) / gOtz;
                y = (y * gProjDist) / gOtz;
                p->x0 = x + sxy[0];
                p->y0 = y + sxy[1];
                a = obj->rot[i];
                s = (gSinTable[a & 0xFFF] * size) >> 12;
                c = (gSinTable[(a + 0x400) & 0xFFF] * size) >> 12;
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
                    tex = gTexInfo;
                    p->uvc0 = *(u32 *)&tex[TEX_SMOKE].uv0;
                    p->uvt1 = *(u32 *)&tex[TEX_SMOKE].uv5;
                    p->uv2 = tex[TEX_SMOKE].uv2;
                    *(s16 *)&p->uv3 = tex[TEX_SMOKE].uv3;
                    setcode(p, 0x2C);
                    setlen(p, 9);
                    p->r0 = shade;
                    p->g0 = shade;
                    p->b0 = shade;
                    setSemiTrans(p, 1);
                    ot = gCurOt + gOtz;
                    if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                        q = p++;
                        prim++;
                        AddPrim(ot, q);
                    }
                }
                obj->dist[i] += obj->speed[i] * 3;
                obj->size[i] += obj->grow[i] * 3;
                if (obj->speed[i] != 0 && obj->time > 0x180) {
                    obj->speed[i]--;
                }
            } while (i--);
            gNextPrim = prim;
            obj->pos.vx += obj->vx;
            obj->pos.vz += obj->vz;
        }
    }
}

void createSmokePuff(SVECTOR *pos, s16 angle, s16 speed) {
    struct Task *t;
    SmokePuff *d;
    s16 i;

    if (gGameMode == 11) {
        t = createTaskBeforePause(smokePuffTask, 3, 0x120);
    } else {
        t = createTaskAfter(gCurTask, smokePuffTask, 3, 0x120);
    }
    if (t != NULL) {
        d = (SmokePuff *)t->vals;
        d->time = 0;
        d->time2 = 0x140;
        d->vx = (gSinTable[angle & 0xFFF] * speed) >> 12;
        d->vz = (gSinTable[(u16)(angle + 0x400) & 0xFFF] * speed) >> 12;
        d->pos.vx = pos->vx;
        d->pos.vy = pos->vy;
        d->pos.vz = pos->vz;
        i = 15;
        do {
            d->dist[i] = randRange(0x10) + 0x10;
            d->angle[i] = randRange(0x1000);
            d->rot[i] = randRange(0x1000);
            d->spin[i] = randRange(0x40) - 0x20;
            d->speed[i] = randRange(4) + 6;
            d->drift[i] = randRange(0x40) - 0x20;
            d->size[i] = randRange(0x30) + 0x20;
            d->grow[i] = randRange(2) + 1;
        } while (i--);
    }
}
