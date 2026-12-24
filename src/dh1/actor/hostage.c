#include "common.h"
#include "psyq/libgte.h"
#include "dh1/object.h"
#include "dh1/state.h"
#include "dh1/vec.h"
#include "dh1/world.h"
#include "dh1/actor/boss.h"
#include "dh1/actor/character.h"
#include "dh1/actor/enemy.h"
#include "dh1/actor/hostage.h"
#include "dh1/actor/spawn.h"
#include "dh1/engine/memcard.h"
#include "dh1/engine/sound.h"
#include "dh1/engine/task.h"
#include "dh1/gfx/model.h"
#include "dh1/level/collision.h"
#include "dh1/level/level_load.h"
#include "dh1/level/path.h"
#include "dh1/main.h"
#include "dh1/object/item.h"
#include "dh1/object/level_object.h"
#include "dh1/object/weapon.h"
#include "dh1/player/player_state.h"
#include "dh1/ui/hud.h"
#include "dh1/ui/radar.h"
#include "dh1/ui/title.h"

extern char D_8007AA38[];
extern u8 D_800807BC[];
void func_8003B04C(void);
void func_8003BA6C(void);

INCLUDE_DATA("asm/dh1/nonmatchings/actor/hostage", D_800807BC);

struct Unk80045164;
extern void drawText(s32 x, s32 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);
void removeCurrentTask(void);
extern int lerp12(s32 a, s32 b, s32 t);
s16 advanceAnim(Anim *anim);

void func_80039858(void) {
    Unk80045164 *obj = (Unk80045164 *)gCurTask->vals;
    s16 anims[5] = { 0x1B, 0x18, 0x19, 0x1A, 0x1C };
    s32 params[6];
    s16 *ids;
    Unk80045164 *o;
    s16 id;
    s16 n;
    s16 speed;

    func_80031320(obj);
    func_800514D8((SVECTOR *)obj, &obj->model.rot, obj->unk102);
    obj->unk94.x = obj->pos.x;
    obj->unk94.y = obj->pos.y;
    obj->unk94.z = obj->pos.z;
    ids = &obj->unk114;
    if (obj->unk28 == 15 || obj->unk28 == 17) {
        func_8003BA6C();
    }
    setAnim(&obj->anim, anims[(s16)randRange(5)], 0, 0xA4, 1);
    obj->anim.unk14 = 1;
    obj->unk2E = 100;
    obj->unkD4 = 0;
    switch (obj->unk28) {
    case 4:
        id = ids[2];
        break;
    case 8:
    case 18:
        id = ids[1];
        break;
    case 1:
        if (obj->unk124 != NULL) {
            o = (Unk80045164 *)obj->unk124->vals;
            o->unk114 = obj->unk11C;
            o->unk14C = -1;
            o->unk124 = NULL;
        }
        id = 0;
        break;
    case 6:
    case 12:
    case 15:
    case 16:
    case 17:
        D_801F7D58 = NULL;
        D_800A328C = 0;
    default:
        id = 0;
        break;
    }
    if (id != 0) {
        D_800A61B0[id] = -1;
    }
    if (obj->unk94.f2A > 20) {
        params[0] = 0x22;
        params[1] = func_80050974((SVECTOR *)obj, 0x3000);
        params[2] = func_800508F0((SVECTOR *)obj) * 4;
        params[3] = 0x580;
        params[4] = 0;
        params[5] = 0;
        func_8004FB78(params);
        func_8003D8EC(obj, -1);
        func_8005A22C((SVECTOR *)obj, 0x800);
        gCurTask->vals->vals[1] = 3;
        gCurTask->func = func_8003BAD8;
    } else {
        func_80041104(obj);
        if (obj->unk15A == 1) {
            n = 0x2B;
        } else {
            n = randRange(2) + 0x29;
        }
        speed = randRange(0xC0) + 0x3A0;
        speed += D_801C1EF0.unk6;
        params[0] = n;
        params[1] = func_80050974((SVECTOR *)obj, 0x3FFF);
        params[2] = func_800508F0((SVECTOR *)obj) * 4;
        params[3] = speed;
        params[4] = 0;
        params[5] = 0;
        func_8004FB78(params);
        func_8005A22C((SVECTOR *)obj, 0);
        gCurTask->func = func_8003961C;
    }
    if (D_801C1EF4 != 0) {
        obj->unk116 = 100;
        obj->state = 8;
    } else {
        obj->unk116 = 0;
    }
}

INCLUDE_RODATA("asm/dh1/nonmatchings/actor/hostage", D_8007AA38);

struct Unk8003A790;
extern void func_8003A790(struct Unk8003A790 *obj, s16 type);

void func_80039B80(void) {
    EnemyObj *obj = (EnemyObj *)gCurTask->vals;
    PathNode *node;
    SVECTOR pos;
    VECTOR unused;
    s32 params[6];
    s16 dist;
    s32 step;
    s16 next;
    s16 a;
    s16 i;

    func_8003E384((Unk80045164 *)obj);
    func_8002A270((Vec3s *)obj, 0);
    dist = func_80043B6C(&pos, obj);
    a = angleXZ((Vec3s *)&pos, (Vec3s *)obj) & 0xFFF;
    obj->unk22 = a;
    obj->yaw = stepAngleTowards(obj->yaw, a, 0x80) & 0xFFF;
    if (obj->unkEA != 0) {
        obj->unkEA--;
    }
    if ((dist > 0x600 && obj->unkEA == 0) || (obj->unkDA > 90 && obj->unkEA == 0)) {
        obj->unkEA = randRange(20) + 50;
        obj->unkE8++;
        obj->unkDA = 0;
        if (obj->unkE8 & 1) {
            i = 0;
            do {
                next = D_800A3084[obj->unkD6].links[i++];
            } while (next == obj->unkD8);
            obj->unkD8 = next;
            obj->unkD4 = 0x1000 - obj->unkD4;
        } else {
            obj->unkD6 = func_80039458(obj);
            obj->unkD4 = 0;
            obj->unkDC = func_800439A4(obj->unkDC);
            obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
        }
    }

    step = func_80045EF4((Unk80045EF4 *)obj, dist);
    if (obj->unkD8 == obj->unkDC) {
        getPathNodePos(obj->unkD8, &pos);
        if (distanceXZ((Vec3s *)obj, (Vec3s *)&pos) < 0x100) {
            func_80049820(10000);
            func_8003A790((struct Unk8003A790 *)obj, 0);
            D_801FBDC8[obj->unk62] = NULL;
            func_8003D8EC((Unk80045164 *)obj, 0);
            D_800A61B0[5] = obj->unkDC;
            removeCurrentTask();
        }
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
            obj->unkD6 = obj->unkD8;
            obj->unkD8 = func_80043770(obj->unkD8, obj->unkDC);
            obj->unkEA = randRange(20) + 50;
            obj->unkDA = 0;
        }
    }
    func_80031200((Unk80031200 *)obj);
    func_8003146C((Unk8003146C *)obj);
    obj->y = func_80023E80(obj, (s32 *)&next, (s32 *)&next);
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
            if (D_800A7A20[obj->unkCA].id == D_800A336C) {
                func_80049820(-10000);
                params[0] = 0x2F;
                params[1] = 0x3FFF;
                params[2] = 0;
                params[3] = 0x400;
                params[4] = 0;
                params[5] = 1;
                params[3] += D_801C1EF0.unk6;
                func_8004FB78(params);
            }
            func_8003A790((struct Unk8003A790 *)obj, 1);
            gCurTask->func = func_80039858;
        }
        obj->damage = 0;
    }
}

void func_80039F98(void) {
    EnemyObj *obj = (EnemyObj *)gCurTask->vals;
    s16 anims[3] = { 0x20, 0x21, 3 };
    s32 params[6];
    EnemyPlan *sub;
    Vec3s *target;
    s16 tmp;
    s32 sound;

    func_8003E384((Unk80045164 *)obj);
    func_8002A270((Vec3s *)obj, 0);
    func_80039584((Unk80045164 *)obj);
    obj->y = func_80023E80(obj, &tmp, &tmp);
    sub = &obj->sub;
    if (D_801F7D50.unk0 == NULL) {
        return;
    }
    target = (Vec3s *)D_801F7D50.unk0->vals;
    obj->anim.speed = 0xA4;
    if (obj->damage != 0) {
        if (obj->damage < 0) {
            obj->damage = 0;
        } else {
            obj->health -= obj->damage;
            if (obj->health <= 0) {
                if (D_800A7A20[obj->unkCA].id == D_800A336C) {
                    func_80049820(-10000);
                    params[0] = 0x2F;
                    params[1] = 0x3FFF;
                    params[2] = 0;
                    params[3] = 0x400;
                    params[4] = 0;
                    params[5] = 1;
                    params[3] += D_801C1EF0.unk6;
                    func_8004FB78(params);
                }
                func_8003A790((struct Unk8003A790 *)obj, 1);
                gCurTask->func = func_80039858;
            }
        }
        obj->damage = 0;
    }
    if (distanceXZ(target, (Vec3s *)obj) < 0x200) {
        D_800A61B0[4] = -1;
        if (sub->unk4 != 0) {
            D_800A61B0[sub->unk4] = -1;
        }
        obj->unk15E = 0;
        if (sub->unk6 != 0) {
            obj->unkE4 = 0;
            obj->unkD6 = func_80039458(obj);
            obj->unkDC = func_80039458(target);
            obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
            obj->unkD4 = 0;
            obj->unkF4 = 1;
            obj->unk28 = 2;
            sub->unk0 = 900;
            sub->unk2 = 0;
            sub->unk4 = 0;
            setAnim(&obj->anim, D_8007C560[obj->unkF4], 0, 0x52, 3);
            gCurTask->func = func_80047F7C;
            D_801C08F8[sub->unkE] = 0;
            gEnemiesLeft++;
            D_800A32F4--;
        } else {
            obj->unkD6 = func_80039458(obj);
            obj->unkDC = func_800439A4(obj->unkD6);
            obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
            obj->unkD4 = 0;
            params[0] = 0x2E;
            params[1] = 0x3FFF;
            params[2] = 0;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 1;
            params[3] += D_801C1EF0.unk6;
            func_8004FB78(params);
            setAnim(&obj->anim, anims[(s16)randRange(3)], 0, 0x52, 3);
            func_80049820(5000);
            if (D_800A307C >= 10 || !(D_800A32DC & 1)) {
                func_8005217C(target, 1);
            }
            gCurTask->func = func_80039B80;
        }
        D_800A32DC++;
        return;
    }
    if (sub->unk8 == 0 && obj->unk154 == 0) {
        sound = 0x2C;
        if (obj->unk15A == 1) {
            sound = 0x2D;
        }
        params[0] = sound;
        params[1] = func_80050974((SVECTOR *)obj, 0x3FFF);
        params[2] = func_800508F0((SVECTOR *)obj) * 4;
        params[3] = (s16)randRange(0x100) + 0x380;
        params[4] = 0;
        params[5] = 1;
        params[3] += D_801C1EF0.unk6;
        func_8004FB78(params);
    }
    if (sub->unk8 != 0) {
        sub->unk8--;
    } else {
        sub->unk8 = randRange(0x100) + 0x80;
    }
}

INCLUDE_SDATA("asm/dh1/nonmatchings/actor/hostage", D_800A2AA8);

s16 func_8003A430(void *obj) {
    s16 i;

    for (i = 0; i < 0x14; i++) {
        if (D_801C08F8[i] == 0) {
            D_801C08F8[i] = (s32)obj;
            return i;
        }
    }
    return -1;
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 padA;
    s16 unkC;
    s16 unkE;
    u8 pad10[4];
    s16 unk14;
    u8 pad16[2];
    u8 unk18[2];
} Unk8003A48C_Sub;

typedef struct {
    s16 x, y, z;
    u8 pad6[2];
    s16 unk8;
    s16 unkA;
    s16 unkC;
    u8 padE[0x2A];
    void *unk38;
    u8 pad3C[0x10];
    s16 unk4C;
    s16 unk4E;
    s16 unk50;
    u8 pad52[0x12];
    Anim anim;
    u8 pad84[0x10];
    s16 unk94;
    s16 unk96;
    s16 unk98;
    u8 pad9A[0x26];
    s16 unkC0;
    u8 padC2[0x10];
    s16 unkD2;
    s16 unkD4;
    s16 unkD6;
    s16 unkD8;
    s16 unkDA;
    s16 unkDC;
    s16 unkDE;
    s16 unkE0;
    s16 unkE2;
    s16 unkE4;
    s16 unkE6;
    u8 padE8[2];
    s16 unkEA;
    u8 padEC[0x28];
    Unk8003A48C_Sub sub;
    u8 pad12E[0x30];
    s16 unk15E;
} Unk8003A48C;

void func_8003A48C(void) {
    Unk8003A48C *obj = (Unk8003A48C *)gCurTask->vals;
    Unk8003A48C_Sub *sub;
    SVECTOR unused[2];
    s16 tmp;
    s16 cnt;
    s16 ofs;
    u8 *src;
    s16 n;
    s32 *tbl;

    obj->unkDE = 0;
    obj->unkE0 = 0;
    obj->unk4C = 0;
    obj->unk4E = 0;
    obj->unk50 = 0;
    obj->unk8 = obj->x;
    obj->y = func_80023E80(obj, (s32 *)&tmp, (s32 *)&tmp);
    obj->unkA = obj->y;
    obj->unkC = obj->z;
    obj->unkE2 = randRange(20) + 20;
    obj->unkE4 = 0;
    obj->unkEA = 100;
    func_80031320((Unk80045164 *)obj);
    sub = &obj->sub;
    if (obj->sub.unk4 >= 0) {
        obj->sub.unk4 += 16;
    } else {
        obj->sub.unk4 = 0;
    }
    sub->unk8 = randRange(0x100) + 100;
    if (sub->unk6 == -1) {
        sub->unk6 = 0;
    }
    if (sub->unk0 == -1) {
        obj->unk38 = D_800807BC;
        obj->unk15E = -1;
        getPathNodePos(obj->unkD6, (SVECTOR *)obj);
        switch (sub->unk2) {
        case 0:
            tmp = 0x1D;
            break;
        case 1:
            tmp = 0x24;
            break;
        case 2:
            tmp = 0x25;
            break;
        }
        gCurTask->func = func_80039F98;
    } else {
        n = sub->unk0;
        ofs = n << 1;
        cnt = ofs + 1;
        src = D_800A32EC;
        tbl = (s32 *)src;
        src += tbl[ofs];
        sub->unk14 = tbl[cnt];
        for (tmp = 0; tmp < ((s32 *)D_800A32EC)[cnt]; tmp++) {
            sub->unk18[tmp] = *src++;
        }
        obj->unkEA = randRange(20) + 50;
        obj->unkE6 = 1;
        obj->unkD6 = sub->unk18[0];
        obj->unkDC = sub->unk18[1];
        obj->unkE6 = 1;
        obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
        obj->unkD4 = 0;
        obj->unkDA = func_80043D68(obj->unkD6, obj->unkD8, obj->unkD2);
        if (D_800A2F14 != 0) {
            tmp = 0x21;
            sub->unkC = -1;
        } else {
            tmp = 0x22;
            sub->unkC = 0;
        }
        gCurTask->func = func_8003B04C;
    }
    setAnim(&obj->anim, tmp, (s16)randRange(*D_800A353C[tmp].p), 0x52, 8);
    obj->unkDA = 0;
    sub->unkE = func_8003A430(obj);
    obj->unkC0 = 0;
    obj->unk94 = obj->x;
    obj->unk96 = obj->y;
    obj->unk98 = obj->z;
    func_80041104(obj);
}

typedef struct Unk8003A790 {
    u8 pad0[0x122];
    s16 unk122;
} Unk8003A790;

void func_8003A790(Unk8003A790 *obj, s16 type) {
    if (obj->unk122 != -1) {
        D_801C08F8[obj->unk122] = 0;
    }
    if (type == 0) {
        D_800A61B0[0] = -1;
        D_800A3184 += 60;
        if (D_800A2F14 == 0) {
            D_800A2F74++;
        }
    }
    if (type == 1) {
        D_800A61B0[1] = -1;
    }
    if (++D_801D2068.unk10.idx >= 5) {
        D_801D2068.unk10.idx = 0;
    }
    D_801D2068.unk10.log[D_801D2068.unk10.idx][0] = D_801D2068.unk10.count;
    D_801D2068.unk10.log[D_801D2068.unk10.idx][1] = type;
    D_801D2068.unk10.count++;
}

extern s16 func_80043D68(s16 from, s16 to, s16 arg2);

void func_8003A8A4(void) {
    EnemyObj *obj = (EnemyObj *)gCurTask->vals;
    EnemyPlan *sub;
    EnemyObj *other;
    PathNode *node;
    VECTOR pos;
    VECTOR unused;
    s32 params[6];
    s32 *hdr;
    u8 *src;
    s32 dist;
    s32 step;
    s32 tmp[2];
    s16 a;
    s16 e;
    s16 n;
    s16 k;
    s16 i;

    step = 0;
    func_8003E384((Unk80045164 *)obj);
    sub = &obj->sub;
    switch (sub->state) {
    case 0:
        func_8002A270((Vec3s *)obj, 3);
        dist = func_80043B6C(&pos, obj);
        a = angleXZ((Vec3s *)&pos, (Vec3s *)obj) & 0xFFF;
        obj->unk22 = a;
        obj->yaw = stepAngleTowards(obj->yaw, a, 0x80) & 0xFFF;
        if (obj->unkEA != 0) {
            obj->unkEA--;
        }
        if (dist > 0x600 && obj->unkEA == 0) {
            if (--obj->unkE6 < 0) {
                obj->unkE6 = 0;
            }
            obj->unkDC = sub->path[obj->unkE6];
            obj->unkEA = randRange(20) + 50;
            obj->unkE8++;
            obj->unkD6 = func_80039458((Unk80045164 *)obj);
            obj->unkD4 = 0;
            obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
            obj->unkDA = func_80043D68(obj->unkD6, obj->unkD8, obj->unkD2);
        }
        if (obj->yaw == obj->unk22 && sub->unk3E == 0) {
            obj->anim.speed = 0xA4;
            obj->unk4C = 0;
            obj->unk4E = 0;
            obj->unk50 = func_80031C58(&obj->anim);
            func_80039518((Unk80045EF4 *)obj);
            obj->x += obj->unk3C;
            obj->y += obj->unk40;
            obj->z += obj->unk44;
            obj->unk8 = obj->x;
            obj->unkA = obj->y;
            obj->unkC = obj->z;
            advanceAnim(&obj->anim);
            step = (dist << 12) / 1536;
            step = lerp12(obj->anim.speed * 4, 1, step);
            if (step < 0) {
                step = 0;
            }
            obj->unkD4 += step;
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
                if (obj->unkD8 == obj->unkDC) {
                    if (++obj->unkE6 >= sub->count) {
                        getPathNodePos(obj->unkD8, (SVECTOR *)&pos);
                        if (distanceXZ((Vec3s *)obj, (Vec3s *)&pos) > 0x80) {
                            obj->unkD4 -= step;
                            obj->unkE6--;
                        } else {
                            sub->unk0 = -1;
                            sub->state++;
                            setAnim(&obj->anim, 0x1F, 0, 0xA4, 0x10);
                        }
                        break;
                    }
                    obj->unkDC = sub->path[obj->unkE6];
                    obj->unkD4 = 0;
                    obj->unkD6 = obj->unkD8;
                    obj->unkD8 = func_80043770(obj->unkD8, obj->unkDC);
                    obj->unkDA = func_80043D68(obj->unkD6, obj->unkD8, obj->unkD2);
                } else {
                    obj->unkD4 = 0;
                    obj->unkD6 = obj->unkD8;
                    obj->unkD8 = func_80043770(obj->unkD8, obj->unkDC);
                    obj->unkDA = func_80043D68(obj->unkD6, obj->unkD8, obj->unkD2);
                }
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
        if (sub->unk3C != -1) {
            func_8002A270((Vec3s *)obj, sub->unk3C);
        }
        break;
    case 3:
        advanceAnim(&obj->anim);
        func_8002A270((Vec3s *)obj, 0);
        if (--sub->count < 0) {
            func_8003BA6C();
            if (sub->unk0 != -1) {
                e = sub->unk0;
                n = (e << 1) + 1;
                k = e << 1;
                src = D_800A32EC;
                src += ((s32 *)D_800A32EC)[k];
                hdr = (s32 *)D_800A32EC;
                sub->count = hdr[n];
                for (i = 0; i < ((s32 *)D_800A32EC)[n]; i++) {
                    sub->path[i] = *src++;
                }
                obj->unkD6 = sub->path[0];
                obj->unkDC = sub->path[1];
                obj->unkE6 = 1;
                gCurTask->func = func_8003B04C;
            } else {
                obj->unkD6 = func_80039458((Unk80045164 *)obj);
                obj->unkDC = func_800439A4(obj->unkD6);
                gCurTask->func = func_80039B80;
            }
            obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
            obj->unkD4 = 0;
            obj->unkDA = func_80043D68(obj->unkD6, obj->unkD8, obj->unkD2);
            obj->unk38 = D_8008011C;
            obj->unkEA = randRange(20) + 50;
            setAnim(&obj->anim, 4, 0, 0x52, 3);
            func_80049820(5000);
        }
        break;
    }
    if (sub->unk38 != 0) {
        sub->state = 3;
        sub->unk38 = 0;
        sub->unk3A = 0;
        sub->count = 60;
        D_800A61B0[4] = -1;
        obj->anim.speed = 0xA4;
        setAnim(&obj->anim, 0x23, 0, 0xF6, 3);
        if (sub->unk4 != 0) {
            D_800A61B0[sub->unk4] = -1;
        }
    }
    func_80031200((Unk80031200 *)obj);
    func_8003146C((Unk8003146C *)obj);
    obj->y = func_80023E80(obj, tmp, tmp);
    func_80031320((Unk80045164 *)obj);
    if (obj->damage != 0 || sub->unk3A != 0) {
        if (obj->damage >= 0) {
            obj->health -= obj->damage;
            if (obj->health <= 0) {
                gCurTask->func = func_80039858;
                D_800A61B0[1] = -1;
                if (D_800A7A20[obj->unkCA].id == D_800A336C) {
                    func_80049820(-10000);
                    params[0] = 0x2F;
                    params[1] = 0x3FFF;
                    params[2] = 0;
                    params[3] = 0x400;
                    params[4] = 0;
                    params[5] = 1;
                    params[3] += D_801C1EF0.unk6;
                    func_8004FB78(params);
                }
                func_8003A790((struct Unk8003A790 *)obj, 1);
                sub->state = -1;
                sub->unk3A = -1;
                if (sub->unk10 != NULL) {
                    other = (EnemyObj *)sub->unk10->vals;
                    other->sub.unk10 = NULL;
                    other->sub.unk3E = -1;
                }
            }
        }
        obj->damage = 0;
    }
}

void func_8003B04C(void) {
    EnemyObj *obj = (EnemyObj *)gCurTask->vals;
    EnemyPlan *sub;
    PathNode *node;
    Vec3s *target;
    VECTOR pos;
    VECTOR at;
    s32 params[6];
    s32 dist;
    s32 step;
    s16 tmp;
    s16 a;
    s16 j;

    func_8003E384((Unk80045164 *)obj);
    func_8002A270((Vec3s *)obj, 0);
    dist = func_80043B6C(&pos, obj);
    a = angleXZ((Vec3s *)&pos, (Vec3s *)obj) & 0xFFF;
    obj->unk22 = a;
    obj->yaw = stepAngleTowards(obj->yaw, a, 0x80) & 0xFFF;
    sub = &obj->sub;
    if (obj->unkEA != 0) {
        obj->unkEA--;
    }
    if ((dist > 0x600 && obj->unkEA == 0) || (obj->unkDA > obj->unk160 && obj->unkEA == 0)) {
        obj->unkEA = randRange(20) + 50;
        obj->unkDA = 0;
        obj->unk160 = randRange(20) + 90;
        switch (obj->unkE8) {
        case 0:
            if (--obj->unkE6 < 0) {
                obj->unkE6 = 0;
            }
            obj->unkDC = sub->path[obj->unkE6];
            obj->unkD6 = func_80039458((Unk80045164 *)obj);
            obj->unkD4 = 0;
            obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
            break;
        case 1:
            j = 0;
            do {
                tmp = D_800A3084[obj->unkD6].links[j++];
            } while (tmp == obj->unkD8);
            obj->unkD8 = tmp;
            obj->unkD4 = 0x1000 - obj->unkD4;
            break;
        case 2:
            setAnim(&obj->anim, D_8007C550[obj->unkF4], 0, 0x52, 8);
            obj->unkE8 = randRange(60) + 15;
            obj->unkAC = 100;
            gCurTask->saved = gCurTask->func;
            gCurTask->func = func_800495F8;
            return;
        }
        obj->unkE8++;
    }
    step = func_80045EF4((Unk80045EF4 *)obj, dist);
    if (sub->unkC != 0 && obj->unkD8 == obj->unkDC && obj->unkE6 == sub->count - 1) {
        getPathNodePos(obj->unkD8, (SVECTOR *)&at);
        if (distanceXZ((Vec3s *)&at, (Vec3s *)obj) < 0x400) {
            obj->unkD4 = 0x1000;
            dist = 0;
        }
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
            obj->unkDA = 0;
            obj->unkD4 = 0;
            if (obj->unkD8 == obj->unkDC) {
                if (++obj->unkE6 >= sub->count) {
                    if (sub->unkC == 0) {
                        obj->unk4C = 0;
                        obj->unk4E = 0;
                        obj->unk50 = 0;
                        setAnim(&obj->anim, 0x1D, 0, 0x52, 8);
                        gCurTask->func = func_80039F98;
                    } else {
                        func_80049820(10000);
                        func_8003A790((struct Unk8003A790 *)obj, 0);
                        D_801FBDC8[obj->unk62] = NULL;
                        func_8003D8EC((Unk80045164 *)obj, 0);
                        D_800A61B0[5] = obj->unkDC;
                        removeCurrentTask();
                    }
                }
                obj->unkDC = sub->path[obj->unkE6];
            }
            obj->unkD6 = obj->unkD8;
            obj->unkD8 = func_80043770(obj->unkD8, obj->unkDC);
            obj->unkEA = randRange(20) + 50;
        }
    }
    if (sub->unkC == 0 && D_801F7D50.unk0 != NULL) {
        target = (Vec3s *)D_801F7D50.unk0->vals;
        if (distanceXZ(target, (Vec3s *)obj) < 0x200) {
            D_800A61B0[4] = -1;
            if (sub->unk4 != 0) {
                D_800A61B0[sub->unk4] = -1;
            }
            if (sub->unk6 != 0) {
                obj->unkE4 = 0;
                obj->unkD6 = func_80039458((Unk80045164 *)obj);
                obj->unkDC = func_80039458((Unk80045164 *)target);
                obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
                obj->unkD4 = 0;
                obj->unkF4 = 1;
                obj->unk28 = 2;
                sub->unk0 = 900;
                sub->unk2 = 0;
                sub->unk4 = 0;
                setAnim(&obj->anim, D_8007C560[obj->unkF4], 0, 0x52, 3);
                gCurTask->func = func_80047F7C;
                D_801C08F8[sub->unkE] = 0;
                gEnemiesLeft++;
                D_800A32F4--;
            } else {
                obj->unkD6 = func_80039458((Unk80045164 *)obj);
                obj->unkDC = func_800439A4(obj->unkD6);
                obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
                obj->unkD4 = 0;
                params[0] = 0x2E;
                params[1] = 0x3FFF;
                params[2] = 0;
                params[3] = 0x400;
                params[4] = 0;
                params[5] = 1;
                params[3] += D_801C1EF0.unk6;
                func_8004FB78(params);
                setAnim(&obj->anim, 0x20, 0, 0x52, 3);
                func_80049820(5000);
                if (D_800A307C >= 10 || D_800A32DC == 0) {
                    func_8005217C(target, 1);
                }
                D_800A32DC++;
                gCurTask->func = func_80039B80;
            }
        }
    }
    func_80031200((Unk80031200 *)obj);
    func_8003146C((Unk8003146C *)obj);
    obj->y = func_80023E80(obj, (s32 *)&tmp, (s32 *)&tmp);
    func_80031320((Unk80045164 *)obj);
    if (obj->damage != 0 || sub->unk3A != 0) {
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
                func_80049820(-10000);
                params[0] = 0x2F;
                params[1] = 0x3FFF;
                params[2] = 0;
                params[3] = 0x400;
                params[4] = 0;
                params[5] = 1;
                params[3] += D_801C1EF0.unk6;
                func_8004FB78(params);
            }
            gCurTask->func = func_80039858;
            D_800A61B0[1] = -1;
            sub->state = -1;
            func_8003A790((struct Unk8003A790 *)obj, 1);
        }
        obj->damage = 0;
    }
}

extern void func_8003E384(Unk80045164 *obj);
extern void func_80049820(u32);

void func_8003B850(void) {
    Unk80045164 *obj = (Unk80045164 *)gCurTask->vals;
    s32 tmp;

    func_8003E384(obj);
    func_8003146C((Unk8003146C *)obj);
    obj->pos.y = func_80023E80(obj, &tmp, &tmp);
    func_80031320(obj);
    func_8002A270(&obj->pos, obj->unk28 != 4 ? 4 : 0);
    if (obj->unk158 == 0) {
        gCurTask->func = gCurTask->saved;
        return;
    }
    obj->unk158--;
    if (obj->unk94.f2A != 0) {
        if (obj->unk94.f2A < 0) {
            obj->unk158 = 200;
        } else {
            obj->health -= obj->unk94.f2A;
            if (obj->health <= 0) {
                if (D_800A7A20[obj->unkCA].id == D_800A336C) {
                    if (obj->unk28 == 4) {
                        func_80049820(-10000);
                    } else {
                        func_80049820(5000);
                    }
                } else {
                    func_80049820(5);
                }
                gCurTask->func = func_80039858;
            }
        }
        obj->unk94.f2A = 0;
    }
}

typedef struct {
    u8 top[4];
    u8 bottom[4];
} Unk800A2AA8;
extern Unk800A2AA8 D_800A2AA8;

void func_8003B9B0(void) {
    Unk8003BA6C_Data *data = (Unk8003BA6C_Data *)gCurTask->vals;
    Unk800A2AA8 colors = D_800A2AA8;

    if (data->unk2 & 8) {
        drawText(160, D_800A33C4 - 30, D_8008B36C, 0x600, 0x3C0, colors.top, colors.bottom);
    }
    if (data->unk2 != 0) {
        data->unk2--;
    } else {
        removeCurrentTask();
    }
}

void func_8003BA6C(void) {
    Unk8003BA6C_Task *task;
    Unk8003BA6C_Data *data;
    s16 *count = &D_801D2068.unk2E.lives;

    if (*count != 15) {
        task = createTask(func_8003B9B0, 1, 4);
        if (task != NULL) {
            data = task->data;
            data->unk2 = 0x70;
            data->unk0 = 0;
            (*count)++;
        }
    }
}

void func_8003BAD8(void) {
    s32 *t = (s32 *)gCurTask->vals;

    if (t[2] != 0) {
        t[2]--;
    } else {
        removeCurrentTask();
    }
}

void func_8003BB20(void) {
    if (D_800A3184 != 0) {
        drawText(160, D_800A33C4 - 50, D_8007AA38, 0x300, 0x200, D_800A2A30, D_800A2A38);
        D_800A3184--;
    }
}
