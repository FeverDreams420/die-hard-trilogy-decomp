#include "common.h"
#include "psyq/libetc.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "dh1/object.h"
#include "dh1/prim.h"
#include "dh1/actor/enemy.h"
#include "dh1/actor/spawn.h"
#include "dh1/engine/task.h"
#include "dh1/gfx/draw.h"
#include "dh1/gfx/gte.h"
#include "dh1/gfx/model.h"
#include "dh1/gfx/tex_info.h"
#include "dh1/main.h"
#include "dh1/object/level_object.h"
#include "dh1/object/scenery.h"
#include "dh1/ui/high_score.h"
#include "dh1/ui/hud.h"
#include "dh1/ui/text.h"

extern s16 gHistoryAngles[];
extern s16 gHealthQuarters[][4];
extern u8 gLivesColorTop[];
extern u8 gLivesColorBottom[];
void hudTask();

s16 gHistoryAngles[48] = {
    768, 0, 512, -768, -512, 0, 12, 19, 19, 12, 5, 5, 15, 20, 18, 10,
    5, 6, 18, 20, 15, 6, 4, 9, 3, 8, 16, 20, 16, 8, 4, 11,
    19, 19, 13, 5, 5, 13, 19, 18, 11, 4, 0, 8, 16, 24, 16, 8,
};

s16 gHealthQuarters[13][4] = {
    {3, 3, 3, 3},
    {2, 3, 3, 3},
    {1, 3, 3, 3},
    {0, 3, 3, 3},
    {0, 3, 2, 3},
    {0, 3, 1, 3},
    {0, 3, 0, 3},
    {0, 3, 0, 2},
    {0, 3, 0, 1},
    {0, 3, 0, 0},
    {0, 2, 0, 0},
    {0, 1, 0, 0},
    {0, 0, 0, 0},
};


void scoreTask(void) {
    s32 step;

    if (gGameState.pendingScore != 0) {
        step = gGameState.pendingScore / 2;
        if (step == 0) {
            step = gGameState.pendingScore > 0 ? 1 : -1;
        }
        gGameState.score += step;
        gGameState.pendingScore -= step;
        if (gGameState.score < 0) {
            gGameState.score = 0;
            gGameState.pendingScore = 0;
        }
    }
}

typedef struct {
    u8 pad[0x44];
    s16 lowHealthBlink;
} HudData;

void createHud(void) {
    HudData *data;

    data = (HudData *)createTask(hudTask, 1, 0x48)->vals;
    if (gNewGame != 0) {
        gGameState.score = 0;
        gGameState.healthLost[0] = 0;
        gGameState.healthLost[1] = 0;
        gGameState.healthLost[2] = 0;
        gGameState.healthLost[3] = 0;
        gGameState.status.health = 12;
        gGameState.status.weapon = 1;
        gGameState.status.ammo = 15;
        gGameState.status.armour = 0;
        gGameState.status.lives = 2;
        gGameState.status.grenades[0] = 2;
        gGameState.status.grenades[1] = 0;
        gGameState.status.grenades[2] = 0;
    }
    gGameState.status.pulse = 0;
    gGameState.status.pulseStep = 0x40;
    gGameState.pendingScore = 0;
    gGameState.history.count = 0;
    gGameState.history.idx = 0;
    gGameState.history.unk4 = 0;
    gGameState.status.lifeLostBlink = 0;
    data->lowHealthBlink = 15;
}

typedef struct {
    u8 addr[3];
    u8 len;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 r1, g1, b1, p1;
    s16 x1, y1;
} GouraudLine;

void drawTimesSign(u8 *c0, u8 *c1) {
    GouraudLine *p = gNextPrim;
    u32 *ot;
    s16 y = 0x25;

    p->x0 = 0x2C;
    p->y0 = y;
    p->x1 = 0x32;
    p->y1 = y + 6;
    p->r0 = c0[0];
    p->g0 = c0[1];
    p->b0 = c0[2];
    p->r1 = c1[0];
    p->g1 = c1[1];
    p->b1 = c1[2];
    p->len = 4;
    p->code = 0x50;
    ot = gCurOt + gTextOt;
    if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
        AddPrim(ot, p++);
    }
    p->x0 = 0x2D;
    p->y0 = y;
    p->x1 = 0x33;
    p->y1 = y + 6;
    p->r0 = c0[0];
    p->g0 = c0[1];
    p->b0 = c0[2];
    p->r1 = c1[0];
    p->g1 = c1[1];
    p->b1 = c1[2];
    p->len = 4;
    p->code = 0x50;
    ot = gCurOt + gTextOt;
    if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
        AddPrim(ot, p++);
    }
    p->x0 = 0x32;
    p->y0 = y;
    p->x1 = 0x2C;
    p->y1 = y + 6;
    p->r0 = c0[0];
    p->g0 = c0[1];
    p->b0 = c0[2];
    p->r1 = c1[0];
    p->g1 = c1[1];
    p->b1 = c1[2];
    p->len = 4;
    p->code = 0x50;
    ot = gCurOt + gTextOt;
    if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
        AddPrim(ot, p++);
    }
    p->x0 = 0x33;
    p->y0 = y;
    p->x1 = 0x2D;
    p->y1 = y + 6;
    p->r0 = c0[0];
    p->g0 = c0[1];
    p->b0 = c0[2];
    p->r1 = c1[0];
    p->g1 = c1[1];
    p->b1 = c1[2];
    p->len = 4;
    p->code = 0x50;
    ot = gCurOt + gTextOt;
    if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
        AddPrim(ot, p++);
    }
    gNextPrim = p;
}

#define HUD_STEP 0 /* debug: hold each frame until a pad button is pressed */

u8 gLivesColorTop[4] = {255, 255, 100, 0};

u8 gLivesColorBottom[4] = {30, 50, 115, 0};

void hudTask(void) {
    HudData *data = (HudData *)gCurTask->vals;
    s16 pos[4][2] = { { 10, 10 }, { 26, 10 }, { 10, 26 }, { 26, 26 } };
    s16 uv[4][2] = { { 0x60, 0x80 }, { 0x70, 0x80 }, { 0x60, 0x90 }, { 0x70, 0x90 } };
    u8 c0[4] = { 0xC0, 0xC0, 0xFF, 0 };
    u8 c1[4] = { 0x10, 0x10, 0xC0, 0 };
    Actor *player;
    POLY_FT4 *p;
    s16 r, g, b;
    s16 i, n, idx;
    s16 u;
    s16 v;
    s32 s, c, a, k;
    SVECTOR unused;

    if (gPlayerTask.task == NULL) {
        return;
    }
    player = (Actor *)gPlayerTask.task->vals;
    gGameState.status.pulse += gGameState.status.pulseStep;
    if (gGameState.status.pulse >= 0xFFF) {
        gGameState.status.pulse = 0xFFF;
        gGameState.status.pulseStep = -gGameState.status.pulseStep;
    }
    if (gGameState.status.pulse <= 0) {
        gGameState.status.pulse = 0;
        gGameState.status.pulseStep = -gGameState.status.pulseStep;
    }
    if (gNewGame != 0) {
        return;
    }
    drawTimesSign(gLivesColorTop, gLivesColorBottom);
    k = 0;
    if (gGameState.status.lives >= 0) {
        k = gGameState.status.lives;
    }
    drawDigitNumber(0x3C, 0x22, k, 0x600, 0x300, (int)gLivesColorTop, (int)gLivesColorBottom);
    while (HUD_STEP && PadRead(0) == 0) {
    }
    if (gGameState.status.lifeLostBlink != 0) {
        gGameState.status.lifeLostBlink--;
    }
    p = gNextPrim;
    if (player->armour != 0 || gGameState.status.armour != 0) {
        p->u0 = p->u2 = 0xC0;
        p->u1 = p->u3 = 0xE0;
        p->v0 = p->v1 = 0x20;
        p->v2 = p->v3 = 0x40;
        p->x0 = p->x2 = 6;
        p->x1 = p->x3 = 0x2E;
        p->y0 = p->y1 = 0xF;
        p->y2 = p->y3 = 0x37;
        p->tpage = TEX[14].tpage;
        p->clut = TEX[14].clut;
        setPolyFT4(p);
        r = lerp12(0xFF, 0, player->armour * 0x333);
        g = lerp12(0, 0xFF, player->armour * 0x333);
        if (player->armour == 0) {
            r = 0;
            g = 0;
        }
        b = 0;
        if (gGameState.status.armour != 0) {
            r = lerp12(r, 0xFF, gGameState.status.armour << 9);
            g = lerp12(g, 0xFF, gGameState.status.armour << 9);
            b = gGameState.status.armour << 5;
            gGameState.status.armour--;
        }
        p->r0 = r;
        p->g0 = g;
        p->b0 = b;
        setSemiTrans(p, 1);
        addPrim(gCurOt, p);
        p++;
    }
    if (player->health != 0 || (data->lowHealthBlink & 4)) {
        for (i = 0; i < 4; i++) {
            r = pos[i][0];
            b = uv[i][0];
            n = gHealthQuarters[player->health][i];
            g = pos[i][1] + 8;
            v = uv[i][1];
            p->x0 = p->x2 = r;
            p->x1 = p->x3 = r + 16;
            p->v0 = p->v1 = v;
            p->v2 = p->v3 = v + 16;
            p->y0 = p->y1 = g;
            p->y2 = p->y3 = g + 16;
            b += n << 5;
            p->u0 = p->u2 = b;
            p->u1 = p->u3 = b + 16;
            p->tpage = TEX[35 + n].tpage;
            p->clut = TEX[35 + n].clut;
            setlen(p, 9);
            setcode(p, 0x2D);
            addPrim(gCurOt, p);
            p++;
        }
    }
    if (player->health != 0) {
        data->lowHealthBlink = 15;
    } else if (--data->lowHealthBlink < 0) {
        data->lowHealthBlink = 15;
    }
    gNextPrim = p;

    drawDigitNumber(0x124, 0x22, gEnemiesLeft, 0x600, 0x280, (int)gColorWhite, (int)gColorRed);
    p = gNextPrim;
    p->u0 = p->u2 = 0;
    p->u1 = p->u3 = 0x20;
    p->v0 = p->v1 = 0x80;
    p->v2 = p->v3 = 0xA0;
    p->x0 = p->x2 = 0xFE;
    p->x1 = p->x3 = 0x118;
    p->y0 = p->y1 = 0x14;
    p->y2 = p->y3 = 0x30;
    p->tpage = TEX[32].tpage;
    p->clut = TEX[32].clut;
    setlen(p, 9);
    setcode(p, 0x2D);
    addPrim(&gCurOt[1], p);
    p++;
    p->x0 = p->x2 = 0x118;
    p->x1 = p->x3 = 0x132;
    p->u0 = p->u2 = 0x20;
    p->u1 = p->u3 = 0x40;
    p->v0 = p->v1 = 0x80;
    p->v2 = p->v3 = 0xA0;
    p->y0 = p->y1 = 0x14;
    p->y2 = p->y3 = 0x30;
    p->tpage = TEX[33].tpage;
    p->clut = TEX[33].clut;
    setlen(p, 9);
    setcode(p, 0x2D);
    addPrim(&gCurOt[1], p);
    p++;
    gNextPrim = p;

    c0[0] = lerp12(0xC0, 0x10, gGameState.status.pulse);
    c0[1] = lerp12(0xC0, 0x10, gGameState.status.pulse);
    c0[2] = lerp12(0xFF, 0xC0, gGameState.status.pulse);
    c1[0] = lerp12(0x10, 0xC0, gGameState.status.pulse);
    c1[1] = lerp12(0x10, 0xC0, gGameState.status.pulse);
    c1[2] = lerp12(0xC0, 0xFF, gGameState.status.pulse);
    drawPaddedDigits(0xA0, 0x22, gGameState.score, 0x600, 0x4B0, (int)c0, (int)c1, 8);

    p = gNextPrim;
    if (gGameState.history.count == 0) {
        return;
    }
    i = gGameState.history.count;
    if (i >= 6) {
        i = 5;
    }
    idx = gGameState.history.idx;
    if (i != 0) {
        do {
            a = gHistoryAngles[idx];
            s = (gSinTable[(a + 0x200) & 0xFFF] * 5) >> 10;
            c = (gSinTable[(a + 0x600) & 0xFFF] * 5) >> 10;
            if (gGameState.history.log[idx][1] != 0) {
                p->u1 = p->u3 = 0x40;
                p->u0 = p->u2 = 0x60;
                p->v0 = p->v1 = 0x80;
                p->v2 = p->v3 = 0xA0;
                p->x3 = 0x108 - s;
                p->x2 = 0x108 + c;
                p->x1 = 0x108 - c;
                p->x0 = 0x108 + s;
                p->y3 = 0x22 + c;
                p->y2 = 0x22 + s;
                p->y1 = 0x22 - s;
                p->y0 = 0x22 - c;
                p->tpage = TEX[34].tpage;
                p->clut = TEX[34].clut;
                setlen(p, 9);
                setcode(p, 0x2D);
                addPrim(gCurOt, p);
                p++;
            }
            p->x3 = 0x108 - s;
            p->x2 = 0x108 + c;
            p->x1 = 0x108 - c;
            p->x0 = 0x108 + s;
            p->y3 = 0x22 + c;
            p->y2 = 0x22 + s;
            p->y1 = 0x22 - s;
            p->y0 = 0x22 - c;
            n = gGameState.history.log[idx][0] % 11;
            u = (n & 7) << 5;
            p->u1 = p->u3 = u;
            p->u0 = p->u2 = u | 0x1F;
            v = ((n >> 3) << 5) - 0x60;
            p->v0 = p->v1 = v;
            p->v2 = p->v3 = v | 0x1F;
            n += 40;
            p->tpage = TEX[n].tpage;
            p->clut = TEX[n].clut;
            setlen(p, 9);
            setcode(p, 0x2D);
            addPrim(gCurOt, p);
            p++;
            if (--idx < 0) {
                idx = 4;
            }
        } while (--i != 0);
    }
    gNextPrim = p;
}
