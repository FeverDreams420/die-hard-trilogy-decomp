#include "common.h"
#include "psyq/libapi.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "psyq/stdio.h"
#include "psyq/strings.h"
#include "task.h"
#include "dh2/dh2.h"
#include "dh2/map.h"
#include "dh2/texture.h"
#include "dh2/unk_801F7548.h"
#include "dh2/vec.h"
#include "dh2/game_types.h"
#include "dh2/game.h"
#include "dh2/engine/sound.h"
#include "dh2/engine/system.h"
#include "dh2/game_3DE84.h"
#include "dh2/game_46C30.h"
#include "dh2/game_5E250.h"
#include "dh2/gfx/matrix.h"
#include "dh2/gfx/transform.h"
#include "dh2/ui/results.h"
#include "dh2/ui/text.h"

extern Unk8003BA6C_Task *createTask(void (*fn)(), s16 flags, s16 size);
void removeCardFile(char *name, s16 n);
void listCardFiles(s16 port);

INCLUDE_RODATA("asm/dh2/nonmatchings/game_5E250", D_800888F4);

typedef struct {
    SVECTOR pos;
    u8 pad8[4];
    SVECTOR v[9][5];
} Unk8005E250;

s16 shapePlume(Unk8005E250 *obj, s16 dstep, s16 step, s16 y) {
    s16 i;
    s16 j;
    s16 k;
    s16 r;
    s16 prev;
    s32 x;
    s32 z;

    for (i = 0; i < 5; i++) {
        r = i * 250 + 0x80;
        j = 8;
        do {
            k = j;
            if (j == 8) {
                k = 0;
            }
            k *= 2;
            r -= 0x20;
            x = gSinTable[(k * 0x200) & 0xFFF] * r;
            z = gSinTable[(k * 0x200 + 0x400) & 0xFFF] * r;
            obj->v[j][i].vx = (x >> 12) + obj->pos.vx;
            obj->v[j][i].vz = (z >> 12) + obj->pos.vz;
            obj->v[j][i].vy = y + randRange(0x40);
        } while (j-- != 0);
        prev = y;
        y -= step;
        step += dstep;
    }
    return prev;
}

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad6;
    s16 unk8;
    u8 padA[2];
    SVECTOR pts[9][5];
    u8 pad174[2];
    s16 growing;
    s16 height;
    s16 topY;
    s16 floorY;
    s16 deadTime;
} Unk8005E6F4;

typedef struct {
    u32 uv0;
    u32 uv1;
    u16 uv2;
    u16 unkA;
    u16 uv3;
    u16 unkE;
    u8 pad10[0x14];
    u32 uv1c;
    u8 pad28[0x14];
} TexWords;

// NON_MATCHING: register choice, 3 instructions
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh2/nonmatchings/game_5E250", plumeTask);
#else
void plumeTask(void) {
    Unk8005E6F4 *d = (Unk8005E6F4 *)gCurTask->vals;
    POLY_FT4 *prim = gNextPrim;
    s16 alive = 0;
    s16 i;
    s16 j;
    s32 otz;

    if ((u8 *)prim - gPrimStart > 0xD2FF) {
        removeCurrentTask();
        return;
    }
    if (d->growing != 0) {
        if (shapePlume((Unk8005E250 *)d, d->height, 0, d->topY) < d->floorY) {
            d->growing = 0;
        } else {
            d->height += gFrameStep * 8;
        }
    }
    SetRotMatrix(&gViewMatrix);
    SetTransMatrix(&gViewMatrix);
    j = 0x3E;
    j -= gFrameCount & 0x1F;
    gTexInfo[15].v0 = j;
    gTexInfo[15].v1b = j;
    gTexInfo[15].v1c = j;
    gTexInfo[15].v1 = j;
    gTexInfo[15].v3 = gTexInfo[15].v2 = j + 0x1F;
    j = 3;
    do {
        i = 7;
        do {
            otz = RotTransPers4(&d->pts[i][j], &d->pts[i + 1][j], &d->pts[i + 1][j + 1], &d->pts[i][j + 1], (s32 *)&prim->x0, (s32 *)&prim->x1, (s32 *)&prim->x3, (s32 *)&prim->x2, &gGteP, &gGteFlag);
            gOtz = otz;
            if (otz > 0x20 && !(gGteFlag & ~0x1FFF) && otz < 0xBE8) {
                *(u32 *)&prim->u0 = ((TexWords *)gTexInfo)[15].uv0;
                *(u32 *)&prim->u1 = ((TexWords *)gTexInfo)[15].uv1c;
                *(u16 *)&prim->u2 = ((TexWords *)gTexInfo)[15].uv2;
                *(u16 *)&prim->u3 = ((TexWords *)gTexInfo)[15].uv3;
                SetPolyFT4(prim);
                alive = -1;
                SetShadeTex(prim, 0);
                prim->r0 = 0x20;
                prim->g0 = 0x20;
                prim->b0 = 0x20;
                SetSemiTrans(prim, 1);
                AddPrim(gCurOt + (gOtz >> 3), prim++);
            }
        } while (i--);
    } while (j--);
    gNextPrim = prim;
    if (alive != 0) {
        d->deadTime = 0;
    } else if (d->deadTime++ > 60) {
        removeCurrentTask();
    }
}
#endif

extern void plumeTask();

void createPlume(Unk80048064 *f) {
    struct Task *t = (struct Task *)createTask(plumeTask, 0x10, 0x180);
    Unk8005E6F4 *d;

    if (t == NULL) {
        return;
    }
    d = (Unk8005E6F4 *)t->vals;
    getFaceCenter((Unk8004D4A0 *)f, &gTempPos);
    d->x = gTempPos.vx;
    d->y = gTempPos.vy;
    d->z = gTempPos.vz;
    d->deadTime = 0;
    d->topY = d->y;
    findFloorFace(&gTempPos);
    d->floorY = gTempPos.vy;
    d->growing = -1;
    d->height = 0x40;
    shapePlume((Unk8005E250 *)d, 0x40, 0x40, d->topY);
    d->unk8 = 0;
    gSoundReq.pitchExtra = 0;
    gSoundReq.volume = 0;
    gSoundReq.pitch = 0x400;
    gSoundReq.sound = 0x35;
    gSoundReq.task = t;
    gSoundReq.id = t->id;
    gSoundReq.fadeStep = 1;
    playSound(&gSoundReq, (s32)voiceFollowTask);
}

int stretchY(int a, int b, int c) {
    int t;

    if (b <= 0) {
        t = (b * c) >> 12;
    } else {
        t = b >> 2;
    }
    return a + t;
}

typedef struct {
    SVECTOR pos;
    SVECTOR p[12];
    s32 unk68;
    s32 size[12];
    s32 stretch[12];
    s16 stretchSpeed[12];
    s16 angle[12];
    s16 spin[12];
    s16 life[12];
    s16 unk12C[24];
    s16 decay[12];
    s16 fade;
} Unk8005E84C;

void smokeColumnTask(void) {
    Unk8005E84C *d = (Unk8005E84C *)gCurTask->vals;
    SVECTOR unused;
    s16 sxy[2];
    POLY_FT4 *p;
    s32 dx;
    s32 dz;
    s32 sx;
    s32 sz;
    s32 dist;
    s32 a;
    s16 done = -1;
    s16 r;
    s16 i;
    u8 c;

    if ((u8 *)gNextPrim - gPrimStart > 0xD61F) {
        goto kill;
    }
    PushMatrix();
    SetRotMatrix(&gViewMatrix);
    SetTransMatrix(&gViewMatrix);
    p = (POLY_FT4 *)gNextPrim;
    i = 11;
    do {
        gOtz = RotTransPers(&d->p[i], (s32 *)sxy, &gGteP, &gGteFlag);
        if (gOtz >= 0x20 && sxy[1] >= -100 && sxy[1] <= 300 && sxy[0] >= -160 && sxy[0] <= 480) {
            d->life[i] -= d->decay[i];
            if (d->life[i] < 0) {
                r = randRange(0x1000);
                d->stretchSpeed[i] = lerp12(3000, 0x100, r);
                d->stretch[i] = lerp12(0x4000, 0x1000, r);
                d->decay[i] = lerp12(20, 4, r);
                d->life[i] = randRange(0x40) + 0x40;
                d->angle[i] = 0xB00 - randRange(0x200);
                d->spin[i] = randRange(0x10) - 8;
                d->size[i] = lerp12(40, 80, r);
                a = i * 341;
                dist = lerp12(0, 200, r);
                d->p[i].vx = d->pos.vx + ((gSinTable[a] * dist) >> 12);
                d->p[i].vy = d->pos.vy;
                d->p[i].vz = d->pos.vz + ((gSinTable[(a + 0x400) & 0xFFF] * dist) >> 12);
            }
            d->stretch[i] += d->stretchSpeed[i];
            d->angle[i] += d->spin[i];
            sx = gSinTable[d->angle[i] & 0xFFF] * d->size[i];
            sz = gSinTable[(d->angle[i] + 0x400) & 0xFFF] * d->size[i];
            dx = (sx >> 12) * gProjDist / gOtz;
            dz = (sz >> 12) * gProjDist / gOtz;
            p->y0 = stretchY(sxy[1], dx, d->stretch[i]);
            p->y1 = stretchY(sxy[1], dz, d->stretch[i]);
            p->y2 = stretchY(sxy[1], -dz, d->stretch[i]);
            p->y3 = stretchY(sxy[1], -dx, d->stretch[i]);
            p->x0 = sxy[0] - dz;
            p->x1 = sxy[0] + dx;
            p->x2 = sxy[0] - dx;
            p->x3 = sxy[0] + dz;
            *(u32 *)&p->u0 = *(u32 *)&gTexInfo[21].u0;
            *(u32 *)&p->u1 = ((TexWords *)gTexInfo)[21].uv1c;
            *(u16 *)&p->u2 = ((TexWords *)gTexInfo)[21].uv2;
            *(u16 *)&p->u3 = ((TexWords *)gTexInfo)[21].uv3;
            SetPolyFT4(p);
            SetShadeTex(p, 1);
            SetSemiTrans(p, 1);
            c = (d->life[i] * d->fade) >> 12;
            SetShadeTex(p, 0);
            p->r0 = c;
            p->g0 = c;
            p->b0 = c;
            done = 0;
            if (gOtz > 0x40) {
                AddPrim(gCurOt + ((gOtz - 0x40) >> 3), p++);
            }
        }
    } while (i--);
    gNextPrim = p;
    PopMatrix();
    d->fade -= gFrameStep * 16;
    if (d->fade < 0) {
        done = -1;
    }
    if (done) {
    kill:
        removeCurrentTask();
    }
}

typedef struct {
    SVECTOR origin;
    SVECTOR pos[12];
    s16 brightness;
    s32 sizes[12];
    s32 unk9C[12];
    s16 unkCC[12];
    s16 unkE4[12];
    s16 spins[12];
    s16 growth[12];
    u8 pad12C[0x30];
    s16 unk15C[12];
    s16 unk174;
} Unk8005EDB8;

void smokeColumnTask();

void createSmokeColumn(SVECTOR *pos) {
    Unk8003BA6C_Task *task;
    Unk8005EDB8 *d;
    s16 i;
    s16 t;
    s16 r;
    s16 ang;

    task = createTask(smokeColumnTask, 0x10, 0x17C);
    if (task == NULL) {
        return;
    }
    i = 11;
    d = (Unk8005EDB8 *)task->data;
    d->origin.vx = pos->vx;
    d->origin.vy = pos->vy;
    d->origin.vz = pos->vz;
    d->unk174 = 0x1000;
    do {
        if (i < 4) {
            t = randRange(0x400);
        } else {
            t = randRange(3000) + 0x400;
        }
        d->unk9C[i] = lerp12(0x1000, 0x1000, t);
        d->unkCC[i] = lerp12(1500, 0x200, t);
        d->unk15C[i] = lerp12(0x20, 8, t);
        d->sizes[i] = lerp12(80, 120, t);
        ang = i * 0x155;
        r = lerp12(0, 500, t);
        d->pos[i].vx = pos->vx + ((gSinTable[ang] * r) >> 12);
        d->pos[i].vy = pos->vy;
        d->pos[i].vz = pos->vz + ((gSinTable[(ang + 0x400) & 0xFFF] * r) >> 12);
        d->unkE4[i] = randRange(800) + 100;
        d->spins[i] = randRange(8) + 16;
        d->growth[i] = 10;
        if ((s16)randRange(2)) {
            d->spins[i] = -d->spins[i];
        }
    } while (i--);
    d->brightness = 0xFF;
}

extern long gCardEvIoe;
extern long gCardEvError;
extern long gCardEvTimeout;
extern long gCardEvNew;
extern long gHwCardEvIoe;
extern long gHwCardEvError;
extern long gHwCardEvTimeout;
extern long gHwCardEvNew;

void initCardEvents(void) {
    StopPAD();
    closeVblankEvent();
    EnterCriticalSection();
    gCardEvIoe = OpenEvent(0xF4000001, 0x0004, 0x2000, NULL);
    gCardEvError = OpenEvent(0xF4000001, 0x8000, 0x2000, NULL);
    gCardEvTimeout = OpenEvent(0xF4000001, 0x0100, 0x2000, NULL);
    gCardEvNew = OpenEvent(0xF4000001, 0x2000, 0x2000, NULL);
    gHwCardEvIoe = OpenEvent(0xF0000011, 0x0004, 0x2000, NULL);
    gHwCardEvError = OpenEvent(0xF0000011, 0x8000, 0x2000, NULL);
    gHwCardEvTimeout = OpenEvent(0xF0000011, 0x0100, 0x2000, NULL);
    gHwCardEvNew = OpenEvent(0xF0000011, 0x2000, 0x2000, NULL);
    EnableEvent(gCardEvIoe);
    EnableEvent(gCardEvError);
    EnableEvent(gCardEvTimeout);
    EnableEvent(gCardEvNew);
    EnableEvent(gHwCardEvIoe);
    EnableEvent(gHwCardEvError);
    EnableEvent(gHwCardEvTimeout);
    EnableEvent(gHwCardEvNew);
    StartCARD();
    ExitCriticalSection();
    _bu_init();
    _card_auto(0);
    StartPAD();
    openVblankEvent();
}

s32 waitCardEvent(void) {
    while (1) {
        if (TestEvent(gCardEvIoe) == 1) {
            return 0;
        }
        if (TestEvent(gCardEvError) == 1) {
            return 1;
        }
        if (TestEvent(gCardEvTimeout) == 1) {
            return 2;
        }
        if (TestEvent(gCardEvNew) == 1) {
            return 3;
        }
    }
}

s32 getCardStatus(s16 chan) {
    if (_card_info(chan) == 0) {
        return 2;
    }
    return waitCardEvent();
}

extern s32 gCardStatusTexts[];

s32 getCardStatusText(s32 i) {
    return gCardStatusTexts[i];
}

extern s32 gCardErrorTexts[];

s32 getCardErrorText(s32 i) {
    return gCardErrorTexts[i];
}

typedef struct {
    char name[8];
    s32 chan;
} McPort;

struct DIRENTRY {
    char name[20];
    s32 attr;
    s32 size;
    struct DIRENTRY *next;
    s32 head;
    char system[4];
};

extern McPort gCardPorts[2];

extern char *strcat(char *, char *);
extern struct DIRENTRY *firstfile(char *name, struct DIRENTRY *dir);
extern struct DIRENTRY *nextfile(struct DIRENTRY *dir);

void listCardFiles(s16 port) {
    struct DIRENTRY de;
    char path[128];
    s16 n = 0;

    strcpy(path, gCardPorts[port].name);
    strcat(path, ":*");
    if (firstfile(path, &de) != NULL) {
        do {
            strcpy(gCardFiles[n], de.name);
            gCardFiles[n][12] = 0;
            n++;
        } while (nextfile(&de) != NULL);
    }
    gCardFiles[n][0] = 0;
}

INCLUDE_SDATA("asm/dh2/nonmatchings/game_5E250", D_800B6690);

extern char D_800B6690[];

char *findCardDevice(s16 n);

void removeCardFile(char *name, s16 n) {
    char buf[128];

    strcpy(buf, findCardDevice(n));
    strcat(buf, D_800B6690);
    strcat(buf, name);
    delete(buf);
}

u8 getFileChecksum(u8 *p, s32 n) {
    u8 sum = 0;

    while (n--) {
        sum ^= *p++;
    }
    return sum;
}

s16 getFileBlockChecksums(u8 *p, s32 n, u8 *out) {
    u8 *q = p;
    s32 i = 0;

    while (n > 0x400) {
        out[i] = getFileChecksum(q, 0x400);
        i++;
        n -= 0x400;
        q += 0x400;
    }
    if (n > 0) {
        out[i] = getFileChecksum(q, n);
        i++;
    }
    return i;
}

extern char D_800888F4[];

char *findCardDevice(s16 n) {
    s32 st[2];
    s32 a;
    s32 b;

    st[0] = getCardStatus(gCardPorts[0].chan);
    st[1] = getCardStatus(gCardPorts[1].chan);
    a = getCardStatusText(st[0]);
    b = getCardStatusText(st[1]);
    printf(D_800888F4, a, b);
    if (n < 2) {
        if (n >= 0) {
            if (st[n] == 0 || st[n] == 3) {
                return gCardPorts[n].name;
            }
            return NULL;
        }
    }
    if (st[0] == 0 || st[0] == 3) {
        return gCardPorts[0].name;
    }
    if (st[1] == 0 || st[1] == 3) {
        return gCardPorts[1].name;
    }
    return NULL;
}

/* First 0x200 bytes of a save: what the memory card screen shows. */
typedef struct {
    char magic[2];
    u8 type;
    u8 blocks;
    char title[64];
    u8 pad44[28];
    u8 clut[32];
    u8 icon[3][128];
} SaveFile;

typedef struct {
    s32 size;
    u8 sum[0xFC];
} SaveHeader;

extern SaveFile gCardFileHeader;
extern u8 gCardClut[];
extern u8 gCardIcon2[];
extern u8 gCardIcon3[];
extern u8 gCardIcon1[];

s32 saveCardFile(char *name, u8 *data, s32 size, s16 slot) {
    char path[128];
    SaveHeader hdr;
    u8 *src = data;
    char *dir;
    s32 fd;
    s32 n;
    u32 len;
    SaveFile *f;

    dir = findCardDevice(slot);
    if (dir == NULL) {
        return 1;
    }
    strcpy(path, dir);
    strcat(path, D_800B6690);
    strcat(path, name);
    printf("SAVING %s\n", path);
    removeCardFile(name, slot);
    f = &gCardFileHeader;
    f->magic[0] = 'S';
    f->magic[1] = 'C';
    f->type = 0x13;
    strcpy(f->title, "DH2 LEV ");
    strcat(f->title, name);
    memcpy(f->clut, gCardClut, 32);
    memcpy(f->icon[0], gCardIcon1, 128);
    memcpy(f->icon[1], gCardIcon2, 128);
    memcpy(f->icon[2], gCardIcon3, 128);
    printf("Length %d\n", size + 0x300);
    len = size + 0x300;
    len = len / 0x2000 * 0x2000;
    printf("Rounded %d\n", len + 0x2000);
    len = (len + 0x2000) / 0x2000;
    f->blocks = len;
    printf("slots %d\n", len);
    hdr.size = size;
    getFileBlockChecksums(src, size, hdr.sum);
    fd = open(path, 2);
    if (fd >= 0) {
        close(fd);
        printf("read only\n");
        return 4;
    }
    fd = open(path, (f->blocks << 16) | 0x200);
    if (fd == -1) {
        printf("can't create\n");
        return 2;
    }
    close(fd);
    fd = open(path, 2);
    if (fd == -1) {
        return 3;
    }
    n = write(fd, f, 0x200);
    printf("written %d\n", n);
    if (n != 0x200) {
        close(fd);
        removeCardFile(name, slot);
        return 9;
    }
    n = write(fd, &hdr, 0x100);
    printf("and %d\n", n);
    if (n != 0x100) {
        close(fd);
        printf("Miswriten header\n");
        removeCardFile(name, slot);
        return 11;
    }
    size = (size / 128) * 128 + 0x80;
    n = write(fd, src, size);
    printf("then %d\n", n);
    if (n != size) {
        close(fd);
        printf("Miswriten 1st\n");
        removeCardFile(name, slot);
        return 10;
    }
    close(fd);
    return 0;
}

extern s32 gSavedFileSize;

s32 loadCardFile(char *name, u8 *dst, s16 slot) {
    char path[128];
    u8 sum[32];
    SaveHeader hdr;
    char *dir;
    s32 fd;
    s32 size;
    s16 n;
    s16 i;

    dir = findCardDevice(slot);
    if (dir == NULL) {
        return 1;
    }
    strcpy(path, dir);
    strcat(path, D_800B6690);
    strcat(path, name);
    fd = open(path, 1);
    if (fd < 0) {
        return 3;
    }
    gBytesRead = read(fd, &gCardFileHeader, 0x200);
    if (gBytesRead != 0x200) {
        close(fd);
        return 6;
    }
    gBytesRead = read(fd, &hdr, 0x100);
    if (gBytesRead != 0x100) {
        close(fd);
        return 8;
    }
    size = hdr.size;
    gSavedFileSize = size;
    size += 0x80;
    gBytesRead = read(fd, dst, size);
    if (gBytesRead != size) {
        close(fd);
        return 7;
    }
    close(fd);
    n = getFileBlockChecksums(dst, gSavedFileSize, sum);
    for (i = 0; i < n; i++) {
        if (sum[i] != hdr.sum[i]) {
            return 12;
        }
    }
    return 0;
}

typedef struct {
    SVECTOR pos;
    s16 velX;
    s16 velY;
    s16 velZ;
    s16 padE;
    s16 ang;
    s16 spin;
    u16 life;
} Unk8005FD68;

void actorShellTask(void) {
    Unk8005FD68 *d = (Unk8005FD68 *)gCurTask->vals;
    POLY_FT4 *q;
    s32 otz;
    s16 r;
    s32 s;
    s32 c;

    if ((u8 *)gNextRawFT4 - (u8 *)gRawFT4Start <= 0x162D7) {
        SetRotMatrix(&gViewMatrix);
        SetTransMatrix(&gViewMatrix);
        otz = RotTransPers(&d->pos, (s32 *)&gNextRawFT4->xy0, &gGteP, &gGteFlag);
        gOtz = otz;
        if (otz >= 0x108 && otz <= 6000 && !(gGteFlag & ~0x1FFF)) {
            r = gProjDist * 12 / otz;
            if (r < 3) {
                r = 3;
            }
            s = gSinTable[d->ang & 0xFFF] * r >> 12;
            c = gSinTable[(d->ang + 0x400) & 0xFFF] * r >> 12;
            q = (POLY_FT4 *)gNextRawFT4;
            *(u32 *)&q->u0 = *(u32 *)&gTexInfo[8].u0;
            q->x1 = s + q->x0;
            q->y1 = c + q->y0;
            q->x2 = q->x0 - s;
            q->y2 = q->y0 - c;
            q->x3 = c + q->x0;
            q->y3 = q->y0 - s;
            q->x0 = q->x0 - c;
            q->y0 = s + q->y0;
            *(u32 *)&q->u1 = ((TexWords *)gTexInfo)[8].uv1c;
            *(u16 *)&q->u2 = ((TexWords *)gTexInfo)[8].uv2;
            *(u16 *)&q->u3 = ((TexWords *)gTexInfo)[8].uv3;
            AddPrim(gCurOt + (otz >> 3) - 32, gNextRawFT4++);
            d->pos.vx += d->velX * gFrameStep;
            d->pos.vy += d->velY * gFrameStep;
            d->pos.vz += d->velZ * gFrameStep;
            d->velY -= gFrameStep;
            d->ang += d->spin * gFrameStep;
            if (d->life-- != 0) {
                return;
            }
        }
    }
    removeCurrentTask();
}

typedef struct {
    s16 x, y, z;
    s16 pad6;
    s16 velX;
    s16 velY;
    s16 velZ;
    s16 padE;
    s16 rot;
    s16 spin;
    s16 life;
} Unk8006007C;

extern void actorShellTask(void);

void createActorShell(SVECTOR *pos) {
    struct Task *t = (struct Task *)createTask(actorShellTask, 0x10, 0x16);
    Unk8006007C *p;

    if (t != NULL) {
        p = (Unk8006007C *)t->vals;
        p->x = pos->vx;
        p->y = pos->vy;
        p->z = pos->vz;
        p->velY = randRange(8) + 16;
        p->velX = randRange(8) - 4;
        p->velZ = randRange(8) - 4;
        p->rot = 0;
        p->spin = randRange(128) - 64;
        p->life = 20;
    }
}

void ejectActorShell(SVECTOR *pos) {
    rotMatrixYZX(&gModelRot, &gTempMatrix);
    ApplyMatrix(&gTempMatrix, &gJoints->handPos, &gTempVec2);
    gTempPos.vx = gTempVec2.vx + pos->vx;
    gTempPos.vy = gTempVec2.vy + pos->vy;
    gTempPos.vz = gTempVec2.vz + pos->vz;
    createActorShell(&gTempPos);
}

typedef struct {
    SVECTOR tip;
    SVECTOR tail;
    SVECTOR vel;
    SVECTOR muzzle;
    s16 flashTime;
    s16 life;
    s16 hitDist;
    s16 playerDamage;
    void *ownerVals;
    struct Task *owner;
    s32 ownerId;
    s32 hitFace;
    struct Task *target;
    s32 targetId;
} Unk80060AEC;

void bulletTask();

// NON_MATCHING: 14 lines, registers only
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh2/nonmatchings/game_5E250", bulletTask);
#else
typedef struct {
    u32 uv0;
    u16 u1;
    u16 tpage0;
    u16 u2;
    u16 unkA;
    u16 u3;
    u16 unkE;
    u8 pad10[0x14];
    u32 uv1c;
    u8 pad28[0x14];
} TexWords5E250;

typedef struct {
    u8 pad0[0x10];
    u8 hit;
    u8 unk11;
    u8 unk12;
} Unk80060AEC_Hit;

typedef struct {
    u8 pad0[0x268];
    s16 hurt;
} Unk80060AEC_Target;

void bulletTask(void) {
    Unk80060AEC *d = (Unk80060AEC *)gCurTask->vals;
    Unk80060AEC_Target *h = (Unk80060AEC_Target *)gTaskPtrs[2]->vals;
    SVECTOR a;
    SVECTOR b;
    POLY_FT4 *prim;
    POLY_FT4 *prev;
    s32 col;
    s16 s;
    s16 ang;

    if (gTaskPtrs[2] == NULL) {
        return;
    }
    if ((u8 *)gNextPrim - gPrimStart > 0xD787) {
        goto kill;
    }
    addBlastAt(d, 0x80, 0x80, 0x200, 1);
    prim = gNextPrim;
    col = 200;
    SetRotMatrix(&gViewMatrix);
    SetTransMatrix(&gViewMatrix);
    if (d->flashTime != 0) {
        d->flashTime--;
        gOtz = RotTransPers(&d->muzzle, (s32 *)&prim->x0, &gGteP, &gGteFlag);
        if (!(gGteFlag & 0xFFFFE000) && gOtz > 8 && gOtz < 0x1770) {
            s32 sn;
            s32 cs;

            SetPolyFT4(prim);
            prim->r0 = col;
            prim->g0 = col;
            prim->b0 = col;
            SetShadeTex(prim, 1);
            s = (randRange(0x20) + 0x20) * gProjDist / gOtz;
            *(u32 *)&prim->u0 = *(u32 *)&gTexInfo[70].u0;
            *(u32 *)&prim->u1 = ((TexWords5E250 *)gTexInfo)[70].uv1c;
            *(u16 *)&prim->u2 = ((TexWords5E250 *)gTexInfo)[70].u2;
            *(u16 *)&prim->u3 = ((TexWords5E250 *)gTexInfo)[70].u3;
            if (s > 0x40) {
                s = 0x40;
            }
            ang = randRange(0x1000);
            sn = gSinTable[ang & 0xFFF] * s >> 12;
            cs = gSinTable[(ang + 0x400) & 0xFFF] * s >> 12;
            prim->x1 = sn + prim->x0;
            prim->y1 = cs + prim->y0;
            prim->x2 = prim->x0 - sn;
            prim->y2 = prim->y0 - cs;
            prim->x3 = cs + prim->x0;
            prim->y3 = prim->y0 - sn;
            prim->x0 = prim->x0 - cs;
            prim->y0 = sn + prim->y0;
            SetSemiTrans(prim, 1);
            AddPrim(gCurOt + (gOtz >> 3), prim++);
        }
    }
    lerpVec3((s16 *)&d->tip, (s16 *)&d->tail, 0x200, (s16 *)&b);
    lerpVec3((s16 *)&d->tip, (s16 *)&d->tail, 0x200, (s16 *)&a);
    b.vy += 0x10;
    a.vy -= 0x10;
    gOtz = RotTransPers4(&d->tip, &b, &a, &d->tail, (s32 *)&prim->x0, (s32 *)&prim->x1, (s32 *)&prim->x2, (s32 *)&prim->x3, &gGteP, &gGteFlag);
    if (!(gGteFlag & 0xFFFFE000) && gOtz > 8 && gOtz < 0x1770) {
        SetPolyFT4(prim);
        SetSemiTrans(prim, 1);
        prim->r0 = col;
        prim->g0 = col;
        prim->b0 = col;
        *(u32 *)&prim->u0 = *(u32 *)&gTexInfo[7].u0;
        *(u32 *)&prim->u1 = ((TexWords5E250 *)gTexInfo)[7].uv1c;
        *(u16 *)&prim->u2 = ((TexWords5E250 *)gTexInfo)[7].u2;
        *(u16 *)&prim->u3 = ((TexWords5E250 *)gTexInfo)[7].u3;
        prev = prim;
        prim++;
        AddPrim(gCurOt + (gOtz >> 3), prev);
        if (d->playerDamage != -1) {
            s32 sn;
            s32 cs;
            s32 mx;
            s32 my;

            s = gProjDist * 8 / gOtz;
            if (s > 0x40) {
                s = 0x40;
            }
            prim->r0 = col;
            prim->g0 = col;
            prim->b0 = col;
            SetPolyFT4(prim);
            SetSemiTrans(prim, 1);
            *(u32 *)&prim->u0 = *(u32 *)&gTexInfo[7].u0;
            *(u32 *)&prim->u1 = ((TexWords5E250 *)gTexInfo)[7].uv1c;
            *(u16 *)&prim->u2 = ((TexWords5E250 *)gTexInfo)[7].u2;
            *(u16 *)&prim->u3 = ((TexWords5E250 *)gTexInfo)[7].u3;
            ang = randRange(0x1000);
            sn = gSinTable[ang] * s >> 12;
            cs = gSinTable[(ang + 0x400) & 0xFFF] * s >> 12;
            mx = (prev->x1 + prev->x2) >> 1;
            my = (prev->y1 + prev->y2) >> 1;
            prim->x1 = mx + sn;
            prim->y1 = my + cs;
            prim->x2 = mx - sn;
            prim->y2 = my - cs;
            prim->x3 = mx + cs;
            prim->y3 = my - sn;
            prim->x0 = mx - cs;
            prim->y0 = my + sn;
            SetSemiTrans(prim, 1);
            AddPrim(gCurOt + (gOtz >> 3), prim++);
        }
    }
    gNextPrim = prim;
    d->tip.vx += (d->vel.vx << 1) * gFrameStep;
    d->tip.vy += (d->vel.vy << 1) * gFrameStep;
    d->tip.vz += (d->vel.vz << 1) * gFrameStep;
    d->tail.vx += (d->vel.vx << 1) * gFrameStep;
    d->tail.vy += (d->vel.vy << 1) * gFrameStep;
    d->tail.vz += (d->vel.vz << 1) * gFrameStep;
    if (d->playerDamage > 0) {
        if (distanceXZ(&d->tip, &gCameraPos) < 0x100 || d->life-- < 0) {
            h->hurt = d->playerDamage;
            goto kill;
        }
    } else {
        d->life -= 0x20;
    }
    if (d->hitDist == -1) {
        if (d->life >= 0) {
            return;
        }
    } else {
        d->hitDist -= gFrameStep * 160;
        if (d->hitDist >= 0) {
            return;
        }
        if (d->ownerVals != NULL) {
            if (d->owner->id == d->ownerId) {
                ((Unk80060AEC_Hit *)d->ownerVals)->hit = 2;
                ((Unk80060AEC_Hit *)d->ownerVals)->unk12 = 0;
                ((Unk80060AEC_Hit *)d->ownerVals)->unk11 = 2;
            }
            removeCurrentTask();
            return;
        }
        if (d->hitFace != 0) {
            shootFace(d->hitFace);
            d->tail.vx = d->tip.vx;
            d->tail.vy = d->tip.vy;
            d->tail.vz = d->tip.vz;
            d->vel.vx = -(d->vel.vx * randRange(0x1770)) >> 12;
            d->vel.vy = -(d->vel.vy * randRange(0x1770)) >> 12;
            d->vel.vz = -(d->vel.vz * randRange(0x1770)) >> 12;
            d->hitFace = 0;
            d->ownerVals = NULL;
            d->playerDamage = 0;
            d->hitDist = -1;
            d->life = 0x100;
            d->tip.vx += d->vel.vx * 8;
            d->tip.vy += d->vel.vy * 8;
            d->tip.vz += d->vel.vz * 8;
            return;
        }
    }
kill:
    removeCurrentTask();
}
#endif

void createBullet(SVECTOR *pos, SVECTOR *vel, struct Task *owner, s32 arg3, s16 arg4, s16 arg5, struct Task *arg6) {
    struct Task *t = (struct Task *)createTask(bulletTask, 3, 0x40);
    Unk80060AEC *d;

    if (t != NULL) {
        d = (Unk80060AEC *)t->vals;
        if (owner != NULL) {
            void *v = owner->vals;

            d->owner = owner;
            d->ownerVals = v;
            d->ownerId = owner->id;
        } else {
            d->ownerVals = NULL;
        }
        d->target = arg6;
        if (arg6 != NULL) {
            d->targetId = arg6->id;
        }
        d->playerDamage = arg5;
        if (arg5 != -1) {
            d->flashTime = 1;
        } else {
            d->flashTime = 0;
        }
        d->life = (arg5 > 0) ? 100 : 0xFF;
        d->hitFace = arg3;
        d->hitDist = arg4;
        d->tail.vx = pos->vx;
        d->tail.vy = pos->vy;
        d->tail.vz = pos->vz;
        d->muzzle.vx = pos->vx;
        d->muzzle.vy = pos->vy;
        d->muzzle.vz = pos->vz;
        d->vel.vx = vel->vx;
        d->vel.vy = vel->vy;
        d->vel.vz = vel->vz;
        d->tip.vx = pos->vx;
        d->tip.vy = pos->vy;
        d->tip.vz = pos->vz;
        d->tip.vx += d->vel.vx * 8;
        d->tip.vy += d->vel.vy * 8;
        d->tip.vz += d->vel.vz * 8;
        d->tail.vx -= d->vel.vx * 3;
        d->tail.vy -= d->vel.vy * 3;
        d->tail.vz -= d->vel.vz * 3;
    }
}

typedef struct {
    SVECTOR pts[20];
    SVECTOR vel[20];
    s16 angles[20];
    s16 sizes[20];
    s16 hitDist;
    s16 brightness;
    s16 lives[20];
    s16 decay[20];
    s32 owner;
    s32 target;
} Unk80061130;

void smokeShotTask(void) {
    s16 sxy[2];
    Unk80061130 *d = (Unk80061130 *)gCurTask->vals;
    POLY_FT4 *prim;
    POLY_FT4 *p;
    s32 otz;
    s16 size;
    s32 s;
    s32 c;
    s16 i;

    if ((u8 *)gNextPrim - gPrimStart > 0xD4DF) {
        removeCurrentTask();
        return;
    }
    SetRotMatrix(&gViewMatrix);
    SetTransMatrix(&gViewMatrix);
    addBlastAt(d, 0x100, 0x100, 0x400, 1);
    prim = gNextPrim;
    i = 20;
    while (i--) {
        d->lives[i] -= d->decay[i] * gFrameStep;
        if (d->lives[i] >= 0) {
            otz = RotTransPers(&d->pts[i], (s32 *)sxy, &gGteP, &gGteFlag);
            gOtz = otz;
            if (!(gGteFlag & 0xFFFE000) && otz > 8) {
                size = d->sizes[i] * gProjDist / otz;
                s = (gSinTable[(d->angles[i] + 0x9CA) & 0xFFF] * size) >> 12;
                c = (gSinTable[(d->angles[i] + 0xDCA) & 0xFFF] * size) >> 12;
                p = (POLY_FT4 *)gNextRawFT4;
                p->x1 = sxy[0] - s;
                p->y1 = c + sxy[1];
                p->x2 = s + sxy[0];
                p->y2 = sxy[1] - c;
                p->x3 = sxy[0] - c;
                p->y3 = sxy[1] - s;
                p->x0 = c + sxy[0];
                p->y0 = s + sxy[1];
                *(u32 *)&p->u0 = *(u32 *)&gTexInfo[9].u0;
                *(u32 *)&p->u1 = ((TexWords *)gTexInfo)[9].uv1c;
                *(u16 *)&p->u2 = ((TexWords *)gTexInfo)[9].uv2;
                *(u16 *)&p->u3 = ((TexWords *)gTexInfo)[9].uv3;
                AddPrim(gCurOt + (otz >> 3), gNextRawFT4++);
            }
            d->pts[i].vx += d->vel[i].vx * gFrameStep;
            d->pts[i].vy += d->vel[i].vy * gFrameStep;
            d->pts[i].vz += d->vel[i].vz * gFrameStep;
            gNextPrim = prim;
            d->sizes[i] = stepTowards(d->sizes[i], 0x20, 2);
        }
    }
    d->brightness -= 0x20;
    if (d->hitDist == -1) {
        if (d->brightness < 0) {
            removeCurrentTask();
        }
    } else {
        d->hitDist -= gFrameStep * 400;
        if (d->hitDist < 0) {
            if (d->owner != 0) {
                ((u8 *)d->owner)[0x10] = 2;
                ((u8 *)d->owner)[0x11] = 2;
            } else if (d->target != 0) {
                shootFace((void *)d->target);
            }
            d->hitDist = -1;
            d->brightness = 0x80;
        }
    }
}

extern SVECTOR D_800B669C;

void smokeShotTask(void);

void createSmokeShot(SVECTOR *pos, SVECTOR *rot, s32 a, s32 b, s16 c) {
    struct Task *t;
    Unk80061130 *p;
    SVECTOR v;
    SVECTOR dir;
    s16 i;
    s16 k;

    t = createTask(smokeShotTask, 3, 0x1F0);
    v = D_800B669C;
    if (t == NULL) {
        return;
    }
    p = (Unk80061130 *)t->vals;
    p->brightness = 0xFF;
    p->owner = a;
    p->target = b;
    p->hitDist = c;
    transformPointZYX(rot, &v, (SVECTOR *)&gZeroVec, &dir);
    i = 19;
    do {
        (p->pts + i)->vx = pos->vx;
        (p->pts + i)->vy = pos->vy;
        (p->pts + i)->vz = pos->vz;
        randRange(0x1000);
        (p->pts + i)->vx = pos->vx;
        (p->pts + i)->vy = pos->vy;
        (p->pts + i)->vz = pos->vz;
        k = 0x1000 - i * 0x98;
        p->vel[i].vx = (dir.vx * k) >> 12;
        p->vel[i].vy = (dir.vy * k) >> 12;
        p->vel[i].vz = (dir.vz * k) >> 12;
        p->lives[i] = c;
        p->decay[i] = (k * 25) >> 8;
        p->angles[i] = randRange(0x1000);
        p->sizes[i] = 8;
    } while (i--);
}

INCLUDE_SDATA("asm/dh2/nonmatchings/game_5E250", D_800B669C);

typedef struct {
    SVECTOR pos;
    SVECTOR vel;
    SVECTOR pts[32];
    s16 ang[32];
    s16 spin[32];
    s16 life[32];
    s16 n;
    s16 turn;
    s16 active;
    u8 pad1D6[10];
    s16 fade;
    s16 hitDist;
} Unk80061314;

void createBlastCloud(Unk8002A35C *pos, s16 arg1);

void explosiveShotTask(void) {
    Unk80061314 *d = (Unk80061314 *)gCurTask->vals;
    POLY_FT4 *prim;
    POLY_FT4 *p;
    VECTOR unused;
    SVECTOR a;
    SVECTOR b;
    s16 done = -1;
    s16 i;
    s32 old;
    s16 shade;
    s16 z;
    s16 near;
    s16 far;
    s32 dx;
    s32 dy;
    s32 dx2;
    s32 dy2;

    SetRotMatrix(&gViewMatrix);
    SetTransMatrix(&gViewMatrix);
    i = 0;
    if (d->active != 0) {
        addBlastAt(d, 0x80, 0x80, 0x200, 1);
        d->pos.vx += (d->vel.vx << 1) * gFrameStep;
        d->pos.vy += (d->vel.vy << 1) * gFrameStep;
        d->pos.vz += (d->vel.vz << 1) * gFrameStep;
        if (d->n < 31) {
            (d->pts + d->n)->vx = d->pos.vx;
            (d->pts + d->n)->vy = d->pos.vy;
            (d->pts + d->n)->vz = d->pos.vz;
            d->ang[d->n] = d->turn;
            d->spin[d->n] = randRange(0x30) + 0x10;
            d->life[d->n] = 0x80;
            d->turn += 0x100;
            d->n++;
        }
    }
    prim = (POLY_FT4 *)gNextPrim;
    p = prim;
    for (i = 0; i < d->n - 1; i++) {
        if (d->life[i] >= 0) {
            shade = d->life[i] / 2;
            d->life[i] -= gFrameStep * 4;
            gOtz = RotTransPers(&d->pts[i], (s32 *)&a, &gGteP, &gGteFlag);
            z = RotTransPers(&d->pts[i + 1], (s32 *)&b, &gGteP, &gGteFlag);
            if ((u8 *)gNextPrim - gPrimStart <= 0xD7D7 && !(gGteFlag & 0xFFFE000) && gOtz > 8) {
                SetPolyFT4(prim);
                SetSemiTrans(prim, 1);
                p->r0 = shade;
                p->g0 = shade;
                p->b0 = shade;
                near = (gProjDist << 4) / gOtz;
                dx = gSinTable[(d->ang[i] + 0x9CA) & 0xFFF] * near >> 12;
                dy = gSinTable[(d->ang[i] + 0xDCA) & 0xFFF] * near >> 12;
                far = (gProjDist << 3) / z;
                p->x1 = a.vx - dx;
                p->y1 = a.vy - dy;
                p->x3 = dx + a.vx;
                p->y3 = dy + a.vy;
                dx2 = gSinTable[(d->ang[i + 1] + 0x9CA) & 0xFFF] * far >> 12;
                dy2 = gSinTable[(d->ang[i + 1] + 0xDCA) & 0xFFF] * far >> 12;
                p->x0 = b.vx - dx2;
                p->y0 = b.vy - dy2;
                p->x2 = dx2 + b.vx;
                p->y2 = dy2 + b.vy;
                *(u32 *)&p->u0 = *(u32 *)&gTexInfo[51].u0;
                *(u32 *)&p->u1 = ((TexWords *)gTexInfo)[51].uv1c;
                *(u16 *)&p->u2 = ((TexWords *)gTexInfo)[51].uv2;
                *(u16 *)&p->u3 = ((TexWords *)gTexInfo)[51].uv3;
                done = 0;
                prim++;
                AddPrim(gCurOt + (gOtz >> 3), p++);
            }
            d->ang[i] += d->spin[i];
        }
    }
    gNextPrim = prim;
    d->fade -= 0x20;
    old = d->hitDist;
    if (old == -1) {
        if (d->fade < 0) {
            d->active = 0;
            if (done != 0) {
                removeCurrentTask();
            }
        }
    } else {
        d->hitDist -= gFrameStep * 200;
        if (d->hitDist < gFrameStep * 200) {
            createBlastCloud((Unk8002A35C *)d, -1);
            d->hitDist = -1;
            d->fade = 0;
            d->active = 0;
        }
    }
}

typedef struct {
    SVECTOR pos;
    SVECTOR rot;
    SVECTOR start;
    u8 pad18[0xF8];
    s16 unk110;
    u8 pad112[0x3E];
    s16 unk150;
    u8 pad152[0x3E];
    s16 unk190;
    u8 pad192[0x3E];
    s16 unk1D0;
    s16 unk1D2;
    s16 unk1D4;
    u8 pad1D6[8];
    s16 unk1DE;
    s16 unk1E0;
    s16 hitDist;
    void *ownerVals;
    s32 target;
    struct Task *owner;
    s32 ownerId;
} Unk800618D0;

extern void explosiveShotTask();

void createExplosiveShot(SVECTOR *pos, SVECTOR *rot, struct Task *owner, s32 a3, s16 a4) {
    Unk8003BA6C_Task *t = createTask(explosiveShotTask, 3, 0x1F4);
    SVECTOR v = {0, 0, 100};
    Unk800618D0 *d;

    if (t == NULL) {
        return;
    }
    d = (Unk800618D0 *)t->data;
    d->unk1E0 = 0xFF;
    if (owner != NULL) {
        d->ownerVals = owner->vals;
        d->owner = owner;
        d->ownerId = owner->id;
    } else {
        d->ownerVals = NULL;
    }
    d->target = a3;
    if (d->ownerVals == NULL && a3 == 0) {
        d->hitDist = -1;
    } else {
        d->hitDist = a4;
    }
    transformPointZYX(rot, &v, (SVECTOR *)&gZeroVec, &d->rot);
    d->start.vx = pos->vx;
    d->start.vy = pos->vy;
    d->start.vz = pos->vz;
    d->pos.vx = pos->vx;
    d->pos.vy = pos->vy;
    d->pos.vz = pos->vz;
    d->unk110 = d->unk1D2;
    d->unk150 = 0x20;
    d->unk190 = 0x80;
    d->unk1D4 = -1;
    d->unk1D0 = 1;
    d->unk1DE = 1;
}

INCLUDE_SDATA("asm/dh2/nonmatchings/game_5E250", D_800B66AC);

void blastCloudTask(void) {
    Unk80061F6C_Data *d = (Unk80061F6C_Data *)gCurTask->vals;
    POLY_FT4 *prim;
    POLY_FT4 *p;
    s16 sxy[2];
    s32 otz;
    s32 shade;
    s16 z;
    s16 size;
    s16 a;
    s16 b;
    s16 r;
    u16 *tex;
    s32 dx;
    s32 dy;
    s32 s;
    s32 c;
    s16 i;
    s16 t;

    t = d->blastSize + 0x20;
    d->blastSize = t;
    if (d->time < 0x200) {
        if (d->isBlast != 0) {
            addBlastAt(d, t * 2, t * 2, t * 4, 1);
        }
        damageFacesNear((Unk80058DC4 *)d, t, 2);
    }
    prim = gNextPrim;
    SetRotMatrix(&gViewMatrix);
    SetTransMatrix(&gViewMatrix);
    otz = RotTransPers((SVECTOR *)d, (s32 *)sxy, &gGteP, &gGteFlag);
    gOtz = otz;
    d->time += 0x20;
    z = gOtz;
    if (d->time > 0x280) {
        removeCurrentTask();
        return;
    }
    if (otz > 0x40 && !(gGteFlag & 0xFFFFE000) && (u8 *)gNextPrim - gPrimStart < 0xD580) {
        gOtz = otz - 0x40;
        shade = 0x80;
        if (d->time > 0x180) {
            shade = (u32)(0x280 - d->time) >> 1;
        }
        i = 15;
        p = prim;
        do {
            size = (d->velY[i] * gProjDist) / z;
            if (size > 0x40) {
                size = 0x40;
            }
            a = d->rotA[i];
            r = d->size[i];
            dx = (gSinTable[a & 0xFFF] * r * 4) >> 16;
            dy = (gSinTable[(a + 0x400) & 0xFFF] * r * 4) >> 16;
            p->x0 = (dx * gProjDist) / gOtz + sxy[0];
            p->y0 = (dy * gProjDist) / gOtz + sxy[1];
            b = d->rotB[i];
            s = (gSinTable[b & 0xFFF] * size) >> 12;
            c = (gSinTable[(b + 0x400) & 0xFFF] * size) >> 12;
            d->rotB[i] += d->spin[i];
            tex = (u16 *)&gTexInfo[7];
            *(u32 *)&p->u0 = *(u32 *)tex;
            p->x1 = s + p->x0;
            p->y1 = c + p->y0;
            p->x2 = p->x0 - s;
            p->y2 = p->y0 - c;
            p->x3 = c + p->x0;
            p->y3 = p->y0 - s;
            p->x0 = p->x0 - c;
            p->y0 = s + p->y0;
            *(u32 *)&p->u1 = ((u32 *)tex)[9];
            *(u16 *)&p->u2 = tex[4];
            *(u16 *)&p->u3 = tex[6];
            SetPolyFT4(prim);
            SetShadeTex(prim, 0);
            p->r0 = shade;
            p->g0 = shade;
            p->b0 = shade;
            SetSemiTrans(prim, 1);
            AddPrim(gCurOt + (gOtz >> 3), p++);
            prim++;
            d->size[i] += d->life[i] * gFrameStep;
            d->velY[i] += d->velZ[i] * gFrameStep;
            if (d->life[i] != 0 && d->time > 0x180) {
                d->life[i]--;
            }
        } while (i--);
        gNextPrim = prim;
    }
}

void createBlastCloud(Unk8002A35C *pos, s16 arg1) {
    struct Task *t;
    Unk80061F6C_Data *d;
    Unk801F7548 *o;
    s16 i;

    t = (struct Task *)createTask(blastCloudTask, 3, 0x218);
    o = (Unk801F7548 *)gTaskPtrs[2]->vals;
    if (gTaskPtrs[2] != NULL && t != NULL) {
        d = (Unk80061F6C_Data *)t->vals;
        d->time = 0;
        d->blastSize = 0x140;
        d->isBlast = arg1;
        d->x = pos->x;
        d->y = pos->y;
        d->z = pos->z;
        i = 15;
        gScreenShake = 0x305F;
        do {
            d->size[i] = randRange(0x10) + 0x10;
            d->rotA[i] = randRange(0x1000);
            d->rotB[i] = randRange(0x1000);
            d->spin[i] = randRange(0x40) - 0x20;
            d->life[i] = randRange(4) + 6;
            d->velX[i] = randRange(0x40) - 0x20;
            d->velY[i] = randRange(0x30) + 0x20;
            d->velZ[i] = randRange(2) + 1;
        } while (i--);
        o->shakeX = randRange(0x30) - 0x18;
        o->shakeY = randRange(0x30) - 0x18;
        o->shakeZ = randRange(0x30) - 0x18;
        playSweepSound(0x3E);
    }
}

typedef struct {
    s16 posX;
    s16 posY;
    s16 posZ;
    u8 pad6[0x9A];
    SVECTOR vel;
    u8 padA8[0xEA];
    s16 life;
    u8 pad194[0x58];
    s16 radius;
} Unk800621F0;

void shotgunBlastTask(void) {
    Unk800621F0 *p = (Unk800621F0 *)gCurTask->vals;
    s16 n = gFrameStep;

    while (n--) {
        addBlastAt(p, p->radius, p->radius >> 1, 0x800, 1);
        p->posX += p->vel.vx;
        p->posY += p->vel.vy;
        p->posZ += p->vel.vz;
        damageFacesNear((Unk80058DC4 *)p, p->radius / 2, 4);
        p->radius += 0x20;
        p->life--;
    }
    if (p->life < 0) {
        removeCurrentTask();
    }
}

extern SVECTOR D_800B66AC;

void shotgunBlastTask(void);

void createShotgunBlast(Unk8002A35C *pos) {
    struct Task *t;
    Unk800621F0 *p;
    SVECTOR v;
    SVECTOR unused;
    SVECTOR out;

    t = createTask(shotgunBlastTask, 3, 0x1F0);
    v = D_800B66AC;
    if (t != NULL) {
        p = (Unk800621F0 *)t->vals;
        p->life = 0x30;
        lookAtAngles(pos, (Unk8002A35C *)&gCameraPos, (Unk8002A35C *)&out);
        transformPointZYX(&out, &v, (SVECTOR *)&gZeroVec, &p->vel);
        p->posX = gCameraPos.vx;
        p->posY = gCameraPos.vy;
        p->posZ = gCameraPos.vz;
        p->radius = 0x200;
    }
}

s32 isFirePressed(void) {
    if (gPadTypes == 1 && (gMaskLeft[11] & gPadPressedMapped[0])) {
        return -1;
    }
    if (gPadTypes == 4) {
        if (gMaskLeft[15] & gPadPressedMapped[0]) {
            return -1;
        }
        if (gMaskLeft[17] & gPadPressedMapped[0]) {
            return -1;
        }
        if (gMaskLeft[11] & gPad2PressedMapped) {
            return -1;
        }
    }
    if (gPadTypes == 2) {
        if (gMaskLeft[12] & gPadPressedMapped[0]) {
            return -1;
        }
        if (gMaskLeft[13] & gPadPressedMapped[0]) {
            return -1;
        }
        if (gMaskLeft[11] & gPad2PressedMapped) {
            return -1;
        }
    }
    return 0;
}

INCLUDE_DATA("asm/dh2/nonmatchings/game_5E250", gCardClut);

INCLUDE_DATA("asm/dh2/nonmatchings/game_5E250", gCardIcon2);

INCLUDE_DATA("asm/dh2/nonmatchings/game_5E250", gCardIcon3);

INCLUDE_DATA("asm/dh2/nonmatchings/game_5E250", gCardIcon1);

INCLUDE_DATA("asm/dh2/nonmatchings/game_5E250", gCardPorts);

INCLUDE_DATA("asm/dh2/nonmatchings/game_5E250", D_80097358);

INCLUDE_DATA("asm/dh2/nonmatchings/game_5E250", D_8009735C);

INCLUDE_DATA("asm/dh2/nonmatchings/game_5E250", D_80097364);

INCLUDE_DATA("asm/dh2/nonmatchings/game_5E250", gCardErrorTexts);

INCLUDE_DATA("asm/dh2/nonmatchings/game_5E250", gCardStatusTexts);
