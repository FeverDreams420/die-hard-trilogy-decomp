#ifndef DH1_STATE_H
#define DH1_STATE_H

/* Player and game state records of DH1. */

#include "common.h"

/* One player's saved games. The three games keep their progress side by side. */
struct Player {
    u8 pad0[3];
    u8 lives;
    u8 level;
    u8 padConfig;
    u8 weapon;
    u8 armour;
    u16 scoreLow;
    u16 scoreHigh;
    u8 percent2;
    u8 padD[9];
    u8 percent3;
    u8 pad17[9];
    u8 scores[0x274];
    u16 hostagesSeen;
    u16 hostagesFreed;
    u16 ammo;
    u8 pad29A[0x56];
};

typedef struct {
    struct Player players[8];
    s16 currentPlayer;
    u8 pad1782[0x2];
    s16 musicVolume;
    s16 soundVolume;
    s16 gore;
    s16 usRelease; /* picks the name of the save file */
    s16 mono;
    s16 attractMode;
} SaveData;

typedef struct {
    s16 aimMarkers;
    s16 fat; /* wide limbs and slow falls */
    s16 spinBodies;
    s16 voicePitch;
    s16 weapon;
    s16 grenades;
    s16 noisyObjects;
    s16 altPad;
} Cheats;

typedef struct {
    s16 armour;
    s16 pulse;
    s16 pulseStep;
    s16 lives;
    s16 weapon;
    s16 ammo;
    s16 health;
    s16 lifeLostBlink;
    s16 grenades[3];
} PlayerStatus;

typedef struct {
    s16 count;
    s16 idx;
    s16 unk4; /* only written */
    s16 log[5][2];
} History;

typedef struct {
    s32 score;
    s32 pendingScore;
    s16 healthLost[4];
    History history;
    u8 pad2A[4];
    PlayerStatus status;
} GameState;

typedef struct {
    s16 unk0; /* only written */
    s16 timer;
} ExtraLifeText;

typedef struct {
    u16 progress;
    char name[6];
    char *desc;
} LevelInfo;

#endif /* DH1_STATE_H */
