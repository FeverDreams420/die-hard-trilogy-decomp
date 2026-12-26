#include "common.h"
#include "psyq/libgpu.h"
#include "psyq/libspu.h"
#include "dh3/game_types.h"
#include "dh3/game.h"
#include "dh3/engine/sound.h"
#include "dh3/engine/system.h"
#include "dh3/engine/volume.h"
#include "dh3/gfx/mesh.h"
#include "dh3/gfx/transform.h"
#include "dh3/level/level_end.h"
#include "dh3/ui/menu.h"
#include "dh3/ui/results.h"
#include "dh3/ui/text.h"

s16 randRange(s32);
extern char *getText(char *);
extern s16 drawText(s32 x, s32 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);
void removeTasksByFlags(s16 mask);
void blankDisplay(s32 mask);
void startLevel(void);
extern s16 gLives;
extern s16 gStage;
extern s32 gScore;

INCLUDE_SDATA("asm/dh3/nonmatchings/level/level_end", D_800B5A30);

INCLUDE_SDATA("asm/dh3/nonmatchings/level/level_end", D_800B5A38);

extern RECT D_800B5A30;
extern RECT D_800B5A38;
extern s32 *gMovieImage;
extern s32 gMovieImageSum;
extern s32 gScreenSum;

s32 isMovieImageIntact(void) {
    RECT rect = D_800B5A30;
    RECT unused = D_800B5A38;
    s32 ret;

    DrawSync(0);
    StoreImage(&rect, (u32 *)gMovieImage);
    DrawSync(0);
    gScreenSum = sumWords(gMovieImage, 0x28000);
    if (gScreenSum == gMovieImageSum) {
        gMovieImage = 0;
        ret = -1;
    } else {
        gMovieImage = 0;
        ret = 0;
    }
    return ret;
}

void setCdVolumeFull(void) {
    SpuCommonAttr attr;

    attr.cd.volume.left = 0x3FFF;
    attr.cd.volume.right = 0x3FFF;
    attr.mask = 0xC0;
    SpuSetCommonAttr(&attr);
}

void blankDisplay(s32);
void createFrameTask(void);

void resetForMovie(void) {
    blankDisplay(10);
    DrawSync(0);
    closeVblankEvent();
    removeTasksByFlags(1);
    createFrameTask();
    initVoices();
    setScreenWidth(0x140);
    gScreenCenterX = gScreenWidth >> 1;
    gScreenCenterY = gScreenHeight >> 1;
    applyGeomOffset();
    setCdVolumeFull();
}

void startTitleMovie(void) {
    gScoreScreenOn = 0;
    gGameMode = 2;
    gCurTask->args[0] = 0;
    playMovie(5, gLevelMem);
    createPlainTask(titleMenuInitTask, 0x48);
}

void playMovie(s16 id, u32 *buf);

void startLoseMovie(void) {
    resetForMovie();
    gScoreScreenOn = 0;
    gGameMode = 2;
    gCurTask->args[0] = 0;
    playMovie(6, gLevelMem);
}

void startWinMovie(void) {
    resetForMovie();
    gScoreScreenOn = 0;
    gGameMode = 2;
    gCurTask->args[0] = 0;
    playMovie(7, gLevelMem);
}

extern s16 gLoadingScreen;
void resultsInitTask(void);
void gameTask(void);
void resultsFrameTask(void);
void startLoadingTask(void);

void titleTask(void) {
    setScreenWidth(0x140);
    gFrameCount++;
    gPlayTime++;
    gCurTask->args[0]++;
    tickDispDelay();
    if (gGameMode == 3 || gGameMode == 5) {
        if (gMoviePlaying != 0) {
            return;
        }
        restoreVolumes();
        blankDisplay(0xF);
        muteSound();
        resetDemoTimer();
        gProjDist = 0x100;
        if (gGameMode == 3) {
            gPlayTime = 0;
        }
        if (gMovieImage != NULL && (s16)isMovieImageIntact() == 0) {
            gLoadedLevel = -1;
        }
        gMovieFramesLeft = -1;
        removeTasksByFlags(0x14);
        gLoadingTaskDone = 0;
        DrawSync(0);
        setScreenWidth(0x140);
        gScreenCenterX = gScreenWidth >> 1;
        gScreenCenterY = gScreenHeight >> 1;
        applyGeomOffset();
        gDrawSteps = gDrawStepsNormal;
        gDrawStep = 0;
        if (gLevel != gLoadedLevel) {
            gCurTask->func = startLoadingTask;
        } else {
            startLevel();
            initLevel(gLevel);
            runTask(createPlainTask(fadeInInitTask, 0x58));
            playLevelMusic();
            restoreVolumes();
            gScreenOffsetY = 0x18;
            openVblankEvent();
            gCurTask->func = gameTask;
        }
    } else if (gGameMode == 9) {
        startQuit();
    } else {
        if (gMoviePlaying != 0) {
            return;
        }
        if (gStage != 0) {
            if (gMovieImage != NULL && (s16)isMovieImageIntact() == 0) {
                gLoadedLevel = -1;
            }
            gScoreScreenOn = 2;
            gLoadingScreen = -1;
            gEndReason = 2;
            createPlainTask(resultsInitTask, 1000);
            gCurTask->func = resultsFrameTask;
        } else {
            gGameMode = 5;
        }
        gScore = 0;
        gPendingScore = 0;
        gLives = 2;
        gPlayTime = 0;
    }
}

s32 isMovieImageIntact(void);

void loseMovieTask(void) {
    setScreenWidth(0x140);
    tickDispDelay();
    drawText(0xA0, 0x78, getText(gTextGameOver), 0x800, 0x400, gColorRed, gColorDarkRed);
    updatePedals();
    if ((gMaskStart & ((volatile s32 *)gPadPressedMapped)[0]) || (gMaskCross & ((volatile s32 *)gPadPressedMapped)[0])) {
        gMovieFramesLeft = 1;
    }
    if (gMoviePlaying == 0) {
        if (gMovieImage != NULL && (s16)isMovieImageIntact() == 0) {
            gLoadedLevel = -1;
        }
        restoreVolumes();
        removeTasksByFlags(0x14);
        blankDisplay(0xA);
        gDrawStep = 0;
        resetLevel();
        gScoreScreenOn = 2;
        gEndReason = 1;
        startLevel();
    }
}

extern char D_80091B38[];

void winMovieTask(void) {
    setScreenWidth(320);
    tickDispDelay();
    drawText(160, 120, D_80091B38, 0x800, 0x400, gColorRed, gColorDarkRed);
    if (gMoviePlaying == 0) {
        if (gMovieImage != NULL && !(s16)isMovieImageIntact()) {
            gLoadedLevel = -1;
        }
        restoreVolumes();
        removeTasksByFlags(20);
        blankDisplay(10);
        gDrawStep = 0;
        resetLevel();
        gScoreScreenOn = 2;
        gEndReason = 4;
        startLevel();
    }
}

typedef struct {
    s16 unk0;
    s16 ang;
    s16 vel;
    s16 len;
    s16 dlen;
    s16 unkA;
    s16 swayAngle;
    s16 swaySpeed;
    s16 amp;
    s16 unk12;
    s16 airborne;
    SVECTOR rot;
    s16 spin;
} Unk800713F4;

typedef struct {
    u8 pad0[0x114];
    s16 steer;
    s16 pad116;
    s16 spin;
    u8 pad11A[0x32];
    s16 airTime;
    u8 pad14E[0x48];
    s16 externalView;
} Unk800713F4_Car;

extern s16 D_800B6128;
extern s16 gDiceKicks;
extern s16 gSinTable[];
extern void *D_801FAB4C;
extern u8 gPlayerModel[];
void drawModelOnScreen();
s16 randRange(s32 n);

void hangingDiceTask(void) {
    Unk800713F4 *p = (Unk800713F4 *)gCurTask->vals;
    LINE_F2 *line = gNextPrim;
    DVECTOR a;
    DVECTOR b;
    s16 w;
    s16 target;
    s16 n;
    s16 d;
    s16 e;
    s16 h;
    s16 t0;
    s16 t1;
    s16 amt;

    target = -D_800B6128 + gCurTask->args[0] + -((Unk800713F4_Car *)gPlayerCar)->steer * 3 - ((Unk800713F4_Car *)gPlayerCar)->spin * 2;
    if (((Unk800713F4_Car *)gPlayerCar)->airTime >= 9) {
        p->dlen = 0;
        p->len = stepTowards(p->len, 0x48, gFrameStep);
        p->airborne = -1;
    } else if (p->airborne != 0) {
        gDiceKicks = 2;
        p->airborne = 0;
    }
    if (((Unk800713F4_Car *)gPlayerCar)->externalView != 0 || (u8 *)gNextPrim - gPrimStart > 0xD73FU) {
        return;
    }
    p->swayAngle += p->swaySpeed;
    n = gFrameStep;
    while (n--) {
        p->ang += p->vel;
        e = (s16)(p->ang - target) << 20 >> 20;
        if (e > 0 && p->vel > -0x40) {
            p->vel -= gCurTask->args[1];
        }
        if (e < 0 && p->vel < 0x40) {
            p->vel += gCurTask->args[1];
        }
        p->ang = stepTowards(p->ang, target, 20);
    }
    if (gDiceKicks != 0) {
        if (p->dlen == 0) {
            p->dlen = randRange(10) + 8;
        }
        p->unkA = randRange(20) + 50;
        p->spin = randRange(0x100) - 0x80;
        d = randRange(0x80);
        n = p->vel - 0x40;
        p->vel = d + n;
        gDiceKicks--;
    }
    h = 0x48 - p->len;
    w = lerp12(0x18, 0, (h << 12) / 0x48);
    p->len += p->dlen;
    if (p->len <= 0) {
        p->len = 0;
        p->amp = -p->amp;
        p->dlen = abs(p->dlen / 2);
        if (p->dlen < 4) {
            p->dlen = 0;
        }
    } else if (((Unk800713F4_Car *)gPlayerCar)->airTime < 8) {
        p->dlen -= gFrameStep * 2;
    }
    a.vx = 160;
    a.vy = -8;
    b.vx = (gSinTable[p->ang & 0xFFF] * h >> 12) + 160;
    b.vy = (gSinTable[(p->ang + 0x400) & 0xFFF] * h >> 12) - 8;
    n = 9;
    if (gLoadedLevel == 12) {
        n = 12;
    }
    while (n--) {
        amt = w * p->amp;
        t0 = (n << 11) / 12;
        t1 = ((n + 1) << 11) / 12;
        line->x0 = lerp12(a.vx, b.vx, t0 * 2) + (gSinTable[t0 & 0xFFF] * amt >> 12);
        line->y0 = lerp12(a.vy, b.vy, t0 * 2);
        line->x1 = lerp12(a.vx, b.vx, t1 * 2) + (gSinTable[t1 & 0xFFF] * amt >> 12);
        line->y1 = lerp12(a.vy, b.vy, t1 * 2);
        SetLineF2(line);
        line->r0 = 200;
        line->g0 = 120;
        line->b0 = 40;
        AddPrim(gCurOt + 0x20, line++);
    }
    p->rot.vy += p->spin;
    p->rot.vz = -p->ang;
    gNextPrim = line;
    if (p->rot.vy > 0x400) {
        p->spin--;
    }
    if (p->rot.vy < -0x400) {
        p->spin++;
    }
    if (gLoadedLevel == 12) {
        drawModelOnScreen(D_801FAB4C, &b, &p->rot, 0x1770, p->unk12);
    } else {
        drawModelOnScreen(gPlayerModel, &b, &p->rot, 0x600, p->unk12);
    }
}

typedef struct {
    s16 unk0;
    s16 ang;
    s16 vel;
    s16 len;
    s16 dlen;
    s16 unkA;
    s16 swayAngle;
    s16 swaySpeed;
    s16 amp;
    s16 unk12;
    s16 airborne;
    s16 rotX;
    s16 rotY;
    s16 rotZ;
    s16 unk1C;
    s16 spin;
} Unk80071A98;

void hangingDiceTask(void);

void hangingDiceInitTask(void) {
    Unk80071A98 *p = (Unk80071A98 *)gCurTask->vals;

    p->amp = 1;
    p->swayAngle = randRange(0x1000);
    p->swaySpeed = randRange(20) - 10;
    p->unkA = randRange(40);
    p->rotY = randRange(0x1000) - 0x800;
    p->rotX = 0;
    p->rotZ = 0;
    p->spin = randRange(0x100) - 0x80;
    p->unk12 = gCurTask->args[2];
    p->ang = 0;
    p->vel = randRange(0x20);
    p->len = 0;
    p->dlen = 0;
    gCurTask->func = hangingDiceTask;
}
