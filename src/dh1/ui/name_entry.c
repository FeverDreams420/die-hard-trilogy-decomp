#include "common.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "task.h"
#include "dh1/menu.h"
#include "dh1/object.h"
#include "dh1/psyq.h"
#include "dh1/vec.h"
#include "dh1/actor/enemy.h"
#include "dh1/effect/effect.h"
#include "dh1/engine/sound.h"
#include "dh1/engine/task.h"
#include "dh1/gfx/camera.h"
#include "dh1/gfx/draw.h"
#include "dh1/gfx/gte.h"
#include "dh1/gfx/model.h"
#include "dh1/level/floor_intro.h"
#include "dh1/level/level_load.h"
#include "dh1/main.h"
#include "dh1/object/scenery.h"
#include "dh1/ui/high_score.h"
#include "dh1/ui/hud.h"
#include "dh1/ui/menu.h"
#include "dh1/ui/name_entry.h"
#include "dh1/ui/radar.h"
#include "dh1/ui/text.h"
#include "dh1/ui/title.h"

extern char D_8007B4AC[];
extern char D_8007B4C0[];
extern SVECTOR D_800A2BC4;
extern SVECTOR D_800A2BCC;
extern s16 D_800A2BDC;
extern char D_800A2BE0[];
extern s16 D_800A3556;
s16 func_8002501C(void *obj, void *model, s16 fade, s32 shadow, Anim *animp);

/* Not volatile here, unlike in high_score.c (docs/tu-map.md). */
extern struct Task *D_801F7D74;

INCLUDE_RODATA("asm/dh1/nonmatchings/ui/name_entry", D_8007B4AC);

INCLUDE_RODATA("asm/dh1/nonmatchings/ui/name_entry", D_8007B4C0);

void func_80062A78(void) {
    NameEntry *v = (NameEntry *)gCurTask->vals;
    SVECTOR rot;
    SVECTOR p1;
    SVECTOR off = D_800A2BC4;
    SVECTOR unused = D_800A2BCC;
    SVECTOR p2;
    s16 fade;
    s16 dist;
    s16 r;
    s16 i;
    Anim *a;

    rot.vx = 0;
    rot.vz = 0;
    rot.vy = v->playerAngle;
    off.vz = -0xC4E;
    func_80043E14(&rot, &off, &D_800A2F04, &D_800A34B4);
    D_800A3544.vx = 0;
    D_800A3544.vz = 0;
    D_800A3544.vy = v->playerTurn + rot.vy;
    dist = func_80061A58(&D_800A34B4);
    if (dist < 0xC00) {
        dist = 0xC00;
    }
    r = func_8002501C(&D_800A34B4, &D_800A3544, dist, 0, &v->playerAnim);
    if (D_800A326C > 8 && r >= 8) {
        u32 *ot = gCurOt + D_800A326C;
        if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
            AddPrims(ot, D_800A2FAC + 0x14, D_800A2FAC);
        }
    }
    off.vz = -0xA8C;
    if (v->pickedRadius > 0x10C0) {
        fade = 0x1000 - (v->wheelRadius - 0x10C0) * 8;
        if (fade > 0x1000) {
            fade = 0x1000;
        }
    } else {
        fade = 0x1000;
    }
    i = v->length;
    while (i--) {
        rot.vy += 100;
        func_80043E14(&rot, &off, &D_800A2F04, &p1);
        D_800A34B4.vx = 0;
        D_800A34B4.vy = 0;
        D_800A34B4.vz = v->picked[i].dist;
        D_800A3544.vx = 0;
        D_800A3544.vz = 0;
        D_800A3544.vy = v->picked[i].angle;
        func_80043E14(&D_800A3544, &D_800A34B4, &D_800A2F04, &p2);
        v->picked[i].dist = stepTowards(v->picked[i].dist, v->pickedRadius, 0x28);
        v->picked[i].angle = stepAngleTowards(v->picked[i].angle, rot.vy, 0x20);
        if (v->state == 2) {
            D_800A3544.vy = rot.vy + 0x800;
        } else {
            D_800A3544.vy = angleXZ(&p1, &p2);
        }
        if (distanceXZ(&p1, &p2) > 10) {
            changeAnim(&v->pickedAnims[i], 7, func_80024D64(7), ((s16)randRange(0x14) + 0x52) * 3, 8);
        } else {
            D_800A3544.vy = rot.vy + 0x800;
            setAnim(&v->pickedAnims[i], 0, 0, 0, 8);
        }
        a = &v->pickedAnims[i];
        advanceAnim(a);
        D_800A3544.vy = v->pickedFacing[i] = stepAngleTowards(v->pickedFacing[i], D_800A3544.vy, 0xA0);
        dist = fade;
        func_80024B28(a, ((u8)v->name[i] - 0x41) % D_800A324C);
        r = func_8002501C(&p2, &D_800A3544, dist, 0, a);
        if (D_800A326C > 8 && r >= 8) {
            u32 *ot = gCurOt + D_800A326C;
            if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                AddPrims(ot, D_800A2FAC + 0x14, D_800A2FAC);
            }
        }
        func_800620A8(&p2, (u8)v->name[i], 0x400, D_800A3344, 0);
    }
}

INCLUDE_SDATA("asm/dh1/nonmatchings/ui/name_entry", D_800A2BC4);

INCLUDE_SDATA("asm/dh1/nonmatchings/ui/name_entry", D_800A2BCC);

void func_80062F8C(s16 angle, s16 height) {
    D_800A34B4.vx = 0;
    D_800A34B4.vz = 0;
    D_800A34B4.vy = angle;
    D_800A3544.vx = 0;
    D_800A3544.vz = -0x1130;
    D_800A3544.vy = height;
    func_80043E14(&D_800A34B4, &D_800A3544, &D_800A2F04, &gCameraPos);
    func_80028E14(&D_800A2F04, &gCameraPos, &gCameraRot);
    if (height > 1500) {
        height = 1500;
    }
    gCameraRot.vx -= lerp12(-0x80, 0x1B8, height);
    func_80070FBC(D_800A3334 / 2, D_800A33C4 / 2);
    SetFogNear(0x7D00, 0x100);
    func_80070FDC(0x100);
    D_800A33B4 = 0x100;
    func_80021BE4();
    gCameraRot.vy = -gCameraRot.vy;
}

void func_800630D0(void) {
    s16 on;
    SVECTOR rot;
    SVECTOR pos = { 0, 0, 0x780, 0 };
    SVECTOR v;
    SVECTOR selPos;
    s32 sound[6];
    s16 selAngle;
    NameEntry *d;
    Anim *walk;
    s16 sel;
    s16 i;
    s16 n;
    s16 scale;
    s16 z;
    s16 moving;
    s16 r;
    s16 delta;
    s32 adelta;
    s16 step;
    u32 *ot;
    struct Task **tp;

    d = (NameEntry *)gCurTask->vals;
    selAngle = 0;
    sel = -1;
    d->timer -= 2;
    if (d->timer < 0) {
        D_801F7D74 = NULL;
        gCurTask->func = func_800619C8;
        return;
    }
    drawNumber(0xA0, 0x40, d->timer / 90, 0x800, 0x400, D_800A2A3C, D_800A2A40);
    tp = &D_801F7D74;
    *tp = gCurTask;
    if (gPadPressed[0] & 0x800) {
        if (d->state == 1) {
            d->state = 0;
            i = 25;
            do {
                d->taken[i] = 0;
            } while (i-- != 0);
            D_801F7D74 = NULL;
        } else if (d->state == 2) {
            *tp = NULL;
            gCurTask->func = func_800619C8;
            return;
        } else {
            d->pickedRadius = -0x12C0;
            d->state = 2;
            setAnim(&d->letterAnim, 4, func_80024D64(4), 0xF6, 8);
            if (d->length != 0) {
                d->name[d->length] = '\0';
                func_80060C3C((ScoreTable *)&D_800A350C->players[D_800A350C->currentPlayer].scores, d->score, d->name);
            } else {
                func_80060C3C((ScoreTable *)&D_800A350C->players[D_800A350C->currentPlayer].scores, d->score, D_800A2BE0);
            }
            sound[0] = 0x28;
            sound[1] = 0x3FFF;
            sound[2] = 0;
            sound[3] = 0x400;
            sound[4] = 0;
            sound[5] = 1;
            sound[3] = D_801C1EF6 + 0x400;
            func_8004FB78(sound);
        }
    }
    if (d->state == 1) {
        drawText(0xA0, 0x78, D_8007B4AC, 0x753, 0x708, D_800A2A30, D_800A2A3C);
        if (d->introTimer-- < 0) {
            d->state = 0;
            setAnim(&d->letterAnim, 0x16, 0, 0, 8);
            setAnim(&d->letterAnim, 0x26, 0, 0, 8);
        }
    } else if (d->state == 2) {
        d->wheelRadius += 0x20;
        if (d->wheelRadius > 0x12C0) {
            D_801F7D74 = NULL;
            gCurTask->func = func_800619C8;
        }
    } else {
        drawText(0xA0, 0x1E, D_8007B4C0, 0x753, 0x400, D_800A2A30, D_800A2A3C);
    }
    advanceAnim(&d->letterAnim);
    rot.vx = 0;
    rot.vz = 0;
    moving = 0;
    if (D_800A32AC[0] & 0x8000) {
        moving = -1;
        if (d->turnSpeed < 6) {
            d->turnSpeed = 6;
        } else {
            d->turnSpeed = stepTowards(d->turnSpeed, 0x20, 4);
        }
        advanceAnim(&d->playerAnim);
        advanceAnim(&d->anim2);
        d->playerAngle += d->turnSpeed;
        d->playerTurn = stepAngleTowards(d->playerTurn, 0xD90, 0x80);
        changeAnim(&d->playerAnim, 7, 0, 0xF6, 8);
    } else if (D_800A32AC[0] & 0x2000) {
        moving = -1;
        if (d->turnSpeed > -6) {
            d->turnSpeed = -6;
        } else {
            d->turnSpeed = stepTowards(d->turnSpeed, -0x20, 4);
        }
        d->playerAngle += d->turnSpeed;
        advanceAnim(&d->playerAnim);
        advanceAnim(&d->anim2);
        d->playerTurn = stepAngleTowards(d->playerTurn, 0x270, 0x80);
        changeAnim(&d->playerAnim, 7, 0, 0xF6, 8);
    } else {
        d->turnSpeed = stepTowards(d->turnSpeed, 0, 8);
        d->playerAngle += d->turnSpeed;
        d->playerTurn = stepAngleTowards(d->playerTurn, -0x80, 0x80);
        changeAnim(&d->playerAnim, 8, 0, 0, 8);
        advanceAnim(&d->playerAnim);
    }
    if (moving) {
        u16 *fp = (u16 *)D_800A353C[(&d->playerAnim)->id].p;

        switch (D_800A2BDC) {
        case 0:
            if (fp[10] < (&d->playerAnim)->time) {
                sound[0] = 0x21;
                sound[1] = 0x800;
                sound[2] = -0x400;
                sound[3] = 0x400;
                sound[4] = 0;
                sound[5] = 0;
                func_8004FB78(sound);
                D_800A2BDC = 1;
            }
            break;
        case 1:
            if ((&d->playerAnim)->time < fp[10]) {
                sound[0] = 0x21;
                sound[1] = 0x800;
                sound[2] = 0x400;
                sound[3] = 0x400;
                sound[4] = 0;
                sound[5] = 0;
                func_8004FB78(sound);
                D_800A2BDC = 0;
            }
        }
    }
    d->camHeight = stepTowards(d->camHeight, 0x800, 0x40);
    delta = (s32)(((u16)d->camAngle - (u16)d->playerAngle - d->length * 50) << 20) >> 20;
    if (delta != 0) {
        step = delta >> 3;
        if (step == 0) {
            step = delta < 0 ? -1 : 0;
            if (delta >= 2) {
                step = 1;
            }
        }
        d->camAngle -= step;
    }
    func_80062F8C(d->camAngle, d->camHeight);
    D_800A3344 = RotTransPers(&D_800A2F04, (s32 *)&v, &D_800A2EFC, &D_800A3394);
    func_800627B8();
    func_80062A78();
    pos.vz = d->wheelRadius;
    pos.vy = 0;
    if (d->wheelRadius > 0x10C0) {
        scale = 0x1000 - (d->wheelRadius - 0x10C0) * 8;
        if (scale > 0x1000) {
            scale = 0x1000;
        }
    } else {
        scale = 0x1000;
    }
    i = 25;
    do {
        if (d->taken[i] == 0) {
            rot.vy = -i * 0x9D;
            func_80043E14(&rot, &pos, &D_800A2F04, &v);
            z = func_80061A58(&v);
            if (z < 0x800) {
                z = 0x800;
            }
            z = (z * scale) >> 12;
            if (d->state == 0) {
                (&d->letterAnim)->time = d->letterTime[i];
            }
            adelta = (s32)(((u16)rot.vy - (u16)d->playerAngle + 0x800) << 20) >> 20;
            if (adelta < 0) {
                adelta = -adelta;
            }
            if (adelta < 0x4E) {
                d->nodding[i] = 0xFF;
                sel = i;
                selAngle = rot.vy;
                selPos.vx = v.vx;
                selPos.vy = v.vy;
                selPos.vz = v.vz;
            }
            func_80024B28(&d->letterAnim, i % D_800A324C);
            r = func_8002501C(&v, &rot, z, 0, &d->letterAnim);
            if (D_800A326C >= 9 && r >= 8) {
                ot = &gCurOt[D_800A326C];
                if (ot >= gCurOt && ot < &gCurOt[0x9FF]) {
                    AddPrims(ot, D_800A2FAC + 0x14, D_800A2FAC);
                }
                on = sel == i;
                func_800620A8(&v, i + 0x41, d->letterScale[i], D_800A3344, -on);
            }
            if (d->nodding[i] != 0) {
                d->letterTime[i] = stepTowards(d->letterTime[i], func_80061A30((&d->letterAnim)->id) / 2, 0x300);
                if (d->letterTime[i] == func_80061A30((&d->letterAnim)->id) / 2) {
                    d->nodding[i] = 0;
                }
            } else {
                d->letterTime[i] = stepTowards(d->letterTime[i], 0, 0x200);
            }
        }
    } while (i-- != 0);
    if ((gPadPressed[0] & 0x40) && d->state != 2) {
        d->state = 0;
        if (sel != -1 && d->length != 8) {
            d->name[d->length] = sel + 'A';
            d->pickedFacing[d->length] = selAngle;
            d->taken[sel] = 0xFF;
            d->nodding[sel] = 0;
            d->letterTime[sel] = 0;
            d->picked[d->length].angle = selAngle + 0x800;
            d->picked[d->length].dist = -0x780;
            func_80061C90(sel, 0);
            d->length++;
            sound[0] = 6;
            sound[1] = 0x3FFF;
            sound[2] = 0x400;
            sound[3] = 0x400;
            sound[4] = 0;
            sound[5] = 0;
            func_8004FB78(sound);
        }
    }
    if ((gPadPressed[0] & 0x20) || (gPadPressed[0] & 0x10)) {
        if (d->length != 0) {
            n = --d->length;
            func_80061FF4(d->name[n], d->picked[n].dist, d->picked[n].angle);
            sound[0] = (s16)randRange(3) + 0x29;
            sound[1] = 0x3FFF;
            sound[2] = 0x400;
            sound[3] = (s16)randRange(0xC0) + 0x3A0;
            sound[4] = 0;
            sound[5] = 0;
            func_8004FB78(sound);
        }
    }
}

s16 D_800A2BDC = 0;

INCLUDE_SDATA("asm/dh1/nonmatchings/ui/name_entry", D_800A2BE0);

typedef struct {
    s16 dist;
    s16 angle;
    s16 distSpeed;
    s16 angleSpeed;
    s16 targetDist;
    s16 targetAngleSpeed;
    s16 timer;
} OrbitCenter;

void func_80063C60(void) {
    OrbitCenter *p = (OrbitCenter *)gCurTask->vals;
    SVECTOR v;
    SVECTOR rot;

    v.vz = p->dist;
    v.vy = 0;
    v.vx = 0;
    rot.vy = p->angle;
    rot.vx = 0;
    rot.vz = 0;
    func_80043E14(&rot, &v, &D_800A2F04, (SVECTOR *)&D_800A3554);
    SetRotMatrix(&D_801C0B64);
    SetTransMatrix(&D_801C0B64);
    p->dist += p->distSpeed;
    p->angle += p->angleSpeed;
    if (p->timer-- < 0) {
        p->timer = randRange(0x20);
        p->targetAngleSpeed = randRange(0x80) - 0x40;
        p->targetDist = randRange(0xC4E);
    }
    p->angleSpeed = stepTowards(p->angleSpeed, p->targetAngleSpeed, 1);
    if (p->dist < p->targetDist) {
        p->distSpeed = stepTowards(p->distSpeed, 0x40, 2);
    } else {
        p->distSpeed = stepTowards(p->distSpeed, -0x40, 2);
    }
}

void func_80063D8C(void) {
    OrbitCenter *p = (OrbitCenter *)gCurTask->vals;

    p->dist = 0;
    p->targetDist = 0x500;
    p->distSpeed = 0;
    p->angleSpeed = 0x20;
    p->timer = randRange(0x20);
    gCurTask->func = func_80063C60;
}

void func_80063DEC(void) {
    D_800A3554 = 0;
    D_800A3556 = 0;
    D_800A3558 = 0;
}

void func_80063E0C(void) {
    NameEntry *d = (NameEntry *)gCurTask->vals;
    s16 i;
    s16 found;

    *(s16 *)((u8 *)d + 0x320) = 3600; /* timer; the plain field does not match */
    D_801F7D74 = gCurTask;
    createTask(func_80063D8C, 3, 0xE);
    func_80024D00(&d->letterAnim);
    func_80024B28(&d->letterAnim, 1);
    setAnim(&d->letterAnim, 0x16, 0, 0, 8);
    setAnim(&d->letterAnim, 0x26, 0, 0, 8);
    i = 7;
    do {
        func_80024D00(&d->pickedAnims[i]);
        func_80024B28(&d->pickedAnims[i], 1);
        setAnim(&d->pickedAnims[i], 0x16, 0, 0xF6, 8);
        setAnim(&d->letterAnim, 0x26, 0, 0, 8);
    } while (i--);
    func_80024D00(&d->playerAnim);
    func_80024B28(&d->playerAnim, 0);
    setAnim(&d->playerAnim, 4, func_80024D64(4), 0xF6, 8);
    d->playerTurn = -0x80;
    d->camAngle = 0x800;
    d->playerAngle = 0x800;
    d->pickedRadius = -0xA8C;
    d->unk31E = 0x5D0;
    d->score = D_801D2068.score;
    d->length = 0;
    d->wheelRadius = 0x780;
    d->turnSpeed = 0;
    d->state = 1;
    d->unk2E4 = 26;
    d->introTimer = 60;
    found = func_80060C3C((ScoreTable *)((u8 *)&D_800A350C->players[D_800A350C->currentPlayer] + 0x20), d->score, NULL);
    if (found) {
        i = 25;
        do {
            d->taken[i] = 0xFF;
            d->letterTime[i] = 0;
            d->nodding[i] = 0;
            func_80061C90(i, i * 3);
        } while (i--);
        func_800630D0();
        gCurTask->func = func_800630D0;
    } else {
        func_800619C8();
        gCurTask->func = func_800619C8;
    }
}
