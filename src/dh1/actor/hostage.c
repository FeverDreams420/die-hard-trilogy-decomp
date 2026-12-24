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

extern char gHostageEscapedText[];
extern u8 gHostageControls[];
void hostageRouteTask(void);
void giveExtraLife(void);

INCLUDE_DATA("asm/dh1/nonmatchings/actor/hostage", gHostageControls);


void dieTask(void) {
    Actor *obj = (Actor *)gCurTask->vals;
    s16 anims[5] = { 0x1B, 0x18, 0x19, 0x1A, 0x1C };
    s32 params[6];
    s16 *ids;
    Actor *o;
    s16 id;
    s16 n;
    s16 speed;

    drawActor(obj);
    dropItem(&obj->pos, &obj->rot, obj->drop);
    obj->box.x = obj->pos.vx;
    obj->box.y = obj->pos.vy;
    obj->box.z = obj->pos.vz;
    ids = &obj->plan.args[0];
    if (obj->kind == 15 || obj->kind == 17) {
        giveExtraLife();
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
        gBossTask = NULL;
        gBossAlive = 0;
    default:
        id = 0;
        break;
    }
    if (id != 0) {
        gEvents[id] = -1;
    }
    if (obj->box.damage > 20) {
        params[0] = 0x22;
        params[1] = getSoundVolume(&obj->pos, 0x3000);
        params[2] = getSoundPan(&obj->pos) * 4;
        params[3] = 0x580;
        params[4] = 0;
        params[5] = 0;
        playSound(params);
        removeActor(obj, -1);
        createBloodPool(&obj->pos, 0x800);
        ((s32 *)gCurTask->vals)[2] = 3;
        gCurTask->func = delayedRemoveTask;
    } else {
        addActorCollider(obj);
        if (obj->female == 1) {
            n = 0x2B;
        } else {
            n = randRange(2) + 0x29;
        }
        speed = randRange(0xC0) + 0x3A0;
        speed += gCheats.voicePitch;
        params[0] = n;
        params[1] = getSoundVolume(&obj->pos, 0x3FFF);
        params[2] = getSoundPan(&obj->pos) * 4;
        params[3] = speed;
        params[4] = 0;
        params[5] = 0;
        playSound(params);
        createBloodPool(&obj->pos, 0);
        gCurTask->func = deathTask;
    }
    if (gCheatSpinBodies != 0) {
        obj->plan.dead.spinTimer = 100;
        obj->state = 8;
    } else {
        obj->plan.dead.spinTimer = 0;
    }
}

INCLUDE_RODATA("asm/dh1/nonmatchings/actor/hostage", gHostageEscapedText);

extern void logHostage(struct Actor *obj, s16 type);

void hostageEscapeTask(void) {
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

    widenBox(obj);
    addRadarDot(&obj->pos, 0);
    dist = getPathPos(&pos, obj);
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
                next = gPathNodes[obj->fromNode].links[i++];
            } while (next == obj->toNode);
            obj->toNode = next;
            obj->pathPos = 0x1000 - obj->pathPos;
        } else {
            obj->fromNode = getActorNode(obj);
            obj->pathPos = 0;
            obj->goalNode = randomExitNode(obj->goalNode);
            obj->toNode = nextPathNode(obj->fromNode, obj->goalNode);
        }
    }

    step = walkAlongPath(obj, dist);
    if (obj->toNode == obj->goalNode) {
        getPathNodePos(obj->toNode, &pos);
        if (distanceXZ(&obj->pos, &pos) < 0x100) {
            addScore(10000);
            logHostage(obj, 0);
            gActors[obj->slot] = NULL;
            removeActor(obj, 0);
            gEvents[5] = obj->goalNode;
            removeCurrentTask();
        }
    }
    if (obj->pathPos >= 0x1000) {
        node = &gPathNodes[obj->toNode];
        if (node->id != 0 && node->type == 0 && dist > 0x80) {
            obj->pathPos -= step;
            obj->stuckTime++;
        } else if (dist > 0x140) {
            obj->pathPos = 0x1000;
            obj->stuckTime++;
        } else {
            obj->pathPos = 0;
            obj->fromNode = obj->toNode;
            obj->toNode = nextPathNode(obj->toNode, obj->goalNode);
            obj->pathTimer = randRange(20) + 50;
            obj->stuckTime = 0;
        }
    }
    updateActorCell(obj);
    collideActor(obj);
    obj->pos.vy = getFloorHeight(obj, (s32 *)&next, (s32 *)&next);
    drawActor(obj);

    if (obj->box.damage != 0) {
        if (obj->box.damage < 0) {
            obj->stunTimer = 200;
            obj->box.damage = 0;
            gCurTask->saved = gCurTask->func;
            gCurTask->func = stunnedTask;
            return;
        }
        obj->health -= obj->box.damage;
        if (obj->health <= 0) {
            if (gShots[obj->box.attacker].owner == gPlayerSlot) {
                addScore(-10000);
                params[0] = 0x2F;
                params[1] = 0x3FFF;
                params[2] = 0;
                params[3] = 0x400;
                params[4] = 0;
                params[5] = 1;
                params[3] += gCheats.voicePitch;
                playSound(params);
            }
            logHostage(obj, 1);
            gCurTask->func = dieTask;
        }
        obj->box.damage = 0;
    }
}

void hostageWaitTask(void) {
    Actor *obj = (Actor *)gCurTask->vals;
    s16 anims[3] = { 0x20, 0x21, 3 };
    s32 params[6];
    CaptivePlan *sub;
    SVECTOR *target;
    s16 tmp;
    s32 sound;

    widenBox(obj);
    addRadarDot(&obj->pos, 0);
    updateActor(obj);
    obj->pos.vy = getFloorHeight(obj, &tmp, &tmp);
    sub = &obj->plan.captive;
    if (gPlayerTask.task == NULL) {
        return;
    }
    target = (SVECTOR *)gPlayerTask.task->vals;
    obj->anim.speed = 0xA4;
    if (obj->box.damage != 0) {
        if (obj->box.damage < 0) {
            obj->box.damage = 0;
        } else {
            obj->health -= obj->box.damage;
            if (obj->health <= 0) {
                if (gShots[obj->box.attacker].owner == gPlayerSlot) {
                    addScore(-10000);
                    params[0] = 0x2F;
                    params[1] = 0x3FFF;
                    params[2] = 0;
                    params[3] = 0x400;
                    params[4] = 0;
                    params[5] = 1;
                    params[3] += gCheats.voicePitch;
                    playSound(params);
                }
                logHostage(obj, 1);
                gCurTask->func = dieTask;
            }
        }
        obj->box.damage = 0;
    }
    if (distanceXZ(target, &obj->pos) < 0x200) {
        gEvents[4] = -1;
        if (sub->event != 0) {
            gEvents[sub->event] = -1;
        }
        obj->unk15E = 0;
        if (sub->betrays != 0) {
            obj->seesPlayer = 0;
            obj->fromNode = getActorNode(obj);
            obj->goalNode = getActorNode(target);
            obj->toNode = nextPathNode(obj->fromNode, obj->goalNode);
            obj->pathPos = 0;
            obj->weapon = 1;
            obj->kind = 2;
            sub->route = 900;
            sub->look = 0;
            sub->event = 0;
            setAnim(&obj->anim, gWalkAnims[obj->weapon], 0, 0x52, 3);
            gCurTask->func = huntTask;
            gHostages[sub->slot] = 0;
            gEnemiesLeft++;
            gHostagesLeft--;
        } else {
            obj->fromNode = getActorNode(obj);
            obj->goalNode = randomExitNode(obj->fromNode);
            obj->toNode = nextPathNode(obj->fromNode, obj->goalNode);
            obj->pathPos = 0;
            params[0] = 0x2E;
            params[1] = 0x3FFF;
            params[2] = 0;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 1;
            params[3] += gCheats.voicePitch;
            playSound(params);
            setAnim(&obj->anim, anims[(s16)randRange(3)], 0, 0x52, 3);
            addScore(5000);
            if (gLevel >= 10 || !(gHostagesReached & 1)) {
                addHealth(target, 1);
            }
            gCurTask->func = hostageEscapeTask;
        }
        gHostagesReached++;
        return;
    }
    if (sub->shoutTimer == 0 && obj->hidden == 0) {
        sound = 0x2C;
        if (obj->female == 1) {
            sound = 0x2D;
        }
        params[0] = sound;
        params[1] = getSoundVolume(&obj->pos, 0x3FFF);
        params[2] = getSoundPan(&obj->pos) * 4;
        params[3] = (s16)randRange(0x100) + 0x380;
        params[4] = 0;
        params[5] = 1;
        params[3] += gCheats.voicePitch;
        playSound(params);
    }
    if (sub->shoutTimer != 0) {
        sub->shoutTimer--;
    } else {
        sub->shoutTimer = randRange(0x100) + 0x80;
    }
}

INCLUDE_SDATA("asm/dh1/nonmatchings/actor/hostage", gExtraLifeColors);

s16 addHostage(void *obj) {
    s16 i;

    for (i = 0; i < 0x14; i++) {
        if (gHostages[i] == 0) {
            gHostages[i] = (s32)obj;
            return i;
        }
    }
    return -1;
}

void hostageInitTask(void) {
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
    obj->pos.vy = getFloorHeight(obj, (s32 *)&tmp, (s32 *)&tmp);
    obj->prevPos.vy = obj->pos.vy;
    obj->prevPos.vz = obj->pos.vz;
    obj->lookTimer = randRange(20) + 20;
    obj->seesPlayer = 0;
    obj->pathTimer = 100;
    drawActor(obj);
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
        obj->controls = gHostageControls;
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
        gCurTask->func = hostageWaitTask;
    } else {
        n = sub->route;
        ofs = n << 1;
        cnt = ofs + 1;
        src = gRoutes;
        tbl = (s32 *)src;
        src += tbl[ofs];
        sub->count = tbl[cnt];
        for (tmp = 0; tmp < ((s32 *)gRoutes)[cnt]; tmp++) {
            sub->path[tmp] = *src++;
        }
        obj->pathTimer = randRange(20) + 50;
        obj->routeIndex = 1;
        obj->fromNode = sub->path[0];
        obj->goalNode = sub->path[1];
        obj->routeIndex = 1;
        obj->toNode = nextPathNode(obj->fromNode, obj->goalNode);
        obj->pathPos = 0;
        obj->stuckTime = getPathStep(obj->fromNode, obj->toNode, obj->pathSpeed);
        if (gBonusLevel != 0) {
            tmp = 0x21;
            sub->leaves = -1;
        } else {
            tmp = 0x22;
            sub->leaves = 0;
        }
        gCurTask->func = hostageRouteTask;
    }
    setAnim(&obj->anim, tmp, (s16)randRange(*gAnims[tmp].p), 0x52, 8);
    obj->stuckTime = 0;
    sub->slot = addHostage(obj);
    obj->box.hit = 0;
    obj->box.x = obj->pos.vx;
    obj->box.y = obj->pos.vy;
    obj->box.z = obj->pos.vz;
    addActorCollider(obj);
}

void logHostage(Actor *obj, s16 type) {
    if (obj->plan.captive.slot != -1) {
        gHostages[obj->plan.captive.slot] = 0;
    }
    if (type == 0) {
        gEvents[0] = -1;
        gHostageTextTimer += 60;
        if (gBonusLevel == 0) {
            gHostagesFreed++;
        }
    }
    if (type == 1) {
        gEvents[1] = -1;
    }
    if (++gGameState.history.idx >= 5) {
        gGameState.history.idx = 0;
    }
    gGameState.history.log[gGameState.history.idx][0] = gGameState.history.count;
    gGameState.history.log[gGameState.history.idx][1] = type;
    gGameState.history.count++;
}


void captiveTask(void) {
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
    widenBox(obj);
    sub = &obj->plan.captive;
    switch (sub->state) {
    case 0:
        addRadarDot(&obj->pos, 3);
        dist = getPathPos(&pos, obj);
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
            obj->fromNode = getActorNode(obj);
            obj->pathPos = 0;
            obj->toNode = nextPathNode(obj->fromNode, obj->goalNode);
            obj->stuckTime = getPathStep(obj->fromNode, obj->toNode, obj->pathSpeed);
        }
        if (obj->rot.vy == obj->targetRot.vy && sub->stop == 0) {
            obj->anim.speed = 0xA4;
            obj->localVel.vx = 0;
            obj->localVel.vy = 0;
            obj->localVel.vz = animStepDistance(&obj->anim);
            updateVelocity(obj);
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
            node = &gPathNodes[obj->toNode];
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
                    obj->toNode = nextPathNode(obj->toNode, obj->goalNode);
                    obj->stuckTime = getPathStep(obj->fromNode, obj->toNode, obj->pathSpeed);
                } else {
                    obj->pathPos = 0;
                    obj->fromNode = obj->toNode;
                    obj->toNode = nextPathNode(obj->toNode, obj->goalNode);
                    obj->stuckTime = getPathStep(obj->fromNode, obj->toNode, obj->pathSpeed);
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
            addRadarDot(&obj->pos, sub->color);
        }
        break;
    case 3:
        advanceAnim(&obj->anim);
        addRadarDot(&obj->pos, 0);
        if (--sub->count < 0) {
            giveExtraLife();
            if (sub->route != -1) {
                e = sub->route;
                n = (e << 1) + 1;
                k = e << 1;
                src = gRoutes;
                src += ((s32 *)gRoutes)[k];
                hdr = (s32 *)gRoutes;
                sub->count = hdr[n];
                for (i = 0; i < ((s32 *)gRoutes)[n]; i++) {
                    sub->path[i] = *src++;
                }
                obj->fromNode = sub->path[0];
                obj->goalNode = sub->path[1];
                obj->routeIndex = 1;
                gCurTask->func = hostageRouteTask;
            } else {
                obj->fromNode = getActorNode(obj);
                obj->goalNode = randomExitNode(obj->fromNode);
                gCurTask->func = hostageEscapeTask;
            }
            obj->toNode = nextPathNode(obj->fromNode, obj->goalNode);
            obj->pathPos = 0;
            obj->stuckTime = getPathStep(obj->fromNode, obj->toNode, obj->pathSpeed);
            obj->controls = gDefaultControls;
            obj->pathTimer = randRange(20) + 50;
            setAnim(&obj->anim, 4, 0, 0x52, 3);
            addScore(5000);
        }
        break;
    }
    if (sub->freed != 0) {
        sub->state = 3;
        sub->freed = 0;
        sub->killed = 0;
        sub->count = 60;
        gEvents[4] = -1;
        obj->anim.speed = 0xA4;
        setAnim(&obj->anim, 0x23, 0, 0xF6, 3);
        if (sub->event != 0) {
            gEvents[sub->event] = -1;
        }
    }
    updateActorCell(obj);
    collideActor(obj);
    obj->pos.vy = getFloorHeight(obj, tmp, tmp);
    drawActor(obj);
    if (obj->box.damage != 0 || sub->killed != 0) {
        if (obj->box.damage >= 0) {
            obj->health -= obj->box.damage;
            if (obj->health <= 0) {
                gCurTask->func = dieTask;
                gEvents[1] = -1;
                if (gShots[obj->box.attacker].owner == gPlayerSlot) {
                    addScore(-10000);
                    params[0] = 0x2F;
                    params[1] = 0x3FFF;
                    params[2] = 0;
                    params[3] = 0x400;
                    params[4] = 0;
                    params[5] = 1;
                    params[3] += gCheats.voicePitch;
                    playSound(params);
                }
                logHostage(obj, 1);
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

void hostageRouteTask(void) {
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

    widenBox(obj);
    addRadarDot(&obj->pos, 0);
    dist = getPathPos(&pos, obj);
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
            obj->fromNode = getActorNode(obj);
            obj->pathPos = 0;
            obj->toNode = nextPathNode(obj->fromNode, obj->goalNode);
            break;
        case 1:
            j = 0;
            do {
                tmp = gPathNodes[obj->fromNode].links[j++];
            } while (tmp == obj->toNode);
            obj->toNode = tmp;
            obj->pathPos = 0x1000 - obj->pathPos;
            break;
        case 2:
            setAnim(&obj->anim, gStandAnims[obj->weapon], 0, 0x52, 8);
            obj->stuckCount = randRange(60) + 15;
            obj->box.w = 100;
            gCurTask->saved = gCurTask->func;
            gCurTask->func = restTask;
            return;
        }
        obj->stuckCount++;
    }
    step = walkAlongPath(obj, dist);
    if (sub->leaves != 0 && obj->toNode == obj->goalNode && obj->routeIndex == sub->count - 1) {
        getPathNodePos(obj->toNode, (SVECTOR *)&at);
        if (distanceXZ((SVECTOR *)&at, &obj->pos) < 0x400) {
            obj->pathPos = 0x1000;
            dist = 0;
        }
    }
    if (obj->pathPos >= 0x1000) {
        node = &gPathNodes[obj->toNode];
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
                        gCurTask->func = hostageWaitTask;
                    } else {
                        addScore(10000);
                        logHostage(obj, 0);
                        gActors[obj->slot] = NULL;
                        removeActor(obj, 0);
                        gEvents[5] = obj->goalNode;
                        removeCurrentTask();
                    }
                }
                obj->goalNode = sub->path[obj->routeIndex];
            }
            obj->fromNode = obj->toNode;
            obj->toNode = nextPathNode(obj->toNode, obj->goalNode);
            obj->pathTimer = randRange(20) + 50;
        }
    }
    if (sub->leaves == 0 && gPlayerTask.task != NULL) {
        target = (SVECTOR *)gPlayerTask.task->vals;
        if (distanceXZ(target, &obj->pos) < 0x200) {
            gEvents[4] = -1;
            if (sub->event != 0) {
                gEvents[sub->event] = -1;
            }
            if (sub->betrays != 0) {
                obj->seesPlayer = 0;
                obj->fromNode = getActorNode(obj);
                obj->goalNode = getActorNode((Actor *)target);
                obj->toNode = nextPathNode(obj->fromNode, obj->goalNode);
                obj->pathPos = 0;
                obj->weapon = 1;
                obj->kind = 2;
                sub->route = 900;
                sub->look = 0;
                sub->event = 0;
                setAnim(&obj->anim, gWalkAnims[obj->weapon], 0, 0x52, 3);
                gCurTask->func = huntTask;
                gHostages[sub->slot] = 0;
                gEnemiesLeft++;
                gHostagesLeft--;
            } else {
                obj->fromNode = getActorNode(obj);
                obj->goalNode = randomExitNode(obj->fromNode);
                obj->toNode = nextPathNode(obj->fromNode, obj->goalNode);
                obj->pathPos = 0;
                params[0] = 0x2E;
                params[1] = 0x3FFF;
                params[2] = 0;
                params[3] = 0x400;
                params[4] = 0;
                params[5] = 1;
                params[3] += gCheats.voicePitch;
                playSound(params);
                setAnim(&obj->anim, 0x20, 0, 0x52, 3);
                addScore(5000);
                if (gLevel >= 10 || gHostagesReached == 0) {
                    addHealth(target, 1);
                }
                gHostagesReached++;
                gCurTask->func = hostageEscapeTask;
            }
        }
    }
    updateActorCell(obj);
    collideActor(obj);
    obj->pos.vy = getFloorHeight(obj, (s32 *)&tmp, (s32 *)&tmp);
    drawActor(obj);
    if (obj->box.damage != 0 || sub->killed != 0) {
        if (obj->box.damage < 0) {
            obj->stunTimer = 200;
            obj->box.damage = 0;
            gCurTask->saved = gCurTask->func;
            gCurTask->func = stunnedTask;
            return;
        }
        obj->health -= obj->box.damage;
        if (obj->health <= 0) {
            if (gShots[obj->box.attacker].owner == gPlayerSlot) {
                addScore(-10000);
                params[0] = 0x2F;
                params[1] = 0x3FFF;
                params[2] = 0;
                params[3] = 0x400;
                params[4] = 0;
                params[5] = 1;
                params[3] += gCheats.voicePitch;
                playSound(params);
            }
            gCurTask->func = dieTask;
            gEvents[1] = -1;
            sub->state = -1;
            logHostage(obj, 1);
        }
        obj->box.damage = 0;
    }
}


void stunnedTask(void) {
    Actor *obj = (Actor *)gCurTask->vals;
    s32 tmp;

    widenBox(obj);
    collideActor(obj);
    obj->pos.vy = getFloorHeight(obj, &tmp, &tmp);
    drawActor(obj);
    addRadarDot(&obj->pos, obj->kind != 4 ? 4 : 0);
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
                if (gShots[obj->box.attacker].owner == gPlayerSlot) {
                    if (obj->kind == 4) {
                        addScore(-10000);
                    } else {
                        addScore(5000);
                    }
                } else {
                    addScore(5);
                }
                gCurTask->func = dieTask;
            }
        }
        obj->box.damage = 0;
    }
}

typedef struct {
    u8 top[4];
    u8 bottom[4];
} TextColors;
extern TextColors gExtraLifeColors;

void extraLifeTextTask(void) {
    ExtraLifeText *data = (ExtraLifeText *)gCurTask->vals;
    TextColors colors = gExtraLifeColors;

    if (data->timer & 8) {
        drawText(160, gScreenHeight - 30, gExtraLifeText, 0x600, 0x3C0, colors.top, colors.bottom);
    }
    if (data->timer != 0) {
        data->timer--;
    } else {
        removeCurrentTask();
    }
}

void giveExtraLife(void) {
    struct Task *task;
    ExtraLifeText *data;
    s16 *count = &gGameState.status.lives;

    if (*count != 15) {
        task = createTask(extraLifeTextTask, 1, 4);
        if (task != NULL) {
            data = task->vals;
            data->timer = 0x70;
            data->unk0 = 0;
            (*count)++;
        }
    }
}

void delayedRemoveTask(void) {
    s32 *t = (s32 *)gCurTask->vals;

    if (t[2] != 0) {
        t[2]--;
    } else {
        removeCurrentTask();
    }
}

void hostageTextTask(void) {
    if (gHostageTextTimer != 0) {
        drawText(160, gScreenHeight - 50, gHostageEscapedText, 0x300, 0x200, gColorWhite, gColorGreen);
        gHostageTextTimer--;
    }
}
