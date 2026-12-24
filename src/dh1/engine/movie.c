#include "common.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "psyq/libpress.h"
#include "dh1/cd.h"
#include "dh1/psyq.h"
#include "dh1/state.h"
#include "dh1/actor/enemy.h"
#include "dh1/engine/movie.h"
#include "dh1/engine/sound.h"
#include "dh1/engine/task.h"
#include "dh1/gfx/camera.h"
#include "dh1/level/level_flow.h"
#include "dh1/level/level_load.h"
#include "dh1/main.h"
#include "dh1/ui/menu.h"
#include "dh1/ui/title.h"

extern RECT D_800A2B0C;
void func_80052C14(void);

INCLUDE_DATA("asm/dh1/nonmatchings/engine/movie", D_80080E88);

typedef struct {
    RECT rect[2];
    s16 file;
    u8 pad12[6];
    u32 start;
    u32 end;
    s16 mode;
} MovieInfo;

typedef struct {
    u32 *vlcBuf[2];
    u32 *imgBuf[2];
    u32 *ring;
    u8 loc[4];
    RECT rect[2];
    RECT slice; /* the strip being decoded */
    s32 vlcIndex;
    s32 rectIndex;
    s32 frameDone;
    s32 unk3C; /* only written */
    s32 streamMode;
    s32 frames;
    s32 size;
    s32 ended;
    s32 firstSlice;
    s32 started;
    s32 width;
    s32 height;
    s32 mode;
    MovieInfo *info;
    s32 pad68;
    s16 decoding;
    s16 unk6E; /* only written */
    s16 frame;
    u16 sectors;
    s16 imgIndex;
} Movie;

s16 func_80052234(Movie *movie) {
    u8 result[8];
    s16 fail = -1;
    s16 i = 59;

    do {
        if (CdControl(0x15, movie->loc, 0) != 0) {
            fail = 0;
            break;
        }
        if (CdControl(0x15, D_800A2C0C + 0xCA8, 0) == 0) {
            func_8003E3CC();
        }
    } while (i--);

    if (fail) {
        func_80052DB8();
        func_8003E3CC();
        return 0;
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
        func_80052DB8();
        func_8003E3CC();
        return 0;
    }
    return -1;
}

s16 func_8005231C(void (*outFunc)(), void (*endFunc)(), Movie *movie) {
    movie->ended = 0;
    CdReadCallback(0);
    DecDCTReset(0);
    DecDCToutCallback(outFunc);
    StSetRing(movie->ring, 0x23);
    StSetStream(movie->info->mode, movie->info->start, movie->info->end, 0, endFunc);
    return func_80052234(movie);
}

void func_800523AC(Movie *movie) {
    MovieInfo *info = movie->info;

    movie->streamMode = info->mode;
    movie->rectIndex = movie->vlcIndex = gFrameIndex;
    movie->imgIndex = 0;
    movie->frameDone = 0;
    movie->unk3C = -1;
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

extern struct {
    u8 pad[0x1C];
    Movie *unk1C;
} *D_801F7D64;
void func_80052488(void) {
    Movie *movie = D_801F7D64->unk1C;
    int rem;

    LoadImage(&movie->slice, movie->imgBuf[movie->imgIndex]);
    movie->imgIndex = !movie->imgIndex;
    rem = movie->rect[movie->rectIndex].w % 16;
    if (movie->firstSlice && rem) {
        movie->slice.x += rem;
        movie->firstSlice = 0;
    } else {
        movie->slice.x += 16;
    }
    if (movie->slice.x < movie->rect[movie->rectIndex].x + movie->rect[movie->rectIndex].w) {
        DecDCTout(movie->imgBuf[movie->imgIndex], ((movie->slice.w - 1) / 16 + 1) * (((movie->slice.h - 1) / 16 + 1) << 8) >> 1);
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

u32 *func_800525F8(Movie *dec) {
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
        D_800A33EC = -1;
    }
    dec->frame = sector->frameCount;
    if (dec->width != sector->width || dec->height != sector->height) {
        dec->width = sector->width;
        dec->height = sector->height;
        rect.x = 0;
        rect.y = 0;
        rect.w = dec->width;
        rect.h = dec->height;
    }
    dec->rect[0].w = dec->rect[1].w = dec->width;
    dec->rect[0].h = dec->rect[1].h = dec->height;
    dec->slice.h = dec->height;
    return addr;
}

u32 *func_800525F8(Movie *dec);

s32 func_800527E8(Movie *dec) {
    u32 *frame;
    s32 tries;

    for (tries = 100; tries != 0;) {
        frame = func_800525F8(dec);
        tries--;
        if (frame != NULL) {
            dec->vlcIndex ^= 1;
            DecDCTvlc(frame, dec->vlcBuf[dec->vlcIndex]);
            StFreeRing(frame);
            return 0;
        }
    }
    return -1;
}

void func_8005286C(void) {
    Movie *p = D_801F7D64->unk1C;
    volatile s32 timeout = 60000;

    while (p->frameDone == 0) {
        if (--timeout == 0) {
            p->frameDone = 1;
            p->rectIndex = !p->rectIndex;
            p->slice.x = p->rect[p->rectIndex].x;
            p->slice.y = p->rect[p->rectIndex].y;
        }
    }
    p->frameDone = 0;
}

s32 func_80052910(void) {
    D_801F7D64->unk1C->ended = -1;
    return 0;
}

extern MovieInfo D_80080E88[];

#define MOVIE_WAIT 0 /* debug: wait for the decoder after setting unk60 */

void func_80052930(s16 id, s16 arg1) {
    RECT rect = D_800A2B0C;
    SVECTOR unused[3];
    Movie *movie;
    struct Task *task;
    s16 i;

    D_800A34BC = 0;
    D_800A33EC = -1;
    task = createTask(func_80052C14, 1, 0x78);
    if (task == NULL) {
        return;
    }
    D_801F7D3C[10] = task;
    movie = (Movie *)task->vals;
    D_800A30CC = 0;
    LoadImage(&rect, (u32 *)D_800A30B4);
    DrawSync(0);
    movie->info = &D_80080E88[id];
    movie->firstSlice = 1;
    movie->started = 0;
    movie->width = 0;
    movie->height = 0;
    D_800A335C = -1;
    D_800A3094 = D_800A33E4;
    D_800A33E4 = D_800A30B4;
    movie->loc[0] = ((CdFileEntry *)D_800A2C0C)[movie->info->file].loc[0];
    movie->loc[1] = ((CdFileEntry *)D_800A2C0C)[movie->info->file].loc[1];
    movie->loc[2] = ((CdFileEntry *)D_800A2C0C)[movie->info->file].loc[2];
    movie->size = ((CdFileEntry *)D_800A2C0C)[movie->info->file].size;
    for (i = 0; i < 2; i++) {
        if ((movie->vlcBuf[i] = func_8001FE84(0x9400)) == NULL ||
            (movie->imgBuf[i] = func_8001FE84(movie->info->rect[0].h << 5)) == NULL) {
            goto nomem;
        }
    }
    if ((movie->ring = func_8001FE84(0x11800)) != NULL) {
        func_800523AC(movie);
        movie->mode = movie->info->mode != 0;
        // A compiled-out debug wait for the decoder. jump leaves the loop in place (its
        // label is still used by its own back branch); flow removes it as unreachable but
        // keeps the block boundary, so it does not delete the first unk60 store as dead,
        // and sched does not move the call setup above it.
        if (MOVIE_WAIT) {
            while (movie->decoding) {
            }
        }
        movie->mode = 0;
        movie->decoding = 0;
        movie->unk6E = arg1;
        if (func_8005231C(func_80052488, func_80052910, movie) == 0 ||
            (movie->frame = 0, movie->sectors = 0, setCdVolume(0x3FFF, 0), func_800527E8(movie) == -1)) {
            D_800A34BC = 0;
            D_800A33EC = -1;
            return;
        }
    } else {
    nomem:
        D_800A30CC = 1;
        return;
    }
    D_800A34BC = -1;
    D_800A33EC = 0;
}

INCLUDE_SDATA("asm/dh1/nonmatchings/engine/movie", D_800A2B0C);

void func_80052C14(void) {
    Movie *movie = (Movie *)gCurTask->vals;
    s16 ok;
    u8 param[8];

    if (D_800A34BC != 0) {
        ok = -1;
        D_800A34BC = ok;
        if (D_800A30CC != 0) {
            ok = --D_800A30CC != 0 ? -1 : 0;
        }
        if (movie->ended == 0 && ok) {
            DecDCTin(movie->vlcBuf[movie->vlcIndex], movie->mode);
            DecDCTout(movie->imgBuf[movie->imgIndex], ((movie->slice.w - 1) / 16 + 1) * (((movie->slice.h - 1) / 16 + 1) << 8) >> 1);
            if (func_800527E8(movie) == -1) {
                func_80052DB8();
                func_8003E3CC();
            } else {
                func_8005286C();
                movie->unk3C = 0;
                return;
            }
        } else {
            param[0] = 0x80;
            CdControlB(0xE, param, 0);
            DecDCToutCallback(0);
            func_80074D48();
            CdDataCallback(0);
            CdReadyCallback(0);
            CdControlB(9, 0, 0);
            setCdVolume(D_800A350C->musicVolume * 4, 0);
        }
        D_800A34BC = 0;
    }
    removeCurrentTask();
}

void func_80052DB8(void) {
    u8 param[4];

    DecDCTReset(0);
    param[0] = 0x80;
    CdControlB(0xE, param, 0);
    DecDCToutCallback(0);
    CdDataCallback(0);
    CdReadyCallback(0);
    CdControlB(9, 0, 0);
}
