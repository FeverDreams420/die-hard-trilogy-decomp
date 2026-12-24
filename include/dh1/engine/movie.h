#ifndef DH1_ENGINE_MOVIE_H
#define DH1_ENGINE_MOVIE_H

/* Movie playback (src/dh1/engine/movie.c). */

#include "common.h"

extern void *gMovieSavedLoadPtr;
extern s16 gMovieDone;
extern s16 gMoviePlaying;

void playMovie(s16 id, s16 unk6E);
void stopMovie(void);

#endif /* DH1_ENGINE_MOVIE_H */
