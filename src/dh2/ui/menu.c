#include "common.h"
#include "psyq/libetc.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "psyq/strings.h"
#include "task.h"
#include "dh2/dh2.h"
#include "dh2/marker.h"
#include "dh2/movie.h"
#include "dh2/texture.h"
#include "dh2/unk_8006EBA0.h"
#include "dh2/unk_801F7544.h"
#include "dh2/vec.h"
#include "dh2/game_types.h"
#include "dh2/game.h"
#include "dh2/engine/system.h"
#include "dh2/engine/volume.h"
#include "dh2/game_46C30.h"
#include "dh2/gfx/flat_poly.h"
#include "dh2/ui/menu.h"
#include "dh2/ui/results.h"
#include "dh2/ui/text.h"

extern char D_80093868[];
extern char *D_80097BE4[];
extern s32 D_801F9A90;

void func_8006EBA0();
void func_800707D8(void);
void func_8006C638(s32 arg0, s32 arg1);

INCLUDE_SDATA("asm/dh2/nonmatchings/ui/menu", D_800B676C);

INCLUDE_SDATA("asm/dh2/nonmatchings/ui/menu", D_800B6770);

INCLUDE_SDATA("asm/dh2/nonmatchings/ui/menu", D_800B6774);

extern s16 D_800B6DC8;

void func_8006C298(void) {
    if ((D_8009B46A & D_800B6FE8[D_800B6DC8]) || (D_8009B470 & D_800B6FE8[D_800B6DC8])) {
        func_80067138();
        D_800B7370->unk1782 = (D_800B7370->unk1782 + 1) % 6;
    }
    if (D_8009B468[0] & D_800B6FE8[D_800B6DC8]) {
        func_80067138();
        D_800B7370->unk1782 = (D_800B7370->unk1782 + 5) % 6;
    }
}

void func_8006C3DC(void) {
    if ((D_8009B468[1] & D_800B6FE8[D_800B6DC8]) || (D_8009B468[4] & D_800B6FE8[D_800B6DC8])) {
        func_80067138();
        D_800B7370->unk1780++;
    }
    if (D_8009B468[0] & D_800B6FE8[D_800B6DC8]) {
        func_80067138();
        D_800B7370->unk1780--;
    }
    D_800B7370->unk1780 &= 7;
}

void func_8006C4D8(void) {
    D_800B6AA0 = 3;
    D_800B6CB8 = 1;
    func_8004D264();
    D_800B6CB0 = 5;
    D_800B7260 = 0;
    D_800B6A6C = 0;
    D_800B6C48 = 0;
    D_800B6D08 = 0;
}

typedef struct {
    u8 pad0[0xD];
    u8 unkD;
    u8 unkE;
    u8 padF[3];
    u16 unk12;
    u16 unk14;
    u8 pad16[0x2F0 - 0x16];
} Unk8006C53C_Map;

typedef struct {
    Unk8006C53C_Map maps[8];
    s16 unk1780;
} Unk8006C53C;

void func_8006C53C(void) {
    D_800B6AA0 = 3;
    D_800B6CB8 = 1;
    func_8004D264();
    D_800B6CB0 = ((Unk8006C53C *)D_800B7370)->maps[D_800B7370->unk1780].unkD;
    D_800B7260 = ((Unk8006C53C *)D_800B7370)->maps[D_800B7370->unk1780].unkE;
    D_800B6A6C = ((Unk8006C53C *)D_800B7370)->maps[D_800B7370->unk1780].unk12;
    D_800B6A6C += ((Unk8006C53C *)D_800B7370)->maps[D_800B7370->unk1780].unk14 << 16;
    D_800B6C48 = 0;
    D_800B6D08 = 0;
}

void func_8006C638(s32 arg0, s32 arg1) {
    D_800B6AA0 = 9;
}

void func_8006C64C(Unk8006C64C *p) {
    s16 i;

    p->unk44 = 0;
    i = 4;
    do {
        p->unk2E[i] = 0;
        p->unk20[i] = 0x1000;
    } while (i--);
    p->unk3C = 0;
    p->unk2E[0] = 2;
    p->unk40 = 0;
}

typedef struct {
    u8 pad0[0x1C];
    u8 *unk1C;
} Unk8006C690;

extern u8 D_800975DC[];

void func_8006C690(Unk8006C690 *obj) {
    D_800B6F00->unk0 = 0;
    obj->unk1C = D_800975DC;
    func_8006C64C(obj);
}

typedef struct {
    u8 pad0[0x3E];
    s16 unk3E;
} Unk8006C714;

void func_8006C6C4(Unk8006C714 *obj) {
    obj->unk3E = 0;
    D_800B6CE0 = -1;
}

extern u8 *D_800BDA70[];

void func_8006C6DC(Unk8006C64C *obj, s16 i) {
    obj->unk1C = D_800BDA70[i];
    func_8006C64C(obj);
}

void func_8006C714(Unk8006C714 *obj) {
    obj->unk3E = 0;
}

void func_8006C71C(Unk8006C714 *obj, s32 unused) {
    D_800B6AA0 = 2;
    obj->unk3E = 0;
}

void func_8006C730(s16 t, s32 y) {
    POLY_G4 *p = D_800B7140;
    POLY_G4 *prim = p;
    s16 c;

    if ((u8 *)p - D_800B70A8 > 0xD7B7) {
        return;
    }
    p->x0 = p->x2 = 0x128;
    p->x1 = p->x3 = 0x1B4;
    p->y0 = p->y1 = y - 8;
    p->y2 = p->y3 = y + 8;
    p->r0 = 100;
    p->g0 = 0;
    p->b0 = 0;
    p->r2 = 100;
    p->g2 = 0;
    p->b2 = 0;
    p->r3 = 160;
    p->g3 = 60;
    p->b3 = 30;
    p->r1 = 160;
    p->g1 = 60;
    p->b1 = 30;
    SetPolyG4(p);
    p++;
    AddPrim(D_800B7018 + 2, prim);
    p->x0 = p->x2 = func_80072734(0x128, 0x1A0, t);
    p->x1 = p->x3 = func_80072734(0x12C, 0x1B4, t);
    p->y0 = p->y1 = y - 9;
    p->y2 = p->y3 = y + 9;
    c = func_80072734(0x78, 0xFF, t);
    p->r0 = c;
    p->g0 = c;
    p->b0 = c;
    p->r1 = c;
    p->g1 = c;
    p->b1 = c;
    c >>= 1;
    p->r2 = c;
    p->g2 = c;
    p->b2 = c;
    p->r3 = c;
    p->g3 = c;
    p->b3 = c;
    SetPolyG4(p);
    AddPrim(D_800B7018 + 1, p++);
    D_800B7140 = p;
}

void func_8006C8E4(void *p, void *q, s16 ang) {
    u8 *a = p;
    u8 *b = q;
    s32 v;
    u8 c;

    v = (D_800982E4[ang & 0xFFF] * 255) >> 12;
    c = v;
    if (v < 0) {
        a[0] = 0;
    } else {
        a[0] = c;
    }
    v = (D_800982E4[(ang + 0x400) & 0xFFF] * 255) >> 12;
    c = v;
    if (v < 0) {
        a[1] = 0;
    } else {
        a[1] = c;
    }
    v = (D_800982E4[(ang + 0x800) & 0xFFF] * 255) >> 12;
    c = v;
    if (v < 0) {
        a[2] = 0;
    } else {
        a[2] = c;
    }
    v = D_800982E4[(ang * 2) & 0xFFF] * 255;
    c = ABS(v) >> 12;
    b[0] = c;
    b[1] = c;
    b[2] = c;
}

void func_8006C9F4(s16 t, s32 y) {
    POLY_G4 *p = D_800B7140;
    POLY_G4 *prim = p;
    s16 c;
    SVECTOR unused;

    if ((u8 *)p - D_800B70A8 > 0xD7B7) {
        return;
    }
    p->x0 = p->x2 = 0x128;
    p->x1 = p->x3 = 0x1B4;
    p->y0 = p->y1 = y - 8;
    p->y2 = p->y3 = y + 8;
    func_8006C8E4(&p->r0, &p->r2, t);
    func_8006C8E4(&p->r1, &p->r3, t);
    SetPolyG4(p);
    p++;
    AddPrim(D_800B7018 + 2, prim);
    p->x0 = p->x2 = func_80072734(0x128, 0x1A0, t);
    p->x1 = p->x3 = func_80072734(0x12C, 0x1B4, t);
    p->y0 = p->y1 = y - 9;
    p->y2 = p->y3 = y + 9;
    c = func_80072734(0x78, 0xFF, t);
    p->r0 = c;
    p->g0 = c;
    p->b0 = c;
    p->r1 = c;
    p->g1 = c;
    p->b1 = c;
    c >>= 1;
    p->r2 = c;
    p->g2 = c;
    p->b2 = c;
    p->r3 = c;
    p->g3 = c;
    p->b3 = c;
    SetPolyG4(p);
    AddPrim(D_800B7018 + 1, p++);
    D_800B7140 = p;
}

typedef struct {
    u8 pad0[0x20];
    struct {
        s32 value;
        u8 pad4[0x10];
    } items[5];
} MenuPage;

typedef struct {
    u8 pad0[0x1C];
    MenuPage *page;
    u8 pad20[0x1C];
    s16 selected;
} Unk8006CB88;

extern u16 D_8009B480;
extern u16 D_8009B486;

void func_8006CB88(Unk8006CB88 *d) {
    MenuPage *page = d->page;

    if ((D_800B6B70 == 2 && (D_8009B480 & ((volatile s32 *)&D_800B6D60)[0])) || (D_800B6B70 == 4 && (D_8009B486 & D_800B6FE8[0]))) {
        page->items[d->selected].value = func_80025570((s16)page->items[d->selected].value, 0x107F, 0x80);
        if (page->items[d->selected].value == 0x107F) {
            page->items[d->selected].value = 0;
        }
        func_8003D6D4();
    }
    if (D_8009B46A & ((volatile s32 *)&D_800B6D60)[D_800B6DC8]) {
        page->items[d->selected].value = func_80025570((s16)page->items[d->selected].value, 0x1000, 0x80);
        func_8003D6D4();
    }
    if (D_8009B468[0] & ((volatile s32 *)&D_800B6D60)[D_800B6DC8]) {
        page->items[d->selected].value = func_80025570((s16)page->items[d->selected].value, 0, 0x80);
        func_8003D6D4();
    }
}

typedef struct {
    s16 x;
    s16 y;
    s16 sx;
    s16 sy;
    char *title;
    s16 unkC;
    struct {
        char *text;
        s32 type;
        s32 unk8;
        s32 unkC;
        s32 value;
    } items[5];
} Unk8006CD80_Page;

typedef struct {
    u8 pad0[0x1C];
    Unk8006CD80_Page *page;
    s16 flash[7];
    s16 state[7];
    u8 pad3C[4];
    s16 scale;
} Unk8006CD80;

extern Color4 D_800B676C;
extern Color4 D_800B6770;
extern Color4 D_800B6774;
extern s16 D_800B67D8;
extern s16 D_800B67DA;
extern u8 D_800B6404[];
extern char D_800B6384[];
extern s16 func_80076478(s32 x, s32 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);
void func_80076DD8(s16 x, s16 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);

s32 func_8006CD80(t, shadow)
    Unk8006CD80 *t;
    s16 shadow;
{
    Unk8006CD80_Page *page = t->page;
    s16 y = page->y;
    s16 x = page->x;
    Color4 a = D_800B676C;
    Color4 b = D_800B6770;
    Color4 c = D_800B6774;
    Color4 l0;
    Color4 l1;
    s16 i;
    u8 *c0;
    u8 *c1;
    s16 sx;
    s16 sy;

    i = 0;
    sx = D_800982E4[t->scale] * 3 >> 2;
    func_80076478(D_800B70E8 >> 1, y, func_80078980(page->title), sx, 0x600, a.c, c.c);
    if (shadow) {
        D_800B67D8 = 2;
        func_80076DD8((D_800B70E8 >> 1) + 6, y + 3, func_80078980(page->title), sx, 0x600, D_800B6404, D_800B6404);
    }
    y += 0x2C;
    while (page->items[i].text != NULL) {
        switch (t->state[i]) {
        case 0:
            c0 = c1 = b.c;
            break;
        case 2:
            t->state[i] = 1;
        case 1:
            c0 = a.c;
            c1 = c.c;
            break;
        }
        l0.c[0] = func_80072734(c0[0], 0xFF, t->flash[i]);
        l0.c[1] = func_80072734(c0[1], 0xFF, t->flash[i]);
        l0.c[2] = func_80072734(c0[2], 0xFF, t->flash[i]);
        l1.c[0] = func_80072734(c1[0], 0xFF, t->flash[i]);
        l1.c[1] = func_80072734(c1[1], 0xFF, t->flash[i]);
        l1.c[2] = func_80072734(c1[2], 0xFF, t->flash[i]);
        if (t->flash[i] > 0) {
            t->flash[i] -= 0x400;
        } else {
            t->flash[i] = 0;
        }
        if (page->items[i].type == -3) {
            sx = D_800982E4[t->scale] * page->sx >> 12;
            sy = page->sy;
            D_800B67DA = page->unkC;
            func_80076478(x, y, func_80078980(page->items[i].text), sx, sy, l0.c, l1.c);
            D_800B67DA = page->unkC;
            func_80076478(0x128, y, func_80078980(D_800B6384), sx, sy, l0.c, l1.c);
            if (shadow) {
                D_800B67D8 = 2;
                D_800B67DA = page->unkC;
                func_80076DD8(x + 6, y + 3, func_80078980(page->items[i].text), sx, sy, D_800B6404, D_800B6404);
                D_800B67D8 = 2;
                D_800B67DA = page->unkC;
                func_80076DD8(0x128, y + 3, func_80078980(D_800B6384), sx, sy, D_800B6404, D_800B6404);
            }
        } else if (page->items[i].type == -1) {
            sx = D_800982E4[t->scale] * page->sx >> 12;
            sy = page->sy;
            *func_8007891C(func_80078980(page->items[i].text)) = D_800B7370->unk1780 + '1';
            func_80076478(x, y, func_80078980(page->items[i].text), sx, sy, l0.c, l1.c);
            if (shadow) {
                D_800B67D8 = 2;
                func_80076DD8(x + 6, y + 3, func_80078980(page->items[i].text), sx, sy, D_800B6404, D_800B6404);
            }
        } else if (page->items[i].type == -2) {
            sx = D_800982E4[t->scale] * page->sx >> 12;
            sy = page->sy;
            D_800B67DA = -1;
            func_80076478(x, y, func_80078980(page->items[i].text), sx, sy, l0.c, l1.c);
            if (shadow) {
                D_800B67D8 = 2;
                D_800B67DA = -1;
                func_80076DD8(x + 6, y + 3, func_80078980(page->items[i].text), sx, sy, D_800B6404, D_800B6404);
            }
            func_8006C9F4(page->items[i].value, y);
        } else if (page->items[i].type == 0) {
            sx = D_800982E4[t->scale] * page->sx >> 12;
            sy = page->sy;
            D_800B67DA = -1;
            func_80076478(x, y, func_80078980(page->items[i].text), sx, sy, l0.c, l1.c);
            if (shadow) {
                D_800B67D8 = 2;
                D_800B67DA = -1;
                func_80076DD8(x + 6, y + 3, func_80078980(page->items[i].text), sx, sy, D_800B6404, D_800B6404);
            }
            func_8006C730(page->items[i].value, y);
        } else {
            sx = D_800982E4[t->scale] * page->sx >> 12;
            sy = page->sy;
            D_800B67DA = page->unkC;
            func_80076478(x, y, func_80078980(page->items[i].text), sx, sy, l0.c, l1.c);
            if (shadow) {
                D_800B67D8 = 2;
                D_800B67DA = page->unkC;
                func_80076DD8(x + 6, y + 3, func_80078980(page->items[i].text), sx, sy, D_800B6404, D_800B6404);
            }
        }
        i++;
        y += (page->sy * 15 >> 9) + 1;
    }
    if (t->scale < 0x400) {
        t->scale += 0x100;
    } else {
        t->scale = 0x400;
    }
    return y;
}

typedef struct {
    s16 buf;
    s16 env;
    u8 pad4[0xC];
} Unk800B61FC;

typedef struct {
    DRAWENV draw;
    DISPENV disp;
} Unk801F9884;

extern Unk801F9884 D_801F9884[];

void func_8006D640(void) {
    s16 buf;
    s16 i;
    s16 idx;
    u8 unused[8];

    D_800B61FC = D_8009348C;
    func_800665B4();
    func_80074AE4();
    idx = D_800B73D8;
    D_800B73D8 = D_800B73D8 + 1;
    buf = ((Unk800B61FC *)D_800B61FC)[idx].buf;
    if (((Unk800B61FC *)D_800B61FC)[D_800B73D8].buf == -1) {
        D_800B73D8 = 0;
    }
    if (buf != ((Unk800B61FC *)D_800B61FC)[D_800B73D8].buf) {
        D_800B7400 = buf;
        if (D_800B6F80 != (s16)D_800B7400) {
            i = 3;
            do {
                VSync(0);
                if (D_800B6F80 == (s16)D_800B7400) {
                    break;
                }
            } while (i--);
        }
    }
    PutDrawEnv(&D_801F9884[((Unk800B61FC *)D_800B61FC)[D_800B73D8].env].draw);
    DrawOTag(D_800B7018 + 0x3FF);
    D_800B73C0 = (D_800B73C0 + 1) & 1;
    D_800B63A8++;
    DrawSync(0);
    ClearOTagR(D_800B7018, 10);
}

typedef struct {
    s32 unk0;
    s32 unk4;
    void (*unk8)();
    s32 unkC;
    s32 pad10;
} Unk8006D80C_Item;

typedef struct {
    u8 pad0[0xE];
    s16 unkE;
    Unk8006D80C_Item items[1];
} Unk8006D80C_Page;

typedef struct {
    u8 pad0[0x1C];
    Unk8006D80C_Page *page;
    s16 scale[7];
    s16 state[7];
    s16 sel;
} Unk8006D80C;

extern s16 D_800B6DC8;
extern char D_800937D8[];
extern char D_800937F8[];
extern u8 D_800B6404[];
void func_80076DD8(s16 x, s16 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);

void func_8006D80C(m, show, y, c)
Unk8006D80C *m;
s16 show;
s16 y;
s16 c;
{
    Unk8006D80C_Page *page = m->page;
    Unk8006D80C_Item *item = &page->items[m->sel];

    if (D_8009B466 & D_800B6FE8[D_800B6DC8]) {
        func_80067138();
        m->state[m->sel] = 0;
        m->sel++;
        if (page->items[m->sel].unk0 == 0) {
            m->sel = 0;
        }
        m->state[m->sel] = 2;
        m->scale[m->sel] = 0x1000;
    }
    if (D_8009B464 & D_800B6FE8[D_800B6DC8]) {
        func_80067138();
        m->state[m->sel] = 0;
        m->sel--;
        if (m->sel == -1) {
            while (page->items[m->sel + 1].unk0 != 0) {
                m->sel++;
            }
        }
        m->state[m->sel] = 2;
        m->scale[m->sel] = 0x1000;
    }
    if ((D_8009B46C & D_800B6FE8[D_800B6DC8]) && page->unkE != 0) {
        func_80067138();
        func_8006C6DC((void *)m, page->unkE);
    }
    if (show) {
        if (item->unk4 <= 0) {
            func_80076478(0x100, y, func_80078980(D_800937D8), 0x600, 0x300, D_800B6400, D_800B63F0);
            func_80076DD8(0x106, y + 3, func_80078980(D_800937D8), 0x600, 0x300, D_800B6404, D_800B6404);
        } else {
            func_80076478(0x100, y, func_80078980(D_800937F8), 0x600, 0x300, D_800B6400, D_800B63F0);
            func_80076DD8(0x106, y + 3, func_80078980(D_800937F8), 0x600, 0x300, D_800B6404, D_800B6404);
        }
    }
    if (item->unk4 == 0 || item->unk4 == -2) {
        func_8006CB88((void *)m);
    } else if (item->unk4 == -1) {
        func_8006C3DC();
    } else if (item->unk4 == -3) {
        func_8006C298();
    } else if (D_800B6FE8[D_800B6DC8] & (&D_8009B464)[item->unk4]) {
        func_80067138();
        item->unk8(m, item->unkC);
    }
}

s16 func_8006DE18(void);


void func_8006DC08(void) {
    void *p = D_800B6DE0->vals;

    if (D_800B6AA0 != 9) {
        func_800665B4();
        D_800B6DC8 = func_8006DE18();
        func_80076478(0xA0, 0x4B, func_80078980(D_8009361C), 0xA28, 0x800, D_800B63F0, D_800B63E8);
        func_80076478(0xA0, 0x87, func_80078980(D_8009380C), 0xC80, 0x400, D_800B63E8, D_800B63F0);
        func_8006D80C(p, 0, 0, 0);
        func_8006CD80(p, 0);
        if (*(volatile s32 *)&D_800B6D60 != 0 || D_800B6D64 != 0) {
            D_800B7370->unk178E = 0;
        }
    }
}

extern u8 D_80097ABC[];
extern u8 D_80097A20[];

void func_8006DC08(void);

typedef struct {
    u8 pad0[0x1C];
    u8 *unk1C;
    u8 pad20[0x2A];
    s16 unk4A;
} Unk8006DD40;

void func_8006DD40(void) {
    Unk8006DD40 *p = (Unk8006DD40 *)D_800B6DE0->vals;

    func_8003D824();
    func_80066474();
    if (D_800B7370->maps[D_800B7370->unk1780][0xE] != 0) {
        p->unk1C = D_80097ABC;
    } else {
        p->unk1C = D_80097A20;
    }
    p->unk4A = 1;
    func_8006C64C(p);
    if (D_800B6DE0->func == D_800B7350) {
        TRAP();
    } else {
        D_800B6DE0->func = func_8006DC08;
    }
}

extern u16 D_8009B486;
extern u16 D_8009B488;
extern u16 D_8009B48A;
extern u16 D_8009B480;
extern u16 D_8009B482;

s16 func_8006DE18(void) {
    if (D_800B6B70 == 1) {
        return 0;
    }
    if (D_800B6B70 == 4) {
        if (D_8009B486 & D_800B6FE8[0]) {
            D_800B6FEC |= D_8009B470;
        }
        if (D_8009B488 & D_800B6FE8[0]) {
            D_800B6FEC |= D_8009B466;
        }
        if (D_8009B48A & D_800B6FE8[0]) {
            D_800B6FEC |= D_8009B47E;
        }
    }
    if (D_800B6B70 == 2) {
        if (D_8009B480 & D_800B6FE8[0]) {
            D_800B6FEC |= D_8009B470;
        }
        if (D_8009B482 & D_800B6FE8[0]) {
            D_800B6FEC |= D_8009B466;
        }
    }
    return 1;
}

typedef struct {
    u8 *prims[2];
    u8 pad8[8];
    u8 *sprites[2];
    u8 pad18[4];
    void *page;
    s16 unk20[7];
    s16 unk2E[7];
    s16 selected;
    s16 open;
    s16 unk40;
    s16 holdTimer;
    s16 unk44;
} Unk8006DF98;

extern Color4 D_800B676C;
extern Color4 D_800B6770;
extern Color4 D_800B6774;
extern MenuPage D_80097540;
extern MenuPage D_800977B0;
extern MenuPage D_80097714;
extern s16 D_800B7208;
extern s16 D_800B6EB8;
extern s16 D_800B72A8;
extern u16 D_8009B47C;
extern volatile s32 D_800B7148[];
void func_8003DBC4(void);
void func_8003DD54(void);
void func_8003D7F4(void);
void func_800652DC(void);
void func_80065328(void);
void func_80067194(void);
void func_8006D640(void);

void func_8006DF98(void) {
    Unk8006DF98 *d = (Unk8006DF98 *)D_800B6DE0->vals;
    Color4 c0 = D_800B676C;
    Color4 c1 = D_800B6774;
    Color4 c2 = D_800B6770;
    u8 unused[8];
    s16 i;
    s16 y;
    u16 frame;

    if (D_800B6AA0 != 3 || D_800B6D38 != 0) {
        return;
    }
    D_800B6DC8 = func_8006DE18();
    if (D_800B6B70 != 0) {
        if (D_8009B47C & ((volatile s32 *)&D_800B6D60)[D_800B6DC8]) {
            if (D_8009B47E & ((volatile s32 *)&D_800B6D60)[D_800B6DC8]) {
                d->holdTimer += 2;
                if ((s16)(d->holdTimer - 1) > 60) {
                    func_8006C71C(d, 0);
                }
                return;
            }
            d->holdTimer = 0;
            return;
        }
        if (!(D_800B6B70 == 4 && (D_8009B48A & D_800B6FE8[0])) && !(D_8009B47E & D_800B6FE8[D_800B6DC8])) {
            d->holdTimer = 0;
            return;
        }
    }
    if (D_800B6F00->unk0 != 0) {
        d->page = &D_80097540;
    } else {
        d->page = D_800975DC;
    }
    frame = D_800B73C0;
    DrawSync(0);
    ClearOTagR(D_800B7018, 10);
    D_800B73C0 ^= 1;
    for (i = 0; i < 0x401; i++) {
        D_8016A2F8[D_800B73C0].ot[i] = D_800B7018[i];
    }
    D_800B7208 = -1;
    d->prims[0] = D_8016A2F8[D_800B73C0].prim;
    d->sprites[0] = D_8016A2F8[D_800B73C0].data;
    d->prims[1] = D_8016A2F8[D_800B73C0].prim + 0x7000;
    d->sprites[1] = D_8016A2F8[D_800B73C0].data + 0xBB80;
    D_800B73C0 ^= 1;
    d->open = -1;
    func_8006C64C((Unk8006C64C *)d);
    func_8003D7F4();
    func_800652DC();
    D_800B6EB8 = 0;
    while (d->open != 0 || D_800B73C0 == (s16)frame) {
        if (D_800B6F00->unk0 != 0 && (D_8009B46C & *(volatile s32 *)&D_800B6FEC)) {
            D_800B7370->unk1782 = (D_800B7370->unk1782 + 1) % 6;
        }
        func_8006D640();
        D_800B6DC8 = func_8006DE18();
        func_8003DBC4();
        D_800B6B28 = (u8 *)(D_800B6B90 = (PackedFT4 *)d->sprites[D_800B73C0]);
        D_800B70A8 = D_800B7140 = d->prims[D_800B73C0];
        D_80097714.items[0].value = D_800B7370->unk1784;
        D_80097714.items[1].value = D_800B7370->unk1786;
        D_80097714.items[3].value = D_800B7370->unk1788;
        D_800977B0.items[3].value = D_800B6F00->unk12;
        D_800977B0.items[0].value = D_800B6F00->unk6;
        D_800977B0.items[1].value = D_800B6F00->unk4;
        D_800977B0.items[2].value = D_800B6F00->unkA;
        y = func_8006CD80(d, -1);
        func_8006D80C(d, -1, y, -1);
        D_800B7370->unk1784 = D_80097714.items[0].value;
        D_800B7370->unk1786 = D_80097714.items[1].value;
        D_800B7370->unk1788 = D_80097714.items[3].value;
        D_800B6F00->unk12 = D_800977B0.items[3].value;
        D_800B6F00->unk6 = D_800977B0.items[0].value;
        D_800B6F00->unk4 = D_800977B0.items[1].value;
        D_800B6F00->unkA = D_800977B0.items[2].value;
        if (d->page == &D_80097714) {
            if (d->selected == 1) {
                if ((D_8009B470 & D_800B6FE8[D_800B6DC8]) || (D_8009B468[0] & D_800B7148[D_800B6DC8]) || (D_8009B46A & D_800B7148[D_800B6DC8])) {
                    func_80067194();
                }
            } else if (d->selected == 0) {
                func_8003D750();
                goto done;
            }
        }
        func_8003D7F4();
    done:
        if (D_800B6AA0 == 9) {
            d->open = 0;
        }
        if (D_800B6B70 == 4 && (D_8009B48A & D_800B6FE8[0])) {
            d->open = 0;
        }
        if (D_8009B47E & D_800B6FE8[D_800B6DC8]) {
            d->open = 0;
        }
        if ((s16)func_8006B040() != 0) {
            d->open = 0;
        }
    }
    func_8006D640();
    D_800B6B28 = (u8 *)(D_800B6B90 = (PackedFT4 *)D_8016A2F8[D_800B73C0].data);
    D_800B70A8 = D_800B7140 = D_8016A2F8[D_800B73C0].prim;
    if (D_800B6AA0 != 2) {
        func_80065328();
        func_8003D750();
    } else {
        func_8003DD54();
        D_800B72A8 = -1;
    }
    D_800B7208 = 0;
    DrawSync(0);
    VSync(0);
}

extern MenuPage D_800977B0;
extern u8 D_80097678[];
extern MenuPage D_80097714;
extern u8 D_8009784C[];
extern u8 D_800978E8[];
extern u8 D_80097984[];
extern u8 *D_800BDA74[7];

void func_8006DF98(void);

typedef struct {
    u8 pad0[0x18];
    s16 unk18;
    u8 pad1A[0x28];
    s16 unk42;
} Unk8006E740;

void func_8006E740(void) {
    struct Task *t = D_800B6DE0;
    Unk8006E740 *p;

    t->r = 0xFF;
    p = (Unk8006E740 *)t->vals;
    D_800B6DE0->g = 0;
    D_800B6DE0->b = 0;
    p->unk18 = -1;
    p->unk42 = 0;
    D_800BDA74[0] = D_800975DC;
    D_800BDA74[1] = (u8 *)&D_800977B0;
    D_800BDA74[2] = D_80097678;
    D_800BDA74[3] = (u8 *)&D_80097714;
    D_800BDA74[4] = D_8009784C;
    D_800BDA74[5] = D_800978E8;
    D_800BDA74[6] = D_80097984;
    D_800B71A0 = 0;
    D_800B7428 = 0;
    if (D_800B6DE0->func == D_800B7350) {
        TRAP();
    } else {
        D_800B6DE0->func = func_8006DF98;
    }
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    char unk12[0x20];
    s16 unk32;
} Unk8006E838;

void func_8006E838(void) {
    Unk8006E838 *p = (Unk8006E838 *)D_800B6DE0->vals;
    SVECTOR v;

    if (p->unkC != 0) {
        p->unkC--;
        return;
    }
    v.vx = func_80072734(p->unk0, p->unk4, p->unkA);
    v.vy = func_80072734(p->unk2, p->unk6, p->unkA);
    func_80076478(v.vx, v.vy, p->unk12, 4000, p->unk10, D_800B6400, D_800B63E8);
    p->unkA -= p->unk8;
    if (p->unkA <= 0) {
        p->unkA = 0;
        if (--p->unk32 < 0 || (D_8009B468[4] & D_800B6FE8[D_800B6DC8])) {
            func_8007345C();
        }
    }
}

void func_8006E960(void) {
    struct Task *t;
    Unk8006E838 *p;

    t = func_80072F2C(func_8006E838, 0x34);
    if (t != NULL) {
        p = (Unk8006E838 *)t->vals;
        p->unkE = D_800B7430 + 1;
        if (p->unkE < 10) {
            func_8007891C(func_80078980(D_80093868))[0] = p->unkE + '0';
            func_8007891C(func_80078980(D_80093868))[1] = 0;
        } else {
            func_8007891C(func_80078980(D_80093868))[0] = p->unkE % 10 + '0';
            func_8007891C(func_80078980(D_80093868))[1] = p->unkE / 10 + '0';
        }
        strcpy(p->unk12, func_80078980(D_80093868));
        p->unk10 = 1800;
        p->unkC = 10;
        p->unk6 = 90;
        p->unk4 = 600;
        p->unk2 = 90;
        p->unk0 = 0x100;
        p->unk32 = 30;
        p->unk8 = 400;
        p->unkA = 0x1000;
    }
    t = func_80072F2C(func_8006E838, 0x34);
    if (t != NULL) {
        p = (Unk8006E838 *)t->vals;
        strcpy(p->unk12, func_80078980(D_80097BE4[D_800B7430]));
        p->unk10 = 1800;
        p->unkC = 20;
        p->unk6 = 140;
        p->unk4 = -100;
        p->unk2 = 140;
        p->unk0 = 0x100;
        p->unkA = 0x1000;
        p->unk8 = 400;
        p->unk32 = 20;
    }
}

void func_8006EBA0(void) {
    s16 cx = D_800B70E8 / 2;
    s16 cy = D_800B71C8 / 2;
    POLY_G3 *tri = D_800B7140;
    Unk8006EBA0 *p = (Unk8006EBA0 *)D_800B6DE0->vals;
    s16 angle = p->unkA0;
    s16 level = p->unkA4;
    POLY_G4 *quad;
    s16 i;
    s16 next;
    s32 inner;
    s32 outer;
    s32 turned;

    if ((u8 *)tri - D_800B70A8 > 0xD38B) {
        p->unkA4 = -1;
    }
    if (p->unkA4 < 0 || (D_8009B47E & D_800B7258[0])) {
        D_800B6AA0 = 4;
        func_8007345C();
        return;
    }
    if (p->unkA6-- > 0) {
        return;
    }
    p->unkA0 += p->unkA2;
    i = 15;
    do {
        quad = (POLY_G4 *)(tri + 1);
        next = (i + 1) % 16;
        tri->x0 = cx;
        tri->y0 = cy;
        quad->x2 = tri->x1 = cx + (D_800982E4[(p->unk0[next] + angle) & 0xFFF] * p->unk20[next] >> 12);
        turned = angle + 0x400;
        quad->y2 = tri->y1 = cy + (D_800982E4[(p->unk0[next] + turned) & 0xFFF] * p->unk20[next] >> 12);
        quad->x3 = tri->x2 = cx + (D_800982E4[(p->unk0[i] + angle) & 0xFFF] * p->unk20[i] >> 12);
        quad->y3 = tri->y2 = cy + (D_800982E4[(p->unk0[i] + turned) & 0xFFF] * p->unk20[i] >> 12);
        quad->x0 = cx + (D_800982E4[(p->unk0[next] + angle) & 0xFFF] * p->unk40[next] >> 12);
        quad->y0 = cy + (D_800982E4[(p->unk0[next] + turned) & 0xFFF] * p->unk40[next] >> 12);
        quad->x1 = cx + (D_800982E4[(p->unk0[i] + angle) & 0xFFF] * p->unk40[i] >> 12);
        quad->y1 = cy + (D_800982E4[(p->unk0[i] + turned) & 0xFFF] * p->unk40[i] >> 12);
        tri->r0 = 0xFF;
        tri->g0 = 0xFF;
        tri->b0 = 0xFF;
        inner = func_80072734(0xFF, 0x78, level);
        if (level < 0x800) {
            outer = func_80072734(0xFF, 0, level * 2);
        } else {
            outer = 0;
        }
        tri->r1 = outer;
        tri->g1 = inner;
        tri->b1 = 0xFF;
        tri->r2 = outer;
        tri->g2 = inner;
        tri->b2 = 0xFF;
        SetPolyG3(tri);
        SetSemiTrans(tri, 1);
        AddPrim(D_800B7018, tri);
        quad->r0 = outer;
        quad->g0 = outer;
        quad->b0 = outer;
        quad->r1 = outer;
        quad->g1 = outer;
        quad->b1 = outer;
        quad->r2 = outer;
        quad->g2 = inner;
        quad->b2 = 0xFF;
        quad->r3 = outer;
        quad->g3 = inner;
        quad->b3 = 0xFF;
        SetPolyG4(quad);
        SetSemiTrans(quad, 1);
        AddPrim(D_800B7018, quad++);
        tri = (POLY_G3 *)quad;
    } while (i--);
    i = 15;
    do {
        if (p->unk20[i] < 0x140) {
            p->unk20[i] += p->unk60[i];
        }
        if (p->unk40[i] < 0x280) {
            p->unk40[i] += p->unk80[i];
        }
    } while (i--);
    SetDrawMode(tri, 1, 1, D_8015EB78[0].tpage1, 0);
    AddPrim(D_800B7018, tri);
    D_800B7140 = (DR_MODE *)tri + 1;
    p->unkA4 -= 0x40;
}

void func_8006F110(s16 arg0) {
    Unk801F7544 *v = (Unk801F7544 *)D_801F7540[1]->vals;
    struct Task *t;
    Unk8006EBA0 *d;
    s16 i;
    s32 j;

    if (D_801F7540[1] != NULL) {
        t = func_800731DC(func_8006EBA0, 0xA8);
        if (t != NULL) {
            D_800B6AA0 = 8;
            d = (Unk8006EBA0 *)t->vals;
            i = 15;
            do {
                d->unk20[i] = 0;
                d->unk60[i] = func_800754C8(5) + 2;
                d->unk40[i] = 0;
                d->unk80[i] = func_800754C8(8) + 8;
            } while (i--);
            i = 15;
            do {
                j = i;
                d->unk0[j] = j << 8;
            } while (i--);
            d->unkA4 = 0x1000;
            d->unkA6 = 0x10;
            d->unkA0 = func_800754C8(0x1000);
            d->unkA2 = arg0;
            v->unk18A = 0x60;
            v->unk18E = 0x30;
            if ((s16)func_800754C8(2) != 0) {
                v->unk18E = -0x30;
            }
            v->unk18C = 0;
            v->unk190 = -1;
        }
    }
}

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad6;
    SVECTOR unk8;
    s16 rot[20];
    s16 spin[20];
    s16 bright[20];
    s16 unk88[20];
    s16 unkB0;
    s16 unkB2;
    s16 unkB4;
    s16 unkB6;
    s16 unkB8;
    s16 unkBA;
    s16 unkBC;
} Unk8006F9B0_Data;

void func_8006F258(void) {
    Unk8006F9B0_Data *p = (Unk8006F9B0_Data *)D_800B6DE0->vals;
    POLY_GT4 *quad = D_800B7140;
    DVECTOR sxy;
    s32 w;
    s32 h;
    s32 wx;
    s32 wy;
    s16 d;
    s16 c;
    s16 i;
    s16 j;
    s16 n;
    s16 k;
    s16 m;
    Unk8015EB78 *tex;

    if ((u8 *)quad - D_800B70A8 < 0xD590) {
        if (p->unkBA-- > 0) {
            return;
        }
        p->y += p->unk8.vy;
        p->x += p->unk8.vx;
        p->z += p->unk8.vz;
        p->y -= 8;
        SetRotMatrix(&D_80169F78);
        SetTransMatrix(&D_80169F78);
        D_800B6F30 = RotTransPers((SVECTOR *)p, (s32 *)&sxy, &D_800B6A90, &D_800B7198) * 4;
        d = func_80077398((SVECTOR *)p, &D_800B6E00);
        quad = D_800B7140;
        if (d >= 0x100 && d <= 0x4000 && D_800B6F30 >= 0x100 && !(D_800B7198 & 0xFFFFE000)) {
            goto draw;
        }
    }
    func_8007345C();
    return;
draw:
    w = p->unkB0 * D_800B71C0 / D_800B6F30;
    h = p->unkB2 * D_800B71C0 / D_800B6F30;
    wx = p->unkB4 * D_800B71C0 / D_800B6F30;
    wy = p->unkB6 * D_800B71C0 / D_800B6F30;
    c = p->unkB8;
    D_800B6F30 >>= 2;
    if (D_800B6F30 < 0x400) {
        c = (u32)(c * (d - 0x800)) >> 10;
    }
    i = 3;
    do {
        j = 2;
        do {
            n = i + j * 5;
            quad->x0 = i * w + (D_800982E4[p->rot[n] & 0xFFF] * wx >> 12) + sxy.vx;
            quad->y0 = j * h + (D_800982E4[(p->rot[n] + 0x400) & 0xFFF] * wy >> 12) + sxy.vy;
            quad->b0 = quad->g0 = quad->r0 = (u32)(p->bright[n] * c) >> 12;
            k = n + 1;
            quad->x1 = (i + 1) * w + (D_800982E4[p->rot[k] & 0xFFF] * wx >> 12) + sxy.vx;
            quad->y1 = j * h + (D_800982E4[(p->rot[k] + 0x400) & 0xFFF] * wy >> 12) + sxy.vy;
            quad->b1 = quad->g1 = quad->r1 = (u32)(p->bright[k] * c) >> 12;
            k = n + 5;
            quad->x2 = i * w + (D_800982E4[p->rot[k] & 0xFFF] * wx >> 12) + sxy.vx;
            quad->y2 = (j + 1) * h + (D_800982E4[(p->rot[k] + 0x400) & 0xFFF] * wy >> 12) + sxy.vy;
            quad->b2 = quad->g2 = quad->r2 = (u32)(p->bright[k] * c) >> 12;
            k = n + 6;
            quad->x3 = (i + 1) * w + (D_800982E4[p->rot[k] & 0xFFF] * wx >> 12) + sxy.vx;
            quad->y3 = (j + 1) * h + (D_800982E4[(p->rot[k] + 0x400) & 0xFFF] * wy >> 12) + sxy.vy;
            quad->b3 = quad->g3 = quad->r3 = (u32)(p->bright[k] * c) >> 12;
            k = i + j * 4;
            tex = (Unk8015EB78 *)(p->unk88[k] + (s32)D_8015EB78);
            *(u32 *)&quad->u0 = *(u32 *)&tex->u0;
            *(u32 *)&quad->u1 = *(u32 *)&tex->u1c;
            *(u16 *)&quad->u2 = *(u16 *)&tex->u2;
            *(u16 *)&quad->u3 = *(u16 *)&tex->u3;
            SetPolyGT4(quad);
            quad->code |= 2;
            AddPrim(D_800B7018 + (D_800B6F30 >> 3), quad++);
        } while (j--);
    } while (i--);
    m = 19;
    do {
        p->rot[m] += p->spin[m];
    } while (m--);
    p->unkB8 = func_80025570(p->unkB8, 0x1000, 0x80);
    D_800B7140 = quad;
}

extern struct Task *func_8007307C(void (*fn)(), s16 flags, s16 size);

void func_8006F9B0(SVECTOR *pos, SVECTOR *rot) {
    struct Task *t;
    Unk8006F9B0_Data *d;
    SVECTOR v;
    s16 i;
    s16 j;
    s16 n;
    s16 r;
    s16 c;

    t = func_8007307C(func_8006F258, 0x10, 0xBE);
    if (t == NULL) {
        return;
    }
    d = (Unk8006F9B0_Data *)t->vals;
    d->x = pos->vx;
    d->y = pos->vy;
    d->z = pos->vz;
    r = func_800754C8(2024);
    c = d->x - 0x400;
    d->x = r + c;
    r = func_800754C8(2024);
    c = d->z - 0x400;
    d->z = r + c;
    r = func_800754C8(2024);
    c = d->y - 0x400;
    d->y = r + c;
    if ((s16)func_800754C8(2) != 0) {
        d->y = D_800B6E00.vy + 5024;
    } else {
        d->y = D_800B6E00.vy - 0x200;
    }
    r = func_800754C8(0x100);
    c = d->y - 0x80;
    d->y = r + c;
    v.vx = 0;
    v.vy = 0;
    v.vz = func_800754C8(0x10) + 200;
    func_80024F70(rot, &v, &D_800B67D0, &d->unk8);
    i = 19;
    do {
        d->unk88[i] = 0x2F1C;
        d->bright[i] = 0;
    } while (i--);
    for (j = 1; j < 4; j++) {
        for (i = 1; i < 3; i++) {
            n = j + i * 5;
            d->bright[n] = func_800754C8(0x60) + 0x20;
        }
    }
    for (j = 1; j < 3; j++) {
        d->unk88[j] = 0x2D3C;
        d->unk88[j + 8] = 0x30FC;
    }
    for (i = 1; i < 2; i++) {
        d->unk88[i * 4] = 0x2EE0;
        d->unk88[i * 4 + 3] = 0x2F58;
    }
    d->unk88[0] = 0x2D00;
    d->unk88[3] = 0x2D78;
    d->unk88[8] = 0x30C0;
    d->unk88[11] = 0x3138;
    d->unkB0 = func_800754C8(1200) + 800;
    d->unkB2 = d->unkB0 * ((s16)func_800754C8(2024) + 0x418) >> 12;
    d->unkB4 = d->unkB0 / 3;
    d->unkB6 = d->unkB2 / 3;
    d->unkBA = func_800754C8(20);
    d->unkB8 = 0;
    d->unkBC = func_800754C8(2);
    i = 19;
    do {
        d->rot[i] = func_800754C8(0x1000);
        d->spin[i] = func_800754C8(0x10) - 8;
    } while (i--);
}

s16 func_8006FD28(SVECTOR *v) {
    return 0x1000 - (SquareRoot0((v->vx * v->vx + v->vz * v->vz) >> 4) << 14) / 16000;
}

typedef struct {
    SVECTOR pos[32];
    u8 colour[32];
    u8 dx[32];
    u8 dz[32];
    u8 count;
    s16 offset;
} Unk8006FDB8;

typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 pad;
} Unk80097C04;

extern Unk80097C04 D_80097C04[];

void func_8006FDB8(void) {
    Unk8006FDB8 *p = (Unk8006FDB8 *)D_800B6DE0->vals;
    s16 i;
    TILE_1 *prim = D_800B7140;
    s16 c;
    s16 k;

    if ((u8 *)prim - D_800B70A8 > 0xD67F) {
        return;
    }
    SetRotMatrix(&D_80169F78);
    SetTransMatrix(&D_80169F78);
    p->offset = (p->offset + 0x30) % 10000;
    i = 31;
    do {
        RotTransPers(&p->pos[i], (s32 *)&prim->x0, &D_800B6A90, &D_800B7198);
        c = func_8006FD28(&p->pos[i]);
        if (c < 0) {
            p->pos[i].vz = -(p->pos[i].vz * 975 >> 10);
            p->pos[i].vx = -(p->pos[i].vx * 975 >> 10);
        } else {
            prim->r0 = D_80097C04[p->colour[i] & 7].r * c >> 12;
            prim->g0 = D_80097C04[p->colour[i] & 7].g * c >> 12;
            prim->b0 = D_80097C04[p->colour[i] & 7].b * c >> 12;
            SetTile1(prim);
            AddPrim(D_800B7018 + 0x3FF, prim++);
            p->pos[i].vx += p->dx[i];
            p->pos[i].vz += p->dz[i];
        }
    } while (i--);
    D_800B7140 = prim;
    i = func_800754C8(32);
    p->colour[i] = func_800754C8(6) + 2;
    p->pos[i].vx = func_800754C8(16000) * 2 - 16000;
    p->pos[i].vy = -4000;
    p->pos[i].vz = func_800754C8(16000) * 2 - 16000;
    k = func_800754C8(4);
    p->dx[i] = 0;
    p->dz[i] = 0x30;
    if (k == 0) {
        if (p->count & 1) {
            p->colour[i] = 0;
            p->pos[i].vx = p->pos[i].vx / 10000 * 10000 + 0x80;
            p->dz[i] -= func_800754C8(4) + 16;
        } else {
            p->colour[i] = 1;
            p->pos[i].vx = p->pos[i].vx / 10000 * 10000 - 0x80;
            p->dz[i] += func_800754C8(4) + 16;
        }
        p->count++;
    } else if (k == 1) {
        if (p->count & 1) {
            p->colour[i] = 0;
            k = (p->pos[i].vz - p->offset) / 10000;
            p->pos[i].vz = k * 10000 + p->offset + 0x80;
            p->dx[i] = func_800754C8(3) + 16;
        } else {
            p->colour[i] = 1;
            k = (p->pos[i].vz - p->offset) / 10000;
            p->pos[i].vz = k * 10000 + p->offset - 0x80;
            p->dx[i] = -16 - func_800754C8(4);
        }
        p->count++;
    }
}

typedef struct {
    u8 pad0[0xF4];
    SVECTOR unkF4;
    s16 unkFC;
} Unk800702F0;

typedef struct {
    u8 pad0[0x378];
    s16 unk378;
    s16 unk37A;
} Unk800702F0_T;

void func_800702F0(Unk800702F0 *o) {
    DVECTOR sxy;
    SVECTOR d;
    SVECTOR r;
    Unk800702F0_T *t;
    s32 k;

    if (D_801F7540[2] == NULL || D_800B6AA0 == 5) {
        return;
    }
    t = (Unk800702F0_T *)D_801F7540[2]->vals;
    SetRotMatrix(&D_80169F78);
    SetTransMatrix(&D_80169F78);
    RotTransPers(&o->unkF4, (s32 *)&sxy, &D_800B6A90, &D_800B7198);
    if (sxy.vx > 0x40 && sxy.vx < D_800B70E8 - 0x40 && sxy.vy > 0x20 && sxy.vy < D_800B71C8 - 0x20) {
        o->unkFC = 0;
        return;
    }
    d.vx = sxy.vx;
    d.vz = sxy.vy;
    if (++o->unkFC < 15) {
        return;
    }
    D_800B72E8.vx = t->unk378;
    D_800B72E8.vz = t->unk37A;
    D_800B72E8.vy = 0;
    r.vz = func_80025254((Unk8002A35C *)&d, (Unk8002A35C *)&D_800B72E8);
    r.vx = 0;
    r.vy = 0;
    d.vy = 0;
    d.vx -= D_800B72E8.vx;
    d.vz -= D_800B72E8.vz;
    if (func_80025998(&d) < 0x40) {
        return;
    }
    func_80025860(&d);
    k = D_800B71C0 / 12;
    sxy.vx = t->unk378 + ((((d.vx * k) >> 12) * 0x19A0) >> 12);
    sxy.vy = t->unk37A + ((d.vz * k) >> 12);
    func_8005D82C(D_801F9A90, sxy.vx, sxy.vy, &r, ((D_800B6CC8 * 8) & 0xFF) | 0x100, D_800B63E0, D_800B63E8, 1);
}

typedef struct {
    s16 x, y, z, w;
} Unk800705A0_V;

typedef struct {
    u8 pad0[8];
    Unk800705A0_V unk8[16];
    s16 unk88;
    s16 unk8A[19];
    s32 unkB0;
    s32 unkB4[1];
} Unk800705A0;

extern s32 D_801F9A84;
extern u8 D_800B63F8[];

void func_800705A0(SVECTOR *pos, s32 b, s32 c, s32 d, s16 id, Unk800705A0_Src *src) {
    SVECTOR unused;
    DVECTOR sxy;
    Unk800705A0 *p;
    s32 size;

    SetRotMatrix(&D_80169F78);
    SetTransMatrix(&D_80169F78);
    if (D_801F7540[22] == NULL) {
        return;
    }
    p = (Unk800705A0 *)D_801F7540[22]->vals;
    if (id == -1) {
        p->unkB0 = -2;
    }
    RotTrans(pos, &D_801F6C7C, &D_800B7198);
    if (D_801F6C7C.vz >= 0x100 && D_801F6C7C.vz <= 0x4000) {
        D_800B6F30 = RotTransPers(pos, &sxy, &D_800B6A90, &D_800B7198) - 0x48;
        if (D_800B6F30 > 0x20 && !(D_800B7198 & ~0x1FFF)) {
            size = (D_800B71C0 << 11) / D_800B6F30;
            if (size < 0x200) {
                size = 0x200;
            }
            if (size > 0x800) {
                size = 0x800;
            }
            if (sxy.vx >= -0x9F && sxy.vx < 0x320) {
                func_8005D82C(D_801F9A84, sxy.vx, sxy.vy, &D_800B67D0, size, D_800B63F4, D_800B63F8, D_800B6F30);
            }
            (p->unk8 + p->unk88)->x = pos->vx;
            (p->unk8 + p->unk88)->y = pos->vy;
            (p->unk8 + p->unk88)->z = pos->vz;
            p->unk8A[p->unk88] = id;
            p->unkB4[p->unk88] = src->unk20;
            p->unk88++;
        }
    }
}

void func_800707D8(void) {
    Unk80070C08 *p = (Unk80070C08 *)D_800B6DE0->vals;
    DVECTOR sxy;
    s16 best = 0x2000;
    s16 found = -1;
    s16 i;
    s32 dist;
    s32 coord;

    for (i = 0; i < p->unk88; i++) {
        if (p->unkB4[i] == p->unkB0) {
            found = i;
            break;
        }
    }
    if (found != -1) {
        PushMatrix();
        SetRotMatrix(&D_80169F78);
        SetTransMatrix(&D_80169F78);
        RotTransPers(&p->unk8[found], (s32 *)&sxy, &D_800B6A90, &D_800B7198);
        PopMatrix();
        if (sxy.vx < 0x20 || sxy.vx > D_800B70E8 - 0x20 || sxy.vy < 0x20 || sxy.vy > D_800B71C8 - 0x20) {
            found = -1;
        }
    }
    if (found == -1) {
        p->unkB0 = -1;
        for (i = 0; i < p->unk88; i++) {
            if (p->unk8A[i] < best) {
                best = p->unk8A[i];
                found = i;
            }
        }
    }
    if (found != -1) {
        p->unkB0 = p->unkB4[found];
        p->unkF4.vx = (p->unk8 + found)->vx;
        p->unkF4.vy = (p->unk8 + found)->vy;
        p->unkF4.vz = (p->unk8 + found)->vz;
        D_800B72E8.vx = (p->unk8 + found)->vx - p->unk0;
        D_800B72E8.vy = (p->unk8 + found)->vy - p->unk2;
        D_800B72E8.vz = (p->unk8 + found)->vz - p->unk4;
        dist = func_80025998(&D_800B72E8);
        if (dist < 0x140 || p->unkAA == 0) {
            p->unk0 = (p->unk8 + found)->vx;
            p->unk2 = (p->unk8 + found)->vy;
            p->unk4 = (p->unk8 + found)->vz;
        } else {
            coord = p->unk0 + D_800B72E8.vx * 0x140 / dist;
            p->unk0 = coord;
            coord = p->unk2 + D_800B72E8.vy * 0x140 / dist;
            p->unk2 = coord;
            coord = p->unk4 + D_800B72E8.vz * 0x140 / dist;
            p->unk4 = coord;
        }
        p->unkAA = func_80025570(p->unkAA, 0x1000, D_800B639E * 200);
        p->unkAC = 0x10;
    } else {
        p->unkAA = 0;
    }
    if (p->unkAA != 0) {
        func_800474F0((SVECTOR *)p, p->unkAA, 0x8FC, 0, p->unk8A[found]);
        if (D_800B6B70 != 4) {
            func_800702F0(p);
        }
    }
    p->unk88 = 0;
}

void func_80070C08(void) {
    struct Task *t = D_800B6DE0;
    Unk80070C08 *p = (Unk80070C08 *)t->vals;

    p->unk88 = 0;
    p->unkAA = 0;
    p->unkAC = 0;
    p->unkB0 = -1;
    p->unkFC = 0;
    p->unk0 = D_800B6E00.vx;
    p->unk2 = D_800B6E00.vy;
    p->unk4 = D_800B6E00.vz;
    if (t->func == D_800B7350) {
        TRAP();
    } else {
        t->func = func_800707D8;
    }
}

INCLUDE_DATA("asm/dh2/nonmatchings/ui/menu", D_80097540);

INCLUDE_DATA("asm/dh2/nonmatchings/ui/menu", D_800975DC);

INCLUDE_DATA("asm/dh2/nonmatchings/ui/menu", D_80097678);

INCLUDE_DATA("asm/dh2/nonmatchings/ui/menu", D_80097714);

INCLUDE_DATA("asm/dh2/nonmatchings/ui/menu", D_80097734);

INCLUDE_DATA("asm/dh2/nonmatchings/ui/menu", D_80097748);

INCLUDE_DATA("asm/dh2/nonmatchings/ui/menu", D_80097770);

INCLUDE_DATA("asm/dh2/nonmatchings/ui/menu", D_800977B0);

INCLUDE_DATA("asm/dh2/nonmatchings/ui/menu", D_800977D0);

INCLUDE_DATA("asm/dh2/nonmatchings/ui/menu", D_800977E4);

INCLUDE_DATA("asm/dh2/nonmatchings/ui/menu", D_800977F8);

INCLUDE_DATA("asm/dh2/nonmatchings/ui/menu", D_8009780C);

INCLUDE_DATA("asm/dh2/nonmatchings/ui/menu", D_8009784C);

INCLUDE_DATA("asm/dh2/nonmatchings/ui/menu", D_800978E8);

INCLUDE_DATA("asm/dh2/nonmatchings/ui/menu", D_80097984);

INCLUDE_DATA("asm/dh2/nonmatchings/ui/menu", D_80097A20);

INCLUDE_DATA("asm/dh2/nonmatchings/ui/menu", D_80097ABC);

INCLUDE_DATA("asm/dh2/nonmatchings/ui/menu", D_80097BE4);

INCLUDE_DATA("asm/dh2/nonmatchings/ui/menu", D_80097C04);
