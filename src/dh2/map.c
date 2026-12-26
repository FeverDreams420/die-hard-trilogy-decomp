#include "common.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "psyq/libspu.h"
#include "task.h"
#include "dh2/dh2.h"
#include "dh2/frame.h"
#include "dh2/map.h"
#include "dh2/psyq.h"
#include "dh2/vec.h"

MATRIX *setViewRotation(SVECTOR *r, MATRIX *m);
s32 stepTowards(s32 value, s32 target, s32 step);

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
    s16 unk12;
    s16 unk14;
} Unk800B6F00;

extern void (*volatile D_800B7350)(void);

typedef struct {
    u8 pad0[0x38];
    SVECTOR unk38;
} Unk800B7398;

typedef struct {
    SVECTOR v[16];
    u8 pad80[0x80];
    u32 len;
    s32 unk104;
    s16 unk108[16];
    u8 pad128[0x84];
} Unk800462F0_Mesh;

INCLUDE_RODATA("asm/dh2/nonmatchings/map", D_80087F7C);

INCLUDE_RODATA("asm/dh2/nonmatchings/map", D_80087F80);

INCLUDE_SDATA("asm/dh2/nonmatchings/map", D_800B61E4);

s32 D_800B61F0 = 0;

INCLUDE_SDATA("asm/dh2/nonmatchings/map", D_800B61F4);

typedef struct {
    s16 unk0;
    s16 unk2;
    s32 unk4;
    void (*unk8)(void);
    s16 unkC;
    s16 unkE;
} PathNode;

extern PathNode D_8009348C[];

PathNode *D_800B61FC = D_8009348C;

INCLUDE_SDATA("asm/dh2/nonmatchings/map", D_800B6200);

INCLUDE_SDATA("asm/dh2/nonmatchings/map", D_800B6214);

typedef struct {
    char text[32];
    u8 r, g, b, pad;
    u8 r2, g2, b2, pad2;
    s16 unk28;
    s16 unk2A;
} CreditLine;

/* s16 here, s32 in dh2.c: the calls differ. */
s16 func_80072734(s16 a, s16 b, s32 t);
extern s16 func_80076478(s32 x, s32 y, const char *text, s32 a3, s32 a4, u8 *c0, u8 *c1);

void func_8001E470(const CreditLine *lines, s16 t) {
    u8 c0[8];
    u8 c1[8];
    s16 y = 0x32;
    s16 i;
    const CreditLine *l;
    s16 sx;
    s16 sy;
    s16 v;
    s32 f;

    for (i = 0; lines[i].text[0] != 0; i++) {
        l = &lines[i];
        sx = l->unk28;
        sy = l->unk2A;
        v = i * 1096 - t * 20;
        if (v < -0x400) {
            v = -0x400;
        }
        if (v > 0xC00) {
            v = 0xC00;
        }
        f = D_800982E4[v & 0xFFC];
        f += 0x1000;
        f >>= 1;
        c0[0] = func_80072734(l->r, 0xFF, f);
        c0[1] = func_80072734(l->g, 0xFF, f);
        c0[2] = func_80072734(l->b, 0xFF, f);
        v = (i + 1) * 1096 - t * 20;
        if (v < -0x400) {
            v = -0x400;
        }
        if (v > 0xC00) {
            v = 0xC00;
        }
        f = D_800982E4[v & 0xFFC];
        f += 0x1000;
        f >>= 1;
        c1[0] = func_80072734(l->r2, 0xFF, f);
        c1[1] = func_80072734(l->g2, 0xC0, f);
        c1[2] = func_80072734(l->b2, 0x40, f);
        func_80076478(0xA0, y, l->text, sx, sy, c0, c1);
        sy = lines[i + 1].unk2A;
        y += sy * 15 >> 9;
    }
}

extern CreditLine D_80089568[];

extern CreditLine D_8008969C[];

extern RECT D_800B61E4;
void func_8001E470(const CreditLine *lines, s16 t);
void func_80071FDC(void);
void func_800720E4(void);

void func_8001E6EC(void) {
    RECT r = D_800B61E4;

    if (D_800B6DE0->args[0] == 0) {
        func_8001E470(D_80089568, D_800B6DE0->args[1]);
    } else if (D_800B6DE0->args[0] == 1) {
        func_8001E470(D_8008969C, D_800B6DE0->args[1]);
    } else if (D_800B6DE0->args[1] >= 6) {
        ClearImage(&r, 0, 0, 0);
        func_80071FDC();
        if (D_800B6DE0->func == D_800B7350) {
            TRAP();
        } else {
            D_800B6DE0->func = func_800720E4;
        }
    }
    D_800B6DE0->args[1] = stepTowards(D_800B6DE0->args[1], 0xF0, 1);
    if (D_800B6DE0->args[1] == 0xF0) {
        D_800B6DE0->args[1] = 0;
        D_800B6DE0->args[0]++;
    }
}

void func_8001E834(void) {
}

void func_8001E83C(void) {
}

void func_8006C638(s32 arg0, s32 arg1);

void func_8001E844(void) {
    if (++D_800B6DE0->args[0] > 330) {
        func_8006C638(0, 0);
    }
}

typedef struct {
    u8 maps[8][0x2F0];
    s16 unk1780;
    u8 pad1782[2];
    s16 unk1784;
    s16 unk1786;
    s16 unk1788;
    s16 unk178A;
    s16 unk178C;
    s16 unk178E;
} Unk800B7370;

void func_80066474(void);
void func_80070C98(void);
void func_8003D6D4(void);
void func_80025E38(void);
void func_80031B9C(void);
void func_80023AC0(void);
extern s16 D_800B6FD8;
extern s16 D_800B63DC;
extern s16 D_800B6E68;
extern s16 D_800B6D38;
extern u16 D_800B6C30;
extern s16 D_800B6C68;
extern s16 D_800B7030;
extern Unk800B7370 *D_800B7370;
extern Unk800B6F00 *D_800B6F00;
extern s16 D_800B6CE0;
extern s32 D_800B6D08;
extern s32 D_800B6A6C;
extern s32 D_800B6C48;
extern u8 D_800B71D0;
extern s16 D_800B72A0;
extern s16 D_800B6AD8;
extern s16 D_800B7238;
extern s16 D_800B7250;
extern s16 D_800B6E48;
extern s16 D_800B7260;
extern s16 D_800B73A0;
extern s16 D_800B67DE;
extern s16 D_800B7110;
extern s16 D_800B70C8;

void func_8001E890(void) {
    SVECTOR unused;

    D_800B6FD8 = 0;
    D_800B63DC = 0;
    SsUtReverbOff();
    func_80066474();
    SetFogFar(0x10400, 0xFF);
    D_800B6E68 = 0;
    D_800B6D38 = 0;
    D_800B6C30 = 0;
    D_800B6C68 = 0;
    D_800B7030 = 0;
    D_800B7370 = (Unk800B7370 *)0x80011000;
    func_80070C98();
    D_800B6F00 = (Unk800B6F00 *)&D_800B7370->maps[D_800B7370->unk1780][0x2B0];
    func_8003D6D4();
    D_800B6AA0 = 2;
    D_800B6CE0 = 0;
    D_800B6CC8 = 0;
    D_800B6D08 = 0;
    D_800B6A6C = 0;
    D_800B6C48 = 0;
    D_800B71D0 = 0;
    func_80025E38();
    SetGraphDebug(0);
    D_800B72A0 = 0;
    D_800B6AD8 = 0;
    D_800B7238 = 2;
    D_800B7250 = 1;
    D_800B7350 = (void (*)(void))-1;
    func_80031B9C();
    D_800B6E48 = -1;
    D_800B7430 = D_800B7260;
    D_800B70C8 = D_800B7370->maps[D_800B7370->unk1780][0xF];
    D_800B73A0 = 2;
    D_800B67DE = 0;
    D_800B7110 = 0;
    if (D_800B6DE0->func == D_800B7350) {
        TRAP();
    } else {
        D_800B6DE0->func = func_80023AC0;
    }
}

s32 func_8001EA74(void) {
    return 0x39;
}

s32 func_8001EA7C(void) {
    return 0xB1;
}

extern void func_8007FD1C(void);
extern void func_8007FFB4(void);
extern long SetRCnt(unsigned long spec, unsigned short target, long mode);
extern long StartRCnt(unsigned long spec);
extern long ResetRCnt(unsigned long spec);
extern long D_800B6ED0;
long func_80024314();

void func_8001EA84(void) {
    if (D_800B63DC == 0) {
        func_8007FD1C();
        D_800B6ED0 = OpenEvent(0xF2000003, 2, 0x1000, func_80024314);
        EnableEvent(D_800B6ED0);
        SetRCnt(0xF2000003, 1, 0x1000);
        StartRCnt(0xF2000003);
        ResetRCnt(0xF2000003);
        func_8007FFB4();
        D_800B6CC8 = 0;
        D_800B639E = 1;
        D_800B63DC = -1;
    }
}

extern long DisableEvent(long event);

void func_8001EB30(void) {
    if (D_800B63DC != 0) {
        func_8007FD1C();
        CloseEvent(D_800B6ED0);
        DisableEvent(D_800B6ED0);
        func_8007FFB4();
        D_800B63DC = 0;
    }
}

extern SVECTOR D_800B6F28;
extern SVECTOR D_800B6F50;
extern s16 D_800B70D0;

void func_8001EB8C(void) {
    SetFogNear(0x7D00, 0x100);
    SetRotMatrix(&D_80169F78);
    SetTransMatrix(&D_80169F78);
    D_800B70D0 = 0;
    D_800B6F28.vx = D_800B6E90.vx;
    D_800B6F28.vy = D_800B6E90.vy;
    D_800B6F28.vz = D_800B6E90.vz;
    D_800B6F50.vx = D_800B6E00.vx;
    D_800B6F50.vy = D_800B6E00.vy;
    D_800B6F50.vz = D_800B6E00.vz;
}

void func_8001ED90();

void func_8001EC38(void) {
    SVECTOR rot;
    SVECTOR pos;

    rot.vx = D_800B6E90.vx;
    rot.vy = D_800B6E90.vy;
    rot.vz = D_800B6E90.vz;
    pos.vx = D_800B6E00.vx;
    pos.vy = D_800B6E00.vy;
    pos.vz = D_800B6E00.vz;
    D_800B6E90.vx = D_800B6F28.vx;
    D_800B6E90.vy = D_800B6F28.vy;
    D_800B6E90.vz = D_800B6F28.vz;
    D_800B6E00.vx = D_800B6F50.vx;
    D_800B6E00.vy = D_800B6F50.vy;
    D_800B6E00.vz = D_800B6F50.vz;
    func_8001ED90();
    D_800B6E90.vx = rot.vx;
    D_800B6E90.vy = rot.vy;
    D_800B6E90.vz = rot.vz;
    D_800B6E00.vx = pos.vx;
    D_800B6E00.vy = pos.vy;
    D_800B6E00.vz = pos.vz;
}

void func_8001ED4C(void) {
    SetRotMatrix(&D_80169F78);
    SetTransMatrix(&D_80169F78);
    D_800B70D0 = 1;
}

typedef struct {
    u8 pad0[0x12];
    u16 flags;
} MapObj;

typedef struct {
    MapObj *objs;
    u8 pad4[8];
} MapCell;

typedef struct {
    s16 unk0;
    u16 x;
    u16 y;
    u16 w;
    u16 h;
    u8 padA[0xE];
    MapCell *cells;
} MapGrid;

extern MapGrid D_800BD62C;
extern void (*D_80093A58[])(MapObj *o);
extern u8 *D_800B6B90;
extern u8 *D_800B6B28;

typedef struct {
    s16 ang;
    s16 dx;
    s16 dz;
} RingCell;

typedef void (*MapObjFunc)(MapObj *o);

extern RingCell D_80089804[];
extern s16 D_80092AD4[][32];
extern s16 D_8009357C[];
extern s16 D_800897F4[];
extern u16 D_800897A4[];
extern MapObjFunc D_80093B80[];
extern MapObjFunc D_80093C3C[];
extern MapObjFunc D_80093CF4[];
extern s32 D_800B6FC8;
extern s32 func_80080004(void);
extern void func_80080014(s32 sp);

#define DRAW_CELL(cx, cz, tbl)                                    \
    if ((cx) < D_800BD62C.w && (cz) < D_800BD62C.h) {             \
        row = D_800BD62C.cells + D_800BD62C.w * (cz);             \
        row += (cx);                                              \
        o = row->objs;                                            \
        if (o != NULL) {                                          \
            do {                                                  \
                (tbl)[o->flags & 0x3F](o);                        \
            } while (!((o++)->flags & 0x80));                     \
        }                                                         \
    }

void func_8001ED90(void) {
    MapObjFunc *near;
    MapObjFunc *far;
    s16 rings;
    u16 x;
    u16 z;
    u16 cx;
    u16 cz;
    s16 lo;
    s16 hi;
    s16 k;
    s16 ring;
    s16 a;
    MapCell *row;
    MapObj *o;

    if (D_800B6B90 - D_800B6B28 > 0x14EFF) {
        return;
    }
    D_800B6FC8 = func_80080004();
    func_80080014(0x1F800350);
    SetFogNear(0x7D00, 0x100);
    if (D_800B7430 == 7) {
        rings = 31;
        near = D_80093B80;
        far = D_80093C3C;
    } else if (D_8009357C[D_800B7430] != 0) {
        rings = D_800897F4[D_800B7430];
        near = D_80093B80;
        far = D_80093C3C;
    } else {
        rings = 25;
        near = D_80093CF4;
        far = D_80093A58;
    }
    SetRotMatrix(&D_80169F78);
    SetTransMatrix(&D_80169F78);
    x = D_800BD62C.x + (D_800B6E00.vx >> 9);
    z = D_800BD62C.y + (D_800B6E00.vz >> 9);
    DRAW_CELL(x, z, near);

    a = D_800B6E90.vy & 0xFFF;
    lo = a - 0x708;
    hi = a + 0x708;
    if (lo < 0) {
        lo += 0x1000;
        hi += 0x1000;
    }
    k = D_80092AD4[0][lo / 128];
    while (D_80089804[k].ang < lo) {
        k++;
    }
    while (D_80089804[k].ang <= hi) {
        if (D_800B6B90 - D_800B6B28 > 0x14EFF) {
            func_80080014(D_800B6FC8);
            return;
        }
        cx = x + D_80089804[k].dx;
        cz = z + D_80089804[k++].dz;
        DRAW_CELL(cx, cz, near);
    }

    a = D_800B6E90.vy & 0xFFF;
    lo = a - 0x37A;
    hi = a + 0x37A;
    if (lo < 0) {
        lo += 0x1000;
        hi += 0x1000;
    }
    k = D_80092AD4[1][lo / 128];
    while (D_80089804[k].ang < lo) {
        k++;
    }
    while (D_80089804[k].ang <= hi) {
        if (D_800B6B90 - D_800B6B28 > 0x14EFF) {
            func_80080014(D_800B6FC8);
            return;
        }
        cx = x + D_80089804[k].dx;
        cz = z + D_80089804[k++].dz;
        DRAW_CELL(cx, cz, near);
    }

    for (ring = 2; ring < rings; ring++) {
        a = D_800B6E90.vy & 0xFFF;
        hi = a + D_800897A4[ring];
        lo = a - D_800897A4[ring];
        if (lo < 0) {
            lo += 0x1000;
            hi += 0x1000;
        }
        k = D_80092AD4[ring][lo / 128];
        while (D_80089804[k].ang < lo) {
            k++;
        }
        while (D_80089804[k].ang <= hi) {
            if (D_800B6B90 - D_800B6B28 > 0x14EFF) {
                func_80080014(D_800B6FC8);
                return;
            }
            cx = x + D_80089804[k].dx;
            cz = z + D_80089804[k++].dz;
            DRAW_CELL(cx, cz, far);
        }
    }
    func_80080014(D_800B6FC8);
}

void func_8001F744(void) {
    s16 i;
    s16 j;
    u16 x;
    u16 y;
    u16 cx;
    u16 cy;
    MapCell *row;
    MapObj *o;

    SetRotMatrix(&D_80169F78);
    SetTransMatrix(&D_80169F78);
    x = D_800BD62C.x + ((D_800B6E00.vx + 0x100) >> 9);
    y = D_800BD62C.y + ((D_800B6E00.vz + 0x100) >> 9);
    for (i = -12; i < 12; i++) {
        if (D_800B6B90 - D_800B6B28 > 0x13AFF) {
            return;
        }
        for (j = -8; j < 8; j++) {
            cx = x + i;
            cy = y + j;
            if (cx < D_800BD62C.w && cy < D_800BD62C.h) {
                row = D_800BD62C.cells + D_800BD62C.w * cy;
                row += cx;
                o = row->objs;
                if (o != NULL) {
                    do {
                        D_80093A58[o->flags & 0x3F](o);
                    } while (!((o++)->flags & 0x80));
                }
            }
        }
    }
}

extern Unk8002A35C D_800B67D0;
extern VECTOR D_801F6C7C;
extern s16 D_800B6F58;
extern MATRIX *rotMatrixYZX(SVECTOR *r, MATRIX *m);
s32 func_80025B40(s32 x);
void func_80048E64(void);
extern SVECTOR D_800B72C0;

typedef struct Unk8001F90C_Part {
    u8 pad0[0x14];
    void (*func)(struct Unk8001F90C_Part *part);
    u8 pad18[4];
} Unk8001F90C_Part;

typedef struct {
    u8 pad0[8];
    Unk8001F90C_Part parts[1];
} Unk8001F90C;

s16 func_8001F90C(void *p, SVECTOR *pos, SVECTOR *ang, s32 flag) {
    u8 unused[8];
    s32 dx;
    s32 dz;

    if (p == NULL) {
        return 2;
    }
    dx = pos->vx - D_800B6E00.vx;
    dz = pos->vz - D_800B6E00.vz;
    if (dx < -0x7FFF || dx > 0x7FFF) {
        return 3;
    }
    if (dz < -0x7FFF || dz > 0x7FFF) {
        return 3;
    }
    D_800B72C0.vx = dx;
    D_800B72C0.vy = pos->vy - D_800B6E00.vy;
    D_800B72C0.vz = dz;
    PushMatrix();
    ApplyMatrix(&D_80169F78, &D_800B72C0, &D_801C9980);
    rotMatrixYZX(ang, &D_801F9644);
    MulMatrix2(&D_80169F78, &D_801F9644);
    SetRotMatrix(&D_801F9644);
    func_80085EA0(&D_801F9644, &D_801C9980);
    SetTransMatrix(&D_801F9644);
    RotTrans((SVECTOR *)&D_800B67D0, &D_801F6C7C, &D_800B6A90);
    if (D_801F6C7C.vz < -0x1000) {
        PopMatrix();
        return 1;
    }
    if (D_801F6C7C.vz > 0x7FFF) {
        PopMatrix();
        return 3;
    }
    if (func_80025B40(D_801F6C7C.vx) > D_801F6C7C.vz * 2) {
        PopMatrix();
        return 2;
    }
    if ((s16)flag) {
        func_80048E64();
    }
    D_800B6F58 = D_801F6C7C.vz >> 2;
    if (D_800B6F58 < 0) {
        D_800B6F58 = 0;
    }
    if (D_800B6B90 - D_800B6B28 <= 0x1599F) {
        p = ((Unk8001F90C *)p)->parts;
        while (((Unk8001F90C_Part *)p)->func != NULL) {
            ((Unk8001F90C_Part *)p)->func(p);
            p = (Unk8001F90C_Part *)p + 1;
        }
    }
    PopMatrix();
    return 6;
}

s32 func_8001FB8C(void *p, SVECTOR *pos, SVECTOR *ang, s16 flag) {
    u8 unused[8];
    s32 dx = pos->vx - D_800B6E00.vx;
    s32 dz = pos->vz - D_800B6E00.vz;

    if (dx < -0x7FFF || dx > 0x7FFF) {
        return 3;
    }
    if (dz < -0x7FFF || dz > 0x7FFF) {
        return 3;
    }
    D_800B72C0.vx = dx;
    D_800B72C0.vy = pos->vy - D_800B6E00.vy;
    D_800B72C0.vz = dz;
    PushMatrix();
    ApplyMatrix(&D_80169F78, &D_800B72C0, &D_801C9980);
    rotMatrixYZX(ang, &D_801F9644);
    MulMatrix2(&D_80169F78, &D_801F9644);
    SetRotMatrix(&D_801F9644);
    func_80085EA0(&D_801F9644, &D_801C9980);
    SetTransMatrix(&D_801F9644);
    RotTrans((SVECTOR *)&D_800B67D0, &D_801F6C7C, &D_800B6A90);
    if (D_801F6C7C.vz < -0x1000) {
        PopMatrix();
        return 1;
    }
    if (D_801F6C7C.vz > 0x4000) {
        PopMatrix();
        return 3;
    }
    if (func_80025B40(D_801F6C7C.vx) > D_801F6C7C.vz * 2) {
        PopMatrix();
        return 2;
    }
    if (flag) {
        func_80048E64();
    }
    D_800B6F58 = D_801F6C7C.vz >> 2;
    if (D_800B6F58 < 0) {
        D_800B6F58 = 0;
    }
    PopMatrix();
    return 6;
}

typedef struct {
    SVECTOR *v[4];
    u16 tex;
    u16 pad12;
    void (*draw)(void *p);
    s32 unk18;
} Unk80020030_Prim;

s32 func_8001FD90(Unk80020030_Prim *p, SVECTOR *pos, SVECTOR *ang, s16 flag) {
    u8 unused[8];
    s32 dx = pos->vx - D_800B6E00.vx;
    s32 dz = pos->vz - D_800B6E00.vz;

    if (dx < -0x7FFF || dx > 0x7FFF) {
        return 3;
    }
    if (dz < -0x7FFF || dz > 0x7FFF) {
        return 3;
    }
    D_800B72C0.vx = dx;
    D_800B72C0.vy = pos->vy - D_800B6E00.vy;
    D_800B72C0.vz = dz;
    PushMatrix();
    ApplyMatrix(&D_80169F78, &D_800B72C0, &D_801C9980);
    rotMatrixYZX(ang, &D_801F9644);
    D_801F9644.m[1][0] = 0;
    D_801F9644.m[1][1] = 0;
    D_801F9644.m[1][2] = 0;
    D_801F9644.m[0][1] = D_800982E4[(-ang->vy + 0x400) & 0xFFF] * 2;
    D_801F9644.m[2][1] = D_800982E4[(-ang->vy + 0x800) & 0xFFF] * 2;
    MulMatrix2(&D_80169F78, &D_801F9644);
    SetRotMatrix(&D_801F9644);
    func_80085EA0(&D_801F9644, &D_801C9980);
    SetTransMatrix(&D_801F9644);
    RotTrans((SVECTOR *)&D_800B67D0, &D_801F6C7C, &D_800B6A90);
    if (D_801F6C7C.vz < -0x1000) {
        PopMatrix();
        return 1;
    }
    if (D_801F6C7C.vz > 0x4000) {
        PopMatrix();
        return 3;
    }
    if (func_80025B40(D_801F6C7C.vx) > D_801F6C7C.vz * 2) {
        return 2;
    }
    if (flag) {
        func_80048E64();
    }
    D_800B6F58 = D_801F6C7C.vz >> 2;
    if (D_800B6F58 < 0) {
        D_800B6F58 = 0;
    }
    p = (Unk80020030_Prim *)((u8 *)p + 8);
    while (p->draw != NULL) {
        p->draw(p);
        p++;
    }
    PopMatrix();
    return 6;
}

extern VECTOR D_80087F80;
extern s32 D_800B63A8;
extern s32 D_800B6F30;
extern void func_80030E08(Unk80020030_Prim *p);

s32 func_80020030(Unk80020030_Prim *p, SVECTOR *pos, SVECTOR *ang) {
    s16 sxy[2];
    VECTOR scale = D_80087F80;
    MATRIX m;
    SVECTOR rot;

    if ((u8 *)D_800B7140 - D_800B70A8 > 0xD66F) {
        return 0;
    }
    PushMatrix();
    D_800B72C0.vx = pos->vx - D_800B6E00.vx;
    D_800B72C0.vy = pos->vy - D_800B6E00.vy;
    D_800B72C0.vz = pos->vz - D_800B6E00.vz;
    ApplyMatrix(&D_80169F78, &D_800B72C0, &D_801C9980);
    rot.vx = 0;
    rot.vz = 0;
    rot.vy = D_800B63A8 * 300;
    rotMatrixYZX(ang, &m);
    MulMatrix2(&D_80169F78, &m);
    setViewRotation(&rot, &D_801F9644);
    MulMatrix2(&m, &D_801F9644);
    ScaleMatrix(&D_801F9644, &scale);
    SetRotMatrix(&D_801F9644);
    func_80085EA0(&D_801F9644, &D_801C9980);
    SetTransMatrix(&D_801F9644);
    D_800B6F30 = RotTransPers((SVECTOR *)&D_800B67D0, (s32 *)sxy, &D_800B6A90, &D_800B7198);
    if ((D_800B7198 & ~0x1FFF) || D_800B6F30 < 0x20 || D_800B6F30 >= 0x1771) {
        PopMatrix();
        return -1;
    }
    p = (Unk80020030_Prim *)((u8 *)p + 8);
    while (p->draw != NULL) {
        func_80030E08(p);
        p++;
    }
    PopMatrix();
    return 0;
}

extern s32 D_800B61F0;
extern s32 *D_800B71F0;
u32 getPackEntrySize(void *data, s16 i);
s32 getPackEntryUnused0(void *data, s16 i);
void *getPackEntry(void *data, s16 i);
s32 *func_80031FBC(void *src, s32 *dst, s32 size);
void func_80031FB4();
void func_80031F90();

s32 func_80020278(void *bank, s16 n) {
    s16 i;
    s16 same;
    u32 size;
    s32 *a;
    s32 *b;
    s32 *p;

    for (i = 0; i < n; i++) {
        if (getPackEntrySize(bank, i) == getPackEntrySize(bank, n) && getPackEntryUnused0(bank, i) == getPackEntryUnused0(bank, n)) {
            size = getPackEntrySize(bank, n) & 0xFFFC;
            if (size != 0) {
                a = getPackEntry(bank, n);
                b = getPackEntry(bank, i);
                same = -1;
                for (size -= 4; size != 0; size -= 4) {
                    if (*a != *b) {
                        same = 0;
                        break;
                    }
                    a++;
                    b++;
                }
                if (same) {
                    return D_801F9A5C[i];
                }
            }
        }
    }
    D_800B61F0++;
    p = D_800B71F0;
    D_800B71F0 = func_80031FBC(getPackEntry(bank, n), p, getPackEntryUnused0(bank, n));
    func_80031FB4(p);
    func_80031F90(p);
    return (s32)p;
}

s32 func_80024F60(s32 size);
s32 func_80020278(void *, s16);

typedef struct {
    s16 unk0;
    s16 unk2;
    s32 unk4;
    void *unk8;
} Unk80020444;

void func_80020444(void) {
    Unk80020444 *p = (Unk80020444 *)D_800B6DE0->vals;
    s16 n = 0;

    do {
        if (getPackEntrySize(p->unk8, p->unk2) < 8) {
            D_801F9A5C[p->unk2] = 0;
        } else {
            n++;
            D_801F9A5C[p->unk2] = func_80020278(p->unk8, p->unk2);
        }
        if (++p->unk2 == *(s32 *)p->unk8) {
            D_800B71F0 = (s32 *)func_80024F60((s32)D_800B71F0);
            if (D_800B6DE0->func == D_800B7350) {
                TRAP();
            } else {
                D_800B6DE0->func = D_800B6DE0->saved;
                return;
            }
        }
    } while (n < 20);
}

extern u8 D_801F9664[];
extern Unk800B7398 *D_800B7398;
void func_80020444(void);

typedef struct {
    s16 unk0;
    s16 unk2;
    s32 unk4;
    s32 unk8;
} Unk80020560;

void func_80020560(s32 arg0) {
    Unk80020560 *p = (Unk80020560 *)D_800B6DE0->vals;
    s16 i;

    D_800B7398 = (Unk800B7398 *)func_80024F60((s32)D_801F9664);
    D_800B71F0 = (s32 *)func_80024F60((s32)D_800B71F0);
    i = 99;
    do {
        D_801F9A5C[i] = 0;
    } while (i--);
    p->unk2 = 0;
    p->unk8 = arg0;
    D_800B6DE0->saved = D_800B6DE0->func;
    if (D_800B6DE0->func == D_800B7350) {
        TRAP();
    } else {
        D_800B6DE0->func = func_80020444;
    }
}

extern SVECTOR D_800B6C28;
void updateLogoCamera(void);

void func_80020634(void) {
    D_800B6E00.vx = 0;
    D_800B6E00.vy = 0;
    D_800B6E00.vz = 0;
    D_800B6C28.vx = 0;
    D_800B6C28.vy = 0;
    D_800B6C28.vz = 0;
    D_800B6E90.vx = 0;
    D_800B6E90.vy = 0;
    D_800B6E90.vz = 0;
    updateLogoCamera();
}

extern void func_80024C98(MATRIX *m);

void func_8002069C(void) {
    D_800B72C0.vx = -D_800B6E00.vx;
    D_800B72C0.vy = -D_800B6E00.vy;
    D_800B72C0.vz = -D_800B6E00.vz;
    setViewRotation(&D_800B6E90, &D_80169F78);
    func_80024C98(&D_80169F78);
    ApplyMatrix(&D_80169F78, &D_800B72C0, &D_801C9980);
    func_80085EA0(&D_80169F78, &D_801C9980);
    SetRotMatrix(&D_80169F78);
    SetTransMatrix(&D_80169F78);
}

extern s16 D_800B7010;
MATRIX *func_80027674(SVECTOR *rot, MATRIX *m);

void func_80020770(void) {
    D_800B72C0.vx = -D_800B6C28.vx;
    D_800B72C0.vy = -D_800B6C28.vy;
    D_800B72C0.vz = -D_800B6C28.vz;
    if (D_800B7010 != 0) {
        func_80027674(&D_800B6E90, &D_80169F78);
    } else {
        setViewRotation(&D_800B6E90, &D_80169F78);
    }
    ApplyMatrix(&D_80169F78, &D_800B72C0, &D_801C9980);
    func_80085EA0(&D_80169F78, &D_801C9980);
    func_80024C98(&D_80169F78);
    SetRotMatrix(&D_80169F78);
    SetTransMatrix(&D_80169F78);
}

void func_80020874(void) {
}

void func_80020874(void);

typedef struct {
    u8 pad0[0x74];
    s16 unk74;
    s16 unk76;
} Unk8002087C;

void func_8002087C(void) {
    Unk8002087C *p = (Unk8002087C *)D_800B6DE0->vals;

    p->unk74 = 0;
    p->unk76 = 1;
    if (p->unk74 == 1) {
        p->unk76 = 2;
    }
    if (D_800B6DE0->func == D_800B7350) {
        TRAP();
    } else {
        D_800B6DE0->func = func_80020874;
    }
    func_8002069C();
    func_80020874();
}

typedef struct {
    s16 x, y, z;
    s16 pad6;
    SVECTOR vel;
    s32 X, Y, Z;
    u8 pad1C[4];
    SVECTOR ang;
    SVECTOR hist[16];
    SVECTOR rhist[16];
    SVECTOR rot;
    s16 idx;
    s16 pad132;
    u32 t;
    s16 mesh;
    s16 unk13A;
} Unk80020AFC;

extern SVECTOR D_800B61F4;
extern Unk800462F0_Mesh *D_800B71B8;
void func_8003E550(Unk800462F0_Mesh *m, u32 t, s32 a, SVECTOR *pos, SVECTOR *ang);
void transformPointZYX(SVECTOR *rot, SVECTOR *v, SVECTOR *base, SVECTOR *out);
void lookAtAngles(Unk8002A35C *from, Unk8002A35C *to, Unk8002A35C *out);

void func_8002090C(Unk80020AFC *p, SVECTOR *d) {
    u8 unused[8];
    s16 i;
    SVECTOR v = D_800B61F4;

    if (p->unk13A == 0) {
        p->idx = 0;
        p->unk13A = -1;
        D_800B71B8[p->mesh].unk104 = 0;
        func_8003E550(&D_800B71B8[p->mesh], 0, 1, (SVECTOR *)p, &p->ang);
        p->x += d->vx;
        p->z += d->vz;
        transformPointZYX(&p->ang, &v, (SVECTOR *)&D_800B67D0, &D_800B72E8);
        i = 15;
        do {
            (p->hist + i)->vx = p->x;
            (p->hist + i)->vy = p->y;
            (p->hist + i)->vz = p->z;
            (p->rhist + i)->vx = D_800B72E8.vx;
            (p->rhist + i)->vy = D_800B72E8.vy;
            (p->rhist + i)->vz = D_800B72E8.vz;
        } while (i--);
        p->X = p->x * 16;
        p->Y = p->y * 16;
        p->Z = p->z * 16;
        p->rot.vx = D_800B72E8.vx * 16;
        p->rot.vy = D_800B72E8.vy * 16;
        p->rot.vz = D_800B72E8.vz * 16;
    }
}

void func_80020AFC(Unk80020AFC *p, SVECTOR *d) {
    u8 unused[8];
    SVECTOR v = D_800B61F4;

    if (D_801F7540[1] == NULL) {
        return;
    }
    if (p->t > D_800B71B8[p->mesh].len) {
        p->t = D_800B71B8[p->mesh].len;
    }
    func_8003E550(&D_800B71B8[p->mesh], p->t, 1, &p->vel, &p->ang);
    p->vel.vx += d->vx;
    p->vel.vz += d->vz;
    p->X -= p->hist[p->idx].vx;
    p->Y -= p->hist[p->idx].vy;
    p->Z -= p->hist[p->idx].vz;
    p->hist[p->idx].vx = p->vel.vx;
    p->hist[p->idx].vy = p->vel.vy;
    p->hist[p->idx].vz = p->vel.vz;
    p->X += p->vel.vx;
    p->Y += p->vel.vy;
    p->Z += p->vel.vz;
    transformPointZYX(&p->ang, &v, (SVECTOR *)&D_800B67D0, &D_800B72E8);
    p->rot.vx -= p->rhist[p->idx].vx;
    p->rot.vy -= p->rhist[p->idx].vy;
    p->rot.vz -= p->rhist[p->idx].vz;
    p->rhist[p->idx].vx = D_800B72E8.vx;
    p->rhist[p->idx].vy = D_800B72E8.vy;
    p->rhist[p->idx].vz = D_800B72E8.vz;
    p->rot.vx += D_800B72E8.vx;
    p->rot.vy += D_800B72E8.vy;
    p->rot.vz += D_800B72E8.vz;
    p->idx = (p->idx + 1) % 16;
    p->x = p->X / 16;
    p->y = p->Y / 16;
    p->z = p->Z / 16;
    lookAtAngles((Unk8002A35C *)&p->rot, &D_800B67D0, (Unk8002A35C *)&p->ang);
}

typedef struct {
    s16 unk0;
    s16 y0;
    u8 pad4[6];
    s16 y1;
    u8 padC[6];
    s16 unk12;
    u8 pad14[0xEC];
    s32 len;
    u8 pad104[0xA4];
    s16 kind;
} Unk800B7318;

typedef struct {
    u8 pad0[0x150];
    s16 unk150;
    u8 pad152[2];
    u32 unk154;
    u8 pad158[6];
    s16 unk15E;
    s16 unk160;
    u8 pad162[0x14];
    s16 unk176;
    s16 unk178;
    s16 unk17A;
    u8 pad17C[8];
    s16 unk184;
} Unk80020E50;

typedef struct {
    s16 op[32];
    s16 arg[64];
} Unk80020E50_Script;

typedef struct {
    u8 pad0[0x100];
    s32 unk100;
    u8 pad104[0xA8];
} Unk80020E50_Mesh;

typedef struct {
    u8 pad0[8];
    u32 unk8;
    u8 padC[6];
    s16 unk12;
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 unk1A;
} Unk80020E50_Obj;

extern Unk80020E50_Obj *D_800B6E70;
extern SVECTOR D_800B6E90;
extern u8 *D_800B7100;
extern u8 D_800B63E8[];
extern u8 D_800B63E0[];
typedef struct {
    u8 pad0[0x1C];
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
    s16 unk28;
    s16 unk2A;
    s16 unk2C;
    s16 unk2E;
} Unk801F77E8;

extern Unk801F77E8 D_801F77E8[2];
extern Unk801F77E8 D_801F7818;
extern s16 D_800B73E8;
extern s16 D_800B7290;
extern s16 D_800B7390;
extern s16 D_800B6C80;
extern s16 D_800B6F98;
extern u8 D_801F9A44[];
extern s16 D_800B641A;
extern s16 D_800B6418;
extern s16 D_800B6C90;
extern Unk800B7318 *D_800B7318;
void func_8003D51C(s16 arg0);
void func_80065B0C();

void func_80020E50(Unk80020E50 *p) {
    s16 n = 0;
    s16 more;
    s16 op;
    s16 arg;
    s16 i;
    s32 v;
    Unk80020E50_Script *t;
    Unk801F77E8 *s;

    if (D_801F7540[2] == NULL) {
        return;
    }
    do {
        n++;
        t = (Unk80020E50_Script *)D_800B7100 + p->unk178;
        op = t->op[p->unk160];
        arg = t->arg[p->unk160];
        more = 0;
        if (n > 16) {
            func_80076478(0x140, 0x78, "CAMERA CRASHED", 2000, 2000, D_800B63E8, D_800B63E0);
            p->unk160 = 0;
            return;
        }
        switch (op) {
        case 60:
            p->unk184 = arg * 5;
            p->unk160++;
            more = -1;
            continue;
        case 39:
            func_80065B0C(arg, &D_800B6E00);
            break;
        case 58:
            if (arg == 2) {
                s = &D_801F7818;
            } else {
                D_800B73E8 = arg;
                s = &D_801F77E8[0];
            }
            s->unk2E = D_800B7290;
            s->unk2C = arg;
            s->unk22 = -1;
            s->unk20 = 0;
            s->unk1C = 0;
            v = 1;
            s->unk1E = v;
            break;
        case 59:
            D_801F77E8[0].unk2E = arg;
            D_801F77E8[0].unk1E = 1;
            D_801F77E8[0].unk1C = 0;
            D_801F77E8[0].unk2C = D_800B73E8;
            D_800B7290 = arg;
            p->unk160++;
            more = -1;
            continue;
        case 31:
            if (arg == 13) {
                D_800B7390 = -1;
            }
            if (arg == 7) {
                D_800B6C80 = 0;
            }
            break;
        case 32:
            if (arg == 13) {
                D_800B7390 = 0;
            }
            if (arg == 7) {
                D_800B6C80 = -1;
            }
            break;
        case 50:
            v = arg;
            p->unk17A = v * 10;
            break;
        case 55:
            D_800B6F98 = arg;
            p->unk160++;
            more = -1;
            continue;
        case 10:
            D_801F9A44[arg] = 0xFF;
            break;
        case 6:
            p->unk178 = arg - 1;
            p->unk160 = 0;
            more = -1;
            continue;
        case 66:
            D_800B641A = arg << 7;
            p->unk160++;
            more = -1;
            continue;
        case 35:
            func_8003D51C(arg - 1);
            break;
        case 67:
            D_800B6418 = arg << 7;
            p->unk160++;
            more = -1;
            continue;
        case 7:
            D_800B7318 = (Unk800B7318 *)&((Unk80020E50_Mesh *)D_800B71B8)[arg - 1];
            p->unk154 = p->unk17A * ((Unk80020E50_Mesh *)D_800B7318)->unk100 / 100;
            p->unk17A = 0;
            D_800B6C90 = arg - 1;
            i = 0xFF;
            do {
                if (D_800B6E70[i].unk14 == D_800B6C90 && D_800B6E70[i].unk8 < p->unk154 && D_800B6E70[i].unk12 == 0) {
                    D_800B6E70[i].unk18 = -1;
                }
            } while (i--);
            p->unk150 = 0;
            p->unk15E = 0;
            p->unk160++;
            p->unk176 = D_800B6E90.vy;
            i = 0xFF;
            do {
                if (D_800B6E70[i].unk14 == D_800B6C90 && D_800B6E70[i].unk8 >= p->unk154) {
                    D_800B6E70[i].unk18 = 0;
                }
            } while (i--);
            continue;
        case 11:
            p->unk160 = arg - 1;
            more = -1;
            continue;
        case 8:
            if (D_801F9A44[arg] == 0) {
                p->unk160 += 2;
                more = -1;
                continue;
            }
            break;
        case 9:
            if (D_801F9A44[arg] != 0) {
                p->unk160 += 2;
                more = -1;
                continue;
            }
            break;
        default:
            continue;
        }
        p->unk160++;
        more = -1;
    } while (more != 0);
}

extern SVECTOR D_800B7158;

void func_80021380(s16 x, s16 y, s16 z) {
    D_800B7158.vx = stepTowards(D_800B7158.vx, x, 1);
    D_800B7158.vy = stepTowards(D_800B7158.vy, y, 1);
    D_800B7158.vz = stepTowards(D_800B7158.vz, z, 1);
}

extern SVECTOR D_800B6ED8;

void func_80021414(s16 x, s16 y, s16 z) {
    D_800B6ED8.vx = stepTowards(D_800B6ED8.vx, x, 1);
    D_800B6ED8.vy = stepTowards(D_800B6ED8.vy, y, 1);
    D_800B6ED8.vz = stepTowards(D_800B6ED8.vz, z, 1);
}

void func_800214A8(s32 angle) {
    s16 scale = 0x1000 - ((D_800B71C0 - 0x100) << 12) / 0x300;

    D_800B6E90.vy += (D_800982E4[angle & 0xFFF] * (s16)((D_800B6ED8.vy * (scale / 2)) >> 12)) >> 12;
    D_800B6E90.vz += (D_800982E4[(angle + 0x400) & 0xFFF] * (s16)((D_800B6ED8.vz * (scale / 2)) >> 12)) >> 12;
    D_800B6E90.vx += func_80025B40(D_800982E4[(angle + 0x400) & 0xFFF] * (s16)((D_800B6ED8.vx * (scale / 2)) >> 12)) >> 12;
}

void func_80021624(s32 angle) {
    s16 scale = 0x1000 - ((D_800B71C0 - 0x100) << 12) / 0x300;

    D_800B6E00.vy += ABS(D_800982E4[angle & 0xFFF] * (s16)((D_800B6ED8.vy * (scale / 2)) >> 12)) >> 12;
    D_800B6E00.vx += ABS(D_800982E4[angle & 0xFFF] * (s16)((D_800B6ED8.vx * (scale / 2)) >> 12)) >> 12;
    D_800B6E00.vz += ABS(D_800982E4[angle & 0xFFF] * (s16)((D_800B6ED8.vz * (scale / 2)) >> 12)) >> 12;
}

typedef struct {
    u8 pad0[0x16C];
    s32 unk16C;
} Unk80021780;

void func_800214A8(s32 arg);
void func_80021624(s32 arg);

void func_80021780(void) {
    s32 p = ((Unk80021780 *)D_801F7540[1]->vals)->unk16C;

    func_80021414(0, 0, 0);
    func_80021380(0, 0, 0);
    func_800214A8(p);
    func_80021624(p);
}

typedef struct {
    u8 pad0[0x24];
    s32 unk24;
    u8 pad28[0x10];
    SVECTOR trail[16];
    u8 padB8[0x9C];
    u32 unk154;
    u8 pad158[0xA];
    s16 unk162;
    s16 unk164;
    s16 unk166;
    u8 pad168[4];
    s32 unk16C;
} Unk800217DC;

extern Unk800B7318 *D_800B7318;

void func_800217DC(void) {
    Unk800217DC *p = (Unk800217DC *)D_801F7540[1]->vals;
    s32 t = p->unk154;
    s32 n = D_800B7318->len;
    s32 d = -2;
    s32 h = t / 2 * (n * 2 + (t - 1) * d);
    s32 den;
    s32 i;

    if (n == 0) {
        return;
    }
    if (t >= n) {
        t = p->unk16C;
        func_80021414(0, 0, 0);
    } else {
        den = n / 2 * (n * 2 + (n / 2 - 1) * d);
        p->unk162 = D_800B6E00.vx;
        p->unk166 = D_800B6E00.vz;
        h = h * (D_800B7318->y1 - D_800B7318->y0) / den;
        if (h < 0) {
            h = 0;
        }
        t = (p->unk154 << 12) / D_800B7318->len;
        D_800B6E00.vy = func_80072734(D_800B7318->y0, D_800B7318->unk12, t) + h;
        i = 16;
        while (i-- != 0) {
            p->trail[i].vy = D_800B6E00.vy;
        }
        p->unk24 = D_800B6E00.vy * 16;
        t = p->unk16C += 0x40;
        func_80021414(0, 0x20, 0x20);
    }
    func_80021380(0, 0, 0);
    func_800214A8(t);
    func_80021624(t);
}

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Unk800219ECPos;

typedef struct {
    u8 pad0[0x162];
    Unk800219ECPos unk162;
    u8 pad168[4];
    s32 unk16C;
} Unk800219EC;

void func_800219EC(void) {
    Unk800219EC *p = (Unk800219EC *)D_801F7540[1]->vals;
    s32 buf;

    p->unk16C += func_80077398(&D_800B6E00, &p->unk162) * 5;
    p->unk162.x = D_800B6E00.vx;
    buf = p->unk16C;
    p->unk162.z = D_800B6E00.vz;
    func_80021414(0x10, 0x10, 0x10);
    func_80021380(0, 0x10, 0);
    func_800214A8(buf);
    func_80021624(buf);
}

void func_80021A8C(void) {
    Unk800219EC *p = (Unk800219EC *)D_801F7540[1]->vals;
    s32 buf;

    p->unk16C += func_80077398(&D_800B6E00, &p->unk162) * 5;
    p->unk162.x = D_800B6E00.vx;
    buf = p->unk16C;
    p->unk162.z = D_800B6E00.vz;
    func_80021414(0x10, 0x10, 0x10);
    func_80021380(0, 0x40, 0);
    func_800214A8(buf);
    func_80021624(buf);
}

void func_80021B2C(void) {
    Unk800219EC *p = (Unk800219EC *)D_801F7540[1]->vals;
    s32 buf;

    p->unk16C += func_80077398(&D_800B6E00, &p->unk162) * 8;
    p->unk162.x = D_800B6E00.vx;
    buf = p->unk16C;
    p->unk162.z = D_800B6E00.vz;
    func_80021414(0x20, 0x20, 0x20);
    func_80021380(0, 0x40, 0);
    func_800214A8(buf);
    func_80021624(buf);
}

typedef struct {
    u8 pad0[0x170];
    s16 unk170;
    s16 unk172;
    s16 unk174;
    s16 unk176;
} Unk80021BC8;

/* s16 here, s32 in dh2.c: the calls differ. */
s16 func_800754C8(s32 n);

void func_80021BC8(void) {
    Unk80021BC8 *p = (Unk80021BC8 *)D_801F7540[1]->vals;
    u8 unused[8];
    s32 old;
    s32 y;
    s32 angle;

    D_800B6E00.vy += p->unk170;
    p->unk170 += p->unk172;
    p->unk172 -= D_800B639E * 3;
    if (p->unk170 < 0) {
        p->unk170 = 0;
        if (p->unk172 >= -3) {
            p->unk172 = 0;
        } else {
            p->unk172 = ABS(p->unk172 / 2);
        }
        if (p->unk174-- < 0) {
            p->unk172 = func_800754C8(0x20) + 0x20;
            p->unk174 = func_800754C8(0x32);
        }
    }
    angle = (p->unk172 * 12) & 0xFFF;
    if (p->unk170 != 0) {
        D_800B6E90.vx -= D_800982E4[angle] >> 7;
    }
    old = p->unk176;
    y = D_800B6E90.vy;
    p->unk176 = y;
    D_800B6E90.vz -= (old - y) * 4;
    D_800B6E90.vy += func_800754C8(8) - 4;
    D_800B6E90.vx += func_800754C8(8) - 4;
}

void func_80021D70(void) {
    Unk800219EC *p = (Unk800219EC *)D_801F7540[1]->vals;
    s32 buf;

    p->unk16C += func_80077398(&D_800B6E00, &p->unk162) * 3;
    p->unk162.x = D_800B6E00.vx;
    buf = p->unk16C;
    p->unk162.z = D_800B6E00.vz;
    func_80021414(0x20, 0x20, 0x20);
    func_80021380(0, 0x20, 0);
    func_800214A8(buf);
    func_80021624(buf);
}

typedef struct {
    u8 pad0[0x188];
    s16 unk188;
    s16 unk18A;
    s16 unk18C;
    s16 unk18E;
} Unk80021E10;

extern s16 D_800B6E94[];

void func_80021E10(void) {
    Unk80021E10 *p = (Unk80021E10 *)D_800B6DE0->vals;

    p->unk188 += p->unk18A;
    p->unk18A -= D_800B639E * 4;
    D_800B6E94[0] += p->unk18C;
    p->unk18C += p->unk18E;
    if (p->unk188 <= 0x80) {
        p->unk188 = 0x80;
        p->unk18A = ABS(p->unk18A) / 2;
        p->unk18E = -p->unk18E / 2;
        if (p->unk18A < 0x10) {
            p->unk18A = 0;
            p->unk18E = 0;
        }
    }
}

typedef struct {
    s16 x, y, z;
    s16 pad6;
    s16 unk8, unkA, unkC;
    s16 padE;
    Unk80020AFC cam;
    u8 pad14C[4];
    s16 unk150;
    s16 pad152;
    u32 unk154;
    s32 unk158;
    s16 unk15C;
    s16 unk15E;
    u8 pad160[0x24];
    u16 unk184;
    s16 unk186;
    u16 unk188;
    u8 pad18A[6];
    s16 unk190;
} Unk80021EDC;

typedef struct {
    s16 speed;
    s16 pad2;
    void (*fn)(void);
    u8 pad8[0x10];
} Unk800968F8;

extern Unk800968F8 D_800968F8[];
extern s16 D_800B6C90;
extern s16 D_800B6BF0;
extern u8 D_800B63E4[];
void func_800645A8(void);
void func_80076EF4();
void func_80020E50();

void func_80021EDC(void) {
    Unk80021EDC *p = (Unk80021EDC *)D_800B6DE0->vals;

    p->cam.mesh = D_800B6C90;
    p->cam.t = p->unk154;
    func_80020AFC(&p->cam, (SVECTOR *)&D_800B67D0);
    D_800B6E90.vx = p->cam.ang.vx;
    D_800B6E90.vy = p->cam.ang.vy;
    D_800B6E90.vz = p->cam.ang.vz;
    D_800B6E00.vx = p->cam.x;
    D_800B6E00.vy = p->cam.y;
    D_800B6E00.vz = p->cam.z;
    if (p->unk190) {
        func_80021E10();
        D_800B6BF0 = -1;
    } else {
        D_800968F8[D_800B7318->kind].fn();
    }
    p->x = D_800B6E90.vx;
    p->y = D_800B6E90.vy;
    p->z = D_800B6E90.vz;
    D_800B6E00.vy += p->unk188;
    p->unk8 = D_800B6E00.vx;
    p->unkA = D_800B6E00.vy;
    p->unkC = D_800B6E00.vz;
    if (p->unk15E) {
        func_80020E50(p);
    }
    if (D_800B6AA0 == 5) {
        p->unk186 += D_800B639E;
        if (p->unk186 > 1000) {
            D_800B72A0 = 2;
            func_80072F2C(func_800645A8, 0x58);
            D_800B6D38 = 1;
        }
        p->unk150 = 0;
        D_800B6BF0 = 0;
        if (p->unk154 >= D_800B7318->len) {
            p->unk15E = -1;
            func_80020E50(p);
        }
    }
    if (D_800B6BF0 == 0) {
        if (p->unk150 == 0) {
            if (p->unk154 >= D_800B7318->len) {
                p->unk150 = -1;
                p->unk15C = 10;
                p->unk158 = 0;
            }
            if (p->unk154 < D_800B7318->len) {
                p->unk154 += D_800968F8[D_800B7318->kind].speed * D_800B639E;
            }
        } else {
            p->unk158 += p->unk184 * D_800B639E;
        }
    }
    if (D_801F9A56 != 0) {
        func_80076EF4(220, 180, p->unk154, 2000, 1280, D_800B63E4, D_800B63E4);
        func_80076EF4(280, 180, D_800B6C90, 2000, 1280, D_800B63E4, D_800B63E4);
    }
}

void func_8002090C(Unk80020AFC *, SVECTOR *);
void func_80021EDC(void);

typedef struct {
    u8 pad0[0x10];
    u8 unk10[0x134];
    s32 unk144;
    s16 unk148;
    s16 unk14A;
    u8 pad14C[8];
    s32 unk154;
    u8 pad158[8];
    s16 unk160;
    u8 pad162[0xE];
    s16 unk170;
    s16 unk172;
    s16 unk174;
    s16 pad176;
    s16 unk178;
    s16 unk17A;
    u8 pad17C[8];
    s16 unk184;
    s16 unk186;
    s16 unk188;
    u8 pad18A[6];
    s16 unk190;
} Unk8002225C;

extern s16 D_800B6F98;

void func_8002225C(void) {
    Unk8002225C *p = (Unk8002225C *)D_800B6DE0->vals;

    p->unk188 = 400;
    p->unk170 = 0;
    p->unk172 = 0;
    p->unk174 = func_800754C8(50);
    p->unk190 = 0;
    p->unk160 = 0;
    if (D_800B6AA0 == 5) {
        p->unk178 = 0x7F;
        p->unk160 = func_800754C8(3);
    } else {
        p->unk178 = 0;
    }
    D_800B6C90 = 0;
    p->unk154 = 0;
    p->unk184 = 100;
    p->unk14A = 0;
    p->unk144 = 0;
    p->unk17A = 0;
    p->unk186 = 0;
    D_800B6F98 = 0;
    func_80020E50(p);
    p->unk148 = D_800B6C90;
    D_800B7158.vx = D_800B67D0.x;
    D_800B7158.vy = D_800B67D0.y;
    D_800B7158.vz = D_800B67D0.z;
    D_800B6ED8.vx = D_800B67D0.x;
    D_800B6ED8.vy = D_800B67D0.y;
    D_800B6ED8.vz = D_800B67D0.z;
    func_8002090C((Unk80020AFC *)p->unk10, (SVECTOR *)&D_800B67D0);
    if (D_800B6DE0->func == D_800B7350) {
        TRAP();
    } else {
        D_800B6DE0->func = func_80021EDC;
    }
}

extern s16 D_800B72E0;
extern s32 *D_800B7088;

void func_800223A0(void) {
    D_800B72E0 = -1;
    D_800B7088 = 0;
}

void func_800223BC(void) {
    func_8001EB30();
    DrawSync(0);
    VSync(0);
    ResetGraph(3);
    ResetCallback();
    if (D_800B6FD8 != 0) {
        SelectGun(0, 0);
        SelectGun(1, 0);
    }
    StopGun();
    ResetGun();
    StopPAD();
    PadStop();
    stopCdAudio();
    flushICache();
}

void func_80022454(void) {
    u8 unused[16];
}

void func_80022460(void) {
    s16 i;
    s16 j;
    POLY_FT4 *p;

    i = 1;
    do {
        j = 2399;
        do {
            p = &((POLY_FT4 *)D_8016A2F8[i].data)[j];
            SetPolyFT4(p);
            SetShadeTex(p, 1);
        } while (j--);
    } while (i--);
}

typedef struct {
    RECT r;
    u8 pad8[0xC];
} MapView;

extern MapView D_800932D4[];
extern MapView D_800933B0[];
extern volatile s16 D_800B73D8;
extern void SetDrawOffset(void *p, u16 *ofs);

void func_80022528(void) {
    u8 *p;

    if ((u8 *)D_800B7140 - D_800B70A8 > 0xD7FF) {
        return;
    }
    p = D_800B7140;
    if (D_800B7370->unk178A != 0) {
        SetDrawArea(p, &D_800932D4[D_800B61FC[D_800B73D8].unk0].r);
    } else {
        SetDrawArea(p, &D_800933B0[D_800B61FC[D_800B73D8].unk0].r);
    }
    AddPrim(D_800B7018, p);
    p += 0xC;
    if (D_800B7370->unk178A != 0) {
        SetDrawOffset(p, (u16 *)&D_800932D4[D_800B61FC[D_800B73D8].unk0]);
    } else {
        SetDrawOffset(p, (u16 *)&D_800933B0[D_800B61FC[D_800B73D8].unk0]);
    }
    AddPrim(D_800B7018, p);
    p += 0xC;
    D_800B7140 = p;
}

/* One draw environment per map view, picked by PathNode.unk2. */
typedef struct {
    DRAWENV env;
    u8 pad5C[0x14];
} MapScreen;

extern MapScreen D_801F9884[];

extern s16 D_800B6430;
extern s16 D_800B63B4;
extern s16 D_800B63B6;
extern s16 D_800B63B8;
extern volatile s16 D_800B6F80;
extern volatile s16 D_800B7400;
extern s16 D_800B6F10;
extern s32 D_800B6434;

void func_800226B0(void) {
    s16 i;
    RECT r[4] = { { 0, 0, 512, -1 }, { 512, 0, 512, -1 }, { 0, 0, 320, -1 }, { 320, 0, 320, -1 } };

    if (D_800B7370->unk178A != 0) {
        r[3].h = r[2].h = r[1].h = r[0].h = 240;
    } else {
        r[3].h = r[2].h = r[1].h = r[0].h = 256;
    }
    i = 4;
    while (i-- != 0) {
        D_801F9884[i].env.dtd = 1;
        D_801F9884[i].env.isbg = 1;
        if (D_800B6430 != 0) {
            D_801F9884[i].env.r0 = 0;
            D_801F9884[i].env.g0 = 0;
            D_801F9884[i].env.b0 = 0;
        } else {
            D_801F9884[i].env.r0 = D_800B63B4;
            D_801F9884[i].env.g0 = D_800B63B6;
            D_801F9884[i].env.b0 = D_800B63B8;
        }
        D_801F9884[i].env.tw.x = 0;
        D_801F9884[i].env.tw.y = 0;
        D_801F9884[i].env.tw.w = 255;
        D_801F9884[i].env.tw.h = 255;
        D_801F9884[i].env.clip.x = r[i].x;
        D_801F9884[i].env.clip.y = r[i].y;
        D_801F9884[i].env.clip.w = r[i].w;
        D_801F9884[i].env.clip.h = r[i].h;
        D_801F9884[i].env.ofs[0] = r[i].x;
        D_801F9884[i].env.ofs[1] = r[i].y;
    }
    D_800B73D8 = 1;
    D_800B7400 = 0;
    D_800B6F80 = 0;
    D_800B6F10 = 0;
    D_800B6434 = 0;
}

INCLUDE_RODATA("asm/dh2/nonmatchings/map", D_800880B8);

void func_800863D0(s32 a, s32 b);

void func_80022974(void) {
    s16 i = D_800B73D8 + 1;

    if (D_800B61FC[i].unk0 == -1) {
        i = 0;
    }
    func_800863D0(D_801F9884[D_800B61FC[i].unk2].env.clip.w >> 1, D_801F9884[D_800B61FC[i].unk2].env.clip.h >> 1);
}

typedef struct {
    u32 tag;
    u32 code[2];
} DR_OFFSET;

extern u16 D_8015EB9E;
extern TILE D_800934EC;

void func_80022A10(void) {
    DR_AREA area;
    DR_OFFSET ofs;
    POLY_FT3 tp;

    VSync(0);
    if (D_800B7370->unk178A != 0) {
        SetDrawArea(&area, &D_800932D4[D_800B61FC[D_800B73D8].unk0].r);
        SetDrawOffset(&ofs, (u16 *)&D_800932D4[D_800B61FC[D_800B73D8].unk0]);
    } else {
        SetDrawArea(&area, &D_800933B0[D_800B61FC[D_800B73D8].unk0].r);
        SetDrawOffset(&ofs, (u16 *)&D_800933B0[D_800B61FC[D_800B73D8].unk0]);
    }
    SetPolyFT3(&tp);
    tp.x0 = 0;
    tp.x1 = 0;
    tp.x2 = 0;
    tp.tpage = D_8015EB9E;
    DrawPrim(&tp);
    DrawPrim(&area);
    DrawPrim(&ofs);
    SetTile(&D_800934EC);
    SetSemiTrans(&D_800934EC, 1);
    DrawPrim(&D_800934EC);
}

extern s16 D_800B70B8;
extern u8 *D_800B6C40;
extern u8 *D_800B6C44;

void func_80022B58(void) {
    if (D_800B70B8 == 1) {
        if (D_800B6B70 == 4) {
            if (D_800B6FD8 != 0) {
                SelectGun(0, 0);
                SelectGun(1, 0);
            }
            StopGun();
            StopPAD();
            if (D_800B6FD8 == 0) {
                ResetCallback();
                InitGun(D_800B6C40 + 4, D_800B6C44 + 4, 0x12);
                D_800B6FD8 = -1;
            }
            StartPAD();
            StartGun();
            SelectGun(0, 1);
            D_800B70B8 = 0;
            if (D_800B6CB0 >= 6) {
                D_800B6CB0 = 5;
            }
        } else {
            D_800B70B8 = 0;
        }
    } else if (D_800B70B8 == 2) {
        if (D_800B6FD8 != 0) {
            SelectGun(0, 0);
            SelectGun(1, 0);
        }
        StopGun();
        StopCARD();
        D_800B70B8 = 0;
    }
}

extern s16 D_800B7058;
extern s16 D_800B6F08;
extern s32 D_800B6B68;
extern s16 D_800B7078;
extern s16 D_800B7380;
extern s16 D_800B71E0;
extern s16 D_800B7388;
extern s16 D_800B7308;
extern s16 D_800B6EA0;
extern u16 D_800B73C0;
extern u32 *D_800B7060;
extern s32 D_800B63A0;
extern s32 D_800B63C0;
extern void FntFlush(s32 id);
void func_80074AE4(void);

void func_80022CA8(void) {
    u8 unused[8];
    s16 next;
    s16 n;
    s32 i;
    s32 id;

    func_80022B58();
    D_800B7058 = 100;
    D_800B6F08 = 120;
    if (D_801F9A56 != 0) {
        FntFlush(D_800B6B68);
    }
    D_800B7078 = 1;
    D_800B7380 = 0x20;
    func_80074AE4();
    next = D_800B61FC[D_800B73D8].unk0;
    D_800B73D8 += 1;
    if (D_800B61FC[D_800B73D8].unk0 == -1) {
        D_800B73D8 = 0;
    }
    if (next != D_800B61FC[D_800B73D8].unk0) {
        if (D_800B6B70 == 4 && D_800B71E0 != 0 && D_800B6AA0 == 3 && D_800B6D38 == 0 && D_800B7388 == 0) {
            func_80022A10();
            D_800B71E0 = 0;
        }
        if (D_800B63DC != 0) {
            n = 4;
            while (D_800B6F80 != D_800B7400 && n--) {
                VSync(0);
            }
            D_800B7400 = next;
            while (D_800B6F80 != D_800B7400 && n--) {
                VSync(0);
            }
        } else {
            D_800B7400 = next;
            VSync(0);
        }
    }
    PutDrawEnv(&D_801F9884[D_800B61FC[D_800B73D8].unk2].env);
    D_800B7308 = D_801F9884[D_800B61FC[D_800B73D8].unk2].env.clip.x;
    i = D_800B73D8 + 1;
    if (D_800B61FC[i].unk0 == -1) {
        i = 0;
    }
    D_800B6EA0 = D_800B61FC[i].unkC;
    if (D_800B61FC[D_800B73D8].unk8 != NULL) {
        D_800B61FC[D_800B73D8].unk8();
    }
    func_80022974();
    DrawOTag(D_800B7018 + 0x3FF);
    id = (D_800B73C0 + 1) & 1;
    D_800B73C0 = id;
    D_800B63A8++;
    D_800B7018 = D_8016A2F8[id].ot;
    D_800B7060 = D_8016A2F8[id].ot2;
    D_800B6B28 = D_800B6B90 = D_8016A2F8[id].data;
    D_800B70A8 = D_800B7140 = D_8016A2F8[id].prim;
    ClearOTagR(D_800B7018, 0x400);
    ClearOTagR(D_800B7060, 5);
    D_800B63C0 = D_800B639E;
    D_800B639E = D_800B6CC8 - D_800B63A0;
    D_800B63A0 = D_800B6CC8;
    if (D_800B639E > 8) {
        D_800B639E = 8;
    }
    if (D_800B639E < 0) {
        D_800B639E = 1;
    }
}

extern RECT D_800B6214;
extern volatile s32 D_800B725C;
extern u16 D_8009B47C;
extern s16 D_800B6390;
extern s16 D_800B72F8;
extern s16 D_800B63A6;
extern s16 D_800BD994[];
extern s16 D_80169F98[];
extern u8 D_801F9A57;
extern u8 D_80169FDC;
void updateWobble(s16 *angle, s16 *speed);
void func_80072044(void);
void func_80072484(void);
void func_80070CFC(void);
void func_80070D90(void);
void func_80072094(void);
void func_800725EC(void);
void func_8003DBC4(void);
void func_800665E4(void);
void func_80071F20(void);
void func_80023858(void);
void func_80024124(void);

void func_8002318C(void) {
    RECT r = D_800B6214;
    u8 *flag;

    func_8003DBC4();
    if (D_800B6F00->unk0 != 0 && (D_8009B47C & *(volatile s32 *)&D_800B725C)) {
        D_800B7260 = (D_800B7430 + 1) % 8;
        D_800B72A0 = 0;
    }
    D_800B6C60[0] = 100;
    D_800B6390 = 12;
    D_800B72F8 = 0;
    D_800B63A6 = *(volatile s32 *)D_800B7258 & D_8009B47C;
    DrawSync(0);
    func_80022CA8();
    func_800665E4();
    updateWobble(D_800BD994, D_80169F98);
    flag = &D_801F9A57;
    if (*flag) {
        *flag = 0;
        if (D_800B7430 == 7) {
            D_800B6AA0 = 11;
        } else {
            D_800B7260 = (D_800B7430 + 1) % 8;
            D_800B72A0 = 0;
        }
    }
    if (D_800B6AA0 == 2) {
        func_80071F20();
        func_80071FDC();
        if (D_800B6DE0->func == D_800B7350) {
            TRAP();
        } else {
            D_800B6DE0->func = func_800720E4;
        }
    } else if (D_800B6AA0 == 4) {
        func_80072044();
        if (D_800B6DE0->func == D_800B7350) {
            TRAP();
        } else {
            D_800B6DE0->func = func_80072484;
        }
    } else if (D_800B6AA0 == 11) {
        func_80070CFC();
        D_80169FDC = 100;
        func_80070D90();
        func_80072094();
        if (D_800B6DE0->func == D_800B7350) {
            TRAP();
        } else {
            D_800B6DE0->func = func_800725EC;
        }
    } else {
        if (D_800B7260 != D_800B7430 && D_800B6D38 == 0) {
            func_80072F2C(func_800645A8, 0x3FF);
            D_800B6D38 = 1;
        }
        if (D_800B6D38 == 2) {
            if (D_800B6DE0->func == D_800B7350) {
                TRAP();
            } else {
                D_800B6DE0->func = func_80024124;
            }
        }
        if (D_800B6AA0 == 9) {
            func_80023858();
        }
    }
}

CreditLine D_80089568[] = {
    { "DIE HARD TRILOGY FROM", 0xFF, 0x40, 0x40, 0, 200, 0, 0, 0, 0x600, 0x400 },
    { "FOX INTERACTIVE", 0xFF, 0x40, 0x40, 0, 200, 0, 0, 0, 0x800, 0x400 },
    { "3 EXPLOSIVE ADVENTURES", 0xFF, 0x40, 0x40, 0, 200, 0, 0, 0, 0x600, 0x400 },
    { "ON 1 DISC \\ TAKE AIM AND", 0xFF, 0x40, 0x40, 0, 200, 0, 0, 0, 0x600, 0x400 },
    { "PLAY A SEGMENT FROM", 0xFF, 0x40, 0x40, 0, 200, 0, 0, 0, 0x600, 0x400 },
    { "DIE HARD 2 ^ DIE HARDER", 0xFF, 0x40, 0x40, 0, 200, 0, 0, 0, 0x600, 0x400 },
    { "", 0xFF, 0xFF, 0xFF, 0, 255, 0, 0, 0, 0x640, 0x3E8 },
};
CreditLine D_8008969C[] = {
    { " ", 0xFF, 0x40, 0x40, 0, 200, 0, 0, 0, 0x708, 0x800 },
    { "DIE HARD TRILOGY", 0xFF, 0x40, 0x40, 0, 200, 0, 0, 0, 0x708, 0x400 },
    { "e AND f  1996", 0xFF, 0x40, 0x40, 0, 200, 0, 0, 0, 0x600, 0x400 },
    { "FOX INTERACTIVE", 0xFF, 0x40, 0x40, 0, 200, 0, 0, 0, 0x800, 0x400 },
    { "ALL RIGHTS RESERVED", 0xFF, 0x40, 0x40, 0, 200, 0, 0, 0, 0x600, 0x400 },
    { "", 0xFF, 0xFF, 0xFF, 0, 255, 0, 0, 0, 0x640, 0x3E8 },
};
INCLUDE_DATA("asm/dh2/nonmatchings/map", D_800897A4);
INCLUDE_DATA("asm/dh2/nonmatchings/map", D_800897F4);
