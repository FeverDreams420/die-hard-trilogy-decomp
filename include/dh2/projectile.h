#ifndef DH2_PROJECTILE_H
#define DH2_PROJECTILE_H

#include "psyq/libgte.h"
#include "task.h"

/* Data of the task enemyMissileTask: an object flying at the camera. It is
 * spawned by createEnemyMissile at `pos` and covers the way to gCameraPos in
 * `unk40` steps of (unk56, unk58, unk5A), with an arc on top (height `unk44`,
 * vertical speed `unk228`). The first part has the layout getModelBox
 * expects. */
typedef struct {
    SVECTOR pos;
    u8 pad8[8];
    s8 unk10;
    u8 pad11[2];
    u8 type;
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 unk1A;
    u8 pad1C[0x18];
    SVECTOR rot;
    s16 unk3C;
    u8 unk3E;
    u8 unk3F;
    s32 unk40;
    s16 unk44;
    u8 pad46[0x10];
    s16 unk56;
    s16 unk58;
    s16 unk5A;
    u8 pad5C[2];
    s16 unk5E;
    s16 unk60;
    u8 pad62[0x19E];
    struct Task *unk200;
    s32 unk204;
    u8 pad208[0x18];
    s16 unk220;
    u8 pad222[2];
    s16 unk224;
    u8 pad226[2];
    s16 unk228;
    s16 unk22A;
    u8 pad22C[0x18];
    s16 unk244;
    u8 pad246[0x3B];
    u8 unk281;
    u8 pad282[6];
    u8 unk288;
    u8 pad289[5];
    s16 unk28E;
    u8 pad290[0xC];
    s16 unk29C;
} Unk80059118;

#endif /* DH2_PROJECTILE_H */
