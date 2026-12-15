/* PROTO: printf is defined old-style below; the header's prototype is left out */
#define PRINTF_OLD_STYLE
#include "common.h"
#include "psyq/libgpu.h"
#include "structs.h"
#include "psyq/kernel.h"
#include "dat01/structs.h"
#include "dat01/variables.h"
#include "dat01/functions.h"

/* libc_printf's .bss, 0x801E90B8-0x801E90BC: putchar's output column. */
static int putchar_column;

/* libc_printf's .data, 0x8016F970-0x8016FB40. */
unsigned char ctype_tbl[129] = {
    0, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20,
    0x20, 0x20, 8, 8, 8, 8, 8, 0x20,
    0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20,
    0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20,
    0x20, 0x18, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10,
    0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10,
    0x10, 4, 4, 4, 4, 4, 4, 4,
    4, 4, 4, 0x10, 0x10, 0x10, 0x10, 0x10,
    0x10, 0x10, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41,
    1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 0x10, 0x10, 0x10, 0x10,
    0x10, 0x10, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42,
    2, 2, 2, 2, 2, 2, 2, 2,
    2, 2, 2, 2, 2, 2, 2, 2,
    2, 2, 2, 2, 0x10, 0x10, 0x10, 0x10,
    0x20,
};
unsigned int lib_ps_stamp[2] = { 0x0C027350, 0x003798DA }; /* a library "Ps" stamp (as cd_bios_ps_stamp); nothing refers to these bytes */
u32 mdec_qtab_cmd[1] = { 0x40000001 };
u32 mdec_qtab_luma[16] = {
    0x13101002, 0x16161310, 0x16161616, 0x1B1A181A, 0x1A1A1B1B, 0x1B1B1A1A, 0x1D1D1D1B, 0x1D222222,
    0x1B1B1D1D, 0x20201D1D, 0x26252222, 0x22232325, 0x28262623, 0x30302828, 0x38382E2E, 0x5345453A,
};
u32 mdec_qtab_chroma[16] = {
    0x13101002, 0x16161310, 0x16161616, 0x1B1A181A, 0x1A1A1B1B, 0x1B1B1A1A, 0x1D1D1D1B, 0x1D222222,
    0x1B1B1D1D, 0x20201D1D, 0x26252222, 0x22232325, 0x28262623, 0x30302828, 0x38382E2E, 0x5345453A,
};
u32 mdec_scale_cmd[1] = { 0x60000000 };
u32 mdec_scale_tbl[32] = {
    0x5A825A82, 0x5A825A82, 0x5A825A82, 0x5A825A82, 0x6A6D7D8A, 0x18F8471C, 0xB8E3E707, 0x82759592,
    0x30FB7641, 0x89BECF04, 0xCF0489BE, 0x764130FB, 0xE7076A6D, 0xB8E38275, 0x7D8A471C, 0x959218F8,
    0xA57D5A82, 0x5A82A57D, 0xA57D5A82, 0x5A82A57D, 0x8275471C, 0x6A6D18F8, 0xE7079592, 0xB8E37D8A,
    0x89BE30FB, 0xCF047641, 0x7641CF04, 0x30FB89BE, 0xB8E318F8, 0x82756A6D, 0x95927D8A, 0xE707471C,
};
u32 *mdec_dma0_madr_reg = (u32 *)0x1F801080;
u32 *mdec_dma0_bcr_reg = (u32 *)0x1F801084;
volatile unsigned int *mdec_dma0_chcr_reg = (volatile unsigned int *)0x1F801088;
u32 *mdec_dma1_madr_reg = (u32 *)0x1F801090;
u32 *mdec_dma1_bcr_reg = (u32 *)0x1F801094;
volatile unsigned int *mdec_dma1_chcr_reg = (volatile unsigned int *)0x1F801098;
unsigned int mdec_unused_dma_regs[6] = { 0x1F8010A0, 0x1F8010A4, 0x1F8010A8, 0x1F8010B0, 0x1F8010B4, 0x1F8010B8 }; /* the DMA 2 and 3 register addresses; nothing refers to these bytes */
u32 *mdec_cmd_reg = (u32 *)0x1F801820;
volatile unsigned int *mdec_ctrl_reg = (volatile unsigned int *)0x1F801824;
u32 *mdec_dpcr_reg = (u32 *)0x1F8010F0;

/* printf: formats to the console through the formatter at prnt.
   An old-style definition, so that it gives no prototype: callers pass one
   to five arguments, and a definition with `...` spills the argument
   registers before the frame is set up, which retail does not. It returns int, as an
   old-style definition with no return type does, and has no return
   statement: declared void, a caller's own registers come out differently
   (timeout in dat01). */
/* PROTO: old-style definition on purpose: no prototype, int result with no return statement */
int printf(fmt, a1, a2, a3)
char *fmt;
int a1, a2, a3;
{
    int *ap = &a1;
    (void)&fmt; /* FAKE(expr): takes the argument addresses so they are kept on the stack (here and the next two lines) */
    (void)&a2;
    (void)&a3;
    prnt(1, fmt, ap);
    FELL_OFF(0);
}

/* The console formatter behind printf: walks fmt, taking arguments from
   argp, and writes through the console putchar. Handles flags, width,
   precision and %c %d %i %n %o %p %s %u %x %X; returns the count. */
int prnt(int fd, char *fmt0, int *argp) {
    register unsigned char *fmt;
    register int cnt;
    register int n;
    register char *t;
    unsigned int _ulong;
    int base;
    int dprec;
    int fieldsz;
    int flags;
    int fpprec;
    int prec;
    int realsz;
    int size;
    int width;
    char sign;
    char *digs;
    char buf[40];

    if (fmt0 == 0) {
        return 0;
    }
    fmt = (unsigned char *)fmt0;
    digs = "0123456789abcdef";
    for (cnt = 0;; ++fmt) {
        if (*fmt == 0) {
            return cnt;
        }
        if (*fmt != '%') {
            putchar(*fmt);
            continue;
        }
        flags = 0;
        dprec = 0;
        fpprec = 0;
        width = 0;
        prec = -1;
        sign = '\0';
    rflag:
        switch (*++fmt) {
        case ' ':
            if (!sign) {
                sign = ' ';
            }
            goto rflag; /* rflag, nosign, number and pforw are the labels of BSD's _doprnt, whose code this is */
        case '#':
            flags |= 8;
            goto rflag;
        case '*':
            if ((width = (argp += 1)[-1]) >= 0) {
                goto rflag;
            }
            width = -width;
        case '-':
            flags |= 0x10;
            goto rflag;
        case '+':
            sign = '+';
            goto rflag;
        case '.':
            if (*++fmt == '*') {
                n = (argp += 1)[-1];
            } else {
                n = 0;
                while (*fmt < 0x80 && ((ctype_tbl + 1)[*fmt] & 4)) {
                    n = 10 * n + (*fmt++ - '0');
                }
                --fmt;
            }
            prec = n < 0 ? -1 : n;
            goto rflag;
        case '0':
            flags |= 0x20;
            goto rflag;
        case '1':
        case '2':
        case '3':
        case '4':
        case '5':
        case '6':
        case '7':
        case '8':
        case '9':
            n = 0;
            do {
                n = 10 * n + (*fmt - '0');
            } while (*++fmt < 0x80 && ((ctype_tbl + 1)[*fmt] & 4));
            width = n;
            --fmt;
            goto rflag;
        case 'L':
            flags |= 2;
            goto rflag;
        case 'h':
            flags |= 4;
            goto rflag;
        case 'l':
            flags |= 1;
            goto rflag;
        case 'c':
            *(t = buf) = (argp += 1)[-1];
            size = 1;
            sign = '\0';
            goto pforw;
        case 'D':
            flags |= 1;
        case 'd':
        case 'i':
            _ulong = flags & 1 ? (argp += 1)[-1] : flags & 4 ? *(short *)((argp += 1) - 1) : (argp += 1)[-1];
            if ((int)_ulong < 0) {
                _ulong = -_ulong;
                sign = '-';
            }
            base = 10;
            goto number;
        case 'n':
            if (flags & 1) {
                *(int *)(argp += 1)[-1] = cnt;
            } else if (flags & 4) {
                *(short *)(argp += 1)[-1] = cnt;
            } else {
                *(int *)(argp += 1)[-1] = cnt;
            }
            break;
        case 'O':
            flags |= 1;
        case 'o':
            _ulong = flags & 1 ? (argp += 1)[-1] : flags & 4 ? *(short *)((argp += 1) - 1) : (argp += 1)[-1];
            base = 8;
            goto nosign;
        case 'p':
            _ulong = (argp += 1)[-1];
            base = 16;
            goto nosign;
        case 's':
            if (!(t = (char *)(argp += 1)[-1])) {
                t = "(null)";
            }
            if (prec >= 0) {
                char *p;

                if ((p = (char *)memchr((unsigned char *)t, 0, prec))) {
                    size = p - t;
                    if (size > prec) {
                        size = prec;
                    }
                } else {
                    size = prec;
                }
            } else {
                size = strlen(t);
            }
            sign = '\0';
            goto pforw;
        case 'U':
            flags |= 1;
        case 'u':
            _ulong = flags & 1 ? (argp += 1)[-1] : flags & 4 ? *(short *)((argp += 1) - 1) : (argp += 1)[-1];
            base = 10;
            goto nosign;
        case 'X':
            digs = "0123456789ABCDEF";
        case 'x':
            _ulong = flags & 1 ? (argp += 1)[-1] : flags & 4 ? *(short *)((argp += 1) - 1) : (argp += 1)[-1];
            base = 16;
            if (flags & 8 && _ulong != 0) {
                flags |= 0x40;
            }
        nosign:
            sign = '\0';
        number:
            if ((dprec = prec) >= 0) {
                flags &= ~0x20;
            }
            t = buf + 40;
            if (_ulong != 0 || prec != 0) {
                do {
                    *--t = digs[_ulong % base];
                    _ulong /= base;
                } while (_ulong);
                digs = "0123456789abcdef";
                if (flags & 8 && base == 8 && *t != '0') {
                    *--t = '0';
                }
            }
            size = buf + 40 - t;
        pforw:
            fieldsz = size + fpprec;
            if (sign) {
                fieldsz++;
            }
            if (flags & 0x40) {
                fieldsz += 2;
            }
            realsz = dprec > fieldsz ? dprec : fieldsz;
            if ((flags & (0x10 | 0x20)) == 0 && width) {
                for (n = realsz; n < width; n++) {
                    putchar(' ');
                }
            }
            if (sign) {
                putchar(sign);
            }
            if (flags & 0x40) {
                putchar('0');
                putchar((char)*fmt);
            }
            if ((flags & (0x10 | 0x20)) == 0x20) {
                for (n = realsz; n < width; n++) {
                    putchar('0');
                }
            }
            for (n = fieldsz; n < dprec; n++) {
                putchar('0');
            }
            n = size;
            while (--n >= 0) {
                putchar(*t++);
            }
            while (--fpprec >= 0) {
                putchar('0');
            }
            if (flags & 0x10) {
                for (n = realsz; n < width; n++) {
                    putchar(' ');
                }
            }
            cnt += width > realsz ? width : realsz;
            break;
        case '\0':
            return cnt;
        default:
            putchar((char)*fmt);
            cnt++;
        }
    }
}

/* toupper */
int toupper(int c) {
    unsigned char t = c;
    if ((ctype_tbl + 1)[t] & 2) {
        t = c - 0x20;
    }
    return t;
}

/* tolower */
int tolower(int c) {
    unsigned char t = c;
    if ((ctype_tbl + 1)[t] & 1) {
        t = c + 0x20;
    }
    return t;
}

/* memchr: first byte equal to c within n bytes of s, else 0. */
unsigned char *memchr(unsigned char *s, int c, int n) {
    if (s == 0) {
        return 0;
    }
    if (n <= 0) {
        return 0;
    }
    n--;
    for (; n >= 0; n--) {
        if (*s++ == (unsigned char)c) {
            return s - 1;
        }
    }
    return 0;
}

/* Console putchar: tab pads with spaces to a multiple of 8, newline sends
   CR first, and the output column is tracked in putchar_column. */
void putchar(unsigned char c) {
    switch (c) {
    case 10:
        putchar(13);
        putchar_column = 0;
        break;
    case 9:
        do {
            putchar(0x20);
        } while (putchar_column & 7);
        return;
    default:
        if ((ctype_tbl + 1)[c] & 0x97) {
            putchar_column = putchar_column + 1;
        }
        break;
    }
    write(1, &c, 1);
}

INCLUDE_ASM("asm/usa/dat01/nonmatchings/libc_printf", write); /* HASM: hand-written assembly */

/* strlen */
int strlen(char *s) {
    int n = 0;
    if (s == 0) {
        return 0;
    }
    while (*s++) {
        n++;
    }
    return n;
}

int puts(const char *s)
{
    unsigned char *p = (unsigned char *)s;
    unsigned char c;

    if (p == 0)
        p = (unsigned char *)"<NULL>";

    while ((c = *p++) != 0)
        putchar(c);
    FELL_OFF(0);
}

INCLUDE_ASM("asm/usa/dat01/nonmatchings/libc_printf", exit); /* HASM: hand-written assembly */

void DecDCTReset(int arg)
{
    if (arg == 0) {
        ResetCallback();
    }
    MDEC_reset(arg);
}

u32 *DecDCTGetEnv(u32 *arg0) {
    int i;
    u32 *dst;
    u32 *src;

    dst = arg0;
    src = mdec_qtab_luma;
    for (i = 15; i != -1; i--) {
        *dst++ = *src++;
    }
    dst = arg0 + 16;
    src = mdec_qtab_chroma;
    for (i = 15; i != -1; i--) {
        *dst++ = *src++;
    }
    dst = arg0 + 32;
    src = mdec_scale_tbl;
    for (i = 31; i != -1; i--) {
        *dst++ = *src++;
    }
    return arg0;
}

u32 *DecDCTPutEnv(u32 *a0)
{
    u32 *s0;
    u32 *src;
    u32 *dst;
    int i;

    s0 = a0;

    dst = mdec_qtab_luma;
    src = a0;
    i = 15;
    do {
        *dst = *src;
        src++;
        dst++;
    } while (--i != -1);

    dst = mdec_qtab_chroma;
    src = s0 + 16;
    i = 15;
    do {
        *dst = *src;
        src++;
        dst++;
    } while (--i != -1);

    MDEC_in(mdec_qtab_cmd, 0x20);
    MDEC_in(mdec_scale_cmd, 0x20);
    return s0;
}

int DecDCTBufSize(u_int *p) {
    return *p & 0xFFFF;
}

void DecDCTin(u_int *p, int flags)
{
    if (flags & 1) {
        *p = *p & 0xF7FFFFFF;
    } else {
        *p = *p | 0x08000000;
    }

    if (flags & 2) {
        *p = *p | 0x02000000;
    } else {
        *p = *p & 0xFDFFFFFF;
    }

    MDEC_in(p, *(u16 *)p);
}

/* A wrapper that adds nothing but a frame. The compiler of this era does not
   turn the tail call into a jump, so it saves $ra, calls, and restores. Its
   arguments reach MDEC_out untouched, in the same registers. */
void DecDCTout(u_int *pad, int val) {
    MDEC_out((int)pad, val);
}

int DecDCTinSync(int a0)
{
    if (a0 != 0) {
        return ((unsigned int)MDEC_status() >> 29) & 1;
    }
    return MDEC_in_sync();
}

int DecDCToutSync(int a0)
{
    if (a0 != 0) {
        return ((unsigned int)MDEC_status() >> 24) & 1;
    }
    return MDEC_out_sync();
}

int DecDCTinCallback(void(*a0)()) {
    DMACallback(0, (int)a0);
    FELL_OFF(0);
}

int DecDCToutCallback(void(*a)()) {
    DMACallback(1, (int)a);
    FELL_OFF(0);
}

void MDEC_reset(int option)
{
    switch (option) {
    case 0:
        *mdec_ctrl_reg = 0x80000000;
        *mdec_dma0_chcr_reg = 0;
        *mdec_dma1_chcr_reg = 0;
        *mdec_ctrl_reg = 0x60000000;
        MDEC_in(mdec_qtab_cmd, 0x20);
        MDEC_in(mdec_scale_cmd, 0x20);
        break;
    case 1:
        *mdec_ctrl_reg = 0x80000000;
        *mdec_dma0_chcr_reg = 0;
        *mdec_dma1_chcr_reg = 0;
        *mdec_dma1_chcr_reg; /* the register is read back and the value dropped */
        *mdec_ctrl_reg = 0x60000000;
        break;
    default:
        printf("MDEC_rest:bad option(%d)\n", option);
        break;
    }
}

void MDEC_in(u32 *p, u32 x) {
    MDEC_in_sync();
    *mdec_dpcr_reg |= 0x88;
    *mdec_dma0_madr_reg = (u32)p + 4;
    *mdec_dma0_bcr_reg = (x >> 5 << 16) | 0x20;
    *mdec_cmd_reg = *p;
    *mdec_dma0_chcr_reg = 0x1000201;
}

void MDEC_out(int pad, u32 val)
{
    MDEC_out_sync();
    *mdec_dpcr_reg |= 0x88;
    *mdec_dma1_chcr_reg = 0;
    *mdec_dma1_madr_reg = pad;
    *mdec_dma1_bcr_reg = (val >> 5 << 16) | 0x20;
    *mdec_dma1_chcr_reg = 0x1000200;
}

int MDEC_in_sync(void)
{
    volatile int count;

    count = 0x100000;
    while (*mdec_ctrl_reg & 0x20000000) {
        count = count - 1;
        if (count == -1) {
            timeout("MDEC_in_sync");
            return -1;
        }
    }
    return 0;
}

int MDEC_out_sync(void)
{
    volatile int count;

    count = 0x100000;
    if (*mdec_dma1_chcr_reg & 0x01000000) {
        do {
            count = count - 1;
            if (count == -1) {
                timeout("MDEC_out_sync");
                return -1;
            }
        } while (*mdec_dma1_chcr_reg & 0x01000000);
    }
    return 0;
}

int MDEC_status(void) {
    return *mdec_ctrl_reg;
}

/* timeout's DMA and MDEC status lines, inlined there; defined ahead of it,
   as their strings come before its own in the read-only data. */
static __inline__ void timeout_status(void)
{
    unsigned int s0;

    s0 = *mdec_ctrl_reg;
    printf("\t DMA=(%d,%d), ADDR=(0x%08x->0x%08x)\n",
        (*mdec_dma0_chcr_reg >> 24) & 1,
        (*mdec_dma1_chcr_reg >> 24) & 1,
        *mdec_dma0_madr_reg,
        *mdec_dma1_madr_reg);

    printf("\t FIFO=(%d,%d),BUSY=%d,DREQ=(%d,%d),RGB24=%d,STP=%d\n",
        (~s0) >> 31,
        (s0 >> 30) & 1,
        (s0 >> 29) & 1,
        (s0 >> 28) & 1,
        (s0 >> 27) & 1,
        (s0 >> 25) & 1,
        (s0 >> 23) & 1);
}

int timeout(char *name)
{
    printf("%s timeout:\n", (int)name);
    timeout_status();

    *mdec_ctrl_reg = 0x80000000;
    *mdec_dma0_chcr_reg = 0;
    *mdec_dma1_chcr_reg = 0;
    *mdec_dma1_chcr_reg; /* read back, as in MDEC_reset */
    *mdec_ctrl_reg = 0x60000000;

    return 0;
}

/* DecDCTvlc's output limit: twice the words one call may write (it reads it
   as halfwords), 0xFFFFFF for no limit. Data in the code, which
   DecDCTvlcSize sets. */
INCLUDE_ASM("asm/usa/dat01/nonmatchings/libc_printf", dec_dct_vlc_limit); /* HASM: data in the code, not a function */

/* Psy-Q DecDCTvlcSize: sets dec_dct_vlc_limit to twice size, or with size 1
   or less to no limit, and returns its old value. Nothing in this program
   calls it. */
INCLUDE_ASM("asm/usa/dat01/nonmatchings/libc_printf", DecDCTvlcSize); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat01/nonmatchings/libc_printf", DecDCTvlc); /* HASM: hand-written assembly */
