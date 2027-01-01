#ifndef DH2_GAME_46C30_H
#define DH2_GAME_46C30_H

/* Shared by src/dh2/game_46C30.c. */

#include "common.h"
#include "psyq/libgte.h"
#include "dh2/game_types.h"

typedef struct {
    u8 pad0[0x10];
    u16 tile;
    u16 code;
} DamageCell;

typedef struct {
    u8 pad0[2];
    u16 cur;
    u8 pad4[2];
    u16 base;
} DamageAnim;

void drawLockMarker(SVECTOR *pos, s16 a, s16 b, s16 c, s32 d);
void addBlastAt(void *p, s32 a, s32 b, s32 c, s32 d);
void reloadWeapon(WeaponSlot *p);
void resetWeapons(void);
void initPlayer(void);
void setAnimStep(Actor *p, s16 i);
void moveActor();
s32 takeHit(void);
void playDeathSound(Actor *p);
void dropModel(SVECTOR *pos, s16 id);
void updateModelBox(void *o);
s32 checkAlert(void);
s32 createActor(SpawnPoint *o, s32 a, s32 b, s32 c, s32 i);
void addTarget(void);

/* A word in engine/system.c (engine/task_count.h). */
extern s16 gTaskCount;
extern u16 gHeartFrames[];
extern s32 gZoomTarget;
extern void *gTempActor;
extern s16 gZoomSpeed;
extern void *gLockMeshes[];
extern u8 gLockGreen[];
extern u8 gLockGreenDark[];
extern u16 gDamageCellCount;
extern u16 gDamageAnimCount;
extern DamageCell *gDamageCells;
extern DamageAnim *gDamageAnims;
extern s16 gJustFired;
extern s32 gCrosshairDotMesh;
extern s16 gPad2Type;
extern s16 gRocketDelay;
extern s16 gMouseFiredRocket;
extern s16 gGunAim[2];
extern s16 gCrosshairPos[];
extern SVECTOR gAimForward;
extern s16 gAlertTimer;
extern s16 gUnusedPlayer1;
extern u8 gLevelHasMotes[];
extern SVECTOR gHitQuad[4];
extern u16 gHitTex;
extern DVECTOR gNeighbourCells[];
extern void *gAttachedMesh;
extern void *gAttachedModel;
extern u16 gRouteRandom;

#endif /* DH2_GAME_46C30_H */
