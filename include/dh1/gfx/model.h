#ifndef DH1_GFX_MODEL_H
#define DH1_GFX_MODEL_H

/* Map cells and models: palettes, matrices, animated characters (src/dh1/gfx/model.c). */

#include "common.h"
#include "psyq/libgte.h"
#include "dh1/object.h"
#include "dh1/prim.h"
#include "dh1/vec.h"
#include "dh1/world.h"

extern VECTOR D_8007A8CC;
extern u16 D_8007C42C[];
extern u16 D_8007C432;
extern u16 D_8007C434;
extern u8 D_8007C450[];
/* The four places on screen for the view of an aiming enemy. */
typedef struct {
    s16 used;
    s16 x;
    s16 y;
} AimSlot;
extern AimSlot D_8007C4FC[];
extern s16 D_8007C4FE[];
extern s16 D_8007C500[];
extern const s16 D_8007C550[];
extern s16 D_8007C552;
extern const s16 D_8007C560[];
extern const s16 D_8007C570[];
extern const s16 D_8007C580[];
extern s16 D_8007C582;
extern const s16 D_8007C590[];
extern u8 D_8007FF40[][4];
extern void (*D_8007FF9C[])(ModelFace *f);
extern void (*D_8007FFB4)(ModelFace *tri);
extern void (*D_8008001C[])(ModelFace *f);
extern u8 D_8008011C[];
/* Per-type cell handler, stored in the cell the piece stands in. */
extern void (*D_80080254[])();
extern PanelShape D_8008041C[], D_800804BC[];
extern s16 D_8008055C[][3];
extern u16 D_80080574[];
extern SVECTOR D_800A2A10;
extern s16 D_800A2A18;
extern s16 D_800A2A1A;
extern u16 D_800A2A1C;
extern s16 D_800A2A1E;
extern s16 D_800A2A20;
extern s16 D_800A2A22;
extern u16 D_800A2A24;
extern s16 D_800A2A26;
extern u8 D_800A2A30[];
extern u8 D_800A2A34[];
extern u8 D_800A2A38[];
extern u8 D_800A2A3C[];
extern u8 D_800A2A40[];
extern u8 D_800A2A44[];
extern u8 D_800A2A48[];
extern u8 D_800A2A4C[];
extern u8 D_800A2A50[];
extern u8 D_800A2A54[];
extern u8 D_800A2A58[];
extern u8 D_800A2A5C[];
extern u8 D_800A2A60[];
extern u8 D_800A2A64[];
extern s16 D_800A2A68;
extern s32 D_800A2EFC;
extern u8 *D_800A2FAC;
extern SVECTOR D_800A30AC;
extern void *D_800A310C;
extern SVECTOR D_800A34B4;
extern SVECTOR *D_800A351C;
extern Entry16 *D_800A353C;
extern u16 D_800A79F2;
extern u16 D_800A79F4;
extern u8 *D_801D723C[];

void func_800223C8(MATRIX *m, s16 arg1);
void *func_80022600(void *);
void func_80022610(void);
void func_80022D60(Face *f);
void func_80023270(unsigned short *src, s16 t, u8 r, u8 g, u8 b, s32 unused);
void func_80023400(unsigned short *src);
MATRIX *func_80023450(SVECTOR *r, MATRIX *m);
MATRIX *func_8002384C(SVECTOR *rot, MATRIX *m);
MATRIX *func_80023C7C(SVECTOR *r, MATRIX *m);
s16 func_80023E80(void *obj, s32 *a, s32 *b);
void lerpVec3(s16 *a, s16 *b, s16 t, s16 *out);
void func_800248D4(void);
void func_80024A2C(Anim *src, Anim *dst);
void func_80024B28(Anim *obj, s16 idx);
void func_80024D00(Anim *obj);
int func_80024D64(int);
void setAnim();
s32 angleXZ(SVECTOR *a, SVECTOR *b);
void func_80028E14(SVECTOR *from, SVECTOR *to, SVECTOR *out);
void func_80028F00(VECTOR *from, VECTOR *to, SVECTOR *angle);
s16 func_800290D4(s16 a, s16 b);
s16 advanceAnim(Anim *anim);
void changeAnim(Anim *anim, s16 id, s16 time, s16 speed, s16 blend);
MATRIX *func_80023660(SVECTOR *r, MATRIX *m);

#endif /* DH1_GFX_MODEL_H */
