#include "common.h"
#include "psyq/libcd.h"
#include "psyq/libetc.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "psyq/stdio.h"
#include "task.h"
#include "dh1/cd.h"
#include "dh1/gun.h"
#include "dh1/object.h"
#include "dh1/psyq.h"
#include "dh1/world.h"
#include "dh1/actor/enemy.h"
#include "dh1/engine/exe_load.h"
#include "dh1/engine/sound.h"
#include "dh1/engine/task.h"
#include "dh1/gfx/model.h"
#include "dh1/level/collision.h"
#include "dh1/level/level_load.h"
#include "dh1/level/path.h"
#include "dh1/main.h"
#include "dh1/object/level_object.h"
#include "dh1/object/scenery.h"
#include "dh1/ui/title.h"

void func_8003FD70(void);
void func_80040160(void);

long SpuIsTransferCompleted(long flag);
extern char D_8007ABFC[];
extern char D_8007AC20[];
extern char D_8007AC34[];
extern char D_8007AC48[];
extern s16 D_800809E4[];
extern volatile s16 D_800A2F84;
extern volatile s16 D_800A2F94;
extern s16 D_800A2FA4;
extern u16 *D_800A3004;
extern u16 D_800A30BC;
extern volatile s16 D_800A3124;
extern u32 *D_800A3254;
extern volatile s16 D_800A334C;
extern u16 D_800A3434;
extern volatile s16 D_800A345C;
extern volatile s16 D_800A34E4;
void func_8003F9F8();
void func_80040010(void *file);

INCLUDE_DATA("asm/dh1/nonmatchings/level/level_load", D_800809E4);

INCLUDE_DATA("asm/dh1/nonmatchings/level/level_load", D_80080A18);

INCLUDE_DATA("asm/dh1/nonmatchings/level/level_load", D_80080A4C);

INCLUDE_DATA("asm/dh1/nonmatchings/level/level_load", D_80080A50);

INCLUDE_DATA("asm/dh1/nonmatchings/level/level_load", D_80080A54);

INCLUDE_DATA("asm/dh1/nonmatchings/level/level_load", D_80080AEC);

INCLUDE_DATA("asm/dh1/nonmatchings/level/level_load", D_80080AF0);

INCLUDE_DATA("asm/dh1/nonmatchings/level/level_load", D_80080AF4);
extern void *D_800A3154;

INCLUDE_RODATA("asm/dh1/nonmatchings/level/level_load", D_8007ABFC);

INCLUDE_RODATA("asm/dh1/nonmatchings/level/level_load", D_8007AC20);

INCLUDE_RODATA("asm/dh1/nonmatchings/level/level_load", D_8007AC34);

INCLUDE_RODATA("asm/dh1/nonmatchings/level/level_load", D_8007AC48);

void func_8003E3CC(void) {
    u8 result[8];

    CdSync(0, result);
    CdControl(10, 0, result);
    CdSync(0, result);
    CdInit();
}

typedef struct {
    s32 offset;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} PackEntry;

typedef struct {
    s32 count;
    PackEntry entries[1];
} Pack;

void *getPackEntry(void *data, s16 i) {
    Pack *pack = data;
    return (u8 *)pack + pack->entries[i].offset;
}

u32 func_8003E42C(void *data, s16 i) {
    return ((Pack *)data)->entries[i].unk4;
}

s32 func_8003E444(void *data, s16 i) {
    return ((Pack *)data)->entries[i].unk8;
}

s32 func_8003E45C(void *data, s16 i) {
    return ((Pack *)data)->entries[i].unkC;
}

void func_8003E474(void) {
}

void func_8003E47C(void) {
    D_800A2F84 = 20;
}

void func_8003E490(void) {
    printf(D_8007ABFC);
    ResetGraph(3);
    PadStop();
    StopPAD();
    func_80076F04();
    flushICache();
    func_8006B188(1);
}

void func_8003E4E8(void) {
    u8 unused[8];
    u8 result[8];
    CdFileEntry *e;
    s16 r;

    if (D_800A345C != 0) {
        r = CdSync(1, result);
        printf(D_8007AC20, result[0]);
        printf(D_8007AC34, r);
        if (r == 5) {
            D_800A334C = 601;
        } else if (r == 2) {
            ResetCallback();
            CdReadCallback(func_8003E47C);
            CdRead((u32)(((CdFileEntry *)D_800A2C0C)[D_800A3124].size + 0x7FF) >> 11, D_800A3254, 0x80);
            D_800A345C = 0;
        }
    }
    if (D_800A2F84 != 0) {
        D_800A2F84--;
        if (D_800A2F84 == 0) {
            flushICache();
            D_800A2FA4 = 0;
            gCurTask->func = D_800A34A4;
            return;
        }
    }
    D_800A334C++;
    if (D_800A334C >= 601) {
        printf(D_8007AC48);
        D_800A34E4++;
        if (D_800A34E4 >= 4) {
            func_8003E490();
        }
        D_800A334C = 0;
        D_800A2F84 = 0;
        ResetCallback();
        CdReadCallback(NULL);
        if (D_800A2F94 != 0) {
            D_800A345C = 100;
            D_800A2F94 = 0;
        } else {
            D_800A345C = 25;
        }
        e = &((CdFileEntry *)D_800A2C0C)[D_800A3124];
        func_8003E3CC();
        CdControl(0x15, e->loc, 0);
    }
}

void func_8003E77C(void *dest, s32 arg1) {
    s32 file;

    D_800A34E4 = 0;
    D_800A334C = 0;
    D_800A2F84 = 0;
    file = arg1;
    D_800A2FA4 = file;
    ResetCallback();
    if (D_800A2F94 != 0) {
        D_800A345C = 100;
    } else {
        D_800A345C = 30;
    }
    D_800A3124 = file;
    D_800A3254 = dest;
    if (((CdFileEntry *)D_800A2C0C)[(s16)file].size == 0) {
        func_8003E490();
    }
    CdControl(0x15, ((CdFileEntry *)D_800A2C0C)[(s16)file].loc, 0);
    D_800A2F94 = 0;
}

void func_8003E85C(void) {
    LevelLoader *data;

    D_800A2FFC = 0;
    data = (LevelLoader *)gCurTask->vals;
    D_800A2F54 = 7;
    D_800A33E4 = D_800A310C;
    D_800A3154 = func_8001FE84(0x8400);
    D_800A340C = func_8001FE84(0x10000);
    D_800A30B4 = func_8001FE84(0xF0);
    D_800A3564 = func_8001FE84(D_800809E4[D_800A307C] * 180);
    D_800A2F94 = -1;
    CdReadCallback(func_8003E47C);
    func_8003E77C(D_800A33E4, D_800A307C + 0x55);
    data->step = 0;
    D_800A34A4 = func_8003F9F8;
    gCurTask->func = func_8003E4E8;
}

void func_8003E970(void) {
    LevelLoader *data = (LevelLoader *)gCurTask->vals;
    s16 *file = data->models;
    s16 end = *file;
    s16 done = 0;
    s16 i;

    if (data->index + 50 < *file) {
        end = data->index + 50;
    } else {
        done = -1;
    }
    for (i = data->index; i < end; i++) {
        D_801D70F0[i] = D_800A33E4;
        D_800A33E4 = func_8003219C(getPackEntry(file, i), D_800A33E4);
    }
    data->index = end;
    if (done) {
        gCurTask->func = func_8003F9F8;
    }
}

void func_8003EA9C(void *file) {
    u16 *p;

    D_800A3004 = p = getPackEntry(file, 0);
    D_800A2F5C = p + 3;
    D_800A79FE = *p;
}

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad6;
} MapVert;

typedef struct {
    MapVert *v[4];
    u16 shade;
    u16 flags;
} MapFace;

typedef struct {
    u8 pad0[4];
    u16 w;
    u8 pad6[2];
    u16 h;
    u8 padA[2];
    s32 nfaces;
    s32 nverts;
    MapFace faces[1];
} MapHdr;

void func_8003EAE0(void *file) {
    MapHdr *hdr = getPackEntry(file, 3);
    MapFace *f;
    MapVert *verts;
    GridCell *c;
    MapVert *a;
    MapVert *b;
    s32 i;
    s32 j;
    s16 k;
    s16 dx;
    s16 dz;
    u16 w;
    u16 h;
    s32 nv;
    GridCell *vc;
    s16 t;

    w = hdr->w;
    D_800A79F0.w = w;
    h = hdr->h;
    D_800A79F0.h = h;
    D_800A79F0.nfaces = hdr->nfaces;
    nv = hdr->nverts;
    D_800A79F0.unk0 = 1;
    f = D_800A79F0.faces = hdr->faces;
    D_800A79F0.cells = (GridCell *)&f[D_800A79F0.nfaces];
    vc = &D_800A79F0.cells[D_800A79F0.w * D_800A79F0.h];
    D_800A79F0.z = D_800A79F0.h >> 1;
    D_800A79F0.width = w << 9;
    D_800A79F0.depth = h << 9;
    D_800A79F0.x = D_800A79F0.w >> 1;
    D_800A79F0.nverts = nv;
    D_800A79F0.verts = (MapVert *)vc;
    verts = D_800A79F0.verts;
    c = D_800A79F0.cells;
    for (i = 0; i < D_800A79F0.nverts; i++) {
        verts[i].y += D_80080A18[D_800A307C];
    }
    i = D_800A79F0.w * D_800A79F0.h;
    while (i--) {
        c->handler = 0;
        if ((s32)c->faces == -1) {
            c->faces = NULL;
        } else {
            c->faces = (ModelFace *)&f[(s32)c->faces];
        }
        c++;
    }
    for (i = 0; i < D_800A79F0.nfaces; i++, f++) {
        D_801D72F0[f->flags & 0x1F]++;
        j = (s32)f->v[0];
        f->v[0] = &verts[j];
        j = (s32)f->v[1];
        f->v[1] = &verts[j];
        j = (s32)f->v[2];
        f->v[2] = &verts[j];
        if ((s32)f->v[3] == -1) {
            f->v[3] = f->v[2];
        } else {
            f->v[3] = &verts[(s32)f->v[3]];
        }
        k = (s16)f->flags >> 9;
        if (D_800A307C == 0) {
            if (k != 0) {
                k--;
            }
        } else if (k == 8) {
            k = 7;
        }
        f->flags = (k << 8) | (f->flags & 0xFF);
        if (f->shade == 0) {
            f->flags |= (randRange(15) << 8) + 4;
            randRange(15);
            f->shade = 0x7F;
            f->flags |= 0x304;
        }
        f->shade *= 44;
        t = f->flags & 0x1F;
        if (t >= 30) {
            a = f->v[1];
            b = f->v[0];
            dx = (a->x - b->x) >> 1;
            dz = (a->z - b->z) >> 1;
            f->v[0]->x += dx;
            f->v[0]->z += dz;
            f->v[1]->x = SquareRoot0(dx * dx + dz * dz);
        } else if (t == 15) {
            f->flags = (f->flags & 0xFF00) | 2;
        }
    }
}

void func_8003EEA8(void *file) {
    PathNode *node;
    u32 count;
    u32 n;
    s16 i;

    D_800A3084 = getPackEntry(file, 1);
    count = func_8003E42C(file, 1) >> 5;
    i = 0;
    while (1) {
        n = count--;
        if (n == 0) break;
        node = &D_800A3084[i];
        i++;
        node->x -= D_800A79F0.x << 9;
        node->z -= D_800A79F0.z << 9;
        node->liftYaw = 0;
        node->liftModel = 0;
        node->liftY = 0;
        node->liftBusy = 0;
    }
    D_800A31DC = i;
}

typedef struct {
    u16 n;
    s32 off;
} PackSection;

void func_8003EF64(void *file) {
    PackSection *hdr;
    u16 *src;
    s16 i;

    hdr = getPackEntry(file, 4);
    D_800A3474 = (u8 *)hdr + hdr[0].off;
    D_800A2F1C = (u8 *)hdr + hdr[1].off;
    src = (u16 *)((u8 *)hdr + hdr[2].off);
    D_800A32EC = (u8 *)hdr + hdr[3].off;
    D_800A2F6C = hdr[0].n;
    D_800A30BC = hdr[1].n;
    D_800A3434 = hdr[3].n;
    D_800A324C = hdr[2].n;
    for (i = 0; i < D_800A324C; i++) {
        D_800A30B4[i].headTex = src[0] * 0x2C;
        D_800A30B4[i].shirtTex = src[1] * 0x2C;
        D_800A30B4[i].legsTex = src[2] * 0x2C;
        D_800A30B4[i].shoesTex = src[3] * 0x2C;
        D_800A30B4[i].overlayTex = src[4] * 0x2C;
        D_800A30B4[i].bodyType = src[5];
        src += 6;
    }
}

typedef struct {
    s16 dx, dz;
    s16 w, d;
    s16 yaw;
} PanelBox;

/* LevelObject from 0x2C: a vertical quad, four corner pointers and the corners. */
extern PanelBox D_80080A4C[], D_80080AEC[];
extern void (*D_8008008C[])(LevelObject *obj, s32 type, s32 variant);

#define OBJ D_800A3564[D_800A301C]

void func_8003F0E4(void) {
    LevelLoader *vals;
    u16 *script;
    LevelObject *obj;
    WallPanel *quad;
    GridCell *cell;
    s16 left;
    s16 tmp;
    s16 tmp2;
    s16 code;
    s32 type;
    s32 variant;
    s32 hi;
    s16 bits;
    s16 alt;
    u16 shade;
    u16 x, z;
    u16 next;
    s16 done;

    vals = (LevelLoader *)gCurTask->vals;
    script = vals->objects;
    D_800A301C = vals->index;
    left = 50;
    if (D_800A301C < D_800A3074) {
        do {
            obj = &OBJ;
            obj->active = -1;
            obj->pos.vx = *script++ - (D_800A79F0.x << 9);
            obj->pos.vy = 0x400;
            obj->pos.vz = *script++ - (D_800A79F0.z << 9);
            code = *script;
            obj->type = code;
            script += 2;
            tmp = obj->pos.vx + (D_800A79F0.x << 9);
            tmp2 = obj->pos.vz + (D_800A79F0.z << 9);
            tmp /= 1024;
            obj->box.cell = tmp + ((tmp2 / 1024) << 5);
            hi = (s16)code >> 8;
            OBJ.pos.vy = func_80023E80(obj, (s32 *)&tmp, (s32 *)&tmp);
            OBJ.col = (OBJ.pos.vx >> 9) + D_800A79F0.x;
            OBJ.row = (OBJ.pos.vz >> 9) + D_800A79F0.z;
            cell = D_800A79F0.cells + D_800A79F0.w * (u16)OBJ.row + (u16)OBJ.col;
            type = hi;
            cell->handler = D_80080254[type];
            variant = (u16)code;
            variant &= 0xFF;
            bits = variant;
            cell->object = D_800A301C;
            OBJ.box.attacker = D_800A301C;
            code = type;
            if (type < 0x30) {
                alt = type >= 0x20 ? -1 : 0;
                do {
                    shade = OBJ.type >> 12;
                    code &= 0xF;
                    quad = &OBJ.part.panel;
                    x = OBJ.pos.vx & ~0x1FF;
                    OBJ.pos.vx = x + 0x100;
                    z = OBJ.pos.vz & ~0x1FF;
                    OBJ.pos.vz = z + 0x100;
                    if (alt) {
                        tmp = (D_800804BC[code].x0 - D_800804BC[code].x1) >> 1;
                    } else {
                        tmp = (D_8008041C[code].x0 - D_8008041C[code].x1) >> 1;
                    }
                    OBJ.box.h = 0xBD3;
                    OBJ.box.y = OBJ.pos.vy;
                    if (alt) {
                        OBJ.box.x = x + D_80080AEC[code].dx;
                        OBJ.box.z = z + D_80080AEC[code].dz;
                        OBJ.box.w = D_80080AEC[code].w;
                        OBJ.box.d = D_80080AEC[code].d;
                        OBJ.box.rot.vy = D_80080AEC[code].yaw;
                    } else {
                        OBJ.box.x = x + D_80080A4C[code].dx;
                        OBJ.box.z = z + D_80080A4C[code].dz;
                        OBJ.box.w = D_80080A4C[code].w;
                        OBJ.box.d = D_80080A4C[code].d;
                        OBJ.box.rot.vy = D_80080A4C[code].yaw;
                    }
                    OBJ.box.damage = 0;
                    quad->tex = D_8008055C[(bits >> 4) & 3][shade] * 44;
                    quad->clut = 0x300;
                    quad->strength = bits >> 6;
                    if (alt) {
                        quad->corner[0].vx = quad->corner[3].vx = x + D_800804BC[code].x0;
                        quad->corner[0].vz = quad->corner[3].vz = z + D_800804BC[code].z0;
                        quad->corner[1].vx = quad->corner[2].vx = x + D_800804BC[code].x1;
                        quad->corner[1].vz = quad->corner[2].vz = z + D_800804BC[code].z1;
                    } else {
                        quad->corner[0].vx = quad->corner[3].vx = x + D_8008041C[code].x0;
                        quad->corner[0].vz = quad->corner[3].vz = z + D_8008041C[code].z0;
                        quad->corner[1].vx = quad->corner[2].vx = x + D_8008041C[code].x1;
                        quad->corner[1].vz = quad->corner[2].vz = z + D_8008041C[code].z1;
                    }
                    quad->corner[0].vy = quad->corner[1].vy = OBJ.pos.vy;
                    quad->corner[2].vy = quad->corner[3].vy = D_80080574[bits & 0xF] + D_80080A18[D_800A307C];
                    quad->v[0] = &quad->corner[0];
                    quad->v[1] = &quad->corner[1];
                    quad->v[2] = &quad->corner[2];
                    quad->v[3] = &quad->corner[3];
                    quad->paired = 0;
                    OBJ.box.damage = 0;
                    next = alt ? D_800804BC[code].next : D_8008041C[code].next;
                    if (next) {
                        quad->paired = -1;
                        if (alt) {
                            D_800A3564[D_800A301C + 1].type = code = D_800804BC[code].next | (OBJ.type & 0xF0FF);
                        } else {
                            D_800A3564[D_800A301C + 1].type = code = D_8008041C[code].next | (OBJ.type & 0xF0FF);
                        }
                        code = (s16)code >> 8;
                        done = 0;
                        alt = 0;
                        D_800A3564[D_800A301C + 1].active = -1;
                        D_800A3564[D_800A301C + 1].pos.vx = OBJ.pos.vx;
                        D_800A3564[D_800A301C + 1].pos.vy = OBJ.pos.vy;
                        D_800A3564[D_800A301C + 1].pos.vz = OBJ.pos.vz;
                        D_800A3564[D_800A301C + 1].col = OBJ.col;
                        D_800A3564[D_800A301C + 1].row = OBJ.row;
                        D_800A301C++;
                        D_800A3074++;
                    } else {
                        done = 1;
                    }
                } while (!done);
            } else {
                D_8008008C[type](&OBJ, type, variant);
                // FAKE: unused result; keeps variant live across the call above (s0)
                if (variant != bits) {
                    type = 0;
                }
            }
            // FAKE: unused result; keeps bits live across the handler call (s4)
            if (bits == 0) {
                type = 0;
            }
            left--;
        } while (left != 0 && ++D_800A301C < D_800A3074);
    }
    vals->objects = script;
    vals->index = D_800A301C + 1;
    if (D_800A301C >= D_800A3074) {
        gCurTask->func = func_8003F9F8;
    }
}

void func_8003F9F8(void) {
    LevelLoader *d = (LevelLoader *)gCurTask->vals;
    s16 i;

    switch (d->step) {
    case 0:
        func_80040010(D_800A33E4);
        break;
    case 1:
        D_800A339C = func_800504F0(0x28, getPackEntry(D_800A33E4, 4));
        break;
    case 2:
        if (SpuIsTransferCompleted(0) == 0) {
            return;
        }
        for (i = 0; i < 32; i++) {
            D_801D72F0[i] = 0;
        }
        d->index = 0;
        d->models = getPackEntry(D_800A33E4, 3);
        gCurTask->func = func_8003E970;
        break;
    case 3:
        func_8003E77C(D_800A33E4, D_800A307C + 0x6E);
        D_800A34A4 = func_8003F9F8;
        gCurTask->func = func_8003E4E8;
        break;
    case 4:
        func_8003EA9C(D_800A33E4);
        break;
    case 5:
        func_8003EAE0(D_800A33E4);
        break;
    case 6:
        func_8003EEA8(D_800A33E4);
        break;
    case 7:
        D_800A32B4 = getPackEntry(D_800A33E4, 6);
        D_800A2FDC = (s32)getPackEntry(D_800A33E4, 7);
        func_800418DC(D_800A33E4);
        break;
    case 8:
        func_8003EF64(D_800A33E4);
        break;
    case 9:
        d->index = 0;
        d->objects = getPackEntry(D_800A33E4, 8);
        D_800A3074 = *d->objects;
        if (D_800A3074 != 0) {
            D_800A301C = 0;
            d->objects += 2;
            gCurTask->func = func_8003F0E4;
        }
        break;
    case 10:
        D_800A31B4 = getPackEntry(D_800A33E4, 5);
        D_800A33E4 = getPackEntry(D_800A33E4, 8);
        *(s32 *)((struct Task *)D_801F7D24)->vals = 0;
        D_800A2FEC = -1;
        D_800A303C = 0;
        D_800A2F54 = 6;
        removeCurrentTask();
        break;
    }
    d->step++;
}

void func_8003FCC8(void) {
    s16 i;
    s16 x;
    s32 y;
    u8 *pix;

    pix = getPackEntry(D_800A33E4, 3);
    x = 0x280;
    i = 0;
    y = 0x100;
    for (; i < 3; i++) {
        LoadTPage(pix, 0, 0, x, y, 0x100, 0x100);
        pix += 0x8000;
        x -= 0x40;
    }
}

void func_8003FD70(void) {
    LevelLoader *d = (LevelLoader *)gCurTask->vals;
    TexInfo *e;
    u8 u, v;
    s16 i, j, k;
    s16 idx;

    e = d->tex;
    v = 0;
    if (d->index >= 3) {
        LoadTPage(d->pixels, 0, 0, d->pageX, d->pageY, 0x100, 0x100);
        d->pixels += 0x8000;
    }
    u = 0;
    for (i = 0; i < 64; i++) {
        e->u5 = u;
        e->u4 = u;
        e->u0 = u;
        e->v5 = v;
        e->v4 = v;
        e->v0 = v;
        e->u1 = u + 0x1F;
        e->v1 = v;
        e->u2 = u;
        e->v2 = v + 0x1F;
        e->u3 = u + 0x1F;
        e->v3 = v + 0x1F;
        u += 0x20;
        if (u == 0) {
            v += 0x20;
        }
        idx = d->texClut[d->texIndex];
        d->clutX = (idx & 1) * 160 + 0x2C0;
        d->clutY = (idx >> 1) + 0x100;
        e->clut = GetClut(d->clutX, d->clutY);
        e->clut2 = GetClut(d->clutX + 16, d->clutY);
        e->tpage = GetTPage(0, 0, d->pageX, d->pageY);
        e->tpage2 = GetTPage(0, 2, d->pageX, d->pageY);
        e->tpage1 = GetTPage(0, 1, d->pageX, d->pageY);
        e->u4 = e->u5 = e->u1;
        e->v4 = e->v5 = e->v1;
        for (j = 0, k = 0x20; k < 0xA0; k += 0x10) {
            e->cluts[j++] = GetClut(d->clutX + k, d->clutY);
        }
        e++;
        d->texIndex++;
    }
    d->pageX -= 0x40;
    if (d->pageX < 0) {
        d->pageX = 0x3C0;
        d->pageY = 0;
    }
    d->tex = e;
    d->index++;
    if (d->index >= d->pages) {
        gCurTask->func = func_8003F9F8;
    }
}

void func_80040010(void *file) {
    LevelLoader *data = (LevelLoader *)gCurTask->vals;
    s16 i;
    s16 j;

    data->palette = getPackEntry(file, 0);
    data->texClut = getPackEntry(file, 1);
    data->cluts = func_8003E42C(file, 0) >> 5;
    data->pages = func_8003E42C(file, 1) >> 7;
    data->pixels = getPackEntry(file, 2);
    data->pageX = 0x280;
    data->pageY = 0x100;
    data->clutX = 0x2C0;
    data->clutY = 0x100;
    data->index = 0;
    data->texIndex = 0;
    data->tex = D_800A3154;
    gCurTask->func = func_80040160;
    j = data->texClut[5] << 4;
    for (i = 0; i < 16; i++) {
        if (data->palette[j++] == 0xFFFF) {
            D_800C38C8[i] = 0x7000;
        } else {
            D_800C38C8[i] = 0;
        }
    }
}

void func_80040160(void) {
    LevelLoader *d = (LevelLoader *)gCurTask->vals;
    RECT rect;
    s16 levels[8] = {0xC00, 0x900, 0x600, 0, -0x200, -0x400, -0x600, -0x800};
    s16 n, i, j;

    DrawSync(0);
    rect.w = 16;
    rect.h = 1;
    rect.y = d->clutY;
    n = 0;
    do {
        func_80023270(d->palette, 0, 0x20, 0x20, 0x20, 0);
        rect.x = d->clutX;
        d->clutX += 16;
        LoadImage(&rect, (u32 *)D_801FC0D8);
        func_80023400(d->palette);
        rect.x = d->clutX;
        d->clutX += 16;
        LoadImage(&rect, (u32 *)D_801FC0D8);
        j = 0;
        for (i = 0; i < 8; i++) {
            if (levels[j] < 0) {
                func_80023270(d->palette, -levels[j], 0xFF, 0xFF, 0xFF, 0);
            } else {
                func_80023270(d->palette, levels[j], 0x20, 0x20, 0x20, 0);
            }
            rect.x = d->clutX;
            d->clutX += 16;
            LoadImage(&rect, (u32 *)D_801FC0D8);
            j++;
        }
        if (d->clutX >= 0x400) {
            d->clutX = 0x2C0;
            rect.y = ++d->clutY;
        }
        d->palette += 16;
        if (++d->index == d->cluts) {
            break;
        }
    } while (++n < 20);
    if (d->index >= d->cluts) {
        d->index = 0;
        SetFarColor(0x60, 0x60, 0x60);
        gCurTask->func = func_8003FD70;
    }
}
