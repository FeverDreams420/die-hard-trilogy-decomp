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

void func_8005CD64(Unk8005B554 *obj) {
}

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

// NON_MATCHING: case 2 reads unk2C once (original: lhu for the unk4C store, lh for the switch) and keeps 3 in a1 (about 9 lines)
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
    s16 s;
    func_80062F8C(self->unk0, self->unk2);
    self->unk0 += 8;
    func_800627B8();
    func_8004983C();
    func_800544F8(0xA0, 0x22, D_801D2068.unk0[0], 0x600, 0x4B0, D_800A2A48, D_800A2A30, 8);
    if (D_800A2F54 == 6) {
        func_8005F92C();
        if (*D_800A343C & 0x800) {
            D_801D2068.unk0[0] = self->unk50;
            D_801D2068.unk0[1] = 0;
            func_8005EB14();
            D_800A317C->func = func_8005EC74;
        }
    }
    switch (self->unk42) {
    case 4:
        self->unk48 = 0x10;
        s = D_800854C0[((self->unk30 << 5) + 0x400) & 0xFFF];
        s = abs(s);
        c4.c[0] = func_800296F8(0xC8, c4.c[0], s);
        c4.c[1] = func_800296F8(0, c4.c[1], s);
        c4.c[2] = func_800296F8(0, c4.c[2], s);
        s = D_800854C0[((self->unk30 << 5) + 0x800) & 0xFFF];
        s = abs(s);
        c5.c[0] = func_800296F8(0xC8, c5.c[0], s);
        c5.c[1] = func_800296F8(0, c5.c[1], s);
        c5.c[2] = func_800296F8(0, c5.c[2], s);
        switch (D_800A346C) {
        case 5:
            func_80053864(0xA0, 0x44, "GAME COMPLETION", 0x5DC, 0x3E8, c3.c, c2.c);
            goto draw;
        case 0:
        case 4:
            func_80053864(0xA0, 0x44, "LEVEL COMPLETION", 0x5DC, 0x3E8, c3.c, c2.c);
        draw:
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
            self->unk1E = 1;
            self->unk42 = 3;
            self->unk30 = 10;
            self->unk22 = 0;
            self->unk4C = (u16)self->unk2C;
            switch (self->unk2C) {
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
                self->unk2C = self->unk42;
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
    Unk8004A7E8_Prim *q;
    u8 *tex;
    u32 *ot;
    s16 sxy[2];
    s32 otz;
    s32 shade;
    s16 size;
    s16 z;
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
    z = otz;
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
                size = (obj->size[i] * D_800A33B4) / z;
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
                    *(s16 *)&p->uv3 = *(u16 *)(tex + 0xCF0);
                    setcode(p, 0x2C);
                    setlen(p, 9);
                    p->r0 = shade;
                    p->g0 = shade;
                    p->b0 = shade;
                    setSemiTrans(p, 1);
                    ot = D_800A32E4 + D_800A326C;
                    if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                        q = p++;
                        prim++;
                        AddPrim(ot, q);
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
    s32 x;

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
    x = (u16)d->unk0 + 1;
    dy = y - d->unk2;
    dy >>= 1;
    x += ABS(dy);
    d->unk0 = x;
    if (d->unk2 < 0xC8) {
        d->unk2 = 0xC8;
    }
    if (d->unk2 > d->unk6 && d->unkC >= -0x3F) {
        d->unkC--;
    }
    if (d->unk2 < d->unk6 && d->unkC < 0x40) {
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

void func_800620A8(pos, arg1, arg2, arg3, arg4)
SVECTOR *pos;
s16 arg1;
s32 arg2;
u16 arg3;
s16 arg4;
{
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
        arg1 = mesh->count;
        f = mesh->faces;
        while (arg1-- != 0) {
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

INCLUDE_DATA("asm/dh1/nonmatchings/end", D_80085370);

INCLUDE_DATA("asm/dh1/nonmatchings/end", D_80085388);

INCLUDE_DATA("asm/dh1/nonmatchings/end", D_80085398);

INCLUDE_DATA("asm/dh1/nonmatchings/end", D_8008539C);

INCLUDE_DATA("asm/dh1/nonmatchings/end", D_800854C0);

INCLUDE_DATA("asm/dh1/nonmatchings/end", D_800874C0);

INCLUDE_DATA("asm/dh1/nonmatchings/end", D_80087A88);

INCLUDE_DATA("asm/dh1/nonmatchings/end", D_80087B98);

INCLUDE_DATA("asm/dh1/nonmatchings/end", D_80087CA8);

INCLUDE_DATA("asm/dh1/nonmatchings/end", D_800896A8);

INCLUDE_DATA("asm/dh1/nonmatchings/end", D_8008A708);

INCLUDE_DATA("asm/dh1/nonmatchings/end", D_8008A808);

INCLUDE_DATA("asm/dh1/nonmatchings/end", D_8008A828);

INCLUDE_DATA("asm/dh1/nonmatchings/end", D_8008A868);

INCLUDE_DATA("asm/dh1/nonmatchings/end", D_8008A8E8);

INCLUDE_DATA("asm/dh1/nonmatchings/end", D_8008A968);

INCLUDE_DATA("asm/dh1/nonmatchings/end", D_8008A9E8);

INCLUDE_DATA("asm/dh1/nonmatchings/end", D_8008AA08);

INCLUDE_DATA("asm/dh1/nonmatchings/end", D_8008AB18);

INCLUDE_DATA("asm/dh1/nonmatchings/end", D_8008AC28);

INCLUDE_DATA("asm/dh1/nonmatchings/end", D_8008AD38);

INCLUDE_DATA("asm/dh1/nonmatchings/end", D_8008AE48);

INCLUDE_DATA("asm/dh1/nonmatchings/end", D_8008AF58);

INCLUDE_DATA("asm/dh1/nonmatchings/end", D_8008B068);

INCLUDE_DATA("asm/dh1/nonmatchings/end", D_8008B178);

INCLUDE_DATA("asm/dh1/nonmatchings/end", D_8008B288);

INCLUDE_DATA("asm/dh1/nonmatchings/end", D_8008B294);

INCLUDE_DATA("asm/dh1/nonmatchings/end", D_8008B2A4);

INCLUDE_DATA("asm/dh1/nonmatchings/end", D_8008B2B4);

INCLUDE_DATA("asm/dh1/nonmatchings/end", D_8008B2C4);

INCLUDE_DATA("asm/dh1/nonmatchings/end", D_8008B2D0);

INCLUDE_DATA("asm/dh1/nonmatchings/end", D_8008B2DC);

INCLUDE_DATA("asm/dh1/nonmatchings/end", D_8008B2E8);

INCLUDE_DATA("asm/dh1/nonmatchings/end", D_8008B2F4);

INCLUDE_DATA("asm/dh1/nonmatchings/end", D_8008B304);

INCLUDE_DATA("asm/dh1/nonmatchings/end", D_8008B314);

INCLUDE_DATA("asm/dh1/nonmatchings/end", D_8008B324);

INCLUDE_DATA("asm/dh1/nonmatchings/end", D_8008B330);

INCLUDE_DATA("asm/dh1/nonmatchings/end", D_8008B33C);

INCLUDE_DATA("asm/dh1/nonmatchings/end", D_8008B348);

INCLUDE_DATA("asm/dh1/nonmatchings/end", D_8008B354);

INCLUDE_DATA("asm/dh1/nonmatchings/end", D_8008B360);

INCLUDE_DATA("asm/dh1/nonmatchings/end", D_8008B36C);
