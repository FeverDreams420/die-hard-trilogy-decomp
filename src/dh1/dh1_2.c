#include "common.h"
#include "gte.h"
#include "psyq/libspu.h"

struct ModelHdr;
struct Unk80045164;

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
#define setPolyFT4(p) setlen(p, 9), setcode(p, 0x2C)
typedef struct {
    s16 x, y, w, h;
} RECT;
extern int ResetCallback(void);
void func_800206CC(void);
extern int ResetGraph(int mode);
extern void SetDispMask(s32 mask);
extern int DrawSyncCallback(void (*func)(void));
extern void func_80070FBC(s32 a, s32 b);
void func_80070FDC(s32 mask);
extern s32 DrawSync(s32 mode);
extern int VSync(int mode);
extern s32 ClearImage(RECT *rect, u8 r, u8 g, u8 b);
extern int CdInit(void);
void func_8003E474(void);
extern u32 *ClearOTagR(u32 *ot, s32 n);
extern void StopPAD(void);
extern s16 D_800A3334, D_800A33B4, D_800A33C4, D_800A2FE4, D_800A2FF4;
extern u32 D_800A80E8[];
extern u32 D_800B5D10[];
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
extern s16 D_800A3514, D_800A33BC, D_800A33D4;
extern s16 D_801C1ED4[];
extern s16 D_801C1EE2, D_801C1EE0, D_801C1EEC;
extern Unk801C1EF0 D_801C1EF0;
typedef struct {
    u32 tag;
    u32 code[15];
} DR_ENV;
typedef struct {
    RECT clip;
    s16 ofs[2];
    RECT tw;
    u16 tpage;
    u8 dtd;
    u8 dfe;
    u8 isbg;
    u8 r0, g0, b0;
    DR_ENV dr_env;
} DRAWENV;
typedef struct {
    RECT disp;
    RECT screen;
    u8 isinter;
    u8 isrgb24;
    u8 pad0;
    u8 pad1;
} DISPENV;
typedef struct {
    DISPENV disp;
    DRAWENV draw;
    u32 ot[0xA00];
    void *prims;
    void *unk2874;
    u8 buf[0xB3B0];
} Unk800A8078;
extern Unk800A8078 D_800A8078[2];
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
extern void func_8003E77C(void *, s32);
extern void *D_800A33E4;
extern u8 *D_800A3304;
extern void (*D_800A34A4)(void);
extern void func_8003E4E8(void);
extern s16 D_800A2F44;
extern void *D_801F7D24;
extern void func_80053770(void);
extern s16 func_80054C70(struct ModelHdr *m, s32 center);
extern void LoadTPage(void *pix, s32 tp, s32 abr, s16 x, s32 y, s32 w, s32 h);
extern s16 D_800A2F0C;
extern s16 D_800A2FEC;
extern s16 D_800A333C;
extern volatile s32 D_800A31F4;
extern void func_8003FCC8(void);
extern void *func_8003E414(void *, s16);
extern void *func_8003219C(void *, void *);
extern void func_8003E85C(void);
extern void func_800403C8(void);
extern s16 D_800A34C4;
extern s16 D_800A322C;
extern s16 D_800A304C;
extern s16 D_800A303C;
extern s32 D_800A301C;
extern s16 D_800C38C8[];
extern s16 D_800A3184;
void func_80056918(void);
void func_800569DC(void);
void func_8004BDD0(void);
void func_8004DFD0(void);
void func_800411E4(void);
void func_800498B0(void);
void func_80051960(void);
void func_8003BB9C(void);
void func_8003BFA8(void);
void func_800509D0(void);
void func_8004983C(void);
extern void func_8006B370(unsigned long spec);
extern void func_8006A4C4(void);
void func_8003BB20(void);
void func_80020D60(void);
void func_8005010C(s32 vol, s32 pan);
void func_8001ED6C(void);
extern s32 D_800A30DC;
extern volatile u16 D_800A32AC[];
extern s32 D_800A339C;
extern s16 D_800A356C;
extern void func_80050738(s32 arg0);
extern void func_80052E18(s32 arg0);
extern Unk8002CE64_Prim *D_800A30A4;
extern Unk8002CE64_Prim *D_800A31C4;
extern void *D_800A3374;
extern u32 *D_800A32E4;
extern s32 func_8006B350(unsigned long spec);
extern DISPENV *PutDispEnv(DISPENV *env);
extern DRAWENV *PutDrawEnv(DRAWENV *env);
extern void DrawOTag(u32 *ot);
int func_800201A0(void);
extern u16 func_8004FB10(void);
void func_8001F778(void);
extern s16 D_801C0B44[];
extern long OpenEvent(unsigned long desc, long spec, long mode, long (*func)());
void func_8001FDE4(void);
void *func_8001FE84(s32 size);
extern void func_80050758(void);
extern void func_8004FB38(void);
extern void func_8004FFE0(int volume, int pan);
extern s32 func_800504F0(s32, void *);
typedef struct {
    u16 unk0;
    char name[6];
    char *desc;
} Unk8007C268;
extern Unk8007C268 D_8007C268[];
extern volatile u16 D_800A343C[];
extern void func_80053864(s32 x, s32 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);
extern int CdGetToc(u8 (*loc)[4]);
extern int CdControlB(unsigned char com, unsigned char *param, unsigned char *result);
void func_80020300(void);
void func_80020340(void);
extern int CdControl(unsigned char com, unsigned char *param, unsigned char *result);
void func_80020468(void);
extern u8 D_800A2A30[];
extern u8 D_800A2A3C[];
extern volatile u16 D_800A30F4[];
extern volatile u16 D_800A34CC[];
extern volatile u16 D_800A31A4[];
void func_8002076C(void);
extern volatile u16 D_800A3144[];
extern volatile u16 D_800A2F9C[];
extern volatile u16 D_800A316C[];
void func_800207DC(void);
extern u8 D_800A2A34[];
struct Task *func_80021358(void (*fn)(), s16 flags, s16 size);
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
extern s16 D_800A2A20;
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
extern struct Unk80045164 *D_801FBDC8[];
extern s16 D_800A3174;
extern s16 func_80039458();
extern void func_80043498(s16 n, s16 side);
extern struct Task *volatile D_801F7D44;
extern u8 *D_800A3474;
extern s16 D_800A2A22;
extern void func_8004379C(short id, SVECTOR *out);
extern s16 func_80023E80(void *obj, s32 *a, s32 *b);
extern MATRIX *func_80023660(SVECTOR *r, MATRIX *m);
extern Unk8003BA6C_Task *D_801F7D3C[];
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    s16 w, h;
} TILE;
extern int CdRead(int sectors, u32 *buf, int mode);
extern void SetTile(TILE *p);
typedef struct {
    u8 pad0[0x12];
    u16 flags;
} Unk80032344_Face;
typedef struct {
    Unk80032344_Face *faces;
    void (*unk4)();
    u8 unk8;
    u8 unk9;
    s16 unkA;
} GridCell;
typedef struct {
    s16 unk0;
    u16 x;
    u16 z;
    u16 w;
    u16 h;
    u16 unkA;
    u16 unkC;
    u16 unkE;
    u8 pad10[4];
    s32 nfaces;
    s32 nverts;
    GridCell *cells;
    void *faces;
    u8 pad24[4];
    void *verts;
} Grid;
extern Grid D_800A79F0;
extern s16 D_800A2F3C;
typedef struct {
    s32 end;
    u8 pad4[0xDC24];
} Unk800AA8EC;
extern Unk800AA8EC D_800AA8EC[];
typedef struct {
    SVECTOR *v[4];
    u16 tex;
    u8 type;
    s8 clut;
} Unk80022D60_Face;
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
    u16 uv0;
    u16 clut;
    s32 xy1;
    u32 uv1;
    s32 xy2;
    u16 uv2;
    u16 pad;
} Unk80022D60_FT3;
extern s32 D_800A2EFC;
extern s32 D_800A326C;
extern s32 D_800A3394;
extern void *D_800A3154;
extern s32 func_800292FC(void);
extern s32 func_800293A4(void);
extern s32 RotNclip3(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, s32 *sxy0, s32 *sxy1, s32 *sxy2, s32 *p, s32 *otz, s32 *flag);
extern s32 RotNclip4(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, SVECTOR *v3, s32 *sxy0, s32 *sxy1, s32 *sxy2, s32 *sxy3, s32 *p, s32 *otz, s32 *flag);
extern s32 RotTransPers3(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, s32 *sxy0, s32 *sxy1, s32 *sxy2, s32 *p, s32 *flag);
extern s32 RotTransPers4(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, SVECTOR *v3, s32 *sxy0, s32 *sxy1, s32 *sxy2, s32 *sxy3, s32 *p, s32 *flag);
extern void AddPrim(void *ot, void *p);
extern unsigned short D_801FC0D8[16];
extern void SetFarColor(long r, long g, long b);
extern int func_800296F8(s32 a, s32 b, s32 t);
void func_80023270(unsigned short *src, s16 t, u8 r, u8 g, u8 b, s32 unused);
void func_80023400(unsigned short *src);
extern s16 D_800854C0[];
MATRIX *func_80023C7C(SVECTOR *r, MATRIX *m);
extern u16 D_800A79F2;
extern u16 D_800A79F4;
extern u16 D_800A79FE;
extern u16 *D_800A2F5C;
void func_800241BC(s16 *a, s16 *b, s16 t, s16 *out);
typedef struct {
    int *p;
    int pad[3];
} Entry16;
extern Entry16 *D_800A353C;
#ifdef NON_MATCHING
extern SVECTOR D_800A34B4;
extern SVECTOR D_800A3544;
extern VECTOR D_801F74C0;
extern MATRIX D_801FB868;
extern MATRIX *func_80023C7C(SVECTOR *r, MATRIX *m);
extern s32 func_80028B04();
#endif
extern void *D_800A310C;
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
void func_80024A2C(Obj80024D00 *src, Obj80024D00 *dst);
typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    u8 unkA;
    u8 padB;
} Unk800A30B4;
extern Unk800A30B4 *D_800A30B4;
extern s16 D_800A324C;
void func_80024D00(Obj80024D00 *obj);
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
s16 func_80024EF0(Anim *anim);
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad1E;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad26;
} Unk80029944_FT4;
#ifdef NON_MATCHING
extern Entry16 *D_800A353C;
extern Unk8002A35C D_800A2A10;
extern u8 *D_800A2FAC;
extern Unk8002CE64_Prim *D_800A30A4;
extern MATRIX *MulMatrix2(MATRIX *m0, MATRIX *m1);
extern s32 RotTrans(SVECTOR *v, VECTOR *r, s32 *flag);
extern s32 RotTransPers(SVECTOR *v, s32 *sxy, s32 *p, s32 *flag);
extern s32 SquareRoot0(s32 a);
extern void SetPolyFT4(void *p);
extern void SetSemiTrans(void *p, s32 abe);
s16 func_8002501C(void *obj, void *model, s16 fade, s32 shadow, Anim *animp);
#endif
extern s32 SquareRoot0(s32 a);
s32 func_80028B04(Unk8002A35C *a, Unk8002A35C *b);
s32 func_8002A35C(Unk8002A35C *a, Unk8002A35C *b);
extern Unk8002A35C D_800A2A10;
void func_80028E14(Unk8002A35C *from, Unk8002A35C *to, Unk8002A35C *out);
typedef struct {
    SVECTOR *v[4];
    u16 tex;
    u8 unk12;
    s8 clut;
} Unk8002DB90_Face;
extern MATRIX D_801FB868;
extern MATRIX *MulMatrix2(MATRIX *m0, MATRIX *m1);
extern s32 D_801D70F0[];
#ifdef NON_MATCHING
s32 func_800292FC(void);
s32 func_800293A4(void);
int func_800296F8(s32 a, s32 b, s32 t);
#endif
extern MATRIX *ScaleMatrix(MATRIX *m, VECTOR *v);
extern struct {
    struct Task *unk0;
} D_801F7D50;
#ifdef NON_MATCHING
extern s16 D_800A315C;
extern s16 D_800A329C;
extern s16 D_800A327C;
extern s16 D_800A3174;
extern s16 D_800A33C4;
extern s16 D_800A3334;
extern s32 D_800A326C;
extern s32 D_800A2EFC;
extern s32 D_800A3394;
extern struct Unk80045164 *D_801FBDC8[];
extern void func_80070FBC(s32 a, s32 b);
extern u16 GetClut(s32 x, s32 y);
extern u16 GetTPage(s32 tp, s32 abr, s32 x, s32 y);
extern s32 RotTransPers4(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, SVECTOR *v3, s32 *sxy0, s32 *sxy1, s32 *sxy2, s32 *sxy3, s32 *p, s32 *flag);
#endif
extern s16 D_800A327C;
void func_8002A270(Unk8002A35C *pos, s16 color);
s32 func_8002A3C4(Unk8002A35C *a, Unk8002A35C *b);
void func_8002A40C(void);
typedef struct {
    u32 tag;
    u32 code[2];
} DR_MODE;
#ifdef NON_MATCHING
extern Unk801C1EF0 D_801C1EF0;
extern s16 D_800A2FE4;
extern s16 D_800A2FF4;
extern void func_80028E14(Unk8002A35C *from, Unk8002A35C *to, Unk8002A35C *out);
extern void AddPrims(void *ot, void *p0, void *p1);
extern void SetDrawMode(DR_MODE *p, s32 dfe, s32 dtd, s32 tpage, RECT *tw);
extern void PushMatrix(void);
extern void PopMatrix(void);
#endif
extern void SetSemiTrans(void *p, s32 abe);
#ifdef NON_MATCHING
void func_800308F8(Unk8002DB90_Face *f);
#endif
void func_80030EA4(Unk8002DB90_Face *f);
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
extern s16 func_8002501C(void *obj, void *model, s16 fade, s32 arg3, Anim *anim);
extern void AddPrims(void *ot, void *p0, void *p1);
extern void func_80031ED0(SVECTOR *pos, SVECTOR *rot, s16 color);
extern void func_800430AC(Obj *o, s16);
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
void func_80041C48(Unk800436E4_Probe *probe);
void func_80042570(Unk800436E4_Probe *probe);
typedef struct {
    s16 x, y, z;
    u8 pad6[0x8E];
    Unk800436E4_Probe probe;
    u8 padCC[0x88];
    s16 unk154;
} Unk8003146C;
void func_80041104();
void func_8003146C(Unk8003146C *obj);
s32 func_800437C8(s32 value, s32 target, s32 step);
extern u8 D_8008011C[];
extern s16 func_80043814(s32 from, s32 to, s32 step);
extern void func_80051778(s16 id, s16 flag);
extern const s16 D_8007C560[];
s16 func_80031C58(Anim *anim);
extern void PushMatrix(void);
extern void PopMatrix(void);
extern void LoadAverageShort12(SVECTOR *v0, SVECTOR *v1, s32 p0, s32 p1, SVECTOR *v2);
extern MATRIX *RotMatrix(SVECTOR *r, MATRIX *m);
extern s32 RotTransPers(SVECTOR *v0, s32 *sxy, s32 *p, s32 *flag);
extern s16 D_801D72F0[];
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
extern void func_800308F8();
extern s16 func_80050974(SVECTOR *pos, s32 arg1);
extern s16 func_800508F0(SVECTOR *pos);
extern s32 func_8004FB78(s32 *params);
void func_8004DE24(Unk80032344 *obj, s16 arg1);
void func_80042538(Obj *o);
#ifdef NON_MATCHING
extern void func_80056ADC(SVECTOR *v, s16 arg1);
#endif
extern void SetDrawMode();
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    char pad6[4];
    s16 unkA;
    char padC[4];
    s16 unk10;
    s16 unk12;
    s16 unk14;
    char pad16[2];
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    char pad24[4];
    s16 unk28;
    s16 unk2A;
    s16 unk2C;
    s16 unk2E;
    char pad30[2];
    s16 unk32;
    s16 unk34;
    s8 unk36;
    u8 unk37;
} Unk80041178;
typedef struct {
    s16 id;
    s16 pad2;
    Unk80041178 *obj;
} Unk80041178Entry;
typedef struct {
    s16 count;
    s16 pad2;
    Unk80041178Entry entries[1];
} Unk80041178List;
extern struct {
    char pad0[0x1C];
    Unk80041178List *list;
} *D_801F7D28;
extern SVECTOR D_800A34B4;
int abs(int);
typedef struct {
    u8 *data;
    s16 used[10];
    s16 count;
    s16 timer;
    s16 state;
    s16 pad1E;
    s16 left;
} Unk8003516C_Faces;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad6;
    s16 rx;
    s16 ry;
    s16 rz;
    s16 padE;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    u8 pad1C[0x10];
    Unk8003516C_Faces faces;
} Unk8003516C;
void func_8003516C(Unk8003516C *obj);
typedef struct {
    SVECTOR *parts[4];
    u8 pad10[4];
    SVECTOR part[4];
    u8 pad34[0x12];
    s16 unk46;
    s16 unk48;
    s16 type;
} Unk800358F0_Parts;
typedef struct {
    SVECTOR pos;
    SVECTOR rot;
    s32 scale[3];
    u8 pad1C[4];
    s32 unk20;
    u8 pad24[4];
    u16 unk28;
    u8 pad2A[2];
    Unk800358F0_Parts sub;
    u8 pad78[4];
    SVECTOR unk7C;
    SVECTOR unk84;
    u8 pad8C[8];
    s32 unk94;
    s32 unk98;
    s32 unk9C;
    u8 padA0[6];
    s16 unkA6;
    s16 unkA8;
    u8 padAA[0xA];
} Unk800358F0_Body;
extern s16 D_800A3074;
#ifdef NON_MATCHING
extern u16 *D_800A2F5C;
extern u16 D_800A79FE;
#endif
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    char pad6[2];
    s16 unk8;
    s16 unkA;
    s16 unkC;
    char padE[2];
    s16 unk10;
    s16 state;
    s16 unk14;
    s16 id;
    s16 unk18;
    s16 unk1A;
} Unk800A7A20;
extern Unk800A7A20 D_800A7A20[50];
typedef struct {
    Unk8002A35C pos;
    u8 pad6[0xA];
    s16 unk10;
    s16 unk12;
    s16 unk14;
    u8 pad16[0x4C];
    s16 unk62;
} Unk800369FC;
void func_800369FC(Unk800369FC *obj, s16 arg1, s16 spread, s16 flag, s16 arg4);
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
extern void func_8004ACD4(SVECTOR *pos);
extern void func_8004B3C8(SVECTOR *pos);
extern void func_8004BBF8(SVECTOR *pos);
extern void func_80056ADC(SVECTOR *v, s16 arg1);
#ifdef NON_MATCHING
extern Grid D_800A79F0;
extern s32 func_80043930();
extern void func_8004D1D8(SVECTOR *pos, SVECTOR *dir, s16 arg2);
#endif
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u8 pad6[4];
    s16 angle;
    u8 padC[4];
    s16 unk10;
    u8 pad12[2];
    s16 unk14;
    u8 pad16[2];
    s32 w;
    s32 h;
    s32 d;
    u8 pad24[6];
    s16 unk2A;
    s16 unk2C;
    u8 pad2E[8];
    s8 unk36;
    u8 pad37;
} Unk800418DC;
#ifdef NON_MATCHING
typedef struct {
    s32 x;
    s32 z;
} Unk800385F4_Pt;
extern u16 D_800A79F2;
extern u16 D_800A79F4;
extern s32 *D_800A32B4;
extern Unk800418DC *D_800A300C;
extern Obj *D_800A5E90[];
extern s16 D_800A2F3C;
extern s32 func_8002A3C4();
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
extern s16 D_800A3464;
extern s16 D_800A7F98[];
extern u8 *D_800A340C;
extern s16 *D_800A31B4;
void func_80039584(Unk80045164 *obj);
s16 func_800395C0(s16 from, s16 to);
extern void func_8003D8EC(Unk80045164 *obj, s16 arg1);
extern void func_8003BAD8(void);
void func_8003BE8C();
void func_8003961C(void);
extern void func_80039858();

extern s16 D_801C1EF6;
extern s16 D_800A61B0[];
extern s16 D_800A328C;
extern struct Task *volatile D_801F7D58;
extern s16 D_801C1EF4;
void func_8003BA6C(void);

void func_80039858(void) {
    Unk80045164 *obj = (Unk80045164 *)D_800A317C->vals;
    s16 anims[5] = { 0x1B, 0x18, 0x19, 0x1A, 0x1C };
    s32 params[6];
    s16 *ids;
    Unk80045164 *o;
    s16 id;
    s16 n;
    s16 speed;

    func_80031320(obj);
    func_800514D8((SVECTOR *)obj, &obj->model.rot, obj->unk102);
    obj->unk94.x = obj->pos.x;
    obj->unk94.y = obj->pos.y;
    obj->unk94.z = obj->pos.z;
    ids = &obj->unk114;
    if (obj->unk28 == 15 || obj->unk28 == 17) {
        func_8003BA6C();
    }
    func_80024DA8(&obj->anim, anims[(s16)func_8001E9DC(5)], 0, 0xA4, 1);
    obj->anim.unk14 = 1;
    obj->unk2E = 100;
    obj->unkD4 = 0;
    switch (obj->unk28) {
    case 4:
        id = ids[2];
        break;
    case 8:
    case 18:
        id = ids[1];
        break;
    case 1:
        if (obj->unk124 != NULL) {
            o = (Unk80045164 *)obj->unk124->vals;
            o->unk114 = obj->unk11C;
            o->unk14C = -1;
            o->unk124 = NULL;
        }
        id = 0;
        break;
    case 6:
    case 12:
    case 15:
    case 16:
    case 17:
        D_801F7D58 = NULL;
        D_800A328C = 0;
    default:
        id = 0;
        break;
    }
    if (id != 0) {
        D_800A61B0[id] = -1;
    }
    if (obj->unk94.f2A > 20) {
        params[0] = 0x22;
        params[1] = func_80050974((SVECTOR *)obj, 0x3000);
        params[2] = func_800508F0((SVECTOR *)obj) * 4;
        params[3] = 0x580;
        params[4] = 0;
        params[5] = 0;
        func_8004FB78(params);
        func_8003D8EC(obj, -1);
        func_8005A22C((SVECTOR *)obj, 0x800);
        D_800A317C->vals->vals[1] = 3;
        D_800A317C->func = func_8003BAD8;
    } else {
        func_80041104(obj);
        if (obj->unk15A == 1) {
            n = 0x2B;
        } else {
            n = func_8001E9DC(2) + 0x29;
        }
        speed = func_8001E9DC(0xC0) + 0x3A0;
        speed += D_801C1EF0.unk6;
        params[0] = n;
        params[1] = func_80050974((SVECTOR *)obj, 0x3FFF);
        params[2] = func_800508F0((SVECTOR *)obj) * 4;
        params[3] = speed;
        params[4] = 0;
        params[5] = 0;
        func_8004FB78(params);
        func_8005A22C((SVECTOR *)obj, 0);
        D_800A317C->func = func_8003961C;
    }
    if (D_801C1EF4 != 0) {
        obj->unk116 = 100;
        obj->state = 8;
    } else {
        obj->unk116 = 0;
    }
}

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1_2", D_8007AA38);

extern Unk801C1EF0 D_801C1EF0;

typedef struct {
    u8 pad0[2];
    s16 unk2;
    u8 pad4[0xE];
    s16 unk12;
    u8 pad14[0xE];
    s16 unk22;
    u8 pad24[0x3E];
    s16 unk62;
    u8 pad64[0x5A];
    s16 unkBE;
    u8 padC0[0xA];
    u8 unkCA;
    u8 padCB[9];
    s16 unkD4;
    s16 unkD6;
    s16 unkD8;
    s16 unkDA;
    s16 unkDC;
    u8 padDE[0xA];
    s16 unkE8;
    s16 unkEA;
    u8 padEC[6];
    s16 unkF2;
    u8 padF4[0x64];
    s16 unk158;
} Obj80039B80;

struct Unk8003A790;
extern void func_8003A790(struct Unk8003A790 *obj, s16 type);
extern s32 func_80043B6C();
extern s16 func_80043770(s16 x, s16 z);
extern s16 func_800439A4(s16 exclude);
extern void func_8004379C(short id, SVECTOR *out);
extern void func_8003B850(void);
extern void func_80039858(void);
extern s16 D_800A61B0[];

extern Unk80045164 *D_801FBDC8[];
extern s16 func_80045EF4();
void func_80039B80(void) {
    Obj80039B80 *obj = (Obj80039B80 *)D_800A317C->vals;
    Unk80043CC4 *node;
    SVECTOR pos;
    VECTOR unused;
    s32 params[6];
    s16 dist;
    s32 step;
    s16 next;
    s16 a;
    s16 i;

    func_8003E384((Unk80045164 *)obj);
    func_8002A270((Unk8002A35C *)obj, 0);
    dist = func_80043B6C(&pos, obj);
    a = func_80028B04((Unk8002A35C *)&pos, (Unk8002A35C *)obj) & 0xFFF;
    obj->unk22 = a;
    obj->unk12 = func_80043814(obj->unk12, a, 0x80) & 0xFFF;
    if (obj->unkEA != 0) {
        obj->unkEA--;
    }
    if ((dist > 0x600 && obj->unkEA == 0) || (obj->unkDA > 90 && obj->unkEA == 0)) {
        obj->unkEA = func_8001E9DC(20) + 50;
        obj->unkE8++;
        obj->unkDA = 0;
        if (obj->unkE8 & 1) {
            i = 0;
            do {
                next = D_800A3084[obj->unkD6].links[i++];
            } while (next == obj->unkD8);
            obj->unkD8 = next;
            obj->unkD4 = 0x1000 - obj->unkD4;
        } else {
            obj->unkD6 = func_80039458(obj);
            obj->unkD4 = 0;
            obj->unkDC = func_800439A4(obj->unkDC);
            obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
        }
    }

    step = func_80045EF4((Unk80045EF4 *)obj, dist);
    if (obj->unkD8 == obj->unkDC) {
        func_8004379C(obj->unkD8, &pos);
        if (func_8002A35C((Unk8002A35C *)obj, (Unk8002A35C *)&pos) < 0x100) {
            func_80049820(10000);
            func_8003A790((struct Unk8003A790 *)obj, 0);
            D_801FBDC8[obj->unk62] = NULL;
            func_8003D8EC((Unk80045164 *)obj, 0);
            D_800A61B0[5] = obj->unkDC;
            func_80021554();
        }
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
            obj->unkD6 = obj->unkD8;
            obj->unkD8 = func_80043770(obj->unkD8, obj->unkDC);
            obj->unkEA = func_8001E9DC(20) + 50;
            obj->unkDA = 0;
        }
    }
    func_80031200((Unk80031200 *)obj);
    func_8003146C((Unk8003146C *)obj);
    obj->unk2 = func_80023E80(obj, (s32 *)&next, (s32 *)&next);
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
            if (D_800A7A20[obj->unkCA].id == D_800A336C) {
                func_80049820(-10000);
                params[0] = 0x2F;
                params[1] = 0x3FFF;
                params[2] = 0;
                params[3] = 0x400;
                params[4] = 0;
                params[5] = 1;
                params[3] += D_801C1EF0.unk6;
                func_8004FB78(params);
            }
            func_8003A790((struct Unk8003A790 *)obj, 1);
            D_800A317C->func = func_80039858;
        }
        obj->unkBE = 0;
    }
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    u8 padA[4];
    s16 unkE;
} Unk80039F98_Sub;

typedef struct {
    u8 pad0[2];
    s16 unk2;
    u8 pad4[0x24];
    s16 unk28;
    u8 pad2A[0x3A];
    Anim anim;
    u8 pad84[0x3A];
    s16 unkBE;
    u8 padC0[0xA];
    u8 unkCA;
    u8 padCB[9];
    s16 unkD4;
    s16 unkD6;
    s16 unkD8;
    u8 padDA[2];
    s16 unkDC;
    u8 padDE[6];
    s16 unkE4;
    u8 padE6[0xC];
    s16 unkF2;
    s16 unkF4;
    u8 padF6[0x1E];
    Unk80039F98_Sub sub;
    u8 pad124[0x30];
    s16 unk154;
    u8 pad156[4];
    s16 unk15A;
    u8 pad15C[2];
    s16 unk15E;
} Obj80039F98;

struct Unk8003A790;
extern void func_8003A790(struct Unk8003A790 *obj, s16 type);
extern s16 func_80043770(s16 x, s16 z);
extern s16 func_800439A4(s16 exclude);
extern void func_8005217C();
extern void func_80039858(void);
extern void func_80039B80(void);
extern s16 D_801C1EF6;
extern s16 D_800A61B0[];
extern s16 D_800A3054;
extern s16 D_800A32F4;
extern s16 D_800A32DC;
extern s32 D_801C08F8[];
extern void func_80047F7C(void);

void func_80039F98(void) {
    Obj80039F98 *obj = (Obj80039F98 *)D_800A317C->vals;
    s16 anims[3] = { 0x20, 0x21, 3 };
    s32 params[6];
    Unk80039F98_Sub *sub;
    Unk8002A35C *target;
    s16 tmp;
    s32 sound;

    func_8003E384((Unk80045164 *)obj);
    func_8002A270((Unk8002A35C *)obj, 0);
    func_80039584((Unk80045164 *)obj);
    obj->unk2 = func_80023E80(obj, &tmp, &tmp);
    sub = &obj->sub;
    if (D_801F7D50.unk0 == NULL) {
        return;
    }
    target = (Unk8002A35C *)D_801F7D50.unk0->vals;
    obj->anim.unk6 = 0xA4;
    if (obj->unkBE != 0) {
        if (obj->unkBE < 0) {
            obj->unkBE = 0;
        } else {
            obj->unkF2 -= obj->unkBE;
            if (obj->unkF2 <= 0) {
                if (D_800A7A20[obj->unkCA].id == D_800A336C) {
                    func_80049820(-10000);
                    params[0] = 0x2F;
                    params[1] = 0x3FFF;
                    params[2] = 0;
                    params[3] = 0x400;
                    params[4] = 0;
                    params[5] = 1;
                    params[3] += D_801C1EF0.unk6;
                    func_8004FB78(params);
                }
                func_8003A790((struct Unk8003A790 *)obj, 1);
                D_800A317C->func = func_80039858;
            }
        }
        obj->unkBE = 0;
    }
    if (func_8002A35C(target, (Unk8002A35C *)obj) < 0x200) {
        D_800A61B0[4] = -1;
        if (sub->unk4 != 0) {
            D_800A61B0[sub->unk4] = -1;
        }
        obj->unk15E = 0;
        if (sub->unk6 != 0) {
            obj->unkE4 = 0;
            obj->unkD6 = func_80039458(obj);
            obj->unkDC = func_80039458(target);
            obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
            obj->unkD4 = 0;
            obj->unkF4 = 1;
            obj->unk28 = 2;
            sub->unk0 = 900;
            sub->unk2 = 0;
            sub->unk4 = 0;
            func_80024DA8(&obj->anim, D_8007C560[obj->unkF4], 0, 0x52, 3);
            D_800A317C->func = func_80047F7C;
            D_801C08F8[sub->unkE] = 0;
            D_800A3054++;
            D_800A32F4--;
        } else {
            obj->unkD6 = func_80039458(obj);
            obj->unkDC = func_800439A4(obj->unkD6);
            obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
            obj->unkD4 = 0;
            params[0] = 0x2E;
            params[1] = 0x3FFF;
            params[2] = 0;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 1;
            params[3] += D_801C1EF0.unk6;
            func_8004FB78(params);
            func_80024DA8(&obj->anim, anims[(s16)func_8001E9DC(3)], 0, 0x52, 3);
            func_80049820(5000);
            if (D_800A307C >= 10 || !(D_800A32DC & 1)) {
                func_8005217C(target, 1);
            }
            D_800A317C->func = func_80039B80;
        }
        D_800A32DC++;
        return;
    }
    if (sub->unk8 == 0 && obj->unk154 == 0) {
        sound = 0x2C;
        if (obj->unk15A == 1) {
            sound = 0x2D;
        }
        params[0] = sound;
        params[1] = func_80050974((SVECTOR *)obj, 0x3FFF);
        params[2] = func_800508F0((SVECTOR *)obj) * 4;
        params[3] = (s16)func_8001E9DC(0x100) + 0x380;
        params[4] = 0;
        params[5] = 1;
        params[3] += D_801C1EF0.unk6;
        func_8004FB78(params);
    }
    if (sub->unk8 != 0) {
        sub->unk8--;
    } else {
        sub->unk8 = func_8001E9DC(0x100) + 0x80;
    }
}

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1_2", D_800A2AA8);

extern s32 D_801C08F8[];

s16 func_8003A430(void *obj) {
    s16 i;

    for (i = 0; i < 0x14; i++) {
        if (D_801C08F8[i] == 0) {
            D_801C08F8[i] = (s32)obj;
            return i;
        }
    }
    return -1;
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 padA;
    s16 unkC;
    s16 unkE;
    u8 pad10[4];
    s16 unk14;
    u8 pad16[2];
    u8 unk18[2];
} Unk8003A48C_Sub;

typedef struct {
    s16 x, y, z;
    u8 pad6[2];
    s16 unk8;
    s16 unkA;
    s16 unkC;
    u8 padE[0x2A];
    void *unk38;
    u8 pad3C[0x10];
    s16 unk4C;
    s16 unk4E;
    s16 unk50;
    u8 pad52[0x12];
    Anim anim;
    u8 pad84[0x10];
    s16 unk94;
    s16 unk96;
    s16 unk98;
    u8 pad9A[0x26];
    s16 unkC0;
    u8 padC2[0x10];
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
    u8 padEC[0x28];
    Unk8003A48C_Sub sub;
    u8 pad12E[0x30];
    s16 unk15E;
} Unk8003A48C;

extern u8 D_800807BC[];
extern u8 *D_800A32EC;
extern s16 D_800A2F14;
extern s16 func_80043770(s16, s16);
extern s16 func_8003A430(void *);
extern void func_8003B04C(void);
extern void func_80039F98(void);

void func_8003A48C(void) {
    Unk8003A48C *obj = (Unk8003A48C *)D_800A317C->vals;
    Unk8003A48C_Sub *sub;
    SVECTOR unused[2];
    s16 tmp;
    s16 cnt;
    s16 ofs;
    u8 *src;
    s16 n;
    s32 *tbl;

    obj->unkDE = 0;
    obj->unkE0 = 0;
    obj->unk4C = 0;
    obj->unk4E = 0;
    obj->unk50 = 0;
    obj->unk8 = obj->x;
    obj->y = func_80023E80(obj, (s32 *)&tmp, (s32 *)&tmp);
    obj->unkA = obj->y;
    obj->unkC = obj->z;
    obj->unkE2 = func_8001E9DC(20) + 20;
    obj->unkE4 = 0;
    obj->unkEA = 100;
    func_80031320((Unk80045164 *)obj);
    sub = &obj->sub;
    if (obj->sub.unk4 >= 0) {
        obj->sub.unk4 += 16;
    } else {
        obj->sub.unk4 = 0;
    }
    sub->unk8 = func_8001E9DC(0x100) + 100;
    if (sub->unk6 == -1) {
        sub->unk6 = 0;
    }
    if (sub->unk0 == -1) {
        obj->unk38 = D_800807BC;
        obj->unk15E = -1;
        func_8004379C(obj->unkD6, (SVECTOR *)obj);
        switch (sub->unk2) {
        case 0:
            tmp = 0x1D;
            break;
        case 1:
            tmp = 0x24;
            break;
        case 2:
            tmp = 0x25;
            break;
        }
        D_800A317C->func = func_80039F98;
    } else {
        n = sub->unk0;
        ofs = n << 1;
        cnt = ofs + 1;
        src = D_800A32EC;
        tbl = (s32 *)src;
        src += tbl[ofs];
        sub->unk14 = tbl[cnt];
        for (tmp = 0; tmp < ((s32 *)D_800A32EC)[cnt]; tmp++) {
            sub->unk18[tmp] = *src++;
        }
        obj->unkEA = func_8001E9DC(20) + 50;
        obj->unkE6 = 1;
        obj->unkD6 = sub->unk18[0];
        obj->unkDC = sub->unk18[1];
        obj->unkE6 = 1;
        obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
        obj->unkD4 = 0;
        obj->unkDA = func_80043D68(obj->unkD6, obj->unkD8, obj->unkD2);
        if (D_800A2F14 != 0) {
            tmp = 0x21;
            sub->unkC = -1;
        } else {
            tmp = 0x22;
            sub->unkC = 0;
        }
        D_800A317C->func = func_8003B04C;
    }
    func_80024DA8(&obj->anim, tmp, (s16)func_8001E9DC(*D_800A353C[tmp].p), 0x52, 8);
    obj->unkDA = 0;
    sub->unkE = func_8003A430(obj);
    obj->unkC0 = 0;
    obj->unk94 = obj->x;
    obj->unk96 = obj->y;
    obj->unk98 = obj->z;
    func_80041104(obj);
}

typedef struct Unk8003A790 {
    u8 pad0[0x122];
    s16 unk122;
} Unk8003A790;

extern s32 D_801C08F8[];
extern s16 D_800A2F14;
extern s16 D_800A2F74;
extern s16 D_800A3184;
extern s16 D_800A61B0[];

void func_8003A790(Unk8003A790 *obj, s16 type) {
    if (obj->unk122 != -1) {
        D_801C08F8[obj->unk122] = 0;
    }
    if (type == 0) {
        D_800A61B0[0] = -1;
        D_800A3184 += 60;
        if (D_800A2F14 == 0) {
            D_800A2F74++;
        }
    }
    if (type == 1) {
        D_800A61B0[1] = -1;
    }
    if (++D_801D2068.unk10.idx >= 5) {
        D_801D2068.unk10.idx = 0;
    }
    D_801D2068.unk10.log[D_801D2068.unk10.idx][0] = D_801D2068.unk10.count;
    D_801D2068.unk10.log[D_801D2068.unk10.idx][1] = type;
    D_801D2068.unk10.count++;
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    u8 pad8[4];
    s16 unkC;
    s16 unkE;
    struct Task *unk10;
    s16 count;
    s16 state;
    u8 path[0x20];
    s16 unk38;
    s16 unk3A;
    s16 unk3C;
    s16 unk3E;
} Unk8003A8A4_Sub;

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
    u8 pad2A[0xE];
    u8 *unk38;
    s16 unk3C;
    u8 pad3E[2];
    s16 unk40;
    u8 pad42[2];
    s16 unk44;
    u8 pad46[6];
    s16 unk4C;
    s16 unk4E;
    s16 unk50;
    u8 pad52[0x10];
    s16 unk62;
    Anim anim;
    u8 pad84[0x28];
    s32 unkAC;
    u8 padB0[0xE];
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
    u8 padDE[6];
    s16 unkE4;
    s16 unkE6;
    s16 unkE8;
    s16 unkEA;
    u8 padEC[6];
    s16 unkF2;
    s16 unkF4;
    u8 padF6[0x1E];
    Unk8003A8A4_Sub sub;
    u8 pad154[4];
    s16 unk158;
    u8 pad15A[6];
    s16 unk160;
} Obj8003A8A4;

extern s16 func_80043D68(s16 from, s16 to, s16 arg2);
extern void func_8003BA6C(void);
extern void func_8003B04C(void);
extern s32 func_80043B6C();
extern u8 *D_800A32EC;

void func_8003A8A4(void) {
    Obj8003A8A4 *obj = (Obj8003A8A4 *)D_800A317C->vals;
    Unk8003A8A4_Sub *sub;
    Obj8003A8A4 *other;
    Unk80043CC4 *node;
    VECTOR pos;
    VECTOR unused;
    s32 params[6];
    s32 *hdr;
    u8 *src;
    s32 dist;
    s32 step;
    s32 tmp[2];
    s16 a;
    s16 e;
    s16 n;
    s16 k;
    s16 i;

    step = 0;
    func_8003E384((Unk80045164 *)obj);
    sub = &obj->sub;
    switch (sub->state) {
    case 0:
        func_8002A270((Unk8002A35C *)obj, 3);
        dist = func_80043B6C(&pos, obj);
        a = func_80028B04((Unk8002A35C *)&pos, (Unk8002A35C *)obj) & 0xFFF;
        obj->unk22 = a;
        obj->unk12 = func_80043814(obj->unk12, a, 0x80) & 0xFFF;
        if (obj->unkEA != 0) {
            obj->unkEA--;
        }
        if (dist > 0x600 && obj->unkEA == 0) {
            if (--obj->unkE6 < 0) {
                obj->unkE6 = 0;
            }
            obj->unkDC = sub->path[obj->unkE6];
            obj->unkEA = func_8001E9DC(20) + 50;
            obj->unkE8++;
            obj->unkD6 = func_80039458((Unk80045164 *)obj);
            obj->unkD4 = 0;
            obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
            obj->unkDA = func_80043D68(obj->unkD6, obj->unkD8, obj->unkD2);
        }
        if (obj->unk12 == obj->unk22 && sub->unk3E == 0) {
            obj->anim.unk6 = 0xA4;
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
            step = (dist << 12) / 1536;
            step = func_800296F8(obj->anim.unk6 * 4, 1, step);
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
                if (obj->unkD8 == obj->unkDC) {
                    if (++obj->unkE6 >= sub->count) {
                        func_8004379C(obj->unkD8, (SVECTOR *)&pos);
                        if (func_8002A35C((Unk8002A35C *)obj, (Unk8002A35C *)&pos) > 0x80) {
                            obj->unkD4 -= step;
                            obj->unkE6--;
                        } else {
                            sub->unk0 = -1;
                            sub->state++;
                            func_80024DA8(&obj->anim, 0x1F, 0, 0xA4, 0x10);
                        }
                        break;
                    }
                    obj->unkDC = sub->path[obj->unkE6];
                    obj->unkD4 = 0;
                    obj->unkD6 = obj->unkD8;
                    obj->unkD8 = func_80043770(obj->unkD8, obj->unkDC);
                    obj->unkDA = func_80043D68(obj->unkD6, obj->unkD8, obj->unkD2);
                } else {
                    obj->unkD4 = 0;
                    obj->unkD6 = obj->unkD8;
                    obj->unkD8 = func_80043770(obj->unkD8, obj->unkDC);
                    obj->unkDA = func_80043D68(obj->unkD6, obj->unkD8, obj->unkD2);
                }
            }
        }
        break;
    case 1:
        func_80024EF0(&obj->anim);
        if (obj->anim.time >= 0x400) {
            obj->anim.time = 0x400;
            obj->anim.unk6 = 0;
            sub->state++;
        }
        break;
    case 2:
        if (sub->unk3C != -1) {
            func_8002A270((Unk8002A35C *)obj, sub->unk3C);
        }
        break;
    case 3:
        func_80024EF0(&obj->anim);
        func_8002A270((Unk8002A35C *)obj, 0);
        if (--sub->count < 0) {
            func_8003BA6C();
            if (sub->unk0 != -1) {
                e = sub->unk0;
                n = (e << 1) + 1;
                k = e << 1;
                src = D_800A32EC;
                src += ((s32 *)D_800A32EC)[k];
                hdr = (s32 *)D_800A32EC;
                sub->count = hdr[n];
                for (i = 0; i < ((s32 *)D_800A32EC)[n]; i++) {
                    sub->path[i] = *src++;
                }
                obj->unkD6 = sub->path[0];
                obj->unkDC = sub->path[1];
                obj->unkE6 = 1;
                D_800A317C->func = func_8003B04C;
            } else {
                obj->unkD6 = func_80039458((Unk80045164 *)obj);
                obj->unkDC = func_800439A4(obj->unkD6);
                D_800A317C->func = func_80039B80;
            }
            obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
            obj->unkD4 = 0;
            obj->unkDA = func_80043D68(obj->unkD6, obj->unkD8, obj->unkD2);
            obj->unk38 = D_8008011C;
            obj->unkEA = func_8001E9DC(20) + 50;
            func_80024DA8(&obj->anim, 4, 0, 0x52, 3);
            func_80049820(5000);
        }
        break;
    }
    if (sub->unk38 != 0) {
        sub->state = 3;
        sub->unk38 = 0;
        sub->unk3A = 0;
        sub->count = 60;
        D_800A61B0[4] = -1;
        obj->anim.unk6 = 0xA4;
        func_80024DA8(&obj->anim, 0x23, 0, 0xF6, 3);
        if (sub->unk4 != 0) {
            D_800A61B0[sub->unk4] = -1;
        }
    }
    func_80031200((Unk80031200 *)obj);
    func_8003146C((Unk8003146C *)obj);
    obj->unk2 = func_80023E80(obj, tmp, tmp);
    func_80031320((Unk80045164 *)obj);
    if (obj->unkBE != 0 || sub->unk3A != 0) {
        if (obj->unkBE >= 0) {
            obj->unkF2 -= obj->unkBE;
            if (obj->unkF2 <= 0) {
                D_800A317C->func = func_80039858;
                D_800A61B0[1] = -1;
                if (D_800A7A20[obj->unkCA].id == D_800A336C) {
                    func_80049820(-10000);
                    params[0] = 0x2F;
                    params[1] = 0x3FFF;
                    params[2] = 0;
                    params[3] = 0x400;
                    params[4] = 0;
                    params[5] = 1;
                    params[3] += D_801C1EF0.unk6;
                    func_8004FB78(params);
                }
                func_8003A790((struct Unk8003A790 *)obj, 1);
                sub->state = -1;
                sub->unk3A = -1;
                if (sub->unk10 != NULL) {
                    other = (Obj8003A8A4 *)sub->unk10->vals;
                    other->sub.unk10 = NULL;
                    other->sub.unk3E = -1;
                }
            }
        }
        obj->unkBE = 0;
    }
}

extern const s16 D_8007C550[];
extern void func_800495F8(void);
extern void func_80047F7C(void);
extern void func_8005217C();
extern s16 func_80045EF4();
extern s16 D_800A32DC;
extern s16 D_800A3054;
extern s16 D_800A32F4;
extern s32 D_801C08F8[];

void func_8003B04C(void) {
    Obj8003A8A4 *obj = (Obj8003A8A4 *)D_800A317C->vals;
    Unk8003A8A4_Sub *sub;
    Unk80043CC4 *node;
    Unk8002A35C *target;
    VECTOR pos;
    VECTOR at;
    s32 params[6];
    s32 dist;
    s32 step;
    s16 tmp;
    s16 a;
    s16 j;

    func_8003E384((Unk80045164 *)obj);
    func_8002A270((Unk8002A35C *)obj, 0);
    dist = func_80043B6C(&pos, obj);
    a = func_80028B04((Unk8002A35C *)&pos, (Unk8002A35C *)obj) & 0xFFF;
    obj->unk22 = a;
    obj->unk12 = func_80043814(obj->unk12, a, 0x80) & 0xFFF;
    sub = &obj->sub;
    if (obj->unkEA != 0) {
        obj->unkEA--;
    }
    if ((dist > 0x600 && obj->unkEA == 0) || (obj->unkDA > obj->unk160 && obj->unkEA == 0)) {
        obj->unkEA = func_8001E9DC(20) + 50;
        obj->unkDA = 0;
        obj->unk160 = func_8001E9DC(20) + 90;
        switch (obj->unkE8) {
        case 0:
            if (--obj->unkE6 < 0) {
                obj->unkE6 = 0;
            }
            obj->unkDC = sub->path[obj->unkE6];
            obj->unkD6 = func_80039458((Unk80045164 *)obj);
            obj->unkD4 = 0;
            obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
            break;
        case 1:
            j = 0;
            do {
                tmp = D_800A3084[obj->unkD6].links[j++];
            } while (tmp == obj->unkD8);
            obj->unkD8 = tmp;
            obj->unkD4 = 0x1000 - obj->unkD4;
            break;
        case 2:
            func_80024DA8(&obj->anim, D_8007C550[obj->unkF4], 0, 0x52, 8);
            obj->unkE8 = func_8001E9DC(60) + 15;
            obj->unkAC = 100;
            D_800A317C->saved = D_800A317C->func;
            D_800A317C->func = func_800495F8;
            return;
        }
        obj->unkE8++;
    }
    step = func_80045EF4((Unk80045EF4 *)obj, dist);
    if (sub->unkC != 0 && obj->unkD8 == obj->unkDC && obj->unkE6 == sub->count - 1) {
        func_8004379C(obj->unkD8, (SVECTOR *)&at);
        if (func_8002A35C((Unk8002A35C *)&at, (Unk8002A35C *)obj) < 0x400) {
            obj->unkD4 = 0x1000;
            dist = 0;
        }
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
            obj->unkDA = 0;
            obj->unkD4 = 0;
            if (obj->unkD8 == obj->unkDC) {
                if (++obj->unkE6 >= sub->count) {
                    if (sub->unkC == 0) {
                        obj->unk4C = 0;
                        obj->unk4E = 0;
                        obj->unk50 = 0;
                        func_80024DA8(&obj->anim, 0x1D, 0, 0x52, 8);
                        D_800A317C->func = func_80039F98;
                    } else {
                        func_80049820(10000);
                        func_8003A790((struct Unk8003A790 *)obj, 0);
                        D_801FBDC8[obj->unk62] = NULL;
                        func_8003D8EC((Unk80045164 *)obj, 0);
                        D_800A61B0[5] = obj->unkDC;
                        func_80021554();
                    }
                }
                obj->unkDC = sub->path[obj->unkE6];
            }
            obj->unkD6 = obj->unkD8;
            obj->unkD8 = func_80043770(obj->unkD8, obj->unkDC);
            obj->unkEA = func_8001E9DC(20) + 50;
        }
    }
    if (sub->unkC == 0 && D_801F7D50.unk0 != NULL) {
        target = (Unk8002A35C *)D_801F7D50.unk0->vals;
        if (func_8002A35C(target, (Unk8002A35C *)obj) < 0x200) {
            D_800A61B0[4] = -1;
            if (sub->unk4 != 0) {
                D_800A61B0[sub->unk4] = -1;
            }
            if (sub->unk6 != 0) {
                obj->unkE4 = 0;
                obj->unkD6 = func_80039458((Unk80045164 *)obj);
                obj->unkDC = func_80039458((Unk80045164 *)target);
                obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
                obj->unkD4 = 0;
                obj->unkF4 = 1;
                obj->unk28 = 2;
                sub->unk0 = 900;
                sub->unk2 = 0;
                sub->unk4 = 0;
                func_80024DA8(&obj->anim, D_8007C560[obj->unkF4], 0, 0x52, 3);
                D_800A317C->func = func_80047F7C;
                D_801C08F8[sub->unkE] = 0;
                D_800A3054++;
                D_800A32F4--;
            } else {
                obj->unkD6 = func_80039458((Unk80045164 *)obj);
                obj->unkDC = func_800439A4(obj->unkD6);
                obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
                obj->unkD4 = 0;
                params[0] = 0x2E;
                params[1] = 0x3FFF;
                params[2] = 0;
                params[3] = 0x400;
                params[4] = 0;
                params[5] = 1;
                params[3] += D_801C1EF0.unk6;
                func_8004FB78(params);
                func_80024DA8(&obj->anim, 0x20, 0, 0x52, 3);
                func_80049820(5000);
                if (D_800A307C >= 10 || D_800A32DC == 0) {
                    func_8005217C(target, 1);
                }
                D_800A32DC++;
                D_800A317C->func = func_80039B80;
            }
        }
    }
    func_80031200((Unk80031200 *)obj);
    func_8003146C((Unk8003146C *)obj);
    obj->unk2 = func_80023E80(obj, (s32 *)&tmp, (s32 *)&tmp);
    func_80031320((Unk80045164 *)obj);
    if (obj->unkBE != 0 || sub->unk3A != 0) {
        if (obj->unkBE < 0) {
            obj->unk158 = 200;
            obj->unkBE = 0;
            D_800A317C->saved = D_800A317C->func;
            D_800A317C->func = func_8003B850;
            return;
        }
        obj->unkF2 -= obj->unkBE;
        if (obj->unkF2 <= 0) {
            if (D_800A7A20[obj->unkCA].id == D_800A336C) {
                func_80049820(-10000);
                params[0] = 0x2F;
                params[1] = 0x3FFF;
                params[2] = 0;
                params[3] = 0x400;
                params[4] = 0;
                params[5] = 1;
                params[3] += D_801C1EF0.unk6;
                func_8004FB78(params);
            }
            D_800A317C->func = func_80039858;
            D_800A61B0[1] = -1;
            sub->state = -1;
            func_8003A790((struct Unk8003A790 *)obj, 1);
        }
        obj->unkBE = 0;
    }
}

extern void func_8003E384(Unk80045164 *obj);
extern s16 func_80023E80(void *obj, s32 *a, s32 *b);
extern void func_80039858(void);
extern void func_80049820(u32);

void func_8003B850(void) {
    Unk80045164 *obj = (Unk80045164 *)D_800A317C->vals;
    s32 tmp;

    func_8003E384(obj);
    func_8003146C((Unk8003146C *)obj);
    obj->pos.y = func_80023E80(obj, &tmp, &tmp);
    func_80031320(obj);
    func_8002A270(&obj->pos, obj->unk28 != 4 ? 4 : 0);
    if (obj->unk158 == 0) {
        D_800A317C->func = D_800A317C->saved;
        return;
    }
    obj->unk158--;
    if (obj->unk94.f2A != 0) {
        if (obj->unk94.f2A < 0) {
            obj->unk158 = 200;
        } else {
            obj->unkF2 -= obj->unk94.f2A;
            if (obj->unkF2 <= 0) {
                if (D_800A7A20[obj->unkCA].id == D_800A336C) {
                    if (obj->unk28 == 4) {
                        func_80049820(-10000);
                    } else {
                        func_80049820(5000);
                    }
                } else {
                    func_80049820(5);
                }
                D_800A317C->func = func_80039858;
            }
        }
        obj->unk94.f2A = 0;
    }
}

typedef struct {
    u8 top[4];
    u8 bottom[4];
} Unk800A2AA8;

extern Unk800A2AA8 D_800A2AA8;
extern char D_8008B36C[];
extern s16 D_800A33C4;
extern void func_80053864(s32 x, s32 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);

void func_8003B9B0(void) {
    Unk8003BA6C_Data *data = (Unk8003BA6C_Data *)D_800A317C->vals;
    Unk800A2AA8 colors = D_800A2AA8;

    if (data->unk2 & 8) {
        func_80053864(160, D_800A33C4 - 30, D_8008B36C, 0x600, 0x3C0, colors.top, colors.bottom);
    }
    if (data->unk2 != 0) {
        data->unk2--;
    } else {
        func_80021554();
    }
}

extern void func_8003B9B0();

void func_8003BA6C(void) {
    Unk8003BA6C_Task *task;
    Unk8003BA6C_Data *data;
    s16 *count = &D_801D2068.unk2E.unk6;

    if (*count != 15) {
        task = func_80021264(func_8003B9B0, 1, 4);
        if (task != NULL) {
            data = task->data;
            data->unk2 = 0x70;
            data->unk0 = 0;
            (*count)++;
        }
    }
}

void func_8003BAD8(void) {
    s32 *t = (s32 *)D_800A317C->vals;

    if (t[2] != 0) {
        t[2]--;
    } else {
        func_80021554();
    }
}

extern s16 D_800A3184;
extern s16 D_800A33C4;
extern char D_8007AA38[];
extern u8 D_800A2A30[];
extern u8 D_800A2A38[];

extern void func_80053864(s32 x, s32 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);

void func_8003BB20(void) {
    if (D_800A3184 != 0) {
        func_80053864(160, D_800A33C4 - 50, D_8007AA38, 0x300, 0x200, D_800A2A30, D_800A2A38);
        D_800A3184--;
    }
}

typedef struct {
    s16 vals[10][4];
    s16 unk50[10];
    s16 unk64[10];
    s16 unk78[10];
    s16 unk8C[10];
    s16 unkA0[10];
    s16 unkB4[10];
    s16 unkC8[10];
    s16 unkDC[10];
    u8 unkF0[10];
    u8 unkFA[10];
    s16 unk104;
    s16 unk106;
} Unk8003BB9C_Data;

extern void *D_801F7D38;

void func_8003BC64(void);
extern int VSync(int mode);

void func_8003BB9C(void) {
    void *task;
    Unk8003BB9C_Data *data;
    s16 i;

    task = func_80021264(func_8003BC64, 1, 0x108);
    if (task == NULL) {
        while (1) {
            VSync(0);
        }
    }
    D_801F7D38 = task;
    data = *(Unk8003BB9C_Data **)((u8 *)task + 0x1C);
    data->unk104 = 0;
    data->unk106 = 1;
    for (i = 0; i < 10; i++) {
        data->unkFA[i] = 0;
        data->vals[i][0] = 0;
        data->vals[i][1] = 0;
        data->vals[i][2] = 0;
        data->vals[i][3] = 0;
        data->unk64[i] = 0;
        data->unk78[i] = 0;
        data->unk8C[i] = 0;
        data->unkA0[i] = 0;
        data->unkB4[i] = 0;
        data->unkC8[i] = 0;
        data->unkF0[i] = 0;
        data->unkDC[i] = 0;
    }
}

typedef struct {
    SVECTOR pos[10];
    s16 rotY[10];
    s16 unk64[10];
    s16 unk78[10];
    s16 unk8C[10];
    s16 unkA0[10];
    s16 unkB4[10];
    s16 unkC8[10];
    s16 unkDC[10];
    u8 animId[10];
    u8 active[10];
} Unk8003BC64;

typedef struct {
    SVECTOR rot;
    Anim anim;
    s16 unk28[5];
    s16 unk32;
    u8 unk34;
    u8 unk35;
} Unk8003BC64_Part;

void func_8003BC64(void) {
    Unk8003BC64 *obj = (Unk8003BC64 *)D_800A317C->vals;
    SVECTOR unused;
    Unk8003BC64_Part part;
    s32 *m;
    s16 i;

    part.anim.id = 0x1B;
    m = D_800A353C[part.anim.id].p;
    part.anim.time = ((u16 *)m)[11];
    part.anim.unk16 = 0;
    part.unk32 = 0xDAC;
    part.anim.unk1A = 0x1000;
    part.unk34 = 100;
    part.anim.unk1E = 0;
    part.anim.unk1C = 0;
    for (i = 0; i < 10; i++) {
        if (obj->active[i] == 0) {
            continue;
        }
        part.rot.vx = 0;
        part.rot.vy = obj->rotY[i];
        part.rot.vz = 0;
        part.unk28[0] = obj->unk64[i];
        part.unk28[1] = obj->unk78[i];
        part.unk28[2] = obj->unk8C[i];
        part.unk28[3] = obj->unkA0[i];
        part.unk28[4] = obj->unkB4[i];
        part.unk35 = obj->unkC8[i];
        part.anim.id = obj->animId[i];
        m = D_800A353C[part.anim.id].p;
        part.anim.time = m[0] - m[2];
        if (func_8002501C(&obj->pos[i], &part, 0xFFF, 0, &part.anim) >= 8 && D_800A326C > 8) {
            if (D_801C1F00 != 0) {
                func_80031ED0((SVECTOR *)&obj->pos[i], (SVECTOR *)&part, 0x14);
            } else {
                u32 *ot = D_800A32E4 + D_800A326C;
                if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                    AddPrims(ot, D_800A2FAC + 0x14, D_800A2FAC);
                }
            }
        } else {
            obj->active[i] = 0;
            obj->unkDC[i] = 0;
        }
    }
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 pad6[0xC];
    s16 unk12;
    u8 pad14[0x52];
    u8 unk66;
    u8 pad67[0x1D];
    s16 unk84;
    s16 unk86;
    s16 unk88;
    s16 unk8A;
    s16 unk8C;
    u8 pad8E[3];
    u8 unk91;
} Unk8003BE8C;

void func_8003BE8C(Unk8003BE8C *src) {
    Unk8003BB9C_Data *data;
    s16 slot;
    s16 best;
    s16 i;

    slot = 0;
    data = *(Unk8003BB9C_Data **)((u8 *)D_801F7D38 + 0x1C);
    best = 0x7FFF;
    for (i = 0; i < 10; i++) {
        if (data->unkDC[i] < best) {
            slot = i;
            best = data->unkDC[0];
        }
    }
    data->vals[slot][0] = src->unk0;
    data->vals[slot][1] = src->unk2;
    data->vals[slot][2] = src->unk4;
    data->unk50[slot] = src->unk12;
    data->unk64[slot] = src->unk84;
    data->unk78[slot] = src->unk86;
    data->unk8C[slot] = src->unk88;
    data->unkA0[slot] = src->unk8A;
    data->unkB4[slot] = src->unk8C;
    data->unkC8[slot] = src->unk91;
    data->unkF0[slot] = src->unk66;
    data->unkDC[slot] = data->unk106;
    data->unkFA[slot] = 0xFF;
    data->unk106++;
}

typedef struct {
    s16 used;
    u16 timer;
    s16 pad4;
    s16 state;
    u8 pad8[0x18];
} Unk8003BFA8_Entry;

typedef struct {
    u8 pad0[0x18];
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
} Unk8003BFA8_Data;

extern u8 *D_800A3474;
extern s16 D_800A2F6C;
extern Unk8003BA6C_Task *D_801F7D3C[];
extern s16 D_800A329C;
extern s16 D_800A2EF0;
extern s16 D_800A3274;
extern Unk80045164 *D_801FBDC8[];
extern s16 D_800A31CC;
extern s16 D_800A3054;
extern s16 D_800A2FD4;
extern s16 D_800A3324;
extern s16 D_800A32F4;
extern s16 D_800A318C;
extern s16 D_800A2EE8;
extern s16 D_800A34AC;
extern s16 D_800A32DC;
extern s16 D_800A31FC;
extern s16 D_800A3504;
extern s16 D_800A344C;
extern s16 D_800A30C4;
extern void func_8003C1C4();

void func_8003BFA8(void) {
    Unk8003BFA8_Entry *e = (Unk8003BFA8_Entry *)D_800A3474;
    Unk8003BA6C_Task *task;
    Unk8003BFA8_Data *d;
    s16 i;
    s16 last;
    s16 reset = 0;

    task = func_80021264(func_8003C1C4, 1, 0x20);
    D_801F7D3C[0] = task;
    d = (Unk8003BFA8_Data *)task->data;
    d->unk18 = 0;
    if (D_800A329C != 0) {
        d->unk1A = 1;
    } else {
        d->unk1A = 0;
    }
    d->unk1C = 0;
    for (i = 0; i < 0x80; i++) {
        D_801FBDC8[i] = 0;
    }
    D_800A31CC = 0;
    D_800A3054 = 0;
    D_800A2FD4 = 0;
    D_800A3324 = 0;
    D_800A32F4 = 0;
    D_800A318C = 0;
    D_800A2EE8 = 0;
    D_800A34AC = 0;
    D_800A32DC = 0;
    D_800A31FC = 0;
    D_800A3504 = 0;
    D_800A344C = 0;
    D_800A30C4 = 0;
    D_800A3274 = 0;
    last = 99;
    for (i = 0; i < D_800A2F6C; e++, i++) {
        if (e->used == 0) {
            if (e->timer < 30) {
                last = i;
            }
            if (e->timer != 1) {
                e->timer *= 30;
            }
        }
        if (e->state == 4) {
            if (D_800A2EF0 != 0) {
                e->state = 2;
                reset = -1;
            } else {
                e->state = 1;
                reset = 0;
            }
        }
    }
    d->unk1E = last;
    if (reset) {
        D_800A2EF0 = 0;
    }
    for (i = 0; i < 20; i++) {
        D_801C08F8[i] = 0;
    }
}

typedef struct {
    s16 type;
    u16 arg;
    s16 node;
    s16 state;
    s16 once;
    s16 reset;
    u8 padC[4];
    s16 ids[8];
} Unk8003C1C4_Entry;

extern s16 D_800A61B0[];
extern s16 D_800A61D0[];
extern s16 D_801C1EE0;
extern s16 D_800A328C;
extern s16 D_800A3464;
extern s16 D_800A7F98[];
extern s16 func_8003CB90();
extern void func_8005E260(s16 arg0, s16 seconds);

void func_8003C1C4(void) {
    Unk8003BFA8_Data *d = (Unk8003BFA8_Data *)D_800A317C->vals;
    Unk8003C1C4_Entry *e = (Unk8003C1C4_Entry *)D_800A3474;
    s16 none = 0;
    s16 busy;
    s16 fire;
    s16 slot;
    s16 i;
    s16 n;
    s16 k;

    if (d->unk1C != 0) {
        return;
    }
    if (D_801C1EE0 == 0) {
        d->unk1C = -1;
    }
    if (D_800A329C != 0) {
        e++;
    }
    busy = 0;
    for (i = d->unk1A; i < D_800A2F6C; e++, i++) {
        fire = 0;
        slot = -1;
        if (d->unk1E < i) {
            if (!(((Unk8003C1C4_Entry *)D_800A3474)[d->unk1E].type & 0x80)) {
                break;
            }
            d->unk1E = D_800A2F6C + 1;
        }
        if (D_800A61B0[6] != 0 && e->type != 12) {
            continue;
        }
        switch (e->type) {
        case 0:
            if ((u16)d->unk18 >= e->arg) {
                fire = -1;
            }
            break;
        case 4:
            if ((u16)D_800A3054 <= e->arg) {
                fire = -1;
            }
            break;
        case 20:
            if ((u16)D_800A3054 <= e->arg) {
                fire = -1;
                D_800A61B0[11] = fire;
            }
            break;
        case 5:
            if ((u16)D_800A2FD4 >= e->arg) {
                fire = -1;
            }
            break;
        case 2:
            if ((u16)D_800A32F4 <= e->arg && D_800A2F74 != 0) {
                fire = -1;
            }
            break;
        case 1:
            if (D_800A61B0[0] != 0) {
                fire = -1;
            }
            slot = 0;
            break;
        case 3:
            if (D_800A61B0[1] != 0) {
                fire = -1;
            }
            slot = 1;
            break;
        case 8:
            if (D_800A61B0[4] != 0) {
                fire = -1;
            }
            slot = 4;
            break;
        case 6:
            if (D_800A61B0[3] != 0) {
                fire = -1;
            }
            slot = 3;
            break;
        case 7:
            if (D_800A61D0[e->arg] != 0) {
                for (n = 0; n < 8; n++) {
                    if (e->ids[n] == -1) {
                        break;
                    }
                }
                if (D_800A31CC + n < 21) {
                    fire = -1;
                    slot = e->arg + 16;
                }
            }
            break;
        case 9:
            if (e->arg >= D_800A3054 + D_800A32F4) {
                fire = -1;
            }
            break;
        case 22:
            if (e->arg >= D_800A3054 + D_800A32F4) {
                fire = -1;
                D_800A61B0[12] = fire;
            }
            break;
        case 10:
            if ((u16)D_800A2EE8 >= e->arg) {
                fire = -1;
            }
            break;
        case 11:
            if ((u16)D_800A61B0[5] == e->arg) {
                fire = -1;
            }
            slot = 5;
            break;
        case 12:
            if (D_800A61B0[6] != 0) {
                if (D_800A344C >= 3 || D_800A3084[e->node].unkE[3] != 0) {
                    busy = -1;
                    break;
                }
                d->unk1C = -1;
                fire = -1;
                func_8005E260(e->node, e->arg);
            }
            slot = 6;
            break;
        case 13:
            if (D_800A61B0[8] != 0 && e->arg >= D_800A3054 + D_800A32F4) {
                fire = -1;
            }
            slot = 8;
            break;
        case 18:
            if (D_800A61B0[9] != 0 && e->arg >= D_800A3054 + D_800A32F4) {
                fire = -1;
                D_800A61B0[10] = fire;
            }
            slot = 9;
            break;
        case 19:
            if (D_800A61B0[10] != 0) {
                fire = -1;
                slot = 10;
            }
            break;
        case 21:
            if (D_800A61B0[11] != 0) {
                fire = -1;
                slot = 11;
            }
            break;
        case 23:
            if (D_800A61B0[12] != 0) {
                fire = -1;
                slot = 12;
            }
            break;
        case 14:
            if (D_800A61B0[7] != 0) {
                fire = -1;
                n = func_8001E9DC(D_800A3464);
                k = 0;
                while (D_800A3084[n].unk16 != 3 || D_800A3084[n].unkE[3] != 0) {
                    if (++n >= D_800A3464) {
                        n = 0;
                    }
                    if (++k == D_800A3464) {
                        none = -1;
                        break;
                    }
                }
                e->node = D_800A7F98[n];
            }
            slot = 7;
            break;
        case 15:
            if ((u16)D_800A31FC <= e->arg) {
                fire = -1;
            }
            break;
        case 16:
            if ((u16)D_800A3504 >= e->arg) {
                fire = -1;
            }
            break;
        case 17:
            if (D_800A329C != 0) {
                fire = -1;
            }
            break;
        case 24:
            if (D_800A328C == 0 && e->arg >= D_800A3054 + D_800A32F4) {
                fire = -1;
                D_800A61B0[13] = fire;
                slot = 13;
            }
            break;
        case 25:
            if (D_800A61B0[13] != 0) {
                fire = -1;
                slot = 13;
            }
            break;
        case 26:
            if (D_800A318C + D_800A2EE8 >= e->arg) {
                fire = -1;
            }
            break;
        case 27:
            if ((u16)D_800A32F4 <= e->arg && D_800A2F74 != 0) {
                fire = -1;
                D_800A61B0[14] = fire;
            }
            break;
        case 28:
            if (D_800A61B0[14] != 0) {
                fire = -1;
                slot = 14;
            }
            break;
        default:
            if (!(e->type & 0x80)) {
                if (e->type & 0x40) {
                    for (n = 0; n < 8; n++) {
                        if (e->ids[n] == -1) {
                            break;
                        }
                    }
                    if (D_800A31CC + n < 21) {
                        fire = -1;
                    }
                }
            }
            break;
        }
        if (fire != -1) {
            continue;
        }
        if (func_8003CB90(e) != 0) {
            if (e->once != 0) {
                e->type |= 0x80;
            }
            if (slot != -1 && e->reset != 0) {
                D_800A61B0[slot] = 0;
            }
        } else if (e->once != 0) {
            if ((e->type == 0x13 || e->type == 0x15 || e->type == 0x17) && e->reset != 0) {
                D_800A61B0[slot] = 0;
            }
            e->type |= 0x40;
        }
    }
    d->unk18++;
    if ((u16)d->unk18 >= 0x4000) {
        d->unk18 = 0x3FFF;
    }
    for (i = 0; i < 16; i++) {
        D_800A61B0[i] = 0;
    }
    D_800A61B0[5] = -1;
    if (none != 0) {
        D_800A61B0[7] = -1;
    }
    if (busy != 0) {
        D_800A61B0[6] = -1;
    }
    if (D_800A3054 == 1) {
        D_800A3274++;
    } else {
        D_800A3274 = 0;
    }
}

typedef struct {
    u8 pad0[0xA];
    s16 unkA;
    u8 padC[0x40];
    s16 unk4C;
} Unk8003D280_Door;

typedef struct {
    SVECTOR center;
    SVECTOR pos[8];
    SVECTOR rot[8];
    s16 ids[8];
    s16 count;
    u8 pad9A[2];
    s16 node;
    s16 unk9E;
    s16 unkA0;
    s16 unkA2;
    s16 unkA4;
    u8 padA6[2];
    Unk8003D280_Door *unkA8;
    Unk800358F0_Body body[2];
    s16 unk214;
    s16 unk216;
    s16 unk218;
    s16 unk21A;
    s16 unk21C;
    s16 unk21E;
    s32 unk220;
} Unk8003D280;

// NON_MATCHING: register allocation, branch layout of the early returns (57 lines)
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1_2", func_8003CB90);
#else
typedef struct {
    u8 pad0[4];
    s16 node;
    s16 type;
    u8 pad8[4];
    s16 dir;
    s16 formation;
    s16 ids[8];
} Unk8003CB90;

extern void (*D_800807C4[])();
extern SVECTOR D_800807D4[][8];
extern s16 D_800A344C;
extern s16 D_800A2F14;
extern s16 D_800A2F74;
extern u8 *D_800A2F1C;
extern s16 D_800A31FC;
extern s16 D_800A3054;
extern s16 D_800A31CC;
extern s16 D_800A32F4;
extern s16 D_800A2F2C;
extern s16 D_800A34AC;
extern s32 D_801D70F0[];

s16 func_8003CB90(Unk8003CB90 *g) {
    VECTOR sv;
    s32 params[6];
    Unk8003D280 *d;
    Unk80043CC4 *node;
    struct Task *task;
    s32 tmp;
    s16 id;
    s16 i;
    u8 t;

    if (g->type == 1 || g->type == 2) {
        if (D_800A344C >= 3) {
            return 0;
        }
        if (D_800A3084[g->node].unkE[3] != 0) {
            return 0;
        }
    }
    task = (struct Task *)func_80021264(D_800807C4[g->type], 1, 0x224);
    if (task == NULL) {
        return 0;
    }
    d = (Unk8003D280 *)task->vals;
    d->node = g->node;
    node = &D_800A3084[d->node];
    d->center.vy = 0x800;
    d->center.vx = node->x;
    d->center.vz = node->z;
    d->center.vy = func_80023E80(d, &tmp, &tmp);
    d->unk21C = 0;
    if (g->type == 1 || g->type == 2) {
        params[0] = 0x16;
        params[1] = func_80050974((SVECTOR *)d, 0x3FFF);
        params[2] = func_800508F0((SVECTOR *)d) * 4;
        params[3] = 0x800;
        params[4] = 0;
        params[5] = 0;
        d->unk220 = func_8004FB78(params);
    }
    for (i = 0; i < 8; i++) {
        id = g->ids[i];
        if (D_800A2F14 != 0 && D_800A2F1C[id * 0x1C] == 4) {
            if (D_800A2F74 != 0) {
                D_800A2F74--;
            } else {
                id = -1;
            }
        }
        if (id == -1) {
            break;
        }
        d->ids[i] = id;
        d->pos[i].vx = d->center.vx + D_800807D4[g->formation][i].vx;
        d->pos[i].vy = d->center.vy;
        d->rot[i].vx = 0;
        d->pos[i].vz = d->center.vz + D_800807D4[g->formation][i].vz;
        d->rot[i].vz = 0;
        d->rot[i].vy = g->dir;
        switch (D_800A2F1C[id * 0x1C]) {
        case 18:
            D_800A31FC++;
        case 2:
        case 3:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
            D_800A3054++;
            D_800A31CC++;
            break;
        case 1:
            D_800A3054++;
            D_800A32F4++;
            D_800A2F2C++;
            D_800A34AC++;
            D_800A31CC += 2;
            break;
        case 6:
        case 12:
        case 15:
        case 16:
        case 17:
            D_800A3054 += 6;
            D_800A31CC += 6;
            break;
        case 0:
            D_800A31CC++;
            break;
        case 4:
            D_800A32F4++;
            D_800A2F2C++;
            D_800A34AC++;
            D_800A31CC++;
            break;
        case 5:
        case 13:
        case 14:
            break;
        }
    }
    d->count = i;
    if (g->type == 1 || g->type == 2) {
        D_800A3084[g->node].unkE[3] = -1;
        d->unkA0 = 0;
        d->node = g->node;
        d->unkA4 = D_800A3084[g->node].unkE[1];
        d->body[0].pos.vx = D_800A3084[g->node].x;
        d->unk9E = D_800A3084[g->node].unkE[2];
        d->body[0].pos.vy = d->unk9E;
        d->body[0].rot.vx = 0;
        d->body[0].pos.vz = D_800A3084[g->node].z;
        d->body[0].scale[0] = 0x1000;
        d->body[0].scale[1] = 0x1000;
        d->body[0].scale[2] = 0x1000;
        d->body[0].rot.vz = 0;
        d->body[0].rot.vy = D_800A3084[g->node].unkE[0];
        D_800A344C++;
        d->body[0].unk20 = D_801D70F0[18 + d->unkA4];
        d->unk214 = 0;
        d->unk216 = 0;
        d->unkA8 = (Unk8003D280_Door *)&D_800A3564[D_800A3084[g->node].unk1E].unk2C;
        if (g->type == 1) {
            d->unk218 = 0x20;
            d->unkA2 = -0x1000;
        } else {
            d->unk218 = -0x20;
            d->unkA2 = 0x1000;
        }
        d->unk21A = d->unkA2;
        d->body[0].pos.vy = d->unk9E + d->unkA2;
        for (i = 0; i < d->count; i++) {
            t = D_800A2F1C[d->ids[i] * 0x1C];
            if (t == 13 || t == 14) {
                d->body[1].pos.vy = d->body[0].pos.vy;
                d->body[1].pos.vx = D_800A3084[g->node].x;
                d->body[1].rot.vx = 0;
                d->body[1].pos.vz = D_800A3084[g->node].z;
                d->body[1].rot.vz = 0;
                d->body[1].scale[0] = 0x1000;
                d->body[1].scale[1] = 0x1000;
                d->body[1].scale[2] = 0x1000;
                d->body[1].rot.vy = D_800A3084[g->node].unkE[0];
                d->body[1].unk20 = D_801D70F0[38];
            }
            if (t == 14) {
                d->unk21C = -1;
                d->body[1].unk20 = D_801D70F0[77];
            }
        }
    }
    return -1;
}
#endif

#ifndef NON_MATCHING
INCLUDE_RODATA("asm/dh1/nonmatchings/dh1_2", jtbl_8007AAC0);
#endif

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1_2", D_8007AB0C);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1_2", D_8007AB28);

typedef struct {
    s16 x, y, z;
    u8 pad6[2];
    s16 unk8, unkA, unkC;
    u8 padE[2];
    s16 unk10, unk12, unk14;
    u8 pad16[2];
    s16 unk18, unk1A, unk1C;
    u8 pad1E[0xA];
    s16 type;
    u8 pad2A[2];
    s16 unk2C;
    u8 pad2E[2];
    s16 unk30;
    u8 pad32[0x1A];
    s16 unk4C, unk4E, unk50;
    u8 pad52[0x10];
    s16 unk62;
    u8 anim[2];
    s16 unk66;
    u8 pad68[2];
    s16 unk6A;
    u8 pad6C[4];
    s32 unk70;
    u8 pad74[6];
    s16 unk7A;
    u8 pad7C[8];
    s16 unk84, unk86, unk88, unk8A, unk8C;
    u8 pad8E[3];
    u8 unk91;
    s16 unk92;
    s16 unk94, unk96, unk98;
    u8 pad9A[2];
    s16 unk9C, unk9E, unkA0;
    u8 padA2[2];
    s16 unkA4, unkA6, unkA8;
    u8 padAA[2];
    s32 unkAC, unkB0, unkB4;
    u8 padB8[6];
    s16 unkBE;
    s16 unkC0;
    u8 padC2[6];
    s16 unkC8;
    u8 padCA;
    u8 unkCB;
    u8 padCC[6];
    s16 unkD2, unkD4, unkD6;
    u8 padD8[6];
    s16 unkDE, unkE0;
    u8 padE2[8];
    s16 unkEA;
    s16 unkEC;
    u8 padEE[2];
    s16 unkF0, unkF2, unkF4, unkF6;
    s16 unkF8[3];
    s16 unkFE, unk100, unk102, unk104, unk106, unk108, unk10A, unk10C, unk10E, unk110, unk112;
    s16 vals[8];
    u8 pad124[0x34];
    s16 unk158, unk15A, unk15C, unk15E, unk160;
    u8 pad162[2];
} Unk8003D280_Obj;

typedef struct {
    u8 type;
    u8 unk1, unk2, unk3, unk4, unk5, unk6;
    u8 pad7[2];
    u8 unk9, unkA, unkB;
    s16 vals[8];
} Unk8003D280_Spawn;

typedef struct {
    u8 v[5];
} Unk8003D280_Tbl;

extern Unk8003D280_Tbl D_800A2AB0;
extern u8 *D_800A2F1C;
extern void (*D_80080994[])();
extern char D_8007AB0C[];
extern char D_8007AB28[];
extern struct Task *volatile D_801F7D58;
extern void func_80067670();
extern int printf(const char *fmt, ...);
extern void func_8003E1D0(void);

void func_8003D280(void) {
    Unk8003D280 *d = (Unk8003D280 *)D_800A317C->vals;
    SVECTOR sv;
    Unk8003D280_Tbl tbl = D_800A2AB0;
    Unk8003D280_Spawn *spawn;
    Unk8003D280_Obj *obj;
    struct Task *task;
    struct Task *self;
    Unk800A30B4 *e;
    u32 *p;
    s16 i;
    s16 j;
    s16 *vals;

    for (i = 0; i < d->count; i++) {
        spawn = (Unk8003D280_Spawn *)(D_800A2F1C + d->ids[i] * 0x1C);
        if (spawn->type == 0x13) {
            func_80067670(spawn);
            continue;
        }
        if (D_800A3084[d->node].unk16 == 3) {
            task = (struct Task *)func_80021264(func_8003E1D0, 1, 0x164);
            if (task == NULL) {
                printf(D_8007AB0C);
                return;
            }
            task->saved = D_80080994[spawn->type];
        } else {
            task = (struct Task *)func_80021264(D_80080994[spawn->type], 1, 0x164);
            if (task == NULL) {
                printf(D_8007AB28);
                return;
            }
        }
        obj = (Unk8003D280_Obj *)task->vals;
        p = (u32 *)obj;
        j = 0;
        do {
            *p++ = 0;
            j++;
        } while ((u16)j < 0x59);
        obj->type = spawn->type;
        obj->x = d->pos[i].vx;
        obj->y = d->pos[i].vy;
        obj->z = d->pos[i].vz;
        obj->unk62 = func_8003D890((Unk80045164 *)obj);
        if (obj->unk62 == -1) {
            self = D_800A317C;
            D_800A317C = task;
            func_80021554();
            D_800A317C = self;
            return;
        }
        obj->unkBE = 0;
        obj->unk10 = 0;
        obj->unk12 = d->rot[i].vy;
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
        vals = obj->vals;
        obj->unk112 = obj->unk12;
        obj->unk8 = obj->x;
        obj->unk70 = (s16)func_8001E9DC(0x1000);
        obj->unk6A = 0xA4;
        obj->unk66 = 0;
        obj->unk7A = 0;
        obj->unkD4 = 0;
        obj->unkEA = func_8001E9DC(50) + 20;
        obj->unk160 = func_8001E9DC(70) + 20;
        obj->unk10E = 10;
        obj->unk9C = 0;
        obj->unk9E = 0;
        obj->unkA0 = 0;
        obj->unkA4 = 0;
        obj->unkA6 = 0;
        obj->unkA8 = 0;
        obj->unkAC = 200;
        obj->unkB0 = 0x380;
        obj->unkB4 = 200;
        obj->unkC0 = 0;
        obj->unkBE = 0;
        obj->unkC8 = 0;
        obj->unkDE = 0;
        obj->unkE0 = 0;
        obj->unk104 = 0;
        obj->unk106 = 0;
        obj->unk108 = 1;
        obj->unk94 = obj->x;
        obj->unk96 = obj->y;
        obj->unk98 = obj->z;
        obj->unkCB = obj->unk62;
        obj->unk100 = spawn->unk2 * 5;
        obj->unkFE = 0;
        for (j = 0; j < 3; j++) {
            obj->unkF8[i] = 0;
        }
        obj->unkF4 = spawn->unk3 - 1;
        if (obj->unkF4 < 0) {
            obj->unkF4 = 0;
        }
        if (spawn->unkA != 0) {
            obj->unkF8[spawn->unkA - 1] = spawn->unkB;
        }
        obj->unk102 = spawn->unk4;
        obj->unkD2 = spawn->unk5;
        obj->unkF2 = spawn->unk6 + 1;
        obj->unk10A = 0x352;
        obj->unk10C = 0x1400;
        obj->unk110 = tbl.v[spawn->unk9];
        obj->unkD6 = d->node;
        obj->unkF0 = 0;
        obj->unkEC = 3;
        obj->unk158 = 0;
        obj->unk15C = 0;
        obj->unk15E = 0;
        func_80024D00((Obj80024D00 *)obj->anim);
        func_80024DA8((Anim *)obj->anim, 8, 0, 0xA4, 4);
        func_80024DA8((Anim *)obj->anim, D_8007C560[obj->unkF4], 0, 0xA4, 4);
        if (spawn->unk1 >= 4 && spawn->unk1 < 9) {
            obj->unk15A = 1;
        } else {
            obj->unk15A = 0;
        }
        e = &D_800A30B4[spawn->unk1];
        obj->unk84 = e->unk0;
        obj->unk86 = e->unk2;
        obj->unk88 = e->unk4;
        obj->unk8A = e->unk6;
        obj->unk8C = e->unk8;
        obj->unk91 = e->unkA;
        obj->unk92 = 0;
        switch (obj->type) {
        case 0:
            D_801F7D50.unk0 = task;
            obj->unkF2 = D_801D2068.unk2E.unkC;
            obj->unkF4 = D_801D2068.unk2E.unk8;
            obj->unkF6 = D_801D2068.unk2E.unkA;
            obj->unk100 = D_801D2068.unk2E.unk0;
            obj->unkF8[0] = D_801D2068.unk2E.unk10;
            obj->unkF8[1] = D_801D2068.unk2E.unk12;
            obj->unkF8[2] = D_801D2068.unk2E.unk14;
            break;
        case 6:
        case 12:
        case 15:
        case 16:
        case 17:
            D_801F7D58 = task;
            /* fallthrough */
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 7:
        case 8:
        case 9:
        case 11:
        case 18:
            for (j = 0; j < 8; j++) {
                vals[j] = spawn->vals[j];
            }
            break;
        }
    }
}

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1_2", D_8007AB8C);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1_2", D_800A2AB0);

s16 func_8003D890(Unk80045164 *obj) {
    s16 i;

    for (i = 0; i < 0x80; i++) {
        if (D_801FBDC8[i] == 0) {
            D_801FBDC8[i] = obj;
            return i;
        }
    }
    return -1;
}

extern s16 D_801C1EF6;
extern s16 D_800A61B0[];

void func_8003D8EC(Unk80045164 *obj, s16 arg1) {
    s32 params[6];

    if (obj->unk62 != -1) {
        D_801FBDC8[obj->unk62] = NULL;
    }
    switch (obj->unk28) {
    case 13:
        break;
    case 4:
        D_800A31CC--;
        D_800A32F4--;
        if (arg1) {
            D_800A318C++;
        } else {
            D_800A2EE8++;
        }
        if (D_800A32F4 == 0 && D_800A2F14 != 0 && D_800A2F74 == 0) {
            if (arg1) {
                params[0] = 0x33;
                params[1] = 0x3FFF;
                params[2] = 0;
                params[3] = 0x400;
                params[4] = 0;
                params[5] = 1;
                params[3] = D_801C1EF6 + 0x400;
                func_8004FB78(params);
            }
            D_800A61B0[6] = -1;
        }
        break;
    case 18:
        D_800A31FC--;
        D_800A3504++;
    default:
        D_800A31CC--;
        D_800A3054--;
        D_800A2FD4++;
        if (D_800A3054 == 0 && D_800A2F14 == 0) {
            params[0] = 0x33;
            params[1] = 0x3FFF;
            params[2] = 0;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 1;
            params[3] = D_801C1EF6 + 0x400;
            func_8004FB78(params);
            D_800A61B0[6] = -1;
        }
        break;
    }
}

extern void func_8003D280(void);

void func_8003DAE8(void) {
    func_8003D280();
    func_80021554();
}

void func_8003DB10(void) {
    func_8003D280();
    func_80021554();
}

typedef struct {
    s16 x, y, z;
    u8 pad6[2];
    s16 unk8, unkA, unkC;
    u8 padE[2];
    SVECTOR rot;
    u8 pad18[0xA];
    s16 unk22;
    u8 pad24[4];
    s16 type;
    u8 pad2A[0x22];
    s16 unk4C, unk4E, unk50;
    u8 pad52[0x12];
    u8 anim[6];
    s16 unk6A;
    u8 pad6C[0x28];
    s16 unk94, unk96, unk98;
    u8 pad9A[4];
    s16 unk9E;
    u8 padA0[4];
    s16 unkA4, unkA6, unkA8;
    u8 padAA[0x12];
    s16 unkBC, unkBE, unkC0, unkC2;
    u8 padC4[4];
    s16 unkC8;
    u8 padCA[8];
    s16 unkD2, unkD4, unkD6, unkD8, unkDA, unkDC;
    u8 padDE[0x36];
    s16 unk114, unk116, unk118;
} Unk8003DB38;

typedef struct {
    Anim anim;
    s16 unk20[5];
    s16 unk2A;
    s8 unk2C;
    u8 unk2D;
    s16 unk2E;
} Unk8003DB38_Part;

typedef struct {
    s16 v[20];
} Unk8003DB38_Tbl;

extern Unk8003DB38_Tbl D_8007AB8C;
extern s16 func_800395C0(s16 a, s16 b);
extern s32 func_80043A90(SVECTOR *a, SVECTOR *b);
extern short func_80043D68(short a, short b, short scale);
extern SVECTOR D_800A34B4;

void func_8003DB38(void) {
    s32 c;
    s32 sn;
    Unk8003DB38 *obj = (Unk8003DB38 *)D_800A317C->vals;
    SVECTOR *sub = (SVECTOR *)&obj->unk114;
    SVECTOR *pt = sub;
    Unk8003DB38_Part part;
    Unk8002A35C pos;
    Unk8003DB38_Tbl tbl = D_8007AB8C;
    Unk800A30B4 *e;
    u32 *ot;
    s32 tmp;
    s32 dist;
    s16 a;
    s16 r;
    s16 j;

    dist = func_80043B6C(&pos, obj);
    a = func_80028B04(&pos, (Unk8002A35C *)obj) & 0xFFF;
    obj->unk22 = a;
    obj->rot.vy = func_80043814(obj->rot.vy, a, 0x80) & 0xFFF;
    if (obj->rot.vy == obj->unk22) {
        obj->unk4C = func_800395C0(obj->x, pos.x);
        obj->unk50 = func_800395C0(obj->z, pos.z);
        obj->unk4E = 0;
        obj->x += obj->unk4C;
        obj->z += obj->unk50;
        obj->unk6A = func_80043A90((SVECTOR *)&obj->unk8, (SVECTOR *)obj) * 4;
        obj->unk8 = obj->x;
        obj->unkA = obj->y;
        obj->unkC = obj->z;
        func_80024EF0((Anim *)obj->anim);
        obj->unkD4 += obj->unkDA;
    }
    func_80031200((Unk80031200 *)obj);
    obj->unkC8 = 0;
    obj->unkBC = 0;
    func_80041C48((Unk800436E4_Probe *)&obj->unk94);
    if (obj->unkC0 != 0) {
        obj->x += obj->unkA4;
        obj->y += obj->unkA6;
        obj->z += obj->unkA8;
        obj->unk50 >>= 1;
    }
    obj->unkA4 = 0;
    obj->unkA6 = 0;
    obj->unkA8 = 0;
    obj->unkC0 = 0;
    obj->unkC2 = 0;
    obj->unk94 = obj->x;
    obj->unk96 = obj->y;
    obj->unk98 = obj->z;
    obj->unk9E = -obj->rot.vy;
    obj->y = func_80023E80(obj, &tmp, &tmp);
    if (obj->type == 13) {
        pt->vx = obj->x;
        pt->vy = obj->y;
        pt->vz = obj->z;
        func_80032344((Unk80032344 *)pt, 1);
    } else {
        func_80031320((Unk80045164 *)obj);
    }
    switch (obj->type) {
    case 6:
    case 12:
    case 15:
    case 16:
    case 17:
        func_80024A2C((Obj80024D00 *)obj->anim, (Obj80024D00 *)&part);
        e = &D_800A30B4[tbl.v[obj->type]];
        part.unk20[0] = e->unk0;
        part.unk20[1] = e->unk2;
        part.unk20[2] = e->unk4;
        part.unk20[3] = e->unk6;
        part.unk20[4] = e->unk8;
        part.unk2D = e->unkA;
        for (j = 0; j < 5; j++) {
            s32 sx = (D_800854C0[(j << 9) & 0xFFF] * 3) >> 5;
            s32 sz = (D_800854C0[((j << 9) + 0x400) & 0xFFF] * 3) >> 5;
            pos.x = sx + obj->x;
            pos.y = obj->y;
            pos.z = sz + obj->z;
            if (func_8002501C(&pos, &obj->rot, 0xFFF, 0, &part.anim) == 9 && D_800A326C >= 9) {
                ot = &D_800A32E4[D_800A326C];
                if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                    AddPrims(ot, D_800A2FAC + 0x14, D_800A2FAC);
                }
            }
        }
        break;
    case 1:
        func_80024A2C((Obj80024D00 *)obj->anim, (Obj80024D00 *)&part);
        e = &D_800A30B4[sub->vy];
        part.unk20[0] = e->unk0;
        part.unk20[1] = e->unk2;
        part.unk20[2] = e->unk4;
        part.unk20[3] = e->unk6;
        part.unk20[4] = e->unk8;
        part.unk2D = e->unkA;
        r = obj->rot.vy;
        sn = D_800854C0[r];
        c = D_800854C0[(r + 0x400) & 0xFFF];
        D_800A34B4.vx = (-(sn << 9) >> 12) + obj->x;
        D_800A34B4.vy = obj->y;
        D_800A34B4.vz = ((c << 9) >> 12) + obj->z;
        if (func_8002501C(&D_800A34B4, &obj->rot, 0xFFF, 0, &part.anim) == 9) {
            ot = &D_800A32E4[D_800A326C];
            if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                AddPrims(ot, D_800A2FAC + 0x14, D_800A2FAC);
            }
        }
        break;
    }
    if (obj->unkD4 >= 0x1000) {
        if (dist > 0x140) {
            obj->unkD4 -= obj->unkDA;
            return;
        }
        obj->unkD4 = 0;
        obj->unkD6 = obj->unkD8;
        obj->unkD8 = func_80043770(obj->unkD8, obj->unkDC);
        obj->unkDA = func_80043D68(obj->unkD6, obj->unkD8, obj->unkD2);
        obj->unkA4 = 0;
        obj->unkA6 = 0;
        obj->unkA8 = 0;
        obj->unkC0 = 0;
        obj->unkBE = 0;
        obj->unkC8 = 0;
        obj->unk4C = 0;
        obj->unk4E = 0;
        obj->unk50 = 0;
        D_800A317C->func = D_800A317C->saved;
    }
}

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1_2", D_8007ABFC);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1_2", D_8007AC20);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1_2", D_8007AC34);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1_2", D_8007AC48);

typedef struct {
    s16 x, y, z;
    s16 pad6;
    s16 rx, ry, rz;
    s16 padE;
    s32 sx, sy, sz;
    s32 pad1C;
    s32 unk20;
} Unk8003E1D0_Model;

typedef struct {
    s16 x, y, z;
    s16 pad6;
    s16 unk8, unkA, unkC;
    s16 padE[2];
    s16 unk12;
    u8 pad14[0x14];
    s16 unk28;
    u8 pad2A[0x22];
    s16 unk4C, unk4E, unk50;
    u8 pad52[0x5A];
    s32 unkAC;
    s32 padB0;
    s32 unkB4;
    u8 padB8[0x1C];
    s16 unkD4, unkD6, unkD8, unkDA, unkDC;
    u8 padDE[4];
    s16 unkE2, unkE4;
    u8 padE6[0x2E];
    Unk8003E1D0_Model model;
} Unk8003E1D0;

extern SVECTOR D_800A34B4;
extern SVECTOR D_800A3544;
extern s16 func_80043CC4(s16 id);
extern short func_80043D68(short a, short b, short scale);
extern void func_8004379C(short id, SVECTOR *out);
extern void func_8003DB38(void);

void func_8003E1D0(void) {
    Unk8003E1D0 *obj = (Unk8003E1D0 *)D_800A317C->vals;
    Unk8003E1D0_Model *m = &obj->model;
    s32 d, e;

    obj->unkD8 = obj->unkDC = func_80043CC4(obj->unkD6);
    func_8004379C(obj->unkD6, &D_800A34B4);
    func_8004379C(obj->unkD8, &D_800A3544);
    d = func_8002A35C((Unk8002A35C *)&D_800A34B4, (Unk8002A35C *)&D_800A3544);
    e = func_8002A35C((Unk8002A35C *)obj, (Unk8002A35C *)&D_800A3544);
    obj->unkD4 = (d < e ? 0x200000 : 0x400000) / d;
    obj->unkDA = func_80043D68(obj->unkD6, obj->unkD8, 0x40);
    obj->unk4C = 0;
    obj->unk4E = 0;
    obj->unk50 = 0;
    obj->unk8 = obj->x;
    obj->unkA = obj->y;
    obj->unkC = obj->z;
    obj->unkE2 = func_8001E9DC(20) + 20;
    obj->unkE4 = 0;
    obj->unkAC = 100;
    obj->unkB4 = 100;
    if (obj->unk28 == 13) {
        m->x = obj->x;
        m->y = obj->y;
        m->z = obj->z;
        m->rx = 0;
        m->ry = obj->unk12;
        m->rz = 0;
        m->sx = 0x1000;
        m->sy = 0x1000;
        m->sz = 0x1000;
        m->unk20 = D_801D70F0[38];
        obj->unkD4 = 0;
    }
    D_800A317C->func = func_8003DB38;
}

void func_8003E384(Unk80045164 *obj) {
    obj->unk94.f18 = func_800437C8(obj->unk94.f18, 200, 2);
    obj->unk94.f20 = func_800437C8(obj->unk94.f20, 200, 2);
}

extern int CdSync(int mode, unsigned char *result);
extern int CdInit(void);

void func_8003E3CC(void) {
    u8 result[8];

    CdSync(0, result);
    CdControl(10, 0, result);
    CdSync(0, result);
    CdInit();
}

typedef struct {
    s32 offset;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} PackEntry;

typedef struct {
    s32 count;
    PackEntry entries[1];
} Pack;

void *func_8003E414(void *data, s16 i) {
    Pack *pack = data;
    return (u8 *)pack + pack->entries[i].offset;
}

u32 func_8003E42C(void *data, s16 i) {
    return ((Pack *)data)->entries[i].unk4;
}

s32 func_8003E444(void *data, s16 i) {
    return ((Pack *)data)->entries[i].unk8;
}

s32 func_8003E45C(void *data, s16 i) {
    return ((Pack *)data)->entries[i].unkC;
}

void func_8003E474(void) {
}

extern volatile s16 D_800A2F84;

void func_8003E47C(void) {
    D_800A2F84 = 20;
}

extern char D_8007ABFC[];
extern int printf(const char *fmt, ...);
extern int ResetGraph(int mode);
extern void PadStop(void);
extern void StopPAD(void);
extern void func_80076F04(void);
extern void func_8006B188(s16);

void func_8003E490(void) {
    printf(D_8007ABFC);
    ResetGraph(3);
    PadStop();
    StopPAD();
    func_80076F04();
    func_800206CC();
    func_8006B188(1);
}

typedef struct {
    u8 loc[4];
    s32 size;
    u8 pad8[0x10];
} CdFileEntry;

extern volatile s16 D_800A345C;
extern volatile s16 D_800A334C;
extern volatile s16 D_800A34E4;
extern volatile s16 D_800A3124;
extern volatile s16 D_800A2F94;
extern s16 D_800A2FA4;
extern u32 *D_800A3254;
extern u8 *D_800A2C0C;
extern char D_8007AC20[];
extern char D_8007AC34[];
extern char D_8007AC48[];
extern int ResetCallback(void);
extern void CdReadCallback(void (*func)());
extern int printf(const char *fmt, ...);
extern void func_8003E3CC(void);
extern void func_8003E490(void);

void func_8003E4E8(void) {
    u8 unused[8];
    u8 result[8];
    CdFileEntry *e;
    s16 r;

    if (D_800A345C != 0) {
        r = CdSync(1, result);
        printf(D_8007AC20, result[0]);
        printf(D_8007AC34, r);
        if (r == 5) {
            D_800A334C = 601;
        } else if (r == 2) {
            ResetCallback();
            CdReadCallback(func_8003E47C);
            CdRead((u32)(((CdFileEntry *)D_800A2C0C)[D_800A3124].size + 0x7FF) >> 11, D_800A3254, 0x80);
            D_800A345C = 0;
        }
    }
    if (D_800A2F84 != 0) {
        D_800A2F84--;
        if (D_800A2F84 == 0) {
            func_800206CC();
            D_800A2FA4 = 0;
            D_800A317C->func = D_800A34A4;
            return;
        }
    }
    D_800A334C++;
    if (D_800A334C >= 601) {
        printf(D_8007AC48);
        D_800A34E4++;
        if (D_800A34E4 >= 4) {
            func_8003E490();
        }
        D_800A334C = 0;
        D_800A2F84 = 0;
        ResetCallback();
        CdReadCallback(NULL);
        if (D_800A2F94 != 0) {
            D_800A345C = 100;
            D_800A2F94 = 0;
        } else {
            D_800A345C = 25;
        }
        e = &((CdFileEntry *)D_800A2C0C)[D_800A3124];
        func_8003E3CC();
        CdControl(0x15, e->loc, 0);
    }
}

void func_8003E77C(void *dest, s32 arg1) {
    s32 file;

    D_800A34E4 = 0;
    D_800A334C = 0;
    D_800A2F84 = 0;
    file = arg1;
    D_800A2FA4 = file;
    ResetCallback();
    if (D_800A2F94 != 0) {
        D_800A345C = 100;
    } else {
        D_800A345C = 30;
    }
    D_800A3124 = file;
    D_800A3254 = dest;
    if (((CdFileEntry *)D_800A2C0C)[(s16)file].size == 0) {
        func_8003E490();
    }
    CdControl(0x15, ((CdFileEntry *)D_800A2C0C)[(s16)file].loc, 0);
    D_800A2F94 = 0;
}

typedef struct {
    s16 unk0;
    s16 next;
    u8 pad4[0x20];
    s16 *file;
} Unk8003E970;

extern s16 D_800A2FFC;
extern s16 D_800A2F54;
extern void *D_800A310C;
extern void *D_800A3154;
extern s16 D_800809E4[];
extern struct Unk800584A4 *D_800A3564;
extern volatile s16 D_800A2F94;
extern void *func_8001FE84(s32 size);
extern void CdReadCallback(void (*func)());
extern void func_8003E47C();
extern void func_8003F9F8();

void func_8003E85C(void) {
    Unk8003E970 *data;

    D_800A2FFC = 0;
    data = (Unk8003E970 *)D_800A317C->vals;
    D_800A2F54 = 7;
    D_800A33E4 = D_800A310C;
    D_800A3154 = func_8001FE84(0x8400);
    D_800A340C = func_8001FE84(0x10000);
    D_800A30B4 = func_8001FE84(0xF0);
    D_800A3564 = func_8001FE84(D_800809E4[D_800A307C] * 180);
    D_800A2F94 = -1;
    CdReadCallback(func_8003E47C);
    func_8003E77C(D_800A33E4, D_800A307C + 0x55);
    data->unk0 = 0;
    D_800A34A4 = func_8003F9F8;
    D_800A317C->func = func_8003E4E8;
}

void func_8003E970(void) {
    Unk8003E970 *data = (Unk8003E970 *)D_800A317C->vals;
    s16 *file = data->file;
    s16 end = *file;
    s16 done = 0;
    s16 i;

    if (data->next + 50 < *file) {
        end = data->next + 50;
    } else {
        done = -1;
    }
    for (i = data->next; i < end; i++) {
        D_801D70F0[i] = (s32)D_800A33E4;
        D_800A33E4 = func_8003219C(func_8003E414(file, i), D_800A33E4);
    }
    data->next = end;
    if (done) {
        D_800A317C->func = func_8003F9F8;
    }
}

extern u16 *D_800A3004;
extern u16 *D_800A2F5C;
extern u16 D_800A79FE;

void func_8003EA9C(void *file) {
    u16 *p;

    D_800A3004 = p = func_8003E414(file, 0);
    D_800A2F5C = p + 3;
    D_800A79FE = *p;
}

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad6;
} MapVert;

typedef struct {
    MapVert *v[4];
    u16 shade;
    u16 flags;
} MapFace;

typedef struct {
    u8 pad0[4];
    u16 w;
    u8 pad6[2];
    u16 h;
    u8 padA[2];
    s32 nfaces;
    s32 nverts;
    MapFace faces[1];
} MapHdr;

extern s16 D_801D72F0[];
extern u16 D_80080A18[];

void func_8003EAE0(void *file) {
    MapHdr *hdr = func_8003E414(file, 3);
    MapFace *f;
    MapVert *verts;
    GridCell *c;
    MapVert *a;
    MapVert *b;
    s32 i;
    s32 j;
    s16 k;
    s16 dx;
    s16 dz;
    u16 w;
    u16 h;
    s32 nv;
    GridCell *vc;
    s16 t;

    w = hdr->w;
    D_800A79F0.w = w;
    h = hdr->h;
    D_800A79F0.h = h;
    D_800A79F0.nfaces = hdr->nfaces;
    nv = hdr->nverts;
    D_800A79F0.unk0 = 1;
    f = D_800A79F0.faces = hdr->faces;
    D_800A79F0.cells = (GridCell *)&f[D_800A79F0.nfaces];
    vc = &D_800A79F0.cells[D_800A79F0.w * D_800A79F0.h];
    D_800A79F0.z = D_800A79F0.h >> 1;
    D_800A79F0.unkA = w << 9;
    D_800A79F0.unkC = h << 9;
    D_800A79F0.x = D_800A79F0.w >> 1;
    D_800A79F0.nverts = nv;
    D_800A79F0.verts = (MapVert *)vc;
    verts = D_800A79F0.verts;
    c = D_800A79F0.cells;
    for (i = 0; i < D_800A79F0.nverts; i++) {
        verts[i].y += D_80080A18[D_800A307C];
    }
    i = D_800A79F0.w * D_800A79F0.h;
    while (i--) {
        c->unk4 = 0;
        if ((s32)c->faces == -1) {
            c->faces = NULL;
        } else {
            c->faces = (Unk80032344_Face *)&f[(s32)c->faces];
        }
        c++;
    }
    for (i = 0; i < D_800A79F0.nfaces; i++, f++) {
        D_801D72F0[f->flags & 0x1F]++;
        j = (s32)f->v[0];
        f->v[0] = &verts[j];
        j = (s32)f->v[1];
        f->v[1] = &verts[j];
        j = (s32)f->v[2];
        f->v[2] = &verts[j];
        if ((s32)f->v[3] == -1) {
            f->v[3] = f->v[2];
        } else {
            f->v[3] = &verts[(s32)f->v[3]];
        }
        k = (s16)f->flags >> 9;
        if (D_800A307C == 0) {
            if (k != 0) {
                k--;
            }
        } else if (k == 8) {
            k = 7;
        }
        f->flags = (k << 8) | (f->flags & 0xFF);
        if (f->shade == 0) {
            f->flags |= (func_8001E9DC(15) << 8) + 4;
            func_8001E9DC(15);
            f->shade = 0x7F;
            f->flags |= 0x304;
        }
        f->shade *= 44;
        t = f->flags & 0x1F;
        if (t >= 30) {
            a = f->v[1];
            b = f->v[0];
            dx = (a->x - b->x) >> 1;
            dz = (a->z - b->z) >> 1;
            f->v[0]->x += dx;
            f->v[0]->z += dz;
            f->v[1]->x = SquareRoot0(dx * dx + dz * dz);
        } else if (t == 15) {
            f->flags = (f->flags & 0xFF00) | 2;
        }
    }
}

extern u32 func_8003E42C(void *, s16);

void func_8003EEA8(void *file) {
    Unk80043CC4 *node;
    u32 count;
    u32 n;
    s16 i;

    D_800A3084 = func_8003E414(file, 1);
    count = func_8003E42C(file, 1) >> 5;
    i = 0;
    while (1) {
        n = count--;
        if (n == 0) break;
        node = &D_800A3084[i];
        i++;
        node->x -= D_800A79F0.x << 9;
        node->z -= D_800A79F0.z << 9;
        node->unkE[0] = 0;
        node->unkE[1] = 0;
        node->unkE[2] = 0;
        node->unkE[3] = 0;
    }
    D_800A31DC = i;
}

typedef struct {
    u16 n;
    s32 off;
} Unk8003EF64_Entry;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    u16 unkA;
} Unk8003EF64_Def;

extern u8 *D_800A2F1C;
extern u8 *D_800A32EC;
extern u16 D_800A30BC;
extern u16 D_800A3434;

void func_8003EF64(void *file) {
    Unk8003EF64_Entry *hdr;
    u16 *src;
    s16 i;

    hdr = func_8003E414(file, 4);
    D_800A3474 = (u8 *)hdr + hdr[0].off;
    D_800A2F1C = (u8 *)hdr + hdr[1].off;
    src = (u16 *)((u8 *)hdr + hdr[2].off);
    D_800A32EC = (u8 *)hdr + hdr[3].off;
    D_800A2F6C = hdr[0].n;
    D_800A30BC = hdr[1].n;
    D_800A3434 = hdr[3].n;
    D_800A324C = hdr[2].n;
    for (i = 0; i < D_800A324C; i++) {
        ((Unk8003EF64_Def *)D_800A30B4)[i].unk0 = src[0] * 0x2C;
        ((Unk8003EF64_Def *)D_800A30B4)[i].unk2 = src[1] * 0x2C;
        ((Unk8003EF64_Def *)D_800A30B4)[i].unk4 = src[2] * 0x2C;
        ((Unk8003EF64_Def *)D_800A30B4)[i].unk6 = src[3] * 0x2C;
        ((Unk8003EF64_Def *)D_800A30B4)[i].unk8 = src[4] * 0x2C;
        ((Unk8003EF64_Def *)D_800A30B4)[i].unkA = src[5];
        src += 6;
    }
}

// NON_MATCHING: register allocation and instruction order throughout, about 360 lines
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1_2", func_8003F0E4);
#else
typedef struct {
    s16 unk0;
    s16 index;
    u8 pad4[0x24];
    u16 *script;
} Unk8003F0E4_Vals;

typedef struct {
    s32 unk0;
    s32 unk4;
    s16 unk8;
    u16 unkA;
} Unk800A7A0C_Cell;

/* One wall piece: its corners relative to the cell, and the code of the piece chained after it. */
typedef struct {
    s16 x0, z0, x1, z1;
    u16 next;
} Unk8008041C_Wall;

typedef struct {
    s16 dx, dz;
    s16 unk4, unk6;
    s16 unk8;
} Unk80080A4C_Box;

/* Unk800584A4 from 0x2C: a vertical quad, four corner pointers and the corners. */
typedef struct {
    SVECTOR *v[4];
    s16 unk10;
    s16 unk12;
    SVECTOR p[4];
    s16 unk34;
    s16 unk36;
} Unk8003F0E4_Quad;

extern u16 D_800A79F6;
extern Unk800A7A0C_Cell *D_800A7A0C;
extern s32 D_80080254[];
extern Unk8008041C_Wall D_8008041C[], D_800804BC[];
extern Unk80080A4C_Box D_80080A4C[], D_80080AEC[];
extern s16 D_8008055C[][3];
extern u16 D_80080574[];
extern void (*D_8008008C[])(Unk800584A4 *obj, s32 type, s32 variant);

void func_8003F0E4(void) {
    Unk8003F0E4_Vals *vals;
    u16 *script;
    Unk800584A4 *obj;
    Unk800584A4 *cur;
    Unk8003F0E4_Quad *quad;
    Unk800A7A0C_Cell *cell;
    s16 left;
    s16 tmp;
    s16 alt;
    s16 h;
    u16 code;
    u16 next;
    s32 type;
    s32 variant;
    s32 kind;
    s32 shade;
    s32 x, z;
    s32 done;

    vals = (Unk8003F0E4_Vals *)D_800A317C->vals;
    script = vals->script;
    D_800A301C = vals->index;
    left = 50;
    if (D_800A301C < D_800A3074) {
        do {
            obj = &D_800A3564[D_800A301C];
            obj->unk2A = -1;
            obj->unk2 = 0x400;
            obj->unk0 = *script++ - (D_800A79F2 << 9);
            obj->unk4 = *script++ - (D_800A79F4 << 9);
            code = *script;
            obj->unk28 = code;
            script += 2;
            tmp = obj->unk0 + (D_800A79F2 << 9);
            tmp /= 1024;
            obj->unkAC = tmp + (((s16)(obj->unk4 + (D_800A79F4 << 9)) / 1024) << 5);
            type = (s16)code >> 8;
            obj = &D_800A3564[D_800A301C];
            obj->unk2 = func_80023E80(obj, (s32 *)&tmp, (s32 *)&tmp);
            obj->unk24 = (obj->unk0 >> 9) + D_800A79F2;
            obj->unk26 = (obj->unk4 >> 9) + D_800A79F4;
            cell = &D_800A7A0C[D_800A79F6 * obj->unk26 + obj->unk24];
            cell->unk4 = D_80080254[type];
            variant = code & 0xFF;
            cell->unkA = D_800A301C;
            obj->unkB2 = D_800A301C;
            if (type < 0x30) {
                alt = type >= 0x20 ? -1 : 0;
                kind = type;
                do {
                    kind &= 0xF;
                    obj = &D_800A3564[D_800A301C];
                    quad = (Unk8003F0E4_Quad *)&obj->unk2C;
                    shade = obj->unk28 >> 12;
                    x = obj->unk0 & ~0x1FF;
                    obj->unk0 = x + 0x100;
                    z = obj->unk4 & ~0x1FF;
                    obj->unk4 = z + 0x100;
                    if (alt) {
                        tmp = (D_800804BC[kind].x0 - D_800804BC[kind].x1) >> 1;
                    } else {
                        tmp = (D_8008041C[kind].x0 - D_8008041C[kind].x1) >> 1;
                    }
                    cur = &D_800A3564[D_800A301C];
                    cur->unk98 = 0xBD3;
                    cur->unk7E = cur->unk2;
                    if (alt) {
                        cur->unk7C = x + D_80080AEC[kind].dx;
                        cur->unk80 = z + D_80080AEC[kind].dz;
                        cur->unk94 = D_80080AEC[kind].unk4;
                        cur->unk9C = D_80080AEC[kind].unk6;
                        cur->unk86 = D_80080AEC[kind].unk8;
                    } else {
                        cur->unk7C = x + D_80080A4C[kind].dx;
                        cur->unk80 = z + D_80080A4C[kind].dz;
                        cur->unk94 = D_80080A4C[kind].unk4;
                        cur->unk9C = D_80080A4C[kind].unk6;
                        cur->unk86 = D_80080A4C[kind].unk8;
                    }
                    D_800A3564[D_800A301C].unkA6 = 0;
                    quad->unk12 = 0x300;
                    quad->unk36 = variant >> 6;
                    quad->unk10 = D_8008055C[(variant >> 4) & 3][shade] * 44;
                    if (alt) {
                        quad->p[3].vx = quad->p[0].vx = x + D_800804BC[kind].x0;
                        quad->p[3].vz = quad->p[0].vz = z + D_800804BC[kind].z0;
                        quad->p[2].vx = quad->p[1].vx = x + D_800804BC[kind].x1;
                        h = z + D_800804BC[kind].z1;
                    } else {
                        quad->p[3].vx = quad->p[0].vx = x + D_8008041C[kind].x0;
                        quad->p[3].vz = quad->p[0].vz = z + D_8008041C[kind].z0;
                        quad->p[2].vx = quad->p[1].vx = x + D_8008041C[kind].x1;
                        h = z + D_8008041C[kind].z1;
                    }
                    quad->p[2].vz = quad->p[1].vz = h;
                    cur = &D_800A3564[D_800A301C];
                    quad->p[1].vy = quad->p[0].vy = cur->unk2;
                    quad->v[0] = &quad->p[0];
                    quad->v[1] = &quad->p[1];
                    quad->v[2] = &quad->p[2];
                    quad->v[3] = &quad->p[3];
                    quad->unk34 = 0;
                    h = D_80080574[variant & 0xF] + D_80080A18[D_800A307C];
                    quad->p[3].vy = quad->p[2].vy = h;
                    cur->unkA6 = 0;
                    next = alt ? D_800804BC[kind].next : D_8008041C[kind].next;
                    if (next != 0) {
                        quad->unk34 = -1;
                        cur = &D_800A3564[D_800A301C];
                        code = next | (cur->unk28 & 0xF0FF);
                        cur[1].unk28 = code;
                        kind = (s16)code >> 8;
                        done = 0;
                        cur = &D_800A3564[D_800A301C];
                        alt = 0;
                        cur[1].unk2A = -1;
                        D_800A301C++;
                        D_800A3074++;
                        cur[1].unk0 = cur->unk0;
                        cur[1].unk2 = cur->unk2;
                        cur[1].unk4 = cur->unk4;
                        cur[1].unk24 = cur->unk24;
                        cur[1].unk26 = cur->unk26;
                    } else {
                        done = 1;
                    }
                } while (!done);
            } else {
                D_8008008C[type](&D_800A3564[D_800A301C], type, variant);
            }
            left--;
        } while (left != 0 && ++D_800A301C < D_800A3074);
    }
    vals->script = script;
    vals->index = D_800A301C + 1;
    if (D_800A301C >= D_800A3074) {
        D_800A317C->func = func_8003F9F8;
    }
}
#endif

typedef struct {
    s16 step;
    s16 unk2;
    u8 pad4[0x20];
    void *unk24;
    u16 *unk28;
} Unk8003F9F8;

extern void func_80040010(void *file);
extern s32 SpuIsTransferCompleted(s32 flag);
extern s16 D_801D72F0[];
extern void func_8003EAE0(void *file);
extern s32 *D_800A32B4;
extern s32 D_800A2FDC;
extern void func_800418DC(void *file);
extern s16 D_800A3074;
extern void func_8003F0E4(void);

void func_8003F9F8(void) {
    Unk8003F9F8 *d = (Unk8003F9F8 *)D_800A317C->vals;
    s16 i;

    switch (d->step) {
    case 0:
        func_80040010(D_800A33E4);
        break;
    case 1:
        D_800A339C = func_800504F0(0x28, func_8003E414(D_800A33E4, 4));
        break;
    case 2:
        if (SpuIsTransferCompleted(0) == 0) {
            return;
        }
        for (i = 0; i < 32; i++) {
            D_801D72F0[i] = 0;
        }
        d->unk2 = 0;
        d->unk24 = func_8003E414(D_800A33E4, 3);
        D_800A317C->func = func_8003E970;
        break;
    case 3:
        func_8003E77C(D_800A33E4, D_800A307C + 0x6E);
        D_800A34A4 = func_8003F9F8;
        D_800A317C->func = func_8003E4E8;
        break;
    case 4:
        func_8003EA9C(D_800A33E4);
        break;
    case 5:
        func_8003EAE0(D_800A33E4);
        break;
    case 6:
        func_8003EEA8(D_800A33E4);
        break;
    case 7:
        D_800A32B4 = func_8003E414(D_800A33E4, 6);
        D_800A2FDC = (s32)func_8003E414(D_800A33E4, 7);
        func_800418DC(D_800A33E4);
        break;
    case 8:
        func_8003EF64(D_800A33E4);
        break;
    case 9:
        d->unk2 = 0;
        d->unk28 = func_8003E414(D_800A33E4, 8);
        D_800A3074 = *d->unk28;
        if (D_800A3074 != 0) {
            D_800A301C = 0;
            d->unk28 += 2;
            D_800A317C->func = func_8003F0E4;
        }
        break;
    case 10:
        D_800A31B4 = func_8003E414(D_800A33E4, 5);
        D_800A33E4 = func_8003E414(D_800A33E4, 8);
        *(s32 *)((struct Task *)D_801F7D24)->vals = 0;
        D_800A2FEC = -1;
        D_800A303C = 0;
        D_800A2F54 = 6;
        func_80021554();
        break;
    }
    d->step++;
}

extern void LoadTPage(void *pix, s32 tp, s32 abr, s16 x, s32 y, s32 w, s32 h);

void func_8003FCC8(void) {
    s16 i;
    s16 x;
    s32 y;
    u8 *pix;

    pix = func_8003E414(D_800A33E4, 3);
    x = 0x280;
    i = 0;
    y = 0x100;
    for (; i < 3; i++) {
        LoadTPage(pix, 0, 0, x, y, 0x100, 0x100);
        pix += 0x8000;
        x -= 0x40;
    }
}

typedef struct {
    u8 u0, v0;
    u16 clut;
    u8 u1, v1;
    u16 tpage;
    u8 u2, v2;
    u16 padA;
    u8 u3, v3;
    u16 padE;
    u8 u4, v4;
    u16 tpage2;
    u8 u5, v5;
    u16 tpage1;
    u16 clut2;
    u16 pad1A;
    u16 cluts[8];
} Unk8003FD70_Tex;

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
    Unk8003FD70_Tex *unk14;
    u16 *unk18;
    u16 *unk1C;
    u8 *unk20;
} Unk8003FD70;

extern u16 GetClut(s32 x, s32 y);
extern u16 GetTPage(s32 tp, s32 abr, s32 x, s32 y);

void func_8003FD70(void) {
    Unk8003FD70 *d = (Unk8003FD70 *)D_800A317C->vals;
    Unk8003FD70_Tex *e;
    u8 u, v;
    s16 i, j, k;
    s16 idx;

    e = d->unk14;
    v = 0;
    if (d->unk2 >= 3) {
        LoadTPage(d->unk20, 0, 0, d->unk8, d->unkA, 0x100, 0x100);
        d->unk20 += 0x8000;
    }
    u = 0;
    for (i = 0; i < 64; i++) {
        e->u5 = u;
        e->u4 = u;
        e->u0 = u;
        e->v5 = v;
        e->v4 = v;
        e->v0 = v;
        e->u1 = u + 0x1F;
        e->v1 = v;
        e->u2 = u;
        e->v2 = v + 0x1F;
        e->u3 = u + 0x1F;
        e->v3 = v + 0x1F;
        u += 0x20;
        if (u == 0) {
            v += 0x20;
        }
        idx = d->unk18[d->unk6];
        d->unkC = (idx & 1) * 160 + 0x2C0;
        d->unkE = (idx >> 1) + 0x100;
        e->clut = GetClut(d->unkC, d->unkE);
        e->clut2 = GetClut(d->unkC + 16, d->unkE);
        e->tpage = GetTPage(0, 0, d->unk8, d->unkA);
        e->tpage2 = GetTPage(0, 2, d->unk8, d->unkA);
        e->tpage1 = GetTPage(0, 1, d->unk8, d->unkA);
        e->u4 = e->u5 = e->u1;
        e->v4 = e->v5 = e->v1;
        for (j = 0, k = 0x20; k < 0xA0; k += 0x10) {
            e->cluts[j++] = GetClut(d->unkC + k, d->unkE);
        }
        e++;
        d->unk6++;
    }
    d->unk8 -= 0x40;
    if (d->unk8 < 0) {
        d->unk8 = 0x3C0;
        d->unkA = 0;
    }
    d->unk14 = e;
    d->unk2++;
    if (d->unk2 >= d->unk10) {
        D_800A317C->func = func_8003F9F8;
    }
}

typedef struct {
    u8 pad0[0xA];
    u16 unkA;
} Unk80040010_Hdr;

typedef struct {
    s16 pad0;
    s16 unk2;
    s16 pad4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    void *unk14;
    Unk80040010_Hdr *hdr;
    u16 *map;
    void *unk20;
} Unk80040010;

extern s16 D_800C38C8[];
extern void func_80040160(void);

void func_80040010(void *file) {
    Unk80040010 *data = (Unk80040010 *)D_800A317C->vals;
    s16 i;
    s16 j;

    data->map = func_8003E414(file, 0);
    data->hdr = func_8003E414(file, 1);
    data->unk12 = func_8003E42C(file, 0) >> 5;
    data->unk10 = func_8003E42C(file, 1) >> 7;
    data->unk20 = func_8003E414(file, 2);
    data->unk8 = 0x280;
    data->unkA = 0x100;
    data->unkC = 0x2C0;
    data->unkE = 0x100;
    data->unk2 = 0;
    data->unk6 = 0;
    data->unk14 = D_800A3154;
    D_800A317C->func = func_80040160;
    j = data->hdr->unkA << 4;
    for (i = 0; i < 16; i++) {
        if (data->map[j++] == 0xFFFF) {
            D_800C38C8[i] = 0x7000;
        } else {
            D_800C38C8[i] = 0;
        }
    }
}

void func_80040160(void) {
    Unk8003FD70 *d = (Unk8003FD70 *)D_800A317C->vals;
    RECT rect;
    s16 levels[8] = {0xC00, 0x900, 0x600, 0, -0x200, -0x400, -0x600, -0x800};
    s16 n, i, j;

    DrawSync(0);
    rect.w = 16;
    rect.h = 1;
    rect.y = d->unkE;
    n = 0;
    do {
        func_80023270(d->unk1C, 0, 0x20, 0x20, 0x20, 0);
        rect.x = d->unkC;
        d->unkC += 16;
        LoadImage(&rect, (u32 *)D_801FC0D8);
        func_80023400(d->unk1C);
        rect.x = d->unkC;
        d->unkC += 16;
        LoadImage(&rect, (u32 *)D_801FC0D8);
        j = 0;
        for (i = 0; i < 8; i++) {
            if (levels[j] < 0) {
                func_80023270(d->unk1C, -levels[j], 0xFF, 0xFF, 0xFF, 0);
            } else {
                func_80023270(d->unk1C, levels[j], 0x20, 0x20, 0x20, 0);
            }
            rect.x = d->unkC;
            d->unkC += 16;
            LoadImage(&rect, (u32 *)D_801FC0D8);
            j++;
        }
        if (d->unkC >= 0x400) {
            d->unkC = 0x2C0;
            rect.y = ++d->unkE;
        }
        d->unk1C += 16;
        if (++d->unk2 == d->unk12) {
            break;
        }
    } while (++n < 20);
    if (d->unk2 >= d->unk12) {
        d->unk2 = 0;
        SetFarColor(0x60, 0x60, 0x60);
        D_800A317C->func = func_8003FD70;
    }
}

typedef struct {
    SVECTOR pos;
    SVECTOR rot;
    SVECTOR unk10;
    VECTOR scale;
    s16 unk28;
    s16 unk2A;
    s16 unk2C;
    s16 unk2E;
    s16 unk30;
    s16 unk32;
    s16 unk34;
    s16 unk36;
} Unk800403C8;

extern Unk8007C268 D_8007C268[];
extern u16 D_80080B8C[];
extern void func_80040620();

void func_800403C8(void) {
    Unk800403C8 *d = (Unk800403C8 *)func_80021264(func_80040620, 2, 0x38)->data;

    d->pos.vx = 0;
    d->pos.vy = 0x56;
    d->pos.vz = 0;
    d->rot.vx = 0;
    d->rot.vy = 0;
    d->rot.vz = 0;
    d->unk10.vx = 0;
    d->unk10.vy = 0;
    d->unk10.vz = 0;
    d->scale.vx = 0x2000;
    d->scale.vy = 0x2000;
    d->scale.vz = 0x2000;
    d->unk30 = 0;
    d->unk32 = 0;
    d->unk34 = 0;
    if (D_800A307C == 0) {
        d->unk28 = 10;
    } else {
        d->unk28 = D_8007C268[D_800A307C - 1].unk0;
    }
    if (D_800A2F14 != 0) {
        d->unk2A = 21;
    } else {
        d->unk2A = D_8007C268[D_800A307C].unk0;
    }
    d->unk2C = 10;
    d->unk2E = 0;
    D_800A3194.vx = 0x800;
    D_800A3194.vy = 0x137C - D_80080B8C[d->unk2A] * 2;
    if (d->unk2A >= 10) {
        D_800A3194.vy = D_80080B8C[d->unk2A] * 2 - 0x800;
    } else {
        D_800A3194.vy = D_80080B8C[d->unk2A] * 2 + 0x800;
    }
    D_800A3194.vz = 0;
    D_800A34B4.vx = 0;
    D_800A34B4.vy = D_80080B8C[d->unk2A] * 2;
    D_800A34B4.vz = 0;
    func_80028E14((Unk8002A35C *)&D_800A34B4, (Unk8002A35C *)&D_800A3194, (Unk8002A35C *)&D_800A3544);
    D_800A3194.vx = 0;
    D_800A3194.vz = -7000;
    D_800A2A20 = 0x1800;
    d->unk36 = D_800A3544.vx;
    D_800A2FC4.vx = 0;
    D_800A2FC4.vy = 0;
    D_800A2FC4.vz = 0;
    D_800A2FC4.vy = 0;
    D_800A2FC4.vz = 0;
    func_80021BE4();
    D_800A2FC4.vy = -D_800A2FC4.vy;
    D_800A2FC4.vz = -D_800A2FC4.vz;
}

// NON_MATCHING: the last two instructions of the item loop: the original keeps andi a1,0xff in the jalr delay slot (ours folds it away since c is 0x40/0x80) and fills the move a0 into the load delay slot
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1_2", func_80040620);
#else
typedef struct {
    SVECTOR pos;
    SVECTOR rot;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    u8 pad16[2];
    VECTOR scale;
    s16 floor;
    s16 target;
    s16 timer;
    s16 unk2E;
    s16 state;
    s16 unk32;
    s16 unk34;
    s16 unk36;
} Unk80040620;

extern void (*D_80080C38[])(u8 *item, u8 c);
extern void (*D_80080BB8[])(u8 *item, u8 c);

void func_80040620(void) {
    Unk80040620 *obj = (Unk80040620 *)D_800A317C->vals;
    u8 *item = D_800A3304 + 8;
    u32 *mode;
    u32 *ot;
    u32 flags;
    u32 t;
    u32 c;
    VECTOR v;
    SVECTOR sv;

    if (D_800A3194.vz > -0x800) {
        obj->unk32 = func_800437C8(obj->unk32, 2, 1);
        D_800A3194.vx = D_800A3194.vz + 0x800;
    } else {
        obj->unk32 = func_800437C8(obj->unk32, 0x40, 2);
    }
    D_800A3194.vz += obj->unk32;
    if (D_800A3194.vz >= 0) {
        D_800A3194.vz = 0;
    }
    switch (obj->state) {
    case 0:
        if (D_800A3194.vz >= -0xBFF) {
            obj->state++;
        }
        break;
    case 1:
        obj->unk12 = func_800437C8(obj->unk12, 0x10, 2);
        obj->unk14 = func_800437C8(obj->unk14, 8, 1);
        D_800A2FC4.vy += obj->unk12;
        D_800A2FC4.vz += obj->unk14;
        if (D_800A2FC4.vz > 0x200) {
            D_800A2FC4.vz = 0x200;
        }
        if (D_800A2FC4.vy >= 0x378) {
            obj->state++;
        }
        break;
    case 2:
        obj->unk10 += obj->unk34;
        D_800A2FC4.vx = func_800296F8(0, obj->unk36, obj->unk10);
        if (obj->unk10 < 0xC20) {
            obj->unk34 = func_800437C8(obj->unk34, 0x40, 2);
        } else {
            obj->unk34 = func_800437C8(obj->unk34, 0, 2);
        }
        if (obj->unk10 >= 0x1000) {
            obj->unk10 = 0x1000;
        }
        obj->unk14 = func_800437C8(obj->unk14, -8, 1);
        D_800A2FC4.vz += obj->unk14;
        if (D_800A2FC4.vz < 0) {
            D_800A2FC4.vz = 0;
        }
        obj->unk12 = func_800437C8(obj->unk12, 1, 1);
        D_800A2FC4.vy += obj->unk12;
        if (D_800A2FC4.vy >= 0x400) {
            obj->state++;
        }
        break;
    case 3:
        obj->unk14 = func_800437C8(obj->unk14, -8, 1);
        D_800A2FC4.vz += obj->unk14;
        if (D_800A2FC4.vz < 0) {
            D_800A2FC4.vz = 0;
        }
        obj->rot.vy += obj->unk12;
        obj->unk12 = func_800437C8(obj->unk12, 0x10, 1);
        obj->unk10 += obj->unk34;
        D_800A2FC4.vx = func_800296F8(0, obj->unk36, obj->unk10);
        if (obj->unk10 < 0xC20) {
            obj->unk34 = func_800437C8(obj->unk34, 0x40, 2);
        } else {
            obj->unk34 = func_800437C8(obj->unk34, 0, 2);
        }
        if (obj->unk10 >= 0x1000) {
            obj->state++;
        }
        break;
    case 4:
        obj->rot.vy += obj->unk12;
        obj->unk12 = func_800437C8(obj->unk12, 0x10, 1);
        break;
    }
    D_800A2FC4.vy = -D_800A2FC4.vy;
    D_800A2FC4.vz = -D_800A2FC4.vz;
    func_80021BE4();
    D_800A2FC4.vy = -D_800A2FC4.vy;
    D_800A2FC4.vz = -D_800A2FC4.vz;
    PushMatrix();
    LoadAverageShort12(&obj->pos, &D_800A3194, 0x1000, -0x1000, &D_800A349C);
    ApplyMatrix(&D_801C0B64, &D_800A349C, &D_801C1EC4);
    RotMatrix(&obj->rot, &D_801FB868);
    ScaleMatrix(&D_801FB868, &obj->scale);
    MulMatrix2(&D_801C0B64, &D_801FB868);
    SetRotMatrix(&D_801FB868);
    func_80070C9C(&D_801FB868, &D_801C1EC4);
    SetTransMatrix(&D_801FB868);
    mode = D_800A3374;
    SetDrawMode(mode, 1, 1, GetTPage(0, 1, 0, 0), 0);
    ot = D_800A32E4 + 0x9FE;
    if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
        AddPrim(ot, mode);
    }
    mode += 3;
    D_800A3374 = mode;
    do {
        t = *(u16 *)(item + 0x10) / 44U;
        if ((u8)t == obj->floor) {
            if ((u8)t == obj->target && (obj->unk2E & 8)) {
                c = 0x80;
            } else {
                c = 0x40;
            }
            D_80080C38[*(u16 *)(item + 0x12) & 0x1F](item, (u8)c);
        } else {
            D_80080BB8[*(u16 *)(item + 0x12) & 0x1F](item, (u8)(t * 2));
        }
        flags = *(u16 *)(item + 0x12);
        item += 0x14;
    } while (!(flags & 0x80));
    PopMatrix();
    if (obj->timer != 0) {
        obj->timer--;
    }
    if (obj->timer == 0) {
        obj->timer = 10;
        if (obj->floor != obj->target) {
            if (obj->floor < obj->target) {
                obj->floor++;
            } else {
                obj->floor--;
            }
        }
    }
    if (obj->floor == obj->target) {
        obj->unk2E++;
    }
}
#endif

#ifndef NON_MATCHING
INCLUDE_RODATA("asm/dh1/nonmatchings/dh1_2", jtbl_8007ACA0);
#endif

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
    s32 xy1;
    s32 xy2;
} POLY_F3;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
    s32 xy1;
    s32 xy2;
    s32 xy3;
} POLY_F4;

extern s32 func_800711AC(s32 sxy0, s32 sxy1, s32 sxy2);

void func_80040C68(SVECTOR **v, s16 shade) {
    POLY_F4 *prim = D_800A3374;
    u32 *ot;

    D_800A326C = RotTransPers4(v[3], v[2], v[1], v[0], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &D_800A2EFC, &D_800A3394);
    D_800A326C = func_800293A4();
    if (D_800A326C >= 8) {
        if (func_800711AC(prim->xy0, prim->xy1, prim->xy3) <= 0) {
            shade >>= 1;
        }
        prim->r0 = shade;
        prim->g0 = shade;
        prim->b0 = shade;
        setlen(prim, 5);
        setcode(prim, 0x2A);
        ot = D_800A32E4 + D_800A326C;
        if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
            AddPrim(ot, prim);
        }
        prim++;
        D_800A3374 = prim;
    }
}

void func_80040D98(SVECTOR **v, u8 shade) {
    POLY_F3 *prim = D_800A3374;
    u32 *ot;

    if (RotNclip3(v[2], v[1], v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800A2EFC, &D_800A326C, &D_800A3394) > 0) {
        D_800A326C = func_800292FC();
        if (D_800A326C >= 8) {
            prim->r0 = shade;
            prim->g0 = shade;
            prim->b0 = shade;
            setlen(prim, 4);
            setcode(prim, 0x20);
            ot = D_800A32E4 + D_800A326C;
            if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                AddPrim(ot, prim);
            }
            prim++;
            D_800A3374 = prim;
        }
    }
}

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
    s32 xy1;
    s32 xy2;
    s32 xy3;
    u32 pad;
} LINE_F4;

void func_80040E94(SVECTOR **v, s16 shade) {
    LINE_F4 *prim = D_800A3374;
    u32 *ot;

    D_800A326C = RotTransPers4(v[3], v[2], v[1], v[0], &prim->xy0, &prim->xy1, &prim->xy2, &prim->xy3, &D_800A2EFC, &D_800A3394);
    D_800A326C = func_800293A4();
    if (D_800A326C >= 8) {
        if (func_800711AC(prim->xy0, prim->xy1, prim->xy2) > 0) {
            prim->r0 = 0;
            prim->g0 = 0x40 - shade;
            prim->b0 = shade;
        } else {
            prim->r0 = 0;
            prim->g0 = 0x20 - (shade >> 1);
            prim->b0 = shade >> 1;
        }
        setcode(prim, 0x4C);
        setlen(prim, 6);
        setSemiTrans(prim, 1);
        prim->pad = 0x55555555;
        ot = D_800A32E4 + D_800A326C;
        if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
            AddPrim(ot, prim);
        }
        prim++;
        D_800A3374 = prim;
    }
}

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
    s32 xy1;
    s32 xy2;
    u32 pad;
} LINE_F3;

void func_80040FF4(SVECTOR **v, u8 shade) {
    LINE_F3 *prim = D_800A3374;
    u32 *ot;

    if (RotNclip3(v[2], v[1], v[0], &prim->xy0, &prim->xy1, &prim->xy2, &D_800A2EFC, &D_800A326C, &D_800A3394) > 0) {
        D_800A326C = func_800292FC();
        if (D_800A326C >= 8) {
            s16 c = shade;
            prim->r0 = 0;
            prim->g0 = ~c;
            prim->b0 = c;
            setlen(prim, 5);
            setcode(prim, 0x48);
            prim->pad = 0x55555555;
            ot = D_800A32E4 + D_800A326C;
            if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                AddPrim(ot, prim);
            }
            prim++;
            D_800A3374 = prim;
        }
    }
}

typedef struct {
    char pad0[0x12];
    s16 unk12;
    char pad14[0x80];
    Unk80041178 sub;
} Unk80041104;

void func_80041104(Unk80041104 *p) {
    Unk80041178List *list = D_801F7D28->list;

    list->entries[list->count].id = D_800A317C->id;
    list->entries[list->count].obj = &p->sub;
    list->count++;
    p->sub.unk10 = 0;
    p->sub.unk12 = 0;
    p->sub.unk14 = 0;
    p->sub.unk2C = 0;
    p->sub.unk2E = 0;
    p->sub.unkA = -p->unk12;
}

void func_80041178(Unk80041178 *o) {
    Unk80041178List *list = D_801F7D28->list;

    list->entries[list->count].id = D_800A317C->id;
    list->entries[list->count].obj = o;
    list->count++;
    o->unk2A = 0;
    o->unk10 = 0;
    o->unk12 = 0;
    o->unk14 = 0;
    o->unk2C = 0;
    o->unkA = 0;
}

void func_8004121C(void);

void func_800411E4(void) {
    void *task = func_80021264(func_8004121C, 1, 0x144);
    Unk80041178List *list;

    D_801F7D28 = task;
    list = *(Unk80041178List **)((u8 *)task + 0x1C);
    list->count = 0;
}

// NON_MATCHING: registers rotated (list/table/i/j saved regs), the inner loop hoists list->count and a->y sign extensions, about 60 lines
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1_2", func_8004121C);
#else
void func_8004121C(void) {
    Unk80041178List *list = (Unk80041178List *)D_800A317C->vals;
    Unk80041178 *a;
    Unk80041178 *b;
    u32 dist;
    u32 ra;
    u32 rb;
    u32 d;
    s16 dx;
    u32 dz;
    s16 c;
    s16 i;
    s16 j;
    s16 ay;
    s16 atop;
    s32 ang;
    s16 t;

    if (list->count >= 2) {
        for (i = 0; i < list->count - 1; i++) {
            a = list->entries[i].obj;
            ay = (u16)a->y;
            atop = ay + (u16)a->unk1C;
            for (j = i + 1; j < list->count; j++) {
                b = list->entries[j].obj;
                if (atop < b->y) {
                    continue;
                }
                dist = func_8002A35C((Unk8002A35C *)a, (Unk8002A35C *)b);
                if (dist > 800) {
                    continue;
                }
                ang = func_80028B04((Unk8002A35C *)a, (Unk8002A35C *)b);
                t = ang + a->unkA;
                c = D_800854C0[t & 0x7FF];
                ra = c != 0 ? ((u32)a->unk18 << 12) / c : 0x200;
                c = D_800854C0[(t + 0x400) & 0x7FF];
                rb = c != 0 ? ((u32)a->unk20 << 12) / c : 0x200;
                if (rb < ra) {
                    ra = rb;
                    a->unk2E = ((t + 0x400) & 0x7FF) - 0x400;
                } else {
                    a->unk2E = (t & 0x7FF) - 0x400;
                }
                t = ang + b->unkA;
                c = D_800854C0[t & 0x7FF];
                rb = c != 0 ? ((u32)b->unk18 << 12) / c : 0x200;
                c = D_800854C0[(t + 0x400) & 0x7FF];
                d = c != 0 ? ((u32)b->unk20 << 12) / c : 0x200;
                if (d < rb) {
                    rb = d;
                    b->unk2E = ((t + 0x400) & 0x7FF) - 0x400;
                } else {
                    b->unk2E = (t & 0x7FF) - 0x400;
                }
                rb += ra;
                if (dist >= rb) {
                    continue;
                }
                if (ay >= b->y + b->unk1C) {
                    if (a->unk32 < b->y + b->unk1C) {
                        a->unk32 = b->y + b->unk1C;
                    }
                } else {
                    d = (rb - dist) >> 1;
                    dx = (D_800854C0[ang & 0xFFF] * d) >> 12;
                    dz = (D_800854C0[(ang + 0x400) & 0xFFF] * d) >> 12;
                    a->unk2C++;
                    a->unkA += a->unk2E;
                    a->unk10 -= dx;
                    a->unk14 += dz;
                    b->unk10 += dx;
                    b->unk14 -= dz;
                    b->unk2C++;
                    b->unkA += b->unk2E;
                }
            }
        }
    }
    list->count = 0;
}
#endif

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 r1, g1, b1, p1;
    s16 x1, y1;
} LINE_G2;

extern void SetLineG2(LINE_G2 *p);

void func_8004161C(SVECTOR *a, SVECTOR *b, s16 color) {
    LINE_G2 *line = D_800A3374;
    SVECTOR d;
    s16 dx;
    s16 dz;
    u32 *ot;

    dx = a->vx - D_800A3194.vx;
    dz = a->vz - D_800A3194.vz;
    if ((dx < 0 ? -dx : dx) > 0x3000 || (dz < 0 ? -dz : dz) > 0x3000) {
        return;
    }
    PushMatrix();
    D_800A349C.vx = a->vx - D_800A3194.vx;
    D_800A349C.vy = a->vy - D_800A3194.vy;
    D_800A349C.vz = a->vz - D_800A3194.vz;
    ApplyMatrix(&D_801C0B64, &D_800A349C, &D_801C1EC4);
    SetRotMatrix(&D_801C0B64);
    func_80070C9C(&D_801FB868, &D_801C1EC4);
    SetTransMatrix(&D_801FB868);
    RotTransPers((SVECTOR *)&D_800A2A10, (s32 *)&line->x0, &D_800A2EFC, &D_800A3394);
    d.vx = b->vx - a->vx;
    d.vy = b->vy - a->vy;
    d.vz = b->vz - a->vz;
    RotTransPers(&d, (s32 *)&line->x1, &D_800A2EFC, &D_800A3394);
    PopMatrix();
    SetLineG2(line);
    switch (color) {
    case 0:
        line->r0 = 0xFF;
        line->g0 = 0xFF;
        line->b0 = 0xFF;
        break;
    case 1:
        line->r0 = 0xFF;
        line->g0 = 0;
        line->b0 = 0;
        break;
    case 2:
        line->r0 = 0;
        line->g0 = 0xFF;
        line->b0 = 0;
        break;
    case 3:
        line->r0 = 0;
        line->g0 = 0;
        line->b0 = 0xFF;
        break;
    case 4:
        line->r0 = 0xFF;
        line->g0 = 0xFF;
        line->b0 = 0;
        break;
    case 5:
        line->r0 = 0;
        line->g0 = 0xFF;
        line->b0 = 0xFF;
        break;
    default:
        line->r0 = 0xFF;
        line->g0 = 0;
        line->b0 = 0xFF;
        break;
    }
    line->r1 = 0x40;
    line->g1 = 0x40;
    line->b1 = 0x40;
    ot = D_800A32E4 + 12;
    if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
        AddPrim(ot, line++);
    }
    D_800A3374 = line;
}

extern Unk800418DC *D_800A300C;
extern s16 D_800A32FC;
extern u16 D_80080A18[];
extern s32 *D_800A32B4;
extern s32 D_800A2FDC;

void func_800418DC(void *file) {
    s16 corners[8][2] = {
        { 64, 64 }, { -64, 64 }, { -64, -64 }, { 64, -64 },
        { 128, 128 }, { -128, 128 }, { -128, -128 }, { 128, -128 },
    };
    u8 *hdr;
    s16 dx, dy, dz;
    u32 i;

    hdr = func_8003E414(file, 2);
    D_800A300C = (Unk800418DC *)(hdr + 0x28);
    D_800A32FC = ((s16 *)hdr)[2];
    switch (D_800A307C) {
    case 6:
    case 17:
    case 23:
        dx = 0;
        dy = 0x600;
        dz = 0;
        break;
    case 4:
    case 10:
    case 14:
    case 20:
        dx = 0;
        dy = 0;
        dz = 0x200;
        break;
    default:
        dx = 0;
        dy = 0;
        dz = 0;
        break;
    }
    dy += D_80080A18[D_800A307C];
    for (i = 0; i < D_800A32FC; i++) {
        D_800A300C[i].x += dx;
        D_800A300C[i].y += dy;
        D_800A300C[i].z += dz;
    }
    for (i = 0; i < 0x400; i++) {
        D_800A32B4[i] += D_800A2FDC;
    }
}

void func_80041AB4(void) {
    s16 n = 0;
    char nl[2] = "\r\n";
    char pad[0x98];
    s16 *list;
    s16 gx, gz, k;
    s32 half = 0x200;
    s32 zr = 0x400;
    s32 xr = 0x400;
    Unk800418DC *e;
    s32 cx, cz, dx, dz;
    s32 ox, oz;

    list = (s16 *)D_800A2FDC;
    for (gz = 0; gz < 32; gz++) {
        for (gx = 0; gx < 32; gx++) {
            cz = (gz << 10) + half;
            cx = (gx << 10) + half;
            cx -= D_800A79F0.x << 9;
            cz -= D_800A79F0.z << 9;
            D_800A32B4[n++] = (s32)list;
            for (k = 0; k < D_800A32FC; k++) {
                e = &D_800A300C[k];
                dx = cx - e->x;
                dz = cz - e->z;
                ox = xr + e->w - ABS(dx);
                oz = zr + e->d - ABS(dz);
                if (ox > 0 && oz > 0) {
                    *list++ = k;
                }
            }
            *list++ = -1;
        }
    }
}

#ifndef NON_MATCHING
typedef struct {
    s32 x;
    s32 z;
} Unk800385F4_Pt;

extern s32 *D_800A32B4;
extern Unk800418DC *D_800A300C;
#endif
extern Grid D_800A79F0;

void func_80041C48(Unk800436E4_Probe *probe) {
    s32 len[4];
    s32 dist[4];
    Unk800385F4_Pt pt[4];
    Unk800385F4_Pt push[4];
    Unk800385F4_Pt *p;
    Unk800385F4_Pt *q;
    Unk800418DC *b;
    s16 *list;
    s32 dx, dz;
    s32 ox, oz;
    s32 a, c;
    s32 cw, sd, cd, sw;
    s32 ex, ez;
    s32 t;
    s32 gx, gz;
    s32 px, pz;
    s32 x0, z0, x1, z1;
    u32 cell;
    s16 top, bot, h;
    s16 best;
    s16 bi;
    s16 inside;
    s16 k;

    if (abs(probe->x) >= 0x4000 || abs(probe->z) >= 0x4000) {
        return;
    }
    gx = probe->x + (D_800A79F0.x << 9);
    gz = probe->z + (D_800A79F0.z << 9);
    gx /= 1024;
    gz /= 1024;
    cell = gx + gz * 32;
    if (cell >= 0x400) {
        return;
    }
    list = (s16 *)D_800A32B4[cell];
    top = probe->y + probe->unk1C;
    bot = probe->y;
    for (k = *list++; k != -1; k = *list++) {
        b = &D_800A300C[k];
        if (top < b->y) {
            continue;
        }
        h = b->y + b->h;
        if (b->angle == 0) {
            dx = probe->x - b->x;
            dz = probe->z - b->z;
            ox = probe->unk18 + b->w - abs(dx);
            oz = probe->unk20 + b->d - abs(dz);
            if (ox <= 0 || oz <= 0) {
                continue;
            }
            if (h <= bot) {
                if (probe->floor < h) {
                    probe->floor = h;
                }
                continue;
            }
            if (h - bot < 0x80) {
                if (probe->floor < h) {
                    probe->floor = h;
                }
                probe->unk12 = h - bot;
                continue;
            }
            if (oz < ox) {
                if (b->z >= probe->z) {
                    oz = -oz;
                }
                probe->unk14 += oz;
                probe->z += oz;
            } else {
                if (b->x >= probe->x) {
                    ox = -ox;
                }
                probe->unk10 += ox;
                probe->x += ox;
            }
            if (bot < b->y && top < h) {
                probe->unk12 = b->y - top;
            }
            probe->hit++;
            b->unk2C++;
        } else {
            a = D_800854C0[(b->angle + 0x400) & 0xFFF];
            cw = a * (b->w + 0xA0);
            c = D_800854C0[(b->angle + 0x800) & 0xFFF];
            sd = c * (b->d + 0xA0);
            cd = a * (b->d + 0xA0);
            sw = c * (b->w + 0xA0);
            dx = (cw + sd) >> 12;
            dz = (sw - cd) >> 12;
            pt[0].x = b->x - dx;
            pt[0].z = b->z - dz;
            pt[2].x = b->x + dx;
            pt[2].z = b->z + dz;
            dx = (cw - sd) >> 12;
            dz = (sw + cd) >> 12;
            pt[1].x = b->x - dx;
            pt[1].z = b->z - dz;
            pt[3].x = b->x + dx;
            pt[3].z = b->z + dz;
            bi = 0;
            best = 0x7FFF;
            inside = -1;
            px = probe->x;
            pz = probe->z;
            for (k = 0; k < 4; k++) {
                x0 = pt[k].x;
                z0 = pt[k].z;
                x1 = pt[(k + 1) % 4].x;
                z1 = pt[(k + 1) % 4].z;
                if ((z0 - pz) * (x1 - x0) >= (x0 - px) * (z1 - z0)) {
                    inside = 0;
                    break;
                }
                ex = abs(pt[k].x - pt[(k + 1) % 4].x);
                ez = abs(pt[k].z - pt[(k + 1) % 4].z);
                len[k] = (ex * ex + ez * ez) >> 9;
                t = ((pt[k].z - probe->z) * (pt[k].z - pt[(k + 1) % 4].z) - (pt[k].x - probe->x) * (pt[(k + 1) % 4].x - pt[k].x)) >> 9;
                push[k].x = t * (pt[(k + 1) % 4].x - pt[k].x) / len[k] + pt[k].x - probe->x;
                push[k].z = t * (pt[(k + 1) % 4].z - pt[k].z) / len[k] + pt[k].z - probe->z;
                dist[k] = SquareRoot0(push[k].x * push[k].x + push[k].z * push[k].z);
                if (dist[k] < best) {
                    best = dist[k];
                    bi = k;
                }
            }
            if (!inside) {
                continue;
            }
            if (h <= bot) {
                if (probe->floor < h) {
                    probe->floor = h;
                }
                continue;
            }
            if (h - bot < 0x80) {
                if (probe->floor < h) {
                    probe->floor = h;
                }
                probe->unk12 = h - bot;
                continue;
            }
            probe->x += push[bi].x;
            probe->z += push[bi].z;
            probe->unk10 += push[bi].x;
            probe->unk14 += push[bi].z;
            if (push[bi].x < 0) {
                probe->x--;
                probe->unk10--;
            } else {
                probe->x++;
                probe->unk10++;
            }
            if (push[bi].z < 0) {
                probe->z--;
                probe->unk14--;
            } else {
                probe->z++;
                probe->unk14++;
            }
            probe->hit++;
            if (bot < b->y && top < h) {
                probe->unk12 = b->y - top;
            }
        }
    }
}

extern short D_800A2F3C;
extern Obj *D_800A5E90[];

void func_80042538(Obj *o) {
    D_800A5E90[D_800A2F3C] = o;
    o->f2C = 0;
    o->f2A = 0;
    D_800A2F3C++;
}

extern s32 func_8002A3C4();

void func_80042570(Unk800436E4_Probe *probe) {
    s32 len[4];
    s32 dist[4];
    Unk800385F4_Pt pt[4];
    Unk800385F4_Pt push[4];
    Unk800418DC *b;
    s32 dx, dz;
    s32 ox, oz;
    s32 a, c;
    s32 cw, sd, cd, sw;
    s32 ex, ez;
    s32 t;
    s32 px, pz;
    s32 x0, z0, x1, z1;
    s16 best;
    s16 bi;
    s16 inside;
    s16 i;
    s16 top;
    s16 bot;
    s32 range;
    s16 k;

    switch (D_800A307C) {
    case 0:
        range = 0x800;
        break;
    case 3:
    case 8:
    case 13:
    case 18:
    case 22:
        range = 9999;
        break;
    default:
        range = 0x500;
        break;
    }
    if (D_800A2F3C == 0) {
        return;
    }
    if (abs(probe->x) >= 0x4000 || abs(probe->z) >= 0x4000) {
        return;
    }
    top = probe->y + probe->unk1C;
    bot = probe->y;
    for (i = 0; i < D_800A2F3C; i++) {
        b = (Unk800418DC *)D_800A5E90[i];
        if (top < b->y || func_8002A3C4(probe, b) > range) {
            continue;
        }
        if (!(b->angle & 0x7FF)) {
            dx = probe->x - b->x;
            dz = probe->z - b->z;
            ox = probe->unk18 + b->w - abs(dx);
            oz = probe->unk20 + b->d - abs(dz);
            if (ox <= 0 || oz <= 0) {
                continue;
            }
            if (b->y + b->h <= bot) {
                if (probe->floor < b->y + b->h) {
                    probe->floor = b->y + b->h;
                }
                continue;
            }
            if (oz < ox) {
                if (b->z >= probe->z) {
                    oz = -oz;
                }
                probe->unk14 += oz;
                probe->z += oz;
                b->unk14 -= oz;
            } else {
                if (b->x >= probe->x) {
                    ox = -ox;
                }
                probe->unk10 += ox;
                probe->x += ox;
                b->unk10 -= ox;
            }
        } else {
            a = D_800854C0[(b->angle + 0x400) & 0xFFF];
            cw = a * (b->w + 200);
            c = D_800854C0[(b->angle + 0x800) & 0xFFF];
            sd = c * (b->d + 200);
            cd = a * (b->d + 200);
            sw = c * (b->w + 200);
            dx = (cw + sd) >> 12;
            dz = (sw - cd) >> 12;
            pt[0].x = b->x - dx;
            pt[0].z = b->z - dz;
            pt[2].x = b->x + dx;
            pt[2].z = b->z + dz;
            dx = (cw - sd) >> 12;
            dz = (sw + cd) >> 12;
            pt[1].x = b->x - dx;
            pt[1].z = b->z - dz;
            pt[3].x = b->x + dx;
            pt[3].z = b->z + dz;
            bi = 0;
            best = 0x7FFF;
            inside = -1;
            px = probe->x;
            pz = probe->z;
            for (k = 0; k < 4; k++) {
                x0 = pt[k].x;
                z0 = pt[k].z;
                x1 = pt[(k + 1) % 4].x;
                z1 = pt[(k + 1) % 4].z;
                if ((z0 - pz) * (x1 - x0) >= (x0 - px) * (z1 - z0)) {
                    inside = 0;
                    break;
                }
                ex = abs(pt[k].x - pt[(k + 1) % 4].x);
                ez = abs(pt[k].z - pt[(k + 1) % 4].z);
                len[k] = (ex * ex + ez * ez) >> 9;
                t = ((pt[k].z - probe->z) * (pt[k].z - pt[(k + 1) % 4].z) - (pt[k].x - probe->x) * (pt[(k + 1) % 4].x - pt[k].x)) >> 9;
                push[k].x = t * (pt[(k + 1) % 4].x - pt[k].x) / len[k] + pt[k].x - probe->x;
                push[k].z = t * (pt[(k + 1) % 4].z - pt[k].z) / len[k] + pt[k].z - probe->z;
                dist[k] = SquareRoot0(push[k].x * push[k].x + push[k].z * push[k].z);
                if (dist[k] < best) {
                    best = dist[k];
                    bi = k;
                }
            }
            if (!inside) {
                continue;
            }
            if (b->y + b->h <= bot) {
                if (probe->floor < b->y + b->h) {
                    probe->floor = b->y + b->h;
                }
                continue;
            }
            probe->x += push[bi].x;
            probe->z += push[bi].z;
            probe->unk10 += push[bi].x;
            probe->unk14 += push[bi].z;
            b->unk10 -= push[bi].x;
            b->unk14 -= push[bi].z;
        }
        probe->hit++;
        if (probe->unk28 == 0) {
            b->unk2C++;
        }
        if (probe->unk34 != 0) {
            b->unk2C++;
            b->unk36 = probe->unk36;
            b->unk2A += probe->unk34;
        }
    }
}

// NON_MATCHING: the distance test's return 0 keeps its own block and the strict test's return 0 jumps to it; the original does the reverse, 6 lines
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1_2", func_80042DD0);
#else
extern s16 D_80080CB8[];
extern Grid D_800A79F0;

s16 func_80042DD0(Unk8002A35C *from, Unk8002A35C *to, s32 strict) {
    Unk800436E4_Probe probe;
    SVECTOR unused[3];
    GridCell *cell;
    Unk800584A4 *e;
    u32 dist;
    s32 steps;
    s16 dx, dy, dz;
    s16 i, f;
    s16 st;
    s16 gx, gz;
    s16 hi;

    st = strict;
    probe.unk18 = 200;
    probe.unk1C = 100;
    probe.unk20 = 200;
    probe.unkA = 0;
    probe.hit = 0;
    probe.unk28 = 1;
    probe.unk34 = 0;
    dx = from->x - to->x;
    dy = from->y - to->y;
    dz = from->z - to->z;
    dist = SquareRoot0(dx * dx + dz * dz);
    if (dist > 0x1800) {
        return 0;
    }
    steps = 1;
    if (dist > 1000) {
        steps = 3;
    }
    if (dist > 2400) {
        steps = 7;
    }
    if (dist > 5000) {
        steps = 15;
    }
    for (i = 0; i < steps; i++) {
        f = D_80080CB8[i];
        probe.x = from->x - ((dx * f) >> 12);
        probe.y = from->y - ((dy * f) >> 12) + 0x280;
        probe.z = from->z - ((dz * f) >> 12);
        probe.hit = 0;
        func_80041C48(&probe);
        if (probe.hit != 0) {
            return 0;
        }
        func_80042570(&probe);
        if (probe.hit != 0) {
            gx = (probe.x >> 9) + D_800A79F0.x;
            gz = (probe.z >> 9) + D_800A79F0.z;
            cell = D_800A79F0.cells + D_800A79F0.w * gz + gx;
            if (cell->unk4 != NULL) {
                e = &D_800A3564[cell->unkA];
                if (e->unk2A != 0) {
                    hi = e->unk28 >> 8;
                    if (st == 0 || hi >= 0x10) {
                        return 0;
                    }
                }
            }
        }
    }
    return -1;
}
#endif

extern void func_8004161C(SVECTOR *a, SVECTOR *b, s16 c);

void func_800430AC(Obj *obj, s16 arg1) {
    struct { s32 x; s32 z; } p[4];
    SVECTOR a;
    SVECTOR b;
    SVECTOR c;
    SVECTOR d;
    s16 ang;
    s32 w;
    s32 h;
    s16 cs;
    s16 sn;
    s32 cw;
    s32 sh;
    s32 ch;
    s32 sw;
    s32 dx;
    s32 dz;
    s16 i;

    ang = obj->fA;
    w = obj->f18;
    cs = D_800854C0[(ang + 0x400) & 0xFFF];
    cw = cs * w;
    sn = D_800854C0[(ang + 0x800) & 0xFFF];
    sh = sn * obj->f20;
    ch = cs * obj->f20;
    sw = sn * w;
    dx = (cw + sh) >> 12;
    p[0].x = obj->x - dx;
    dz = (sw - ch) >> 12;
    p[0].z = obj->z - dz;
    p[2].x = obj->x + dx;
    p[2].z = obj->z + dz;
    dx = (cw - sh) >> 12;
    p[1].x = obj->x - dx;
    dz = (sw + ch) >> 12;
    p[1].z = obj->z - dz;
    p[3].x = obj->x + dx;
    p[3].z = obj->z + dz;
    i = 0;
    do {
        a.vy = b.vy = obj->y;
        c.vy = d.vy = obj->y + obj->f1C;
        a.vx = c.vx = p[i].x;
        a.vz = c.vz = p[i].z;
        b.vx = d.vx = p[(i + 1) % 4].x;
        b.vz = d.vz = p[(i + 1) % 4].z;
        func_8004161C(&a, &b, arg1);
        func_8004161C(&a, &c, arg1);
        func_8004161C(&c, &d, arg1);
        i++;
    } while (i < 4);
}

// NON_MATCHING: the argument is not copied to s1 (the original keeps it live across a call), so one saved register less, about 23 lines
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1_2", func_80043308);
#else
extern u16 D_800A79F4;
extern u16 D_800A79F2;
void func_80043308(Unk8002A35C *pos) {
    s16 *list;
    s16 id;
    s32 x = pos->x + (D_800A79F2 << 9);
    s32 z = pos->z + (D_800A79F4 << 9);

    x /= 1024;
    z /= 1024;

    list = (s16 *)D_800A32B4[x + z * 32];
    while ((id = *list++) != -1) {
        func_800430AC((Obj *)&D_800A300C[id], 1);
    }
}
#endif

extern void SetRotMatrix(MATRIX *m);
extern void SetTransMatrix(MATRIX *m);
extern void func_800430AC(Obj *o, s16);
extern MATRIX D_801C0B64;

void func_800433F4(void) {
    SVECTOR unused;
    short i;

    if (D_800A2F3C != 0) {
        SetRotMatrix(&D_801C0B64);
        SetTransMatrix(&D_801C0B64);
        for (i = 0; i < D_800A2F3C; i++) {
            func_800430AC(D_800A5E90[i], 2);
        }
    }
}

typedef struct {
    s16 x, y, z;
    u8 pad6[4];
    s16 angle;
    u8 padC[0xC];
    s32 w;
    s32 h;
    s32 d;
    u8 pad24[0x14];
} Unk80043498_Box;

extern Unk80043CC4 *D_800A3084;
extern u8 D_800A2A34[];
extern u8 D_800A2A38[];
extern u8 D_800A2A3C[];
extern u8 D_800A2A4C[];
extern s16 func_80023E80(void *obj, s32 *a, s32 *b);
extern void func_800545BC(short x, short y, int value, int d, int a, u8 *b, u8 *c);

void func_80043498(s16 n, s16 side) {
    Unk80043498_Box box;
    SVECTOR from;
    s16 x[2] = {280, 40};
    u8 *col[2] = {D_800A2A3C, D_800A2A4C};
    s16 kind[2] = {1, 4};
    s32 tmp;
    s16 i;
    s16 k;

    box.x = from.vx = D_800A3084[n].x;
    box.y = 0x400;
    box.z = from.vz = D_800A3084[n].z;
    box.y = from.vy = func_80023E80(&box, &tmp, &tmp);
    box.w = 0x40 << side;
    box.h = 0x400;
    box.d = 0x40 << side;
    box.angle = 0;
    from.vy += 0x200;
    func_800430AC((Obj *)&box, kind[side]);
    func_800545BC(x[side], 0x40, n, 0x600, 0x200, col[side], D_800A2A34);
    if (side == 0) {
        for (i = 0; i < 4; i++) {
            k = D_800A3084[n].links[i];
            if (k != -1) {
                func_800545BC(x[side], i * 16 + 0x50, k, 0x600, 0x200, D_800A2A38, D_800A2A34);
                box.x = D_800A3084[k].x;
                box.y = 0x400;
                box.z = D_800A3084[k].z;
                box.y = func_80023E80(&box, &tmp, &tmp);
                box.angle = 0;
                func_800430AC((Obj *)&box, 2);
                box.y += 0x200;
                func_8004161C(&from, (SVECTOR *)&box, 0);
            }
        }
    }
}

int func_800436E4(SVECTOR *pos, s16 arg1) {
    Unk800436E4_Probe probe;

    probe.x = pos->vx;
    probe.y = pos->vy;
    probe.z = pos->vz;
    probe.unkA = 0;
    probe.unk18 = arg1;
    probe.unk1C = 0x400;
    probe.unk20 = arg1;
    probe.hit = 0;
    probe.unk34 = 0;
    func_80042570(&probe);
    if (probe.hit != 0) {
        return -1;
    }
    func_80041C48(&probe);
    return -(probe.hit != 0);
}

s16 func_80043770(s16 x, s16 z) {
    return D_800A340C[(x << 8) + z];
}

void func_8004379C(short id, SVECTOR *out) {
    Unk80043CC4 *node = &D_800A3084[id];

    out->vx = node->x;
    out->vy = 0;
    out->vz = node->z;
}

s32 func_800437C8(s32 value, s32 target, s32 step) {
    s32 d = value - target;

    if (d == 0) {
        return value;
    }
    if (d < 0) {
        if (-d < step) {
            return target;
        }
        return value + step;
    }
    if (d < step) {
        return target;
    }
    return value - step;
}

s16 func_80043814(s32 from, s32 to, s32 step) {
    s32 d = (from - to) << 20 >> 20;
    s32 r;

    if (ABS(d) <= (s16)step) {
        return to & 0xFFF;
    }
    if (d >= 0) {
        r = from - step;
    } else {
        r = from + step;
    }
    return r & 0xFFF;
}

s32 func_80043858(SVECTOR *p, SVECTOR *a, SVECTOR *b) {
    s32 dot;
    s32 len;

    dot = ((p->vz - b->vz) * (p->vz - a->vz) - (p->vx - b->vx) * (a->vx - p->vx) + 0x800) >> 12;
    len = ((p->vx - a->vx) * (p->vx - a->vx) + (p->vz - a->vz) * (p->vz - a->vz) + 0x800) >> 12;
    if (len == 0) {
        return 0;
    }
    if (len + 0x800 < dot) {
        return -1;
    }
    if (dot < -0x800) {
        return -1;
    }
    return (dot << 12) / len;
}

typedef struct {
    s16 x;
    s16 pad2;
    s16 z;
} Unk80043930;

s32 func_80043930(Unk80043930 *a, Unk80043930 *b, Unk80043930 *c) {
    s32 ax = a->x;
    s32 az = a->z;
    s32 cross = (az - c->z) * (b->x - ax) - (ax - c->x) * (b->z - az);

    if (cross < 0) {
        cross = -cross;
    }
    return SquareRoot0(cross);
}

extern s16 D_800A3464;
extern s16 D_800A7F98[];

s16 func_800439A4(s16 exclude) {
    s16 i = 0;
    s16 idx = func_8001E9DC(D_800A3464);
    s16 id;

    while (1) {
        id = D_800A7F98[idx];
        if (id != exclude && D_800A3084[id].unk16 == 2) {
            return id;
        }
        idx = (idx + 1) % D_800A3464;
        if (++i >= 51) {
            return D_800A7F98[0];
        }
    }
}

s32 func_80043A90(SVECTOR *a, SVECTOR *b) {
    s32 dx = (a->vx - b->vx) >> 4;
    s32 dy = (a->vy - b->vy) >> 4;
    s32 dz = (a->vz - b->vz) >> 4;

    return SquareRoot0(dx * dx + dy * dy + dz * dz) << 4;
}

s32 func_80043B0C(SVECTOR *v) {
    return SquareRoot0(v->vx * v->vx + v->vy * v->vy + v->vz * v->vz);
}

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

void func_8004379C(short id, SVECTOR *out);

s32 func_80043B6C(Unk8002A35C *out, Obj80047314 *obj) {
    SVECTOR b;
    SVECTOR a;
    s32 dist;

    func_8004379C(obj->unkD6, &a);
    func_8004379C(obj->unkD8, &b);
    out->x = func_800296F8(a.vx, b.vx, obj->unkD4);
    out->y = func_800296F8(a.vy, b.vy, obj->unkD4);
    out->z = func_800296F8(a.vz, b.vz, obj->unkD4);
    dist = func_8002A35C(out, (Unk8002A35C *)obj);
    out->x += func_800296F8(obj->unkDE, 0, dist * 2);
    out->z += func_800296F8(obj->unkE0, 0, dist * 2);
    return dist;
}

s16 func_80043C60(s16 exclude) {
    s16 idx;

    do {
        do {
            idx = func_8001E9DC(D_800A31DC);
        } while (idx == exclude);
    } while (D_800A3084[idx].unk16 == 3);
    return idx;
}

s16 func_80043CC4(s16 idx) {
    Unk80043CC4 *node;
    Unk80043CC4 *nodes;
    s16 tries = 0;
    s16 dir = func_8001E9DC(4);
    s16 next;

    nodes = D_800A3084;
    node = &D_800A3084[idx];
retry:
    next = node->links[dir];
    if (next != -1 && nodes[next].unk16 != 3) {
        return next;
    }
    dir = (dir + 1) & 3;
    if (++tries < 7) {
        goto retry;
    }
    return node->links[0];
}

short func_80043D68(short a, short b, short scale) {
    SVECTOR va;
    SVECTOR vb;
    int d;

    func_8004379C(a, &va);
    func_8004379C(b, &vb);
    d = func_80043A90(&vb, &va);
    return d != 0 ? (scale << 12) / d : 0x1000;
}

extern MATRIX *RotMatrix(SVECTOR *r, MATRIX *m);
extern VECTOR *ApplyMatrix(MATRIX *m, SVECTOR *v0, VECTOR *v1);
extern MATRIX D_801FB868;
extern MATRIX *func_80023C7C(SVECTOR *r, MATRIX *m);

void func_80043E14(SVECTOR *rot, SVECTOR *v, SVECTOR *base, SVECTOR *out) {
    VECTOR tmp;

    func_80023C7C(rot, &D_801FB868);
    ApplyMatrix(&D_801FB868, v, &tmp);
    out->vx = base->vx + tmp.vx;
    out->vy = base->vy + tmp.vy;
    out->vz = base->vz + tmp.vz;
}

// NON_MATCHING: register allocation, scheduling and block order
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1_2", func_80043EA8);
#else
extern void func_80044470(void);
extern void func_8004475C(void);
extern void func_80044B74(void);
extern void func_80049064(Unk80045164 *obj, s16 flag);
extern s32 D_801C08F8[];
extern void func_8004BFB8(void);
extern const s16 D_8007C550[];

void func_80043EA8(void) {
    Obj80047314 *obj = (Obj80047314 *)D_800A317C->vals;
    Unk8002A35C *target;
    u16 *info;
    s32 params[6];
    s16 tmp;
    s32 ang;
    s32 d;

    func_8003E384((Unk80045164 *)obj);
    func_8002A270((Unk8002A35C *)obj, 4);
    if (obj->unk158 == 0) {
        func_80024EF0((Anim *)obj->unk64);
    }
    func_8003146C((Unk8003146C *)obj);
    obj->unk2 = func_80023E80(obj, (s32 *)&tmp, (s32 *)&tmp);
    func_80031320((Unk80045164 *)obj);
    if (obj->unk158 == 0 && (s16)func_8004BF0C((Unk8002A35C *)obj) != 0) {
        if ((s16)func_8001E9DC(2) != 0) {
            tmp = 0x2A;
        } else {
            tmp = 0x2B;
        }
        func_80024DA8(obj->unk64, tmp, 0, 0x52, 8);
        D_800A317C->func = func_8004BFB8;
        obj->unk15E = 0;
        return;
    }
    info = (u16 *)D_800A353C[obj->unk66].p;
    func_80049064((Unk80045164 *)obj, 0);
    if (obj->unk158 != 0) {
        obj->unk158--;
        return;
    }
    if (D_801F7D50.unk0 == NULL) {
        goto lost;
    }
    target = (Unk8002A35C *)D_801F7D50.unk0->vals;
    if (obj->unk28 == 0x12) {
        target = (Unk8002A35C *)D_801C08F8[obj->unk128];
        if (target == NULL) {
            func_80024DA8(obj->unk64, D_8007C550[obj->unkF4], 0, 0x52, 8);
            D_800A317C->func = D_800A317C->saved;
            return;
        }
    }
    if (obj->unkF0 != 0) {
        obj->unkF0--;
    }
    ang = func_80028B04(target, (Unk8002A35C *)obj);
    if (info[10] < obj->unk70) {
        d = ((ang - (obj->unk12 + obj->unk104)) << 20) >> 20;
        if (d < 0) {
            d = -d;
        }
        if (d >= obj->unk10A || (s16)func_80042DD0(obj, target, -1) == 0 || obj->unk15C == 0) {
            goto lost;
        }
        if (D_800A304C != 0) {
            D_800A304C--;
        }
        if (D_800A304C == 0) {
            params[0] = (s16)func_8001E9DC(2) + 0x3B;
            params[1] = func_80050974((SVECTOR *)obj, 0x3FFF);
            params[2] = func_800508F0((SVECTOR *)obj) * 4;
            params[3] = (s16)func_8001E9DC(0x100) + 0x380;
            params[4] = 0;
            params[5] = 1;
            params[3] += D_801C1EF0.unk6;
            func_8004FB78(params);
            D_800A304C = (s16)func_8001E9DC(0x18);
        }
        switch (obj->unkF4) {
        case 1:
            D_800A317C->func = func_80044470;
            break;
        case 3:
            obj->unkF0 = 0;
            obj->unkEC = 2;
            D_800A317C->func = func_8004475C;
            break;
        case 4:
            obj->unkF0 = 0;
            obj->unkEC = 5;
            D_800A317C->func = func_8004475C;
            break;
        case 6:
            obj->unkF0 = 0;
            obj->unkEC = 9;
            D_800A317C->func = func_8004475C;
            break;
        case 2:
        case 5:
            D_800A317C->func = func_80044B74;
            break;
        }
    }
    if ((s16)func_80042DD0(obj, target, -1) != 0) {
        obj->unk12 = func_80043814(obj->unk12, ang, 0xA0);
        if (obj->unk54 != NULL) {
            obj->unk58 = func_800437C8(obj->unk58, 0xC0, 0x80);
            obj->unk54->unkE = -1;
        }
        return;
    }
    if (obj->unk54 != NULL) {
        obj->unk54->unkE = 0;
    }
    if (obj->unk28 == 8 || obj->unk28 == 0x12) {
        func_80024DA8(obj->unk64, D_8007C550[obj->unkF4], 0, 0x52, 8);
    } else {
        func_80024DA8(obj->unk64, D_8007C560[obj->unkF4], 0, 0x52, 3);
    }
    obj->unk15E = 0;
    D_800A317C->func = D_800A317C->saved;
    return;

lost:
    if (obj->unk28 == 8 || obj->unk28 == 0x12) {
        func_80024DA8(obj->unk64, D_8007C550[obj->unkF4], 0, 0x52, 8);
    } else {
        func_80024DA8(obj->unk64, D_8007C560[obj->unkF4], 0, 0x52, 8);
    }
    if (obj->unk54 != NULL) {
        obj->unk54->unkE = 0;
    }
    obj->unk15E = 0;
    D_800A317C->func = D_800A317C->saved;
}
#endif

#ifndef NON_MATCHING
INCLUDE_RODATA("asm/dh1/nonmatchings/dh1_2", jtbl_8007AD98);
#endif

extern void func_80031320(Unk80045164 *obj);
extern s32 func_8004BF0C(Unk8002A35C *pos);
extern void func_8004BFB8(void);
extern void func_80049064(Unk80045164 *obj, s16 flag);
extern s16 func_80042DD0();
extern s16 func_80048BD4(Unk80045164 *obj);
extern void func_80043EA8(void);
extern const s16 D_8007C550[];
extern const s16 D_8007C560[];
extern const s16 D_8007C580[];

void func_80044470(void) {
    Unk80045164 *obj = (Unk80045164 *)D_800A317C->vals;
    void *target;
    s16 tmp;

    func_8003E384(obj);
    func_8002A270(&obj->pos, 4);
    if (obj->unk158 == 0) {
        func_80024EF0(&obj->anim);
    }
    func_8003146C((Unk8003146C *)obj);
    obj->pos.y = func_80023E80(obj, &tmp, &tmp);
    func_80031320(obj);
    if (D_801F7D50.unk0 == NULL) {
        if (obj->unk28 == 8 || obj->unk28 == 0x12) {
            func_80024DA8(&obj->anim, D_8007C550[obj->unkF4], 0, 0x52, 8);
        } else {
            func_80024DA8(&obj->anim, D_8007C560[obj->unkF4], 0, 0x52, 8);
        }
        if (obj->unk54 != NULL) {
            obj->unk54->unkE = 0;
        }
        obj->unk15E = 0;
        D_800A317C->func = D_800A317C->saved;
        return;
    }
    target = D_801F7D50.unk0->vals;
    if (obj->unk158 == 0 && (s16)func_8004BF0C(&obj->pos) != 0) {
        if ((s16)func_8001E9DC(2) != 0) {
            tmp = 0x2A;
        } else {
            tmp = 0x2B;
        }
        func_80024DA8(&obj->anim, tmp, 0, 0x52, 8);
        D_800A317C->func = func_8004BFB8;
        return;
    }
    func_80049064(obj, 0);
    if (obj->unk158 != 0) {
        obj->unk158--;
        return;
    }
    obj->unkF0 = 0;
    obj->unkEE = func_80048BD4(obj);
    if (obj->unk28 == 0x12) {
        target = (void *)D_801C08F8[obj->unk128];
        if (target == NULL) {
            func_80024DA8(&obj->anim, D_8007C550[obj->unkF4], 0, 0x52, 8);
            D_800A317C->func = D_800A317C->saved;
            return;
        }
    }
    if (func_80042DD0(obj, target, -1) != 0) {
        func_80024DA8(&obj->anim, D_8007C580[obj->unkF4], 0, 0x28, 3);
        if (obj->unk54 != NULL) {
            obj->unk54->unkE = -1;
        }
        D_800A317C->func = func_80043EA8;
        return;
    }
    if (obj->unk28 == 8 || obj->unk28 == 0x12) {
        func_80024DA8(&obj->anim, D_8007C550[obj->unkF4], 0, 0x52, 8);
    } else {
        func_80024DA8(&obj->anim, D_8007C560[obj->unkF4], 0, 0x52, 8);
    }
    if (obj->unk54 != NULL) {
        obj->unk54->unkE = 0;
    }
    obj->unk15E = 0;
    D_800A317C->func = D_800A317C->saved;
}

extern const s16 D_8007C550[];
extern const s16 D_8007C580[];
extern s16 func_80048BD4();
extern void func_80043EA8(void);
extern void func_8004BFB8(void);
extern s32 func_8004BF0C(Unk8002A35C *pos);
extern s16 func_80042DD0();
extern void func_80049064(Unk80045164 *obj, s16 flag);

void func_8004475C(void) {
    Unk80045164 *obj = (Unk80045164 *)D_800A317C->vals;
    Unk8002A35C *target;
    u16 *anim;
    s16 speed;
    s16 tmp;
    s16 id;

    func_8003E384(obj);
    func_8002A270(&obj->pos, 4);
    if (obj->unk158 == 0) {
        func_80024EF0(&obj->anim);
    }
    func_8003146C((Unk8003146C *)obj);
    obj->pos.y = func_80023E80(obj, &tmp, &tmp);
    func_80031320(obj);
    if (D_801F7D50.unk0 == NULL) {
        if (obj->unk28 == 8 || obj->unk28 == 0x12) {
            func_80024DA8(&obj->anim, D_8007C550[obj->unkF4], 0, 0x52, 8);
        } else {
            func_80024DA8(&obj->anim, D_8007C560[obj->unkF4], 0, 0x52, 8);
        }
        if (obj->unk54 != NULL) {
            obj->unk54->unkE = 0;
        }
        obj->unk15E = 0;
        D_800A317C->func = D_800A317C->saved;
        return;
    }
    target = (Unk8002A35C *)D_801F7D50.unk0->vals;
    if (obj->unk158 == 0 && (s16)func_8004BF0C(&obj->pos) != 0) {
        if ((s16)func_8001E9DC(2) != 0) {
            tmp = 0x2A;
        } else {
            tmp = 0x2B;
        }
        func_80024DA8(&obj->anim, tmp, 0, 0x52, 8);
        D_800A317C->func = func_8004BFB8;
        return;
    }
    anim = (u16 *)D_800A353C[obj->anim.id].p;
    func_80049064(obj, 0);
    if (obj->unk158 != 0) {
        obj->unk158--;
        return;
    }
    obj->unkEE = func_80048BD4(obj);
    if (obj->unkEE != 0) {
        if (obj->unk28 == 0x12) {
            target = (Unk8002A35C *)D_801C08F8[obj->unk128];
            if (target == NULL) {
                func_80024DA8(&obj->anim, D_8007C550[obj->unkF4], 0, 0x52, 8);
                D_800A317C->func = D_800A317C->saved;
                return;
            }
        }
        obj->model.rot.vy = func_80043814(obj->model.rot.vy, (s16)func_80028B04(target, &obj->pos), 0xA0);
        if (obj->unkEC != 0) {
            func_80024DA8(&obj->anim, D_8007C580[obj->unkF4], anim[10] - 600, 0x28, 0);
            if (obj->unk54 != NULL) {
                obj->unk54->unkE = -1;
            }
            obj->unkEC--;
            return;
        }
        if (obj->unkF4 == 4) {
            speed = 0x3C;
        } else if (obj->unkF4 == 3) {
            speed = 0x50;
        } else {
            speed = 0x50;
        }
        if ((s16)func_80042DD0(obj, target, -1) != 0) {
            func_80024DA8(&obj->anim, D_8007C580[obj->unkF4], 0, speed, 4);
            if (obj->unk54 != NULL) {
                obj->unk54->unkE = -1;
            }
            D_800A317C->func = func_80043EA8;
            return;
        }
        if (obj->unk28 == 8 || obj->unk28 == 0x12) {
            func_80024DA8(&obj->anim, D_8007C550[obj->unkF4], 0, 0x52, 8);
        } else {
            func_80024DA8(&obj->anim, D_8007C560[obj->unkF4], 0, 0x52, 8);
        }
        if (obj->unk54 != NULL) {
            obj->unk54->unkE = 0;
        }
        D_800A317C->func = D_800A317C->saved;
        return;
    }
    if (obj->unkF0 != 0) {
        obj->unkF0--;
    }
    if (obj->unk54 != NULL) {
        obj->unk54->unkE = -1;
    }
}

extern void func_80031320(Unk80045164 *obj);
extern s32 func_8004BF0C(Unk8002A35C *pos);
extern void func_8004BFB8(void);
extern void func_80049064(Unk80045164 *obj, s16 flag);
extern s16 func_80042DD0();
extern s16 func_80048BD4(Unk80045164 *obj);
extern void func_80043EA8(void);
extern const s16 D_8007C550[];
extern const s16 D_8007C560[];
extern const s16 D_8007C580[];

void func_80044B74(void) {
    Unk80045164 *obj = (Unk80045164 *)D_800A317C->vals;
    void *target;
    s16 tmp;

    func_8003E384(obj);
    func_8002A270(&obj->pos, 4);
    if (obj->unk158 == 0) {
        func_80024EF0(&obj->anim);
    }
    func_8003146C((Unk8003146C *)obj);
    obj->pos.y = func_80023E80(obj, &tmp, &tmp);
    func_80031320(obj);
    if (D_801F7D50.unk0 == NULL) {
        if (obj->unk28 == 8 || obj->unk28 == 0x12) {
            func_80024DA8(&obj->anim, D_8007C550[obj->unkF4], 0, 0x52, 8);
        } else {
            func_80024DA8(&obj->anim, D_8007C560[obj->unkF4], 0, 0x52, 8);
        }
        if (obj->unk54 != NULL) {
            obj->unk54->unkE = 0;
        }
        obj->unk15E = 0;
        D_800A317C->func = D_800A317C->saved;
        return;
    }
    target = D_801F7D50.unk0->vals;
    if (obj->unk158 == 0 && (s16)func_8004BF0C(&obj->pos) != 0) {
        if ((s16)func_8001E9DC(2) != 0) {
            tmp = 0x2A;
        } else {
            tmp = 0x2B;
        }
        func_80024DA8(&obj->anim, tmp, 0, 0x52, 8);
        D_800A317C->func = func_8004BFB8;
        return;
    }
    func_80049064(obj, 0);
    if (obj->unk158 != 0) {
        obj->unk158--;
        return;
    }
    obj->unkF0 = 0;
    obj->unkEE = func_80048BD4(obj);
    if (obj->unk28 == 0x12) {
        target = (void *)D_801C08F8[obj->unk128];
        if (target == NULL) {
            func_80024DA8(&obj->anim, D_8007C550[obj->unkF4], 0, 0x52, 8);
            D_800A317C->func = D_800A317C->saved;
            return;
        }
    }
    if (func_80042DD0(obj, target, -1) != 0) {
        func_80024DA8(&obj->anim, D_8007C580[obj->unkF4], 0, 0xA0, 3);
        if (obj->unk54 != NULL) {
            obj->unk54->unkE = -1;
        }
        D_800A317C->func = func_80043EA8;
        return;
    }
    if (obj->unk28 == 8 || obj->unk28 == 0x12) {
        func_80024DA8(&obj->anim, D_8007C550[obj->unkF4], 0, 0x52, 8);
    } else {
        func_80024DA8(&obj->anim, D_8007C560[obj->unkF4], 0, 0x52, 8);
    }
    if (obj->unk54 != NULL) {
        obj->unk54->unkE = 0;
    }
    D_800A317C->func = D_800A317C->saved;
}

extern void func_80031320(Unk80045164 *obj);
extern s32 func_8004BF0C(Unk8002A35C *pos);
extern void func_8004BFB8(void);
extern void func_80049064(Unk80045164 *obj, s16 flag);
extern s16 func_80042DD0();
extern s16 func_80048BD4(Unk80045164 *obj);
extern void func_80043EA8(void);
extern const s16 D_8007C550[];
extern const s16 D_8007C560[];
extern const s16 D_8007C580[];
extern void func_8002A40C(void);

void func_80044E9C(void) {
    Unk80045164 *obj = (Unk80045164 *)D_800A317C->vals;
    Unk8002A35C *target;
    Unk8003BA6C_Task *task;
    Unk80045164_54 *sub;
    s32 unused;
    s16 tmp;
    s16 anim;
    s16 speed;

    func_8003E384(obj);
    func_8002A270(&obj->pos, 4);
    func_8003146C((Unk8003146C *)obj);
    obj->pos.y = func_80023E80(obj, &tmp, &tmp);
    func_80031320(obj);
    if (D_801F7D50.unk0 == NULL) {
        if (obj->unk28 == 8 || obj->unk28 == 0x12) {
            func_80024DA8(&obj->anim, D_8007C550[obj->unkF4], 0, 0x52, 8);
        } else {
            func_80024DA8(&obj->anim, D_8007C560[obj->unkF4], 0, 0x52, 8);
        }
        if (obj->unk54 != NULL) {
            obj->unk54->unkE = 0;
        }
        obj->unk15E = 0;
        D_800A317C->func = D_800A317C->saved;
        return;
    }
    target = (Unk8002A35C *)D_801F7D50.unk0->vals;
    if (obj->unk158 == 0 && (s16)func_8004BF0C(&obj->pos) != 0) {
        if ((s16)func_8001E9DC(2) == 0) {
            tmp = 0x2B;
        } else {
            tmp = 0x2A;
        }
        func_80024DA8(&obj->anim, tmp, 0, 0x52, 8);
        D_800A317C->func = func_8004BFB8;
        obj->unk15E = 0;
        return;
    }
    obj->unkE4 = 0;
    obj->unkEE = 0;
    anim = D_8007C580[obj->unkF4];
    switch (obj->unkF4) {
    case 3:
        speed = 0xF6;
        break;
    case 2:
    case 4:
    case 5:
    case 6:
        speed = 0x19A;
        break;
    case 1:
    default:
        speed = 0x52;
        break;
    }
    func_80024DA8(&obj->anim, anim, 0, speed, obj->unk110);
    if (obj->unk28 == 0x12) {
        D_800A317C->func = func_80043EA8;
        obj->unk54 = NULL;
        return;
    }
    if (D_801C1EF0.unk0 != 0 && (task = func_80021264(func_8002A40C, 1, 0x20)) != NULL) {
        sub = (Unk80045164_54 *)task->data;
        obj->unk54 = sub;
        sub->unk0 = obj;
        sub->unk4 = target;
        sub->unkC = 0;
        sub->unk1C = 1;
        sub->unkE = -1;
        obj->unk5E = func_8001E9DC(0x40) - 0x20;
        obj->unk60 = func_8001E9DC(0x80) + 0x40;
        obj->unk5A = 0;
        obj->unk5C = 0;
        obj->unk58 = 0x1000;
    } else {
        obj->unk54 = NULL;
    }
    D_800A317C->func = func_80043EA8;
}

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1_2", D_8007ADC8);

extern void func_8003E384(Unk80045164 *obj);
extern void func_80031320(Unk80045164 *obj);
extern s16 func_80023E80(void *obj, s32 *a, s32 *b);
extern s32 func_8004BF0C(Unk8002A35C *pos);
extern void func_8004525C(void);
extern void func_8004BFB8(void);

void func_80045164(void) {
    Unk80045164 *obj = (Unk80045164 *)D_800A317C->vals;
    s16 tmp;

    func_8003E384(obj);
    func_8002A270(&obj->pos, 4);
    func_8003146C((Unk8003146C *)obj);
    obj->pos.y = func_80023E80(obj, &tmp, &tmp);
    func_80031320(obj);
    obj->unkEC = func_8001E9DC(4) + 1;
    obj->unkEE = 0;
    D_800A317C->func = func_8004525C;
    if (obj->unk158 == 0 && (s16)func_8004BF0C(&obj->pos) != 0) {
        if ((s16)func_8001E9DC(2) != 0) {
            tmp = 0x2A;
        } else {
            tmp = 0x2B;
        }
        func_80024DA8(&obj->anim, tmp, 0, 0x52, 8);
        D_800A317C->func = func_8004BFB8;
    }
}

extern void func_80049064(Unk80045164 *obj, s16 flag);
extern s16 func_80042DD0();
extern s16 func_80043814(s32 from, s32 to, s32 step);
extern void func_80045478(void);

void func_8004525C(void) {
    Unk80045164 *obj = (Unk80045164 *)D_800A317C->vals;
    Unk8002A35C *target;
    u16 *anim;
    s16 angle;
    s16 tmp;

    func_8003E384(obj);
    func_8002A270(&obj->pos, 4);
    if (obj->unk158 == 0) {
        func_80024EF0(&obj->anim);
    }
    func_8003146C((Unk8003146C *)obj);
    obj->pos.y = func_80023E80(obj, &tmp, &tmp);
    func_80031320(obj);
    if (obj->unk124 == NULL) {
        D_800A317C->func = D_800A317C->saved;
        return;
    }
    target = (Unk8002A35C *)obj->unk124->vals;
    if (obj->unk158 == 0 && (s16)func_8004BF0C(&obj->pos) != 0) {
        if ((s16)func_8001E9DC(2) != 0) {
            tmp = 0x2A;
        } else {
            tmp = 0x2B;
        }
        func_80024DA8(&obj->anim, tmp, 0, 0x52, 8);
        D_800A317C->func = func_8004BFB8;
        return;
    }
    anim = (u16 *)D_800A353C[obj->anim.id].p;
    func_80049064(obj, 0);
    if (obj->unk158 != 0) {
        obj->unk158--;
        return;
    }
    if (obj->unkF0 != 0) {
        obj->unkF0--;
    }
    angle = func_80028B04(target, &obj->pos) - 0x400;
    obj->model.unk12 = angle & 0xFFF;
    if (obj->model.rot.vy == obj->model.unk12 && obj->anim.time >= anim[11]) {
        if (func_80042DD0(obj, target, -1) == 0) {
            func_80024DA8(&obj->anim, 0xF, 0, 0xA4, 3);
            D_800A317C->func = D_800A317C->saved;
        } else {
            D_800A317C->func = func_80045478;
        }
        return;
    }
    obj->model.rot.vy = func_80043814(obj->model.rot.vy, angle, 0xA0);
}

void func_80045478(void) {
    Unk80045164 *obj = (Unk80045164 *)D_800A317C->vals;
    s32 params[6];
    s16 tmp;

    func_8003E384(obj);
    obj->model.rot.vy = func_80043814(obj->model.rot.vy, obj->model.unk12, 0xA0);
    func_8002A270(&obj->pos, 4);
    if (obj->unk158 == 0) {
        func_80024EF0(&obj->anim);
    }
    func_8003146C((Unk8003146C *)obj);
    obj->pos.y = func_80023E80(obj, &tmp, &tmp);
    func_80031320(obj);
    if (obj->unk158 == 0 && (s16)func_8004BF0C(&obj->pos) != 0) {
        if ((s16)func_8001E9DC(2) != 0) {
            tmp = 0x2A;
        } else {
            tmp = 0x2B;
        }
        func_80024DA8(&obj->anim, tmp, 0, 0x52, 8);
        D_800A317C->func = func_8004BFB8;
        return;
    }
    func_80049064(obj, 0);
    if (obj->unk158 != 0) {
        obj->unk158--;
        return;
    }
    obj->unkF0 = 2;
    obj->unkEE = -1;
    obj->unk156 = -1;
    func_80056ADC((SVECTOR *)obj, 0x800);
    obj->model.rot.vy += 0x400;
    func_800369FC(obj, 1, 0, 0, 0);
    obj->model.rot.vy -= 0x400;
    params[0] = 6;
    params[1] = func_80050974((SVECTOR *)obj, 0x3FFF);
    params[2] = func_800508F0((SVECTOR *)obj) * 4;
    params[3] = 0x400;
    params[4] = 0;
    params[5] = 0;
    func_8004FB78(params);
    func_80024DA8(&obj->anim, 0xF, 0, 0xA4, 3);
    D_800A317C->func = D_800A317C->saved;
}

void func_80046030(void);
typedef struct {
    s16 v[8];
} Unk8004566C_Ranges;

extern Unk8004566C_Ranges D_8007ADC8;
extern void func_80044E9C(void);
extern void func_80065110(void);
extern void func_8004667C(void);
extern void func_80046ED4(void);
extern void func_80047F7C(void);
extern s16 D_800A61B0[];

typedef struct {
    s16 unk0;
    u8 pad2[0x10];
    s16 count;
    u8 path[0x20];
} Unk8004566C_Route;

void func_8004566C(void) {
    Obj80047314 *obj = (Obj80047314 *)D_800A317C->vals;
    Unk8002A35C *player;
    Unk8002A35C pos;
    VECTOR unused;
    SVECTOR d;
    Unk8004566C_Ranges ranges = D_8007ADC8;
    Unk8004566C_Route *route;
    s32 diff;
    s16 tmp;
    s16 dist;
    s16 a;

    func_8003E384((Unk80045164 *)obj);
    func_8002A270((Unk8002A35C *)obj, 4);
    route = (Unk8004566C_Route *)&obj->unk114;
    if (D_801F7D50.unk0 == NULL) {
        func_80031200((Unk80031200 *)obj);
        func_8003146C((Unk8003146C *)obj);
        obj->unk2 = func_80023E80(obj, (s32 *)&tmp, (s32 *)&tmp);
        func_80031320((Unk80045164 *)obj);
        obj->unkE4 = 0;
        obj->unkEA = func_8001E9DC(20) + 40;
        switch (obj->unk28) {
        case 7:
        case 11:
            D_800A317C->func = func_80046030;
            break;
        case 8:
            D_800A317C->func = func_80046ED4;
            break;
        case 2:
            D_800A317C->func = func_80047F7C;
            break;
        case 9:
            obj->unkE6 = func_8001E9DC(4) + (s16)(obj->unkE6 - 2);
            if (obj->unkE6 < 0) {
                obj->unkE6 += route->count;
            }
            if (obj->unkE6 >= route->count) {
                obj->unkE6 -= route->count;
            }
            obj->unkDC = route->path[obj->unkE6];
            obj->unkD4 = 0;
            obj->unkD6 = func_80039458((Unk80045164 *)obj);
            obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
            obj->unkDA = 0;
            D_800A317C->func = func_8004667C;
            break;
        case 10:
            D_800A317C->func = func_80065110;
            break;
        }
        return;
    }
    player = (Unk8002A35C *)D_801F7D50.unk0->vals;
    if (obj->unkE4 != 0) {
        d.vx = obj->unk0 - player->x;
        d.vy = obj->unk2 - player->y;
        d.vz = obj->unk4 - player->z;
        dist = func_80043B0C(&d);
        if (dist < ranges.v[obj->unkF4]) {
            obj->unkDA = 0;
            func_80031200((Unk80031200 *)obj);
            func_8003146C((Unk8003146C *)obj);
            obj->unk2 = func_80023E80(obj, (s32 *)&tmp, (s32 *)&tmp);
            func_80031320((Unk80045164 *)obj);
            D_800A317C->saved = D_800A317C->func;
            D_800A317C->func = func_80044E9C;
            return;
        }
        pos.x = player->x + (d.vx << 11) / dist;
        pos.y = player->y + (d.vy << 11) / dist;
        pos.z = player->z + (d.vz << 11) / dist;
    } else {
        dist = func_80043B6C(&pos, obj);
    }
    a = func_80028B04(&pos, (Unk8002A35C *)obj) & 0xFFF;
    obj->unk22 = a;
    obj->unk12 = func_80043814(obj->unk12, a, 0x80) & 0xFFF;
    func_80045EF4((Unk80045EF4 *)obj, dist);
    if (obj->unkEA != 0) {
        obj->unkEA--;
    }
    if ((dist > 0x600 && obj->unkEA == 0) || (obj->unkDA > 90 && obj->unkEA == 0)) {
        obj->unkEA = func_8001E9DC(20) + 40;
        obj->unkD4 = 0;
        obj->unkDA = 0;
        obj->unkDC = func_80039458((Unk80045164 *)player);
        obj->unkD6 = func_80039458((Unk80045164 *)obj);
        obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
    }
    if (obj->unkD4 >= 0x1000 && obj->unkE4 == 0) {
        if (dist > 0x140) {
            obj->unkD4 = 0x1000;
            obj->unkDA++;
        } else {
            obj->unkD4 = 0;
            obj->unkDC = func_80039458((Unk80045164 *)player);
            obj->unkD6 = obj->unkD8;
            obj->unkD8 = func_80043770(obj->unkD8, obj->unkDC);
        }
    }
    if (--obj->unkE2 < 0) {
        obj->unkE2 = func_8001E9DC(10) + 10;
        a = func_80028B04(player, (Unk8002A35C *)obj) - (obj->unk12 + obj->unk104);
        diff = (a << 20) >> 20;
        if (obj->unk10A > ABS(diff) && (s16)func_80042DD0(obj, player, 0) != 0) {
            obj->unkE4 = -1;
        } else {
            obj->unkEA = func_8001E9DC(20) + 40;
            switch (obj->unk28) {
            case 7:
            case 11:
                D_800A317C->func = func_80046030;
                break;
            case 8:
                D_800A317C->func = func_80046ED4;
                break;
            case 2:
                D_800A317C->func = func_80047F7C;
                break;
            case 9:
                obj->unkE6 = func_8001E9DC(4) + (s16)(obj->unkE6 - 2);
                if (obj->unkE6 < 0) {
                    obj->unkE6 += route->count;
                }
                if (obj->unkE6 >= route->count) {
                    obj->unkE6 -= route->count;
                }
                obj->unkDC = route->path[obj->unkE6];
                obj->unkD4 = 0;
                obj->unkD6 = func_80039458((Unk80045164 *)obj);
                obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
                obj->unkDA = 0;
                D_800A317C->func = func_8004667C;
                break;
            case 10:
                D_800A317C->func = func_80065110;
                break;
            }
        }
    }
    func_80031200((Unk80031200 *)obj);
    func_8003146C((Unk8003146C *)obj);
    obj->unk2 = func_80023E80(obj, (s32 *)&tmp, (s32 *)&tmp);
    func_80031320((Unk80045164 *)obj);
    if (obj->unk158 == 0 && (s16)func_8004BF0C((Unk8002A35C *)obj) != 0) {
        if ((s16)func_8001E9DC(2) != 0) {
            tmp = 0x2A;
        } else {
            tmp = 0x2B;
        }
        func_80024DA8(obj->unk64, tmp, 0, 0x52, 8);
        D_800A317C->saved = D_800A317C->func;
        D_800A317C->func = func_8004BFB8;
        return;
    }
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
            if (D_800A7A20[obj->unkCA].id == D_800A336C) {
                func_80049820(5000);
            } else {
                func_80049820(5);
            }
            D_800A61B0[2] = -1;
            D_800A317C->func = func_80039858;
        }
        obj->unkBE = 0;
    }
}

extern void func_80039518(Unk80045EF4 *obj);
extern s16 func_80024EF0(Anim *anim);

s16 func_80045EF4(Unk80045EF4 *obj, s32 speed) {
    s16 step;

    if (obj->unk12 == obj->unk22) {
        obj->anim.unk6 = 0xA4;
        obj->unk4C = 0;
        obj->unk4E = 0;
        obj->unk50 = func_80031C58(&obj->anim);
        func_80039518(obj);
        obj->pos.x += obj->unk3C;
        obj->pos.y += obj->unk40;
        obj->pos.z += obj->unk44;
        obj->prev.x = obj->pos.x;
        obj->prev.y = obj->pos.y;
        obj->prev.z = obj->pos.z;
        func_80024EF0(&obj->anim);
        step = func_800296F8(obj->anim.unk6 * 4, 1, (s16)((speed << 12) / 0x600));
        if (step < 0) {
            step = 0;
        }
        obj->unkD4 += step;
    } else {
        step = 0;
    }
    return step;
}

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

extern s32 func_800493D0();
extern void func_800492F8(SVECTOR *pos);
extern void func_8004566C(void);
extern void func_800483C8(void);
extern void func_80049744(Obj80047314 *obj);
extern s16 func_80056B8C(Unk8002A35C *from, s16 range);
extern s16 D_800A61B0[];

void func_80046030(void) {
    Obj80047314 *obj = (Obj80047314 *)D_800A317C->vals;
    Unk80056ADC *path = D_801F7D70->unk1C;
    Unk80043CC4 *node;
    SVECTOR *p;
    Unk8002A35C pos;
    SVECTOR from;
    SVECTOR to;
    SVECTOR unused;
    Unk8004566C_Route *route;
    s16 tmp;
    s32 step;
    s16 a;
    s16 x;
    s16 z;
    s32 dist;

    func_8003E384((Unk80045164 *)obj);
    func_8002A270((Unk8002A35C *)obj, 4);
    route = (Unk8004566C_Route *)&obj->unk114;
    step = 0;
    if (D_800A3084[obj->unkD8].unk18 != 0) {
        func_8004379C(obj->unkD6, &from);
        func_8004379C(obj->unkD8, &to);
        pos.x = func_800296F8(from.vx, to.vx, obj->unkD4);
        pos.y = func_800296F8(from.vy, to.vy, obj->unkD4);
        pos.z = func_800296F8(from.vz, to.vz, obj->unkD4);
        dist = func_8002A35C(&pos, (Unk8002A35C *)obj);
    } else {
        dist = func_80043B6C(&pos, obj);
    }
    if (route->unk0 == 0) {
        a = func_80028B04(&pos, (Unk8002A35C *)obj) & 0xFFF;
        obj->unk22 = a;
        obj->unk12 = func_80043814(obj->unk12, a, 0x80) & 0xFFF;
        func_8004916C((Unk80045164 *)obj, dist);
        step = func_80045EF4((Unk80045EF4 *)obj, dist);
    } else {
        func_80024EF0((Anim *)obj->unk64);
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
            obj->unkEA = func_8001E9DC(20) + 40;
            if (obj->unkD8 == obj->unkDC) {
                obj->unkDC = func_80043C60(obj->unkD8);
            }
            obj->unkD6 = obj->unkD8;
            obj->unkD8 = func_80043770(obj->unkD8, obj->unkDC);
        }
    }
    if (obj->unk158 == 0 && (s16)func_8004BF0C((Unk8002A35C *)obj) != 0) {
        if ((s16)func_8001E9DC(2) != 0) {
            tmp = 0x2A;
        } else {
            tmp = 0x2B;
        }
        func_80024DA8(obj->unk64, tmp, 0, 0x52, 8);
        D_800A317C->saved = D_800A317C->func;
        D_800A317C->func = func_8004BFB8;
        return;
    }
    tmp = func_80056B8C((Unk8002A35C *)obj, obj->unk10C);
    if (tmp != -1 && D_801F7D50.unk0 != NULL) {
        if ((s16)func_80042DD0(obj, D_801F7D50.unk0->vals, 0) != 0) {
            if (route->unk0 != 0) {
                route->unk0 = 0;
                func_80024DA8(obj->unk64, D_8007C560[obj->unkF4], 0, 0x52, 4);
            }
            func_800492F8((SVECTOR *)obj);
            obj->unkE4 = -1;
            D_800A317C->func = func_8004566C;
        } else {
            p = &path->pos[tmp];
            x = (p->vx >> 9) + D_800A79F0.x;
            z = (p->vz >> 9) + D_800A79F0.z;
            obj->unkDC = D_800A31B4[z * 64 + x];
            obj->unkEA = func_8001E9DC(20) + 40;
            obj->unkD4 = 0;
            obj->unkDA = 0;
            if (route->unk0 != 0) {
                route->unk0 = 0;
                func_80024DA8(obj->unk64, D_8007C560[obj->unkF4], 0, 0x52, 4);
            }
            obj->unk10E = 10;
            D_800A317C->func = func_800483C8;
        }
    }
    if ((s16)func_800493D0(obj) != 0 && route->unk0 != 0) {
        route->unk0 = 0;
        func_80024DA8(obj->unk64, D_8007C560[obj->unkF4], 0, 0x52, 8);
    }
    func_80031200((Unk80031200 *)obj);
    func_8003146C((Unk8003146C *)obj);
    obj->unk2 = func_80023E80(obj, (s32 *)&tmp, (s32 *)&tmp);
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
            if (obj->unk28 == 11) {
                D_800A61B0[3] = -1;
            }
        }
        obj->unkBE = 0;
    }
    func_80049744(obj);
}

extern const s16 D_8007C550[];
s16 func_80043C60(s16 exclude);
void func_80046030(void);

void func_80046598(void) {
    Obj80047314 *obj = (Obj80047314 *)D_800A317C->vals;
    SVECTOR unused[2];

    obj->unk12 = obj->unk112 = obj->unk116 << 9;
    obj->unkDC = func_80043C60(-1);
    obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
    obj->unkE2 = func_8001E9DC(0x14) + 0x14;
    obj->unkE4 = 0;
    if (obj->unk114 != 0) {
        if (obj->unk28 == 11) {
            func_80024DA8(obj->unk64, 0x28, 0, 0xF6, 0);
            obj->unk28 = 7;
        } else {
            func_80024DA8(obj->unk64, D_8007C550[obj->unkF4], 0, 0x52, 0);
        }
    }
    D_800A317C->func = func_80046030;
}

// NON_MATCHING: one scheduling difference left: in case 7 sched1 puts the copy tbl = src (move a0,a2) one instruction before the sll of off, the original after it. Reordering the off/len/src/tbl statements and len = off + 1 did not change it.
// The top now matches: rt set before the calls lets sched1 move the dist copy below the unk120 load (v0 stays live, so the load goes to v1), and obj->unk120-- reloads the field, which CSE turns into the copy move v0,v1. That form grows the frame by 8 bytes, so the unused SVECTOR block that used to pad the frame is gone.
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1_2", func_8004667C);
#else
extern void func_80064088(void);
void func_80046ED4(void);
void func_800487B4(void);
void func_800666C4(void);

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 pad6[0xA];
    s16 unk10;
    s16 unk12;
    s16 unk14;
    u8 pad16[0x28];
    s16 unk3E;
} Unk8004667C_Sub2;
typedef struct {
    u8 pad0[4];
    s16 unk4;
    s16 unk6;
    u8 pad8[2];
    s16 unkA;
    s16 unkC;
    s16 unkE;
    u8 pad10[2];
    s16 unk12;
    u8 unk14[0x28];
} Unk8004667C_Rt;
void func_8004667C(void) {
    Obj80047314 *obj = (Obj80047314 *)D_800A317C->vals;
    s16 *sub;
    Unk8004667C_Rt *rt;
    Unk80056ADC *path = D_801F7D70->unk1C;
    Unk80043CC4 *node;
    s16 tmp;
    Unk8002A35C pos;
    VECTOR unused;
    SVECTOR unused2;
    s32 *tbl;
    u8 *src;
    s32 step;
    s16 wrap;
    s16 a;
    s16 i;
    s16 off;
    s16 len;
    s32 dist;
    s32 u;
    u8 d;

    rt = (Unk8004667C_Rt *)&obj->unk114;
    sub = (s16 *)rt;
    step = 0;
    func_8003E384((Unk80045164 *)obj);
    func_8002A270((Unk8002A35C *)obj, 4);
    dist = func_80043B6C(&pos, obj);
    if (obj->unk120 != 0) {
        obj->unk120--;
        obj->unk12 = func_80043814(obj->unk12, obj->unk22, 0x80) & 0xFFF;
    } else {
        a = func_80028B04(&pos, (Unk8002A35C *)obj) & 0xFFF;
        obj->unk22 = a;
        obj->unk12 = func_80043814(obj->unk12, a, 0x80) & 0xFFF;
        func_8004916C((Unk80045164 *)obj, dist);
        step = func_80045EF4((Unk80045EF4 *)obj, dist);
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
            wrap = 0;
            obj->unkD4 = 0;
            obj->unkDA = 0;
            if (obj->unkD8 == obj->unkDC) {
                obj->unkE6 += rt->unk4;
                if (obj->unkE6 < 0) {
                    if (rt->unk6 == 0) {
                        obj->unkE6 = 1;
                        rt->unk4 = -rt->unk4;
                    } else {
                        obj->unkE6 = rt->unk12 - 1;
                    }
                    wrap = -1;
                }
                if (obj->unkE6 >= rt->unk12) {
                    if (rt->unk6 == 0) {
                        obj->unkE6 = rt->unk12 - 2;
                        rt->unk4 = -rt->unk4;
                    } else {
                        obj->unkE6 = 0;
                    }
                    wrap = -1;
                }
                obj->unkDC = rt->unk14[obj->unkE6];
                if (wrap == -1 && rt->unk6 == 2) {
                    switch (rt->unkA) {
                    case 0:
                        obj->unk28 = 7;
                        sub[0] = 0;
                        sub[1] = 0;
                        D_800A317C->func = func_80046030;
                        break;
                    case 1:
                        obj->unk28 = 8;
                        sub[0] = ((u16)rt->unkE << 9) & 0xFFF;
                        sub[1] = 0;
                        sub[8] = 0;
                        sub[9] = 1;
                        func_80024DA8(obj->unk64, D_8007C550[obj->unkF4], 0, 0x52, 8);
                        D_800A317C->func = func_80046ED4;
                        break;
                    case 2:
                        obj->unk28 = 11;
                        D_800A317C->func = func_80046030;
                        break;
                    case 3:
                        obj->unk28 = 6;
                        D_800A317C->func = func_80064088;
                        break;
                    case 5:
                        obj->unk28 = 2;
                        sub[0] = rt->unkE * 30;
                        sub[2] = 0;
                        D_800A317C->func = func_80047F7C;
                        break;
                    case 6:
                        obj->unk28 = 3;
                        sub[0] = rt->unkE * 30;
                        sub[9] = 0;
                        sub[31] = obj->unk12;
                        D_800A317C->func = func_800487B4;
                        break;
                    case 7:
                        off = (u16)rt->unkE * 2;
                        len = (u16)rt->unkE * 2 + 1;
                        src = D_800A32EC;
                        tbl = (s32 *)src;
                        src += tbl[off];
                        rt->unk12 = tbl[len];
                        for (i = 0; i < ((s32 *)D_800A32EC)[len]; i++) {
                            rt->unk14[i] = *src++;
                        }
                        d = rt->unk14[0];
                        rt->unkA = -1;
                        rt->unkC = 0;
                        rt->unk4 = 1;
                        rt->unk6 = 1;
                        obj->unkE6 = 1;
                        obj->unkDC = d;
                        break;
                    case 8:
                        obj->unk28 = 0x12;
                        sub[0] = 0;
                        sub[9] = 0;
                        sub[10] = 0;
                        D_800A317C->func = func_800666C4;
                        break;
                    }
                }
            }
            obj->unkD6 = obj->unkD8;
            obj->unkD8 = func_80043770(obj->unkD8, obj->unkDC);
            obj->unkEA = func_8001E9DC(20) + 40;
        }
    }
    if (obj->unk158 == 0 && (s16)func_8004BF0C((Unk8002A35C *)obj) != 0) {
        if ((s16)func_8001E9DC(2) != 0) {
            tmp = 0x2A;
        } else {
            tmp = 0x2B;
        }
        func_80024DA8(obj->unk64, tmp, 0, 0x52, 8);
        D_800A317C->saved = D_800A317C->func;
        D_800A317C->func = func_8004BFB8;
        return;
    }
    if (obj->unk10E == 0) {
        tmp = func_80056B8C((Unk8002A35C *)obj, obj->unk10C);
        if (tmp != -1 && D_801F7D50.unk0 != NULL) {
            void *player = D_801F7D50.unk0->vals;

            obj->unk10E = func_8001E9DC(3) + 5;
            obj->unkEA = func_8001E9DC(20) + 40;
            if ((s16)func_80042DD0(obj, player, 0) != 0) {
                func_800492F8((SVECTOR *)obj);
                obj->unkE4 = -1;
                tmp = -1;
                D_800A317C->func = func_8004566C;
            } else {
                rt->unkC = 20;
                u = func_8001E9DC(10) + 20;
                obj->unk10E = rt->unkC + u;
                obj->unk22 = func_80028B04((Unk8002A35C *)&path->pos[tmp], (Unk8002A35C *)obj);
            }
        }
    } else {
        obj->unk10E--;
    }
    func_800493D0(obj);
    func_80031200((Unk80031200 *)obj);
    func_8003146C((Unk8003146C *)obj);
    obj->unk2 = func_80023E80(obj, (s32 *)&tmp, (s32 *)&tmp);
    func_80031320((Unk80045164 *)obj);
    func_80049064((Unk80045164 *)obj, -1);
    func_80049744(obj);
}
#endif

#ifndef NON_MATCHING
INCLUDE_RODATA("asm/dh1/nonmatchings/dh1_2", jtbl_8007AE28);
#endif

typedef struct {
    u16 id;
    s16 cur;
    s16 dir;
    u8 pad6[6];
    s16 wait;
    u8 padE[4];
    s16 count;
    u8 nodes[0x20];
} Unk80046D2C_Path;

typedef struct {
    u8 pad0[0xD6];
    s16 unkD6;
    s16 unkD8;
    s16 padDA;
    s16 unkDC;
    s16 padDE;
    s16 padE0;
    s16 unkE2;
    s16 unkE4;
    s16 unkE6;
    u8 padE8[0x2C];
    Unk80046D2C_Path path;
} Unk80046D2C;

extern void func_8004667C(void);

void func_80046D2C(void) {
    Unk80046D2C *obj = (Unk80046D2C *)D_800A317C->vals;
    Unk80046D2C_Path *path = &obj->path;
    s16 off = path->id * 2;
    s16 len = path->id * 2 + 1;
    u8 *src = D_800A32EC;
    s32 *tbl = (s32 *)src;
    s16 i;
    s16 next;

    src += tbl[off];
    path->count = tbl[len];
    for (i = 0; i < ((s32 *)D_800A32EC)[len]; i++) {
        path->nodes[i] = *src++;
    }
    if (path->wait == -1) {
        path->wait = 0;
    } else {
        path->wait *= 30;
    }
    if (path->dir == 1) {
        next = path->cur + 1;
    } else {
        next = path->cur - 1;
    }
    if (next < 0) {
        next = path->count - 1;
    }
    if (next >= path->count) {
        next = 0;
    }
    obj->unkD6 = path->nodes[path->cur];
    obj->unkDC = path->nodes[next];
    obj->unkE6 = next;
    obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
    obj->unkE2 = func_8001E9DC(20) + 20;
    obj->unkE4 = 0;
    D_800A317C->func = func_8004667C;
}

typedef struct {
    s16 heading;
    u8 pad2[0xE];
    s16 angle;
    s16 state;
} Unk80046ED4_Think;

typedef struct {
    Unk8002A35C pos;
    u8 pad6[0xC];
    s16 rotY;
    u8 pad14[0x50];
    Anim anim;
    u8 pad84[0x5E];
    s16 unkE2;
    u8 padE4[0x20];
    s16 unk104;
    s16 unk106;
    s16 unk108;
    u8 pad10A[2];
    s16 unk10C;
    s16 unk10E;
    u8 pad110[4];
    Unk80046ED4_Think th;
    u8 pad128[0x30];
    s16 unk158;
} Unk80046ED4;

extern s16 func_80056B8C(Unk8002A35C *from, s16 range);
extern void func_80044E9C(void);
extern void func_80046ED4(void);

void func_80046ED4(void) {
    Unk80046ED4 *obj = (Unk80046ED4 *)D_800A317C->vals;
    SVECTOR *pts = D_801F7D70->unk1C->pos;
    Unk80046ED4_Think *th;
    Unk8002A35C *target;
    struct Task *t;
    s16 tmp;

    func_8003E384((Unk80045164 *)obj);
    func_8002A270(&obj->pos, 4);
    func_80031200((Unk80031200 *)obj);
    func_8003146C((Unk8003146C *)obj);
    obj->pos.y = func_80023E80(obj, &tmp, &tmp);
    func_80031320((Unk80045164 *)obj);
    th = &obj->th;
    if ((s16)func_800493D0(obj) != 0) {
        obj->unk104 = 0;
        obj->unkE2 = 5;
        obj->unk106 = 0;
        obj->unk108 = 100;
        th->state = 1;
        obj->anim.unk1C = obj->unk104;
        D_800A317C->func = func_80046ED4;
        t = D_800A317C;
        D_800A317C->saved = t->func;
        D_800A317C->func = func_80044E9C;
        return;
    }
    func_80024EF0(&obj->anim);
    if (obj->unk158 == 0 && (s16)func_8004BF0C(&obj->pos) != 0) {
        if ((s16)func_8001E9DC(2) != 0) {
            tmp = 0x2A;
        } else {
            tmp = 0x2B;
        }
        func_80024DA8(&obj->anim, tmp, 0, 0x52, 8);
        D_800A317C->saved = D_800A317C->func;
        D_800A317C->func = func_8004BFB8;
        return;
    }
    switch (th->state) {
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
            obj->anim.unk1C = obj->unk104;
        }
        if (obj->unk10E == 0) {
            tmp = func_80056B8C(&obj->pos, obj->unk10C);
            if (tmp != -1 && D_801F7D50.unk0 != NULL) {
                target = (Unk8002A35C *)D_801F7D50.unk0->vals;
                if ((s16)func_80042DD0(obj, target, 0) != 0) {
                    th->angle = func_80028B04(target, &obj->pos);
                    obj->unk10E = 30;
                } else {
                    th->angle = func_80028B04((Unk8002A35C *)&pts[tmp], &obj->pos);
                    obj->unk10E = 60;
                }
                th->state = 2;
                obj->unk104 = 0;
                obj->unk106 = 0;
                obj->unk108 = 32;
                obj->anim.unk1C = obj->unk104;
            } else if (obj->rotY != th->heading) {
                th->state = 1;
            }
        }
        break;
    case 1:
        obj->rotY = func_80043814(obj->rotY, th->heading, 0x40);
        if (obj->rotY == th->heading) {
            th->state = 0;
        }
        break;
    case 2:
        obj->rotY = func_80043814(obj->rotY, th->angle, 0x80);
        if (obj->rotY == th->angle) {
            th->state = 0;
        }
        break;
    }
    if (obj->unk10E != 0) {
        obj->unk10E--;
    } else {
        obj->unk10E = func_8001E9DC(4);
    }
    func_80049064((Unk80045164 *)obj, -1);
    func_80049744((Obj80047314 *)obj);
}

void func_80046ED4(void);

void func_80047258(void) {
    Obj80047314 *obj = (Obj80047314 *)D_800A317C->vals;
    SVECTOR unused[2];

    obj->unk126 = 0;
    obj->unk114 <<= 9;
    if (obj->unk116 >= 0) {
        obj->unk116 += 0x10;
    } else {
        obj->unk116 = 0;
    }
    obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
    obj->unkE2 = func_8001E9DC(0x14) + 0x14;
    obj->unkE4 = 0;
    func_80024DA8(obj->unk64, D_8007C550[obj->unkF4], 0, 0x52, 0);
    D_800A317C->func = func_80046ED4;
}

s16 func_80043770(s16, s16);

void func_80047314(void) {
    Obj80047314 *obj = (Obj80047314 *)D_800A317C->vals;
    SVECTOR unused[2];

    obj->unk12 = obj->unk112 = obj->unk116 << 9;
    obj->unkDC = func_80043C60(-1);
    obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
    obj->unkD4 = 0;
    obj->unkDA = func_80043D68(obj->unkD6, obj->unkD8, obj->unkD2);
    obj->unkDE = 0;
    obj->unkE0 = 0;
    obj->unk4C = 0;
    obj->unk4E = 0;
    obj->unk50 = 0;
    obj->unk8 = obj->unk0;
    obj->unkA = obj->unk2;
    obj->unkC = obj->unk4;
    obj->unkE2 = func_8001E9DC(0x14) + 0x14;
    obj->unkE4 = 0;
    func_80021554();
}

s32 func_800473CC(SVECTOR *out, Obj80047314 *obj, SVECTOR *target) {
    s32 dist;
    s32 t;

    out->vx = func_800296F8(obj->unk0, target->vx, obj->unkD4);
    out->vy = func_800296F8(obj->unk2, target->vy, obj->unkD4);
    out->vz = func_800296F8(obj->unk4, target->vz, obj->unkD4);
    dist = func_80043A90(out, (SVECTOR *)obj);
    t = dist * 2;
    out->vx += func_800296F8(obj->unkDE, 0, t);
    out->vz += func_800296F8(obj->unkE0, 0, t);
    return dist;
}

typedef struct Obj800474AC {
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
    u8 pad2A[0x22];
    s16 unk4C;
    s16 unk4E;
    s16 unk50;
    u8 pad52[0x12];
    u8 unk64[6];
    s16 unk6A;
    u8 pad6C[4];
    u32 unk70;
    u8 pad74[0x4A];
    s16 unkBE;
    u8 padC0[0xA];
    u8 unkCA;
    u8 padCB[9];
    s16 unkD4;
    u8 padD6[6];
    s16 unkDC;
    u8 padDE[8];
    s16 unkE6;
    u8 padE8[2];
    s16 unkEA;
    u8 padEC[6];
    s16 unkF2;
    s16 unkF4;
    u8 padF6[0x1E];
    s16 unk114;
    s16 unk116;
    s16 unk118;
    u8 pad11A[0xA];
    struct Task *unk124;
    s16 unk128;
    s16 unk12A;
    u8 pad12C[0x22];
    s16 unk14E;
    s16 unk150;
    s16 unk152;
    u8 pad154[4];
    s16 unk158;
} Obj800474AC;

extern s16 D_800A61B0[];
extern void func_80045164(void);

typedef struct {
    s16 unk0, unk2, unk4;
    u8 pad6[0xA];
    struct Task *unk10;
    s16 unk14, unk16;
    u8 pad18[0x22];
    s16 unk3A, unk3C, unk3E;
} Sub800474AC;

void func_800474AC(void) {
    Obj800474AC *obj = (Obj800474AC *)D_800A317C->vals;
    Obj800474AC *lead;
    Sub800474AC *sub;
    Sub800474AC *lsub;
    SVECTOR pos;
    VECTOR unused;
    SVECTOR unused2;
    s32 params[6];
    s16 tmp;
    s16 a;
    s16 mask;
    s16 color;

    sub = (Sub800474AC *)&obj->unk114;
    func_8003E384((Unk80045164 *)obj);
    if (obj->unk124 != NULL) {
        lead = (Obj800474AC *)obj->unk124->vals;
        lsub = (Sub800474AC *)&lead->unk114;
        lsub->unk3E = 0;
        switch (sub->unk16) {
        case 0:
            func_8002A270((Unk8002A35C *)obj, 3);
            if (func_80043A90((SVECTOR *)obj, (SVECTOR *)lead) < 0x180) {
                obj->unkD4 = 0x200;
            } else {
                obj->unkD4 = 0x400;
            }
            func_800473CC(&pos, (Obj80047314 *)obj, (SVECTOR *)lead);
            a = func_80028B04((Unk8002A35C *)&pos, (Unk8002A35C *)obj) & 0xFFF;
            obj->unk22 = a;
            obj->unk12 = func_80043814(obj->unk12, a, 0x80) & 0xFFF;
            if (obj->unkEA != 0) {
                obj->unkEA--;
            }
            if (func_80043A90((SVECTOR *)obj, (SVECTOR *)lead) > 0x600) {
                lsub->unk3E = -1;
            }
            if (obj->unk12 == obj->unk22) {
                obj->unk4C = func_800395C0(obj->unk0, pos.vx);
                obj->unk50 = func_800395C0(obj->unk4, pos.vz);
                obj->unk4E = 0;
                obj->unk0 += obj->unk4C;
                obj->unk4 += obj->unk50;
                obj->unk6A = func_80043A90((SVECTOR *)&obj->unk8, (SVECTOR *)obj) * 4;
                obj->unk8 = obj->unk0;
                obj->unkA = obj->unk2;
                obj->unkC = obj->unk4;
                func_80024EF0((Anim *)obj->unk64);
            }
            if (lead->unkE6 == lsub->unk14 - 1) {
                func_8004379C(lead->unkDC, &pos);
                if (func_8002A35C((Unk8002A35C *)obj, (Unk8002A35C *)&pos) < 0x400) {
                    sub->unk16 = 1;
                    func_80024DA8(obj->unk64, 0xF, 0, 0xA4, 4);
                }
            }
            break;
        case 1:
            func_80024EF0((Anim *)obj->unk64);
            if (obj->unk70 >= 0x400) {
                obj->unk70 = 0x400;
                obj->unk6A = 0;
                sub->unk16++;
            }
            break;
        case 2:
            if (sub->unk4 > 0x100) {
                mask = 8;
                color = 3;
            } else if (sub->unk4 > 0x80) {
                mask = 4;
                color = 6;
            } else {
                mask = 2;
                color = 4;
            }
            if (mask & sub->unk4) {
                func_8002A270((Unk8002A35C *)obj, color);
            } else {
                color = -1;
            }
            lsub->unk3C = color;
            if (--sub->unk4 < 0) {
                sub->unk4 = 0x1E;
                sub->unk16++;
                obj->unk6A = 0xA4;
            }
            break;
        case 3:
            if (lsub->unk3A != 0) {
                sub->unk16++;
                break;
            }
            func_80031200((Unk80031200 *)obj);
            func_8003146C((Unk8003146C *)obj);
            obj->unk2 = func_80023E80(obj, (s32 *)&tmp, (s32 *)&tmp);
            func_80031320((Unk80045164 *)obj);
            D_800A317C->saved = D_800A317C->func;
            D_800A317C->func = func_80045164;
            return;
        case 4:
            func_8002A270((Unk8002A35C *)obj, 3);
            if (--sub->unk4 < 0) {
                sub->unk0 = 0;
                sub->unk2 = 0;
                sub->unk4 = 0;
                obj->unkD4 = 0x1000;
                obj->unk28 = 7;
                func_80024DA8(obj->unk64, D_8007C560[obj->unkF4], 0, 0xA4, 3);
                D_800A317C->func = func_80046030;
            }
            break;
        case 5:
            sub->unk16 = 0;
            break;
        case 6:
            func_80024DA8(obj->unk64, 0xF, 0, 0xA4, 8);
            sub->unk16 = 1;
            break;
        case 7:
            func_80024DA8(obj->unk64, 0xF, 0, 0xA4, 8);
            sub->unk16 = 1;
            break;
        case 8:
            func_80024DA8(obj->unk64, 0xF, 0, 0xA4, 8);
            sub->unk16 = 1;
            break;
        case 9:
            func_80024DA8(obj->unk64, 0xF, 0, 0xA4, 8);
            sub->unk16 = 4;
            break;
        }
    }
    func_80031200((Unk80031200 *)obj);
    func_8003146C((Unk8003146C *)obj);
    obj->unk2 = func_80023E80(obj, (s32 *)&tmp, (s32 *)&tmp);
    func_80031320((Unk80045164 *)obj);
    if (obj->unk158 == 0 && (s16)func_8004BF0C((Unk8002A35C *)obj) != 0) {
        if ((s16)func_8001E9DC(2) != 0) {
            tmp = 0x2A;
        } else {
            tmp = 0x2B;
        }
        func_80024DA8(obj->unk64, tmp, 0, 0x52, 8);
        sub->unk16 += 5;
        if (sub->unk10 != NULL) {
            lead = (Obj800474AC *)sub->unk10->vals;
            lead->unk152 = -1;
        }
        D_800A317C->saved = D_800A317C->func;
        D_800A317C->func = func_8004BFB8;
        return;
    }
    if (sub->unk10 == NULL) {
        sub->unk0 = 0;
        sub->unk2 = 0;
        sub->unk4 = 0;
        obj->unkD4 = 0x1000;
        obj->unk28 = 7;
        func_80024DA8(obj->unk64, D_8007C560[obj->unkF4], 0, 0xA4, 3);
        D_800A317C->func = func_80046030;
    }
    if (obj->unkBE != 0) {
        if (obj->unkBE < 0) {
            obj->unk158 = 200;
            obj->unkBE = 0;
            if (sub->unk10 != NULL) {
                lead = (Obj800474AC *)sub->unk10->vals;
                lead->unkBE = 0;
            }
            D_800A317C->saved = D_800A317C->func;
            D_800A317C->func = func_8003B850;
            return;
        }
        obj->unkF2 -= obj->unkBE;
        if (obj->unkF2 <= 0) {
            if (D_800A7A20[obj->unkCA].id == D_800A336C) {
                params[0] = 0x36;
                params[1] = 0x3FFF;
                params[2] = 0;
                params[3] = 0x400;
                params[4] = 0;
                params[5] = 1;
                params[3] += D_801C1EF0.unk6;
                func_8004FB78(params);
            }
            D_800A61B0[2] = -1;
            D_800A317C->func = func_80039858;
            return;
        }
        obj->unkBE = 0;
    }
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    u8 pad8[6];
    s16 unkE;
    struct Task *unk10;
    s16 unk14;
    s16 unk16;
    u8 path[0x20];
    s16 unk38;
    s16 unk3A;
    s16 unk3C;
    s16 unk3E;
    u8 pad40[0x10];
} Unk80047B68_Sub;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 pad6[0xC];
    s16 unk12;
    u8 pad14[0x14];
    s16 unk28;
    u8 pad2A[0x38];
    s16 unk62;
    Anim anim;
    s16 unk84;
    s16 unk86;
    s16 unk88;
    s16 unk8A;
    s16 unk8C;
    u8 pad8E[3];
    u8 unk91;
    u8 pad92[2];
    s16 unk94;
    u8 pad96[2];
    s16 unk98;
    u8 pad9A[0x31];
    u8 unkCB;
    u8 padCC[8];
    s16 unkD4;
    s16 unkD6;
    s16 unkD8;
    u8 padDA[2];
    s16 unkDC;
    u8 padDE[4];
    s16 unkE2;
    s16 unkE4;
    s16 unkE6;
    u8 padE8[0xA];
    s16 unkF2;
    s16 unkF4;
    u8 padF6[0xC];
    s16 unk102;
    u8 pad104[0x10];
    Unk80047B68_Sub sub;
} Obj80047B68;

extern u8 *D_800A32EC;
extern void func_8003A8A4(void);
extern void func_800474AC(void);

void func_80047B68(void) {
    s16 ox;
    s16 oz;
    s16 n;
    s16 ofs;
    s16 cnt;
    Obj80047B68 *obj = (Obj80047B68 *)D_800A317C->vals;
    s16 dx[8] = { 0, -364, -512, -364, 0, 364, 512, 364 };
    s16 dz[8] = { 512, 364, 0, -364, -512, -364, 0, 364 };
    Unk80047B68_Sub *sub = &obj->sub;
    Unk8003BA6C_Task *task;
    Obj80047B68 *child;
    Unk80047B68_Sub *csub;
    Unk800A30B4 *tex;
    u8 *path;
    s32 *src;
    s32 *dst;
    s16 dir;
    s16 i;

    task = func_80021264(func_8003A8A4, 1, sizeof(Obj80047B68));
    if (task == NULL) {
        func_80021554();
        return;
    }
    child = (Obj80047B68 *)task->data;
    csub = &child->sub;

    if (sub->unk0 == -1) {
        sub->unk16 = 1;
        func_80024DA8(&obj->anim, 0xF, 0, 0xA4, 4);
    } else {
        sub->unk16 = 0;
        n = sub->unk0;
        ofs = n << 1;
        cnt = ofs + 1;
        path = D_800A32EC;
        path += ((s32 *)D_800A32EC)[ofs];
        sub->unk14 = ((s32 *)D_800A32EC)[cnt];
        for (i = 0; i < ((s32 *)D_800A32EC)[cnt]; i++) {
            sub->path[i] = *path++;
        }
        obj->unkD6 = sub->path[0];
        obj->unkDC = sub->path[1];
        obj->unkE6 = 1;
    }
    func_8004379C(obj->unkD6, (SVECTOR *)obj);
    sub->unk4 *= 30;
    obj->unkD4 = 0x400;
    obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
    obj->unkE2 = func_8001E9DC(10) + 10;
    obj->unkE4 = 0;

    src = (s32 *)obj;
    dst = (s32 *)child;
    for (i = 0; (u16)i < sizeof(Obj80047B68) / 4; i++) {
        *dst++ = *src++;
    }
    sub->unk10 = (struct Task *)task;
    sub->unk3E = 0;
    csub->unk3A = 0;
    csub->unk38 = 0;
    csub->unk3E = 0;
    csub->unk10 = D_800A317C;
    if (sub->unk0 == -1) {
        csub->unk16 = 2;
        csub->unk3C = 3;
        func_80024DA8(&child->anim, 0x1F, 0, 0, 0);
    } else {
        csub->unk16 = 0;
        func_80024DA8(&child->anim, 0x20, 0, 0xA4, 0);
    }

    dir = obj->unk12 >> 9;
    ox = dx[dir];
    oz = dz[dir];
    child->unk28 = 4;
    child->unkF2 = 1;
    child->unk0 += ox;
    child->unk4 += oz;
    child->unk94 += ox;
    child->unk98 += oz;
    child->unk62 = func_8003D890((Unk80045164 *)child);
    child->unk102 = 0;
    child->unkF4 = 0;
    child->unkCB = child->unk62;
    tex = &D_800A30B4[sub->unk2];
    child->unk84 = tex->unk0;
    child->unk86 = tex->unk2;
    child->unk88 = tex->unk4;
    child->unk8A = tex->unk6;
    child->unk8C = tex->unk8;
    child->unk91 = tex->unkA;
    csub->unkE = func_8003A430(child);
    if (sub->unk6 >= 0) {
        sub->unk6 += 16;
        csub->unk4 = sub->unk6;
    } else {
        sub->unk6 = 0;
        csub->unk4 = 0;
    }
    D_800A317C->func = func_800474AC;
}

extern void func_8004916C(Unk80045164 *obj, s32 dist);

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} Unk80047F7C_Sub;

void func_80047F7C(void) {
    Obj80047314 *obj = (Obj80047314 *)D_800A317C->vals;
    s32 step = 0;
    s32 dist;
    Unk80047F7C_Sub *t;
    Unk80043CC4 *node;
    SVECTOR pos;
    SVECTOR unused[3];
    s16 tmp;
    s16 a;
    struct Task *task;

    func_8003E384((Unk80045164 *)obj);
    func_8002A270((Unk8002A35C *)obj, 4);
    t = (Unk80047F7C_Sub *)&obj->unk114;
    dist = func_80043B6C((Unk8002A35C *)&pos, obj);
    if (t->unk4 == 0) {
        a = func_80028B04((Unk8002A35C *)&pos, (Unk8002A35C *)obj) & 0xFFF;
        obj->unk22 = a;
        obj->unk12 = func_80043814(obj->unk12, a, 0x80) & 0xFFF;
        func_8004916C((Unk80045164 *)obj, dist);
        step = func_80045EF4((Unk80045EF4 *)obj, dist);
    } else {
        func_80024EF0((Anim *)obj->unk64);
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
            if ((task = D_801F7D50.unk0) != NULL) {
                obj->unkDC = func_80039458((Unk80045164 *)task->vals);
                if (obj->unkDC == obj->unkD8) {
                    obj->unkDC = func_80043C60(obj->unkDC);
                }
            } else {
                obj->unkDC = func_80043C60(obj->unkD8);
            }
            obj->unkD6 = obj->unkD8;
            obj->unkD8 = func_80043770(obj->unkD8, obj->unkDC);
            obj->unkDA = func_80043D68(obj->unkD6, obj->unkD8, obj->unkD2);
        }
    }
    if ((s16)func_800493D0(obj) != 0 && t->unk4 != 0) {
        t->unk4 = 0;
        func_80024DA8(obj->unk64, D_8007C560[obj->unkF4], 0, 0x52, 8);
    }
    if (t->unk4 == 0) {
        if (--t->unk0 <= 0) {
            t->unk0 = 0;
            t->unk2 = 0;
            t->unk4 = 0;
            D_800A317C->func = func_80046030;
        }
    } else {
        tmp = func_80056B8C((Unk8002A35C *)obj, obj->unk10C);
        if (tmp != -1) {
            t->unk4 = 0;
            func_80024DA8(obj->unk64, D_8007C560[obj->unkF4], 0, 0x52, 8);
        }
    }
    func_80031200((Unk80031200 *)obj);
    func_8003146C((Unk8003146C *)obj);
    obj->unk2 = func_80023E80(obj, &tmp, &tmp);
    func_80031320((Unk80045164 *)obj);
    if (obj->unk158 == 0 && (s16)func_8004BF0C((Unk8002A35C *)obj) != 0) {
        if ((s16)func_8001E9DC(2) != 0) {
            tmp = 0x2A;
        } else {
            tmp = 0x2B;
        }
        func_80024DA8(obj->unk64, tmp, 0, 0x52, 8);
        D_800A317C->saved = D_800A317C->func;
        D_800A317C->func = func_8004BFB8;
        return;
    }
    func_80049064((Unk80045164 *)obj, -1);
}

void func_80047F7C(void);

void func_800482FC(void) {
    Obj80047314 *obj = (Obj80047314 *)D_800A317C->vals;

    obj->unk116 = 0;
    obj->unk114 *= 30;
    if (obj->unk118 > 0) {
        func_80024DA8(obj->unk64, D_8007C550[obj->unkF4], 0, 0x52, 0);
    } else {
        obj->unk118 = 0;
    }
    obj->unkDC = func_80043C60(obj->unkD6);
    obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
    obj->unkE2 = func_8001E9DC(0x14) + 0x14;
    obj->unkE4 = 0;
    D_800A317C->func = func_80047F7C;
}

extern s16 func_80056B8C(Unk8002A35C *from, s16 range);

extern void func_8004566C(void);

void func_800483C8(void) {
    Obj80047314 *obj = (Obj80047314 *)D_800A317C->vals;
    SVECTOR *pts = (SVECTOR *)D_801F7D70->unk1C;
    Unk80043CC4 *node;
    Unk8002A35C *target;
    SVECTOR *p;
    s32 dist;
    SVECTOR pos;
    SVECTOR unused[3];
    s32 step;
    s16 a;
    s16 x;
    s16 z;
    s16 tmp;

    func_8003E384((Unk80045164 *)obj);
    func_8002A270((Unk8002A35C *)obj, 4);
    dist = func_80043B6C((Unk8002A35C *)&pos, obj);
    a = func_80028B04((Unk8002A35C *)&pos, (Unk8002A35C *)obj) & 0xFFF;
    obj->unk22 = a;
    obj->unk12 = func_80043814(obj->unk12, a, 0x80) & 0xFFF;
    func_8004916C((Unk80045164 *)obj, dist);
    step = func_80045EF4((Unk80045EF4 *)obj, dist);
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
            if (obj->unkD8 == obj->unkDC) {
                obj->unkEA = func_8001E9DC(20) + 40;
                if (obj->unk28 == 7) {
                    obj->unkDC = func_80043C60(obj->unkD8);
                    obj->unkD4 = 0;
                    D_800A317C->func = func_80046030;
                }
            }
            obj->unkD6 = obj->unkD8;
            obj->unkD8 = func_80043770(obj->unkD8, obj->unkDC);
        }
    }
    if (obj->unk10E != 0) {
        obj->unk10E--;
    } else {
        tmp = func_80056B8C((Unk8002A35C *)obj, obj->unk10C);
        if (tmp != -1) {
            p = &pts[tmp];
            x = (p->vx >> 9) + D_800A79F0.x;
            z = (p->vz >> 9) + D_800A79F0.z;
            obj->unkDC = D_800A31B4[z * 64 + x];
            obj->unkD4 = 0;
            obj->unkD6 = obj->unkD8;
            obj->unkD8 = func_80043770(obj->unkD8, obj->unkDC);
        }
        obj->unk10E = func_8001E9DC(10) + 10;
    }
    obj->unkE2--;
    if (D_801F7D50.unk0 == NULL) {
        obj->unkE2 = 1;
    }
    if (obj->unkE2 < 0) {
        target = (Unk8002A35C *)D_801F7D50.unk0->vals;
        obj->unkE2 = func_8001E9DC(10) + 10;
        tmp = func_80028B04(target, (Unk8002A35C *)obj);
        tmp = (s16)((tmp - (obj->unk12 + obj->unk104)) << 4) >> 4;
        if (ABS(tmp) < obj->unk10A && (s16)func_80042DD0(obj, target, 0) != 0) {
            obj->unkE4 = -1;
            D_800A317C->func = func_8004566C;
        }
    }
    func_80031200((Unk80031200 *)obj);
    func_8003146C((Unk8003146C *)obj);
    obj->unk2 = func_80023E80(obj, &tmp, &tmp);
    func_80031320((Unk80045164 *)obj);
    if (obj->unk158 == 0 && (s16)func_8004BF0C((Unk8002A35C *)obj) != 0) {
        if ((s16)func_8001E9DC(2) != 0) {
            tmp = 0x2A;
        } else {
            tmp = 0x2B;
        }
        func_80024DA8(obj->unk64, tmp, 0, 0x52, 8);
        D_800A317C->saved = D_800A317C->func;
        D_800A317C->func = func_8004BFB8;
        return;
    }
    func_80049064((Unk80045164 *)obj, -1);
}

extern void func_80044E9C(void);

typedef struct {
    s16 timer;
    u8 pad2[0xE];
    s16 angle;
    s16 state;
    u8 pad14[0x2A];
    s16 heading;
} Unk800487B4_Sub;

typedef struct {
    Unk8002A35C pos;
    u8 pad6[0xC];
    s16 rotY;
    u8 pad14[0x14];
    s16 unk28;
    u8 pad2A[0x3A];
    Anim anim;
    u8 pad84[0x5E];
    s16 unkE2;
    u8 padE4[0x20];
    s16 unk104;
    s16 unk106;
    s16 unk108;
    u8 pad10A[2];
    s16 unk10C;
    s16 unk10E;
    u8 pad110[4];
    union {
        Unk800487B4_Sub sub;
        u8 bytes[16];
    } u;
    u8 pad154[4];
    s16 unk158;
} Unk800487B4;

void func_800487B4(void) {
    Unk800487B4 *obj = (Unk800487B4 *)D_800A317C->vals;
    SVECTOR *pts = (SVECTOR *)D_801F7D70->unk1C;
    Unk800487B4_Sub *sub;
    s16 tmp;

    func_8003E384((Unk80045164 *)obj);
    func_8002A270(&obj->pos, 4);
    func_80031200((Unk80031200 *)obj);
    func_8003146C((Unk8003146C *)obj);
    obj->pos.y = func_80023E80(obj, &tmp, &tmp);
    func_80031320((Unk80045164 *)obj);
    sub = &obj->u.sub;
    if (obj->unk158 == 0 && (s16)func_8004BF0C(&obj->pos) != 0) {
        if ((s16)func_8001E9DC(2) != 0) {
            tmp = 0x2A;
        } else {
            tmp = 0x2B;
        }
        func_80024DA8(&obj->anim, tmp, 0, 0x52, 8);
        D_800A317C->saved = D_800A317C->func;
        D_800A317C->func = func_8004BFB8;
        return;
    }
    if ((s16)func_800493D0(obj) != 0) {
        obj->unk104 = 0;
        obj->unkE2 = 5;
        obj->unk106 = 0;
        obj->unk108 = 100;
        obj->anim.unk1C = obj->unk104;
        sub->state = 1;
        D_800A317C->func = func_800487B4;
        D_800A317C->saved = D_800A317C->func;
        D_800A317C->func = func_80044E9C;
        return;
    }
    switch (sub->state) {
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
            obj->anim.unk1C = obj->unk104;
        }
        if (obj->unk10E == 0) {
            tmp = func_80056B8C(&obj->pos, obj->unk10C);
            if (tmp != -1) {
                obj->unk10E = 100;
                sub->angle = func_80028B04((Unk8002A35C *)&pts[tmp], &obj->pos);
                sub->state = 2;
                obj->unk104 = 0;
                obj->unk106 = 0;
                obj->unk108 = 32;
                obj->anim.unk1C = obj->unk104;
            } else if (obj->rotY != sub->heading) {
                sub->state = 1;
            }
        }
        break;
    case 1:
        obj->rotY = func_80043814(obj->rotY, sub->heading, 0x40);
        if (obj->rotY == sub->heading) {
            sub->state = 0;
        }
        break;
    case 2:
        obj->rotY = func_80043814(obj->rotY, sub->angle, 0x80);
        if (obj->rotY == sub->angle) {
            sub->state = 0;
        }
        break;
    }
    if (obj->unk10E != 0) {
        obj->unk10E--;
    } else {
        obj->unk10E = func_8001E9DC(4);
    }
    if (sub->timer != 0) {
        sub->timer--;
    } else {
        obj->unk28 = 7;
        for (tmp = 0; tmp < 16; tmp++) {
            obj->u.bytes[tmp] = 0;
        }
        obj->unk104 = 0;
        obj->anim.unk1C = 0;
        D_800A317C->func = func_80046030;
    }
    func_80049064((Unk80045164 *)obj, -1);
    func_80049744((Obj80047314 *)obj);
}

void func_800487B4();

void func_80048B50(void) {
    Obj80047314 *obj = (Obj80047314 *)D_800A317C->vals;

    obj->unk126 = 0;
    obj->unk152 = obj->unk12;
    obj->unk114 *= 30;
    obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
    obj->unkE2 = func_8001E9DC(0x14) + 0x14;
    obj->unkE4 = 0;
    D_800A317C->func = func_800487B4;
}

s16 func_80048BD4(Unk80045164 *obj) {
    Unk8002A35C out;
    s32 params[6];
    SVECTOR unused;
    Unk8002A35C *target;
    s16 angle;

    if (obj->unkF0 != 0) {
        return 0;
    }
    if (D_801F7D50.unk0 == NULL) {
        angle = 0;
    } else {
        target = (Unk8002A35C *)D_801F7D50.unk0->vals;
        D_800A34B4.vx = target->x;
        D_800A34B4.vy = target->y;
        D_800A34B4.vz = target->z;
        func_80028E14((Unk8002A35C *)&D_800A34B4, &obj->pos, &out);
        angle = -out.x;
    }
    obj->unk156 = -1;
    switch (obj->unkF4) {
    case 1:
        params[0] = 6;
        params[1] = func_80050974((SVECTOR *)obj, 0x3FFF);
        params[2] = func_800508F0((SVECTOR *)obj) * 4;
        params[3] = 0x400;
        params[4] = 0;
        params[5] = 0;
        func_8004FB78(params);
        func_80056ADC((SVECTOR *)obj, 0x800);
        func_800369FC((Unk800369FC *)obj, 1, 0, 0, angle);
        return -1;
    case 3:
        params[0] = 8;
        params[1] = func_80050974((SVECTOR *)obj, 0x3FFF);
        params[2] = func_800508F0((SVECTOR *)obj) * 4;
        params[3] = 0x400;
        params[4] = 0;
        params[5] = 0;
        func_8004FB78(params);
        func_80056ADC((SVECTOR *)obj, 0xA00);
        func_800369FC((Unk800369FC *)obj, 1, 0, 0, angle);
        obj->unkF0 = 1;
        return -1;
    case 2:
        params[0] = 7;
        params[1] = func_80050974((SVECTOR *)obj, 0x3FFF);
        params[2] = func_800508F0((SVECTOR *)obj) * 4;
        params[3] = 0x400;
        params[4] = 0;
        params[5] = 0;
        func_8004FB78(params);
        func_80056ADC((SVECTOR *)obj, 0xA00);
        func_800369FC((Unk800369FC *)obj, 1, 0x40, 0, angle);
        func_800369FC((Unk800369FC *)obj, 1, 0x40, 0, angle);
        func_800369FC((Unk800369FC *)obj, 1, 0x40, 0, angle);
        func_800369FC((Unk800369FC *)obj, 1, 0x40, 0, angle);
        func_800369FC((Unk800369FC *)obj, 1, 0x40, 0, angle);
        func_800369FC((Unk800369FC *)obj, 1, 0x40, 0, angle);
        func_800369FC((Unk800369FC *)obj, 1, 0x40, 0, angle);
        func_800369FC((Unk800369FC *)obj, 1, 0x40, 0, angle);
        obj->unkF0 = 10;
        return -1;
    case 4:
        params[0] = 9;
        params[1] = func_80050974((SVECTOR *)obj, 0x3FFF);
        params[2] = func_800508F0((SVECTOR *)obj) * 4;
        params[3] = 0x400;
        params[4] = 0;
        params[5] = 0;
        func_8004FB78(params);
        func_80056ADC((SVECTOR *)obj, 0xC00);
        func_800369FC((Unk800369FC *)obj, 2, 0, 0, angle);
        obj->unkF0 = 2;
        return -1;
    case 5:
        params[0] = 7;
        params[1] = func_80050974((SVECTOR *)obj, 0x3FFF);
        params[2] = func_800508F0((SVECTOR *)obj) * 4;
        params[3] = 0x400;
        params[4] = 0;
        params[5] = 0;
        func_8004FB78(params);
        func_80056ADC((SVECTOR *)obj, 0xC00);
        func_800369FC((Unk800369FC *)obj, 3, 0, -1, angle);
        obj->unkF0 = 30;
        return -1;
    case 6:
        params[0] = 10;
        params[1] = func_80050974((SVECTOR *)obj, 0x3FFF);
        params[2] = func_800508F0((SVECTOR *)obj) * 4;
        params[3] = 0x400;
        params[4] = 0;
        params[5] = 0;
        func_8004FB78(params);
        func_80056ADC((SVECTOR *)obj, 0xE00);
        func_800369FC((Unk800369FC *)obj, 3, 0, 0, angle);
        obj->unkF0 = 4;
        return -1;
    }
    return -1;
}

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1_2", D_8007AEB0);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1_2", D_8007AEC0);

extern s16 D_800A336C;
extern s16 D_800A61B0[];
extern void func_80039858(void);
extern void func_8003B850(void);
extern void func_80049820(u32);

void func_80049064(Unk80045164 *obj, s16 flag) {
    s16 hit = obj->unk94.f2A;
    void (*prev)(void);

    if (hit == 0) {
        return;
    }
    if (hit < 0) {
        obj->unk158 = 200;
        if (flag != 0) {
            obj->unk94.f2A = 0;
            prev = D_800A317C->func;
            D_800A317C->func = func_8003B850;
            D_800A317C->saved = prev;
            return;
        }
    } else {
        obj->unkF2 -= hit;
        if (obj->unkF2 <= 0) {
            if (D_800A7A20[obj->unkCA].id == D_800A336C) {
                func_80049820(5000);
            } else {
                func_80049820(5);
            }
            D_800A61B0[2] = -1;
            D_800A317C->func = func_80039858;
            return;
        }
        if (obj->unk158 != 0) {
            obj->unk158 = 0;
        }
    }
    obj->unk94.f2A = 0;
}

extern s16 func_80039458(Unk80045164 *obj);
extern void func_800495F8(void);

void func_8004916C(Unk80045164 *obj, s32 dist) {
    s16 prev;

    if (obj->unkEA != 0) {
        obj->unkEA--;
    }
    if ((dist > 0x600 && obj->unkEA == 0) || (obj->unkDA > obj->unk160 && obj->unkEA == 0)) {
        obj->unkEA = func_8001E9DC(0x14) + 0x32;
        obj->unkD4 = 0;
        obj->unkDA = 0;
        obj->unk160 = func_8001E9DC(0x14) + 0x5A;
        prev = obj->unkD6;
        obj->unkD6 = func_80039458(obj);
        obj->unkD8 = func_80043770(obj->unkD6, func_80043CC4(obj->unkD6));
        if (prev == obj->unk162 && obj->unkD6 == prev) {
            if (++obj->unkE8 >= 2) {
                func_80024DA8(&obj->anim, D_8007C550[obj->unkF4], 0, 0x52, 8);
                obj->unkE8 = func_8001E9DC(0x3C) + 0xF;
                obj->unk94.f18 = 100;
                D_800A317C->saved = D_800A317C->func;
                D_800A317C->func = func_800495F8;
                return;
            }
        }
        obj->unk162 = prev;
    }
}

extern s16 D_800A322C;
extern s16 D_801C1EF6;

void func_800492F8(SVECTOR *pos) {
    s32 params[6];

    if (D_800A322C == 0 || --D_800A322C == 0) {
        params[0] = (s16)func_8001E9DC(2) + 0x39;
        params[1] = func_80050974(pos, 0x3FFF);
        params[2] = func_800508F0(pos) * 4;
        params[3] = (s16)func_8001E9DC(0x100) + 0x380;
        params[3] += D_801C1EF6;
        params[4] = 0;
        params[5] = 1;
        func_8004FB78(params);
        D_800A322C = func_8001E9DC(4);
    }
}

typedef struct {
    Unk8002A35C pos;
    u8 pad6[0xC];
    u16 unk12;
    u8 pad14[0x14];
    s16 unk28;
    u8 pad2A[0xB8];
    s16 unkE2;
    s16 unkE4;
    u8 padE6[0x1E];
    u16 unk104;
    u8 pad106[4];
    s16 unk10A;
    u8 pad10C[0x1C];
    s16 unk128;
    u8 pad12A[0x2A];
    s16 unk154;
} Unk800493D0;

extern s16 func_80042DD0();
extern void func_8004566C(void);

s32 func_800493D0(Unk800493D0 *obj) {
    Unk8002A35C *target;
    s32 angle;

    if (D_801F7D50.unk0 != NULL) {
        target = (Unk8002A35C *)D_801F7D50.unk0->vals;
        if (--obj->unkE2 >= 0) {
            return 0;
        }
        obj->unkE2 = func_8001E9DC(10) + 10;
        if (obj->unk154 != 0 && obj->unk28 != 0x12) {
            return 0;
        }
        if (obj->unk28 == 0x12) {
            target = (Unk8002A35C *)D_801C08F8[obj->unk128];
        }
        angle = (func_80028B04(target, &obj->pos) - (obj->unk12 + obj->unk104)) << 20 >> 20;
        if (ABS(angle) < obj->unk10A) {
            if (func_80042DD0(obj, target, 0) == 0) {
                return 0;
            }
            func_800492F8((SVECTOR *)obj);
            obj->unkE4 = -1;
            D_800A317C->func = func_8004566C;
            return -1;
        }
    }
    return 0;
}

typedef struct {
    Unk80043930 pos;
    u8 pad6[0x5C];
    s16 unk62;
} Unk80049510;

s32 func_80049510(Unk80049510 *self) {
    Unk80041178List *list = D_801F7D28->list;
    Unk80043930 *ref;
    Unk80041178 *obj;
    s16 i;

    if (D_801F7D50.unk0 == NULL) {
        return 0;
    }
    ref = (Unk80043930 *)D_801F7D50.unk0->vals;
    func_8002A35C((Unk8002A35C *)ref, (Unk8002A35C *)self);
    for (i = 0; i < list->count; i++) {
        obj = list->entries[i].obj;
        if (((u8 *)obj)[0x37] != self->unk62 && func_80043930(&self->pos, ref, (Unk80043930 *)obj) < 0x400) {
            return -1;
        }
    }
    return 0;
}

extern const s16 D_8007C560[];

void func_800495F8(void) {
    Unk80045164 *obj = (Unk80045164 *)D_800A317C->vals;
    Anim *anim;
    s32 tmp;

    func_8003E384(obj);
    obj->pos.y = func_80023E80(obj, &tmp, &tmp);
    func_80031200((Unk80031200 *)obj);
    func_8003146C((Unk8003146C *)obj);
    obj->pos.y = func_80023E80(obj, &tmp, &tmp);
    func_8002A270(&obj->pos, obj->unk28 != 4 ? 4 : 0);
    anim = &obj->anim;
    func_80024EF0(anim);
    func_80031320(obj);
    if (obj->unk158 == 0 && (s16)func_8004BF0C(&obj->pos) != 0) {
        obj->unkE8 = 0;
        func_80024DA8(anim, D_8007C560[obj->unkF4], 0, 0x52, 8);
        obj->unk94.f18 = 200;
        D_800A317C->func = D_800A317C->saved;
    } else if (obj->unk94.f2A != 0) {
        obj->unkE8 = 0;
        func_80024DA8(&obj->anim, D_8007C560[obj->unkF4], 0, 0x52, 8);
        obj->unk94.f18 = 200;
        D_800A317C->func = D_800A317C->saved;
    } else if (--obj->unkE8 == 0) {
        func_80024DA8(&obj->anim, D_8007C560[obj->unkF4], 0, 0x52, 8);
        obj->unk94.f18 = 200;
        D_800A317C->func = D_800A317C->saved;
    }
}

extern s16 D_800A3274;
extern const s16 D_8007C560[];
void func_80047F7C(void);

void func_80049744(Obj80047314 *obj) {
    if (D_800A3274 >= 600) {
        obj->unk28 = 2;
        obj->unk114 = 0x7D00;
        obj->unk116 = 0;
        obj->unk118 = 0;
        if ((u16)obj->unk66 != (u16)D_8007C560[obj->unkF4]) {
            func_80024DA8(obj->unk64, D_8007C560[obj->unkF4], 0, 0x52, 8);
        }
        obj->unkDC = func_80043C60(obj->unkD6);
        obj->unkD8 = func_80043770(obj->unkD6, obj->unkDC);
        obj->unkE2 = func_8001E9DC(0x14) + 0x14;
        obj->unkE4 = 0;
        obj->unk104 = 0;
        obj->unk80 = 0;
        D_800A317C->func = func_80047F7C;
    }
}

void func_80049820(u32 arg0) {
    D_801D2068.unk0[1] += arg0;
}

void func_8004983C(void) {
    s32 step;

    if (D_801D2068.unk0[1] != 0) {
        step = D_801D2068.unk0[1] / 2;
        if (step == 0) {
            step = D_801D2068.unk0[1] > 0 ? 1 : -1;
        }
        D_801D2068.unk0[0] += step;
        D_801D2068.unk0[1] -= step;
        if (D_801D2068.unk0[0] < 0) {
            D_801D2068.unk0[0] = 0;
            D_801D2068.unk0[1] = 0;
        }
    }
}

typedef struct {
    u8 pad[0x44];
    s16 unk44;
} Unk800498B0_Data;

extern void func_80049C9C();
extern s16 D_800A315C;

void func_800498B0(void) {
    Unk800498B0_Data *data;

    data = (Unk800498B0_Data *)func_80021264(func_80049C9C, 1, 0x48)->data;
    if (D_800A315C != 0) {
        D_801D2068.unk0[0] = 0;
        D_801D2068.unk8[0] = 0;
        D_801D2068.unk8[1] = 0;
        D_801D2068.unk8[2] = 0;
        D_801D2068.unk8[3] = 0;
        D_801D2068.unk2E.unkC = 12;
        D_801D2068.unk2E.unk8 = 1;
        D_801D2068.unk2E.unkA = 15;
        D_801D2068.unk2E.unk0 = 0;
        D_801D2068.unk2E.unk6 = 2;
        D_801D2068.unk2E.unk10 = 2;
        D_801D2068.unk2E.unk12 = 0;
        D_801D2068.unk2E.unk14 = 0;
    }
    D_801D2068.unk2E.unk2 = 0;
    D_801D2068.unk2E.unk4 = 0x40;
    D_801D2068.unk0[1] = 0;
    D_801D2068.unk10.count = 0;
    D_801D2068.unk10.idx = 0;
    D_801D2068.unk10.unk4 = 0;
    D_801D2068.unk2E.unkE = 0;
    data->unk44 = 15;
}

typedef struct {
    u8 addr[3];
    u8 len;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 r1, g1, b1, p1;
    s16 x1, y1;
} Unk800499A4_Line;

void func_800499A4(u8 *c0, u8 *c1) {
    Unk800499A4_Line *p = D_800A3374;
    u32 *ot;
    s16 y = 0x25;

    p->x0 = 0x2C;
    p->y0 = y;
    p->x1 = 0x32;
    p->y1 = y + 6;
    p->r0 = c0[0];
    p->g0 = c0[1];
    p->b0 = c0[2];
    p->r1 = c1[0];
    p->g1 = c1[1];
    p->b1 = c1[2];
    p->len = 4;
    p->code = 0x50;
    ot = D_800A32E4 + D_800A3104;
    if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
        AddPrim(ot, p++);
    }
    p->x0 = 0x2D;
    p->y0 = y;
    p->x1 = 0x33;
    p->y1 = y + 6;
    p->r0 = c0[0];
    p->g0 = c0[1];
    p->b0 = c0[2];
    p->r1 = c1[0];
    p->g1 = c1[1];
    p->b1 = c1[2];
    p->len = 4;
    p->code = 0x50;
    ot = D_800A32E4 + D_800A3104;
    if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
        AddPrim(ot, p++);
    }
    p->x0 = 0x32;
    p->y0 = y;
    p->x1 = 0x2C;
    p->y1 = y + 6;
    p->r0 = c0[0];
    p->g0 = c0[1];
    p->b0 = c0[2];
    p->r1 = c1[0];
    p->g1 = c1[1];
    p->b1 = c1[2];
    p->len = 4;
    p->code = 0x50;
    ot = D_800A32E4 + D_800A3104;
    if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
        AddPrim(ot, p++);
    }
    p->x0 = 0x33;
    p->y0 = y;
    p->x1 = 0x2D;
    p->y1 = y + 6;
    p->r0 = c0[0];
    p->g0 = c0[1];
    p->b0 = c0[2];
    p->r1 = c1[0];
    p->g1 = c1[1];
    p->b1 = c1[2];
    p->len = 4;
    p->code = 0x50;
    ot = D_800A32E4 + D_800A3104;
    if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
        AddPrim(ot, p++);
    }
    D_800A3374 = p;
}

// NON_MATCHING: registers, instruction order and stack layout throughout; the original reaches D_801D2068.unk2E..D_801D2068.unk2E.unkE through one base register
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1_2", func_80049C9C);
#else
/* A texture entry: 44 bytes, clut at +2 and tpage at +6. */
typedef struct {
    u16 unk0;
    u16 clut;
    u16 unk4;
    u16 tpage;
    u8 pad8[0x24];
} Unk800A3154_Tex;

extern u8 D_800A2ACC[], D_800A2AD0[];
extern s16 D_80080D38[][4];
extern s16 D_80080CD8[];
extern void func_800547B0(short x, short y, int value, int d, int a, int b, int c);
void func_800546EC(short x, short y, unsigned int value, int d, int a, int b, int c, short len);

void func_80049C9C(void) {
    s16 pos[4][2] = { { 10, 10 }, { 26, 10 }, { 10, 26 }, { 26, 26 } };
    s16 uv[4][2] = { { 0x60, 0x80 }, { 0x70, 0x80 }, { 0x60, 0x90 }, { 0x70, 0x90 } };
    u8 c0[4] = { 0xC0, 0xC0, 0xFF, 0 };
    u8 c1[4] = { 0x10, 0x10, 0xC0, 0 };
    Unk800498B0_Data *data;
    Unk8005B554 *player;
    Unk800A3154_Tex *tex;
    Unk80029944_FT4 *p;
    s16 r, g, b;
    s16 i, n, idx;
    s16 x, y, u, v;
    s32 s, c, a;
    SVECTOR unused;

    data = (Unk800498B0_Data *)D_800A317C->vals;
    if (D_801F7D50.unk0 == NULL) {
        return;
    }
    player = (Unk8005B554 *)D_801F7D50.unk0->vals;
    D_801D2068.unk2E.unk2 += D_801D2068.unk2E.unk4;
    if (D_801D2068.unk2E.unk2 >= 0xFFF) {
        D_801D2068.unk2E.unk2 = 0xFFF;
        D_801D2068.unk2E.unk4 = -D_801D2068.unk2E.unk4;
    }
    if (D_801D2068.unk2E.unk2 <= 0) {
        D_801D2068.unk2E.unk2 = 0;
        D_801D2068.unk2E.unk4 = -D_801D2068.unk2E.unk4;
    }
    if (D_800A315C != 0) {
        return;
    }
    func_800499A4(D_800A2ACC, D_800A2AD0);
    func_800547B0(0x3C, 0x22, D_801D2068.unk2E.unk6 < 0 ? 0 : D_801D2068.unk2E.unk6, 0x600, 0x300, (int)D_800A2ACC, (int)D_800A2AD0);
    if (D_801D2068.unk2E.unkE != 0) {
        D_801D2068.unk2E.unkE--;
    }
    tex = (Unk800A3154_Tex *)D_800A3154;
    p = D_800A3374;
    if (player->unk100 != 0 || D_801D2068.unk2E.unk0 != 0) {
        p->u0 = 0xC0;
        p->u2 = 0xC0;
        p->u1 = 0xE0;
        p->u3 = 0xE0;
        p->v0 = 0x20;
        p->v1 = 0x20;
        p->v2 = 0x40;
        p->v3 = 0x40;
        p->x0 = 6;
        p->x2 = 6;
        p->x1 = 0x2E;
        p->x3 = 0x2E;
        p->y0 = 0xF;
        p->y1 = 0xF;
        p->y2 = 0x37;
        p->y3 = 0x37;
        p->tpage = tex[14].tpage;
        p->clut = tex[14].clut;
        setPolyFT4(p);
        r = func_800296F8(0xFF, 0, player->unk100 * 0x333);
        g = func_800296F8(0, 0xFF, player->unk100 * 0x333);
        if (player->unk100 == 0) {
            r = 0;
            g = 0;
        }
        b = 0;
        if (D_801D2068.unk2E.unk0 != 0) {
            r = func_800296F8(r, 0xFF, D_801D2068.unk2E.unk0 << 9);
            g = func_800296F8(g, 0xFF, D_801D2068.unk2E.unk0 << 9);
            b = D_801D2068.unk2E.unk0 << 5;
            D_801D2068.unk2E.unk0--;
        }
        p->r0 = r;
        p->g0 = g;
        p->b0 = b;
        setSemiTrans(p, 1);
        addPrim(D_800A32E4, p);
        p++;
    }
    if (player->unkF2 != 0 || (data->unk44 & 4)) {
        for (i = 0; i < 4; i++) {
            n = D_80080D38[player->unkF2][i];
            x = pos[i][0];
            y = pos[i][1];
            u = uv[i][0];
            v = uv[i][1];
            p->x0 = p->x2 = x;
            p->x1 = p->x3 = x + 16;
            p->v0 = p->v1 = v;
            p->v2 = p->v3 = v + 16;
            p->y0 = p->y1 = y + 8;
            p->y2 = p->y3 = y + 24;
            p->u0 = p->u2 = u + (n << 5);
            p->u1 = p->u3 = u + (n << 5) + 16;
            p->tpage = tex[35 + n].tpage;
            p->clut = tex[35 + n].clut;
            setlen(p, 9);
            setcode(p, 0x2D);
            addPrim(D_800A32E4, p);
            p++;
        }
    }
    if (player->unkF2 != 0) {
        data->unk44 = 15;
    } else if (--data->unk44 < 0) {
        data->unk44 = 15;
    }
    D_800A3374 = p;

    func_800547B0(0x124, 0x22, D_800A3054, 0x600, 0x280, (int)D_800A2A30, (int)D_800A2A3C);
    p = D_800A3374;
    p->u0 = p->u2 = 0;
    p->u1 = p->u3 = 0x20;
    p->v0 = p->v1 = 0x80;
    p->v2 = p->v3 = 0xA0;
    p->x0 = p->x2 = 0xFE;
    p->x1 = p->x3 = 0x118;
    p->y0 = p->y1 = 0x14;
    p->y2 = p->y3 = 0x30;
    p->tpage = tex[32].tpage;
    p->clut = tex[32].clut;
    setlen(p, 9);
    setcode(p, 0x2D);
    addPrim(&D_800A32E4[1], p);
    p++;
    p->x0 = p->x2 = 0x118;
    p->x1 = p->x3 = 0x132;
    p->u0 = p->u2 = 0x20;
    p->u1 = p->u3 = 0x40;
    p->v0 = p->v1 = 0x80;
    p->v2 = p->v3 = 0xA0;
    p->y0 = p->y1 = 0x14;
    p->y2 = p->y3 = 0x30;
    p->tpage = tex[33].tpage;
    p->clut = tex[33].clut;
    setlen(p, 9);
    setcode(p, 0x2D);
    addPrim(&D_800A32E4[1], p);
    p++;
    D_800A3374 = p;

    c0[0] = func_800296F8(0xC0, 0x10, D_801D2068.unk2E.unk2);
    c0[1] = func_800296F8(0xC0, 0x10, D_801D2068.unk2E.unk2);
    c0[2] = func_800296F8(0xFF, 0xC0, D_801D2068.unk2E.unk2);
    c1[0] = func_800296F8(0x10, 0xC0, D_801D2068.unk2E.unk2);
    c1[1] = func_800296F8(0x10, 0xC0, D_801D2068.unk2E.unk2);
    c1[2] = func_800296F8(0xC0, 0xFF, D_801D2068.unk2E.unk2);
    func_800546EC(0xA0, 0x22, D_801D2068.unk0[0], 0x600, 0x4B0, (int)c0, (int)c1, 8);

    p = D_800A3374;
    if (D_801D2068.unk10.count == 0) {
        return;
    }
    n = D_801D2068.unk10.count;
    if (n >= 6) {
        n = 5;
    }
    idx = D_801D2068.unk10.idx;
    if (n != 0) {
        do {
            a = D_80080CD8[idx];
            s = (D_800854C0[(a + 0x200) & 0xFFF] * 5) >> 10;
            c = (D_800854C0[(a + 0x600) & 0xFFF] * 5) >> 10;
            if (D_801D2068.unk10.log[idx][1] != 0) {
                p->u1 = p->u3 = 0x40;
                p->u0 = p->u2 = 0x60;
                p->v0 = p->v1 = 0x80;
                p->v2 = p->v3 = 0xA0;
                p->x3 = 0x108 - s;
                p->x2 = 0x108 + c;
                p->x1 = 0x108 - c;
                p->x0 = 0x108 + s;
                p->y3 = 0x22 + c;
                p->y2 = 0x22 + s;
                p->y1 = 0x22 - s;
                p->y0 = 0x22 - c;
                p->tpage = tex[34].tpage;
                p->clut = tex[34].clut;
                setlen(p, 9);
                setcode(p, 0x2D);
                addPrim(D_800A32E4, p);
                p++;
            }
            p->x3 = 0x108 - s;
            p->x2 = 0x108 + c;
            p->x1 = 0x108 - c;
            p->x0 = 0x108 + s;
            p->y3 = 0x22 + c;
            p->y2 = 0x22 + s;
            p->y1 = 0x22 - s;
            p->y0 = 0x22 - c;
            a = D_801D2068.unk10.log[idx][0] % 11;
            p->u1 = p->u3 = (a & 7) << 5;
            p->u0 = p->u2 = ((a & 7) << 5) | 0x1F;
            p->v0 = p->v1 = ((a >> 3) << 5) - 0x60;
            p->v2 = p->v3 = (((a >> 3) << 5) - 0x60) | 0x1F;
            p->tpage = tex[a + 40].tpage;
            p->clut = tex[a + 40].clut;
            setlen(p, 9);
            setcode(p, 0x2D);
            addPrim(D_800A32E4, p);
            p++;
            if (--idx < 0) {
                idx = 4;
            }
        } while (--n != 0);
    }
    D_800A3374 = p;
}
#endif

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1_2", D_800A2ACC);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1_2", D_800A2AD0);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1_2", D_800A2AD4);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1_2", D_800A2AD8);

int func_8004A7C4(int a, int b, int c) {
    int t;

    if (b <= 0) {
        t = (b * c) >> 12;
    } else {
        t = b >> 2;
    }
    return a + t;
}

typedef struct {
    SVECTOR pos[12];
    s16 unk60;
    s16 pad62;
    s32 unk64[12];
    s32 unk94[12];
    s16 unkC4[12];
    s16 unkDC[12];
    s16 unkF4[12];
    s16 unk10C[12];
    s16 unk124[12];
    s16 unk13C[12];
} Unk8004ACD4;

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

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u16 uv0, clut;
    s16 x1, y1;
    u16 uv1, tpage;
    s16 x2, y2;
    u16 uv2, pad1E;
    s16 x3, y3;
    u16 uv3, pad26;
} Unk8004A7E8_FT4;

extern s16 D_800A333C;
extern s16 D_800A33B4;
extern void SetPolyFT4(void *p);
extern void SetShadeTex(void *p, s32 tge);

void func_8004A7E8(void) {
    s32 end = (s32)D_800A8078[D_800A333C].unk2874;
    Unk8004ACD4 *d = (Unk8004ACD4 *)D_800A317C->vals;
    SVECTOR unused;
    s16 sxy[2];
    s16 done;
    Unk8004A7E8_FT4 *prim;
    u16 *tex;
    u32 *ot;
    s32 z;
    s32 dx;
    s32 dz;
    s32 sx;
    s32 sz;
    s16 i;

    done = -1;
    PushMatrix();
    i = 0;
    SetRotMatrix(&D_801C0B64);
    end -= 0x320;
    SetTransMatrix(&D_801C0B64);
    prim = D_800A3374;
    for (; i < 12; i++) {
        if (d->unk10C[i] != 0) {
            d->unk10C[i]--;
            done = 0;
            D_800A326C = z = RotTransPers(&d->pos[i], (s32 *)sxy, &D_800A2EFC, &D_800A3394);
            if (z >= 0x20 && sxy[1] >= -100 && sxy[1] <= 300 && sxy[0] >= -160 && sxy[0] <= 480 && z <= 5000) {
                d->pos[i].vy += d->unk13C[i];
                if (d->unkC4[i] > 0) {
                    d->unk94[i] += d->unkC4[i];
                    d->unkC4[i] -= d->unkC4[i] / 20;
                } else {
                    d->unk94[i] -= 0x20;
                }
                d->unkDC[i] += d->unkF4[i];
                if ((s32)prim < end) {
                    sx = D_800854C0[d->unkDC[i] & 0xFFF] * d->unk64[i];
                    sz = D_800854C0[(d->unkDC[i] + 0x400) & 0xFFF] * d->unk64[i];
                    dx = (sx >> 12) * D_800A33B4 / D_800A326C;
                    dz = (sz >> 12) * D_800A33B4 / D_800A326C;
                    prim->y0 = func_8004A7C4(sxy[1], dx, d->unk94[i]);
                    prim->y1 = func_8004A7C4(sxy[1], dz, d->unk94[i]);
                    prim->y2 = func_8004A7C4(sxy[1], -dz, d->unk94[i]);
                    prim->y3 = func_8004A7C4(sxy[1], -dx, d->unk94[i]);
                    prim->x0 = sxy[0] - dz;
                    prim->x1 = sxy[0] + dx;
                    prim->x2 = sxy[0] - dx;
                    prim->x3 = sxy[0] + dz;
                    tex = (u16 *)((u8 *)D_800A3154 + 0xCE4);
                    *(u32 *)&prim->uv0 = *(u32 *)tex;
                    *(u32 *)&prim->uv1 = *(u32 *)(tex + 10);
                    prim->uv2 = tex[4];
                    prim->uv3 = tex[6];
                    SetPolyFT4(prim);
                    SetShadeTex(prim, 1);
                    SetSemiTrans(prim, 1);
                    if (d->unk10C[i] < 0x20) {
                        SetShadeTex(prim, 0);
                        prim->b0 = prim->g0 = prim->r0 = d->unk10C[i] * 4;
                    }
                    ot = D_800A32E4 + (D_800A326C >> 1);
                    if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                        AddPrim(ot, prim++);
                    }
                    D_800A326C -= 4;
                }
            }
        }
    }
    D_800A3374 = prim;
    PopMatrix();
    if (done) {
        func_80021554();
    }
}

extern void func_8004A7E8();

void func_8004ACD4(SVECTOR *pos) {
    Unk8003BA6C_Task *task;
    Unk8004ACD4 *d;
    s16 i;
    s16 t;
    s16 r;
    s16 ang;

    task = (Unk8003BA6C_Task *)func_80021358(func_8004A7E8, 1, 0x158);
    if (task == NULL) {
        return;
    }
    task->unk28 = 0xFF;
    task->unk29 = 0xFF;
    task->unk2A = 0xFF;
    i = 11;
    d = (Unk8004ACD4 *)task->data;
    do {
        if (i < 4) {
            t = func_8001E9DC(0x400);
        } else {
            t = func_8001E9DC(3000) + 0x400;
        }
        ang = i * 0x155;
        r = func_800296F8(0, 1000, t);
        d->unk94[i] = func_800296F8(0x1000, 0x1000, t);
        d->unkC4[i] = func_800296F8(0x800, 0x100, t);
        d->unk64[i] = func_800296F8(120, 300, t);
        if (t < 0x800) {
            d->unk13C[i] = 0;
        } else {
            d->unk13C[i] = func_800296F8(0, 0x30, t);
        }
        d->unk10C[i] = func_800296F8(0x30, 0x30, t);
        d->pos[i].vx = pos->vx + ((D_800854C0[ang & 0xFFF] * r) >> 12);
        d->pos[i].vy = pos->vy;
        d->pos[i].vz = pos->vz + ((D_800854C0[(ang + 0x400) & 0xFFF] * r) >> 12);
        d->unkDC[i] = func_8001E9DC(800) + 100;
        d->unkF4[i] = func_8001E9DC(8) + 16;
        if ((s16)func_8001E9DC(2)) {
            d->unkF4[i] = -d->unkF4[i];
        }
    } while (i--);
    d->unk60 = 0xFF;
}

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u16 uv0, clut;
    s16 x1, y1;
    u16 uv1, tpage;
    s16 x2, y2;
    u16 uv2, pad1E;
    s16 x3, y3;
    u16 uv3, pad26;
} Unk8004AF54_Prim;

extern void SetPolyFT4(void *p);
extern s16 D_800A33B4;

void func_8004AF54(void) {
    Unk8004ACD4 *d = (Unk8004ACD4 *)D_800A317C->vals;
    SVECTOR unused;
    s16 sxy[2];
    Unk8004AF54_Prim *prim;
    u16 *tex;
    u32 *ot;
    s32 z;
    s32 dx;
    s32 dz;
    s32 sx;
    s32 sz;
    s16 done;
    s16 c;
    s16 i;

    done = -1;
    PushMatrix();
    i = 12;
    SetRotMatrix(&D_801C0B64);
    SetTransMatrix(&D_801C0B64);
    prim = D_800A3374;
    while (i--) {
        D_800A326C = z = RotTransPers(&d->pos[i], (s32 *)sxy, &D_800A2EFC, &D_800A3394);
        if (z >= 0x20 && sxy[1] >= -100 && sxy[1] <= 300 && sxy[0] >= -160 && sxy[0] <= 480 && z <= 5000) {
            d->pos[i].vy += d->unk13C[i];
            if (d->unk10C[i] != 0) {
                d->unk10C[i]--;
                done = 0;
                if (d->unkC4[i] > 0) {
                    d->unk94[i] += d->unkC4[i];
                    d->unkC4[i] -= d->unkC4[i] / 20;
                } else {
                    d->unk94[i] -= 0x20;
                }
                d->unkDC[i] += d->unkF4[i];
                sx = D_800854C0[d->unkDC[i] & 0xFFF] * d->unk64[i];
                sz = D_800854C0[(d->unkDC[i] + 0x400) & 0xFFF] * d->unk64[i];
                dx = (sx >> 12) * D_800A33B4 / D_800A326C;
                dz = (sz >> 12) * D_800A33B4 / D_800A326C;
                prim->y0 = func_8004A7C4(sxy[1], dx, d->unk94[i]);
                prim->y1 = func_8004A7C4(sxy[1], dz, d->unk94[i]);
                prim->y2 = func_8004A7C4(sxy[1], -dz, d->unk94[i]);
                prim->y3 = func_8004A7C4(sxy[1], -dx, d->unk94[i]);
                prim->x0 = sxy[0] - dz;
                prim->x1 = sxy[0] + dx;
                prim->x2 = sxy[0] - dx;
                prim->x3 = sxy[0] + dz;
                tex = (u16 *)((u8 *)D_800A3154 + 0xBDC);
                *(u32 *)&prim->uv0 = *(u32 *)tex;
                *(u32 *)&prim->uv1 = *(u32 *)(tex + 10);
                prim->uv2 = tex[4];
                prim->uv3 = tex[6];
                SetPolyFT4(prim);
                SetSemiTrans(prim, 1);
                if (d->unk10C[i] < 0x20) {
                    c = d->unk10C[i] * 4;
                    prim->r0 = 0;
                } else {
                    prim->r0 = 0;
                    c = 0x80;
                }
                prim->g0 = c;
                prim->b0 = 0;
                D_800A326C >>= 1;
                ot = D_800A32E4 + D_800A326C;
                if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                    AddPrim(ot, prim++);
                }
            }
        }
    }
    D_800A3374 = prim;
    PopMatrix();
    if (done) {
        func_80021554();
    }
}

extern void func_8004AF54();

void func_8004B3C8(SVECTOR *pos) {
    Unk8003BA6C_Task *task;
    Unk8004ACD4 *d;
    s16 i;
    s16 t;
    s16 r;
    s16 ang;

    task = func_80021264(func_8004AF54, 1, 0x158);
    if (task == NULL) {
        return;
    }
    task->unk28 = 0xFF;
    task->unk29 = 0xFF;
    task->unk2A = 0xFF;
    i = 11;
    d = (Unk8004ACD4 *)task->data;
    do {
        if (i < 4) {
            t = func_8001E9DC(0x400);
        } else {
            t = func_8001E9DC(3000) + 0x400;
        }
        ang = i * 0x155;
        r = func_800296F8(0, 0x800, t);
        d->unk94[i] = 0x400;
        d->unkC4[i] = func_800296F8(0xC0, 0x20, t);
        d->unk64[i] = func_800296F8(240, 500, t);
        if (t < 0x800) {
            d->unk13C[i] = 0;
        } else {
            d->unk13C[i] = func_800296F8(10, 12, t);
        }
        d->unk10C[i] = func_800296F8(0x60, 0x60, t);
        d->pos[i].vx = pos->vx + ((D_800854C0[ang & 0xFFF] * r) >> 12);
        d->pos[i].vy = pos->vy;
        d->pos[i].vz = pos->vz + ((D_800854C0[(ang + 0x400) & 0xFFF] * r) >> 12);
        d->unkDC[i] = func_8001E9DC(800) + 100;
        d->unkF4[i] = func_8001E9DC(8) + 16;
        if ((s16)func_8001E9DC(2)) {
            d->unkF4[i] = -d->unkF4[i];
        }
    } while (i--);
    d->unk60 = 0xFF;
}

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u16 uv0;
    u16 clut;
    s16 x1, y1;
    u32 uvt1;
    s16 x2, y2;
    u16 uv2;
    u16 pad1E;
    s16 x3, y3;
    u16 uv3;
    u16 pad26;
} Unk80059DB8_Prim;

typedef struct {
    s16 x, y, z, pad6;
    s16 rot;
    s16 angle;
    s16 unkC;
    s16 padE;
    s16 life;
    s16 speed;
    s32 size;
} Unk8004B63C_Part;

typedef struct {
    s16 x, y, z;
    u8 pad6[4];
    s16 unkA;
    u8 padC[4];
    Unk8004B63C_Part part[32];
    s16 timer;
    s16 count;
    s16 spin;
    s16 unk316;
    s32 sound;
} Unk8004B63C;

extern int func_80050158(int id, int volume, int pan);
extern int func_80050358(int handle);
extern void func_8004BED8(s16 i);

void func_8004B63C(void) {
    Unk8004B63C *d = (Unk8004B63C *)D_800A317C->vals;
    Unk80059DB8_Prim *prim = D_800A3374;
    Unk8004B63C_Part *p;
    SVECTOR r;
    VECTOR out;
    VECTOR unused;
    SVECTOR unused2;
    s16 sxy[2];
    u8 *tex;
    u32 *ot;
    s32 z;
    s32 cs;
    s32 sn;
    s16 size;
    s16 vol;
    s16 pan;
    s16 cx;
    s16 c;
    s16 i;

    if (d->count < 32 && d->timer != 0) {
        if (d->sound != -1) {
            vol = func_80050974((SVECTOR *)d, 0x2000);
            pan = func_800508F0((SVECTOR *)d);
            if (vol < 0x800) {
                vol = 0x800;
            }
            func_80050158(d->sound, vol, pan);
        }
        if (!(d->timer & 1)) {
            for (i = 0; i < 32; i++) {
                if (d->part[i].life == 0) {
                    break;
                }
            }
            p = &d->part[i];
            p->x = d->x;
            p->y = d->y;
            p->z = d->z;
            p->rot = 0;
            p->angle = d->unkA;
            p->unkC = 0;
            p->speed = func_8001E9DC(8) + 0x20;
            p->life = 0x40;
            p->size = 0x180;
            d->count++;
        }
    }
    if (d->timer != 0) {
        d->timer--;
    } else if (d->count == 0) {
        func_80050358(d->sound);
        func_8004BED8(d->unk316);
        func_80021554();
    }
    d->unkA += d->spin;
    PushMatrix();
    i = 0;
    do {
        p = &d->part[i];
        r.vx = 0;
        r.vy = p->angle;
        r.vz = 0;
        RotMatrix(&r, &D_801FB868);
        r.vx = 0;
        r.vy = 0;
        r.vz = p->speed;
        ApplyMatrix(&D_801FB868, &r, &out);
        p->x += out.vx;
        p->y += out.vy;
        p->z += out.vz;
        i++;
    } while (i < 32);
    PopMatrix();
    SetRotMatrix(&D_801C0B64);
    SetTransMatrix(&D_801C0B64);
    RotTransPers((SVECTOR *)d, (s32 *)sxy, &D_800A2EFC, &D_800A3394);
    cx = sxy[0];
    for (i = 0; i < 32; i++) {
        p = &d->part[i];
        if (p->life != 0) {
            z = RotTransPers((SVECTOR *)p, (s32 *)sxy, &D_800A2EFC, &D_800A3394) >> 1;
            D_800A326C = z;
            if (z > 8 && z < 0x600) {
                size = p->size / z;
                p->rot -= sxy[0] - cx;
                sxy[1] -= size;
                sn = (size * D_800854C0[p->rot & 0xFFF]) >> 12;
                cs = (size * D_800854C0[(p->rot + 0x400) & 0xFFF]) >> 12;
                prim->x0 = sxy[0] - cs;
                prim->y0 = sn + sxy[1];
                prim->x1 = sn + sxy[0];
                prim->y1 = cs + sxy[1];
                prim->x2 = sxy[0] - sn;
                prim->y2 = sxy[1] - cs;
                prim->x3 = cs + sxy[0];
                prim->y3 = sxy[1] - sn;
                tex = (u8 *)D_800A3154 + 0x294;
                *(u32 *)&prim->uv0 = *(u32 *)(tex + 0);
                prim->uvt1 = *(u32 *)(tex + 0x14);
                prim->uv2 = *(u16 *)(tex + 8);
                prim->uv3 = *(u16 *)(tex + 0xC);
                setlen(prim, 9);
                prim->code = 0x2C;
                c = p->life;
                if (p->life > 16) {
                    c = 0x40;
                } else {
                    c <<= 2;
                }
                prim->r0 = c;
                prim->g0 = c;
                prim->b0 = c;
                prim->code |= 2;
                ot = &D_800A32E4[D_800A326C];
                if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                    AddPrim(ot, prim);
                }
                prim++;
            }
            if (p->life != 0) {
                p->life--;
            }
            if (p->life == 0) {
                d->count--;
            }
            p->size += 0x300;
        }
    }
    D_800A3374 = prim;
}

typedef struct {
    u8 pad0[8];
    s16 x, y, z;
    u8 padE[2];
    s16 unk10;
    u8 pad12[6];
} Unk8004BBF8_Part;

typedef struct {
    SVECTOR pos;
    SVECTOR rot;
    Unk8004BBF8_Part parts[32];
    s16 unk310;
    s16 unk312;
    s16 unk314;
    s16 unk316;
    s32 unk318;
} Unk8004BBF8;

extern void func_8004B63C();
s16 func_8004BE4C(void *item);

void func_8004BBF8(SVECTOR *pos) {
    Unk8003BA6C_Task *task = func_80021264(func_8004B63C, 1, sizeof(Unk8004BBF8));
    Unk8004BBF8 *obj;
    struct Task *saved;
    s32 params[6];
    s16 i;

    if (task == NULL) {
        return;
    }
    obj = (Unk8004BBF8 *)task->data;
    obj->unk316 = func_8004BE4C(obj);
    if (obj->unk316 == -1) {
        saved = D_800A317C;
        D_800A317C = (struct Task *)task;
        func_80021554();
        D_800A317C = saved;
        return;
    }
    obj->pos.vx = pos->vx;
    obj->pos.vy = pos->vy;
    obj->pos.vz = pos->vz;
    obj->rot.vx = 0;
    obj->rot.vy = func_8001E9DC(0x1000);
    obj->rot.vz = 0;
    obj->unk310 = 0x100;
    obj->unk312 = 0;
    if ((s16)func_8001E9DC(2) != 0) {
        obj->unk314 = 0x78;
    } else {
        obj->unk314 = -0x78;
    }
    for (i = 0; i < 32; i++) {
        obj->parts[i].x = 0;
        obj->parts[i].y = 0;
        obj->parts[i].z = 0;
        obj->parts[i].unk10 = 0;
    }
    params[0] = 0x19;
    params[1] = func_80050974(&obj->pos, 0x3FFF);
    params[2] = func_800508F0(&obj->pos) * 4;
    params[3] = 0x400;
    params[4] = 0;
    params[5] = 0;
    obj->unk318 = func_8004FB78(params);
    params[0] = 0x1A;
    params[1] = func_80050974(&obj->pos, 0x3FFF);
    params[2] = func_800508F0(&obj->pos) * 4;
    params[3] = 0x400;
    params[4] = 0;
    params[5] = 0;
    obj->unk318 = func_8004FB78(params);
}

typedef struct {
    void *slots[16];
    s16 count;
} SlotTable;

typedef struct {
    u8 pad0[0x1C];
    SlotTable *table;
} Unk801F7D80;

extern Unk801F7D80 *D_801F7D80;

extern void func_8004BE44();

void func_8004BDD0(void) {
    Unk801F7D80 *task;
    SlotTable *table;
    s16 i;

    task = (Unk801F7D80 *)func_80021264(func_8004BE44, 1, 0x44);
    if (task != NULL) {
        D_801F7D80 = task;
        table = *(SlotTable **)((u8 *)task + 0x1C);
        table->count = 0;
        for (i = 0; i < 16; i++) {
            table->slots[i] = NULL;
        }
    }
}

void func_8004BE44(void) {
}

s16 func_8004BE4C(void *item) {
    SlotTable *table = D_801F7D80->table;
    s16 i;

    if (table->count >= 16) {
        return -1;
    }
    for (i = 0; i < 16; i++) {
        if (table->slots[i] == 0) {
            table->slots[i] = item;
            table->count++;
            return i;
        }
    }
    return -1;
}

void func_8004BED8(s16 i) {
    SlotTable *table = D_801F7D80->table;

    table->slots[i] = 0;
    table->count--;
}

s32 func_8004BF0C(Unk8002A35C *pos) {
    SlotTable *table = D_801F7D80->table;
    s16 i;

    if (table->count == 0) {
        return 0;
    }
    for (i = 0; i < 16; i++) {
        if (table->slots[i] != NULL && func_8002A35C(table->slots[i], pos) < 0xA00) {
            return -1;
        }
    }
    return 0;
}

void func_8004BFB8(void) {
    Unk80045164 *obj = (Unk80045164 *)D_800A317C->vals;
    s32 tmp;

    func_8003E384(obj);
    if (obj->unk28 == 4) {
        func_8002A270(&obj->pos, 0);
    } else {
        func_8002A270(&obj->pos, 4);
    }
    func_80024EF0(&obj->anim);
    func_80031200((Unk80031200 *)obj);
    func_8003146C((Unk8003146C *)obj);
    obj->pos.y = func_80023E80(obj, &tmp, &tmp);
    func_80031320(obj);
    func_80049064(obj, 0);
    if ((s16)func_8004BF0C(&obj->pos) == 0) {
        switch (obj->unk28) {
        case 3:
        case 8:
        case 0x12:
            func_80024DA8(&obj->anim, D_8007C550[obj->unkF4], 0, 0x52, 8);
            break;
        default:
            func_80024DA8(&obj->anim, D_8007C560[obj->unkF4], 0, 0x52, 8);
            break;
        }
        D_800A317C->func = D_800A317C->saved;
    }
}

typedef struct {
    s16 x;
    s16 pad2;
    s16 z;
    u8 pad6[0x42];
    s16 ang[16];
    s16 spin[16];
    s16 phase[16];
    s16 unkA8;
    s16 padAA;
    s16 fade[16];
    u8 padCC[0x40];
    s16 orbit[16];
    u8 pad12C[4];
    s16 unk130;
    s16 unk132;
    s16 pad134;
    s16 unk136;
} Unk8004C38C;

s32 func_8004C104(SVECTOR *pos, Unk8004C38C *d, s16 phase) {
    Unk8004C38C *vals = (Unk8004C38C *)D_800A317C->vals;
    s16 dist = func_8002A35C((Unk8002A35C *)pos, (Unk8002A35C *)d);
    u16 t;

    if (dist > 200) {
        return -1;
    }
    t = dist * 2;
    if (t > 400) {
        t = 400;
    }
    pos->vy = d->pad2 + ((vals->unk132 * phase) >> 12);
    return 0;
}

extern void SetDrawMode(DR_MODE *p, s32 dfe, s32 dtd, s32 tpage, RECT *tw);
extern u16 D_801C098A;
extern u16 D_801C0986;

void func_8004C19C(s32 level) {
    TILE *tile = D_800A3374;
    DR_MODE *mode;
    u32 *ot;
    s32 t = ((s16)level * 255) >> 12;
    u8 c;

    c = t;
    if (t < 0) {
        return;
    }
    if (t > 255) {
        c = 255;
    }
    tile->x0 = 0;
    tile->y0 = 0;
    tile->w = 0x13F;
    tile->h = D_800A33C4;
    SetTile(tile);
    tile->r0 = c;
    tile->g0 = 0;
    tile->b0 = 0;
    SetSemiTrans(tile, 1);
    ot = D_800A32E4 + 1;
    if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
        AddPrim(ot, tile++);
    }
    mode = (DR_MODE *)tile;
    SetDrawMode(mode, 1, 1, D_801C098A, NULL);
    ot = D_800A32E4 + 1;
    if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
        AddPrim(ot, mode++);
    }
    tile = (TILE *)mode;
    tile->x0 = 0;
    tile->y0 = 0;
    tile->w = 0x13F;
    tile->h = D_800A33C4;
    SetTile(tile);
    tile->r0 = c;
    tile->g0 = c;
    tile->b0 = c;
    SetSemiTrans(tile, 1);
    ot = D_800A32E4 + 1;
    if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
        AddPrim(ot, tile++);
    }
    mode = (DR_MODE *)tile;
    SetDrawMode(mode, 1, 1, D_801C0986, NULL);
    ot = D_800A32E4 + 1;
    if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
        AddPrim(ot, mode++);
    }
    D_800A3374 = mode;
}

// NON_MATCHING: the k store sh 0x60(sp) is scheduled earlier in the original, the y1 sum (mflo/sra/addu/sh 0xa) sits earlier, the uv3 load/store of the else branch is scheduled after the call setup, and two delay slots differ (about 25 lines)
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1_2", func_8004C38C);
#else

extern s32 func_8004C104(SVECTOR *pos, Unk8004C38C *d, s16 phase);
extern s32 D_801C0B08;
extern s32 D_801C0B2C;
extern u16 D_801C0B10;
extern u16 D_801C0B14;
extern s32 D_801C0A54;
extern s32 D_801C0A74;
extern u16 D_801C0A5C;
extern u16 D_801C0A60;
extern s16 D_800A34FC;

extern s32 func_8004C104(SVECTOR *pos, Unk8004C38C *d, s16 phase);
extern s32 D_801C0B08;
extern s32 D_801C0B2C;
extern u16 D_801C0B10;
extern u16 D_801C0B14;
extern s32 D_801C0A54;
extern s32 D_801C0A74;
extern u16 D_801C0A5C;
extern u16 D_801C0A60;
extern s16 D_800A34FC;

void func_8004C38C(void) {
    Unk8004C38C *d = (Unk8004C38C *)D_800A317C->vals;
    Unk80059DB8_Prim *prim;
    VECTOR unused;
    SVECTOR pos;
    VECTOR unused2;
    VECTOR unused3;
    SVECTOR unused4;
    s16 sxy[2];
    u32 *ot;
    s32 oz;
    s32 ox;
    s32 cx;
    s32 cz;
    s32 z;
    s32 size;
    s32 sn;
    s32 cs;
    s32 m;
    s16 c;
    s32 t;
    s32 t2;
    s16 a;
    s16 ph;
    s16 row;
    s16 col;
    u16 k;
    s16 i;

    k = 0;
    row = 5;
    D_800A33B4 = d->unk136;
    func_80070FDC(d->unk136);
    prim = D_800A3374;
    PushMatrix();
    SetRotMatrix(&D_801C0B64);
    SetTransMatrix(&D_801C0B64);
    do {
        col = 5;
        do {
            k = (k + 1) & 0xF;
            if (d->phase[k] != -1) {
                a = d->orbit[k];
                t = D_800854C0[a];
                t2 = D_800854C0[(a + 0x400) & 0xFFF];
                ox = (t * 32) >> 12;
                cx = row - 3;
                pos.vx = ox + (cx * 16 + d->x);
                oz = (t2 * 32) >> 12;
                cz = col - 3;
                pos.vz = oz + (cz * 16 + d->z);
                if ((s16)func_8004C104(&pos, d, d->phase[k]) == 0) {
                    pos.vx = ox + (cx * d->unk130 + d->x);
                    pos.vz = oz + (cz * d->unk130 + d->z);
                    z = RotTransPers(&pos, (s32 *)sxy, &D_800A2EFC, &D_800A3394);
                    D_800A326C = z;
                    if (z >= 0x20 && z < 0x13FE && !(D_800A3394 & 0xFFFE0000)) {
                        a = d->ang[k];
                        func_800296F8(8, 0x20, d->phase[k]);
                        size = func_800296F8(0x18, 0x38, d->phase[k]) * D_800A33B4 / D_800A326C;
                        sn = (D_800854C0[a & 0xFFF] * size) >> 12;
                        prim->y0 = sn + sxy[1];
                        cs = (D_800854C0[(a + 0x400) & 0xFFF] * size) >> 12;
                        prim->y1 = cs + sxy[1];
                        prim->y2 = sxy[1] - cs;
                        prim->y3 = sxy[1] - sn;
                        prim->x0 = sxy[0] - cs;
                        prim->x1 = sn + sxy[0];
                        prim->x2 = sxy[0] - sn;
                        prim->x3 = cs + sxy[0];
                        SetPolyFT4(prim);
                        SetShadeTex(prim, 0);
                        ph = d->phase[k];
                        m = (D_800854C0[d->fade[k]] * 0xFF) >> 12;
                        if (ph < 0x100) {
                            c = func_800296F8(0, m, ph * 16);
                        } else {
                            c = func_800296F8(m, 0, ph);
                        }
                        if (c > 0) {
                            *(s32 *)&prim->uv0 = D_801C0B08;
                            *(s32 *)&prim->uvt1 = D_801C0B2C;
                            *(s16 *)&prim->uv2 = D_801C0B10;
                            *(u16 *)&prim->uv3 = D_801C0B14;
                        } else {
                            *(s32 *)&prim->uv0 = D_801C0A54;
                            *(s32 *)&prim->uvt1 = D_801C0A74;
                            c = abs(c) / 2;
                            prim->uv2 = D_801C0A5C;
                            prim->uv3 = D_801C0A60;
                        }
                        SetSemiTrans(prim, 1);
                        prim->r0 = c;
                        prim->g0 = c;
                        prim->b0 = c;
                        D_800A326C = 0x400;
                        ot = D_800A32E4 + 0x400;
                        if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                            AddPrim(ot, prim++);
                        }
                    }
                }
            }
        } while (col-- != 0);
    } while (row-- != 0);
    i = 15;
    do {
        d->orbit[i] = (d->orbit[i] + 0x30) & 0xFFF;
        d->ang[i] = (d->ang[i] + d->spin[i]) & 0xFFF;
        if (d->phase[i] != -1) {
            d->phase[i] += 0x82;
        }
        if (d->phase[i] > 0x1000) {
            d->phase[i] = 0;
        }
    } while (i-- != 0);
    D_800A3374 = prim;
    PopMatrix();
    d->unk130 = 0xAA;
    d->unk132 = func_800296F8(-100, 400, d->unkA8);
    if (d->unkA8 < 0xFFF) {
        d->unkA8 += 0x10;
    }
    D_800A33B4 = 0x100;
    if (D_800A2F44 == 2) {
        D_800A34FC++;
        func_80021554();
    }
}
#endif

typedef struct {
    s16 pos[3];
    u8 pad6[0x22];
    s16 unk28[16];
    s16 unk48[16];
    s16 unk68[16];
    s16 unk88[16];
    s16 unkA8;
    s16 unkAA;
    s16 unkAC[16];
    s16 unkCC[16];
    s16 unkEC[16];
    s16 unk10C[16];
    s16 unk12C;
    s16 unk12E;
    s16 unk130;
    s16 unk132;
    s16 unk134;
    s16 unk136;
} Unk8004C97C_Data;

void func_8004C38C();

void func_8004C97C(s16 *pos) {
    Unk8003BA6C_Task *task;
    Unk8004C97C_Data *d;
    s16 i;

    task = func_80021264(func_8004C38C, 5, 0x138);
    if (task != NULL) {
        d = (Unk8004C97C_Data *)task->data;
        d->pos[0] = pos[0];
        d->pos[1] = pos[1];
        d->pos[2] = pos[2];
        i = 15;
        do {
            func_8001E9DC(0x1000);
            d->unk28[i] = func_8001E9DC(0x1000);
            d->unk12C = 0;
            d->unk12E = 0x20;
        } while (i--);
        i = 15;
        do {
            d->unk48[i] = func_8001E9DC(0x1000);
            d->unkAC[i] = func_8001E9DC(0x1000);
            d->unk10C[i] = func_8001E9DC(0x1000);
            d->unk68[i] = func_8001E9DC(0x80) - 0x40;
            d->unk88[i] = func_8001E9DC(0x1000);
        } while (i--);
        d->unkA8 = 0;
        d->unkAA = 0x1E;
        d->unk130 = 0x10;
        d->unk132 = 0x80;
        d->unk134 = 0x1E;
        d->unk136 = 0x200;
    }
}

typedef struct {
    SVECTOR pos[32];
    SVECTOR vel[32];
    SVECTOR origin;
    u8 pad208[8];
    SVECTOR dir;
    u8 unk218[32];
    s16 unk238;
    s16 unk23A;
    s16 unk23C;
    s16 unk23E;
    s16 unk240;
} Unk8004CAB0;

void func_8004CAB0(s16 i) {
    Unk8004CAB0 *d = (Unk8004CAB0 *)D_800A317C->vals;

    d->pos[i].vx = func_8001E9DC(8) - 4;
    d->pos[i].vy = func_8001E9DC(8) - 4;
    d->pos[i].vz = func_8001E9DC(8) - 4;
    d->vel[i].vx = -d->dir.vx >> 2;
    d->vel[i].vy = -d->dir.vy >> 2;
    d->vel[i].vz = -d->dir.vz >> 2;
    d->vel[i].vz = func_8001E9DC(16) + (s16)(d->vel[i].vz - 8);
    d->vel[i].vx = func_8001E9DC(16) + (s16)(d->vel[i].vx - 8);
    d->vel[i].vy = func_8001E9DC(16) + (s16)(d->vel[i].vy - 8);
    d->unk218[i] = 0xFF;
}

void func_8004CBB8(s16 i) {
    Unk8004CAB0 *d = (Unk8004CAB0 *)D_800A317C->vals;
    s16 j;
    s16 dx, dy, dz;

    j = func_8001E9DC(0x20);
    if (d->unk218[i] != 0) {
        d->pos[j].vx = d->pos[i].vx;
        d->pos[j].vy = d->pos[i].vy;
        d->pos[j].vz = d->pos[i].vz;
        dx = func_8001E9DC(0x20) - 0x10;
        dy = func_8001E9DC(0x20) - 0x10;
        dz = func_8001E9DC(0x20) - 0x10;
        d->vel[j].vx = dx + d->vel[i].vx;
        d->vel[j].vy = dy + d->vel[i].vy;
        d->vel[j].vz = dz + d->vel[i].vz;
        d->vel[i].vx -= dx;
        d->vel[i].vy -= dy;
        d->vel[i].vz -= dz;
        d->unk218[j] = d->unk218[i];
    }
}

extern void SetDrawMode();

void func_8004CCE8(void) {
    LINE_G2 *prim = D_800A3374;
    Unk8004CAB0 *d = (Unk8004CAB0 *)D_800A317C->vals;
    LINE_G2 *p;
    LINE_G2 *t;
    u32 *ot;
    s16 b;
    s16 i;

    PushMatrix();
    d->unk23A = 0;
    D_800A349C.vx = d->origin.vx - D_800A3194.vx;
    D_800A349C.vy = d->origin.vy - D_800A3194.vy;
    D_800A349C.vz = d->origin.vz - D_800A3194.vz;
    ApplyMatrix(&D_801C0B64, &D_800A349C, &D_801C1EC4);
    SetRotMatrix(&D_801C0B64);
    func_80070C9C(&D_801FB868, &D_801C1EC4);
    SetTransMatrix(&D_801FB868);
    D_800A326C = RotTransPers((SVECTOR *)&D_800A2A10, (s32 *)&prim->x1, &D_800A2EFC, &D_800A3394) >> 1;
    if (D_800A326C < 8 || D_800A326C >= 0x9FF || (D_800A3394 & ~0x1FFF) != 0) {
        PopMatrix();
        func_80021554();
        return;
    }
    i = 31;
    p = prim;
    do {
        if (d->unk218[i] != 0) {
            b = d->unk218[i];
            b -= 20;
            if (b < 0) {
                d->unk218[i] = 0;
            } else {
                d->unk218[i] = b;
                RotTransPers(&d->pos[i], (s32 *)&prim->x0, &D_800A2EFC, &D_800A3394);
                if (!(D_800A3394 & ~0x1FFF)) {
                    LoadAverageShort12(&d->pos[i], &d->vel[i], 0x1000, b * 16, &d->pos[i]);
                    d->vel[i].vy -= 2;
                    if (d->pos[i].vy < d->unk23C) {
                        d->vel[i].vy = (s16)func_8001E9DC(0x20);
                    }
                    RotTransPers(&d->pos[i], (s32 *)&prim->x1, &D_800A2EFC, &D_800A3394);
                    if (!(D_800A3394 & ~0x1FFF)) {
                        SetLineG2(prim);
                        SetSemiTrans(prim, 1);
                        p->r0 = 0;
                        p->g0 = 0;
                        p->b0 = 0;
                        p->r1 = b;
                        p->g1 = b >> 1;
                        p->b1 = b >> 2;
                        if (D_800A326C != 0) {
                            ot = D_800A32E4 + D_800A326C;
                            if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                                t = p;
                                p++;
                                prim++;
                                AddPrim(ot, t);
                            }
                        }
                        d->unk23A = -1;
                    }
                }
            }
        }
    } while (i--);
    p = prim;
    SetDrawMode(p, 1, 1, *(u16 *)((u8 *)D_800A3154 + 0x16), 0);
    ot = D_800A32E4 + D_800A326C;
    if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
        p = (LINE_G2 *)((u8 *)prim + 0xC);
        AddPrim(ot, prim);
    }
    D_800A3374 = p;
    func_8004CBB8((s16)func_8001E9DC(0x20));
    func_8004CBB8((s16)func_8001E9DC(0x20));
    if (d->unk238 != 0) {
        if (--d->unk238 == 0) {
            d->unk238 = (s16)func_8001E9DC(40) + 1;
            d->unk240 = (s16)func_8001E9DC(10) + 1;
        }
    }
    if (d->unk238 < d->unk240 && d->unk23E != 0) {
        func_8004CAB0((s16)func_8001E9DC(0x20));
        func_8004CAB0((s16)func_8001E9DC(0x20));
    }
    PopMatrix();
    if (d->unk23A == 0 && d->unk23E == 0) {
        func_80021554();
    }
}

typedef struct {
    char pad0[0x200];
    s16 x;
    s16 y;
    s16 z;
    char pad206[0xA];
    s16 dx;
    s16 dy;
    s16 dz;
    char pad216[0x22];
    s16 unk238;
    s16 unk23A;
    s16 unk23C;
    s16 unk23E;
    s16 unk240;
} Unk8004D15C;

extern void func_8004CAB0(s16 i);
extern void func_8004CCE8(void);

void func_8004D15C(void) {
    Unk8004D15C *d = (Unk8004D15C *)D_800A317C->vals;
    s16 i = 31;

    do {
        func_8004CAB0(i);
    } while (i--);
    d->unk238 = 1;
    d->unk23A = 0;
    d->unk23C = -0x400;
    d->unk240 = 1;
    D_800A317C->func = func_8004CCE8;
}

void func_8004D1D8(SVECTOR *pos, SVECTOR *dir, s16 arg2) {
    s32 params[8];
    Unk8003BA6C_Task *task;
    Unk8004D15C *d;

    params[0] = (s16)func_8001E9DC(3);
    params[1] = func_80050974(pos, 0x1000);
    params[2] = func_800508F0(pos) * 4;
    params[3] = 0x400;
    params[4] = 0;
    params[5] = 0;
    func_8004FB78(params);
    if ((s16)func_8001E9DC(0x100) > 0x80) {
        params[0] = (s16)func_8001E9DC(2) + 3;
        params[1] = func_80050974(pos, 0x1000);
        params[2] = func_800508F0(pos) * 4;
        params[3] = 0x400 - (s16)func_8001E9DC(0xC0);
        params[4] = 0;
        params[5] = 0;
        func_8004FB78(params);
    }
    task = func_80021264(func_8004D15C, 3, 0x242);
    if (task != NULL) {
        d = *(Unk8004D15C **)((u8 *)task + 0x1C);
        d->x = pos->vx;
        d->y = pos->vy;
        d->z = pos->vz;
        d->dx = dir->vx;
        d->dy = dir->vy;
        d->dz = dir->vz;
        d->unk23E = arg2;
    }
}

void func_8004D360(SVECTOR *v) {
    s16 x = v->vx;
    s16 y = v->vy;
    s16 z = v->vz;
    s32 len = SquareRoot0(x * x + y * y + z * z);

    if (len != 0) {
        x = (x << 12) / len;
        y = (y << 12) / len;
        z = (z << 12) / len;
        v->vx = x;
        v->vy = y;
        v->vz = z;
    } else {
        v->vx = 0;
        v->vy = 0x1000;
        v->vz = 0;
    }
}

typedef struct {
    SVECTOR *v[4];
} Unk8004D4A0;

void func_8004D4A0(Unk8004D4A0 *f, SVECTOR *out) {
    if (f->v[3] != (SVECTOR *)-1) {
        out->vx = (f->v[0]->vx + f->v[1]->vx + f->v[2]->vx + f->v[3]->vx) >> 2;
        out->vy = (f->v[0]->vy + f->v[1]->vy + f->v[2]->vy + f->v[3]->vy) >> 2;
        out->vz = (f->v[0]->vz + f->v[1]->vz + f->v[2]->vz + f->v[3]->vz) >> 2;
    } else {
        out->vx = (f->v[0]->vx + f->v[1]->vx + f->v[2]->vx) / 3;
        out->vy = (f->v[0]->vy + f->v[1]->vy + f->v[2]->vy) / 3;
        out->vz = (f->v[0]->vz + f->v[1]->vz + f->v[2]->vz) / 3;
    }
}

typedef struct {
    SVECTOR v[4];
} Unk8004D650_Piece;

typedef struct {
    Unk8004D650_Piece pieces[20];
    SVECTOR vel[20];
    u16 tex[20];
    s16 ground;
    s16 pad34A;
    VECTOR pos;
    u8 pad35C[8];
    u8 *model;
    s16 timer;
} Unk8004D650;

extern s16 D_800A333C;
extern SVECTOR D_800A34B4;

void func_8004D650(void) {
    Unk8004D650 *d = (Unk8004D650 *)D_800A317C->vals;
    s32 unused[4] = { 0x2000, 0x2000, 0x2000, 0 };
    Unk8002CE64_Prim *prim;
    Unk8002CE64_Prim *p;
    Unk8002CE64_Prim *t;
    s32 limit;
    Unk8004D650_Piece *e;
    SVECTOR *v;
    u16 *tex;
    u32 *ot;
    s32 x;
    s32 z;
    s16 c;
    s16 i;
    s16 k;

    i = 0;
    prim = D_800A3374;
    p = prim;
    x = d->pos.vx - D_800A3194.vx;
    z = d->pos.vz - D_800A3194.vz;
    limit = (s32)D_800A8078[D_800A333C].unk2874;
    PushMatrix();
    D_800A349C.vx = x;
    D_800A349C.vy = d->pos.vy - D_800A3194.vy;
    limit -= 0x320;
    D_800A349C.vz = z;
    SetRotMatrix(&D_801C0B64);
    SetTransMatrix(&D_801C0B64);
    e = d->pieces;
    do {
        D_800A326C = RotTransPers4(&e->v[0], &e->v[1], &e->v[2], &e->v[3], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &D_800A2EFC, &D_800A3394);
        if ((s32)prim < limit) {
            D_800A326C = func_800293A4();
            if ((D_800A3394 & 0xFFFFE000) == 0 && D_800A326C > 0x20 && D_800A326C < 0x9FF) {
                tex = (u16 *)((u8 *)D_800A3154 + d->tex[i]);
                *(u32 *)&p->uv0 = *(u32 *)tex;
                *(u32 *)&p->uv1 = *(u32 *)(tex + 10);
                p->uv2 = tex[4];
                *(s16 *)&p->uv3 = tex[6];
                if (D_800A326C > D_800A2A22) {
                    c = (0x100 - (D_800A326C - D_800A2A22)) >> 1;
                    if (c > 0x80) {
                        c = 0x80;
                    }
                } else {
                    c = 0x80;
                }
                if (c > 0) {
                    setlen(p, 9);
                    setcode(p, 0x2C);
                    p->r0 = c;
                    p->g0 = c;
                    p->b0 = c;
                    ot = D_800A32E4 + D_800A326C;
                    if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                        t = p;
                        p++;
                        prim++;
                        AddPrim(ot, t);
                    }
                }
            }
        }
        D_800A34B4.vx = e->v[0].vx;
        D_800A34B4.vy = e->v[0].vy;
        D_800A34B4.vz = e->v[0].vz;
        func_8004D360(&D_800A34B4);
        k = 4;
        while (k--) {
            v = &e->v[k];
            v->vx += d->vel[i].vx;
            v->vy += v->pad;
            v->vz += d->vel[i].vz;
            v->pad -= 8;
            if (v->vy < d->ground) {
                v->pad = ABS(v->pad) >> 1;
                v->vy = d->ground;
            }
        }
        i++;
        e++;
    } while (i < 20);
    D_800A3374 = prim;
    PopMatrix();
    if (++d->timer > 0x40) {
        func_80021554();
    }
}

extern void func_8004D650(void);
extern s32 D_801D70F0[];
extern s16 func_80023E80(void *obj, s32 *a, s32 *b);
extern struct Task *func_80021358(void (*fn)(), s16 flags, s16 size);

typedef struct {
    SVECTOR *v[4];
    u16 tex;
    s16 flags;
} Unk8004DA48_Face;

typedef struct {
    u8 pad0[6];
    s16 nfaces;
    Unk8004DA48_Face faces[1];
} Unk8004DA48_Model;

void func_8004DA48(pos, rot, model, vx, vy, vz, scale, speed, tilt)
Unk8002A35C *pos;
s16 *rot;
s32 model;
s16 vx;
s16 vy;
s16 vz;
s32 scale;
s16 speed;
s32 tilt;
{
    VECTOR out;
    VECTOR sc;
    SVECTOR dir;
    s32 tmp;
    Unk8004D650 *d;
    Unk8004DA48_Face *f;
    SVECTOR **v;
    s32 idx;
    s16 i, k, sp;

    v = (SVECTOR **)func_80021358(func_8004D650, 3, 0x36C);
    if (v == NULL) {
        return;
    }
    i = 19;
    PushMatrix();
    dir.vx = rot[0];
    dir.vy = -(tilt + rot[1]);
    dir.vz = rot[2];
    func_80023660(&dir, &D_801FB868);
    sc.vx = (s16)scale;
    sc.vy = (s16)scale;
    sc.vz = (s16)scale;
    ScaleMatrix(&D_801FB868, &sc);
    d = (Unk8004D650 *)((struct Task *)v)->vals;
    d->pos.vx = pos->x;
    d->pos.vy = pos->y;
    d->pos.vz = pos->z;
    d->ground = func_80023E80(pos, &tmp, &tmp);
    d->timer = 0;
    d->model = (u8 *)D_801D70F0[(s16)model];
    do {
        do {
            idx = func_8001E9DC(((Unk8004DA48_Model *)d->model)->nfaces);
        } while ((((Unk8004DA48_Model *)d->model)->faces[(s16)idx].flags & 0x1F) >= 9 ||
                 (((Unk8004DA48_Model *)d->model)->faces[(s16)idx].flags & 2) ||
                 ((Unk8004DA48_Model *)d->model)->faces[(s16)idx].v[3] == (SVECTOR *)-1);
        f = &((Unk8004DA48_Model *)d->model)->faces[(s16)idx];
        v = f->v;
        func_8004D4A0((Unk8004D4A0 *)v, &dir);
        func_8004D360(&dir);
        for (k = 0; k < 4; k++) {
            ApplyMatrix(&D_801FB868, *v++, &out);
            d->pieces[i].v[k].vx = out.vx + pos->x;
            d->pieces[i].v[k].vy = out.vy + pos->y;
            d->pieces[i].v[k].vz = out.vz + pos->z;
        }
        d->tex[i] = ((Unk8004DA48_Model *)d->model)->faces[(s16)idx].tex;
        sp = speed + func_8001E9DC(speed);
        d->vel[i].vx = vx + ((dir.vx * sp) >> 12);
        d->vel[i].vy = vy + ((dir.vy * sp) >> 12);
        d->vel[i].vz = vz + ((dir.vz * sp) >> 12);
        k = 3;
        do {
            d->pieces[i].v[k].pad = d->vel[i].vy + func_8001E9DC(10);
        } while (k--);
    } while (i--);
    PopMatrix();
}

void func_8004DDB4(u8 *a, u8 *b, s16 t, u8 *out) {
    out[0] = func_800296F8(a[0], b[0], t);
    out[1] = func_800296F8(a[1], b[1], t);
}

typedef struct {
    SVECTOR *v[4];
    u16 unk10;
    u16 flags;
} Unk8004DE24_Face;

typedef struct {
    SVECTOR *p[4];
    u16 unk10;
    u16 unk12;
} Unk8004DE24_Quad;

extern void RotTransSV(SVECTOR *v, SVECTOR *out, s32 *flag);
extern void func_8004E570(Unk8004DE24_Quad *q, s32 y, s32 arg2);

void func_8004DE24(Unk80032344 *obj, s16 arg1) {
    Unk8004DE24_Face *f;
    Unk8004DE24_Quad q;
    SVECTOR v[4];
    SVECTOR unused[2];

    PushMatrix();
    RotMatrix(&obj->rot, &D_801FB868);
    ScaleMatrix(&D_801FB868, &obj->scale);
    SetRotMatrix(&D_801FB868);
    D_801C1EC4.vx = obj->pos.vx;
    D_801C1EC4.vy = obj->pos.vy;
    D_801C1EC4.vz = obj->pos.vz;
    func_80070C9C(&D_801FB868, &D_801C1EC4);
    SetTransMatrix(&D_801FB868);
    f = (Unk8004DE24_Face *)(obj->data + 8);
    q.p[0] = &v[0];
    q.p[1] = &v[1];
    q.p[2] = &v[2];
    q.p[3] = &v[3];
    do {
        if ((s32)f->v[3] != -1) {
            RotTransSV(f->v[0], &v[0], &D_800A3394);
            RotTransSV(f->v[1], &v[1], &D_800A3394);
            RotTransSV(f->v[2], &v[2], &D_800A3394);
            RotTransSV(f->v[3], &v[3], &D_800A3394);
            q.unk10 = f->unk10;
            q.unk12 = f->flags;
            func_8004E570(&q, obj->pos.vy, arg1);
        }
    } while (!((f++)->flags & 0x80));
    PopMatrix();
    SetRotMatrix(&D_801C0B64);
    SetTransMatrix(&D_801C0B64);
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 vals[64];
} Unk8004DFD0_Data;

extern void *D_801F7D7C;
extern void func_8004E04C();

void func_8004DFD0(void) {
    void *task;
    Unk8004DFD0_Data *data;
    s16 i;

    task = func_80021358(func_8004E04C, 1, 0x86);
    if (task != NULL) {
        D_801F7D7C = task;
        data = *(Unk8004DFD0_Data **)((u8 *)task + 0x1C);
        data->unk0 = 0;
        data->unk2 = 0;
        data->unk4 = 0;
        for (i = 0; i < 64; i++) {
            data->vals[i] = 0;
        }
    }
}

typedef struct {
    SVECTOR pos;
    SVECTOR v[4];
    u8 u0, v0;
    u8 u1, v1;
    u8 u3, v3;
    u8 u2, v2;
    u16 tpage;
    u16 clut;
    SVECTOR rot;
    s16 drx, dry, drz;
    s16 pad42;
    s16 vx, vy, vz;
    s16 pad4A;
    s16 bounces;
    s16 floor;
} Unk8004E04C_Piece;

typedef struct {
    Unk8004E04C_Piece piece[4];
} Unk8004E04C_Debris;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
    u8 u0, v0;
    u16 clut;
    s32 xy1;
    u8 u1, v1;
    u16 tpage;
    s32 xy2;
    u8 u2, v2;
    u16 pad1E;
    s32 xy3;
    u8 u3, v3;
    u16 pad26;
} Unk8004E04C_Prim;

typedef struct {
    s16 count;
    u8 pad2[4];
    s16 active[64];
} Unk8004E04C;

extern Unk8004E04C_Debris D_801D20F0[];
extern SVECTOR D_800A3194;
extern SVECTOR D_800A349C;
extern MATRIX D_801C0B64;
extern VECTOR D_801C1EC4;
extern MATRIX D_801FB868;

void func_8004E04C(void) {
    Unk8004E04C *d = (Unk8004E04C *)D_800A317C->vals;
    Unk8004E04C_Prim *prim = D_800A3374;
    Unk8004E04C_Debris *deb;
    Unk8004E04C_Piece *p;
    s32 limit;
    s16 visible;
    s16 c;
    s16 i;
    s16 k;
    s16 n;
    u32 *ot;

    if (d->count == 0) {
        return;
    }
    limit = D_800AA8EC[D_800A333C].end;
    PushMatrix();
    limit -= 0x320;
    for (n = 64, i = 0; n != 0;) {
        if (d->active[i] == 0) {
            n--;
            i++;
            continue;
        }
        deb = &D_801D20F0[i];
        visible = 0;
        k = 4;
        while (k--) {
            p = &deb->piece[k];
            if (p->bounces < 2) {
                D_800A349C.vx = p->pos.vx - D_800A3194.vx;
                D_800A349C.vy = p->pos.vy - D_800A3194.vy;
                D_800A349C.vz = p->pos.vz - D_800A3194.vz;
                ApplyMatrix(&D_801C0B64, &D_800A349C, &D_801C1EC4);
                func_80023660(&p->rot, &D_801FB868);
                MulMatrix2(&D_801C0B64, &D_801FB868);
                SetRotMatrix(&D_801FB868);
                func_80070C9C(&D_801FB868, &D_801C1EC4);
                SetTransMatrix(&D_801FB868);
                if ((s32)prim < limit) {
                    D_800A326C = (RotTransPers4(&p->v[0], &p->v[1], &p->v[2], &p->v[3], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &D_800A2EFC, &D_800A3394) - 0xA0) >> 1;
                    if (D_800A326C > 8 && D_800A326C < 0x9FF && !(D_800A3394 & 0xFFFFE000)) {
                        prim->u0 = p->u0;
                        prim->v0 = p->v0;
                        prim->u1 = p->u1;
                        prim->v1 = p->v1;
                        prim->u3 = p->u3;
                        prim->v3 = p->v3;
                        prim->u2 = p->u2;
                        prim->v2 = p->v2;
                        prim->clut = p->clut;
                        visible = -1;
                        prim->tpage = p->tpage;
                        if (D_800A326C > D_800A2A22) {
                            c = (0x100 - (D_800A326C - D_800A2A22)) >> 1;
                            if (c > 0x80) {
                                c = 0x80;
                            }
                        } else {
                            c = 0x80;
                        }
                        if (c > 0) {
                            prim->r0 = c;
                            prim->g0 = c;
                            prim->b0 = c;
                            setlen(prim, 9);
                            setcode(prim, 0x2C);
                            ot = D_800A32E4 + D_800A326C;
                            if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                                AddPrim(ot, prim++);
                            }
                        }
                    }
                }
                p = &deb->piece[k];
                p->pos.vy += p->vy;
                p->pos.vx += p->vx;
                p->pos.vz += p->vz;
                if (p->pos.vy < p->floor) {
                    p->vy = func_8001E9DC(0x30);
                    p->vx = func_8001E9DC(0x30) - 0x18;
                    p->vz = func_8001E9DC(0x30) - 0x18;
                    p->drx = func_8001E9DC(0x100) - 0x80;
                    p->dry = func_8001E9DC(0x100) - 0x80;
                    p->drz = func_8001E9DC(0x100) - 0x80;
                    p->pos.vy = p->floor;
                    p->bounces++;
                }
                p->vy -= 4;
                p->rot.vx += p->drx;
                p->rot.vy += p->dry;
                p->rot.vz += p->drz;
            }
        }
        if (!visible) {
            d->active[i] = 0;
            d->count--;
        }
        i++;
        n--;
    }
    PopMatrix();
    D_800A3374 = prim;
}

// NON_MATCHING: registers only: the j counter and piece pointer swap t0/t1 (so the j*8 index uses a1/a2 the other way), and the two param copies (a1 to s7, a2 to s8) come in the opposite order. Old-style s16 floor / s32 vy params and no tex local freed the saved registers and the stack frame
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1_2", func_8004E570);
#else
typedef struct {
    u8 c[4];
} Unk8004E570_Init;

extern Unk8004E570_Init D_800A2ADC;
extern VECTOR D_801F74C0;
extern u8 D_80080DA0[4][4];

void func_8004E570(q, floor, vy)
Unk8004DE24_Quad *q;
s16 floor;
s32 vy;
{
    Unk8004E04C *d = (Unk8004E04C *)((struct Task *)D_801F7D7C)->vals;
    SVECTOR pts[9];
    u8 uv[9][2];
    u16 t[7];
    Unk8004E570_Init unused = D_800A2ADC;
    Unk8004E04C_Debris *deb;
    SVECTOR *pt;
    u16 idx;
    s16 type;
    s16 i;
    s16 j;
    s16 n;

    if (d->count >= 0x40) {
        return;
    }
    if (q->p[3] == (SVECTOR *)-1) {
        return;
    }
    deb = NULL;
    if (q->p[3] == q->p[2]) {
        return;
    }
    for (i = 0; i < 0x40; i++) {
        if (d->active[i] == 0) {
            deb = &D_801D20F0[i];
            d->count++;
            d->active[i] = -1;
            break;
        }
    }
    if (deb == NULL) {
        return;
    }
    i = 6;
    do {
        t[i] = func_8001E9DC(0x800) + 0x400;
    } while (i--);
    pts[0].vx = q->p[3]->vx;
    pts[0].vy = q->p[3]->vy;
    pts[0].vz = q->p[3]->vz;
    pts[2].vx = q->p[2]->vx;
    pts[2].vy = q->p[2]->vy;
    pts[2].vz = q->p[2]->vz;
    pts[8].vx = q->p[1]->vx;
    pts[8].vy = q->p[1]->vy;
    pts[8].vz = q->p[1]->vz;
    pts[6].vx = q->p[0]->vx;
    pts[6].vy = q->p[0]->vy;
    pts[6].vz = q->p[0]->vz;
    func_800241BC(&pts[0].vx, &pts[2].vx, t[0], &pts[1].vx);
    func_800241BC(&pts[0].vx, &pts[6].vx, t[1], &pts[3].vx);
    func_800241BC(&pts[2].vx, &pts[8].vx, t[2], &pts[5].vx);
    func_800241BC(&pts[6].vx, &pts[8].vx, t[3], &pts[7].vx);
    func_800241BC(&pts[0].vx, &pts[8].vx, t[4], &D_800A34B4.vx);
    func_800241BC(&pts[2].vx, &pts[6].vx, t[5], &D_800A3544.vx);
    func_800241BC(&D_800A34B4.vx, &D_800A3544.vx, t[6], &pts[4].vx);
    idx = q->unk10 / 44U;
    type = q->unk12 & 0x1F;
    switch (type) {
    case 0xB:
    case 0xE:
    case 0xF:
    case 0x11:
        uv[2][0] = ((u8 *)D_800A3154 + idx * 0x2C)[0];
        uv[2][1] = ((u8 *)D_800A3154 + idx * 0x2C)[1];
        uv[0][0] = ((u8 *)D_800A3154 + idx * 0x2C)[4];
        uv[0][1] = ((u8 *)D_800A3154 + idx * 0x2C)[5];
        uv[6][0] = ((u8 *)D_800A3154 + idx * 0x2C)[0xC];
        uv[6][1] = ((u8 *)D_800A3154 + idx * 0x2C)[0xD];
        uv[8][0] = ((u8 *)D_800A3154 + idx * 0x2C)[8];
        uv[8][1] = ((u8 *)D_800A3154 + idx * 0x2C)[9];
        break;
    default:
        uv[0][0] = ((u8 *)D_800A3154 + idx * 0x2C)[0];
        uv[0][1] = ((u8 *)D_800A3154 + idx * 0x2C)[1];
        uv[2][0] = ((u8 *)D_800A3154 + idx * 0x2C)[4];
        uv[2][1] = ((u8 *)D_800A3154 + idx * 0x2C)[5];
        uv[8][0] = ((u8 *)D_800A3154 + idx * 0x2C)[0xC];
        uv[8][1] = ((u8 *)D_800A3154 + idx * 0x2C)[0xD];
        uv[6][0] = ((u8 *)D_800A3154 + idx * 0x2C)[8];
        uv[6][1] = ((u8 *)D_800A3154 + idx * 0x2C)[9];
        break;
    }
    func_8004DDB4(((u8 *)D_800A3154 + idx * 0x2C), ((u8 *)D_800A3154 + idx * 0x2C) + 4, t[0], uv[1]);
    func_8004DDB4(((u8 *)D_800A3154 + idx * 0x2C), ((u8 *)D_800A3154 + idx * 0x2C) + 8, t[1], uv[3]);
    func_8004DDB4(((u8 *)D_800A3154 + idx * 0x2C) + 4, ((u8 *)D_800A3154 + idx * 0x2C) + 0xC, t[2], uv[5]);
    func_8004DDB4(((u8 *)D_800A3154 + idx * 0x2C) + 8, ((u8 *)D_800A3154 + idx * 0x2C) + 0xC, t[3], uv[7]);
    func_8004DDB4(((u8 *)D_800A3154 + idx * 0x2C), ((u8 *)D_800A3154 + idx * 0x2C) + 0xC, t[4], (u8 *)&D_800A34B4);
    func_8004DDB4(((u8 *)D_800A3154 + idx * 0x2C) + 4, ((u8 *)D_800A3154 + idx * 0x2C) + 8, t[5], (u8 *)&D_800A3544);
    func_8004DDB4((u8 *)&D_800A34B4, (u8 *)&D_800A3544, t[6], uv[4]);
    i = 3;
    do {
        D_801F74C0.vx = 0;
        D_801F74C0.vy = 0;
        D_801F74C0.vz = 0;
        j = 3;
        do {
            n = D_80080DA0[i][j];
            D_801F74C0.vx += pts[n].vx;
            D_801F74C0.vy += pts[n].vy;
            D_801F74C0.vz += pts[n].vz;
        } while (j--);
        D_801F74C0.vx >>= 2;
        D_801F74C0.vy >>= 2;
        D_801F74C0.vz >>= 2;
        deb->piece[i].pos.vx = D_801F74C0.vx;
        deb->piece[i].pos.vy = D_801F74C0.vy;
        deb->piece[i].pos.vz = D_801F74C0.vz;
        D_800A34B4.vx = D_801F74C0.vx;
        D_800A34B4.vy = D_801F74C0.vy;
        D_800A34B4.vz = D_801F74C0.vz;
        deb->piece[i].floor = floor;
        j = 3;
        do {
            n = D_80080DA0[i][j];
            deb->piece[i].v[j].vx = pts[n].vx - deb->piece[i].pos.vx;
            deb->piece[i].v[j].vy = pts[n].vy - deb->piece[i].pos.vy;
            deb->piece[i].v[j].vz = pts[n].vz - deb->piece[i].pos.vz;
            (&deb->piece[i].u0)[j * 2] = uv[n][0];
            (&deb->piece[i].u0)[j * 2 + 1] = uv[n][1];
        } while (j--);
        deb->piece[i].tpage = *(u16 *)((u8 *)D_800A3154 + idx * 0x2C + 6);
        deb->piece[i].clut = ((u16 *)((u8 *)D_800A3154 + idx * 0x2C + 0x1C))[((s8 *)&q->unk12)[1]];
        deb->piece[i].rot.vx = 0;
        deb->piece[i].rot.vy = 0;
        deb->piece[i].rot.vz = 0;
        deb->piece[i].drx = func_8001E9DC(0x20) - 0x10;
        deb->piece[i].dry = func_8001E9DC(0x20) - 0x10;
        deb->piece[i].drz = func_8001E9DC(0x20) - 0x10;
        deb->piece[i].vx = 0;
        deb->piece[i].vy = vy - func_8001E9DC(0x10);
        deb->piece[i].vz = 0;
        deb->piece[i].bounces = 0;
    } while (i--);
}
#endif

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1_2", D_800A2ADC);

u16 D_800A2AE0 = 0;

void func_8004ED2C(s16 *angle, s16 *speed) {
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

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} Unk8004F364_Pt;

typedef struct {
    Unk8002A35C pos;
    u8 pad6[2];
    Unk8004F364_Pt pts[8];
    u8 pad48[0x44];
    s32 unk8C;
    s16 unk90[8];
    s16 pad9[8];
    s16 unkB0[16];
    s16 unkD0[16];
    s16 padF0;
    s16 unkF2;
    s16 padF4[2];
    s16 unkF8;
    s16 unkFA[8];
    s16 unk10A;
} Unk8004F364;

// NON_MATCHING: obj/x/zz saved registers rotated (obj s1 vs s2, x/z s2 vs s0, ptr s0 vs s1); k's (s16) extension lands after the call branch; x lh uses a3 temp. x and z are one variable and zz/prim ptr share a register as in the original; c is s32 (an s16 c cost an 8-byte spill slot)
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1_2", func_8004EDB0);
#else
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u16 uv0;
    u16 clut;
    s16 x1, y1;
    u32 uvt1;
    s16 x2, y2;
    u16 uv2;
    u16 pad1E;
    s16 x3, y3;
    u16 uv3;
    u16 pad26;
} Unk8004EDB0_Prim;

void func_8004EDB0(void) {
    Unk8004F364 *obj = (Unk8004F364 *)D_800A317C->vals;
    Unk8004EDB0_Prim *prim = D_800A3374;
    s32 limit = D_800AA8EC[D_800A333C].end;
    s32 x = obj->pos.x - D_800A3194.vx;
    s32 zz = obj->pos.z - D_800A3194.vz;
    s16 sxy[2];
    VECTOR v;
    u8 *tex;
    u32 *ot;
    s32 ax;
    s32 vzv;
    s32 r;
    s32 c;
    s16 k;
    s16 i;

    limit -= 0x50;
    D_800A317C->unk28 = 0xFF;
    D_800A317C->unk29 = 0xFF;
    D_800A317C->unk2A = 0xFF;
    PushMatrix();
    D_800A349C.vx = x;
    D_800A349C.vz = zz;
    D_800A349C.vy = obj->pos.y - D_800A3194.vy;
    ApplyMatrix(&D_801C0B64, &D_800A349C, &D_801C1EC4);
    SetRotMatrix(&D_801C0B64);
    func_80070C9C(&D_801FB868, &D_801C1EC4);
    SetTransMatrix(&D_801FB868);
    RotTrans((SVECTOR *)&D_800A2A10, &v, &D_800A3394);
    ax = v.vx;
    vzv = v.vz;
    if (ax < 0) {
        ax = -ax;
    }
    if (vzv >= ax && vzv >= 0x20) {
        i = 7;
        do {
            if (obj->unk90[i] < 0x40 && obj->unkFA[i] == 0) {
                obj->pts[i].y += 0x10 + (obj->unk90[i] >> 1);
                x = RotTransPers((SVECTOR *)&obj->pts[i], (s32 *)sxy, &D_800A2EFC, &D_800A3394) * 4;
                if (x > 0x50 && x < 0x27D8) {
                    if ((u16)(sxy[1] + 0x1F) < 0x11F && sxy[1] < 0xC00) {
                        r = ((obj->unk90[i] * 8 + 0xFA) << 8) / x;
                        if ((s32)prim < limit) {
                            prim->x0 = sxy[0] - r + (obj->unkB0[(i & 7) + 0] >> 4);
                            prim->y0 = sxy[1] - r + (obj->unkB0[(i & 7) + 1] >> 4);
                            prim->x1 = sxy[0] + r + (obj->unkB0[(i & 7) + 2] >> 4);
                            prim->y1 = sxy[1] - r + (obj->unkB0[(i & 7) + 3] >> 4);
                            prim->x3 = sxy[0] + r + (obj->unkB0[(i & 7) + 4] >> 4);
                            prim->y3 = sxy[1] + r + (obj->unkB0[(i & 7) + 5] >> 4);
                            prim->x2 = sxy[0] - r + (obj->unkB0[(i & 7) + 6] >> 4);
                            prim->y2 = sxy[1] + r + (obj->unkB0[(i & 7) + 7] >> 4);
                            tex = (u8 *)D_800A3154 + 0xBDC;
                            *(u32 *)&prim->uv0 = *(u32 *)(tex + 0);
                            prim->uvt1 = *(u32 *)(tex + 0x10);
                            prim->uv2 = *(u16 *)(tex + 8);
                            prim->uv3 = *(u16 *)(tex + 0xC);
                            setlen(prim, 9);
                            prim->code = 0x2E;
                            c = obj->unk90[i];
                            if (c < 0x10) {
                                c *= 8;
                            } else {
                                c = 0x40 - c;
                                if (c < 0x10) {
                                    c *= 8;
                                } else {
                                    c = 0x80;
                                }
                            }
                            if ((s16)c > 0x80) {
                                c = 0x80;
                            }
                            prim->code &= ~1;
                            prim->r0 = c;
                            prim->g0 = c;
                            prim->b0 = c;
                            prim->code |= 2;
                            ot = &D_800A32E4[x >> 3];
                            if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                                AddPrim(ot, prim);
                            }
                            prim++;
                        }
                    }
                }
                obj->unk90[i]++;
            }
        } while (i-- != 0);
        D_800A3374 = prim;
        if (((Unk800584A4 *)obj->unk8C)->unk2A == 0) {
            obj->unkF8 = 0;
        }
        obj->unkF8--;
        func_8004ED2C(obj->unkB0, obj->unkD0);
        k = func_8001E9DC(8);
        if (obj->unkF2 != 0) {
            obj->unkF2--;
        } else if (obj->unk90[k] == 0x40) {
            if (obj->unkF8 > 0) {
                obj->unkF2 = 8;
                obj->unk90[k] = 0;
                obj->pts[k].x = func_8001E9DC(0x40) - 0x20;
                obj->pts[k].y = func_8001E9DC(0x40) - 0x20;
                obj->pts[k].z = func_8001E9DC(0x40) - 0x20;
            } else {
                obj->unkF2 = 8;
                obj->unk90[k] = 0;
                obj->unkFA[k] = 1;
                if (++obj->unk10A == 8) {
                    func_80021554();
                }
            }
        }
    }
    PopMatrix();
}
#endif

extern void func_8004EDB0();

void func_8004F364(Unk8002A35C *pos, s32 arg1) {
    struct Task *task = func_80021358(func_8004EDB0, 3, sizeof(Unk8004F364));
    Unk8004F364 *data;
    s16 i;

    if (task != NULL) {
        data = (Unk8004F364 *)task->vals;
        data->pos.x = pos->x;
        data->pos.y = pos->y;
        data->pos.z = pos->z;
        i = 15;
        do {
            data->unkB0[i] = func_8001E9DC(180);
            data->unkD0[i] = 0;
        } while (i-- != 0);
        i = 7;
        do {
            data->unk90[i] = 0x40;
            data->pts[i].x = func_8001E9DC(0x40) - 0x20;
            data->pts[i].z = func_8001E9DC(0x40) - 0x20;
            data->pts[i].y = i * 8;
            data->unkFA[i] = 0;
        } while (i-- != 0);
        data->unkF2 = 0;
        data->unkF8 = func_8001E9DC(0x100) + 0x180;
        data->unk10A = 0;
        data->unk8C = arg1;
    }
}

typedef struct {
    SVECTOR v[9][5];
    SVECTOR pos;
    s16 unk170;
    s16 unk172;
    s16 unk174;
    s16 unk176;
    s16 unk178;
    u8 pad17A[2];
    s32 unk17C;
    s16 unk180;
    u8 pad182[2];
} Unk8004FA1C;

s16 func_8004F498(Unk8004FA1C *obj, s16 dstep, s16 step, s16 y) {
    s16 i;
    s16 j;
    s16 k;
    s16 r;
    s16 prev;
    s32 x;
    s32 z;

    for (i = 0; i < 5; i++) {
        r = i * 250 + 0x80;
        j = 8;
        do {
            k = j;
            if (j == 8) {
                k = 0;
            }
            k *= 2;
            r -= 0x20;
            x = D_800854C0[(k * 0x200) & 0xFFF] * r;
            z = D_800854C0[(k * 0x200 + 0x400) & 0xFFF] * r;
            obj->v[j][i].vx = (x >> 12) + obj->pos.vx;
            obj->v[j][i].vz = (z >> 12) + obj->pos.vz;
            obj->v[j][i].vy = y + func_8001E9DC(0x40);
        } while (j-- != 0);
        prev = y;
        y -= step;
        step += dstep;
    }
    return prev;
}

typedef struct {
    u8 pad0[3];
    u8 len;
    u8 r0, g0, b0, code;
    s32 xy0;
    u32 uvc0;
    s32 xy1;
    u32 uvt1;
    s32 xy2;
    u16 uv2;
    u16 pad1E;
    s32 xy3;
    u16 uv3;
    u16 pad26;
} Unk8004F634_Prim;

typedef struct {
    u8 pad0[0x84];
    u8 u0, v0;
    u16 clut;
    u8 u1, v1;
    u16 pad8A;
    u8 u2, v2;
    u16 pad8E;
    u8 u3, v3;
    u16 pad92;
    u8 u4, v4;
    u16 pad96;
    u8 u5, v5;
    u16 tpage;
} Unk8004F634_Tex;

extern int func_80050158(int id, int volume, int pan);
extern int func_80050358(int handle);

void func_8004F634(void) {
    Unk8004FA1C *obj = (Unk8004FA1C *)D_800A317C->vals;
    Unk8002CE64_Prim *prim = D_800A3374;
    s32 params[6];
    s16 vol;
    s16 pan;
    s16 i;
    s16 j;
    u16 *tex;
    u32 *ot;
    s32 z;

    vol = func_80050974(&obj->pos, 0x2000);
    pan = func_800508F0(&obj->pos);
    if (vol < 0x800) {
        vol = 0x800;
    }
    func_80050158(obj->unk17C, vol, pan);
    if (obj->unk172 != 0) {
        i = func_8004F498(obj, obj->unk174, 0, obj->unk176);
        if (i < obj->unk178) {
            obj->unk172 = 0;
        } else {
            obj->unk174 += 0x10;
        }
    }
    if (obj->unk180 != 0) {
        func_8004F498(obj, obj->unk174, 0, obj->unk176);
        obj->unk176 -= 0x40;
        if (obj->unk176 < obj->unk178) {
            func_80021554();
        }
    }
    SetRotMatrix(&D_801C0B64);
    SetTransMatrix(&D_801C0B64);
    i = 0x1F - ((D_800A30DC * 2) & 0x1F);
    ((u8 *)D_800A3154)[0x85] = i;
    ((u8 *)D_800A3154)[0x95] = i;
    ((u8 *)D_800A3154)[0x99] = i;
    ((u8 *)D_800A3154)[0x89] = i;
    ((u8 *)D_800A3154)[0x8D] = i + 0x1F;
    ((u8 *)D_800A3154)[0x91] = i + 0x1F;
    i = 3;
    do {
        j = 8;
        while (j--) {
            D_800A326C = z = RotTransPers4(&obj->v[j][i], &obj->v[j + 1][i], &obj->v[j + 1][i + 1], &obj->v[j][i + 1], &prim->xy0, &prim->xy1, &prim->xy3, &prim->xy2, &D_800A2EFC, &D_800A3394);
            if ((z > 0x20 & !(D_800A3394 & 0xFFFFE000)) && z < 0xBE8) {
                tex = (u16 *)((u8 *)D_800A3154 + 0x84);
                *(u32 *)&prim->uv0 = *(u32 *)tex;
                *(u32 *)&prim->uv1 = *(u32 *)(tex + 10);
                prim->uv2 = tex[4];
                *(s16 *)&prim->uv3 = tex[6];
                setlen(prim, 9);
                setcode(prim, 0x2C);
                prim->r0 = 0x20;
                prim->g0 = 0x20;
                prim->b0 = 0x20;
                prim->code |= 2;
                ot = D_800A32E4 + (D_800A326C >> 1);
                if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                    AddPrim(ot, prim);
                }
                prim++;
            }
        }
    } while (i--);
    if (--obj->unk170 <= 0) {
        obj->unk170 = 3000;
        func_80050358(obj->unk17C);
        params[0] = 0x15;
        params[1] = vol;
        params[2] = func_800508F0(&obj->pos) * 4;
        params[3] = 0x400;
        params[4] = 0;
        params[5] = 0;
        obj->unk17C = func_8004FB78(params);
        obj->unk180 = -1;
    }
    D_800A3374 = prim;
}

extern void func_8004F634();
extern s16 func_80023E80(void *obj, s32 *a, s32 *b);

void func_8004FA1C(SVECTOR *pos) {
    Unk8003BA6C_Task *task;
    Unk8004FA1C *p;
    s32 params[6];
    s32 tmp;

    task = func_80021264(func_8004F634, 3, sizeof(Unk8004FA1C));
    if (task != NULL) {
        p = (Unk8004FA1C *)task->data;
        p->pos.vx = pos->vx;
        p->pos.vy = pos->vy;
        p->pos.vz = pos->vz;
        p->unk178 = func_80023E80(&p->pos, &tmp, &tmp);
        p->unk176 = 0xE00;
        p->unk172 = -1;
        p->unk180 = 0;
        p->unk174 = 0x40;
        p->unk170 = 600;
        func_8004F498(p, p->unk174, 0x40, p->unk176);
        params[0] = 0x14;
        params[1] = 0x2000;
        params[2] = func_800508F0(&p->pos) * 4;
        params[3] = 0x400;
        params[4] = 0;
        params[5] = 0;
        p->unk17C = func_8004FB78(params);
    }
}

extern u16 D_800A33DC;

u16 func_8004FB10(void) {
    D_800A33DC++;
    return D_800A33DC;
}

typedef struct {
    u16 unk0;
    short unk2;
    short unk4;
    u16 id;
    short left;
    short right;
} VoiceState;

extern VoiceState D_801C1F14[];

void func_8004FB38(void) {
    VoiceState *v = D_801C1F14;
    s32 i;

    for (i = 0; i < 24; v++, i++) {
        v->unk0 = 0;
        v->unk2 = 0;
        v->id = 0;
    }
    D_800A33DC = 0;
}

typedef struct {
    s32 addr;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u16 unkA;
    u16 unkC;
    u8 unkE;
    u8 padF;
    u16 unk10;
    u16 unk12;
    u16 unk14;
    u16 unk16;
    u16 unk18;
    u16 unk1A;
    u16 unk1C;
    u16 unk1E;
} SoundSlot;

extern SoundSlot D_801F985C[];
extern u16 D_800A2AE0;

s32 func_8004FB78(s32 *params) {
    SpuVoiceAttr attr;
    SoundSlot *s;
    VoiceState *v;
    s32 i;
    s32 voice;
    u16 best;
    s32 vol, pan, pitch, d;
    s32 off;
    s16 end;

    if (D_800A350C->unk178C != 0) {
        params[2] = 0;
    }
    s = &D_801F985C[params[0]];
    if ((u16)D_800A33DC > 0x7FFF) {
        D_800A33DC += 0x8000;
        v = D_801C1F14;
        for (i = 0; i < 24; i++) {
            if ((u16)v->unk0 > 0x7FFF) {
                if ((u16)v->unk0 != 0xFFFF) {
                    v->unk0 += 0x8000;
                }
            } else {
                if (v->unk0 == 0) {
                    voice = i;
                }
                v->unk0 = 0;
            }
        }
    }
    if ((s->unkC & 1) && (u16)D_801C1F14[s->unkE].unk4 == params[0]) {
        voice = -1;
        if ((u16)D_801C1F14[s->unkE].unk0 <= (u16)D_800A33DC) {
            voice = s->unkE;
        }
    } else {
        best = s->unk4;
        voice = -1;
        for (v = D_801C1F14, i = 0; i < 24; i++, v++) {
            if ((u16)v->unk0 <= (u16)D_800A33DC) {
                break;
            }
            if ((u16)v->unk0 == 0xFFFF) {
                d = SpuGetKeyStatus(1 << i);
                if (d == 3 || d == 0) {
                    break;
                }
            }
            if ((u16)v->unk2 < best) {
                best = v->unk2;
                voice = i;
            }
        }
        if (i < 24) {
            voice = i;
        }
    }
    if (voice != -1) {
        s->unkE = voice;
        vol = params[1];
        pan = params[2];
        v = &D_801C1F14[voice];
        if (vol == -1) {
            vol = s->unk8;
        }
        vol = func_800296F8(0, vol, D_800A350C->unk1786);
        pitch = params[3];
        if (pitch == -1) {
            pitch = s->unkA;
        }
        if (s->unkC & 4) {
            v->unk0 = -1;
        } else if (s->unkC & 2) {
            v->unk0 = s->unk6 + D_800A33DC;
        } else {
            end = D_800A33DC + (s->unk6 << 12) / pitch;
            v->unk0 = end;
            if (params[5] != 0) {
                v->unk0 = end + 0x3C;
            }
        }
        v->unk2 = s->unk4;
        v->unk4 = params[0];
        v->id = D_800A2AE0;
        D_800A2AE0++;
        SpuSetKey(0, 1 << voice);
        vol >>= 1;
        attr.mask = 0xFF93;
        off = func_800296F8(0, vol, pan < 0 ? -pan : pan);
        attr.volume.left = vol;
        attr.volume.right = vol;
        if (pan < 0) {
            attr.volume.left += off;
            attr.volume.right -= off;
        } else {
            attr.volume.left -= off;
            attr.volume.right += off;
        }
        attr.voice = 1 << voice;
        attr.addr = s->addr;
        if (s->unkC & 4) {
            attr.loop_addr = s->addr;
            attr.mask |= 0x10000;
        }
        attr.pitch = pitch;
        attr.a_mode = 1;
        attr.s_mode = 1;
        attr.r_mode = 3;
        attr.ar = 0x20;
        attr.dr = 0;
        attr.sr = 0;
        attr.rr = 2;
        attr.sl = 0xF;
        SpuSetKeyOnWithAttr(&attr);
        v->left = attr.volume.left;
        v->right = attr.volume.right;
        if (params[4] != 0) {
            SpuSetReverbVoice(1, 1 << voice);
        } else {
            SpuSetReverbVoice(0, 1 << voice);
        }
        return voice | (v->id << 8);
    }
    return -1;
}

void func_8004FFE0(int volume, int pan) {
    SpuCommonAttr attr;

    if (D_800A350C->unk178C != 0) {
        pan = 0;
    }
    attr.mask = SPU_COMMON_MVOLL | SPU_COMMON_MVOLR;
    attr.mvol.left = volume - ((volume * pan) >> 14);
    attr.mvol.right = volume + ((volume * pan) >> 14);
    SpuSetCommonAttr(&attr);
}

void func_80050044(void) {
    SpuVoiceAttr attr;

    attr.mask = SPU_VOICE_VOLL | SPU_VOICE_VOLR;
    attr.voice = 0xFFFFFF;
    attr.volume.left = 0;
    attr.volume.right = 0;
    SpuSetVoiceAttr(&attr);
}

typedef struct {
    u8 id;
    u8 pad1;
    short left;
    short right;
    char pad6[6];
} VoiceVol;

extern VoiceVol D_801C1F1A[];

void func_80050080() {
    SpuVoiceAttr attr;
    int i;

    for (i = 0; i < 24; i++) {
        attr.mask = SPU_VOICE_VOLL | SPU_VOICE_VOLR;
        attr.volume.left = D_801C1F1A[i].left;
        attr.volume.right = D_801C1F1A[i].right;
        attr.voice = 1 << i;
        SpuSetVoiceAttr(&attr);
    }
}

void func_8005010C(s32 vol, s32 pan) {
    SpuCommonAttr attr;
    s32 d = (vol * pan) >> 14;

    attr.mask = 0xC0;
    attr.cd.volume.left = vol - d;
    attr.cd.volume.right = vol + d;
    SpuSetCommonAttr(&attr);
}

int func_80050158(int id, int volume, int pan) {
    SpuVoiceAttr attr;
    int voice;
    int d;

    if (D_800A350C->unk178C != 0) {
        pan = 0;
    }
    volume = func_800296F8(0, volume, D_800A350C->unk1786);
    voice = id & 0xFF;
    if (D_801C1F1A[voice].id == ((id >> 8) & 0xFF)) {
        attr.mask = SPU_VOICE_VOLL | SPU_VOICE_VOLR;
        volume >>= 1;
        d = func_800296F8(0, volume, ABS(pan));
        attr.volume.left = volume;
        attr.volume.right = volume;
        if (pan < 0) {
            attr.volume.left = d + volume;
            attr.volume.right = volume - d;
        } else {
            attr.volume.left = volume - d;
            attr.volume.right = d + volume;
        }
        attr.voice = 1 << voice;
        SpuSetVoiceAttr(&attr);
        D_801C1F1A[voice].left = attr.volume.left;
        D_801C1F1A[voice].right = attr.volume.right;
        return 0;
    }
    return -1;
}

int func_80050288(int handle, short pitch) {
    SpuVoiceAttr attr;
    int voice = handle & 0xFF;

    if (D_801C1F1A[voice].id == ((handle >> 8) & 0xFF)) {
        attr.mask = SPU_VOICE_PITCH;
        attr.pitch = pitch;
        attr.voice = 1 << voice;
        SpuSetVoiceAttr(&attr);
        return 0;
    }
    return -1;
}

int func_800502F0(int handle, short note) {
    SpuVoiceAttr attr;
    int voice = handle & 0xFF;

    if (D_801C1F1A[voice].id == ((handle >> 8) & 0xFF)) {
        attr.mask = SPU_VOICE_NOTE;
        attr.note = note;
        attr.voice = 1 << voice;
        SpuSetVoiceAttr(&attr);
        return 0;
    }
    return -1;
}

extern u16 D_800A33DC;
extern void SpuSetKey(long on_off, unsigned long voice_bit);

int func_80050358(int handle) {
    int voice = handle & 0xFF;

    if ((D_801C1F14[voice].id & 0xFF) == ((handle >> 8) & 0xFF)) {
        SpuSetKey(0, 1 << voice);
        D_801C1F14[voice].unk2 = 0;
        D_801C1F14[voice].unk0 = D_800A33DC;
        func_80050158(handle, 0, 0);
        return 0;
    }
    return -1;
}

int func_800503F0(s32 voice) {
    s32 ch = voice & 0xFF;

    if (D_801C1F1A[ch].id != ((voice >> 8) & 0xFF)) {
        return -1;
    }
    SpuSetReverbVoice(1, 1 << ch);
    return 0;
}

extern long SpuSetReverbVoice(long on_off, unsigned long voice_bit);

int func_80050448(int handle) {
    int voice = handle & 0xFF;

    if ((D_801C1F14[voice].id & 0xFF) == ((handle >> 8) & 0xFF)) {
        SpuSetReverbVoice(0, 1 << voice);
        D_801C1F14[voice].unk0 = D_800A33DC;
        return 0;
    }
    return -1;
}

int func_800504B8(int handle) {
    int voice = handle & 0xFF;

    if (D_801C1F1A[voice].id == ((handle >> 8) & 0xFF)) {
        return voice;
    }
    return -1;
}

extern SoundSlot D_801F985C[];
typedef struct {
    s32 v[14];
} Unk800504F0_Entry;

typedef struct {
    s32 count;
    s32 size;
    Unk800504F0_Entry entries[1];
} Unk800504F0;

extern u16 D_80080DB0[];

s32 func_800504F0(s32 slot, void *arg1) {
    Unk800504F0 *bank = arg1;
    s32 count = bank->count;
    Unk800504F0_Entry *e = bank->entries;
    u8 *data = (u8 *)(e + count);
    s32 addr;
    s32 i;

    addr = SpuMalloc(bank->size);
    if (addr != -1) {
        SpuSetTransferStartAddr(addr);
        SpuRead(data, bank->size);
        for (i = 0; i < count; e++, slot++, i++) {
            D_801F985C[slot].addr = addr + e->v[2];
            D_801F985C[slot].unk4 = D_80080DB0[i];
            D_801F985C[slot].unk6 = e->v[1];
            D_801F985C[slot].unk8 = e->v[4];
            D_801F985C[slot].unkA = e->v[5];
            D_801F985C[slot].unkC = e->v[3];
            D_801F985C[slot].unkE = 0;
            D_801F985C[slot].unk16 = e->v[6];
            D_801F985C[slot].unk18 = e->v[8];
            D_801F985C[slot].unk1A = e->v[9];
            D_801F985C[slot].unk1E = e->v[11];
            D_801F985C[slot].unk1C = e->v[12];
            if (e->v[7] == 0) {
                D_801F985C[slot].unk10 = 1;
            } else {
                D_801F985C[slot].unk10 = e->v[7];
            }
            if (e->v[10] == 0) {
                D_801F985C[slot].unk12 = 1;
            } else {
                D_801F985C[slot].unk12 = e->v[10];
            }
            if (e->v[13] == 0) {
                D_801F985C[slot].unk14 = 3;
            } else {
                D_801F985C[slot].unk14 = e->v[13];
            }
        }
    }
    return addr;
}

extern void SpuFree(s32 addr);

void func_80050738(s32 arg0) {
    SpuFree(arg0);
}

extern char D_801F97D4[];

void func_80050758(void) {
    SpuVoiceAttr voice;
    SpuCommonAttr common;
    SpuReverbAttr reverb;

    SsUtReverbOff();
    SpuStart();
    SpuInitMalloc(16, D_801F97D4);
    SpuSetTransferMode(SPU_TRANSFER_BY_DMA);

    common.mask = SPU_COMMON_MVOLL | SPU_COMMON_MVOLR | SPU_COMMON_CDVOLL | SPU_COMMON_CDVOLR |
                  SPU_COMMON_CDREV | SPU_COMMON_CDMIX;
    common.mvol.left = 0x3FFF;
    common.mvol.right = 0x3FFF;
    common.cd.volume.left = 0x3FFF;
    common.cd.volume.right = 0x3FFF;
    common.cd.reverb = SPU_OFF;
    common.cd.mix = SPU_ON;
    SpuSetCommonAttr(&common);

    SpuReserveReverbWorkArea(SPU_ON);
    reverb.mask = SPU_REV_MODE | SPU_REV_DEPTHL | SPU_REV_DEPTHR | SPU_REV_DELAYTIME | SPU_REV_FEEDBACK;
    reverb.mode = SPU_REV_MODE_OFF;
    SpuSetReverbModeParam(&reverb);
    SpuSetReverb(SPU_ON);

    voice.mask = SPU_VOICE_VOLL | SPU_VOICE_VOLR | SPU_VOICE_PITCH | SPU_VOICE_WDSA | SPU_VOICE_ADSR_AMODE |
                 SPU_VOICE_ADSR_SMODE | SPU_VOICE_ADSR_RMODE | SPU_VOICE_ADSR_AR | SPU_VOICE_ADSR_DR |
                 SPU_VOICE_ADSR_SR | SPU_VOICE_ADSR_RR | SPU_VOICE_ADSR_SL;
    voice.voice = SPU_ALLCH;
    voice.volume.left = 0x3FFF;
    voice.volume.right = 0x3FFF;
    voice.pitch = 0x1000;
    voice.a_mode = SPU_VOICE_LINEARIncN;
    voice.s_mode = SPU_VOICE_LINEARIncN;
    voice.r_mode = SPU_VOICE_LINEARDecN;
    voice.ar = 0;
    voice.dr = 0;
    voice.sr = 0;
    voice.rr = 0;
    voice.sl = 0xF;
    SpuSetVoiceAttr(&voice);
}

void func_80050844(void) {
    VoiceState *v;
    short i;
    short j;

    D_800A33DC = 0;
    v = D_801C1F14;
    for (i = 0; i < 24; i++) {
        for (j = 0; j < 24; j++) {
            func_80050358((v->id << 8) | j);
        }
        v->unk0 = 0;
        v->unk2 = 0;
        v->id = 0;
        v++;
    }
}

s16 func_800508F0(SVECTOR *pos) {
    s16 ang = func_80028B04((Unk8002A35C *)pos, (Unk8002A35C *)D_801F7D44->vals) - D_800A2FC4.vy;
    s16 d = ang << 20 >> 20;
    s16 r = d;
    s32 ad = ABS(d);
    s32 over = ad - 0x400;

    if (d > 0x400) {
        r = 0x400 - over;
    } else if (d < -0x400) {
        r = ad - 0x800;
    }
    return r;
}

s16 func_80050974(SVECTOR *pos, s32 arg1) {
    s32 d = func_8002A35C((Unk8002A35C *)pos, (Unk8002A35C *)D_801F7D44->vals) >> 1;

    if (d > 0x1000) {
        d = 0x1000;
    }
    return func_800296F8((s16)arg1, 0, d);
}

typedef struct {
    s16 unk0;
    s16 unk2;
    SVECTOR unk4[20];
    SVECTOR unkA4[20];
    s32 unk144[20];
    s16 unk194[20];
    s16 unk1BC[20];
    s16 unk1E4[20];
    s16 unk20C[20];
    s16 unk234[20];
    s16 unk25C[20];
} Unk800509D0_Data;

extern void *D_801F7D5C;
extern s16 D_800A320C;
void func_80050A98(void);

void func_800509D0(void) {
    void *task;
    Unk800509D0_Data *data;
    s16 i;

    task = func_80021264(func_80050A98, 1, 0x284);
    if (task != NULL) {
        D_801F7D5C = task;
        data = *(Unk800509D0_Data **)((u8 *)task + 0x1C);
        data->unk0 = 0;
        data->unk2 = -1;
        for (i = 0; i < 20; i++) {
            data->unk4[i].vx = 0;
            data->unk4[i].vy = 0;
            data->unk4[i].vz = 0;
            data->unkA4[i].vx = 0;
            data->unkA4[i].vy = 0;
            data->unkA4[i].vz = 0;
            data->unk1BC[i] = 0;
            data->unk234[i] = 0;
            data->unk194[i] = 0x1000;
            data->unk144[i] = 0;
            data->unk20C[i] = 0;
            data->unk1E4[i] = 0;
            data->unk25C[i] = 0;
        }
        D_800A320C = 0;
    }
}

typedef struct {
    s16 x, y, z;
    u8 pad6[0xEE];
    s16 unkF4;
    u8 padF6[2];
    s16 unkF8[3];
    u8 padFE[2];
    s16 unk100;
} Unk80050A98_Player;

extern s16 D_80080E32[];
extern u16 D_801F9EE6;
extern s16 D_801C0B44[];
extern Unk800AA8EC D_800AA8EC[];
extern void (*D_8008009C[])();
extern void (*D_8007FF9C[])(Unk80032344_Face *f);
extern void func_80051778(s16 id, s16 flag);
extern void func_8005217C();

void func_80050A98(void) {
    Unk800509D0_Data *d = (Unk800509D0_Data *)D_800A317C->vals;
    Unk80050A98_Player *p;
    Unk80032344_Face *f;
    VECTOR scale;
    s16 xy[2];
    s32 params[6];
    s32 limit;
    s32 snd;
    s16 pitch;
    s16 vol;
    s16 draw;
    s16 big;
    s16 glow;
    s16 kind;
    s16 i;

    if (d->unk0 == 0) {
        return;
    }
    PushMatrix();
    pitch = 0x400;
    vol = 0x3FFF;
    for (i = 0; i < 20; i++) {
        d->unk25C[i]++;
        draw = 0;
        switch (d->unk20C[i]) {
        case 0:
            continue;
        case 1:
            d->unk4[i].vy += d->unk1BC[i];
            d->unk1BC[i] -= 4;
            d->unk194[i] += 0x48;
            if (d->unk4[i].pad >= d->unk4[i].vy) {
                d->unk4[i].vy = d->unk4[i].pad;
                d->unk20C[i] = 2;
            }
            draw = -1;
            break;
        case 2:
            d->unk194[i] = 0x1000;
            d->unkA4[i].vy += 0x20;
            d->unk4[i].vy = d->unk4[i].pad + D_801C0B44[i & 0xF];
            d->unk1E4[i]--;
            draw = -1;
            if (d->unk2 == 0 || D_801F7D50.unk0 == NULL) {
                break;
            }
            p = (Unk80050A98_Player *)D_801F7D50.unk0->vals;
            if (func_8002A35C((Unk8002A35C *)p, (Unk8002A35C *)&d->unk4[i]) < 0x180 && p->y - d->unk4[i].pad < 0x200) {
                kind = d->unk234[i];
                big = 0;
                func_80049820(D_80080E32[kind * 2]);
                d->unk20C[i] = 3;
                d->unk1E4[i] = 3;
                d->unk194[i] = 0x100;
                d->unkA4[i].vy = 0;
                d->unk2 = 0;
                switch (kind) {
                case 0:
                    p->unkF4 = 3;
                    func_80051778(3, -1);
                    snd = 0xD;
                    break;
                case 1:
                    p->unkF4 = 4;
                    func_80051778(4, -1);
                    snd = 0xE;
                    break;
                case 2:
                    if (p->unkF8[0] < 50) {
                        p->unkF8[0]++;
                    }
                    snd = 0x32;
                    big = -1;
                    break;
                case 3:
                    func_8005217C(p, 3);
                    snd = 0x25;
                    big = -1;
                    break;
                case 4:
                    func_8005217C(p, 12);
                    snd = 0x25;
                    big = -1;
                    break;
                case 5:
                    p->unk100 = 5;
                    snd = 0x1F;
                    vol = 0x2000;
                    break;
                case 6:
                    if (p->unkF8[1] < 50) {
                        p->unkF8[1]++;
                    }
                    snd = 0x32;
                    big = -1;
                    break;
                case 7:
                    if (p->unkF8[2] < 50) {
                        p->unkF8[2]++;
                    }
                    snd = 0x32;
                    big = -1;
                    break;
                case 8:
                    func_8005217C(p, 1);
                    snd = 0x34;
                    pitch = -1;
                    if (D_801F9EE6 == 0x400) {
                        big = -1;
                    }
                    break;
                case 9:
                case 10:
                    func_8005217C(p, 1);
                    snd = 0x20;
                    break;
                case 11:
                    p->unkF4 = 2;
                    func_80051778(2, -1);
                    snd = 0xC;
                    break;
                case 12:
                    p->unkF4 = 6;
                    func_80051778(6, -1);
                    params[0] = 0x26;
                    params[1] = 0x3FFF;
                    params[2] = 0;
                    params[3] = 0x400;
                    params[4] = 0;
                    params[5] = 1;
                    params[3] += D_801C1EF0.unk6;
                    func_8004FB78(params);
                    snd = 0xF;
                    break;
                case 13:
                    p->unkF4 = 5;
                    func_80051778(5, -1);
                    snd = 0xC;
                    break;
                default:
                    snd = 0x1F;
                    break;
                }
                if (big != 0) {
                    params[0] = snd;
                    params[1] = 0x3FFF;
                    params[2] = 0;
                    params[3] = 0x400;
                    params[4] = 0;
                    params[5] = 1;
                    params[3] += D_801C1EF0.unk6;
                    func_8004FB78(params);
                } else {
                    params[1] = vol;
                    params[0] = snd;
                    params[2] = 0;
                    params[4] = 0;
                    params[5] = 0;
                    params[3] = pitch;
                    func_8004FB78(params);
                }
            } else if (d->unk1E4[i] <= 0) {
                d->unk20C[i] = 6;
                d->unk1E4[i] = 3;
            }
            break;
        case 3:
            if (D_801F7D50.unk0 == NULL) {
                d->unk20C[i] = 0;
                break;
            }
            p = (Unk80050A98_Player *)D_801F7D50.unk0->vals;
            d->unk4[i].vx = p->x;
            d->unk4[i].vy = p->y + ((D_800A3194.vy - p->y) >> 1);
            d->unk4[i].vz = p->z;
            d->unk194[i] += 0x400;
            d->unk1E4[i] += 0x100;
            d->unkA4[i].vy += 0x40;
            if (d->unk1E4[i] >= 0x1000) {
                d->unk20C[i] = 4;
                d->unk1E4[i] = 3;
                d->unk2 = -1;
            }
            break;
        case 4:
            if (D_801F7D50.unk0 == NULL) {
                d->unk20C[i] = 0;
                break;
            }
            p = (Unk80050A98_Player *)D_801F7D50.unk0->vals;
            d->unk4[i].vx = p->x;
            d->unk4[i].vy = p->y + ((D_800A3194.vy - p->y) >> 1);
            d->unk4[i].vz = p->z;
            d->unk1E4[i] += 0x80;
            d->unkA4[i].vy += 0x40;
            if (d->unk1E4[i] >= 0x1000 || d->unk2 == 0) {
                d->unk20C[i] = 5;
                d->unk1E4[i] = 3;
            }
            break;
        case 5:
            if (D_801F7D50.unk0 == NULL) {
                d->unk20C[i] = 0;
                break;
            }
            p = (Unk80050A98_Player *)D_801F7D50.unk0->vals;
            d->unk4[i].vx = p->x;
            d->unk4[i].vy = p->y + ((D_800A3194.vy - p->y) >> 1);
            d->unk4[i].vz = p->z;
            d->unk1E4[i] += 0x80;
            d->unk4[i].vy += d->unk1E4[i];
            d->unkA4[i].vy += 0x40;
            if (d->unk1E4[i] >= 0x800) {
                d->unk20C[i] = 0;
                d->unk0--;
                continue;
            }
            break;
        case 6:
            d->unk194[i] -= 0x100;
            draw = -1;
            if (d->unk194[i] <= 0) {
                d->unk20C[i] = 0;
                d->unk0--;
                continue;
            }
            break;
        }
        scale.vx = scale.vy = scale.vz = d->unk194[i];
        f = (Unk80032344_Face *)(d->unk144[i] + 8);
        if (draw != 0 && (d->unk1E4[i] > 100 || (d->unk1E4[i] < 100 && (d->unk1E4[i] & 4)))) {
            func_8002A270((Unk8002A35C *)&d->unk4[i], 2);
        }
        LoadAverageShort12(&d->unk4[i], &D_800A3194, 0x1000, -0x1000, &D_800A349C);
        ApplyMatrix(&D_801C0B64, &D_800A349C, &D_801C1EC4);
        RotMatrix(&d->unkA4[i], &D_801FB868);
        ScaleMatrix(&D_801FB868, &scale);
        MulMatrix2(&D_801C0B64, &D_801FB868);
        SetRotMatrix(&D_801FB868);
        func_80070C9C(&D_801FB868, &D_801C1EC4);
        SetTransMatrix(&D_801FB868);
        D_800A326C = RotTransPers(&D_800A2A10, (s32 *)xy, (s32 *)&D_800A2EFC, &D_800A3394) * 4;
        if (D_800A326C < 0x80 || (u16)(xy[0] + 0x50) >= 0x1E1 || (u16)(xy[1] + 0x50) >= 0x1E1) {
            continue;
        }
        glow = d->unk1E4[i] & 0xF;
        if (glow >= 8) {
            glow = 15 - glow;
        }
        glow <<= 8;
        if ((u16)(d->unk20C[i] - 3) < 3) {
            do {
                D_8008009C[f->flags & 0x1F](f);
            } while (!((f++)->flags & 0x80));
        } else if (!(d->unk25C[i] & 1)) {
            limit = (s32)D_800AA8EC + 0x478;
            limit += D_800A333C * sizeof(Unk800AA8EC);
            do {
                if ((s32)D_800A30A4 >= limit) {
                    break;
                }
                f->flags = glow | (u8)f->flags;
                D_8007FF9C[f->flags & 0x1F](f);
                f->flags = (u8)f->flags | 0x300;
            } while (!((f++)->flags & 0x80));
        }
    }
    PopMatrix();
}

typedef struct {
    s16 count;
    s16 pad2;
    SVECTOR pos[20];
    SVECTOR rot[20];
    s32 model[20];
    s16 unk194[20];
    s16 unk1BC[20];
    s16 unk1E4[20];
    s16 active[20];
    s16 type[20];
    s16 serial[20];
} Unk800514D8;

extern struct {
    s16 model;
    s16 pad;
} D_80080E30[];

void func_800514D8(SVECTOR *pos, SVECTOR *rot, s16 type) {
    Unk800514D8 *list = (Unk800514D8 *)((struct Task *)D_801F7D5C)->vals;
    s16 t1[5] = { 0, 1, 0xB, 0xD, 0xC };
    s16 t2[3] = { 2, 6, 7 };
    s16 t3[3] = { 8, 9, 0xA };
    s16 t4[2] = { 3, 4 };
    s16 v, i, serial;

    if (list->count == 20) {
        return;
    }
    switch (type) {
    case 0:
        return;
    case 1:
        v = t1[(s16)func_8001E9DC(5)];
        break;
    case 2:
        v = t2[(s16)func_8001E9DC(3)];
        break;
    case 3:
        v = t3[(s16)func_8001E9DC(3)];
        break;
    case 4:
        v = t4[(s16)func_8001E9DC(2)];
        break;
    default:
        v = type - 5;
        break;
    }
    for (i = 0; i < 20; i++) {
        if (list->active[i] == 0) {
            break;
        }
    }
    list->count++;
    list->pos[i].vx = pos->vx;
    list->pos[i].vy = pos->vy + 0x100;
    list->pos[i].vz = pos->vz;
    serial = D_800A320C;
    list->pos[i].pad = pos->vy + 0x100;
    list->rot[i].vx = rot->vx;
    list->rot[i].vy = rot->vy;
    list->rot[i].vz = rot->vz;
    D_800A320C = serial + 1;
    list->model[i] = D_801D70F0[D_80080E30[v].model];
    list->type[i] = v;
    list->unk194[i] = 0x80;
    list->unk1BC[i] = 100;
    list->active[i] = 1;
    list->unk1E4[i] = 300;
    list->serial[i] = serial;
}

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1_2", D_800A2AF8);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1_2", D_800A2AFC);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1_2", D_800A2B04);

typedef struct {
    s16 unk0;
    s16 pad2[2];
    s16 unk6;
    s16 pad8[14];
    s16 unk24;
    s16 pad26[2];
    s16 unk2A;
} Unk80051778_Ctl;

typedef struct {
    u8 pad0[0x2C];
    s16 unk2C;
    u8 pad2E[0x64 - 0x2E];
    Anim anim;
} Unk80051778_Obj;

extern void *D_801F7D60;
extern const s16 D_8007C570[];
extern const s16 D_8007C590[];

void func_80051778(s16 id, s16 flag) {
    Unk80051778_Ctl *c = (Unk80051778_Ctl *)((struct Task *)D_801F7D60)->vals;
    Unk80051778_Obj *obj;
    s16 *p;

    if (D_801F7D50.unk0 == NULL) {
        return;
    }
    obj = (Unk80051778_Obj *)D_801F7D50.unk0->vals;
    p = (s16 *)((u8 *)obj + 0x114);
    if (flag) {
        if (c->unk6 != id) {
            if (obj->unk2C == 12) {
                func_80024DA8(&obj->anim, D_8007C550[id], -1, 0x52, 3);
            } else if (obj->unk2C == 1) {
                func_80024DA8(&obj->anim, D_8007C590[id], -1, -0x15E, 3);
            } else if (obj->unk2C == 2) {
                func_80024DA8(&obj->anim, D_8007C590[id], -1, 0x15E, 3);
            } else if (obj->unk2C != 5 && obj->unk2C != 6) {
                func_80024DA8(&obj->anim, D_8007C570[id], -1, 0x52, 3);
            }
            c->unk6 = id;
            c->unk0 = 1;
            if (c->unk6 == 3 || c->unk6 == 4 || c->unk6 == 6) {
                p[5] = -1;
            }
            *(s16 *)((u8 *)obj + 0xF6) = 30;
        } else {
            if (c->unk6 == 3 || c->unk6 == 4 || c->unk6 == 6) {
                *(s16 *)((u8 *)obj + 0x11E) = -1;
            }
            *(s16 *)((u8 *)obj + 0xF6) += 30;
        }
    } else if (c->unk2A != id) {
        c->unk2A = id;
        c->unk24 = 1;
    }
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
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
    s16 unk28;
    s16 unk2A;
    s16 unk2C;
    s16 unk2E;
    s16 unk30;
    s16 pad32;
    s32 unk34;
    s32 unk38;
    s32 unk3C;
    s32 pad40;
    s32 unk44;
} Unk80051960;

extern void *D_801F7D60;
extern s16 D_80080E68[];
extern s16 D_80080E78[];
extern void func_80051AC0(void);

void func_80051960(void) {
    void *task;
    Unk80051960 *data;

    task = func_80021264(func_80051AC0, 1, 0x48);
    if (task != NULL) {
        D_801F7D60 = task;
        data = *(Unk80051960 **)((u8 *)task + 0x1C);
        data->unk0 = 0;
        data->unk2 = D_80080E78[D_801D2068.unk2E.unk8];
        data->unk4 = D_801D2068.unk2E.unk8;
        data->unk6 = D_801D2068.unk2E.unk8;
        data->unk10 = D_80080E78[D_801D2068.unk2E.unk8];
        data->unk14 = D_80080E78[D_801D2068.unk2E.unk8];
        data->unk18 = D_80080E78[D_801D2068.unk2E.unk8];
        data->unk8 = 0x800;
        data->unkA = 0;
        data->unkC = 0;
        data->unk20 = D_801D70F0[D_80080E68[D_801D2068.unk2E.unk8]];
        data->unk24 = 0;
        data->unk26 = 0x2000;
        data->unk28 = 0;
        data->unk2A = 0;
        data->unk34 = 0x2000;
        data->unk38 = 0x2000;
        data->unk3C = 0x2000;
        data->unk2C = 0x800;
        data->unk2E = 0;
        data->unk30 = -0x200;
        data->unk44 = D_801D70F0[30];
    }
}

typedef struct {
    s16 state;
    s16 val;
    s16 cur;
    s16 idx;
    SVECTOR rot;
    VECTOR scale;
    u8 *model;
} Unk80051AC0_Part;

typedef struct {
    Unk80051AC0_Part part[2];
} Unk80051AC0;

typedef struct {
    u8 pad0[0xF6];
    s16 unkF6;
    s16 unkF8[3];
    s16 unkFE;
} Unk80051AC0_Owner;

typedef struct {
    u8 r, g, b, a;
} Unk80051AC0_Color;

typedef struct {
    s16 v[3];
} Unk80051AC0_Tbl;

extern Unk80051AC0_Color D_800A2AF8;
extern Unk80051AC0_Tbl D_800A2AFC;
extern Unk80051AC0_Tbl D_800A2B04;
extern s16 D_80080E68[];
extern s16 D_80080E78[];
extern void func_800547B0(short x, short y, int value, int d, int a, int b, int c);
extern void func_80051DF8(Unk80022D60_Face *f, SVECTOR *rot, VECTOR *scale);
extern void func_80070FBC(s32 a, s32 b);

void func_80051AC0(void) {
    Unk80051AC0 *d = (Unk80051AC0 *)D_800A317C->vals;
    Unk80051AC0_Color c = D_800A2AF8;
    Unk80051AC0_Tbl start = D_800A2AFC;
    Unk80051AC0_Tbl end = D_800A2B04;
    Unk80051AC0_Owner *o;
    s16 h;

    if (D_801F7D50.unk0 == NULL) {
        return;
    }
    o = (Unk80051AC0_Owner *)D_801F7D50.unk0->vals;
    switch (d->part[0].state) {
    case 1:
        d->part[0].val -= 0x400;
        if (d->part[0].val < 0x400) {
            d->part[0].val = 0x200;
            d->part[0].state++;
            d->part[0].model = (u8 *)D_801D70F0[D_80080E68[d->part[0].idx]];
            d->part[0].cur = d->part[0].idx;
        }
        break;
    case 2:
        d->part[0].val += 0x400;
        if (D_80080E78[d->part[0].idx] < d->part[0].val) {
            d->part[0].val = D_80080E78[d->part[0].idx];
            d->part[0].state = 0;
        }
        break;
    }
    d->part[0].scale.vx = d->part[0].scale.vy = d->part[0].scale.vz = d->part[0].val;
    switch (d->part[1].state) {
    case 1:
        d->part[1].val -= 0x400;
        if (d->part[1].val < 0x400) {
            d->part[1].val = 0x200;
            d->part[1].state++;
            d->part[1].model = (u8 *)D_801D70F0[start.v[d->part[1].idx]];
            d->part[1].cur = d->part[1].idx;
        }
        break;
    case 2:
        d->part[1].val += 0x400;
        if (end.v[d->part[1].idx] < d->part[1].val) {
            d->part[1].val = end.v[d->part[1].idx];
            d->part[1].state = 0;
        }
        break;
    }
    d->part[1].scale.vx = d->part[1].scale.vy = d->part[1].scale.vz = d->part[1].val;
    func_800547B0(0x5E, 0x20, o->unkF8[o->unkFE], 0x300, 0x140, (int)&c, (int)&c);
    func_800547B0(0xE6, 0x20, o->unkF6, 0x300, 0x140, (int)&c, (int)&c);
    PushMatrix();
    func_80070FBC(0xE6, 0x22);
    func_80051DF8((Unk80022D60_Face *)(d->part[0].model + 8), &d->part[0].rot, &d->part[0].scale);
    func_80070FBC(0x5E, 0x22);
    func_80051DF8((Unk80022D60_Face *)(d->part[1].model + 8), &d->part[1].rot, &d->part[1].scale);
    PopMatrix();
    h = D_800A33C4;
    func_80070FBC(0xA0, h >> 1);
    d->part[0].rot.vy += 0x20;
    d->part[1].rot.vy -= 0x20;
}

extern s32 D_800A2EFC;
extern s32 D_800A326C;
extern s32 D_800A3394;

void func_80051DF8(Unk80022D60_Face *f, SVECTOR *rot, VECTOR *scale) {
    VECTOR pos;
    Unk8002CE64_Prim *p;
    Unk80022D60_FT3 *ft;
    u16 *tex;
    s16 mirror;

    pos.vx = 0;
    pos.vy = 0;
    pos.vz = 0x1000;
    RotMatrix(rot, &D_801FB868);
    ScaleMatrix(&D_801FB868, scale);
    SetRotMatrix(&D_801FB868);
    func_80070C9C(&D_801FB868, &pos);
    SetTransMatrix(&D_801FB868);
    do {
        mirror = 0;
        switch (*(u16 *)&f->type & 0x1F) {
        case 11:
        case 14:
        case 15:
            mirror = -1;
        case 0:
        case 1:
        case 4:
        case 5:
        case 8:
        case 9:
        case 10:
        case 12:
        case 13:
        case 16:
        case 17:
        case 20:
        case 21:
        case 24:
        case 25:
        case 26:
        case 27:
        case 28:
        case 29:
        case 30:
        case 31:
            p = D_800A3374;
            if (RotNclip4(f->v[3], f->v[2], f->v[1], f->v[0], &p->xy0, &p->xy1, &p->xy3, &p->xy2,
                          &D_800A2EFC, &D_800A326C, &D_800A3394) > 0) {
                if (mirror == -1) {
                    tex = (u16 *)((u8 *)D_800A3154 + f->tex);
                    p->uv1 = tex[0];
                    p->uv0 = tex[2];
                    p->uv3 = tex[4];
                    p->uv2 = tex[6];
                    p->clut = tex[f->clut + 14];
                    p->tpage = tex[3];
                } else {
                    tex = (u16 *)((u8 *)D_800A3154 + f->tex);
                    p->uv0 = tex[0];
                    *(u32 *)&p->uv1 = *(u32 *)(tex + 2);
                    p->uv2 = tex[4];
                    p->uv3 = tex[6];
                    p->clut = tex[f->clut + 14];
                }
                setlen(p, 9);
                setcode(p, 0x2D);
                addPrim(D_800A32E4 + 2, p);
                p++;
                D_800A3374 = p;
            }
            break;
        case 2:
        case 3:
        case 6:
        case 7:
        case 18:
        case 19:
        case 22:
        case 23:
            ft = D_800A3374;
            if (RotNclip3(f->v[2], f->v[1], f->v[0], &ft->xy0, &ft->xy1, &ft->xy2,
                          &D_800A2EFC, &D_800A326C, &D_800A3394) > 0) {
                tex = (u16 *)((u8 *)D_800A3154 + f->tex);
                ft->uv0 = tex[0];
                ft->uv1 = *(u32 *)(tex + 2);
                ft->uv2 = tex[4];
                ft->clut = tex[f->clut + 14];
                setlen(ft, 7);
                setcode(ft, 0x25);
                addPrim(D_800A32E4 + 2, ft);
                ft++;
                D_800A3374 = ft;
            }
            break;
        }
    } while (!(*(u16 *)&(f++)->type & 0x80));
}

void func_8005217C(obj, n)
Unk80045164 *obj;
s16 n;
{
    s16 i;

    obj->unkF2 += n;
    if (obj->unkF2 >= 12) {
        D_801D2068.unk8[0] = 0;
        D_801D2068.unk8[1] = 0;
        D_801D2068.unk8[2] = 0;
        D_801D2068.unk8[3] = 0;
        obj->unkF2 = 12;
        return;
    }
    if (n != 0) {
        i = 3;
        do {
            if (D_801D2068.unk8[i] != 0) {
                D_801D2068.unk8[i]--;
                n--;
            } else if (--i < 0) {
                break;
            }
        } while (n != 0);
    }
}

typedef struct {
    RECT rect[2];
    s16 file;
    u8 pad12[6];
    u32 start;
    u32 end;
    s16 mode;
} Unk8005231C_Info;

typedef struct {
    u32 *vlcbuf[2];
    u32 *imgbuf[2];
    u32 *ring;
    u8 loc[4];
    RECT rect[2];
    RECT slice;
    s32 unk30;
    s32 unk34;
    s32 unk38;
    s32 unk3C;
    s32 unk40;
    s32 unk44;
    s32 unk48;
    s32 unk4C;
    s32 unk50;
    s32 unk54;
    s32 unk58;
    s32 unk5C;
    s32 unk60;
    Unk8005231C_Info *info;
    s32 pad68;
    s16 unk6C;
    s16 unk6E;
    s16 unk70;
    u16 unk72;
    s16 unk74;
} Unk8005231C;

extern int CdRead2(long mode);
extern void func_8003E3CC(void);
extern void func_80052DB8(void);
extern u8 *D_800A2C0C;

s16 func_80052234(Unk8005231C *movie) {
    u8 result[8];
    s16 fail = -1;
    s16 i = 59;

    do {
        if (CdControl(0x15, movie->loc, 0) != 0) {
            fail = 0;
            break;
        }
        if (CdControl(0x15, D_800A2C0C + 0xCA8, 0) == 0) {
            func_8003E3CC();
        }
    } while (i--);

    if (fail) {
        func_80052DB8();
        func_8003E3CC();
        return 0;
    }

    fail = -1;
    i = 59;
    do {
        if (CdRead2(0x1C0) != 0) {
            fail = 0;
            break;
        }
    } while (i--);

    if (fail) {
        func_80052DB8();
        func_8003E3CC();
        return 0;
    }
    return -1;
}

extern void CdReadCallback(void (*func)());
extern void DecDCTReset(s32 mode);
extern void DecDCToutCallback(void (*func)());
extern void StSetRing(u32 *ring_addr, u32 ring_size);
extern void StSetStream(u32 mode, u32 start_frame, u32 end_frame, void (*func1)(), void (*func2)());

s16 func_8005231C(void (*outFunc)(), void (*endFunc)(), Unk8005231C *movie) {
    movie->unk4C = 0;
    CdReadCallback(0);
    DecDCTReset(0);
    DecDCToutCallback(outFunc);
    StSetRing(movie->ring, 0x23);
    StSetStream(movie->info->mode, movie->info->start, movie->info->end, 0, endFunc);
    return func_80052234(movie);
}

void func_800523AC(Unk8005231C *movie) {
    Unk8005231C_Info *info = movie->info;

    movie->unk40 = info->mode;
    movie->unk34 = movie->unk30 = D_800A333C;
    movie->unk74 = 0;
    movie->unk38 = 0;
    movie->unk3C = -1;
    movie->rect[0].x = info->rect[0].x;
    movie->rect[0].y = info->rect[0].y;
    movie->rect[0].w = info->rect[0].w;
    movie->rect[0].h = info->rect[0].h;
    movie->rect[1].x = info->rect[1].x;
    movie->rect[1].y = info->rect[1].y;
    movie->rect[1].w = info->rect[1].w;
    movie->rect[1].h = info->rect[1].h;
    if (movie->unk34 == 0) {
        movie->slice.x = info->rect[0].x;
        movie->slice.y = info->rect[0].y;
        movie->slice.w = 16;
        movie->slice.h = info->rect[0].h;
    } else {
        movie->slice.x = info->rect[1].x;
        movie->slice.y = info->rect[1].y;
        movie->slice.w = 16;
        movie->slice.h = info->rect[1].h;
    }
}

typedef struct {
    s16 x, y;
    s32 pad;
} Unk8005286C_Entry;

typedef struct {
    u8 pad0[0x18];
    Unk8005286C_Entry unk18[2];
    s16 unk28;
    s16 unk2A;
    u8 pad2C[8];
    s32 unk34;
    s32 unk38;
    u8 pad3C[0x10];
    s32 unk4C;
} Unk8005286C;

extern struct {
    u8 pad[0x1C];
    Unk8005286C *unk1C;
} *D_801F7D64;

extern void LoadImage(RECT *rect, u32 *p);
extern void DecDCTout(u32 *buf, s32 size);

void func_80052488(void) {
    Unk8005231C *movie = (Unk8005231C *)D_801F7D64->unk1C;
    int rem;

    LoadImage(&movie->slice, movie->imgbuf[movie->unk74]);
    movie->unk74 = !movie->unk74;
    rem = movie->rect[movie->unk34].w % 16;
    if (movie->unk50 && rem) {
        movie->slice.x += rem;
        movie->unk50 = 0;
    } else {
        movie->slice.x += 16;
    }
    if (movie->slice.x < movie->rect[movie->unk34].x + movie->rect[movie->unk34].w) {
        DecDCTout(movie->imgbuf[movie->unk74], ((movie->slice.w - 1) / 16 + 1) * (((movie->slice.h - 1) / 16 + 1) << 8) >> 1);
    } else {
        movie->unk38 = 1;
        movie->unk50 = 1;
        movie->unk34 = !movie->unk34;
        movie->slice.x = movie->rect[movie->unk34].x;
        movie->slice.y = 31;
    }
}

typedef struct {
    u16 id;
    u16 type;
    u16 secCount;
    u16 nSectors;
    u32 frameCount;
    u32 frameSize;
    u16 width;
    u16 height;
    u32 headm;
    u32 headv;
} StHEADER;

extern s32 StGetNext(u32 **addr, u32 **header);
extern s32 StFreeRing(u32 *base);
extern s16 D_800A33EC;

u32 *func_800525F8(Unk8005231C *dec) {
    RECT rect;
    u32 *addr;
    StHEADER *sector;
    s32 cnt = 60000;

    while (StGetNext(&addr, (u32 **)&sector)) {
        if (--cnt == 0) {
            return NULL;
        }
    }
    dec->unk72++;
    if (addr[0] != sector->headm || addr[1] != sector->headv) {
        StFreeRing(addr);
        return NULL;
    }
    if (!dec->unk54) {
        dec->unk44 = dec->unk48 / 2048;
        dec->unk44 = dec->unk44 / sector->nSectors;
        dec->unk54 = 1;
    }
    if (sector->frameCount >= dec->info->end || sector->frameCount < dec->unk70) {
        dec->unk4C = 1;
    }
    if (sector->frameCount >= dec->info->end - 20) {
        D_800A33EC = -1;
    }
    dec->unk70 = sector->frameCount;
    if (dec->unk58 != sector->width || dec->unk5C != sector->height) {
        dec->unk58 = sector->width;
        dec->unk5C = sector->height;
        rect.x = 0;
        rect.y = 0;
        rect.w = dec->unk58;
        rect.h = dec->unk5C;
    }
    dec->rect[0].w = dec->rect[1].w = dec->unk58;
    dec->rect[0].h = dec->rect[1].h = dec->unk5C;
    dec->slice.h = dec->unk5C;
    return addr;
}

typedef struct {
    u32 *vlcbuf[2];
    u8 pad8[0x28];
    s32 vlcid;
} Unk800527E8;

extern s32 DecDCTvlc(u32 *bs, u32 *buf);
extern s32 StFreeRing(u32 *base);
u32 *func_800525F8(Unk8005231C *dec);

s32 func_800527E8(Unk800527E8 *dec) {
    u32 *frame;
    s32 tries;

    for (tries = 100; tries != 0;) {
        frame = func_800525F8((Unk8005231C *)dec);
        tries--;
        if (frame != NULL) {
            dec->vlcid ^= 1;
            DecDCTvlc(frame, dec->vlcbuf[dec->vlcid]);
            StFreeRing(frame);
            return 0;
        }
    }
    return -1;
}

void func_8005286C(void) {
    Unk8005286C *p = D_801F7D64->unk1C;
    volatile s32 timeout = 60000;

    while (p->unk38 == 0) {
        if (--timeout == 0) {
            p->unk38 = 1;
            p->unk34 = !p->unk34;
            p->unk28 = p->unk18[p->unk34].x;
            p->unk2A = p->unk18[p->unk34].y;
        }
    }
    p->unk38 = 0;
}

s32 func_80052910(void) {
    D_801F7D64->unk1C->unk4C = -1;
    return 0;
}

// NON_MATCHING: the original keeps the dead first store to unk60 (movie->info->mode != 0), 6 lines; a volatile unk60 keeps it
// but lets the func_8005231C argument setup move into the load-delay slots (12 lines), and an empty loop does not keep it
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1_2", func_80052930);
#else
extern Unk8005231C_Info D_80080E88[];
extern RECT D_800A2B0C;
extern void *D_800A3094;
extern s16 D_800A335C;
extern s16 D_800A34BC;
extern s16 D_800A30CC;
extern void func_80052C14(void);
extern void func_8005010C(s32 a, s32 b);

extern Unk8003BA6C_Task *D_801F7D3C[];

void func_80052930(s16 id, s16 arg1) {
    RECT rect = D_800A2B0C;
    SVECTOR unused[3];
    Unk8005231C *movie;
    Unk8003BA6C_Task *task;
    s16 i;

    D_800A34BC = 0;
    D_800A33EC = -1;
    task = func_80021264(func_80052C14, 1, 0x78);
    if (task == NULL) {
        return;
    }
    D_801F7D3C[10] = task;
    movie = (Unk8005231C *)task->data;
    D_800A30CC = 0;
    LoadImage(&rect, (u32 *)D_800A30B4);
    DrawSync(0);
    movie->info = &D_80080E88[id];
    movie->unk50 = 1;
    movie->unk54 = 0;
    movie->unk58 = 0;
    movie->unk5C = 0;
    D_800A335C = -1;
    D_800A3094 = D_800A33E4;
    D_800A33E4 = D_800A30B4;
    movie->loc[0] = ((CdFileEntry *)D_800A2C0C)[movie->info->file].loc[0];
    movie->loc[1] = ((CdFileEntry *)D_800A2C0C)[movie->info->file].loc[1];
    movie->loc[2] = ((CdFileEntry *)D_800A2C0C)[movie->info->file].loc[2];
    movie->unk48 = ((CdFileEntry *)D_800A2C0C)[movie->info->file].size;
    for (i = 0; i < 2; i++) {
        if ((movie->vlcbuf[i] = func_8001FE84(0x9400)) == NULL ||
            (movie->imgbuf[i] = func_8001FE84(movie->info->rect[0].h << 5)) == NULL) {
            goto nomem;
        }
    }
    if ((movie->ring = func_8001FE84(0x11800)) != NULL) {
        func_800523AC(movie);
        movie->unk60 = movie->info->mode != 0;
        movie->unk60 = 0;
        movie->unk6C = 0;
        movie->unk6E = arg1;
        if (func_8005231C(func_80052488, func_80052910, movie) == 0 ||
            (movie->unk70 = 0, movie->unk72 = 0, func_8005010C(0x3FFF, 0), func_800527E8((Unk800527E8 *)movie) == -1)) {
            D_800A34BC = 0;
            D_800A33EC = -1;
            return;
        }
    } else {
    nomem:
        D_800A30CC = 1;
        return;
    }
    D_800A34BC = -1;
    D_800A33EC = 0;
}
#endif

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1_2", D_800A2B0C);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1_2", D_800A2B14);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1_2", D_800A2B1C);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1_2", D_800A2B24);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1_2", D_800A2B2C);

INCLUDE_SDATA("asm/dh1/nonmatchings/dh1_2", D_800A2B30);

extern s16 D_800A34BC;
extern s16 D_800A30CC;
extern void DecDCTin(u32 *buf, s32 mode);
extern void func_80074D48(void);
extern void CdDataCallback(void (*func)());
extern void CdReadyCallback(void (*func)());

void func_80052C14(void) {
    Unk8005231C *movie = (Unk8005231C *)D_800A317C->vals;
    s16 ok;
    u8 param[8];

    if (D_800A34BC != 0) {
        ok = -1;
        D_800A34BC = ok;
        if (D_800A30CC != 0) {
            ok = --D_800A30CC != 0 ? -1 : 0;
        }
        if (movie->unk4C == 0 && ok) {
            DecDCTin(movie->vlcbuf[movie->unk30], movie->unk60);
            DecDCTout(movie->imgbuf[movie->unk74], ((movie->slice.w - 1) / 16 + 1) * (((movie->slice.h - 1) / 16 + 1) << 8) >> 1);
            if (func_800527E8((Unk800527E8 *)movie) == -1) {
                func_80052DB8();
                func_8003E3CC();
            } else {
                func_8005286C();
                movie->unk3C = 0;
                return;
            }
        } else {
            param[0] = 0x80;
            CdControlB(0xE, param, 0);
            DecDCToutCallback(0);
            func_80074D48();
            CdDataCallback(0);
            CdReadyCallback(0);
            CdControlB(9, 0, 0);
            func_8005010C(D_800A350C->unk1784 * 4, 0);
        }
        D_800A34BC = 0;
    }
    func_80021554();
}

void func_80052DB8(void) {
    u8 param[4];

    DecDCTReset(0);
    param[0] = 0x80;
    CdControlB(0xE, param, 0);
    DecDCToutCallback(0);
    CdDataCallback(0);
    CdReadyCallback(0);
    CdControlB(9, 0, 0);
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 pad6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
} Unk80052E18;

extern s16 D_800A347C;
void func_80052E88(void);

void func_80052E18(s32 arg0) {
    Unk8003BA6C_Task *task;
    Unk80052E18 *d;

    task = func_80021264(func_80052E88, 4, 0x12);
    if (task != NULL) {
        d = (Unk80052E18 *)task->data;
        D_800A347C = -1;
        d->unk0 = 0;
        d->unk2 = 0;
        d->unk4 = arg0;
        d->unk8 = 0x280;
        d->unkA = 0;
        d->unkC = 0x140;
        d->unkE = 0x100;
    }
}

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    s16 x1, y1;
    s16 x2, y2;
    s16 x3, y3;
} Unk80052E88_Prim;

typedef struct {
    s16 state;
    s16 alpha;
    s16 next;
    u8 pad6[2];
    RECT rect;
    s16 timer;
} Unk80052E88;

extern RECT D_800A2B14;
extern void (*D_80080EF4[])(void);
extern void *D_800A3094;
extern s16 D_800A335C;
extern s16 D_800A327C;
extern void StoreImage(RECT *rect, u32 *p);
extern void func_80050044(void);
extern void func_80050844(void);
extern void func_800689BC(void);
extern u16 GetTPage(s32 tp, s32 abr, s32 x, s32 y);
extern void SetDrawMode(DR_MODE *p, s32 dfe, s32 dtd, s32 tpage, RECT *tw);

void func_80052E88(void) {
    Unk80052E88 *d = (Unk80052E88 *)D_800A317C->vals;
    RECT unused = D_800A2B14;
    Unk80052E88_Prim *p;

    switch (d->state) {
    case 0:
        d->alpha += 16;
        if (d->alpha == 0x100) {
            d->alpha = 0xFF;
        }
        if (d->alpha > 0x100) {
            D_800A327C = 0;
            d->alpha = 0xFF;
            d->timer = 2;
            d->state++;
        }
        func_8004FFE0(0x4000 - (d->alpha << 6), 0);
        break;
    case 1:
        if (d->timer != 0) {
            d->timer--;
            break;
        }
        func_80020340();
        if (D_800A335C != 0) {
            DrawSync(0);
            StoreImage(&d->rect, (u32 *)D_800A30B4);
            DrawSync(0);
            D_800A335C = 0;
            D_800A33E4 = D_800A3094;
        }
        if (D_800A2FFC != 0) {
            func_800689BC();
            D_800A2FFC = 0;
        }
        D_80080EF4[d->next]();
        d->state++;
        func_80050044();
        func_80050844();
        break;
    case 2:
        d->alpha -= 16;
        if (d->alpha < 0) {
            d->alpha = 0;
            D_800A347C = 0;
            func_80021554();
        }
        func_8004FFE0(0x4000 - (d->alpha << 6), 0);
        break;
    }
    p = D_800A3374;
    p->x0 = 0;
    p->y0 = 0;
    p->x1 = 320;
    p->y1 = 0;
    p->x2 = 0;
    p->y2 = D_800A33C4;
    p->x3 = 320;
    p->y3 = D_800A33C4;
    p->r0 = d->alpha;
    p->g0 = d->alpha;
    p->b0 = d->alpha;
    setlen(p, 5);
    setcode(p, 0x2A);
    addPrim(D_800A32E4, p);
    p++;
    SetDrawMode((DR_MODE *)p, 1, 1, GetTPage(0, 2, 0, 0x100), NULL);
    addPrim(D_800A32E4, (DR_MODE *)p);
    D_800A3374 = (DR_MODE *)p + 1;
}

extern RECT D_800A2B1C;
extern s32 ClearImage(RECT *rect, u8 r, u8 g, u8 b);
extern s32 DrawSync(s32 mode);
extern void SetDispMask(s32 mask);
extern u32 *ClearOTagR(u32 *ot, s32 n);
extern u32 D_800A80E8[];
extern u32 D_800B5D10[];
extern s16 D_800A3514;
extern s16 D_800A315C;
extern void func_8001F778(void);
extern void func_8001ED6C(void);
extern void func_80020468(void);

void func_800531B0(void) {
    RECT rect = D_800A2B1C;

    D_800A3514 = 0;
    func_80021698(0xF);
    SetDispMask(0);
    DrawSync(0);
    VSync(0);
    ClearOTagR(D_800A80E8, 0xA00);
    ClearOTagR(D_800B5D10, 0xA00);
    ClearImage(&rect, 0, 0, 0);
    DrawSync(0);
    VSync(0);
    SetDispMask(1);
    func_8001F778();
    if (D_801D2068.unk2E.unk6 < 0) {
        D_800A315C = -1;
    }
    func_8001ED6C();
    D_800A2F0C = 11;
    func_80020468();
    D_800A3514 = 0;
    ((struct Task *)D_801F7D24)->vals->pad0 = 0;
}

extern s16 D_800A34C4;
extern s16 D_800A346C;
extern void func_800534E0(void);
extern void func_80060370();

void func_800532BC(void) {
    s16 r;
    Unk8003BA6C_Task *task;

    func_80021698(0xF);
    func_8001FDE4();
    D_800A2F14 = 0;
    switch (D_800A307C) {
    case 3:
    case 8:
    case 13:
    case 18:
    case 22:
        if (D_800A2F74 == 0) {
            D_800A2EF0 = 0;
            D_800A307C++;
            r = 0;
        } else {
            D_800A2F14 = -1;
            D_800A2EF0 = -1;
            r = 0;
        }
        break;
    case 4:
    case 9:
    case 14:
    case 19:
    case 23:
        r = -(D_800A2EF0 != 0);
        break;
    default:
        r = 0;
        break;
    }
    if (D_801D2068.unk2E.unk6 >= 0) {
        if (D_800A34C4 == 0) {
            D_800A346C = 0;
        } else {
            D_800A346C = 4;
        }
    } else {
        D_800A346C = 1;
    }
    if (D_800A346C != 1) {
        if (r == 0) {
            func_800403C8();
            D_800A2F0C = 1;
            D_800A2FEC = 0;
            func_80021264(func_8003E85C, 1, 0x2C);
        } else {
            task = func_80021264(func_80060370, 1, 0x324);
            if (task != NULL) {
                D_800A2F0C = 6;
                task->data->unk0 = 0;
            }
        }
    } else {
        func_800534E0();
    }
}

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1_2", D_8007B034);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1_2", D_8007B040);

extern void func_80021698(s16);
extern void func_80052930(s16, s16);
extern void func_8006A4C4(void);
extern void func_8006A6A8(void);
extern void func_80053538();
extern s16 D_800A2F0C;
extern u8 D_801C1B9E;

void func_80053464(void) {
    Unk8003BA6C_Data *data;

    func_80021698(3);
    data = func_80021264(func_80053538, 1, 4)->data;
    D_800A2F0C = 7;
    func_8006A4C4();
    D_801C1B9E = 100;
    func_8006A6A8();
    data->unk0 = 16;
    data->unk2 = 0;
    func_80052930(1, -1);
}

void func_800534E0(void) {
    Unk8003BA6C_Task *task;
    Unk8003BA6C_Data *data;

    task = func_80021264(func_80053538, 1, 4);
    D_800A2F0C = 8;
    data = task->data;
    data->unk0 = 0x10;
    data->unk2 = 1;
    func_80052930(2, -1);
}

typedef struct {
    s16 unk0;
    s16 unk2;
} Unk80053538;

extern char D_8007B034[];
extern char D_8007B040[];
extern u8 D_800A2A3C[];
extern u8 D_800A2A40[];
extern s16 D_800A33EC;
extern volatile u16 D_800A32AC[];
extern s16 D_800A30CC;

void func_80053538(void) {
    Unk80053538 *d = (Unk80053538 *)D_800A317C->vals;

    if (d->unk2 != 0) {
        func_80053864(160, D_800A33C4 >> 1, D_8007B034, 0x800, 0x400, D_800A2A3C, D_800A2A40);
    } else {
        func_80053864(160, D_800A33C4 >> 1, D_8007B040, 0x800, 0x400, D_800A2A3C, D_800A2A40);
    }
    if (d->unk0 != 0) {
        d->unk0--;
    } else if (D_800A33EC != 0 || (d->unk2 != 0 && ((D_800A32AC[0] & 0x40) || (D_800A32AC[0] & 0x800)))) {
        D_800A30CC = 15;
        func_80052E18(10);
        d->unk0 = -1;
    }
}

extern RECT D_800A2B1C;
extern s32 ClearImage(RECT *rect, u8 r, u8 g, u8 b);
extern s32 DrawSync(s32 mode);
extern void func_80020D60(void);
extern void func_80060370();

void func_8005366C(void) {
    RECT rect = D_800A2B1C;
    Unk8003BA6C_Task *task;

    func_80021698(3);
    task = func_80021264(func_80060370, 1, 0x324);
    if (task != NULL) {
        D_800A2F0C = 6;
        task->data->unk0 = 0;
        ClearImage(&rect, 0, 0, 0);
        DrawSync(0);
        func_80020D60();
    }
}

extern void func_800619C8(void);
extern void func_80063D8C(void);
extern s16 D_800A3114;

void func_80053710(void) {
    func_80021698(0xF);
    func_80021264(func_800619C8, 1, 0x16);
    func_80021264(func_80063D8C, 3, 0xE);
    D_800A3114 = 2;
    D_800A2F0C = 6;
}

extern s32 D_80080F24[];
extern s8 D_801FC098[];
extern s16 func_80054C70(struct ModelHdr *m, s32 center);

void func_80053770(void) {
    s16 i;

    for (i = 0; i < D_80080F24[0]; i++) {
        D_801FC098[i] = (func_80054C70(func_8003E414(D_80080F24, i), -1) << 5) / 200;
    }
    i = 9;
    do {
        D_801FC098[i] = 30;
    } while (i--);
}

// NON_MATCHING: register allocation (w/c/n/f rotated by one saved register: the glyph matrix t[1] address is kept in s1 across the call), 72 diff lines
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1_2", func_80053864);
#else
typedef struct {
    SVECTOR *v[4];
    u16 unk10;
    s16 tri;
} Unk80053864_Face;

typedef struct {
    u8 pad0[0xC];
    u16 count;
    u8 padE[6];
    Unk80053864_Face faces[1];
} Unk80053864_Mesh;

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
} Unk80053864_Prim;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad1E;
} Unk80053864_FT3;

extern SVECTOR D_800A2B24;
extern s16 D_800A3354;
extern s16 D_800A3334;
extern s16 D_800A3494;
extern u8 D_801FC0B8;
extern void SetPolyG3(void *p);
extern void SetPolyG4(void *p);
extern void SetPolyFT3(void *p);

void func_80053864(x, y, text, sx, sy, top, bottom)
    s16 x;
    s16 y;
    char *text;
    s32 sx;
    s32 sy;
    u8 *top;
    u8 *bottom;
{
    u8 grad[8][4];
    VECTOR scale;
    SVECTOR rot;
    s32 xy;
    Unk80053864_Mesh *mesh;
    Unk80053864_Face *f;
    Unk80053864_Prim *p;
    Unk80053864_FT3 *ft;
    u32 *ot;
    s16 c;
    s32 w;
    s32 dy;
    s32 t;
    s16 k;
    s16 i;
    s16 n;
    s16 d;

    rot = D_800A2B24;
    k = 7;
    do {
        t = k * 0x249;
        grad[k][0] = func_800296F8(bottom[0], top[0], t);
        grad[k][1] = func_800296F8(bottom[1], top[1], t);
        grad[k][2] = func_800296F8(bottom[2], top[2], t);
    } while (k-- != 0);
    w = 0;
    if (D_800A3354 == 0) {
        for (i = 0; text[i] != 0; i++) {
            d = text[i];
            if (d == ' ') {
                w += sx * 24;
            } else {
                if (d >= 0x20) {
                    if (d < 0x3A) {
                        w += (u8)D_801FC098[d - 0x30] * sx;
                    } else {
                        w += (u8)D_801FC098[d - 0x37] * sx;
                    }
                }
                w += 0x1000;
            }
        }
    }
    w >>= 12;
    D_801C1EC4.vx = x - (D_800A3334 >> 1) - w / 2;
    D_800A3354 = 0;
    D_801C1EC4.vy = y - (D_800A33C4 >> 1);
    w = 0;
    D_801C1EC4.vz = 0x100;
    PushMatrix();
    func_80070FDC(0x100);
    func_80070FBC(D_800A3334 >> 1, D_800A33C4 >> 1);
    scale.vx = (sx * 600) >> 12;
    scale.vy = (sy * 0x555) >> 12;
    scale.vz = 0x1000;
    func_80070C9C(&D_801FB868, &D_801C1EC4);
    func_8002384C(&rot, &D_801FB868);
    ScaleMatrix(&D_801FB868, &scale);
    SetRotMatrix(&D_801FB868);
    D_800A326C = RotTransPers(&D_800A2A10, &xy, (s32 *)&D_800A3394, &D_800A3394);
    for (i = 0; text[i] != 0; i++) {
        c = text[i];
        if (c == ' ') {
            D_801FB868.t[0] = ((w + 0x800) >> 12) + D_801C1EC4.vx + ((D_801FC0B8 * sx + 0x1000) >> 13);
            w += sx * 3 * 8;
            continue;
        }
        if (c < 0x20) {
            dy = (sy * 0x50) >> 12;
            D_801FB868.t[1] -= dy;
            SetTransMatrix(&D_801FB868);
            D_801FB868.t[1] += dy;
            c += 0x32;
        } else {
            if (c < 0x3A) {
                c -= 0x30;
            } else {
                c -= 0x37;
            }
            D_801FB868.t[0] = ((w + 0x800) >> 12) + D_801C1EC4.vx + (((u8)D_801FC098[c] * sx + 0x1000) >> 13);
            SetTransMatrix(&D_801FB868);
            w = w + (u8)D_801FC098[c] * sx + 0x17A0;
        }
        mesh = func_8003E414(D_80080F24, c);
        n = mesh->count;
        f = mesh->faces;
        while (n-- != 0) {
            if (f->tri != 0) {
                p = D_800A3374;
                D_800A326C = RotTransPers3(f->v[2], f->v[1], f->v[0], &p->xy0, &p->xy1, &p->xy2, (s32 *)&D_800A2EFC, &D_800A3394);
                if (D_800A326C < 0x20 || !(D_800A3394 & 0xFFFE0000)) {
                    *(u32 *)&p->r0 = *(u32 *)grad[f->v[2]->pad];
                    *(u32 *)&p->r1 = *(u32 *)grad[f->v[1]->pad];
                    *(u32 *)&p->r2 = *(u32 *)grad[f->v[0]->pad];
                    SetPolyG3(p);
                    if (D_800A3494 != 0) {
                        SetSemiTrans(p, 1);
                    }
                    ot = &D_800A32E4[D_800A3104];
                    if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                        AddPrim(ot, p);
                        p = (Unk80053864_Prim *)((u8 *)p + 0x1C);
                    }
                    D_800A3374 = p;
                }
            } else {
                p = D_800A3374;
                D_800A326C = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &p->xy0, &p->xy1, &p->xy3, &p->xy2, &D_800A2EFC, &D_800A3394);
                if (D_800A326C < 0x20 || !(D_800A3394 & 0xFFFE0000)) {
                    *(u32 *)&p->r0 = *(u32 *)grad[f->v[3]->pad];
                    *(u32 *)&p->r1 = *(u32 *)grad[f->v[2]->pad];
                    *(u32 *)&p->r2 = *(u32 *)grad[f->v[0]->pad];
                    *(u32 *)&p->r3 = *(u32 *)grad[f->v[1]->pad];
                    SetPolyG4(p);
                    if (D_800A3494 != 0) {
                        SetSemiTrans(p, 1);
                    }
                    ot = &D_800A32E4[D_800A3104];
                    if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                        AddPrim(ot, p);
                        p++;
                    }
                    D_800A3374 = p;
                }
            }
            f++;
        }
    }
    if (D_800A3494 != 0) {
        ft = D_800A3374;
        D_800A3494 = 0;
        SetPolyFT3(ft);
        ft->y0 = 0;
        ft->y1 = 0;
        ft->y2 = 0;
        ot = &D_800A32E4[D_800A3104];
        ft->tpage = *(u16 *)((u8 *)D_800A3154 + 6);
        if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
            AddPrim(ot, ft);
            ft++;
        }
        D_800A3374 = ft;
    }
    PopMatrix();
    func_80070FDC(D_800A33B4);
    D_800A3104 = 1;
}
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

extern s16 D_800A3354;
extern s16 D_800A3494;
extern void SetPolyGT4(POLY_GT4 *p);

extern s16 D_800A3354;
extern s16 D_800A3494;
extern void SetPolyGT4(POLY_GT4 *p);

void func_800540F4(short x, short y, char *str, int d, int a, u8 *c0, u8 *c1) {
    u8 digits[10][2] = {
        {0x14, 0}, {0x24, 0}, {0x35, 0}, {0x45, 0}, {0x56, 0},
        {0x66, 0}, {0x77, 0}, {0x87, 0}, {0x98, 0}, {0xA8, 0},
    };
    int w;
    int h;
    int px;
    POLY_GT4 *p;
    u32 *ot;
    short len;
    short i;
    u8 u;
    short c;

    len = 0;
    if (D_800A3354 == 0) {
        for (i = 0; str[i] != 0; i++) {
            if (str[i] == ' ') {
                len++;
            } else {
                len++;
            }
        }
    }
    d *= 2;
    a *= 2;
    w = func_800296F8(0, 0x10800, d);
    h = func_800296F8(0, 0x1B000, a);
    y -= h >> 12;
    px = x << 12;
    if (D_800A3354 == 0) {
        px -= (w * len) >> 1;
    }
    w = func_800296F8(0, 0x11000, d);
    p = D_800A3374;
    for (i = 0; str[i] != 0; i++) {
        c = str[i];
        if (c != ' ' && c <= '9') {
            p->x0 = p->x2 = px >> 12;
            p->x1 = p->x3 = ((px + w) >> 12) - 1;
            p->y0 = p->y1 = y;
            p->y2 = p->y3 = y + (h >> 11) + 1;
            c -= '0';
            u = digits[c][0];
            p->v0 = p->v1 = 0x1C;
            p->v2 = p->v3 = 0x52;
            p->u0 = p->u2 = u;
            p->u1 = p->u3 = u + 0x10;
            p->tpage = GetTPage(2, 0, 0x280, 0);
            SetPolyGT4(p);
            p->r0 = c0[0];
            p->g0 = c0[1];
            p->b0 = c0[2];
            p->r1 = c0[0];
            p->g1 = c0[1];
            p->b1 = c0[2];
            p->r2 = c1[0];
            p->g2 = c1[1];
            p->b2 = c1[2];
            p->r3 = c1[0];
            p->g3 = c1[1];
            p->b3 = c1[2];
            if (D_800A3494 != 0) {
                SetSemiTrans(p, 1);
            }
            ot = D_800A32E4 + D_800A3104;
            if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                AddPrim(ot, p++);
            }
            px += w;
        }
    }
    D_800A3374 = p;
    D_800A3104 = 1;
}

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1_2", D_8007B060);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1_2", D_8007B070);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1_2", D_8007B090);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1_2", D_8007B0A4);

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1_2", D_8007B0B4);

extern s16 D_800A3494;

void func_800544A8(s16 x, s16 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6) {
    D_800A3494 = -1;
    func_80053864(x, y, text, a3, a4, a5, a6);
}

extern char D_801C1B8C[];

void func_800544F8(short x, short y, unsigned int value, int d, int a, u8 *b, u8 *c, short len) {
    short i, j;

    i = len - 1;
    if (len != 0) {
        do {
            D_801C1B8C[i] = value % 10 + '0';
            value /= 10;
            j = i;
            i--;
        } while (j != 0);
    }
    D_801C1B8C[len] = 0;
    func_80053864(x, y, D_801C1B8C, d, a, b, c);
}

void func_800545BC(short x, short y, int value, int d, int a, u8 *b, u8 *c) {
    short i, j;

    value = ABS(value);
    i = 9;
    do {
        D_801C1B8C[i] = value % 10 + '0';
        value /= 10;
        j = i;
        i--;
    } while (j != 0);
    for (i = 0; i < 10; i++) {
        if (D_801C1B8C[i] != '0') {
            func_80053864(x, y, &D_801C1B8C[i], d, a, b, c);
            return;
        }
    }
    func_80053864(x, y, &D_801C1B8C[9], d, a, b, c);
}

void func_800540F4(short x, short y, char *str, int d, int a, u8 *c0, u8 *c1);

void func_800546EC(short x, short y, unsigned int value, int d, int a, int b, int c, short len) {
    short i, j;

    i = len - 1;
    if (len != 0) {
        do {
            D_801C1B8C[i] = value % 10 + '0';
            value /= 10;
            j = i;
            i--;
        } while (j != 0);
    }
    D_801C1B8C[len] = 0;
    func_800540F4(x, y, D_801C1B8C, d, a, b, c);
}

void func_800547B0(short x, short y, int value, int d, int a, int b, int c) {
    short i, j;

    value = ABS(value);
    i = 9;
    do {
        D_801C1B8C[i] = value % 10 + '0';
        value /= 10;
        j = i;
        i--;
    } while (j != 0);
    for (i = 0; i < 10; i++) {
        if (D_801C1B8C[i] != '0') {
            func_800540F4(x, y, &D_801C1B8C[i], d, a, b, c);
            return;
        }
    }
    func_800540F4(x, y, &D_801C1B8C[9], d, a, b, c);
}

void func_800548E0(short x, short y, unsigned int value, int d, int a, u8 *b, u8 *c, short len) {
    D_800A3494 = -1;
    func_800544F8(x, y, value, d, a, b, c, len);
}

void func_80054940(s16 x, s16 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6) {
    D_800A3494 = -1;
    func_800545BC(x, y, text, a3, a4, a5, a6);
}

typedef struct {
    s16 x;
    s16 y;
    s16 val;
} Unk800692B4_Arg;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
    s32 xy1;
    s32 xy2;
} Unk80054990_F3;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s32 xy0;
    s32 xy1;
    s32 xy2;
    s32 xy3;
} Unk80054990_F4;

typedef struct {
    SVECTOR *v[4];
    u16 unk10;
    s16 tri;
} Unk80054990_Face;

typedef struct {
    u8 pad[0xC];
    u16 count;
    u8 padE[6];
    Unk80054990_Face face[1];
} Unk80054990_Model;

extern SVECTOR D_800A2B24;
extern VECTOR D_8007B060;
extern void SetPolyF3(void *p);
extern void SetPolyF4(void *p);

s32 func_80054990(void *data, Unk800692B4_Arg *arg) {
    Unk80054990_Model *m = (Unk80054990_Model *)data;
    SVECTOR unused;
    SVECTOR rot = D_800A2B24;
    VECTOR scale = D_8007B060;
    Unk80054990_Face *f;
    u32 *ot;
    s16 n;

    if (m == NULL) {
        return 0;
    }
    D_801C1EC4.vx = arg->x - 0xA0;
    D_801C1EC4.vy = arg->y - 0xB4;
    D_801C1EC4.vz = arg->val;
    PushMatrix();
    func_80070C9C(&D_801FB868, &D_801C1EC4);
    SetTransMatrix(&D_801FB868);
    func_8002384C(&rot, &D_801FB868);
    ScaleMatrix(&D_801FB868, &scale);
    SetRotMatrix(&D_801FB868);
    f = m->face;
    n = m->count;
    while (n--) {
        if (f->tri != 0) {
            Unk80054990_F3 *p = D_800A3374;

            D_800A326C = RotTransPers3(f->v[2], f->v[1], f->v[0], &p->xy0, &p->xy1, &p->xy2, &D_800A2EFC, &D_800A3394);
            if (!(D_800A3394 & ~0x1FFF)) {
                SetPolyF3(p);
                p->b0 = p->g0 = p->r0 = 0;
                ot = D_800A32E4;
                if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                    AddPrim(ot, p++);
                }
                D_800A3374 = p;
            }
        } else {
            Unk80054990_F4 *p = D_800A3374;

            D_800A326C = RotTransPers4(f->v[3], f->v[2], f->v[1], f->v[0], &p->xy0, &p->xy1, &p->xy3, &p->xy2, &D_800A2EFC, &D_800A3394);
            if (!(D_800A3394 & ~0x1FFF)) {
                SetPolyF4(p);
                p->b0 = p->g0 = p->r0 = 0;
                ot = D_800A32E4;
                if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                    AddPrim(ot, p++);
                }
                D_800A3374 = p;
            }
        }
        f++;
    }
    PopMatrix();
    return -1;
}

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 shade;
} ModelVert;

typedef struct {
    ModelVert *v[4];
    s16 unk10;
    s16 unk12;
} ModelFace;

typedef struct ModelHdr {
    u8 pad0[0xC];
    s32 nfaces;
    s32 nverts;
    ModelFace faces[1];
} ModelHdr;

s16 func_80054C70(ModelHdr *m, s32 center) {
    s16 minx = 0x4000;
    s16 minz = 0x4000;
    s16 maxx = -0x4000;
    s16 maxz = -0x4000;
    s16 maxy = -0x4000;
    s16 miny = 0x4000;
    s32 n = m->nfaces;
    ModelFace *f = m->faces;
    ModelVert *verts = (ModelVert *)&m->faces[n];
    ModelVert *v;
    s16 width;
    s32 s;
    s32 idx;
    s32 k;

    while (n--) {
        idx = (s32)f->v[0];
        f->v[0] = &verts[idx];
        idx = (s32)f->v[1];
        f->v[1] = &verts[idx];
        idx = (s32)f->v[2];
        f->v[2] = &verts[idx];
        idx = (s32)f->v[3];
        if (idx != -1) {
            f->v[3] = &verts[idx];
            f->unk12 = 0;
        } else {
            f->v[3] = (ModelVert *)idx;
            f->unk12 = 1;
        }
        f->unk10 = 0;
        f++;
    }
    center = (s16)center;
    if (!center) {
        return 0;
    }
    k = m->nverts;
    while (k--) {
        if (verts[k].x < minx) minx = verts[k].x;
        if (verts[k].x > maxx) maxx = verts[k].x;
        if (verts[k].z < minz) minz = verts[k].z;
        if (verts[k].z > maxz) maxz = verts[k].z;
        if (verts[k].y < miny) miny = verts[k].y;
        if (verts[k].y > maxy) maxy = verts[k].y;
    }
    k = m->nverts;
    width = maxx - minx;
    minx = (minx + maxx) >> 1;
    minz = (minz + maxz) >> 1;
    while (k--) {
        verts[k].x -= minx;
        verts[k].z -= minz;
    }
    k = m->nverts;
    maxx = (miny + maxy) >> 1;
    while (k--) {
        v = &verts[k];
        s = ((v->y - miny) * 8) / (maxy - miny);
        if (s < 0) s = 0;
        if (s > 7) s = 7;
        v->shade = s;
        v->y -= maxx;
    }
    return width;
}

extern volatile u16 D_800A343C[];

void func_80054F48(void) {
    if ((D_800A343C[0] & 0x2000) || (D_800A343C[0] & 0x40)) {
        D_800A350C->unk1780++;
    }
    if (D_800A343C[0] & 0x8000) {
        D_800A350C->unk1780--;
    }
    D_800A350C->unk1780 &= 7;
}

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

void func_80054FEC(Unk80054FEC *obj) {
    s16 i;

    obj->unk3A = 0;
    for (i = 0; i < 5; i++) {
        obj->unk26[i] = 0;
        obj->unk1C[i] = 0x1000;
    }
    obj->unk32 = 0;
    obj->unk26[0] = 2;
    obj->unk36 = 0;
}

typedef struct {
    u8 pad0[0x18];
    s32 unk18;
} Unk8005503C;

extern s16 D_801C1ED6;
extern u8 D_80084B64[];
extern void func_80054FEC();

void func_8005503C(Unk8005503C *obj) {
    D_801C1ED6 = 0;
    obj->unk18 = (s32)D_80084B64;
    func_80054FEC(obj);
}

typedef struct {
    u8 pad0[0x34];
    s16 unk34;
    u8 pad36[8];
    s16 unk3E;
} Unk8005506C;

void func_8005506C(Unk8005506C *obj) {
    obj->unk34 = 0;
}

typedef struct {
    u8 pad0[0x18];
    s32 unk18;
} Unk80055074;

extern s32 D_800A8034[];
extern void func_80054FEC();

void func_80055074(Unk80055074 *obj, s16 i) {
    obj->unk18 = D_800A8034[i];
    func_80054FEC(obj);
}

void func_800550A8(Unk8005506C *obj) {
    obj->unk3E = -1;
}

extern s16 D_800A356C;

void func_800550B4(Unk8005506C *obj, s32 unused) {
    obj->unk3E = -1;
    D_800A356C = 2;
}

void func_800550D0(void) {
}

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 r1, g1, b1, pad1;
    s16 x1, y1;
    u8 r2, g2, b2, pad2;
    s16 x2, y2;
    u8 r3, g3, b3, pad3;
    s16 x3, y3;
} Unk800550D8_Prim;

extern void SetPolyG4(void *p);

void func_800550D8(s16 t, s32 y) {
    s16 top = y - 8;
    s16 bottom = y + 8;
    Unk800550D8_Prim *p = D_800A3374;
    s32 y2 = y;
    u32 *ot;
    s16 c;

    p->x0 = p->x2 = 0xD2;
    p->x1 = p->x3 = 0x12A;
    p->y0 = p->y1 = top;
    p->y2 = p->y3 = bottom;
    p->r0 = 0x64;
    p->g0 = 0;
    p->b0 = 0;
    p->r2 = 0x64;
    p->g2 = 0;
    p->b2 = 0;
    p->r3 = 0xA0;
    p->g3 = 0x3C;
    p->b3 = 0x1E;
    p->r1 = 0xA0;
    p->g1 = 0x3C;
    p->b1 = 0x1E;
    SetPolyG4(p);
    ot = D_800A32E4 + 2;
    if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
        AddPrim(ot, p++);
    }
    p->x0 = p->x2 = func_800296F8(0xD2, 0x116, t);
    p->x1 = p->x3 = func_800296F8(0xD6, 0x12A, t);
    p->y0 = p->y1 = y2 - 9;
    p->y2 = p->y3 = y2 + 9;
    c = func_800296F8(0x78, 0xFF, t);
    p->r0 = c;
    p->g0 = c;
    p->b0 = c;
    p->r1 = c;
    p->g1 = c;
    p->b1 = c;
    c >>= 1;
    p->r2 = c;
    p->g2 = c;
    p->b2 = c;
    p->r3 = c;
    p->g3 = c;
    p->b3 = c;
    SetPolyG4(p);
    ot = D_800A32E4 + 1;
    if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
        AddPrim(ot, p++);
    }
    D_800A3374 = p;
}

typedef struct {
    u8 pad0[0x48];
    struct {
        u16 unk48;
        u8 pad4A[2];
        s32 unk4C;
        u8 pad50[0x28];
    } e[1];
} Unk80055298_Table;

typedef struct {
    u8 pad0[0x18];
    Unk80055298_Table *unk18;
    u8 pad1C[0x16];
    s16 unk32;
    u8 pad34[0x12];
    s16 unk46;
} Unk80055298;

void func_80055298(Unk80055298 *obj) {
    Unk80055298_Table *t = obj->unk18;
    u16 state = t->e[obj->unk32].unk48;
    s32 params[6];

    if (D_800A32AC[0] & 0x2000) {
        t->e[obj->unk32].unk4C = func_800437C8((s16)t->e[obj->unk32].unk4C, 0x1000, 0x80);
    }
    if (D_800A32AC[0] & 0x8000) {
        t->e[obj->unk32].unk4C = func_800437C8((s16)t->e[obj->unk32].unk4C, 0, 0x80);
    }
    switch ((s16)state) {
    case 0:
        func_8005010C(D_800A350C->unk1784 * 4, 0);
        obj->unk46 = -1;
        break;
    case 1:
        if ((D_800A343C[0] & 0x40) || (D_800A34CC[0] & 0x8000) || (D_800A34CC[0] & 0x2000)) {
            params[0] = 6;
            params[1] = 0x3FFF;
            params[2] = 0;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            func_8004FB78(params);
        }
        break;
    }
}

// NON_MATCHING: y is kept on the stack in the original, registers and scheduling (255 lines)
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1_2", func_8005543C);
#else
typedef struct {
    char text[0x20];
    s16 type;
    u8 pad22[6];
    s32 unk28;
    s32 unk2C;
} Unk8005543C_Item;

typedef struct {
    s16 x;
    s16 y;
    s16 unk4;
    s16 unk6;
    char title[0x14];
    s16 unk1C;
    u8 pad1E[2];
    Unk8005543C_Item items[5];
} Unk8005543C_Def;

typedef struct {
    u8 pad0[0x18];
    Unk8005543C_Def *def;
    s16 flash[5];
    s16 sel[5];
    u8 pad30[4];
    s16 unk34;
    s16 unk36;
    u8 pad38[6];
    s16 unk3E;
} Unk8005543C;

extern u8 D_800A2A5C[];
extern u8 D_800A2A60[];
extern u8 D_800A2A64[];
extern u8 D_800A2A58[];
extern u8 D_800A2A4C[];
extern u8 D_800A2A54[];
extern u8 D_800A2A30[];
extern u8 D_800A2A48[];
extern u8 D_800A2A3C[];
extern char D_800A2B2C[];
extern char D_800A2B30[];
extern s16 D_801C1ED4[];
extern s16 D_801C1EE8;
extern s16 D_801C1EEC;
extern s16 D_800A3354;
extern s16 D_800A3334;
extern void func_80054940(s16 x, s16 y, char *text, s32 a3, s32 a4, u8 *a5, u8 *a6);
extern void func_800545BC(short x, short y, int value, int d, int a, u8 *b, u8 *c);

s16 func_8005543C(void *arg, s32 shadow) {
    Unk8005543C *menu = arg;
    Unk8005543C_Def *def = menu->def;
    u8 c0[4];
    u8 c1[4];
    s32 params[6];
    VECTOR unused;
    u8 *a;
    u8 *b;
    char *s;
    s16 x;
    s16 y;
    s16 sc;
    s16 h;
    s16 on;
    s16 i;
    s16 sh = shadow;

    x = def->x;
    y = def->y;
    func_80053864(D_800A3334 >> 1, y, def->title, (D_800854C0[menu->unk36] * 7) >> 4, 0x600, D_800A2A5C, D_800A2A64);
    y += 0x2C;
    for (i = 0; i < 5; i++) {
        if (&def->items[i] == NULL || def->items[i].text[0] == 0) {
            break;
        }
        switch (menu->sel[i]) {
        case 2:
            menu->sel[i] = 1;
        case 1:
            a = D_800A2A5C;
            b = D_800A2A64;
            break;
        default:
            b = D_800A2A60;
            a = D_800A2A60;
            break;
        }
        c0[0] = func_800296F8(a[0], 0xFF, menu->flash[i]);
        c0[1] = func_800296F8(a[1], 0xFF, menu->flash[i]);
        c0[2] = func_800296F8(a[2], 0xFF, menu->flash[i]);
        c1[0] = func_800296F8(b[0], 0xFF, menu->flash[i]);
        c1[1] = func_800296F8(b[1], 0xFF, menu->flash[i]);
        c1[2] = func_800296F8(b[2], 0xFF, menu->flash[i]);
        if (menu->flash[i] > 0) {
            menu->flash[i] -= 0x400;
        } else {
            menu->flash[i] = 0;
        }
        sc = (D_800854C0[menu->unk36] * def->unk4) >> 12;
        switch ((u16)def->items[i].type) {
        case -3:
            h = def->unk6;
            D_800A3354 = def->unk1C;
            func_80053864(x, y, def->items[i].text, sc, h, c0, c1);
            func_800544A8(x + 4, y + 2, def->items[i].text, sc, h, D_800A2A58, D_800A2A58);
            func_800545BC(x + 0x78, y, D_800A350C->unk1780 + 1, sc, h, c0, c1);
            func_80054940(x + 0x7C, y + 2, (char *)(D_800A350C->unk1780 + 1), sc, h, D_800A2A58, D_800A2A58);
            break;
        case -2:
            func_80053864(0xA0, y, def->items[i].text, sc, def->unk6, c0, c1);
            func_800545BC(0xFE, y, D_801C1EE8, sc, def->unk6, D_800A2A4C, D_800A2A54);
            if (menu->sel[i] == 1) {
                if (*D_800A343C & 0x2000) {
                    D_801C1ED4[def->items[i].unk28]++;
                }
                if (*D_800A343C & 0x8000) {
                    D_801C1ED4[def->items[i].unk28]--;
                }
                if (*D_800A343C & 0x40) {
                    params[1] = 0x3FFF;
                    params[2] = 0;
                    params[3] = D_801C1EEC;
                    params[4] = 0;
                    params[5] = 0;
                    params[0] = D_801C1ED4[def->items[i].unk28];
                    func_8004FB78(params);
                }
            }
            break;
        case -1:
            D_800A3354 = def->unk1C;
            func_80053864(x, y, def->items[i].text, sc, def->unk6, c0, c1);
            D_800A3354 = def->unk1C;
            func_800544A8(x + 4, y + 2, def->items[i].text, sc, def->unk6, D_800A2A58, D_800A2A58);
            if (D_801C1ED4[def->items[i].unk28] != 0) {
                func_80053864(0xFE, y, D_800A2B2C, sc, def->unk6, D_800A2A30, D_800A2A48);
                s = D_800A2B2C;
            } else {
                func_80053864(0xFE, y, D_800A2B30, sc, def->unk6, D_800A2A30, D_800A2A3C);
                s = D_800A2B30;
            }
            func_800544A8(0x102, y + 2, s, sc, def->unk6, D_800A2A58, D_800A2A58);
            if (menu->sel[i] == 1) {
                on = 0;
                if (*D_800A343C & 0x2000) {
                    on = -1;
                    D_801C1ED4[def->items[i].unk28] = -1;
                }
                if (*D_800A343C & 0x8000) {
                    on = -1;
                    D_801C1ED4[def->items[i].unk28] = 0;
                }
                if (on != 0) {
                    params[0] = 0x1F;
                    params[1] = 0x1000;
                    params[2] = 0;
                    params[3] = 0x400;
                    params[4] = 0;
                    params[5] = 0;
                    func_8004FB78(params);
                }
            }
            break;
        case 0:
            D_800A3354 = -1;
            func_80053864(x, y, def->items[i].text, sc, def->unk6, c0, c1);
            if (sh != 0) {
                D_800A3354 = -1;
                func_800544A8(x + 4, y + 2, def->items[i].text, sc, def->unk6, D_800A2A58, D_800A2A58);
            }
            func_800550D8(def->items[i].unk2C, y);
            break;
        default:
            D_800A3354 = def->unk1C;
            func_80053864(x, y, def->items[i].text, sc, def->unk6, c0, c1);
            if (sh != 0) {
                D_800A3354 = def->unk1C;
                func_800544A8(x + 4, y + 2, def->items[i].text, sc, def->unk6, D_800A2A58, D_800A2A58);
            }
            break;
        }
        y = y + 1 + ((def->unk6 * 15) >> 9);
    }
    if (menu->unk3E != 0) {
        if (menu->unk36 > 0) {
            menu->unk36 -= 0x100;
        } else {
            menu->unk36 = 0;
            menu->unk34 = 0;
        }
    } else if (menu->unk36 >= 0x400) {
        menu->unk36 = 0x400;
    } else {
        menu->unk36 += 0x100;
    }
    return y;
}
#endif

extern Unk800A8078 D_800A8078[2];
extern volatile s32 D_800A31F4;
extern void func_800207DC();
extern void func_8002076C(void);
extern void DrawOTag(u32 *ot);
extern s32 func_8006B350(unsigned long spec);
extern void func_8006B370(unsigned long spec);
extern DISPENV *PutDispEnv(DISPENV *env);
extern DRAWENV *PutDrawEnv(DRAWENV *env);

void func_80055D9C(void) {
    func_800207DC();
    func_8002076C();
    D_800A32AC[0] = D_800A3144[0];
    DrawOTag(D_800A32E4 + 0x9FF);
    DrawSync(0);
    VSync(0);
    while (D_800A31F4 < 3) {
        if (func_8006B350(0xF2000001) > 0x400) {
            break;
        }
    }
    func_8006B370(0xF2000001);
    D_800A31F4 = 0;
    PutDispEnv(&D_800A8078[D_800A333C].disp);
    ClearOTagR(D_800A32E4, 3);
    D_800A333C ^= 1;
    PutDrawEnv(&D_800A8078[D_800A333C].draw);
}

void func_80055EE0(void) {
    u8 unused[24];
}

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

extern u8 D_80084B64[];
extern char D_8007B070[];
extern char D_8007B090[];
extern u8 D_800A2A54[];
extern u8 D_800A2A58[];

void func_80055EEC(MenuObj *obj, s16 show, s16 y, s16 canBack) {
    Menu *m = obj->menu;
    MenuItem *item = &m->items[obj->cursor];
    s32 params[6];

    if (item->key == 0) {
        func_80055298((Unk80055298 *)obj);
    }
    if (D_800A343C[0] & 0x4000) {
        obj->state[obj->cursor] = 0;
        obj->cursor++;
        if (m->items[obj->cursor].name[0] == 0 || obj->cursor >= 5) {
            obj->cursor = 0;
        }
        obj->state[obj->cursor] = 2;
        obj->scale[obj->cursor] = 0x1000;
        params[0] = 0x1F;
        params[1] = 0x1000;
        params[2] = 0;
        params[3] = 0x400;
        params[4] = 0;
        params[5] = 0;
        func_8004FB78(params);
    }
    if (D_800A343C[0] & 0x1000) {
        obj->state[obj->cursor] = 0;
        obj->cursor--;
        if (obj->cursor == -1) {
            obj->cursor = 4;
            if (m->items[4].name[0] == 0) {
                do {
                    obj->cursor--;
                } while (m->items[obj->cursor].name[0] == 0);
            }
        }
        obj->state[obj->cursor] = 2;
        obj->scale[obj->cursor] = 0x1000;
        params[0] = 0x1F;
        params[1] = 0x1000;
        params[2] = 0;
        params[3] = 0x400;
        params[4] = 0;
        params[5] = 0;
        func_8004FB78(params);
    }
    if ((s16)D_800A343C[0] & item->key) {
        if (item->key != 0xFFFF) {
            params[0] = 0x1F;
            params[1] = 0x1000;
            params[2] = 0;
            params[3] = 0x800;
            params[4] = 0;
            params[5] = 0;
            func_8004FB78(params);
        }
        item->func(obj, item->arg);
    }
    if (D_800A343C[0] & 0x10) {
        if (m != (Menu *)D_80084B64 && canBack && m->back) {
            func_80055074((Unk80055074 *)obj, m->back);
        }
    }
    if (show) {
        if (item->key == 0 || item->key > 0xFFF0) {
            func_80053864(160, y, D_8007B070, 0x400, 0x200, D_800A2A54, D_800A2A40);
            func_800544A8(164, y + 2, D_8007B070, 0x400, 0x200, D_800A2A58, D_800A2A58);
        } else {
            func_80053864(160, y, D_8007B090, 0x400, 0x200, D_800A2A54, D_800A2A40);
            func_800544A8(164, y + 2, D_8007B090, 0x400, 0x200, D_800A2A58, D_800A2A58);
        }
    }
}

typedef struct {
    void *prims[2];
    void *ends[2];
    void *bufs[2];
    u8 *text;
    u8 pad1C[0x18];
    s16 unk34;
    u8 pad36[2];
    s16 unk38;
    u8 pad3A[4];
    s16 unk3E;
    u8 pad40[6];
    s16 unk46;
} Unk800562CC;

extern s16 D_800A2F0C;
extern s16 D_800A347C;
extern s16 D_800A329C;
extern s16 D_800A323C;
extern s32 D_80084DD0[];
extern u8 D_80084B64[];
extern void func_80067E20(void);
extern s32 func_80067EA0(void);
extern s16 func_8005543C(void *arg, s32 shadow);

void func_800562CC(void) {
    Unk800562CC *d = (Unk800562CC *)D_800A317C->vals;
    u8 c0[4] = {0xFF, 0xC0, 0x80, 0x00};
    u8 c1[4] = {0x80, 0x00, 0x00, 0x00};
    u8 c2[4] = {0x40, 0x20, 0x20, 0x00};
    s16 cur;
    s16 i;
    s16 k;
    s16 y;
    u16 frame;

    if (D_800A347C != 0 || D_800A2F0C != 11 || D_800A329C != 0) {
        return;
    }
    if (D_800A2F9C[0] != 0) {
        if (D_800A32AC[0] & 0x100) {
            if (D_800A32AC[0] & 0x800) {
                d->unk38 += 2;
                if ((s16)(d->unk38 - 1) > 60) {
                    func_800550B4((Unk8005506C *)d, 0);
                }
                return;
            }
            d->unk38 = 0;
            return;
        }
        if (!(D_800A343C[0] & 0x800)) {
            d->unk38 = 0;
            return;
        }
    }
    func_80050044();
    func_8005010C(0, 0);
    frame = D_800A333C;
    d->unk46 = 0;
    d->text = D_80084B64;
    DrawSync(0);
    VSync(0);
    ClearOTagR(D_800A32E4, 10);
    D_800A333C ^= 1;
    for (i = 0; i < 0xA00; i++) {
        D_800A8078[D_800A333C].ot[i] = D_800A32E4[i];
    }
    cur = D_800A333C;
    d->prims[0] = D_800A8078[cur].prims;
    d->ends[0] = D_800A8078[cur].unk2874;
    d->bufs[0] = D_800A8078[cur].buf;
    d->prims[1] = (u8 *)D_800A8078[cur].prims + 0x55F0;
    D_800A333C = cur ^ 1;
    d->ends[1] = (u8 *)D_800A8078[cur].unk2874 + 0x2710;
    d->bufs[1] = D_800A8078[cur].buf + 0x59D8;
    d->unk3E = 0;
    d->unk34 = -1;
    func_80054FEC((Unk80054FEC *)d);
    func_80067E20();
    D_800A323C = 0;
    while (d->unk34 != 0 || D_800A333C == (s16)frame) {
        func_80055D9C();
        func_800201A0();
        D_800A30A4 = d->bufs[D_800A333C];
        D_800A31C4 = d->ends[D_800A333C];
        D_800A3374 = d->prims[D_800A333C];
        D_80084DD0[0] = D_800A350C->unk1784;
        D_80084DD0[12] = D_800A350C->unk1786;
        D_80084DD0[36] = D_800A350C->unk1788;
        y = func_8005543C(d, -1);
        if (d->unk3E == 0) {
            func_80055EEC((MenuObj *)d, -1, y, -1);
        }
        D_800A350C->unk1784 = D_80084DD0[0];
        D_800A350C->unk1786 = D_80084DD0[12];
        D_800A350C->unk1788 = D_80084DD0[36];
        if (d->unk46 == 0) {
            func_8005010C(0, 0);
        }
        d->unk46 = 0;
        if (D_800A2F0C == 9) {
            d->unk34 = 0;
        }
        if (D_800A343C[0] & 0x800) {
            d->unk3E = -1;
        }
        if ((s16)func_80067EA0() != 0) {
            d->unk3E = -1;
        }
    }
    func_80055D9C();
    DrawOTag(D_800A32E4 + 0x9FF);
    D_800A31C4 = D_800A8078[(s16)(frame ^ 1)].unk2874;
    for (i = 0; i < 500; i++) {
        SetPolyFT4(D_800A31C4);
        D_800A31C4->code |= 1;
        D_800A31C4++;
    }
    D_800A30A4 = (Unk8002CE64_Prim *)D_800A8078[D_800A333C].buf;
    D_800A31C4 = D_800A8078[D_800A333C].unk2874;
    D_800A3374 = D_800A8078[D_800A333C].prims;
    func_8005010C(D_800A350C->unk1784 * 4, 0);
    func_80050080(0);
    func_80020300();
    for (k = 0; k < 2; k++) {
        D_800A32AC[k] = 0;
        D_800A343C[k] = 0;
        D_800A30F4[k] = 0;
        D_800A34CC[k] = 0;
        D_800A31A4[k] = 0;
        D_800A3144[k] = 0;
        D_800A316C[k] = 0;
    }
}

typedef struct {
    u8 pad0[0x30];
    s16 unk30;
    u8 pad32[6];
    s16 unk38;
} Unk80056918;

extern s16 D_800A33AC;
extern s16 D_800A356C;
extern u8 D_80084B64[];
extern u8 D_80084C74[];
extern u8 D_80084D84[];
extern u8 D_80084E94[];
extern u8 D_80084FA4[];
extern u8 D_800850B4[];
extern u8 *D_800A8038;
extern u8 *D_800A8040;
extern u8 *D_800A8044;
extern u8 *D_800A8048;
extern u8 *D_800A804C;
extern u8 *D_800A8050;
void func_800562CC(void);

void func_80056918(void) {
    Unk80056918 *d;

    d = (Unk80056918 *)D_800A317C->vals;
    D_800A317C->unk28 = 0xFF;
    D_800A317C->unk29 = 0;
    D_800A317C->unk2A = 0xFF;
    d->unk30 = -1;
    d->unk38 = 0;
    D_800A33AC = 0;
    D_800A356C = 0;
    D_800A8038 = D_80084B64;
    D_800A8040 = D_80084C74;
    D_800A8044 = D_80084D84;
    D_800A8048 = D_80084E94;
    D_800A804C = D_80084FA4;
    D_800A8050 = D_800850B4;
    D_800A317C->func = func_800562CC;
}

void func_80056A64(void);

void func_800569DC(void) {
    void *task;
    Unk80056ADC *p;
    s16 i;

    task = func_80021264(func_80056A64, 1, 0xF2);
    if (task != NULL) {
        D_801F7D70 = task;
        p = D_801F7D70->unk1C;
        for (i = 0; i < 20; i++) {
            p->pos[i].vx = 0;
            p->pos[i].vy = 0;
            p->pos[i].vz = 0;
            p->unkA0[i] = 0;
            p->unkC8[i] = 0;
        }
        p->count = 0;
    }
}

typedef struct {
    char pad0[0xC8];
    s16 timers[20];
    s16 active;
} Unk80056A64;

void func_80056A64(void) {
    Unk80056A64 *d = (Unk80056A64 *)D_800A317C->vals;
    s16 i;
    int unused[4];

    for (i = 0; i < 20; i++) {
        if (d->timers[i] != 0) {
            if (--d->timers[i] == 0) {
                d->active--;
            }
        }
    }
}

void func_80056ADC(SVECTOR *v, s16 arg1) {
    Unk80056ADC *p = D_801F7D70->unk1C;
    s16 i;

    if (p->count == 20) {
        return;
    }
    for (i = 0; i < 20; i++) {
        if (p->unkC8[i] == 0) {
            p->pos[i].vx = v->vx;
            p->pos[i].vy = v->vy;
            p->pos[i].vz = v->vz;
            p->unkA0[i] = arg1;
            p->unkC8[i] = 3;
            p->count++;
            return;
        }
    }
}

s16 func_80056B8C(Unk8002A35C *from, s16 range) {
    Unk80056ADC *p = D_801F7D70->unk1C;
    s32 best;
    s16 found;
    s16 i;
    s32 d;

    if (p->count == 0) {
        return -1;
    }
    best = 0x7FFF0000;
    found = -1;
    for (i = 0; i < p->count; i++) {
        d = func_8002A35C(from, (Unk8002A35C *)&p->pos[i]) - p->unkA0[i];
        if (d < 0) {
            d = 0;
        }
        if (d < range && d < best) {
            best = d;
            found = i;
        }
    }
    return found;
}

typedef struct {
    s16 v[4][2];
} Unk8007B0A4;

typedef struct {
    s16 vx, vy, vz, pad;
} Unk80056C94_Vtx;

typedef struct {
    s16 unk0;
    s16 side;
    s16 pad4[2];
    s16 unk8;
    s16 unkA;
    Unk80056C94_Vtx v[8];
    s16 unk4C;
} Unk80056C94_Wall;

extern Unk8007B0A4 D_8007B0A4;
extern s16 D_800A2FFC;
extern s16 D_800A3074;

void func_80056C94(Unk800584A4 *p, s16 arg1, u16 flags) {
    Unk8007B0A4 off = D_8007B0A4;
    s16 open = arg1 - 0x3C;
    Unk800584A4 *q;
    Unk80056C94_Wall *w;
    s16 dx, dz, a, b;
    s16 i;
    s16 side;
    s16 *s0;
    s16 *s1;

    p[1].unk28 = 0xFFFF;
    p->unkA = 0x800 - ((flags << 6) & 0xC00);
    w = (Unk80056C94_Wall *)&p->unk2C;
    q = p + 1;
    p->unk0 = (p->unk0 & ~0x1FF) + 0x100;
    p->unk4 = (p->unk4 & ~0x1FF) + 0x100;
    if (flags & 0x10) {
        dx = 0x200;
        dz = 0;
        a = 0x200;
        b = 0x300;
    } else {
        dx = 0;
        dz = 0x200;
        a = 0x300;
        b = 0x200;
    }
    p->unk94 = a;
    p->unk98 = 0x800;
    p->unk9C = b;
    p->unk86 = 0;
    p->unk7C = p->unk0 - dx;
    p->unk7E = p->unk2;
    p->unk80 = p->unk4 - dz;
    q->unk7C = dx + p->unk0;
    q->unk7E = p->unk2;
    q->unk80 = dz + p->unk4;
    q->unk94 = a;
    q->unk98 = 0x800;
    q->unk9C = b;
    q->unk86 = 0;
    for (i = 0; i < D_800A31DC; i++) {
        if (D_800A3084[i].unk16 == 3 && D_800A3084[i].unk18 == (s16)(flags & 0xF)) {
            D_800A3084[i].unkE[0] = p->unkA;
            if (open) {
                D_800A3084[i].unkE[1] = 1;
            } else {
                D_800A3084[i].unkE[1] = 0;
            }
            D_800A3084[i].x = p->unk0;
            D_800A3084[i].unkE[2] = p->unk2;
            D_800A3084[i].z = p->unk4;
            D_800A3084[i].unk1E = p - D_800A3564;
            break;
        }
    }
    w->unk8 = open;
    side = (flags >> 4) & 3;
    w->side = side;
    w->unkA = 0x1F;
    w->unk4C = 0;
    w->v[0].vx = w->v[1].vx = p->unk0 + off.v[side][0];
    w->v[0].vz = w->v[1].vz = p->unk4 + off.v[(side - 1) & 3][0];
    w->v[2].vx = w->v[3].vx = p->unk0 + off.v[side][1];
    w->v[2].vz = w->v[3].vz = p->unk4 + off.v[(side - 1) & 3][1];
    w->v[0].vy = w->v[2].vy = p->unk2 + 0x500;
    w->v[1].vy = w->v[3].vy = p->unk2;
    side = (side + 2) & 3;
    w->v[4].vx = w->v[5].vx = p->unk0 + off.v[side][0];
    w->v[4].vz = w->v[5].vz = p->unk4 + off.v[(side - 1) & 3][0];
    w->v[6].vx = w->v[7].vx = p->unk0 + off.v[side][1];
    w->v[6].vz = w->v[7].vz = p->unk4 + off.v[(side - 1) & 3][1];
    w->v[4].vy = w->v[6].vy = p->unk2 + 0x500;
    w->v[5].vy = w->v[7].vy = p->unk2;
    if (D_800A2FFC == 0) {
        D_800A301C++;
        D_800A3074++;
    }
}

typedef struct {
    u8 pad0[8];
    u8 unk8;
    u8 pad9;
    s16 unkA;
} Unk8005704C_Self;

typedef struct {
    s16 unk0;
    s16 side;
    u8 pad4[4];
    s16 full;
    u16 width;
    SVECTOR p[8];
} Unk8005704C_Wall;

typedef struct {
    u8 pad0[0x2C];
    Unk8005704C_Wall wall;
    s16 unk78;
    u8 pad7A[2];
    Obj unk7C;
    u8 padAA[0x130 - 0x7C - sizeof(Obj)];
    Obj unk130;
} Unk8005704C;

typedef struct {
    SVECTOR *v[4];
    u16 tex;
    u16 unk12;
} Unk8005704C_Face;

void func_8005704C(void *arg0, void *arg1, Unk8005704C_Self *self) {
    Unk8005704C *obj = (Unk8005704C *)&D_800A3564[self->unkA];
    Unk8005704C_Wall *wall = &obj->wall;
    SVECTOR a;
    SVECTOR b;
    Unk8005704C_Face f;
    s16 w;
    s16 dx;
    s16 dz;

    if (obj->unk78 == 0) {
        func_80042538(&obj->unk7C);
        func_80042538(&obj->unk130);
    }
    f.v[1] = &b;
    f.v[2] = &a;
    f.tex = 0xE18;
    f.unk12 = 0x300;
    a.vy = wall->p[0].vy;
    b.vy = wall->p[1].vy;
    w = wall->width * 16 + 0x20;
    switch (wall->side) {
    case 0:
        dx = -w;
        dz = 0;
        break;
    case 2:
        dx = w;
        dz = 0;
        break;
    case 3:
        dx = 0;
        dz = w;
        break;
    case 1:
        dx = 0;
        dz = -w;
        break;
    default:
        dx = 0;
        dz = 0;
        break;
    }
    a.vx = b.vx = dx + wall->p[0].vx;
    a.vz = b.vz = dz + wall->p[0].vz;
    f.v[0] = &wall->p[1];
    f.v[3] = &wall->p[0];
    if (self->unk8 == 0) {
        func_800308F8((Unk8002DB90_Face *)&f);
    } else {
        func_80030EA4((Unk8002DB90_Face *)&f);
    }
    a.vx = b.vx = wall->p[2].vx - dx;
    a.vz = b.vz = wall->p[2].vz - dz;
    f.v[0] = &wall->p[3];
    f.v[3] = &wall->p[2];
    if (self->unk8 == 0) {
        func_800308F8((Unk8002DB90_Face *)&f);
    } else {
        func_80030EA4((Unk8002DB90_Face *)&f);
    }
    if (wall->full != 0) {
        a.vx = b.vx = wall->p[4].vx - dx;
        a.vz = b.vz = wall->p[4].vz - dz;
        f.v[0] = &wall->p[5];
        f.v[3] = &wall->p[4];
        if (self->unk8 == 0) {
            func_800308F8((Unk8002DB90_Face *)&f);
        } else {
            func_80030EA4((Unk8002DB90_Face *)&f);
        }
        a.vx = b.vx = dx + wall->p[6].vx;
        a.vz = b.vz = dz + wall->p[6].vz;
        f.v[0] = &wall->p[7];
        f.v[3] = &wall->p[6];
        if (self->unk8 == 0) {
            func_800308F8((Unk8002DB90_Face *)&f);
        } else {
            func_80030EA4((Unk8002DB90_Face *)&f);
        }
    }
}

typedef struct {
    u8 type;
    u8 unk1;
    u8 pad2;
    u8 unk3;
    u8 pad4[0xA];
    s16 unkE;
} Unk800572F4_Spawn;

typedef struct {
    u8 pad0[8];
    SVECTOR pos[8];
    SVECTOR rot[8];
    s16 ids[8];
    s16 count;
    u8 pad9A[0x14];
    s16 unkAE;
    u8 padB0[0xB0];
    s16 unk160;
    s16 unk162;
} Unk800572F4;

typedef struct {
    Anim anim;
    s16 unk20[5];
    s16 unk2A;
    s8 unk2C;
    u8 unk2D;
    s16 unk2E;
} Unk800572F4_Part;

typedef struct {
    s16 v[21];
} Unk800572F4_Tbl;

// NON_MATCHING: in case 1 the d->pos[i] address and the d->pos[i].vx load are scheduled later in ours (9 lines)
#ifndef NON_MATCHING
INCLUDE_ASM("asm/dh1/nonmatchings/dh1_2", func_800572F4);
#else
extern Unk800572F4_Tbl D_8007B0B4;
extern u8 *D_800A2F1C;
extern const s16 D_8007C550[];

void func_800572F4(Unk800572F4 *d) {
    s32 c;
    Unk800572F4_Part part;
    SVECTOR pos;
    Unk800572F4_Tbl tbl = D_8007B0B4;
    Unk800572F4_Spawn *spawn;
    Unk800A30B4 *e;
    u32 *ot;
    s32 r;
    s16 a;
    s16 i;
    s16 j;
    s32 sn;
    s32 cs;

    part.anim.unk14 = 0;
    part.anim.id = 0;
    part.anim.time = 1;
    part.anim.unk16 = 0;
    part.unk2A = 0xDAC;
    part.anim.unk1A = 0x1000;
    part.anim.id = 4;
    part.unk2C = 100;
    part.anim.unk1E = 0;
    part.anim.unk1C = 0;
    for (i = 0; i < d->count; i++) {
        spawn = (Unk800572F4_Spawn *)(D_800A2F1C + d->ids[i] * 0x1C);
        e = &D_800A30B4[spawn->unk1];
        a = spawn->unk3 - 1;
        if (a < 0) {
            a = 0;
        }
        part.unk20[0] = e->unk0;
        part.unk20[1] = e->unk2;
        part.unk20[2] = e->unk4;
        part.unk20[3] = e->unk6;
        part.unk20[4] = e->unk8;
        part.unk2D = e->unkA;
        part.unk2E = 0;
        part.anim.id = D_8007C550[a];
        d->pos[i].vy = d->unkAE;
        if (spawn->type == 13 || spawn->type == 14) {
            d->unk162 = d->unkAE;
            func_80032344((Unk80032344 *)&d->unk160, 1);
        } else if (func_8002501C(&d->pos[i], &d->rot[i], 0xFFF, 0, &part.anim) == 9 && D_800A326C >= 9) {
            if (D_801C1F00 != 0) {
                func_80031ED0(&d->pos[i], &d->rot[i], spawn->type);
            } else {
                ot = &D_800A32E4[D_800A326C];
                if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                    AddPrims(ot, D_800A2FAC + 0x14, D_800A2FAC);
                }
            }
        }
        switch (spawn->type) {
        case 6:
        case 12:
        case 15:
        case 16:
        case 17:
            e = &D_800A30B4[tbl.v[spawn->type]];
            part.unk20[0] = e->unk0;
            part.unk20[1] = e->unk2;
            part.unk20[2] = e->unk4;
            part.unk20[3] = e->unk6;
            part.unk20[4] = e->unk8;
            part.unk2D = e->unkA;
            for (j = 0; j < 5; j++) {
                c = D_800854C0[((j << 9) + 0x400) & 0xFFF];
                pos.vx = ((D_800854C0[(j << 9) & 0xFFF] * 3) >> 5) + d->pos[0].vx;
                pos.vy = d->unkAE;
                pos.vz = ((c * 3) >> 5) + d->pos[0].vz;
                if (func_8002501C(&pos, &d->rot[0], 0xFFF, 0, &part.anim) == 9) {
                    ot = &D_800A32E4[D_800A326C];
                    if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                        AddPrims(ot, D_800A2FAC + 0x14, D_800A2FAC);
                    }
                }
            }
            break;
        case 1:
            e = &D_800A30B4[spawn->unkE];
            part.unk20[0] = e->unk0;
            part.unk20[1] = e->unk2;
            part.unk20[2] = e->unk4;
            part.unk20[3] = e->unk6;
            part.unk20[4] = e->unk8;
            r = d->rot[i].vy;
            part.unk2D = e->unkA;
            sn = D_800854C0[r];
            cs = D_800854C0[(r + 0x400) & 0xFFF];
            pos.vx = (-(sn << 9) >> 12) + d->pos[i].vx;
            pos.vy = d->unkAE;
            pos.vz = ((cs << 9) >> 12) + d->pos[i].vz;
            if (func_8002501C(&pos, &d->rot[0], 0xFFF, 0, &part.anim) == 9) {
                ot = &D_800A32E4[D_800A326C];
                if (ot >= D_800A32E4 && ot < D_800A32E4 + 0x9FF) {
                    AddPrims(ot, D_800A2FAC + 0x14, D_800A2FAC);
                }
            }
            break;
        }
    }
}
#endif

#ifndef NON_MATCHING
INCLUDE_RODATA("asm/dh1/nonmatchings/dh1_2", jtbl_8007B0E4);
#endif

typedef struct {
    Unk8002A35C pos;
    u8 pad6[0x218];
    s16 radius;
} Unk80057918;

extern s16 D_800854C0[];

void func_80057918(Unk80057918 *p, s16 color) {
    Unk8002A35C v;
    s16 a;
    s16 r;
    s32 dx, dz;

    func_8002A270(&p->pos, color);
    for (a = 0; a < 0x1000; a += 0x80) {
        r = p->radius;
        dx = D_800854C0[a & 0xFFF] * r;
        dz = D_800854C0[(a + 0x400) & 0xFFF] * r;
        v.x = (dx >> 12) + p->pos.x;
        v.y = p->pos.y;
        v.z = p->pos.z - (dz >> 12);
        func_8002A270(&v, (p->radius >> 7) + 7);
    }
}

typedef struct {
    s16 x, y, z;
    u8 pad6[0xC];
    s16 unk12;
    u8 pad14[0xDE];
    s16 unkF2;
    s16 unkF4;
    s16 unkF6;
    s16 unkF8[3];
    u8 padFE[2];
    s16 unk100;
} Unk80057A10_Player;

extern void func_80060A80(Unk8002A35C *, s16, s16);
extern s16 D_800A344C;
extern s16 D_800A32CC;
extern s16 D_800A3174;

void func_80057A10(void) {
    Unk8003D280 *d = (Unk8003D280 *)D_800A317C->vals;
    Unk80057A10_Player *player;
    struct Task *self;
    s32 params[6];
    s32 xy;
    s16 vol;
    s16 vpan;
    s16 pan;
    s16 big;
    s16 any;
    s16 i;

    PushMatrix();
    SetRotMatrix(&D_801C0B64);
    SetTransMatrix(&D_801C0B64);
    D_800A326C = RotTransPers((SVECTOR *)d, &xy, (s32 *)&D_800A2EFC, &D_800A3394) >> 1;
    D_800A32E4 -= 30;
    if (D_800A326C > D_800A2A22) {
        func_80032344((Unk80032344 *)&d->body[0], 1);
    } else {
        func_80032344((Unk80032344 *)&d->body[0], 0);
    }
    D_800A32E4 += 30;
    PopMatrix();
    d->unk21E = (d->unk21E + 0x80) & 0x7FF;
    switch (d->unkA0) {
    case 0:
        func_800572F4((Unk800572F4 *)d);
        d->body[0].pos.vy = d->unk9E + d->unkA2;
        d->unkA2 += d->unk218;
        vol = func_800296F8(0x400, 0x480, d->unkA2 < 0 ? -d->unkA2 : d->unkA2);
        vpan = func_800508F0(&d->body[0].pos);
        pan = func_80050974(&d->body[0].pos, 0x3FFF);
        func_80050288(d->unk220, vol);
        func_80050158(d->unk220, pan, vpan);
        if (d->unkA2 == 0) {
            d->unkA0++;
            d->unkA8->unkA = 0x1F;
            func_80050358(d->unk220);
            params[0] = 0x17;
            params[1] = func_80050974(&d->body[0].pos, 0x3FFF);
            params[2] = func_800508F0(&d->body[0].pos) * 4;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            d->unk220 = func_8004FB78(params);
            params[0] = 0x18;
            params[1] = func_80050974(&d->body[0].pos, 0x3FFF);
            params[2] = func_800508F0(&d->body[0].pos) * 4;
            params[3] = 0x400;
            params[4] = 0;
            params[5] = 0;
            d->unk220 = func_8004FB78(params);
        }
        if (d->unk21C != 0) {
            func_80057918((Unk80057918 *)d, 6);
        }
        break;
    case 1:
        func_800572F4((Unk800572F4 *)d);
        d->body[0].pos.vy = d->unk9E;
        d->unkA8->unkA--;
        d->unkA2++;
        if (d->unk21C != 0) {
            func_80057918((Unk80057918 *)d, 6);
        }
        if (d->unkA2 == 0x20) {
            if (d->unk21C == 0) {
                func_8003D280();
            } else {
                d->unkA8->unk4C = -1;
            }
            any = 0;
            d->unkA0++;
            d->unkA8->unkA = 0;
            big = 0;
            for (i = 0; i < d->count; i++) {
                switch (D_800A2F1C[d->ids[i] * 0x1C]) {
                case 0:
                case 4:
                case 13:
                case 14:
                    break;
                case 6:
                case 12:
                case 15:
                case 16:
                case 17:
                    big = -1;
                default:
                    any = -1;
                    break;
                }
            }
            if (big != 0) {
                params[0] = 0x3D;
            } else if (any != 0) {
                params[0] = 0x38;
            } else {
                break;
            }
            params[1] = func_80050974((SVECTOR *)d, 0x3FFF);
            params[2] = func_800508F0((SVECTOR *)d) * 4;
            params[3] = (s16)func_8001E9DC(0x100) + 0x380;
            params[4] = 0;
            params[5] = 1;
            params[3] += D_801C1EF0.unk6;
            func_8004FB78(params);
        }
        break;
    case 2:
        if (d->unk21C == 0) {
            if (++d->unkA2 >= 0x78) {
                d->unkA2 = 0;
                d->unkA0++;
                params[0] = 0x18;
                params[1] = func_80050974(&d->body[0].pos, 0x3FFF);
                params[2] = func_800508F0(&d->body[0].pos) * 4;
                params[3] = 0x400;
                params[4] = 0;
                params[5] = 0;
                d->unk220 = func_8004FB78(params);
            }
            break;
        }
        func_80057918((Unk80057918 *)d, 4);
        func_800572F4((Unk800572F4 *)d);
        if (D_800A32CC == 0) {
            if (D_801F7D50.unk0 != NULL) {
                player = (Unk80057A10_Player *)D_801F7D50.unk0->vals;
                xy = func_8002A35C((Unk8002A35C *)player, (Unk8002A35C *)d);
                if ((u32)xy < 0x200) {
                    params[0] = 0x28;
                    params[1] = 0x3FFF;
                    params[2] = 0;
                    params[3] = 0x400;
                    params[4] = 0;
                    params[5] = 1;
                    params[3] += D_801C1EF0.unk6;
                    d->unk220 = func_8004FB78(params);
                    d->unkA2 = 0;
                    d->ids[1] = 0;
                    d->unkA0++;
                    d->count++;
                    d->pos[1].vx = player->x;
                    d->pos[1].vy = player->y;
                    d->pos[1].vz = player->z;
                    d->rot[1].vx = 0;
                    d->rot[1].vy = player->unk12;
                    d->rot[1].vz = 0;
                    D_801D2068.unk2E.unk8 = player->unkF4;
                    D_801D2068.unk2E.unkC = player->unkF2;
                    D_801D2068.unk2E.unkA = player->unkF6;
                    D_801D2068.unk2E.unk0 = player->unk100;
                    D_801D2068.unk2E.unk10 = player->unkF8[0];
                    D_801D2068.unk2E.unk12 = player->unkF8[1];
                    self = D_800A317C;
                    D_801D2068.unk2E.unk14 = player->unkF8[2];
                    D_800A317C = D_801F7D50.unk0;
                    func_80021554();
                    D_800A317C = self;
                    D_801F7D50.unk0 = NULL;
                    D_800A3174 = 0;
                    D_800A32CC = -1;
                }
            }
        } else if ((++d->unkA2 & 0xF) == 3) {
            d->center.vy += 0x400;
            func_80060A80((Unk8002A35C *)d, 0, 0);
            d->center.vy -= 0x400;
        }
        break;
    case 3:
        if (d->unk21C != 0) {
            func_800572F4((Unk800572F4 *)d);
        }
        d->unkA8->unkA++;
        if (++d->unkA2 == 0x20) {
            d->unkA0++;
            d->unkA8->unkA = 0x1F;
            params[0] = 0x16;
            params[1] = func_80050974(&d->body[0].pos, 0x3FFF);
            params[2] = func_800508F0(&d->body[0].pos) * 4;
            params[3] = 0x200;
            params[4] = 0;
            params[5] = 0;
            d->unk220 = func_8004FB78(params);
        }
        break;
    case 4:
        vol = func_800296F8(0x400, 0x480, d->unkA2 < 0 ? -d->unkA2 : d->unkA2);
        vpan = func_800508F0(&d->body[0].pos);
        pan = func_80050974(&d->body[0].pos, 0x3FFF);
        func_80050288(d->unk220, vol);
        func_80050158(d->unk220, pan, vpan);
        if (d->unk21C != 0) {
            func_800572F4((Unk800572F4 *)d);
        }
        d->body[0].pos.vy = d->unk9E + d->unkA2;
        d->unkA2 -= d->unk218;
        if (d->unkA2 == d->unk21A) {
            func_80050358(d->unk220);
            d->unkA0 = 0;
            D_800A3084[d->node].unkE[3] = 0;
            func_80021554();
            D_800A344C--;
        }
        break;
    }
}

INCLUDE_RODATA("asm/dh1/nonmatchings/dh1_2", D_8007B18C);

typedef struct {
    s16 v[5];
} Unk800582A0_Models;

extern Unk800582A0_Models D_8007B18C;

void func_800582A0(Unk800584A4 *obj, s16 type, s16 arg2) {
    Unk800582A0_Models models = D_8007B18C;

    obj->unk8 = 0;
    obj->unkA = func_8001E9DC(0x1000);
    obj->unkC = 0;
    obj->unk10 = 0x1000;
    obj->unk14 = 0x1000;
    obj->unk18 = 0x1000;
    obj->unk94 = 0x100;
    obj->unk98 = 0x200;
    obj->unk9C = 0x100;
    obj->unk7C = obj->unk0;
    obj->unk7E = obj->unk2;
    obj->unk80 = obj->unk4;
    obj->unk86 = obj->unkA;
    obj->unk20 = D_801D70F0[models.v[type - 66]];
    obj->unk2C = arg2 & 0x1F;
    obj->unk30 = arg2 >> 5;
    obj->unk2E = models.v[type - 66];
}

extern void func_800514D8();
extern s16 D_800A61D0[];

void func_800583AC(void *arg0, void *arg1, Unk800584A4 *self) {
    Unk800584A4 *obj = &D_800A3564[self->unkA];
    Unk8002A35C *target;

    if (obj->unk2A != 0) {
        obj->unk86 = obj->unkA = (obj->unkA + 0x10) & 0xFFF;
        func_80032344((Unk80032344 *)obj, 1);
        if (D_801F7D50.unk0 != NULL) {
            target = (Unk8002A35C *)D_801F7D50.unk0->vals;
            if (func_8002A35C((Unk8002A35C *)obj, target) < 0x180 && target->y - obj->unk2 < 0x200) {
                func_8004DE24((Unk80032344 *)obj, 0x50);
                func_800514D8(obj, &obj->unk8, obj->unk2C);
                if (obj->unk30 != 0) {
                    D_800A61D0[obj->unk30] = -1;
                }
                obj->unk2A = 0;
            }
        }
    }
}

extern struct {
    s32 unk0;
} D_801D7184;

void func_800584A4(Unk800584A4 *obj) {
    obj->unk8 = 0;
    obj->unk0 = (obj->unk0 & ~0x1FF) + 0x100;
    obj->unk4 = (obj->unk4 & ~0x1FF) + 0x100;
    obj->unkA = func_8001E9DC(0x1000);
    obj->unkC = 0;
    obj->unk10 = 0x1000;
    obj->unk14 = 0x1000;
    obj->unk18 = 0x1000;
    obj->unk20 = D_801D7184.unk0;
    obj->unk2C = 1;
}

extern Unk800584A4 *D_800A3564;

void func_80058520(void *arg0, void *arg1, Unk800584A4 *self) {
    Unk800584A4 *obj = &D_800A3564[self->unkA];

    if (--obj->unk2C <= 0) {
        obj->unkA += 0x20;
        func_8004DA48(obj, &obj->unk8, 0x25, 0, 0x40, 0, 0x1000, 0x10, (s16)func_8001E9DC(0x200));
        obj->unk2C = 10;
    }
}

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u8 pad6[0xA];
    s16 unk10;
    u8 pad12[2];
    s16 unk14;
    u8 pad16[0xEC];
    s16 unk102;
    u8 pad104[0xE];
    s16 unk112;
} Unk800585D4;

extern void func_800583AC();

void func_800585D4(void) {
    Unk800585D4 *src = (Unk800585D4 *)D_800A317C->vals;
    Unk800584A4 *obj;
    GridCell *cell;
    s16 gx, gz;

    gx = (src->x >> 9) + D_800A79F0.x;
    gz = (src->z >> 9) + D_800A79F0.z;
    cell = D_800A79F0.cells + D_800A79F0.w * gz + gx;
    cell->unk4 = func_800583AC;
    cell->unkA = D_800A3074;
    obj = &D_800A3564[D_800A3074];
    obj->unk2A = -1;
    obj->unk0 = src->x;
    obj->unk2 = src->y;
    obj->unk4 = src->z;
    obj->unk8 = src->unk10;
    obj->unkA = src->unk112;
    obj->unkC = src->unk14;
    obj->unk10 = 0x1000;
    obj->unk14 = 0x1000;
    obj->unk18 = 0x1000;
    obj->unk20 = D_801D70F0[38];
    obj->unk7C = obj->unk0;
    obj->unk7E = obj->unk2;
    obj->unk94 = 0x100;
    obj->unk98 = 0x200;
    obj->unk9C = 0x100;
    obj->unk28 = 0xFF00;
    obj->unk30 = 0;
    obj->unk2E = 0x26;
    obj->unk80 = obj->unk4;
    obj->unk86 = obj->unkA;
    obj->unk2C = src->unk102;
    D_800A3074++;
    func_8003D8EC((Unk80045164 *)src, -1);
    func_80021554();
}

extern s16 D_800A3074;

void func_80058788(void) {
    s16 i;
    s16 count;
    Unk800584A4 *obj;
    GridCell *cell;
    s16 col;
    s16 row;

    count = 0;
    for (i = 0; i < D_800A3074; i++) {
        obj = &D_800A3564[i];
        if (obj->unk28 == 0xFF00) {
            col = (obj->unk0 >> 9) + D_800A79F0.x;
            row = (obj->unk4 >> 9) + D_800A79F0.z;
            count++;
            cell = D_800A79F0.cells + D_800A79F0.w * row + col;
            cell->unk4 = 0;
            cell->unkA = 0;
            obj->unk2A = 0;
        }
    }
    D_800A3074 -= count;
}

typedef struct {
    s16 model;
    s16 animModel;
    s16 frames;
    s16 unk6;
} Unk80058898_Def;

typedef struct {
    s32 model;
    s16 flags[10];
    s16 frames;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
} Unk80058898_Anim;

typedef struct {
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
    u8 pad24[8];
    Unk80058898_Anim anim;
    u8 pad50[0x2C];
    s16 unk7C;
    s16 unk7E;
    s16 unk80;
    u8 pad82[0x12];
    s32 unk94;
    s32 unk98;
    s32 unk9C;
    u8 padA0[6];
    s16 unkA6;
} Unk80058898;

extern Unk80058898_Def D_800851C4[];

void func_80058898(Unk80058898 *obj, s16 type) {
    s16 idx = type - 72;
    s16 model = D_800851C4[idx].model;
    s16 animModel = D_800851C4[idx].animModel;
    Unk80058898_Anim *anim;
    s16 i;

    obj->unkC = 0;
    obj->unkA = 0;
    obj->unk8 = 0;
    obj->unk18 = 0x1000;
    obj->unk14 = 0x1000;
    obj->unk10 = 0x1000;
    obj->unk20 = D_801D70F0[model];
    obj->unk7C = obj->unk0;
    obj->unk7E = obj->unk2;
    obj->unk94 = 0x80;
    obj->unk80 = obj->unk4;
    obj->unk98 = D_800851C4[idx].unk6;
    obj->unk9C = 0x80;
    obj->unkA6 = 0;
    obj->anim.unk1A = 0;
    obj->anim.unk1C = 0;
    anim = &obj->anim;
    if (animModel != -1) {
        anim->model = D_801D70F0[animModel];
        anim->unk20 = anim->frames = D_800851C4[idx].frames;
        anim->unk1E = -1;
        for (i = 0; i < anim->frames; i++) {
            anim->flags[i] = 1;
        }
    } else {
        anim->unk1E = 0;
        anim->frames = 0;
        anim->unk1A = 0;
        anim->unk20 = 0;
    }
}

extern s16 D_801C1EFC;
extern u16 D_8008523C[];

void func_800589E8(void *arg0, void *arg1, Unk800584A4 *self) {
    Unk800584A4 *obj = &D_800A3564[self->unkA];
    Unk8003516C_Faces *faces = &((Unk8003516C *)obj)->faces;
    Unk80032344_Face *f;
    s32 params[6];
    s16 i;

    if (obj->unk2A == 0) {
        return;
    }
    if (obj->unkA6 != 0) {
        func_8003516C((Unk8003516C *)obj);
        if (D_801C1EFC != 0) {
            params[0] = 0x2B;
            params[1] = func_80050974((SVECTOR *)obj, 0x3FFF);
            params[2] = func_800508F0((SVECTOR *)obj) * 4;
            params[3] = 0x500;
            params[4] = 0;
            params[5] = 0;
            func_8004FB78(params);
        }
    }
    obj->unkA6 = 0;
    obj->unk86 = obj->unkA;
    func_80042538((Obj *)&obj->unk7C);
    func_80032344((Unk80032344 *)obj, 1);
    if (faces->state != 0) {
        obj->unk8 = D_8008523C[faces->state];
        obj->unkA += 0x10;
        faces->state--;
    }
    if (faces->left == 0) {
        return;
    }
    if (faces->timer != 0) {
        faces->timer--;
    }
    SetRotMatrix(&D_801FB868);
    SetTransMatrix(&D_801FB868);
    f = (Unk80032344_Face *)(faces->data + 8);
    for (i = 0; i < faces->count; i++, f++) {
        if (faces->used[i] != 0) {
            D_8007FF9C[f->flags & 0x1F](f);
        }
    }
    SetRotMatrix(&D_801C0B64);
    SetTransMatrix(&D_801C0B64);
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 pad4;
    s16 unk6;
    u8 r;
    u8 g;
    u8 b;
    u8 pad9;
    s16 unkC;
} Unk80058C04_Glow;

typedef struct {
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
    u8 pad24[8];
    Unk80058C04_Glow glow;
    u8 pad3A[0x42];
    s16 unk7C;
    s16 unk7E;
    s16 unk80;
    u8 pad82[4];
    s16 unk86;
    u8 pad88[0xC];
    s32 unk94;
    s32 unk98;
    s32 unk9C;
    u8 padA0[6];
    s16 unkA6;
} Unk80058C04;

void func_80058C04(Unk80058C04 *obj, s16 type, s16 flags) {
    s16 idx;
    s16 on;
    s16 dir;
    Unk80058C04_Glow *glow;

    obj->unk2 = (flags & 0x3F) << 6;
    on = flags & 0x80;
    dir = (flags & 0xC0) << 4;
    idx = type - 0x30;
    glow = &obj->glow;
    obj->unk2 += D_80080A18[D_800A307C];
    obj->unkC = 0;
    obj->unkA = 0;
    obj->unk8 = 0;
    obj->unk18 = 0x1000;
    obj->unk14 = 0x1000;
    obj->unk10 = 0x1000;
    obj->unk20 = D_801D70F0[idx];
    obj->unk7C = obj->unk0;
    obj->unk7E = obj->unk2 - 0x180;
    obj->unk80 = obj->unk4;
    obj->unkA6 = 0;
    obj->unk86 = 0;
    obj->unk94 = 0x60;
    obj->unk98 = 0x800;
    obj->unk9C = 0x60;
    obj->glow.unk0 = func_8001E9DC(0x1000);
    obj->glow.unk6 = 0x2FD4;
    if (idx == 11) {
        obj->glow.unk2 = -1;
    } else {
        obj->glow.unk2 = 0;
    }
    glow->unkC = 0;
    switch (idx) {
    case 0:
        if (on) {
            glow->r = 0x40;
            glow->g = 0x40;
            glow->b = 0x40;
        } else {
            glow->r = 0x10;
            glow->g = 0x10;
            glow->b = 0x40;
        }
        break;
    case 1:
        if (on) {
            glow->r = 0x40;
            glow->g = 0x10;
            glow->b = 0x40;
        } else {
            glow->r = 0x50;
            glow->g = 0x10;
            glow->b = 0x10;
        }
        break;
    case 2:
        if (on) {
            glow->r = 0x10;
            glow->g = 0x40;
            glow->b = 0x10;
            break;
        }
    case 11:
        glow->r = 0x40;
        glow->g = 0x40;
        glow->b = 0x10;
        break;
    case 42:
        glow->r = 0x10;
        glow->g = 0x40;
        glow->b = 0x10;
        glow->unk6 = 0x4000;
        obj->unk20 = D_801D70F0[62];
        obj->unkA = dir;
        glow->unkC = 999;
        break;
    case 43:
        glow->r = 0x10;
        glow->g = 0x40;
        glow->b = 0x10;
        glow->unk6 = 0x4000;
        obj->unk20 = D_801D70F0[63];
        obj->unkA = dir;
        glow->unkC = 999;
        break;
    case 44:
        glow->r = 0x40;
        glow->g = 0x10;
        glow->b = 0x10;
        glow->unk6 = 0x4000;
        obj->unk20 = D_801D70F0[64];
        obj->unkA = dir;
        glow->unkC = 999;
        break;
    }
}
