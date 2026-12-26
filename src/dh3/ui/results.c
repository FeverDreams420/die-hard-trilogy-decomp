#include "common.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "psyq/libspu.h"
#include "dh3/game_types.h"
#include "dh3/game.h"
#include "dh3/engine/cd_audio.h"
#include "dh3/engine/sound.h"
#include "dh3/engine/system.h"
#include "dh3/game_6DE04.h"
#include "dh3/gfx/anim.h"
#include "dh3/gfx/matrix.h"
#include "dh3/gfx/transform.h"
#include "dh3/ui/high_score.h"
#include "dh3/ui/results.h"
#include "dh3/ui/text.h"

typedef struct {
    u8 pad0[0x32];
    s16 level;
} Unk80060200;

s32 randRange(s32);
extern char *getText(char *);
extern s16 drawText(s32 x, s32 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);
void removeTasksByFlags(s16 mask);
void blankDisplay(s32 mask);
void initAnim();
void setAnim();
extern void setAnimLook(void *anim, s16 idx);

extern void MoveImage(RECT *rect, s32 x, s32 y);

void moveResultsTextures(void) {
    RECT r0 = {0x1C0, 0x100, 0x40, 0x100};
    RECT r1 = {0x2E0, 0x100, 0x20, 0x100};
    s16 i;

    MoveImage(&r0, 0x280, 0);
    DrawSync(0);
    MoveImage(&r1, 0x2C0, 0);
    DrawSync(0);
    i = 0x2FF;
    do {
        gTexInfo[i].tpage0 = GetTPage(0, 0, 0x280, 0);
        gTexInfo[i].tpage1 = GetTPage(0, 1, 0x280, 0);
        gTexInfo[i].tpage2 = GetTPage(0, 2, 0x280, 0);
        gTexInfo[i].clut = GetClut(gTexInfo[i].cx * 16 - 0x20, gTexInfo[i].cy);
    } while (i--);
}

INCLUDE_SDATA("asm/dh3/nonmatchings/ui/results", D_800B5960);

INCLUDE_SDATA("asm/dh3/nonmatchings/ui/results", D_800B5968);

INCLUDE_SDATA("asm/dh3/nonmatchings/ui/results", D_800B596C);

INCLUDE_SDATA("asm/dh3/nonmatchings/ui/results", D_800B5970);

INCLUDE_SDATA("asm/dh3/nonmatchings/ui/results", D_800B5974);

typedef struct {
    u8 pad0[0x30];
} Unk800640A8_Anim;

typedef struct {
    VECTOR pos[6];
    SVECTOR vel[6];
    SVECTOR rot[6];
    VECTOR out[6];
    Unk800640A8_Anim anim[6];
    s16 walk[6];
    s16 state[6];
    s16 knockPhase[6];
    s16 unk264;
    s16 unk266;
    u8 pad268[2];
    s16 z;
    s16 kind[6];
} Unk800640A8;

void resultsRowTask(void) {
    Unk800640A8 *d = (Unk800640A8 *)gCurTask->vals;
    s16 scale = 0;
    s16 t = 0;
    s16 alive = 0;
    s16 i = 3;
    VECTOR v;

    do {
        if (d->state[i] != 5) {
            alive = -1;
            switch (d->state[i]) {
            case 0:
                t = d->walk[i] += 0x50;
                scale = lerp12(0, 0xFE5, t);
                if (d->walk[i] > 0x1000) {
                    d->state[i] = 2;
                    if (d->kind[i] == 0) {
                        setAnim(&d->anim[i], 14, 0, 0x52, 8);
                    } else if (d->kind[i] == 1) {
                        setAnim(&d->anim[i], 16, 0, 0x52, 8);
                    } else if (d->kind[i] == 2) {
                        setAnim(&d->anim[i], 15, 0, 0x52, 8);
                    }
                }
                break;
            case 2:
                t = 0x1000;
                scale = 0x1000;
                break;
            case 3:
                t = 0x1000;
                if (d->vel[i].vy != 0) {
                    d->rot[i].vx += 0;
                    d->rot[i].vy += 0x5A;
                    d->rot[i].vz += 0x46;
                    d->pos[i].vx += d->vel[i].vx;
                    d->pos[i].vy += d->vel[i].vy;
                    d->pos[i].vz += d->vel[i].vz;
                }
                scale = 0x1000;
                break;
            case 4:
                t = d->walk[i] += 0x50;
                lerp12(0x1000, 0, t * 2 - 0x2000);
                scale = 0;
                d->state[i] = 5;
                break;
            }
            lerpVec32(&d->out[i], &d->pos[i], t, &v);
            drawCharacter(&v, &d->rot[i], scale, 1, &d->anim[i]);
            advanceAnim(&d->anim[i]);
        }
    } while (i--);
    if (alive == 0) {
        removeCurrentTask();
    }
}

extern SVECTOR D_800B5960;

void initResultsMan(Unk800640A8 *obj, s16 idx, s16 arg2) {
    SVECTOR v = D_800B5960;

    obj->pos[idx].vx = idx * 350 - 525;
    obj->pos[idx].vy = 0;
    obj->pos[idx].vz = obj->z;
    obj->rot[idx].vx = 0;
    obj->rot[idx].vy = randRange(0x1000);
    obj->rot[idx].vz = 0;
    obj->state[idx] = 0;
    obj->walk[idx] = randRange(0x800);
    obj->knockPhase[idx] = 0;
    transformPoint32(&obj->rot[idx], &v, &obj->pos[idx], &obj->out[idx]);
    initAnim(&obj->anim[idx]);
    setAnimLook(&obj->anim[idx], arg2);
    setAnim(&obj->anim[idx], 0, randomAnimTime(3), 0xA4, 8);
    obj->kind[idx] = arg2;
}

typedef struct {
    u8 pad0[0x264];
    s16 unk264;
    s16 unk266;
    u8 pad268[2];
    s16 z;
} Unk8005EA78;

typedef struct {
    u8 pad[0x1C];
    Unk8005EA78 *data;
} Unk8005EA78_Task;

extern void resultsRowTask();

s32 createResultsRow(s16 a, s16 b) {
    Unk8005EA78_Task *task;
    Unk8005EA78 *obj;
    s16 i;
    s16 n;

    task = (Unk8005EA78_Task *)createTask(resultsRowTask, 9, 0x278);
    i = 3;
    if (task != NULL) {
        obj = task->data;
        obj->z = a;
        while (1) {
            initResultsMan(obj, i, b);
            n = i--;
            if (n == 0) break;
        }
        obj->unk266 = 0;
        obj->unk264 = 0;
        return (s32)obj;
    }
    return 0;
}

typedef struct {
    u8 pad0[0x24C];
    s16 state[4];
} Unk800642A8_Obj;

typedef struct {
    s32 unk0;
    Unk800642A8_Obj *rows[4];
} Unk800642A8;

void dismissResultsRows(void) {
    Unk800642A8 *d = (Unk800642A8 *)gCurTask->vals;
    s16 i, j;

    i = 3;
    do {
        Unk800642A8_Obj *o = d->rows[i];
        j = 3;
        do {
            o->state[j] = 5;
        } while (j--);
    } while (i--);
}

typedef struct {
    s32 pad0;
    s32 objs[4];
} Unk80064308;

s32 createResultsRow(s16 a, s16 b);

void createResultsRows(s32 b) {
    Unk80064308 *d = (Unk80064308 *)gCurTask->vals;
    s16 i = 3;

    do {
        d->objs[i] = createResultsRow((s16)(i * 350 - 525), (s16)b);
    } while (i--);
}

typedef struct {
    s16 x;
    s16 y;
} Unk800643A8;

extern void nameEntryInitTask(void);

void resultsEndTask(void) {
    Unk800643A8 *p = (Unk800643A8 *)gCurTask->vals;

    setOrbitCamera(p->x, p->y);
    p->x += 8;
    p->y += 0x40;
    drawSpotlitFloor();
    scoreTask();
    if (gLoadState == 6) {
        if (gEndReason == 1 || gEndReason == 4) {
            removeTasksByFlags(8);
            gCurTask->func = nameEntryInitTask;
        } else {
            blankDisplay(0x14);
            gScoreScreenOn = 0;
            removeTasksByFlags(8);
            removeCurrentTask();
        }
    }
}

void func_80064478(void) {
}

typedef struct {
    u8 c[4];
} Color4;

extern Color4 D_800B5968;
extern Color4 D_800B596C;
extern Color4 D_800B5970;
extern Color4 D_800B5974;
extern char gTextSafetyMargin[];
extern char gTextCitizensSaved[];
extern char gTextCarDamage[];

typedef struct {
    u8 pad0[0x22];
    s16 count;
    u8 pad24[6];
    s16 percentLeft;
    s16 tally;
    u8 pad2E[0x18];
    s16 perPercent;
    s16 multiplierZoom;
} Unk80064480;

void drawMultiplier(Unk80064480 *p) {
    Color4 top1 = D_800B5968;
    Color4 bottom1 = D_800B596C;
    Color4 top2 = D_800B5970;
    Color4 bottom2 = D_800B5974;
    char text[6] = "X100";
    s32 w;
    s32 h;

    if (p->perPercent / 100 < 10) {
        text[1] = p->perPercent / 100 + '0';
        text[4] = 0;
    } else {
        text[1] = p->perPercent / 1000 + '0';
        text[2] = p->perPercent / 100 % 10 + '0';
        text[5] = 0;
        text[4] = '0';
    }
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
            drawText(0xA0, 0x4C, text, 0xEA6, 600, top1.c, bottom1.c);
        }
    } else {
        p->multiplierZoom = 0x100;
        drawText(0xA0, 0x4C, text, 0xEA6, 600, top2.c, bottom2.c);
    }
    w = 0xBB800 / p->multiplierZoom;
    h = 0x38400 / p->multiplierZoom;
    switch (p->tally) {
    case 0:
        drawText(0xA0, 0x34, getText(gTextSafetyMargin), ((s16)w * 5) >> 3, (s16)h, top1.c, bottom1.c);
        p->percentLeft = p->count;
        break;
    case 1:
        drawText(0xA0, 0x34, getText(gTextCitizensSaved), ((s16)w * 5) >> 3, (s16)h, top1.c, bottom1.c);
        p->percentLeft = 100 - p->count;
        break;
    case 2:
        drawText(0xA0, 0x34, getText(gTextCarDamage), ((s16)w * 5) >> 3, (s16)h, top1.c, bottom1.c);
        p->percentLeft = 100 - p->count;
        break;
    }
}

INCLUDE_SDATA("asm/dh3/nonmatchings/ui/results", D_800B5980);

INCLUDE_SDATA("asm/dh3/nonmatchings/ui/results", D_800B5984);

INCLUDE_SDATA("asm/dh3/nonmatchings/ui/results", D_800B5988);

INCLUDE_SDATA("asm/dh3/nonmatchings/ui/results", D_800B598C);

INCLUDE_SDATA("asm/dh3/nonmatchings/ui/results", D_800B5990);

INCLUDE_SDATA("asm/dh3/nonmatchings/ui/results", D_800B5994);

INCLUDE_SDATA("asm/dh3/nonmatchings/ui/results", D_800B5998);

INCLUDE_SDATA("asm/dh3/nonmatchings/ui/results", D_800B599C);

typedef struct {
    u8 pad0[0x48];
    s16 multiplierZoom;
    s16 pad4A;
    s16 prevTally;
} Unk80064884;

void drawMultiplierLeaving(Unk80064884 *o) {
    Color4 c0 = D_800B5968;
    Color4 c1 = D_800B596C;
    Color4 c2 = D_800B5970;
    Color4 c3 = D_800B5974;
    s16 t;
    s32 a;
    s32 b;

    if (o->multiplierZoom > 0x300) {
        return;
    }
    t = o->multiplierZoom + gFrameStep * 32;
    a = 0xBB800 / t;
    b = 0x38400 / t;
    o->multiplierZoom = t;
    switch (o->prevTally) {
    case 0:
        drawText(0xA0, 0x34, getText(gTextSafetyMargin), ((s16)a * 5) >> 3, (s16)b, (u8 *)&c0, (u8 *)&c1);
        break;
    case 1:
        drawText(0xA0, 0x34, getText(gTextCitizensSaved), ((s16)a * 5) >> 3, (s16)b, (u8 *)&c0, (u8 *)&c1);
        break;
    case 2:
        drawText(0xA0, 0x34, getText(gTextCarDamage), ((s16)a * 5) >> 3, (s16)b, (u8 *)&c0, (u8 *)&c1);
        break;
    }
}

typedef struct {
    u8 anim[0x14];
    s16 busy;
    u8 pad16[0x1A];
} Unk80064A7C_Anim;

typedef struct {
    VECTOR pos[4];
    u8 pad40[0x20];
    SVECTOR vel[4];
    u8 pad80[0xA0];
    Unk80064A7C_Anim anim[4];
    u8 pad1E0[0x6C];
    s16 state[4];
    u8 pad254[4];
    s16 knockPhase[4];
} Unk80064A7C_Part;

typedef struct {
    u8 pad0[4];
    Unk80064A7C_Part *part[4];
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
} Unk80064A7C;

void createSmokePuff(VECTOR *pos);

void knockDownMan(Unk80064A7C *o) {
    Unk80064A7C_Part *q;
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
        switch ((s16)randRange(2)) {
        case 0:
            playSoundPanned(0x10, 0x17D0, (s16)randRange(0xFFF));
        case 1:
            playSoundPanned(0x11, 0x17D0, (s16)randRange(0xFFF));
        }
        playSoundPanned((s16)randRange(3), 0x2000, (s16)randRange(0xFFF));
    }
    o->slot = i;
    q->state[i] = 3;
    q->knockPhase[i] = 0;
    q->vel[i].vx = randRange(0x20) - 0x10;
    q->vel[i].vz = randRange(0x20) - 0x10;
    q->vel[i].vy = 0;
    setAnim(q->anim[i].anim, (s16)randRange(3) + 6, 0, 0xA4, 4);
    q->anim[i].busy = 1;
    createSmokePuff(&q->pos[i]);
    o->noneKnocked = 0;
    o->count++;
}

extern Color4 D_800B5980;
extern Color4 D_800B5984;

typedef struct {
    u8 pad0[0x2A];
    s16 percentLeft;
    u8 pad2C[0x1C];
    s16 multiplierZoom;
    s16 percentZoom;
} Unk80064CD8_Obj;

void drawPercent(Unk80064CD8_Obj *o) {
    Color4 c1 = D_800B5980;
    Color4 c2 = D_800B5984;

    if (o->percentZoom < 0x100) {
        o->percentZoom += gFrameStep * 32;
        if (o->percentZoom >= 0x100) {
            playSoundWide(10);
            c1.c[0] = 0xFF;
            c1.c[1] = 0xFF;
            c1.c[2] = 0xFF;
            c2.c[0] = 0xFF;
            c2.c[1] = 0xFF;
            c2.c[2] = 0xFF;
        }
    } else {
        o->multiplierZoom = 0x100;
    }
    drawNumber(0xA0, 0x7F, o->percentLeft, (0x3E8000 / o->percentZoom * 0xA00) >> 12, 0xAF000 / o->percentZoom, (u8 *)&c1, (u8 *)&c2);
}

typedef struct {
    u8 pad0[0x2A];
    s16 percentLeft;
    u8 pad2C[0x1E];
    s16 percentZoom;
} Unk80064E40;

void drawPercentLeaving(Unk80064E40 *p) {
    Color4 top = D_800B5980;
    Color4 bottom = D_800B5984;

    if (p->percentZoom >= 0x30) {
        p->percentZoom -= gFrameStep * 32;
        if (p->percentZoom >= 0x30) {
            drawNumber(160, 127, p->percentLeft, (0x3E8000 / p->percentZoom) * 0xA00 >> 12, 0xAF000 / p->percentZoom, top.c, bottom.c);
        }
    }
}

typedef struct {
    u8 pad0[0x38];
    s32 value;
} Unk80064F68;

extern Color4 D_800B5988;
extern Color4 D_800B598C;
extern char gTextBonus[];

void drawBonus(Unk80064F68 *p) {
    Color4 top1 = D_800B5988;
    Color4 bottom1 = D_800B598C;
    Color4 top2 = D_800B5970;
    Color4 bottom2 = D_800B5974;

    drawText(90, 190, getText(gTextBonus), 0xC00, 1280, top1.c, bottom1.c);
    drawNumber(228, 188, p->value, 0xC00, 1280, top2.c, bottom2.c);
}

typedef struct {
    u8 pad0[0x38];
    u32 bonus;
    u32 bonusStep;
} Unk8005F880;

void countBonus(Unk8005F880 *arg0) {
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

typedef struct {
    u8 pad0[0x2A];
    s16 percentLeft;
    u8 pad2C[0xC];
    u32 bonus;
    u32 bonusStep;
    u8 pad40[6];
    s16 perPercent;
} Unk8005F8F0;

void setBonus(Unk8005F8F0 *obj) {
    obj->bonus = obj->percentLeft * obj->perPercent;
    obj->bonusStep = obj->bonus >> 5;
    if (obj->bonusStep == 0) {
        obj->bonusStep = 1;
    }
}

extern char gTextPressStartToSkip[];

void drawSkipHelp(void) {
    if (gFrameCount & 8) {
        drawText(160, 211, getText(gTextPressStartToSkip), 0x320, 0x12C, gColorRed, gColorWhite);
    }
}

typedef struct {
    s16 camAngle;
    s16 camHeight;
    u8 pad4[0x18];
    s16 knocked;
    s16 knockDelay;
    u8 pad20[2];
    s16 count;
    s16 safetyPercent;
    s16 citizenPercent;
    s16 damagePercent;
    s16 percentLeft;
    s16 tally;
    s16 unk2E;
    s16 timer;
    u8 pad32[2];
    s16 slot;
    u8 pad36[2];
    s32 bonus;
    u8 pad3C[4];
    s16 noneKnocked;
    s16 state;
    s16 target;
    s16 perPercent;
    s16 multiplierZoom;
    s16 percentZoom;
    s16 prevTally;
    u8 pad4E[2];
    s32 finalScore;
    s32 fullBonus;
} Unk80065178;

extern Color4 D_800B5980;
extern Color4 D_800B5984;
extern Color4 D_800B5990;
extern Color4 D_800B5994;
extern Color4 D_800B5998;
extern char D_800B599C[];
extern char gTextGameCompletion[];
extern char gTextLevelCompletion[];
extern char gTextBonuses[];

void resultsTask(void) {
    Unk80065178 *p = (Unk80065178 *)gCurTask->vals;
    Color4 c0 = D_800B5990;
    Color4 c1 = D_800B5994;
    Color4 c2 = D_800B5998;
    Color4 c3 = D_800B596C;
    Color4 c4 = D_800B5980;
    Color4 c5 = D_800B5984;
    s16 s;

    tickDispDelay();
    setOrbitCamera(p->camAngle, p->camHeight);
    p->camAngle += 8;
    drawSpotlitFloor();
    scoreTask();
    if (gLoadState == 6) {
        drawSkipHelp();
        if (gMaskStart & *(volatile s32 *)gPadPressedMapped) {
            gScore = p->finalScore;
            gPendingScore = 0;
            dismissResultsRows();
            gCurTask->func = resultsEndTask;
        }
    }
    switch (p->state) {
    case 4:
        p->multiplierZoom = 0x10;
        if (gEndReason == 4) {
            s = gSinTable[((p->timer << 5) + 0x400) & 0xFFF];
            s = abs(s);
            c4.c[0] = lerp12(200, c4.c[0], s);
            c4.c[1] = lerp12(0, c4.c[1], s);
            c4.c[2] = lerp12(0, c4.c[2], s);
            s = gSinTable[((p->timer << 5) + 0x800) & 0xFFF];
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
        } else if (gOptions->secretLevel != 0) {
            drawText(0xA0, 0x78, D_800B599C, 0x753, 0x7D0, c0.c, c1.c);
        } else {
            drawText(0xA0, 0x78, getText(gTextGameOver), 0x753, 0x7D0, c0.c, c1.c);
        }
        p->camHeight = stepTowards(p->camHeight, 0x280, 0x40);
        if (p->timer-- < 0 && gSoundsLoaded != 0) {
            p->knockDelay = 1;
            p->state = 0;
            p->timer = 10;
            p->multiplierZoom = 0x10;
            playSoundWide(3);
        }
        break;
    case 0:
        drawMultiplier(p);
        p->camHeight = stepTowards(p->camHeight, 0x280, 0x40);
        if (p->timer-- < 0) {
            p->state = 5;
            p->timer = 14;
            p->percentZoom = 0x30;
        }
        break;
    case 5:
        drawMultiplier(p);
        drawPercent(p);
        p->camHeight = stepTowards(p->camHeight, 0x280, 0x40);
        if (p->timer-- < 0) {
            p->knockDelay = 1;
            p->state = 1;
        }
        break;
    case 1:
        p->knockDelay--;
        p->camHeight = stepTowards(p->camHeight, 0x280, 0x40);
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
        p->camHeight = stepTowards(p->camHeight, 0x280, 0x40);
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
                createResultsRows(1);
                p->tally = 1;
                p->target = p->citizenPercent;
                break;
            case 1:
                createResultsRows(2);
                p->tally = 2;
                p->target = p->damagePercent;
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
            p->camHeight = stepTowards(p->camHeight, 0x1000, 0x40);
        }
        if (p->bonus != 0 && p->fullBonus != 0) {
            playSoundPanned(9, 0x1000, (u32)(p->bonus * 0xFFF) / p->fullBonus);
            countBonus(p);
            drawBonus(p);
            return;
        }
        if (p->timer-- < 0) {
            if (p->tally != 3) {
                playSoundWide(3);
                p->state = 0;
                p->timer = 10;
                p->multiplierZoom = 0x10;
                return;
            }
            gCurTask->func = resultsEndTask;
        }
        break;
    }
}

void drawWhiteFade(u8 c) {
    TILE *t = gNextPrim;
    DR_MODE *m;

    t->x0 = 0;
    t->y0 = 0;
    t->w = 0x1FF;
    t->h = 0x100;
    SetTile(t);
    t->r0 = c;
    t->g0 = c;
    t->b0 = c;
    SetSemiTrans(t, 1);
    AddPrim(gCurOt + 1, t++);
    m = (DR_MODE *)t;
    SetDrawMode(m, 1, 1, GetTPage(0, 2, 0, 0), 0);
    AddPrim(gCurOt + 1, m);
    gNextPrim = m + 1;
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

void fadeInInitTask(void) {
    ((Unk80060200 *)gCurTask->vals)->level = 0xFF;
    gCurTask->func = fadeInTask;
    fadeInTask();
}

void wipeTask(void) {
    Unk80060200 *data = (Unk80060200 *)gCurTask->vals;
    TILE *tile = gNextPrim;
    s16 w, h;

    if ((u32)((u8 *)tile - gPrimStart) > 0xD7EF) {
        stopCdAudio();
        gScoreScreenOn = 2;
        removeCurrentTask();
        return;
    }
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
    AddPrim(gCurOt + 1, tile);
    gNextPrim = tile + 1;
    if (data->level > 0x1068) {
        gScoreScreenOn = 2;
    }
}

extern void wipeTask(void);

void wipeInitTask(void) {
    ((Unk80060200 *)gCurTask->vals)->level = 0;
    gCurTask->func = wipeTask;
}

extern Unk800B5F34 gDrawStepsResults[];
extern s16 gLoadingScreen;
void resultsTask(void);
void spotlightInitTask(void);
void highScoreInitTask(void);
extern s16 gSafetyTotal;
extern s16 gSafetyLeft;
extern s16 gCitizenTotal;
extern s16 gCitizensHit;
extern s16 gCarDamage;
extern s16 gSkyStage;

void resultsInitTask(void) {
    Unk80065178 *p = (Unk80065178 *)gCurTask->vals;

    gScreenOffsetY = 0;
    gLoadingScreen = -1;
    setScreenWidth(0x140);
    gScreenCenterX = gScreenWidth >> 1;
    gScreenCenterY = gScreenHeight >> 1;
    applyGeomOffset();
    blankDisplay(10);
    removeTasksByFlags(1);
    initVoices();
    initPrimBuffers();
    gDrawStep = 0;
    gDrawSteps = gDrawStepsResults;
    DrawSync(0);
    VSync(0);
    resetSpotlight();
    p->camHeight = 0x1000;
    p->camAngle = 0;
    if (gEndReason == 2) {
        gGameMode = 8;
        createTask(spotlightInitTask, 3, 0xE);
        gCurTask->func = highScoreInitTask;
        return;
    }
    moveResultsTextures();
    if (gEndReason == 1 || gEndReason == 4) {
        gGameMode = 2;
    }
    p->knocked = 0;
    p->timer = 70;
    if (gSafetyTotal != 0) {
        p->safetyPercent = gSafetyLeft * 100 / gSafetyTotal;
    } else {
        p->safetyPercent = 0;
    }
    if (p->safetyPercent < 0) {
        p->safetyPercent = 0;
    }
    if (p->safetyPercent > 100) {
        p->safetyPercent = 100;
    }
    if (gCitizenTotal != 0) {
        p->citizenPercent = (gCitizenTotal - gCitizensHit) * 100 / gCitizenTotal;
    } else {
        p->citizenPercent = 0;
    }
    if (p->citizenPercent < 0) {
        p->citizenPercent = 0;
    }
    if (p->citizenPercent > 100) {
        p->citizenPercent = 100;
    }
    p->citizenPercent = 100 - p->citizenPercent;
    p->damagePercent = gCarDamage;
    if (p->damagePercent > 100) {
        p->damagePercent = 100;
    }
    if (p->damagePercent < 0) {
        p->damagePercent = 0;
    }
    p->noneKnocked = -1;
    p->bonus = 0;
    p->perPercent = (gSkyStage + 1) * 100;
    gScore += gPendingScore;
    gPendingScore = 0;
    if (gScore < 0) {
        gScore = 0;
    }
    p->finalScore = gScore;
    p->finalScore += p->safetyPercent * p->perPercent;
    p->finalScore += (100 - p->citizenPercent) * p->perPercent;
    p->finalScore += (100 - p->damagePercent) * p->perPercent;
    p->count = 0;
    p->tally = 0;
    p->unk2E = 0;
    p->percentLeft = -1;
    p->slot = -1;
    p->target = p->safetyPercent;
    p->state = 4;
    createResultsRows(0);
    gCurTask->func = resultsTask;
    resultsTask();
}

typedef struct {
    s32 x;
    s32 y;
    s32 z;
    s32 padC;
    s16 size[32];
    s16 rotA[32];
    s16 life[32];
    s16 velX[32];
    s16 velY[32];
    s16 velZ[32];
    s16 rotB[32];
    s16 spin[32];
    s16 time;
    s16 unk212;
    s16 blastSize;
} Unk8006661C;

void smokePuffTask(void) {
    Unk8006661C *obj = (Unk8006661C *)gCurTask->vals;
    POLY_FT4 *prim;
    POLY_FT4 *p;
    s16 sxy[2];
    s32 shade;
    s16 depth;
    s16 dist;
    s16 z;
    s16 size;
    s16 a;
    s32 s;
    s32 c;
    s32 x;
    s16 y;
    s16 i;

    obj->blastSize += 0x20;
    gRelPos.vx = obj->x - gCameraPos.vx;
    gRelPos.vy = obj->y - gCameraPos.vy;
    gRelPos.vz = obj->z - gCameraPos.vz;
    prim = gNextPrim;
    ApplyMatrix(&gViewMatrix, &gRelPos, &gTempVec);
    SetRotMatrix(&gViewMatrix);
    TransMatrix(&gViewMatrix, &gTempVec);
    SetTransMatrix(&gViewMatrix);
    gOtz = RotTransPers(&gZeroVec, (s32 *)sxy, &gGteP, &gGteFlag);
    obj->time += 0x20;
    depth = gOtz;
    if (obj->time > 0x280) {
        removeCurrentTask();
        return;
    }
    if (gOtz > 0x40 && !(gGteFlag & ~0x1FFF)) {
        gOtz -= 0x40;
        if (obj->time > 0x180) {
            shade = (u32)(0x280 - obj->time) >> 1;
        } else {
            shade = 0x80;
        }
        size = gOtz;
        dist = size;
        if (dist < 0x200) {
            dist = 0x200;
        }
        i = 3;
        p = prim;
        do {
            size = (obj->velY[i] * gProjDist) / depth;
            if (size > 0x40) {
                size = 0x40;
            }
            x = (gSinTable[obj->rotA[i] & 0xFFF] * obj->size[i] * 4) >> 16;
            y = (gSinTable[(obj->rotA[i] + 0x400) & 0xFFF] * obj->size[i] * 4) >> 16;
            x = (x * gProjDist) / dist;
            y = (y * gProjDist) / dist;
            p->x0 = x + sxy[0];
            p->y0 = sxy[1] - ABS(y);
            a = obj->rotB[i];
            s = (gSinTable[a & 0xFFF] * size) >> 12;
            c = (gSinTable[(a + 0x400) & 0xFFF] * size) >> 12;
            obj->rotB[i] = a + obj->spin[i];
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
            *(u32 *)&p->u0 = *(u32 *)&gTexInfo[0x22C].u0;
            *(u32 *)&p->u1 = *(u32 *)&gTexInfo[0x22C].u1c;
            *(u16 *)&p->u2 = *(u16 *)&gTexInfo[0x22C].u2;
            *(u16 *)&p->u3 = *(u16 *)&gTexInfo[0x22C].u3;
            SetPolyFT4(prim);
            SetShadeTex(prim, 0);
            p->r0 = shade;
            p->g0 = shade;
            p->b0 = shade;
            SetSemiTrans(prim, 1);
            AddPrim(gCurOt + (gOtz >> 3), p++);
            prim++;
            obj->size[i] += obj->life[i] * gFrameStep;
            obj->velY[i] += obj->velZ[i] * gFrameStep;
            if (obj->life[i] != 0 && obj->time > 0x180) {
                obj->life[i]--;
            }
        } while (i--);
        gNextPrim = prim;
    }
}

void createSmokePuff(VECTOR *pos) {
    Unk8003BA6C_Task *t = createTask(smokePuffTask, 3, 0x218);
    Unk8006661C *d;
    s16 i = 3;

    if (t != NULL) {
        d = (Unk8006661C *)t->data;
        d->time = 0;
        d->blastSize = 0x140;
        d->x = pos->vx;
        d->y = pos->vy;
        d->z = pos->vz;
        do {
            d->size[i] = randRange(0x10) + 0x10;
            d->rotA[i] = randRange(0x1000);
            d->rotB[i] = randRange(0x1000);
            d->spin[i] = randRange(0x40) - 0x20;
            d->life[i] = randRange(4) + 6;
            d->velX[i] = randRange(0x40) - 0x20;
            d->velY[i] = randRange(0x30) + 0x20;
            d->velZ[i] = randRange(2) + 1;
        } while (i--);
    }
}

extern SpuVoiceAttr gVoiceAttr;
extern s16 D_801F76F8;
extern s16 gSinTable[];
extern Unk801DA6D0 gVoices[];

void setVoicePos(pos, ang, voice)
VECTOR *pos;
s32 ang;
s16 voice;
{
    Unk801DA6D0 *e = &gVoices[voice];
    SVECTOR v;
    VECTOR out;
    SVECTOR r;
    s16 a;
    s32 range;
    s16 vol;
    s16 t;
    s16 *yaw;
    s32 off;

    if (voice == -1) {
        return;
    }
    yaw = &gCameraRotY;
    range = 6000;
    a = (*yaw + angleXZ32(&gCameraPos, pos)) & 0xFFF;
    off = distanceXZ32(pos, &gCameraPos);
    if (off > range) {
        setVoiceVolume(0, 0, voice);
        gVoiceAttr.mask = 3;
        gVoiceAttr.voice = 1 << voice;
        SpuSetVoiceAttr(&gVoiceAttr);
        return;
    }
    vol = lerp12(e->fade.d.vol, 0, (off << 12) / range);
    e->pan = (gSinTable[a] + 0x1000) >> 1;
    setVoiceVolume((vol * (u16)e->pan) >> 12, (vol * (0x1000 - (u16)e->pan)) >> 12, voice);
    gVoiceAttr.mask = 3;
    v.vx = 0;
    v.vy = 0;
    r.vx = 0;
    r.vy = a;
    r.vz = 0;
    t = abs(((ang + (u16)*yaw) << 20) >> 20);
    v.vz = -t >> 3;
    rotMatrixXYZ(&r, &gTempMatrix);
    ApplyMatrix(&gTempMatrix, &v, &out);
    if (out.vx < 0) {
        off = out.vz / 4 + 0x640;
    } else {
        off = out.vz + 0x640;
    }
    gVoiceAttr.pitch = off + (u16)e->unk16;
    gVoiceAttr.voice = 1 << voice;
    gVoiceAttr.mask |= 0x10;
    SpuSetVoiceAttr(&gVoiceAttr);
}

void playScrapeSound(Unk800B659C *obj, s16 side) {
    s16 l;
    s16 r;
    s32 d;

    if (gOptions->view == 5 && obj == gPlayerCar) {
        if (side > 0) {
            l = 0x10;
            r = 0xA;
        } else {
            l = 0xA;
            r = 0x10;
        }
        gSoundReq.pan = 0;
        gSoundReq.pitchExtra = 0;
        gSoundReq.volume = 0x1FFF;
        gSoundReq.pitch = randRange(0x100) + 0x400;
        gSoundReq.sound = randRange(2) + 3;
        gSoundReq.unk16 = l;
        playSound(&gSoundReq, (s32)voiceFadeOut);
        gSoundReq.pan = 0x1000;
        gSoundReq.pitchExtra = randRange(0x100);
        d = randRange(0x80) - 0x40;
        gSoundReq.unk16 = r;
        gSoundReq.pitch += d;
        playSound(&gSoundReq, (s32)voiceFadeOut);
    } else {
        playFadingSoundFrom((s16)randRange(2) + 3, &obj->pos, (s16)randRange(8) + 0xC);
    }
}
