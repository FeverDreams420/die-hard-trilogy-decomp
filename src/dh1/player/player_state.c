#include "common.h"
#include "psyq/libgte.h"
#include "dh1/object.h"
#include "dh1/psyq.h"
#include "dh1/vec.h"
#include "dh1/actor/character.h"
#include "dh1/actor/enemy.h"
#include "dh1/actor/hostage.h"
#include "dh1/engine/sound.h"
#include "dh1/gfx/camera.h"
#include "dh1/gfx/model.h"
#include "dh1/level/collision.h"
#include "dh1/main.h"
#include "dh1/object/weapon.h"
#include "dh1/player/player.h"
#include "dh1/player/player_state.h"
#include "dh1/ui/cheat.h"
#include "dh1/ui/high_score.h"
#include "dh1/ui/hud.h"
#include "dh1/ui/menu.h"
#include "dh1/ui/title.h"

extern s32 D_800A2EE0;
extern s32 D_800A3034;
s16 advanceAnim(Anim *anim);
extern void func_8003E384(Unk80045164 *obj);
void func_8005A22C(SVECTOR *pos, s16 arg1);

void func_8005CD64(PlayerObj *obj) {
}

void func_8005CD6C(PlayerObj *obj) {
    s16 anims[5] = { 0x1B, 0x18, 0x19, 0x1A, 0x1C };
    Unk8005B554_114 *st = &obj->unk114;
    s32 params[6];
    s16 id = 5;
    s16 sound = 0;
    s16 i;

    if (obj->damage == 0) {
        return;
    }
    D_800A2E84 = 0;
    obj->unk4C = 0;
    obj->unk50 = 0;
    obj->state = 9;
    obj->anim.unk14 |= 1;
    setAnim(&obj->anim, 0x27, 0, 0x148, 0);
    if (D_801C1ED4[0] != 0) {
        obj->damage = 0;
    }
    if (obj->damage < 0) {
        obj->damage = 0;
    }
    if (obj->unk100 != 0) {
        D_801D2068.unk2E.unk0 = 7;
        obj->unk100 -= obj->damage;
        if (obj->unk100 > 0) {
            obj->damage = 0;
            return;
        }
        obj->damage += obj->unk100;
        obj->unk100 = 0;
    }
    obj->health -= obj->damage;
    if (obj->health < 0) {
        if (D_801D2068.unk2E.lives == 0) {
            setAnim(&obj->anim, anims[(s16)randRange(5)], 0, 0xA4, 1);
            obj->anim.unk14 = 1;
            func_8005A22C((SVECTOR *)obj, 0);
            obj->state = 10;
            obj->health = 0;
            D_801D2068.unk8[0] = 3;
            D_801D2068.unk8[1] = 3;
            D_801D2068.unk8[2] = 3;
            D_801D2068.unk8[3] = 3;
            D_801D2068.unk2E.lives--;
            sound = -1;
            id = 0x29;
            obj->anim.prevTime = obj->anim.time;
        } else {
            D_801D2068.unk2E.lives--;
            D_801D2068.unk2E.unkE = 5;
            obj->health = 12;
            for (i = 0; i < 4; i++) {
                D_801D2068.unk8[i] = 0;
            }
            st->unk3E = 150;
        }
    } else {
        if (D_801D2068.unk2E.lives == 0 && obj->health == 0) {
            params[0] = 0x23;
            params[1] = 0x3FFF;
            params[2] = 0;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 1;
            params[3] += D_801C1EF0.unk6;
            func_8004FB78(params);
        } else if (D_801D2068.unk2E.lives == 0 && obj->health == 1) {
            params[0] = 0x31;
            params[1] = 0x3FFF;
            params[2] = 0;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 1;
            params[3] += D_801C1EF0.unk6;
            func_8004FB78(params);
        } else if (st->unk4 != 0) {
            params[0] = 0x24;
            params[1] = 0x3FFF;
            params[2] = 0;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 1;
            params[3] += D_801C1EF0.unk6;
            func_8004FB78(params);
            st->unk4 = 0;
        } else {
            sound = -1;
            id = 5;
        }
        i = 0;
        while (obj->damage != 0) {
            if (D_801D2068.unk8[i] != 3) {
                D_801D2068.unk8[i]++;
                obj->damage--;
            } else {
                i++;
            }
        }
    }
    obj->damage = 0;
    if (sound != 0) {
        params[0] = id;
        params[1] = 0x3FFF;
        params[2] = 0;
        params[3] = (s16)randRange(0xC0) + 0x3A0;
        params[4] = 0;
        params[5] = 0;
        func_8004FB78(params);
    }
}

s32 func_8005D170(PlayerObj *obj) {
    switch (obj->state) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 12:
        return -1;
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
        return 0;
    }
    return 0;
}

void func_8005D1B4(void) {
    PlayerObj *obj = (PlayerObj *)gCurTask->vals;
    s32 params[6];
    s16 sounds[7] = { 11, 11, 12, 13, 14, 12, 15 };
    s16 weapons[7] = { 0, 15, -1, 30, 30, -1, 30 };
    Unk8005B554_114 *st;
    s16 hit;
    VECTOR unused[3];

    func_8003E384((Unk80045164 *)obj);
    func_8006B350(0xF2000001);
    st = &obj->unk114;
    if (st->unk3E != 0) {
        st->unk3E--;
    }
    if (!(st->unk3E & 1)) {
        func_80031320((Unk80045164 *)obj);
    }
    if ((gPadPressed[0] & 0x20) && obj->state != 7) {
        func_8005C8D0(obj);
    }
    if (gPadPressed[0] & 0x800) {
        func_8005CD64(obj);
    }
    switch (obj->state) {
    case 0:
        func_8005C38C(obj);
        break;
    case 1:
        func_8005BD54(obj);
        break;
    case 2:
        func_8005BFCC(obj);
        break;
    case 3:
        func_8005CA3C(obj);
        break;
    case 4:
        func_8005C658(obj);
        break;
    case 5:
        func_8005C244(obj);
        break;
    case 6:
        func_8005C2E8(obj);
        break;
    case 7:
        func_8005C7C4(obj);
        break;
    case 9:
        func_8005C978(obj);
        break;
    case 10:
        func_8005CA44(obj);
        break;
    case 11:
        func_8005CA98(obj);
        break;
    case 12:
    case 13:
        func_8005CB00(obj);
        break;
    }
    if (obj->state != 0) {
        D_800A311C = 0;
    }
    hit = func_8005D170(obj);
    func_8005ABA8(obj);
    if (D_801C1ED6 != 0) {
        func_80043308((Vec3s *)&obj->probex);
    }
    if (D_801C1ED8 != 0) {
        func_800433F4();
    }
    if (st->unk2 != 0) {
        st->unk2--;
    }
    if (hit != 0 && st->unk2 == 0) {
        func_8005CD6C(obj);
    } else {
        obj->damage = 0;
    }
    if ((s16)advanceAnim(&obj->anim) != 0) {
        D_800A2E84 = -1;
    }
    D_800A2FBC = 0x7FFFFFFF;
    D_800A3534 = NULL;
    if (st->unkC != 0) {
        if (--st->unkC == 0) {
            if (st->unkE != 0) {
                st->unkC = 15;
                st->unkE = 0;
                params[0] = sounds[obj->weapon];
                params[1] = 0x3FFF;
                params[2] = 0;
                params[3] = 0x400;
                params[4] = 0;
                params[5] = 0;
                func_8004FB78(params);
            }
            if (st->unkC == 0 && st->unkE == 0 && weapons[obj->weapon] != -1) {
                obj->ammo = weapons[obj->weapon];
            }
        }
    }
    if (D_801C1EF0.unk8 != 0 && obj->weapon != D_801C1EF0.unk8) {
        func_80051778(D_801C1EF0.unk8, -1);
        obj->ammo = 999;
        obj->weapon = D_801C1EF0.unk8;
        if (D_801C1EF0.unk8 == 1) {
            D_801C1EF0.unk8 = 0;
        }
    }
    if (D_801C1EF0.unkA != 0) {
        obj->grenades[0] = 50;
        obj->grenades[1] = 50;
        obj->grenades[2] = 50;
        D_801C1EF0.unkA = 0;
    }
}

void func_8005D610(void) {
    PlayerObj *obj = (PlayerObj *)gCurTask->vals;
    s32 params[6];

    D_800A2E84 = 0;
    D_800A2EE0 = 0;
    D_800A3034 = 0;
    obj->unk114.unk2 = 0;
    obj->state = 0;
    obj->anim.speed = 0;
    obj->unk4C = 0;
    obj->unk4E = 0;
    obj->unk50 = 0;
    setAnim(&obj->anim, D_8007C570[obj->weapon], 0, 200, 3);
    obj->damage = 0;
    obj->unk30 = 0;
    obj->unk2E = 0;
    obj->unk114.unk4 = -1;
    obj->unk114.unk6 = 0;
    obj->unk114.unkA = 0;
    obj->unk114.unkC = 0;
    obj->unk114.unkE = 0;
    func_80031320((Unk80045164 *)obj);
    gCurTask->func = func_8005D1B4;
    D_800A3174 = -1;
    obj->unkC6 = -1;
    D_800A3574 = obj->unk62;
    switch (D_800A307C) {
    case 0:
    case 3:
    case 8:
    case 13:
    case 18:
    case 22:
        params[0] = 0x35;
        params[1] = 0x3FFF;
        params[2] = 0;
        params[3] = 0x400;
        params[4] = 0;
        params[5] = 1;
        params[3] = D_801C1EF6 + 0x400;
        func_8004FB78(params);
        break;
    }
    D_800A336C = obj->unk62;
    func_8003A430(obj);
}

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u8 pad6[0x8E];
    s16 unk94;
    s16 unk96;
    s16 unk98;
    s16 pad9A[2];
    s16 unk9E;
} Unk8005D780;

s16 func_8005D780(Unk8005D780 *obj) {
    MATRIX unused;
    SVECTOR v[4];
    s32 tmp[2];
    s32 c;
    s32 s;
    s32 dx;
    s32 dz;
    s16 h0;
    s16 h1;
    s16 h2;
    s16 h3;
    s16 best;
    s16 d0;
    s16 d1;
    s16 d2;
    s16 d3;

    c = D_800854C0[(obj->unk9E + 0x400) & 0xFFF] * 100;
    s = D_800854C0[(obj->unk9E + 0x800) & 0xFFF] * 100;
    v[0].vy = v[1].vy = v[2].vy = v[3].vy = obj->y;
    dx = (c + s) >> 12;
    dz = (s - c) >> 12;
    v[0].vx = obj->unk94 - dx;
    v[0].vz = obj->unk98 - dz;
    v[2].vx = obj->unk94 + dx;
    v[2].vz = obj->unk98 + dz;
    dx = (c - s) >> 12;
    dz = (c + s) >> 12;
    v[1].vx = obj->unk94 - dx;
    v[1].vz = obj->unk98 - dz;
    v[3].vx = obj->unk94 + dx;
    v[3].vz = obj->unk98 + dz;
    h0 = func_80023E80(&v[0], tmp, tmp);
    h1 = func_80023E80(&v[1], tmp, tmp);
    h2 = func_80023E80(&v[2], tmp, tmp);
    h3 = func_80023E80(&v[3], tmp, tmp);
    d0 = obj->y - h0;
    d1 = obj->y - h1;
    d2 = obj->y - h2;
    d3 = obj->y - h3;
    best = h0;
    if (ABS(d0) > ABS(d1)) {
        best = h1;
        d0 = d1;
    }
    if (ABS(d0) > ABS(d2)) {
        best = h2;
        d0 = d2;
    }
    if (ABS(d0) > ABS(d3)) {
        best = h3;
    }
    return best;
}
