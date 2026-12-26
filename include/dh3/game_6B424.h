#ifndef DH3_GAME_6B424_H
#define DH3_GAME_6B424_H

/* Shared by src/dh3/game_6B424.c. */

#include "common.h"
#include "task.h"

void func_8006B42C(void);
void func_8006B444(void);
void func_8006B44C(void);
void func_8006B454(void);
void func_8006B464(void);
void func_8006B46C(void);
void getModelSize(s16 id, s32 *box);
void createFlameTrail(struct Task *t, s32 flag);
void createSkidMarks(struct Task *t, s32 flag);
void createBloodTracks(struct Task *parent, s32 arg1);
void createWindscreenBlood(void);

#endif /* DH3_GAME_6B424_H */
