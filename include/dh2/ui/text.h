#ifndef DH2_UI_TEXT_H
#define DH2_UI_TEXT_H

/* Text and numbers (src/dh2/ui/text.c). */

#include "common.h"
#include "dh2/vec.h"

/* Model as loaded: the faces, then the SVECTORs that v[] indexes. */
typedef struct {
    SVECTOR *v[4];
    u16 unk10;
    u16 unk12;
} Unk8007608C_Face;

typedef struct {
    u8 pad0[0xC];
    s32 nfaces;
    s32 nverts;
    Unk8007608C_Face faces[1];
} Unk8007608C;

extern u16 D_8009B464;
extern u16 D_8009B466;
extern u16 D_8009B468[];
extern u16 D_8009B46A;
extern u16 D_8009B46C;
extern u16 D_8009B46E;
extern u16 D_8009B470;
extern u16 D_8009B472;
extern u16 D_8009B47E;
extern s32 D_8009B48C[];
extern u8 D_8009F72C[];
extern Unk8002A35C D_800B67D0;

extern void logoInitTask(void);
extern void initTitleTextures(void);
extern s16 initLetterMesh(Unk8007608C *m, s32 center);
extern void initFont(void);
extern s16 func_80076478(s32 x, s32 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);
void drawPaddedNumber(short x, short y, unsigned int value, int d, int a, u8 *b, u8 *c, short len);
extern void func_80076EF4(s32 x, s32 y, s32 value, s32 a3, s32 a4, u8 *a5, u8 *a6);
s32 func_80077398(Unk8002A35C *a, Unk8002A35C *b);
extern s32 func_80077CE0(s32 *buf, u32 size);

#endif /* DH2_UI_TEXT_H */
