#ifndef DH2_ENGINE_SOUND_H
#define DH2_ENGINE_SOUND_H

/* Sound effects and SPU voices (src/dh2/engine/sound.c). */

#include "common.h"
#include "dh2/game_types.h"
#include "dh2/vec.h"

void func_800652DC(void);
void func_80065328(void);
void func_800653C4(s16 arg0, s16 arg1, s16 arg2);
void func_80065430(s16 arg0);
void func_80065564(void);
void func_800655BC(void);
void func_8006576C(Unk8002A35C *pos);
void func_800658EC(s16 id);
void func_800659E0(s16 id, struct Task *task);
void func_80065C10(s16 arg);
void func_80065D58(s16 arg);
void func_80065E44(s16 id, void *pos);
void func_80065F3C(s16 id, void *pos);
void func_80066168(s16 voice);
void func_80066474(void);
void func_800665B4(void);
void func_800665E4(void);
void func_8006684C();
void func_800669A0(s16 v);
void func_80066B70(Unk8015EB3C *arg0, s32 arg1);
void func_80066ECC(s32 vol, s32 pan);
void func_80066F18(void);
s32 func_8006704C();
void func_80067138(void);
void func_80067194(void);

#endif /* DH2_ENGINE_SOUND_H */
