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

extern u16 gIntroFloorHeights[];
extern void (*gIntroWireFuncs[])(ModelFace *item, u8 c);
extern void (*gIntroFlatFuncs[])(ModelFace *item, u8 c);
void floorIntroTask();

u16 gIntroFloorHeights[22] = {
    58, 174, 290, 406, 519, 632, 745, 858, 971, 1084, 1197, 1310, 1423, 1536, 1649, 1762,
    1875, 1988, 2100, 2212, 2324, 2436,
};

void drawWireQuad(SVECTOR **v, s16 shade);
void drawWireTri(SVECTOR **v, u8 shade);

void (*gIntroWireFuncs[32])(ModelFace *item, u8 c) = {
    drawWireQuad, drawWireQuad, drawWireTri, drawWireTri, drawWireQuad, drawWireQuad,
    drawWireTri, drawWireTri,
    drawWireQuad, drawWireQuad, drawWireQuad, drawWireQuad, drawWireQuad, drawWireQuad,
    drawWireQuad, drawWireQuad,
    drawWireQuad, drawWireQuad, drawWireTri, drawWireTri, drawWireQuad, drawWireQuad,
    drawWireTri, drawWireTri,
    drawWireQuad, drawWireQuad, drawWireQuad, drawWireQuad, drawWireQuad, drawWireQuad,
    drawWireQuad, drawWireQuad,
};

void drawFlatQuadSemi(SVECTOR **v, s16 shade);
void drawFlatTri(SVECTOR **v, u8 shade);

void (*gIntroFlatFuncs[32])(ModelFace *item, u8 c) = {
    drawFlatQuadSemi, drawFlatQuadSemi, drawFlatTri, drawFlatTri, drawFlatQuadSemi,
    drawFlatQuadSemi, drawFlatTri, drawFlatTri,
    drawFlatQuadSemi, drawFlatQuadSemi, drawFlatQuadSemi, drawFlatQuadSemi, drawFlatQuadSemi,
    drawFlatQuadSemi, drawFlatQuadSemi, drawFlatQuadSemi,
    drawFlatQuadSemi, drawFlatQuadSemi, drawFlatTri, drawFlatTri, drawFlatQuadSemi,
    drawFlatQuadSemi, drawFlatTri, drawFlatTri,
    drawFlatQuadSemi, drawFlatQuadSemi, drawFlatQuadSemi, drawFlatQuadSemi, drawFlatQuadSemi,
    drawFlatQuadSemi, drawFlatQuadSemi, drawFlatQuadSemi,
};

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

void createFloorIntro(void) {
    FloorIntro *d = (FloorIntro *)createTask(floorIntroTask, 2, 0x38)->vals;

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
    if (gLevel == 0) {
        d->floor = 10;
    } else {
        d->floor = gLevelInfo[gLevel - 1].progress;
    }
    if (gBonusLevel != 0) {
        d->target = 21;
    } else {
        d->target = gLevelInfo[gLevel].progress;
    }
    d->timer = 10;
    d->blink = 0;
    gCameraPos.vx = 0x800;
    gCameraPos.vy = 0x137C - gIntroFloorHeights[d->target] * 2;
    if (d->target >= 10) {
        gCameraPos.vy = gIntroFloorHeights[d->target] * 2 - 0x800;
    } else {
        gCameraPos.vy = gIntroFloorHeights[d->target] * 2 + 0x800;
    }
    gCameraPos.vz = 0;
    gTempPos.vx = 0;
    gTempPos.vy = gIntroFloorHeights[d->target] * 2;
    gTempPos.vz = 0;
    lookAtAngles(&gTempPos, &gCameraPos, &gTempPos2);
    gCameraPos.vx = 0;
    gCameraPos.vz = -7000;
    gViewScale = 0x1800;
    d->maxTilt = gTempPos2.vx;
    gCameraRot.vx = 0;
    gCameraRot.vy = 0;
    gCameraRot.vz = 0;
    gCameraRot.vy = 0;
    gCameraRot.vz = 0;
    updateViewMatrix();
    gCameraRot.vy = -gCameraRot.vy;
    gCameraRot.vz = -gCameraRot.vz;
}

void floorIntroTask(void) {
    FloorIntro *obj = (FloorIntro *)gCurTask->vals;
    ModelFace *item = ((Model *)gBuildingModel)->faces;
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
    updateViewMatrix();
    gCameraRot.vy = -gCameraRot.vy;
    gCameraRot.vz = -gCameraRot.vz;
    PushMatrix();
    LoadAverageShort12(&obj->pos, &gCameraPos, 0x1000, -0x1000, &gRelPos);
    ApplyMatrix(&gViewMatrix, &gRelPos, &gTempVec);
    RotMatrix(&obj->rot, &gTempMatrix);
    ScaleMatrix(&gTempMatrix, &obj->scale);
    MulMatrix2(&gViewMatrix, &gTempMatrix);
    SetRotMatrix(&gTempMatrix);
    TransMatrix(&gTempMatrix, &gTempVec);
    SetTransMatrix(&gTempMatrix);
    mode = gNextPrim;
    SetDrawMode(mode, 1, 1, GetTPage(0, 1, 0, 0), 0);
    ot = gCurOt + 0x9FE;
    if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
        AddPrim(ot, mode);
    }
    mode += 3;
    gNextPrim = mode;
    do {
        t = item->tex / 44U;
        if ((u8)t == obj->floor) {
            if ((u8)t == obj->target && (obj->blink & 8)) {
                c = 0x80;
            } else {
                c = 0x40;
            }
            gIntroFlatFuncs[item->flags & 0x1F](item, (u8)c);
        } else {
            gIntroWireFuncs[item->flags & 0x1F](item, (u8)(t * 2));
        }
        flags = item->flags;
        item++;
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
