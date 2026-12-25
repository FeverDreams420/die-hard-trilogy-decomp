#include "common.h"
#include "psyq/libetc.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "dh1/gun.h"
#include "dh1/menu.h"
#include "dh1/object.h"
#include "dh1/prim.h"
#include "dh1/psyq.h"
#include "dh1/state.h"
#include "dh1/actor/enemy.h"
#include "dh1/effect/effect.h"
#include "dh1/engine/exe_load.h"
#include "dh1/engine/movie.h"
#include "dh1/engine/task.h"
#include "dh1/gfx/draw.h"
#include "dh1/gfx/gte.h"
#include "dh1/gfx/model.h"
#include "dh1/level/floor_intro.h"
#include "dh1/level/level_flow.h"
#include "dh1/level/level_load.h"
#include "dh1/level/path.h"
#include "dh1/main.h"
#include "dh1/object/level_object.h"
#include "dh1/object/scenery.h"
#include "dh1/ui/cheat.h"
#include "dh1/ui/high_score.h"
#include "dh1/ui/hud.h"
#include "dh1/ui/menu.h"
#include "dh1/ui/radar.h"
#include "dh1/ui/text.h"
#include "dh1/ui/title.h"

extern char gDieHardText[];
extern u8 gTitleMenu[];
extern u8 gTitleMenuContinue[];
extern u16 gTitleClutRows[];
extern char gLoadingText[];
extern SVECTOR gLogoUnusedRot;
extern SVECTOR gLogoViewOffset;
extern SVECTOR gLogoViewOrigin;
extern SVECTOR gLogoUnusedEnd;
extern s16 gUnusedSwitch8;
extern s16 gUnusedSwitch9;
extern s16 gSoundTestId;
extern s16 gUnusedSwitch11;
extern s16 gCheatGrenades;
extern s16 gUnusedSwitch23;
extern s16 gUnusedTitle;
void exitGameTask(void);
void clearSwitches(void);

INCLUDE_DATA("asm/dh1/nonmatchings/ui/title", gTitleMenu);

INCLUDE_DATA("asm/dh1/nonmatchings/ui/title", gTitleMenuContinue);

INCLUDE_DATA("asm/dh1/nonmatchings/ui/title", gLogoMesh);

INCLUDE_DATA("asm/dh1/nonmatchings/ui/title", gTitlePixels);

INCLUDE_DATA("asm/dh1/nonmatchings/ui/title", gTitleCluts);

INCLUDE_DATA("asm/dh1/nonmatchings/ui/title", gTitleClutRows);
s16 drawMenu(void *arg, s32 shadow);

INCLUDE_RODATA("asm/dh1/nonmatchings/ui/title", gDieHardText);

INCLUDE_SDATA("asm/dh1/nonmatchings/ui/title", gCdFiles);

INCLUDE_SDATA("asm/dh1/nonmatchings/ui/title", gLoadingText);

INCLUDE_SDATA("asm/dh1/nonmatchings/ui/title", gLogoUnusedRot);

INCLUDE_SDATA("asm/dh1/nonmatchings/ui/title", gLogoViewOffset);

INCLUDE_SDATA("asm/dh1/nonmatchings/ui/title", gLogoViewOrigin);

INCLUDE_SDATA("asm/dh1/nonmatchings/ui/title", gLogoUnusedEnd);

INCLUDE_SDATA("asm/dh1/nonmatchings/ui/title", gLogoUnusedColor);

void titleTask(void) {
    MenuScreen *data = (MenuScreen *)gCurTask->vals;
    u16 c = 0;
    s16 hold;
    s16 draw;
    s16 text;
    s16 on;
    POLY_F4 *p;
    s16 h;

    if (gSaveData->attractMode != 0 && gPadMapped[0] != 0) {
        gSaveData->attractMode = 0;
    }
    hold = 0;
    draw = 0;
    on = -1;
    switch (data->state) {
    case 0:
        if (gSwirlsDone == 3) {
            data->state++;
            data->fade = 0xFF;
            data->unk42 = 0;
            draw = on;
        }
        c = 0xFF;
        break;
    case 1:
        playMovie(0, -1);
        c = 0xFF;
        draw = on;
        data->state++;
        break;
    case 2:
        data->fade -= 8;
        draw = on;
        if (data->fade < 0) {
            data->fade = 0;
            data->state++;
        }
        c = data->fade;
        break;
    case 3:
        if (gMovieDone != 0 || data->timer == 0) {
            gMovieFramesLeft = 15;
            gDemoMode = on;
            if (gLevelUsed != 0) {
                gReuseLevel = on;
            }
            startTransition(3);
            data->state++;
        } else {
            data->timer--;
            hold = on;
        }
        break;
    }
    text = on;
    if (text) {
        drawText(160, 105, gDieHardText, 0xA28, 0x800, gColorDarkRed, gColorRed);
    }
    if (hold) {
        updateMenu(data, 0, 0, 0);
    }
    drawMenu(data, 0);
    if (draw) {
        p = gNextPrim;
        h = gScreenHeight;
        p->r0 = c;
        p->g0 = c;
        p->b0 = c;
        setlen(p, 5);
        setcode(p, 0x2A);
        p->x0 = p->x2 = 0;
        p->y0 = p->y1 = 0;
        p->x1 = p->x3 = 320;
        p->y2 = p->y3 = h;
        addPrim(gCurOt + 0x9FE, p);
        p++;
        SetDrawMode((DR_MODE *)p, 1, 1, GetTPage(0, 2, 0, 0x100), NULL);
        addPrim(gCurOt + 0x9FE, (DR_MODE *)p);
        gNextPrim = (DR_MODE *)p + 1;
    }
}

void createTitle(void) {
    MenuScreen *data;

    if (gGameMode != 13) {
        removeTasksByFlags(15);
    }
    gMovieFramesLeft = 1;
    gDemoMode = 0;
    data = (MenuScreen *)createTask(titleTask, 1, 0x4C)->vals;
    if (gSaveData->players[gSaveData->currentPlayer].level) {
        data->page = gTitleMenuContinue;
    } else {
        data->page = gTitleMenu;
    }
    resetMenu(data);
    gUnusedTitle = 0;
    data->timer = 600;
    if (gGameMode == 13) {
        gSwirlsDone = 0;
        data->state = 0;
        if (gFrameIndex) {
            data->unk48 = 10;
        } else {
            data->unk48 = 11;
        }
    } else {
        data->state = 2;
        data->unk48 = 2;
        data->fade = 0xFF;
        playMovie(0, -1);
        if (!gMoviePlaying) {
            data->timer = 0;
        }
    }
    gGameMode = 12;
    data->closing = 0;
    gGameState.status.lives = 0;
}

void startNewGame(void) {
    MenuScreen *d = (MenuScreen *)gCurTask->vals;

    gNewGame = -1;
    gBonusPlayed = 0;
    gBonusLevel = 0;
    d->state = 5;
    if (gLevel == 0) {
        if (gLevelUsed != 0) {
            gReuseLevel = -1;
        }
        startTransition(3);
    } else {
        gLevel = 0;
        startTransition(4);
        gLoadedLevel = gLevel - 1;
    }
    gMovieFramesLeft = 15;
    clearSwitches();
}

void continueGame(void) {
    struct Player *p = &gSaveData->players[gSaveData->currentPlayer];

    gNewGame = 0;
    ((MenuScreen *)gCurTask->vals)->state = 5;
    switch (gLevel) {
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
    if (gLevel == p->level) {
        if (gLevelUsed != 0) {
            gReuseLevel = -1;
        }
        startTransition(3);
    } else {
        gLevel = p->level;
        startTransition(4);
        gLoadedLevel = gLevel - 1;
    }
    gGameState.score = p->scoreLow + ((p->scoreHigh & 0xFFF) << 16);
    gGameState.healthLost[0] = 0;
    gGameState.healthLost[1] = 0;
    gGameState.healthLost[2] = 0;
    gGameState.healthLost[3] = 0;
    gGameState.status.health = 12;
    gGameState.status.weapon = p->weapon & 7;
    if (gGameState.status.weapon == 1) {
        gGameState.status.ammo = 15;
    } else {
        gGameState.status.ammo = 30;
    }
    gGameState.status.armour = p->armour & 7;
    gGameState.status.lives = p->lives & 7;
    gGameState.status.grenades[0] = p->lives >> 3;
    gGameState.status.grenades[1] = p->weapon >> 3;
    gGameState.status.grenades[2] = p->armour >> 3;
    gHostagesSeen = p->hostagesSeen;
    gHostagesFreed = p->hostagesFreed;
    gGameState.status.ammo = p->ammo;
    gMovieFramesLeft = 15;
    if (p->scoreHigh & 0x8000) {
        gGameState.status.lives += 8;
    }
    if (p->scoreHigh & 0x4000) {
        gGameState.status.grenades[0] += 0x20;
    }
    if (p->scoreHigh & 0x2000) {
        gGameState.status.grenades[1] += 0x20;
    }
    if (p->scoreHigh & 0x1000) {
        gGameState.status.grenades[2] += 0x20;
    }
    clearSwitches();
}

void exitGame(void) {
    ((MenuScreen *)gCurTask->vals)->state = 5;
    gCurTask->func = exitGameTask;
}

void exitGameTask(void) {
    s16 *timer = &((MenuScreen *)gCurTask->vals)->state;

    if (*timer != 0) {
        (*timer)--;
        drawText(160, gScreenHeight >> 1, gLoadingText, 0x800, 0x400, gColorWhite, gColorBlue);
    } else {
        if (gMoviePlaying != 0) {
            stopMovie();
        }
        closeVblankEvent();
        DrawSync(0);
        VSync(0);
        StopPAD();
        SpuQuit();
        flushICache();
        startNextExe(1);
    }
}

extern void (*gObjectInitFuncs[])(LevelObject *, s32, s32);

void resetLevel(void) {
    SpawnTrigger *e = (SpawnTrigger *)gSpawnTriggers;
    LevelObject *p;
    s16 v;
    s32 hi;
    s32 lo;
    s16 i;

    for (i = 0; i < gSpawnTriggerCount; e++, i++) {
        if ((e->type &= 0x3F) == 0 && e->arg != 1) {
            e->arg /= 30;
        }
    }
    for (i = 0; i < gPathNodeCount; i++) {
        gPathNodes[i].liftYaw = 0;
        gPathNodes[i].liftModel = 0;
        gPathNodes[i].liftY = 0;
        gPathNodes[i].liftBusy = 0;
    }
    removePlacedPickups();
    for (i = 0; i < gLevelObjectCount; i++) {
        p = &gLevelObjects[i];
        v = p->type;
        if (v != -1) {
            hi = (v >> 8) & 0xFF;
            lo = v & 0xFF;
            if (hi >= 0x30) {
                gObjectInitFuncs[hi](p, hi, lo);
            }
            gLevelObjects[i].active = -1;
            gLevelObjects[i].box.damage = 0;
        }
    }
}

void runExe1Task(void) {
    s32 *timer = (s32 *)gCurTask->vals;

    if (*timer != 0) {
        (*timer)--;
        drawText(160, gScreenHeight >> 1, gLoadingText, 0x800, 0x400, gColorWhite, gColorBlue);
    } else {
        if (gMoviePlaying != 0) {
            stopMovie();
        }
        closeVblankEvent();
        DrawSync(0);
        VSync(0);
        StopPAD();
        SpuQuit();
        flushICache();
        startNextExe(1);
    }
}

void runExe1(void) {
    struct Task *task;

    removeTasksByFlags(15);
    task = createTask(runExe1Task, 1, 4);
    if (task != NULL) {
        *(s32 *)task->vals = 0x11;
    }
}

void runExe5Task(void) {
    s32 *timer = (s32 *)gCurTask->vals;

    if (*timer != 0) {
        (*timer)--;
        drawText(160, gScreenHeight >> 1, gLoadingText, 0x800, 0x400, gColorWhite, gColorBlue);
    } else {
        closeVblankEvent();
        DrawSync(0);
        VSync(0);
        StopPAD();
        SpuQuit();
        flushICache();
        startNextExe(5);
    }
}

void runExe5(void) {
    struct Task *task;

    removeTasksByFlags(15);
    task = createTask(runExe5Task, 1, 4);
    if (task != NULL) {
        *(s32 *)task->vals = 0x11;
    }
}

void clearSwitches(void) {
    gSwitches[0] = 0;
    gDrawStaticBoxes = 0;
    gDrawDynamicBoxes = 0;
    gDrawActorBoxes = 0;
    gDrawBlastBoxes = 0;
    gDrawPathNodes = 0;
    gUnusedSwitch8 = 0;
    gUnusedSwitch9 = 0;
    gSoundTestId = 0;
    gUnusedSwitch11 = 0;
    gSoundTestPitch = 0;
    gFrameStep = 0;
    gCheatFat = 0;
    gCheatSpinBodies = 0;
    gCheatVoicePitch = 0;
    gCheatWeapon = 0;
    gCheatGrenades = 0;
    gCheatNoisyObjects = 0;
    gCheatAltPad = 0;
    gDrawSkeletons = 0;
    gUnusedSwitch23 = 0;
}

MATRIX *setViewRotation3(SVECTOR *rot, MATRIX *m) {
    u16 ax, ay, az;
    s16 cx, sx, cy, sy, cz, sz;
    s32 sxsy, sxcy;

    ax = rot->vx;
    ay = rot->vy;
    sx = gSinTable[ax & 0xFFF];
    sy = gSinTable[ay & 0xFFF];
    sxsy = sx * sy;
    cy = gSinTable[(ay + 0x400) & 0xFFF];
    sxcy = sx * cy;
    az = rot->vz;
    cz = gSinTable[(az + 0x400) & 0xFFF];
    sz = gSinTable[az & 0xFFF];
    cx = gSinTable[(ax + 0x400) & 0xFFF];
    m->m[0][0] = -((cy * cz + (s16)(sxsy >> 12) * sz) >> 12);
    m->m[0][1] = -((-cx * sz) >> 12);
    m->m[0][2] = -((-sy * cz + (s16)(sxcy >> 12) * sz) >> 12);
    m->m[1][0] = -((cy * sz - (s16)(sxsy >> 12) * cz) >> 12);
    m->m[1][1] = -((cx * cz) >> 12);
    m->m[1][2] = -((-sy * sz - (s16)(sxcy >> 12) * cz) >> 12);
    m->m[2][1] = sx;
    m->m[2][0] = (u32)(cx * sy) >> 12;
    m->m[2][2] = (u32)(cx * cy) >> 12;
    return m;
}

void transformPointView(SVECTOR *rot, SVECTOR *v, SVECTOR *base, SVECTOR *out) {
    VECTOR tmp;

    setViewRotation3(rot, &gTempMatrix);
    ApplyMatrix(&gTempMatrix, v, &tmp);
    out->vx = base->vx + tmp.vx;
    out->vy = base->vy + tmp.vy;
    out->vz = base->vz + tmp.vz;
}

void updateLogoCamera(void) {
    gRelPos.vx = -gCameraPos.vx;
    gRelPos.vy = -gCameraPos.vy;
    gRelPos.vz = -gCameraPos.vz;
    setViewRotation3(&gCameraRot, &gViewMatrix);
    ApplyMatrix(&gViewMatrix, &gRelPos, &gTempVec);
    TransMatrix(&gViewMatrix, &gTempVec);
    SetRotMatrix(&gViewMatrix);
    SetTransMatrix(&gViewMatrix);
}

typedef struct {
    s16 clipX;
    u8 pad[0xDC26];
} FrameClip;
extern FrameClip gFrameClips[];

void setDrawAreaRows(s16 top, s32 bottom) {
    DR_AREA *prim = gNextPrim;
    RECT r;
    u32 *ot;

    r.x = gFrameClips[(s16)(gFrameIndex ^ 1)].clipX;
    r.y = top;
    r.w = 320;
    r.h = bottom - top;
    SetDrawArea(prim, &r);
    ot = gCurOt + 0x9FE;
    if (ot >= gCurOt && ot < gCurOt + 0x9FF) {
        AddPrim(ot, prim++);
    }
    gNextPrim = prim;
}

/* The logo flying past the camera before the title screen. */
typedef struct {
    s16 unk0; /* only written */
    s16 camYaw;
    u8 pad4[6];
    s16 progress;
    s16 z;
    s16 delay;
    s16 fade;
} LogoScene;

void logoFlyTask(void) {
    LogoScene *d = (LogoScene *)gCurTask->vals;
    ModelPos arg;

    SetGeomScreen(0x200);
    arg.x = 0x302;
    arg.y = 0x4C4;
    arg.z = d->z;
    if (d->fade < 0x1000) {
        d->fade += 0x100;
        drawScreenTint(0x1000 - d->fade);
    }
    if (d->z > 0) {
        d->z -= 0x400;
        drawBlackMesh(gLogoMesh, &arg);
    } else {
        gLogoState = 3;
        removeCurrentTask();
    }
    SetGeomScreen(0x100);
}

void logoFadeTask(void) {
    LogoScene *d = (LogoScene *)gCurTask->vals;
    SVECTOR rot = gLogoUnusedRot;
    SVECTOR v = gLogoViewOffset;
    SVECTOR base = gLogoViewOrigin;
    ModelPos arg;
    SVECTOR unused;
    SVECTOR end = gLogoUnusedEnd;

    SetGeomScreen(0x200);
    gCameraRot.vz = 0;
    gCameraRot.vy = d->camYaw;
    gCameraRot.vx = 0;
    v.vz = -1000;
    v.vy = -40;
    v.vx = 0;
    transformPointView(&gCameraRot, &v, &base, &gCameraPos);
    updateLogoCamera();
    arg.x = 0x302;
    arg.y = 0x4C4;
    arg.z = d->z;
    drawBlackMesh(gLogoMesh, &arg);
    d->fade -= 0x200;
    drawScreenTint(0x1000 - d->fade);
    if (d->fade < 0) {
        gLogoState = 2;
        gCurTask->func = logoFlyTask;
        SetGeomScreen(0x100);
    }
    SetGeomScreen(0x100);
}

extern CVECTOR gLogoUnusedColor;

void logoTask(void) {
    LogoScene *d = (LogoScene *)gCurTask->vals;
    SVECTOR rot = gLogoUnusedRot;
    SVECTOR v = gLogoViewOffset;
    SVECTOR base = gLogoViewOrigin;
    ModelPos arg;
    SVECTOR unused;
    SVECTOR end = gLogoUnusedEnd;
    CVECTOR col = gLogoUnusedColor;
    s16 t;

    SetGeomScreen(0x200);
    gCameraRot.vz = 0;
    gCameraRot.vy = d->camYaw;
    gCameraRot.vx = 0;
    t = d->progress;
    v.vz = lerp12(-1200, -800, t);
    v.vy = lerp12(-120, -40, t);
    v.vz = -2000;
    v.vy = -50;
    v.vx = 0;
    if (d->delay != 0) {
        d->delay--;
    } else if (d->progress < 0x1000) {
        d->progress += 0x40;
    }
    transformPointView(&gCameraRot, &v, &base, &gCameraPos);
    updateLogoCamera();
    if (gLogoState == 1) {
        d->fade = 0x1000;
        gCurTask->func = logoFadeTask;
    }
    arg.x = 0x302;
    arg.y = 0x4C4;
    arg.z = d->z;
    drawBlackMesh(gLogoMesh, &arg);
    SetGeomScreen(0x100);
}

typedef struct {
    char str[8];
} LogoName;

void logoInitTask(void) {
    LogoScene *v = (LogoScene *)gCurTask->vals;
    LogoName name = { "d" };

    v->z = 0x7210;
    v->progress = 0;
    v->delay = 10;
    v->fade = 0;
    createSwirl((s16 *)name.str);
    createSwirl((s16 *)name.str);
    createSwirl((s16 *)name.str);
    gCurTask->func = logoTask;
}

typedef struct {
    u8 u0, v0;
    u16 clut;
    u8 u1, v1;
    u16 tpage;
    u8 u2, v2;
    u16 pad0;
    u8 u3, v3;
    u16 pad1;
    u8 pad10[0x10];
    u8 u4, v4;
    u16 tpage2;
    u8 u5, v5;
    u16 tpage3;
    u8 pad28[0x14];
} EnvMapTex;
extern EnvMapTex gTitleTextures[8];

void initTitleTextures(void) {
    u16 *clut = gTitleClutRows;
    s16 i;

    for (i = 0; i < 8; i++) {
        s16 u = (i & 7) << 5;
        s16 v = ((i >> 3) & 7) << 5;

        gTitleTextures[i].u0 = u;
        gTitleTextures[i].v0 = v;
        gTitleTextures[i].u1 = u + 0x1F;
        gTitleTextures[i].v1 = v;
        gTitleTextures[i].u4 = u + 0x1F;
        gTitleTextures[i].v4 = v;
        gTitleTextures[i].u5 = u + 0x1F;
        gTitleTextures[i].v5 = v;
        gTitleTextures[i].u2 = u;
        gTitleTextures[i].v2 = v | 0x1F;
        gTitleTextures[i].u3 = u + 0x1F;
        gTitleTextures[i].v3 = v | 0x1F;
        gTitleTextures[i].tpage = GetTPage(0, 0, 0x2C0, 0);
        gTitleTextures[i].tpage2 = GetTPage(0, 2, 0x2C0, 0);
        gTitleTextures[i].tpage3 = GetTPage(0, 1, 0x2C0, 0);
        gTitleTextures[i].clut = GetClut(0x300, *clut++);
    }
}
