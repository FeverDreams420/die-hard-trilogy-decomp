#include "common.h"
#include "psyq/stdarg.h"
#include "psyq/libgpu.h"
#include "psyq/libcd.h"

INCLUDE_ASM("asm/dh3/nonmatchings/psyq", start);

void __main(void) {
}

void SpuSetVoiceAttr(void *attr) {
    _SpuSetVoiceAttr(attr, 0, 0x17, 0);
}

/* SpuVoiceAttr with the volumes written out */
typedef struct {
    u32 voice, mask;
    s16 volLeft, volRight, volmodeLeft, volmodeRight, volxLeft, volxRight;
    u16 pitch, note, sample_note;
    s16 envx;
    u32 addr, loop_addr;
    int a_mode, s_mode, r_mode;
    u16 ar, dr, sr, rr, sl, adsr1, adsr2;
} VoiceAttr;
extern volatile u16 *gSpuRegs;
extern u16 gSpuCentreNotes[];
u16 _spu_note2pitch(u16 centerNote, u16 centerFine, u16 note, u16 fine);

int _SpuSetVoiceAttr(VoiceAttr *attr, int min, int max, int nowait) {
    u16 left = 0, right = 0;
    u32 mask = attr->mask;
    int all = mask == 0;
    int v, reg, mode;
    u16 x, c, centre, note;

    if (min < 0) {
        min = 0;
    }
    if (min >= 24) {
        return -3;
    }
    if (max >= 24) {
        max = 23;
    }
    if (max < 0 || max < min) {
        return -3;
    }
    max++;
    for (v = min; v < max; v++) {
        if (attr->voice & (1 << v)) {
            reg = v * 8;
            if (all || (mask & 0x10)) {
                gSpuRegs[reg + 2] = attr->pitch;
            }
            if (all || (mask & 0x40)) {
                gSpuCentreNotes[v] = attr->sample_note;
            }
            if (all || (mask & 0x20)) {
                centre = gSpuCentreNotes[v];
                note = attr->note;
                gSpuRegs[reg + 2] = _spu_note2pitch(centre >> 8, centre & 0xFF, note >> 8, note & 0xFF);
            }
            if (all || (mask & 0x80)) {
                _spu_FsetRXXa(reg | 3, attr->addr);
            }
            if (all || (mask & 0x800)) {
                if (all || (mask & 0x100)) {
                    switch (attr->a_mode) {
                    case 1:
                        mode = 0;
                        break;
                    case 5:
                        mode = 0x80;
                        break;
                    default:
                        mode = 0;
                        break;
                    }
                } else {
                    mode = 0;
                }
                if (attr->ar > 0x7F) {
                    x = 0x7F;
                } else {
                    x = attr->ar;
                }
                c = gSpuRegs[reg + 4];
                c = (c & 0xFF) | ((x | mode) << 8);
                gSpuRegs[reg + 4] = c;
            }
            if (all || (mask & 0x1000)) {
                if (attr->dr > 0xF) {
                    x = 0xF;
                } else {
                    x = attr->dr;
                }
                c = gSpuRegs[reg + 4];
                c = (c & 0xFF0F) | (x << 4);
                gSpuRegs[reg + 4] = c;
            }
            if (all || (mask & 0x8000)) {
                if (attr->sl > 0xF) {
                    x = 0xF;
                } else {
                    x = attr->sl;
                }
                c = gSpuRegs[reg + 4];
                c = (c & 0xFFF0) | x;
                gSpuRegs[reg + 4] = c;
            }
            if (all || (mask & 0x2000)) {
                if (all || (mask & 0x200)) {
                    switch (attr->s_mode) {
                    case 1:
                        mode = 0;
                        break;
                    case 3:
                        mode = 0x100;
                        break;
                    case 5:
                        mode = 0x200;
                        break;
                    case 7:
                        mode = 0x300;
                        break;
                    default:
                        mode = 0x100;
                        break;
                    }
                } else {
                    mode = 0;
                }
                if (attr->sr > 0x7F) {
                    x = 0x7F;
                } else {
                    x = attr->sr;
                }
                c = gSpuRegs[reg + 5];
                c = (c & 0x3F) | ((x | mode) << 6);
                gSpuRegs[reg + 5] = c;
            }
            if (all || (mask & 0x4000)) {
                if (all || (mask & 0x400)) {
                    switch (attr->r_mode) {
                    case 3:
                        mode = 0;
                        break;
                    case 7:
                        mode = 0x20;
                        break;
                    default:
                        mode = 0;
                        break;
                    }
                } else {
                    mode = 0;
                }
                if (attr->rr > 0x1F) {
                    x = 0x1F;
                } else {
                    x = attr->rr;
                }
                c = gSpuRegs[reg + 5];
                c = (c & 0xFFC0) | (x | mode);
                gSpuRegs[reg + 5] = c;
            }
            if (all || (mask & 0x20000)) {
                gSpuRegs[reg + 4] = attr->adsr1;
            }
            if (all || (mask & 0x40000)) {
                gSpuRegs[reg + 5] = attr->adsr2;
            }
            if (all || (mask & 0x10000)) {
                _spu_FsetRXXa(reg | 7, attr->loop_addr);
            }
            if (all || (mask & 1)) {
                if (all || (mask & 4)) {
                    switch (attr->volmodeLeft) {
                    case 1:
                        mode = 0x8000;
                        break;
                    case 2:
                        mode = 0x9000;
                        break;
                    case 3:
                        mode = 0xA000;
                        break;
                    case 4:
                        mode = 0xB000;
                        break;
                    case 5:
                        mode = 0xC000;
                        break;
                    case 6:
                        mode = 0xD000;
                        break;
                    case 7:
                        mode = 0xE000;
                        break;
                    case 0:
                    default:
                        left = attr->volLeft;
                        mode = 0;
                        break;
                    }
                } else {
                    left = attr->volLeft;
                    mode = 0;
                }
                if (mode) {
                    if (attr->volLeft >= 0x80) {
                        left = 0x7F;
                    } else if (attr->volLeft < 0) {
                        left = 0;
                    } else {
                        left = attr->volLeft;
                    }
                }
                c = left & 0x7FFF;
                gSpuRegs[reg + 0] = c | mode;
            }
            if (all || (mask & 2)) {
                if (all || (mask & 8)) {
                    switch (attr->volmodeRight) {
                    case 1:
                        mode = 0x8000;
                        break;
                    case 2:
                        mode = 0x9000;
                        break;
                    case 3:
                        mode = 0xA000;
                        break;
                    case 4:
                        mode = 0xB000;
                        break;
                    case 5:
                        mode = 0xC000;
                        break;
                    case 6:
                        mode = 0xD000;
                        break;
                    case 7:
                        mode = 0xE000;
                        break;
                    case 0:
                    default:
                        right = attr->volRight;
                        mode = 0;
                        break;
                    }
                } else {
                    right = attr->volRight;
                    mode = 0;
                }
                if (mode) {
                    if (attr->volRight >= 0x80) {
                        right = 0x7F;
                    } else if (attr->volRight < 0) {
                        right = 0;
                    } else {
                        right = attr->volRight;
                    }
                }
                c = right & 0x7FFF;
                gSpuRegs[reg + 1] = c | mode;
            }
        }
    }
    if (nowait == 0) {
        volatile int i, n = 1;
        for (i = 0; i < 2; i++) {
            n *= 13;
        }
    }
    return 0;
}

extern volatile u16 *gSpuRegs;
extern u32 gSpuKeyStat;

int SpuGetKeyStatus(u32 voice) {
    int i;
    int ch = -1;
    u16 env;

    for (i = 0; i < 24; i++) {
        if (voice & (1 << i)) {
            ch = i;
            break;
        }
    }
    if (ch == -1) {
        return -1;
    }
    env = gSpuRegs[ch * 8 + 6];
    if (gSpuKeyStat & (1 << ch)) {
        if (env) {
            return 1;
        }
        return 3;
    }
    if (env) {
        return 2;
    }
    return 0;
}

extern u16 D_8009DE9C[];

u16 _spu_note2pitch(u16 centerNote, u16 centerFine, u16 note, u16 fine) {
    s16 f, i, oct;
    int carry;
    u16 pitch;
    int k;

    f = (fine + centerFine) / 8;
    carry = 0;
    while (f >= 16) {
        f -= 16;
        carry++;
    }
    if (f < 0) {
        f = 0;
    }
    i = carry + (note + 60 - centerNote);
    k = i % 12;
    oct = i / 12 - 5;
    pitch = D_8009DE9C[(k << 4) + f];
    if (oct > 0) {
        pitch = pitch << oct;
    } else if (oct < 0) {
        pitch = pitch >> -oct;
    }
    return pitch;
}

int _spu_pitch2note(u16 centerNote, u16 centerFine, u16 pitch) {
    int i, oct = 0;
    int step, off, note, n, f, fine;

    for (i = 0; i < 16; i++) {
        if ((pitch >> i) & 1) {
            oct = i;
        }
    }
    step = (1 << (oct + 1)) - (1 << oct);
    off = pitch - (1 << oct);
    n = off * 12;
    n = n / step;
    f = centerFine + (off - step * n / 12) * 1536 / step;
    note = centerNote + (oct - 12) * 12 + n;
    fine = f % 128;
    note += f >= 128;
    if (note < 0) {
        return -1;
    }
    if (note >= 128) {
        return -1;
    }
    return (note << 8) | fine;
}

typedef struct {
    u32 mask;
    u16 dAPF1, dAPF2, vIIR, vCOMB1, vCOMB2, vCOMB3, vCOMB4, vWALL, vAPF1, vAPF2, mLSAME, mRSAME, mLCOMB1, mRCOMB1,
        mLCOMB2, mRCOMB2, dLSAME, dRSAME, mLDIFF, mRDIFF, mLCOMB3, mRCOMB3, mLCOMB4, mRCOMB4, dLDIFF, dRDIFF, mLAPF1,
        mRAPF1, mLAPF2, mRAPF2, vLIN, vRIN;
} SpuReverbRegs;

static __inline__ void copy_bytes(u8 *dst, u8 *src, int n) {
    while (n--) {
        *dst++ = *src++;
    }
}

/* SpuReverbAttr with the depth written out */
typedef struct {
    u32 mask;
    int mode;
    u16 left, right;
    int delay, feedback;
} ReverbAttr;
extern volatile u16 *gSpuRegs;
extern SpuReverbRegs gSpuReverbParams[];
extern u32 gSpuReverbAreaAddrs[];
extern int gSpuReverbAreaAddr;
extern volatile int gSpuReverbMode;
extern volatile u16 gSpuReverbDepthLeft, gSpuReverbDepthRight;
extern int gSpuReverbDelay, gSpuReverbFeedback;

int SpuSetReverbModeParam(ReverbAttr *attr) {
    SpuReverbRegs regs;
    int on = 0, modeSet = 0, delaySet = 0;
    int clear = 0;
    int feedbackSet = 0;
    u32 mask = attr->mask, mode;
    u16 c;
    int all = mask == 0, same, cross, idx;

    regs.mask = 0;
    if (all || (mask & 1)) {
        mode = attr->mode;
        if (mode & 0x100) {
            mode &= ~0x100;
            clear = 1;
        }
        if (mode >= 10 || _SpuIsInAllocateArea_(gSpuReverbAreaAddrs[mode])) {
            return -1;
        }
        modeSet = 1;
        gSpuReverbMode = mode;
        idx = gSpuReverbMode;
        gSpuReverbAreaAddr = gSpuReverbAreaAddrs[idx];
        copy_bytes((u8 *)&regs, (u8 *)&gSpuReverbParams[idx], sizeof(regs));
        switch (gSpuReverbMode) {
        case 7:
            gSpuReverbFeedback = 127;
            gSpuReverbDelay = 127;
            break;
        case 8:
            gSpuReverbFeedback = 0;
            gSpuReverbDelay = 127;
            break;
        default:
            gSpuReverbFeedback = 0;
            gSpuReverbDelay = 0;
            break;
        }
    }
    if (all || (mask & 8)) {
        switch (gSpuReverbMode) {
        case 7:
        case 8:
            delaySet = 1;
            if (!modeSet) {
                copy_bytes((u8 *)&regs, (u8 *)&gSpuReverbParams[gSpuReverbMode], sizeof(regs));
                regs.mask = 0xC011C00;
            }
            gSpuReverbDelay = attr->delay;
            same = (gSpuReverbDelay << 13) / 127;
            cross = (gSpuReverbDelay << 12) / 127;
            regs.mLSAME = same - regs.dAPF1;
            regs.mRSAME = cross - regs.dAPF2;
            regs.mLCOMB1 = cross + regs.mRCOMB1;
            regs.dLSAME = cross + regs.dRSAME;
            regs.mLAPF1 = cross + regs.mLAPF2;
            regs.mRAPF1 = cross + regs.mRAPF2;
            break;
        default:
            gSpuReverbDelay = 0;
            break;
        }
    }
    if (all || (mask & 0x10)) {
        switch (gSpuReverbMode) {
        case 7:
        case 8:
            feedbackSet = 1;
            if (!modeSet) {
                if (!delaySet) {
                    copy_bytes((u8 *)&regs, (u8 *)&gSpuReverbParams[gSpuReverbMode], sizeof(regs));
                    regs.mask = 0x80;
                } else {
                    regs.mask |= 0x80;
                }
            }
            gSpuReverbFeedback = attr->feedback;
            regs.vWALL = gSpuReverbFeedback * 0x8100 / 127;
            break;
        default:
            gSpuReverbFeedback = 0;
            break;
        }
    }
    if (modeSet) {
        on = (gSpuRegs[0xD5] >> 7) & 1;
        if (on) {
            c = gSpuRegs[0xD5];
            c &= ~0x80;
            gSpuRegs[0xD5] = c;
        }
    }
    if (!modeSet) {
        if (all || (mask & 2)) {
            gSpuRegs[0xC2] = attr->left;
            gSpuReverbDepthLeft = attr->left;
        }
        if (all || (mask & 4)) {
            gSpuRegs[0xC3] = attr->right;
            gSpuReverbDepthRight = attr->right;
        }
    } else {
        gSpuRegs[0xC2] = 0;
        gSpuRegs[0xC3] = 0;
        gSpuReverbDepthLeft = 0;
        gSpuReverbDepthRight = 0;
    }
    if (modeSet || delaySet || feedbackSet) {
        _spu_setReverbAttr(&regs);
    }
    if (clear) {
        SpuClearReverbWorkArea(gSpuReverbMode);
    }
    if (modeSet) {
        _spu_FsetRXX(0xD1, gSpuReverbAreaAddr, 0);
        if (on) {
            c = gSpuRegs[0xD5];
            c |= 0x80;
            gSpuRegs[0xD5] = c;
        }
    }
    return 0;
}

extern volatile u16 *gSpuRegs;

void _spu_setReverbAttr(SpuReverbRegs *regs) {
    u32 mask = regs->mask;
    int all = mask == 0;

    if (all || (mask & 0x1)) {
        gSpuRegs[0xE0] = regs->dAPF1;
    }
    if (all || (mask & 0x2)) {
        gSpuRegs[0xE1] = regs->dAPF2;
    }
    if (all || (mask & 0x4)) {
        gSpuRegs[0xE2] = regs->vIIR;
    }
    if (all || (mask & 0x8)) {
        gSpuRegs[0xE3] = regs->vCOMB1;
    }
    if (all || (mask & 0x10)) {
        gSpuRegs[0xE4] = regs->vCOMB2;
    }
    if (all || (mask & 0x20)) {
        gSpuRegs[0xE5] = regs->vCOMB3;
    }
    if (all || (mask & 0x40)) {
        gSpuRegs[0xE6] = regs->vCOMB4;
    }
    if (all || (mask & 0x80)) {
        gSpuRegs[0xE7] = regs->vWALL;
    }
    if (all || (mask & 0x100)) {
        gSpuRegs[0xE8] = regs->vAPF1;
    }
    if (all || (mask & 0x200)) {
        gSpuRegs[0xE9] = regs->vAPF2;
    }
    if (all || (mask & 0x400)) {
        gSpuRegs[0xEA] = regs->mLSAME;
    }
    if (all || (mask & 0x800)) {
        gSpuRegs[0xEB] = regs->mRSAME;
    }
    if (all || (mask & 0x1000)) {
        gSpuRegs[0xEC] = regs->mLCOMB1;
    }
    if (all || (mask & 0x2000)) {
        gSpuRegs[0xED] = regs->mRCOMB1;
    }
    if (all || (mask & 0x4000)) {
        gSpuRegs[0xEE] = regs->mLCOMB2;
    }
    if (all || (mask & 0x8000)) {
        gSpuRegs[0xEF] = regs->mRCOMB2;
    }
    if (all || (mask & 0x10000)) {
        gSpuRegs[0xF0] = regs->dLSAME;
    }
    if (all || (mask & 0x20000)) {
        gSpuRegs[0xF1] = regs->dRSAME;
    }
    if (all || (mask & 0x40000)) {
        gSpuRegs[0xF2] = regs->mLDIFF;
    }
    if (all || (mask & 0x80000)) {
        gSpuRegs[0xF3] = regs->mRDIFF;
    }
    if (all || (mask & 0x100000)) {
        gSpuRegs[0xF4] = regs->mLCOMB3;
    }
    if (all || (mask & 0x200000)) {
        gSpuRegs[0xF5] = regs->mRCOMB3;
    }
    if (all || (mask & 0x400000)) {
        gSpuRegs[0xF6] = regs->mLCOMB4;
    }
    if (all || (mask & 0x800000)) {
        gSpuRegs[0xF7] = regs->mRCOMB4;
    }
    if (all || (mask & 0x1000000)) {
        gSpuRegs[0xF8] = regs->dLDIFF;
    }
    if (all || (mask & 0x2000000)) {
        gSpuRegs[0xF9] = regs->dRDIFF;
    }
    if (all || (mask & 0x4000000)) {
        gSpuRegs[0xFA] = regs->mLAPF1;
    }
    if (all || (mask & 0x8000000)) {
        gSpuRegs[0xFB] = regs->mRAPF1;
    }
    if (all || (mask & 0x10000000)) {
        gSpuRegs[0xFC] = regs->mLAPF2;
    }
    if (all || (mask & 0x20000000)) {
        gSpuRegs[0xFD] = regs->mRAPF2;
    }
    if (all || (mask & 0x40000000)) {
        gSpuRegs[0xFE] = regs->vLIN;
    }
    if (all || (mask & 0x80000000)) {
        gSpuRegs[0xFF] = regs->vRIN;
    }
}

/* One block of the SPU RAM allocation table set up by SpuInitMalloc. The top
 * bits of addr flag the entry: 0x80000000 free, 0x40000000 end of table. */

typedef struct {
    u32 addr;
    u32 size;
} SpuMallocRec;
extern SpuMallocRec *gSpuMemList;

int _SpuIsInAllocateArea(u32 addr) {
    int i;
    u32 a;

    for (i = 0;; i++) {
        a = gSpuMemList[i].addr;
        if (a & 0x80000000) {
            continue;
        }
        if (a & 0x40000000) {
            break;
        }
        a &= 0x0FFFFFFF;
        if (a >= addr || addr < a + gSpuMemList[i].size) {
            return 1;
        }
    }
    return 0;
}

extern SpuMallocRec *gSpuMemList;
extern int gSpuAddrShift;

int _SpuIsInAllocateArea_(u32 addr) {
    int i;
    u32 a;

    addr <<= gSpuAddrShift;
    for (i = 0;; i++) {
        a = gSpuMemList[i].addr;
        if (a & 0x80000000) {
            continue;
        }
        if (a & 0x40000000) {
            break;
        }
        a &= 0x0FFFFFFF;
        if (a >= addr || addr < a + gSpuMemList[i].size) {
            return 1;
        }
    }
    return 0;
}

typedef struct {
    s16 left, right;
} SpuVolume;

typedef struct {
    SpuVolume volume;
    int reverb, mix;
} SpuExtAttr;

typedef struct {
    u32 mask;
    SpuVolume mvol, mvolmode, mvolx;
    SpuExtAttr cd, ext;
} SpuCommonAttr;
extern volatile u16 *gSpuRegs;

void SpuSetCommonAttr(SpuCommonAttr *attr) {
    u16 left = 0, right = 0;
    int mode;
    u16 c;
    u32 mask = attr->mask;
    int all = mask == 0;

    if (all || (mask & 1)) {
        if (all || (mask & 4)) {
            switch (attr->mvolmode.left) {
            case 1:
                mode = 0x8000;
                break;
            case 2:
                mode = 0x9000;
                break;
            case 3:
                mode = 0xA000;
                break;
            case 4:
                mode = 0xB000;
                break;
            case 5:
                mode = 0xC000;
                break;
            case 6:
                mode = 0xD000;
                break;
            case 7:
                mode = 0xE000;
                break;
            case 0:
                left = attr->mvol.left;
                mode = 0;
                break;
            default:
                left = attr->mvol.left;
                mode = 0;
                break;
            }
        } else {
            left = attr->mvol.left;
            mode = 0;
        }
        if (mode) {
            if (attr->mvol.left >= 0x80) {
                left = 0x7F;
            } else if (attr->mvol.left < 0) {
                left = 0;
            } else {
                left = attr->mvol.left;
            }
        }
        gSpuRegs[0xC0] = (left & 0x7FFF) | mode;
    }
    if (all || (mask & 2)) {
        if (all || (mask & 8)) {
            switch (attr->mvolmode.right) {
            case 1:
                mode = 0x8000;
                break;
            case 2:
                mode = 0x9000;
                break;
            case 3:
                mode = 0xA000;
                break;
            case 4:
                mode = 0xB000;
                break;
            case 5:
                mode = 0xC000;
                break;
            case 6:
                mode = 0xD000;
                break;
            case 7:
                mode = 0xE000;
                break;
            case 0:
                right = attr->mvol.right;
                mode = 0;
                break;
            default:
                right = attr->mvol.right;
                mode = 0;
                break;
            }
        } else {
            right = attr->mvol.right;
            mode = 0;
        }
        if (mode) {
            if (attr->mvol.right >= 0x80) {
                right = 0x7F;
            } else if (attr->mvol.right < 0) {
                right = 0;
            } else {
                right = attr->mvol.right;
            }
        }
        gSpuRegs[0xC1] = (right & 0x7FFF) | mode;
    }
    if (all || (mask & 0x40)) {
        gSpuRegs[0xD8] = attr->cd.volume.left;
    }
    if (all || (mask & 0x80)) {
        gSpuRegs[0xD9] = attr->cd.volume.right;
    }
    if (all || (mask & 0x100)) {
        if (attr->cd.reverb == 0) {
            c = gSpuRegs[0xD5];
            c &= ~4;
            gSpuRegs[0xD5] = c;
        } else {
            c = gSpuRegs[0xD5];
            c |= 4;
            gSpuRegs[0xD5] = c;
        }
    }
    if (all || (mask & 0x200)) {
        if (attr->cd.mix == 0) {
            c = gSpuRegs[0xD5];
            c &= ~1;
            gSpuRegs[0xD5] = c;
        } else {
            c = gSpuRegs[0xD5];
            c |= 1;
            gSpuRegs[0xD5] = c;
        }
    }
    if (all || (mask & 0x400)) {
        gSpuRegs[0xDA] = attr->ext.volume.left;
    }
    if (all || (mask & 0x800)) {
        gSpuRegs[0xDB] = attr->ext.volume.right;
    }
    if (all || (mask & 0x1000)) {
        if (attr->ext.reverb == 0) {
            c = gSpuRegs[0xD5];
            c &= ~8;
            gSpuRegs[0xD5] = c;
        } else {
            c = gSpuRegs[0xD5];
            c |= 8;
            gSpuRegs[0xD5] = c;
        }
    }
    if (all || (mask & 0x2000)) {
        if (attr->ext.mix == 0) {
            c = gSpuRegs[0xD5];
            c &= ~2;
            gSpuRegs[0xD5] = c;
        } else {
            c = gSpuRegs[0xD5];
            c |= 2;
            gSpuRegs[0xD5] = c;
        }
    }
}

extern volatile u16 *gSpuRegs;

int _spu_reset(void) {
    volatile int i, n;
    u16 c = gSpuRegs[0xD5];

    gSpuRegs[0xD5] = c & 0x7FCF;
    n = 13;
    for (i = 0; i < 240; i++) {
        n *= 3;
    }
    c &= 0xFFCF;
    gSpuRegs[0xD5] = c;
    return 0;
}

static __inline__ void spu_delay(void) {
    volatile int i, n = 13;

    for (i = 0; i < 240; i++) {
        n *= 3;
    }
}

extern volatile u32 *gSpuDpcrReg;
extern int gSpuTransMode, D_8009E044, gSpuWaitCount, gSpuAddrMode, gSpuAddrShift, gSpuAddrUnit, gSpuAddrMask;
extern volatile int gSpuTransferCallback, D_8009E060;
extern int gSpuTransferDone;
extern volatile u16 *gSpuRegs;
extern u16 gSpuTransferAddr;
extern u16 gSpuStartBlock[];
extern char gSpuTimeoutText[], gSpuWaitResetText[];

int _spu_init(int hot) {
    int i;

    *gSpuDpcrReg |= 0xB0000;
    gSpuRegs[0xC0] = 0;
    gSpuRegs[0xC1] = 0;
    gSpuRegs[0xD5] = 0;
    gSpuTransMode = 0;
    D_8009E044 = 0;
    gSpuTransferAddr = 0;
    spu_delay();
    gSpuRegs[0xC0] = 0;
    gSpuRegs[0xC1] = 0;
    gSpuWaitCount = 0;
    while (gSpuRegs[0xD7] & 0x7FF) {
        if (++gSpuWaitCount > 5000) {
            printf(gSpuTimeoutText, gSpuWaitResetText);
            break;
        }
    }
    gSpuAddrMode = 2;
    gSpuAddrShift = 3;
    gSpuAddrUnit = 8;
    gSpuAddrMask = 7;
    gSpuRegs[0xD6] = 4;
    gSpuRegs[0xC2] = 0;
    gSpuRegs[0xC3] = 0;
    gSpuRegs[0xC6] = 0xFFFF;
    gSpuRegs[0xC7] = 0xFFFF;
    gSpuRegs[0xCC] = 0;
    gSpuRegs[0xCD] = 0;
    if (hot == 0) {
        gSpuRegs[0xC8] = 0;
        gSpuRegs[0xC9] = 0;
        gSpuRegs[0xCA] = 0;
        gSpuRegs[0xCB] = 0;
        gSpuRegs[0xD8] = 0;
        gSpuRegs[0xD9] = 0;
        gSpuRegs[0xDA] = 0;
        gSpuRegs[0xDB] = 0;
        gSpuTransferAddr = 0x200;
        _spu_writeByIO(gSpuStartBlock, 16);
        for (i = 0; i < 24; i++) {
            gSpuRegs[i * 8 + 0] = 0;
            gSpuRegs[i * 8 + 1] = 0;
            gSpuRegs[i * 8 + 2] = 0x3FFF;
            gSpuRegs[i * 8 + 3] = 0x200;
            gSpuRegs[i * 8 + 4] = 0;
            gSpuRegs[i * 8 + 5] = 0;
        }
        gSpuRegs[0xC4] |= 0xFFFF;
        gSpuRegs[0xC5] |= 0xFF;
        spu_delay();
        spu_delay();
        spu_delay();
        spu_delay();
        gSpuRegs[0xC6] |= 0xFFFF;
        gSpuRegs[0xC7] |= 0xFF;
        spu_delay();
        spu_delay();
        spu_delay();
        spu_delay();
    }
    gSpuTransferDone = 1;
    gSpuRegs[0xD5] = 0xC000;
    gSpuTransferCallback = 0;
    D_8009E060 = 0;
    return 0;
}

extern volatile u16 *gSpuRegs;
extern u16 gSpuTransferAddr;
extern int gSpuWaitCount;
extern char gSpuTimeoutText[], gSpuWaitReadyText[], gSpuWaitDoneText[];

void _spu_writeByIO(void *addr, u32 size) {
    u16 *p = addr;
    u16 stat = gSpuRegs[0xD7] & 0x7FF;
    u16 c;
    int i, n;

    gSpuRegs[0xD3] = gSpuTransferAddr;
    spu_delay();
    while (size) {
        n = size > 64 ? 64 : size;
        for (i = 0; i < n; i += 2) {
            gSpuRegs[0xD4] = *p++;
        }
        c = gSpuRegs[0xD5];
        c &= ~0x30;
        c |= 0x10;
        gSpuRegs[0xD5] = c;
        spu_delay();
        gSpuWaitCount = 0;
        while (gSpuRegs[0xD7] & 0x400) {
            if (++gSpuWaitCount > 5000) {
                printf(gSpuTimeoutText, gSpuWaitReadyText);
                break;
            }
        }
        spu_delay();
        spu_delay();
        size -= n;
    }
    c = gSpuRegs[0xD5];
    c &= ~0x30;
    gSpuRegs[0xD5] = c;
    gSpuWaitCount = 0;
    while ((gSpuRegs[0xD7] & 0x7FF) != stat) {
        if (++gSpuWaitCount > 5000) {
            printf(gSpuTimeoutText, gSpuWaitDoneText);
            break;
        }
    }
}

#define SPU_DELAY(i, n)           \
    n = 13;                       \
    for (i = 0; i < 240; i++) {   \
        n *= 3;                   \
    }

extern volatile u16 *gSpuRegs;
extern int gSpuDmaRead;
extern volatile int gSpuTransferCallback;

void _spu_FiDMA(void) {
    volatile int i, n;
    int c;

    if (gSpuDmaRead == 0) {
        SPU_DELAY(i, n);
        SPU_DELAY(i, n);
        SPU_DELAY(i, n);
    }
    gSpuRegs[0xD5] &= ~0x30;
    c = 0;
    while (gSpuRegs[0xD5] & 0x30) {
        if (++c > 0xF00) {
            break;
        }
    }
    if (gSpuTransferCallback) {
        ((void (*)())gSpuTransferCallback)();
    } else {
        DeliverEvent(0xF0000009, 0x20);
    }
}

extern volatile u16 *gSpuRegs;
extern int gSpuDmaRead;
extern volatile u32 *gSpuDelayReg, *gSpuDmaAddr, *gSpuDmaCount, *gSpuDmaCtrl;

void _spu_r_(u32 addr, u16 start, int size) {
    volatile int i, n;

    gSpuRegs[0xD3] = start;
    SPU_DELAY(i, n);
    SPU_DELAY(i, n);
    gSpuRegs[0xD5] |= 0x30;
    SPU_DELAY(i, n);
    SPU_DELAY(i, n);
    *gSpuDelayReg = (*gSpuDelayReg & 0xF0FFFFFF) | 0x22000000;
    *gSpuDmaAddr = addr;
    *gSpuDmaCount = (size << 16) | 0x10;
    gSpuDmaRead = 1;
    *gSpuDmaCtrl = 0x01000200;
}

extern volatile u16 *gSpuRegs;
extern int gSpuAddrShift, gSpuDmaRead;
extern u16 gSpuTransferAddr;
extern volatile u32 *gSpuDelayReg, *gSpuDmaAddr, *gSpuDmaCount, *gSpuDmaCtrl;
extern u32 gSpuDmaSource, gSpuDmaBlocks;

/* op 2: set the transfer address, 1: prepare a write, 0: prepare a read, 3: start the DMA (address, size) */
int _spu_t(int op, ...) {
    va_list ap;
    int i;
    u16 c;
    u32 n, ctrl;

    va_start(ap, op);
    switch (op) {
    case 2:
        n = va_next(ap, u32);
        gSpuRegs[0xD3] = gSpuTransferAddr = n >> gSpuAddrShift;
        break;
    case 1:
        gSpuDmaRead = 0;
        i = 0;
        while (gSpuRegs[0xD3] != gSpuTransferAddr) {
            if (++i > 0xF00) {
                return -2;
            }
        }
        c = gSpuRegs[0xD5];
        c &= ~0x30;
        c |= 0x20;
        gSpuRegs[0xD5] = c;
        break;
    case 0:
        gSpuDmaRead = 1;
        i = 0;
        while (gSpuRegs[0xD3] != gSpuTransferAddr) {
            if (++i > 0xF00) {
                return -2;
            }
        }
        c = gSpuRegs[0xD5];
        c |= 0x30;
        gSpuRegs[0xD5] = c;
        break;
    case 3:
        c = gSpuDmaRead == 1 ? 0x30 : 0x20;
        i = 0;
        while ((gSpuRegs[0xD5] & 0x30) != c) {
            if (++i > 0xF00) {
                return -2;
            }
        }
        if (gSpuDmaRead == 1) {
            *gSpuDelayReg = (*gSpuDelayReg & 0xF0FFFFFF) | 0x22000000;
        } else {
            *gSpuDelayReg = (*gSpuDelayReg & 0xF0FFFFFF) | 0x20000000;
        }
        n = va_next(ap, u32);
        gSpuDmaSource = n;
        n = va_next(ap, u32);
        gSpuDmaBlocks = n / 64 + (n % 64 > 0);
        *gSpuDmaAddr = gSpuDmaSource;
        *gSpuDmaCount = (gSpuDmaBlocks << 16) | 0x10;
        ctrl = 0x01000201;
        if (gSpuDmaRead == 1) {
            ctrl = 0x01000200;
        }
        *gSpuDmaCtrl = ctrl;
        break;
    }
    return 0;
}

extern int gSpuTransMode;
extern u16 gSpuTransferAddr;
extern int gSpuAddrShift;

int _spu_write(u8 *addr, u32 size) {
    if (gSpuTransMode == 0) {
        _spu_t(2, gSpuTransferAddr << gSpuAddrShift);
        _spu_t(1);
        _spu_t(3, addr, size);
    } else {
        _spu_writeByIO(addr, size);
    }
    return size;
}

extern u16 gSpuTransferAddr;
extern int gSpuAddrShift;

int _spu_read(int addr, int size) {
    _spu_t(2, gSpuTransferAddr << gSpuAddrShift);
    _spu_t(0);
    _spu_t(3, addr, size);
    return size;
}

extern volatile u16 *gSpuRegs;
extern int gSpuAddrShift;

void _spu_FsetRXX(int index, u32 value, int mode) {
    if (mode == 0) {
        gSpuRegs[index] = value;
    } else {
        gSpuRegs[index] = value >> gSpuAddrShift;
    }
}

extern int gSpuAddrMode, gSpuAddrUnit, gSpuAddrMask, gSpuAddrShift;
extern volatile u16 *gSpuRegs;

int _spu_FsetRXXa(int index, u32 addr) {
    u32 v;

    if (gSpuAddrMode && addr % gSpuAddrUnit) {
        addr += gSpuAddrUnit;
        addr &= ~gSpuAddrMask;
    }
    v = addr >> gSpuAddrShift;
    switch (index) {
    case -1:
        return v & 0xFFFF;
    case -2:
        return addr;
    default:
        gSpuRegs[index] = v;
        return addr;
    }
}

extern volatile u16 *gSpuRegs;
extern int gSpuAddrShift;

int _spu_FgetRXXa(int index, int mode) {
    u16 v = gSpuRegs[index];

    if (mode == -1) {
        return v;
    }
    return v << gSpuAddrShift;
}

extern u32 gSpuReverbAreaAddrs[];
extern u8 gSpuZeroBlock[];
extern int gSpuAddrShift, gSpuTransMode, gSpuEvDma;
extern volatile int gSpuTransferCallback;

int SpuClearReverbWorkArea(u32 mode) {
    int unused, more, restore = 0, old;
    u32 size, addr, len;
    volatile int callback = 0;

    if (mode >= 10 || _SpuIsInAllocateArea_(gSpuReverbAreaAddrs[mode])) {
        return -1;
    }
    if (mode == 0) {
        size = 0x10 << gSpuAddrShift;
        addr = 0xFFF0 << gSpuAddrShift;
    } else {
        size = (0x10000 - gSpuReverbAreaAddrs[mode]) << gSpuAddrShift;
        addr = gSpuReverbAreaAddrs[mode] << gSpuAddrShift;
    }
    old = gSpuTransMode;
    if (old == 1) {
        gSpuTransMode = 0;
        restore = 1;
    }
    more = 1;
    if (gSpuTransferCallback) {
        callback = gSpuTransferCallback;
        gSpuTransferCallback = 0;
    }
    do {
        if (size > 0x400) {
            len = 0x400;
        } else {
            len = size;
            more = 0;
        }
        _spu_t(2, addr);
        _spu_t(1);
        _spu_t(3, gSpuZeroBlock, len);
        WaitEvent(gSpuEvDma);
        size -= 0x400;
        addr += 0x400;
    } while (more);
    if (restore) {
        gSpuTransMode = old;
    }
    if (callback) {
        gSpuTransferCallback = callback;
    }
    return 0;
}

extern u16 gSpuCentreNotes[];
extern u32 gSpuReverbAreaAddrs[];
extern int gSpuReverbOn, gSpuReverbAreaOn, gSpuReverbDelay, gSpuReverbFeedback, gSpuReverbAreaAddr;
extern volatile int gSpuReverbMode;
extern volatile u16 gSpuReverbDepthLeft, gSpuReverbDepthRight;
extern int gSpuTransferMode, gSpuTransMode;
extern u32 gSpuKeyStat;
void SpuStart(void);
void _spu_FsetRXX(int index, u32 value, int mode);

void _SpuInit(int hot) {
    int i;

    ResetCallback();
    _spu_init(hot);
    if (hot == 0) {
        for (i = 0; i < 24; i++) {
            gSpuCentreNotes[i] = 0xC000;
        }
    }
    SpuStart();
    gSpuReverbOn = 0;
    gSpuReverbAreaOn = 0;
    gSpuReverbMode = 0;
    gSpuReverbDepthLeft = 0;
    gSpuReverbDepthRight = 0;
    gSpuReverbDelay = 0;
    gSpuReverbFeedback = 0;
    gSpuReverbAreaAddr = gSpuReverbAreaAddrs[0];
    _spu_FsetRXX(0xD1, gSpuReverbAreaAddr, 0);
    gSpuTransferMode = 0;
    gSpuTransMode = 0;
    gSpuKeyStat = 0;
}

extern int gSpuStarted, gSpuStartState, gSpuEvDma;
void _spu_FiDMA();

void SpuStart(void) {
    if (gSpuStarted == 0) {
        gSpuStarted = 1;
        EnterCriticalSection();
        gSpuStartState = 0;
        _SpuDataCallback(_spu_FiDMA);
        gSpuEvDma = OpenEvent(0xF0000009, 0x20, 0x2000, 0);
        EnableEvent(gSpuEvDma);
        ExitCriticalSection();
    }
}

void *_SpuDataCallback(void (*func)()) {
    return (void *)DMACallback(4, func);
}

typedef struct {
    u32 mask;
    int mode;
    u16 left, right;
    int delay, feedback;
} SpuReverbAttr;
typedef struct {
    int on;
    int mode;
    u16 left, right;
} SpuReverbState;
extern volatile u16 *gSpuRegs;
extern SpuReverbState D_8009E094;

int SpuSetReverbDepth(SpuReverbAttr *attr) {
    u32 mask = attr->mask;
    int all = mask == 0;

    if (all || (mask & 2)) {
        gSpuRegs[0xC2] = attr->left;
        D_8009E094.left = attr->left;
    }
    if (all || (mask & 4)) {
        gSpuRegs[0xC3] = attr->right;
        D_8009E094.right = attr->right;
    }
    return 0;
}

u32 _SpuSetAnyVoice(int on, u32 voices, int lo, int hi);

int SpuSetReverbVoice(int on, u32 voices) {
    return _SpuSetAnyVoice(on, voices, 0xCC, 0xCD);
}

void SsUtReverbOff(void) {
    _SpuInit(0);
}

extern int gSpuReverbOn, gSpuReverbAreaOn, gSpuReverbAreaAddr;
extern volatile u16 *gSpuRegs;

int SpuSetReverb(int on) {
    u16 c;

    switch (on) {
    case 0:
        gSpuReverbOn = 0;
        c = gSpuRegs[0xD5];
        c &= ~0x80;
        gSpuRegs[0xD5] = c;
        break;
    case 1:
        if (gSpuReverbAreaOn != on && _SpuIsInAllocateArea_(gSpuReverbAreaAddr)) {
            gSpuReverbOn = 0;
            c = gSpuRegs[0xD5];
            c &= ~0x80;
            gSpuRegs[0xD5] = c;
        } else {
            gSpuReverbOn = on;
            c = gSpuRegs[0xD5];
            c |= 0x80;
            gSpuRegs[0xD5] = c;
        }
        break;
    }
    return gSpuReverbOn;
}

extern volatile int gSpuTransferCallback, D_8009E060;
extern int gSpuStarted;
extern int gSpuEvDma;

void SpuQuit(void) {
    if (gSpuStarted == 1) {
        gSpuStarted = 0;
        EnterCriticalSection();
        gSpuTransferCallback = 0;
        D_8009E060 = 0;
        _SpuDataCallback(0);
        CloseEvent(gSpuEvDma);
        DisableEvent(gSpuEvDma);
        ExitCriticalSection();
    }
}

extern int gSpuTransferMode, gSpuTransferDone;
extern int gSpuEvDma;

int SpuIsTransferCompleted(int wait) {
    int done;

    if (gSpuTransferMode == 1 || gSpuTransferDone == 1) {
        return 1;
    }
    done = TestEvent(gSpuEvDma);
    if (wait == 1) {
        if (done == 0) {
            while (TestEvent(gSpuEvDma) == 0) {
            }
        }
        done = 1;
        gSpuTransferDone = done;
    } else if (done == 1) {
        gSpuTransferDone = 1;
    }
    return done;
}

extern SpuMallocRec *gSpuMemList;
extern int gSpuMallocUsed, gSpuMallocMax;
extern int gSpuAddrShift;

int SpuInitMalloc(int num, SpuMallocRec *top) {
    if (num > 0) {
        top->addr = 0x40001010;
        gSpuMemList = top;
        gSpuMallocUsed = 0;
        gSpuMallocMax = num;
        top->size = (0x10000 << gSpuAddrShift) - 0x1010;
        return num;
    }
    return 0;
}

extern int gSpuTransferMode, gSpuTransMode;

void SpuSetTransferMode(int mode) {
    int m;

    switch (mode) {
    case 0:
        m = 0;
        break;
    case 1:
        m = 1;
        break;
    default:
        m = 0;
        break;
    }
    gSpuTransferMode = mode;
    gSpuTransMode = m;
}

extern u16 gSpuTransferAddr;

u32 SpuSetTransferStartAddr(u32 addr) {
    gSpuTransferAddr = _spu_FsetRXXa(-1, addr);
    return addr;
}

extern volatile int gSpuTransferCallback;
extern int gSpuTransferDone;

u32 SpuRead(u8 *addr, u32 size) {
    if (size > 0x7F000) {
        size = 0x7F000;
    }
    _spu_write(addr, size);
    if (gSpuTransferCallback == 0) {
        gSpuTransferDone = 0;
    }
    return size;
}

extern volatile u16 *gSpuRegs;
extern u32 gSpuKeyStat;

void SpuSetKey(int on, u32 voices) {
    u32 v = voices & 0xFFFFFF;
    u16 lo = v;
    u16 hi = v >> 16;
    switch (on) {
    case 1:
        gSpuRegs[0xC4] = lo;
        gSpuRegs[0xC5] = hi;
        gSpuKeyStat |= v;
        break;
    case 0:
        gSpuRegs[0xC6] = lo;
        gSpuRegs[0xC7] = hi;
        gSpuKeyStat &= ~v;
        break;
    }
}

extern SpuMallocRec *gSpuMemList;
extern int gSpuReverbAreaOn, gSpuReverbAreaAddr, gSpuAddrShift, gSpuAddrMask, gSpuMallocMax, gSpuMallocUsed;
void _spu_gcSPU(void);

int SpuMalloc(int size) {
    int i = 0;
    int k = -1;
    int reserved, n, last;
    u32 addr, rest, oldAddr, oldSize;

    if (!gSpuReverbAreaOn) {
        reserved = 0;
    } else {
        reserved = (0x10000 - gSpuReverbAreaAddr) << gSpuAddrShift;
    }
    size = (size & ~gSpuAddrMask) ? size + gSpuAddrMask : size;
    size >>= gSpuAddrShift;
    size <<= gSpuAddrShift;
    if (gSpuMemList[0].addr & 0x40000000) {
        k = 0;
    } else {
        _spu_gcSPU();
        for (; i < gSpuMallocMax; i++) {
            if ((gSpuMemList[i].addr & 0x40000000) || ((gSpuMemList[i].addr & 0x80000000) && gSpuMemList[i].size >= size)) {
                k = i;
                break;
            }
        }
    }
    if (k == -1) {
        return -1;
    }
    if (gSpuMemList[k].addr & 0x40000000) {
        if (k >= gSpuMallocMax) {
            return -1;
        }
        if (gSpuMemList[k].size - reserved < size) {
            return -1;
        }
        n = k + 1;
        gSpuMallocUsed = n;
        gSpuMemList[n].addr = ((gSpuMemList[k].addr & 0x0FFFFFFF) + size) | 0x40000000;
        gSpuMemList[n].size = gSpuMemList[k].size - size;
        gSpuMemList[k].size = size;
        gSpuMemList[k].addr &= 0x0FFFFFFF;
        _spu_gcSPU();
        return gSpuMemList[k].addr;
    }
    if (size < gSpuMemList[k].size && gSpuMallocUsed < gSpuMallocMax) {
        addr = gSpuMemList[k].addr + size;
        rest = gSpuMemList[k].size - size;
        last = gSpuMallocUsed;
        oldAddr = gSpuMemList[last].addr;
        oldSize = gSpuMemList[last].size;
        gSpuMemList[last].addr = addr | 0x80000000;
        gSpuMemList[last].size = rest;
        gSpuMallocUsed = last + 1;
        gSpuMemList[last + 1].addr = oldAddr;
        gSpuMemList[last + 1].size = oldSize;
    }
    gSpuMemList[k].size = size;
    gSpuMemList[k].addr &= 0x0FFFFFFF;
    _spu_gcSPU();
    return gSpuMemList[k].addr;
}

extern int gSpuReverbAreaAddr, gSpuReverbAreaOn;

int SpuReserveReverbWorkArea(int on) {
    if (on && !_SpuIsInAllocateArea_(gSpuReverbAreaAddr)) {
        gSpuReverbAreaOn = 1;
        return 1;
    }
    gSpuReverbAreaOn = 0;
    return 0;
}

extern SpuMallocRec *gSpuMemList;
extern int gSpuMallocUsed;

void _spu_gcSPU(void) {
    int i, j;
    u32 addr, size;

    i = 0;
    while (i <= gSpuMallocUsed) {
        if (gSpuMemList[i].addr & 0x80000000) {
            j = i + 1;
            while (1) {
                if (gSpuMemList[j].addr != 0x2FFFFFFF) {
                    break;
                }
                j++;
            }
            if ((gSpuMemList[j].addr & 0x80000000) &&
                (gSpuMemList[j].addr & 0x0FFFFFFF) == (gSpuMemList[i].addr & 0x0FFFFFFF) + gSpuMemList[i].size) {
                gSpuMemList[j].addr = 0x2FFFFFFF;
                gSpuMemList[i].size += gSpuMemList[j].size;
                continue;
            }
        }
        i++;
    }
    for (i = 0; i <= gSpuMallocUsed; i++) {
        if (gSpuMemList[i].size == 0) {
            gSpuMemList[i].addr = 0x2FFFFFFF;
        }
    }
    for (i = 0; i <= gSpuMallocUsed; i++) {
        if (gSpuMemList[i].addr & 0x40000000) {
            break;
        }
        for (j = i + 1; j <= gSpuMallocUsed; j++) {
            if (gSpuMemList[j].addr & 0x40000000) {
                break;
            }
            if ((gSpuMemList[j].addr & 0x0FFFFFFF) < (gSpuMemList[i].addr & 0x0FFFFFFF)) {
                addr = gSpuMemList[i].addr;
                size = gSpuMemList[i].size;
                gSpuMemList[i].addr = gSpuMemList[j].addr;
                gSpuMemList[i].size = gSpuMemList[j].size;
                gSpuMemList[j].addr = addr;
                gSpuMemList[j].size = size;
            }
        }
    }
    for (i = 0; i <= gSpuMallocUsed; i++) {
        if (gSpuMemList[i].addr & 0x40000000) {
            break;
        }
        if (gSpuMemList[i].addr == 0x2FFFFFFF) {
            gSpuMemList[i].addr = gSpuMemList[gSpuMallocUsed].addr;
            gSpuMemList[i].size = gSpuMemList[gSpuMallocUsed].size;
            gSpuMallocUsed = i;
            break;
        }
    }
    for (i = gSpuMallocUsed - 1; i >= 0; i--) {
        if (!(gSpuMemList[i].addr & 0x80000000)) {
            break;
        }
        gSpuMemList[i].addr = (gSpuMemList[i].addr & 0x0FFFFFFF) | 0x40000000;
        gSpuMemList[i].size += gSpuMemList[gSpuMallocUsed].size;
        gSpuMallocUsed = i;
    }
}

extern volatile u16 *gSpuRegs;

u32 _SpuSetAnyVoice(int on, u32 voices, int lo, int hi) {
    u32 v = ((gSpuRegs[hi] & 0xFF) << 16) | gSpuRegs[lo];

    switch (on) {
    case 1:
        v |= voices & 0xFFFFFF;
        gSpuRegs[lo] |= voices;
        gSpuRegs[hi] |= (voices >> 16) & 0xFF;
        break;
    case 0:
        v &= ~(voices & 0xFFFFFF);
        gSpuRegs[lo] &= ~voices;
        gSpuRegs[hi] &= ~((voices >> 16) & 0xFF);
        break;
    }
    return v & 0xFFFFFF;
}

/* CdRead state at 0x800A295C */
typedef struct {
    int sectors;
    u32 *buf;
    u32 *cur;
    int mode;
    int size;
    int remain;
    int last;
    int start;
    int pos;
    void (*syncCallback)();
    void (*readyCallback)();
} CdReadState;
extern volatile CdReadState gCdReadState;
extern char gCdSectorErrorText[];
extern void (*gCdReadCallback)();

void cb_read(u8 intr, u8 *result) {
    CdlLOC loc[4];

    if (intr == 1) {
        if (gCdReadState.remain > 0) {
            if (gCdReadState.size == 0x200) {
                CdGetSector(loc, 3);
                if (CdPosToInt(loc) != gCdReadState.pos) {
                    puts(gCdSectorErrorText);
                    gCdReadState.remain = -1;
                }
            }
            CdGetSector(gCdReadState.cur, gCdReadState.size);
            gCdReadState.cur += gCdReadState.size;
            gCdReadState.remain--;
            gCdReadState.pos++;
        }
    } else {
        gCdReadState.remain = -1;
    }
    gCdReadState.last = VSync(-1);
    if (gCdReadState.remain < 0) {
        cd_read_retry(1);
    }
    if (VSync(-1) > gCdReadState.start + 1200) {
        gCdReadState.remain = -1;
    }
    if (gCdReadState.remain == 0 || VSync(-1) > gCdReadState.start + 1200) {
        CdSyncCallback(gCdReadState.syncCallback);
        CdReadyCallback(gCdReadState.readyCallback);
        CdControl(9, 0, 0);
        if (gCdReadCallback) {
            gCdReadCallback(gCdReadState.remain == 0 ? 2 : 5, result);
        }
    }
}

extern volatile CdReadState gCdReadState;
extern char gCdShellOpenText[], gCdRetryText[];
void cb_read();

int cd_read_retry(int retry) {
    u8 mode;
    u8 param[4];

    CdSyncCallback(0);
    CdReadyCallback(0);
    if (CdStatus() & 0x10) {
        if ((VSync(-1) & 0x3F) == 0) {
            puts(gCdShellOpenText);
        }
        CdControlF(1, 0);
        gCdReadState.start = VSync(-1);
        gCdReadState.remain = -1;
        return gCdReadState.remain;
    }
    if (retry) {
        puts(gCdRetryText);
        CdControl(9, 0, 0);
        if (CdControl(2, CdLastPos(), 0) == 0) {
            return gCdReadState.remain = -1;
        }
    }
    CdFlush();
    param[0] = mode = gCdReadState.mode;
    if (mode != CdMode() || retry) {
        if (CdControl(0xE, param, 0) == 0) {
            gCdReadState.remain = -1;
            return gCdReadState.remain;
        }
    }
    gCdReadState.pos = CdPosToInt(CdLastPos());
    CdReadyCallback(cb_read);
    gCdReadState.cur = gCdReadState.buf;
    CdControlF(6, 0);
    gCdReadState.remain = gCdReadState.sectors;
    gCdReadState.last = VSync(-1);
    return gCdReadState.remain;
}

extern volatile CdReadState gCdReadState;

int CdRead(int sectors, u32 *buf, int mode) {
    gCdReadState.mode = mode;
    switch (gCdReadState.mode & 0x30) {
    case 0:
        gCdReadState.size = 0x200;
        break;
    case 0x20:
        gCdReadState.size = 0x249;
        break;
    default:
        gCdReadState.size = 0x246;
        break;
    }
    gCdReadState.mode |= 0x20;
    gCdReadState.buf = buf;
    gCdReadState.sectors = sectors;
    gCdReadState.syncCallback = CdSyncCallback(0);
    gCdReadState.readyCallback = CdReadyCallback(0);
    gCdReadState.start = VSync(-1);
    if (CdStatus() & 0xE0) {
        CdControlB(9, 0, 0);
    }
    return cd_read_retry(0) > 0;
}

extern volatile CdReadState gCdReadState;

int CdReadSync(int mode, u8 *result) {
    int ret;

    do {
        if (VSync(-1) > gCdReadState.start + 1200) {
            ret = -1;
        } else if (gCdReadState.remain < 0 || VSync(-1) > gCdReadState.last + 60) {
            cd_read_retry(1);
            ret = gCdReadState.sectors;
        } else {
            ret = gCdReadState.remain;
        }
    } while (mode == 0 && ret > 0);
    CdReady(1, result);
    return ret;
}

extern void (*gCdReadCallback)();

void *CdReadCallback(void (*func)()) {
    void (*old)() = gCdReadCallback;

    gCdReadCallback = func;
    return old;
}

extern u8 gLibCdStatus;

int CdStatus(void) {
    return gLibCdStatus;
}

extern u8 gLibCdMode;

int CdMode(void) {
    return gLibCdMode;
}

extern u8 gLibCdLastCom;

int CdLastCom(void) {
    return gLibCdLastCom;
}

extern u8 gLibCdLastPos[];

u8 *CdLastPos(void) {
    return gLibCdLastPos;
}

int CdReset(int mode) {
    if (mode == 2) {
        CD_initintr();
        return 1;
    }
    if (CD_init()) {
        return 0;
    }
    if (mode == 1 && CD_initvol()) {
        return 0;
    }
    return 1;
}

void CdFlush(void) {
    CD_flush();
}

extern int gLibCdDebug;

int CdSetDebug(int level) {
    int old = gLibCdDebug;

    gLibCdDebug = level;
    return old;
}

extern char *gCdComNames[];
extern char D_800871E4[];

char *CdComstr(u8 com) {
    if (com >= 0x1C) {
        return D_800871E4;
    }
    return gCdComNames[com];
}

extern char *gCdIntrNames[];
extern char D_800871E4[];

char *CdIntstr(u8 intr) {
    if (intr >= 7) {
        return D_800871E4;
    }
    return gCdIntrNames[intr];
}

int CdSync(int a, u8 *b) {
    return CD_sync(a, b);
}

int CdReady(int a, int b) {
    return CD_ready(a, b);
}

extern void (*gLibCdSyncCallback)();

void *CdSyncCallback(void *func) {
    void *old = gLibCdSyncCallback;

    gLibCdSyncCallback = func;
    return old;
}

extern void (*gLibCdReadyCallback)();

void *CdReadyCallback(void (*func)()) {
    void *old = gLibCdReadyCallback;

    gLibCdReadyCallback = func;
    return old;
}

extern u8 gLibCdStatus;
extern int gCdComHasParam[];
extern void (*gLibCdSyncCallback)();

static __inline__ int cd_control(u8 com, u8 *param, u8 *result, int nowait) {
    void (*old)() = gLibCdSyncCallback;
    int retry = 3;

    do {
        gLibCdSyncCallback = 0;
        if (com != 1 && (gLibCdStatus & 0x10)) {
            CD_cw(1, 0, 0, 0);
        }
        if (param == 0 || gCdComHasParam[com] == 0 || CD_cw(2, param, result, 0) == 0) {
            gLibCdSyncCallback = old;
            if (CD_cw(com, param, result, nowait) == 0) {
                return 0;
            }
        }
    } while (retry-- != 0);
    gLibCdSyncCallback = old;
    return -1;
}

extern u8 gLibCdStatus;
extern int gCdComHasParam[];
extern void (*gLibCdSyncCallback)();

int CdControl(u8 com, u8 *param, u8 *result) {
    return cd_control(com, param, result, 0) + 1;
}

int CdControlF(u8 com, u8 *param) {
    return cd_control(com, param, 0, 1) + 1;
}

int CdControlB(u8 com, u8 *param, u8 *result) {
    if (cd_control(com, param, result, 0)) {
        return 0;
    }
    return CD_sync(0, result) == 2;
}

int CdMix(void *vol) {
    CD_vol(vol);
    return 1;
}

int CdGetSector(void *madr, int size) {
    return CD_getsector(madr, size) == 0;
}

void *CdDataCallback(void (*func)()) {
    return (void *)DMACallback(3, func);
}

int CdDataSync(int a, int b) {
    return CD_datasync(a, b);
}

CdlLOC *CdIntToPos(int i, CdlLOC *p) {
    int sec, min;

    i += 150;
    sec = i / 75;
    p->sector = itob(i % 75);
    min = sec / 60;
    sec %= 60;
    p->second = itob(sec);
    p->minute = itob(min);
    return p;
}

int CdPosToInt(CdlLOC *p) {
    return (btoi(p->minute) * 60 + btoi(p->second)) * 75 + btoi(p->sector) - 150;
}

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", gSpuTimeoutText);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", gSpuWaitResetText);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", gSpuWaitReadyText);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", gSpuWaitDoneText);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", gCdSectorErrorText);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", gCdShellOpenText);

INCLUDE_RODATA("asm/dh3/nonmatchings/psyq", gCdRetryText);
