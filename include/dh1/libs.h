#ifndef DH1_LIBS_H
#define DH1_LIBS_H

/* PsyQ and pad library functions called by DH1's game code. */

#include "common.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "task.h"
#include "dh1/cd.h"
#include "dh1/menu.h"
#include "dh1/object.h"
#include "dh1/prim.h"
#include "dh1/state.h"
#include "dh1/vec.h"
#include "dh1/world.h"

extern void AddPrim(void *ot, void *p);
extern void AddPrims(void *ot, void *p0, void *p1);
extern VECTOR *ApplyMatrix(MATRIX *m, SVECTOR *v0, VECTOR *v1);
extern int CdControl(unsigned char com, unsigned char *param, unsigned char *result);
extern void CdDataCallback(void (*func)());
extern int CdGetToc(u8 (*loc)[4]);
extern int CdInit(void);
extern CdlLOC *CdIntToPos(int i, CdlLOC *p);
extern int CdPosToInt(CdlLOC *p);
extern int CdRead(int sectors, u32 *buf, int mode);
extern int CdRead2(long mode);
extern void CdReadCallback(void (*func)());
extern int CdReadSync(int mode, u8 *result);
extern void CdReadyCallback(void (*func)());
extern int CdReset(int mode);
extern CdlFILE *CdSearchFile(CdlFILE *fp, char *name);
extern void CdSetDebug(int level);
extern int CdSync(int mode, unsigned char *result);
extern s32 ClearImage(RECT *rect, u8 r, u8 g, u8 b);
extern u32 *ClearOTagR(u32 *ot, s32 n);
extern long CloseEvent(long event);
extern void DecDCTReset(s32 mode);
extern void DecDCTin(u32 *buf, s32 mode);
extern void DecDCTout(u32 *buf, s32 size);
extern void DecDCToutCallback(void (*func)());
extern s32 DecDCTvlc(u32 *bs, u32 *buf);
extern void DrawOTag(u32 *ot);
extern void DrawPrim(void *p);
extern s32 DrawSync(s32 mode);
extern int DrawSyncCallback(void (*func)(void));
extern long EnableEvent(long event);
extern void FlushCache(void);
extern u16 GetClut(s32 x, s32 y);
extern u16 GetTPage(s32 tp, s32 abr, s32 x, s32 y);
extern void InitGeom(void);
extern void InitPAD(u8 *bufA, s32 lenA, u8 *bufB, s32 lenB);
extern void LoadAverageShort12(SVECTOR *v0, SVECTOR *v1, s32 p0, s32 p1, SVECTOR *v2);
extern void LoadClut(u16 *clut, s32 x, s32 y);
extern void LoadTPage(void *pix, s32 tp, s32 abr, s16 x, s32 y, s32 w, s32 h);
extern MATRIX *MulMatrix2(MATRIX *m0, MATRIX *m1);
extern long OpenEvent(unsigned long desc, long spec, long mode, long (*func)());
extern u32 PadRead(int id);
extern void PadStop(void);
extern void PopMatrix(void);
extern void PushMatrix(void);
extern DISPENV *PutDispEnv(DISPENV *env);
extern DRAWENV *PutDrawEnv(DRAWENV *env);
extern int ResetCallback(void);
extern int ResetGraph(int mode);
extern MATRIX *RotMatrix(SVECTOR *r, MATRIX *m);
extern s32 RotNclip3(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, s32 *sxy0, s32 *sxy1, s32 *sxy2, s32 *p, s32 *otz, s32 *flag);
extern s32 RotNclip4(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, SVECTOR *v3, s32 *sxy0, s32 *sxy1, s32 *sxy2, s32 *sxy3, s32 *p, s32 *otz, s32 *flag);
extern s32 RotTrans(SVECTOR *v, VECTOR *r, s32 *flag);
extern s32 RotTransPers(SVECTOR *v0, s32 *sxy, s32 *p, s32 *flag);
extern s32 RotTransPers3(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, s32 *sxy0, s32 *sxy1, s32 *sxy2, s32 *p, s32 *flag);
extern s32 RotTransPers4(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, SVECTOR *v3, s32 *sxy0, s32 *sxy1, s32 *sxy2, s32 *sxy3, s32 *p, s32 *flag);
extern void RotTransSV(SVECTOR *v, SVECTOR *out, s32 *flag);
extern MATRIX *ScaleMatrix(MATRIX *m, VECTOR *v);
extern DISPENV *SetDefDispEnv(DISPENV *env, int x, int y, int w, int h);
extern void SetDispMask(s32 mask);
extern void SetDrawArea(DR_AREA *p, RECT *r);
extern DRAWENV *SetDrawEnv(DR_ENV *dr_env, DRAWENV *env);
extern void SetDrawMode(DR_MODE *p, s32 dfe, s32 dtd, s32 tpage, RECT *tw);
extern void SetFarColor(long r, long g, long b);
extern void SetFogFar(long a, long h);
extern void SetFogNear(s32 a, s32 h);
extern int SetGraphDebug(int level);
extern void SetLineF2(LINE_F2 *p);
extern void SetLineG2(LINE_G2 *p);
extern void SetPolyF3(void *p);
extern void SetPolyF4(void *p);
extern void SetPolyFT3(void *p);
extern void SetPolyFT4(void *p);
extern void SetPolyG3(void *p);
extern void SetPolyG4(void *p);
extern void SetRotMatrix(MATRIX *m);
extern void SetSemiTrans(void *p, s32 abe);
extern void SetShadeTex(void *p, s32 tge);
extern void SetTile(TILE *p);
extern void SetTransMatrix(MATRIX *m);
extern void SpuFree(s32 addr);
extern s32 SpuIsTransferCompleted(s32 flag);
extern s32 SquareRoot0(s32 a);
extern s32 StFreeRing(u32 *base);
extern s32 StGetNext(u32 **addr, u32 **header);
extern void StSetRing(u32 *ring_addr, u32 ring_size);
extern void StSetStream(u32 mode, u32 start_frame, u32 end_frame, void (*func1)(), void (*func2)());
extern void StartCARD(void);
extern long StartPAD(void);
extern long StopCARD(void);
extern void StopPAD(void);
extern void StoreImage(RECT *rect, u32 *p);
extern long TestEvent(long event);
extern int VSync(int mode);
extern int VSyncCallback(void (*f)(void));
extern void _bu_init(void);
extern void _card_auto(long val);
extern long _card_info(long chan);
extern long _card_read(long chan, long block, unsigned char *buf);
extern s32 close(s32 fd);
extern int delete(char *name);
extern long format(char *fs);
extern void gteMIMefunc(SVECTOR *otp, SVECTOR *dfp, s32 n, s32 p);
extern int printf(const char *fmt, ...);
extern s32 read(s32 fd, void *buf, s32 n);
extern char *strcpy(char *dst, const char *src);
extern s32 write(s32 fd, void *buf, s32 n);
extern void func_8006B340(unsigned long spec, unsigned short target, long mode);
extern s32 func_8006B350(unsigned long spec);
extern void func_8006B360(unsigned long spec);
extern void func_8006B370(unsigned long spec);
extern void func_8006B3C0(void);
extern void func_8006B3D0(void);
extern void func_8006B3E0(s32);
extern MATRIX *func_80070C9C(MATRIX *m, VECTOR *v);
extern void func_80070F5C(s32 *sz0, s32 *sz1, s32 *sz2);
extern void func_80070F7C(s32 *sz0, s32 *sz1, s32 *sz2, s32 *sz3);
extern void func_80070FBC(s32 a, s32 b);
extern void func_80070FDC(s32 mask);
extern s32 func_800711AC(s32 sxy0, s32 sxy1, s32 sxy2);
extern s32 func_800711DC(void);
extern void func_80074D48(void);
extern void func_80076F04(void);
extern int func_80079E58(char *buf, char *fmt, ...);

#endif /* DH1_LIBS_H */
