#ifndef DH3_LEVEL_LEVEL_END_H
#define DH3_LEVEL_LEVEL_END_H

/* Level loading and leaving (src/dh3/level/level_end.c). */

#include "common.h"

extern s32 gScreenSum;
extern s16 gDiceTarget;

void setCdVolumeFull(void);
void resetForMovie(void);
void startTitleMovie(void);
void startLoseMovie(void);
void startWinMovie(void);
void titleTask(void);
void loseMovieTask(void);
void winMovieTask(void);
void hangingDiceInitTask(void);

#endif /* DH3_LEVEL_LEVEL_END_H */
