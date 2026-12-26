#ifndef DH2_UNK_801F7548_H
#define DH2_UNK_801F7548_H

#include "psyq/libgte.h"
#include "task.h"

typedef struct {
    s16 posX, posY, posZ, unk6, unk8, unkA;
} Unk80048D40_Ent;

/* First part of the data of the tasks in unk17C. */
typedef struct {
    SVECTOR pos;
    u8 pad8[8];
    u8 hit;
    u8 damage;
    u8 hitType;
    u8 pad13[9];
    s16 screenX;
    s16 screenY;
    s16 screenZ;
    u8 pad22[0x266];
    u8 unk288;
} Unk80047968;

/* Data of the task gTaskPtrs[2] (initPlayer, size 0x3B4). unk3C/unk5C and
 * unk17C/unk1DC are lists of tasks with their ids, with unk38 and unk36 as
 * their counts; unk2CA is the count of unk2CC and unk35C. unk8C is the screen box and
 * unk14C the distance of each task in unk17C. */
typedef struct {
    u8 pad0[0x10];
    SVECTOR aimDir;
    u8 pad18[4];
    s32 cursorFx;
    s32 cursorFy;
    u8 pad24[0xE];
    s16 unk32;
    s16 projDist;
    u16 targetCount;
    s16 markCount;
    u8 pad3A[2];
    struct Task *marks[8];
    s32 markIds[8];
    u8 pad7C[0x10];
    s16 targetBoxes[24][4];
    s16 targetDepths[24];
    struct Task *targets[24];
    s32 targetIds[24];
    Unk80047968 *target;
    void *targetFace;
    void *wallFace;
    Unk80047968 *target2;
    u8 pad24C[2];
    s16 shakeX;
    s16 shakeY;
    s16 shakeZ;
    s16 shakeVelX;
    s16 shakeVelY;
    s16 shakeVelZ;
    u8 pad25A[2];
    u8 heartOn[5];
    u8 heartAngle[5];
    s16 losingHeart;
    s16 hurt;
    u8 pad26A[0x60];
    s16 blastCount;
    Unk80048D40_Ent blasts[12];
    u8 blastModes[12];
    s16 grenadesOut;
    s16 rocketsOut;
    u8 pad36C[0xC];
    DVECTOR unk378;
    u8 pad37C[0xE];
    s16 onTarget;
    u8 pad38C[4];
    s16 viewX;
    s16 viewY;
    u8 pad394[8];
    s16 gunWait[4];
    struct Task *targetTask;
    struct Task *target2Task;
    u8 pad3AC[2];
    s16 gunPressed[3];
} Unk801F7548;

#endif /* DH2_UNK_801F7548_H */
