#include "common.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "task.h"
#include "dh1/object.h"
#include "dh1/prim.h"
#include "dh1/psyq.h"
#include "dh1/state.h"
#include "dh1/vec.h"
#include "dh1/actor/boss.h"
#include "dh1/actor/enemy.h"
#include "dh1/actor/spawn.h"
#include "dh1/effect/effect.h"
#include "dh1/engine/task.h"
#include "dh1/gfx/camera.h"
#include "dh1/gfx/draw.h"
#include "dh1/gfx/model.h"
#include "dh1/level/floor_intro.h"
#include "dh1/main.h"
#include "dh1/object/level_object.h"
#include "dh1/object/scenery.h"
#include "dh1/player/player_state.h"
#include "dh1/ui/high_score.h"
#include "dh1/ui/radar.h"
#include "dh1/ui/title.h"

s16 func_8002501C(SVECTOR *pos, SVECTOR *rot, s16 fade, u16 shadow, Unk80024EA0_Anim *anim);
extern Unk8003BA6C_Task *D_801F7D48;
void func_8002A7BC(void);
void func_8002B4C0(void);
extern void removeCurrentTask(void);
extern void *D_800A3154;

void func_80029728(s16 ofsx, s16 ofsy, u8 isbg, s16 x, s16 y, s16 w, s16 h) {
    DR_ENV *prim = gNextPrim;
    DRAWENV env;

    env.clip.x = x;
    env.clip.y = y;
    env.clip.w = w;
    env.clip.h = h;
    env.ofs[0] = ofsx;
    env.ofs[1] = ofsy;
    env.tw.x = 0;
    env.tw.y = 0;
    env.tw.w = 255;
    env.tw.h = 255;
    env.dtd = 255;
    env.dfe = 255;
    env.isbg = isbg;
    env.r0 = 0;
    env.g0 = 0;
    env.b0 = 0;
    SetDrawEnv(prim, &env);
    addPrim(gCurOt + 1, prim);
    prim++;
    gNextPrim = prim;
}

INCLUDE_RODATA("asm/dh1/nonmatchings/ui/radar", D_8007A8CC);

void func_800297F8(SVECTOR *pos) {
    SVECTOR rot;
    VECTOR scale = D_8007A8CC;

    if (D_800A2A1E == 0) {
        rot.vx = 0x400;
        rot.vz = 0;
        rot.vy = gCameraRot.vy;
        D_800A349C.vx = -pos->vx;
        D_800A349C.vy = 0;
        D_800A349C.vz = -pos->vz;
    } else {
        rot.vx = 0x400;
        rot.vy = 0x800;
        rot.vz = 0;
        D_800A349C.vx = 0;
        D_800A349C.vy = 0;
        D_800A349C.vz = 0;
    }
    func_8002384C(&rot, &D_801C0B64);
    ScaleMatrix(&D_801C0B64, &scale);
    ApplyMatrix(&D_801C0B64, &D_800A349C, &D_801C1EC4);
    D_801C1EC4.vz = (s16)D_800A2A1C;
    func_80070C9C(&D_801C0B64, &D_801C1EC4);
    SetRotMatrix(&D_801C0B64);
    SetTransMatrix(&D_801C0B64);
}

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    s16 x1, y1;
} Unk80029944_Line;

typedef struct {
    s16 count;
    s16 pad2;
    SVECTOR quad[4];
    SVECTOR pos[64];
    u8 col[64][4];
} Unk80029944;

void func_80029944(void) {
    void *target = D_801FBDC8[D_800A3574];
    Unk80029944 *d = (Unk80029944 *)gCurTask->vals;
    struct Task *t = D_801F7D50.unk0;
    Unk80029944_Line *l;
    POLY_FT4 *p;
    TILE *tile;
    u8 *tex;
    SVECTOR unused;
    s16 i;

    if (D_800A315C != 0 || D_800A329C != 0 || D_800A327C == 0) {
        d->count = 0;
        return;
    }
    func_80070FBC(0xA0, 0x78);
    if (D_800A3174 == 0) {
        target = D_801F7D44->vals;
    }
    if (target == NULL) {
        if (t == NULL) {
            target = gCurTask->vals;
        } else {
            target = t->vals;
        }
    }
    l = gNextPrim;
    setlen(l, 3);
    setcode(l, 0x40);
    l->r0 = 0xFF;
    l->g0 = 0xFF;
    l->b0 = 0xFF;
    l->x1 = 0x2A;
    l->x0 = 0x2A;
    l->y0 = 0xC4;
    l->y1 = 0xC6;
    addPrim(gCurOt + 1, l);
    l++;
    setlen(l, 3);
    setcode(l, 0x40);
    l->r0 = 0xFF;
    l->g0 = 0xFF;
    l->b0 = 0xFF;
    l->x0 = 0x29;
    l->x1 = 0x2B;
    l->y1 = 0xC6;
    l->y0 = 0xC6;
    addPrim(gCurOt + 1, l);
    l++;
    l->x0 = 0x29;
    l->x1 = 0x2B;
    l->y1 = 0xC5;
    setlen(l, 3);
    setcode(l, 0x40);
    l->r0 = 0x80;
    l->g0 = 0x80;
    l->b0 = 0x80;
    l->y0 = 0xC5;
    addPrim(gCurOt + 1, l);
    l++;
    p = (POLY_FT4 *)l;
    p->x2 = 0x49;
    p->x0 = 0x49;
    p->x3 = 0xA;
    p->x1 = 0xA;
    p->y1 = 0xE4;
    p->y0 = 0xE4;
    p->y3 = 0xA5;
    p->y2 = 0xA5;
    p->u2 = 0x80;
    p->u0 = 0x80;
    p->u3 = 0xBF;
    p->u1 = 0xBF;
    p->v1 = 0x58;
    p->v0 = 0x58;
    p->v3 = 0x97;
    p->v2 = 0x97;
    p->tpage = GetTPage(2, 0, 0x280, 0);
    setlen(p, 9);
    setcode(p, 0x2F);
    addPrim(gCurOt + 1, p);
    p++;
    gNextPrim = p;
    if (gFrameIndex == 0) {
        func_80029728(0x140, 0, 0, 0x140, 0, 0x140, D_800A33C4);
    } else {
        func_80029728(0, 0, 0, 0, 0, 0x140, D_800A33C4);
    }
    p = gNextPrim;
    tex = D_800A3154;
    p->clut = GetClut(0x280, 0xFF);
    *(u32 *)&p->u1 = *(u32 *)(tex + 0xB4);
    p->u0 = 0x80;
    p->v0 = 0;
    p->u1 = 0xC0;
    p->v1 = 0;
    p->r0 = 0;
    p->g0 = 0;
    p->b0 = 0;
    setlen(p, 9);
    setcode(p, 0x2C);
    p->u2 = p->u0;
    p->v2 = p->v0 + 0x40;
    p->u3 = p->u1;
    p->v3 = p->v1 + 0x40;
    p->x2 = 0x80;
    p->x0 = 0x80;
    p->x3 = 0xC0;
    p->x1 = 0xC0;
    p->y1 = 0x58;
    p->y0 = 0x58;
    p->y3 = 0x98;
    p->y2 = 0x98;
    addPrim(gCurOt + 1, p);
    func_800297F8(target);
    p++;
    tile = (TILE *)p;
    i = 0;
    if (i < d->count) {
        for (; i < d->count; i++) {
            D_800A326C = RotTransPers(&d->pos[i], (s32 *)&tile->x0, &D_800A2EFC, &D_800A3394);
            tile->w = 2;
            tile->h = 2;
            tile->x0--;
            tile->r0 = d->col[i][0];
            tile->g0 = d->col[i][1];
            tile->b0 = d->col[i][2];
            SetTile(tile);
            tile->code |= 1;
            addPrim(gCurOt + 1, tile);
            tile++;
            if (d->col[i][3] == 0) {
                D_800A326C = RotTransPers(&d->pos[i], (s32 *)&tile->x0, &D_800A2EFC, &D_800A3394);
                tile->w = 4;
                tile->h = 4;
                tile->r0 = 0xB;
                tile->g0 = 0xB;
                tile->b0 = 0xB;
                tile->x0 -= 2;
                tile->y0--;
                SetTile(tile);
                tile->code |= 1;
                addPrim(gCurOt + 1, tile);
                tile++;
            }
        }
    } else if (target == NULL) {
        // Reconstructed: the result is never used, so no code is left for it. The
        // original keeps target apart from tile's register, which means target was still
        // read on this path. The test and the fallback are guesses.
        target = gCurTask->vals;
    }
    p = (POLY_FT4 *)tile;
    D_800A326C = RotTransPers4(&d->quad[0], &d->quad[1], &d->quad[3], &d->quad[2], (s32 *)&p->x0, (s32 *)&p->x1,
                               (s32 *)&p->x3, (s32 *)&p->x2, &D_800A2EFC, &D_800A3394);
    *(u32 *)&p->u0 = *(u32 *)((u8 *)D_800A3154 + 0x4200);
    *(u32 *)&p->u1 = *(u32 *)((u8 *)D_800A3154 + 0x4204);
    p->u1 += 0x60;
    setlen(p, 9);
    setcode(p, 0x2D);
    p->u2 = p->u0;
    p->v3 = p->v1 + 0x80;
    p->v2 = p->v0 + 0x80;
    p->u3 = p->u1;
    addPrim(gCurOt + 1, p);
    p++;
    *(u32 *)&p->u0 = *(u32 *)((u8 *)D_800A3154 + 0x4200);
    *(u32 *)&p->u1 = *(u32 *)((u8 *)D_800A3154 + 0x4204);
    p->u3 = 1;
    p->u2 = 1;
    p->u0 = 1;
    p->u1 = 1;
    p->v3 = 1;
    p->v2 = 1;
    p->v1 = 1;
    p->v0 = 1;
    setlen(p, 9);
    setcode(p, 0x2D);
    p->x2 = 0x80;
    p->x0 = 0x80;
    p->y1 = 0x58;
    p->y0 = 0x58;
    p->x3 = 0xC0;
    p->x1 = 0xC0;
    p->y3 = 0x98;
    p->y2 = 0x98;
    addPrim(gCurOt + 1, p);
    p++;
    gNextPrim = p;
    func_80029728(0x280, 0, 0, 0x300, 0x58, 0x40, 0x40);
    d->count = 0;
    func_80070FBC(D_800A3334 >> 1, D_800A33C4 >> 1);
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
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
    s16 unk22;
    struct {
        s16 unk0;
        s16 unk2;
        s16 unk4;
        s16 unk6;
    } unk24[64];
    struct {
        u8 unk0;
        u8 unk1;
        u8 unk2;
        u8 unk3;
    } unk224[64];
} Unk8002A194_Data;

void func_8002A194(void) {
    Unk8002A194_Data *data;
    s16 i;

    D_801F7D48 = createTask(func_80029944, 1, 0x324);
    if (D_801F7D48 != NULL) {
        data = (Unk8002A194_Data *)D_801F7D48->data;
        data->unk6 = data->unkE = data->unk16 = data->unk1E = data->unk0 = 0;
        data->unk4 = data->unk8 = data->unk10 = data->unk14 = -0x4100;
        data->unkC = data->unk18 = data->unk1C = data->unk20 = 0x3D00;
        for (i = 0; i < 64; i++) {
            data->unk24[i].unk0 = 0;
            data->unk24[i].unk2 = 0;
            data->unk24[i].unk4 = 0;
            data->unk24[i].unk6 = 0;
            data->unk224[i].unk0 = 0;
            data->unk224[i].unk1 = 0;
            data->unk224[i].unk2 = 0;
        }
        D_800A2A1E = 0;
        D_800A327C = -1;
    }
}

void func_8002A270(Vec3s *pos, s16 color) {
    Unk8002A194_Data *data = (Unk8002A194_Data *)D_801F7D48->data;

    if (data->unk0 < 64) {
        data->unk24[data->unk0].unk0 = pos->x;
        data->unk24[data->unk0].unk2 = pos->y;
        data->unk24[data->unk0].unk4 = pos->z;
        data->unk224[data->unk0].unk0 = D_8007FF40[color][0];
        data->unk224[data->unk0].unk1 = D_8007FF40[color][1];
        data->unk224[data->unk0].unk2 = D_8007FF40[color][2];
        data->unk224[data->unk0].unk3 = D_8007FF40[color][3];
        data->unk0++;
    }
}

s32 distanceXZ(Vec3s *a, Vec3s *b) {
    s16 dx = a->x - b->x;
    s16 dz = a->z - b->z;

    return SquareRoot0(dx * dx + dz * dz);
}

s32 func_8002A3C4(Vec3s *a, Vec3s *b) {
    s16 dx = __builtin_abs(a->x - b->x);
    s16 dz = __builtin_abs(a->z - b->z);

    return dx + dz;
}

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u16 uv0, clut;
    s16 x1, y1;
    u16 uv1, tpage;
    s16 x2, y2;
    u16 uv2, pad1;
    s16 x3, y3;
    u16 uv3, pad2;
} Unk8002B4C0_Prim;

typedef struct {
    Vec3s *pos;
    u8 pad4[8];
    s16 timer;
    u8 padE[2];
    u8 r, g, b;
    u8 pad13;
    s16 x;
    s16 y;
    s16 dx;
    s16 dy;
    s16 size;
    s16 idx;
} Unk8002B4C0;

void func_8002A40C(void) {
    Unk8002B4C0 *obj = (Unk8002B4C0 *)gCurTask->vals;
    Unk8002B4C0_Prim *prim = gNextPrim;
    Vec3s *pos = obj->pos;
    SVECTOR v;
    u16 *tex;
    s16 found;
    s16 i;

    if (obj->timer == 0) {
        found = 0;
        for (i = 0; i < 4; i++) {
            if (D_8007C4FC[i].x == 0) {
                found = 1;
                obj->idx = i;
                D_8007C4FC[i].x = found;
                break;
            }
        }
        if (!found) {
            removeCurrentTask();
            return;
        }
        SetRotMatrix(&D_801C0B64);
        SetTransMatrix(&D_801C0B64);
        v.vx = pos->x;
        v.vy = pos->y + 0x300;
        v.vz = pos->z;
        RotTransPers(&v, (s32 *)&obj->x, &D_800A2EFC, &D_800A3394);
        obj->r = 0xA0;
        obj->g = 0xA0;
        obj->b = 0xFF;
        obj->dx = (D_8007C4FC[obj->idx].y - obj->x) >> 3;
        obj->dy = (D_8007C4FC[obj->idx].z - obj->y) >> 3;
    }
    prim->x0 = obj->x - obj->size;
    prim->y0 = obj->y - obj->size;
    prim->x1 = obj->x + obj->size;
    prim->y1 = obj->y - obj->size;
    prim->x2 = obj->x - obj->size;
    prim->y2 = obj->y + obj->size;
    prim->x3 = obj->x + obj->size;
    prim->y3 = obj->y + obj->size;
    tex = (u16 *)D_800A3154;
    prim->uv0 = tex[0x84];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 0x86);
    prim->uv2 = tex[0x88];
    prim->uv3 = tex[0x8A];
    prim->clut = tex[0x95];
    prim->r0 = obj->r;
    prim->g0 = obj->g;
    prim->b0 = obj->b;
    setlen(prim, 9);
    setcode(prim, 0x2F);
    addPrim(gCurOt, prim);
    gNextPrim = prim + 1;
    obj->x += obj->dx;
    obj->y += obj->dy;
    obj->size += 2;
    obj->timer += 2;
    if (obj->timer == 0x10) {
        obj->timer = 0;
        obj->x = D_8007C4FC[obj->idx].y;
        obj->y = D_8007C4FC[obj->idx].z;
        gCurTask->func = func_8002A7BC;
    }
}

typedef struct {
    s16 x, y, z;
    u8 pad6[0xC];
    s16 rotY;
    u8 pad14[0x40];
    s32 unk54;
    s16 zoom;
    s16 swayX;
    s16 swayY;
    s16 swayXStep;
    s16 swayYStep;
} Unk8002A7BC_Shooter;

typedef struct {
    Unk8002A7BC_Shooter *shooter;
    u8 *target;
    u8 pad8[4];
    s16 blink;
    s16 active;
    u8 pad10[4];
    s16 x;
    s16 y;
    u8 pad18[4];
    s16 size;
    s16 view;
} Unk8002A7BC;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 r1, g1, b1, pad1;
    s16 x1, y1;
    u8 r2, g2, b2, pad2;
    s16 x2, y2;
} Unk8002A7BC_G3;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    s16 x1, y1;
} Unk8002A7BC_Line;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad1E;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad26;
} Unk8002A7BC_FT4;

typedef struct {
    u32 tag;
    u32 code[2];
} Unk8002A7BC_Env;

void func_8002A7BC(void) {
    Unk8002A7BC *d = (Unk8002A7BC *)gCurTask->vals;
    Unk8002A7BC_Shooter *s = d->shooter;
    u8 *t = d->target;
    Unk8002A7BC_G3 *g;
    Unk8002A7BC_Env *area;
    Unk8002A7BC_Line *l;
    Unk8002A7BC_FT4 *p;
    Unk8002A7BC_Env *mode;
    u8 *tex;
    u8 *tex2;
    u16 tpage;
    RECT r;
    Vec3s rot;
    SVECTOR sv;
    s16 dx, dy;
    s16 len;
    u8 r0, g0, b0;
    u32 *ot;

    if (d->active == 0 || D_801C1EF0.unk0 == 0) {
        s->unk54 = 0;
        d->blink = 0;
        gCurTask->func = func_8002B4C0;
        return;
    }
    d->active = 0;
    dx = (((D_800854C0[s->swayX & 0xFFF] * 128) >> 12) * s->zoom) / 4096;
    dy = (((D_800854C0[s->swayY & 0xFFF] * 128) >> 12) * s->zoom) / 4096;
    s->swayX = (s->swayX + s->swayXStep) & 0xFFF;
    s->swayY = (s->swayY + s->swayYStep) & 0xFFF;
    rot.y = *(s16 *)(t + 0x12) - s->rotY;
    g = gNextPrim;
    g->x0 = d->x + (D_800854C0[(rot.y + 0xC0) & 0xFFF] >> 8);
    g->y0 = d->y + (D_800854C0[(rot.y + 0x4C0) & 0xFFF] >> 8);
    g->x1 = d->x + ((D_800854C0[rot.y & 0xFFF] * 3) >> 9);
    g->y1 = d->y + ((D_800854C0[(rot.y + 0x400) & 0xFFF] * 3) >> 9);
    g->x2 = d->x + (D_800854C0[(rot.y - 0xC0) & 0xFFF] >> 8);
    g->y2 = d->y + (D_800854C0[(rot.y + 0x340) & 0xFFF] >> 8);
    g->r0 = 0xFF;
    g->g0 = 0;
    g->b0 = 0;
    g->r1 = 0xFF;
    g->g1 = 0xFF;
    g->b1 = 0;
    g->r2 = 0xFF;
    g->g2 = 0;
    g->b2 = 0;
    setlen(g, 6);
    setcode(g, 0x30);
    addPrim(gCurOt + 5, g);
    g++;
    gNextPrim = g;
    r.x = 0;
    r.y = 0;
    r.w = 0x140;
    r.h = 0xF0;
    if (gFrameIndex == 0) {
        r.x = 0x140;
    }
    area = (Unk8002A7BC_Env *)g;
    SetDrawArea((DR_AREA *)area, &r);
    addPrim(gCurOt + 5, area);
    area++;
    gNextPrim = area;
    if (s->zoom > 0xC0) {
        r0 = 0xFF;
        g0 = 0;
        b0 = 0;
        len = (u32)(d->size * s->zoom) >> 11;
    } else {
        len = 0;
        if ((d->blink & 3) < 2) {
            r0 = 0xFF;
            g0 = 0xFF;
            b0 = 0xFF;
        } else {
            r0 = 0xFF;
            g0 = 0;
            b0 = 0;
        }
        d->blink++;
    }
    l = gNextPrim;
    l->x0 = d->x - len;
    l->y0 = l->y1 = d->y;
    l->r0 = r0;
    l->g0 = g0;
    l->b0 = b0;
    setlen(l, 3);
    setcode(l, 0x40);
    l->x1 = l->x0 - 5;
    addPrim(gCurOt + 5, l);
    l++;
    l->x0 = len + d->x;
    l->y0 = l->y1 = d->y;
    l->r0 = r0;
    l->g0 = g0;
    l->b0 = b0;
    setlen(l, 3);
    setcode(l, 0x40);
    l->x1 = l->x0 + 5;
    addPrim(gCurOt + 5, l);
    l++;
    l->x0 = l->x1 = d->x;
    l->y0 = d->y - len;
    l->y1 = l->y0 - 5;
    l->r0 = r0;
    l->g0 = g0;
    l->b0 = b0;
    setlen(l, 3);
    setcode(l, 0x40);
    addPrim(gCurOt + 5, l);
    l++;
    l->x0 = l->x1 = d->x;
    l->y0 = len + d->y;
    l->y1 = l->y0 + 5;
    l->r0 = r0;
    l->g0 = g0;
    l->b0 = b0;
    setlen(l, 3);
    setcode(l, 0x40);
    addPrim(gCurOt + 5, l);
    l++;
    gNextPrim = l;
    p = (Unk8002A7BC_FT4 *)gNextPrim;
    p->x0 = p->x2 = d->x - d->size;
    p->y0 = p->y1 = d->y - d->size;
    p->x1 = p->x3 = d->x + d->size;
    p->y2 = p->y3 = d->y + d->size;
    tex = D_800A3154;
    *(u16 *)&p->u0 = *(u16 *)(tex + 0x108);
    *(u32 *)&p->u1 = *(u32 *)(tex + 0x10C);
    *(u16 *)&p->u2 = *(u16 *)(tex + 0x110);
    *(u16 *)&p->u3 = *(u16 *)(tex + 0x114);
    p->u1++;
    p->u3++;
    p->v2++;
    p->v3++;
    p->clut = *(u16 *)(tex + 0x12A);
    p->r0 = 0x20;
    p->g0 = 0x20;
    p->b0 = 0xFF;
    setlen(p, 9);
    setcode(p, 0x2E);
    addPrim(gCurOt + 5, p);
    gNextPrim = p + 1;
    PushMatrix();
    D_800A349C.vx = -s->x;
    D_800A349C.vy = -(s->y + 0x28A);
    D_800A349C.vz = -s->z;
    func_80028E14((Vec3s *)t, (Vec3s *)s, &rot);
    rot.x += dx;
    rot.y += dy;
    func_8002384C((SVECTOR *)&rot, &D_801C0B64);
    func_800223C8(&D_801C0B64, D_800A2A20);
    ApplyMatrix(&D_801C0B64, &D_800A349C, &D_801C1EC4);
    func_80070C9C(&D_801C0B64, &D_801C1EC4);
    SetRotMatrix(&D_801C0B64);
    SetTransMatrix(&D_801C0B64);
    rot.x = gCameraPos.vx;
    rot.y = gCameraPos.vy;
    rot.z = gCameraPos.vz;
    sv.vy = gCameraRot.vy;
    gCameraPos.vx = s->x;
    gCameraPos.vy = s->y + 0x28A;
    gCameraPos.vz = s->z;
    gCameraRot.vy = dy + angleXZ((Vec3s *)t, (Vec3s *)s);
    D_800A2FE4 = D_8007C4FE[d->view * 3];
    D_800A2FF4 = D_8007C500[d->view * 3];
    func_80070FBC(D_800A2FE4, D_800A2FF4);
    if (func_8002501C((SVECTOR *)t, (SVECTOR *)(t + 0x10), 0xFFF, 0, (Unk80024EA0_Anim *)(t + 0x64)) > 6 && D_800A326C > 8) {
        ot = gCurOt + 5;
        if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
            AddPrims(ot, D_800A2FAC + 0x14, D_800A2FAC);
        }
    }
    D_800A2FE4 = D_800A3334 >> 1;
    D_800A2FF4 = D_800A33C4 >> 1;
    func_80070FBC(D_800A2FE4, D_800A2FF4);
    gCameraRot.vy = sv.vy;
    gCameraPos.vx = rot.x;
    gCameraPos.vy = rot.y;
    gCameraPos.vz = rot.z;
    r.x += D_8007C4FE[d->view * 3] - d->size;
    r.y += D_8007C500[d->view * 3] - d->size;
    r.w = 0x22;
    r.h = 0x22;
    p = gNextPrim;
    p->x0 = p->x2 = d->x - d->size;
    p->y0 = p->y1 = d->y - d->size;
    p->x1 = p->x3 = d->x + d->size;
    p->y2 = p->y3 = d->y + d->size;
    tex2 = D_800A3154;
    *(u16 *)&p->u0 = *(u16 *)(tex2 + 0x268);
    *(u32 *)&p->u1 = *(u32 *)(tex2 + 0x26C);
    *(u16 *)&p->u2 = *(u16 *)(tex2 + 0x270);
    *(u16 *)&p->u3 = *(u16 *)(tex2 + 0x274);
    p->v2++;
    p->u1++;
    p->u3++;
    p->v3++;
    p->clut = *(u16 *)(tex2 + 0x28A);
    p->r0 = 0x40;
    p->g0 = 0x40;
    p->b0 = 0x40;
    setlen(p, 9);
    setcode(p, 0x2E);
    addPrim(gCurOt + 5, p);
    mode = (Unk8002A7BC_Env *)(p + 1);
    tpage = *(u16 *)((u8 *)D_800A3154 + 6);
    gNextPrim = mode;
    SetDrawMode((DR_MODE *)mode, 1, 1, tpage, NULL);
    gNextPrim = mode + 1;
    addPrim(gCurOt + 5, mode);
    area = gNextPrim;
    SetDrawArea((DR_AREA *)area, &r);
    addPrim(gCurOt + 5, area);
    area++;
    gNextPrim = area;
    rot.x = gCameraRot.vx;
    gCameraRot.vx = -gCameraRot.vx;
    gCameraRot.vy = -gCameraRot.vy;
    gCameraRot.vx += ((SVECTOR *)&D_800A2F64)->vx * 2;
    D_800A349C.vx = -gCameraPos.vx;
    D_800A349C.vy = -gCameraPos.vy;
    D_800A349C.vz = -gCameraPos.vz;
    func_8002384C(&gCameraRot, &D_801C0B64);
    func_800223C8(&D_801C0B64, D_800A2A20);
    ApplyMatrix(&D_801C0B64, &D_800A349C, &D_801C1EC4);
    func_80070C9C(&D_801C0B64, &D_801C1EC4);
    SetRotMatrix(&D_801C0B64);
    SetTransMatrix(&D_801C0B64);
    gCameraRot.vx = -gCameraRot.vx;
    gCameraRot.vy = -gCameraRot.vy;
    gCameraRot.vx = rot.x;
    PopMatrix();
}

void func_8002B4C0(void) {
    Unk8002B4C0 *obj = (Unk8002B4C0 *)gCurTask->vals;
    Unk8002B4C0_Prim *prim = gNextPrim;
    u16 *tex;

    prim->x0 = prim->x2 = obj->x - obj->size;
    prim->y0 = prim->y1 = obj->y - obj->size;
    prim->x1 = prim->x3 = obj->x + obj->size;
    prim->y2 = prim->y3 = obj->y + obj->size;
    tex = (u16 *)D_800A3154;
    prim->uv0 = tex[0x84];
    *(u32 *)&prim->uv1 = *(u32 *)(tex + 0x86);
    prim->uv2 = tex[0x88];
    prim->uv3 = tex[0x8A];
    prim->clut = tex[0x95];
    prim->r0 = obj->r;
    prim->g0 = obj->g;
    prim->b0 = obj->b;
    setlen(prim, 9);
    setcode(prim, 0x2E);
    addPrim(gCurOt, prim);
    gNextPrim = prim + 1;
    obj->r -= 0x10;
    obj->g -= 0x10;
    obj->b -= 0x10;
    if (++obj->timer == 10) {
        D_8007C4FC[obj->idx].x = 0;
        removeCurrentTask();
    }
}
