#include "common.h"
#include "psyq/libetc.h"
#include "psyq/libgpu.h"
#include "task.h"
#include "dh3/game_types.h"
#include "dh3/game.h"
#include "dh3/engine/sound.h"
#include "dh3/engine/system.h"
#include "dh3/gfx/transform.h"
#include "dh3/ui/menu.h"
#include "dh3/ui/results.h"
#include "dh3/ui/text.h"

extern char *func_80077DC8(char *);
extern s16 func_800758C0(s32 x, s32 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);

s16 D_800B5898 = 0;

s16 D_800B589A = 0;

INCLUDE_SDATA("asm/dh3/nonmatchings/ui/menu", D_800B589C);

extern s16 D_800B5DF4;

void func_80051410(void) {
    D_800B5DF4 = -1;
}

void func_80051424(void) {
    if ((D_800972FA & D_800B6284[0]) || (D_80097300 & D_800B6284[0])) {
        func_80069894();
        D_800B6614->unk1780++;
    }
    if (D_800972F8 & D_800B6284[0]) {
        func_80069894();
        D_800B6614->unk1780--;
    }
    D_800B6614->unk1780 &= 7;
}

extern s16 D_801F7524;
extern s16 D_801F7528;
extern s16 D_800B5DC4[];

void func_80051500(void) {
    if (D_800B5DC4[0] == 3) {
        if (D_801F7524 > 0x80) {
            if (D_800B5898 != 0) {
                D_800B6284[0] |= D_800972F4[6];
                *(volatile s32 *)D_800B64FC |= D_800972F4[6];
            }
            D_800B5898 = 0;
        } else {
            D_800B5898 = -1;
        }
        if (D_801F7528 > 0x80) {
            if (D_800B589A != 0) {
                D_800B6284[0] |= D_800972F4[6];
                *(volatile s32 *)D_800B64FC |= D_800972F4[6];
            }
            D_800B589A = 0;
        } else {
            D_800B589A = -1;
        }
    }
}

extern u8 D_80091A28[];
extern u8 D_80091A14[];

u8 *func_8005160C(void) {
    if (D_800B5DC4[0] == 3) {
        return D_80091A28;
    }
    return D_80091A14;
}

extern s16 D_800B61C4;

void func_80051638(void) {
    D_800B5D0C = 3;
    D_800B5F54 = 1;
    D_800B61C4 = 0;
    D_800B5CD0 = 0;
    D_800B5EDC = 0;
    D_800B5F4C = 3;
    D_800B5F8C = 0;
    D_800B61AC = 3;
    D_800B640C = 0;
    D_800B6504 = D_800936C4[0].unk0;
}

typedef struct {
    u8 pad0[0x17];
    u8 unk17;
    u8 unk18;
    u8 pad19;
    u8 unk1A;
    u8 pad1B;
    u16 unk1C;
    u16 unk1E;
    u8 pad20[0x2D0];
} Unk800516A0_Map;

typedef struct {
    Unk800516A0_Map maps[8];
} Unk800516A0;

void func_800516A0(void) {
    D_800B5D0C = 3;
    D_800B5F54 = 1;
    D_800B61C4 = 0;
    D_800B61AC = ((Unk800516A0 *)D_800B6614)->maps[D_800B6614->unk1780].unk1A;
    D_800B5EDC = 0;
    D_800B5CD0 = ((Unk800516A0 *)D_800B6614)->maps[D_800B6614->unk1780].unk1C;
    D_800B5CD0 += ((Unk800516A0 *)D_800B6614)->maps[D_800B6614->unk1780].unk1E << 16;
    D_800B5F4C = ((Unk800516A0 *)D_800B6614)->maps[D_800B6614->unk1780].unk17;
    D_800B5F8C = 0;
    D_800B640C = ((Unk800516A0 *)D_800B6614)->maps[D_800B6614->unk1780].unk18;
    D_800B6504 = D_800936C4[D_800B640C].unk0;
}

void func_800517DC(void) {
    D_800B5D0C = 9;
}

void func_800517F0(Unk800517F0 *p) {
    s16 i;

    p->unk40 = 0;
    i = 5;
    do {
        p->unk2C[i] = 0;
        p->unk20[i] = 0x1000;
    } while (i--);
    p->unk38 = 0;
    p->unk2C[0] = 2;
    p->unk3C = 0;
}

typedef struct {
    u8 pad0[0x1C];
    u8 *unk1C;
} Unk80051864;

extern u8 D_800931FC[];

void func_80051834(Unk80051864 *obj) {
    obj->unk1C = D_800931FC;
    func_800517F0(obj);
}

typedef struct {
    u8 pad0[0x3A];
    s16 unk3A;
} Unk8005185C;

void func_8005185C(Unk8005185C *obj) {
    obj->unk3A = 0;
}

extern u8 *D_800BA6EC[];
typedef struct {
    u8 pad0[0x20];
    struct {
        s32 value;
        u8 pad4[0x10];
    } items[5];
} MenuPage;

extern MenuPage D_8009330C;
extern MenuPage D_80093394;

void func_80051864(Unk80051864 *obj, s16 i) {
    u8 *p = D_800BA6EC[i];

    obj->unk1C = p;
    if (p == (u8 *)&D_8009330C && D_800B5DC4[0] == 3) {
        obj->unk1C = (u8 *)&D_80093394;
    }
    func_800517F0(obj);
}

void func_800518CC(Unk8005185C *obj) {
    obj->unk3A = 0;
}

void func_800518D4(Unk8005185C *obj, s32 unused) {
    D_800B5D0C = 2;
    obj->unk3A = 0;
}

void func_80051DA4(void);

void func_800518E8(s16 t, s32 y) {
    POLY_G4 *p = D_800B63AC;
    s16 c;

    if (t == 4) {
        func_80051DA4();
    }
    p->x0 = p->x2 = 0xC0;
    p->x1 = p->x3 = 0x11A;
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
    AddPrim(D_800B62CC + 2, p);
    p++;
    p->x0 = p->x2 = func_80071B7C(0xC0, 0x11A, D_800B61A4->unk8);
    p->x1 = p->x3 = func_80071B7C(0xC4, 0x11E, D_800B61A4->unk8);
    p->y0 = p->y1 = y - 9;
    p->y2 = p->y3 = y + 9;
    c = func_80071B7C(0x78, 0xFF, t);
    p->r0 = 0;
    p->g0 = c;
    p->b0 = 0;
    p->r1 = 0;
    p->g1 = c;
    p->b1 = 0;
    c >>= 1;
    p->r2 = c;
    p->g2 = c;
    p->b2 = c;
    p->r3 = c;
    p->g3 = c;
    p->b3 = c;
    SetPolyG4(p);
    AddPrim(D_800B62CC + 1, p);
    p++;
    p->x0 = p->x2 = func_80071B7C(0xC0, 0x11A, D_800B61A4->unk10);
    p->x1 = p->x3 = func_80071B7C(0xC4, 0x11E, D_800B61A4->unk10);
    p->y0 = p->y1 = y - 9;
    p->y2 = p->y3 = y + 9;
    c = func_80071B7C(0x78, 0xFF, t);
    p->r0 = 0;
    p->g0 = 0;
    p->b0 = c;
    p->r1 = 0;
    p->g1 = 0;
    p->b1 = c;
    c >>= 1;
    p->r2 = c;
    p->g2 = c;
    p->b2 = c;
    p->r3 = c;
    p->g3 = c;
    p->b3 = c;
    SetPolyG4(p);
    AddPrim(D_800B62CC + 1, p);
    p++;
    p->x0 = p->x2 = func_80071B7C(0xC0, 0x11A, D_800B61A4->unk1C);
    p->x1 = p->x3 = func_80071B7C(0xC2, 0x11C, D_800B61A4->unk1C);
    p->y0 = p->y1 = y - 7;
    p->y2 = p->y3 = y + 7;
    c = 255;
    p->r0 = c;
    p->g0 = c;
    p->b0 = c;
    p->r1 = c;
    p->g1 = c;
    p->b1 = c;
    p->r2 = c;
    p->g2 = c;
    p->b2 = c;
    p->r3 = c;
    p->g3 = c;
    p->b3 = c;
    SetPolyG4(p);
    AddPrim(D_800B62CC + 1, p++);
    D_800B63AC = p;
}

void func_80051C14(s16 t, s32 y) {
    s16 top = y - 8;
    s16 bottom = y + 8;
    POLY_G4 *p = D_800B63AC;
    s16 c;

    p->x0 = p->x2 = 0xC0;
    p->x1 = p->x3 = 0x11A;
    p->y0 = p->y1 = top;
    p->y2 = p->y3 = bottom;
    p->r0 = 0x64;
    p->g0 = 0;
    p->b0 = 0;
    p->r2 = 0x64;
    p->g2 = 0;
    p->b2 = 0;
    p->r3 = 0xA0;
    p->g3 = 0x3C;
    p->b3 = 0x1E;
    p->r1 = 0xA0;
    p->g1 = 0x3C;
    p->b1 = 0x1E;
    SetPolyG4(p);
    AddPrim(D_800B62CC + 2, p++);
    p->x0 = p->x2 = func_80071B7C(0xC0, 0x106, t);
    p->x1 = p->x3 = func_80071B7C(0xC4, 0x11A, t);
    p->y0 = p->y1 = y - 9;
    p->y2 = p->y3 = y + 9;
    c = func_80071B7C(0x78, 0xFF, t);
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
    AddPrim(D_800B62CC + 1, p++);
    D_800B63AC = p;
}

extern s16 D_801F7520;

void func_80051DA4(void) {
    s16 v;

    func_80051500();
    v = D_801F7520 * 16;
    if (D_80097300 & D_800B6284[0]) {
        D_800B61A4->unk1C = v;
        D_800B61A4->unk8 = v;
        D_800B61A4->unk10 = v;
    }
    if (v < 0) {
        v = 0;
    }
    if (v >= 0xFFF) {
        v = 0x1000;
    }
    if (v < D_800B61A4->unk8) {
        D_800B61A4->unk8 = v;
    }
    if (D_800B61A4->unk10 < v) {
        D_800B61A4->unk10 = v;
    }
}

typedef struct {
    s32 vol;
    u8 pad4[0x10];
} Unk80051E7C_Ch;

typedef struct {
    u8 pad0[0x20];
    Unk80051E7C_Ch ch[1];
} Unk80051E7C_Chs;

typedef struct {
    u8 pad0[0x1C];
    Unk80051E7C_Chs *chs;
    u8 pad20[0x18];
    s16 cur;
} Unk80051E7C;

void func_80051E7C(Unk80051E7C *s) {
    Unk80051E7C_Chs *chs = s->chs;

    if (D_800972FA & D_800B5FC4[0]) {
        chs->ch[s->cur].vol = func_8002881C((s16)chs->ch[s->cur].vol, 0x1000, 0x80);
        func_80053AA8();
    }
    if (D_800972F8 & D_800B5FC4[0]) {
        chs->ch[s->cur].vol = func_8002881C((s16)chs->ch[s->cur].vol, 0, 0x80);
        func_80053AA8();
    }
}

typedef struct {
    char *text;
    s32 kind;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} Unk80051F74_Item;

typedef struct {
    s16 x;
    s16 y;
    s16 scale;
    s16 step;
    char *title;
    s16 clut;
    s16 padE;
    Unk80051F74_Item item[1];
} Unk80051F74_Page;

typedef struct {
    u8 pad0[0x1C];
    Unk80051F74_Page *page;
    s16 fade[6];
    s16 state[6];
    s16 unk38;
    s16 pad3A;
    s16 ang;
} Unk80051F74;

extern u8 D_800B5704[];
extern u8 D_800B5708[];
extern u8 D_800B570C[];
extern u8 D_800B56F8[];
extern s16 D_80094174[];
extern s16 D_800B5A7E;
extern u8 *func_80077D64(u8 *s);

s16 func_80051F74(Unk80051F74 *m, s16 shadow) {
    Unk80051F74_Page *d = m->page;
    CVECTOR a;
    CVECTOR b;
    s16 i = 0;
    s16 x = d->x;
    s16 y = d->y;
    s16 h;
    s16 scale;
    s16 *sin;
    s16 *tab;
    s16 size;
    u8 *top;
    u8 *bottom;

    size = D_80094174[m->ang] * 7 >> 4;
    func_800758C0(D_800B636C >> 1, y, func_80077DC8(d->title), size, 0x600, D_800B5704, D_800B570C);
    tab = D_80094174;
    if (shadow) {
        D_800B5A7C = 2;
        func_80076220((D_800B636C >> 1) + 6, y + 3, func_80077DC8(d->title), size, 0x600, D_800B56F8, D_800B56F8);
    }
    y += 44;
    sin = tab;
    while (d->item[i].text != NULL) {
        switch (m->state[i]) {
        case 0:
            top = bottom = D_800B5708;
            break;
        case 2:
            m->state[i] = 1;
        case 1:
            top = D_800B5704;
            bottom = D_800B570C;
            break;
        }
        a.r = func_80071B7C(top[0], 255, m->fade[i]);
        a.g = func_80071B7C(top[1], 255, m->fade[i]);
        a.b = func_80071B7C(top[2], 255, m->fade[i]);
        b.r = func_80071B7C(bottom[0], 255, m->fade[i]);
        b.g = func_80071B7C(bottom[1], 255, m->fade[i]);
        b.b = func_80071B7C(bottom[2], 255, m->fade[i]);
        if (m->fade[i] > 0) {
            m->fade[i] -= 0x400;
        } else {
            m->fade[i] = 0;
        }
        if (d->item[i].kind == -2) {
            h = d->step;
            D_800B5A7E = -1;
            func_800758C0(x, y, func_80077DC8(d->item[i].text), 0x600, h, (u8 *)&a, (u8 *)&b);
            if (shadow) {
                D_800B5A7C = 2;
                D_800B5A7E = -1;
                func_80076220(x + 6, y + 3, func_80077DC8(d->item[i].text), 0x600, h, D_800B56F8, D_800B56F8);
            }
            func_800518E8(m->unk38, y);
        } else if (d->item[i].kind == -1) {
            scale = sin[m->ang] * d->scale >> 12;
            h = d->step;
            *func_80077D64(func_80077DC8(d->item[i].text)) = D_800B6614->unk1780 + 0x31;
            func_800758C0(x, y, func_80077DC8(d->item[i].text), scale, h, (u8 *)&a, (u8 *)&b);
            if (shadow) {
                D_800B5A7C = 2;
                func_80076220(x + 6, y + 3, func_80077DC8(d->item[i].text), scale, h, D_800B56F8, D_800B56F8);
            }
        } else if (d->item[i].kind == 0) {
            scale = sin[m->ang] * d->scale >> 12;
            h = d->step;
            D_800B5A7E = -1;
            func_800758C0(x, y, func_80077DC8(d->item[i].text), scale, h, (u8 *)&a, (u8 *)&b);
            if (shadow) {
                D_800B5A7C = 2;
                D_800B5A7E = -1;
                func_80076220(x + 6, y + 3, func_80077DC8(d->item[i].text), scale, h, D_800B56F8, D_800B56F8);
            }
            func_80051C14(d->item[i].unk10, y);
        } else {
            scale = sin[m->ang] * d->scale >> 12;
            h = d->step;
            D_800B5A7E = d->clut;
            func_800758C0(x, y, func_80077DC8(d->item[i].text), scale, h, (u8 *)&a, (u8 *)&b);
            if (shadow) {
                D_800B5A7C = 2;
                D_800B5A7E = d->clut;
                func_80076220(x + 6, y + 3, func_80077DC8(d->item[i].text), scale, h, D_800B56F8, D_800B56F8);
            }
        }
        i++;
        y += (d->step * 15 >> 9) + 1;
    }
    if (m->ang < 0x400) {
        m->ang += 0x100;
    } else {
        m->ang = 0x400;
    }
    return y;
}

void func_80052638(void) {
    s16 buf;
    s16 idx;
    u8 unused[8];

    D_800B5F34 = D_80091708;
    func_80068DCC();
    func_80073F2C();
    idx = D_800B6694;
    D_800B6694 = D_800B6694 + 1;
    buf = D_800B5F34[idx].unk0;
    if (D_800B5F34[D_800B6694].unk0 == -1) {
        D_800B6694 = 0;
    }
    if (buf != D_800B5F34[D_800B6694].unk0) {
        if (D_800B5F34[D_800B6694].unk0 == D_800B61FC) {
            VSync(0);
        }
        D_800B66B4 = buf;
    }
    PutDrawEnv(&D_801FA658[D_800B5F34[D_800B6694].unk2].draw);
    DrawOTag(D_800B62CC + 0x3FF);
    DrawSync(0);
    D_800B666C = (D_800B666C + 1) & 1;
    D_800B56AC++;
    ClearOTagR(D_800B62CC, 3);
}

void func_80052818(void) {
    u8 unused[24];
}

typedef struct {
    s32 text;
    s32 kind;
    void (*fn)(void *p, s32 arg);
    s32 arg;
    s32 value;
} Unk80052824_Item;

typedef struct {
    u8 pad0[0xE];
    s16 unkE;
    Unk80052824_Item items[1];
} Unk80052824_Page;

typedef struct {
    u8 pad0[0x1C];
    Unk80052824_Page *page;
    s16 unk20[6];
    s16 unk2C[6];
    s16 cur;
} Unk80052824;

extern u16 D_800972F6;
extern u16 D_800972FC;
extern u8 D_800919C4[];
extern u8 D_800919DC[];
extern u8 D_800919F4[];
extern u8 D_800B56F4[];
extern u8 D_800B56F8[];

void func_80052824(p, a, y, c)
Unk80052824 *p;
s16 a;
s16 y;
s32 c;
{
    Unk80052824_Page *page = p->page;
    Unk80052824_Item *item = &page->items[p->cur];
    s32 kind;

    if (D_800972F6 & D_800B6284[0]) {
        func_80069894();
        p->unk2C[p->cur] = 0;
        p->cur++;
        if (page->items[p->cur].text == 0) {
            p->cur = 0;
        }
        p->unk2C[p->cur] = 2;
        p->unk20[p->cur] = 0x1000;
    }
    if (D_800972F4[0] & D_800B6284[0]) {
        func_80069894();
        p->unk2C[p->cur] = 0;
        p->cur--;
        if (p->cur == -1) {
            while (page->items[p->cur + 1].text != 0) {
                p->cur++;
            }
        }
        p->unk2C[p->cur] = 2;
        p->unk20[p->cur] = 0x1000;
    }
    if ((D_800972FC & D_800B6284[0]) && page->unkE != 0) {
        func_80069894();
        func_80051864((Unk80051864 *)p, page->unkE);
    }
    if (a != 0) {
        if (item->kind == -2) {
            if (D_800B5F8C & 0x40) {
                func_800758C0(0xA0, y + 4, func_80077DC8(D_800919C4), 0x500, 0x300, D_800B56F4, D_800B56E4);
            } else {
                func_800758C0(0xA0, y + 4, func_80077DC8(D_800919DC), 0x500, 0x300, D_800B56F4, D_800B56E4);
            }
        } else if (item->kind <= 0) {
            func_800758C0(0xA0, y + 4, func_80077DC8(D_800919F4), 0x400, 0x300, D_800B56F4, D_800B56E4);
            func_80076220(0xA6, y + 7, func_80077DC8(D_800919F4), 0x400, 0x300, D_800B56F8, D_800B56F8);
        } else {
            func_800758C0(0xA0, y + 4, func_80077DC8(func_8005160C()), 0x600, 0x300, D_800B56F4, D_800B56E4);
            func_80076220(0xA6, y + 7, func_80077DC8(func_8005160C()), 0x600, 0x300, D_800B56F8, D_800B56F8);
        }
    }
    kind = item->kind;
    if (kind == 0) {
        func_80051E7C((Unk80051E7C *)p);
    } else if (kind == -1) {
        func_80051424();
    } else if (D_800B6284[0] & D_800972F4[kind]) {
        func_80069894();
        item->fn(p, item->arg);
    }
}

extern s32 D_800B5FC8;

s16 func_80051F74();

void func_80052C70(void) {
    void *p = D_800B604C->vals;

    func_80051500();
    func_80068DCC();
    if (D_800B5D0C == 9) {
        func_800728A4();
        return;
    }
    func_800758C0(0xA0, 0x4B, func_80077DC8(D_80091A3C), 0xA28, 0x800, D_800B56E4, D_800B56D8);
    func_800758C0(0xA0, 0x87, func_80077DC8(D_80091A5C), 0x800, 0x400, D_800B56D8, D_800B56E4);
    func_80052824(p, 0, 0, 0);
    func_80051F74(p, 0, 0);
    if (*(volatile u32 *)D_800B5FC4 != 0 || D_800B5FC8 != 0) {
        D_800B6614->unk178E = 0;
    }
}

typedef struct {
    u8 pad0[0x1C];
    u8 *table;
    u8 pad20[0x26];
    s16 unk46;
} Unk80052DB4;

extern u8 D_8009363C[];
extern u8 D_800935B4[];

void func_80052C70(void);

void func_80052DB4(void) {
    Unk80052DB4 *p = (Unk80052DB4 *)D_800B604C->vals;

    func_80053B84();
    func_80068C70();
    func_80051500();
    if (D_800B6614->maps[D_800B6614->unk1780][0x18]) {
        p->table = D_8009363C;
    } else {
        p->table = D_800935B4;
    }
    p->unk46 = 1;
    func_800517F0((Unk800517F0 *)p);
    D_800B604C->func = func_80052C70;
}

typedef struct {
    u8 c[4];
} Color4;

typedef struct {
    u32 ot[0x400];
    u32 ot2[7];
    u8 *prim;
    u8 data[0x13884];
} FrameBuf;

typedef struct {
    u8 *prims[2];
    u8 pad8[8];
    u8 *sprites[2];
    u8 pad18[4];
    void *page;
    s16 unk20[6];
    s16 unk2C[6];
    s16 selected;
    s16 open;
    s16 unk3C;
    s16 holdTimer;
    s16 unk40;
    s16 unk42;
    s16 unk44;
} Unk80052E70;

extern FrameBuf D_801988EC[2];
extern Color4 D_800B58A4;
extern Color4 D_800B58A8;
extern Color4 D_800B58AC;
extern s16 D_800B6484;
extern s16 D_800B616C;
extern s16 D_800B655C;
extern s16 D_800B5DF4;
extern u16 D_8009730C;
extern volatile s32 D_800B63B4[];
void func_80052E70(void) {
    Unk80052E70 *d = (Unk80052E70 *)D_800B604C->vals;
    Color4 c0 = D_800B58A4;
    Color4 c1 = D_800B58A8;
    Color4 c2 = D_800B58AC;
    void *page = d->page;
    s16 i;
    s16 y;
    u16 frame;

    if (D_800B5D0C != 3 || D_800B5FB4 != 0) {
        return;
    }
    if (d->unk42 != 0) {
        if (D_800B5DC4[0] != 0) {
            if (D_8009730C & *(volatile u32 *)D_800B5FC4) {
                if (D_8009730E & *(volatile u32 *)D_800B5FC4) {
                    d->holdTimer += 2;
                    if ((s16)(d->holdTimer - 1) > 60) {
                        func_800518D4(d, 0);
                    }
                    return;
                }
                d->holdTimer = 0;
                return;
            }
            if (!(D_8009730E & D_800B6284[0])) {
                d->holdTimer = 0;
                return;
            }
        }
        d->page = D_800931FC;
        func_800517F0((Unk800517F0 *)d);
        if (D_800B66DC == 5) {
            d->unk44 = 8;
            d->unk42 = 0;
            return;
        }
    }
    if (d->unk44 != 0 && D_800B5F34 != D_80091708) {
        d->unk42 = 0;
        return;
    }
    frame = D_800B666C;
    d->unk44 = 0;
    DrawSync(0);
    ClearOTagR(D_800B62CC, 10);
    D_800B666C ^= 1;
    for (i = 0; i < 0x401; i++) {
        D_801988EC[D_800B666C].ot[i] = D_800B62CC[i];
    }
    D_800B6484 = -1;
    d->prims[0] = D_801988EC[D_800B666C].prim;
    d->sprites[0] = D_801988EC[D_800B666C].data;
    d->prims[1] = D_801988EC[D_800B666C].prim + 0x7000;
    d->sprites[1] = D_801988EC[D_800B666C].data + 0x9C40;
    D_800B666C ^= 1;
    d->open = -1;
    d->unk42 = -1;
    func_80066C30();
    func_80053B54();
    D_800B616C = 0;
    while (d->open != 0 || D_800B666C == (s16)frame) {
        if (D_800B571A != 0 && (D_800972FC & D_800B6284[1])) {
            D_800B6614->unk1782 = (D_800B6614->unk1782 + 1) % 6;
        }
        func_80052638();
        func_80051500();
        func_8005D33C();
        if ((D_800972FC & D_800B6284[0]) && page == D_800931FC) {
            func_80069894();
            D_800B5DF4 = 0;
            func_800231A8();
            d->unk44 = 1;
            d->unk42 = 0;
            d->open = 0;
            D_800B56A2 = 0;
        }
        D_800B5D6C = (u8 *)(D_800B5E0C = (PackedFT4 *)d->sprites[D_800B666C]);
        D_800B6334 = D_800B63AC = d->prims[D_800B666C];
        D_8009330C.items[0].value = D_800B6614->unk1784;
        D_8009330C.items[1].value = D_800B6614->unk1786;
        D_8009330C.items[3].value = D_800B6614->unk1788;
        D_80093394.items[0].value = D_800B6614->unk1784;
        D_80093394.items[1].value = D_800B6614->unk1786;
        D_80093394.items[3].value = D_800B6614->unk1788;
        y = func_80051F74(d, -1, -1);
        func_80052824(d, -1, y, -1);
        if (d->page == &D_80093394) {
            D_800B6614->unk1784 = D_80093394.items[0].value;
            D_800B6614->unk1786 = D_80093394.items[1].value;
            D_800B6614->unk1788 = D_80093394.items[3].value;
            if (D_800B5DC4[0] != 3) {
                d->page = &D_8009330C;
                func_800517F0((Unk800517F0 *)d);
            }
        }
        if (d->page == &D_8009330C) {
            D_800B6614->unk1784 = D_8009330C.items[0].value;
            D_800B6614->unk1786 = D_8009330C.items[1].value;
            D_800B6614->unk1788 = D_8009330C.items[3].value;
            if (D_800B5DC4[0] == 3) {
                d->page = &D_80093394;
                func_800517F0((Unk800517F0 *)d);
            }
        }
        if (d->page == &D_8009330C || d->page == &D_80093394) {
            if (d->selected == 1) {
                if ((D_80097300 & D_800B6284[0]) || (D_800972F8 & D_800B63B4[0]) || (D_800972FA & D_800B63B4[0])) {
                    func_800698F0();
                }
            } else if (d->selected == 0) {
                func_80053AB0();
                goto done;
            }
        }
        func_80053B54();
    done:
        if (D_800B5D0C == 9) {
            d->open = 0;
        }
        if (D_8009730E & D_800B6284[0]) {
            d->open = 0;
        }
        if ((s16)func_8006E6F8() != 0) {
            d->open = 0;
        }
    }
    func_80052638();
    D_800B6484 = 0;
    D_800B5D6C = (u8 *)(D_800B5E0C = (PackedFT4 *)D_801988EC[D_800B666C].data);
    D_800B6334 = D_800B63AC = D_801988EC[D_800B666C].prim;
    if (D_800B5D0C != 2) {
        func_80066C7C();
        func_80053AB0();
    } else {
        func_8005D108();
        D_800B655C = -1;
    }
}

INCLUDE_SDATA("asm/dh3/nonmatchings/ui/menu", D_800B58A4);

INCLUDE_SDATA("asm/dh3/nonmatchings/ui/menu", D_800B58A8);

INCLUDE_SDATA("asm/dh3/nonmatchings/ui/menu", D_800B58AC);

typedef struct {
    u8 pad0[0x18];
    s16 unk18;
    u8 pad1A[0x24];
    s16 unk3E;
    u8 pad40[2];
    s16 unk42;
    s16 unk44;
} Unk80053644;

extern s16 D_800B6434;
extern s16 D_800B66D4;
extern u8 D_80093284[];
extern u8 D_8009341C[];
extern u8 D_800934A4[];
extern u8 D_8009352C[];
extern u8 *D_800BA6F0;
extern u8 *D_800BA6F4;
extern u8 *D_800BA6F8;
extern u8 *D_800BA6FC;
extern u8 *D_800BA700;
extern u8 *D_800BA704;
extern u8 *D_800BA708;

void func_80052E70(void);

void func_80053644(void) {
    Unk80053644 *d;

    d = (Unk80053644 *)D_800B604C->vals;
    D_800B604C->r = 0xFF;
    D_800B604C->g = 0;
    D_800B604C->b = 0;
    d->unk18 = -1;
    d->unk3E = 0;
    d->unk42 = -1;
    d->unk44 = 0;
    D_800B6434 = 0;
    D_800B66D4 = 0;
    D_800BA6F0 = D_800931FC;
    D_800BA6F4 = D_800931FC;
    D_800BA6F8 = D_80093284;
    D_800BA6FC = (u8 *)&D_8009330C;
    D_800BA700 = D_8009341C;
    D_800BA704 = D_800934A4;
    D_800BA708 = D_8009352C;
    D_800B604C->func = func_80052E70;
}

typedef struct {
    char text[16];
} Unk80053718_Name;

extern s32 D_800B6288;

void func_80053718(void) {
    Unk80053718_Name names[13] = {
        { "HARLEM" },
        { "WALL STREET" },
        { "CHINA TOWN" },
        { "PARK" },
        { "QUAY" },
        { "SUBWAY" },
        { "HARLEM" },
        { "WALL STREET" },
        { "CHINA TOWN" },
        { "PARK" },
        { "QUAY" },
        { "SUBWAY" },
        { "AQUADUCT" },
    };

    func_800758C0(0xA0, 0x50, "X TO LOAD LEVEL", 2000, 1000, D_800B56E8, D_800B56D8);
    func_8007633C(0xA0, 0x6E, D_800B640C + 1, 2000, 1000, D_800B56E8, D_800B56D8);
    func_800758C0(0xA0, 0x8C, names[(s16)D_800936C4[D_800B640C].unk0].text, 3000, 1000, D_800B56E8, D_800B56D8);
    if (D_800972FA & *(volatile s32 *)&D_800B6288) {
        D_800B640C = (D_800B640C + 1) % 16;
    }
    if (D_800972F8 & *(volatile s32 *)&D_800B6288) {
        D_800B640C = (D_800B640C + 15) % 16;
    }
    if (D_80097300 & *(volatile s32 *)&D_800B6288) {
        D_800B66DC = -1;
        D_800B6504 = D_800936C4[D_800B640C].unk0;
        func_800728A4();
        D_800B6554 = 3;
    }
    if (D_8009730C & *(volatile s32 *)&D_800B6288) {
        func_800728A4();
    }
    func_800758C0(0xA0, 0x28, "A TO TOGGLE CLOCK", 1400, 1000, D_800B56D4, D_800B56D4);
    if (D_800972FC & *(volatile s32 *)&D_800B6288) {
        D_800B61A4->unk4 = D_800B61A4->unk4 == 0;
        func_800728A4();
    }
}

void func_80053718(void);

void func_80053A3C(void) {
    func_80072374(func_80053718, 2);
}

extern s16 D_800B65DC;
extern s16 D_800B65FC;
extern s16 D_800B628C;
extern s16 D_800B6254;
extern s16 D_800B6256;

void func_80053A64(void) {
    D_800B65DC = 0x30;
    D_800B65FC = 0x32;
    D_800B628C = 0x190;
    D_800B6254 = 0x580;
    D_800B6256 = 0x400;
}

void func_80053AA8(void) {
}
