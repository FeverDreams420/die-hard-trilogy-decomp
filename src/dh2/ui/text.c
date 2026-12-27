#include "common.h"
#include "packed_prim.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "task.h"
#include "dh2/dh2.h"
#include "dh2/psyq.h"
#include "dh2/texture.h"
#include "dh2/vec.h"
#include "dh2/game.h"
#include "dh2/engine/system.h"
#include "dh2/ui/text.h"

void updateLogoCamera(void);

u16 gTitleClutRows[] = {
    0, 0, 1, 0, 2, 2, 3, 4, 5, 6, 7, 8, 8, 8, 9, 3,
};

INCLUDE_DATA("asm/dh2/nonmatchings/ui/text", gMaskUp);

INCLUDE_DATA("asm/dh2/nonmatchings/ui/text", gMaskLeft);

INCLUDE_DATA("asm/dh2/nonmatchings/ui/text", gMaskTriangle);

INCLUDE_DATA("asm/dh2/nonmatchings/ui/text", gMaskCross);

INCLUDE_DATA("asm/dh2/nonmatchings/ui/text", gMaskR1);

INCLUDE_DATA("asm/dh2/nonmatchings/ui/text", gMaskL1);

INCLUDE_DATA("asm/dh2/nonmatchings/ui/text", gMaskSelect);

INCLUDE_DATA("asm/dh2/nonmatchings/ui/text", gMaskMouseLeft);

INCLUDE_DATA("asm/dh2/nonmatchings/ui/text", gMaskStartOrCross);

INCLUDE_DATA("asm/dh2/nonmatchings/ui/text", gMaskGunAux);

s32 gFont[3894] = {
#include "dh2/assets/gFont.inc"
};

s16 gAsinTable[] = {
    0, 1, 1, 2, 3, 3, 4, 4, 5, 6, 6, 7, 8, 8, 9, 10,
    10, 11, 11, 12, 13, 13, 14, 15, 15, 16, 17, 17, 18, 19, 19, 20,
    21, 21, 22, 22, 23, 24, 24, 25, 26, 26, 27, 28, 28, 29, 29, 30,
    31, 31, 32, 33, 33, 34, 35, 35, 36, 36, 37, 38, 38, 39, 40, 40,
    41, 42, 42, 43, 43, 44, 45, 45, 46, 47, 47, 48, 49, 49, 50, 50,
    51, 52, 52, 53, 54, 54, 55, 56, 56, 57, 58, 58, 59, 59, 60, 61,
    61, 62, 63, 63, 64, 65, 65, 66, 66, 67, 68, 68, 69, 70, 70, 71,
    72, 72, 73, 74, 74, 75, 75, 76, 77, 77, 78, 79, 79, 80, 80, 81,
    82, 82, 83, 84, 84, 85, 86, 86, 87, 88, 88, 89, 89, 90, 91, 91,
    92, 93, 93, 94, 95, 95, 96, 97, 97, 98, 98, 99, 100, 100, 101, 102,
    102, 103, 104, 104, 105, 106, 106, 107, 107, 108, 109, 109, 110, 111, 111, 112,
    113, 113, 114, 115, 115, 116, 117, 117, 118, 118, 119, 120, 120, 121, 122, 122,
    123, 124, 124, 125, 126, 126, 127, 128, 128, 129, 129, 130, 131, 131, 132, 133,
    133, 134, 135, 135, 136, 137, 137, 138, 139, 139, 140, 141, 141, 142, 143, 143,
    144, 144, 145, 146, 146, 147, 148, 148, 149, 150, 150, 151, 152, 152, 153, 154,
    154, 155, 156, 156, 157, 158, 158, 159, 160, 160, 161, 161, 162, 163, 163, 164,
    165, 165, 166, 167, 167, 168, 169, 169, 170, 171, 171, 172, 173, 173, 174, 175,
    175, 176, 177, 177, 178, 179, 179, 180, 181, 181, 182, 183, 183, 184, 185, 185,
    186, 187, 187, 188, 189, 189, 190, 191, 191, 192, 193, 193, 194, 195, 195, 196,
    197, 197, 198, 199, 199, 200, 201, 201, 202, 203, 203, 204, 205, 205, 206, 207,
    207, 208, 209, 209, 210, 211, 211, 212, 213, 213, 214, 215, 215, 216, 217, 217,
    218, 219, 219, 220, 221, 221, 222, 223, 223, 224, 225, 225, 226, 227, 227, 228,
    229, 230, 230, 231, 232, 232, 233, 234, 234, 235, 236, 236, 237, 238, 238, 239,
    240, 240, 241, 242, 242, 243, 244, 245, 245, 246, 247, 247, 248, 249, 249, 250,
    251, 251, 252, 253, 253, 254, 255, 255, 256, 257, 258, 258, 259, 260, 260, 261,
    262, 262, 263, 264, 264, 265, 266, 267, 267, 268, 269, 269, 270, 271, 271, 272,
    273, 274, 274, 275, 276, 276, 277, 278, 278, 279, 280, 281, 281, 282, 283, 283,
    284, 285, 285, 286, 287, 288, 288, 289, 290, 290, 291, 292, 292, 293, 294, 295,
    295, 296, 297, 297, 298, 299, 300, 300, 301, 302, 303, 303, 304, 305, 305, 306,
    307, 307, 308, 309, 310, 310, 311, 312, 313, 313, 314, 315, 315, 316, 317, 318,
    318, 319, 320, 320, 321, 322, 323, 323, 324, 325, 325, 326, 327, 328, 328, 329,
    330, 331, 331, 332, 333, 334, 334, 335, 336, 336, 337, 338, 339, 339, 340, 341,
    342, 342, 343, 344, 345, 345, 346, 347, 347, 348, 349, 350, 350, 351, 352, 353,
    353, 354, 355, 356, 356, 357, 358, 359, 359, 360, 361, 362, 362, 363, 364, 365,
    365, 366, 367, 368, 368, 369, 370, 371, 371, 372, 373, 374, 374, 375, 376, 377,
    377, 378, 379, 380, 381, 381, 382, 383, 384, 384, 385, 386, 387, 387, 388, 389,
    390, 390, 391, 392, 393, 394, 394, 395, 396, 397, 397, 398, 399, 400, 401, 401,
    402, 403, 404, 404, 405, 406, 407, 408, 408, 409, 410, 411, 412, 412, 413, 414,
    415, 416, 416, 417, 418, 419, 419, 420, 421, 422, 423, 423, 424, 425, 426, 427,
    427, 428, 429, 430, 431, 432, 432, 433, 434, 435, 436, 436, 437, 438, 439, 440,
    440, 441, 442, 443, 444, 445, 445, 446, 447, 448, 449, 449, 450, 451, 452, 453,
    454, 454, 455, 456, 457, 458, 459, 459, 460, 461, 462, 463, 464, 464, 465, 466,
    467, 468, 469, 470, 470, 471, 472, 473, 474, 475, 475, 476, 477, 478, 479, 480,
    481, 481, 482, 483, 484, 485, 486, 487, 488, 488, 489, 490, 491, 492, 493, 494,
    495, 495, 496, 497, 498, 499, 500, 501, 502, 502, 503, 504, 505, 506, 507, 508,
    509, 510, 511, 511, 512, 512, 512, 512, 512, 512, 512, 512, 512, 512, 512, 512,
    512, 512, 512, 512,
};

u8 gLogoMesh[9920] = {
#include "dh2/assets/gLogoMesh.inc"
};

extern SVECTOR gLogoCameraPos;

void updateLogoCamera(void) {
    gRelPos.vx = -gLogoCameraPos.vx;
    gRelPos.vy = -gLogoCameraPos.vy;
    gRelPos.vz = -gLogoCameraPos.vz;
    setViewRotation3(&gCameraRot, &gViewMatrix);
    ApplyMatrix(&gViewMatrix, &gRelPos, &gTempVec);
    TransMatrix(&gViewMatrix, &gTempVec);
    SetRotMatrix(&gViewMatrix);
    SetTransMatrix(&gViewMatrix);
}

typedef struct {
    s16 x, y, w, h;
} ScreenRect;

void setDrawAreaRows(s32 top, s32 bottom) {
    ScreenRect r;
    DR_AREA *area = gNextPrim;

    r.w = 320;
    r.h = bottom - top;
    r.x = gDrawOffsetX;
    r.y = top + gDispOffsetY;
    SetDrawArea(area, &r);
    AddPrim(gCurOt + 0xF9, area++);
    gNextPrim = area;
}

typedef struct {
    u8 u0, v0;
    u16 clut;
    u8 u1, v1;
    u16 tpage;
    u8 u2, v2;
    u16 pad0;
    u8 u3, v3;
    u16 pad1;
    u8 unk10[0x10];
    u8 u4, v4;
    u16 tpage2;
    u8 u5, v5;
    u16 tpage3;
    u8 unk28[0x14];
} TitleTexture;

extern TitleTexture gTitleTextures[8];

typedef struct {
    s16 unk0;
    s16 camYaw;
    u8 pad4[6];
    s16 progress;
    s16 z;
    s16 delay;
    s16 fade;
} Logo;

typedef struct {
    s16 x;
    s16 y;
    s16 val;
} LogoLetter;

void drawFadeTile(s32 level);
s32 drawBlackMesh(u8 *data, LogoLetter *arg);

void logoFlyTask(void) {
    Logo *d = (Logo *)gCurTask->vals;
    LogoLetter arg;

    arg.x = 0x302;
    arg.y = 0x4C4;
    arg.val = d->z;
    if (d->fade < 0x1000) {
        d->fade += 0x199;
        drawFadeTile(0x1000 - d->fade);
    }
    if (d->z > 0) {
        d->z -= 0x400;
        drawBlackMesh(gLogoMesh, &arg);
    } else {
        gLogoState = 3;
        removeCurrentTask();
    }
}

void logoFadeTask(void) {
    Logo *d = (Logo *)gCurTask->vals;
    SVECTOR a = {0, 100, 0};
    SVECTOR v = {0, 0, -1600};
    SVECTOR base = {0, 160, 0};
    LogoLetter arg;
    SVECTOR unused;
    SVECTOR e = {-700, 0, 0};

    gCameraRot.vz = 0;
    gCameraRot.vy = d->camYaw;
    gCameraRot.vx = 0;
    v.vz = -1000;
    v.vy = -40;
    v.vx = 0;
    transformPointView(&gCameraRot, &v, &base, &gLogoCameraPos);
    updateLogoCamera();
    arg.x = 0x302;
    arg.y = 0x4C4;
    arg.val = d->z;
    drawBlackMesh(gLogoMesh, &arg);
    d->fade -= 0x200;
    drawFadeTile(0x1000 - d->fade);
    if (d->fade < 0) {
        gLogoState = 2;
        gCurTask->func = logoFlyTask;
    }
}

void logoTask(void) {
    Logo *d = (Logo *)gCurTask->vals;
    SVECTOR a = {0, 100, 0};
    SVECTOR v = {0, 0, -1600};
    SVECTOR base = {0, 160, 0};
    LogoLetter arg;
    SVECTOR unused;
    SVECTOR e = {-700, 0, 0};
    CVECTOR col = {255, 255, 255, 0};
    s16 t;

    gCameraRot.vz = 0;
    gCameraRot.vy = d->camYaw;
    gCameraRot.vx = 0;
    t = d->progress;
    v.vz = lerp12(-1000, -1000, t);
    v.vy = lerp12(-120, -40, t);
    v.vz = -2000;
    v.vy = -50;
    v.vx = 0;
    if (d->delay != 0) {
        d->delay--;
    } else if (d->progress < 0x1000) {
        d->progress += 0x40;
    }
    transformPointView(&gCameraRot, &v, &base, &gLogoCameraPos);
    updateLogoCamera();
    arg.x = 0x302;
    arg.y = 0x4C4;
    arg.val = d->z;
    drawBlackMesh(gLogoMesh, &arg);
    if (gLogoState == 1) {
        d->fade = 0x1000;
        gCurTask->func = logoFadeTask;
    }
    if (d->fade != 0) {
        d->fade -= 0x3E;
        drawFadeTile(0x1000 - d->fade);
        if (d->fade < 0) {
            gCurTask->func = logoFlyTask;
            return;
        }
        if (d->fade >= 0x7D) {
            setDrawAreaRows(0x60, 0xA8);
        }
    } else if (d->z >= 0xC80) {
        setDrawAreaRows(0x60, 0xA8);
    }
}

extern void logoTask(void);

void logoInitTask(void) {
    Logo *p = (Logo *)gCurTask->vals;
    SVECTOR pos = {100, 0, 0};

    p->z = 0x7210;
    p->progress = 0;
    p->delay = 10;
    p->fade = 0;
    createSwirl(&pos);
    createSwirl(&pos);
    createSwirl(&pos);
    gCurTask->func = logoTask;
}

INCLUDE_SDATA("asm/dh2/nonmatchings/ui/text", gZeroVec);

INCLUDE_SDATA("asm/dh2/nonmatchings/ui/text", D_800B67D4);

INCLUDE_SDATA("asm/dh2/nonmatchings/ui/text", gTextOt);

void initTitleTextures(void) {
    u16 *clut = gTitleClutRows;
    s16 i;

    for (i = 0; i < 8; i++) {
        s16 u = (i & 7) << 5;
        s16 v = ((i >> 3) & 7) << 5;

        gTitleTextures[i].u0 = u;
        gTitleTextures[i].v0 = v;
        gTitleTextures[i].u1 = u + 0x1F;
        gTitleTextures[i].v1 = v;
        gTitleTextures[i].u4 = u + 0x1F;
        gTitleTextures[i].v4 = v;
        gTitleTextures[i].u5 = u + 0x1F;
        gTitleTextures[i].v5 = v;
        gTitleTextures[i].u2 = u;
        gTitleTextures[i].v2 = v | 0x1F;
        gTitleTextures[i].u3 = u + 0x1F;
        gTitleTextures[i].v3 = v | 0x1F;
        gTitleTextures[i].tpage = GetTPage(0, 0, 0x280, 0);
        gTitleTextures[i].tpage2 = GetTPage(0, 2, 0x280, 0);
        gTitleTextures[i].tpage3 = GetTPage(0, 1, 0x280, 0);
        gTitleTextures[i].clut = GetClut(0x2C0, *clut++);
    }
}

extern s32 gLetterFaceCount;

s16 initLetterMesh(LogoMesh *m, s32 center) {
    s16 minx = 0x4000;
    s16 minz = 0x4000;
    s16 maxx = -0x4000;
    s16 maxz = -0x4000;
    s16 maxy = -0x4000;
    s16 miny = 0x4000;
    s32 n = m->nfaces;
    LogoMeshFace *f = m->faces;
    SVECTOR *verts;
    SVECTOR *v;
    s16 width;
    s32 s;
    s32 idx;
    s32 k;

    gLetterFaceCount = n;
    verts = (SVECTOR *)&m->faces[n];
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
            f->tri = 0;
        } else {
            f->v[3] = (SVECTOR *)idx;
            f->tri = 1;
        }
        f->unused *= 60;
        f++;
    }
    center = (s16)center;
    if (!center) {
        return 0;
    }
    k = m->nverts;
    while (k--) {
        if (verts[k].vx < minx) minx = verts[k].vx;
        if (verts[k].vx > maxx) maxx = verts[k].vx;
        if (verts[k].vz < minz) minz = verts[k].vz;
        if (verts[k].vz > maxz) maxz = verts[k].vz;
        if (verts[k].vy < miny) miny = verts[k].vy;
        if (verts[k].vy > maxy) maxy = verts[k].vy;
    }
    k = m->nverts;
    width = maxx - minx;
    minx = (minx + maxx) >> 1;
    minz = (minz + maxz) >> 1;
    while (k--) {
        verts[k].vx -= minx;
        verts[k].vz -= minz;
    }
    k = m->nverts;
    maxx = (miny + maxy) >> 1;
    while (k--) {
        v = &verts[k];
        s = ((v->vy - miny) * 8) / (maxy - miny);
        if (s < 0) s = 0;
        if (s > 7) s = 7;
        v->pad = s;
        v->vy -= maxx;
    }
    return width;
}

extern s8 gLetterWidths[];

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

extern s16 gTextOt;
extern s16 gTextLeftAlign;
extern s16 gTextScaleX;
extern SVECTOR gTextRot;
extern s16 gTextSemi;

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
    LogoMesh *mesh;
    LogoMeshFace *f;
    PackedG3 *g3;
    PackedG4 *p;
    POLY_FT3 *ft;
    s16 c;
    s32 w;
    s32 dy;
    s32 t;
    s16 k;
    s16 i;
    s16 d;
    s16 z;

    rot = gTextRot;
    if (gTextScaleX == 0x800) {
        sy = (sy * 0xC00) >> 12;
    }
    sx = (sx * gTextScaleX) >> 12;
    gTextScaleX = 0x1000;
    if (gTextSemi != 0 && gSaveData->textStyle != 0) {
        gTextLeftAlign = 0;
        gTextSemi = 0;
        return;
    }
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
    setViewRotation3(&rot, &gTempMatrix);
    ScaleMatrix(&gTempMatrix, &scale);
    SetRotMatrix(&gTempMatrix);
    gOtz = RotTransPers((SVECTOR *)&gZeroVec, &xy, (s32 *)&gGteFlag, &gGteFlag);
    for (i = 0; text[i] != 0; i++) {
        c = text[i];
        if (c == ' ') {
            gTempMatrix.t[0] = ((w + 0x800) >> 12) + gTempVec.vx + (((u8)gLetterWidths[0x20] * sx + 0x1000) >> 13);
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
        if ((u8 *)gNextPrim - gPrimStart >= 0xD800 - mesh->nfaces * 36) {
            gTextSemi = 0;
            break;
        }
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
                    z = gTextOt;
                    if ((u16)z > 0x400) {
                        TRAP();
                    }
                    AddPrim(gCurOt + z, g3++);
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
                    z = gTextOt;
                    if ((u16)z > 0x400) {
                        TRAP();
                    }
                    AddPrim(gCurOt + z, p++);
                    gNextPrim = p;
                }
            }
            f++;
        }
    }
    if (gTextSemi != 0) {
    
        ft = gNextPrim;
        gTextSemi = 0;
        SetPolyFT3(ft);
        ft->y0 = 0;
        ft->y1 = 0;
        ft->y2 = 0;
        ft->tpage = gTexInfo[0].tpage0;
        AddPrim(gCurOt + gTextOt, ft++);
        gNextPrim = ft;
    }
    PopMatrix();
    SetGeomScreen(gProjDist);
    gTextOt = 1;
    resetGeomOffset();
    return w >> 12;
}

INCLUDE_SDATA("asm/dh2/nonmatchings/ui/text", gTextScaleX);

SVECTOR gTextRot = {0, 2048, 0};

void drawTextSemi(s16 x, s16 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6) {
    gTextSemi = -1;
    drawText(x, y, text, a3, a4, a5, a6);
}

extern char gNumberText[];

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

void drawNumber(x, y, value, d, a, b, c)
short x, y;
s32 value;
s32 d;
s32 a;
u8 *b;
u8 *c;
{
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

void drawPaddedNumberSemi(short x, short y, unsigned int value, int d, int a, u8 *b, u8 *c, short len) {
    gTextSemi = -1;
    drawPaddedNumber(x, y, value, d, a, b, c, len);
}

void drawNumberSemi(s16 x, s16 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6) {
    gTextSemi = -1;
    drawNumber(x, y, text, a3, a4, a5, a6);
}

typedef struct {
    SVECTOR *v[4];
    u16 unused;
    u16 tri;
} BlackFace;

typedef struct {
    u8 pad[0xC];
    u16 count;
    u8 padE[6];
    BlackFace face[1];
} BlackModel;

s32 drawBlackMesh(u8 *data, LogoLetter *arg) {
    BlackModel *m = (BlackModel *)data;
    SVECTOR unused;
    SVECTOR rot = gTextRot;
    VECTOR scale = {32000, 32000, 32000};
    BlackFace *f;
    s16 n;

    if (m == NULL) {
        return 0;
    }
    gTempVec.vx = arg->x - 0xA0;
    gTempVec.vy = arg->y - 0xB4;
    gTempVec.vz = arg->val;
    PushMatrix();
    TransMatrix(&gTempMatrix, &gTempVec);
    SetTransMatrix(&gTempMatrix);
    setViewRotation3(&rot, &gTempMatrix);
    ScaleMatrix(&gTempMatrix, &scale);
    SetRotMatrix(&gTempMatrix);
    f = m->face;
    n = m->count;
    while (n--) {
        if (f->tri != 0) {
            PackedF3 *p = gNextPrim;

            gOtz = RotTransPers3(f->v[2], f->v[1], f->v[0], &p->xy0, &p->xy1, &p->xy2, &gGteP, &gGteFlag);
            if (!(gGteFlag & ~0x1FFF)) {
                SetPolyF3(p);
                p->b0 = p->g0 = p->r0 = 0;
                AddPrim(gCurOt, p);
                p++;
                gNextPrim = p;
            }
        } else {
            PackedF4 *p = gNextPrim;

            gOtz = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &p->xy0, &p->xy1, &p->xy3, &p->xy2, &gGteP, &gGteFlag);
            if (!(gGteFlag & ~0x1FFF)) {
                SetPolyF4(p);
                p->b0 = p->g0 = p->r0 = 0;
                AddPrim(gCurOt, p);
                p++;
                gNextPrim = p;
            }
        }
        f++;
    }
    PopMatrix();
}

s32 distanceXZ(Point3 *a, Point3 *b) {
    s32 dx = a->x - b->x;
    s32 dz = a->z - b->z;

    if ((dx < 0 ? -dx : dx) > 0x4000) {
        return 0xFFFF;
    }
    if ((dz < 0 ? -dz : dz) > 0x4000) {
        return 0xFFFF;
    }
    return SquareRoot0(dx * dx + dz * dz);
}

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u8 pad6[0x22];
    s16 angles[16];
    s16 angle[16];
    s16 spin[16];
    s16 phase[16];
    s16 growth;
    s16 unkAA;
    s16 fade[16];
    s16 unkCC[16];
    s16 unkEC[16];
    s16 orbit[16];
    s16 unk12C;
    s16 unk12E;
    s16 spacing;
    s16 height;
    s16 unk134;
    s16 screenDist;
} Swirl;

s32 placeSwirlPuff(SVECTOR *pos, Swirl *d, s16 h) {
    s16 dist = distanceXZ((Point3 *)pos, (Point3 *)d);
    s16 t = gSinTable[(dist * 6 + 0x400) & 0xFFF];
    Swirl *vals = (Swirl *)gCurTask->vals;

    if (dist > 200) {
        return -1;
    }
    if (t < 0) {
        t = 0;
    }
    pos->vy = d->y + ((vals->height * h) >> 12);
    return 0;
}

extern u16 gTitleTex0Tpage;

void drawFadeTile(s32 level) {
    TILE *t = gNextPrim;
    void *p;
    s32 v = ((s16)level * 255) >> 12;
    u8 c;

    c = v;
    if (v < 0) {
        return;
    }
    if (v > 255) {
        c = 255;
    }
    t->x0 = 0;
    t->y0 = 60;
    t->w = 319;
    t->h = 140;
    SetTile(t);
    t->r0 = c;
    t->g0 = 0;
    t->b0 = 0;
    SetSemiTrans(t, 1);
    AddPrim(gCurOt + 1, t++);
    p = t;
    SetDrawMode(p, 1, 1, gTitleTex0Tpage, 0);
    AddPrim(gCurOt + 1, p);
    gNextPrim = (void *)((u8 *)p + 12);
}

extern struct Task *createTaskAfterCurrent(void (*func)(void), s16 flags);
extern void swirlTask(void);

extern s32 placeSwirlPuff(SVECTOR *pos, Swirl *d, s16 phase);
extern u32 gTitleTex7Uv0;
extern u32 gTitleTex7Uv5;
extern u16 gTitleTex7Uv2;
extern u16 gTitleTex7Uv3;
extern u32 gTitleTex4Uv0;
extern u32 gTitleTex4Uv4;
extern u16 gTitleTex4Uv2;
extern u16 gTitleTex4Uv3;
int abs(int);

void swirlTask(void) {
    Swirl *d = (Swirl *)gCurTask->vals;
    VECTOR unused;
    SVECTOR unused2;
    s16 sxy[2];
    SVECTOR pos;
    VECTOR unused3;
    VECTOR unused4;
    POLY_FT4 *prim;
    s32 ox;
    s32 oz;
    s32 cx;
    s32 cz;
    s32 size;
    s32 sn;
    s32 cs;
    s32 m;
    s16 c;
    s16 a;
    s16 ph;
    s16 row;
    s16 col;
    u16 k;
    s32 n;
    s16 i;

    if ((u8 *)gNextPrim - gPrimStart <= 0xD25F) {
        k = 0;
        row = 5;
        SetGeomScreen(gProjDist = d->screenDist);
        prim = gNextPrim;
        PushMatrix();
        SetRotMatrix(&gViewMatrix);
        SetTransMatrix(&gViewMatrix);
        do {
            col = 5;
            do {
                n = (k + 1) & 0xF;
                k = n;
                if (d->phase[n] != -1) {
                    a = d->orbit[n];
                    ox = (gSinTable[a] * 15) >> 10;
                    oz = (gSinTable[(a + 0x400) & 0xFFF] * 15) >> 10;
                    cx = row - 3;
                    pos.vx = ox + (cx * 16 + d->x);
                    cz = col - 3;
                    pos.vz = oz + (cz * 16 + d->z);
                    if ((s16)placeSwirlPuff(&pos, d, d->phase[n]) == 0) {
                        pos.vx = ox + (cx * d->spacing + d->x);
                        pos.vz = oz + (cz * d->spacing + d->z);
                        gOtz = RotTransPers(&pos, (s32 *)sxy, &gGteP, &gGteFlag);
                        if (gOtz >= 8) {
                            a = d->angle[n];
                            lerp12(0x10, 0x20, d->phase[n]);
                            size = lerp12(0x18, 0x38, d->phase[n]) * gProjDist / gOtz;
                            sn = (gSinTable[a & 0xFFF] * size) >> 12;
                            cs = (gSinTable[(a + 0x400) & 0xFFF] * size) >> 12;
                            prim->y0 = sn + sxy[1];
                            prim->y1 = cs + sxy[1];
                            prim->y2 = sxy[1] - cs;
                            prim->y3 = sxy[1] - sn;
                            prim->x0 = sxy[0] - cs;
                            prim->x1 = sn + sxy[0];
                            prim->x2 = sxy[0] - sn;
                            prim->x3 = cs + sxy[0];
                            if (gOtz >= 0x20 && !(gGteFlag & 0xFFFE0000)) {
                                SetPolyFT4(prim);
                                SetShadeTex(prim, 0);
                                ph = d->phase[n];
                                m = (gSinTable[d->fade[n]] * 0xFF) >> 12;
                                if (ph < 0x100) {
                                    c = lerp12(0, m, ph * 16);
                                } else {
                                    c = lerp12(m, 0, ph);
                                }
                                if (c > 0) {
                                    *(u32 *)&prim->u0 = gTitleTex7Uv0;
                                    *(u32 *)&prim->u1 = gTitleTex7Uv5;
                                    *(u16 *)&prim->u2 = gTitleTex7Uv2;
                                    *(u16 *)&prim->u3 = gTitleTex7Uv3;
                                    SetSemiTrans(prim, 1);
                                    prim->r0 = c;
                                    prim->g0 = c;
                                    prim->b0 = c;
                                } else {
                                    *(u32 *)&prim->u0 = gTitleTex4Uv0;
                                    *(u32 *)&prim->u1 = gTitleTex4Uv4;
                                    c = abs(c) / 2;
                                    *(u16 *)&prim->u2 = gTitleTex4Uv2;
                                    *(u16 *)&prim->u3 = gTitleTex4Uv3;
                                    SetSemiTrans(prim, 1);
                                    prim->r0 = c;
                                    prim->g0 = c;
                                    prim->b0 = c;
                                }
                                if ((gOtz >> 6) > 0xFA) {
                                    TRAP();
                                }
                                AddPrim(gCurOt + (gOtz >> 6), prim++);
                            }
                        }
                    }
                }
            } while (col-- != 0);
        } while (row-- != 0);
        i = 15;
        do {
            d->orbit[i] = (d->orbit[i] + 0x30) & 0xFFF;
            d->angle[i] = (d->angle[i] + d->spin[i]) & 0xFFF;
            if (d->phase[i] != -1) {
                d->phase[i] += 0x82;
            }
            if (d->phase[i] > 0x1000) {
                d->phase[i] = 0;
            }
        } while (i-- != 0);
        gNextPrim = prim;
        PopMatrix();
        d->spacing = 0xAA;
        d->height = lerp12(-100, 400, d->growth);
        if (d->growth < 0xFFF) {
            d->growth += 0x10;
        }
        if (gLogoState == 0) {
            return;
        }
    }
    removeCurrentTask();
}

void createSwirl(SVECTOR *pos) {
    struct Task *t = createTaskAfterCurrent(swirlTask, 5);
    Swirl *d;
    s16 i;

    if (t != NULL) {
        d = (Swirl *)t->vals;
        d->x = pos->vx;
        d->y = pos->vy;
        d->z = pos->vz;
        i = 15;
        do {
            randRange(0x1000);
            d->angles[i] = randRange(0x1000);
            d->unk12C = 0;
            d->unk12E = 32;
        } while (i--);
        i = 15;
        do {
            d->angle[i] = randRange(0x1000);
            d->fade[i] = randRange(0x1000);
            d->orbit[i] = randRange(0x1000);
            d->spin[i] = randRange(0x80) - 0x40;
            d->phase[i] = randRange(0x1000);
        } while (i--);
        d->growth = 0;
        d->unkAA = 30;
        d->spacing = 16;
        d->height = 128;
        d->unk134 = 30;
        d->screenDist = 0x200;
    }
}

s32 sumWords(s32 *buf, u32 size) {
    s32 sum = 0;
    s32 n = size >> 2;

    while (n-- != 0) {
        sum += buf[n];
    }
    return sum;
}
