#include "common.h"
#include "psyq/libgte.h"
#include "dh1/object.h"
#include "dh1/state.h"
#include "dh1/world.h"
#include "dh1/actor/character.h"
#include "dh1/actor/enemy.h"
#include "dh1/actor/hostage.h"
#include "dh1/actor/spawn.h"
#include "dh1/engine/task.h"
#include "dh1/gfx/model.h"
#include "dh1/level/collision.h"
#include "dh1/level/level_load.h"
#include "dh1/level/path.h"
#include "dh1/ui/text.h"

extern s16 D_800A31D4;
void func_800391E0(s16 i);

void func_800390B8(void) {
    s16 i;
    s16 j;
    PathNode *node;
    u8 unused[16];

    D_800A3464 = 0;
    for (i = 0; i < D_800A31DC; i++) {
        node = &D_800A3084[i];
        if (node->type != 0) {
            D_800A7F98[node->id] = i;
            D_800A3464++;
        }
        func_800391E0(i);
        for (j = 0; j < D_800A31DC; j++) {
            D_800A340C[j * 256 + i] = D_800A3084[j].from;
        }
    }
}

typedef struct {
    s16 node;
    s16 dist;
} PathStep;
extern PathStep D_801FB9C8[];

void func_800391E0(s16 start) {
    volatile s16 count;
    PathStep *queue;
    s32 i;
    s32 head;
    s32 tail;
    s32 cur;
    s32 dist;
    s32 next;
    s16 found;

    queue = D_801FB9C8;
    D_800A31D4++;
    for (i = 0; i < D_800A31DC; i++) {
        queue[i].node = -1;
        queue[i].dist = -1;
    }
    queue[0].node = start;
    queue[0].dist = 1;
    count = D_800A31DC;
    D_800A3084[start].from = start;
    D_800A3084[start].mark = D_800A31D4;
    D_800A3084[start].dist = 1;
    head = 0;
    tail = 1;
    while (tail + 1 < count) {
        for (i = head; i < tail; i++) {
            cur = queue[i].node;
            dist = queue[i].dist;
            found = 0;
            head++;
            next = D_800A3084[cur].links[0];
            if (next != -1 && D_800A3084[next].mark != D_800A31D4) {
                D_800A3084[next].mark = D_800A31D4;
                D_800A3084[next].from = cur;
                D_800A3084[next].dist = dist + 1;
                queue[tail].node = next;
                queue[tail].dist = dist + 1;
                found = -1;
                tail++;
            }
            next = D_800A3084[cur].links[1];
            if (next != -1 && D_800A3084[next].mark != D_800A31D4) {
                D_800A3084[next].mark = D_800A31D4;
                D_800A3084[next].from = cur;
                D_800A3084[next].dist = dist + 1;
                queue[tail].node = next;
                queue[tail].dist = dist + 1;
                found = -1;
                tail++;
            }
            next = D_800A3084[cur].links[2];
            if (next != -1 && D_800A3084[next].mark != D_800A31D4) {
                D_800A3084[next].mark = D_800A31D4;
                D_800A3084[next].from = cur;
                D_800A3084[next].dist = dist + 1;
                queue[tail].node = next;
                queue[tail].dist = dist + 1;
                found = -1;
                tail++;
            }
            next = D_800A3084[cur].links[3];
            if (next != -1 && D_800A3084[next].mark != D_800A31D4) {
                D_800A3084[next].mark = D_800A31D4;
                D_800A3084[next].from = cur;
                D_800A3084[next].dist = dist + 1;
                queue[tail].node = next;
                queue[tail].dist = dist + 1;
                found = -1;
                tail++;
            }
            if (!found) {
                count--;
            }
        }
    }
}

s16 func_80039458(Actor *obj) {
    SVECTOR *p = &obj->pos;
    s16 x = (p->vx >> 9) + D_800A79F0.x;
    s16 z = (p->vz >> 9) + D_800A79F0.z;

    return D_800A31B4[z * 64 + x];
}

s16 func_800394B8(SVECTOR *p) {
    s16 x = (p->vx >> 9) + D_800A79F0.x;
    s16 z = (p->vz >> 9) + D_800A79F0.z;

    return D_800A31B4[z * 64 + x];
}

void func_80039518(Actor *obj) {
    SVECTOR unused[2];

    func_80023C7C(&obj->rot, &D_801FB868);
    ApplyMatrix(&D_801FB868, &obj->localVel, &obj->vel);
}

void func_8003955C(Actor *obj) {
    obj->anim.speed = 0xA4;
    advanceAnim(&obj->anim);
}

void func_80039584(Actor *obj) {
    func_80031200(obj);
    advanceAnim(&obj->anim);
    func_8003146C(obj);
    func_80031320(obj);
}

s16 func_800395C0(s16 from, s16 to) {
    s16 d = to - from;
    s32 step;

    if (d == 0) {
        return 0;
    }
    step = d >> 2;
    if (step == 0) {
        if (d > 0) {
            return 1;
        }
        return -1;
    }
    if (step > 0x48) {
        return 0x48;
    }
    if (step < -0x48) {
        return -0x48;
    }
    return step;
}

void func_8003961C(void) {
    Actor *obj = (Actor *)gCurTask->vals;
    s16 time;
    s16 done;

    func_80031320(obj);
    time = obj->anim.time;
    done = advanceAnim(&obj->anim);
    obj->pathPos++;
    if (obj->plan.dead.spinTimer != 0) {
        obj->rot.vy += 0x80;
        obj->pos.vy += 0x40;
        if (done) {
            obj->anim.time = time;
            done = 0;
        }
        obj->plan.dead.spinTimer--;
        if (obj->plan.dead.spinTimer == 0) {
            func_8003D8EC(obj, -1);
            ((s32 *)gCurTask->vals)[2] = 5;
            gCurTask->func = func_8003BAD8;
        }
    }
    if (obj->pathPos < 10) {
        obj->box.x = obj->pos.vx;
        obj->box.y = obj->pos.vy;
        obj->box.z = obj->pos.vz;
        func_80041104(obj);
    }
    if (done) {
        obj->anim.time = time;
        func_8003D8EC(obj, -1);
        func_8003BE8C(obj);
        ((s32 *)gCurTask->vals)[2] = 5;
        gCurTask->func = func_8003BAD8;
    }
}

void func_80039778(SVECTOR *pos, SVECTOR *rot, void *model, s16 kind) {
    struct Task *task = createTask(func_80039858, 1, sizeof(Actor));
    Actor *data;

    if (task != NULL) {
        data = (Actor *)task->vals;
        data->pos.vx = pos->vx;
        data->pos.vy = pos->vy;
        data->pos.vz = pos->vz;
        data->rot.vx = rot->vx;
        data->rot.vy = rot->vy;
        data->rot.vz = rot->vz;
        data->kind = kind;
        data->drop = 0;
        data->weapon = 0;
        data->box.w = 200;
        data->box.h = 0x400;
        data->box.d = 200;
        func_80024A2C((Anim *)model, &data->anim);
        data->slot = -1;
    }
}
