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
    Vec3s *player;
    Unk80045164 *a;
    Unk80045164 *b;
    s16 i;
    s16 j;
    s32 dist;

    if (D_801F7D50.unk0 == NULL) {
        return;
    }
    player = (Vec3s *)D_801F7D50.unk0->vals;
    for (i = 0; i < 0x80; i++) {
        a = D_801FBDC8[i];
        if (a == NULL) {
            continue;
        }
        if (a->unk28 == 0 || a->unk28 == 4 || (a->unk154 != 0 && a->unk28 != 0x12)) {
        hide:
            a->unk15C = 0;
        } else {
            dist = distanceXZ(player, &a->pos);
            a->unk15C = -1;
            for (j = 0; j < 0x80; j++) {
                b = D_801FBDC8[j];
                if (b == NULL || j == i) {
                    continue;
                }
                if (b->unk28 == 0 || b->unk28 == 4) {
                    continue;
                }
                if (distanceXZ(&b->pos, player) < dist && distanceXZ(&b->pos, &a->pos) <= dist) {
                    if (func_80043930((Unk80043930 *)a, (Unk80043930 *)player, (Unk80043930 *)b) < 0x400) {
                        goto hide;
                    }
                }
            }
        }
    }
}
