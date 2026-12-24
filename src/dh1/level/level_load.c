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
void removeCurrentTask(void);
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

typedef struct {
    s16 unk0;
    s16 next;
    u8 pad4[0x20];
    s16 *file;
} Unk8003E970;

void func_8003E85C(void) {
    Unk8003E970 *data;

    D_800A2FFC = 0;
    data = (Unk8003E970 *)gCurTask->vals;
    D_800A2F54 = 7;
    D_800A33E4 = D_800A310C;
    D_800A3154 = func_8001FE84(0x8400);
    D_800A340C = func_8001FE84(0x10000);
    D_800A30B4 = func_8001FE84(0xF0);
    D_800A3564 = func_8001FE84(D_800809E4[D_800A307C] * 180);
    D_800A2F94 = -1;
    CdReadCallback(func_8003E47C);
    func_8003E77C(D_800A33E4, D_800A307C + 0x55);
    data->unk0 = 0;
    D_800A34A4 = func_8003F9F8;
    gCurTask->func = func_8003E4E8;
}

void func_8003E970(void) {
    Unk8003E970 *data = (Unk8003E970 *)gCurTask->vals;
    s16 *file = data->file;
    s16 end = *file;
    s16 done = 0;
    s16 i;

    if (data->next + 50 < *file) {
        end = data->next + 50;
    } else {
        done = -1;
    }
    for (i = data->next; i < end; i++) {
        D_801D70F0[i] = (s32)D_800A33E4;
        D_800A33E4 = func_8003219C(getPackEntry(file, i), D_800A33E4);
    }
    data->next = end;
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
    D_800A79F0.unkA = w << 9;
    D_800A79F0.unkC = h << 9;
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
        c->unk4 = 0;
        if ((s32)c->faces == -1) {
            c->faces = NULL;
        } else {
            c->faces = (Unk80032344_Face *)&f[(s32)c->faces];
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
        node->unkE[0] = 0;
        node->unkE[1] = 0;
        node->unkE[2] = 0;
        node->unkE[3] = 0;
    }
    D_800A31DC = i;
}

typedef struct {
    u16 n;
    s32 off;
} Unk8003EF64_Entry;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    u16 unkA;
} Unk8003EF64_Def;

void func_8003EF64(void *file) {
    Unk8003EF64_Entry *hdr;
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
        ((Unk8003EF64_Def *)D_800A30B4)[i].unk0 = src[0] * 0x2C;
        ((Unk8003EF64_Def *)D_800A30B4)[i].unk2 = src[1] * 0x2C;
        ((Unk8003EF64_Def *)D_800A30B4)[i].unk4 = src[2] * 0x2C;
        ((Unk8003EF64_Def *)D_800A30B4)[i].unk6 = src[3] * 0x2C;
        ((Unk8003EF64_Def *)D_800A30B4)[i].unk8 = src[4] * 0x2C;
        ((Unk8003EF64_Def *)D_800A30B4)[i].unkA = src[5];
        src += 6;
    }
}

typedef struct {
    s16 unk0;
    s16 index;
    u8 pad4[0x24];
    u16 *script;
} Unk8003F0E4_Vals;

typedef struct {
    s16 dx, dz;
    s16 unk4, unk6;
    s16 unk8;
} Unk80080A4C_Box;

/* Unk800584A4 from 0x2C: a vertical quad, four corner pointers and the corners. */
typedef struct {
    SVECTOR *v[4];
    s16 unk10;
    s16 unk12;
    SVECTOR p[4];
    s16 unk34;
    s16 unk36;
} Unk8003F0E4_Quad;
extern Unk80080A4C_Box D_80080A4C[], D_80080AEC[];
extern void (*D_8008008C[])(Unk800584A4 *obj, s32 type, s32 variant);

#define OBJ D_800A3564[D_800A301C]

void func_8003F0E4(void) {
    Unk8003F0E4_Vals *vals;
    u16 *script;
    Unk800584A4 *obj;
    Unk8003F0E4_Quad *quad;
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

    vals = (Unk8003F0E4_Vals *)gCurTask->vals;
    script = vals->script;
    D_800A301C = vals->index;
    left = 50;
    if (D_800A301C < D_800A3074) {
        do {
            obj = &OBJ;
            obj->unk2A = -1;
            obj->unk0 = *script++ - (D_800A79F0.x << 9);
            obj->unk2 = 0x400;
            obj->unk4 = *script++ - (D_800A79F0.z << 9);
            code = *script;
            obj->unk28 = code;
            script += 2;
            tmp = obj->unk0 + (D_800A79F0.x << 9);
            tmp2 = obj->unk4 + (D_800A79F0.z << 9);
            tmp /= 1024;
            obj->unkAC = tmp + ((tmp2 / 1024) << 5);
            hi = (s16)code >> 8;
            OBJ.unk2 = func_80023E80(obj, (s32 *)&tmp, (s32 *)&tmp);
            OBJ.unk24 = (OBJ.unk0 >> 9) + D_800A79F0.x;
            OBJ.unk26 = (OBJ.unk4 >> 9) + D_800A79F0.z;
            cell = D_800A79F0.cells + D_800A79F0.w * (u16)OBJ.unk26 + (u16)OBJ.unk24;
            type = hi;
            cell->unk4 = D_80080254[type];
            variant = (u16)code;
            variant &= 0xFF;
            bits = variant;
            cell->unkA = D_800A301C;
            OBJ.unkB2 = D_800A301C;
            code = type;
            if (type < 0x30) {
                alt = type >= 0x20 ? -1 : 0;
                do {
                    shade = OBJ.unk28 >> 12;
                    code &= 0xF;
                    quad = (Unk8003F0E4_Quad *)&OBJ.unk2C;
                    x = OBJ.unk0 & ~0x1FF;
                    OBJ.unk0 = x + 0x100;
                    z = OBJ.unk4 & ~0x1FF;
                    OBJ.unk4 = z + 0x100;
                    if (alt) {
                        tmp = (D_800804BC[code].x0 - D_800804BC[code].x1) >> 1;
                    } else {
                        tmp = (D_8008041C[code].x0 - D_8008041C[code].x1) >> 1;
                    }
                    OBJ.unk98 = 0xBD3;
                    OBJ.unk7E = OBJ.unk2;
                    if (alt) {
                        OBJ.unk7C = x + D_80080AEC[code].dx;
                        OBJ.unk80 = z + D_80080AEC[code].dz;
                        OBJ.unk94 = D_80080AEC[code].unk4;
                        OBJ.unk9C = D_80080AEC[code].unk6;
                        OBJ.unk86 = D_80080AEC[code].unk8;
                    } else {
                        OBJ.unk7C = x + D_80080A4C[code].dx;
                        OBJ.unk80 = z + D_80080A4C[code].dz;
                        OBJ.unk94 = D_80080A4C[code].unk4;
                        OBJ.unk9C = D_80080A4C[code].unk6;
                        OBJ.unk86 = D_80080A4C[code].unk8;
                    }
                    OBJ.unkA6 = 0;
                    quad->unk10 = D_8008055C[(bits >> 4) & 3][shade] * 44;
                    quad->unk12 = 0x300;
                    quad->unk36 = bits >> 6;
                    if (alt) {
                        quad->p[0].vx = quad->p[3].vx = x + D_800804BC[code].x0;
                        quad->p[0].vz = quad->p[3].vz = z + D_800804BC[code].z0;
                        quad->p[1].vx = quad->p[2].vx = x + D_800804BC[code].x1;
                        quad->p[1].vz = quad->p[2].vz = z + D_800804BC[code].z1;
                    } else {
                        quad->p[0].vx = quad->p[3].vx = x + D_8008041C[code].x0;
                        quad->p[0].vz = quad->p[3].vz = z + D_8008041C[code].z0;
                        quad->p[1].vx = quad->p[2].vx = x + D_8008041C[code].x1;
                        quad->p[1].vz = quad->p[2].vz = z + D_8008041C[code].z1;
                    }
                    quad->p[0].vy = quad->p[1].vy = OBJ.unk2;
                    quad->p[2].vy = quad->p[3].vy = D_80080574[bits & 0xF] + D_80080A18[D_800A307C];
                    quad->v[0] = &quad->p[0];
                    quad->v[1] = &quad->p[1];
                    quad->v[2] = &quad->p[2];
                    quad->v[3] = &quad->p[3];
                    quad->unk34 = 0;
                    OBJ.unkA6 = 0;
                    next = alt ? D_800804BC[code].next : D_8008041C[code].next;
                    if (next) {
                        quad->unk34 = -1;
                        if (alt) {
                            D_800A3564[D_800A301C + 1].unk28 = code = D_800804BC[code].next | (OBJ.unk28 & 0xF0FF);
                        } else {
                            D_800A3564[D_800A301C + 1].unk28 = code = D_8008041C[code].next | (OBJ.unk28 & 0xF0FF);
                        }
                        code = (s16)code >> 8;
                        done = 0;
                        alt = 0;
                        D_800A3564[D_800A301C + 1].unk2A = -1;
                        D_800A3564[D_800A301C + 1].unk0 = OBJ.unk0;
                        D_800A3564[D_800A301C + 1].unk2 = OBJ.unk2;
                        D_800A3564[D_800A301C + 1].unk4 = OBJ.unk4;
                        D_800A3564[D_800A301C + 1].unk24 = OBJ.unk24;
                        D_800A3564[D_800A301C + 1].unk26 = OBJ.unk26;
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
    vals->script = script;
    vals->index = D_800A301C + 1;
    if (D_800A301C >= D_800A3074) {
        gCurTask->func = func_8003F9F8;
    }
}

typedef struct {
    s16 step;
    s16 unk2;
    u8 pad4[0x20];
    void *unk24;
    u16 *unk28;
} Unk8003F9F8;

void func_8003F9F8(void) {
    Unk8003F9F8 *d = (Unk8003F9F8 *)gCurTask->vals;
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
        d->unk2 = 0;
        d->unk24 = getPackEntry(D_800A33E4, 3);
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
        d->unk2 = 0;
        d->unk28 = getPackEntry(D_800A33E4, 8);
        D_800A3074 = *d->unk28;
        if (D_800A3074 != 0) {
            D_800A301C = 0;
            d->unk28 += 2;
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
    Unk8003FD70 *d = (Unk8003FD70 *)gCurTask->vals;
    Unk8003FD70_Tex *e;
    u8 u, v;
    s16 i, j, k;
    s16 idx;

    e = d->unk14;
    v = 0;
    if (d->unk2 >= 3) {
        LoadTPage(d->unk20, 0, 0, d->unk8, d->unkA, 0x100, 0x100);
        d->unk20 += 0x8000;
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
        idx = d->unk18[d->unk6];
        d->unkC = (idx & 1) * 160 + 0x2C0;
        d->unkE = (idx >> 1) + 0x100;
        e->clut = GetClut(d->unkC, d->unkE);
        e->clut2 = GetClut(d->unkC + 16, d->unkE);
        e->tpage = GetTPage(0, 0, d->unk8, d->unkA);
        e->tpage2 = GetTPage(0, 2, d->unk8, d->unkA);
        e->tpage1 = GetTPage(0, 1, d->unk8, d->unkA);
        e->u4 = e->u5 = e->u1;
        e->v4 = e->v5 = e->v1;
        for (j = 0, k = 0x20; k < 0xA0; k += 0x10) {
            e->cluts[j++] = GetClut(d->unkC + k, d->unkE);
        }
        e++;
        d->unk6++;
    }
    d->unk8 -= 0x40;
    if (d->unk8 < 0) {
        d->unk8 = 0x3C0;
        d->unkA = 0;
    }
    d->unk14 = e;
    d->unk2++;
    if (d->unk2 >= d->unk10) {
        gCurTask->func = func_8003F9F8;
    }
}

typedef struct {
    u8 pad0[0xA];
    u16 unkA;
} Unk80040010_Hdr;

typedef struct {
    s16 pad0;
    s16 unk2;
    s16 pad4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    void *unk14;
    Unk80040010_Hdr *hdr;
    u16 *map;
    void *unk20;
} Unk80040010;

void func_80040010(void *file) {
    Unk80040010 *data = (Unk80040010 *)gCurTask->vals;
    s16 i;
    s16 j;

    data->map = getPackEntry(file, 0);
    data->hdr = getPackEntry(file, 1);
    data->unk12 = func_8003E42C(file, 0) >> 5;
    data->unk10 = func_8003E42C(file, 1) >> 7;
    data->unk20 = getPackEntry(file, 2);
    data->unk8 = 0x280;
    data->unkA = 0x100;
    data->unkC = 0x2C0;
    data->unkE = 0x100;
    data->unk2 = 0;
    data->unk6 = 0;
    data->unk14 = D_800A3154;
    gCurTask->func = func_80040160;
    j = data->hdr->unkA << 4;
    for (i = 0; i < 16; i++) {
        if (data->map[j++] == 0xFFFF) {
            D_800C38C8[i] = 0x7000;
        } else {
            D_800C38C8[i] = 0;
        }
    }
}

void func_80040160(void) {
    Unk8003FD70 *d = (Unk8003FD70 *)gCurTask->vals;
    RECT rect;
    s16 levels[8] = {0xC00, 0x900, 0x600, 0, -0x200, -0x400, -0x600, -0x800};
    s16 n, i, j;

    DrawSync(0);
    rect.w = 16;
    rect.h = 1;
    rect.y = d->unkE;
    n = 0;
    do {
        func_80023270(d->unk1C, 0, 0x20, 0x20, 0x20, 0);
        rect.x = d->unkC;
        d->unkC += 16;
        LoadImage(&rect, (u32 *)D_801FC0D8);
        func_80023400(d->unk1C);
        rect.x = d->unkC;
        d->unkC += 16;
        LoadImage(&rect, (u32 *)D_801FC0D8);
        j = 0;
        for (i = 0; i < 8; i++) {
            if (levels[j] < 0) {
                func_80023270(d->unk1C, -levels[j], 0xFF, 0xFF, 0xFF, 0);
            } else {
                func_80023270(d->unk1C, levels[j], 0x20, 0x20, 0x20, 0);
            }
            rect.x = d->unkC;
            d->unkC += 16;
            LoadImage(&rect, (u32 *)D_801FC0D8);
            j++;
        }
        if (d->unkC >= 0x400) {
            d->unkC = 0x2C0;
            rect.y = ++d->unkE;
        }
        d->unk1C += 16;
        if (++d->unk2 == d->unk12) {
            break;
        }
    } while (++n < 20);
    if (d->unk2 >= d->unk12) {
        d->unk2 = 0;
        SetFarColor(0x60, 0x60, 0x60);
        gCurTask->func = func_8003FD70;
    }
}
