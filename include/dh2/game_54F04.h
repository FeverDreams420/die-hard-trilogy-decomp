#ifndef DH2_GAME_54F04_H
#define DH2_GAME_54F04_H

/* Shared by src/dh2/game_54F04.c. */

#include "common.h"
#include "psyq/libgte.h"
#include "dh2/game_types.h"

extern WeaponKind gWeaponKinds[];
extern u8 gShardVerts[4][4];
extern void *gGrenadeModel;
extern s32 gGrenadeDist;
extern char *gWeaponTexts[];
extern char *gPickupTexts[];
extern DVECTOR gFlatVerts[][5];

void damageFacesNear(FaceDamage *obj, s32 a, s32 b);
s32 drawTrail();

#endif /* DH2_GAME_54F04_H */
