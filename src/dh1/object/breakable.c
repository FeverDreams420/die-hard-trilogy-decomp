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
#include "dh1/level/collision.h"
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
    u8 *model;
} gModel16;
extern u8 *gModel58;
void fallingPanelTask(void);
void fallingFaceTask();

DVECTOR gBrokenPanelUvs[8][4] = {
    {{0, 0}, {16, 0}, {0, 8}, {16, 8}},
    {{16, 0}, {31, 0}, {16, 8}, {31, 8}},
    {{0, 8}, {16, 8}, {0, 16}, {16, 16}},
    {{16, 8}, {31, 8}, {16, 16}, {31, 16}},
    {{0, 16}, {16, 16}, {0, 24}, {16, 24}},
    {{16, 16}, {31, 16}, {16, 24}, {31, 24}},
    {{0, 24}, {16, 24}, {0, 31}, {16, 31}},
    {{16, 24}, {31, 24}, {16, 31}, {31, 31}},
};

DVECTOR gBrokenPanelVerts[8][4] = {
    {{-10, 16}, {0, 16}, {-16, 14}, {3, 12}},
    {{8, 16}, {16, 13}, {0, 14}, {3, 12}},
    {{-11, 12}, {0, 11}, {-16, 9}, {7, 8}},
    {{0, 11}, {14, 12}, {2, 8}, {16, 9}},
    {{-16, 7}, {-4, 8}, {-16, 6}, {0, 4}},
    {{0, 7}, {9, 8}, {3, 4}, {16, 5}},
    {{-14, 4}, {-5, 4}, {-16, 0}, {0, 1}},
    {{0, 3}, {16, 4}, {0, 2}, {14, 0}},
};

extern PackedTex *gTexInfo;

/* A panel that tips over and breaks into eight quads on the floor. */
typedef struct {
    SVECTOR pos;
    SVECTOR rot;
    SVECTOR v[32];
    SVECTOR vel[32];
    SVECTOR puff[8];
    SVECTOR boxPos;
    SVECTOR boxRot;
    u8 pad260[8];
    s32 boxSize[3];
    u8 pad274[0x14];
    s16 slide[32];
    s16 puffLight[8];
    s16 puffSpeed[8];
    s16 shown[8];
    u8 uv[32][2];
    s16 timer;
    s16 alongX;
    s16 dirZ;
    s16 alongZ;
    s16 dirX;
    u16 tex;
    s16 clut;
    s16 tipSpeed;
    s16 drag;
    s16 state; /* 1 tips over, 2 broken */
    s16 stepX;
    s16 stepY;
    s16 stepZ;
} FallingPanel;

void breakWallPanel(LevelObject *obj, SVECTOR *push) {
    struct Task *task;
    FallingPanel *d;
    TexInfo *tex;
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

    if (obj->active == 0) {
        return;
    }
    task = createTask(fallingPanelTask, 1, 0x354);
    if (task == NULL) {
        return;
    }
    obj->active = 0;
    obj->box.damage = 0;
    vofs = 0;
    life = 30;
    d = (FallingPanel *)task->vals;
    d->state = 1;
    x0 = obj->part.panel.corner[3].vx;
    z0 = obj->part.panel.corner[3].vz;
    x1 = obj->part.panel.corner[2].vx;
    y = obj->part.panel.corner[3].vy - obj->part.panel.corner[0].vy;
    rowh = y >> 2;
    z1 = obj->part.panel.corner[2].vz;
    d->stepY = y >> 4;
    base = (s32)gTexInfo;
    cx = (x0 + x1) / 2;
    cz = (z0 + z1) / 2;
    d->pos.vx = cx;
    d->pos.vy = obj->pos.vy;
    d->pos.vz = cz;
    d->rot.vx = 0;
    d->rot.vy = 0;
    d->rot.vz = 0;
    d->tex = obj->part.panel.tex;
    d->clut = obj->part.panel.clut;
    x0 -= cx;
    z0 -= cz;
    vstep = 8;
    d->tipSpeed = 4;
    tex = (TexInfo *)(d->tex + base);
    u0 = tex->u0;
    v0 = tex->v0;
    x1 -= cx;
    z1 -= cz;
    r0 = (s16)randRange(10) + 30;
    r1 = (s16)randRange(10) + 30;
    if (x0 != x1) {
        d->alongX = -1;
        d->alongZ = 0;
        if (push->vz >= 0) {
            d->dirZ = 1;
        } else {
            d->dirZ = -1;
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
        d->alongX = 0;
        d->alongZ = -1;
        if (push->vx < 0) {
            d->dirX = 1;
        } else {
            d->dirX = -1;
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
    d->drag = 0x1000;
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
            d->slide[j] = r0 + (s16)randRange(20);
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
    d->stepX = ABS(x0) >> 4;
    d->stepZ = ABS(z0) >> 4;
    for (i = 0; i < 8; i++) {
        d->puffLight[i] = 0;
        d->shown[i] = 1;
        d->puffSpeed[i] = (s16)randRange(9 - i) + 6;
    }
    d->timer = 120;
    d->boxPos.vx = obj->box.x;
    d->boxPos.vy = obj->box.y;
    d->boxPos.vz = obj->box.z;
    d->boxRot.vx = obj->box.rot.vx;
    d->boxRot.vy = obj->box.rot.vy;
    d->boxRot.vz = obj->box.rot.vz;
    d->boxSize[0] = obj->box.w;
    d->boxSize[1] = obj->box.h;
    d->boxSize[2] = obj->box.d;
}

extern DVECTOR gBrokenPanelUvs[8][4];
extern DVECTOR gBrokenPanelVerts[8][4];
int abs(int);

void fallingPanelTask(void) {
    FallingPanel *d = (FallingPanel *)gCurTask->vals;
    VECTOR out;
    s16 sxy[2];
    s32 sound[6];
    POLY_FT4 *p;
    PackedTex *tex;
    PackedTex *base;
    u32 *ot;
    s16 i;
    s16 hit;
    s32 a, b;
    s16 sum;
    s16 c;
    s16 size, ofs;
    u8 u, v;
    s16 k;

    if (--d->timer < 0) {
        removeCurrentTask();
        return;
    }
    d->tipSpeed += 2;
    if (d->state == 1) {
        hit = 0;
        if (d->alongX != 0) {
            if (d->dirZ == 1) {
                d->rot.vx += d->tipSpeed;
                if (d->rot.vx > 0x400) {
                    d->rot.vx = 0x400;
                    hit = -1;
                }
            } else {
                d->rot.vx -= d->tipSpeed;
                if (d->rot.vx < -0x400) {
                    d->rot.vx = -0x400;
                    hit = -1;
                }
            }
            if (hit) {
                d->state++;
                sound[0] = 0x1B;
                sound[1] = getSoundVolume((SVECTOR *)d, 0x2000);
                sound[2] = getSoundPan((SVECTOR *)d) * 4;
                sound[3] = 0x400;
                sound[4] = 0;
                sound[5] = 0;
                playSound(sound);
                addNoise((SVECTOR *)d, 0x200);
                for (i = 0; i < 32; i += 4) {
                    d->v[i].vx = gBrokenPanelVerts[i >> 2][0].vx * d->stepX;
                    d->v[i + 1].vx = gBrokenPanelVerts[i >> 2][1].vx * d->stepX;
                    d->v[i + 2].vx = gBrokenPanelVerts[i >> 2][2].vx * d->stepX;
                    d->v[i + 3].vx = gBrokenPanelVerts[i >> 2][3].vx * d->stepX;
                }
            }
        } else {
            if (d->dirX == 1) {
                d->rot.vz += d->tipSpeed;
                if (d->rot.vz > 0x400) {
                    d->rot.vz = 0x400;
                    hit = -1;
                }
            } else {
                d->rot.vz -= d->tipSpeed;
                if (d->rot.vz < -0x400) {
                    d->rot.vz = -0x400;
                    hit = -1;
                }
            }
            if (hit) {
                d->state++;
                sound[0] = 0x1B;
                sound[1] = getSoundVolume((SVECTOR *)d, 0x2000);
                sound[2] = getSoundPan((SVECTOR *)d) * 4;
                sound[3] = 0x400;
                sound[4] = 0;
                sound[5] = 0;
                playSound(sound);
                for (i = 0; i < 32; i += 4) {
                    d->v[i].vz = gBrokenPanelVerts[i >> 2][0].vx * d->stepZ;
                    d->v[i + 1].vz = gBrokenPanelVerts[i >> 2][1].vx * d->stepZ;
                    d->v[i + 2].vz = gBrokenPanelVerts[i >> 2][2].vx * d->stepZ;
                    d->v[i + 3].vz = gBrokenPanelVerts[i >> 2][3].vx * d->stepZ;
                }
            }
        }
        if (d->state == 2) {
            u = d->uv[0][0];
            v = d->uv[0][1];
            for (i = 0; i < 32; i += 4) {
                d->v[i].vy = gBrokenPanelVerts[i >> 2][0].vy * d->stepY;
                d->v[i + 1].vy = gBrokenPanelVerts[i >> 2][1].vy * d->stepY;
                d->v[i + 2].vy = gBrokenPanelVerts[i >> 2][2].vy * d->stepY;
                d->v[i + 3].vy = gBrokenPanelVerts[i >> 2][3].vy * d->stepY;
                d->uv[i][0] = u + gBrokenPanelUvs[i >> 2][0].vx;
                d->uv[i][1] = v + gBrokenPanelUvs[i >> 2][0].vy;
                d->uv[i + 1][0] = u + gBrokenPanelUvs[i >> 2][1].vx;
                d->uv[i + 1][1] = v + gBrokenPanelUvs[i >> 2][1].vy;
                d->uv[i + 2][0] = u + gBrokenPanelUvs[i >> 2][2].vx;
                d->uv[i + 2][1] = v + gBrokenPanelUvs[i >> 2][2].vy;
                d->uv[i + 3][0] = u + gBrokenPanelUvs[i >> 2][3].vx;
                d->uv[i + 3][1] = v + gBrokenPanelUvs[i >> 2][3].vy;
                d->puffLight[i >> 2] = 1;
            }
        }
    }
    PushMatrix();
    LoadAverageShort12((SVECTOR *)d, &gCameraPos, 0x1000, -0x1000, &gRelPos);
    ApplyMatrix(&gViewMatrix, &gRelPos, &gTempVec);
    RotMatrix(&d->rot, &gTempMatrix);
    ApplyMatrix(&gTempMatrix, &d->v[1], &out);
    MulMatrix2(&gViewMatrix, &gTempMatrix);
    SetRotMatrix(&gTempMatrix);
    TransMatrix(&gTempMatrix, &gTempVec);
    SetTransMatrix(&gTempMatrix);
    if (d->state == 1) {
        a = abs(d->rot.vx);
        b = abs(d->rot.vz);
        sum = a + b;
        if (sum < 0x300) {
            gTempPos.vx = out.vx + d->pos.vx;
            if (sum < 0x100) {
                gTempPos.vy = d->pos.vy - (0x100 - (a + b)) * 4;
            } else {
                gTempPos.vy = d->pos.vy;
            }
            gTempPos.vz = out.vz + d->pos.vz;
            addBlastCell(&gTempPos, 0, 0, 4);
        }
    }
    p = gNextPrim;
    for (i = 0; i < 32; i += 4) {
        if (d->shown[i >> 2] == 0) {
            continue;
        }
        gOtz = RotTransPers4(&d->v[i], &d->v[i + 1], &d->v[i + 2], &d->v[i + 3],
                                   (s32 *)&p->x0, (s32 *)&p->x1, (s32 *)&p->x2, (s32 *)&p->x3,
                                   &gGteP, &gGteFlag);
        gOtz = gteMaxSz4();
        if (gOtz < 8 || gOtz >= 0x9FF) {
            continue;
        }
        tex = (PackedTex *)((u32)d->tex + (u32)gTexInfo);
        *(u32 *)&p->u1 = *(u32 *)&tex->uv1;
        p->u0 = d->uv[i][0];
        p->v0 = d->uv[i][1];
        p->u1 = d->uv[i + 1][0];
        p->v1 = d->uv[i + 1][1];
        p->u2 = d->uv[i + 2][0];
        p->v2 = d->uv[i + 2][1];
        p->u3 = d->uv[i + 3][0];
        p->v3 = d->uv[i + 3][1];
        p->clut = tex->cluts[d->clut >> 8];
        if (gOtz > gFogStart) {
            c = (0x100 - (gOtz - gFogStart)) >> 1;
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
            ot = gCurOt + gOtz;
            if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                AddPrim(ot, p);
            }
            p++;
        }
    }
    for (i = 0; i < 8; i++) {
        if (d->puffLight[i] <= 0x80) {
            continue;
        }
        gOtz = RotTransPers(&d->puff[i], (s32 *)sxy, &gGteP, &gGteFlag) >> 1;
        if (gOtz < 8 || gOtz >= 0x9FF) {
            continue;
        }
        base = gTexInfo;
        *(u16 *)&p->u0 = base[TEX_PUFF].uv0;
        *(u32 *)&p->u1 = *(u32 *)&base[TEX_PUFF].uv5;
        *(u16 *)&p->u2 = base[TEX_PUFF].uv2;
        *(u16 *)&p->u3 = base[TEX_PUFF].uv3;
        p->clut = base[TEX_PUFF].cluts[3];
        size = (d->puffLight[i] - 0x80) >> 1;
        ofs = 0x28 - (size >> 1);
        p->x0 = sxy[0] - ofs + (gWobble[i] >> 4);
        p->y0 = sxy[1] - ofs + (gWobble[i + 1] >> 4);
        p->x1 = sxy[0] + ofs + (gWobble[i + 2] >> 4);
        p->y1 = sxy[1] - ofs + (gWobble[i + 3] >> 4);
        p->x2 = sxy[0] - ofs + (gWobble[i + 4] >> 4);
        p->y2 = sxy[1] + ofs + (gWobble[i + 5] >> 4);
        p->x3 = sxy[0] + ofs + (gWobble[i + 6] >> 4);
        p->y3 = sxy[1] + ofs + (gWobble[i + 7] >> 4);
        p->r0 = size;
        p->g0 = size;
        p->b0 = size;
        setlen(p, 9);
        setcode(p, 0x2E);
        ot = gCurOt + gOtz;
        if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
            AddPrim(ot, p);
        }
        p++;
    }
    gNextPrim = p;
    PopMatrix();
    if (d->state == 1) {
        return;
    }
    for (i = 0; i < 32; i++) {
        if (d->shown[i >> 2] == 0) {
            continue;
        }
        LoadAverageShort12(&d->v[i], &d->vel[i], 0x1000, d->drag, &d->v[i]);
        hit = 0;
        if (d->alongX != -1) {
            if (d->dirX == 1) {
                d->v[i].vx += d->slide[i];
                if (d->v[i].vx < 0) {
                    d->v[i].vx = 0;
                    hit = -1;
                }
            } else {
                d->v[i].vx -= d->slide[i];
                if (d->v[i].vx > 0) {
                    d->v[i].vx = 0;
                    hit = -1;
                }
            }
        } else {
            if (d->dirZ == 1) {
                d->v[i].vz -= d->slide[i];
                if (d->v[i].vz > 0) {
                    d->v[i].vz = 0;
                    hit = -1;
                }
            } else {
                d->v[i].vz += d->slide[i];
                if (d->v[i].vz < 0) {
                    d->v[i].vz = 0;
                    hit = -1;
                }
            }
        }
        if (hit) {
            d->slide[i] = -d->slide[i] / 2;
            if (d->slide[i] < 3) {
                d->shown[i >> 2] = 0;
            }
        }
        d->slide[i] -= 5;
    }
    for (i = 0; i < 8; i++) {
        if (d->puffLight[i] == 1) {
            k = i << 2;
            d->puff[i].vx = (d->v[k].vx + d->v[k + 1].vx + d->v[k + 2].vx + d->v[k + 3].vx) / 4;
            d->puff[i].vy = (d->v[k].vy + d->v[k + 1].vy + d->v[k + 2].vy + d->v[k + 3].vy) / 4;
            d->puff[i].vz = (d->v[k].vz + d->v[k + 1].vz + d->v[k + 2].vz + d->v[k + 3].vz) / 4;
            d->puffLight[i] = (s16)randRange(7) * 4 + 0xE0;
        }
        if (d->puffLight[i] != 0) {
            d->puff[i].vy += 3;
            if (d->alongX != 0) {
                d->puff[i].vz -= d->puffSpeed[i] * d->dirZ;
            } else {
                d->puff[i].vx += d->puffSpeed[i] * d->dirX;
            }
            d->puffLight[i]--;
        }
    }
    d->drag -= 0x80;
    if (d->drag < 0) {
        d->drag = 0;
    }
}

/* A face shed by an object, floating down. */
typedef struct {
    SVECTOR pos;
    SVECTOR rot;
    VECTOR scale;
    SVECTOR v[3];
    SVECTOR vel[3];
    u8 pad50[8];
    SVECTOR acc[3];
    u8 pad70[8];
    s16 wobble[4];
    s16 wobbleStep[4];
    u16 tex;
    u16 flags;
    s16 unk8C; /* only set to 10 */
    s16 timer;
    s16 state; /* 1 landed */
} FallingFace;

void shedFace(LevelObject *obj) {
    FallingFace *d;
    ShedFaces *faces;
    struct Task *task;
    ModelFace *f;
    s16 i;
    s16 found;
    s16 v;

    obj->part.shed.shake = 9;
    faces = &obj->part.shed;
    if (obj->part.shed.left == 0 || obj->part.shed.timer != 0) {
        return;
    }
    task = createTask(fallingFaceTask, 1, 0x94);
    if (task == NULL) {
        return;
    }
    d = (FallingFace *)task->vals;
    i = randRange(obj->part.shed.count);
    obj->part.shed.timer = 10;
    found = 0;
    obj->part.shed.left--;
    do {
        if (faces->used[i] != 0) {
            faces->used[i] = 0;
            found = 1;
        } else if (++i >= faces->count) {
            i = 0;
        }
    } while (!found);
    d->pos.vx = obj->pos.vx;
    d->pos.vy = obj->pos.vy;
    d->pos.vz = obj->pos.vz;
    d->rot.vx = obj->rot.vx;
    d->rot.vy = obj->rot.vy;
    d->rot.vz = obj->rot.vz;
    d->scale.vx = obj->scale.vx;
    d->scale.vy = obj->scale.vy;
    d->scale.vz = obj->scale.vz;
    f = ((Model *)faces->model)->faces;
    f += i;
    d->v[0].vx = f->v[0]->vx;
    d->v[0].vy = f->v[0]->vy;
    d->v[0].vz = f->v[0]->vz;
    d->v[1].vx = f->v[1]->vx;
    d->v[1].vy = f->v[1]->vy;
    d->v[1].vz = f->v[1]->vz;
    d->v[2].vx = f->v[2]->vx;
    d->v[2].vy = f->v[2]->vy;
    d->v[2].vz = f->v[2]->vz;
    d->tex = f->tex;
    d->flags = f->flags;
    d->vel[0].vx = d->vel[1].vx = v = randRange(30) - 15;
    d->vel[2].vx = -v;
    d->vel[0].vz = d->vel[1].vz = d->vel[2].vz = randRange(30) - 15;
    d->vel[0].vy = 20;
    d->vel[1].vy = 20;
    d->vel[2].vy = d->vel[0].vy;
    if (d->vel[0].vx < 0) {
        d->acc[0].vx = d->acc[1].vx = d->acc[2].vx = 2;
    } else {
        d->acc[0].vx = d->acc[1].vx = d->acc[2].vx = -2;
    }
    if (d->vel[0].vz < 0) {
        d->acc[0].vz = d->acc[1].vz = d->acc[2].vz = 2;
    } else {
        d->acc[0].vz = d->acc[1].vz = d->acc[2].vz = -2;
    }
    d->acc[1].vy = 0;
    d->acc[0].vy = 0;
    d->unk8C = 10;
    d->timer = 600;
    for (i = 0; i < 3; i++) {
        d->wobble[i] = randRange(14) - 7;
        if (d->wobble[i] < 0) {
            d->wobbleStep[i] = -1;
        } else {
            d->wobbleStep[i] = 1;
        }
    }
    d->state = 0;
}

void fallingFaceTask(void) {
    FallingFace *obj = (FallingFace *)gCurTask->vals;
    ModelFace tri;
    s16 i;

    PushMatrix();
    LoadAverageShort12(&obj->pos, &gCameraPos, 0x1000, -0x1000, &gRelPos);
    ApplyMatrix(&gViewMatrix, &gRelPos, &gTempVec);
    RotMatrix(&obj->rot, &gTempMatrix);
    ScaleMatrix(&gTempMatrix, &obj->scale);
    MulMatrix2(&gViewMatrix, &gTempMatrix);
    SetRotMatrix(&gTempMatrix);
    TransMatrix(&gTempMatrix, &gTempVec);
    SetTransMatrix(&gTempMatrix);
    tri.v[0] = &obj->v[0];
    tri.v[1] = &obj->v[1];
    tri.v[2] = &obj->v[2];
    tri.tex = obj->tex;
    tri.flags = obj->flags;
    gFarFaceFuncs[6](&tri);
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
        obj->v[0].vy += obj->wobble[0];
        obj->v[1].vy += obj->wobble[1];
        obj->v[2].vy += obj->wobble[2];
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
            obj->wobble[i] += obj->wobbleStep[i];
            if (obj->wobble[i] < -7) {
                obj->wobble[i] = -7;
                obj->wobbleStep[i] = 1;
            } else if (obj->wobble[i] > 7) {
                obj->wobble[i] = 7;
                obj->wobbleStep[i] = -1;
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

void initExplosive(LevelObject *obj, s16 type, s32 dir) {
    PairOffsets tbl = gExplosiveModels;
    Explosive *s;
    LevelObject *b;
    s16 k;
    s16 r;
    s32 sn;
    s32 cs;

    s = &obj->part.explosive;
    b = obj + 1;
    s->damage = 0;
    s->state = 0;
    s->v[0] = &s->part[0];
    s->v[1] = &s->part[1];
    s->v[2] = &s->part[2];
    s->v[3] = &s->part[3];
    if (type == 0x62) {
        k = 3;
    } else {
        k = type - 0x3E;
    }
    s->type = k;
    b->pos.vx = obj->pos.vx;
    b->pos.vy = obj->pos.vy;
    b->pos.vz = obj->pos.vz;
    obj->rot.vx = b->rot.vx = 0;
    obj->rot.vy = b->rot.vy = dir << 9;
    obj->rot.vz = b->rot.vz = 0;
    obj->scale.vx = b->scale.vx = 0x3000;
    obj->scale.vy = b->scale.vy = 0x3000;
    obj->scale.vz = b->scale.vz = 0x3000;
    obj->model = gModels[tbl.v[k]];
    b->model = gModels[59];
    obj->box.x = b->box.x = obj->pos.vx;
    obj->box.y = b->box.y = obj->pos.vy;
    obj->box.z = b->box.z = obj->pos.vz;
    obj->box.rot.vx = b->box.rot.vx = obj->rot.vx;
    obj->box.rot.vy = b->box.rot.vy = obj->rot.vy;
    obj->box.rot.vz = b->box.rot.vz = obj->rot.vz;
    obj->box.damage = b->box.damage = 0;
    obj->box.hit = b->box.hit = 0;
    obj->box.w = 0x180;
    obj->box.h = 0x180;
    obj->box.d = 0x460;
    b->box.w = 0x180;
    b->box.h = 0x100;
    b->box.d = 0x180;
    b->box.y += obj->box.h;
    if (gReuseLevel == 0) {
        gLevelObjectIndex++;
        gLevelObjectCount++;
    }
    r = obj->rot.vy;
    sn = gSinTable[r & 0xFFF];
    cs = gSinTable[(r + 0x400) & 0xFFF];
    b->type = 0xFFFF;
    b->box.x -= (sn * 128) >> 12;
    b->box.z -= (cs * 128) >> 12;
}

void updateExplosive(s32 cellX, s32 cellZ, GridCell *self) {
    LevelObject *obj = &gLevelObjects[self->object];
    Explosive *sub;
    LevelObject *b;
    s32 params[6];
    PairOffsets ta = gExplosiveModels;
    PairOffsets tb = gExplosiveWrecks;
    SVECTOR sv;
    SVECTOR *pos;

    b = obj + 1;
    sub = &obj->part.explosive;
    if (obj->active == 0) {
        return;
    }
    drawModel((ModelInst *)obj, 1);
    if (obj->box.damage < 0) {
        obj->box.damage = 0;
    }
    if (b->box.damage < 0) {
        b->box.damage = 0;
    }
    switch (sub->state) {
    case 0:
    case 5:
    case 10:
        if (obj->box.damage != 0 || b->box.damage != 0) {
            sub->damage += obj->box.damage;
            sub->damage += b->box.damage;
            if (sub->damage >= 7) {
                sub->timer = 2;
                sub->state++;
            }
        }
        obj->box.damage = 0;
        b->box.damage = 0;
        addDynamicCollider(&obj->box);
        addDynamicCollider(&b->box);
        break;
    case 1:
    case 6:
    case 11:
        if (sub->timer != 0) {
            sub->timer--;
        } else {
            sub->state++;
        }
        addDynamicCollider(&obj->box);
        addDynamicCollider(&b->box);
        break;
    case 2:
    case 7:
    case 12:
        (s16)randRange(0x40);
        createExplosion((SVECTOR *)obj);
        params[0] = (s16)randRange(3) + 16;
        params[1] = getSoundVolume((SVECTOR *)obj, 0x3FFF);
        if (params[1] < 0x2800) {
            params[1] = 0x2800;
        }
        params[2] = getSoundPan((SVECTOR *)obj) * 4;
        params[3] = 0x400 - (s16)randRange(0x180);
        params[4] = 0;
        params[5] = 0;
        playSound(params);
        params[0] = 0x15;
        params[1] = getSoundVolume((SVECTOR *)obj, 0x3FFF);
        if (params[1] < 0x2800) {
            params[1] = 0x2800;
        }
        params[2] = getSoundPan((SVECTOR *)obj) * 4;
        params[3] = 0x200;
        params[4] = 0;
        params[5] = 0;
        playSound(params);
        (s16)randRange(0x40);
        sub->timer = 4;
        gCameraShake += 10;
        createBlast((SVECTOR *)obj, 0);
        addNoise((SVECTOR *)obj, 0x1200);
        if (sub->state == 2) {
            if ((s16)randRange(20) < 16) {
                createFire((SVECTOR *)obj, obj);
            } else {
                createPlume((SVECTOR *)obj);
            }
            obj->model = gModels[tb.v[sub->type]];
            createDebris(obj, &obj->rot.vx, ta.v[sub->type], 0, 0x40, 0, 0x1000, 0x20, 0);
            pos = &obj->rot;
            createDebris(obj, pos, ta.v[sub->type], 0, 0x80, 0, 0x1000, 0x18, 0);
            createDebris(obj, pos, ta.v[sub->type], 0, 0xC0, 0, 0x1000, 0x20, 0x200);
        } else if (sub->state == 7) {
            obj->model = gMuzzleFlashModels[0];
            createDebris(obj, &obj->rot.vx, tb.v[sub->type], 0, 0x40, 0, 0x1000, 0x20, 0);
            createDebris(obj, &obj->rot.vx, tb.v[sub->type], 0, 0x80, 0, 0x1000, 0x18, 0);
            createDebris(obj, &obj->rot.vx, tb.v[sub->type], 0, 0xC0, 0, 0x1000, 0x20, 0x200);
        } else {
            shatterModel((ModelInst *)obj, 100);
            obj->active = 0;
        }
        sub->state++;
        return;
    case 3:
    case 8:
    case 13:
        if (sub->timer == 0) {
            sub->timer = 20;
            sub->state++;
        } else {
            sub->timer--;
        }
        return;
    case 4:
    case 9:
    case 14:
        obj->box.damage = 0;
        b->box.damage = 0;
        addDynamicCollider(&obj->box);
        addDynamicCollider(&b->box);
        if (sub->timer != 0) {
            sub->timer--;
        } else {
            sub->damage = 0;
            sub->state++;
        }
        return;
    case 15:
        addDynamicCollider(&obj->box);
        addDynamicCollider(&b->box);
        break;
    }
}

void initBigExplosive(LevelObject *obj, s32 unused, s32 angle) {
    obj->pos.vy = 0x480;
    obj->rot.vx = 0;
    obj->rot.vy = angle << 9;
    obj->rot.vz = 0;
    obj->scale.vx = 0x3000;
    obj->scale.vy = 0x3000;
    obj->scale.vz = 0x3000;
    obj->box.rot.vx = 0;
    obj->box.rot.vy = angle << 9;
    obj->box.rot.vz = 0;
    obj->box.damage = 0;
    obj->box.hit = 0;
    obj->box.w = 0x200;
    obj->box.h = 0x400;
    obj->box.d = 0x480;
    obj->box.x = obj->pos.vx;
    obj->box.y = obj->pos.vy;
    obj->box.z = obj->pos.vz;
    obj->model = gModel16.model;
    obj->part.explosive.state = 0;
    obj->part.explosive.damage = 0;
}

void updateBigExplosive(s32 cellX, s32 cellZ, GridCell *self) {
    LevelObject *obj = &gLevelObjects[self->object];
    Explosive *st = &obj->part.explosive;
    s32 params[6];

    if (obj->active == 0) {
        return;
    }
    drawModel((ModelInst *)obj, 1);
    if (obj->box.damage < 0) {
        obj->box.damage = 0;
    }
    switch (st->state) {
    case 0:
    case 5:
    case 10:
        if (obj->box.damage != 0) {
            st->damage += obj->box.damage;
            if (st->damage >= 7) {
                st->timer = 2;
                st->state++;
            }
        }
        obj->box.damage = 0;
        addDynamicCollider(&obj->box);
        break;
    case 1:
    case 6:
    case 11:
        if (st->timer != 0) {
            st->timer--;
        } else {
            st->state++;
        }
        addDynamicCollider(&obj->box);
        break;
    case 2:
    case 7:
    case 12:
        randRange(0x40);
        createExplosion((SVECTOR *)obj);
        params[0] = (s16)randRange(3) + 16;
        params[1] = getSoundVolume((SVECTOR *)obj, 0x3FFF);
        if (params[1] < 0x2800) {
            params[1] = 0x2800;
        }
        params[2] = getSoundPan((SVECTOR *)obj) * 4;
        params[3] = 0x400 - (s16)randRange(0x180);
        params[4] = 0;
        params[5] = 0;
        playSound(params);
        params[0] = 0x15;
        params[1] = getSoundVolume((SVECTOR *)obj, 0x3FFF);
        if (params[1] < 0x2800) {
            params[1] = 0x2800;
        }
        params[2] = getSoundPan((SVECTOR *)obj) * 4;
        params[3] = 0x200;
        params[4] = 0;
        params[5] = 0;
        playSound(params);
        randRange(0x40);
        st->timer = 4;
        gCameraShake += 10;
        createBlast((SVECTOR *)obj, 0);
        addNoise((SVECTOR *)obj, 0x1200);
        if (st->state == 2) {
            if ((s16)randRange(20) < 16) {
                createFire((SVECTOR *)obj, obj);
            } else {
                createPlume((SVECTOR *)obj);
            }
            obj->model = gModel82;
            createDebris(obj, &obj->rot.vx, 0x10, 0, 0x40, 0, 0x2000, 0x20, 0);
            createDebris(obj, &obj->rot.vx, 0x10, 0, 0x80, 0, 0x2000, 0x18, 0);
            createDebris(obj, &obj->rot.vx, 0x10, 0, 0xC0, 0, 0x2000, 0x20, 0x200);
        } else if (st->state == 7) {
            obj->model = gModel58;
            createDebris(obj, &obj->rot.vx, 0x52, 0, 0x40, 0, 0x2000, 0x20, 0);
            createDebris(obj, &obj->rot.vx, 0x52, 0, 0x80, 0, 0x2000, 0x18, 0);
            createDebris(obj, &obj->rot.vx, 0x52, 0, 0xC0, 0, 0x2000, 0x20, 0x200);
        } else {
            shatterModel((ModelInst *)obj, 100);
            obj->active = 0;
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
        obj->box.damage = 0;
        addDynamicCollider(&obj->box);
        if (st->timer != 0) {
            st->timer--;
        } else {
            st->damage = 0;
            st->state++;
        }
        return;
    case 15:
        addDynamicCollider(&obj->box);
        break;
    }
}

void initProp(LevelObject *p, s16 type) {
    s16 idx;

    p->pos.vy = 0x400;
    p->rot.vx = 0;
    p->rot.vy = 0;
    p->rot.vz = 0;
    p->scale.vx = 0x1000;
    p->scale.vy = 0x1000;
    p->scale.vz = 0x1000;
    idx = type - 7;
    p->pos.vx = (p->pos.vx & ~0x1FF) + 0x100;
    p->pos.vz = (p->pos.vz & ~0x1FF) + 0x100;
    if (idx < 92 || idx > 102) {
        idx = 0;
    }
    p->model = gModels[idx];
}

void drawProp(s32 cellX, s32 cellZ, GridCell *self) {
    drawModel((ModelInst *)&gLevelObjects[self->object], 1);
}

typedef struct {
    u16 h0;
    u16 h1;
    u16 h2;
    u16 h3;
    u16 f;
} HeightCell;

void initStairs(LevelObject *obj) {
    HeightCell *cell;
    s16 col, row, h, i;
    s16 dh, n;
    GridCell *c;

    obj->pos.vx &= ~0x1FF;
    obj->pos.vz &= ~0x1FF;
    c = gGrid.cells + gGrid.w * (u16)obj->row;
    c += (u16)obj->col;
    c->handler = NULL;
    col = (obj->pos.vx >> 8) + gGrid.x * 2;
    row = (obj->pos.vz >> 8) + gGrid.z * 2;
    dh = 0x100;
    h = 0xE80;
    n = 6;
    for (i = 0; i < n; i++) {
        cell = (HeightCell *)gHeightCells + (col + gGrid.heightsPerRow * (row - 1));
        cell->h0 = cell->h3 = h;
        cell->h1 = cell->h2 = h + dh;
        cell = (HeightCell *)gHeightCells + (col + gGrid.heightsPerRow * row);
        cell->h0 = cell->h3 = h;
        cell->h1 = cell->h2 = h + dh;
        cell = (HeightCell *)gHeightCells + (col + gGrid.heightsPerRow * (row + 1));
        cell->h0 = cell->h3 = h;
        cell->h1 = cell->h2 = h + dh;
        col++;
        h += dh;
    }
    for (i = 0; i < 2; i++) {
        cell = (HeightCell *)gHeightCells + (col + gGrid.heightsPerRow * (row - 1));
        cell->h0 = cell->h3 = cell->h1 = cell->h2 = h;
        cell = (HeightCell *)gHeightCells + (col + gGrid.heightsPerRow * row);
        cell->h0 = cell->h3 = cell->h1 = cell->h2 = h;
        cell = (HeightCell *)gHeightCells + (col + gGrid.heightsPerRow * (row + 1));
        cell->h0 = cell->h3 = cell->h1 = cell->h2 = h;
        col++;
    }
}

void initPropShifted(LevelObject *p, s16 type, s16 flag) {
    s16 idx;

    p->rot.vx = 0;
    p->rot.vy = 0;
    p->rot.vz = 0;
    p->scale.vx = 0x1000;
    p->scale.vy = 0x1000;
    p->scale.vz = 0x1000;
    idx = type - 19;
    p->pos.vx = (p->pos.vx & ~0x1FF) + 0x100;
    p->pos.vz = (p->pos.vz & ~0x1FF) + 0x100;
    if (idx < 92 || idx > 102) {
        idx = 0;
    }
    p->model = gModels[idx];
    if (flag) {
        p->pos.vx += 0x100;
    }
}

void drawPropShifted(s32 cellX, s32 cellZ, GridCell *self) {
    drawModel((ModelInst *)&gLevelObjects[self->object], 1);
}
