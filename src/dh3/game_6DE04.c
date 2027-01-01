#include "common.h"
#include "pad_masks.h"
#include "task.h"
#include "dh3/game_types.h"
#include "dh3/game.h"
#include "dh3/engine/system.h"
#include "dh3/game_6DE04.h"
#include "dh3/gfx/transform.h"

extern char *getText(char *);
extern s16 drawText(s32 x, s32 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);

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

extern u8 gSkyTopColor[];
extern u8 gSkyTopColorG;
extern u8 gSkyTopColorB;
extern s16 gScoreScale[];
extern u8 gScoreColor[];
extern void drawPaddedNumber(short x, short y, unsigned int value, int d, int a, u8 *b, u8 *c, short len);

void scoreTask(void) {
    u8 dark[4];
    s32 step;

    dark[0] = gSkyTopColor[0] >> 1;
    dark[1] = gSkyTopColorG >> 1;
    dark[2] = gSkyTopColorB >> 1;
    if (gGameMode != 5) {
        if (gPadMasks.triangle & *(volatile s32 *)&gPad2Mapped) {
            if (gPadMasks.right & *(volatile s32 *)&gPad2Mapped) {
                if (gScoreScale[0] < 0xED8) {
                    gScoreScale[0] += 0x80;
                }
            }
            if (gPadMasks.left & *(volatile s32 *)&gPad2Mapped) {
                if (gScoreScale[0] > 0x320) {
                    gScoreScale[0] -= 0x80;
                }
            }
            if (gPadMasks.up & *(volatile s32 *)&gPad2Mapped) {
                if (gScoreScale[1] < 0xC80) {
                    gScoreScale[1] += 0x80;
                }
            }
            if (gPadMasks.down & *(volatile s32 *)&gPad2Mapped) {
                if (gScoreScale[1] > 0x320) {
                    gScoreScale[1] -= 0x80;
                }
            }
        }
        drawPaddedNumber(0xA0, (gScoreScale[1] * 5 >> 9) + 10, gScore, gScoreScale[0], gScoreScale[1], gColorWhite, gScoreColor, 10);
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

extern char gTextLastChance[];
extern char gTextLivesLeft[];

extern char *skipToDigit(char *s);

void livesTextTask(void) {
    struct Task *t = gCurTask;
    s16 y = 100;

    if (t->args[0]++ > 0x32 || (gPadMasks.select & ((volatile s32 *)gPadPressedMapped)[0]) || gGameMode == 5) {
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
        drawText(0xA0, y, "INFINITE LIVES", 0x800, 0x400, gColorRed, gColorDarkRed);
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
