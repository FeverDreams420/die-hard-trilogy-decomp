#include "common.h"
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
void func_80042538(Obj *o);
int abs(int);

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
    s32 xy1;
    s32 xy2;
} POLY_F3;

/* POLY_F4 with each x/y pair written as one word. */
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
    s32 xy1;
    s32 xy2;
    s32 xy3;
} PolyF4Packed;

void func_80040C68(SVECTOR **v, s16 shade) {
    PolyF4Packed *prim = gNextPrim;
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
    POLY_F3 *prim = gNextPrim;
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

typedef struct {
    char pad0[0x12];
    s16 unk12;
    char pad14[0x80];
    Unk80041178 sub;
} Unk80041104;

void func_80041104(Unk80041104 *p) {
    Unk80041178List *list = D_801F7D28->list;

    list->entries[list->count].id = gCurTask->id;
    list->entries[list->count].obj = &p->sub;
    list->count++;
    p->sub.unk10 = 0;
    p->sub.unk12 = 0;
    p->sub.unk14 = 0;
    p->sub.unk2C = 0;
    p->sub.unk2E = 0;
    p->sub.unkA = -p->unk12;
}

void func_80041178(Unk80041178 *o) {
    Unk80041178List *list = D_801F7D28->list;

    list->entries[list->count].id = gCurTask->id;
    list->entries[list->count].obj = o;
    list->count++;
    o->unk2A = 0;
    o->unk10 = 0;
    o->unk12 = 0;
    o->unk14 = 0;
    o->unk2C = 0;
    o->unkA = 0;
}

void func_800411E4(void) {
    void *task = createTask(func_8004121C, 1, 0x144);
    Unk80041178List *list;

    D_801F7D28 = task;
    list = *(Unk80041178List **)((u8 *)task + 0x1C);
    list->count = 0;
}

void func_8004121C(void) {
    Unk80041178List *list;
    Unk80041178 *a;
    Unk80041178 *b;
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

    list = (Unk80041178List *)gCurTask->vals;
    if (list->count < 2) {
        list->count = 0;
        return;
    }
    for (i = 0; i < list->count - 1; i++) {
        a = list->entries[i].obj;
        ay = (u16)a->y;
        atop = ay + (u16)a->unk1C;
        for (j = i + 1; j < list->count; j++) {
            b = list->entries[j].obj;
            if (b->y > atop) {
                continue;
            }
            dist = distanceXZ((Vec3s *)a, (Vec3s *)b);
            if (dist > 800) {
                continue;
            }
            ang = angleXZ((Vec3s *)a, (Vec3s *)b);
            t = ang + a->unkA;
            c = D_800854C0[t & 0x7FF];
            ra = c != 0 ? ((u32)a->unk18 << 12) / c : 0x200;
            c = D_800854C0[(t + 0x400) & 0x7FF];
            d = c != 0 ? ((u32)a->unk20 << 12) / c : 0x200;
            if (d < ra) {
                ra = d;
                a->unk2E = ((t + 0x400) & 0x7FF) - 0x400;
            } else {
                a->unk2E = (t & 0x7FF) - 0x400;
            }
            t = ang + b->unkA;
            c = D_800854C0[t & 0x7FF];
            rb = c != 0 ? ((u32)b->unk18 << 12) / c : 0x200;
            c = D_800854C0[(t + 0x400) & 0x7FF];
            d = c != 0 ? ((u32)b->unk20 << 12) / c : 0x200;
            if (d < rb) {
                rb = d;
                b->unk2E = ((t + 0x400) & 0x7FF) - 0x400;
            } else {
                b->unk2E = (t & 0x7FF) - 0x400;
            }
            sum = ra + rb;
            if (dist >= sum) {
                continue;
            }
            if (b->y + b->unk1C <= ay) {
                if (a->unk32 < b->y + b->unk1C) {
                    a->unk32 = b->y + b->unk1C;
                }
            } else {
                ra = sum - dist;
                t = ang;
                dx = (D_800854C0[t & 0xFFF] * (ra >> 1)) >> 12;
                dz = (D_800854C0[(t + 0x400) & 0xFFF] * (ra >> 1)) >> 12;
                a->unk2C++;
                a->unkA += a->unk2E;
                a->unk10 -= dx;
                a->unk14 += dz;
                b->unk10 += dx;
                b->unk14 -= dz;
                b->unk2C++;
                b->unkA += b->unk2E;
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
    RotTransPers((SVECTOR *)&D_800A2A10, (s32 *)&line->x0, &D_800A2EFC, &D_800A3394);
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
    D_800A300C = (Unk800418DC *)(hdr + 0x28);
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
    Unk800418DC *e;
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

void func_80041C48(Unk800436E4_Probe *probe) {
    s32 len[4];
    s32 dist[4];
    Unk800385F4_Pt pt[4];
    Unk800385F4_Pt push[4];
    Unk800385F4_Pt *p;
    Unk800385F4_Pt *q;
    Unk800418DC *b;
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
    top = probe->y + probe->unk1C;
    bot = probe->y;
    for (k = *list++; k != -1; k = *list++) {
        b = &D_800A300C[k];
        if (top < b->y) {
            continue;
        }
        h = b->y + b->h;
        if (b->angle == 0) {
            dx = probe->x - b->x;
            dz = probe->z - b->z;
            ox = probe->unk18 + b->w - abs(dx);
            oz = probe->unk20 + b->d - abs(dz);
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
                probe->unk12 = h - bot;
                continue;
            }
            if (oz < ox) {
                if (b->z >= probe->z) {
                    oz = -oz;
                }
                probe->unk14 += oz;
                probe->z += oz;
            } else {
                if (b->x >= probe->x) {
                    ox = -ox;
                }
                probe->unk10 += ox;
                probe->x += ox;
            }
            if (bot < b->y && top < h) {
                probe->unk12 = b->y - top;
            }
            probe->hit++;
            b->unk2C++;
        } else {
            a = D_800854C0[(b->angle + 0x400) & 0xFFF];
            cw = a * (b->w + 0xA0);
            c = D_800854C0[(b->angle + 0x800) & 0xFFF];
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
                probe->unk12 = h - bot;
                continue;
            }
            probe->x += push[bi].x;
            probe->z += push[bi].z;
            probe->unk10 += push[bi].x;
            probe->unk14 += push[bi].z;
            if (push[bi].x < 0) {
                probe->x--;
                probe->unk10--;
            } else {
                probe->x++;
                probe->unk10++;
            }
            if (push[bi].z < 0) {
                probe->z--;
                probe->unk14--;
            } else {
                probe->z++;
                probe->unk14++;
            }
            probe->hit++;
            if (bot < b->y && top < h) {
                probe->unk12 = b->y - top;
            }
        }
    }
}

void func_80042538(Obj *o) {
    D_800A5E90[D_800A2F3C] = o;
    o->f2C = 0;
    o->f2A = 0;
    D_800A2F3C++;
}

void func_80042570(Unk800436E4_Probe *probe) {
    s32 len[4];
    s32 dist[4];
    Unk800385F4_Pt pt[4];
    Unk800385F4_Pt push[4];
    Unk800418DC *b;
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
    top = probe->y + probe->unk1C;
    bot = probe->y;
    for (i = 0; i < D_800A2F3C; i++) {
        b = (Unk800418DC *)D_800A5E90[i];
        if (top < b->y || func_8002A3C4(probe, b) > range) {
            continue;
        }
        if (!(b->angle & 0x7FF)) {
            dx = probe->x - b->x;
            dz = probe->z - b->z;
            ox = probe->unk18 + b->w - abs(dx);
            oz = probe->unk20 + b->d - abs(dz);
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
                probe->unk14 += oz;
                probe->z += oz;
                b->unk14 -= oz;
            } else {
                if (b->x >= probe->x) {
                    ox = -ox;
                }
                probe->unk10 += ox;
                probe->x += ox;
                b->unk10 -= ox;
            }
        } else {
            a = D_800854C0[(b->angle + 0x400) & 0xFFF];
            cw = a * (b->w + 200);
            c = D_800854C0[(b->angle + 0x800) & 0xFFF];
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
            probe->unk10 += push[bi].x;
            probe->unk14 += push[bi].z;
            b->unk10 -= push[bi].x;
            b->unk14 -= push[bi].z;
        }
        probe->hit++;
        if (probe->unk28 == 0) {
            b->unk2C++;
        }
        if (probe->unk34 != 0) {
            b->unk2C++;
            b->unk36 = probe->unk36;
            b->unk2A += probe->unk34;
        }
    }
}

s16 func_80042DD0(Vec3s *from, Vec3s *to, s32 strict) {
    Unk800436E4_Probe probe;
    SVECTOR unused[3];
    GridCell *cell;
    Unk800584A4 *e;
    u32 dist;
    s32 steps;
    s16 dx, dy, dz;
    s16 i, f;
    s16 st;
    s16 gx, gz;
    s16 hi;

    st = strict;
    probe.unk18 = 200;
    probe.unk1C = 100;
    probe.unk20 = 200;
    probe.unkA = 0;
    probe.hit = 0;
    probe.unk28 = 1;
    probe.unk34 = 0;
    dx = from->x - to->x;
    dy = from->y - to->y;
    dz = from->z - to->z;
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
        probe.x = from->x - ((dx * f) >> 12);
        probe.y = from->y - ((dy * f) >> 12) + 0x280;
        probe.z = from->z - ((dz * f) >> 12);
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
                if (cell->unk4 != NULL) {
                    e = &D_800A3564[cell->unkA];
                    if (e->unk2A != 0) {
                        hi = e->unk28 >> 8;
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

void func_800430AC(Obj *obj, s16 arg1) {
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

    ang = obj->fA;
    w = obj->f18;
    cs = D_800854C0[(ang + 0x400) & 0xFFF];
    cw = cs * w;
    sn = D_800854C0[(ang + 0x800) & 0xFFF];
    sh = sn * obj->f20;
    ch = cs * obj->f20;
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
        c.vy = d.vy = obj->y + obj->f1C;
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

void func_80043308(Vec3s *pos) {
    s16 *list;
    s16 id;
    s32 x = pos->x + (D_800A79F2 << 9);
    s32 z = pos->z + (D_800A79F4 << 9);

    x /= 1024;
    z /= 1024;
    z *= 32;

    list = (s16 *)D_800A32B4[x + z];
    while ((id = *list++) != -1) {
        s32 e;

        func_800430AC((Obj *)&D_800A300C[id], 1);
        e = ENTRY_INDEX(id);
        // Reconstructed: the flags are read from the already masked entry, so the test
        // is always false. Combine proves that and deletes it, but only after flow has
        // counted pos as live across the call, which is why the original keeps pos in a
        // saved register. The macro names, the flag and the store are guesses.
        if (ENTRY_FLAGS(e) & ENTRY_FLAG_POS) {
            pos->y = 0;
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

typedef struct {
    s16 x, y, z;
    u8 pad6[4];
    s16 angle;
    u8 padC[0xC];
    s32 w;
    s32 h;
    s32 d;
    u8 pad24[0x14];
} Unk80043498_Box;

void func_80043498(s16 n, s16 side) {
    Unk80043498_Box box;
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
    box.angle = 0;
    from.vy += 0x200;
    func_800430AC((Obj *)&box, kind[side]);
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
                box.angle = 0;
                func_800430AC((Obj *)&box, 2);
                box.y += 0x200;
                func_8004161C(&from, (SVECTOR *)&box, 0);
            }
        }
    }
}

int func_800436E4(SVECTOR *pos, s16 arg1) {
    Unk800436E4_Probe probe;

    probe.x = pos->vx;
    probe.y = pos->vy;
    probe.z = pos->vz;
    probe.unkA = 0;
    probe.unk18 = arg1;
    probe.unk1C = 0x400;
    probe.unk20 = arg1;
    probe.hit = 0;
    probe.unk34 = 0;
    func_80042570(&probe);
    if (probe.hit != 0) {
        return -1;
    }
    func_80041C48(&probe);
    return -(probe.hit != 0);
}
