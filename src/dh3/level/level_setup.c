#include "common.h"
#include "psyq/libgte.h"
#include "task.h"
#include "dh3/game_29F84.h"
#include "dh3/game_3B178.h"
#include "dh3/game_types.h"
#include "dh3/game.h"
#include "dh3/engine/sound.h"
#include "dh3/engine/system.h"
#include "dh3/game_4C828.h"
#include "dh3/game_6B424.h"
#include "dh3/game_6DE04.h"
#include "dh3/game_6E984.h"
#include "dh3/gfx/mesh.h"
#include "dh3/gfx/transform.h"
#include "dh3/level/level_setup.h"
#include "dh3/ui/results.h"

s16 randRange(s32);
void removeTasksByFlags(s16 mask);
void *getPackEntry(void *data, s16 i);

INCLUDE_SDATA("asm/dh3/nonmatchings/level/level_setup", D_800B5880);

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

void func_8004FB4C(void) {
    VECTOR v;
    s16 i;
    s16 j;
    u8 k;
    s32 d;
    s32 best;
    u8 bestk;

    i = 0x7F;
    do {
        j = 0x3F;
        do {
            k = D_800B63EC;
            best = 32000;
            bestk = 0xFF;
            while (k--) {
                v.vx = (j << 12) + 0x800;
                v.vz = (i << 12) + 0x800;
                d = distanceXZ32(&v, &D_801FA448[k]);
                if (d < best) {
                    best = d;
                    bestk = k;
                }
            }
            gMapBlocks[(j & 0x3F) + ((i & 0x7F) << 6)].unk5 = bestk;
        } while (j--);
    } while (i--);
}

extern s32 *gMapData;

void func_8004FC6C(void) {
    gMapData = gLoadPtr;
    gLoadPtr = (s32 *)((u8 *)gLoadPtr + func_80071B54(gLoadedLevel + 0x20));
    gLoadProgress = 100;
    gLoadState = 6;
    removeCurrentTask();
}

extern s16 gMapDepth;
extern s16 gMapWidth;
extern s32 *D_800B65E4;

void func_8004FEC0(void);

void func_8004FCD8(void) {
    s16 *state = (s16 *)gCurTask->vals;

    gMapDepth = 7;
    gMapWidth = 10;
    switch (*state) {
    case 0:
        gDebugStep = 4;
        gLoadProgress = 30;
        func_80029854();
        break;
    case 1:
        gDebugStep = 5;
        gLoadProgress = 40;
        func_8004DE58();
        break;
    case 2:
        gDebugStep = 6;
        func_8004FEC0();
        break;
    case 3:
        gDebugStep = 7;
        func_8001E83C();
        break;
    case 5:
        gDebugStep = 8;
        func_8003F7B4();
        break;
    case 6:
        gDebugStep = 9;
        func_8003F868();
        break;
    case 8:
        gDebugStep = 10;
        gLoadProgress = 50;
        func_8004E1B0();
        func_80042538(getPackEntry(gLevelPack, 8));
        break;
    case 9:
        gDebugStep = 11;
        gLoadProgress = 75;
        startFileLoad(gLoadPtr, gLoadedLevel + 0x20);
        gLoadDoneFunc = func_8004FC6C;
        D_800B65E4 = gLoadPtr;
        gCurTask->func = loadFileTask;
        return;
    }
    (*state)++;
}

INCLUDE_RODATA("asm/dh3/nonmatchings/level/level_setup", D_80086DB4);

INCLUDE_RODATA("asm/dh3/nonmatchings/level/level_setup", D_80086DC0);

INCLUDE_RODATA("asm/dh3/nonmatchings/level/level_setup", D_80086DCC);

extern s32 *D_800B5E74;

void func_8004FEC0(void) {
    gCopySrc = getPackEntry(gLevelPack, 3);
    gCopyPos = 0;
    gCopyDest = gLoadPtr;
    gCopySize = getPackEntrySize(gLevelPack, 3);
    D_800B5E74 = gLoadPtr;
    gLoadPtr = (s32 *)((u8 *)gLoadPtr + gCopySize);
    gCurTask->saved = gCurTask->func;
    gCurTask->func = func_8004FF54;
}

void func_8004FF54(void) {
    u16 i;

    i = 0x3FF;
    do {
        *gCopyDest++ = *gCopySrc++;
    } while (i--);
    gCopyPos += 0x1000;
    if (gCopyPos >= gCopySize) {
        gCurTask->func = gCurTask->saved;
    }
}

extern s16 D_800B653C;
extern s16 gCarDamage;
extern s16 D_800B611C;

void func_8001E8D8(void);
void func_8006FC14(void);

void func_8004FFE4(s16 level) {
    initTexInfo();
    D_800B572C = D_80091708;
    if (level == 12) {
        D_800B650C = D_800B6294 = gStageInfo[gStage].unk2 + 1;
    } else {
        D_800B650C = D_800B6294 = 1;
    }
    D_800B653C = 2;
    resetCamera();
    D_800B5DD4 = 0;
    D_800B5EF4 = 0;
    gSafetyTotal = 0;
    gSafetyLeft = 0;
    gCitizenTotal = 0;
    gCitizensHit = 0;
    gCarDamage = 0;
    if (D_800B6684 == 0) {
        func_8003AD48(gMapData);
        func_8003A7D8(D_800B5E74);
        func_8001E8D8();
        D_800B6684 = -1;
    }
    func_8004E1E4();
    func_8004FB4C();
    func_8006FC14();
    if (gGameMode == 3 || gGameMode == 5) {
        func_80025460();
    }
    D_800B611C = level;
    D_800B6364 = 24;
    D_800B64B4 = gStage;
    func_8005D2B0();
    D_800B61DC = 0;
}

extern SVECTOR D_800B5880;
extern s16 D_800B635C;

void func_8005017C(void) {
    Unk80021FC4 *p = (Unk80021FC4 *)gCurTask->vals;
    Unk80021FC4_Src *src = (Unk80021FC4_Src *)gTaskPtrs1[3]->vals;
    VECTOR unused;
    SVECTOR vel = D_800B5880;

    transformPoint32(&p->rot, &vel, &src->pos, &gCameraPos);
    lookAtAngles32(&src->pos, &gCameraPos, &gCameraRot);
    D_800B635C = -1;
    p->rot.vy += gFrameStep * 4;
    updateViewMatrix();
    func_8001FAF4();
}

void func_8005017C(void);

void func_80050244(void) {
    struct Task *t = gCurTask;
    s16 *d = (s16 *)t->vals;

    d[0xE] = 0;
    d[0xF] = 0;
    d[0x10] = 0;
    t->func = func_8005017C;
}

void func_80050274(void) {
}

typedef struct {
    u8 pad0[0x20];
    u16 unk20;
    u16 unk22;
    s32 unk24;
} Unk8005027C;

extern s16 D_800B6424;
extern s16 D_800B5F74;

void func_8005027C(void) {
    Unk8005027C *p;
    s16 n;

    if (gTaskPtrs1[8] == NULL) {
        return;
    }
    p = (Unk8005027C *)gTaskPtrs1[8]->vals;
    if (gLoadedLevel == 5 || D_800B611C == 5) {
        return;
    }
    n = ++D_800B650C;
    D_800B6424 = 0;
    if (D_801984F4[n].unk0 != 0) {
        func_80050688();
        func_80050758();
        func_80041D04(0, 0, 0, D_801984F0[D_800B650C].vx);
    } else if (D_800B6294 >= n) {
        func_80050688();
        func_80050758();
    } else {
        func_80050688();
        p->unk24 = p->unk20 * (p->unk22 << 6);
        func_80050758();
        if (D_800B5F74 == 0) {
            D_800B5F74 = -1;
            gSoundReq.unk0 = 0;
            gSoundReq.unk2 = 0;
            gSoundReq.unk4 = 0x3FFF;
            gSoundReq.unk6 = 0x400;
            gSoundReq.unk8 = 0x2A;
            gSoundReq.unk16 = 0x400;
            playSound(&gSoundReq, (s32)voiceFadeOut);
            playSound(&gSoundReq, (s32)voiceFadeOut);
            gSoundReq.unk0 = 0x1000;
            gSoundReq.unk4 = 0x3FFF;
            gSoundReq.unk2 = 10;
            gSoundReq.unk6 = 0x400;
            gSoundReq.unk8 = 0x2A;
            gSoundReq.unk16 = 0x400;
            playSound(&gSoundReq, (s32)voiceFadeOut);
            playSound(&gSoundReq, (s32)voiceFadeOut);
        }
    }
}

extern VECTOR D_801CA284;

void func_800504A4(void) {
    s16 n = D_800B650C;

    if (n == D_800B6294 + 1) {
        gLoadedLevel = -1;
        gStage++;
        gLevel = gStageInfo[gStage].unk0;
    }
    if (D_801984F0[n].vy != 0) {
        D_801CA284.vx = D_801984F0[n - 1].vx;
        D_801CA284.vy = D_801984F0[n - 1].vy;
        D_801CA284.vz = D_801984F0[n - 1].vz;
    } else {
        D_801CA284.vx = D_801984F0[n].vx;
        D_801CA284.vy = D_801984F0[n].vy;
        D_801CA284.vz = D_801984F0[n].vz;
    }
    removeTasksByFlags(0x20);
    func_8003F57C();
    D_800B650C++;
    func_80050DFC();
}

void func_8005061C(void) {
    D_800B650C = 1;
    D_801CA284.vx = D_801984F0[0].vx;
    D_801CA284.vy = D_801984F0[0].vy;
    D_801CA284.vz = D_801984F0[0].vz;
    removeTasksByFlags(0x20);
    func_8003F57C();
    func_80050DFC();
}

typedef struct {
    u8 pad0[0x20];
    s16 unk20;
    s16 unk22;
    s32 unk24;
    u8 pad28[2];
    s16 unk2A;
    s16 unk2C;
    s16 unk2E;
    s16 unk30;
    u8 pad32[0xC2];
    s16 unkF4;
    u8 padF6[2];
    s16 unkF8;
    s16 unkFA;
    s16 unkFC;
} Unk80050688;

void func_80050688(void) {
    Unk80050688 *p;

    if (gTaskPtrs1[8] != NULL) {
        p = (Unk80050688 *)gTaskPtrs1[8]->vals;
        p->unk20 = 60;
        p->unk22 = 16;
        p->unk24 = D_801FACB6[D_800B650C] << 6;
        p->unk2A = -1;
        p->unk2C = 32;
        p->unk2E = 42;
        if (gSaveData->usRelease == 0) {
            p->unk30 = 0xD4;
        } else {
            p->unk30 = 0xB8;
        }
        p->unkF4 = 0;
        p->unkF8 = 0;
        p->unkFA = 0;
        p->unkFC = 32;
        D_800B61DC = 0;
    }
}

void func_80050730(void) {
    if (gTaskPtrs1[8] != NULL) {
        ((s16 *)gTaskPtrs1[8]->vals)[0x77] = -1;
    }
}

void func_80050758(void) {
    if (gTaskPtrs1[8] != NULL) {
        ((s16 *)gTaskPtrs1[8]->vals)[0x77] = 0;
    }
}

typedef struct {
    u8 pad0[8];
    s16 unk8[16];
    s16 unk28[16];
    s32 unk48;
    s32 unk4C;
    s16 unk50;
    s16 unk52;
} Unk80050780;

void func_8005090C(void);

void func_80050780(void) {
    Unk80050780 *p = (Unk80050780 *)gCurTask->vals;
    s16 i;

    func_800687A8(0x11);
    gCurTask->flags = 0x21;
    if (D_800B5D74 != 0) {
        func_8005085C();
        removeCurrentTask();
        return;
    }
    i = 15;
    p->unk50 = -gCameraRotY & 0xFFF;
    do {
        p->unk8[i] = randRange(0xB4);
        p->unk28[i] = 0;
    } while (i--);
    p->unk52 = 0x19;
    p->unk48 = 0x2000;
    p->unk4C = 0x200;
    gCurTask->func = func_8005090C;
}

s16 func_8005085C(void) {
    s16 r;

    if (D_800B5D74) {
        r = func_8006F7DC(0x20C, 0x3E80, 0);
        func_8006F7DC(0x400, 0x4268, 1);
        func_8006F7DC(0x5F4, 0x445C, 2);
        func_8006F7DC(0x7E8, 0x4650, 3);
    } else {
        r = func_8006F7DC(0x400, 0x3E80, 0);
        func_8006F7DC(0x7E8, 0x4268, 1);
        func_8006F7DC(0xFB8, 0x445C, 2);
        func_8006F7DC(0x1788, 0x4650, 3);
    }
    return r;
}

extern u16 D_800B5888[];
extern SVECTOR D_800B5890;
extern SVECTOR gZeroVec;
extern void *gNextPrim;

void func_8005090C(void) {
    Unk80050780 *p = (Unk80050780 *)gCurTask->vals;
    DVECTOR pos;
    DVECTOR scr;
    SVECTOR rot;
    SVECTOR v = D_800B5890;
    POLY_FT4 *prim;
    Unk8018CDD4 *tex;
    s32 otz;
    s32 d;
    s16 i;

    rot.vx = 0;
    rot.vz = 0;
    rot.vy = p->unk50;
    if ((u8 *)gNextPrim - gPrimStart > 0xD6BFU) {
        if (func_8005085C()) {
            removeCurrentTask();
        }
        return;
    }
    PushMatrix();
    transformPoint(&rot, &v, &gZeroVec, (SVECTOR *)p);
    TransMatrix(&gTempMatrix, &gZeroVec32);
    SetRotMatrix(&gViewMatrix);
    SetTransMatrix(&gTempMatrix);
    otz = RotTransPers((SVECTOR *)p, (s32 *)&scr, &gGteP, &gGteFlag);
    if (p->unk48 < 32) {
        if (p->unk52 < 0) {
            PopMatrix();
            removeCurrentTask();
            return;
        }
        p->unk48 = 31;
    }
    pos.vx = scr.vx;
    pos.vy = scr.vy + (p->unk48 >> 8);
    lerp12(0, 100, p->unk48 / 8);
    prim = gNextPrim;
    if (otz > 32 && scr.vy > -100 && scr.vy < 300 && scr.vx > -160 && scr.vx < 480) {
        i = 7;
        do {
            d = p->unk48 >> 8;
            prim->x0 = scr.vx - d + (p->unk8[i & 7] >> 3);
            prim->y0 = scr.vy - d + (p->unk8[(i & 7) + 1] >> 3);
            prim->x1 = scr.vx + d + (p->unk8[(i & 7) + 2] >> 3);
            prim->y1 = scr.vy - d + (p->unk8[(i & 7) + 3] >> 3);
            prim->x3 = scr.vx + d + (p->unk8[(i & 7) + 4] >> 3);
            prim->y3 = scr.vy;
            prim->x2 = scr.vx - d + (p->unk8[(i & 7) + 6] >> 3);
            prim->y2 = scr.vy;
            tex = (Unk8018CDD4 *)(D_800B5888[i % 3] + (u8 *)gTexInfo);
            *(u32 *)&prim->u0 = ((u32 *)tex)[0];
            *(u32 *)&prim->u1 = ((u32 *)tex)[4];
            *(u16 *)&prim->u2 = ((u16 *)tex)[4];
            *(u16 *)&prim->u3 = ((u16 *)tex)[5];
            SetPolyFT4(prim);
            SetShadeTex(prim, 0);
            prim->r0 = 12;
            prim->g0 = 12;
            prim->b0 = 12;
            SetSemiTrans(prim, 1);
            AddPrim(gCurOt + 1021, prim++);
        } while (i--);
        gNextPrim = prim;
    }
    PopMatrix();
    if (gFrameStep != 0) {
        p->unk48 += p->unk4C;
        p->unk4C -= 6;
        if (p->unk52-- == 0) {
            if (func_8005085C() == 0) {
                p->unk52 = 1;
            }
        }
        updateWobble(p->unk8, p->unk28);
    }
}

INCLUDE_SDATA("asm/dh3/nonmatchings/level/level_setup", D_800B5888);

INCLUDE_SDATA("asm/dh3/nonmatchings/level/level_setup", D_800B5890);

void updateWobble(s16 *angle, s16 *speed) {
    s16 i = 15;
    s16 n;

    while (1) {
        *angle += *speed;
        if (*angle > 0) {
            (*speed)--;
            if (*angle > 180) {
                *angle = 180;
            }
        } else {
            (*speed)++;
        }
        angle++;
        speed++;
        n = i--;
        if (n == 0) break;
    }
}

void func_800511D8(void);

void func_80050DC4(void) {
    func_80050688();
    func_80050758();
    gCurTask->func = func_800511D8;
}

typedef struct {
    u8 pad0[0x8];
    s16 unk8;
    u8 padA[0x1E];
    s32 unk28;
    u8 pad2C[0x24];
    VECTOR unk50;
    u8 pad60[0xFA];
    s16 unk15A;
    u8 pad15C[0x70];
    s16 unk1CC;
} Unk80050DFC;

extern VECTOR D_8018CD94[];

void func_80050DFC(void) {
    Unk80050DFC *p = (Unk80050DFC *)gTaskPtrs1[3]->vals;

    D_800B5732 = 0;
    initVoices();
    func_800689B0();
    func_80068B48();
    func_8003F57C();
    if (D_800B5F4C <= 0) {
        gGameMode = 4;
        return;
    }
    if (gGameMode == 5) {
        D_800B653C = 1;
        if (gLoadedLevel == 0) {
            p->unk15A = 0x38;
        } else {
            p->unk15A = 1;
        }
        p->unk1CC = 0;
        func_8003F9A0((Unk80040450 *)p);
    } else {
        if (D_800B5D74 != 0) {
            p->unk50.vx = D_8018CD94[(s16)gStageInfo[gStage].unk2].vx << 5;
            p->unk50.vy = D_8018CD94[(s16)gStageInfo[gStage].unk2].vy << 5;
            p->unk50.vz = D_8018CD94[(s16)gStageInfo[gStage].unk2].vz << 5;
            D_800B653C = 2;
            gPlayerCar->unk22 = 0x800;
            func_8006B48C(0x16, &p->unk28);
        } else {
            p->unk50.vx = D_801CA284.vx << 5;
            p->unk50.vy = D_801CA284.vy << 5;
            p->unk50.vz = D_801CA284.vz << 5;
            gPlayerCar->unk22 = D_800B6134;
            func_8006B48C(D_800B653C + 0x14, &p->unk28);
        }
        func_8002C234(D_800B653C, p);
    }
    gPlayerCar->unk20 = 0;
    gPlayerCar->unk24 = 0;
    func_80050730();
    func_8006E2C4();
    if (D_800B5D74 == 0 && D_800B650C == 1) {
        gTaskPtrs1[9] = createTaskAfter(gTaskPtrs[0], func_80023694, 0xBC);
        gTaskPtrs1[0]->func = func_80023374;
        func_8006B48C(D_800B653C + 0x14, &p->unk28);
        func_8002C234(D_800B653C, p);
        func_8002BFF4((Unk8002BFF4_Model *)D_801FAB78[p->unk8], (Unk8002BFF4_Model *)D_800B8730);
        gTaskPtrs1[3]->func = func_8002C58C;
    } else {
        gTaskPtrs1[3]->func = func_8002B5A8;
        D_800B650C--;
        gTaskPtrs1[0]->func = func_80023310;
        func_8005027C();
        func_8006B48C(D_800B653C + 0x14, &p->unk28);
        func_8002C234(D_800B653C, p);
        func_8002BFF4((Unk8002BFF4_Model *)D_801FAB78[p->unk8], (Unk8002BFF4_Model *)D_800B8730);
    }
    D_800B61DC = 0;
    D_800B5DFC = 4;
}

void func_8005119C(void) {
    if (gOptions->unk2 == 0) {
        D_800B5F4C--;
    }
}

s16 func_80039A78(s32 a, s16 b);

typedef struct {
    u8 pad0[0x24];
    s32 unk24;
    u8 pad28[0xC6];
    s16 unkEE;
    u8 padF0[2];
    s16 unkF2;
    u8 padF4[6];
    s16 unkFA;
    s16 unkFC;
} Unk800511D8;

void func_800511D8(void) {
    Unk800511D8 *p = (Unk800511D8 *)gCurTask->vals;
    s32 n;
    s32 sec;

    if (gGameMode == 5 || p->unkEE != 0 || gOptions->unk4 == 0 || gLoadedLevel == 5) {
        return;
    }
    if (p->unk24 < 0x780) {
        n = (30 - p->unk24 / 64) * 136;
        if (n > 0x1000) {
            n = 0x1000;
        }
    } else {
        n = 0;
    }
    if (gFrameStep != 0) {
        p->unk24 -= lerp12(0x20, 1, n);
    }
    if (p->unk24 < 0) {
        p->unk24 = 0;
    }
    if (p->unk24 < 0x20 && D_800B6424 == 0) {
        gSpeechLocked = 0x2B;
        D_800B6424 = -1;
    }
    if (p->unk24 < 0x200) {
        p->unkF2 = (0x200 - p->unk24) * 24;
        if (p->unkF2 > 0x1000) {
            p->unkF2 = 0x1000;
        }
        p->unkF2 = lerp12(0, 0x1000, p->unkF2);
    } else {
        p->unkF2 = 0;
    }
    sec = (p->unk24 + 63) / 64;
    if (p->unkFA != 0) {
        if (p->unkFC != 0) {
            func_80039A78(sec, --p->unkFC);
        }
    } else if (func_80039A78(sec, p->unkFC)) {
        if (createPlainTask(func_80050780, 0x54) != NULL) {
            p->unkFA = -1;
            D_800B61DC = -1;
            func_8005119C();
        }
    }
}
