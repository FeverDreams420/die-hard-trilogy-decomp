#include "common.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "dh2/dh2.h"
#include "dh2/movie.h"
#include "dh2/game_types.h"
#include "dh2/game.h"
#include "dh2/engine/memcard.h"
#include "dh2/engine/sound.h"
#include "dh2/engine/system.h"
#include "dh2/game_46C30.h"
#include "dh2/gfx/transform.h"
#include "dh2/level/level_setup.h"
#include "dh2/ui/menu.h"
#include "dh2/ui/results.h"
#include "dh2/ui/text.h"

extern char *D_800967C8[];

void func_8003D2B4(void);
void func_8003D6D4(void);
void func_80020560(s32 arg0);
void func_80020634(void);

INCLUDE_SDATA("asm/dh2/nonmatchings/level/level_setup", D_800B645C);

INCLUDE_SDATA("asm/dh2/nonmatchings/level/level_setup", D_800B6460);

s16 func_8003BE74(POLY_FT4 *p) {
    s32 d;
    s32 n;
    s32 dx;
    s32 dv;
    s32 sx;
    s32 sv;
    s32 den;

    if (p->y0 < 0 && p->y1 < 0 && p->y2 < 0 && p->y3 < 0) {
        return 2;
    }
    if (p->y0 < 0 && p->y1 < 0) {
        if (p->y2 < 0) {
            d = p->y3 - p->y2;
            if (d != 0) {
                d = (p->y2 << 16) / d;
                p->u2 -= d >> 11;
                p->x2 = p->x2 - ((p->x3 - p->x2) * d >> 16) - 1;
            }
            d = p->y3 - p->y1;
            if (d != 0) {
                d = (p->y1 << 16) / d;
                p->v1 -= d >> 11;
                p->x1 = p->x1 - ((p->x3 - p->x1) * d >> 16) + 1;
            }
            p->y1 = 0;
            p->y2 = 0;
            p->x0 = p->x3;
            p->y0 = p->y3;
            p->u0 = p->u3;
            p->v0 = p->v3;
            return 1;
        }
        if (p->y3 < 0) {
            d = p->y2 - p->y3;
            if (d != 0) {
                d = (p->y3 << 16) / d;
                p->u3 += d >> 11;
                p->x3 = p->x3 - ((p->x2 - p->x3) * d >> 16) + 1;
            }
            d = p->y2 - p->y0;
            if (d != 0) {
                d = (p->y0 << 16) / d;
                p->v0 -= d >> 11;
                p->x0 = p->x0 - ((p->x2 - p->x0) * d >> 16) - 1;
            }
            p->y3 = 0;
            p->y0 = 0;
            p->x1 = p->x3;
            p->y1 = p->y3;
            p->u1 = p->u3;
            p->v1 = p->v3;
            return 1;
        }
        d = p->y2 - p->y0;
        if (d != 0) {
            d = (p->y0 << 16) / d;
            p->x0 = p->x0 - ((p->x2 - p->x0) * d >> 16) - 1;
            if (p->v0 < 0xE0) {
                p->v0 -= d >> 11;
            } else {
                p->v0 -= d >> 11;
                if (p->v0 < 0x20) {
                    p->v0 = 0xFF;
                }
            }
        }
        d = p->y3 - p->y1;
        if (d != 0) {
            d = (p->y1 << 16) / d;
            p->x1 = p->x1 - ((p->x3 - p->x1) * d >> 16) + 1;
            if (p->v1 < 0xE0) {
                p->v1 -= d >> 11;
            } else {
                p->v1 -= d >> 11;
                if (p->v1 < 0x20) {
                    p->v1 = 0xFF;
                }
            }
        }
        p->y1 = 0;
        p->y0 = 0;
        if (p->y2 > 240 && p->y3 > 240) {
            n = p->y2 - 240;
            dx = (p->x0 - p->x2) << 16;
            den = p->y0 - p->y2;
            dv = (p->v0 - p->v2) << 16;
            if (den != 0) {
                sx = dx / den;
                sv = dv / den;
            } else {
                sx = 0;
                sv = 0;
            }
            p->x2 -= sx * n >> 16;
            p->y2 = 240;
            p->v2 -= sv * n >> 16;
            n = p->y3 - 240;
            dx = (p->x1 - p->x3) << 16;
            den = p->y1 - p->y3;
            dv = (p->v1 - p->v3) << 16;
            if (den != 0) {
                sx = dx / den;
                sv = dv / den;
            } else {
                sx = 0;
                sv = 0;
            }
            p->x3 -= sx * n >> 16;
            p->y3 = 240;
            p->v3 -= sv * n >> 16;
            return 0;
        }
        return 0;
    }
    if (p->y2 < 0 && p->y3 < 0) {
        if (p->y0 < 0) {
            d = p->y1 - p->y0;
            if (d != 0) {
                d = (p->y0 << 16) / d;
                p->u0 -= d >> 11;
                p->x0 = p->x0 - ((p->x1 - p->x0) * d >> 16) + 1;
            }
            d = p->y1 - p->y3;
            if (d != 0) {
                d = (p->y3 << 16) / d;
                p->v3 += d >> 11;
                p->x3 = p->x3 - ((p->x1 - p->x3) * d >> 16) - 1;
            }
            p->y3 = 0;
            p->y0 = 0;
            p->x2 = p->x3;
            p->y2 = p->y3;
            p->u2 = p->u3;
            p->v2 = p->v3;
            return 1;
        }
        if (p->y1 < 0) {
            d = p->y0 - p->y1;
            if (d != 0) {
                d = (p->y1 << 16) / d;
                p->u1 += d >> 11;
                p->x1 = p->x1 - ((p->x0 - p->x1) * d >> 16) - 1;
            }
            d = p->y0 - p->y2;
            if (d != 0) {
                d = (p->y2 << 16) / d;
                p->v2 += d >> 11;
                p->x2 = p->x2 - ((p->x0 - p->x2) * d >> 16) + 1;
            }
            p->y2 = 0;
            p->y1 = 0;
            return 1;
        }
        d = p->y0 - p->y2;
        if (d != 0) {
            d = (p->y2 << 16) / d;
            p->v2 += d >> 11;
            p->x2 = p->x2 - ((p->x0 - p->x2) * d >> 16) + 1;
        }
        d = p->y1 - p->y3;
        if (d != 0) {
            d = (p->y3 << 16) / d;
            p->v3 += d >> 11;
            p->x3 = p->x3 - ((p->x1 - p->x3) * d >> 16) - 1;
        }
        p->y3 = 0;
        p->y2 = 0;
        if (p->y0 > 240 && p->y1 > 240) {
            n = p->y0 - 240;
            dx = (p->x2 - p->x0) << 12;
            den = p->y2 - p->y0;
            dv = (p->v2 - p->v0) << 12;
            if (den != 0) {
                sx = dx / den;
                sv = dv / den;
            } else {
                sx = 0;
                sv = 0;
            }
            p->x0 -= sx * n / 4096;
            p->y0 = 240;
            p->v0 -= sv * n / 4096;
            n = p->y1 - 240;
            dx = (p->x3 - p->x1) << 12;
            den = p->y3 - p->y1;
            dv = (p->v3 - p->v1) << 12;
            if (den != 0) {
                sx = dx / den;
                sv = dv / den;
            } else {
                sx = 0;
                sv = 0;
            }
            p->x1 -= sx * n / 4096;
            p->y1 = 240;
            p->v1 -= sv * n / 4096;
        }
        return 0;
    }
    if (p->y1 < 0 && p->y3 < 0) {
        d = p->y0 - p->y1;
        if (d != 0) {
            d = (p->y1 << 16) / d;
            p->u1 += d >> 11;
            p->x1 = p->x1 - ((p->x0 - p->x1) * d >> 16) - 1;
        }
        d = p->y2 - p->y3;
        if (d != 0) {
            d = (p->y3 << 16) / d;
            p->u3 += d >> 11;
            p->x3 = p->x3 - ((p->x2 - p->x3) * d >> 16) + 1;
        }
        p->y3 = 0;
        p->y1 = 0;
        return 0;
    }
    if (p->y0 < 0 && p->y2 < 0) {
        d = p->y1 - p->y0;
        if (d != 0) {
            d = (p->y0 << 16) / d;
            p->u0 -= d >> 11;
            p->x0 = p->x0 - ((p->x1 - p->x0) * d >> 16) + 1;
        }
        d = p->y3 - p->y2;
        if (d != 0) {
            d = (p->y2 << 16) / d;
            p->u2 -= d >> 11;
            p->x2 = p->x2 - ((p->x3 - p->x2) * d >> 16) - 1;
        }
        p->y0 = 0;
        p->y2 = 0;
    }
    return 0;
}

extern s32 *D_800B6DF0;

void func_8003CC44(void) {
    D_800B6DF0 = D_800B71F0;
    D_800B71F0 = (s32 *)((u8 *)D_800B71F0 + func_8007270C(D_800B7430 + 0x35));
    D_800B63AC = 0;
    D_800B6C10 = 100;
    D_800B6B08 = 6;
    DrawSync(0);
    func_8007345C();
}

extern s32 *D_800B6AE8;
extern s32 D_800B6A88;

void func_8003D10C(void);

void func_8003CCC0(void) {
    D_800B71F0 = (s32 *)func_80024F60((s32)D_800B71F0);
    D_800B6AE8 = getPackEntry(D_800B6BC8, 3);
    D_800B7288 = 0;
    D_800B7038 = D_800B71F0;
    getPackEntrySize(D_800B6BC8, 3);
    D_800B6A88 = 0x6B80;
    D_800B71B8 = (Unk800462F0_Mesh *)D_800B7038;
    D_800B71F0 = (s32 *)func_80024F4C((s32)D_800B71F0, 0x6B80);
    D_800B6DE0->saved = D_800B6DE0->func;
    if (D_800B6DE0->func == D_800B7350) {
        TRAP();
    } else {
        D_800B6DE0->func = func_8003D10C;
    }
}

void func_8003CD9C(void) {
    D_800B71F0 = (s32 *)func_80024F60((s32)D_800B71F0);
    D_800B6AE8 = getPackEntry(D_800B6BC8, 4);
    D_800B7288 = 0;
    D_800B7038 = D_800B71F0;
    D_800B6A88 = getPackEntrySize(D_800B6BC8, 4) + 0x80;
    D_800B7100 = (u8 *)D_800B71F0;
    D_800B71F0 = (s32 *)func_80024F4C((s32)D_800B71F0, D_800B6A88);
    D_800B6DE0->saved = D_800B6DE0->func;
    if (D_800B6DE0->func == D_800B7350) {
        TRAP();
    } else {
        D_800B6DE0->func = func_8003D10C;
    }
}

void func_8003CE70(void) {
    D_800B71F0 = (s32 *)func_80024F60((s32)D_800B71F0);
    D_800B6AE8 = getPackEntry(D_800B6BC8, 1);
    D_800B7288 = 0;
    D_800B7038 = D_800B71F0;
    D_800B6A88 = getPackEntrySize(D_800B6BC8, 1) + 0x80;
    D_800B6E70 = (Unk800462F0_Obj *)D_800B71F0;
    D_800B71F0 = (s32 *)func_80024F4C((s32)D_800B71F0, D_800B6A88);
    D_800B6DE0->saved = D_800B6DE0->func;
    if (D_800B6DE0->func == D_800B7350) {
        TRAP();
    } else {
        D_800B6DE0->func = func_8003D10C;
    }
}

void func_8003CF44(void) {
}

extern s32 *D_800B7328;

void func_8003CF4C(void) {
    s16 *p = (s16 *)D_800B6DE0->vals;

    D_800BD634 = 7;
    D_800BD632 = 10;
    switch (*p) {
    case 0:
        D_800B73C8 = 4;
        D_800B6C10 = 30;
        func_80026464();
        break;
    case 1:
        D_800B73C8 = 5;
        D_800B6C10 = 40;
        func_8003CCC0();
        break;
    case 2:
        D_800B73C8 = 6;
        func_8003CD9C();
        break;
    case 3:
        D_800B73C8 = 7;
        func_8003CE70();
        break;
    case 8:
        D_800B73C8 = 8;
        D_800B6C10 = 50;
        func_80020560((s32)getPackEntry(D_800B6BC8, 8));
        break;
    case 9:
        D_800B73C8 = 9;
        D_800B6C10 = 75;
        D_800B7328 = D_800B71F0;
        func_80072B00(D_800B71F0, D_800B7430 + 0x35);
        D_800B72C8 = func_8003CC44;
        if (D_800B6DE0->func == D_800B7350) {
            TRAP();
        } else {
            D_800B6DE0->func = loadFileTask;
        }
        return;
    }
    (*p)++;
}

void func_8003D10C(void) {
    s32 n = D_800B6A88 - D_800B7288;
    u16 count;

    if (n < 0x1000) {
        count = n >> 2;
    } else {
        count = 0x400;
    }
    while (count--) {
        *D_800B7038++ = *D_800B6AE8++;
    }
    D_800B7288 += 0x1000;
    if (D_800B7288 >= D_800B6A88) {
        if (D_800B6DE0->func == D_800B7350) {
            TRAP();
        } else {
            D_800B6DE0->func = D_800B6DE0->saved;
        }
    }
}

extern s16 D_800B7220;

void func_800326FC(s32 *p);

void func_8003D1F8(s16 arg) {
    func_8002625C();
    if (D_800B73D0 == 0) {
        D_800B73D0 = -1;
        func_800326FC(D_800B6DF0);
        func_80020634();
    }
    func_80070CFC();
    if (D_801F77E8[0].unk22 != 0) {
        func_8004A8EC(&D_801F77E8[0]);
    }
    if (D_801F77E8[1].unk22 != 0) {
        func_8004A8EC(&D_801F77E8[1]);
    }
    D_800B7220 = arg;
    func_80066474();
    func_800234D8();
}

/* Colour component `n` steps per frame round the sine table, 0..0xFE. */
#define PULSE(n) ((D_800982E4[(D_800B6CC8 * (n)) & 0xFFF] * 0x7F >> 12) + 0x7F)

void func_8003D2B4(void) {
    u8 c0[4];
    u8 c1[4];
    s16 scale;

    c0[0] = PULSE(32);
    c0[1] = PULSE(38);
    c0[2] = PULSE(12);
    c1[0] = PULSE(20);
    c1[1] = PULSE(10);
    c1[2] = PULSE(36);
    if (D_800B6DE0->args[1] < 0x10) {
        scale = func_80072734(0x4000, 0x800, D_800B6DE0->args[1] << 8);
    } else {
        scale = 0x800;
    }
    if (D_800B6DE0->args[1] <= 0x20 || (D_800B6CC8 & 8)) {
        func_80076478(D_800B70E8 / 2, 0x46, func_80078980(D_800967C8[D_800B6DE0->args[0]]), scale, 0x400, c0, c1);
    }
    D_800B6DE0->args[1] += D_800B639E;
    if (D_800B6DE0->args[1] > 0x48) {
        D_800B7188 = 0;
        func_8007345C();
    }
}

void func_8003D51C(s16 arg0) {
    if (D_800B7188 == 0) {
        D_800B7188 = -1;
        D_800B6C60[0] = arg0;
        D_800B6C60[1] = 0;
        func_8007307C(func_8003D2B4, 0x10, 0);
    }
}

void func_8003D570(s32 n) {
    D_800B6C48 += n;
}

void func_8003D590(s32 delta) {
    delta += D_800B6A6C;
    if (delta < 0) {
        D_800B6A6C = 0;
    } else {
        D_800B6A6C = delta;
    }
}

extern Color4 D_800B645C;
extern Color4 D_800B6460;

void func_8003D5C8(void) {
    Color4 top = D_800B645C;
    Color4 bottom = D_800B6460;
    s32 d;

    drawPaddedNumber(D_800B70E8 >> 1, 0x1C, D_800B6A6C, 3000, 800, top.c, bottom.c, 10);
    if (D_800B6C48 != 0) {
        d = D_800B6C48 / 2;
        if (d == 0) {
            d = D_800B6C48 > 0 ? 1 : -1;
        }
        if (d + D_800B6A6C < 0) {
            D_800B6A6C = 0;
        } else {
            D_800B6A6C = d + D_800B6A6C;
        }
        D_800B6C48 -= d;
    }
}

extern s16 D_800B641A;
extern s16 D_800B6418;
extern SVECTOR D_800B6F18;
extern SVECTOR D_800B6F20;

void func_8003D6D4(void) {
    D_800B641A = func_80072734(0x400, 0x1000, D_800B6F00->unk6);
    D_800B6418 = func_80072734(0x200, 0x960, D_800B6F00->unk4);
    func_8006C8E4(&D_800B6F18, &D_800B6F20, D_800B6F00->unk12);
}
