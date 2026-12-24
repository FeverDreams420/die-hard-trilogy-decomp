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
s16 func_80048BD4(Unk80045164 *obj);
void func_800492F8(SVECTOR *pos);
s32 func_800493D0();
void func_80049744(Obj80047314 *obj);
void removeCurrentTask(void);
extern int lerp12(s32 a, s32 b, s32 t);
s16 advanceAnim(Anim *anim);
int abs(int);
extern s16 func_80043D68(s16 from, s16 to, s16 arg2);
extern void func_8003E384(Unk80045164 *obj);
extern void func_80049820(u32);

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

s32 func_80043930(Unk80043930 *a, Unk80043930 *b, Unk80043930 *c) {
    s32 ax = a->x;
    s32 az = a->z;
    s32 cross = (az - c->z) * (b->x - ax) - (ax - c->x) * (b->z - az);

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
        if (id != exclude && D_800A3084[id].unk16 == 2) {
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

s32 func_80043B6C(Vec3s *out, Obj80047314 *obj) {
    SVECTOR b;
    SVECTOR a;
    s32 dist;

    getPathNodePos(obj->unkD6, &a);
    getPathNodePos(obj->unkD8, &b);
    out->x = lerp12(a.vx, b.vx, obj->unkD4);
    out->y = lerp12(a.vy, b.vy, obj->unkD4);
    out->z = lerp12(a.vz, b.vz, obj->unkD4);
    dist = distanceXZ(out, (Vec3s *)obj);
    out->x += lerp12(obj->unkDE, 0, dist * 2);
    out->z += lerp12(obj->unkE0, 0, dist * 2);
    return dist;
}

s16 randomPathNode(s16 exclude) {
    s16 idx;

    do {
        do {
            idx = randRange(D_800A31DC);
        } while (idx == exclude);
    } while (D_800A3084[idx].unk16 == 3);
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
    if (next != -1 && nodes[next].unk16 != 3) {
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
    Obj80047314 *obj = (Obj80047314 *)gCurTask->vals;
    Vec3s *target;
    u16 *info;
    s32 params[6];
    s16 tmp;
    s32 ang;
    s32 d;

    func_8003E384((Unk80045164 *)obj);
    func_8002A270((Vec3s *)obj, 4);
    if (obj->unk158 == 0) {
        advanceAnim((Anim *)obj->unk64);
    }
    func_8003146C((Unk8003146C *)obj);
    obj->unk2 = func_80023E80(obj, (s32 *)&tmp, (s32 *)&tmp);
    func_80031320((Unk80045164 *)obj);
    if (obj->unk158 == 0 && (s16)func_8004BF0C((Vec3s *)obj) != 0) {
        if ((s16)randRange(2) != 0) {
            tmp = 0x2A;
        } else {
            tmp = 0x2B;
        }
        setAnim(obj->unk64, tmp, 0, 0x52, 8);
        gCurTask->func = func_8004BFB8;
        obj->unk15E = 0;
        return;
    }
    info = (u16 *)D_800A353C[(u16)obj->unk66].p;
    func_80049064((Unk80045164 *)obj, 0);
    if (obj->unk158 != 0) {
        obj->unk158--;
        return;
    }
    if (D_801F7D50.unk0 == NULL) {
        if (obj->unk28 == 8 || obj->unk28 == 0x12) {
            setAnim(obj->unk64, D_8007C550[obj->unkF4], 0, 0x52, 8);
        } else {
            setAnim(obj->unk64, D_8007C560[obj->unkF4], 0, 0x52, 8);
        }
        if (obj->unk54 != NULL) {
            obj->unk54->unkE = 0;
        }
        obj->unk15E = 0;
        gCurTask->func = gCurTask->saved;
        return;
    }
    target = (Vec3s *)D_801F7D50.unk0->vals;
    if (obj->unk28 == 0x12) {
        target = (Vec3s *)D_801C08F8[obj->unk128];
        if (target == NULL) {
            setAnim(obj->unk64, D_8007C550[obj->unkF4], 0, 0x52, 8);
            gCurTask->func = gCurTask->saved;
            return;
        }
    }
    if (obj->fireDelay != 0) {
        obj->fireDelay--;
    }
    ang = angleXZ(target, (Vec3s *)obj);
    if (info[10] < obj->unk70) {
        d = abs(((s16)(ang - (obj->yaw + obj->unk104)) << 20) >> 20);
        if (d >= obj->unk10A || (s16)func_80042DD0(obj, target, -1) == 0) {
            if (obj->unk28 == 8 || obj->unk28 == 0x12) {
                setAnim(obj->unk64, D_8007C550[obj->unkF4], 0, 0x52, 8);
            } else {
                setAnim(obj->unk64, D_8007C560[obj->unkF4], 0, 0x52, 8);
            }
            if (obj->unk54 != NULL) {
                obj->unk54->unkE = 0;
            }
            obj->unk15E = 0;
            gCurTask->func = gCurTask->saved;
            return;
        }
        if (obj->unk15C == 0) {
            if (obj->unk28 == 8 || obj->unk28 == 0x12) {
                setAnim(obj->unk64, D_8007C550[obj->unkF4], 0, 0x52, 8);
            } else {
                setAnim(obj->unk64, D_8007C560[obj->unkF4], 0, 0x52, 8);
            }
            if (obj->unk54 != NULL) {
                obj->unk54->unkE = 0;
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
            params[1] = func_80050974((SVECTOR *)obj, 0x3FFF);
            params[2] = func_800508F0((SVECTOR *)obj) * 4;
            params[3] = (s16)randRange(0x100) + 0x380;
            params[4] = 0;
            params[5] = 1;
            params[3] += D_801C1EF0.unk6;
            func_8004FB78(params);
            D_800A304C = (s16)randRange(0x18);
        }
        switch (obj->unkF4) {
        case 1:
            gCurTask->func = func_80044470;
            break;
        case 3:
            obj->fireDelay = 0;
            obj->unkEC = 2;
            gCurTask->func = func_8004475C;
            break;
        case 4:
            obj->fireDelay = 0;
            obj->unkEC = 5;
            gCurTask->func = func_8004475C;
            break;
        case 6:
            obj->fireDelay = 0;
            obj->unkEC = 9;
            gCurTask->func = func_8004475C;
            break;
        case 2:
        case 5:
            gCurTask->func = func_80044B74;
            break;
        }
    }
    if ((s16)func_80042DD0(obj, target, -1) != 0) {
        obj->yaw = stepAngleTowards(obj->yaw, (s16)ang, 0xA0);
        if (obj->unk54 != NULL) {
            obj->unk58 = stepTowards(obj->unk58, 0xC0, 0x80);
            obj->unk54->unkE = -1;
        }
        return;
    }
    if (obj->unk54 != NULL) {
        obj->unk54->unkE = 0;
    }
    if (obj->unk28 == 8 || obj->unk28 == 0x12) {
        setAnim(obj->unk64, D_8007C550[obj->unkF4], 0, 0x52, 8);
    } else {
        setAnim(obj->unk64, D_8007C560[obj->unkF4], 0, 0x52, 3);
    }
    obj->unk15E = 0;
    gCurTask->func = gCurTask->saved;
}

extern s32 func_8004BF0C(Vec3s *pos);

void func_80044470(void) {
    Unk80045164 *obj = (Unk80045164 *)gCurTask->vals;
    void *target;
    s16 tmp;

    func_8003E384(obj);
    func_8002A270(&obj->pos, 4);
    if (obj->unk158 == 0) {
        advanceAnim(&obj->anim);
    }
    func_8003146C((Unk8003146C *)obj);
    obj->pos.y = func_80023E80(obj, &tmp, &tmp);
    func_80031320(obj);
    if (D_801F7D50.unk0 == NULL) {
        if (obj->unk28 == 8 || obj->unk28 == 0x12) {
            setAnim(&obj->anim, D_8007C550[obj->unkF4], 0, 0x52, 8);
        } else {
            setAnim(&obj->anim, D_8007C560[obj->unkF4], 0, 0x52, 8);
        }
        if (obj->unk54 != NULL) {
            obj->unk54->unkE = 0;
        }
        obj->unk15E = 0;
        gCurTask->func = gCurTask->saved;
        return;
    }
    target = D_801F7D50.unk0->vals;
    if (obj->unk158 == 0 && (s16)func_8004BF0C(&obj->pos) != 0) {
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
    if (obj->unk158 != 0) {
        obj->unk158--;
        return;
    }
    obj->fireDelay = 0;
    obj->unkEE = func_80048BD4(obj);
    if (obj->unk28 == 0x12) {
        target = (void *)D_801C08F8[obj->unk128];
        if (target == NULL) {
            setAnim(&obj->anim, D_8007C550[obj->unkF4], 0, 0x52, 8);
            gCurTask->func = gCurTask->saved;
            return;
        }
    }
    if (func_80042DD0(obj, target, -1) != 0) {
        setAnim(&obj->anim, D_8007C580[obj->unkF4], 0, 0x28, 3);
        if (obj->unk54 != NULL) {
            obj->unk54->unkE = -1;
        }
        gCurTask->func = func_80043EA8;
        return;
    }
    if (obj->unk28 == 8 || obj->unk28 == 0x12) {
        setAnim(&obj->anim, D_8007C550[obj->unkF4], 0, 0x52, 8);
    } else {
        setAnim(&obj->anim, D_8007C560[obj->unkF4], 0, 0x52, 8);
    }
    if (obj->unk54 != NULL) {
        obj->unk54->unkE = 0;
    }
    obj->unk15E = 0;
    gCurTask->func = gCurTask->saved;
}

void func_8004475C(void) {
    Unk80045164 *obj = (Unk80045164 *)gCurTask->vals;
    Vec3s *target;
    u16 *anim;
    s16 speed;
    s16 tmp;
    s16 id;

    func_8003E384(obj);
    func_8002A270(&obj->pos, 4);
    if (obj->unk158 == 0) {
        advanceAnim(&obj->anim);
    }
    func_8003146C((Unk8003146C *)obj);
    obj->pos.y = func_80023E80(obj, &tmp, &tmp);
    func_80031320(obj);
    if (D_801F7D50.unk0 == NULL) {
        if (obj->unk28 == 8 || obj->unk28 == 0x12) {
            setAnim(&obj->anim, D_8007C550[obj->unkF4], 0, 0x52, 8);
        } else {
            setAnim(&obj->anim, D_8007C560[obj->unkF4], 0, 0x52, 8);
        }
        if (obj->unk54 != NULL) {
            obj->unk54->unkE = 0;
        }
        obj->unk15E = 0;
        gCurTask->func = gCurTask->saved;
        return;
    }
    target = (Vec3s *)D_801F7D50.unk0->vals;
    if (obj->unk158 == 0 && (s16)func_8004BF0C(&obj->pos) != 0) {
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
    if (obj->unk158 != 0) {
        obj->unk158--;
        return;
    }
    obj->unkEE = func_80048BD4(obj);
    if (obj->unkEE != 0) {
        if (obj->unk28 == 0x12) {
            target = (Vec3s *)D_801C08F8[obj->unk128];
            if (target == NULL) {
                setAnim(&obj->anim, D_8007C550[obj->unkF4], 0, 0x52, 8);
                gCurTask->func = gCurTask->saved;
                return;
            }
        }
        obj->model.rot.vy = stepAngleTowards(obj->model.rot.vy, (s16)angleXZ(target, &obj->pos), 0xA0);
        if (obj->unkEC != 0) {
            setAnim(&obj->anim, D_8007C580[obj->unkF4], anim[10] - 600, 0x28, 0);
            if (obj->unk54 != NULL) {
                obj->unk54->unkE = -1;
            }
            obj->unkEC--;
            return;
        }
        if (obj->unkF4 == 4) {
            speed = 0x3C;
        } else if (obj->unkF4 == 3) {
            speed = 0x50;
        } else {
            speed = 0x50;
        }
        if ((s16)func_80042DD0(obj, target, -1) != 0) {
            setAnim(&obj->anim, D_8007C580[obj->unkF4], 0, speed, 4);
            if (obj->unk54 != NULL) {
                obj->unk54->unkE = -1;
            }
            gCurTask->func = func_80043EA8;
            return;
        }
        if (obj->unk28 == 8 || obj->unk28 == 0x12) {
            setAnim(&obj->anim, D_8007C550[obj->unkF4], 0, 0x52, 8);
        } else {
            setAnim(&obj->anim, D_8007C560[obj->unkF4], 0, 0x52, 8);
        }
        if (obj->unk54 != NULL) {
            obj->unk54->unkE = 0;
        }
        gCurTask->func = gCurTask->saved;
        return;
    }
    if (obj->fireDelay != 0) {
        obj->fireDelay--;
    }
    if (obj->unk54 != NULL) {
        obj->unk54->unkE = -1;
    }
}

void func_80044B74(void) {
    Unk80045164 *obj = (Unk80045164 *)gCurTask->vals;
    void *target;
    s16 tmp;

    func_8003E384(obj);
    func_8002A270(&obj->pos, 4);
    if (obj->unk158 == 0) {
        advanceAnim(&obj->anim);
    }
    func_8003146C((Unk8003146C *)obj);
    obj->pos.y = func_80023E80(obj, &tmp, &tmp);
    func_80031320(obj);
    if (D_801F7D50.unk0 == NULL) {
        if (obj->unk28 == 8 || obj->unk28 == 0x12) {
            setAnim(&obj->anim, D_8007C550[obj->unkF4], 0, 0x52, 8);
        } else {
            setAnim(&obj->anim, D_8007C560[obj->unkF4], 0, 0x52, 8);
        }
        if (obj->unk54 != NULL) {
            obj->unk54->unkE = 0;
        }
        obj->unk15E = 0;
        gCurTask->func = gCurTask->saved;
        return;
    }
    target = D_801F7D50.unk0->vals;
    if (obj->unk158 == 0 && (s16)func_8004BF0C(&obj->pos) != 0) {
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
    if (obj->unk158 != 0) {
        obj->unk158--;
        return;
    }
    obj->fireDelay = 0;
    obj->unkEE = func_80048BD4(obj);
    if (obj->unk28 == 0x12) {
        target = (void *)D_801C08F8[obj->unk128];
        if (target == NULL) {
            setAnim(&obj->anim, D_8007C550[obj->unkF4], 0, 0x52, 8);
            gCurTask->func = gCurTask->saved;
            return;
        }
    }
    if (func_80042DD0(obj, target, -1) != 0) {
        setAnim(&obj->anim, D_8007C580[obj->unkF4], 0, 0xA0, 3);
        if (obj->unk54 != NULL) {
            obj->unk54->unkE = -1;
        }
        gCurTask->func = func_80043EA8;
        return;
    }
    if (obj->unk28 == 8 || obj->unk28 == 0x12) {
        setAnim(&obj->anim, D_8007C550[obj->unkF4], 0, 0x52, 8);
    } else {
        setAnim(&obj->anim, D_8007C560[obj->unkF4], 0, 0x52, 8);
    }
    if (obj->unk54 != NULL) {
        obj->unk54->unkE = 0;
    }
    gCurTask->func = gCurTask->saved;
}

void func_80044E9C(void) {
    Unk80045164 *obj = (Unk80045164 *)gCurTask->vals;
    Vec3s *target;
    Unk8003BA6C_Task *task;
    Unk80045164_54 *sub;
    s32 unused;
    s16 tmp;
    s16 anim;
    s16 speed;

    func_8003E384(obj);
    func_8002A270(&obj->pos, 4);
    func_8003146C((Unk8003146C *)obj);
    obj->pos.y = func_80023E80(obj, &tmp, &tmp);
    func_80031320(obj);
    if (D_801F7D50.unk0 == NULL) {
        if (obj->unk28 == 8 || obj->unk28 == 0x12) {
            setAnim(&obj->anim, D_8007C550[obj->unkF4], 0, 0x52, 8);
        } else {
            setAnim(&obj->anim, D_8007C560[obj->unkF4], 0, 0x52, 8);
        }
        if (obj->unk54 != NULL) {
            obj->unk54->unkE = 0;
        }
        obj->unk15E = 0;
        gCurTask->func = gCurTask->saved;
        return;
    }
    target = (Vec3s *)D_801F7D50.unk0->vals;
    if (obj->unk158 == 0 && (s16)func_8004BF0C(&obj->pos) != 0) {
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
    obj->unkE4 = 0;
    obj->unkEE = 0;
    anim = D_8007C580[obj->unkF4];
    switch (obj->unkF4) {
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
    setAnim(&obj->anim, anim, 0, speed, obj->unk110);
    if (obj->unk28 == 0x12) {
        gCurTask->func = func_80043EA8;
        obj->unk54 = NULL;
        return;
    }
    if (D_801C1EF0.unk0 != 0 && (task = createTask(func_8002A40C, 1, 0x20)) != NULL) {
        sub = (Unk80045164_54 *)task->data;
        obj->unk54 = sub;
        sub->unk0 = obj;
        sub->unk4 = target;
        sub->unkC = 0;
        sub->unk1C = 1;
        sub->unkE = -1;
        obj->unk5E = randRange(0x40) - 0x20;
        obj->unk60 = randRange(0x80) + 0x40;
        obj->unk5A = 0;
        obj->unk5C = 0;
        obj->unk58 = 0x1000;
    } else {
        obj->unk54 = NULL;
    }
    gCurTask->func = func_80043EA8;
}

INCLUDE_RODATA("asm/dh1/nonmatchings/actor/enemy", D_8007ADC8);

void func_80045164(void) {
    Unk80045164 *obj = (Unk80045164 *)gCurTask->vals;
    s16 tmp;

    func_8003E384(obj);
    func_8002A270(&obj->pos, 4);
    func_8003146C((Unk8003146C *)obj);
    obj->pos.y = func_80023E80(obj, &tmp, &tmp);
    func_80031320(obj);
    obj->unkEC = randRange(4) + 1;
    obj->unkEE = 0;
    gCurTask->func = func_8004525C;
    if (obj->unk158 == 0 && (s16)func_8004BF0C(&obj->pos) != 0) {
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
    Unk80045164 *obj = (Unk80045164 *)gCurTask->vals;
    Vec3s *target;
    u16 *anim;
    s16 angle;
    s16 tmp;

    func_8003E384(obj);
    func_8002A270(&obj->pos, 4);
    if (obj->unk158 == 0) {
        advanceAnim(&obj->anim);
    }
    func_8003146C((Unk8003146C *)obj);
    obj->pos.y = func_80023E80(obj, &tmp, &tmp);
    func_80031320(obj);
    if (obj->unk124 == NULL) {
        gCurTask->func = gCurTask->saved;
        return;
    }
    target = (Vec3s *)obj->unk124->vals;
    if (obj->unk158 == 0 && (s16)func_8004BF0C(&obj->pos) != 0) {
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
    if (obj->unk158 != 0) {
        obj->unk158--;
        return;
    }
    if (obj->fireDelay != 0) {
        obj->fireDelay--;
    }
    angle = angleXZ(target, &obj->pos) - 0x400;
    obj->model.unk12 = angle & 0xFFF;
    if (obj->model.rot.vy == obj->model.unk12 && obj->anim.time >= anim[11]) {
        if (func_80042DD0(obj, target, -1) == 0) {
            setAnim(&obj->anim, 0xF, 0, 0xA4, 3);
            gCurTask->func = gCurTask->saved;
        } else {
            gCurTask->func = func_80045478;
        }
        return;
    }
    obj->model.rot.vy = stepAngleTowards(obj->model.rot.vy, angle, 0xA0);
}

void func_80045478(void) {
    Unk80045164 *obj = (Unk80045164 *)gCurTask->vals;
    s32 params[6];
    s16 tmp;

    func_8003E384(obj);
    obj->model.rot.vy = stepAngleTowards(obj->model.rot.vy, obj->model.unk12, 0xA0);
    func_8002A270(&obj->pos, 4);
    if (obj->unk158 == 0) {
        advanceAnim(&obj->anim);
    }
    func_8003146C((Unk8003146C *)obj);
    obj->pos.y = func_80023E80(obj, &tmp, &tmp);
    func_80031320(obj);
    if (obj->unk158 == 0 && (s16)func_8004BF0C(&obj->pos) != 0) {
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
    if (obj->unk158 != 0) {
        obj->unk158--;
        return;
    }
    obj->fireDelay = 2;
    obj->unkEE = -1;
    obj->unk156 = -1;
    func_80056ADC((SVECTOR *)obj, 0x800);
    obj->model.rot.vy += 0x400;
    func_800369FC(obj, 1, 0, 0, 0);
    obj->model.rot.vy -= 0x400;
    params[0] = 6;
    params[1] = func_80050974((SVECTOR *)obj, 0x3FFF);
    params[2] = func_800508F0((SVECTOR *)obj) * 4;
    params[3] = 0x400;
    params[4] = 0;
    params[5] = 0;
    func_8004FB78(params);
    setAnim(&obj->anim, 0xF, 0, 0xA4, 3);
    gCurTask->func = gCurTask->saved;
}

typedef struct {
    s16 v[8];
} Unk8004566C_Ranges;
extern Unk8004566C_Ranges D_8007ADC8;

typedef struct {
    s16 unk0;
    u8 pad2[0x10];
    s16 count;
    u8 path[0x20];
} Unk8004566C_Route;

void func_8004566C(void) {
    Obj80047314 *obj = (Obj80047314 *)gCurTask->vals;
    Vec3s *player;
    Vec3s pos;
    VECTOR unused;
    SVECTOR d;
    Unk8004566C_Ranges ranges = D_8007ADC8;
    Unk8004566C_Route *route;
    s32 diff;
    s16 tmp;
    s16 dist;
    s16 a;

    func_8003E384((Unk80045164 *)obj);
    func_8002A270((Vec3s *)obj, 4);
    route = (Unk8004566C_Route *)&obj->unk114;
    if (D_801F7D50.unk0 == NULL) {
        func_80031200((Unk80031200 *)obj);
        func_8003146C((Unk8003146C *)obj);
        obj->unk2 = func_80023E80(obj, (s32 *)&tmp, (s32 *)&tmp);
        func_80031320((Unk80045164 *)obj);
        obj->unkE4 = 0;
        obj->unkEA = randRange(20) + 40;
        switch (obj->unk28) {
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
            obj->unkE6 = randRange(4) + (s16)(obj->unkE6 - 2);
            if (obj->unkE6 < 0) {
                obj->unkE6 += route->count;
            }
            if (obj->unkE6 >= route->count) {
                obj->unkE6 -= route->count;
            }
            obj->unkDC = route->path[obj->unkE6];
            obj->unkD4 = 0;
            obj->unkD6 = func_80039458((Unk80045164 *)obj);
            obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
            obj->unkDA = 0;
            gCurTask->func = func_8004667C;
            break;
        case 10:
            gCurTask->func = func_80065110;
            break;
        }
        return;
    }
    player = (Vec3s *)D_801F7D50.unk0->vals;
    if (obj->unkE4 != 0) {
        d.vx = obj->unk0 - player->x;
        d.vy = obj->unk2 - player->y;
        d.vz = obj->unk4 - player->z;
        dist = func_80043B0C(&d);
        if (dist < ranges.v[obj->unkF4]) {
            obj->unkDA = 0;
            func_80031200((Unk80031200 *)obj);
            func_8003146C((Unk8003146C *)obj);
            obj->unk2 = func_80023E80(obj, (s32 *)&tmp, (s32 *)&tmp);
            func_80031320((Unk80045164 *)obj);
            gCurTask->saved = gCurTask->func;
            gCurTask->func = func_80044E9C;
            return;
        }
        pos.x = player->x + (d.vx << 11) / dist;
        pos.y = player->y + (d.vy << 11) / dist;
        pos.z = player->z + (d.vz << 11) / dist;
    } else {
        dist = func_80043B6C(&pos, obj);
    }
    a = angleXZ(&pos, (Vec3s *)obj) & 0xFFF;
    obj->unk22 = a;
    obj->yaw = stepAngleTowards(obj->yaw, a, 0x80) & 0xFFF;
    func_80045EF4((Unk80045EF4 *)obj, dist);
    if (obj->unkEA != 0) {
        obj->unkEA--;
    }
    if ((dist > 0x600 && obj->unkEA == 0) || (obj->unkDA > 90 && obj->unkEA == 0)) {
        obj->unkEA = randRange(20) + 40;
        obj->unkD4 = 0;
        obj->unkDA = 0;
        obj->unkDC = func_80039458((Unk80045164 *)player);
        obj->unkD6 = func_80039458((Unk80045164 *)obj);
        obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
    }
    if (obj->unkD4 >= 0x1000 && obj->unkE4 == 0) {
        if (dist > 0x140) {
            obj->unkD4 = 0x1000;
            obj->unkDA++;
        } else {
            obj->unkD4 = 0;
            obj->unkDC = func_80039458((Unk80045164 *)player);
            obj->unkD6 = obj->unkD8;
            obj->unkD8 = func_80043770(obj->unkD8, obj->unkDC);
        }
    }
    if (--obj->unkE2 < 0) {
        obj->unkE2 = randRange(10) + 10;
        a = angleXZ(player, (Vec3s *)obj) - (obj->yaw + obj->unk104);
        diff = (a << 20) >> 20;
        if (obj->unk10A > ABS(diff) && (s16)func_80042DD0(obj, player, 0) != 0) {
            obj->unkE4 = -1;
        } else {
            obj->unkEA = randRange(20) + 40;
            switch (obj->unk28) {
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
                obj->unkE6 = randRange(4) + (s16)(obj->unkE6 - 2);
                if (obj->unkE6 < 0) {
                    obj->unkE6 += route->count;
                }
                if (obj->unkE6 >= route->count) {
                    obj->unkE6 -= route->count;
                }
                obj->unkDC = route->path[obj->unkE6];
                obj->unkD4 = 0;
                obj->unkD6 = func_80039458((Unk80045164 *)obj);
                obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
                obj->unkDA = 0;
                gCurTask->func = func_8004667C;
                break;
            case 10:
                gCurTask->func = func_80065110;
                break;
            }
        }
    }
    func_80031200((Unk80031200 *)obj);
    func_8003146C((Unk8003146C *)obj);
    obj->unk2 = func_80023E80(obj, (s32 *)&tmp, (s32 *)&tmp);
    func_80031320((Unk80045164 *)obj);
    if (obj->unk158 == 0 && (s16)func_8004BF0C((Vec3s *)obj) != 0) {
        if ((s16)randRange(2) != 0) {
            tmp = 0x2A;
        } else {
            tmp = 0x2B;
        }
        setAnim(obj->unk64, tmp, 0, 0x52, 8);
        gCurTask->saved = gCurTask->func;
        gCurTask->func = func_8004BFB8;
        return;
    }
    if (obj->damage != 0) {
        if (obj->damage < 0) {
            obj->unk158 = 200;
            obj->damage = 0;
            gCurTask->saved = gCurTask->func;
            gCurTask->func = func_8003B850;
            return;
        }
        obj->health -= obj->damage;
        if (obj->health <= 0) {
            if (D_800A7A20[obj->unkCA].id == D_800A336C) {
                func_80049820(5000);
            } else {
                func_80049820(5);
            }
            D_800A61B0[2] = -1;
            gCurTask->func = func_80039858;
        }
        obj->damage = 0;
    }
}

s16 func_80045EF4(Unk80045EF4 *obj, s32 speed) {
    s16 step;

    if (obj->unk12 == obj->unk22) {
        obj->anim.speed = 0xA4;
        obj->unk4C = 0;
        obj->unk4E = 0;
        obj->unk50 = func_80031C58(&obj->anim);
        func_80039518(obj);
        obj->pos.x += obj->unk3C;
        obj->pos.y += obj->unk40;
        obj->pos.z += obj->unk44;
        obj->prev.x = obj->pos.x;
        obj->prev.y = obj->pos.y;
        obj->prev.z = obj->pos.z;
        advanceAnim(&obj->anim);
        step = lerp12(obj->anim.speed * 4, 1, (s16)((speed << 12) / 0x600));
        if (step < 0) {
            step = 0;
        }
        obj->unkD4 += step;
    } else {
        step = 0;
    }
    return step;
}

void func_80046030(void) {
    Obj80047314 *obj = (Obj80047314 *)gCurTask->vals;
    Unk80056ADC *path = D_801F7D70->unk1C;
    PathNode *node;
    SVECTOR *p;
    Vec3s pos;
    SVECTOR from;
    SVECTOR to;
    SVECTOR unused;
    Unk8004566C_Route *route;
    s16 tmp;
    s32 step;
    s16 a;
    s16 x;
    s16 z;
    s32 dist;

    func_8003E384((Unk80045164 *)obj);
    func_8002A270((Vec3s *)obj, 4);
    route = (Unk8004566C_Route *)&obj->unk114;
    step = 0;
    if (D_800A3084[obj->unkD8].unk18 != 0) {
        getPathNodePos(obj->unkD6, &from);
        getPathNodePos(obj->unkD8, &to);
        pos.x = lerp12(from.vx, to.vx, obj->unkD4);
        pos.y = lerp12(from.vy, to.vy, obj->unkD4);
        pos.z = lerp12(from.vz, to.vz, obj->unkD4);
        dist = distanceXZ(&pos, (Vec3s *)obj);
    } else {
        dist = func_80043B6C(&pos, obj);
    }
    if (route->unk0 == 0) {
        a = angleXZ(&pos, (Vec3s *)obj) & 0xFFF;
        obj->unk22 = a;
        obj->yaw = stepAngleTowards(obj->yaw, a, 0x80) & 0xFFF;
        func_8004916C((Unk80045164 *)obj, dist);
        step = func_80045EF4((Unk80045EF4 *)obj, dist);
    } else {
        advanceAnim((Anim *)obj->unk64);
    }
    if (obj->unkD4 >= 0x1000) {
        node = &D_800A3084[obj->unkD8];
        if (node->unk18 != 0 && node->unk16 == 0 && dist > 0x80) {
            obj->unkD4 -= step;
            obj->unkDA++;
        } else if (dist > 0x140) {
            obj->unkD4 = 0x1000;
            obj->unkDA++;
        } else {
            obj->unkD4 = 0;
            obj->unkDA = 0;
            obj->unkEA = randRange(20) + 40;
            if (obj->unkD8 == obj->unkDC) {
                obj->unkDC = randomPathNode(obj->unkD8);
            }
            obj->unkD6 = obj->unkD8;
            obj->unkD8 = func_80043770(obj->unkD8, obj->unkDC);
        }
    }
    if (obj->unk158 == 0 && (s16)func_8004BF0C((Vec3s *)obj) != 0) {
        if ((s16)randRange(2) != 0) {
            tmp = 0x2A;
        } else {
            tmp = 0x2B;
        }
        setAnim(obj->unk64, tmp, 0, 0x52, 8);
        gCurTask->saved = gCurTask->func;
        gCurTask->func = func_8004BFB8;
        return;
    }
    tmp = func_80056B8C((Vec3s *)obj, obj->unk10C);
    if (tmp != -1 && D_801F7D50.unk0 != NULL) {
        if ((s16)func_80042DD0(obj, D_801F7D50.unk0->vals, 0) != 0) {
            if (route->unk0 != 0) {
                route->unk0 = 0;
                setAnim(obj->unk64, D_8007C560[obj->unkF4], 0, 0x52, 4);
            }
            func_800492F8((SVECTOR *)obj);
            obj->unkE4 = -1;
            gCurTask->func = func_8004566C;
        } else {
            p = &path->pos[tmp];
            x = (p->vx >> 9) + D_800A79F0.x;
            z = (p->vz >> 9) + D_800A79F0.z;
            obj->unkDC = D_800A31B4[z * 64 + x];
            obj->unkEA = randRange(20) + 40;
            obj->unkD4 = 0;
            obj->unkDA = 0;
            if (route->unk0 != 0) {
                route->unk0 = 0;
                setAnim(obj->unk64, D_8007C560[obj->unkF4], 0, 0x52, 4);
            }
            obj->unk10E = 10;
            gCurTask->func = func_800483C8;
        }
    }
    if ((s16)func_800493D0(obj) != 0 && route->unk0 != 0) {
        route->unk0 = 0;
        setAnim(obj->unk64, D_8007C560[obj->unkF4], 0, 0x52, 8);
    }
    func_80031200((Unk80031200 *)obj);
    func_8003146C((Unk8003146C *)obj);
    obj->unk2 = func_80023E80(obj, (s32 *)&tmp, (s32 *)&tmp);
    func_80031320((Unk80045164 *)obj);
    if (obj->damage != 0) {
        if (obj->damage < 0) {
            obj->unk158 = 200;
            obj->damage = 0;
            gCurTask->saved = gCurTask->func;
            gCurTask->func = func_8003B850;
            return;
        }
        obj->health -= obj->damage;
        if (obj->health <= 0) {
            gCurTask->func = func_80039858;
            D_800A61B0[2] = -1;
            if (obj->unk28 == 11) {
                D_800A61B0[3] = -1;
            }
        }
        obj->damage = 0;
    }
    func_80049744(obj);
}

void func_80046598(void) {
    Obj80047314 *obj = (Obj80047314 *)gCurTask->vals;
    SVECTOR unused[2];

    obj->yaw = obj->unk112 = obj->unk116 << 9;
    obj->unkDC = randomPathNode(-1);
    obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
    obj->unkE2 = randRange(0x14) + 0x14;
    obj->unkE4 = 0;
    if (obj->unk114 != 0) {
        if (obj->unk28 == 11) {
            setAnim(obj->unk64, 0x28, 0, 0xF6, 0);
            obj->unk28 = 7;
        } else {
            setAnim(obj->unk64, D_8007C550[obj->unkF4], 0, 0x52, 0);
        }
    }
    gCurTask->func = func_80046030;
}

typedef struct {
    u8 pad0[4];
    s16 unk4;
    s16 unk6;
    u8 pad8[2];
    s16 unkA;
    s16 unkC;
    s16 unkE;
    u8 pad10[2];
    s16 unk12;
    u8 unk14[0x28];
} Unk8004667C_Rt;

void func_8004667C(void) {
    Obj80047314 *obj = (Obj80047314 *)gCurTask->vals;
    s16 *sub;
    Unk8004667C_Rt *rt;
    Unk80056ADC *path = D_801F7D70->unk1C;
    PathNode *node;
    s16 tmp;
    Vec3s pos;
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

    rt = (Unk8004667C_Rt *)&obj->unk114;
    sub = (s16 *)rt;
    step = 0;
    func_8003E384((Unk80045164 *)obj);
    func_8002A270((Vec3s *)obj, 4);
    dist = func_80043B6C(&pos, obj);
    if (obj->unk120 != 0) {
        obj->unk120--;
        obj->yaw = stepAngleTowards(obj->yaw, obj->unk22, 0x80) & 0xFFF;
    } else {
        a = angleXZ(&pos, (Vec3s *)obj) & 0xFFF;
        obj->unk22 = a;
        obj->yaw = stepAngleTowards(obj->yaw, a, 0x80) & 0xFFF;
        func_8004916C((Unk80045164 *)obj, dist);
        step = func_80045EF4((Unk80045EF4 *)obj, dist);
    }
    if (obj->unkD4 >= 0x1000) {
        node = &D_800A3084[obj->unkD8];
        if (node->unk18 != 0 && node->unk16 == 0 && dist > 0x80) {
            obj->unkD4 -= step;
            obj->unkDA++;
        } else if (dist > 0x140) {
            obj->unkD4 = 0x1000;
            obj->unkDA++;
        } else {
            wrap = 0;
            obj->unkD4 = 0;
            obj->unkDA = 0;
            if (obj->unkD8 == obj->unkDC) {
                obj->unkE6 += rt->unk4;
                if (obj->unkE6 < 0) {
                    if (rt->unk6 == 0) {
                        obj->unkE6 = 1;
                        rt->unk4 = -rt->unk4;
                    } else {
                        obj->unkE6 = rt->unk12 - 1;
                    }
                    wrap = -1;
                }
                if (obj->unkE6 >= rt->unk12) {
                    if (rt->unk6 == 0) {
                        obj->unkE6 = rt->unk12 - 2;
                        rt->unk4 = -rt->unk4;
                    } else {
                        obj->unkE6 = 0;
                    }
                    wrap = -1;
                }
                obj->unkDC = rt->unk14[obj->unkE6];
                if (wrap == -1 && rt->unk6 == 2) {
                    switch (rt->unkA) {
                    case 0:
                        obj->unk28 = 7;
                        sub[0] = 0;
                        sub[1] = 0;
                        gCurTask->func = func_80046030;
                        break;
                    case 1:
                        obj->unk28 = 8;
                        sub[0] = ((u16)rt->unkE << 9) & 0xFFF;
                        sub[1] = 0;
                        sub[8] = 0;
                        sub[9] = 1;
                        setAnim(obj->unk64, D_8007C550[obj->unkF4], 0, 0x52, 8);
                        gCurTask->func = func_80046ED4;
                        break;
                    case 2:
                        obj->unk28 = 11;
                        gCurTask->func = func_80046030;
                        break;
                    case 3:
                        obj->unk28 = 6;
                        gCurTask->func = func_80064088;
                        break;
                    case 5:
                        obj->unk28 = 2;
                        sub[0] = rt->unkE * 30;
                        sub[2] = 0;
                        gCurTask->func = func_80047F7C;
                        break;
                    case 6:
                        obj->unk28 = 3;
                        sub[0] = rt->unkE * 30;
                        sub[9] = 0;
                        sub[31] = obj->yaw;
                        gCurTask->func = func_800487B4;
                        break;
                    case 7:
                        off = (u16)rt->unkE * 2;
                        len = (u16)rt->unkE * 2 + 1;
                        src = D_800A32EC;
                        src += ((s32 *)D_800A32EC)[off];
                        tbl = (s32 *)D_800A32EC;
                        rt->unk12 = tbl[len];
                        for (i = 0; i < ((s32 *)D_800A32EC)[len]; i++) {
                            rt->unk14[i] = *src++;
                        }
                        d = rt->unk14[0];
                        rt->unkA = -1;
                        rt->unkC = 0;
                        rt->unk4 = 1;
                        rt->unk6 = 1;
                        obj->unkE6 = 1;
                        obj->unkDC = d;
                        break;
                    case 8:
                        obj->unk28 = 0x12;
                        sub[0] = 0;
                        sub[9] = 0;
                        sub[10] = 0;
                        gCurTask->func = func_800666C4;
                        break;
                    }
                }
            }
            obj->unkD6 = obj->unkD8;
            obj->unkD8 = func_80043770(obj->unkD8, obj->unkDC);
            obj->unkEA = randRange(20) + 40;
        }
    }
    if (obj->unk158 == 0 && (s16)func_8004BF0C((Vec3s *)obj) != 0) {
        if ((s16)randRange(2) != 0) {
            tmp = 0x2A;
        } else {
            tmp = 0x2B;
        }
        setAnim(obj->unk64, tmp, 0, 0x52, 8);
        gCurTask->saved = gCurTask->func;
        gCurTask->func = func_8004BFB8;
        return;
    }
    if (obj->unk10E == 0) {
        tmp = func_80056B8C((Vec3s *)obj, obj->unk10C);
        if (tmp != -1 && D_801F7D50.unk0 != NULL) {
            void *player = D_801F7D50.unk0->vals;

            obj->unk10E = randRange(3) + 5;
            obj->unkEA = randRange(20) + 40;
            if ((s16)func_80042DD0(obj, player, 0) != 0) {
                func_800492F8((SVECTOR *)obj);
                obj->unkE4 = -1;
                tmp = -1;
                gCurTask->func = func_8004566C;
            } else {
                rt->unkC = 20;
                u = randRange(10) + 20;
                obj->unk10E = rt->unkC + u;
                obj->unk22 = angleXZ((Vec3s *)&path->pos[tmp], (Vec3s *)obj);
            }
        }
    } else {
        obj->unk10E--;
    }
    func_800493D0(obj);
    func_80031200((Unk80031200 *)obj);
    func_8003146C((Unk8003146C *)obj);
    obj->unk2 = func_80023E80(obj, (s32 *)&tmp, (s32 *)&tmp);
    func_80031320((Unk80045164 *)obj);
    func_80049064((Unk80045164 *)obj, -1);
    func_80049744(obj);
}

typedef struct {
    u16 id;
    s16 cur;
    s16 dir;
    u8 pad6[6];
    s16 wait;
    u8 padE[4];
    s16 count;
    u8 nodes[0x20];
} Unk80046D2C_Path;

typedef struct {
    u8 pad0[0xD6];
    s16 unkD6;
    s16 unkD8;
    s16 padDA;
    s16 unkDC;
    s16 padDE;
    s16 padE0;
    s16 unkE2;
    s16 unkE4;
    s16 unkE6;
    u8 padE8[0x2C];
    Unk80046D2C_Path path;
} Unk80046D2C;

void func_80046D2C(void) {
    Unk80046D2C *obj = (Unk80046D2C *)gCurTask->vals;
    Unk80046D2C_Path *path = &obj->path;
    s16 off = path->id * 2;
    s16 len = path->id * 2 + 1;
    u8 *src = D_800A32EC;
    s32 *tbl = (s32 *)src;
    s16 i;
    s16 next;

    src += tbl[off];
    path->count = tbl[len];
    for (i = 0; i < ((s32 *)D_800A32EC)[len]; i++) {
        path->nodes[i] = *src++;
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
    obj->unkD6 = path->nodes[path->cur];
    obj->unkDC = path->nodes[next];
    obj->unkE6 = next;
    obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
    obj->unkE2 = randRange(20) + 20;
    obj->unkE4 = 0;
    gCurTask->func = func_8004667C;
}

typedef struct {
    s16 heading;
    u8 pad2[0xE];
    s16 angle;
    s16 state;
} Unk80046ED4_Think;

typedef struct {
    Vec3s pos;
    u8 pad6[0xC];
    s16 rotY;
    u8 pad14[0x50];
    Anim anim;
    u8 pad84[0x5E];
    s16 unkE2;
    u8 padE4[0x20];
    s16 unk104;
    s16 unk106;
    s16 unk108;
    u8 pad10A[2];
    s16 unk10C;
    s16 unk10E;
    u8 pad110[4];
    Unk80046ED4_Think th;
    u8 pad128[0x30];
    s16 unk158;
} Unk80046ED4;

void func_80046ED4(void) {
    Unk80046ED4 *obj = (Unk80046ED4 *)gCurTask->vals;
    SVECTOR *pts = D_801F7D70->unk1C->pos;
    Unk80046ED4_Think *th;
    Vec3s *target;
    struct Task *t;
    s16 tmp;

    func_8003E384((Unk80045164 *)obj);
    func_8002A270(&obj->pos, 4);
    func_80031200((Unk80031200 *)obj);
    func_8003146C((Unk8003146C *)obj);
    obj->pos.y = func_80023E80(obj, &tmp, &tmp);
    func_80031320((Unk80045164 *)obj);
    th = &obj->th;
    if ((s16)func_800493D0(obj) != 0) {
        obj->unk104 = 0;
        obj->unkE2 = 5;
        obj->unk106 = 0;
        obj->unk108 = 100;
        th->state = 1;
        obj->anim.unk1C = obj->unk104;
        gCurTask->func = func_80046ED4;
        t = gCurTask;
        gCurTask->saved = t->func;
        gCurTask->func = func_80044E9C;
        return;
    }
    advanceAnim(&obj->anim);
    if (obj->unk158 == 0 && (s16)func_8004BF0C(&obj->pos) != 0) {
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
        if (obj->unk108 != 0) {
            obj->unk108--;
        } else {
            if (obj->unk104 != obj->unk106) {
                obj->unk104 = stepTowards(obj->unk104, obj->unk106, 0x40);
            } else {
                obj->unk106 = (randRange(3) - 1) << 10;
                obj->unk108 = randRange(16) + 16;
            }
            obj->anim.unk1C = obj->unk104;
        }
        if (obj->unk10E == 0) {
            tmp = func_80056B8C(&obj->pos, obj->unk10C);
            if (tmp != -1 && D_801F7D50.unk0 != NULL) {
                target = (Vec3s *)D_801F7D50.unk0->vals;
                if ((s16)func_80042DD0(obj, target, 0) != 0) {
                    th->angle = angleXZ(target, &obj->pos);
                    obj->unk10E = 30;
                } else {
                    th->angle = angleXZ((Vec3s *)&pts[tmp], &obj->pos);
                    obj->unk10E = 60;
                }
                th->state = 2;
                obj->unk104 = 0;
                obj->unk106 = 0;
                obj->unk108 = 32;
                obj->anim.unk1C = obj->unk104;
            } else if (obj->rotY != th->heading) {
                th->state = 1;
            }
        }
        break;
    case 1:
        obj->rotY = stepAngleTowards(obj->rotY, th->heading, 0x40);
        if (obj->rotY == th->heading) {
            th->state = 0;
        }
        break;
    case 2:
        obj->rotY = stepAngleTowards(obj->rotY, th->angle, 0x80);
        if (obj->rotY == th->angle) {
            th->state = 0;
        }
        break;
    }
    if (obj->unk10E != 0) {
        obj->unk10E--;
    } else {
        obj->unk10E = randRange(4);
    }
    func_80049064((Unk80045164 *)obj, -1);
    func_80049744((Obj80047314 *)obj);
}

void func_80047258(void) {
    Obj80047314 *obj = (Obj80047314 *)gCurTask->vals;
    SVECTOR unused[2];

    obj->unk126 = 0;
    obj->unk114 <<= 9;
    if (obj->unk116 >= 0) {
        obj->unk116 += 0x10;
    } else {
        obj->unk116 = 0;
    }
    obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
    obj->unkE2 = randRange(0x14) + 0x14;
    obj->unkE4 = 0;
    setAnim(obj->unk64, D_8007C550[obj->unkF4], 0, 0x52, 0);
    gCurTask->func = func_80046ED4;
}

void func_80047314(void) {
    Obj80047314 *obj = (Obj80047314 *)gCurTask->vals;
    SVECTOR unused[2];

    obj->yaw = obj->unk112 = obj->unk116 << 9;
    obj->unkDC = randomPathNode(-1);
    obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
    obj->unkD4 = 0;
    obj->unkDA = func_80043D68(obj->unkD6, obj->unkD8, obj->unkD2);
    obj->unkDE = 0;
    obj->unkE0 = 0;
    obj->unk4C = 0;
    obj->unk4E = 0;
    obj->unk50 = 0;
    obj->unk8 = obj->unk0;
    obj->unkA = obj->unk2;
    obj->unkC = obj->unk4;
    obj->unkE2 = randRange(0x14) + 0x14;
    obj->unkE4 = 0;
    removeCurrentTask();
}

s32 func_800473CC(SVECTOR *out, Obj80047314 *obj, SVECTOR *target) {
    s32 dist;
    s32 t;

    out->vx = lerp12(obj->unk0, target->vx, obj->unkD4);
    out->vy = lerp12(obj->unk2, target->vy, obj->unkD4);
    out->vz = lerp12(obj->unk4, target->vz, obj->unkD4);
    dist = distance3D(out, (SVECTOR *)obj);
    t = dist * 2;
    out->vx += lerp12(obj->unkDE, 0, t);
    out->vz += lerp12(obj->unkE0, 0, t);
    return dist;
}

void func_800474AC(void) {
    EnemyObj *obj = (EnemyObj *)gCurTask->vals;
    EnemyObj *lead;
    EnemyPlan *sub;
    EnemyPlan *lsub;
    SVECTOR pos;
    VECTOR unused;
    SVECTOR unused2;
    s32 params[6];
    s16 tmp;
    s16 a;
    s16 mask;
    s16 color;

    sub = &obj->sub;
    func_8003E384((Unk80045164 *)obj);
    if (obj->sub.unk10 != NULL) {
        lead = (EnemyObj *)obj->sub.unk10->vals;
        lsub = &lead->sub;
        lsub->unk3E = 0;
        switch (sub->state) {
        case 0:
            func_8002A270((Vec3s *)obj, 3);
            if (distance3D((SVECTOR *)obj, (SVECTOR *)lead) < 0x180) {
                obj->unkD4 = 0x200;
            } else {
                obj->unkD4 = 0x400;
            }
            func_800473CC(&pos, (Obj80047314 *)obj, (SVECTOR *)lead);
            a = angleXZ((Vec3s *)&pos, (Vec3s *)obj) & 0xFFF;
            obj->unk22 = a;
            obj->yaw = stepAngleTowards(obj->yaw, a, 0x80) & 0xFFF;
            if (obj->unkEA != 0) {
                obj->unkEA--;
            }
            if (distance3D((SVECTOR *)obj, (SVECTOR *)lead) > 0x600) {
                lsub->unk3E = -1;
            }
            if (obj->yaw == obj->unk22) {
                obj->unk4C = func_800395C0(obj->x, pos.vx);
                obj->unk50 = func_800395C0(obj->z, pos.vz);
                obj->unk4E = 0;
                obj->x += obj->unk4C;
                obj->z += obj->unk50;
                obj->anim.speed = distance3D((SVECTOR *)&obj->unk8, (SVECTOR *)obj) * 4;
                obj->unk8 = obj->x;
                obj->unkA = obj->y;
                obj->unkC = obj->z;
                advanceAnim(&obj->anim);
            }
            if (lead->unkE6 == lsub->count - 1) {
                getPathNodePos(lead->unkDC, &pos);
                if (distanceXZ((Vec3s *)obj, (Vec3s *)&pos) < 0x400) {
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
            if (sub->unk4 > 0x100) {
                mask = 8;
                color = 3;
            } else if (sub->unk4 > 0x80) {
                mask = 4;
                color = 6;
            } else {
                mask = 2;
                color = 4;
            }
            if (mask & sub->unk4) {
                func_8002A270((Vec3s *)obj, color);
            } else {
                color = -1;
            }
            lsub->unk3C = color;
            if (--sub->unk4 < 0) {
                sub->unk4 = 0x1E;
                sub->state++;
                obj->anim.speed = 0xA4;
            }
            break;
        case 3:
            if (lsub->unk3A != 0) {
                sub->state++;
                break;
            }
            func_80031200((Unk80031200 *)obj);
            func_8003146C((Unk8003146C *)obj);
            obj->y = func_80023E80(obj, (s32 *)&tmp, (s32 *)&tmp);
            func_80031320((Unk80045164 *)obj);
            gCurTask->saved = gCurTask->func;
            gCurTask->func = func_80045164;
            return;
        case 4:
            func_8002A270((Vec3s *)obj, 3);
            if (--sub->unk4 < 0) {
                sub->unk0 = 0;
                sub->unk2 = 0;
                sub->unk4 = 0;
                obj->unkD4 = 0x1000;
                obj->unk28 = 7;
                setAnim(&obj->anim, D_8007C560[obj->unkF4], 0, 0xA4, 3);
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
    func_80031200((Unk80031200 *)obj);
    func_8003146C((Unk8003146C *)obj);
    obj->y = func_80023E80(obj, (s32 *)&tmp, (s32 *)&tmp);
    func_80031320((Unk80045164 *)obj);
    if (obj->unk158 == 0 && (s16)func_8004BF0C((Vec3s *)obj) != 0) {
        if ((s16)randRange(2) != 0) {
            tmp = 0x2A;
        } else {
            tmp = 0x2B;
        }
        setAnim(&obj->anim, tmp, 0, 0x52, 8);
        sub->state += 5;
        if (sub->unk10 != NULL) {
            lead = (EnemyObj *)sub->unk10->vals;
            lead->sub.unk3E = -1;
        }
        gCurTask->saved = gCurTask->func;
        gCurTask->func = func_8004BFB8;
        return;
    }
    if (sub->unk10 == NULL) {
        sub->unk0 = 0;
        sub->unk2 = 0;
        sub->unk4 = 0;
        obj->unkD4 = 0x1000;
        obj->unk28 = 7;
        setAnim(&obj->anim, D_8007C560[obj->unkF4], 0, 0xA4, 3);
        gCurTask->func = func_80046030;
    }
    if (obj->damage != 0) {
        if (obj->damage < 0) {
            obj->unk158 = 200;
            obj->damage = 0;
            if (sub->unk10 != NULL) {
                lead = (EnemyObj *)sub->unk10->vals;
                lead->damage = 0;
            }
            gCurTask->saved = gCurTask->func;
            gCurTask->func = func_8003B850;
            return;
        }
        obj->health -= obj->damage;
        if (obj->health <= 0) {
            if (D_800A7A20[obj->unkCA].id == D_800A336C) {
                params[0] = 0x36;
                params[1] = 0x3FFF;
                params[2] = 0;
                params[3] = 0x400;
                params[4] = 0;
                params[5] = 1;
                params[3] += D_801C1EF0.unk6;
                func_8004FB78(params);
            }
            D_800A61B0[2] = -1;
            gCurTask->func = func_80039858;
            return;
        }
        obj->damage = 0;
    }
}

void func_80047B68(void) {
    s16 ox;
    s16 oz;
    s16 n;
    s16 ofs;
    s16 cnt;
    EnemyObj *obj = (EnemyObj *)gCurTask->vals;
    s16 dx[8] = { 0, -364, -512, -364, 0, 364, 512, 364 };
    s16 dz[8] = { 512, 364, 0, -364, -512, -364, 0, 364 };
    EnemyPlan *sub = &obj->sub;
    Unk8003BA6C_Task *task;
    EnemyObj *child;
    EnemyPlan *csub;
    Unk800A30B4 *tex;
    u8 *path;
    s32 *src;
    s32 *dst;
    s16 dir;
    s16 i;

    task = createTask(func_8003A8A4, 1, sizeof(EnemyObj));
    if (task == NULL) {
        removeCurrentTask();
        return;
    }
    child = (EnemyObj *)task->data;
    csub = &child->sub;

    if (sub->unk0 == -1) {
        sub->state = 1;
        setAnim(&obj->anim, 0xF, 0, 0xA4, 4);
    } else {
        sub->state = 0;
        n = sub->unk0;
        ofs = n << 1;
        cnt = ofs + 1;
        path = D_800A32EC;
        path += ((s32 *)D_800A32EC)[ofs];
        sub->count = ((s32 *)D_800A32EC)[cnt];
        for (i = 0; i < ((s32 *)D_800A32EC)[cnt]; i++) {
            sub->path[i] = *path++;
        }
        obj->unkD6 = sub->path[0];
        obj->unkDC = sub->path[1];
        obj->unkE6 = 1;
    }
    getPathNodePos(obj->unkD6, (SVECTOR *)obj);
    sub->unk4 *= 30;
    obj->unkD4 = 0x400;
    obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
    obj->unkE2 = randRange(10) + 10;
    obj->unkE4 = 0;

    src = (s32 *)obj;
    dst = (s32 *)child;
    for (i = 0; (u16)i < sizeof(EnemyObj) / 4; i++) {
        *dst++ = *src++;
    }
    sub->unk10 = (struct Task *)task;
    sub->unk3E = 0;
    csub->unk3A = 0;
    csub->unk38 = 0;
    csub->unk3E = 0;
    csub->unk10 = gCurTask;
    if (sub->unk0 == -1) {
        csub->state = 2;
        csub->unk3C = 3;
        setAnim(&child->anim, 0x1F, 0, 0, 0);
    } else {
        csub->state = 0;
        setAnim(&child->anim, 0x20, 0, 0xA4, 0);
    }

    dir = obj->yaw >> 9;
    ox = dx[dir];
    oz = dz[dir];
    child->unk28 = 4;
    child->health = 1;
    child->x += ox;
    child->z += oz;
    child->unk94 += ox;
    child->unk98 += oz;
    child->unk62 = func_8003D890((Unk80045164 *)child);
    child->unk102 = 0;
    child->unkF4 = 0;
    child->unkCB = child->unk62;
    tex = &D_800A30B4[sub->unk2];
    child->unk84 = tex->unk0;
    child->unk86 = tex->unk2;
    child->unk88 = tex->unk4;
    child->unk8A = tex->unk6;
    child->unk8C = tex->unk8;
    child->unk91 = tex->unkA;
    csub->unkE = func_8003A430(child);
    if (sub->unk6 >= 0) {
        sub->unk6 += 16;
        csub->unk4 = sub->unk6;
    } else {
        sub->unk6 = 0;
        csub->unk4 = 0;
    }
    gCurTask->func = func_800474AC;
}

extern void func_8004916C(Unk80045164 *obj, s32 dist);

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} Unk80047F7C_Sub;

void func_80047F7C(void) {
    Obj80047314 *obj = (Obj80047314 *)gCurTask->vals;
    s32 step = 0;
    s32 dist;
    Unk80047F7C_Sub *t;
    PathNode *node;
    SVECTOR pos;
    SVECTOR unused[3];
    s16 tmp;
    s16 a;
    struct Task *task;

    func_8003E384((Unk80045164 *)obj);
    func_8002A270((Vec3s *)obj, 4);
    t = (Unk80047F7C_Sub *)&obj->unk114;
    dist = func_80043B6C((Vec3s *)&pos, obj);
    if (t->unk4 == 0) {
        a = angleXZ((Vec3s *)&pos, (Vec3s *)obj) & 0xFFF;
        obj->unk22 = a;
        obj->yaw = stepAngleTowards(obj->yaw, a, 0x80) & 0xFFF;
        func_8004916C((Unk80045164 *)obj, dist);
        step = func_80045EF4((Unk80045EF4 *)obj, dist);
    } else {
        advanceAnim((Anim *)obj->unk64);
    }
    if (obj->unkD4 >= 0x1000) {
        node = &D_800A3084[obj->unkD8];
        if (node->unk18 != 0 && node->unk16 == 0 && dist > 0x80) {
            obj->unkD4 -= step;
            obj->unkDA++;
        } else if (dist > 0x140) {
            obj->unkD4 = 0x1000;
            obj->unkDA++;
        } else {
            obj->unkD4 = 0;
            if ((task = D_801F7D50.unk0) != NULL) {
                obj->unkDC = func_80039458((Unk80045164 *)task->vals);
                if (obj->unkDC == obj->unkD8) {
                    obj->unkDC = randomPathNode(obj->unkDC);
                }
            } else {
                obj->unkDC = randomPathNode(obj->unkD8);
            }
            obj->unkD6 = obj->unkD8;
            obj->unkD8 = func_80043770(obj->unkD8, obj->unkDC);
            obj->unkDA = func_80043D68(obj->unkD6, obj->unkD8, obj->unkD2);
        }
    }
    if ((s16)func_800493D0(obj) != 0 && t->unk4 != 0) {
        t->unk4 = 0;
        setAnim(obj->unk64, D_8007C560[obj->unkF4], 0, 0x52, 8);
    }
    if (t->unk4 == 0) {
        if (--t->unk0 <= 0) {
            t->unk0 = 0;
            t->unk2 = 0;
            t->unk4 = 0;
            gCurTask->func = func_80046030;
        }
    } else {
        tmp = func_80056B8C((Vec3s *)obj, obj->unk10C);
        if (tmp != -1) {
            t->unk4 = 0;
            setAnim(obj->unk64, D_8007C560[obj->unkF4], 0, 0x52, 8);
        }
    }
    func_80031200((Unk80031200 *)obj);
    func_8003146C((Unk8003146C *)obj);
    obj->unk2 = func_80023E80(obj, &tmp, &tmp);
    func_80031320((Unk80045164 *)obj);
    if (obj->unk158 == 0 && (s16)func_8004BF0C((Vec3s *)obj) != 0) {
        if ((s16)randRange(2) != 0) {
            tmp = 0x2A;
        } else {
            tmp = 0x2B;
        }
        setAnim(obj->unk64, tmp, 0, 0x52, 8);
        gCurTask->saved = gCurTask->func;
        gCurTask->func = func_8004BFB8;
        return;
    }
    func_80049064((Unk80045164 *)obj, -1);
}

void func_800482FC(void) {
    Obj80047314 *obj = (Obj80047314 *)gCurTask->vals;

    obj->unk116 = 0;
    obj->unk114 *= 30;
    if (obj->unk118 > 0) {
        setAnim(obj->unk64, D_8007C550[obj->unkF4], 0, 0x52, 0);
    } else {
        obj->unk118 = 0;
    }
    obj->unkDC = randomPathNode(obj->unkD6);
    obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
    obj->unkE2 = randRange(0x14) + 0x14;
    obj->unkE4 = 0;
    gCurTask->func = func_80047F7C;
}

void func_800483C8(void) {
    Obj80047314 *obj = (Obj80047314 *)gCurTask->vals;
    SVECTOR *pts = (SVECTOR *)D_801F7D70->unk1C;
    PathNode *node;
    Vec3s *target;
    SVECTOR *p;
    s32 dist;
    SVECTOR pos;
    SVECTOR unused[3];
    s32 step;
    s16 a;
    s16 x;
    s16 z;
    s16 tmp;

    func_8003E384((Unk80045164 *)obj);
    func_8002A270((Vec3s *)obj, 4);
    dist = func_80043B6C((Vec3s *)&pos, obj);
    a = angleXZ((Vec3s *)&pos, (Vec3s *)obj) & 0xFFF;
    obj->unk22 = a;
    obj->yaw = stepAngleTowards(obj->yaw, a, 0x80) & 0xFFF;
    func_8004916C((Unk80045164 *)obj, dist);
    step = func_80045EF4((Unk80045EF4 *)obj, dist);
    if (obj->unkD4 >= 0x1000) {
        node = &D_800A3084[obj->unkD8];
        if (node->unk18 != 0 && node->unk16 == 0 && dist > 0x80) {
            obj->unkD4 -= step;
            obj->unkDA++;
        } else if (dist > 0x140) {
            obj->unkD4 = 0x1000;
            obj->unkDA++;
        } else {
            obj->unkD4 = 0;
            if (obj->unkD8 == obj->unkDC) {
                obj->unkEA = randRange(20) + 40;
                if (obj->unk28 == 7) {
                    obj->unkDC = randomPathNode(obj->unkD8);
                    obj->unkD4 = 0;
                    gCurTask->func = func_80046030;
                }
            }
            obj->unkD6 = obj->unkD8;
            obj->unkD8 = func_80043770(obj->unkD8, obj->unkDC);
        }
    }
    if (obj->unk10E != 0) {
        obj->unk10E--;
    } else {
        tmp = func_80056B8C((Vec3s *)obj, obj->unk10C);
        if (tmp != -1) {
            p = &pts[tmp];
            x = (p->vx >> 9) + D_800A79F0.x;
            z = (p->vz >> 9) + D_800A79F0.z;
            obj->unkDC = D_800A31B4[z * 64 + x];
            obj->unkD4 = 0;
            obj->unkD6 = obj->unkD8;
            obj->unkD8 = func_80043770(obj->unkD8, obj->unkDC);
        }
        obj->unk10E = randRange(10) + 10;
    }
    obj->unkE2--;
    if (D_801F7D50.unk0 == NULL) {
        obj->unkE2 = 1;
    }
    if (obj->unkE2 < 0) {
        target = (Vec3s *)D_801F7D50.unk0->vals;
        obj->unkE2 = randRange(10) + 10;
        tmp = angleXZ(target, (Vec3s *)obj);
        tmp = (s16)((tmp - (obj->yaw + obj->unk104)) << 4) >> 4;
        if (ABS(tmp) < obj->unk10A && (s16)func_80042DD0(obj, target, 0) != 0) {
            obj->unkE4 = -1;
            gCurTask->func = func_8004566C;
        }
    }
    func_80031200((Unk80031200 *)obj);
    func_8003146C((Unk8003146C *)obj);
    obj->unk2 = func_80023E80(obj, &tmp, &tmp);
    func_80031320((Unk80045164 *)obj);
    if (obj->unk158 == 0 && (s16)func_8004BF0C((Vec3s *)obj) != 0) {
        if ((s16)randRange(2) != 0) {
            tmp = 0x2A;
        } else {
            tmp = 0x2B;
        }
        setAnim(obj->unk64, tmp, 0, 0x52, 8);
        gCurTask->saved = gCurTask->func;
        gCurTask->func = func_8004BFB8;
        return;
    }
    func_80049064((Unk80045164 *)obj, -1);
}

typedef struct {
    s16 timer;
    u8 pad2[0xE];
    s16 angle;
    s16 state;
    u8 pad14[0x2A];
    s16 heading;
} Unk800487B4_Sub;

typedef struct {
    Vec3s pos;
    u8 pad6[0xC];
    s16 rotY;
    u8 pad14[0x14];
    s16 unk28;
    u8 pad2A[0x3A];
    Anim anim;
    u8 pad84[0x5E];
    s16 unkE2;
    u8 padE4[0x20];
    s16 unk104;
    s16 unk106;
    s16 unk108;
    u8 pad10A[2];
    s16 unk10C;
    s16 unk10E;
    u8 pad110[4];
    union {
        Unk800487B4_Sub sub;
        u8 bytes[16];
    } u;
    u8 pad154[4];
    s16 unk158;
} Unk800487B4;

void func_800487B4(void) {
    Unk800487B4 *obj = (Unk800487B4 *)gCurTask->vals;
    SVECTOR *pts = (SVECTOR *)D_801F7D70->unk1C;
    Unk800487B4_Sub *sub;
    s16 tmp;

    func_8003E384((Unk80045164 *)obj);
    func_8002A270(&obj->pos, 4);
    func_80031200((Unk80031200 *)obj);
    func_8003146C((Unk8003146C *)obj);
    obj->pos.y = func_80023E80(obj, &tmp, &tmp);
    func_80031320((Unk80045164 *)obj);
    sub = &obj->u.sub;
    if (obj->unk158 == 0 && (s16)func_8004BF0C(&obj->pos) != 0) {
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
        obj->unk104 = 0;
        obj->unkE2 = 5;
        obj->unk106 = 0;
        obj->unk108 = 100;
        obj->anim.unk1C = obj->unk104;
        sub->state = 1;
        gCurTask->func = func_800487B4;
        gCurTask->saved = gCurTask->func;
        gCurTask->func = func_80044E9C;
        return;
    }
    switch (sub->state) {
    case 0:
        if (obj->unk108 != 0) {
            obj->unk108--;
        } else {
            if (obj->unk104 != obj->unk106) {
                obj->unk104 = stepTowards(obj->unk104, obj->unk106, 0x40);
            } else {
                obj->unk106 = (randRange(3) - 1) << 10;
                obj->unk108 = randRange(16) + 16;
            }
            obj->anim.unk1C = obj->unk104;
        }
        if (obj->unk10E == 0) {
            tmp = func_80056B8C(&obj->pos, obj->unk10C);
            if (tmp != -1) {
                obj->unk10E = 100;
                sub->angle = angleXZ((Vec3s *)&pts[tmp], &obj->pos);
                sub->state = 2;
                obj->unk104 = 0;
                obj->unk106 = 0;
                obj->unk108 = 32;
                obj->anim.unk1C = obj->unk104;
            } else if (obj->rotY != sub->heading) {
                sub->state = 1;
            }
        }
        break;
    case 1:
        obj->rotY = stepAngleTowards(obj->rotY, sub->heading, 0x40);
        if (obj->rotY == sub->heading) {
            sub->state = 0;
        }
        break;
    case 2:
        obj->rotY = stepAngleTowards(obj->rotY, sub->angle, 0x80);
        if (obj->rotY == sub->angle) {
            sub->state = 0;
        }
        break;
    }
    if (obj->unk10E != 0) {
        obj->unk10E--;
    } else {
        obj->unk10E = randRange(4);
    }
    if (sub->timer != 0) {
        sub->timer--;
    } else {
        obj->unk28 = 7;
        for (tmp = 0; tmp < 16; tmp++) {
            obj->u.bytes[tmp] = 0;
        }
        obj->unk104 = 0;
        obj->anim.unk1C = 0;
        gCurTask->func = func_80046030;
    }
    func_80049064((Unk80045164 *)obj, -1);
    func_80049744((Obj80047314 *)obj);
}

void func_80048B50(void) {
    Obj80047314 *obj = (Obj80047314 *)gCurTask->vals;

    obj->unk126 = 0;
    obj->unk152 = obj->yaw;
    obj->unk114 *= 30;
    obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
    obj->unkE2 = randRange(0x14) + 0x14;
    obj->unkE4 = 0;
    gCurTask->func = func_800487B4;
}

s16 func_80048BD4(Unk80045164 *obj) {
    Vec3s out;
    s32 params[6];
    SVECTOR unused;
    Vec3s *target;
    s16 angle;

    if (obj->fireDelay != 0) {
        return 0;
    }
    if (D_801F7D50.unk0 == NULL) {
        angle = 0;
    } else {
        target = (Vec3s *)D_801F7D50.unk0->vals;
        D_800A34B4.vx = target->x;
        D_800A34B4.vy = target->y;
        D_800A34B4.vz = target->z;
        func_80028E14((Vec3s *)&D_800A34B4, &obj->pos, &out);
        angle = -out.x;
    }
    obj->unk156 = -1;
    switch (obj->unkF4) {
    case 1:
        params[0] = 6;
        params[1] = func_80050974((SVECTOR *)obj, 0x3FFF);
        params[2] = func_800508F0((SVECTOR *)obj) * 4;
        params[3] = 0x400;
        params[4] = 0;
        params[5] = 0;
        func_8004FB78(params);
        func_80056ADC((SVECTOR *)obj, 0x800);
        func_800369FC((Unk800369FC *)obj, 1, 0, 0, angle);
        return -1;
    case 3:
        params[0] = 8;
        params[1] = func_80050974((SVECTOR *)obj, 0x3FFF);
        params[2] = func_800508F0((SVECTOR *)obj) * 4;
        params[3] = 0x400;
        params[4] = 0;
        params[5] = 0;
        func_8004FB78(params);
        func_80056ADC((SVECTOR *)obj, 0xA00);
        func_800369FC((Unk800369FC *)obj, 1, 0, 0, angle);
        obj->fireDelay = 1;
        return -1;
    case 2:
        params[0] = 7;
        params[1] = func_80050974((SVECTOR *)obj, 0x3FFF);
        params[2] = func_800508F0((SVECTOR *)obj) * 4;
        params[3] = 0x400;
        params[4] = 0;
        params[5] = 0;
        func_8004FB78(params);
        func_80056ADC((SVECTOR *)obj, 0xA00);
        func_800369FC((Unk800369FC *)obj, 1, 0x40, 0, angle);
        func_800369FC((Unk800369FC *)obj, 1, 0x40, 0, angle);
        func_800369FC((Unk800369FC *)obj, 1, 0x40, 0, angle);
        func_800369FC((Unk800369FC *)obj, 1, 0x40, 0, angle);
        func_800369FC((Unk800369FC *)obj, 1, 0x40, 0, angle);
        func_800369FC((Unk800369FC *)obj, 1, 0x40, 0, angle);
        func_800369FC((Unk800369FC *)obj, 1, 0x40, 0, angle);
        func_800369FC((Unk800369FC *)obj, 1, 0x40, 0, angle);
        obj->fireDelay = 10;
        return -1;
    case 4:
        params[0] = 9;
        params[1] = func_80050974((SVECTOR *)obj, 0x3FFF);
        params[2] = func_800508F0((SVECTOR *)obj) * 4;
        params[3] = 0x400;
        params[4] = 0;
        params[5] = 0;
        func_8004FB78(params);
        func_80056ADC((SVECTOR *)obj, 0xC00);
        func_800369FC((Unk800369FC *)obj, 2, 0, 0, angle);
        obj->fireDelay = 2;
        return -1;
    case 5:
        params[0] = 7;
        params[1] = func_80050974((SVECTOR *)obj, 0x3FFF);
        params[2] = func_800508F0((SVECTOR *)obj) * 4;
        params[3] = 0x400;
        params[4] = 0;
        params[5] = 0;
        func_8004FB78(params);
        func_80056ADC((SVECTOR *)obj, 0xC00);
        func_800369FC((Unk800369FC *)obj, 3, 0, -1, angle);
        obj->fireDelay = 30;
        return -1;
    case 6:
        params[0] = 10;
        params[1] = func_80050974((SVECTOR *)obj, 0x3FFF);
        params[2] = func_800508F0((SVECTOR *)obj) * 4;
        params[3] = 0x400;
        params[4] = 0;
        params[5] = 0;
        func_8004FB78(params);
        func_80056ADC((SVECTOR *)obj, 0xE00);
        func_800369FC((Unk800369FC *)obj, 3, 0, 0, angle);
        obj->fireDelay = 4;
        return -1;
    }
    return -1;
}

void func_80049064(Unk80045164 *obj, s16 flag) {
    s16 hit = obj->unk94.f2A;
    void (*prev)(void);

    if (hit == 0) {
        return;
    }
    if (hit < 0) {
        obj->unk158 = 200;
        if (flag != 0) {
            obj->unk94.f2A = 0;
            prev = gCurTask->func;
            gCurTask->func = func_8003B850;
            gCurTask->saved = prev;
            return;
        }
    } else {
        obj->health -= hit;
        if (obj->health <= 0) {
            if (D_800A7A20[obj->unkCA].id == D_800A336C) {
                func_80049820(5000);
            } else {
                func_80049820(5);
            }
            D_800A61B0[2] = -1;
            gCurTask->func = func_80039858;
            return;
        }
        if (obj->unk158 != 0) {
            obj->unk158 = 0;
        }
    }
    obj->unk94.f2A = 0;
}

void func_8004916C(Unk80045164 *obj, s32 dist) {
    s16 prev;

    if (obj->unkEA != 0) {
        obj->unkEA--;
    }
    if ((dist > 0x600 && obj->unkEA == 0) || (obj->unkDA > obj->unk160 && obj->unkEA == 0)) {
        obj->unkEA = randRange(0x14) + 0x32;
        obj->unkD4 = 0;
        obj->unkDA = 0;
        obj->unk160 = randRange(0x14) + 0x5A;
        prev = obj->unkD6;
        obj->unkD6 = func_80039458(obj);
        obj->unkD8 = func_80043770(obj->unkD6, func_80043CC4(obj->unkD6));
        if (prev == obj->unk162 && obj->unkD6 == prev) {
            if (++obj->unkE8 >= 2) {
                setAnim(&obj->anim, D_8007C550[obj->unkF4], 0, 0x52, 8);
                obj->unkE8 = randRange(0x3C) + 0xF;
                obj->unk94.f18 = 100;
                gCurTask->saved = gCurTask->func;
                gCurTask->func = func_800495F8;
                return;
            }
        }
        obj->unk162 = prev;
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

typedef struct {
    Vec3s pos;
    u8 pad6[0xC];
    u16 unk12;
    u8 pad14[0x14];
    s16 unk28;
    u8 pad2A[0xB8];
    s16 unkE2;
    s16 unkE4;
    u8 padE6[0x1E];
    u16 unk104;
    u8 pad106[4];
    s16 unk10A;
    u8 pad10C[0x1C];
    s16 unk128;
    u8 pad12A[0x2A];
    s16 unk154;
} Unk800493D0;

s32 func_800493D0(Unk800493D0 *obj) {
    Vec3s *target;
    s32 angle;

    if (D_801F7D50.unk0 != NULL) {
        target = (Vec3s *)D_801F7D50.unk0->vals;
        if (--obj->unkE2 >= 0) {
            return 0;
        }
        obj->unkE2 = randRange(10) + 10;
        if (obj->unk154 != 0 && obj->unk28 != 0x12) {
            return 0;
        }
        if (obj->unk28 == 0x12) {
            target = (Vec3s *)D_801C08F8[obj->unk128];
        }
        angle = (angleXZ(target, &obj->pos) - (obj->unk12 + obj->unk104)) << 20 >> 20;
        if (ABS(angle) < obj->unk10A) {
            if (func_80042DD0(obj, target, 0) == 0) {
                return 0;
            }
            func_800492F8((SVECTOR *)obj);
            obj->unkE4 = -1;
            gCurTask->func = func_8004566C;
            return -1;
        }
    }
    return 0;
}

typedef struct {
    Unk80043930 pos;
    u8 pad6[0x5C];
    s16 unk62;
} Unk80049510;

s32 func_80049510(Unk80049510 *self) {
    Unk80041178List *list = D_801F7D28->list;
    Unk80043930 *ref;
    Unk80041178 *obj;
    s16 i;

    if (D_801F7D50.unk0 == NULL) {
        return 0;
    }
    ref = (Unk80043930 *)D_801F7D50.unk0->vals;
    distanceXZ((Vec3s *)ref, (Vec3s *)self);
    for (i = 0; i < list->count; i++) {
        obj = list->entries[i].obj;
        if (((u8 *)obj)[0x37] != self->unk62 && func_80043930(&self->pos, ref, (Unk80043930 *)obj) < 0x400) {
            return -1;
        }
    }
    return 0;
}

void func_800495F8(void) {
    Unk80045164 *obj = (Unk80045164 *)gCurTask->vals;
    Anim *anim;
    s32 tmp;

    func_8003E384(obj);
    obj->pos.y = func_80023E80(obj, &tmp, &tmp);
    func_80031200((Unk80031200 *)obj);
    func_8003146C((Unk8003146C *)obj);
    obj->pos.y = func_80023E80(obj, &tmp, &tmp);
    func_8002A270(&obj->pos, obj->unk28 != 4 ? 4 : 0);
    anim = &obj->anim;
    advanceAnim(anim);
    func_80031320(obj);
    if (obj->unk158 == 0 && (s16)func_8004BF0C(&obj->pos) != 0) {
        obj->unkE8 = 0;
        setAnim(anim, D_8007C560[obj->unkF4], 0, 0x52, 8);
        obj->unk94.f18 = 200;
        gCurTask->func = gCurTask->saved;
    } else if (obj->unk94.f2A != 0) {
        obj->unkE8 = 0;
        setAnim(&obj->anim, D_8007C560[obj->unkF4], 0, 0x52, 8);
        obj->unk94.f18 = 200;
        gCurTask->func = gCurTask->saved;
    } else if (--obj->unkE8 == 0) {
        setAnim(&obj->anim, D_8007C560[obj->unkF4], 0, 0x52, 8);
        obj->unk94.f18 = 200;
        gCurTask->func = gCurTask->saved;
    }
}

void func_80049744(Obj80047314 *obj) {
    if (D_800A3274 >= 600) {
        obj->unk28 = 2;
        obj->unk114 = 0x7D00;
        obj->unk116 = 0;
        obj->unk118 = 0;
        if ((u16)obj->unk66 != (u16)D_8007C560[obj->unkF4]) {
            setAnim(obj->unk64, D_8007C560[obj->unkF4], 0, 0x52, 8);
        }
        obj->unkDC = randomPathNode(obj->unkD6);
        obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
        obj->unkE2 = randRange(0x14) + 0x14;
        obj->unkE4 = 0;
        obj->unk104 = 0;
        obj->unk80 = 0;
        gCurTask->func = func_80047F7C;
    }
}

void func_80049820(u32 arg0) {
    D_801D2068.pendingScore += arg0;
}
