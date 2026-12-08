#ifndef GTE_H
#define GTE_H

/*
 * GTE (geometry transformation engine, coprocessor 2) access from C.
 *
 * This is the only header in the C sources that holds inline assembly. The PC
 * port replaces it with its own GTE implementation, so keep every GTE access
 * behind one of these macros.
 *
 * The assembler doesn't know the GTE command mnemonics, so commands are
 * emitted as .word with the same encodings as include/gte_macros.inc. A
 * command needs two instructions after the last lwc2/ctc2 before it starts,
 * and mfc2 has a load delay, hence the nops.
 */

/* Load V0 from an SVECTOR. */
#define gte_ldv0(v) \
    __asm__ __volatile__("lwc2 $0, 0(%0)\n\tlwc2 $1, 4(%0)" : : "r"(v))

/* Load V0, V1 and V2 from three SVECTORs. */
#define gte_ldv3(v0, v1, v2)                                     \
    __asm__ __volatile__("lwc2 $0, 0(%0)\n\tlwc2 $1, 4(%0)\n\t"  \
                         "lwc2 $2, 0(%1)\n\tlwc2 $3, 4(%1)\n\t"  \
                         "lwc2 $4, 0(%2)\n\tlwc2 $5, 4(%2)"      \
                         : : "r"(v0), "r"(v1), "r"(v2))

/* Perspective transform of V0. */
#define gte_rtps() __asm__ __volatile__("nop\n\tnop\n\t.word 0x4A180001")

/* Perspective transform of V0, V1 and V2. */
#define gte_rtpt() __asm__ __volatile__("nop\n\tnop\n\t.word 0x4A280030")

/* Normal clip of SXY0-SXY2; the result goes to MAC0. */
#define gte_nclip() __asm__ __volatile__("nop\n\tnop\n\t.word 0x4B400006")

/* Read one data register into a C lvalue. */
#define gte_read(reg, out) \
    __asm__ __volatile__("mfc2 %0, $" #reg "\n\tnop" : "=r"(out))

/* Screen coordinates (SXY FIFO), oldest first. */
#define gte_read_sxy0(out) gte_read(12, out)
#define gte_read_sxy1(out) gte_read(13, out)
#define gte_read_sxy2(out) gte_read(14, out)

/* Screen depths (SZ FIFO), oldest first. */
#define gte_read_sz0(out) gte_read(16, out)
#define gte_read_sz1(out) gte_read(17, out)
#define gte_read_sz2(out) gte_read(18, out)
#define gte_read_sz3(out) gte_read(19, out)

/* Result of the last nclip. */
#define gte_read_mac0(out) gte_read(24, out)

#endif
