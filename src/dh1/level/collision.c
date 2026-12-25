#include "common.h"
#include "packed_prim.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "dh1/object.h"
#include "dh1/prim.h"
#include "dh1/psyq.h"
#include "dh1/vec.h"
#include "dh1/world.h"
#include "dh1/actor/enemy.h"
#include "dh1/effect/effect.h"
#include "dh1/engine/task.h"
#include "dh1/gfx/draw.h"
#include "dh1/gfx/gte.h"
#include "dh1/gfx/model.h"
#include "dh1/level/collision.h"
#include "dh1/level/floor_intro.h"
#include "dh1/level/level_load.h"
#include "dh1/level/path.h"
#include "dh1/main.h"
#include "dh1/object/scenery.h"
#include "dh1/ui/high_score.h"
#include "dh1/ui/radar.h"
#include "dh1/ui/text.h"

extern s16 gSightSteps[];
extern s16 gStaticColliderCount;
void collisionTask(void);

s16 gSightSteps[16] = {
    2048, 1024, 3072, 512, 1536, 2560, 3584, 256, 768, 1280, 1792, 2304, 2816, 3328, 3840, 0,
};

int abs(int);

/* POLY_F4 with each x/y pair written as one word. */
void drawFlatQuadSemi(SVECTOR **v, s16 shade) {
    PackedF4 *prim = gNextPrim;
    u32 *ot;

    gOtz = RotTransPers4(v[3], v[2], v[1], v[0], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &gGteP, &gGteFlag);
    gOtz = gteMaxSz4();
    if (gOtz >= 8) {
        if (NormalClip(prim->xy0, prim->xy1, prim->xy3) <= 0) {
            shade >>= 1;
        }
        prim->r0 = shade;
        prim->g0 = shade;
        prim->b0 = shade;
        setlen(prim, 5);
        setcode(prim, 0x2A);
        ot = gCurOt + gOtz;
        if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
            AddPrim(ot, prim);
        }
        prim++;
        gNextPrim = prim;
    }
}

void drawFlatTri(SVECTOR **v, u8 shade) {
    PackedF3 *prim = gNextPrim;
    u32 *ot;

    if (RotNclip3(v[2], v[1], v[0], &prim->xy0, &prim->xy1, &prim->xy2, &gGteP, &gOtz, &gGteFlag) > 0) {
        gOtz = gteMaxSz3();
        if (gOtz >= 8) {
            prim->r0 = shade;
            prim->g0 = shade;
            prim->b0 = shade;
            setlen(prim, 4);
            setcode(prim, 0x20);
            ot = gCurOt + gOtz;
            if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                AddPrim(ot, prim);
            }
            prim++;
            gNextPrim = prim;
        }
    }
}

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
    s32 xy1;
    s32 xy2;
    s32 xy3;
    u32 pad;
} LINE_F4;

void drawWireQuad(SVECTOR **v, s16 shade) {
    LINE_F4 *prim = gNextPrim;
    u32 *ot;

    gOtz = RotTransPers4(v[3], v[2], v[1], v[0], &prim->xy0, &prim->xy1, &prim->xy2, &prim->xy3, &gGteP, &gGteFlag);
    gOtz = gteMaxSz4();
    if (gOtz >= 8) {
        if (NormalClip(prim->xy0, prim->xy1, prim->xy2) > 0) {
            prim->r0 = 0;
            prim->g0 = 0x40 - shade;
            prim->b0 = shade;
        } else {
            prim->r0 = 0;
            prim->g0 = 0x20 - (shade >> 1);
            prim->b0 = shade >> 1;
        }
        setcode(prim, 0x4C);
        setlen(prim, 6);
        setSemiTrans(prim, 1);
        prim->pad = 0x55555555;
        ot = gCurOt + gOtz;
        if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
            AddPrim(ot, prim);
        }
        prim++;
        gNextPrim = prim;
    }
}

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
    s32 xy1;
    s32 xy2;
    u32 pad;
} LINE_F3;

void drawWireTri(SVECTOR **v, u8 shade) {
    LINE_F3 *prim = gNextPrim;
    u32 *ot;

    if (RotNclip3(v[2], v[1], v[0], &prim->xy0, &prim->xy1, &prim->xy2, &gGteP, &gOtz, &gGteFlag) > 0) {
        gOtz = gteMaxSz3();
        if (gOtz >= 8) {
            s16 c = shade;
            prim->r0 = 0;
            prim->g0 = ~c;
            prim->b0 = c;
            setlen(prim, 5);
            setcode(prim, 0x48);
            prim->pad = 0x55555555;
            ot = gCurOt + gOtz;
            if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                AddPrim(ot, prim);
            }
            prim++;
            gNextPrim = prim;
        }
    }
}

void addActorCollider(Actor *p) {
    ColliderList *list = gCollisionTask->list;

    list->entries[list->count].id = gCurTask->id;
    list->entries[list->count].obj = &p->box;
    list->count++;
    p->box.push.vx = 0;
    p->box.push.vy = 0;
    p->box.push.vz = 0;
    p->box.hit = 0;
    p->box.turn = 0;
    p->box.rot.vy = -p->rot.vy;
}

void addCollider(Collider *o) {
    ColliderList *list = gCollisionTask->list;

    list->entries[list->count].id = gCurTask->id;
    list->entries[list->count].obj = o;
    list->count++;
    o->damage = 0;
    o->push.vx = 0;
    o->push.vy = 0;
    o->push.vz = 0;
    o->hit = 0;
    o->rot.vy = 0;
}

void createCollisionTask(void) {
    struct Task *task = createTask(collisionTask, 1, 0x144);
    ColliderList *list;

    gCollisionTask = task;
    list = *(ColliderList **)&task->vals;
    list->count = 0;
}

void collisionTask(void) {
    ColliderList *list;
    Collider *a;
    Collider *b;
    u32 dist;
    u32 ra;
    u32 rb;
    u32 d;
    u32 sum;
    s16 dx;
    s16 dz;
    s16 c;
    s16 i;
    s16 j;
    s16 ay;
    s16 atop;
    s32 ang;
    s16 t;

    list = (ColliderList *)gCurTask->vals;
    if (list->count < 2) {
        list->count = 0;
        return;
    }
    for (i = 0; i < list->count - 1; i++) {
        a = list->entries[i].obj;
        ay = (u16)a->y;
        atop = ay + (u16)a->h;
        for (j = i + 1; j < list->count; j++) {
            b = list->entries[j].obj;
            if (b->y > atop) {
                continue;
            }
            dist = distanceXZ((SVECTOR *)a, (SVECTOR *)b);
            if (dist > 800) {
                continue;
            }
            ang = angleXZ((SVECTOR *)a, (SVECTOR *)b);
            t = ang + a->rot.vy;
            c = gSinTable[t & 0x7FF];
            ra = c != 0 ? ((u32)a->w << 12) / c : 0x200;
            c = gSinTable[(t + 0x400) & 0x7FF];
            d = c != 0 ? ((u32)a->d << 12) / c : 0x200;
            if (d < ra) {
                ra = d;
                a->turn = ((t + 0x400) & 0x7FF) - 0x400;
            } else {
                a->turn = (t & 0x7FF) - 0x400;
            }
            t = ang + b->rot.vy;
            c = gSinTable[t & 0x7FF];
            rb = c != 0 ? ((u32)b->w << 12) / c : 0x200;
            c = gSinTable[(t + 0x400) & 0x7FF];
            d = c != 0 ? ((u32)b->d << 12) / c : 0x200;
            if (d < rb) {
                rb = d;
                b->turn = ((t + 0x400) & 0x7FF) - 0x400;
            } else {
                b->turn = (t & 0x7FF) - 0x400;
            }
            sum = ra + rb;
            if (dist >= sum) {
                continue;
            }
            if (b->y + b->h <= ay) {
                if (a->floor < b->y + b->h) {
                    a->floor = b->y + b->h;
                }
            } else {
                ra = sum - dist;
                t = ang;
                dx = (gSinTable[t & 0xFFF] * (ra >> 1)) >> 12;
                dz = (gSinTable[(t + 0x400) & 0xFFF] * (ra >> 1)) >> 12;
                a->hit++;
                a->rot.vy += a->turn;
                a->push.vx -= dx;
                a->push.vz += dz;
                b->push.vx += dx;
                b->push.vz -= dz;
                b->hit++;
                b->rot.vy += b->turn;
            }
        }
    }
    list->count = 0;
}

void drawDebugLine(SVECTOR *a, SVECTOR *b, s16 color) {
    LINE_G2 *line = gNextPrim;
    SVECTOR d;
    s16 dx;
    s16 dz;
    u32 *ot;

    dx = a->vx - gCameraPos.vx;
    dz = a->vz - gCameraPos.vz;
    if ((dx < 0 ? -dx : dx) > 0x3000 || (dz < 0 ? -dz : dz) > 0x3000) {
        return;
    }
    PushMatrix();
    gRelPos.vx = a->vx - gCameraPos.vx;
    gRelPos.vy = a->vy - gCameraPos.vy;
    gRelPos.vz = a->vz - gCameraPos.vz;
    ApplyMatrix(&gViewMatrix, &gRelPos, &gTempVec);
    SetRotMatrix(&gViewMatrix);
    TransMatrix(&gTempMatrix, &gTempVec);
    SetTransMatrix(&gTempMatrix);
    RotTransPers(&gZeroVec, (s32 *)&line->x0, &gGteP, &gGteFlag);
    d.vx = b->vx - a->vx;
    d.vy = b->vy - a->vy;
    d.vz = b->vz - a->vz;
    RotTransPers(&d, (s32 *)&line->x1, &gGteP, &gGteFlag);
    PopMatrix();
    SetLineG2(line);
    switch (color) {
    case 0:
        line->r0 = 0xFF;
        line->g0 = 0xFF;
        line->b0 = 0xFF;
        break;
    case 1:
        line->r0 = 0xFF;
        line->g0 = 0;
        line->b0 = 0;
        break;
    case 2:
        line->r0 = 0;
        line->g0 = 0xFF;
        line->b0 = 0;
        break;
    case 3:
        line->r0 = 0;
        line->g0 = 0;
        line->b0 = 0xFF;
        break;
    case 4:
        line->r0 = 0xFF;
        line->g0 = 0xFF;
        line->b0 = 0;
        break;
    case 5:
        line->r0 = 0;
        line->g0 = 0xFF;
        line->b0 = 0xFF;
        break;
    default:
        line->r0 = 0xFF;
        line->g0 = 0;
        line->b0 = 0xFF;
        break;
    }
    line->r1 = 0x40;
    line->g1 = 0x40;
    line->b1 = 0x40;
    ot = gCurOt + 12;
    if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
        AddPrim(ot, line++);
    }
    gNextPrim = line;
}

void loadStaticColliders(void *file) {
    s16 corners[8][2] = {
        { 64, 64 }, { -64, 64 }, { -64, -64 }, { 64, -64 },
        { 128, 128 }, { -128, 128 }, { -128, -128 }, { 128, -128 },
    };
    u8 *hdr;
    s16 dx, dy, dz;
    u32 i;

    hdr = getPackEntry(file, 2);
    gStaticColliders = (Collider *)(hdr + 0x28);
    gStaticColliderCount = ((s16 *)hdr)[2];
    switch (gLevel) {
    case 6:
    case 17:
    case 23:
        dx = 0;
        dy = 0x600;
        dz = 0;
        break;
    case 4:
    case 10:
    case 14:
    case 20:
        dx = 0;
        dy = 0;
        dz = 0x200;
        break;
    default:
        dx = 0;
        dy = 0;
        dz = 0;
        break;
    }
    dy += gLevelFloorY[gLevel];
    for (i = 0; i < gStaticColliderCount; i++) {
        gStaticColliders[i].x += dx;
        gStaticColliders[i].y += dy;
        gStaticColliders[i].z += dz;
    }
    for (i = 0; i < 0x400; i++) {
        gColliderGrid[i] += gColliderLists;
    }
}

void buildColliderGrid(void) {
    s16 n = 0;
    char nl[2] = "\r\n";
    char pad[0x98];
    s16 *list;
    s16 gx, gz, k;
    s32 half = 0x200;
    s32 zr = 0x400;
    s32 xr = 0x400;
    Collider *e;
    s32 cx, cz, dx, dz;
    s32 ox, oz;

    list = (s16 *)gColliderLists;
    for (gz = 0; gz < 32; gz++) {
        for (gx = 0; gx < 32; gx++) {
            cz = (gz << 10) + half;
            cx = (gx << 10) + half;
            cx -= gGrid.x << 9;
            cz -= gGrid.z << 9;
            gColliderGrid[n++] = (s32)list;
            for (k = 0; k < gStaticColliderCount; k++) {
                e = &gStaticColliders[k];
                dx = cx - e->x;
                dz = cz - e->z;
                ox = xr + e->w - ABS(dx);
                oz = zr + e->d - ABS(dz);
                if (ox > 0 && oz > 0) {
                    *list++ = k;
                }
            }
            *list++ = -1;
        }
    }
}

void collideStatic(Collider *probe) {
    s32 len[4];
    s32 dist[4];
    PointXZ pt[4];
    PointXZ push[4];
    PointXZ *p;
    PointXZ *q;
    Collider *b;
    s16 *list;
    s32 dx, dz;
    s32 ox, oz;
    s32 a, c;
    s32 cw, sd, cd, sw;
    s32 ex, ez;
    s32 t;
    s32 gx, gz;
    s32 px, pz;
    s32 x0, z0, x1, z1;
    u32 cell;
    s16 top, bot, h;
    s16 best;
    s16 bi;
    s16 inside;
    s16 k;

    if (abs(probe->x) >= 0x4000 || abs(probe->z) >= 0x4000) {
        return;
    }
    gx = probe->x + (gGrid.x << 9);
    gz = probe->z + (gGrid.z << 9);
    gx /= 1024;
    gz /= 1024;
    cell = gx + gz * 32;
    if (cell >= 0x400) {
        return;
    }
    list = (s16 *)gColliderGrid[cell];
    top = probe->y + probe->h;
    bot = probe->y;
    for (k = *list++; k != -1; k = *list++) {
        b = &gStaticColliders[k];
        if (top < b->y) {
            continue;
        }
        h = b->y + b->h;
        if (b->rot.vy == 0) {
            dx = probe->x - b->x;
            dz = probe->z - b->z;
            ox = probe->w + b->w - abs(dx);
            oz = probe->d + b->d - abs(dz);
            if (ox <= 0 || oz <= 0) {
                continue;
            }
            if (h <= bot) {
                if (probe->floor < h) {
                    probe->floor = h;
                }
                continue;
            }
            if (h - bot < 0x80) {
                if (probe->floor < h) {
                    probe->floor = h;
                }
                probe->push.vy = h - bot;
                continue;
            }
            if (oz < ox) {
                if (b->z >= probe->z) {
                    oz = -oz;
                }
                probe->push.vz += oz;
                probe->z += oz;
            } else {
                if (b->x >= probe->x) {
                    ox = -ox;
                }
                probe->push.vx += ox;
                probe->x += ox;
            }
            if (bot < b->y && top < h) {
                probe->push.vy = b->y - top;
            }
            probe->hit++;
            b->hit++;
        } else {
            a = gSinTable[(b->rot.vy + 0x400) & 0xFFF];
            cw = a * (b->w + 0xA0);
            c = gSinTable[(b->rot.vy + 0x800) & 0xFFF];
            sd = c * (b->d + 0xA0);
            cd = a * (b->d + 0xA0);
            sw = c * (b->w + 0xA0);
            dx = (cw + sd) >> 12;
            dz = (sw - cd) >> 12;
            pt[0].x = b->x - dx;
            pt[0].z = b->z - dz;
            pt[2].x = b->x + dx;
            pt[2].z = b->z + dz;
            dx = (cw - sd) >> 12;
            dz = (sw + cd) >> 12;
            pt[1].x = b->x - dx;
            pt[1].z = b->z - dz;
            pt[3].x = b->x + dx;
            pt[3].z = b->z + dz;
            bi = 0;
            best = 0x7FFF;
            inside = -1;
            px = probe->x;
            pz = probe->z;
            for (k = 0; k < 4; k++) {
                x0 = pt[k].x;
                z0 = pt[k].z;
                x1 = pt[(k + 1) % 4].x;
                z1 = pt[(k + 1) % 4].z;
                if ((z0 - pz) * (x1 - x0) >= (x0 - px) * (z1 - z0)) {
                    inside = 0;
                    break;
                }
                ex = abs(pt[k].x - pt[(k + 1) % 4].x);
                ez = abs(pt[k].z - pt[(k + 1) % 4].z);
                len[k] = (ex * ex + ez * ez) >> 9;
                t = ((pt[k].z - probe->z) * (pt[k].z - pt[(k + 1) % 4].z) - (pt[k].x - probe->x) * (pt[(k + 1) % 4].x - pt[k].x)) >> 9;
                push[k].x = t * (pt[(k + 1) % 4].x - pt[k].x) / len[k] + pt[k].x - probe->x;
                push[k].z = t * (pt[(k + 1) % 4].z - pt[k].z) / len[k] + pt[k].z - probe->z;
                dist[k] = SquareRoot0(push[k].x * push[k].x + push[k].z * push[k].z);
                if (dist[k] < best) {
                    best = dist[k];
                    bi = k;
                }
            }
            if (!inside) {
                continue;
            }
            if (h <= bot) {
                if (probe->floor < h) {
                    probe->floor = h;
                }
                continue;
            }
            if (h - bot < 0x80) {
                if (probe->floor < h) {
                    probe->floor = h;
                }
                probe->push.vy = h - bot;
                continue;
            }
            probe->x += push[bi].x;
            probe->z += push[bi].z;
            probe->push.vx += push[bi].x;
            probe->push.vz += push[bi].z;
            if (push[bi].x < 0) {
                probe->x--;
                probe->push.vx--;
            } else {
                probe->x++;
                probe->push.vx++;
            }
            if (push[bi].z < 0) {
                probe->z--;
                probe->push.vz--;
            } else {
                probe->z++;
                probe->push.vz++;
            }
            probe->hit++;
            if (bot < b->y && top < h) {
                probe->push.vy = b->y - top;
            }
        }
    }
}

void addDynamicCollider(Collider *o) {
    gDynamicColliders[gDynamicColliderCount] = o;
    o->hit = 0;
    o->damage = 0;
    gDynamicColliderCount++;
}

void collideDynamic(Collider *probe) {
    s32 len[4];
    s32 dist[4];
    PointXZ pt[4];
    PointXZ push[4];
    Collider *b;
    s32 dx, dz;
    s32 ox, oz;
    s32 a, c;
    s32 cw, sd, cd, sw;
    s32 ex, ez;
    s32 t;
    s32 px, pz;
    s32 x0, z0, x1, z1;
    s16 best;
    s16 bi;
    s16 inside;
    s16 i;
    s16 top;
    s16 bot;
    s32 range;
    s16 k;

    switch (gLevel) {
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
    if (gDynamicColliderCount == 0) {
        return;
    }
    if (abs(probe->x) >= 0x4000 || abs(probe->z) >= 0x4000) {
        return;
    }
    top = probe->y + probe->h;
    bot = probe->y;
    for (i = 0; i < gDynamicColliderCount; i++) {
        b = gDynamicColliders[i];
        if (top < b->y || manhattanXZ(probe, b) > range) {
            continue;
        }
        if (!(b->rot.vy & 0x7FF)) {
            dx = probe->x - b->x;
            dz = probe->z - b->z;
            ox = probe->w + b->w - abs(dx);
            oz = probe->d + b->d - abs(dz);
            if (ox <= 0 || oz <= 0) {
                continue;
            }
            if (b->y + b->h <= bot) {
                if (probe->floor < b->y + b->h) {
                    probe->floor = b->y + b->h;
                }
                continue;
            }
            if (oz < ox) {
                if (b->z >= probe->z) {
                    oz = -oz;
                }
                probe->push.vz += oz;
                probe->z += oz;
                b->push.vz -= oz;
            } else {
                if (b->x >= probe->x) {
                    ox = -ox;
                }
                probe->push.vx += ox;
                probe->x += ox;
                b->push.vx -= ox;
            }
        } else {
            a = gSinTable[(b->rot.vy + 0x400) & 0xFFF];
            cw = a * (b->w + 200);
            c = gSinTable[(b->rot.vy + 0x800) & 0xFFF];
            sd = c * (b->d + 200);
            cd = a * (b->d + 200);
            sw = c * (b->w + 200);
            dx = (cw + sd) >> 12;
            dz = (sw - cd) >> 12;
            pt[0].x = b->x - dx;
            pt[0].z = b->z - dz;
            pt[2].x = b->x + dx;
            pt[2].z = b->z + dz;
            dx = (cw - sd) >> 12;
            dz = (sw + cd) >> 12;
            pt[1].x = b->x - dx;
            pt[1].z = b->z - dz;
            pt[3].x = b->x + dx;
            pt[3].z = b->z + dz;
            bi = 0;
            best = 0x7FFF;
            inside = -1;
            px = probe->x;
            pz = probe->z;
            for (k = 0; k < 4; k++) {
                x0 = pt[k].x;
                z0 = pt[k].z;
                x1 = pt[(k + 1) % 4].x;
                z1 = pt[(k + 1) % 4].z;
                if ((z0 - pz) * (x1 - x0) >= (x0 - px) * (z1 - z0)) {
                    inside = 0;
                    break;
                }
                ex = abs(pt[k].x - pt[(k + 1) % 4].x);
                ez = abs(pt[k].z - pt[(k + 1) % 4].z);
                len[k] = (ex * ex + ez * ez) >> 9;
                t = ((pt[k].z - probe->z) * (pt[k].z - pt[(k + 1) % 4].z) - (pt[k].x - probe->x) * (pt[(k + 1) % 4].x - pt[k].x)) >> 9;
                push[k].x = t * (pt[(k + 1) % 4].x - pt[k].x) / len[k] + pt[k].x - probe->x;
                push[k].z = t * (pt[(k + 1) % 4].z - pt[k].z) / len[k] + pt[k].z - probe->z;
                dist[k] = SquareRoot0(push[k].x * push[k].x + push[k].z * push[k].z);
                if (dist[k] < best) {
                    best = dist[k];
                    bi = k;
                }
            }
            if (!inside) {
                continue;
            }
            if (b->y + b->h <= bot) {
                if (probe->floor < b->y + b->h) {
                    probe->floor = b->y + b->h;
                }
                continue;
            }
            probe->x += push[bi].x;
            probe->z += push[bi].z;
            probe->push.vx += push[bi].x;
            probe->push.vz += push[bi].z;
            b->push.vx -= push[bi].x;
            b->push.vz -= push[bi].z;
        }
        probe->hit++;
        if (probe->passive == 0) {
            b->hit++;
        }
        if (probe->power != 0) {
            b->hit++;
            b->attacker = probe->attacker;
            b->damage += probe->power;
        }
    }
}

s16 hasLineOfSight(SVECTOR *from, SVECTOR *to, s32 strict) {
    Collider probe;
    SVECTOR unused[3];
    GridCell *cell;
    LevelObject *e;
    u32 dist;
    s32 steps;
    s16 dx, dy, dz;
    s16 i, f;
    s16 st;
    s16 gx, gz;
    s16 hi;

    st = strict;
    probe.w = 200;
    probe.h = 100;
    probe.d = 200;
    probe.rot.vy = 0;
    probe.hit = 0;
    probe.passive = 1;
    probe.power = 0;
    dx = from->vx - to->vx;
    dy = from->vy - to->vy;
    dz = from->vz - to->vz;
    dist = SquareRoot0(dx * dx + dz * dz);
    if (dist > 0x1800) {
        return 0;
    }
    steps = 1;
    if (dist > 1000) {
        steps = 3;
    }
    if (dist > 2400) {
        steps = 7;
    }
    if (dist > 5000) {
        steps = 15;
    }
    for (i = 0; i < steps; i++) {
        f = gSightSteps[i];
        probe.x = from->vx - ((dx * f) >> 12);
        probe.y = from->vy - ((dy * f) >> 12) + 0x280;
        probe.z = from->vz - ((dz * f) >> 12);
        probe.hit = 0;
        collideStatic(&probe);
        // The first hit's return 0 is written as an else so that its block ends the loop
        // body, right after the strict test. loop moves a "jump over return" block out of
        // the loop to the nearest barrier, which put it between the distance test and the
        // code after it; that hid the distance test's return 0 from cross-jumping (no
        // jump-around-jump), so jump2 merged every return 0 into the distance test's copy
        // instead of into the one inside the loop.
        if (probe.hit == 0) {
            collideDynamic(&probe);
            if (probe.hit != 0) {
                gx = (probe.x >> 9) + gGrid.x;
                gz = (probe.z >> 9) + gGrid.z;
                cell = gGrid.cells + gGrid.w * gz + gx;
                if (cell->handler != NULL) {
                    e = &gLevelObjects[cell->object];
                    if (e->active != 0) {
                        hi = e->type >> 8;
                        if (st == 0 || hi >= 0x10) {
                            return 0;
                        }
                    }
                }
            }
        } else {
            return 0;
        }
    }
    return -1;
}

void drawColliderBox(Collider *obj, s16 color) {
    struct { s32 x; s32 z; } p[4];
    SVECTOR a;
    SVECTOR b;
    SVECTOR c;
    SVECTOR d;
    s16 ang;
    s32 w;
    s32 h;
    s16 cs;
    s16 sn;
    s32 cw;
    s32 sh;
    s32 ch;
    s32 sw;
    s32 dx;
    s32 dz;
    s16 i;

    ang = obj->rot.vy;
    w = obj->w;
    cs = gSinTable[(ang + 0x400) & 0xFFF];
    cw = cs * w;
    sn = gSinTable[(ang + 0x800) & 0xFFF];
    sh = sn * obj->d;
    ch = cs * obj->d;
    sw = sn * w;
    dx = (cw + sh) >> 12;
    p[0].x = obj->x - dx;
    dz = (sw - ch) >> 12;
    p[0].z = obj->z - dz;
    p[2].x = obj->x + dx;
    p[2].z = obj->z + dz;
    dx = (cw - sh) >> 12;
    p[1].x = obj->x - dx;
    dz = (sw + ch) >> 12;
    p[1].z = obj->z - dz;
    p[3].x = obj->x + dx;
    p[3].z = obj->z + dz;
    i = 0;
    do {
        a.vy = b.vy = obj->y;
        c.vy = d.vy = obj->y + obj->h;
        a.vx = c.vx = p[i].x;
        a.vz = c.vz = p[i].z;
        b.vx = d.vx = p[(i + 1) % 4].x;
        b.vz = d.vz = p[(i + 1) % 4].z;
        drawDebugLine(&a, &b, color);
        drawDebugLine(&a, &c, color);
        drawDebugLine(&c, &d, color);
        i++;
    } while (i < 4);
}

/* Grid list entries: object number in the low 16 bits, flags in the high 16. */
#define ENTRY_INDEX(e) ((e) & 0xFFFF)

#define ENTRY_FLAGS(e) ((e) >> 16)

#define ENTRY_FLAG_POS 1

void drawStaticColliders(SVECTOR *pos) {
    s16 *list;
    s16 id;
    s32 x = pos->vx + (gGridX << 9);
    s32 z = pos->vz + (gGridZ << 9);

    x /= 1024;
    z /= 1024;
    z *= 32;

    list = (s16 *)gColliderGrid[x + z];
    while ((id = *list++) != -1) {
        s32 e;

        drawColliderBox(&gStaticColliders[id], 1);
        e = ENTRY_INDEX(id);
        // Reconstructed: the flags are read from the already masked entry, so the test
        // is always false. Combine proves that and deletes it, but only after flow has
        // counted pos as live across the call, which is why the original keeps pos in a
        // saved register. The macro names, the flag and the store are guesses.
        if (ENTRY_FLAGS(e) & ENTRY_FLAG_POS) {
            pos->vy = 0;
        }
    }
}

void drawDynamicColliders(void) {
    SVECTOR unused;
    short i;

    if (gDynamicColliderCount != 0) {
        SetRotMatrix(&gViewMatrix);
        SetTransMatrix(&gViewMatrix);
        for (i = 0; i < gDynamicColliderCount; i++) {
            drawColliderBox(gDynamicColliders[i], 2);
        }
    }
}

void drawPathNode(s16 n, s16 side) {
    Collider box;
    SVECTOR from;
    s16 x[2] = {280, 40};
    u8 *col[2] = {gColorRed, gColorYellow};
    s16 kind[2] = {1, 4};
    s32 tmp;
    s16 i;
    s16 k;

    box.x = from.vx = gPathNodes[n].x;
    box.y = 0x400;
    box.z = from.vz = gPathNodes[n].z;
    box.y = from.vy = getFloorHeight(&box, &tmp, &tmp);
    box.w = 0x40 << side;
    box.h = 0x400;
    box.d = 0x40 << side;
    box.rot.vy = 0;
    from.vy += 0x200;
    drawColliderBox(&box, kind[side]);
    drawNumber(x[side], 0x40, n, 0x600, 0x200, col[side], gColorGrey);
    if (side == 0) {
        for (i = 0; i < 4; i++) {
            k = gPathNodes[n].links[i];
            if (k != -1) {
                drawNumber(x[side], i * 16 + 0x50, k, 0x600, 0x200, gColorGreen, gColorGrey);
                box.x = gPathNodes[k].x;
                box.y = 0x400;
                box.z = gPathNodes[k].z;
                box.y = getFloorHeight(&box, &tmp, &tmp);
                box.rot.vy = 0;
                drawColliderBox(&box, 2);
                box.y += 0x200;
                drawDebugLine(&from, (SVECTOR *)&box, 0);
            }
        }
    }
}

int isBlocked(SVECTOR *pos, s16 size) {
    Collider probe;

    probe.x = pos->vx;
    probe.y = pos->vy;
    probe.z = pos->vz;
    probe.rot.vy = 0;
    probe.w = size;
    probe.h = 0x400;
    probe.d = size;
    probe.hit = 0;
    probe.power = 0;
    collideDynamic(&probe);
    if (probe.hit != 0) {
        return -1;
    }
    collideStatic(&probe);
    return -(probe.hit != 0);
}
