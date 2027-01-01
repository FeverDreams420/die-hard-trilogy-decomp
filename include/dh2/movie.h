#ifndef DH2_MOVIE_H
#define DH2_MOVIE_H

/* Movie playback: declared here for other files (src/dh2/movie.c). */

#include "common.h"

u8 *skipToDigit(u8 *s);
char *getText(char *);
void stopMovie(void);

#endif /* DH2_MOVIE_H */
