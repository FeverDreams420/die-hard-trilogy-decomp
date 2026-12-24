#ifndef PACKED_PRIM_H
#define PACKED_PRIM_H

/* The PsyQ primitives of psyq/libgpu.h as the games also write them: Packed*
 * stores each corner as one word and each texture coordinate as one halfword,
 * HalfUv* only the texture coordinates. The bytes in memory are the same. */

#include "types.h"

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
    s32 xy1;
    s32 xy2;
} PackedF3;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
    s32 xy1;
    s32 xy2;
    s32 xy3;
} PackedF4;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
    u16 uv0;
    u16 clut;
    s32 xy1;
    u16 uv1;
    u16 tpage;
    s32 xy2;
    u16 uv2;
    u16 padUv2;
} PackedFT3;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
    u16 uv0;
    u16 clut;
    s32 xy1;
    u16 uv1;
    u16 tpage;
    s32 xy2;
    u16 uv2;
    u16 padUv2;
    s32 xy3;
    u16 uv3;
    u16 padUv3;
} PackedFT4;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
    u8 r1, g1, b1, pad1;
    s32 xy1;
    u8 r2, g2, b2, pad2;
    s32 xy2;
} PackedG3;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
    u8 r1, g1, b1, pad1;
    s32 xy1;
    u8 r2, g2, b2, pad2;
    s32 xy2;
    u8 r3, g3, b3, pad3;
    s32 xy3;
} PackedG4;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
    u16 uv0;
    u16 clut;
    u8 r1, g1, b1, pad1;
    s32 xy1;
    u16 uv1;
    u16 tpage;
    u8 r2, g2, b2, pad2;
    s32 xy2;
    u16 uv2;
    u16 padUv2;
    u8 r3, g3, b3, pad3;
    s32 xy3;
    u16 uv3;
    u16 padUv3;
} PackedGT4;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u16 uv0;
    u16 clut;
    s16 x1, y1;
    u16 uv1;
    u16 tpage;
    s16 x2, y2;
    u16 uv2;
    u16 padUv2;
} HalfUvFT3;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u16 uv0;
    u16 clut;
    s16 x1, y1;
    u16 uv1;
    u16 tpage;
    s16 x2, y2;
    u16 uv2;
    u16 padUv2;
    s16 x3, y3;
    u16 uv3;
    u16 padUv3;
} HalfUvFT4;

#endif /* PACKED_PRIM_H */
