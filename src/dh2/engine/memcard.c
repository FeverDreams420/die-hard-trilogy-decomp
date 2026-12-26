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
extern s32 *D_800B7088;
extern u8 D_80169FDC;

void func_80070C98(void);
void func_80070D90(void);

INCLUDE_RODATA("asm/dh2/nonmatchings/engine/memcard", D_800889D0);

INCLUDE_RODATA("asm/dh2/nonmatchings/engine/memcard", D_800889DC);

INCLUDE_RODATA("asm/dh2/nonmatchings/engine/memcard", D_800889F8);

INCLUDE_RODATA("asm/dh2/nonmatchings/engine/memcard", D_80088A14);

extern u8 D_80169FD0[];

void func_80070C98(void) {
    u8 *src = D_800B7370->maps[D_800B7370->unk1780];
    u8 *dst = D_80169FD0;
    s16 i = 0x2EF;

    do {
        dst[i] = src[i];
    } while (i-- != 0);
}

extern u8 D_80169FDD;
extern u8 D_80169FDE;
extern s16 D_80169FE2;
extern s16 D_80169FE4;

void func_80070CFC(void) {
    func_80070C98();
    D_80169FDD = D_800B6CB0;
    D_80169FE2 = D_800B6A6C;
    D_80169FE4 = D_800B6A6C >> 16;
    D_80169FDE = D_800B7430;
    D_80169FDC = D_800B7430 * 100 / 8;
}

void func_80070D90(void) {
    u8 *src = D_80169FD0;
    u8 *dst = (u8 *)D_800B7370 + D_800B7370->unk1780 * 0x2F0;
    s16 i;

    i = 0x2EF;
    do {
        dst[i] = src[i];
    } while (i--);
    D_800B6F00 = (Unk800B6F00 *)((u8 *)D_800B7370 + D_800B7370->unk1780 * 0x2F0 + 0x2B0);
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

extern long D_800B6A10;
extern long D_800B6A18;
extern long D_800B6A20;
extern long D_800B6A28;

void openCardEvents(void) {
    StopPAD();
    StartCARD();
    _bu_init();
    func_8007FD1C();
    D_800B6A10 = OpenEvent(0xF4000001, 0x0004, 0x2000, NULL);
    D_800B6A18 = OpenEvent(0xF4000001, 0x8000, 0x2000, NULL);
    D_800B6A20 = OpenEvent(0xF4000001, 0x0100, 0x2000, NULL);
    D_800B6A28 = OpenEvent(0xF4000001, 0x2000, 0x2000, NULL);
    func_8007FFB4();
    EnableEvent(D_800B6A10);
    EnableEvent(D_800B6A18);
    EnableEvent(D_800B6A20);
    EnableEvent(D_800B6A28);
    _card_auto(0);
}

long isCardPresent(s16 chan) {
    s32 i = 0;

    if (_card_info(chan) != 0) {
        for (; i < 120; i++) {
            if (TestEvent(D_800B6A10) == 1) {
                return -1;
            }
            if (TestEvent(D_800B6A18) == 1) {
                return 0;
            }
            if (TestEvent(D_800B6A20) == 1) {
                return 0;
            }
            if (TestEvent(D_800B6A28) == 1) {
                return -1;
            }
            VSync(0);
        }
    }
    return 0;
}

void closeCardEvents(void) {
    StopCARD();
    func_8007FD1C();
    CloseEvent(D_800B6A10);
    CloseEvent(D_800B6A18);
    CloseEvent(D_800B6A20);
    CloseEvent(D_800B6A28);
    func_8007FFB4();
    StartPAD();
}

extern char D_800B7818[];
extern char D_800889D0[];

int sprintf(char *buf, const char *fmt, ...);

void deleteCardFile(s32 arg0, s32 arg1) {
    sprintf(D_800B7818, D_800889D0, arg1, arg0);
    delete(D_800B7818);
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

extern McHeader D_800B74F8;
extern McData D_800B76F8;
extern McTitle D_80097DC4;
extern McClut D_80097DA4;
extern McIcon D_80097C24;
extern McIcon D_80097CA4;
extern McIcon D_80097D24;

extern s32 open(char *name, s32 mode);
s32 getBlockChecksums(u8 *data, s32 len, u8 *out);

s32 func_80071174(s32 arg0, u8 *data, s32 size, s32 arg3) {
    s32 n;
    s32 fd;

    D_800B74F8.id0 = 'S';
    D_800B74F8.id1 = 'C';
    if (D_800B7370->unk178A != 0) {
        D_800B74F8.type = 0x13;
    } else {
        D_800B74F8.type = 0x11;
    }
    D_800B74F8.title = D_80097DC4;
    D_800B74F8.clut = D_80097DA4;
    D_800B74F8.icon[0] = D_80097C24;
    D_800B74F8.icon[1] = D_80097CA4;
    D_800B74F8.icon[2] = D_80097D24;
    n = size + 0x300;
    n = n / 0x2000 * 0x2000 + ((n & 0x1FFF) ? 0x2000 : 0);
    D_800B74F8.blocks = n / 0x2000 + ((n & 0x1FFF) != 0);
    D_800B76F8.size = size;
    getBlockChecksums(data, size, D_800B76F8.sum);
    sprintf(D_800B7818, D_800889D0, arg3, arg0);
    fd = open(D_800B7818, 2);
    if (fd >= 0) {
        close(fd);
        return 0;
    }
    fd = open(D_800B7818, (D_800B74F8.blocks << 16) | 0x200);
    if (fd == -1) {
        return 0;
    }
    close(fd);
    fd = open(D_800B7818, 2);
    if (fd == -1) {
        return 0;
    }
    if (write(fd, &D_800B74F8, 0x200) == 0x200 && write(fd, &D_800B76F8, 0x100) == 0x100 && write(fd, data, size) == size) {
        close(fd);
        return -1;
    }
    close(fd);
    delete(D_800B7818);
    return 0;
}

extern s16 D_800B6EB8;
extern s16 D_800B7170;

extern void saveGame(s32, s16);

void overwriteSave(s32 arg0) {
    D_800B6EB8 = -1;
    saveGame(arg0, D_800B7170);
}

extern char D_800889F8[];
extern char D_800889DC[];

char *func_800716B4(s16 slot) {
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
        name = func_800716B4(0);
    } else {
        name = func_800716B4(1);
    }
    fd = open(name, 1);
    if (fd == -1) {
        close(fd);
        return 0;
    }
    if (read(fd, &D_800B74F8, 0x200) != 0x200) {
        close(fd);
        return 0;
    }
    close(fd);
    return -1;
}

typedef struct {
    u8 pad0[0x1C];
    s32 unk1C;
} Unk80071778;

extern u8 D_80097F3C[];

void saveToMemory(Unk80071778 *obj) {
    func_80070D90();
    obj->unk1C = (s32)D_80097F3C;
    func_8006C64C(obj);
    func_8001EA84();
    D_800B70B8 = 1;
    resumeCdAudio();
}

// NON_MATCHING: order of two argument loads in the save call
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh2/nonmatchings/engine/memcard", saveGame);
#else
extern u8 D_80097EA0[];
extern u8 D_800981AC[];
extern u8 D_80098248[];
extern u8 D_80097FD8[];
long isCardPresent(s16 chan);
long isCardFormatted(s16 chan);

void saveGame(s32 menu, s16 mode) {
    s16 card0;
    s16 card1;
    u16 port;
    s32 slot;
    s32 n;
    s32 ok;

    if (D_800B6B70 == 4) {
        D_800B70B8 = 2;
        func_80022B58();
    }
    func_8001EB30();
    pauseCdAudio();
    openCardEvents();
    card0 = isCardPresent(0);
    card1 = isCardPresent(0x10);
    D_800B7170 = mode;
    if (mode == 1) {
        card1 = 0;
    } else if (mode == 2) {
        card0 = 0;
    }
    if (card0 && card1) {
        closeCardEvents();
        ((Unk80071778 *)menu)->unk1C = (s32)D_80097EA0;
    } else if (!card0 && !card1) {
        closeCardEvents();
        ((Unk80071778 *)menu)->unk1C = (s32)D_80097FD8;
    } else {
        n = card0 ? 0 : 0x10;
        port = n;
        slot = n;
        ok = isCardFormatted(port);
        if ((s16)ok == 0) {
            closeCardEvents();
            ((Unk80071778 *)menu)->unk1C = (s32)D_800981AC;
        } else if (D_800B6EB8 == 0 && (s16)hasSaveFile(port) != 0) {
            closeCardEvents();
            ((Unk80071778 *)menu)->unk1C = (s32)D_80098248;
        } else {
            D_800B6EB8 = 0;
            func_80070D90();
            deleteCardFile((s32)"BASLUS-00119DIEHARDT", slot);
            ok = func_80071174((s32)"BASLUS-00119DIEHARDT", (u8 *)D_800B7370, 0x1800, slot);
            closeCardEvents();
            if ((s16)ok != 0) {
                ((Unk80071778 *)menu)->unk1C = (s32)D_80097F3C;
            } else {
                ((Unk80071778 *)menu)->unk1C = (s32)D_80097FD8;
            }
        }
    }
    func_8006C64C((Unk80071778 *)menu);
    func_8001EA84();
    D_800B70B8 = 1;
    resumeCdAudio();
}
#endif

extern s32 func_80071A08(Unk8006C64C *, s32);

void startCardFormat(s32 arg0, s16 arg1) {
    D_800B7170 = arg1;
    func_80071A08(arg0, 0);
}

extern u8 D_80098074[];
extern u8 D_80097E04[];
extern u8 D_80098110[];

s32 func_80071A08(Unk8006C64C *p, s32 arg1) {
    char buf[128];
    s16 a;
    s16 b;

    D_800B70B8 = 2;
    func_80022B58();
    func_8001EB30();
    openCardEvents();
    a = isCardPresent(0);
    b = isCardPresent(0x10);
    if (D_800B7170 == 1) {
        b = 0;
    } else if (D_800B7170 == 2) {
        a = 0;
    }
    if (a == 0 && b == 0) {
        closeCardEvents();
        p->unk1C = D_80098074;
    } else if (a != 0 && b != 0) {
        closeCardEvents();
        p->unk1C = D_80097E04;
    } else {
        goto error;
    }
    func_8006C64C(p);
    func_8001EA84();
    D_800B70B8 = 1;
    return 0;

error:
    if (a != 0) {
        format("bu00:");
    } else {
        format("bu10:");
    }
    p->unk1C = D_80098110;
    func_8006C64C(p);
    func_8001EA84();
    D_800B70B8 = 1;
    closeCardEvents();
}

extern long D_800B6A30;
extern long D_800B6A38;
extern long D_800B6A40;
extern long D_800B6A48;

long isCardFormatted(s16 chan) {
    unsigned char buf[128];
    s32 i = 180;

    func_8007FD1C();
    D_800B6A30 = OpenEvent(0xF0000011, 0x0004, 0x2000, NULL);
    D_800B6A38 = OpenEvent(0xF0000011, 0x8000, 0x2000, NULL);
    D_800B6A40 = OpenEvent(0xF0000011, 0x0100, 0x2000, NULL);
    D_800B6A48 = OpenEvent(0xF0000011, 0x2000, 0x2000, NULL);
    func_8007FFB4();
    EnableEvent(D_800B6A30);
    EnableEvent(D_800B6A38);
    EnableEvent(D_800B6A40);
    EnableEvent(D_800B6A48);
    buf[0] = 0;
    _card_read(chan, 0, buf);
    while (i--) {
        VSync(0);
    }
    if (_card_info(chan) != 0) {
        for (; i < 600; i++) {
            if (TestEvent(D_800B6A30) == 1) {
                break;
            }
            if (TestEvent(D_800B6A38) == 1) {
                break;
            }
            if (TestEvent(D_800B6A40) == 1) {
                break;
            }
            if (TestEvent(D_800B6A48) == 1) {
                break;
            }
            VSync(0);
        }
    }
    CloseEvent(D_800B6A30);
    CloseEvent(D_800B6A38);
    CloseEvent(D_800B6A40);
    CloseEvent(D_800B6A48);
    if (buf[0] != 'M' || buf[1] != 'C') {
        return 0;
    }
    return -1;
}

s32 func_80071D74(s32 unused, s32 slot) {
    s32 fd = open(func_800716B4(slot), 1);

    if (fd == -1) {
        return 0;
    }
    if (read(fd, &D_800B74F8, 0x200) != 0x200) {
        close(fd);
        return 0;
    }
    if (read(fd, &D_800B76F8, 0x100) != 0x100) {
        close(fd);
        return 0;
    }
    if (read(fd, D_800BDB04, D_800B76F8.size) != D_800B76F8.size) {
        close(fd);
        return 0;
    }
    close(fd);
    return 0;
}

INCLUDE_DATA("asm/dh2/nonmatchings/engine/memcard", D_80097C24);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/memcard", D_80097CA4);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/memcard", D_80097D24);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/memcard", D_80097DA4);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/memcard", D_80097DC4);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/memcard", D_80097E04);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/memcard", D_80097EA0);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/memcard", D_80097F3C);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/memcard", D_80097FD8);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/memcard", D_80098074);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/memcard", D_80098110);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/memcard", D_800981AC);

INCLUDE_DATA("asm/dh2/nonmatchings/engine/memcard", D_80098248);
