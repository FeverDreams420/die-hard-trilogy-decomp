#include "common.h"
#include "psyq/libetc.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "dh1/menu.h"
#include "dh1/prim.h"
#include "dh1/psyq.h"
#include "dh1/actor/enemy.h"
#include "dh1/effect/effect.h"
#include "dh1/engine/memcard.h"
#include "dh1/engine/sound.h"
#include "dh1/gfx/draw.h"
#include "dh1/gfx/model.h"
#include "dh1/level/level_flow.h"
#include "dh1/main.h"
#include "dh1/object/scenery.h"
#include "dh1/ui/cheat.h"
#include "dh1/ui/high_score.h"
#include "dh1/ui/menu.h"
#include "dh1/ui/text.h"
#include "dh1/ui/title.h"

extern VECTOR D_8007B060;
extern char D_8007B070[];
extern char D_8007B090[];
extern u8 D_80084B64[];
extern u8 D_80084C74[];
extern u8 D_80084D84[];
extern s32 D_80084DD0[];
extern u8 D_80084E94[];
extern u8 D_80084FA4[];
extern u8 D_800850B4[];
extern char D_800A2B2C[];
extern char D_800A2B30[];
extern s32 D_800A8034[];
extern u8 *D_800A8038;
extern u8 *D_800A8040;
extern u8 *D_800A8044;
extern u8 *D_800A8048;
extern u8 *D_800A804C;
extern u8 *D_800A8050;

INCLUDE_DATA("asm/dh1/nonmatchings/ui/menu", D_80084B64);

INCLUDE_DATA("asm/dh1/nonmatchings/ui/menu", D_80084C74);

INCLUDE_DATA("asm/dh1/nonmatchings/ui/menu", D_80084D84);

INCLUDE_DATA("asm/dh1/nonmatchings/ui/menu", D_80084DD0);

INCLUDE_DATA("asm/dh1/nonmatchings/ui/menu", D_80084E94);

INCLUDE_DATA("asm/dh1/nonmatchings/ui/menu", D_80084FA4);

INCLUDE_DATA("asm/dh1/nonmatchings/ui/menu", D_800850B4);

struct ModelHdr;
extern s16 func_80054C70(struct ModelHdr *m, s32 center);
extern s16 drawText(s32 x, s32 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);
extern int lerp12(s32 a, s32 b, s32 t);

INCLUDE_SDATA("asm/dh1/nonmatchings/ui/menu", D_800A2B24);

INCLUDE_SDATA("asm/dh1/nonmatchings/ui/menu", D_800A2B2C);

INCLUDE_SDATA("asm/dh1/nonmatchings/ui/menu", D_800A2B30);

INCLUDE_RODATA("asm/dh1/nonmatchings/ui/menu", D_8007B060);

INCLUDE_RODATA("asm/dh1/nonmatchings/ui/menu", D_8007B070);

INCLUDE_RODATA("asm/dh1/nonmatchings/ui/menu", D_8007B090);

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
    s32 xy1;
    s32 xy2;
} Unk80054990_F3;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
    s32 xy1;
    s32 xy2;
    s32 xy3;
} Unk80054990_F4;

typedef struct {
    SVECTOR *v[4];
    u16 unk10;
    s16 tri;
} Unk80054990_Face;

typedef struct {
    u8 pad[0xC];
    u16 count;
    u8 padE[6];
    Unk80054990_Face face[1];
} Unk80054990_Model;

s32 func_80054990(void *data, Unk800692B4_Arg *arg) {
    Unk80054990_Model *m = (Unk80054990_Model *)data;
    SVECTOR unused;
    SVECTOR rot = D_800A2B24;
    VECTOR scale = D_8007B060;
    Unk80054990_Face *f;
    u32 *ot;
    s16 n;

    if (m == NULL) {
        return 0;
    }
    D_801C1EC4.vx = arg->x - 0xA0;
    D_801C1EC4.vy = arg->y - 0xB4;
    D_801C1EC4.vz = arg->val;
    PushMatrix();
    func_80070C9C(&D_801FB868, &D_801C1EC4);
    SetTransMatrix(&D_801FB868);
    func_8002384C(&rot, &D_801FB868);
    ScaleMatrix(&D_801FB868, &scale);
    SetRotMatrix(&D_801FB868);
    f = m->face;
    n = m->count;
    while (n--) {
        if (f->tri != 0) {
            Unk80054990_F3 *p = gNextPrim;

            D_800A326C = RotTransPers3(f->v[2], f->v[1], f->v[0], &p->xy0, &p->xy1, &p->xy2, &D_800A2EFC, &D_800A3394);
            if (!(D_800A3394 & ~0x1FFF)) {
                SetPolyF3(p);
                p->b0 = p->g0 = p->r0 = 0;
                ot = gCurOt;
                if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                    AddPrim(ot, p++);
                }
                gNextPrim = p;
            }
        } else {
            Unk80054990_F4 *p = gNextPrim;

            D_800A326C = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &p->xy0, &p->xy1, &p->xy3, &p->xy2, &D_800A2EFC, &D_800A3394);
            if (!(D_800A3394 & ~0x1FFF)) {
                SetPolyF4(p);
                p->b0 = p->g0 = p->r0 = 0;
                ot = gCurOt;
                if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                    AddPrim(ot, p++);
                }
                gNextPrim = p;
            }
        }
        f++;
    }
    PopMatrix();
    return -1;
}

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 shade;
} ModelVert;

typedef struct {
    ModelVert *v[4];
    s16 unk10;
    s16 unk12;
} ModelFace;

typedef struct ModelHdr {
    u8 pad0[0xC];
    s32 nfaces;
    s32 nverts;
    ModelFace faces[1];
} ModelHdr;

s16 func_80054C70(ModelHdr *m, s32 center) {
    s16 minx = 0x4000;
    s16 minz = 0x4000;
    s16 maxx = -0x4000;
    s16 maxz = -0x4000;
    s16 maxy = -0x4000;
    s16 miny = 0x4000;
    s32 n = m->nfaces;
    ModelFace *f = m->faces;
    ModelVert *verts = (ModelVert *)&m->faces[n];
    ModelVert *v;
    s16 width;
    s32 s;
    s32 idx;
    s32 k;

    while (n--) {
        idx = (s32)f->v[0];
        f->v[0] = &verts[idx];
        idx = (s32)f->v[1];
        f->v[1] = &verts[idx];
        idx = (s32)f->v[2];
        f->v[2] = &verts[idx];
        idx = (s32)f->v[3];
        if (idx != -1) {
            f->v[3] = &verts[idx];
            f->unk12 = 0;
        } else {
            f->v[3] = (ModelVert *)idx;
            f->unk12 = 1;
        }
        f->unk10 = 0;
        f++;
    }
    center = (s16)center;
    if (!center) {
        return 0;
    }
    k = m->nverts;
    while (k--) {
        if (verts[k].x < minx) minx = verts[k].x;
        if (verts[k].x > maxx) maxx = verts[k].x;
        if (verts[k].z < minz) minz = verts[k].z;
        if (verts[k].z > maxz) maxz = verts[k].z;
        if (verts[k].y < miny) miny = verts[k].y;
        if (verts[k].y > maxy) maxy = verts[k].y;
    }
    k = m->nverts;
    width = maxx - minx;
    minx = (minx + maxx) >> 1;
    minz = (minz + maxz) >> 1;
    while (k--) {
        verts[k].x -= minx;
        verts[k].z -= minz;
    }
    k = m->nverts;
    maxx = (miny + maxy) >> 1;
    while (k--) {
        v = &verts[k];
        s = ((v->y - miny) * 8) / (maxy - miny);
        if (s < 0) s = 0;
        if (s > 7) s = 7;
        v->shade = s;
        v->y -= maxx;
    }
    return width;
}

void func_80054F48(void) {
    if ((gPadPressed[0] & 0x2000) || (gPadPressed[0] & 0x40)) {
        D_800A350C->unk1780++;
    }
    if (gPadPressed[0] & 0x8000) {
        D_800A350C->unk1780--;
    }
    D_800A350C->unk1780 &= 7;
}

void func_80054FEC(Unk80054FEC *obj) {
    s16 i;

    obj->unk3A = 0;
    for (i = 0; i < 5; i++) {
        obj->unk26[i] = 0;
        obj->unk1C[i] = 0x1000;
    }
    obj->unk32 = 0;
    obj->unk26[0] = 2;
    obj->unk36 = 0;
}

typedef struct {
    u8 pad0[0x18];
    s32 unk18;
} Unk8005503C;

void func_8005503C(Unk8005503C *obj) {
    D_801C1ED6 = 0;
    obj->unk18 = (s32)D_80084B64;
    func_80054FEC(obj);
}

typedef struct {
    u8 pad0[0x34];
    s16 unk34;
    u8 pad36[8];
    s16 unk3E;
} Unk8005506C;

void func_8005506C(Unk8005506C *obj) {
    obj->unk34 = 0;
}

void func_80055074(Unk80055074 *obj, s16 i) {
    obj->unk18 = D_800A8034[i];
    func_80054FEC(obj);
}

void func_800550A8(Unk8005506C *obj) {
    obj->unk3E = -1;
}

void func_800550B4(Unk8005506C *obj, s32 unused) {
    obj->unk3E = -1;
    D_800A356C = 2;
}

void func_800550D0(void) {
}

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 r1, g1, b1, pad1;
    s16 x1, y1;
    u8 r2, g2, b2, pad2;
    s16 x2, y2;
    u8 r3, g3, b3, pad3;
    s16 x3, y3;
} Unk800550D8_Prim;

void func_800550D8(s16 t, s32 y) {
    s16 top = y - 8;
    s16 bottom = y + 8;
    Unk800550D8_Prim *p = gNextPrim;
    s32 y2 = y;
    u32 *ot;
    s16 c;

    p->x0 = p->x2 = 0xD2;
    p->x1 = p->x3 = 0x12A;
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
    ot = gCurOt + 2;
    if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
        AddPrim(ot, p++);
    }
    p->x0 = p->x2 = lerp12(0xD2, 0x116, t);
    p->x1 = p->x3 = lerp12(0xD6, 0x12A, t);
    p->y0 = p->y1 = y2 - 9;
    p->y2 = p->y3 = y2 + 9;
    c = lerp12(0x78, 0xFF, t);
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
    ot = gCurOt + 1;
    if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
        AddPrim(ot, p++);
    }
    gNextPrim = p;
}

typedef struct {
    u8 pad0[0x48];
    struct {
        u16 unk48;
        u8 pad4A[2];
        s32 unk4C;
        u8 pad50[0x28];
    } e[1];
} Unk80055298_Table;

typedef struct {
    u8 pad0[0x18];
    Unk80055298_Table *unk18;
    u8 pad1C[0x16];
    s16 unk32;
    u8 pad34[0x12];
    s16 unk46;
} Unk80055298;

void func_80055298(Unk80055298 *obj) {
    Unk80055298_Table *t = obj->unk18;
    u16 state = t->e[obj->unk32].unk48;
    s32 params[6];

    if (D_800A32AC[0] & 0x2000) {
        t->e[obj->unk32].unk4C = stepTowards((s16)t->e[obj->unk32].unk4C, 0x1000, 0x80);
    }
    if (D_800A32AC[0] & 0x8000) {
        t->e[obj->unk32].unk4C = stepTowards((s16)t->e[obj->unk32].unk4C, 0, 0x80);
    }
    switch ((s16)state) {
    case 0:
        setCdVolume(D_800A350C->unk1784 * 4, 0);
        obj->unk46 = -1;
        break;
    case 1:
        if ((gPadPressed[0] & 0x40) || (gPadReleased[0] & 0x8000) || (gPadReleased[0] & 0x2000)) {
            params[0] = 6;
            params[1] = 0x3FFF;
            params[2] = 0;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            func_8004FB78(params);
        }
        break;
    }
}

typedef struct {
    char text[0x20];
    s16 type;
    u8 pad22[6];
    s32 unk28;
    s32 unk2C;
} Unk8005543C_Item;

typedef struct {
    s16 x;
    s16 y;
    s16 unk4;
    s16 unk6;
    char title[0x14];
    s16 unk1C;
    u8 pad1E[2];
    Unk8005543C_Item items[5];
} Unk8005543C_Def;

typedef struct {
    u8 pad0[0x18];
    Unk8005543C_Def *def;
    s16 flash[5];
    s16 sel[5];
    u8 pad30[4];
    s16 unk34;
    s16 unk36;
    u8 pad38[6];
    s16 unk3E;
} Unk8005543C;

s16 func_8005543C(Unk8005543C *menu, s32 shadow) {
    s16 sh = shadow;
    Unk8005543C_Def *def = menu->def;
    u8 c0[4];
    u8 c1[4];
    u8 unused[4];
    s32 params[6];
    s16 *scale;
    u8 *a;
    u8 *b;
    s16 x;
    s16 y;
    s16 sc;
    s32 h;
    s16 *cur;
    s16 on;
    s16 i;

    x = def->x;
    y = def->y;
    sc = (D_800854C0[menu->unk36] * 7) >> 4;
    drawText(D_800A3334 >> 1, y, def->title, sc, 0x600, D_800A2A5C, D_800A2A64);
    y += 0x2C;
    scale = D_800854C0;
    for (i = 0; i < 5; i++) {
        if (&def->items[i] == NULL || def->items[i].text[0] == 0) {
            break;
        }
        switch (menu->sel[i]) {
        case 2:
            menu->sel[i] = 1;
        case 1:
            a = D_800A2A5C;
            b = D_800A2A64;
            break;
        case 0:
        default:
            b = D_800A2A60;
            a = D_800A2A60;
            break;
        }
        c0[0] = lerp12(a[0], 0xFF, menu->flash[i]);
        c0[1] = lerp12(a[1], 0xFF, menu->flash[i]);
        c0[2] = lerp12(a[2], 0xFF, menu->flash[i]);
        c1[0] = lerp12(b[0], 0xFF, menu->flash[i]);
        c1[1] = lerp12(b[1], 0xFF, menu->flash[i]);
        c1[2] = lerp12(b[2], 0xFF, menu->flash[i]);
        if (menu->flash[i] > 0) {
            menu->flash[i] -= 0x400;
        } else {
            menu->flash[i] = 0;
        }
        sc = (scale[menu->unk36] * def->unk4) >> 12;
        switch ((u16)def->items[i].type) {
        case 0xFFFD:
            D_800A3354 = def->unk1C;
            h = def->unk6;
            drawText(x, y, def->items[i].text, sc, h, c0, c1);
            func_800544A8(x + 4, y + 2, def->items[i].text, sc, h, D_800A2A58, D_800A2A58);
            drawNumber(x + 0x78, y, D_800A350C->unk1780 + 1, sc, h, c0, c1);
            func_80054940(x + 0x7C, y + 2, (char *)(D_800A350C->unk1780 + 1), sc, h, D_800A2A58, D_800A2A58);
            break;
        case 0xFFFE:
            drawText(0xA0, y, def->items[i].text, sc, def->unk6, c0, c1);
            cur = &D_801C1ED4[10];
            drawNumber(0xFE, y, *cur, sc, def->unk6, D_800A2A4C, D_800A2A54);
            if (menu->sel[i] == 1) {
                if (*gPadPressed & 0x2000) {
                    D_801C1ED4[def->items[i].unk28]++;
                }
                if (*gPadPressed & 0x8000) {
                    D_801C1ED4[def->items[i].unk28]--;
                }
                if (*gPadPressed & 0x40) {
                    params[0] = D_801C1ED4[def->items[i].unk28];
                    params[1] = 0x3FFF;
                    params[2] = 0;
                    params[3] = D_801C1EEC;
                    params[4] = 0;
                    params[5] = 0;
                    func_8004FB78(params);
                }
            }
            break;
        case 0xFFFF:
            D_800A3354 = def->unk1C;
            drawText(x, y, def->items[i].text, sc, def->unk6, c0, c1);
            D_800A3354 = def->unk1C;
            func_800544A8(x + 4, y + 2, def->items[i].text, sc, def->unk6, D_800A2A58, D_800A2A58);
            if (D_801C1ED4[def->items[i].unk28] != 0) {
                drawText(0xFE, y, D_800A2B2C, sc, def->unk6, D_800A2A30, D_800A2A48);
                func_800544A8(0x102, y + 2, D_800A2B2C, sc, def->unk6, D_800A2A58, D_800A2A58);
            } else {
                drawText(0xFE, y, D_800A2B30, sc, def->unk6, D_800A2A30, D_800A2A3C);
                func_800544A8(0x102, y + 2, D_800A2B30, sc, def->unk6, D_800A2A58, D_800A2A58);
            }
            if (menu->sel[i] == 1) {
                on = 0;
                if (*gPadPressed & 0x2000) {
                    D_801C1ED4[def->items[i].unk28] = -1;
                    on = -1;
                }
                if (*gPadPressed & 0x8000) {
                    D_801C1ED4[def->items[i].unk28] = 0;
                    on = -1;
                }
                if (on != 0) {
                    params[0] = 0x1F;
                    params[1] = 0x1000;
                    params[2] = 0;
                    params[3] = 0x400;
                    params[4] = 0;
                    params[5] = 0;
                    func_8004FB78(params);
                }
            }
            break;
        case 0:
            D_800A3354 = -1;
            drawText(x, y, def->items[i].text, sc, def->unk6, c0, c1);
            if (sh != 0) {
                D_800A3354 = -1;
                func_800544A8(x + 4, y + 2, def->items[i].text, sc, def->unk6, D_800A2A58, D_800A2A58);
            }
            func_800550D8(def->items[i].unk2C, y);
            break;
        default:
            D_800A3354 = def->unk1C;
            drawText(x, y, def->items[i].text, sc, def->unk6, c0, c1);
            if (sh != 0) {
                D_800A3354 = def->unk1C;
                func_800544A8(x + 4, y + 2, def->items[i].text, sc, def->unk6, D_800A2A58, D_800A2A58);
            }
            break;
        }
        y++;
        y += (def->unk6 * 15) >> 9;
    }
    if (menu->unk3E != 0) {
        if (menu->unk36 > 0) {
            menu->unk36 -= 0x100;
        } else {
            menu->unk36 = 0;
            menu->unk34 = 0;
        }
    } else if (menu->unk36 >= 0x400) {
        menu->unk36 = 0x400;
    } else {
        menu->unk36 += 0x100;
    }
    return y;
}

void func_80055D9C(void) {
    func_800207DC();
    func_8002076C();
    D_800A32AC[0] = gPadHeld[0];
    DrawOTag(gCurOt + 0x9FF);
    DrawSync(0);
    VSync(0);
    while (D_800A31F4 < 3) {
        if (func_8006B350(0xF2000001) > 0x400) {
            break;
        }
    }
    func_8006B370(0xF2000001);
    D_800A31F4 = 0;
    PutDispEnv(&gFrameBuffers[gFrameIndex].disp);
    ClearOTagR(gCurOt, 3);
    gFrameIndex ^= 1;
    PutDrawEnv(&gFrameBuffers[gFrameIndex].draw);
}

void func_80055EE0(void) {
    u8 unused[24];
}

void func_80055EEC(MenuObj *obj, s16 show, s16 y, s16 canBack) {
    Menu *m = obj->menu;
    MenuItem *item = &m->items[obj->cursor];
    s32 params[6];

    if (item->key == 0) {
        func_80055298((Unk80055298 *)obj);
    }
    if (gPadPressed[0] & 0x4000) {
        obj->state[obj->cursor] = 0;
        obj->cursor++;
        if (m->items[obj->cursor].name[0] == 0 || obj->cursor >= 5) {
            obj->cursor = 0;
        }
        obj->state[obj->cursor] = 2;
        obj->scale[obj->cursor] = 0x1000;
        params[0] = 0x1F;
        params[1] = 0x1000;
        params[2] = 0;
        params[3] = 0x400;
        params[4] = 0;
        params[5] = 0;
        func_8004FB78(params);
    }
    if (gPadPressed[0] & 0x1000) {
        obj->state[obj->cursor] = 0;
        obj->cursor--;
        if (obj->cursor == -1) {
            obj->cursor = 4;
            if (m->items[4].name[0] == 0) {
                do {
                    obj->cursor--;
                } while (m->items[obj->cursor].name[0] == 0);
            }
        }
        obj->state[obj->cursor] = 2;
        obj->scale[obj->cursor] = 0x1000;
        params[0] = 0x1F;
        params[1] = 0x1000;
        params[2] = 0;
        params[3] = 0x400;
        params[4] = 0;
        params[5] = 0;
        func_8004FB78(params);
    }
    if ((s16)gPadPressed[0] & item->key) {
        if (item->key != 0xFFFF) {
            params[0] = 0x1F;
            params[1] = 0x1000;
            params[2] = 0;
            params[3] = 0x800;
            params[4] = 0;
            params[5] = 0;
            func_8004FB78(params);
        }
        item->func(obj, item->arg);
    }
    if (gPadPressed[0] & 0x10) {
        if (m != (Menu *)D_80084B64 && canBack && m->back) {
            func_80055074((Unk80055074 *)obj, m->back);
        }
    }
    if (show) {
        if (item->key == 0 || item->key > 0xFFF0) {
            drawText(160, y, D_8007B070, 0x400, 0x200, D_800A2A54, D_800A2A40);
            func_800544A8(164, y + 2, D_8007B070, 0x400, 0x200, D_800A2A58, D_800A2A58);
        } else {
            drawText(160, y, D_8007B090, 0x400, 0x200, D_800A2A54, D_800A2A40);
            func_800544A8(164, y + 2, D_8007B090, 0x400, 0x200, D_800A2A58, D_800A2A58);
        }
    }
}

typedef struct {
    void *prims[2];
    void *ends[2];
    void *bufs[2];
    u8 *text;
    u8 pad1C[0x18];
    s16 unk34;
    u8 pad36[2];
    s16 unk38;
    u8 pad3A[4];
    s16 unk3E;
    u8 pad40[6];
    s16 unk46;
} Unk800562CC;

void func_800562CC(void) {
    Unk800562CC *d = (Unk800562CC *)gCurTask->vals;
    u8 c0[4] = {0xFF, 0xC0, 0x80, 0x00};
    u8 c1[4] = {0x80, 0x00, 0x00, 0x00};
    u8 c2[4] = {0x40, 0x20, 0x20, 0x00};
    s16 cur;
    s16 i;
    s16 k;
    s16 y;
    u16 frame;

    if (D_800A347C != 0 || D_800A2F0C != 11 || D_800A329C != 0) {
        return;
    }
    if (D_800A2F9C[0] != 0) {
        if (D_800A32AC[0] & 0x100) {
            if (D_800A32AC[0] & 0x800) {
                d->unk38 += 2;
                if ((s16)(d->unk38 - 1) > 60) {
                    func_800550B4((Unk8005506C *)d, 0);
                }
                return;
            }
            d->unk38 = 0;
            return;
        }
        if (!(gPadPressed[0] & 0x800)) {
            d->unk38 = 0;
            return;
        }
    }
    muteAllVoices();
    setCdVolume(0, 0);
    frame = gFrameIndex;
    d->unk46 = 0;
    d->text = D_80084B64;
    DrawSync(0);
    VSync(0);
    ClearOTagR(gCurOt, 10);
    gFrameIndex ^= 1;
    for (i = 0; i < 0xA00; i++) {
        gFrameBuffers[gFrameIndex].ot[i] = gCurOt[i];
    }
    cur = gFrameIndex;
    d->prims[0] = gFrameBuffers[cur].prims;
    d->ends[0] = gFrameBuffers[cur].unk2874;
    d->bufs[0] = gFrameBuffers[cur].buf;
    d->prims[1] = (u8 *)gFrameBuffers[cur].prims + 0x55F0;
    gFrameIndex = cur ^ 1;
    d->ends[1] = (u8 *)gFrameBuffers[cur].unk2874 + 0x2710;
    d->bufs[1] = gFrameBuffers[cur].buf + 0x59D8;
    d->unk3E = 0;
    d->unk34 = -1;
    func_80054FEC((Unk80054FEC *)d);
    func_80067E20();
    D_800A323C = 0;
    while (d->unk34 != 0 || gFrameIndex == (s16)frame) {
        func_80055D9C();
        func_800201A0();
        D_800A30A4 = d->bufs[gFrameIndex];
        D_800A31C4 = d->ends[gFrameIndex];
        gNextPrim = d->prims[gFrameIndex];
        D_80084DD0[0] = D_800A350C->unk1784;
        D_80084DD0[12] = D_800A350C->unk1786;
        D_80084DD0[36] = D_800A350C->unk1788;
        y = func_8005543C((Unk8005543C *)d, -1);
        if (d->unk3E == 0) {
            func_80055EEC((MenuObj *)d, -1, y, -1);
        }
        D_800A350C->unk1784 = D_80084DD0[0];
        D_800A350C->unk1786 = D_80084DD0[12];
        D_800A350C->unk1788 = D_80084DD0[36];
        if (d->unk46 == 0) {
            setCdVolume(0, 0);
        }
        d->unk46 = 0;
        if (D_800A2F0C == 9) {
            d->unk34 = 0;
        }
        if (gPadPressed[0] & 0x800) {
            d->unk3E = -1;
        }
        if ((s16)func_80067EA0() != 0) {
            d->unk3E = -1;
        }
    }
    func_80055D9C();
    DrawOTag(gCurOt + 0x9FF);
    D_800A31C4 = gFrameBuffers[(s16)(frame ^ 1)].unk2874;
    for (i = 0; i < 500; i++) {
        SetPolyFT4(D_800A31C4);
        D_800A31C4->code |= 1;
        D_800A31C4++;
    }
    D_800A30A4 = (Unk8002CE64_Prim *)gFrameBuffers[gFrameIndex].buf;
    D_800A31C4 = gFrameBuffers[gFrameIndex].unk2874;
    gNextPrim = gFrameBuffers[gFrameIndex].prims;
    setCdVolume(D_800A350C->unk1784 * 4, 0);
    restoreVoiceVolumes(0);
    resumeCdAudio();
    for (k = 0; k < 2; k++) {
        D_800A32AC[k] = 0;
        gPadPressed[k] = 0;
        D_800A30F4[k] = 0;
        gPadReleased[k] = 0;
        D_800A31A4[k] = 0;
        gPadHeld[k] = 0;
        gPadPrev[k] = 0;
    }
}

typedef struct {
    u8 pad0[0x30];
    s16 unk30;
    u8 pad32[6];
    s16 unk38;
} Unk80056918;

void func_80056918(void) {
    Unk80056918 *d;

    d = (Unk80056918 *)gCurTask->vals;
    gCurTask->unk28 = 0xFF;
    gCurTask->unk29 = 0;
    gCurTask->unk2A = 0xFF;
    d->unk30 = -1;
    d->unk38 = 0;
    D_800A33AC = 0;
    D_800A356C = 0;
    D_800A8038 = D_80084B64;
    D_800A8040 = D_80084C74;
    D_800A8044 = D_80084D84;
    D_800A8048 = D_80084E94;
    D_800A804C = D_80084FA4;
    D_800A8050 = D_800850B4;
    gCurTask->func = func_800562CC;
}
