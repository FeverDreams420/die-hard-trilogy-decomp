#ifndef DH3_GFX_MESH_H
#define DH3_GFX_MESH_H

/* Model loading and lookup (src/dh3/gfx/mesh.c). */

#include "common.h"
#include "psyq/libgte.h"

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
    s32 v[4];
    u16 tex;
    u16 clut;
} InitFace;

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

extern void (*gModelDrawFuncs[])();
extern MapInfo gMap;

void resetLevel(void);
void initUprightQuads(s32 *p);
void initFarBlocks(s32 *p);
void initMap(s32 *p);

#endif /* DH3_GFX_MESH_H */
