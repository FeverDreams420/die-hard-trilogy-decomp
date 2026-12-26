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

INCLUDE_RODATA("asm/dh2/nonmatchings/ui/text", D_80088AB8);

INCLUDE_DATA("asm/dh2/nonmatchings/ui/text", D_8009B444);

INCLUDE_DATA("asm/dh2/nonmatchings/ui/text", D_8009B464);

INCLUDE_DATA("asm/dh2/nonmatchings/ui/text", D_8009B468);

INCLUDE_DATA("asm/dh2/nonmatchings/ui/text", D_8009B46C);

INCLUDE_DATA("asm/dh2/nonmatchings/ui/text", D_8009B470);

INCLUDE_DATA("asm/dh2/nonmatchings/ui/text", D_8009B474);

INCLUDE_DATA("asm/dh2/nonmatchings/ui/text", D_8009B478);

INCLUDE_DATA("asm/dh2/nonmatchings/ui/text", D_8009B47C);

INCLUDE_DATA("asm/dh2/nonmatchings/ui/text", D_8009B480);

INCLUDE_DATA("asm/dh2/nonmatchings/ui/text", D_8009B484);

INCLUDE_DATA("asm/dh2/nonmatchings/ui/text", D_8009B488);

INCLUDE_DATA("asm/dh2/nonmatchings/ui/text", D_8009B48C);

INCLUDE_DATA("asm/dh2/nonmatchings/ui/text", D_8009F164);

INCLUDE_DATA("asm/dh2/nonmatchings/ui/text", D_8009F72C);

INCLUDE_SDATA("asm/dh2/nonmatchings/ui/text", D_800B67A4);

INCLUDE_SDATA("asm/dh2/nonmatchings/ui/text", D_800B67AC);

INCLUDE_SDATA("asm/dh2/nonmatchings/ui/text", D_800B67B4);

INCLUDE_SDATA("asm/dh2/nonmatchings/ui/text", D_800B67BC);

INCLUDE_SDATA("asm/dh2/nonmatchings/ui/text", D_800B67C4);

extern SVECTOR D_800B6BB0;

void updateLogoCamera(void) {
    D_800B72C0.vx = -D_800B6BB0.vx;
    D_800B72C0.vy = -D_800B6BB0.vy;
    D_800B72C0.vz = -D_800B6BB0.vz;
    setViewRotation3(&D_800B6E90, &D_80169F78);
    ApplyMatrix(&D_80169F78, &D_800B72C0, &D_801C9980);
    func_80085EA0(&D_80169F78, &D_801C9980);
    SetRotMatrix(&D_80169F78);
    SetTransMatrix(&D_80169F78);
}

typedef struct {
    s16 x, y, w, h;
} Unk80075900_Rect;

void func_80075900(s32 top, s32 bottom) {
    Unk80075900_Rect r;
    DR_AREA *area = D_800B7140;

    r.w = 320;
    r.h = bottom - top;
    r.x = D_800B6C38;
    r.y = top + D_800B7110;
    SetDrawArea(area, &r);
    AddPrim(D_800B7018 + 0xF9, area++);
    D_800B7140 = area;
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
} Unk800BD768;

extern Unk800BD768 D_800BD768[8];
extern u16 D_8009B444[];

typedef struct {
    s16 unk0;
    s16 unk2;
    u8 pad4[6];
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
} Unk8007597C;

typedef struct {
    s16 x;
    s16 y;
    s16 val;
} Unk8007597C_Arg;

void func_800774D8(s32 level);
s32 drawBlackMesh(u8 *data, Unk8007597C_Arg *arg);

void logoFlyTask(void) {
    Unk8007597C *d = (Unk8007597C *)D_800B6DE0->vals;
    Unk8007597C_Arg arg;

    arg.x = 0x302;
    arg.y = 0x4C4;
    arg.val = d->unkC;
    if (d->unk10 < 0x1000) {
        d->unk10 += 0x199;
        func_800774D8(0x1000 - d->unk10);
    }
    if (d->unkC > 0) {
        d->unkC -= 0x400;
        drawBlackMesh(D_8009F72C, &arg);
    } else {
        D_800B6AF8 = 3;
        func_8007345C();
    }
}

extern SVECTOR D_800B67A4;
extern SVECTOR D_800B67AC;
extern SVECTOR D_800B67B4;
extern SVECTOR D_800B67BC;
extern CVECTOR D_800B67C4;

void logoFadeTask(void) {
    Unk8007597C *d = (Unk8007597C *)D_800B6DE0->vals;
    SVECTOR a = D_800B67A4;
    SVECTOR v = D_800B67AC;
    SVECTOR base = D_800B67B4;
    Unk8007597C_Arg arg;
    SVECTOR unused;
    SVECTOR e = D_800B67BC;

    D_800B6E90.vz = 0;
    D_800B6E90.vy = d->unk2;
    D_800B6E90.vx = 0;
    v.vz = -1000;
    v.vy = -40;
    v.vx = 0;
    transformPointView(&D_800B6E90, &v, &base, &D_800B6BB0);
    updateLogoCamera();
    arg.x = 0x302;
    arg.y = 0x4C4;
    arg.val = d->unkC;
    drawBlackMesh(D_8009F72C, &arg);
    d->unk10 -= 0x200;
    func_800774D8(0x1000 - d->unk10);
    if (d->unk10 < 0) {
        D_800B6AF8 = 2;
        D_800B6DE0->func = logoFlyTask;
    }
}

void func_80075BC0(void) {
    Unk8007597C *d = (Unk8007597C *)D_800B6DE0->vals;
    SVECTOR a = D_800B67A4;
    SVECTOR v = D_800B67AC;
    SVECTOR base = D_800B67B4;
    Unk8007597C_Arg arg;
    SVECTOR unused;
    SVECTOR e = D_800B67BC;
    CVECTOR col = D_800B67C4;
    s16 t;

    D_800B6E90.vz = 0;
    D_800B6E90.vy = d->unk2;
    D_800B6E90.vx = 0;
    t = d->unkA;
    v.vz = func_80072734(-1000, -1000, t);
    v.vy = func_80072734(-120, -40, t);
    v.vz = -2000;
    v.vy = -50;
    v.vx = 0;
    if (d->unkE != 0) {
        d->unkE--;
    } else if (d->unkA < 0x1000) {
        d->unkA += 0x40;
    }
    transformPointView(&D_800B6E90, &v, &base, &D_800B6BB0);
    updateLogoCamera();
    arg.x = 0x302;
    arg.y = 0x4C4;
    arg.val = d->unkC;
    drawBlackMesh(D_8009F72C, &arg);
    if (D_800B6AF8 == 1) {
        d->unk10 = 0x1000;
        D_800B6DE0->func = logoFadeTask;
    }
    if (d->unk10 != 0) {
        d->unk10 -= 0x3E;
        func_800774D8(0x1000 - d->unk10);
        if (d->unk10 < 0) {
            D_800B6DE0->func = logoFlyTask;
            return;
        }
        if (d->unk10 >= 0x7D) {
            func_80075900(0x60, 0xA8);
        }
    } else if (d->unkC >= 0xC80) {
        func_80075900(0x60, 0xA8);
    }
}

typedef struct {
    u8 pad0[0xA];
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
} Unk80075E28;

extern void func_80075BC0(void);

void logoInitTask(void) {
    Unk80075E28 *p = (Unk80075E28 *)D_800B6DE0->vals;
    SVECTOR pos = {100, 0, 0};

    p->unkC = 0x7210;
    p->unkA = 0;
    p->unkE = 10;
    p->unk10 = 0;
    createSwirl(&pos);
    createSwirl(&pos);
    createSwirl(&pos);
    D_800B6DE0->func = func_80075BC0;
}

INCLUDE_SDATA("asm/dh2/nonmatchings/ui/text", D_800B67D0);

INCLUDE_SDATA("asm/dh2/nonmatchings/ui/text", D_800B67D4);

INCLUDE_SDATA("asm/dh2/nonmatchings/ui/text", D_800B67D8);

void initTitleTextures(void) {
    u16 *clut = D_8009B444;
    s16 i;

    for (i = 0; i < 8; i++) {
        s16 u = (i & 7) << 5;
        s16 v = ((i >> 3) & 7) << 5;

        D_800BD768[i].u0 = u;
        D_800BD768[i].v0 = v;
        D_800BD768[i].u1 = u + 0x1F;
        D_800BD768[i].v1 = v;
        D_800BD768[i].u4 = u + 0x1F;
        D_800BD768[i].v4 = v;
        D_800BD768[i].u5 = u + 0x1F;
        D_800BD768[i].v5 = v;
        D_800BD768[i].u2 = u;
        D_800BD768[i].v2 = v | 0x1F;
        D_800BD768[i].u3 = u + 0x1F;
        D_800BD768[i].v3 = v | 0x1F;
        D_800BD768[i].tpage = GetTPage(0, 0, 0x280, 0);
        D_800BD768[i].tpage2 = GetTPage(0, 2, 0x280, 0);
        D_800BD768[i].tpage3 = GetTPage(0, 1, 0x280, 0);
        D_800BD768[i].clut = GetClut(0x2C0, *clut++);
    }
}

extern s32 D_800B73B0;

s16 initLetterMesh(Unk8007608C *m, s32 center) {
    s16 minx = 0x4000;
    s16 minz = 0x4000;
    s16 maxx = -0x4000;
    s16 maxz = -0x4000;
    s16 maxy = -0x4000;
    s16 miny = 0x4000;
    s32 n = m->nfaces;
    Unk8007608C_Face *f = m->faces;
    SVECTOR *verts;
    SVECTOR *v;
    s16 width;
    s32 s;
    s32 idx;
    s32 k;

    D_800B73B0 = n;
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
            f->unk12 = 0;
        } else {
            f->v[3] = (SVECTOR *)idx;
            f->unk12 = 1;
        }
        f->unk10 *= 60;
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

extern s8 D_801F9D8C[];

void initFont(void) {
    s16 i;

    for (i = 0; i < D_8009B48C[0]; i++) {
        D_801F9D8C[i] = (initLetterMesh(getPackEntry(D_8009B48C, i), -1) << 5) / 200;
    }
    i = 9;
    do {
        D_801F9D8C[i] = 30;
    } while (i--);
}

extern s16 D_800B67D8;
extern s16 D_800B67DA;
extern s16 D_800B67DC;
extern SVECTOR D_800B67E0;
extern s16 D_800B72B0;

s16 func_80076478(x, y, text, sx, sy, top, bottom)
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
    Unk8007608C *mesh;
    Unk8007608C_Face *f;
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

    rot = D_800B67E0;
    if (D_800B67DC == 0x800) {
        sy = (sy * 0xC00) >> 12;
    }
    sx = (sx * D_800B67DC) >> 12;
    D_800B67DC = 0x1000;
    if (D_800B72B0 != 0 && D_800B7370->unk1782 != 0) {
        D_800B67DA = 0;
        D_800B72B0 = 0;
        return;
    }
    k = 7;
    do {
        t = k * 0x249;
        grad[k][0] = func_80072734(bottom[0], top[0], t);
        grad[k][1] = func_80072734(bottom[1], top[1], t);
        grad[k][2] = func_80072734(bottom[2], top[2], t);
    } while (k-- != 0);
    w = 0;
    if (D_800B67DA == 0) {
        for (i = 0; text[i] != 0; i++) {
            d = text[i];
            if (d == ' ') {
                w += sx * 24;
            } else {
                if (d >= 0x20) {
                    if (d < 0x3A) {
                        w += (u8)D_801F9D8C[d - 0x30] * sx;
                    } else {
                        w += (u8)D_801F9D8C[d - 0x37] * sx;
                    }
                }
                w += 0x1000;
            }
        }
    }
    w >>= 12;
    D_801C9980.vx = x - (D_800B70E8 >> 1) - w / 2;
    D_800B67DA = 0;
    D_801C9980.vy = y - (D_800B71C8 >> 1);
    w = 0;
    D_801C9980.vz = 0x100;
    PushMatrix();
    func_800862A0(0x100);
    func_800863D0(D_800B70E8 >> 1, D_800B71C8 >> 1);
    scale.vx = (sx * 600) >> 12;
    scale.vy = (sy * 0x555) >> 12;
    scale.vz = 0x1000;
    func_80085EA0(&D_801F9644, &D_801C9980);
    setViewRotation3(&rot, &D_801F9644);
    ScaleMatrix(&D_801F9644, &scale);
    SetRotMatrix(&D_801F9644);
    D_800B6F30 = RotTransPers((SVECTOR *)&D_800B67D0, &xy, (s32 *)&D_800B7198, &D_800B7198);
    for (i = 0; text[i] != 0; i++) {
        c = text[i];
        if (c == ' ') {
            D_801F9644.t[0] = ((w + 0x800) >> 12) + D_801C9980.vx + (((u8)D_801F9D8C[0x20] * sx + 0x1000) >> 13);
            w += sx * 3 * 8;
            continue;
        }
        if (c < 0x20) {
            D_801F9644.t[1] -= dy = (sy * 0x50) >> 12;
            SetTransMatrix(&D_801F9644);
            D_801F9644.t[1] += dy;
            c += 0x32;
        } else {
            if (c < 0x3A) {
                c -= 0x30;
            } else {
                c -= 0x37;
            }
            D_801F9644.t[0] = ((w + 0x800) >> 12) + D_801C9980.vx + (((u8)D_801F9D8C[c] * sx + 0x1000) >> 13);
            SetTransMatrix(&D_801F9644);
            w += (u8)D_801F9D8C[c] * sx;
            w += 0x17A0;
        }
        mesh = getPackEntry(D_8009B48C, c);
        if ((u8 *)D_800B7140 - D_800B70A8 >= 0xD800 - mesh->nfaces * 36) {
            D_800B72B0 = 0;
            break;
        }
        k = (u16)mesh->nfaces;
        f = mesh->faces;
        while (k-- != 0) {
            if (f->unk12 != 0) {
                g3 = D_800B7140;
                D_800B6F30 = RotTransPers3(f->v[2], f->v[1], f->v[0], &g3->xy0, &g3->xy1, &g3->xy2, (s32 *)&D_800B6A90, &D_800B7198);
                if (D_800B6F30 < 0x20 || !(D_800B7198 & 0xFFFE0000)) {
                    *(u32 *)&g3->r0 = *(u32 *)grad[f->v[2]->pad];
                    *(u32 *)&g3->r1 = *(u32 *)grad[f->v[1]->pad];
                    *(u32 *)&g3->r2 = *(u32 *)grad[f->v[0]->pad];
                    SetPolyG3(g3);
                    if (D_800B72B0 != 0) {
                        SetSemiTrans(g3, 1);
                    }
                    z = D_800B67D8;
                    if ((u16)z > 0x400) {
                        TRAP();
                    }
                    AddPrim(D_800B7018 + z, g3++);
                    D_800B7140 = g3;
                }
            } else {
                p = D_800B7140;
                D_800B6F30 = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &p->xy0, &p->xy1, &p->xy3, &p->xy2, &D_800B6A90, &D_800B7198);
                if (D_800B6F30 < 0x20 || !(D_800B7198 & 0xFFFE0000)) {
                    *(u32 *)&p->r0 = *(u32 *)grad[f->v[3]->pad];
                    *(u32 *)&p->r1 = *(u32 *)grad[f->v[2]->pad];
                    *(u32 *)&p->r2 = *(u32 *)grad[f->v[0]->pad];
                    *(u32 *)&p->r3 = *(u32 *)grad[f->v[1]->pad];
                    SetPolyG4(p);
                    if (D_800B72B0 != 0) {
                        SetSemiTrans(p, 1);
                    }
                    z = D_800B67D8;
                    if ((u16)z > 0x400) {
                        TRAP();
                    }
                    AddPrim(D_800B7018 + z, p++);
                    D_800B7140 = p;
                }
            }
            f++;
        }
    }
    if (D_800B72B0 != 0) {
    
        ft = D_800B7140;
        D_800B72B0 = 0;
        SetPolyFT3(ft);
        ft->y0 = 0;
        ft->y1 = 0;
        ft->y2 = 0;
        ft->tpage = D_8015EB78[0].tpage0;
        AddPrim(D_800B7018 + D_800B67D8, ft++);
        D_800B7140 = ft;
    }
    PopMatrix();
    func_800862A0(D_800B71C0);
    D_800B67D8 = 1;
    func_800739F8();
    return w >> 12;
}

INCLUDE_SDATA("asm/dh2/nonmatchings/ui/text", D_800B67DC);

INCLUDE_SDATA("asm/dh2/nonmatchings/ui/text", D_800B67E0);

void drawTextSemi(s16 x, s16 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6) {
    D_800B72B0 = -1;
    func_80076478(x, y, text, a3, a4, a5, a6);
}

extern char D_80169FC0[];

void drawPaddedNumber(short x, short y, unsigned int value, int d, int a, u8 *b, u8 *c, short len) {
    short i, j;

    i = len - 1;
    if (len != 0) {
        do {
            D_80169FC0[i] = value % 10 + '0';
            value /= 10;
            j = i;
            i--;
        } while (j != 0);
    }
    D_80169FC0[len] = 0;
    func_80076478(x, y, D_80169FC0, d, a, b, c);
}

void func_80076EF4(x, y, value, d, a, b, c)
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
        D_80169FC0[i] = value % 10 + '0';
        value /= 10;
        j = i;
        i--;
    } while (j != 0);
    for (i = 0; i < 10; i++) {
        if (D_80169FC0[i] != '0') {
            func_80076478(x, y, &D_80169FC0[i], d, a, b, c);
            return;
        }
    }
    func_80076478(x, y, &D_80169FC0[9], d, a, b, c);
}

void drawPaddedNumberSemi(short x, short y, unsigned int value, int d, int a, u8 *b, u8 *c, short len) {
    D_800B72B0 = -1;
    drawPaddedNumber(x, y, value, d, a, b, c, len);
}

void drawNumberSemi(s16 x, s16 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6) {
    D_800B72B0 = -1;
    func_80076EF4(x, y, text, a3, a4, a5, a6);
}

typedef struct {
    SVECTOR *v[4];
    u16 unk10;
    u16 tri;
} Unk800770DC_Face;

typedef struct {
    u8 pad[0xC];
    u16 count;
    u8 padE[6];
    Unk800770DC_Face face[1];
} Unk800770DC_Model;

extern VECTOR D_80088AB8;

s32 drawBlackMesh(u8 *data, Unk8007597C_Arg *arg) {
    Unk800770DC_Model *m = (Unk800770DC_Model *)data;
    SVECTOR unused;
    SVECTOR rot = D_800B67E0;
    VECTOR scale = D_80088AB8;
    Unk800770DC_Face *f;
    s16 n;

    if (m == NULL) {
        return 0;
    }
    D_801C9980.vx = arg->x - 0xA0;
    D_801C9980.vy = arg->y - 0xB4;
    D_801C9980.vz = arg->val;
    PushMatrix();
    func_80085EA0(&D_801F9644, &D_801C9980);
    SetTransMatrix(&D_801F9644);
    setViewRotation3(&rot, &D_801F9644);
    ScaleMatrix(&D_801F9644, &scale);
    SetRotMatrix(&D_801F9644);
    f = m->face;
    n = m->count;
    while (n--) {
        if (f->tri != 0) {
            PackedF3 *p = D_800B7140;

            D_800B6F30 = RotTransPers3(f->v[2], f->v[1], f->v[0], &p->xy0, &p->xy1, &p->xy2, &D_800B6A90, &D_800B7198);
            if (!(D_800B7198 & ~0x1FFF)) {
                SetPolyF3(p);
                p->b0 = p->g0 = p->r0 = 0;
                AddPrim(D_800B7018, p);
                p++;
                D_800B7140 = p;
            }
        } else {
            PackedF4 *p = D_800B7140;

            D_800B6F30 = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &p->xy0, &p->xy1, &p->xy3, &p->xy2, &D_800B6A90, &D_800B7198);
            if (!(D_800B7198 & ~0x1FFF)) {
                SetPolyF4(p);
                p->b0 = p->g0 = p->r0 = 0;
                AddPrim(D_800B7018, p);
                p++;
                D_800B7140 = p;
            }
        }
        f++;
    }
    PopMatrix();
}

s32 func_80077398(Unk8002A35C *a, Unk8002A35C *b) {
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
    s16 x, y, z;
    u8 pad6[0x22];
    s16 unk28[16];
    s16 unk48[16];
    s16 unk68[16];
    s16 unk88[16];
    s16 unkA8;
    s16 unkAA;
    s16 unkAC[16];
    s16 unkCC[16];
    s16 unkEC[16];
    s16 unk10C[16];
    s16 unk12C;
    s16 unk12E;
    s16 unk130;
    s16 unk132;
    s16 unk134;
    s16 unk136;
} Unk80077BB0;

typedef struct {
    u8 pad0[0x132];
    s16 unk132;
} Unk80077424;

s32 func_80077424(SVECTOR *pos, Unk80077BB0 *d, s16 h) {
    s16 dist = func_80077398((Unk8002A35C *)pos, (Unk8002A35C *)d);
    s16 t = D_800982E4[(dist * 6 + 0x400) & 0xFFF];
    Unk80077424 *vals = (Unk80077424 *)D_800B6DE0->vals;

    if (dist > 200) {
        return -1;
    }
    if (t < 0) {
        t = 0;
    }
    pos->vy = d->y + ((vals->unk132 * h) >> 12);
    return 0;
}

extern u16 D_800BD78E;

void func_800774D8(s32 level) {
    TILE *t = D_800B7140;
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
    AddPrim(D_800B7018 + 1, t++);
    p = t;
    SetDrawMode(p, 1, 1, D_800BD78E, 0);
    AddPrim(D_800B7018 + 1, p);
    D_800B7140 = (void *)((u8 *)p + 12);
}

extern struct Task *func_80074950(void (*func)(void), s16 flags);
extern void func_800775BC(void);

extern s32 func_80077424(SVECTOR *pos, Unk80077BB0 *d, s16 phase);
extern u32 D_800BD90C;
extern u32 D_800BD930;
extern u16 D_800BD914;
extern u16 D_800BD918;
extern u32 D_800BD858;
extern u32 D_800BD878;
extern u16 D_800BD860;
extern u16 D_800BD864;
int abs(int);

void func_800775BC(void) {
    Unk80077BB0 *d = (Unk80077BB0 *)D_800B6DE0->vals;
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

    if ((u8 *)D_800B7140 - D_800B70A8 <= 0xD25F) {
        k = 0;
        row = 5;
        func_800862A0(D_800B71C0 = d->unk136);
        prim = D_800B7140;
        PushMatrix();
        SetRotMatrix(&D_80169F78);
        SetTransMatrix(&D_80169F78);
        do {
            col = 5;
            do {
                n = (k + 1) & 0xF;
                k = n;
                if (d->unk88[n] != -1) {
                    a = d->unk10C[n];
                    ox = (D_800982E4[a] * 15) >> 10;
                    oz = (D_800982E4[(a + 0x400) & 0xFFF] * 15) >> 10;
                    cx = row - 3;
                    pos.vx = ox + (cx * 16 + d->x);
                    cz = col - 3;
                    pos.vz = oz + (cz * 16 + d->z);
                    if ((s16)func_80077424(&pos, d, d->unk88[n]) == 0) {
                        pos.vx = ox + (cx * d->unk130 + d->x);
                        pos.vz = oz + (cz * d->unk130 + d->z);
                        D_800B6F30 = RotTransPers(&pos, (s32 *)sxy, &D_800B6A90, &D_800B7198);
                        if (D_800B6F30 >= 8) {
                            a = d->unk48[n];
                            func_80072734(0x10, 0x20, d->unk88[n]);
                            size = func_80072734(0x18, 0x38, d->unk88[n]) * D_800B71C0 / D_800B6F30;
                            sn = (D_800982E4[a & 0xFFF] * size) >> 12;
                            cs = (D_800982E4[(a + 0x400) & 0xFFF] * size) >> 12;
                            prim->y0 = sn + sxy[1];
                            prim->y1 = cs + sxy[1];
                            prim->y2 = sxy[1] - cs;
                            prim->y3 = sxy[1] - sn;
                            prim->x0 = sxy[0] - cs;
                            prim->x1 = sn + sxy[0];
                            prim->x2 = sxy[0] - sn;
                            prim->x3 = cs + sxy[0];
                            if (D_800B6F30 >= 0x20 && !(D_800B7198 & 0xFFFE0000)) {
                                SetPolyFT4(prim);
                                SetShadeTex(prim, 0);
                                ph = d->unk88[n];
                                m = (D_800982E4[d->unkAC[n]] * 0xFF) >> 12;
                                if (ph < 0x100) {
                                    c = func_80072734(0, m, ph * 16);
                                } else {
                                    c = func_80072734(m, 0, ph);
                                }
                                if (c > 0) {
                                    *(u32 *)&prim->u0 = D_800BD90C;
                                    *(u32 *)&prim->u1 = D_800BD930;
                                    *(u16 *)&prim->u2 = D_800BD914;
                                    *(u16 *)&prim->u3 = D_800BD918;
                                    SetSemiTrans(prim, 1);
                                    prim->r0 = c;
                                    prim->g0 = c;
                                    prim->b0 = c;
                                } else {
                                    *(u32 *)&prim->u0 = D_800BD858;
                                    *(u32 *)&prim->u1 = D_800BD878;
                                    c = abs(c) / 2;
                                    *(u16 *)&prim->u2 = D_800BD860;
                                    *(u16 *)&prim->u3 = D_800BD864;
                                    SetSemiTrans(prim, 1);
                                    prim->r0 = c;
                                    prim->g0 = c;
                                    prim->b0 = c;
                                }
                                if ((D_800B6F30 >> 6) > 0xFA) {
                                    TRAP();
                                }
                                AddPrim(D_800B7018 + (D_800B6F30 >> 6), prim++);
                            }
                        }
                    }
                }
            } while (col-- != 0);
        } while (row-- != 0);
        i = 15;
        do {
            d->unk10C[i] = (d->unk10C[i] + 0x30) & 0xFFF;
            d->unk48[i] = (d->unk48[i] + d->unk68[i]) & 0xFFF;
            if (d->unk88[i] != -1) {
                d->unk88[i] += 0x82;
            }
            if (d->unk88[i] > 0x1000) {
                d->unk88[i] = 0;
            }
        } while (i-- != 0);
        D_800B7140 = prim;
        PopMatrix();
        d->unk130 = 0xAA;
        d->unk132 = func_80072734(-100, 400, d->unkA8);
        if (d->unkA8 < 0xFFF) {
            d->unkA8 += 0x10;
        }
        if (D_800B6AF8 == 0) {
            return;
        }
    }
    func_8007345C();
}

void createSwirl(SVECTOR *pos) {
    struct Task *t = func_80074950(func_800775BC, 5);
    Unk80077BB0 *d;
    s16 i;

    if (t != NULL) {
        d = (Unk80077BB0 *)t->vals;
        d->x = pos->vx;
        d->y = pos->vy;
        d->z = pos->vz;
        i = 15;
        do {
            func_800754C8(0x1000);
            d->unk28[i] = func_800754C8(0x1000);
            d->unk12C = 0;
            d->unk12E = 32;
        } while (i--);
        i = 15;
        do {
            d->unk48[i] = func_800754C8(0x1000);
            d->unkAC[i] = func_800754C8(0x1000);
            d->unk10C[i] = func_800754C8(0x1000);
            d->unk68[i] = func_800754C8(0x80) - 0x40;
            d->unk88[i] = func_800754C8(0x1000);
        } while (i--);
        d->unkA8 = 0;
        d->unkAA = 30;
        d->unk130 = 16;
        d->unk132 = 128;
        d->unk134 = 30;
        d->unk136 = 0x200;
    }
}

s32 func_80077CE0(s32 *buf, u32 size) {
    s32 sum = 0;
    s32 n = size >> 2;

    while (n-- != 0) {
        sum += buf[n];
    }
    return sum;
}
