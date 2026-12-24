#ifndef DH2_UNK_801F7548_H
#define DH2_UNK_801F7548_H

#include "psyq/libgte.h"
#include "dh2/prim.h"
#include "task.h"

typedef struct {
    s16 unk0, unk2, unk4, unk6, unk8, unkA;
} Unk80048D40_Ent;

/* Data of the task D_801F7548 (func_8004D31C, size 0x3B4). unk3C/unk5C and
 * unk17C/unk1DC are lists of tasks with their ids, with unk38 and unk36 as
 * their counts; unk2CA is the count of unk2CC and unk35C. */
typedef struct {
    u8 pad0[0x10];
    SVECTOR unk10;
    u8 pad18[4];
    s32 unk1C;
    s32 unk20;
    u8 pad24[0xE];
    s16 unk32;
    s16 unk34;
    u16 unk36;
    s16 unk38;
    u8 pad3A[2];
    struct Task *unk3C[8];
    s32 unk5C[8];
    u8 pad7C[0x100];
    struct Task *unk17C[24];
    s32 unk1DC[24];
    u8 pad23C[0x12];
    s16 unk24E;
    s16 unk250;
    s16 unk252;
    s16 unk254;
    s16 unk256;
    s16 unk258;
    u8 pad25A[2];
    u8 unk25C[5];
    u8 unk261[5];
    s16 unk266;
    s16 unk268;
    u8 pad26A[0x60];
    s16 unk2CA;
    Unk80048D40_Ent unk2CC[12];
    u8 unk35C[12];
    s16 unk368;
    s16 unk36A;
    u8 pad36C[0xC];
    DVECTOR unk378;
    u8 pad37C[0x14];
    s16 unk390;
    s16 unk392;
    u8 pad394[8];
    s16 unk39C[9];
    s16 unk3AE[3];
} Unk801F7548;

extern struct Task *volatile D_801F7548;

#endif /* DH2_UNK_801F7548_H */
