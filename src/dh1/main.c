#include "common.h"
#include "psyq/libapi.h"
#include "psyq/libcd.h"
#include "psyq/libetc.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "psyq/strings.h"
#include "task.h"
#include "dh1/gun.h"
#include "dh1/prim.h"
#include "dh1/psyq.h"
#include "dh1/state.h"
#include "dh1/actor/character.h"
#include "dh1/actor/enemy.h"
#include "dh1/actor/hostage.h"
#include "dh1/actor/line_of_sight.h"
#include "dh1/actor/spawn.h"
#include "dh1/effect/effect.h"
#include "dh1/engine/memcard.h"
#include "dh1/engine/movie.h"
#include "dh1/engine/sound.h"
#include "dh1/engine/task.h"
#include "dh1/gfx/camera.h"
#include "dh1/gfx/draw.h"
#include "dh1/gfx/model.h"
#include "dh1/level/bomb.h"
#include "dh1/level/collision.h"
#include "dh1/level/floor_intro.h"
#include "dh1/level/level_flow.h"
#include "dh1/level/level_load.h"
#include "dh1/level/path.h"
#include "dh1/main.h"
#include "dh1/object/item.h"
#include "dh1/object/level_object.h"
#include "dh1/object/scenery.h"
#include "dh1/object/weapon.h"
#include "dh1/player/player_state.h"
#include "dh1/ui/cheat.h"
#include "dh1/ui/hud.h"
#include "dh1/ui/menu.h"
#include "dh1/ui/radar.h"
#include "dh1/ui/text.h"
#include "dh1/ui/title.h"

extern s32 gMaxPrimBytes;
extern s32 gUnusedVblank;
extern s16 gCdNextTrack;
extern u32 gCdTrackEnd;
extern long gVblankEvent;
extern s16 gCdTrack;
extern s32 gCommonSoundMem;
extern u8 *gPadBuffers[];
extern s16 gUnusedFrame;
extern s16 gMaxShadedFT4s;
extern s16 gMaxRawFT4s;
extern s16 gCdTrackCount;
extern s16 gCdAudioState;
extern s16 gUnusedStart;
extern struct Task gTasks[];
extern s32 gLastTaskNext;
extern u8 gLevelBuffer[];
extern s16 gLevelSelectOn[];
extern s16 gWobbleSpeed[];
extern u8 gTaskMem[];
extern u8 gCdToc[][4];
extern u8 gPrimBuf0[];
extern u8 gRawFT4Buf0[];
extern u8 gPrimBuf1[];
extern u8 gRawFT4Buf1[];
extern u8 gPool0Used[];
extern u8 gPool1Used[];
extern u8 gPool2Used[];
extern u8 *gPool0Ptrs[];
extern u8 *gPool1Ptrs[];
extern u8 *gPool2Ptrs[];
extern struct Task *gMapTask;
extern struct Task *gPadTask;
extern struct Task *gHudTask;

/* src/dh1/main.c */
void initFrameBuffers(void);
void titleLoadTask(void);
void titleLoadDoneTask(void);
void gameTask(void);
void drawFrame(void);
void initPrimBuffers(void);
void createWobbleTask(void);
void wobbleTask(void);
long vblankHandler();
void loadSoundBank(void);
void updateLevelSelect(void);
int initCdAudio(void);
void levelNameTask(void);
void waitFrameStep(void);
void addDrawEnvBack(s16 ofsx, s16 ofsy, u8 isbg, s16 x, s16 y, s16 w, s16 h);

#define setRGB0(p, _r0, _g0, _b0) ((p)->r0 = _r0, (p)->g0 = _g0, (p)->b0 = _b0)

#define setShadeTex(p, tge) ((tge) ? setcode(p, getcode(p) | 1) : setcode(p, getcode(p) & ~1))

void main(void) {
    RECT rect;
    s32 stage;
    s16 i;

    ResetCallback();
    flushICache();
    ResetGraph(0);
    SetGraphDebug(0);
    InitGeom();
    SetDispMask(1);
    DrawSyncCallback(0);
    gScreenWidth = 320;
    gProjDist = 256;
    gScreenHeight = 240;
    gScreenCenterX = 160;
    gScreenCenterY = 120;
    SetGeomOffset(160, 120);
    SetGeomScreen(256);
    SetFogFar(0x14000, 256);
    DrawSync(0);
    VSync(0);
    rect.x = 0;
    rect.y = 0;
    rect.w = 1023;
    rect.h = 511;
    ClearImage(&rect, 0, 0, 0);
    DrawSync(0);
    VSync(0);
    CdInit();
    CdSetDebug(0);
    cdInitStub();
    initCdAudio();
    initFrameBuffers();
    ClearOTagR(gOt0, 0xA00);
    ClearOTagR(gOt1, 0xA00);
    initPrimBuffers();
    VSync(0);
    StopPAD();
    InitPAD((u8 *)0x80012F00, 0x60, (u8 *)0x80012F80, 0x60);
    gPadBuffers[0] = (u8 *)0x80012F00;
    gPadBuffers[1] = (u8 *)0x80012F80;
    StartPAD();
    gSaveData = (SaveData *)0x80011000;
    loadPlayerSave();
    gUnusedStart = 1;
    stage = gSaveData->players[gSaveData->currentPlayer].level;
    gLoadedLevel = -1;
    gGameState.status.lives = 1;
    gNewGame = -1;
    gMoviePlaying = 0;
    gRestoreScreen = 0;
    gLevelDone = 0;
    gUnusedPause = 0;
    gHostagesFreed = 0;
    gHostagesSeen = 0;
    gFadeCharacters = 0;
    gTextOt = 1;
    gVblankEvent = 0;
    gSwirlsDone = 0;
    gReuseLevel = 0;
    gDemoMode = 0;
    gRadarDist = 0x3EFF;
    gDrawOffscreen = 0;
    gLevel = stage;
    switch (stage) {
    case 3:
    case 8:
    case 13:
    case 18:
    case 22:
        gBonusPlayed = -1;
        gBonusLevel = -1;
        break;
    default:
        gBonusPlayed = 0;
        gBonusLevel = 0;
        break;
    }
    gLoadProgress = 0;
    gMaxShadedFT4s = 0;
    gMaxRawFT4s = 0;
    gMaxPrimBytes = 0;
    for (i = 0; i < 32; i++) {
        gSwitches[i] = 0;
    }
    gObjectsOn = -1;
    gSpawnerOn = -1;
    gCheats.aimMarkers = -1;
    gSoundTestPitch = 0x400;
    SetSp(0x1F8003FC);
    SetRCnt(0xF2000001, 0x4000, 0x2000);
    StartRCnt(0xF2000001);
    runTasks();
}

u16 gRandSeed0 = 0xF676;

u16 gRandSeed1 = 0x8770;
s16 gMaxFrameTime = 0;
s16 gLevelSelectRow = 0;
s16 gLevelSelectColumn = 3;

void initFrameBuffers(void) {
    SetDefDispEnv(&gFrameBuffers[0].disp, 0, 0, 0x140, gScreenHeight);
    gFrameBuffers[0].draw.clip.x = 0;
    gFrameBuffers[0].draw.clip.y = 0;
    gFrameBuffers[0].draw.clip.w = 0x140;
    gFrameBuffers[0].draw.ofs[0] = 0;
    gFrameBuffers[0].draw.ofs[1] = 0;
    gFrameBuffers[0].draw.tw.x = 0;
    gFrameBuffers[0].draw.tw.y = 0;
    gFrameBuffers[0].draw.tw.w = 0xFF;
    gFrameBuffers[0].draw.tw.h = 0xFF;
    gFrameBuffers[0].draw.dtd = 0xFF;
    gFrameBuffers[0].draw.dfe = 0xFF;
    gFrameBuffers[0].draw.isbg = 0xFF;
    gFrameBuffers[0].draw.r0 = 0;
    gFrameBuffers[0].draw.g0 = 0;
    gFrameBuffers[0].draw.b0 = 0;
    gFrameBuffers[0].prims = gPrimBuf0;
    gFrameBuffers[0].sprites = gRawFT4Buf0;
    gFrameBuffers[0].draw.clip.h = gScreenHeight;
    SetDefDispEnv(&gFrameBuffers[1].disp, 0x140, 0, 0x140, gScreenHeight);
    gFrameBuffers[1].draw.clip.x = 0x140;
    gFrameBuffers[1].draw.clip.y = 0;
    gFrameBuffers[1].draw.clip.w = 0x140;
    gFrameBuffers[1].draw.ofs[0] = 0x140;
    gFrameBuffers[1].draw.ofs[1] = 0;
    gFrameBuffers[1].draw.tw.x = 0;
    gFrameBuffers[1].draw.tw.y = 0;
    gFrameBuffers[1].draw.tw.w = 0xFF;
    gFrameBuffers[1].draw.tw.h = 0xFF;
    gFrameBuffers[1].draw.dtd = 0xFF;
    gFrameBuffers[1].draw.dfe = 0xFF;
    gFrameBuffers[1].draw.isbg = 0xFF;
    gFrameBuffers[1].draw.r0 = 0;
    gFrameBuffers[1].draw.g0 = 0;
    gFrameBuffers[1].draw.b0 = 0;
    gFrameBuffers[1].prims = gPrimBuf1;
    gFrameBuffers[1].sprites = gRawFT4Buf1;
    gFrameBuffers[1].draw.clip.h = gScreenHeight;
}

s32 randRange(s32 n) {
    u16 t, u;

    gRandSeed0 = (gRandSeed0 ^ gRandSeed1) + 7;
    t = gRandSeed0 >> 15;
    gRandSeed0 <<= 1;
    gRandSeed1 = (gRandSeed1 + 0xACB9) ^ 0x7C9F;
    u = gRandSeed1 << 15;
    gRandSeed1 >>= 1;
    gRandSeed0 |= t;
    gRandSeed1 |= u;
    return (s16)((gRandSeed0 & 0x7FFF) % (s16)n);
}


void titleInitTask(void) {
    s16 i;

    gLogoState = 0;
    gMainTask = gCurTask;
    initFont();
    initLetterMesh(gLogoMesh, 0);
    initTitleTextures();
    DrawSync(0);
    VSync(0);
    LoadTPage(gTitlePixels, 0, 0, 0x2C0, 0, 0x100, 0x100);
    for (i = 0; i < 7; i++) {
        DrawSync(0);
        VSync(0);
        LoadClut(gTitleCluts[i], 0x300, i);
    }
    DrawSync(0);
    VSync(0);
    createTask(titleLoadTask, 1, 0x2C);
    gGameMode = 13;
    gLoadDone = 0;
    gFrameIndex = 0;
    gVblankCount = 3;
    drawFrame();
    *(s32 *)gCurTask->vals = 0;
    gCurTask->func = gameTask;
}

void titleLoadTask(void) {
    gLoadPtr = gLevelBuffer;
    gBuildingModel = (u8 *)0x80013000;
    createTask(logoInitTask, 4, 0x12);
    startFileLoad(gLoadPtr, 0x87);
    gLoadDoneFunc = titleLoadDoneTask;
    gCurTask->func = loadFileTask;
}

void titleLoadDoneTask(void) {
    loadCommonTextures();
    loadModel(getPackEntry(gLoadPtr, 1), gBuildingModel);
    loadSoundBank();
    initAnims();
    gLoadDone = 0;
    gLoadedLevel = gLevel;
    gCurTask->func = loadLevelTask;
}

void startLevelTask(void) {
    gFrameIndex = 0;
    gVblankCount = 3;
    gMainTask = gCurTask;
    drawFrame();
    createFloorIntro();
    gGameMode = 1;
    gLoadDone = 0;
    createTask(loadLevelTask, 1, 0x2C);
    gLoadedLevel = gLevel;
    *(s32 *)gCurTask->vals = 0;
    gCurTask->func = gameTask;
}

void initLevel(void) {
    PackedFT4 *p0;
    PackedFT4 *p1;
    s16 i;

    gUnusedInit0 = 0;
    gUnusedInit1 = 0;
    gUnusedInit2 = 0;
    gGameComplete = 0;
    gFloorFailed = 0;
    gAlertShoutCount = randRange(2);
    gAimShoutCount = randRange(6);
    gLevelUsed = -1;
    gAimTargetDist = 0x7FFFFFFF;
    gAimTarget = NULL;
    switch (gLevel) {
    case 0:
    case 4:
    case 9:
    case 14:
    case 19:
    case 23:
        gHostagesSeen = 0;
        gHostagesFreed = 0;
    }
    gFadeCharacters = 0;
    p0 = gFrameBuffers[0].sprites;
    p1 = gFrameBuffers[1].sprites;
    for (gLevelObjectIndex = 0; gLevelObjectIndex < 500; gLevelObjectIndex++) {
        setPolyFT4(p0);
        setPolyFT4(p1);
        setShadeTex(p0, 1);
        setShadeTex(p1, 1);
        p0++;
        p1++;
    }
    for (i = 1; i < 0x80; i++) {
        ((s32 *)&gMainTask)[i] = 0;
    }
    gPauseTask = createTask(pauseInitTask, 1, 0x4C);
    createNoiseList();
    LoadClut((u16 *)gRadarClut, 0x280, 0xFF);
    createGasCloudList();
    createShardList();
    createCollisionTask();
    initShots();
    createHud();
    createHudModels();
    createWobbleTask();
    gMapTask = createTask(drawMapTask, 1, 0);
    createClearShotTask();
    createBodyList();
    createSpawner();
    buildPathTable();
    gPadTask = createTask(padTask, 1, 8);
    createItemList();
    createCamera();
    createRadar();
    gHudTask = createTask(scoreTask, 1, 0);
    if (gDemoMode == 0) {
        gTaskArgs[0] = 90;
        createTask(levelNameTask, 1, 0);
    }
    gMaxFrameTime = 0;
    ResetRCnt(0xF2000001);
    for (i = 0; i < 4; i++) {
        gAimSlots[i].used = 0;
    }
    gUnusedLevelStart = 0;
    gCameraTarget = 0;
    openVblankEvent();
    gUnusedVblank = 0;
    gVblankCount = 3;
    gNewGame = 0;
    gLoadedLevel = gLevel;
    updatePlayerSave();
    createTask(hostageTextTask, 1, 0);
    gHostageTextTimer = 0;
    gMaxPrimBytes = 0;
    renderDigits();
    setCdVolume(gSaveData->musicVolume * 4, 0);
}

void gameTask(void) {
    gTaskBarPos = 12;
    gFrameCount++;
    if (gLevelSelectOn[0] != 0 && (gPadMapped[1] & 0x800)) {
        updateLevelSelect();
    }
    switch (gGameMode) {
    case 1:
        drawFrame();
        if (gLoadDone != 0 && *(s32 *)gCurTask->vals == 0) {
            startTransition(3);
            *(s32 *)gCurTask->vals = -1;
        }
        break;
    case 6:
    case 7:
    case 8:
    case 12:
        padTask();
        flipFrame();
        break;
    case 11:
        gUnusedFrame = 0;
        drawFrame();
        if (gLevelSelectOn[0] != 0 && gLevel == gLoadedLevel && (gPadMapped[1] & 0x100)) {
            *(s32 *)gCurTask->vals = 0;
            freeSounds(gLevelSoundMem);
            startTransition(4);
            gLevelSelectOn[0] = 0;
            gHostagesSeen = 0;
            gHostagesFreed = 0;
            gLoadedLevel = gLevel - 1;
        }
        if (*(s32 *)gCurTask->vals == 0 && gPauseResult == 2) {
            *(s32 *)gCurTask->vals = -1;
            freeSounds(gLevelSoundMem);
            startTransition(7);
        }
        break;
    case 13:
        drawFrame();
        if (gLoadDone != 0) {
            gLevelUsed = 0;
            createTitle();
            gLogoState = 1;
            gGameMode = 12;
        }
        break;
    }
}

void drawFrame(void) {
    s16 i;
    s16 cur;
    s32 n;

    for (i = 0; i < 18; i++) {
        gActions[i] = gActionActive - 1;
    }
    if (gGameMode == 11) {
        updateCdAudio();
    }
    if (gGameMode == 1 || gGameMode == 13) {
        DrawSync(0);
        if (GetRCnt(0xF2000001) < 0x100) {
            VSync(0);
        }
        if (GetRCnt(0xF2000001) < 0x1FE) {
            VSync(0);
        }
        vblankHandler();
        gVblankCount = 3;
    } else {
        DrawSync(0);
        n = GetRCnt(0xF2000001);
        if (gMaxFrameTime < n) {
            gMaxFrameTime = n;
        }
    }
    waitFrameStep();
    while (gVblankCount < 2) {
    }
    gVblankCount = 0;
    PutDispEnv(&gFrameBuffers[gFrameIndex].disp);
    ClearOTagR(gFrameBuffers[gFrameIndex].ot, 0xA00);
    cur = gFrameIndex;
    n = gNextShadedFT4 - (PackedFT4 *)gFrameBuffers[cur].buf;
    gCurOt = gFrameBuffers[cur].ot;
    if (gMaxShadedFT4s < n) {
        gMaxShadedFT4s = n;
    }
    n = gNextRawFT4 - (PackedFT4 *)gFrameBuffers[cur].sprites;
    if (gMaxRawFT4s < n) {
        gMaxRawFT4s = n;
    }
    n = (u8 *)gNextPrim - (u8 *)gFrameBuffers[cur].prims;
    if (gMaxPrimBytes < n) {
        gMaxPrimBytes = n;
    }
    gFrameIndex = cur ^ 1;
    PutDrawEnv(&gFrameBuffers[gFrameIndex].draw);
    DrawOTag(&gFrameBuffers[gFrameIndex].ot[0x9FF]);
    gNextShadedFT4 = (PackedFT4 *)gFrameBuffers[gFrameIndex].buf;
    gNextRawFT4 = gFrameBuffers[gFrameIndex].sprites;
    gNextPrim = gFrameBuffers[gFrameIndex].prims;
    ResetRCnt(0xF2000001);
}

void flipFrame(void) {
    DrawOTag(&gFrameBuffers[gFrameIndex].ot[0x9FF]);
    DrawSync(0);
    VSync(0);
    tickSoundClock();
    if (GetRCnt(0xF2000001) < 0x200) {
        VSync(0);
    }
    tickSoundClock();
    PutDispEnv(&gFrameBuffers[gFrameIndex].disp);
    ClearOTagR(gFrameBuffers[gFrameIndex].ot, 0xA00);
    gCurOt = gFrameBuffers[gFrameIndex].ot;
    gFrameIndex ^= 1;
    PutDrawEnv(&gFrameBuffers[gFrameIndex].draw);
    gNextShadedFT4 = (PackedFT4 *)gFrameBuffers[gFrameIndex].buf;
    gNextRawFT4 = gFrameBuffers[gFrameIndex].sprites;
    gNextPrim = gFrameBuffers[gFrameIndex].prims;
    ResetRCnt(0xF2000001);
}

void initPrimBuffers(void) {
    gNextShadedFT4 = (PackedFT4 *)gFrameBuffers[0].buf;
    gNextRawFT4 = (PackedFT4 *)gFrameBuffers[1].buf;
    for (gLevelObjectIndex = 0; gLevelObjectIndex < 0x47E; gLevelObjectIndex++) {
        setRGB0(gNextShadedFT4, 0x80, 0x80, 0x80);
        setRGB0(gNextRawFT4, 0x80, 0x80, 0x80);
        setPolyFT4(gNextShadedFT4);
        setPolyFT4(gNextRawFT4);
        setShadeTex(gNextShadedFT4, 0);
        setShadeTex(gNextRawFT4, 0);
        gNextShadedFT4++;
        gNextRawFT4++;
    }
    gLevelObjectIndex = 0;
    gNextShadedFT4 = gFrameBuffers[0].sprites;
    gNextRawFT4 = gFrameBuffers[1].sprites;
    for (; gLevelObjectIndex < 0x1F4; gLevelObjectIndex++) {
        setRGB0(gNextShadedFT4, 0x80, 0x80, 0x80);
        setRGB0(gNextRawFT4, 0x80, 0x80, 0x80);
        setPolyFT4(gNextShadedFT4);
        setPolyFT4(gNextRawFT4);
        setShadeTex(gNextShadedFT4, 1);
        setShadeTex(gNextRawFT4, 1);
        gNextShadedFT4++;
        gNextRawFT4++;
    }
}

void createWobbleTask(void) {
    s16 i;

    createTask(wobbleTask, 1, 0);
    for (i = 0; i < 16; i++) {
        gWobble[i] = randRange(360) - 180;
        gWobbleSpeed[i] = 0;
    }
}

void wobbleTask(void) {
    s16 i;

    for (i = 0; i < 16; i++) {
        gWobble[i] += gWobbleSpeed[i];
        if (gWobble[i] > 0) {
            gWobbleSpeed[i]--;
            if (gWobble[i] > 180) {
                gWobble[i] = 180;
            }
        } else {
            gWobbleSpeed[i]++;
        }
    }
}

void openVblankEvent(void) {
    if (gVblankEvent == 0) {
        EnterCriticalSection();
        gVblankEvent = OpenEvent(0xF2000003, 2, 0x1000, vblankHandler);
        EnableEvent(gVblankEvent);
        SetRCnt(0xF2000003, 1, 0x1000);
        StartRCnt(0xF2000003);
        ResetRCnt(0xF2000003);
        ExitCriticalSection();
    }
}

void closeVblankEvent(void) {
    if (gVblankEvent != 0) {
        EnterCriticalSection();
        CloseEvent(gVblankEvent);
        gVblankEvent = 0;
        ExitCriticalSection();
    }
}

long vblankHandler() {
    gVblankCount++;
    gCdPollTimer--;
    tickSoundClock();
}

void *allocLevelMem(s32 size) {
    s32 old = (s32)gLoadPtr;

    gLoadPtr = align4((void *)(size + old));
    return (void *)old;
}

void loadSoundBank(void) {
    initSound();
    initVoices();
    setMasterVolume(0x3FFF, 0);
    gCommonSoundMem = loadSounds(0, getPackEntry(gLoadPtr, 2));
}


void updateLevelSelect(void) {
    void *prim = gNextPrim;
    s16 n = gLevelSelectRow;
    u8 col[4] = {0xFF, 0xFF, 0xFF, 0};

    gNextPrim = prim;
    if (gPadPressed[1] & 0x8000) {
        gLoadedLevel = --gLevel;
    }
    if (gPadPressed[1] & 0x2000) {
        gLoadedLevel = ++gLevel;
    }
    if (gPadPressed[1] & 0x1000) {
        gLevelSelectRow = n - 1;
    }
    if (gPadPressed[1] & 0x4000) {
        gLevelSelectRow++;
    }
    if (gLevelSelectColumn < 0) {
        gLevelSelectColumn = 0;
    }
    if (gLevelSelectColumn >= 8) {
        gLevelSelectColumn = 7;
    }
    if (gLevelSelectRow < 0) {
        gLevelSelectRow = 11;
    }
    if (gLevelSelectRow >= 12) {
        gLevelSelectRow = 0;
    }
    if (gLevel < 0) {
        gLevel = 23;
    }
    if (gLevel >= 24) {
        gLevel = 0;
    }
    drawText(40, 224, "LEVEL", 0x600, 0x280, col, col);
    drawText(100, 224, gLevelInfo[gLevel].name, 0x600, 0x280, col, col);
    drawText(220, 224, gLevelInfo[gLevel].desc, 0x600, 0x280, col, col);
}

int initCdAudio(void) {
    u8 param[16];

    param[0] = 5;
    CdControlB(0xE, param, 0);
    gCdTrackCount = CdGetToc(gCdToc);
    gCdAudioState = 2;
    return -1;
}

/* CdlGetlocP result: track, index, min, sec, frame, amin, asec, aframe */
static u8 gCdPos[8];

int updateCdAudio(void) {
    s16 track = gCdTrack;

    if (track == -1 || gCdPollTimer >= 0) {
        return;
    }
    gCdPollTimer = 20;
    if (gCdAudioState != 0) {
        return;
    }
    if (track != gCdNextTrack) {
        gCdTrack = gCdNextTrack;
        gCdTrackEnd = gCdToc[gCdNextTrack + 1][1] + gCdToc[gCdNextTrack + 1][0] * 90 - 2;
    }
    CdControlB(0x11, 0, gCdPos);
    if (gCdPos[5] * 90 + gCdPos[6] >= gCdTrackEnd) {
        playCdTrack(gCdTrack - 2);
    }
}

void stopCdAudio(void) {
    u8 result[8];

    if (gCdAudioState != 2) {
        CdControlB(8, 0, result);
        VSync(0);
        gCdAudioState = 2;
    }
}

void resumeCdAudio(void) {
    u8 result[8];

    if (gCdAudioState == 1) {
        CdControlB(3, 0, result);
        gCdAudioState = 0;
    }
}

void pauseCdAudio(void) {
    u8 result[8];

    if (gCdAudioState == 0) {
        CdControlB(9, 0, result);
        gCdAudioState = 1;
    }
}

s32 playCdTrack(s16 track) {
    u8 unused[56];

    gCdAudioState = 0;
    gCdTrack = track + 2;
    gCdNextTrack = gCdTrack;
    gCdTrackEnd = gCdToc[gCdNextTrack + 1][1] + gCdToc[gCdNextTrack + 1][0] * 90 - 2;
    CdControlB(2, gCdToc[track + 2], 0);
    CdControlB(0xE, (unsigned char *)5, 0);
    CdControl(3, 0, 0);
    gTaskArgs[0] = track;
    gTaskArgs[1] = 30;
    gCdPollTimer = 20;
    return -1;
}

void playLevelMusic(void) {
    playCdTrack(gLevel % 3 + 15);
}

typedef struct {
    u8 val0;
    u8 val1;
    u8 val2;
    u8 val3;
} CdlATV;
extern int CdMix(CdlATV *vol);

void setCdMixVolume(s32 vol) {
    CdlATV atv;

    atv.val0 = vol;
    atv.val1 = vol;
    atv.val2 = 0;
    atv.val3 = 0;
    CdMix(&atv);
}

void levelNameTask(void) {
    char text[32];

    switch (gLevel) {
    case 3:
    case 8:
    case 13:
    case 18:
    case 22:
        drawText(160, (gScreenHeight >> 1) - 30, "BONUS LEVEL", 0x600, 0x600, gColorRed, gColorWhite);
        drawText(160, (gScreenHeight >> 1) + 30, "RESCUE THE HOSTAGES", 0x600, 0x600, gColorRed, gColorWhite);
        break;
    default:
        strcpy(text, "LEVEL ");
        strcpy(text + 6, gLevelInfo[gLevel].name);
        drawText(160, (gScreenHeight >> 1) - 30, text, 0x600, 0x600, gColorRed, gColorWhite);
        drawText(160, (gScreenHeight >> 1) + 30, gLevelInfo[gLevel].desc, 0xAF0, 0x600, gColorRed, gColorWhite);
        break;
    }
    if (gCurTask->args[0] != 0) {
        gCurTask->args[0]--;
    } else {
        removeCurrentTask();
    }
}

/* never read */
s32 gUnusedMain = 0;

void flushICache(void) {
    DrawSync(0);
    EnterCriticalSection();
    FlushCache();
    ExitCriticalSection();
}

void waitFrameStep(void) {
    volatile u16 *pad;

    if (gFrameStep != 0) {
        pad = &gPadPressed[1];
        do {
            padTask();
            if (*pad & 0x20) {
                return;
            }
        } while (!(*pad & 0x800));
        gFrameStep = 0;
    }
}

void latchPadEvents(void) {
    short i = 1;
    int n;

    while (1) {
        gPadPressed[i] = gPadPressedBuf[i];
        gPadReleased[i] = gPadReleasedBuf[i];
        gPadPressedBuf[i] = 0;
        gPadReleasedBuf[i] = 0;
        n = i--;
        if (n == 0) break;
    }
}

void readPads(void) {
    s16 i;

    for (i = 0; i < 2; i++) {
        if (gPadBuffers[i][0] != 0) {
            gPadConnected[i];
            gPadPrev[i] = gPadHeld[i];
            gPadHeld[i] = 0;
            gPadPressedBuf[i] |= ~gPadPrev[i] & gPadHeld[i];
            gPadReleasedBuf[i] |= gPadPrev[i] & ~gPadHeld[i];
            gPadConnected[i] = 0;
        } else if (gPadBuffers[i][1] == 0x41) {
            gPadPrev[i] = gPadHeld[i];
            gPadHeld[i] = ~(gPadBuffers[i][3] + (gPadBuffers[i][2] << 8));
            gPadPressedBuf[i] |= ~gPadPrev[i] & gPadHeld[i];
            gPadReleasedBuf[i] |= gPadPrev[i] & ~gPadHeld[i];
            gPadConnected[i] = 1;
        } else {
            gPadPrev[i] = gPadHeld[i];
            gPadHeld[i] = 0;
            gPadPressedBuf[i] |= ~gPadPrev[i] & gPadHeld[i];
            gPadReleasedBuf[i] |= gPadPrev[i] & ~gPadHeld[i];
            gPadConnected[i] = 0;
        }
    }
}

extern char gBallroomText[];
extern char gBonus1Text[];
extern char gBonus2Text[];
extern char gBonus3Text[];
extern char gBonus4Text[];
extern char gBonus5Text[];
extern char gComputers1Text[];
extern char gComputers2Text[];
extern char gComputers3Text[];
extern char gConstruction1Text[];
extern char gConstruction2Text[];
extern char gConstruction3Text[];
extern char gExecutive1Text[];
extern char gExecutive2Text[];
extern char gGarageText[];
extern char gMaintenance1Text[];
extern char gMaintenance2Text[];
extern char gMaintenance3Text[];
extern char gOffice1Text[];
extern char gOffice2Text[];
extern char gOffice3Text[];
extern char gOffice4Text[];
extern char gReceptionText[];
extern char gSecretText[];
extern char gVaultText[];

/* progress, number, description; the last one is the secret level */
LevelInfo gLevelInfo[25] = {
    {0, "1", gGarageText},
    {1, "2", gReceptionText},
    {2, "3", gConstruction1Text},
    {2, "B1", gBonus1Text},
    {3, "4", gOffice1Text},
    {4, "5", gMaintenance1Text},
    {5, "6", gComputers1Text},
    {6, "7", gExecutive1Text},
    {6, "B2", gBonus2Text},
    {7, "8", gConstruction2Text},
    {8, "9", gOffice2Text},
    {9, "10", gBallroomText},
    {10, "11", gMaintenance2Text},
    {10, "B3", gBonus3Text},
    {11, "12", gOffice3Text},
    {12, "13", gConstruction3Text},
    {13, "14", gVaultText},
    {14, "15", gComputers2Text},
    {14, "B4", gBonus4Text},
    {15, "16", gExecutive2Text},
    {16, "17", gOffice4Text},
    {17, "18", gMaintenance3Text},
    {17, "B5", gBonus5Text},
    {18, "19", gComputers3Text},
    {0, "666", gSecretText},
};

typedef struct {
    u8 *c[10];
} DigitColors;


void drawLoadProgressFlip(void) {
    TILE_1 t;
    DigitColors cols = {
        {
            gColorWhite, gColorGrey, gColorGreen, gColorRed, gColorDarkRed, gColorBrown,
            gColorBlue, gColorYellow, gColorOrange, gColorPeach,
        },
    };
    s16 tens = gLoadProgress / 10;
    s16 ones = gLoadProgress % 10;

    t.x0 = ones * 10 + 40;
    t.y0 = tens * 10 + 40;
    t.r0 = cols.c[ones][0];
    t.g0 = cols.c[ones][1];
    t.b0 = cols.c[ones][2];
    setlen(&t, 2);
    setcode(&t, 0x70);
    DrawPrim(&t);
    t.x0 = 0xA0;
    t.y0 = 0xC8;
    t.r0 = cols.c[tens][0];
    t.g0 = cols.c[tens][1];
    t.b0 = cols.c[tens][2];
    setlen(&t, 2);
    setcode(&t, 0x70);
    DrawPrim(&t);
    flipFrame();
    if (++gLoadProgress >= 100) {
        gLoadProgress = 0;
    }
}

void drawLoadProgress(void) {
    TILE_1 t;
    DigitColors cols = {
        {
            gColorWhite, gColorGrey, gColorGreen, gColorRed, gColorDarkRed, gColorBrown,
            gColorBlue, gColorYellow, gColorOrange, gColorPeach,
        },
    };
    s16 tens = gLoadProgress / 10;
    s16 ones = gLoadProgress % 10;

    t.x0 = ones * 10 + 40;
    t.y0 = tens * 10 + 40;
    t.r0 = cols.c[ones][0];
    t.g0 = cols.c[ones][1];
    t.b0 = cols.c[ones][2];
    setlen(&t, 2);
    setcode(&t, 0x70);
    DrawPrim(&t);
    t.x0 = 0xA0;
    t.y0 = 0xC8;
    t.r0 = cols.c[tens][0];
    t.g0 = cols.c[tens][1];
    t.b0 = cols.c[tens][2];
    setlen(&t, 2);
    setcode(&t, 0x70);
    DrawPrim(&t);
    if (++gLoadProgress >= 100) {
        gLoadProgress = 0;
    }
}

void renderDigits(void) {
    gTextOt = 0x9FE;
    if (gFrameIndex == 0) {
        addDrawEnvBack(320, 0, 0, 320, 0, 320, gScreenHeight);
    } else {
        addDrawEnvBack(0, 0, 0, 0, 0, 320, gScreenHeight);
    }
    drawText(100, 56, "0123456789", 0x800, 0x800, gColorGrey, gColorGrey);
    addDrawEnvBack(640, 0, 0, 640, 0, 320, 120);
}

void addDrawEnvBack(s16 ofsx, s16 ofsy, u8 isbg, s16 x, s16 y, s16 w, s16 h) {
    DR_ENV *prim = gNextPrim;
    DRAWENV env;

    env.clip.x = x;
    env.clip.y = y;
    env.clip.w = w;
    env.clip.h = h;
    env.ofs[0] = ofsx;
    env.ofs[1] = ofsy;
    env.tw.x = 0;
    env.tw.y = 0;
    env.tw.w = 255;
    env.tw.h = 255;
    env.dtd = 255;
    env.dfe = 255;
    env.isbg = isbg;
    env.r0 = 0;
    env.g0 = 0;
    env.b0 = 0;
    SetDrawEnv(prim, &env);
    addPrim(gCurOt + 0x9FE, prim);
    prim++;
    gNextPrim = prim;
}

/* Separate arrays here, one struct (Pools) in dh1.c: see docs/tu-map.md. */
extern s16 gPools[3];

void initTasks(void) {
    s32 left;
    u8 *p;
    s16 i;

    gPool2MaxSize = 0;
    gPool1MaxSize = 0;
    gPool0MaxSize = 0;
    gPool2MinSize = 0x800;
    gPool1MinSize = 0x800;
    gPool0MinSize = 0x800;
    gPoolInfo.count[0] = 0x1C;
    gPoolInfo.count[1] = 0x10;
    gPoolInfo.count[2] = 0x10;
    gPoolInfo.size[0] = 0x400;
    gPoolInfo.size[1] = 0x200;
    gPoolInfo.size[2] = 0x168;
    gPoolInfo.unk8 = 5;
    left = 0x10000;
    p = gTaskMem;
    for (i = 0; i < gPoolInfo.count[0]; i++) {
        if (left - gPoolInfo.size[0] < 0) {
            gPoolInfo.count[0] = i;
            break;
        }
        gPool0Ptrs[i] = p;
        gPool0Used[i] = 0;
        p += gPoolInfo.size[0];
        left -= gPoolInfo.size[0];
    }
    if (left > 0) {
        for (i = 0; i < gPoolInfo.count[1]; i++) {
            if (left - gPoolInfo.size[1] < 0) {
                gPoolInfo.count[1] = i;
                break;
            }
            gPool1Ptrs[i] = p;
            gPool1Used[i] = 0;
            p += gPoolInfo.size[1];
            left -= gPoolInfo.size[1];
        }
    } else {
        gPoolInfo.count[1] = 0;
    }
    if (left > 0) {
        for (i = 0; ; i++) {
            if (left - gPoolInfo.size[2] < 0) {
                gPoolInfo.count[2] = i;
                break;
            }
            gPool2Ptrs[i] = p;
            gPool2Used[i] = 0;
            p += gPoolInfo.size[2];
            left -= gPoolInfo.size[2];
        }
        gPoolInfo.count[2] = i;
    } else {
        gPoolInfo.count[2] = 0;
    }
    gPoolInfo.left = left;
    gNextTaskId = 0;
    gCurTask = gTasks;
    gTasks[0].pool = 0;
    gTasks[0].slot = 0;
    gPool0Used[0] = 0xFF;
    gFreeTasks = &gTasks[1];
    gTasks[0].next = gTasks;
    gTasks[0].prev = gTasks;
    gPoolInfo.total = gPoolInfo.count[0] + gPoolInfo.count[1] + gPoolInfo.count[2];
    gPools[0] = gPoolInfo.count[0];
    gPools[1] = gPoolInfo.count[1];
    gPools[2] = gPoolInfo.count[2];
    gTasks[0].vals = gPool0Ptrs[0];
    gPools[0] = gPoolInfo.count[0] - 1;
    for (i = 1; i < 0x80; i++) {
        gTasks[i].next = &gTasks[i + 1];
        ((s32 *)&gMainTask)[i] = 3;
    }
    gLastTaskNext = 0;
}
