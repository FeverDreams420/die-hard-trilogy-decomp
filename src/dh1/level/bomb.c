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

extern char gLevelText[];
void createBlastRing(SVECTOR *pos);

void formatNumber(s16 value, char *out) {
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

void bombTimerTask(void) {
    BombTimer *self = (BombTimer *)gCurTask->vals;
    Actor *obj = (Actor *)gCameraTask->vals; /* the camera, later the player */
    CameraState *cam = &((CameraObj *)obj)->cam;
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
            setCdVolume((s16)lerp12(0, gSaveData->musicVolume * 4, self->fade), 0);
        }
        if (self->timer == 0x2B2) {
            playCdTrack(0x12);
            setCdVolume(gSaveData->musicVolume * 4, 0);
        }
        tmp = lerp12(0, 0xAF0, (0x1F - (self->timer & 0x1F)) << 7);
        lerp12(0, 0xA00, (0x1F - (self->timer & 0x1F)) << 7);
        w = lerp12(0x4000, 0x600, (self->timer / 30) << 7);
        h = lerp12(0x1E00, 0x280, (self->timer / 30) << 7);
        drawTextSemi(0xA0, gScreenHeight - 0x20, "BOMB TRIGGERED", 0x600, 0x280, gColorRed, gColorWhite);
        drawNumberSemi(0xA0, gScreenHeight >> 1, (char *)(self->timer / 30 + 1), w, h, gColorWhite, gColorBlue);
        t = self->timer;
        if (t != 0) {
            self->timer = t - 1;
            if (gLevelDone != 0) {
                if (gGameState.status.lives >= 0) {
                    self->state = 2;
                    self->timer = 150;
                } else {
                    self->timer = t;
                }
            }
            return;
        }
        gCameraFollows = 0;
        getPathNodePos(self->node, &obj->pos);
        obj->pos.vy = getFloorHeight(obj, (s32 *)&tmp, (s32 *)&tmp);
        obj->rot.vx = 0;
        obj->rot.vy = angleXZ(&obj->pos, &gCameraPos);
        obj->rot.vz = 0;
        obj->localVel.vx = 0;
        obj->localVel.vy = 0;
        obj->localVel.vz = 0;
        cam->blend = 0x80;
        self->state = 1;
        self->timer = 30;
        gLevelDone = -1;
        obj->pos.vy += 0x400;
        createBlastRing(&obj->pos);
        obj->pos.vy -= 0x400;
        return;
    case 1:
        gCameraShake = 0x14;
        drawText(0xA0, gScreenHeight >> 1, "TOO LATE", 0x800, 0x400, gColorRed, gColorWhite);
        if (self->timer != 0) {
            if ((--self->timer & 7) == 0) {
                r = (s16)(randRange(3) - 1);
                params[0] = (s16)randRange(3) + 0x10;
                params[1] = 0x3FFF;
                params[2] = (s16)(r << 10);
                params[3] = 0x400;
                params[4] = 0;
                params[5] = 0;
                playSound(params);
            }
            return;
        }
        removeCurrentTask();
        gFloorFailed = -1;
        gGameState.status.lives--;
        if (gPlayerTask.task != NULL) {
            obj = (Actor *)gPlayerTask.task->vals;
            gGameState.status.weapon = obj->weapon;
            gGameState.status.ammo = obj->ammo;
            gGameState.status.health = obj->health;
            gGameState.status.armour = obj->armour;
            gGameState.status.grenades[0] = obj->grenades[0];
            gGameState.status.grenades[1] = obj->grenades[1];
            gGameState.status.grenades[2] = obj->grenades[2];
        }
        freeSounds(gLevelSoundMem);
        *(s32 *)((struct Task *)gMainTask)->vals = 0;
        startTransition(4);
        switch (gLevel) {
        case 3:
        case 8:
        case 13:
        case 18:
        case 22:
            gHostagesSeen = 0;
            gHostagesFreed = 0;
            gLevel++;
            break;
        default:
            gHostagesSeen -= gFloorHostages;
            gHostagesFreed -= gFloorHostagesFreed;
            break;
        }
        break;
    case 2:
        drawText(0xA0, (gScreenHeight >> 1) - 0x10, gLevelText, 0x800, 0x400, gColorGreen, gColorWhite);
        drawText(0xA0, (gScreenHeight >> 1) + 0x10, "COMPLETE", 0x800, 0x400, gColorGreen, gColorWhite);
        if (self->timer != 0) {
            self->timer--;
            return;
        }
        removeCurrentTask();
        *(s32 *)((struct Task *)gMainTask)->vals = 0;
        gLevel++;
        freeSounds(gLevelSoundMem);
        if (gLevel >= 0x18) {
            gEndReason = 5;
            gGameComplete = -1;
            gLevel = 0x17;
            startTransition(5);
            return;
        }
        startTransition(4);
        break;
    }
}

INCLUDE_SDATA("asm/dh1/nonmatchings/level/bomb", gLevelText);

void startBombTimer(s16 node, s16 seconds) {
    struct Task *task;
    BombTimer *data;

    if (gDemoMode == 0) {
        task = createTask(bombTimerTask, 1, 8);
        if (task != NULL) {
            task->r = 0;
            task->g = 0x80;
            task->b = 0xFF;
            data = (BombTimer *)task->vals;
            data->state = 0;
            data->timer = seconds * 30 - 1;
            data->node = node;
            data->fade = 0x1000;
            gLevelDone = 0;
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

void blastRingTask(void) {
    BlastRing *d = (BlastRing *)gCurTask->vals;
    SVECTOR v;
    s16 i;
    s16 a = d->angle;
    s16 r;
    s32 dx, dz;

    for (i = 0; i < 12; i++, a += 0x55) {
        if (d->delay[i] == 0) {
            r = d->radius; dx = gSinTable[a & 0xFFF] * r; dz = gSinTable[(u16)(a + 0x400) & 0xFFF] * r;
            v.vx = (dx >> 12) + d->x;
            v.vy = d->y + 0x200;
            v.vz = (dz >> 12) + d->z;
            createSmokePuff(&v, a, 0xC0);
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

void createBlastRing(SVECTOR *pos) {
    SVECTOR *from = (SVECTOR *)gCameraTask->vals;
    struct Task *task;
    BlastRing *data;
    s16 i;

    task = createTask(blastRingTask, 1, 0x304);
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
