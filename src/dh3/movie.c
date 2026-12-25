#include "common.h"
#include "psyq/libcd.h"
#include "psyq/libetc.h"
#include "psyq/libgpu.h"
#include "psyq/libpress.h"
#include "psyq/libspu.h"
#include "psyq/stdio.h"
#include "task.h"
#include "dh3/engine/exe_load.h"

INCLUDE_DATA("asm/dh3/nonmatchings/movie", D_8009DC7C);

INCLUDE_SDATA("asm/dh3/nonmatchings/movie", D_800B5A8C);

typedef struct {
    RECT rect[2];
    s16 file;
    u8 pad12[6];
    u32 start;
    u32 end;
    s16 mode;
} Unk8005231C_Info;
typedef struct {
    u32 *vlcbuf[2];
    u32 *imgbuf[2];
    u32 *ring;
    u8 loc[4];
    RECT rect[2];
    RECT slice;
    s32 unk30;
    s32 unk34;
    s32 unk38;
    s32 unk3C;
    s32 unk40;
    s32 unk44;
    s32 unk48;
    s32 unk4C;
    s32 unk50;
    s32 unk54;
    s32 unk58;
    s32 unk5C;
    s32 unk60;
    Unk8005231C_Info *info;
    u8 pad68[4];
    s16 unk6C;
    s16 unk6E;
    s16 unk70;
    u16 unk72;
    s16 unk74;
} Unk8005231C;

extern void func_80077B54(void);
extern s16 D_800B62FC;

s16 func_80077164(Unk8005231C *movie) {
    s16 fail = -1;
    s16 i = 59;

    do {
        if (CdControl(0x15, movie->loc, 0) != 0) {
            fail = 0;
            break;
        }
    } while (i--);

    if (fail) {
        func_80077E44();
        i = 59;
        do {
            if (CdControl(0x15, movie->loc, 0) != 0) {
                fail = 0;
                break;
            }
        } while (i--);
        if (fail) {
            D_800B62FC = -1;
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
        func_80077B54();
        func_80077E44();
        return 0;
    }
    return -1;
}

extern s16 func_80077164(Unk8005231C *movie);

s16 func_80077270(void (*outFunc)(), void (*endFunc)(), Unk8005231C *movie) {
    movie->unk4C = 0;
    CdReadCallback(0);
    DecDCTReset(0);
    DecDCToutCallback(outFunc);
    StSetRing(movie->ring, 0x23);
    StSetStream(movie->info->mode, movie->info->start, movie->info->end, 0, endFunc);
    return func_80077164(movie);
}

typedef struct {
    u8 pad[0xF0];
    s16 unkF0;
} Unk80077300;

extern struct {
    u8 pad[0x1C];
    Unk80077300 *unk1C;
} *D_801F8100;

void func_80077300(Unk8005231C *movie) {
    Unk8005231C_Info *info = movie->info;
    Unk80077300 *p = D_801F8100->unk1C;

    movie->unk40 = info->mode;
    movie->unk30 = p->unkF0;
    movie->unk34 = p->unkF0;
    movie->unk74 = 0;
    movie->unk38 = 0;
    movie->unk3C = -1;
    movie->rect[0].x = info->rect[0].x;
    movie->rect[0].y = info->rect[0].y;
    movie->rect[0].w = info->rect[0].w;
    movie->rect[0].h = info->rect[0].h;
    movie->rect[1].x = info->rect[1].x;
    movie->rect[1].y = info->rect[1].y;
    movie->rect[1].w = info->rect[1].w;
    movie->rect[1].h = info->rect[1].h;
    if (movie->unk34 == 0) {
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
} Unk8005286C_Entry;

typedef struct {
    u8 pad0[0x18];
    Unk8005286C_Entry unk18[2];
    s16 unk28;
    s16 unk2A;
    u8 pad2C[8];
    s32 unk34;
    s32 unk38;
    u8 pad3C[0x10];
    s32 unk4C;
} Unk8005286C;

extern struct {
    u8 pad[0x1C];
    Unk8005286C *unk1C;
} *D_801F80FC;

extern void LoadImage(RECT *rect, u32 *p);

void func_800773F0(void) {
    Unk8005231C *movie = (Unk8005231C *)D_801F80FC->unk1C;
    int rem;

    LoadImage(&movie->slice, movie->imgbuf[movie->unk74]);
    movie->unk74 = !movie->unk74;
    rem = movie->rect[movie->unk34].w % 16;
    if (movie->unk50 && rem) {
        movie->slice.x += rem;
        movie->unk50 = 0;
    } else {
        movie->slice.x += 16;
    }
    if (movie->slice.x < movie->rect[movie->unk34].x + movie->rect[movie->unk34].w) {
        DecDCTout(movie->imgbuf[movie->unk74], ((movie->slice.w - 1) / 16 + 1) * (((movie->slice.h - 1) / 16 + 1) << 8) >> 1);
    } else {
        movie->unk38 = 1;
        movie->unk50 = 1;
        movie->unk34 = !movie->unk34;
        movie->slice.x = movie->rect[movie->unk34].x;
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

extern s16 D_800B646C;

u32 *func_80077560(Unk8005231C *dec) {
    RECT rect;
    u32 *addr;
    StHEADER *sector;
    s32 cnt = 60000;

    while (StGetNext(&addr, (u32 **)&sector)) {
        if (--cnt == 0) {
            return NULL;
        }
    }
    dec->unk72++;
    if (addr[0] != sector->headm || addr[1] != sector->headv) {
        StFreeRing(addr);
        return NULL;
    }
    if (!dec->unk54) {
        dec->unk44 = dec->unk48 / 2048;
        dec->unk44 = dec->unk44 / sector->nSectors;
        dec->unk54 = 1;
    }
    if (sector->frameCount >= dec->info->end || sector->frameCount < dec->unk70) {
        dec->unk4C = 1;
    }
    if (sector->frameCount >= dec->info->end - 20) {
        D_800B646C = -1;
    }
    dec->unk70 = sector->frameCount;
    if (dec->unk58 != sector->width || dec->unk5C != sector->height) {
        dec->unk58 = sector->width;
        dec->unk5C = sector->height;
    }
    dec->rect[0].w = dec->rect[1].w = dec->unk58;
    dec->rect[0].h = dec->rect[1].h = dec->unk5C;
    dec->slice.h = dec->unk5C;
    return addr;
}

typedef struct {
    u32 *vlcbuf[2];
    u8 pad8[0x28];
    s32 vlcid;
} Unk800527E8;

u32 *func_80077560(Unk8005231C *dec);

s32 func_80077730(Unk800527E8 *dec) {
    u32 *frame;
    s32 tries;

    for (tries = 100; tries != 0;) {
        frame = func_80077560((Unk8005231C *)dec);
        tries--;
        if (frame != NULL) {
            dec->vlcid ^= 1;
            DecDCTvlc(frame, dec->vlcbuf[dec->vlcid]);
            StFreeRing(frame);
            return 0;
        }
    }
    return -1;
}

void func_800777B4(void) {
    Unk8005286C *p = D_801F80FC->unk1C;
    volatile s32 timeout = 60000;

    while (p->unk38 == 0) {
        if (--timeout == 0) {
            p->unk38 = 1;
            p->unk34 = !p->unk34;
            p->unk28 = p->unk18[p->unk34].x;
            p->unk2A = p->unk18[p->unk34].y;
        }
    }
    p->unk38 = 0;
}

s32 func_80077858(void) {
    D_801F80FC->unk1C->unk4C = -1;
    return 0;
}

#define MOVIE_WAIT 0 /* debug: wait for the decoder after setting unk60 */

typedef struct {
    u8 loc[4];
    s32 size;
    u8 pad8[0x10];
} MovieFile;

extern MovieFile *D_800B5A40;
extern u32 *D_800B632C;
extern u32 *D_800B5CF4;
extern s16 D_800B63A4;
extern s16 D_800B658C;
extern s16 D_800B5F54;
extern RECT D_800B5A8C;
extern Unk8005231C_Info D_8009DC7C[];
extern u32 *func_80077128(u32 *a, s32 b);
extern struct Task *func_800724C4(void (*fn)(), s16 flags, s16 size);
extern s32 func_80077730(Unk800527E8 *dec);
void func_80077B54(void);
void func_80077BB4(void);

void func_80077878(s16 id, u32 *image) {
    RECT rect = D_800B5A8C;
    u8 unused[0x20];
    Unk8005231C *movie;
    s16 i;

    D_800B62FC = 0;
    movie = (Unk8005231C *)func_800724C4(func_80077BB4, 1, 0x84);
    if (movie == NULL) {
        return;
    }
    VSync(0);
    VSync(0);
    D_801F80FC = (void *)movie;
    movie = (Unk8005231C *)((struct Task *)movie)->vals;
    D_800B5F54 = 0;
    if (image != NULL) {
        D_800B632C = image;
        D_800B5CF4 = func_80077128(image, 0x28000);
        LoadImage(&rect, image);
        DrawSync(0);
    }
    movie->info = &D_8009DC7C[id];
    movie->unk50 = 1;
    movie->unk54 = 0;
    movie->unk58 = 0;
    movie->unk5C = 0;
    D_800B63A4 = -1;
    image = D_800B632C;
    movie->loc[0] = D_800B5A40[movie->info->file].loc[0];
    movie->loc[1] = D_800B5A40[movie->info->file].loc[1];
    movie->loc[2] = D_800B5A40[movie->info->file].loc[2];
    movie->unk48 = D_800B5A40[movie->info->file].size;
    for (i = 0; i < 2; i++) {
        movie->vlcbuf[i] = image;
        image += 0x9400 / 4;
        movie->imgbuf[i] = image;
        image = (u32 *)((u8 *)image + (movie->info->rect[0].h << 5));
    }
    movie->ring = image;
    func_80077300(movie);
    movie->unk60 = movie->info->mode != 0;
    if (MOVIE_WAIT) {
        while (movie->unk4C) {
        }
    }
    movie->unk60 = 0;
    movie->unk6C = 0;
    if (func_80077270(func_800773F0, func_80077858, movie) == 0) {
        D_800B62FC = -1;
        D_800B658C = 0;
        func_80077B54();
        return;
    }
    movie->unk70 = 0;
    movie->unk72 = 0;
    if (func_80077730((Unk800527E8 *)movie) == -1) {
        D_800B658C = 0;
        D_800B62FC = -1;
        func_80077B54();
        return;
    }
    D_800B658C = -1;
    D_800B646C = 0;
}

void func_80077B54(void) {
    u8 param[4];

    DecDCTReset(0);
    param[0] = 0x80;
    CdControlB(0xE, param, 0);
    DecDCToutCallback(0);
    CdDataCallback(0);
    CdReadyCallback(0);
    CdControlB(9, 0, 0);
}

extern s16 D_800B5F54;
extern RECT D_800B5A8C;
extern s32 func_80077730(Unk800527E8 *dec);
extern void func_800777B4(void);

extern struct Task *D_800B604C;
extern s16 D_800B658C;

void func_80077BB4(void) {
    Unk8005231C *movie = (Unk8005231C *)D_800B604C->vals;
    RECT rect = D_800B5A8C;
    u8 param[8];
    s16 ok;

    if (D_800B658C != 0) {
        ok = -1;
        D_800B658C = ok;
        if (D_800B5F54 != 0) {
            ok = --D_800B5F54 != 0 ? -1 : 0;
        }
        if (movie->unk4C == 0 && ok) {
            DecDCTin(movie->vlcbuf[movie->unk30], movie->unk60);
            DecDCTout(movie->imgbuf[movie->unk74], ((movie->slice.w - 1) / 16 + 1) * (((movie->slice.h - 1) / 16 + 1) << 8) >> 1);
            if (func_80077730((Unk800527E8 *)movie) == -1) {
                func_80077B54();
                func_80077E44();
            } else {
                func_800777B4();
                movie->unk3C = 0;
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
        D_800B658C = 0;
    }
    func_800728A4();
}

u8 *func_80077D64(u8 *s) {
    if ((u32)(*s - '0') >= 10) {
        return func_80077D64(s + 1);
    }
    return s;
}

u8 *func_80077D8C(u8 *s) {
    for (;;) {
        if ((u32)(*s - '0') < 10 && s[-1] == ' ') {
            return s;
        }
        s++;
    }
}

char *func_80077DC8(char *arg0) {
    return arg0;
}
