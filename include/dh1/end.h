#ifndef DH1_END_H
#define DH1_END_H

/* Declared by src/dh1/end.c for other files. */

#include "common.h"
#include "psyq/libgte.h"
#include "dh1/menu.h"
#include "dh1/state.h"
#include "dh1/vec.h"

extern s16 D_800854C0[];
extern s16 D_800874C0[];
extern s16 D_800A2E84;
extern s16 D_800A2F54;
extern s16 D_800A3114;
extern s16 D_800A3174;
extern s16 D_800A319C;
extern s16 D_800A32CC;
extern s16 D_800A336C;
extern Unk801C1EF0 D_801C1EF0;

s16 func_8005D780();
void func_8005E260(s16 arg0, s16 seconds);
void func_80060370();
void func_80060A80(Vec3s *, s16, s16);
s16 func_80060C3C(Unk80060C3C_Table *t, u32 score, char *name);
void func_800619C8(void);
int func_80061A30(short i);
s16 func_80061A58(SVECTOR *pos);
void func_80061C90(s16 arg0, s16 arg1);
void func_80061FF4(s32 arg0, s16 arg1, s16 arg2);
void func_800620A8(SVECTOR *pos, s32 size, s32 scale, u16 arg3, s16 arg4);
void func_800627B8(void);

#endif /* DH1_END_H */
