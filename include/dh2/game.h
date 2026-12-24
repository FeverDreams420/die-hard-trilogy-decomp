#ifndef DH2_GAME_H
#define DH2_GAME_H

/* Variables that several game files use, and what src/dh2/dh2.c shares. */

#include "common.h"
#include "packed_prim.h"
#include "psyq/libgte.h"
#include "dh2/anim.h"
#include "dh2/dh2.h"
#include "dh2/vec.h"
#include "dh2/game_types.h"

extern u8 D_8009348C[];
extern char D_8009361C[];
extern char D_8009380C[];
extern VECTOR D_80093A3C;
extern u8 *D_800B61FC;
extern u8 D_800B6394[];
extern s32 D_800B63A8;
extern u8 D_800B63E0[];
extern u8 D_800B63E8[];
extern u8 D_800B63F0[];
extern u8 D_800B63F4[];
extern u8 D_800B6400[];
extern s16 D_800B6430;
extern s32 D_800B6434;
extern s32 D_800B6A6C;
extern s16 D_800B6AF8;
extern s16 D_800B6B08;
extern s16 D_800B6B18;
extern u8 *D_800B6B28;
extern s16 D_800B6B88;
extern PackedFT4 *D_800B6B90;
extern s16 D_800B6BD8;
extern s16 D_800B6BE0;
extern u16 D_800B6C30;
extern s16 D_800B6C38;
extern s32 D_800B6C48;
extern SVECTOR D_800B6C98;
extern s16 D_800B6CB8;
extern s16 D_800B6CC0;
extern s16 D_800B6CE0;
extern s32 D_800B6D08;
extern s16 D_800B6D38;
extern s32 D_800B6D60;
extern s32 D_800B6D64;
extern s16 D_800B6DF8;
extern s16 D_800B6E58;
extern s16 D_800B6E68;
extern Unk800462F0_Obj *D_800B6E70;
extern s16 D_800B6E92;
extern s16 D_800B6E98;
extern s16 D_800B6EB0;
extern Unk800B6F00 *D_800B6F00;
extern s32 D_800B6F30;
extern volatile s16 D_800B6F80;
extern volatile s32 D_800B6FE8[];
extern s32 D_800B6FEC;
extern s16 D_800B7040;
extern s16 D_800B70B8;
extern s16 D_800B70E8;
extern s16 D_800B70F0;
extern u8 *D_800B7100;
extern s16 D_800B7110;
extern s16 D_800B7188;
extern s16 D_800B71A0;
extern Unk800462F0_Mesh *D_800B71B8;
extern s16 D_800B71C8;
extern s16 D_800B7238;
extern volatile s32 D_800B725C;
extern s16 D_800B7260;
extern s16 D_800B72A0;
extern SVECTOR D_800B72C0;
extern void (*D_800B72C8)(void);
extern s16 D_800B72E0;
extern u32 D_800B72F0;
extern void (*volatile D_800B7350)(void);
extern Unk800B7370 *D_800B7370;
extern s16 D_800B7388;
extern Unk800B7398 *D_800B7398;
extern s16 D_800B73C0;
extern s16 D_800B73C8;
extern volatile s16 D_800B73D8;
extern Entry16 *D_800B73F0;
extern SVECTOR D_800B73F8;
extern volatile u16 D_800B7400;
extern SVECTOR D_800B7408;
extern s16 D_800B7428;
extern s32 D_800BDB04[];
extern Unk8015EB3C D_8015EB3C;
extern u8 D_801DA1CC[][4];
extern u8 D_801DA35C[];
extern u8 D_801E835C[];
extern VECTOR D_801F6C7C;
extern Unk8005A018 D_801F77E8[2];
extern char D_801F92B8[][16];

extern int CdControlB(unsigned char com, unsigned char *param, unsigned char *result);
extern void StopPAD(void);
extern void StartPAD(void);
void func_80022B58(void);
void func_8002318C(void);
void func_8002359C(void);
void func_8002370C(void);
void func_80023754(s32 mask);
void func_80023858(void);
void func_80023DA0(void);
void func_80024124(void);
void func_800246A8(s16 arg0);
s16 func_8002470C(s16 a, s16 b);
s16 func_80024790(s32 v, s32 lim);
void func_800247D0(SVECTOR *rot, SVECTOR *v, SVECTOR *base, SVECTOR *out);
u8 func_80024864();
void func_80024914(SVECTOR *a, SVECTOR *b, SVECTOR *c, SVECTOR *out);
void func_80024B8C(Unk8002A35C *from, Unk8002A35C *to, Unk8002A35C *out);
void func_80024C0C(VECTOR *from, VECTOR *to, SVECTOR *rot);
void func_80024F70(SVECTOR *rot, SVECTOR *v, SVECTOR *base, SVECTOR *out);
void func_80025004(SVECTOR *rot, SVECTOR *v, SVECTOR *base, SVECTOR *out);
s32 func_80025254(Unk8002A35C *a, Unk8002A35C *b);
s32 func_80025570(s32 value, s32 target, s32 step);
s32 func_800255BC(s32 value, s32 target, s32 step);
s32 func_80025634(SVECTOR *a, SVECTOR *b);
void func_80025860(SVECTOR *v);
s32 func_80025998(SVECTOR *v);
s32 func_80025B40(s32 x);
void func_80025D44(s16 *a, s16 *b, s16 t, s16 *out);
void func_8002625C(void);
extern MATRIX *func_80026E04(SVECTOR *r, MATRIX *m);
extern MATRIX *func_8002702C(SVECTOR *r, MATRIX *m);
extern MATRIX *func_80027898(SVECTOR *r, MATRIX *m);
void func_80031B9C(void);
void func_80031C00(Unk80031C00 *o);
void func_800325FC(SVECTOR **v);
void func_80033518(SVECTOR *v);
void func_80033D4C(Unk8002A35C *pos);
void func_80034DF4(void *anim, s16 arg);
void func_80034FD8(void *anim, s16 arg);
void func_800351A4(Unk80035384 *obj);
void func_80035384(Unk80035384 *obj);
int func_800353DC(int i);
void func_80035448();
void func_8003553C(Anim *anim, u16 id, s16 time, s16 arg3, s16 blend);
s16 func_80035584(Anim *anim);
s16 func_8003580C(Anim *a);
s32 func_80035A18();
void func_8003D1F8(s16 arg);
void func_8003D51C(s16 arg0);
void func_8003D570(s32 arg);
void func_8003D590(s32 delta);
void func_8003D5C8(void);
void func_8003D750(void);
void func_8003D824(void);
s32 func_8003DC78(s16 track);
extern void func_8003DD54(void);
void func_8003DDA0(void);
void func_8003DE20(void);
void func_8003E6F4();
void func_8003E8A4(SVECTOR *pos, s16 *sxy);
Unk8002B728_Face *func_8003EB60(SVECTOR *);
s16 func_80046658(void);
extern void func_8007FD1C(void);
extern void func_8007FFB4(void);
void func_800863D0(s32 a, s32 b);

#endif /* DH2_GAME_H */
