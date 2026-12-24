#include "common.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "task.h"
#include "dh1/object.h"
#include "dh1/prim.h"
#include "dh1/vec.h"
#include "dh1/world.h"
#include "dh1/actor/enemy.h"
#include "dh1/actor/spawn.h"
#include "dh1/effect/effect.h"
#include "dh1/engine/sound.h"
#include "dh1/engine/task.h"
#include "dh1/gfx/camera.h"
#include "dh1/gfx/draw.h"
#include "dh1/gfx/gte.h"
#include "dh1/gfx/model.h"
#include "dh1/level/bomb.h"
#include "dh1/level/collision.h"
#include "dh1/level/level_load.h"
#include "dh1/level/path.h"
#include "dh1/main.h"
#include "dh1/object/breakable.h"
#include "dh1/object/item.h"
#include "dh1/object/level_object.h"
#include "dh1/object/scenery.h"
#include "dh1/player/player_state.h"
#include "dh1/ui/high_score.h"
#include "dh1/ui/hud.h"
#include "dh1/ui/radar.h"
#include "dh1/ui/results.h"
#include "dh1/ui/text.h"
#include "dh1/ui/title.h"

extern struct {
    u8 *model;
} D_801D7184;
extern u16 D_8008523C[];
void func_80056A64(void);

INCLUDE_DATA("asm/dh1/nonmatchings/object/level_object", D_800851C4);

INCLUDE_DATA("asm/dh1/nonmatchings/object/level_object", D_800851C8);

INCLUDE_DATA("asm/dh1/nonmatchings/object/level_object", D_8008523C);
s16 func_8002501C(void *obj, void *model, s16 fade, s32 shadow, Anim *animp);
void func_8004DA48();
void func_800514D8(SVECTOR *pos, SVECTOR *rot, s16 type);

INCLUDE_RODATA("asm/dh1/nonmatchings/object/level_object", D_8007B0A4);

INCLUDE_RODATA("asm/dh1/nonmatchings/object/level_object", D_8007B0B4);

void func_800569DC(void) {
    struct Task *task;
    NoiseList *p;
    s16 i;

    task = createTask(func_80056A64, 1, 0xF2);
    if (task != NULL) {
        D_801F7D70 = task;
        p = D_801F7D70->vals;
        for (i = 0; i < 20; i++) {
            p->pos[i].vx = 0;
            p->pos[i].vy = 0;
            p->pos[i].vz = 0;
            p->loudness[i] = 0;
            p->timer[i] = 0;
        }
        p->count = 0;
    }
}

void func_80056A64(void) {
    NoiseList *d = (NoiseList *)gCurTask->vals;
    s16 i;
    int unused[4];

    for (i = 0; i < 20; i++) {
        if (d->timer[i] != 0) {
            if (--d->timer[i] == 0) {
                d->count--;
            }
        }
    }
}

void func_80056ADC(SVECTOR *v, s16 arg1) {
    NoiseList *p = D_801F7D70->vals;
    s16 i;

    if (p->count == 20) {
        return;
    }
    for (i = 0; i < 20; i++) {
        if (p->timer[i] == 0) {
            p->pos[i].vx = v->vx;
            p->pos[i].vy = v->vy;
            p->pos[i].vz = v->vz;
            p->loudness[i] = arg1;
            p->timer[i] = 3;
            p->count++;
            return;
        }
    }
}

s16 func_80056B8C(SVECTOR *from, s16 range) {
    NoiseList *p = D_801F7D70->vals;
    s32 best;
    s16 found;
    s16 i;
    s32 d;

    if (p->count == 0) {
        return -1;
    }
    best = 0x7FFF0000;
    found = -1;
    for (i = 0; i < p->count; i++) {
        d = distanceXZ(from, &p->pos[i]) - p->loudness[i];
        if (d < 0) {
            d = 0;
        }
        if (d < range && d < best) {
            best = d;
            found = i;
        }
    }
    return found;
}

typedef struct {
    s16 v[4][2];
} CellSteps;

extern CellSteps D_8007B0A4;

void func_80056C94(LevelObject *p, s16 arg1, u16 flags) {
    CellSteps off = D_8007B0A4;
    s16 open = arg1 - 0x3C;
    LevelObject *q;
    LiftDoors *w;
    s16 dx, dz, a, b;
    s16 i;
    s16 side;
    s16 *s0;
    s16 *s1;

    p[1].type = 0xFFFF;
    p->rot.vy = 0x800 - ((flags << 6) & 0xC00);
    w = &p->part.lift;
    q = p + 1;
    p->pos.vx = (p->pos.vx & ~0x1FF) + 0x100;
    p->pos.vz = (p->pos.vz & ~0x1FF) + 0x100;
    if (flags & 0x10) {
        dx = 0x200;
        dz = 0;
        a = 0x200;
        b = 0x300;
    } else {
        dx = 0;
        dz = 0x200;
        a = 0x300;
        b = 0x200;
    }
    p->box.w = a;
    p->box.h = 0x800;
    p->box.d = b;
    p->box.rot.vy = 0;
    p->box.x = p->pos.vx - dx;
    p->box.y = p->pos.vy;
    p->box.z = p->pos.vz - dz;
    q->box.x = dx + p->pos.vx;
    q->box.y = p->pos.vy;
    q->box.z = dz + p->pos.vz;
    q->box.w = a;
    q->box.h = 0x800;
    q->box.d = b;
    q->box.rot.vy = 0;
    for (i = 0; i < D_800A31DC; i++) {
        if (D_800A3084[i].type == 3 && D_800A3084[i].id == (s16)(flags & 0xF)) {
            D_800A3084[i].liftYaw = p->rot.vy;
            if (open) {
                D_800A3084[i].liftModel = 1;
            } else {
                D_800A3084[i].liftModel = 0;
            }
            D_800A3084[i].x = p->pos.vx;
            D_800A3084[i].liftY = p->pos.vy;
            D_800A3084[i].z = p->pos.vz;
            D_800A3084[i].object = p - D_800A3564;
            break;
        }
    }
    w->bothSides = open;
    side = (flags >> 4) & 3;
    w->side = side;
    w->width = 0x1F;
    w->passable = 0;
    w->corner[0].vx = w->corner[1].vx = p->pos.vx + off.v[side][0];
    w->corner[0].vz = w->corner[1].vz = p->pos.vz + off.v[(side - 1) & 3][0];
    w->corner[2].vx = w->corner[3].vx = p->pos.vx + off.v[side][1];
    w->corner[2].vz = w->corner[3].vz = p->pos.vz + off.v[(side - 1) & 3][1];
    w->corner[0].vy = w->corner[2].vy = p->pos.vy + 0x500;
    w->corner[1].vy = w->corner[3].vy = p->pos.vy;
    side = (side + 2) & 3;
    w->corner[4].vx = w->corner[5].vx = p->pos.vx + off.v[side][0];
    w->corner[4].vz = w->corner[5].vz = p->pos.vz + off.v[(side - 1) & 3][0];
    w->corner[6].vx = w->corner[7].vx = p->pos.vx + off.v[side][1];
    w->corner[6].vz = w->corner[7].vz = p->pos.vz + off.v[(side - 1) & 3][1];
    w->corner[4].vy = w->corner[6].vy = p->pos.vy + 0x500;
    w->corner[5].vy = w->corner[7].vy = p->pos.vy;
    if (D_800A2FFC == 0) {
        D_800A301C++;
        D_800A3074++;
    }
}

void func_8005704C(void *arg0, void *arg1, GridCell *self) {
    LevelObject *obj = &D_800A3564[self->object];
    LiftDoors *wall = &obj->part.lift;
    SVECTOR a;
    SVECTOR b;
    ModelFace f;
    s16 w;
    s16 dx;
    s16 dz;

    if (obj->part.lift.passable == 0) {
        func_80042538(&obj->box);
        func_80042538(&obj[1].box);
    }
    f.v[1] = &b;
    f.v[2] = &a;
    f.tex = 0xE18;
    f.flags = 0x300;
    a.vy = wall->corner[0].vy;
    b.vy = wall->corner[1].vy;
    w = wall->width * 16 + 0x20;
    switch (wall->side) {
    case 0:
        dx = -w;
        dz = 0;
        break;
    case 2:
        dx = w;
        dz = 0;
        break;
    case 3:
        dx = 0;
        dz = w;
        break;
    case 1:
        dx = 0;
        dz = -w;
        break;
    default:
        dx = 0;
        dz = 0;
        break;
    }
    a.vx = b.vx = dx + wall->corner[0].vx;
    a.vz = b.vz = dz + wall->corner[0].vz;
    f.v[0] = &wall->corner[1];
    f.v[3] = &wall->corner[0];
    if (self->distant == 0) {
        func_800308F8((Face *)&f);
    } else {
        func_80030EA4((Face *)&f);
    }
    a.vx = b.vx = wall->corner[2].vx - dx;
    a.vz = b.vz = wall->corner[2].vz - dz;
    f.v[0] = &wall->corner[3];
    f.v[3] = &wall->corner[2];
    if (self->distant == 0) {
        func_800308F8((Face *)&f);
    } else {
        func_80030EA4((Face *)&f);
    }
    if (wall->bothSides != 0) {
        a.vx = b.vx = wall->corner[4].vx - dx;
        a.vz = b.vz = wall->corner[4].vz - dz;
        f.v[0] = &wall->corner[5];
        f.v[3] = &wall->corner[4];
        if (self->distant == 0) {
            func_800308F8((Face *)&f);
        } else {
            func_80030EA4((Face *)&f);
        }
        a.vx = b.vx = dx + wall->corner[6].vx;
        a.vz = b.vz = dz + wall->corner[6].vz;
        f.v[0] = &wall->corner[7];
        f.v[3] = &wall->corner[6];
        if (self->distant == 0) {
            func_800308F8((Face *)&f);
        } else {
            func_80030EA4((Face *)&f);
        }
    }
}

typedef struct {
    s16 v[21];
} KindLooks;
extern KindLooks D_8007B0B4;

void func_800572F4(SpawnGroup *d) {
    s32 c;
    Anim part;
    SVECTOR pos;
    KindLooks tbl = D_8007B0B4;
    SpawnRecord *spawn;
    CharacterLook *e;
    u32 *ot;
    s32 r;
    s16 a;
    s16 i;
    s16 j;
    s32 sn;
    s32 cs;

    part.flags = 0;
    part.id = 0;
    part.time = 1;
    part.blendState = 0;
    part.unk2A = 0xDAC;
    part.blendStep = 0x1000;
    part.id = 4;
    part.limbWidth = 100;
    part.noBlend = 0;
    part.headTurn = 0;
    for (i = 0; i < d->count; i++) {
        spawn = (SpawnRecord *)(D_800A2F1C + d->ids[i] * 0x1C);
        e = &D_800A30B4[spawn->look];
        a = spawn->weapon - 1;
        if (a < 0) {
            a = 0;
        }
        part.headTex = e->headTex;
        part.shirtTex = e->shirtTex;
        part.legsTex = e->legsTex;
        part.shoesTex = e->shoesTex;
        part.overlayTex = e->overlayTex;
        part.bodyType = e->bodyType;
        part.unk2E = 0;
        part.id = D_8007C550[a];
        d->pos[i].vy = d->body[0].pos.vy;
        if (spawn->kind == 13 || spawn->kind == 14) {
            d->body[1].pos.vy = d->body[0].pos.vy;
            func_80032344((ModelInst *)&d->body[1], 1);
        } else if (func_8002501C(&d->pos[i], &d->rot[i], 0xFFF, 0, &part) == 9 && D_800A326C >= 9) {
            if (D_801C1F00 != 0) {
                func_80031ED0(&d->pos[i], &d->rot[i], spawn->kind);
            } else {
                ot = &gCurOt[D_800A326C];
                if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                    AddPrims(ot, D_800A2FAC + 0x14, D_800A2FAC);
                }
            }
        }
        switch (spawn->kind) {
        case 6:
        case 12:
        case 15:
        case 16:
        case 17:
            e = &D_800A30B4[tbl.v[spawn->kind]];
            part.headTex = e->headTex;
            part.shirtTex = e->shirtTex;
            part.legsTex = e->legsTex;
            part.shoesTex = e->shoesTex;
            part.overlayTex = e->overlayTex;
            part.bodyType = e->bodyType;
            for (j = 0; j < 5; j++) {
                c = D_800854C0[((j << 9) + 0x400) & 0xFFF];
                pos.vx = ((D_800854C0[(j << 9) & 0xFFF] * 3) >> 5) + d->pos[0].vx;
                pos.vy = d->body[0].pos.vy;
                pos.vz = ((c * 3) >> 5) + d->pos[0].vz;
                if (func_8002501C(&pos, &d->rot[0], 0xFFF, 0, &part) == 9) {
                    ot = &gCurOt[D_800A326C];
                    if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                        AddPrims(ot, D_800A2FAC + 0x14, D_800A2FAC);
                    }
                }
            }
            break;
        case 1:
            e = &D_800A30B4[spawn->args[1]];
            part.headTex = e->headTex;
            part.shirtTex = e->shirtTex;
            part.legsTex = e->legsTex;
            part.shoesTex = e->shoesTex;
            part.overlayTex = e->overlayTex;
            part.bodyType = e->bodyType;
            r = d->rot[i].vy;
            sn = D_800854C0[r];
            cs = D_800854C0[(r + 0x400) & 0xFFF];
            pos.vx = (-(sn << 9) >> 12) + d->pos[i].vx;
            pos.vy = d->body[0].pos.vy;
            pos.vz = ((cs << 9) >> 12) + d->pos[i].vz;
            if (func_8002501C(&pos, &d->rot[0], 0xFFF, 0, &part) == 9) {
                ot = &gCurOt[D_800A326C];
                if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                    AddPrims(ot, D_800A2FAC + 0x14, D_800A2FAC);
                }
            }
            break;
        }
    }
}

void func_80057918(SpawnGroup *p, s16 color) {
    SVECTOR v;
    s16 a;
    s16 r;
    s32 dx, dz;

    func_8002A270(&p->center, color);
    for (a = 0; a < 0x1000; a += 0x80) {
        r = p->radius;
        dx = D_800854C0[a & 0xFFF] * r;
        dz = D_800854C0[(a + 0x400) & 0xFFF] * r;
        v.vx = (dx >> 12) + p->center.vx;
        v.vy = p->center.vy;
        v.vz = p->center.vz - (dz >> 12);
        func_8002A270(&v, (p->radius >> 7) + 7);
    }
}

void func_80057A10(void) {
    SpawnGroup *d = (SpawnGroup *)gCurTask->vals;
    Actor *player;
    struct Task *self;
    s32 params[6];
    s32 xy;
    s16 vol;
    s16 vpan;
    s16 pan;
    s16 big;
    s16 any;
    s16 i;

    PushMatrix();
    SetRotMatrix(&D_801C0B64);
    SetTransMatrix(&D_801C0B64);
    D_800A326C = RotTransPers((SVECTOR *)d, &xy, (s32 *)&D_800A2EFC, &D_800A3394) >> 1;
    gCurOt -= 30;
    if (D_800A326C > D_800A2A22) {
        func_80032344((ModelInst *)&d->body[0], 1);
    } else {
        func_80032344((ModelInst *)&d->body[0], 0);
    }
    gCurOt += 30;
    PopMatrix();
    d->radius = (d->radius + 0x80) & 0x7FF;
    switch (d->state) {
    case 0:
        func_800572F4(d);
        d->body[0].pos.vy = d->floorY + d->height;
        d->height += d->speed;
        vol = lerp12(0x400, 0x480, d->height < 0 ? -d->height : d->height);
        vpan = func_800508F0(&d->body[0].pos);
        pan = func_80050974(&d->body[0].pos, 0x3FFF);
        setVoicePitch(d->voice, vol);
        func_80050158(d->voice, pan, vpan);
        if (d->height == 0) {
            d->state++;
            d->doors->width = 0x1F;
            stopVoice(d->voice);
            params[0] = 0x17;
            params[1] = func_80050974(&d->body[0].pos, 0x3FFF);
            params[2] = func_800508F0(&d->body[0].pos) * 4;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            d->voice = func_8004FB78(params);
            params[0] = 0x18;
            params[1] = func_80050974(&d->body[0].pos, 0x3FFF);
            params[2] = func_800508F0(&d->body[0].pos) * 4;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            d->voice = func_8004FB78(params);
        }
        if (d->isExit != 0) {
            func_80057918(d, 6);
        }
        break;
    case 1:
        func_800572F4(d);
        d->body[0].pos.vy = d->floorY;
        d->doors->width--;
        d->height++;
        if (d->isExit != 0) {
            func_80057918(d, 6);
        }
        if (d->height == 0x20) {
            if (d->isExit == 0) {
                func_8003D280();
            } else {
                d->doors->passable = -1;
            }
            any = 0;
            d->state++;
            d->doors->width = 0;
            big = 0;
            for (i = 0; i < d->count; i++) {
                switch (D_800A2F1C[d->ids[i] * 0x1C]) {
                case 0:
                case 4:
                case 13:
                case 14:
                    break;
                case 6:
                case 12:
                case 15:
                case 16:
                case 17:
                    big = -1;
                default:
                    any = -1;
                    break;
                }
            }
            if (big != 0) {
                params[0] = 0x3D;
            } else if (any != 0) {
                params[0] = 0x38;
            } else {
                break;
            }
            params[1] = func_80050974((SVECTOR *)d, 0x3FFF);
            params[2] = func_800508F0((SVECTOR *)d) * 4;
            params[3] = (s16)randRange(0x100) + 0x380;
            params[4] = 0;
            params[5] = 1;
            params[3] += D_801C1EF0.voicePitch;
            func_8004FB78(params);
        }
        break;
    case 2:
        if (d->isExit == 0) {
            if (++d->height >= 0x78) {
                d->height = 0;
                d->state++;
                params[0] = 0x18;
                params[1] = func_80050974(&d->body[0].pos, 0x3FFF);
                params[2] = func_800508F0(&d->body[0].pos) * 4;
                params[3] = 0x400;
                params[4] = 0;
                params[5] = 0;
                d->voice = func_8004FB78(params);
            }
            break;
        }
        func_80057918(d, 4);
        func_800572F4(d);
        if (D_800A32CC == 0) {
            if (D_801F7D50.task != NULL) {
                player = (Actor *)D_801F7D50.task->vals;
                xy = distanceXZ(&player->pos, (SVECTOR *)d);
                if ((u32)xy < 0x200) {
                    params[0] = 0x28;
                    params[1] = 0x3FFF;
                    params[2] = 0;
                    params[3] = 0x400;
                    params[4] = 0;
                    params[5] = 1;
                    params[3] += D_801C1EF0.voicePitch;
                    d->voice = func_8004FB78(params);
                    d->height = 0;
                    d->ids[1] = 0;
                    d->state++;
                    d->count++;
                    d->pos[1].vx = player->pos.vx;
                    d->pos[1].vy = player->pos.vy;
                    d->pos[1].vz = player->pos.vz;
                    d->rot[1].vx = 0;
                    d->rot[1].vy = player->rot.vy;
                    d->rot[1].vz = 0;
                    D_801D2068.status.weapon = player->weapon;
                    D_801D2068.status.health = player->health;
                    D_801D2068.status.ammo = player->ammo;
                    D_801D2068.status.armour = player->armour;
                    D_801D2068.status.grenades[0] = player->grenades[0];
                    D_801D2068.status.grenades[1] = player->grenades[1];
                    self = gCurTask;
                    D_801D2068.status.grenades[2] = player->grenades[2];
                    gCurTask = D_801F7D50.task;
                    removeCurrentTask();
                    gCurTask = self;
                    D_801F7D50.task = NULL;
                    D_800A3174 = 0;
                    D_800A32CC = -1;
                }
            }
        } else if ((++d->height & 0xF) == 3) {
            d->center.vy += 0x400;
            func_80060A80((SVECTOR *)d, 0, 0);
            d->center.vy -= 0x400;
        }
        break;
    case 3:
        if (d->isExit != 0) {
            func_800572F4(d);
        }
        d->doors->width++;
        if (++d->height == 0x20) {
            d->state++;
            d->doors->width = 0x1F;
            params[0] = 0x16;
            params[1] = func_80050974(&d->body[0].pos, 0x3FFF);
            params[2] = func_800508F0(&d->body[0].pos) * 4;
            params[3] = 0x200;
            params[4] = 0;
            params[5] = 0;
            d->voice = func_8004FB78(params);
        }
        break;
    case 4:
        vol = lerp12(0x400, 0x480, d->height < 0 ? -d->height : d->height);
        vpan = func_800508F0(&d->body[0].pos);
        pan = func_80050974(&d->body[0].pos, 0x3FFF);
        setVoicePitch(d->voice, vol);
        func_80050158(d->voice, pan, vpan);
        if (d->isExit != 0) {
            func_800572F4(d);
        }
        d->body[0].pos.vy = d->floorY + d->height;
        d->height -= d->speed;
        if (d->height == d->startHeight) {
            stopVoice(d->voice);
            d->state = 0;
            D_800A3084[d->node].liftBusy = 0;
            removeCurrentTask();
            D_800A344C--;
        }
        break;
    }
}

INCLUDE_RODATA("asm/dh1/nonmatchings/object/level_object", D_8007B18C);

typedef struct {
    s16 v[5];
} ModelIds;
extern ModelIds D_8007B18C;

void func_800582A0(LevelObject *obj, s16 type, s16 arg2) {
    ModelIds models = D_8007B18C;

    obj->rot.vx = 0;
    obj->rot.vy = randRange(0x1000);
    obj->rot.vz = 0;
    obj->scale.vx = 0x1000;
    obj->scale.vy = 0x1000;
    obj->scale.vz = 0x1000;
    obj->box.w = 0x100;
    obj->box.h = 0x200;
    obj->box.d = 0x100;
    obj->box.x = obj->pos.vx;
    obj->box.y = obj->pos.vy;
    obj->box.z = obj->pos.vz;
    obj->box.rot.vy = obj->rot.vy;
    obj->model = D_801D70F0[models.v[type - 66]];
    obj->part.pickup.item = arg2 & 0x1F;
    obj->part.pickup.event = arg2 >> 5;
    obj->part.pickup.model = models.v[type - 66];
}

extern void func_800514D8();

void func_800583AC(void *arg0, void *arg1, GridCell *self) {
    LevelObject *obj = &D_800A3564[self->object];
    SVECTOR *target;

    if (obj->active != 0) {
        obj->box.rot.vy = obj->rot.vy = (obj->rot.vy + 0x10) & 0xFFF;
        func_80032344((ModelInst *)obj, 1);
        if (D_801F7D50.task != NULL) {
            target = (SVECTOR *)D_801F7D50.task->vals;
            if (distanceXZ((SVECTOR *)obj, target) < 0x180 && target->vy - obj->pos.vy < 0x200) {
                func_8004DE24((ModelInst *)obj, 0x50);
                func_800514D8(obj, &obj->rot.vx, obj->part.pickup.item);
                if (obj->part.pickup.event != 0) {
                    D_800A61D0[obj->part.pickup.event] = -1;
                }
                obj->active = 0;
            }
        }
    }
}

void func_800584A4(LevelObject *obj) {
    obj->rot.vx = 0;
    obj->pos.vx = (obj->pos.vx & ~0x1FF) + 0x100;
    obj->pos.vz = (obj->pos.vz & ~0x1FF) + 0x100;
    obj->rot.vy = randRange(0x1000);
    obj->rot.vz = 0;
    obj->scale.vx = 0x1000;
    obj->scale.vy = 0x1000;
    obj->scale.vz = 0x1000;
    obj->model = D_801D7184.model;
    obj->part.timer = 1;
}

void func_80058520(void *arg0, void *arg1, GridCell *self) {
    LevelObject *obj = &D_800A3564[self->object];

    if (--obj->part.timer <= 0) {
        obj->rot.vy += 0x20;
        func_8004DA48(obj, &obj->rot.vx, 0x25, 0, 0x40, 0, 0x1000, 0x10, (s16)randRange(0x200));
        obj->part.timer = 10;
    }
}

void func_800585D4(void) {
    Actor *src = (Actor *)gCurTask->vals;
    LevelObject *obj;
    GridCell *cell;
    s16 gx, gz;

    gx = (src->pos.vx >> 9) + D_800A79F0.x;
    gz = (src->pos.vz >> 9) + D_800A79F0.z;
    cell = D_800A79F0.cells + D_800A79F0.w * gz + gx;
    cell->handler = func_800583AC;
    cell->object = D_800A3074;
    obj = &D_800A3564[D_800A3074];
    obj->active = -1;
    obj->pos.vx = src->pos.vx;
    obj->pos.vy = src->pos.vy;
    obj->pos.vz = src->pos.vz;
    obj->rot.vx = src->rot.vx;
    obj->rot.vy = src->startYaw;
    obj->rot.vz = src->rot.vz;
    obj->scale.vx = 0x1000;
    obj->scale.vy = 0x1000;
    obj->scale.vz = 0x1000;
    obj->model = D_801D70F0[38];
    obj->box.x = obj->pos.vx;
    obj->box.y = obj->pos.vy;
    obj->box.w = 0x100;
    obj->box.h = 0x200;
    obj->box.d = 0x100;
    obj->type = 0xFF00;
    obj->part.pickup.event = 0;
    obj->part.pickup.model = 0x26;
    obj->box.z = obj->pos.vz;
    obj->box.rot.vy = obj->rot.vy;
    obj->part.pickup.item = src->drop;
    D_800A3074++;
    func_8003D8EC(src, -1);
    removeCurrentTask();
}

void func_80058788(void) {
    s16 i;
    s16 count;
    LevelObject *obj;
    GridCell *cell;
    s16 col;
    s16 row;

    count = 0;
    for (i = 0; i < D_800A3074; i++) {
        obj = &D_800A3564[i];
        if (obj->type == 0xFF00) {
            col = (obj->pos.vx >> 9) + D_800A79F0.x;
            row = (obj->pos.vz >> 9) + D_800A79F0.z;
            count++;
            cell = D_800A79F0.cells + D_800A79F0.w * row + col;
            cell->handler = 0;
            cell->object = 0;
            obj->active = 0;
        }
    }
    D_800A3074 -= count;
}

typedef struct {
    s16 model;
    s16 shedModel;
    s16 frames;
    s16 height;
} ShedDef;

extern ShedDef D_800851C4[];

void func_80058898(LevelObject *obj, s16 type) {
    s16 idx = type - 72;
    s16 model = D_800851C4[idx].model;
    s16 animModel = D_800851C4[idx].shedModel;
    ShedFaces *anim;
    s16 i;

    obj->rot.vz = 0;
    obj->rot.vy = 0;
    obj->rot.vx = 0;
    obj->scale.vz = 0x1000;
    obj->scale.vy = 0x1000;
    obj->scale.vx = 0x1000;
    obj->model = D_801D70F0[model];
    obj->box.x = obj->pos.vx;
    obj->box.y = obj->pos.vy;
    obj->box.w = 0x80;
    obj->box.z = obj->pos.vz;
    obj->box.h = D_800851C4[idx].height;
    obj->box.d = 0x80;
    obj->box.damage = 0;
    obj->part.shed.timer = 0;
    obj->part.shed.shake = 0;
    anim = &obj->part.shed;
    if (animModel != -1) {
        anim->model = D_801D70F0[animModel];
        anim->left = anim->count = D_800851C4[idx].frames;
        anim->hasFaces = -1;
        for (i = 0; i < anim->count; i++) {
            anim->used[i] = 1;
        }
    } else {
        anim->hasFaces = 0;
        anim->count = 0;
        anim->timer = 0;
        anim->left = 0;
    }
}

void func_800589E8(void *arg0, void *arg1, GridCell *self) {
    LevelObject *obj = &D_800A3564[self->object];
    ShedFaces *faces = &(obj)->part.shed;
    ModelFace *f;
    s32 params[6];
    s16 i;

    if (obj->active == 0) {
        return;
    }
    if (obj->box.damage != 0) {
        func_8003516C(obj);
        if (D_801C1EFC != 0) {
            params[0] = 0x2B;
            params[1] = func_80050974((SVECTOR *)obj, 0x3FFF);
            params[2] = func_800508F0((SVECTOR *)obj) * 4;
            params[3] = 0x500;
            params[4] = 0;
            params[5] = 0;
            func_8004FB78(params);
        }
    }
    obj->box.damage = 0;
    obj->box.rot.vy = obj->rot.vy;
    func_80042538(&obj->box);
    func_80032344((ModelInst *)obj, 1);
    if (faces->shake != 0) {
        obj->rot.vx = D_8008523C[faces->shake];
        obj->rot.vy += 0x10;
        faces->shake--;
    }
    if (faces->left == 0) {
        return;
    }
    if (faces->timer != 0) {
        faces->timer--;
    }
    SetRotMatrix(&D_801FB868);
    SetTransMatrix(&D_801FB868);
    f = ((Model *)faces->model)->faces;
    for (i = 0; i < faces->count; i++, f++) {
        if (faces->used[i] != 0) {
            D_8007FF9C[f->flags & 0x1F](f);
        }
    }
    SetRotMatrix(&D_801C0B64);
    SetTransMatrix(&D_801C0B64);
}

void func_80058C04(LevelObject *obj, s16 type, s16 flags) {
    s16 idx;
    s16 on;
    s16 dir;
    Lamp *glow;

    obj->pos.vy = (flags & 0x3F) << 6;
    on = flags & 0x80;
    dir = (flags & 0xC0) << 4;
    idx = type - 0x30;
    glow = &obj->part.lamp;
    obj->pos.vy += D_80080A18[D_800A307C];
    obj->rot.vz = 0;
    obj->rot.vy = 0;
    obj->rot.vx = 0;
    obj->scale.vz = 0x1000;
    obj->scale.vy = 0x1000;
    obj->scale.vx = 0x1000;
    obj->model = D_801D70F0[idx];
    obj->box.x = obj->pos.vx;
    obj->box.y = obj->pos.vy - 0x180;
    obj->box.z = obj->pos.vz;
    obj->box.damage = 0;
    obj->box.rot.vy = 0;
    obj->box.w = 0x60;
    obj->box.h = 0x800;
    obj->box.d = 0x60;
    obj->part.lamp.phase = randRange(0x1000);
    obj->part.lamp.size = 0x2FD4;
    if (idx == 11) {
        obj->part.lamp.flicker = -1;
    } else {
        obj->part.lamp.flicker = 0;
    }
    glow->state = 0;
    switch (idx) {
    case 0:
        if (on) {
            glow->r = 0x40;
            glow->g = 0x40;
            glow->b = 0x40;
        } else {
            glow->r = 0x10;
            glow->g = 0x10;
            glow->b = 0x40;
        }
        break;
    case 1:
        if (on) {
            glow->r = 0x40;
            glow->g = 0x10;
            glow->b = 0x40;
        } else {
            glow->r = 0x50;
            glow->g = 0x10;
            glow->b = 0x10;
        }
        break;
    case 2:
        if (on) {
            glow->r = 0x10;
            glow->g = 0x40;
            glow->b = 0x10;
            break;
        }
    case 11:
        glow->r = 0x40;
        glow->g = 0x40;
        glow->b = 0x10;
        break;
    case 42:
        glow->r = 0x10;
        glow->g = 0x40;
        glow->b = 0x10;
        glow->size = 0x4000;
        obj->model = D_801D70F0[62];
        obj->rot.vy = dir;
        glow->state = 999;
        break;
    case 43:
        glow->r = 0x10;
        glow->g = 0x40;
        glow->b = 0x10;
        glow->size = 0x4000;
        obj->model = D_801D70F0[63];
        obj->rot.vy = dir;
        glow->state = 999;
        break;
    case 44:
        glow->r = 0x40;
        glow->g = 0x10;
        glow->b = 0x10;
        glow->size = 0x4000;
        obj->model = D_801D70F0[64];
        obj->rot.vy = dir;
        glow->state = 999;
        break;
    }
}

extern u8 *D_801D7084[];
extern u8 *D_801D70B8[];

INCLUDE_DATA("asm/dh1/nonmatchings/object/level_object", D_80085250);

INCLUDE_DATA("asm/dh1/nonmatchings/object/level_object", D_80085254);

extern void *D_800A3154;

void func_80058E74(void *arg0, void *arg1, GridCell *self) {
    LevelObject *obj = &D_800A3564[self->object];
    Lamp *q = (Lamp *)&obj->part.lamp.phase;
    HalfUvFT4Tp *prim;
    SVECTOR v;
    SVECTOR p;
    s16 sxy[2];
    u8 *tex;
    u32 *ot;
    s32 z;
    s32 cs;
    s32 sn;
    s32 k;
    u16 u3;
    s32 m;
    s16 size;
    s16 c;
    s16 t;
    s16 a;
    u8 r, g, b;

    v.vx = 0;
    v.vy = -0xE0;
    v.vz = 0;
    switch (obj->part.lamp.state) {
    case 0:
        break;
    case 1:
        obj->rot.vx += q->swingX;
        if (obj->rot.vx >= 0) {
            q->swingX -= 5;
            obj->rot.vx -= 4;
        } else {
            q->swingX += 5;
            obj->rot.vx += 4;
        }
        obj->rot.vz += q->swingZ;
        if (obj->rot.vz >= 0) {
            q->swingZ -= 5;
            obj->rot.vz -= 4;
        } else {
            q->swingZ += 5;
            obj->rot.vz += 4;
        }
        if ((obj->rot.vx < 0 ? -obj->rot.vx : obj->rot.vx) < 10 && (q->swingX < 0 ? -q->swingX : q->swingX) < 5 &&
            (obj->rot.vz < 0 ? -obj->rot.vz : obj->rot.vz) < 10 && (q->swingZ < 0 ? -q->swingZ : q->swingZ) < 5) {
            q->state++;
        }
        break;
    case 2:
        obj->box.damage = 0;
        obj->rot.vx = 0;
        obj->rot.vz = 0;
        obj->part.lamp.state = 0;
        break;
    case 999:
        v.vy = 0;
        break;
    }
    func_80032344((ModelInst *)obj, 1);
    SetRotMatrix(&D_801FB868);
    SetTransMatrix(&D_801FB868);
    prim = gNextPrim;
    z = RotTransPers(&v, (s32 *)sxy, &D_800A2EFC, &D_800A3394) >> 1;
    D_800A326C = z - 20;
    if (D_800A326C > 8 && D_800A326C < 0x600) {
        r = q->r;
        g = q->g;
        b = q->b;
        if (q->flicker != 0) {
            k = randRange(0x200);
            m = (u16)q->size - 0x100;
            size = (s16)(k + m) / D_800A326C;
            g = lerp12(0x10, 0x40, (s16)randRange(0x1000));
        } else {
            size = q->size / D_800A326C;
        }
        if (D_800A326C > D_800A2A22) {
            c = (0x100 - (D_800A326C - D_800A2A22)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            t = c << 5;
            r = lerp12(0, r, t);
            g = lerp12(0, g, t);
            b = lerp12(0, b, t);
            v.vx = 0xA0;
            v.vy = 0;
            v.vz = 0x78;
            p.vy = 0;
            p.vx = sxy[0];
            p.vz = sxy[1];
            a = -angleXZ(&v, &p) + 0x200;
            sn = (size * D_800854C0[a & 0xFFF]) >> 12;
            cs = (size * D_800854C0[(a + 0x400) & 0xFFF]) >> 12;
            prim->x0 = sxy[0] - cs;
            prim->y0 = sn + sxy[1];
            prim->x1 = sn + sxy[0];
            prim->y1 = cs + sxy[1];
            prim->x2 = sxy[0] - sn;
            prim->y2 = sxy[1] - cs;
            prim->x3 = cs + sxy[0];
            prim->y3 = sxy[1] - sn;
            tex = (u8 *)D_800A3154 + 0xC34;
            *(u32 *)&prim->uv0 = *(u32 *)(tex + 0);
            prim->uvt1 = *(u32 *)(tex + 0x14);
            prim->uv2 = *(u16 *)(tex + 8);
            u3 = *(u16 *)(tex + 0xC);
            prim->code = 0x2C;
            setlen(prim, 9);
            prim->r0 = r;
            prim->g0 = g;
            prim->b0 = b;
            prim->uv3 = u3;
            prim->code = (prim->code & ~1) | 2;
            ot = &gCurOt[D_800A326C];
            if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                AddPrim(ot, prim);
            }
            prim++;
        }
    }
    gNextPrim = prim;
    q->phase += 0x10;
    SetRotMatrix(&D_801C0B64);
    SetTransMatrix(&D_801C0B64);
}

void func_8005942C(LevelObject *obj, s16 idx, s32 angle) {
    s16 speed;
    s32 off;

    angle *= 64;
    obj->pos.vy = angle;
    off = D_80080A18[D_800A307C];
    obj->rot.vz = 0;
    obj->rot.vy = 0;
    obj->rot.vx = 0;
    obj->scale.vz = 0x1000;
    obj->scale.vy = 0x1000;
    obj->scale.vx = 0x1000;
    obj->pos.vy = angle + off;
    obj->model = D_801D7084[idx];
    speed = randRange(16) + 48;
    if ((s16)randRange(2)) {
        speed = -speed;
    }
    obj->part.spin = speed;
}

void func_800594E4(void *arg0, void *arg1, GridCell *self) {
    LevelObject *obj = &D_800A3564[self->object];

    obj->rot.vy = (obj->rot.vy + obj->part.spin) & 0xFFF;
    func_80032344((ModelInst *)obj, 1);
}

void func_80059540(LevelObject *obj, s16 idx, s16 arg) {
    s16 models[5] = { 0x0C, 0x4E, 0x4F, 0x50, 0x51 };
    s16 angle = arg & 7;

    obj->rot.vy = angle << 9;
    obj->rot.vz = 0;
    obj->rot.vx = 0;
    obj->box.w = 0x80;
    obj->box.h = 0x190;
    obj->box.d = 0x280;
    obj->box.damage = 0;
    obj->scale.vz = 0x1000;
    obj->scale.vy = 0x1000;
    obj->scale.vx = 0x1000;
    obj->box.x = obj->pos.vx;
    obj->box.y = obj->pos.vy;
    obj->box.z = obj->pos.vz;
    obj->box.rot.vy = obj->rot.vy;
    obj->model = D_801D70F0[models[arg >> 3]];
    obj->part.table.model = models[arg >> 3];
    obj->part.table.state = 0;
    obj->part.table.homeY = obj->pos.vy;
    obj->part.table.homeX = obj->pos.vx;
    obj->part.table.homeZ = obj->pos.vz;
    obj->part.table.dir = angle;
    obj->part.table.bounces = 2;
    obj->part.table.wrecked = 0;
}

typedef struct {
    s16 dx, dz, ang;
} TableTip;
extern TableTip D_80085250[][4];

void func_8005963C(void *arg0, void *arg1, GridCell *self) {
    LevelObject *obj = &D_800A3564[self->object];
    Table *sub = &obj->part.table;
    s32 params[6];
    SVECTOR unused;
    s32 i;
    s16 a;
    s32 x;

    if (obj->active == 0) {
        return;
    }
    obj->box.push.vx = 0;
    obj->box.push.vy = 0;
    obj->box.push.vz = 0;
    func_80032344((ModelInst *)obj, 1);
    if (obj->box.damage < 0) {
        obj->box.damage = 0;
    }
    switch (sub->state) {
    case 0:
        if (obj->box.damage == 0) {
            break;
        }
        if (obj->box.damage >= 3) {
            func_8004ACD4((SVECTOR *)obj);
            params[0] = (s16)randRange(2) + 16;
            params[1] = func_80050974((SVECTOR *)obj, 0x3FFF);
            params[2] = func_800508F0((SVECTOR *)obj) * 4;
            params[3] = -1;
            params[4] = 0;
            params[5] = 0;
            func_8004FB78(params);
            D_800A2A1A += 10;
            func_80056ADC((SVECTOR *)obj, 0x1200);
            if (sub->wrecked != 0) {
                func_8004DE24((ModelInst *)obj, 100);
                obj->active = 0;
                break;
            }
            func_8004DA48(obj, &obj->rot.vx, sub->model, 0, 0x40, 0, 0x1000, 0x20, 0);
            obj->model = D_801D7184.model;
            obj->scale.vz = 0x4000;
            obj->scale.vy = 0x4000;
            obj->scale.vx = 0x4000;
            obj->part.table.wrecked = 1;
            if ((s16)randRange(2) == 0) {
                break;
            }
        }
        sub->progress = 0x80;
        sub->speed = 0x80;
        sub->state++;
        x = D_800A7A20[obj->box.attacker].vel.vx;
        a = x < 0;
        i = a;
        if (D_800A7A20[obj->box.attacker].vel.vz < 0) {
            i = a | 2;
        }
        sub->tippedX = sub->homeX + D_80085250[sub->dir & 3][i].dx;
        sub->tippedZ = sub->homeZ + D_80085250[sub->dir & 3][i].dz;
        if (sub->dir >= 4) {
            sub->tilt = -D_80085250[sub->dir & 3][i].ang;
        } else {
            sub->tilt = D_80085250[sub->dir & 3][i].ang;
        }
        obj->rot.vz = lerp12(0, sub->tilt, sub->progress);
        a = sub->homeY;
        obj->pos.vy = lerp12(a, a + 0x80, sub->progress);
        obj->box.x = lerp12(sub->homeX, sub->tippedX, sub->progress);
        obj->box.z = lerp12(sub->homeZ, sub->tippedZ, sub->progress);
        obj->box.w = lerp12(0x80, 200, sub->progress);
        obj->box.h = lerp12(400, 0x100, sub->progress);
        break;
    case 1:
        sub->progress += sub->speed;
        sub->speed += 30;
        if (sub->progress >= 0x1000) {
            sub->progress = 0x1000;
            sub->speed = -(sub->speed >> 2);
            sub->bounces--;
        }
        obj->rot.vz = lerp12(0, sub->tilt, sub->progress);
        a = sub->homeY;
        obj->pos.vy = lerp12(a, a + 0x80, sub->progress);
        obj->box.x = lerp12(sub->homeX, sub->tippedX, sub->progress);
        obj->box.z = lerp12(sub->homeZ, sub->tippedZ, sub->progress);
        obj->box.w = lerp12(0x80, 200, sub->progress);
        obj->box.h = lerp12(400, 0x100, sub->progress);
        if (sub->bounces == 0) {
            obj->box.damage = 0;
            sub->state++;
        }
        break;
    case 2:
        if (obj->box.damage >= 3) {
            func_8004ACD4((SVECTOR *)obj);
            params[0] = (s16)randRange(2) + 16;
            params[1] = func_80050974((SVECTOR *)obj, 0x3FFF);
            params[2] = func_800508F0((SVECTOR *)obj) * 4;
            params[3] = -1;
            params[4] = 0;
            params[5] = 0;
            func_8004FB78(params);
            D_800A2A1A += 10;
            func_80056ADC((SVECTOR *)obj, 0x1200);
            if (sub->wrecked == 0) {
                func_8004DA48(obj, &obj->rot.vx, sub->model, 0, 0x40, 0, 0x1000, 0x20, 0);
                obj->scale.vz = 0x4000;
                obj->scale.vy = 0x4000;
                obj->scale.vx = 0x4000;
                obj->model = D_801D7184.model;
                obj->part.table.wrecked = 1;
            } else {
                func_8004DE24((ModelInst *)obj, 100);
                obj->active = 0;
            }
        }
        obj->box.damage = 0;
        break;
    }
    func_80042538(&obj->box);
}

void func_80059BC4(LevelObject *obj, s16 idx, s32 angle) {
    s16 scale[5] = { 0x1800, 0x1000, 0x1000, 0x1000, 0x1800 };
    SVECTOR ofs[5] = {
        { 0x280, 0x80, 0x80, 0 },
        { 0x100, 0x80, 0x300, 0 },
        { 0x100, 0x7E, 0x100, 0 },
        { 0x90, 0x340, 0x90, 0 },
        { 0xA0, 0x200, 0xA0, 0 },
    };

    obj->rot.vz = 0;
    obj->rot.vx = 0;
    obj->rot.vy = angle << 9;
    obj->box.x = obj->pos.vx;
    obj->box.y = obj->pos.vy;
    obj->box.z = obj->pos.vz;
    obj->box.w = ofs[idx - 0x5D].vx;
    obj->box.h = ofs[idx - 0x5D].vy;
    obj->box.d = ofs[idx - 0x5D].vz;
    obj->box.damage = 0;
    obj->box.rot.vy = obj->rot.vy;
    obj->scale.vx = obj->scale.vy = obj->scale.vz = scale[idx - 0x5D];
    obj->model = D_801D70B8[idx];
}

void func_80059D64(void *arg0, void *arg1, GridCell *self) {
    LevelObject *obj = &D_800A3564[self->object];

    func_80032344((ModelInst *)obj, 1);
    func_80042538(&obj->box);
}

