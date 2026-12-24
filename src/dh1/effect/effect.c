#include "common.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "task.h"
#include "dh1/object.h"
#include "dh1/prim.h"
#include "dh1/psyq.h"
#include "dh1/state.h"
#include "dh1/vec.h"
#include "dh1/actor/character.h"
#include "dh1/actor/enemy.h"
#include "dh1/effect/effect.h"
#include "dh1/engine/sound.h"
#include "dh1/engine/task.h"
#include "dh1/gfx/draw.h"
#include "dh1/gfx/gte.h"
#include "dh1/gfx/model.h"
#include "dh1/level/floor_intro.h"
#include "dh1/level/level_load.h"
#include "dh1/main.h"
#include "dh1/object/scenery.h"
#include "dh1/ui/high_score.h"
#include "dh1/ui/name_entry.h"
#include "dh1/ui/radar.h"
#include "dh1/ui/text.h"
#include "dh1/ui/title.h"

extern u8 D_80080DA0[4][4];
extern u16 D_801C0986;
extern u16 D_801C098A;
extern s32 D_801C0A54;
extern u16 D_801C0A5C;
extern u16 D_801C0A60;
extern s32 D_801C0A74;
extern s32 D_801C0B08;
extern u16 D_801C0B10;
extern u16 D_801C0B14;
extern s32 D_801C0B2C;
extern void *D_801F7D7C;
void func_8004BE44();
s16 func_8004BE4C(void *item);
void func_8004BED8(s16 i);
void func_8004E04C();

INCLUDE_DATA("asm/dh1/nonmatchings/effect/effect", D_80080DA0);
void removeCurrentTask(void);
extern MATRIX *func_80023660(SVECTOR *r, MATRIX *m);
extern void *D_800A3154;
extern int lerp12(s32 a, s32 b, s32 t);
s16 advanceAnim(Anim *anim);
int abs(int);
extern void func_8004ACD4(SVECTOR *pos);
extern void func_8003E384(Unk80045164 *obj);
extern s32 func_8004BF0C(Vec3s *pos);

int func_8004A7C4(int a, int b, int c) {
    int t;

    if (b <= 0) {
        t = (b * c) >> 12;
    } else {
        t = b >> 2;
    }
    return a + t;
}

typedef struct {
    SVECTOR pos[12];
    s16 unk60;
    s16 pad62;
    s32 unk64[12];
    s32 unk94[12];
    s16 unkC4[12];
    s16 unkDC[12];
    s16 unkF4[12];
    s16 unk10C[12];
    s16 unk124[12];
    s16 unk13C[12];
} Unk8004ACD4;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u16 uv0, clut;
    s16 x1, y1;
    u16 uv1, tpage;
    s16 x2, y2;
    u16 uv2, pad1E;
    s16 x3, y3;
    u16 uv3, pad26;
} Unk8004A7E8_FT4;

void func_8004A7E8(void) {
    s32 end = (s32)gFrameBuffers[gFrameIndex].unk2874;
    Unk8004ACD4 *d = (Unk8004ACD4 *)gCurTask->vals;
    SVECTOR unused;
    s16 sxy[2];
    s16 done;
    Unk8004A7E8_FT4 *prim;
    u16 *tex;
    u32 *ot;
    s32 z;
    s32 dx;
    s32 dz;
    s32 sx;
    s32 sz;
    s16 i;

    done = -1;
    PushMatrix();
    i = 0;
    SetRotMatrix(&D_801C0B64);
    end -= 0x320;
    SetTransMatrix(&D_801C0B64);
    prim = gNextPrim;
    for (; i < 12; i++) {
        if (d->unk10C[i] != 0) {
            d->unk10C[i]--;
            done = 0;
            D_800A326C = z = RotTransPers(&d->pos[i], (s32 *)sxy, &D_800A2EFC, &D_800A3394);
            if (z >= 0x20 && sxy[1] >= -100 && sxy[1] <= 300 && sxy[0] >= -160 && sxy[0] <= 480 && z <= 5000) {
                d->pos[i].vy += d->unk13C[i];
                if (d->unkC4[i] > 0) {
                    d->unk94[i] += d->unkC4[i];
                    d->unkC4[i] -= d->unkC4[i] / 20;
                } else {
                    d->unk94[i] -= 0x20;
                }
                d->unkDC[i] += d->unkF4[i];
                if ((s32)prim < end) {
                    sx = D_800854C0[d->unkDC[i] & 0xFFF] * d->unk64[i];
                    sz = D_800854C0[(d->unkDC[i] + 0x400) & 0xFFF] * d->unk64[i];
                    dx = (sx >> 12) * D_800A33B4 / D_800A326C;
                    dz = (sz >> 12) * D_800A33B4 / D_800A326C;
                    prim->y0 = func_8004A7C4(sxy[1], dx, d->unk94[i]);
                    prim->y1 = func_8004A7C4(sxy[1], dz, d->unk94[i]);
                    prim->y2 = func_8004A7C4(sxy[1], -dz, d->unk94[i]);
                    prim->y3 = func_8004A7C4(sxy[1], -dx, d->unk94[i]);
                    prim->x0 = sxy[0] - dz;
                    prim->x1 = sxy[0] + dx;
                    prim->x2 = sxy[0] - dx;
                    prim->x3 = sxy[0] + dz;
                    tex = (u16 *)((u8 *)D_800A3154 + 0xCE4);
                    *(u32 *)&prim->uv0 = *(u32 *)tex;
                    *(u32 *)&prim->uv1 = *(u32 *)(tex + 10);
                    prim->uv2 = tex[4];
                    prim->uv3 = tex[6];
                    SetPolyFT4(prim);
                    SetShadeTex(prim, 1);
                    SetSemiTrans(prim, 1);
                    if (d->unk10C[i] < 0x20) {
                        SetShadeTex(prim, 0);
                        prim->b0 = prim->g0 = prim->r0 = d->unk10C[i] * 4;
                    }
                    ot = gCurOt + (D_800A326C >> 1);
                    if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                        AddPrim(ot, prim++);
                    }
                    D_800A326C -= 4;
                }
            }
        }
    }
    gNextPrim = prim;
    PopMatrix();
    if (done) {
        removeCurrentTask();
    }
}

void func_8004ACD4(SVECTOR *pos) {
    Unk8003BA6C_Task *task;
    Unk8004ACD4 *d;
    s16 i;
    s16 t;
    s16 r;
    s16 ang;

    task = (Unk8003BA6C_Task *)func_80021358(func_8004A7E8, 1, 0x158);
    if (task == NULL) {
        return;
    }
    task->unk28 = 0xFF;
    task->unk29 = 0xFF;
    task->unk2A = 0xFF;
    i = 11;
    d = (Unk8004ACD4 *)task->data;
    do {
        if (i < 4) {
            t = randRange(0x400);
        } else {
            t = randRange(3000) + 0x400;
        }
        ang = i * 0x155;
        r = lerp12(0, 1000, t);
        d->unk94[i] = lerp12(0x1000, 0x1000, t);
        d->unkC4[i] = lerp12(0x800, 0x100, t);
        d->unk64[i] = lerp12(120, 300, t);
        if (t < 0x800) {
            d->unk13C[i] = 0;
        } else {
            d->unk13C[i] = lerp12(0, 0x30, t);
        }
        d->unk10C[i] = lerp12(0x30, 0x30, t);
        d->pos[i].vx = pos->vx + ((D_800854C0[ang & 0xFFF] * r) >> 12);
        d->pos[i].vy = pos->vy;
        d->pos[i].vz = pos->vz + ((D_800854C0[(ang + 0x400) & 0xFFF] * r) >> 12);
        d->unkDC[i] = randRange(800) + 100;
        d->unkF4[i] = randRange(8) + 16;
        if ((s16)randRange(2)) {
            d->unkF4[i] = -d->unkF4[i];
        }
    } while (i--);
    d->unk60 = 0xFF;
}

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u16 uv0, clut;
    s16 x1, y1;
    u16 uv1, tpage;
    s16 x2, y2;
    u16 uv2, pad1E;
    s16 x3, y3;
    u16 uv3, pad26;
} Unk8004AF54_Prim;

void func_8004AF54(void) {
    Unk8004ACD4 *d = (Unk8004ACD4 *)gCurTask->vals;
    SVECTOR unused;
    s16 sxy[2];
    Unk8004AF54_Prim *prim;
    u16 *tex;
    u32 *ot;
    s32 z;
    s32 dx;
    s32 dz;
    s32 sx;
    s32 sz;
    s16 done;
    s16 c;
    s16 i;

    done = -1;
    PushMatrix();
    i = 12;
    SetRotMatrix(&D_801C0B64);
    SetTransMatrix(&D_801C0B64);
    prim = gNextPrim;
    while (i--) {
        D_800A326C = z = RotTransPers(&d->pos[i], (s32 *)sxy, &D_800A2EFC, &D_800A3394);
        if (z >= 0x20 && sxy[1] >= -100 && sxy[1] <= 300 && sxy[0] >= -160 && sxy[0] <= 480 && z <= 5000) {
            d->pos[i].vy += d->unk13C[i];
            if (d->unk10C[i] != 0) {
                d->unk10C[i]--;
                done = 0;
                if (d->unkC4[i] > 0) {
                    d->unk94[i] += d->unkC4[i];
                    d->unkC4[i] -= d->unkC4[i] / 20;
                } else {
                    d->unk94[i] -= 0x20;
                }
                d->unkDC[i] += d->unkF4[i];
                sx = D_800854C0[d->unkDC[i] & 0xFFF] * d->unk64[i];
                sz = D_800854C0[(d->unkDC[i] + 0x400) & 0xFFF] * d->unk64[i];
                dx = (sx >> 12) * D_800A33B4 / D_800A326C;
                dz = (sz >> 12) * D_800A33B4 / D_800A326C;
                prim->y0 = func_8004A7C4(sxy[1], dx, d->unk94[i]);
                prim->y1 = func_8004A7C4(sxy[1], dz, d->unk94[i]);
                prim->y2 = func_8004A7C4(sxy[1], -dz, d->unk94[i]);
                prim->y3 = func_8004A7C4(sxy[1], -dx, d->unk94[i]);
                prim->x0 = sxy[0] - dz;
                prim->x1 = sxy[0] + dx;
                prim->x2 = sxy[0] - dx;
                prim->x3 = sxy[0] + dz;
                tex = (u16 *)((u8 *)D_800A3154 + 0xBDC);
                *(u32 *)&prim->uv0 = *(u32 *)tex;
                *(u32 *)&prim->uv1 = *(u32 *)(tex + 10);
                prim->uv2 = tex[4];
                prim->uv3 = tex[6];
                SetPolyFT4(prim);
                SetSemiTrans(prim, 1);
                if (d->unk10C[i] < 0x20) {
                    c = d->unk10C[i] * 4;
                    prim->r0 = 0;
                } else {
                    prim->r0 = 0;
                    c = 0x80;
                }
                prim->g0 = c;
                prim->b0 = 0;
                D_800A326C >>= 1;
                ot = gCurOt + D_800A326C;
                if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                    AddPrim(ot, prim++);
                }
            }
        }
    }
    gNextPrim = prim;
    PopMatrix();
    if (done) {
        removeCurrentTask();
    }
}

void func_8004B3C8(SVECTOR *pos) {
    Unk8003BA6C_Task *task;
    Unk8004ACD4 *d;
    s16 i;
    s16 t;
    s16 r;
    s16 ang;

    task = createTask(func_8004AF54, 1, 0x158);
    if (task == NULL) {
        return;
    }
    task->unk28 = 0xFF;
    task->unk29 = 0xFF;
    task->unk2A = 0xFF;
    i = 11;
    d = (Unk8004ACD4 *)task->data;
    do {
        if (i < 4) {
            t = randRange(0x400);
        } else {
            t = randRange(3000) + 0x400;
        }
        ang = i * 0x155;
        r = lerp12(0, 0x800, t);
        d->unk94[i] = 0x400;
        d->unkC4[i] = lerp12(0xC0, 0x20, t);
        d->unk64[i] = lerp12(240, 500, t);
        if (t < 0x800) {
            d->unk13C[i] = 0;
        } else {
            d->unk13C[i] = lerp12(10, 12, t);
        }
        d->unk10C[i] = lerp12(0x60, 0x60, t);
        d->pos[i].vx = pos->vx + ((D_800854C0[ang & 0xFFF] * r) >> 12);
        d->pos[i].vy = pos->vy;
        d->pos[i].vz = pos->vz + ((D_800854C0[(ang + 0x400) & 0xFFF] * r) >> 12);
        d->unkDC[i] = randRange(800) + 100;
        d->unkF4[i] = randRange(8) + 16;
        if ((s16)randRange(2)) {
            d->unkF4[i] = -d->unkF4[i];
        }
    } while (i--);
    d->unk60 = 0xFF;
}

typedef struct {
    s16 x, y, z, pad6;
    s16 rot;
    s16 angle;
    s16 unkC;
    s16 padE;
    s16 life;
    s16 speed;
    s32 size;
} Unk8004B63C_Part;

typedef struct {
    s16 x, y, z;
    u8 pad6[4];
    s16 unkA;
    u8 padC[4];
    Unk8004B63C_Part part[32];
    s16 timer;
    s16 count;
    s16 spin;
    s16 unk316;
    s32 sound;
} Unk8004B63C;

void func_8004B63C(void) {
    Unk8004B63C *d = (Unk8004B63C *)gCurTask->vals;
    Unk80059DB8_Prim *prim = gNextPrim;
    Unk8004B63C_Part *p;
    SVECTOR r;
    VECTOR out;
    VECTOR unused;
    SVECTOR unused2;
    s16 sxy[2];
    u8 *tex;
    u32 *ot;
    s32 z;
    s32 cs;
    s32 sn;
    s16 size;
    s16 vol;
    s16 pan;
    s16 cx;
    s16 c;
    s16 i;

    if (d->count < 32 && d->timer != 0) {
        if (d->sound != -1) {
            vol = func_80050974((SVECTOR *)d, 0x2000);
            pan = func_800508F0((SVECTOR *)d);
            if (vol < 0x800) {
                vol = 0x800;
            }
            func_80050158(d->sound, vol, pan);
        }
        if (!(d->timer & 1)) {
            for (i = 0; i < 32; i++) {
                if (d->part[i].life == 0) {
                    break;
                }
            }
            p = &d->part[i];
            p->x = d->x;
            p->y = d->y;
            p->z = d->z;
            p->rot = 0;
            p->angle = d->unkA;
            p->unkC = 0;
            p->speed = randRange(8) + 0x20;
            p->life = 0x40;
            p->size = 0x180;
            d->count++;
        }
    }
    if (d->timer != 0) {
        d->timer--;
    } else if (d->count == 0) {
        stopVoice(d->sound);
        func_8004BED8(d->unk316);
        removeCurrentTask();
    }
    d->unkA += d->spin;
    PushMatrix();
    i = 0;
    do {
        p = &d->part[i];
        r.vx = 0;
        r.vy = p->angle;
        r.vz = 0;
        RotMatrix(&r, &D_801FB868);
        r.vx = 0;
        r.vy = 0;
        r.vz = p->speed;
        ApplyMatrix(&D_801FB868, &r, &out);
        p->x += out.vx;
        p->y += out.vy;
        p->z += out.vz;
        i++;
    } while (i < 32);
    PopMatrix();
    SetRotMatrix(&D_801C0B64);
    SetTransMatrix(&D_801C0B64);
    RotTransPers((SVECTOR *)d, (s32 *)sxy, &D_800A2EFC, &D_800A3394);
    cx = sxy[0];
    for (i = 0; i < 32; i++) {
        p = &d->part[i];
        if (p->life != 0) {
            z = RotTransPers((SVECTOR *)p, (s32 *)sxy, &D_800A2EFC, &D_800A3394) >> 1;
            D_800A326C = z;
            if (z > 8 && z < 0x600) {
                size = p->size / z;
                p->rot -= sxy[0] - cx;
                sxy[1] -= size;
                sn = (size * D_800854C0[p->rot & 0xFFF]) >> 12;
                cs = (size * D_800854C0[(p->rot + 0x400) & 0xFFF]) >> 12;
                prim->x0 = sxy[0] - cs;
                prim->y0 = sn + sxy[1];
                prim->x1 = sn + sxy[0];
                prim->y1 = cs + sxy[1];
                prim->x2 = sxy[0] - sn;
                prim->y2 = sxy[1] - cs;
                prim->x3 = cs + sxy[0];
                prim->y3 = sxy[1] - sn;
                tex = (u8 *)D_800A3154 + 0x294;
                *(u32 *)&prim->uv0 = *(u32 *)(tex + 0);
                prim->uvt1 = *(u32 *)(tex + 0x14);
                prim->uv2 = *(u16 *)(tex + 8);
                prim->uv3 = *(u16 *)(tex + 0xC);
                setlen(prim, 9);
                prim->code = 0x2C;
                c = p->life;
                if (p->life > 16) {
                    c = 0x40;
                } else {
                    c <<= 2;
                }
                prim->r0 = c;
                prim->g0 = c;
                prim->b0 = c;
                prim->code |= 2;
                ot = &gCurOt[D_800A326C];
                if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                    AddPrim(ot, prim);
                }
                prim++;
            }
            if (p->life != 0) {
                p->life--;
            }
            if (p->life == 0) {
                d->count--;
            }
            p->size += 0x300;
        }
    }
    gNextPrim = prim;
}

typedef struct {
    u8 pad0[8];
    s16 x, y, z;
    u8 padE[2];
    s16 unk10;
    u8 pad12[6];
} Unk8004BBF8_Part;

typedef struct {
    SVECTOR pos;
    SVECTOR rot;
    Unk8004BBF8_Part parts[32];
    s16 unk310;
    s16 unk312;
    s16 unk314;
    s16 unk316;
    s32 unk318;
} Unk8004BBF8;

void func_8004BBF8(SVECTOR *pos) {
    Unk8003BA6C_Task *task = createTask(func_8004B63C, 1, sizeof(Unk8004BBF8));
    Unk8004BBF8 *obj;
    struct Task *saved;
    s32 params[6];
    s16 i;

    if (task == NULL) {
        return;
    }
    obj = (Unk8004BBF8 *)task->data;
    obj->unk316 = func_8004BE4C(obj);
    if (obj->unk316 == -1) {
        saved = gCurTask;
        gCurTask = (struct Task *)task;
        removeCurrentTask();
        gCurTask = saved;
        return;
    }
    obj->pos.vx = pos->vx;
    obj->pos.vy = pos->vy;
    obj->pos.vz = pos->vz;
    obj->rot.vx = 0;
    obj->rot.vy = randRange(0x1000);
    obj->rot.vz = 0;
    obj->unk310 = 0x100;
    obj->unk312 = 0;
    if ((s16)randRange(2) != 0) {
        obj->unk314 = 0x78;
    } else {
        obj->unk314 = -0x78;
    }
    for (i = 0; i < 32; i++) {
        obj->parts[i].x = 0;
        obj->parts[i].y = 0;
        obj->parts[i].z = 0;
        obj->parts[i].unk10 = 0;
    }
    params[0] = 0x19;
    params[1] = func_80050974(&obj->pos, 0x3FFF);
    params[2] = func_800508F0(&obj->pos) * 4;
    params[3] = 0x400;
    params[4] = 0;
    params[5] = 0;
    obj->unk318 = func_8004FB78(params);
    params[0] = 0x1A;
    params[1] = func_80050974(&obj->pos, 0x3FFF);
    params[2] = func_800508F0(&obj->pos) * 4;
    params[3] = 0x400;
    params[4] = 0;
    params[5] = 0;
    obj->unk318 = func_8004FB78(params);
}

typedef struct {
    void *slots[16];
    s16 count;
} SlotTable;

typedef struct {
    u8 pad0[0x1C];
    SlotTable *table;
} Unk801F7D80;
extern Unk801F7D80 *D_801F7D80;

void func_8004BDD0(void) {
    Unk801F7D80 *task;
    SlotTable *table;
    s16 i;

    task = (Unk801F7D80 *)createTask(func_8004BE44, 1, 0x44);
    if (task != NULL) {
        D_801F7D80 = task;
        table = *(SlotTable **)((u8 *)task + 0x1C);
        table->count = 0;
        for (i = 0; i < 16; i++) {
            table->slots[i] = NULL;
        }
    }
}

void func_8004BE44(void) {
}

s16 func_8004BE4C(void *item) {
    SlotTable *table = D_801F7D80->table;
    s16 i;

    if (table->count >= 16) {
        return -1;
    }
    for (i = 0; i < 16; i++) {
        if (table->slots[i] == 0) {
            table->slots[i] = item;
            table->count++;
            return i;
        }
    }
    return -1;
}

void func_8004BED8(s16 i) {
    SlotTable *table = D_801F7D80->table;

    table->slots[i] = 0;
    table->count--;
}

s32 func_8004BF0C(Vec3s *pos) {
    SlotTable *table = D_801F7D80->table;
    s16 i;

    if (table->count == 0) {
        return 0;
    }
    for (i = 0; i < 16; i++) {
        if (table->slots[i] != NULL && distanceXZ(table->slots[i], pos) < 0xA00) {
            return -1;
        }
    }
    return 0;
}

void func_8004BFB8(void) {
    Unk80045164 *obj = (Unk80045164 *)gCurTask->vals;
    s32 tmp;

    func_8003E384(obj);
    if (obj->unk28 == 4) {
        func_8002A270(&obj->pos, 0);
    } else {
        func_8002A270(&obj->pos, 4);
    }
    advanceAnim(&obj->anim);
    func_80031200((Unk80031200 *)obj);
    func_8003146C((Unk8003146C *)obj);
    obj->pos.y = func_80023E80(obj, &tmp, &tmp);
    func_80031320(obj);
    func_80049064(obj, 0);
    if ((s16)func_8004BF0C(&obj->pos) == 0) {
        switch (obj->unk28) {
        case 3:
        case 8:
        case 0x12:
            setAnim(&obj->anim, D_8007C550[obj->unkF4], 0, 0x52, 8);
            break;
        default:
            setAnim(&obj->anim, D_8007C560[obj->unkF4], 0, 0x52, 8);
            break;
        }
        gCurTask->func = gCurTask->saved;
    }
}

typedef struct {
    s16 x;
    s16 pad2;
    s16 z;
    u8 pad6[0x42];
    s16 ang[16];
    s16 spin[16];
    s16 phase[16];
    s16 unkA8;
    s16 padAA;
    s16 fade[16];
    u8 padCC[0x40];
    s16 orbit[16];
    u8 pad12C[4];
    s16 unk130;
    s16 unk132;
    s16 pad134;
    s16 unk136;
} Unk8004C38C;

s32 func_8004C104(SVECTOR *pos, Unk8004C38C *d, s16 phase) {
    Unk8004C38C *vals = (Unk8004C38C *)gCurTask->vals;
    s16 dist = distanceXZ((Vec3s *)pos, (Vec3s *)d);
    u16 t;

    if (dist > 200) {
        return -1;
    }
    t = dist * 2;
    if (t > 400) {
        t = 400;
    }
    pos->vy = d->pad2 + ((vals->unk132 * phase) >> 12);
    return 0;
}

void func_8004C19C(s32 level) {
    TILE *tile = gNextPrim;
    DR_MODE *mode;
    u32 *ot;
    s32 t = ((s16)level * 255) >> 12;
    u8 c;

    c = t;
    if (t < 0) {
        return;
    }
    if (t > 255) {
        c = 255;
    }
    tile->x0 = 0;
    tile->y0 = 0;
    tile->w = 0x13F;
    tile->h = D_800A33C4;
    SetTile(tile);
    tile->r0 = c;
    tile->g0 = 0;
    tile->b0 = 0;
    SetSemiTrans(tile, 1);
    ot = gCurOt + 1;
    if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
        AddPrim(ot, tile++);
    }
    mode = (DR_MODE *)tile;
    SetDrawMode(mode, 1, 1, D_801C098A, NULL);
    ot = gCurOt + 1;
    if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
        AddPrim(ot, mode++);
    }
    tile = (TILE *)mode;
    tile->x0 = 0;
    tile->y0 = 0;
    tile->w = 0x13F;
    tile->h = D_800A33C4;
    SetTile(tile);
    tile->r0 = c;
    tile->g0 = c;
    tile->b0 = c;
    SetSemiTrans(tile, 1);
    ot = gCurOt + 1;
    if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
        AddPrim(ot, tile++);
    }
    mode = (DR_MODE *)tile;
    SetDrawMode(mode, 1, 1, D_801C0986, NULL);
    ot = gCurOt + 1;
    if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
        AddPrim(ot, mode++);
    }
    gNextPrim = mode;
}

extern s32 func_8004C104(SVECTOR *pos, Unk8004C38C *d, s16 phase);

void func_8004C38C(void) {
    Unk8004C38C *d = (Unk8004C38C *)gCurTask->vals;
    Unk80059DB8_Prim *prim;
    VECTOR unused;
    SVECTOR pos;
    VECTOR unused2;
    VECTOR unused3;
    SVECTOR unused4;
    s16 sxy[2];
    u32 *ot;
    s32 oz;
    s32 ox;
    s32 cx;
    s32 cz;
    s32 z;
    s32 size;
    s32 sn;
    s32 cs;
    s32 m;
    s16 c;
    s32 t;
    s32 t2;
    s16 a;
    s16 ph;
    s16 row;
    s16 col;
    u16 k;
    s32 n;
    s16 i;

    k = 0;
    row = 5;
    D_800A33B4 = d->unk136;
    func_80070FDC(d->unk136);
    prim = gNextPrim;
    PushMatrix();
    SetRotMatrix(&D_801C0B64);
    SetTransMatrix(&D_801C0B64);
    do {
        col = 6;
        while (col-- != 0) {
            n = (k + 1) & 0xF;
            k = n;
            if (d->phase[n] != -1) {
                a = d->orbit[n];
                t = D_800854C0[a];
                t2 = D_800854C0[(a + 0x400) & 0xFFF];
                ox = (t * 32) >> 12;
                cx = row - 3;
                pos.vx = ox + (cx * 16 + d->x);
                oz = (t2 * 32) >> 12;
                cz = col - 3;
                pos.vz = oz + (cz * 16 + d->z);
                if ((s16)func_8004C104(&pos, d, d->phase[n]) == 0) {
                    pos.vx = ox + (cx * d->unk130 + d->x);
                    pos.vz = oz + (cz * d->unk130 + d->z);
                    z = RotTransPers(&pos, (s32 *)sxy, &D_800A2EFC, &D_800A3394);
                    D_800A326C = z;
                    if (z >= 0x20 && z < 0x13FE && !(D_800A3394 & 0xFFFE0000)) {
                        a = d->ang[n];
                        lerp12(8, 0x20, d->phase[n]);
                        size = lerp12(0x18, 0x38, d->phase[n]) * D_800A33B4 / D_800A326C;
                        sn = (D_800854C0[a & 0xFFF] * size) >> 12;
                        cs = (D_800854C0[(a + 0x400) & 0xFFF] * size) >> 12;
                        prim->y0 = sn + sxy[1];
                        prim->y1 = cs + sxy[1];
                        prim->y2 = sxy[1] - cs;
                        prim->y3 = sxy[1] - sn;
                        prim->x0 = sxy[0] - cs;
                        prim->x1 = sn + sxy[0];
                        prim->x2 = sxy[0] - sn;
                        prim->x3 = cs + sxy[0];
                        SetPolyFT4(prim);
                        SetShadeTex(prim, 0);
                        ph = d->phase[n];
                        m = (D_800854C0[d->fade[n]] * 0xFF) >> 12;
                        if (ph < 0x100) {
                            c = lerp12(0, m, ph * 16);
                        } else {
                            c = lerp12(m, 0, ph);
                        }
                        if (c > 0) {
                            *(s32 *)&prim->uv0 = D_801C0B08;
                            *(s32 *)&prim->uvt1 = D_801C0B2C;
                            *(s16 *)&prim->uv2 = D_801C0B10;
                            *(u16 *)&prim->uv3 = D_801C0B14;
                            SetSemiTrans(prim, 1);
                            prim->r0 = c;
                            prim->g0 = c;
                            prim->b0 = c;
                        } else {
                            *(s32 *)&prim->uv0 = D_801C0A54;
                            *(s32 *)&prim->uvt1 = D_801C0A74;
                            c = abs(c) / 2;
                            *(s16 *)&prim->uv2 = D_801C0A5C;
                            *(u16 *)&prim->uv3 = D_801C0A60;
                            SetSemiTrans(prim, 1);
                            prim->r0 = c;
                            prim->g0 = c;
                            prim->b0 = c;
                        }
                        D_800A326C = 0x400;
                        ot = gCurOt + 0x400;
                        if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                            AddPrim(ot, prim++);
                        }
                    }
                }
            }
        }
    } while (row-- != 0);
    i = 15;
    do {
        d->orbit[i] = (d->orbit[i] + 0x30) & 0xFFF;
        d->ang[i] = (d->ang[i] + d->spin[i]) & 0xFFF;
        if (d->phase[i] != -1) {
            d->phase[i] += 0x82;
        }
        if (d->phase[i] > 0x1000) {
            d->phase[i] = 0;
        }
    } while (i-- != 0);
    gNextPrim = prim;
    PopMatrix();
    d->unk130 = 0xAA;
    d->unk132 = lerp12(-100, 400, d->unkA8);
    if (d->unkA8 < 0xFFF) {
        d->unkA8 += 0x10;
    }
    D_800A33B4 = 0x100;
    if (D_800A2F44 == 2) {
        D_800A34FC++;
        removeCurrentTask();
    }
}

typedef struct {
    s16 pos[3];
    u8 pad6[0x22];
    s16 unk28[16];
    s16 unk48[16];
    s16 unk68[16];
    s16 unk88[16];
    s16 unkA8;
    s16 unkAA;
    s16 unkAC[16];
    s16 unkCC[16];
    s16 unkEC[16];
    s16 unk10C[16];
    s16 unk12C;
    s16 unk12E;
    s16 unk130;
    s16 unk132;
    s16 unk134;
    s16 unk136;
} Unk8004C97C_Data;

void func_8004C97C(s16 *pos) {
    Unk8003BA6C_Task *task;
    Unk8004C97C_Data *d;
    s16 i;

    task = createTask(func_8004C38C, 5, 0x138);
    if (task != NULL) {
        d = (Unk8004C97C_Data *)task->data;
        d->pos[0] = pos[0];
        d->pos[1] = pos[1];
        d->pos[2] = pos[2];
        i = 15;
        do {
            randRange(0x1000);
            d->unk28[i] = randRange(0x1000);
            d->unk12C = 0;
            d->unk12E = 0x20;
        } while (i--);
        i = 15;
        do {
            d->unk48[i] = randRange(0x1000);
            d->unkAC[i] = randRange(0x1000);
            d->unk10C[i] = randRange(0x1000);
            d->unk68[i] = randRange(0x80) - 0x40;
            d->unk88[i] = randRange(0x1000);
        } while (i--);
        d->unkA8 = 0;
        d->unkAA = 0x1E;
        d->unk130 = 0x10;
        d->unk132 = 0x80;
        d->unk134 = 0x1E;
        d->unk136 = 0x200;
    }
}

typedef struct {
    SVECTOR pos[32];
    SVECTOR vel[32];
    SVECTOR origin;
    u8 pad208[8];
    SVECTOR dir;
    u8 unk218[32];
    s16 unk238;
    s16 unk23A;
    s16 unk23C;
    s16 unk23E;
    s16 unk240;
} Unk8004CAB0;

void func_8004CAB0(s16 i) {
    Unk8004CAB0 *d = (Unk8004CAB0 *)gCurTask->vals;

    d->pos[i].vx = randRange(8) - 4;
    d->pos[i].vy = randRange(8) - 4;
    d->pos[i].vz = randRange(8) - 4;
    d->vel[i].vx = -d->dir.vx >> 2;
    d->vel[i].vy = -d->dir.vy >> 2;
    d->vel[i].vz = -d->dir.vz >> 2;
    d->vel[i].vz = randRange(16) + (s16)(d->vel[i].vz - 8);
    d->vel[i].vx = randRange(16) + (s16)(d->vel[i].vx - 8);
    d->vel[i].vy = randRange(16) + (s16)(d->vel[i].vy - 8);
    d->unk218[i] = 0xFF;
}

void func_8004CBB8(s16 i) {
    Unk8004CAB0 *d = (Unk8004CAB0 *)gCurTask->vals;
    s16 j;
    s16 dx, dy, dz;

    j = randRange(0x20);
    if (d->unk218[i] != 0) {
        d->pos[j].vx = d->pos[i].vx;
        d->pos[j].vy = d->pos[i].vy;
        d->pos[j].vz = d->pos[i].vz;
        dx = randRange(0x20) - 0x10;
        dy = randRange(0x20) - 0x10;
        dz = randRange(0x20) - 0x10;
        d->vel[j].vx = dx + d->vel[i].vx;
        d->vel[j].vy = dy + d->vel[i].vy;
        d->vel[j].vz = dz + d->vel[i].vz;
        d->vel[i].vx -= dx;
        d->vel[i].vy -= dy;
        d->vel[i].vz -= dz;
        d->unk218[j] = d->unk218[i];
    }
}

void func_8004CCE8(void) {
    LINE_G2 *prim = gNextPrim;
    Unk8004CAB0 *d = (Unk8004CAB0 *)gCurTask->vals;
    LINE_G2 *p;
    LINE_G2 *t;
    u32 *ot;
    s16 b;
    s16 i;

    PushMatrix();
    d->unk23A = 0;
    D_800A349C.vx = d->origin.vx - gCameraPos.vx;
    D_800A349C.vy = d->origin.vy - gCameraPos.vy;
    D_800A349C.vz = d->origin.vz - gCameraPos.vz;
    ApplyMatrix(&D_801C0B64, &D_800A349C, &D_801C1EC4);
    SetRotMatrix(&D_801C0B64);
    func_80070C9C(&D_801FB868, &D_801C1EC4);
    SetTransMatrix(&D_801FB868);
    D_800A326C = RotTransPers((SVECTOR *)&D_800A2A10, (s32 *)&prim->x1, &D_800A2EFC, &D_800A3394) >> 1;
    if (D_800A326C < 8 || D_800A326C >= 0x9FF || (D_800A3394 & ~0x1FFF) != 0) {
        PopMatrix();
        removeCurrentTask();
        return;
    }
    i = 31;
    p = prim;
    do {
        if (d->unk218[i] != 0) {
            b = d->unk218[i];
            b -= 20;
            if (b < 0) {
                d->unk218[i] = 0;
            } else {
                d->unk218[i] = b;
                RotTransPers(&d->pos[i], (s32 *)&prim->x0, &D_800A2EFC, &D_800A3394);
                if (!(D_800A3394 & ~0x1FFF)) {
                    LoadAverageShort12(&d->pos[i], &d->vel[i], 0x1000, b * 16, &d->pos[i]);
                    d->vel[i].vy -= 2;
                    if (d->pos[i].vy < d->unk23C) {
                        d->vel[i].vy = (s16)randRange(0x20);
                    }
                    RotTransPers(&d->pos[i], (s32 *)&prim->x1, &D_800A2EFC, &D_800A3394);
                    if (!(D_800A3394 & ~0x1FFF)) {
                        SetLineG2(prim);
                        SetSemiTrans(prim, 1);
                        p->r0 = 0;
                        p->g0 = 0;
                        p->b0 = 0;
                        p->r1 = b;
                        p->g1 = b >> 1;
                        p->b1 = b >> 2;
                        if (D_800A326C != 0) {
                            ot = gCurOt + D_800A326C;
                            if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                                t = p;
                                p++;
                                prim++;
                                AddPrim(ot, t);
                            }
                        }
                        d->unk23A = -1;
                    }
                }
            }
        }
    } while (i--);
    p = prim;
    SetDrawMode(p, 1, 1, *(u16 *)((u8 *)D_800A3154 + 0x16), 0);
    ot = gCurOt + D_800A326C;
    if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
        p = (LINE_G2 *)((u8 *)prim + 0xC);
        AddPrim(ot, prim);
    }
    gNextPrim = p;
    func_8004CBB8((s16)randRange(0x20));
    func_8004CBB8((s16)randRange(0x20));
    if (d->unk238 != 0) {
        if (--d->unk238 == 0) {
            d->unk238 = (s16)randRange(40) + 1;
            d->unk240 = (s16)randRange(10) + 1;
        }
    }
    if (d->unk238 < d->unk240 && d->unk23E != 0) {
        func_8004CAB0((s16)randRange(0x20));
        func_8004CAB0((s16)randRange(0x20));
    }
    PopMatrix();
    if (d->unk23A == 0 && d->unk23E == 0) {
        removeCurrentTask();
    }
}

typedef struct {
    char pad0[0x200];
    s16 x;
    s16 y;
    s16 z;
    char pad206[0xA];
    s16 dx;
    s16 dy;
    s16 dz;
    char pad216[0x22];
    s16 unk238;
    s16 unk23A;
    s16 unk23C;
    s16 unk23E;
    s16 unk240;
} Unk8004D15C;

void func_8004D15C(void) {
    Unk8004D15C *d = (Unk8004D15C *)gCurTask->vals;
    s16 i = 31;

    do {
        func_8004CAB0(i);
    } while (i--);
    d->unk238 = 1;
    d->unk23A = 0;
    d->unk23C = -0x400;
    d->unk240 = 1;
    gCurTask->func = func_8004CCE8;
}

void func_8004D1D8(SVECTOR *pos, SVECTOR *dir, s16 arg2) {
    s32 params[8];
    Unk8003BA6C_Task *task;
    Unk8004D15C *d;

    params[0] = (s16)randRange(3);
    params[1] = func_80050974(pos, 0x1000);
    params[2] = func_800508F0(pos) * 4;
    params[3] = 0x400;
    params[4] = 0;
    params[5] = 0;
    func_8004FB78(params);
    if ((s16)randRange(0x100) > 0x80) {
        params[0] = (s16)randRange(2) + 3;
        params[1] = func_80050974(pos, 0x1000);
        params[2] = func_800508F0(pos) * 4;
        params[3] = 0x400 - (s16)randRange(0xC0);
        params[4] = 0;
        params[5] = 0;
        func_8004FB78(params);
    }
    task = createTask(func_8004D15C, 3, 0x242);
    if (task != NULL) {
        d = *(Unk8004D15C **)((u8 *)task + 0x1C);
        d->x = pos->vx;
        d->y = pos->vy;
        d->z = pos->vz;
        d->dx = dir->vx;
        d->dy = dir->vy;
        d->dz = dir->vz;
        d->unk23E = arg2;
    }
}

void normalizeVec(SVECTOR *v) {
    s16 x = v->vx;
    s16 y = v->vy;
    s16 z = v->vz;
    s32 len = SquareRoot0(x * x + y * y + z * z);

    if (len != 0) {
        x = (x << 12) / len;
        y = (y << 12) / len;
        z = (z << 12) / len;
        v->vx = x;
        v->vy = y;
        v->vz = z;
    } else {
        v->vx = 0;
        v->vy = 0x1000;
        v->vz = 0;
    }
}

typedef struct {
    SVECTOR *v[4];
} Unk8004D4A0;

void func_8004D4A0(Unk8004D4A0 *f, SVECTOR *out) {
    if (f->v[3] != (SVECTOR *)-1) {
        out->vx = (f->v[0]->vx + f->v[1]->vx + f->v[2]->vx + f->v[3]->vx) >> 2;
        out->vy = (f->v[0]->vy + f->v[1]->vy + f->v[2]->vy + f->v[3]->vy) >> 2;
        out->vz = (f->v[0]->vz + f->v[1]->vz + f->v[2]->vz + f->v[3]->vz) >> 2;
    } else {
        out->vx = (f->v[0]->vx + f->v[1]->vx + f->v[2]->vx) / 3;
        out->vy = (f->v[0]->vy + f->v[1]->vy + f->v[2]->vy) / 3;
        out->vz = (f->v[0]->vz + f->v[1]->vz + f->v[2]->vz) / 3;
    }
}

typedef struct {
    SVECTOR v[4];
} Unk8004D650_Piece;

typedef struct {
    Unk8004D650_Piece pieces[20];
    SVECTOR vel[20];
    u16 tex[20];
    s16 ground;
    s16 pad34A;
    VECTOR pos;
    u8 pad35C[8];
    u8 *model;
    s16 timer;
} Unk8004D650;

void func_8004D650(void) {
    Unk8004D650 *d = (Unk8004D650 *)gCurTask->vals;
    s32 unused[4] = { 0x2000, 0x2000, 0x2000, 0 };
    Unk8002CE64_Prim *prim;
    Unk8002CE64_Prim *p;
    Unk8002CE64_Prim *t;
    s32 limit;
    Unk8004D650_Piece *e;
    SVECTOR *v;
    u16 *tex;
    u32 *ot;
    s32 x;
    s32 z;
    s16 c;
    s16 i;
    s16 k;

    i = 0;
    prim = gNextPrim;
    p = prim;
    x = d->pos.vx - gCameraPos.vx;
    z = d->pos.vz - gCameraPos.vz;
    limit = (s32)gFrameBuffers[gFrameIndex].unk2874;
    PushMatrix();
    D_800A349C.vx = x;
    D_800A349C.vy = d->pos.vy - gCameraPos.vy;
    limit -= 0x320;
    D_800A349C.vz = z;
    SetRotMatrix(&D_801C0B64);
    SetTransMatrix(&D_801C0B64);
    e = d->pieces;
    do {
        D_800A326C = RotTransPers4(&e->v[0], &e->v[1], &e->v[2], &e->v[3], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &D_800A2EFC, &D_800A3394);
        if ((s32)prim < limit) {
            D_800A326C = gteMaxSz4();
            if ((D_800A3394 & 0xFFFFE000) == 0 && D_800A326C > 0x20 && D_800A326C < 0x9FF) {
                tex = (u16 *)((u8 *)D_800A3154 + d->tex[i]);
                *(u32 *)&p->uv0 = *(u32 *)tex;
                *(u32 *)&p->uv1 = *(u32 *)(tex + 10);
                p->uv2 = tex[4];
                *(s16 *)&p->uv3 = tex[6];
                if (D_800A326C > D_800A2A22) {
                    c = (0x100 - (D_800A326C - D_800A2A22)) >> 1;
                    if (c > 0x80) {
                        c = 0x80;
                    }
                } else {
                    c = 0x80;
                }
                if (c > 0) {
                    setlen(p, 9);
                    setcode(p, 0x2C);
                    p->r0 = c;
                    p->g0 = c;
                    p->b0 = c;
                    ot = gCurOt + D_800A326C;
                    if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                        t = p;
                        p++;
                        prim++;
                        AddPrim(ot, t);
                    }
                }
            }
        }
        D_800A34B4.vx = e->v[0].vx;
        D_800A34B4.vy = e->v[0].vy;
        D_800A34B4.vz = e->v[0].vz;
        normalizeVec(&D_800A34B4);
        k = 4;
        while (k--) {
            v = &e->v[k];
            v->vx += d->vel[i].vx;
            v->vy += v->pad;
            v->vz += d->vel[i].vz;
            v->pad -= 8;
            if (v->vy < d->ground) {
                v->pad = ABS(v->pad) >> 1;
                v->vy = d->ground;
            }
        }
        i++;
        e++;
    } while (i < 20);
    gNextPrim = prim;
    PopMatrix();
    if (++d->timer > 0x40) {
        removeCurrentTask();
    }
}

extern struct Task *func_80021358(void (*fn)(), s16 flags, s16 size);

typedef struct {
    SVECTOR *v[4];
    u16 tex;
    s16 flags;
} Unk8004DA48_Face;

typedef struct {
    u8 pad0[6];
    s16 nfaces;
    Unk8004DA48_Face faces[1];
} Unk8004DA48_Model;

void func_8004DA48(pos, rot, model, vx, vy, vz, scale, speed, tilt)
Vec3s *pos;
s16 *rot;
s32 model;
s16 vx;
s16 vy;
s16 vz;
s32 scale;
s16 speed;
s32 tilt;

{
    VECTOR out;
    VECTOR sc;
    SVECTOR dir;
    s32 tmp;
    Unk8004D650 *d;
    Unk8004DA48_Face *f;
    SVECTOR **v;
    s32 idx;
    s16 i, k, sp;

    v = (SVECTOR **)func_80021358(func_8004D650, 3, 0x36C);
    if (v == NULL) {
        return;
    }
    i = 19;
    PushMatrix();
    dir.vx = rot[0];
    dir.vy = -(tilt + rot[1]);
    dir.vz = rot[2];
    func_80023660(&dir, &D_801FB868);
    sc.vx = (s16)scale;
    sc.vy = (s16)scale;
    sc.vz = (s16)scale;
    ScaleMatrix(&D_801FB868, &sc);
    d = (Unk8004D650 *)((struct Task *)v)->vals;
    d->pos.vx = pos->x;
    d->pos.vy = pos->y;
    d->pos.vz = pos->z;
    d->ground = func_80023E80(pos, &tmp, &tmp);
    d->timer = 0;
    d->model = (u8 *)D_801D70F0[(s16)model];
    do {
        do {
            idx = randRange(((Unk8004DA48_Model *)d->model)->nfaces);
        } while ((((Unk8004DA48_Model *)d->model)->faces[(s16)idx].flags & 0x1F) >= 9 ||
                 (((Unk8004DA48_Model *)d->model)->faces[(s16)idx].flags & 2) ||
                 ((Unk8004DA48_Model *)d->model)->faces[(s16)idx].v[3] == (SVECTOR *)-1);
        f = &((Unk8004DA48_Model *)d->model)->faces[(s16)idx];
        v = f->v;
        func_8004D4A0((Unk8004D4A0 *)v, &dir);
        normalizeVec(&dir);
        for (k = 0; k < 4; k++) {
            ApplyMatrix(&D_801FB868, *v++, &out);
            d->pieces[i].v[k].vx = out.vx + pos->x;
            d->pieces[i].v[k].vy = out.vy + pos->y;
            d->pieces[i].v[k].vz = out.vz + pos->z;
        }
        d->tex[i] = ((Unk8004DA48_Model *)d->model)->faces[(s16)idx].tex;
        sp = speed + randRange(speed);
        d->vel[i].vx = vx + ((dir.vx * sp) >> 12);
        d->vel[i].vy = vy + ((dir.vy * sp) >> 12);
        d->vel[i].vz = vz + ((dir.vz * sp) >> 12);
        k = 3;
        do {
            d->pieces[i].v[k].pad = d->vel[i].vy + randRange(10);
        } while (k--);
    } while (i--);
    PopMatrix();
}

void func_8004DDB4(u8 *a, u8 *b, s16 t, u8 *out) {
    out[0] = lerp12(a[0], b[0], t);
    out[1] = lerp12(a[1], b[1], t);
}

typedef struct {
    SVECTOR *v[4];
    u16 unk10;
    u16 flags;
} Unk8004DE24_Face;

typedef struct {
    SVECTOR *p[4];
    u16 unk10;
    u16 unk12;
} Unk8004DE24_Quad;
extern void func_8004E570(Unk8004DE24_Quad *q, s32 y, s32 arg2);

void func_8004DE24(Unk80032344 *obj, s16 arg1) {
    Unk8004DE24_Face *f;
    Unk8004DE24_Quad q;
    SVECTOR v[4];
    SVECTOR unused[2];

    PushMatrix();
    RotMatrix(&obj->rot, &D_801FB868);
    ScaleMatrix(&D_801FB868, &obj->scale);
    SetRotMatrix(&D_801FB868);
    D_801C1EC4.vx = obj->pos.vx;
    D_801C1EC4.vy = obj->pos.vy;
    D_801C1EC4.vz = obj->pos.vz;
    func_80070C9C(&D_801FB868, &D_801C1EC4);
    SetTransMatrix(&D_801FB868);
    f = (Unk8004DE24_Face *)(obj->data + 8);
    q.p[0] = &v[0];
    q.p[1] = &v[1];
    q.p[2] = &v[2];
    q.p[3] = &v[3];
    do {
        if ((s32)f->v[3] != -1) {
            RotTransSV(f->v[0], &v[0], &D_800A3394);
            RotTransSV(f->v[1], &v[1], &D_800A3394);
            RotTransSV(f->v[2], &v[2], &D_800A3394);
            RotTransSV(f->v[3], &v[3], &D_800A3394);
            q.unk10 = f->unk10;
            q.unk12 = f->flags;
            func_8004E570(&q, obj->pos.vy, arg1);
        }
    } while (!((f++)->flags & 0x80));
    PopMatrix();
    SetRotMatrix(&D_801C0B64);
    SetTransMatrix(&D_801C0B64);
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 vals[64];
} Unk8004DFD0_Data;

void func_8004DFD0(void) {
    void *task;
    Unk8004DFD0_Data *data;
    s16 i;

    task = func_80021358(func_8004E04C, 1, 0x86);
    if (task != NULL) {
        D_801F7D7C = task;
        data = *(Unk8004DFD0_Data **)((u8 *)task + 0x1C);
        data->unk0 = 0;
        data->unk2 = 0;
        data->unk4 = 0;
        for (i = 0; i < 64; i++) {
            data->vals[i] = 0;
        }
    }
}

typedef struct {
    SVECTOR pos;
    SVECTOR v[4];
    u8 uv[4][2];
    u16 tpage;
    u16 clut;
    SVECTOR rot;
    s16 drx, dry, drz;
    s16 pad42;
    s16 vx, vy, vz;
    s16 pad4A;
    s16 bounces;
    s16 floor;
} Unk8004E04C_Piece;

typedef struct {
    Unk8004E04C_Piece piece[4];
} Unk8004E04C_Debris;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
    u8 u0, v0;
    u16 clut;
    s32 xy1;
    u8 u1, v1;
    u16 tpage;
    s32 xy2;
    u8 u2, v2;
    u16 pad1E;
    s32 xy3;
    u8 u3, v3;
    u16 pad26;
} Unk8004E04C_Prim;

typedef struct {
    s16 count;
    u8 pad2[4];
    s16 active[64];
} Unk8004E04C;
extern Unk8004E04C_Debris D_801D20F0[];

void func_8004E04C(void) {
    Unk8004E04C *d = (Unk8004E04C *)gCurTask->vals;
    Unk8004E04C_Prim *prim = gNextPrim;
    Unk8004E04C_Debris *deb;
    Unk8004E04C_Piece *p;
    s32 limit;
    s16 visible;
    s16 c;
    s16 i;
    s16 k;
    s16 n;
    u32 *ot;

    if (d->count == 0) {
        return;
    }
    limit = D_800AA8EC[gFrameIndex].end;
    PushMatrix();
    limit -= 0x320;
    for (n = 64, i = 0; n != 0;) {
        if (d->active[i] == 0) {
            n--;
            i++;
            continue;
        }
        deb = &D_801D20F0[i];
        visible = 0;
        k = 4;
        while (k--) {
            p = &deb->piece[k];
            if (p->bounces < 2) {
                D_800A349C.vx = p->pos.vx - gCameraPos.vx;
                D_800A349C.vy = p->pos.vy - gCameraPos.vy;
                D_800A349C.vz = p->pos.vz - gCameraPos.vz;
                ApplyMatrix(&D_801C0B64, &D_800A349C, &D_801C1EC4);
                func_80023660(&p->rot, &D_801FB868);
                MulMatrix2(&D_801C0B64, &D_801FB868);
                SetRotMatrix(&D_801FB868);
                func_80070C9C(&D_801FB868, &D_801C1EC4);
                SetTransMatrix(&D_801FB868);
                if ((s32)prim < limit) {
                    D_800A326C = (RotTransPers4(&p->v[0], &p->v[1], &p->v[2], &p->v[3], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &D_800A2EFC, &D_800A3394) - 0xA0) >> 1;
                    if (D_800A326C > 8 && D_800A326C < 0x9FF && !(D_800A3394 & 0xFFFFE000)) {
                        prim->u0 = p->uv[0][0];
                        prim->v0 = p->uv[0][1];
                        prim->u1 = p->uv[1][0];
                        prim->v1 = p->uv[1][1];
                        prim->u3 = p->uv[2][0];
                        prim->v3 = p->uv[2][1];
                        prim->u2 = p->uv[3][0];
                        prim->v2 = p->uv[3][1];
                        prim->clut = p->clut;
                        visible = -1;
                        prim->tpage = p->tpage;
                        if (D_800A326C > D_800A2A22) {
                            c = (0x100 - (D_800A326C - D_800A2A22)) >> 1;
                            if (c > 0x80) {
                                c = 0x80;
                            }
                        } else {
                            c = 0x80;
                        }
                        if (c > 0) {
                            prim->r0 = c;
                            prim->g0 = c;
                            prim->b0 = c;
                            setlen(prim, 9);
                            setcode(prim, 0x2C);
                            ot = gCurOt + D_800A326C;
                            if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                                AddPrim(ot, prim++);
                            }
                        }
                    }
                }
                p = &deb->piece[k];
                p->pos.vy += p->vy;
                p->pos.vx += p->vx;
                p->pos.vz += p->vz;
                if (p->pos.vy < p->floor) {
                    p->vy = randRange(0x30);
                    p->vx = randRange(0x30) - 0x18;
                    p->vz = randRange(0x30) - 0x18;
                    p->drx = randRange(0x100) - 0x80;
                    p->dry = randRange(0x100) - 0x80;
                    p->drz = randRange(0x100) - 0x80;
                    p->pos.vy = p->floor;
                    p->bounces++;
                }
                p->vy -= 4;
                p->rot.vx += p->drx;
                p->rot.vy += p->dry;
                p->rot.vz += p->drz;
            }
        }
        if (!visible) {
            d->active[i] = 0;
            d->count--;
        }
        i++;
        n--;
    }
    PopMatrix();
    gNextPrim = prim;
}

typedef struct {
    u8 c[4];
} Unk8004E570_Init;
extern Unk8004E570_Init D_800A2ADC;

void func_8004E570(q, floor, vy)
Unk8004DE24_Quad *q;
s16 floor;
s16 vy;

{
    Unk8004E04C *d = (Unk8004E04C *)((struct Task *)D_801F7D7C)->vals;
    SVECTOR pts[9];
    u8 uv[9][2];
    u16 t[7];
    Unk8004E570_Init unused = D_800A2ADC;
    Unk8004E04C_Debris *deb;
    SVECTOR *pt;
    u16 idx;
    s16 type;
    s16 i;
    s16 j;
    s16 n;

    if (d->count >= 0x40) {
        return;
    }
    if (q->p[3] == (SVECTOR *)-1) {
        return;
    }
    deb = NULL;
    if (q->p[3] == q->p[2]) {
        return;
    }
    for (i = 0; i < 0x40; i++) {
        if (d->active[i] == 0) {
            deb = &D_801D20F0[i];
            d->count++;
            d->active[i] = -1;
            break;
        }
    }
    if (deb == NULL) {
        return;
    }
    i = 6;
    do {
        t[i] = randRange(0x800) + 0x400;
    } while (i--);
    pts[0].vx = q->p[3]->vx;
    pts[0].vy = q->p[3]->vy;
    pts[0].vz = q->p[3]->vz;
    pts[2].vx = q->p[2]->vx;
    pts[2].vy = q->p[2]->vy;
    pts[2].vz = q->p[2]->vz;
    pts[8].vx = q->p[1]->vx;
    pts[8].vy = q->p[1]->vy;
    pts[8].vz = q->p[1]->vz;
    pts[6].vx = q->p[0]->vx;
    pts[6].vy = q->p[0]->vy;
    pts[6].vz = q->p[0]->vz;
    lerpVec3(&pts[0].vx, &pts[2].vx, t[0], &pts[1].vx);
    lerpVec3(&pts[0].vx, &pts[6].vx, t[1], &pts[3].vx);
    lerpVec3(&pts[2].vx, &pts[8].vx, t[2], &pts[5].vx);
    lerpVec3(&pts[6].vx, &pts[8].vx, t[3], &pts[7].vx);
    lerpVec3(&pts[0].vx, &pts[8].vx, t[4], &D_800A34B4.vx);
    lerpVec3(&pts[2].vx, &pts[6].vx, t[5], &D_800A3544.vx);
    lerpVec3(&D_800A34B4.vx, &D_800A3544.vx, t[6], &pts[4].vx);
    idx = q->unk10 / 44U;
    type = q->unk12 & 0x1F;
    switch (type) {
    case 0xB:
    case 0xE:
    case 0xF:
    case 0x11:
        uv[2][0] = ((u8 *)D_800A3154 + idx * 0x2C)[0];
        uv[2][1] = ((u8 *)D_800A3154 + idx * 0x2C)[1];
        uv[0][0] = ((u8 *)D_800A3154 + idx * 0x2C)[4];
        uv[0][1] = ((u8 *)D_800A3154 + idx * 0x2C)[5];
        uv[6][0] = ((u8 *)D_800A3154 + idx * 0x2C)[0xC];
        uv[6][1] = ((u8 *)D_800A3154 + idx * 0x2C)[0xD];
        uv[8][0] = ((u8 *)D_800A3154 + idx * 0x2C)[8];
        uv[8][1] = ((u8 *)D_800A3154 + idx * 0x2C)[9];
        break;
    default:
        uv[0][0] = ((u8 *)D_800A3154 + idx * 0x2C)[0];
        uv[0][1] = ((u8 *)D_800A3154 + idx * 0x2C)[1];
        uv[2][0] = ((u8 *)D_800A3154 + idx * 0x2C)[4];
        uv[2][1] = ((u8 *)D_800A3154 + idx * 0x2C)[5];
        uv[8][0] = ((u8 *)D_800A3154 + idx * 0x2C)[0xC];
        uv[8][1] = ((u8 *)D_800A3154 + idx * 0x2C)[0xD];
        uv[6][0] = ((u8 *)D_800A3154 + idx * 0x2C)[8];
        uv[6][1] = ((u8 *)D_800A3154 + idx * 0x2C)[9];
        break;
    }
    func_8004DDB4(((u8 *)D_800A3154 + idx * 0x2C), ((u8 *)D_800A3154 + idx * 0x2C) + 4, t[0], uv[1]);
    func_8004DDB4(((u8 *)D_800A3154 + idx * 0x2C), ((u8 *)D_800A3154 + idx * 0x2C) + 8, t[1], uv[3]);
    func_8004DDB4(((u8 *)D_800A3154 + idx * 0x2C) + 4, ((u8 *)D_800A3154 + idx * 0x2C) + 0xC, t[2], uv[5]);
    func_8004DDB4(((u8 *)D_800A3154 + idx * 0x2C) + 8, ((u8 *)D_800A3154 + idx * 0x2C) + 0xC, t[3], uv[7]);
    func_8004DDB4(((u8 *)D_800A3154 + idx * 0x2C), ((u8 *)D_800A3154 + idx * 0x2C) + 0xC, t[4], (u8 *)&D_800A34B4);
    func_8004DDB4(((u8 *)D_800A3154 + idx * 0x2C) + 4, ((u8 *)D_800A3154 + idx * 0x2C) + 8, t[5], (u8 *)&D_800A3544);
    func_8004DDB4((u8 *)&D_800A34B4, (u8 *)&D_800A3544, t[6], uv[4]);
    i = 3;
    do {
        D_801F74C0.vx = 0;
        D_801F74C0.vy = 0;
        D_801F74C0.vz = 0;
        j = 3;
        do {
            n = D_80080DA0[i][j];
            D_801F74C0.vx += pts[n].vx;
            D_801F74C0.vy += pts[n].vy;
            D_801F74C0.vz += pts[n].vz;
        } while (j--);
        D_801F74C0.vx >>= 2;
        D_801F74C0.vy >>= 2;
        D_801F74C0.vz >>= 2;
        (deb->piece + i)->pos.vx = D_801F74C0.vx;
        (deb->piece + i)->pos.vy = D_801F74C0.vy;
        (deb->piece + i)->pos.vz = D_801F74C0.vz;
        D_800A34B4.vx = D_801F74C0.vx;
        D_800A34B4.vy = D_801F74C0.vy;
        D_800A34B4.vz = D_801F74C0.vz;
        deb->piece[i].floor = floor;
        j = 3;
        do {
            n = D_80080DA0[i][j];
            deb->piece[i].v[j].vx = pts[n].vx - deb->piece[i].pos.vx;
            deb->piece[i].v[j].vy = pts[n].vy - deb->piece[i].pos.vy;
            deb->piece[i].v[j].vz = pts[n].vz - deb->piece[i].pos.vz;
            deb->piece[i].uv[j][0] = uv[n][0];
            deb->piece[i].uv[j][1] = uv[n][1];
        } while (j--);
        deb->piece[i].tpage = *(u16 *)((u8 *)D_800A3154 + idx * 0x2C + 6);
        deb->piece[i].clut = ((u16 *)((u8 *)D_800A3154 + idx * 0x2C + 0x1C))[((s8 *)&q->unk12)[1]];
        deb->piece[i].rot.vx = 0;
        deb->piece[i].rot.vy = 0;
        deb->piece[i].rot.vz = 0;
        deb->piece[i].drx = randRange(0x20) - 0x10;
        deb->piece[i].dry = randRange(0x20) - 0x10;
        deb->piece[i].drz = randRange(0x20) - 0x10;
        deb->piece[i].vx = 0;
        deb->piece[i].vy = vy - randRange(0x10);
        deb->piece[i].vz = 0;
        deb->piece[i].bounces = 0;
    } while (i--);
}

INCLUDE_SDATA("asm/dh1/nonmatchings/effect/effect", D_800A2ADC);

void func_8004ED2C(s16 *angle, s16 *speed) {
    s16 i = 15;
    s16 n;

    while (1) {
        *angle += *speed;
        if (*angle > 0) {
            (*speed)--;
            if (*angle > 180) {
                *angle = 180;
            }
        } else {
            (*speed)++;
        }
        angle++;
        speed++;
        n = i--;
        if (n == 0) break;
    }
}

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} Unk8004F364_Pt;

typedef struct {
    Vec3s pos;
    u8 pad6[2];
    Unk8004F364_Pt pts[8];
    u8 pad48[0x44];
    s32 unk8C;
    s16 unk90[8];
    s16 pad9[8];
    s16 unkB0[16];
    s16 unkD0[16];
    s16 padF0;
    s16 unkF2;
    s16 padF4[2];
    s16 unkF8;
    s16 unkFA[8];
    s16 unk10A;
} Unk8004F364;

void func_8004EDB0(void) {
    Unk8004F364 *obj = (Unk8004F364 *)gCurTask->vals;
    Unk80059DB8_Prim *prim = gNextPrim;
    s32 limit = D_800AA8EC[gFrameIndex].end;
    s32 dx = obj->pos.x - gCameraPos.vx;
    s32 zz = obj->pos.z - gCameraPos.vz;
    s16 sxy[2];
    VECTOR v;
    u8 *tex;
    u32 *ot;
    s32 ax;
    s32 x;
    s32 vzv;
    s32 r;
    s32 c;
    s16 i;

    limit -= 0x50;
    gCurTask->unk28 = 0xFF;
    gCurTask->unk29 = 0xFF;
    gCurTask->unk2A = 0xFF;
    PushMatrix();
    D_800A349C.vx = dx;
    D_800A349C.vy = obj->pos.y - gCameraPos.vy;
    D_800A349C.vz = zz;
    ApplyMatrix(&D_801C0B64, &D_800A349C, &D_801C1EC4);
    SetRotMatrix(&D_801C0B64);
    func_80070C9C(&D_801FB868, &D_801C1EC4);
    SetTransMatrix(&D_801FB868);
    RotTrans((SVECTOR *)&D_800A2A10, &v, &D_800A3394);
    ax = v.vx;
    vzv = v.vz;
    if (ax < 0) {
        ax = -ax;
    }
    if (vzv >= ax && vzv >= 0x20) {
        i = 7;
        do {
            if (obj->unk90[i] < 0x40 && obj->unkFA[i] == 0) {
                obj->pts[i].y += 0x10 + (obj->unk90[i] >> 1);
                x = RotTransPers((SVECTOR *)&obj->pts[i], (s32 *)sxy, &D_800A2EFC, &D_800A3394) * 4;
                if (x > 0x50 && x < 0x27D8) {
                    if ((u16)(sxy[1] + 0x1F) < 0x11F && sxy[1] < 0xC00) {
                        r = ((obj->unk90[i] * 8 + 0xFA) << 8) / x;
                        if ((s32)prim < limit) {
                            prim->x0 = sxy[0] - r + (obj->unkB0[(i & 7) + 0] >> 4);
                            prim->y0 = sxy[1] - r + (obj->unkB0[(i & 7) + 1] >> 4);
                            prim->x1 = sxy[0] + r + (obj->unkB0[(i & 7) + 2] >> 4);
                            prim->y1 = sxy[1] - r + (obj->unkB0[(i & 7) + 3] >> 4);
                            prim->x3 = sxy[0] + r + (obj->unkB0[(i & 7) + 4] >> 4);
                            prim->y3 = sxy[1] + r + (obj->unkB0[(i & 7) + 5] >> 4);
                            prim->x2 = sxy[0] - r + (obj->unkB0[(i & 7) + 6] >> 4);
                            prim->y2 = sxy[1] + r + (obj->unkB0[(i & 7) + 7] >> 4);
                            tex = (u8 *)D_800A3154 + 0xBDC;
                            *(u32 *)&prim->uv0 = *(u32 *)(tex + 0);
                            prim->uvt1 = *(u32 *)(tex + 0x10);
                            prim->uv2 = *(u16 *)(tex + 8);
                            prim->uv3 = *(u16 *)(tex + 0xC);
                            setlen(prim, 9);
                            prim->code = 0x2E;
                            c = obj->unk90[i];
                            if (c < 0x10) {
                                c *= 8;
                            } else {
                                c = 0x40 - c;
                                if (c < 0x10) {
                                    c *= 8;
                                } else {
                                    c = 0x80;
                                }
                            }
                            if ((s16)c > 0x80) {
                                c = 0x80;
                            }
                            prim->code &= ~1;
                            prim->r0 = c;
                            prim->g0 = c;
                            prim->b0 = c;
                            prim->code |= 2;
                            ot = &gCurOt[x >> 3];
                            if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                                AddPrim(ot, prim);
                            }
                            prim++;
                        }
                    }
                }
                obj->unk90[i]++;
            }
        } while (i-- != 0);
        gNextPrim = prim;
        if (((Unk800584A4 *)obj->unk8C)->unk2A == 0) {
            obj->unkF8 = 0;
        }
        obj->unkF8--;
        func_8004ED2C(obj->unkB0, obj->unkD0);
        x = (s16)randRange(8);
        if (obj->unkF2 != 0) {
            obj->unkF2--;
        } else if (obj->unk90[x] == 0x40) {
            if (obj->unkF8 > 0) {
                obj->unkF2 = 8;
                obj->unk90[x] = 0;
                obj->pts[x].x = randRange(0x40) - 0x20;
                obj->pts[x].y = randRange(0x40) - 0x20;
                obj->pts[x].z = randRange(0x40) - 0x20;
            } else {
                obj->unkF2 = 8;
                obj->unk90[x] = 0;
                obj->unkFA[x] = 1;
                if (++obj->unk10A == 8) {
                    removeCurrentTask();
                }
            }
        }
    }
    PopMatrix();
}

void func_8004F364(Vec3s *pos, s32 arg1) {
    struct Task *task = func_80021358(func_8004EDB0, 3, sizeof(Unk8004F364));
    Unk8004F364 *data;
    s16 i;

    if (task != NULL) {
        data = (Unk8004F364 *)task->vals;
        data->pos.x = pos->x;
        data->pos.y = pos->y;
        data->pos.z = pos->z;
        i = 15;
        do {
            data->unkB0[i] = randRange(180);
            data->unkD0[i] = 0;
        } while (i-- != 0);
        i = 7;
        do {
            data->unk90[i] = 0x40;
            data->pts[i].x = randRange(0x40) - 0x20;
            data->pts[i].z = randRange(0x40) - 0x20;
            data->pts[i].y = i * 8;
            data->unkFA[i] = 0;
        } while (i-- != 0);
        data->unkF2 = 0;
        data->unkF8 = randRange(0x100) + 0x180;
        data->unk10A = 0;
        data->unk8C = arg1;
    }
}

typedef struct {
    SVECTOR v[9][5];
    SVECTOR pos;
    s16 unk170;
    s16 unk172;
    s16 unk174;
    s16 unk176;
    s16 unk178;
    u8 pad17A[2];
    s32 unk17C;
    s16 unk180;
    u8 pad182[2];
} Unk8004FA1C;

s16 func_8004F498(Unk8004FA1C *obj, s16 dstep, s16 step, s16 y) {
    s16 i;
    s16 j;
    s16 k;
    s16 r;
    s16 prev;
    s32 x;
    s32 z;

    for (i = 0; i < 5; i++) {
        r = i * 250 + 0x80;
        j = 8;
        do {
            k = j;
            if (j == 8) {
                k = 0;
            }
            k *= 2;
            r -= 0x20;
            x = D_800854C0[(k * 0x200) & 0xFFF] * r;
            z = D_800854C0[(k * 0x200 + 0x400) & 0xFFF] * r;
            obj->v[j][i].vx = (x >> 12) + obj->pos.vx;
            obj->v[j][i].vz = (z >> 12) + obj->pos.vz;
            obj->v[j][i].vy = y + randRange(0x40);
        } while (j-- != 0);
        prev = y;
        y -= step;
        step += dstep;
    }
    return prev;
}

void func_8004F634(void) {
    Unk8004FA1C *obj = (Unk8004FA1C *)gCurTask->vals;
    Unk8002CE64_Prim *prim = gNextPrim;
    s32 params[6];
    s16 vol;
    s16 pan;
    s16 i;
    s16 j;
    u16 *tex;
    u32 *ot;
    s32 z;

    vol = func_80050974(&obj->pos, 0x2000);
    pan = func_800508F0(&obj->pos);
    if (vol < 0x800) {
        vol = 0x800;
    }
    func_80050158(obj->unk17C, vol, pan);
    if (obj->unk172 != 0) {
        i = func_8004F498(obj, obj->unk174, 0, obj->unk176);
        if (i < obj->unk178) {
            obj->unk172 = 0;
        } else {
            obj->unk174 += 0x10;
        }
    }
    if (obj->unk180 != 0) {
        func_8004F498(obj, obj->unk174, 0, obj->unk176);
        obj->unk176 -= 0x40;
        if (obj->unk176 < obj->unk178) {
            removeCurrentTask();
        }
    }
    SetRotMatrix(&D_801C0B64);
    SetTransMatrix(&D_801C0B64);
    i = 0x1F - ((D_800A30DC * 2) & 0x1F);
    ((u8 *)D_800A3154)[0x85] = i;
    ((u8 *)D_800A3154)[0x95] = i;
    ((u8 *)D_800A3154)[0x99] = i;
    ((u8 *)D_800A3154)[0x89] = i;
    ((u8 *)D_800A3154)[0x8D] = i + 0x1F;
    ((u8 *)D_800A3154)[0x91] = i + 0x1F;
    i = 3;
    do {
        j = 8;
        while (j--) {
            D_800A326C = z = RotTransPers4(&obj->v[j][i], &obj->v[j + 1][i], &obj->v[j + 1][i + 1], &obj->v[j][i + 1], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &D_800A2EFC, &D_800A3394);
            if ((z > 0x20 & !(D_800A3394 & 0xFFFFE000)) && z < 0xBE8) {
                tex = (u16 *)((u8 *)D_800A3154 + 0x84);
                *(u32 *)&prim->uv0 = *(u32 *)tex;
                *(u32 *)&prim->uv1 = *(u32 *)(tex + 10);
                prim->uv2 = tex[4];
                *(s16 *)&prim->uv3 = tex[6];
                setlen(prim, 9);
                setcode(prim, 0x2C);
                prim->r0 = 0x20;
                prim->g0 = 0x20;
                prim->b0 = 0x20;
                prim->code |= 2;
                ot = gCurOt + (D_800A326C >> 1);
                if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                    AddPrim(ot, prim);
                }
                prim++;
            }
        }
    } while (i--);
    if (--obj->unk170 <= 0) {
        obj->unk170 = 3000;
        stopVoice(obj->unk17C);
        params[0] = 0x15;
        params[1] = vol;
        params[2] = func_800508F0(&obj->pos) * 4;
        params[3] = 0x400;
        params[4] = 0;
        params[5] = 0;
        obj->unk17C = func_8004FB78(params);
        obj->unk180 = -1;
    }
    gNextPrim = prim;
}

void func_8004FA1C(SVECTOR *pos) {
    Unk8003BA6C_Task *task;
    Unk8004FA1C *p;
    s32 params[6];
    s32 tmp;

    task = createTask(func_8004F634, 3, sizeof(Unk8004FA1C));
    if (task != NULL) {
        p = (Unk8004FA1C *)task->data;
        p->pos.vx = pos->vx;
        p->pos.vy = pos->vy;
        p->pos.vz = pos->vz;
        p->unk178 = func_80023E80(&p->pos, &tmp, &tmp);
        p->unk176 = 0xE00;
        p->unk172 = -1;
        p->unk180 = 0;
        p->unk174 = 0x40;
        p->unk170 = 600;
        func_8004F498(p, p->unk174, 0x40, p->unk176);
        params[0] = 0x14;
        params[1] = 0x2000;
        params[2] = func_800508F0(&p->pos) * 4;
        params[3] = 0x400;
        params[4] = 0;
        params[5] = 0;
        p->unk17C = func_8004FB78(params);
    }
}
