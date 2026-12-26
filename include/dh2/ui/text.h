#ifndef DH2_UI_TEXT_H
#define DH2_UI_TEXT_H

/* Text and numbers (src/dh2/ui/text.c). */

#include "common.h"
#include "dh2/vec.h"

/* Model as loaded: the faces, then the SVECTORs that v[] indexes. */
typedef struct {
    SVECTOR *v[4];
    u16 unused;
    u16 tri;
} Unk8007608C_Face;

typedef struct {
    u8 pad0[0xC];
    s32 nfaces;
    s32 nverts;
    Unk8007608C_Face faces[1];
} Unk8007608C;

extern u16 gMaskUp;
extern u16 gMaskDown;
extern u16 gMaskLeft[];
extern u16 gMaskRight;
extern u16 gMaskTriangle;
extern u16 gMaskCircle;
extern u16 gMaskCross;
extern u16 gMaskSquare;
extern u16 gMaskStart;
extern s32 gFont[];
extern u8 gLogoMesh[];
extern Unk8002A35C gZeroVec;

extern void logoInitTask(void);
extern void initTitleTextures(void);
extern s16 initLetterMesh(Unk8007608C *m, s32 center);
extern void initFont(void);
extern s16 drawText(s32 x, s32 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);
void drawPaddedNumber(short x, short y, unsigned int value, int d, int a, u8 *b, u8 *c, short len);
extern void drawNumber(s32 x, s32 y, s32 value, s32 a3, s32 a4, u8 *a5, u8 *a6);
s32 distanceXZ(Unk8002A35C *a, Unk8002A35C *b);
extern s32 sumWords(s32 *buf, u32 size);

#endif /* DH2_UI_TEXT_H */
