#ifndef DH3_UI_TEXT_H
#define DH3_UI_TEXT_H

/* Text and numbers (src/dh3/ui/text.c). */

#include "common.h"
#include "psyq/libgte.h"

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

extern void func_80075270(void);
extern void func_80075308(void);
extern s16 func_800754D4(void *data, s32 a1);
extern void func_800757C4(void);
extern void func_80076270(short x, short y, unsigned int value, int d, int a, u8 *b, u8 *c, short len);
extern void func_8007633C(s32 x, s32 y, s32 value, s32 a3, s32 a4, u8 *a5, u8 *a6);
extern s32 func_80077128(s32 *buf, u32 size);

#endif /* DH3_UI_TEXT_H */
