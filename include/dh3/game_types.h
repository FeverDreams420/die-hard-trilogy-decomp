#ifndef DH3_GAME_TYPES_H
#define DH3_GAME_TYPES_H

/* Types that several game files use. */

#include "common.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"

typedef struct {
    s16 view;
    s16 infiniteLives;
    s16 timerOn;
    s16 detail;
    s16 pedalMin;
    s16 bigSprites;
    s16 extraView;
    s16 altSprites;
    s16 pedalMax;
    s16 skyFlyers;
    s16 jumpCheat;
    s16 dice;
    s16 clouds;
    s16 secretLevel;
    s16 pedalCentre;
} Unk800B61A4;

typedef struct {
    SVECTOR pts[5];
    s16 limit[3];
    u8 pad2E[0xA];
    s16 maxReverse;
    u8 pad3A[0xA];
    s16 step;
    u8 pad46[0x10];
    s16 cameraHeight;
    u8 pad58[0xC];
} Unk80092480;

typedef struct {
    s16 h0;
    s16 h1;
    s16 h2;
    s16 h3;
    s16 flags;
} Unk800B62C4_Cell;

typedef struct {
    u8 pad0[0x300];
    Unk800B62C4_Cell cells[1];
} Unk800B62C4_Block;

typedef struct {
    Unk800B62C4_Block *block;
    u8 pad4;
    u8 area;
    u8 id;
    u8 pad7;
} Unk800B62C4;

typedef struct {
    u8 pad[0x14];
    s32 drawFunc;
    s32 unk18;
} Unk80021854_Prim;

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
} Unk80021FC4_Src;

typedef struct {
    u8 pad0[0x1C];
    SVECTOR rot;
    SVECTOR vel;
    u8 pad2C[0x46];
    s16 camHeight;
} Unk80021FC4;

typedef struct {
    u8 pad0[8];
    s16 type;
    u8 padA[4];
    s16 unkE;
    VECTOR pos;
    s16 rotX;
    u16 rotY;
    s16 rotZ;
    u8 pad26[2];
    u8 sizeX[4];
    s32 sizeY;
    s32 sizeZ;
    u8 pad34[0x1C];
    VECTOR posFx;
    s16 speed;
    u8 pad62[0x42];
    s16 velX;
    s16 padA6;
    s16 velZ;
    u8 padAA[0x4A];
    s32 cornerVelY[4];
    u8 pad104[0x20];
    s16 turbo;
    u8 pad126[0x26];
    s16 airTime;
    u8 pad14E[0x26];
    s16 roll;
    s16 pitch;
    u8 pad178[0x1E];
    s16 externalView;
    u8 pad198[0x12];
    s16 cutscene;
    u8 pad1AC[0x36];
    s16 velYaw;
} Unk800B659C;

typedef struct {
    u8 maps[8][0x2F0];
    s16 currentPlayer;
    s16 textStyle;
    s16 musicVolume;
    s16 soundVolume;
    s16 gore;
    s16 usRelease;
    s16 mono;
    s16 attractMode;
} Unk800B6614;

typedef struct {
    s16 pan;
    s16 pitchExtra;
    s16 volume;
    s16 pitch;
    s16 sound;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    u8 unk18;
    u8 unk19;
    u8 unk1A;
} Unk8015EB3C;

typedef struct {
    u8 pad0[0x20];
    SVECTOR rot;
    u8 pad28[0x58];
    VECTOR v80;
    VECTOR v90;
    s16 unkA0;
    s16 unkA2;
    s16 unkA4;
    s16 padA6;
    s16 unkA8;
    s16 unkAA;
    s16 unkAC;
    s16 padAE[3];
    s16 unkB4;
    s16 padB6[3];
    s16 unkBC;
    s16 padBE;
    VECTOR vC0[2];
    u8 padE0[0x28];
    SVECTOR yaws[2];
    s16 progress;
    s16 unk11A;
    s16 unk11C;
    s16 pad11E;
    u8 pad120[0xC];
    u8 anim[2][0x30];
    u8 pad18C[4];
    s16 time;
    u8 pad192[6];
    VECTOR v198[2];
} Unk80024150;

typedef struct {
    s16 dispBuffer;
    s16 drawEnv;
    s16 scale;
    s16 view;
    void (*callback)(void);
} Unk800B5F34;

typedef struct {
    DRAWENV draw;
    DISPENV disp;
} Unk801FA658;

typedef struct {
    s32 x, y, z, pad;
} Unk80027744_Vec;

typedef struct {
    u8 pad0[0x50];
    s32 posFxX, posFxY, posFxZ;
    s32 pad5C[2];
    Unk80027744_Vec corners[4];
    s32 padA4[4];
    Unk80027744_Vec prevCorners[4];
    u8 padF4[0x1B4 - 0xF4];
    s32 prevPosFxX, prevPosFxY, prevPosFxZ;
} Unk80027744;

#define ABS(x) ((x) < 0 ? -(x) : (x))

typedef struct {
    u8 u0;
    u8 v0;
    u16 clut;
    u8 u1;
    u8 v1;
    u16 tpage0;
    u8 u2;
    u8 v2;
    u8 u3;
    u8 v3;
    u8 u1b;
    u8 v1b;
    u16 tpage2;
    u8 u1c;
    u8 v1c;
    u16 tpage1;
    u16 clut2;
    u8 cx;
    u8 cy;
    u16 cluts[8];
} Unk8018CDD4;

typedef struct {
    s32 v[4];
    s32 tex;
    s32 next;
    s32 unk18;
} Unk8002BFF4_Prim;

typedef struct {
    s32 base;
    u16 unk4;
    u16 pad6;
    Unk8002BFF4_Prim prims[1];
} Unk8002BFF4_Model;

typedef struct {
    u16 level;
    u16 unk2;
    u8 pad4[4];
    s16 name;
    s16 unkA;
} Unk800936C4;

typedef struct {
    u16 headTex;
    u16 shirtTex;
    u16 legsTex;
    u16 shoesTex;
    u16 overlayTex;
    u8 bodyType;
    u8 padB;
} Unk800928CC;

typedef struct {
    void (*func)();
    s16 obj;
    s16 arg;
} Unk800B615C;

typedef struct {
    s16 unk0;
    s16 unk2;
} Unk8003BA6C_Data;

typedef struct Unk8003BA6C_Task {
    u8 pad[0x1C];
    Unk8003BA6C_Data *data;
    u8 pad20[8];
    u8 unk28;
    u8 unk29;
    u8 unk2A;
} Unk8003BA6C_Task;

typedef struct {
    s32 x;
    s32 z;
    s32 targetX;
    s32 targetZ;
} Unk800B8540;

typedef struct {
    u8 pad0[0x10];
    VECTOR pos;
    s16 pad20;
    s16 rotY;
    u8 pad24[0x2C];
    s32 posFxX;
    s32 posFxY;
    s32 posFxZ;
    u8 pad5C[0xB8];
    s16 steer;
    u8 pad116[0x38];
    u16 padHeld;
    u8 pad150[0xA];
    s16 path;
    s16 pathPoint;
    s16 wallHits;
    u8 pad160[0xA];
    s16 slowing;
    s16 pad16C;
    s16 unk16E;
    u8 pad170[0x2E];
    s16 swayX;
    u8 pad1A0[4];
    s16 swayXSpeed;
    s16 swayZ;
    s16 swayZSpeed;
    u8 pad1AA[0x22];
    s16 sinkTime;
} Unk80040450;

typedef struct {
    u8 pad0[4];
    u8 hasSpawner;
} Unk8005C1BC_Src;

typedef struct {
    u8 pad0[4];
    u8 hasSpawner;
} Unk800451B4Src;

typedef struct {
    u8 pad[0xF0];
    s16 unkF0;
} Unk80077300;

typedef struct {
    u8 pad0[8];
    s16 model;
    u8 padA[2];
    s16 lookAhead;
    s16 state;
    VECTOR pos;
    s16 rotX;
    s16 rotY;
    s16 rotZ;
    u8 pad26[2];
    u8 size[0x10];
    s16 localVelX;
    u8 pad3A[2];
    s16 localVelZ;
    u8 pad3E[0x32];
    s16 offscreenTime;
    u8 pad72[6];
    VECTOR start;
    s16 wobbleTime;
    u8 pad8A[0xE];
    u8 *obj;
} Unk800462E4;

typedef struct {
    int *p;
    int pad[3];
} Entry16;

typedef struct {
    s16 prevId;
    s16 id;
    s16 unk4;
    u8 pad6[2];
    s32 prevTime;
    s32 time;
    s32 blend;
    s16 flags;
    s16 blendState;
    u8 pad18[2];
    s16 blendStep;
    u16 noBlend;
    u8 pad1E[0xA];
    s16 size;
    u8 limbWidth;
} Unk80048B74;

typedef struct {
    u16 prevId;
    u16 id;
    u8 pad4[2];
    s16 speed;
    u32 prevTime;
    u32 time;
    u32 blend;
    u16 flags;
    u16 blendState;
    u8 pad18[2];
    u16 blendStep;
    u16 noBlend;
    u16 headTex;
} Anim;

typedef struct {
    s32 unk0;
    u8 pad4[0xC];
} Unk801984F4;

typedef struct {
    u8 pad0[0x1C];
    void *menu;
    s16 fade[6];
    s16 state[6];
    s16 pedalPos;
    s16 pad3A;
    s16 unk3C;
    s16 pad3E;
    s16 unk40;
} Unk800517F0;

typedef struct {
    u8 pad0[0xE];
    s16 state;
    u8 pos[0xB2];
    s16 crashDelay;
} Unk800570A8;

typedef struct {
    SVECTOR *v[4];
    u16 col;
    u16 flags;
    s32 unk14;
    s32 unk18;
} Unk8005D3DC;

typedef struct {
    SVECTOR *v[4];
    u8 pad10[2];
    u16 pad12;
    s32 drawFunc;
    s32 unk18;
} Unk8005F7EC_Prim;

typedef struct {
    u8 pad0[4];
    s16 count;
    u8 pad6[2];
    Unk8005F7EC_Prim prims[1];
} Unk8005F7EC;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Unk8002A35C;

typedef struct {
    SVECTOR *v[4];
    u16 tex;
    u16 clut;
} Unk80030328_Face;

typedef struct {
    SVECTOR *v[4];
    u16 tex;
    u16 flags;
    s32 drawFunc;
    s32 unk18;
} Unk8003A440_Face;

typedef struct {
    s16 pan;
    s16 pitchExtra;
    s16 volume;
    s16 pitch;
    s16 sound;
    s16 padA;
    u32 state;
    union {
        s32 any;
        struct {
            s16 pan;
            s16 vol;
        } d;
    } fade;
    s16 bend;
    s16 unk16;
    u8 pad18[0xC];
    s32 callback;
} Unk801DA6D0;

typedef struct {
    u8 pad0[8];
    s16 type;
    u8 padA[6];
    VECTOR pos;
    SVECTOR rot;
    u8 pad28[0x28];
    VECTOR world;
    u8 pad60[4];
    VECTOR probe[4];
} Unk8001F1DC;

typedef struct {
    u8 pad0[8];
    s16 type;
    u8 padA[6];
    VECTOR pos;
    SVECTOR rot;
    u8 pad28[0x28];
    VECTOR posFx;
    s16 speed;
    s16 pad62;
    VECTOR corners[4];
    SVECTOR vel;
    SVECTOR tilt;
    VECTOR prevCorners[4];
    u8 padF4[0x6A];
    s16 wallHits;
} Unk80026D44;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Unk800272A0Pos;

typedef struct {
    u8 pad0[8];
    s16 type;
    u8 padA[6];
    VECTOR pos;
    SVECTOR rot;
    u8 pad28[0x28];
    VECTOR posFx;
    s16 speed;
    s16 pad62;
    VECTOR corners[4];
    SVECTOR vel;
    SVECTOR tilt;
    u8 padB4[0x50];
    s32 cornerY[4];
    u8 pad114[0x38];
    s16 airTime;
    u8 pad14E[0x10];
    s16 wallHits;
    u8 pad160[0x7C];
    s16 wallHitTimer;
    u8 pad1DE[0x26];
    Unk800272A0Pos prevCornerY;
    u8 pad210[4];
    s16 prevRotY;
} Unk800272DC;

typedef struct {
    u8 pad0[0x20];
    SVECTOR rot;
    u8 pad28[0x7C];
    SVECTOR vel;
    u16 tiltX;
    u8 padAE[2];
    u16 tiltZ;
} Unk80027794;

typedef struct {
    u8 pad0[0x1FE];
    s16 sirenTimer;
    s16 sirenOn;
} Unk8002AC94;

#endif /* DH3_GAME_TYPES_H */
