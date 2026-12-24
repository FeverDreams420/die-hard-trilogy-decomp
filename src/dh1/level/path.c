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

extern s16 gPathMark;
void searchPaths(s16 i);

void buildPathTable(void) {
    s16 i;
    s16 j;
    PathNode *node;
    u8 unused[16];

    gSpecialNodeCount = 0;
    for (i = 0; i < gPathNodeCount; i++) {
        node = &gPathNodes[i];
        if (node->type != 0) {
            gSpecialNodes[node->id] = i;
            gSpecialNodeCount++;
        }
        searchPaths(i);
        for (j = 0; j < gPathNodeCount; j++) {
            gPathTable[j * 256 + i] = gPathNodes[j].from;
        }
    }
}

typedef struct {
    s16 node;
    s16 dist;
} PathStep;
extern PathStep gPathQueue[];

void searchPaths(s16 start) {
    volatile s16 count;
    PathStep *queue;
    s32 i;
    s32 head;
    s32 tail;
    s32 cur;
    s32 dist;
    s32 next;
    s16 found;

    queue = gPathQueue;
    gPathMark++;
    for (i = 0; i < gPathNodeCount; i++) {
        queue[i].node = -1;
        queue[i].dist = -1;
    }
    queue[0].node = start;
    queue[0].dist = 1;
    count = gPathNodeCount;
    gPathNodes[start].from = start;
    gPathNodes[start].mark = gPathMark;
    gPathNodes[start].dist = 1;
    head = 0;
    tail = 1;
    while (tail + 1 < count) {
        for (i = head; i < tail; i++) {
            cur = queue[i].node;
            dist = queue[i].dist;
            found = 0;
            head++;
            next = gPathNodes[cur].links[0];
            if (next != -1 && gPathNodes[next].mark != gPathMark) {
                gPathNodes[next].mark = gPathMark;
                gPathNodes[next].from = cur;
                gPathNodes[next].dist = dist + 1;
                queue[tail].node = next;
                queue[tail].dist = dist + 1;
                found = -1;
                tail++;
            }
            next = gPathNodes[cur].links[1];
            if (next != -1 && gPathNodes[next].mark != gPathMark) {
                gPathNodes[next].mark = gPathMark;
                gPathNodes[next].from = cur;
                gPathNodes[next].dist = dist + 1;
                queue[tail].node = next;
                queue[tail].dist = dist + 1;
                found = -1;
                tail++;
            }
            next = gPathNodes[cur].links[2];
            if (next != -1 && gPathNodes[next].mark != gPathMark) {
                gPathNodes[next].mark = gPathMark;
                gPathNodes[next].from = cur;
                gPathNodes[next].dist = dist + 1;
                queue[tail].node = next;
                queue[tail].dist = dist + 1;
                found = -1;
                tail++;
            }
            next = gPathNodes[cur].links[3];
            if (next != -1 && gPathNodes[next].mark != gPathMark) {
                gPathNodes[next].mark = gPathMark;
                gPathNodes[next].from = cur;
                gPathNodes[next].dist = dist + 1;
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

s16 getActorNode(Actor *obj) {
    SVECTOR *p = &obj->pos;
    s16 x = (p->vx >> 9) + gGrid.x;
    s16 z = (p->vz >> 9) + gGrid.z;

    return gCellNodes[z * 64 + x];
}

s16 getNodeAt(SVECTOR *p) {
    s16 x = (p->vx >> 9) + gGrid.x;
    s16 z = (p->vz >> 9) + gGrid.z;

    return gCellNodes[z * 64 + x];
}

void updateVelocity(Actor *obj) {
    SVECTOR unused[2];

    rotMatrixXYZ(&obj->rot, &gTempMatrix);
    ApplyMatrix(&gTempMatrix, &obj->localVel, &obj->vel);
}

void advanceAnimFixed(Actor *obj) {
    obj->anim.speed = 0xA4;
    advanceAnim(&obj->anim);
}

void updateActor(Actor *obj) {
    updateActorCell(obj);
    advanceAnim(&obj->anim);
    collideActor(obj);
    drawActor(obj);
}

s16 easeStep(s16 from, s16 to) {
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

void deathTask(void) {
    Actor *obj = (Actor *)gCurTask->vals;
    s16 time;
    s16 done;

    drawActor(obj);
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
            removeActor(obj, -1);
            ((s32 *)gCurTask->vals)[2] = 5;
            gCurTask->func = delayedRemoveTask;
        }
    }
    if (obj->pathPos < 10) {
        obj->box.x = obj->pos.vx;
        obj->box.y = obj->pos.vy;
        obj->box.z = obj->pos.vz;
        addActorCollider(obj);
    }
    if (done) {
        obj->anim.time = time;
        removeActor(obj, -1);
        addBody(obj);
        ((s32 *)gCurTask->vals)[2] = 5;
        gCurTask->func = delayedRemoveTask;
    }
}

void createHostageLike(SVECTOR *pos, SVECTOR *rot, void *model, s16 kind) {
    struct Task *task = createTask(dieTask, 1, sizeof(Actor));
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
        copyAnim((Anim *)model, &data->anim);
        data->slot = -1;
    }
}
