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

extern char gDidWellText[];
extern char gEnterNameText[];
extern SVECTOR gPickedLettersOffset;
extern SVECTOR gPickedLettersUnusedVec;
extern s16 gNameEntryFootstep;
extern char gDefaultName[];
extern s16 gSpotY;
s16 drawCharacter(void *obj, void *model, s16 fade, s32 shadow, Anim *animp);

/* Not volatile here, unlike in high_score.c (docs/tu-map.md). */
extern struct Task *gNameEntryTask;

INCLUDE_RODATA("asm/dh1/nonmatchings/ui/name_entry", gDidWellText);

INCLUDE_RODATA("asm/dh1/nonmatchings/ui/name_entry", gEnterNameText);

void drawPickedLetters(void) {
    NameEntry *v = (NameEntry *)gCurTask->vals;
    SVECTOR rot;
    SVECTOR p1;
    SVECTOR off = gPickedLettersOffset;
    SVECTOR unused = gPickedLettersUnusedVec;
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
    transformPoint(&rot, &off, &gStageCenter, &gTempPos);
    gTempPos2.vx = 0;
    gTempPos2.vz = 0;
    gTempPos2.vy = v->playerTurn + rot.vy;
    dist = getSpotBrightness(&gTempPos);
    if (dist < 0xC00) {
        dist = 0xC00;
    }
    r = drawCharacter(&gTempPos, &gTempPos2, dist, 0, &v->playerAnim);
    if (gOtz > 8 && r >= 8) {
        u32 *ot = gCurOt + gOtz;
        if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
            AddPrims(ot, gBodyOt + 0x14, gBodyOt);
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
        transformPoint(&rot, &off, &gStageCenter, &p1);
        gTempPos.vx = 0;
        gTempPos.vy = 0;
        gTempPos.vz = v->picked[i].dist;
        gTempPos2.vx = 0;
        gTempPos2.vz = 0;
        gTempPos2.vy = v->picked[i].angle;
        transformPoint(&gTempPos2, &gTempPos, &gStageCenter, &p2);
        v->picked[i].dist = stepTowards(v->picked[i].dist, v->pickedRadius, 0x28);
        v->picked[i].angle = stepAngleTowards(v->picked[i].angle, rot.vy, 0x20);
        if (v->state == 2) {
            gTempPos2.vy = rot.vy + 0x800;
        } else {
            gTempPos2.vy = angleXZ(&p1, &p2);
        }
        if (distanceXZ(&p1, &p2) > 10) {
            changeAnim(&v->pickedAnims[i], 7, randomAnimTime(7), ((s16)randRange(0x14) + 0x52) * 3, 8);
        } else {
            gTempPos2.vy = rot.vy + 0x800;
            setAnim(&v->pickedAnims[i], 0, 0, 0, 8);
        }
        a = &v->pickedAnims[i];
        advanceAnim(a);
        gTempPos2.vy = v->pickedFacing[i] = stepAngleTowards(v->pickedFacing[i], gTempPos2.vy, 0xA0);
        dist = fade;
        setAnimLook(a, ((u8)v->name[i] - 0x41) % gLookCount);
        r = drawCharacter(&p2, &gTempPos2, dist, 0, a);
        if (gOtz > 8 && r >= 8) {
            u32 *ot = gCurOt + gOtz;
            if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                AddPrims(ot, gBodyOt + 0x14, gBodyOt);
            }
        }
        drawHeldLetter(&p2, (u8)v->name[i], 0x400, gStageCenterDepth, 0);
    }
}

INCLUDE_SDATA("asm/dh1/nonmatchings/ui/name_entry", gPickedLettersOffset);

INCLUDE_SDATA("asm/dh1/nonmatchings/ui/name_entry", gPickedLettersUnusedVec);

void setOrbitCamera(s16 angle, s16 height) {
    gTempPos.vx = 0;
    gTempPos.vz = 0;
    gTempPos.vy = angle;
    gTempPos2.vx = 0;
    gTempPos2.vz = -0x1130;
    gTempPos2.vy = height;
    transformPoint(&gTempPos, &gTempPos2, &gStageCenter, &gCameraPos);
    lookAtAngles(&gStageCenter, &gCameraPos, &gCameraRot);
    if (height > 1500) {
        height = 1500;
    }
    gCameraRot.vx -= lerp12(-0x80, 0x1B8, height);
    SetGeomOffset(gScreenWidth / 2, gScreenHeight / 2);
    SetFogNear(0x7D00, 0x100);
    SetGeomScreen(0x100);
    gProjDist = 0x100;
    updateViewMatrix();
    gCameraRot.vy = -gCameraRot.vy;
}

void nameEntryTask(void) {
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
        gNameEntryTask = NULL;
        gCurTask->func = highScoreInitTask;
        return;
    }
    drawNumber(0xA0, 0x40, d->timer / 90, 0x800, 0x400, gColorRed, gColorDarkRed);
    tp = &gNameEntryTask;
    *tp = gCurTask;
    if (gPadPressed[0] & 0x800) {
        if (d->state == 1) {
            d->state = 0;
            i = 25;
            do {
                d->taken[i] = 0;
            } while (i-- != 0);
            gNameEntryTask = NULL;
        } else if (d->state == 2) {
            *tp = NULL;
            gCurTask->func = highScoreInitTask;
            return;
        } else {
            d->pickedRadius = -0x12C0;
            d->state = 2;
            setAnim(&d->letterAnim, 4, randomAnimTime(4), 0xF6, 8);
            if (d->length != 0) {
                d->name[d->length] = '\0';
                insertScore((ScoreTable *)&gSaveData->players[gSaveData->currentPlayer].scores, d->score, d->name);
            } else {
                insertScore((ScoreTable *)&gSaveData->players[gSaveData->currentPlayer].scores, d->score, gDefaultName);
            }
            sound[0] = 0x28;
            sound[1] = 0x3FFF;
            sound[2] = 0;
            sound[3] = 0x400;
            sound[4] = 0;
            sound[5] = 1;
            sound[3] = gCheatVoicePitch + 0x400;
            playSound(sound);
        }
    }
    if (d->state == 1) {
        drawText(0xA0, 0x78, gDidWellText, 0x753, 0x708, gColorWhite, gColorRed);
        if (d->introTimer-- < 0) {
            d->state = 0;
            setAnim(&d->letterAnim, 0x16, 0, 0, 8);
            setAnim(&d->letterAnim, 0x26, 0, 0, 8);
        }
    } else if (d->state == 2) {
        d->wheelRadius += 0x20;
        if (d->wheelRadius > 0x12C0) {
            gNameEntryTask = NULL;
            gCurTask->func = highScoreInitTask;
        }
    } else {
        drawText(0xA0, 0x1E, gEnterNameText, 0x753, 0x400, gColorWhite, gColorRed);
    }
    advanceAnim(&d->letterAnim);
    rot.vx = 0;
    rot.vz = 0;
    moving = 0;
    if (gPadMapped[0] & 0x8000) {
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
    } else if (gPadMapped[0] & 0x2000) {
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
        u16 *fp = (u16 *)gAnims[(&d->playerAnim)->id].p;

        switch (gNameEntryFootstep) {
        case 0:
            if (fp[10] < (&d->playerAnim)->time) {
                sound[0] = 0x21;
                sound[1] = 0x800;
                sound[2] = -0x400;
                sound[3] = 0x400;
                sound[4] = 0;
                sound[5] = 0;
                playSound(sound);
                gNameEntryFootstep = 1;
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
                playSound(sound);
                gNameEntryFootstep = 0;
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
    setOrbitCamera(d->camAngle, d->camHeight);
    gStageCenterDepth = RotTransPers(&gStageCenter, (s32 *)&v, &gGteP, &gGteFlag);
    drawSpotlitFloor();
    drawPickedLetters();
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
            transformPoint(&rot, &pos, &gStageCenter, &v);
            z = getSpotBrightness(&v);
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
            setAnimLook(&d->letterAnim, i % gLookCount);
            r = drawCharacter(&v, &rot, z, 0, &d->letterAnim);
            if (gOtz >= 9 && r >= 8) {
                ot = &gCurOt[gOtz];
                if (ot >= gCurOt && ot < &gCurOt[0x9FF]) {
                    AddPrims(ot, gBodyOt + 0x14, gBodyOt);
                }
                on = sel == i;
                drawHeldLetter(&v, i + 0x41, d->letterScale[i], gStageCenterDepth, -on);
            }
            if (d->nodding[i] != 0) {
                d->letterTime[i] = stepTowards(d->letterTime[i], getAnimEnd((&d->letterAnim)->id) / 2, 0x300);
                if (d->letterTime[i] == getAnimEnd((&d->letterAnim)->id) / 2) {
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
            createFallingLetter(sel, 0);
            d->length++;
            sound[0] = 6;
            sound[1] = 0x3FFF;
            sound[2] = 0x400;
            sound[3] = 0x400;
            sound[4] = 0;
            sound[5] = 0;
            playSound(sound);
        }
    }
    if ((gPadPressed[0] & 0x20) || (gPadPressed[0] & 0x10)) {
        if (d->length != 0) {
            n = --d->length;
            createLeavingLetter(d->name[n], d->picked[n].dist, d->picked[n].angle);
            sound[0] = (s16)randRange(3) + 0x29;
            sound[1] = 0x3FFF;
            sound[2] = 0x400;
            sound[3] = (s16)randRange(0xC0) + 0x3A0;
            sound[4] = 0;
            sound[5] = 0;
            playSound(sound);
        }
    }
}

s16 gNameEntryFootstep = 0;

INCLUDE_SDATA("asm/dh1/nonmatchings/ui/name_entry", gDefaultName);

typedef struct {
    s16 dist;
    s16 angle;
    s16 distSpeed;
    s16 angleSpeed;
    s16 targetDist;
    s16 targetAngleSpeed;
    s16 timer;
} OrbitCenter;

void spotlightTask(void) {
    OrbitCenter *p = (OrbitCenter *)gCurTask->vals;
    SVECTOR v;
    SVECTOR rot;

    v.vz = p->dist;
    v.vy = 0;
    v.vx = 0;
    rot.vy = p->angle;
    rot.vx = 0;
    rot.vz = 0;
    transformPoint(&rot, &v, &gStageCenter, (SVECTOR *)&gSpotX);
    SetRotMatrix(&gViewMatrix);
    SetTransMatrix(&gViewMatrix);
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

void spotlightInitTask(void) {
    OrbitCenter *p = (OrbitCenter *)gCurTask->vals;

    p->dist = 0;
    p->targetDist = 0x500;
    p->distSpeed = 0;
    p->angleSpeed = 0x20;
    p->timer = randRange(0x20);
    gCurTask->func = spotlightTask;
}

void resetSpotlight(void) {
    gSpotX = 0;
    gSpotY = 0;
    gSpotZ = 0;
}

void nameEntryInitTask(void) {
    NameEntry *d = (NameEntry *)gCurTask->vals;
    s16 i;
    s16 found;

    *(s16 *)((u8 *)d + 0x320) = 3600; /* timer; the plain field does not match */
    gNameEntryTask = gCurTask;
    createTask(spotlightInitTask, 3, 0xE);
    initAnim(&d->letterAnim);
    setAnimLook(&d->letterAnim, 1);
    setAnim(&d->letterAnim, 0x16, 0, 0, 8);
    setAnim(&d->letterAnim, 0x26, 0, 0, 8);
    i = 7;
    do {
        initAnim(&d->pickedAnims[i]);
        setAnimLook(&d->pickedAnims[i], 1);
        setAnim(&d->pickedAnims[i], 0x16, 0, 0xF6, 8);
        setAnim(&d->letterAnim, 0x26, 0, 0, 8);
    } while (i--);
    initAnim(&d->playerAnim);
    setAnimLook(&d->playerAnim, 0);
    setAnim(&d->playerAnim, 4, randomAnimTime(4), 0xF6, 8);
    d->playerTurn = -0x80;
    d->camAngle = 0x800;
    d->playerAngle = 0x800;
    d->pickedRadius = -0xA8C;
    d->unk31E = 0x5D0;
    d->score = gGameState.score;
    d->length = 0;
    d->wheelRadius = 0x780;
    d->turnSpeed = 0;
    d->state = 1;
    d->letterCount = 26;
    d->introTimer = 60;
    found = insertScore((ScoreTable *)((u8 *)&gSaveData->players[gSaveData->currentPlayer] + 0x20), d->score, NULL);
    if (found) {
        i = 25;
        do {
            d->taken[i] = 0xFF;
            d->letterTime[i] = 0;
            d->nodding[i] = 0;
            createFallingLetter(i, i * 3);
        } while (i--);
        nameEntryTask();
        gCurTask->func = nameEntryTask;
    } else {
        highScoreInitTask();
        gCurTask->func = highScoreInitTask;
    }
}
