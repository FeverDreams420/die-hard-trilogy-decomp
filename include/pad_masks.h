#ifndef PAD_MASKS_H
#define PAD_MASKS_H

#include "common.h"

/* The pad bit of each button (DH2, DH3). The mouse and light gun buttons
   share bits with the ordinary ones. */
typedef struct {
    u16 up;
    u16 down;
    u16 left;
    u16 right;
    u16 triangle;
    u16 circle;
    u16 cross;
    u16 square;
    u16 r1;
    u16 r2;
    u16 l1;
    u16 l2;
    u16 select;
    u16 start;
    u16 mouseLeft;
    u16 mouseRight;
    u16 startOrCross;
    u16 gunTrigger;
    u16 gunAux;
    u16 gunStart;
} PadMasks;

extern PadMasks gPadMasks;

#endif
