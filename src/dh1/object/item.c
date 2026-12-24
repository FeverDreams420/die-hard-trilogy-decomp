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
int abs(int);

INCLUDE_SDATA("asm/dh1/nonmatchings/object/item", D_800A2A90);

INCLUDE_RODATA("asm/dh1/nonmatchings/object/item", D_8007A974);

void func_800369FC(Actor *obj, s16 arg1, s16 spread, s16 flag, s16 arg4) {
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
        if (D_800A7A20[i].active == -1) {
            continue;
        }
        D_800A7A20[i].pos.vx = obj->pos.vx;
        D_800A7A20[i].pos.vy = obj->pos.vy + 0x276;
        D_800A7A20[i].pos.vz = obj->pos.vz;
        D_800A7A20[i].owner = obj->slot;
        D_800A7A20[i].yaw = obj->rot.vy;
        v.vx = -0x6E;
        v.vy = 0;
        v.vz = 0x258;
        r.vx = 0;
        r.vy = obj->rot.vy;
        r.vz = 0;
        func_80023C7C(&D_800A30AC, &D_801FB868);
        ApplyMatrix(&D_801FB868, D_800A351C + 7, &out);
        D_800A7A20[i].pos.vx = obj->pos.vx + out.vx;
        D_800A7A20[i].pos.vy = obj->pos.vy + out.vy;
        D_800A7A20[i].pos.vz = obj->pos.vz + out.vz;
        v.vx = 0;
        v.vy = 0;
        v.vz = randRange(0x40) + 0x1A4;
        r.vx = obj->rot.vx + (randRange(spread * 2) - spread);
        r.vx = arg4 + (randRange(spread * 2) - spread);
        r.vy = obj->rot.vy + (randRange(spread * 2) - spread);
        r.vz = obj->rot.vz;
        func_80023660(&r, &D_801FB868);
        ApplyMatrix(&D_801FB868, &v, &out);
        D_800A7A20[i].vel.vx = out.vx;
        D_800A7A20[i].vel.vy = out.vy;
        D_800A7A20[i].vel.vz = out.vz;
        if (flag != 0) {
            D_800A7A20[i].kind = 2;
        } else {
            D_800A7A20[i].kind = 0;
        }
        D_800A7A20[i].timer = 20;
        D_800A7A20[i].active = -1;
        D_800A7A20[i].damage = arg1;
        D_800A7A20[i].pos.vx -= D_800A7A20[i].vel.vx >> 1;
        D_800A7A20[i].pos.vy -= D_800A7A20[i].vel.vy >> 1;
        D_800A7A20[i].pos.vz -= D_800A7A20[i].vel.vz >> 1;
        D_800A30D4++;
        return;
    }
}

s16 func_80036DE8(SVECTOR *pos, s16 type, s16 arg2, s16 arg3) {
    s16 i;

    if (D_800A30D4 >= 50) {
        return 0xFF;
    }
    for (i = 0; i < 50; i++) {
        if (D_800A7A20[i].active != -1) {
            D_800A7A20[i].pos.vx = pos->vx;
            D_800A7A20[i].pos.vy = pos->vy;
            D_800A7A20[i].pos.vz = pos->vz;
            D_800A30D4++;
            D_800A7A20[i].vel.vx = type;
            D_800A7A20[i].vel.vy = 0;
            D_800A7A20[i].vel.vz = arg2;
            D_800A7A20[i].kind = 1;
            D_800A7A20[i].timer = 2;
            D_800A7A20[i].active = -1;
            D_800A7A20[i].damage = arg3;
            D_800A7A20[i].owner = D_800A336C;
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
        D_800A7A20[i].active = 0;
    }
    D_800A30D4 = 0;
}

/* A thrown grenade. */
typedef struct {
    SVECTOR pos;
    SVECTOR rot;
    SVECTOR vel;
    VECTOR scale;
    u8 *model;
    s16 vy;
    s16 unk2E; /* only written */
    s16 timer;
    s16 kind; /* 0 frag, 1 and 2 gas */
    s16 bounces;
} Grenade;

void func_80036FAC(Actor *obj, s16 i) {
    Collider probe;
    SVECTOR ofs;
    VECTOR v;
    s16 models[3] = {30, 25, 26};
    struct Task *t;
    Grenade *d;

    t = createTask(func_800371CC, 1, 0x38);
    if (t == NULL) {
        return;
    }
    d = (Grenade *)t->vals;
    d->pos.vx = obj->pos.vx;
    d->pos.vy = obj->pos.vy + 0x100;
    d->pos.vz = obj->pos.vz;
    d->rot.vx = obj->rot.vx;
    d->rot.vy = obj->rot.vy;
    d->rot.vz = obj->rot.vz;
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
    d->model = D_801D70F0[models[i]];
    d->kind = i;
    d->bounces = 2;
    probe.x = d->pos.vx;
    probe.y = d->pos.vy;
    probe.z = d->pos.vz;
    probe.rot.vx = 0;
    probe.rot.vy = 0;
    probe.rot.vz = 0;
    probe.push.vx = 0;
    probe.push.vy = 0;
    probe.push.vz = 0;
    probe.w = 0x40;
    probe.h = 0x80;
    probe.d = 0x40;
    probe.hit = 0;
    probe.passive = 1;
    probe.power = 0;
    probe.floor = -1;
    func_80041C48(&probe);
    func_80042570(&probe);
    if (probe.hit != 0) {
        d->vel.vz = 0;
    }
}

extern void func_8003768C(SVECTOR *pos, s16 arg1);

void func_800371CC(void) {
    Grenade *obj = (Grenade *)gCurTask->vals;
    ModelFace *f;
    VECTOR v;
    SVECTOR rot;
    s16 floor[2];
    Collider probe;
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
    f = ((Model *)obj->model)->faces;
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
    probe.rot.vx = 0;
    probe.rot.vy = 0;
    probe.rot.vz = 0;
    probe.push.vx = 0;
    probe.push.vy = 0;
    probe.push.vz = 0;
    probe.w = 0x40;
    probe.h = 0x80;
    probe.d = 0x40;
    probe.hit = 0;
    probe.passive = 1;
    probe.power = 0;
    probe.floor = -1;
    func_80041C48(&probe);
    func_80042570(&probe);
    if (probe.hit != 0) {
        obj->vel.vz >>= 1;
        obj->pos.vx += probe.push.vx;
        obj->pos.vz += probe.push.vz;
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

/* An explosion that spreads over a 7 by 7 grid of cells, stopped by walls. */
typedef struct {
    SVECTOR pos;
    u8 grid[2][64]; /* at floor height and above */
    s16 cellX;
    s16 cellZ;
    s16 x0;
    s16 z0;
    s16 len;
    s16 topY;
    s16 count;
    s16 damage;
    s16 stun;
} Blast;

void func_8003768C(SVECTOR *pos, s16 arg1) {
    struct Task *task;
    Blast *d;
    s16 i;

    task = createTask(func_80037790, 1, 0x9A);
    if (task == NULL) {
        return;
    }
    d = (Blast *)task->vals;
    for (i = 0; i < 64; i++) {
        d->grid[0][i] = 0;
        d->grid[1][i] = 0;
    }
    d->pos.vx = pos->vx;
    d->pos.vy = pos->vy;
    d->pos.vz = pos->vz;
    d->cellX = (pos->vx >> 8) + D_800A79F0.x * 2;
    d->cellZ = (pos->vz >> 8) + D_800A79F0.z * 2;
    d->x0 = 2;
    d->z0 = 2;
    d->len = 3;
    d->count = 7;
    d->topY = pos->vy + 0x200;
    d->damage = 20;
    d->stun = arg1;
}

typedef struct {
    s16 d[4][2];
} CellSteps;
extern CellSteps D_8007A974;

void func_80037790(void) {
    Blast *d = (Blast *)gCurTask->vals;
    Collider probe;
    SVECTOR sv;
    VECTOR v;
    CellSteps dirs = D_8007A974;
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
    if (d->stun != 0) {
        type = -0x400;
    } else {
        type = d->damage;
    }
    probe.w = 0xFA;
    probe.h = 0x200;
    probe.d = 0xFA;
    probe.rot.vy = 0;
    probe.passive = 0;
    probe.power = type;
    if (d->count == 7) {
        probe.x = d->pos.vx;
        probe.y = d->pos.vy - 300;
        probe.z = d->pos.vz;
        probe.push.vx = 0;
        probe.push.vy = 0;
        probe.push.vz = 0;
        probe.h = 0x72C;
        probe.hit = 0;
        func_80041C48(&probe);
        probe.x = d->pos.vx;
        probe.y = d->pos.vy - 300;
        probe.z = d->pos.vz;
        probe.attacker = func_80036DE8((SVECTOR *)&probe, x - 3, z - 3, type);
        if (probe.attacker != 0xFF) {
            func_80042570(&probe);
            if (D_801C1EDC != 0 && probe.hit == 0) {
                func_800430AC(&probe, 0);
            }
        }
        if (probe.hit != 0) {
            d->pos.vx += probe.push.vx;
            d->pos.vz += probe.push.vz;
            if (probe.push.vx > 0) {
                i = 0;
                do {
                    d->grid[0][i * 7 + 2] = 1;
                    d->grid[1][i * 7 + 2] = 1;
                    i++;
                } while (i < 7);
            } else if (probe.push.vx < 0) {
                i = 0;
                do {
                    d->grid[0][i * 7 + 4] = 1;
                    d->grid[1][i * 7 + 4] = 1;
                    i++;
                } while (i < 7);
            }
            i = 0;
            if (probe.push.vz > 0) {
                do {
                    d->grid[0][14 + i] = 1;
                    d->grid[1][14 + i] = 1;
                    i++;
                } while (i < 7);
            } else if (probe.push.vz < 0) {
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
                probe.y = yoff + d->pos.vy;
                probe.x = d->pos.vx + ((x - 3) << 9);
                probe.z = d->pos.vz + ((z - 3) << 9);
                probe.hit = 0;
                func_80041C48(&probe);
                if (probe.hit != 0) {
                    grid[k] = 4;
                }
                probe.y = yoff + d->pos.vy;
                probe.x = d->pos.vx + ((x - 3) << 9);
                probe.z = d->pos.vz + ((z - 3) << 9);
                probe.attacker = func_80036DE8((SVECTOR *)&probe, x - 3, z - 3, type);
                if (probe.attacker != 0xFF) {
                    func_80042570(&probe);
                    if (probe.hit != 0) {
                        grid[k] = 1;
                    } else if (D_801C1EDC != 0) {
                        func_800430AC(&probe, 3);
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
        d->damage--;
        d->len += 2;
    }
    if (--d->count == 0) {
        removeCurrentTask();
    }
}

typedef struct {
    Collider o;
    SVECTOR pos;
} ShotProbe;

void func_80037D64(void) {
    ColliderList *list = D_801F7D28->list;
    ShotProbe probe;
    VECTOR unused;
    SVECTOR unused2;
    Collider *o;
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
    wz = (D_800A79F0.depth >> 1) + 0x100;
    wx = (D_800A79F0.width >> 1) + 0x100;
    SetRotMatrix(&D_801C0B64);
    SetTransMatrix(&D_801C0B64);
    for (i = 0; i < 50; i++) {
        if (D_800A7A20[i].active == 0) {
            continue;
        }
        if (D_800A7A20[i].kind == 1) {
            D_800A7A20[i].timer--;
            if (D_800A7A20[i].timer == 0) {
                D_800A7A20[i].active = 0;
                D_800A30D4--;
                continue;
            }
            for (j = 0; j < list->count; j++) {
                o = list->entries[j].obj;
                if (D_800A7A20[i].pos.vy + 0x200 < o->y) {
                    continue;
                }
                dx = D_800A7A20[i].pos.vx - o->x;
                dz = D_800A7A20[i].pos.vz - o->z;
                ex = abs(dx) - 0x78;
                ox = o->w - ex;
                ez = abs(dz) - 0x78;
                oz = o->d - ez;
                if (ox > 0 && oz > 0 && D_800A7A20[i].pos.vy < o->y + o->h) {
                    o->hit++;
                    o->damage += D_800A7A20[i].damage;
                    o->attacker = i;
                    if (D_800A7A20[i].damage > 0) {
                        func_8005A42C((SVECTOR *)o, 600, 0x1000);
                    }
                }
            }
            continue;
        }
        probe.o.w = 0x10;
        probe.o.h = 0x20;
        probe.o.d = 0xFA;
        probe.o.rot.vy = -D_800A7A20[i].yaw;
        probe.o.push.vx = 0;
        probe.o.push.vy = 0;
        probe.o.push.vz = 0;
        probe.o.power = D_800A7A20[i].damage;
        probe.o.attacker = i;
        probe.o.hit = 0;
        probe.o.passive = 0;
        probe.pos.vx = D_800A7A20[i].pos.vx;
        probe.pos.vy = D_800A7A20[i].pos.vy;
        probe.pos.vz = D_800A7A20[i].pos.vz;
        probe.o.x = D_800A7A20[i].pos.vx + (D_800A7A20[i].vel.vx >> 1);
        probe.o.y = D_800A7A20[i].pos.vy - 0x10;
        probe.o.z = D_800A7A20[i].pos.vz + (D_800A7A20[i].vel.vz >> 1);
        D_800A7A20[i].pos.vx += D_800A7A20[i].vel.vx;
        D_800A7A20[i].pos.vy += D_800A7A20[i].vel.vy;
        D_800A7A20[i].pos.vz += D_800A7A20[i].vel.vz;
        if (D_800A7A20[i].pos.vx < -wx || D_800A7A20[i].pos.vz < -wz || D_800A7A20[i].pos.vx > wx || D_800A7A20[i].pos.vz > wz) {
            D_800A7A20[i].active = 0;
            D_800A30D4--;
            continue;
        }
        top = probe.o.y + probe.o.h;
        py = probe.o.y;
        for (j = 0; j < list->count; j++) {
            o = list->entries[j].obj;
            if (D_800A7A20[i].owner == o->owner) {
                continue;
            }
            if (o->y > top) {
                continue;
            }
            dx = probe.o.x - o->x;
            dz = probe.o.z - o->z;
            ox = probe.o.w + o->w - abs(dx);
            oz = probe.o.d + o->d - abs(dz);
            if (ox > 0 && oz > 0 && py < o->y + o->h && func_80043930(&probe, &D_800A7A20[i], o) <= 0xFA) {
                o->hit++;
                o->damage += D_800A7A20[i].damage;
                o->attacker = i;
                D_800A7A20[i].active = 0;
                D_800A30D4--;
                if (D_800A7A20[i].kind == 2) {
                    func_80038554((SVECTOR *)&D_800A7A20[i]);
                } else {
                    func_8005A42C((SVECTOR *)o, D_800A7A20[i].pos.vy - o->y, 0x200);
                }
                break;
            }
        }
        if (D_800A7A20[i].active == 0) {
            continue;
        }
        for (k = 0; k < 2; k++) {
            if (k == 0) {
                probe.o.hit = func_80038B00(&probe.pos, (SVECTOR *)&D_800A7A20[i].vel.vx, i, D_800A7A20[i].damage);
            } else if (D_800A7A20[i].timer != 0x14) {
                probe.o.hit = func_800385F4(&probe.pos, (SVECTOR *)&D_800A7A20[i].vel.vx);
            }
            if (probe.o.hit != 0) {
                D_800A7A20[i].timer = 0;
                if (D_800A7A20[i].kind == 0) {
                    func_8004D1D8((SVECTOR *)&D_800A7A20[i], (SVECTOR *)&D_800A7A20[i].vel.vx, 0);
                } else {
                    func_80038554((SVECTOR *)&D_800A7A20[i]);
                }
                break;
            }
        }
        D_800A7A20[i].timer--;
        if (D_800A7A20[i].timer < 0) {
            D_800A7A20[i].active = 0;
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
    PointXZ pt[4];
    SVECTOR mid;
    s16 *cell;
    Collider *b;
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
    PointXZ *p;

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
            if (!(b->rot.vy & 0x7FF)) {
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
                a = tab[(b->rot.vy + 0x400) & 0xFFF];
                bb = tab[(b->rot.vy + 0x800) & 0xFFF];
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
    PointXZ pt[4];
    SVECTOR mid;
    Collider *b;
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
        b = D_800A5E90[i];
        if (b->y > top || b->y + b->h < bot) {
            continue;
        }
        if (func_8002A3C4(&mid, b) > range) {
            continue;
        }
        hit = 0;
        if (!(b->rot.vy & 0x7FF)) {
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
        a = tab[(b->rot.vy + 0x400) & 0xFFF];
        bb = tab[(b->rot.vy + 0x800) & 0xFFF];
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
        b->attacker = kind;
        b->hit++;
        b->damage += damage;
        return -1;
    }
    return 0;
}
