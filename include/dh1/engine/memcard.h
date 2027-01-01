#ifndef DH1_ENGINE_MEMCARD_H
#define DH1_ENGINE_MEMCARD_H

/* Memory card (src/dh1/engine/memcard.c). */

#include "common.h"

extern char gExtraLifeText[];
extern s16 gCardOverwrite;
extern char gBallroomText[];
extern char gBonus1Text[];
extern char gBonus2Text[];
extern char gBonus3Text[];
extern char gBonus4Text[];
extern char gBonus5Text[];
extern char gComputers1Text[];
extern char gComputers2Text[];
extern char gComputers3Text[];
extern char gConstruction1Text[];
extern char gConstruction2Text[];
extern char gConstruction3Text[];
extern char gExecutive1Text[];
extern char gExecutive2Text[];
extern char gGarageText[];
extern char gMaintenance1Text[];
extern char gMaintenance2Text[];
extern char gMaintenance3Text[];
extern char gOffice1Text[];
extern char gOffice2Text[];
extern char gOffice3Text[];
extern char gOffice4Text[];
extern char gReceptionText[];
extern char gSecretText[];
extern char gVaultText[];

void loadPlayerSave(void);
void updatePlayerSave(void);
void storePlayerSave(void);

#endif /* DH1_ENGINE_MEMCARD_H */
