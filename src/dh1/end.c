#include "common.h"
#include "gte.h"
#include "psyq/libspu.h"

typedef struct {
    struct Player {
        u8 pad0[3];
        u8 unk3;
        u8 unk4;
        u8 unk5;
        u8 unk6;
        u8 unk7;
        u16 unk8;
        u16 unkA;
        u8 unkC;
        u8 padD[9];
        u8 unk16;
        u8 pad17[9];
        u8 unk20[0x274];
        u16 unk294;
        u16 unk296;
        u16 unk298;
        u8 pad29A[0x56];
    } players[8];
    s16 unk1780;
    u8 pad1782[0x2];
    s16 unk1784;
    s16 unk1786;
    s16 unk1788;
    s16 unk178A;
    s16 unk178C;
    s16 unk178E;
} Unk800A350C;
extern Unk800A350C *D_800A350C;
typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
} Unk801C1EF0;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Unk8002A35C;
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
    u16 uv0;
    u16 clut;
    s32 xy1;
    u16 uv1;
    u16 tpage;
    s32 xy2;
    u16 uv2;
    u16 pad1E;
    s32 xy3;
    u16 uv3;
    u16 pad26;
} Unk8002CE64_Prim;
typedef struct {
    unsigned addr : 24;
    unsigned len : 8;
    u8 r0, g0, b0, code;
} P_TAG;
#define setaddr(p, _addr) (((P_TAG *)(p))->addr = (u32)(_addr))
#define getaddr(p) (u32)(((P_TAG *)(p))->addr)
#define setlen(p, _len) (((P_TAG *)(p))->len = (u8)(_len))
#define setcode(p, _code) (((P_TAG *)(p))->code = (u8)(_code))
#define getcode(p) (u8)(((P_TAG *)(p))->code)
#define setSemiTrans(p, abe) ((abe) ? setcode(p, getcode(p) | 0x02) : setcode(p, getcode(p) & ~0x02))
#define addPrim(ot, p) setaddr(p, getaddr(ot)), setaddr(ot, p)
typedef struct {
    s16 x, y, w, h;
} RECT;
extern int ResetCallback(void);
void func_800206CC(void);
extern int ResetGraph(int mode);
extern int DrawSyncCallback(void (*func)(void));
extern void func_80070FBC(s32 a, s32 b);
void func_80070FDC(s32 mask);
extern s32 DrawSync(s32 mode);
extern int VSync(int mode);
extern void StopPAD(void);
extern long StartPAD(void);
void func_8006A468(void);
extern void func_8006B3E0(s32);
extern s16 D_800A3334, D_800A33B4, D_800A33C4, D_800A2FE4, D_800A2FF4;
typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
} Unk801D2096;
typedef struct {
    s16 count;
    s16 idx;
    s16 unk4;
    s16 log[5][2];
} History;
typedef struct {
    s32 unk0[2];
    s16 unk8[4];
    History unk10;
    u8 pad2A[4];
    Unk801D2096 unk2E;
} Unk801D2068;
extern Unk801D2068 D_801D2068;
extern s16 D_800A3444, D_800A33F4, D_800A315C, D_800A34BC, D_800A335C;
extern s16 D_800A32CC, D_800A33AC, D_800A2F74, D_800A2F2C, D_800A30EC, D_800A3104;
extern s16 D_800A34FC, D_800A2FFC, D_800A329C;
extern s16 D_800A3224, D_800A307C, D_800A2EF0, D_800A2F14;
extern s16 D_801C1ED4[];
extern s16 D_801C1EE2, D_801C1EE0, D_801C1EEC;
extern Unk801C1EF0 D_801C1EF0;
s32 func_8001E9DC(s32 n);
typedef struct {
    s16 unk0;
    s16 unk2;
} Unk8003BA6C_Data;
typedef struct {
    u8 pad[0x1C];
    Unk8003BA6C_Data *data;
    u8 pad20[8];
    u8 unk28;
    u8 unk29;
    u8 unk2A;
} Unk8003BA6C_Task;
typedef struct {
    s32 pad0;
    s32 vals[3];
} Unk800A317CVals;
extern struct Task {
    void (*func)(void);
    void (*saved)(void);
    void (*cleanup)(void);
    struct Task *next;
    struct Task *prev;
    s16 unk14;
    s16 unk16;
    s16 unk18;
    char pad1A[2];
    Unk800A317CVals *vals;
    s32 id;
    s32 flags;
    u8 unk28;
    u8 unk29;
    u8 unk2A;
    u8 unk2B;
    s16 unk2C;
    u8 unk2E;
    u8 unk2F;
} *D_800A317C;
extern Unk8003BA6C_Task *func_80021264(void (*fn)(), s16, s16);
extern void func_80069728();
extern s16 D_800A2F44;
extern void *D_801F7D24;
extern char D_80087CA8[];
extern void func_800697C0(void);
extern s16 D_800A2F0C;
extern s16 D_800A2FEC;
extern s16 D_800A333C;
extern void *func_8003E414(void *, s16);
extern void func_8003E85C(void);
extern s16 D_800A319C;
extern s16 D_800A34C4;
extern s32 D_800A2FBC;
extern Unk8002A35C *D_800A3534;
extern s16 D_800A303C;
extern s16 D_800A305C[3];
extern s16 D_800A3574;
void func_8006AB40(void);
void func_8004983C(void);
void func_8001FD58(void);
extern void func_8006A4C4(void);
void func_8005010C(s32 vol, s32 pan);
extern s32 D_800A30DC;
extern volatile u16 D_800A32AC[];
extern s32 D_800A339C;
extern void func_80050738(s32 arg0);
extern void func_80052E18(s32 arg0);
extern void func_800683E4(void);
extern Unk8002CE64_Prim *D_800A30A4;
extern void *D_800A3374;
extern u32 *D_800A32E4;
extern s32 func_8006B350(unsigned long spec);
extern long OpenEvent(unsigned long desc, long spec, long mode, long (*func)());
extern long EnableEvent(long event);
extern void func_8006B3C0(void);
extern void func_8006B3D0(void);
extern long CloseEvent(long event);
void func_8001FDE4(void);
typedef struct {
    u16 unk0;
    char name[6];
    char *desc;
} Unk8007C268;
extern Unk8007C268 D_8007C268[];
extern volatile u16 D_800A343C[];
extern void func_80053864(s32 x, s32 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);
extern int CdControlB(unsigned char com, unsigned char *param, unsigned char *result);
s32 func_80020380(s16 track);
void func_80020300(void);
void func_80020340(void);
extern int CdControl(unsigned char com, unsigned char *param, unsigned char *result);
extern u8 D_800A2A30[];
extern u8 D_800A2A3C[];
extern char *strcpy(char *dst, const char *src);
extern s16 D_801C1EEE;
struct Task *func_80021358(void (*fn)(), s16 flags, s16 size);
struct Task *func_80021454(struct Task *parent, void (*fn)(), s16 flags, s16 size);
void func_80021554(void);
void func_80021698(s16 mask);
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;
typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX;
typedef struct {
    s32 vx, vy, vz, pad;
} VECTOR;
extern s16 D_800A2A1A;
extern SVECTOR D_800A2FC4;
extern SVECTOR D_800A3194;
extern SVECTOR D_800A349C;
extern MATRIX D_801C0B64;
extern VECTOR D_801C1EC4;
extern MATRIX *func_8002384C(SVECTOR *rot, MATRIX *m);
extern VECTOR *ApplyMatrix(MATRIX *m, SVECTOR *v0, VECTOR *v1);
extern MATRIX *func_80070C9C(MATRIX *m, VECTOR *v);
extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);
void func_80021BE4(void);
#ifdef NON_MATCHING
extern struct Unk80045164 *D_801FBDC8[];
extern s16 D_800A3174;
extern s16 D_800A311C;
extern s16 D_801C1EDE;
extern s16 func_80039458();
#endif
extern struct Task *volatile D_801F7D44;
extern u8 *D_800A3474;
extern s16 D_800A311C;
extern s16 D_800A2A22;
extern s16 D_800A3174;
extern void func_8004379C(short id, SVECTOR *out);
extern s16 func_80023E80(void *obj, s32 *a, s32 *b);
extern MATRIX *func_80023660(SVECTOR *r, MATRIX *m);
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    s16 w, h;
} TILE;
typedef struct {
    u8 minute, second, sector, track;
} CdlLOC;
typedef struct {
    CdlLOC pos;
    u32 size;
    char name[16];
} CdlFILE;
extern int CdRead(int sectors, u32 *buf, int mode);
extern void SetTile(TILE *p);
extern int CdReadSync(int mode, u8 *result);
typedef struct {
    s32 end;
    u8 pad4[0xDC24];
} Unk800AA8EC;
extern Unk800AA8EC D_800AA8EC[];
extern s32 D_800A2EFC;
extern s32 D_800A326C;
extern s32 D_800A3394;
extern void *D_800A3154;
extern s32 RotNclip3(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, s32 *sxy0, s32 *sxy1, s32 *sxy2, s32 *p, s32 *otz, s32 *flag);
extern s32 RotTransPers3(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, s32 *sxy0, s32 *sxy1, s32 *sxy2, s32 *p, s32 *flag);
extern s32 RotTransPers4(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, SVECTOR *v3, s32 *sxy0, s32 *sxy1, s32 *sxy2, s32 *sxy3, s32 *p, s32 *flag);
extern void AddPrim(void *ot, void *p);
extern int func_800296F8(s32 a, s32 b, s32 t);
extern s16 D_800854C0[];
MATRIX *func_80023450(SVECTOR *r, MATRIX *m);
MATRIX *func_80023C7C(SVECTOR *r, MATRIX *m);
void func_800241BC(s16 *a, s16 *b, s16 t, s16 *out);
typedef struct {
    int *p;
    int pad[3];
} Entry16;
extern Entry16 *D_800A353C;
#ifdef NON_MATCHING
extern SVECTOR D_800A34B4;
extern SVECTOR D_800A3544;
extern MATRIX D_801FB868;
extern MATRIX *func_80023C7C(SVECTOR *r, MATRIX *m);
extern s32 func_80028B04();
#endif
extern SVECTOR *D_800A351C;
typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
    s16 unk28;
    s16 unk2A;
    u8 unk2C;
    u8 unk2D;
    u8 pad2E[0x14];
    s16 unk42;
    s16 unk44;
    s16 unk46;
    s16 unk48;
} Obj80024D00;
void func_80024B28(Obj80024D00 *obj, s16 idx);
extern s16 D_800A324C;
void func_80024D00(Obj80024D00 *obj);
int func_80024D64(int i);
typedef struct {
    u16 prevId;
    u16 id;
    u8 pad4[2];
    s16 unk6;
    u32 prevTime;
    u32 time;
    u32 unk10;
    u16 unk14;
    u16 unk16;
    u8 pad18[2];
    u16 unk1A;
    u16 unk1C;
    u16 unk1E;
} Anim;
void func_80024DA8();
void func_80024EA0(Anim *anim, s16 id, s16 time, s16 arg3, s16 blend);
s16 func_80024EF0(Anim *anim);
typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
} Vec32;
#ifdef NON_MATCHING
extern SVECTOR *D_800A351C;
extern Entry16 *D_800A353C;
extern Unk8002A35C D_800A2A10;
extern SVECTOR D_800A30AC;
extern u8 *D_800A2FAC;
extern Unk8002CE64_Prim *D_800A30A4;
extern s16 D_801C1EF2;
extern MATRIX *MulMatrix2(MATRIX *m0, MATRIX *m1);
extern s32 RotTransPers(SVECTOR *v, s32 *sxy, s32 *p, s32 *flag);
extern s32 SquareRoot0(s32 a);
extern void SetSemiTrans(void *p, s32 abe);
s16 func_8002501C(void *obj, void *model, s16 fade, s32 shadow, Anim *animp);
#endif
extern s32 SquareRoot0(s32 a);
s32 func_80028B04(Unk8002A35C *a, Unk8002A35C *b);
s32 func_8002A35C(Unk8002A35C *a, Unk8002A35C *b);
extern Unk8002A35C D_800A2A10;
void func_80028E14(Unk8002A35C *from, Unk8002A35C *to, Unk8002A35C *out);
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} Vec16;
void func_80028F00(Vec32 *from, Vec32 *to, Vec16 *angle);
extern MATRIX D_801FB868;
extern MATRIX *MulMatrix2(MATRIX *m0, MATRIX *m1);
#ifdef NON_MATCHING
int func_800296F8(s32 a, s32 b, s32 t);
#endif
extern MATRIX *ScaleMatrix(MATRIX *m, VECTOR *v);
extern struct {
    struct Task *unk0;
} D_801F7D50;
#ifdef NON_MATCHING
extern s16 D_800A3574;
extern s16 D_800A315C;
extern s16 D_800A329C;
extern s16 D_800A33C4;
extern s16 D_800A3334;
extern s32 D_800A326C;
extern s32 D_800A2EFC;
extern s32 D_800A3394;
extern void func_80070FBC(s32 a, s32 b);
extern u16 GetClut(s32 x, s32 y);
extern u16 GetTPage(s32 tp, s32 abr, s32 x, s32 y);
extern s32 RotTransPers4(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, SVECTOR *v3, s32 *sxy0, s32 *sxy1, s32 *sxy2, s32 *sxy3, s32 *p, s32 *flag);
#endif
void func_8002A270(Unk8002A35C *pos, s16 color);
typedef struct {
    u32 tag;
    u32 code[2];
} DR_MODE;
typedef struct {
    u32 tag;
    u32 code[2];
} DR_AREA;
#ifdef NON_MATCHING
extern Unk801C1EF0 D_801C1EF0;
extern s16 D_800A2FE4;
extern s16 D_800A2FF4;
extern void func_80028E14(Unk8002A35C *from, Unk8002A35C *to, Unk8002A35C *out);
extern void AddPrims(void *ot, void *p0, void *p1);
extern void SetDrawArea(DR_AREA *p, RECT *r);
extern void SetDrawMode(DR_MODE *p, s32 dfe, s32 dtd, s32 tpage, RECT *tw);
extern void PushMatrix(void);
extern void PopMatrix(void);
#endif
extern void SetSemiTrans(void *p, s32 abe);
typedef struct {
    Unk8002A35C pos;
    u8 pad6[2];
    Unk8002A35C prev;
    u8 padE[4];
    s16 unk12;
    u8 pad14[0xE];
    s16 unk22;
    u8 pad24[0x18];
    s32 unk3C;
    s32 unk40;
    s32 unk44;
    u8 pad48[4];
    s16 unk4C;
    s16 unk4E;
    s16 unk50;
    u8 pad52[0x12];
    Anim anim;
    u8 pad84[0x50];
    s16 unkD4;
} Unk80045EF4;
extern void func_80039518(Unk80045EF4 *obj);
typedef struct {
    s16 x;
    s16 pad2;
    s16 z;
    char pad6[0xBE];
    s16 cell;
} Unk80031200;
void func_80031200(Unk80031200 *p);
typedef struct {
    s16 x, y, z;
    char pad6[4];
    s16 fA;
    char padC[0xC];
    s32 f18;
    s16 f1C;
    char pad1E[2];
    s32 f20;
    char pad24[6];
    short f2A;
    short f2C;
} Obj;
typedef struct {
    SVECTOR rot;
    u8 pad8[0xA];
    s16 unk12;
    u8 pad14[4];
} Unk80045164_Model;
typedef struct {
    void *unk0;
    void *unk4;
    u8 pad8[4];
    s16 unkC;
    s16 unkE;
    u8 pad10[0xC];
    s16 unk1C;
} Unk80045164_54;
typedef struct Unk80045164 {
    Unk8002A35C pos;
    u8 pad6[0xA];
    Unk80045164_Model model;
    s16 unk28;
    u8 pad2A[2];
    s16 state;
    s16 unk2E;
    u8 pad30[0x24];
    Unk80045164_54 *unk54;
    s16 unk58;
    s16 unk5A;
    s16 unk5C;
    s16 unk5E;
    s16 unk60;
    s16 unk62;
    Anim anim;
    u8 pad84[0x10];
    Obj unk94;
    u8 padC4[6];
    u8 unkCA;
    u8 padCB[9];
    s16 unkD4;
    s16 unkD6;
    s16 unkD8;
    s16 unkDA;
    u8 padDC[8];
    s16 unkE4;
    u8 padE6[2];
    s16 unkE8;
    s16 unkEA;
    s16 unkEC;
    s16 unkEE;
    s16 unkF0;
    s16 unkF2;
    s16 unkF4;
    u8 padF6[0xC];
    s16 unk102;
    u8 pad104[0xC];
    s16 unk110;
    u8 pad112[2];
    s16 unk114;
    u8 unk116;
    u8 pad117;
    s16 unk118;
    u8 pad11A[2];
    s16 unk11C;
    u8 pad11E[6];
    struct Task *unk124;
    s16 unk128;
    u8 pad12A[0x22];
    s16 unk14C;
    u8 pad14E[6];
    s16 unk154;
    s16 unk156;
    s16 unk158;
    s16 unk15A;
    s16 unk15C;
    s16 unk15E;
    s16 unk160;
    s16 unk162;
} Unk80045164;
extern u8 *D_800A2FAC;
extern s16 D_801C1F00;
extern s16 D_801C1EDA;
extern s16 func_8002501C(void *obj, void *model, s16 fade, s32 arg3, Anim *anim);
extern void AddPrims(void *ot, void *p0, void *p1);
void func_80031320(Unk80045164 *obj);
typedef struct {
    s16 x, y, z;
    u8 pad6[2];
    s16 unk8;
    s16 unkA;
    s16 unkC;
    u8 padE[2];
    s16 unk10;
    s16 unk12;
    s16 unk14;
    u8 pad16[2];
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    u8 pad24[4];
    s16 unk28;
    u8 pad2A[2];
    s16 hit;
    u8 pad2E[4];
    s16 floor;
    s16 unk34;
    u8 unk36;
    u8 pad37;
} Unk800436E4_Probe;
typedef struct {
    s16 x, y, z;
    u8 pad6[0x8E];
    Unk800436E4_Probe probe;
    u8 padCC[0x88];
    s16 unk154;
} Unk8003146C;
void func_8003146C(Unk8003146C *obj);
typedef struct {
    s16 x, y, z;
    u8 pad6[0x4A];
    s16 unk50;
    u8 pad52[0x42];
    Unk800436E4_Probe probe;
} Unk80031500;
void func_80031500(Unk80031500 *obj);
s32 func_800437C8(s32 value, s32 target, s32 step);
extern s16 func_80043814(s32 from, s32 to, s32 step);
extern void func_80051778(s16 id, s16 flag);
extern const s16 D_8007C560[];
s16 func_80031C58(Anim *anim);
extern void PushMatrix(void);
extern void PopMatrix(void);
extern void LoadAverageShort12(SVECTOR *v0, SVECTOR *v1, s32 p0, s32 p1, SVECTOR *v2);
extern MATRIX *RotMatrix(SVECTOR *r, MATRIX *m);
extern s32 RotTransPers(SVECTOR *v0, s32 *sxy, s32 *p, s32 *flag);
typedef struct {
    SVECTOR pos;
    SVECTOR rot;
    VECTOR scale;
    u8 *data;
} Unk80032344;
s32 func_80032344(Unk80032344 *obj, s16 mode);
typedef struct Unk800584A4 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 pad6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 padE;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 pad1C;
    s32 unk20;
    s16 unk24;
    s16 unk26;
    u16 unk28;
    s16 unk2A;
    s16 unk2C;
    s16 unk2E;
    s16 unk30;
    u8 pad32[2];
    s16 unk34;
    u8 pad36[2];
    s16 unk38;
    u8 pad3A[2];
    s16 unk3C;
    s16 unk3E;
    s16 unk40;
    s16 unk42;
    s16 unk44;
    s16 unk46;
    s16 unk48;
    s16 unk4A;
    s16 unk4C;
    u8 pad4E[2];
    s16 unk50;
    u8 pad52[2];
    s16 unk54;
    u8 pad56[2];
    s16 unk58;
    s16 unk5A;
    s16 unk5C;
    u8 pad5E[4];
    s16 unk62;
    u8 pad64[0xC];
    s16 unk70;
    s16 unk72;
    s16 unk74;
    s16 unk76;
    u8 pad78[4];
    s16 unk7C;
    s16 unk7E;
    s16 unk80;
    u8 pad82[2];
    s16 unk84;
    s16 unk86;
    s16 unk88;
    u8 pad8A[2];
    s16 unk8C;
    s16 unk8E;
    s16 unk90;
    u8 pad92[2];
    s32 unk94;
    s32 unk98;
    s32 unk9C;
    u8 padA0[6];
    s16 unkA6;
    s16 unkA8;
    u8 padAA[2];
    s16 unkAC;
    u8 padAE[4];
    u8 unkB2;
    u8 padB3;
} Unk800584A4;
extern Unk800584A4 *D_800A3564;
extern s16 func_80050974(SVECTOR *pos, s32 arg1);
extern s16 func_800508F0(SVECTOR *pos);
extern s32 func_8004FB78(s32 *params);
void func_80042538(Obj *o);
extern void SetDrawMode();
extern s16 D_800A3074;
extern s32 D_801D7238;
extern SVECTOR D_800A30AC;
extern s16 D_800A336C;
typedef struct {
    u8 unk0;
    u8 unk1;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    u8 pad10[0x12];
    s16 unk22;
    u8 pad24[0x1A];
    s16 unk3E;
    u8 pad40[2];
    s16 unk42;
} Unk8005B554_114;
typedef struct {
    s16 pad0;
    s16 unk2;
    s16 unk4;
    u8 pad6[0xA];
    s16 unk10;
    u16 unk12;
    s16 unk14;
    u8 pad16[0x16];
    s16 unk2C;
    s16 unk2E;
    s16 unk30;
    s16 unk32;
    u16 unk34;
    u8 pad36[0x16];
    s16 unk4C;
    s16 unk4E;
    s16 unk50;
    u8 pad52[0x10];
    s16 unk62;
    u8 unk64[2];
    u16 unk66;
    u8 pad68[2];
    s16 unk6A;
    s32 unk6C;
    u32 unk70;
    u8 pad74[4];
    u16 unk78;
    u8 pad7A[0x1A];
    u8 unk94[0x1C];
    s32 unkB0;
    u8 padB4[0xA];
    s16 unkBE;
    u8 padC0[6];
    s16 unkC6;
    u8 padC8[6];
    s16 unkCE;
    u8 padD0[0x20];
    s16 unkF0;
    s16 unkF2;
    s16 unkF4;
    s16 unkF6;
    s16 unkF8[3];
    s16 unkFE;
    s16 unk100;
    u8 pad102[0x12];
    Unk8005B554_114 unk114;
} Unk8005B554;
#ifdef NON_MATCHING
extern s16 D_801C1EDC;
extern s32 func_80043930();
#endif
typedef struct {
    s16 x;
    s16 z;
    s16 unk4;
    s16 links[4];
    s16 unkE[4];
    s16 unk16;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
} Unk80043CC4;
extern Unk80043CC4 *D_800A3084;
extern s16 D_800A31DC;
s16 func_80039458(Unk80045164 *obj);
extern void func_80039858();
extern s16 D_801C1EF6;
extern s16 D_800A61B0[];
extern s16 D_800A328C;
extern struct Task *volatile D_801F7D58;
extern s16 D_801C1EF4;
extern s32 func_80043B6C();
extern s16 func_80043770(s16 x, s16 z);
extern void func_8003B850(void);
extern Unk80045164 *D_801FBDC8[];
extern s16 D_800A32F4;
extern s32 D_801C08F8[];
s16 func_8003A430(void *obj);
extern u8 *D_800A32EC;
extern s16 func_80043D68(s16 from, s16 to, s16 arg2);
extern const s16 D_8007C550[];
extern void func_8003E384(Unk80045164 *obj);
extern void func_80049820(u32);
extern u8 D_800A2A38[];
typedef struct {
    s16 used;
    u16 timer;
    s16 pad4;
    s16 state;
    u8 pad8[0x18];
} Unk8003BFA8_Entry;
extern s16 D_800A2F6C;
extern s16 D_800A2EE8;
extern s16 D_800A34AC;
extern s16 D_800A30C4;
#ifdef NON_MATCHING
extern s16 D_800A61B0[];
extern s16 D_801C1EE0;
extern s16 D_800A328C;
extern void func_8005E260(s16 arg0, s16 seconds);
extern s16 D_800A2F14;
extern s16 D_800A2F74;
extern s16 D_800A32F4;
extern s16 D_800A2F2C;
extern s16 D_800A34AC;
extern struct Task *volatile D_801F7D58;
extern void func_80067670();
extern int printf(const char *fmt, ...);
#endif
s16 func_8003D890(Unk80045164 *obj);
#ifdef NON_MATCHING
extern short func_80043D68(short a, short b, short scale);
#endif
extern SVECTOR D_800A34B4;
extern SVECTOR D_800A3544;
extern s16 func_80043CC4(s16 id);
extern int CdSync(int mode, unsigned char *result);
void func_8003E3CC(void);
extern int printf(const char *fmt, ...);
extern void PadStop(void);
extern void func_80076F04(void);
extern void func_8006B188(s16);
extern void CdReadCallback(void (*func)());
extern s16 D_800A2F54;
extern u16 GetClut(s32 x, s32 y);
extern u16 GetTPage(s32 tp, s32 abr, s32 x, s32 y);
#ifdef NON_MATCHING
s16 func_80042DD0(Unk8002A35C *from, Unk8002A35C *to, s32 strict);
void func_80043308(Unk8002A35C *pos);
#endif
void func_800433F4(void);
extern void func_800545BC(short x, short y, int value, int d, int a, u8 *b, u8 *c);
int func_800436E4(SVECTOR *pos, s16 arg1);
typedef struct {
    s16 x;
    s16 pad2;
    s16 z;
} Unk80043930;
s32 func_80043930(Unk80043930 *a, Unk80043930 *b, Unk80043930 *c);
s32 func_80043B0C(SVECTOR *v);
typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 pad6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 padE[2];
    s16 unk12;
    u8 pad14[0xE];
    s16 unk22;
    u8 pad24[4];
    s16 unk28;
    u8 pad2A[0x22];
    s16 unk4C;
    s16 unk4E;
    s16 unk50;
    u8 pad52[2];
    struct {
        u8 pad0[0xE];
        s16 unkE;
    } *unk54;
    s16 unk58;
    u8 pad5A[0xA];
    u8 unk64[2];
    s16 unk66;
    u8 pad68[8];
    u32 unk70;
    u8 pad74[0xC];
    s16 unk80;
    u8 pad82[0x3C];
    s16 unkBE;
    u8 padC0[0xA];
    u8 unkCA;
    u8 padCB[7];
    s16 unkD2;
    s16 unkD4;
    s16 unkD6;
    s16 unkD8;
    s16 unkDA;
    s16 unkDC;
    s16 unkDE;
    s16 unkE0;
    s16 unkE2;
    s16 unkE4;
    s16 unkE6;
    u8 padE8[2];
    s16 unkEA;
    s16 unkEC;
    u8 padEE[2];
    s16 unkF0;
    s16 unkF2;
    s16 unkF4;
    u8 padF6[0xE];
    s16 unk104;
    u8 pad106[4];
    s16 unk10A;
    s16 unk10C;
    s16 unk10E;
    u8 pad110[2];
    s16 unk112;
    s16 unk114;
    s16 unk116;
    s16 unk118;
    s16 unk11A;
    u8 pad11C[2];
    s16 unk11E;
    s16 unk120;
    s16 unk122;
    s16 unk124;
    s16 unk126;
    s16 unk128;
    u8 pad12A[0x28];
    s16 unk152;
    u8 pad154[4];
    s16 unk158;
    u8 pad15A[2];
    s16 unk15C;
    s16 unk15E;
} Obj80047314;
s16 func_80043C60(s16 exclude);
void func_80043E14(SVECTOR *rot, SVECTOR *v, SVECTOR *base, SVECTOR *out);
#ifdef NON_MATCHING
extern void func_80049064(Unk80045164 *obj, s16 flag);
extern s32 D_801C08F8[];
extern const s16 D_8007C550[];
#endif
extern void func_80049064(Unk80045164 *obj, s16 flag);
extern s16 func_80042DD0();
void func_80044E9C(void);
void func_80046030(void);
extern void func_80065110(void);
typedef struct {
    SVECTOR pos[20];
    s16 unkA0[20];
    s16 unkC8[20];
    s16 count;
} Unk80056ADC;
extern struct {
    u8 pad[0x1C];
    Unk80056ADC *unk1C;
} *D_801F7D70;
extern s16 func_80056B8C(Unk8002A35C *from, s16 range);
#ifdef NON_MATCHING
extern void func_80064088(void);
void func_800666C4(void);
extern u8 *D_800A32EC;
extern void func_800547B0(short x, short y, int value, int d, int a, int b, int c);
void func_800546EC(short x, short y, unsigned int value, int d, int a, int b, int c, short len);
#endif
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u32 uvc0;
    s16 x1, y1;
    u32 uvt1;
    s16 x2, y2;
    u16 uv2;
    u16 pad1E;
    s16 x3, y3;
    u16 uv3;
    u16 pad26;
} Unk8004A7E8_Prim;
extern void SetShadeTex(void *p, s32 tge);
#ifdef NON_MATCHING
extern int func_80050158(int id, int volume, int pan);
extern int func_80050358(int handle);
void func_8004C19C(s32 level);
extern s16 D_800A34FC;
#endif
void func_8004C97C(s16 *pos);
#ifdef NON_MATCHING
extern s16 func_80023E80(void *obj, s32 *a, s32 *b);
extern struct Task *func_80021358(void (*fn)(), s16 flags, s16 size);
extern SVECTOR D_800A3194;
extern SVECTOR D_800A349C;
extern MATRIX D_801C0B64;
extern VECTOR D_801C1EC4;
#endif
extern int func_80050158(int id, int volume, int pan);
extern int func_80050358(int handle);
#ifdef NON_MATCHING
s32 func_8004FB78(s32 *params);
#endif
int func_80050288(int handle, short pitch);
extern const s16 D_8007C570[];
extern void func_800547B0(short x, short y, int value, int d, int a, int b, int c);
extern void func_80052DB8(void);
extern void DecDCToutCallback(void (*func)());
extern s16 D_800A33EC;
#ifdef NON_MATCHING
extern s16 D_800A335C;
extern s16 D_800A34BC;
extern s16 D_800A30CC;
extern void func_8005010C(s32 a, s32 b);
void func_80052930(s16 id, s16 arg1);
#endif
extern s16 D_800A30CC;
extern void CdDataCallback(void (*func)());
extern void CdReadyCallback(void (*func)());
extern s16 D_800A347C;
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    s16 x1, y1;
    s16 x2, y2;
    s16 x3, y3;
} Unk80052E88_Prim;
extern void func_800689BC(void);
extern s16 D_800A346C;
extern void func_80060370();
extern void func_80052930(s16, s16);
extern void func_8006A6A8(void);
extern u8 D_801C1B9E;
extern u8 D_800A2A40[];
extern void func_800619C8(void);
extern void func_80063D8C(void);
extern s16 D_800A3114;
extern s32 D_80080F24[];
#ifdef NON_MATCHING
extern void SetPolyG3(void *p);
extern void SetPolyG4(void *p);
void func_80053864(s32 x, s32 y, char *text, s32 sx, s32 sy, u8 *top, u8 *bottom);
#endif
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    u8 r1, g1, b1, p1;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    u8 r2, g2, b2, p2;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad2;
    u8 r3, g3, b3, p3;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad3;
} POLY_GT4;
extern void SetPolyGT4(POLY_GT4 *p);
void func_800544A8(s16 x, s16 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);
void func_800544F8(short x, short y, unsigned int value, int d, int a, u8 *b, u8 *c, short len);
void func_800546EC(short x, short y, unsigned int value, int d, int a, int b, int c, short len);
void func_80054940(s16 x, s16 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);
typedef struct {
    s16 x;
    s16 y;
    s16 val;
} Unk800692B4_Arg;
s32 func_80054990(void *data, Unk800692B4_Arg *arg);
typedef struct {
    u8 pad0[0x1C];
    s16 unk1C[5];
    s16 unk26[5];
    s16 unk30;
    s16 unk32;
    s16 unk34;
    s16 unk36;
    s16 unk38;
    s16 unk3A;
} Unk80054FEC;
void func_80054FEC(Unk80054FEC *obj);
extern s16 D_801C1ED6;
typedef struct {
    u8 pad0[0x18];
    s32 unk18;
} Unk80055074;
extern void SetPolyG4(void *p);
#ifdef NON_MATCHING
extern u8 D_800A2A5C[];
extern u8 D_800A2A64[];
extern u8 D_800A2A54[];
extern u8 D_800A2A30[];
extern u8 D_800A2A48[];
extern u8 D_800A2A3C[];
extern s16 D_801C1ED4[];
extern s16 D_801C1EE8;
extern s16 D_801C1EEC;
extern void func_80054940(s16 x, s16 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);
extern void func_800545BC(short x, short y, int value, int d, int a, u8 *b, u8 *c);
s16 func_8005543C(void *arg, s32 shadow);
#endif
void func_80055D9C(void);
typedef struct {
    char name[0x20];
    u16 key;
    u8 pad22[2];
    void (*func)(void *obj, s32 arg);
    s32 arg;
    u8 pad2C[4];
} MenuItem;
typedef struct {
    u8 pad0[0x1E];
    s16 back;
    MenuItem items[5];
} Menu;
typedef struct {
    u8 pad0[0x18];
    Menu *menu;
    s16 scale[5];
    s16 state[5];
    s16 unk30;
    s16 cursor;
} MenuObj;
extern u8 D_800A2A54[];
void func_80055EEC(MenuObj *obj, s16 show, s16 y, s16 canBack);
#ifdef NON_MATCHING
extern s16 D_800A2F0C;
extern s16 D_800A347C;
extern s16 D_800A323C;
extern void func_80067E20(void);
extern s32 func_80067EA0(void);
#endif
extern void func_80060A80(Unk8002A35C *, s16, s16);
void func_80058788(void);
extern s16 D_801C1EFC;
void func_8005A22C(SVECTOR *pos, s16 arg1);
extern s16 D_801C1EFE;
#ifdef NON_MATCHING
typedef struct {
    s16 x, y, z;
    u8 pad6[2];
    s16 prevx, prevy, prevz;
    u8 padE[4];
    s16 unk12;
    u8 pad14[0x18];
    s16 unk2C;
    s16 unk2E;
    u8 pad30[0xC];
    s32 unk3C;
    u8 pad40[4];
    s32 unk44;
    u8 pad48[4];
    s16 unk4C;
    u8 pad4E[2];
    s16 unk50;
    u8 pad52[0x12];
    Anim anim;
    u8 pad84[0x10];
    s16 probex, probey, probez;
    u8 pad9A[4];
    s16 unk9E;
    u8 padA0[4];
    s16 unkA4;
    s16 unkA6;
    s16 unkA8;
    u8 padAA[6];
    s32 unkB0;
    u8 padB4[8];
    s16 unkBC;
    u8 padBE[2];
    s16 unkC0;
    u8 padC2[4];
    s16 unkC6;
    s16 unkC8;
    u8 padCA[4];
    s16 unkCE;
    u8 padD0[0x24];
    s16 unkF4;
    u8 padF6[0x5C];
    s16 unk152;
} Unk8005ABA8;
extern const s16 D_8007C570[];
extern s16 func_8005D780();
void func_8005ABA8(Unk8005ABA8 *obj);
#endif
extern s16 D_800A2E84;
extern s16 D_801C1EF8;
void func_8005BD54(Unk8005B554 *obj);
void func_8005BFCC(Unk8005B554 *obj);
void func_8005C244(Unk8005B554 *obj);
void func_8005C2E8(Unk8005B554 *obj);
void func_8005C38C(Unk8005B554 *obj);
void func_8005C658(Unk8005B554 *obj);
typedef struct {
    u8 pad[0xFA];
    s16 unkFA;
    s16 unkFC;
    s16 unkFE;
} Unk8005C8D0;
void func_8005C8D0(Unk8005C8D0 *p);
void func_8005C7C4(Unk8005B554 *obj);
void func_8005C978(Unk8005B554 *obj);
void func_8005CA3C(Unk8005B554 *obj);
void func_8005CA44(Unk8005B554 *obj);
typedef struct {
    u8 pad0[0x114];
    u8 unk114;
} Unk8005CA98;
void func_8005CA98(Unk8005CA98 *obj);
void func_8005CB00(Unk8005B554 *obj);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007B2A8);

void func_8005CD64(Unk8005B554 *obj) {
}

// NON_MATCHING: matches (score 0) once dh1.c is split: its anims initializer is identical to the one in func_80039858, and GCC emits one copy per file, so ours reads 0x8007A9E0 instead of D_8007B2A8, 1 line
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/end", func_8005CD6C);
#else
extern s16 D_801C1ED4[];

void func_8005CD6C(Unk8005B554 *obj) {
    s16 anims[5] = { 0x1B, 0x18, 0x19, 0x1A, 0x1C };
    Unk8005B554_114 *st = &obj->unk114;
    s32 params[6];
    s16 id = 5;
    s16 sound = 0;
    s16 i;

    if (obj->unkBE == 0) {
        return;
    }
    D_800A2E84 = 0;
    obj->unk4C = 0;
    obj->unk50 = 0;
    obj->unk2C = 9;
    obj->unk78 |= 1;
    func_80024DA8(obj->unk64, 0x27, 0, 0x148, 0);
    if (D_801C1ED4[0] != 0) {
        obj->unkBE = 0;
    }
    if (obj->unkBE < 0) {
        obj->unkBE = 0;
    }
    if (obj->unk100 != 0) {
        D_801D2068.unk2E.unk0 = 7;
        obj->unk100 -= obj->unkBE;
        if (obj->unk100 > 0) {
            obj->unkBE = 0;
            return;
        }
        obj->unkBE += obj->unk100;
        obj->unk100 = 0;
    }
    obj->unkF2 -= obj->unkBE;
    if (obj->unkF2 < 0) {
        if (D_801D2068.unk2E.unk6 == 0) {
            func_80024DA8(obj->unk64, anims[(s16)func_8001E9DC(5)], 0, 0xA4, 1);
            obj->unk78 = 1;
            func_8005A22C((SVECTOR *)obj, 0);
            obj->unk2C = 10;
            obj->unkF2 = 0;
            D_801D2068.unk8[0] = 3;
            D_801D2068.unk8[1] = 3;
            D_801D2068.unk8[2] = 3;
            D_801D2068.unk8[3] = 3;
            D_801D2068.unk2E.unk6--;
            sound = -1;
            id = 0x29;
            obj->unk6C = obj->unk70;
        } else {
            D_801D2068.unk2E.unk6--;
            D_801D2068.unk2E.unkE = 5;
            obj->unkF2 = 12;
            for (i = 0; i < 4; i++) {
                D_801D2068.unk8[i] = 0;
            }
            st->unk3E = 150;
        }
    } else {
        if (D_801D2068.unk2E.unk6 == 0 && obj->unkF2 == 0) {
            params[0] = 0x23;
            params[1] = 0x3FFF;
            params[2] = 0;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 1;
            params[3] += D_801C1EF0.unk6;
            func_8004FB78(params);
        } else if (D_801D2068.unk2E.unk6 == 0 && obj->unkF2 == 1) {
            params[0] = 0x31;
            params[1] = 0x3FFF;
            params[2] = 0;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 1;
            params[3] += D_801C1EF0.unk6;
            func_8004FB78(params);
        } else if (st->unk4 != 0) {
            params[0] = 0x24;
            params[1] = 0x3FFF;
            params[2] = 0;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 1;
            params[3] += D_801C1EF0.unk6;
            func_8004FB78(params);
            st->unk4 = 0;
        } else {
            sound = -1;
            id = 5;
        }
        i = 0;
        while (obj->unkBE != 0) {
            if (D_801D2068.unk8[i] != 3) {
                D_801D2068.unk8[i]++;
                obj->unkBE--;
            } else {
                i++;
            }
        }
    }
    obj->unkBE = 0;
    if (sound != 0) {
        params[0] = id;
        params[1] = 0x3FFF;
        params[2] = 0;
        params[3] = (s16)func_8001E9DC(0xC0) + 0x3A0;
        params[4] = 0;
        params[5] = 0;
        func_8004FB78(params);
    }
}
#endif

s32 func_8005D170(Unk8005B554 *obj) {
    switch (obj->unk2C) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 12:
        return -1;
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
        return 0;
    }
    return 0;
}

extern s16 D_801C1ED8;
extern void func_80043308();
extern void func_8005ABA8();
extern void func_8005CA44();

void func_8005D1B4(void) {
    Unk8005B554 *obj = (Unk8005B554 *)D_800A317C->vals;
    s32 params[6];
    s16 sounds[7] = { 11, 11, 12, 13, 14, 12, 15 };
    s16 weapons[7] = { 0, 15, -1, 30, 30, -1, 30 };
    Unk8005B554_114 *st;
    s16 hit;
    VECTOR unused[3];

    func_8003E384((Unk80045164 *)obj);
    func_8006B350(0xF2000001);
    st = &obj->unk114;
    if (st->unk3E != 0) {
        st->unk3E--;
    }
    if (!(st->unk3E & 1)) {
        func_80031320((Unk80045164 *)obj);
    }
    if ((D_800A343C[0] & 0x20) && obj->unk2C != 7) {
        func_8005C8D0((Unk8005C8D0 *)obj);
    }
    if (D_800A343C[0] & 0x800) {
        func_8005CD64(obj);
    }
    switch (obj->unk2C) {
    case 0:
        func_8005C38C(obj);
        break;
    case 1:
        func_8005BD54(obj);
        break;
    case 2:
        func_8005BFCC(obj);
        break;
    case 3:
        func_8005CA3C(obj);
        break;
    case 4:
        func_8005C658(obj);
        break;
    case 5:
        func_8005C244(obj);
        break;
    case 6:
        func_8005C2E8(obj);
        break;
    case 7:
        func_8005C7C4(obj);
        break;
    case 9:
        func_8005C978(obj);
        break;
    case 10:
        func_8005CA44(obj);
        break;
    case 11:
        func_8005CA98((Unk8005CA98 *)obj);
        break;
    case 12:
    case 13:
        func_8005CB00(obj);
        break;
    }
    if (obj->unk2C != 0) {
        D_800A311C = 0;
    }
    hit = func_8005D170(obj);
    func_8005ABA8(obj);
    if (D_801C1ED6 != 0) {
        func_80043308(obj->unk94);
    }
    if (D_801C1ED8 != 0) {
        func_800433F4();
    }
    if (st->unk2 != 0) {
        st->unk2--;
    }
    if (hit != 0 && st->unk2 == 0) {
        func_8005CD6C(obj);
    } else {
        obj->unkBE = 0;
    }
    if ((s16)func_80024EF0((Anim *)obj->unk64) != 0) {
        D_800A2E84 = -1;
    }
    D_800A2FBC = 0x7FFFFFFF;
    D_800A3534 = NULL;
    if (st->unkC != 0) {
        if (--st->unkC == 0) {
            if (st->unkE != 0) {
                st->unkC = 15;
                st->unkE = 0;
                params[0] = sounds[obj->unkF4];
                params[1] = 0x3FFF;
                params[2] = 0;
                params[3] = 0x400;
                params[4] = 0;
                params[5] = 0;
                func_8004FB78(params);
            }
            if (st->unkC == 0 && st->unkE == 0 && weapons[obj->unkF4] != -1) {
                obj->unkF6 = weapons[obj->unkF4];
            }
        }
    }
    if (D_801C1EF0.unk8 != 0 && obj->unkF4 != D_801C1EF0.unk8) {
        func_80051778(D_801C1EF0.unk8, -1);
        obj->unkF6 = 999;
        obj->unkF4 = D_801C1EF0.unk8;
        if (D_801C1EF0.unk8 == 1) {
            D_801C1EF0.unk8 = 0;
        }
    }
    if (D_801C1EF0.unkA != 0) {
        obj->unkF8[0] = 50;
        obj->unkF8[1] = 50;
        obj->unkF8[2] = 50;
        D_801C1EF0.unkA = 0;
    }
}

extern s32 D_800A2EE0;
extern s32 D_800A3034;
extern s16 D_800A3174;
extern s16 D_800A3574;
extern s16 D_800A336C;
extern s16 D_801C1EF6;
extern s32 func_8004FB78(s32 *params);
extern s16 func_8003A430(void *);
extern void func_8005D1B4(void);

void func_8005D610(void) {
    Unk8005B554 *obj = (Unk8005B554 *)D_800A317C->vals;
    s32 params[6];

    D_800A2E84 = 0;
    D_800A2EE0 = 0;
    D_800A3034 = 0;
    obj->unk114.unk2 = 0;
    obj->unk2C = 0;
    obj->unk6A = 0;
    obj->unk4C = 0;
    obj->unk4E = 0;
    obj->unk50 = 0;
    func_80024DA8((Anim *)obj->unk64, D_8007C570[obj->unkF4], 0, 200, 3);
    obj->unkBE = 0;
    obj->unk30 = 0;
    obj->unk2E = 0;
    obj->unk114.unk4 = -1;
    obj->unk114.unk6 = 0;
    obj->unk114.unkA = 0;
    obj->unk114.unkC = 0;
    obj->unk114.unkE = 0;
    func_80031320((Unk80045164 *)obj);
    D_800A317C->func = func_8005D1B4;
    D_800A3174 = -1;
    obj->unkC6 = -1;
    D_800A3574 = obj->unk62;
    switch (D_800A307C) {
    case 0:
    case 3:
    case 8:
    case 13:
    case 18:
    case 22:
        params[0] = 0x35;
        params[1] = 0x3FFF;
        params[2] = 0;
        params[3] = 0x400;
        params[4] = 0;
        params[5] = 1;
        params[3] = D_801C1EF6 + 0x400;
        func_8004FB78(params);
        break;
    }
    D_800A336C = obj->unk62;
    func_8003A430(obj);
}

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u8 pad6[0x8E];
    s16 unk94;
    s16 unk96;
    s16 unk98;
    s16 pad9A[2];
    s16 unk9E;
} Unk8005D780;

s16 func_8005D780(Unk8005D780 *obj) {
    MATRIX unused;
    SVECTOR v[4];
    s32 tmp[2];
    s32 c;
    s32 s;
    s32 dx;
    s32 dz;
    s16 h0;
    s16 h1;
    s16 h2;
    s16 h3;
    s16 best;
    s16 d0;
    s16 d1;
    s16 d2;
    s16 d3;

    c = D_800854C0[(obj->unk9E + 0x400) & 0xFFF] * 100;
    s = D_800854C0[(obj->unk9E + 0x800) & 0xFFF] * 100;
    v[0].vy = v[1].vy = v[2].vy = v[3].vy = obj->y;
    dx = (c + s) >> 12;
    dz = (s - c) >> 12;
    v[0].vx = obj->unk94 - dx;
    v[0].vz = obj->unk98 - dz;
    v[2].vx = obj->unk94 + dx;
    v[2].vz = obj->unk98 + dz;
    dx = (c - s) >> 12;
    dz = (c + s) >> 12;
    v[1].vx = obj->unk94 - dx;
    v[1].vz = obj->unk98 - dz;
    v[3].vx = obj->unk94 + dx;
    v[3].vz = obj->unk98 + dz;
    h0 = func_80023E80(&v[0], tmp, tmp);
    h1 = func_80023E80(&v[1], tmp, tmp);
    h2 = func_80023E80(&v[2], tmp, tmp);
    h3 = func_80023E80(&v[3], tmp, tmp);
    d0 = obj->y - h0;
    d1 = obj->y - h1;
    d2 = obj->y - h2;
    d3 = obj->y - h3;
    best = h0;
    if (ABS(d0) > ABS(d1)) {
        best = h1;
        d0 = d1;
    }
    if (ABS(d0) > ABS(d2)) {
        best = h2;
        d0 = d2;
    }
    if (ABS(d0) > ABS(d3)) {
        best = h3;
    }
    return best;
}

extern char *strcpy(char *dst, const char *src);

void func_8005D9D4(s16 value, char *out) {
    char buf[20];
    s16 div = 10000;
    char *p = buf;
    s16 neg = 0;
    s16 i;
    s16 d;

    if (value < 0) {
        value = ABS(value);
        neg = -1;
    }
    for (i = 0; i < 5; i++) {
        d = value / div;
        *p++ = d + '0';
        value -= d * div;
        div /= 10;
    }
    *p = 0;
    for (i = 0; i < 4; i++) {
        if (buf[i] != '0') {
            break;
        }
        buf[i] = ' ';
    }
    if (neg) {
        *out = '-';
        strcpy(out + 1, buf);
    } else {
        strcpy(out, buf);
    }
}

typedef struct {
    s16 state;
    s16 timer;
    s16 node;
    s16 fade;
} Unk8005DB40;

extern char D_800A2B5C[];
extern u8 D_800A2A48[];
extern s16 D_800A2F2C;
extern s16 D_800A2F74;
extern s16 D_800A34AC;
extern void func_8005E478(SVECTOR *pos);

void func_8005DB40(void) {
    Unk8005DB40 *self = (Unk8005DB40 *)D_800A317C->vals;
    Unk8005B554 *obj = (Unk8005B554 *)D_801F7D44->vals;
    Unk8005B554_114 *sub = &obj->unk114;
    s32 params[6];
    s16 tmp;
    s16 w;
    s16 h;
    s16 t;
    s32 r;

    switch (self->state) {
    case 0:
        if (self->fade > 0) {
            self->fade -= 0x18;
            if (self->fade < 0) {
                self->fade = 0;
            }
            func_8005010C((s16)func_800296F8(0, D_800A350C->unk1784 * 4, self->fade), 0);
        }
        if (self->timer == 0x2B2) {
            func_80020380(0x12);
            func_8005010C(D_800A350C->unk1784 * 4, 0);
        }
        tmp = func_800296F8(0, 0xAF0, (0x1F - (self->timer & 0x1F)) << 7);
        func_800296F8(0, 0xA00, (0x1F - (self->timer & 0x1F)) << 7);
        w = func_800296F8(0x4000, 0x600, (self->timer / 30) << 7);
        h = func_800296F8(0x1E00, 0x280, (self->timer / 30) << 7);
        func_800544A8(0xA0, D_800A33C4 - 0x20, "BOMB TRIGGERED", 0x600, 0x280, D_800A2A3C, D_800A2A30);
        func_80054940(0xA0, D_800A33C4 >> 1, (char *)(self->timer / 30 + 1), w, h, D_800A2A30, D_800A2A48);
        t = self->timer;
        if (t != 0) {
            self->timer = t - 1;
            if (D_800A32CC != 0) {
                if (D_801D2068.unk2E.unk6 >= 0) {
                    self->state = 2;
                    self->timer = 150;
                } else {
                    self->timer = t;
                }
            }
            return;
        }
        D_800A3174 = 0;
        func_8004379C(self->node, (SVECTOR *)obj);
        obj->unk2 = func_80023E80(obj, (s32 *)&tmp, (s32 *)&tmp);
        obj->unk10 = 0;
        obj->unk12 = func_80028B04((Unk8002A35C *)obj, (Unk8002A35C *)&D_800A3194);
        obj->unk14 = 0;
        obj->unk4C = 0;
        obj->unk4E = 0;
        obj->unk50 = 0;
        sub->unk22 = 0x80;
        self->state = 1;
        self->timer = 30;
        D_800A32CC = -1;
        obj->unk2 += 0x400;
        func_8005E478((SVECTOR *)obj);
        obj->unk2 -= 0x400;
        return;
    case 1:
        D_800A2A1A = 0x14;
        func_80053864(0xA0, D_800A33C4 >> 1, "TOO LATE", 0x800, 0x400, D_800A2A3C, D_800A2A30);
        if (self->timer != 0) {
            if ((--self->timer & 7) == 0) {
                r = (s16)(func_8001E9DC(3) - 1);
                params[0] = (s16)func_8001E9DC(3) + 0x10;
                params[1] = 0x3FFF;
                params[2] = (s16)(r << 10);
                params[3] = 0x400;
                params[4] = 0;
                params[5] = 0;
                func_8004FB78(params);
            }
            return;
        }
        func_80021554();
        D_800A34C4 = -1;
        D_801D2068.unk2E.unk6--;
        if (D_801F7D50.unk0 != NULL) {
            obj = (Unk8005B554 *)D_801F7D50.unk0->vals;
            D_801D2068.unk2E.unk8 = obj->unkF4;
            D_801D2068.unk2E.unkA = obj->unkF6;
            D_801D2068.unk2E.unkC = obj->unkF2;
            D_801D2068.unk2E.unk0 = obj->unk100;
            D_801D2068.unk2E.unk10 = obj->unkF8[0];
            D_801D2068.unk2E.unk12 = obj->unkF8[1];
            D_801D2068.unk2E.unk14 = obj->unkF8[2];
        }
        func_80050738(D_800A339C);
        *(s32 *)((struct Task *)D_801F7D24)->vals = 0;
        func_80052E18(4);
        switch (D_800A307C) {
        case 3:
        case 8:
        case 13:
        case 18:
        case 22:
            D_800A2F2C = 0;
            D_800A2F74 = 0;
            D_800A307C++;
            break;
        default:
            D_800A2F2C -= D_800A34AC;
            D_800A2F74 -= D_800A2EE8;
            break;
        }
        break;
    case 2:
        func_80053864(0xA0, (D_800A33C4 >> 1) - 0x10, D_800A2B5C, 0x800, 0x400, D_800A2A38, D_800A2A30);
        func_80053864(0xA0, (D_800A33C4 >> 1) + 0x10, "COMPLETE", 0x800, 0x400, D_800A2A38, D_800A2A30);
        if (self->timer != 0) {
            self->timer--;
            return;
        }
        func_80021554();
        *(s32 *)((struct Task *)D_801F7D24)->vals = 0;
        D_800A307C++;
        func_80050738(D_800A339C);
        if (D_800A307C >= 0x18) {
            D_800A346C = 5;
            D_800A319C = -1;
            D_800A307C = 0x17;
            func_80052E18(5);
            return;
        }
        func_80052E18(4);
        break;
    }
}

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007B41C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007B42C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007B440);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007B450);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007B464);

INCLUDE_SDATA("asm/dh1/nonmatchings/end", D_800A2B5C);

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Unk8005E260_Data;

extern s16 D_800A329C;
void func_8005DB40();

void func_8005E260(s16 arg0, s16 seconds) {
    Unk8003BA6C_Task *task;
    Unk8005E260_Data *data;

    if (D_800A329C == 0) {
        task = func_80021264(func_8005DB40, 1, 8);
        if (task != NULL) {
            task->unk28 = 0;
            task->unk29 = 0x80;
            task->unk2A = 0xFF;
            data = (Unk8005E260_Data *)task->data;
            data->unk0 = 0;
            data->unk2 = seconds * 30 - 1;
            data->unk4 = arg0;
            data->unk6 = 0x1000;
            D_800A32CC = 0;
        }
    }
}

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad6;
    s16 unk8[12];
    s16 unk20;
    s16 unk22;
    s16 unk24;
} Unk8005E478_Data;

extern void func_80060A80(Unk8002A35C *, s16, s16);

void func_8005E300(void) {
    Unk8005E478_Data *d = (Unk8005E478_Data *)D_800A317C->vals;
    Unk8002A35C v;
    s16 i;
    s16 a = d->unk22;
    s16 r;
    s32 dx, dz;

    for (i = 0; i < 12; i++, a += 0x55) {
        if (d->unk8[i] == 0) {
            r = d->unk20; dx = D_800854C0[a & 0xFFF] * r; dz = D_800854C0[(u16)(a + 0x400) & 0xFFF] * r;
            v.x = (dx >> 12) + d->x;
            v.y = d->y + 0x200;
            v.z = (dz >> 12) + d->z;
            func_80060A80(&v, a, 0xC0);
            d->unk8[i] = 6;
        } else {
            d->unk8[i]--;
        }
    }
    if ((d->unk20 += 0xC0) > d->unk24) {
        d->unk20 = d->unk24 - 0x800;
        d->unk24 -= 0x400;
        if (d->unk24 < 0x800) {
            d->unk24 = 0x800;
        }
    }
}

extern SVECTOR D_800A3194;

void func_8005E478(SVECTOR *pos) {
    Unk8002A35C *from = (Unk8002A35C *)D_801F7D44->vals;
    Unk8003BA6C_Task *task;
    Unk8005E478_Data *data;
    s16 i;

    task = func_80021264(func_8005E300, 1, 0x304);
    if (task != NULL) {
        data = *(Unk8005E478_Data **)((u8 *)task + 0x1C);
        data->x = pos->vx;
        data->y = pos->vy;
        data->z = pos->vz;
        data->unk20 = 0;
        data->unk22 = -func_80028B04(from, (Unk8002A35C *)&D_800A3194) + 0x600;
        data->unk24 = 0x1400;
        for (i = 0; i < 12; i++) {
            /* ABS(i - 6) would fold -(i - 6) into 6 - i first and lose the abs */
            data->unk8[i] = ABS(i + -6);
        }
    }
}

typedef struct {
    u8 pad0[0x14];
    s16 unk14;
    u8 pad16[6];
    s16 unk1C;
    u8 pad1E[0x12];
} Unk8005E91C_Anim;

typedef struct {
    SVECTOR pos[6];
    SVECTOR unk30[6];
    SVECTOR rot[6];
    SVECTOR out[6];
    Unk8005E91C_Anim anim[6];
    s16 unk1E0[6];
    s16 state[6];
    s16 unk1F8[6];
    s16 unk204;
    s16 unk206;
    u8 pad208[2];
    s16 unk20A;
    s16 unk20C[6];
} Unk8005E91C;

extern int func_800296F8(s32 a, s32 b, s32 t);
extern s32 func_800437C8(s32 value, s32 target, s32 step);
extern s16 func_80024EF0(Anim *anim);
extern s16 func_8002501C(void *obj, void *model, s16 fade, s32 arg3, Anim *anim);
extern void AddPrims(void *ot, void *p0, void *p1);
extern u8 *D_800A2FAC;
extern s32 D_800A326C;

void func_8005E55C(void) {
    Unk8005E91C *obj = (Unk8005E91C *)D_800A317C->vals;
    SVECTOR offset = { 0, 0, -3200, 0 };
    SVECTOR zero = { 0, 0, 0, 0 };
    SVECTOR pos;
    s16 alive;
    s16 i;
    s16 fade;
    s16 t;
    s16 id;
    s16 z;
    u32 *ot;

    fade = 0;
    t = 0;
    alive = 0;
    i = 5;
    do {
        if (obj->state[i] != 5) {
            alive = -1;
            switch (obj->state[i]) {
            case 0:
                t = obj->unk1E0[i] += 0x48;
                fade = func_800296F8(0, 0xFE5, (s16)t);
                if (obj->unk1E0[i] > 0x1000) {
                    obj->state[i] = 2;
                    id = 0x26;
                    if (obj->unk20C[i] == 2) {
                        id = 0x1D;
                    } else if (obj->unk20C[i] == 0) {
                        id = 0x28;
                    }
                    func_80024DA8((Anim *)&obj->anim[i], id, 0, 0xF6, 8);
                }
                func_80024EF0((Anim *)&obj->anim[i]);
                break;
            case 2:
                t = 0x1000;
                fade = 0x1000;
                func_80024EF0((Anim *)&obj->anim[i]);
                break;
            case 3:
                obj->rot[i].vx = func_800437C8(obj->rot[i].vx, -0x400, 0x10);
                obj->rot[i].vy = func_80043814(obj->rot[i].vy, 0, 0x10);
                obj->rot[i].vz += 0x40;
                obj->unk1F8[i] += 0x20;
                t = 0x1000;
                obj->unk30[i].vy -= 6;
                if (obj->pos[i].vy < 0) {
                    obj->state[i] = 5;
                }
                fade = 0x1000;
                if (func_80024EF0((Anim *)&obj->anim[i]) != 0) {
                    obj->state[i] = 5;
                }
                break;
            case 4:
                t = obj->unk1E0[i] += 0x48;
                fade = func_800296F8(0x1000, 0, (s16)t - 0x1000);
                if ((s16)fade == 0) {
                    obj->state[i] = 5;
                }
                func_80024EF0((Anim *)&obj->anim[i]);
                break;
            }
            func_800241BC(&obj->out[i].vx, &obj->pos[i].vx, t, &pos.vx);
            z = func_8002501C(&pos, &obj->rot[i], fade, 0, (Anim *)&obj->anim[i]);
            if (D_800A326C > 8 && z > 7) {
                ot = D_800A32E4 + D_800A326C;
                if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                    AddPrims(ot, D_800A2FAC + 0x14, D_800A2FAC);
                }
            }
        }
    } while (i-- != 0);
    if (alive == 0) {
        func_80021554();
    }
}

INCLUDE_SDATA("asm/dh1/nonmatchings/end", D_800A2B74);

INCLUDE_SDATA("asm/dh1/nonmatchings/end", D_800A2B7C);

INCLUDE_SDATA("asm/dh1/nonmatchings/end", D_800A2B80);

INCLUDE_SDATA("asm/dh1/nonmatchings/end", D_800A2B84);

INCLUDE_SDATA("asm/dh1/nonmatchings/end", D_800A2B88);

extern SVECTOR D_800A2B74;
extern void func_80043E14(SVECTOR *rot, SVECTOR *v, SVECTOR *base, SVECTOR *out);
extern int func_80024D64(int);

void func_8005E91C(Unk8005E91C *obj, s16 idx, s16 arg2) {
    SVECTOR v = D_800A2B74;

    obj->pos[idx].vx = idx * 600 - 2100;
    obj->pos[idx].vy = 0;
    obj->pos[idx].vz = obj->unk20A;
    obj->rot[idx].vx = 0;
    obj->rot[idx].vy = func_8001E9DC(0x1000);
    obj->rot[idx].vz = 0;
    obj->state[idx] = 0;
    obj->unk1E0[idx] = func_8001E9DC(0x800);
    obj->unk1F8[idx] = 0;
    func_80043E14(&obj->rot[idx], &v, &obj->pos[idx], &obj->out[idx]);
    func_80024D00((Obj80024D00 *)&obj->anim[idx]);
    func_80024B28((Obj80024D00 *)&obj->anim[idx], arg2);
    func_80024DA8(&obj->anim[idx], 7, func_80024D64(7), 0xF6, 8);
    obj->anim[idx].unk1C = 0;
    obj->anim[idx].unk14 = 0;
    obj->unk20C[idx] = arg2;
}

typedef struct {
    u8 pad0[0x204];
    s16 unk204;
    s16 unk206;
    u8 pad208[2];
    s16 unk20A;
} Unk8005EA78;

typedef struct {
    u8 pad[0x1C];
    Unk8005EA78 *data;
} Unk8005EA78_Task;

extern void func_8005E55C();
extern void func_8005E91C();

s32 func_8005EA78(s16 a, s16 b) {
    Unk8005EA78_Task *task;
    Unk8005EA78 *obj;
    s16 i;
    s16 n;

    task = (Unk8005EA78_Task *)func_80021264(func_8005E55C, 9, 0x218);
    i = 5;
    if (task != NULL) {
        obj = task->data;
        obj->unk20A = a;
        while (1) {
            func_8005E91C(obj, i, b);
            n = i--;
            if (n == 0) break;
        }
        obj->unk206 = 0;
        obj->unk204 = 0;
        return (s32)obj;
    }
    return 0;
}

typedef struct {
    u8 pad0[0xC0];
    u8 unkC0[6][0x30];
    s16 unk1E0[6];
    s16 state[6];
} Unk8005EB14_Item;

typedef struct {
    s32 pad0;
    Unk8005EB14_Item *items[3];
} Unk8005EB14;

extern int func_80024D64(int);

void func_8005EB14(void) {
    Unk8005EB14 *obj = (Unk8005EB14 *)D_800A317C->vals;
    Unk8005EB14_Item *item;
    s16 i;
    s16 j;

    i = 2;
    do {
        item = obj->items[i];
        j = 5;
        do {
            if (item->state[j] == 2) {
                item->state[j] = 4;
                func_80024DA8(item->unkC0[j], 7, func_80024D64(7), 0xF6, 8);
            }
        } while (j-- != 0);
    } while (i-- != 0);
}

void func_8005EBF4(s16 arg0) {
    s16 v = 600;
    s16 i = 2;
    Unk800A317CVals *vals = D_800A317C->vals;

    do {
        vals->vals[i] = func_8005EA78(v, arg0);
        v -= 600;
    } while (i--);
}

typedef struct {
    s16 unk0;
    s16 unk2;
} Unk8005EC74;

extern void func_80062F8C(s16 a, s16 b);
extern void func_800627B8(void);
extern u8 D_800A2A48[];
extern s16 D_800A2F54;
extern s16 D_800A346C;
extern s16 D_800A3114;
extern void func_80063E0C(void);

void func_8005EC74(void) {
    Unk8005EC74 *d = (Unk8005EC74 *)D_800A317C->vals;

    d->unk2 = func_800437C8(d->unk2, 0xC00, 0x40);
    func_80062F8C(d->unk0, d->unk2);
    d->unk0 += 8;
    func_800627B8();
    func_8004983C();
    func_800544F8(160, 34, D_801D2068.unk0[0], 0x600, 1200, D_800A2A48, D_800A2A30, 8);
    if (D_800A2F54 == 6) {
        if (D_800A346C == 1 || D_800A346C == 5) {
            func_80021698(8);
            D_800A3114 = 2;
            D_800A317C->func = func_80063E0C;
        } else {
            D_800A3114 = 0;
            D_800A2F54 = 7;
            func_80052E18(3);
        }
    }
}

void func_8005ED94(void) {
}

typedef struct {
    u8 c[4];
} Color4;

extern Color4 D_800A2B7C;
extern Color4 D_800A2B80;
extern Color4 D_800A2B84;
extern Color4 D_800A2B88;
extern char D_8007B41C[];
extern char D_800A2B8C[];

typedef struct {
    u8 pad0[0x22];
    s16 unk22;
    u8 pad24[6];
    s16 unk2A;
    s16 unk2C;
    u8 pad2E[0x18];
    s16 unk46;
    s16 unk48;
} Unk8005ED9C;

void func_8005ED9C(Unk8005ED9C *p) {
    Color4 top = D_800A2B7C;
    Color4 bottom = D_800A2B80;
    Color4 top2 = D_800A2B84;
    Color4 bottom2 = D_800A2B88;
    s16 w;
    s16 h;
    s32 n;

    n = p->unk46 / 100;
    if (n < 10) {
        D_800A2B8C[1] = n + '0';
        D_800A2B8C[4] = '\0';
    } else {
        D_800A2B8C[1] = p->unk46 / 1000 + '0';
        D_800A2B8C[2] = p->unk46 / 100 % 10 + '0';
        D_800A2B8C[4] = '0';
        D_800A2B8C[5] = '\0';
    }
    if (p->unk48 < 0x100) {
        p->unk48 += 20;
        if (p->unk48 >= 0x100) {
            top.c[0] = 0xFF;
            top.c[1] = 0xFF;
            top.c[2] = 0xFF;
            bottom.c[0] = 0xFF;
            bottom.c[1] = 0xFF;
            bottom.c[2] = 0xFF;
            p->unk48 = 0x100;
            func_80053864(160, 96, D_800A2B8C, 0xEA6, 600, top.c, bottom.c);
        }
    } else {
        p->unk48 = 0x100;
        func_80053864(160, 96, D_800A2B8C, 0xEA6, 600, top2.c, bottom2.c);
    }
    w = 0x75300 / p->unk48;
    h = 0x38400 / p->unk48;
    if (p->unk2C == 1) {
        func_80053864(160, 72, D_8007B41C, w, h, top.c, bottom.c);
        p->unk2A = 100 - p->unk22;
    }
}

char D_800A2B8C[8] = "X100";

INCLUDE_SDATA("asm/dh1/nonmatchings/end", D_800A2B94);

INCLUDE_SDATA("asm/dh1/nonmatchings/end", D_800A2B98);

typedef struct {
    u8 pad0[0x48];
    s16 unk48;
    s16 pad4A;
    s16 unk4C;
} Unk8005F098;

void func_8005F098(Unk8005F098 *p) {
    Color4 top = D_800A2B7C;
    Color4 bottom = D_800A2B80;
    Color4 unused0 = D_800A2B84;
    Color4 unused1 = D_800A2B88;
    s16 w;
    s16 h;

    if (p->unk48 <= 0x300) {
        p->unk48 += 0x20;
        w = 0x75300 / p->unk48;
        h = 0x38400 / p->unk48;
        if (p->unk4C == 1) {
            func_80053864(160, 72, D_8007B41C, w, h, top.c, bottom.c);
        }
    }
}

typedef struct {
    u8 pad0[4];
    Unk8005E91C *subs[6];
    s16 unk1C;
    s16 unk1E;
    u8 pad20[2];
    s16 unk22;
    u8 pad24[0x10];
    s16 unk34;
    u8 pad36[0xA];
    s16 unk40;
    u8 pad42[2];
    s16 unk44;
} Unk8005F1F0;

void func_8005F1F0(Unk8005F1F0 *obj) {
    Unk8005E91C *sub;
    s32 params[6];
    s16 n;
    s16 idx;

    if (obj->unk1E < 0 && obj->unk22 != obj->unk44) {
        obj->unk1E = 1;
        n = obj->unk22 * 18 / 100;
        obj->unk1C = n;
        sub = obj->subs[n / 6];
        obj->unk34 = idx = n % 6;
        if (sub->state[idx] != 3) {
            params[0] = (s16)func_8001E9DC(3) + 41;
            params[1] = 0x2000;
            params[2] = ((s16)func_8001E9DC(5) << 10) - 0x800;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            func_8004FB78(params);
            params[0] = 0x11;
            params[1] = 0x17D0;
            params[2] = ((s16)func_8001E9DC(5) << 10) - 0x800;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            func_8004FB78(params);
            sub->state[idx] = 3;
            sub->unk1F8[idx] = 0x800;
            sub->unk30[idx].vx = func_8001E9DC(0x40) - 0x20;
            sub->unk30[idx].vz = func_8001E9DC(0x40) - 0x20;
            sub->unk30[idx].vy = 0xC0;
            func_80024DA8(&sub->anim[idx], 0x1C, 0, 0xF6, 8);
            sub->anim[idx].unk14 = 1;
            func_80060A80((Unk8002A35C *)&sub->pos[idx], 0, 0);
        }
        obj->unk40 = 0;
        obj->unk22++;
    }
}

typedef struct {
    u8 pad0[0x2A];
    s16 value;
    u8 pad2C[0x1C];
    s16 unk48;
    s16 size;
} Unk8005F438;

extern Color4 D_800A2B94;
extern Color4 D_800A2B98;
extern char D_800A2B9C[];
extern void func_800545BC(short x, short y, int value, int d, int a, u8 *b, u8 *c);

void func_8005F438(Unk8005F438 *p) {
    Color4 top = D_800A2B94;
    Color4 bottom = D_800A2B98;
    s32 params[6];
    s32 w;
    s32 h;

    if (p->size < 0x150) {
        p->size += 0x10;
        if (p->size >= 0x100) {
            top.c[0] = 0xFF;
            top.c[1] = 0xFF;
            top.c[2] = 0xFF;
            bottom.c[0] = 0xFF;
            bottom.c[1] = 0xFF;
            bottom.c[2] = 0xFF;
        }
        if (p->size == 0x100) {
            params[0] = 0x1B;
            params[1] = 0x3FFF;
            params[2] = 0;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            func_8004FB78(params);
        }
    } else {
        p->unk48 = 0x100;
    }
    w = 0x271000 / p->size;
    h = 0xAF000 / p->size;
    func_800545BC(0xA0, 0x8C, p->value, w, h, top.c, bottom.c);
    if (p->value == 100) {
        func_80053864(0x104, 0x8C, D_800A2B9C, w / 3, h / 2, top.c, bottom.c);
    } else {
        func_80053864(0xF0, 0x8C, D_800A2B9C, w / 3, h / 2, top.c, bottom.c);
    }
}

INCLUDE_SDATA("asm/dh1/nonmatchings/end", D_800A2B9C);

INCLUDE_SDATA("asm/dh1/nonmatchings/end", D_800A2BA0);

INCLUDE_SDATA("asm/dh1/nonmatchings/end", D_800A2BA4);

INCLUDE_SDATA("asm/dh1/nonmatchings/end", D_800A2BA8);

typedef struct {
    u8 pad0[0x2A];
    s16 unk2A;
    u8 pad2C[0x1E];
    s16 unk4A;
} Unk8005F688;

extern Color4 D_800A2B94;
extern Color4 D_800A2B98;
extern void func_800545BC(short x, short y, int value, int d, int a, u8 *b, u8 *c);

void func_8005F688(Unk8005F688 *p) {
    Color4 top = D_800A2B94;
    Color4 bottom = D_800A2B98;

    if (p->unk4A >= 0x30) {
        p->unk4A -= 0x10;
        if (p->unk4A >= 0x30) {
            func_800545BC(160, 140, p->unk2A, 0x271000 / p->unk4A, 0xAF000 / p->unk4A, top.c, bottom.c);
        }
    }
}

typedef struct {
    u8 pad0[0x38];
    s32 value;
} Unk8005F790;

extern Color4 D_800A2B84;
extern Color4 D_800A2B88;
extern Color4 D_800A2BA0;
extern Color4 D_800A2BA4;
extern char D_800A2BA8[];

void func_8005F790(Unk8005F790 *p) {
    Color4 top1 = D_800A2BA0;
    Color4 bottom1 = D_800A2BA4;
    Color4 top2 = D_800A2B84;
    Color4 bottom2 = D_800A2B88;

    func_80053864(83, 198, D_800A2BA8, 0xC00, 1200, top1.c, bottom1.c);
    func_800545BC(237, 198, p->value, 0xC00, 1200, top2.c, bottom2.c);
}

typedef struct {
    u8 pad0[0x38];
    u32 unk38;
    u32 unk3C;
} Unk8005F880;

extern void func_80049820(u32);

void func_8005F880(Unk8005F880 *arg0) {
    if (arg0->unk38 != 0) {
        if (arg0->unk38 < arg0->unk3C) {
            func_80049820(arg0->unk38);
            arg0->unk38 = 0;
        } else {
            func_80049820(arg0->unk3C);
            arg0->unk38 -= arg0->unk3C;
        }
    }
}

typedef struct {
    u8 pad0[0x2A];
    s16 unk2A;
    u8 pad2C[0xC];
    u32 unk38;
    u32 unk3C;
    u8 pad40[6];
    s16 unk46;
} Unk8005F8F0;

void func_8005F8F0(Unk8005F8F0 *obj) {
    obj->unk38 = obj->unk2A * obj->unk46;
    obj->unk3C = obj->unk38 >> 6;
    if (obj->unk3C == 0) {
        obj->unk3C = 1;
    }
}

extern char D_8007B42C[];

void func_8005F92C(void) {
    if (D_800A30DC & 8) {
        func_80053864(160, 226, D_8007B42C, 0x320, 0x12C, D_800A2A3C, D_800A2A30);
    }
}

// NON_MATCHING: title switch layout, sine table address kept in a register (32 lines)
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/end", func_8005F98C);
#else
typedef struct {
    s16 unk0;
    s16 unk2;
    u8 pad4[0x1A];
    u16 unk1E;
    u8 pad20[2];
    s16 unk22;
    u8 pad24[2];
    u16 unk26;
    s16 unk28;
    u8 pad2A[2];
    s16 unk2C;
    u8 pad2E[2];
    s16 unk30;
    u8 pad32[6];
    s32 unk38;
    u8 pad3C[6];
    s16 unk42;
    s16 unk44;
    u8 pad46[2];
    s16 unk48;
    s16 unk4A;
    s16 unk4C;
    u8 pad4E[2];
    s32 unk50;
} Unk8005F98C;

extern Color4 D_800A2BB0;
extern Color4 D_800A2BB4;
extern Color4 D_800A2BB8;
extern Color4 D_800A2B98;
extern char D_800A2BA8[];
extern s16 D_800A346C;
extern void func_8005F92C(void);

void func_8005F98C(void) {
    Unk8005F98C *self = (Unk8005F98C *)D_800A317C->vals;
    Color4 c0 = D_800A2BB0;
    Color4 c1 = D_800A2BB4;
    Color4 c2 = D_800A2BB8;
    Color4 c3 = D_800A2B80;
    Color4 c4 = D_800A2B94;
    Color4 c5 = D_800A2B98;
    s32 params[6];
    char *title;
    s16 s;
    s16 t;

    func_80062F8C(self->unk0, self->unk2);
    self->unk0 += 8;
    func_800627B8();
    func_8004983C();
    func_800544F8(0xA0, 0x22, D_801D2068.unk0[0], 0x600, 0x4B0, D_800A2A48, D_800A2A30, 8);
    if (D_800A2F54 == 6) {
        func_8005F92C();
        if (*D_800A343C & 0x800) {
            D_801D2068.unk0[1] = 0;
            D_801D2068.unk0[0] = self->unk50;
            func_8005EB14();
            D_800A317C->func = func_8005EC74;
        }
    }
    switch (self->unk42) {
    case 4:
        self->unk48 = 0x10;
        s = D_800854C0[((self->unk30 << 5) + 0x400) & 0xFFF];
        if (s < 0) {
            s = -s;
        }
        c4.c[0] = func_800296F8(0xC8, c4.c[0], s);
        c4.c[1] = func_800296F8(0, c4.c[1], s);
        c4.c[2] = func_800296F8(0, c4.c[2], s);
        s = D_800854C0[((self->unk30 << 5) + 0x800) & 0xFFF];
        if (s < 0) {
            s = -s;
        }
        c5.c[0] = func_800296F8(0xC8, c5.c[0], s);
        c5.c[1] = func_800296F8(0, c5.c[1], s);
        c5.c[2] = func_800296F8(0, c5.c[2], s);
        switch (D_800A346C) {
        case 5:
            title = "GAME COMPLETION";
            goto draw;
        case 0:
        case 4:
            title = "LEVEL COMPLETION";
        draw:
            func_80053864(0xA0, 0x44, title, 0x5DC, 0x3E8, c3.c, c2.c);
            func_80053864(0xA0, 0x78, D_800A2BA8, 0x1388, 0x960, c4.c, c5.c);
            break;
        default:
            func_80053864(0xA0, 0x78, "GAME OVER", 0x753, 0x7D0, c0.c, c1.c);
            break;
        }
        self->unk2 = func_800437C8(self->unk2, 0x400, 0x40);
        if (self->unk30-- < 0) {
            self->unk1E = 1;
            self->unk42 = 0;
            self->unk30 = 10;
            self->unk48 = 0x10;
        }
        break;
    case 0:
        func_8005ED9C((Unk8005ED9C *)self);
        self->unk2 = func_800437C8(self->unk2, 0x400, 0x40);
        if (self->unk30-- < 0) {
            self->unk42 = 5;
            self->unk30 = 14;
            self->unk4A = 0x30;
        }
        break;
    case 5:
        func_8005ED9C((Unk8005ED9C *)self);
        func_8005F438((Unk8005F438 *)self);
        self->unk2 = func_800437C8(self->unk2, 0x400, 0x40);
        if (self->unk30-- < 0) {
            self->unk1E = 1;
            self->unk42 = 1;
        }
        break;
    case 1:
        self->unk1E--;
        self->unk2 = func_800437C8(self->unk2, 0x400, 0x40);
        func_8005F1F0((Unk8005F1F0 *)self);
        func_8005ED9C((Unk8005ED9C *)self);
        func_8005F438((Unk8005F438 *)self);
        func_8005F8F0((Unk8005F8F0 *)self);
        func_8005F790((Unk8005F790 *)self);
        if (self->unk22 == self->unk44) {
            self->unk42 = 2;
            self->unk30 = 10;
        }
        break;
    case 2:
        func_8005ED9C((Unk8005ED9C *)self);
        func_8005F438((Unk8005F438 *)self);
        func_8005F790((Unk8005F790 *)self);
        self->unk2 = func_800437C8(self->unk2, 0x400, 0x40);
        if (self->unk30-- < 0) {
            func_8005EB14();
            t = self->unk2C;
            self->unk1E = 1;
            self->unk42 = 3;
            self->unk30 = 10;
            self->unk22 = 0;
            self->unk4C = self->unk2C;
            switch (t) {
            case 0:
                func_8005EBF4(2);
                self->unk2C = 1;
                self->unk44 = self->unk26;
                break;
            case 1:
                if (self->unk28 != 0) {
                    func_8005EBF4(0);
                    self->unk2C = 2;
                    self->unk44 = self->unk28;
                    break;
                }
            case 2:
                self->unk2C = 3;
                break;
            }
        }
        break;
    case 3:
        func_8005F098((Unk8005F098 *)self);
        func_8005F688((Unk8005F688 *)self);
        if (self->unk2C == 3) {
            self->unk2 = func_800437C8(self->unk2, 0xC00, 0x40);
        }
        if (self->unk38 != 0) {
            params[0] = 0x1F;
            params[1] = 0x1000;
            params[2] = 0;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            func_8004FB78(params);
            func_8005F880((Unk8005F880 *)self);
            func_8005F790((Unk8005F790 *)self);
            return;
        }
        if (self->unk30-- < 0) {
            if (self->unk2C != 3) {
                params[0] = 7;
                params[1] = 0x3FFF;
                params[2] = 0;
                params[3] = 0x400;
                params[4] = 0;
                params[5] = 0;
                func_8004FB78(params);
                self->unk42 = 0;
                self->unk30 = 10;
                self->unk48 = 0x10;
                return;
            }
            D_800A317C->func = func_8005EC74;
        }
        break;
    }
}
#endif

#ifndef NON_MATCHING
INCLUDE_RODATA("asm/dh1/nonmatchings/end", jtbl_8007B474);
#endif

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007B48C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007B49C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007B4AC);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007B4C0);

INCLUDE_SDATA("asm/dh1/nonmatchings/end", D_800A2BB0);

INCLUDE_SDATA("asm/dh1/nonmatchings/end", D_800A2BB4);

INCLUDE_SDATA("asm/dh1/nonmatchings/end", D_800A2BB8);

extern void SetTile(TILE *p);
extern void SetSemiTrans(void *p, s32 abe);
extern u16 GetTPage(s32 tp, s32 abr, s32 x, s32 y);
extern void SetDrawMode(DR_MODE *p, s32 dfe, s32 dtd, s32 tpage, RECT *tw);

void func_80060064(u8 shade) {
    TILE *tile = D_800A3374;
    DR_MODE *mode;
    u32 *ot;

    tile->x0 = 0;
    tile->y0 = 0;
    tile->w = 0x1FF;
    tile->h = 0xFF;
    SetTile(tile);
    tile->r0 = shade;
    tile->g0 = shade;
    tile->b0 = shade;
    SetSemiTrans(tile, 1);
    ot = D_800A32E4 + 1;
    if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
        AddPrim(ot, tile++);
    }
    mode = (DR_MODE *)tile;
    SetDrawMode(mode, 1, 1, GetTPage(0, 2, 0, 0), NULL);
    ot = D_800A32E4 + 1;
    if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
        AddPrim(ot, mode++);
    }
    D_800A3374 = mode;
}

typedef struct {
    u8 pad0[0x32];
    s16 unk32;
} Unk80060168;

void func_80060168(void) {
    Unk80060168 *obj = (Unk80060168 *)D_800A317C->vals;

    func_80060064(obj->unk32);
    obj->unk32 -= 0x20;
    if (obj->unk32 < 0) {
        func_80021554();
    }
}

typedef struct {
    u8 pad0[0x32];
    s16 unk32;
} Unk80060200;

void func_80060168(void);

void func_800601C4(void) {
    ((Unk80060200 *)D_800A317C->vals)->unk32 = 0xFF;
    D_800A317C->func = func_80060168;
    func_80060168();
}

extern s16 D_800A3334;

void func_80060200(void) {
    Unk80060200 *data = (Unk80060200 *)D_800A317C->vals;
    TILE *tile = D_800A3374;
    s16 w, h;
    u32 *ot;

    data->unk32 += 0x100;
    w = func_800296F8(0, D_800A3334 / 2, data->unk32);
    h = func_800296F8(0, D_800A33C4 / 2, data->unk32);
    tile->w = w * 2;
    tile->h = h * 2;
    tile->x0 = D_800A3334 / 2 - w;
    tile->y0 = D_800A33C4 / 2 - h;
    SetTile(tile);
    tile->r0 = 0;
    tile->g0 = 0;
    tile->b0 = 0;
    ot = D_800A32E4 + 1;
    if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
        AddPrim(ot, tile++);
    }
    D_800A3374 = tile;
    if (data->unk32 > 0x1068) {
        D_800A3114 = 2;
    }
}

void func_80060348(void) {
    ((Unk80060200 *)D_800A317C->vals)->unk32 = 0;
    D_800A317C->func = func_80060200;
}

typedef struct {
    s16 unk0;
    s16 unk2;
    u8 pad4[0x18];
    s16 unk1C;
    u8 pad1E[4];
    s16 unk22;
    u8 pad24[2];
    s16 unk26;
    s16 unk28;
    s16 unk2A;
    s16 unk2C;
    s16 unk2E;
    s16 unk30;
    u8 pad32[2];
    s16 unk34;
    u8 pad36[2];
    s32 unk38;
    u8 pad3C[4];
    s16 unk40;
    s16 unk42;
    s16 unk44;
    s16 unk46;
    u8 pad48[8];
    s32 unk50;
} Unk80060370;

extern void func_80063DEC(void);
extern void func_8005F98C(void);

void func_80060370(void) {
    Unk80060370 *obj = (Unk80060370 *)D_800A317C->vals;

    D_800A2FEC = 0;
    func_80021264(func_8003E85C, 1, 0x2C);
    D_800A30EC = -1;
    D_800A305C[0] = 0;
    D_800A305C[1] = 0;
    func_80063DEC();
    obj->unk2 = 8000;
    obj->unk0 = 0;
    if (D_800A346C == 2) {
        func_80021264(func_80063D8C, 3, 0xE);
        D_800A3114 = 2;
        D_800A317C->func = func_800619C8;
        return;
    }
    obj->unk1C = 0;
    obj->unk30 = 50;
    if (D_800A34AC != 0) {
        obj->unk26 = 100 - (D_800A2EE8 * 100) / D_800A34AC;
    } else {
        obj->unk26 = 100;
    }
    obj->unk28 = 0;
    obj->unk40 = -1;
    obj->unk38 = 0;
    obj->unk46 = ((s16)D_8007C268[D_800A307C].unk0 + 1) * 100;
    obj->unk50 = D_801D2068.unk0[0] + D_801D2068.unk0[1];
    obj->unk50 += (100 - obj->unk26) * obj->unk46;
    obj->unk22 = 0;
    obj->unk2C = 1;
    obj->unk2E = 1;
    obj->unk2A = -1;
    obj->unk34 = -1;
    obj->unk44 = obj->unk26;
    obj->unk42 = 4;
    func_8005EBF4(2);
    D_800A317C->func = func_8005F98C;
    func_8005F98C();
}

// NON_MATCHING: registers and scheduling (28 lines): the original keeps the depth in $a0 for the range checks and a copy in $s7 for the size divide, and stores uv2 before setcode
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/end", func_8006057C);
#else
typedef struct {
    SVECTOR pos;
    s16 dist[16];
    s16 angle[16];
    s16 speed[16];
    s16 pad68[16];
    s16 size[16];
    s16 grow[16];
    s16 rot[16];
    s16 spin[16];
    s16 time;
    s16 pad10A;
    s16 unk10C;
    u8 pad10E[0xA];
    s16 vx;
    s16 pad11A;
    s16 vz;
} Obj8006057C;

void func_8006057C(void) {
    Unk8004A7E8_Prim *prim = D_800A3374;
    Obj8006057C *obj = (Obj8006057C *)D_800A317C->vals;
    s32 end = D_800AA8EC[D_800A333C].end;
    Unk8004A7E8_Prim *p;
    u8 *tex;
    u32 *ot;
    s16 sxy[2];
    s32 otz;
    s32 shade;
    s16 size;
    s16 a;
    s32 s;
    s32 c;
    s32 x;
    s32 y;
    s16 i;

    obj->unk10C += 0x20;
    SetRotMatrix(&D_801C0B64);
    end -= 0x320;
    SetTransMatrix(&D_801C0B64);
    otz = RotTransPers(&obj->pos, (s32 *)sxy, &D_800A2EFC, &D_800A3394) >> 1;
    D_800A326C = otz;
    if (sxy[0] >= -100 && sxy[0] <= 420) {
        obj->time += 0x20;
        if (obj->time > 0x280) {
            func_80021554();
            return;
        }
        if (D_800A326C > 0x40 && D_800A326C < 0x9FF && !(D_800A3394 & 0xFFFFE000)) {
            D_800A326C -= 0x40;
            shade = 0x80;
            if (obj->time > 0x180) {
                shade = (u32)(0x280 - obj->time) >> 1;
            }
            i = 15;
            p = prim;
            do {
                size = (obj->size[i] * D_800A33B4) / (s16)otz;
                x = (D_800854C0[obj->angle[i] & 0xFFF] * obj->dist[i] * 4) >> 16;
                y = (D_800854C0[(obj->angle[i] + 0x400) & 0xFFF] * obj->dist[i] * 4) >> 16;
                x = (x * D_800A33B4) / D_800A326C;
                y = (y * D_800A33B4) / D_800A326C;
                p->x0 = x + sxy[0];
                p->y0 = y + sxy[1];
                a = obj->rot[i];
                s = (D_800854C0[a & 0xFFF] * size) >> 12;
                c = (D_800854C0[(a + 0x400) & 0xFFF] * size) >> 12;
                obj->rot[i] = a + obj->spin[i];
                if ((s32)prim < end) {
                    p->x1 = s + p->x0;
                    p->y1 = c + p->y0;
                    p->x2 = p->x0 - s;
                    p->y2 = p->y0 - c;
                    p->x3 = c + p->x0;
                    p->y3 = p->y0 - s;
                    p->x0 = p->x0 - c;
                    p->y0 = s + p->y0;
                    tex = D_800A3154;
                    p->uvc0 = *(u32 *)(tex + 0xCE4);
                    p->uvt1 = *(u32 *)(tex + 0xCF8);
                    p->uv2 = *(u16 *)(tex + 0xCEC);
                    setcode(p, 0x2C);
                    setlen(p, 9);
                    p->r0 = shade;
                    p->g0 = shade;
                    p->b0 = shade;
                    p->uv3 = *(u16 *)(tex + 0xCF0);
                    setSemiTrans(p, 1);
                    ot = D_800A32E4 + D_800A326C;
                    if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                        AddPrim(ot, p++);
                        prim++;
                    }
                }
                obj->dist[i] += obj->speed[i] * 3;
                obj->size[i] += obj->grow[i] * 3;
                if (obj->speed[i] != 0 && obj->time > 0x180) {
                    obj->speed[i]--;
                }
            } while (i--);
            D_800A3374 = prim;
            obj->pos.vx += obj->vx;
            obj->pos.vz += obj->vz;
        }
    }
}
#endif

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad6;
    s16 size[16];
    s16 rotA[16];
    s16 life[16];
    s16 velX[16];
    s16 velY[16];
    s16 velZ[16];
    s16 rotB[16];
    s16 spin[16];
    s16 unk108;
    s16 pad10A;
    s16 unk10C;
    s16 pad10E[5];
    s16 dx;
    s16 pad11A;
    s16 dz;
    s16 pad11E;
} Unk80060A80_Data;

extern void func_8006057C();

void func_80060A80(Unk8002A35C *pos, s16 angle, s16 speed) {
    struct Task *t;
    Unk80060A80_Data *d;
    s16 i;

    if (D_800A2F0C == 11) {
        t = func_80021358(func_8006057C, 3, 0x120);
    } else {
        t = func_80021454(D_800A317C, func_8006057C, 3, 0x120);
    }
    if (t != NULL) {
        d = (Unk80060A80_Data *)t->vals;
        d->unk108 = 0;
        d->unk10C = 0x140;
        d->dx = (D_800854C0[angle & 0xFFF] * speed) >> 12;
        d->dz = (D_800854C0[(u16)(angle + 0x400) & 0xFFF] * speed) >> 12;
        d->x = pos->x;
        d->y = pos->y;
        d->z = pos->z;
        i = 15;
        do {
            d->size[i] = func_8001E9DC(0x10) + 0x10;
            d->rotA[i] = func_8001E9DC(0x1000);
            d->rotB[i] = func_8001E9DC(0x1000);
            d->spin[i] = func_8001E9DC(0x40) - 0x20;
            d->life[i] = func_8001E9DC(4) + 6;
            d->velX[i] = func_8001E9DC(0x40) - 0x20;
            d->velY[i] = func_8001E9DC(0x30) + 0x20;
            d->velZ[i] = func_8001E9DC(2) + 1;
        } while (i--);
    }
}

typedef struct {
    s16 next;
    u32 score;
    char name[12];
} Unk80060C3C_Entry;

typedef struct {
    Unk80060C3C_Entry e[10];
    s16 free;
    s16 head;
    s16 last;
} Unk80060C3C_Table;

s16 func_80060C3C(Unk80060C3C_Table *t, u32 score, char *name) {
    Unk80060C3C_Entry *e;
    s16 ret = 0;
    s16 prev = -1;
    s16 n = 9;
    s16 cur = t->head;
    s16 i;

    do {
        e = &t->e[cur];
        if (e->score < score) {
            if (name == NULL) {
                return -1;
            }
            strcpy(t->e[t->free].name, name);
            t->e[t->free].score = score;
            t->last = t->free;
            if (prev == -1) {
                t->head = t->free;
                t->e[t->free].next = cur;
            } else {
                t->e[prev].next = t->free;
                t->e[t->free].next = cur;
            }
            ret = -1;
            break;
        }
        prev = cur;
        cur = e->next;
    } while (n--);
    cur = t->head;
    for (i = 0; i < 9; i++) {
        cur = t->e[cur].next;
    }
    t->free = cur;
    return ret;
}

// NON_MATCHING: spill slots of the locals, registers and scheduling, about 125 lines
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/end", func_80060DCC);
#else
extern s32 D_800A30DC;
extern s16 D_800854C0[];
extern u8 D_800A2A30[];
extern void func_800547B0(short x, short y, int value, int d, int a, int b, int c);
extern void func_800546EC(short x, short y, unsigned int value, int d, int a, int b, int c, short len);
extern void func_80053864(s32 x, s32 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);

void func_80060DCC(Unk80060C3C_Table *t, s16 time) {
    u8 top[3];
    u8 bottom[3];
    s16 n;
    s16 i;
    s16 y0;
    s16 rank;
    s32 h;
    s32 sy;
    s32 sy2;
    Unk80060C3C_Entry *e;
    s16 cur;
    s16 a, b;
    s16 y;

    i = 0;
    rank = 1;
    y0 = func_800296F8(0x38, 0x10E, time);
    h = (s16)func_800296F8(0x400, 0x1FA0, time);
    cur = t->head;
    n = 0;
    sy = h >> 1;
    sy2 = sy;
    do {
        a = i * 17 + D_800A30DC;
        b = (i + 1) * 17 + D_800A30DC;
        top[0] = ((D_800854C0[(a * 16) & 0xFF0] * 127) >> 12) + 127;
        top[1] = ((D_800854C0[(a * 19) & 0xFFF] * 127) >> 12) + 127;
        top[2] = ((D_800854C0[(a * 6) & 0xFFE] * 127) >> 12) + 127;
        bottom[0] = ((D_800854C0[(b * 16) & 0xFF0] * 127) >> 12) + 127;
        bottom[1] = ((D_800854C0[(b * 19) & 0xFFF] * 127) >> 12) + 127;
        bottom[2] = ((D_800854C0[(b * 6) & 0xFFE] * 127) >> 12) + 127;
        y = y0 + ((h * i << 6) >> 12);
        func_800547B0(0x23, y + 8, rank, 0x753, sy, (int)top, (int)bottom);
        e = &t->e[cur];
        func_800546EC(0x5C, y + 8, e->score, 0x3F7, sy, (int)top, (int)bottom, 8);
        rank++;
        if (cur == t->last && (D_800A30DC & 8)) {
            func_80053864(0xDA, y + 10, e->name, 0x800, sy, D_800A2A30, D_800A2A30);
        } else {
            func_80053864(0xDA, y + 10, t->e[cur].name, 0x800, sy2, top, bottom);
        }
        i++;
        cur = t->e[cur].next;
    } while (++n < 10);
}
#endif

// NON_MATCHING: the unk0 + 1 is scheduled after the abs operand instead of right after the unk2 store, 2 lines
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/end", func_80061174);
#else
typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    u8 pad8[2];
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
} Unk80061174;

extern RECT D_800A2BBC;
extern char D_8007B48C[];
extern u8 D_800A2A54[];
extern s16 D_800A319C;
extern s16 D_800A30E4;
extern void func_80052E18(s32);
extern void func_80061988();
extern void func_80060DCC(Unk80060C3C_Table *t, s16 time);
extern void func_80062F8C(s16, s16);
extern void func_800627B8(void);
extern void func_8005F92C(void);
extern void func_80050738(s32);

void func_80061174(void) {
    Unk80061174 *d = (Unk80061174 *)D_800A317C->vals;
    RECT unused = D_800A2BBC;
    u8 *p = D_800A350C->players[D_800A350C->unk1780].unk20;
    s16 y;
    s32 dy;
    s16 x;

    if (d->unk12-- < 0 && d->unk10 != 0) {
        func_80061988();
        d->unk12 = 2;
        d->unk10--;
    }
    func_80053864(0xA0, 0x22, D_8007B48C, 0x753, 0x578, D_800A2A54, D_800A2A3C);
    func_80060DCC(p, d->unk4);
    d->unk4 = func_800437C8(d->unk4, 0, 0x40);
    func_80062F8C(d->unk0, d->unk2);
    y = d->unk2;
    d->unk2 = y + d->unkC;
    dy = (y - d->unk2) >> 1;
    x = d->unk0 + 1;
    d->unk0 = x + ABS(dy);
    if (d->unk2 < 0xC8) {
        d->unk2 = 0xC8;
    }
    if (d->unk2 > d->unk6 && d->unkC >= -0x3F) {
        d->unkC--;
    }
    y = d->unk6;
    if (d->unk2 < y && d->unkC < 0x40) {
        d->unkC++;
    }
    if (d->unkC == 0 && d->unkE == 0) {
        d->unkE = -1;
        d->unk6 = d->unk2;
    }
    if (d->unkA-- < 0) {
        d->unkA = func_8001E9DC(60) + 30;
        d->unk6 = func_8001E9DC(3048) + 200;
        d->unkE = 0;
    }
    func_800627B8();
    func_8005F92C();
    if (D_800A3114 != 0 && ((D_800A343C[0] & 0x800) || d->unk14-- < 0)) {
        D_800A3114 = 0;
        D_800A2F54 = 6;
        if (D_800A329C != 0) {
            if (D_800A343C[0] & 0x800) {
                D_800A350C->unk178E = 0;
            }
            if (D_800A350C->unk178E != 0) {
                func_80052E18(9);
            } else {
                func_80052E18(7);
            }
        } else if (D_800A319C != 0 && D_800A350C->players[D_800A350C->unk1780].unkC == 100
                   && D_800A350C->players[D_800A350C->unk1780].unk16 == D_800A350C->players[D_800A350C->unk1780].unkC) {
            func_80052E18(11);
        } else {
            func_80052E18(7);
        }
        func_80050738(D_800A339C);
        D_800A30E4 = -1;
    }
}
#endif

INCLUDE_SDATA("asm/dh1/nonmatchings/end", D_800A2BBC);

typedef struct {
    SVECTOR rot;
    u8 pad8[0x16C];
} Unk80061844_Model;

typedef struct {
    Unk8002A35C pos;
    u8 pad6[0x26];
    Unk80061844_Model model;
    Anim anim;
    u8 pad1C0[0x10];
    SVECTOR vel;
    SVECTOR unk1D8;
    SVECTOR v1E0;
    SVECTOR v1E8;
    u8 pad1F0[0xC];
    struct Task *unk1FC;
    s32 unk200;
} Unk80061844;

void func_80061524(Unk80061844 *obj, s32 unused) {
    obj->v1E8.vx = 0;
    obj->v1E8.vy = 0;
    obj->v1E8.vz = 0x20;
    obj->vel.vx = 0;
    obj->vel.vy = 0;
    obj->vel.vz = 0;
}

void func_80061544(Unk80061844 *obj) {
    s16 id = func_8001E9DC(0x2E);

    func_80024EA0(&obj->anim, id, 0, 0xF6, 0x10);
    func_80061524(obj, 0);
    obj->vel.vx = 0;
    obj->vel.vz = 0;
}

extern SVECTOR D_800A2F04;
extern SVECTOR D_800A34B4;
extern SVECTOR D_800A3544;
extern s16 D_800A324C;

void func_800615A0(Unk80061844 *obj) {
    D_800A34B4.vx = 0;
    D_800A34B4.vz = 0;
    D_800A34B4.vy = func_8001E9DC(0x1000);
    D_800A3544.vx = 0;
    D_800A3544.vz = 0xAF0;
    D_800A3544.vy = 0;
    func_80043E14(&D_800A34B4, &D_800A3544, &D_800A2F04, (SVECTOR *)obj);
    obj->model.rot.vx = 0;
    obj->model.rot.vz = 0;
    obj->model.rot.vy = D_800A34B4.vy + 0x800;
    obj->unk1FC = 0;
    func_80024D00((Obj80024D00 *)&obj->anim);
    func_80024DA8(&obj->anim, 0, 0, 0xF6, 0x10);
    func_80024DA8(&obj->anim, 0, 0, 0xF6, 0x10);
    func_80024B28((Obj80024D00 *)&obj->anim, (s16)func_8001E9DC(D_800A324C));
    func_80061544(obj);
}

void func_800616AC(Unk80061844 *obj) {
    VECTOR tmp;
    s16 saved;
    Unk80061844 *src;

    obj->model.rot.vx += obj->vel.vx;
    obj->model.rot.vy += obj->vel.vy;
    obj->model.rot.vz += obj->vel.vz;
    saved = obj->v1E8.vz;
    if (saved > 0) {
        if (obj->anim.unk16 == 0) {
            obj->v1E8.vz = func_80031C58(&obj->anim);
        }
        func_80043E14(&obj->model.rot, &obj->v1E8, (SVECTOR *)obj, (SVECTOR *)obj);
    } else {
        func_80023C7C(&obj->model.rot, &D_801FB868);
        ApplyMatrix(&D_801FB868, &obj->v1E8, &tmp);
        obj->pos.x += tmp.vx * 3;
        obj->pos.y += tmp.vy * 3;
        obj->pos.z += tmp.vz * 3;
    }
    obj->v1E8.vz = saved;
    if (obj->unk1FC != NULL) {
        if (obj->unk200 == obj->unk1FC->id) {
            src = (Unk80061844 *)obj->unk1FC->vals;
            obj->pos.x = src->pos.x;
            obj->pos.y = src->pos.y;
            obj->pos.z = src->pos.z;
            obj->model.rot.vx = src->model.rot.vx;
            obj->model.rot.vy = src->model.rot.vy;
            obj->model.rot.vz = src->model.rot.vz;
            func_80043E14(&obj->model.rot, &obj->v1E0, (SVECTOR *)obj, (SVECTOR *)obj);
        } else {
            obj->unk1FC = NULL;
            obj->unk200 = -1;
        }
    }
}

extern SVECTOR D_800A2F04;
extern u8 *D_800A2FAC;
extern s16 func_8002501C(void *obj, void *model, s16 fade, s32 arg3, Anim *anim);
extern void AddPrims(void *ot, void *p0, void *p1);
extern void func_80061544(Unk80061844 *obj);
extern void func_800615A0(Unk80061844 *obj);
extern void func_800616AC(Unk80061844 *obj);

void func_80061844(void) {
    Unk80061844 *obj = (Unk80061844 *)D_800A317C->vals;
    s16 fade = 0xFFF;
    s16 dist = func_8002A35C(&obj->pos, (Unk8002A35C *)&D_800A2F04);
    s16 n;
    u32 *ot;

    if (dist > 0x9F0) {
        fade = 0x1000 - (dist - 0x9F0) * 16;
        if (fade < 0) {
            fade = 0;
        }
    }
    n = func_8002501C(obj, &obj->model, fade, 0, &obj->anim);
    if (D_800A326C > 8 && n >= 8) {
        ot = D_800A32E4 + D_800A326C;
        if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
            AddPrims(ot, D_800A2FAC + 0x14, D_800A2FAC);
        }
    }
    func_800616AC(obj);
    if (func_80024EF0(&obj->anim) != 0) {
        func_80061544(obj);
    }
    if (dist > 0xAF1) {
        func_800615A0(obj);
    }
}

void func_80061988(void) {
    Unk8003BA6C_Task *task;

    task = func_80021264(func_80061844, 3, 0x298);
    if (task != NULL) {
        func_800615A0((Unk80061844 *)task->data);
    }
}

typedef struct {
    s16 pad0[2];
    s16 unk4;
    s16 unk6;
    s16 pad8;
    s16 unkA;
    s16 unkC;
    s16 padE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
} Unk800619C8;

void func_80061174(void);

void func_800619C8(void) {
    Unk800619C8 *d = (Unk800619C8 *)D_800A317C->vals;

    d->unk4 = 0x1000;
    d->unkA = 30;
    d->unk6 = 1488;
    d->unkC = 0;
    d->unk14 = 300;
    d->unk10 = 20;
    d->unk12 = 30;
    func_80061174();
    D_800A317C->func = func_80061174;
}

int func_80061A30(short i) {
    return *D_800A353C[i].p - 1;
}

extern s16 D_800A3554;
extern s16 D_800A3558;

s16 func_80061A58(SVECTOR *pos) {
    s16 dx = pos->vx - D_800A3554;
    s16 dz = pos->vz - D_800A3558;
    s16 dist = SquareRoot0(dx * dx + dz * dz);

    if (dist > 3000) {
        dist = 3000;
    }
    return 0x1000 - dist;
}

typedef struct {
    u8 pad0[0x292];
    u8 unk292[1];
} Unk80061AF0_Owner;

typedef struct {
    Anim anim;
    u8 pad20[0x10];
    SVECTOR pos;
    SVECTOR rot;
    s16 unk40;
    s16 unk42;
    s16 unk44;
    s16 pad46[2];
    s16 unk4A;
} Unk80061AF0;

extern struct Task *volatile D_801F7D74;
extern s16 D_800A3344;
extern void func_800620A8(SVECTOR *pos, s32 arg1, s32 arg2, u16 arg3, s16 arg4);

void func_80061AF0(void) {
    Unk80061AF0 *p = (Unk80061AF0 *)D_800A317C->vals;
    s16 fade = func_80061A58(&p->pos);
    Unk80061AF0_Owner *owner;
    SVECTOR pos;
    s16 n;
    u32 *ot;

    if (D_801F7D74 != NULL) {
        owner = (Unk80061AF0_Owner *)D_801F7D74->vals;
        if (p->unk4A != 0) {
            p->unk4A--;
            return;
        }
        pos.vx = p->pos.vx;
        pos.vy = p->pos.vy;
        pos.vz = p->pos.vz;
        pos.vy += p->unk44;
        SetRotMatrix(&D_801C0B64);
        SetTransMatrix(&D_801C0B64);
        n = func_8002501C(&pos, &p->rot, fade, 0, &p->anim);
        if (D_800A326C > 8 && n >= 8) {
            ot = D_800A32E4 + D_800A326C;
            if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                AddPrims(ot, D_800A2FAC + 0x14, D_800A2FAC);
            }
        }
        func_800620A8(&pos, p->unk42 + 0x41, -0x200, D_800A3344, 0);
        p->unk44 += p->unk40;
        p->unk40 -= 8;
        if (p->unk44 >= 0) {
            return;
        }
        owner->unk292[p->unk42] = 0;
    }
    func_80021554();
}

void func_80061C90(s16 arg0, s16 arg1) {
    Unk80061AF0 *p;
    s16 n;
    struct Task *task = (struct Task *)func_80021264(func_80061AF0, 1, 0x4C);

    if (task != NULL) {
        p = (Unk80061AF0 *)task->vals;
        n = arg0;
        if (arg0 <= 0 || arg0 >= D_800A324C) {
            n = func_8001E9DC(D_800A324C - 1) + 1;
        }
        func_80024D00((Obj80024D00 *)&p->anim);
        func_80024DA8(&p->anim, 0x16, 0, 0xF6, 8);
        func_80024DA8(&p->anim, 0x16, 0, 0xF6, 8);
        func_80024B28((Obj80024D00 *)&p->anim, n);
        p->unk4A = arg1;
        p->unk40 = -0x30;
        p->unk42 = arg0;
        p->unk44 = D_800A3194.vy + 0x80;
        D_800A34B4.vz = 0x780;
        D_800A34B4.vy = 0;
        D_800A34B4.vx = 0;
        p->rot.vx = 0;
        p->rot.vz = 0;
        p->rot.vy = -arg0 * 0x9D;
        func_80043E14(&p->rot, &D_800A34B4, &D_800A2F04, &p->pos);
        SetRotMatrix(&D_801C0B64);
        SetTransMatrix(&D_801C0B64);
    }
}

typedef struct {
    Anim anim;
    u8 pad20[0x22];
    s16 unk42;
    u8 pad44[2];
    s16 unk46;
    s16 unk48;
} Unk80061E20;

extern s16 D_800A3344;
extern void func_800620A8(SVECTOR *pos, s32 size, s32 scale, u16 arg3, s16 arg4);

void func_80061E20(void) {
    Unk80061E20 *obj = (Unk80061E20 *)D_800A317C->vals;
    SVECTOR pos;
    u32 *ot;
    s16 vis;

    obj->unk46 -= 0x20;
    if (obj->unk46 < -0x1068) {
        func_80021554();
        return;
    }
    D_800A34B4.vz = obj->unk46;
    D_800A34B4.vy = 0;
    D_800A34B4.vx = 0;
    D_800A3544.vx = 0;
    D_800A3544.vz = 0;
    D_800A3544.vy = obj->unk48;
    func_80043E14(&D_800A3544, &D_800A34B4, &D_800A2F04, &pos);
    SetRotMatrix(&D_801C0B64);
    SetTransMatrix(&D_801C0B64);
    D_800A3544.vy += 0x800;
    func_80024B28((Obj80024D00 *)obj, obj->unk42 % D_800A324C);
    vis = func_8002501C(&pos, &D_800A3544, 0xFFF, 0, &obj->anim);
    if (D_800A326C > 8 && vis >= 8) {
        ot = D_800A32E4 + D_800A326C;
        if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
            AddPrims(ot, D_800A2FAC + 0x14, D_800A2FAC);
        }
    }
    func_800620A8(&pos, obj->unk42 + 0x41, 0x400, D_800A3344, 0);
    func_80024EF0(&obj->anim);
}

void func_80061E20();

void func_80061FF4(s32 arg0, s16 arg1, s16 arg2) {
    Unk8003BA6C_Task *task;
    Obj80024D00 *obj;

    task = func_80021264(func_80061E20, 1, 0x4C);
    if (task != NULL) {
        obj = (Obj80024D00 *)task->data;
        func_80024D00(obj);
        func_80024DA8(obj, 4, 0, 0xF6, 8);
        func_80024DA8(obj, 4, 0, 0xF6, 8);
        obj->unk46 = arg1;
        obj->unk48 = arg2;
        obj->unk42 = arg0 - 0x41;
    }
}

// NON_MATCHING: registers only (9 lines): the original gives arg1 $s6 and arg3 $s7 (ours the reverse), then reuses $s6 for n
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/end", func_800620A8);
#else
typedef struct {
    SVECTOR *v[4];
    u8 pad10[2];
    s16 tri;
} Unk800620A8_Face;

typedef struct {
    u8 pad0[0xC];
    u16 count;
    u8 padE[6];
    Unk800620A8_Face faces[1];
} Unk800620A8_Mesh;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
    u8 r1, g1, b1, pad1;
    s32 xy1;
    u8 r2, g2, b2, pad2;
    s32 xy2;
    u8 r3, g3, b3, pad3;
    s32 xy3;
} Unk800620A8_Prim;

extern VECTOR D_8007B49C;
extern SVECTOR D_80085370[];
extern u8 D_800A2A40[];
extern u8 D_800A2A44[];
extern u8 D_800A2A48[];
extern u8 D_800A2A50[];
extern s32 D_80080F24[];
extern void SetPolyG3(void *p);
extern void SetPolyG4(void *p);

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
    u8 r1, g1, b1, pad1;
    s32 xy1;
    u8 r2, g2, b2, pad2;
    s32 xy2;
} Unk800620A8_Tri;

void func_800620A8(SVECTOR *pos, s32 arg1, s32 arg2, u16 arg3, s16 arg4) {
    SVECTOR unused[5];
    Vec16 ang;
    VECTOR a;
    VECTOR b;
    VECTOR c;
    u8 grad[8][4];
    VECTOR scale = D_8007B49C;
    Unk800620A8_Mesh *mesh;
    Unk800620A8_Face *f;
    Unk800620A8_Tri *g3;
    Unk800620A8_Prim *p;
    u8 *from;
    u8 *to;
    u32 *ot;
    s32 t;
    s32 z;
    s16 id;
    s16 n;
    s16 k;

    func_80023C7C(&D_800A30AC, &D_801FB868);
    ApplyMatrix(&D_801FB868, (SVECTOR *)((u8 *)D_800A351C + 0x38), &a);
    ApplyMatrix(&D_801FB868, (SVECTOR *)((u8 *)D_800A351C + 0x58), &b);
    c.vx = pos->vx + ((a.vx + b.vx) >> 1);
    c.vy = pos->vy + ((a.vy + b.vy) >> 1);
    c.vz = pos->vz + ((a.vz + b.vz) >> 1);
    D_800A349C.vx = c.vx - D_800A3194.vx;
    D_800A349C.vy = c.vy - D_800A3194.vy;
    D_800A349C.vz = c.vz - D_800A3194.vz;
    ApplyMatrix(&D_801C0B64, &D_800A349C, &D_801C1EC4);
    func_80028F00((Vec32 *)&a, (Vec32 *)&b, &ang);
    ang.vy = 0xC00 - ang.vy;
    func_80023660((SVECTOR *)&ang, &D_801FB868);
    ScaleMatrix(&D_801FB868, &scale);
    MulMatrix2(&D_801C0B64, &D_801FB868);
    SetRotMatrix(&D_801FB868);
    func_80070C9C(&D_801FB868, &D_801C1EC4);
    SetTransMatrix(&D_801FB868);
    if (RotNclip3(&D_80085370[0], &D_80085370[1], &D_80085370[2], (s32 *)&D_800A34B4, (s32 *)&D_800A34B4,
                  (s32 *)&D_800A34B4, (s32 *)&D_800A2EFC, (s32 *)&D_800A2EFC, &D_800A3394) <= 0) {
        to = D_800A2A30;
        from = D_800A2A50;
    } else {
        to = D_800A2A40;
        from = D_800A2A44;
    }
    if (arg4 != 0) {
        to = D_800A2A48;
        from = D_800A2A30;
    }
    k = 7;
    do {
        t = k * 0x249;
        grad[k][0] = func_800296F8(from[0], to[0], t);
        grad[k][1] = func_800296F8(from[1], to[1], t);
        grad[k][2] = func_800296F8(from[2], to[2], t);
    } while (k-- != 0);
    z = RotTransPers(&D_800A2A10, (s32 *)&D_800A34B4, &D_800A2EFC, &D_800A3394);
    D_800A326C = z;
    if (z < (s16)arg3) {
        D_800A326C = z - 0x60;
    } else {
        D_800A326C = z + 0x80;
    }
    D_800A326C >>= 1;
    if (D_800A326C >= 8 && (u16)(id = arg1 - 0x37) < 0x24) {
        mesh = func_8003E414(D_80080F24, id);
        n = mesh->count;
        f = mesh->faces;
        while (n-- != 0) {
            if (f->tri != 0) {
                g3 = D_800A3374;
                RotTransPers3(f->v[2], f->v[1], f->v[0], &g3->xy0, &g3->xy1, &g3->xy2, (s32 *)&D_800A2EFC, &D_800A3394);
                if (!(D_800A3394 & 0xFFFE0000)) {
                    *(u32 *)&g3->r0 = *(u32 *)grad[f->v[2]->pad];
                    *(u32 *)&g3->r1 = *(u32 *)grad[f->v[1]->pad];
                    *(u32 *)&g3->r2 = *(u32 *)grad[f->v[0]->pad];
                    SetPolyG3(g3);
                    ot = &D_800A32E4[D_800A326C];
                    if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                        AddPrim(ot, g3++);
                    }
                    D_800A3374 = g3;
                }
            } else {
                p = D_800A3374;
                RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &p->xy0, &p->xy1, &p->xy3, &p->xy2, &D_800A2EFC, &D_800A3394);
                if (!(D_800A3394 & 0xFFFE0000)) {
                    *(u32 *)&p->r0 = *(u32 *)grad[f->v[3]->pad];
                    *(u32 *)&p->r1 = *(u32 *)grad[f->v[2]->pad];
                    *(u32 *)&p->r2 = *(u32 *)grad[f->v[0]->pad];
                    *(u32 *)&p->r3 = *(u32 *)grad[f->v[1]->pad];
                    SetPolyG4(p);
                    ot = &D_800A32E4[D_800A326C];
                    if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                        AddPrim(ot, p++);
                    }
                    D_800A3374 = p;
                }
            }
            f++;
        }
    }
}
#endif

void func_80062700(u8 *rgb, s16 x, s16 z) {
    s32 dx = (x - D_800A3554) >> 3;
    s32 dz = (z - D_800A3558) >> 3;
    s32 dist = SquareRoot0(dx * dx + dz * dz);
    s32 c;

    if (dist > 250) {
        dist = 250;
    }
    c = ((255 - dist) * 3800) >> 12;
    rgb[0] = c;
    rgb[1] = c;
    rgb[2] = 255 - dist;
}

extern void SetShadeTex(void *p, s32 tge);
extern void SetPolyGT4(POLY_GT4 *p);
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
    s32 uv0;
    u8 r1, g1, b1, p1;
    s32 xy1;
    s32 uv1;
    u8 r2, g2, b2, p2;
    s32 xy2;
    u16 uv2;
    u16 pad2;
    u8 r3, g3, b3, p3;
    s32 xy3;
    u16 uv3;
    u16 pad3;
} Unk800627B8_Prim;

typedef struct {
    u8 pad0[0x2C];
    s32 uv0;
    u8 pad30[4];
    u16 uv2;
    u8 pad36[2];
    u16 uv3;
    u8 pad3A[6];
    s32 uv1;
} Unk800627B8_Tex;

void func_800627B8(void) {
    SVECTOR v[4];
    Unk800627B8_Prim *p;
    Unk800627B8_Prim *q;
    Unk800627B8_Prim *t;
    u32 *ot;
    s32 cx;
    s32 cz;
    s16 i;
    s16 j;
    s16 x0;
    s16 x1;
    s16 z0;
    s16 z1;

    v[0].vy = 0;
    v[1].vy = 0;
    v[2].vy = 0;
    v[3].vy = 0;
    p = D_800A3374;
    cx = (D_800A3554 / 640) * 640;
    cz = (D_800A3558 / 640) * 640;
    for (i = -6; i < 5; i++) {
        x0 = cx + i * 640;
        v[0].vx = x0;
        x1 = cx + (i + 1) * 640;
        v[1].vx = x1;
        v[2].vx = x0;
        v[3].vx = x1;
        q = p;
        for (j = -6; j < 5; j++) {
            z0 = cz + j * 640;
            v[0].vz = z0;
            v[1].vz = z0;
            z1 = cz + (j + 1) * 640;
            v[2].vz = z1;
            v[3].vz = z1;
            RotTransPers4(&v[0], &v[1], &v[2], &v[3], &p->xy0, &p->xy1, &p->xy2, &p->xy3, &D_800A2EFC, &D_800A3394);
            SetPolyGT4((POLY_GT4 *)p);
            SetShadeTex(p, 0);
            func_80062700(&p->r0, v[0].vx, v[0].vz);
            func_80062700(&p->r1, v[1].vx, v[1].vz);
            func_80062700(&p->r2, v[2].vx, v[2].vz);
            func_80062700(&p->r3, v[3].vx, v[3].vz);
            q->uv0 = ((Unk800627B8_Tex *)D_800A3154)->uv0;
            q->uv1 = ((Unk800627B8_Tex *)D_800A3154)->uv1;
            q->uv2 = ((Unk800627B8_Tex *)D_800A3154)->uv2;
            *(s16 *)&q->uv3 = ((Unk800627B8_Tex *)D_800A3154)->uv3;
            ot = D_800A32E4 + 0x9FD;
            if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                t = q;
                q++;
                p++;
                AddPrim(ot, t);
            }
        }
    }
    D_800A3374 = p;
}

// NON_MATCHING: registers and scheduling
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/end", func_80062A78);
#else
typedef struct {
    s16 a;
    s16 b;
    u8 pad4[4];
} Unk80062A78_Seg;

typedef struct {
    u8 pad0[0x38];
    Anim anim0;
    u8 pad58[0x40];
    Unk8005E91C_Anim anim[8];
    Unk80062A78_Seg seg[8];
    s16 unk258;
    s16 unk25A;
    u8 pad25C[0x6A];
    u8 unk2C6[8];
    s16 unk2CE[8];
    u16 count;
    s16 mode;
    s16 unk2E2;
    u8 pad2E4[4];
    s16 unk2E8;
} Unk80062A78;

extern SVECTOR D_800A2BC4;
extern SVECTOR D_800A2BCC;

void func_80062A78(void) {
    Unk80062A78 *v = (Unk80062A78 *)D_800A317C->vals;
    SVECTOR rot;
    SVECTOR p1;
    SVECTOR off = D_800A2BC4;
    SVECTOR unused = D_800A2BCC;
    SVECTOR p2;
    s16 fade;
    s16 dist;
    s16 r;
    s16 i;
    Unk8005E91C_Anim *a;

    rot.vx = 0;
    rot.vz = 0;
    off.vz = -0xC4E;
    rot.vy = v->unk258;
    func_80043E14(&rot, &off, &D_800A2F04, &D_800A34B4);
    D_800A3544.vx = 0;
    D_800A3544.vz = 0;
    D_800A3544.vy = v->unk25A + rot.vy;
    dist = func_80061A58(&D_800A34B4);
    if (dist < 0xC00) {
        dist = 0xC00;
    }
    r = func_8002501C(&D_800A34B4, &D_800A3544, dist, 0, &v->anim0);
    if (D_800A326C > 8 && r >= 8) {
        u32 *ot = D_800A32E4 + D_800A326C;
        if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
            AddPrims(ot, D_800A2FAC + 0x14, D_800A2FAC);
        }
    }
    off.vz = -0xA8C;
    if (v->unk2E8 > 0x10C0) {
        fade = 0x1000 - (v->unk2E2 - 0x10C0) * 8;
        if (fade > 0x1000) {
            fade = 0x1000;
        }
    } else {
        fade = 0x1000;
    }
    i = v->count;
    while (i--) {
        rot.vy += 100;
        func_80043E14(&rot, &off, &D_800A2F04, &p1);
        D_800A34B4.vx = 0;
        D_800A34B4.vy = 0;
        D_800A3544.vx = 0;
        D_800A3544.vz = 0;
        D_800A34B4.vz = v->seg[i].a;
        D_800A3544.vy = v->seg[i].b;
        func_80043E14(&D_800A3544, &D_800A34B4, &D_800A2F04, &p2);
        v->seg[i].a = func_800437C8(v->seg[i].a, v->unk2E8, 0x28);
        v->seg[i].b = func_80043814(v->seg[i].b, rot.vy, 0x20);
        if (v->mode == 2) {
            D_800A3544.vy = rot.vy + 0x800;
        } else {
            D_800A3544.vy = func_80028B04((Unk8002A35C *)&p1, (Unk8002A35C *)&p2);
        }
        if (func_8002A35C((Unk8002A35C *)&p1, (Unk8002A35C *)&p2) > 10) {
            func_80024EA0((Anim *)&v->anim[i], 7, func_80024D64(7), (func_8001E9DC(0x14) + 0x52) * 3, 8);
        } else {
            D_800A3544.vy = rot.vy + 0x800;
            func_80024DA8(&v->anim[i], 0, 0, 0, 8);
        }
        a = &v->anim[i];
        func_80024EF0((Anim *)a);
        D_800A3544.vy = v->unk2CE[i] = func_80043814(v->unk2CE[i], D_800A3544.vy, 0xA0);
        func_80024B28((Obj80024D00 *)a, (v->unk2C6[i] - 0x41) % D_800A324C);
        r = func_8002501C(&p2, &D_800A3544, fade, 0, (Anim *)a);
        if (D_800A326C > 8 && r >= 8) {
            u32 *ot = D_800A32E4 + D_800A326C;
            if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                AddPrims(ot, D_800A2FAC + 0x14, D_800A2FAC);
            }
        }
        func_800620A8(&p2, v->unk2C6[i], 0x400, D_800A3344, 0);
    }
}
#endif

INCLUDE_SDATA("asm/dh1/nonmatchings/end", D_800A2BC4);

INCLUDE_SDATA("asm/dh1/nonmatchings/end", D_800A2BCC);

extern SVECTOR D_800A34B4;
extern SVECTOR D_800A3544;
extern SVECTOR D_800A2FC4;
extern SVECTOR D_800A3194;
extern s16 D_800A3334;
extern s16 D_800A33C4;
extern s16 D_800A33B4;
extern void func_80070FBC(s32 a, s32 b);
extern void SetFogNear(s32 a, s32 h);
extern void func_80021BE4(void);

void func_80062F8C(s16 angle, s16 height) {
    D_800A34B4.vx = 0;
    D_800A34B4.vz = 0;
    D_800A34B4.vy = angle;
    D_800A3544.vx = 0;
    D_800A3544.vz = -0x1130;
    D_800A3544.vy = height;
    func_80043E14(&D_800A34B4, &D_800A3544, &D_800A2F04, &D_800A3194);
    func_80028E14((Unk8002A35C *)&D_800A2F04, (Unk8002A35C *)&D_800A3194, (Unk8002A35C *)&D_800A2FC4);
    if (height > 1500) {
        height = 1500;
    }
    D_800A2FC4.vx -= func_800296F8(-0x80, 0x1B8, height);
    func_80070FBC(D_800A3334 / 2, D_800A33C4 / 2);
    SetFogNear(0x7D00, 0x100);
    func_80070FDC(0x100);
    D_800A33B4 = 0x100;
    func_80021BE4();
    D_800A2FC4.vy = -D_800A2FC4.vy;
}

/* The high-score name entry: a wheel of 26 letters. */
typedef struct {
    s16 unk0;
    s16 unk2;
    s32 unk4;
    Unk8005E91C_Anim anim0;
    Unk8005E91C_Anim anim1;
    Unk8005E91C_Anim anim2;
    Unk8005E91C_Anim anims[8];
    struct {
        s16 unk0;
        s16 unk2;
        s32 pad4;
    } unk218[8];
    s16 unk258;
    s16 unk25A;
    s16 unk25C;
    s16 unk25E[26];
    u8 unk292[26];
    u8 unk2AC[26];
    char unk2C6[8];
    s16 unk2CE[8];
    s16 unk2DE;
    s16 unk2E0;
    s16 unk2E2;
    s16 unk2E4;
    s16 unk2E6;
    s16 unk2E8;
    s16 unk2EA[26];
    s16 unk31E;
    s16 unk320;
} Unk80063E0C;

// NON_MATCHING: registers and scheduling (66 lines)
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/end", func_800630D0);
#else
extern s16 D_800A2BDC;
extern char D_800A2BE0[];
extern char D_8007B4AC[], D_8007B4C0[];
extern u8 D_800A2A40[];
extern void func_800619C8(void);
extern void func_800627B8(void);
extern void func_80062A78(void);

void func_800630D0(void) {
    s16 on;
    SVECTOR rot;
    SVECTOR pos = { 0, 0, 0x780, 0 };
    SVECTOR v;
    SVECTOR selPos;
    s32 sound[6];
    s16 selAngle;
    Unk80063E0C *d;
    Anim *walk;
    s16 sel;
    s16 i;
    s16 n;
    s16 scale;
    s16 z;
    s16 moving;
    s16 r;
    s32 delta;
    s32 step;
    u32 *ot;

    d = (Unk80063E0C *)D_800A317C->vals;
    selAngle = 0;
    sel = -1;
    if (--d->unk320 < 0) {
        D_801F7D74 = NULL;
        D_800A317C->func = func_800619C8;
        return;
    }
    func_800545BC(0xA0, 0x40, d->unk320 / 90, 0x800, 0x400, D_800A2A3C, D_800A2A40);
    D_801F7D74 = D_800A317C;
    if (D_800A343C[0] & 0x800) {
        if (d->unk2E0 == 1) {
            d->unk2E0 = 0;
            i = 25;
            do {
                d->unk292[i] = 0;
            } while (i-- != 0);
            D_801F7D74 = NULL;
        } else if (d->unk2E0 == 2) {
            D_801F7D74 = NULL;
            D_800A317C->func = func_800619C8;
            return;
        } else {
            d->unk2E8 = -0x12C0;
            d->unk2E0 = 2;
            func_80024DA8((Anim *)&d->anim0, 4, func_80024D64(4), 0xF6, 8);
            if (d->unk2DE != 0) {
                d->unk2C6[d->unk2DE] = '\0';
                func_80060C3C((Unk80060C3C_Table *)&D_800A350C->players[D_800A350C->unk1780].unk20, d->unk4, d->unk2C6);
            } else {
                func_80060C3C((Unk80060C3C_Table *)&D_800A350C->players[D_800A350C->unk1780].unk20, d->unk4, D_800A2BE0);
            }
            sound[0] = 0x28;
            sound[1] = 0x3FFF;
            sound[2] = 0;
            sound[3] = 0x400;
            sound[4] = 0;
            sound[5] = 1;
            sound[3] = D_801C1EF6 + 0x400;
            func_8004FB78(sound);
        }
    }
    if (d->unk2E0 == 1) {
        func_80053864(0xA0, 0x78, D_8007B4AC, 0x753, 0x708, D_800A2A30, D_800A2A3C);
        if (d->unk2E6-- < 0) {
            d->unk2E0 = 0;
            func_80024DA8((Anim *)&d->anim0, 0x16, 0, 0, 8);
            func_80024DA8((Anim *)&d->anim0, 0x26, 0, 0, 8);
        }
    } else if (d->unk2E0 == 2) {
        d->unk2E2 += 0x20;
        if (d->unk2E2 > 0x12C0) {
            D_801F7D74 = NULL;
            D_800A317C->func = func_800619C8;
        }
    } else {
        func_80053864(0xA0, 0x1E, D_8007B4C0, 0x753, 0x400, D_800A2A30, D_800A2A3C);
    }
    func_80024EF0((Anim *)&d->anim0);
    rot.vx = 0;
    rot.vz = 0;
    walk = (Anim *)&d->anim1;
    moving = 0;
    if (D_800A32AC[0] & 0x8000) {
        moving = -1;
        if (d->unk25C < 6) {
            d->unk25C = 6;
        } else {
            d->unk25C = func_800437C8(d->unk25C, 0x20, 4);
        }
        func_80024EF0(walk);
        func_80024EF0((Anim *)&d->anim2);
        d->unk258 += d->unk25C;
        d->unk25A = func_80043814(d->unk25A, 0xD90, 0x80);
        func_80024EA0(walk, 7, 0, 0xF6, 8);
    } else if (D_800A32AC[0] & 0x2000) {
        moving = -1;
        if (d->unk25C < -5) {
            d->unk25C = func_800437C8(d->unk25C, -0x20, 4);
        } else {
            d->unk25C = -6;
        }
        d->unk258 += d->unk25C;
        func_80024EF0(walk);
        func_80024EF0((Anim *)&d->anim2);
        d->unk25A = func_80043814(d->unk25A, 0x270, 0x80);
        func_80024EA0(walk, 7, 0, 0xF6, 8);
    } else {
        d->unk25C = func_800437C8(d->unk25C, 0, 8);
        d->unk258 += d->unk25C;
        d->unk25A = func_80043814(d->unk25A, -0x80, 0x80);
        func_80024EA0(walk, 8, 0, 0, 8);
        func_80024EF0(walk);
    }
    if (moving) {
        u16 frame = ((u16 *)D_800A353C[walk->id].p)[10];

        if (D_800A2BDC == 0) {
            if (frame < walk->time) {
                sound[0] = 0x21;
                sound[1] = 0x800;
                sound[2] = -0x400;
                sound[3] = 0x400;
                sound[4] = 0;
                sound[5] = 0;
                func_8004FB78(sound);
                D_800A2BDC = 1;
            }
        } else if (D_800A2BDC == 1) {
            if (walk->time < frame) {
                sound[0] = 0x21;
                sound[1] = 0x800;
                sound[2] = 0x400;
                sound[3] = 0x400;
                sound[4] = 0;
                sound[5] = 0;
                func_8004FB78(sound);
                D_800A2BDC = 0;
            }
        }
    }
    d->unk2 = func_800437C8(d->unk2, 0x800, 0x40);
    delta = (s32)((d->unk0 - d->unk258 - d->unk2DE * 50) << 20) >> 20;
    if (delta != 0) {
        step = delta >> 3;
        if (step == 0) {
            step = delta < 0 ? -1 : 0;
            if (delta >= 2) {
                step = 1;
            }
        }
        d->unk0 -= step;
    }
    func_80062F8C(d->unk0, d->unk2);
    D_800A3344 = RotTransPers(&D_800A2F04, (s32 *)&v, &D_800A2EFC, &D_800A3394);
    func_800627B8();
    func_80062A78();
    pos.vy = 0;
    pos.vz = d->unk2E2;
    scale = 0x1000;
    if (d->unk2E2 > 0x10C0) {
        scale = 0x1000 - (d->unk2E2 - 0x10C0) * 8;
        if (scale > 0x1000) {
            scale = 0x1000;
        }
    }
    i = 25;
    do {
        if (d->unk292[i] == 0) {
            rot.vy = -i * 0x9D;
            func_80043E14(&rot, &pos, &D_800A2F04, &v);
            z = func_80061A58(&v);
            if (z < 0x800) {
                z = 0x800;
            }
            z = (z * scale) >> 12;
            if (d->unk2E0 == 0) {
                ((Anim *)&d->anim0)->time = d->unk2EA[i];
            }
            delta = (s32)((rot.vy - d->unk258 + 0x800) << 20) >> 20;
            if (delta < 0) {
                delta = -delta;
            }
            if (delta < 0x4E) {
                d->unk2AC[i] = 0xFF;
                sel = i;
                selAngle = rot.vy;
                selPos.vx = v.vx;
                selPos.vy = v.vy;
                selPos.vz = v.vz;
            }
            func_80024B28((Obj80024D00 *)&d->anim0, i % D_800A324C);
            r = func_8002501C(&v, &rot, z, 0, (Anim *)&d->anim0);
            if (D_800A326C >= 9 && r >= 8) {
                ot = &D_800A32E4[D_800A326C];
                if (ot >= D_800A32E4 && ot < &D_800A32E4[0x9FF]) {
                    AddPrims(ot, D_800A2FAC + 0x14, D_800A2FAC);
                }
                on = sel == i;
                func_800620A8(&v, i + 0x41, d->unk25E[i], D_800A3344, -on);
            }
            if (d->unk2AC[i] != 0) {
                d->unk2EA[i] = func_800437C8(d->unk2EA[i], func_80061A30(((Anim *)&d->anim0)->id) / 2, 0x300);
                if (d->unk2EA[i] == func_80061A30(((Anim *)&d->anim0)->id) / 2) {
                    d->unk2AC[i] = 0;
                }
            } else {
                d->unk2EA[i] = func_800437C8(d->unk2EA[i], 0, 0x200);
            }
        }
    } while (i-- != 0);
    if ((D_800A343C[0] & 0x40) && d->unk2E0 != 2) {
        d->unk2E0 = 0;
        if (sel != -1 && d->unk2DE != 8) {
            d->unk2C6[d->unk2DE] = sel + 'A';
            d->unk2CE[d->unk2DE] = selAngle;
            d->unk292[sel] = 0xFF;
            d->unk2AC[sel] = 0;
            d->unk2EA[sel] = 0;
            d->unk218[d->unk2DE].unk2 = selAngle + 0x800;
            d->unk218[d->unk2DE].unk0 = -0x780;
            func_80061C90(sel, 0);
            d->unk2DE++;
            sound[0] = 6;
            sound[1] = 0x3FFF;
            sound[2] = 0x400;
            sound[3] = 0x400;
            sound[4] = 0;
            sound[5] = 0;
            func_8004FB78(sound);
        }
    }
    if ((D_800A343C[0] & 0x20) || (D_800A343C[0] & 0x10)) {
        if (d->unk2DE != 0) {
            n = --d->unk2DE;
            func_80061FF4(d->unk2C6[n], d->unk218[n].unk0, d->unk218[n].unk2);
            sound[0] = (s16)func_8001E9DC(3) + 0x29;
            sound[1] = 0x3FFF;
            sound[2] = 0x400;
            sound[3] = (s16)func_8001E9DC(0xC0) + 0x3A0;
            sound[4] = 0;
            sound[5] = 0;
            func_8004FB78(sound);
        }
    }
}
#endif

INCLUDE_SDATA("asm/dh1/nonmatchings/end", D_800A2BD4);

INCLUDE_SDATA("asm/dh1/nonmatchings/end", D_800A2BDC);

INCLUDE_SDATA("asm/dh1/nonmatchings/end", D_800A2BE0);

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
} Unk80063C60;

extern SVECTOR D_800A2F04;

void func_80063C60(void) {
    Unk80063C60 *p = (Unk80063C60 *)D_800A317C->vals;
    SVECTOR v;
    SVECTOR rot;

    v.vz = p->unk0;
    v.vy = 0;
    v.vx = 0;
    rot.vy = p->unk2;
    rot.vx = 0;
    rot.vz = 0;
    func_80043E14(&rot, &v, &D_800A2F04, (SVECTOR *)&D_800A3554);
    SetRotMatrix(&D_801C0B64);
    SetTransMatrix(&D_801C0B64);
    p->unk0 += p->unk4;
    p->unk2 += p->unk6;
    if (p->unkC-- < 0) {
        p->unkC = func_8001E9DC(0x20);
        p->unkA = func_8001E9DC(0x80) - 0x40;
        p->unk8 = func_8001E9DC(0xC4E);
    }
    p->unk6 = func_800437C8(p->unk6, p->unkA, 1);
    if (p->unk0 < p->unk8) {
        p->unk4 = func_800437C8(p->unk4, 0x40, 2);
    } else {
        p->unk4 = func_800437C8(p->unk4, -0x40, 2);
    }
}

void func_80063D8C(void) {
    Unk80063C60 *p = (Unk80063C60 *)D_800A317C->vals;

    p->unk0 = 0;
    p->unk8 = 0x500;
    p->unk4 = 0;
    p->unk6 = 0x20;
    p->unkC = func_8001E9DC(0x20);
    D_800A317C->func = func_80063C60;
}

extern s16 D_800A3556;

void func_80063DEC(void) {
    D_800A3554 = 0;
    D_800A3556 = 0;
    D_800A3558 = 0;
}

extern void func_800630D0(void);

void func_80063E0C(void) {
    Unk80063E0C *d = (Unk80063E0C *)D_800A317C->vals;
    s16 i;
    s16 found;

    *(s16 *)((u8 *)d + 0x320) = 3600;
    D_801F7D74 = D_800A317C;
    func_80021264(func_80063D8C, 3, 0xE);
    func_80024D00((Obj80024D00 *)&d->anim0);
    func_80024B28((Obj80024D00 *)&d->anim0, 1);
    func_80024DA8(&d->anim0, 0x16, 0, 0, 8);
    func_80024DA8(&d->anim0, 0x26, 0, 0, 8);
    i = 7;
    do {
        func_80024D00((Obj80024D00 *)&d->anims[i]);
        func_80024B28((Obj80024D00 *)&d->anims[i], 1);
        func_80024DA8(&d->anims[i], 0x16, 0, 0xF6, 8);
        func_80024DA8(&d->anim0, 0x26, 0, 0, 8);
    } while (i--);
    func_80024D00((Obj80024D00 *)&d->anim1);
    func_80024B28((Obj80024D00 *)&d->anim1, 0);
    func_80024DA8(&d->anim1, 4, func_80024D64(4), 0xF6, 8);
    d->unk25A = -0x80;
    d->unk0 = 0x800;
    d->unk258 = 0x800;
    d->unk2E8 = -0xA8C;
    d->unk31E = 0x5D0;
    d->unk4 = D_801D2068.unk0[0];
    d->unk2DE = 0;
    d->unk2E2 = 0x780;
    d->unk25C = 0;
    d->unk2E0 = 1;
    d->unk2E4 = 26;
    d->unk2E6 = 60;
    found = func_80060C3C((Unk80060C3C_Table *)((u8 *)&D_800A350C->players[D_800A350C->unk1780] + 0x20), d->unk4, NULL);
    if (found) {
        i = 25;
        do {
            d->unk292[i] = 0xFF;
            d->unk2EA[i] = 0;
            d->unk2AC[i] = 0;
            func_80061C90(i, i * 3);
        } while (i--);
        func_800630D0();
        D_800A317C->func = func_800630D0;
    } else {
        func_800619C8();
        D_800A317C->func = func_800619C8;
    }
}

typedef struct {
    s16 x, y, z;
    u8 pad6[2];
    s16 unk8, unkA, unkC;
    u8 padE[2];
    s16 unk10, unk12, unk14;
    u8 pad16[2];
    s16 unk18, unk1A, unk1C;
    u8 pad1E[0xA];
    s16 unk28;
    u8 pad2A[2];
    s16 unk2C;
    u8 pad2E[2];
    s16 unk30;
    u8 pad32[0x1A];
    s16 unk4C, unk4E, unk50;
    u8 pad52[0x10];
    s16 unk62;
    Anim anim;
    u8 pad84[0x10];
    s16 unk94, unk96, unk98;
    u8 pad9A[2];
    s16 unk9C, unk9E, unkA0;
    u8 padA2[2];
    s16 unkA4, unkA6, unkA8;
    u8 padAA[2];
    s32 unkAC, unkB0, unkB4;
    u8 padB8[6];
    s16 unkBE, unkC0;
    u8 padC2[6];
    s16 unkC8;
    u8 padCA;
    u8 unkCB;
    u8 padCC[6];
    s16 unkD2;
    u8 padD4[2];
    s16 unkD6;
    u8 padD8[6];
    s16 unkDE, unkE0;
    u8 padE2[6];
    s16 unkE8, unkEA, unkEC;
    u8 padEE[2];
    s16 unkF0, unkF2, unkF4;
    u8 padF6[2];
    s16 unkF8[3];
    s16 unkFE;
    s16 unk100;
    s16 unk102;
    s16 unk104, unk106, unk108, unk10A, unk10C;
    u8 pad10E[2];
    s16 unk110, unk112;
    u8 pad114[2];
    s16 unk116, unk118, unk11A;
    u8 pad11C[8];
    void *parent;
    s16 radius, angle, unk12C;
    s16 unk12E;
    s16 unk130, unk132;
    u8 pad134[0x24];
    s16 unk158, unk15A, unk15C, unk15E;
    u8 pad160[4];
} Unk80065B74;

// NON_MATCHING: registers and scheduling; the angle check and the label size sign-extend in different places
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/end", func_80064088);
#else
typedef struct {
    u8 pad0[0xE];
    s16 wait;
    s16 mode;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 count;
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    u8 path[1];
} Unk80064088_Route;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u8 pad6[2];
    s16 unk8;
    s16 unkA;
    s16 unkC;
    u8 padE[2];
    SVECTOR rot;
    u8 pad18[0xA];
    s16 unk22;
    u8 pad24[0x18];
    s16 unk3C;
    u8 pad3E[2];
    s16 unk40;
    u8 pad42[2];
    s16 unk44;
    u8 pad46[6];
    s16 unk4C;
    s16 unk4E;
    s16 unk50;
    u8 pad52[0x12];
    Anim anim;
    u8 pad84[0x3A];
    s16 unkBE;
    u8 padC0[0x14];
    s16 unkD4;
    s16 unkD6;
    s16 unkD8;
    s16 unkDA;
    s16 unkDC;
    u8 padDE[4];
    s16 unkE2;
    u8 padE4[2];
    s16 unkE6;
    s16 unkE8;
    s16 unkEA;
    u8 padEC[6];
    s16 unkF2;
    u8 padF4[0x10];
    s16 unk104;
    u8 pad106[4];
    s16 unk10A;
    s16 unk10C;
    s16 unk10E;
    u8 pad110[4];
    Unk80064088_Route route;
} Unk80064088;

extern s16 D_800A2A22;
extern s32 D_800A2EFC;
extern s32 D_800A3394;
extern s32 D_800A326C;
extern s16 D_800A3104;
extern s16 D_800A328C;
extern SVECTOR D_800A34B4;
extern u8 D_800A2A3C[];
extern u8 D_800A2A40[];
extern s16 D_800A61B0[];
extern struct Task *volatile D_801F7D58;
extern s32 RotTransPers(SVECTOR *v, s32 *sxy, s32 *p, s32 *flag);
extern void func_80053864(s32 x, s32 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);
extern s32 func_8004FB78(s32 *params);
extern void func_80049820(u32);
extern void func_80039858();
extern s16 func_80043C60(s16 exclude);
extern s16 func_80043770(s16 x, s16 z);
extern void func_80065F10(Unk80065B74 *leader, s16 circle);

void func_80064088(void) {
    Unk80064088 *obj = (Unk80064088 *)D_800A317C->vals;
    Unk80056ADC *path = D_801F7D70->unk1C;
    Unk8002A35C pos;
    VECTOR unused;
    SVECTOR d;
    s32 sound[6];
    s16 sxy[2];
    s32 z;
    s16 tmp;
    Unk80064088_Route *route;
    Unk8002A35C *target;
    Unk80043CC4 *node;
    s16 dist;
    s16 circle;
    s32 step;
    s32 lim;
    s32 diff;
    s16 next;
    s16 speed;

    func_8003E384((Unk80045164 *)obj);
    step = 0;
    D_800A61B0[9] = -1;
    route = &obj->route;
    if (D_801F7D50.unk0 == NULL) {
        target = (Unk8002A35C *)D_801F7D44->vals;
    } else {
        target = (Unk8002A35C *)D_801F7D50.unk0->vals;
    }
    func_8002A270((Unk8002A35C *)obj, 4);
    dist = 0;
    if (route->wait != 0) {
        route->wait--;
    } else if (route->unk18 != route->unk1E) {
        route->unk18 = route->unk1E;
    }
    switch (route->mode) {
    case 0:
        tmp = func_80056B8C((Unk8002A35C *)obj, obj->unk10C);
        if (tmp != -1) {
            obj->unkEA = (s16)func_8001E9DC(20) + 40;
            obj->unk10E = 10;
            route->mode = 3;
            route->unk12 = 5;
            obj->unk22 = func_80028B04((Unk8002A35C *)&path->pos[tmp], (Unk8002A35C *)obj) & 0xFFF;
        } else {
            dist = func_80043B6C(&pos, obj);
            obj->unk22 = func_80028B04(&pos, (Unk8002A35C *)obj) & 0xFFF;
        }
        break;
    case 1:
        d.vx = obj->x - target->x;
        d.vy = obj->y - target->y;
        d.vz = obj->z - target->z;
        dist = func_80043B0C(&d);
        pos.x = target->x + (d.vx << 10) / dist;
        pos.y = target->y + (d.vy << 10) / dist;
        pos.z = target->z + (d.vz << 10) / dist;
        obj->unk22 = func_80028B04(&pos, (Unk8002A35C *)obj) & 0xFFF;
        break;
    case 2:
        pos.x = target->x;
        pos.y = target->y;
        pos.z = target->z;
        obj->unk22 = func_80028B04(&pos, (Unk8002A35C *)obj) & 0xFFF;
        break;
    case 3:
        route->unk12 = 5;
        obj->unkE2 = 0;
        if (obj->rot.vy == obj->unk22) {
            route->mode = 0;
        }
        break;
    default:
        dist = 0x1000;
        obj->unkDA = 999;
        obj->unkEA = 0;
        break;
    }
    node = &D_800A3084[obj->unkD8];
    circle = 0;
    if (node->unk18 != 0 && node->unk16 == 0) {
        circle = -(route->mode != 2);
    }
    func_80065F10((Unk80065B74 *)obj, circle);
    obj->rot.vy = func_80043814(obj->rot.vy, obj->unk22, 0x80) & 0xFFF;
    if (route->mode != 2) {
        if ((dist > 0x600 && obj->unkEA == 0) || (obj->unkDA > 90 && obj->unkEA == 0)) {
            obj->unkEA = (s16)func_8001E9DC(20) + 50;
            obj->unkD4 = 0;
            obj->unkDA = 0;
            obj->unkE8++;
            obj->unkD6 = func_80039458((Unk80045164 *)obj);
            obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
        }
        if (route->unk16 >> 1 >= route->unk12) {
            route->unk12 = 0;
        }
        if (obj->rot.vy == obj->unk22 && route->unk12 == 0) {
            if (obj->unkEA != 0) {
                obj->unkEA--;
            }
            speed = 0xA4;
            if (route->unk18 == 5) {
                speed = 0x100;
            }
            obj->anim.unk6 = speed;
            obj->unk4C = 0;
            obj->unk4E = 0;
            obj->unk50 = func_80031C58(&obj->anim);
            func_80039518((Unk80045EF4 *)obj);
            obj->x += obj->unk3C;
            obj->y += obj->unk40;
            obj->z += obj->unk44;
            obj->unk8 = obj->x;
            obj->unkA = obj->y;
            obj->unkC = obj->z;
            func_80024EF0(&obj->anim);
            step = func_800296F8(obj->anim.unk6 * 4, 1, (dist << 12) / 1536);
            if (step < 0) {
                step = 0;
            }
            obj->unkD4 += step;
        }
        if (obj->unkD4 >= 0x1000) {
            node = &D_800A3084[obj->unkD8];
            if (node->unk18 != 0 && node->unk16 == 0 && dist > 0x80) {
                obj->unkD4 -= step;
                obj->unkDA++;
            } else if (dist > 0x140) {
                obj->unkD4 = 0x1000;
                obj->unkDA++;
            } else {
                obj->unkD4 = 0;
                obj->unkDA = 0;
                obj->unkEA = (s16)func_8001E9DC(20) + 40;
                if (obj->unkD8 == obj->unkDC) {
                    switch (route->unk18) {
                    case 1:
                        obj->unkDC = func_80043C60(obj->unkD8);
                        break;
                    case 2:
                    case 5:
                        if (D_801F7D50.unk0 == NULL) {
                            obj->unkDC = func_80043C60(obj->unkD8);
                        } else {
                            obj->unkDC = func_80039458((Unk80045164 *)target);
                        }
                        break;
                    case 3:
                        if (++obj->unkE6 >= route->count) {
                            obj->unkE6 = 0;
                        }
                        obj->unkDC = route->path[obj->unkE6];
                        break;
                    }
                }
                obj->unkD6 = obj->unkD8;
                obj->unkD8 = func_80043770(obj->unkD8, obj->unkDC);
            }
        }
    }
    obj->unkE2--;
    if (D_801F7D50.unk0 == NULL) {
        obj->unkE2++;
    }
    if (obj->unkE2 < 0) {
        obj->unkE2 = (s16)func_8001E9DC(10) + 10;
        tmp = func_80028B04(target, (Unk8002A35C *)obj);
        diff = ((tmp - (obj->rot.vy + obj->unk104)) << 20) >> 20;
        tmp = diff;
        if (diff < 0) {
            diff = -diff;
        }
        if (diff < obj->unk10A) {
            if (func_80042DD0((Unk8002A35C *)obj, target, 0)) {
                switch (route->mode) {
                case 0:
                    route->mode = 1;
                    break;
                case 1:
                    lim = 0xC00;
                    if (route->unk18 == 5) {
                        lim = 0x800;
                    }
                    if (func_8002A35C(target, (Unk8002A35C *)obj) < lim) {
                        route->mode = 2;
                    }
                    break;
                case 2:
                    lim = 0x1000;
                    if (route->unk18 == 5) {
                        lim = 0xC00;
                    }
                    if (func_8002A35C(target, (Unk8002A35C *)obj) > lim) {
                        route->mode = 1;
                    } else if (route->unk16 == 0) {
                        D_800A317C->saved = D_800A317C->func;
                        D_800A317C->func = func_80044E9C;
                        return;
                    }
                    break;
                }
            } else if (route->mode != 0) {
                switch (route->unk18) {
                case 1:
                    obj->unkD4 = 0;
                    obj->unkEA = (s16)func_8001E9DC(20) + 40;
                    obj->unkDA = 0;
                    obj->unkD6 = func_80039458((Unk80045164 *)obj);
                    obj->unkDC = func_80043C60(obj->unkD6);
                    obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
                    route->mode = 0;
                    break;
                case 2:
                case 5:
                    obj->unkD4 = 0;
                    obj->unkEA = (s16)func_8001E9DC(20) + 40;
                    obj->unkDA = 0;
                    obj->unkD6 = func_80039458((Unk80045164 *)obj);
                    obj->unkDC = func_80039458((Unk80045164 *)target);
                    obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
                    route->mode = 0;
                    break;
                case 3:
                    obj->unkD4 = 0;
                    obj->unkEA = (s16)func_8001E9DC(20) + 40;
                    obj->unkDA = 0;
                    obj->unkD6 = func_80039458((Unk80045164 *)obj);
                    next = route->path[(s16)func_8001E9DC(route->count)];
                    obj->unkDC = next;
                    obj->unkD8 = func_80043770(obj->unkD6, next);
                    route->mode = 0;
                    break;
                }
            }
        }
    }
    func_80031200((Unk80031200 *)obj);
    if (route->mode == 2 || route->unk16 == 0) {
        func_8003146C((Unk8003146C *)obj);
    } else {
        func_80031500((Unk80031500 *)obj);
    }
    obj->y = func_80023E80(obj, (s32 *)&tmp, (s32 *)&tmp);
    func_80031320((Unk80045164 *)obj);
    LoadAverageShort12((SVECTOR *)obj, &D_800A3194, 0x1000, -0x1000, &D_800A349C);
    ApplyMatrix(&D_801C0B64, &D_800A349C, &D_801C1EC4);
    RotMatrix(&obj->rot, &D_801FB868);
    SetRotMatrix(&D_801FB868);
    func_80070C9C(&D_801FB868, &D_801C1EC4);
    SetTransMatrix(&D_801FB868);
    D_800A34B4.vx = 0;
    D_800A34B4.vy = -0x600;
    D_800A34B4.vz = 0;
    z = RotTransPers(&D_800A34B4, (s32 *)sxy, &D_800A2EFC, &D_800A3394) >> 1;
    D_800A326C = z;
    if (z > 8 && z < D_800A2A22 + 0x200) {
        D_800A3104 = D_800A326C;
        func_80053864(sxy[0], sxy[1], "BOSS", (s16)func_800296F8(0xC00, 0x600, z * 4),
                      func_800296F8(0x600, 0x300, D_800A326C * 4), D_800A2A3C, D_800A2A40);
    }
    route->unk12 = 0;
    if (route->unk14 != 0) {
        switch (route->unk20) {
        case 0:
        case 2:
        case 3:
            break;
        case 1:
            route->wait = route->unk1C;
            route->unk18 = route->unk20;
            break;
        case 5:
            route->mode = 1;
            route->wait = route->unk1C;
            route->unk18 = route->unk20;
            break;
        case 4:
            D_800A61B0[8] = -1;
            break;
        case 6:
            D_800A61B0[7] = -1;
            break;
        }
        route->unk14--;
    }
    if (route->unk16 == 0 && obj->unkBE > 0) {
        obj->unkF2 -= obj->unkBE;
        if (obj->unkF2 <= 0) {
            sound[0] = 0x37;
            sound[1] = 0x3FFF;
            sound[2] = 0;
            sound[3] = 0x400;
            sound[4] = 0;
            sound[5] = 1;
            sound[3] = D_801C1EF6 + 0x400;
            func_8004FB78(sound);
            func_80049820(100000);
            D_800A328C = 0;
            D_800A317C->func = func_80039858;
            D_801F7D58 = NULL;
            D_800A61B0[2] = -1;
        }
    }
    obj->unkBE = 0;
}
#endif

#ifndef NON_MATCHING
INCLUDE_RODATA("asm/dh1/nonmatchings/end", jtbl_8007B4D0);
#endif

INCLUDE_SDATA("asm/dh1/nonmatchings/end", D_800A2BE8);

// NON_MATCHING: the unkDC store is shared between switch cases in the original; registers and scheduling, about 95 lines
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/end", func_80064D80);
#else
typedef struct {
    u16 unk0;
    s16 unk2;
    s16 unk4;
    u8 pad6[8];
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    u8 path[2];
} Unk80064D80_Sub;

typedef struct {
    u8 pad0[0x28];
    s16 unk28;
    u8 pad2A[0x82];
    s32 unkAC;
    u8 padB0[4];
    s32 unkB4;
    u8 padB8[0x1E];
    s16 unkD6;
    s16 unkD8;
    u8 padDA[2];
    s16 unkDC;
    u8 padDE[4];
    s16 unkE2;
    s16 unkE4;
    u8 padE6[0x2E];
    Unk80064D80_Sub sub;
} Unk80064D80;

extern u8 *D_800A32EC;
extern s16 D_800A328C;
extern s16 func_80043C60(s16 exclude);
extern s16 func_80043770(s16 x, s16 z);
extern s16 func_80039458(Unk80045164 *obj);
extern void func_80065B74(Unk80065B74 *parent, s16 anim, s16 f2, s16 f4, s16 f102);
extern void func_80065F10(Unk80065B74 *leader, s16 circle);
extern void func_80064088(void);

void func_80064D80(void) {
    SVECTOR sv;
    Unk80064D80 *obj = (Unk80064D80 *)D_800A317C->vals;
    Unk80064D80_Sub *sub = &obj->sub;
    struct Task *target;
    Unk80045164 *tv;
    u8 *src;
    s16 anim, f2, f4;
    s16 n, cnt, i;

    anim = 10;
    f2 = 4;
    f4 = 1;
    target = D_801F7D50.unk0;
    if (target == NULL) {
        target = D_801F7D44;
    }
    tv = (Unk80045164 *)target->vals;
    switch (obj->unk28) {
    case 6:
        sub->unk18 = 1;
        sub->unk1C = 0;
        sub->unk1E = 1;
        sub->unk20 = 0;
        obj->unkDC = func_80043C60(obj->unkD6);
        break;
    case 12:
        anim = 11;
        f2 = 6;
        sub->unk18 = 2;
        sub->unk1C = 600;
        sub->unk1E = 2;
        sub->unk20 = 1;
        f4 = 3;
        if (D_801F7D50.unk0 == NULL) {
            obj->unkDC = func_80043C60(obj->unkD6);
        } else {
            obj->unkDC = func_80039458(tv);
        }
        break;
    case 15:
        anim = 13;
        f2 = 6;
        sub->unk18 = 1;
        sub->unk1C = 600;
        sub->unk1E = 1;
        sub->unk20 = 5;
        f4 = 2;
        obj->unkDC = func_80043C60(obj->unkD6);
        break;
    case 16:
        n = sub->unk0 * 2;
        cnt = sub->unk0 * 2 + 1;
        sub->unk1A = ((s32 *)D_800A32EC)[cnt];
        src = D_800A32EC + ((s32 *)D_800A32EC)[n];
        for (i = 0; i < ((s32 *)D_800A32EC)[cnt]; i++) {
            sub->path[i] = *src++;
        }
        anim = 13;
        f4 = 4;
        sub->unk18 = 3;
        sub->unk1C = 900;
        sub->unk1E = 3;
        sub->unk20 = 4;
        obj->unkD6 = sub->path[0];
        obj->unkDC = sub->path[1];
        f2 = 6;
        break;
    case 17:
        anim = 15;
        f4 = 2;
        sub->unk18 = 1;
        sub->unk1C = 600;
        sub->unk1E = 2;
        sub->unk20 = 6;
        f2 = 10;
        obj->unkDC = func_80043C60(obj->unkD6);
        break;
    }
    func_80065B74((Unk80065B74 *)obj, anim, f2, f4, 0);
    sub->unk16 = 5;
    sub->unk14 = 0;
    sub->unk10 = 0;
    sub->unk12 = 0;
    sub->unkE = 0;
    sub->unk2 = 0;
    sub->unk4 = 30;
    obj->unkAC = 140;
    obj->unkB4 = 140;
    obj->unkE2 = func_8001E9DC(20) + 20;
    obj->unkE4 = 0;
    obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
    D_800A328C = -1;
    func_80065F10((Unk80065B74 *)obj, 0);
    D_800A317C->func = func_80064088;
}
#endif

#ifndef NON_MATCHING
INCLUDE_RODATA("asm/dh1/nonmatchings/end", jtbl_8007B4F0);
#endif

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007B520);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007B52C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007B538);

typedef struct {
    u8 pad0[0x16];
    s16 unk16;
    u8 pad18[6];
    s16 unk1E;
} Unk80065094_Sub;

typedef struct {
    u8 pad0[0x114];
    Unk80065094_Sub sub;
} Unk80065094_Obj;

typedef struct {
    u8 pad0[0x16];
    s16 count;
} Unk80065094_Owner;

extern Unk80065094_Obj *D_801D20CC[];

void func_80065094(Unk80065094_Owner *owner, Unk80065094_Obj *obj) {
    Unk80065094_Sub *sub = &obj->sub;
    s16 i = 4;
    s16 n;

    while (1) {
        if (D_801D20CC[i] == NULL) {
            sub->unk1E = 0;
            sub->unk16 = i * 0x333;
            D_801D20CC[i] = obj;
            owner->count++;
            return;
        }
        n = i--;
        if (n == 0) break;
    }
}

typedef struct {
    u8 pad0[0x10];
    s16 state;
    s16 unk12;
} Unk80065110_LeaderSub;

typedef struct {
    s16 x, y, z;
    u8 pad6[0xD2];
    s16 unkD8;
    u8 padDA[0x3A];
    Unk80065110_LeaderSub sub;
} Unk80065110_Leader;

typedef struct {
    s16 unk0;
    s16 state;
    s16 unk4;
    s16 unk6;
    u8 pad8[2];
    s16 unkA;
    s16 unkC;
    u8 padE[2];
    Unk80065110_Leader *leader;
    s16 radius;
    s16 angle;
    u8 pad18[2];
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
} Unk80065110_Sub;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 pad6[2];
    s16 unk8;
    s16 unkA;
    s16 unkC;
    u8 padE[4];
    s16 unk12;
    u8 pad14[0xE];
    s16 unk22;
    u8 pad24[4];
    s16 unk28;
    u8 pad2A[0x12];
    s16 unk3C;
    u8 pad3E[2];
    s16 unk40;
    u8 pad42[2];
    s16 unk44;
    u8 pad46[6];
    s16 unk4C;
    s16 unk4E;
    s16 unk50;
    u8 pad52[0x12];
    Anim anim;
    u8 pad84[0x3A];
    s16 unkBE;
    u8 padC0[0x14];
    s16 unkD4;
    s16 unkD6;
    s16 unkD8;
    s16 unkDA;
    s16 unkDC;
    u8 padDE[4];
    s16 unkE2;
    s16 unkE4;
    u8 padE6[4];
    s16 unkEA;
    u8 padEC[6];
    s16 unkF2;
    s16 unkF4;
    u8 padF6[0x1E];
    Unk80065110_Sub sub;
    u8 pad134[0x24];
    s16 unk158;
} Unk80065110;

extern struct Task *volatile D_801F7D58;
extern s16 D_800A61B0[];
extern const s16 D_8007C550[];
extern void func_80044E9C(void);

void func_80065110(void) {
    Unk80065110 *obj = (Unk80065110 *)D_800A317C->vals;
    Unk80065110_Leader *leader = obj->sub.leader;
    Unk80065110_Sub *sub = &obj->sub;
    Unk80065110_LeaderSub *lsub;
    Unk80043CC4 *node;
    SVECTOR unused;
    SVECTOR at;
    Unk8002A35C pos;
    s32 tmp;
    s32 dist;
    s16 step;
    s16 a;

    func_8003E384((Unk80045164 *)obj);
    func_8002A270((Unk8002A35C *)obj, 4);
    if (D_801F7D58 == NULL) {
        obj->unkDC = func_80043C60(-1);
        obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
        obj->unkE2 = func_8001E9DC(20) + 20;
        obj->unkE4 = 0;
        obj->unk28 = 7;
        obj->sub.unk0 = 0;
        obj->sub.state = 0;
        obj->sub.unk4 = 0;
        D_800A317C->func = func_80046030;
        obj->unk2 = func_80023E80(obj, &tmp, &tmp);
        func_80031200((Unk80031200 *)obj);
        func_8003146C((Unk8003146C *)obj);
        obj->unk2 = func_80023E80(obj, &tmp, &tmp);
        func_80031320((Unk80045164 *)obj);
        func_80024DA8(&obj->anim, D_8007C560[obj->unkF4], -1, 0x52, 4);
        return;
    }
    lsub = &leader->sub;
    switch (obj->sub.state) {
    case 0:
        obj->unk12 = func_80043814(obj->unk12, obj->sub.angle, 0x50) & 0xFFF;
        if (leader->sub.unk12 == 0 && leader->sub.state != 2) {
            func_80024DA8(&obj->anim, D_8007C560[obj->unkF4], 0, 0x52, 8);
            obj->sub.state = 1;
        } else if (sub->unk1A != 0 && lsub->state == 2) {
            func_80024DA8(&obj->anim, D_8007C560[obj->unkF4], 0, 0x52, 8);
            sub->state = 1;
        }
        func_80024EF0(&obj->anim);
        break;
    case 1:
        pos.x = leader->x + ((D_800854C0[obj->sub.angle & 0xFFF] * obj->sub.radius) >> 12);
        pos.y = leader->y;
        pos.z = leader->z + ((D_800854C0[(obj->sub.angle + 0x400) & 0xFFF] * obj->sub.radius) >> 12);
        dist = func_8002A35C((Unk8002A35C *)obj, &pos);
        a = func_80028B04(&pos, (Unk8002A35C *)obj) & 0xFFF;
        obj->unk22 = a;
        obj->unk12 = func_80043814(obj->unk12, a, 0xA0) & 0xFFF;
        if (obj->sub.radius + 0x200 < dist) {
            obj->unkD6 = func_80039458((Unk80045164 *)obj);
            obj->unkDC = leader->unkD8;
            obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
            obj->unkD4 = 0;
            obj->unkEA = func_8001E9DC(20) + 50;
            obj->unkDA = 0;
            obj->sub.unk4 = func_8001E9DC(20) + 90;
            obj->sub.unk1C = -1;
            obj->sub.state = 2;
            obj->sub.unkA = 0;
        }
        obj->anim.unk6 = func_800296F8(0x84, 0x108, dist * 4);
        if (obj->anim.unk6 > 300) {
            obj->anim.unk6 = 300;
        }
        obj->unk4C = 0;
        obj->unk4E = 0;
        obj->unk50 = func_80031C58(&obj->anim);
        func_80039518((Unk80045EF4 *)obj);
        obj->unk0 += obj->unk3C;
        obj->unk2 += obj->unk40;
        obj->unk4 += obj->unk44;
        obj->unk8 = obj->unk0;
        obj->unkA = obj->unk2;
        obj->unkC = obj->unk4;
        func_80024EF0(&obj->anim);
        if (leader->sub.state == 2) {
            if (obj->sub.unk1A != 0) {
                if (dist < 0x200) {
                    D_800A317C->saved = D_800A317C->func;
                    D_800A317C->func = func_80044E9C;
                    return;
                }
            } else {
                func_80024DA8(&obj->anim, D_8007C550[obj->unkF4], 0, 0x52, 8);
                obj->sub.state = 0;
            }
        }
        break;
    case 2:
        pos.x = leader->x + ((D_800854C0[obj->sub.angle & 0xFFF] * obj->sub.radius) >> 12);
        pos.y = leader->y;
        pos.z = leader->z + ((D_800854C0[(obj->sub.angle + 0x400) & 0xFFF] * obj->sub.radius) >> 12);
        func_8004379C(obj->unkD8, &at);
        dist = func_8002A35C((Unk8002A35C *)obj, (Unk8002A35C *)&at);
        a = func_80028B04((Unk8002A35C *)&at, (Unk8002A35C *)obj) & 0xFFF;
        obj->unk22 = a;
        obj->unk12 = func_80043814(obj->unk12, a, 0xA0) & 0xFFF;
        leader->sub.unk12++;
        if (obj->unkEA != 0) {
            obj->unkEA--;
        }
        if ((dist > 0x600 && obj->unkEA == 0) || obj->unkDA > obj->sub.unk4) {
            obj->unkD6 = func_80039458((Unk80045164 *)obj);
            obj->unkDC = leader->unkD8;
            obj->unkD8 = func_80043770(obj->unkD6, func_80043CC4(obj->unkD8));
            obj->unkD4 = 0;
            obj->unkEA = func_8001E9DC(20) + 50;
            obj->unkDA = 0;
            sub->unk4 = func_8001E9DC(20) + 90;
            if (++sub->unkA >= 2) {
                func_80024DA8(&obj->anim, D_8007C550[obj->unkF4], 0, 0x52, 8);
                sub->state = 3;
                sub->unkC = func_8001E9DC(30) + 15;
            }
            break;
        }
        if (obj->unk12 == obj->unk22) {
            obj->anim.unk6 = func_800296F8(0x84, 0x108, dist * 4);
            if (obj->sub.unk6 < obj->anim.unk6) {
                obj->anim.unk6 = obj->sub.unk6;
            }
            obj->unk4C = 0;
            obj->unk4E = 0;
            obj->unk50 = func_80031C58(&obj->anim);
            func_80039518((Unk80045EF4 *)obj);
            obj->unk0 += obj->unk3C;
            obj->unk2 += obj->unk40;
            obj->unk4 += obj->unk44;
            obj->unk8 = obj->unk0;
            obj->unkA = obj->unk2;
            obj->unkC = obj->unk4;
            func_80024EF0(&obj->anim);
            step = func_800296F8(obj->anim.unk6 * 4, 1, (s16)((dist << 12) / 1536));
            if (step < 0) {
                step = 0;
            }
            obj->unkD4 += step;
        } else {
            step = 0;
        }
        if (func_8002A35C((Unk8002A35C *)obj, (Unk8002A35C *)leader) < 0x180) {
            sub->unk1C = 0;
            sub->state = 1;
            obj->unkDA = 0;
            sub->unk4 = func_8001E9DC(20) + 90;
            obj->unkEA = func_8001E9DC(20) + 50;
            if (sub->unk1E != 0) {
                func_80065094((Unk80065094_Owner *)lsub, (Unk80065094_Obj *)obj);
            }
        }
        if (obj->unkD4 >= 0x1000) {
            node = &D_800A3084[obj->unkD8];
            if (node->unk18 != 0 && node->unk16 == 0 && dist > 0x80) {
                obj->unkD4 -= step;
                obj->unkDA++;
            }
            if (dist > 0x140) {
                obj->unkD4 = 0x1000;
                obj->unkDA++;
            } else {
                obj->unkD4 = 0;
                obj->unkEA = func_8001E9DC(20) + 50;
                obj->unkDA = 0;
                sub->unk4 = func_8001E9DC(20) + 90;
                obj->unkDC = func_80039458((Unk80045164 *)leader);
                if (obj->unkD8 == obj->unkDC) {
                    sub->unk1C = 0;
                    sub->state = 1;
                    if (sub->unk1E != 0) {
                        func_80065094((Unk80065094_Owner *)lsub, (Unk80065094_Obj *)obj);
                    }
                }
                obj->unkD6 = obj->unkD8;
                obj->unkD8 = func_80043770(obj->unkD8, obj->unkDC);
            }
        }
        break;
    case 3:
        func_80024EF0(&obj->anim);
        if (--obj->sub.unkC == 0) {
            obj->sub.state = 2;
            obj->sub.unkA = 0;
            func_80024DA8(&obj->anim, D_8007C560[obj->unkF4], 0, 0x52, 8);
        }
        break;
    }
    obj->unk2 = func_80023E80(obj, &tmp, &tmp);
    func_80031200((Unk80031200 *)obj);
    func_8003146C((Unk8003146C *)obj);
    obj->unk2 = func_80023E80(obj, &tmp, &tmp);
    func_80031320((Unk80045164 *)obj);
    if (obj->unkBE != 0) {
        if (obj->unkBE < 0) {
            obj->unk158 = 200;
            obj->unkBE = 0;
            D_800A317C->saved = D_800A317C->func;
            D_800A317C->func = func_8003B850;
            return;
        }
        obj->unkF2 -= obj->unkBE;
        if (obj->unkF2 <= 0) {
            D_800A317C->func = func_80039858;
            D_800A61B0[2] = -1;
        }
        obj->unkBE = 0;
    }
}

extern void func_80065110(void);

void func_80065B74(Unk80065B74 *parent, s16 anim, s16 f2, s16 f4, s16 f102) {
    Unk80065B74 *obj;
    Unk8003BA6C_Task *t;
    s16 i = 4;
    s16 j;

    do {
        t = func_80021264(func_80065110, 1, 0x164);
        if (t == NULL) {
            return;
        }
        obj = (Unk80065B74 *)t->data;
        obj->unk28 = 10;
        obj->unk62 = func_8003D890((Unk80045164 *)obj);
        D_801D20CC[i] = (Unk80065094_Obj *)obj;
        obj->parent = parent;
        obj->radius = 0x180;
        obj->angle = i * 0x333;
        obj->unk12C = 0;
        obj->unk130 = 0;
        obj->unk132 = 0;
        obj->unk116 = 1;
        obj->unk118 = func_8001E9DC(20) + 90;
        obj->unk11A = func_8001E9DC(40) + 280;
        obj->x = parent->x + ((D_800854C0[obj->angle & 0xFFF] * obj->radius) >> 12);
        obj->y = parent->y;
        obj->z = parent->z + ((D_800854C0[(obj->angle + 0x400) & 0xFFF] * obj->radius) >> 12);
        obj->unk10 = 0;
        obj->unk12 = parent->unk12;
        obj->unk14 = 0;
        obj->unk18 = 0;
        obj->unk1A = 0;
        obj->unk1C = 0;
        obj->unk4C = 0;
        obj->unk4E = 0;
        obj->unk50 = 0;
        obj->unk30 = 0;
        obj->unk2C = 0;
        obj->unkA = obj->y;
        obj->unkC = obj->z;
        obj->unk112 = obj->unk12;
        obj->unk8 = obj->x;
        obj->anim.time = (s16)func_8001E9DC(0x1000);
        obj->anim.unk6 = 0xA4;
        obj->anim.id = 0;
        obj->anim.unk16 = 0;
        obj->unk9C = 0;
        obj->unk9E = 0;
        obj->unkA0 = 0;
        obj->unkA4 = 0;
        obj->unkA6 = 0;
        obj->unkA8 = 0;
        obj->unkAC = 200;
        obj->unkB0 = 0x340;
        obj->unkB4 = 200;
        obj->unkC0 = 0;
        obj->unkBE = 0;
        obj->unkC8 = 0;
        obj->unk104 = 0;
        obj->unk106 = 0;
        obj->unk108 = 1;
        obj->unkFE = 0;
        obj->unk94 = obj->x;
        obj->unk96 = obj->y;
        obj->unk98 = obj->z;
        obj->unkCB = obj->unk62;
        for (j = 0; j < 3; j++) {
            obj->unkF8[i] = 0;
        }
        obj->unkF4 = f4;
        obj->unkD2 = 0x40;
        obj->unkF2 = f2;
        obj->unk102 = f102;
        obj->unk10A = 0x2A8;
        obj->unk10C = 0x1000;
        obj->unk110 = 8;
        obj->unkD6 = parent->unkD6;
        obj->unkF0 = 0;
        obj->unkEC = 3;
        obj->unk158 = 0;
        obj->unkF8[0] = 100;
        obj->unkF8[1] = 100;
        obj->unkF8[2] = 100;
        func_80024D00((Obj80024D00 *)&obj->anim);
        func_80024DA8(&obj->anim, 8, 0, 0xA4, 4);
        func_80024DA8(&obj->anim, D_8007C560[obj->unkF4], 0, 0xA4, 4);
        func_80024B28((Obj80024D00 *)&obj->anim, anim);
        obj->unkDE = 0;
        obj->unkE0 = 0;
        obj->unkE8 = -1;
        obj->unk15C = 0;
        obj->unk15E = 0;
        obj->unk15A = 0;
        obj->unkEA = func_8001E9DC(20) + 50;
    } while (i--);
}

typedef struct {
    u8 pad0[0x14];
    s16 radius;
    s16 angle;
    s16 ca;
} Unk80065F10_Sub;

void func_80065F10(Unk80065B74 *leader, s16 circle) {
    Unk80065B74 *e;
    Unk80065B74 *t;
    Unk80065B74 *m;
    Unk8002A35C *player;
    s16 angle;
    s16 ca;
    s16 step;
    s16 alive;
    s16 i;
    s16 n;
    s16 dist;
    s32 best;
    s32 d;
    s16 nearest;
    SVECTOR pos;
    SVECTOR rot;
    SVECTOR unused2;
    VECTOR scale;
    Unk80065F10_Sub *es;
    VECTOR unused;
    Unk80065F10_Sub *sub = (Unk80065F10_Sub *)&leader->pad114;

    if (D_801F7D50.unk0 == NULL) {
        player = (Unk8002A35C *)D_801F7D44->vals;
    } else {
        player = (Unk8002A35C *)D_801F7D50.unk0->vals;
    }
    angle = (0x800 - func_80028B04((Unk8002A35C *)leader, player)) & 0xFFF;
    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    scale.vx = 100;
    scale.vy = 0x200;
    scale.vz = 100;
    pos.vx = leader->x;
    pos.vy = leader->y;
    pos.vz = leader->z;
    alive = 0;
    for (i = 0; i < 5; i++) {
        m = (Unk80065B74 *)D_801D20CC[i];
        if (m != NULL && m->unk12C == 0) {
            if (m->unkF2 <= 0) {
                m->unk12C = -1;
                sub->radius++;
                sub->angle--;
                D_801D20CC[i] = NULL;
            } else if (m->unk116 != 2) {
                alive++;
            }
        }
    }
    if (alive != 0) {
        step = 0x1000 / alive;
    } else {
        step = 0x200;
    }
    if (step > 0x400) {
        step = 0x200;
    }
    if (circle) {
        ca = -leader->unk12 & 0xFFF;
        for (i = 0; i < 5; i++) {
            e = (Unk80065B74 *)D_801D20CC[i];
            if (e != NULL) {
                if (e->unk116 == 2) {
                    e->angle = ca;
                } else {
                    e->angle = func_80043814(e->angle, ca, 0xC0);
                    ca = (ca + 0x800) & 0xFFF;
                }
            }
        }
    } else {
        for (i = 0; i < 5; i++) {
            m = (Unk80065B74 *)D_801D20CC[i];
            if (m != NULL) {
                if (m->unk116 == 2) {
                    m->angle = 0;
                } else {
                    m->angle = angle;
                    angle += step;
                }
            }
        }
    }
    nearest = 0;
    best = 0x7FFFFFFF;
    n = 0;
    dist = 400;
    i = 4;
    do {
        e = (Unk80065B74 *)D_801D20CC[i];
        if (e != NULL) {
            es = (Unk80065F10_Sub *)&e->pad114;
            if (e->unk12C == 0) {
                if (e->unk116 == 2) {
                    e->radius = 0;
                } else {
                    e->unk12E = 0;
                    if (circle && e->unk116 != 2) {
                        e->radius = func_800437C8(e->radius, dist, 0x50);
                        if (n & 1) {
                            dist += 0x140;
                        }
                        n++;
                    } else if ((s16)func_800436E4((SVECTOR *)&((Unk80065B74 *)D_801D20CC[i])->unk94, 0x100) || alive < 4) {
                        es->radius = func_800437C8(es->radius, 0x140, 0x50);
                    } else {
                        es->radius = func_800437C8(es->radius, 0x200, 0x10);
                    }
                    d = func_8002A35C(player, (Unk8002A35C *)D_801D20CC[i]);
                    if (d < best) {
                        best = d;
                        nearest = i;
                    }
                }
    }
        }
    } while (i--);
    ((Unk80065B74 *)D_801D20CC[nearest])->unk12E = -1;
    for (i = 0; i < 5; i++) {
        t = (Unk80065B74 *)D_801D20CC[i];
        if (t != NULL && t->unk12C == 0 && t->unk116 != 2) {
            pos.vx = leader->x + ((D_800854C0[t->angle & 0xFFF] * t->radius) >> 12);
            pos.vz = leader->z + ((D_800854C0[(t->angle + 0x400) & 0xFFF] * t->radius) >> 12);
        }
    }
}

typedef struct Unk80066474 {
    u8 pad0[0x28];
    s16 unk28;
    u8 pad2A[0xAA];
    s16 unkD4;
    s16 unkD6;
    s16 unkD8;
    s16 unkDA;
    s16 unkDC;
    u8 padDE[4];
    s16 unkE2;
    s16 unkE4;
    u8 padE6[4];
    s16 unkEA;
    u8 padEC[0x28];
    s16 unk114;
    s16 unk116;
    s16 unk118;
    s16 unk11A;
    u8 pad11C[8];
    struct Unk80066474 *unk124;
    s16 unk128;
    s16 unk12A;
    s16 unk12C;
    u8 pad12E[2];
    s16 unk130;
    s16 unk132;
} Unk80066474;

extern struct Task *volatile D_801F7D58;
void func_80065110(void);

void func_80066474(void) {
    Unk80066474 *obj = (Unk80066474 *)D_800A317C->vals;
    Unk80066474 *other;
    SVECTOR unused[2];

    if (D_801F7D58 == NULL) {
        obj->unkDC = func_80043C60(-1);
        obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
        obj->unkE2 = func_8001E9DC(20) + 20;
        obj->unkE4 = 0;
        obj->unk28 = 7;
        obj->unk114 = 0;
        obj->unk116 = 0;
        obj->unk118 = 0;
        D_800A317C->func = func_80046030;
    } else {
        other = (Unk80066474 *)D_801F7D58->vals;
        obj->unk128 = 0x180;
        obj->unk124 = other;
        obj->unk12A = (s16)func_8001E9DC(5) * 819;
        obj->unk12C = 0;
        obj->unkDC = other->unkD8;
        obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
        obj->unkD4 = 0;
        obj->unkEA = func_8001E9DC(20) + 50;
        obj->unkDA = 0;
        obj->unk118 = func_8001E9DC(20) + 90;
        obj->unk130 = -1;
        obj->unk132 = -1;
        obj->unk116 = 1;
        obj->unk11A = func_8001E9DC(40) + 280;
        obj->unkE2 = func_8001E9DC(10) + 10;
        D_800A317C->func = func_80065110;
    }
}

void func_800666C4(void);

void func_800665E8(void) {
    Obj80047314 *obj = (Obj80047314 *)D_800A317C->vals;
    s16 *speed = &obj->unk114;
    SVECTOR unused[2];

    if (obj->unk116 >= 0) {
        obj->unk116 += 0x10;
    } else {
        obj->unk116 = 0;
    }
    speed[0] <<= 9;
    speed[9] = 0;
    obj->unk12 = speed[0];
    obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
    obj->unkDA = func_80043D68(obj->unkD6, obj->unkD8, obj->unkD2);
    obj->unkE2 = func_8001E9DC(0x14) + 0x14;
    obj->unkE4 = 0;
    func_80024DA8(obj->unk64, D_8007C550[obj->unkF4], 0, 0x52, 0);
    D_800A317C->func = func_800666C4;
}

typedef struct {
    s16 unk0;
    u8 pad2[0xE];
    s16 unk10;
    s16 unk12;
    s16 unk14;
} Unk800666C4_State;

typedef struct {
    u8 pad0[2];
    s16 unk2;
    u8 pad4[0xE];
    s16 unk12;
    u8 pad14[0x6C];
    s16 unk80;
    u8 pad82[0x82];
    s16 unk104;
    s16 unk106;
    s16 unk108;
    s16 unk10A;
    s16 unk10C;
    s16 unk10E;
    u8 pad110[4];
    Unk800666C4_State state;
} Obj800666C4;

extern void func_80031200();
extern void func_8003146C();

void func_800666C4(void) {
    Obj800666C4 *obj = (Obj800666C4 *)D_800A317C->vals;
    Unk80056ADC *pts = D_801F7D70->unk1C;
    Unk800666C4_State *st = &obj->state;
    s32 best_dist = 0x1000;
    s16 best = -1;
    s32 dist;
    s16 tmp;
    s16 i;

    func_8003E384((Unk80045164 *)obj);
    func_8002A270((Unk8002A35C *)obj, 4);
    func_80031200(obj);
    func_8003146C(obj);
    obj->unk2 = func_80023E80(obj, (s32 *)&tmp, (s32 *)&tmp);
    func_80031320((Unk80045164 *)obj);

    for (i = 0; i < 20; i++) {
        if (D_801C08F8[i] != 0) {
            dist = func_8002A35C((Unk8002A35C *)obj, (Unk8002A35C *)D_801C08F8[i]);
            if (dist < best_dist) {
                tmp = func_80028B04((Unk8002A35C *)D_801C08F8[i], (Unk8002A35C *)obj);
                tmp -= obj->unk12 + obj->unk104;
                tmp = (tmp << 20) >> 20;
                if (ABS(tmp) < obj->unk10A) {
                    tmp = func_80042DD0(obj, D_801C08F8[i], 0);
                    if (tmp != 0) {
                        best = i;
                        best_dist = dist;
                    }
                }
            }
        }
    }

    if (best != -1) {
        st->unk14 = best;
        obj->unk104 = 0;
        obj->unk106 = 0;
        obj->unk108 = 100;
        obj->unk80 = obj->unk104;
        st->unk12 = 3;
    } else if (st->unk12 == 3) {
        st->unk12 = 1;
    }

    switch (st->unk12) {
    case 0:
        if (obj->unk108 != 0) {
            obj->unk108--;
        } else {
            if (obj->unk104 != obj->unk106) {
                obj->unk104 = func_800437C8(obj->unk104, obj->unk106, 0x40);
            } else {
                obj->unk106 = (func_8001E9DC(3) - 1) << 10;
                obj->unk108 = func_8001E9DC(16) + 16;
            }
            obj->unk80 = obj->unk104;
        }
        if (obj->unk10E == 0) {
            tmp = func_80056B8C((Unk8002A35C *)obj, obj->unk10C);
            if (tmp != -1) {
                obj->unk10E = func_8001E9DC(10) + 10;
                st->unk10 = func_80028B04((Unk8002A35C *)&pts->pos[tmp], (Unk8002A35C *)obj);
                st->unk12 = 2;
                obj->unk104 = 0;
                obj->unk106 = 0;
                obj->unk108 = 0x20;
                obj->unk80 = obj->unk104;
            } else if (obj->unk12 != st->unk0) {
                st->unk12 = 1;
            }
        }
        break;
    case 1:
        obj->unk12 = func_80043814(obj->unk12, st->unk0, 0x40);
        if (obj->unk12 == st->unk0) {
            st->unk12 = 0;
        }
        break;
    case 2:
        obj->unk12 = func_80043814(obj->unk12, st->unk10, 0x80);
        if (obj->unk12 == st->unk10) {
            st->unk12 = 0;
        }
        break;
    case 3:
        if (D_801C08F8[st->unk14] != 0) {
            D_800A317C->saved = D_800A317C->func;
            D_800A317C->func = func_80044E9C;
            return;
        }
        st->unk12 = 1;
        break;
    }

    if (obj->unk10E != 0) {
        obj->unk10E--;
    } else {
        obj->unk10E = func_8001E9DC(4);
    }
    func_80049064((Unk80045164 *)obj, -1);
}

extern MATRIX *func_80023450(SVECTOR *r, MATRIX *m);

void func_80066AB0(SVECTOR *rot, SVECTOR *v, SVECTOR *base, SVECTOR *out) {
    VECTOR tmp;

    func_80023450(rot, &D_801FB868);
    ApplyMatrix(&D_801FB868, v, &tmp);
    out->vx = base->vx + tmp.vx;
    out->vy = base->vy + tmp.vy;
    out->vz = base->vz + tmp.vz;
}

extern MATRIX *func_80023660(SVECTOR *r, MATRIX *m);

void func_80066B44(SVECTOR *rot, SVECTOR *v, SVECTOR *base, SVECTOR *out) {
    VECTOR tmp;

    func_80023660(rot, &D_801FB868);
    ApplyMatrix(&D_801FB868, v, &tmp);
    out->vx = base->vx + tmp.vx;
    out->vy = base->vy + tmp.vy;
    out->vz = base->vz + tmp.vz;
}

void func_80066BD8(SVECTOR *rot, SVECTOR *v, SVECTOR *base, SVECTOR *out) {
    VECTOR tmp;

    RotMatrix(rot, &D_801FB868);
    ApplyMatrix(&D_801FB868, v, &tmp);
    out->vx = base->vx + tmp.vx;
    out->vy = base->vy + tmp.vy;
    out->vz = base->vz + tmp.vz;
}

typedef struct {
    u8 pad0[4];
    s32 unk4;
    u8 pad8[0xAC];
    s32 unkB4;
    s32 unkB8;
    s32 unkBC;
    u8 padC0[0x5A];
    s16 unk11A;
} Unk80066C6C;

void func_80066C6C(Unk80066C6C *obj) {
    s32 step;
    s32 limit;

    switch (obj->unk11A) {
    case 2:
    case 3:
        step = 0x300;
        limit = 30;
        obj->unkB8 = obj->unkB4 + 0x10000;
        break;
    case 1:
    case 4:
        step = 0xC00;
        limit = 120;
        obj->unkB8 = obj->unkB4 + 0x30000;
        break;
    default:
        step = 0;
        limit = 0;
        break;
    }
    obj->unk4 += obj->unkBC;
    if (obj->unk4 < obj->unkB8) {
        obj->unkBC = func_800437C8(obj->unkBC, step, limit);
    } else {
        obj->unkBC = func_800437C8(obj->unkBC, -step, limit);
    }
}

// NON_MATCHING: register allocation (two extra saved registers) and sine loads; locals at the original offsets
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/end", func_80066D40);
#else
typedef struct {
    SVECTOR pos;
    u8 pad8[8];
    SVECTOR rot;
} Unk80066D40_Model;

typedef struct {
    s32 x, y, z;
    u8 padC[4];
    SVECTOR target;
    u8 pad18[8];
    SVECTOR rot;
    SVECTOR ang;
    SVECTOR vel;
    u8 pad38[8];
    Unk80066D40_Model *model;
    Obj part0;
    u8 pad74[8];
    Obj part1;
    u8 padAC[0x14];
    s32 snd;
    s16 idx;
    u8 padC6[0xA];
    s16 path[32];
    s16 count;
    s16 unk112;
    s16 unk114;
    s16 unk116;
    s16 unk118;
    s16 state;
    s16 unk11C;
    u16 unk11E;
    s16 unk120;
    u8 pad122[6];
    s32 unk128;
    s32 unk12C;
    s32 unk130;
    u8 pad134[8];
    s16 unk13C;
} Unk80066D40;

extern SVECTOR D_800A2BF0;
extern SVECTOR D_800A2BF8;
extern SVECTOR D_800A2C00;
extern s32 D_801D7228;
extern s32 D_801D7238;
extern s16 D_800A347C;
extern s16 D_800A2F14;
extern s16 D_800A3224;
extern s16 D_800A2F74;
extern s16 D_800A32F4;
extern u8 D_800A2A40[];
extern s32 func_80067A30();
extern void func_80066B44(SVECTOR *rot, SVECTOR *v, SVECTOR *base, SVECTOR *out);

void func_80066D40(void) {
    Unk80066D40 *obj = (Unk80066D40 *)D_800A317C->vals;
    Unk80066D40_Model *model = obj->model;
    SVECTOR off = D_800A2BF0;
    SVECTOR unused = D_800A2BF8;
    SVECTOR base = D_800A2C00;
    VECTOR v;
    SVECTOR mv;
    SVECTOR tgt;
    SVECTOR out;
    Unk80032344 m;
    char buf[144];
    SVECTOR *p;
    char *s;
    s32 a;
    s32 t;
    s32 dist;
    s16 roll;
    s16 d;
    s16 e;
    s16 k;
    s16 c;
    s32 s5;

    m.rot.vx = obj->rot.vx;
    m.rot.vy = obj->rot.vy;
    m.rot.vz = obj->rot.vz + obj->unk114;
    m.pos.vx = obj->x >> 8;
    m.pos.vy = obj->y >> 8;
    m.scale.vx = 0x5FFF;
    m.scale.vy = 0x5FFF;
    m.scale.vz = 0x5FFF;
    m.pos.vz = obj->z >> 8;
    if (obj->state == 3) {
        func_8004379C(obj->path[obj->idx - 1], &tgt);
        p = &tgt;
    } else {
        p = &obj->target;
    }
    a = func_80028B04((Unk8002A35C *)p, (Unk8002A35C *)&m.pos);
    obj->ang.vy = func_80043814(obj->ang.vy, a, 0x10);
    t = ((obj->rot.vy - a) << 20) >> 4;
    roll = -(t >> 18);
    d = roll - obj->unk114;
    if (d < 0) {
        d = -d;
    }
    e = t >> 16;
    obj->unk116 = func_800437C8(obj->unk116, d >> 5, 2);
    obj->unk114 = func_800437C8(obj->unk114, roll, obj->unk116);
    if (e < 0) {
        e = -e;
    }
    obj->unk112 = func_800437C8(obj->unk112, func_800296F8(2, 0x40, e), 4);
    obj->rot.vy = func_80043814(obj->rot.vy, (a << 20) >> 20, obj->unk112);
    dist = func_8002A35C((Unk8002A35C *)&obj->target, (Unk8002A35C *)&m.pos);
    switch (obj->state) {
    case 0:
        if (obj->unk11E & 0x80) {
            func_80053864(0xA0, (D_800A33C4 >> 1) - 0x20, "PART ONE", 0x600, 0x140, D_800A2A40, D_800A2A3C);
            s = "DIE HARD";
        } else {
            s = "DIE HARD TRILOGY";
        }
        func_80053864(0xA0, D_800A33C4 >> 1, s, 0x800, 0x780, D_800A2A40, D_800A2A3C);
        obj->unk11E++;
        if (dist < 0x800) {
            if (++obj->idx == obj->count) {
                obj->idx = 0;
            }
            func_8004379C(obj->path[obj->idx], &obj->target);
            obj->unk11C--;
        }
        obj->vel.vz = func_800437C8(obj->vel.vz, dist > 0xBE8 ? 0x5DC0 : 0x800, 0x200);
        func_80043E14(&obj->ang, &obj->vel, &base, &mv);
        obj->x += mv.vx;
        obj->z += mv.vz;
        if (obj->unk120 != 0) {
            if (obj->unk11C == 0) {
                func_80052E18(8);
                obj->unk120 = 0;
            }
            if (*D_800A32AC != 0 && D_800A347C == 0) {
                D_800A350C->unk178E = 0;
                func_80052E18(7);
                obj->unk120 = 0;
            }
        }
        break;
    case 1:
        if (dist < 0x800) {
            k = obj->idx;
            if (++obj->idx == obj->count) {
                obj->idx = k;
                obj->state = 2;
            }
            func_8004379C(obj->path[obj->idx], &obj->target);
        }
        obj->vel.vz = func_800437C8(obj->vel.vz, dist > 0xBE8 ? 0x5DC0 : 0x800, 0x200);
        func_80043E14(&obj->ang, &obj->vel, &base, &mv);
        obj->x += mv.vx;
        obj->z += mv.vz;
        break;
    case 2:
        if (dist < 0x80) {
            obj->state = 3;
            obj->unk118 = 500;
        } else {
            obj->vel.vz = func_800437C8(obj->vel.vz, 0x800, 0x100);
            func_80043E14(&obj->ang, &obj->vel, &base, &mv);
            obj->x += mv.vx;
            obj->z += mv.vz;
        }
        break;
    case 3:
        if (D_800A2F74 == 0 && D_800A32F4 == 0) {
            obj->unk118 = 0;
            obj->state = 4;
            obj->idx--;
            func_8004379C(obj->path[obj->idx], &obj->target);
        }
        obj->vel.vz = func_800437C8(obj->vel.vz, 0, 0x100);
        obj->unk114 = func_800437C8(obj->unk114, 0, 8);
        obj->x = func_800437C8(obj->x, obj->target.vx << 8, 0x100);
        obj->x = func_800437C8(obj->z, obj->target.vz << 8, 0x100);
        break;
    case 4:
        if (dist < 0x800) {
            if (--obj->idx < 0) {
                func_80050358(obj->snd);
                obj->unk13C = -1;
                func_80021554();
                return;
            }
            func_8004379C(obj->path[obj->idx], &obj->target);
        }
        obj->vel.vz = func_800437C8(obj->vel.vz, dist > 0xBE8 ? 0x5DC0 : 0x800, 0x200);
        func_80043E14(&obj->ang, &obj->vel, &base, &mv);
        obj->x += mv.vx;
        obj->z += mv.vz;
        break;
    }
    m.data = (u8 *)D_801D7228;
    model->pos.vx = m.pos.vx;
    model->pos.vy = m.pos.vy;
    model->pos.vz = m.pos.vz;
    model->rot.vx = m.rot.vx;
    model->rot.vy = m.rot.vy;
    model->rot.vz = m.rot.vz;
    m.rot.vy = -m.rot.vy;
    if (obj->unk13C == 0) {
        D_800A2F14 = -1;
        D_800A3224 = -1;
        m.pos.vy += 0x700;
        func_80032344(&m, 2);
        m.pos.vy -= 0x700;
    }
    m.rot.vy = -m.rot.vy;
    func_80066B44(&m.rot, &off, &m.pos, &out);
    m.rot.vx = 0;
    if (obj->unk13C == 0) {
        func_80067A30(D_801D7238, &out, &m.rot);
    }
    func_80066C6C((Unk80066C6C *)obj);
    a = obj->rot.vy;
    obj->part0.fA = obj->part1.fA = -a;
    c = D_800854C0[(-a + 0x400) & 0xFFF];
    obj->part0.x = m.pos.vx + (D_800854C0[obj->part1.fA & 0xFFF] >> 5);
    obj->part0.y = m.pos.vy + 0x100;
    obj->part0.z = m.pos.vz + (c >> 5);
    func_80042538(&obj->part0);
    s5 = D_800854C0[obj->part1.fA & 0xFFF] * 5;
    c = D_800854C0[(obj->part1.fA + 0x400) & 0xFFF];
    obj->part1.x = m.pos.vx - (s5 >> 3);
    obj->part1.y = m.pos.vy + 0x348;
    obj->part1.z = m.pos.vz - ((c * 5) >> 3);
    func_80042538(&obj->part1);
    if (obj->unk13C == 0) {
        obj->unk128 = func_80050974(&m.pos, 0x2000);
        obj->unk12C = func_800508F0(&m.pos);
        if (obj->unk128 < 0x800) {
            obj->unk128 = 0x800;
        }
        if (obj->state == 3) {
            obj->unk130 = func_800437C8(obj->unk130, 0x400, 8);
        } else {
            obj->unk130 = func_800437C8(obj->unk130, 0x800, 0x20);
        }
        func_80050288(obj->snd, obj->unk130);
        func_80050158(obj->snd, obj->unk128, obj->unk12C);
    }
}
#endif

#ifndef NON_MATCHING
INCLUDE_RODATA("asm/dh1/nonmatchings/end", jtbl_8007B550);
#endif

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007B564);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007B574);

INCLUDE_SDATA("asm/dh1/nonmatchings/end", D_800A2BF0);

INCLUDE_SDATA("asm/dh1/nonmatchings/end", D_800A2BF8);

INCLUDE_SDATA("asm/dh1/nonmatchings/end", D_800A2C00);

u8 D_800A2C08 = 0;

INCLUDE_SDATA("asm/dh1/nonmatchings/end", D_800A2C0C);

INCLUDE_SDATA("asm/dh1/nonmatchings/end", D_800A2C10);

INCLUDE_SDATA("asm/dh1/nonmatchings/end", D_800A2C18);

INCLUDE_SDATA("asm/dh1/nonmatchings/end", D_800A2C20);

INCLUDE_SDATA("asm/dh1/nonmatchings/end", D_800A2C28);

INCLUDE_SDATA("asm/dh1/nonmatchings/end", D_800A2C30);

INCLUDE_SDATA("asm/dh1/nonmatchings/end", D_800A2C38);

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u8 pad6[2];
    s16 unk8;
    s16 unkA;
    s16 unkC;
    u8 padE[0xA];
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    u8 pad24[6];
    s16 unk2A;
    s16 unk2C;
    u8 pad2E[0xA];
} Unk80067670_Sub;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    u8 padC[4];
    SVECTOR unk10;
    u8 pad18[2];
    s16 unk1A;
    u8 pad1C[4];
    s16 unk20;
    s16 unk22;
    s16 unk24;
    u8 pad26[2];
    s16 unk28;
    s16 unk2A;
    s16 unk2C;
    u8 pad2E[2];
    s16 unk30;
    s16 unk32;
    s16 unk34;
    u8 pad36[0xA];
    void *unk40;
    Unk80067670_Sub a;
    Unk80067670_Sub b;
    s32 unkB4;
    s32 unkB8;
    s32 unkBC;
    s32 unkC0;
    s16 unkC4;
    u8 padC6[6];
    s16 unkCC;
    s16 unkCE;
    s16 path[32];
    s16 count;
    s16 unk112;
    s16 unk114;
    s16 unk116;
    u8 pad118[2];
    s16 unk11A;
    s16 unk11C;
    s16 unk11E;
    s16 unk120;
    u8 pad122[2];
    s32 params[6];
    s16 unk13C;
} Unk80067670;

typedef struct {
    u8 pad0[0x114];
    s16 unk114[0x12];
} Unk80067670_Player;

typedef struct {
    u8 pad0[0xC];
    u16 unkC;
} Unk80067670_Arg;

extern s16 D_800A34F8;
extern void func_80066D40();
extern void func_80067A28();

extern Unk8003BA6C_Task *D_801F7D78;

void func_80067670(Unk80067670_Arg *arg) {
    s16 *ps = ((Unk80067670_Player *)D_801F7D44->vals)->unk114;
    Unk8003BA6C_Task *task;
    Unk80067670 *d;
    Unk80045164 *e;
    SVECTOR v;
    s32 tmp;
    u8 *src;
    s16 i;
    s16 j;
    s16 start;

    task = func_80021264(func_80066D40, 1, 0x140);
    if (task == NULL) {
        return;
    }
    task->unk28 = 0xFF;
    task->unk29 = 0x80;
    task->unk2A = 0;
    d = (Unk80067670 *)task->data;
    task = func_80021264(func_80067A28, 1, 0x164);
    if (task == NULL) {
        return;
    }
    D_801F7D78 = task;
    e = *(Unk80045164 **)((u8 *)task + 0x1C);
    e->unk28 = -1;
    e->unk62 = func_8003D890(e);
    d->unk40 = e;
    i = arg->unkC * 2;
    src = D_800A32EC;
    src += ((s32 *)D_800A32EC)[i++];
    d->count = ((s32 *)D_800A32EC)[i];
    if (D_800A329C != 0) {
        start = 0;
    } else {
        start = d->count - 3;
    }
    for (j = 0; j < ((s32 *)D_800A32EC)[i]; j++) {
        d->path[j] = *src++;
    }
    func_8004379C(d->path[start], &v);
    d->unk0 = v.vx << 8;
    d->unk8 = v.vz << 8;
    func_8004379C(d->path[start + 1], &d->unk10);
    d->unkC4 = start + 1;
    d->unk20 = 0;
    d->unk22 = func_80028B04((Unk8002A35C *)&d->unk10, (Unk8002A35C *)&v);
    d->unk24 = 0;
    func_8004379C(d->path[d->count - 1], &v);
    d->unkB4 = (s16)func_80023E80(&v, &tmp, &tmp) << 8;
    d->unkB8 = d->unk4 = d->unkB4 + 0x80000;
    d->unkCC = 0;
    d->unkBC = 0;
    d->unkCE = 0xC00;
    d->unk30 = 0;
    d->unk32 = 0;
    d->unk34 = 0;
    d->unk28 = 0;
    d->unk2A = 0;
    d->unk2C = 0;
    d->unk112 = 0;
    d->unk114 = 0;
    d->unk116 = 0;
    d->unk13C = 0;
    if (D_800A329C != 0 && D_800A30C4 == 0) {
        d->unk11A = 0;
        d->unk11C = 0x708;
        d->unk11E = 0;
        d->unk120 = -1;
        d->unk13C = -1;
        d->unk11C = d->count + 2;
        D_800A3174 = -1;
        D_800A30C4 = -1;
        D_800A34F8 = 0x600;
        D_800A3574 = e->unk62;
        ps[0x11] = 0x100;
    } else {
        d->unk11A = 1;
    }
    d->a.x = d->unk0;
    d->a.y = d->unk4 + 0x100;
    d->a.z = d->unk8;
    d->a.unk8 = 0;
    d->a.unkA = d->unk1A;
    d->a.unkC = 0;
    d->a.unk2A = 0;
    d->a.unk2C = 0;
    d->a.unk18 = 0x280;
    d->a.unk1C = 0x400;
    d->a.unk20 = 0x5C8;
    d->b.x = d->unk0;
    d->b.y = d->unk4 + 0x100;
    d->b.z = d->unk8;
    d->b.unk8 = 0;
    d->b.unkA = d->unk1A;
    d->b.unkC = 0;
    d->b.unk2A = 0;
    d->b.unk2C = 0;
    d->b.unk18 = 0x100;
    d->b.unk1C = 0x200;
    d->b.unk20 = 0x600;
    if (d->unk13C == 0) {
        d->params[0] = 0x3E;
        d->params[1] = 0x3FFF;
        d->params[2] = 0;
        d->params[3] = 0x400;
        d->params[4] = 0;
        d->params[5] = 0;
        d->unkC0 = func_8004FB78(d->params);
    }
}

void func_80067A28(void) {
}

typedef struct {
    u8 pad0[0x12];
    u16 type;
} Unk80067A30_Prim;

typedef struct {
    s16 x, y, z;
    char pad6[2];
    s16 rx, ry, rz;
    char padE[0xA];
    s32 sx, sy, sz;
} Unk80067A30_Obj;

extern VECTOR D_8007B564;
extern SVECTOR D_800A3194;
extern Unk80067A30_Obj D_800A8000;
extern s32 D_800A30DC;
extern void (*D_8008009C[])(Unk80067A30_Prim *);

s32 func_80067A30(Unk80067A30_Prim *p, SVECTOR *pos, SVECTOR *ang) {
    s16 sxy[2];
    VECTOR scale = D_8007B564;
    MATRIX m;
    SVECTOR rot;
    s16 z;

    PushMatrix();
    D_800A349C.vx = pos->vx - D_800A3194.vx;
    D_800A349C.vy = pos->vy - D_800A3194.vy;
    D_800A349C.vz = pos->vz - D_800A3194.vz;
    ApplyMatrix(&D_801C0B64, &D_800A349C, &D_801C1EC4);
    rot.vx = 0;
    rot.vz = 0;
    rot.vy = D_800A30DC * 500;
    D_800A8000.x = pos->vx;
    D_800A8000.y = pos->vy - 0x40;
    D_800A8000.z = pos->vz;
    D_800A8000.rx = 0;
    D_800A8000.ry = -rot.vy;
    D_800A8000.rz = 0;
    D_800A8000.sx = 0x800;
    D_800A8000.sy = 0x80;
    D_800A8000.sz = 0x800;
    func_80042538((Obj *)&D_800A8000);
    func_80023660(ang, &m);
    MulMatrix2(&D_801C0B64, &m);
    func_8002384C(&rot, &D_801FB868);
    MulMatrix2(&m, &D_801FB868);
    ScaleMatrix(&D_801FB868, &scale);
    SetRotMatrix(&D_801FB868);
    func_80070C9C(&D_801FB868, &D_801C1EC4);
    SetTransMatrix(&D_801FB868);
    z = RotTransPers((SVECTOR *)&D_800A2A10, (s32 *)sxy, &D_800A2EFC, &D_800A3394) >> 1;
    if ((D_800A3394 & ~0x1FFF) || z < 0x20 || z >= 0x980 || sxy[0] < -0x50 || sxy[0] > 0x190 || sxy[1] < -0x50 || sxy[1] > 0x190) {
        PopMatrix();
        return -1;
    }
    p = (Unk80067A30_Prim *)((u8 *)p + 8);
    do {
        D_8008009C[p->type & 0x1F](p);
    } while (!(p++->type & 0x80));
    PopMatrix();
    return 0;
}

extern s16 D_801C1ED4[];

void func_80067D08(s16 i) {
    D_801C1ED4[i] = -1;
}

void func_80067D28(s16 i) {
    D_801C1ED4[i] = D_801C1ED4[i] == 0;
}

extern s16 D_8007C582;
extern s16 D_8007C552;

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

extern s16 D_801C1EF8;

void func_80067DD8(void) {
    s16 *p = &D_801C1EF8;
    s16 v = ++*p;

    if (v >= 7) {
        *p = 1;
    } else if (v == 1) {
        *p = 2;
    }
}

extern u8 D_800A2C08;
extern u8 D_800A7FF0[];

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

typedef struct {
    u8 code[16];
    void (*func)(s16 arg);
    s16 arg;
} Unk80085388;

extern Unk80085388 D_80085388[];

s32 func_80067EA0(void) {
    s16 pad = D_800A343C[0];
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

typedef struct {
    u8 pad0[0x18];
    void *unk18;
    u8 pad1C[0x20];
    s16 unk3C;
    s16 unk3E;
    s16 unk40;
    s16 unk42;
    s16 unk44;
    s16 pad46;
    s16 unk48;
} Unk800683E4;

extern s16 D_800A34FC;
extern s16 D_800A303C;
extern s16 D_800A2FFC;
extern s16 D_800A30CC;
extern s16 D_800A329C;
extern char D_8007B574[];
extern void func_80052E18(s32);
extern void func_80055EEC(MenuObj *, s16, s16, s16);
extern s16 func_8005543C(void *, s32);

void func_800680A4(void) {
    Unk800683E4 *data = (Unk800683E4 *)D_800A317C->vals;
    u16 c = 0;
    s16 hold;
    s16 draw;
    s16 text;
    s16 on;
    Unk80052E88_Prim *p;
    s16 h;

    if (D_800A350C->unk178E != 0 && D_800A32AC[0] != 0) {
        D_800A350C->unk178E = 0;
    }
    hold = 0;
    draw = 0;
    on = -1;
    switch (data->unk3C) {
    case 0:
        if (D_800A34FC == 3) {
            data->unk3C++;
            data->unk40 = 0xFF;
            data->unk42 = 0;
            draw = on;
        }
        c = 0xFF;
        break;
    case 1:
        func_80052930(0, -1);
        c = 0xFF;
        draw = on;
        data->unk3C++;
        break;
    case 2:
        data->unk40 -= 8;
        draw = on;
        if (data->unk40 < 0) {
            data->unk40 = 0;
            data->unk3C++;
        }
        c = data->unk40;
        break;
    case 3:
        if (D_800A33EC != 0 || data->unk44 == 0) {
            D_800A30CC = 15;
            D_800A329C = on;
            if (D_800A303C != 0) {
                D_800A2FFC = on;
            }
            func_80052E18(3);
            data->unk3C++;
        } else {
            data->unk44--;
            hold = on;
        }
        break;
    }
    text = on;
    if (text) {
        func_80053864(160, 105, D_8007B574, 0xA28, 0x800, D_800A2A40, D_800A2A3C);
    }
    if (hold) {
        func_80055EEC(data, 0, 0, 0);
    }
    func_8005543C(data, 0);
    if (draw) {
        p = D_800A3374;
        h = D_800A33C4;
        p->r0 = c;
        p->g0 = c;
        p->b0 = c;
        setlen(p, 5);
        setcode(p, 0x2A);
        p->x0 = p->x2 = 0;
        p->y0 = p->y1 = 0;
        p->x1 = p->x3 = 320;
        p->y2 = p->y3 = h;
        addPrim(D_800A32E4 + 0x9FE, p);
        p++;
        SetDrawMode((DR_MODE *)p, 1, 1, GetTPage(0, 2, 0, 0x100), NULL);
        addPrim(D_800A32E4 + 0x9FE, (DR_MODE *)p);
        D_800A3374 = (DR_MODE *)p + 1;
    }
}

extern u8 D_80087A88[];
extern u8 D_80087B98[];
extern s16 D_801F97BC;
extern s16 D_800A34FC;
extern s16 D_800A34BC;
extern void func_800680A4(void);
extern void func_80054FEC();

void func_800683E4(void) {
    Unk800683E4 *data;

    if (D_800A2F0C != 13) {
        func_80021698(15);
    }
    D_800A30CC = 1;
    D_800A329C = 0;
    data = (Unk800683E4 *)func_80021264(func_800680A4, 1, 0x4C)->data;
    if (D_800A350C->players[D_800A350C->unk1780].unk4) {
        data->unk18 = D_80087B98;
    } else {
        data->unk18 = D_80087A88;
    }
    func_80054FEC(data);
    D_801F97BC = 0;
    data->unk44 = 600;
    if (D_800A2F0C == 13) {
        D_800A34FC = 0;
        data->unk3C = 0;
        if (D_800A333C) {
            data->unk48 = 10;
        } else {
            data->unk48 = 11;
        }
    } else {
        data->unk3C = 2;
        data->unk48 = 2;
        data->unk40 = 0xFF;
        func_80052930(0, -1);
        if (!D_800A34BC) {
            data->unk44 = 0;
        }
    }
    D_800A2F0C = 12;
    data->unk3E = 0;
    D_801D2068.unk2E.unk6 = 0;
}

typedef struct {
    u8 pad0[0x3C];
    s16 state;
} Unk80068540;

extern s16 D_800A315C;
extern s16 D_800A2EF0;
extern s16 D_800A2F14;
extern s16 D_800A303C;
extern s16 D_800A2FFC;
extern s16 D_800A30CC;
extern void func_80052E18(s32);
extern void func_80068DD0(void);

void func_80068540(void) {
    Unk80068540 *d = (Unk80068540 *)D_800A317C->vals;

    D_800A315C = -1;
    D_800A2EF0 = 0;
    D_800A2F14 = 0;
    d->state = 5;
    if (D_800A307C == 0) {
        if (D_800A303C != 0) {
            D_800A2FFC = -1;
        }
        func_80052E18(3);
    } else {
        D_800A307C = 0;
        func_80052E18(4);
        D_800A33F4 = D_800A307C - 1;
    }
    D_800A30CC = 15;
    func_80068DD0();
}

void func_800685FC(void) {
    struct Player *p = &D_800A350C->players[D_800A350C->unk1780];

    D_800A315C = 0;
    ((Unk80068540 *)D_800A317C->vals)->state = 5;
    switch (D_800A307C) {
    case 3:
    case 8:
    case 13:
    case 18:
    case 22:
        D_800A2EF0 = -1;
        D_800A2F14 = -1;
        break;
    default:
        D_800A2EF0 = 0;
        D_800A2F14 = 0;
        break;
    }
    if (D_800A307C == p->unk4) {
        if (D_800A303C != 0) {
            D_800A2FFC = -1;
        }
        func_80052E18(3);
    } else {
        D_800A307C = p->unk4;
        func_80052E18(4);
        D_800A33F4 = D_800A307C - 1;
    }
    D_801D2068.unk0[0] = p->unk8 + ((p->unkA & 0xFFF) << 16);
    D_801D2068.unk8[0] = 0;
    D_801D2068.unk8[1] = 0;
    D_801D2068.unk8[2] = 0;
    D_801D2068.unk8[3] = 0;
    D_801D2068.unk2E.unkC = 12;
    D_801D2068.unk2E.unk8 = p->unk6 & 7;
    if (D_801D2068.unk2E.unk8 == 1) {
        D_801D2068.unk2E.unkA = 15;
    } else {
        D_801D2068.unk2E.unkA = 30;
    }
    D_801D2068.unk2E.unk0 = p->unk7 & 7;
    D_801D2068.unk2E.unk6 = p->unk3 & 7;
    D_801D2068.unk2E.unk10 = p->unk3 >> 3;
    D_801D2068.unk2E.unk12 = p->unk6 >> 3;
    D_801D2068.unk2E.unk14 = p->unk7 >> 3;
    D_800A2F2C = p->unk294;
    D_800A2F74 = p->unk296;
    D_801D2068.unk2E.unkA = p->unk298;
    D_800A30CC = 15;
    if (p->unkA & 0x8000) {
        D_801D2068.unk2E.unk6 += 8;
    }
    if (p->unkA & 0x4000) {
        D_801D2068.unk2E.unk10 += 0x20;
    }
    if (p->unkA & 0x2000) {
        D_801D2068.unk2E.unk12 += 0x20;
    }
    if (p->unkA & 0x1000) {
        D_801D2068.unk2E.unk14 += 0x20;
    }
    func_80068DD0();
}

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007B5D4);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007B5E0);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007B5FC);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007B618);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007B634);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007B650);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007B668);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007B674);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007B684);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007B690);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007B6A8);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007B6C4);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007B6DC);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007B6FC);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007B708);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007B714);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007B724);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007B758);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007B774);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007B790);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007B7AC);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007B7BC);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007B7D4);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007B7E4);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007B7FC);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007B80C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007B824);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007B830);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007B83C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007B858);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007B874);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007B880);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007B88C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007B8C0);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007B8E0);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007B8F4);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007B90C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007B938);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007B94C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007B968);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007B97C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007B990);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007B99C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007B9B0);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007B9B4);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007B9C0);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007B9CC);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007B9D8);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007B9E4);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007B9FC);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BA14);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BA28);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BA40);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BA5C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BA74);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BAA8);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BAC0);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BAD0);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BAEC);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BB00);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BB18);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BB20);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BB2C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BB38);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BB44);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BB50);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BB5C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BB68);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BB74);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BB78);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BB84);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BB94);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BBA0);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BBA8);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BBB4);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BBC0);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BBC8);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BBD4);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BBE0);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BBEC);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BBF8);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BC00);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BC0C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BC14);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BC1C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BC28);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BC30);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BC3C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BC48);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BC54);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BC5C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BC6C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BC88);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BC94);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BCB0);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BCC4);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", jtbl_8007BCD0);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BCE4);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BCEC);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BCF8);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BD00);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BD10);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BD18);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BD4C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BD58);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BD64);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BD70);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BD8C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BDA4);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BDC0);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BDE0);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BDEC);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BDFC);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BE28);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BE30);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BE60);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BE84);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BEA4);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BEB8);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BEDC);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BEFC);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BF18);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BF1C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BF20);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BF3C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BF5C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BF74);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BF8C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BFA0);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BFB8);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BFC8);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BFD8);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007BFEC);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", jtbl_8007C000);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", jtbl_8007C020);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", jtbl_8007C040);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", jtbl_8007C060);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007C080);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007C09C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007C0AC);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007C0BC);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007C0E4);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007C11C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007C12C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007C140);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", jtbl_8007C154);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007C208);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007C20C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007C230);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007C234);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007C23C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007C240);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007C244);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007C250);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007C254);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007C268);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007C270);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007C394);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007C3BC);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007C3CC);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007C42C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007C434);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007C450);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007C4FC);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007C500);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007C550);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007C560);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007C570);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007C580);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007C590);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007C6F0);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007C730);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007C734);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007F528);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007F9A8);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007FB14);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007FC48);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007FDB4);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007FF40);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007FF9C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8007FFB4);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80080000);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008001C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008008C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008009C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008011C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80080254);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008041C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80080420);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80080424);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_800804BC);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_800804C0);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_800804C4);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008055C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80080574);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80080594);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80080598);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80080614);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80080618);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008065C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80080660);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_800806BC);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_800806C0);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_800806C4);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_800806C8);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008073C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80080740);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80080744);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80080748);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_800807BC);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_800807C4);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_800807D4);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_800807D8);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80080994);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_800809E4);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80080A18);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80080A4C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80080A50);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80080A54);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80080AEC);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80080AF0);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80080AF4);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80080B8C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80080BB8);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80080C38);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80080CB8);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80080CD8);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80080D38);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80080DA0);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80080DB0);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80080E30);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80080E68);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80080E78);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80080E88);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80080EF4);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80080F24);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80084B64);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80084C74);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80084D84);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80084DD0);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80084E94);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80084FA4);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_800850B4);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_800851C4);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_800851C8);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008523C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80085250);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80085254);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_800852B0);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80085370);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80085388);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80085398);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008539C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_800854C0);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_800874C0);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80087A88);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80087B98);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80087CA8);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_800896A8);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008A708);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008A808);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008A828);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008A868);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008A8E8);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008A968);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008A9E8);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008AA08);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008AB18);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008AC28);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008AD38);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008AE48);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008AF58);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008B068);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008B178);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008B288);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008B294);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008B2A4);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008B2B4);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008B2C4);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008B2D0);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008B2DC);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008B2E8);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008B2F4);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008B304);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008B314);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008B324);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008B330);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008B33C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008B348);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008B354);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008B360);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008B36C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008B378);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008B37C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008B380);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008B39C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008B3A0);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008B3A4);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008B3A8);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008B3AC);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008B3B0);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008B3B4);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008B3B8);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008B3E4);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008B3E8);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008B3F0);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008C41C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008C43C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008C440);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008C444);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008C448);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008C44C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008C450);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008C470);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008C474);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008C478);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008C47C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008C49C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008C4A0);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008C4A4);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008C4E4);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008C4E8);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008C4EC);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008C4F0);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008C4F4);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008C4F8);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008C4FC);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008C558);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008C55C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008C560);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008C564);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008C568);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008C56C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008C580);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008C594);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008C59C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008C5A0);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008C5A4);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008C5A8);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008C5BC);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008C5C0);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008C5C4);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008C5C8);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008C5CC);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008C5D0);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008C5D4);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008C5D8);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008C5DC);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008C5E0);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008C5E4);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008C5E8);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008C5F0);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008C5F4);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008C5F8);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008C5FC);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008C600);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008C604);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008C608);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008C60C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008C61C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008C79C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008C7A8);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008C7AC);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008CA2C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8008CAAC);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80090ABC);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80090B3C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80090B40);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80090B48);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80090B4C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80090B50);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80090B54);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80090B58);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80090B5C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80090B60);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80090BE0);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80090C00);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80090C80);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80090D00);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80090D80);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80090DE4);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80090E00);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80090E04);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80090E08);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80090E0C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80090E10);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80090E14);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80090E18);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80090E1C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80090E34);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80090E38);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80090E3C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80090E40);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80090E44);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80090E48);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80090E4C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80090E50);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80090E54);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80090E58);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80090E5C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80090E60);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80090E64);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80090E68);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80090E6C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80090E70);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80090E74);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80090E78);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80090E7C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80090E90);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80090E9C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80090F00);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80090F08);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80090F0C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80090F10);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80090F14);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80090F18);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80090F1C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80090F20);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80090F30);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80090F48);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80090F50);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80090F54);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80090F58);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80090F5C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80090F60);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80090F68);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80090F6C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80090F70);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80090F74);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80090F78);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80090FA8);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80090FAC);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80090FB0);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_800913B0);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_800913B4);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_800913B8);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_800913BC);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_800913C0);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_800913C4);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_800913C8);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_800913CC);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_800913D0);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_800913D4);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_800913D8);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_800913DC);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_800913E0);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_800913E4);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_800913E8);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_800913EC);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_800913F0);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_800913F4);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_800913F8);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80091408);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8009140C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80091410);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80091414);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80091418);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8009141C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80091420);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80091470);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80091718);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_8009189C);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_800918A0);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_800918E0);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80091920);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_80091924);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_800919A4);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_800919A8);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_800919AC);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_800919B0);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_800919B4);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_800919B8);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_800919D4);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_800919D8);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_800919DC);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_800921E0);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_800A21E0);

INCLUDE_RODATA("asm/dh1/nonmatchings/end", D_800A29E0);

typedef struct {
    u8 pad0[0x3C];
    s16 timer;
} Unk800688DC;

void func_800688DC(void);

void func_800688B4(void) {
    ((Unk800688DC *)D_800A317C->vals)->timer = 5;
    D_800A317C->func = func_800688DC;
}

extern u8 D_800A2A48[];
extern char D_800A2C10[];
extern int VSync(int mode);
extern void StopPAD(void);
extern void func_8001FDE4(void);
extern void func_800206CC(void);
extern void func_80076F04(void);
extern void func_8006B188(s16);

extern s16 D_800A34BC;
extern void func_80052DB8(void);

void func_800688DC(void) {
    s16 *timer = &((Unk800688DC *)D_800A317C->vals)->timer;

    if (*timer != 0) {
        (*timer)--;
        func_80053864(160, D_800A33C4 >> 1, D_800A2C10, 0x800, 0x400, D_800A2A30, D_800A2A48);
    } else {
        if (D_800A34BC != 0) {
            func_80052DB8();
        }
        func_8001FDE4();
        DrawSync(0);
        VSync(0);
        StopPAD();
        func_80076F04();
        func_800206CC();
        func_8006B188(1);
    }
}

extern void (*D_8008008C[])(Unk800584A4 *, s32, s32);

void func_800689BC(void) {
    Unk8003BFA8_Entry *e = (Unk8003BFA8_Entry *)D_800A3474;
    Unk800584A4 *p;
    s16 v;
    s32 hi;
    s32 lo;
    s16 i;

    for (i = 0; i < D_800A2F6C; e++, i++) {
        if ((e->used &= 0x3F) == 0 && e->timer != 1) {
            e->timer /= 30;
        }
    }
    for (i = 0; i < D_800A31DC; i++) {
        D_800A3084[i].unkE[0] = 0;
        D_800A3084[i].unkE[1] = 0;
        D_800A3084[i].unkE[2] = 0;
        D_800A3084[i].unkE[3] = 0;
    }
    func_80058788();
    for (i = 0; i < D_800A3074; i++) {
        p = &D_800A3564[i];
        v = p->unk28;
        if (v != -1) {
            hi = (v >> 8) & 0xFF;
            lo = v & 0xFF;
            if (hi >= 0x30) {
                D_8008008C[hi](p, hi, lo);
            }
            D_800A3564[i].unk2A = -1;
            D_800A3564[i].unkA6 = 0;
        }
    }
}

void func_80068BA4(void) {
    s32 *timer = (s32 *)D_800A317C->vals;

    if (*timer != 0) {
        (*timer)--;
        func_80053864(160, D_800A33C4 >> 1, D_800A2C10, 0x800, 0x400, D_800A2A30, D_800A2A48);
    } else {
        if (D_800A34BC != 0) {
            func_80052DB8();
        }
        func_8001FDE4();
        DrawSync(0);
        VSync(0);
        StopPAD();
        func_80076F04();
        func_800206CC();
        func_8006B188(1);
    }
}

void func_80068C80(void) {
    Unk8003BA6C_Task *task;

    func_80021698(15);
    task = func_80021264(func_80068BA4, 1, 4);
    if (task != NULL) {
        *(s32 *)task->data = 0x11;
    }
}

void func_80068CC8(void) {
    s32 *timer = (s32 *)D_800A317C->vals;

    if (*timer != 0) {
        (*timer)--;
        func_80053864(160, D_800A33C4 >> 1, D_800A2C10, 0x800, 0x400, D_800A2A30, D_800A2A48);
    } else {
        func_8001FDE4();
        DrawSync(0);
        VSync(0);
        StopPAD();
        func_80076F04();
        func_800206CC();
        func_8006B188(5);
    }
}

void func_80068D88(void) {
    Unk8003BA6C_Task *task;

    func_80021698(15);
    task = func_80021264(func_80068CC8, 1, 4);
    if (task != NULL) {
        *(s32 *)task->data = 0x11;
    }
}

extern s16 D_801C1ED4[];
extern s16 D_801C1ED6;
extern s16 D_801C1ED8;
extern s16 D_801C1EDA;
extern s16 D_801C1EDC;
extern s16 D_801C1EDE;
extern s16 D_801C1EE4;
extern s16 D_801C1EE6;
extern s16 D_801C1EE8;
extern s16 D_801C1EEA;
extern s16 D_801C1EEC;
extern s16 D_801C1EEE;
extern s16 D_801C1EF2;
extern s16 D_801C1EF4;
extern s16 D_801C1EF6;
extern s16 D_801C1EF8;
extern s16 D_801C1EFA;
extern s16 D_801C1EFC;
extern s16 D_801C1F00;
extern s16 D_801C1F02;

void func_80068DD0(void) {
    D_801C1ED4[0] = 0;
    D_801C1ED6 = 0;
    D_801C1ED8 = 0;
    D_801C1EDA = 0;
    D_801C1EDC = 0;
    D_801C1EDE = 0;
    D_801C1EE4 = 0;
    D_801C1EE6 = 0;
    D_801C1EE8 = 0;
    D_801C1EEA = 0;
    D_801C1EEC = 0;
    D_801C1EEE = 0;
    D_801C1EF2 = 0;
    D_801C1EF4 = 0;
    D_801C1EF6 = 0;
    D_801C1EF8 = 0;
    D_801C1EFA = 0;
    D_801C1EFC = 0;
    D_801C1EFE = 0;
    D_801C1F00 = 0;
    D_801C1F02 = 0;
}

MATRIX *func_80068E80(SVECTOR *rot, MATRIX *m) {
    u16 ax, ay, az;
    s16 cx, sx, cy, sy, cz, sz;
    s32 sxsy, sxcy;

    ax = rot->vx;
    ay = rot->vy;
    sx = D_800854C0[ax & 0xFFF];
    sy = D_800854C0[ay & 0xFFF];
    sxsy = sx * sy;
    cy = D_800854C0[(ay + 0x400) & 0xFFF];
    sxcy = sx * cy;
    az = rot->vz;
    cz = D_800854C0[(az + 0x400) & 0xFFF];
    sz = D_800854C0[az & 0xFFF];
    cx = D_800854C0[(ax + 0x400) & 0xFFF];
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

extern MATRIX *func_80068E80(SVECTOR *r, MATRIX *m);

void func_80069098(SVECTOR *rot, SVECTOR *v, SVECTOR *base, SVECTOR *out) {
    VECTOR tmp;

    func_80068E80(rot, &D_801FB868);
    ApplyMatrix(&D_801FB868, v, &tmp);
    out->vx = base->vx + tmp.vx;
    out->vy = base->vy + tmp.vy;
    out->vz = base->vz + tmp.vz;
}

extern SVECTOR D_800A2FC4;
extern SVECTOR D_800A3194;
extern SVECTOR D_800A349C;
extern VECTOR D_801C1EC4;
extern MATRIX *func_80070C9C(MATRIX *m, VECTOR *v);

void func_8006912C(void) {
    D_800A349C.vx = -D_800A3194.vx;
    D_800A349C.vy = -D_800A3194.vy;
    D_800A349C.vz = -D_800A3194.vz;
    func_80068E80(&D_800A2FC4, &D_801C0B64);
    ApplyMatrix(&D_801C0B64, &D_800A349C, &D_801C1EC4);
    func_80070C9C(&D_801C0B64, &D_801C1EC4);
    SetRotMatrix(&D_801C0B64);
    SetTransMatrix(&D_801C0B64);
}

typedef struct {
    s16 clipX;
    u8 pad[0xDC26];
} Unk800A8094;

extern Unk800A8094 D_800A8094[];
extern u32 *D_800A32E4;
extern void *D_800A3374;
extern void SetDrawArea(DR_AREA *p, RECT *r);
extern void AddPrim(void *ot, void *p);

void func_800691F0(s16 top, s32 bottom) {
    DR_AREA *prim = D_800A3374;
    RECT r;
    u32 *ot;

    r.x = D_800A8094[(s16)(D_800A333C ^ 1)].clipX;
    r.y = top;
    r.w = 320;
    r.h = bottom - top;
    SetDrawArea(prim, &r);
    ot = D_800A32E4 + 0x9FE;
    if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
        AddPrim(ot, prim++);
    }
    D_800A3374 = prim;
}

typedef struct {
    s16 unk0;
    s16 unk2;
    u8 pad4[6];
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
} Unk800692B4;

extern char D_80087CA8[];
extern s16 D_800A2F44;
void func_80070FDC(s32 mask);
void func_8004C19C(s32 level);
s32 func_80054990(void *data, Unk800692B4_Arg *arg);

void func_800692B4(void) {
    Unk800692B4 *d = (Unk800692B4 *)D_800A317C->vals;
    Unk800692B4_Arg arg;

    func_80070FDC(0x200);
    arg.x = 0x302;
    arg.y = 0x4C4;
    arg.val = d->unkC;
    if (d->unk10 < 0x1000) {
        d->unk10 += 0x100;
        func_8004C19C(0x1000 - d->unk10);
    }
    if (d->unkC > 0) {
        d->unkC -= 0x400;
        func_80054990(D_80087CA8, &arg);
    } else {
        D_800A2F44 = 3;
        func_80021554();
    }
    func_80070FDC(0x100);
}

extern SVECTOR D_800A2C18;
extern SVECTOR D_800A2C20;
extern SVECTOR D_800A2C28;
extern SVECTOR D_800A2C30;

void func_8006937C(void) {
    Unk800692B4 *d = (Unk800692B4 *)D_800A317C->vals;
    SVECTOR rot = D_800A2C18;
    SVECTOR v = D_800A2C20;
    SVECTOR base = D_800A2C28;
    Unk800692B4_Arg arg;
    SVECTOR unused;
    SVECTOR end = D_800A2C30;

    func_80070FDC(0x200);
    D_800A2FC4.vz = 0;
    D_800A2FC4.vy = d->unk2;
    D_800A2FC4.vx = 0;
    v.vz = -1000;
    v.vy = -40;
    v.vx = 0;
    func_80069098(&D_800A2FC4, &v, &base, &D_800A3194);
    func_8006912C();
    arg.x = 0x302;
    arg.y = 0x4C4;
    arg.val = d->unkC;
    func_80054990(D_80087CA8, &arg);
    d->unk10 -= 0x200;
    func_8004C19C(0x1000 - d->unk10);
    if (d->unk10 < 0) {
        D_800A2F44 = 2;
        D_800A317C->func = func_800692B4;
        func_80070FDC(0x100);
    }
    func_80070FDC(0x100);
}

typedef struct {
    u8 r, g, b, cd;
} CVECTOR;

extern CVECTOR D_800A2C38;

void func_80069520(void) {
    Unk800692B4 *d = (Unk800692B4 *)D_800A317C->vals;
    SVECTOR rot = D_800A2C18;
    SVECTOR v = D_800A2C20;
    SVECTOR base = D_800A2C28;
    Unk800692B4_Arg arg;
    SVECTOR unused;
    SVECTOR end = D_800A2C30;
    CVECTOR col = D_800A2C38;
    s16 t;

    func_80070FDC(0x200);
    D_800A2FC4.vz = 0;
    D_800A2FC4.vy = d->unk2;
    D_800A2FC4.vx = 0;
    t = d->unkA;
    v.vz = func_800296F8(-1200, -800, t);
    v.vy = func_800296F8(-120, -40, t);
    v.vz = -2000;
    v.vy = -50;
    v.vx = 0;
    if (d->unkE != 0) {
        d->unkE--;
    } else if (d->unkA < 0x1000) {
        d->unkA += 0x40;
    }
    func_80069098(&D_800A2FC4, &v, &base, &D_800A3194);
    func_8006912C();
    if (D_800A2F44 == 1) {
        d->unk10 = 0x1000;
        D_800A317C->func = func_8006937C;
    }
    arg.x = 0x302;
    arg.y = 0x4C4;
    arg.val = d->unkC;
    func_80054990(D_80087CA8, &arg);
    func_80070FDC(0x100);
}

typedef struct {
    u8 pad[0xA];
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
} Unk80069728Vals;

typedef struct {
    char str[8];
} Unk80069728Name;

extern void func_8004C97C(s16 *);
extern void func_80069520(void);

void func_80069728(void) {
    Unk80069728Vals *v = (Unk80069728Vals *)D_800A317C->vals;
    Unk80069728Name name = { "d" };

    v->unkC = 0x7210;
    v->unkA = 0;
    v->unkE = 10;
    v->unk10 = 0;
    func_8004C97C((s16 *)name.str);
    func_8004C97C((s16 *)name.str);
    func_8004C97C((s16 *)name.str);
    D_800A317C->func = func_80069520;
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
    u8 unk10[0x10];
    u8 u4, v4;
    u16 tpage2;
    u8 u5, v5;
    u16 tpage3;
    u8 unk28[0x14];
} Unk801C0964;

extern Unk801C0964 D_801C0964[8];
extern u16 D_8008A808[];

void func_800697C0(void) {
    u16 *clut = D_8008A808;
    s16 i;

    for (i = 0; i < 8; i++) {
        s16 u = (i & 7) << 5;
        s16 v = ((i >> 3) & 7) << 5;

        D_801C0964[i].u0 = u;
        D_801C0964[i].v0 = v;
        D_801C0964[i].u1 = u + 0x1F;
        D_801C0964[i].v1 = v;
        D_801C0964[i].u4 = u + 0x1F;
        D_801C0964[i].v4 = v;
        D_801C0964[i].u5 = u + 0x1F;
        D_801C0964[i].v5 = v;
        D_801C0964[i].u2 = u;
        D_801C0964[i].v2 = v | 0x1F;
        D_801C0964[i].u3 = u + 0x1F;
        D_801C0964[i].v3 = v | 0x1F;
        D_801C0964[i].tpage = GetTPage(0, 0, 0x2C0, 0);
        D_801C0964[i].tpage2 = GetTPage(0, 2, 0x2C0, 0);
        D_801C0964[i].tpage3 = GetTPage(0, 1, 0x2C0, 0);
        D_801C0964[i].clut = GetClut(0x300, *clut++);
    }
}

u8 func_8006994C(u8 *data, s32 len) {
    s32 sum = 5;

    while (len != 0) {
        sum = sum + *data++ + 1;
        len--;
    }
    return sum;
}

u8 func_8006994C(u8 *data, s32 len);

s32 func_80069974(u8 *data, s32 len, u8 *out) {
    s32 n = 0;

    while (len > 0x400) {
        out[n++] = func_8006994C(data, 0x400);
        len -= 0x400;
        data += 0x400;
    }
    if (len != 0) {
        out[n++] = func_8006994C(data, len);
    }
    return n;
}

extern void StartCARD(void);
extern void _bu_init(void);
extern void _card_auto(long val);
extern long D_800A2E8C;
extern long D_800A2E94;
extern long D_800A2E9C;
extern long D_800A2EA4;

void func_80069A14(void) {
    StopPAD();
    StartCARD();
    _bu_init();
    func_8006B3C0();
    D_800A2E8C = OpenEvent(0xF4000001, 0x0004, 0x2000, NULL);
    D_800A2E94 = OpenEvent(0xF4000001, 0x8000, 0x2000, NULL);
    D_800A2E9C = OpenEvent(0xF4000001, 0x0100, 0x2000, NULL);
    D_800A2EA4 = OpenEvent(0xF4000001, 0x2000, 0x2000, NULL);
    func_8006B3D0();
    EnableEvent(D_800A2E8C);
    EnableEvent(D_800A2E94);
    EnableEvent(D_800A2E9C);
    EnableEvent(D_800A2EA4);
    _card_auto(0);
}

extern long D_800A2E8C;
extern long D_800A2E94;
extern long D_800A2E9C;
extern long D_800A2EA4;
extern long TestEvent(long event);
extern long _card_info(long chan);

long func_80069B1C(s16 chan) {
    s32 i = 0;

    if (_card_info(chan) != 0) {
        for (; i < 120; i++) {
            if (TestEvent(D_800A2E8C) == 1) {
                return -1;
            }
            if (TestEvent(D_800A2E94) == 1) {
                return 0;
            }
            if (TestEvent(D_800A2E9C) == 1) {
                return 0;
            }
            if (TestEvent(D_800A2EA4) == 1) {
                return -1;
            }
            VSync(0);
        }
    }
    return 0;
}

extern long CloseEvent(long event);
extern long StartPAD(void);
extern long StopCARD(void);

void func_80069BD4(void) {
    StopCARD();
    CloseEvent(D_800A2E8C);
    CloseEvent(D_800A2E94);
    CloseEvent(D_800A2E9C);
    CloseEvent(D_800A2EA4);
    StartPAD();
}

extern char D_800A389C[];
extern char D_8007B5D4[];
extern int func_80079E58(char *buf, char *fmt, ...);
extern int delete(char *name);

void func_80069C3C(s32 arg0, s32 arg1) {
    func_80079E58(D_800A389C, D_8007B5D4, arg1, arg0);
    delete(D_800A389C);
}

typedef struct {
    char d[64];
} McTitle;

typedef struct {
    char d[32];
} McClut;

typedef struct {
    char d[128];
} McIcon;

typedef struct {
    u8 id0;
    u8 id1;
    u8 type;
    u8 blocks;
    McTitle title;
    u8 pad44[0x1C];
    McClut clut;
    McIcon icon[3];
} McHeader;

typedef struct {
    s32 size;
    u8 sum[0xFC];
} McData;

extern McHeader D_800A357C;
extern McData D_800A377C;
extern char D_8008A828[];
extern McClut D_8008A9E8;
extern McIcon D_8008A868;
extern McIcon D_8008A8E8;
extern McIcon D_8008A968;
extern s32 open(char *name, s32 mode);
extern s32 close(s32 fd);
extern s32 write(s32 fd, void *buf, s32 n);
extern char *strcpy(char *dst, const char *src);

s32 func_80069C84(s32 arg0, u8 *data, s32 size, s32 arg3) {
    s32 n;
    s32 fd;

    func_80020340();
    D_800A357C.id0 = 'S';
    D_800A357C.id1 = 'C';
    D_800A357C.type = 0x13;
    strcpy(D_800A357C.title.d, D_8008A828);
    D_800A357C.clut = D_8008A9E8;
    D_800A357C.icon[0] = D_8008A868;
    D_800A357C.icon[1] = D_8008A8E8;
    D_800A357C.icon[2] = D_8008A968;
    n = size + 0x300;
    n = n / 0x2000 * 0x2000 + ((n & 0x1FFF) ? 0x2000 : 0);
    D_800A357C.blocks = n / 0x2000 + ((n & 0x1FFF) != 0);
    D_800A377C.size = size;
    func_80069974(data, size, D_800A377C.sum);
    func_80079E58(D_800A389C, D_8007B5D4, arg3, arg0);
    fd = open(D_800A389C, 2);
    if (fd >= 0) {
        close(fd);
        func_80020300();
        return 0;
    }
    fd = open(D_800A389C, (D_800A357C.blocks << 16) | 0x200);
    if (fd == -1) {
        func_80020300();
        return 0;
    }
    close(fd);
    fd = open(D_800A389C, 2);
    if (fd == -1) {
        func_80020300();
        return 0;
    }
    if (write(fd, &D_800A357C, 0x200) == 0x200 && write(fd, &D_800A377C, 0x100) == 0x100 && write(fd, data, size) == size) {
        close(fd);
        func_80020300();
        return -1;
    }
    close(fd);
    delete(D_800A389C);
    func_80020300();
    return 0;
}

extern s16 D_800A323C;
extern s16 D_800A337C;
extern void func_8006A290(s32, s16);

void func_8006A108(s32 arg0) {
    D_800A323C = -1;
    func_8006A290(arg0, D_800A337C);
}

extern char D_8007B5E0[];
extern char D_8007B5FC[];
extern char D_8007B618[];
extern char D_8007B634[];

char *func_8006A13C(s16 arg0) {
    if (arg0 == 0) {
        if (D_800A350C->unk178A != 0) {
            return D_8007B5E0;
        }
        return D_8007B5FC;
    }
    if (D_800A350C->unk178A != 0) {
        return D_8007B618;
    }
    return D_8007B634;
}

extern s32 open(char *name, s32 mode);
extern s32 read(s32 fd, void *buf, s32 n);
extern s32 close(s32 fd);

s32 func_8006A1A8(s16 slot) {
    char *name;
    s32 fd;

    if (slot == 0) {
        name = func_8006A13C(0);
    } else {
        name = func_8006A13C(1);
    }
    fd = open(name, 1);
    if (fd == -1) {
        close(fd);
        return 0;
    }
    if (read(fd, &D_800A357C, 0x200) != 0x200) {
        close(fd);
        return 0;
    }
    close(fd);
    return -1;
}

extern u8 D_8008AC28[];

void func_8006A248(Unk80055074 *obj) {
    func_8006A6A8();
    obj->unk18 = (s32)D_8008AC28;
    func_80054FEC(obj);
    func_8001FD58();
    func_80020300();
}

extern long func_8006A920(s16 chan);
extern u8 D_8007B650[];
extern u8 D_8008AB18[];
extern u8 D_8008AD38[];
extern u8 D_8008B068[];
extern u8 D_8008B178[];

void func_8006A290(s32 arg0, s16 mode) {
    Unk80055074 *obj;
    s16 card0;
    s16 card1;
    s16 port;
    s16 ok;

    func_8001FDE4();
    func_80020340();
    func_80069A14();
    obj = (Unk80055074 *)arg0;
    card0 = func_80069B1C(0);
    card1 = func_80069B1C(0x10);
    D_800A337C = mode;
    if (mode == 1) {
        card1 = 0;
    } else if (mode == 2) {
        card0 = 0;
    }
    if (card0 && card1) {
        func_80069BD4();
        obj->unk18 = (s32)D_8008AB18;
    } else if (!card0 && !card1) {
        func_80069BD4();
        obj->unk18 = (s32)D_8008AD38;
    } else {
        port = (card0 == 0) << 4;
        if ((s16)func_8006A920(port) == 0) {
            func_80069BD4();
            obj->unk18 = (s32)D_8008B068;
        } else if (D_800A323C == 0 && (s16)func_8006A1A8(port) != 0) {
            func_80069BD4();
            obj->unk18 = (s32)D_8008B178;
        } else {
            D_800A323C = 0;
            func_8006A6A8();
            func_80069C3C((s32)D_8007B650, port);
            ok = func_80069C84((s32)D_8007B650, (u8 *)D_800A350C, 0x1800, port);
            func_80069BD4();
            if (ok != 0) {
                obj->unk18 = (s32)D_8008AC28;
            } else {
                obj->unk18 = (s32)D_8008AD38;
            }
        }
    }
    func_80054FEC(obj);
    func_8001FD58();
    func_80020300();
}

extern u8 D_801C1B9C[];

void func_8006A468(void) {
    u8 *src = (u8 *)&D_800A350C->players[D_800A350C->unk1780];
    u8 *dst = D_801C1B9C;
    u16 i;

    for (i = 0; i < 0x2F0; i++) {
        *dst++ = *src++;
    }
}

// NON_MATCHING: the original keeps &D_801D2068.unk2E.unk6 in a3 and loads words 5 and 6 after the D_801C1BA6 store, about 100 lines
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/end", func_8006A4C4);
#else
extern u8 D_801C1B9F;
extern u8 D_801C1BA0;
extern u8 D_801C1BA2;
extern u8 D_801C1BA3;
extern u16 D_801C1BA4;
extern s16 D_801C1BA6;
extern u16 D_801C1E2C;
extern u16 D_801C1E2E;
extern u16 D_801C1E30;
extern u16 D_801C1E32;
extern u16 D_801C1E34;
extern s16 D_801D206A;

void func_8006A4C4(void) {
    u16 *pad = (u16 *)&D_801D2068.unk2E.unk6;
    s32 flags = 0;

    func_8006A468();
    if (pad[0] & 8) {
        flags |= -0x8000;
    }
    if (pad[5] & 0x20) {
        flags |= 0x4000;
    }
    if (pad[6] & 0x20) {
        flags |= 0x2000;
    }
    if (pad[7] & 0x20) {
        flags |= 0x1000;
    }
    D_801C1BA4 = D_801D2068.unk0[0];
    D_801C1BA6 = flags | D_801D206A;
    D_801C1BA0 = D_800A307C;
    D_801C1B9F = (pad[0] & 7) + (pad[5] << 3);
    D_801C1BA2 = D_801D2068.unk2E.unk8 + (pad[6] << 3);
    D_801C1BA3 = D_801D2068.unk2E.unk0 + (pad[7] << 3);
    D_801C1B9E = (s16)D_8007C268[D_800A307C].unk0 * 100 / 19;
    D_801C1E2C = D_800A34AC;
    D_801C1E2E = D_800A2EE8;
    D_801C1E30 = D_800A2F2C;
    D_801C1E32 = D_800A2F74;
    D_801C1E34 = D_801D2068.unk2E.unkA;
}
#endif

void func_8006A6A8(void) {
    u8 *dst = (u8 *)&D_800A350C->players[D_800A350C->unk1780];
    u8 *src = D_801C1B9C;
    u16 i;

    for (i = 0; i < 0x2F0; i++) {
        *dst++ = *src++;
    }
}

extern s32 func_8006A72C();

void func_8006A704(s32 arg0, s16 arg1) {
    D_800A337C = arg1;
    func_8006A72C(arg0, 0);
}

typedef struct {
    void *prims[2];
    u8 pad8[8];
    void *buf[2];
    s32 unk18;
} Unk8006A72C;

extern char D_8007B668[];
extern char D_8007B674[];
extern char D_800A2C44[];
extern char D_800A2C4C[];
extern u8 D_8008AA08[];
extern u8 D_8008AF58[];
extern u8 D_8008AE48[];
extern u8 D_800A2A5C[];
extern u8 D_800A2A64[];
extern long format(char *fs);

#define SET_MENU(obj, menu) do { (obj)->unk18 = (s32)(menu); func_80054FEC(obj); } while (0)

s32 func_8006A72C(Unk8006A72C *obj, s32 unused) {
    char buf[128];
    s16 i = 3;
    s16 card0;
    s16 card1;
    long r;

    do {
        func_80055D9C();
        D_800A30A4 = (Unk8002CE64_Prim *)obj->buf[D_800A333C];
        D_800A3374 = obj->prims[D_800A333C];
        func_80053864(160, 90, D_8007B668, 0x800, 0x400, D_800A2A5C, D_800A2A64);
        func_80053864(160, 120, D_8007B674, 0x800, 0x400, D_800A2A5C, D_800A2A64);
    } while (i--);
    func_8001FDE4();
    func_80069A14();
    card0 = func_80069B1C(0);
    card1 = func_80069B1C(0x10);
    if (D_800A337C == 1) {
        card1 = 0;
    } else if (D_800A337C == 2) {
        card0 = 0;
    }
    if (!card0 && !card1) {
        goto fail;
    }
    if (card0 && card1) {
        func_80069BD4();
        SET_MENU(obj, D_8008AA08);
        func_8001FD58();
        return 0;
    }
    if (card0) {
        r = format(D_800A2C44);
    } else {
        r = format(D_800A2C4C);
    }
    if (r) {
        SET_MENU(obj, D_8008AF58);
        func_8001FD58();
        func_80069BD4();
        return -1;
    }
fail:
    func_80069BD4();
    SET_MENU(obj, D_8008AE48);
    func_8001FD58();
    return 0;
}

INCLUDE_SDATA("asm/dh1/nonmatchings/end", D_800A2C44);

INCLUDE_SDATA("asm/dh1/nonmatchings/end", D_800A2C4C);

INCLUDE_SDATA("asm/dh1/nonmatchings/end", D_800A2C54);

INCLUDE_SDATA("asm/dh1/nonmatchings/end", D_800A2C5C);

INCLUDE_SDATA("asm/dh1/nonmatchings/end", D_800A2C64);

INCLUDE_SDATA("asm/dh1/nonmatchings/end", D_800A2C6C);

INCLUDE_SDATA("asm/dh1/nonmatchings/end", D_800A2C74);

INCLUDE_SDATA("asm/dh1/nonmatchings/end", D_800A2C7C);

INCLUDE_SDATA("asm/dh1/nonmatchings/end", D_800A2C84);

INCLUDE_SDATA("asm/dh1/nonmatchings/end", D_800A2C8C);

extern long D_800A2EAC;
extern long D_800A2EB4;
extern long D_800A2EBC;
extern long D_800A2EC4;
extern long TestEvent(long event);
extern long _card_info(long chan);
extern long _card_read(long chan, long block, unsigned char *buf);

long func_8006A920(s16 chan) {
    unsigned char buf[128];
    s32 i = 120;

    func_8006B3C0();
    D_800A2EAC = OpenEvent(0xF0000011, 0x0004, 0x2000, NULL);
    D_800A2EB4 = OpenEvent(0xF0000011, 0x8000, 0x2000, NULL);
    D_800A2EBC = OpenEvent(0xF0000011, 0x0100, 0x2000, NULL);
    D_800A2EC4 = OpenEvent(0xF0000011, 0x2000, 0x2000, NULL);
    func_8006B3D0();
    EnableEvent(D_800A2EAC);
    EnableEvent(D_800A2EB4);
    EnableEvent(D_800A2EBC);
    EnableEvent(D_800A2EC4);
    buf[0] = 0;
    _card_read(chan, 0, buf);
    while (i--) {
        VSync(0);
    }
    if (_card_info(chan) != 0) {
        for (; i < 600; i++) {
            if (TestEvent(D_800A2EAC) == 1) {
                break;
            }
            if (TestEvent(D_800A2EB4) == 1) {
                break;
            }
            if (TestEvent(D_800A2EBC) == 1) {
                break;
            }
            if (TestEvent(D_800A2EC4) == 1) {
                break;
            }
            VSync(0);
        }
    }
    CloseEvent(D_800A2EAC);
    CloseEvent(D_800A2EB4);
    CloseEvent(D_800A2EBC);
    CloseEvent(D_800A2EC4);
    if (buf[0] != 'M' || buf[1] != 'C') {
        return 0;
    }
    return -1;
}

void func_8006AB6C(void);

void func_8006AB40(void) {
    func_80021264(func_8006AB6C, 1, 0);
}

extern Unk80045164 *D_801FBDC8[];

void func_8006AB6C(void) {
    Unk8002A35C *player;
    Unk80045164 *a;
    Unk80045164 *b;
    s16 i;
    s16 j;
    s32 dist;

    if (D_801F7D50.unk0 == NULL) {
        return;
    }
    player = (Unk8002A35C *)D_801F7D50.unk0->vals;
    for (i = 0; i < 0x80; i++) {
        a = D_801FBDC8[i];
        if (a == NULL) {
            continue;
        }
        if (a->unk28 == 0 || a->unk28 == 4 || (a->unk154 != 0 && a->unk28 != 0x12)) {
        hide:
            a->unk15C = 0;
        } else {
            dist = func_8002A35C(player, &a->pos);
            a->unk15C = -1;
            for (j = 0; j < 0x80; j++) {
                b = D_801FBDC8[j];
                if (b == NULL || j == i) {
                    continue;
                }
                if (b->unk28 == 0 || b->unk28 == 4) {
                    continue;
                }
                if (func_8002A35C(&b->pos, player) < dist && func_8002A35C(&b->pos, &a->pos) <= dist) {
                    if (func_80043930((Unk80043930 *)a, (Unk80043930 *)player, (Unk80043930 *)b) < 0x400) {
                        goto hide;
                    }
                }
            }
        }
    }
}

extern int CdReadSync(int mode, u8 *result);
extern int VSync(int mode);
extern int printf(const char *fmt, ...);
extern char D_8007B684[];

s32 func_8006AD2C(void) {
    s16 frames;
    s16 status;

    frames = 0;
retry:
    status = CdReadSync(1, 0);
    if (status == 0) {
        return 1;
    }
    if (status == -1) {
        return 0;
    }
    VSync(0);
    if (++frames < 601) {
        goto retry;
    }
    printf(D_8007B684);
    return 0;
}

typedef struct {
    u32 pc0;
    u32 gp0;
    u32 t_addr;
    u32 t_size;
    u32 d_addr;
    u32 d_size;
    u32 b_addr;
    u32 b_size;
    u32 s_addr;
    u32 s_size;
    u32 sp, fp, gp, ret, base;
} EXEC;

typedef struct {
    char key[8];
    u32 text;
    u32 data;
    EXEC exec;
    char title[60];
} XF_HDR;

extern XF_HDR D_801F7F24;

extern int CdControlB(unsigned char com, unsigned char *param, unsigned char *result);
extern int CdRead(int sectors, u32 *buf, int mode);
extern int CdPosToInt(CdlLOC *p);
extern CdlLOC *CdIntToPos(int i, CdlLOC *p);
extern char D_8007B690[];
extern char D_8007B6A8[];
extern char D_8007B6C4[];
extern char D_8007B6DC[];

typedef struct {
    u8 data[sizeof(XF_HDR)];
} Unk8006ADB0;

int func_8006ADB0(void) {
    CdlFILE file = *(CdlFILE *)0x80012804;
    u32 *p;

    printf(D_8007B690, file.pos.minute, file.pos.second, file.pos.track, file.pos.sector);
    if (CdControlB(2, (u8 *)&file.pos, 0) == 0) {
        return 0;
    }
    if (CdRead(1, (u32 *)0x80013000, 0x80) == 0) {
        return 0;
    }
    if ((s16)func_8006AD2C() == 0) {
        return 0;
    }
    *(Unk8006ADB0 *)&D_801F7F24 = *(Unk8006ADB0 *)0x80013000;
    CdIntToPos(CdPosToInt(&file.pos) + 1, &file.pos);
    if (D_801F7F24.exec.t_addr != 0x80013000) {
        return 0;
    }
    printf(D_8007B6A8, D_801F7F24.exec.t_addr, D_801F7F24.exec.s_addr);
    for (p = (u32 *)D_801F7F24.exec.t_addr; p < (u32 *)D_801F7F24.exec.s_addr; p++) {
        *p = 0;
    }
    printf(D_8007B6C4);
    if (CdControlB(2, (u8 *)&file.pos, 0) == 0) {
        return 0;
    }
    printf(D_8007B6DC);
    if (CdRead((D_801F7F24.exec.t_size + 0x7FF) >> 11, (u32 *)D_801F7F24.exec.t_addr, 0x80) == 0) {
        return 0;
    }
    if ((s16)func_8006AD2C() == 0) {
        return 0;
    }
    printf("Loaded\n");
    return 1;
}

INCLUDE_SDATA("asm/dh1/nonmatchings/end", D_800A2C9C);

INCLUDE_SDATA("asm/dh1/nonmatchings/end", D_800A2CAC);

INCLUDE_SDATA("asm/dh1/nonmatchings/end", D_800A2CB4);

INCLUDE_SDATA("asm/dh1/nonmatchings/end", D_800A2CB8);

INCLUDE_SDATA("asm/dh1/nonmatchings/end", D_800A2CBC);

INCLUDE_SDATA("asm/dh1/nonmatchings/end", D_800A2CC0);

INCLUDE_SDATA("asm/dh1/nonmatchings/end", D_800A2CC4);

INCLUDE_SDATA("asm/dh1/nonmatchings/end", D_800A2CCC);

INCLUDE_SDATA("asm/dh1/nonmatchings/end", D_800A2CD0);

INCLUDE_SDATA("asm/dh1/nonmatchings/end", D_800A2CD4);

INCLUDE_SDATA("asm/dh1/nonmatchings/end", D_800A2CD8);

INCLUDE_SDATA("asm/dh1/nonmatchings/end", D_800A2CDC);

INCLUDE_SDATA("asm/dh1/nonmatchings/end", D_800A2CE0);

INCLUDE_SDATA("asm/dh1/nonmatchings/end", D_800A2CE4);

INCLUDE_SDATA("asm/dh1/nonmatchings/end", D_800A2CE8);

INCLUDE_SDATA("asm/dh1/nonmatchings/end", D_800A2CEC);

INCLUDE_SDATA("asm/dh1/nonmatchings/end", D_800A2CF0);

extern int CdSync(int mode, unsigned char *result);

void func_8006B03C(void) {
    u8 result[8];

    CdSync(0, result);
    CdControl(10, 0, result);
    CdSync(0, result);
}

extern char D_8007B6FC[];
extern char D_8007B708[];
extern int ResetCallback(void);
extern int func_8006ADB0(void);
extern int VSyncCallback(void (*f)(void));
extern void func_8006B03C(void);
extern int ResetGraph(int mode);
extern void PadStop(void);
extern long Exec(EXEC *exec, long argc, char **argv);
extern int CdReset(int mode);

void func_8006B07C(s16 next) {
    s32 *index = (s32 *)0x80012800;
    s16 i;

    ResetCallback();
    func_8003E3CC();
    while (1) {
        if (func_8006ADB0()) {
            printf(D_8007B6FC);
            VSyncCallback(0);
            for (i = 0; i < 60; i++) {
                VSync(0);
            }
            func_800206CC();
            func_8006B03C();
            ResetGraph(3);
            PadStop();
            D_801F7F24.exec.s_addr = 0x8001D4F0;
            D_801F7F24.exec.s_size = 0;
            *index = next;
            func_8006B3C0();
            Exec(&D_801F7F24.exec, 0, 0);
            printf(D_8007B708);
        }
        CdReset(0);
    }
}

extern void func_8006B3E0(s32);

void func_8006B188(s16 arg0) {
    func_8006B3E0(0x801FFF00);
    func_8006B07C(arg0);
}
