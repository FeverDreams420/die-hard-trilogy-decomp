#include "common.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "dh1/prim.h"
#include "dh1/psyq.h"
#include "dh1/effect/effect.h"
#include "dh1/gfx/draw.h"
#include "dh1/gfx/model.h"
#include "dh1/level/level_load.h"
#include "dh1/main.h"
#include "dh1/object/scenery.h"
#include "dh1/ui/menu.h"
#include "dh1/ui/text.h"

extern s16 D_800A3494;
extern char D_801C1B8C[];
extern s8 D_801FC098[];
extern u8 D_801FC0B8;

INCLUDE_DATA("asm/dh1/nonmatchings/ui/text", D_80080F24);

struct ModelHdr;
extern s16 func_80054C70(struct ModelHdr *m, s32 center);
extern s16 drawText(s32 x, s32 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);
extern void *D_800A3154;
extern int lerp12(s32 a, s32 b, s32 t);

void func_80053770(void) {
    s16 i;

    for (i = 0; i < D_80080F24[0]; i++) {
        D_801FC098[i] = (func_80054C70(getPackEntry(D_80080F24, i), -1) << 5) / 200;
    }
    i = 9;
    do {
        D_801FC098[i] = 30;
    } while (i--);
}

typedef struct {
    SVECTOR *v[4];
    u16 unk10;
    s16 tri;
} Unk80053864_Face;

typedef struct {
    u8 pad0[0xC];
    u16 count;
    u8 padE[6];
    Unk80053864_Face faces[1];
} Unk80053864_Mesh;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
    u8 r1, g1, b1, pad1;
    s32 xy1;
    u8 r2, g2, b2, pad2;
    s32 xy2;
} Unk80053864_G3;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
    u8 r1, g1, b1, pad1;
    s32 xy1;
    u8 r2, g2, b2, pad2;
    s32 xy2;
    u8 r3, g3, b3, pad3;
    s32 xy3;
} Unk80053864_Prim;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad1E;
} Unk80053864_FT3;

s16 drawText(x, y, text, sx, sy, top, bottom)
    s16 x;
    s16 y;
    char *text;
    s32 sx;
    s32 sy;
    u8 *top;
    u8 *bottom;
{
    u8 grad[8][4];
    VECTOR scale;
    SVECTOR rot;
    s32 xy;
    Unk80053864_Mesh *mesh;
    Unk80053864_Face *f;
    Unk80053864_G3 *g3;
    Unk80053864_Prim *p;
    Unk80053864_FT3 *ft;
    u32 *ot;
    s16 c;
    s32 w;
    s32 dy;
    s32 t;
    s16 k;
    s16 i;
    s16 d;

    rot = D_800A2B24;
    k = 7;
    do {
        t = k * 0x249;
        grad[k][0] = lerp12(bottom[0], top[0], t);
        grad[k][1] = lerp12(bottom[1], top[1], t);
        grad[k][2] = lerp12(bottom[2], top[2], t);
    } while (k-- != 0);
    w = 0;
    if (D_800A3354 == 0) {
        for (i = 0; text[i] != 0; i++) {
            d = text[i];
            if (d == ' ') {
                w += sx * 24;
            } else {
                if (d >= 0x20) {
                    if (d < 0x3A) {
                        w += (u8)D_801FC098[d - 0x30] * sx;
                    } else {
                        w += (u8)D_801FC098[d - 0x37] * sx;
                    }
                }
                w += 0x1000;
            }
        }
    }
    w >>= 12;
    D_801C1EC4.vx = x - (D_800A3334 >> 1) - w / 2;
    D_800A3354 = 0;
    D_801C1EC4.vy = y - (D_800A33C4 >> 1);
    w = 0;
    D_801C1EC4.vz = 0x100;
    PushMatrix();
    func_80070FDC(0x100);
    func_80070FBC(D_800A3334 >> 1, D_800A33C4 >> 1);
    scale.vx = (sx * 600) >> 12;
    scale.vy = (sy * 0x555) >> 12;
    scale.vz = 0x1000;
    func_80070C9C(&D_801FB868, &D_801C1EC4);
    func_8002384C(&rot, &D_801FB868);
    ScaleMatrix(&D_801FB868, &scale);
    SetRotMatrix(&D_801FB868);
    D_800A326C = RotTransPers(&D_800A2A10, &xy, (s32 *)&D_800A3394, &D_800A3394);
    for (i = 0; text[i] != 0; i++) {
        c = text[i];
        if (c == ' ') {
            D_801FB868.t[0] = ((w + 0x800) >> 12) + D_801C1EC4.vx + ((D_801FC0B8 * sx + 0x1000) >> 13);
            w += sx * 3 * 8;
            continue;
        }
        if (c < 0x20) {
            D_801FB868.t[1] -= dy = (sy * 0x50) >> 12;
            SetTransMatrix(&D_801FB868);
            D_801FB868.t[1] += dy;
            c += 0x32;
        } else {
            if (c < 0x3A) {
                c -= 0x30;
            } else {
                c -= 0x37;
            }
            D_801FB868.t[0] = ((w + 0x800) >> 12) + D_801C1EC4.vx + (((u8)D_801FC098[c] * sx + 0x1000) >> 13);
            SetTransMatrix(&D_801FB868);
            w += (u8)D_801FC098[c] * sx;
            w += 0x17A0;
        }
        mesh = getPackEntry(D_80080F24, c);
        k = mesh->count;
        f = mesh->faces;
        while (k-- != 0) {
            if (f->tri != 0) {
                g3 = gNextPrim;
                D_800A326C = RotTransPers3(f->v[2], f->v[1], f->v[0], &g3->xy0, &g3->xy1, &g3->xy2, (s32 *)&D_800A2EFC, &D_800A3394);
                if (D_800A326C < 0x20 || !(D_800A3394 & 0xFFFE0000)) {
                    *(u32 *)&g3->r0 = *(u32 *)grad[f->v[2]->pad];
                    *(u32 *)&g3->r1 = *(u32 *)grad[f->v[1]->pad];
                    *(u32 *)&g3->r2 = *(u32 *)grad[f->v[0]->pad];
                    SetPolyG3(g3);
                    if (D_800A3494 != 0) {
                        SetSemiTrans(g3, 1);
                    }
                    ot = &gCurOt[D_800A3104];
                    if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                        AddPrim(ot, g3++);
                    }
                    gNextPrim = g3;
                }
            } else {
                p = gNextPrim;
                D_800A326C = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &p->xy0, &p->xy1, &p->xy3, &p->xy2, &D_800A2EFC, &D_800A3394);
                if (D_800A326C < 0x20 || !(D_800A3394 & 0xFFFE0000)) {
                    *(u32 *)&p->r0 = *(u32 *)grad[f->v[3]->pad];
                    *(u32 *)&p->r1 = *(u32 *)grad[f->v[2]->pad];
                    *(u32 *)&p->r2 = *(u32 *)grad[f->v[0]->pad];
                    *(u32 *)&p->r3 = *(u32 *)grad[f->v[1]->pad];
                    SetPolyG4(p);
                    if (D_800A3494 != 0) {
                        SetSemiTrans(p, 1);
                    }
                    ot = &gCurOt[D_800A3104];
                    if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                        AddPrim(ot, p++);
                    }
                    gNextPrim = p;
                }
            }
            f++;
        }
    }
    if (D_800A3494 != 0) {
        u16 *tp;
        u32 *ot;

        ft = gNextPrim;
        D_800A3494 = 0;
        SetPolyFT3(ft);
        tp = D_800A3154;
        ft->y0 = 0;
        ft->y1 = 0;
        ft->y2 = 0;
        ft->tpage = tp[3];
        ot = &gCurOt[D_800A3104];
        if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
            AddPrim(ot, ft++);
        }
        gNextPrim = ft;
    }
    PopMatrix();
    func_80070FDC(D_800A33B4);
    D_800A3104 = 1;
    return w >> 12;
}

void func_800540F4(short x, short y, char *str, int d, int a, u8 *c0, u8 *c1) {
    u8 digits[10][2] = {
        {0x14, 0}, {0x24, 0}, {0x35, 0}, {0x45, 0}, {0x56, 0},
        {0x66, 0}, {0x77, 0}, {0x87, 0}, {0x98, 0}, {0xA8, 0},
    };
    int w;
    int h;
    int px;
    POLY_GT4 *p;
    u32 *ot;
    short len;
    short i;
    u8 u;
    short c;

    len = 0;
    if (D_800A3354 == 0) {
        for (i = 0; str[i] != 0; i++) {
            if (str[i] == ' ') {
                len++;
            } else {
                len++;
            }
        }
    }
    d *= 2;
    a *= 2;
    w = lerp12(0, 0x10800, d);
    h = lerp12(0, 0x1B000, a);
    y -= h >> 12;
    px = x << 12;
    if (D_800A3354 == 0) {
        px -= (w * len) >> 1;
    }
    w = lerp12(0, 0x11000, d);
    p = gNextPrim;
    for (i = 0; str[i] != 0; i++) {
        c = str[i];
        if (c != ' ' && c <= '9') {
            p->x0 = p->x2 = px >> 12;
            p->x1 = p->x3 = ((px + w) >> 12) - 1;
            p->y0 = p->y1 = y;
            p->y2 = p->y3 = y + (h >> 11) + 1;
            c -= '0';
            u = digits[c][0];
            p->v0 = p->v1 = 0x1C;
            p->v2 = p->v3 = 0x52;
            p->u0 = p->u2 = u;
            p->u1 = p->u3 = u + 0x10;
            p->tpage = GetTPage(2, 0, 0x280, 0);
            SetPolyGT4(p);
            p->r0 = c0[0];
            p->g0 = c0[1];
            p->b0 = c0[2];
            p->r1 = c0[0];
            p->g1 = c0[1];
            p->b1 = c0[2];
            p->r2 = c1[0];
            p->g2 = c1[1];
            p->b2 = c1[2];
            p->r3 = c1[0];
            p->g3 = c1[1];
            p->b3 = c1[2];
            if (D_800A3494 != 0) {
                SetSemiTrans(p, 1);
            }
            ot = gCurOt + D_800A3104;
            if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                AddPrim(ot, p++);
            }
            px += w;
        }
    }
    gNextPrim = p;
    D_800A3104 = 1;
}

void func_800544A8(s16 x, s16 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6) {
    D_800A3494 = -1;
    drawText(x, y, text, a3, a4, a5, a6);
}

void func_800544F8(short x, short y, unsigned int value, int d, int a, u8 *b, u8 *c, short len) {
    short i, j;

    i = len - 1;
    if (len != 0) {
        do {
            D_801C1B8C[i] = value % 10 + '0';
            value /= 10;
            j = i;
            i--;
        } while (j != 0);
    }
    D_801C1B8C[len] = 0;
    drawText(x, y, D_801C1B8C, d, a, b, c);
}

void drawNumber(short x, short y, int value, int d, int a, u8 *b, u8 *c) {
    short i, j;

    value = ABS(value);
    i = 9;
    do {
        D_801C1B8C[i] = value % 10 + '0';
        value /= 10;
        j = i;
        i--;
    } while (j != 0);
    for (i = 0; i < 10; i++) {
        if (D_801C1B8C[i] != '0') {
            drawText(x, y, &D_801C1B8C[i], d, a, b, c);
            return;
        }
    }
    drawText(x, y, &D_801C1B8C[9], d, a, b, c);
}

void func_800546EC(short x, short y, unsigned int value, int d, int a, int b, int c, short len) {
    short i, j;

    i = len - 1;
    if (len != 0) {
        do {
            D_801C1B8C[i] = value % 10 + '0';
            value /= 10;
            j = i;
            i--;
        } while (j != 0);
    }
    D_801C1B8C[len] = 0;
    func_800540F4(x, y, D_801C1B8C, d, a, b, c);
}

void func_800547B0(short x, short y, int value, int d, int a, int b, int c) {
    short i, j;

    value = ABS(value);
    i = 9;
    do {
        D_801C1B8C[i] = value % 10 + '0';
        value /= 10;
        j = i;
        i--;
    } while (j != 0);
    for (i = 0; i < 10; i++) {
        if (D_801C1B8C[i] != '0') {
            func_800540F4(x, y, &D_801C1B8C[i], d, a, b, c);
            return;
        }
    }
    func_800540F4(x, y, &D_801C1B8C[9], d, a, b, c);
}

void func_800548E0(short x, short y, unsigned int value, int d, int a, u8 *b, u8 *c, short len) {
    D_800A3494 = -1;
    func_800544F8(x, y, value, d, a, b, c, len);
}

void func_80054940(s16 x, s16 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6) {
    D_800A3494 = -1;
    drawNumber(x, y, text, a3, a4, a5, a6);
}
