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
void resetCamera(void);

INCLUDE_SDATA("asm/dh2/nonmatchings/level/level_setup", D_800B645C);

INCLUDE_SDATA("asm/dh2/nonmatchings/level/level_setup", D_800B6460);

s16 clipQuadFT4(POLY_FT4 *p) {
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

extern s32 *gMapData;

void func_8003CC44(void) {
    gMapData = gLoadPtr;
    gLoadPtr = (s32 *)((u8 *)gLoadPtr + func_8007270C(gLoadedLevel + 0x35));
    gDebugFont2 = 0;
    gLoadProgress = 100;
    gLoadState = 6;
    DrawSync(0);
    removeCurrentTask();
}

extern s32 *gCopySrc;
extern s32 gCopySize;

void func_8003D10C(void);

void func_8003CCC0(void) {
    gLoadPtr = (s32 *)align4((s32)gLoadPtr);
    gCopySrc = getPackEntry(gLevelPack, 3);
    gCopyPos = 0;
    gCopyDest = gLoadPtr;
    getPackEntrySize(gLevelPack, 3);
    gCopySize = 0x6B80;
    gCameraPaths = (Unk800462F0_Mesh *)gCopyDest;
    gLoadPtr = (s32 *)func_80024F4C((s32)gLoadPtr, 0x6B80);
    gCurTask->saved = gCurTask->func;
    if (gCurTask->func == gDeadTaskFunc) {
        TRAP();
    } else {
        gCurTask->func = func_8003D10C;
    }
}

void func_8003CD9C(void) {
    gLoadPtr = (s32 *)align4((s32)gLoadPtr);
    gCopySrc = getPackEntry(gLevelPack, 4);
    gCopyPos = 0;
    gCopyDest = gLoadPtr;
    gCopySize = getPackEntrySize(gLevelPack, 4) + 0x80;
    gRoutes = (u8 *)gLoadPtr;
    gLoadPtr = (s32 *)func_80024F4C((s32)gLoadPtr, gCopySize);
    gCurTask->saved = gCurTask->func;
    if (gCurTask->func == gDeadTaskFunc) {
        TRAP();
    } else {
        gCurTask->func = func_8003D10C;
    }
}

void func_8003CE70(void) {
    gLoadPtr = (s32 *)align4((s32)gLoadPtr);
    gCopySrc = getPackEntry(gLevelPack, 1);
    gCopyPos = 0;
    gCopyDest = gLoadPtr;
    gCopySize = getPackEntrySize(gLevelPack, 1) + 0x80;
    gSpawns = (Unk800462F0_Obj *)gLoadPtr;
    gLoadPtr = (s32 *)func_80024F4C((s32)gLoadPtr, gCopySize);
    gCurTask->saved = gCurTask->func;
    if (gCurTask->func == gDeadTaskFunc) {
        TRAP();
    } else {
        gCurTask->func = func_8003D10C;
    }
}

void func_8003CF44(void) {
}

extern s32 *D_800B7328;

void func_8003CF4C(void) {
    s16 *p = (s16 *)gCurTask->vals;

    gMapDepth = 7;
    gMapWidth = 10;
    switch (*p) {
    case 0:
        gDebugStep = 4;
        gLoadProgress = 30;
        func_80026464();
        break;
    case 1:
        gDebugStep = 5;
        gLoadProgress = 40;
        func_8003CCC0();
        break;
    case 2:
        gDebugStep = 6;
        func_8003CD9C();
        break;
    case 3:
        gDebugStep = 7;
        func_8003CE70();
        break;
    case 8:
        gDebugStep = 8;
        gLoadProgress = 50;
        func_80020560((s32)getPackEntry(gLevelPack, 8));
        break;
    case 9:
        gDebugStep = 9;
        gLoadProgress = 75;
        D_800B7328 = gLoadPtr;
        startFileLoad(gLoadPtr, gLoadedLevel + 0x35);
        gLoadDoneFunc = func_8003CC44;
        if (gCurTask->func == gDeadTaskFunc) {
            TRAP();
        } else {
            gCurTask->func = loadFileTask;
        }
        return;
    }
    (*p)++;
}

void func_8003D10C(void) {
    s32 n = gCopySize - gCopyPos;
    u16 count;

    if (n < 0x1000) {
        count = n >> 2;
    } else {
        count = 0x400;
    }
    while (count--) {
        *gCopyDest++ = *gCopySrc++;
    }
    gCopyPos += 0x1000;
    if (gCopyPos >= gCopySize) {
        if (gCurTask->func == gDeadTaskFunc) {
            TRAP();
        } else {
            gCurTask->func = gCurTask->saved;
        }
    }
}

extern s16 D_800B7220;

void func_800326FC(s32 *p);

void func_8003D1F8(s16 arg) {
    initTexInfo();
    if (D_800B73D0 == 0) {
        D_800B73D0 = -1;
        func_800326FC(gMapData);
        resetCamera();
    }
    func_80070CFC();
    if (gWeaponSlots[0].unk22 != 0) {
        func_8004A8EC(&gWeaponSlots[0]);
    }
    if (gWeaponSlots[1].unk22 != 0) {
        func_8004A8EC(&gWeaponSlots[1]);
    }
    D_800B7220 = arg;
    initVoices();
    func_800234D8();
}

/* Colour component `n` steps per frame round the sine table, 0..0xFE. */
#define PULSE(n) ((gSinTable[(gFrameCount * (n)) & 0xFFF] * 0x7F >> 12) + 0x7F)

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
    if (gCurTask->args[1] < 0x10) {
        scale = lerp12(0x4000, 0x800, gCurTask->args[1] << 8);
    } else {
        scale = 0x800;
    }
    if (gCurTask->args[1] <= 0x20 || (gFrameCount & 8)) {
        drawText(gScreenWidth / 2, 0x46, getText(D_800967C8[gCurTask->args[0]]), scale, 0x400, c0, c1);
    }
    gCurTask->args[1] += gFrameStep;
    if (gCurTask->args[1] > 0x48) {
        D_800B7188 = 0;
        removeCurrentTask();
    }
}

void func_8003D51C(s16 arg0) {
    if (D_800B7188 == 0) {
        D_800B7188 = -1;
        gTaskArgs[0] = arg0;
        gTaskArgs[1] = 0;
        createTask(func_8003D2B4, 0x10, 0);
    }
}

void func_8003D570(s32 n) {
    gPendingScore += n;
}

void addScore(s32 delta) {
    delta += gScore;
    if (delta < 0) {
        gScore = 0;
    } else {
        gScore = delta;
    }
}

extern Color4 D_800B645C;
extern Color4 D_800B6460;

void scoreTask(void) {
    Color4 top = D_800B645C;
    Color4 bottom = D_800B6460;
    s32 d;

    drawPaddedNumber(gScreenWidth >> 1, 0x1C, gScore, 3000, 800, top.c, bottom.c, 10);
    if (gPendingScore != 0) {
        d = gPendingScore / 2;
        if (d == 0) {
            d = gPendingScore > 0 ? 1 : -1;
        }
        if (d + gScore < 0) {
            gScore = 0;
        } else {
            gScore = d + gScore;
        }
        gPendingScore -= d;
    }
}

extern s16 D_800B641A;
extern s16 D_800B6418;
extern SVECTOR D_800B6F18;
extern SVECTOR D_800B6F20;

void func_8003D6D4(void) {
    D_800B641A = lerp12(0x400, 0x1000, gOptions->unk6);
    D_800B6418 = lerp12(0x200, 0x960, gOptions->unk4);
    func_8006C8E4(&D_800B6F18, &D_800B6F20, gOptions->unk12);
}
