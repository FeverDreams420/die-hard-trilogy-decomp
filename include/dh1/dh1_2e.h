#ifndef DH1_DH1_2E_H
#define DH1_DH1_2E_H

/* Declared by src/dh1/dh1_2e.c for other files. */

#include "common.h"
#include "psyq/libgte.h"
#include "task.h"
#include "dh1/object.h"
#include "dh1/state.h"
#include "dh1/vec.h"
#include "dh1/world.h"

extern s16 D_800A2F0C;
extern s16 D_800A304C;
extern s16 D_800A30CC;
extern struct Task *gCurTask;
extern s16 D_800A322C;
extern s16 D_800A335C;
extern s16 D_800A33B4;
extern s16 D_800A33EC;
extern s16 D_800A346C;
extern s16 D_800A347C;
extern s16 D_800A34BC;
extern Unk800AA8EC D_800AA8EC[];
extern u8 D_801C1B9E;
extern Unk801D2068 D_801D2068;
extern VECTOR D_801F74C0;

s16 func_80043770(s16 x, s16 z);
void getPathNodePos(short id, SVECTOR *out);
s32 stepTowards(s32 value, s32 target, s32 step);
s16 stepAngleTowards(s32 from, s32 to, s32 step);
s32 func_80043930(Unk80043930 *a, Unk80043930 *b, Unk80043930 *c);
s16 func_800439A4(s16 exclude);
s32 distance3D(SVECTOR *a, SVECTOR *b);
s32 func_80043B0C(SVECTOR *v);
s32 func_80043B6C();
s16 randomPathNode(s16 exclude);
s16 func_80043CC4(s16 id);
void func_80043E14(SVECTOR *rot, SVECTOR *v, SVECTOR *base, SVECTOR *out);
void func_80044E9C(void);
s16 func_80045EF4();
void func_80046030(void);
void func_80047F7C(void);
void func_80049064(Unk80045164 *obj, s16 flag);
void func_800495F8(void);
void func_8004983C(void);
void func_800498B0(void);
void func_8004B3C8(SVECTOR *pos);
void func_8004BBF8(SVECTOR *pos);
void func_8004BDD0(void);
void func_8004C19C(s32 level);
void func_8004C97C(s16 *);
void func_8004D1D8(SVECTOR *pos, SVECTOR *dir, s16 arg2);
void func_8004DE24(Unk80032344 *obj, s16 arg1);
void func_8004DFD0(void);
u16 func_8004FB10(void);
void func_8004FB38(void);
s32 func_8004FB78(s32 *params);
void setMasterVolume(int volume, int pan);
void muteAllVoices(void);
void restoreVoiceVolumes();
void setCdVolume(s32 a, s32 b);
int func_80050158(int id, int volume, int pan);
int setVoicePitch(int handle, short pitch);
int stopVoice(int handle);
s32 func_800504F0(s32, void *);
void func_80050738(s32 arg0);
void func_80050758(void);
s16 func_800508F0(SVECTOR *pos);
s16 func_80050974(SVECTOR *pos, s32 arg1);
void func_800509D0(void);
void func_80051778(s16 id, s16 flag);
void func_80051960(void);
void func_8005217C();
void func_80052930(s16 id, s16 arg1);
void func_80052DB8(void);
void func_80052E18(s32 arg0);

#endif /* DH1_DH1_2E_H */
