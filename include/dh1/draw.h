#ifndef DH1_DRAW_H
#define DH1_DRAW_H

/* Declared by src/dh1/draw.c for other files. */

#include "common.h"
#include "psyq/libgte.h"
#include "dh1/object.h"
#include "dh1/prim.h"

extern s32 D_800A2FBC;
extern Unk8002CE64_Prim *D_800A30A4;
extern s16 D_800A3224;
extern s32 D_800A326C;
extern u32 *gCurOt;
extern void *gNextPrim;
extern s32 D_800A3394;

void func_800308F8(Unk8002DB90_Face *f);
void func_80030EA4(Unk8002DB90_Face *f);
void func_80031070(void);
void func_80031200(Unk80031200 *p);
void func_80031320(Unk80045164 *obj);
void func_8003146C(Unk8003146C *obj);
void func_80031500(Unk80031500 *obj);
s16 func_80031C58(Anim *anim);
void func_80031ED0(SVECTOR *pos, SVECTOR *rot, s16 color);
void *func_8003219C(void *, void *);
s32 func_80032344(Unk80032344 *obj, s16 mode);

#endif /* DH1_DRAW_H */
