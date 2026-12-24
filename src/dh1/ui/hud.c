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
#include "dh1/main.h"
#include "dh1/object/level_object.h"
#include "dh1/object/scenery.h"
#include "dh1/ui/high_score.h"
#include "dh1/ui/hud.h"
#include "dh1/ui/text.h"

extern s16 D_80080CD8[];
extern s16 D_80080D38[][4];
extern u8 D_800A2ACC[];
extern u8 D_800A2AD0[];
void func_80049C9C();

INCLUDE_DATA("asm/dh1/nonmatchings/ui/hud", D_80080CD8);

INCLUDE_DATA("asm/dh1/nonmatchings/ui/hud", D_80080D38);
extern void *D_800A3154;

void func_8004983C(void) {
    s32 step;

    if (D_801D2068.pendingScore != 0) {
        step = D_801D2068.pendingScore / 2;
        if (step == 0) {
            step = D_801D2068.pendingScore > 0 ? 1 : -1;
        }
        D_801D2068.score += step;
        D_801D2068.pendingScore -= step;
        if (D_801D2068.score < 0) {
            D_801D2068.score = 0;
            D_801D2068.pendingScore = 0;
        }
    }
}

typedef struct {
    u8 pad[0x44];
    s16 lowHealthBlink;
} HudData;

void func_800498B0(void) {
    HudData *data;

    data = (HudData *)createTask(func_80049C9C, 1, 0x48)->vals;
    if (D_800A315C != 0) {
        D_801D2068.score = 0;
        D_801D2068.healthLost[0] = 0;
        D_801D2068.healthLost[1] = 0;
        D_801D2068.healthLost[2] = 0;
        D_801D2068.healthLost[3] = 0;
        D_801D2068.status.health = 12;
        D_801D2068.status.weapon = 1;
        D_801D2068.status.ammo = 15;
        D_801D2068.status.armour = 0;
        D_801D2068.status.lives = 2;
        D_801D2068.status.grenades[0] = 2;
        D_801D2068.status.grenades[1] = 0;
        D_801D2068.status.grenades[2] = 0;
    }
    D_801D2068.status.pulse = 0;
    D_801D2068.status.pulseStep = 0x40;
    D_801D2068.pendingScore = 0;
    D_801D2068.history.count = 0;
    D_801D2068.history.idx = 0;
    D_801D2068.history.unk4 = 0;
    D_801D2068.status.lifeLostBlink = 0;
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

void func_800499A4(u8 *c0, u8 *c1) {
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
    ot = gCurOt + D_800A3104;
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
    ot = gCurOt + D_800A3104;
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
    ot = gCurOt + D_800A3104;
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
    ot = gCurOt + D_800A3104;
    if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
        AddPrim(ot, p++);
    }
    gNextPrim = p;
}

/* A texture entry: 44 bytes, clut at +2 and tpage at +6. */
typedef struct {
    u16 unk0; /* only written */
    u16 clut;
    u16 unk4;
    u16 tpage;
    u8 pad8[0x24];
} TexEntry;

#define TEX ((TexEntry *)D_800A3154)

#define HUD_STEP 0 /* debug: hold each frame until a pad button is pressed */

INCLUDE_SDATA("asm/dh1/nonmatchings/ui/hud", D_800A2ACC);

INCLUDE_SDATA("asm/dh1/nonmatchings/ui/hud", D_800A2AD0);

void func_80049C9C(void) {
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

    if (D_801F7D50.task == NULL) {
        return;
    }
    player = (Actor *)D_801F7D50.task->vals;
    D_801D2068.status.pulse += D_801D2068.status.pulseStep;
    if (D_801D2068.status.pulse >= 0xFFF) {
        D_801D2068.status.pulse = 0xFFF;
        D_801D2068.status.pulseStep = -D_801D2068.status.pulseStep;
    }
    if (D_801D2068.status.pulse <= 0) {
        D_801D2068.status.pulse = 0;
        D_801D2068.status.pulseStep = -D_801D2068.status.pulseStep;
    }
    if (D_800A315C != 0) {
        return;
    }
    func_800499A4(D_800A2ACC, D_800A2AD0);
    k = 0;
    if (D_801D2068.status.lives >= 0) {
        k = D_801D2068.status.lives;
    }
    func_800547B0(0x3C, 0x22, k, 0x600, 0x300, (int)D_800A2ACC, (int)D_800A2AD0);
    while (HUD_STEP && PadRead(0) == 0) {
    }
    if (D_801D2068.status.lifeLostBlink != 0) {
        D_801D2068.status.lifeLostBlink--;
    }
    p = gNextPrim;
    if (player->armour != 0 || D_801D2068.status.armour != 0) {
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
        if (D_801D2068.status.armour != 0) {
            r = lerp12(r, 0xFF, D_801D2068.status.armour << 9);
            g = lerp12(g, 0xFF, D_801D2068.status.armour << 9);
            b = D_801D2068.status.armour << 5;
            D_801D2068.status.armour--;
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
            n = D_80080D38[player->health][i];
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

    func_800547B0(0x124, 0x22, gEnemiesLeft, 0x600, 0x280, (int)D_800A2A30, (int)D_800A2A3C);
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

    c0[0] = lerp12(0xC0, 0x10, D_801D2068.status.pulse);
    c0[1] = lerp12(0xC0, 0x10, D_801D2068.status.pulse);
    c0[2] = lerp12(0xFF, 0xC0, D_801D2068.status.pulse);
    c1[0] = lerp12(0x10, 0xC0, D_801D2068.status.pulse);
    c1[1] = lerp12(0x10, 0xC0, D_801D2068.status.pulse);
    c1[2] = lerp12(0xC0, 0xFF, D_801D2068.status.pulse);
    func_800546EC(0xA0, 0x22, D_801D2068.score, 0x600, 0x4B0, (int)c0, (int)c1, 8);

    p = gNextPrim;
    if (D_801D2068.history.count == 0) {
        return;
    }
    i = D_801D2068.history.count;
    if (i >= 6) {
        i = 5;
    }
    idx = D_801D2068.history.idx;
    if (i != 0) {
        do {
            a = D_80080CD8[idx];
            s = (D_800854C0[(a + 0x200) & 0xFFF] * 5) >> 10;
            c = (D_800854C0[(a + 0x600) & 0xFFF] * 5) >> 10;
            if (D_801D2068.history.log[idx][1] != 0) {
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
            n = D_801D2068.history.log[idx][0] % 11;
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
