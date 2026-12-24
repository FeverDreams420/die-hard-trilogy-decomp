#ifndef DH1_PRIM_H
#define DH1_PRIM_H

/* GPU primitives, model faces and the frame buffer of DH1.
 * The primitives differ in how the original code writes their fields
 * (separate bytes, halfwords or whole words), so they are kept apart. */

#include "common.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "packed_prim.h"

#define getcode(p) (u8)(((P_TAG *)(p))->code)
#define setSemiTrans(p, abe) ((abe) ? setcode(p, getcode(p) | 0x02) : setcode(p, getcode(p) & ~0x02))
#define addPrim(ot, p) setaddr(p, getaddr(ot)), setaddr(ot, p)
#define setPolyFT4(p) setlen(p, 9), setcode(p, 0x2C)

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
    u16 uv0;
    u16 clut;
    s32 xy1;
    u32 uv1;
    s32 xy2;
    u16 uv2;
    u16 pad;
} PackedFT3Tp;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u32 uvc0;
    s16 x1, y1;
    u32 uvt1;
    s16 x2, y2;
    u16 uv2;
    u16 pad1E;
    s16 x3, y3;
    u16 uv3;
    u16 pad26;
} HalfUvFT4ClutTp;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u16 uv0;
    u16 clut;
    s16 x1, y1;
    u32 uvt1;
    s16 x2, y2;
    u16 uv2;
    u16 pad1E;
    s16 x3, y3;
    u16 uv3;
    u16 pad26;
} HalfUvFT4Tp;

/* One face of a model or of the map. */
typedef struct {
    SVECTOR *v[4]; /* v[3] is -1 for a triangle */
    u16 tex; /* offset from D_800A3154 */
    u8 type; /* 0x1F: how it is drawn, 0x80: the last one */
    s8 clut;
} Face;

/* The same face with its last two bytes as one halfword: type in the low byte,
 * clut in the high one. */
typedef struct {
    SVECTOR *v[4];
    u16 tex;
    u16 flags;
} ModelFace;

/* A model as the game loads it: func_8003219C puts the vertices after the faces. */
typedef struct {
    SVECTOR *verts;
    s16 nverts;
    s16 nfaces;
    ModelFace faces[1];
} Model;

/* The same model in the level file. The faces hold vertex numbers. */
typedef struct {
    u8 pad0[0xC];
    s32 nfaces;
    s32 nverts;
    ModelFace faces[1];
} ModelFile;

typedef struct {
    DISPENV disp;
    DRAWENV draw;
    u32 ot[0xA00];
    void *prims;
    void *sprites;
    u8 buf[0xB3B0];
} FrameBuffer;

#endif /* DH1_PRIM_H */
