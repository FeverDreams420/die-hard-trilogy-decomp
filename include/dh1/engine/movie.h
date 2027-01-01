#ifndef DH1_ENGINE_MOVIE_H
#define DH1_ENGINE_MOVIE_H

/* Movie playback (src/dh1/engine/movie.c). */

#include "common.h"
#include "psyq/libgpu.h"

typedef struct {
    RECT rect[2];
    s16 file;
    u8 pad12[6];
    u32 start;
    u32 end;
    s16 mode;
} MovieInfo;

extern void *gMovieSavedLoadPtr;
extern s16 gMovieDone;
extern s16 gMoviePlaying;
extern struct Task *gMovieTask;
extern MovieInfo gMovies[];

void playMovie(s16 id, s16 unusedArg);
void stopMovie(void);

#endif /* DH1_ENGINE_MOVIE_H */
