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
s16 advanceAnim(Anim *anim);

void func_800390B8(void) {
    s16 i;
    s16 j;
    PathNode *node;
    u8 unused[16];

    D_800A3464 = 0;
    for (i = 0; i < D_800A31DC; i++) {
        node = &D_800A3084[i];
        if (node->unk16 != 0) {
            D_800A7F98[node->unk18] = i;
            D_800A3464++;
        }
        func_800391E0(i);
        for (j = 0; j < D_800A31DC; j++) {
            D_800A340C[j * 256 + i] = D_800A3084[j].unk1C;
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
    D_800A3084[start].unk1C = start;
    D_800A3084[start].unk1A = D_800A31D4;
    D_800A3084[start].unk4 = 1;
    head = 0;
    tail = 1;
    while (tail + 1 < count) {
        for (i = head; i < tail; i++) {
            cur = queue[i].node;
            dist = queue[i].dist;
            found = 0;
            head++;
            next = D_800A3084[cur].links[0];
            if (next != -1 && D_800A3084[next].unk1A != D_800A31D4) {
                D_800A3084[next].unk1A = D_800A31D4;
                D_800A3084[next].unk1C = cur;
                D_800A3084[next].unk4 = dist + 1;
                queue[tail].node = next;
                queue[tail].dist = dist + 1;
                found = -1;
                tail++;
            }
            next = D_800A3084[cur].links[1];
            if (next != -1 && D_800A3084[next].unk1A != D_800A31D4) {
                D_800A3084[next].unk1A = D_800A31D4;
                D_800A3084[next].unk1C = cur;
                D_800A3084[next].unk4 = dist + 1;
                queue[tail].node = next;
                queue[tail].dist = dist + 1;
                found = -1;
                tail++;
            }
            next = D_800A3084[cur].links[2];
            if (next != -1 && D_800A3084[next].unk1A != D_800A31D4) {
                D_800A3084[next].unk1A = D_800A31D4;
                D_800A3084[next].unk1C = cur;
                D_800A3084[next].unk4 = dist + 1;
                queue[tail].node = next;
                queue[tail].dist = dist + 1;
                found = -1;
                tail++;
            }
            next = D_800A3084[cur].links[3];
            if (next != -1 && D_800A3084[next].unk1A != D_800A31D4) {
                D_800A3084[next].unk1A = D_800A31D4;
                D_800A3084[next].unk1C = cur;
                D_800A3084[next].unk4 = dist + 1;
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

s16 func_80039458(Unk80045164 *obj) {
    SVECTOR *p = (SVECTOR *)obj;
    s16 x = (p->vx >> 9) + D_800A79F0.x;
    s16 z = (p->vz >> 9) + D_800A79F0.z;

    return D_800A31B4[z * 64 + x];
}

s16 func_800394B8(SVECTOR *p) {
    s16 x = (p->vx >> 9) + D_800A79F0.x;
    s16 z = (p->vz >> 9) + D_800A79F0.z;

    return D_800A31B4[z * 64 + x];
}

void func_80039518(Unk80045EF4 *obj) {
    SVECTOR unused[2];

    func_80023C7C((SVECTOR *)&obj->padE[2], &D_801FB868);
    ApplyMatrix(&D_801FB868, (SVECTOR *)&obj->unk4C, (VECTOR *)&obj->unk3C);
}

void func_8003955C(Unk80045164 *obj) {
    obj->anim.speed = 0xA4;
    advanceAnim(&obj->anim);
}

void func_80039584(Unk80045164 *obj) {
    func_80031200((Unk80031200 *)obj);
    advanceAnim(&obj->anim);
    func_8003146C((Unk8003146C *)obj);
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
    Unk80045164 *obj = (Unk80045164 *)gCurTask->vals;
    s16 time;
    s16 done;

    func_80031320(obj);
    time = obj->anim.time;
    done = advanceAnim(&obj->anim);
    obj->unkD4++;
    if (obj->unk116 != 0) {
        obj->model.rot.vy += 0x80;
        obj->pos.y += 0x40;
        if (done) {
            obj->anim.time = time;
            done = 0;
        }
        obj->unk116--;
        if (obj->unk116 == 0) {
            func_8003D8EC(obj, -1);
            gCurTask->vals->vals[1] = 5;
            gCurTask->func = func_8003BAD8;
        }
    }
    if (obj->unkD4 < 10) {
        obj->unk94.x = obj->pos.x;
        obj->unk94.y = obj->pos.y;
        obj->unk94.z = obj->pos.z;
        func_80041104(obj);
    }
    if (done) {
        obj->anim.time = time;
        func_8003D8EC(obj, -1);
        func_8003BE8C(obj);
        gCurTask->vals->vals[1] = 5;
        gCurTask->func = func_8003BAD8;
    }
}

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u8 pad6[0xA];
    SVECTOR rot;
    u8 pad18[0x10];
    s16 unk28;
    u8 pad2A[0x38];
    s16 unk62;
    u8 unk64[0x48];
    s32 unkAC;
    s32 unkB0;
    s32 unkB4;
    u8 padB8[0x3C];
    s16 unkF4;
    u8 padF6[0xC];
    s16 unk102;
    u8 pad104[0x60];
} Unk80039778;

void func_80039778(SVECTOR *pos, SVECTOR *rot, void *model, s16 kind) {
    Unk8003BA6C_Task *task = createTask(func_80039858, 1, sizeof(Unk80039778));
    Unk80039778 *data;

    if (task != NULL) {
        data = (Unk80039778 *)task->data;
        data->x = pos->vx;
        data->y = pos->vy;
        data->z = pos->vz;
        data->rot.vx = rot->vx;
        data->rot.vy = rot->vy;
        data->rot.vz = rot->vz;
        data->unk28 = kind;
        data->unk102 = 0;
        data->unkF4 = 0;
        data->unkAC = 200;
        data->unkB0 = 0x400;
        data->unkB4 = 200;
        func_80024A2C((Obj80024D00 *)model, (Obj80024D00 *)data->unk64);
        data->unk62 = -1;
    }
}
