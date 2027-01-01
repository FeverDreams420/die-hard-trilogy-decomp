#ifndef DH1_OBJECT_WEAPON_H
#define DH1_OBJECT_WEAPON_H

/* Weapon pickups and the player's weapon display (src/dh1/object/weapon.c). */

#include "common.h"

typedef struct {
    s16 model;
    s16 score;
} ItemType;

extern ItemType gItemTypes[];
extern s16 gWeaponHudModels[];
extern s16 gWeaponHudSizes[];
extern s16 gItemSerial;
extern void *gItemsTask;
extern void *gHudModelsTask;
extern u16 gSound52Pitch;

void createItemList(void);
void setHudModel(s16 id, s16 flag);
void createHudModels(void);
void addHealth();

#endif /* DH1_OBJECT_WEAPON_H */
