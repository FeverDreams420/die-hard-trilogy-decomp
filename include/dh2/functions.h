#ifndef DH2_FUNCTIONS_H
#define DH2_FUNCTIONS_H

/* Functions of the main game file, and the library functions it calls that
 * the psyq headers don't declare yet. */

#include "psyq/libgte.h"
#include "dh2/prim.h"
#include "task.h"

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Unk8002A35C;

void func_8001EA84(void);
void func_8001EB30(void);
void func_8001EB8C(void);
extern u8 func_8001F90C(void *a, SVECTOR *b, SVECTOR *c, s32 d);
void func_8002069C(void);
s32 func_80025254(Unk8002A35C *a, Unk8002A35C *b);
s32 func_80025570(s32 value, s32 target, s32 step);
extern MATRIX *func_80027444(SVECTOR *r, MATRIX *m);
void func_8003D2B4(void);
void func_8003D570(s32 arg);
void func_8003E6F4();
void func_800408FC(s16 colour, s16 idx);
void func_800469A8(void);
void func_80046FE0(s16 *box, s32 a, s32 b, s32 c);
void func_800474F0();
void *func_8004F238();
extern s32 func_8004FAC4(void);
void func_80054C68(void);
void func_80055A30(void);
void func_80055ED4(SVECTOR *pos, SVECTOR *dir, u16 type);
void func_80058E94(void);
void func_80059118(SVECTOR *pos, u8 type, s16 flag, struct Task *t);
void func_8005D82C(s32 a, s16 x, s16 y, Unk8002A35C *pos, s32 scale, u8 *c0, u8 *c1, s32 otz);
void func_8005F604();
s32 func_800622D4(void);
void func_80065564(void);
void func_80065E44(s16 id, void *pos);
void func_8006EBA0();
void func_8006F110(s16 arg0);
void func_800705A0(SVECTOR *pos, s32 a1, s32 a2, s32 a3, s16 arg4, struct Task *t);
void func_800707D8(void);
extern int func_80072734(s32 a, s32 b, s32 t);
struct Task *func_80072F2C(void (*fn)(), s16 size);
struct Task *func_800731DC(void (*fn)(), s16 size);
extern void func_8007345C(void);
s32 func_800754C8(s32);
extern void func_80076478(s32 x, s32 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);
extern void func_80076EF4(s32 x, s32 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);
extern char *func_8007891C(char *s);
extern char *func_80078980(char *);
extern MATRIX *func_80085EA0(MATRIX *m, VECTOR *v);
extern void func_800862A0(s32 a);

extern void AddPrim(void *ot, void *p);
extern u32 *ClearOTagR(u32 *ot, s32 n);
extern int DrawSync(int mode);
extern void SetDrawMode();
extern void SetPolyG3(void *p);
extern void SetPolyG4(POLY_G4 *p);
extern void SetSemiTrans(void *p, s32 abe);
extern void SetSprt(SPRT *p);
extern int VSync(int mode);
extern void *memcpy(void *dst, const void *src, u32 n);
extern VECTOR *ApplyMatrix(MATRIX *m, SVECTOR *v0, VECTOR *v1);
extern char *strcpy(char *, const char *);
extern s32 RotTransPers(SVECTOR *v0, s32 *sxy, s32 *p, s32 *flag);
extern s32 RotTransPers4(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, SVECTOR *v3, s32 *sxy0, s32 *sxy1, s32 *sxy2, s32 *sxy3, s32 *p, s32 *flag);
extern void PopMatrix(void);
extern void PushMatrix(void);
extern void SetLineG2(LINE_G2 *p);
extern void SetRotMatrix(MATRIX *m);
extern void SetShadeTex(void *p, s32 tge);
extern void SetTile(TILE *p);
extern void SetTransMatrix(MATRIX *m);

#endif /* DH2_FUNCTIONS_H */
