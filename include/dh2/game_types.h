#ifndef DH2_GAME_TYPES_H
#define DH2_GAME_TYPES_H

/* Types that several game files use. */

#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
} Unk800B6F00;

typedef struct {
    s16 unk0;
    s16 unk2;
} Unk8003BA6C_Data;

typedef struct {
    u8 pad[0x1C];
    Unk8003BA6C_Data *data;
    u8 pad20[8];
    u8 unk28;
    u8 unk29;
    u8 unk2A;
} Unk8003BA6C_Task;

typedef struct {
    u8 maps[8][0x2F0];
    s16 unk1780;
    s16 unk1782;
    s16 unk1784;
    s16 unk1786;
    s16 unk1788;
    s16 unk178A;
    s16 unk178C;
    s16 unk178E;
} Unk800B7370;

typedef struct {
    u8 pad0[0x20];
    s32 unk20;
} Unk800705A0_Src;

typedef struct {
    u8 pad0[0x1C];
    void *unk1C;
    s16 unk20[7];
    s16 unk2E[7];
    s16 unk3C;
    s16 pad3E;
    s16 unk40;
    s16 pad42;
    s16 unk44;
} Unk8006C64C;

#endif /* DH2_GAME_TYPES_H */
