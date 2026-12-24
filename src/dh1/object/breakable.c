#include "common.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "dh1/object.h"
#include "dh1/prim.h"
#include "dh1/psyq.h"
#include "dh1/state.h"
#include "dh1/vec.h"
#include "dh1/world.h"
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
#include "dh1/object/breakable.h"
#include "dh1/object/item.h"
#include "dh1/object/level_object.h"
#include "dh1/object/scenery.h"
#include "dh1/ui/high_score.h"
#include "dh1/ui/radar.h"
#include "dh1/ui/text.h"
#include "dh1/ui/title.h"

extern struct {
    s32 unk0;
} D_801D7130;
extern s32 D_801D71D8;
void func_80034194(void);
void func_800354B0();

INCLUDE_DATA("asm/dh1/nonmatchings/object/breakable", D_800806BC);

INCLUDE_DATA("asm/dh1/nonmatchings/object/breakable", D_800806C0);

INCLUDE_DATA("asm/dh1/nonmatchings/object/breakable", D_800806C4);

INCLUDE_DATA("asm/dh1/nonmatchings/object/breakable", D_800806C8);

INCLUDE_DATA("asm/dh1/nonmatchings/object/breakable", D_8008073C);
void removeCurrentTask(void);
extern void *D_800A3154;
void func_80042538(Obj *o);

typedef struct {
    s16 x, y, z;
    u8 pad6[2];
    SVECTOR rot;
    SVECTOR v[32];
    SVECTOR vel[32];
    SVECTOR mid[8];
    SVECTOR pos;
    SVECTOR ang;
    u8 pad260[8];
    s32 scale[3];
    u8 pad274[0x14];
    s16 timer[32];
    s16 unk2C8[8];
    s16 unk2D8[8];
    s16 unk2E8[8];
    u8 uv[32][2];
    s16 unk338;
    s16 unk33A;
    s16 unk33C;
    s16 unk33E;
    s16 unk340;
    u16 unk342;
    s16 unk344;
    s16 unk346;
    s16 unk348;
    s16 unk34A;
    s16 unk34C;
    s16 unk34E;
    s16 unk350;
} Unk80033918;

void func_80033918(Unk800584A4 *obj, Unk800A7A28 *info) {
    Unk8003BA6C_Task *task;
    Unk80033918 *d;
    u8 *tex;
    s32 base;
    s16 x0, z0, x1, z1;
    s16 cx, cz;
    s16 y;
    s16 rowh;
    u8 u0, v0;
    u8 vofs, vstep;
    s16 life;
    s16 r0, r1;
    s16 vx0, vx1;
    s16 sx0, sx1, sz0, sz1;
    s16 spd;
    s16 i, j;
    s32 vz0, vz1;

    if (obj->unk2A == 0) {
        return;
    }
    task = createTask(func_80034194, 1, 0x354);
    if (task == NULL) {
        return;
    }
    obj->unk2A = 0;
    obj->unkA6 = 0;
    vofs = 0;
    life = 30;
    d = (Unk80033918 *)task->data;
    d->unk34A = 1;
    x0 = obj->unk58;
    z0 = obj->unk5C;
    x1 = obj->unk50;
    y = obj->unk5A - obj->unk42;
    rowh = y >> 2;
    z1 = obj->unk54;
    d->unk34E = y >> 4;
    base = (s32)D_800A3154;
    cx = (x0 + x1) / 2;
    cz = (z0 + z1) / 2;
    d->x = cx;
    d->y = obj->unk2;
    d->z = cz;
    d->rot.vx = 0;
    d->rot.vy = 0;
    d->rot.vz = 0;
    d->unk342 = obj->unk3C;
    d->unk344 = obj->unk3E;
    x0 -= cx;
    z0 -= cz;
    vstep = 8;
    d->unk346 = 4;
    tex = (u8 *)(d->unk342 + base);
    u0 = tex[0];
    v0 = tex[1];
    x1 -= cx;
    z1 -= cz;
    r0 = (s16)randRange(10) + 30;
    r1 = (s16)randRange(10) + 30;
    if (x0 != x1) {
        d->unk33A = -1;
        d->unk33E = 0;
        if (info->unk4 >= 0) {
            d->unk33C = 1;
        } else {
            d->unk33C = -1;
        }
        sz0 = 0;
        sz1 = 0;
        if (x0 < 0) {
            sx0 = -1;
            sx1 = 1;
        } else {
            sx0 = 1;
            sx1 = -1;
        }
    } else {
        d->unk33A = 0;
        d->unk33E = -1;
        if (info->unk0 < 0) {
            d->unk340 = 1;
        } else {
            d->unk340 = -1;
        }
        sx0 = 0;
        sx1 = 0;
        if (z0 < 0) {
            sz0 = -1;
            sz1 = 1;
        } else {
            sz0 = 1;
            sz1 = -1;
        }
    }
    spd = 5;
    d->unk348 = 0x1000;
    for (i = 0; i < 32; i++) {
        d->vel[i].vx = 0;
        d->vel[i].vy = 0;
        d->vel[i].vz = 0;
    }
    for (i = 0; i < 32; i += 8) {
        vx0 = ((s16)randRange(2) + spd) * sx0;
        vx1 = ((s16)randRange(2) + spd) * sx1;
        vz0 = ((s16)randRange(2) + spd) * sz0;
        vz1 = ((s16)randRange(2) + spd) * sz1;
        d->v[i + 2].vx = x0;
        d->v[i].vx = x0;
        d->v[i + 6].vx = 0;
        d->v[i + 4].vx = 0;
        d->v[i + 3].vx = 0;
        d->v[i + 1].vx = 0;
        d->v[i + 7].vx = x1;
        d->v[i + 5].vx = x1;
        for (j = 0; j < 2; j++) {
            d->v[i + j].vy = y;
            d->v[i + j + 2].vy = y - rowh;
            d->v[i + j + 4].vy = y;
            d->v[i + j + 6].vy = y - rowh;
        }
        d->v[i + 2].vz = z0;
        d->v[i].vz = z0;
        d->v[i + 6].vz = 0;
        d->v[i + 4].vz = 0;
        d->v[i + 3].vz = 0;
        d->v[i + 1].vz = 0;
        d->v[i + 7].vz = z1;
        d->v[i + 5].vz = z1;
        d->uv[i + 2][0] = u0;
        d->uv[i][0] = u0;
        d->uv[i + 6][0] = u0 + 0x10;
        d->uv[i + 4][0] = u0 + 0x10;
        d->uv[i + 3][0] = u0 + 0x10;
        d->uv[i + 1][0] = u0 + 0x10;
        d->uv[i + 7][0] = u0 + 0x1F;
        d->uv[i + 5][0] = u0 + 0x1F;
        for (j = 0; j < 2; j++) {
            d->uv[i + j][1] = v0 + vofs;
            d->uv[i + j + 2][1] = v0 + vstep;
            d->uv[i + j + 4][1] = v0 + vofs;
            d->uv[i + j + 6][1] = v0 + vstep;
        }
        for (j = 0; j < 4; j++) {
            d->vel[i + j].vx = vx0;
            d->vel[i + j].vy = r0;
            d->vel[i + j].vz = vz0;
            d->vel[i + j + 4].vx = vx1;
            d->vel[i + j + 4].vy = r1;
            d->vel[i + j + 4].vz = vz1;
        }
        for (j = i; j < i + 8; j++) {
            d->timer[j] = r0 + (s16)randRange(20);
        }
        spd--;
        life -= 5;
        r0 = randRange(10);
        r0 += life;
        r1 = randRange(10);
        r1 += life;
        vofs += 8;
        vstep += 8;
        if (vstep == 0x20) {
            vstep = 0x1F;
        }
        y -= rowh;
    }
    d->unk34C = ABS(x0) >> 4;
    d->unk350 = ABS(z0) >> 4;
    for (i = 0; i < 8; i++) {
        d->unk2C8[i] = 0;
        d->unk2E8[i] = 1;
        d->unk2D8[i] = (s16)randRange(9 - i) + 6;
    }
    d->unk338 = 120;
    d->pos.vx = obj->unk7C;
    d->pos.vy = obj->unk7E;
    d->pos.vz = obj->unk80;
    d->ang.vx = obj->unk84;
    d->ang.vy = obj->unk86;
    d->ang.vz = obj->unk88;
    d->scale[0] = obj->unk94;
    d->scale[1] = obj->unk98;
    d->scale[2] = obj->unk9C;
}

typedef struct {
    s16 x, y;
} Unk80034194_Pair;
extern Unk80034194_Pair D_800806BC[8][4];
extern Unk80034194_Pair D_8008073C[8][4];
int abs(int);

void func_80034194(void) {
    Unk80033918 *d = (Unk80033918 *)gCurTask->vals;
    VECTOR out;
    s16 sxy[2];
    s32 sound[6];
    POLY_FT4 *p;
    u8 *tex;
    u8 *base;
    u32 *ot;
    s16 i;
    s16 hit;
    s32 a, b;
    s16 sum;
    s16 c;
    s16 size, ofs;
    u8 u, v;
    s16 k;

    if (--d->unk338 < 0) {
        removeCurrentTask();
        return;
    }
    d->unk346 += 2;
    if (d->unk34A == 1) {
        hit = 0;
        if (d->unk33A != 0) {
            if (d->unk33C == 1) {
                d->rot.vx += d->unk346;
                if (d->rot.vx > 0x400) {
                    d->rot.vx = 0x400;
                    hit = -1;
                }
            } else {
                d->rot.vx -= d->unk346;
                if (d->rot.vx < -0x400) {
                    d->rot.vx = -0x400;
                    hit = -1;
                }
            }
            if (hit) {
                d->unk34A++;
                sound[0] = 0x1B;
                sound[1] = func_80050974((SVECTOR *)d, 0x2000);
                sound[2] = func_800508F0((SVECTOR *)d) * 4;
                sound[3] = 0x400;
                sound[4] = 0;
                sound[5] = 0;
                func_8004FB78(sound);
                func_80056ADC((SVECTOR *)d, 0x200);
                for (i = 0; i < 32; i += 4) {
                    d->v[i].vx = D_8008073C[i >> 2][0].x * d->unk34C;
                    d->v[i + 1].vx = D_8008073C[i >> 2][1].x * d->unk34C;
                    d->v[i + 2].vx = D_8008073C[i >> 2][2].x * d->unk34C;
                    d->v[i + 3].vx = D_8008073C[i >> 2][3].x * d->unk34C;
                }
            }
        } else {
            if (d->unk340 == 1) {
                d->rot.vz += d->unk346;
                if (d->rot.vz > 0x400) {
                    d->rot.vz = 0x400;
                    hit = -1;
                }
            } else {
                d->rot.vz -= d->unk346;
                if (d->rot.vz < -0x400) {
                    d->rot.vz = -0x400;
                    hit = -1;
                }
            }
            if (hit) {
                d->unk34A++;
                sound[0] = 0x1B;
                sound[1] = func_80050974((SVECTOR *)d, 0x2000);
                sound[2] = func_800508F0((SVECTOR *)d) * 4;
                sound[3] = 0x400;
                sound[4] = 0;
                sound[5] = 0;
                func_8004FB78(sound);
                for (i = 0; i < 32; i += 4) {
                    d->v[i].vz = D_8008073C[i >> 2][0].x * d->unk350;
                    d->v[i + 1].vz = D_8008073C[i >> 2][1].x * d->unk350;
                    d->v[i + 2].vz = D_8008073C[i >> 2][2].x * d->unk350;
                    d->v[i + 3].vz = D_8008073C[i >> 2][3].x * d->unk350;
                }
            }
        }
        if (d->unk34A == 2) {
            u = d->uv[0][0];
            v = d->uv[0][1];
            for (i = 0; i < 32; i += 4) {
                d->v[i].vy = D_8008073C[i >> 2][0].y * d->unk34E;
                d->v[i + 1].vy = D_8008073C[i >> 2][1].y * d->unk34E;
                d->v[i + 2].vy = D_8008073C[i >> 2][2].y * d->unk34E;
                d->v[i + 3].vy = D_8008073C[i >> 2][3].y * d->unk34E;
                d->uv[i][0] = u + D_800806BC[i >> 2][0].x;
                d->uv[i][1] = v + D_800806BC[i >> 2][0].y;
                d->uv[i + 1][0] = u + D_800806BC[i >> 2][1].x;
                d->uv[i + 1][1] = v + D_800806BC[i >> 2][1].y;
                d->uv[i + 2][0] = u + D_800806BC[i >> 2][2].x;
                d->uv[i + 2][1] = v + D_800806BC[i >> 2][2].y;
                d->uv[i + 3][0] = u + D_800806BC[i >> 2][3].x;
                d->uv[i + 3][1] = v + D_800806BC[i >> 2][3].y;
                d->unk2C8[i >> 2] = 1;
            }
        }
    }
    PushMatrix();
    LoadAverageShort12((SVECTOR *)d, &gCameraPos, 0x1000, -0x1000, &D_800A349C);
    ApplyMatrix(&D_801C0B64, &D_800A349C, &D_801C1EC4);
    RotMatrix(&d->rot, &D_801FB868);
    ApplyMatrix(&D_801FB868, &d->v[1], &out);
    MulMatrix2(&D_801C0B64, &D_801FB868);
    SetRotMatrix(&D_801FB868);
    func_80070C9C(&D_801FB868, &D_801C1EC4);
    SetTransMatrix(&D_801FB868);
    if (d->unk34A == 1) {
        a = abs(d->rot.vx);
        b = abs(d->rot.vz);
        sum = a + b;
        if (sum < 0x300) {
            D_800A34B4.vx = out.vx + d->x;
            if (sum < 0x100) {
                D_800A34B4.vy = d->y - (0x100 - (a + b)) * 4;
            } else {
                D_800A34B4.vy = d->y;
            }
            D_800A34B4.vz = out.vz + d->z;
            func_80036DE8((Vec3s *)&D_800A34B4, 0, 0, 4);
        }
    }
    p = gNextPrim;
    for (i = 0; i < 32; i += 4) {
        if (d->unk2E8[i >> 2] == 0) {
            continue;
        }
        D_800A326C = RotTransPers4(&d->v[i], &d->v[i + 1], &d->v[i + 2], &d->v[i + 3],
                                   (s32 *)&p->x0, (s32 *)&p->x1, (s32 *)&p->x2, (s32 *)&p->x3,
                                   &D_800A2EFC, &D_800A3394);
        D_800A326C = gteMaxSz4();
        if (D_800A326C < 8 || D_800A326C >= 0x9FF) {
            continue;
        }
        tex = (u8 *)d->unk342;
        tex += (u32)D_800A3154;
        *(u32 *)&p->u1 = *(u32 *)(tex + 4);
        p->u0 = d->uv[i][0];
        p->v0 = d->uv[i][1];
        p->u1 = d->uv[i + 1][0];
        p->v1 = d->uv[i + 1][1];
        p->u2 = d->uv[i + 2][0];
        p->v2 = d->uv[i + 2][1];
        p->u3 = d->uv[i + 3][0];
        p->v3 = d->uv[i + 3][1];
        p->clut = ((u16 *)tex)[(d->unk344 >> 8) + 14];
        if (D_800A326C > D_800A2A22) {
            c = (0x100 - (D_800A326C - D_800A2A22)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            p->r0 = c;
            p->g0 = c;
            p->b0 = c;
            setlen(p, 9);
            setcode(p, 0x2C);
            ot = gCurOt + D_800A326C;
            if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                AddPrim(ot, p);
            }
            p++;
        }
    }
    for (i = 0; i < 8; i++) {
        if (d->unk2C8[i] <= 0x80) {
            continue;
        }
        D_800A326C = RotTransPers(&d->mid[i], (s32 *)sxy, &D_800A2EFC, &D_800A3394) >> 1;
        if (D_800A326C < 8 || D_800A326C >= 0x9FF) {
            continue;
        }
        base = (u8 *)D_800A3154;
        *(u16 *)&p->u0 = *(u16 *)(base + 0xBDC);
        *(u32 *)&p->u1 = *(u32 *)(base + 0xBF0);
        *(u16 *)&p->u2 = *(u16 *)(base + 0xBE4);
        *(u16 *)&p->u3 = *(u16 *)(base + 0xBE8);
        p->clut = *(u16 *)(base + 0xBFE);
        size = (d->unk2C8[i] - 0x80) >> 1;
        ofs = 0x28 - (size >> 1);
        p->x0 = sxy[0] - ofs + (D_801C0B44[i] >> 4);
        p->y0 = sxy[1] - ofs + (D_801C0B44[i + 1] >> 4);
        p->x1 = sxy[0] + ofs + (D_801C0B44[i + 2] >> 4);
        p->y1 = sxy[1] - ofs + (D_801C0B44[i + 3] >> 4);
        p->x2 = sxy[0] - ofs + (D_801C0B44[i + 4] >> 4);
        p->y2 = sxy[1] + ofs + (D_801C0B44[i + 5] >> 4);
        p->x3 = sxy[0] + ofs + (D_801C0B44[i + 6] >> 4);
        p->y3 = sxy[1] + ofs + (D_801C0B44[i + 7] >> 4);
        p->r0 = size;
        p->g0 = size;
        p->b0 = size;
        setlen(p, 9);
        setcode(p, 0x2E);
        ot = gCurOt + D_800A326C;
        if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
            AddPrim(ot, p);
        }
        p++;
    }
    gNextPrim = p;
    PopMatrix();
    if (d->unk34A == 1) {
        return;
    }
    for (i = 0; i < 32; i++) {
        if (d->unk2E8[i >> 2] == 0) {
            continue;
        }
        LoadAverageShort12(&d->v[i], &d->vel[i], 0x1000, d->unk348, &d->v[i]);
        hit = 0;
        if (d->unk33A != -1) {
            if (d->unk340 == 1) {
                d->v[i].vx += d->timer[i];
                if (d->v[i].vx < 0) {
                    d->v[i].vx = 0;
                    hit = -1;
                }
            } else {
                d->v[i].vx -= d->timer[i];
                if (d->v[i].vx > 0) {
                    d->v[i].vx = 0;
                    hit = -1;
                }
            }
        } else {
            if (d->unk33C == 1) {
                d->v[i].vz -= d->timer[i];
                if (d->v[i].vz > 0) {
                    d->v[i].vz = 0;
                    hit = -1;
                }
            } else {
                d->v[i].vz += d->timer[i];
                if (d->v[i].vz < 0) {
                    d->v[i].vz = 0;
                    hit = -1;
                }
            }
        }
        if (hit) {
            d->timer[i] = -d->timer[i] / 2;
            if (d->timer[i] < 3) {
                d->unk2E8[i >> 2] = 0;
            }
        }
        d->timer[i] -= 5;
    }
    for (i = 0; i < 8; i++) {
        if (d->unk2C8[i] == 1) {
            k = i << 2;
            d->mid[i].vx = (d->v[k].vx + d->v[k + 1].vx + d->v[k + 2].vx + d->v[k + 3].vx) / 4;
            d->mid[i].vy = (d->v[k].vy + d->v[k + 1].vy + d->v[k + 2].vy + d->v[k + 3].vy) / 4;
            d->mid[i].vz = (d->v[k].vz + d->v[k + 1].vz + d->v[k + 2].vz + d->v[k + 3].vz) / 4;
            d->unk2C8[i] = (s16)randRange(7) * 4 + 0xE0;
        }
        if (d->unk2C8[i] != 0) {
            d->mid[i].vy += 3;
            if (d->unk33A != 0) {
                d->mid[i].vz -= d->unk2D8[i] * d->unk33C;
            } else {
                d->mid[i].vx += d->unk2D8[i] * d->unk340;
            }
            d->unk2C8[i]--;
        }
    }
    d->unk348 -= 0x80;
    if (d->unk348 < 0) {
        d->unk348 = 0;
    }
}

typedef struct {
    SVECTOR *v[3];
    s32 unkC;
    u16 unk10;
    u16 unk12;
} Unk8003516C_Face;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad6;
    s16 rx;
    s16 ry;
    s16 rz;
    s16 padE;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 pad1C;
    s16 v0[4];
    s16 v1[4];
    s16 v2[4];
    s16 unk38;
    s16 unk3A;
    s16 unk3C;
    s16 pad3E;
    s16 unk40;
    s16 unk42;
    s16 unk44;
    s16 pad46;
    s16 unk48;
    s16 unk4A;
    s16 unk4C;
    u8 pad4E[0xA];
    s16 unk58;
    s16 unk5A;
    s16 unk5C;
    s16 pad5E;
    s16 unk60;
    s16 unk62;
    s16 unk64;
    s16 pad66;
    s16 unk68;
    s16 pad6A;
    s16 unk6C;
    u8 pad6E[0xA];
    s16 unk78[4];
    s16 unk80[4];
    u16 unk88;
    u16 unk8A;
    s16 unk8C;
    s16 unk8E;
    s16 unk90;
} Unk8003516C_Debris;

void func_8003516C(Unk8003516C *obj) {
    Unk8003516C_Debris *d;
    Unk8003516C_Faces *faces;
    Unk8003BA6C_Task *task;
    Unk8003516C_Face *f;
    s16 i;
    s16 found;
    s16 v;

    obj->faces.state = 9;
    faces = &obj->faces;
    if (obj->faces.left == 0 || obj->faces.timer != 0) {
        return;
    }
    task = createTask(func_800354B0, 1, 0x94);
    if (task == NULL) {
        return;
    }
    d = (Unk8003516C_Debris *)task->data;
    i = randRange(obj->faces.count);
    obj->faces.timer = 10;
    found = 0;
    obj->faces.left--;
    do {
        if (faces->used[i] != 0) {
            faces->used[i] = 0;
            found = 1;
        } else if (++i >= faces->count) {
            i = 0;
        }
    } while (!found);
    d->x = obj->x;
    d->y = obj->y;
    d->z = obj->z;
    d->rx = obj->rx;
    d->ry = obj->ry;
    d->rz = obj->rz;
    d->unk10 = obj->unk10;
    d->unk14 = obj->unk14;
    d->unk18 = obj->unk18;
    f = (Unk8003516C_Face *)(faces->data + 8);
    f += i;
    d->v0[0] = f->v[0]->vx;
    d->v0[1] = f->v[0]->vy;
    d->v0[2] = f->v[0]->vz;
    d->v1[0] = f->v[1]->vx;
    d->v1[1] = f->v[1]->vy;
    d->v1[2] = f->v[1]->vz;
    d->v2[0] = f->v[2]->vx;
    d->v2[1] = f->v[2]->vy;
    d->v2[2] = f->v[2]->vz;
    d->unk88 = f->unk10;
    d->unk8A = f->unk12;
    d->unk38 = d->unk40 = v = randRange(30) - 15;
    d->unk48 = -v;
    d->unk3C = d->unk44 = d->unk4C = randRange(30) - 15;
    d->unk3A = 20;
    d->unk42 = 20;
    d->unk4A = d->unk3A;
    if (d->unk38 < 0) {
        d->unk58 = d->unk60 = d->unk68 = 2;
    } else {
        d->unk58 = d->unk60 = d->unk68 = -2;
    }
    if (d->unk3C < 0) {
        d->unk5C = d->unk64 = d->unk6C = 2;
    } else {
        d->unk5C = d->unk64 = d->unk6C = -2;
    }
    d->unk62 = 0;
    d->unk5A = 0;
    d->unk8C = 10;
    d->unk8E = 600;
    for (i = 0; i < 3; i++) {
        d->unk78[i] = randRange(14) - 7;
        if (d->unk78[i] < 0) {
            d->unk80[i] = -1;
        } else {
            d->unk80[i] = 1;
        }
    }
    d->unk90 = 0;
}

typedef struct {
    SVECTOR pos;
    SVECTOR rot;
    VECTOR scale;
    SVECTOR v[3];
    SVECTOR vel[3];
    u8 pad50[8];
    SVECTOR acc[3];
    u8 pad70[8];
    s16 wob[3];
    u8 pad7E[2];
    s16 wobv[3];
    u8 pad86[2];
    u16 unk88;
    u16 unk8A;
    u8 pad8C[2];
    s16 timer;
    s16 state;
} Obj800354B0;

void func_800354B0(void) {
    Obj800354B0 *obj = (Obj800354B0 *)gCurTask->vals;
    Unk800354B0_Tri tri;
    s16 i;

    PushMatrix();
    LoadAverageShort12(&obj->pos, &gCameraPos, 0x1000, -0x1000, &D_800A349C);
    ApplyMatrix(&D_801C0B64, &D_800A349C, &D_801C1EC4);
    RotMatrix(&obj->rot, &D_801FB868);
    ScaleMatrix(&D_801FB868, &obj->scale);
    MulMatrix2(&D_801C0B64, &D_801FB868);
    SetRotMatrix(&D_801FB868);
    func_80070C9C(&D_801FB868, &D_801C1EC4);
    SetTransMatrix(&D_801FB868);
    tri.v0 = &obj->v[0];
    tri.v1 = &obj->v[1];
    tri.v2 = &obj->v[2];
    tri.unk10 = obj->unk88;
    tri.unk12 = obj->unk8A;
    D_8007FFB4(&tri);
    PopMatrix();

    if (obj->state != 1) {
        obj->v[0].vy -= obj->vel[0].vy;
        obj->v[1].vy -= obj->vel[1].vy;
        obj->v[2].vy -= obj->vel[2].vy;
        obj->v[0].vx -= obj->vel[0].vx;
        obj->v[0].vz -= obj->vel[0].vz;
        obj->v[1].vx -= obj->vel[1].vx;
        obj->v[1].vz -= obj->vel[1].vz;
        obj->v[2].vx -= obj->vel[2].vx;
        obj->v[2].vz -= obj->vel[2].vz;
        obj->v[0].vy += obj->wob[0];
        obj->v[1].vy += obj->wob[1];
        obj->v[2].vy += obj->wob[2];
        for (i = 0; i < 3; i++) {
            obj->vel[i].vx += obj->acc[i].vx;
            obj->vel[i].vz += obj->acc[i].vz;
            if (obj->vel[i].vx < -15) {
                obj->vel[i].vx = -15;
                obj->acc[i].vx = 2;
            } else if (obj->vel[i].vx > 15) {
                obj->vel[i].vx = 15;
                obj->acc[i].vx = -2;
            }
            if (obj->vel[i].vz < -15) {
                obj->vel[i].vz = -15;
                obj->acc[i].vz = 2;
            } else if (obj->vel[i].vz > 15) {
                obj->vel[i].vz = 15;
                obj->acc[i].vz = -2;
            }
        }
        if (obj->v[0].vy < 10) {
            obj->v[0].vy = 10;
            obj->vel[0].vx = 0;
            obj->vel[0].vz = 0;
            obj->acc[0].vx = 0;
            obj->acc[0].vz = 0;
        }
        if (obj->v[1].vy < 10) {
            obj->v[1].vy = 10;
            obj->vel[1].vx = 0;
            obj->vel[1].vz = 0;
            obj->acc[1].vx = 0;
            obj->acc[1].vz = 0;
        }
        if (obj->v[2].vy < 10) {
            obj->v[2].vy = 10;
            obj->vel[2].vx = 0;
            obj->vel[2].vz = 0;
            obj->acc[2].vx = 0;
            obj->acc[2].vz = 0;
        }
        for (i = 0; i < 3; i++) {
            obj->wob[i] += obj->wobv[i];
            if (obj->wob[i] < -7) {
                obj->wob[i] = -7;
                obj->wobv[i] = 1;
            } else if (obj->wob[i] > 7) {
                obj->wob[i] = 7;
                obj->wobv[i] = -1;
            }
        }
        if (obj->v[0].vy == 10 && obj->v[1].vy == obj->v[0].vy && obj->v[2].vy == obj->v[1].vy) {
            obj->timer = 10;
            obj->state = 1;
        }
    }
    if (--obj->timer == 0) {
        removeCurrentTask();
    }
}

typedef struct {
    Unk800358F0_Body a;
    Unk800358F0_Body b;
} Unk800358F0;

void func_800358F0(Unk800358F0 *obj, s16 type, s32 dir) {
    Unk800358F0_Tbl tbl = D_800A2A88;
    Unk800358F0_Parts *s;
    Unk800358F0_Body *b;
    s16 k;
    s16 r;
    s32 sn;
    s32 cs;

    s = &obj->a.sub;
    b = &obj->b;
    s->unk46 = 0;
    s->unk48 = 0;
    s->parts[0] = &s->part[0];
    s->parts[1] = &s->part[1];
    s->parts[2] = &s->part[2];
    s->parts[3] = &s->part[3];
    if (type == 0x62) {
        k = 3;
    } else {
        k = type - 0x3E;
    }
    s->type = k;
    b->pos.vx = obj->a.pos.vx;
    b->pos.vy = obj->a.pos.vy;
    b->pos.vz = obj->a.pos.vz;
    obj->a.rot.vx = b->rot.vx = 0;
    obj->a.rot.vy = b->rot.vy = dir << 9;
    obj->a.rot.vz = b->rot.vz = 0;
    obj->a.scale[0] = b->scale[0] = 0x3000;
    obj->a.scale[1] = b->scale[1] = 0x3000;
    obj->a.scale[2] = b->scale[2] = 0x3000;
    obj->a.unk20 = D_801D70F0[tbl.v[k]];
    b->unk20 = D_801D70F0[59];
    obj->a.unk7C.vx = b->unk7C.vx = obj->a.pos.vx;
    obj->a.unk7C.vy = b->unk7C.vy = obj->a.pos.vy;
    obj->a.unk7C.vz = b->unk7C.vz = obj->a.pos.vz;
    obj->a.unk84.vx = b->unk84.vx = obj->a.rot.vx;
    obj->a.unk84.vy = b->unk84.vy = obj->a.rot.vy;
    obj->a.unk84.vz = b->unk84.vz = obj->a.rot.vz;
    obj->a.unkA6 = b->unkA6 = 0;
    obj->a.unkA8 = b->unkA8 = 0;
    obj->a.unk94 = 0x180;
    obj->a.unk98 = 0x180;
    obj->a.unk9C = 0x460;
    b->unk94 = 0x180;
    b->unk98 = 0x100;
    b->unk9C = 0x180;
    b->unk7C.vy += obj->a.unk98;
    if (D_800A2FFC == 0) {
        D_800A301C++;
        D_800A3074++;
    }
    r = obj->a.rot.vy;
    sn = D_800854C0[r & 0xFFF];
    cs = D_800854C0[(r + 0x400) & 0xFFF];
    b->unk28 = 0xFFFF;
    b->unk7C.vx -= (sn * 128) >> 12;
    b->unk7C.vz -= (cs * 128) >> 12;
}

typedef struct {
    u8 pad0[0x44];
    s16 unk44;
    s16 unk46;
    s16 unk48;
    s16 unk4A;
} Sub80035B38;

void func_80035B38(void *arg0, void *arg1, Unk800584A4 *self) {
    Unk800584A4 *obj = &D_800A3564[self->unkA];
    Sub80035B38 *sub;
    Unk800584A4 *b;
    s32 params[6];
    Unk800358F0_Tbl ta = D_800A2A88;
    Unk800358F0_Tbl tb = D_800A2A90;
    SVECTOR sv;
    SVECTOR *pos;

    b = obj + 1;
    sub = (Sub80035B38 *)&obj->unk2C;
    if (obj->unk2A == 0) {
        return;
    }
    func_80032344((Unk80032344 *)obj, 1);
    if (obj->unkA6 < 0) {
        obj->unkA6 = 0;
    }
    if (b->unkA6 < 0) {
        b->unkA6 = 0;
    }
    switch (sub->unk48) {
    case 0:
    case 5:
    case 10:
        if (obj->unkA6 != 0 || b->unkA6 != 0) {
            sub->unk46 += obj->unkA6;
            sub->unk46 += b->unkA6;
            if (sub->unk46 >= 7) {
                sub->unk44 = 2;
                sub->unk48++;
            }
        }
        obj->unkA6 = 0;
        b->unkA6 = 0;
        func_80042538((Obj *)&obj->unk7C);
        func_80042538((Obj *)&b->unk7C);
        break;
    case 1:
    case 6:
    case 11:
        if (sub->unk44 != 0) {
            sub->unk44--;
        } else {
            sub->unk48++;
        }
        func_80042538((Obj *)&obj->unk7C);
        func_80042538((Obj *)&b->unk7C);
        break;
    case 2:
    case 7:
    case 12:
        (s16)randRange(0x40);
        func_8004ACD4((SVECTOR *)obj);
        params[0] = (s16)randRange(3) + 16;
        params[1] = func_80050974((SVECTOR *)obj, 0x3FFF);
        if (params[1] < 0x2800) {
            params[1] = 0x2800;
        }
        params[2] = func_800508F0((SVECTOR *)obj) * 4;
        params[3] = 0x400 - (s16)randRange(0x180);
        params[4] = 0;
        params[5] = 0;
        func_8004FB78(params);
        params[0] = 0x15;
        params[1] = func_80050974((SVECTOR *)obj, 0x3FFF);
        if (params[1] < 0x2800) {
            params[1] = 0x2800;
        }
        params[2] = func_800508F0((SVECTOR *)obj) * 4;
        params[3] = 0x200;
        params[4] = 0;
        params[5] = 0;
        func_8004FB78(params);
        (s16)randRange(0x40);
        sub->unk44 = 4;
        D_800A2A1A += 10;
        func_8003768C((SVECTOR *)obj, 0);
        func_80056ADC((SVECTOR *)obj, 0x1200);
        if (sub->unk48 == 2) {
            if ((s16)randRange(20) < 16) {
                func_8004F364((Vec3s *)obj, (s32)obj);
            } else {
                func_8004FA1C((SVECTOR *)obj);
            }
            obj->unk20 = D_801D70F0[tb.v[sub->unk4A]];
            func_8004DA48(obj, &obj->unk8, ta.v[sub->unk4A], 0, 0x40, 0, 0x1000, 0x20, 0);
            pos = (SVECTOR *)&obj->unk8;
            func_8004DA48(obj, pos, ta.v[sub->unk4A], 0, 0x80, 0, 0x1000, 0x18, 0);
            func_8004DA48(obj, pos, ta.v[sub->unk4A], 0, 0xC0, 0, 0x1000, 0x20, 0x200);
        } else if (sub->unk48 == 7) {
            obj->unk20 = D_801D723C[0];
            func_8004DA48(obj, &obj->unk8, tb.v[sub->unk4A], 0, 0x40, 0, 0x1000, 0x20, 0);
            func_8004DA48(obj, &obj->unk8, tb.v[sub->unk4A], 0, 0x80, 0, 0x1000, 0x18, 0);
            func_8004DA48(obj, &obj->unk8, tb.v[sub->unk4A], 0, 0xC0, 0, 0x1000, 0x20, 0x200);
        } else {
            func_8004DE24((Unk80032344 *)obj, 100);
            obj->unk2A = 0;
        }
        sub->unk48++;
        return;
    case 3:
    case 8:
    case 13:
        if (sub->unk44 == 0) {
            sub->unk44 = 20;
            sub->unk48++;
        } else {
            sub->unk44--;
        }
        return;
    case 4:
    case 9:
    case 14:
        obj->unkA6 = 0;
        b->unkA6 = 0;
        func_80042538((Obj *)&obj->unk7C);
        func_80042538((Obj *)&b->unk7C);
        if (sub->unk44 != 0) {
            sub->unk44--;
        } else {
            sub->unk46 = 0;
            sub->unk48++;
        }
        return;
    case 15:
        func_80042538((Obj *)&obj->unk7C);
        func_80042538((Obj *)&b->unk7C);
        break;
    }
}

void func_800360C8(Unk800360C8 *obj, s32 unused, s32 angle) {
    obj->unk2 = 0x480;
    obj->unk8 = 0;
    obj->unkA = angle << 9;
    obj->unkC = 0;
    obj->unk10 = 0x3000;
    obj->unk14 = 0x3000;
    obj->unk18 = 0x3000;
    obj->unk84 = 0;
    obj->unk86 = angle << 9;
    obj->unk88 = 0;
    obj->unkA6 = 0;
    obj->unkA8 = 0;
    obj->unk94 = 0x200;
    obj->unk98 = 0x400;
    obj->unk9C = 0x480;
    obj->unk7C = obj->unk0;
    obj->unk7E = obj->unk2;
    obj->unk80 = obj->unk4;
    obj->unk20 = D_801D7130.unk0;
    obj->unk74 = 0;
    obj->unk72 = 0;
}

typedef struct {
    u8 pad0[0x44];
    s16 timer;
    s16 count;
    s16 state;
} Unk8003614C_State;

void func_8003614C(void *arg0, void *arg1, Unk800584A4 *self) {
    Unk800584A4 *obj = &D_800A3564[self->unkA];
    Unk8003614C_State *st = (Unk8003614C_State *)&obj->unk2C;
    s32 params[6];

    if (obj->unk2A == 0) {
        return;
    }
    func_80032344((Unk80032344 *)obj, 1);
    if (obj->unkA6 < 0) {
        obj->unkA6 = 0;
    }
    switch (st->state) {
    case 0:
    case 5:
    case 10:
        if (obj->unkA6 != 0) {
            st->count += obj->unkA6;
            if (st->count >= 7) {
                st->timer = 2;
                st->state++;
            }
        }
        obj->unkA6 = 0;
        func_80042538((Obj *)&obj->unk7C);
        break;
    case 1:
    case 6:
    case 11:
        if (st->timer != 0) {
            st->timer--;
        } else {
            st->state++;
        }
        func_80042538((Obj *)&obj->unk7C);
        break;
    case 2:
    case 7:
    case 12:
        randRange(0x40);
        func_8004ACD4((SVECTOR *)obj);
        params[0] = (s16)randRange(3) + 16;
        params[1] = func_80050974((SVECTOR *)obj, 0x3FFF);
        if (params[1] < 0x2800) {
            params[1] = 0x2800;
        }
        params[2] = func_800508F0((SVECTOR *)obj) * 4;
        params[3] = 0x400 - (s16)randRange(0x180);
        params[4] = 0;
        params[5] = 0;
        func_8004FB78(params);
        params[0] = 0x15;
        params[1] = func_80050974((SVECTOR *)obj, 0x3FFF);
        if (params[1] < 0x2800) {
            params[1] = 0x2800;
        }
        params[2] = func_800508F0((SVECTOR *)obj) * 4;
        params[3] = 0x200;
        params[4] = 0;
        params[5] = 0;
        func_8004FB78(params);
        randRange(0x40);
        st->timer = 4;
        D_800A2A1A += 10;
        func_8003768C((SVECTOR *)obj, 0);
        func_80056ADC((SVECTOR *)obj, 0x1200);
        if (st->state == 2) {
            if ((s16)randRange(20) < 16) {
                func_8004F364((Vec3s *)obj, (s32)obj);
            } else {
                func_8004FA1C((SVECTOR *)obj);
            }
            obj->unk20 = D_801D7238;
            func_8004DA48(obj, &obj->unk8, 0x10, 0, 0x40, 0, 0x2000, 0x20, 0);
            func_8004DA48(obj, &obj->unk8, 0x10, 0, 0x80, 0, 0x2000, 0x18, 0);
            func_8004DA48(obj, &obj->unk8, 0x10, 0, 0xC0, 0, 0x2000, 0x20, 0x200);
        } else if (st->state == 7) {
            obj->unk20 = D_801D71D8;
            func_8004DA48(obj, &obj->unk8, 0x52, 0, 0x40, 0, 0x2000, 0x20, 0);
            func_8004DA48(obj, &obj->unk8, 0x52, 0, 0x80, 0, 0x2000, 0x18, 0);
            func_8004DA48(obj, &obj->unk8, 0x52, 0, 0xC0, 0, 0x2000, 0x20, 0x200);
        } else {
            func_8004DE24((Unk80032344 *)obj, 100);
            obj->unk2A = 0;
        }
        st->state++;
        return;
    case 3:
    case 8:
    case 13:
        if (st->timer == 0) {
            st->timer = 20;
            st->state++;
        } else {
            st->timer--;
        }
        return;
    case 4:
    case 9:
    case 14:
        obj->unkA6 = 0;
        func_80042538((Obj *)&obj->unk7C);
        if (st->timer != 0) {
            st->timer--;
        } else {
            st->count = 0;
            st->state++;
        }
        return;
    case 15:
        func_80042538((Obj *)&obj->unk7C);
        break;
    }
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 pad6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 padE;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 pad1C;
    s32 unk20;
} Unk80036918;

void func_800365C0(Unk80036918 *p, s16 type) {
    s16 idx;

    p->unk2 = 0x400;
    p->unk8 = 0;
    p->unkA = 0;
    p->unkC = 0;
    p->unk10 = 0x1000;
    p->unk14 = 0x1000;
    p->unk18 = 0x1000;
    idx = type - 7;
    p->unk0 = (p->unk0 & ~0x1FF) + 0x100;
    p->unk4 = (p->unk4 & ~0x1FF) + 0x100;
    if (idx < 92 || idx > 102) {
        idx = 0;
    }
    p->unk20 = D_801D70F0[idx];
}

void func_80036644(void *arg0, void *arg1, Unk800584A4 *self) {
    func_80032344((Unk80032344 *)&D_800A3564[self->unkA], 1);
}

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u8 pad6[0x1E];
    u16 col;
    u16 row;
} Unk80036688;

typedef struct {
    u16 h0;
    u16 h1;
    u16 h2;
    u16 h3;
    u16 f;
} Unk80036688_H;

void func_80036688(Unk80036688 *obj) {
    Unk80036688_H *cell;
    s16 col, row, h, i;
    s16 dh, n;
    GridCell *c;

    obj->x &= ~0x1FF;
    obj->z &= ~0x1FF;
    c = D_800A79F0.cells + D_800A79F0.w * obj->row;
    c += obj->col;
    c->unk4 = NULL;
    col = (obj->x >> 8) + D_800A79F0.x * 2;
    row = (obj->z >> 8) + D_800A79F0.z * 2;
    dh = 0x100;
    h = 0xE80;
    n = 6;
    for (i = 0; i < n; i++) {
        cell = (Unk80036688_H *)D_800A2F5C + (col + D_800A79F0.unkE * (row - 1));
        cell->h0 = cell->h3 = h;
        cell->h1 = cell->h2 = h + dh;
        cell = (Unk80036688_H *)D_800A2F5C + (col + D_800A79F0.unkE * row);
        cell->h0 = cell->h3 = h;
        cell->h1 = cell->h2 = h + dh;
        cell = (Unk80036688_H *)D_800A2F5C + (col + D_800A79F0.unkE * (row + 1));
        cell->h0 = cell->h3 = h;
        cell->h1 = cell->h2 = h + dh;
        col++;
        h += dh;
    }
    for (i = 0; i < 2; i++) {
        cell = (Unk80036688_H *)D_800A2F5C + (col + D_800A79F0.unkE * (row - 1));
        cell->h0 = cell->h3 = cell->h1 = cell->h2 = h;
        cell = (Unk80036688_H *)D_800A2F5C + (col + D_800A79F0.unkE * row);
        cell->h0 = cell->h3 = cell->h1 = cell->h2 = h;
        cell = (Unk80036688_H *)D_800A2F5C + (col + D_800A79F0.unkE * (row + 1));
        cell->h0 = cell->h3 = cell->h1 = cell->h2 = h;
        col++;
    }
}

void func_80036918(Unk80036918 *p, s16 type, s16 flag) {
    s16 idx;

    p->unk8 = 0;
    p->unkA = 0;
    p->unkC = 0;
    p->unk10 = 0x1000;
    p->unk14 = 0x1000;
    p->unk18 = 0x1000;
    idx = type - 19;
    p->unk0 = (p->unk0 & ~0x1FF) + 0x100;
    p->unk4 = (p->unk4 & ~0x1FF) + 0x100;
    if (idx < 92 || idx > 102) {
        idx = 0;
    }
    p->unk20 = D_801D70F0[idx];
    if (flag) {
        p->unk0 += 0x100;
    }
}

void func_800369B8(void *arg0, void *arg1, Unk800584A4 *self) {
    func_80032344((Unk80032344 *)&D_800A3564[self->unkA], 1);
}
