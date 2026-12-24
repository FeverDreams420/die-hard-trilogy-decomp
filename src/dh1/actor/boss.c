#include "common.h"
#include "psyq/libgte.h"
#include "dh1/object.h"
#include "dh1/psyq.h"
#include "dh1/state.h"
#include "dh1/vec.h"
#include "dh1/world.h"
#include "dh1/actor/boss.h"
#include "dh1/actor/character.h"
#include "dh1/actor/enemy.h"
#include "dh1/actor/hostage.h"
#include "dh1/actor/spawn.h"
#include "dh1/effect/effect.h"
#include "dh1/engine/sound.h"
#include "dh1/engine/task.h"
#include "dh1/gfx/camera.h"
#include "dh1/gfx/draw.h"
#include "dh1/gfx/gte.h"
#include "dh1/gfx/model.h"
#include "dh1/level/collision.h"
#include "dh1/level/floor_intro.h"
#include "dh1/level/level_flow.h"
#include "dh1/level/level_load.h"
#include "dh1/level/path.h"
#include "dh1/main.h"
#include "dh1/object/breakable.h"
#include "dh1/object/level_object.h"
#include "dh1/object/scenery.h"
#include "dh1/ui/high_score.h"
#include "dh1/ui/menu.h"
#include "dh1/ui/radar.h"
#include "dh1/ui/text.h"
#include "dh1/ui/title.h"

extern VECTOR D_8007B564;
extern SVECTOR D_800A2BF0;
extern SVECTOR D_800A2BF8;
extern SVECTOR D_800A2C00;
extern s16 D_800A34F8;
extern u8 *D_801D7228;
extern struct Task *D_801F7D78;
void func_80067A28();
s32 func_80067A30();

extern void func_80065F10(Actor *leader, s16 circle);

void func_80064088(void) {
    Actor *obj = (Actor *)gCurTask->vals;
    NoiseList *path = D_801F7D70->vals;
    SVECTOR pos;
    VECTOR unused;
    SVECTOR d;
    s32 sound[6];
    s16 sxy[2];
    s32 z;
    s16 tmp;
    BossPlan *route;
    SVECTOR *target;
    PathNode *node;
    s16 dist;
    s16 circle;
    s32 step;
    s32 lim;
    s32 diff;
    s16 next;

    func_8003E384(obj);
    step = 0;
    D_800A61B0[9] = -1;
    route = &obj->plan.boss;
    if (D_801F7D50.task == NULL) {
        target = (SVECTOR *)D_801F7D44->vals;
    } else {
        target = (SVECTOR *)D_801F7D50.task->vals;
    }
    func_8002A270(&obj->pos, 4);
    dist = 0;
    if (route->wait != 0) {
        route->wait--;
    } else if (route->orders != route->baseOrders) {
        route->orders = route->baseOrders;
    }
    switch (route->state) {
    case 0:
        tmp = func_80056B8C(&obj->pos, obj->hearRange);
        if (tmp != -1) {
            obj->pathTimer = (s16)randRange(20) + 40;
            obj->noticeTimer = 10;
            route->state = 3;
            route->absent = 5;
            obj->targetRot.vy = angleXZ(&path->pos[tmp], &obj->pos) & 0xFFF;
        } else {
            dist = func_80043B6C(&pos, obj);
            obj->targetRot.vy = angleXZ(&pos, &obj->pos) & 0xFFF;
        }
        break;
    case 1:
        d.vx = obj->pos.vx - target->vx;
        d.vy = obj->pos.vy - target->vy;
        d.vz = obj->pos.vz - target->vz;
        dist = func_80043B0C(&d);
        pos.vx = target->vx + (d.vx << 10) / dist;
        pos.vy = target->vy + (d.vy << 10) / dist;
        pos.vz = target->vz + (d.vz << 10) / dist;
        obj->targetRot.vy = angleXZ(&pos, &obj->pos) & 0xFFF;
        break;
    case 2:
        pos.vx = target->vx;
        pos.vy = target->vy;
        pos.vz = target->vz;
        obj->targetRot.vy = angleXZ(&pos, &obj->pos) & 0xFFF;
        break;
    case 3:
        route->absent = 5;
        obj->lookTimer = 0;
        if (obj->rot.vy == obj->targetRot.vy) {
            route->state = 0;
        }
        break;
    default:
        dist = 0x1000;
        obj->stuckTime = 999;
        obj->pathTimer = 0;
        break;
    }
    node = &D_800A3084[obj->toNode];
    circle = 0;
    if (node->id != 0 && node->type == 0) {
        circle = -(route->state != 2);
    }
    func_80065F10(obj, circle);
    obj->rot.vy = stepAngleTowards(obj->rot.vy, obj->targetRot.vy, 0x80) & 0xFFF;
    if (route->state != 2) {
        if ((dist > 0x600 && obj->pathTimer == 0) || (obj->stuckTime > 90 && obj->pathTimer == 0)) {
            obj->pathTimer = (s16)randRange(20) + 50;
            obj->pathPos = 0;
            obj->stuckTime = 0;
            obj->stuckCount++;
            obj->fromNode = func_80039458(obj);
            obj->toNode = func_80043770(obj->fromNode, obj->goalNode);
        }
        if (route->guards >> 1 >= route->absent) {
            route->absent = 0;
        }
        if (obj->rot.vy == obj->targetRot.vy && route->absent == 0) {
            if (obj->pathTimer != 0) {
                obj->pathTimer--;
            }
            if (route->orders == 5) {
                obj->anim.speed = 0x100;
            } else {
                obj->anim.speed = 0xA4;
            }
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
                obj->pathPos = 0;
                obj->stuckTime = 0;
                obj->pathTimer = (s16)randRange(20) + 40;
                if (obj->toNode == obj->goalNode) {
                    switch (route->orders) {
                    case 1:
                        obj->goalNode = randomPathNode(obj->toNode);
                        break;
                    case 2:
                    case 5:
                        if (D_801F7D50.task == NULL) {
                            obj->goalNode = randomPathNode(obj->toNode);
                        } else {
                            obj->goalNode = func_80039458((Actor *)target);
                        }
                        break;
                    case 3:
                        if (++obj->routeIndex >= route->count) {
                            obj->routeIndex = 0;
                        }
                        obj->goalNode = route->path[obj->routeIndex];
                        break;
                    }
                }
                obj->fromNode = obj->toNode;
                obj->toNode = func_80043770(obj->toNode, obj->goalNode);
            }
        }
    }
    obj->lookTimer--;
    if (D_801F7D50.task == NULL) {
        obj->lookTimer++;
    }
    if (obj->lookTimer < 0) {
        obj->lookTimer = (s16)randRange(10) + 10;
        diff = angleXZ(target, &obj->pos);
        tmp = diff;
        diff -= (u16)obj->rot.vy + (u16)obj->headYaw;
        diff = (diff << 20) >> 20;
        tmp = diff;
        if (ABS(diff) < obj->sightAngle) {
            if (func_80042DD0(&obj->pos, target, 0)) {
                switch (route->state) {
                case 0:
                    route->state = 1;
                    break;
                case 1:
                    lim = 0xC00;
                    if (route->orders == 5) {
                        lim = 0x800;
                    }
                    if (distanceXZ(target, &obj->pos) < lim) {
                        route->state = 2;
                    }
                    break;
                case 2:
                    lim = 0x1000;
                    if (route->orders == 5) {
                        lim = 0xC00;
                    }
                    if (distanceXZ(target, &obj->pos) > lim) {
                        route->state = 1;
                    } else if (route->guards == 0) {
                        gCurTask->saved = gCurTask->func;
                        gCurTask->func = func_80044E9C;
                        return;
                    }
                    break;
                }
            } else if (route->state != 0) {
                switch (route->orders) {
                case 1:
                    obj->pathPos = 0;
                    obj->pathTimer = (s16)randRange(20) + 40;
                    obj->stuckTime = 0;
                    obj->fromNode = func_80039458(obj);
                    obj->goalNode = randomPathNode(obj->fromNode);
                    obj->toNode = func_80043770(obj->fromNode, obj->goalNode);
                    route->state = 0;
                    break;
                case 2:
                case 5:
                    obj->pathPos = 0;
                    obj->pathTimer = (s16)randRange(20) + 40;
                    obj->stuckTime = 0;
                    obj->fromNode = func_80039458(obj);
                    obj->goalNode = func_80039458((Actor *)target);
                    obj->toNode = func_80043770(obj->fromNode, obj->goalNode);
                    route->state = 0;
                    break;
                case 3:
                    obj->pathPos = 0;
                    obj->pathTimer = (s16)randRange(20) + 40;
                    obj->stuckTime = 0;
                    obj->fromNode = func_80039458(obj);
                    next = route->path[(s16)randRange(route->count)];
                    obj->goalNode = next;
                    obj->toNode = func_80043770(obj->fromNode, next);
                    route->state = 0;
                    break;
                }
            }
        }
    }
    func_80031200(obj);
    if (route->state == 2 || route->guards == 0) {
        func_8003146C(obj);
    } else {
        func_80031500(obj);
    }
    obj->pos.vy = func_80023E80(obj, (s32 *)&tmp, (s32 *)&tmp);
    func_80031320(obj);
    LoadAverageShort12(&obj->pos, &gCameraPos, 0x1000, -0x1000, &D_800A349C);
    ApplyMatrix(&D_801C0B64, &D_800A349C, &D_801C1EC4);
    RotMatrix(&obj->rot, &D_801FB868);
    SetRotMatrix(&D_801FB868);
    func_80070C9C(&D_801FB868, &D_801C1EC4);
    SetTransMatrix(&D_801FB868);
    D_800A34B4.vx = 0;
    D_800A34B4.vy = -0x600;
    D_800A34B4.vz = 0;
    z = RotTransPers(&D_800A34B4, (s32 *)sxy, &D_800A2EFC, &D_800A3394) >> 1;
    D_800A326C = z;
    if (z > 8 && z < D_800A2A22 + 0x200) {
        D_800A3104 = D_800A326C;
        dist = lerp12(0xC00, 0x600, z * 4);
        drawText(sxy[0], sxy[1], "BOSS", (s16)dist,
                      (s16)lerp12(0x600, 0x300, D_800A326C * 4), D_800A2A3C, D_800A2A40);
    }
    route->absent = 0;
    if (route->lost != 0) {
        switch (route->lossOrders) {
        case 0:
        case 2:
        case 3:
            break;
        case 1:
            route->wait = route->regroupTime;
            route->orders = route->lossOrders;
            break;
        case 5:
            route->state = 1;
            route->wait = route->regroupTime;
            route->orders = route->lossOrders;
            break;
        case 4:
            D_800A61B0[8] = -1;
            break;
        case 6:
            D_800A61B0[7] = -1;
            break;
        }
        route->lost--;
    }
    if (route->guards == 0 && obj->box.damage > 0) {
        obj->health -= obj->box.damage;
        if (obj->health <= 0) {
            sound[0] = 0x37;
            sound[1] = 0x3FFF;
            sound[2] = 0;
            sound[3] = 0x400;
            sound[4] = 0;
            sound[5] = 1;
            sound[3] = D_801C1EF6 + 0x400;
            func_8004FB78(sound);
            func_80049820(100000);
            D_800A328C = 0;
            *(void (**)())&gCurTask->func = func_80039858;
            D_801F7D58 = NULL;
            D_800A61B0[2] = -1;
        }
    }
    obj->box.damage = 0;
}

extern void func_80065B74(Actor *parent, s16 anim, s16 f2, s16 f4, s16 f102);

void func_80064D80(void) {
    Actor *obj = (Actor *)gCurTask->vals;
    BossPlan *sub = &obj->plan.boss;
    Actor *tv;
    u8 *src;
    s16 anim, f2, f4, f5;
    s16 n, cnt, i, e;
    s32 *hdr;

    anim = 10;
    f2 = 4;
    f4 = 1;
    f5 = 0;
    if (D_801F7D50.task == NULL) {
        tv = (Actor *)D_801F7D44->vals;
    } else {
        tv = (Actor *)D_801F7D50.task->vals;
    }
    switch (obj->kind) {
    case 6:
        sub->orders = 1;
        sub->regroupTime = 0;
        sub->baseOrders = 1;
        sub->lossOrders = 0;
        obj->goalNode = randomPathNode(obj->fromNode);
        break;
    case 12:
        anim = 11;
        f2 = 6;
        sub->orders = 2;
        sub->regroupTime = 600;
        sub->baseOrders = 2;
        sub->lossOrders = 1;
        f4 = 3;
        f5 = 0;
        if (D_801F7D50.task == NULL) {
            obj->goalNode = randomPathNode(obj->fromNode);
        } else {
            obj->goalNode = func_80039458(tv);
        }
        break;
    case 15:
        anim = 13;
        f2 = 6;
        sub->orders = 1;
        sub->regroupTime = 600;
        sub->baseOrders = 1;
        sub->lossOrders = 5;
        f4 = 2;
        f5 = 0;
        obj->goalNode = randomPathNode(obj->fromNode);
        break;
    case 16:
        e = sub->route;
        cnt = (e << 1) + 1;
        n = e << 1;
        src = D_800A32EC;
        src += ((s32 *)D_800A32EC)[n];
        hdr = (s32 *)D_800A32EC;
        sub->count = hdr[cnt];
        for (i = 0; i < ((s32 *)D_800A32EC)[cnt]; i++) {
            sub->path[i] = *src++;
        }
        anim = 13;
        f4 = 4;
        sub->orders = 3;
        sub->regroupTime = 900;
        sub->baseOrders = 3;
        sub->lossOrders = 4;
        obj->fromNode = sub->path[0];
        obj->goalNode = sub->path[1];
        f2 = 6;
        f5 = 0;
        break;
    case 17:
        anim = 15;
        f4 = 2;
        sub->orders = 1;
        sub->regroupTime = 600;
        sub->baseOrders = 2;
        sub->lossOrders = 6;
        f2 = 10;
        f5 = 0;
        obj->goalNode = randomPathNode(obj->fromNode);
        break;
    }
    func_80065B74(obj, anim, f2, f4, f5);
    sub->guards = 5;
    sub->lost = 0;
    sub->state = 0;
    sub->absent = 0;
    sub->wait = 0;
    sub->unk2 = 0;
    sub->unk4 = 30;
    obj->box.w = 140;
    obj->box.d = 140;
    obj->lookTimer = randRange(20) + 20;
    obj->seesPlayer = 0;
    obj->toNode = func_80043770(obj->fromNode, obj->goalNode);
    D_800A328C = -1;
    func_80065F10(obj, 0);
    gCurTask->func = func_80064088;
}

extern Actor *D_801D20CC[];

void func_80065094(BossPlan *owner, Actor *obj) {
    GuardPlan *sub = &obj->plan.guard;
    s16 i = 4;
    s16 n;

    while (1) {
        if (D_801D20CC[i] == NULL) {
            sub->needsPlace = 0;
            sub->angle = i * 0x333;
            D_801D20CC[i] = obj;
            owner->guards++;
            return;
        }
        n = i--;
        if (n == 0) break;
    }
}

void func_80065110(void) {
    Actor *obj = (Actor *)gCurTask->vals;
    Actor *leader = obj->plan.guard.leader;
    GuardPlan *sub = &obj->plan.guard;
    BossPlan *lsub;
    PathNode *node;
    SVECTOR unused;
    SVECTOR at;
    SVECTOR pos;
    s32 tmp;
    s32 dist;
    s16 step;
    s16 a;

    func_8003E384(obj);
    func_8002A270(&obj->pos, 4);
    if (D_801F7D58 == NULL) {
        obj->goalNode = randomPathNode(-1);
        obj->toNode = func_80043770(obj->fromNode, obj->goalNode);
        obj->lookTimer = randRange(20) + 20;
        obj->seesPlayer = 0;
        obj->kind = 7;
        obj->plan.guard.unk0 = 0;
        obj->plan.guard.state = 0;
        obj->plan.guard.stuckLimit = 0;
        gCurTask->func = func_80046030;
        obj->pos.vy = func_80023E80(obj, &tmp, &tmp);
        func_80031200(obj);
        func_8003146C(obj);
        obj->pos.vy = func_80023E80(obj, &tmp, &tmp);
        func_80031320(obj);
        setAnim(&obj->anim, D_8007C560[obj->weapon], -1, 0x52, 4);
        return;
    }
    lsub = &leader->plan.boss;
    switch (obj->plan.guard.state) {
    case 0:
        obj->rot.vy = stepAngleTowards(obj->rot.vy, obj->plan.guard.angle, 0x50) & 0xFFF;
        if (leader->plan.boss.absent == 0 && leader->plan.boss.state != 2) {
            setAnim(&obj->anim, D_8007C560[obj->weapon], 0, 0x52, 8);
            obj->plan.guard.state = 1;
        } else if (sub->nearest != 0 && lsub->state == 2) {
            setAnim(&obj->anim, D_8007C560[obj->weapon], 0, 0x52, 8);
            sub->state = 1;
        }
        advanceAnim(&obj->anim);
        break;
    case 1:
        pos.vx = leader->pos.vx + ((D_800854C0[obj->plan.guard.angle & 0xFFF] * obj->plan.guard.radius) >> 12);
        pos.vy = leader->pos.vy;
        pos.vz = leader->pos.vz + ((D_800854C0[(obj->plan.guard.angle + 0x400) & 0xFFF] * obj->plan.guard.radius) >> 12);
        dist = distanceXZ(&obj->pos, &pos);
        a = angleXZ(&pos, &obj->pos) & 0xFFF;
        obj->targetRot.vy = a;
        obj->rot.vy = stepAngleTowards(obj->rot.vy, a, 0xA0) & 0xFFF;
        if (obj->plan.guard.radius + 0x200 < dist) {
            obj->fromNode = func_80039458(obj);
            obj->goalNode = leader->toNode;
            obj->toNode = func_80043770(obj->fromNode, obj->goalNode);
            obj->pathPos = 0;
            obj->pathTimer = randRange(20) + 50;
            obj->stuckTime = 0;
            obj->plan.guard.stuckLimit = randRange(20) + 90;
            obj->plan.guard.away = -1;
            obj->plan.guard.state = 2;
            obj->plan.guard.stuckCount = 0;
        }
        obj->anim.speed = lerp12(0x84, 0x108, dist * 4);
        if (obj->anim.speed > 300) {
            obj->anim.speed = 300;
        }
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
        if (leader->plan.boss.state == 2) {
            if (obj->plan.guard.nearest != 0) {
                if (dist < 0x200) {
                    gCurTask->saved = gCurTask->func;
                    gCurTask->func = func_80044E9C;
                    return;
                }
            } else {
                setAnim(&obj->anim, D_8007C550[obj->weapon], 0, 0x52, 8);
                obj->plan.guard.state = 0;
            }
        }
        break;
    case 2:
        pos.vx = leader->pos.vx + ((D_800854C0[obj->plan.guard.angle & 0xFFF] * obj->plan.guard.radius) >> 12);
        pos.vy = leader->pos.vy;
        pos.vz = leader->pos.vz + ((D_800854C0[(obj->plan.guard.angle + 0x400) & 0xFFF] * obj->plan.guard.radius) >> 12);
        getPathNodePos(obj->toNode, &at);
        dist = distanceXZ(&obj->pos, &at);
        a = angleXZ(&at, &obj->pos) & 0xFFF;
        obj->targetRot.vy = a;
        obj->rot.vy = stepAngleTowards(obj->rot.vy, a, 0xA0) & 0xFFF;
        leader->plan.boss.absent++;
        if (obj->pathTimer != 0) {
            obj->pathTimer--;
        }
        if ((dist > 0x600 && obj->pathTimer == 0) || obj->stuckTime > obj->plan.guard.stuckLimit) {
            obj->fromNode = func_80039458(obj);
            obj->goalNode = leader->toNode;
            obj->toNode = func_80043770(obj->fromNode, func_80043CC4(obj->toNode));
            obj->pathPos = 0;
            obj->pathTimer = randRange(20) + 50;
            obj->stuckTime = 0;
            sub->stuckLimit = randRange(20) + 90;
            if (++sub->stuckCount >= 2) {
                setAnim(&obj->anim, D_8007C550[obj->weapon], 0, 0x52, 8);
                sub->state = 3;
                sub->restTimer = randRange(30) + 15;
            }
            break;
        }
        if (obj->rot.vy == obj->targetRot.vy) {
            obj->anim.speed = lerp12(0x84, 0x108, dist * 4);
            if (obj->plan.guard.maxSpeed < obj->anim.speed) {
                obj->anim.speed = obj->plan.guard.maxSpeed;
            }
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
            step = lerp12(obj->anim.speed * 4, 1, (s16)((dist << 12) / 1536));
            if (step < 0) {
                step = 0;
            }
            obj->pathPos += step;
        } else {
            step = 0;
        }
        if (distanceXZ(&obj->pos, &leader->pos) < 0x180) {
            sub->away = 0;
            sub->state = 1;
            obj->stuckTime = 0;
            sub->stuckLimit = randRange(20) + 90;
            obj->pathTimer = randRange(20) + 50;
            if (sub->needsPlace != 0) {
                func_80065094(lsub, obj);
            }
        }
        if (obj->pathPos >= 0x1000) {
            node = &D_800A3084[obj->toNode];
            if (node->id != 0 && node->type == 0 && dist > 0x80) {
                obj->pathPos -= step;
                obj->stuckTime++;
            }
            if (dist > 0x140) {
                obj->pathPos = 0x1000;
                obj->stuckTime++;
            } else {
                obj->pathPos = 0;
                obj->pathTimer = randRange(20) + 50;
                obj->stuckTime = 0;
                sub->stuckLimit = randRange(20) + 90;
                obj->goalNode = func_80039458(leader);
                if (obj->toNode == obj->goalNode) {
                    sub->away = 0;
                    sub->state = 1;
                    if (sub->needsPlace != 0) {
                        func_80065094(lsub, obj);
                    }
                }
                obj->fromNode = obj->toNode;
                obj->toNode = func_80043770(obj->toNode, obj->goalNode);
            }
        }
        break;
    case 3:
        advanceAnim(&obj->anim);
        if (--obj->plan.guard.restTimer == 0) {
            obj->plan.guard.state = 2;
            obj->plan.guard.stuckCount = 0;
            setAnim(&obj->anim, D_8007C560[obj->weapon], 0, 0x52, 8);
        }
        break;
    }
    obj->pos.vy = func_80023E80(obj, &tmp, &tmp);
    func_80031200(obj);
    func_8003146C(obj);
    obj->pos.vy = func_80023E80(obj, &tmp, &tmp);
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
            gCurTask->func = func_80039858;
            D_800A61B0[2] = -1;
        }
        obj->box.damage = 0;
    }
}

void func_80065B74(Actor *parent, s16 anim, s16 f2, s16 f4, s16 f102) {
    Actor *obj;
    struct Task *t;
    s16 i = 4;
    s16 j;

    do {
        t = createTask(func_80065110, 1, 0x164);
        if (t == NULL) {
            return;
        }
        obj = (Actor *)t->vals;
        obj->kind = 10;
        obj->slot = func_8003D890(obj);
        D_801D20CC[i] = obj;
        obj->plan.guard.leader = parent;
        obj->plan.guard.radius = 0x180;
        obj->plan.guard.angle = i * 0x333;
        obj->plan.guard.dead = 0;
        obj->plan.guard.away = 0;
        obj->plan.guard.needsPlace = 0;
        obj->plan.guard.state = 1;
        obj->plan.guard.stuckLimit = randRange(20) + 90;
        obj->plan.guard.maxSpeed = randRange(40) + 280;
        obj->pos.vx = parent->pos.vx + ((D_800854C0[obj->plan.guard.angle & 0xFFF] * obj->plan.guard.radius) >> 12);
        obj->pos.vy = parent->pos.vy;
        obj->pos.vz = parent->pos.vz + ((D_800854C0[(obj->plan.guard.angle + 0x400) & 0xFFF] * obj->plan.guard.radius) >> 12);
        obj->rot.vx = 0;
        obj->rot.vy = parent->rot.vy;
        obj->rot.vz = 0;
        obj->unk18.vx = 0;
        obj->unk18.vy = 0;
        obj->unk18.vz = 0;
        obj->localVel.vx = 0;
        obj->localVel.vy = 0;
        obj->localVel.vz = 0;
        obj->airTime = 0;
        obj->state = 0;
        obj->prevPos.vy = obj->pos.vy;
        obj->prevPos.vz = obj->pos.vz;
        obj->startYaw = obj->rot.vy;
        obj->prevPos.vx = obj->pos.vx;
        obj->anim.time = (s16)randRange(0x1000);
        obj->anim.speed = 0xA4;
        obj->anim.id = 0;
        obj->anim.blendState = 0;
        obj->box.rot.vx = 0;
        obj->box.rot.vy = 0;
        obj->box.rot.vz = 0;
        obj->box.push.vx = 0;
        obj->box.push.vy = 0;
        obj->box.push.vz = 0;
        obj->box.w = 200;
        obj->box.h = 0x340;
        obj->box.d = 200;
        obj->box.hit = 0;
        obj->box.damage = 0;
        obj->box.power = 0;
        obj->headYaw = 0;
        obj->headTarget = 0;
        obj->headTimer = 1;
        obj->grenadeType = 0;
        obj->box.x = obj->pos.vx;
        obj->box.y = obj->pos.vy;
        obj->box.z = obj->pos.vz;
        obj->box.owner = obj->slot;
        for (j = 0; j < 3; j++) {
            obj->grenades[i] = 0;
        }
        obj->weapon = f4;
        obj->pathSpeed = 0x40;
        obj->health = f2;
        obj->drop = f102;
        obj->sightAngle = 0x2A8;
        obj->hearRange = 0x1000;
        obj->aimBlend = 8;
        obj->fromNode = parent->fromNode;
        obj->fireDelay = 0;
        obj->burst = 3;
        obj->stunTimer = 0;
        obj->grenades[0] = 100;
        obj->grenades[1] = 100;
        obj->grenades[2] = 100;
        func_80024D00(&obj->anim);
        setAnim(&obj->anim, 8, 0, 0xA4, 4);
        setAnim(&obj->anim, D_8007C560[obj->weapon], 0, 0xA4, 4);
        func_80024B28(&obj->anim, anim);
        obj->offsetX = 0;
        obj->offsetZ = 0;
        obj->stuckCount = -1;
        obj->clearShot = 0;
        obj->unk15E = 0;
        obj->female = 0;
        obj->pathTimer = randRange(20) + 50;
    } while (i--);
}

void func_80065F10(Actor *leader, s16 circle) {
    Actor *e;
    Actor *t;
    Actor *m;
    SVECTOR *player;
    s16 angle;
    s16 ca;
    s16 step;
    s16 alive;
    s16 i;
    s16 n;
    s16 dist;
    s32 best;
    s32 d;
    s16 nearest;
    SVECTOR pos;
    SVECTOR rot;
    SVECTOR unused2;
    VECTOR scale;
    GuardPlan *es;
    VECTOR unused;
    BossPlan *sub = &leader->plan.boss;

    if (D_801F7D50.task == NULL) {
        player = (SVECTOR *)D_801F7D44->vals;
    } else {
        player = (SVECTOR *)D_801F7D50.task->vals;
    }
    angle = (0x800 - angleXZ(&leader->pos, player)) & 0xFFF;
    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    scale.vx = 100;
    scale.vy = 0x200;
    scale.vz = 100;
    pos.vx = leader->pos.vx;
    pos.vy = leader->pos.vy;
    pos.vz = leader->pos.vz;
    alive = 0;
    for (i = 0; i < 5; i++) {
        m = D_801D20CC[i];
        if (m != NULL && m->plan.guard.dead == 0) {
            if (m->health <= 0) {
                m->plan.guard.dead = -1;
                sub->lost++;
                sub->guards--;
                D_801D20CC[i] = NULL;
            } else if (m->plan.guard.state != 2) {
                alive++;
            }
        }
    }
    if (alive != 0) {
        step = 0x1000 / alive;
    } else {
        step = 0x200;
    }
    if (step > 0x400) {
        step = 0x200;
    }
    if (circle) {
        ca = -leader->rot.vy & 0xFFF;
        for (i = 0; i < 5; i++) {
            e = D_801D20CC[i];
            if (e != NULL) {
                if (e->plan.guard.state == 2) {
                    e->plan.guard.angle = ca;
                } else {
                    e->plan.guard.angle = stepAngleTowards(e->plan.guard.angle, ca, 0xC0);
                    ca = (ca + 0x800) & 0xFFF;
                }
            }
        }
    } else {
        for (i = 0; i < 5; i++) {
            m = D_801D20CC[i];
            if (m != NULL) {
                if (m->plan.guard.state == 2) {
                    m->plan.guard.angle = 0;
                } else {
                    m->plan.guard.angle = angle;
                    angle += step;
                }
            }
        }
    }
    nearest = 0;
    best = 0x7FFFFFFF;
    n = 0;
    dist = 400;
    i = 4;
    do {
        e = D_801D20CC[i];
        if (e != NULL) {
            es = &e->plan.guard;
            if (e->plan.guard.dead == 0) {
                if (e->plan.guard.state == 2) {
                    e->plan.guard.radius = 0;
                } else {
                    e->plan.guard.nearest = 0;
                    if (circle && e->plan.guard.state != 2) {
                        e->plan.guard.radius = stepTowards(e->plan.guard.radius, dist, 0x50);
                        if (n & 1) {
                            dist += 0x140;
                        }
                        n++;
                    } else if ((s16)func_800436E4((SVECTOR *)&(D_801D20CC[i])->box.x, 0x100) || alive < 4) {
                        es->radius = stepTowards(es->radius, 0x140, 0x50);
                    } else {
                        es->radius = stepTowards(es->radius, 0x200, 0x10);
                    }
                    d = distanceXZ(player, (SVECTOR *)D_801D20CC[i]);
                    if (d < best) {
                        best = d;
                        nearest = i;
                    }
                }
    }
        }
    } while (i--);
    (D_801D20CC[nearest])->plan.guard.nearest = -1;
    for (i = 0; i < 5; i++) {
        t = D_801D20CC[i];
        if (t != NULL && t->plan.guard.dead == 0 && t->plan.guard.state != 2) {
            pos.vx = leader->pos.vx + ((D_800854C0[t->plan.guard.angle & 0xFFF] * t->plan.guard.radius) >> 12);
            pos.vz = leader->pos.vz + ((D_800854C0[(t->plan.guard.angle + 0x400) & 0xFFF] * t->plan.guard.radius) >> 12);
        }
    }
}

void func_80066474(void) {
    Actor *obj = (Actor *)gCurTask->vals;
    Actor *other;
    SVECTOR unused[2];

    if (D_801F7D58 == NULL) {
        obj->goalNode = randomPathNode(-1);
        obj->toNode = func_80043770(obj->fromNode, obj->goalNode);
        obj->lookTimer = randRange(20) + 20;
        obj->seesPlayer = 0;
        obj->kind = 7;
        obj->plan.guard.unk0 = 0;
        obj->plan.guard.state = 0;
        obj->plan.guard.stuckLimit = 0;
        gCurTask->func = func_80046030;
    } else {
        other = (Actor *)D_801F7D58->vals;
        obj->plan.guard.radius = 0x180;
        obj->plan.guard.leader = other;
        obj->plan.guard.angle = (s16)randRange(5) * 819;
        obj->plan.guard.dead = 0;
        obj->goalNode = other->toNode;
        obj->toNode = func_80043770(obj->fromNode, obj->goalNode);
        obj->pathPos = 0;
        obj->pathTimer = randRange(20) + 50;
        obj->stuckTime = 0;
        obj->plan.guard.stuckLimit = randRange(20) + 90;
        obj->plan.guard.away = -1;
        obj->plan.guard.needsPlace = -1;
        obj->plan.guard.state = 1;
        obj->plan.guard.maxSpeed = randRange(40) + 280;
        obj->lookTimer = randRange(10) + 10;
        gCurTask->func = func_80065110;
    }
}

void func_800665E8(void) {
    Actor *obj = (Actor *)gCurTask->vals;
    s16 *speed = &obj->plan.args[0];
    SVECTOR unused[2];

    if (obj->plan.args[1] >= 0) {
        obj->plan.args[1] += 0x10;
    } else {
        obj->plan.args[1] = 0;
    }
    speed[0] <<= 9;
    speed[9] = 0;
    obj->rot.vy = speed[0];
    obj->toNode = func_80043770(obj->fromNode, obj->goalNode);
    obj->stuckTime = func_80043D68(obj->fromNode, obj->toNode, obj->pathSpeed);
    obj->lookTimer = randRange(0x14) + 0x14;
    obj->seesPlayer = 0;
    setAnim(&obj->anim, D_8007C550[obj->weapon], 0, 0x52, 0);
    gCurTask->func = func_800666C4;
}

void func_800666C4(void) {
    Actor *obj = (Actor *)gCurTask->vals;
    NoiseList *pts = D_801F7D70->vals;
    LookoutPlan *st = &obj->plan.lookout;
    s32 best_dist = 0x1000;
    s16 best = -1;
    s32 dist;
    s16 tmp;
    s16 i;

    func_8003E384(obj);
    func_8002A270(&obj->pos, 4);
    func_80031200(obj);
    func_8003146C(obj);
    obj->pos.vy = func_80023E80(obj, (s32 *)&tmp, (s32 *)&tmp);
    func_80031320(obj);

    for (i = 0; i < 20; i++) {
        if (D_801C08F8[i] != 0) {
            dist = distanceXZ(&obj->pos, (SVECTOR *)D_801C08F8[i]);
            if (dist < best_dist) {
                tmp = angleXZ((SVECTOR *)D_801C08F8[i], &obj->pos);
                tmp -= obj->rot.vy + obj->headYaw;
                tmp = (tmp << 20) >> 20;
                if (ABS(tmp) < obj->sightAngle) {
                    tmp = func_80042DD0(obj, D_801C08F8[i], 0);
                    if (tmp != 0) {
                        best = i;
                        best_dist = dist;
                    }
                }
            }
        }
    }

    if (best != -1) {
        st->target = best;
        obj->headYaw = 0;
        obj->headTarget = 0;
        obj->headTimer = 100;
        obj->anim.headTurn = obj->headYaw;
        st->state = 3;
    } else if (st->state == 3) {
        st->state = 1;
    }

    switch (st->state) {
    case 0:
        if (obj->headTimer != 0) {
            obj->headTimer--;
        } else {
            if (obj->headYaw != obj->headTarget) {
                obj->headYaw = stepTowards(obj->headYaw, obj->headTarget, 0x40);
            } else {
                obj->headTarget = (randRange(3) - 1) << 10;
                obj->headTimer = randRange(16) + 16;
            }
            obj->anim.headTurn = obj->headYaw;
        }
        if (obj->noticeTimer == 0) {
            tmp = func_80056B8C(&obj->pos, obj->hearRange);
            if (tmp != -1) {
                obj->noticeTimer = randRange(10) + 10;
                st->angle = angleXZ(&pts->pos[tmp], &obj->pos);
                st->state = 2;
                obj->headYaw = 0;
                obj->headTarget = 0;
                obj->headTimer = 0x20;
                obj->anim.headTurn = obj->headYaw;
            } else if (obj->rot.vy != st->heading) {
                st->state = 1;
            }
        }
        break;
    case 1:
        obj->rot.vy = stepAngleTowards(obj->rot.vy, st->heading, 0x40);
        if (obj->rot.vy == st->heading) {
            st->state = 0;
        }
        break;
    case 2:
        obj->rot.vy = stepAngleTowards(obj->rot.vy, st->angle, 0x80);
        if (obj->rot.vy == st->angle) {
            st->state = 0;
        }
        break;
    case 3:
        if (D_801C08F8[st->target] != 0) {
            gCurTask->saved = gCurTask->func;
            gCurTask->func = func_80044E9C;
            return;
        }
        st->state = 1;
        break;
    }

    if (obj->noticeTimer != 0) {
        obj->noticeTimer--;
    } else {
        obj->noticeTimer = randRange(4);
    }
    func_80049064(obj, -1);
}

void func_80066AB0(SVECTOR *rot, SVECTOR *v, SVECTOR *base, SVECTOR *out) {
    VECTOR tmp;

    func_80023450(rot, &D_801FB868);
    ApplyMatrix(&D_801FB868, v, &tmp);
    out->vx = base->vx + tmp.vx;
    out->vy = base->vy + tmp.vy;
    out->vz = base->vz + tmp.vz;
}

void func_80066B44(SVECTOR *rot, SVECTOR *v, SVECTOR *base, SVECTOR *out) {
    VECTOR tmp;

    func_80023660(rot, &D_801FB868);
    ApplyMatrix(&D_801FB868, v, &tmp);
    out->vx = base->vx + tmp.vx;
    out->vy = base->vy + tmp.vy;
    out->vz = base->vz + tmp.vz;
}

void func_80066BD8(SVECTOR *rot, SVECTOR *v, SVECTOR *base, SVECTOR *out) {
    VECTOR tmp;

    RotMatrix(rot, &D_801FB868);
    ApplyMatrix(&D_801FB868, v, &tmp);
    out->vx = base->vx + tmp.vx;
    out->vy = base->vy + tmp.vy;
    out->vz = base->vz + tmp.vz;
}

typedef struct {
    VECTOR pos; /* in 1/256 units */
    SVECTOR target;
    SVECTOR unk18;
    SVECTOR rot;
    SVECTOR heading;
    SVECTOR vel;
    u8 pad38[8];
    Actor *actor; /* stands in for it in D_801FBDC8 */
    Collider body;
    Collider tail;
    s32 hoverY;
    s32 topY;
    s32 climb;
    s32 voice;
    s16 pathIndex;
    u8 padC6[6];
    s16 unkCC; /* only written */
    s16 unkCE; /* only written */
    s16 path[32];
    s16 count;
    s16 turnRate;
    s16 roll;
    s16 rollRate;
    s16 unk118; /* only written */
    s16 state; /* 0 title screen, 1 flies in, 2 lands, 3 waits, 4 flies off */
    s16 pointsLeft; /* title screen: path points before the next screen */
    u16 textTimer;
    s16 canSkip;
    u8 pad122[2];
    s32 params[6]; /* its sound, for func_8004FB78 */
    s16 hidden;
} Helicopter;

void func_80066C6C(Helicopter *obj) {
    s32 step;
    s32 limit;

    switch (obj->state) {
    case 2:
    case 3:
        step = 0x300;
        limit = 30;
        obj->topY = obj->hoverY + 0x10000;
        break;
    case 1:
    case 4:
        step = 0xC00;
        limit = 120;
        obj->topY = obj->hoverY + 0x30000;
        break;
    default:
        step = 0;
        limit = 0;
        break;
    }
    obj->pos.vy += obj->climb;
    if (obj->pos.vy < obj->topY) {
        obj->climb = stepTowards(obj->climb, step, limit);
    } else {
        obj->climb = stepTowards(obj->climb, -step, limit);
    }
}

int abs(int);

void func_80066D40(void) {
    Helicopter *obj = (Helicopter *)gCurTask->vals;
    Actor *model = obj->actor;
    SVECTOR off = D_800A2BF0;
    SVECTOR unused = D_800A2BF8;
    SVECTOR base = D_800A2C00;
    SVECTOR mv;
    SVECTOR tgt;
    SVECTOR out;
    VECTOR v;
    ModelInst m;
    char buf[144];
    s32 a;
    s32 t;
    s32 dist;
    s32 roll;
    s32 heading;
    s16 d;
    s16 k;
    s16 n;
    s32 sn;
    s32 cs;

    m.rot.vx = obj->rot.vx;
    m.rot.vy = obj->rot.vy;
    m.rot.vz = obj->rot.vz + obj->roll;
    m.pos.vx = obj->pos.vx >> 8;
    m.pos.vy = obj->pos.vy >> 8;
    m.pos.vz = obj->pos.vz >> 8;
    m.scale.vx = 0x5FFF;
    m.scale.vy = 0x5FFF;
    m.scale.vz = 0x5FFF;
    if (obj->state == 3) {
        getPathNodePos(obj->path[obj->pathIndex - 1], &tgt);
        a = angleXZ(&tgt, &m.pos);
    } else {
        a = angleXZ(&obj->target, &m.pos);
    }
    obj->heading.vy = stepAngleTowards(obj->heading.vy, (s16)a, 0x10);
    t = (((u16)obj->rot.vy - a) << 20) >> 20;
    t *= 0x10000;
    roll = -(t >> 18);
    d = abs(roll - obj->roll);
    t >>= 16;
    obj->rollRate = stepTowards(obj->rollRate, d >> 5, 2);
    obj->roll = stepTowards(obj->roll, roll, obj->rollRate);
    d = lerp12(2, 0x40, abs(t));
    heading = (a << 20) >> 20;
    obj->turnRate = stepTowards(obj->turnRate, d, 4);
    obj->rot.vy = stepAngleTowards(obj->rot.vy, heading, obj->turnRate);
    dist = distanceXZ(&obj->target, &m.pos);
    switch (obj->state) {
    case 0:
        if (obj->textTimer & 0x80) {
            drawText(0xA0, (D_800A33C4 >> 1) - 0x20, "PART ONE", 0x600, 0x140, D_800A2A40, D_800A2A3C);
            drawText(0xA0, D_800A33C4 >> 1, "DIE HARD", 0x800, 0x780, D_800A2A40, D_800A2A3C);
        } else {
            drawText(0xA0, D_800A33C4 >> 1, "DIE HARD TRILOGY", 0x800, 0x780, D_800A2A40, D_800A2A3C);
        }
        obj->textTimer++;
        if (dist < 0x800) {
            if (++obj->pathIndex == obj->count) {
                obj->pathIndex = 0;
            }
            getPathNodePos(obj->path[obj->pathIndex], &obj->target);
            obj->pointsLeft--;
        }
        if (dist > 0xBE8) {
            obj->vel.vz = stepTowards(obj->vel.vz, 0x5DC0, 0x200);
        } else {
            obj->vel.vz = stepTowards(obj->vel.vz, 0x800, 0x200);
        }
        func_80043E14(&obj->heading, &obj->vel, &base, &mv);
        obj->pos.vx += mv.vx;
        obj->pos.vz += mv.vz;
        if (obj->canSkip != 0) {
            if (obj->pointsLeft == 0) {
                func_80052E18(8);
                obj->canSkip = 0;
            }
            if (*D_800A32AC != 0 && D_800A347C == 0) {
                D_800A350C->attractMode = 0;
                func_80052E18(7);
                obj->canSkip = 0;
            }
        }
        break;
    case 1:
        if (dist < 0x800) {
            k = obj->pathIndex;
            if (++obj->pathIndex == obj->count) {
                obj->pathIndex = k;
                obj->state = 2;
            }
            getPathNodePos(obj->path[obj->pathIndex], &obj->target);
        }
        if (dist > 0xBE8) {
            obj->vel.vz = stepTowards(obj->vel.vz, 0x5DC0, 0x200);
        } else {
            obj->vel.vz = stepTowards(obj->vel.vz, 0x800, 0x200);
        }
        func_80043E14(&obj->heading, &obj->vel, &base, &mv);
        obj->pos.vx += mv.vx;
        obj->pos.vz += mv.vz;
        break;
    case 2:
        if (dist < 0x80) {
            obj->state = 3;
            obj->unk118 = 500;
        } else {
            obj->vel.vz = stepTowards(obj->vel.vz, 0x800, 0x100);
            func_80043E14(&obj->heading, &obj->vel, &base, &mv);
            obj->pos.vx += mv.vx;
            obj->pos.vz += mv.vz;
        }
        break;
    case 3:
        if (D_800A2F74 == 0 && D_800A32F4 == 0) {
            obj->unk118 = 0;
            obj->state = 4;
            obj->pathIndex--;
            getPathNodePos(obj->path[obj->pathIndex], &obj->target);
        }
        obj->vel.vz = stepTowards(obj->vel.vz, 0, 0x100);
        obj->roll = stepTowards(obj->roll, 0, 8);
        obj->pos.vx = stepTowards(obj->pos.vx, obj->target.vx << 8, 0x100);
        obj->pos.vx = stepTowards(obj->pos.vz, obj->target.vz << 8, 0x100);
        break;
    case 4:
        if (dist < 0x800) {
            if (--obj->pathIndex < 0) {
                stopVoice(obj->voice);
                obj->hidden = -1;
                removeCurrentTask();
                return;
            }
            getPathNodePos(obj->path[obj->pathIndex], &obj->target);
        }
        if (dist > 0xBE8) {
            obj->vel.vz = stepTowards(obj->vel.vz, 0x5DC0, 0x200);
        } else {
            obj->vel.vz = stepTowards(obj->vel.vz, 0x800, 0x200);
        }
        func_80043E14(&obj->heading, &obj->vel, &base, &mv);
        obj->pos.vx += mv.vx;
        obj->pos.vz += mv.vz;
        break;
    }
    m.data = D_801D7228;
    model->pos.vx = m.pos.vx;
    model->pos.vy = m.pos.vy;
    model->pos.vz = m.pos.vz;
    model->rot.vx = m.rot.vx;
    model->rot.vy = m.rot.vy;
    model->rot.vz = m.rot.vz;
    m.rot.vy = -m.rot.vy;
    if (obj->hidden == 0) {
        D_800A2F14 = -1;
        D_800A3224 = -1;
        m.pos.vy += 0x700;
        func_80032344(&m, 2);
        m.pos.vy -= 0x700;
    }
    m.rot.vy = -m.rot.vy;
    func_80066B44(&m.rot, &off, &m.pos, &out);
    m.rot.vx = 0;
    if (obj->hidden == 0) {
        func_80067A30(D_801D7238, &out, &m.rot);
    }
    func_80066C6C(obj);
    n = -obj->rot.vy;
    obj->body.rot.vy = obj->tail.rot.vy = n;
    sn = (D_800854C0[n & 0xFFF] * 128) >> 12;
    cs = (D_800854C0[(n + 0x400) & 0xFFF] * 128) >> 12;
    obj->body.x = m.pos.vx + sn;
    obj->body.y = m.pos.vy + 0x100;
    obj->body.z = m.pos.vz + cs;
    func_80042538(&obj->body);
    sn = (D_800854C0[obj->tail.rot.vy & 0xFFF] * 5) >> 3;
    cs = (D_800854C0[(obj->tail.rot.vy + 0x400) & 0xFFF] * 5) >> 3;
    obj->tail.x = m.pos.vx - sn;
    obj->tail.y = m.pos.vy + 0x348;
    obj->tail.z = m.pos.vz - cs;
    func_80042538(&obj->tail);
    if (obj->hidden == 0) {
        obj->params[1] = func_80050974(&m.pos, 0x2000);
        obj->params[2] = func_800508F0(&m.pos);
        if (obj->params[1] < 0x800) {
            obj->params[1] = 0x800;
        }
        if (obj->state == 3) {
            obj->params[3] = stepTowards(obj->params[3], 0x400, 8);
        } else {
            obj->params[3] = stepTowards(obj->params[3], 0x800, 0x20);
        }
        setVoicePitch(obj->voice, obj->params[3]);
        func_80050158(obj->voice, obj->params[1], obj->params[2]);
    }
}

INCLUDE_RODATA("asm/dh1/nonmatchings/actor/boss", D_8007B564);

INCLUDE_SDATA("asm/dh1/nonmatchings/actor/boss", D_800A2BF0);

INCLUDE_SDATA("asm/dh1/nonmatchings/actor/boss", D_800A2BF8);

INCLUDE_SDATA("asm/dh1/nonmatchings/actor/boss", D_800A2C00);

typedef struct {
    u8 pad0[0xC];
    u16 route;
} HelicopterSpawn;

void func_80067670(HelicopterSpawn *arg) {
    PlayerPlan *ps = &((Actor *)D_801F7D44->vals)->plan.player;
    struct Task *task;
    Helicopter *d;
    Actor *e;
    SVECTOR v;
    s32 tmp;
    u8 *src;
    s16 i;
    s16 j;
    s16 start;

    task = createTask(func_80066D40, 1, 0x140);
    if (task == NULL) {
        return;
    }
    task->r = 0xFF;
    task->g = 0x80;
    task->b = 0;
    d = (Helicopter *)task->vals;
    task = createTask(func_80067A28, 1, 0x164);
    if (task == NULL) {
        return;
    }
    D_801F7D78 = task;
    e = *(Actor **)&task->vals;
    e->kind = -1;
    e->slot = func_8003D890(e);
    d->actor = e;
    i = arg->route * 2;
    src = D_800A32EC;
    src += ((s32 *)D_800A32EC)[i++];
    d->count = ((s32 *)D_800A32EC)[i];
    if (D_800A329C != 0) {
        start = 0;
    } else {
        start = d->count - 3;
    }
    for (j = 0; j < ((s32 *)D_800A32EC)[i]; j++) {
        d->path[j] = *src++;
    }
    getPathNodePos(d->path[start], &v);
    d->pos.vx = v.vx << 8;
    d->pos.vz = v.vz << 8;
    getPathNodePos(d->path[start + 1], &d->target);
    d->pathIndex = start + 1;
    d->rot.vx = 0;
    d->rot.vy = angleXZ(&d->target, &v);
    d->rot.vz = 0;
    getPathNodePos(d->path[d->count - 1], &v);
    d->hoverY = (s16)func_80023E80(&v, &tmp, &tmp) << 8;
    d->topY = d->pos.vy = d->hoverY + 0x80000;
    d->unkCC = 0;
    d->climb = 0;
    d->unkCE = 0xC00;
    d->vel.vx = 0;
    d->vel.vy = 0;
    d->vel.vz = 0;
    d->heading.vx = 0;
    d->heading.vy = 0;
    d->heading.vz = 0;
    d->turnRate = 0;
    d->roll = 0;
    d->rollRate = 0;
    d->hidden = 0;
    if (D_800A329C != 0 && D_800A30C4 == 0) {
        d->state = 0;
        d->pointsLeft = 0x708;
        d->textTimer = 0;
        d->canSkip = -1;
        d->hidden = -1;
        d->pointsLeft = d->count + 2;
        D_800A3174 = -1;
        D_800A30C4 = -1;
        D_800A34F8 = 0x600;
        D_800A3574 = e->slot;
        ps->unk22 = 0x100;
    } else {
        d->state = 1;
    }
    d->body.x = d->pos.vx;
    d->body.y = d->pos.vy + 0x100;
    d->body.z = d->pos.vz;
    d->body.rot.vx = 0;
    d->body.rot.vy = d->unk18.vy;
    d->body.rot.vz = 0;
    d->body.damage = 0;
    d->body.hit = 0;
    d->body.w = 0x280;
    d->body.h = 0x400;
    d->body.d = 0x5C8;
    d->tail.x = d->pos.vx;
    d->tail.y = d->pos.vy + 0x100;
    d->tail.z = d->pos.vz;
    d->tail.rot.vx = 0;
    d->tail.rot.vy = d->unk18.vy;
    d->tail.rot.vz = 0;
    d->tail.damage = 0;
    d->tail.hit = 0;
    d->tail.w = 0x100;
    d->tail.h = 0x200;
    d->tail.d = 0x600;
    if (d->hidden == 0) {
        d->params[0] = 0x3E;
        d->params[1] = 0x3FFF;
        d->params[2] = 0;
        d->params[3] = 0x400;
        d->params[4] = 0;
        d->params[5] = 0;
        d->voice = func_8004FB78(d->params);
    }
}

void func_80067A28(void) {
}

extern Collider D_800A8000;
extern void (*D_8008009C[])(ModelFace *);

s32 func_80067A30(ModelFace *p, SVECTOR *pos, SVECTOR *ang) {
    s16 sxy[2];
    VECTOR scale = D_8007B564;
    MATRIX m;
    SVECTOR rot;
    s16 z;

    PushMatrix();
    D_800A349C.vx = pos->vx - gCameraPos.vx;
    D_800A349C.vy = pos->vy - gCameraPos.vy;
    D_800A349C.vz = pos->vz - gCameraPos.vz;
    ApplyMatrix(&D_801C0B64, &D_800A349C, &D_801C1EC4);
    rot.vx = 0;
    rot.vz = 0;
    rot.vy = D_800A30DC * 500;
    D_800A8000.x = pos->vx;
    D_800A8000.y = pos->vy - 0x40;
    D_800A8000.z = pos->vz;
    D_800A8000.rot.vx = 0;
    D_800A8000.rot.vy = -rot.vy;
    D_800A8000.rot.vz = 0;
    D_800A8000.w = 0x800;
    D_800A8000.h = 0x80;
    D_800A8000.d = 0x800;
    func_80042538(&D_800A8000);
    func_80023660(ang, &m);
    MulMatrix2(&D_801C0B64, &m);
    func_8002384C(&rot, &D_801FB868);
    MulMatrix2(&m, &D_801FB868);
    ScaleMatrix(&D_801FB868, &scale);
    SetRotMatrix(&D_801FB868);
    func_80070C9C(&D_801FB868, &D_801C1EC4);
    SetTransMatrix(&D_801FB868);
    z = RotTransPers(&D_800A2A10, (s32 *)sxy, &D_800A2EFC, &D_800A3394) >> 1;
    if ((D_800A3394 & ~0x1FFF) || z < 0x20 || z >= 0x980 || sxy[0] < -0x50 || sxy[0] > 0x190 || sxy[1] < -0x50 || sxy[1] > 0x190) {
        PopMatrix();
        return -1;
    }
    p = (ModelFace *)((u8 *)p + 8);
    do {
        D_8008009C[p->flags & 0x1F](p);
    } while (!(p++->flags & 0x80));
    PopMatrix();
    return 0;
}
