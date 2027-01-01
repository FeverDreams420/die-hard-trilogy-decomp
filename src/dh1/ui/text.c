#include "common.h"
#include "packed_prim.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "dh1/prim.h"
#include "dh1/psyq.h"
#include "dh1/effect/effect.h"
#include "dh1/gfx/draw.h"
#include "dh1/gfx/gte.h"
#include "dh1/gfx/model.h"
#include "dh1/gfx/tex_info.h"
#include "dh1/level/level_load.h"
#include "dh1/main.h"
#include "dh1/object/scenery.h"
#include "dh1/ui/menu.h"
#include "dh1/ui/text.h"

extern s16 gTextSemi;
extern char gNumberText[];
extern s8 gLetterWidths[];
extern u8 gSpaceWidth;

s32 gFont[3856] = {
#include "dh1/assets/gFont.inc"
};


void initFont(void) {
    s16 i;

    for (i = 0; i < gFont[0]; i++) {
        gLetterWidths[i] = (initLetterMesh(getPackEntry(gFont, i), -1) << 5) / 200;
    }
    i = 9;
    do {
        gLetterWidths[i] = 30;
    } while (i--);
}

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
    LetterMesh *mesh;
    LetterFace *f;
    PackedG3 *g3;
    PackedG4 *p;
    POLY_FT3 *ft;
    u32 *ot;
    s16 c;
    s32 w;
    s32 dy;
    s32 t;
    s16 k;
    s16 i;
    s16 d;

    rot = gTextRot;
    k = 7;
    do {
        t = k * 0x249;
        grad[k][0] = lerp12(bottom[0], top[0], t);
        grad[k][1] = lerp12(bottom[1], top[1], t);
        grad[k][2] = lerp12(bottom[2], top[2], t);
    } while (k-- != 0);
    w = 0;
    if (gTextLeftAlign == 0) {
        for (i = 0; text[i] != 0; i++) {
            d = text[i];
            if (d == ' ') {
                w += sx * 24;
            } else {
                if (d >= 0x20) {
                    if (d < 0x3A) {
                        w += (u8)gLetterWidths[d - 0x30] * sx;
                    } else {
                        w += (u8)gLetterWidths[d - 0x37] * sx;
                    }
                }
                w += 0x1000;
            }
        }
    }
    w >>= 12;
    gTempVec.vx = x - (gScreenWidth >> 1) - w / 2;
    gTextLeftAlign = 0;
    gTempVec.vy = y - (gScreenHeight >> 1);
    w = 0;
    gTempVec.vz = 0x100;
    PushMatrix();
    SetGeomScreen(0x100);
    SetGeomOffset(gScreenWidth >> 1, gScreenHeight >> 1);
    scale.vx = (sx * 600) >> 12;
    scale.vy = (sy * 0x555) >> 12;
    scale.vz = 0x1000;
    TransMatrix(&gTempMatrix, &gTempVec);
    setViewRotation(&rot, &gTempMatrix);
    ScaleMatrix(&gTempMatrix, &scale);
    SetRotMatrix(&gTempMatrix);
    gOtz = RotTransPers(&gZeroVec, &xy, (s32 *)&gGteFlag, &gGteFlag);
    for (i = 0; text[i] != 0; i++) {
        c = text[i];
        if (c == ' ') {
            gTempMatrix.t[0] = ((w + 0x800) >> 12) + gTempVec.vx + ((gSpaceWidth * sx + 0x1000) >> 13);
            w += sx * 3 * 8;
            continue;
        }
        if (c < 0x20) {
            gTempMatrix.t[1] -= dy = (sy * 0x50) >> 12;
            SetTransMatrix(&gTempMatrix);
            gTempMatrix.t[1] += dy;
            c += 0x32;
        } else {
            if (c < 0x3A) {
                c -= 0x30;
            } else {
                c -= 0x37;
            }
            gTempMatrix.t[0] = ((w + 0x800) >> 12) + gTempVec.vx + (((u8)gLetterWidths[c] * sx + 0x1000) >> 13);
            SetTransMatrix(&gTempMatrix);
            w += (u8)gLetterWidths[c] * sx;
            w += 0x17A0;
        }
        mesh = getPackEntry(gFont, c);
        k = (u16)mesh->nfaces;
        f = mesh->faces;
        while (k-- != 0) {
            if (f->tri != 0) {
                g3 = gNextPrim;
                gOtz = RotTransPers3(f->v[2], f->v[1], f->v[0], &g3->xy0, &g3->xy1, &g3->xy2, (s32 *)&gGteP, &gGteFlag);
                if (gOtz < 0x20 || !(gGteFlag & 0xFFFE0000)) {
                    *(u32 *)&g3->r0 = *(u32 *)grad[f->v[2]->pad];
                    *(u32 *)&g3->r1 = *(u32 *)grad[f->v[1]->pad];
                    *(u32 *)&g3->r2 = *(u32 *)grad[f->v[0]->pad];
                    SetPolyG3(g3);
                    if (gTextSemi != 0) {
                        SetSemiTrans(g3, 1);
                    }
                    ot = &gCurOt[gTextOt];
                    if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                        AddPrim(ot, g3++);
                    }
                    gNextPrim = g3;
                }
            } else {
                p = gNextPrim;
                gOtz = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &p->xy0, &p->xy1, &p->xy3, &p->xy2, &gGteP, &gGteFlag);
                if (gOtz < 0x20 || !(gGteFlag & 0xFFFE0000)) {
                    *(u32 *)&p->r0 = *(u32 *)grad[f->v[3]->pad];
                    *(u32 *)&p->r1 = *(u32 *)grad[f->v[2]->pad];
                    *(u32 *)&p->r2 = *(u32 *)grad[f->v[0]->pad];
                    *(u32 *)&p->r3 = *(u32 *)grad[f->v[1]->pad];
                    SetPolyG4(p);
                    if (gTextSemi != 0) {
                        SetSemiTrans(p, 1);
                    }
                    ot = &gCurOt[gTextOt];
                    if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                        AddPrim(ot, p++);
                    }
                    gNextPrim = p;
                }
            }
            f++;
        }
    }
    if (gTextSemi != 0) {
        PackedTex *tp;
        u32 *ot;

        ft = gNextPrim;
        gTextSemi = 0;
        SetPolyFT3(ft);
        tp = gTexInfo;
        ft->y0 = 0;
        ft->y1 = 0;
        ft->y2 = 0;
        ft->tpage = tp->tpage;
        ot = &gCurOt[gTextOt];
        if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
            AddPrim(ot, ft++);
        }
        gNextPrim = ft;
    }
    PopMatrix();
    SetGeomScreen(gProjDist);
    gTextOt = 1;
    return w >> 12;
}

void drawDigits(short x, short y, char *str, int d, int a, u8 *c0, u8 *c1) {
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
    if (gTextLeftAlign == 0) {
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
    if (gTextLeftAlign == 0) {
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
            if (gTextSemi != 0) {
                SetSemiTrans(p, 1);
            }
            ot = gCurOt + gTextOt;
            if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
                AddPrim(ot, p++);
            }
            px += w;
        }
    }
    gNextPrim = p;
    gTextOt = 1;
}

void drawTextSemi(s16 x, s16 y, char *text, s32 scaleX, s32 scaleY, u8 *top, u8 *bottom) {
    gTextSemi = -1;
    drawText(x, y, text, scaleX, scaleY, top, bottom);
}

void drawPaddedNumber(short x, short y, unsigned int value, int d, int a, u8 *b, u8 *c, short len) {
    short i, j;

    i = len - 1;
    if (len != 0) {
        do {
            gNumberText[i] = value % 10 + '0';
            value /= 10;
            j = i;
            i--;
        } while (j != 0);
    }
    gNumberText[len] = 0;
    drawText(x, y, gNumberText, d, a, b, c);
}

void drawNumber(short x, short y, int value, int d, int a, u8 *b, u8 *c) {
    short i, j;

    value = ABS(value);
    i = 9;
    do {
        gNumberText[i] = value % 10 + '0';
        value /= 10;
        j = i;
        i--;
    } while (j != 0);
    for (i = 0; i < 10; i++) {
        if (gNumberText[i] != '0') {
            drawText(x, y, &gNumberText[i], d, a, b, c);
            return;
        }
    }
    drawText(x, y, &gNumberText[9], d, a, b, c);
}

void drawPaddedDigits(short x, short y, unsigned int value, int d, int a, int b, int c, short len) {
    short i, j;

    i = len - 1;
    if (len != 0) {
        do {
            gNumberText[i] = value % 10 + '0';
            value /= 10;
            j = i;
            i--;
        } while (j != 0);
    }
    gNumberText[len] = 0;
    drawDigits(x, y, gNumberText, d, a, b, c);
}

void drawDigitNumber(short x, short y, int value, int d, int a, int b, int c) {
    short i, j;

    value = ABS(value);
    i = 9;
    do {
        gNumberText[i] = value % 10 + '0';
        value /= 10;
        j = i;
        i--;
    } while (j != 0);
    for (i = 0; i < 10; i++) {
        if (gNumberText[i] != '0') {
            drawDigits(x, y, &gNumberText[i], d, a, b, c);
            return;
        }
    }
    drawDigits(x, y, &gNumberText[9], d, a, b, c);
}

void drawPaddedNumberSemi(short x, short y, unsigned int value, int d, int a, u8 *b, u8 *c, short len) {
    gTextSemi = -1;
    drawPaddedNumber(x, y, value, d, a, b, c, len);
}

void drawNumberSemi(s16 x, s16 y, char *text, s32 scaleX, s32 scaleY, u8 *top, u8 *bottom) {
    gTextSemi = -1;
    drawNumber(x, y, text, scaleX, scaleY, top, bottom);
}
