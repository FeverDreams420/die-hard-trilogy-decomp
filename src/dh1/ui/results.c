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

extern char D_8007B41C[];
extern char D_8007B42C[];
extern SVECTOR D_800A2B74;
extern char D_800A2B8C[];
extern char D_800A2B9C[];
extern char D_800A2BA8[];
extern void *D_800A3154;

#ifdef NON_MATCHING
s16 func_8002501C(void *obj, void *model, s16 fade, s32 shadow, Anim *animp);
#endif

extern s16 func_8002501C(void *obj, void *model, s16 fade, s32 arg3, Anim *anim);

INCLUDE_RODATA("asm/dh1/nonmatchings/ui/results", D_8007B41C);

INCLUDE_RODATA("asm/dh1/nonmatchings/ui/results", D_8007B42C);

void func_8005E55C(void) {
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
                obj->unk1F8[i] += 0x20;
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
            z = func_8002501C(&pos, &obj->rot[i], fade, 0, &obj->anim[i]);
            if (D_800A326C > 8 && z > 7) {
                ot = gCurOt + D_800A326C;
                if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                    AddPrims(ot, D_800A2FAC + 0x14, D_800A2FAC);
                }
            }
        }
    } while (i-- != 0);
    if (alive == 0) {
        removeCurrentTask();
    }
}

INCLUDE_SDATA("asm/dh1/nonmatchings/ui/results", D_800A2B74);

INCLUDE_SDATA("asm/dh1/nonmatchings/ui/results", D_800A2B7C);

INCLUDE_SDATA("asm/dh1/nonmatchings/ui/results", D_800A2B80);

INCLUDE_SDATA("asm/dh1/nonmatchings/ui/results", D_800A2B84);

INCLUDE_SDATA("asm/dh1/nonmatchings/ui/results", D_800A2B88);

void func_8005E91C(ResultsRow *obj, s16 idx, s16 arg2) {
    SVECTOR v = D_800A2B74;

    obj->pos[idx].vx = idx * 600 - 2100;
    obj->pos[idx].vy = 0;
    obj->pos[idx].vz = obj->z;
    obj->rot[idx].vx = 0;
    obj->rot[idx].vy = randRange(0x1000);
    obj->rot[idx].vz = 0;
    obj->state[idx] = 0;
    obj->walk[idx] = randRange(0x800);
    obj->unk1F8[idx] = 0;
    func_80043E14(&obj->rot[idx], &v, &obj->pos[idx], &obj->start[idx]);
    func_80024D00(&obj->anim[idx]);
    func_80024B28(&obj->anim[idx], arg2);
    setAnim(&obj->anim[idx], 7, func_80024D64(7), 0xF6, 8);
    obj->anim[idx].headTurn = 0;
    obj->anim[idx].flags = 0;
    obj->kind[idx] = arg2;
}

extern void func_8005E91C();

s32 func_8005EA78(s16 a, s16 b) {
    struct Task *task;
    ResultsRow *obj;
    s16 i;
    s16 n;

    task = createTask(func_8005E55C, 9, 0x218);
    i = 5;
    if (task != NULL) {
        obj = task->vals;
        obj->z = a;
        while (1) {
            func_8005E91C(obj, i, b);
            n = i--;
            if (n == 0) break;
        }
        obj->unk206 = 0;
        obj->unk204 = 0;
        return (s32)obj;
    }
    return 0;
}

void func_8005EB14(void) {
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
                setAnim(&item->anim[j], 7, func_80024D64(7), 0xF6, 8);
            }
        } while (j-- != 0);
    } while (i-- != 0);
}

void func_8005EBF4(s16 arg0) {
    s16 v = 600;
    s16 i = 2;
    ResultsScreen *obj = gCurTask->vals;

    do {
        obj->rows[i] = (ResultsRow *)func_8005EA78(v, arg0);
        v -= 600;
    } while (i--);
}

void func_8005EC74(void) {
    ResultsScreen *d = (ResultsScreen *)gCurTask->vals;

    d->camHeight = stepTowards(d->camHeight, 0xC00, 0x40);
    func_80062F8C(d->camAngle, d->camHeight);
    d->camAngle += 8;
    func_800627B8();
    func_8004983C();
    func_800544F8(160, 34, D_801D2068.score, 0x600, 1200, D_800A2A48, D_800A2A30, 8);
    if (D_800A2F54 == 6) {
        if (D_800A346C == 1 || D_800A346C == 5) {
            removeTasksByFlags(8);
            D_800A3114 = 2;
            gCurTask->func = func_80063E0C;
        } else {
            D_800A3114 = 0;
            D_800A2F54 = 7;
            func_80052E18(3);
        }
    }
}

void func_8005ED94(void) {
}

extern Color4 D_800A2B7C;
extern Color4 D_800A2B80;
extern Color4 D_800A2B84;
extern Color4 D_800A2B88;

void func_8005ED9C(ResultsScreen *p) {
    Color4 top = D_800A2B7C;
    Color4 bottom = D_800A2B80;
    Color4 top2 = D_800A2B84;
    Color4 bottom2 = D_800A2B88;
    s16 w;
    s16 h;
    s32 n;

    n = p->perPercent / 100;
    if (n < 10) {
        D_800A2B8C[1] = n + '0';
        D_800A2B8C[4] = '\0';
    } else {
        D_800A2B8C[1] = p->perPercent / 1000 + '0';
        D_800A2B8C[2] = p->perPercent / 100 % 10 + '0';
        D_800A2B8C[4] = '0';
        D_800A2B8C[5] = '\0';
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
            drawText(160, 96, D_800A2B8C, 0xEA6, 600, top.c, bottom.c);
        }
    } else {
        p->multiplierZoom = 0x100;
        drawText(160, 96, D_800A2B8C, 0xEA6, 600, top2.c, bottom2.c);
    }
    w = 0x75300 / p->multiplierZoom;
    h = 0x38400 / p->multiplierZoom;
    if (p->tally == 1) {
        drawText(160, 72, D_8007B41C, w, h, top.c, bottom.c);
        p->percentLeft = 100 - p->count;
    }
}

char D_800A2B8C[8] = "X100";

INCLUDE_SDATA("asm/dh1/nonmatchings/ui/results", D_800A2B94);

INCLUDE_SDATA("asm/dh1/nonmatchings/ui/results", D_800A2B98);

void func_8005F098(ResultsScreen *p) {
    Color4 top = D_800A2B7C;
    Color4 bottom = D_800A2B80;
    Color4 unused0 = D_800A2B84;
    Color4 unused1 = D_800A2B88;
    s16 w;
    s16 h;

    if (p->multiplierZoom <= 0x300) {
        p->multiplierZoom += 0x20;
        w = 0x75300 / p->multiplierZoom;
        h = 0x38400 / p->multiplierZoom;
        if (p->prevTally == 1) {
            drawText(160, 72, D_8007B41C, w, h, top.c, bottom.c);
        }
    }
}

void func_8005F1F0(ResultsScreen *obj) {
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
            func_8004FB78(params);
            params[0] = 0x11;
            params[1] = 0x17D0;
            params[2] = ((s16)randRange(5) << 10) - 0x800;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            func_8004FB78(params);
            sub->state[idx] = 3;
            sub->unk1F8[idx] = 0x800;
            sub->vel[idx].vx = randRange(0x40) - 0x20;
            sub->vel[idx].vz = randRange(0x40) - 0x20;
            sub->vel[idx].vy = 0xC0;
            setAnim(&sub->anim[idx], 0x1C, 0, 0xF6, 8);
            sub->anim[idx].flags = 1;
            func_80060A80(&sub->pos[idx], 0, 0);
        }
        obj->unk40 = 0;
        obj->count++;
    }
}

extern Color4 D_800A2B94;
extern Color4 D_800A2B98;

void func_8005F438(ResultsScreen *p) {
    Color4 top = D_800A2B94;
    Color4 bottom = D_800A2B98;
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
            func_8004FB78(params);
        }
    } else {
        p->multiplierZoom = 0x100;
    }
    w = 0x271000 / p->percentZoom;
    h = 0xAF000 / p->percentZoom;
    drawNumber(0xA0, 0x8C, p->percentLeft, w, h, top.c, bottom.c);
    if (p->percentLeft == 100) {
        drawText(0x104, 0x8C, D_800A2B9C, w / 3, h / 2, top.c, bottom.c);
    } else {
        drawText(0xF0, 0x8C, D_800A2B9C, w / 3, h / 2, top.c, bottom.c);
    }
}

INCLUDE_SDATA("asm/dh1/nonmatchings/ui/results", D_800A2B9C);

INCLUDE_SDATA("asm/dh1/nonmatchings/ui/results", D_800A2BA0);

INCLUDE_SDATA("asm/dh1/nonmatchings/ui/results", D_800A2BA4);

INCLUDE_SDATA("asm/dh1/nonmatchings/ui/results", D_800A2BA8);

void func_8005F688(ResultsScreen *p) {
    Color4 top = D_800A2B94;
    Color4 bottom = D_800A2B98;

    if (p->percentZoom >= 0x30) {
        p->percentZoom -= 0x10;
        if (p->percentZoom >= 0x30) {
            drawNumber(160, 140, p->percentLeft, 0x271000 / p->percentZoom, 0xAF000 / p->percentZoom, top.c, bottom.c);
        }
    }
}

extern Color4 D_800A2BA0;
extern Color4 D_800A2BA4;

void func_8005F790(ResultsScreen *p) {
    Color4 top1 = D_800A2BA0;
    Color4 bottom1 = D_800A2BA4;
    Color4 top2 = D_800A2B84;
    Color4 bottom2 = D_800A2B88;

    drawText(83, 198, D_800A2BA8, 0xC00, 1200, top1.c, bottom1.c);
    drawNumber(237, 198, p->bonus, 0xC00, 1200, top2.c, bottom2.c);
}

void func_8005F880(ResultsScreen *arg0) {
    if (arg0->bonus != 0) {
        if (arg0->bonus < arg0->bonusStep) {
            func_80049820(arg0->bonus);
            arg0->bonus = 0;
        } else {
            func_80049820(arg0->bonusStep);
            arg0->bonus -= arg0->bonusStep;
        }
    }
}

void func_8005F8F0(ResultsScreen *obj) {
    obj->bonus = obj->percentLeft * obj->perPercent;
    obj->bonusStep = obj->bonus >> 6;
    if (obj->bonusStep == 0) {
        obj->bonusStep = 1;
    }
}

void func_8005F92C(void) {
    if (D_800A30DC & 8) {
        drawText(160, 226, D_8007B42C, 0x320, 0x12C, D_800A2A3C, D_800A2A30);
    }
}

extern Color4 D_800A2BB0;
extern Color4 D_800A2BB4;
extern Color4 D_800A2BB8;

void func_8005F98C(void) {
    ResultsScreen *self = (ResultsScreen *)gCurTask->vals;
    Color4 c0 = D_800A2BB0;
    Color4 c1 = D_800A2BB4;
    Color4 c2 = D_800A2BB8;
    Color4 c3 = D_800A2B80;
    Color4 c4 = D_800A2B94;
    Color4 c5 = D_800A2B98;
    s32 params[6];
    s16 s;
    func_80062F8C(self->camAngle, self->camHeight);
    self->camAngle += 8;
    func_800627B8();
    func_8004983C();
    func_800544F8(0xA0, 0x22, D_801D2068.score, 0x600, 0x4B0, D_800A2A48, D_800A2A30, 8);
    if (D_800A2F54 == 6) {
        func_8005F92C();
        if (*gPadPressed & 0x800) {
            D_801D2068.score = self->finalScore;
            D_801D2068.pendingScore = 0;
            func_8005EB14();
            gCurTask->func = func_8005EC74;
        }
    }
    switch (self->state) {
    case 4:
        self->multiplierZoom = 0x10;
        s = D_800854C0[((self->timer << 5) + 0x400) & 0xFFF];
        s = abs(s);
        c4.c[0] = lerp12(0xC8, c4.c[0], s);
        c4.c[1] = lerp12(0, c4.c[1], s);
        c4.c[2] = lerp12(0, c4.c[2], s);
        s = D_800854C0[((self->timer << 5) + 0x800) & 0xFFF];
        s = abs(s);
        c5.c[0] = lerp12(0xC8, c5.c[0], s);
        c5.c[1] = lerp12(0, c5.c[1], s);
        c5.c[2] = lerp12(0, c5.c[2], s);
        switch (D_800A346C) {
        case 5:
            drawText(0xA0, 0x44, "GAME COMPLETION", 0x5DC, 0x3E8, c3.c, c2.c);
            goto draw;
        case 0:
        case 4:
            drawText(0xA0, 0x44, "LEVEL COMPLETION", 0x5DC, 0x3E8, c3.c, c2.c);
        draw:
            drawText(0xA0, 0x78, D_800A2BA8, 0x1388, 0x960, c4.c, c5.c);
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
        func_8005ED9C(self);
        self->camHeight = stepTowards(self->camHeight, 0x400, 0x40);
        if (self->timer-- < 0) {
            self->state = 5;
            self->timer = 14;
            self->percentZoom = 0x30;
        }
        break;
    case 5:
        func_8005ED9C(self);
        func_8005F438(self);
        self->camHeight = stepTowards(self->camHeight, 0x400, 0x40);
        if (self->timer-- < 0) {
            self->knockDelay = 1;
            self->state = 1;
        }
        break;
    case 1:
        self->knockDelay--;
        self->camHeight = stepTowards(self->camHeight, 0x400, 0x40);
        func_8005F1F0(self);
        func_8005ED9C(self);
        func_8005F438(self);
        func_8005F8F0(self);
        func_8005F790(self);
        if (self->count == self->target) {
            self->state = 2;
            self->timer = 10;
        }
        break;
    case 2:
        func_8005ED9C(self);
        func_8005F438(self);
        func_8005F790(self);
        self->camHeight = stepTowards(self->camHeight, 0x400, 0x40);
        if (self->timer-- < 0) {
            func_8005EB14();
            self->knockDelay = 1;
            self->state = 3;
            self->timer = 10;
            self->count = 0;
            self->prevTally = self->tally;
            switch (self->tally) {
            case 0:
                func_8005EBF4(2);
                self->tally = 1;
                self->target = self->killPercent;
                break;
            case 1:
                if (self->percent2 != 0) {
                    func_8005EBF4(0);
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
        func_8005F098(self);
        func_8005F688(self);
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
            func_8004FB78(params);
            func_8005F880(self);
            func_8005F790(self);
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
                func_8004FB78(params);
                self->state = 0;
                self->timer = 10;
                self->multiplierZoom = 0x10;
                return;
            }
            gCurTask->func = func_8005EC74;
        }
        break;
    }
}

INCLUDE_SDATA("asm/dh1/nonmatchings/ui/results", D_800A2BB0);

INCLUDE_SDATA("asm/dh1/nonmatchings/ui/results", D_800A2BB4);

INCLUDE_SDATA("asm/dh1/nonmatchings/ui/results", D_800A2BB8);

void func_80060064(u8 shade) {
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

void func_80060168(void) {
    ScreenFade *obj = (ScreenFade *)gCurTask->vals;

    func_80060064(obj->level);
    obj->level -= 0x20;
    if (obj->level < 0) {
        removeCurrentTask();
    }
}

void func_800601C4(void) {
    ((ScreenFade *)gCurTask->vals)->level = 0xFF;
    gCurTask->func = func_80060168;
    func_80060168();
}

void func_80060200(void) {
    ScreenFade *data = (ScreenFade *)gCurTask->vals;
    TILE *tile = gNextPrim;
    s16 w, h;
    u32 *ot;

    data->level += 0x100;
    w = lerp12(0, D_800A3334 / 2, data->level);
    h = lerp12(0, D_800A33C4 / 2, data->level);
    tile->w = w * 2;
    tile->h = h * 2;
    tile->x0 = D_800A3334 / 2 - w;
    tile->y0 = D_800A33C4 / 2 - h;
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
        D_800A3114 = 2;
    }
}

void func_80060348(void) {
    ((ScreenFade *)gCurTask->vals)->level = 0;
    gCurTask->func = func_80060200;
}

void func_80060370(void) {
    ResultsScreen *obj = (ResultsScreen *)gCurTask->vals;

    D_800A2FEC = 0;
    createTask(func_8003E85C, 1, 0x2C);
    D_800A30EC = -1;
    D_800A305C[0] = 0;
    D_800A305C[1] = 0;
    func_80063DEC();
    obj->camHeight = 8000;
    obj->camAngle = 0;
    if (D_800A346C == 2) {
        createTask(func_80063D8C, 3, 0xE);
        D_800A3114 = 2;
        gCurTask->func = func_800619C8;
        return;
    }
    obj->knocked = 0;
    obj->timer = 50;
    if (D_800A34AC != 0) {
        obj->killPercent = 100 - (D_800A2EE8 * 100) / D_800A34AC;
    } else {
        obj->killPercent = 100;
    }
    obj->percent2 = 0;
    obj->unk40 = -1;
    obj->bonus = 0;
    obj->perPercent = ((s16)D_8007C268[D_800A307C].progress + 1) * 100;
    obj->finalScore = D_801D2068.score + D_801D2068.pendingScore;
    obj->finalScore += (100 - obj->killPercent) * obj->perPercent;
    obj->count = 0;
    obj->tally = 1;
    obj->unk2E = 1;
    obj->percentLeft = -1;
    obj->slot = -1;
    obj->target = obj->killPercent;
    obj->state = 4;
    func_8005EBF4(2);
    gCurTask->func = func_8005F98C;
    func_8005F98C();
}

/* Sixteen smoke sprites that spread out from pos. */
typedef struct {
    SVECTOR pos;
    s16 dist[16];
    s16 angle[16];
    s16 speed[16];
    s16 unk68[16]; /* only written */
    s16 size[16];
    s16 grow[16];
    s16 rot[16];
    s16 spin[16];
    s16 time;
    s16 pad10A;
    s16 unk10C; /* only written */
    u8 pad10E[0xA];
    s16 vx;
    s16 pad11A;
    s16 vz;
    s16 pad11E;
} SmokePuff;

void func_8006057C(void) {
    HalfUvFT4ClutTp *prim = gNextPrim;
    SmokePuff *obj = (SmokePuff *)gCurTask->vals;
    s32 end = D_800AA8EC[gFrameIndex].end;
    HalfUvFT4ClutTp *p;
    HalfUvFT4ClutTp *q;
    u8 *tex;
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

    obj->unk10C += 0x20;
    SetRotMatrix(&D_801C0B64);
    end -= 0x320;
    SetTransMatrix(&D_801C0B64);
    otz = RotTransPers(&obj->pos, (s32 *)sxy, &D_800A2EFC, &D_800A3394) >> 1;
    D_800A326C = otz;
    z = otz;
    if (sxy[0] >= -100 && sxy[0] <= 420) {
        obj->time += 0x20;
        if (obj->time > 0x280) {
            removeCurrentTask();
            return;
        }
        if (D_800A326C > 0x40 && D_800A326C < 0x9FF && !(D_800A3394 & 0xFFFFE000)) {
            D_800A326C -= 0x40;
            shade = 0x80;
            if (obj->time > 0x180) {
                shade = (u32)(0x280 - obj->time) >> 1;
            }
            i = 15;
            p = prim;
            do {
                size = (obj->size[i] * D_800A33B4) / z;
                x = (D_800854C0[obj->angle[i] & 0xFFF] * obj->dist[i] * 4) >> 16;
                y = (D_800854C0[(obj->angle[i] + 0x400) & 0xFFF] * obj->dist[i] * 4) >> 16;
                x = (x * D_800A33B4) / D_800A326C;
                y = (y * D_800A33B4) / D_800A326C;
                p->x0 = x + sxy[0];
                p->y0 = y + sxy[1];
                a = obj->rot[i];
                s = (D_800854C0[a & 0xFFF] * size) >> 12;
                c = (D_800854C0[(a + 0x400) & 0xFFF] * size) >> 12;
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
                    tex = D_800A3154;
                    p->uvc0 = *(u32 *)(tex + 0xCE4);
                    p->uvt1 = *(u32 *)(tex + 0xCF8);
                    p->uv2 = *(u16 *)(tex + 0xCEC);
                    *(s16 *)&p->uv3 = *(u16 *)(tex + 0xCF0);
                    setcode(p, 0x2C);
                    setlen(p, 9);
                    p->r0 = shade;
                    p->g0 = shade;
                    p->b0 = shade;
                    setSemiTrans(p, 1);
                    ot = gCurOt + D_800A326C;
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

void func_80060A80(SVECTOR *pos, s16 angle, s16 speed) {
    struct Task *t;
    SmokePuff *d;
    s16 i;

    if (D_800A2F0C == 11) {
        t = func_80021358(func_8006057C, 3, 0x120);
    } else {
        t = func_80021454(gCurTask, func_8006057C, 3, 0x120);
    }
    if (t != NULL) {
        d = (SmokePuff *)t->vals;
        d->time = 0;
        d->unk10C = 0x140;
        d->vx = (D_800854C0[angle & 0xFFF] * speed) >> 12;
        d->vz = (D_800854C0[(u16)(angle + 0x400) & 0xFFF] * speed) >> 12;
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
            d->unk68[i] = randRange(0x40) - 0x20;
            d->size[i] = randRange(0x30) + 0x20;
            d->grow[i] = randRange(2) + 1;
        } while (i--);
    }
}
