#ifndef DH2_GAME_TYPES_H
#define DH2_GAME_TYPES_H

/* Types that several game files use. */

#include "common.h"
#include "psyq/libgte.h"
#include "task.h"
#include "dh2/vec.h"

typedef struct {
    u8 c[4];
} Color4;

typedef struct {
    s16 debugMode;
    s16 infiniteHealth;
    s16 aimStep;
    s16 aimScale;
    s16 unk8;
    s16 padSpeed;
    s16 randomSizes;
    s16 altBodies;
    s16 altHeads;
    s16 crosshairColor;
    s16 unk14;
} Options;

typedef struct {
    u8 pad0[0x38];
    SVECTOR handPos;
    u8 pad40[0x20];
    SVECTOR headPos;
    SVECTOR unk68;
} Joints;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s32 time;
    s32 unkC;
    s16 route;
    s16 waits;
    s16 path;
    s16 used;
    s16 done;
    s16 angle;
} SpawnPoint;

typedef struct {
    SVECTOR v[16];
    SVECTOR rots[16];
    s32 length;
    s32 pos;
    s16 used[16];
    s16 unk128[16];
    s32 dists[16];
    s16 speeds[16];
    s16 kind;
} CameraPath;

typedef struct {
    s16 x, y, z;
    s16 pad6;
    SVECTOR vel;
    s32 X, Y, Z;
    u8 pad1C[4];
    SVECTOR ang;
    SVECTOR hist[16];
    SVECTOR rhist[16];
    SVECTOR rot;
    s16 idx;
    s16 pad132;
    u32 t;
    s16 mesh;
    s16 started;
} PathFollow;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} CameraPos;

typedef struct {
    SVECTOR rot;
    SVECTOR pos;
    PathFollow cam;
    u8 pad14C[4];
    s16 stopped;
    s16 unk152;
    u32 pathPos;
    s32 waitTime;
    s16 countdown;
    s16 pathDone;
    s16 step;
    CameraPos lastPos;
    u8 pad168[4];
    s32 bobAngle;
    s16 bumpY;
    s16 bumpSpeed;
    s16 bumpCount;
    s16 lastYaw;
    s16 route;
    s16 startPercent;
    u8 pad17C[8];
    u16 waitSpeed;
    s16 demoTime;
    u16 dropHeight;
    s16 dropSpeed;
    s16 roll;
    s16 rollSpeed;
    s16 dying;
} Camera;

typedef struct {
    u8 pad[0x1C];
    Camera *data;
    u8 pad20[8];
    u8 unk28;
    u8 unk29;
    u8 unk2A;
} TaskData;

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
    SVECTOR *v[4];
    u16 tex;
    u16 pad12;
    void (*drawFunc)(void *p);
    s32 unk18;
} FlatPrim;

typedef struct {
    SVECTOR *v[4];
    u16 tex;
    u16 clut;
} CollisionFace;

typedef struct {
    CollisionFace *faces;
    u8 pad4[6];
    s16 mark;
} FaceCell;

typedef struct {
    int *p;
    int pad[3];
} Entry16;

typedef struct {
    s16 prevId;
    u16 id;
    s16 unk4;
    s16 speed;
    s32 prevTime;
    u32 time;
    s32 blend;
    u8 flags;
    u8 altSkin;
    s16 blendState;
    s16 nextFrame;
    s16 blendStep;
    u16 noBlend;
    s16 headTex;
    s16 shirtTex;
    s16 legsTex;
    s16 shoesTex;
    s16 overlayTex;
    s16 height;
    u8 limbWidth;
    u8 bodyType;
} CharAnim;

/* Data of every actor task: enemies, hostages, vehicles, pickups and missiles.
 * An enemy missile covers the way from pos to gCameraPos in `timer` steps of
 * (velX, velY, velZ), with an arc on top (height `arc`, vertical speed
 * `arcSpeed`). */
typedef struct {
    s16 op[32];
    s16 arg[32];
    s16 name[32];
} RouteOps;

typedef struct {
    SVECTOR pos;
    s16 unk8;
    s32 magic;
    u8 hit;
    u8 damage;
    u8 hitType;
    u8 weapon;
    s16 boxX;
    s16 boxY;
    s16 boxW;
    s16 boxH;
    s16 screenX;
    s16 screenY;
    s16 screenZ;
    s16 unk22;
    SVECTOR center;
    SVECTOR box;
    SVECTOR rot;
    s16 model;
    u8 isModel;
    u8 isPerson;
    s32 timer;
    s16 arc; /* height above the path; for corpses, the floor height */
    s16 unk46;
    s16 unk48;
    s16 unk4A;
    u8 pad4C[2];
    s16 sway;
    s16 unk50;
    s16 unk52;
    u8 pad54[2];
    s16 velX;
    s16 velY;
    s16 velZ;
    u8 pad5C[2];
    s16 spinX;
    s16 spinY;
    u8 pad62[6];
    PathFollow path;
    u8 pad1A4[4];
    CharAnim anim;
    SVECTOR spin;
    SVECTOR pathOfs;
    SVECTOR ofs;
    SVECTOR vel;
    s32 aiming;
    u8 pad1F8[4];
    s32 unk1FC;
    struct Task *parent;
    s32 parentId;
    s16 route;
    s16 step;
    s16 stepTime;
    s16 op;
    s16 opTime;
    u16 unk212;
    u16 unk214;
    s16 state;
    s16 hitStep;
    s16 hitRoute;
    u8 pad21C[2];
    s16 opArg;
    s16 unk220;
    u8 pad222[2];
    s16 unk224;
    s16 waitPath;
    s16 arcSpeed;
    s16 arcHeight;
    s16 threatZoom;
    s16 texSet;
    s16 poolMade;
    s16 counterInit;
    s16 counters[7];
    s16 spawnId;
    s16 health;
    s16 shotsLeft;
    s16 shots;
    s16 pathSpeed;
    s16 pathTurn;
    s16 onScreen;
    s16 alertDelay;
    s16 eventOps[3];
    s16 eventArgs[3];
    s16 alertStep;
    s16 alertRoute;
    u8 eventDone[3];
    u8 pad265[1];
    u8 callRoutes[4];
    u8 callSteps[4];
    u8 paneTexs[16];
    u8 callDepth;
    u8 visibility;
    u8 keepOffscreen;
    u8 vehicleKind;
    u8 faceCamera;
    u8 unk283;
    u8 unk284;
    u8 unk285;
    u8 kind;
    u8 pad287[1];
    u8 marked;
    u8 gunHand;
    u8 unk28A;
    u8 drawShadow;
    u16 shootTimer;
    u16 shootDelay;
    u8 timerMode;
    u8 counted;
    u8 noDraw;
    u8 drawExtra;
    u16 nearDist;
    s16 offscreenTime;
    s16 aimAngle;
    s16 lifeTime;
    s16 hitDelay;
    s16 brightness;
} Actor;

typedef struct {
    s16 slide;
    s16 alpha;
    s16 clipY;
    u16 ammo;
    s16 hudX;
    s16 hudY;
    s16 padC[8];
    s16 slideTime;
    s16 slideState;
    s16 owned;
    s16 reloading;
    s16 weapon;
    s16 fireTimer;
    s16 damage;
    s16 fireMode;
    s16 nextWeapon;
    s16 nextFireMode;
} WeaponSlot;

typedef struct {
    u8 pad0[0x12];
    u16 type;
} WeaponTarget;

typedef struct {
    s16 pan;
    s16 pitchExtra;
    s16 volume;
    s16 pitch;
    s16 sound;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 panStep;
    s16 volumeStep;
    s16 pitchStep;
    s16 unk16;
    struct Task *task;
    s32 id;
    s16 fadeTime;
    s16 unk22;
    s16 fadeStep;
} SoundRequest;

typedef struct {
    u8 pad0[4];
    s16 count;
    u8 pad6[2];
    FlatPrim prims[1];
} FlatModel;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u8 pad6[2];
    s16 time;
} FaceDamage;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u8 pad6[2];
    s16 size[32];
    s16 rotA[32];
    s16 life[32];
    s16 velX[32];
    s16 velY[32];
    s16 velZ[32];
    s16 rotB[32];
    s16 spin[32];
    s16 time;
    u8 pad20A[2];
    s16 blastSize;
    s16 isBlast;
    Point3 ground;
} BlastCloud;

typedef struct {
    u8 pad0[8];
    s32 offset;
    u8 padC[0x2C];
} SoundTableEntry;

typedef struct {
    s32 count;
    s32 size;
    SoundTableEntry entries[1];
} SoundTable;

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
    MenuItem items[7];
} MenuPage;

typedef struct {
    u8 *prims[2];
    u8 pad8[8];
    u8 *sprites[2];
    s16 unk18;
    MenuPage *page;
    s16 flash[7];
    s16 itemColor[7];
    s16 selected;
    s16 open;
    s16 openAngle;
    s16 holdTimer;
    s16 unk44;
    u8 pad46[4];
    s16 unk4A;
} MenuState;

typedef struct {
    u8 pad0[0x12];
    u16 flags;
} MapObj;

typedef void (*MapObjFunc)(MapObj *o);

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
    s16 unk0;
    s16 unk2;
    s16 time;
} RouteOpParam;

/* The names are for the path editor. */
typedef struct {
    char name[16];
    struct {
        SVECTOR pos;
        SVECTOR dir;
    } lights[2];
    s16 lightCount;
    s16 pad32;
} VehicleKind;

typedef struct {
    char name[16];
    struct {
        char name[16];
        s16 op;
    } items[10];
} OpPage;

typedef struct {
    char name[16];
    s16 velX;
    s16 velY;
    s16 velZ;
    s16 pad16;
    s16 spinX;
    s16 spinY;
    s16 spinZ;
    s16 pad1E;
} MoveKind;

typedef struct {
    s16 dispBuffer;
    s16 drawEnv;
    s32 unk4;
    void (*callback)(void);
    s16 view;
    s16 unkE;
} DrawStep;

typedef struct {
    char name[12];
    s16 anim;
    s16 move;
    s16 turned;
} AnimKind;

typedef struct {
    char name[12];
    s16 x;
    s16 y;
    s16 z;
    s16 pad12;
} SpinKind;

typedef struct {
    char name[16];
    s16 speed;
    s16 pad12;
    void (*fn)(void);
} CameraKind;

typedef struct {
    char name[16];
    s16 speed;
    s16 pad12[3];
} PathSpeed;

typedef struct {
    char name[12];
    s16 model;
    s16 item;
    s16 mode;
    s16 kind;
} PickupKind;

typedef struct {
    u16 headTex;
    u16 shirtTex;
    u16 legsTex;
    u16 shoesTex;
    u16 overlayTex;
    u8 bodyType;
    char name[15];
} Look;

typedef struct {
    s16 icons[8];
    s16 clipSize;
    s16 unk12;
    s16 icon;
    s16 pad16;
    s16 width;
    u16 height;
    s16 x;
    s16 y;
    s16 mode;
    s16 nextFrame;
    s16 damage;
    s16 sound;
    s16 delay;
} WeaponKind;

typedef struct {
    SVECTOR *v[4];
    u16 shade;
    u16 flags;
} MapFace;

typedef struct {
    void *faces; /* MapFace, later MapObj or CollisionFace */
    u8 unk4;
    u8 pad5[7];
} MapCell;

typedef struct {
    s16 unk0;
    u16 x;
    u16 z;
    u16 w;
    u16 h;
    u16 width;
    u16 depth;
    u8 padE[2];
    s32 nfaces;
    s32 nverts;
    MapCell *cells;
    MapFace *faces;
    u8 pad20[4];
    SVECTOR *verts;
} MapGrid;

typedef struct {
    s16 ang;
    s16 dx;
    s16 dz;
} RingCell;

typedef struct {
    u8 pad[0xF0];
    s16 bufIndex;
} MovieStart;

typedef struct {
    u8 pad[0x1C];
    MovieStart *unk1C;
} FrameTask;

#endif /* DH2_GAME_TYPES_H */
