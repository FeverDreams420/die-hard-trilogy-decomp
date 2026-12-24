#include "common.h"
#include "psyq/libgte.h"
#include "psyq/strings.h"
#include "task.h"
#include "dh1/object.h"
#include "dh1/state.h"
#include "dh1/vec.h"
#include "dh1/actor/boss.h"
#include "dh1/actor/enemy.h"
#include "dh1/actor/spawn.h"
#include "dh1/engine/sound.h"
#include "dh1/engine/task.h"
#include "dh1/gfx/camera.h"
#include "dh1/gfx/gte.h"
#include "dh1/gfx/model.h"
#include "dh1/level/bomb.h"
#include "dh1/level/floor_intro.h"
#include "dh1/level/level_flow.h"
#include "dh1/level/level_load.h"
#include "dh1/main.h"
#include "dh1/object/level_object.h"
#include "dh1/ui/high_score.h"
#include "dh1/ui/hud.h"
#include "dh1/ui/menu.h"
#include "dh1/ui/results.h"
#include "dh1/ui/text.h"
#include "dh1/ui/title.h"

extern char D_800A2B5C[];
void func_8005E478(SVECTOR *pos);

void func_8005D9D4(s16 value, char *out) {
    char buf[20];
    s16 div = 10000;
    char *p = buf;
    s16 neg = 0;
    s16 i;
    s16 d;

    if (value < 0) {
        value = ABS(value);
        neg = -1;
    }
    for (i = 0; i < 5; i++) {
        d = value / div;
        *p++ = d + '0';
        value -= d * div;
        div /= 10;
    }
    *p = 0;
    for (i = 0; i < 4; i++) {
        if (buf[i] != '0') {
            break;
        }
        buf[i] = ' ';
    }
    if (neg) {
        *out = '-';
        strcpy(out + 1, buf);
    } else {
        strcpy(out, buf);
    }
}

/* The countdown at the end of a floor. node is where the bomb is. */
typedef struct {
    s16 state;
    s16 timer;
    s16 node;
    s16 fade;
} BombTimer;

void func_8005DB40(void) {
    BombTimer *self = (BombTimer *)gCurTask->vals;
    Actor *obj = (Actor *)D_801F7D44->vals;
    PlayerPlan *sub = &obj->plan.player;
    s32 params[6];
    s16 tmp;
    s16 w;
    s16 h;
    s16 t;
    s32 r;

    switch (self->state) {
    case 0:
        if (self->fade > 0) {
            self->fade -= 0x18;
            if (self->fade < 0) {
                self->fade = 0;
            }
            setCdVolume((s16)lerp12(0, D_800A350C->musicVolume * 4, self->fade), 0);
        }
        if (self->timer == 0x2B2) {
            playCdTrack(0x12);
            setCdVolume(D_800A350C->musicVolume * 4, 0);
        }
        tmp = lerp12(0, 0xAF0, (0x1F - (self->timer & 0x1F)) << 7);
        lerp12(0, 0xA00, (0x1F - (self->timer & 0x1F)) << 7);
        w = lerp12(0x4000, 0x600, (self->timer / 30) << 7);
        h = lerp12(0x1E00, 0x280, (self->timer / 30) << 7);
        func_800544A8(0xA0, D_800A33C4 - 0x20, "BOMB TRIGGERED", 0x600, 0x280, D_800A2A3C, D_800A2A30);
        func_80054940(0xA0, D_800A33C4 >> 1, (char *)(self->timer / 30 + 1), w, h, D_800A2A30, D_800A2A48);
        t = self->timer;
        if (t != 0) {
            self->timer = t - 1;
            if (D_800A32CC != 0) {
                if (D_801D2068.status.lives >= 0) {
                    self->state = 2;
                    self->timer = 150;
                } else {
                    self->timer = t;
                }
            }
            return;
        }
        D_800A3174 = 0;
        getPathNodePos(self->node, &obj->pos);
        obj->pos.vy = func_80023E80(obj, (s32 *)&tmp, (s32 *)&tmp);
        obj->rot.vx = 0;
        obj->rot.vy = angleXZ(&obj->pos, &gCameraPos);
        obj->rot.vz = 0;
        obj->localVel.vx = 0;
        obj->localVel.vy = 0;
        obj->localVel.vz = 0;
        sub->unk22 = 0x80;
        self->state = 1;
        self->timer = 30;
        D_800A32CC = -1;
        obj->pos.vy += 0x400;
        func_8005E478(&obj->pos);
        obj->pos.vy -= 0x400;
        return;
    case 1:
        D_800A2A1A = 0x14;
        drawText(0xA0, D_800A33C4 >> 1, "TOO LATE", 0x800, 0x400, D_800A2A3C, D_800A2A30);
        if (self->timer != 0) {
            if ((--self->timer & 7) == 0) {
                r = (s16)(randRange(3) - 1);
                params[0] = (s16)randRange(3) + 0x10;
                params[1] = 0x3FFF;
                params[2] = (s16)(r << 10);
                params[3] = 0x400;
                params[4] = 0;
                params[5] = 0;
                func_8004FB78(params);
            }
            return;
        }
        removeCurrentTask();
        D_800A34C4 = -1;
        D_801D2068.status.lives--;
        if (D_801F7D50.task != NULL) {
            obj = (Actor *)D_801F7D50.task->vals;
            D_801D2068.status.weapon = obj->weapon;
            D_801D2068.status.ammo = obj->ammo;
            D_801D2068.status.health = obj->health;
            D_801D2068.status.armour = obj->armour;
            D_801D2068.status.grenades[0] = obj->grenades[0];
            D_801D2068.status.grenades[1] = obj->grenades[1];
            D_801D2068.status.grenades[2] = obj->grenades[2];
        }
        func_80050738(D_800A339C);
        *(s32 *)((struct Task *)D_801F7D24)->vals = 0;
        func_80052E18(4);
        switch (D_800A307C) {
        case 3:
        case 8:
        case 13:
        case 18:
        case 22:
            D_800A2F2C = 0;
            D_800A2F74 = 0;
            D_800A307C++;
            break;
        default:
            D_800A2F2C -= D_800A34AC;
            D_800A2F74 -= D_800A2EE8;
            break;
        }
        break;
    case 2:
        drawText(0xA0, (D_800A33C4 >> 1) - 0x10, D_800A2B5C, 0x800, 0x400, D_800A2A38, D_800A2A30);
        drawText(0xA0, (D_800A33C4 >> 1) + 0x10, "COMPLETE", 0x800, 0x400, D_800A2A38, D_800A2A30);
        if (self->timer != 0) {
            self->timer--;
            return;
        }
        removeCurrentTask();
        *(s32 *)((struct Task *)D_801F7D24)->vals = 0;
        D_800A307C++;
        func_80050738(D_800A339C);
        if (D_800A307C >= 0x18) {
            D_800A346C = 5;
            D_800A319C = -1;
            D_800A307C = 0x17;
            func_80052E18(5);
            return;
        }
        func_80052E18(4);
        break;
    }
}

INCLUDE_SDATA("asm/dh1/nonmatchings/level/bomb", D_800A2B5C);

void func_8005E260(s16 arg0, s16 seconds) {
    struct Task *task;
    BombTimer *data;

    if (D_800A329C == 0) {
        task = createTask(func_8005DB40, 1, 8);
        if (task != NULL) {
            task->r = 0;
            task->g = 0x80;
            task->b = 0xFF;
            data = (BombTimer *)task->vals;
            data->state = 0;
            data->timer = seconds * 30 - 1;
            data->node = arg0;
            data->fade = 0x1000;
            D_800A32CC = 0;
        }
    }
}

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad6;
    s16 delay[12];
    s16 radius;
    s16 angle;
    s16 maxRadius;
} BlastRing;

void func_8005E300(void) {
    BlastRing *d = (BlastRing *)gCurTask->vals;
    SVECTOR v;
    s16 i;
    s16 a = d->angle;
    s16 r;
    s32 dx, dz;

    for (i = 0; i < 12; i++, a += 0x55) {
        if (d->delay[i] == 0) {
            r = d->radius; dx = D_800854C0[a & 0xFFF] * r; dz = D_800854C0[(u16)(a + 0x400) & 0xFFF] * r;
            v.vx = (dx >> 12) + d->x;
            v.vy = d->y + 0x200;
            v.vz = (dz >> 12) + d->z;
            func_80060A80(&v, a, 0xC0);
            d->delay[i] = 6;
        } else {
            d->delay[i]--;
        }
    }
    if ((d->radius += 0xC0) > d->maxRadius) {
        d->radius = d->maxRadius - 0x800;
        d->maxRadius -= 0x400;
        if (d->maxRadius < 0x800) {
            d->maxRadius = 0x800;
        }
    }
}

void func_8005E478(SVECTOR *pos) {
    SVECTOR *from = (SVECTOR *)D_801F7D44->vals;
    struct Task *task;
    BlastRing *data;
    s16 i;

    task = createTask(func_8005E300, 1, 0x304);
    if (task != NULL) {
        data = task->vals;
        data->x = pos->vx;
        data->y = pos->vy;
        data->z = pos->vz;
        data->radius = 0;
        data->angle = -angleXZ(from, &gCameraPos) + 0x600;
        data->maxRadius = 0x1400;
        for (i = 0; i < 12; i++) {
            /* ABS(i - 6) would fold -(i - 6) into 6 - i first and lose the abs */
            data->delay[i] = ABS(i + -6);
        }
    }
}
