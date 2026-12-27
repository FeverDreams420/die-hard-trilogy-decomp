#ifndef LIBGPU_H
#define LIBGPU_H

#include "types.h"

/* Header word shared by every GPU primitive: the low 24 bits link to the next
 * primitive in an ordering table, the top byte is the primitive's length in
 * words (not counting the header). */
typedef struct {
    unsigned addr : 24;
    unsigned len : 8;
    u8 r0, g0, b0, code;
} P_TAG;

#define setlen(p, _len) (((P_TAG *)(p))->len = (u8)(_len))
#define setcode(p, _code) (((P_TAG *)(p))->code = (u8)(_code))
#define setaddr(p, _addr) (((P_TAG *)(p))->addr = (u32)(_addr))
#define getaddr(p) (u32)(((P_TAG *)(p))->addr)

typedef struct {
    s16 x, y, w, h;
} RECT;

typedef struct {
    RECT disp;
    RECT screen;
    u8 isinter;
    u8 isrgb24;
    u8 pad0, pad1;
} DISPENV;

typedef struct {
    u32 tag;
    u32 code[15];
} DR_ENV;

typedef struct {
    RECT clip;
    s16 ofs[2];
    RECT tw;
    u16 tpage;
    u8 dtd;
    u8 dfe;
    u8 isbg;
    u8 r0, g0, b0;
    DR_ENV dr_env;
} DRAWENV;

typedef struct {
    u32 tag;
    u32 code[2];
} DR_MODE;

typedef struct {
    u32 tag;
    u32 code[2];
} DR_AREA;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    s16 w, h;
} TILE;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    s16 x1, y1;
} LINE_F2;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 r1, g1, b1, p1;
    s16 x1, y1;
} LINE_G2;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    s16 x1, y1;
    s16 x2, y2;
} POLY_F3;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    s16 x1, y1;
    s16 x2, y2;
    s16 x3, y3;
} POLY_F4;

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
    u16 padUv2;
} POLY_FT3;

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
    u16 padUv2;
    s16 x3, y3;
    u8 u3, v3;
    u16 padUv3;
} POLY_FT4;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 r1, g1, b1, pad1;
    s16 x1, y1;
    u8 r2, g2, b2, pad2;
    s16 x2, y2;
} POLY_G3;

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
} POLY_G4;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    u8 r1, g1, b1, pad1;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    u8 r2, g2, b2, pad2;
    s16 x2, y2;
    u8 u2, v2;
    u16 padUv2;
    u8 r3, g3, b3, pad3;
    s16 x3, y3;
    u8 u3, v3;
    u16 padUv3;
} POLY_GT4;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 w, h;
} SPRT;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
} TILE_1;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
} SPRT_8;

void AddPrim(void *ot, void *p);
void AddPrims(void *ot, void *p0, void *p1);
int ClearImage(RECT *rect, u8 r, u8 g, u8 b);
u32 *ClearOTagR(u32 *ot, int n);
void DrawOTag(u32 *p);
void DrawPrim(void *p);
int DrawSync(int mode);
void *DrawSyncCallback(void (*func)());
u16 GetClut(int x, int y);
u16 GetTPage(int tp, int abr, int x, int y);
u16 LoadClut(u32 *clut, int x, int y);
u16 LoadTPage(u32 *pix, int tp, int abr, int x, int y, int w, int h);
DISPENV *PutDispEnv(DISPENV *env);
DRAWENV *PutDrawEnv(DRAWENV *env);
int ResetGraph(int mode);
DISPENV *SetDefDispEnv(DISPENV *env, int x, int y, int w, int h);
void SetDispMask(int mask);
void SetDrawArea(DR_AREA *p, RECT *r);
void SetDrawEnv(DR_ENV *dr_env, DRAWENV *env);
void SetDrawMode(DR_MODE *p, int dfe, int dtd, int tpage, RECT *tw);
int SetGraphDebug(int level);
void SetLineF2(LINE_F2 *p);
void SetLineG2(LINE_G2 *p);
void SetPolyF3(void *p);
void SetPolyF4(void *p);
void SetPolyFT3(void *p);
void SetPolyFT4(void *p);
void SetPolyG3(void *p);
void SetPolyG4(void *p);
void SetSemiTrans(void *p, int abe);
void SetShadeTex(void *p, int tge);
void SetSprt(void *p);
void SetSprt8(void *p);
void SetTile(TILE *p);
int StoreImage(RECT *rect, u32 *p);

#endif /* LIBGPU_H */
