#ifndef DH3_MOVIE_H
#define DH3_MOVIE_H

/* Movie playback (src/dh3/movie.c). */

#include "common.h"
#include "psyq/libgpu.h"

typedef struct {
    RECT rect[2];
    s16 file;
    u8 pad12[6];
    u32 start;
    u32 end;
    s16 mode;
} MovieSource;

typedef struct {
    u32 *vlcbuf[2];
    u32 *imgbuf[2];
    u32 *ring;
    u8 loc[4];
    RECT rect[2];
    RECT slice;
    s32 vlcIndex;
    s32 rectIndex;
    s32 frameDone;
    s32 firstFrame;
    s32 streamMode;
    s32 frames;
    s32 size;
    s32 ended;
    s32 firstSlice;
    s32 started;
    s32 width;
    s32 height;
    s32 mode;
    MovieSource *info;
    u8 pad68[4];
    s16 decoding;
    s16 unusedArg;
    s16 frame;
    u16 sectors;
    s16 imgIndex;
} MovieState;

typedef struct {
    s16 x, y;
    s32 pad;
} VlcBuffer;

typedef struct {
    u8 pad0[0x18];
    VlcBuffer rect[2];
    s16 sliceX;
    s16 sliceY;
    u8 pad2C[8];
    s32 rectIndex;
    s32 frameDone;
    u8 pad3C[0x10];
    s32 ended;
} MovieSlice;

typedef struct {
    u8 pad[0x1C];
    MovieSlice *unk1C;
} MovieTask;

extern MovieTask *gMovieTask;
extern s16 gMovieDone;
extern u32 *gMovieImage;
extern u32 *gMovieImageSum;
extern s16 gUnusedMovie;

void stopMovie(void);
char *getText(char *);
u8 *skipToDigit(u8 *s);
s16 startMovieCd(MovieState *movie);
void LoadImage(RECT *rect, u32 *p);
s32 decodeMovieFrame(MovieState *dec);
void waitMovieFrame(void);

#endif /* DH3_MOVIE_H */
