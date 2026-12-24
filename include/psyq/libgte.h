#ifndef LIBGTE_H
#define LIBGTE_H

#include "types.h"

typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;

typedef struct {
    s32 vx, vy, vz, pad;
} VECTOR;

typedef struct {
    s16 vx;
    s16 vy;
} DVECTOR;

typedef struct {
    u8 r, g, b, cd;
} CVECTOR;

typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX;

VECTOR *ApplyMatrix(MATRIX *m, SVECTOR *v0, VECTOR *v1);
void InitGeom(void);
void LoadAverageShort12(SVECTOR *v0, SVECTOR *v1, int p0, int p1, SVECTOR *v2);
MATRIX *MulMatrix2(MATRIX *m0, MATRIX *m1);
void PopMatrix(void);
void PushMatrix(void);
MATRIX *RotMatrix(SVECTOR *r, MATRIX *m);
int RotNclip3(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, s32 *sxy0, s32 *sxy1, s32 *sxy2, s32 *p, s32 *otz, s32 *flag);
int RotNclip4(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, SVECTOR *v3, s32 *sxy0, s32 *sxy1, s32 *sxy2, s32 *sxy3, s32 *p, s32 *otz, s32 *flag);
int RotTrans(SVECTOR *v, VECTOR *r, s32 *flag);
int RotTransPers(SVECTOR *v0, s32 *sxy, s32 *p, s32 *flag);
int RotTransPers3(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, s32 *sxy0, s32 *sxy1, s32 *sxy2, s32 *p, s32 *flag);
int RotTransPers4(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, SVECTOR *v3, s32 *sxy0, s32 *sxy1, s32 *sxy2, s32 *sxy3, s32 *p, s32 *flag);
void RotTransSV(SVECTOR *v, SVECTOR *out, s32 *flag);
MATRIX *ScaleMatrix(MATRIX *m, VECTOR *v);
void SetFarColor(int r, int g, int b);
void SetFogFar(int a, int h);
void SetFogNear(int a, int h);
void SetRotMatrix(MATRIX *m);
void SetTransMatrix(MATRIX *m);
int SquareRoot0(int a);
void gteMIMefunc(SVECTOR *otp, SVECTOR *dfp, int n, int p);

#endif /* LIBGTE_H */
