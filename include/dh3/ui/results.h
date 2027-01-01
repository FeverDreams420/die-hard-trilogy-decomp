#ifndef DH3_UI_RESULTS_H
#define DH3_UI_RESULTS_H

/* Level results (src/dh3/ui/results.c). */

#include "common.h"
#include "psyq/libgte.h"
#include "dh3/game_types.h"

extern void drawSkipHelp(void);
void fadeInInitTask(void);
void setVoicePos();
void playScrapeSound(Car *obj, s16 side);
void playSoundAround();
void resultsRowTask();
void drawWhiteFade(u8 shade);
void wipeTask(void);

#endif /* DH3_UI_RESULTS_H */
