#include "common.h"
#include "task.h"
#include "dh3/game_types.h"
#include "dh3/game.h"
#include "dh3/engine/system.h"
#include "dh3/game_6DE04.h"
#include "dh3/gfx/transform.h"

extern char *getText(char *);
extern s16 drawText(s32 x, s32 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);

INCLUDE_RODATA("asm/dh3/nonmatchings/game_6DE04", D_80086F34);

extern s32 gScoreFlash;

void addPendingScore(s32 n) {
    gScoreFlash = 0x1000;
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

extern u8 gSkyTopColor;
extern u8 D_800B63FD;
extern u8 D_800B63FE;
extern s16 gScoreScale[];
extern u16 gMaskUp;
extern u16 gMaskDown;
extern u16 gMaskLeft;
extern u16 gMaskRight;
extern u16 gMaskTriangle;
extern u8 D_800B56DC[];
extern void drawPaddedNumber(short x, short y, unsigned int value, int d, int a, u8 *b, u8 *c, short len);

void scoreTask(void) {
    u8 dark[4];
    s32 step;

    dark[0] = gSkyTopColor >> 1;
    dark[1] = D_800B63FD >> 1;
    dark[2] = D_800B63FE >> 1;
    if (gGameMode != 5) {
        if (gMaskTriangle & *(volatile s32 *)&gPad2Mapped) {
            if (gMaskRight & *(volatile s32 *)&gPad2Mapped) {
                if (gScoreScale[0] < 0xED8) {
                    gScoreScale[0] += 0x80;
                }
            }
            if (gMaskLeft & *(volatile s32 *)&gPad2Mapped) {
                if (gScoreScale[0] > 0x320) {
                    gScoreScale[0] -= 0x80;
                }
            }
            if (gMaskUp & *(volatile s32 *)&gPad2Mapped) {
                if (gScoreScale[1] < 0xC80) {
                    gScoreScale[1] += 0x80;
                }
            }
            if (gMaskDown & *(volatile s32 *)&gPad2Mapped) {
                if (gScoreScale[1] > 0x320) {
                    gScoreScale[1] -= 0x80;
                }
            }
        }
        drawPaddedNumber(0xA0, (gScoreScale[1] * 5 >> 9) + 10, gScore, gScoreScale[0], gScoreScale[1], gColorWhite, D_800B56DC, 10);
        drawPaddedNumber(0xA0, (gScoreScale[1] * 5 >> 9) + 13, gScore, gScoreScale[0], gScoreScale[1], dark, dark, 10);
        if (gPendingScore != 0) {
            step = gPendingScore / 2;
            if (step == 0) {
                step = gPendingScore > 0 ? 1 : -1;
            }
            gScoreFlash = stepTowards(gScoreFlash, 0, 200);
            if (step + gScore < 0) {
                gScore = 0;
            } else {
                gScore = step + gScore;
            }
            gPendingScore -= step;
        }
    }
}

extern u16 gMaskSelect;
extern char D_80086F34[];
extern char gTextLastChance[];
extern char gTextLivesLeft[];

extern char *skipToDigit(char *s);

void livesTextTask(void) {
    struct Task *t = gCurTask;
    s16 y = 100;

    if (t->args[0]++ > 0x32 || (gMaskSelect & ((volatile s32 *)gPadPressedMapped)[0]) || gGameMode == 5) {
        removeCurrentTask();
        return;
    }
    if (gDrawView == 7) {
        return;
    }
    if (gLoadedLevel == 5) {
        y = 140;
    }
    if (gOptions->infiniteLives != 0) {
        drawText(0xA0, y, D_80086F34, 0x800, 0x400, gColorRed, gColorDarkRed);
    } else {
    
        if (gLives >= 2) {
            skipToDigit(getText(gTextLivesLeft))[0] = gLives + '0';
            drawText(0xA0, y, getText(gTextLivesLeft), 0x800, 0x400, gColorRed, gColorDarkRed);
        } else {
            drawText(0xA0, y, getText(gTextLastChance), 0x800, 0x400, gColorRed, gColorDarkRed);
        }
    }
}

void livesTextTask(void);

void showLives(void) {
    gTaskArgs[0] = 0;
    createPlainTask(livesTextTask, 4);
}
