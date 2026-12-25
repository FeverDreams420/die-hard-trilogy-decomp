#ifndef DH2_UNK_80063ACC_H
#define DH2_UNK_80063ACC_H

#include "psyq/libgte.h"
#include "dh2/anim.h"

typedef struct {
    Anim anim;
    u8 pad20[0xC];
} Unk800628E4_Anim;

/* Data of the task func_80062594: a row of figures, of which func_80062A3C
 * sets up four. */
typedef struct {
    SVECTOR pos[6];
    SVECTOR unk30[6];
    SVECTOR rot[6];
    SVECTOR out[6];
    Unk800628E4_Anim anim[6];
    s16 unk1C8[6];
    s16 state[6];
    s16 unk1E0[6];
    s16 unk1EC;
    s16 unk1EE;
    u8 pad1F0[2];
    s16 unk1F2;
    s16 unk1F4[6];
} Unk800628E4;

/* Data of the task func_80063ACC. */
typedef struct {
    s16 unk0;
    s16 unk2;
    Unk800628E4 *unk4[4];
    u8 pad14[8];
    s16 unk1C;
    s16 unk1E;
    u8 pad20[2];
    s16 unk22;
    u8 pad24[2];
    s16 unk26;
    s16 unk28;
    s16 unk2A;
    s16 unk2C;
    u8 pad2E[2];
    s16 unk30;
    u8 pad32[2];
    s16 unk34;
    u8 pad36[2];
    u32 unk38;
    u32 unk3C;
    s16 unk40;
    s16 unk42;
    s16 unk44;
    s16 unk46;
    s16 unk48;
    s16 unk4A;
    s16 unk4C;
    u8 pad4E[2];
    s32 unk50;
    u32 unk54;
} Unk80063ACC;

#endif /* DH2_UNK_80063ACC_H */
