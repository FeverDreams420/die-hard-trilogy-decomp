#ifndef DH3_GAME_H
#define DH3_GAME_H

/* Variables that several game files use, and what src/dh3/dh3.c shares. */

#include "common.h"
#include "packed_prim.h"
#include "psyq/libgte.h"
#include "task.h"
#include "dh3/game_types.h"

extern char D_80091A3C[];
extern char D_80091A5C[];
extern VECTOR D_80091BA8;
extern SVECTOR D_80091DE4[];
extern Unk800936C4 D_800936C4[];
extern s16 D_800B56A2;
extern u8 D_800B56D0[];
extern u8 D_800B56D8[];
extern u8 D_800B56E4[];
extern s16 D_800B571A;
extern s16 D_800B5732;
extern s32 D_800B5CD0;
extern s32 D_800B5CFC;
extern s16 D_800B5D0C;
extern s16 D_800B5D4C;
extern s16 D_800B5D5C;
extern s16 D_800B5D64;
extern u8 *D_800B5D6C;
extern s16 D_800B5DD4;
extern PackedFT4 *D_800B5E0C;
extern void *D_800B5E4C;
extern s16 D_800B5E5C;
extern s16 D_800B5E64;
extern s16 D_800B5E84;
extern s16 D_800B5EA4;
extern s16 D_800B5EB4;
extern s16 D_800B5EC4;
extern s32 D_800B5EDC;
extern s16 D_800B5EFC[3];
extern s32 D_800B5F0C;
extern s16 D_800B5F4C;
extern s16 D_800B5F54;
extern s32 D_800B5F64;
extern s16 D_800B5FB4;
extern u32 D_800B5FC4[];
extern volatile s16 D_800B5FFC;
extern struct Task *D_800B604C;
extern s16 D_800B60F4;
extern SVECTOR D_800B6124;
extern s16 D_800B6126;
extern s16 D_800B613C;
extern Unk800B615C *D_800B615C;
extern s16 D_800B6164;
extern Unk800B61A4 *D_800B61A4;
extern volatile s16 D_800B61AC;
extern s32 D_800B61CC;
extern s16 D_800B61DC;
extern s16 D_800B61EC;
extern s16 D_800B61F4;
extern volatile s32 D_800B6224[];
extern s16 D_800B622C;
extern volatile s32 D_800B6284[];
extern s16 D_800B62A4;
extern u32 *D_800B62CC;
extern s16 D_800B62F4;
extern u8 *D_800B6334;
extern s16 D_800B6364;
extern s16 D_800B636C;
extern s16 D_800B6374;
extern s16 D_800B6394;
extern void *D_800B63AC;
extern s16 D_800B640C;
extern s32 D_800B642C;
extern s16 D_800B644C;
extern s16 D_800B6454;
extern s16 D_800B645C;
extern s32 *D_800B6464;
extern s16 D_800B64CC;
extern s16 D_800B64D4;
extern s16 D_800B64E4;
extern s32 D_800B64FC[];
extern s16 D_800B6504;
extern s16 D_800B6554;
extern SVECTOR D_800B6574;
extern void (*D_800B657C)(void);
extern s16 D_800B658C;
extern SVECTOR D_800B6594;
extern Unk800B659C *D_800B659C;
extern Unk800B6614 *D_800B6614;
extern s16 D_800B6674;
extern s16 D_800B6684;
extern volatile s16 D_800B6694;
extern Entry16 *D_800B66AC;
extern SVECTOR D_800B66BC;
extern s16 D_800B66DC;
extern s32 D_800BA780[];
extern Unk8015EB3C D_8018CC68;
extern Unk8018CDD4 D_8018CDD4[];
extern MATRIX D_801981D4;
extern VECTOR D_801981F4;
extern s32 D_801C1A34[];
extern VECTOR D_801CA274;
extern u8 D_801DAA90[][4];
extern u8 D_801DAC20[];
extern u8 D_801E8C20[];
extern VECTOR D_801F76D0;
extern struct Task *D_801F80AC[];
extern struct Task *D_801F80B0[]; /* tasks other code looks up, by slot */

extern struct {
    u8 pad[0x1C];
    Unk80077300 *unk1C;
} *D_801F8100;

extern MATRIX D_801FA428;
extern s32 D_801FAB28[];
extern void *D_801FAB78[];

extern int CdControlB(unsigned char com, unsigned char *param, unsigned char *result);
extern long StartPAD(void);
void func_8001F39C(void);
void func_8001F444(void);
extern s32 func_80020EEC(VECTOR *v);
s16 func_800210B8(void *a, VECTOR *pos, s16 *rot);
s32 func_80021854(Unk80021854_Prim *p, VECTOR *pos, SVECTOR *ang);
void func_80021AFC(void *p);
void func_800221C8(void);
void func_800231A8(void);
extern void func_800266C8(void);
extern void func_800279E4(s16 arg0);
void func_80027E5C(SVECTOR *v);
void func_80028310(SVECTOR *rot, SVECTOR *v, VECTOR *base, VECTOR *out);
void func_800283A4(SVECTOR *rot, SVECTOR *v, VECTOR *base, VECTOR *out);
s32 func_8002881C(s32 value, s32 target, s32 step);
s32 func_80028868(s32 value, s32 target, s32 step);
s32 func_80028AF8(SVECTOR *v);
s32 func_80028BF0(void *p);
void func_8002924C(VECTOR *from, VECTOR *to, SVECTOR *rot);
extern MATRIX *func_8002C880(SVECTOR *r, MATRIX *m);
extern MATRIX *func_8002CA84(SVECTOR *r, MATRIX *m);
void func_8002CF80(void);
void func_8003A130(void);
void func_8003C214(void);
void func_800484A4(void);
int func_80048BD0(int i);
void func_80048D08(Anim *anim, s16 id, s16 time, s16 arg3, s16 blend);
s32 func_80048D54(void *obj);
void func_8004E1E4(void);
void func_8004FCD8(void);
void func_80050DFC(void);
void func_80051500(void);
void func_800517F0(Unk800517F0 *p);
void func_80052DB4(void);
void func_80053AB0(void);
void func_80054CE4(s16 i);
void func_80054D3C(void);
void func_800555EC(void);
s16 func_800564EC(s16 id, void *p);
extern void func_80078304(s16 arg0);
extern void func_8007B120(void);
extern void func_8007F2B4(void);
extern void func_8007F53C(void);
extern MATRIX *func_80084978(MATRIX *m, VECTOR *v);
extern void func_80084D78(s32 a);
extern void func_80084EA8(s32 a, s32 b);

#endif /* DH3_GAME_H */
