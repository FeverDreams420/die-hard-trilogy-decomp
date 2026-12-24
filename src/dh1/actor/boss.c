#include "common.h"
#include "psyq/libgte.h"
#include "dh1/object.h"
#include "dh1/psyq.h"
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
#include "dh1/gfx/camera.h"
#include "dh1/gfx/draw.h"
#include "dh1/gfx/model.h"
#include "dh1/level/collision.h"
#include "dh1/level/floor_intro.h"
#include "dh1/level/level_flow.h"
#include "dh1/level/level_load.h"
#include "dh1/level/path.h"
#include "dh1/main.h"
#include "dh1/object/breakable.h"
#include "dh1/object/level_object.h"
#include "dh1/object/scenery.h"
#include "dh1/ui/high_score.h"
#include "dh1/ui/menu.h"
#include "dh1/ui/radar.h"
#include "dh1/ui/text.h"
#include "dh1/ui/title.h"

extern VECTOR D_8007B564;
extern SVECTOR D_800A2BF0;
extern SVECTOR D_800A2BF8;
extern SVECTOR D_800A2C00;
extern s16 D_800A34F8;
extern s32 D_801D7228;
extern Unk8003BA6C_Task *D_801F7D78;
void func_80067A28();
s32 func_80067A30();
extern void drawText(s32 x, s32 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);
void removeCurrentTask(void);
extern MATRIX *func_80023660(SVECTOR *r, MATRIX *m);
extern int lerp12(s32 a, s32 b, s32 t);
s16 advanceAnim(Anim *anim);
void func_80042538(Obj *o);
extern s16 func_80043D68(s16 from, s16 to, s16 arg2);
extern void func_8003E384(Unk80045164 *obj);
extern void func_80049820(u32);

typedef struct {
    s16 x, y, z;
    u8 pad6[2];
    s16 unk8, unkA, unkC;
    u8 padE[2];
    s16 unk10, yaw, unk14;
    u8 pad16[2];
    s16 unk18, unk1A, unk1C;
    u8 pad1E[0xA];
    s16 unk28;
    u8 pad2A[2];
    s16 unk2C;
    u8 pad2E[2];
    s16 unk30;
    u8 pad32[0x1A];
    s16 unk4C, unk4E, unk50;
    u8 pad52[0x10];
    s16 unk62;
    Anim anim;
    u8 pad84[0x10];
    s16 unk94, unk96, unk98;
    u8 pad9A[2];
    s16 unk9C, unk9E, unkA0;
    u8 padA2[2];
    s16 unkA4, unkA6, unkA8;
    u8 padAA[2];
    s32 unkAC, unkB0, unkB4;
    u8 padB8[6];
    s16 damage, unkC0;
    u8 padC2[6];
    s16 unkC8;
    u8 padCA;
    u8 unkCB;
    u8 padCC[6];
    s16 unkD2;
    u8 padD4[2];
    s16 unkD6;
    u8 padD8[6];
    s16 unkDE, unkE0;
    u8 padE2[6];
    s16 unkE8, unkEA, unkEC;
    u8 padEE[2];
    s16 fireDelay, health, unkF4;
    u8 padF6[2];
    s16 grenades[3];
    s16 unkFE;
    s16 unk100;
    s16 unk102;
    s16 unk104, unk106, unk108, unk10A, unk10C;
    u8 pad10E[2];
    s16 unk110, unk112;
    u8 pad114[2];
    s16 unk116, unk118, unk11A;
    u8 pad11C[8];
    void *parent;
    s16 radius, angle, unk12C;
    s16 unk12E;
    s16 unk130, unk132;
    u8 pad134[0x24];
    s16 unk158, unk15A, unk15C, unk15E;
    u8 pad160[4];
} Unk80065B74;

typedef struct {
    u8 pad0[0xE];
    s16 wait;
    s16 mode;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 count;
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    u8 path[1];
} Unk80064088_Route;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u8 pad6[2];
    s16 unk8;
    s16 unkA;
    s16 unkC;
    u8 padE[2];
    SVECTOR rot;
    u8 pad18[0xA];
    s16 unk22;
    u8 pad24[0x18];
    s16 unk3C;
    u8 pad3E[2];
    s16 unk40;
    u8 pad42[2];
    s16 unk44;
    u8 pad46[6];
    s16 unk4C;
    s16 unk4E;
    s16 unk50;
    u8 pad52[0x12];
    Anim anim;
    u8 pad84[0x3A];
    s16 damage;
    u8 padC0[0x14];
    s16 unkD4;
    s16 unkD6;
    s16 unkD8;
    s16 unkDA;
    s16 unkDC;
    u8 padDE[4];
    s16 unkE2;
    u8 padE4[2];
    s16 unkE6;
    s16 unkE8;
    s16 unkEA;
    u8 padEC[6];
    s16 health;
    u8 padF4[0x10];
    s16 unk104;
    u8 pad106[4];
    s16 unk10A;
    s16 unk10C;
    s16 unk10E;
    u8 pad110[4];
    Unk80064088_Route route;
} Unk80064088;
extern void func_80065F10(Unk80065B74 *leader, s16 circle);

void func_80064088(void) {
    Unk80064088 *obj = (Unk80064088 *)gCurTask->vals;
    Unk80056ADC *path = D_801F7D70->unk1C;
    Vec3s pos;
    VECTOR unused;
    SVECTOR d;
    s32 sound[6];
    s16 sxy[2];
    s32 z;
    s16 tmp;
    Unk80064088_Route *route;
    Vec3s *target;
    PathNode *node;
    s16 dist;
    s16 circle;
    s32 step;
    s32 lim;
    s32 diff;
    s16 next;

    func_8003E384((Unk80045164 *)obj);
    step = 0;
    D_800A61B0[9] = -1;
    route = &obj->route;
    if (D_801F7D50.unk0 == NULL) {
        target = (Vec3s *)D_801F7D44->vals;
    } else {
        target = (Vec3s *)D_801F7D50.unk0->vals;
    }
    func_8002A270((Vec3s *)obj, 4);
    dist = 0;
    if (route->wait != 0) {
        route->wait--;
    } else if (route->unk18 != route->unk1E) {
        route->unk18 = route->unk1E;
    }
    switch (route->mode) {
    case 0:
        tmp = func_80056B8C((Vec3s *)obj, obj->unk10C);
        if (tmp != -1) {
            obj->unkEA = (s16)randRange(20) + 40;
            obj->unk10E = 10;
            route->mode = 3;
            route->unk12 = 5;
            obj->unk22 = angleXZ((Vec3s *)&path->pos[tmp], (Vec3s *)obj) & 0xFFF;
        } else {
            dist = func_80043B6C(&pos, obj);
            obj->unk22 = angleXZ(&pos, (Vec3s *)obj) & 0xFFF;
        }
        break;
    case 1:
        d.vx = obj->x - target->x;
        d.vy = obj->y - target->y;
        d.vz = obj->z - target->z;
        dist = func_80043B0C(&d);
        pos.x = target->x + (d.vx << 10) / dist;
        pos.y = target->y + (d.vy << 10) / dist;
        pos.z = target->z + (d.vz << 10) / dist;
        obj->unk22 = angleXZ(&pos, (Vec3s *)obj) & 0xFFF;
        break;
    case 2:
        pos.x = target->x;
        pos.y = target->y;
        pos.z = target->z;
        obj->unk22 = angleXZ(&pos, (Vec3s *)obj) & 0xFFF;
        break;
    case 3:
        route->unk12 = 5;
        obj->unkE2 = 0;
        if (obj->rot.vy == obj->unk22) {
            route->mode = 0;
        }
        break;
    default:
        dist = 0x1000;
        obj->unkDA = 999;
        obj->unkEA = 0;
        break;
    }
    node = &D_800A3084[obj->unkD8];
    circle = 0;
    if (node->unk18 != 0 && node->unk16 == 0) {
        circle = -(route->mode != 2);
    }
    func_80065F10((Unk80065B74 *)obj, circle);
    obj->rot.vy = stepAngleTowards(obj->rot.vy, obj->unk22, 0x80) & 0xFFF;
    if (route->mode != 2) {
        if ((dist > 0x600 && obj->unkEA == 0) || (obj->unkDA > 90 && obj->unkEA == 0)) {
            obj->unkEA = (s16)randRange(20) + 50;
            obj->unkD4 = 0;
            obj->unkDA = 0;
            obj->unkE8++;
            obj->unkD6 = func_80039458((Unk80045164 *)obj);
            obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
        }
        if (route->unk16 >> 1 >= route->unk12) {
            route->unk12 = 0;
        }
        if (obj->rot.vy == obj->unk22 && route->unk12 == 0) {
            if (obj->unkEA != 0) {
                obj->unkEA--;
            }
            if (route->unk18 == 5) {
                obj->anim.speed = 0x100;
            } else {
                obj->anim.speed = 0xA4;
            }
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
                obj->unkD4 = 0;
                obj->unkDA = 0;
                obj->unkEA = (s16)randRange(20) + 40;
                if (obj->unkD8 == obj->unkDC) {
                    switch (route->unk18) {
                    case 1:
                        obj->unkDC = randomPathNode(obj->unkD8);
                        break;
                    case 2:
                    case 5:
                        if (D_801F7D50.unk0 == NULL) {
                            obj->unkDC = randomPathNode(obj->unkD8);
                        } else {
                            obj->unkDC = func_80039458((Unk80045164 *)target);
                        }
                        break;
                    case 3:
                        if (++obj->unkE6 >= route->count) {
                            obj->unkE6 = 0;
                        }
                        obj->unkDC = route->path[obj->unkE6];
                        break;
                    }
                }
                obj->unkD6 = obj->unkD8;
                obj->unkD8 = func_80043770(obj->unkD8, obj->unkDC);
            }
        }
    }
    obj->unkE2--;
    if (D_801F7D50.unk0 == NULL) {
        obj->unkE2++;
    }
    if (obj->unkE2 < 0) {
        obj->unkE2 = (s16)randRange(10) + 10;
        diff = angleXZ(target, (Vec3s *)obj);
        tmp = diff;
        diff -= (u16)obj->rot.vy + (u16)obj->unk104;
        diff = (diff << 20) >> 20;
        tmp = diff;
        if (ABS(diff) < obj->unk10A) {
            if (func_80042DD0((Vec3s *)obj, target, 0)) {
                switch (route->mode) {
                case 0:
                    route->mode = 1;
                    break;
                case 1:
                    lim = 0xC00;
                    if (route->unk18 == 5) {
                        lim = 0x800;
                    }
                    if (distanceXZ(target, (Vec3s *)obj) < lim) {
                        route->mode = 2;
                    }
                    break;
                case 2:
                    lim = 0x1000;
                    if (route->unk18 == 5) {
                        lim = 0xC00;
                    }
                    if (distanceXZ(target, (Vec3s *)obj) > lim) {
                        route->mode = 1;
                    } else if (route->unk16 == 0) {
                        gCurTask->saved = gCurTask->func;
                        gCurTask->func = func_80044E9C;
                        return;
                    }
                    break;
                }
            } else if (route->mode != 0) {
                switch (route->unk18) {
                case 1:
                    obj->unkD4 = 0;
                    obj->unkEA = (s16)randRange(20) + 40;
                    obj->unkDA = 0;
                    obj->unkD6 = func_80039458((Unk80045164 *)obj);
                    obj->unkDC = randomPathNode(obj->unkD6);
                    obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
                    route->mode = 0;
                    break;
                case 2:
                case 5:
                    obj->unkD4 = 0;
                    obj->unkEA = (s16)randRange(20) + 40;
                    obj->unkDA = 0;
                    obj->unkD6 = func_80039458((Unk80045164 *)obj);
                    obj->unkDC = func_80039458((Unk80045164 *)target);
                    obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
                    route->mode = 0;
                    break;
                case 3:
                    obj->unkD4 = 0;
                    obj->unkEA = (s16)randRange(20) + 40;
                    obj->unkDA = 0;
                    obj->unkD6 = func_80039458((Unk80045164 *)obj);
                    next = route->path[(s16)randRange(route->count)];
                    obj->unkDC = next;
                    obj->unkD8 = func_80043770(obj->unkD6, next);
                    route->mode = 0;
                    break;
                }
            }
        }
    }
    func_80031200((Unk80031200 *)obj);
    if (route->mode == 2 || route->unk16 == 0) {
        func_8003146C((Unk8003146C *)obj);
    } else {
        func_80031500((Unk80031500 *)obj);
    }
    obj->y = func_80023E80(obj, (s32 *)&tmp, (s32 *)&tmp);
    func_80031320((Unk80045164 *)obj);
    LoadAverageShort12((SVECTOR *)obj, &gCameraPos, 0x1000, -0x1000, &D_800A349C);
    ApplyMatrix(&D_801C0B64, &D_800A349C, &D_801C1EC4);
    RotMatrix(&obj->rot, &D_801FB868);
    SetRotMatrix(&D_801FB868);
    func_80070C9C(&D_801FB868, &D_801C1EC4);
    SetTransMatrix(&D_801FB868);
    D_800A34B4.vx = 0;
    D_800A34B4.vy = -0x600;
    D_800A34B4.vz = 0;
    z = RotTransPers(&D_800A34B4, (s32 *)sxy, &D_800A2EFC, &D_800A3394) >> 1;
    D_800A326C = z;
    if (z > 8 && z < D_800A2A22 + 0x200) {
        D_800A3104 = D_800A326C;
        dist = lerp12(0xC00, 0x600, z * 4);
        drawText(sxy[0], sxy[1], "BOSS", (s16)dist,
                      (s16)lerp12(0x600, 0x300, D_800A326C * 4), D_800A2A3C, D_800A2A40);
    }
    route->unk12 = 0;
    if (route->unk14 != 0) {
        switch (route->unk20) {
        case 0:
        case 2:
        case 3:
            break;
        case 1:
            route->wait = route->unk1C;
            route->unk18 = route->unk20;
            break;
        case 5:
            route->mode = 1;
            route->wait = route->unk1C;
            route->unk18 = route->unk20;
            break;
        case 4:
            D_800A61B0[8] = -1;
            break;
        case 6:
            D_800A61B0[7] = -1;
            break;
        }
        route->unk14--;
    }
    if (route->unk16 == 0 && obj->damage > 0) {
        obj->health -= obj->damage;
        if (obj->health <= 0) {
            sound[0] = 0x37;
            sound[1] = 0x3FFF;
            sound[2] = 0;
            sound[3] = 0x400;
            sound[4] = 0;
            sound[5] = 1;
            sound[3] = D_801C1EF6 + 0x400;
            func_8004FB78(sound);
            func_80049820(100000);
            D_800A328C = 0;
            *(void (**)())&gCurTask->func = func_80039858;
            D_801F7D58 = NULL;
            D_800A61B0[2] = -1;
        }
    }
    obj->damage = 0;
}

typedef struct {
    u16 unk0;
    s16 unk2;
    s16 unk4;
    u8 pad6[8];
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    u8 path[2];
} Unk80064D80_Sub;

typedef struct {
    u8 pad0[0x28];
    s16 unk28;
    u8 pad2A[0x82];
    s32 unkAC;
    u8 padB0[4];
    s32 unkB4;
    u8 padB8[0x1E];
    s16 unkD6;
    s16 unkD8;
    u8 padDA[2];
    s16 unkDC;
    u8 padDE[4];
    s16 unkE2;
    s16 unkE4;
    u8 padE6[0x2E];
    Unk80064D80_Sub sub;
} Unk80064D80;
extern void func_80065B74(Unk80065B74 *parent, s16 anim, s16 f2, s16 f4, s16 f102);

void func_80064D80(void) {
    Unk80064D80 *obj = (Unk80064D80 *)gCurTask->vals;
    Unk80064D80_Sub *sub = &obj->sub;
    Unk80045164 *tv;
    u8 *src;
    s16 anim, f2, f4, f5;
    s16 n, cnt, i, e;
    s32 *hdr;

    anim = 10;
    f2 = 4;
    f4 = 1;
    f5 = 0;
    if (D_801F7D50.unk0 == NULL) {
        tv = (Unk80045164 *)D_801F7D44->vals;
    } else {
        tv = (Unk80045164 *)D_801F7D50.unk0->vals;
    }
    switch (obj->unk28) {
    case 6:
        sub->unk18 = 1;
        sub->unk1C = 0;
        sub->unk1E = 1;
        sub->unk20 = 0;
        obj->unkDC = randomPathNode(obj->unkD6);
        break;
    case 12:
        anim = 11;
        f2 = 6;
        sub->unk18 = 2;
        sub->unk1C = 600;
        sub->unk1E = 2;
        sub->unk20 = 1;
        f4 = 3;
        f5 = 0;
        if (D_801F7D50.unk0 == NULL) {
            obj->unkDC = randomPathNode(obj->unkD6);
        } else {
            obj->unkDC = func_80039458(tv);
        }
        break;
    case 15:
        anim = 13;
        f2 = 6;
        sub->unk18 = 1;
        sub->unk1C = 600;
        sub->unk1E = 1;
        sub->unk20 = 5;
        f4 = 2;
        f5 = 0;
        obj->unkDC = randomPathNode(obj->unkD6);
        break;
    case 16:
        e = sub->unk0;
        cnt = (e << 1) + 1;
        n = e << 1;
        src = D_800A32EC;
        src += ((s32 *)D_800A32EC)[n];
        hdr = (s32 *)D_800A32EC;
        sub->unk1A = hdr[cnt];
        for (i = 0; i < ((s32 *)D_800A32EC)[cnt]; i++) {
            sub->path[i] = *src++;
        }
        anim = 13;
        f4 = 4;
        sub->unk18 = 3;
        sub->unk1C = 900;
        sub->unk1E = 3;
        sub->unk20 = 4;
        obj->unkD6 = sub->path[0];
        obj->unkDC = sub->path[1];
        f2 = 6;
        f5 = 0;
        break;
    case 17:
        anim = 15;
        f4 = 2;
        sub->unk18 = 1;
        sub->unk1C = 600;
        sub->unk1E = 2;
        sub->unk20 = 6;
        f2 = 10;
        f5 = 0;
        obj->unkDC = randomPathNode(obj->unkD6);
        break;
    }
    func_80065B74((Unk80065B74 *)obj, anim, f2, f4, f5);
    sub->unk16 = 5;
    sub->unk14 = 0;
    sub->unk10 = 0;
    sub->unk12 = 0;
    sub->unkE = 0;
    sub->unk2 = 0;
    sub->unk4 = 30;
    obj->unkAC = 140;
    obj->unkB4 = 140;
    obj->unkE2 = randRange(20) + 20;
    obj->unkE4 = 0;
    obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
    D_800A328C = -1;
    func_80065F10((Unk80065B74 *)obj, 0);
    gCurTask->func = func_80064088;
}

typedef struct {
    u8 pad0[0x16];
    s16 unk16;
    u8 pad18[6];
    s16 unk1E;
} Unk80065094_Sub;

typedef struct {
    u8 pad0[0x114];
    Unk80065094_Sub sub;
} Unk80065094_Obj;

typedef struct {
    u8 pad0[0x16];
    s16 count;
} Unk80065094_Owner;
extern Unk80065094_Obj *D_801D20CC[];

void func_80065094(Unk80065094_Owner *owner, Unk80065094_Obj *obj) {
    Unk80065094_Sub *sub = &obj->sub;
    s16 i = 4;
    s16 n;

    while (1) {
        if (D_801D20CC[i] == NULL) {
            sub->unk1E = 0;
            sub->unk16 = i * 0x333;
            D_801D20CC[i] = obj;
            owner->count++;
            return;
        }
        n = i--;
        if (n == 0) break;
    }
}

typedef struct {
    u8 pad0[0x10];
    s16 state;
    s16 unk12;
} Unk80065110_LeaderSub;

typedef struct {
    s16 x, y, z;
    u8 pad6[0xD2];
    s16 unkD8;
    u8 padDA[0x3A];
    Unk80065110_LeaderSub sub;
} Unk80065110_Leader;

typedef struct {
    s16 unk0;
    s16 state;
    s16 unk4;
    s16 unk6;
    u8 pad8[2];
    s16 unkA;
    s16 unkC;
    u8 padE[2];
    Unk80065110_Leader *leader;
    s16 radius;
    s16 angle;
    u8 pad18[2];
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
} Unk80065110_Sub;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 pad6[2];
    s16 unk8;
    s16 unkA;
    s16 unkC;
    u8 padE[4];
    s16 yaw;
    u8 pad14[0xE];
    s16 unk22;
    u8 pad24[4];
    s16 unk28;
    u8 pad2A[0x12];
    s16 unk3C;
    u8 pad3E[2];
    s16 unk40;
    u8 pad42[2];
    s16 unk44;
    u8 pad46[6];
    s16 unk4C;
    s16 unk4E;
    s16 unk50;
    u8 pad52[0x12];
    Anim anim;
    u8 pad84[0x3A];
    s16 damage;
    u8 padC0[0x14];
    s16 unkD4;
    s16 unkD6;
    s16 unkD8;
    s16 unkDA;
    s16 unkDC;
    u8 padDE[4];
    s16 unkE2;
    s16 unkE4;
    u8 padE6[4];
    s16 unkEA;
    u8 padEC[6];
    s16 health;
    s16 unkF4;
    u8 padF6[0x1E];
    Unk80065110_Sub sub;
    u8 pad134[0x24];
    s16 unk158;
} Unk80065110;

void func_80065110(void) {
    Unk80065110 *obj = (Unk80065110 *)gCurTask->vals;
    Unk80065110_Leader *leader = obj->sub.leader;
    Unk80065110_Sub *sub = &obj->sub;
    Unk80065110_LeaderSub *lsub;
    PathNode *node;
    SVECTOR unused;
    SVECTOR at;
    Vec3s pos;
    s32 tmp;
    s32 dist;
    s16 step;
    s16 a;

    func_8003E384((Unk80045164 *)obj);
    func_8002A270((Vec3s *)obj, 4);
    if (D_801F7D58 == NULL) {
        obj->unkDC = randomPathNode(-1);
        obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
        obj->unkE2 = randRange(20) + 20;
        obj->unkE4 = 0;
        obj->unk28 = 7;
        obj->sub.unk0 = 0;
        obj->sub.state = 0;
        obj->sub.unk4 = 0;
        gCurTask->func = func_80046030;
        obj->unk2 = func_80023E80(obj, &tmp, &tmp);
        func_80031200((Unk80031200 *)obj);
        func_8003146C((Unk8003146C *)obj);
        obj->unk2 = func_80023E80(obj, &tmp, &tmp);
        func_80031320((Unk80045164 *)obj);
        setAnim(&obj->anim, D_8007C560[obj->unkF4], -1, 0x52, 4);
        return;
    }
    lsub = &leader->sub;
    switch (obj->sub.state) {
    case 0:
        obj->yaw = stepAngleTowards(obj->yaw, obj->sub.angle, 0x50) & 0xFFF;
        if (leader->sub.unk12 == 0 && leader->sub.state != 2) {
            setAnim(&obj->anim, D_8007C560[obj->unkF4], 0, 0x52, 8);
            obj->sub.state = 1;
        } else if (sub->unk1A != 0 && lsub->state == 2) {
            setAnim(&obj->anim, D_8007C560[obj->unkF4], 0, 0x52, 8);
            sub->state = 1;
        }
        advanceAnim(&obj->anim);
        break;
    case 1:
        pos.x = leader->x + ((D_800854C0[obj->sub.angle & 0xFFF] * obj->sub.radius) >> 12);
        pos.y = leader->y;
        pos.z = leader->z + ((D_800854C0[(obj->sub.angle + 0x400) & 0xFFF] * obj->sub.radius) >> 12);
        dist = distanceXZ((Vec3s *)obj, &pos);
        a = angleXZ(&pos, (Vec3s *)obj) & 0xFFF;
        obj->unk22 = a;
        obj->yaw = stepAngleTowards(obj->yaw, a, 0xA0) & 0xFFF;
        if (obj->sub.radius + 0x200 < dist) {
            obj->unkD6 = func_80039458((Unk80045164 *)obj);
            obj->unkDC = leader->unkD8;
            obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
            obj->unkD4 = 0;
            obj->unkEA = randRange(20) + 50;
            obj->unkDA = 0;
            obj->sub.unk4 = randRange(20) + 90;
            obj->sub.unk1C = -1;
            obj->sub.state = 2;
            obj->sub.unkA = 0;
        }
        obj->anim.speed = lerp12(0x84, 0x108, dist * 4);
        if (obj->anim.speed > 300) {
            obj->anim.speed = 300;
        }
        obj->unk4C = 0;
        obj->unk4E = 0;
        obj->unk50 = func_80031C58(&obj->anim);
        func_80039518((Unk80045EF4 *)obj);
        obj->unk0 += obj->unk3C;
        obj->unk2 += obj->unk40;
        obj->unk4 += obj->unk44;
        obj->unk8 = obj->unk0;
        obj->unkA = obj->unk2;
        obj->unkC = obj->unk4;
        advanceAnim(&obj->anim);
        if (leader->sub.state == 2) {
            if (obj->sub.unk1A != 0) {
                if (dist < 0x200) {
                    gCurTask->saved = gCurTask->func;
                    gCurTask->func = func_80044E9C;
                    return;
                }
            } else {
                setAnim(&obj->anim, D_8007C550[obj->unkF4], 0, 0x52, 8);
                obj->sub.state = 0;
            }
        }
        break;
    case 2:
        pos.x = leader->x + ((D_800854C0[obj->sub.angle & 0xFFF] * obj->sub.radius) >> 12);
        pos.y = leader->y;
        pos.z = leader->z + ((D_800854C0[(obj->sub.angle + 0x400) & 0xFFF] * obj->sub.radius) >> 12);
        getPathNodePos(obj->unkD8, &at);
        dist = distanceXZ((Vec3s *)obj, (Vec3s *)&at);
        a = angleXZ((Vec3s *)&at, (Vec3s *)obj) & 0xFFF;
        obj->unk22 = a;
        obj->yaw = stepAngleTowards(obj->yaw, a, 0xA0) & 0xFFF;
        leader->sub.unk12++;
        if (obj->unkEA != 0) {
            obj->unkEA--;
        }
        if ((dist > 0x600 && obj->unkEA == 0) || obj->unkDA > obj->sub.unk4) {
            obj->unkD6 = func_80039458((Unk80045164 *)obj);
            obj->unkDC = leader->unkD8;
            obj->unkD8 = func_80043770(obj->unkD6, func_80043CC4(obj->unkD8));
            obj->unkD4 = 0;
            obj->unkEA = randRange(20) + 50;
            obj->unkDA = 0;
            sub->unk4 = randRange(20) + 90;
            if (++sub->unkA >= 2) {
                setAnim(&obj->anim, D_8007C550[obj->unkF4], 0, 0x52, 8);
                sub->state = 3;
                sub->unkC = randRange(30) + 15;
            }
            break;
        }
        if (obj->yaw == obj->unk22) {
            obj->anim.speed = lerp12(0x84, 0x108, dist * 4);
            if (obj->sub.unk6 < obj->anim.speed) {
                obj->anim.speed = obj->sub.unk6;
            }
            obj->unk4C = 0;
            obj->unk4E = 0;
            obj->unk50 = func_80031C58(&obj->anim);
            func_80039518((Unk80045EF4 *)obj);
            obj->unk0 += obj->unk3C;
            obj->unk2 += obj->unk40;
            obj->unk4 += obj->unk44;
            obj->unk8 = obj->unk0;
            obj->unkA = obj->unk2;
            obj->unkC = obj->unk4;
            advanceAnim(&obj->anim);
            step = lerp12(obj->anim.speed * 4, 1, (s16)((dist << 12) / 1536));
            if (step < 0) {
                step = 0;
            }
            obj->unkD4 += step;
        } else {
            step = 0;
        }
        if (distanceXZ((Vec3s *)obj, (Vec3s *)leader) < 0x180) {
            sub->unk1C = 0;
            sub->state = 1;
            obj->unkDA = 0;
            sub->unk4 = randRange(20) + 90;
            obj->unkEA = randRange(20) + 50;
            if (sub->unk1E != 0) {
                func_80065094((Unk80065094_Owner *)lsub, (Unk80065094_Obj *)obj);
            }
        }
        if (obj->unkD4 >= 0x1000) {
            node = &D_800A3084[obj->unkD8];
            if (node->unk18 != 0 && node->unk16 == 0 && dist > 0x80) {
                obj->unkD4 -= step;
                obj->unkDA++;
            }
            if (dist > 0x140) {
                obj->unkD4 = 0x1000;
                obj->unkDA++;
            } else {
                obj->unkD4 = 0;
                obj->unkEA = randRange(20) + 50;
                obj->unkDA = 0;
                sub->unk4 = randRange(20) + 90;
                obj->unkDC = func_80039458((Unk80045164 *)leader);
                if (obj->unkD8 == obj->unkDC) {
                    sub->unk1C = 0;
                    sub->state = 1;
                    if (sub->unk1E != 0) {
                        func_80065094((Unk80065094_Owner *)lsub, (Unk80065094_Obj *)obj);
                    }
                }
                obj->unkD6 = obj->unkD8;
                obj->unkD8 = func_80043770(obj->unkD8, obj->unkDC);
            }
        }
        break;
    case 3:
        advanceAnim(&obj->anim);
        if (--obj->sub.unkC == 0) {
            obj->sub.state = 2;
            obj->sub.unkA = 0;
            setAnim(&obj->anim, D_8007C560[obj->unkF4], 0, 0x52, 8);
        }
        break;
    }
    obj->unk2 = func_80023E80(obj, &tmp, &tmp);
    func_80031200((Unk80031200 *)obj);
    func_8003146C((Unk8003146C *)obj);
    obj->unk2 = func_80023E80(obj, &tmp, &tmp);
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
        }
        obj->damage = 0;
    }
}

void func_80065B74(Unk80065B74 *parent, s16 anim, s16 f2, s16 f4, s16 f102) {
    Unk80065B74 *obj;
    Unk8003BA6C_Task *t;
    s16 i = 4;
    s16 j;

    do {
        t = createTask(func_80065110, 1, 0x164);
        if (t == NULL) {
            return;
        }
        obj = (Unk80065B74 *)t->data;
        obj->unk28 = 10;
        obj->unk62 = func_8003D890((Unk80045164 *)obj);
        D_801D20CC[i] = (Unk80065094_Obj *)obj;
        obj->parent = parent;
        obj->radius = 0x180;
        obj->angle = i * 0x333;
        obj->unk12C = 0;
        obj->unk130 = 0;
        obj->unk132 = 0;
        obj->unk116 = 1;
        obj->unk118 = randRange(20) + 90;
        obj->unk11A = randRange(40) + 280;
        obj->x = parent->x + ((D_800854C0[obj->angle & 0xFFF] * obj->radius) >> 12);
        obj->y = parent->y;
        obj->z = parent->z + ((D_800854C0[(obj->angle + 0x400) & 0xFFF] * obj->radius) >> 12);
        obj->unk10 = 0;
        obj->yaw = parent->yaw;
        obj->unk14 = 0;
        obj->unk18 = 0;
        obj->unk1A = 0;
        obj->unk1C = 0;
        obj->unk4C = 0;
        obj->unk4E = 0;
        obj->unk50 = 0;
        obj->unk30 = 0;
        obj->unk2C = 0;
        obj->unkA = obj->y;
        obj->unkC = obj->z;
        obj->unk112 = obj->yaw;
        obj->unk8 = obj->x;
        obj->anim.time = (s16)randRange(0x1000);
        obj->anim.speed = 0xA4;
        obj->anim.id = 0;
        obj->anim.blendState = 0;
        obj->unk9C = 0;
        obj->unk9E = 0;
        obj->unkA0 = 0;
        obj->unkA4 = 0;
        obj->unkA6 = 0;
        obj->unkA8 = 0;
        obj->unkAC = 200;
        obj->unkB0 = 0x340;
        obj->unkB4 = 200;
        obj->unkC0 = 0;
        obj->damage = 0;
        obj->unkC8 = 0;
        obj->unk104 = 0;
        obj->unk106 = 0;
        obj->unk108 = 1;
        obj->unkFE = 0;
        obj->unk94 = obj->x;
        obj->unk96 = obj->y;
        obj->unk98 = obj->z;
        obj->unkCB = obj->unk62;
        for (j = 0; j < 3; j++) {
            obj->grenades[i] = 0;
        }
        obj->unkF4 = f4;
        obj->unkD2 = 0x40;
        obj->health = f2;
        obj->unk102 = f102;
        obj->unk10A = 0x2A8;
        obj->unk10C = 0x1000;
        obj->unk110 = 8;
        obj->unkD6 = parent->unkD6;
        obj->fireDelay = 0;
        obj->unkEC = 3;
        obj->unk158 = 0;
        obj->grenades[0] = 100;
        obj->grenades[1] = 100;
        obj->grenades[2] = 100;
        func_80024D00((Obj80024D00 *)&obj->anim);
        setAnim(&obj->anim, 8, 0, 0xA4, 4);
        setAnim(&obj->anim, D_8007C560[obj->unkF4], 0, 0xA4, 4);
        func_80024B28((Obj80024D00 *)&obj->anim, anim);
        obj->unkDE = 0;
        obj->unkE0 = 0;
        obj->unkE8 = -1;
        obj->unk15C = 0;
        obj->unk15E = 0;
        obj->unk15A = 0;
        obj->unkEA = randRange(20) + 50;
    } while (i--);
}

typedef struct {
    u8 pad0[0x14];
    s16 radius;
    s16 angle;
    s16 ca;
} Unk80065F10_Sub;

void func_80065F10(Unk80065B74 *leader, s16 circle) {
    Unk80065B74 *e;
    Unk80065B74 *t;
    Unk80065B74 *m;
    Vec3s *player;
    s16 angle;
    s16 ca;
    s16 step;
    s16 alive;
    s16 i;
    s16 n;
    s16 dist;
    s32 best;
    s32 d;
    s16 nearest;
    SVECTOR pos;
    SVECTOR rot;
    SVECTOR unused2;
    VECTOR scale;
    Unk80065F10_Sub *es;
    VECTOR unused;
    Unk80065F10_Sub *sub = (Unk80065F10_Sub *)&leader->pad114;

    if (D_801F7D50.unk0 == NULL) {
        player = (Vec3s *)D_801F7D44->vals;
    } else {
        player = (Vec3s *)D_801F7D50.unk0->vals;
    }
    angle = (0x800 - angleXZ((Vec3s *)leader, player)) & 0xFFF;
    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    scale.vx = 100;
    scale.vy = 0x200;
    scale.vz = 100;
    pos.vx = leader->x;
    pos.vy = leader->y;
    pos.vz = leader->z;
    alive = 0;
    for (i = 0; i < 5; i++) {
        m = (Unk80065B74 *)D_801D20CC[i];
        if (m != NULL && m->unk12C == 0) {
            if (m->health <= 0) {
                m->unk12C = -1;
                sub->radius++;
                sub->angle--;
                D_801D20CC[i] = NULL;
            } else if (m->unk116 != 2) {
                alive++;
            }
        }
    }
    if (alive != 0) {
        step = 0x1000 / alive;
    } else {
        step = 0x200;
    }
    if (step > 0x400) {
        step = 0x200;
    }
    if (circle) {
        ca = -leader->yaw & 0xFFF;
        for (i = 0; i < 5; i++) {
            e = (Unk80065B74 *)D_801D20CC[i];
            if (e != NULL) {
                if (e->unk116 == 2) {
                    e->angle = ca;
                } else {
                    e->angle = stepAngleTowards(e->angle, ca, 0xC0);
                    ca = (ca + 0x800) & 0xFFF;
                }
            }
        }
    } else {
        for (i = 0; i < 5; i++) {
            m = (Unk80065B74 *)D_801D20CC[i];
            if (m != NULL) {
                if (m->unk116 == 2) {
                    m->angle = 0;
                } else {
                    m->angle = angle;
                    angle += step;
                }
            }
        }
    }
    nearest = 0;
    best = 0x7FFFFFFF;
    n = 0;
    dist = 400;
    i = 4;
    do {
        e = (Unk80065B74 *)D_801D20CC[i];
        if (e != NULL) {
            es = (Unk80065F10_Sub *)&e->pad114;
            if (e->unk12C == 0) {
                if (e->unk116 == 2) {
                    e->radius = 0;
                } else {
                    e->unk12E = 0;
                    if (circle && e->unk116 != 2) {
                        e->radius = stepTowards(e->radius, dist, 0x50);
                        if (n & 1) {
                            dist += 0x140;
                        }
                        n++;
                    } else if ((s16)func_800436E4((SVECTOR *)&((Unk80065B74 *)D_801D20CC[i])->unk94, 0x100) || alive < 4) {
                        es->radius = stepTowards(es->radius, 0x140, 0x50);
                    } else {
                        es->radius = stepTowards(es->radius, 0x200, 0x10);
                    }
                    d = distanceXZ(player, (Vec3s *)D_801D20CC[i]);
                    if (d < best) {
                        best = d;
                        nearest = i;
                    }
                }
    }
        }
    } while (i--);
    ((Unk80065B74 *)D_801D20CC[nearest])->unk12E = -1;
    for (i = 0; i < 5; i++) {
        t = (Unk80065B74 *)D_801D20CC[i];
        if (t != NULL && t->unk12C == 0 && t->unk116 != 2) {
            pos.vx = leader->x + ((D_800854C0[t->angle & 0xFFF] * t->radius) >> 12);
            pos.vz = leader->z + ((D_800854C0[(t->angle + 0x400) & 0xFFF] * t->radius) >> 12);
        }
    }
}

typedef struct Unk80066474 {
    u8 pad0[0x28];
    s16 unk28;
    u8 pad2A[0xAA];
    s16 unkD4;
    s16 unkD6;
    s16 unkD8;
    s16 unkDA;
    s16 unkDC;
    u8 padDE[4];
    s16 unkE2;
    s16 unkE4;
    u8 padE6[4];
    s16 unkEA;
    u8 padEC[0x28];
    s16 unk114;
    s16 unk116;
    s16 unk118;
    s16 unk11A;
    u8 pad11C[8];
    struct Unk80066474 *unk124;
    s16 unk128;
    s16 unk12A;
    s16 unk12C;
    u8 pad12E[2];
    s16 unk130;
    s16 unk132;
} Unk80066474;

void func_80066474(void) {
    Unk80066474 *obj = (Unk80066474 *)gCurTask->vals;
    Unk80066474 *other;
    SVECTOR unused[2];

    if (D_801F7D58 == NULL) {
        obj->unkDC = randomPathNode(-1);
        obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
        obj->unkE2 = randRange(20) + 20;
        obj->unkE4 = 0;
        obj->unk28 = 7;
        obj->unk114 = 0;
        obj->unk116 = 0;
        obj->unk118 = 0;
        gCurTask->func = func_80046030;
    } else {
        other = (Unk80066474 *)D_801F7D58->vals;
        obj->unk128 = 0x180;
        obj->unk124 = other;
        obj->unk12A = (s16)randRange(5) * 819;
        obj->unk12C = 0;
        obj->unkDC = other->unkD8;
        obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
        obj->unkD4 = 0;
        obj->unkEA = randRange(20) + 50;
        obj->unkDA = 0;
        obj->unk118 = randRange(20) + 90;
        obj->unk130 = -1;
        obj->unk132 = -1;
        obj->unk116 = 1;
        obj->unk11A = randRange(40) + 280;
        obj->unkE2 = randRange(10) + 10;
        gCurTask->func = func_80065110;
    }
}

void func_800665E8(void) {
    Obj80047314 *obj = (Obj80047314 *)gCurTask->vals;
    s16 *speed = &obj->unk114;
    SVECTOR unused[2];

    if (obj->unk116 >= 0) {
        obj->unk116 += 0x10;
    } else {
        obj->unk116 = 0;
    }
    speed[0] <<= 9;
    speed[9] = 0;
    obj->yaw = speed[0];
    obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
    obj->unkDA = func_80043D68(obj->unkD6, obj->unkD8, obj->unkD2);
    obj->unkE2 = randRange(0x14) + 0x14;
    obj->unkE4 = 0;
    setAnim(obj->unk64, D_8007C550[obj->unkF4], 0, 0x52, 0);
    gCurTask->func = func_800666C4;
}

typedef struct {
    s16 unk0;
    u8 pad2[0xE];
    s16 unk10;
    s16 unk12;
    s16 unk14;
} Unk800666C4_State;

typedef struct {
    u8 pad0[2];
    s16 unk2;
    u8 pad4[0xE];
    s16 unk12;
    u8 pad14[0x6C];
    s16 unk80;
    u8 pad82[0x82];
    s16 unk104;
    s16 unk106;
    s16 unk108;
    s16 unk10A;
    s16 unk10C;
    s16 unk10E;
    u8 pad110[4];
    Unk800666C4_State state;
} Obj800666C4;

void func_800666C4(void) {
    Obj800666C4 *obj = (Obj800666C4 *)gCurTask->vals;
    Unk80056ADC *pts = D_801F7D70->unk1C;
    Unk800666C4_State *st = &obj->state;
    s32 best_dist = 0x1000;
    s16 best = -1;
    s32 dist;
    s16 tmp;
    s16 i;

    func_8003E384((Unk80045164 *)obj);
    func_8002A270((Vec3s *)obj, 4);
    func_80031200(obj);
    func_8003146C(obj);
    obj->unk2 = func_80023E80(obj, (s32 *)&tmp, (s32 *)&tmp);
    func_80031320((Unk80045164 *)obj);

    for (i = 0; i < 20; i++) {
        if (D_801C08F8[i] != 0) {
            dist = distanceXZ((Vec3s *)obj, (Vec3s *)D_801C08F8[i]);
            if (dist < best_dist) {
                tmp = angleXZ((Vec3s *)D_801C08F8[i], (Vec3s *)obj);
                tmp -= obj->unk12 + obj->unk104;
                tmp = (tmp << 20) >> 20;
                if (ABS(tmp) < obj->unk10A) {
                    tmp = func_80042DD0(obj, D_801C08F8[i], 0);
                    if (tmp != 0) {
                        best = i;
                        best_dist = dist;
                    }
                }
            }
        }
    }

    if (best != -1) {
        st->unk14 = best;
        obj->unk104 = 0;
        obj->unk106 = 0;
        obj->unk108 = 100;
        obj->unk80 = obj->unk104;
        st->unk12 = 3;
    } else if (st->unk12 == 3) {
        st->unk12 = 1;
    }

    switch (st->unk12) {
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
            obj->unk80 = obj->unk104;
        }
        if (obj->unk10E == 0) {
            tmp = func_80056B8C((Vec3s *)obj, obj->unk10C);
            if (tmp != -1) {
                obj->unk10E = randRange(10) + 10;
                st->unk10 = angleXZ((Vec3s *)&pts->pos[tmp], (Vec3s *)obj);
                st->unk12 = 2;
                obj->unk104 = 0;
                obj->unk106 = 0;
                obj->unk108 = 0x20;
                obj->unk80 = obj->unk104;
            } else if (obj->unk12 != st->unk0) {
                st->unk12 = 1;
            }
        }
        break;
    case 1:
        obj->unk12 = stepAngleTowards(obj->unk12, st->unk0, 0x40);
        if (obj->unk12 == st->unk0) {
            st->unk12 = 0;
        }
        break;
    case 2:
        obj->unk12 = stepAngleTowards(obj->unk12, st->unk10, 0x80);
        if (obj->unk12 == st->unk10) {
            st->unk12 = 0;
        }
        break;
    case 3:
        if (D_801C08F8[st->unk14] != 0) {
            gCurTask->saved = gCurTask->func;
            gCurTask->func = func_80044E9C;
            return;
        }
        st->unk12 = 1;
        break;
    }

    if (obj->unk10E != 0) {
        obj->unk10E--;
    } else {
        obj->unk10E = randRange(4);
    }
    func_80049064((Unk80045164 *)obj, -1);
}

void func_80066AB0(SVECTOR *rot, SVECTOR *v, SVECTOR *base, SVECTOR *out) {
    VECTOR tmp;

    func_80023450(rot, &D_801FB868);
    ApplyMatrix(&D_801FB868, v, &tmp);
    out->vx = base->vx + tmp.vx;
    out->vy = base->vy + tmp.vy;
    out->vz = base->vz + tmp.vz;
}

void func_80066B44(SVECTOR *rot, SVECTOR *v, SVECTOR *base, SVECTOR *out) {
    VECTOR tmp;

    func_80023660(rot, &D_801FB868);
    ApplyMatrix(&D_801FB868, v, &tmp);
    out->vx = base->vx + tmp.vx;
    out->vy = base->vy + tmp.vy;
    out->vz = base->vz + tmp.vz;
}

void func_80066BD8(SVECTOR *rot, SVECTOR *v, SVECTOR *base, SVECTOR *out) {
    VECTOR tmp;

    RotMatrix(rot, &D_801FB868);
    ApplyMatrix(&D_801FB868, v, &tmp);
    out->vx = base->vx + tmp.vx;
    out->vy = base->vy + tmp.vy;
    out->vz = base->vz + tmp.vz;
}

typedef struct {
    u8 pad0[4];
    s32 unk4;
    u8 pad8[0xAC];
    s32 unkB4;
    s32 unkB8;
    s32 unkBC;
    u8 padC0[0x5A];
    s16 unk11A;
} Unk80066C6C;

void func_80066C6C(Unk80066C6C *obj) {
    s32 step;
    s32 limit;

    switch (obj->unk11A) {
    case 2:
    case 3:
        step = 0x300;
        limit = 30;
        obj->unkB8 = obj->unkB4 + 0x10000;
        break;
    case 1:
    case 4:
        step = 0xC00;
        limit = 120;
        obj->unkB8 = obj->unkB4 + 0x30000;
        break;
    default:
        step = 0;
        limit = 0;
        break;
    }
    obj->unk4 += obj->unkBC;
    if (obj->unk4 < obj->unkB8) {
        obj->unkBC = stepTowards(obj->unkBC, step, limit);
    } else {
        obj->unkBC = stepTowards(obj->unkBC, -step, limit);
    }
}

typedef struct {
    SVECTOR pos;
    u8 pad8[8];
    SVECTOR rot;
} Unk80066D40_Model;

typedef struct {
    s32 x, y, z;
    u8 padC[4];
    SVECTOR target;
    u8 pad18[8];
    SVECTOR rot;
    SVECTOR ang;
    SVECTOR vel;
    u8 pad38[8];
    Unk80066D40_Model *model;
    Obj part0;
    u8 pad74[8];
    Obj part1;
    u8 padAC[0x14];
    s32 snd;
    s16 idx;
    u8 padC6[0xA];
    s16 path[32];
    s16 count;
    s16 unk112;
    s16 unk114;
    s16 unk116;
    s16 unk118;
    s16 state;
    s16 unk11C;
    u16 unk11E;
    s16 unk120;
    u8 pad122[6];
    s32 unk128;
    s32 unk12C;
    s32 unk130;
    u8 pad134[8];
    s16 unk13C;
} Unk80066D40;
int abs(int);

void func_80066D40(void) {
    Unk80066D40 *obj = (Unk80066D40 *)gCurTask->vals;
    Unk80066D40_Model *model = obj->model;
    SVECTOR off = D_800A2BF0;
    SVECTOR unused = D_800A2BF8;
    SVECTOR base = D_800A2C00;
    SVECTOR mv;
    SVECTOR tgt;
    SVECTOR out;
    VECTOR v;
    Unk80032344 m;
    char buf[144];
    s32 a;
    s32 t;
    s32 dist;
    s32 roll;
    s32 heading;
    s16 d;
    s16 k;
    s16 n;
    s32 sn;
    s32 cs;

    m.rot.vx = obj->rot.vx;
    m.rot.vy = obj->rot.vy;
    m.rot.vz = obj->rot.vz + obj->unk114;
    m.pos.vx = obj->x >> 8;
    m.pos.vy = obj->y >> 8;
    m.pos.vz = obj->z >> 8;
    m.scale.vx = 0x5FFF;
    m.scale.vy = 0x5FFF;
    m.scale.vz = 0x5FFF;
    if (obj->state == 3) {
        getPathNodePos(obj->path[obj->idx - 1], &tgt);
        a = angleXZ((Vec3s *)&tgt, (Vec3s *)&m.pos);
    } else {
        a = angleXZ((Vec3s *)&obj->target, (Vec3s *)&m.pos);
    }
    obj->ang.vy = stepAngleTowards(obj->ang.vy, (s16)a, 0x10);
    t = (((u16)obj->rot.vy - a) << 20) >> 20;
    t *= 0x10000;
    roll = -(t >> 18);
    d = abs(roll - obj->unk114);
    t >>= 16;
    obj->unk116 = stepTowards(obj->unk116, d >> 5, 2);
    obj->unk114 = stepTowards(obj->unk114, roll, obj->unk116);
    d = lerp12(2, 0x40, abs(t));
    heading = (a << 20) >> 20;
    obj->unk112 = stepTowards(obj->unk112, d, 4);
    obj->rot.vy = stepAngleTowards(obj->rot.vy, heading, obj->unk112);
    dist = distanceXZ((Vec3s *)&obj->target, (Vec3s *)&m.pos);
    switch (obj->state) {
    case 0:
        if (obj->unk11E & 0x80) {
            drawText(0xA0, (D_800A33C4 >> 1) - 0x20, "PART ONE", 0x600, 0x140, D_800A2A40, D_800A2A3C);
            drawText(0xA0, D_800A33C4 >> 1, "DIE HARD", 0x800, 0x780, D_800A2A40, D_800A2A3C);
        } else {
            drawText(0xA0, D_800A33C4 >> 1, "DIE HARD TRILOGY", 0x800, 0x780, D_800A2A40, D_800A2A3C);
        }
        obj->unk11E++;
        if (dist < 0x800) {
            if (++obj->idx == obj->count) {
                obj->idx = 0;
            }
            getPathNodePos(obj->path[obj->idx], &obj->target);
            obj->unk11C--;
        }
        if (dist > 0xBE8) {
            obj->vel.vz = stepTowards(obj->vel.vz, 0x5DC0, 0x200);
        } else {
            obj->vel.vz = stepTowards(obj->vel.vz, 0x800, 0x200);
        }
        func_80043E14(&obj->ang, &obj->vel, &base, &mv);
        obj->x += mv.vx;
        obj->z += mv.vz;
        if (obj->unk120 != 0) {
            if (obj->unk11C == 0) {
                func_80052E18(8);
                obj->unk120 = 0;
            }
            if (*D_800A32AC != 0 && D_800A347C == 0) {
                D_800A350C->unk178E = 0;
                func_80052E18(7);
                obj->unk120 = 0;
            }
        }
        break;
    case 1:
        if (dist < 0x800) {
            k = obj->idx;
            if (++obj->idx == obj->count) {
                obj->idx = k;
                obj->state = 2;
            }
            getPathNodePos(obj->path[obj->idx], &obj->target);
        }
        if (dist > 0xBE8) {
            obj->vel.vz = stepTowards(obj->vel.vz, 0x5DC0, 0x200);
        } else {
            obj->vel.vz = stepTowards(obj->vel.vz, 0x800, 0x200);
        }
        func_80043E14(&obj->ang, &obj->vel, &base, &mv);
        obj->x += mv.vx;
        obj->z += mv.vz;
        break;
    case 2:
        if (dist < 0x80) {
            obj->state = 3;
            obj->unk118 = 500;
        } else {
            obj->vel.vz = stepTowards(obj->vel.vz, 0x800, 0x100);
            func_80043E14(&obj->ang, &obj->vel, &base, &mv);
            obj->x += mv.vx;
            obj->z += mv.vz;
        }
        break;
    case 3:
        if (D_800A2F74 == 0 && D_800A32F4 == 0) {
            obj->unk118 = 0;
            obj->state = 4;
            obj->idx--;
            getPathNodePos(obj->path[obj->idx], &obj->target);
        }
        obj->vel.vz = stepTowards(obj->vel.vz, 0, 0x100);
        obj->unk114 = stepTowards(obj->unk114, 0, 8);
        obj->x = stepTowards(obj->x, obj->target.vx << 8, 0x100);
        obj->x = stepTowards(obj->z, obj->target.vz << 8, 0x100);
        break;
    case 4:
        if (dist < 0x800) {
            if (--obj->idx < 0) {
                stopVoice(obj->snd);
                obj->unk13C = -1;
                removeCurrentTask();
                return;
            }
            getPathNodePos(obj->path[obj->idx], &obj->target);
        }
        if (dist > 0xBE8) {
            obj->vel.vz = stepTowards(obj->vel.vz, 0x5DC0, 0x200);
        } else {
            obj->vel.vz = stepTowards(obj->vel.vz, 0x800, 0x200);
        }
        func_80043E14(&obj->ang, &obj->vel, &base, &mv);
        obj->x += mv.vx;
        obj->z += mv.vz;
        break;
    }
    m.data = (u8 *)D_801D7228;
    model->pos.vx = m.pos.vx;
    model->pos.vy = m.pos.vy;
    model->pos.vz = m.pos.vz;
    model->rot.vx = m.rot.vx;
    model->rot.vy = m.rot.vy;
    model->rot.vz = m.rot.vz;
    m.rot.vy = -m.rot.vy;
    if (obj->unk13C == 0) {
        D_800A2F14 = -1;
        D_800A3224 = -1;
        m.pos.vy += 0x700;
        func_80032344(&m, 2);
        m.pos.vy -= 0x700;
    }
    m.rot.vy = -m.rot.vy;
    func_80066B44(&m.rot, &off, &m.pos, &out);
    m.rot.vx = 0;
    if (obj->unk13C == 0) {
        func_80067A30(D_801D7238, &out, &m.rot);
    }
    func_80066C6C((Unk80066C6C *)obj);
    n = -obj->rot.vy;
    obj->part0.fA = obj->part1.fA = n;
    sn = (D_800854C0[n & 0xFFF] * 128) >> 12;
    cs = (D_800854C0[(n + 0x400) & 0xFFF] * 128) >> 12;
    obj->part0.x = m.pos.vx + sn;
    obj->part0.y = m.pos.vy + 0x100;
    obj->part0.z = m.pos.vz + cs;
    func_80042538(&obj->part0);
    sn = (D_800854C0[obj->part1.fA & 0xFFF] * 5) >> 3;
    cs = (D_800854C0[(obj->part1.fA + 0x400) & 0xFFF] * 5) >> 3;
    obj->part1.x = m.pos.vx - sn;
    obj->part1.y = m.pos.vy + 0x348;
    obj->part1.z = m.pos.vz - cs;
    func_80042538(&obj->part1);
    if (obj->unk13C == 0) {
        obj->unk128 = func_80050974(&m.pos, 0x2000);
        obj->unk12C = func_800508F0(&m.pos);
        if (obj->unk128 < 0x800) {
            obj->unk128 = 0x800;
        }
        if (obj->state == 3) {
            obj->unk130 = stepTowards(obj->unk130, 0x400, 8);
        } else {
            obj->unk130 = stepTowards(obj->unk130, 0x800, 0x20);
        }
        setVoicePitch(obj->snd, obj->unk130);
        func_80050158(obj->snd, obj->unk128, obj->unk12C);
    }
}

INCLUDE_RODATA("asm/dh1/nonmatchings/actor/boss", D_8007B564);

INCLUDE_SDATA("asm/dh1/nonmatchings/actor/boss", D_800A2BF0);

INCLUDE_SDATA("asm/dh1/nonmatchings/actor/boss", D_800A2BF8);

INCLUDE_SDATA("asm/dh1/nonmatchings/actor/boss", D_800A2C00);

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u8 pad6[2];
    s16 unk8;
    s16 unkA;
    s16 unkC;
    u8 padE[0xA];
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    u8 pad24[6];
    s16 unk2A;
    s16 unk2C;
    u8 pad2E[0xA];
} Unk80067670_Sub;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    u8 padC[4];
    SVECTOR unk10;
    u8 pad18[2];
    s16 unk1A;
    u8 pad1C[4];
    s16 unk20;
    s16 unk22;
    s16 unk24;
    u8 pad26[2];
    s16 unk28;
    s16 unk2A;
    s16 unk2C;
    u8 pad2E[2];
    s16 unk30;
    s16 unk32;
    s16 unk34;
    u8 pad36[0xA];
    void *unk40;
    Unk80067670_Sub a;
    Unk80067670_Sub b;
    s32 unkB4;
    s32 unkB8;
    s32 unkBC;
    s32 unkC0;
    s16 unkC4;
    u8 padC6[6];
    s16 unkCC;
    s16 unkCE;
    s16 path[32];
    s16 count;
    s16 unk112;
    s16 unk114;
    s16 unk116;
    u8 pad118[2];
    s16 unk11A;
    s16 unk11C;
    s16 unk11E;
    s16 unk120;
    u8 pad122[2];
    s32 params[6];
    s16 unk13C;
} Unk80067670;

typedef struct {
    u8 pad0[0x114];
    s16 unk114[0x12];
} Unk80067670_Player;

typedef struct {
    u8 pad0[0xC];
    u16 unkC;
} Unk80067670_Arg;

void func_80067670(Unk80067670_Arg *arg) {
    s16 *ps = ((Unk80067670_Player *)D_801F7D44->vals)->unk114;
    Unk8003BA6C_Task *task;
    Unk80067670 *d;
    Unk80045164 *e;
    SVECTOR v;
    s32 tmp;
    u8 *src;
    s16 i;
    s16 j;
    s16 start;

    task = createTask(func_80066D40, 1, 0x140);
    if (task == NULL) {
        return;
    }
    task->unk28 = 0xFF;
    task->unk29 = 0x80;
    task->unk2A = 0;
    d = (Unk80067670 *)task->data;
    task = createTask(func_80067A28, 1, 0x164);
    if (task == NULL) {
        return;
    }
    D_801F7D78 = task;
    e = *(Unk80045164 **)((u8 *)task + 0x1C);
    e->unk28 = -1;
    e->unk62 = func_8003D890(e);
    d->unk40 = e;
    i = arg->unkC * 2;
    src = D_800A32EC;
    src += ((s32 *)D_800A32EC)[i++];
    d->count = ((s32 *)D_800A32EC)[i];
    if (D_800A329C != 0) {
        start = 0;
    } else {
        start = d->count - 3;
    }
    for (j = 0; j < ((s32 *)D_800A32EC)[i]; j++) {
        d->path[j] = *src++;
    }
    getPathNodePos(d->path[start], &v);
    d->unk0 = v.vx << 8;
    d->unk8 = v.vz << 8;
    getPathNodePos(d->path[start + 1], &d->unk10);
    d->unkC4 = start + 1;
    d->unk20 = 0;
    d->unk22 = angleXZ((Vec3s *)&d->unk10, (Vec3s *)&v);
    d->unk24 = 0;
    getPathNodePos(d->path[d->count - 1], &v);
    d->unkB4 = (s16)func_80023E80(&v, &tmp, &tmp) << 8;
    d->unkB8 = d->unk4 = d->unkB4 + 0x80000;
    d->unkCC = 0;
    d->unkBC = 0;
    d->unkCE = 0xC00;
    d->unk30 = 0;
    d->unk32 = 0;
    d->unk34 = 0;
    d->unk28 = 0;
    d->unk2A = 0;
    d->unk2C = 0;
    d->unk112 = 0;
    d->unk114 = 0;
    d->unk116 = 0;
    d->unk13C = 0;
    if (D_800A329C != 0 && D_800A30C4 == 0) {
        d->unk11A = 0;
        d->unk11C = 0x708;
        d->unk11E = 0;
        d->unk120 = -1;
        d->unk13C = -1;
        d->unk11C = d->count + 2;
        D_800A3174 = -1;
        D_800A30C4 = -1;
        D_800A34F8 = 0x600;
        D_800A3574 = e->unk62;
        ps[0x11] = 0x100;
    } else {
        d->unk11A = 1;
    }
    d->a.x = d->unk0;
    d->a.y = d->unk4 + 0x100;
    d->a.z = d->unk8;
    d->a.unk8 = 0;
    d->a.unkA = d->unk1A;
    d->a.unkC = 0;
    d->a.unk2A = 0;
    d->a.unk2C = 0;
    d->a.unk18 = 0x280;
    d->a.unk1C = 0x400;
    d->a.unk20 = 0x5C8;
    d->b.x = d->unk0;
    d->b.y = d->unk4 + 0x100;
    d->b.z = d->unk8;
    d->b.unk8 = 0;
    d->b.unkA = d->unk1A;
    d->b.unkC = 0;
    d->b.unk2A = 0;
    d->b.unk2C = 0;
    d->b.unk18 = 0x100;
    d->b.unk1C = 0x200;
    d->b.unk20 = 0x600;
    if (d->unk13C == 0) {
        d->params[0] = 0x3E;
        d->params[1] = 0x3FFF;
        d->params[2] = 0;
        d->params[3] = 0x400;
        d->params[4] = 0;
        d->params[5] = 0;
        d->unkC0 = func_8004FB78(d->params);
    }
}

void func_80067A28(void) {
}

typedef struct {
    u8 pad0[0x12];
    u16 type;
} Unk80067A30_Prim;

typedef struct {
    s16 x, y, z;
    char pad6[2];
    s16 rx, ry, rz;
    char padE[0xA];
    s32 sx, sy, sz;
} Unk80067A30_Obj;
extern Unk80067A30_Obj D_800A8000;
extern void (*D_8008009C[])(Unk80067A30_Prim *);

s32 func_80067A30(Unk80067A30_Prim *p, SVECTOR *pos, SVECTOR *ang) {
    s16 sxy[2];
    VECTOR scale = D_8007B564;
    MATRIX m;
    SVECTOR rot;
    s16 z;

    PushMatrix();
    D_800A349C.vx = pos->vx - gCameraPos.vx;
    D_800A349C.vy = pos->vy - gCameraPos.vy;
    D_800A349C.vz = pos->vz - gCameraPos.vz;
    ApplyMatrix(&D_801C0B64, &D_800A349C, &D_801C1EC4);
    rot.vx = 0;
    rot.vz = 0;
    rot.vy = D_800A30DC * 500;
    D_800A8000.x = pos->vx;
    D_800A8000.y = pos->vy - 0x40;
    D_800A8000.z = pos->vz;
    D_800A8000.rx = 0;
    D_800A8000.ry = -rot.vy;
    D_800A8000.rz = 0;
    D_800A8000.sx = 0x800;
    D_800A8000.sy = 0x80;
    D_800A8000.sz = 0x800;
    func_80042538((Obj *)&D_800A8000);
    func_80023660(ang, &m);
    MulMatrix2(&D_801C0B64, &m);
    func_8002384C(&rot, &D_801FB868);
    MulMatrix2(&m, &D_801FB868);
    ScaleMatrix(&D_801FB868, &scale);
    SetRotMatrix(&D_801FB868);
    func_80070C9C(&D_801FB868, &D_801C1EC4);
    SetTransMatrix(&D_801FB868);
    z = RotTransPers((SVECTOR *)&D_800A2A10, (s32 *)sxy, &D_800A2EFC, &D_800A3394) >> 1;
    if ((D_800A3394 & ~0x1FFF) || z < 0x20 || z >= 0x980 || sxy[0] < -0x50 || sxy[0] > 0x190 || sxy[1] < -0x50 || sxy[1] > 0x190) {
        PopMatrix();
        return -1;
    }
    p = (Unk80067A30_Prim *)((u8 *)p + 8);
    do {
        D_8008009C[p->type & 0x1F](p);
    } while (!(p++->type & 0x80));
    PopMatrix();
    return 0;
}
