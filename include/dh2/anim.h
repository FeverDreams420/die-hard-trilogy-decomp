#ifndef DH2_ANIM_H
#define DH2_ANIM_H

#include "types.h"

typedef struct {
    u16 prevId;
    u16 id;
    u8 pad4[2];
    u16 unk6;
    u32 prevTime;
    u32 time;
    u32 unk10;
    u8 unk14;
    u8 unk15;
    u16 unk16;
    u8 pad18[2];
    u16 unk1A;
    u16 unk1C;
    u16 unk1E;
} Anim;

#endif /* DH2_ANIM_H */
