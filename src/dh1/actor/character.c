#include "common.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "dh1/object.h"
#include "dh1/vec.h"
#include "dh1/actor/character.h"
#include "dh1/actor/enemy.h"
#include "dh1/effect/particle.h"
#include "dh1/gfx/draw.h"
#include "dh1/gfx/gte.h"
#include "dh1/gfx/model.h"
#include "dh1/level/collision.h"
#include "dh1/level/level_flow.h"
#include "dh1/level/level_load.h"
#include "dh1/level/path.h"
#include "dh1/main.h"
#include "dh1/object/level_object.h"
#include "dh1/object/scenery.h"
#include "dh1/object/weapon.h"
#include "dh1/ui/menu.h"
#include "dh1/ui/radar.h"
#include "dh1/ui/title.h"

extern volatile u16 gPad2Held;
extern volatile u16 gPad2Mapped;

#ifdef NON_MATCHING
s16 drawCharacter(void *obj, void *model, s16 fade, s32 shadow, Anim *animp);
#endif

INCLUDE_SDATA("asm/dh1/nonmatchings/actor/character", gPadTaskUnusedVec);

typedef struct {
    s16 v[3];
} Offset3;
extern Offset3 gPadTaskUnusedVec;

void padTask(void) {
    s16 config = 0;
    Offset3 unused = gPadTaskUnusedVec;

    if (gGameMode == 11) {
        config = gSaveData->players[gSaveData->currentPlayer].padConfig;
    }
    readPads();
    latchPadEvents();
    gPadMapped[0] = remapButtons((s16)gPadHeld[0], config);
    gPadPressed[0] = remapButtons((s16)gPadPressed[0], config);
    gPad2Mapped = gPad2Held;
    if (gPadPressed[0] & 0x100) {
        gRadarDist += 0x2000;
    }
    if ((s16)gRadarDist < 0) {
        gRadarDist = 0x1EFF;
    }
}

void moveActor(Actor *obj) {
    SVECTOR unused[2];

    updateVelocity(obj);
    obj->pos.vx += obj->vel.vx;
    obj->pos.vy += obj->vel.vy;
    obj->pos.vz += obj->vel.vz;
}

void updateActorCell(Actor *p) {
    s16 x = p->pos.vx + (gGrid.x << 9);
    s16 z = p->pos.vz + (gGrid.z << 9);

    p->box.cell = x / 1024 + (z / 1024) * 32;
}

void checkAimTarget(SVECTOR *from) {
    Actor *target;
    s32 dist;
    s32 angle;

    if (gPlayerTask.task != NULL) {
        target = (Actor *)gPlayerTask.task->vals;
        if (from != &target->pos) {
            dist = distanceXZ(from, &target->pos);
            if (dist < gAimTargetDist) {
                angle = (angleXZ(from, &target->pos) - (u16)target->rot.vy) << 20 >> 20;
                if (angle < 0) {
                    angle = -angle;
                }
                if (angle < 0x60) {
                    gAimTargetDist = dist;
                    gAimTarget = from;
                }
            }
        }
    }
}

extern s16 drawCharacter(void *obj, void *model, s16 fade, s32 shadow, Anim *anim);

void drawActor(Actor *obj) {
    SVECTOR unused[2];
    s16 n;
    u32 *ot;

    if (obj->state == 8 || obj->state == 4) {
        n = drawCharacter(obj, &obj->rot, 0xFFF, 0, &obj->anim);
    } else {
        n = drawCharacter(obj, &obj->rot, 0xFFF, 1, &obj->anim);
    }
    if (gOtz > 8 && n >= 8) {
        if (gDrawSkeletons != 0) {
            drawSkeleton(&obj->pos, &obj->rot, obj->kind);
        } else {
            ot = gCurOt + gOtz;
            if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                AddPrims(ot, gBodyOt + 0x14, gBodyOt);
            }
        }
        obj->fired = drawHeldWeapon(obj->weapon, obj->fired);
        checkAimTarget(&obj->pos);
        if (gDrawActorBoxes != 0) {
            drawColliderBox(&obj->box, 0);
        }
        obj->hidden = 0;
    } else {
        obj->hidden = 1;
    }
}

void collideActor(Actor *obj) {
    obj->box.power = 0;
    obj->box.passive = 0;
    if (obj->hidden == 0) {
        collideDynamic(&obj->box);
    }
    collideStatic(&obj->box);
    if (obj->box.hit != 0) {
        obj->pos.vx += obj->box.push.vx;
        obj->pos.vz += obj->box.push.vz;
    }
    obj->box.hit = 0;
    obj->box.x = obj->pos.vx;
    obj->box.y = obj->pos.vy;
    obj->box.z = obj->pos.vz;
    addActorCollider(obj);
}

void collideActorAndSlow(Actor *obj) {
    obj->box.power = 0;
    obj->box.passive = 0;
    obj->box.hit = 0;
    collideDynamic(&obj->box);
    collideStatic(&obj->box);
    if (obj->box.hit != 0) {
        obj->box.hit = 0;
        obj->pos.vx += obj->box.push.vx;
        obj->pos.vz += obj->box.push.vz;
        obj->box.push.vx = 0;
        obj->box.push.vy = 0;
        obj->box.push.vz = 0;
        obj->localVel.vz >>= 1;
    }
    obj->box.x = obj->pos.vx;
    obj->box.y = obj->pos.vy;
    obj->box.z = obj->pos.vz;
}

void turnRight(Actor *obj) {
    if (obj->airTime == 0) {
        if (obj->turnRate < 0x20) {
            obj->turnRate = stepTowards(obj->turnRate, 0x20, 8);
        } else {
            obj->turnRate = stepTowards(obj->turnRate, 0x40, 2);
        }
    }
}

void turnLeft(Actor *obj) {
    if (obj->airTime == 0) {
        if (obj->turnRate > -0x20) {
            obj->turnRate = stepTowards(obj->turnRate, -0x20, 8);
        } else {
            obj->turnRate = stepTowards(obj->turnRate, -0x40, 2);
        }
    }
}

void slowDown(Actor *obj) {
    if (obj->airTime == 0) {
        obj->localVel.vz = stepTowards(obj->localVel.vz, 0, 0x30);
        obj->localVel.vx = stepTowards(obj->localVel.vx, 0, 0x80);
    }
}

void resetControls(Actor *obj) {
    obj->controls = gDefaultControls;
    if (obj->airTime == 0) {
        obj->localVel.vz = stepTowards(obj->localVel.vz, 0, 0x30);
        obj->localVel.vx = stepTowards(obj->localVel.vx, 0, 0x80);
    }
}

void moveBackward(Actor *obj) {
    obj->localVel.vz = stepTowards(obj->localVel.vz, -0x40, 0x20);
}

void moveForward(Actor *obj) {
    if (obj->localVel.vz < 0x40) {
        obj->localVel.vz = stepTowards(obj->localVel.vz, 0x40, 0x18);
    } else {
        obj->localVel.vz = stepTowards(obj->localVel.vz, 0x60, 2);
    }
}

void snapTurn(Actor *obj) {
    obj->rot.vy = stepAngleTowards(obj->rot.vy, obj->snapYaw, 0x80);
    if (obj->rot.vy == obj->snapYaw) {
        obj->controls = gDefaultControls;
    }
}

void setAction(s16 i) {
    gActions[i] = gActionActive;
}

void readPlayerActions(Actor *p) {
    u16 pressed = gPadMapped[0];
    u16 held = gPadPressed[0];

    if (pressed & 0x1000) {
        setAction(0xB);
    }
    if (pressed & 0x20) {
        setAction(9);
    }
    if (pressed & 0x1000) {
        setAction(1);
    }
    if (pressed & 0x8000) {
        setAction(3);
    }
    if (pressed & 0x2000) {
        setAction(4);
    }
    if (pressed & 0x4000) {
        setAction(0xF);
    }
    if (pressed & 0x2000) {
        setAction(0x11);
    }
    if (pressed & 0x8000) {
        setAction(0x10);
    }
    switch (p->weapon) {
    case 1:
        if ((held & 0x80) && p->fireDelay >= 3) {
            setAction(5);
            p->fireDelay = 0;
            p->fired = -1;
        }
        break;
    case 2:
    case 5:
        if ((pressed & 0x80) && p->fireDelay >= 0x1F) {
            setAction(5);
            p->fireDelay = 0;
            p->ammo--;
        }
        break;
    case 3:
        if ((pressed & 0x80) && p->fireDelay >= 3) {
            setAction(5);
            p->fireDelay = 0;
            p->ammo--;
        }
        break;
    case 4:
    case 6:
        if ((pressed & 0x80) && p->fireDelay >= 6) {
            setAction(5);
            p->fireDelay = 0;
            p->ammo--;
        }
        break;
    }
    if (p->ammo == 0) {
        if (p->weapon != 1) {
            setHudModel(1, -1);
        }
        p->weapon = 1;
    }
    if (++p->fireDelay > 0x78) {
        p->fireDelay = 0x78;
    }
    if (pressed & 0x10) {
        setAction(6);
    }
    setAction(0xA);
}

void startJump(Actor *obj) {
    u16 *e = (u16 *)gAnims[obj->anim.id].p;

    if (obj->airTime == 0) {
        obj->fallSpeed = 200;
        setAnim(&obj->anim, 0x12, e[10], 0xB8, 1);
    }
}

void applyGravity(Actor *obj) {
    u16 *e = (u16 *)gAnims[obj->anim.id].p;
    s32 tmp;
    s16 floor;

    if (gActionTurnLeft != gActionActive && gActionTurnRight != gActionActive) {
        obj->turnRate = stepTowards(obj->turnRate, 0, 0x10);
    }
    obj->rot.vy += obj->turnRate;
    obj->pos.vy += obj->fallSpeed;
    if (obj->airTime != 0) {
        if (obj->anim.time < e[10]) {
            obj->anim.speed = 0xB8;
        } else {
            obj->anim.speed = 0x2E;
        }
        if (obj->anim.time >= e[11]) {
            obj->anim.time = e[11];
        }
    }
    obj->fallSpeed = stepTowards(obj->fallSpeed, -0x1F4, 0x18);
    floor = obj->box.floor;
    if (floor == -1) {
        floor = getFloorHeight(obj, &tmp, &tmp);
    }
    if (floor >= obj->pos.vy) {
        if (obj->airTime != 0) {
            setAnim(&obj->anim, gWalkAnims[obj->weapon], 0, 0xA4, 4);
        }
        obj->fallSpeed = 0;
        obj->pos.vy = floor;
        obj->airTime = 0;
    } else if (obj->pos.vy - floor > 0x100) {
        obj->airTime++;
    }
    obj->box.floor = -1;
}

typedef struct {
    SVECTOR v[27];
} AnimFrame;

typedef struct {
    s32 len;
    s32 count;
    u32 step;
    s32 scale;
    s32 pad10;
    s32 pad14;
    AnimFrame frames[1];
} AnimInfo;

s16 animStepDistance(Anim *anim) {
    AnimInfo *info = (AnimInfo *)gAnims[anim->id].p;
    s16 t;
    s16 len;
    s16 frame;
    s16 from;
    s16 to;
    s16 a;
    s16 wrap;

    t = ABS((s32)(anim->time % info->len));
    frame = t / info->step;
    gGteP = (t % info->step) * info->scale >> 12;
    if (frame == 0) {
        from = 0;
        to = info->frames[0].v[26].vz;
    } else {
        from = info->frames[frame - 1].v[26].vz;
        to = info->frames[frame].v[26].vz;
    }
    a = lerp12(from, to, gGteP);
    t = anim->time + anim->speed;
    len = info->len;
    if (t > len) {
        wrap = info->frames[info->count - 1].v[26].vz;
        t = t - len;
    } else if (t < 0) {
        wrap = -info->frames[info->count - 1].v[26].vz;
        t = len + t;
    } else {
        wrap = 0;
    }
    frame = t / info->step;
    gGteP = (t % info->step) * info->scale >> 12;
    if (frame == 0) {
        from = 0;
        to = info->frames[0].v[26].vz;
    } else {
        from = info->frames[frame - 1].v[26].vz;
        to = info->frames[frame].v[26].vz;
    }
    return a - (wrap + lerp12(from, to, gGteP));
}
