#ifndef DH2_UI_TEXT_H
#define DH2_UI_TEXT_H

/* Text and numbers (src/dh2/ui/text.c). */

#include "common.h"
#include "psyq/libgte.h"
#include "dh2/vec.h"

/* Model as loaded: the faces, then the SVECTORs that v[] indexes. */
typedef struct {
    SVECTOR *v[4];
    u16 unused;
    u16 tri;
} LogoMeshFace;

typedef struct {
    u8 pad0[0xC];
    s32 nfaces;
    s32 nverts;
    LogoMeshFace faces[1];
} LogoMesh;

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

extern s32 gFont[];
extern u8 gLogoMesh[];
extern SVECTOR gZeroVec;
extern SVECTOR gLogoCameraPos;
extern TitleTexture gTitleTextures[8];
extern s32 gLetterFaceCount;
extern s8 gLetterWidths[];
extern s16 gTextSemi;
extern char gNumberText[];
extern u16 gTitleTex0Tpage;
extern u32 gTitleTex7Uv0;
extern u32 gTitleTex7Uv5;
extern u16 gTitleTex7Uv2;
extern u16 gTitleTex7Uv3;
extern u32 gTitleTex4Uv0;
extern u32 gTitleTex4Uv4;
extern u16 gTitleTex4Uv2;
extern u16 gTitleTex4Uv3;

extern void logoInitTask(void);
extern void initTitleTextures(void);
extern s16 initLetterMesh(LogoMesh *m, s32 center);
extern void initFont(void);
extern s16 drawText(s32 x, s32 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);
void drawPaddedNumber(short x, short y, unsigned int value, int d, int a, u8 *b, u8 *c, short len);
extern void drawNumber(s32 x, s32 y, s32 value, s32 a3, s32 a4, u8 *a5, u8 *a6);
s32 distanceXZ(Point3 *a, Point3 *b);
void logoTask(void);
void swirlTask(void);
s32 placeSwirlPuff(SVECTOR *pos, Swirl *d, s16 phase);
extern s32 sumWords(s32 *buf, u32 size);

#endif /* DH2_UI_TEXT_H */
