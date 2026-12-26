#include "common.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "dh3/game_types.h"
#include "dh3/game.h"
#include "dh3/engine/cd_audio.h"
#include "dh3/engine/memcard.h"
#include "dh3/ui/menu.h"

s16 randRange(s32);
extern void StopPAD(void);
extern char *func_80077DC8(char *);
extern s16 drawText(s32 x, s32 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);
void removeTasksByFlags(s16 mask);
void func_80026710(s32 mask);
void func_80026158(void);

INCLUDE_RODATA("asm/dh3/nonmatchings/engine/memcard", D_80086F44);

INCLUDE_RODATA("asm/dh3/nonmatchings/engine/memcard", D_80086F50);

INCLUDE_RODATA("asm/dh3/nonmatchings/engine/memcard", D_80086F6C);

INCLUDE_RODATA("asm/dh3/nonmatchings/engine/memcard", D_80086F88);

extern u8 D_801985C4[];

void func_8006FBB0(void) {
    u8 *src = D_800B6614->maps[D_800B6614->unk1780];
    u8 *dst = D_801985C4;
    s16 i = 0x2EF;

    do {
        dst[i] = src[i];
    } while (i-- != 0);
}

extern s16 D_800B5F4C;
extern s16 D_800B640C;
extern s32 D_800B5CD0;
extern u8 D_801985DA;
extern u8 D_801985DB;
extern u8 D_801985DC;
extern u8 D_801985DE;
extern s16 D_801985E0;
extern s16 D_801985E2;
void func_8006FBB0(void);

void func_8006FC14(void) {
    func_8006FBB0();
    D_801985DB = D_800B5F4C;
    D_801985E0 = D_800B5CD0;
    D_801985E2 = D_800B5CD0 >> 16;
    D_801985DC = D_800B640C;
    D_801985DA = D_800B640C * 100 / 16;
    if (D_800B61AC > 100) {
        D_801985DE = 100;
    } else {
        D_801985DE = D_800B61AC;
    }
}

void func_8006FCD0(void) {
    u8 *src = D_801985C4;
    u8 *dst = (u8 *)D_800B6614 + D_800B6614->unk1780 * 0x2F0;
    s16 i;

    i = 0x2EF;
    do {
        dst[i] = src[i];
    } while (i--);
    D_800B61A4 = (Unk800B61A4 *)((u8 *)D_800B6614 + D_800B6614->unk1780 * 0x2F0 + 0x2D0);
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

extern long D_800B5C7C;
extern long D_800B5C84;
extern long D_800B5C8C;
extern long D_800B5C94;

void openCardEvents(void) {
    StopPAD();
    StartCARD();
    _bu_init();
    func_8007F2B4();
    D_800B5C7C = OpenEvent(0xF4000001, 0x0004, 0x2000, NULL);
    D_800B5C84 = OpenEvent(0xF4000001, 0x8000, 0x2000, NULL);
    D_800B5C8C = OpenEvent(0xF4000001, 0x0100, 0x2000, NULL);
    D_800B5C94 = OpenEvent(0xF4000001, 0x2000, 0x2000, NULL);
    func_8007F53C();
    EnableEvent(D_800B5C7C);
    EnableEvent(D_800B5C84);
    EnableEvent(D_800B5C8C);
    EnableEvent(D_800B5C94);
    _card_auto(0);
}

long isCardPresent(s16 chan) {
    s32 i = 0;

    if (_card_info(chan) != 0) {
        for (; i < 120; i++) {
            if (TestEvent(D_800B5C7C) == 1) {
                return -1;
            }
            if (TestEvent(D_800B5C84) == 1) {
                return 0;
            }
            if (TestEvent(D_800B5C8C) == 1) {
                return 0;
            }
            if (TestEvent(D_800B5C94) == 1) {
                return -1;
            }
            VSync(0);
        }
    }
    return 0;
}

void closeCardEvents(void) {
    StopCARD();
    CloseEvent(D_800B5C7C);
    CloseEvent(D_800B5C84);
    CloseEvent(D_800B5C8C);
    CloseEvent(D_800B5C94);
    StartPAD();
}

extern char D_80086F44[];
extern char D_800B6A44[];

int sprintf(char *buf, const char *fmt, ...);

void deleteCardFile(s32 arg0, s32 arg1) {
    sprintf(D_800B6A44, D_80086F44, arg1, arg0);
    delete(D_800B6A44);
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

extern McHeader D_800B6724;
extern McData D_800B6924;
extern McTitle D_80093CF4;
extern McClut D_80093CD4;
extern McIcon D_80093B54;
extern McIcon D_80093BD4;
extern McIcon D_80093C54;

extern s32 open(char *name, s32 mode);
s32 getBlockChecksums(u8 *data, s32 len, u8 *out);

s32 writeCardFile(s32 arg0, u8 *data, s32 size, s32 arg3) {
    s32 n;
    s32 fd;

    D_800B6724.id0 = 'S';
    D_800B6724.id1 = 'C';
    if (D_800B6614->unk178A != 0) {
        D_800B6724.type = 0x13;
    } else {
        D_800B6724.type = 0x11;
    }
    D_800B6724.title = D_80093CF4;
    D_800B6724.clut = D_80093CD4;
    D_800B6724.icon[0] = D_80093B54;
    D_800B6724.icon[1] = D_80093BD4;
    D_800B6724.icon[2] = D_80093C54;
    n = size + 0x300;
    n = n / 0x2000 * 0x2000 + ((n & 0x1FFF) ? 0x2000 : 0);
    D_800B6724.blocks = n / 0x2000 + ((n & 0x1FFF) != 0);
    D_800B6924.size = size;
    getBlockChecksums(data, size, D_800B6924.sum);
    sprintf(D_800B6A44, D_80086F44, arg3, arg0);
    fd = open(D_800B6A44, 2);
    if (fd >= 0) {
        close(fd);
        return 0;
    }
    fd = open(D_800B6A44, (D_800B6724.blocks << 16) | 0x200);
    if (fd == -1) {
        return 0;
    }
    close(fd);
    fd = open(D_800B6A44, 2);
    if (fd == -1) {
        return 0;
    }
    if (write(fd, &D_800B6724, 0x200) == 0x200 && write(fd, &D_800B6924, 0x100) == 0x100 && write(fd, data, size) == size) {
        close(fd);
        return -1;
    }
    close(fd);
    delete(D_800B6A44);
    return 0;
}

extern s16 D_800B616C;
extern s16 D_800B63E4;

extern void saveGame(s32, s16);

void overwriteSave(s32 arg0) {
    D_800B616C = -1;
    saveGame(arg0, D_800B63E4);
}

extern char D_80086F6C[];
extern char D_80086F50[];

char *func_800705E4(s16 slot) {
    switch (slot) {
    case 0:
        return D_80086F50;
    case 1:
    default:
        return D_80086F6C;
    }
}

s32 hasSaveFile(s16 slot) {
    char *name;
    s32 fd;

    if (slot == 0) {
        name = func_800705E4(0);
    } else {
        name = func_800705E4(1);
    }
    fd = open(name, 1);
    if (fd == -1) {
        close(fd);
        return 0;
    }
    if (read(fd, &D_800B6724, 0x200) != 0x200) {
        close(fd);
        return 0;
    }
    close(fd);
    return -1;
}

typedef struct {
    u8 pad0[0x1C];
    s32 unk1C;
} Unk80055074;

extern u8 D_80093E44[];

extern void func_8006FCD0(void);

void saveToMemory(Unk80055074 *obj) {
    func_8006FCD0();
    obj->unk1C = (s32)D_80093E44;
    func_800517F0(obj);
    openVblankEvent();
    resumeCdAudio();
}

// NON_MATCHING: order of two argument loads in the save call
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh3/nonmatchings/engine/memcard", saveGame);
#else
extern u8 D_80093DBC[];
extern u8 D_80094064[];
extern u8 D_800940EC[];
extern u8 D_80093ECC[];
long isCardPresent(s16 chan);
long isCardFormatted(s16 chan);
s32 hasSaveFile(s16 slot);

void saveGame(s32 menu, s16 mode) {
    Unk80055074 *obj;
    s16 card0;
    s16 card1;
    s32 ok;
    s32 n;
    u16 port;
    s32 slot;

    closeVblankEvent();
    pauseCdAudio();
    openCardEvents();
    obj = (Unk80055074 *)menu;
    card0 = isCardPresent(0);
    card1 = isCardPresent(0x10);
    D_800B63E4 = mode;
    if (mode == 1) {
        card1 = 0;
    } else if (mode == 2) {
        card0 = 0;
    }
    if (card0 && card1) {
        closeCardEvents();
        obj->unk1C = (s32)D_80093DBC;
    } else if (!card0 && !card1) {
        closeCardEvents();
        obj->unk1C = (s32)D_80093ECC;
    } else {
        n = card0 ? 0 : 0x10;
        port = n;
        slot = n;
        ok = isCardFormatted(port);
        if ((s16)ok == 0) {
            closeCardEvents();
            obj->unk1C = (s32)D_80094064;
        } else if (D_800B616C == 0 && (s16)hasSaveFile(port) != 0) {
            closeCardEvents();
            obj->unk1C = (s32)D_800940EC;
        } else {
            D_800B616C = 0;
            func_8006FCD0();
            deleteCardFile((s32)"BASLUS-00119DIEHARDT", slot);
            ok = writeCardFile((s32)"BASLUS-00119DIEHARDT", (u8 *)D_800B6614, 0x1800, slot);
            closeCardEvents();
            if ((s16)ok != 0) {
                obj->unk1C = (s32)D_80093E44;
            } else {
                obj->unk1C = (s32)D_80093ECC;
            }
        }
    }
    func_800517F0(obj);
    openVblankEvent();
    resumeCdAudio();
}
#endif

s32 func_800708F0(Unk800517F0 *obj, s32 arg1);

void startCardFormat(Unk800517F0 *obj, s16 arg1) {
    D_800B63E4 = arg1;
    func_800708F0(obj, 0);
}

extern u8 D_80093F54[];
extern u8 D_80093D34[];
extern u8 D_80093FDC[];

s32 func_800708F0(Unk800517F0 *obj, s32 arg1) {
    char unused[128];
    s16 a;
    s16 b;

    closeVblankEvent();
    openCardEvents();
    a = isCardPresent(0);
    b = isCardPresent(0x10);
    if (D_800B63E4 == 1) {
        b = 0;
    } else if (D_800B63E4 == 2) {
        a = 0;
    }
    if (a == 0 && b == 0) {
        closeCardEvents();
        obj->menu = D_80093F54;
        func_800517F0(obj);
        openVblankEvent();
        return 0;
    }
    if (a != 0 && b != 0) {
        closeCardEvents();
        obj->menu = D_80093D34;
        func_800517F0(obj);
        openVblankEvent();
        return 0;
    }
    if (a != 0) {
        format("bu00:");
    } else {
        format("bu10:");
    }
    obj->menu = D_80093FDC;
    func_800517F0(obj);
    openVblankEvent();
    closeCardEvents();
    return -1;
}

extern long D_800B5C9C;
extern long D_800B5CA4;
extern long D_800B5CAC;
extern long D_800B5CB4;

long isCardFormatted(s16 chan) {
    unsigned char buf[128];
    s32 i = 180;

    func_8007F2B4();
    D_800B5C9C = OpenEvent(0xF0000011, 0x0004, 0x2000, NULL);
    D_800B5CA4 = OpenEvent(0xF0000011, 0x8000, 0x2000, NULL);
    D_800B5CAC = OpenEvent(0xF0000011, 0x0100, 0x2000, NULL);
    D_800B5CB4 = OpenEvent(0xF0000011, 0x2000, 0x2000, NULL);
    func_8007F53C();
    EnableEvent(D_800B5C9C);
    EnableEvent(D_800B5CA4);
    EnableEvent(D_800B5CAC);
    EnableEvent(D_800B5CB4);
    buf[0] = 0;
    _card_read(chan, 0, buf);
    while (i--) {
        VSync(0);
    }
    if (_card_info(chan) != 0) {
        for (; i < 600; i++) {
            if (TestEvent(D_800B5C9C) == 1) {
                break;
            }
            if (TestEvent(D_800B5CA4) == 1) {
                break;
            }
            if (TestEvent(D_800B5CAC) == 1) {
                break;
            }
            if (TestEvent(D_800B5CB4) == 1) {
                break;
            }
            VSync(0);
        }
    }
    CloseEvent(D_800B5C9C);
    CloseEvent(D_800B5CA4);
    CloseEvent(D_800B5CAC);
    CloseEvent(D_800B5CB4);
    if (buf[0] != 'M' || buf[1] != 'C') {
        return 0;
    }
    return -1;
}

INCLUDE_DATA("asm/dh3/nonmatchings/engine/memcard", D_80093B54);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/memcard", D_80093BD4);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/memcard", D_80093C54);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/memcard", D_80093CD4);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/memcard", D_80093CF4);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/memcard", D_80093D34);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/memcard", D_80093DBC);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/memcard", D_80093E44);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/memcard", D_80093ECC);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/memcard", D_80093F54);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/memcard", D_80093FDC);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/memcard", D_80094064);

INCLUDE_DATA("asm/dh3/nonmatchings/engine/memcard", D_800940EC);
