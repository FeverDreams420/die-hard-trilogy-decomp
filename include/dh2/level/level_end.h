#ifndef DH2_LEVEL_LEVEL_END_H
#define DH2_LEVEL_LEVEL_END_H

/* Level loading and leaving (src/dh2/level/level_end.c). */

#include "common.h"

extern s32 *gMovieImage;
extern s32 gScreenSum;
extern s32 gTitleTimer;

void setCdVolumeFull(void);
void resetForMovie(void);
void startTitleMovie(void);
void startLoseMovie(void);
void startWinMovie(void);
void titleTask(void);
void loseMovieTask(void);
void winMovieTask(void);

#endif /* DH2_LEVEL_LEVEL_END_H */
