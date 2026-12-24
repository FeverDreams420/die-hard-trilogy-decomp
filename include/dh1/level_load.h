#ifndef DH1_LEVEL_LOAD_H
#define DH1_LEVEL_LOAD_H

/* Declared by src/dh1/level_load.c for other files. */

#include "common.h"
#include "dh1/object.h"
#include "dh1/world.h"

extern u16 D_80080A18[];
extern u8 *D_800A2F1C;
extern u16 *D_800A2F5C;
extern s16 D_800A2F6C;
extern s32 D_800A2FDC;
extern Unk800A30B4 *D_800A30B4;
extern s16 *D_800A31B4;
extern s16 D_800A31DC;
extern s16 D_800A324C;
extern u8 *D_800A32EC;
extern s32 D_800A339C;
extern void *D_800A33E4;
extern u8 *D_800A3474;
extern void (*D_800A34A4)(void);
extern struct Unk800584A4 *D_800A3564;
extern Grid D_800A79F0;
extern u16 D_800A79FE;
extern s16 D_800C38C8[];
extern s32 D_801D70F0[];
extern s16 D_801D72F0[];

void func_8003E1D0(void);
void func_8003E3CC(void);
void *getPackEntry(void *, s16);
void func_8003E474(void);
void func_8003E4E8(void);
void func_8003E77C(void *, s32);
void func_8003E85C(void);
void func_8003FCC8(void);
void func_8003FD70(void);

#endif /* DH1_LEVEL_LOAD_H */
