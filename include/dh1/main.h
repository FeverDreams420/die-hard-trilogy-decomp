#ifndef DH1_MAIN_H
#define DH1_MAIN_H

/* Start-up, main loop, frame, pads and CD audio (src/dh1/main.c). */

#include "common.h"
#include "task.h"
#include "dh1/prim.h"
#include "dh1/state.h"
#include "dh1/vec.h"

extern s16 gFrameIndex;
extern volatile u16 gPadPrev[];
extern FrameBuffer gFrameBuffers[2];
extern volatile u16 gPadHeld[];
extern Unk8007C268 D_8007C268[];
extern s16 D_800A2F2C;
extern s16 D_800A2F34;
extern s16 D_800A2F74;
extern volatile u16 D_800A2F9C[];
extern s16 D_800A2FEC;
extern u16 D_800A3014;
extern s32 D_800A301C;
extern s16 D_800A303C;
extern s16 D_800A305C[3];
extern s16 D_800A307C;
extern s32 D_800A30DC;
extern s16 D_800A30EC;
extern volatile u16 D_800A30F4[];
extern s16 D_800A315C;
extern s16 D_800A319C;
extern volatile u16 D_800A31A4[];
extern Unk8002CE64_Prim *D_800A31C4;
extern volatile s32 D_800A31F4;
extern u8 *D_800A3304;
extern s16 D_800A3334;
extern s16 D_800A33AC;
extern s16 D_800A33C4;
extern s16 D_800A33F4;
extern s16 D_800A3414;
extern s16 D_800A3454;
extern s16 D_800A34C4;
extern s16 D_800A3514;
extern Vec3s *D_800A3534;
extern u32 D_800A80E8[];
extern u32 D_800B5D10[];
extern s16 D_801C0B44[];
extern s16 D_801C1EE0;
extern s16 D_801C1EE2;
extern s16 D_801C1EEC;
extern s16 D_801C1EEE;
extern struct {
    s16 count[3];
    s16 size[3];
    s16 total;
    s16 unk8;
    s32 left;
} D_801D20B4;
extern void *D_801F7D24;
extern struct Task *D_801F7D6C;

s32 randRange(s32 n);
void func_8001EA74(void);
void func_8001ED6C(void);
void flipFrame(void);
void openVblankEvent(void);
void closeVblankEvent(void);
void *func_8001FE84(s32 size);
int func_800201A0(void);
void resumeCdAudio(void);
void pauseCdAudio(void);
s32 playCdTrack(s16 track);
void func_80020468(void);
void flushICache(void);
void func_8002076C(void);
void func_800207DC(void);
void func_80020D60(void);
void func_80020F08(void);
int CdControlB(unsigned char com, unsigned char *param, unsigned char *result);

#endif /* DH1_MAIN_H */
