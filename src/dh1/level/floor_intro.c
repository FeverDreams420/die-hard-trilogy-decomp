#include "common.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "dh1/psyq.h"
#include "dh1/vec.h"
#include "dh1/actor/enemy.h"
#include "dh1/effect/effect.h"
#include "dh1/engine/task.h"
#include "dh1/gfx/camera.h"
#include "dh1/gfx/draw.h"
#include "dh1/gfx/model.h"
#include "dh1/level/floor_intro.h"
#include "dh1/main.h"
#include "dh1/object/scenery.h"
#include "dh1/ui/name_entry.h"
#include "dh1/ui/radar.h"
#include "dh1/ui/text.h"
#include "dh1/ui/title.h"

extern u16 D_80080B8C[];
extern void (*D_80080BB8[])(u8 *item, u8 c);
extern void (*D_80080C38[])(u8 *item, u8 c);
void func_80040620();

INCLUDE_DATA("asm/dh1/nonmatchings/level/floor_intro", D_80080B8C);

INCLUDE_DATA("asm/dh1/nonmatchings/level/floor_intro", D_80080BB8);

INCLUDE_DATA("asm/dh1/nonmatchings/level/floor_intro", D_80080C38);
extern int lerp12(s32 a, s32 b, s32 t);

typedef struct {
    SVECTOR pos;
    SVECTOR rot;
    SVECTOR unk10;
    VECTOR scale;
    s16 unk28;
    s16 unk2A;
    s16 unk2C;
    s16 unk2E;
    s16 unk30;
    s16 unk32;
    s16 unk34;
    s16 unk36;
} Unk800403C8;

void func_800403C8(void) {
    Unk800403C8 *d = (Unk800403C8 *)createTask(func_80040620, 2, 0x38)->data;

    d->pos.vx = 0;
    d->pos.vy = 0x56;
    d->pos.vz = 0;
    d->rot.vx = 0;
    d->rot.vy = 0;
    d->rot.vz = 0;
    d->unk10.vx = 0;
    d->unk10.vy = 0;
    d->unk10.vz = 0;
    d->scale.vx = 0x2000;
    d->scale.vy = 0x2000;
    d->scale.vz = 0x2000;
    d->unk30 = 0;
    d->unk32 = 0;
    d->unk34 = 0;
    if (D_800A307C == 0) {
        d->unk28 = 10;
    } else {
        d->unk28 = D_8007C268[D_800A307C - 1].unk0;
    }
    if (D_800A2F14 != 0) {
        d->unk2A = 21;
    } else {
        d->unk2A = D_8007C268[D_800A307C].unk0;
    }
    d->unk2C = 10;
    d->unk2E = 0;
    gCameraPos.vx = 0x800;
    gCameraPos.vy = 0x137C - D_80080B8C[d->unk2A] * 2;
    if (d->unk2A >= 10) {
        gCameraPos.vy = D_80080B8C[d->unk2A] * 2 - 0x800;
    } else {
        gCameraPos.vy = D_80080B8C[d->unk2A] * 2 + 0x800;
    }
    gCameraPos.vz = 0;
    D_800A34B4.vx = 0;
    D_800A34B4.vy = D_80080B8C[d->unk2A] * 2;
    D_800A34B4.vz = 0;
    func_80028E14((Vec3s *)&D_800A34B4, (Vec3s *)&gCameraPos, (Vec3s *)&D_800A3544);
    gCameraPos.vx = 0;
    gCameraPos.vz = -7000;
    D_800A2A20 = 0x1800;
    d->unk36 = D_800A3544.vx;
    gCameraRot.vx = 0;
    gCameraRot.vy = 0;
    gCameraRot.vz = 0;
    gCameraRot.vy = 0;
    gCameraRot.vz = 0;
    func_80021BE4();
    gCameraRot.vy = -gCameraRot.vy;
    gCameraRot.vz = -gCameraRot.vz;
}

typedef struct {
    SVECTOR pos;
    SVECTOR rot;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    u8 pad16[2];
    VECTOR scale;
    s16 floor;
    s16 target;
    s16 timer;
    s16 unk2E;
    s16 state;
    s16 unk32;
    s16 unk34;
    s16 unk36;
} Unk80040620;

void func_80040620(void) {
    Unk80040620 *obj = (Unk80040620 *)gCurTask->vals;
    u8 *item = D_800A3304 + 8;
    u32 *mode;
    u32 *ot;
    u32 flags;
    u32 t;
    s32 c;
    VECTOR v;
    SVECTOR sv;

    if (gCameraPos.vz > -0x800) {
        obj->unk32 = stepTowards(obj->unk32, 2, 1);
        gCameraPos.vx = gCameraPos.vz + 0x800;
    } else {
        obj->unk32 = stepTowards(obj->unk32, 0x40, 2);
    }
    gCameraPos.vz += obj->unk32;
    if (gCameraPos.vz >= 0) {
        gCameraPos.vz = 0;
    }
    switch (obj->state) {
    case 0:
        if (gCameraPos.vz >= -0xBFF) {
            obj->state++;
        }
        break;
    case 1:
        obj->unk12 = stepTowards(obj->unk12, 0x10, 2);
        obj->unk14 = stepTowards(obj->unk14, 8, 1);
        gCameraRot.vy += obj->unk12;
        gCameraRot.vz += obj->unk14;
        if (gCameraRot.vz > 0x200) {
            gCameraRot.vz = 0x200;
        }
        if (gCameraRot.vy >= 0x378) {
            obj->state++;
        }
        break;
    case 2:
        obj->unk10 += obj->unk34;
        gCameraRot.vx = lerp12(0, obj->unk36, obj->unk10);
        if (obj->unk10 < 0xC20) {
            obj->unk34 = stepTowards(obj->unk34, 0x40, 2);
        } else {
            obj->unk34 = stepTowards(obj->unk34, 0, 2);
        }
        if (obj->unk10 >= 0x1000) {
            obj->unk10 = 0x1000;
        }
        obj->unk14 = stepTowards(obj->unk14, -8, 1);
        gCameraRot.vz += obj->unk14;
        if (gCameraRot.vz < 0) {
            gCameraRot.vz = 0;
        }
        obj->unk12 = stepTowards(obj->unk12, 1, 1);
        gCameraRot.vy += obj->unk12;
        if (gCameraRot.vy >= 0x400) {
            obj->state++;
        }
        break;
    case 3:
        obj->unk14 = stepTowards(obj->unk14, -8, 1);
        gCameraRot.vz += obj->unk14;
        if (gCameraRot.vz < 0) {
            gCameraRot.vz = 0;
        }
        obj->rot.vy += obj->unk12;
        obj->unk12 = stepTowards(obj->unk12, 0x10, 1);
        obj->unk10 += obj->unk34;
        gCameraRot.vx = lerp12(0, obj->unk36, obj->unk10);
        if (obj->unk10 < 0xC20) {
            obj->unk34 = stepTowards(obj->unk34, 0x40, 2);
        } else {
            obj->unk34 = stepTowards(obj->unk34, 0, 2);
        }
        if (obj->unk10 >= 0x1000) {
            obj->state++;
        }
        break;
    case 4:
        obj->rot.vy += obj->unk12;
        obj->unk12 = stepTowards(obj->unk12, 0x10, 1);
        break;
    }
    gCameraRot.vy = -gCameraRot.vy;
    gCameraRot.vz = -gCameraRot.vz;
    func_80021BE4();
    gCameraRot.vy = -gCameraRot.vy;
    gCameraRot.vz = -gCameraRot.vz;
    PushMatrix();
    LoadAverageShort12(&obj->pos, &gCameraPos, 0x1000, -0x1000, &D_800A349C);
    ApplyMatrix(&D_801C0B64, &D_800A349C, &D_801C1EC4);
    RotMatrix(&obj->rot, &D_801FB868);
    ScaleMatrix(&D_801FB868, &obj->scale);
    MulMatrix2(&D_801C0B64, &D_801FB868);
    SetRotMatrix(&D_801FB868);
    func_80070C9C(&D_801FB868, &D_801C1EC4);
    SetTransMatrix(&D_801FB868);
    mode = gNextPrim;
    SetDrawMode(mode, 1, 1, GetTPage(0, 1, 0, 0), 0);
    ot = gCurOt + 0x9FE;
    if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
        AddPrim(ot, mode);
    }
    mode += 3;
    gNextPrim = mode;
    do {
        t = *(u16 *)(item + 0x10) / 44U;
        if ((u8)t == obj->floor) {
            if ((u8)t == obj->target && (obj->unk2E & 8)) {
                c = 0x80;
            } else {
                c = 0x40;
            }
            D_80080C38[*(u16 *)(item + 0x12) & 0x1F](item, (u8)c);
        } else {
            D_80080BB8[*(u16 *)(item + 0x12) & 0x1F](item, (u8)(t * 2));
        }
        flags = *(u16 *)(item + 0x12);
        item += 0x14;
    } while (!(flags & 0x80));
    PopMatrix();
    if (obj->timer != 0) {
        obj->timer--;
    }
    if (obj->timer == 0) {
        obj->timer = 10;
        if (obj->floor != obj->target) {
            c = obj->floor;
            if (c < obj->target) {
                obj->floor++;
            } else {
                obj->floor--;
            }
        }
    }
    if (obj->floor == obj->target) {
        obj->unk2E++;
    }
}
