#include "common.h"
#include "gte.h"
#include "psyq/libspu.h"

typedef struct {
    struct Player {
        u8 pad0[3];
        u8 unk3;
        u8 unk4;
        u8 unk5;
        u8 unk6;
        u8 unk7;
        u16 unk8;
        u16 unkA;
        u8 unkC;
        u8 padD[9];
        u8 unk16;
        u8 pad17[9];
        u8 unk20[0x274];
        u16 unk294;
        u16 unk296;
        u16 unk298;
        u8 pad29A[0x56];
    } players[8];
    s16 unk1780;
    u8 pad1782[0x2];
    s16 unk1784;
    s16 unk1786;
    s16 unk1788;
    s16 unk178A;
    s16 unk178C;
    s16 unk178E;
} Unk800A350C;
extern Unk800A350C *D_800A350C;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Unk8002A35C;
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
    u16 uv0;
    u16 clut;
    s32 xy1;
    u16 uv1;
    u16 tpage;
    s32 xy2;
    u16 uv2;
    u16 pad1E;
    s32 xy3;
    u16 uv3;
    u16 pad26;
} Unk8002CE64_Prim;
typedef struct {
    unsigned addr : 24;
    unsigned len : 8;
    u8 r0, g0, b0, code;
} P_TAG;
#define setlen(p, _len) (((P_TAG *)(p))->len = (u8)(_len))
#define setcode(p, _code) (((P_TAG *)(p))->code = (u8)(_code))
#define getcode(p) (u8)(((P_TAG *)(p))->code)
#define setSemiTrans(p, abe) ((abe) ? setcode(p, getcode(p) | 0x02) : setcode(p, getcode(p) & ~0x02))
typedef struct {
    s16 x, y, w, h;
} RECT;
extern int DrawSyncCallback(void (*func)(void));
extern s16 D_800A34FC, D_800A2FFC, D_800A329C;
extern u16 D_800A2A1C;
extern s16 D_800A3224, D_800A307C, D_800A2EF0, D_800A2F14;
s32 func_8001E9DC(s32 n);
typedef struct {
    s16 unk0;
    s16 unk2;
} Unk8003BA6C_Data;
typedef struct {
    u8 pad[0x1C];
    Unk8003BA6C_Data *data;
    u8 pad20[8];
    u8 unk28;
    u8 unk29;
    u8 unk2A;
} Unk8003BA6C_Task;
typedef struct {
    s32 pad0;
    s32 vals[3];
} Unk800A317CVals;
extern struct Task {
    void (*func)(void);
    void (*saved)(void);
    void (*cleanup)(void);
    struct Task *next;
    struct Task *prev;
    s16 unk14;
    s16 unk16;
    s16 unk18;
    char pad1A[2];
    Unk800A317CVals *vals;
    s32 id;
    s32 flags;
    u8 unk28;
    u8 unk29;
    u8 unk2A;
    u8 unk2B;
    s16 unk2C;
    u8 unk2E;
    u8 unk2F;
} *D_800A317C;
extern Unk8003BA6C_Task *func_80021264(void (*fn)(), s16, s16);
extern s16 D_800A2F0C;
extern void *func_8003219C(void *, void *);
extern s32 D_800A2FBC;
extern Unk8002A35C *D_800A3534;
extern s32 D_800A301C;
void func_80036F28(void);
void func_800390B8(void);
extern void func_80031070(void);
extern volatile u16 D_800A32AC[];
extern u16 D_8007C42C[];
extern u16 D_800A2A24;
extern Unk8002CE64_Prim *D_800A30A4;
extern Unk8002CE64_Prim *D_800A31C4;
extern void *D_800A3374;
extern u32 *D_800A32E4;
extern s16 D_801C0B44[];
extern long OpenEvent(unsigned long desc, long spec, long mode, long (*func)());
extern volatile u16 D_800A343C[];
void func_8002076C(void);
extern volatile u16 D_800A3144[];
void func_800207DC(void);
void func_80021554(void);
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;
typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX;
typedef struct {
    s32 vx, vy, vz, pad;
} VECTOR;
extern s16 D_800A2A1A;
extern SVECTOR D_800A3194;
extern SVECTOR D_800A349C;
extern MATRIX D_801C0B64;
extern VECTOR D_801C1EC4;
extern VECTOR *ApplyMatrix(MATRIX *m, SVECTOR *v0, VECTOR *v1);
extern MATRIX *func_80070C9C(MATRIX *m, VECTOR *v);
extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);
extern s32 D_800A3264;
extern s16 func_80039458();
extern struct Task *volatile D_801F7D44;
extern s16 D_800A2A22;
extern s16 func_80023E80(void *obj, s32 *a, s32 *b);
extern MATRIX *func_80023660(SVECTOR *r, MATRIX *m);
typedef struct {
    u8 pad0[0x12];
    u16 flags;
} Unk80032344_Face;
typedef struct {
    Unk80032344_Face *faces;
    void (*unk4)();
    u8 unk8;
    u8 unk9;
    s16 unkA;
} GridCell;
typedef struct {
    s16 unk0;
    u16 x;
    u16 z;
    u16 w;
    u16 h;
    u16 unkA;
    u16 unkC;
    u16 unkE;
    u8 pad10[4];
    s32 nfaces;
    s32 nverts;
    GridCell *cells;
    void *faces;
    u8 pad24[4];
    void *verts;
} Grid;
extern Grid D_800A79F0;
extern s16 D_800A2F3C;
typedef struct {
    SVECTOR *v[4];
    u16 tex;
    u8 type;
    s8 clut;
} Unk80022D60_Face;
extern s32 D_800A2EFC;
extern s32 D_800A326C;
extern s32 D_800A3394;
extern void *D_800A3154;
extern s32 func_800292FC(void);
extern s32 func_800293A4(void);
extern s32 RotNclip3(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, s32 *sxy0, s32 *sxy1, s32 *sxy2, s32 *p, s32 *otz, s32 *flag);
extern s32 RotNclip4(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, SVECTOR *v3, s32 *sxy0, s32 *sxy1, s32 *sxy2, s32 *sxy3, s32 *p, s32 *otz, s32 *flag);
extern s32 RotTransPers3(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, s32 *sxy0, s32 *sxy1, s32 *sxy2, s32 *p, s32 *flag);
extern s32 RotTransPers4(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, SVECTOR *v3, s32 *sxy0, s32 *sxy1, s32 *sxy2, s32 *sxy3, s32 *p, s32 *flag);
extern void AddPrim(void *ot, void *p);
void func_80022D60(Unk80022D60_Face *f);
extern int func_800296F8(s32 a, s32 b, s32 t);
extern s16 D_800854C0[];
MATRIX *func_80023C7C(SVECTOR *r, MATRIX *m);
extern u16 D_800A79F2;
extern u16 D_800A79F4;
extern u16 D_800A79FE;
extern u16 *D_800A2F5C;
typedef struct {
    int *p;
    int pad[3];
} Entry16;
extern Entry16 *D_800A353C;
#ifdef NON_MATCHING
extern SVECTOR D_800A34B4;
extern MATRIX D_801FB868;
extern MATRIX *func_80023C7C(SVECTOR *r, MATRIX *m);
extern s32 func_80028B04();
#endif
extern SVECTOR *D_800A351C;
typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
    s16 unk28;
    s16 unk2A;
    u8 unk2C;
    u8 unk2D;
    u8 pad2E[0x14];
    s16 unk42;
    s16 unk44;
    s16 unk46;
    s16 unk48;
} Obj80024D00;
void func_80024A2C(Obj80024D00 *src, Obj80024D00 *dst);
typedef struct {
    u16 prevId;
    u16 id;
    u8 pad4[2];
    s16 unk6;
    u32 prevTime;
    u32 time;
    u32 unk10;
    u16 unk14;
    u16 unk16;
    u8 pad18[2];
    u16 unk1A;
    u16 unk1C;
    u16 unk1E;
} Anim;
void func_80024DA8();
s16 func_80024EF0(Anim *anim);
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
    s16 x3, y3;
    u8 u3, v3;
    u16 pad26;
} Unk80029944_FT4;
#ifdef NON_MATCHING
extern SVECTOR *D_800A351C;
extern Entry16 *D_800A353C;
extern Unk8002A35C D_800A2A10;
extern SVECTOR D_800A30AC;
extern u8 *D_800A2FAC;
extern Unk8002CE64_Prim *D_800A30A4;
extern void gteMIMefunc(SVECTOR *otp, SVECTOR *dfp, s32 n, s32 p);
extern MATRIX *MulMatrix2(MATRIX *m0, MATRIX *m1);
extern s32 RotTrans(SVECTOR *v, VECTOR *r, s32 *flag);
extern s32 RotTransPers(SVECTOR *v, s32 *sxy, s32 *p, s32 *flag);
extern void SetSemiTrans(void *p, s32 abe);
s16 func_8002501C(void *obj, void *model, s16 fade, s32 shadow, Anim *animp);
#endif
s32 func_80028B04(Unk8002A35C *a, Unk8002A35C *b);
s32 func_8002A35C(Unk8002A35C *a, Unk8002A35C *b);
extern Unk8002A35C D_800A2A10;
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
    u16 uv0;
    u16 clut;
    s32 xy1;
    u32 uv1;
    s32 xy2;
    u16 uv2;
    u16 pad;
} Unk8002DB90_Prim;
typedef struct {
    SVECTOR *v[4];
    u16 tex;
    u8 unk12;
    s8 clut;
} Unk8002DB90_Face;
extern MATRIX D_801FB868;
extern MATRIX *MulMatrix2(MATRIX *m0, MATRIX *m1);
extern s32 D_801D70F0[];
extern s32 D_801D723C[];
s16 func_800290D4(s16 idx, s16 mode);
#ifdef NON_MATCHING
s32 func_800292FC(void);
s32 func_80029334(void);
s32 func_800293A4(void);
s16 func_800293F0(void);
int func_800296F8(s32 a, s32 b, s32 t);
#endif
extern MATRIX *ScaleMatrix(MATRIX *m, VECTOR *v);
extern struct {
    struct Task *unk0;
} D_801F7D50;
#ifdef NON_MATCHING
extern s16 D_800A329C;
extern s32 D_800A326C;
extern s32 D_800A2EFC;
extern s32 D_800A3394;
extern s32 RotTransPers4(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, SVECTOR *v3, s32 *sxy0, s32 *sxy1, s32 *sxy2, s32 *sxy3, s32 *p, s32 *flag);
#endif
s32 func_8002A3C4(Unk8002A35C *a, Unk8002A35C *b);
typedef struct {
    u32 tag;
    u32 code[2];
} DR_MODE;
#ifdef NON_MATCHING
extern void AddPrims(void *ot, void *p0, void *p1);
extern void SetDrawMode(DR_MODE *p, s32 dfe, s32 dtd, s32 tpage, RECT *tw);
extern void PushMatrix(void);
extern void PopMatrix(void);
#endif

INCLUDE_SDATA("asm/dh1/nonmatchings/draw", D_800A2A80);

INCLUDE_SDATA("asm/dh1/nonmatchings/draw", D_800A2A88);

// NON_MATCHING: registers and scheduling; twin of func_8002CFBC
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/draw", func_8002B674);
#else
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
    u16 uv0;
    u16 clut;
    u8 r1, g1, b1, p1;
    s32 xy1;
    u32 uv1;
    u8 r2, g2, b2, p2;
    s32 xy2;
    u16 uv2;
    u16 pad2;
    u8 r3, g3, b3, p3;
    s32 xy3;
    u16 uv3;
    u16 pad3;
} Unk8002B674_Prim;

extern s16 func_800293F0(void);
extern void func_80070F7C(s32 *sz0, s32 *sz1, s32 *sz2, s32 *sz3);
extern s32 RotTrans(SVECTOR *v, VECTOR *r, s32 *flag);

void func_8002B674(Unk8002DB90_Face *f) {
    Unk8002CE64_Prim *ft = D_800A31C4;
    Unk8002B674_Prim *gt = D_800A3374;
    Unk8002B674_Prim *gt2 = gt + 1;
    u16 *tex;
    u32 *ot;
    VECTOR v;
    s32 sz[4];
    s32 d0, d1, d2, d3;
    s32 c0, c1, c2, c3;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &ft->xy0, &ft->xy1, &ft->xy3, &ft->xy2, &D_800A2EFC, &D_800A326C, &D_800A3394) > 0 && !(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = func_800293A4();
        sz[0] = func_800293F0();
        if (sz[0] < D_800A3264) {
            func_80070F7C(&sz[0], &sz[1], &sz[2], &sz[3]);
            sz[0] >>= 3;
            sz[1] >>= 3;
            sz[2] >>= 3;
            sz[3] >>= 3;
            RotTrans(f->v[3], &v, &D_800A3394);
            d0 = v.vx;
            if (d0 < 0) {
                d0 = -d0;
            }
            d0 >>= 3;
            RotTrans(f->v[2], &v, &D_800A3394);
            d1 = v.vx;
            if (d1 < 0) {
                d1 = -d1;
            }
            d1 >>= 3;
            RotTrans(f->v[1], &v, &D_800A3394);
            d2 = v.vx;
            if (d2 < 0) {
                d2 = -d2;
            }
            d2 >>= 3;
            RotTrans(f->v[0], &v, &D_800A3394);
            d3 = v.vx;
            if (d3 < 0) {
                d3 = -d3;
            }
            d3 >>= 3;
            sz[0] = 0x80 - (D_800A3264 - sz[0]) * 2;
            sz[1] = 0x80 - (D_800A3264 - sz[1]) * 2;
            c0 = d0 + sz[0];
            c1 = d1 + sz[1];
            sz[2] = 0x80 - (D_800A3264 - sz[2]) * 2;
            sz[3] = 0x80 - (D_800A3264 - sz[3]) * 2;
            c3 = d2 + sz[2];
            c2 = d3 + sz[3];
            if (c0 > 0x80) {
                c0 = 0x80;
            } else if (c0 < 0) {
                c0 = 0;
            }
            if (c1 > 0x80) {
                c1 = 0x80;
            } else if (c1 < 0) {
                c1 = 0;
            }
            if (c2 > 0x80) {
                c2 = 0x80;
            } else if (c2 < 0) {
                c2 = 0;
            }
            if (c3 > 0x80) {
                c3 = 0x80;
            } else if (c3 < 0) {
                c3 = 0;
            }
            if (c0 + c1 + c2 + c3 == 0) {
                return;
            }
            if (c0 + c1 + c2 + c3 < 0x200) {
                gt->xy3 = ft->xy3;
                gt->xy2 = ft->xy2;
                gt->xy1 = ft->xy1;
                tex = (u16 *)((u8 *)D_800A3154 + f->tex);
                gt->xy0 = ft->xy0;
                gt->uv0 = tex[0];
                gt->uv1 = *(u32 *)(tex + 8);
                gt->uv2 = tex[4];
                gt->uv3 = tex[6];
                gt->r0 = c0;
                gt->g0 = c0;
                gt->b0 = c0;
                gt->r1 = c1;
                gt->g1 = c1;
                gt->b1 = c1;
                gt->r2 = c2;
                gt->g2 = c2;
                gt->b2 = c2;
                gt->r3 = c3;
                gt->g3 = c3;
                gt->b3 = c3;
                gt->clut = tex[12];
                *(u32 *)&gt2->r0 = *(u32 *)&gt->r0;
                gt2->xy0 = gt->xy0;
                *(u32 *)&gt2->uv0 = *(u32 *)&gt->uv0;
                *(u32 *)&gt2->r1 = *(u32 *)&gt->r1;
                gt2->xy1 = gt->xy1;
                gt2->uv1 = *(u32 *)(tex + 10);
                *(u32 *)&gt2->r2 = *(u32 *)&gt->r2;
                gt2->xy2 = gt->xy2;
                *(u32 *)&gt2->uv2 = *(u32 *)&gt->uv2;
                *(u32 *)&gt2->r3 = *(u32 *)&gt->r3;
                gt2->xy3 = gt->xy3;
                *(u32 *)&gt2->uv3 = *(u32 *)&gt->uv3;
                gt2->clut = tex[f->clut + 14];
                setlen(gt, 12);
                setcode(gt, 0x3C);
                setlen(gt2, 12);
                setcode(gt2, 0x3C);
                setSemiTrans(gt, 1);
                setSemiTrans(gt2, 1);
                ot = D_800A32E4 + D_800A326C;
                if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                    AddPrim(ot, gt2);
                }
                ot = D_800A32E4 + D_800A326C;
                if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                    AddPrim(ot, gt);
                }
                gt2++;
                D_800A3374 = gt2;
                return;
            }
        }
        tex = (u16 *)((u8 *)D_800A3154 + f->tex);
        ft->uv0 = tex[0];
        *(u32 *)&ft->uv1 = *(u32 *)(tex + 2);
        ft->uv2 = tex[4];
        ft->uv3 = tex[6];
        ot = D_800A32E4 + D_800A326C;
        ft->clut = tex[f->clut + 14];
        if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
            AddPrim(ot, ft);
        }
        D_800A31C4++;
    }
}
#endif

// NON_MATCHING: register allocation and scheduling
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/draw", func_8002BC04);
#else
void func_8002BC04(Unk8002DB90_Face *f) {
    Unk8002CE64_Prim *ft = D_800A3374;
    Unk8002B674_Prim *gt = D_800A3374;
    Unk8002B674_Prim *gt2 = gt + 1;
    u16 *tex;
    u32 *ot;
    VECTOR v;
    s32 sz[4];
    s32 d0, d1, d2, d3;
    s32 c0, c1, c2, c3;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &ft->xy0, &ft->xy1, &ft->xy3, &ft->xy2, &D_800A2EFC, &D_800A326C, &D_800A3394) > 0 && !(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = func_800293A4();
        sz[0] = func_800293F0();
        if (sz[0] < D_800A3264) {
            func_80070F7C(&sz[0], &sz[1], &sz[2], &sz[3]);
            sz[0] >>= 3;
            sz[1] >>= 3;
            sz[2] >>= 3;
            sz[3] >>= 3;
            RotTrans(f->v[3], &v, &D_800A3394);
            d0 = v.vx;
            if (d0 < 0) {
                d0 = -d0;
            }
            d0 >>= 3;
            RotTrans(f->v[2], &v, &D_800A3394);
            d1 = v.vx;
            if (d1 < 0) {
                d1 = -d1;
            }
            d1 >>= 3;
            RotTrans(f->v[1], &v, &D_800A3394);
            d2 = v.vx;
            if (d2 < 0) {
                d2 = -d2;
            }
            d2 >>= 3;
            RotTrans(f->v[0], &v, &D_800A3394);
            d3 = v.vx;
            if (d3 < 0) {
                d3 = -d3;
            }
            d3 >>= 3;
            sz[0] = 0x80 - (D_800A3264 - sz[0]) * 2;
            sz[1] = 0x80 - (D_800A3264 - sz[1]) * 2;
            c0 = d0 + sz[0];
            c1 = d1 + sz[1];
            sz[2] = 0x80 - (D_800A3264 - sz[2]) * 2;
            sz[3] = 0x80 - (D_800A3264 - sz[3]) * 2;
            c3 = d2 + sz[2];
            c2 = d3 + sz[3];
            if (c0 > 0x40) {
                c0 = 0x40;
            } else if (c0 < 0) {
                c0 = 0;
            }
            if (c1 > 0x40) {
                c1 = 0x40;
            } else if (c1 < 0) {
                c1 = 0;
            }
            if (c2 > 0x40) {
                c2 = 0x40;
            } else if (c2 < 0) {
                c2 = 0;
            }
            if (c3 > 0x40) {
                c3 = 0x40;
            } else if (c3 < 0) {
                c3 = 0;
            }
            if (c0 + c1 + c2 + c3 == 0) {
                return;
            }
            if (c0 + c1 + c2 + c3 < 0x100) {
                gt->xy3 = ft->xy3;
                gt->xy2 = ft->xy2;
                gt->xy1 = ft->xy1;
                tex = (u16 *)((u8 *)D_800A3154 + f->tex);
                gt->xy0 = ft->xy0;
                gt->uv0 = tex[0];
                gt->uv1 = *(u32 *)(tex + 8);
                gt->uv2 = tex[4];
                gt->uv3 = tex[6];
                gt->clut = tex[12];
                *(u32 *)&gt2->r0 = *(u32 *)&gt->r0;
                gt2->xy0 = gt->xy0;
                *(u32 *)&gt2->uv0 = *(u32 *)&gt->uv0;
                *(u32 *)&gt2->r1 = *(u32 *)&gt->r1;
                gt2->xy1 = gt->xy1;
                gt2->uv1 = *(u32 *)(tex + 10);
                *(u32 *)&gt2->r2 = *(u32 *)&gt->r2;
                gt2->xy2 = gt->xy2;
                *(u32 *)&gt2->uv2 = *(u32 *)&gt->uv2;
                *(u32 *)&gt2->r3 = *(u32 *)&gt->r3;
                gt2->xy3 = gt->xy3;
                *(u32 *)&gt2->uv3 = *(u32 *)&gt->uv3;
                gt2->clut = tex[f->clut + 14];
                gt2->r0 = c0;
                gt2->g0 = c0;
                gt2->b0 = c0;
                gt2->r1 = c1;
                gt2->g1 = c1;
                gt2->b1 = c1;
                gt2->r2 = c2;
                gt2->g2 = c2;
                gt2->b2 = c2;
                gt2->r3 = c3;
                gt2->g3 = c3;
                gt2->b3 = c3;
                c0 >>= 2;
                c1 >>= 2;
                c2 >>= 2;
                c3 >>= 2;
                gt->r0 = c0;
                gt->g0 = c0;
                gt->b0 = c0;
                gt->r1 = c1;
                gt->g1 = c1;
                gt->b1 = c1;
                gt->r2 = c2;
                gt->g2 = c2;
                gt->b2 = c2;
                gt->r3 = c3;
                gt->g3 = c3;
                gt->b3 = c3;
                setlen(gt, 12);
                setcode(gt, 0x3C);
                setlen(gt2, 12);
                setcode(gt2, 0x3C);
                setSemiTrans(gt, 1);
                setSemiTrans(gt2, 1);
                ot = D_800A32E4 + D_800A326C;
                if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                    AddPrim(ot, gt2);
                }
                ot = D_800A32E4 + D_800A326C;
                if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                    AddPrim(ot, gt);
                }
                gt2++;
                D_800A3374 = gt2;
                return;
            }
        }
        tex = (u16 *)((u8 *)D_800A3154 + f->tex);
        ft->uv0 = tex[0];
        *(u32 *)&ft->uv1 = *(u32 *)(tex + 2);
        ft->uv2 = tex[4];
        ft->uv3 = tex[6];
        setlen(ft, 9);
        setcode(ft, 0x2F);
        ot = D_800A32E4 + D_800A326C;
        ft->clut = tex[f->clut + 14];
        if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
            AddPrim(ot, ft);
        }
        ft++;
        D_800A3374 = ft;
    }
}
#endif

// NON_MATCHING: registers and scheduling; twin of func_8002B674
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/draw", func_8002C1D4);
#else
void func_8002C1D4(Unk8002DB90_Face *f) {
    Unk8002CE64_Prim *ft = D_800A31C4;
    Unk8002B674_Prim *gt = D_800A3374;
    Unk8002B674_Prim *gt2 = gt + 1;
    u16 *tex;
    u32 *ot;
    VECTOR v;
    s32 sz[4];
    s32 d0, d1, d2, d3;
    s32 c0, c1, c2, c3;

    D_800A326C = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &ft->xy0, &ft->xy1, &ft->xy3, &ft->xy2, &D_800A2EFC, &D_800A3394);
    if (!(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = func_800293A4();
        sz[0] = func_800293F0();
        if (sz[0] < D_800A3264) {
            func_80070F7C(&sz[0], &sz[1], &sz[2], &sz[3]);
            sz[0] >>= 3;
            sz[1] >>= 3;
            sz[2] >>= 3;
            sz[3] >>= 3;
            RotTrans(f->v[3], &v, &D_800A3394);
            d0 = v.vx;
            if (d0 < 0) {
                d0 = -d0;
            }
            d0 >>= 3;
            RotTrans(f->v[2], &v, &D_800A3394);
            d1 = v.vx;
            if (d1 < 0) {
                d1 = -d1;
            }
            d1 >>= 3;
            RotTrans(f->v[1], &v, &D_800A3394);
            d2 = v.vx;
            if (d2 < 0) {
                d2 = -d2;
            }
            d2 >>= 3;
            RotTrans(f->v[0], &v, &D_800A3394);
            d3 = v.vx;
            if (d3 < 0) {
                d3 = -d3;
            }
            d3 >>= 3;
            sz[0] = 0x80 - (D_800A3264 - sz[0]) * 2;
            sz[1] = 0x80 - (D_800A3264 - sz[1]) * 2;
            c0 = d0 + sz[0];
            c1 = d1 + sz[1];
            sz[2] = 0x80 - (D_800A3264 - sz[2]) * 2;
            sz[3] = 0x80 - (D_800A3264 - sz[3]) * 2;
            c3 = d2 + sz[2];
            c2 = d3 + sz[3];
            if (c0 > 0x80) {
                c0 = 0x80;
            } else if (c0 < 0) {
                c0 = 0;
            }
            if (c1 > 0x80) {
                c1 = 0x80;
            } else if (c1 < 0) {
                c1 = 0;
            }
            if (c2 > 0x80) {
                c2 = 0x80;
            } else if (c2 < 0) {
                c2 = 0;
            }
            if (c3 > 0x80) {
                c3 = 0x80;
            } else if (c3 < 0) {
                c3 = 0;
            }
            if (c0 + c1 + c2 + c3 == 0) {
                return;
            }
            if (c0 + c1 + c2 + c3 < 0x200) {
                gt->xy3 = ft->xy3;
                gt->xy2 = ft->xy2;
                gt->xy1 = ft->xy1;
                tex = (u16 *)((u8 *)D_800A3154 + f->tex);
                gt->xy0 = ft->xy0;
                gt->uv0 = tex[0];
                gt->uv1 = *(u32 *)(tex + 8);
                gt->uv2 = tex[4];
                gt->uv3 = tex[6];
                gt->r0 = c0;
                gt->g0 = c0;
                gt->b0 = c0;
                gt->r1 = c1;
                gt->g1 = c1;
                gt->b1 = c1;
                gt->r2 = c2;
                gt->g2 = c2;
                gt->b2 = c2;
                gt->r3 = c3;
                gt->g3 = c3;
                gt->b3 = c3;
                gt->clut = tex[12];
                *(u32 *)&gt2->r0 = *(u32 *)&gt->r0;
                gt2->xy0 = gt->xy0;
                *(u32 *)&gt2->uv0 = *(u32 *)&gt->uv0;
                *(u32 *)&gt2->r1 = *(u32 *)&gt->r1;
                gt2->xy1 = gt->xy1;
                gt2->uv1 = *(u32 *)(tex + 10);
                *(u32 *)&gt2->r2 = *(u32 *)&gt->r2;
                gt2->xy2 = gt->xy2;
                *(u32 *)&gt2->uv2 = *(u32 *)&gt->uv2;
                *(u32 *)&gt2->r3 = *(u32 *)&gt->r3;
                gt2->xy3 = gt->xy3;
                *(u32 *)&gt2->uv3 = *(u32 *)&gt->uv3;
                gt2->clut = tex[f->clut + 14];
                setlen(gt, 12);
                setcode(gt, 0x3C);
                setlen(gt2, 12);
                setcode(gt2, 0x3C);
                setSemiTrans(gt, 1);
                setSemiTrans(gt2, 1);
                ot = D_800A32E4 + D_800A326C;
                if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                    AddPrim(ot, gt2);
                }
                ot = D_800A32E4 + D_800A326C;
                if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                    AddPrim(ot, gt);
                }
                gt2++;
                D_800A3374 = gt2;
                return;
            }
        }
        tex = (u16 *)((u8 *)D_800A3154 + f->tex);
        ft->uv0 = tex[0];
        *(u32 *)&ft->uv1 = *(u32 *)(tex + 2);
        ft->uv2 = tex[4];
        ft->uv3 = tex[6];
        ot = D_800A32E4 + D_800A326C;
        ft->clut = tex[f->clut + 14];
        if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
            AddPrim(ot, ft);
        }
        D_800A31C4++;
    }
}
#endif

// NON_MATCHING: register allocation and scheduling
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/draw", func_8002C758);
#else
void func_8002C758(Unk8002DB90_Face *f) {
    Unk8002CE64_Prim *ft = D_800A3374;
    Unk8002B674_Prim *gt = D_800A3374;
    Unk8002B674_Prim *gt2 = gt + 1;
    u16 *tex;
    u32 *ot;
    VECTOR v;
    s32 sz[4];
    s32 d0, d1, d2, d3;
    s32 c0, c1, c2, c3;

    D_800A326C = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &ft->xy0, &ft->xy1, &ft->xy3, &ft->xy2, &D_800A2EFC, &D_800A3394);
    if (!(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = func_800293A4();
        sz[0] = func_800293F0();
        if (sz[0] < D_800A3264) {
            func_80070F7C(&sz[0], &sz[1], &sz[2], &sz[3]);
            sz[0] >>= 3;
            sz[1] >>= 3;
            sz[2] >>= 3;
            sz[3] >>= 3;
            RotTrans(f->v[3], &v, &D_800A3394);
            d0 = v.vx;
            if (d0 < 0) {
                d0 = -d0;
            }
            d0 >>= 3;
            RotTrans(f->v[2], &v, &D_800A3394);
            d1 = v.vx;
            if (d1 < 0) {
                d1 = -d1;
            }
            d1 >>= 3;
            RotTrans(f->v[1], &v, &D_800A3394);
            d2 = v.vx;
            if (d2 < 0) {
                d2 = -d2;
            }
            d2 >>= 3;
            RotTrans(f->v[0], &v, &D_800A3394);
            d3 = v.vx;
            if (d3 < 0) {
                d3 = -d3;
            }
            d3 >>= 3;
            sz[0] = 0x80 - (D_800A3264 - sz[0]) * 2;
            sz[1] = 0x80 - (D_800A3264 - sz[1]) * 2;
            c0 = d0 + sz[0];
            c1 = d1 + sz[1];
            sz[2] = 0x80 - (D_800A3264 - sz[2]) * 2;
            sz[3] = 0x80 - (D_800A3264 - sz[3]) * 2;
            c3 = d2 + sz[2];
            c2 = d3 + sz[3];
            if (c0 > 0x40) {
                c0 = 0x40;
            } else if (c0 < 0) {
                c0 = 0;
            }
            if (c1 > 0x40) {
                c1 = 0x40;
            } else if (c1 < 0) {
                c1 = 0;
            }
            if (c2 > 0x40) {
                c2 = 0x40;
            } else if (c2 < 0) {
                c2 = 0;
            }
            if (c3 > 0x40) {
                c3 = 0x40;
            } else if (c3 < 0) {
                c3 = 0;
            }
            if (c0 + c1 + c2 + c3 == 0) {
                return;
            }
            if (c0 + c1 + c2 + c3 < 0x100) {
                gt->xy3 = ft->xy3;
                gt->xy2 = ft->xy2;
                gt->xy1 = ft->xy1;
                tex = (u16 *)((u8 *)D_800A3154 + f->tex);
                gt->xy0 = ft->xy0;
                gt->uv0 = tex[0];
                gt->uv1 = *(u32 *)(tex + 8);
                gt->uv2 = tex[4];
                gt->uv3 = tex[6];
                gt->clut = tex[12];
                *(u32 *)&gt2->r0 = *(u32 *)&gt->r0;
                gt2->xy0 = gt->xy0;
                *(u32 *)&gt2->uv0 = *(u32 *)&gt->uv0;
                *(u32 *)&gt2->r1 = *(u32 *)&gt->r1;
                gt2->xy1 = gt->xy1;
                gt2->uv1 = *(u32 *)(tex + 10);
                *(u32 *)&gt2->r2 = *(u32 *)&gt->r2;
                gt2->xy2 = gt->xy2;
                *(u32 *)&gt2->uv2 = *(u32 *)&gt->uv2;
                *(u32 *)&gt2->r3 = *(u32 *)&gt->r3;
                gt2->xy3 = gt->xy3;
                *(u32 *)&gt2->uv3 = *(u32 *)&gt->uv3;
                gt2->clut = tex[f->clut + 14];
                gt2->r0 = c0;
                gt2->g0 = c0;
                gt2->b0 = c0;
                gt2->r1 = c1;
                gt2->g1 = c1;
                gt2->b1 = c1;
                gt2->r2 = c2;
                gt2->g2 = c2;
                gt2->b2 = c2;
                gt2->r3 = c3;
                gt2->g3 = c3;
                gt2->b3 = c3;
                c0 >>= 2;
                c1 >>= 2;
                c2 >>= 2;
                c3 >>= 2;
                gt->r0 = c0;
                gt->g0 = c0;
                gt->b0 = c0;
                gt->r1 = c1;
                gt->g1 = c1;
                gt->b1 = c1;
                gt->r2 = c2;
                gt->g2 = c2;
                gt->b2 = c2;
                gt->r3 = c3;
                gt->g3 = c3;
                gt->b3 = c3;
                setlen(gt, 12);
                setcode(gt, 0x3C);
                setlen(gt2, 12);
                setcode(gt2, 0x3C);
                setSemiTrans(gt, 1);
                setSemiTrans(gt2, 1);
                ot = D_800A32E4 + D_800A326C;
                if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                    AddPrim(ot, gt2);
                }
                ot = D_800A32E4 + D_800A326C;
                if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                    AddPrim(ot, gt);
                }
                gt2++;
                D_800A3374 = gt2;
                return;
            }
        }
        tex = (u16 *)((u8 *)D_800A3154 + f->tex);
        ft->uv0 = tex[0];
        *(u32 *)&ft->uv1 = *(u32 *)(tex + 2);
        ft->uv2 = tex[4];
        ft->uv3 = tex[6];
        setlen(ft, 9);
        setcode(ft, 0x2F);
        ot = D_800A32E4 + D_800A326C;
        ft->clut = tex[f->clut + 14];
        if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
            AddPrim(ot, ft);
        }
        ft++;
        D_800A3374 = ft;
    }
}
#endif

void func_8002CD18(Unk8002DB90_Face *f) {
    Unk8002CE64_Prim *prim = D_800A31C4;
    u16 *tex;
    u32 *ot;

    D_800A326C = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &D_800A2EFC, &D_800A3394);
    if (!(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = func_800293A4();
        tex = (u16 *)((u8 *)D_800A3154 + f->tex);
        prim->uv0 = tex[0];
        *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->uv3 = tex[6];
        prim->clut = tex[f->clut + 14];
        ot = D_800A32E4 + D_800A326C;
        if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
            AddPrim(ot, prim);
        }
        D_800A31C4++;
    }
}

void func_8002CE64(Unk8002DB90_Face *f) {
    Unk8002CE64_Prim *prim = D_800A31C4;
    u16 *tex;
    u32 *ot;

    D_800A326C = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &D_800A2EFC, &D_800A3394);
    if (!(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = func_800293A4();
        tex = (u16 *)((u8 *)D_800A3154 + f->tex);
        prim->uv1 = tex[0];
        prim->uv0 = tex[2];
        prim->uv3 = tex[4];
        prim->uv2 = tex[6];
        prim->clut = tex[f->clut + 14];
        prim->tpage = tex[3];
        ot = D_800A32E4 + D_800A326C;
        if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
            AddPrim(ot, prim);
        }
        D_800A31C4++;
    }
}

// NON_MATCHING: only the texture base load: the original reads D_800A3154 as a struct field (as if declared as a struct in this file), which keeps the load early in v1
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/draw", func_8002CFBC);
#else
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
    u16 uv0;
    u16 clut;
    u8 r1, g1, b1, p1;
    s32 xy1;
    u32 uv1;
    u8 r2, g2, b2, p2;
    s32 xy2;
    u16 uv2;
    u16 pad;
} Unk8002CFBC_Prim;

extern s32 func_80029334(void);
extern void func_80070F5C(s32 *sz0, s32 *sz1, s32 *sz2);
extern s32 RotTrans(SVECTOR *v, VECTOR *r, s32 *flag);

void func_8002CFBC(Unk8002DB90_Face *f) {
    Unk8002DB90_Prim *ft = D_800A3374;
    Unk8002CFBC_Prim *gt = D_800A3374;
    Unk8002CFBC_Prim *gt2 = gt + 1;
    u16 *tex;
    VECTOR v;
    s32 sz0, sz1, sz2;
    s32 c0, c1, c2;

    if (RotNclip3(f->v[2], f->v[1], f->v[0], &ft->xy0, &ft->xy1, &ft->xy2, &D_800A2EFC, &D_800A326C, &D_800A3394) > 0 && !(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = func_800292FC();
        sz0 = func_80029334();
        if (sz0 < D_800A3264) {
            func_80070F5C(&sz0, &sz1, &sz2);
            sz0 >>= 3;
            sz1 >>= 3;
            sz2 >>= 3;
            RotTrans(f->v[2], &v, &D_800A3394);
            c0 = abs(v.vx) >> 3;
            RotTrans(f->v[1], &v, &D_800A3394);
            c1 = abs(v.vx) >> 3;
            RotTrans(f->v[0], &v, &D_800A3394);
            c2 = abs(v.vx) >> 3;
            sz0 = 0x80 - (D_800A3264 - sz0) * 2;
            sz1 = 0x80 - (D_800A3264 - sz1) * 2;
            sz2 = 0x80 - (D_800A3264 - sz2) * 2;
            c0 += sz0;
            c1 += sz1;
            c2 += sz2;
            if (c0 > 0x80) {
                c0 = 0x80;
            } else if (c0 < 0) {
                c0 = 0;
            }
            if (c1 > 0x80) {
                c1 = 0x80;
            } else if (c1 < 0) {
                c1 = 0;
            }
            if (c2 > 0x80) {
                c2 = 0x80;
            } else if (c2 < 0) {
                c2 = 0;
            }
            if (c0 + c1 + c2 == 0) {
                return;
            }
            if (c0 + c1 + c2 < 0x180) {
                tex = (u16 *)((u8 *)D_800A3154 + f->tex);
                gt->xy2 = ft->xy2;
                gt->xy1 = ft->xy1;
                gt->xy0 = ft->xy0;
                gt->uv0 = tex[0];
                gt->uv1 = *(u32 *)(tex + 8);
                gt->uv2 = tex[4];
                gt->clut = tex[12];
                gt->r0 = c0;
                gt->g0 = c0;
                gt->b0 = c0;
                gt->r1 = c1;
                gt->g1 = c1;
                gt->b1 = c1;
                gt->r2 = c2;
                gt->g2 = c2;
                gt->b2 = c2;
                *(u32 *)&gt2->r0 = *(u32 *)&gt->r0;
                gt2->xy0 = gt->xy0;
                *(u32 *)&gt2->uv0 = *(u32 *)&gt->uv0;
                *(u32 *)&gt2->r1 = *(u32 *)&gt->r1;
                gt2->xy1 = gt->xy1;
                gt2->uv1 = *(u32 *)(tex + 10);
                *(u32 *)&gt2->r2 = *(u32 *)&gt->r2;
                gt2->xy2 = gt->xy2;
                *(u32 *)&gt2->uv2 = *(u32 *)&gt->uv2;
                gt2->clut = tex[f->clut + 14];
                setlen(gt, 9);
                setcode(gt, 0x34);
                setlen(gt2, 9);
                setcode(gt2, 0x34);
                setSemiTrans(gt, 1);
                setSemiTrans(gt2, 1);
                if (D_800A32E4 + D_800A326C >= D_800A32E4 && D_800A32E4 + D_800A326C < D_800A32E4 + 0x9FF) {
                    AddPrim(D_800A32E4 + D_800A326C, gt2);
                }
                if (D_800A32E4 + D_800A326C >= D_800A32E4 && D_800A32E4 + D_800A326C < D_800A32E4 + 0x9FF) {
                    AddPrim(D_800A32E4 + D_800A326C, gt);
                }
                gt2++;
                D_800A3374 = gt2;
                return;
            }
        }
        tex = (u16 *)((u8 *)D_800A3154 + f->tex);
        ft->uv0 = tex[0];
        ft->uv1 = *(u32 *)(tex + 2);
        ft->uv2 = tex[4];
        ft->clut = tex[f->clut + 14];
        setlen(ft, 7);
        setcode(ft, 0x25);
        if (D_800A32E4 + D_800A326C >= D_800A32E4 && D_800A32E4 + D_800A326C < D_800A32E4 + 0x9FF) {
            AddPrim(D_800A32E4 + D_800A326C, ft);
        }
        ft++;
        D_800A3374 = ft;
    }
}
#endif

void func_8002D46C(Unk8002DB90_Face *f) {
    Unk8002DB90_Prim *prim = D_800A3374;
    u16 *tex;
    u32 *ot;

    if (RotNclip3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800A2EFC, &D_800A326C, &D_800A3394) > 0 && !(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = func_800292FC();
        tex = (u16 *)((u8 *)D_800A3154 + f->tex);
        prim->uv0 = tex[0];
        prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->clut = tex[f->clut + 14];
        setlen(prim, 7);
        setcode(prim, 0x27);
        ot = D_800A32E4 + D_800A326C;
        if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
            AddPrim(ot, prim);
        }
        prim++;
        D_800A3374 = prim;
    }
}

// NON_MATCHING: registers and scheduling; twin of func_8002CFBC
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/draw", func_8002D5B4);
#else
void func_8002D5B4(Unk8002DB90_Face *f) {
    Unk8002DB90_Prim *ft = D_800A3374;
    Unk8002CFBC_Prim *gt = D_800A3374;
    Unk8002CFBC_Prim *gt2 = gt + 1;
    u16 *tex;
    u32 *ot;
    VECTOR v;
    s32 sz[3];
    s32 d0, d1, d2;
    s32 c0, c1, c2;

    D_800A326C = RotTransPers3(f->v[2], f->v[1], f->v[0], &ft->xy0, &ft->xy1, &ft->xy2, &D_800A2EFC, &D_800A3394);
    if (!(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = func_800292FC();
        sz[0] = func_80029334();
        if (sz[0] < D_800A3264) {
            func_80070F5C(&sz[0], &sz[1], &sz[2]);
            sz[0] >>= 3;
            sz[1] >>= 3;
            sz[2] >>= 3;
            RotTrans(f->v[2], &v, &D_800A3394);
            d0 = v.vx;
            if (d0 < 0) {
                d0 = -d0;
            }
            d0 >>= 3;
            RotTrans(f->v[1], &v, &D_800A3394);
            d1 = v.vx;
            if (d1 < 0) {
                d1 = -d1;
            }
            d1 >>= 3;
            RotTrans(f->v[0], &v, &D_800A3394);
            d2 = v.vx;
            if (d2 < 0) {
                d2 = -d2;
            }
            d2 >>= 3;
            sz[0] = 0x80 - (D_800A3264 - sz[0]) * 2;
            c0 = d0 + sz[0];
            sz[1] = 0x80 - (D_800A3264 - sz[1]) * 2;
            sz[2] = 0x80 - (D_800A3264 - sz[2]) * 2;
            c1 = d1 + sz[1];
            c2 = d2 + sz[2];
            if (c0 > 0x80) {
                c0 = 0x80;
            } else if (c0 < 0) {
                c0 = 0;
            }
            if (c1 > 0x80) {
                c1 = 0x80;
            } else if (c1 < 0) {
                c1 = 0;
            }
            if (c2 > 0x80) {
                c2 = 0x80;
            } else if (c2 < 0) {
                c2 = 0;
            }
            if (c0 + c1 + c2 == 0) {
                return;
            }
            if (c0 + c1 + c2 < 0x180) {
                gt->xy2 = ft->xy2;
                gt->xy1 = ft->xy1;
                tex = (u16 *)((u8 *)D_800A3154 + f->tex);
                gt->xy0 = ft->xy0;
                gt->uv0 = tex[0];
                gt->uv1 = *(u32 *)(tex + 8);
                gt->uv2 = tex[4];
                gt->r0 = c0;
                gt->g0 = c0;
                gt->b0 = c0;
                gt->r1 = c1;
                gt->g1 = c1;
                gt->b1 = c1;
                gt->r2 = c2;
                gt->g2 = c2;
                gt->b2 = c2;
                gt->clut = tex[12];
                *(u32 *)&gt2->r0 = *(u32 *)&gt->r0;
                gt2->xy0 = gt->xy0;
                *(u32 *)&gt2->uv0 = *(u32 *)&gt->uv0;
                *(u32 *)&gt2->r1 = *(u32 *)&gt->r1;
                gt2->xy1 = gt->xy1;
                gt2->uv1 = *(u32 *)(tex + 10);
                *(u32 *)&gt2->r2 = *(u32 *)&gt->r2;
                gt2->xy2 = gt->xy2;
                *(u32 *)&gt2->uv2 = *(u32 *)&gt->uv2;
                gt2->clut = tex[f->clut + 14];
                setlen(gt, 9);
                setcode(gt, 0x34);
                setlen(gt2, 9);
                setcode(gt2, 0x34);
                setSemiTrans(gt, 1);
                setSemiTrans(gt2, 1);
                ot = D_800A32E4 + D_800A326C;
                if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                    AddPrim(ot, gt2);
                }
                ot = D_800A32E4 + D_800A326C;
                if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                    AddPrim(ot, gt);
                }
                gt2++;
                D_800A3374 = gt2;
                return;
            }
        }
        tex = (u16 *)((u8 *)D_800A3154 + f->tex);
        ft->uv0 = tex[0];
        ft->uv1 = *(u32 *)(tex + 2);
        ft->uv2 = tex[4];
        setlen(ft, 7);
        setcode(ft, 0x25);
        ot = D_800A32E4 + D_800A326C;
        ft->clut = tex[f->clut + 14];
        if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
            AddPrim(ot, ft);
        }
        ft++;
        D_800A3374 = ft;
    }
}
#endif

void func_8002DA54(Unk8002DB90_Face *f) {
    Unk8002DB90_Prim *prim = D_800A3374;
    u16 *tex;
    u32 *ot;

    D_800A326C = RotTransPers3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800A2EFC, &D_800A3394);
    if (!(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = func_800292FC();
        tex = (u16 *)((u8 *)D_800A3154 + f->tex);
        prim->uv0 = tex[0];
        prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->clut = tex[f->clut + 14];
        setlen(prim, 7);
        setcode(prim, 0x27);
        ot = D_800A32E4 + D_800A326C;
        if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
            AddPrim(ot, prim);
        }
        prim++;
        D_800A3374 = prim;
    }
}

void func_8002DB90(Unk8002DB90_Face *f) {
    Unk8002DB90_Prim *prim = D_800A3374;
    u16 *tex;
    u32 *ot;

    D_800A326C = RotTransPers3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800A2EFC, &D_800A3394);
    if (!(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = func_800292FC();
        tex = (u16 *)((u8 *)D_800A3154 + f->tex);
        prim->uv0 = tex[0];
        prim->uv1 = *(u32 *)(tex + 2);
        prim->uv2 = tex[4];
        prim->clut = tex[f->clut + 14];
        setlen(prim, 7);
        setcode(prim, 0x25);
        ot = D_800A32E4 + D_800A326C;
        if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
            AddPrim(ot, prim);
        }
        prim++;
        D_800A3374 = prim;
    }
}

extern s16 D_800A2A22;
extern Unk8002CE64_Prim *D_800A30A4;

void func_8002DCCC(Unk8002DB90_Face *f) {
    Unk8002CE64_Prim *prim = D_800A30A4;
    u16 *tex;
    u32 *ot;
    s32 z;
    s16 c;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &D_800A2EFC, &D_800A326C, &D_800A3394) > 0 && !(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = z = func_800293A4();
        if (z > D_800A2A22) {
            c = (0x100 - (z - D_800A2A22)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            tex = (u16 *)((u8 *)D_800A3154 + f->tex);
            prim->uv0 = tex[0];
            *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
            prim->uv2 = tex[4];
            prim->uv3 = tex[6];
            prim->clut = tex[f->clut + 14];
            prim->r0 = c;
            prim->g0 = c;
            prim->b0 = c;
            ot = D_800A32E4 + D_800A326C;
            if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                AddPrim(ot, prim);
            }
            D_800A30A4++;
        }
    }
}

void func_8002DE8C(Unk8002DB90_Face *f) {
    Unk8002CE64_Prim *prim = D_800A3374;
    u16 *tex;
    u32 *ot;
    s32 z;
    s16 c;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &D_800A2EFC, &D_800A326C, &D_800A3394) > 0 && !(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = z = func_800293A4();
        if (z > D_800A2A22) {
            c = (0x100 - (z - D_800A2A22)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            tex = (u16 *)((u8 *)D_800A3154 + f->tex);
            prim->uv0 = tex[0];
            *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
            prim->uv2 = tex[4];
            prim->uv3 = tex[6];
            prim->clut = tex[f->clut + 14];
            prim->r0 = c;
            prim->g0 = c;
            prim->b0 = c;
            setlen(prim, 9);
            setcode(prim, 0x2E);
            ot = D_800A32E4 + D_800A326C;
            if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                AddPrim(ot, prim);
            }
            prim++;
            D_800A3374 = prim;
        }
    }
}

void func_8002E050(Unk8002DB90_Face *f) {
    Unk8002CE64_Prim *prim = D_800A30A4;
    u16 *tex;
    u32 *ot;
    s32 z;
    s16 c;

    D_800A326C = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &D_800A2EFC, &D_800A3394);
    if (!(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = z = func_800293A4();
        if (z > D_800A2A22) {
            c = (0x100 - (z - D_800A2A22)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            tex = (u16 *)((u8 *)D_800A3154 + f->tex);
            prim->uv0 = tex[0];
            *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
            prim->uv2 = tex[4];
            prim->uv3 = tex[6];
            prim->clut = tex[f->clut + 14];
            prim->r0 = c;
            prim->g0 = c;
            prim->b0 = c;
            ot = D_800A32E4 + D_800A326C;
            if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                AddPrim(ot, prim);
            }
            D_800A30A4++;
        }
    }
}

void func_8002E204(Unk8002DB90_Face *f) {
    Unk8002CE64_Prim *prim = D_800A3374;
    u16 *tex;
    u32 *ot;
    s32 z;
    s16 c;

    D_800A326C = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &D_800A2EFC, &D_800A3394);
    if (!(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = z = func_800293A4();
        if (z > D_800A2A22) {
            c = (0x100 - (z - D_800A2A22)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            tex = (u16 *)((u8 *)D_800A3154 + f->tex);
            prim->uv0 = tex[0];
            *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
            prim->uv2 = tex[4];
            prim->uv3 = tex[6];
            prim->clut = tex[f->clut + 14];
            prim->r0 = c;
            prim->g0 = c;
            prim->b0 = c;
            setlen(prim, 9);
            setcode(prim, 0x2E);
            ot = D_800A32E4 + D_800A326C;
            if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                AddPrim(ot, prim);
            }
            prim++;
            D_800A3374 = prim;
        }
    }
}

void func_8002E3BC(Unk8002DB90_Face *f) {
    Unk8002CE64_Prim *prim = D_800A30A4;
    u16 *tex;
    u32 *ot;
    s32 z;
    s16 c;

    D_800A326C = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &D_800A2EFC, &D_800A3394);
    if (!(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = z = func_800293A4();
        if (z > D_800A2A22) {
            c = (0x100 - (z - D_800A2A22)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            tex = (u16 *)((u8 *)D_800A3154 + f->tex);
            prim->uv0 = tex[0];
            *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
            prim->uv2 = tex[4];
            prim->uv3 = tex[6];
            prim->clut = tex[f->clut + 14];
            prim->r0 = c;
            prim->g0 = c;
            prim->b0 = c;
            ot = D_800A32E4 + D_800A326C;
            if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                AddPrim(ot, prim);
            }
            D_800A30A4++;
        }
    }
}

void func_8002E570(Unk8002DB90_Face *f) {
    Unk8002CE64_Prim *prim = D_800A30A4;
    u16 *tex;
    u32 *ot;
    s32 z;
    s16 c;

    D_800A326C = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &D_800A2EFC, &D_800A3394);
    if (!(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = z = func_800293A4();
        if (z > D_800A2A22) {
            c = (0x100 - (z - D_800A2A22)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            tex = (u16 *)((u8 *)D_800A3154 + f->tex);
            prim->uv1 = tex[0];
            prim->uv0 = tex[2];
            prim->uv3 = tex[4];
            prim->uv2 = tex[6];
            prim->clut = tex[f->clut + 14];
            prim->tpage = tex[3];
            prim->r0 = c;
            prim->g0 = c;
            prim->b0 = c;
            ot = D_800A32E4 + D_800A326C;
            if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                AddPrim(ot, prim);
            }
            D_800A30A4++;
        }
    }
}

void func_8002E730(Unk8002DB90_Face *f) {
    Unk8002DB90_Prim *prim = D_800A3374;
    u16 *tex;
    u32 *ot;
    s32 z;
    s16 c;

    if (RotNclip3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800A2EFC, &D_800A326C, &D_800A3394) > 0 && !(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = z = func_800292FC();
        if (z > D_800A2A22) {
            c = (0x100 - (z - D_800A2A22)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            tex = (u16 *)((u8 *)D_800A3154 + f->tex);
            prim->uv0 = tex[0];
            prim->uv1 = *(u32 *)(tex + 2);
            prim->uv2 = tex[4];
            prim->clut = tex[f->clut + 14];
            prim->r0 = c;
            prim->g0 = c;
            prim->b0 = c;
            setlen(prim, 7);
            setcode(prim, 0x24);
            ot = D_800A32E4 + D_800A326C;
            if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                AddPrim(ot, prim);
            }
            prim++;
            D_800A3374 = prim;
        }
    }
}

void func_8002E8D4(Unk8002DB90_Face *f) {
    Unk8002DB90_Prim *prim = D_800A3374;
    u16 *tex;
    u32 *ot;
    s32 z;
    s16 c;

    if (RotNclip3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800A2EFC, &D_800A326C, &D_800A3394) > 0 && !(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = z = func_800292FC();
        if (z > D_800A2A22) {
            c = (0x100 - (z - D_800A2A22)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            tex = (u16 *)((u8 *)D_800A3154 + f->tex);
            prim->uv0 = tex[0];
            prim->uv1 = *(u32 *)(tex + 2);
            prim->uv2 = tex[4];
            prim->clut = tex[f->clut + 14];
            prim->r0 = c;
            prim->g0 = c;
            prim->b0 = c;
            setlen(prim, 7);
            setcode(prim, 0x26);
            ot = D_800A32E4 + D_800A326C;
            if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                AddPrim(ot, prim);
            }
            prim++;
            D_800A3374 = prim;
        }
    }
}

void func_8002EA78(Unk8002DB90_Face *f) {
    Unk8002DB90_Prim *prim = D_800A3374;
    u16 *tex;
    u32 *ot;
    s32 z;
    s16 c;

    D_800A326C = RotTransPers3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800A2EFC, &D_800A3394);
    if (!(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = z = func_800292FC();
        if (z > D_800A2A22) {
            c = (0x100 - (z - D_800A2A22)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            tex = (u16 *)((u8 *)D_800A3154 + f->tex);
            prim->uv0 = tex[0];
            prim->uv1 = *(u32 *)(tex + 2);
            prim->uv2 = tex[4];
            prim->clut = tex[f->clut + 14];
            prim->r0 = c;
            prim->g0 = c;
            prim->b0 = c;
            setlen(prim, 7);
            setcode(prim, 0x24);
            ot = D_800A32E4 + D_800A326C;
            if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                AddPrim(ot, prim);
            }
            prim++;
            D_800A3374 = prim;
        }
    }
}

void func_8002EC10(Unk8002DB90_Face *f) {
    Unk8002DB90_Prim *prim = D_800A3374;
    u16 *tex;
    u32 *ot;
    s32 z;
    s16 c;

    D_800A326C = RotTransPers3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800A2EFC, &D_800A3394);
    if (!(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = z = func_800292FC();
        if (z > D_800A2A22) {
            c = (0x100 - (z - D_800A2A22)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            tex = (u16 *)((u8 *)D_800A3154 + f->tex);
            prim->uv0 = tex[0];
            prim->uv1 = *(u32 *)(tex + 2);
            prim->uv2 = tex[4];
            prim->clut = tex[f->clut + 14];
            prim->r0 = c;
            prim->g0 = c;
            prim->b0 = c;
            setlen(prim, 7);
            setcode(prim, 0x26);
            ot = D_800A32E4 + D_800A326C;
            if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                AddPrim(ot, prim);
            }
            prim++;
            D_800A3374 = prim;
        }
    }
}

void func_8002EDA8(Unk8002DB90_Face *f) {
    Unk8002DB90_Prim *prim = D_800A3374;
    u16 *tex;
    u32 *ot;
    s32 z;
    s16 c;

    D_800A326C = RotTransPers3(f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800A2EFC, &D_800A3394);
    if (!(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = z = func_800292FC();
        if (z > D_800A2A22) {
            c = (0x100 - (z - D_800A2A22)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            tex = (u16 *)((u8 *)D_800A3154 + f->tex);
            prim->uv0 = tex[0];
            prim->uv1 = *(u32 *)(tex + 2);
            prim->uv2 = tex[4];
            prim->clut = tex[f->clut + 14];
            prim->r0 = c;
            prim->g0 = c;
            prim->b0 = c;
            setlen(prim, 7);
            setcode(prim, 0x24);
            ot = D_800A32E4 + D_800A326C;
            if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                AddPrim(ot, prim);
            }
            prim++;
            D_800A3374 = prim;
        }
    }
}

// NON_MATCHING: register allocation and scheduling
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/draw", func_8002EF40);
#else
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
    u16 uv0;
    u16 clut;
    u8 r1, g1, b1, p1;
    s32 xy1;
    u16 uv1;
    u16 tpage;
    u8 r2, g2, b2, p2;
    s32 xy2;
    u16 uv2;
    u16 pad2;
    u8 r3, g3, b3, p3;
    s32 xy3;
    u16 uv3;
    u16 pad3;
} Unk8002EF40_Prim;

void func_8002EF40(Unk8002DB90_Face *f) {
    Unk8002CE64_Prim *ft = D_800A31C4;
    Unk8002EF40_Prim *gt = D_800A3374;
    Unk8002EF40_Prim *gt2 = gt + 1;
    u16 *tex;
    u32 *ot;
    VECTOR v;
    s32 sz[4];
    s32 d0, d1, d2, d3;
    s32 c0, c1, c2, c3;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &ft->xy0, &ft->xy1, &ft->xy3, &ft->xy2, &D_800A2EFC, &D_800A326C, &D_800A3394) > 0 && !(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = func_800293A4();
        sz[0] = func_800293F0();
        if (sz[0] < D_800A3264) {
            func_80070F7C(&sz[0], &sz[1], &sz[2], &sz[3]);
            sz[0] >>= 3;
            sz[1] >>= 3;
            sz[2] >>= 3;
            sz[3] >>= 3;
            RotTrans(f->v[3], &v, &D_800A3394);
            d0 = v.vx;
            if (d0 < 0) {
                d0 = -d0;
            }
            d0 >>= 3;
            RotTrans(f->v[2], &v, &D_800A3394);
            d1 = v.vx;
            if (d1 < 0) {
                d1 = -d1;
            }
            d1 >>= 3;
            RotTrans(f->v[1], &v, &D_800A3394);
            d2 = v.vx;
            if (d2 < 0) {
                d2 = -d2;
            }
            d2 >>= 3;
            RotTrans(f->v[0], &v, &D_800A3394);
            d3 = v.vx;
            if (d3 < 0) {
                d3 = -d3;
            }
            d3 >>= 3;
            sz[0] = 0x80 - (D_800A3264 - sz[0]) * 2;
            sz[1] = 0x80 - (D_800A3264 - sz[1]) * 2;
            c0 = d0 + sz[0];
            c1 = d1 + sz[1];
            sz[2] = 0x80 - (D_800A3264 - sz[2]) * 2;
            sz[3] = 0x80 - (D_800A3264 - sz[3]) * 2;
            c3 = d2 + sz[2];
            c2 = d3 + sz[3];
            if (c0 > 0x80) {
                c0 = 0x80;
            } else if (c0 < 0) {
                c0 = 0;
            }
            if (c1 > 0x80) {
                c1 = 0x80;
            } else if (c1 < 0) {
                c1 = 0;
            }
            if (c2 > 0x80) {
                c2 = 0x80;
            } else if (c2 < 0) {
                c2 = 0;
            }
            if (c3 > 0x80) {
                c3 = 0x80;
            } else if (c3 < 0) {
                c3 = 0;
            }
            if (c0 + c1 + c2 + c3 == 0) {
                return;
            }
            if (c0 + c1 + c2 + c3 < 0x200) {
                gt->xy3 = ft->xy3;
                gt->xy2 = ft->xy2;
                gt->xy1 = ft->xy1;
                tex = (u16 *)((u8 *)D_800A3154 + f->tex);
                gt->xy0 = ft->xy0;
                gt->uv1 = tex[0];
                gt->uv0 = tex[2];
                gt->uv3 = tex[4];
                gt->uv2 = tex[6];
                gt->tpage = tex[9];
                gt->r0 = c0;
                gt->g0 = c0;
                gt->b0 = c0;
                gt->r1 = c1;
                gt->g1 = c1;
                gt->b1 = c1;
                gt->r2 = c2;
                gt->g2 = c2;
                gt->b2 = c2;
                gt->r3 = c3;
                gt->g3 = c3;
                gt->b3 = c3;
                gt->clut = tex[12];
                *(u32 *)&gt2->r0 = *(u32 *)&gt->r0;
                gt2->xy0 = gt->xy0;
                *(u32 *)&gt2->uv0 = *(u32 *)&gt->uv0;
                *(u32 *)&gt2->r1 = *(u32 *)&gt->r1;
                gt2->xy1 = gt->xy1;
                *(u32 *)&gt2->uv1 = *(u32 *)&gt->uv1;
                *(u32 *)&gt2->r2 = *(u32 *)&gt->r2;
                gt2->xy2 = gt->xy2;
                *(u32 *)&gt2->uv2 = *(u32 *)&gt->uv2;
                *(u32 *)&gt2->r3 = *(u32 *)&gt->r3;
                gt2->xy3 = gt->xy3;
                *(u32 *)&gt2->uv3 = *(u32 *)&gt->uv3;
                gt2->tpage = tex[11];
                gt2->clut = tex[f->clut + 14];
                setlen(gt, 12);
                setcode(gt, 0x3C);
                setlen(gt2, 12);
                setcode(gt2, 0x3C);
                setSemiTrans(gt, 1);
                setSemiTrans(gt2, 1);
                ot = D_800A32E4 + D_800A326C;
                if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                    AddPrim(ot, gt2);
                }
                ot = D_800A32E4 + D_800A326C;
                if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                    AddPrim(ot, gt);
                }
                gt2++;
                D_800A3374 = gt2;
                return;
            }
        }
        tex = (u16 *)((u8 *)D_800A3154 + f->tex);
        ft->uv1 = tex[0];
        ft->uv0 = tex[2];
        ft->uv3 = tex[4];
        ft->uv2 = tex[6];
        ft->clut = tex[f->clut + 14];
        ot = D_800A32E4 + D_800A326C;
        ft->tpage = tex[3];
        if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
            AddPrim(ot, ft);
        }
        D_800A31C4++;
    }
}
#endif

void func_8002F4F4(Unk8002DB90_Face *f) {
    Unk8002CE64_Prim *prim = D_800A30A4;
    u16 *tex;
    u32 *ot;
    s32 z;
    s16 c;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &D_800A2EFC, &D_800A326C, &D_800A3394) > 0 && !(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = z = func_800293A4();
        if (z > D_800A2A22) {
            c = (0x100 - (z - D_800A2A22)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            tex = (u16 *)((u8 *)D_800A3154 + f->tex);
            prim->uv1 = tex[0];
            prim->uv0 = tex[2];
            prim->uv3 = tex[4];
            prim->uv2 = tex[6];
            prim->clut = tex[f->clut + 14];
            prim->tpage = tex[3];
            prim->r0 = c;
            prim->g0 = c;
            prim->b0 = c;
            ot = D_800A32E4 + D_800A326C;
            if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                AddPrim(ot, prim);
            }
            D_800A30A4++;
        }
    }
}

extern void SetSemiTrans(void *p, s32 abe);

void func_8002F6C0(Unk8002DB90_Face *f) {
    Unk8002CE64_Prim *prim = D_800A30A4;
    u16 *tex;
    u32 *ot;
    s32 z;
    s16 c;

    if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &D_800A2EFC, &D_800A326C, &D_800A3394) > 0 && !(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = z = func_800293A4();
        if (z > D_800A2A22) {
            c = (0x100 - (z - D_800A2A22)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            tex = (u16 *)((u8 *)D_800A3154 + f->tex);
            prim->uv1 = tex[0];
            prim->uv0 = tex[2];
            prim->uv3 = tex[4];
            prim->uv2 = tex[6];
            prim->clut = tex[f->clut + 14];
            prim->tpage = tex[3];
            prim->r0 = c;
            prim->g0 = c;
            prim->b0 = c;
            SetSemiTrans(prim, 1);
            ot = D_800A32E4 + D_800A326C;
            if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                AddPrim(ot, prim);
            }
            D_800A30A4++;
        }
    }
}

extern s16 D_800854C0[];

void func_8002F894(Unk8002DB90_Face *f) {
    Unk8002CE64_Prim *prim = D_800A30A4;
    u16 *tex;
    u32 *ot;
    s32 z;
    s16 c;
    s16 a;
    s32 r;
    s32 dx;
    s32 dz;
    SVECTOR p0;
    SVECTOR p1;
    SVECTOR p2;
    SVECTOR p3;
    SVECTOR unused;

    a = -func_80028B04((Unk8002A35C *)&D_800A3194, (Unk8002A35C *)f->v[0]);
    r = f->v[1]->vx;
    dx = (D_800854C0[(a + 0x400) & 0xFFF] * r) >> 12;
    dz = (D_800854C0[a & 0xFFF] * r) >> 12;
    p0.vx = p3.vx = f->v[0]->vx - dx;
    p0.vz = p3.vz = f->v[0]->vz + dz;
    p1.vx = p2.vx = f->v[0]->vx + dx;
    p1.vz = p2.vz = f->v[0]->vz - dz;
    p0.vy = p1.vy = f->v[2]->vy;
    p2.vy = p3.vy = f->v[0]->vy;
    D_800A326C = RotTransPers4(&p0, &p1, &p2, &p3, &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &D_800A2EFC, &D_800A3394);
    if (!(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = z = func_800293A4();
        if (z > D_800A2A22) {
            c = (0x100 - (z - D_800A2A22)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            tex = (u16 *)((u8 *)D_800A3154 + f->tex);
            prim->uv0 = tex[0];
            *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
            prim->uv2 = tex[4];
            prim->uv3 = tex[6];
            prim->clut = tex[f->clut + 14];
            prim->r0 = c;
            prim->g0 = c;
            prim->b0 = c;
            ot = D_800A32E4 + D_800A326C;
            if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                AddPrim(ot, prim);
            }
            D_800A30A4++;
        }
    }
}

typedef struct {
    u8 addr[3];
    u8 len;
    u8 r0, g0, b0, code;
    s32 xy0;
    s32 uv0;
    s32 xy1;
    s32 uv1;
    s32 xy2;
    u8 u2, v2;
    u16 pad2;
    s32 xy3;
    u8 u3, v3;
    u16 pad3;
} Unk8002FB4C_Prim;

void func_8002FB4C(Unk8002DB90_Face *f) {
    u16 *tex;
    u32 *ot;
    s32 z;
    s16 c;
    s16 a;
    s32 r;
    s32 dx;
    s32 dz;
    u8 cr;
    u8 cg;
    u8 cb;
    s16 t;
    SVECTOR p0;
    SVECTOR p1;
    SVECTOR p2;
    SVECTOR p3;
    SVECTOR unused;
    Unk8002FB4C_Prim *prim;

    prim = D_800A3374;
    a = -func_80028B04((Unk8002A35C *)&D_800A3194, (Unk8002A35C *)f->v[0]);
    r = f->v[1]->vx;
    dx = (D_800854C0[(a + 0x400) & 0xFFF] * r) >> 12;
    dz = (D_800854C0[a & 0xFFF] * r) >> 12;
    p0.vx = p3.vx = f->v[0]->vx - dx;
    p0.vz = p3.vz = f->v[0]->vz + dz;
    p1.vx = p2.vx = f->v[0]->vx + dx;
    p1.vz = p2.vz = f->v[0]->vz - dz;
    p0.vy = p1.vy = f->v[2]->vy;
    p2.vy = p3.vy = f->v[0]->vy;
    D_800A326C = RotTransPers4(&p0, &p1, &p2, &p3, &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &D_800A2EFC, &D_800A3394);
    D_800A326C = z = func_800293A4();
    if (z > D_800A2A22) {
        c = (0x100 - (z - D_800A2A22)) >> 1;
        if (c > 0x80) {
            c = 0x80;
        }
    } else {
        c = 0x80;
    }
    if (c > 0) {
        switch (f->tex / 44U) {
        case 0:
            cr = 0x40;
            cg = 0x40;
            cb = 0x40;
            break;
        case 1:
            cr = 0x40;
            cb = 0;
            cg = 0;
            break;
        case 2:
            cg = 0;
            cr = 0;
            cb = 0x40;
            break;
        case 3:
            cb = 0;
            cr = 0;
            cg = 0x40;
            break;
        default:
            cb = 0;
            cr = 0x80;
            cg = 0x40;
            cb = 0x20;
            break;
        }
        t = c << 5;
        cr = func_800296F8(0, cr, t);
        cg = func_800296F8(0, cg, t);
        cb = func_800296F8(0, cb, t);
        tex = (u16 *)((u8 *)D_800A3154 + 0xC34);
        prim->uv0 = *(s32 *)&tex[0];
        prim->uv1 = *(s32 *)&tex[10];
        *(u16 *)&prim->u2 = tex[4];
        *(u16 *)&prim->u3 = tex[6];
        prim->code = 0x2C;
        prim->len = 9;
        prim->r0 = cr;
        prim->g0 = cg;
        prim->b0 = cb;
        prim->code = (prim->code & 0xFE) | 2;
        ot = D_800A32E4 + D_800A326C;
        if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
            AddPrim(ot, prim);
        }
        prim++;
        D_800A3374 = prim;
    }
}

void func_8002FEB8(void) {
}

typedef struct {
    s16 unk0;
    s16 unk2;
} Unk80030090Pt;

typedef struct {
    Unk80030090Pt *p[3];
} Unk80030090;

extern struct Task *D_801F7D44;

typedef struct {
    Unk80030090Pt *p[4];
} Unk8002FEC0;

extern void func_8002B674();
extern void func_8002EF40();

void func_8002FEC0(Unk8002FEC0 *quad) {
    Unk80030090Pt *ref;
    s16 max;

    if (D_801F7D50.unk0 == NULL) {
        ref = (Unk80030090Pt *)D_801F7D44->vals;
    } else {
        ref = (Unk80030090Pt *)D_801F7D50.unk0->vals;
    }
    max = quad->p[0]->unk2;
    if (max < quad->p[1]->unk2) {
        max = quad->p[1]->unk2;
    }
    if (max < quad->p[2]->unk2) {
        max = quad->p[2]->unk2;
    }
    if (max < quad->p[3]->unk2) {
        max = quad->p[3]->unk2;
    }
    if (max - ref->unk2 > 0x200) {
        func_8002B674(quad);
    } else {
        func_8002E3BC((Unk8002DB90_Face *)quad);
    }
}

void func_8002FFA8(Unk8002FEC0 *quad) {
    Unk80030090Pt *ref;
    s16 max;

    if (D_801F7D50.unk0 == NULL) {
        ref = (Unk80030090Pt *)D_801F7D44->vals;
    } else {
        ref = (Unk80030090Pt *)D_801F7D50.unk0->vals;
    }
    max = quad->p[0]->unk2;
    if (max < quad->p[1]->unk2) {
        max = quad->p[1]->unk2;
    }
    if (max < quad->p[2]->unk2) {
        max = quad->p[2]->unk2;
    }
    if (max < quad->p[3]->unk2) {
        max = quad->p[3]->unk2;
    }
    if (max - ref->unk2 > 0x200) {
        func_8002EF40(quad);
    } else {
        func_8002E570((Unk8002DB90_Face *)quad);
    }
}

extern void func_8002CFBC(Unk8002DB90_Face *);

void func_80030090(Unk80030090 *tri) {
    Unk80030090Pt *ref;
    s16 max;

    if (D_801F7D50.unk0 == NULL) {
        ref = (Unk80030090Pt *)D_801F7D44->vals;
    } else {
        ref = (Unk80030090Pt *)D_801F7D50.unk0->vals;
    }
    max = tri->p[0]->unk2;
    if (max < tri->p[1]->unk2) {
        max = tri->p[1]->unk2;
    }
    if (max < tri->p[2]->unk2) {
        max = tri->p[2]->unk2;
    }
    if (max - ref->unk2 > 0x200) {
        func_8002CFBC((Unk8002DB90_Face *)tri);
    } else {
        func_8002EDA8((Unk8002DB90_Face *)tri);
    }
}

// NON_MATCHING: register allocation and scheduling
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/draw", func_80030154);
#else
void func_80030154(Unk8002DB90_Face *f) {
    Unk8002CE64_Prim *ft = D_800A3374;
    Unk8002B674_Prim *gt = D_800A3374;
    Unk8002B674_Prim *gt2 = gt + 1;
    u16 *tex;
    u32 *ot;
    VECTOR v;
    s32 sz[4];
    s32 d0, d1, d2, d3;
    s32 c0, c1, c2, c3;
    s32 z;

    D_800A326C = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &ft->xy0, &ft->xy1, &ft->xy3, &ft->xy2, &D_800A2EFC, &D_800A3394);
    if (!(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = func_800293A4();
        sz[0] = func_800293F0();
        z = (sz[0] + D_800A326C) >> 1;
        sz[0] = func_800293F0();
        if (sz[0] < D_800A3264) {
            func_80070F7C(&sz[0], &sz[1], &sz[2], &sz[3]);
            sz[0] >>= 3;
            sz[1] >>= 3;
            sz[2] >>= 3;
            sz[3] >>= 3;
            RotTrans(f->v[3], &v, &D_800A3394);
            d0 = v.vx;
            if (d0 < 0) {
                d0 = -d0;
            }
            d0 >>= 3;
            RotTrans(f->v[2], &v, &D_800A3394);
            d1 = v.vx;
            if (d1 < 0) {
                d1 = -d1;
            }
            d1 >>= 3;
            RotTrans(f->v[1], &v, &D_800A3394);
            d2 = v.vx;
            if (d2 < 0) {
                d2 = -d2;
            }
            d2 >>= 3;
            RotTrans(f->v[0], &v, &D_800A3394);
            d3 = v.vx;
            if (d3 < 0) {
                d3 = -d3;
            }
            d3 >>= 3;
            sz[0] = 0x80 - (D_800A3264 - sz[0]) * 2;
            sz[1] = 0x80 - (D_800A3264 - sz[1]) * 2;
            c0 = d0 + sz[0];
            c1 = d1 + sz[1];
            sz[2] = 0x80 - (D_800A3264 - sz[2]) * 2;
            sz[3] = 0x80 - (D_800A3264 - sz[3]) * 2;
            c3 = d2 + sz[2];
            c2 = d3 + sz[3];
            if (c0 > 0x40) {
                c0 = 0x40;
            } else if (c0 < 0) {
                c0 = 0;
            }
            if (c1 > 0x40) {
                c1 = 0x40;
            } else if (c1 < 0) {
                c1 = 0;
            }
            if (c2 > 0x40) {
                c2 = 0x40;
            } else if (c2 < 0) {
                c2 = 0;
            }
            if (c3 > 0x40) {
                c3 = 0x40;
            } else if (c3 < 0) {
                c3 = 0;
            }
            if (c0 + c1 + c2 + c3 == 0) {
                return;
            }
            if (c0 + c1 + c2 + c3 < 0x100) {
                gt->xy3 = ft->xy3;
                gt->xy2 = ft->xy2;
                gt->xy1 = ft->xy1;
                tex = (u16 *)((u8 *)D_800A3154 + f->tex);
                gt->xy0 = ft->xy0;
                gt->uv0 = tex[0];
                gt->uv1 = *(u32 *)(tex + 8);
                gt->uv2 = tex[4];
                gt->uv3 = tex[6];
                gt->clut = tex[12];
                *(u32 *)&gt2->r0 = *(u32 *)&gt->r0;
                gt2->xy0 = gt->xy0;
                *(u32 *)&gt2->uv0 = *(u32 *)&gt->uv0;
                *(u32 *)&gt2->r1 = *(u32 *)&gt->r1;
                gt2->xy1 = gt->xy1;
                gt2->uv1 = *(u32 *)(tex + 10);
                *(u32 *)&gt2->r2 = *(u32 *)&gt->r2;
                gt2->xy2 = gt->xy2;
                *(u32 *)&gt2->uv2 = *(u32 *)&gt->uv2;
                *(u32 *)&gt2->r3 = *(u32 *)&gt->r3;
                gt2->xy3 = gt->xy3;
                *(u32 *)&gt2->uv3 = *(u32 *)&gt->uv3;
                gt2->clut = tex[f->clut + 14];
                gt2->r0 = c0;
                gt2->g0 = c0;
                gt2->b0 = c0;
                gt2->r1 = c1;
                gt2->g1 = c1;
                gt2->b1 = c1;
                gt2->r2 = c2;
                gt2->g2 = c2;
                gt2->b2 = c2;
                gt2->r3 = c3;
                gt2->g3 = c3;
                gt2->b3 = c3;
                c0 >>= 2;
                c1 >>= 2;
                c2 >>= 2;
                c3 >>= 2;
                gt->r0 = c0;
                gt->g0 = c0;
                gt->b0 = c0;
                gt->r1 = c1;
                gt->g1 = c1;
                gt->b1 = c1;
                gt->r2 = c2;
                gt->g2 = c2;
                gt->b2 = c2;
                gt->r3 = c3;
                gt->g3 = c3;
                gt->b3 = c3;
                setlen(gt, 12);
                setcode(gt, 0x3C);
                setlen(gt2, 12);
                setcode(gt2, 0x3C);
                setSemiTrans(gt, 1);
                setSemiTrans(gt2, 1);
                ot = D_800A32E4 + D_800A326C;
                if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                    AddPrim(ot, gt2);
                }
                ot = D_800A32E4 + D_800A326C;
                if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                    AddPrim(ot, gt);
                }
                gt2++;
                D_800A3374 = gt2;
                return;
            }
        }
        tex = (u16 *)((u8 *)D_800A3154 + f->tex);
        ft->uv0 = tex[0];
        *(u32 *)&ft->uv1 = *(u32 *)(tex + 2);
        ft->uv2 = tex[4];
        ft->uv3 = tex[6];
        setlen(ft, 9);
        setcode(ft, 0x2F);
        ot = D_800A32E4 + z;
        ft->clut = tex[f->clut + 14];
        if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
            AddPrim(ot, ft);
        }
        ft++;
        D_800A3374 = ft;
    }
}
#endif

extern s16 func_800293F0(void);

void func_8003072C(Unk8002DB90_Face *f) {
    Unk8002CE64_Prim *prim = D_800A3374;
    u16 *tex;
    u32 *ot;
    s32 mid;
    s16 c;

    D_800A326C = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &D_800A2EFC, &D_800A3394);
    if (!(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = func_800293A4();
        mid = (func_800293F0() + D_800A326C) >> 1;
        if (D_800A326C > D_800A2A22) {
            c = (0x100 - (D_800A326C - D_800A2A22)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            tex = (u16 *)((u8 *)D_800A3154 + f->tex);
            prim->uv0 = tex[0];
            *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
            prim->uv2 = tex[4];
            prim->uv3 = tex[6];
            prim->clut = tex[f->clut + 14];
            prim->r0 = c;
            prim->g0 = c;
            prim->b0 = c;
            setlen(prim, 9);
            setcode(prim, 0x2E);
            ot = D_800A32E4 + mid;
            if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                AddPrim(ot, prim);
            }
            prim++;
            D_800A3374 = prim;
        }
    }
}

// NON_MATCHING: register allocation and scheduling
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/draw", func_800308F8);
#else
void func_800308F8(Unk8002DB90_Face *f) {
    Unk8002CE64_Prim *ft = D_800A31C4;
    Unk8002B674_Prim *gt = D_800A3374;
    Unk8002B674_Prim *gt2 = gt + 1;
    u16 *tex;
    u32 *ot;
    VECTOR v;
    s32 sz[4];
    s32 d0, d1, d2, d3;
    s32 c0, c1, c2, c3;

    D_800A326C = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &ft->xy0, &ft->xy1, &ft->xy3, &ft->xy2, &D_800A2EFC, &D_800A3394);
    if (!(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = func_800293A4();
        sz[0] = func_800293F0();
        D_800A326C = (sz[0] + D_800A326C) >> 1;
        sz[0] = func_800293F0();
        if (sz[0] < D_800A3264) {
            func_80070F7C(&sz[0], &sz[1], &sz[2], &sz[3]);
            sz[0] >>= 3;
            sz[1] >>= 3;
            sz[2] >>= 3;
            sz[3] >>= 3;
            RotTrans(f->v[3], &v, &D_800A3394);
            d0 = v.vx;
            if (d0 < 0) {
                d0 = -d0;
            }
            d0 >>= 3;
            RotTrans(f->v[2], &v, &D_800A3394);
            d1 = v.vx;
            if (d1 < 0) {
                d1 = -d1;
            }
            d1 >>= 3;
            RotTrans(f->v[1], &v, &D_800A3394);
            d2 = v.vx;
            if (d2 < 0) {
                d2 = -d2;
            }
            d2 >>= 3;
            RotTrans(f->v[0], &v, &D_800A3394);
            d3 = v.vx;
            if (d3 < 0) {
                d3 = -d3;
            }
            d3 >>= 3;
            sz[0] = 0x80 - (D_800A3264 - sz[0]) * 2;
            sz[1] = 0x80 - (D_800A3264 - sz[1]) * 2;
            c0 = d0 + sz[0];
            c1 = d1 + sz[1];
            sz[2] = 0x80 - (D_800A3264 - sz[2]) * 2;
            sz[3] = 0x80 - (D_800A3264 - sz[3]) * 2;
            c3 = d2 + sz[2];
            c2 = d3 + sz[3];
            if (c0 > 0x80) {
                c0 = 0x80;
            } else if (c0 < 0) {
                c0 = 0;
            }
            if (c1 > 0x80) {
                c1 = 0x80;
            } else if (c1 < 0) {
                c1 = 0;
            }
            if (c2 > 0x80) {
                c2 = 0x80;
            } else if (c2 < 0) {
                c2 = 0;
            }
            if (c3 > 0x80) {
                c3 = 0x80;
            } else if (c3 < 0) {
                c3 = 0;
            }
            if (c0 + c1 + c2 + c3 == 0) {
                return;
            }
            if (c0 + c1 + c2 + c3 < 0x200) {
                gt->xy3 = ft->xy3;
                gt->xy2 = ft->xy2;
                gt->xy1 = ft->xy1;
                tex = (u16 *)((u8 *)D_800A3154 + f->tex);
                gt->xy0 = ft->xy0;
                gt->uv0 = tex[0];
                gt->uv1 = *(u32 *)(tex + 8);
                gt->uv2 = tex[4];
                gt->uv3 = tex[6];
                gt->r0 = c0;
                gt->g0 = c0;
                gt->b0 = c0;
                gt->r1 = c1;
                gt->g1 = c1;
                gt->b1 = c1;
                gt->r2 = c2;
                gt->g2 = c2;
                gt->b2 = c2;
                gt->r3 = c3;
                gt->g3 = c3;
                gt->b3 = c3;
                gt->clut = tex[12];
                *(u32 *)&gt2->r0 = *(u32 *)&gt->r0;
                gt2->xy0 = gt->xy0;
                *(u32 *)&gt2->uv0 = *(u32 *)&gt->uv0;
                *(u32 *)&gt2->r1 = *(u32 *)&gt->r1;
                gt2->xy1 = gt->xy1;
                gt2->uv1 = *(u32 *)(tex + 10);
                *(u32 *)&gt2->r2 = *(u32 *)&gt->r2;
                gt2->xy2 = gt->xy2;
                *(u32 *)&gt2->uv2 = *(u32 *)&gt->uv2;
                *(u32 *)&gt2->r3 = *(u32 *)&gt->r3;
                gt2->xy3 = gt->xy3;
                *(u32 *)&gt2->uv3 = *(u32 *)&gt->uv3;
                gt2->clut = tex[f->clut + 14];
                setlen(gt, 12);
                setcode(gt, 0x3C);
                setlen(gt2, 12);
                setcode(gt2, 0x3C);
                setSemiTrans(gt, 1);
                setSemiTrans(gt2, 1);
                ot = D_800A32E4 + D_800A326C;
                if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                    AddPrim(ot, gt2);
                }
                ot = D_800A32E4 + D_800A326C;
                if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                    AddPrim(ot, gt);
                }
                gt2++;
                D_800A3374 = gt2;
                return;
            }
        }
        tex = (u16 *)((u8 *)D_800A3154 + f->tex);
        ft->uv0 = tex[0];
        *(u32 *)&ft->uv1 = *(u32 *)(tex + 2);
        ft->uv2 = tex[4];
        ft->uv3 = tex[6];
        ot = D_800A32E4 + D_800A326C + 20;
        ft->clut = tex[f->clut + 14];
        if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
            AddPrim(ot, ft);
        }
        D_800A31C4++;
    }
}
#endif

void func_80030EA4(Unk8002DB90_Face *f) {
    Unk8002CE64_Prim *prim = D_800A30A4;
    u16 *tex;
    u32 *ot;
    s32 mid;
    s16 c;

    D_800A326C = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &D_800A2EFC, &D_800A3394);
    if (!(D_800A3394 & 0xFFFFE000)) {
        D_800A326C = func_800293A4();
        mid = (func_800293F0() + D_800A326C) >> 1;
        if (D_800A326C > D_800A2A22) {
            c = (0x100 - (D_800A326C - D_800A2A22)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            tex = (u16 *)((u8 *)D_800A3154 + f->tex);
            prim->uv0 = tex[0];
            *(u32 *)&prim->uv1 = *(u32 *)(tex + 2);
            prim->uv2 = tex[4];
            prim->uv3 = tex[6];
            prim->clut = tex[f->clut + 14];
            prim->r0 = c;
            prim->g0 = c;
            prim->b0 = c;
            ot = D_800A32E4 + mid + 20;
            if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                AddPrim(ot, prim);
            }
            D_800A30A4++;
        }
    }
}

typedef struct {
    s16 v[3];
} Unk800A2A80;

extern Unk800A2A80 D_800A2A80;
extern volatile u16 D_800A3144[];
extern volatile u16 D_800A32AC[];
extern volatile u16 D_800A3146;
extern volatile u16 D_800A32AE;
extern void func_800207DC();
extern void func_8002076C(void);
extern u16 func_8005AB1C();

void func_80031070(void) {
    s16 config = 0;
    Unk800A2A80 unused = D_800A2A80;

    if (D_800A2F0C == 11) {
        config = D_800A350C->players[D_800A350C->unk1780].unk5;
    }
    func_800207DC();
    func_8002076C();
    D_800A32AC[0] = func_8005AB1C((s16)D_800A3144[0], config);
    D_800A343C[0] = func_8005AB1C((s16)D_800A343C[0], config);
    D_800A32AE = D_800A3146;
    if (D_800A343C[0] & 0x100) {
        D_800A2A1C += 0x2000;
    }
    if ((s16)D_800A2A1C < 0) {
        D_800A2A1C = 0x1EFF;
    }
}

typedef struct {
    Unk8002A35C pos;
    u8 pad6[2];
    Unk8002A35C prev;
    u8 padE[4];
    s16 unk12;
    u8 pad14[0xE];
    s16 unk22;
    u8 pad24[0x18];
    s32 unk3C;
    s32 unk40;
    s32 unk44;
    u8 pad48[4];
    s16 unk4C;
    s16 unk4E;
    s16 unk50;
    u8 pad52[0x12];
    Anim anim;
    u8 pad84[0x50];
    s16 unkD4;
} Unk80045EF4;

extern void func_80039518(Unk80045EF4 *obj);

void func_800311AC(Unk80045EF4 *obj) {
    SVECTOR unused[2];

    func_80039518(obj);
    obj->pos.x += obj->unk3C;
    obj->pos.y += obj->unk40;
    obj->pos.z += obj->unk44;
}

typedef struct {
    s16 x;
    s16 pad2;
    s16 z;
    char pad6[0xBE];
    s16 cell;
} Unk80031200;

extern Grid D_800A79F0;

void func_80031200(Unk80031200 *p) {
    s16 x = p->x + (D_800A79F0.x << 9);
    s16 z = p->z + (D_800A79F0.z << 9);

    p->cell = x / 1024 + (z / 1024) * 32;
}

typedef struct {
    Unk8002A35C pos;
    u8 pad6[0xC];
    u16 unk12;
} Unk80031264_Target;

extern s32 D_800A2FBC;
extern Unk8002A35C *D_800A3534;

void func_80031264(Unk8002A35C *from) {
    Unk80031264_Target *target;
    s32 dist;
    s32 angle;

    if (D_801F7D50.unk0 != NULL) {
        target = (Unk80031264_Target *)D_801F7D50.unk0->vals;
        if (from != &target->pos) {
            dist = func_8002A35C(from, &target->pos);
            if (dist < D_800A2FBC) {
                angle = (func_80028B04(from, &target->pos) - target->unk12) << 20 >> 20;
                if (angle < 0) {
                    angle = -angle;
                }
                if (angle < 0x60) {
                    D_800A2FBC = dist;
                    D_800A3534 = from;
                }
            }
        }
    }
}

typedef struct {
    s16 x, y, z;
    char pad6[4];
    s16 fA;
    char padC[0xC];
    s32 f18;
    s16 f1C;
    char pad1E[2];
    s32 f20;
    char pad24[6];
    short f2A;
    short f2C;
} Obj;

typedef struct {
    SVECTOR rot;
    u8 pad8[0xA];
    s16 unk12;
    u8 pad14[4];
} Unk80045164_Model;

typedef struct {
    void *unk0;
    void *unk4;
    u8 pad8[4];
    s16 unkC;
    s16 unkE;
    u8 pad10[0xC];
    s16 unk1C;
} Unk80045164_54;

typedef struct Unk80045164 {
    Unk8002A35C pos;
    u8 pad6[0xA];
    Unk80045164_Model model;
    s16 unk28;
    u8 pad2A[2];
    s16 state;
    s16 unk2E;
    u8 pad30[0x24];
    Unk80045164_54 *unk54;
    s16 unk58;
    s16 unk5A;
    s16 unk5C;
    s16 unk5E;
    s16 unk60;
    s16 unk62;
    Anim anim;
    u8 pad84[0x10];
    Obj unk94;
    u8 padC4[6];
    u8 unkCA;
    u8 padCB[9];
    s16 unkD4;
    s16 unkD6;
    s16 unkD8;
    s16 unkDA;
    u8 padDC[8];
    s16 unkE4;
    u8 padE6[2];
    s16 unkE8;
    s16 unkEA;
    s16 unkEC;
    s16 unkEE;
    s16 unkF0;
    s16 unkF2;
    s16 unkF4;
    u8 padF6[0xC];
    s16 unk102;
    u8 pad104[0xC];
    s16 unk110;
    u8 pad112[2];
    s16 unk114;
    u8 unk116;
    u8 pad117;
    s16 unk118;
    u8 pad11A[2];
    s16 unk11C;
    u8 pad11E[6];
    struct Task *unk124;
    s16 unk128;
    u8 pad12A[0x22];
    s16 unk14C;
    u8 pad14E[6];
    s16 unk154;
    s16 unk156;
    s16 unk158;
    s16 unk15A;
    s16 unk15C;
    s16 unk15E;
    s16 unk160;
    s16 unk162;
} Unk80045164;

extern u8 *D_800A2FAC;
extern s16 D_801C1F00;
extern s16 D_801C1EDA;
extern s16 func_8002501C(void *obj, void *model, s16 fade, s32 arg3, Anim *anim);
extern void AddPrims(void *ot, void *p0, void *p1);
extern void func_80031ED0(SVECTOR *pos, SVECTOR *rot, s16 color);
extern s16 func_800290D4(s16 a, s16 b);
extern void func_800430AC(Obj *o, s16);

void func_80031320(Unk80045164 *obj) {
    SVECTOR unused[2];
    s16 n;
    u32 *ot;

    if (obj->state == 8 || obj->state == 4) {
        n = func_8002501C(obj, &obj->model, 0xFFF, 0, &obj->anim);
    } else {
        n = func_8002501C(obj, &obj->model, 0xFFF, 1, &obj->anim);
    }
    if (D_800A326C > 8 && n >= 8) {
        if (D_801C1F00 != 0) {
            func_80031ED0((SVECTOR *)obj, (SVECTOR *)&obj->model, obj->unk28);
        } else {
            ot = D_800A32E4 + D_800A326C;
            if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                AddPrims(ot, D_800A2FAC + 0x14, D_800A2FAC);
            }
        }
        obj->unk156 = func_800290D4(obj->unkF4, obj->unk156);
        func_80031264(&obj->pos);
        if (D_801C1EDA != 0) {
            func_800430AC(&obj->unk94, 0);
        }
        obj->unk154 = 0;
    } else {
        obj->unk154 = 1;
    }
}

typedef struct {
    s16 x, y, z;
    u8 pad6[2];
    s16 unk8;
    s16 unkA;
    s16 unkC;
    u8 padE[2];
    s16 unk10;
    s16 unk12;
    s16 unk14;
    u8 pad16[2];
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    u8 pad24[4];
    s16 unk28;
    u8 pad2A[2];
    s16 hit;
    u8 pad2E[4];
    s16 floor;
    s16 unk34;
    u8 unk36;
    u8 pad37;
} Unk800436E4_Probe;

void func_80041C48(Unk800436E4_Probe *probe);
void func_80042570(Unk800436E4_Probe *probe);

typedef struct {
    s16 x, y, z;
    u8 pad6[0x8E];
    Unk800436E4_Probe probe;
    u8 padCC[0x88];
    s16 unk154;
} Unk8003146C;

void func_80041104();

void func_8003146C(Unk8003146C *obj) {
    obj->probe.unk34 = 0;
    obj->probe.unk28 = 0;
    if (obj->unk154 == 0) {
        func_80042570(&obj->probe);
    }
    func_80041C48(&obj->probe);
    if (obj->probe.hit != 0) {
        obj->x += obj->probe.unk10;
        obj->z += obj->probe.unk14;
    }
    obj->probe.hit = 0;
    obj->probe.x = obj->x;
    obj->probe.y = obj->y;
    obj->probe.z = obj->z;
    func_80041104(obj);
}

typedef struct {
    s16 x, y, z;
    u8 pad6[0x4A];
    s16 unk50;
    u8 pad52[0x42];
    Unk800436E4_Probe probe;
} Unk80031500;

void func_80031500(Unk80031500 *obj) {
    obj->probe.unk34 = 0;
    obj->probe.unk28 = 0;
    obj->probe.hit = 0;
    func_80042570(&obj->probe);
    func_80041C48(&obj->probe);
    if (obj->probe.hit != 0) {
        obj->probe.hit = 0;
        obj->x += obj->probe.unk10;
        obj->z += obj->probe.unk14;
        obj->probe.unk10 = 0;
        obj->probe.unk12 = 0;
        obj->probe.unk14 = 0;
        obj->unk50 >>= 1;
    }
    obj->probe.x = obj->x;
    obj->probe.y = obj->y;
    obj->probe.z = obj->z;
}

typedef struct {
    u8 pad0[0x12];
    s16 unk12;
    u8 pad14[0x1C];
    s16 unk30;
    u8 pad32[6];
    void *unk38;
    u8 pad3C[0x10];
    s16 unk4C;
    u8 pad4E[2];
    s16 unk50;
    u8 pad52[0x7A];
    s16 unkCC;
    s16 unkCE;
} Unk800315B0;

s32 func_800437C8(s32 value, s32 target, s32 step);

void func_800315B0(Unk800315B0 *obj) {
    if (obj->unk30 == 0) {
        if (obj->unkCE < 0x20) {
            obj->unkCE = func_800437C8(obj->unkCE, 0x20, 8);
        } else {
            obj->unkCE = func_800437C8(obj->unkCE, 0x40, 2);
        }
    }
}

void func_80031614(Unk800315B0 *obj) {
    if (obj->unk30 == 0) {
        if (obj->unkCE > -0x20) {
            obj->unkCE = func_800437C8(obj->unkCE, -0x20, 8);
        } else {
            obj->unkCE = func_800437C8(obj->unkCE, -0x40, 2);
        }
    }
}

void func_80031678(Unk800315B0 *obj) {
    if (obj->unk30 == 0) {
        obj->unk50 = func_800437C8(obj->unk50, 0, 0x30);
        obj->unk4C = func_800437C8(obj->unk4C, 0, 0x80);
    }
}

extern u8 D_8008011C[];

void func_800316CC(Unk800315B0 *obj) {
    obj->unk38 = D_8008011C;
    if (obj->unk30 == 0) {
        obj->unk50 = func_800437C8(obj->unk50, 0, 0x30);
        obj->unk4C = func_800437C8(obj->unk4C, 0, 0x80);
    }
}

void func_80031728(Unk800315B0 *obj) {
    obj->unk50 = func_800437C8(obj->unk50, -0x40, 0x20);
}

void func_8003175C(Unk800315B0 *obj) {
    if (obj->unk50 < 0x40) {
        obj->unk50 = func_800437C8(obj->unk50, 0x40, 0x18);
    } else {
        obj->unk50 = func_800437C8(obj->unk50, 0x60, 2);
    }
}

extern s16 func_80043814(s32 from, s32 to, s32 step);

void func_800317B0(Unk800315B0 *obj) {
    obj->unk12 = func_80043814(obj->unk12, obj->unkCC, 0x80);
    if (obj->unk12 == obj->unkCC) {
        obj->unk38 = D_8008011C;
    }
}

typedef struct {
    s16 x, y, z;
    u8 pad6[0xC];
    s16 unk12;
    u8 pad14[0x1A];
    s16 unk2E;
    s16 unk30;
    u8 pad32[0x32];
    Anim anim;
    u8 pad84[0x42];
    s16 unkC6;
    u8 padC8[6];
    s16 unkCE;
    u8 padD0[0x24];
    s16 unkF4;
} Unk80031AB8;

extern u16 D_8007C42C[];
extern u16 D_800A2A24;

void func_80031804(s16 i) {
    D_8007C42C[i] = D_800A2A24;
}

typedef struct {
    u8 pad0[0xF0];
    s16 unkF0;
    u8 padF2[2];
    s16 unkF4;
    s16 unkF6;
    u8 padF8[0x5E];
    s16 unk156;
} Unk80031828;

extern volatile u16 D_800A32AC[];
extern void func_80051778(s16 id, s16 flag);

void func_80031828(Unk80031828 *p) {
    u16 pressed = D_800A32AC[0];
    u16 held = D_800A343C[0];

    if (pressed & 0x1000) {
        func_80031804(0xB);
    }
    if (pressed & 0x20) {
        func_80031804(9);
    }
    if (pressed & 0x1000) {
        func_80031804(1);
    }
    if (pressed & 0x8000) {
        func_80031804(3);
    }
    if (pressed & 0x2000) {
        func_80031804(4);
    }
    if (pressed & 0x4000) {
        func_80031804(0xF);
    }
    if (pressed & 0x2000) {
        func_80031804(0x11);
    }
    if (pressed & 0x8000) {
        func_80031804(0x10);
    }
    switch (p->unkF4) {
    case 1:
        if ((held & 0x80) && p->unkF0 >= 3) {
            func_80031804(5);
            p->unkF0 = 0;
            p->unk156 = -1;
        }
        break;
    case 2:
    case 5:
        if ((pressed & 0x80) && p->unkF0 >= 0x1F) {
            func_80031804(5);
            p->unkF0 = 0;
            p->unkF6--;
        }
        break;
    case 3:
        if ((pressed & 0x80) && p->unkF0 >= 3) {
            func_80031804(5);
            p->unkF0 = 0;
            p->unkF6--;
        }
        break;
    case 4:
    case 6:
        if ((pressed & 0x80) && p->unkF0 >= 6) {
            func_80031804(5);
            p->unkF0 = 0;
            p->unkF6--;
        }
        break;
    }
    if (p->unkF6 == 0) {
        if (p->unkF4 != 1) {
            func_80051778(1, -1);
        }
        p->unkF4 = 1;
    }
    if (++p->unkF0 > 0x78) {
        p->unkF0 = 0x78;
    }
    if (pressed & 0x10) {
        func_80031804(6);
    }
    func_80031804(0xA);
}

void func_80031A5C(Unk80031AB8 *obj) {
    u16 *e = (u16 *)D_800A353C[obj->anim.id].p;

    if (obj->unk30 == 0) {
        obj->unk2E = 200;
        func_80024DA8(&obj->anim, 0x12, e[10], 0xB8, 1);
    }
}

extern u16 D_8007C432;
extern u16 D_8007C434;
extern u16 D_800A2A24;
extern const s16 D_8007C560[];
extern s16 func_80023E80(void *obj, s32 *a, s32 *b);

void func_80031AB8(Unk80031AB8 *obj) {
    u16 *e = (u16 *)D_800A353C[obj->anim.id].p;
    s32 tmp;
    s16 floor;

    if (D_8007C432 != D_800A2A24 && D_8007C434 != D_800A2A24) {
        obj->unkCE = func_800437C8(obj->unkCE, 0, 0x10);
    }
    obj->unk12 += obj->unkCE;
    obj->y += obj->unk2E;
    if (obj->unk30 != 0) {
        if (obj->anim.time < e[10]) {
            obj->anim.unk6 = 0xB8;
        } else {
            obj->anim.unk6 = 0x2E;
        }
        if (obj->anim.time >= e[11]) {
            obj->anim.time = e[11];
        }
    }
    obj->unk2E = func_800437C8(obj->unk2E, -0x1F4, 0x18);
    floor = obj->unkC6;
    if (floor == -1) {
        floor = func_80023E80(obj, &tmp, &tmp);
    }
    if (floor >= obj->y) {
        if (obj->unk30 != 0) {
            func_80024DA8(&obj->anim, D_8007C560[obj->unkF4], 0, 0xA4, 4);
        }
        obj->unk2E = 0;
        obj->y = floor;
        obj->unk30 = 0;
    } else if (obj->y - floor > 0x100) {
        obj->unk30++;
    }
    obj->unkC6 = -1;
}

typedef struct {
    SVECTOR v[27];
} AnimFrame;

typedef struct {
    s32 len;
    s32 count;
    u32 step;
    s32 scale;
    s32 unk10;
    s32 unk14;
    AnimFrame frames[1];
} AnimInfo;

s16 func_80031C58(Anim *anim) {
    AnimInfo *info = (AnimInfo *)D_800A353C[anim->id].p;
    s16 t;
    s16 len;
    s16 frame;
    s16 from;
    s16 to;
    s16 a;
    s16 wrap;

    t = ABS((s32)(anim->time % info->len));
    frame = t / info->step;
    D_800A2EFC = (t % info->step) * info->scale >> 12;
    if (frame == 0) {
        from = 0;
        to = info->frames[0].v[26].vz;
    } else {
        from = info->frames[frame - 1].v[26].vz;
        to = info->frames[frame].v[26].vz;
    }
    a = func_800296F8(from, to, D_800A2EFC);
    t = anim->time + anim->unk6;
    len = info->len;
    if (t > len) {
        wrap = info->frames[info->count - 1].v[26].vz;
        t = t - len;
    } else if (t < 0) {
        wrap = -info->frames[info->count - 1].v[26].vz;
        t = len + t;
    } else {
        wrap = 0;
    }
    frame = t / info->step;
    D_800A2EFC = (t % info->step) * info->scale >> 12;
    if (frame == 0) {
        from = 0;
        to = info->frames[0].v[26].vz;
    } else {
        from = info->frames[frame - 1].v[26].vz;
        to = info->frames[frame].v[26].vz;
    }
    return a - (wrap + func_800296F8(from, to, D_800A2EFC));
}

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    s16 x1, y1;
} LINE_F2;

extern SVECTOR D_800A3194;
extern SVECTOR D_800A349C;
extern MATRIX D_801C0B64;
extern VECTOR D_801C1EC4;
extern MATRIX D_801FB868;
extern void PushMatrix(void);
extern void PopMatrix(void);
extern void LoadAverageShort12(SVECTOR *v0, SVECTOR *v1, s32 p0, s32 p1, SVECTOR *v2);
extern MATRIX *RotMatrix(SVECTOR *r, MATRIX *m);
extern MATRIX *MulMatrix2(MATRIX *m0, MATRIX *m1);
extern s32 RotTransPers(SVECTOR *v0, s32 *sxy, s32 *p, s32 *flag);
extern void SetLineF2(LINE_F2 *p);

void func_80031ED0(SVECTOR *pos, SVECTOR *rot, s16 color) {
    LINE_F2 *line = D_800A3374;
    u32 *ot;
    s16 i;
    s16 c;
    u8 unused[0x48];

    PushMatrix();
    rot->vy = -rot->vy + 0x800;
    LoadAverageShort12(pos, &D_800A3194, 0x1000, -0x1000, &D_800A349C);
    ApplyMatrix(&D_801C0B64, &D_800A349C, &D_801C1EC4);
    RotMatrix(rot, &D_801FB868);
    MulMatrix2(&D_801C0B64, &D_801FB868);
    SetRotMatrix(&D_801FB868);
    func_80070C9C(&D_801FB868, &D_801C1EC4);
    SetTransMatrix(&D_801FB868);
    rot->vy -= 0x800;
    rot->vy = -rot->vy;
    for (i = 0; i < 26; i += 2) {
        D_800A326C = RotTransPers((SVECTOR *)D_800A351C + i, (s32 *)&line->x0, &D_800A2EFC, &D_800A3394) >> 1;
        D_800A326C = ((RotTransPers((SVECTOR *)D_800A351C + (i + 1), (s32 *)&line->x1, &D_800A2EFC, &D_800A3394) >> 1) + D_800A326C) >> 1;
        if (D_800A326C > D_800A2A22) {
            c = (0x100 - (D_800A326C - D_800A2A22)) >> 1;
            if (c > 0x7F) {
                c = 0x7F;
            }
        } else {
            c = 0x7F;
        }
        if (c > 0) {
            c <<= 1;
            SetLineF2(line);
            switch (color) {
            case 0:
                line->r0 = c;
                line->g0 = c;
                line->b0 = c;
                break;
            case 4:
                line->r0 = 0;
                line->g0 = 0;
                line->b0 = c;
                break;
            case 20:
                line->r0 = c;
                line->g0 = c;
                line->b0 = 0;
                break;
            default:
                line->r0 = c;
                line->g0 = 0;
                line->b0 = 0;
                break;
            }
            ot = D_800A32E4 + D_800A326C;
            if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                AddPrim(ot, line++);
            }
        }
    }
    D_800A3374 = line;
    PopMatrix();
}

typedef struct {
    SVECTOR *v[4];
    u16 unk10;
    u16 unk12;
} Unk8003219C_Face;

typedef struct {
    u8 pad0[0xC];
    s32 nfaces;
    s32 nverts;
    Unk8003219C_Face faces[1];
} Unk8003219C_Src;

typedef struct {
    SVECTOR *verts;
    s16 nverts;
    s16 nfaces;
    Unk8003219C_Face faces[1];
} Unk8003219C_Dst;

extern s16 D_801D72F0[];
s32 func_80028B04(Unk8002A35C *a, Unk8002A35C *b);
extern Unk8002A35C D_800A2A10;

void *func_8003219C(void *src, void *dst) {
    Unk8003219C_Src *m = src;
    Unk8003219C_Dst *out = dst;
    Unk8003219C_Face *f;
    Unk8003219C_Face *sf;
    s32 n;
    s32 nv;
    SVECTOR *v;
    SVECTOR *sv;
    s32 idx;

    dst = (u8 *)dst + 8;
    n = m->nfaces;
    nv = m->nverts;
    v = (SVECTOR *)((Unk8003219C_Face *)dst + n);
    f = dst;
    sf = m->faces;
    out->verts = v;
    out->nverts = nv;
    out->nfaces = n;
    while (n--) {
        *f = *sf;
        idx = (s32)f->v[0];
        f->v[0] = &v[idx];
        idx = (s32)f->v[1];
        f->v[1] = &v[idx];
        idx = (s32)f->v[2];
        f->v[2] = &v[idx];
        idx = (s32)f->v[3];
        if (idx != -1) {
            f->v[3] = &v[idx];
        }
        f->unk12 |= 0x300;
        f->unk10 *= 44;
        D_801D72F0[f->unk12 & 0x1F]++;
        f++;
        sf++;
    }
    sv = (SVECTOR *)sf;
    while (nv--) {
        *v = *sv;
        v->pad = func_80028B04((Unk8002A35C *)v, &D_800A2A10);
        v++;
        sv++;
    }
    return v;
}

typedef struct {
    SVECTOR pos;
    SVECTOR rot;
    VECTOR scale;
    u8 *data;
} Unk80032344;

extern s16 D_800A3224;
extern void (*D_8007FF9C[])(Unk80032344_Face *f);
extern void (*D_8008001C[])(Unk80032344_Face *f);
extern void func_80022D60();

s32 func_80032344(Unk80032344 *obj, s16 mode) {
    Unk80032344_Face *f = (Unk80032344_Face *)(obj->data + 8);
    s16 xy[2];

    PushMatrix();
    LoadAverageShort12(&obj->pos, &D_800A3194, 0x1000, -0x1000, &D_800A349C);
    ApplyMatrix(&D_801C0B64, &D_800A349C, &D_801C1EC4);
    RotMatrix(&obj->rot, &D_801FB868);
    ScaleMatrix(&D_801FB868, &obj->scale);
    MulMatrix2(&D_801C0B64, &D_801FB868);
    SetRotMatrix(&D_801FB868);
    func_80070C9C(&D_801FB868, &D_801C1EC4);
    SetTransMatrix(&D_801FB868);
    if (mode != 2 || D_800A3224 == 0) {
        D_800A326C = RotTransPers((SVECTOR *)&D_800A2A10, (s32 *)xy, &D_800A2EFC, &D_800A3394) >> 1;
        if ((u32)(D_800A326C - 0x20) >= 0x960 || (u16)(xy[0] + 0x8C) >= 0x259 || (u16)(xy[1] + 0x50) >= 0x245) {
            PopMatrix();
            return 0;
        }
    }
    switch (mode) {
    case 0:
        do {
            D_8008001C[f->flags & 0x1F](f);
        } while (!((f++)->flags & 0x80));
        break;
    case 1:
        do {
            D_8007FF9C[f->flags & 0x1F](f);
        } while (!((f++)->flags & 0x80));
        break;
    case 2:
        do {
            func_80022D60(f);
        } while (!((f++)->flags & 0x80));
        break;
    }
    D_800A3224 = 0;
    PopMatrix();
    return -1;
}

typedef struct Unk800584A4 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 pad6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 padE;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 pad1C;
    s32 unk20;
    s16 unk24;
    s16 unk26;
    u16 unk28;
    s16 unk2A;
    s16 unk2C;
    s16 unk2E;
    s16 unk30;
    u8 pad32[2];
    s16 unk34;
    u8 pad36[2];
    s16 unk38;
    u8 pad3A[2];
    s16 unk3C;
    s16 unk3E;
    s16 unk40;
    s16 unk42;
    s16 unk44;
    s16 unk46;
    s16 unk48;
    s16 unk4A;
    s16 unk4C;
    u8 pad4E[2];
    s16 unk50;
    u8 pad52[2];
    s16 unk54;
    u8 pad56[2];
    s16 unk58;
    s16 unk5A;
    s16 unk5C;
    u8 pad5E[4];
    s16 unk62;
    u8 pad64[0xC];
    s16 unk70;
    s16 unk72;
    s16 unk74;
    s16 unk76;
    u8 pad78[4];
    s16 unk7C;
    s16 unk7E;
    s16 unk80;
    u8 pad82[2];
    s16 unk84;
    s16 unk86;
    s16 unk88;
    u8 pad8A[2];
    s16 unk8C;
    s16 unk8E;
    s16 unk90;
    u8 pad92[2];
    s32 unk94;
    s32 unk98;
    s32 unk9C;
    u8 padA0[6];
    s16 unkA6;
    s16 unkA8;
    u8 padAA[2];
    s16 unkAC;
    u8 padAE[4];
    u8 unkB2;
    u8 padB3;
} Unk800584A4;

extern Unk800584A4 *D_800A3564;

typedef struct {
    u8 pad0[8];
    u8 unk8;
    u8 pad9;
    s16 unkA;
} Unk800325DC_Self;

typedef struct {
    s16 unk0;
    s16 pad2;
    s32 unk4;
    s16 unk8;
    u8 padA[0x2A];
    s16 unk34;
} Unk800308F8;

extern void func_80030154();
extern void func_80032A68(Unk800584A4 *obj);

void func_800325DC(void *arg0, void *arg1, Unk800325DC_Self *self) {
    Unk800584A4 *obj = &D_800A3564[self->unkA];
    Unk800308F8 *part = (Unk800308F8 *)&obj->unk2C;
    Unk800308F8 *first = part;
    s16 limit;
    s16 hit;

    switch (obj->unk62) {
    case 0:
        limit = 1;
        break;
    case 1:
        limit = 15;
        break;
    default:
        limit = 10000;
        break;
    }
    if (obj->unk2A != 0) {
        hit = 0;
        if (obj->unkA6 < 0) {
            obj->unkA6 = 0;
        } else if (obj->unkA6 >= limit) {
            func_80032A68(obj);
            hit = -1;
        }
        if (hit == 0) {
            func_80042538((Obj *)&obj->unk7C);
        }
        if (self->unk8 == 0) {
            func_80030154(part);
        } else {
            func_8003072C((Unk8002DB90_Face *)part);
        }
    }
    obj++;
    if (first->unk34 == -1 && obj->unk2A != 0) {
        hit = 0;
        if (obj->unkA6 < 0) {
            obj->unkA6 = 0;
        } else if (obj->unkA6 >= limit) {
            func_80032A68(obj);
            hit = -1;
        }
        part = (Unk800308F8 *)&obj->unk2C;
        if (hit == 0) {
            func_80042538((Obj *)&obj->unk7C);
        }
        if (self->unk8 == 0) {
            func_80030154(part);
        } else {
            func_8003072C((Unk8002DB90_Face *)part);
        }
    }
}

typedef struct {
    s16 unk0;
    u8 pad2[2];
    s16 unk4;
    u8 pad6[0x16];
} Unk800A7A28;

extern Unk800A7A28 D_800A7A28[];
extern void func_800308F8();
extern void func_80033918(Unk800584A4 *obj, Unk800A7A28 *info);

void func_80032770(void *arg0, void *arg1, Unk800325DC_Self *self) {
    Unk800584A4 *obj = &D_800A3564[self->unkA];
    Unk800308F8 *part = (Unk800308F8 *)&obj->unk2C;
    Unk800308F8 *first = part;
    s16 limit;
    s16 hit;

    if (obj->unk2A == 0) {
        return;
    }
    switch (obj->unk62) {
    case 0:
        limit = 1;
        break;
    case 1:
        limit = 15;
        break;
    default:
        limit = 10000;
        break;
    }
    hit = 0;
    if (obj->unkA6 < 0) {
        obj->unkA6 = 0;
    } else if (obj->unkA6 >= limit) {
        func_80033918(obj, &D_800A7A28[obj->unkB2]);
        hit = -1;
    }
    if (hit == 0) {
        func_80042538((Obj *)&obj->unk7C);
    }
    if (self->unk8 == 0) {
        func_800308F8(part);
    } else {
        func_80030EA4((Unk8002DB90_Face *)part);
    }
    if (first->unk34 == -1) {
        part = (Unk800308F8 *)&obj[1].unk2C;
        if (self->unk8 == 0) {
            func_800308F8(part);
        } else {
            func_80030EA4((Unk8002DB90_Face *)part);
        }
    }
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 pad6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 padE;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 pad1C;
    s32 unk20;
    u8 pad24[6];
    s16 unk2A;
    s16 unk2C;
    s16 unk2E;
    s16 unk30;
    s16 unk32;
    s16 unk34;
    s16 unk36;
    s16 unk38;
    s16 unk3A;
    SVECTOR *unk3C[4];
    u8 pad4C[4];
    SVECTOR unk50[4];
    u8 pad70[0xC];
    s16 unk7C;
    s16 unk7E;
    s16 unk80;
    u8 pad82[4];
    s16 unk86;
    u8 pad88[4];
    s16 unk8C;
    s16 unk8E;
    s16 unk90;
    u8 pad92[2];
    s32 unk94;
    s32 unk98;
    s32 unk9C;
    u8 padA0[6];
    s16 unkA6;
    s16 unkA8;
    u8 padAA[6];
    s16 unkB0;
} Unk80033490;

extern s16 func_80050974(SVECTOR *pos, s32 arg1);
extern s16 func_800508F0(SVECTOR *pos);
extern s32 func_8004FB78(s32 *params);
void func_800335F0(Unk80033490 *obj, s16 speed);
void func_8004DE24(Unk80032344 *obj, s16 arg1);
void func_80042538(Obj *o);

void func_800328C0(s32 a0, s32 a1, Unk800584A4 *src) {
    Unk800584A4 *obj = &D_800A3564[src->unkA];
    s32 params[6];
    SVECTOR unused;
    s32 s;
    s32 c;

    if (obj->unk2A == 0) {
        return;
    }
    if (obj->unkA6 < 0) {
        obj->unkA6 = 0;
    }
    if (obj->unkA8 != 0 && obj->unkA6 == 0) {
        func_800335F0((Unk80033490 *)obj, 0x59);
    }
    s = (D_800854C0[obj->unkA & 0xFFF] * 16) >> 8;
    c = (D_800854C0[(obj->unkA + 0x400) & 0xFFF] * 16) >> 8;
    if (obj->unkA6 >= 16) {
        params[0] = 0x1E;
        params[1] = func_80050974((SVECTOR *)obj, 0x3FFF);
        params[2] = func_800508F0((SVECTOR *)obj) * 4;
        params[3] = 0x200;
        params[4] = 0;
        params[5] = 0;
        func_8004FB78(params);
        func_8004DE24((Unk80032344 *)obj, 0x10);
        obj->unk2A = 0;
    }
    obj->unk7C = obj->unk0 + c;
    obj->unk80 = obj->unk4 - s;
    obj->unk86 = obj->unkA;
    func_80042538((Obj *)&obj->unk7C);
    D_800A32E4 -= 25;
    func_80032344((Unk80032344 *)obj, 1);
    D_800A32E4 += 25;
}

typedef struct {
    SVECTOR pos;
    SVECTOR v[48];
    SVECTOR d[48];
    s16 timer;
    u8 hits[16];
    u16 frame;
} Unk80032FD8;

// NON_MATCHING: register allocation and scheduling
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/draw", func_80032A68);
#else
typedef struct {
    s16 a, b, c;
    u8 hit;
    u8 pad;
} Unk80032A68_Tri;

extern Unk80032A68_Tri D_80080594[];
extern void func_80032FD8(void);
extern void func_80056ADC(SVECTOR *v, s16 arg1);

void func_80032A68(Unk800584A4 *obj) {
    Unk8003BA6C_Task *task;
    Unk80032FD8 *e;
    SVECTOR v[15];
    s32 params[6];
    s16 x0, z0, x1, z1;
    s16 dy, y;
    s16 cx, cz;
    s16 dx, dz;
    s16 i;
    s16 k;

    if (obj->unk2A == 0) {
        return;
    }
    task = func_80021264(func_80032FD8, 1, 0x31C);
    if (task == NULL) {
        return;
    }
    params[0] = 0x1C;
    params[1] = func_80050974((SVECTOR *)obj, 0x3FFF);
    params[2] = func_800508F0((SVECTOR *)obj) * 4;
    params[3] = 0x400;
    params[4] = 0;
    params[5] = 0;
    func_8004FB78(params);
    func_80056ADC((SVECTOR *)obj, 0x200);
    obj->unk2A = 0;
    obj->unkA6 = 0;
    k = 0;
    e = (Unk80032FD8 *)task->data;
    i = 0;
    e->frame = 0;
    z1 = obj->unk5C;
    z0 = obj->unk54;
    x1 = obj->unk58;
    x0 = obj->unk50;
    dy = obj->unk5A - obj->unk42;
    y = dy;
    cx = (x1 + x0) / 2;
    e->pos.vx = cx;
    cz = (z1 + z0) / 2;
    e->pos.vz = cz;
    e->pos.vy = obj->unk2;
    do {
        v[k].vx = x1 - cx;
        v[k].vy = y;
        v[k].vz = z1 - cz;
        k++;
        v[k].vx = 0;
        v[k].vy = y;
        v[k].vz = 0;
        k++;
        v[k].vx = x0 - cx;
        v[k].vy = y;
        v[k].vz = z0 - cz;
        k++;
        y -= dy >> 2;
        i++;
    } while (i < 5);
    k = 0;
    i = 0;
    do {
        e->hits[i] = D_80080594[i].hit;
        e->v[k].vx = v[D_80080594[i].a].vx;
        e->v[k].vy = v[D_80080594[i].a].vy;
        e->v[k].vz = v[D_80080594[i].a].vz;
        k++;
        e->v[k].vx = v[D_80080594[i].b].vx;
        e->v[k].vy = v[D_80080594[i].b].vy;
        e->v[k].vz = v[D_80080594[i].b].vz;
        k++;
        e->v[k].vx = v[D_80080594[i].c].vx;
        e->v[k].vy = v[D_80080594[i].c].vy;
        e->v[k].vz = v[D_80080594[i].c].vz;
        k++;
        i++;
    } while (i < 16);
    k = 0;
    i = 0;
    do {
        dx = func_8001E9DC(20) - 10;
        e->d[k].vx = dx;
        e->d[k].vy = func_8001E9DC(100);
        dz = func_8001E9DC(20) - 10;
        e->d[k].vz = dz;
        e->d[k + 1].vx = func_8001E9DC(20) - 10;
        e->d[k + 1].vy = func_8001E9DC(100);
        e->d[k + 1].vz = func_8001E9DC(20) - 10;
        e->d[k + 2].vx = func_8001E9DC(20) - 10;
        e->d[k + 2].vy = func_8001E9DC(100);
        e->d[k + 2].vz = func_8001E9DC(20) - 10;
        if (dx < 0) {
            if (e->d[k + 1].vx > 0) {
                e->d[k + 1].vx = -e->d[k + 1].vx;
            }
            if (e->d[k + 2].vx > 0) {
                e->d[k + 2].vx = -e->d[k + 2].vx;
            }
        } else {
            if (e->d[k + 1].vx < 0) {
                e->d[k + 1].vx = -e->d[k + 1].vx;
            }
            if (e->d[k + 2].vx < 0) {
                e->d[k + 2].vx = -e->d[k + 2].vx;
            }
        }
        if (dz < 0) {
            if (e->d[k + 1].vz > 0) {
                e->d[k + 1].vz = -e->d[k + 1].vz;
            }
            if (e->d[k + 2].vz > 0) {
                e->d[k + 2].vz = -e->d[k + 2].vz;
            }
        } else {
            if (e->d[k + 1].vz < 0) {
                e->d[k + 1].vz = -e->d[k + 1].vz;
            }
            if (e->d[k + 2].vz < 0) {
                e->d[k + 2].vz = -e->d[k + 2].vz;
            }
        }
        i++;
        k += 3;
    } while (i < 16);
    e->timer = 0x40;
}
#endif

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
    u8 u0, v0;
    u16 clut;
    s32 xy1;
    u8 u1, v1;
    u16 tpage;
    s32 xy2;
    u8 u2, v2;
    u16 pad;
} Unk80032FD8_FT3;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
    s32 xy1;
    s32 xy2;
} Unk80032FD8_F3;

typedef struct {
    u32 tag;
    u32 code[2];
} Unk80032FD8_Mode;

extern void gteMIMefunc(SVECTOR *otp, SVECTOR *dfp, s32 n, s32 p);
extern void SetDrawMode();

void func_80032FD8(void) {
    Unk80032FD8 *e = (Unk80032FD8 *)D_800A317C->vals;
    Unk80032FD8_FT3 *ft;
    Unk80032FD8_F3 *f3;
    Unk80032FD8_Mode *mode;
    u32 *ot;
    s32 tpage;
    u16 clut;
    s16 i;
    s16 j;

    if (--e->timer < 0) {
        func_80021554();
        return;
    }
    tpage = *(s32 *)((u8 *)D_800A3154 + 0xB5C);
    clut = *(u16 *)((u8 *)D_800A3154 + 0xB7A);
    PushMatrix();
    LoadAverageShort12(&e->pos, &D_800A3194, 0x1000, -0x1000, &D_800A349C);
    ApplyMatrix(&D_801C0B64, &D_800A349C, &D_801C1EC4);
    RotMatrix((SVECTOR *)&D_800A2A10, &D_801FB868);
    MulMatrix2(&D_801C0B64, &D_801FB868);
    SetRotMatrix(&D_801FB868);
    func_80070C9C(&D_801FB868, &D_801C1EC4);
    SetTransMatrix(&D_801FB868);
    ft = D_800A3374;
    D_800A326C = RotTransPers((SVECTOR *)&D_800A2A10, &ft->xy0, &D_800A2EFC, &D_800A3394) >> 1;
    gteMIMefunc(e->v, e->d, 48, 0x800);
    for (i = 0; i < 48; i++) {
        e->d[i].vy -= 0x10;
        if (e->v[i].vy < 0) {
            e->v[i].vy = 0;
            e->d[i].vy = -e->d[i].vy / 2;
            e->hits[i / 3] += 0xFF;
        }
    }
    j = 0;
    if ((u32)D_800A326C >= 0x9FF) {
        e->frame++;
    } else {
        for (i = 0; i < 48; i += 3, j++) {
            if (e->hits[j] < 0x7B) {
                ft = D_800A3374;
                RotTransPers3(&e->v[i], &e->v[i + 1], &e->v[i + 2], &ft->xy0, &ft->xy1, &ft->xy2, &D_800A2EFC, &D_800A3394);
                *(s32 *)&ft->u1 = tpage;
                ft->u0 = 0x40;
                ft->v0 = 0;
                ft->u1 = 0x5F;
                ft->v1 = 0;
                ft->u2 = 0x5F;
                ft->v2 = 0x1F;
                setlen(ft, 7);
                setcode(ft, 0x27);
                ot = D_800A32E4 + D_800A326C;
                ft->clut = clut;
                if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                    AddPrim(ot, ft++);
                }
                D_800A3374 = ft;
            } else {
                f3 = D_800A3374;
                RotTransPers3(&e->v[i], &e->v[i + 1], &e->v[i + 2], &f3->xy0, &f3->xy1, &f3->xy2, &D_800A2EFC, &D_800A3394);
                if ((e->frame >> 1) == j) {
                    f3->r0 = 0xFF;
                    f3->g0 = 0xFF;
                    f3->b0 = 0xFF;
                } else {
                    f3->r0 = 0x4D;
                    f3->g0 = 0x57;
                    f3->b0 = 0x80;
                }
                setlen(f3, 4);
                setcode(f3, 0x22);
                ot = D_800A32E4 + D_800A326C;
                if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                    AddPrim(ot, f3++);
                }
                D_800A3374 = f3;
            }
        }
        mode = D_800A3374;
        SetDrawMode(mode, 1, 1, *(u16 *)((u8 *)D_800A3154 + 6), 0);
        ot = D_800A32E4 + D_800A326C;
        if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
            AddPrim(ot, mode++);
        }
        D_800A3374 = mode;
        e->frame++;
    }
    PopMatrix();
}

typedef struct {
    s16 x;
    s16 z;
    s16 angle;
} Unk80033490_Place;

typedef struct {
    s16 a;
    s16 b;
    s16 c;
} Unk80033490_Size;

extern Unk80033490_Place D_80080614[];
extern Unk80033490_Size D_8008065C[];
extern s32 D_801D7030[];

void func_80033490(Unk80033490 *obj, s16 model, s16 kind) {
    obj->unk0 = (obj->unk0 & ~0x1FF) + D_80080614[kind >> 4].x;
    obj->unk4 = (obj->unk4 & ~0x1FF) + D_80080614[kind >> 4].z;
    obj->unk8 = 0;
    obj->unkA = obj->unk3A = D_80080614[kind >> 4].angle;
    obj->unkC = 0;
    obj->unk10 = 0x1000;
    obj->unk14 = 0x1000;
    obj->unk18 = 0x1000;
    obj->unk20 = D_801D7030[model];
    kind &= 0xF;
    obj->unk30 = obj->unk38 = D_8008065C[kind].a;
    obj->unk2E = obj->unk36 = D_8008065C[kind].b;
    obj->unk2C = obj->unk34 = D_8008065C[kind].c;
    obj->unk32 = 0;
    obj->unk3C[0] = &obj->unk50[0];
    obj->unk3C[1] = &obj->unk50[1];
    obj->unk3C[2] = &obj->unk50[2];
    obj->unk3C[3] = &obj->unk50[3];
    obj->unk7C = obj->unk0;
    obj->unk7E = obj->unk2;
    obj->unk80 = obj->unk4;
    obj->unkA6 = 0;
    obj->unkA8 = 0;
    obj->unkB0 = 0;
    obj->unk94 = 0x100;
    obj->unk98 = 0x400;
    obj->unk9C = 0x60;
    obj->unk8C = 0;
    obj->unk8E = 0;
    obj->unk90 = 0;
    obj->unk86 = obj->unkA;
}

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    char pad6[4];
    s16 unkA;
    char padC[4];
    s16 unk10;
    s16 unk12;
    s16 unk14;
    char pad16[2];
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    char pad24[4];
    s16 unk28;
    s16 unk2A;
    s16 unk2C;
    s16 unk2E;
    char pad30[2];
    s16 unk32;
    s16 unk34;
    s8 unk36;
    u8 unk37;
} Unk80041178;

typedef struct {
    s16 id;
    s16 pad2;
    Unk80041178 *obj;
} Unk80041178Entry;

typedef struct {
    s16 count;
    s16 pad2;
    Unk80041178Entry entries[1];
} Unk80041178List;

extern struct {
    char pad0[0x1C];
    Unk80041178List *list;
} *D_801F7D28;

typedef struct {
    u8 pad0[0xA];
    s16 unkA;
    u8 padC[0x20];
    s16 unk2C;
    u8 pad2E[0x6E];
    s32 unk9C;
} Unk80033820_Obj;

typedef struct {
    s16 speed;
    s16 dir;
    s16 count;
    s16 timer;
    Unk80033820_Obj *obj;
} Unk80033820;

extern s16 func_80050974(SVECTOR *pos, s32 arg1);
extern s16 func_800508F0(SVECTOR *pos);
extern s32 func_8004FB78(s32 *params);
extern void func_80033820(void);

void func_800335F0(Unk80033490 *obj, s16 speed) {
    Unk80041178List *list = D_801F7D28->list;
    Unk8003BA6C_Task *task;
    Unk80033820 *data;
    Unk8002A35C *target;
    s32 params[6];
    SVECTOR unused;
    s32 best;
    s32 dist;
    s16 i;
    s16 nearest;
    s16 dx;
    s16 dz;

    if (obj->unk2C == 1 || obj->unk2C == 5 || obj->unk2A == 0) {
        return;
    }
    params[0] = 0x1D;
    params[1] = func_80050974((SVECTOR *)obj, 0x3FFF);
    params[2] = func_800508F0((SVECTOR *)obj) * 4;
    params[3] = 0x580;
    params[4] = 0;
    params[5] = 0;
    func_8004FB78(params);
    task = func_80021264(func_80033820, 1, 0xC);
    if (task == NULL) {
        return;
    }
    data = (Unk80033820 *)task->data;
    data->speed = speed;
    data->dir = obj->unk2E;
    data->count = 50;
    data->obj = (Unk80033820_Obj *)obj;
    data->timer = obj->unk30;
    obj->unk2C = 1;
    best = 0x7FFFFFFF;
    nearest = 0;
    for (i = 0; i < list->count; i++) {
        dist = func_8002A35C((Unk8002A35C *)list->entries[i].obj, (Unk8002A35C *)obj);
        if (dist < best) {
            best = dist;
            nearest = i;
        }
    }
    target = (Unk8002A35C *)list->entries[nearest].obj;
    dx = obj->unk0 - target->x;
    dz = obj->unk4 - target->z;
    data->timer = 0x400;
    switch (obj->unkA >> 10) {
    case 0:
        if (dz > 0) {
            data->dir = 0;
        }
        if (dz < 0) {
            data->dir = 1;
        }
        break;
    case 1:
        if (dx > 0) {
            data->dir = 0;
        }
        if (dx < 0) {
            data->dir = 1;
        }
        break;
    case 2:
        if (dz > 0) {
            data->dir = 1;
        }
        if (dz < 0) {
            data->dir = 0;
        }
        break;
    case 3:
        if (dx > 0) {
            data->dir = 1;
        }
        if (dx < 0) {
            data->dir = 0;
        }
        break;
    }
}

void func_80033820(void) {
    Unk80033820 *data = (Unk80033820 *)D_800A317C->vals;
    Unk80033820_Obj *obj = data->obj;
    s16 *state = &obj->unk2C;

    if (data->dir != 0) {
        obj->unkA += data->speed;
    } else {
        obj->unkA -= data->speed;
    }
    data->timer -= data->speed;
    if (data->timer < 0) {
        data->speed = 20;
        if (data->dir != 0) {
            data->dir = 0;
        } else {
            data->dir = 1;
        }
        data->count = 5;
        data->timer = 0x400;
    }
    data->speed -= 4;
    data->count--;
    if (data->count < 0) {
        func_80021554();
        obj->unk9C = 32;
        *state = 5;
    }
}

typedef struct {
    s16 x, y, z;
    u8 pad6[2];
    SVECTOR rot;
    SVECTOR v[32];
    SVECTOR vel[32];
    SVECTOR mid[8];
    SVECTOR pos;
    SVECTOR ang;
    u8 pad260[8];
    s32 scale[3];
    u8 pad274[0x14];
    s16 timer[32];
    s16 unk2C8[8];
    s16 unk2D8[8];
    s16 unk2E8[8];
    u8 uv[32][2];
    s16 unk338;
    s16 unk33A;
    s16 unk33C;
    s16 unk33E;
    s16 unk340;
    u16 unk342;
    s16 unk344;
    s16 unk346;
    s16 unk348;
    s16 unk34A;
    s16 unk34C;
    s16 unk34E;
    s16 unk350;
} Unk80033918;

// NON_MATCHING: scheduling, registers and branch layout; frame matches with the unused locals
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/draw", func_80033918);
#else
extern void func_80034194(void);

void func_80033918(Unk800584A4 *obj, Unk800A7A28 *info) {
    VECTOR v;
    SVECTOR sv;
    Unk8003BA6C_Task *task;
    Unk80033918 *d;
    u8 *tex;
    s16 x0, z0, x1, z1;
    s16 cx, cz;
    s16 y;
    s16 rowh;
    s16 sx0, sx1, sz0, sz1;
    s16 vx0, vx1, vz0;
    s16 t;
    s16 r0, r1;
    s16 spd;
    s16 life;
    s16 i, j, k, r;
    u8 u0, v0;
    u8 vofs, vstep;

    if (obj->unk2A == 0) {
        return;
    }
    task = func_80021264(func_80034194, 1, 0x354);
    if (task == NULL) {
        return;
    }
    obj->unk2A = 0;
    obj->unkA6 = 0;
    vofs = 0;
    life = 30;
    d = (Unk80033918 *)task->data;
    d->unk34A = 1;
    x0 = obj->unk58;
    z0 = obj->unk5C;
    x1 = obj->unk50;
    y = obj->unk5A - obj->unk42;
    rowh = y >> 2;
    z1 = obj->unk54;
    d->unk34E = y >> 4;
    cx = (x0 + x1) / 2;
    d->x = cx;
    d->rot.vx = 0;
    d->rot.vy = 0;
    d->rot.vz = 0;
    cz = (z0 + z1) / 2;
    d->z = cz;
    d->y = obj->unk2;
    x0 -= cx;
    d->unk342 = obj->unk3C;
    vstep = 8;
    z0 -= cz;
    d->unk346 = 4;
    d->unk344 = obj->unk3E;
    tex = (u8 *)D_800A3154 + d->unk342;
    u0 = tex[0];
    z1 -= cz;
    v0 = tex[1];
    x1 -= cx;
    r0 = (s16)func_8001E9DC(10) + 30;
    r1 = (s16)func_8001E9DC(10) + 30;
    if (x0 != x1) {
        d->unk33A = -1;
        d->unk33E = 0;
        if (info->unk4 >= 0) {
            d->unk33C = 1;
        } else {
            d->unk33C = -1;
        }
        sz0 = 0;
        sz1 = 0;
        if (x0 < 0) {
            sx0 = -1;
            sx1 = 1;
        } else {
            sx0 = 1;
            sx1 = -1;
        }
    } else {
        d->unk33A = 0;
        d->unk33E = -1;
        if (info->unk0 < 0) {
            d->unk340 = 1;
        } else {
            d->unk340 = -1;
        }
        sx0 = 0;
        sx1 = 0;
        if (z0 < 0) {
            sz0 = -1;
            sz1 = 1;
        } else {
            sz0 = 1;
            sz1 = -1;
        }
    }
    spd = 5;
    d->unk348 = 0x1000;
    for (i = 0; i < 32; i++) {
        d->vel[i].vx = 0;
        d->vel[i].vy = 0;
        d->vel[i].vz = 0;
    }
    for (r = 0; r < 32; r += 8) {
        vx0 = ((s16)func_8001E9DC(2) + spd) * sx0;
        vx1 = ((s16)func_8001E9DC(2) + spd) * sx1;
        vz0 = ((s16)func_8001E9DC(2) + spd) * sz0;
        t = (s16)func_8001E9DC(2);
        d->v[r + 2].vx = x0;
        d->v[r].vx = x0;
        d->v[r + 6].vx = 0;
        d->v[r + 4].vx = 0;
        d->v[r + 3].vx = 0;
        d->v[r + 1].vx = 0;
        d->v[r + 7].vx = x1;
        d->v[r + 5].vx = x1;
        for (j = 0; j < 2; j++) {
            d->v[r + j].vy = y;
            d->v[r + j + 2].vy = y - rowh;
            d->v[r + j + 4].vy = y;
            d->v[r + j + 6].vy = y - rowh;
        }
        d->v[r + 2].vz = z0;
        d->v[r].vz = z0;
        d->v[r + 6].vz = 0;
        d->v[r + 4].vz = 0;
        d->v[r + 3].vz = 0;
        d->v[r + 1].vz = 0;
        d->v[r + 7].vz = z1;
        d->v[r + 5].vz = z1;
        d->uv[r + 2][0] = u0;
        d->uv[r][0] = u0;
        d->uv[r + 6][0] = u0 + 0x10;
        d->uv[r + 4][0] = u0 + 0x10;
        d->uv[r + 3][0] = u0 + 0x10;
        d->uv[r + 1][0] = u0 + 0x10;
        d->uv[r + 7][0] = u0 + 0x1F;
        d->uv[r + 5][0] = u0 + 0x1F;
        for (j = 0; j < 2; j++) {
            d->uv[r + j][1] = v0 + vofs;
            d->uv[r + j + 2][1] = v0 + vstep;
            d->uv[r + j + 4][1] = v0 + vofs;
            d->uv[r + j + 6][1] = v0 + vstep;
        }
        for (j = 0; j < 4; j++) {
            d->vel[r + j].vy = r0;
            d->vel[r + j].vz = vz0;
            d->vel[r + j].vx = vx0;
            d->vel[r + j + 4].vx = vx1;
            d->vel[r + j + 4].vz = (t + spd) * sz1;
            d->vel[r + j + 4].vy = r1;
        }
        for (k = r; k < r + 8; k++) {
            d->timer[k] = r0 + (s16)func_8001E9DC(20);
        }
        spd--;
        life -= 5;
        r0 = (s16)func_8001E9DC(10) + life;
        r1 = (s16)func_8001E9DC(10) + life;
        vstep += 8;
        vofs += 8;
        if (vstep == 0x20) {
            vstep = 0x1F;
        }
        y -= rowh;
    }
    d->unk34C = ABS(x0) >> 4;
    d->unk350 = ABS(z0) >> 4;
    for (i = 0; i < 8; i++) {
        d->unk2C8[i] = 0;
        d->unk2E8[i] = 1;
        d->unk2D8[i] = (s16)func_8001E9DC(9 - i) + 6;
    }
    d->unk338 = 120;
    d->pos.vx = obj->unk7C;
    d->pos.vy = obj->unk7E;
    d->pos.vz = obj->unk80;
    d->ang.vx = obj->unk84;
    d->ang.vy = obj->unk86;
    d->ang.vz = obj->unk88;
    d->scale[0] = obj->unk94;
    d->scale[1] = obj->unk98;
    d->scale[2] = obj->unk9C;
}
#endif

typedef struct {
    s16 x, y;
} Unk80034194_Pair;

extern Unk80034194_Pair D_800806BC[8][4];
extern Unk80034194_Pair D_8008073C[8][4];
extern s16 D_801C0B44[];
extern SVECTOR D_800A34B4;

int abs(int);
void func_80034194(void) {
    Unk80033918 *d = (Unk80033918 *)D_800A317C->vals;
    VECTOR out;
    s16 sxy[2];
    s32 sound[6];
    Unk80029944_FT4 *p;
    u8 *tex;
    u8 *base;
    u32 *ot;
    s16 i;
    s16 hit;
    s32 a, b;
    s16 sum;
    s16 c;
    s16 size, ofs;
    u8 u, v;
    s16 k;

    if (--d->unk338 < 0) {
        func_80021554();
        return;
    }
    d->unk346 += 2;
    if (d->unk34A == 1) {
        hit = 0;
        if (d->unk33A != 0) {
            if (d->unk33C == 1) {
                d->rot.vx += d->unk346;
                if (d->rot.vx > 0x400) {
                    d->rot.vx = 0x400;
                    hit = -1;
                }
            } else {
                d->rot.vx -= d->unk346;
                if (d->rot.vx < -0x400) {
                    d->rot.vx = -0x400;
                    hit = -1;
                }
            }
            if (hit) {
                d->unk34A++;
                sound[0] = 0x1B;
                sound[1] = func_80050974((SVECTOR *)d, 0x2000);
                sound[2] = func_800508F0((SVECTOR *)d) * 4;
                sound[3] = 0x400;
                sound[4] = 0;
                sound[5] = 0;
                func_8004FB78(sound);
                func_80056ADC((SVECTOR *)d, 0x200);
                for (i = 0; i < 32; i += 4) {
                    d->v[i].vx = D_8008073C[i >> 2][0].x * d->unk34C;
                    d->v[i + 1].vx = D_8008073C[i >> 2][1].x * d->unk34C;
                    d->v[i + 2].vx = D_8008073C[i >> 2][2].x * d->unk34C;
                    d->v[i + 3].vx = D_8008073C[i >> 2][3].x * d->unk34C;
                }
            }
        } else {
            if (d->unk340 == 1) {
                d->rot.vz += d->unk346;
                if (d->rot.vz > 0x400) {
                    d->rot.vz = 0x400;
                    hit = -1;
                }
            } else {
                d->rot.vz -= d->unk346;
                if (d->rot.vz < -0x400) {
                    d->rot.vz = -0x400;
                    hit = -1;
                }
            }
            if (hit) {
                d->unk34A++;
                sound[0] = 0x1B;
                sound[1] = func_80050974((SVECTOR *)d, 0x2000);
                sound[2] = func_800508F0((SVECTOR *)d) * 4;
                sound[3] = 0x400;
                sound[4] = 0;
                sound[5] = 0;
                func_8004FB78(sound);
                for (i = 0; i < 32; i += 4) {
                    d->v[i].vz = D_8008073C[i >> 2][0].x * d->unk350;
                    d->v[i + 1].vz = D_8008073C[i >> 2][1].x * d->unk350;
                    d->v[i + 2].vz = D_8008073C[i >> 2][2].x * d->unk350;
                    d->v[i + 3].vz = D_8008073C[i >> 2][3].x * d->unk350;
                }
            }
        }
        if (d->unk34A == 2) {
            u = d->uv[0][0];
            v = d->uv[0][1];
            for (i = 0; i < 32; i += 4) {
                d->v[i].vy = D_8008073C[i >> 2][0].y * d->unk34E;
                d->v[i + 1].vy = D_8008073C[i >> 2][1].y * d->unk34E;
                d->v[i + 2].vy = D_8008073C[i >> 2][2].y * d->unk34E;
                d->v[i + 3].vy = D_8008073C[i >> 2][3].y * d->unk34E;
                d->uv[i][0] = u + D_800806BC[i >> 2][0].x;
                d->uv[i][1] = v + D_800806BC[i >> 2][0].y;
                d->uv[i + 1][0] = u + D_800806BC[i >> 2][1].x;
                d->uv[i + 1][1] = v + D_800806BC[i >> 2][1].y;
                d->uv[i + 2][0] = u + D_800806BC[i >> 2][2].x;
                d->uv[i + 2][1] = v + D_800806BC[i >> 2][2].y;
                d->uv[i + 3][0] = u + D_800806BC[i >> 2][3].x;
                d->uv[i + 3][1] = v + D_800806BC[i >> 2][3].y;
                d->unk2C8[i >> 2] = 1;
            }
        }
    }
    PushMatrix();
    LoadAverageShort12((SVECTOR *)d, &D_800A3194, 0x1000, -0x1000, &D_800A349C);
    ApplyMatrix(&D_801C0B64, &D_800A349C, &D_801C1EC4);
    RotMatrix(&d->rot, &D_801FB868);
    ApplyMatrix(&D_801FB868, &d->v[1], &out);
    MulMatrix2(&D_801C0B64, &D_801FB868);
    SetRotMatrix(&D_801FB868);
    func_80070C9C(&D_801FB868, &D_801C1EC4);
    SetTransMatrix(&D_801FB868);
    if (d->unk34A == 1) {
        a = abs(d->rot.vx);
        b = abs(d->rot.vz);
        sum = a + b;
        if (sum < 0x300) {
            D_800A34B4.vx = out.vx + d->x;
            if (sum < 0x100) {
                D_800A34B4.vy = d->y - (0x100 - (a + b)) * 4;
            } else {
                D_800A34B4.vy = d->y;
            }
            D_800A34B4.vz = out.vz + d->z;
            func_80036DE8((Unk8002A35C *)&D_800A34B4, 0, 0, 4);
        }
    }
    p = D_800A3374;
    for (i = 0; i < 32; i += 4) {
        if (d->unk2E8[i >> 2] == 0) {
            continue;
        }
        D_800A326C = RotTransPers4(&d->v[i], &d->v[i + 1], &d->v[i + 2], &d->v[i + 3],
                                   (s32 *)&p->x0, (s32 *)&p->x1, (s32 *)&p->x2, (s32 *)&p->x3,
                                   &D_800A2EFC, &D_800A3394);
        D_800A326C = func_800293A4();
        if (D_800A326C < 8 || D_800A326C >= 0x9FF) {
            continue;
        }
        tex = (u8 *)d->unk342;
        tex += (u32)D_800A3154;
        *(u32 *)&p->u1 = *(u32 *)(tex + 4);
        p->u0 = d->uv[i][0];
        p->v0 = d->uv[i][1];
        p->u1 = d->uv[i + 1][0];
        p->v1 = d->uv[i + 1][1];
        p->u2 = d->uv[i + 2][0];
        p->v2 = d->uv[i + 2][1];
        p->u3 = d->uv[i + 3][0];
        p->v3 = d->uv[i + 3][1];
        p->clut = ((u16 *)tex)[(d->unk344 >> 8) + 14];
        if (D_800A326C > D_800A2A22) {
            c = (0x100 - (D_800A326C - D_800A2A22)) >> 1;
            if (c > 0x80) {
                c = 0x80;
            }
        } else {
            c = 0x80;
        }
        if (c > 0) {
            p->r0 = c;
            p->g0 = c;
            p->b0 = c;
            setlen(p, 9);
            setcode(p, 0x2C);
            ot = D_800A32E4 + D_800A326C;
            if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                AddPrim(ot, p);
            }
            p++;
        }
    }
    for (i = 0; i < 8; i++) {
        if (d->unk2C8[i] <= 0x80) {
            continue;
        }
        D_800A326C = RotTransPers(&d->mid[i], (s32 *)sxy, &D_800A2EFC, &D_800A3394) >> 1;
        if (D_800A326C < 8 || D_800A326C >= 0x9FF) {
            continue;
        }
        base = (u8 *)D_800A3154;
        *(u16 *)&p->u0 = *(u16 *)(base + 0xBDC);
        *(u32 *)&p->u1 = *(u32 *)(base + 0xBF0);
        *(u16 *)&p->u2 = *(u16 *)(base + 0xBE4);
        *(u16 *)&p->u3 = *(u16 *)(base + 0xBE8);
        p->clut = *(u16 *)(base + 0xBFE);
        size = (d->unk2C8[i] - 0x80) >> 1;
        ofs = 0x28 - (size >> 1);
        p->x0 = sxy[0] - ofs + (D_801C0B44[i] >> 4);
        p->y0 = sxy[1] - ofs + (D_801C0B44[i + 1] >> 4);
        p->x1 = sxy[0] + ofs + (D_801C0B44[i + 2] >> 4);
        p->y1 = sxy[1] - ofs + (D_801C0B44[i + 3] >> 4);
        p->x2 = sxy[0] - ofs + (D_801C0B44[i + 4] >> 4);
        p->y2 = sxy[1] + ofs + (D_801C0B44[i + 5] >> 4);
        p->x3 = sxy[0] + ofs + (D_801C0B44[i + 6] >> 4);
        p->y3 = sxy[1] + ofs + (D_801C0B44[i + 7] >> 4);
        p->r0 = size;
        p->g0 = size;
        p->b0 = size;
        setlen(p, 9);
        setcode(p, 0x2E);
        ot = D_800A32E4 + D_800A326C;
        if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
            AddPrim(ot, p);
        }
        p++;
    }
    D_800A3374 = p;
    PopMatrix();
    if (d->unk34A == 1) {
        return;
    }
    for (i = 0; i < 32; i++) {
        if (d->unk2E8[i >> 2] == 0) {
            continue;
        }
        LoadAverageShort12(&d->v[i], &d->vel[i], 0x1000, d->unk348, &d->v[i]);
        hit = 0;
        if (d->unk33A != -1) {
            if (d->unk340 == 1) {
                d->v[i].vx += d->timer[i];
                if (d->v[i].vx < 0) {
                    d->v[i].vx = 0;
                    hit = -1;
                }
            } else {
                d->v[i].vx -= d->timer[i];
                if (d->v[i].vx > 0) {
                    d->v[i].vx = 0;
                    hit = -1;
                }
            }
        } else {
            if (d->unk33C == 1) {
                d->v[i].vz -= d->timer[i];
                if (d->v[i].vz > 0) {
                    d->v[i].vz = 0;
                    hit = -1;
                }
            } else {
                d->v[i].vz += d->timer[i];
                if (d->v[i].vz < 0) {
                    d->v[i].vz = 0;
                    hit = -1;
                }
            }
        }
        if (hit) {
            d->timer[i] = -d->timer[i] / 2;
            if (d->timer[i] < 3) {
                d->unk2E8[i >> 2] = 0;
            }
        }
        d->timer[i] -= 5;
    }
    for (i = 0; i < 8; i++) {
        if (d->unk2C8[i] == 1) {
            k = i << 2;
            d->mid[i].vx = (d->v[k].vx + d->v[k + 1].vx + d->v[k + 2].vx + d->v[k + 3].vx) / 4;
            d->mid[i].vy = (d->v[k].vy + d->v[k + 1].vy + d->v[k + 2].vy + d->v[k + 3].vy) / 4;
            d->mid[i].vz = (d->v[k].vz + d->v[k + 1].vz + d->v[k + 2].vz + d->v[k + 3].vz) / 4;
            d->unk2C8[i] = (s16)func_8001E9DC(7) * 4 + 0xE0;
        }
        if (d->unk2C8[i] != 0) {
            d->mid[i].vy += 3;
            if (d->unk33A != 0) {
                d->mid[i].vz -= d->unk2D8[i] * d->unk33C;
            } else {
                d->mid[i].vx += d->unk2D8[i] * d->unk340;
            }
            d->unk2C8[i]--;
        }
    }
    d->unk348 -= 0x80;
    if (d->unk348 < 0) {
        d->unk348 = 0;
    }
}

typedef struct {
    SVECTOR *v[3];
    s32 unkC;
    u16 unk10;
    u16 unk12;
} Unk8003516C_Face;

typedef struct {
    u8 *data;
    s16 used[10];
    s16 count;
    s16 timer;
    s16 state;
    s16 pad1E;
    s16 left;
} Unk8003516C_Faces;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad6;
    s16 rx;
    s16 ry;
    s16 rz;
    s16 padE;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    u8 pad1C[0x10];
    Unk8003516C_Faces faces;
} Unk8003516C;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad6;
    s16 rx;
    s16 ry;
    s16 rz;
    s16 padE;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 pad1C;
    s16 v0[4];
    s16 v1[4];
    s16 v2[4];
    s16 unk38;
    s16 unk3A;
    s16 unk3C;
    s16 pad3E;
    s16 unk40;
    s16 unk42;
    s16 unk44;
    s16 pad46;
    s16 unk48;
    s16 unk4A;
    s16 unk4C;
    u8 pad4E[0xA];
    s16 unk58;
    s16 unk5A;
    s16 unk5C;
    s16 pad5E;
    s16 unk60;
    s16 unk62;
    s16 unk64;
    s16 pad66;
    s16 unk68;
    s16 pad6A;
    s16 unk6C;
    u8 pad6E[0xA];
    s16 unk78[4];
    s16 unk80[4];
    u16 unk88;
    u16 unk8A;
    s16 unk8C;
    s16 unk8E;
    s16 unk90;
} Unk8003516C_Debris;

extern void func_800354B0();

void func_8003516C(Unk8003516C *obj) {
    Unk8003516C_Debris *d;
    Unk8003516C_Faces *faces;
    Unk8003BA6C_Task *task;
    Unk8003516C_Face *f;
    s16 i;
    s16 found;
    s16 v;

    obj->faces.state = 9;
    faces = &obj->faces;
    if (obj->faces.left == 0 || obj->faces.timer != 0) {
        return;
    }
    task = func_80021264(func_800354B0, 1, 0x94);
    if (task == NULL) {
        return;
    }
    d = (Unk8003516C_Debris *)task->data;
    i = func_8001E9DC(obj->faces.count);
    obj->faces.timer = 10;
    found = 0;
    obj->faces.left--;
    do {
        if (faces->used[i] != 0) {
            faces->used[i] = 0;
            found = 1;
        } else if (++i >= faces->count) {
            i = 0;
        }
    } while (!found);
    d->x = obj->x;
    d->y = obj->y;
    d->z = obj->z;
    d->rx = obj->rx;
    d->ry = obj->ry;
    d->rz = obj->rz;
    d->unk10 = obj->unk10;
    d->unk14 = obj->unk14;
    d->unk18 = obj->unk18;
    f = (Unk8003516C_Face *)(faces->data + 8);
    f += i;
    d->v0[0] = f->v[0]->vx;
    d->v0[1] = f->v[0]->vy;
    d->v0[2] = f->v[0]->vz;
    d->v1[0] = f->v[1]->vx;
    d->v1[1] = f->v[1]->vy;
    d->v1[2] = f->v[1]->vz;
    d->v2[0] = f->v[2]->vx;
    d->v2[1] = f->v[2]->vy;
    d->v2[2] = f->v[2]->vz;
    d->unk88 = f->unk10;
    d->unk8A = f->unk12;
    d->unk38 = d->unk40 = v = func_8001E9DC(30) - 15;
    d->unk48 = -v;
    d->unk3C = d->unk44 = d->unk4C = func_8001E9DC(30) - 15;
    d->unk3A = 20;
    d->unk42 = 20;
    d->unk4A = d->unk3A;
    if (d->unk38 < 0) {
        d->unk58 = d->unk60 = d->unk68 = 2;
    } else {
        d->unk58 = d->unk60 = d->unk68 = -2;
    }
    if (d->unk3C < 0) {
        d->unk5C = d->unk64 = d->unk6C = 2;
    } else {
        d->unk5C = d->unk64 = d->unk6C = -2;
    }
    d->unk62 = 0;
    d->unk5A = 0;
    d->unk8C = 10;
    d->unk8E = 600;
    for (i = 0; i < 3; i++) {
        d->unk78[i] = func_8001E9DC(14) - 7;
        if (d->unk78[i] < 0) {
            d->unk80[i] = -1;
        } else {
            d->unk80[i] = 1;
        }
    }
    d->unk90 = 0;
}

typedef struct {
    SVECTOR pos;
    SVECTOR rot;
    VECTOR scale;
    SVECTOR v[3];
    SVECTOR vel[3];
    u8 pad50[8];
    SVECTOR acc[3];
    u8 pad70[8];
    s16 wob[3];
    u8 pad7E[2];
    s16 wobv[3];
    u8 pad86[2];
    u16 unk88;
    u16 unk8A;
    u8 pad8C[2];
    s16 timer;
    s16 state;
} Obj800354B0;

typedef struct {
    SVECTOR *v0;
    SVECTOR *v1;
    SVECTOR *v2;
    u32 pad;
    u16 unk10;
    u16 unk12;
} Unk800354B0_Tri;

extern void (*D_8007FFB4)(Unk800354B0_Tri *tri);
extern MATRIX *RotMatrix(SVECTOR *r, MATRIX *m);

void func_800354B0(void) {
    Obj800354B0 *obj = (Obj800354B0 *)D_800A317C->vals;
    Unk800354B0_Tri tri;
    s16 i;

    PushMatrix();
    LoadAverageShort12(&obj->pos, &D_800A3194, 0x1000, -0x1000, &D_800A349C);
    ApplyMatrix(&D_801C0B64, &D_800A349C, &D_801C1EC4);
    RotMatrix(&obj->rot, &D_801FB868);
    ScaleMatrix(&D_801FB868, &obj->scale);
    MulMatrix2(&D_801C0B64, &D_801FB868);
    SetRotMatrix(&D_801FB868);
    func_80070C9C(&D_801FB868, &D_801C1EC4);
    SetTransMatrix(&D_801FB868);
    tri.v0 = &obj->v[0];
    tri.v1 = &obj->v[1];
    tri.v2 = &obj->v[2];
    tri.unk10 = obj->unk88;
    tri.unk12 = obj->unk8A;
    D_8007FFB4(&tri);
    PopMatrix();

    if (obj->state != 1) {
        obj->v[0].vy -= obj->vel[0].vy;
        obj->v[1].vy -= obj->vel[1].vy;
        obj->v[2].vy -= obj->vel[2].vy;
        obj->v[0].vx -= obj->vel[0].vx;
        obj->v[0].vz -= obj->vel[0].vz;
        obj->v[1].vx -= obj->vel[1].vx;
        obj->v[1].vz -= obj->vel[1].vz;
        obj->v[2].vx -= obj->vel[2].vx;
        obj->v[2].vz -= obj->vel[2].vz;
        obj->v[0].vy += obj->wob[0];
        obj->v[1].vy += obj->wob[1];
        obj->v[2].vy += obj->wob[2];
        for (i = 0; i < 3; i++) {
            obj->vel[i].vx += obj->acc[i].vx;
            obj->vel[i].vz += obj->acc[i].vz;
            if (obj->vel[i].vx < -15) {
                obj->vel[i].vx = -15;
                obj->acc[i].vx = 2;
            } else if (obj->vel[i].vx > 15) {
                obj->vel[i].vx = 15;
                obj->acc[i].vx = -2;
            }
            if (obj->vel[i].vz < -15) {
                obj->vel[i].vz = -15;
                obj->acc[i].vz = 2;
            } else if (obj->vel[i].vz > 15) {
                obj->vel[i].vz = 15;
                obj->acc[i].vz = -2;
            }
        }
        if (obj->v[0].vy < 10) {
            obj->v[0].vy = 10;
            obj->vel[0].vx = 0;
            obj->vel[0].vz = 0;
            obj->acc[0].vx = 0;
            obj->acc[0].vz = 0;
        }
        if (obj->v[1].vy < 10) {
            obj->v[1].vy = 10;
            obj->vel[1].vx = 0;
            obj->vel[1].vz = 0;
            obj->acc[1].vx = 0;
            obj->acc[1].vz = 0;
        }
        if (obj->v[2].vy < 10) {
            obj->v[2].vy = 10;
            obj->vel[2].vx = 0;
            obj->vel[2].vz = 0;
            obj->acc[2].vx = 0;
            obj->acc[2].vz = 0;
        }
        for (i = 0; i < 3; i++) {
            obj->wob[i] += obj->wobv[i];
            if (obj->wob[i] < -7) {
                obj->wob[i] = -7;
                obj->wobv[i] = 1;
            } else if (obj->wob[i] > 7) {
                obj->wob[i] = 7;
                obj->wobv[i] = -1;
            }
        }
        if (obj->v[0].vy == 10 && obj->v[1].vy == obj->v[0].vy && obj->v[2].vy == obj->v[1].vy) {
            obj->timer = 10;
            obj->state = 1;
        }
    }
    if (--obj->timer == 0) {
        func_80021554();
    }
}

typedef struct {
    SVECTOR *parts[4];
    u8 pad10[4];
    SVECTOR part[4];
    u8 pad34[0x12];
    s16 unk46;
    s16 unk48;
    s16 type;
} Unk800358F0_Parts;

typedef struct {
    SVECTOR pos;
    SVECTOR rot;
    s32 scale[3];
    u8 pad1C[4];
    s32 unk20;
    u8 pad24[4];
    u16 unk28;
    u8 pad2A[2];
    Unk800358F0_Parts sub;
    u8 pad78[4];
    SVECTOR unk7C;
    SVECTOR unk84;
    u8 pad8C[8];
    s32 unk94;
    s32 unk98;
    s32 unk9C;
    u8 padA0[6];
    s16 unkA6;
    s16 unkA8;
    u8 padAA[0xA];
} Unk800358F0_Body;

typedef struct {
    s16 v[4];
} Unk800358F0_Tbl;

typedef struct {
    Unk800358F0_Body a;
    Unk800358F0_Body b;
} Unk800358F0;

extern Unk800358F0_Tbl D_800A2A88;
extern s16 D_800A2FFC;
extern s32 D_800A301C;
extern s16 D_800A3074;

void func_800358F0(Unk800358F0 *obj, s16 type, s32 dir) {
    Unk800358F0_Tbl tbl = D_800A2A88;
    Unk800358F0_Parts *s;
    Unk800358F0_Body *b;
    s16 k;
    s16 r;
    s32 sn;
    s32 cs;

    s = &obj->a.sub;
    b = &obj->b;
    s->unk46 = 0;
    s->unk48 = 0;
    s->parts[0] = &s->part[0];
    s->parts[1] = &s->part[1];
    s->parts[2] = &s->part[2];
    s->parts[3] = &s->part[3];
    if (type == 0x62) {
        k = 3;
    } else {
        k = type - 0x3E;
    }
    s->type = k;
    b->pos.vx = obj->a.pos.vx;
    b->pos.vy = obj->a.pos.vy;
    b->pos.vz = obj->a.pos.vz;
    obj->a.rot.vx = b->rot.vx = 0;
    obj->a.rot.vy = b->rot.vy = dir << 9;
    obj->a.rot.vz = b->rot.vz = 0;
    obj->a.scale[0] = b->scale[0] = 0x3000;
    obj->a.scale[1] = b->scale[1] = 0x3000;
    obj->a.scale[2] = b->scale[2] = 0x3000;
    obj->a.unk20 = D_801D70F0[tbl.v[k]];
    b->unk20 = D_801D70F0[59];
    obj->a.unk7C.vx = b->unk7C.vx = obj->a.pos.vx;
    obj->a.unk7C.vy = b->unk7C.vy = obj->a.pos.vy;
    obj->a.unk7C.vz = b->unk7C.vz = obj->a.pos.vz;
    obj->a.unk84.vx = b->unk84.vx = obj->a.rot.vx;
    obj->a.unk84.vy = b->unk84.vy = obj->a.rot.vy;
    obj->a.unk84.vz = b->unk84.vz = obj->a.rot.vz;
    obj->a.unkA6 = b->unkA6 = 0;
    obj->a.unkA8 = b->unkA8 = 0;
    obj->a.unk94 = 0x180;
    obj->a.unk98 = 0x180;
    obj->a.unk9C = 0x460;
    b->unk94 = 0x180;
    b->unk98 = 0x100;
    b->unk9C = 0x180;
    b->unk7C.vy += obj->a.unk98;
    if (D_800A2FFC == 0) {
        D_800A301C++;
        D_800A3074++;
    }
    r = obj->a.rot.vy;
    sn = D_800854C0[r & 0xFFF];
    cs = D_800854C0[(r + 0x400) & 0xFFF];
    b->unk28 = 0xFFFF;
    b->unk7C.vx -= (sn * 128) >> 12;
    b->unk7C.vz -= (cs * 128) >> 12;
}

extern Unk800358F0_Tbl D_800A2A90;

typedef struct {
    u8 pad0[0x44];
    s16 unk44;
    s16 unk46;
    s16 unk48;
    s16 unk4A;
} Sub80035B38;

void func_80035B38(void *arg0, void *arg1, Unk800584A4 *self) {
    Unk800584A4 *obj = &D_800A3564[self->unkA];
    Sub80035B38 *sub;
    Unk800584A4 *b;
    s32 params[6];
    Unk800358F0_Tbl ta = D_800A2A88;
    Unk800358F0_Tbl tb = D_800A2A90;
    SVECTOR sv;
    SVECTOR *pos;

    b = obj + 1;
    sub = (Sub80035B38 *)&obj->unk2C;
    if (obj->unk2A == 0) {
        return;
    }
    func_80032344((Unk80032344 *)obj, 1);
    if (obj->unkA6 < 0) {
        obj->unkA6 = 0;
    }
    if (b->unkA6 < 0) {
        b->unkA6 = 0;
    }
    switch (sub->unk48) {
    case 0:
    case 5:
    case 10:
        if (obj->unkA6 != 0 || b->unkA6 != 0) {
            sub->unk46 += obj->unkA6;
            sub->unk46 += b->unkA6;
            if (sub->unk46 >= 7) {
                sub->unk44 = 2;
                sub->unk48++;
            }
        }
        obj->unkA6 = 0;
        b->unkA6 = 0;
        func_80042538((Obj *)&obj->unk7C);
        func_80042538((Obj *)&b->unk7C);
        break;
    case 1:
    case 6:
    case 11:
        if (sub->unk44 != 0) {
            sub->unk44--;
        } else {
            sub->unk48++;
        }
        func_80042538((Obj *)&obj->unk7C);
        func_80042538((Obj *)&b->unk7C);
        break;
    case 2:
    case 7:
    case 12:
        (s16)func_8001E9DC(0x40);
        func_8004ACD4((SVECTOR *)obj);
        params[0] = (s16)func_8001E9DC(3) + 16;
        params[1] = func_80050974((SVECTOR *)obj, 0x3FFF);
        if (params[1] < 0x2800) {
            params[1] = 0x2800;
        }
        params[2] = func_800508F0((SVECTOR *)obj) * 4;
        params[3] = 0x400 - (s16)func_8001E9DC(0x180);
        params[4] = 0;
        params[5] = 0;
        func_8004FB78(params);
        params[0] = 0x15;
        params[1] = func_80050974((SVECTOR *)obj, 0x3FFF);
        if (params[1] < 0x2800) {
            params[1] = 0x2800;
        }
        params[2] = func_800508F0((SVECTOR *)obj) * 4;
        params[3] = 0x200;
        params[4] = 0;
        params[5] = 0;
        func_8004FB78(params);
        (s16)func_8001E9DC(0x40);
        sub->unk44 = 4;
        D_800A2A1A += 10;
        func_8003768C((SVECTOR *)obj, 0);
        func_80056ADC((SVECTOR *)obj, 0x1200);
        if (sub->unk48 == 2) {
            if ((s16)func_8001E9DC(20) < 16) {
                func_8004F364((Unk8002A35C *)obj, (s32)obj);
            } else {
                func_8004FA1C((SVECTOR *)obj);
            }
            obj->unk20 = D_801D70F0[tb.v[sub->unk4A]];
            func_8004DA48(obj, &obj->unk8, ta.v[sub->unk4A], 0, 0x40, 0, 0x1000, 0x20, 0);
            pos = (SVECTOR *)&obj->unk8;
            func_8004DA48(obj, pos, ta.v[sub->unk4A], 0, 0x80, 0, 0x1000, 0x18, 0);
            func_8004DA48(obj, pos, ta.v[sub->unk4A], 0, 0xC0, 0, 0x1000, 0x20, 0x200);
        } else if (sub->unk48 == 7) {
            obj->unk20 = D_801D723C[0];
            func_8004DA48(obj, &obj->unk8, tb.v[sub->unk4A], 0, 0x40, 0, 0x1000, 0x20, 0);
            func_8004DA48(obj, &obj->unk8, tb.v[sub->unk4A], 0, 0x80, 0, 0x1000, 0x18, 0);
            func_8004DA48(obj, &obj->unk8, tb.v[sub->unk4A], 0, 0xC0, 0, 0x1000, 0x20, 0x200);
        } else {
            func_8004DE24((Unk80032344 *)obj, 100);
            obj->unk2A = 0;
        }
        sub->unk48++;
        return;
    case 3:
    case 8:
    case 13:
        if (sub->unk44 == 0) {
            sub->unk44 = 20;
            sub->unk48++;
        } else {
            sub->unk44--;
        }
        return;
    case 4:
    case 9:
    case 14:
        obj->unkA6 = 0;
        b->unkA6 = 0;
        func_80042538((Obj *)&obj->unk7C);
        func_80042538((Obj *)&b->unk7C);
        if (sub->unk44 != 0) {
            sub->unk44--;
        } else {
            sub->unk46 = 0;
            sub->unk48++;
        }
        return;
    case 15:
        func_80042538((Obj *)&obj->unk7C);
        func_80042538((Obj *)&b->unk7C);
        break;
    }
}

INCLUDE_SDATA("asm/dh1/nonmatchings/draw", D_800A2A90);

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 pad6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 padE;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 pad1C;
    s32 unk20;
    u8 pad24[8];
    s16 unk2C;
    s16 pad2E;
    s16 unk30;
    u8 pad32[0xC];
    s16 unk3E;
    s16 unk40;
    s16 pad42;
    s16 unk44;
    s16 pad46;
    s16 unk48;
    s16 unk4A;
    s16 unk4C;
    u8 pad4E[0x24];
    s16 unk72;
    s16 unk74;
    u8 pad76[6];
    s16 unk7C;
    s16 unk7E;
    s16 unk80;
    s16 pad82;
    s16 unk84;
    s16 unk86;
    s16 unk88;
    u8 pad8A[0xA];
    s32 unk94;
    s32 unk98;
    s32 unk9C;
    u8 padA0[6];
    s16 unkA6;
    s16 unkA8;
} Unk800360C8;

extern struct {
    s32 unk0;
} D_801D7130;

void func_800360C8(Unk800360C8 *obj, s32 unused, s32 angle) {
    obj->unk2 = 0x480;
    obj->unk8 = 0;
    obj->unkA = angle << 9;
    obj->unkC = 0;
    obj->unk10 = 0x3000;
    obj->unk14 = 0x3000;
    obj->unk18 = 0x3000;
    obj->unk84 = 0;
    obj->unk86 = angle << 9;
    obj->unk88 = 0;
    obj->unkA6 = 0;
    obj->unkA8 = 0;
    obj->unk94 = 0x200;
    obj->unk98 = 0x400;
    obj->unk9C = 0x480;
    obj->unk7C = obj->unk0;
    obj->unk7E = obj->unk2;
    obj->unk80 = obj->unk4;
    obj->unk20 = D_801D7130.unk0;
    obj->unk74 = 0;
    obj->unk72 = 0;
}

extern s32 D_801D7238;
extern s32 D_801D71D8;

typedef struct {
    u8 pad0[0x44];
    s16 timer;
    s16 count;
    s16 state;
} Unk8003614C_State;

void func_8003614C(void *arg0, void *arg1, Unk800584A4 *self) {
    Unk800584A4 *obj = &D_800A3564[self->unkA];
    Unk8003614C_State *st = (Unk8003614C_State *)&obj->unk2C;
    s32 params[6];

    if (obj->unk2A == 0) {
        return;
    }
    func_80032344((Unk80032344 *)obj, 1);
    if (obj->unkA6 < 0) {
        obj->unkA6 = 0;
    }
    switch (st->state) {
    case 0:
    case 5:
    case 10:
        if (obj->unkA6 != 0) {
            st->count += obj->unkA6;
            if (st->count >= 7) {
                st->timer = 2;
                st->state++;
            }
        }
        obj->unkA6 = 0;
        func_80042538((Obj *)&obj->unk7C);
        break;
    case 1:
    case 6:
    case 11:
        if (st->timer != 0) {
            st->timer--;
        } else {
            st->state++;
        }
        func_80042538((Obj *)&obj->unk7C);
        break;
    case 2:
    case 7:
    case 12:
        func_8001E9DC(0x40);
        func_8004ACD4((SVECTOR *)obj);
        params[0] = (s16)func_8001E9DC(3) + 16;
        params[1] = func_80050974((SVECTOR *)obj, 0x3FFF);
        if (params[1] < 0x2800) {
            params[1] = 0x2800;
        }
        params[2] = func_800508F0((SVECTOR *)obj) * 4;
        params[3] = 0x400 - (s16)func_8001E9DC(0x180);
        params[4] = 0;
        params[5] = 0;
        func_8004FB78(params);
        params[0] = 0x15;
        params[1] = func_80050974((SVECTOR *)obj, 0x3FFF);
        if (params[1] < 0x2800) {
            params[1] = 0x2800;
        }
        params[2] = func_800508F0((SVECTOR *)obj) * 4;
        params[3] = 0x200;
        params[4] = 0;
        params[5] = 0;
        func_8004FB78(params);
        func_8001E9DC(0x40);
        st->timer = 4;
        D_800A2A1A += 10;
        func_8003768C((SVECTOR *)obj, 0);
        func_80056ADC((SVECTOR *)obj, 0x1200);
        if (st->state == 2) {
            if ((s16)func_8001E9DC(20) < 16) {
                func_8004F364((Unk8002A35C *)obj, (s32)obj);
            } else {
                func_8004FA1C((SVECTOR *)obj);
            }
            obj->unk20 = D_801D7238;
            func_8004DA48(obj, &obj->unk8, 0x10, 0, 0x40, 0, 0x2000, 0x20, 0);
            func_8004DA48(obj, &obj->unk8, 0x10, 0, 0x80, 0, 0x2000, 0x18, 0);
            func_8004DA48(obj, &obj->unk8, 0x10, 0, 0xC0, 0, 0x2000, 0x20, 0x200);
        } else if (st->state == 7) {
            obj->unk20 = D_801D71D8;
            func_8004DA48(obj, &obj->unk8, 0x52, 0, 0x40, 0, 0x2000, 0x20, 0);
            func_8004DA48(obj, &obj->unk8, 0x52, 0, 0x80, 0, 0x2000, 0x18, 0);
            func_8004DA48(obj, &obj->unk8, 0x52, 0, 0xC0, 0, 0x2000, 0x20, 0x200);
        } else {
            func_8004DE24((Unk80032344 *)obj, 100);
            obj->unk2A = 0;
        }
        st->state++;
        return;
    case 3:
    case 8:
    case 13:
        if (st->timer == 0) {
            st->timer = 20;
            st->state++;
        } else {
            st->timer--;
        }
        return;
    case 4:
    case 9:
    case 14:
        obj->unkA6 = 0;
        func_80042538((Obj *)&obj->unk7C);
        if (st->timer != 0) {
            st->timer--;
        } else {
            st->count = 0;
            st->state++;
        }
        return;
    case 15:
        func_80042538((Obj *)&obj->unk7C);
        break;
    }
}

INCLUDE_RODATA("asm/dh1/nonmatchings/draw", D_8007A974);

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 pad6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 padE;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 pad1C;
    s32 unk20;
} Unk80036918;

extern s32 D_801D70F0[];

void func_800365C0(Unk80036918 *p, s16 type) {
    s16 idx;

    p->unk2 = 0x400;
    p->unk8 = 0;
    p->unkA = 0;
    p->unkC = 0;
    p->unk10 = 0x1000;
    p->unk14 = 0x1000;
    p->unk18 = 0x1000;
    idx = type - 7;
    p->unk0 = (p->unk0 & ~0x1FF) + 0x100;
    p->unk4 = (p->unk4 & ~0x1FF) + 0x100;
    if (idx < 92 || idx > 102) {
        idx = 0;
    }
    p->unk20 = D_801D70F0[idx];
}

void func_80036644(void *arg0, void *arg1, Unk800584A4 *self) {
    func_80032344((Unk80032344 *)&D_800A3564[self->unkA], 1);
}

// NON_MATCHING: registers and scheduling in both loops; the original reads the row width through a pointer, about 115 lines
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/draw", func_80036688);
#else
extern u16 *D_800A2F5C;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u8 pad6[0x1E];
    u16 col;
    u16 row;
} Unk80036688;

extern u16 D_800A79FE;

void func_80036688(Unk80036688 *obj) {
    u16 *cell;
    s16 col, row, h, i;

    obj->x &= ~0x1FF;
    obj->z &= ~0x1FF;
    D_800A79F0.cells[D_800A79F0.w * obj->row + obj->col].unk4 = NULL;
    col = (obj->x >> 8) + D_800A79F0.x * 2;
    row = (obj->z >> 8) + D_800A79F0.z * 2;
    h = 0xE80;
    for (i = 0; i < 6; i++) {
        cell = D_800A2F5C + (col + D_800A79FE * (row - 1)) * 5;
        cell[3] = h;
        cell[0] = h;
        cell[2] = h + 0x100;
        cell[1] = h + 0x100;
        cell = D_800A2F5C + (col + D_800A79FE * row) * 5;
        cell[3] = h;
        cell[0] = h;
        cell[2] = h + 0x100;
        cell[1] = h + 0x100;
        cell = D_800A2F5C + (col + D_800A79FE * (row + 1)) * 5;
        cell[3] = h;
        cell[0] = h;
        cell[2] = h + 0x100;
        cell[1] = h + 0x100;
        col++;
        h += 0x100;
    }
    for (i = 0; i < 2; i++) {
        cell = D_800A2F5C + (col + D_800A79FE * (row - 1)) * 5;
        cell[2] = cell[1] = cell[3] = cell[0] = h;
        cell = D_800A2F5C + (col + D_800A79FE * row) * 5;
        cell[2] = cell[1] = cell[3] = cell[0] = h;
        cell = D_800A2F5C + (col + D_800A79FE * (row + 1)) * 5;
        cell[2] = cell[1] = cell[3] = cell[0] = h;
        col++;
    }
}
#endif

void func_80036918(Unk80036918 *p, s16 type, s16 flag) {
    s16 idx;

    p->unk8 = 0;
    p->unkA = 0;
    p->unkC = 0;
    p->unk10 = 0x1000;
    p->unk14 = 0x1000;
    p->unk18 = 0x1000;
    idx = type - 19;
    p->unk0 = (p->unk0 & ~0x1FF) + 0x100;
    p->unk4 = (p->unk4 & ~0x1FF) + 0x100;
    if (idx < 92 || idx > 102) {
        idx = 0;
    }
    p->unk20 = D_801D70F0[idx];
    if (flag) {
        p->unk0 += 0x100;
    }
}

void func_800369B8(void *arg0, void *arg1, Unk800584A4 *self) {
    func_80032344((Unk80032344 *)&D_800A3564[self->unkA], 1);
}

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    char pad6[2];
    s16 unk8;
    s16 unkA;
    s16 unkC;
    char padE[2];
    s16 unk10;
    s16 state;
    s16 unk14;
    s16 id;
    s16 unk18;
    s16 unk1A;
} Unk800A7A20;

extern Unk800A7A20 D_800A7A20[50];
extern s16 D_800A30D4;
extern s16 D_800A3244;
extern SVECTOR D_800A30AC;

typedef struct {
    Unk8002A35C pos;
    u8 pad6[0xA];
    s16 unk10;
    s16 unk12;
    s16 unk14;
    u8 pad16[0x4C];
    s16 unk62;
} Unk800369FC;

void func_800369FC(Unk800369FC *obj, s16 arg1, s16 spread, s16 flag, s16 arg4) {
    SVECTOR v;
    SVECTOR r;
    VECTOR out;
    MATRIX m;
    s16 i;

    if (D_800A30D4 >= 50) {
        return;
    }
    if (flag != 0) {
        D_800A3244++;
    }
    if (spread == 0) {
        spread = 16;
    }
    for (i = 0; i < 50; i++) {
        if (D_800A7A20[i].state == -1) {
            continue;
        }
        D_800A7A20[i].x = obj->pos.x;
        D_800A7A20[i].y = obj->pos.y + 0x276;
        D_800A7A20[i].z = obj->pos.z;
        D_800A7A20[i].id = obj->unk62;
        D_800A7A20[i].unk14 = obj->unk12;
        v.vx = -0x6E;
        v.vy = 0;
        v.vz = 0x258;
        r.vx = 0;
        r.vy = obj->unk12;
        r.vz = 0;
        func_80023C7C(&D_800A30AC, &D_801FB868);
        ApplyMatrix(&D_801FB868, (SVECTOR *)D_800A351C + 7, &out);
        D_800A7A20[i].x = obj->pos.x + out.vx;
        D_800A7A20[i].y = obj->pos.y + out.vy;
        D_800A7A20[i].z = obj->pos.z + out.vz;
        v.vx = 0;
        v.vy = 0;
        v.vz = func_8001E9DC(0x40) + 0x1A4;
        r.vx = obj->unk10 + (func_8001E9DC(spread * 2) - spread);
        r.vx = arg4 + (func_8001E9DC(spread * 2) - spread);
        r.vy = obj->unk12 + (func_8001E9DC(spread * 2) - spread);
        r.vz = obj->unk14;
        func_80023660(&r, &D_801FB868);
        ApplyMatrix(&D_801FB868, &v, &out);
        D_800A7A20[i].unk8 = out.vx;
        D_800A7A20[i].unkA = out.vy;
        D_800A7A20[i].unkC = out.vz;
        if (flag != 0) {
            D_800A7A20[i].unk18 = 2;
        } else {
            D_800A7A20[i].unk18 = 0;
        }
        D_800A7A20[i].unk10 = 20;
        D_800A7A20[i].state = -1;
        D_800A7A20[i].unk1A = arg1;
        D_800A7A20[i].x -= D_800A7A20[i].unk8 >> 1;
        D_800A7A20[i].y -= D_800A7A20[i].unkA >> 1;
        D_800A7A20[i].z -= D_800A7A20[i].unkC >> 1;
        D_800A30D4++;
        return;
    }
}

extern s16 D_800A336C;

s16 func_80036DE8(Unk8002A35C *pos, s16 type, s16 arg2, s16 arg3) {
    s16 i;

    if (D_800A30D4 >= 50) {
        return 0xFF;
    }
    for (i = 0; i < 50; i++) {
        if (D_800A7A20[i].state != -1) {
            D_800A7A20[i].x = pos->x;
            D_800A7A20[i].y = pos->y;
            D_800A7A20[i].z = pos->z;
            D_800A30D4++;
            D_800A7A20[i].unk8 = type;
            D_800A7A20[i].unkA = 0;
            D_800A7A20[i].unkC = arg2;
            D_800A7A20[i].unk18 = 1;
            D_800A7A20[i].unk10 = 2;
            D_800A7A20[i].state = -1;
            D_800A7A20[i].unk1A = arg3;
            D_800A7A20[i].id = D_800A336C;
            return i;
        }
    }
    return 0xFF;
}

extern void *D_801F7D34;
extern void func_80037D64();

void func_80036F28(void) {
    s16 i;

    D_800A3244 = 0;
    D_801F7D34 = func_80021264(func_80037D64, 1, 6);
    for (i = 0; i < 50; i++) {
        D_800A7A20[i].state = 0;
    }
    D_800A30D4 = 0;
}

typedef struct {
    u8 unk0;
    u8 unk1;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    u8 pad10[0x12];
    s16 unk22;
    u8 pad24[0x1A];
    s16 unk3E;
    u8 pad40[2];
    s16 unk42;
} Unk8005B554_114;

typedef struct {
    s16 pad0;
    s16 unk2;
    s16 unk4;
    u8 pad6[0xA];
    s16 unk10;
    u16 unk12;
    s16 unk14;
    u8 pad16[0x16];
    s16 unk2C;
    s16 unk2E;
    s16 unk30;
    s16 unk32;
    u16 unk34;
    u8 pad36[0x16];
    s16 unk4C;
    s16 unk4E;
    s16 unk50;
    u8 pad52[0x10];
    s16 unk62;
    u8 unk64[2];
    u16 unk66;
    u8 pad68[2];
    s16 unk6A;
    s32 unk6C;
    u32 unk70;
    u8 pad74[4];
    u16 unk78;
    u8 pad7A[0x1A];
    u8 unk94[0x1C];
    s32 unkB0;
    u8 padB4[0xA];
    s16 unkBE;
    u8 padC0[6];
    s16 unkC6;
    u8 padC8[6];
    s16 unkCE;
    u8 padD0[0x20];
    s16 unkF0;
    s16 unkF2;
    s16 unkF4;
    s16 unkF6;
    s16 unkF8[3];
    s16 unkFE;
    s16 unk100;
    u8 pad102[0x12];
    Unk8005B554_114 unk114;
} Unk8005B554;

typedef struct {
    SVECTOR pos;
    SVECTOR rot;
    SVECTOR vel;
    VECTOR scale;
    u8 *model;
    s16 vy;
    s16 unk2E;
    s16 timer;
    s16 kind;
    s16 bounces;
} Unk800371CC;

extern void func_800371CC();
extern MATRIX *func_80023C7C(SVECTOR *r, MATRIX *m);

void func_80036FAC(Unk8005B554 *obj, s16 i) {
    Unk800436E4_Probe probe;
    SVECTOR ofs;
    VECTOR v;
    s16 models[3] = {30, 25, 26};
    Unk8003BA6C_Task *t;
    Unk800371CC *d;

    t = func_80021264(func_800371CC, 1, 0x38);
    if (t == NULL) {
        return;
    }
    d = (Unk800371CC *)t->data;
    d->pos.vx = obj->pad0;
    d->pos.vy = obj->unk2 + 0x100;
    d->pos.vz = obj->unk4;
    d->rot.vx = obj->unk10;
    d->rot.vy = obj->unk12;
    d->rot.vz = obj->unk14;
    ofs.vx = -0x100;
    ofs.vy = 0;
    ofs.vz = 0x10E;
    func_80023C7C(&d->rot, &D_801FB868);
    ApplyMatrix(&D_801FB868, &ofs, &v);
    d->pos.vx += v.vx;
    d->pos.vy += v.vy;
    d->pos.vz += v.vz;
    d->vel.vx = 0;
    d->vel.vy = 0;
    d->vel.vz = 0x40;
    d->scale.vx = 0x800;
    d->scale.vy = 0x800;
    d->scale.vz = 0x800;
    d->vy = 100;
    d->unk2E = 0;
    d->timer = 0x30;
    d->model = (u8 *)D_801D70F0[models[i]];
    d->kind = i;
    d->bounces = 2;
    probe.x = d->pos.vx;
    probe.y = d->pos.vy;
    probe.z = d->pos.vz;
    probe.unk8 = 0;
    probe.unkA = 0;
    probe.unkC = 0;
    probe.unk10 = 0;
    probe.unk12 = 0;
    probe.unk14 = 0;
    probe.unk18 = 0x40;
    probe.unk1C = 0x80;
    probe.unk20 = 0x40;
    probe.hit = 0;
    probe.unk28 = 1;
    probe.unk34 = 0;
    probe.floor = -1;
    func_80041C48(&probe);
    func_80042570(&probe);
    if (probe.hit != 0) {
        d->vel.vz = 0;
    }
}

extern void func_8003768C(SVECTOR *pos, s16 arg1);
extern void func_8004ACD4(SVECTOR *pos);
extern void func_8004B3C8(SVECTOR *pos);
extern void func_8004BBF8(SVECTOR *pos);
extern void func_80056ADC(SVECTOR *v, s16 arg1);
extern MATRIX *func_80023C7C(SVECTOR *r, MATRIX *m);

void func_800371CC(void) {
    Unk800371CC *obj = (Unk800371CC *)D_800A317C->vals;
    Unk80032344_Face *f;
    VECTOR v;
    SVECTOR rot;
    s16 floor[2];
    Unk800436E4_Probe probe;
    s32 params[6];

    PushMatrix();
    LoadAverageShort12(&obj->pos, &D_800A3194, 0x1000, -0x1000, &D_800A349C);
    ApplyMatrix(&D_801C0B64, &D_800A349C, &D_801C1EC4);
    RotMatrix(&obj->rot, &D_801FB868);
    ScaleMatrix(&D_801FB868, &obj->scale);
    MulMatrix2(&D_801C0B64, &D_801FB868);
    SetRotMatrix(&D_801FB868);
    func_80070C9C(&D_801FB868, &D_801C1EC4);
    SetTransMatrix(&D_801FB868);
    f = (Unk80032344_Face *)(obj->model + 8);
    do {
        D_8007FF9C[f->flags & 0x1F](f);
    } while (!(f++->flags & 0x80));
    rot.vx = 0;
    rot.vy = obj->rot.vy;
    rot.vz = 0;
    func_80023C7C(&rot, &D_801FB868);
    ApplyMatrix(&D_801FB868, &obj->vel, &v);
    PopMatrix();
    obj->vy -= 8;
    obj->pos.vx += v.vx;
    obj->pos.vy += obj->vy;
    obj->pos.vz += v.vz;
    obj->rot.vx += 0x80;
    obj->rot.vz += 0x20;
    probe.x = obj->pos.vx;
    probe.y = obj->pos.vy;
    probe.z = obj->pos.vz;
    probe.unk8 = 0;
    probe.unkA = 0;
    probe.unkC = 0;
    probe.unk10 = 0;
    probe.unk12 = 0;
    probe.unk14 = 0;
    probe.unk18 = 0x40;
    probe.unk1C = 0x80;
    probe.unk20 = 0x40;
    probe.hit = 0;
    probe.unk28 = 1;
    probe.unk34 = 0;
    probe.floor = -1;
    func_80041C48(&probe);
    func_80042570(&probe);
    if (probe.hit != 0) {
        obj->vel.vz >>= 1;
        obj->pos.vx += probe.unk10;
        obj->pos.vz += probe.unk14;
    }
    floor[0] = probe.floor;
    floor[1] = func_80023E80(obj, (s32 *)&floor[1], (s32 *)&floor[1]);
    if (floor[0] == -1) {
        floor[0] = floor[1];
    }
    if (floor[0] >= obj->pos.vy) {
        obj->pos.vy = floor[0];
        obj->vy = -(obj->vy / 2);
        if (obj->bounces != 0) {
            params[0] = 0x27;
            params[1] = func_80050974(&obj->pos, obj->bounces << 12);
            params[2] = func_800508F0(&obj->pos) * 4;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            func_8004FB78(params);
            obj->bounces--;
        }
    }
    if (--obj->timer <= 0) {
        func_80056ADC(&obj->pos, 0xE00);
        switch (obj->kind) {
        case 0:
            params[0] = 0x11;
            params[1] = func_80050974(&obj->pos, 0x3FFF);
            if (params[1] < 0x2000) {
                params[1] = 0x2000;
            }
            params[2] = func_800508F0(&obj->pos) * 4;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            func_8004FB78(params);
            func_8004ACD4(&obj->pos);
            func_8003768C(&obj->pos, obj->kind);
            break;
        case 1:
            params[0] = 0x13;
            params[1] = func_80050974(&obj->pos, 0x3FFF);
            params[2] = func_800508F0(&obj->pos) * 4;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            func_8004FB78(params);
            func_8004B3C8(&obj->pos);
            func_8003768C(&obj->pos, obj->kind);
            break;
        case 2:
            func_8004BBF8(&obj->pos);
            break;
        }
        obj->timer = 0x1E;
        obj->vy = 0x400;
        obj->rot.vx = 0;
        obj->rot.vz = 0;
        D_800A2A1A += 10;
        func_80021554();
    }
}

typedef struct {
    Unk8002A35C pos;
    u8 pad6[2];
    u8 unk8[64];
    u8 unk48[64];
    s16 unk88;
    s16 unk8A;
    s16 unk8C;
    s16 unk8E;
    s16 unk90;
    s16 unk92;
    s16 unk94;
    s16 unk96;
    s16 unk98;
} Unk8003768C;

extern void func_80037790();

void func_8003768C(SVECTOR *pos, s16 arg1) {
    Unk8003BA6C_Task *task;
    Unk8003768C *d;
    s16 i;

    task = func_80021264(func_80037790, 1, 0x9A);
    if (task == NULL) {
        return;
    }
    d = (Unk8003768C *)task->data;
    for (i = 0; i < 64; i++) {
        d->unk8[i] = 0;
        d->unk48[i] = 0;
    }
    d->pos.x = pos->vx;
    d->pos.y = pos->vy;
    d->pos.z = pos->vz;
    d->unk88 = (pos->vx >> 8) + D_800A79F0.x * 2;
    d->unk8A = (pos->vz >> 8) + D_800A79F0.z * 2;
    d->unk8C = 2;
    d->unk8E = 2;
    d->unk90 = 3;
    d->unk94 = 7;
    d->unk92 = pos->vy + 0x200;
    d->unk96 = 20;
    d->unk98 = arg1;
}

// NON_MATCHING: register allocation and scheduling
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/draw", func_80037790);
#else
typedef struct {
    s16 x, y, z;
    u8 pad6[2];
    u8 grid[2][0x40];
    u8 pad88[4];
    s16 x0;
    s16 z0;
    s16 len;
    u8 pad92[2];
    s16 count;
    s16 unk96;
    s16 unk98;
} Unk80037790;

typedef struct {
    s16 d[4][2];
} Unk80037790_Dirs;

extern Unk80037790_Dirs D_8007A974;
extern u8 D_8007C450[];
extern s16 D_801C1EDC;

void func_80037790(void) {
    Unk80037790 *d = (Unk80037790 *)D_800A317C->vals;
    Unk80037790_Dirs dirs = D_8007A974;
    Unk800436E4_Probe probe;
    u8 *grid;
    s32 px;
    s32 pz;
    s16 x;
    s16 z;
    s16 len;
    SVECTOR sv;
    s16 type;
    s16 yoff;
    s16 dir;
    s16 dx;
    s16 dz;
    s16 k;
    s16 i;

    x = d->x0;
    z = d->z0;
    len = d->len;
    if (d->unk98 != 0) {
        type = -0x400;
    } else {
        type = d->unk96;
    }
    probe.unk18 = 0xFA;
    probe.unk1C = 0x200;
    probe.unk20 = 0xFA;
    probe.unkA = 0;
    probe.unk28 = 0;
    probe.unk34 = type;
    if (d->count == 7) {
        probe.x = d->x;
        probe.y = d->y - 300;
        probe.unk10 = 0;
        probe.unk12 = 0;
        probe.unk14 = 0;
        probe.unk1C = 0x72C;
        probe.hit = 0;
        probe.z = d->z;
        func_80041C48(&probe);
        probe.x = d->x;
        probe.y = d->y - 300;
        probe.z = d->z;
        probe.unk36 = func_80036DE8((Unk8002A35C *)&probe, x - 3, z - 3, type);
        if (probe.unk36 != 0xFF) {
            func_80042570(&probe);
            if (D_801C1EDC != 0 && probe.hit == 0) {
                func_800430AC((Obj *)&probe, 0);
            }
        }
        if (probe.hit != 0) {
            d->x += probe.unk10;
            d->z += probe.unk14;
            if (probe.unk10 > 0) {
                i = 0;
                do {
                    d->grid[0][i * 7 + 2] = 1;
                    d->grid[1][i * 7 + 2] = 1;
                    i++;
                } while (i < 7);
            } else if (probe.unk10 < 0) {
                i = 0;
                do {
                    d->grid[0][i * 7 + 4] = 1;
                    d->grid[1][i * 7 + 4] = 1;
                    i++;
                } while (i < 7);
            }
            i = 0;
            if (probe.unk14 > 0) {
                do {
                    d->grid[0][14 + i] = 1;
                    d->grid[1][14 + i] = 1;
                    i++;
                } while (i < 7);
            } else if (probe.unk14 < 0) {
                do {
                    d->grid[0][28 + i] = 1;
                    d->grid[1][28 + i] = 1;
                    i++;
                } while (i < 7);
            }
        }
        d->count--;
        return;
    }
    if (!(d->count & 1)) {
        yoff = 0;
        grid = d->grid[0];
    } else {
        yoff = 0x300;
        grid = d->grid[1];
    }
    dir = 0;
    do {
        dx = dirs.d[dir][0];
        dz = dirs.d[dir][1];
        for (i = 1; i < len; i++) {
            k = x + z * 7;
            if (grid[D_8007C450[k]] != 0) {
                grid[k] = 3;
            } else {
                probe.y = yoff + d->y;
                px = (x - 3) << 9;
                probe.x = d->x + px;
                pz = (z - 3) << 9;
                probe.hit = 0;
                probe.z = d->z + pz;
                func_80041C48(&probe);
                if (probe.hit != 0) {
                    grid[k] = 4;
                }
                probe.y = yoff + d->y;
                probe.x = d->x + px;
                probe.z = d->z + pz;
                probe.unk36 = func_80036DE8((Unk8002A35C *)&probe, x - 3, z - 3, type);
                if (probe.unk36 != 0xFF) {
                    func_80042570(&probe);
                    if (probe.hit != 0) {
                        grid[k] = 1;
                    } else if (D_801C1EDC != 0) {
                        func_800430AC((Obj *)&probe, 3);
                    }
                }
            }
            x += dx;
            z += dz;
        }
        dir++;
    } while (dir < 4);
    if (d->count & 1) {
        d->x0--;
        d->z0--;
        d->unk96--;
        d->len += 2;
    }
    if (--d->count == 0) {
        func_80021554();
    }
}
#endif

int abs(int);

// NON_MATCHING: the deactivation blocks share one copy at the loop end in the original, registers (155 lines)
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/draw", func_80037D64);
#else
typedef struct {
    Unk80041178 o;
    SVECTOR pos;
} Unk80037D64_Probe;

extern Grid D_800A79F0;
extern s16 D_800A30D4;
extern s32 func_80043930();
extern void func_8005A42C(SVECTOR *pos, s32 arg1, s16 arg2);
extern void func_8004D1D8(SVECTOR *pos, SVECTOR *dir, s16 arg2);
extern s32 func_800385F4(SVECTOR *pos, SVECTOR *d);
extern s32 func_80038B00(SVECTOR *pos, SVECTOR *d, s16 kind, s16 damage);

void func_80037D64(void) {
    Unk80041178List *list = D_801F7D28->list;
    Unk80037D64_Probe probe;
    VECTOR unused;
    SVECTOR unused2;
    Unk80041178 *o;
    s16 wx;
    s16 wz;
    s32 dx;
    s32 dz;
    s32 ox;
    s32 oz;
    s16 i;
    s16 j;
    s16 k;

    if (D_800A30D4 == 0) {
        return;
    }
    wz = (D_800A79F0.unkC >> 1) + 0x100;
    wx = (D_800A79F0.unkA >> 1) + 0x100;
    SetRotMatrix(&D_801C0B64);
    SetTransMatrix(&D_801C0B64);
    for (i = 0; i < 50; i++) {
        if (D_800A7A20[i].state == 0) {
            continue;
        }
        if (D_800A7A20[i].unk18 == 1) {
            if (--D_800A7A20[i].unk10 == 0) {
                D_800A7A20[i].state = 0;
                D_800A30D4--;
                continue;
            }
            for (j = 0; j < list->count; j++) {
                o = list->entries[j].obj;
                if (D_800A7A20[i].y + 0x200 < o->y) {
                    continue;
                }
                dx = D_800A7A20[i].x - o->x;
                dz = D_800A7A20[i].z - o->z;
                ox = o->unk18 - (abs(dx) - 0x78);
                oz = o->unk20 - (abs(dz) - 0x78);
                if (ox > 0 && oz > 0 && D_800A7A20[i].y < o->y + o->unk1C) {
                    o->unk2C++;
                    o->unk36 = i;
                    o->unk2A += D_800A7A20[i].unk1A;
                    if (D_800A7A20[i].unk1A > 0) {
                        func_8005A42C((SVECTOR *)o, 600, 0x1000);
                    }
                }
            }
            continue;
        }
        probe.o.unk18 = 0x10;
        probe.o.unk1C = 0x20;
        probe.o.unk20 = 0xFA;
        probe.o.unk10 = 0;
        probe.o.unk12 = 0;
        probe.o.unk14 = 0;
        probe.o.unkA = -D_800A7A20[i].unk14;
        probe.o.unk36 = i;
        probe.o.unk2C = 0;
        probe.o.unk28 = 0;
        probe.o.unk34 = D_800A7A20[i].unk1A;
        probe.pos.vx = D_800A7A20[i].x;
        probe.pos.vy = D_800A7A20[i].y;
        probe.pos.vz = D_800A7A20[i].z;
        probe.o.x = D_800A7A20[i].x + (D_800A7A20[i].unk8 >> 1);
        probe.o.y = D_800A7A20[i].y - 0x10;
        probe.o.z = D_800A7A20[i].z + (D_800A7A20[i].unkC >> 1);
        D_800A7A20[i].x += D_800A7A20[i].unk8;
        D_800A7A20[i].y += D_800A7A20[i].unkA;
        D_800A7A20[i].z += D_800A7A20[i].unkC;
        if (D_800A7A20[i].x < -wx || D_800A7A20[i].z < -wz || D_800A7A20[i].x > wx || D_800A7A20[i].z > wz) {
            D_800A7A20[i].state = 0;
            D_800A30D4--;
            continue;
        }
        for (j = 0; j < list->count; j++) {
            o = list->entries[j].obj;
            if (D_800A7A20[i].id == o->unk37) {
                continue;
            }
            if ((s16)(probe.o.y + probe.o.unk1C) < o->y) {
                continue;
            }
            dx = probe.o.x - o->x;
            dz = probe.o.z - o->z;
            if (probe.o.unk18 + o->unk18 - abs(dx) > 0 && probe.o.unk20 + o->unk20 - abs(dz) > 0 &&
                probe.o.y < o->y + o->unk1C && func_80043930(&probe, &D_800A7A20[i], o) <= 0xFA) {
                o->unk2C++;
                o->unk36 = i;
                o->unk2A += D_800A7A20[i].unk1A;
                D_800A7A20[i].state = 0;
                D_800A30D4--;
                if (D_800A7A20[i].unk18 != 2) {
                    func_8005A42C((SVECTOR *)o, D_800A7A20[i].y - o->y, 0x200);
                } else {
                    func_80038554((SVECTOR *)&D_800A7A20[i]);
                }
                break;
            }
        }
        if (D_800A7A20[i].state == 0) {
            continue;
        }
        for (k = 0; k < 2; k++) {
            if (k == 0) {
                probe.o.unk2C = func_80038B00(&probe.pos, (SVECTOR *)&D_800A7A28[i], i, D_800A7A20[i].unk1A);
            } else if (D_800A7A20[i].unk10 != 0x14) {
                probe.o.unk2C = func_800385F4(&probe.pos, (SVECTOR *)&D_800A7A28[i]);
            }
            if (probe.o.unk2C != 0) {
                D_800A7A20[i].unk10 = 0;
                if (D_800A7A20[i].unk18 != 0) {
                    func_80038554((SVECTOR *)&D_800A7A20[i]);
                } else {
                    func_8004D1D8((SVECTOR *)&D_800A7A20[i], (SVECTOR *)&D_800A7A28[i], 0);
                }
                break;
            }
        }
        if (--D_800A7A20[i].unk10 < 0) {
            D_800A7A20[i].state = 0;
            D_800A30D4--;
        }
    }
}
#endif

extern void func_8004ACD4(SVECTOR *pos);
extern void func_80056ADC(SVECTOR *v, s16 arg1);

void func_80038554(SVECTOR *pos) {
    s32 params[6];

    D_800A3244--;
    func_8003768C(pos, 0);
    func_8004ACD4(pos);
    func_80056ADC(pos, 0xE00);
    params[0] = 0x10;
    params[1] = func_80050974(pos, 0x3FFF);
    params[2] = func_800508F0(pos) * 4;
    params[3] = 0x400;
    params[4] = 0;
    params[5] = 0;
    func_8004FB78(params);
}

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u8 pad6[4];
    s16 angle;
    u8 padC[4];
    s16 unk10;
    u8 pad12[2];
    s16 unk14;
    u8 pad16[2];
    s32 w;
    s32 h;
    s32 d;
    u8 pad24[6];
    s16 unk2A;
    s16 unk2C;
    u8 pad2E[8];
    s8 unk36;
    u8 pad37;
} Unk800418DC;

// NON_MATCHING: registers; the original hoists y + 10 and the segment ends out of the box loop
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/draw", func_800385F4);
#else
typedef struct {
    s32 x;
    s32 z;
} Unk800385F4_Pt;

extern u16 D_800A79F2;
extern u16 D_800A79F4;
extern s32 *D_800A32B4;
extern Unk800418DC *D_800A300C;

s32 func_800385F4(SVECTOR *pos, SVECTOR *d) {
    Unk800385F4_Pt pt[4];
    SVECTOR mid;
    s16 *cell;
    Unk800418DC *b;
    s16 y;
    s32 x0, z0, x1, z1;
    s32 dx, dz;
    s32 ax, az;
    s32 a, bb;
    s32 cw, sh, ch, sw;
    s32 ox, oz;
    s16 hit;
    s16 n;
    s16 i;
    s16 idx;

    if ((pos->vx < 0 ? -pos->vx : pos->vx) < 0x4000 && (pos->vz < 0 ? -pos->vz : pos->vz) < 0x4000) {
        cell = (s16 *)D_800A32B4[(pos->vx + (D_800A79F2 << 9)) / 1024 + ((pos->vz + (D_800A79F4 << 9)) / 1024 << 5)];
        y = pos->vy;
        mid.vx = pos->vx + (d->vx >> 1);
        mid.vz = pos->vz + (d->vz >> 1);
        x0 = pos->vx;
        z0 = pos->vz;
        dx = d->vx;
        dz = d->vz;
        x1 = x0 + dx;
        z1 = z0 + dz;
        while ((idx = *cell++) != -1) {
            b = &D_800A300C[idx];
            if ((s16)(y + 10) >= b->y && (s16)(y - 10) < b->y + b->h) {
                hit = 0;
                if (!(b->angle & 0x7FF)) {
                    ax = mid.vx - b->x;
                    az = mid.vz - b->z;
                    if (ax < 0) {
                        ax = -ax;
                    }
                    if (az < 0) {
                        az = -az;
                    }
                    if (b->w - (ax - 250) > 0 && b->d - (az - 250) > 0) {
                        hit = -1;
                    }
                } else {
                    hit = -1;
                }
                if (hit) {
                    a = D_800854C0[(b->angle + 0x400) & 0xFFF];
                    bb = D_800854C0[(b->angle + 0x800) & 0xFFF];
                    cw = a * b->w;
                    sh = bb * b->d;
                    ch = a * b->d;
                    sw = bb * b->w;
                    ox = (cw + sh) >> 12;
                    oz = (sw - ch) >> 12;
                    pt[0].x = b->x - ox;
                    pt[0].z = b->z - oz;
                    pt[2].x = b->x + ox;
                    pt[2].z = b->z + oz;
                    ox = (cw - sh) >> 12;
                    oz = (sw + ch) >> 12;
                    pt[1].x = b->x - ox;
                    pt[1].z = b->z - oz;
                    pt[3].x = b->x + ox;
                    pt[3].z = b->z + oz;
                    n = 0;
                    for (i = 0; i < 4; i++) {
                        if ((z0 - pt[i].z) * (x1 - x0) >= (x0 - pt[i].x) * (z1 - z0)) {
                            n++;
                        } else {
                            n--;
                        }
                    }
                    if ((n < 0 ? -n : n) == 4) {
                        continue;
                    }
                    n = 0;
                    for (i = 0; i < 4; i++) {
                        if ((z1 - pt[i].z) * ((x1 - dz) - x1) >= (x1 - pt[i].x) * ((z1 + dx) - z1)) {
                            n++;
                        } else {
                            n--;
                        }
                    }
                    if (n == 4) {
                        continue;
                    }
                    if (n == -4) {
                        n = 0;
                        for (i = 0; i < 4; i++) {
                            if ((z0 - pt[i].z) * ((x0 - dz) - x0) >= (x0 - pt[i].x) * ((z0 + dx) - z0)) {
                                n++;
                            } else {
                                n--;
                            }
                        }
                        if (n == -4) {
                            continue;
                        }
                    }
                    return -1;
                }
            }
        }
    }
    return 0;
}
#endif

// NON_MATCHING: registers, scheduling and branch layout
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/draw", func_80038B00);
#else
extern Obj *D_800A5E90[];
extern s16 D_800A2F3C;
extern s32 func_8002A3C4();

s32 func_80038B00(SVECTOR *pos, SVECTOR *d, s16 kind, s16 damage) {
    Unk800385F4_Pt pt[4];
    SVECTOR mid;
    Unk800418DC *b;
    s16 top, bot;
    s32 range;
    s32 x0, z0, x1, z1, x2, z2, x3, z3;
    s32 dx, dz;
    s32 ax, az;
    s32 a, bb;
    s32 cw, sh, ch, sw;
    s32 ox, oz;
    s16 hit;
    s16 n;
    s16 i;
    s16 k;

    if (D_800A2F3C == 0) {
        return 0;
    }
    if ((pos->vx < 0 ? -pos->vx : pos->vx) >= 0x4000 || (pos->vz < 0 ? -pos->vz : pos->vz) >= 0x4000) {
        return 0;
    }
    mid.vx = pos->vx + (d->vx >> 1);
    mid.vy = pos->vy;
    top = pos->vy + 10;
    bot = pos->vy - 10;
    mid.vz = pos->vz + (d->vz >> 1);
    switch (D_800A307C) {
    case 0:
        range = 0x800;
        break;
    case 3:
    case 8:
    case 13:
    case 18:
    case 22:
        range = 9999;
        break;
    default:
        range = 0x500;
        break;
    }
    x0 = pos->vx;
    z0 = pos->vz;
    dx = d->vx;
    dz = d->vz;
    x1 = x0 + dx;
    z1 = z0 + dz;
    x2 = x1 - dz;
    z2 = z1 + dx;
    x3 = x0 - dz;
    z3 = z0 + dx;
    for (i = 0; i < D_800A2F3C; i++) {
        b = (Unk800418DC *)D_800A5E90[i];
        if (top < b->y || b->y + b->h < bot) {
            continue;
        }
        if (func_8002A3C4(&mid, b) > range) {
            continue;
        }
        hit = 0;
        if (!(b->angle & 0x7FF)) {
            ax = mid.vx - b->x;
            az = mid.vz - b->z;
            if (ax < 0) {
                ax = -ax;
            }
            if (az < 0) {
                az = -az;
            }
            if (b->w - (ax - 250) > 0 && b->d - (az - 250) > 0) {
                hit = -1;
            }
        } else {
            hit = -1;
        }
        if (!hit) {
            continue;
        }
        a = D_800854C0[(b->angle + 0x400) & 0xFFF];
        bb = D_800854C0[(b->angle + 0x800) & 0xFFF];
        cw = a * b->w;
        sh = bb * b->d;
        ch = a * b->d;
        sw = bb * b->w;
        ox = (cw + sh) >> 12;
        oz = (sw - ch) >> 12;
        pt[0].x = b->x - ox;
        pt[0].z = b->z - oz;
        pt[2].x = b->x + ox;
        pt[2].z = b->z + oz;
        ox = (cw - sh) >> 12;
        oz = (sw + ch) >> 12;
        pt[1].x = b->x - ox;
        pt[1].z = b->z - oz;
        pt[3].x = b->x + ox;
        pt[3].z = b->z + oz;
        n = 0;
        for (k = 0; k < 4; k++) {
            if ((z0 - pt[k].z) * (x1 - x0) >= (x0 - pt[k].x) * (z1 - z0)) {
                n++;
            } else {
                n--;
            }
        }
        if ((n < 0 ? -n : n) == 4) {
            continue;
        }
        n = 0;
        for (k = 0; k < 4; k++) {
            if ((z1 - pt[k].z) * (x2 - x1) >= (x1 - pt[k].x) * (z2 - z1)) {
                n++;
            } else {
                n--;
            }
        }
        if (n == 4) {
            continue;
        }
        if (n == -4) {
            n = 0;
            for (k = 0; k < 4; k++) {
                if ((z0 - pt[k].z) * (x3 - x0) >= (x0 - pt[k].x) * (z3 - z0)) {
                    n++;
                } else {
                    n--;
                }
            }
            if (n == -4) {
                continue;
            }
        }
        b->unk36 = kind;
        b->unk2C++;
        b->unk2A += damage;
        return -1;
    }
    return 0;
}
#endif

#ifndef NON_MATCHING
INCLUDE_RODATA("asm/dh1/nonmatchings/draw", jtbl_8007A984);
#endif

typedef struct {
    s16 x;
    s16 z;
    s16 unk4;
    s16 links[4];
    s16 unkE[4];
    s16 unk16;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
} Unk80043CC4;

extern Unk80043CC4 *D_800A3084;
extern s16 D_800A31DC;

extern s16 D_800A3464;
extern s16 D_800A7F98[];
extern u8 *D_800A340C;
void func_800391E0(s16 i);

void func_800390B8(void) {
    s16 i;
    s16 j;
    Unk80043CC4 *node;
    u8 unused[16];

    D_800A3464 = 0;
    for (i = 0; i < D_800A31DC; i++) {
        node = &D_800A3084[i];
        if (node->unk16 != 0) {
            D_800A7F98[node->unk18] = i;
            D_800A3464++;
        }
        func_800391E0(i);
        for (j = 0; j < D_800A31DC; j++) {
            D_800A340C[j * 256 + i] = D_800A3084[j].unk1C;
        }
    }
}

extern s16 D_800A31D4;
typedef struct {
    s16 node;
    s16 dist;
} PathStep;

extern PathStep D_801FB9C8[];

void func_800391E0(s16 start) {
    volatile s16 count;
    PathStep *queue;
    s32 i;
    s32 head;
    s32 tail;
    s32 cur;
    s32 dist;
    s32 next;
    s16 found;

    queue = D_801FB9C8;
    D_800A31D4++;
    for (i = 0; i < D_800A31DC; i++) {
        queue[i].node = -1;
        queue[i].dist = -1;
    }
    queue[0].node = start;
    queue[0].dist = 1;
    count = D_800A31DC;
    D_800A3084[start].unk1C = start;
    D_800A3084[start].unk1A = D_800A31D4;
    D_800A3084[start].unk4 = 1;
    head = 0;
    tail = 1;
    while (tail + 1 < count) {
        for (i = head; i < tail; i++) {
            cur = queue[i].node;
            dist = queue[i].dist;
            found = 0;
            head++;
            next = D_800A3084[cur].links[0];
            if (next != -1 && D_800A3084[next].unk1A != D_800A31D4) {
                D_800A3084[next].unk1A = D_800A31D4;
                D_800A3084[next].unk1C = cur;
                D_800A3084[next].unk4 = dist + 1;
                queue[tail].node = next;
                queue[tail].dist = dist + 1;
                found = -1;
                tail++;
            }
            next = D_800A3084[cur].links[1];
            if (next != -1 && D_800A3084[next].unk1A != D_800A31D4) {
                D_800A3084[next].unk1A = D_800A31D4;
                D_800A3084[next].unk1C = cur;
                D_800A3084[next].unk4 = dist + 1;
                queue[tail].node = next;
                queue[tail].dist = dist + 1;
                found = -1;
                tail++;
            }
            next = D_800A3084[cur].links[2];
            if (next != -1 && D_800A3084[next].unk1A != D_800A31D4) {
                D_800A3084[next].unk1A = D_800A31D4;
                D_800A3084[next].unk1C = cur;
                D_800A3084[next].unk4 = dist + 1;
                queue[tail].node = next;
                queue[tail].dist = dist + 1;
                found = -1;
                tail++;
            }
            next = D_800A3084[cur].links[3];
            if (next != -1 && D_800A3084[next].unk1A != D_800A31D4) {
                D_800A3084[next].unk1A = D_800A31D4;
                D_800A3084[next].unk1C = cur;
                D_800A3084[next].unk4 = dist + 1;
                queue[tail].node = next;
                queue[tail].dist = dist + 1;
                found = -1;
                tail++;
            }
            if (!found) {
                count--;
            }
        }
    }
}

extern s16 *D_800A31B4;

s16 func_80039458(Unk80045164 *obj) {
    SVECTOR *p = (SVECTOR *)obj;
    s16 x = (p->vx >> 9) + D_800A79F0.x;
    s16 z = (p->vz >> 9) + D_800A79F0.z;

    return D_800A31B4[z * 64 + x];
}

s16 func_800394B8(SVECTOR *p) {
    s16 x = (p->vx >> 9) + D_800A79F0.x;
    s16 z = (p->vz >> 9) + D_800A79F0.z;

    return D_800A31B4[z * 64 + x];
}

extern MATRIX D_801FB868;
extern MATRIX *func_80023C7C(SVECTOR *r, MATRIX *m);

void func_80039518(Unk80045EF4 *obj) {
    SVECTOR unused[2];

    func_80023C7C((SVECTOR *)&obj->padE[2], &D_801FB868);
    ApplyMatrix(&D_801FB868, (SVECTOR *)&obj->unk4C, (VECTOR *)&obj->unk3C);
}

void func_8003955C(Unk80045164 *obj) {
    obj->anim.unk6 = 0xA4;
    func_80024EF0(&obj->anim);
}

void func_80039584(Unk80045164 *obj) {
    func_80031200((Unk80031200 *)obj);
    func_80024EF0(&obj->anim);
    func_8003146C((Unk8003146C *)obj);
    func_80031320(obj);
}

s16 func_800395C0(s16 from, s16 to) {
    s16 d = to - from;
    s32 step;

    if (d == 0) {
        return 0;
    }
    step = d >> 2;
    if (step == 0) {
        if (d > 0) {
            return 1;
        }
        return -1;
    }
    if (step > 0x48) {
        return 0x48;
    }
    if (step < -0x48) {
        return -0x48;
    }
    return step;
}

extern void func_8003D8EC(Unk80045164 *obj, s16 arg1);
extern void func_8003BAD8(void);
void func_8003BE8C();

void func_8003961C(void) {
    Unk80045164 *obj = (Unk80045164 *)D_800A317C->vals;
    s16 time;
    s16 done;

    func_80031320(obj);
    time = obj->anim.time;
    done = func_80024EF0(&obj->anim);
    obj->unkD4++;
    if (obj->unk116 != 0) {
        obj->model.rot.vy += 0x80;
        obj->pos.y += 0x40;
        if (done) {
            obj->anim.time = time;
            done = 0;
        }
        obj->unk116--;
        if (obj->unk116 == 0) {
            func_8003D8EC(obj, -1);
            D_800A317C->vals->vals[1] = 5;
            D_800A317C->func = func_8003BAD8;
        }
    }
    if (obj->unkD4 < 10) {
        obj->unk94.x = obj->pos.x;
        obj->unk94.y = obj->pos.y;
        obj->unk94.z = obj->pos.z;
        func_80041104(obj);
    }
    if (done) {
        obj->anim.time = time;
        func_8003D8EC(obj, -1);
        func_8003BE8C(obj);
        D_800A317C->vals->vals[1] = 5;
        D_800A317C->func = func_8003BAD8;
    }
}

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u8 pad6[0xA];
    SVECTOR rot;
    u8 pad18[0x10];
    s16 unk28;
    u8 pad2A[0x38];
    s16 unk62;
    u8 unk64[0x48];
    s32 unkAC;
    s32 unkB0;
    s32 unkB4;
    u8 padB8[0x3C];
    s16 unkF4;
    u8 padF6[0xC];
    s16 unk102;
    u8 pad104[0x60];
} Unk80039778;

extern void func_80039858();

void func_80039778(SVECTOR *pos, SVECTOR *rot, void *model, s16 kind) {
    Unk8003BA6C_Task *task = func_80021264(func_80039858, 1, sizeof(Unk80039778));
    Unk80039778 *data;

    if (task != NULL) {
        data = (Unk80039778 *)task->data;
        data->x = pos->vx;
        data->y = pos->vy;
        data->z = pos->vz;
        data->rot.vx = rot->vx;
        data->rot.vy = rot->vy;
        data->rot.vz = rot->vz;
        data->unk28 = kind;
        data->unk102 = 0;
        data->unkF4 = 0;
        data->unkAC = 200;
        data->unkB0 = 0x400;
        data->unkB4 = 200;
        func_80024A2C((Obj80024D00 *)model, (Obj80024D00 *)data->unk64);
        data->unk62 = -1;
    }
}
