#include "common.h"
#include "dh1/object.h"
#include "dh1/vec.h"
#include "dh1/actor/enemy.h"
#include "dh1/actor/line_of_sight.h"
#include "dh1/actor/spawn.h"
#include "dh1/engine/task.h"
#include "dh1/object/level_object.h"
#include "dh1/ui/radar.h"

void func_8006AB6C(void);

void func_8006AB40(void) {
    createTask(func_8006AB6C, 1, 0);
}

void func_8006AB6C(void) {
    SVECTOR *player;
    Actor *a;
    Actor *b;
    s16 i;
    s16 j;
    s32 dist;

    if (D_801F7D50.task == NULL) {
        return;
    }
    player = (SVECTOR *)D_801F7D50.task->vals;
    for (i = 0; i < 0x80; i++) {
        a = D_801FBDC8[i];
        if (a == NULL) {
            continue;
        }
        if (a->kind == 0 || a->kind == 4 || (a->hidden != 0 && a->kind != 0x12)) {
        hide:
            a->clearShot = 0;
        } else {
            dist = distanceXZ(player, &a->pos);
            a->clearShot = -1;
            for (j = 0; j < 0x80; j++) {
                b = D_801FBDC8[j];
                if (b == NULL || j == i) {
                    continue;
                }
                if (b->kind == 0 || b->kind == 4) {
                    continue;
                }
                if (distanceXZ(&b->pos, player) < dist && distanceXZ(&b->pos, &a->pos) <= dist) {
                    if (func_80043930(&a->pos, player, &b->pos) < 0x400) {
                        goto hide;
                    }
                }
            }
        }
    }
}
