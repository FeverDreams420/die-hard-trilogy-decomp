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

void func_8005ABA8(Actor *obj) {
    ColliderList *list;
    Collider *probe;
    s32 a;
    s16 floor;
    s16 ground;
    s16 landed;
    SVECTOR unused[3];
    char nl[2] = "\r\n";

    list = D_801F7D28->list;
    func_80039518(obj);
    obj->pos.vx += obj->vel.vx;
    obj->pos.vz += obj->vel.vz;
    obj->rot.vy += obj->turnRate;
    func_80031200(obj);
    obj->box.floor = -1;
    obj->box.power = 0;
    obj->box.passive = 0;
    probe = &obj->box;
    obj->box.x = obj->pos.vx;
    obj->box.y = obj->pos.vy;
    obj->box.z = obj->pos.vz;
    func_80042570(probe);
    func_80041C48(probe);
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
    ground = func_8005D780(obj);
    floor = obj->box.floor;
    func_80023E80(obj, &a, &a);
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
                    setAnim(&obj->anim, D_8007C570[obj->weapon], 0, -200, 3);
                } else if (obj->localVel.vz > 0) {
                    setAnim(&obj->anim, D_8007C570[obj->weapon], 0, 200, 3);
                } else {
                    setAnim(&obj->anim, D_8007C550[obj->weapon], 0, 0, 3);
                    obj->state = 0xC;
                }
                obj->fallSpeed = 0;
                obj->pos.vy = floor;
                obj->localVel.vx = 0;
            }
        }
        if (landed == 0) {
            if (D_801C1EF2 != 0) {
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
        obj->pos.vy = func_80023E80(obj, &a, &a);
        if (obj->state == 8) {
            obj->state = 0;
            if (obj->localVel.vz < 0) {
                setAnim(&obj->anim, D_8007C570[obj->weapon], 0, -200, 3);
            } else if (obj->localVel.vz > 0) {
                setAnim(&obj->anim, D_8007C570[obj->weapon], 0, 200, 3);
            } else {
                setAnim(&obj->anim, D_8007C550[obj->weapon], 0, 0, 3);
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

void func_8005B0F0(Actor *obj) {
    if (obj->turnRate > -0x20) {
        obj->turnRate = stepTowards(obj->turnRate, -0x20, 8);
    } else {
        obj->turnRate = stepTowards(obj->turnRate, -0x40, 2);
    }
}

void func_8005B144(Actor *obj) {
    if (obj->turnRate < 0x20) {
        obj->turnRate = stepTowards(obj->turnRate, 0x20, 8);
    } else {
        obj->turnRate = stepTowards(obj->turnRate, 0x40, 2);
    }
}

void func_8005B198(Actor *obj) {
    obj->turnRate = stepTowards(obj->turnRate, 0, 0x10);
}

void func_8005B1CC(Actor *obj) {
    obj->anim.speed = stepTowards(obj->anim.speed, 200, 24);
    obj->localVel.vz = func_80031C58(&obj->anim) << 1;
}

void func_8005B210(Actor *obj) {
    obj->anim.speed = stepTowards(obj->anim.speed, -200, 24);
    obj->localVel.vz = func_80031C58(&obj->anim);
}

void func_8005B250(Actor *obj) {
    PlayerPlan *p = &obj->plan.player;

    if (obj->anim.speed != 0) {
        obj->anim.speed = stepTowards(obj->anim.speed, 0, 24);
    }
    obj->localVel.vz = func_80031C58(&obj->anim);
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
        setAnim(&obj->anim, D_8007C550[obj->weapon], 0, 0, 8);
        obj->state = 12;
    }
}

void func_8005B34C(Actor *obj) {
    if (obj->state == 9) {
        return;
    }
    if (obj->state == 0) {
        if (D_800A32AC[0] & 0x1000) {
            obj->localVel.vz = 100;
        } else if (D_800A32AC[0] & 0x4000) {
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
        setAnim(&obj->anim, 0x12, ((u16 *)D_800A353C[18].p)[10], 0xB8, 8);
    }
}

void func_8005B428(Actor *obj) {
    obj->state = 1;
    setAnim(&obj->anim, D_8007C590[obj->weapon], 0, -350, 3);
    obj->localVel.vx = 0x30;
    obj->localVel.vz = 0;
}

void func_8005B488(Actor *obj) {
    obj->state = 2;
    setAnim(&obj->anim, D_8007C590[obj->weapon], 0, 350, 3);
    obj->localVel.vx = -0x30;
    obj->localVel.vz = 0;
}

void func_8005B4E8(Actor *obj) {
    D_800A2E84 = 0;
    obj->state = 5;
    setAnim(&obj->anim, 0x14, 2000, 500, 3);
    obj->localVel.vx = 0x60;
    obj->localVel.vz = 0;
    obj->box.h = 0x1C0;
    obj->anim.flags |= 1;
}

void func_8005B554(Actor *obj) {
    D_800A2E84 = 0;
    obj->state = 6;
    setAnim(&obj->anim, 0x15, 2000, 500, 3);
    obj->localVel.vx = -0x60;
    obj->localVel.vz = 0;
    obj->box.h = 0x1C0;
    obj->anim.flags |= 1;
}

void func_8005B5C0(Actor *obj) {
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
            params[3] += D_801C1EF6;
            func_8004FB78(params);
            obj->plan.player.throwVoiceCount = randRange(3) + 3;
        }
    }
}

void func_8005B6AC(Actor *obj) {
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
    if (D_800A3534 != NULL) {
        func_80028E14(&obj->pos, D_800A3534, &D_800A34B4);
        aim = D_800A34B4.vx;
        if (ABS(D_800A34B4.vx) > 0x180) {
            aim = 0;
        }
    }
    switch (obj->weapon) {
    case 1:
        if (obj->fireDelay != 0) {
            if (!(*D_800A32AC & 0x40)) {
                obj->fireDelay = 0;
            }
            if (obj->fireDelay > 10) {
                obj->fireDelay = 10;
            }
        } else if (*D_800A32AC & 0x40) {
            params[0] = 6;
            params[1] = 0x3FFF;
            params[2] = 0;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            func_8004FB78(params);
            func_80056ADC(&obj->pos, 0x800);
            func_800369FC(obj, 1, 0, 0, aim);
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
            if (*D_800A32AC & 0x40) {
                params[0] = 7;
                params[1] = 0x3FFF;
                params[2] = 0;
                params[3] = 0x400;
                params[4] = 0;
                params[5] = 0;
                func_8004FB78(params);
                func_80056ADC(&obj->pos, 0xA00);
                func_800369FC(obj, 1, 0x40, 0, aim);
                func_800369FC(obj, 1, 0x40, 0, aim);
                func_800369FC(obj, 1, 0x40, 0, aim);
                func_800369FC(obj, 1, 0x40, 0, aim);
                func_800369FC(obj, 1, 0x40, 0, aim);
                func_800369FC(obj, 1, 0x40, 0, aim);
                func_800369FC(obj, 1, 0x40, 0, aim);
                func_800369FC(obj, 1, 0x40, 0, aim);
                fired = -1;
                obj->fired = -1;
                obj->fireDelay = 0x1E;
                if (--obj->ammo != 0) {
                    st->canReload = 0;
                    st->reloadTimer = 10;
                    st->reloading = -1;
                }
            }
        } else if (!(*D_800A32AC & 0x40)) {
            obj->fireDelay = 0;
        }
        break;
    case 3:
        if (obj->fireDelay == 0 && (*D_800A32AC & 0x40)) {
            params[0] = 8;
            params[1] = 0x3FFF;
            params[2] = 0;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            func_8004FB78(params);
            func_80056ADC(&obj->pos, 0xA00);
            func_800369FC(obj, 1, 0, 0, aim);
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
        if (obj->fireDelay == 0 && (*D_800A32AC & 0x40)) {
            params[0] = 9;
            params[1] = 0x3FFF;
            params[2] = 0;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            func_8004FB78(params);
            func_80056ADC(&obj->pos, 0xC00);
            func_800369FC(obj, 2, 0, 0, aim);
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
            if (!(*D_800A32AC & 0x40)) {
                obj->fireDelay = 0;
            }
        } else if (*D_800A32AC & 0x40) {
            params[0] = 7;
            params[1] = 0x3FFF;
            params[2] = 0;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            func_8004FB78(params);
            func_80056ADC(&obj->pos, 0xC00);
            func_800369FC(obj, 10, 0, -1, aim);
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
        if (obj->fireDelay == 0 && (*D_800A32AC & 0x40)) {
            params[0] = 10;
            params[1] = 0x3FFF;
            params[2] = 0;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            func_8004FB78(params);
            func_80056ADC(&obj->pos, 0xE00);
            func_800369FC(obj, 3, 0, 0, aim);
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
        func_80051778(1, -1);
        obj->weapon = 1;
        obj->ammo = 0xF;
        st->canReload = 0;
        st->reloadTimer = 10;
        st->reloading = -1;
    }
    if (D_801C1EF8 != 0) {
        obj->ammo = 999;
    }
    if (*gPadPressed & 0x80) {
        func_8005B5C0(obj);
    }
}

void func_8005BD54(Actor *obj) {
    u16 *e = (u16 *)D_800A353C[obj->anim.id].p;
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
            func_8004FB78(params);
            func_80056ADC(&obj->pos, 1);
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
            func_8004FB78(params);
            func_80056ADC(&obj->pos, 1);
            obj->plan.player.footstep = 0;
        }
        break;
    }
    func_8005B6AC(obj);
    if (obj->state == 7) {
        return;
    }
    if (gPadPressed[0] & 0x10) {
        func_8005B34C(obj);
    } else if (D_800A32AC[0] & 2) {
        func_8005B554(obj);
    } else if (D_800A32AC[0] & 1) {
        func_8005B4E8(obj);
    } else if (!(D_800A32AC[0] & 4) && (D_800A32AC[0] & 8)) {
        func_8005B488(obj);
    } else if (!(D_800A32AC[0] & 4)) {
        setAnim(&obj->anim, D_8007C550[obj->weapon], 0, 0, 8);
        obj->state = 12;
        obj->localVel.vx = 0;
    }
    if (D_800A32AC[0] & 0x8000) {
        func_8005B0F0(obj);
    } else if (D_800A32AC[0] & 0x2000) {
        func_8005B144(obj);
    } else {
        func_8005B198(obj);
    }
}

void func_8005BFCC(Actor *obj) {
    u16 *e = (u16 *)D_800A353C[obj->anim.id].p;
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
            func_8004FB78(params);
            func_80056ADC(&obj->pos, 1);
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
            func_8004FB78(params);
            func_80056ADC(&obj->pos, 1);
            obj->plan.player.footstep = 0;
        }
        break;
    }
    func_8005B6AC(obj);
    if (obj->state == 7) {
        return;
    }
    if (gPadPressed[0] & 0x10) {
        func_8005B34C(obj);
    } else if (D_800A32AC[0] & 1) {
        func_8005B4E8(obj);
    } else if (D_800A32AC[0] & 2) {
        func_8005B554(obj);
    } else if (!(D_800A32AC[0] & 8) && (D_800A32AC[0] & 4)) {
        func_8005B428(obj);
    } else if (!(D_800A32AC[0] & 8)) {
        setAnim(&obj->anim, D_8007C550[obj->weapon], 0, 0, 8);
        obj->state = 12;
        obj->localVel.vx = 0;
    }
    if (D_800A32AC[0] & 0x8000) {
        func_8005B0F0(obj);
    } else if (D_800A32AC[0] & 0x2000) {
        func_8005B144(obj);
    } else {
        func_8005B198(obj);
    }
}

void func_8005C244(Actor *obj) {
    if (D_800A2E84 != 0) {
        setAnim(&obj->anim, D_8007C570[obj->weapon], 0, 0, 0);
        obj->state = 0;
        obj->localVel.vx = 0;
        obj->box.h = 0x380;
        obj->anim.flags &= ~1;
    }
    if (D_800A32AC[0] & 0x8000) {
        func_8005B0F0(obj);
    } else {
        func_8005B198(obj);
    }
}

void func_8005C2E8(Actor *obj) {
    if (D_800A2E84 != 0) {
        setAnim(&obj->anim, D_8007C570[obj->weapon], 0, 0, 0);
        obj->state = 0;
        obj->localVel.vx = 0;
        obj->box.h = 0x380;
        obj->anim.flags &= ~1;
    }
    if (D_800A32AC[0] & 0x2000) {
        func_8005B144(obj);
    } else {
        func_8005B198(obj);
    }
}

void func_8005C38C(Actor *obj) {
    u16 *e = (u16 *)D_800A353C[obj->anim.id].p;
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
            func_8004FB78(params);
            func_80056ADC(&obj->pos, 1);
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
            func_8004FB78(params);
            func_80056ADC(&obj->pos, 1);
            obj->plan.player.footstep = 0;
        }
        break;
    }
    func_8005B6AC(obj);
    if (obj->state == 7) {
        return;
    }
    if (gPadPressed[0] & 0x10) {
        func_8005B34C(obj);
    } else if (D_800A32AC[0] & 1) {
        func_8005B4E8(obj);
    } else if (D_800A32AC[0] & 2) {
        func_8005B554(obj);
    } else if (D_800A32AC[0] & 0x1000) {
        func_8005B1CC(obj);
        D_800A311C = 0x80;
    } else if (D_800A32AC[0] & 0x4000) {
        func_8005B210(obj);
        D_800A311C = -0x40;
    } else if (!(D_800A32AC[0] & 8) && (D_800A32AC[0] & 4)) {
        func_8005B428(obj);
    } else if (!(D_800A32AC[0] & 4) && (D_800A32AC[0] & 8)) {
        func_8005B488(obj);
    } else {
        func_8005B250(obj);
    }
    if (D_800A32AC[0] & 0x8000) {
        func_8005B0F0(obj);
    } else if (D_800A32AC[0] & 0x2000) {
        func_8005B144(obj);
    } else {
        func_8005B198(obj);
    }
}

void func_8005C658(Actor *obj) {
    if (D_800A32AC[0] & 0x8000) {
        func_8005B0F0(obj);
    } else if (D_800A32AC[0] & 0x2000) {
        func_8005B144(obj);
    } else {
        func_8005B198(obj);
    }
    obj->fallSpeed = stepTowards(obj->fallSpeed, -500, 24);
    if (obj->fallSpeed <= 0) {
        obj->state = 8;
    }
}

void func_8005C6F0(Actor *obj) {
    s16 y = obj->box.floor;
    s16 h;
    s32 tmp;

    h = func_80023E80(obj, &tmp, &tmp);
    if (y == -1) {
        y = h;
    } else if (y < h) {
        y = h;
    }
    if (y >= obj->pos.vy) {
        setAnim(&obj->anim, D_8007C570[obj->weapon], 0, 200, 3);
        obj->state = 0;
        obj->fallSpeed = 0;
        obj->pos.vy = y;
        obj->localVel.vx = 0;
    } else {
        obj->fallSpeed = stepTowards(obj->fallSpeed, -500, 24);
    }
    obj->box.floor = -1;
}

void func_8005C7C4(Actor *obj) {
    int *info = D_800A353C[obj->anim.id].p;

    obj->rot.vy = obj->throwYaw;
    if (obj->throwTimer != 0) {
        if (obj->anim.time >= ((u16 *)info)[10]) {
            func_80036FAC(obj, obj->grenadeType);
            obj->grenades[obj->grenadeType]--;
            if (obj->grenades[obj->grenadeType] == 0) {
                func_8005C8D0(obj);
            }
            obj->throwTimer = 0;
        }
    } else if (obj->anim.speed + obj->anim.time >= info[0]) {
        obj->rot.vy = obj->throwYaw;
        setAnim(&obj->anim, D_8007C570[obj->weapon], 0, 0, 0);
        obj->state = 0;
    }
}

void func_8005C8D0(Actor *p) {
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
    func_80051778(p->grenadeType, 0);
}

void func_8005C978(Actor *obj) {
    PlayerPlan *p = &obj->plan.player;

    if (obj->anim.time > 0x400) {
        if (obj->localVel.vz != 0) {
            setAnim(&obj->anim, D_8007C570[obj->weapon], 0, 0, 0);
            obj->state = 0;
        } else {
            setAnim(&obj->anim, D_8007C550[obj->weapon], 0, 0, 0);
            obj->state = 12;
        }
        obj->localVel.vx = 0;
        obj->anim.flags &= ~1;
        p->safeTimer = 20;
    }
    func_8005B198(obj);
}

void func_8005CA3C(Actor *obj) {
}

void func_8005CA44(Actor *obj) {
    if (D_800A2E84 != 0) {
        obj->anim.time = obj->anim.prevTime;
        obj->state = 11;
        obj->anim.speed = 0;
        obj->plan.player.deathTimer = 60;
        D_801F7D50.task = NULL;
    }
    obj->anim.prevTime = obj->anim.time;
    func_8005B198(obj);
}

void func_8005CA98(Actor *obj) {
    if (obj->plan.player.deathTimer != 0) {
        obj->plan.player.deathTimer--;
    } else {
        D_800A32CC = -1;
        func_80050738(D_800A339C);
        func_80052E18(4);
        obj->plan.player.deathTimer = 0xFF;
    }
}

void func_8005CB00(Actor *obj) {
    PlayerPlan *p = &obj->plan.player;

    if (gPadPressed[0] & 0x80) {
        func_8005B5C0(obj);
        return;
    }
    if (gPadPressed[0] & 0x10) {
        func_8005B34C(obj);
    } else if (D_800A32AC[0] & 1) {
        func_8005B4E8(obj);
    } else if (D_800A32AC[0] & 2) {
        func_8005B554(obj);
    } else if (D_800A32AC[0] & 0x1000) {
        setAnim(&obj->anim, D_8007C570[obj->weapon], 0, 24, 8);
        obj->state = 0;
    } else if (D_800A32AC[0] & 0x4000) {
        setAnim(&obj->anim, D_8007C570[obj->weapon], 0, -24, 8);
        obj->state = 0;
    } else if (!(D_800A32AC[0] & 8) && (D_800A32AC[0] & 4)) {
        func_8005B428(obj);
    } else if (!(D_800A32AC[0] & 4) && (D_800A32AC[0] & 8)) {
        func_8005B488(obj);
    } else if ((D_800A32AC[0] & 0x40) && p->reloadTimer == 0) {
        setAnim(&obj->anim, D_8007C570[obj->weapon], 0, 0, 0);
        obj->state = 0;
        obj->fireDelay = 0;
        func_8005B6AC(obj);
    }
    if (D_800A32AC[0] & 0x8000) {
        func_8005B0F0(obj);
        return;
    }
    if (D_800A32AC[0] & 0x2000) {
        func_8005B144(obj);
        return;
    }
    func_8005B198(obj);
}
