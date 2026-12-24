#ifndef DH2_TEXTURE_H
#define DH2_TEXTURE_H

#include "types.h"

/* Texture table entry: one 32x32 tile of a texture page, with a draw mode
 * and palette for each of the ways it can be drawn. */
typedef struct {
    u8 u0, v0;
    u16 clut;
    u8 pad4[2];
    u16 tpage0;
    u8 pad8[0x1A];
    u16 tpage2;
    u8 pad24[2];
    u16 tpage1;
    u16 clut1;
    u8 cx;
    u8 cy;
    u16 cluts[8];
} Unk8015EB78;

extern Unk8015EB78 D_8015EB78[];

#endif /* DH2_TEXTURE_H */
