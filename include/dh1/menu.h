#ifndef DH1_MENU_H
#define DH1_MENU_H

/* MenuPage and high-score records of DH1. */

#include "common.h"

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} ModelPos;

/* key: the buttons that call func(menu, arg), or 0 for a slider and 0xFFFD to
 * 0xFFFF for the other settings. */
typedef struct {
    char name[0x20];
    u16 key;
    u8 pad22[2];
    void (*func)(void *obj, s32 arg);
    s32 arg;
    s32 value;
} MenuItem;

typedef struct {
    s16 x;
    s16 y;
    s16 scaleX;
    s16 scaleY;
    char title[0x14];
    s16 leftAlign;
    s16 back;
    MenuItem items[5];
} MenuPage;

/* The pause menu and the title screen's menu. The first six pointers are the
 * two frames' buffers, which only the pause menu keeps here. */
typedef struct {
    void *prims[2];
    void *sprites[2];
    void *bufs[2];
    MenuPage *page;
    s16 flash[5];
    s16 selected[5];
    s16 unk30; /* only written */
    s16 cursor;
    s16 open;
    s16 zoom;
    s16 holdTimer;
    s16 unk3A; /* only written */
    s16 state;
    s16 closing;
    s16 fade;
    s16 unk42; /* only written */
    s16 timer;
    s16 cdVolumeSet;
    s16 unk48; /* only written */
} MenuScreen;

typedef struct {
    s16 next;
    u32 score;
    char name[12];
} ScoreEntry;

typedef struct {
    ScoreEntry e[10];
    s16 free;
    s16 head;
    s16 last;
} ScoreTable;

#endif /* DH1_MENU_H */
