#ifndef DH3_UI_TEXT_H
#define DH3_UI_TEXT_H

/* Text and numbers (src/dh3/ui/text.c). */

#include "common.h"
#include "psyq/libgte.h"

/* Model as loaded: the faces, then the SVECTORs that v[] indexes. */
typedef struct {
    SVECTOR *v[4];
    u16 unk10;
    u16 unk12;
} Unk800754D4_Face;

typedef struct {
    u8 pad0[0xC];
    s32 nfaces;
    s32 nverts;
    Unk800754D4_Face faces[1];
} Unk800754D4;

extern u16 D_800972F4[];
extern u16 D_800972F8;
extern u16 D_800972FA;
extern u16 D_800972FC;
extern u16 D_80097300;
extern u16 D_80097302;
extern u16 D_80097304[];
extern u16 D_80097306;
extern u16 D_8009730A;
extern u16 D_8009730E;
extern u8 D_8009B5BC[];
extern SVECTOR D_800B5A74;
extern s16 D_800B5A7C;

extern void logoInitTask(void);
extern void initTitleTextures(void);
extern s16 initLetterMesh(Unk800754D4 *m, s32 center);
extern void initFont(void);
extern void drawPaddedNumber(short x, short y, unsigned int value, int d, int a, u8 *b, u8 *c, short len);
extern void func_8007633C(s32 x, s32 y, s32 value, s32 a3, s32 a4, u8 *a5, u8 *a6);
extern s32 func_80077128(s32 *buf, u32 size);

#endif /* DH3_UI_TEXT_H */
