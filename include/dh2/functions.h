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

void func_8001EB8C(void);
void func_800474F0();
void *func_8004F238();
void func_80054C68(void);
void func_80055A30(void);
void func_80055ED4(SVECTOR *pos, SVECTOR *dir, u16 type);
void func_80058E94(void);
void func_80059118(SVECTOR *pos, u8 type, s16 flag, struct Task *t);
void func_8005D82C(s32 a, s16 x, s16 y, Unk8002A35C *pos, s32 scale, u8 *c0, u8 *c1, s32 otz);
s32 func_800622D4(void);
void func_80065564(void);
void func_8006F110(s16 arg0);
void func_800705A0(SVECTOR *pos, s32 a1, s32 a2, s32 a3, s16 arg4, struct Task *t);
extern int func_80072734(s32 a, s32 b, s32 t);
struct Task *func_800731DC(void (*fn)(), s16 size);
extern char *func_8007891C(char *s);
extern char *func_80078980(char *);
extern void func_80076478(s32 x, s32 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);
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

#endif /* DH2_FUNCTIONS_H */
