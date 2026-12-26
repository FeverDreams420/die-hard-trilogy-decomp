#include "common.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "task.h"
#include "dh2/dh2.h"
#include "dh2/movie.h"
#include "dh2/texture.h"
#include "dh2/unk_80063ACC.h"
#include "dh2/game_types.h"
#include "dh2/game.h"
#include "dh2/engine/cd_audio.h"
#include "dh2/engine/sound.h"
#include "dh2/engine/system.h"
#include "dh2/gfx/anim.h"
#include "dh2/gfx/transform.h"
#include "dh2/level/level_setup.h"
#include "dh2/ui/high_score.h"
#include "dh2/ui/results.h"
#include "dh2/ui/text.h"

extern char gTextTerroristsKilled[];
extern char gTextInnocentsSaved[];
extern char gTextMcClaneHealth[];
extern Color4 D_800B66DC;
extern Color4 D_800B66E0;
extern Color4 D_800B66E4;
extern Color4 D_800B66E8;
extern char gMultiplierText[];
extern Color4 D_800B66F4;
extern Color4 D_800B66F8;
extern Color4 D_800B6704;
extern Color4 D_800B6708;

void wipeInitTask(void);
extern Unk8003BA6C_Task *createTask(void (*fn)(), s16 flags, s16 size);

extern void MoveImage(RECT *rect, s32 x, s32 y);

void moveResultsTextures(void) {
    RECT r0 = {0x280, 0x100, 0x80, 0x100};
    RECT r1 = {0x300, 0x100, 0x100, 0x100};
    s16 i;
    s32 x;

    DrawSync(0);
    MoveImage(&r0, 0x280, 0);
    DrawSync(0);
    MoveImage(&r1, 0x300, 0);
    DrawSync(0);
    i = 0x2FF;
    do {
        x = ((i + 0x40) & 0x40) + 0x280;
        gTexInfo[i].tpage0 = GetTPage(0, 0, x, 0);
        gTexInfo[i].tpage1 = GetTPage(0, 1, x, 0);
        gTexInfo[i].tpage2 = GetTPage(0, 2, x, 0);
        gTexInfo[i].clut = GetClut(gTexInfo[i].cx * 16, gTexInfo[i].cy);
    } while (i--);
}

extern SVECTOR D_800B66C4;
extern SVECTOR D_800B66CC;

void resultsRowTask(void) {
    Unk800628E4 *obj = (Unk800628E4 *)gCurTask->vals;
    SVECTOR offset = D_800B66C4;
    SVECTOR zero = D_800B66CC;
    SVECTOR pos;
    s16 alive;
    s16 i;
    s16 fade;
    s16 t;

    fade = 0;
    t = 0;
    alive = 0;
    i = 4;
    while (i--) {
        if (obj->state[i] != 5) {
            alive = -1;
            switch (obj->state[i]) {
            case 0:
                t = obj->walk[i] += 100;
                fade = lerp12(0, 0xFE5, (s16)t);
                if (obj->walk[i] > 0x1000) {
                    obj->state[i] = 2;
                    if (obj->kind[i] == 0x16) {
                        setAnim(&obj->anim[i].anim, 0x39, 0, 0x52, 8);
                    } else if (obj->kind[i] == 0x15) {
                        setAnim(&obj->anim[i].anim, 0x22, 0, 0x52, 8);
                    } else if (obj->kind[i] == 0x17) {
                        setAnim(&obj->anim[i].anim, 0x38, 0, 0x52, 8);
                    }
                }
                break;
            case 2:
                t = 0x1000;
                fade = 0x1000;
                break;
            case 3:
                t = 0x1000;
                if (obj->vel[i].vy != 0) {
                    obj->rot[i].vx += 0;
                    obj->rot[i].vy += 90;
                    obj->rot[i].vz += 70;
                    obj->pos[i].vx += obj->vel[i].vx;
                    obj->pos[i].vy += obj->vel[i].vy;
                    obj->pos[i].vz += obj->vel[i].vz;
                }
                fade = 0x1000;
                break;
            case 4:
                t = obj->walk[i] += 100;
                lerp12(0x1000, 0, (s16)t * 2 - 0x2000);
                fade = 0;
                obj->state[i] = 5;
                break;
            }
            lerpVec3(&obj->out[i].vx, &obj->pos[i].vx, t, &pos.vx);
            drawCharacter(&pos, &obj->rot[i], fade, 0, &obj->anim[i].anim);
            advanceAnim(&obj->anim[i].anim);
        }
    }
    if (alive == 0) {
        removeCurrentTask();
    }
}

INCLUDE_SDATA("asm/dh2/nonmatchings/ui/results", D_800B66C4);

INCLUDE_SDATA("asm/dh2/nonmatchings/ui/results", D_800B66CC);

INCLUDE_SDATA("asm/dh2/nonmatchings/ui/results", D_800B66D4);

INCLUDE_SDATA("asm/dh2/nonmatchings/ui/results", D_800B66DC);

INCLUDE_SDATA("asm/dh2/nonmatchings/ui/results", D_800B66E0);

INCLUDE_SDATA("asm/dh2/nonmatchings/ui/results", D_800B66E4);

INCLUDE_SDATA("asm/dh2/nonmatchings/ui/results", D_800B66E8);

INCLUDE_SDATA("asm/dh2/nonmatchings/ui/results", gMultiplierText);

extern SVECTOR D_800B66D4;

void initResultsMan(Unk800628E4 *obj, s16 idx, s16 arg2) {
    SVECTOR v = D_800B66D4;

    obj->pos[idx].vx = idx * 500 - 750;
    obj->pos[idx].vy = 0;
    obj->pos[idx].vz = obj->z;
    obj->rot[idx].vx = 0;
    obj->rot[idx].vy = randRange(0x1000);
    obj->rot[idx].vz = 0;
    obj->state[idx] = 0;
    obj->walk[idx] = randRange(0x800);
    obj->knockPhase[idx] = 0;
    transformPoint(&obj->rot[idx], &v, &obj->pos[idx], &obj->out[idx]);
    initAnim(&obj->anim[idx]);
    setAnimLook(&obj->anim[idx], arg2);
    setAnim(&obj->anim[idx], 14, randomAnimTime(14), 0xA4, 8);
    obj->kind[idx] = arg2;
}

extern void resultsRowTask();

Unk800628E4 *createResultsRow(s16 a, s16 b) {
    struct Task *task;
    Unk800628E4 *obj;
    s16 i;
    s16 n;

    task = (struct Task *)createTask(resultsRowTask, 9, 0x200);
    i = 3;
    if (task != NULL) {
        obj = (Unk800628E4 *)task->vals;
        obj->z = a;
        while (1) {
            initResultsMan(obj, i, b);
            n = i--;
            if (n == 0) break;
        }
        obj->unk1EE = 0;
        obj->unk1EC = 0;
        return obj;
    }
    return NULL;
}

void dismissResultsRows(void) {
    Unk80063ACC *d = (Unk80063ACC *)gCurTask->vals;
    s16 i, j;

    i = 3;
    do {
        Unk800628E4 *o = d->rows[i];
        j = 3;
        do {
            o->state[j] = 5;
        } while (j--);
    } while (i--);
}

void createResultsRows(s32 b) {
    Unk80063ACC *d = (Unk80063ACC *)gCurTask->vals;
    s16 i = 3;

    do {
        d->rows[i] = createResultsRow((s16)(i * 500 - 750), (s16)b);
    } while (i--);
}

typedef struct {
    s16 camAngle;
    s16 camHeight;
} Unk80062BD0;

void resultsEndTask(void) {
    Unk80062BD0 *p = (Unk80062BD0 *)gCurTask->vals;

    setOrbitCamera(p->camAngle, p->camHeight);
    p->camAngle += 8;
    p->camHeight += 0x40;
    drawSpotlitFloor();
    scoreTask();
    if (gLoadState == 6) {
        if (gEndReason == 1 || gEndReason == 4) {
            removeTasksByFlags(8);
            if (gCurTask->func == gDeadTaskFunc) {
                TRAP();
            } else {
                gCurTask->func = nameEntryInitTask;
            }
        } else {
            gScoreScreenOn = 0;
            setScreenWidth(0x200);
            gScreenCenterX = gScreenWidth >> 1;
            gScreenCenterY = gScreenHeight >> 1;
            resetGeomOffset();
            removeTasksByFlags(8);
            blankDisplay(0x14);
            removeCurrentTask();
        }
    }
}

void func_80062D04(void) {
}

void drawMultiplier(Unk80063ACC *p) {
    Color4 top1 = D_800B66DC;
    Color4 bottom1 = D_800B66E0;
    Color4 top2 = D_800B66E4;
    Color4 bottom2 = D_800B66E8;
    s32 w;
    s32 h;

    gMultiplierText[1] = p->perPercent / 100 + '0';
    if (p->multiplierZoom < 0x100) {
        p->multiplierZoom += gFrameStep * 20;
        if (p->multiplierZoom >= 0x100) {
            top1.c[0] = 0xFF;
            top1.c[1] = 0xFF;
            top1.c[2] = 0xFF;
            bottom1.c[0] = 0xFF;
            bottom1.c[1] = 0xFF;
            bottom1.c[2] = 0xFF;
            p->multiplierZoom = 0x100;
            drawText(0xA0, 0x4C, gMultiplierText, 0x1000, 600, top1.c, bottom1.c);
        }
    } else {
        p->multiplierZoom = 0x100;
        drawText(0xA0, 0x4C, gMultiplierText, 0x1000, 600, top2.c, bottom2.c);
    }
    w = 0x80000 / p->multiplierZoom;
    h = 0x38400 / p->multiplierZoom;
    switch (p->tally) {
    case 0:
        drawText(0xA0, 0x34, getText(gTextTerroristsKilled), (s16)w, (s16)h, top1.c, bottom1.c);
        p->percentLeft = p->count;
        break;
    case 1:
        drawText(0xA0, 0x34, getText(gTextInnocentsSaved), (s16)w, (s16)h, top1.c, bottom1.c);
        p->percentLeft = 100 - p->count;
        break;
    case 2:
        drawText(0xA0, 0x34, getText(gTextMcClaneHealth), (s16)w, (s16)h, top1.c, bottom1.c);
        p->percentLeft = 100 - p->count;
        break;
    }
}

INCLUDE_SDATA("asm/dh2/nonmatchings/ui/results", D_800B66F4);

INCLUDE_SDATA("asm/dh2/nonmatchings/ui/results", D_800B66F8);

void drawMultiplierLeaving(Unk80063ACC *p) {
    Color4 top1 = D_800B66DC;
    Color4 bottom1 = D_800B66E0;
    Color4 top2 = D_800B66E4;
    Color4 bottom2 = D_800B66E8;
    s16 n;
    s32 w;
    s32 h;
    u8 *t1 = top1.c;
    u8 *b1 = bottom1.c;

    if (p->multiplierZoom > 0x300) {
        return;
    }
    n = p->multiplierZoom + gFrameStep * 32;
    w = 0x80000 / n;
    h = 0x38400 / n;
    p->multiplierZoom = n;
    switch (p->prevTally) {
    case 0:
        drawText(0xA0, 0x34, getText(gTextTerroristsKilled), (s16)w, (s16)h, t1, b1);
        break;
    case 1:
        drawText(0xA0, 0x34, getText(gTextInnocentsSaved), (s16)w, (s16)h, t1, b1);
        break;
    case 2:
        drawText(0xA0, 0x34, getText(gTextMcClaneHealth), (s16)w, (s16)h, t1, b1);
        break;
    }
}

typedef struct {
    u8 pad0[0x14];
    u8 unk14;
    u8 pad15[0x17];
} Unk800631EC_Anim;

extern u8 gFallAnims[];
extern s16 gLastDeathSound;
extern s16 gFallAnim;

typedef struct {
    SVECTOR pos[4];
    u8 pad20[0x10];
    SVECTOR vel[4];
    u8 pad50[0x70];
    Unk800631EC_Anim anim[4];
    u8 pad170[0x64];
    s16 state[4];
    u8 pad1DC[4];
    s16 knockPhase[4];
} Unk800631EC_Part;

typedef struct {
    u8 pad0[4];
    Unk800631EC_Part *part[4];
    u8 pad14[8];
    s16 knocked;
    s16 knockDelay;
    s16 pad20;
    s16 count;
    u8 pad24[0x10];
    s16 slot;
    u8 pad36[0xA];
    s16 noneKnocked;
    s16 pad42;
    s16 target;
} Unk800631EC;

void createSmokePuff(SVECTOR *pos);

void knockDownMan(Unk800631EC *o) {
    Unk800631EC_Part *q;
    s16 k;
    s16 i;

    if (o->knockDelay >= 0) {
        return;
    }
    if (o->count == o->target) {
        return;
    }
    o->knockDelay = 1;
    k = (o->count * 16) / 100;
    o->knocked = k;
    i = k / 4;
    if (i < 0) {
        i = 0;
    }
    if (i >= 4) {
        i = 3;
    }
    q = o->part[i];
    i = k % 4;
    if (o->slot != i) {
        switch ((s16)randRange(3)) {
        case 0:
            playSoundPanned(0x3E, 0x17D0, (s16)randRange(0xFFF));
        case 1:
            playSoundPanned(0x3F, 0x17D0, (s16)randRange(0xFFF));
        case 2:
            playSoundPanned(0x40, 0x17D0, (s16)randRange(0xFFF));
        }
        gLastDeathSound = (gLastDeathSound + (s16)randRange(2) + 1) % 7;
        playSoundPanned(gLastDeathSound + 0x43, 0x17D0, (s16)randRange(0xFFF));
    }
    o->slot = i;
    q->state[i] = 3;
    q->knockPhase[i] = 0;
    q->vel[i].vx = randRange(0x20) - 0x10;
    q->vel[i].vz = randRange(0x20) - 0x10;
    q->vel[i].vy = 0;
    setAnim(&q->anim[i], gFallAnims[gFallAnim & 7], 0, 0xA4, 4);
    q->anim[i].unk14 = 1;
    gFallAnim++;
    createSmokePuff(&q->pos[i]);
    o->noneKnocked = 0;
    o->count++;
}

typedef struct {
    u8 c[3];
} Color3;

extern Color3 D_800B66FC;
extern char D_800B6700[];

void drawPercent(Unk80063ACC *p) {
    Color4 top = D_800B66F4;
    Color4 bottom = D_800B66F8;
    Color3 unused = D_800B66FC;
    s32 w;
    s32 h;

    if (p->percentZoom < 0x100) {
        p->percentZoom += gFrameStep * 32;
        if (p->percentZoom >= 0x100) {
            playSoundStereo(0x27);
            top.c[0] = 0xFF;
            top.c[1] = 0xFF;
            top.c[2] = 0xFF;
            bottom.c[0] = 0xFF;
            bottom.c[1] = 0xFF;
            bottom.c[2] = 0xFF;
        }
    } else {
        p->multiplierZoom = 0x100;
    }
    w = 0x200000 / p->percentZoom;
    h = 0xAF000 / p->percentZoom;
    drawNumber(0xA0, 0x7F, p->percentLeft, w, h, top.c, bottom.c);
    if (p->percentLeft == 100) {
        drawText(0x118, 0x7F, D_800B6700, w / 3, h / 2, top.c, bottom.c);
    } else {
        drawText(0x104, 0x7F, D_800B6700, w / 3, h / 2, top.c, bottom.c);
    }
}

INCLUDE_SDATA("asm/dh2/nonmatchings/ui/results", D_800B66FC);

INCLUDE_SDATA("asm/dh2/nonmatchings/ui/results", D_800B6700);

INCLUDE_SDATA("asm/dh2/nonmatchings/ui/results", D_800B6704);

INCLUDE_SDATA("asm/dh2/nonmatchings/ui/results", D_800B6708);

INCLUDE_SDATA("asm/dh2/nonmatchings/ui/results", D_800B670C);

INCLUDE_SDATA("asm/dh2/nonmatchings/ui/results", D_800B6710);

INCLUDE_SDATA("asm/dh2/nonmatchings/ui/results", D_800B6714);

void drawPercentLeaving(Unk80063ACC *p) {
    Color4 top = D_800B66F4;
    Color4 bottom = D_800B66F8;

    if (p->percentZoom >= 0x30) {
        p->percentZoom -= gFrameStep * 32;
        if (p->percentZoom >= 0x30) {
            drawNumber(160, 127, p->percentLeft, 0x300000 / p->percentZoom, 0xAF000 / p->percentZoom, top.c, bottom.c);
        }
    }
}

extern char gTextBonus[];

void drawBonus(Unk80063ACC *p) {
    Color4 top1 = D_800B6704;
    Color4 bottom1 = D_800B6708;
    Color4 top2 = D_800B66E4;
    Color4 bottom2 = D_800B66E8;

    drawText(80, 190, getText(gTextBonus), 0xC00, 1280, top1.c, bottom1.c);
    drawNumber(240, 188, p->bonus, 0xC00, 1280, top2.c, bottom2.c);
}

void countBonus(Unk80063ACC *arg0) {
    if (arg0->bonus != 0) {
        if (arg0->bonus < arg0->bonusStep) {
            addScore(arg0->bonus);
            arg0->bonus = 0;
        } else {
            addScore(arg0->bonusStep);
            arg0->bonus -= arg0->bonusStep;
        }
    }
}

void setBonus(Unk80063ACC *obj) {
    obj->bonus = obj->percentLeft * obj->perPercent;
    obj->bonusStep = obj->bonus >> 5;
    if (obj->bonusStep == 0) {
        obj->bonusStep = 1;
    }
}

extern char gTextSkipHelp[];

void drawSkipHelp(void) {
    if (gFrameCount & 8) {
        if (gScreenWidth == 0x200) {
            drawText(256, 210, getText(gTextSkipHelp), 0x400, 300, gColorRed, gColorWhite);
        } else {
            drawText(160, 210, getText(gTextSkipHelp), 0x200, 300, gColorRed, gColorWhite);
        }
    }
}

extern Color4 D_800B670C;
extern Color4 D_800B6710;
extern Color4 D_800B6714;
extern char gTextGameCompletion[];
extern char gTextLevelCompletion[];
extern char gTextBonuses[];

void resultsTask(void) {
    Unk80063ACC *p = (Unk80063ACC *)gCurTask->vals;
    Color4 c0 = D_800B670C;
    Color4 c1 = D_800B6710;
    Color4 c2 = D_800B6714;
    Color4 c3 = D_800B66E0;
    Color4 c4 = D_800B66F4;
    Color4 c5 = D_800B66F8;
    s16 s;

    gFrameStep = 1;
    setOrbitCamera(p->camAngle, p->camHeight);
    p->camAngle += 8;
    drawSpotlitFloor();
    scoreTask();
    if (gLoadState == 6) {
        drawSkipHelp();
        if ((s16)isFirePressed()) {
            gPendingScore = 0;
            gScore = p->finalScore;
            dismissResultsRows();
            if (gCurTask->func == gDeadTaskFunc) {
                TRAP();
            } else {
                gCurTask->func = resultsEndTask;
            }
        }
    }
    switch (p->state) {
    case 4:
        p->multiplierZoom = 0x10;
        if (gEndReason == 4) {
            s = gSinTable[((p->timer << 4) + 0x400) & 0xFFF];
            s = abs(s);
            c4.c[0] = lerp12(200, c4.c[0], s);
            c4.c[1] = lerp12(0, c4.c[1], s);
            c4.c[2] = lerp12(0, c4.c[2], s);
            s = gSinTable[((p->timer << 4) + 0x800) & 0xFFF];
            s = abs(s);
            c5.c[0] = lerp12(200, c5.c[0], s);
            c5.c[1] = lerp12(0, c5.c[1], s);
            c5.c[2] = lerp12(0, c5.c[2], s);
            drawText(0xA0, 0x44, getText(gTextGameCompletion), 0x600, 1000, c3.c, c2.c);
            drawText(0xA0, 0x78, getText(gTextBonuses), 0x1400, 0x960, c4.c, c5.c);
        } else if (gEndReason == 0) {
            s = gSinTable[((p->timer << 4) + 0x400) & 0xFFF];
            s = abs(s);
            c4.c[0] = lerp12(200, c4.c[0], s);
            c4.c[1] = lerp12(0, c4.c[1], s);
            c4.c[2] = lerp12(0, c4.c[2], s);
            s = gSinTable[((p->timer << 4) + 0x800) & 0xFFF];
            s = abs(s);
            c5.c[0] = lerp12(200, c5.c[0], s);
            c5.c[1] = lerp12(0, c5.c[1], s);
            c5.c[2] = lerp12(0, c5.c[2], s);
            drawText(0xA0, 0x44, getText(gTextLevelCompletion), 0x600, 1000, c3.c, c2.c);
            drawText(0xA0, 0x78, getText(gTextBonuses), 0x1400, 0x960, c4.c, c5.c);
        } else {
            drawText(0xA0, 0x78, getText(gTextGameOver), 0x800, 0x7D0, c0.c, c1.c);
        }
        p->camHeight = stepTowards(p->camHeight, 0x400, 0x40);
        if (p->timer-- < 0 && gSoundsLoaded != 0) {
            p->knockDelay = 1;
            p->state = 0;
            p->timer = 10;
            p->multiplierZoom = 0x10;
            playRocketSound();
        }
        break;
    case 0:
        drawMultiplier(p);
        p->camHeight = stepTowards(p->camHeight, 0x400, 0x40);
        if (p->timer-- < 0) {
            p->state = 5;
            p->timer = 14;
            p->percentZoom = 0x30;
        }
        break;
    case 5:
        drawMultiplier(p);
        drawPercent(p);
        p->camHeight = stepTowards(p->camHeight, 0x400, 0x40);
        if (p->timer-- < 0) {
            p->knockDelay = 1;
            p->state = 1;
        }
        break;
    case 1:
        p->knockDelay--;
        p->camHeight = stepTowards(p->camHeight, 0x400, 0x40);
        knockDownMan(p);
        drawMultiplier(p);
        drawPercent(p);
        setBonus(p);
        drawBonus(p);
        if (p->count == p->target) {
            p->state = 2;
            p->timer = 10;
        }
        break;
    case 2:
        drawMultiplier(p);
        drawPercent(p);
        drawBonus(p);
        p->camHeight = stepTowards(p->camHeight, 0x400, 0x40);
        if (p->timer-- < 0) {
            dismissResultsRows();
            p->knockDelay = 1;
            p->state = 3;
            p->timer = 10;
            p->count = 0;
            p->fullBonus = p->bonus;
            p->prevTally = p->tally;
            switch (p->tally) {
            case 0:
                createResultsRows(0x15);
                p->tally = 1;
                p->target = p->innocentPercent;
                break;
            case 1:
                createResultsRows(0x17);
                p->tally = 2;
                p->target = p->healthPercent;
                break;
            case 2:
                p->tally = 3;
                break;
            }
        }
        break;
    case 3:
        drawMultiplierLeaving(p);
        drawPercentLeaving(p);
        if (p->tally == 3) {
            p->camHeight = stepTowards(p->camHeight, 5000, 0x40);
        }
        if (p->bonus != 0 && p->fullBonus != 0) {
            playSoundPanned(0x25, 0x1000, (u32)(p->bonus * 0xFFF) / p->fullBonus);
            countBonus(p);
            drawBonus(p);
            return;
        }
        if (p->timer-- < 0) {
            if (p->tally != 3) {
                playRocketSound();
                p->state = 0;
                p->timer = 10;
                p->multiplierZoom = 0x10;
                return;
            }
            if (gCurTask->func == gDeadTaskFunc) {
                TRAP();
            } else {
                gCurTask->func = resultsEndTask;
            }
        }
        break;
    }
}

void drawWhiteFade(u8 shade) {
    u8 *p = gNextPrim;
    TILE *t = (TILE *)p;

    t->x0 = 0;
    t->y0 = 0;
    t->w = 511;
    t->h = 255;
    if (p - gPrimStart <= 0xD7FB) {
        SetTile(t);
        t->r0 = shade;
        t->g0 = shade;
        t->b0 = shade;
        SetSemiTrans(t, 1);
        p += sizeof(TILE);
        AddPrim(gCurOt + 1, t);
        SetDrawMode(p, 1, 1, GetTPage(0, 2, 0, 0), NULL);
        AddPrim(gCurOt + 1, p);
        gNextPrim = p + 12;
    }
}

typedef struct {
    u8 pad0[0x32];
    s16 level;
} Unk80060168;

extern void drawWhiteFade(u8 shade);

void fadeInTask(void) {
    Unk80060168 *obj = (Unk80060168 *)gCurTask->vals;

    drawWhiteFade(obj->level);
    obj->level -= 0x20;
    if (obj->level < 0) {
        removeCurrentTask();
    }
}

void fadeInTask(void);

typedef struct {
    u8 pad0[0x32];
    s16 level;
} Unk800643F0;

void fadeInInitTask(void) {
    struct Task *t = gCurTask;

    ((Unk800643F0 *)t->vals)->level = 0xFF;
    if (t->func == gDeadTaskFunc) {
        TRAP();
    } else {
        t->func = fadeInTask;
    }
    fadeInTask();
}

typedef struct {
    u8 pad0[0x32];
    s16 level;
} Unk80064454;

void wipeTask(void) {
    Unk80064454 *data = (Unk80064454 *)gCurTask->vals;
    TILE *tile = gNextPrim;
    s16 w, h;

    if ((u8 *)tile - gPrimStart > 0xD7EF) {
        return;
    }
    data->level = stepTowards(data->level, 0x1068, 0x100);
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
    AddPrim(gCurOt, tile);
    gNextPrim = tile + 1;
    if (data->level == 0x1068) {
        gScoreScreenOn = 2;
        stopCdAudio();
    }
}

void wipeTask(void);

typedef struct {
    u8 pad0[0x32];
    s16 level;
} Unk800645A8;

void wipeInitTask(void) {
    struct Task *t = gCurTask;

    ((Unk800645A8 *)t->vals)->level = 0;
    if (t->func == gDeadTaskFunc) {
        TRAP();
    } else {
        t->func = wipeTask;
    }
}

extern s32 D_800973AC[];
extern s32 D_800973CC[];
extern u8 D_800934BC[];
extern void closeVblankEvent(void);
extern s16 gCurLevel;
extern volatile s16 gDrawStep;
void resultsTask(void);
void highScoreInitTask(void);
void spotlightInitTask(void);
void resetSpotlight(void);
void initPrimBuffers(void);

void resultsInitTask(void) {
    Unk80063ACC *d = (Unk80063ACC *)gCurTask->vals;

    gDebugStep = 0;
    closeVblankEvent();
    gDebugStep = 1;
    gProjDist = 0x100;
    setScreenWidth(0x140);
    gScreenCenterX = gScreenWidth >> 1;
    gScreenCenterY = gScreenHeight >> 1;
    resetGeomOffset();
    gDebugStep = 2;
    blankDisplay(3);
    removeTasksByFlags(1);
    initPrimBuffers();
    gDebugStep = 3;
    initVoices();
    gDebugStep = 4;
    gDrawStep = 0;
    gDrawSteps = D_800934BC;
    DrawSync(0);
    VSync(0);
    resetSpotlight();
    d->camHeight = 8000;
    d->camAngle = 0;
    if (gEndReason == 2) {
        blankDisplay(10);
        gDrawSteps = gDrawStepsNormal;
        setScreenWidth(0x200);
        gScreenCenterX = gScreenWidth >> 1;
        gScreenCenterY = gScreenHeight >> 1;
        resetGeomOffset();
        gDebugStep = 5;
        createTask(spotlightInitTask, 3, 14);
        if (gCurTask->func == gDeadTaskFunc) {
            TRAP();
        } else {
            gCurTask->func = highScoreInitTask;
        }
        return;
    }
    gDebugStep = 6;
    moveResultsTextures();
    if (gEndReason == 1 || gEndReason == 4) {
        gGameMode = 2;
    }
    d->knocked = 0;
    d->timer = 70;
    if (gEnemyTotal != 0) {
        if (gEndReason == 4) {
            d->killPercent = gEnemiesKilled * 100 / gEnemyTotal;
        } else {
            d->killPercent = gEnemiesKilled * 100 / D_800973AC[gCurLevel];
            if (d->killPercent >= 96) {
                d->killPercent = 95;
            }
            if (d->killPercent == 0 && gEnemiesKilled != 0) {
                d->killPercent = 1;
            }
        }
    } else {
        d->killPercent = 0;
    }
    if (d->killPercent < 0) {
        d->killPercent = 0;
    }
    if (d->killPercent > 100) {
        d->killPercent = 100;
    }
    if (gInnocentTotal != 0) {
        if (gEndReason == 4) {
            d->innocentPercent = gInnocentsKilled * 100 / gInnocentTotal;
        } else if (D_800973CC[gCurLevel] != 0) {
            d->innocentPercent = 100 - gInnocentsKilled * 100 / D_800973CC[gCurLevel];
            if (d->innocentPercent >= 96) {
                d->innocentPercent = 95;
            }
            if (d->innocentPercent == 0 && gInnocentsKilled != 0) {
                d->innocentPercent = 1;
            }
        } else {
            d->innocentPercent = 0;
        }
    } else {
        d->innocentPercent = 100;
    }
    if (d->innocentPercent < 0) {
        d->innocentPercent = 0;
    }
    if (d->innocentPercent > 100) {
        d->innocentPercent = 100;
    }
    if (gEndReason == 4) {
        d->healthPercent = gHealth * 20;
    } else {
        d->healthPercent = gHealth * 20;
    }
    if (d->healthPercent > 100) {
        d->healthPercent = 100;
    }
    if (d->healthPercent < 0) {
        d->healthPercent = 0;
    }
    d->healthPercent = 100 - d->healthPercent;
    d->perPercent = (gCurLevel + 1) * 100;
    gScore += gPendingScore;
    gPendingScore = 0;
    if (gScore < 0) {
        gScore = 0;
    }
    d->count = 0;
    d->tally = 0;
    d->unk2E = 0;
    d->target = d->killPercent;
    d->finalScore = gScore;
    d->finalScore += d->killPercent * d->perPercent;
    d->finalScore += (100 - d->innocentPercent) * d->perPercent;
    d->finalScore += (100 - d->healthPercent) * d->perPercent;
    d->percentLeft = -1;
    d->slot = -1;
    d->state = 4;
    createResultsRows(0x16);
    if (gCurTask->func == gDeadTaskFunc) {
        TRAP();
    } else {
        gCurTask->func = resultsTask;
    }
    resultsTask();
}

void smokePuffTask(void) {
    Unk80061F6C_Data *d = (Unk80061F6C_Data *)gCurTask->vals;
    POLY_FT4 *prim;
    POLY_FT4 *p;
    s16 sxy[2];
    s32 otz;
    s32 shade;
    s16 z;
    s16 size;
    s16 a;
    s16 b;
    s16 r;
    u16 *tex;
    s32 dx;
    s32 dy;
    s32 s;
    s32 c;
    s16 i;
    s16 m;
    s16 h;

  if ((u8 *)gNextPrim - gPrimStart >= 0xD760) {
        removeCurrentTask();
        return;
    }
    prim = gNextPrim;
    d->unk20C += 0x20;
    SetRotMatrix(&gViewMatrix);
    SetTransMatrix(&gViewMatrix);
    otz = RotTransPers((SVECTOR *)d, (s32 *)sxy, &gGteP, &gGteFlag);
    gOtz = otz;
    d->unk208 += 0x10;
    z = gOtz;
    if (d->unk208 > 0x280) {
        removeCurrentTask();
        return;
    }
    if (otz > 0x40 && !(gGteFlag & 0xFFFFE000)) {
        gOtz = otz - 0x40;
        if (d->unk208 <= 0x180) {
            shade = 0x80;
        } else {
            shade = (u32)(0x280 - d->unk208) >> 1;
        }
        r = gOtz;
        m = r;
        if (m < 0x200) {
            m = 0x200;
        }
        i = 3;
        p = prim;
        do {
            size = (d->velY[i] * gProjDist) / z;
            a = d->rotA[i];
            r = d->size[i];
            dx = (gSinTable[a & 0xFFF] * r * 4) >> 16;
            dy = (gSinTable[(a + 0x400) & 0xFFF] * r * 4) >> 16;
            p->x0 = (dx * gProjDist) / m + sxy[0];
            h = (dy * gProjDist) / m;
            p->y0 = sxy[1] - abs(h);
            b = d->rotB[i];
            s = (gSinTable[b & 0xFFF] * size) >> 12;
            c = (gSinTable[(b + 0x400) & 0xFFF] * size) >> 12;
            d->rotB[i] += d->spin[i];
            p->x1 = s + p->x0;
            p->y1 = c + p->y0;
            p->x2 = p->x0 - s;
            p->y2 = p->y0 - c;
            p->x3 = c + p->x0;
            p->y3 = p->y0 - s;
            p->x0 = p->x0 - c;
            p->y0 = s + p->y0;
            if (sxy[1] < p->y0) {
                p->y0 = sxy[1];
            }
            if (sxy[1] < p->y1) {
                p->y1 = sxy[1];
            }
            if (sxy[1] < p->y2) {
                p->y2 = sxy[1];
            }
            if (sxy[1] < p->y3) {
                p->y3 = sxy[1];
            }
            tex = (u16 *)&gTexInfo[7];
            *(u32 *)&p->u0 = *(u32 *)tex;
            *(u32 *)&p->u1 = ((u32 *)tex)[9];
            *(u16 *)&p->u2 = tex[4];
            *(u16 *)&p->u3 = tex[6];
            SetPolyFT4(prim);
            SetShadeTex(prim, 0);
            p->r0 = shade;
            p->g0 = shade;
            p->b0 = shade;
            SetSemiTrans(prim, 1);
            AddPrim(gCurOt + (gOtz >> 3), p++);
            prim++;
            d->size[i] += d->life[i] * gFrameStep;
            d->velY[i] += d->velZ[i] * gFrameStep;
            if (d->life[i] != 0 && d->unk208 > 0x180) {
                d->life[i]--;
            }
        } while (i--);
        gNextPrim = prim;
    }
}

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad6;
    s16 size[32];
    s16 rotA[32];
    s16 life[32];
    s16 velX[32];
    s16 velY[32];
    s16 velZ[32];
    s16 rotB[32];
    s16 spin[32];
    s16 unk208;
    s16 unk20A;
    s16 unk20C;
} Unk800651C8;

void smokePuffTask(void);

void createSmokePuff(SVECTOR *pos) {
    struct Task *t = (struct Task *)createTask(smokePuffTask, 3, 0x218);
    Unk800651C8 *d;
    s16 i = 3;

    if (t != NULL) {
        d = (Unk800651C8 *)t->vals;
        d->unk208 = 0;
        d->unk20C = 0x140;
        d->x = pos->vx;
        d->y = pos->vy;
        d->z = pos->vz;
        do {
            d->size[i] = randRange(8) + 0x10;
            d->rotA[i] = randRange(0x1000);
            d->rotB[i] = randRange(0x1000);
            d->spin[i] = randRange(0x40) - 0x20;
            d->life[i] = randRange(3) + 4;
            d->velX[i] = randRange(0x40) - 0x20;
            d->velY[i] = randRange(0x40) + 0x30;
            d->velZ[i] = randRange(2) + 1;
        } while (i--);
    }
}

INCLUDE_DATA("asm/dh2/nonmatchings/ui/results", D_800973AC);

INCLUDE_DATA("asm/dh2/nonmatchings/ui/results", D_800973CC);
