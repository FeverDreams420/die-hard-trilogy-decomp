#ifndef DH1_ENGINE_MEMCARD_H
#define DH1_ENGINE_MEMCARD_H

/* Memory card (src/dh1/engine/memcard.c). */

#include "common.h"

extern char gExtraLifeText[];
extern s16 gCardOverwrite;

void loadPlayerSave(void);
void updatePlayerSave(void);
void storePlayerSave(void);

#endif /* DH1_ENGINE_MEMCARD_H */
