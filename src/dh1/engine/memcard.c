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

extern char D_8007B5D4[];
extern char D_8007B5E0[];
extern char D_8007B5FC[];
extern char D_8007B618[];
extern char D_8007B634[];
extern u8 D_8007B650[];
extern char D_8007B668[];
extern char D_8007B674[];
extern char D_8008A828[];
extern u8 D_8008AA08[];
extern u8 D_8008AB18[];
extern u8 D_8008AC28[];
extern u8 D_8008AD38[];
extern u8 D_8008AE48[];
extern u8 D_8008AF58[];
extern u8 D_8008B068[];
extern u8 D_8008B178[];
extern char D_800A2C44[];
extern char D_800A2C4C[];
extern long D_800A2E8C;
extern long D_800A2E94;
extern long D_800A2E9C;
extern long D_800A2EA4;
extern long D_800A2EAC;
extern long D_800A2EB4;
extern long D_800A2EBC;
extern long D_800A2EC4;
extern s16 D_800A337C;
extern char D_800A389C[];
extern struct Player D_801C1B9C;
extern u16 D_801C1E2C;
extern u16 D_801C1E2E;
extern u16 D_801C1E30;
extern u16 D_801C1E32;
extern u16 D_801C1E34;
void func_8006A290(s32, s16);
s32 func_8006A72C();
long func_8006A920(s16 chan);

INCLUDE_DATA("asm/dh1/nonmatchings/engine/memcard", D_8008A828);

INCLUDE_DATA("asm/dh1/nonmatchings/engine/memcard", D_8008A868);

INCLUDE_DATA("asm/dh1/nonmatchings/engine/memcard", D_8008A8E8);

INCLUDE_DATA("asm/dh1/nonmatchings/engine/memcard", D_8008A968);

INCLUDE_DATA("asm/dh1/nonmatchings/engine/memcard", D_8008A9E8);

INCLUDE_DATA("asm/dh1/nonmatchings/engine/memcard", D_8008AA08);

INCLUDE_DATA("asm/dh1/nonmatchings/engine/memcard", D_8008AB18);

INCLUDE_DATA("asm/dh1/nonmatchings/engine/memcard", D_8008AC28);

INCLUDE_DATA("asm/dh1/nonmatchings/engine/memcard", D_8008AD38);

INCLUDE_DATA("asm/dh1/nonmatchings/engine/memcard", D_8008AE48);

INCLUDE_DATA("asm/dh1/nonmatchings/engine/memcard", D_8008AF58);

INCLUDE_DATA("asm/dh1/nonmatchings/engine/memcard", D_8008B068);

INCLUDE_DATA("asm/dh1/nonmatchings/engine/memcard", D_8008B178);

INCLUDE_DATA("asm/dh1/nonmatchings/engine/memcard", D_8008B288);

INCLUDE_DATA("asm/dh1/nonmatchings/engine/memcard", D_8008B294);

INCLUDE_DATA("asm/dh1/nonmatchings/engine/memcard", D_8008B2A4);

INCLUDE_DATA("asm/dh1/nonmatchings/engine/memcard", D_8008B2B4);

INCLUDE_DATA("asm/dh1/nonmatchings/engine/memcard", D_8008B2C4);

INCLUDE_DATA("asm/dh1/nonmatchings/engine/memcard", D_8008B2D0);

INCLUDE_DATA("asm/dh1/nonmatchings/engine/memcard", D_8008B2DC);

INCLUDE_DATA("asm/dh1/nonmatchings/engine/memcard", D_8008B2E8);

INCLUDE_DATA("asm/dh1/nonmatchings/engine/memcard", D_8008B2F4);

INCLUDE_DATA("asm/dh1/nonmatchings/engine/memcard", D_8008B304);

INCLUDE_DATA("asm/dh1/nonmatchings/engine/memcard", D_8008B314);

INCLUDE_DATA("asm/dh1/nonmatchings/engine/memcard", D_8008B324);

INCLUDE_DATA("asm/dh1/nonmatchings/engine/memcard", D_8008B330);

INCLUDE_DATA("asm/dh1/nonmatchings/engine/memcard", D_8008B33C);

INCLUDE_DATA("asm/dh1/nonmatchings/engine/memcard", D_8008B348);

INCLUDE_DATA("asm/dh1/nonmatchings/engine/memcard", D_8008B354);

INCLUDE_DATA("asm/dh1/nonmatchings/engine/memcard", D_8008B360);

INCLUDE_DATA("asm/dh1/nonmatchings/engine/memcard", D_8008B36C);
extern void drawText(s32 x, s32 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);

INCLUDE_RODATA("asm/dh1/nonmatchings/engine/memcard", D_8007B5D4);

INCLUDE_RODATA("asm/dh1/nonmatchings/engine/memcard", D_8007B5E0);

INCLUDE_RODATA("asm/dh1/nonmatchings/engine/memcard", D_8007B5FC);

INCLUDE_RODATA("asm/dh1/nonmatchings/engine/memcard", D_8007B618);

INCLUDE_RODATA("asm/dh1/nonmatchings/engine/memcard", D_8007B634);

INCLUDE_RODATA("asm/dh1/nonmatchings/engine/memcard", D_8007B650);

INCLUDE_RODATA("asm/dh1/nonmatchings/engine/memcard", D_8007B668);

INCLUDE_RODATA("asm/dh1/nonmatchings/engine/memcard", D_8007B674);

u8 func_8006994C(u8 *data, s32 len) {
    s32 sum = 5;

    while (len != 0) {
        sum = sum + *data++ + 1;
        len--;
    }
    return sum;
}

s32 func_80069974(u8 *data, s32 len, u8 *out) {
    s32 n = 0;

    while (len > 0x400) {
        out[n++] = func_8006994C(data, 0x400);
        len -= 0x400;
        data += 0x400;
    }
    if (len != 0) {
        out[n++] = func_8006994C(data, len);
    }
    return n;
}

void openCardEvents(void) {
    StopPAD();
    StartCARD();
    _bu_init();
    func_8006B3C0();
    D_800A2E8C = OpenEvent(0xF4000001, 0x0004, 0x2000, NULL);
    D_800A2E94 = OpenEvent(0xF4000001, 0x8000, 0x2000, NULL);
    D_800A2E9C = OpenEvent(0xF4000001, 0x0100, 0x2000, NULL);
    D_800A2EA4 = OpenEvent(0xF4000001, 0x2000, 0x2000, NULL);
    func_8006B3D0();
    EnableEvent(D_800A2E8C);
    EnableEvent(D_800A2E94);
    EnableEvent(D_800A2E9C);
    EnableEvent(D_800A2EA4);
    _card_auto(0);
}

long func_80069B1C(s16 chan) {
    s32 i = 0;

    if (_card_info(chan) != 0) {
        for (; i < 120; i++) {
            if (TestEvent(D_800A2E8C) == 1) {
                return -1;
            }
            if (TestEvent(D_800A2E94) == 1) {
                return 0;
            }
            if (TestEvent(D_800A2E9C) == 1) {
                return 0;
            }
            if (TestEvent(D_800A2EA4) == 1) {
                return -1;
            }
            VSync(0);
        }
    }
    return 0;
}

void closeCardEvents(void) {
    StopCARD();
    CloseEvent(D_800A2E8C);
    CloseEvent(D_800A2E94);
    CloseEvent(D_800A2E9C);
    CloseEvent(D_800A2EA4);
    StartPAD();
}

void func_80069C3C(s32 arg0, s32 arg1) {
    func_80079E58(D_800A389C, D_8007B5D4, arg1, arg0);
    delete(D_800A389C);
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
extern McHeader D_800A357C;
extern McData D_800A377C;
extern McClut D_8008A9E8;
extern McIcon D_8008A868;
extern McIcon D_8008A8E8;
extern McIcon D_8008A968;

s32 func_80069C84(s32 arg0, u8 *data, s32 size, s32 arg3) {
    s32 n;
    s32 fd;

    pauseCdAudio();
    D_800A357C.id0 = 'S';
    D_800A357C.id1 = 'C';
    D_800A357C.type = 0x13;
    strcpy(D_800A357C.title.d, D_8008A828);
    D_800A357C.clut = D_8008A9E8;
    D_800A357C.icon[0] = D_8008A868;
    D_800A357C.icon[1] = D_8008A8E8;
    D_800A357C.icon[2] = D_8008A968;
    n = size + 0x300;
    n = n / 0x2000 * 0x2000 + ((n & 0x1FFF) ? 0x2000 : 0);
    D_800A357C.blocks = n / 0x2000 + ((n & 0x1FFF) != 0);
    D_800A377C.size = size;
    func_80069974(data, size, D_800A377C.sum);
    func_80079E58(D_800A389C, D_8007B5D4, arg3, arg0);
    fd = open(D_800A389C, 2);
    if (fd >= 0) {
        close(fd);
        resumeCdAudio();
        return 0;
    }
    fd = open(D_800A389C, (D_800A357C.blocks << 16) | 0x200);
    if (fd == -1) {
        resumeCdAudio();
        return 0;
    }
    close(fd);
    fd = open(D_800A389C, 2);
    if (fd == -1) {
        resumeCdAudio();
        return 0;
    }
    if (write(fd, &D_800A357C, 0x200) == 0x200 && write(fd, &D_800A377C, 0x100) == 0x100 && write(fd, data, size) == size) {
        close(fd);
        resumeCdAudio();
        return -1;
    }
    close(fd);
    delete(D_800A389C);
    resumeCdAudio();
    return 0;
}

void func_8006A108(s32 arg0) {
    D_800A323C = -1;
    func_8006A290(arg0, D_800A337C);
}

char *func_8006A13C(s16 arg0) {
    if (arg0 == 0) {
        if (D_800A350C->unk178A != 0) {
            return D_8007B5E0;
        }
        return D_8007B5FC;
    }
    if (D_800A350C->unk178A != 0) {
        return D_8007B618;
    }
    return D_8007B634;
}

s32 func_8006A1A8(s16 slot) {
    char *name;
    s32 fd;

    if (slot == 0) {
        name = func_8006A13C(0);
    } else {
        name = func_8006A13C(1);
    }
    fd = open(name, 1);
    if (fd == -1) {
        close(fd);
        return 0;
    }
    if (read(fd, &D_800A357C, 0x200) != 0x200) {
        close(fd);
        return 0;
    }
    close(fd);
    return -1;
}

void func_8006A248(Unk80055074 *obj) {
    func_8006A6A8();
    obj->unk18 = (s32)D_8008AC28;
    func_80054FEC(obj);
    openVblankEvent();
    resumeCdAudio();
}

void func_8006A290(s32 arg0, s16 mode) {
    Unk80055074 *obj;
    s16 card0;
    s16 card1;
    s16 port;
    s16 ok;

    closeVblankEvent();
    pauseCdAudio();
    openCardEvents();
    obj = (Unk80055074 *)arg0;
    card0 = func_80069B1C(0);
    card1 = func_80069B1C(0x10);
    D_800A337C = mode;
    if (mode == 1) {
        card1 = 0;
    } else if (mode == 2) {
        card0 = 0;
    }
    if (card0 && card1) {
        closeCardEvents();
        obj->unk18 = (s32)D_8008AB18;
    } else if (!card0 && !card1) {
        closeCardEvents();
        obj->unk18 = (s32)D_8008AD38;
    } else {
        port = (card0 == 0) << 4;
        if ((s16)func_8006A920(port) == 0) {
            closeCardEvents();
            obj->unk18 = (s32)D_8008B068;
        } else if (D_800A323C == 0 && (s16)func_8006A1A8(port) != 0) {
            closeCardEvents();
            obj->unk18 = (s32)D_8008B178;
        } else {
            D_800A323C = 0;
            func_8006A6A8();
            func_80069C3C((s32)D_8007B650, port);
            ok = func_80069C84((s32)D_8007B650, (u8 *)D_800A350C, 0x1800, port);
            closeCardEvents();
            if (ok != 0) {
                obj->unk18 = (s32)D_8008AC28;
            } else {
                obj->unk18 = (s32)D_8008AD38;
            }
        }
    }
    func_80054FEC(obj);
    openVblankEvent();
    resumeCdAudio();
}

void func_8006A468(void) {
    u8 *src = (u8 *)&D_800A350C->players[D_800A350C->unk1780];
    u8 *dst = (u8 *)&D_801C1B9C;
    u16 i;

    for (i = 0; i < 0x2F0; i++) {
        *dst++ = *src++;
    }
}

#define PAD_WAIT 0

void func_8006A4C4(void) {
    u16 *pad;
    s32 flags;
    s16 pct;
    s32 hi;

    func_8006A468();
    pad = (u16 *)&D_801D2068.unk2E.lives;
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
    D_801C1B9C.unk8 = D_801D2068.score;
    hi = ((s16 *)&D_801D2068.score)[1];
    D_801C1B9C.unkA = flags | hi;
    D_801C1B9C.unk3 = (pad[0] & 7) + (pad[5] << 3);
    D_801C1B9C.unk4 = D_800A307C;
    D_801C1B9C.unk6 = D_801D2068.unk2E.unk8 + (pad[6] << 3);
    D_801C1B9C.unk7 = D_801D2068.unk2E.unk0 + (pad[7] << 3);
    pct = (s16)D_8007C268[D_800A307C].unk0 * 100;
    if (pct != 0) {
        pct /= 19;
    }
    D_801C1B9E = pct;
    D_801C1E2C = D_800A34AC;
    D_801C1E2E = D_800A2EE8;
    D_801C1E30 = D_800A2F2C;
    D_801C1E32 = D_800A2F74;
    D_801C1E34 = D_801D2068.unk2E.unkA;
}

void func_8006A6A8(void) {
    u8 *dst = (u8 *)&D_800A350C->players[D_800A350C->unk1780];
    u8 *src = (u8 *)&D_801C1B9C;
    u16 i;

    for (i = 0; i < 0x2F0; i++) {
        *dst++ = *src++;
    }
}

void func_8006A704(s32 arg0, s16 arg1) {
    D_800A337C = arg1;
    func_8006A72C(arg0, 0);
}

typedef struct {
    void *prims[2];
    u8 pad8[8];
    void *buf[2];
    s32 unk18;
} Unk8006A72C;

#define SET_MENU(obj, menu) do { (obj)->unk18 = (s32)(menu); func_80054FEC(obj); } while (0)

s32 func_8006A72C(Unk8006A72C *obj, s32 unused) {
    char buf[128];
    s16 i = 3;
    s16 card0;
    s16 card1;
    long r;

    do {
        func_80055D9C();
        D_800A30A4 = (Unk8002CE64_Prim *)obj->buf[gFrameIndex];
        gNextPrim = obj->prims[gFrameIndex];
        drawText(160, 90, D_8007B668, 0x800, 0x400, D_800A2A5C, D_800A2A64);
        drawText(160, 120, D_8007B674, 0x800, 0x400, D_800A2A5C, D_800A2A64);
    } while (i--);
    closeVblankEvent();
    openCardEvents();
    card0 = func_80069B1C(0);
    card1 = func_80069B1C(0x10);
    if (D_800A337C == 1) {
        card1 = 0;
    } else if (D_800A337C == 2) {
        card0 = 0;
    }
    if (!card0 && !card1) {
        goto fail;
    }
    if (card0 && card1) {
        closeCardEvents();
        SET_MENU(obj, D_8008AA08);
        openVblankEvent();
        return 0;
    }
    if (card0) {
        r = format(D_800A2C44);
    } else {
        r = format(D_800A2C4C);
    }
    if (r) {
        SET_MENU(obj, D_8008AF58);
        openVblankEvent();
        closeCardEvents();
        return -1;
    }
fail:
    closeCardEvents();
    SET_MENU(obj, D_8008AE48);
    openVblankEvent();
    return 0;
}

INCLUDE_SDATA("asm/dh1/nonmatchings/engine/memcard", D_800A2C44);

INCLUDE_SDATA("asm/dh1/nonmatchings/engine/memcard", D_800A2C4C);

INCLUDE_SDATA("asm/dh1/nonmatchings/engine/memcard", D_800A2C54);

INCLUDE_SDATA("asm/dh1/nonmatchings/engine/memcard", D_800A2C5C);

INCLUDE_SDATA("asm/dh1/nonmatchings/engine/memcard", D_800A2C64);

INCLUDE_SDATA("asm/dh1/nonmatchings/engine/memcard", D_800A2C6C);

INCLUDE_SDATA("asm/dh1/nonmatchings/engine/memcard", D_800A2C74);

INCLUDE_SDATA("asm/dh1/nonmatchings/engine/memcard", D_800A2C7C);

INCLUDE_SDATA("asm/dh1/nonmatchings/engine/memcard", D_800A2C84);

INCLUDE_SDATA("asm/dh1/nonmatchings/engine/memcard", D_800A2C8C);

long func_8006A920(s16 chan) {
    unsigned char buf[128];
    s32 i = 120;

    func_8006B3C0();
    D_800A2EAC = OpenEvent(0xF0000011, 0x0004, 0x2000, NULL);
    D_800A2EB4 = OpenEvent(0xF0000011, 0x8000, 0x2000, NULL);
    D_800A2EBC = OpenEvent(0xF0000011, 0x0100, 0x2000, NULL);
    D_800A2EC4 = OpenEvent(0xF0000011, 0x2000, 0x2000, NULL);
    func_8006B3D0();
    EnableEvent(D_800A2EAC);
    EnableEvent(D_800A2EB4);
    EnableEvent(D_800A2EBC);
    EnableEvent(D_800A2EC4);
    buf[0] = 0;
    _card_read(chan, 0, buf);
    while (i--) {
        VSync(0);
    }
    if (_card_info(chan) != 0) {
        for (; i < 600; i++) {
            if (TestEvent(D_800A2EAC) == 1) {
                break;
            }
            if (TestEvent(D_800A2EB4) == 1) {
                break;
            }
            if (TestEvent(D_800A2EBC) == 1) {
                break;
            }
            if (TestEvent(D_800A2EC4) == 1) {
                break;
            }
            VSync(0);
        }
    }
    CloseEvent(D_800A2EAC);
    CloseEvent(D_800A2EB4);
    CloseEvent(D_800A2EBC);
    CloseEvent(D_800A2EC4);
    if (buf[0] != 'M' || buf[1] != 'C') {
        return 0;
    }
    return -1;
}
