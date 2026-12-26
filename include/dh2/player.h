#ifndef DH2_PLAYER_H
#define DH2_PLAYER_H

#include "psyq/libgte.h"
#include "task.h"
#include "dh2/game_types.h"

typedef struct {
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
} TargetBox;

typedef struct {
    s16 posX, posY, posZ, unk6, unk8, unkA;
} BlastEntry;

/* Data of the task gTaskPtrs[2] (initPlayer, size 0x3B4). marks/markIds and
 * targets/targetIds are lists of tasks with their ids, with markCount and
 * targetCount as their counts; blastCount is the count of blasts and
 * blastModes. targetBoxes is the screen box and targetDepths the distance of
 * each task in targets. */
typedef struct {
    s16 posX;
    s16 posY;
    s16 posZ;
    u8 pad6[2];
    SVECTOR aimRot;
    SVECTOR aimDir;
    s16 cursorX;
    s16 cursorY;
    s32 cursorFx;
    s32 cursorFy;
    u8 pad24[0xE];
    s16 unk32;
    s16 projDist;
    s16 targetCount;
    s16 markCount;
    struct Task *marks[8];
    s32 markIds[8];
    u8 pad7C[0x10];
    TargetBox targetBoxes[24];
    s16 targetDepths[24];
    struct Task *targets[24];
    s32 targetIds[24];
    Actor *target;
    void *targetFace;
    void *wallFace;
    Actor *target2;
    u8 pad24C[2];
    s16 shakeX;
    s16 shakeY;
    s16 shakeZ;
    s16 shakeVelX;
    s16 shakeVelY;
    s16 shakeVelZ;
    s16 unk25A;
    u8 heartOn[5];
    u8 heartAngle[5];
    s16 losingHeart;
    s16 hurt;
    u8 pad26A[0x60];
    s16 blastCount;
    BlastEntry blasts[12];
    u8 blastModes[12];
    s16 grenadesOut;
    s16 rocketsOut;
    s16 aimX;
    s16 aimY;
    s16 prevAimX;
    s16 prevAimY;
    s16 lastCrosshairX;
    s16 lastCrosshairY;
    DVECTOR crosshair;
    s16 unk37C;
    s16 unk37E;
    u8 pad380[2];
    u16 shieldTimer;
    s32 messageY;
    s16 reloadZoom;
    s16 onTarget;
    u16 shieldOn;
    u8 pad38E[2];
    s16 viewX;
    s16 viewY;
    s16 gunX;
    s16 gunY;
    DVECTOR aimScreen;
    s16 gunWait[4];
    struct Task *targetTask;
    struct Task *target2Task;
    s16 fireDelay;
    s16 gunPressed[3];
} Player;

#endif /* DH2_PLAYER_H */
