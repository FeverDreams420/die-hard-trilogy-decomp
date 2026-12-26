#include "common.h"
#include "psyq/libapi.h"
#include "psyq/libgte.h"
#include "dh3/game_types.h"
#include "dh3/game.h"
#include "dh3/engine/system.h"
#include "dh3/gfx/flat_poly.h"
#include "dh3/gfx/mesh.h"
#include "dh3/gfx/transform.h"
#include "dh3/ui/text.h"

extern s16 D_800B5D74;
extern s32 **D_800B6104;

INCLUDE_RODATA("asm/dh3/nonmatchings/gfx/mesh", D_80086C78);

void func_8003A130(void) {
    Unk800B6614 *p = gSaveData;

    if (p->attractMode != 0) {
        D_800B640C = 0;
    } else {
        D_800B640C = p->maps[p->currentPlayer][0x18];
    }
    D_800B6504 = D_800936C4[D_800B640C].unk0;
}

typedef struct {
    SVECTOR *v[4];
    u16 tex;
    u16 flags;
    u8 pad14[8];
} Unk8003A1C8_Face;

void func_8003A6D8(SVECTOR **v);

void func_8003A1C8(s32 *p) {
    Unk8003A1C8_Face *f;
    u16 d;

    p += 2;
    f = (Unk8003A1C8_Face *)p;
    do {
        if ((f->flags & 0x7F) == 12 || (f->flags & 0x7F) == 13) {
            func_8003A6D8(f->v);
            d = distance3D(f->v[0], f->v[1]);
            f->v[0]->pad = d * 190;
            f->v[0]->vx = (f->v[0]->vx + f->v[1]->vx + f->v[2]->vx + f->v[3]->vx) / 4;
            f->v[0]->vy = (f->v[0]->vy + f->v[1]->vy + f->v[2]->vy + f->v[3]->vy) / 4;
            f->v[0]->vz = (f->v[0]->vz + f->v[1]->vz + f->v[2]->vz + f->v[3]->vz) / 4;
            if (f->v[0]->vx > 0) {
                f->v[0]->vx -= 20;
            } else {
                f->v[0]->vx += 20;
            }
            f->v[1]->vx = f->v[0]->vx + 0x800;
            f->v[1]->vy = f->v[0]->vy;
            f->v[1]->vz = f->v[0]->vz;
            f->v[1]->pad = 0;
            f->v[2]->vx = f->v[0]->vx - 0x800;
            f->v[2]->vy = f->v[0]->vy;
            f->v[2]->vz = f->v[0]->vz;
            f->v[2]->pad = 0;
            f->v[3]->vx = f->v[0]->vx;
            f->v[3]->vy = f->v[0]->vy;
            f->v[3]->vz = f->v[0]->vz - 400;
            f->v[3]->pad = 0;
        }
    } while ((f++->flags & 0x80) == 0);
}

void func_8003A428(void) {
    D_800B6464 = D_800BA780;
}

typedef struct {
    s32 v[4];
    u16 tex;
    u16 flags;
} Unk8003A440_SrcFace;

typedef struct {
    SVECTOR *verts;
    s16 nvert;
    s16 nface;
    Unk8003A440_Face faces[1];
} Unk8003A440_Model;

extern s32 D_800922B8[];

s32 *func_8003A440(s32 *src, Unk8003A440_Face *f, s32 tex) {
    Unk8003A440_Model *dst = (Unk8003A440_Model *)f;
    Unk8003A440_SrcFace *sf;
    s32 n;
    s32 nv;
    s32 i;
    s32 k;
    SVECTOR *verts;
    SVECTOR *sv;
    s16 minx, minz, maxx, maxz;

    f = dst->faces;
    n = src[3];
    nv = src[4];
    src += 5;
    sf = (Unk8003A440_SrcFace *)src;
    verts = (SVECTOR *)&f[n + 1];
    dst->verts = verts;
    dst->nvert = nv;
    dst->nface = n;
    while (n-- != 0) {
        k = sf->v[0];
        f->v[0] = &verts[k];
        k = sf->v[1];
        f->v[1] = &verts[k];
        k = sf->v[2];
        f->v[2] = &verts[k];
        k = sf->v[3];
        if (k != -1) {
            f->v[3] = &verts[k];
        } else {
            f->v[3] = (SVECTOR *)k;
        }
        f->flags = sf->flags;
        if (f->tex != 0x5F) {
            f->tex = tex + (sf->tex & 0x3F);
        }
        f->tex *= 40;
        f->unk14 = D_800922B8[sf->flags & 0x1F];
        f->unk18 = D_800922B8[sf->flags & 0x1F];
        f++;
        sf++;
    }
    f->unk14 = 0;
    f->unk18 = 0;
    sv = (SVECTOR *)sf;
    minx = 0;
    minz = 0;
    maxx = 0;
    maxz = 0;
    i = nv;
    while (i-- != 0) {
        *verts = *sv;
        verts->pad = -1;
        if (sv->vx < minx) {
            minx = sv->vx;
        }
        if (sv->vz < minz) {
            minz = sv->vz;
        }
        if (maxx < sv->vx) {
            maxx = sv->vx;
        }
        if (maxz < sv->vz) {
            maxz = sv->vz;
        }
        verts++;
        sv++;
    }
    return (s32 *)func_8002826C((s32)verts);
}

void func_8003A660(s16 n, s32 *a) {
    s32 t;

    while (n-- != 0) {
        if (a[3] != -1) {
            t = a[0];
            a[0] = a[1];
            a[1] = a[2];
            a[2] = a[3];
            a[3] = t;
        } else {
            t = a[0];
            a[0] = a[1];
            a[1] = a[2];
            a[2] = t;
        }
    }
}

void func_8003A6D8(SVECTOR **v) {
    s16 mid = (v[0]->vy + v[1]->vy + v[2]->vy + v[3]->vy) >> 2;

    if (v[0]->vy < mid && v[1]->vy < mid) {
        return;
    }
    func_8003A660(1, (s32 *)v);
    if (v[0]->vy < mid && v[1]->vy < mid) {
        return;
    }
    func_8003A660(1, (s32 *)v);
    if (v[0]->vy < mid && v[1]->vy < mid) {
        return;
    }
    func_8003A660(1, (s32 *)v);
}

typedef struct {
    s32 v[4];
    u16 tex;
    u16 clut;
} Unk8003A7D8_Face;

extern u16 D_800B851E;
extern u16 D_800B8520;

void func_8003A7D8(s32 *p) {
    s16 min = 0x4000;
    Unk8003A7D8_Face *f;
    Unk8003A7D8_Face *base;
    s32 faces = p[3];
    s32 verts = p[4];
    SVECTOR *v;
    s32 i;
    s32 n;
    s16 k;
    s16 t;
    u16 c;

    p += 5;
    base = (Unk8003A7D8_Face *)p;
    v = (SVECTOR *)(base + faces);
    D_800B6104 = (s32 **)(v + verts);
    for (i = 0, f = base; i < faces; i++, f++) {
        n = f->v[0];
        f->v[0] = (s32)&v[n];
        n = f->v[1];
        f->v[1] = (s32)&v[n];
        n = f->v[2];
        f->v[2] = (s32)&v[n];
        if (f->v[3] == -1) {
            f->v[3] = f->v[2];
        } else {
            n = f->v[3];
            f->v[3] = (s32)&v[n];
        }
        if ((f->clut & 0x3F) == 0x19) {
            func_8003AA90((void *)f);
        }
        if ((f->clut & 0x3F) == 0x18) {
            func_8003ABF0((void *)f);
        }
        f->tex *= 40;
        c = f->clut;
        t = c >> 8;
        if (t == 0) {
            t = 8;
        }
        if (D_800B5D74 != 0) {
            t += 4;
        }
        t = (t + 1) / 2;
        if (t > 7) {
            t = 7;
        }
        f->clut = ((7 - t) << 8) | (c & 0xFF);
    }
    k = D_800B851E * D_800B8520;
    while (k--) {
        if ((s32)D_800B6104[k] != -1) {
            D_800B6104[k] = (s32 *)&(base)[(s32)D_800B6104[k]];
        }
    }
    v = (SVECTOR *)(base + faces);
    i = verts;
    while (i--) {
        if (v->vy < min) {
            min = v->vy;
        }
        v++;
    }
    v = (SVECTOR *)(base + faces);
    i = verts;
    while (i--) {
        v->vy -= min;
        v++;
    }
}

typedef struct {
    s16 v[6];
} Unk80086C78;

typedef struct {
    SVECTOR *p0;
    SVECTOR *p1;
    u8 pad8[8];
    s16 unk10;
} Unk8003ABF0_Obj;

extern Unk80086C78 D_80086C78;

void func_8003AA90(Unk8003ABF0_Obj *o) {
    Unk80086C78 t = D_80086C78;
    s32 q;

    func_8003A6D8((SVECTOR **)o);
    o->p0->vx = (o->p0->vx + o->p1->vx) >> 1;
    o->p0->vy = (o->p0->vy + o->p1->vy) >> 1;
    o->p0->vz = (o->p0->vz + o->p1->vz) >> 1;
    q = (s16)((o->p0->vx + o->p0->vz) / 33);
    o->unk10 = (q < 0 ? -q : q) % 6 * 5 + 224;
}

void func_8003ABF0(Unk8003ABF0_Obj *o) {
    Unk80086C78 t = D_80086C78;
    s32 q;

    func_8003A6D8((SVECTOR **)o);
    o->p0->vx = (o->p0->vx + o->p1->vx) >> 1;
    o->p0->vy = (o->p0->vy + o->p1->vy) >> 1;
    o->p0->vz = (o->p0->vz + o->p1->vz) >> 1;
    q = (s16)((o->p0->vx + o->p0->vz) / 33);
    o->unk10 = (q < 0 ? -q : q) % 6 + 314;
}

// NON_MATCHING: a counter lands in a different register
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh3/nonmatchings/gfx/mesh", func_8003AD48);
#else
typedef struct {
    s32 v[4];
    u16 tex;
    u16 clut;
} Unk8003AD48_Face;

typedef struct {
    s32 faces;
    u8 unk4;
    u8 pad5[7];
} Unk8003AD48_Cell;

typedef struct {
    Unk8003AD48_Cell cells[64];
    u8 pad300[0xA00];
} Unk8003AD48_Block;

typedef struct {
    s32 block;
    u8 pad4[2];
    u8 unk6;
    u8 unk7;
} Unk8003AD48_Map;

typedef struct {
    s16 unk0;
    s16 halfW;
    s16 halfH;
    u16 w;
    u16 h;
    s16 sizeX;
    s16 sizeZ;
    s16 padE;
    s32 numFaces;
    s32 numVerts;
    Unk8003AD48_Block *blocks;
    Unk8003AD48_Face *faces;
    s32 unk20;
    SVECTOR *verts;
} Unk800B8518;

extern Unk800B8518 D_800B8518;

void func_8003AD48(s32 *p) {
    s16 w;
    s16 h;
    s32 size;
    s32 row;
    s16 i;
    s16 m;
    s32 idx;
    u16 c;
    s16 j;
    s32 k;
    s16 n;
    s16 rows;
    Unk8003AD48_Cell *cell;
    Unk8003AD48_Face *f;
    SVECTOR *verts;

    w = p[1];
    D_800B8518.w = w;
    h = p[2];
    D_800B8518.h = h;
    row = sizeof(Unk8003AD48_Block) * D_800B8518.h;
    size = D_800B8518.w * row;
    D_800B8518.numFaces = p[3];
    D_800B8518.numVerts = p[4];
    D_800B8518.unk0 = 1;
    p += 5;
    D_800B8518.faces = (Unk8003AD48_Face *)p;
    p = (s32 *)((Unk8003AD48_Face *)p + D_800B8518.numFaces);
    D_800B8518.blocks = (Unk8003AD48_Block *)p;
    D_800B8518.halfH = D_800B8518.h >> 1;
    D_800B8518.halfW = D_800B8518.w >> 1;
    D_800B8518.sizeX = w << 9;
    D_800B8518.sizeZ = h << 9;
    size += (s32)p;
    D_800B8518.verts = (SVECTOR *)size;
    i = w * h;
    while (i--) {
        cell = D_800B8518.blocks[i].cells;
        f = D_800B8518.faces;
        k = 63;
        do {
            cell->unk4 = 0;
            idx = cell->faces;
            if (idx == -1) {
                cell->faces = 0;
            } else {
                cell->faces = (s32)&f[idx];
            }
            cell++;
        } while (k--);
    }
    f = D_800B8518.faces;
    verts = D_800B8518.verts;
    for (k = 0; k < D_800B8518.numFaces; k++, f++) {
        idx = f->v[0];
        f->v[0] = (s32)&verts[idx];
        idx = f->v[1];
        f->v[1] = (s32)&verts[idx];
        idx = f->v[2];
        f->v[2] = (s32)&verts[idx];
        if (f->v[3] == -1) {
            f->v[3] = f->v[2];
        } else {
            f->v[3] = (s32)&verts[f->v[3]];
        }
        if ((f->clut & 0x3F) == 7) {
            s32 d = D_800B5D74;

            if (d & 1) {
            func_8003A6D8((SVECTOR **)f);
        }
        }
        if ((f->clut & 0x3F) == 0x19) {
            func_8003AA90((void *)f);
        }
        f->tex *= 40;
        c = f->clut;
        n = c >> 8;
        if (n == 0) {
            n = 8;
        }
        if (D_800B5D74 != 0) {
            n += 4;
        }
        n = (n + 1) / 2;
        if (n >= 8) {
            n = 7;
        }
        f->clut = ((7 - n) << 8) | (c & 0xFF);
    }
    D_800B62C4 = (Unk800B62C4 *)((u8 *)(D_800B8518.numVerts + D_800B8518.verts) + 4);
    rows = (D_800B8518.numVerts + D_800B8518.verts)->vy;
    m = 0x7F;
    do {
        j = 0x3F;
        do {
            if (m < rows) {
                idx = ((Unk8003AD48_Map *)D_800B62C4)[(j & 0x3F) + ((m & 0x7F) << 6)].block;
                ((Unk8003AD48_Map *)D_800B62C4)[(j & 0x3F) + ((m & 0x7F) << 6)].unk6 = idx;
                ((Unk8003AD48_Map *)D_800B62C4)[(j & 0x3F) + ((m & 0x7F) << 6)].block = (s32)&D_800B8518.blocks[idx];
                ((Unk8003AD48_Map *)D_800B62C4)[(j & 0x3F) + ((m & 0x7F) << 6)].unk7 = 0xFF;
            } else {
                ((Unk8003AD48_Map *)D_800B62C4)[(j & 0x3F) + ((m & 0x7F) << 6)].unk6 = 0;
                ((Unk8003AD48_Map *)D_800B62C4)[(j & 0x3F) + ((m & 0x7F) << 6)].block = 0;
                ((Unk8003AD48_Map *)D_800B62C4)[(j & 0x3F) + ((m & 0x7F) << 6)].unk7 = 0;
            }
        } while (j--);
    } while (m--);
}
#endif
