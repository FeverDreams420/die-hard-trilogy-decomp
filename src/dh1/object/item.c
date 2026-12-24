#include "common.h"
#include "psyq/libgte.h"
#include "dh1/object.h"
#include "dh1/psyq.h"
#include "dh1/state.h"
#include "dh1/vec.h"
#include "dh1/world.h"
#include "dh1/actor/enemy.h"
#include "dh1/effect/effect.h"
#include "dh1/effect/particle.h"
#include "dh1/engine/sound.h"
#include "dh1/engine/task.h"
#include "dh1/gfx/model.h"
#include "dh1/level/collision.h"
#include "dh1/level/floor_intro.h"
#include "dh1/level/level_load.h"
#include "dh1/main.h"
#include "dh1/object/item.h"
#include "dh1/object/level_object.h"
#include "dh1/player/player_state.h"
#include "dh1/ui/high_score.h"
#include "dh1/ui/radar.h"
#include "dh1/ui/text.h"
#include "dh1/ui/title.h"

extern s16 D_800A30D4;
extern s16 D_800A3244;
extern void *D_801F7D34;
void func_800371CC();
void func_80037790();
void func_80037D64();
s32 func_800385F4(SVECTOR *pos, SVECTOR *d);
s32 func_80038B00(SVECTOR *pos, SVECTOR *d, s16 kind, s16 damage);

INCLUDE_DATA("asm/dh1/nonmatchings/object/item", D_80080740);

INCLUDE_DATA("asm/dh1/nonmatchings/object/item", D_80080744);

INCLUDE_DATA("asm/dh1/nonmatchings/object/item", D_80080748);
void removeCurrentTask(void);
extern MATRIX *func_80023660(SVECTOR *r, MATRIX *m);
int abs(int);

INCLUDE_SDATA("asm/dh1/nonmatchings/object/item", D_800A2A90);

INCLUDE_RODATA("asm/dh1/nonmatchings/object/item", D_8007A974);

void func_800369FC(Unk800369FC *obj, s16 arg1, s16 spread, s16 flag, s16 arg4) {
    SVECTOR v;
    SVECTOR r;
    VECTOR out;
    MATRIX m;
    s16 i;

    if (D_800A30D4 >= 50) {
        return;
    }
    if (flag != 0) {
        D_800A3244++;
    }
    if (spread == 0) {
        spread = 16;
    }
    for (i = 0; i < 50; i++) {
        if (D_800A7A20[i].state == -1) {
            continue;
        }
        D_800A7A20[i].x = obj->pos.x;
        D_800A7A20[i].y = obj->pos.y + 0x276;
        D_800A7A20[i].z = obj->pos.z;
        D_800A7A20[i].id = obj->unk62;
        D_800A7A20[i].unk14 = obj->unk12;
        v.vx = -0x6E;
        v.vy = 0;
        v.vz = 0x258;
        r.vx = 0;
        r.vy = obj->unk12;
        r.vz = 0;
        func_80023C7C(&D_800A30AC, &D_801FB868);
        ApplyMatrix(&D_801FB868, (SVECTOR *)D_800A351C + 7, &out);
        D_800A7A20[i].x = obj->pos.x + out.vx;
        D_800A7A20[i].y = obj->pos.y + out.vy;
        D_800A7A20[i].z = obj->pos.z + out.vz;
        v.vx = 0;
        v.vy = 0;
        v.vz = randRange(0x40) + 0x1A4;
        r.vx = obj->unk10 + (randRange(spread * 2) - spread);
        r.vx = arg4 + (randRange(spread * 2) - spread);
        r.vy = obj->unk12 + (randRange(spread * 2) - spread);
        r.vz = obj->unk14;
        func_80023660(&r, &D_801FB868);
        ApplyMatrix(&D_801FB868, &v, &out);
        D_800A7A20[i].unk8 = out.vx;
        D_800A7A20[i].unkA = out.vy;
        D_800A7A20[i].unkC = out.vz;
        if (flag != 0) {
            D_800A7A20[i].unk18 = 2;
        } else {
            D_800A7A20[i].unk18 = 0;
        }
        D_800A7A20[i].unk10 = 20;
        D_800A7A20[i].state = -1;
        D_800A7A20[i].unk1A = arg1;
        D_800A7A20[i].x -= D_800A7A20[i].unk8 >> 1;
        D_800A7A20[i].y -= D_800A7A20[i].unkA >> 1;
        D_800A7A20[i].z -= D_800A7A20[i].unkC >> 1;
        D_800A30D4++;
        return;
    }
}

s16 func_80036DE8(Vec3s *pos, s16 type, s16 arg2, s16 arg3) {
    s16 i;

    if (D_800A30D4 >= 50) {
        return 0xFF;
    }
    for (i = 0; i < 50; i++) {
        if (D_800A7A20[i].state != -1) {
            D_800A7A20[i].x = pos->x;
            D_800A7A20[i].y = pos->y;
            D_800A7A20[i].z = pos->z;
            D_800A30D4++;
            D_800A7A20[i].unk8 = type;
            D_800A7A20[i].unkA = 0;
            D_800A7A20[i].unkC = arg2;
            D_800A7A20[i].unk18 = 1;
            D_800A7A20[i].unk10 = 2;
            D_800A7A20[i].state = -1;
            D_800A7A20[i].unk1A = arg3;
            D_800A7A20[i].id = D_800A336C;
            return i;
        }
    }
    return 0xFF;
}

void func_80036F28(void) {
    s16 i;

    D_800A3244 = 0;
    D_801F7D34 = createTask(func_80037D64, 1, 6);
    for (i = 0; i < 50; i++) {
        D_800A7A20[i].state = 0;
    }
    D_800A30D4 = 0;
}

typedef struct {
    SVECTOR pos;
    SVECTOR rot;
    SVECTOR vel;
    VECTOR scale;
    u8 *model;
    s16 vy;
    s16 unk2E;
    s16 timer;
    s16 kind;
    s16 bounces;
} Unk800371CC;

void func_80036FAC(PlayerObj *obj, s16 i) {
    Unk800436E4_Probe probe;
    SVECTOR ofs;
    VECTOR v;
    s16 models[3] = {30, 25, 26};
    Unk8003BA6C_Task *t;
    Unk800371CC *d;

    t = createTask(func_800371CC, 1, 0x38);
    if (t == NULL) {
        return;
    }
    d = (Unk800371CC *)t->data;
    d->pos.vx = obj->x;
    d->pos.vy = obj->y + 0x100;
    d->pos.vz = obj->z;
    d->rot.vx = obj->unk10;
    d->rot.vy = obj->yaw;
    d->rot.vz = obj->unk14;
    ofs.vx = -0x100;
    ofs.vy = 0;
    ofs.vz = 0x10E;
    func_80023C7C(&d->rot, &D_801FB868);
    ApplyMatrix(&D_801FB868, &ofs, &v);
    d->pos.vx += v.vx;
    d->pos.vy += v.vy;
    d->pos.vz += v.vz;
    d->vel.vx = 0;
    d->vel.vy = 0;
    d->vel.vz = 0x40;
    d->scale.vx = 0x800;
    d->scale.vy = 0x800;
    d->scale.vz = 0x800;
    d->vy = 100;
    d->unk2E = 0;
    d->timer = 0x30;
    d->model = (u8 *)D_801D70F0[models[i]];
    d->kind = i;
    d->bounces = 2;
    probe.x = d->pos.vx;
    probe.y = d->pos.vy;
    probe.z = d->pos.vz;
    probe.unk8 = 0;
    probe.unkA = 0;
    probe.unkC = 0;
    probe.unk10 = 0;
    probe.unk12 = 0;
    probe.unk14 = 0;
    probe.unk18 = 0x40;
    probe.unk1C = 0x80;
    probe.unk20 = 0x40;
    probe.hit = 0;
    probe.unk28 = 1;
    probe.unk34 = 0;
    probe.floor = -1;
    func_80041C48(&probe);
    func_80042570(&probe);
    if (probe.hit != 0) {
        d->vel.vz = 0;
    }
}

extern void func_8003768C(SVECTOR *pos, s16 arg1);
extern void func_8004ACD4(SVECTOR *pos);

void func_800371CC(void) {
    Unk800371CC *obj = (Unk800371CC *)gCurTask->vals;
    Unk80032344_Face *f;
    VECTOR v;
    SVECTOR rot;
    s16 floor[2];
    Unk800436E4_Probe probe;
    s32 params[6];

    PushMatrix();
    LoadAverageShort12(&obj->pos, &gCameraPos, 0x1000, -0x1000, &D_800A349C);
    ApplyMatrix(&D_801C0B64, &D_800A349C, &D_801C1EC4);
    RotMatrix(&obj->rot, &D_801FB868);
    ScaleMatrix(&D_801FB868, &obj->scale);
    MulMatrix2(&D_801C0B64, &D_801FB868);
    SetRotMatrix(&D_801FB868);
    func_80070C9C(&D_801FB868, &D_801C1EC4);
    SetTransMatrix(&D_801FB868);
    f = (Unk80032344_Face *)(obj->model + 8);
    do {
        D_8007FF9C[f->flags & 0x1F](f);
    } while (!(f++->flags & 0x80));
    rot.vx = 0;
    rot.vy = obj->rot.vy;
    rot.vz = 0;
    func_80023C7C(&rot, &D_801FB868);
    ApplyMatrix(&D_801FB868, &obj->vel, &v);
    PopMatrix();
    obj->vy -= 8;
    obj->pos.vx += v.vx;
    obj->pos.vy += obj->vy;
    obj->pos.vz += v.vz;
    obj->rot.vx += 0x80;
    obj->rot.vz += 0x20;
    probe.x = obj->pos.vx;
    probe.y = obj->pos.vy;
    probe.z = obj->pos.vz;
    probe.unk8 = 0;
    probe.unkA = 0;
    probe.unkC = 0;
    probe.unk10 = 0;
    probe.unk12 = 0;
    probe.unk14 = 0;
    probe.unk18 = 0x40;
    probe.unk1C = 0x80;
    probe.unk20 = 0x40;
    probe.hit = 0;
    probe.unk28 = 1;
    probe.unk34 = 0;
    probe.floor = -1;
    func_80041C48(&probe);
    func_80042570(&probe);
    if (probe.hit != 0) {
        obj->vel.vz >>= 1;
        obj->pos.vx += probe.unk10;
        obj->pos.vz += probe.unk14;
    }
    floor[0] = probe.floor;
    floor[1] = func_80023E80(obj, (s32 *)&floor[1], (s32 *)&floor[1]);
    if (floor[0] == -1) {
        floor[0] = floor[1];
    }
    if (floor[0] >= obj->pos.vy) {
        obj->pos.vy = floor[0];
        obj->vy = -(obj->vy / 2);
        if (obj->bounces != 0) {
            params[0] = 0x27;
            params[1] = func_80050974(&obj->pos, obj->bounces << 12);
            params[2] = func_800508F0(&obj->pos) * 4;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            func_8004FB78(params);
            obj->bounces--;
        }
    }
    if (--obj->timer <= 0) {
        func_80056ADC(&obj->pos, 0xE00);
        switch (obj->kind) {
        case 0:
            params[0] = 0x11;
            params[1] = func_80050974(&obj->pos, 0x3FFF);
            if (params[1] < 0x2000) {
                params[1] = 0x2000;
            }
            params[2] = func_800508F0(&obj->pos) * 4;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            func_8004FB78(params);
            func_8004ACD4(&obj->pos);
            func_8003768C(&obj->pos, obj->kind);
            break;
        case 1:
            params[0] = 0x13;
            params[1] = func_80050974(&obj->pos, 0x3FFF);
            params[2] = func_800508F0(&obj->pos) * 4;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            func_8004FB78(params);
            func_8004B3C8(&obj->pos);
            func_8003768C(&obj->pos, obj->kind);
            break;
        case 2:
            func_8004BBF8(&obj->pos);
            break;
        }
        obj->timer = 0x1E;
        obj->vy = 0x400;
        obj->rot.vx = 0;
        obj->rot.vz = 0;
        D_800A2A1A += 10;
        removeCurrentTask();
    }
}

typedef struct {
    Vec3s pos;
    u8 pad6[2];
    u8 unk8[64];
    u8 unk48[64];
    s16 unk88;
    s16 unk8A;
    s16 unk8C;
    s16 unk8E;
    s16 unk90;
    s16 unk92;
    s16 unk94;
    s16 unk96;
    s16 unk98;
} Unk8003768C;

void func_8003768C(SVECTOR *pos, s16 arg1) {
    Unk8003BA6C_Task *task;
    Unk8003768C *d;
    s16 i;

    task = createTask(func_80037790, 1, 0x9A);
    if (task == NULL) {
        return;
    }
    d = (Unk8003768C *)task->data;
    for (i = 0; i < 64; i++) {
        d->unk8[i] = 0;
        d->unk48[i] = 0;
    }
    d->pos.x = pos->vx;
    d->pos.y = pos->vy;
    d->pos.z = pos->vz;
    d->unk88 = (pos->vx >> 8) + D_800A79F0.x * 2;
    d->unk8A = (pos->vz >> 8) + D_800A79F0.z * 2;
    d->unk8C = 2;
    d->unk8E = 2;
    d->unk90 = 3;
    d->unk94 = 7;
    d->unk92 = pos->vy + 0x200;
    d->unk96 = 20;
    d->unk98 = arg1;
}

typedef struct {
    s16 x, y, z;
    u8 pad6[2];
    u8 grid[2][0x40];
    u8 pad88[4];
    s16 x0;
    s16 z0;
    s16 len;
    u8 pad92[2];
    s16 count;
    s16 unk96;
    s16 unk98;
} Unk80037790;

typedef struct {
    s16 d[4][2];
} Unk80037790_Dirs;
extern Unk80037790_Dirs D_8007A974;

void func_80037790(void) {
    Unk80037790 *d = (Unk80037790 *)gCurTask->vals;
    Unk800436E4_Probe probe;
    SVECTOR sv;
    VECTOR v;
    Unk80037790_Dirs dirs = D_8007A974;
    s16 dir;
    s16 len;
    s16 dx;
    s16 dz;
    s16 type;
    s16 yoff;
    s16 x;
    s16 z;
    u8 *grid;
    s16 i;
    s16 k;

    len = d->len;
    x = d->x0;
    z = d->z0;
    if (d->unk98 != 0) {
        type = -0x400;
    } else {
        type = d->unk96;
    }
    probe.unk18 = 0xFA;
    probe.unk1C = 0x200;
    probe.unk20 = 0xFA;
    probe.unkA = 0;
    probe.unk28 = 0;
    probe.unk34 = type;
    if (d->count == 7) {
        probe.x = d->x;
        probe.y = d->y - 300;
        probe.z = d->z;
        probe.unk10 = 0;
        probe.unk12 = 0;
        probe.unk14 = 0;
        probe.unk1C = 0x72C;
        probe.hit = 0;
        func_80041C48(&probe);
        probe.x = d->x;
        probe.y = d->y - 300;
        probe.z = d->z;
        probe.unk36 = func_80036DE8((Vec3s *)&probe, x - 3, z - 3, type);
        if (probe.unk36 != 0xFF) {
            func_80042570(&probe);
            if (D_801C1EDC != 0 && probe.hit == 0) {
                func_800430AC((Obj *)&probe, 0);
            }
        }
        if (probe.hit != 0) {
            d->x += probe.unk10;
            d->z += probe.unk14;
            if (probe.unk10 > 0) {
                i = 0;
                do {
                    d->grid[0][i * 7 + 2] = 1;
                    d->grid[1][i * 7 + 2] = 1;
                    i++;
                } while (i < 7);
            } else if (probe.unk10 < 0) {
                i = 0;
                do {
                    d->grid[0][i * 7 + 4] = 1;
                    d->grid[1][i * 7 + 4] = 1;
                    i++;
                } while (i < 7);
            }
            i = 0;
            if (probe.unk14 > 0) {
                do {
                    d->grid[0][14 + i] = 1;
                    d->grid[1][14 + i] = 1;
                    i++;
                } while (i < 7);
            } else if (probe.unk14 < 0) {
                do {
                    d->grid[0][28 + i] = 1;
                    d->grid[1][28 + i] = 1;
                    i++;
                } while (i < 7);
            }
        }
        d->count--;
        return;
    }
    if (!(d->count & 1)) {
        yoff = 0;
        grid = d->grid[0];
    } else {
        yoff = 0x300;
        grid = d->grid[1];
    }
    dir = 0;
    do {
        dx = dirs.d[dir][0];
        dz = dirs.d[dir][1];
        for (i = 1; i < len; i++) {
            k = x + z * 7;
            if (grid[D_8007C450[k]] != 0) {
                grid[k] = 3;
            } else {
                probe.y = yoff + d->y;
                probe.x = d->x + ((x - 3) << 9);
                probe.z = d->z + ((z - 3) << 9);
                probe.hit = 0;
                func_80041C48(&probe);
                if (probe.hit != 0) {
                    grid[k] = 4;
                }
                probe.y = yoff + d->y;
                probe.x = d->x + ((x - 3) << 9);
                probe.z = d->z + ((z - 3) << 9);
                probe.unk36 = func_80036DE8((Vec3s *)&probe, x - 3, z - 3, type);
                if (probe.unk36 != 0xFF) {
                    func_80042570(&probe);
                    if (probe.hit != 0) {
                        grid[k] = 1;
                    } else if (D_801C1EDC != 0) {
                        func_800430AC((Obj *)&probe, 3);
                    }
                }
            }
            x += dx;
            z += dz;
        }
        dir++;
    } while (dir < 4);
    if (d->count & 1) {
        d->x0--;
        d->z0--;
        d->unk96--;
        d->len += 2;
    }
    if (--d->count == 0) {
        removeCurrentTask();
    }
}

typedef struct {
    Unk80041178 o;
    SVECTOR pos;
} Unk80037D64_Probe;

void func_80037D64(void) {
    Unk80041178List *list = D_801F7D28->list;
    Unk80037D64_Probe probe;
    VECTOR unused;
    SVECTOR unused2;
    Unk80041178 *o;
    s16 wx;
    s16 wz;
    s32 dx;
    s32 dz;
    s32 ex;
    s32 ez;
    s32 ox;
    s32 oz;
    s16 py;
    s16 top;
    s16 i;
    s16 j;
    s16 k;

    if (D_800A30D4 == 0) {
        return;
    }
    wz = (D_800A79F0.unkC >> 1) + 0x100;
    wx = (D_800A79F0.unkA >> 1) + 0x100;
    SetRotMatrix(&D_801C0B64);
    SetTransMatrix(&D_801C0B64);
    for (i = 0; i < 50; i++) {
        if (D_800A7A20[i].state == 0) {
            continue;
        }
        if (D_800A7A20[i].unk18 == 1) {
            D_800A7A20[i].unk10--;
            if (D_800A7A20[i].unk10 == 0) {
                D_800A7A20[i].state = 0;
                D_800A30D4--;
                continue;
            }
            for (j = 0; j < list->count; j++) {
                o = list->entries[j].obj;
                if (D_800A7A20[i].y + 0x200 < o->y) {
                    continue;
                }
                dx = D_800A7A20[i].x - o->x;
                dz = D_800A7A20[i].z - o->z;
                ex = abs(dx) - 0x78;
                ox = o->unk18 - ex;
                ez = abs(dz) - 0x78;
                oz = o->unk20 - ez;
                if (ox > 0 && oz > 0 && D_800A7A20[i].y < o->y + o->unk1C) {
                    o->unk2C++;
                    o->unk2A += D_800A7A20[i].unk1A;
                    o->unk36 = i;
                    if (D_800A7A20[i].unk1A > 0) {
                        func_8005A42C((SVECTOR *)o, 600, 0x1000);
                    }
                }
            }
            continue;
        }
        probe.o.unk18 = 0x10;
        probe.o.unk1C = 0x20;
        probe.o.unk20 = 0xFA;
        probe.o.unkA = -D_800A7A20[i].unk14;
        probe.o.unk10 = 0;
        probe.o.unk12 = 0;
        probe.o.unk14 = 0;
        probe.o.unk34 = D_800A7A20[i].unk1A;
        probe.o.unk36 = i;
        probe.o.unk2C = 0;
        probe.o.unk28 = 0;
        probe.pos.vx = D_800A7A20[i].x;
        probe.pos.vy = D_800A7A20[i].y;
        probe.pos.vz = D_800A7A20[i].z;
        probe.o.x = D_800A7A20[i].x + (D_800A7A20[i].unk8 >> 1);
        probe.o.y = D_800A7A20[i].y - 0x10;
        probe.o.z = D_800A7A20[i].z + (D_800A7A20[i].unkC >> 1);
        D_800A7A20[i].x += D_800A7A20[i].unk8;
        D_800A7A20[i].y += D_800A7A20[i].unkA;
        D_800A7A20[i].z += D_800A7A20[i].unkC;
        if (D_800A7A20[i].x < -wx || D_800A7A20[i].z < -wz || D_800A7A20[i].x > wx || D_800A7A20[i].z > wz) {
            D_800A7A20[i].state = 0;
            D_800A30D4--;
            continue;
        }
        top = probe.o.y + probe.o.unk1C;
        py = probe.o.y;
        for (j = 0; j < list->count; j++) {
            o = list->entries[j].obj;
            if (D_800A7A20[i].id == o->unk37) {
                continue;
            }
            if (o->y > top) {
                continue;
            }
            dx = probe.o.x - o->x;
            dz = probe.o.z - o->z;
            ox = probe.o.unk18 + o->unk18 - abs(dx);
            oz = probe.o.unk20 + o->unk20 - abs(dz);
            if (ox > 0 && oz > 0 && py < o->y + o->unk1C && func_80043930(&probe, &D_800A7A20[i], o) <= 0xFA) {
                o->unk2C++;
                o->unk2A += D_800A7A20[i].unk1A;
                o->unk36 = i;
                D_800A7A20[i].state = 0;
                D_800A30D4--;
                if (D_800A7A20[i].unk18 == 2) {
                    func_80038554((SVECTOR *)&D_800A7A20[i]);
                } else {
                    func_8005A42C((SVECTOR *)o, D_800A7A20[i].y - o->y, 0x200);
                }
                break;
            }
        }
        if (D_800A7A20[i].state == 0) {
            continue;
        }
        for (k = 0; k < 2; k++) {
            if (k == 0) {
                probe.o.unk2C = func_80038B00(&probe.pos, (SVECTOR *)&D_800A7A20[i].unk8, i, D_800A7A20[i].unk1A);
            } else if (D_800A7A20[i].unk10 != 0x14) {
                probe.o.unk2C = func_800385F4(&probe.pos, (SVECTOR *)&D_800A7A20[i].unk8);
            }
            if (probe.o.unk2C != 0) {
                D_800A7A20[i].unk10 = 0;
                if (D_800A7A20[i].unk18 == 0) {
                    func_8004D1D8((SVECTOR *)&D_800A7A20[i], (SVECTOR *)&D_800A7A20[i].unk8, 0);
                } else {
                    func_80038554((SVECTOR *)&D_800A7A20[i]);
                }
                break;
            }
        }
        D_800A7A20[i].unk10--;
        if (D_800A7A20[i].unk10 < 0) {
            D_800A7A20[i].state = 0;
            D_800A30D4--;
        }
    }
}

void func_80038554(SVECTOR *pos) {
    s32 params[6];

    D_800A3244--;
    func_8003768C(pos, 0);
    func_8004ACD4(pos);
    func_80056ADC(pos, 0xE00);
    params[0] = 0x10;
    params[1] = func_80050974(pos, 0x3FFF);
    params[2] = func_800508F0(pos) * 4;
    params[3] = 0x400;
    params[4] = 0;
    params[5] = 0;
    func_8004FB78(params);
}

s32 func_800385F4(SVECTOR *pos, SVECTOR *d) {
    Unk800385F4_Pt pt[4];
    SVECTOR mid;
    s16 *cell;
    Unk800418DC *b;
    s32 x2, x3, z2, z3;
    s16 top, bot;
    s32 x0, z0, x1, z1;
    s32 dx, dz;
    s32 ax, az;
    s32 a, bb;
    s32 cw, sh, ch, sw;
    s32 ex, ez;
    s32 ox, oz;
    s16 hit;
    s16 n;
    s16 i;
    s16 *tab;
    s32 cx, cz;
    Unk800385F4_Pt *p;

    if ((pos->vx < 0 ? -pos->vx : pos->vx) < 0x4000 && (pos->vz < 0 ? -pos->vz : pos->vz) < 0x4000) {
        cx = pos->vx + (D_800A79F2 << 9);
        cz = pos->vz + (D_800A79F4 << 9);
        cx /= 1024;
        cz /= 1024;
        bb = cx + (cz << 5);
        cell = (s16 *)D_800A32B4[bb];
        top = pos->vy + 10;
        bot = pos->vy - 10;
        mid.vx = pos->vx + (d->vx >> 1);
        mid.vz = pos->vz + (d->vz >> 1);
        x0 = pos->vx;
        z0 = pos->vz;
        dx = d->vx;
        dz = d->vz;
        x1 = x0 + dx;
        z1 = z0 + dz;
        x2 = x1 - dz;
        z2 = z1 + dx;
        x3 = x0 - dz;
        z3 = z0 + dx;
        while ((i = *cell++) != -1) {
            b = &D_800A300C[i];
            if (b->y > top || b->y + b->h <= bot) {
                continue;
            }
            hit = 0;
            if (!(b->angle & 0x7FF)) {
                ax = mid.vx - b->x;
                az = mid.vz - b->z;
                ex = abs(ax) - 250;
                ox = b->w - ex;
                ez = abs(az) - 250;
                oz = b->d - ez;
                if (ox > 0 && oz > 0) {
                    hit = -1;
                }
            } else {
                hit = -1;
            }
            if (hit) {
                tab = D_800854C0;
                a = tab[(b->angle + 0x400) & 0xFFF];
                bb = tab[(b->angle + 0x800) & 0xFFF];
                cw = a * b->w;
                sh = bb * b->d;
                ch = a * b->d;
                sw = bb * b->w;
                ax = (cw + sh) >> 12;
                az = (sw - ch) >> 12;
                pt[0].x = b->x - ax;
                pt[0].z = b->z - az;
                pt[2].x = b->x + ax;
                pt[2].z = b->z + az;
                ax = (cw - sh) >> 12;
                az = (sw + ch) >> 12;
                pt[1].x = b->x - ax;
                pt[1].z = b->z - az;
                pt[3].x = b->x + ax;
                pt[3].z = b->z + az;
                n = 0;
                for (i = 0; i < 4; i++) {
                    p = &pt[i];
                    if ((z0 - p->z) * (x1 - x0) >= (x0 - p->x) * (z1 - z0)) {
                        n++;
                    } else {
                        n--;
                    }
                }
                if ((n < 0 ? -n : n) == 4) {
                    continue;
                }
                n = 0;
                for (i = 0; i < 4; i++) {
                    p = &pt[i];
                    if ((z1 - p->z) * (x2 - x1) >= (x1 - p->x) * (z2 - z1)) {
                        n++;
                    } else {
                        n--;
                    }
                }
                if (n == 4) {
                    continue;
                }
                if (n == -4) {
                    n = 0;
                    for (i = 0; i < 4; i++) {
                        p = &pt[i];
                        if ((z0 - p->z) * (x3 - x0) >= (x0 - p->x) * (z3 - z0)) {
                            n++;
                        } else {
                            n--;
                        }
                    }
                    if (n == -4) {
                        continue;
                    }
                }
                return -1;
            }
        }
    }
    return 0;
}

s32 func_80038B00(SVECTOR *pos, SVECTOR *d, s16 kind, s16 damage) {
    Unk800385F4_Pt pt[4];
    SVECTOR mid;
    Unk800418DC *b;
    s32 x2, x3, z2, z3;
    s16 top, bot;
    s32 range;
    s32 x0, z0, x1, z1;
    s32 dx, dz;
    s32 ax, az;
    s32 a, bb;
    s32 cw, sh, ch, sw;
    s32 ox, oz;
    s32 ex, ez;
    s16 hit;
    s16 n;
    s16 i;
    s16 k;
    s16 *tab;

    if (D_800A2F3C == 0) {
        return 0;
    }
    if ((pos->vx < 0 ? -pos->vx : pos->vx) >= 0x4000 || (pos->vz < 0 ? -pos->vz : pos->vz) >= 0x4000) {
        return 0;
    }
    top = pos->vy + 10;
    bot = pos->vy - 10;
    mid.vx = pos->vx + (d->vx >> 1);
    mid.vy = pos->vy;
    mid.vz = pos->vz + (d->vz >> 1);
    switch (D_800A307C) {
    case 0:
        range = 0x800;
        break;
    case 3:
    case 8:
    case 13:
    case 18:
    case 22:
        range = 9999;
        break;
    default:
        range = 0x500;
        break;
    }
    i = 0;
    x0 = pos->vx;
    z0 = pos->vz;
    dx = d->vx;
    dz = d->vz;
    x1 = x0 + dx;
    z1 = z0 + dz;
    x2 = x1 - dz;
    z2 = z1 + dx;
    x3 = x0 - dz;
    z3 = z0 + dx;
    for (; i < D_800A2F3C; i++) {
        b = (Unk800418DC *)D_800A5E90[i];
        if (b->y > top || b->y + b->h < bot) {
            continue;
        }
        if (func_8002A3C4(&mid, b) > range) {
            continue;
        }
        hit = 0;
        if (!(b->angle & 0x7FF)) {
            ax = mid.vx - b->x;
            az = mid.vz - b->z;
            ex = abs(ax) - 250;
            ox = b->w - ex;
            ez = abs(az) - 250;
            oz = b->d - ez;
            if (ox > 0 && oz > 0) {
                hit = -1;
            }
        } else {
            hit = -1;
        }
        if (!hit) {
            continue;
        }
        tab = D_800854C0;
        a = tab[(b->angle + 0x400) & 0xFFF];
        bb = tab[(b->angle + 0x800) & 0xFFF];
        cw = a * b->w;
        sh = bb * b->d;
        ch = a * b->d;
        sw = bb * b->w;
        ax = (cw + sh) >> 12;
        az = (sw - ch) >> 12;
        pt[0].x = b->x - ax;
        pt[0].z = b->z - az;
        pt[2].x = b->x + ax;
        pt[2].z = b->z + az;
        ax = (cw - sh) >> 12;
        az = (sw + ch) >> 12;
        pt[1].x = b->x - ax;
        pt[1].z = b->z - az;
        pt[3].x = b->x + ax;
        pt[3].z = b->z + az;
        n = 0;
        for (k = 0; k < 4; k++) {
            bb = pt[k].z;
            if ((z0 - bb) * (x1 - x0) >= (x0 - pt[k].x) * (z1 - z0)) {
                n++;
            } else {
                n--;
            }
        }
        if ((n < 0 ? -n : n) == 4) {
            continue;
        }
        n = 0;
        for (k = 0; k < 4; k++) {
            bb = pt[k].z;
            if ((z1 - bb) * (x2 - x1) >= (x1 - pt[k].x) * (z2 - z1)) {
                n++;
            } else {
                n--;
            }
        }
        if (n == 4) {
            continue;
        }
        if (n == -4) {
            n = 0;
            for (k = 0; k < 4; k++) {
                bb = pt[k].z;
                if ((z0 - bb) * (x3 - x0) >= (x0 - pt[k].x) * (z3 - z0)) {
                    n++;
                } else {
                    n--;
                }
            }
            if (n == -4) {
                continue;
            }
        }
        b->unk36 = kind;
        b->unk2C++;
        b->unk2A += damage;
        return -1;
    }
    return 0;
}
