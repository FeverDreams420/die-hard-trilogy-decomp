#ifndef DH1_DH1_H
#define DH1_DH1_H

/* Declared by src/dh1/dh1.c for other files. */

#include "common.h"
#include "psyq/libgte.h"
#include "task.h"
#include "dh1/object.h"
#include "dh1/prim.h"
#include "dh1/state.h"
#include "dh1/vec.h"
#include "dh1/world.h"

extern u16 D_8007C42C[];
extern u16 D_8007C432;
extern u16 D_8007C434;
extern u8 D_8007C450[];
extern Vec3s D_8007C4FC[];
extern const s16 D_8007C550[];
extern s16 D_8007C552;
extern const s16 D_8007C560[];
extern const s16 D_8007C570[];
extern const s16 D_8007C580[];
extern s16 D_8007C582;
extern const s16 D_8007C590[];
extern void (*D_8007FF9C[])(Unk80032344_Face *f);
extern void (*D_8008001C[])(Unk80032344_Face *f);
extern u8 D_8008011C[];
/* Per-type cell handler, stored in the cell the piece stands in. */
extern void (*D_80080254[])();
extern s16 D_8008055C[][3];
extern u16 D_80080574[];
extern Vec3s D_800A2A10;
extern s16 D_800A2A1A;
extern u16 D_800A2A1C;
extern s16 D_800A2A20;
extern s16 D_800A2A22;
extern u16 D_800A2A24;
extern s16 D_800A2A26;
extern u8 D_800A2A30[];
extern u8 D_800A2A34[];
extern u8 D_800A2A38[];
extern u8 D_800A2A3C[];
extern u8 D_800A2A40[];
extern u8 D_800A2A44[];
extern u8 D_800A2A48[];
extern u8 D_800A2A4C[];
extern u8 D_800A2A50[];
extern u8 D_800A2A54[];
extern u8 D_800A2A58[];
extern u8 D_800A2A5C[];
extern u8 D_800A2A60[];
extern u8 D_800A2A64[];
extern s16 D_800A2A68;
extern s32 D_800A2EFC;
extern s32 D_800A2F7C;
extern u8 *D_800A2FAC;
extern SVECTOR gCameraRot;
extern s16 D_800A2FE4;
extern s16 D_800A2FF4;
extern SVECTOR D_800A30AC;
extern void *D_800A310C;
extern SVECTOR gCameraPos;
extern s16 D_800A31BC;
extern s16 D_800A31EC;
extern s32 D_800A3264;
extern s16 D_800A327C;
extern struct Task *gFreeTasks;
extern s16 D_800A330C;
extern s16 D_800A3314;
extern s16 D_800A332C;
extern s16 D_800A3484;
extern SVECTOR D_800A349C;
extern SVECTOR D_800A34B4;
extern SVECTOR *D_800A351C;
extern Entry16 *D_800A353C;
extern s16 D_800A3574;
extern u16 D_800A79F2;
extern u16 D_800A79F4;
extern MATRIX D_801C0B64;
extern s32 D_801D723C[];
extern Unk8003BA6C_Task *D_801F7D3C[];

Unk8003BA6C_Task *createTask(void (*fn)(), s16, s16);
void removeTasksByFlags(s16);
void func_8002174C(void);
void func_80021BE4(void);
void func_8002214C(void);
void *func_80022600(void *);
void func_80022610(void);
void func_80022D60(Unk80022D60_Face *f);
void func_80023270(unsigned short *src, s16 t, u8 r, u8 g, u8 b, s32 unused);
void func_80023400(unsigned short *src);
MATRIX *func_80023450(SVECTOR *r, MATRIX *m);
MATRIX *func_8002384C(SVECTOR *rot, MATRIX *m);
MATRIX *func_80023C7C(SVECTOR *r, MATRIX *m);
s16 func_80023E80(void *obj, s32 *a, s32 *b);
void lerpVec3(s16 *a, s16 *b, s16 t, s16 *out);
void func_800248D4(void);
void func_80024A2C(Obj80024D00 *src, Obj80024D00 *dst);
void func_80024B28(Obj80024D00 *obj, s16 idx);
void func_80024D00(Obj80024D00 *obj);
int func_80024D64(int);
void setAnim();
s32 angleXZ(Vec3s *a, Vec3s *b);
void func_80028E14(Vec3s *from, Vec3s *to, Vec3s *out);
s16 func_800290D4(s16 a, s16 b);
s32 gteMaxSz3(void);
s32 func_80029334(void);
s32 gteMaxSz4(void);
void func_8002A194(void);
void func_8002A270(Vec3s *pos, s16 color);
s32 distanceXZ(Vec3s *a, Vec3s *b);
s32 func_8002A3C4(Vec3s *a, Vec3s *b);
void func_8002A40C(void);

#endif /* DH1_DH1_H */
