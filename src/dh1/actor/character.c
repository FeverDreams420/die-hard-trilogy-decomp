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

extern volatile u16 D_800A3146;
extern volatile u16 D_800A32AE;

#ifdef NON_MATCHING
s16 func_8002501C(void *obj, void *model, s16 fade, s32 shadow, Anim *animp);
#endif

INCLUDE_SDATA("asm/dh1/nonmatchings/actor/character", D_800A2A80);

typedef struct {
    s16 v[3];
} Offset3;
extern Offset3 D_800A2A80;

void func_80031070(void) {
    s16 config = 0;
    Offset3 unused = D_800A2A80;

    if (D_800A2F0C == 11) {
        config = D_800A350C->players[D_800A350C->currentPlayer].padConfig;
    }
    func_800207DC();
    func_8002076C();
    D_800A32AC[0] = func_8005AB1C((s16)gPadHeld[0], config);
    gPadPressed[0] = func_8005AB1C((s16)gPadPressed[0], config);
    D_800A32AE = D_800A3146;
    if (gPadPressed[0] & 0x100) {
        D_800A2A1C += 0x2000;
    }
    if ((s16)D_800A2A1C < 0) {
        D_800A2A1C = 0x1EFF;
    }
}

void func_800311AC(Actor *obj) {
    SVECTOR unused[2];

    func_80039518(obj);
    obj->pos.vx += obj->vel.vx;
    obj->pos.vy += obj->vel.vy;
    obj->pos.vz += obj->vel.vz;
}

void func_80031200(Actor *p) {
    s16 x = p->pos.vx + (D_800A79F0.x << 9);
    s16 z = p->pos.vz + (D_800A79F0.z << 9);

    p->box.cell = x / 1024 + (z / 1024) * 32;
}

void func_80031264(SVECTOR *from) {
    Actor *target;
    s32 dist;
    s32 angle;

    if (D_801F7D50.task != NULL) {
        target = (Actor *)D_801F7D50.task->vals;
        if (from != &target->pos) {
            dist = distanceXZ(from, &target->pos);
            if (dist < D_800A2FBC) {
                angle = (angleXZ(from, &target->pos) - (u16)target->rot.vy) << 20 >> 20;
                if (angle < 0) {
                    angle = -angle;
                }
                if (angle < 0x60) {
                    D_800A2FBC = dist;
                    D_800A3534 = from;
                }
            }
        }
    }
}

extern s16 func_8002501C(void *obj, void *model, s16 fade, s32 arg3, Anim *anim);

void func_80031320(Actor *obj) {
    SVECTOR unused[2];
    s16 n;
    u32 *ot;

    if (obj->state == 8 || obj->state == 4) {
        n = func_8002501C(obj, &obj->rot, 0xFFF, 0, &obj->anim);
    } else {
        n = func_8002501C(obj, &obj->rot, 0xFFF, 1, &obj->anim);
    }
    if (D_800A326C > 8 && n >= 8) {
        if (D_801C1F00 != 0) {
            func_80031ED0(&obj->pos, &obj->rot, obj->kind);
        } else {
            ot = gCurOt + D_800A326C;
            if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                AddPrims(ot, D_800A2FAC + 0x14, D_800A2FAC);
            }
        }
        obj->fired = func_800290D4(obj->weapon, obj->fired);
        func_80031264(&obj->pos);
        if (D_801C1EDA != 0) {
            func_800430AC(&obj->box, 0);
        }
        obj->hidden = 0;
    } else {
        obj->hidden = 1;
    }
}

void func_8003146C(Actor *obj) {
    obj->box.power = 0;
    obj->box.passive = 0;
    if (obj->hidden == 0) {
        func_80042570(&obj->box);
    }
    func_80041C48(&obj->box);
    if (obj->box.hit != 0) {
        obj->pos.vx += obj->box.push.vx;
        obj->pos.vz += obj->box.push.vz;
    }
    obj->box.hit = 0;
    obj->box.x = obj->pos.vx;
    obj->box.y = obj->pos.vy;
    obj->box.z = obj->pos.vz;
    func_80041104(obj);
}

void func_80031500(Actor *obj) {
    obj->box.power = 0;
    obj->box.passive = 0;
    obj->box.hit = 0;
    func_80042570(&obj->box);
    func_80041C48(&obj->box);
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

void func_800315B0(Actor *obj) {
    if (obj->airTime == 0) {
        if (obj->turnRate < 0x20) {
            obj->turnRate = stepTowards(obj->turnRate, 0x20, 8);
        } else {
            obj->turnRate = stepTowards(obj->turnRate, 0x40, 2);
        }
    }
}

void func_80031614(Actor *obj) {
    if (obj->airTime == 0) {
        if (obj->turnRate > -0x20) {
            obj->turnRate = stepTowards(obj->turnRate, -0x20, 8);
        } else {
            obj->turnRate = stepTowards(obj->turnRate, -0x40, 2);
        }
    }
}

void func_80031678(Actor *obj) {
    if (obj->airTime == 0) {
        obj->localVel.vz = stepTowards(obj->localVel.vz, 0, 0x30);
        obj->localVel.vx = stepTowards(obj->localVel.vx, 0, 0x80);
    }
}

void func_800316CC(Actor *obj) {
    obj->controls = D_8008011C;
    if (obj->airTime == 0) {
        obj->localVel.vz = stepTowards(obj->localVel.vz, 0, 0x30);
        obj->localVel.vx = stepTowards(obj->localVel.vx, 0, 0x80);
    }
}

void func_80031728(Actor *obj) {
    obj->localVel.vz = stepTowards(obj->localVel.vz, -0x40, 0x20);
}

void func_8003175C(Actor *obj) {
    if (obj->localVel.vz < 0x40) {
        obj->localVel.vz = stepTowards(obj->localVel.vz, 0x40, 0x18);
    } else {
        obj->localVel.vz = stepTowards(obj->localVel.vz, 0x60, 2);
    }
}

void func_800317B0(Actor *obj) {
    obj->rot.vy = stepAngleTowards(obj->rot.vy, obj->snapYaw, 0x80);
    if (obj->rot.vy == obj->snapYaw) {
        obj->controls = D_8008011C;
    }
}

void func_80031804(s16 i) {
    D_8007C42C[i] = D_800A2A24;
}

void func_80031828(Actor *p) {
    u16 pressed = D_800A32AC[0];
    u16 held = gPadPressed[0];

    if (pressed & 0x1000) {
        func_80031804(0xB);
    }
    if (pressed & 0x20) {
        func_80031804(9);
    }
    if (pressed & 0x1000) {
        func_80031804(1);
    }
    if (pressed & 0x8000) {
        func_80031804(3);
    }
    if (pressed & 0x2000) {
        func_80031804(4);
    }
    if (pressed & 0x4000) {
        func_80031804(0xF);
    }
    if (pressed & 0x2000) {
        func_80031804(0x11);
    }
    if (pressed & 0x8000) {
        func_80031804(0x10);
    }
    switch (p->weapon) {
    case 1:
        if ((held & 0x80) && p->fireDelay >= 3) {
            func_80031804(5);
            p->fireDelay = 0;
            p->fired = -1;
        }
        break;
    case 2:
    case 5:
        if ((pressed & 0x80) && p->fireDelay >= 0x1F) {
            func_80031804(5);
            p->fireDelay = 0;
            p->ammo--;
        }
        break;
    case 3:
        if ((pressed & 0x80) && p->fireDelay >= 3) {
            func_80031804(5);
            p->fireDelay = 0;
            p->ammo--;
        }
        break;
    case 4:
    case 6:
        if ((pressed & 0x80) && p->fireDelay >= 6) {
            func_80031804(5);
            p->fireDelay = 0;
            p->ammo--;
        }
        break;
    }
    if (p->ammo == 0) {
        if (p->weapon != 1) {
            func_80051778(1, -1);
        }
        p->weapon = 1;
    }
    if (++p->fireDelay > 0x78) {
        p->fireDelay = 0x78;
    }
    if (pressed & 0x10) {
        func_80031804(6);
    }
    func_80031804(0xA);
}

void func_80031A5C(Actor *obj) {
    u16 *e = (u16 *)D_800A353C[obj->anim.id].p;

    if (obj->airTime == 0) {
        obj->fallSpeed = 200;
        setAnim(&obj->anim, 0x12, e[10], 0xB8, 1);
    }
}

void func_80031AB8(Actor *obj) {
    u16 *e = (u16 *)D_800A353C[obj->anim.id].p;
    s32 tmp;
    s16 floor;

    if (D_8007C432 != D_800A2A24 && D_8007C434 != D_800A2A24) {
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
        floor = func_80023E80(obj, &tmp, &tmp);
    }
    if (floor >= obj->pos.vy) {
        if (obj->airTime != 0) {
            setAnim(&obj->anim, D_8007C560[obj->weapon], 0, 0xA4, 4);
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

s16 func_80031C58(Anim *anim) {
    AnimInfo *info = (AnimInfo *)D_800A353C[anim->id].p;
    s16 t;
    s16 len;
    s16 frame;
    s16 from;
    s16 to;
    s16 a;
    s16 wrap;

    t = ABS((s32)(anim->time % info->len));
    frame = t / info->step;
    D_800A2EFC = (t % info->step) * info->scale >> 12;
    if (frame == 0) {
        from = 0;
        to = info->frames[0].v[26].vz;
    } else {
        from = info->frames[frame - 1].v[26].vz;
        to = info->frames[frame].v[26].vz;
    }
    a = lerp12(from, to, D_800A2EFC);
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
    D_800A2EFC = (t % info->step) * info->scale >> 12;
    if (frame == 0) {
        from = 0;
        to = info->frames[0].v[26].vz;
    } else {
        from = info->frames[frame - 1].v[26].vz;
        to = info->frames[frame].v[26].vz;
    }
    return a - (wrap + lerp12(from, to, D_800A2EFC));
}
