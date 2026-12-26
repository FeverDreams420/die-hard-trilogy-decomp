#include "common.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "dh2/dh2.h"
#include "dh2/map.h"
#include "dh2/game_types.h"
#include "dh2/game.h"
#include "dh2/engine/cd_audio.h"
#include "dh2/engine/memcard.h"
#include "dh2/ui/menu.h"

extern s16 D_800B6AD8;
extern s32 *gMovieImage;
extern u8 gProgressPercent;

void copyToPlayerSave(void);
void copyFromPlayerSave(void);

INCLUDE_RODATA("asm/dh2/nonmatchings/engine/memcard", D_800889D0);

INCLUDE_RODATA("asm/dh2/nonmatchings/engine/memcard", D_800889DC);

INCLUDE_RODATA("asm/dh2/nonmatchings/engine/memcard", D_800889F8);

INCLUDE_RODATA("asm/dh2/nonmatchings/engine/memcard", D_80088A14);

extern u8 gPlayerSave[];

void copyToPlayerSave(void) {
    u8 *src = gSaveData->maps[gSaveData->currentPlayer];
    u8 *dst = gPlayerSave;
    s16 i = 0x2EF;

    do {
        dst[i] = src[i];
    } while (i-- != 0);
}

extern u8 gProgressHealth;
extern u8 gProgressLevel;
extern s16 gProgressScoreLo;
extern s16 gProgressScoreHi;

void storeProgress(void) {
    copyToPlayerSave();
    gProgressHealth = gHealth;
    gProgressScoreLo = gScore;
    gProgressScoreHi = gScore >> 16;
    gProgressLevel = gLoadedLevel;
    gProgressPercent = gLoadedLevel * 100 / 8;
}

void copyFromPlayerSave(void) {
    u8 *src = gPlayerSave;
    u8 *dst = (u8 *)gSaveData + gSaveData->currentPlayer * 0x2F0;
    s16 i;

    i = 0x2EF;
    do {
        dst[i] = src[i];
    } while (i--);
    gOptions = (Unk800B6F00 *)((u8 *)gSaveData + gSaveData->currentPlayer * 0x2F0 + 0x2B0);
}

u8 getChecksum(u8 *data, s32 len) {
    s32 sum = 5;

    while (len != 0) {
        sum = sum + *data++ + 1;
        len--;
    }
    return sum;
}

u8 getChecksum(u8 *data, s32 len);

s32 getBlockChecksums(u8 *data, s32 len, u8 *out) {
    s32 n = 0;

    while (len > 0x400) {
        out[n++] = getChecksum(data, 0x400);
        len -= 0x400;
        data += 0x400;
    }
    if (len != 0) {
        out[n++] = getChecksum(data, len);
    }
    return n;
}

extern long gCardEventEnd;
extern long gCardEventError;
extern long gCardEventTimeout;
extern long gCardEventNew;

void openCardEvents(void) {
    StopPAD();
    StartCARD();
    _bu_init();
    EnterCriticalSection();
    gCardEventEnd = OpenEvent(0xF4000001, 0x0004, 0x2000, NULL);
    gCardEventError = OpenEvent(0xF4000001, 0x8000, 0x2000, NULL);
    gCardEventTimeout = OpenEvent(0xF4000001, 0x0100, 0x2000, NULL);
    gCardEventNew = OpenEvent(0xF4000001, 0x2000, 0x2000, NULL);
    ExitCriticalSection();
    EnableEvent(gCardEventEnd);
    EnableEvent(gCardEventError);
    EnableEvent(gCardEventTimeout);
    EnableEvent(gCardEventNew);
    _card_auto(0);
}

long isCardPresent(s16 chan) {
    s32 i = 0;

    if (_card_info(chan) != 0) {
        for (; i < 120; i++) {
            if (TestEvent(gCardEventEnd) == 1) {
                return -1;
            }
            if (TestEvent(gCardEventError) == 1) {
                return 0;
            }
            if (TestEvent(gCardEventTimeout) == 1) {
                return 0;
            }
            if (TestEvent(gCardEventNew) == 1) {
                return -1;
            }
            VSync(0);
        }
    }
    return 0;
}

void closeCardEvents(void) {
    StopCARD();
    EnterCriticalSection();
    CloseEvent(gCardEventEnd);
    CloseEvent(gCardEventError);
    CloseEvent(gCardEventTimeout);
    CloseEvent(gCardEventNew);
    ExitCriticalSection();
    StartPAD();
}

extern char gCardFileName[];
extern char D_800889D0[];

int sprintf(char *buf, const char *fmt, ...);

void deleteCardFile(s32 arg0, s32 arg1) {
    sprintf(gCardFileName, D_800889D0, arg1, arg0);
    delete(gCardFileName);
}

typedef struct {
    char d[64];
} McTitle;

typedef struct {
    char d[32];
} McClut;

typedef struct {
    char d[128];
} McIcon;

typedef struct {
    u8 id0;
    u8 id1;
    u8 type;
    u8 blocks;
    McTitle title;
    u8 pad44[0x1C];
    McClut clut;
    McIcon icon[3];
} McHeader;

typedef struct {
    s32 size;
    u8 sum[0xFC];
} McData;

extern McHeader gCardHeader;
extern McData gCardData;
extern McTitle gCardTitle;
extern McClut gSaveClut;
extern McIcon gSaveIcon0;
extern McIcon gSaveIcon1;
extern McIcon gSaveIcon2;

extern s32 open(char *name, s32 mode);
s32 getBlockChecksums(u8 *data, s32 len, u8 *out);

s32 writeCardFile(s32 arg0, u8 *data, s32 size, s32 arg3) {
    s32 n;
    s32 fd;

    gCardHeader.id0 = 'S';
    gCardHeader.id1 = 'C';
    if (gSaveData->usRelease != 0) {
        gCardHeader.type = 0x13;
    } else {
        gCardHeader.type = 0x11;
    }
    gCardHeader.title = gCardTitle;
    gCardHeader.clut = gSaveClut;
    gCardHeader.icon[0] = gSaveIcon0;
    gCardHeader.icon[1] = gSaveIcon1;
    gCardHeader.icon[2] = gSaveIcon2;
    n = size + 0x300;
    n = n / 0x2000 * 0x2000 + ((n & 0x1FFF) ? 0x2000 : 0);
    gCardHeader.blocks = n / 0x2000 + ((n & 0x1FFF) != 0);
    gCardData.size = size;
    getBlockChecksums(data, size, gCardData.sum);
    sprintf(gCardFileName, D_800889D0, arg3, arg0);
    fd = open(gCardFileName, 2);
    if (fd >= 0) {
        close(fd);
        return 0;
    }
    fd = open(gCardFileName, (gCardHeader.blocks << 16) | 0x200);
    if (fd == -1) {
        return 0;
    }
    close(fd);
    fd = open(gCardFileName, 2);
    if (fd == -1) {
        return 0;
    }
    if (write(fd, &gCardHeader, 0x200) == 0x200 && write(fd, &gCardData, 0x100) == 0x100 && write(fd, data, size) == size) {
        close(fd);
        return -1;
    }
    close(fd);
    delete(gCardFileName);
    return 0;
}

extern s16 gCardOverwrite;
extern s16 gCardSlot;

extern void saveGame(s32, s16);

void overwriteSave(s32 arg0) {
    gCardOverwrite = -1;
    saveGame(arg0, gCardSlot);
}

extern char D_800889F8[];
extern char D_800889DC[];

char *getSaveFileName(s16 slot) {
    switch (slot) {
    case 0:
        return D_800889DC;
    case 1:
    default:
        return D_800889F8;
    }
}

s32 hasSaveFile(s16 slot) {
    char *name;
    s32 fd;

    if (slot == 0) {
        name = getSaveFileName(0);
    } else {
        name = getSaveFileName(1);
    }
    fd = open(name, 1);
    if (fd == -1) {
        close(fd);
        return 0;
    }
    if (read(fd, &gCardHeader, 0x200) != 0x200) {
        close(fd);
        return 0;
    }
    close(fd);
    return -1;
}

typedef struct {
    u8 pad0[0x1C];
    s32 page;
} Unk80071778;

extern u8 gSavedMenu[];

void saveToMemory(Unk80071778 *obj) {
    copyFromPlayerSave();
    obj->page = (s32)gSavedMenu;
    resetMenu(obj);
    openVblankEvent();
    D_800B70B8 = 1;
    resumeCdAudio();
}

// NON_MATCHING: order of two argument loads in the save call
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh2/nonmatchings/engine/memcard", saveGame);
#else
extern u8 gChooseCardMenu[];
extern u8 gCardUnformattedMenu[];
extern u8 gOverwriteMenu[];
extern u8 gSaveFailedMenu[];
long isCardPresent(s16 chan);
long isCardFormatted(s16 chan);

void saveGame(s32 menu, s16 mode) {
    s16 card0;
    s16 card1;
    u16 port;
    s32 slot;
    s32 n;
    s32 ok;

    if (gPadTypes == 4) {
        D_800B70B8 = 2;
        initPads();
    }
    closeVblankEvent();
    pauseCdAudio();
    openCardEvents();
    card0 = isCardPresent(0);
    card1 = isCardPresent(0x10);
    gCardSlot = mode;
    if (mode == 1) {
        card1 = 0;
    } else if (mode == 2) {
        card0 = 0;
    }
    if (card0 && card1) {
        closeCardEvents();
        ((Unk80071778 *)menu)->page = (s32)gChooseCardMenu;
    } else if (!card0 && !card1) {
        closeCardEvents();
        ((Unk80071778 *)menu)->page = (s32)gSaveFailedMenu;
    } else {
        n = card0 ? 0 : 0x10;
        port = n;
        slot = n;
        ok = isCardFormatted(port);
        if ((s16)ok == 0) {
            closeCardEvents();
            ((Unk80071778 *)menu)->page = (s32)gCardUnformattedMenu;
        } else if (gCardOverwrite == 0 && (s16)hasSaveFile(port) != 0) {
            closeCardEvents();
            ((Unk80071778 *)menu)->page = (s32)gOverwriteMenu;
        } else {
            gCardOverwrite = 0;
            copyFromPlayerSave();
            deleteCardFile((s32)"BASLUS-00119DIEHARDT", slot);
            ok = writeCardFile((s32)"BASLUS-00119DIEHARDT", (u8 *)gSaveData, 0x1800, slot);
            closeCardEvents();
            if ((s16)ok != 0) {
                ((Unk80071778 *)menu)->page = (s32)gSavedMenu;
            } else {
                ((Unk80071778 *)menu)->page = (s32)gSaveFailedMenu;
            }
        }
    }
    resetMenu((Unk80071778 *)menu);
    openVblankEvent();
    D_800B70B8 = 1;
    resumeCdAudio();
}
#endif

extern s32 formatCard(Unk8006C64C *, s32);

void startCardFormat(s32 arg0, s16 arg1) {
    gCardSlot = arg1;
    formatCard(arg0, 0);
}

extern u8 D_80098074[];
extern u8 D_80097E04[];
extern u8 D_80098110[];

s32 formatCard(Unk8006C64C *p, s32 arg1) {
    char buf[128];
    s16 a;
    s16 b;

    D_800B70B8 = 2;
    initPads();
    closeVblankEvent();
    openCardEvents();
    a = isCardPresent(0);
    b = isCardPresent(0x10);
    if (gCardSlot == 1) {
        b = 0;
    } else if (gCardSlot == 2) {
        a = 0;
    }
    if (a == 0 && b == 0) {
        closeCardEvents();
        p->page = D_80098074;
    } else if (a != 0 && b != 0) {
        closeCardEvents();
        p->page = D_80097E04;
    } else {
        goto error;
    }
    resetMenu(p);
    openVblankEvent();
    D_800B70B8 = 1;
    return 0;

error:
    if (a != 0) {
        format("bu00:");
    } else {
        format("bu10:");
    }
    p->page = D_80098110;
    resetMenu(p);
    openVblankEvent();
    D_800B70B8 = 1;
    closeCardEvents();
}

extern long gCardHwEventEnd;
extern long gCardHwEventError;
extern long gCardHwEventTimeout;
extern long gCardHwEventNew;

long isCardFormatted(s16 chan) {
    unsigned char buf[128];
    s32 i = 180;

    EnterCriticalSection();
    gCardHwEventEnd = OpenEvent(0xF0000011, 0x0004, 0x2000, NULL);
    gCardHwEventError = OpenEvent(0xF0000011, 0x8000, 0x2000, NULL);
    gCardHwEventTimeout = OpenEvent(0xF0000011, 0x0100, 0x2000, NULL);
    gCardHwEventNew = OpenEvent(0xF0000011, 0x2000, 0x2000, NULL);
    ExitCriticalSection();
    EnableEvent(gCardHwEventEnd);
    EnableEvent(gCardHwEventError);
    EnableEvent(gCardHwEventTimeout);
    EnableEvent(gCardHwEventNew);
    buf[0] = 0;
    _card_read(chan, 0, buf);
    while (i--) {
        VSync(0);
    }
    if (_card_info(chan) != 0) {
        for (; i < 600; i++) {
            if (TestEvent(gCardHwEventEnd) == 1) {
                break;
            }
            if (TestEvent(gCardHwEventError) == 1) {
                break;
            }
            if (TestEvent(gCardHwEventTimeout) == 1) {
                break;
            }
            if (TestEvent(gCardHwEventNew) == 1) {
                break;
            }
            VSync(0);
        }
    }
    CloseEvent(gCardHwEventEnd);
    CloseEvent(gCardHwEventError);
    CloseEvent(gCardHwEventTimeout);
    CloseEvent(gCardHwEventNew);
    if (buf[0] != 'M' || buf[1] != 'C') {
        return 0;
    }
    return -1;
}

s32 loadSave(s32 unused, s32 slot) {
    s32 fd = open(getSaveFileName(slot), 1);

    if (fd == -1) {
        return 0;
    }
    if (read(fd, &gCardHeader, 0x200) != 0x200) {
        close(fd);
        return 0;
    }
    if (read(fd, &gCardData, 0x100) != 0x100) {
        close(fd);
        return 0;
    }
    if (read(fd, gLevelMem, gCardData.size) != gCardData.size) {
        close(fd);
        return 0;
    }
    close(fd);
    return 0;
}

INCLUDE_DATA("asm/dh2/nonmatchings/engine/memcard", gSaveIcon0);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/memcard", gSaveIcon1);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/memcard", gSaveIcon2);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/memcard", gSaveClut);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/memcard", gCardTitle);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/memcard", D_80097E04);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/memcard", gChooseCardMenu);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/memcard", gSavedMenu);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/memcard", gSaveFailedMenu);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/memcard", D_80098074);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/memcard", D_80098110);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/memcard", gCardUnformattedMenu);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/memcard", gOverwriteMenu);
