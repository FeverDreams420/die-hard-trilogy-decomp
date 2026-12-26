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

extern s16 gIsSubway;
extern s32 **gFarBlocks;

INCLUDE_RODATA("asm/dh3/nonmatchings/gfx/mesh", D_80086C78);

void resetLevel(void) {
    SaveData *p = gSaveData;

    if (p->attractMode != 0) {
        gStage = 0;
    } else {
        gStage = p->maps[p->currentPlayer][0x18];
    }
    gLevel = gStageInfo[gStage].level;
}

typedef struct {
    SVECTOR *v[4];
    u16 tex;
    u16 flags;
    u8 pad14[8];
} UprightFaceInit;

void turnQuadUpright(SVECTOR **v);

void initUprightQuads(s32 *p) {
    UprightFaceInit *f;
    u16 d;

    p += 2;
    f = (UprightFaceInit *)p;
    do {
        if ((f->flags & 0x7F) == 12 || (f->flags & 0x7F) == 13) {
            turnQuadUpright(f->v);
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

void resetLoadPtr(void) {
    gLoadPtr = gLevelMem;
}

typedef struct {
    s32 v[4];
    u16 tex;
    u16 flags;
} MeshSrcFace;

typedef struct {
    SVECTOR *verts;
    s16 nvert;
    s16 nface;
    MeshFace faces[1];
} MeshModel;

extern s32 D_800922B8[];

s32 *convertModel(s32 *src, MeshFace *f, s32 tex) {
    MeshModel *dst = (MeshModel *)f;
    MeshSrcFace *sf;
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
    sf = (MeshSrcFace *)src;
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
        f->drawFunc = D_800922B8[sf->flags & 0x1F];
        f->unk18 = D_800922B8[sf->flags & 0x1F];
        f++;
        sf++;
    }
    f->drawFunc = 0;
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
    return (s32 *)align4((s32)verts);
}

void rotateQuadVerts(s16 n, s32 *a) {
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

void turnQuadUpright(SVECTOR **v) {
    s16 mid = (v[0]->vy + v[1]->vy + v[2]->vy + v[3]->vy) >> 2;

    if (v[0]->vy < mid && v[1]->vy < mid) {
        return;
    }
    rotateQuadVerts(1, (s32 *)v);
    if (v[0]->vy < mid && v[1]->vy < mid) {
        return;
    }
    rotateQuadVerts(1, (s32 *)v);
    if (v[0]->vy < mid && v[1]->vy < mid) {
        return;
    }
    rotateQuadVerts(1, (s32 *)v);
}

typedef struct {
    s32 v[4];
    u16 tex;
    u16 clut;
} FarFaceInit;

extern u16 gMapWidth;
extern u16 gMapDepth;

void initFarBlocks(s32 *p) {
    s16 min = 0x4000;
    FarFaceInit *f;
    FarFaceInit *base;
    s32 faces = p[3];
    s32 verts = p[4];
    SVECTOR *v;
    s32 i;
    s32 n;
    s16 k;
    s16 t;
    u16 c;

    p += 5;
    base = (FarFaceInit *)p;
    v = (SVECTOR *)(base + faces);
    gFarBlocks = (s32 **)(v + verts);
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
            initUprightFace((void *)f);
        }
        if ((f->clut & 0x3F) == 0x18) {
            initUprightFace2((void *)f);
        }
        f->tex *= 40;
        c = f->clut;
        t = c >> 8;
        if (t == 0) {
            t = 8;
        }
        if (gIsSubway != 0) {
            t += 4;
        }
        t = (t + 1) / 2;
        if (t > 7) {
            t = 7;
        }
        f->clut = ((7 - t) << 8) | (c & 0xFF);
    }
    k = gMapWidth * gMapDepth;
    while (k--) {
        if ((s32)gFarBlocks[k] != -1) {
            gFarBlocks[k] = (s32 *)&(base)[(s32)gFarBlocks[k]];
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
} UprightAxes;

typedef struct {
    SVECTOR *p0;
    SVECTOR *p1;
    u8 pad8[8];
    s16 unk10;
} UprightFaceObj;

extern UprightAxes D_80086C78;

void initUprightFace(UprightFaceObj *o) {
    UprightAxes t = D_80086C78;
    s32 q;

    turnQuadUpright((SVECTOR **)o);
    o->p0->vx = (o->p0->vx + o->p1->vx) >> 1;
    o->p0->vy = (o->p0->vy + o->p1->vy) >> 1;
    o->p0->vz = (o->p0->vz + o->p1->vz) >> 1;
    q = (s16)((o->p0->vx + o->p0->vz) / 33);
    o->unk10 = (q < 0 ? -q : q) % 6 * 5 + 224;
}

void initUprightFace2(UprightFaceObj *o) {
    UprightAxes t = D_80086C78;
    s32 q;

    turnQuadUpright((SVECTOR **)o);
    o->p0->vx = (o->p0->vx + o->p1->vx) >> 1;
    o->p0->vy = (o->p0->vy + o->p1->vy) >> 1;
    o->p0->vz = (o->p0->vz + o->p1->vz) >> 1;
    q = (s16)((o->p0->vx + o->p0->vz) / 33);
    o->unk10 = (q < 0 ? -q : q) % 6 + 314;
}

// NON_MATCHING: a counter lands in a different register
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh3/nonmatchings/gfx/mesh", initMap);
#else
typedef struct {
    s32 v[4];
    u16 tex;
    u16 clut;
} InitFace;

typedef struct {
    s32 faces;
    u8 hasSpawner;
    u8 pad5[7];
} InitCell;

typedef struct {
    InitCell cells[64];
    u8 pad300[0xA00];
} InitBlock;

typedef struct {
    s32 block;
    u8 pad4[2];
    u8 id;
    u8 used;
} InitMapBlock;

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
    InitBlock *blocks;
    InitFace *faces;
    s32 unk20;
    SVECTOR *verts;
} MapInfo;

extern MapInfo gMap;

void initMap(s32 *p) {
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
    InitCell *cell;
    InitFace *f;
    SVECTOR *verts;

    w = p[1];
    gMap.w = w;
    h = p[2];
    gMap.h = h;
    row = sizeof(InitBlock) * gMap.h;
    size = gMap.w * row;
    gMap.numFaces = p[3];
    gMap.numVerts = p[4];
    gMap.unk0 = 1;
    p += 5;
    gMap.faces = (InitFace *)p;
    p = (s32 *)((InitFace *)p + gMap.numFaces);
    gMap.blocks = (InitBlock *)p;
    gMap.halfH = gMap.h >> 1;
    gMap.halfW = gMap.w >> 1;
    gMap.sizeX = w << 9;
    gMap.sizeZ = h << 9;
    size += (s32)p;
    gMap.verts = (SVECTOR *)size;
    i = w * h;
    while (i--) {
        cell = gMap.blocks[i].cells;
        f = gMap.faces;
        k = 63;
        do {
            cell->hasSpawner = 0;
            idx = cell->faces;
            if (idx == -1) {
                cell->faces = 0;
            } else {
                cell->faces = (s32)&f[idx];
            }
            cell++;
        } while (k--);
    }
    f = gMap.faces;
    verts = gMap.verts;
    for (k = 0; k < gMap.numFaces; k++, f++) {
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
            s32 d = gIsSubway;

            if (d & 1) {
            turnQuadUpright((SVECTOR **)f);
        }
        }
        if ((f->clut & 0x3F) == 0x19) {
            initUprightFace((void *)f);
        }
        f->tex *= 40;
        c = f->clut;
        n = c >> 8;
        if (n == 0) {
            n = 8;
        }
        if (gIsSubway != 0) {
            n += 4;
        }
        n = (n + 1) / 2;
        if (n >= 8) {
            n = 7;
        }
        f->clut = ((7 - n) << 8) | (c & 0xFF);
    }
    gMapBlocks = (MapBlockInfo *)((u8 *)(gMap.numVerts + gMap.verts) + 4);
    rows = (gMap.numVerts + gMap.verts)->vy;
    m = 0x7F;
    do {
        j = 0x3F;
        do {
            if (m < rows) {
                idx = ((InitMapBlock *)gMapBlocks)[(j & 0x3F) + ((m & 0x7F) << 6)].block;
                ((InitMapBlock *)gMapBlocks)[(j & 0x3F) + ((m & 0x7F) << 6)].id = idx;
                ((InitMapBlock *)gMapBlocks)[(j & 0x3F) + ((m & 0x7F) << 6)].block = (s32)&gMap.blocks[idx];
                ((InitMapBlock *)gMapBlocks)[(j & 0x3F) + ((m & 0x7F) << 6)].used = 0xFF;
            } else {
                ((InitMapBlock *)gMapBlocks)[(j & 0x3F) + ((m & 0x7F) << 6)].id = 0;
                ((InitMapBlock *)gMapBlocks)[(j & 0x3F) + ((m & 0x7F) << 6)].block = 0;
                ((InitMapBlock *)gMapBlocks)[(j & 0x3F) + ((m & 0x7F) << 6)].used = 0;
            }
        } while (j--);
    } while (m--);
}
#endif
