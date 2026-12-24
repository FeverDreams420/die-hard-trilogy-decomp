#include "common.h"
#include "psyq/libetc.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "psyq/stdio.h"
#include "task.h"
#include "dh1/object.h"
#include "dh1/state.h"
#include "dh1/vec.h"
#include "dh1/world.h"
#include "dh1/actor/boss.h"
#include "dh1/actor/character.h"
#include "dh1/actor/enemy.h"
#include "dh1/actor/hostage.h"
#include "dh1/actor/spawn.h"
#include "dh1/engine/sound.h"
#include "dh1/engine/task.h"
#include "dh1/gfx/camera.h"
#include "dh1/gfx/draw.h"
#include "dh1/gfx/model.h"
#include "dh1/level/bomb.h"
#include "dh1/level/collision.h"
#include "dh1/level/level_load.h"
#include "dh1/level/path.h"
#include "dh1/main.h"
#include "dh1/object/level_object.h"
#include "dh1/object/scenery.h"
#include "dh1/ui/high_score.h"
#include "dh1/ui/hud.h"
#include "dh1/ui/name_entry.h"
#include "dh1/ui/radar.h"
#include "dh1/ui/title.h"

void func_8003DB38(void);
void func_8003E1D0(void);
extern char D_8007AB0C[];
extern char D_8007AB28[];
extern void (*D_800807C4[])();
extern SVECTOR D_800807D4[][8];
extern void (*D_80080994[])();
extern s16 D_800A2FD4;
extern s16 D_800A318C;
extern s16 D_800A31CC;
extern s16 D_800A31FC;
extern s16 D_800A3324;
extern s16 D_800A3504;
extern void *D_801F7D38;
void func_8003BC64(void);
void func_8003C1C4();
s16 func_8003CB90();

INCLUDE_DATA("asm/dh1/nonmatchings/actor/spawn", D_800807C4);

INCLUDE_DATA("asm/dh1/nonmatchings/actor/spawn", D_800807D4);

INCLUDE_DATA("asm/dh1/nonmatchings/actor/spawn", D_800807D8);

INCLUDE_DATA("asm/dh1/nonmatchings/actor/spawn", D_80080994);

struct Unk80045164;
void removeCurrentTask(void);
s16 advanceAnim(Anim *anim);

#ifdef NON_MATCHING
s16 func_8002501C(void *obj, void *model, s16 fade, s32 shadow, Anim *animp);
#endif

extern s16 func_8002501C(void *obj, void *model, s16 fade, s32 arg3, Anim *anim);
extern s16 func_80043D68(s16 from, s16 to, s16 arg2);

typedef struct {
    s16 vals[10][4];
    s16 unk50[10];
    s16 unk64[10];
    s16 unk78[10];
    s16 unk8C[10];
    s16 unkA0[10];
    s16 unkB4[10];
    s16 unkC8[10];
    s16 unkDC[10];
    u8 unkF0[10];
    u8 unkFA[10];
    s16 unk104;
    s16 unk106;
} Unk8003BB9C_Data;

void func_8003BB9C(void) {
    void *task;
    Unk8003BB9C_Data *data;
    s16 i;

    task = createTask(func_8003BC64, 1, 0x108);
    if (task == NULL) {
        while (1) {
            VSync(0);
        }
    }
    D_801F7D38 = task;
    data = *(Unk8003BB9C_Data **)((u8 *)task + 0x1C);
    data->unk104 = 0;
    data->unk106 = 1;
    for (i = 0; i < 10; i++) {
        data->unkFA[i] = 0;
        data->vals[i][0] = 0;
        data->vals[i][1] = 0;
        data->vals[i][2] = 0;
        data->vals[i][3] = 0;
        data->unk64[i] = 0;
        data->unk78[i] = 0;
        data->unk8C[i] = 0;
        data->unkA0[i] = 0;
        data->unkB4[i] = 0;
        data->unkC8[i] = 0;
        data->unkF0[i] = 0;
        data->unkDC[i] = 0;
    }
}

typedef struct {
    SVECTOR pos[10];
    s16 rotY[10];
    s16 unk64[10];
    s16 unk78[10];
    s16 unk8C[10];
    s16 unkA0[10];
    s16 unkB4[10];
    s16 unkC8[10];
    s16 unkDC[10];
    u8 animId[10];
    u8 active[10];
} Unk8003BC64;

typedef struct {
    SVECTOR rot;
    Anim anim;
    s16 unk28[5];
    s16 unk32;
    u8 unk34;
    u8 unk35;
} Unk8003BC64_Part;

void func_8003BC64(void) {
    Unk8003BC64 *obj = (Unk8003BC64 *)gCurTask->vals;
    SVECTOR unused;
    Unk8003BC64_Part part;
    s32 *m;
    s16 i;

    part.anim.id = 0x1B;
    m = D_800A353C[part.anim.id].p;
    part.anim.time = ((u16 *)m)[11];
    part.anim.blendState = 0;
    part.unk32 = 0xDAC;
    part.anim.blendStep = 0x1000;
    part.unk34 = 100;
    part.anim.unk1E = 0;
    part.anim.unk1C = 0;
    for (i = 0; i < 10; i++) {
        if (obj->active[i] == 0) {
            continue;
        }
        part.rot.vx = 0;
        part.rot.vy = obj->rotY[i];
        part.rot.vz = 0;
        part.unk28[0] = obj->unk64[i];
        part.unk28[1] = obj->unk78[i];
        part.unk28[2] = obj->unk8C[i];
        part.unk28[3] = obj->unkA0[i];
        part.unk28[4] = obj->unkB4[i];
        part.unk35 = obj->unkC8[i];
        part.anim.id = obj->animId[i];
        m = D_800A353C[part.anim.id].p;
        part.anim.time = m[0] - m[2];
        if (func_8002501C(&obj->pos[i], &part, 0xFFF, 0, &part.anim) >= 8 && D_800A326C > 8) {
            if (D_801C1F00 != 0) {
                func_80031ED0((SVECTOR *)&obj->pos[i], (SVECTOR *)&part, 0x14);
            } else {
                u32 *ot = gCurOt + D_800A326C;
                if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                    AddPrims(ot, D_800A2FAC + 0x14, D_800A2FAC);
                }
            }
        } else {
            obj->active[i] = 0;
            obj->unkDC[i] = 0;
        }
    }
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 pad6[0xC];
    s16 unk12;
    u8 pad14[0x52];
    u8 unk66;
    u8 pad67[0x1D];
    s16 unk84;
    s16 unk86;
    s16 unk88;
    s16 unk8A;
    s16 unk8C;
    u8 pad8E[3];
    u8 unk91;
} Unk8003BE8C;

void func_8003BE8C(Unk8003BE8C *src) {
    Unk8003BB9C_Data *data;
    s16 slot;
    s16 best;
    s16 i;

    slot = 0;
    data = *(Unk8003BB9C_Data **)((u8 *)D_801F7D38 + 0x1C);
    best = 0x7FFF;
    for (i = 0; i < 10; i++) {
        if (data->unkDC[i] < best) {
            slot = i;
            best = data->unkDC[0];
        }
    }
    data->vals[slot][0] = src->unk0;
    data->vals[slot][1] = src->unk2;
    data->vals[slot][2] = src->unk4;
    data->unk50[slot] = src->unk12;
    data->unk64[slot] = src->unk84;
    data->unk78[slot] = src->unk86;
    data->unk8C[slot] = src->unk88;
    data->unkA0[slot] = src->unk8A;
    data->unkB4[slot] = src->unk8C;
    data->unkC8[slot] = src->unk91;
    data->unkF0[slot] = src->unk66;
    data->unkDC[slot] = data->unk106;
    data->unkFA[slot] = 0xFF;
    data->unk106++;
}

typedef struct {
    u8 pad0[0x18];
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
} Unk8003BFA8_Data;

void func_8003BFA8(void) {
    Unk8003BFA8_Entry *e = (Unk8003BFA8_Entry *)D_800A3474;
    Unk8003BA6C_Task *task;
    Unk8003BFA8_Data *d;
    s16 i;
    s16 last;
    s16 reset = 0;

    task = createTask(func_8003C1C4, 1, 0x20);
    D_801F7D3C[0] = task;
    d = (Unk8003BFA8_Data *)task->data;
    d->unk18 = 0;
    if (D_800A329C != 0) {
        d->unk1A = 1;
    } else {
        d->unk1A = 0;
    }
    d->unk1C = 0;
    for (i = 0; i < 0x80; i++) {
        D_801FBDC8[i] = 0;
    }
    D_800A31CC = 0;
    gEnemiesLeft = 0;
    D_800A2FD4 = 0;
    D_800A3324 = 0;
    D_800A32F4 = 0;
    D_800A318C = 0;
    D_800A2EE8 = 0;
    D_800A34AC = 0;
    D_800A32DC = 0;
    D_800A31FC = 0;
    D_800A3504 = 0;
    D_800A344C = 0;
    D_800A30C4 = 0;
    D_800A3274 = 0;
    last = 99;
    for (i = 0; i < D_800A2F6C; e++, i++) {
        if (e->used == 0) {
            if (e->timer < 30) {
                last = i;
            }
            if (e->timer != 1) {
                e->timer *= 30;
            }
        }
        if (e->state == 4) {
            if (D_800A2EF0 != 0) {
                e->state = 2;
                reset = -1;
            } else {
                e->state = 1;
                reset = 0;
            }
        }
    }
    d->unk1E = last;
    if (reset) {
        D_800A2EF0 = 0;
    }
    for (i = 0; i < 20; i++) {
        D_801C08F8[i] = 0;
    }
}

typedef struct {
    s16 type;
    u16 arg;
    s16 node;
    s16 state;
    s16 once;
    s16 reset;
    u8 padC[4];
    s16 ids[8];
} Unk8003C1C4_Entry;

void func_8003C1C4(void) {
    Unk8003BFA8_Data *d = (Unk8003BFA8_Data *)gCurTask->vals;
    Unk8003C1C4_Entry *e = (Unk8003C1C4_Entry *)D_800A3474;
    s16 none = 0;
    s16 busy;
    s16 fire;
    s16 slot;
    s16 i;
    s16 n;
    s16 k;

    if (d->unk1C != 0) {
        return;
    }
    if (D_801C1EE0 == 0) {
        d->unk1C = -1;
    }
    if (D_800A329C != 0) {
        e++;
    }
    busy = 0;
    for (i = d->unk1A; i < D_800A2F6C; e++, i++) {
        fire = 0;
        slot = -1;
        if (d->unk1E < i) {
            if (!(((Unk8003C1C4_Entry *)D_800A3474)[d->unk1E].type & 0x80)) {
                break;
            }
            d->unk1E = D_800A2F6C + 1;
        }
        if (D_800A61B0[6] != 0 && e->type != 12) {
            continue;
        }
        switch (e->type) {
        case 0:
            if ((u16)d->unk18 >= e->arg) {
                fire = -1;
            }
            break;
        case 4:
            if ((u16)gEnemiesLeft <= e->arg) {
                fire = -1;
            }
            break;
        case 20:
            if ((u16)gEnemiesLeft <= e->arg) {
                fire = -1;
                D_800A61B0[11] = fire;
            }
            break;
        case 5:
            if ((u16)D_800A2FD4 >= e->arg) {
                fire = -1;
            }
            break;
        case 2:
            if ((u16)D_800A32F4 <= e->arg && D_800A2F74 != 0) {
                fire = -1;
            }
            break;
        case 1:
            if (D_800A61B0[0] != 0) {
                fire = -1;
            }
            slot = 0;
            break;
        case 3:
            if (D_800A61B0[1] != 0) {
                fire = -1;
            }
            slot = 1;
            break;
        case 8:
            if (D_800A61B0[4] != 0) {
                fire = -1;
            }
            slot = 4;
            break;
        case 6:
            if (D_800A61B0[3] != 0) {
                fire = -1;
            }
            slot = 3;
            break;
        case 7:
            if (D_800A61D0[e->arg] != 0) {
                for (n = 0; n < 8; n++) {
                    if (e->ids[n] == -1) {
                        break;
                    }
                }
                if (D_800A31CC + n < 21) {
                    fire = -1;
                    slot = e->arg + 16;
                }
            }
            break;
        case 9:
            if (e->arg >= gEnemiesLeft + D_800A32F4) {
                fire = -1;
            }
            break;
        case 22:
            if (e->arg >= gEnemiesLeft + D_800A32F4) {
                fire = -1;
                D_800A61B0[12] = fire;
            }
            break;
        case 10:
            if ((u16)D_800A2EE8 >= e->arg) {
                fire = -1;
            }
            break;
        case 11:
            if ((u16)D_800A61B0[5] == e->arg) {
                fire = -1;
            }
            slot = 5;
            break;
        case 12:
            if (D_800A61B0[6] != 0) {
                if (D_800A344C >= 3 || D_800A3084[e->node].unkE[3] != 0) {
                    busy = -1;
                    break;
                }
                d->unk1C = -1;
                fire = -1;
                func_8005E260(e->node, e->arg);
            }
            slot = 6;
            break;
        case 13:
            if (D_800A61B0[8] != 0 && e->arg >= gEnemiesLeft + D_800A32F4) {
                fire = -1;
            }
            slot = 8;
            break;
        case 18:
            if (D_800A61B0[9] != 0 && e->arg >= gEnemiesLeft + D_800A32F4) {
                fire = -1;
                D_800A61B0[10] = fire;
            }
            slot = 9;
            break;
        case 19:
            if (D_800A61B0[10] != 0) {
                fire = -1;
                slot = 10;
            }
            break;
        case 21:
            if (D_800A61B0[11] != 0) {
                fire = -1;
                slot = 11;
            }
            break;
        case 23:
            if (D_800A61B0[12] != 0) {
                fire = -1;
                slot = 12;
            }
            break;
        case 14:
            if (D_800A61B0[7] != 0) {
                fire = -1;
                n = randRange(D_800A3464);
                k = 0;
                while (D_800A3084[n].unk16 != 3 || D_800A3084[n].unkE[3] != 0) {
                    if (++n >= D_800A3464) {
                        n = 0;
                    }
                    if (++k == D_800A3464) {
                        none = -1;
                        break;
                    }
                }
                e->node = D_800A7F98[n];
            }
            slot = 7;
            break;
        case 15:
            if ((u16)D_800A31FC <= e->arg) {
                fire = -1;
            }
            break;
        case 16:
            if ((u16)D_800A3504 >= e->arg) {
                fire = -1;
            }
            break;
        case 17:
            if (D_800A329C != 0) {
                fire = -1;
            }
            break;
        case 24:
            if (D_800A328C == 0 && e->arg >= gEnemiesLeft + D_800A32F4) {
                fire = -1;
                D_800A61B0[13] = fire;
                slot = 13;
            }
            break;
        case 25:
            if (D_800A61B0[13] != 0) {
                fire = -1;
                slot = 13;
            }
            break;
        case 26:
            if (D_800A318C + D_800A2EE8 >= e->arg) {
                fire = -1;
            }
            break;
        case 27:
            if ((u16)D_800A32F4 <= e->arg && D_800A2F74 != 0) {
                fire = -1;
                D_800A61B0[14] = fire;
            }
            break;
        case 28:
            if (D_800A61B0[14] != 0) {
                fire = -1;
                slot = 14;
            }
            break;
        default:
            if (!(e->type & 0x80)) {
                if (e->type & 0x40) {
                    for (n = 0; n < 8; n++) {
                        if (e->ids[n] == -1) {
                            break;
                        }
                    }
                    if (D_800A31CC + n < 21) {
                        fire = -1;
                    }
                }
            }
            break;
        }
        if (fire != -1) {
            continue;
        }
        if (func_8003CB90(e) != 0) {
            if (e->once != 0) {
                e->type |= 0x80;
            }
            if (slot != -1 && e->reset != 0) {
                D_800A61B0[slot] = 0;
            }
        } else if (e->once != 0) {
            if ((e->type == 0x13 || e->type == 0x15 || e->type == 0x17) && e->reset != 0) {
                D_800A61B0[slot] = 0;
            }
            e->type |= 0x40;
        }
    }
    d->unk18++;
    if ((u16)d->unk18 >= 0x4000) {
        d->unk18 = 0x3FFF;
    }
    for (i = 0; i < 16; i++) {
        D_800A61B0[i] = 0;
    }
    D_800A61B0[5] = -1;
    if (none != 0) {
        D_800A61B0[7] = -1;
    }
    if (busy != 0) {
        D_800A61B0[6] = -1;
    }
    if (gEnemiesLeft == 1) {
        D_800A3274++;
    } else {
        D_800A3274 = 0;
    }
}

typedef struct {
    u8 pad0[4];
    s16 node;
    s16 type;
    u8 pad8[4];
    s16 dir;
    s16 formation;
    s16 ids[8];
} Unk8003CB90;

s16 func_8003CB90(Unk8003CB90 *g) {
    SVECTOR rot;
    s32 params[6];
    SVECTOR pos;
    Unk8003D280 *d;
    PathNode *node;
    struct Task *task;
    s32 tmp;
    s16 id;
    s16 i;

    if (g->type == 1 || g->type == 2) {
        if (D_800A344C >= 3) {
            return 0;
        }
        if (D_800A3084[g->node].unkE[3] != 0) {
        fail:
            return 0;
        }
    }
    if ((task = (struct Task *)createTask(D_800807C4[g->type], 1, 0x224)) == NULL) {
        goto fail;
    }
    d = (Unk8003D280 *)task->vals;
    d->node = g->node;
    node = &D_800A3084[d->node];
    d->center.vx = node->x;
    d->center.vy = 0x800;
    d->center.vz = node->z;
    d->center.vy = func_80023E80(d, &tmp, &tmp);
    d->unk21C = 0;
    if (g->type == 1 || g->type == 2) {
        params[0] = 0x16;
        params[1] = func_80050974((SVECTOR *)d, 0x3FFF);
        params[2] = func_800508F0((SVECTOR *)d) * 4;
        params[3] = 0x800;
        params[4] = 0;
        params[5] = 0;
        d->unk220 = func_8004FB78(params);
    }
    for (i = 0; i < 8; i++) {
        id = g->ids[i];
        if (D_800A2F14 != 0 && D_800A2F1C[id * 0x1C] == 4) {
            if (D_800A2F74 != 0) {
                D_800A2F74--;
            } else {
                id = -1;
            }
        }
        if (id == -1) {
            break;
        }
        d->ids[i] = id;
        d->pos[i].vx = d->center.vx + D_800807D4[g->formation][i].vx;
        d->pos[i].vy = d->center.vy;
        d->pos[i].vz = d->center.vz + D_800807D4[g->formation][i].vz;
        d->rot[i].vx = 0;
        d->rot[i].vy = g->dir;
        d->rot[i].vz = 0;
        switch (D_800A2F1C[id * 0x1C]) {
        case 18:
            D_800A31FC++;
        case 2:
        case 3:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
            gEnemiesLeft++;
            D_800A31CC++;
            break;
        case 1:
            gEnemiesLeft++;
            D_800A32F4++;
            D_800A2F2C++;
            D_800A34AC++;
            D_800A31CC += 2;
            break;
        case 6:
        case 12:
        case 15:
        case 16:
        case 17:
            gEnemiesLeft += 6;
            D_800A31CC += 6;
            break;
        case 0:
            D_800A31CC++;
            break;
        case 4:
            D_800A32F4++;
            D_800A2F2C++;
            D_800A34AC++;
            D_800A31CC++;
            break;
        case 5:
        case 13:
        case 14:
            break;
        }
    }
    d->count = i;
    if (g->type == 1 || g->type == 2) {
        D_800A3084[g->node].unkE[3] = -1;
        d->node = g->node;
        d->unkA0 = 0;
        d->unkA4 = D_800A3084[g->node].unkE[1];
        d->body[0].pos.vx = D_800A3084[g->node].x;
        d->unk9E = D_800A3084[g->node].unkE[2];
        d->body[0].pos.vy = d->unk9E;
        d->unk9E = D_800A3084[g->node].unkE[2];
        d->body[0].pos.vz = D_800A3084[g->node].z;
        d->body[0].rot.vx = 0;
        d->body[0].rot.vy = D_800A3084[g->node].unkE[0];
        d->body[0].rot.vz = 0;
        d->body[0].scale[0] = 0x1000;
        d->body[0].scale[1] = 0x1000;
        d->body[0].scale[2] = 0x1000;
        D_800A344C++;
        d->body[0].unk20 = D_801D70F0[18 + d->unkA4];
        d->unkA8 = (Unk8003D280_Door *)&D_800A3564[D_800A3084[g->node].unk1E].unk2C;
        d->unk214 = 0;
        d->unk216 = 0;
        if (g->type == 1) {
            d->unk218 = 0x20;
            d->unkA2 = -0x1000;
            d->unk21A = d->unkA2;
        } else {
            d->unk218 = -0x20;
            d->unkA2 = 0x1000;
            d->unk21A = d->unkA2;
        }
        d->body[0].pos.vy = d->unk9E + d->unkA2;
        for (i = 0; i < d->count; i++) {
            id = D_800A2F1C[d->ids[i] * 0x1C];
            if (id == 13 || id == 14) {
                d->body[1].pos.vx = D_800A3084[g->node].x;
                d->body[1].pos.vy = d->body[0].pos.vy;
                d->body[1].pos.vz = D_800A3084[g->node].z;
                d->body[1].rot.vx = 0;
                d->body[1].rot.vy = D_800A3084[g->node].unkE[0];
                d->body[1].rot.vz = 0;
                d->body[1].scale[0] = 0x1000;
                d->body[1].scale[1] = 0x1000;
                d->body[1].scale[2] = 0x1000;
                d->body[1].unk20 = D_801D70F0[38];
            }
            if (id == 14) {
                d->unk21C = -1;
                d->body[1].unk20 = D_801D70F0[77];
            }
        }
    }
    return -1;
}

INCLUDE_RODATA("asm/dh1/nonmatchings/actor/spawn", D_8007AB0C);

INCLUDE_RODATA("asm/dh1/nonmatchings/actor/spawn", D_8007AB28);

typedef struct {
    s16 x, y, z;
    u8 pad6[2];
    s16 unk8, unkA, unkC;
    u8 padE[2];
    s16 unk10, yaw, unk14;
    u8 pad16[2];
    s16 unk18, unk1A, unk1C;
    u8 pad1E[0xA];
    s16 type;
    u8 pad2A[2];
    s16 unk2C;
    u8 pad2E[2];
    s16 unk30;
    u8 pad32[0x1A];
    s16 unk4C, unk4E, unk50;
    u8 pad52[0x10];
    s16 unk62;
    u8 anim[2];
    s16 unk66;
    u8 pad68[2];
    s16 unk6A;
    u8 pad6C[4];
    s32 unk70;
    u8 pad74[6];
    s16 unk7A;
    u8 pad7C[8];
    s16 unk84, unk86, unk88, unk8A, unk8C;
    u8 pad8E[3];
    u8 unk91;
    s16 unk92;
    s16 unk94, unk96, unk98;
    u8 pad9A[2];
    s16 unk9C, unk9E, unkA0;
    u8 padA2[2];
    s16 unkA4, unkA6, unkA8;
    u8 padAA[2];
    s32 unkAC, unkB0, unkB4;
    u8 padB8[6];
    s16 damage;
    s16 unkC0;
    u8 padC2[6];
    s16 unkC8;
    u8 padCA;
    u8 unkCB;
    u8 padCC[6];
    s16 unkD2, unkD4, unkD6;
    u8 padD8[6];
    s16 unkDE, unkE0;
    u8 padE2[8];
    s16 unkEA;
    s16 unkEC;
    u8 padEE[2];
    s16 fireDelay, health, unkF4, ammo;
    s16 grenades[3];
    s16 unkFE, unk100, unk102, unk104, unk106, unk108, unk10A, unk10C, unk10E, unk110, unk112;
    s16 vals[8];
    u8 pad124[0x34];
    s16 unk158, unk15A, unk15C, unk15E, unk160;
    u8 pad162[2];
} Unk8003D280_Obj;

typedef struct {
    u8 type;
    u8 unk1, unk2, unk3, unk4, unk5, unk6;
    u8 pad7[2];
    u8 unk9, unkA, unkB;
    s16 vals[8];
} Unk8003D280_Spawn;

typedef struct {
    u8 v[5];
} Unk8003D280_Tbl;
extern Unk8003D280_Tbl D_800A2AB0;

void func_8003D280(void) {
    Unk8003D280 *d = (Unk8003D280 *)gCurTask->vals;
    SVECTOR sv;
    Unk8003D280_Tbl tbl = D_800A2AB0;
    Unk8003D280_Spawn *spawn;
    Unk8003D280_Obj *obj;
    struct Task *task;
    struct Task *self;
    Unk800A30B4 *e;
    u32 *p;
    s16 i;
    s16 j;
    s16 *vals;

    for (i = 0; i < d->count; i++) {
        spawn = (Unk8003D280_Spawn *)(D_800A2F1C + d->ids[i] * 0x1C);
        if (spawn->type == 0x13) {
            func_80067670(spawn);
            continue;
        }
        if (D_800A3084[d->node].unk16 == 3) {
            task = (struct Task *)createTask(func_8003E1D0, 1, 0x164);
            if (task == NULL) {
                printf(D_8007AB0C);
                return;
            }
            task->saved = D_80080994[spawn->type];
        } else {
            task = (struct Task *)createTask(D_80080994[spawn->type], 1, 0x164);
            if (task == NULL) {
                printf(D_8007AB28);
                return;
            }
        }
        obj = (Unk8003D280_Obj *)task->vals;
        p = (u32 *)obj;
        j = 0;
        do {
            *p++ = 0;
            j++;
        } while ((u16)j < 0x59);
        obj->type = spawn->type;
        obj->x = d->pos[i].vx;
        obj->y = d->pos[i].vy;
        obj->z = d->pos[i].vz;
        obj->unk62 = func_8003D890((Unk80045164 *)obj);
        if (obj->unk62 == -1) {
            self = gCurTask;
            gCurTask = task;
            removeCurrentTask();
            gCurTask = self;
            return;
        }
        obj->damage = 0;
        obj->unk10 = 0;
        obj->yaw = d->rot[i].vy;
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
        vals = obj->vals;
        obj->unk112 = obj->yaw;
        obj->unk8 = obj->x;
        obj->unk70 = (s16)randRange(0x1000);
        obj->unk6A = 0xA4;
        obj->unk66 = 0;
        obj->unk7A = 0;
        obj->unkD4 = 0;
        obj->unkEA = randRange(50) + 20;
        obj->unk160 = randRange(70) + 20;
        obj->unk10E = 10;
        obj->unk9C = 0;
        obj->unk9E = 0;
        obj->unkA0 = 0;
        obj->unkA4 = 0;
        obj->unkA6 = 0;
        obj->unkA8 = 0;
        obj->unkAC = 200;
        obj->unkB0 = 0x380;
        obj->unkB4 = 200;
        obj->unkC0 = 0;
        obj->damage = 0;
        obj->unkC8 = 0;
        obj->unkDE = 0;
        obj->unkE0 = 0;
        obj->unk104 = 0;
        obj->unk106 = 0;
        obj->unk108 = 1;
        obj->unk94 = obj->x;
        obj->unk96 = obj->y;
        obj->unk98 = obj->z;
        obj->unkCB = obj->unk62;
        obj->unk100 = spawn->unk2 * 5;
        obj->unkFE = 0;
        for (j = 0; j < 3; j++) {
            obj->grenades[i] = 0;
        }
        obj->unkF4 = spawn->unk3 - 1;
        if (obj->unkF4 < 0) {
            obj->unkF4 = 0;
        }
        if (spawn->unkA != 0) {
            obj->grenades[spawn->unkA - 1] = spawn->unkB;
        }
        obj->unk102 = spawn->unk4;
        obj->unkD2 = spawn->unk5;
        obj->health = spawn->unk6 + 1;
        obj->unk10A = 0x352;
        obj->unk10C = 0x1400;
        obj->unk110 = tbl.v[spawn->unk9];
        obj->unkD6 = d->node;
        obj->fireDelay = 0;
        obj->unkEC = 3;
        obj->unk158 = 0;
        obj->unk15C = 0;
        obj->unk15E = 0;
        func_80024D00((Obj80024D00 *)obj->anim);
        setAnim((Anim *)obj->anim, 8, 0, 0xA4, 4);
        setAnim((Anim *)obj->anim, D_8007C560[obj->unkF4], 0, 0xA4, 4);
        if (spawn->unk1 >= 4 && spawn->unk1 < 9) {
            obj->unk15A = 1;
        } else {
            obj->unk15A = 0;
        }
        e = &D_800A30B4[spawn->unk1];
        obj->unk84 = e->unk0;
        obj->unk86 = e->unk2;
        obj->unk88 = e->unk4;
        obj->unk8A = e->unk6;
        obj->unk8C = e->unk8;
        obj->unk91 = e->unkA;
        obj->unk92 = 0;
        switch (obj->type) {
        case 0:
            D_801F7D50.unk0 = task;
            obj->health = D_801D2068.unk2E.unkC;
            obj->unkF4 = D_801D2068.unk2E.unk8;
            obj->ammo = D_801D2068.unk2E.unkA;
            obj->unk100 = D_801D2068.unk2E.unk0;
            obj->grenades[0] = D_801D2068.unk2E.unk10;
            obj->grenades[1] = D_801D2068.unk2E.unk12;
            obj->grenades[2] = D_801D2068.unk2E.unk14;
            break;
        case 6:
        case 12:
        case 15:
        case 16:
        case 17:
            D_801F7D58 = task;
            /* fallthrough */
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 7:
        case 8:
        case 9:
        case 11:
        case 18:
            for (j = 0; j < 8; j++) {
                vals[j] = spawn->vals[j];
            }
            break;
        }
    }
}

INCLUDE_RODATA("asm/dh1/nonmatchings/actor/spawn", D_8007AB8C);

INCLUDE_SDATA("asm/dh1/nonmatchings/actor/spawn", D_800A2AB0);

s16 func_8003D890(Unk80045164 *obj) {
    s16 i;

    for (i = 0; i < 0x80; i++) {
        if (D_801FBDC8[i] == 0) {
            D_801FBDC8[i] = obj;
            return i;
        }
    }
    return -1;
}

void func_8003D8EC(Unk80045164 *obj, s16 arg1) {
    s32 params[6];

    if (obj->unk62 != -1) {
        D_801FBDC8[obj->unk62] = NULL;
    }
    switch (obj->unk28) {
    case 13:
        break;
    case 4:
        D_800A31CC--;
        D_800A32F4--;
        if (arg1) {
            D_800A318C++;
        } else {
            D_800A2EE8++;
        }
        if (D_800A32F4 == 0 && D_800A2F14 != 0 && D_800A2F74 == 0) {
            if (arg1) {
                params[0] = 0x33;
                params[1] = 0x3FFF;
                params[2] = 0;
                params[3] = 0x400;
                params[4] = 0;
                params[5] = 1;
                params[3] = D_801C1EF6 + 0x400;
                func_8004FB78(params);
            }
            D_800A61B0[6] = -1;
        }
        break;
    case 18:
        D_800A31FC--;
        D_800A3504++;
    default:
        D_800A31CC--;
        gEnemiesLeft--;
        D_800A2FD4++;
        if (gEnemiesLeft == 0 && D_800A2F14 == 0) {
            params[0] = 0x33;
            params[1] = 0x3FFF;
            params[2] = 0;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 1;
            params[3] = D_801C1EF6 + 0x400;
            func_8004FB78(params);
            D_800A61B0[6] = -1;
        }
        break;
    }
}

void func_8003DAE8(void) {
    func_8003D280();
    removeCurrentTask();
}

void func_8003DB10(void) {
    func_8003D280();
    removeCurrentTask();
}

typedef struct {
    s16 x, y, z;
    u8 pad6[2];
    s16 unk8, unkA, unkC;
    u8 padE[2];
    SVECTOR rot;
    u8 pad18[0xA];
    s16 unk22;
    u8 pad24[4];
    s16 type;
    u8 pad2A[0x22];
    s16 unk4C, unk4E, unk50;
    u8 pad52[0x12];
    u8 anim[6];
    s16 unk6A;
    u8 pad6C[0x28];
    s16 unk94, unk96, unk98;
    u8 pad9A[4];
    s16 unk9E;
    u8 padA0[4];
    s16 unkA4, unkA6, unkA8;
    u8 padAA[0x12];
    s16 unkBC, unkBE, unkC0, unkC2;
    u8 padC4[4];
    s16 unkC8;
    u8 padCA[8];
    s16 unkD2, unkD4, unkD6, unkD8, unkDA, unkDC;
    u8 padDE[0x36];
    s16 unk114, unk116, unk118;
} Unk8003DB38;

typedef struct {
    Anim anim;
    s16 unk20[5];
    s16 unk2A;
    s8 unk2C;
    u8 unk2D;
    s16 unk2E;
} Unk8003DB38_Part;

typedef struct {
    s16 v[20];
} Unk8003DB38_Tbl;
extern Unk8003DB38_Tbl D_8007AB8C;

void func_8003DB38(void) {
    s32 c;
    s32 sn;
    Unk8003DB38 *obj = (Unk8003DB38 *)gCurTask->vals;
    SVECTOR *sub = (SVECTOR *)&obj->unk114;
    SVECTOR *pt = sub;
    Unk8003DB38_Part part;
    Vec3s pos;
    Unk8003DB38_Tbl tbl = D_8007AB8C;
    Unk800A30B4 *e;
    u32 *ot;
    s32 tmp;
    s32 dist;
    s16 a;
    s16 r;
    s16 j;

    dist = func_80043B6C(&pos, obj);
    a = angleXZ(&pos, (Vec3s *)obj) & 0xFFF;
    obj->unk22 = a;
    obj->rot.vy = stepAngleTowards(obj->rot.vy, a, 0x80) & 0xFFF;
    if (obj->rot.vy == obj->unk22) {
        obj->unk4C = func_800395C0(obj->x, pos.x);
        obj->unk50 = func_800395C0(obj->z, pos.z);
        obj->unk4E = 0;
        obj->x += obj->unk4C;
        obj->z += obj->unk50;
        obj->unk6A = distance3D((SVECTOR *)&obj->unk8, (SVECTOR *)obj) * 4;
        obj->unk8 = obj->x;
        obj->unkA = obj->y;
        obj->unkC = obj->z;
        advanceAnim((Anim *)obj->anim);
        obj->unkD4 += obj->unkDA;
    }
    func_80031200((Unk80031200 *)obj);
    obj->unkC8 = 0;
    obj->unkBC = 0;
    func_80041C48((Unk800436E4_Probe *)&obj->unk94);
    if (obj->unkC0 != 0) {
        obj->x += obj->unkA4;
        obj->y += obj->unkA6;
        obj->z += obj->unkA8;
        obj->unk50 >>= 1;
    }
    obj->unkA4 = 0;
    obj->unkA6 = 0;
    obj->unkA8 = 0;
    obj->unkC0 = 0;
    obj->unkC2 = 0;
    obj->unk94 = obj->x;
    obj->unk96 = obj->y;
    obj->unk98 = obj->z;
    obj->unk9E = -obj->rot.vy;
    obj->y = func_80023E80(obj, &tmp, &tmp);
    if (obj->type == 13) {
        pt->vx = obj->x;
        pt->vy = obj->y;
        pt->vz = obj->z;
        func_80032344((Unk80032344 *)pt, 1);
    } else {
        func_80031320((Unk80045164 *)obj);
    }
    switch (obj->type) {
    case 6:
    case 12:
    case 15:
    case 16:
    case 17:
        func_80024A2C((Obj80024D00 *)obj->anim, (Obj80024D00 *)&part);
        e = &D_800A30B4[tbl.v[obj->type]];
        part.unk20[0] = e->unk0;
        part.unk20[1] = e->unk2;
        part.unk20[2] = e->unk4;
        part.unk20[3] = e->unk6;
        part.unk20[4] = e->unk8;
        part.unk2D = e->unkA;
        for (j = 0; j < 5; j++) {
            s32 sx = (D_800854C0[(j << 9) & 0xFFF] * 3) >> 5;
            s32 sz = (D_800854C0[((j << 9) + 0x400) & 0xFFF] * 3) >> 5;
            pos.x = sx + obj->x;
            pos.y = obj->y;
            pos.z = sz + obj->z;
            if (func_8002501C(&pos, &obj->rot, 0xFFF, 0, &part.anim) == 9 && D_800A326C >= 9) {
                ot = &gCurOt[D_800A326C];
                if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                    AddPrims(ot, D_800A2FAC + 0x14, D_800A2FAC);
                }
            }
        }
        break;
    case 1:
        func_80024A2C((Obj80024D00 *)obj->anim, (Obj80024D00 *)&part);
        e = &D_800A30B4[sub->vy];
        part.unk20[0] = e->unk0;
        part.unk20[1] = e->unk2;
        part.unk20[2] = e->unk4;
        part.unk20[3] = e->unk6;
        part.unk20[4] = e->unk8;
        part.unk2D = e->unkA;
        r = obj->rot.vy;
        sn = D_800854C0[r];
        c = D_800854C0[(r + 0x400) & 0xFFF];
        D_800A34B4.vx = (-(sn << 9) >> 12) + obj->x;
        D_800A34B4.vy = obj->y;
        D_800A34B4.vz = ((c << 9) >> 12) + obj->z;
        if (func_8002501C(&D_800A34B4, &obj->rot, 0xFFF, 0, &part.anim) == 9) {
            ot = &gCurOt[D_800A326C];
            if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                AddPrims(ot, D_800A2FAC + 0x14, D_800A2FAC);
            }
        }
        break;
    }
    if (obj->unkD4 >= 0x1000) {
        if (dist > 0x140) {
            obj->unkD4 -= obj->unkDA;
            return;
        }
        obj->unkD4 = 0;
        obj->unkD6 = obj->unkD8;
        obj->unkD8 = func_80043770(obj->unkD8, obj->unkDC);
        obj->unkDA = func_80043D68(obj->unkD6, obj->unkD8, obj->unkD2);
        obj->unkA4 = 0;
        obj->unkA6 = 0;
        obj->unkA8 = 0;
        obj->unkC0 = 0;
        obj->unkBE = 0;
        obj->unkC8 = 0;
        obj->unk4C = 0;
        obj->unk4E = 0;
        obj->unk50 = 0;
        gCurTask->func = gCurTask->saved;
    }
}

extern void func_8003E384(Unk80045164 *obj);

typedef struct {
    s16 x, y, z;
    s16 pad6;
    s16 rx, ry, rz;
    s16 padE;
    s32 sx, sy, sz;
    s32 pad1C;
    s32 unk20;
} Unk8003E1D0_Model;

typedef struct {
    s16 x, y, z;
    s16 pad6;
    s16 unk8, unkA, unkC;
    s16 padE[2];
    s16 unk12;
    u8 pad14[0x14];
    s16 unk28;
    u8 pad2A[0x22];
    s16 unk4C, unk4E, unk50;
    u8 pad52[0x5A];
    s32 unkAC;
    s32 padB0;
    s32 unkB4;
    u8 padB8[0x1C];
    s16 unkD4, unkD6, unkD8, unkDA, unkDC;
    u8 padDE[4];
    s16 unkE2, unkE4;
    u8 padE6[0x2E];
    Unk8003E1D0_Model model;
} Unk8003E1D0;

void func_8003E1D0(void) {
    Unk8003E1D0 *obj = (Unk8003E1D0 *)gCurTask->vals;
    Unk8003E1D0_Model *m = &obj->model;
    s32 d, e;

    obj->unkD8 = obj->unkDC = func_80043CC4(obj->unkD6);
    getPathNodePos(obj->unkD6, &D_800A34B4);
    getPathNodePos(obj->unkD8, &D_800A3544);
    d = distanceXZ((Vec3s *)&D_800A34B4, (Vec3s *)&D_800A3544);
    e = distanceXZ((Vec3s *)obj, (Vec3s *)&D_800A3544);
    obj->unkD4 = (d < e ? 0x200000 : 0x400000) / d;
    obj->unkDA = func_80043D68(obj->unkD6, obj->unkD8, 0x40);
    obj->unk4C = 0;
    obj->unk4E = 0;
    obj->unk50 = 0;
    obj->unk8 = obj->x;
    obj->unkA = obj->y;
    obj->unkC = obj->z;
    obj->unkE2 = randRange(20) + 20;
    obj->unkE4 = 0;
    obj->unkAC = 100;
    obj->unkB4 = 100;
    if (obj->unk28 == 13) {
        m->x = obj->x;
        m->y = obj->y;
        m->z = obj->z;
        m->rx = 0;
        m->ry = obj->unk12;
        m->rz = 0;
        m->sx = 0x1000;
        m->sy = 0x1000;
        m->sz = 0x1000;
        m->unk20 = D_801D70F0[38];
        obj->unkD4 = 0;
    }
    gCurTask->func = func_8003DB38;
}

void func_8003E384(Unk80045164 *obj) {
    obj->unk94.f18 = stepTowards(obj->unk94.f18, 200, 2);
    obj->unk94.f20 = stepTowards(obj->unk94.f20, 200, 2);
}
