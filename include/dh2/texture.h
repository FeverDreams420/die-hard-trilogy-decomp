#ifndef DH2_TEXTURE_H
#define DH2_TEXTURE_H

#include "types.h"

/* Texture table entry: one 32x32 tile of a texture page, with a draw mode
 * and palette for each of the ways it can be drawn. */
typedef struct {
    u8 u0, v0;
    u16 clut;
    u8 u1, v1;
    u16 tpage0;
    u8 u2, v2;
    u16 unkA;
    u8 u3, v3;
    u16 unkE;
    u8 pad10[0x10];
    u8 u1b, v1b;
    u16 tpage2;
    u8 u1c, v1c;
    u16 tpage1;
    u16 clut1;
    u8 cx;
    u8 cy;
    u16 cluts[8];
} Unk8015EB78;

extern Unk8015EB78 D_8015EB78[];

#endif /* DH2_TEXTURE_H */
