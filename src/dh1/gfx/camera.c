#include "common.h"
#include "psyq/libgte.h"
#include "dh1/psyq.h"
#include "dh1/state.h"
#include "dh1/actor/enemy.h"
#include "dh1/actor/spawn.h"
#include "dh1/effect/effect.h"
#include "dh1/engine/task.h"
#include "dh1/gfx/camera.h"
#include "dh1/gfx/model.h"
#include "dh1/level/collision.h"
#include "dh1/level/floor_intro.h"
#include "dh1/level/level_load.h"
#include "dh1/level/path.h"
#include "dh1/main.h"
#include "dh1/player/player.h"
#include "dh1/ui/radar.h"
#include "dh1/ui/title.h"

extern s16 D_800A3120;
extern SVECTOR D_800A34F4;

void func_80021BE4(void) {
    if (D_800A2A1A != 0) {
        D_800A2A1A--;
        gCameraPos.vx = randRange(0x50) + (s16)(gCameraPos.vx - 0x28);
        gCameraPos.vy = randRange(0x50) + (s16)(gCameraPos.vy - 0x28);
        gCameraPos.vz = randRange(0x50) + (s16)(gCameraPos.vz - 0x28);
    }
    D_800A349C.vx = -gCameraPos.vx;
    D_800A349C.vy = -gCameraPos.vy;
    D_800A349C.vz = -gCameraPos.vz;
    func_8002384C(&gCameraRot, &D_801C0B64);
    func_800223C8(&D_801C0B64, D_800A2A20);
    ApplyMatrix(&D_801C0B64, &D_800A349C, &D_801C1EC4);
    func_80070C9C(&D_801C0B64, &D_801C1EC4);
    SetRotMatrix(&D_801C0B64);
    SetTransMatrix(&D_801C0B64);
}

typedef struct {
    u8 pad0[8];
    s16 unk8;
    s16 unkA;
    s16 unkC;
    u8 padE[2];
    s16 unk10;
    s16 unk12;
    s16 unk14;
    u8 pad16[2];
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    u8 pad1E[2];
    s16 unk20;
    s16 unk22;
} Unk80021D44_Cam;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 pad6[0xA];
    s16 unk10;
    s16 unk12;
    s16 unk14;
    u8 pad16[0x36];
    s16 unk4C;
    s16 unk4E;
    s16 unk50;
    u8 pad52[0xC2];
    Unk80021D44_Cam cam;
} Unk80021D44;

void func_80021D44(void) {
    Unk80021D44 *target = (Unk80021D44 *)D_801FBDC8[D_800A3574];
    Unk80021D44 *obj = (Unk80021D44 *)gCurTask->vals;
    Unk80021D44_Cam *cam = &obj->cam;
    s16 rx;
    s16 *p3120;
    s16 *p2f64;
    SVECTOR sv;
    SVECTOR sv2;

    if (D_800A3174 == 0) {
        target = obj;
        target->cam.unk20 = 0;
    }
    while (target == NULL) {
        if (++D_800A3574 >= 0x80) {
            D_800A3574 = 0;
        }
        target = (Unk80021D44 *)D_801FBDC8[D_800A3574];
    }
    obj->unk0 = target->unk0;
    obj->unk2 = target->unk2;
    obj->unk4 = target->unk4;
    obj->unk10 = target->unk10;
    obj->unk12 = target->unk12;
    obj->unk14 = target->unk14;
    obj->unk4C = target->unk4C;
    obj->unk4E = target->unk4E;
    obj->unk50 = target->unk50;

    p3120 = &D_800A3120;
    *p3120 = -target->unk14;
    cam->unk18 = D_800A311C;
    cam->unk1A = target->unk12 & 0xFFF;
    if (cam->unk1A - cam->unkA >= 0x800) {
        cam->unkA += 0x1000;
    }
    if (cam->unk1A - cam->unkA < -0x7FF) {
        cam->unkA -= 0x1000;
    }
    cam->unk8 = lerp12(cam->unk8, cam->unk18, cam->unk22);
    cam->unkA = lerp12(cam->unkA, cam->unk1A, cam->unk22);
    cam->unkC = lerp12(cam->unkC, cam->unk1C, cam->unk22);
    p2f64 = &D_800A2F64;
    *p2f64 = lerp12((*p2f64), D_800A311C, 0x80);
    gCameraRot.vz = lerp12(gCameraRot.vz, (*p3120), 0x200);
    gCameraRot.vy = cam->unkA;
    gCameraRot.vy %= 0x1000;
    cam->unk20 += 8;
    if (cam->unk20 >= 0x800) {
        cam->unk20 -= 0x1000;
    }

    func_80023660(&gCameraRot, &D_801C0B64);
    ApplyMatrix(&D_801C0B64, &D_800A34F4, &D_801C1EC4);
    cam->unk10 = target->unk0 + D_801C1EC4.vx;
    cam->unk12 = target->unk2 + D_801C1EC4.vy + D_800A2A18 + (0x200 - (*p2f64) * 8);
    cam->unk14 = target->unk4 + D_801C1EC4.vz;
    gCameraPos.vx = lerp12(gCameraPos.vx, cam->unk10, cam->unk22);
    gCameraPos.vy = lerp12(gCameraPos.vy, cam->unk12, cam->unk22);
    gCameraPos.vz = lerp12(gCameraPos.vz, cam->unk14, cam->unk22);

    rx = gCameraRot.vx;
    gCameraRot.vx = -rx;
    gCameraRot.vy = -gCameraRot.vy;
    gCameraRot.vx += (*p2f64) * 2;
    func_80021BE4();
    D_800A3264 = 499;
    gCameraRot.vx = -gCameraRot.vx;
    gCameraRot.vy = -gCameraRot.vy;
    gCameraRot.vx = rx;

    if (D_801C1EDE != 0) {
        func_80043498(func_80039458(target), 0);
    }
}

typedef struct {
    SVECTOR pos;
    u8 pad8[8];
    SVECTOR rot;
    u8 pad18[0x34];
    s16 unk4C;
    s16 unk4E;
    s16 unk50;
    u8 pad52[0xC2];
    SVECTOR unk114;
    SVECTOR unk11C;
    SVECTOR unk124;
    SVECTOR unk12C;
    s16 unk134;
    s16 unk136;
} Unk8002214C;
extern MATRIX *func_80023660(SVECTOR *r, MATRIX *m);

typedef struct {
    s16 pad0[2];
    s16 node;
    s16 pad6[3];
    s16 angle;
    u8 padE[0x12];
} Unk8002214C_Entry;

void func_8002214C(void) {
    Unk8002214C *p;
    s32 i;
    s32 tmp;

    D_801F7D3C[2] = (Unk8003BA6C_Task *)createTask(func_80021D44, 1, 0x24);
    i = D_800A329C != 0;
    p = (Unk8002214C *)D_801F7D3C[2]->data;
    getPathNodePos(((Unk8002214C_Entry *)D_800A3474)[i].node, &p->pos);
    p->pos.vy = 0x800;
    p->pos.vy = func_80023E80(p, &tmp, &tmp);
    p->rot.vx = 0;
    p->rot.vy = ((Unk8002214C_Entry *)D_800A3474)[i].angle;
    p->rot.vz = 0;
    p->unk4C = 0;
    p->unk4E = 0;
    p->unk50 = 0;
    p->unk114.vx = p->pos.vx;
    p->unk114.vy = p->pos.vy;
    p->unk114.vz = p->pos.vz;
    p->unk11C.vx = p->rot.vx;
    p->unk11C.vy = p->rot.vy;
    p->unk11C.vz = p->rot.vz;
    p->unk124.vx = 0;
    p->unk124.vy = 0;
    p->unk124.vz = 0;
    p->unk12C.vx = 0;
    p->unk12C.vy = 0;
    p->unk12C.vz = 0;
    p->unk134 = 0;
    p->unk136 = 0x400;
    gCameraRot.vx = 0x140;
    gCameraRot.vy = 0;
    gCameraRot.vz = 0;
    ((SVECTOR *)&D_800A311C)->vx = 0;
    ((SVECTOR *)&D_800A311C)->vy = 0;
    ((SVECTOR *)&D_800A311C)->vz = 0;
    ((SVECTOR *)&D_800A2F64)->vx = 0;
    ((SVECTOR *)&D_800A2F64)->vy = 0;
    ((SVECTOR *)&D_800A2F64)->vz = 0;
    D_800A2A18 = 800;
    D_800A34F4.vx = 0;
    D_800A34F4.vy = 0;
    D_800A34F4.vz = -0x900;
    D_800A3174 = 0;
    func_80023660(&gCameraRot, &D_801C0B64);
    ApplyMatrix(&D_801C0B64, &D_800A34F4, &D_801C1EC4);
    gCameraPos.vx = p->pos.vx + D_801C1EC4.vx;
    gCameraPos.vy = p->pos.vy + D_801C1EC4.vy + 800;
    gCameraPos.vz = p->pos.vz + D_801C1EC4.vz;
    gCameraRot.vx = -gCameraRot.vx;
    gCameraRot.vy = -gCameraRot.vy;
    func_80021BE4();
    D_800A3264 = 500;
    D_800A2A20 = 0x1800;
    D_800A2A22 = 0x480;
    gCameraRot.vx = -gCameraRot.vx;
    gCameraRot.vy = -gCameraRot.vy;
}
