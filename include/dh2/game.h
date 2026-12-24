#ifndef DH2_GAME_H
#define DH2_GAME_H

/* Variables that several game files use, and what src/dh2/dh2.c shares. */

#include "common.h"
#include "psyq/libgte.h"
#include "dh2/dh2.h"

extern s16 D_800B6AF8;
extern s16 D_800B6C38;
extern s32 D_800B6F30;
extern s16 D_800B7110;
extern SVECTOR D_800B72C0;

/* s16 in map.c. */
int func_80072734(s32 a, s32 b, s32 t);

void *func_80072768(void *data, s16 i);
void func_8007345C(void);
s32 func_800754C8(s32);
extern MATRIX *func_80075578(SVECTOR *r, MATRIX *m);
void func_800757A8(SVECTOR *rot, SVECTOR *v, SVECTOR *base, SVECTOR *out);

#endif /* DH2_GAME_H */
