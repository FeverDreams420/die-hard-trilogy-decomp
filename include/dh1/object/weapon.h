#ifndef DH1_OBJECT_WEAPON_H
#define DH1_OBJECT_WEAPON_H

/* Weapon pickups and the player's weapon display (src/dh1/object/weapon.c). */

#include "common.h"

void createItemList(void);
void setHudModel(s16 id, s16 flag);
void createHudModels(void);
void addHealth();

#endif /* DH1_OBJECT_WEAPON_H */
