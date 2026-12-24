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
} Unk80022D60_FT3;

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
} Unk8004A7E8_Prim;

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
} Unk80059DB8_Prim;

typedef struct {
    SVECTOR *v[4];
    u16 tex;
    u8 type;
    s8 clut;
} Unk80022D60_Face;

typedef struct {
    SVECTOR *v[4];
    u16 tex;
    u8 unk12;
    s8 clut;
} Unk8002DB90_Face;

typedef struct {
    DISPENV disp;
    DRAWENV draw;
    u32 ot[0xA00];
    void *prims;
    void *unk2874;
    u8 buf[0xB3B0];
} FrameBuffer;

typedef struct {
    SVECTOR *v0;
    SVECTOR *v1;
    SVECTOR *v2;
    u32 pad;
    u16 unk10;
    u16 unk12;
} Unk800354B0_Tri;

#endif /* DH1_PRIM_H */
