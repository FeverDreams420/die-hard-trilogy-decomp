#ifndef DH3_ENGINE_SOUND_H
#define DH3_ENGINE_SOUND_H

/* Sound effects and SPU voices (src/dh3/engine/sound.c). */

#include "common.h"
#include "psyq/libgte.h"

void func_80066B58(s32 left, s32 right, s16 voice);
void func_80066C30(void);
void func_80066C7C(void);
void func_80067210(void);
void func_8006723C(void);
void func_800672BC(void);
void func_8006738C(void);
void func_80067394(void *p, s16 arg);
void func_80067630(void);
void func_8006772C(void);
void func_80067DEC(s16 voice);
void func_80067F3C(void);
void func_80068200(s16 id, void *pos);
void func_800683FC(s16 id, void *pos);
void func_80068500(s32 a);
void func_800685C0(s16 arg0, s16 arg1, s16 arg2);
void func_8006862C(s16 arg0);
void func_800686A0(s16 id, VECTOR *pos, s16 arg2);
void func_800689B0(void);
void func_80068B48(void);
void func_80068BD4(s16);
void func_80068C70(void);
void func_80068DCC(void);
void func_80068DFC(void);
s32 func_800691E8();
void func_800695DC(void);
void func_80069894(void);
void func_800698F0(void);

#endif /* DH3_ENGINE_SOUND_H */
