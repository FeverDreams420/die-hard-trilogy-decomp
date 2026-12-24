#ifndef DH2_FRAME_H
#define DH2_FRAME_H

#include "types.h"

/* Double-buffered frame: ordering tables and primitive memory. */
typedef struct {
    u32 ot[0x400];
    u32 ot2[7];
    u8 *prim;
    u8 data[0x17704];
} FrameBuf;

#endif /* DH2_FRAME_H */
