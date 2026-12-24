#include "common.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "dh1/psyq.h"
#include "dh1/vec.h"
#include "dh1/actor/enemy.h"
#include "dh1/effect/effect.h"
#include "dh1/engine/task.h"
#include "dh1/gfx/camera.h"
#include "dh1/gfx/draw.h"
#include "dh1/gfx/gte.h"
#include "dh1/gfx/model.h"
#include "dh1/level/floor_intro.h"
#include "dh1/main.h"
#include "dh1/object/scenery.h"
#include "dh1/ui/name_entry.h"
#include "dh1/ui/radar.h"
#include "dh1/ui/text.h"
#include "dh1/ui/title.h"

extern u16 D_80080B8C[];
extern void (*D_80080BB8[])(u8 *item, u8 c);
extern void (*D_80080C38[])(u8 *item, u8 c);
void func_80040620();

INCLUDE_DATA("asm/dh1/nonmatchings/level/floor_intro", D_80080B8C);

INCLUDE_DATA("asm/dh1/nonmatchings/level/floor_intro", D_80080BB8);

INCLUDE_DATA("asm/dh1/nonmatchings/level/floor_intro", D_80080C38);

/* The building shown before a floor, with the floor marker moving to target. */
typedef struct {
    SVECTOR pos;
    SVECTOR rot;
    s16 tilt;
    s16 turnSpeed;
    s16 rollSpeed;
    u8 pad16[2];
    VECTOR scale;
    s16 floor;
    s16 target;
    s16 timer;
    s16 blink;
    s16 state;
    s16 camSpeed;
    s16 tiltSpeed;
    s16 maxTilt;
} FloorIntro;

void func_800403C8(void) {
    FloorIntro *d = (FloorIntro *)createTask(func_80040620, 2, 0x38)->vals;

    d->pos.vx = 0;
    d->pos.vy = 0x56;
    d->pos.vz = 0;
    d->rot.vx = 0;
    d->rot.vy = 0;
    d->rot.vz = 0;
    d->tilt = 0;
    d->turnSpeed = 0;
    d->rollSpeed = 0;
    d->scale.vx = 0x2000;
    d->scale.vy = 0x2000;
    d->scale.vz = 0x2000;
    d->state = 0;
    d->camSpeed = 0;
    d->tiltSpeed = 0;
    if (D_800A307C == 0) {
        d->floor = 10;
    } else {
        d->floor = D_8007C268[D_800A307C - 1].progress;
    }
    if (D_800A2F14 != 0) {
        d->target = 21;
    } else {
        d->target = D_8007C268[D_800A307C].progress;
    }
    d->timer = 10;
    d->blink = 0;
    gCameraPos.vx = 0x800;
    gCameraPos.vy = 0x137C - D_80080B8C[d->target] * 2;
    if (d->target >= 10) {
        gCameraPos.vy = D_80080B8C[d->target] * 2 - 0x800;
    } else {
        gCameraPos.vy = D_80080B8C[d->target] * 2 + 0x800;
    }
    gCameraPos.vz = 0;
    D_800A34B4.vx = 0;
    D_800A34B4.vy = D_80080B8C[d->target] * 2;
    D_800A34B4.vz = 0;
    func_80028E14(&D_800A34B4, &gCameraPos, &D_800A3544);
    gCameraPos.vx = 0;
    gCameraPos.vz = -7000;
    D_800A2A20 = 0x1800;
    d->maxTilt = D_800A3544.vx;
    gCameraRot.vx = 0;
    gCameraRot.vy = 0;
    gCameraRot.vz = 0;
    gCameraRot.vy = 0;
    gCameraRot.vz = 0;
    func_80021BE4();
    gCameraRot.vy = -gCameraRot.vy;
    gCameraRot.vz = -gCameraRot.vz;
}

void func_80040620(void) {
    FloorIntro *obj = (FloorIntro *)gCurTask->vals;
    u8 *item = D_800A3304 + 8;
    u32 *mode;
    u32 *ot;
    u32 flags;
    u32 t;
    s32 c;
    VECTOR v;
    SVECTOR sv;

    if (gCameraPos.vz > -0x800) {
        obj->camSpeed = stepTowards(obj->camSpeed, 2, 1);
        gCameraPos.vx = gCameraPos.vz + 0x800;
    } else {
        obj->camSpeed = stepTowards(obj->camSpeed, 0x40, 2);
    }
    gCameraPos.vz += obj->camSpeed;
    if (gCameraPos.vz >= 0) {
        gCameraPos.vz = 0;
    }
    switch (obj->state) {
    case 0:
        if (gCameraPos.vz >= -0xBFF) {
            obj->state++;
        }
        break;
    case 1:
        obj->turnSpeed = stepTowards(obj->turnSpeed, 0x10, 2);
        obj->rollSpeed = stepTowards(obj->rollSpeed, 8, 1);
        gCameraRot.vy += obj->turnSpeed;
        gCameraRot.vz += obj->rollSpeed;
        if (gCameraRot.vz > 0x200) {
            gCameraRot.vz = 0x200;
        }
        if (gCameraRot.vy >= 0x378) {
            obj->state++;
        }
        break;
    case 2:
        obj->tilt += obj->tiltSpeed;
        gCameraRot.vx = lerp12(0, obj->maxTilt, obj->tilt);
        if (obj->tilt < 0xC20) {
            obj->tiltSpeed = stepTowards(obj->tiltSpeed, 0x40, 2);
        } else {
            obj->tiltSpeed = stepTowards(obj->tiltSpeed, 0, 2);
        }
        if (obj->tilt >= 0x1000) {
            obj->tilt = 0x1000;
        }
        obj->rollSpeed = stepTowards(obj->rollSpeed, -8, 1);
        gCameraRot.vz += obj->rollSpeed;
        if (gCameraRot.vz < 0) {
            gCameraRot.vz = 0;
        }
        obj->turnSpeed = stepTowards(obj->turnSpeed, 1, 1);
        gCameraRot.vy += obj->turnSpeed;
        if (gCameraRot.vy >= 0x400) {
            obj->state++;
        }
        break;
    case 3:
        obj->rollSpeed = stepTowards(obj->rollSpeed, -8, 1);
        gCameraRot.vz += obj->rollSpeed;
        if (gCameraRot.vz < 0) {
            gCameraRot.vz = 0;
        }
        obj->rot.vy += obj->turnSpeed;
        obj->turnSpeed = stepTowards(obj->turnSpeed, 0x10, 1);
        obj->tilt += obj->tiltSpeed;
        gCameraRot.vx = lerp12(0, obj->maxTilt, obj->tilt);
        if (obj->tilt < 0xC20) {
            obj->tiltSpeed = stepTowards(obj->tiltSpeed, 0x40, 2);
        } else {
            obj->tiltSpeed = stepTowards(obj->tiltSpeed, 0, 2);
        }
        if (obj->tilt >= 0x1000) {
            obj->state++;
        }
        break;
    case 4:
        obj->rot.vy += obj->turnSpeed;
        obj->turnSpeed = stepTowards(obj->turnSpeed, 0x10, 1);
        break;
    }
    gCameraRot.vy = -gCameraRot.vy;
    gCameraRot.vz = -gCameraRot.vz;
    func_80021BE4();
    gCameraRot.vy = -gCameraRot.vy;
    gCameraRot.vz = -gCameraRot.vz;
    PushMatrix();
    LoadAverageShort12(&obj->pos, &gCameraPos, 0x1000, -0x1000, &D_800A349C);
    ApplyMatrix(&D_801C0B64, &D_800A349C, &D_801C1EC4);
    RotMatrix(&obj->rot, &D_801FB868);
    ScaleMatrix(&D_801FB868, &obj->scale);
    MulMatrix2(&D_801C0B64, &D_801FB868);
    SetRotMatrix(&D_801FB868);
    func_80070C9C(&D_801FB868, &D_801C1EC4);
    SetTransMatrix(&D_801FB868);
    mode = gNextPrim;
    SetDrawMode(mode, 1, 1, GetTPage(0, 1, 0, 0), 0);
    ot = gCurOt + 0x9FE;
    if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
        AddPrim(ot, mode);
    }
    mode += 3;
    gNextPrim = mode;
    do {
        t = *(u16 *)(item + 0x10) / 44U;
        if ((u8)t == obj->floor) {
            if ((u8)t == obj->target && (obj->blink & 8)) {
                c = 0x80;
            } else {
                c = 0x40;
            }
            D_80080C38[*(u16 *)(item + 0x12) & 0x1F](item, (u8)c);
        } else {
            D_80080BB8[*(u16 *)(item + 0x12) & 0x1F](item, (u8)(t * 2));
        }
        flags = *(u16 *)(item + 0x12);
        item += 0x14;
    } while (!(flags & 0x80));
    PopMatrix();
    if (obj->timer != 0) {
        obj->timer--;
    }
    if (obj->timer == 0) {
        obj->timer = 10;
        if (obj->floor != obj->target) {
            c = obj->floor;
            if (c < obj->target) {
                obj->floor++;
            } else {
                obj->floor--;
            }
        }
    }
    if (obj->floor == obj->target) {
        obj->blink++;
    }
}
