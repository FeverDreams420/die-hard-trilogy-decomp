#ifndef DH1_MENU_H
#define DH1_MENU_H

/* Menu and high-score records of DH1. */

#include "common.h"

typedef struct {
    s16 x;
    s16 y;
    s16 val;
} Unk800692B4_Arg;

typedef struct {
    u8 pad0[0x1C];
    s16 unk1C[5];
    s16 unk26[5];
    s16 unk30;
    s16 unk32;
    s16 unk34;
    s16 unk36;
    s16 unk38;
    s16 unk3A;
} Unk80054FEC;

typedef struct {
    u8 pad0[0x18];
    s32 unk18;
} Unk80055074;

typedef struct {
    char name[0x20];
    u16 key;
    u8 pad22[2];
    void (*func)(void *obj, s32 arg);
    s32 arg;
    u8 pad2C[4];
} MenuItem;

typedef struct {
    u8 pad0[0x1E];
    s16 back;
    MenuItem items[5];
} Menu;

typedef struct {
    u8 pad0[0x18];
    Menu *menu;
    s16 scale[5];
    s16 state[5];
    s16 unk30;
    s16 cursor;
} MenuObj;

typedef struct {
    s16 next;
    u32 score;
    char name[12];
} Unk80060C3C_Entry;

typedef struct {
    Unk80060C3C_Entry e[10];
    s16 free;
    s16 head;
    s16 last;
} Unk80060C3C_Table;

#endif /* DH1_MENU_H */
