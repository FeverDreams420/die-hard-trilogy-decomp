#ifndef DH2_ENGINE_MEMCARD_H
#define DH2_ENGINE_MEMCARD_H

/* Memory card (src/dh2/engine/memcard.c). */

#include "common.h"
#include "dh2/game_types.h"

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

extern u8 gPlayerSave[];
extern u8 gProgressHealth;
extern u8 gProgressLevel;
extern s16 gProgressScoreLo;
extern s16 gProgressScoreHi;
extern long gCardEventEnd;
extern long gCardEventError;
extern long gCardEventTimeout;
extern long gCardEventNew;
extern char gCardFileName[];
extern McHeader gCardHeader;
extern McData gCardData;
extern McTitle gCardTitle;
extern McClut gSaveClut;
extern McIcon gSaveIcon0;
extern McIcon gSaveIcon1;
extern McIcon gSaveIcon2;
extern s16 gCardSlot;
extern MenuPage gSavedMenu;
extern MenuPage gChooseCardMenu;
extern MenuPage gCardUnformattedMenu;
extern MenuPage gOverwriteMenu;
extern MenuPage gSaveFailedMenu;
extern MenuPage gFormatFailedMenu;
extern MenuPage gFormatMenu;
extern MenuPage gFormattedMenu;
extern long gCardHwEventEnd;
extern long gCardHwEventError;
extern long gCardHwEventTimeout;
extern long gCardHwEventNew;

void storeProgress(void);
void saveGame(s32, s16);
s32 formatCard(MenuState *, s32);

#endif /* DH2_ENGINE_MEMCARD_H */
