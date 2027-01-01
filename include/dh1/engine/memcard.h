#ifndef DH1_ENGINE_MEMCARD_H
#define DH1_ENGINE_MEMCARD_H

/* Memory card (src/dh1/engine/memcard.c). */

#include "common.h"
#include "dh1/menu.h"
#include "dh1/state.h"

typedef struct {
    char d[32];
} McClut;

typedef struct {
    char d[128];
} McIcon;

typedef struct {
    char d[64];
} McTitle;

typedef struct {
    u8 id0;
    u8 id1;
    u8 type;
    u8 blocks;
    McTitle title;
    u8 pad44[0x1C];
    McClut clut;
    McIcon icon[3];
} McHeader;

typedef struct {
    s32 size;
    u8 sum[0xFC];
} McData;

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
extern char gSaveTitle[];
extern MenuPage gFormatCardMenu;
extern MenuPage gChooseCardMenu;
extern MenuPage gSavedMenu;
extern MenuPage gSaveFailedMenu;
extern MenuPage gFormatFailedMenu;
extern MenuPage gCardFormattedMenu;
extern MenuPage gCardUnformattedMenu;
extern MenuPage gOverwriteMenu;
extern long gCardEventEnd;
extern long gCardEventError;
extern long gCardEventTimeout;
extern long gCardEventNew;
extern long gCardHwEventEnd;
extern long gCardHwEventError;
extern long gCardHwEventTimeout;
extern long gCardHwEventNew;
extern s16 gCardSlot;
extern char gCardFileName[];
extern struct Player gPlayerSave;
extern u16 gSaveFloorHostages;
extern u16 gSaveFloorFreed;
extern u16 gSaveHostagesSeen;
extern u16 gSaveHostagesFreed;
extern u16 gSaveAmmo;
extern McHeader gCardHeader;
extern McData gCardData;
extern McClut gSaveClut;
extern McIcon gSaveIcon0;
extern McIcon gSaveIcon1;
extern McIcon gSaveIcon2;

void loadPlayerSave(void);
void updatePlayerSave(void);
void storePlayerSave(void);

#endif /* DH1_ENGINE_MEMCARD_H */
