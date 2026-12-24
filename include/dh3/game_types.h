#ifndef DH3_GAME_TYPES_H
#define DH3_GAME_TYPES_H

/* Types that several game files use. */

#include "common.h"
#include "psyq/libgte.h"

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
    s16 unk16;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
} Unk800B61A4;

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
    u8 u0;
    u8 v0;
    u16 clut;
    u8 u1;
    u8 v1;
    u16 tpage0;
    u8 u2;
    u8 v2;
    u8 u3;
    u8 v3;
    u8 u1b;
    u8 v1b;
    u16 tpage2;
    u8 u1c;
    u8 v1c;
    u16 tpage1;
    u16 clut2;
    u8 cx;
    u8 cy;
    u16 cluts[8];
} Unk8018CDD4;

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
    u8 pad0[0x1C];
    void *menu;
    s16 unk20[6];
    s16 unk2C[6];
    s16 unk38;
    s16 pad3A;
    s16 unk3C;
    s16 pad3E;
    s16 unk40;
} Unk800517F0;

typedef struct {
    SVECTOR *v[4];
    u16 col;
    u16 flags;
    s32 unk14;
    s32 unk18;
} Unk8005D3DC;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Unk8002A35C;

#endif /* DH3_GAME_TYPES_H */
