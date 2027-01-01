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
} Options;

typedef struct {
    SVECTOR pts[5];
    s16 limit[3];
    u8 pad2E[0xA];
    s16 maxReverse;
    u8 pad3A[0xA];
    s16 step;
    u8 pad46[6];
    s32 model;
    u8 pad50[6];
    s16 cameraHeight;
    u8 pad58[0xC];
} CarStats;

typedef struct {
    s16 h0;
    s16 h1;
    s16 h2;
    s16 h3;
    s16 flags;
} MapCellInfo;

typedef struct {
    u8 pad0[0x300];
    MapCellInfo cells[1];
} MapBlockData;

typedef struct {
    MapBlockData *block;
    u8 pad4;
    u8 area;
    u8 id;
    u8 pad7;
} MapBlockInfo;

typedef struct {
    SVECTOR *v[4];
    u8 pad10[2];
    u16 pad12;
    s32 drawFunc;
    s32 unk18;
} FlatPrim;

typedef struct {
    VECTOR pos;
    SVECTOR rot;
    void (*update)(void);
    SVECTOR rot1C;
    SVECTOR v;
    struct Task *target;
    u8 pad30[0x36];
    s16 unk66;
    u8 pad68[2];
    s16 unk6A;
    s16 heliTime;
    s16 unk6E;
    s16 unk70;
    s16 camHeight;
    u8 pad74[2];
    s16 unk76;
    s16 orbitYaw;
    s16 orbitTurn;
    s16 orbitTarget;
    s16 labelTime;
    SVECTOR aim;
    VECTOR base;
} Camera;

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
} SaveData;

typedef struct {
    s16 pan;
    s16 pitchExtra;
    s16 volume;
    s16 pitch;
    s16 sound;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 panParam;
    s16 volumeParam;
    s16 bend;
    s16 pitchParam;
    u8 unk18;
    u8 unk19;
    u8 unk1A;
} SoundRequest;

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
} WalkersCutscene;

typedef struct {
    s16 dispBuffer;
    s16 drawEnv;
    s16 scale;
    s16 view;
    void (*callback)(void);
} DrawStep;

typedef struct {
    DRAWENV draw;
    DISPENV disp;
} FrameDrawEnv;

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
} TexInfo;

typedef struct {
    s32 v[4];
    s32 tex;
    s32 next;
    s32 unk18;
} PackedModelPrim;

typedef struct {
    s32 base;
    u16 unk4;
    u16 pad6;
    PackedModelPrim prims[1];
} PackedModel;

typedef struct {
    u16 level;
    u16 section;
    u16 isSubway;
    s16 cdTrack;
    s16 name;
    s16 enclosed;
} StageInfo;

typedef struct {
    u16 headTex;
    u16 shirtTex;
    u16 legsTex;
    u16 shoesTex;
    u16 overlayTex;
    u8 bodyType;
    u8 padB;
} Look;

typedef struct {
    void (*func)();
    s16 obj;
    s16 arg;
} SpawnerDef;

typedef struct {
    s16 unk0;
    s16 unk2;
} TaskHead;

typedef struct TaskData {
    u8 pad[0x1C];
    TaskHead *data;
    u8 pad20[8];
    u8 unk28;
    u8 unk29;
    u8 unk2A;
} TaskData;

typedef struct {
    s32 x;
    s32 z;
    s32 targetX;
    s32 targetZ;
} PathHeader;

typedef struct {
    u8 pad0[4];
    u8 hasSpawner;
} TrainSrc;

typedef struct {
    u8 pad0[4];
    u8 hasSpawner;
} PickupSrc;

typedef struct {
    u8 pad[0xF0];
    s16 bufIndex;
} MovieStart;

typedef struct {
    u8 pad0[0xC];
    s16 unkC;
    s16 state;
    VECTOR pos;
    SVECTOR rot;
    s32 size;
    u8 pad2C[4];
    s32 unk30;
    u8 pad34[4];
    s16 localVelX;
    u8 pad3A[2];
    s16 localVelZ;
    u8 pad3E[0x12];
    s16 targetRot;
    s16 targetYaw;
    u8 pad54[0xC];
    s16 flingX;
    s16 flingY;
    s16 flingZ;
    u8 pad66[6];
    s16 timer;
    u8 *owner;
    s16 offscreenTime;
    u8 pad76[2];
    u8 anim[0x14];
    s16 animFlags;
    u8 pad8E[8];
    s16 headTex;
    u8 pad98[0xB];
    u8 bodyType;
    u8 padA4[0xC];
    s16 crossTime;
    s16 blasted;
    s16 groundY;
    s16 carriesItems;
    s16 spawner;
    s16 spawnerObj;
    s16 avoidDir;
    VECTOR home;
} Citizen;

typedef struct {
    u8 pad0[8];
    s16 model;
    s16 hitAngle;
    s16 lookAhead;
    s16 state;
    VECTOR pos;
    SVECTOR rot;
    s32 size[4];
    s16 localVelX;
    s16 localVelY;
    s16 localVelZ;
    u8 pad3E[0x12];
    s16 pushX;
    s16 unk52;
    s16 pushZ;
    u8 pad56[2];
    u16 cruiseSpeed;
    s16 dir;
    u8 pad5C[2];
    s16 targetYaw;
    s16 unk60;
    s16 unk62;
    u8 pad64[4];
    s16 accel;
    s16 braking;
    u8 pad6C[2];
    s16 reversing;
    s16 offscreenTime;
    s16 pushTime;
    s16 pushSpin;
    s16 unk76;
    VECTOR prev;
    s16 wobbleTime;
    s16 velY;
    s16 spin;
    s16 rotXSpeed;
    s16 rotYSpeed;
    s16 rotZSpeed;
    u8 pad94[4];
    u8 *obj;
    u8 pad9C[2];
    s16 blinkTimer1;
    s16 blinkSpeed1;
    s16 blinkLight1;
    s16 blinkTimer2;
    s16 blinkSpeed2;
    s16 blinkLight2;
    s16 unkAA;
    s16 slot;
    s16 baseY;
    u8 padB0[4];
    s16 swayAngle;
    s16 swaySpeed;
    u8 unkB8;
    s16 reverseTime;
    s16 voice;
    u8 padBE[4];
    s16 crashDelay;
} Traffic;

typedef struct {
    int *p;
    int pad[3];
} Entry16;

typedef struct {
    s16 prevId;
    s16 id;
    s16 unk4;
    s16 speed;
    s32 prevTime;
    s32 time;
    s32 blend;
    s16 flags;
    s16 blendState;
    s16 nextFrame;
    s16 blendStep;
    u16 noBlend;
    s16 headTex;
    s16 shirtTex;
    s16 legsTex;
    s16 shoesTex;
    u16 overlayTex;
    s16 size;
    u8 limbWidth;
    u8 body;
} CharAnim;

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
} BombPoint;

/* button: index of the pad mask that calls func(menu, arg), or 0 for a slider
 * and -1 to -3 for the other settings, which use value. */
typedef struct {
    char *text;
    s32 button;
    void (*func)();
    s32 arg;
    s32 value;
} MenuItem;

typedef struct {
    s16 x;
    s16 y;
    s16 scaleX;
    s16 scaleY;
    char *title;
    s16 leftAlign;
    s16 back; /* page to go back to, or 0 */
    MenuItem items[6];
} MenuPage;

typedef struct {
    u8 *prims[2];
    u8 pad8[8];
    u8 *sprites[2];
    s16 unk18;
    MenuPage *page;
    s16 flash[6];
    s16 itemColor[6];
    s16 selected;
    s16 open;
    s16 openAngle;
    s16 holdTimer;
    s16 unk40;
    s16 closed;
    s16 waitView;
    s16 unk46;
} MenuState;

typedef struct {
    SVECTOR *v[4];
    u16 col;
    u16 flags;
    s32 drawFunc;
    s32 unk18;
} ShatterFace;

typedef struct {
    u8 pad0[4];
    s16 count;
    u8 pad6[2];
    FlatPrim prims[1];
} FlatMesh;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Point3;

typedef struct {
    SVECTOR *v[4];
    u16 tex;
    u16 clut;
} MapFaceUv;

typedef struct {
    SVECTOR *v[4];
    u16 tex;
    u16 flags;
    s32 drawFunc;
    s32 unk18;
} MeshFace;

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
    s16 pitchParam;
    u8 pad18[0xC];
    s32 callback;
} Voice;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} FxPos;

typedef struct {
    u8 pad0[8];
    s16 type;
    s16 unkA;
    s16 lookAhead;
    s16 state;
    VECTOR pos;
    SVECTOR rot;
    VECTOR size;
    s16 localVelX;
    s16 localVelY;
    s16 localVelZ;
    u8 pad3E[0x12];
    VECTOR posFx;
    s16 speed;
    s16 unk62;
    VECTOR corners[4];
    SVECTOR vel;
    SVECTOR tilt;
    VECTOR prevCorners[4];
    s32 cornerVelY[4];
    s32 cornerY[4];
    s16 steer;
    s16 gear;
    s16 spin;
    s16 dents[4];
    s16 unk122;
    s16 turbo;
    u8 pad126[6];
    SVECTOR dentPts[4];
    s16 airTime;
    s16 padHeld;
    s16 padPressed;
    s16 cell;
    u8 pad154[4];
    s16 unk158;
    s16 path;
    s16 pathPoint;
    s16 wallHits;
    s16 steerLoss;
    void (*think)();
    s16 unk168;
    s16 slowing;
    u8 pad16C[2];
    s16 unk16E;
    s16 slide;
    s16 unk172;
    s16 roll;
    s16 pitch;
    s16 pitchSpeed;
    s16 rollSpeed;
    VECTOR startPos;
    s16 startYaw;
    s16 unk18E;
    s16 unk190;
    s16 steerPull;
    s16 unk194;
    s16 externalView;
    s16 hitsLeft;
    s16 hitFlash;
    s16 startHits;
    s16 swayX;
    TrainSrc *mapObj;
    s16 swayXSpeed;
    s16 swayZ;
    s16 swayZSpeed;
    s16 cutscene;
    s16 lastVelX;
    s16 lastVelY;
    s16 lastVelZ;
    VECTOR prevPosFx;
    s16 model;
    s16 enemyKind;
    s16 hitsToPickup;
    s16 pickupDelay;
    s16 sinkTime;
    u8 pad1CE[0xA];
    s16 stateTimer;
    s16 boosting;
    s16 wallHitTimer;
    s16 skidTimer;
    s16 height;
    s16 velYaw;
    s16 crashed;
    u8 pad1E6[0x12];
    s32 pathPos;
    s16 voice;
    s16 sirenTimer;
    s16 sirenOn;
    s16 turboCooldown;
    FxPos safePosFx;
    u8 pad210[4];
    s16 safeYaw;
} Car;

typedef struct {
    SVECTOR v[4];
    s16 dialSeconds;
    s16 dialMinutes;
    s32 timeLeft;
    u8 pad28[2];
    s16 unk2A;
    s16 dialSize;
    s16 dialX;
    s16 dialY;
    s16 drawn;
    u8 pad34[0xBA];
    s16 paused;
    u8 padF0[2];
    s16 zoom;
    s16 unkF4;
    u16 needleAngle;
    s16 unkF8;
    s16 expired;
    s16 fade;
} BombTimer;

typedef struct {
    SVECTOR *v[4];
    u16 col;
    u16 flags;
    s32 drawFunc;
    s32 unk18;
} ScreenFace;

typedef struct {
    s16 state;
    s16 unk2;
} CarFloor;

typedef struct {
    s32 v0;
    s32 v1;
    s32 v2;
    s16 ofsX;
    s16 ofsY;
    s16 ofsZ;
    u16 texA;
    u16 texB;
    u16 texC;
    u16 texD;
    u16 texE;
} BoneDef;

typedef struct {
    SVECTOR *v[3];
    s16 width;
    s16 unkE;
    s16 wobble;
    u16 tex;
    u16 unk14;
    u16 unk16;
    s16 unk18;
    s16 type;
} Bone;

typedef struct {
    u8 r, g, b, pad3;
} StageBackColor;

typedef struct {
    u8 r0, g0, b0, pad3;
    u8 r1, g1, b1, pad7;
} ColorPair;

typedef struct {
    s16 velX;
    s16 velY;
    s16 velZ;
    s16 pad6;
    s16 spinX;
    s16 spinY;
    s16 spinZ;
    s16 padE;
} AnimStep;

typedef struct {
    char name[12];
    s16 anim;
    s16 step;
    s16 unk10;
    s16 rate;
    s16 pad14[4];
} WalkerAnim;

typedef struct {
    s32 x0;
    s32 z0;
    s32 x1;
    s32 z1;
} MapZone;

typedef struct {
    u32 ot[0x400];
    u32 ot2[7];
    u8 *prim;
    u8 data[0x13884];
} FrameBuf;

typedef struct {
    MapFaceUv *faces;
    u8 hasSpawner;
    u8 backCount;
    u8 quadCount;
    u8 otherCount;
    s32 pad8;
} MapCellView;

typedef struct {
    MapCellView *cells;
    u8 pad4[2];
    u8 id;
    u8 used;
} MapBlockCells;

typedef struct {
    s16 ang;
    s16 dx;
    s16 dz;
} RingCell;

#endif /* DH3_GAME_TYPES_H */
