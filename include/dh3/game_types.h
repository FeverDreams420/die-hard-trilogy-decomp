#ifndef DH3_GAME_TYPES_H
#define DH3_GAME_TYPES_H

/* Types that several game files use. */

#include "common.h"

typedef struct {
    u8 maps[8][0x2F0];
    s16 unk1780;
    u8 pad1782[2];
    s16 unk1784;
    s16 unk1786;
    s16 unk1788;
    s16 unk178A;
    s16 unk178C;
    s16 unk178E;
} Unk800B6614;

typedef struct {
    s16 unk0;
    s16 unk2;
} Unk8003BA6C_Data;

typedef struct Unk8003BA6C_Task {
    u8 pad[0x1C];
    Unk8003BA6C_Data *data;
    u8 pad20[8];
    u8 unk28;
    u8 unk29;
    u8 unk2A;
} Unk8003BA6C_Task;

typedef struct {
    u8 pad[0xF0];
    s16 unkF0;
} Unk80077300;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Unk8002A35C;

#endif /* DH3_GAME_TYPES_H */
