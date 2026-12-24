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

extern s16 D_80080CB8[];
extern s16 D_800A32FC;
void func_8004121C(void);

INCLUDE_DATA("asm/dh1/nonmatchings/level/collision", D_80080CB8);
int abs(int);

/* POLY_F4 with each x/y pair written as one word. */
void func_80040C68(SVECTOR **v, s16 shade) {
    PackedF4 *prim = gNextPrim;
    u32 *ot;

    D_800A326C = RotTransPers4(v[3], v[2], v[1], v[0], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &D_800A2EFC, &D_800A3394);
    D_800A326C = gteMaxSz4();
    if (D_800A326C >= 8) {
        if (func_800711AC(prim->xy0, prim->xy1, prim->xy3) <= 0) {
            shade >>= 1;
        }
        prim->r0 = shade;
        prim->g0 = shade;
        prim->b0 = shade;
        setlen(prim, 5);
        setcode(prim, 0x2A);
        ot = gCurOt + D_800A326C;
        if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
            AddPrim(ot, prim);
        }
        prim++;
        gNextPrim = prim;
    }
}

void func_80040D98(SVECTOR **v, u8 shade) {
    PackedF3 *prim = gNextPrim;
    u32 *ot;

    if (RotNclip3(v[2], v[1], v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800A2EFC, &D_800A326C, &D_800A3394) > 0) {
        D_800A326C = gteMaxSz3();
        if (D_800A326C >= 8) {
            prim->r0 = shade;
            prim->g0 = shade;
            prim->b0 = shade;
            setlen(prim, 4);
            setcode(prim, 0x20);
            ot = gCurOt + D_800A326C;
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

void func_80040E94(SVECTOR **v, s16 shade) {
    LINE_F4 *prim = gNextPrim;
    u32 *ot;

    D_800A326C = RotTransPers4(v[3], v[2], v[1], v[0], &prim->xy0, &prim->xy1, &prim->xy2, &prim->xy3, &D_800A2EFC, &D_800A3394);
    D_800A326C = gteMaxSz4();
    if (D_800A326C >= 8) {
        if (func_800711AC(prim->xy0, prim->xy1, prim->xy2) > 0) {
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
        ot = gCurOt + D_800A326C;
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

void func_80040FF4(SVECTOR **v, u8 shade) {
    LINE_F3 *prim = gNextPrim;
    u32 *ot;

    if (RotNclip3(v[2], v[1], v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800A2EFC, &D_800A326C, &D_800A3394) > 0) {
        D_800A326C = gteMaxSz3();
        if (D_800A326C >= 8) {
            s16 c = shade;
            prim->r0 = 0;
            prim->g0 = ~c;
            prim->b0 = c;
            setlen(prim, 5);
            setcode(prim, 0x48);
            prim->pad = 0x55555555;
            ot = gCurOt + D_800A326C;
            if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                AddPrim(ot, prim);
            }
            prim++;
            gNextPrim = prim;
        }
    }
}

void func_80041104(Actor *p) {
    ColliderList *list = D_801F7D28->list;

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

void func_80041178(Collider *o) {
    ColliderList *list = D_801F7D28->list;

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

void func_800411E4(void) {
    struct Task *task = createTask(func_8004121C, 1, 0x144);
    ColliderList *list;

    D_801F7D28 = task;
    list = *(ColliderList **)&task->vals;
    list->count = 0;
}

void func_8004121C(void) {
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
            c = D_800854C0[t & 0x7FF];
            ra = c != 0 ? ((u32)a->w << 12) / c : 0x200;
            c = D_800854C0[(t + 0x400) & 0x7FF];
            d = c != 0 ? ((u32)a->d << 12) / c : 0x200;
            if (d < ra) {
                ra = d;
                a->turn = ((t + 0x400) & 0x7FF) - 0x400;
            } else {
                a->turn = (t & 0x7FF) - 0x400;
            }
            t = ang + b->rot.vy;
            c = D_800854C0[t & 0x7FF];
            rb = c != 0 ? ((u32)b->w << 12) / c : 0x200;
            c = D_800854C0[(t + 0x400) & 0x7FF];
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
                dx = (D_800854C0[t & 0xFFF] * (ra >> 1)) >> 12;
                dz = (D_800854C0[(t + 0x400) & 0xFFF] * (ra >> 1)) >> 12;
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

void func_8004161C(SVECTOR *a, SVECTOR *b, s16 color) {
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
    D_800A349C.vx = a->vx - gCameraPos.vx;
    D_800A349C.vy = a->vy - gCameraPos.vy;
    D_800A349C.vz = a->vz - gCameraPos.vz;
    ApplyMatrix(&D_801C0B64, &D_800A349C, &D_801C1EC4);
    SetRotMatrix(&D_801C0B64);
    func_80070C9C(&D_801FB868, &D_801C1EC4);
    SetTransMatrix(&D_801FB868);
    RotTransPers(&D_800A2A10, (s32 *)&line->x0, &D_800A2EFC, &D_800A3394);
    d.vx = b->vx - a->vx;
    d.vy = b->vy - a->vy;
    d.vz = b->vz - a->vz;
    RotTransPers(&d, (s32 *)&line->x1, &D_800A2EFC, &D_800A3394);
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

void func_800418DC(void *file) {
    s16 corners[8][2] = {
        { 64, 64 }, { -64, 64 }, { -64, -64 }, { 64, -64 },
        { 128, 128 }, { -128, 128 }, { -128, -128 }, { 128, -128 },
    };
    u8 *hdr;
    s16 dx, dy, dz;
    u32 i;

    hdr = getPackEntry(file, 2);
    D_800A300C = (Collider *)(hdr + 0x28);
    D_800A32FC = ((s16 *)hdr)[2];
    switch (D_800A307C) {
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
    dy += D_80080A18[D_800A307C];
    for (i = 0; i < D_800A32FC; i++) {
        D_800A300C[i].x += dx;
        D_800A300C[i].y += dy;
        D_800A300C[i].z += dz;
    }
    for (i = 0; i < 0x400; i++) {
        D_800A32B4[i] += D_800A2FDC;
    }
}

void func_80041AB4(void) {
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

    list = (s16 *)D_800A2FDC;
    for (gz = 0; gz < 32; gz++) {
        for (gx = 0; gx < 32; gx++) {
            cz = (gz << 10) + half;
            cx = (gx << 10) + half;
            cx -= D_800A79F0.x << 9;
            cz -= D_800A79F0.z << 9;
            D_800A32B4[n++] = (s32)list;
            for (k = 0; k < D_800A32FC; k++) {
                e = &D_800A300C[k];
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

void func_80041C48(Collider *probe) {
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
    gx = probe->x + (D_800A79F0.x << 9);
    gz = probe->z + (D_800A79F0.z << 9);
    gx /= 1024;
    gz /= 1024;
    cell = gx + gz * 32;
    if (cell >= 0x400) {
        return;
    }
    list = (s16 *)D_800A32B4[cell];
    top = probe->y + probe->h;
    bot = probe->y;
    for (k = *list++; k != -1; k = *list++) {
        b = &D_800A300C[k];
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
            a = D_800854C0[(b->rot.vy + 0x400) & 0xFFF];
            cw = a * (b->w + 0xA0);
            c = D_800854C0[(b->rot.vy + 0x800) & 0xFFF];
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

void func_80042538(Collider *o) {
    D_800A5E90[D_800A2F3C] = o;
    o->hit = 0;
    o->damage = 0;
    D_800A2F3C++;
}

void func_80042570(Collider *probe) {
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
    if (D_800A2F3C == 0) {
        return;
    }
    if (abs(probe->x) >= 0x4000 || abs(probe->z) >= 0x4000) {
        return;
    }
    top = probe->y + probe->h;
    bot = probe->y;
    for (i = 0; i < D_800A2F3C; i++) {
        b = D_800A5E90[i];
        if (top < b->y || func_8002A3C4(probe, b) > range) {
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
            a = D_800854C0[(b->rot.vy + 0x400) & 0xFFF];
            cw = a * (b->w + 200);
            c = D_800854C0[(b->rot.vy + 0x800) & 0xFFF];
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

s16 func_80042DD0(SVECTOR *from, SVECTOR *to, s32 strict) {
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
        f = D_80080CB8[i];
        probe.x = from->vx - ((dx * f) >> 12);
        probe.y = from->vy - ((dy * f) >> 12) + 0x280;
        probe.z = from->vz - ((dz * f) >> 12);
        probe.hit = 0;
        func_80041C48(&probe);
        // The first hit's return 0 is written as an else so that its block ends the loop
        // body, right after the strict test. loop moves a "jump over return" block out of
        // the loop to the nearest barrier, which put it between the distance test and the
        // code after it; that hid the distance test's return 0 from cross-jumping (no
        // jump-around-jump), so jump2 merged every return 0 into the distance test's copy
        // instead of into the one inside the loop.
        if (probe.hit == 0) {
            func_80042570(&probe);
            if (probe.hit != 0) {
                gx = (probe.x >> 9) + D_800A79F0.x;
                gz = (probe.z >> 9) + D_800A79F0.z;
                cell = D_800A79F0.cells + D_800A79F0.w * gz + gx;
                if (cell->handler != NULL) {
                    e = &D_800A3564[cell->object];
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

void func_800430AC(Collider *obj, s16 arg1) {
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
    cs = D_800854C0[(ang + 0x400) & 0xFFF];
    cw = cs * w;
    sn = D_800854C0[(ang + 0x800) & 0xFFF];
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
        func_8004161C(&a, &b, arg1);
        func_8004161C(&a, &c, arg1);
        func_8004161C(&c, &d, arg1);
        i++;
    } while (i < 4);
}

/* Grid list entries: object number in the low 16 bits, flags in the high 16. */
#define ENTRY_INDEX(e) ((e) & 0xFFFF)

#define ENTRY_FLAGS(e) ((e) >> 16)

#define ENTRY_FLAG_POS 1

void func_80043308(SVECTOR *pos) {
    s16 *list;
    s16 id;
    s32 x = pos->vx + (D_800A79F2 << 9);
    s32 z = pos->vz + (D_800A79F4 << 9);

    x /= 1024;
    z /= 1024;
    z *= 32;

    list = (s16 *)D_800A32B4[x + z];
    while ((id = *list++) != -1) {
        s32 e;

        func_800430AC(&D_800A300C[id], 1);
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

void func_800433F4(void) {
    SVECTOR unused;
    short i;

    if (D_800A2F3C != 0) {
        SetRotMatrix(&D_801C0B64);
        SetTransMatrix(&D_801C0B64);
        for (i = 0; i < D_800A2F3C; i++) {
            func_800430AC(D_800A5E90[i], 2);
        }
    }
}

void func_80043498(s16 n, s16 side) {
    Collider box;
    SVECTOR from;
    s16 x[2] = {280, 40};
    u8 *col[2] = {D_800A2A3C, D_800A2A4C};
    s16 kind[2] = {1, 4};
    s32 tmp;
    s16 i;
    s16 k;

    box.x = from.vx = D_800A3084[n].x;
    box.y = 0x400;
    box.z = from.vz = D_800A3084[n].z;
    box.y = from.vy = func_80023E80(&box, &tmp, &tmp);
    box.w = 0x40 << side;
    box.h = 0x400;
    box.d = 0x40 << side;
    box.rot.vy = 0;
    from.vy += 0x200;
    func_800430AC(&box, kind[side]);
    drawNumber(x[side], 0x40, n, 0x600, 0x200, col[side], D_800A2A34);
    if (side == 0) {
        for (i = 0; i < 4; i++) {
            k = D_800A3084[n].links[i];
            if (k != -1) {
                drawNumber(x[side], i * 16 + 0x50, k, 0x600, 0x200, D_800A2A38, D_800A2A34);
                box.x = D_800A3084[k].x;
                box.y = 0x400;
                box.z = D_800A3084[k].z;
                box.y = func_80023E80(&box, &tmp, &tmp);
                box.rot.vy = 0;
                func_800430AC(&box, 2);
                box.y += 0x200;
                func_8004161C(&from, (SVECTOR *)&box, 0);
            }
        }
    }
}

int func_800436E4(SVECTOR *pos, s16 arg1) {
    Collider probe;

    probe.x = pos->vx;
    probe.y = pos->vy;
    probe.z = pos->vz;
    probe.rot.vy = 0;
    probe.w = arg1;
    probe.h = 0x400;
    probe.d = arg1;
    probe.hit = 0;
    probe.power = 0;
    func_80042570(&probe);
    if (probe.hit != 0) {
        return -1;
    }
    func_80041C48(&probe);
    return -(probe.hit != 0);
}
