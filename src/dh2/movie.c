#include "common.h"
#include "psyq/libcd.h"
#include "psyq/libetc.h"
#include "psyq/libgpu.h"
#include "psyq/libpress.h"
#include "psyq/libspu.h"
#include "psyq/stdio.h"
#include "task.h"
#include "dh2/dh2.h"
#include "dh2/movie.h"
#include "dh2/engine/exe_load.h"

typedef struct {
    RECT rect[2];
    s16 file;
    u8 pad12[6];
    u32 start;
    u32 end;
    s16 mode;
} MovieSource;

MovieSource gMovieSources[] = {
    {{{0, 0, 320, 240}, {320, 0, 320, 240}}, 70, {0}, 0, 165, 0},
    {{{0, 0, 320, 240}, {320, 0, 320, 240}}, 71, {0}, 0, 184, 0},
    {{{0, 0, 320, 240}, {320, 0, 320, 240}}, 75, {0}, 0, 200, 0},
    {{{0, 0, 320, 240}, {320, 0, 320, 240}}, 76, {0}, 0, 400, 0},
    {{{0, 0, 320, 240}, {320, 0, 320, 240}}, 77, {0}, 0, 260, 0},
    {{{0, 0, 320, 240}, {320, 0, 320, 240}}, 78, {0}, 0, 350, 0},
    {{{0, 0, 320, 240}, {320, 0, 320, 240}}, 80, {0}, 0, 240, 0},
    {{{0, 0, 320, 240}, {320, 0, 320, 240}}, 79, {0}, 0, 270, 0},
};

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

extern void stopMovie(void);
extern s16 gMovieCdState;

s16 startMovieCd(MovieState *movie) {
    s16 fail = -1;
    s16 i = 59;

    do {
        if (CdControl(0x15, movie->loc, 0) != 0) {
            fail = 0;
            break;
        }
    } while (i--);

    if (fail) {
        resetCdDrive();
        i = 59;
        do {
            if (CdControl(0x15, movie->loc, 0) != 0) {
                fail = 0;
                break;
            }
        } while (i--);
        if (fail) {
            gMovieCdState = -1;
            goto fail;
        }
    }

    fail = -1;
    i = 59;
    do {
        if (CdRead2(0x1C0) != 0) {
            fail = 0;
            break;
        }
    } while (i--);

    if (fail) {
    fail:
        stopMovie();
        resetCdDrive();
        return 0;
    }
    return -1;
}

extern s16 startMovieCd(MovieState *movie);

s16 startMovieStream(void (*outFunc)(), void (*endFunc)(), MovieState *movie) {
    movie->ended = 0;
    CdReadCallback(0);
    DecDCTReset(0);
    DecDCToutCallback(outFunc);
    StSetRing(movie->ring, 0x23);
    StSetStream(movie->info->mode, movie->info->start, movie->info->end, 0, endFunc);
    return startMovieCd(movie);
}

typedef struct {
    u8 pad[0xF0];
    s16 bufIndex;
} MovieStart;

extern struct {
    u8 pad[0x1C];
    MovieStart *unk1C;
} *gFrameTask;

void initMovieRects(MovieState *movie) {
    MovieSource *info = movie->info;
    MovieStart *p = gFrameTask->unk1C;

    movie->streamMode = info->mode;
    movie->vlcIndex = p->bufIndex;
    movie->rectIndex = p->bufIndex;
    movie->imgIndex = 0;
    movie->frameDone = 0;
    movie->firstFrame = -1;
    movie->rect[0].x = info->rect[0].x;
    movie->rect[0].y = info->rect[0].y;
    movie->rect[0].w = info->rect[0].w;
    movie->rect[0].h = info->rect[0].h;
    movie->rect[1].x = info->rect[1].x;
    movie->rect[1].y = info->rect[1].y;
    movie->rect[1].w = info->rect[1].w;
    movie->rect[1].h = info->rect[1].h;
    if (movie->rectIndex == 0) {
        movie->slice.x = info->rect[0].x;
        movie->slice.y = info->rect[0].y;
        movie->slice.w = 16;
        movie->slice.h = info->rect[0].h;
    } else {
        movie->slice.x = info->rect[1].x;
        movie->slice.y = info->rect[1].y;
        movie->slice.w = 16;
        movie->slice.h = info->rect[1].h;
    }
}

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

extern struct {
    u8 pad[0x1C];
    MovieSlice *unk1C;
} *gMovieTask;

extern void LoadImage(RECT *rect, u32 *p);

void movieSliceDone(void) {
    MovieState *movie = (MovieState *)gMovieTask->unk1C;
    int rem;

    LoadImage(&movie->slice, movie->imgbuf[movie->imgIndex]);
    movie->imgIndex = !movie->imgIndex;
    rem = movie->rect[movie->rectIndex].w % 16;
    if (movie->firstSlice && rem) {
        movie->slice.x += rem;
        movie->firstSlice = 0;
    } else {
        movie->slice.x += 16;
    }
    if (movie->slice.x < movie->rect[movie->rectIndex].x + movie->rect[movie->rectIndex].w) {
        DecDCTout(movie->imgbuf[movie->imgIndex], ((movie->slice.w - 1) / 16 + 1) * (((movie->slice.h - 1) / 16 + 1) << 8) >> 1);
    } else {
        movie->frameDone = 1;
        movie->firstSlice = 1;
        movie->rectIndex = !movie->rectIndex;
        movie->slice.x = movie->rect[movie->rectIndex].x;
        movie->slice.y = 31;
    }
}

typedef struct {
    u16 id;
    u16 type;
    u16 secCount;
    u16 nSectors;
    u32 frameCount;
    u32 frameSize;
    u16 width;
    u16 height;
    u32 headm;
    u32 headv;
} StHEADER;

extern s16 gMovieDone;

u32 *nextMovieFrame(MovieState *dec) {
    RECT rect;
    u32 *addr;
    StHEADER *sector;
    s32 cnt = 60000;

    while (StGetNext(&addr, (u32 **)&sector)) {
        if (--cnt == 0) {
            return NULL;
        }
    }
    dec->sectors++;
    if (addr[0] != sector->headm || addr[1] != sector->headv) {
        StFreeRing(addr);
        return NULL;
    }
    if (!dec->started) {
        dec->frames = dec->size / 2048;
        dec->frames = dec->frames / sector->nSectors;
        dec->started = 1;
    }
    if (sector->frameCount >= dec->info->end || sector->frameCount < dec->frame) {
        dec->ended = 1;
    }
    if (sector->frameCount >= dec->info->end - 20) {
        gMovieDone = -1;
    }
    dec->frame = sector->frameCount;
    if (dec->width != sector->width || dec->height != sector->height) {
        dec->width = sector->width;
        dec->height = sector->height;
    }
    dec->rect[0].w = dec->rect[1].w = dec->width;
    dec->rect[0].h = dec->rect[1].h = dec->height;
    dec->slice.h = dec->height;
    return addr;
}

u32 *nextMovieFrame(MovieState *dec);

s32 decodeMovieFrame(MovieState *dec) {
    u32 *frame;
    s32 tries;

    for (tries = 100; tries != 0;) {
        frame = nextMovieFrame(dec);
        tries--;
        if (frame != NULL) {
            dec->vlcIndex ^= 1;
            DecDCTvlc(frame, dec->vlcbuf[dec->vlcIndex]);
            StFreeRing(frame);
            return 0;
        }
    }
    return -1;
}

void waitMovieFrame(void) {
    MovieSlice *p = gMovieTask->unk1C;
    volatile s32 timeout = 60000;

    while (p->frameDone == 0) {
        if (--timeout == 0) {
            p->frameDone = 1;
            p->rectIndex = !p->rectIndex;
            p->sliceX = p->rect[p->rectIndex].x;
            p->sliceY = p->rect[p->rectIndex].y;
        }
    }
    p->frameDone = 0;
}

s32 movieEnded(void) {
    gMovieTask->unk1C->ended = -1;
    return 0;
}

#define MOVIE_WAIT 0 /* debug: wait for the decoder after setting ended */

typedef struct {
    u8 loc[4];
    s32 size;
    u8 pad8[0x10];
} MovieFile;

extern MovieFile *gCdFiles;
extern u32 *gMovieImage;
extern u32 *gMovieImageSum;
extern s16 gUnusedMovie;
extern s16 gMoviePlaying;
extern s16 gMovieFramesLeft;
extern u32 *sumWords(u32 *a, s32 b);
extern struct Task *createTask(void (*fn)(), s16 flags, s16 size);
extern s32 decodeMovieFrame(MovieState *dec);
void stopMovie(void);
void movieTask(void);

void playMovie(s16 id, u32 *image) {
    RECT rect = {640, 0, 320, 256};
    u8 unused[0x20];
    MovieState *movie;
    s16 i;

    gMovieCdState = 0;
    movie = (MovieState *)createTask(movieTask, 1, 0x84);
    if (movie == NULL) {
        return;
    }
    VSync(0);
    VSync(0);
    gMovieTask = (void *)movie;
    movie = (MovieState *)((struct Task *)movie)->vals;
    gMovieFramesLeft = 0;
    if (image != NULL) {
        gMovieImage = image;
        gMovieImageSum = sumWords(image, 0x28000);
        LoadImage(&rect, image);
        DrawSync(0);
    }
    movie->info = &gMovieSources[id];
    movie->firstSlice = 1;
    movie->started = 0;
    movie->width = 0;
    movie->height = 0;
    gUnusedMovie = -1;
    image = gMovieImage;
    movie->loc[0] = gCdFiles[movie->info->file].loc[0];
    movie->loc[1] = gCdFiles[movie->info->file].loc[1];
    movie->loc[2] = gCdFiles[movie->info->file].loc[2];
    movie->size = gCdFiles[movie->info->file].size;
    for (i = 0; i < 2; i++) {
        movie->vlcbuf[i] = image;
        image += 0x9400 / 4;
        movie->imgbuf[i] = image;
        image = (u32 *)((u8 *)image + (movie->info->rect[0].h << 5));
    }
    movie->ring = image;
    initMovieRects(movie);
    movie->mode = movie->info->mode != 0;
    if (MOVIE_WAIT) {
        while (movie->ended) {
        }
    }
    movie->mode = 0;
    movie->decoding = 0;
    if (startMovieStream(movieSliceDone, movieEnded, movie) == 0) {
        gMovieCdState = -1;
        gMoviePlaying = 0;
        stopMovie();
        return;
    }
    movie->frame = 0;
    movie->sectors = 0;
    if (decodeMovieFrame(movie) == -1) {
        gMoviePlaying = 0;
        gMovieCdState = -1;
        stopMovie();
        return;
    }
    gMoviePlaying = -1;
    gMovieDone = 0;
}

void stopMovie(void) {
    u8 param[4];

    DecDCTReset(0);
    param[0] = 0x80;
    CdControlB(0xE, param, 0);
    DecDCToutCallback(0);
    CdDataCallback(0);
    CdReadyCallback(0);
    CdControlB(9, 0, 0);
}

extern s16 gMovieFramesLeft;
extern s32 decodeMovieFrame(MovieState *dec);
extern void waitMovieFrame(void);

extern s16 gMoviePlaying;

void movieTask(void) {
    MovieState *movie = (MovieState *)gCurTask->vals;
    RECT rect = {640, 0, 320, 256};
    u8 param[8];
    s16 ok;

    if (gMoviePlaying != 0) {
        ok = -1;
        gMoviePlaying = ok;
        if (gMovieFramesLeft != 0) {
            ok = --gMovieFramesLeft != 0 ? -1 : 0;
        }
        if (movie->ended == 0 && ok) {
            DecDCTin(movie->vlcbuf[movie->vlcIndex], movie->mode);
            DecDCTout(movie->imgbuf[movie->imgIndex], ((movie->slice.w - 1) / 16 + 1) * (((movie->slice.h - 1) / 16 + 1) << 8) >> 1);
            if (decodeMovieFrame(movie) == -1) {
                stopMovie();
                resetCdDrive();
            } else {
                waitMovieFrame();
                movie->firstFrame = 0;
                return;
            }
        } else {
            DecDCTReset(0);
            param[0] = 0x80;
            CdControlB(0xE, param, 0);
            DecDCToutCallback(0);
            CdDataCallback(0);
            CdReadyCallback(0);
            CdControlB(9, 0, 0);
        }
        gMoviePlaying = 0;
    }
    removeCurrentTask();
}

u8 *skipToDigit(u8 *s) {
    if ((u32)(*s - '0') >= 10) {
        return skipToDigit(s + 1);
    }
    return s;
}

u8 *skipToNumber(u8 *s) {
    for (;;) {
        if ((u32)(*s - '0') < 10 && s[-1] == ' ') {
            return s;
        }
        s++;
    }
}

char *getText(char *arg0) {
    return arg0;
}
