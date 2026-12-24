#ifndef DH1_WORLD_H
#define DH1_WORLD_H

/* Level geometry, grid and navigation data of DH1. */

#include "common.h"
#include "psyq/libgte.h"

typedef struct {
    u8 pad0[0x12];
    u16 flags;
} Unk80032344_Face;

typedef struct {
    Unk80032344_Face *faces;
    void (*unk4)();
    u8 unk8;
    u8 unk9;
    s16 unkA;
} GridCell;

typedef struct {
    s16 unk0;
    u16 x;
    u16 z;
    u16 w;
    u16 h;
    u16 unkA;
    u16 unkC;
    u16 unkE;
    u8 pad10[4];
    s32 nfaces;
    s32 nverts;
    GridCell *cells;
    void *faces;
    u8 pad24[4];
    void *verts;
} Grid;

typedef struct {
    s32 end;
    u8 pad4[0xDC24];
} Unk800AA8EC;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    char pad6[4];
    s16 unkA;
    char padC[4];
    s16 unk10;
    s16 unk12;
    s16 unk14;
    char pad16[2];
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    char pad24[4];
    s16 unk28;
    s16 unk2A;
    s16 unk2C;
    s16 unk2E;
    char pad30[2];
    s16 unk32;
    s16 unk34;
    s8 unk36;
    u8 unk37;
} Unk80041178;

typedef struct {
    s16 id;
    s16 pad2;
    Unk80041178 *obj;
} Unk80041178Entry;

typedef struct {
    s16 count;
    s16 pad2;
    Unk80041178Entry entries[1];
} Unk80041178List;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u8 pad6[4];
    s16 angle;
    u8 padC[4];
    s16 unk10;
    u8 pad12[2];
    s16 unk14;
    u8 pad16[2];
    s32 w;
    s32 h;
    s32 d;
    u8 pad24[6];
    s16 unk2A;
    s16 unk2C;
    u8 pad2E[8];
    s8 unk36;
    u8 pad37;
} Unk800418DC;

typedef struct {
    s32 x;
    s32 z;
} Unk800385F4_Pt;

typedef struct {
    s16 x;
    s16 z;
    s16 unk4;
    s16 links[4];
    s16 unkE[4];
    s16 unk16;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
} PathNode;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    u8 unkA;
    u8 padB;
} Unk800A30B4;

typedef struct {
    u8 u0, v0;
    u16 clut;
    u8 u1, v1;
    u16 tpage;
    u8 u2, v2;
    u16 padA;
    u8 u3, v3;
    u16 padE;
    u8 u4, v4;
    u16 tpage2;
    u8 u5, v5;
    u16 tpage1;
    u16 clut2;
    u16 pad1A;
    u16 cluts[8];
} Unk8003FD70_Tex;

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
    Unk8003FD70_Tex *unk14;
    u16 *unk18;
    u16 *unk1C;
    u8 *unk20;
} Unk8003FD70;

typedef struct {
    void *p;
} TexBase;

/* One wall piece: its corners relative to the cell, and the code of the piece chained after it. */
typedef struct {
    s16 x0, z0, x1, z1;
    u16 next;
} Unk8008041C_Wall;

#endif /* DH1_WORLD_H */
