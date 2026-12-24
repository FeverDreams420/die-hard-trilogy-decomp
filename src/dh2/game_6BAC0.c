#include "common.h"
#include "task.h"
#include "dh2/dh2.h"
#include "dh2/unk_801F7548.h"
#include "dh2/game_types.h"
#include "dh2/game.h"

extern Unk8003BA6C_Task *func_8007307C(void (*fn)(), s16 flags, s16 size);

INCLUDE_ASM("asm/dh2/nonmatchings/game_6BAC0", func_8006BAC0);

INCLUDE_ASM("asm/dh2/nonmatchings/game_6BAC0", func_8006BC98);

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
} Unk8006C1B4;

void func_8006BC98(void);

void func_8006C1B4(void) {
    Unk801F7548 *src = (Unk801F7548 *)D_801F7540[2]->vals;
    struct Task *t;
    Unk8006C1B4 *p;

    if (D_801F7540[2] != NULL) {
        t = func_8007307C(func_8006BC98, 0x10, 0xA);
        if (t != NULL) {
            p = (Unk8006C1B4 *)t->vals;
            p->unk0 = 0;
            p->unk2 = 0x80;
            p->unk4 = 0;
            p->unk6 = src->unk378.vx;
            p->unk8 = src->unk378.vy;
            if (p->unk6 > D_800B70E8 || p->unk6 < 0 || p->unk8 < 0 || p->unk8 > D_800B71C8) {
                p->unk6 = D_800B70E8 >> 1;
                p->unk8 = D_800B71C8 >> 1;
            }
        }
    }
}
