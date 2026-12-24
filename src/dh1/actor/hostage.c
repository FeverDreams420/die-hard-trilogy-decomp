#include "common.h"
#include "psyq/libgte.h"
#include "dh1/object.h"
#include "dh1/state.h"
#include "dh1/vec.h"
#include "dh1/world.h"
#include "dh1/actor/boss.h"
#include "dh1/actor/character.h"
#include "dh1/actor/enemy.h"
#include "dh1/actor/hostage.h"
#include "dh1/actor/spawn.h"
#include "dh1/engine/memcard.h"
#include "dh1/engine/sound.h"
#include "dh1/engine/task.h"
#include "dh1/gfx/gte.h"
#include "dh1/gfx/model.h"
#include "dh1/level/collision.h"
#include "dh1/level/level_load.h"
#include "dh1/level/path.h"
#include "dh1/main.h"
#include "dh1/object/item.h"
#include "dh1/object/level_object.h"
#include "dh1/object/weapon.h"
#include "dh1/player/player_state.h"
#include "dh1/ui/hud.h"
#include "dh1/ui/radar.h"
#include "dh1/ui/text.h"
#include "dh1/ui/title.h"

extern char D_8007AA38[];
extern u8 D_800807BC[];
void func_8003B04C(void);
void func_8003BA6C(void);

INCLUDE_DATA("asm/dh1/nonmatchings/actor/hostage", D_800807BC);


void func_80039858(void) {
    Actor *obj = (Actor *)gCurTask->vals;
    s16 anims[5] = { 0x1B, 0x18, 0x19, 0x1A, 0x1C };
    s32 params[6];
    s16 *ids;
    Actor *o;
    s16 id;
    s16 n;
    s16 speed;

    func_80031320(obj);
    func_800514D8(&obj->pos, &obj->rot, obj->drop);
    obj->box.x = obj->pos.vx;
    obj->box.y = obj->pos.vy;
    obj->box.z = obj->pos.vz;
    ids = &obj->plan.args[0];
    if (obj->kind == 15 || obj->kind == 17) {
        func_8003BA6C();
    }
    setAnim(&obj->anim, anims[(s16)randRange(5)], 0, 0xA4, 1);
    obj->anim.flags = 1;
    obj->fallSpeed = 100;
    obj->pathPos = 0;
    switch (obj->kind) {
    case 4:
        id = ids[2];
        break;
    case 8:
    case 18:
        id = ids[1];
        break;
    case 1:
        if (obj->plan.captive.partner != NULL) {
            o = (Actor *)obj->plan.captive.partner->vals;
            o->plan.args[0] = obj->plan.captive.shoutTimer;
            o->plan.captive.freed = -1;
            o->plan.captive.partner = NULL;
        }
        id = 0;
        break;
    case 6:
    case 12:
    case 15:
    case 16:
    case 17:
        D_801F7D58 = NULL;
        D_800A328C = 0;
    default:
        id = 0;
        break;
    }
    if (id != 0) {
        D_800A61B0[id] = -1;
    }
    if (obj->box.damage > 20) {
        params[0] = 0x22;
        params[1] = func_80050974(&obj->pos, 0x3000);
        params[2] = func_800508F0(&obj->pos) * 4;
        params[3] = 0x580;
        params[4] = 0;
        params[5] = 0;
        func_8004FB78(params);
        func_8003D8EC(obj, -1);
        func_8005A22C(&obj->pos, 0x800);
        ((s32 *)gCurTask->vals)[2] = 3;
        gCurTask->func = func_8003BAD8;
    } else {
        func_80041104(obj);
        if (obj->female == 1) {
            n = 0x2B;
        } else {
            n = randRange(2) + 0x29;
        }
        speed = randRange(0xC0) + 0x3A0;
        speed += D_801C1EF0.voicePitch;
        params[0] = n;
        params[1] = func_80050974(&obj->pos, 0x3FFF);
        params[2] = func_800508F0(&obj->pos) * 4;
        params[3] = speed;
        params[4] = 0;
        params[5] = 0;
        func_8004FB78(params);
        func_8005A22C(&obj->pos, 0);
        gCurTask->func = func_8003961C;
    }
    if (D_801C1EF4 != 0) {
        obj->plan.dead.spinTimer = 100;
        obj->state = 8;
    } else {
        obj->plan.dead.spinTimer = 0;
    }
}

INCLUDE_RODATA("asm/dh1/nonmatchings/actor/hostage", D_8007AA38);

extern void func_8003A790(struct Actor *obj, s16 type);

void func_80039B80(void) {
    Actor *obj = (Actor *)gCurTask->vals;
    PathNode *node;
    SVECTOR pos;
    VECTOR unused;
    s32 params[6];
    s16 dist;
    s32 step;
    s16 next;
    s16 a;
    s16 i;

    func_8003E384(obj);
    func_8002A270(&obj->pos, 0);
    dist = func_80043B6C(&pos, obj);
    a = angleXZ(&pos, &obj->pos) & 0xFFF;
    obj->targetRot.vy = a;
    obj->rot.vy = stepAngleTowards(obj->rot.vy, a, 0x80) & 0xFFF;
    if (obj->pathTimer != 0) {
        obj->pathTimer--;
    }
    if ((dist > 0x600 && obj->pathTimer == 0) || (obj->stuckTime > 90 && obj->pathTimer == 0)) {
        obj->pathTimer = randRange(20) + 50;
        obj->stuckCount++;
        obj->stuckTime = 0;
        if (obj->stuckCount & 1) {
            i = 0;
            do {
                next = D_800A3084[obj->fromNode].links[i++];
            } while (next == obj->toNode);
            obj->toNode = next;
            obj->pathPos = 0x1000 - obj->pathPos;
        } else {
            obj->fromNode = func_80039458(obj);
            obj->pathPos = 0;
            obj->goalNode = func_800439A4(obj->goalNode);
            obj->toNode = func_80043770(obj->fromNode, obj->goalNode);
        }
    }

    step = func_80045EF4(obj, dist);
    if (obj->toNode == obj->goalNode) {
        getPathNodePos(obj->toNode, &pos);
        if (distanceXZ(&obj->pos, &pos) < 0x100) {
            func_80049820(10000);
            func_8003A790(obj, 0);
            D_801FBDC8[obj->slot] = NULL;
            func_8003D8EC(obj, 0);
            D_800A61B0[5] = obj->goalNode;
            removeCurrentTask();
        }
    }
    if (obj->pathPos >= 0x1000) {
        node = &D_800A3084[obj->toNode];
        if (node->id != 0 && node->type == 0 && dist > 0x80) {
            obj->pathPos -= step;
            obj->stuckTime++;
        } else if (dist > 0x140) {
            obj->pathPos = 0x1000;
            obj->stuckTime++;
        } else {
            obj->pathPos = 0;
            obj->fromNode = obj->toNode;
            obj->toNode = func_80043770(obj->toNode, obj->goalNode);
            obj->pathTimer = randRange(20) + 50;
            obj->stuckTime = 0;
        }
    }
    func_80031200(obj);
    func_8003146C(obj);
    obj->pos.vy = func_80023E80(obj, (s32 *)&next, (s32 *)&next);
    func_80031320(obj);

    if (obj->box.damage != 0) {
        if (obj->box.damage < 0) {
            obj->stunTimer = 200;
            obj->box.damage = 0;
            gCurTask->saved = gCurTask->func;
            gCurTask->func = func_8003B850;
            return;
        }
        obj->health -= obj->box.damage;
        if (obj->health <= 0) {
            if (D_800A7A20[obj->box.attacker].owner == D_800A336C) {
                func_80049820(-10000);
                params[0] = 0x2F;
                params[1] = 0x3FFF;
                params[2] = 0;
                params[3] = 0x400;
                params[4] = 0;
                params[5] = 1;
                params[3] += D_801C1EF0.voicePitch;
                func_8004FB78(params);
            }
            func_8003A790(obj, 1);
            gCurTask->func = func_80039858;
        }
        obj->box.damage = 0;
    }
}

void func_80039F98(void) {
    Actor *obj = (Actor *)gCurTask->vals;
    s16 anims[3] = { 0x20, 0x21, 3 };
    s32 params[6];
    CaptivePlan *sub;
    SVECTOR *target;
    s16 tmp;
    s32 sound;

    func_8003E384(obj);
    func_8002A270(&obj->pos, 0);
    func_80039584(obj);
    obj->pos.vy = func_80023E80(obj, &tmp, &tmp);
    sub = &obj->plan.captive;
    if (D_801F7D50.task == NULL) {
        return;
    }
    target = (SVECTOR *)D_801F7D50.task->vals;
    obj->anim.speed = 0xA4;
    if (obj->box.damage != 0) {
        if (obj->box.damage < 0) {
            obj->box.damage = 0;
        } else {
            obj->health -= obj->box.damage;
            if (obj->health <= 0) {
                if (D_800A7A20[obj->box.attacker].owner == D_800A336C) {
                    func_80049820(-10000);
                    params[0] = 0x2F;
                    params[1] = 0x3FFF;
                    params[2] = 0;
                    params[3] = 0x400;
                    params[4] = 0;
                    params[5] = 1;
                    params[3] += D_801C1EF0.voicePitch;
                    func_8004FB78(params);
                }
                func_8003A790(obj, 1);
                gCurTask->func = func_80039858;
            }
        }
        obj->box.damage = 0;
    }
    if (distanceXZ(target, &obj->pos) < 0x200) {
        D_800A61B0[4] = -1;
        if (sub->event != 0) {
            D_800A61B0[sub->event] = -1;
        }
        obj->unk15E = 0;
        if (sub->betrays != 0) {
            obj->seesPlayer = 0;
            obj->fromNode = func_80039458(obj);
            obj->goalNode = func_80039458(target);
            obj->toNode = func_80043770(obj->fromNode, obj->goalNode);
            obj->pathPos = 0;
            obj->weapon = 1;
            obj->kind = 2;
            sub->route = 900;
            sub->look = 0;
            sub->event = 0;
            setAnim(&obj->anim, D_8007C560[obj->weapon], 0, 0x52, 3);
            gCurTask->func = func_80047F7C;
            D_801C08F8[sub->slot] = 0;
            gEnemiesLeft++;
            D_800A32F4--;
        } else {
            obj->fromNode = func_80039458(obj);
            obj->goalNode = func_800439A4(obj->fromNode);
            obj->toNode = func_80043770(obj->fromNode, obj->goalNode);
            obj->pathPos = 0;
            params[0] = 0x2E;
            params[1] = 0x3FFF;
            params[2] = 0;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 1;
            params[3] += D_801C1EF0.voicePitch;
            func_8004FB78(params);
            setAnim(&obj->anim, anims[(s16)randRange(3)], 0, 0x52, 3);
            func_80049820(5000);
            if (D_800A307C >= 10 || !(D_800A32DC & 1)) {
                func_8005217C(target, 1);
            }
            gCurTask->func = func_80039B80;
        }
        D_800A32DC++;
        return;
    }
    if (sub->shoutTimer == 0 && obj->hidden == 0) {
        sound = 0x2C;
        if (obj->female == 1) {
            sound = 0x2D;
        }
        params[0] = sound;
        params[1] = func_80050974(&obj->pos, 0x3FFF);
        params[2] = func_800508F0(&obj->pos) * 4;
        params[3] = (s16)randRange(0x100) + 0x380;
        params[4] = 0;
        params[5] = 1;
        params[3] += D_801C1EF0.voicePitch;
        func_8004FB78(params);
    }
    if (sub->shoutTimer != 0) {
        sub->shoutTimer--;
    } else {
        sub->shoutTimer = randRange(0x100) + 0x80;
    }
}

INCLUDE_SDATA("asm/dh1/nonmatchings/actor/hostage", D_800A2AA8);

s16 func_8003A430(void *obj) {
    s16 i;

    for (i = 0; i < 0x14; i++) {
        if (D_801C08F8[i] == 0) {
            D_801C08F8[i] = (s32)obj;
            return i;
        }
    }
    return -1;
}

void func_8003A48C(void) {
    Actor *obj = (Actor *)gCurTask->vals;
    CaptivePlan *sub;
    SVECTOR unused[2];
    s16 tmp;
    s16 cnt;
    s16 ofs;
    u8 *src;
    s16 n;
    s32 *tbl;

    obj->offsetX = 0;
    obj->offsetZ = 0;
    obj->localVel.vx = 0;
    obj->localVel.vy = 0;
    obj->localVel.vz = 0;
    obj->prevPos.vx = obj->pos.vx;
    obj->pos.vy = func_80023E80(obj, (s32 *)&tmp, (s32 *)&tmp);
    obj->prevPos.vy = obj->pos.vy;
    obj->prevPos.vz = obj->pos.vz;
    obj->lookTimer = randRange(20) + 20;
    obj->seesPlayer = 0;
    obj->pathTimer = 100;
    func_80031320(obj);
    sub = &obj->plan.captive;
    if (obj->plan.captive.event >= 0) {
        obj->plan.captive.event += 16;
    } else {
        obj->plan.captive.event = 0;
    }
    sub->shoutTimer = randRange(0x100) + 100;
    if (sub->betrays == -1) {
        sub->betrays = 0;
    }
    if (sub->route == -1) {
        obj->controls = D_800807BC;
        obj->unk15E = -1;
        getPathNodePos(obj->fromNode, &obj->pos);
        switch (sub->look) {
        case 0:
            tmp = 0x1D;
            break;
        case 1:
            tmp = 0x24;
            break;
        case 2:
            tmp = 0x25;
            break;
        }
        gCurTask->func = func_80039F98;
    } else {
        n = sub->route;
        ofs = n << 1;
        cnt = ofs + 1;
        src = D_800A32EC;
        tbl = (s32 *)src;
        src += tbl[ofs];
        sub->count = tbl[cnt];
        for (tmp = 0; tmp < ((s32 *)D_800A32EC)[cnt]; tmp++) {
            sub->path[tmp] = *src++;
        }
        obj->pathTimer = randRange(20) + 50;
        obj->routeIndex = 1;
        obj->fromNode = sub->path[0];
        obj->goalNode = sub->path[1];
        obj->routeIndex = 1;
        obj->toNode = func_80043770(obj->fromNode, obj->goalNode);
        obj->pathPos = 0;
        obj->stuckTime = func_80043D68(obj->fromNode, obj->toNode, obj->pathSpeed);
        if (D_800A2F14 != 0) {
            tmp = 0x21;
            sub->leaves = -1;
        } else {
            tmp = 0x22;
            sub->leaves = 0;
        }
        gCurTask->func = func_8003B04C;
    }
    setAnim(&obj->anim, tmp, (s16)randRange(*D_800A353C[tmp].p), 0x52, 8);
    obj->stuckTime = 0;
    sub->slot = func_8003A430(obj);
    obj->box.hit = 0;
    obj->box.x = obj->pos.vx;
    obj->box.y = obj->pos.vy;
    obj->box.z = obj->pos.vz;
    func_80041104(obj);
}

void func_8003A790(Actor *obj, s16 type) {
    if (obj->plan.captive.slot != -1) {
        D_801C08F8[obj->plan.captive.slot] = 0;
    }
    if (type == 0) {
        D_800A61B0[0] = -1;
        D_800A3184 += 60;
        if (D_800A2F14 == 0) {
            D_800A2F74++;
        }
    }
    if (type == 1) {
        D_800A61B0[1] = -1;
    }
    if (++D_801D2068.history.idx >= 5) {
        D_801D2068.history.idx = 0;
    }
    D_801D2068.history.log[D_801D2068.history.idx][0] = D_801D2068.history.count;
    D_801D2068.history.log[D_801D2068.history.idx][1] = type;
    D_801D2068.history.count++;
}


void func_8003A8A4(void) {
    Actor *obj = (Actor *)gCurTask->vals;
    CaptivePlan *sub;
    Actor *other;
    PathNode *node;
    VECTOR pos;
    VECTOR unused;
    s32 params[6];
    s32 *hdr;
    u8 *src;
    s32 dist;
    s32 step;
    s32 tmp[2];
    s16 a;
    s16 e;
    s16 n;
    s16 k;
    s16 i;

    step = 0;
    func_8003E384(obj);
    sub = &obj->plan.captive;
    switch (sub->state) {
    case 0:
        func_8002A270(&obj->pos, 3);
        dist = func_80043B6C(&pos, obj);
        a = angleXZ((SVECTOR *)&pos, &obj->pos) & 0xFFF;
        obj->targetRot.vy = a;
        obj->rot.vy = stepAngleTowards(obj->rot.vy, a, 0x80) & 0xFFF;
        if (obj->pathTimer != 0) {
            obj->pathTimer--;
        }
        if (dist > 0x600 && obj->pathTimer == 0) {
            if (--obj->routeIndex < 0) {
                obj->routeIndex = 0;
            }
            obj->goalNode = sub->path[obj->routeIndex];
            obj->pathTimer = randRange(20) + 50;
            obj->stuckCount++;
            obj->fromNode = func_80039458(obj);
            obj->pathPos = 0;
            obj->toNode = func_80043770(obj->fromNode, obj->goalNode);
            obj->stuckTime = func_80043D68(obj->fromNode, obj->toNode, obj->pathSpeed);
        }
        if (obj->rot.vy == obj->targetRot.vy && sub->stop == 0) {
            obj->anim.speed = 0xA4;
            obj->localVel.vx = 0;
            obj->localVel.vy = 0;
            obj->localVel.vz = func_80031C58(&obj->anim);
            func_80039518(obj);
            obj->pos.vx += obj->vel.vx;
            obj->pos.vy += obj->vel.vy;
            obj->pos.vz += obj->vel.vz;
            obj->prevPos.vx = obj->pos.vx;
            obj->prevPos.vy = obj->pos.vy;
            obj->prevPos.vz = obj->pos.vz;
            advanceAnim(&obj->anim);
            step = (dist << 12) / 1536;
            step = lerp12(obj->anim.speed * 4, 1, step);
            if (step < 0) {
                step = 0;
            }
            obj->pathPos += step;
        }
        if (obj->pathPos >= 0x1000) {
            node = &D_800A3084[obj->toNode];
            if (node->id != 0 && node->type == 0 && dist > 0x80) {
                obj->pathPos -= step;
                obj->stuckTime++;
            } else if (dist > 0x140) {
                obj->pathPos = 0x1000;
                obj->stuckTime++;
            } else {
                if (obj->toNode == obj->goalNode) {
                    if (++obj->routeIndex >= sub->count) {
                        getPathNodePos(obj->toNode, (SVECTOR *)&pos);
                        if (distanceXZ(&obj->pos, (SVECTOR *)&pos) > 0x80) {
                            obj->pathPos -= step;
                            obj->routeIndex--;
                        } else {
                            sub->route = -1;
                            sub->state++;
                            setAnim(&obj->anim, 0x1F, 0, 0xA4, 0x10);
                        }
                        break;
                    }
                    obj->goalNode = sub->path[obj->routeIndex];
                    obj->pathPos = 0;
                    obj->fromNode = obj->toNode;
                    obj->toNode = func_80043770(obj->toNode, obj->goalNode);
                    obj->stuckTime = func_80043D68(obj->fromNode, obj->toNode, obj->pathSpeed);
                } else {
                    obj->pathPos = 0;
                    obj->fromNode = obj->toNode;
                    obj->toNode = func_80043770(obj->toNode, obj->goalNode);
                    obj->stuckTime = func_80043D68(obj->fromNode, obj->toNode, obj->pathSpeed);
                }
            }
        }
        break;
    case 1:
        advanceAnim(&obj->anim);
        if (obj->anim.time >= 0x400) {
            obj->anim.time = 0x400;
            obj->anim.speed = 0;
            sub->state++;
        }
        break;
    case 2:
        if (sub->color != -1) {
            func_8002A270(&obj->pos, sub->color);
        }
        break;
    case 3:
        advanceAnim(&obj->anim);
        func_8002A270(&obj->pos, 0);
        if (--sub->count < 0) {
            func_8003BA6C();
            if (sub->route != -1) {
                e = sub->route;
                n = (e << 1) + 1;
                k = e << 1;
                src = D_800A32EC;
                src += ((s32 *)D_800A32EC)[k];
                hdr = (s32 *)D_800A32EC;
                sub->count = hdr[n];
                for (i = 0; i < ((s32 *)D_800A32EC)[n]; i++) {
                    sub->path[i] = *src++;
                }
                obj->fromNode = sub->path[0];
                obj->goalNode = sub->path[1];
                obj->routeIndex = 1;
                gCurTask->func = func_8003B04C;
            } else {
                obj->fromNode = func_80039458(obj);
                obj->goalNode = func_800439A4(obj->fromNode);
                gCurTask->func = func_80039B80;
            }
            obj->toNode = func_80043770(obj->fromNode, obj->goalNode);
            obj->pathPos = 0;
            obj->stuckTime = func_80043D68(obj->fromNode, obj->toNode, obj->pathSpeed);
            obj->controls = D_8008011C;
            obj->pathTimer = randRange(20) + 50;
            setAnim(&obj->anim, 4, 0, 0x52, 3);
            func_80049820(5000);
        }
        break;
    }
    if (sub->freed != 0) {
        sub->state = 3;
        sub->freed = 0;
        sub->killed = 0;
        sub->count = 60;
        D_800A61B0[4] = -1;
        obj->anim.speed = 0xA4;
        setAnim(&obj->anim, 0x23, 0, 0xF6, 3);
        if (sub->event != 0) {
            D_800A61B0[sub->event] = -1;
        }
    }
    func_80031200(obj);
    func_8003146C(obj);
    obj->pos.vy = func_80023E80(obj, tmp, tmp);
    func_80031320(obj);
    if (obj->box.damage != 0 || sub->killed != 0) {
        if (obj->box.damage >= 0) {
            obj->health -= obj->box.damage;
            if (obj->health <= 0) {
                gCurTask->func = func_80039858;
                D_800A61B0[1] = -1;
                if (D_800A7A20[obj->box.attacker].owner == D_800A336C) {
                    func_80049820(-10000);
                    params[0] = 0x2F;
                    params[1] = 0x3FFF;
                    params[2] = 0;
                    params[3] = 0x400;
                    params[4] = 0;
                    params[5] = 1;
                    params[3] += D_801C1EF0.voicePitch;
                    func_8004FB78(params);
                }
                func_8003A790(obj, 1);
                sub->state = -1;
                sub->killed = -1;
                if (sub->partner != NULL) {
                    other = (Actor *)sub->partner->vals;
                    other->plan.captive.partner = NULL;
                    other->plan.captive.stop = -1;
                }
            }
        }
        obj->box.damage = 0;
    }
}

void func_8003B04C(void) {
    Actor *obj = (Actor *)gCurTask->vals;
    CaptivePlan *sub;
    PathNode *node;
    SVECTOR *target;
    VECTOR pos;
    VECTOR at;
    s32 params[6];
    s32 dist;
    s32 step;
    s16 tmp;
    s16 a;
    s16 j;

    func_8003E384(obj);
    func_8002A270(&obj->pos, 0);
    dist = func_80043B6C(&pos, obj);
    a = angleXZ((SVECTOR *)&pos, &obj->pos) & 0xFFF;
    obj->targetRot.vy = a;
    obj->rot.vy = stepAngleTowards(obj->rot.vy, a, 0x80) & 0xFFF;
    sub = &obj->plan.captive;
    if (obj->pathTimer != 0) {
        obj->pathTimer--;
    }
    if ((dist > 0x600 && obj->pathTimer == 0) || (obj->stuckTime > obj->stuckLimit && obj->pathTimer == 0)) {
        obj->pathTimer = randRange(20) + 50;
        obj->stuckTime = 0;
        obj->stuckLimit = randRange(20) + 90;
        switch (obj->stuckCount) {
        case 0:
            if (--obj->routeIndex < 0) {
                obj->routeIndex = 0;
            }
            obj->goalNode = sub->path[obj->routeIndex];
            obj->fromNode = func_80039458(obj);
            obj->pathPos = 0;
            obj->toNode = func_80043770(obj->fromNode, obj->goalNode);
            break;
        case 1:
            j = 0;
            do {
                tmp = D_800A3084[obj->fromNode].links[j++];
            } while (tmp == obj->toNode);
            obj->toNode = tmp;
            obj->pathPos = 0x1000 - obj->pathPos;
            break;
        case 2:
            setAnim(&obj->anim, D_8007C550[obj->weapon], 0, 0x52, 8);
            obj->stuckCount = randRange(60) + 15;
            obj->box.w = 100;
            gCurTask->saved = gCurTask->func;
            gCurTask->func = func_800495F8;
            return;
        }
        obj->stuckCount++;
    }
    step = func_80045EF4(obj, dist);
    if (sub->leaves != 0 && obj->toNode == obj->goalNode && obj->routeIndex == sub->count - 1) {
        getPathNodePos(obj->toNode, (SVECTOR *)&at);
        if (distanceXZ((SVECTOR *)&at, &obj->pos) < 0x400) {
            obj->pathPos = 0x1000;
            dist = 0;
        }
    }
    if (obj->pathPos >= 0x1000) {
        node = &D_800A3084[obj->toNode];
        if (node->id != 0 && node->type == 0 && dist > 0x80) {
            obj->pathPos -= step;
            obj->stuckTime++;
        } else if (dist > 0x140) {
            obj->pathPos = 0x1000;
            obj->stuckTime++;
        } else {
            obj->stuckTime = 0;
            obj->pathPos = 0;
            if (obj->toNode == obj->goalNode) {
                if (++obj->routeIndex >= sub->count) {
                    if (sub->leaves == 0) {
                        obj->localVel.vx = 0;
                        obj->localVel.vy = 0;
                        obj->localVel.vz = 0;
                        setAnim(&obj->anim, 0x1D, 0, 0x52, 8);
                        gCurTask->func = func_80039F98;
                    } else {
                        func_80049820(10000);
                        func_8003A790(obj, 0);
                        D_801FBDC8[obj->slot] = NULL;
                        func_8003D8EC(obj, 0);
                        D_800A61B0[5] = obj->goalNode;
                        removeCurrentTask();
                    }
                }
                obj->goalNode = sub->path[obj->routeIndex];
            }
            obj->fromNode = obj->toNode;
            obj->toNode = func_80043770(obj->toNode, obj->goalNode);
            obj->pathTimer = randRange(20) + 50;
        }
    }
    if (sub->leaves == 0 && D_801F7D50.task != NULL) {
        target = (SVECTOR *)D_801F7D50.task->vals;
        if (distanceXZ(target, &obj->pos) < 0x200) {
            D_800A61B0[4] = -1;
            if (sub->event != 0) {
                D_800A61B0[sub->event] = -1;
            }
            if (sub->betrays != 0) {
                obj->seesPlayer = 0;
                obj->fromNode = func_80039458(obj);
                obj->goalNode = func_80039458((Actor *)target);
                obj->toNode = func_80043770(obj->fromNode, obj->goalNode);
                obj->pathPos = 0;
                obj->weapon = 1;
                obj->kind = 2;
                sub->route = 900;
                sub->look = 0;
                sub->event = 0;
                setAnim(&obj->anim, D_8007C560[obj->weapon], 0, 0x52, 3);
                gCurTask->func = func_80047F7C;
                D_801C08F8[sub->slot] = 0;
                gEnemiesLeft++;
                D_800A32F4--;
            } else {
                obj->fromNode = func_80039458(obj);
                obj->goalNode = func_800439A4(obj->fromNode);
                obj->toNode = func_80043770(obj->fromNode, obj->goalNode);
                obj->pathPos = 0;
                params[0] = 0x2E;
                params[1] = 0x3FFF;
                params[2] = 0;
                params[3] = 0x400;
                params[4] = 0;
                params[5] = 1;
                params[3] += D_801C1EF0.voicePitch;
                func_8004FB78(params);
                setAnim(&obj->anim, 0x20, 0, 0x52, 3);
                func_80049820(5000);
                if (D_800A307C >= 10 || D_800A32DC == 0) {
                    func_8005217C(target, 1);
                }
                D_800A32DC++;
                gCurTask->func = func_80039B80;
            }
        }
    }
    func_80031200(obj);
    func_8003146C(obj);
    obj->pos.vy = func_80023E80(obj, (s32 *)&tmp, (s32 *)&tmp);
    func_80031320(obj);
    if (obj->box.damage != 0 || sub->killed != 0) {
        if (obj->box.damage < 0) {
            obj->stunTimer = 200;
            obj->box.damage = 0;
            gCurTask->saved = gCurTask->func;
            gCurTask->func = func_8003B850;
            return;
        }
        obj->health -= obj->box.damage;
        if (obj->health <= 0) {
            if (D_800A7A20[obj->box.attacker].owner == D_800A336C) {
                func_80049820(-10000);
                params[0] = 0x2F;
                params[1] = 0x3FFF;
                params[2] = 0;
                params[3] = 0x400;
                params[4] = 0;
                params[5] = 1;
                params[3] += D_801C1EF0.voicePitch;
                func_8004FB78(params);
            }
            gCurTask->func = func_80039858;
            D_800A61B0[1] = -1;
            sub->state = -1;
            func_8003A790(obj, 1);
        }
        obj->box.damage = 0;
    }
}


void func_8003B850(void) {
    Actor *obj = (Actor *)gCurTask->vals;
    s32 tmp;

    func_8003E384(obj);
    func_8003146C(obj);
    obj->pos.vy = func_80023E80(obj, &tmp, &tmp);
    func_80031320(obj);
    func_8002A270(&obj->pos, obj->kind != 4 ? 4 : 0);
    if (obj->stunTimer == 0) {
        gCurTask->func = gCurTask->saved;
        return;
    }
    obj->stunTimer--;
    if (obj->box.damage != 0) {
        if (obj->box.damage < 0) {
            obj->stunTimer = 200;
        } else {
            obj->health -= obj->box.damage;
            if (obj->health <= 0) {
                if (D_800A7A20[obj->box.attacker].owner == D_800A336C) {
                    if (obj->kind == 4) {
                        func_80049820(-10000);
                    } else {
                        func_80049820(5000);
                    }
                } else {
                    func_80049820(5);
                }
                gCurTask->func = func_80039858;
            }
        }
        obj->box.damage = 0;
    }
}

typedef struct {
    u8 top[4];
    u8 bottom[4];
} TextColors;
extern TextColors D_800A2AA8;

void func_8003B9B0(void) {
    ExtraLifeText *data = (ExtraLifeText *)gCurTask->vals;
    TextColors colors = D_800A2AA8;

    if (data->timer & 8) {
        drawText(160, D_800A33C4 - 30, D_8008B36C, 0x600, 0x3C0, colors.top, colors.bottom);
    }
    if (data->timer != 0) {
        data->timer--;
    } else {
        removeCurrentTask();
    }
}

void func_8003BA6C(void) {
    struct Task *task;
    ExtraLifeText *data;
    s16 *count = &D_801D2068.status.lives;

    if (*count != 15) {
        task = createTask(func_8003B9B0, 1, 4);
        if (task != NULL) {
            data = task->vals;
            data->timer = 0x70;
            data->unk0 = 0;
            (*count)++;
        }
    }
}

void func_8003BAD8(void) {
    s32 *t = (s32 *)gCurTask->vals;

    if (t[2] != 0) {
        t[2]--;
    } else {
        removeCurrentTask();
    }
}

void func_8003BB20(void) {
    if (D_800A3184 != 0) {
        drawText(160, D_800A33C4 - 50, D_8007AA38, 0x300, 0x200, D_800A2A30, D_800A2A38);
        D_800A3184--;
    }
}
