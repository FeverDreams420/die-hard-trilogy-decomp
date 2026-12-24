#include "common.h"
#include "psyq/libgte.h"
#include "dh1/object.h"
#include "dh1/vec.h"
#include "dh1/world.h"
#include "dh1/actor/character.h"
#include "dh1/actor/enemy.h"
#include "dh1/engine/sound.h"
#include "dh1/gfx/model.h"
#include "dh1/level/bomb.h"
#include "dh1/level/collision.h"
#include "dh1/level/level_flow.h"
#include "dh1/level/level_load.h"
#include "dh1/level/path.h"
#include "dh1/main.h"
#include "dh1/object/item.h"
#include "dh1/object/level_object.h"
#include "dh1/object/weapon.h"
#include "dh1/player/player.h"
#include "dh1/player/player_state.h"
#include "dh1/ui/menu.h"
#include "dh1/ui/title.h"

void movePlayer(Actor *obj) {
    ColliderList *list;
    Collider *probe;
    s32 a;
    s16 floor;
    s16 ground;
    s16 landed;
    SVECTOR unused[3];
    char nl[2] = "\r\n";

    list = gCollisionTask->list;
    updateVelocity(obj);
    obj->pos.vx += obj->vel.vx;
    obj->pos.vz += obj->vel.vz;
    obj->rot.vy += obj->turnRate;
    updateActorCell(obj);
    obj->box.floor = -1;
    obj->box.power = 0;
    obj->box.passive = 0;
    probe = &obj->box;
    obj->box.x = obj->pos.vx;
    obj->box.y = obj->pos.vy;
    obj->box.z = obj->pos.vz;
    collideDynamic(probe);
    collideStatic(probe);
    if (obj->box.hit != 0) {
        obj->pos.vx += obj->box.push.vx;
        obj->pos.vz += obj->box.push.vz;
    }
    obj->box.hit = 0;
    if (obj->plan.player.blinkTimer == 0) {
        list->entries[list->count].id = gCurTask->id;
        list->entries[list->count].obj = probe;
        list->count++;
    }
    obj->box.rot.vy = -obj->rot.vy;
    ground = getPlayerFloor(obj);
    floor = obj->box.floor;
    getFloorHeight(obj, &a, &a);
    if (floor == -1) {
        floor = ground;
    } else if (floor < ground) {
        floor = ground;
    }
    if (obj->state != 4) {
        if (floor + 0x80 < obj->pos.vy) {
            obj->state = 8;
            obj->anim.flags = 0;
        }
        if (obj->box.push.vy > 0) {
            obj->pos.vy += obj->box.push.vy;
        }
        if (obj->state != 8 && floor < obj->pos.vy) {
            obj->pos.vy = floor;
        }
    } else if (obj->box.push.vy < 0 && obj->box.push.vy > -0x100) {
        obj->pos.vx = obj->prevPos.vx;
        obj->pos.vy = obj->prevPos.vy;
        obj->pos.vy = obj->pos.vy + obj->box.push.vy - 10;
        obj->pos.vz = obj->prevPos.vz;
        obj->localVel.vx = 0;
        obj->localVel.vz = 0;
        obj->fallSpeed = -0x18;
        obj->state = 8;
        obj->box.x = obj->pos.vx;
        obj->box.y = obj->pos.vy;
        obj->box.z = obj->pos.vz;
    }
    obj->pos.vy += obj->fallSpeed;
    if (obj->state == 8) {
        landed = 0;
        if (obj->pos.vy <= floor) {
            if (floor > ground) {
                if (obj->pos.vy < ground) {
                    floor = ground;
                }
                landed = -1;
            } else if (floor - obj->pos.vy < 0x100) {
                landed = -1;
            }
            if (landed == -1) {
                obj->box.h = 0x380;
                obj->state = 0;
                if (obj->localVel.vz < 0) {
                    setAnim(&obj->anim, gRunAnims[obj->weapon], 0, -200, 3);
                } else if (obj->localVel.vz > 0) {
                    setAnim(&obj->anim, gRunAnims[obj->weapon], 0, 200, 3);
                } else {
                    setAnim(&obj->anim, gStandAnims[obj->weapon], 0, 0, 3);
                    obj->state = 0xC;
                }
                obj->fallSpeed = 0;
                obj->pos.vy = floor;
                obj->localVel.vx = 0;
            }
        }
        if (landed == 0) {
            if (gCheatFat != 0) {
                obj->fallSpeed = stepTowards(obj->fallSpeed, -0x100, 8);
            } else {
                obj->fallSpeed = stepTowards(obj->fallSpeed, -0x100, 0x18);
            }
        }
    }
    if (obj->state != 4 && obj->state != 8 && obj->pos.vy < floor + 0x80) {
        obj->pos.vy = floor;
    }
    obj->box.push.vx = 0;
    obj->box.push.vy = 0;
    obj->box.push.vz = 0;
    obj->box.hit = 0;
    if (obj->pos.vy < 0) {
        obj->pos.vy = getFloorHeight(obj, &a, &a);
        if (obj->state == 8) {
            obj->state = 0;
            if (obj->localVel.vz < 0) {
                setAnim(&obj->anim, gRunAnims[obj->weapon], 0, -200, 3);
            } else if (obj->localVel.vz > 0) {
                setAnim(&obj->anim, gRunAnims[obj->weapon], 0, 200, 3);
            } else {
                setAnim(&obj->anim, gStandAnims[obj->weapon], 0, 0, 3);
                obj->state = 0xC;
            }
            obj->fallSpeed = 0;
            obj->pos.vy = floor;
            obj->localVel.vx = 0;
        }
    }
    obj->prevPos.vx = obj->pos.vx;
    obj->prevPos.vy = obj->pos.vy;
    obj->prevPos.vz = obj->pos.vz;
}

void playerTurnLeft(Actor *obj) {
    if (obj->turnRate > -0x20) {
        obj->turnRate = stepTowards(obj->turnRate, -0x20, 8);
    } else {
        obj->turnRate = stepTowards(obj->turnRate, -0x40, 2);
    }
}

void playerTurnRight(Actor *obj) {
    if (obj->turnRate < 0x20) {
        obj->turnRate = stepTowards(obj->turnRate, 0x20, 8);
    } else {
        obj->turnRate = stepTowards(obj->turnRate, 0x40, 2);
    }
}

void playerStopTurn(Actor *obj) {
    obj->turnRate = stepTowards(obj->turnRate, 0, 0x10);
}

void playerRunForward(Actor *obj) {
    obj->anim.speed = stepTowards(obj->anim.speed, 200, 24);
    obj->localVel.vz = animStepDistance(&obj->anim) << 1;
}

void playerRunBack(Actor *obj) {
    obj->anim.speed = stepTowards(obj->anim.speed, -200, 24);
    obj->localVel.vz = animStepDistance(&obj->anim);
}

void playerSlowDown(Actor *obj) {
    PlayerPlan *p = &obj->plan.player;

    if (obj->anim.speed != 0) {
        obj->anim.speed = stepTowards(obj->anim.speed, 0, 24);
    }
    obj->localVel.vz = animStepDistance(&obj->anim);
    if (obj->localVel.vx > 0) {
        obj->localVel.vx -= 8;
        if (obj->localVel.vx < 0) {
            obj->localVel.vx = 0;
        }
    } else if (obj->localVel.vx < 0) {
        obj->localVel.vx += 8;
        if (obj->localVel.vx > 0) {
            obj->localVel.vx = 0;
        }
    }
    if (obj->anim.speed == 0 && (p->reloadTimer != 0 || obj->fireDelay == 0)) {
        setAnim(&obj->anim, gStandAnims[obj->weapon], 0, 0, 8);
        obj->state = 12;
    }
}

void playerStartJump(Actor *obj) {
    if (obj->state == 9) {
        return;
    }
    if (obj->state == 0) {
        if (gPadMapped[0] & 0x1000) {
            obj->localVel.vz = 100;
        } else if (gPadMapped[0] & 0x4000) {
            obj->localVel.vz = -50;
        } else {
            obj->localVel.vz = 0;
        }
    }
    obj->state = 4;
    obj->fallSpeed = 200;
    if (obj->localVel.vz == 0) {
        setAnim(&obj->anim, 0x13, 0, 0xB8, 1);
    } else {
        setAnim(&obj->anim, 0x12, ((u16 *)gAnims[18].p)[10], 0xB8, 8);
    }
}

void playerStartStepLeft(Actor *obj) {
    obj->state = 1;
    setAnim(&obj->anim, gStepAnims[obj->weapon], 0, -350, 3);
    obj->localVel.vx = 0x30;
    obj->localVel.vz = 0;
}

void playerStartStepRight(Actor *obj) {
    obj->state = 2;
    setAnim(&obj->anim, gStepAnims[obj->weapon], 0, 350, 3);
    obj->localVel.vx = -0x30;
    obj->localVel.vz = 0;
}

void playerStartRollLeft(Actor *obj) {
    gPlayerAnimDone = 0;
    obj->state = 5;
    setAnim(&obj->anim, 0x14, 2000, 500, 3);
    obj->localVel.vx = 0x60;
    obj->localVel.vz = 0;
    obj->box.h = 0x1C0;
    obj->anim.flags |= 1;
}

void playerStartRollRight(Actor *obj) {
    gPlayerAnimDone = 0;
    obj->state = 6;
    setAnim(&obj->anim, 0x15, 2000, 500, 3);
    obj->localVel.vx = -0x60;
    obj->localVel.vz = 0;
    obj->box.h = 0x1C0;
    obj->anim.flags |= 1;
}

void playerStartThrow(Actor *obj) {
    s32 params[6];

    if (obj->grenades[obj->grenadeType] != 0) {
        obj->state = 7;
        obj->throwTimer = 0x18;
        obj->localVel.vx = 0;
        obj->localVel.vz = 0;
        obj->throwYaw = obj->rot.vy;
        setAnim(&obj->anim, 0x16, 0x800, 0xA4, 4);
        if (obj->plan.player.throwVoiceCount == 0 || --obj->plan.player.throwVoiceCount == 0) {
            params[0] = 0x30;
            params[1] = 0x3FFF;
            params[2] = 0;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 1;
            params[3] += gCheatVoicePitch;
            playSound(params);
            obj->plan.player.throwVoiceCount = randRange(3) + 3;
        }
    }
}

void playerShoot(Actor *obj) {
    PlayerPlan *st = &obj->plan.player;
    s32 params[6];
    SVECTOR unused;
    s16 fired;
    s16 aim;

    fired = 0;
    if (obj->fireDelay != 0) {
        obj->fireDelay--;
    }
    if (obj->plan.player.reloadTimer != 0) {
        return;
    }
    aim = 0;
    if (gAimTarget != NULL) {
        lookAtAngles(&obj->pos, gAimTarget, &gTempPos);
        aim = gTempPos.vx;
        if (ABS(gTempPos.vx) > 0x180) {
            aim = 0;
        }
    }
    switch (obj->weapon) {
    case 1:
        if (obj->fireDelay != 0) {
            if (!(*gPadMapped & 0x40)) {
                obj->fireDelay = 0;
            }
            if (obj->fireDelay > 10) {
                obj->fireDelay = 10;
            }
        } else if (*gPadMapped & 0x40) {
            params[0] = 6;
            params[1] = 0x3FFF;
            params[2] = 0;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            playSound(params);
            addNoise(&obj->pos, 0x800);
            fireShot(obj, 1, 0, 0, aim);
            fired = -1;
            obj->fireDelay = 10;
            obj->fired = -1;
            if (--obj->ammo == 0) {
                st->canReload = 0;
                st->reloadTimer = 10;
                st->reloading = -1;
            }
        }
        break;
    case 2:
        if (obj->fireDelay == 0) {
            if (*gPadMapped & 0x40) {
                params[0] = 7;
                params[1] = 0x3FFF;
                params[2] = 0;
                params[3] = 0x400;
                params[4] = 0;
                params[5] = 0;
                playSound(params);
                addNoise(&obj->pos, 0xA00);
                fireShot(obj, 1, 0x40, 0, aim);
                fireShot(obj, 1, 0x40, 0, aim);
                fireShot(obj, 1, 0x40, 0, aim);
                fireShot(obj, 1, 0x40, 0, aim);
                fireShot(obj, 1, 0x40, 0, aim);
                fireShot(obj, 1, 0x40, 0, aim);
                fireShot(obj, 1, 0x40, 0, aim);
                fireShot(obj, 1, 0x40, 0, aim);
                fired = -1;
                obj->fired = -1;
                obj->fireDelay = 0x1E;
                if (--obj->ammo != 0) {
                    st->canReload = 0;
                    st->reloadTimer = 10;
                    st->reloading = -1;
                }
            }
        } else if (!(*gPadMapped & 0x40)) {
            obj->fireDelay = 0;
        }
        break;
    case 3:
        if (obj->fireDelay == 0 && (*gPadMapped & 0x40)) {
            params[0] = 8;
            params[1] = 0x3FFF;
            params[2] = 0;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            playSound(params);
            addNoise(&obj->pos, 0xA00);
            fireShot(obj, 1, 0, 0, aim);
            fired = -1;
            obj->fired = -1;
            obj->fireDelay = 2;
            if (--obj->ammo == 0 && st->canReload != 0) {
                st->canReload = 0;
                st->reloadTimer = 10;
                st->reloading = -1;
            }
        }
        break;
    case 4:
        if (obj->fireDelay == 0 && (*gPadMapped & 0x40)) {
            params[0] = 9;
            params[1] = 0x3FFF;
            params[2] = 0;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            playSound(params);
            addNoise(&obj->pos, 0xC00);
            fireShot(obj, 2, 0, 0, aim);
            fired = -1;
            obj->fired = -1;
            obj->fireDelay = 3;
            if (--obj->ammo == 0 && st->canReload != 0) {
                st->canReload = 0;
                st->reloadTimer = 10;
                st->reloading = -1;
            }
        }
        break;
    case 5:
        if (obj->fireDelay != 0) {
            if (!(*gPadMapped & 0x40)) {
                obj->fireDelay = 0;
            }
        } else if (*gPadMapped & 0x40) {
            params[0] = 7;
            params[1] = 0x3FFF;
            params[2] = 0;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            playSound(params);
            addNoise(&obj->pos, 0xC00);
            fireShot(obj, 10, 0, -1, aim);
            fired = -1;
            obj->fired = -1;
            obj->fireDelay = 0x1E;
            if (--obj->ammo != 0) {
                st->canReload = 0;
                st->reloadTimer = 10;
                st->reloading = -1;
            }
        }
        break;
    case 6:
        if (obj->fireDelay == 0 && (*gPadMapped & 0x40)) {
            params[0] = 10;
            params[1] = 0x3FFF;
            params[2] = 0;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            playSound(params);
            addNoise(&obj->pos, 0xE00);
            fireShot(obj, 3, 0, 0, aim);
            fired = -1;
            obj->fired = -1;
            obj->fireDelay = 4;
            if (--obj->ammo == 0 && st->canReload != 0) {
                st->canReload = 0;
                st->reloadTimer = 10;
                st->reloading = -1;
            }
        }
        break;
    }
    if (fired != 0 && obj->weapon != 1 && obj->ammo <= 0 && st->reloadTimer == 0) {
        setHudModel(1, -1);
        obj->weapon = 1;
        obj->ammo = 0xF;
        st->canReload = 0;
        st->reloadTimer = 10;
        st->reloading = -1;
    }
    if (gCheatWeapon != 0) {
        obj->ammo = 999;
    }
    if (*gPadPressed & 0x80) {
        playerStartThrow(obj);
    }
}

void playerStepLeft(Actor *obj) {
    u16 *e = (u16 *)gAnims[obj->anim.id].p;
    s32 params[6];

    switch (obj->plan.player.footstep) {
    case 0:
        if (e[10] < obj->anim.time) {
            params[0] = 0x21;
            params[1] = 0x800;
            params[2] = -0x400;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            playSound(params);
            addNoise(&obj->pos, 1);
            obj->plan.player.footstep = 1;
        }
        break;
    case 1:
        if (obj->anim.time < e[10]) {
            params[0] = 0x21;
            params[1] = 0x800;
            params[2] = 0x400;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            playSound(params);
            addNoise(&obj->pos, 1);
            obj->plan.player.footstep = 0;
        }
        break;
    }
    playerShoot(obj);
    if (obj->state == 7) {
        return;
    }
    if (gPadPressed[0] & 0x10) {
        playerStartJump(obj);
    } else if (gPadMapped[0] & 2) {
        playerStartRollRight(obj);
    } else if (gPadMapped[0] & 1) {
        playerStartRollLeft(obj);
    } else if (!(gPadMapped[0] & 4) && (gPadMapped[0] & 8)) {
        playerStartStepRight(obj);
    } else if (!(gPadMapped[0] & 4)) {
        setAnim(&obj->anim, gStandAnims[obj->weapon], 0, 0, 8);
        obj->state = 12;
        obj->localVel.vx = 0;
    }
    if (gPadMapped[0] & 0x8000) {
        playerTurnLeft(obj);
    } else if (gPadMapped[0] & 0x2000) {
        playerTurnRight(obj);
    } else {
        playerStopTurn(obj);
    }
}

void playerStepRight(Actor *obj) {
    u16 *e = (u16 *)gAnims[obj->anim.id].p;
    s32 params[6];

    switch (obj->plan.player.footstep) {
    case 0:
        if (e[10] < obj->anim.time) {
            params[0] = 0x21;
            params[1] = 0x800;
            params[2] = -0x400;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            playSound(params);
            addNoise(&obj->pos, 1);
            obj->plan.player.footstep = 1;
        }
        break;
    case 1:
        if (obj->anim.time < e[10]) {
            params[0] = 0x21;
            params[1] = 0x800;
            params[2] = 0x400;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            playSound(params);
            addNoise(&obj->pos, 1);
            obj->plan.player.footstep = 0;
        }
        break;
    }
    playerShoot(obj);
    if (obj->state == 7) {
        return;
    }
    if (gPadPressed[0] & 0x10) {
        playerStartJump(obj);
    } else if (gPadMapped[0] & 1) {
        playerStartRollLeft(obj);
    } else if (gPadMapped[0] & 2) {
        playerStartRollRight(obj);
    } else if (!(gPadMapped[0] & 8) && (gPadMapped[0] & 4)) {
        playerStartStepLeft(obj);
    } else if (!(gPadMapped[0] & 8)) {
        setAnim(&obj->anim, gStandAnims[obj->weapon], 0, 0, 8);
        obj->state = 12;
        obj->localVel.vx = 0;
    }
    if (gPadMapped[0] & 0x8000) {
        playerTurnLeft(obj);
    } else if (gPadMapped[0] & 0x2000) {
        playerTurnRight(obj);
    } else {
        playerStopTurn(obj);
    }
}

void playerRollLeft(Actor *obj) {
    if (gPlayerAnimDone != 0) {
        setAnim(&obj->anim, gRunAnims[obj->weapon], 0, 0, 0);
        obj->state = 0;
        obj->localVel.vx = 0;
        obj->box.h = 0x380;
        obj->anim.flags &= ~1;
    }
    if (gPadMapped[0] & 0x8000) {
        playerTurnLeft(obj);
    } else {
        playerStopTurn(obj);
    }
}

void playerRollRight(Actor *obj) {
    if (gPlayerAnimDone != 0) {
        setAnim(&obj->anim, gRunAnims[obj->weapon], 0, 0, 0);
        obj->state = 0;
        obj->localVel.vx = 0;
        obj->box.h = 0x380;
        obj->anim.flags &= ~1;
    }
    if (gPadMapped[0] & 0x2000) {
        playerTurnRight(obj);
    } else {
        playerStopTurn(obj);
    }
}

void playerRun(Actor *obj) {
    u16 *e = (u16 *)gAnims[obj->anim.id].p;
    s32 params[6];

    switch (obj->plan.player.footstep) {
    case 0:
        if (e[10] < obj->anim.time) {
            params[0] = 0x21;
            params[1] = 0x800;
            params[2] = -0x400;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            playSound(params);
            addNoise(&obj->pos, 1);
            obj->plan.player.footstep = 1;
        }
        break;
    case 1:
        if (obj->anim.time < e[10]) {
            params[0] = 0x21;
            params[1] = 0x800;
            params[2] = 0x400;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            playSound(params);
            addNoise(&obj->pos, 1);
            obj->plan.player.footstep = 0;
        }
        break;
    }
    playerShoot(obj);
    if (obj->state == 7) {
        return;
    }
    if (gPadPressed[0] & 0x10) {
        playerStartJump(obj);
    } else if (gPadMapped[0] & 1) {
        playerStartRollLeft(obj);
    } else if (gPadMapped[0] & 2) {
        playerStartRollRight(obj);
    } else if (gPadMapped[0] & 0x1000) {
        playerRunForward(obj);
        gCameraTargetPitch = 0x80;
    } else if (gPadMapped[0] & 0x4000) {
        playerRunBack(obj);
        gCameraTargetPitch = -0x40;
    } else if (!(gPadMapped[0] & 8) && (gPadMapped[0] & 4)) {
        playerStartStepLeft(obj);
    } else if (!(gPadMapped[0] & 4) && (gPadMapped[0] & 8)) {
        playerStartStepRight(obj);
    } else {
        playerSlowDown(obj);
    }
    if (gPadMapped[0] & 0x8000) {
        playerTurnLeft(obj);
    } else if (gPadMapped[0] & 0x2000) {
        playerTurnRight(obj);
    } else {
        playerStopTurn(obj);
    }
}

void playerJump(Actor *obj) {
    if (gPadMapped[0] & 0x8000) {
        playerTurnLeft(obj);
    } else if (gPadMapped[0] & 0x2000) {
        playerTurnRight(obj);
    } else {
        playerStopTurn(obj);
    }
    obj->fallSpeed = stepTowards(obj->fallSpeed, -500, 24);
    if (obj->fallSpeed <= 0) {
        obj->state = 8;
    }
}

void playerFall(Actor *obj) {
    s16 y = obj->box.floor;
    s16 h;
    s32 tmp;

    h = getFloorHeight(obj, &tmp, &tmp);
    if (y == -1) {
        y = h;
    } else if (y < h) {
        y = h;
    }
    if (y >= obj->pos.vy) {
        setAnim(&obj->anim, gRunAnims[obj->weapon], 0, 200, 3);
        obj->state = 0;
        obj->fallSpeed = 0;
        obj->pos.vy = y;
        obj->localVel.vx = 0;
    } else {
        obj->fallSpeed = stepTowards(obj->fallSpeed, -500, 24);
    }
    obj->box.floor = -1;
}

void playerThrow(Actor *obj) {
    int *info = gAnims[obj->anim.id].p;

    obj->rot.vy = obj->throwYaw;
    if (obj->throwTimer != 0) {
        if (obj->anim.time >= ((u16 *)info)[10]) {
            throwGrenade(obj, obj->grenadeType);
            obj->grenades[obj->grenadeType]--;
            if (obj->grenades[obj->grenadeType] == 0) {
                nextGrenadeType(obj);
            }
            obj->throwTimer = 0;
        }
    } else if (obj->anim.speed + obj->anim.time >= info[0]) {
        obj->rot.vy = obj->throwYaw;
        setAnim(&obj->anim, gRunAnims[obj->weapon], 0, 0, 0);
        obj->state = 0;
    }
}

void nextGrenadeType(Actor *p) {
    if (++p->grenadeType >= 3) {
        p->grenadeType = 0;
    }
    switch (p->grenadeType) {
        case 1:
            if (p->grenades[1] == 0) {
                if (p->grenades[2] != 0) {
                    p->grenadeType = 2;
                } else {
                    p->grenadeType = 0;
                }
            }
            break;
        case 2:
            if (p->grenades[2] == 0) {
                p->grenadeType = 0;
            }
            break;
    }
    setHudModel(p->grenadeType, 0);
}

void playerHurt(Actor *obj) {
    PlayerPlan *p = &obj->plan.player;

    if (obj->anim.time > 0x400) {
        if (obj->localVel.vz != 0) {
            setAnim(&obj->anim, gRunAnims[obj->weapon], 0, 0, 0);
            obj->state = 0;
        } else {
            setAnim(&obj->anim, gStandAnims[obj->weapon], 0, 0, 0);
            obj->state = 12;
        }
        obj->localVel.vx = 0;
        obj->anim.flags &= ~1;
        p->safeTimer = 20;
    }
    playerStopTurn(obj);
}

void func_8005CA3C(Actor *obj) {
}

void playerDying(Actor *obj) {
    if (gPlayerAnimDone != 0) {
        obj->anim.time = obj->anim.prevTime;
        obj->state = 11;
        obj->anim.speed = 0;
        obj->plan.player.deathTimer = 60;
        gPlayerTask.task = NULL;
    }
    obj->anim.prevTime = obj->anim.time;
    playerStopTurn(obj);
}

void playerDead(Actor *obj) {
    if (obj->plan.player.deathTimer != 0) {
        obj->plan.player.deathTimer--;
    } else {
        gLevelDone = -1;
        freeSounds(gLevelSoundMem);
        startTransition(4);
        obj->plan.player.deathTimer = 0xFF;
    }
}

void playerStand(Actor *obj) {
    PlayerPlan *p = &obj->plan.player;

    if (gPadPressed[0] & 0x80) {
        playerStartThrow(obj);
        return;
    }
    if (gPadPressed[0] & 0x10) {
        playerStartJump(obj);
    } else if (gPadMapped[0] & 1) {
        playerStartRollLeft(obj);
    } else if (gPadMapped[0] & 2) {
        playerStartRollRight(obj);
    } else if (gPadMapped[0] & 0x1000) {
        setAnim(&obj->anim, gRunAnims[obj->weapon], 0, 24, 8);
        obj->state = 0;
    } else if (gPadMapped[0] & 0x4000) {
        setAnim(&obj->anim, gRunAnims[obj->weapon], 0, -24, 8);
        obj->state = 0;
    } else if (!(gPadMapped[0] & 8) && (gPadMapped[0] & 4)) {
        playerStartStepLeft(obj);
    } else if (!(gPadMapped[0] & 4) && (gPadMapped[0] & 8)) {
        playerStartStepRight(obj);
    } else if ((gPadMapped[0] & 0x40) && p->reloadTimer == 0) {
        setAnim(&obj->anim, gRunAnims[obj->weapon], 0, 0, 0);
        obj->state = 0;
        obj->fireDelay = 0;
        playerShoot(obj);
    }
    if (gPadMapped[0] & 0x8000) {
        playerTurnLeft(obj);
        return;
    }
    if (gPadMapped[0] & 0x2000) {
        playerTurnRight(obj);
        return;
    }
    playerStopTurn(obj);
}
