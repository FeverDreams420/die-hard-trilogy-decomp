#ifndef DH2_ANIM_H
#define DH2_ANIM_H

#include "types.h"

typedef struct {
    u16 prevId;
    u16 id;
    u8 pad4[2];
    u16 speed;
    u32 prevTime;
    u32 time;
    u32 blend;
    u8 flags;
    u8 unk15;
    u16 blendState;
    u8 pad18[2];
    u16 blendStep;
    u16 noBlend;
    u16 headTex;
} Anim;

#endif /* DH2_ANIM_H */
