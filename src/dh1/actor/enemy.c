#include "common.h"
#include "psyq/libgte.h"
#include "task.h"
#include "dh1/object.h"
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
#include "dh1/gfx/gte.h"
#include "dh1/gfx/model.h"
#include "dh1/level/collision.h"
#include "dh1/level/level_load.h"
#include "dh1/level/path.h"
#include "dh1/main.h"
#include "dh1/object/item.h"
#include "dh1/object/level_object.h"
#include "dh1/player/player_state.h"
#include "dh1/ui/hud.h"
#include "dh1/ui/radar.h"
#include "dh1/ui/text.h"
#include "dh1/ui/title.h"

void func_80044470(void);
void func_8004475C(void);
void func_80044B74(void);
void func_8004525C(void);
void func_80045478(void);
void func_8004667C(void);
void func_80046ED4(void);
void func_800483C8(void);
void func_800487B4(void);
s16 func_80048BD4(Actor *obj);
void func_800492F8(SVECTOR *pos);
s32 func_800493D0();
void func_80049744(Actor *obj);
int abs(int);

s16 func_80043770(s16 x, s16 z) {
    return D_800A340C[(x << 8) + z];
}

void getPathNodePos(short id, SVECTOR *out) {
    PathNode *node = &D_800A3084[id];

    out->vx = node->x;
    out->vy = 0;
    out->vz = node->z;
}

s32 stepTowards(s32 value, s32 target, s32 step) {
    s32 d = value - target;

    if (d == 0) {
        return value;
    }
    if (d < 0) {
        if (-d < step) {
            return target;
        }
        return value + step;
    }
    if (d < step) {
        return target;
    }
    return value - step;
}

s16 stepAngleTowards(s32 from, s32 to, s32 step) {
    s32 d = (from - to) << 20 >> 20;
    s32 r;

    if (ABS(d) <= (s16)step) {
        return to & 0xFFF;
    }
    if (d >= 0) {
        r = from - step;
    } else {
        r = from + step;
    }
    return r & 0xFFF;
}

s32 func_80043858(SVECTOR *p, SVECTOR *a, SVECTOR *b) {
    s32 dot;
    s32 len;

    dot = ((p->vz - b->vz) * (p->vz - a->vz) - (p->vx - b->vx) * (a->vx - p->vx) + 0x800) >> 12;
    len = ((p->vx - a->vx) * (p->vx - a->vx) + (p->vz - a->vz) * (p->vz - a->vz) + 0x800) >> 12;
    if (len == 0) {
        return 0;
    }
    if (len + 0x800 < dot) {
        return -1;
    }
    if (dot < -0x800) {
        return -1;
    }
    return (dot << 12) / len;
}

s32 func_80043930(SVECTOR *a, SVECTOR *b, SVECTOR *c) {
    s32 ax = a->vx;
    s32 az = a->vz;
    s32 cross = (az - c->vz) * (b->vx - ax) - (ax - c->vx) * (b->vz - az);

    if (cross < 0) {
        cross = -cross;
    }
    return SquareRoot0(cross);
}

s16 func_800439A4(s16 exclude) {
    s16 i = 0;
    s16 idx = randRange(D_800A3464);
    s16 id;

    while (1) {
        id = D_800A7F98[idx];
        if (id != exclude && D_800A3084[id].type == 2) {
            return id;
        }
        idx = (idx + 1) % D_800A3464;
        if (++i >= 51) {
            return D_800A7F98[0];
        }
    }
}

s32 distance3D(SVECTOR *a, SVECTOR *b) {
    s32 dx = (a->vx - b->vx) >> 4;
    s32 dy = (a->vy - b->vy) >> 4;
    s32 dz = (a->vz - b->vz) >> 4;

    return SquareRoot0(dx * dx + dy * dy + dz * dz) << 4;
}

s32 func_80043B0C(SVECTOR *v) {
    return SquareRoot0(v->vx * v->vx + v->vy * v->vy + v->vz * v->vz);
}

s32 func_80043B6C(SVECTOR *out, Actor *obj) {
    SVECTOR b;
    SVECTOR a;
    s32 dist;

    getPathNodePos(obj->fromNode, &a);
    getPathNodePos(obj->toNode, &b);
    out->vx = lerp12(a.vx, b.vx, obj->pathPos);
    out->vy = lerp12(a.vy, b.vy, obj->pathPos);
    out->vz = lerp12(a.vz, b.vz, obj->pathPos);
    dist = distanceXZ(out, &obj->pos);
    out->vx += lerp12(obj->offsetX, 0, dist * 2);
    out->vz += lerp12(obj->offsetZ, 0, dist * 2);
    return dist;
}

s16 randomPathNode(s16 exclude) {
    s16 idx;

    do {
        do {
            idx = randRange(D_800A31DC);
        } while (idx == exclude);
    } while (D_800A3084[idx].type == 3);
    return idx;
}

s16 func_80043CC4(s16 idx) {
    PathNode *node;
    PathNode *nodes;
    s16 tries = 0;
    s16 dir = randRange(4);
    s16 next;

    nodes = D_800A3084;
    node = &D_800A3084[idx];
retry:
    next = node->links[dir];
    if (next != -1 && nodes[next].type != 3) {
        return next;
    }
    dir = (dir + 1) & 3;
    if (++tries < 7) {
        goto retry;
    }
    return node->links[0];
}

short func_80043D68(short a, short b, short scale) {
    SVECTOR va;
    SVECTOR vb;
    int d;

    getPathNodePos(a, &va);
    getPathNodePos(b, &vb);
    d = distance3D(&vb, &va);
    return d != 0 ? (scale << 12) / d : 0x1000;
}

void func_80043E14(SVECTOR *rot, SVECTOR *v, SVECTOR *base, SVECTOR *out) {
    VECTOR tmp;

    func_80023C7C(rot, &D_801FB868);
    ApplyMatrix(&D_801FB868, v, &tmp);
    out->vx = base->vx + tmp.vx;
    out->vy = base->vy + tmp.vy;
    out->vz = base->vz + tmp.vz;
}

void func_80043EA8(void) {
    Actor *obj = (Actor *)gCurTask->vals;
    SVECTOR *target;
    u16 *info;
    s32 params[6];
    s16 tmp;
    s32 ang;
    s32 d;

    func_8003E384(obj);
    func_8002A270(&obj->pos, 4);
    if (obj->stunTimer == 0) {
        advanceAnim(&obj->anim);
    }
    func_8003146C(obj);
    obj->pos.vy = func_80023E80(obj, (s32 *)&tmp, (s32 *)&tmp);
    func_80031320(obj);
    if (obj->stunTimer == 0 && (s16)func_8004BF0C(&obj->pos) != 0) {
        if ((s16)randRange(2) != 0) {
            tmp = 0x2A;
        } else {
            tmp = 0x2B;
        }
        setAnim(&obj->anim, tmp, 0, 0x52, 8);
        gCurTask->func = func_8004BFB8;
        obj->unk15E = 0;
        return;
    }
    info = (u16 *)D_800A353C[(u16)obj->anim.id].p;
    func_80049064(obj, 0);
    if (obj->stunTimer != 0) {
        obj->stunTimer--;
        return;
    }
    if (D_801F7D50.task == NULL) {
        if (obj->kind == 8 || obj->kind == 0x12) {
            setAnim(&obj->anim, D_8007C550[obj->weapon], 0, 0x52, 8);
        } else {
            setAnim(&obj->anim, D_8007C560[obj->weapon], 0, 0x52, 8);
        }
        if (obj->marker != NULL) {
            obj->marker->active = 0;
        }
        obj->unk15E = 0;
        gCurTask->func = gCurTask->saved;
        return;
    }
    target = (SVECTOR *)D_801F7D50.task->vals;
    if (obj->kind == 0x12) {
        target = (SVECTOR *)D_801C08F8[obj->plan.lookout.target];
        if (target == NULL) {
            setAnim(&obj->anim, D_8007C550[obj->weapon], 0, 0x52, 8);
            gCurTask->func = gCurTask->saved;
            return;
        }
    }
    if (obj->fireDelay != 0) {
        obj->fireDelay--;
    }
    ang = angleXZ(target, &obj->pos);
    if (info[10] < obj->anim.time) {
        d = abs(((s16)(ang - (obj->rot.vy + obj->headYaw)) << 20) >> 20);
        if (d >= obj->sightAngle || (s16)func_80042DD0(obj, target, -1) == 0) {
            if (obj->kind == 8 || obj->kind == 0x12) {
                setAnim(&obj->anim, D_8007C550[obj->weapon], 0, 0x52, 8);
            } else {
                setAnim(&obj->anim, D_8007C560[obj->weapon], 0, 0x52, 8);
            }
            if (obj->marker != NULL) {
                obj->marker->active = 0;
            }
            obj->unk15E = 0;
            gCurTask->func = gCurTask->saved;
            return;
        }
        if (obj->clearShot == 0) {
            if (obj->kind == 8 || obj->kind == 0x12) {
                setAnim(&obj->anim, D_8007C550[obj->weapon], 0, 0x52, 8);
            } else {
                setAnim(&obj->anim, D_8007C560[obj->weapon], 0, 0x52, 8);
            }
            if (obj->marker != NULL) {
                obj->marker->active = 0;
            }
            obj->unk15E = 0;
            gCurTask->func = gCurTask->saved;
            return;
        }
        if (D_800A304C != 0) {
            D_800A304C--;
        }
        if (D_800A304C == 0) {
            params[0] = (s16)randRange(2) + 0x3B;
            params[1] = func_80050974(&obj->pos, 0x3FFF);
            params[2] = func_800508F0(&obj->pos) * 4;
            params[3] = (s16)randRange(0x100) + 0x380;
            params[4] = 0;
            params[5] = 1;
            params[3] += D_801C1EF0.voicePitch;
            func_8004FB78(params);
            D_800A304C = (s16)randRange(0x18);
        }
        switch (obj->weapon) {
        case 1:
            gCurTask->func = func_80044470;
            break;
        case 3:
            obj->fireDelay = 0;
            obj->burst = 2;
            gCurTask->func = func_8004475C;
            break;
        case 4:
            obj->fireDelay = 0;
            obj->burst = 5;
            gCurTask->func = func_8004475C;
            break;
        case 6:
            obj->fireDelay = 0;
            obj->burst = 9;
            gCurTask->func = func_8004475C;
            break;
        case 2:
        case 5:
            gCurTask->func = func_80044B74;
            break;
        }
    }
    if ((s16)func_80042DD0(obj, target, -1) != 0) {
        obj->rot.vy = stepAngleTowards(obj->rot.vy, (s16)ang, 0xA0);
        if (obj->marker != NULL) {
            obj->markerZoom = stepTowards(obj->markerZoom, 0xC0, 0x80);
            obj->marker->active = -1;
        }
        return;
    }
    if (obj->marker != NULL) {
        obj->marker->active = 0;
    }
    if (obj->kind == 8 || obj->kind == 0x12) {
        setAnim(&obj->anim, D_8007C550[obj->weapon], 0, 0x52, 8);
    } else {
        setAnim(&obj->anim, D_8007C560[obj->weapon], 0, 0x52, 3);
    }
    obj->unk15E = 0;
    gCurTask->func = gCurTask->saved;
}


void func_80044470(void) {
    Actor *obj = (Actor *)gCurTask->vals;
    void *target;
    s16 tmp;

    func_8003E384(obj);
    func_8002A270(&obj->pos, 4);
    if (obj->stunTimer == 0) {
        advanceAnim(&obj->anim);
    }
    func_8003146C(obj);
    obj->pos.vy = func_80023E80(obj, &tmp, &tmp);
    func_80031320(obj);
    if (D_801F7D50.task == NULL) {
        if (obj->kind == 8 || obj->kind == 0x12) {
            setAnim(&obj->anim, D_8007C550[obj->weapon], 0, 0x52, 8);
        } else {
            setAnim(&obj->anim, D_8007C560[obj->weapon], 0, 0x52, 8);
        }
        if (obj->marker != NULL) {
            obj->marker->active = 0;
        }
        obj->unk15E = 0;
        gCurTask->func = gCurTask->saved;
        return;
    }
    target = D_801F7D50.task->vals;
    if (obj->stunTimer == 0 && (s16)func_8004BF0C(&obj->pos) != 0) {
        if ((s16)randRange(2) != 0) {
            tmp = 0x2A;
        } else {
            tmp = 0x2B;
        }
        setAnim(&obj->anim, tmp, 0, 0x52, 8);
        gCurTask->func = func_8004BFB8;
        return;
    }
    func_80049064(obj, 0);
    if (obj->stunTimer != 0) {
        obj->stunTimer--;
        return;
    }
    obj->fireDelay = 0;
    obj->shotFired = func_80048BD4(obj);
    if (obj->kind == 0x12) {
        target = (void *)D_801C08F8[obj->plan.lookout.target];
        if (target == NULL) {
            setAnim(&obj->anim, D_8007C550[obj->weapon], 0, 0x52, 8);
            gCurTask->func = gCurTask->saved;
            return;
        }
    }
    if (func_80042DD0(obj, target, -1) != 0) {
        setAnim(&obj->anim, D_8007C580[obj->weapon], 0, 0x28, 3);
        if (obj->marker != NULL) {
            obj->marker->active = -1;
        }
        gCurTask->func = func_80043EA8;
        return;
    }
    if (obj->kind == 8 || obj->kind == 0x12) {
        setAnim(&obj->anim, D_8007C550[obj->weapon], 0, 0x52, 8);
    } else {
        setAnim(&obj->anim, D_8007C560[obj->weapon], 0, 0x52, 8);
    }
    if (obj->marker != NULL) {
        obj->marker->active = 0;
    }
    obj->unk15E = 0;
    gCurTask->func = gCurTask->saved;
}

void func_8004475C(void) {
    Actor *obj = (Actor *)gCurTask->vals;
    SVECTOR *target;
    u16 *anim;
    s16 speed;
    s16 tmp;
    s16 id;

    func_8003E384(obj);
    func_8002A270(&obj->pos, 4);
    if (obj->stunTimer == 0) {
        advanceAnim(&obj->anim);
    }
    func_8003146C(obj);
    obj->pos.vy = func_80023E80(obj, &tmp, &tmp);
    func_80031320(obj);
    if (D_801F7D50.task == NULL) {
        if (obj->kind == 8 || obj->kind == 0x12) {
            setAnim(&obj->anim, D_8007C550[obj->weapon], 0, 0x52, 8);
        } else {
            setAnim(&obj->anim, D_8007C560[obj->weapon], 0, 0x52, 8);
        }
        if (obj->marker != NULL) {
            obj->marker->active = 0;
        }
        obj->unk15E = 0;
        gCurTask->func = gCurTask->saved;
        return;
    }
    target = (SVECTOR *)D_801F7D50.task->vals;
    if (obj->stunTimer == 0 && (s16)func_8004BF0C(&obj->pos) != 0) {
        if ((s16)randRange(2) != 0) {
            tmp = 0x2A;
        } else {
            tmp = 0x2B;
        }
        setAnim(&obj->anim, tmp, 0, 0x52, 8);
        gCurTask->func = func_8004BFB8;
        return;
    }
    anim = (u16 *)D_800A353C[obj->anim.id].p;
    func_80049064(obj, 0);
    if (obj->stunTimer != 0) {
        obj->stunTimer--;
        return;
    }
    obj->shotFired = func_80048BD4(obj);
    if (obj->shotFired != 0) {
        if (obj->kind == 0x12) {
            target = (SVECTOR *)D_801C08F8[obj->plan.lookout.target];
            if (target == NULL) {
                setAnim(&obj->anim, D_8007C550[obj->weapon], 0, 0x52, 8);
                gCurTask->func = gCurTask->saved;
                return;
            }
        }
        obj->rot.vy = stepAngleTowards(obj->rot.vy, (s16)angleXZ(target, &obj->pos), 0xA0);
        if (obj->burst != 0) {
            setAnim(&obj->anim, D_8007C580[obj->weapon], anim[10] - 600, 0x28, 0);
            if (obj->marker != NULL) {
                obj->marker->active = -1;
            }
            obj->burst--;
            return;
        }
        if (obj->weapon == 4) {
            speed = 0x3C;
        } else if (obj->weapon == 3) {
            speed = 0x50;
        } else {
            speed = 0x50;
        }
        if ((s16)func_80042DD0(obj, target, -1) != 0) {
            setAnim(&obj->anim, D_8007C580[obj->weapon], 0, speed, 4);
            if (obj->marker != NULL) {
                obj->marker->active = -1;
            }
            gCurTask->func = func_80043EA8;
            return;
        }
        if (obj->kind == 8 || obj->kind == 0x12) {
            setAnim(&obj->anim, D_8007C550[obj->weapon], 0, 0x52, 8);
        } else {
            setAnim(&obj->anim, D_8007C560[obj->weapon], 0, 0x52, 8);
        }
        if (obj->marker != NULL) {
            obj->marker->active = 0;
        }
        gCurTask->func = gCurTask->saved;
        return;
    }
    if (obj->fireDelay != 0) {
        obj->fireDelay--;
    }
    if (obj->marker != NULL) {
        obj->marker->active = -1;
    }
}

void func_80044B74(void) {
    Actor *obj = (Actor *)gCurTask->vals;
    void *target;
    s16 tmp;

    func_8003E384(obj);
    func_8002A270(&obj->pos, 4);
    if (obj->stunTimer == 0) {
        advanceAnim(&obj->anim);
    }
    func_8003146C(obj);
    obj->pos.vy = func_80023E80(obj, &tmp, &tmp);
    func_80031320(obj);
    if (D_801F7D50.task == NULL) {
        if (obj->kind == 8 || obj->kind == 0x12) {
            setAnim(&obj->anim, D_8007C550[obj->weapon], 0, 0x52, 8);
        } else {
            setAnim(&obj->anim, D_8007C560[obj->weapon], 0, 0x52, 8);
        }
        if (obj->marker != NULL) {
            obj->marker->active = 0;
        }
        obj->unk15E = 0;
        gCurTask->func = gCurTask->saved;
        return;
    }
    target = D_801F7D50.task->vals;
    if (obj->stunTimer == 0 && (s16)func_8004BF0C(&obj->pos) != 0) {
        if ((s16)randRange(2) != 0) {
            tmp = 0x2A;
        } else {
            tmp = 0x2B;
        }
        setAnim(&obj->anim, tmp, 0, 0x52, 8);
        gCurTask->func = func_8004BFB8;
        return;
    }
    func_80049064(obj, 0);
    if (obj->stunTimer != 0) {
        obj->stunTimer--;
        return;
    }
    obj->fireDelay = 0;
    obj->shotFired = func_80048BD4(obj);
    if (obj->kind == 0x12) {
        target = (void *)D_801C08F8[obj->plan.lookout.target];
        if (target == NULL) {
            setAnim(&obj->anim, D_8007C550[obj->weapon], 0, 0x52, 8);
            gCurTask->func = gCurTask->saved;
            return;
        }
    }
    if (func_80042DD0(obj, target, -1) != 0) {
        setAnim(&obj->anim, D_8007C580[obj->weapon], 0, 0xA0, 3);
        if (obj->marker != NULL) {
            obj->marker->active = -1;
        }
        gCurTask->func = func_80043EA8;
        return;
    }
    if (obj->kind == 8 || obj->kind == 0x12) {
        setAnim(&obj->anim, D_8007C550[obj->weapon], 0, 0x52, 8);
    } else {
        setAnim(&obj->anim, D_8007C560[obj->weapon], 0, 0x52, 8);
    }
    if (obj->marker != NULL) {
        obj->marker->active = 0;
    }
    gCurTask->func = gCurTask->saved;
}

void func_80044E9C(void) {
    Actor *obj = (Actor *)gCurTask->vals;
    SVECTOR *target;
    struct Task *task;
    AimMarker *sub;
    s32 unused;
    s16 tmp;
    s16 anim;
    s16 speed;

    func_8003E384(obj);
    func_8002A270(&obj->pos, 4);
    func_8003146C(obj);
    obj->pos.vy = func_80023E80(obj, &tmp, &tmp);
    func_80031320(obj);
    if (D_801F7D50.task == NULL) {
        if (obj->kind == 8 || obj->kind == 0x12) {
            setAnim(&obj->anim, D_8007C550[obj->weapon], 0, 0x52, 8);
        } else {
            setAnim(&obj->anim, D_8007C560[obj->weapon], 0, 0x52, 8);
        }
        if (obj->marker != NULL) {
            obj->marker->active = 0;
        }
        obj->unk15E = 0;
        gCurTask->func = gCurTask->saved;
        return;
    }
    target = (SVECTOR *)D_801F7D50.task->vals;
    if (obj->stunTimer == 0 && (s16)func_8004BF0C(&obj->pos) != 0) {
        if ((s16)randRange(2) == 0) {
            tmp = 0x2B;
        } else {
            tmp = 0x2A;
        }
        setAnim(&obj->anim, tmp, 0, 0x52, 8);
        gCurTask->func = func_8004BFB8;
        obj->unk15E = 0;
        return;
    }
    obj->seesPlayer = 0;
    obj->shotFired = 0;
    anim = D_8007C580[obj->weapon];
    switch (obj->weapon) {
    case 3:
        speed = 0xF6;
        break;
    case 2:
    case 4:
    case 5:
    case 6:
        speed = 0x19A;
        break;
    case 1:
    default:
        speed = 0x52;
        break;
    }
    setAnim(&obj->anim, anim, 0, speed, obj->aimBlend);
    if (obj->kind == 0x12) {
        gCurTask->func = func_80043EA8;
        obj->marker = NULL;
        return;
    }
    if (D_801C1EF0.aimMarkers != 0 && (task = createTask(func_8002A40C, 1, 0x20)) != NULL) {
        sub = (AimMarker *)task->vals;
        obj->marker = sub;
        sub->target = obj;
        sub->victim = target;
        sub->timer = 0;
        sub->size = 1;
        sub->active = -1;
        obj->swayXStep = randRange(0x40) - 0x20;
        obj->swayYStep = randRange(0x80) + 0x40;
        obj->swayX = 0;
        obj->swayY = 0;
        obj->markerZoom = 0x1000;
    } else {
        obj->marker = NULL;
    }
    gCurTask->func = func_80043EA8;
}

INCLUDE_RODATA("asm/dh1/nonmatchings/actor/enemy", D_8007ADC8);

void func_80045164(void) {
    Actor *obj = (Actor *)gCurTask->vals;
    s16 tmp;

    func_8003E384(obj);
    func_8002A270(&obj->pos, 4);
    func_8003146C(obj);
    obj->pos.vy = func_80023E80(obj, &tmp, &tmp);
    func_80031320(obj);
    obj->burst = randRange(4) + 1;
    obj->shotFired = 0;
    gCurTask->func = func_8004525C;
    if (obj->stunTimer == 0 && (s16)func_8004BF0C(&obj->pos) != 0) {
        if ((s16)randRange(2) != 0) {
            tmp = 0x2A;
        } else {
            tmp = 0x2B;
        }
        setAnim(&obj->anim, tmp, 0, 0x52, 8);
        gCurTask->func = func_8004BFB8;
    }
}

void func_8004525C(void) {
    Actor *obj = (Actor *)gCurTask->vals;
    SVECTOR *target;
    u16 *anim;
    s16 angle;
    s16 tmp;

    func_8003E384(obj);
    func_8002A270(&obj->pos, 4);
    if (obj->stunTimer == 0) {
        advanceAnim(&obj->anim);
    }
    func_8003146C(obj);
    obj->pos.vy = func_80023E80(obj, &tmp, &tmp);
    func_80031320(obj);
    if (obj->plan.captive.partner == NULL) {
        gCurTask->func = gCurTask->saved;
        return;
    }
    target = (SVECTOR *)obj->plan.captive.partner->vals;
    if (obj->stunTimer == 0 && (s16)func_8004BF0C(&obj->pos) != 0) {
        if ((s16)randRange(2) != 0) {
            tmp = 0x2A;
        } else {
            tmp = 0x2B;
        }
        setAnim(&obj->anim, tmp, 0, 0x52, 8);
        gCurTask->func = func_8004BFB8;
        return;
    }
    anim = (u16 *)D_800A353C[obj->anim.id].p;
    func_80049064(obj, 0);
    if (obj->stunTimer != 0) {
        obj->stunTimer--;
        return;
    }
    if (obj->fireDelay != 0) {
        obj->fireDelay--;
    }
    angle = angleXZ(target, &obj->pos) - 0x400;
    obj->targetRot.vy = angle & 0xFFF;
    if (obj->rot.vy == obj->targetRot.vy && obj->anim.time >= anim[11]) {
        if (func_80042DD0(obj, target, -1) == 0) {
            setAnim(&obj->anim, 0xF, 0, 0xA4, 3);
            gCurTask->func = gCurTask->saved;
        } else {
            gCurTask->func = func_80045478;
        }
        return;
    }
    obj->rot.vy = stepAngleTowards(obj->rot.vy, angle, 0xA0);
}

void func_80045478(void) {
    Actor *obj = (Actor *)gCurTask->vals;
    s32 params[6];
    s16 tmp;

    func_8003E384(obj);
    obj->rot.vy = stepAngleTowards(obj->rot.vy, obj->targetRot.vy, 0xA0);
    func_8002A270(&obj->pos, 4);
    if (obj->stunTimer == 0) {
        advanceAnim(&obj->anim);
    }
    func_8003146C(obj);
    obj->pos.vy = func_80023E80(obj, &tmp, &tmp);
    func_80031320(obj);
    if (obj->stunTimer == 0 && (s16)func_8004BF0C(&obj->pos) != 0) {
        if ((s16)randRange(2) != 0) {
            tmp = 0x2A;
        } else {
            tmp = 0x2B;
        }
        setAnim(&obj->anim, tmp, 0, 0x52, 8);
        gCurTask->func = func_8004BFB8;
        return;
    }
    func_80049064(obj, 0);
    if (obj->stunTimer != 0) {
        obj->stunTimer--;
        return;
    }
    obj->fireDelay = 2;
    obj->shotFired = -1;
    obj->fired = -1;
    func_80056ADC(&obj->pos, 0x800);
    obj->rot.vy += 0x400;
    func_800369FC(obj, 1, 0, 0, 0);
    obj->rot.vy -= 0x400;
    params[0] = 6;
    params[1] = func_80050974(&obj->pos, 0x3FFF);
    params[2] = func_800508F0(&obj->pos) * 4;
    params[3] = 0x400;
    params[4] = 0;
    params[5] = 0;
    func_8004FB78(params);
    setAnim(&obj->anim, 0xF, 0, 0xA4, 3);
    gCurTask->func = gCurTask->saved;
}

typedef struct {
    s16 v[8];
} RangeTable;
extern RangeTable D_8007ADC8;

void func_8004566C(void) {
    Actor *obj = (Actor *)gCurTask->vals;
    SVECTOR *player;
    SVECTOR pos;
    VECTOR unused;
    SVECTOR d;
    RangeTable ranges = D_8007ADC8;
    PatrolPlan *route;
    s32 diff;
    s16 tmp;
    s16 dist;
    s16 a;

    func_8003E384(obj);
    func_8002A270(&obj->pos, 4);
    route = (PatrolPlan *)&obj->plan.args[0];
    if (D_801F7D50.task == NULL) {
        func_80031200(obj);
        func_8003146C(obj);
        obj->pos.vy = func_80023E80(obj, (s32 *)&tmp, (s32 *)&tmp);
        func_80031320(obj);
        obj->seesPlayer = 0;
        obj->pathTimer = randRange(20) + 40;
        switch (obj->kind) {
        case 7:
        case 11:
            gCurTask->func = func_80046030;
            break;
        case 8:
            gCurTask->func = func_80046ED4;
            break;
        case 2:
            gCurTask->func = func_80047F7C;
            break;
        case 9:
            obj->routeIndex = randRange(4) + (s16)(obj->routeIndex - 2);
            if (obj->routeIndex < 0) {
                obj->routeIndex += route->count;
            }
            if (obj->routeIndex >= route->count) {
                obj->routeIndex -= route->count;
            }
            obj->goalNode = route->path[obj->routeIndex];
            obj->pathPos = 0;
            obj->fromNode = func_80039458(obj);
            obj->toNode = func_80043770(obj->fromNode, obj->goalNode);
            obj->stuckTime = 0;
            gCurTask->func = func_8004667C;
            break;
        case 10:
            gCurTask->func = func_80065110;
            break;
        }
        return;
    }
    player = (SVECTOR *)D_801F7D50.task->vals;
    if (obj->seesPlayer != 0) {
        d.vx = obj->pos.vx - player->vx;
        d.vy = obj->pos.vy - player->vy;
        d.vz = obj->pos.vz - player->vz;
        dist = func_80043B0C(&d);
        if (dist < ranges.v[obj->weapon]) {
            obj->stuckTime = 0;
            func_80031200(obj);
            func_8003146C(obj);
            obj->pos.vy = func_80023E80(obj, (s32 *)&tmp, (s32 *)&tmp);
            func_80031320(obj);
            gCurTask->saved = gCurTask->func;
            gCurTask->func = func_80044E9C;
            return;
        }
        pos.vx = player->vx + (d.vx << 11) / dist;
        pos.vy = player->vy + (d.vy << 11) / dist;
        pos.vz = player->vz + (d.vz << 11) / dist;
    } else {
        dist = func_80043B6C(&pos, obj);
    }
    a = angleXZ(&pos, &obj->pos) & 0xFFF;
    obj->targetRot.vy = a;
    obj->rot.vy = stepAngleTowards(obj->rot.vy, a, 0x80) & 0xFFF;
    func_80045EF4(obj, dist);
    if (obj->pathTimer != 0) {
        obj->pathTimer--;
    }
    if ((dist > 0x600 && obj->pathTimer == 0) || (obj->stuckTime > 90 && obj->pathTimer == 0)) {
        obj->pathTimer = randRange(20) + 40;
        obj->pathPos = 0;
        obj->stuckTime = 0;
        obj->goalNode = func_80039458((Actor *)player);
        obj->fromNode = func_80039458(obj);
        obj->toNode = func_80043770(obj->fromNode, obj->goalNode);
    }
    if (obj->pathPos >= 0x1000 && obj->seesPlayer == 0) {
        if (dist > 0x140) {
            obj->pathPos = 0x1000;
            obj->stuckTime++;
        } else {
            obj->pathPos = 0;
            obj->goalNode = func_80039458((Actor *)player);
            obj->fromNode = obj->toNode;
            obj->toNode = func_80043770(obj->toNode, obj->goalNode);
        }
    }
    if (--obj->lookTimer < 0) {
        obj->lookTimer = randRange(10) + 10;
        a = angleXZ(player, &obj->pos) - (obj->rot.vy + obj->headYaw);
        diff = (a << 20) >> 20;
        if (obj->sightAngle > ABS(diff) && (s16)func_80042DD0(obj, player, 0) != 0) {
            obj->seesPlayer = -1;
        } else {
            obj->pathTimer = randRange(20) + 40;
            switch (obj->kind) {
            case 7:
            case 11:
                gCurTask->func = func_80046030;
                break;
            case 8:
                gCurTask->func = func_80046ED4;
                break;
            case 2:
                gCurTask->func = func_80047F7C;
                break;
            case 9:
                obj->routeIndex = randRange(4) + (s16)(obj->routeIndex - 2);
                if (obj->routeIndex < 0) {
                    obj->routeIndex += route->count;
                }
                if (obj->routeIndex >= route->count) {
                    obj->routeIndex -= route->count;
                }
                obj->goalNode = route->path[obj->routeIndex];
                obj->pathPos = 0;
                obj->fromNode = func_80039458(obj);
                obj->toNode = func_80043770(obj->fromNode, obj->goalNode);
                obj->stuckTime = 0;
                gCurTask->func = func_8004667C;
                break;
            case 10:
                gCurTask->func = func_80065110;
                break;
            }
        }
    }
    func_80031200(obj);
    func_8003146C(obj);
    obj->pos.vy = func_80023E80(obj, (s32 *)&tmp, (s32 *)&tmp);
    func_80031320(obj);
    if (obj->stunTimer == 0 && (s16)func_8004BF0C(&obj->pos) != 0) {
        if ((s16)randRange(2) != 0) {
            tmp = 0x2A;
        } else {
            tmp = 0x2B;
        }
        setAnim(&obj->anim, tmp, 0, 0x52, 8);
        gCurTask->saved = gCurTask->func;
        gCurTask->func = func_8004BFB8;
        return;
    }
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
                func_80049820(5000);
            } else {
                func_80049820(5);
            }
            D_800A61B0[2] = -1;
            gCurTask->func = func_80039858;
        }
        obj->box.damage = 0;
    }
}

s16 func_80045EF4(Actor *obj, s32 speed) {
    s16 step;

    if (obj->rot.vy == obj->targetRot.vy) {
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
        step = lerp12(obj->anim.speed * 4, 1, (s16)((speed << 12) / 0x600));
        if (step < 0) {
            step = 0;
        }
        obj->pathPos += step;
    } else {
        step = 0;
    }
    return step;
}

void func_80046030(void) {
    Actor *obj = (Actor *)gCurTask->vals;
    NoiseList *path = D_801F7D70->vals;
    PathNode *node;
    SVECTOR *p;
    SVECTOR pos;
    SVECTOR from;
    SVECTOR to;
    SVECTOR unused;
    PatrolPlan *route;
    s16 tmp;
    s32 step;
    s16 a;
    s16 x;
    s16 z;
    s32 dist;

    func_8003E384(obj);
    func_8002A270(&obj->pos, 4);
    route = (PatrolPlan *)&obj->plan.args[0];
    step = 0;
    if (D_800A3084[obj->toNode].id != 0) {
        getPathNodePos(obj->fromNode, &from);
        getPathNodePos(obj->toNode, &to);
        pos.vx = lerp12(from.vx, to.vx, obj->pathPos);
        pos.vy = lerp12(from.vy, to.vy, obj->pathPos);
        pos.vz = lerp12(from.vz, to.vz, obj->pathPos);
        dist = distanceXZ(&pos, &obj->pos);
    } else {
        dist = func_80043B6C(&pos, obj);
    }
    if (route->route == 0) {
        a = angleXZ(&pos, &obj->pos) & 0xFFF;
        obj->targetRot.vy = a;
        obj->rot.vy = stepAngleTowards(obj->rot.vy, a, 0x80) & 0xFFF;
        func_8004916C(obj, dist);
        step = func_80045EF4(obj, dist);
    } else {
        advanceAnim(&obj->anim);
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
            obj->pathTimer = randRange(20) + 40;
            if (obj->toNode == obj->goalNode) {
                obj->goalNode = randomPathNode(obj->toNode);
            }
            obj->fromNode = obj->toNode;
            obj->toNode = func_80043770(obj->toNode, obj->goalNode);
        }
    }
    if (obj->stunTimer == 0 && (s16)func_8004BF0C(&obj->pos) != 0) {
        if ((s16)randRange(2) != 0) {
            tmp = 0x2A;
        } else {
            tmp = 0x2B;
        }
        setAnim(&obj->anim, tmp, 0, 0x52, 8);
        gCurTask->saved = gCurTask->func;
        gCurTask->func = func_8004BFB8;
        return;
    }
    tmp = func_80056B8C(&obj->pos, obj->hearRange);
    if (tmp != -1 && D_801F7D50.task != NULL) {
        if ((s16)func_80042DD0(obj, D_801F7D50.task->vals, 0) != 0) {
            if (route->route != 0) {
                route->route = 0;
                setAnim(&obj->anim, D_8007C560[obj->weapon], 0, 0x52, 4);
            }
            func_800492F8(&obj->pos);
            obj->seesPlayer = -1;
            gCurTask->func = func_8004566C;
        } else {
            p = &path->pos[tmp];
            x = (p->vx >> 9) + D_800A79F0.x;
            z = (p->vz >> 9) + D_800A79F0.z;
            obj->goalNode = D_800A31B4[z * 64 + x];
            obj->pathTimer = randRange(20) + 40;
            obj->pathPos = 0;
            obj->stuckTime = 0;
            if (route->route != 0) {
                route->route = 0;
                setAnim(&obj->anim, D_8007C560[obj->weapon], 0, 0x52, 4);
            }
            obj->noticeTimer = 10;
            gCurTask->func = func_800483C8;
        }
    }
    if ((s16)func_800493D0(obj) != 0 && route->route != 0) {
        route->route = 0;
        setAnim(&obj->anim, D_8007C560[obj->weapon], 0, 0x52, 8);
    }
    func_80031200(obj);
    func_8003146C(obj);
    obj->pos.vy = func_80023E80(obj, (s32 *)&tmp, (s32 *)&tmp);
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
            if (obj->kind == 11) {
                D_800A61B0[3] = -1;
            }
        }
        obj->box.damage = 0;
    }
    func_80049744(obj);
}

void func_80046598(void) {
    Actor *obj = (Actor *)gCurTask->vals;
    SVECTOR unused[2];

    obj->rot.vy = obj->startYaw = obj->plan.args[1] << 9;
    obj->goalNode = randomPathNode(-1);
    obj->toNode = func_80043770(obj->fromNode, obj->goalNode);
    obj->lookTimer = randRange(0x14) + 0x14;
    obj->seesPlayer = 0;
    if (obj->plan.args[0] != 0) {
        if (obj->kind == 11) {
            setAnim(&obj->anim, 0x28, 0, 0xF6, 0);
            obj->kind = 7;
        } else {
            setAnim(&obj->anim, D_8007C550[obj->weapon], 0, 0x52, 0);
        }
    }
    gCurTask->func = func_80046030;
}

void func_8004667C(void) {
    Actor *obj = (Actor *)gCurTask->vals;
    s16 *sub;
    PatrolPlan *rt;
    NoiseList *path = D_801F7D70->vals;
    PathNode *node;
    s16 tmp;
    SVECTOR pos;
    VECTOR unused;
    SVECTOR unused2;
    s32 *tbl;
    u8 *src;
    s32 step;
    s16 wrap;
    s16 a;
    s16 i;
    s16 off;
    s16 len;
    s32 dist;
    s32 u;
    u8 d;

    rt = (PatrolPlan *)&obj->plan.args[0];
    sub = (s16 *)rt;
    step = 0;
    func_8003E384(obj);
    func_8002A270(&obj->pos, 4);
    dist = func_80043B6C(&pos, obj);
    if (obj->plan.args[6] != 0) {
        obj->plan.args[6]--;
        obj->rot.vy = stepAngleTowards(obj->rot.vy, obj->targetRot.vy, 0x80) & 0xFFF;
    } else {
        a = angleXZ(&pos, &obj->pos) & 0xFFF;
        obj->targetRot.vy = a;
        obj->rot.vy = stepAngleTowards(obj->rot.vy, a, 0x80) & 0xFFF;
        func_8004916C(obj, dist);
        step = func_80045EF4(obj, dist);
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
            wrap = 0;
            obj->pathPos = 0;
            obj->stuckTime = 0;
            if (obj->toNode == obj->goalNode) {
                obj->routeIndex += rt->dir;
                if (obj->routeIndex < 0) {
                    if (rt->endMode == 0) {
                        obj->routeIndex = 1;
                        rt->dir = -rt->dir;
                    } else {
                        obj->routeIndex = rt->count - 1;
                    }
                    wrap = -1;
                }
                if (obj->routeIndex >= rt->count) {
                    if (rt->endMode == 0) {
                        obj->routeIndex = rt->count - 2;
                        rt->dir = -rt->dir;
                    } else {
                        obj->routeIndex = 0;
                    }
                    wrap = -1;
                }
                obj->goalNode = rt->path[obj->routeIndex];
                if (wrap == -1 && rt->endMode == 2) {
                    switch (rt->nextPlan) {
                    case 0:
                        obj->kind = 7;
                        sub[0] = 0;
                        sub[1] = 0;
                        gCurTask->func = func_80046030;
                        break;
                    case 1:
                        obj->kind = 8;
                        sub[0] = ((u16)rt->nextArg << 9) & 0xFFF;
                        sub[1] = 0;
                        sub[8] = 0;
                        sub[9] = 1;
                        setAnim(&obj->anim, D_8007C550[obj->weapon], 0, 0x52, 8);
                        gCurTask->func = func_80046ED4;
                        break;
                    case 2:
                        obj->kind = 11;
                        gCurTask->func = func_80046030;
                        break;
                    case 3:
                        obj->kind = 6;
                        gCurTask->func = func_80064088;
                        break;
                    case 5:
                        obj->kind = 2;
                        sub[0] = rt->nextArg * 30;
                        sub[2] = 0;
                        gCurTask->func = func_80047F7C;
                        break;
                    case 6:
                        obj->kind = 3;
                        sub[0] = rt->nextArg * 30;
                        sub[9] = 0;
                        sub[31] = obj->rot.vy;
                        gCurTask->func = func_800487B4;
                        break;
                    case 7:
                        off = (u16)rt->nextArg * 2;
                        len = (u16)rt->nextArg * 2 + 1;
                        src = D_800A32EC;
                        src += ((s32 *)D_800A32EC)[off];
                        tbl = (s32 *)D_800A32EC;
                        rt->count = tbl[len];
                        for (i = 0; i < ((s32 *)D_800A32EC)[len]; i++) {
                            rt->path[i] = *src++;
                        }
                        d = rt->path[0];
                        rt->nextPlan = -1;
                        rt->wait = 0;
                        rt->dir = 1;
                        rt->endMode = 1;
                        obj->routeIndex = 1;
                        obj->goalNode = d;
                        break;
                    case 8:
                        obj->kind = 0x12;
                        sub[0] = 0;
                        sub[9] = 0;
                        sub[10] = 0;
                        gCurTask->func = func_800666C4;
                        break;
                    }
                }
            }
            obj->fromNode = obj->toNode;
            obj->toNode = func_80043770(obj->toNode, obj->goalNode);
            obj->pathTimer = randRange(20) + 40;
        }
    }
    if (obj->stunTimer == 0 && (s16)func_8004BF0C(&obj->pos) != 0) {
        if ((s16)randRange(2) != 0) {
            tmp = 0x2A;
        } else {
            tmp = 0x2B;
        }
        setAnim(&obj->anim, tmp, 0, 0x52, 8);
        gCurTask->saved = gCurTask->func;
        gCurTask->func = func_8004BFB8;
        return;
    }
    if (obj->noticeTimer == 0) {
        tmp = func_80056B8C(&obj->pos, obj->hearRange);
        if (tmp != -1 && D_801F7D50.task != NULL) {
            void *player = D_801F7D50.task->vals;

            obj->noticeTimer = randRange(3) + 5;
            obj->pathTimer = randRange(20) + 40;
            if ((s16)func_80042DD0(obj, player, 0) != 0) {
                func_800492F8(&obj->pos);
                obj->seesPlayer = -1;
                tmp = -1;
                gCurTask->func = func_8004566C;
            } else {
                rt->wait = 20;
                u = randRange(10) + 20;
                obj->noticeTimer = rt->wait + u;
                obj->targetRot.vy = angleXZ(&path->pos[tmp], &obj->pos);
            }
        }
    } else {
        obj->noticeTimer--;
    }
    func_800493D0(obj);
    func_80031200(obj);
    func_8003146C(obj);
    obj->pos.vy = func_80023E80(obj, (s32 *)&tmp, (s32 *)&tmp);
    func_80031320(obj);
    func_80049064(obj, -1);
    func_80049744(obj);
}

void func_80046D2C(void) {
    Actor *obj = (Actor *)gCurTask->vals;
    PatrolPlan *path = &obj->plan.patrol;
    s16 off = (u16)path->route * 2;
    s16 len = (u16)path->route * 2 + 1;
    u8 *src = D_800A32EC;
    s32 *tbl = (s32 *)src;
    s16 i;
    s16 next;

    src += tbl[off];
    path->count = tbl[len];
    for (i = 0; i < ((s32 *)D_800A32EC)[len]; i++) {
        path->path[i] = *src++;
    }
    if (path->wait == -1) {
        path->wait = 0;
    } else {
        path->wait *= 30;
    }
    if (path->dir == 1) {
        next = path->cur + 1;
    } else {
        next = path->cur - 1;
    }
    if (next < 0) {
        next = path->count - 1;
    }
    if (next >= path->count) {
        next = 0;
    }
    obj->fromNode = path->path[path->cur];
    obj->goalNode = path->path[next];
    obj->routeIndex = next;
    obj->toNode = func_80043770(obj->fromNode, obj->goalNode);
    obj->lookTimer = randRange(20) + 20;
    obj->seesPlayer = 0;
    gCurTask->func = func_8004667C;
}

void func_80046ED4(void) {
    Actor *obj = (Actor *)gCurTask->vals;
    SVECTOR *pts = ((NoiseList *)D_801F7D70->vals)->pos;
    LookoutPlan *th;
    SVECTOR *target;
    struct Task *t;
    s16 tmp;

    func_8003E384(obj);
    func_8002A270(&obj->pos, 4);
    func_80031200(obj);
    func_8003146C(obj);
    obj->pos.vy = func_80023E80(obj, &tmp, &tmp);
    func_80031320(obj);
    th = &obj->plan.lookout;
    if ((s16)func_800493D0(obj) != 0) {
        obj->headYaw = 0;
        obj->lookTimer = 5;
        obj->headTarget = 0;
        obj->headTimer = 100;
        th->state = 1;
        obj->anim.headTurn = obj->headYaw;
        gCurTask->func = func_80046ED4;
        t = gCurTask;
        gCurTask->saved = t->func;
        gCurTask->func = func_80044E9C;
        return;
    }
    advanceAnim(&obj->anim);
    if (obj->stunTimer == 0 && (s16)func_8004BF0C(&obj->pos) != 0) {
        if ((s16)randRange(2) != 0) {
            tmp = 0x2A;
        } else {
            tmp = 0x2B;
        }
        setAnim(&obj->anim, tmp, 0, 0x52, 8);
        gCurTask->saved = gCurTask->func;
        gCurTask->func = func_8004BFB8;
        return;
    }
    switch (th->state) {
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
            if (tmp != -1 && D_801F7D50.task != NULL) {
                target = (SVECTOR *)D_801F7D50.task->vals;
                if ((s16)func_80042DD0(obj, target, 0) != 0) {
                    th->angle = angleXZ(target, &obj->pos);
                    obj->noticeTimer = 30;
                } else {
                    th->angle = angleXZ(&pts[tmp], &obj->pos);
                    obj->noticeTimer = 60;
                }
                th->state = 2;
                obj->headYaw = 0;
                obj->headTarget = 0;
                obj->headTimer = 32;
                obj->anim.headTurn = obj->headYaw;
            } else if (obj->rot.vy != th->heading) {
                th->state = 1;
            }
        }
        break;
    case 1:
        obj->rot.vy = stepAngleTowards(obj->rot.vy, th->heading, 0x40);
        if (obj->rot.vy == th->heading) {
            th->state = 0;
        }
        break;
    case 2:
        obj->rot.vy = stepAngleTowards(obj->rot.vy, th->angle, 0x80);
        if (obj->rot.vy == th->angle) {
            th->state = 0;
        }
        break;
    }
    if (obj->noticeTimer != 0) {
        obj->noticeTimer--;
    } else {
        obj->noticeTimer = randRange(4);
    }
    func_80049064(obj, -1);
    func_80049744(obj);
}

void func_80047258(void) {
    Actor *obj = (Actor *)gCurTask->vals;
    SVECTOR unused[2];

    obj->plan.lookout.state = 0;
    obj->plan.args[0] <<= 9;
    if (obj->plan.args[1] >= 0) {
        obj->plan.args[1] += 0x10;
    } else {
        obj->plan.args[1] = 0;
    }
    obj->toNode = func_80043770(obj->fromNode, obj->goalNode);
    obj->lookTimer = randRange(0x14) + 0x14;
    obj->seesPlayer = 0;
    setAnim(&obj->anim, D_8007C550[obj->weapon], 0, 0x52, 0);
    gCurTask->func = func_80046ED4;
}

void func_80047314(void) {
    Actor *obj = (Actor *)gCurTask->vals;
    SVECTOR unused[2];

    obj->rot.vy = obj->startYaw = obj->plan.args[1] << 9;
    obj->goalNode = randomPathNode(-1);
    obj->toNode = func_80043770(obj->fromNode, obj->goalNode);
    obj->pathPos = 0;
    obj->stuckTime = func_80043D68(obj->fromNode, obj->toNode, obj->pathSpeed);
    obj->offsetX = 0;
    obj->offsetZ = 0;
    obj->localVel.vx = 0;
    obj->localVel.vy = 0;
    obj->localVel.vz = 0;
    obj->prevPos.vx = obj->pos.vx;
    obj->prevPos.vy = obj->pos.vy;
    obj->prevPos.vz = obj->pos.vz;
    obj->lookTimer = randRange(0x14) + 0x14;
    obj->seesPlayer = 0;
    removeCurrentTask();
}

s32 func_800473CC(SVECTOR *out, Actor *obj, SVECTOR *target) {
    s32 dist;
    s32 t;

    out->vx = lerp12(obj->pos.vx, target->vx, obj->pathPos);
    out->vy = lerp12(obj->pos.vy, target->vy, obj->pathPos);
    out->vz = lerp12(obj->pos.vz, target->vz, obj->pathPos);
    dist = distance3D(out, &obj->pos);
    t = dist * 2;
    out->vx += lerp12(obj->offsetX, 0, t);
    out->vz += lerp12(obj->offsetZ, 0, t);
    return dist;
}

void func_800474AC(void) {
    Actor *obj = (Actor *)gCurTask->vals;
    Actor *lead;
    CaptivePlan *sub;
    CaptivePlan *lsub;
    SVECTOR pos;
    VECTOR unused;
    SVECTOR unused2;
    s32 params[6];
    s16 tmp;
    s16 a;
    s16 mask;
    s16 color;

    sub = &obj->plan.captive;
    func_8003E384(obj);
    if (obj->plan.captive.partner != NULL) {
        lead = (Actor *)obj->plan.captive.partner->vals;
        lsub = &lead->plan.captive;
        lsub->stop = 0;
        switch (sub->state) {
        case 0:
            func_8002A270(&obj->pos, 3);
            if (distance3D(&obj->pos, &lead->pos) < 0x180) {
                obj->pathPos = 0x200;
            } else {
                obj->pathPos = 0x400;
            }
            func_800473CC(&pos, obj, &lead->pos);
            a = angleXZ(&pos, &obj->pos) & 0xFFF;
            obj->targetRot.vy = a;
            obj->rot.vy = stepAngleTowards(obj->rot.vy, a, 0x80) & 0xFFF;
            if (obj->pathTimer != 0) {
                obj->pathTimer--;
            }
            if (distance3D(&obj->pos, &lead->pos) > 0x600) {
                lsub->stop = -1;
            }
            if (obj->rot.vy == obj->targetRot.vy) {
                obj->localVel.vx = func_800395C0(obj->pos.vx, pos.vx);
                obj->localVel.vz = func_800395C0(obj->pos.vz, pos.vz);
                obj->localVel.vy = 0;
                obj->pos.vx += obj->localVel.vx;
                obj->pos.vz += obj->localVel.vz;
                obj->anim.speed = distance3D(&obj->prevPos, &obj->pos) * 4;
                obj->prevPos.vx = obj->pos.vx;
                obj->prevPos.vy = obj->pos.vy;
                obj->prevPos.vz = obj->pos.vz;
                advanceAnim(&obj->anim);
            }
            if (lead->routeIndex == lsub->count - 1) {
                getPathNodePos(lead->goalNode, &pos);
                if (distanceXZ(&obj->pos, &pos) < 0x400) {
                    sub->state = 1;
                    setAnim(&obj->anim, 0xF, 0, 0xA4, 4);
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
            if (sub->event > 0x100) {
                mask = 8;
                color = 3;
            } else if (sub->event > 0x80) {
                mask = 4;
                color = 6;
            } else {
                mask = 2;
                color = 4;
            }
            if (mask & sub->event) {
                func_8002A270(&obj->pos, color);
            } else {
                color = -1;
            }
            lsub->color = color;
            if (--sub->event < 0) {
                sub->event = 0x1E;
                sub->state++;
                obj->anim.speed = 0xA4;
            }
            break;
        case 3:
            if (lsub->killed != 0) {
                sub->state++;
                break;
            }
            func_80031200(obj);
            func_8003146C(obj);
            obj->pos.vy = func_80023E80(obj, (s32 *)&tmp, (s32 *)&tmp);
            func_80031320(obj);
            gCurTask->saved = gCurTask->func;
            gCurTask->func = func_80045164;
            return;
        case 4:
            func_8002A270(&obj->pos, 3);
            if (--sub->event < 0) {
                sub->route = 0;
                sub->look = 0;
                sub->event = 0;
                obj->pathPos = 0x1000;
                obj->kind = 7;
                setAnim(&obj->anim, D_8007C560[obj->weapon], 0, 0xA4, 3);
                gCurTask->func = func_80046030;
            }
            break;
        case 5:
            sub->state = 0;
            break;
        case 6:
            setAnim(&obj->anim, 0xF, 0, 0xA4, 8);
            sub->state = 1;
            break;
        case 7:
            setAnim(&obj->anim, 0xF, 0, 0xA4, 8);
            sub->state = 1;
            break;
        case 8:
            setAnim(&obj->anim, 0xF, 0, 0xA4, 8);
            sub->state = 1;
            break;
        case 9:
            setAnim(&obj->anim, 0xF, 0, 0xA4, 8);
            sub->state = 4;
            break;
        }
    }
    func_80031200(obj);
    func_8003146C(obj);
    obj->pos.vy = func_80023E80(obj, (s32 *)&tmp, (s32 *)&tmp);
    func_80031320(obj);
    if (obj->stunTimer == 0 && (s16)func_8004BF0C(&obj->pos) != 0) {
        if ((s16)randRange(2) != 0) {
            tmp = 0x2A;
        } else {
            tmp = 0x2B;
        }
        setAnim(&obj->anim, tmp, 0, 0x52, 8);
        sub->state += 5;
        if (sub->partner != NULL) {
            lead = (Actor *)sub->partner->vals;
            lead->plan.captive.stop = -1;
        }
        gCurTask->saved = gCurTask->func;
        gCurTask->func = func_8004BFB8;
        return;
    }
    if (sub->partner == NULL) {
        sub->route = 0;
        sub->look = 0;
        sub->event = 0;
        obj->pathPos = 0x1000;
        obj->kind = 7;
        setAnim(&obj->anim, D_8007C560[obj->weapon], 0, 0xA4, 3);
        gCurTask->func = func_80046030;
    }
    if (obj->box.damage != 0) {
        if (obj->box.damage < 0) {
            obj->stunTimer = 200;
            obj->box.damage = 0;
            if (sub->partner != NULL) {
                lead = (Actor *)sub->partner->vals;
                lead->box.damage = 0;
            }
            gCurTask->saved = gCurTask->func;
            gCurTask->func = func_8003B850;
            return;
        }
        obj->health -= obj->box.damage;
        if (obj->health <= 0) {
            if (D_800A7A20[obj->box.attacker].owner == D_800A336C) {
                params[0] = 0x36;
                params[1] = 0x3FFF;
                params[2] = 0;
                params[3] = 0x400;
                params[4] = 0;
                params[5] = 1;
                params[3] += D_801C1EF0.voicePitch;
                func_8004FB78(params);
            }
            D_800A61B0[2] = -1;
            gCurTask->func = func_80039858;
            return;
        }
        obj->box.damage = 0;
    }
}

void func_80047B68(void) {
    s16 ox;
    s16 oz;
    s16 n;
    s16 ofs;
    s16 cnt;
    Actor *obj = (Actor *)gCurTask->vals;
    s16 dx[8] = { 0, -364, -512, -364, 0, 364, 512, 364 };
    s16 dz[8] = { 512, 364, 0, -364, -512, -364, 0, 364 };
    CaptivePlan *sub = &obj->plan.captive;
    struct Task *task;
    Actor *child;
    CaptivePlan *csub;
    CharacterLook *tex;
    u8 *path;
    s32 *src;
    s32 *dst;
    s16 dir;
    s16 i;

    task = createTask(func_8003A8A4, 1, sizeof(Actor));
    if (task == NULL) {
        removeCurrentTask();
        return;
    }
    child = (Actor *)task->vals;
    csub = &child->plan.captive;

    if (sub->route == -1) {
        sub->state = 1;
        setAnim(&obj->anim, 0xF, 0, 0xA4, 4);
    } else {
        sub->state = 0;
        n = sub->route;
        ofs = n << 1;
        cnt = ofs + 1;
        path = D_800A32EC;
        path += ((s32 *)D_800A32EC)[ofs];
        sub->count = ((s32 *)D_800A32EC)[cnt];
        for (i = 0; i < ((s32 *)D_800A32EC)[cnt]; i++) {
            sub->path[i] = *path++;
        }
        obj->fromNode = sub->path[0];
        obj->goalNode = sub->path[1];
        obj->routeIndex = 1;
    }
    getPathNodePos(obj->fromNode, &obj->pos);
    sub->event *= 30;
    obj->pathPos = 0x400;
    obj->toNode = func_80043770(obj->fromNode, obj->goalNode);
    obj->lookTimer = randRange(10) + 10;
    obj->seesPlayer = 0;

    src = (s32 *)obj;
    dst = (s32 *)child;
    for (i = 0; (u16)i < sizeof(Actor) / 4; i++) {
        *dst++ = *src++;
    }
    sub->partner = task;
    sub->stop = 0;
    csub->killed = 0;
    csub->freed = 0;
    csub->stop = 0;
    csub->partner = gCurTask;
    if (sub->route == -1) {
        csub->state = 2;
        csub->color = 3;
        setAnim(&child->anim, 0x1F, 0, 0, 0);
    } else {
        csub->state = 0;
        setAnim(&child->anim, 0x20, 0, 0xA4, 0);
    }

    dir = obj->rot.vy >> 9;
    ox = dx[dir];
    oz = dz[dir];
    child->kind = 4;
    child->health = 1;
    child->pos.vx += ox;
    child->pos.vz += oz;
    child->box.x += ox;
    child->box.z += oz;
    child->slot = func_8003D890(child);
    child->drop = 0;
    child->weapon = 0;
    child->box.owner = child->slot;
    tex = &D_800A30B4[sub->look];
    child->anim.headTex = tex->headTex;
    child->anim.shirtTex = tex->shirtTex;
    child->anim.legsTex = tex->legsTex;
    child->anim.shoesTex = tex->shoesTex;
    child->anim.overlayTex = tex->overlayTex;
    child->anim.bodyType = tex->bodyType;
    csub->slot = func_8003A430(child);
    if (sub->betrays >= 0) {
        sub->betrays += 16;
        csub->event = sub->betrays;
    } else {
        sub->betrays = 0;
        csub->event = 0;
    }
    gCurTask->func = func_800474AC;
}

extern void func_8004916C(Actor *obj, s32 dist);

void func_80047F7C(void) {
    Actor *obj = (Actor *)gCurTask->vals;
    s32 step = 0;
    s32 dist;
    HuntPlan *t;
    PathNode *node;
    SVECTOR pos;
    SVECTOR unused[3];
    s16 tmp;
    s16 a;
    struct Task *task;

    func_8003E384(obj);
    func_8002A270(&obj->pos, 4);
    t = (HuntPlan *)&obj->plan.args[0];
    dist = func_80043B6C(&pos, obj);
    if (t->waiting == 0) {
        a = angleXZ(&pos, &obj->pos) & 0xFFF;
        obj->targetRot.vy = a;
        obj->rot.vy = stepAngleTowards(obj->rot.vy, a, 0x80) & 0xFFF;
        func_8004916C(obj, dist);
        step = func_80045EF4(obj, dist);
    } else {
        advanceAnim(&obj->anim);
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
            if ((task = D_801F7D50.task) != NULL) {
                obj->goalNode = func_80039458((Actor *)task->vals);
                if (obj->goalNode == obj->toNode) {
                    obj->goalNode = randomPathNode(obj->goalNode);
                }
            } else {
                obj->goalNode = randomPathNode(obj->toNode);
            }
            obj->fromNode = obj->toNode;
            obj->toNode = func_80043770(obj->toNode, obj->goalNode);
            obj->stuckTime = func_80043D68(obj->fromNode, obj->toNode, obj->pathSpeed);
        }
    }
    if ((s16)func_800493D0(obj) != 0 && t->waiting != 0) {
        t->waiting = 0;
        setAnim(&obj->anim, D_8007C560[obj->weapon], 0, 0x52, 8);
    }
    if (t->waiting == 0) {
        if (--t->timer <= 0) {
            t->timer = 0;
            t->unk2 = 0;
            t->waiting = 0;
            gCurTask->func = func_80046030;
        }
    } else {
        tmp = func_80056B8C(&obj->pos, obj->hearRange);
        if (tmp != -1) {
            t->waiting = 0;
            setAnim(&obj->anim, D_8007C560[obj->weapon], 0, 0x52, 8);
        }
    }
    func_80031200(obj);
    func_8003146C(obj);
    obj->pos.vy = func_80023E80(obj, &tmp, &tmp);
    func_80031320(obj);
    if (obj->stunTimer == 0 && (s16)func_8004BF0C(&obj->pos) != 0) {
        if ((s16)randRange(2) != 0) {
            tmp = 0x2A;
        } else {
            tmp = 0x2B;
        }
        setAnim(&obj->anim, tmp, 0, 0x52, 8);
        gCurTask->saved = gCurTask->func;
        gCurTask->func = func_8004BFB8;
        return;
    }
    func_80049064(obj, -1);
}

void func_800482FC(void) {
    Actor *obj = (Actor *)gCurTask->vals;

    obj->plan.args[1] = 0;
    obj->plan.args[0] *= 30;
    if (obj->plan.args[2] > 0) {
        setAnim(&obj->anim, D_8007C550[obj->weapon], 0, 0x52, 0);
    } else {
        obj->plan.args[2] = 0;
    }
    obj->goalNode = randomPathNode(obj->fromNode);
    obj->toNode = func_80043770(obj->fromNode, obj->goalNode);
    obj->lookTimer = randRange(0x14) + 0x14;
    obj->seesPlayer = 0;
    gCurTask->func = func_80047F7C;
}

void func_800483C8(void) {
    Actor *obj = (Actor *)gCurTask->vals;
    SVECTOR *pts = ((NoiseList *)D_801F7D70->vals)->pos;
    PathNode *node;
    SVECTOR *target;
    SVECTOR *p;
    s32 dist;
    SVECTOR pos;
    SVECTOR unused[3];
    s32 step;
    s16 a;
    s16 x;
    s16 z;
    s16 tmp;

    func_8003E384(obj);
    func_8002A270(&obj->pos, 4);
    dist = func_80043B6C(&pos, obj);
    a = angleXZ(&pos, &obj->pos) & 0xFFF;
    obj->targetRot.vy = a;
    obj->rot.vy = stepAngleTowards(obj->rot.vy, a, 0x80) & 0xFFF;
    func_8004916C(obj, dist);
    step = func_80045EF4(obj, dist);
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
            if (obj->toNode == obj->goalNode) {
                obj->pathTimer = randRange(20) + 40;
                if (obj->kind == 7) {
                    obj->goalNode = randomPathNode(obj->toNode);
                    obj->pathPos = 0;
                    gCurTask->func = func_80046030;
                }
            }
            obj->fromNode = obj->toNode;
            obj->toNode = func_80043770(obj->toNode, obj->goalNode);
        }
    }
    if (obj->noticeTimer != 0) {
        obj->noticeTimer--;
    } else {
        tmp = func_80056B8C(&obj->pos, obj->hearRange);
        if (tmp != -1) {
            p = &pts[tmp];
            x = (p->vx >> 9) + D_800A79F0.x;
            z = (p->vz >> 9) + D_800A79F0.z;
            obj->goalNode = D_800A31B4[z * 64 + x];
            obj->pathPos = 0;
            obj->fromNode = obj->toNode;
            obj->toNode = func_80043770(obj->toNode, obj->goalNode);
        }
        obj->noticeTimer = randRange(10) + 10;
    }
    obj->lookTimer--;
    if (D_801F7D50.task == NULL) {
        obj->lookTimer = 1;
    }
    if (obj->lookTimer < 0) {
        target = (SVECTOR *)D_801F7D50.task->vals;
        obj->lookTimer = randRange(10) + 10;
        tmp = angleXZ(target, &obj->pos);
        tmp = (s16)((tmp - (obj->rot.vy + obj->headYaw)) << 4) >> 4;
        if (ABS(tmp) < obj->sightAngle && (s16)func_80042DD0(obj, target, 0) != 0) {
            obj->seesPlayer = -1;
            gCurTask->func = func_8004566C;
        }
    }
    func_80031200(obj);
    func_8003146C(obj);
    obj->pos.vy = func_80023E80(obj, &tmp, &tmp);
    func_80031320(obj);
    if (obj->stunTimer == 0 && (s16)func_8004BF0C(&obj->pos) != 0) {
        if ((s16)randRange(2) != 0) {
            tmp = 0x2A;
        } else {
            tmp = 0x2B;
        }
        setAnim(&obj->anim, tmp, 0, 0x52, 8);
        gCurTask->saved = gCurTask->func;
        gCurTask->func = func_8004BFB8;
        return;
    }
    func_80049064(obj, -1);
}

void func_800487B4(void) {
    Actor *obj = (Actor *)gCurTask->vals;
    SVECTOR *pts = ((NoiseList *)D_801F7D70->vals)->pos;
    SentryPlan *sub;
    s16 tmp;

    func_8003E384(obj);
    func_8002A270(&obj->pos, 4);
    func_80031200(obj);
    func_8003146C(obj);
    obj->pos.vy = func_80023E80(obj, &tmp, &tmp);
    func_80031320(obj);
    sub = &obj->plan.sentry;
    if (obj->stunTimer == 0 && (s16)func_8004BF0C(&obj->pos) != 0) {
        if ((s16)randRange(2) != 0) {
            tmp = 0x2A;
        } else {
            tmp = 0x2B;
        }
        setAnim(&obj->anim, tmp, 0, 0x52, 8);
        gCurTask->saved = gCurTask->func;
        gCurTask->func = func_8004BFB8;
        return;
    }
    if ((s16)func_800493D0(obj) != 0) {
        obj->headYaw = 0;
        obj->lookTimer = 5;
        obj->headTarget = 0;
        obj->headTimer = 100;
        obj->anim.headTurn = obj->headYaw;
        sub->state = 1;
        gCurTask->func = func_800487B4;
        gCurTask->saved = gCurTask->func;
        gCurTask->func = func_80044E9C;
        return;
    }
    switch (sub->state) {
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
                obj->noticeTimer = 100;
                sub->angle = angleXZ(&pts[tmp], &obj->pos);
                sub->state = 2;
                obj->headYaw = 0;
                obj->headTarget = 0;
                obj->headTimer = 32;
                obj->anim.headTurn = obj->headYaw;
            } else if (obj->rot.vy != sub->heading) {
                sub->state = 1;
            }
        }
        break;
    case 1:
        obj->rot.vy = stepAngleTowards(obj->rot.vy, sub->heading, 0x40);
        if (obj->rot.vy == sub->heading) {
            sub->state = 0;
        }
        break;
    case 2:
        obj->rot.vy = stepAngleTowards(obj->rot.vy, sub->angle, 0x80);
        if (obj->rot.vy == sub->angle) {
            sub->state = 0;
        }
        break;
    }
    if (obj->noticeTimer != 0) {
        obj->noticeTimer--;
    } else {
        obj->noticeTimer = randRange(4);
    }
    if (sub->timer != 0) {
        sub->timer--;
    } else {
        obj->kind = 7;
        for (tmp = 0; tmp < 16; tmp++) {
            obj->plan.bytes[tmp] = 0;
        }
        obj->headYaw = 0;
        obj->anim.headTurn = 0;
        gCurTask->func = func_80046030;
    }
    func_80049064(obj, -1);
    func_80049744(obj);
}

void func_80048B50(void) {
    Actor *obj = (Actor *)gCurTask->vals;

    obj->plan.lookout.state = 0;
    obj->plan.sentry.heading = obj->rot.vy;
    obj->plan.args[0] *= 30;
    obj->toNode = func_80043770(obj->fromNode, obj->goalNode);
    obj->lookTimer = randRange(0x14) + 0x14;
    obj->seesPlayer = 0;
    gCurTask->func = func_800487B4;
}

s16 func_80048BD4(Actor *obj) {
    SVECTOR out;
    s32 params[6];
    SVECTOR unused;
    SVECTOR *target;
    s16 angle;

    if (obj->fireDelay != 0) {
        return 0;
    }
    if (D_801F7D50.task == NULL) {
        angle = 0;
    } else {
        target = (SVECTOR *)D_801F7D50.task->vals;
        D_800A34B4.vx = target->vx;
        D_800A34B4.vy = target->vy;
        D_800A34B4.vz = target->vz;
        func_80028E14(&D_800A34B4, &obj->pos, &out);
        angle = -out.vx;
    }
    obj->fired = -1;
    switch (obj->weapon) {
    case 1:
        params[0] = 6;
        params[1] = func_80050974(&obj->pos, 0x3FFF);
        params[2] = func_800508F0(&obj->pos) * 4;
        params[3] = 0x400;
        params[4] = 0;
        params[5] = 0;
        func_8004FB78(params);
        func_80056ADC(&obj->pos, 0x800);
        func_800369FC(obj, 1, 0, 0, angle);
        return -1;
    case 3:
        params[0] = 8;
        params[1] = func_80050974(&obj->pos, 0x3FFF);
        params[2] = func_800508F0(&obj->pos) * 4;
        params[3] = 0x400;
        params[4] = 0;
        params[5] = 0;
        func_8004FB78(params);
        func_80056ADC(&obj->pos, 0xA00);
        func_800369FC(obj, 1, 0, 0, angle);
        obj->fireDelay = 1;
        return -1;
    case 2:
        params[0] = 7;
        params[1] = func_80050974(&obj->pos, 0x3FFF);
        params[2] = func_800508F0(&obj->pos) * 4;
        params[3] = 0x400;
        params[4] = 0;
        params[5] = 0;
        func_8004FB78(params);
        func_80056ADC(&obj->pos, 0xA00);
        func_800369FC(obj, 1, 0x40, 0, angle);
        func_800369FC(obj, 1, 0x40, 0, angle);
        func_800369FC(obj, 1, 0x40, 0, angle);
        func_800369FC(obj, 1, 0x40, 0, angle);
        func_800369FC(obj, 1, 0x40, 0, angle);
        func_800369FC(obj, 1, 0x40, 0, angle);
        func_800369FC(obj, 1, 0x40, 0, angle);
        func_800369FC(obj, 1, 0x40, 0, angle);
        obj->fireDelay = 10;
        return -1;
    case 4:
        params[0] = 9;
        params[1] = func_80050974(&obj->pos, 0x3FFF);
        params[2] = func_800508F0(&obj->pos) * 4;
        params[3] = 0x400;
        params[4] = 0;
        params[5] = 0;
        func_8004FB78(params);
        func_80056ADC(&obj->pos, 0xC00);
        func_800369FC(obj, 2, 0, 0, angle);
        obj->fireDelay = 2;
        return -1;
    case 5:
        params[0] = 7;
        params[1] = func_80050974(&obj->pos, 0x3FFF);
        params[2] = func_800508F0(&obj->pos) * 4;
        params[3] = 0x400;
        params[4] = 0;
        params[5] = 0;
        func_8004FB78(params);
        func_80056ADC(&obj->pos, 0xC00);
        func_800369FC(obj, 3, 0, -1, angle);
        obj->fireDelay = 30;
        return -1;
    case 6:
        params[0] = 10;
        params[1] = func_80050974(&obj->pos, 0x3FFF);
        params[2] = func_800508F0(&obj->pos) * 4;
        params[3] = 0x400;
        params[4] = 0;
        params[5] = 0;
        func_8004FB78(params);
        func_80056ADC(&obj->pos, 0xE00);
        func_800369FC(obj, 3, 0, 0, angle);
        obj->fireDelay = 4;
        return -1;
    }
    return -1;
}

void func_80049064(Actor *obj, s16 flag) {
    s16 hit = obj->box.damage;
    void (*prev)(void);

    if (hit == 0) {
        return;
    }
    if (hit < 0) {
        obj->stunTimer = 200;
        if (flag != 0) {
            obj->box.damage = 0;
            prev = gCurTask->func;
            gCurTask->func = func_8003B850;
            gCurTask->saved = prev;
            return;
        }
    } else {
        obj->health -= hit;
        if (obj->health <= 0) {
            if (D_800A7A20[obj->box.attacker].owner == D_800A336C) {
                func_80049820(5000);
            } else {
                func_80049820(5);
            }
            D_800A61B0[2] = -1;
            gCurTask->func = func_80039858;
            return;
        }
        if (obj->stunTimer != 0) {
            obj->stunTimer = 0;
        }
    }
    obj->box.damage = 0;
}

void func_8004916C(Actor *obj, s32 dist) {
    s16 prev;

    if (obj->pathTimer != 0) {
        obj->pathTimer--;
    }
    if ((dist > 0x600 && obj->pathTimer == 0) || (obj->stuckTime > obj->stuckLimit && obj->pathTimer == 0)) {
        obj->pathTimer = randRange(0x14) + 0x32;
        obj->pathPos = 0;
        obj->stuckTime = 0;
        obj->stuckLimit = randRange(0x14) + 0x5A;
        prev = obj->fromNode;
        obj->fromNode = func_80039458(obj);
        obj->toNode = func_80043770(obj->fromNode, func_80043CC4(obj->fromNode));
        if (prev == obj->lastNode && obj->fromNode == prev) {
            if (++obj->stuckCount >= 2) {
                setAnim(&obj->anim, D_8007C550[obj->weapon], 0, 0x52, 8);
                obj->stuckCount = randRange(0x3C) + 0xF;
                obj->box.w = 100;
                gCurTask->saved = gCurTask->func;
                gCurTask->func = func_800495F8;
                return;
            }
        }
        obj->lastNode = prev;
    }
}

void func_800492F8(SVECTOR *pos) {
    s32 params[6];

    if (D_800A322C == 0 || --D_800A322C == 0) {
        params[0] = (s16)randRange(2) + 0x39;
        params[1] = func_80050974(pos, 0x3FFF);
        params[2] = func_800508F0(pos) * 4;
        params[3] = (s16)randRange(0x100) + 0x380;
        params[3] += D_801C1EF6;
        params[4] = 0;
        params[5] = 1;
        func_8004FB78(params);
        D_800A322C = randRange(4);
    }
}

s32 func_800493D0(Actor *obj) {
    SVECTOR *target;
    s32 angle;

    if (D_801F7D50.task != NULL) {
        target = (SVECTOR *)D_801F7D50.task->vals;
        if (--obj->lookTimer >= 0) {
            return 0;
        }
        obj->lookTimer = randRange(10) + 10;
        if (obj->hidden != 0 && obj->kind != 0x12) {
            return 0;
        }
        if (obj->kind == 0x12) {
            target = (SVECTOR *)D_801C08F8[obj->plan.lookout.target];
        }
        angle = (angleXZ(target, &obj->pos) - ((u16)obj->rot.vy + (u16)obj->headYaw)) << 20 >> 20;
        if (ABS(angle) < obj->sightAngle) {
            if (func_80042DD0(obj, target, 0) == 0) {
                return 0;
            }
            func_800492F8(&obj->pos);
            obj->seesPlayer = -1;
            gCurTask->func = func_8004566C;
            return -1;
        }
    }
    return 0;
}

s32 func_80049510(Actor *self) {
    ColliderList *list = D_801F7D28->list;
    SVECTOR *ref;
    Collider *obj;
    s16 i;

    if (D_801F7D50.task == NULL) {
        return 0;
    }
    ref = (SVECTOR *)D_801F7D50.task->vals;
    distanceXZ(ref, &self->pos);
    for (i = 0; i < list->count; i++) {
        obj = list->entries[i].obj;
        if (((u8 *)obj)[0x37] != self->slot && func_80043930(&self->pos, ref, (SVECTOR *)obj) < 0x400) {
            return -1;
        }
    }
    return 0;
}

void func_800495F8(void) {
    Actor *obj = (Actor *)gCurTask->vals;
    Anim *anim;
    s32 tmp;

    func_8003E384(obj);
    obj->pos.vy = func_80023E80(obj, &tmp, &tmp);
    func_80031200(obj);
    func_8003146C(obj);
    obj->pos.vy = func_80023E80(obj, &tmp, &tmp);
    func_8002A270(&obj->pos, obj->kind != 4 ? 4 : 0);
    anim = &obj->anim;
    advanceAnim(anim);
    func_80031320(obj);
    if (obj->stunTimer == 0 && (s16)func_8004BF0C(&obj->pos) != 0) {
        obj->stuckCount = 0;
        setAnim(anim, D_8007C560[obj->weapon], 0, 0x52, 8);
        obj->box.w = 200;
        gCurTask->func = gCurTask->saved;
    } else if (obj->box.damage != 0) {
        obj->stuckCount = 0;
        setAnim(&obj->anim, D_8007C560[obj->weapon], 0, 0x52, 8);
        obj->box.w = 200;
        gCurTask->func = gCurTask->saved;
    } else if (--obj->stuckCount == 0) {
        setAnim(&obj->anim, D_8007C560[obj->weapon], 0, 0x52, 8);
        obj->box.w = 200;
        gCurTask->func = gCurTask->saved;
    }
}

void func_80049744(Actor *obj) {
    if (D_800A3274 >= 600) {
        obj->kind = 2;
        obj->plan.args[0] = 0x7D00;
        obj->plan.args[1] = 0;
        obj->plan.args[2] = 0;
        if ((u16)obj->anim.id != (u16)D_8007C560[obj->weapon]) {
            setAnim(&obj->anim, D_8007C560[obj->weapon], 0, 0x52, 8);
        }
        obj->goalNode = randomPathNode(obj->fromNode);
        obj->toNode = func_80043770(obj->fromNode, obj->goalNode);
        obj->lookTimer = randRange(0x14) + 0x14;
        obj->seesPlayer = 0;
        obj->headYaw = 0;
        obj->anim.headTurn = 0;
        gCurTask->func = func_80047F7C;
    }
}

void func_80049820(u32 arg0) {
    D_801D2068.pendingScore += arg0;
}
