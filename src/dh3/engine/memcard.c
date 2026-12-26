#include "common.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libgpu.h"
#include "psyq/libspu.h"
#include "task.h"
#include "dh3/game_types.h"
#include "dh3/game.h"
#include "dh3/engine/cd_audio.h"
#include "dh3/engine/memcard.h"
#include "dh3/engine/system.h"
#include "dh3/engine/volume.h"
#include "dh3/ui/menu.h"
#include "dh3/ui/results.h"
#include "dh3/ui/text.h"

s16 func_80074910(s32);
extern void StopPAD(void);
extern char *func_80077DC8(char *);
extern s16 func_800758C0(s32 x, s32 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);
void func_80070DC4(void);
void func_80072A40(s16 mask);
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

u8 func_8006FD6C(u8 *data, s32 len) {
    s32 sum = 5;

    while (len != 0) {
        sum = sum + *data++ + 1;
        len--;
    }
    return sum;
}

u8 func_8006FD6C(u8 *data, s32 len);

s32 func_8006FD94(u8 *data, s32 len, u8 *out) {
    s32 n = 0;

    while (len > 0x400) {
        out[n++] = func_8006FD6C(data, 0x400);
        len -= 0x400;
        data += 0x400;
    }
    if (len != 0) {
        out[n++] = func_8006FD6C(data, len);
    }
    return n;
}

extern long D_800B5C7C;
extern long D_800B5C84;
extern long D_800B5C8C;
extern long D_800B5C94;

void func_8006FE34(void) {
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

long func_8006FF3C(s16 chan) {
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

void func_8006FFF4(void) {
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

void func_8007005C(s32 arg0, s32 arg1) {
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
s32 func_8006FD94(u8 *data, s32 len, u8 *out);

s32 func_800700A4(s32 arg0, u8 *data, s32 size, s32 arg3) {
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
    func_8006FD94(data, size, D_800B6924.sum);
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

extern void func_800706F0(s32, s16);

void func_800705B0(s32 arg0) {
    D_800B616C = -1;
    func_800706F0(arg0, D_800B63E4);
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

s32 func_80070608(s16 slot) {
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

void func_800706A8(Unk80055074 *obj) {
    func_8006FCD0();
    obj->unk1C = (s32)D_80093E44;
    func_800517F0(obj);
    func_8001F39C();
    func_8005D154();
}

// NON_MATCHING: order of two argument loads in the save call
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh3/nonmatchings/engine/memcard", func_800706F0);
#else
extern u8 D_80093DBC[];
extern u8 D_80094064[];
extern u8 D_800940EC[];
extern u8 D_80093ECC[];
long func_8006FF3C(s16 chan);
long func_80070A14(s16 chan);
s32 func_80070608(s16 slot);

void func_800706F0(s32 menu, s16 mode) {
    Unk80055074 *obj;
    s16 card0;
    s16 card1;
    s32 ok;
    s32 n;
    u16 port;
    s32 slot;

    func_8001F444();
    func_8005D194();
    func_8006FE34();
    obj = (Unk80055074 *)menu;
    card0 = func_8006FF3C(0);
    card1 = func_8006FF3C(0x10);
    D_800B63E4 = mode;
    if (mode == 1) {
        card1 = 0;
    } else if (mode == 2) {
        card0 = 0;
    }
    if (card0 && card1) {
        func_8006FFF4();
        obj->unk1C = (s32)D_80093DBC;
    } else if (!card0 && !card1) {
        func_8006FFF4();
        obj->unk1C = (s32)D_80093ECC;
    } else {
        n = card0 ? 0 : 0x10;
        port = n;
        slot = n;
        ok = func_80070A14(port);
        if ((s16)ok == 0) {
            func_8006FFF4();
            obj->unk1C = (s32)D_80094064;
        } else if (D_800B616C == 0 && (s16)func_80070608(port) != 0) {
            func_8006FFF4();
            obj->unk1C = (s32)D_800940EC;
        } else {
            D_800B616C = 0;
            func_8006FCD0();
            func_8007005C((s32)"BASLUS-00119DIEHARDT", slot);
            ok = func_800700A4((s32)"BASLUS-00119DIEHARDT", (u8 *)D_800B6614, 0x1800, slot);
            func_8006FFF4();
            if ((s16)ok != 0) {
                obj->unk1C = (s32)D_80093E44;
            } else {
                obj->unk1C = (s32)D_80093ECC;
            }
        }
    }
    func_800517F0(obj);
    func_8001F39C();
    func_8005D154();
}
#endif

s32 func_800708F0(Unk800517F0 *obj, s32 arg1);

void func_800708C8(Unk800517F0 *obj, s16 arg1) {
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

    func_8001F444();
    func_8006FE34();
    a = func_8006FF3C(0);
    b = func_8006FF3C(0x10);
    if (D_800B63E4 == 1) {
        b = 0;
    } else if (D_800B63E4 == 2) {
        a = 0;
    }
    if (a == 0 && b == 0) {
        func_8006FFF4();
        obj->menu = D_80093F54;
        func_800517F0(obj);
        func_8001F39C();
        return 0;
    }
    if (a != 0 && b != 0) {
        func_8006FFF4();
        obj->menu = D_80093D34;
        func_800517F0(obj);
        func_8001F39C();
        return 0;
    }
    if (a != 0) {
        format("bu00:");
    } else {
        format("bu10:");
    }
    obj->menu = D_80093FDC;
    func_800517F0(obj);
    func_8001F39C();
    func_8006FFF4();
    return -1;
}

INCLUDE_SDATA("asm/dh3/nonmatchings/engine/memcard", D_800B5A30);

INCLUDE_SDATA("asm/dh3/nonmatchings/engine/memcard", D_800B5A38);

extern long D_800B5C9C;
extern long D_800B5CA4;
extern long D_800B5CAC;
extern long D_800B5CB4;

long func_80070A14(s16 chan) {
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

extern RECT D_800B5A30;
extern RECT D_800B5A38;
extern s32 *D_800B632C;
extern s32 D_800B5CF4;
extern s32 D_800B5E24;

s32 func_80070C34(void) {
    RECT rect = D_800B5A30;
    RECT unused = D_800B5A38;
    s32 ret;

    DrawSync(0);
    StoreImage(&rect, (u32 *)D_800B632C);
    DrawSync(0);
    D_800B5E24 = func_80077128(D_800B632C, 0x28000);
    if (D_800B5E24 == D_800B5CF4) {
        D_800B632C = 0;
        ret = -1;
    } else {
        D_800B632C = 0;
        ret = 0;
    }
    return ret;
}

void func_80070D00(void) {
    SpuCommonAttr attr;

    attr.cd.volume.left = 0x3FFF;
    attr.cd.volume.right = 0x3FFF;
    attr.mask = 0xC0;
    SpuSetCommonAttr(&attr);
}

void func_80026710(s32);
void func_80073158(void);

void func_80070D34(void) {
    func_80026710(10);
    DrawSync(0);
    func_8001F444();
    func_80072A40(1);
    func_80073158();
    func_80068C70();
    func_800279E4(0x140);
    D_800B5E5C = D_800B636C >> 1;
    D_800B5E64 = D_800B645C >> 1;
    func_80072E40();
    func_80070D00();
}

void func_80070DC4(void) {
    D_800B5FB4 = 0;
    D_800B5D0C = 2;
    D_800B604C->args[0] = 0;
    func_80077878(5, D_800BA780);
    func_80072374(func_80052DB4, 0x48);
}

void func_80070D34(void);
void func_80077878(s16 id, u32 *buf);

void func_80070E1C(void) {
    func_80070D34();
    D_800B5FB4 = 0;
    D_800B5D0C = 2;
    D_800B604C->args[0] = 0;
    func_80077878(6, D_800BA780);
}

void func_80070E6C(void) {
    func_80070D34();
    D_800B5FB4 = 0;
    D_800B5D0C = 2;
    D_800B604C->args[0] = 0;
    func_80077878(7, D_800BA780);
}

extern s16 D_800B5728;
void func_80065C54(void);
void func_80025158(void);
void func_80025764(void);
void func_80025DA0(void);

void func_80070EBC(void) {
    func_800279E4(0x140);
    D_800B5F64++;
    D_800B5F8C++;
    D_800B604C->args[0]++;
    func_800266C8();
    if (D_800B5D0C == 3 || D_800B5D0C == 5) {
        if (D_800B658C != 0) {
            return;
        }
        func_80053AB0();
        func_80026710(0xF);
        func_80053B1C();
        func_8006F9EC();
        D_800B644C = 0x100;
        if (D_800B5D0C == 3) {
            D_800B5F8C = 0;
        }
        if (D_800B632C != NULL && (s16)func_80070C34() == 0) {
            D_800B66DC = -1;
        }
        D_800B5F54 = -1;
        func_80072A40(0x14);
        D_800B62F4 = 0;
        DrawSync(0);
        func_800279E4(0x140);
        D_800B5E5C = D_800B636C >> 1;
        D_800B5E64 = D_800B645C >> 1;
        func_80072E40();
        D_800B5F34 = D_80091708;
        D_800B6694 = 0;
        if (D_800B6504 != D_800B66DC) {
            D_800B604C->func = func_80025DA0;
        } else {
            func_80026158();
            func_8004FFE4(D_800B6504);
            func_80072DC8(func_80072374(func_80065A84, 0x58));
            func_8005D2B0();
            func_80053AB0();
            D_800B6364 = 0x18;
            func_8001F39C();
            D_800B604C->func = func_80025158;
        }
    } else if (D_800B5D0C == 9) {
        func_800258A4();
    } else {
        if (D_800B658C != 0) {
            return;
        }
        if (D_800B640C != 0) {
            if (D_800B632C != NULL && (s16)func_80070C34() == 0) {
                D_800B66DC = -1;
            }
            D_800B5FB4 = 2;
            D_800B5728 = -1;
            D_800B6554 = 2;
            func_80072374(func_80065C54, 1000);
            D_800B604C->func = func_80025764;
        } else {
            D_800B5D0C = 5;
        }
        D_800B5CD0 = 0;
        D_800B5EDC = 0;
        D_800B5F4C = 2;
        D_800B5F8C = 0;
    }
}

extern char D_80091B5C[];

s32 func_80070C34(void);

void func_800711C0(void) {
    func_800279E4(0x140);
    func_800266C8();
    func_800758C0(0xA0, 0x78, func_80077DC8(D_80091B5C), 0x800, 0x400, D_800B56D8, D_800B56E4);
    func_80051500();
    if ((D_8009730E & ((volatile s32 *)D_800B64FC)[0]) || (D_80097300 & ((volatile s32 *)D_800B64FC)[0])) {
        D_800B5F54 = 1;
    }
    if (D_800B658C == 0) {
        if (D_800B632C != NULL && (s16)func_80070C34() == 0) {
            D_800B66DC = -1;
        }
        func_80053AB0();
        func_80072A40(0x14);
        func_80026710(0xA);
        D_800B6694 = 0;
        func_8003A130();
        D_800B5FB4 = 2;
        D_800B6554 = 1;
        func_80026158();
    }
}

extern char D_80091B38[];

void func_80071308(void) {
    func_800279E4(320);
    func_800266C8();
    func_800758C0(160, 120, D_80091B38, 0x800, 0x400, D_800B56D8, D_800B56E4);
    if (D_800B658C == 0) {
        if (D_800B632C != NULL && !(s16)func_80070C34()) {
            D_800B66DC = -1;
        }
        func_80053AB0();
        func_80072A40(20);
        func_80026710(10);
        D_800B6694 = 0;
        func_8003A130();
        D_800B5FB4 = 2;
        D_800B6554 = 4;
        func_80026158();
    }
}

typedef struct {
    s16 unk0;
    s16 ang;
    s16 vel;
    s16 len;
    s16 dlen;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 amp;
    s16 unk12;
    s16 unk14;
    SVECTOR rot;
    s16 spin;
} Unk800713F4;

typedef struct {
    u8 pad0[0x114];
    s16 unk114;
    s16 pad116;
    s16 unk118;
    u8 pad11A[0x32];
    s16 unk14C;
    u8 pad14E[0x48];
    s16 unk196;
} Unk800713F4_Car;

extern s16 D_800B6128;
extern s16 D_800B61EC;
extern s16 D_80094174[];
extern void *D_801FAB4C;
extern u8 D_800B8730[];
void func_80021518();
s16 func_80074910(s32 n);

void func_800713F4(void) {
    Unk800713F4 *p = (Unk800713F4 *)D_800B604C->vals;
    LINE_F2 *line = D_800B63AC;
    DVECTOR a;
    DVECTOR b;
    s16 w;
    s16 target;
    s16 n;
    s16 d;
    s16 e;
    s16 h;
    s16 t0;
    s16 t1;
    s16 amt;

    target = -D_800B6128 + D_800B604C->args[0] + -((Unk800713F4_Car *)D_800B659C)->unk114 * 3 - ((Unk800713F4_Car *)D_800B659C)->unk118 * 2;
    if (((Unk800713F4_Car *)D_800B659C)->unk14C >= 9) {
        p->dlen = 0;
        p->len = func_8002881C(p->len, 0x48, D_800B56A2);
        p->unk14 = -1;
    } else if (p->unk14 != 0) {
        D_800B61EC = 2;
        p->unk14 = 0;
    }
    if (((Unk800713F4_Car *)D_800B659C)->unk196 != 0 || (u8 *)D_800B63AC - D_800B6334 > 0xD73FU) {
        return;
    }
    p->unkC += p->unkE;
    n = D_800B56A2;
    while (n--) {
        p->ang += p->vel;
        e = (s16)(p->ang - target) << 20 >> 20;
        if (e > 0 && p->vel > -0x40) {
            p->vel -= D_800B604C->args[1];
        }
        if (e < 0 && p->vel < 0x40) {
            p->vel += D_800B604C->args[1];
        }
        p->ang = func_8002881C(p->ang, target, 20);
    }
    if (D_800B61EC != 0) {
        if (p->dlen == 0) {
            p->dlen = func_80074910(10) + 8;
        }
        p->unkA = func_80074910(20) + 50;
        p->spin = func_80074910(0x100) - 0x80;
        d = func_80074910(0x80);
        n = p->vel - 0x40;
        p->vel = d + n;
        D_800B61EC--;
    }
    h = 0x48 - p->len;
    w = func_80071B7C(0x18, 0, (h << 12) / 0x48);
    p->len += p->dlen;
    if (p->len <= 0) {
        p->len = 0;
        p->amp = -p->amp;
        p->dlen = abs(p->dlen / 2);
        if (p->dlen < 4) {
            p->dlen = 0;
        }
    } else if (((Unk800713F4_Car *)D_800B659C)->unk14C < 8) {
        p->dlen -= D_800B56A2 * 2;
    }
    a.vx = 160;
    a.vy = -8;
    b.vx = (D_80094174[p->ang & 0xFFF] * h >> 12) + 160;
    b.vy = (D_80094174[(p->ang + 0x400) & 0xFFF] * h >> 12) - 8;
    n = 9;
    if (D_800B66DC == 12) {
        n = 12;
    }
    while (n--) {
        amt = w * p->amp;
        t0 = (n << 11) / 12;
        t1 = ((n + 1) << 11) / 12;
        line->x0 = func_80071B7C(a.vx, b.vx, t0 * 2) + (D_80094174[t0 & 0xFFF] * amt >> 12);
        line->y0 = func_80071B7C(a.vy, b.vy, t0 * 2);
        line->x1 = func_80071B7C(a.vx, b.vx, t1 * 2) + (D_80094174[t1 & 0xFFF] * amt >> 12);
        line->y1 = func_80071B7C(a.vy, b.vy, t1 * 2);
        SetLineF2(line);
        line->r0 = 200;
        line->g0 = 120;
        line->b0 = 40;
        AddPrim(D_800B62CC + 0x20, line++);
    }
    p->rot.vy += p->spin;
    p->rot.vz = -p->ang;
    D_800B63AC = line;
    if (p->rot.vy > 0x400) {
        p->spin--;
    }
    if (p->rot.vy < -0x400) {
        p->spin++;
    }
    if (D_800B66DC == 12) {
        func_80021518(D_801FAB4C, &b, &p->rot, 0x1770, p->unk12);
    } else {
        func_80021518(D_800B8730, &b, &p->rot, 0x600, p->unk12);
    }
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
} Unk80071A98;

void func_800713F4(void);

void func_80071A98(void) {
    Unk80071A98 *p = (Unk80071A98 *)D_800B604C->vals;

    p->unk10 = 1;
    p->unkC = func_80074910(0x1000);
    p->unkE = func_80074910(20) - 10;
    p->unkA = func_80074910(40);
    p->unk18 = func_80074910(0x1000) - 0x800;
    p->unk16 = 0;
    p->unk1A = 0;
    p->unk1E = func_80074910(0x100) - 0x80;
    p->unk12 = D_800B604C->args[2];
    p->unk2 = 0;
    p->unk4 = func_80074910(0x20);
    p->unk6 = 0;
    p->unk8 = 0;
    D_800B604C->func = func_800713F4;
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
