#ifndef DH3_UI_TEXT_H
#define DH3_UI_TEXT_H

/* Text and numbers (src/dh3/ui/text.c). */

#include "common.h"
#include "psyq/libgte.h"

/* Model as loaded: the faces, then the SVECTORs that v[] indexes. */
typedef struct {
    SVECTOR *v[4];
    u16 unused;
    u16 tri;
} Unk800754D4_Face;

typedef struct {
    u8 pad0[0xC];
    s32 nfaces;
    s32 nverts;
    Unk800754D4_Face faces[1];
} Unk800754D4;

extern u16 gMaskUp[];
extern u16 gMaskLeft;
extern u16 gMaskRight;
extern u16 gMaskTriangle;
extern u16 gMaskCross;
extern u16 gMaskSquare;
extern u16 gMaskR1[];
extern u16 gMaskR2;
extern u16 gMaskL2;
extern u16 gMaskStart;
extern u8 gLogoMesh[];
extern SVECTOR gZeroVec;
extern s16 gTextOt;

extern void logoInitTask(void);
extern void initTitleTextures(void);
extern s16 initLetterMesh(Unk800754D4 *m, s32 center);
extern void initFont(void);
extern void drawPaddedNumber(short x, short y, unsigned int value, int d, int a, u8 *b, u8 *c, short len);
extern void drawNumber(s32 x, s32 y, s32 value, s32 a3, s32 a4, u8 *a5, u8 *a6);
extern s32 sumWords(s32 *buf, u32 size);

#endif /* DH3_UI_TEXT_H */
