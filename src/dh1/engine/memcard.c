#include "common.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/strings.h"
#include "dh1/gun.h"
#include "dh1/menu.h"
#include "dh1/prim.h"
#include "dh1/psyq.h"
#include "dh1/state.h"
#include "dh1/actor/spawn.h"
#include "dh1/engine/memcard.h"
#include "dh1/gfx/draw.h"
#include "dh1/gfx/model.h"
#include "dh1/level/level_flow.h"
#include "dh1/main.h"
#include "dh1/object/level_object.h"
#include "dh1/ui/hud.h"
#include "dh1/ui/menu.h"
#include "dh1/ui/text.h"

extern char gSaveTitle[];
extern MenuPage gFormatCardMenu;
extern MenuPage gChooseCardMenu;
extern MenuPage gSavedMenu;
extern MenuPage gSaveFailedMenu;
extern MenuPage gFormatFailedMenu;
extern MenuPage gCardFormattedMenu;
extern MenuPage gCardUnformattedMenu;
extern MenuPage gOverwriteMenu;
extern long gCardEventEnd;
extern long gCardEventError;
extern long gCardEventTimeout;
extern long gCardEventNew;
extern long gCardHwEventEnd;
extern long gCardHwEventError;
extern long gCardHwEventTimeout;
extern long gCardHwEventNew;
extern s16 gCardSlot;
extern char gCardFileName[];
extern struct Player gPlayerSave;
extern u16 gSaveFloorHostages;
extern u16 gSaveFloorFreed;
extern u16 gSaveHostagesSeen;
extern u16 gSaveHostagesFreed;
extern u16 gSaveAmmo;
void saveGame(s32, s16);
s32 formatCard();
long isCardFormatted(s16 chan);

u8 getChecksum(u8 *data, s32 len) {
    s32 sum = 5;

    while (len != 0) {
        sum = sum + *data++ + 1;
        len--;
    }
    return sum;
}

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
    CloseEvent(gCardEventEnd);
    CloseEvent(gCardEventError);
    CloseEvent(gCardEventTimeout);
    CloseEvent(gCardEventNew);
    StartPAD();
}

void deleteCardFile(s32 name, s32 chan) {
    sprintf(gCardFileName, "bu%02X:%s", chan, name);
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
extern McClut gSaveClut;
extern McIcon gSaveIcon0;
extern McIcon gSaveIcon1;
extern McIcon gSaveIcon2;

s32 writeCardFile(s32 name, u8 *data, s32 size, s32 chan) {
    s32 n;
    s32 fd;

    pauseCdAudio();
    gCardHeader.id0 = 'S';
    gCardHeader.id1 = 'C';
    gCardHeader.type = 0x13;
    strcpy(gCardHeader.title.d, gSaveTitle);
    gCardHeader.clut = gSaveClut;
    gCardHeader.icon[0] = gSaveIcon0;
    gCardHeader.icon[1] = gSaveIcon1;
    gCardHeader.icon[2] = gSaveIcon2;
    n = size + 0x300;
    n = n / 0x2000 * 0x2000 + ((n & 0x1FFF) ? 0x2000 : 0);
    gCardHeader.blocks = n / 0x2000 + ((n & 0x1FFF) != 0);
    gCardData.size = size;
    getBlockChecksums(data, size, gCardData.sum);
    sprintf(gCardFileName, "bu%02X:%s", chan, name);
    fd = open(gCardFileName, 2);
    if (fd >= 0) {
        close(fd);
        resumeCdAudio();
        return 0;
    }
    fd = open(gCardFileName, (gCardHeader.blocks << 16) | 0x200);
    if (fd == -1) {
        resumeCdAudio();
        return 0;
    }
    close(fd);
    fd = open(gCardFileName, 2);
    if (fd == -1) {
        resumeCdAudio();
        return 0;
    }
    if (write(fd, &gCardHeader, 0x200) == 0x200 && write(fd, &gCardData, 0x100) == 0x100 && write(fd, data, size) == size) {
        close(fd);
        resumeCdAudio();
        return -1;
    }
    close(fd);
    delete(gCardFileName);
    resumeCdAudio();
    return 0;
}

void overwriteSave(s32 menu) {
    gCardOverwrite = -1;
    saveGame(menu, gCardSlot);
}

char *getSaveFileName(s16 slot) {
    if (slot == 0) {
        if (gSaveData->usRelease != 0) {
            return "bu00:BASLUS-00119DIEHARDT";
        }
        return "bu00:BASLES-00445DIEHARDT";
    }
    if (gSaveData->usRelease != 0) {
        return "bu10:BASLUS-00119DIEHARDT";
    }
    return "bu10:BASLES-00445DIEHARDT";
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

void saveToMemory(MenuScreen *obj) {
    storePlayerSave();
    obj->page = (s32)&gSavedMenu;
    resetMenu(obj);
    openVblankEvent();
    resumeCdAudio();
}

void saveGame(s32 menu, s16 mode) {
    MenuScreen *obj;
    s16 card0;
    s16 card1;
    s16 port;
    s16 ok;

    closeVblankEvent();
    pauseCdAudio();
    openCardEvents();
    obj = (MenuScreen *)menu;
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
        obj->page = (s32)&gChooseCardMenu;
    } else if (!card0 && !card1) {
        closeCardEvents();
        obj->page = (s32)&gSaveFailedMenu;
    } else {
        port = (card0 == 0) << 4;
        if ((s16)isCardFormatted(port) == 0) {
            closeCardEvents();
            obj->page = (s32)&gCardUnformattedMenu;
        } else if (gCardOverwrite == 0 && (s16)hasSaveFile(port) != 0) {
            closeCardEvents();
            obj->page = (s32)&gOverwriteMenu;
        } else {
            gCardOverwrite = 0;
            storePlayerSave();
            deleteCardFile((s32)"BASLUS-00119DIEHARDT", port);
            ok = writeCardFile((s32)"BASLUS-00119DIEHARDT", (u8 *)gSaveData, 0x1800, port);
            closeCardEvents();
            if (ok != 0) {
                obj->page = (s32)&gSavedMenu;
            } else {
                obj->page = (s32)&gSaveFailedMenu;
            }
        }
    }
    resetMenu(obj);
    openVblankEvent();
    resumeCdAudio();
}

void loadPlayerSave(void) {
    u8 *src = (u8 *)&gSaveData->players[gSaveData->currentPlayer];
    u8 *dst = (u8 *)&gPlayerSave;
    u16 i;

    for (i = 0; i < 0x2F0; i++) {
        *dst++ = *src++;
    }
}

#define PAD_WAIT 0

void updatePlayerSave(void) {
    u16 *pad;
    s32 flags;
    s16 pct;
    s32 hi;

    loadPlayerSave();
    pad = (u16 *)&gGameState.status.lives;
    if (PAD_WAIT) {
        while (pad[0] & 8) {
        }
    }
    flags = 0;
    if (pad[0] & 8) {
        flags |= -0x8000;
    }
    if (pad[5] & 0x20) {
        flags |= 0x4000;
    }
    if (pad[6] & 0x20) {
        flags |= 0x2000;
    }
    if (pad[7] & 0x20) {
        flags |= 0x1000;
    }
    gPlayerSave.scoreLow = gGameState.score;
    hi = ((s16 *)&gGameState.score)[1];
    gPlayerSave.scoreHigh = flags | hi;
    gPlayerSave.lives = (pad[0] & 7) + (pad[5] << 3);
    gPlayerSave.level = gLevel;
    gPlayerSave.weapon = gGameState.status.weapon + (pad[6] << 3);
    gPlayerSave.armour = gGameState.status.armour + (pad[7] << 3);
    pct = (s16)gLevelInfo[gLevel].progress * 100;
    if (pct != 0) {
        pct /= 19;
    }
    gPlayerSavePercent = pct;
    gSaveFloorHostages = gFloorHostages;
    gSaveFloorFreed = gFloorHostagesFreed;
    gSaveHostagesSeen = gHostagesSeen;
    gSaveHostagesFreed = gHostagesFreed;
    gSaveAmmo = gGameState.status.ammo;
}

void storePlayerSave(void) {
    u8 *dst = (u8 *)&gSaveData->players[gSaveData->currentPlayer];
    u8 *src = (u8 *)&gPlayerSave;
    u16 i;

    for (i = 0; i < 0x2F0; i++) {
        *dst++ = *src++;
    }
}

void startCardFormat(s32 menu, s16 slot) {
    gCardSlot = slot;
    formatCard(menu, 0);
}

typedef struct {
    void *prims[2];
    u8 pad8[8];
    void *buf[2];
    s32 menu;
} CardPrompt;

#define SET_MENU(obj, m) do { (obj)->menu = (s32)(m); resetMenu(obj); } while (0)

s32 formatCard(CardPrompt *obj, s32 unused) {
    char buf[128];
    s16 i = 3;
    s16 card0;
    s16 card1;
    long r;

    do {
        flipMenuFrame();
        gNextShadedFT4 = (PackedFT4 *)obj->buf[gFrameIndex];
        gNextPrim = obj->prims[gFrameIndex];
        drawText(160, 90, "PLEASE WAIT", 0x800, 0x400, gMenuSelectedTop, gMenuSelectedBottom);
        drawText(160, 120, "NOW FORMATTING", 0x800, 0x400, gMenuSelectedTop, gMenuSelectedBottom);
    } while (i--);
    closeVblankEvent();
    openCardEvents();
    card0 = isCardPresent(0);
    card1 = isCardPresent(0x10);
    if (gCardSlot == 1) {
        card1 = 0;
    } else if (gCardSlot == 2) {
        card0 = 0;
    }
    if (!card0 && !card1) {
        goto fail;
    }
    if (card0 && card1) {
        closeCardEvents();
        SET_MENU(obj, &gFormatCardMenu);
        openVblankEvent();
        return 0;
    }
    if (card0) {
        r = format("bu00:");
    } else {
        r = format("bu10:");
    }
    if (r) {
        SET_MENU(obj, &gCardFormattedMenu);
        openVblankEvent();
        closeCardEvents();
        return -1;
    }
fail:
    closeCardEvents();
    SET_MENU(obj, &gFormatFailedMenu);
    openVblankEvent();
    return 0;
}

char gGarageText[] = "GARAGE";

char gBonus1Text[] = "BONUS 1";

char gBonus2Text[] = "BONUS 2";

char gBonus3Text[] = "BONUS 3";

char gBonus4Text[] = "BONUS 4";

char gBonus5Text[] = "BONUS 5";

char gVaultText[] = "VAULT";

char gSecretText[] = "SECRET";

long isCardFormatted(s16 chan) {
    unsigned char buf[128];
    s32 i = 120;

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

/* "DieHardTrilogy" in full-width Shift-JIS, as the memory card screen shows it */
char gSaveTitle[] = "\202c\202\211\202\205\201@\202g\202\201\202\222\202\204\201@\202s\202\222\202\211\202\214\202\217\202\207\202\231\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@\201@";

McIcon gSaveIcon0 = {
#include "dh1/assets/gSaveIcon0.inc"
};

McIcon gSaveIcon1 = {
#include "dh1/assets/gSaveIcon1.inc"
};

McIcon gSaveIcon2 = {
#include "dh1/assets/gSaveIcon2.inc"
};

McClut gSaveClut = {
#include "dh1/assets/gSaveClut.inc"
};

void openMenuPage(MenuScreen *obj, s16 i);
void startCardFormat(s32 menu, s16 slot);

MenuPage gFormatCardMenu = {
    160,
    50,
    2048,
    1024,
    "FORMAT WHICH CARD",
    0,
    7,
    {
        {"LEFT", 64, {0, 0}, startCardFormat, 1, 0},
        {"RIGHT", 64, {0, 0}, startCardFormat, 2, 0},
        {"OPTIONS", 64, {0, 0}, openMenuPage, 4, 0},
    },
};

MenuPage gChooseCardMenu = {
    160,
    50,
    2048,
    1024,
    "CHOOSE A CARD",
    0,
    7,
    {
        {"LEFT", 64, {0, 0}, saveGame, 1, 0},
        {"RIGHT", 64, {0, 0}, saveGame, 2, 0},
        {"OPTIONS", 64, {0, 0}, openMenuPage, 4, 0},
    },
};

void fadeOutMenu(MenuScreen *obj);

MenuPage gSavedMenu = {
    160,
    50,
    2048,
    1024,
    "SAVED OK",
    0,
    0,
    {
        {"CONTINUE", 64, {0, 0}, fadeOutMenu, 0, 0},
        {"EXIT", 64, {0, 0}, openMenuPage, 3, 0},
        {"OPTIONS", 64, {0, 0}, openMenuPage, 4, 0},
    },
};

void saveToMemory(MenuScreen *obj);

MenuPage gSaveFailedMenu = {
    160,
    50,
    2048,
    1024,
    "SAVE FAILED",
    0,
    7,
    {
        {"SAVE TO MEMORY", 64, {0, 0}, saveToMemory, 0, 0},
        {"TRY AGAIN", 64, {0, 0}, saveGame, 0, 0},
        {"OPTIONS", 64, {0, 0}, openMenuPage, 4, 0},
    },
};

MenuPage gFormatFailedMenu = {
    160,
    60,
    2048,
    1024,
    "FORMAT FAILED",
    0,
    7,
    {
        {"TRY AGAIN", 64, {0, 0}, formatCard, 0, 0},
        {"OPTIONS", 64, {0, 0}, openMenuPage, 4, 0},
    },
};

MenuPage gCardFormattedMenu = {
    160,
    60,
    2048,
    1024,
    "CARD FORMATTED",
    0,
    7,
    {
        {"CONTINUE SAVE", 64, {0, 0}, saveGame, 0, 0},
        {"OPTIONS", 64, {0, 0}, openMenuPage, 4, 0},
    },
};

MenuPage gCardUnformattedMenu = {
    160,
    50,
    2048,
    1024,
    "CARD UNFORMATTED",
    0,
    7,
    {
        {"GIVE UP", 64, {0, 0}, fadeOutMenu, 0, 0},
        {"FORMAT CARD", 64, {0, 0}, formatCard, 0, 0},
        {"OPTIONS", 64, {0, 0}, openMenuPage, 4, 0},
    },
};

void overwriteSave(s32 menu);

MenuPage gOverwriteMenu = {
    160,
    60,
    2048,
    1024,
    "OVERWRITE OLD GAME",
    0,
    7,
    {
        {"OVERWRITE", 64, {0, 0}, overwriteSave, 0, 0},
        {"GIVE UP", 64, {0, 0}, openMenuPage, 4, 0},
    },
};

char gReceptionText[] = "RECEPTION";

char gConstruction1Text[] = "CONSTRUCTION 1";

char gConstruction2Text[] = "CONSTRUCTION 2";

char gConstruction3Text[] = "CONSTRUCTION 3";

char gOffice1Text[] = "OFFICE 1";

char gOffice2Text[] = "OFFICE 2";

char gOffice3Text[] = "OFFICE 3";

char gOffice4Text[] = "OFFICE 4";

char gMaintenance1Text[] = "MAINTENANCE 1";

char gMaintenance2Text[] = "MAINTENANCE 2";

char gMaintenance3Text[] = "MAINTENANCE 3";

char gComputers1Text[] = "COMPUTERS 1";

char gComputers2Text[] = "COMPUTERS 2";

char gComputers3Text[] = "COMPUTERS 3";

char gExecutive1Text[] = "EXECUTIVE 1";

char gExecutive2Text[] = "EXECUTIVE 2";

char gBallroomText[] = "BALLROOM";

char gExtraLifeText[] = "EXTRA LIFE";
