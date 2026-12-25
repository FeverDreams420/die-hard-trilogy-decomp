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
#include "dh1/ui/text.h"
#include "dh1/ui/title.h"

extern char gGameOverText[];
extern char gWellDoneText[];
extern void (*gTransitionFuncs[])(void);
extern RECT gTransitionUnusedRect;
extern RECT gOffscreenRect;
void transitionTask(void);
void loseGame(void);
void endMessageTask();

INCLUDE_DATA("asm/dh1/nonmatchings/level/level_flow", gTransitionFuncs);

INCLUDE_SDATA("asm/dh1/nonmatchings/level/level_flow", gTransitionUnusedRect);

INCLUDE_SDATA("asm/dh1/nonmatchings/level/level_flow", gOffscreenRect);

/* Fades to white, runs gTransitionFuncs[next], then fades back. */
typedef struct {
    s16 state;
    s16 alpha;
    s16 next;
    u8 pad6[2];
    RECT rect;
    s16 timer;
} ScreenTransition;

void startTransition(s32 next) {
    struct Task *task;
    ScreenTransition *d;

    task = createTask(transitionTask, 4, 0x12);
    if (task != NULL) {
        d = (ScreenTransition *)task->vals;
        gTransitionActive = -1;
        d->state = 0;
        d->alpha = 0;
        d->next = next;
        d->rect.x = 0x280;
        d->rect.y = 0;
        d->rect.w = 0x140;
        d->rect.h = 0x100;
    }
}

void transitionTask(void) {
    ScreenTransition *d = (ScreenTransition *)gCurTask->vals;
    RECT unused = gTransitionUnusedRect;
    POLY_F4 *p;

    switch (d->state) {
    case 0:
        d->alpha += 16;
        if (d->alpha == 0x100) {
            d->alpha = 0xFF;
        }
        if (d->alpha > 0x100) {
            gRadarOn = 0;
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
        if (gRestoreScreen != 0) {
            DrawSync(0);
            StoreImage(&d->rect, (u32 *)gLooks);
            DrawSync(0);
            gRestoreScreen = 0;
            gLoadPtr = gMovieSavedLoadPtr;
        }
        if (gReuseLevel != 0) {
            resetLevel();
            gReuseLevel = 0;
        }
        gTransitionFuncs[d->next]();
        d->state++;
        muteAllVoices();
        stopAllVoices();
        break;
    case 2:
        d->alpha -= 16;
        if (d->alpha < 0) {
            d->alpha = 0;
            gTransitionActive = 0;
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
    p->y2 = gScreenHeight;
    p->x3 = 320;
    p->y3 = gScreenHeight;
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

void enterLevel(void) {
    RECT rect = gOffscreenRect;

    gLoadProgress = 0;
    removeTasksByFlags(0xF);
    SetDispMask(0);
    DrawSync(0);
    VSync(0);
    ClearOTagR(gOt0, 0xA00);
    ClearOTagR(gOt1, 0xA00);
    ClearImage(&rect, 0, 0, 0);
    DrawSync(0);
    VSync(0);
    SetDispMask(1);
    flipFrame();
    if (gGameState.status.lives < 0) {
        gNewGame = -1;
    }
    initLevel();
    gGameMode = 11;
    playLevelMusic();
    gLoadProgress = 0;
    *(s32 *)((struct Task *)gMainTask)->vals = 0;
}

void leaveLevel(void) {
    s16 r;
    struct Task *task;

    removeTasksByFlags(0xF);
    closeVblankEvent();
    gBonusLevel = 0;
    switch (gLevel) {
    case 3:
    case 8:
    case 13:
    case 18:
    case 22:
        if (gHostagesFreed == 0) {
            gBonusPlayed = 0;
            gLevel++;
            r = 0;
        } else {
            gBonusLevel = -1;
            gBonusPlayed = -1;
            r = 0;
        }
        break;
    case 4:
    case 9:
    case 14:
    case 19:
    case 23:
        r = -(gBonusPlayed != 0);
        break;
    default:
        r = 0;
        break;
    }
    if (gGameState.status.lives >= 0) {
        if (gFloorFailed == 0) {
            gEndReason = 0;
        } else {
            gEndReason = 4;
        }
    } else {
        gEndReason = 1;
    }
    if (gEndReason != 1) {
        if (r == 0) {
            createFloorIntro();
            gGameMode = 1;
            gLoadDone = 0;
            createTask(loadLevelTask, 1, 0x2C);
        } else {
            task = createTask(resultsInitTask, 1, 0x324);
            if (task != NULL) {
                gGameMode = 6;
                ((ResultsScreen *)task->vals)->camAngle = 0;
            }
        }
    } else {
        loseGame();
    }
}

INCLUDE_RODATA("asm/dh1/nonmatchings/level/level_flow", gGameOverText);

INCLUDE_RODATA("asm/dh1/nonmatchings/level/level_flow", gWellDoneText);

typedef struct {
    s16 timer;
    s16 gameOver;
} EndMessage;

void winGame(void) {
    EndMessage *data;

    removeTasksByFlags(3);
    data = createTask(endMessageTask, 1, 4)->vals;
    gGameMode = 7;
    updatePlayerSave();
    gPlayerSavePercent = 100;
    storePlayerSave();
    data->timer = 16;
    data->gameOver = 0;
    playMovie(1, -1);
}

void loseGame(void) {
    struct Task *task;
    EndMessage *data;

    task = createTask(endMessageTask, 1, 4);
    gGameMode = 8;
    data = task->vals;
    data->timer = 0x10;
    data->gameOver = 1;
    playMovie(2, -1);
}

void endMessageTask(void) {
    EndMessage *d = (EndMessage *)gCurTask->vals;

    if (d->gameOver != 0) {
        drawText(160, gScreenHeight >> 1, gGameOverText, 0x800, 0x400, gColorRed, gColorDarkRed);
    } else {
        drawText(160, gScreenHeight >> 1, gWellDoneText, 0x800, 0x400, gColorRed, gColorDarkRed);
    }
    if (d->timer != 0) {
        d->timer--;
    } else if (gMovieDone != 0 || (d->gameOver != 0 && ((gPadMapped[0] & 0x40) || (gPadMapped[0] & 0x800)))) {
        gMovieFramesLeft = 15;
        startTransition(10);
        d->timer = -1;
    }
}

void showResults(void) {
    RECT rect = gOffscreenRect;
    struct Task *task;

    removeTasksByFlags(3);
    task = createTask(resultsInitTask, 1, 0x324);
    if (task != NULL) {
        gGameMode = 6;
        ((ResultsScreen *)task->vals)->camAngle = 0;
        ClearImage(&rect, 0, 0, 0);
        DrawSync(0);
        renderDigits();
    }
}

void showHighScores(void) {
    removeTasksByFlags(0xF);
    createTask(highScoreInitTask, 1, 0x16);
    createTask(spotlightInitTask, 3, 0xE);
    gScoreScreenOn = 2;
    gGameMode = 6;
}
