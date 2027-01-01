#ifndef DH3_MOVIE_H
#define DH3_MOVIE_H

/* Movie playback (src/dh3/movie.c). */

#include "common.h"

void stopMovie(void);
char *getText(char *);
u8 *skipToDigit(u8 *s);

#endif /* DH3_MOVIE_H */
