#ifndef DH1_UI_TEXT_H
#define DH1_UI_TEXT_H

/* Text and numbers (src/dh1/ui/text.c). */

#include "common.h"
#include "psyq/libgte.h"
#include "dh1/prim.h"

/* A letter or a menu shape. In the file the faces hold vertex numbers;
 * initLetterMesh turns them into pointers and puts a shade from 0 (bottom) to 7
 * (top) in each vertex's pad. */
typedef struct {
    SVECTOR *v[4];
    s16 unused;
    s16 tri;
} LetterFace;

typedef struct {
    u8 pad0[0xC];
    s32 nfaces;
    s32 nverts;
    LetterFace faces[1];
} LetterMesh;

s16 initLetterMesh(LetterMesh *m, s32 center);

extern s32 gFont[];
extern s16 gTextOt;
extern MATRIX gTempMatrix;
extern s16 gTextSemi;
extern char gNumberText[];
extern s8 gLetterWidths[];
extern u8 gSpaceWidth;

void initFont(void);
void drawTextSemi(s16 x, s16 y, char *text, s32 scaleX, s32 scaleY, u8 *top, u8 *bottom);
void drawPaddedNumber(short x, short y, unsigned int value, int d, int a, u8 *b, u8 *c, short len);
void drawNumber(short x, short y, int value, int d, int a, u8 *b, u8 *c);
void drawPaddedDigits(short x, short y, unsigned int value, int d, int a, int b, int c, short len);
void drawDigitNumber(short x, short y, int value, int d, int a, int b, int c);
void drawNumberSemi(s16 x, s16 y, char *text, s32 scaleX, s32 scaleY, u8 *top, u8 *bottom);
void SetPolyGT4(POLY_GT4 *p);
s16 drawText(s32 x, s32 y, char *text, s32 scaleX, s32 scaleY, u8 *top, u8 *bottom);

#endif /* DH1_UI_TEXT_H */
