#ifndef PSYQ_INLINE_C_H
#define PSYQ_INLINE_C_H

/* GTE access macros, after the SDK's inline_c.h. The coprocessor mnemonics
   are the assembler macros of include/gte_macros.inc. */

#define gte_ldv0(r0) __asm__ volatile( \
    "lwc2 $0, 0(%0)\n\tlwc2 $1, 4(%0)" : : "r"(r0))

#define gte_ldv3c(r0) __asm__ volatile( \
    "lwc2 $0, 0(%0)\n\tlwc2 $1, 4(%0)\n\tlwc2 $2, 8(%0)\n\t" \
    "lwc2 $3, 12(%0)\n\tlwc2 $4, 16(%0)\n\tlwc2 $5, 20(%0)" : : "r"(r0))

#define gte_ldv3(r0, r1, r2) __asm__ volatile( \
    "lwc2 $0, 0(%0)\n\tlwc2 $1, 4(%0)\n\tlwc2 $2, 0(%1)\n\t" \
    "lwc2 $3, 4(%1)\n\tlwc2 $4, 0(%2)\n\tlwc2 $5, 4(%2)" \
    : : "r"(r0), "r"(r1), "r"(r2))

#define gte_ldsxy3(r0, r1, r2) __asm__ volatile( \
    "mtc2 %0, $12\n\tmtc2 %2, $14\n\tmtc2 %1, $13" \
    : : "r"(r0), "r"(r1), "r"(r2))

#define gte_rtps() __asm__ volatile("nop\n\tnop\n\trtps")
#define gte_rtpt() __asm__ volatile("nop\n\tnop\n\trtpt")
#define gte_rtv0() __asm__ volatile("nop\n\tnop\n\tmvmva 1, 0, 0, 3, 0")
#define gte_rtv0tr() __asm__ volatile("nop\n\tnop\n\tmvmva 1, 0, 0, 0, 0")

#define gte_nclip() __asm__ volatile("nop\n\tnop\n\tnclip")

#define gte_ldrgb(r0) __asm__ volatile("lwc2 $6, 0(%0)" : : "r"(r0))

#define gte_ncs() __asm__ volatile("nop\n\tnop\n\tncs")

#define gte_nct() __asm__ volatile("nop\n\tnop\n\tnct")

#define gte_strgb(r0) __asm__ volatile("swc2 $22, 0(%0)" : : "r"(r0) : "memory")

#define gte_strgb3(r0, r1, r2) __asm__ volatile( \
    "swc2 $20, 0(%0)\n\tswc2 $21, 0(%1)\n\tswc2 $22, 0(%2)" \
    : : "r"(r0), "r"(r1), "r"(r2) : "memory")

#define gte_stsxy(r0) __asm__ volatile("swc2 $14, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsz(r0) __asm__ volatile("swc2 $19, 0(%0)" : : "r"(r0) : "memory")

#define gte_stopz(r0) __asm__ volatile("swc2 $24, 0(%0)" : : "r"(r0) : "memory")

#define gte_stsxy3(r0, r1, r2) __asm__ volatile( \
    "swc2 $12, 0(%0)\n\tswc2 $13, 0(%1)\n\tswc2 $14, 0(%2)" \
    : : "r"(r0), "r"(r1), "r"(r2) : "memory")

#define gte_stsxy3c(r0) __asm__ volatile( \
    "swc2 $12, 0(%0)\n\tswc2 $13, 4(%0)\n\tswc2 $14, 8(%0)" : : "r"(r0) : "memory")

#define gte_stsz3c(r0) __asm__ volatile( \
    "swc2 $17, 0(%0)\n\tswc2 $18, 4(%0)\n\tswc2 $19, 8(%0)" : : "r"(r0) : "memory")

#define gte_stlvnl(r0) __asm__ volatile( \
    "swc2 $25, 0(%0)\n\tswc2 $26, 4(%0)\n\tswc2 $27, 8(%0)" : : "r"(r0) : "memory")

#define gte_SetRotMatrix(r0) __asm__ volatile( \
    "lw $12, 0(%0)\n\tlw $13, 4(%0)\n\tctc2 $12, $0\n\t" \
    "ctc2 $13, $1\n\tlw $12, 8(%0)\n\tlw $13, 12(%0)\n\t" \
    "lw $14, 16(%0)\n\tctc2 $12, $2\n\tctc2 $13, $3\n\t" \
    "ctc2 $14, $4" \
    : : "r"(r0) : "$12", "$13", "$14")

#define gte_SetTransMatrix(r0) __asm__ volatile( \
    "lw $12, 20(%0)\n\tlw $13, 24(%0)\n\tctc2 $12, $5\n\t" \
    "lw $14, 28(%0)\n\tctc2 $13, $6\n\tctc2 $14, $7" \
    : : "r"(r0) : "$12", "$13", "$14")

#endif
