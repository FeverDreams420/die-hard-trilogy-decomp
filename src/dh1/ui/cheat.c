#include "common.h"
#include "dh1/gfx/model.h"
#include "dh1/ui/cheat.h"
#include "dh1/ui/high_score.h"
#include "dh1/ui/menu.h"
#include "dh1/ui/title.h"

extern u8 D_800A7FF0[];

u8 D_800A2C08 = 0;

void func_80067D08(s16 i) {
    D_801C1ED4[i] = -1;
}

void func_80067D28(s16 i) {
    D_801C1ED4[i] = D_801C1ED4[i] == 0;
}

void func_80067D50(void) {
    s16 *p = &D_8007C582;

    if (*p == 11) {
        *p = 0x2E;
        D_8007C552 = 0x29;
    } else {
        *p = 11;
        D_8007C552 = 0;
    }
}

void func_80067D98(void) {
    s16 *p = &D_801C1EF6;

    if (*p == 0) {
        *p = 0x400;
    } else if (*p == 0x400) {
        *p = -0x180;
    } else {
        *p = 0;
    }
}

void func_80067DD8(void) {
    s16 *p = &D_801C1EF8;
    s16 v = ++*p;

    if (v >= 7) {
        *p = 1;
    } else if (v == 1) {
        *p = 2;
    }
}

void func_80067E20(void) {
    s16 i;

    for (i = 0; i < 16; i++) {
        D_800A7FF0[i] = 0;
    }
    D_800A2C08 = 0;
}

void func_80067E60(u8 c) {
    D_800A2C08 = (D_800A2C08 + 1) % 16;
    D_800A7FF0[D_800A2C08] = c;
}

s32 func_80067EA0(void) {
    s16 pad = gPadPressed[0];
    s16 hit = 0;
    s16 i, j, k;

    if (!(D_800A32AC[0] & 2)) {
        return 0;
    }
    if (pad & 0xF0) {
        if (pad & 0x10) {
            func_80067E60('A');
        } else if (pad & 0x80) {
            func_80067E60('E');
        } else if (pad & 0x20) {
            func_80067E60('O');
        } else if (pad & 0x40) {
            func_80067E60('X');
        }
        hit = -1;
    }
    if (pad & 0xF000) {
        if (pad & 0x1000) {
            func_80067E60('U');
        } else if (pad & 0x4000) {
            func_80067E60('D');
        } else if (pad & 0x8000) {
            func_80067E60('L');
        } else if (pad & 0x2000) {
            func_80067E60('R');
        }
        hit = -1;
    }
    if (hit == 0) {
        return 0;
    }
    i = 0;
    while (1) {
        k = D_800A2C08;
        if (D_80085388[i].code[0] == 0) {
            return 0;
        }
        for (j = 0; j < 16; j++) {
            if (D_80085388[i].code[j] == 0) {
                D_80085388[i].func(D_80085388[i].arg);
                return -1;
            }
            if (D_80085388[i].code[j] != D_800A7FF0[k]) {
                break;
            }
            k = (k - 1) % 16;
        }
        i++;
    }
}
