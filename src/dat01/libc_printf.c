#include "common.h"
#include "psyq/libgpu.h"
#include "structs.h"
#include "psyq/kernel.h"
#include "dat01/structs.h"
#include "dat01/variables.h"
#include "dat01/functions.h"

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
            goto rflag; /* FAKE(goto): goto shapes the control flow; kept from the matched draft (pass 2: kept; not tried: the formatter's rflag/number/pforw labels) */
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
                while (*fmt < 0x80 && (D_8016F971[*fmt] & 4)) {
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
            } while (*++fmt < 0x80 && (D_8016F971[*fmt] & 4));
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
    if (D_8016F971[t] & 2) {
        t = c - 0x20;
    }
    return t;
}

/* tolower */
int tolower(int c) {
    unsigned char t = c;
    if (D_8016F971[t] & 1) {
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
   CR first, and the output column is tracked in D_801E90B8. */
void putchar(unsigned char c) {
    switch (c) {
    case 10:
        putchar(13);
        D_801E90B8 = 0;
        break;
    case 9:
        do {
            putchar(0x20);
        } while (D_801E90B8 & 7);
        return;
    default:
        if (D_8016F971[c] & 0x97) {
            D_801E90B8 = D_801E90B8 + 1;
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

void puts(char *s)
{
    unsigned char *p = (unsigned char *)s;
    unsigned char c;

    if (p == 0)
        p = (unsigned char *)str_puts_null;

    while ((c = *p++) != 0)
        putchar(c);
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
    src = D_8016FA00;
    for (i = 15; i != -1; i--) {
        *dst++ = *src++;
    }
    dst = arg0 + 16;
    src = D_8016FA40;
    for (i = 15; i != -1; i--) {
        *dst++ = *src++;
    }
    dst = arg0 + 32;
    src = D_8016FA84;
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

    dst = D_8016FA00;
    src = a0;
    i = 15;
    do {
        *dst = *src;
        src++;
        dst++;
    } while (--i != -1);

    dst = D_8016FA40;
    src = s0 + 16;
    i = 15;
    do {
        *dst = *src;
        src++;
        dst++;
    } while (--i != -1);

    MDEC_in(D_8016F9FC, 0x20);
    MDEC_in(D_8016FA80, 0x20);
    return s0;
}

u16 DecDCTBufSize(u16 *p) {
    return *p;
}

void DecDCTin(u32 *p, int flags)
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
void DecDCTout(int pad, u32 val) {
    MDEC_out(pad, val);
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

void DecDCTinCallback(int a0) {
    DMACallback(0, a0);
}

void DecDCToutCallback(int a) {
    DMACallback(1, a);
}

void MDEC_reset(int option)
{
    switch (option) {
    case 0:
        *D_8016FB38 = 0x80000000;
        *D_8016FB0C = 0;
        *D_8016FB18 = 0;
        *D_8016FB38 = 0x60000000;
        MDEC_in(D_8016F9FC, 0x20);
        MDEC_in(D_8016FA80, 0x20);
        break;
    case 1:
        *D_8016FB38 = 0x80000000;
        *D_8016FB0C = 0;
        *D_8016FB18 = 0;
        (void)*D_8016FB18;   /* FAKE(expr): discarded volatile read kept by the compiler */
        *D_8016FB38 = 0x60000000;
        break;
    default:
        printf(fmt_mdec_reset_bad_option, option);
        break;
    }
}

void MDEC_in(u32 *p, u32 x) {
    MDEC_in_sync(p, x);
    *D_8016FB3C |= 0x88;
    *D_8016FB04 = (u32)p + 4;
    *D_8016FB08 = (x >> 5 << 16) | 0x20;
    *D_8016FB34 = *p;
    *D_8016FB0C = 0x1000201;
}

void MDEC_out(int pad, u32 val)
{
    MDEC_out_sync();
    *D_8016FB3C |= 0x88;
    *D_8016FB18 = 0;
    *D_8016FB10 = pad;
    *D_8016FB14 = (val >> 5 << 16) | 0x20;
    *D_8016FB18 = 0x1000200;
}

int MDEC_in_sync(void)
{
    volatile int count;

    count = 0x100000;
    while (*D_8016FB38 & 0x20000000) {
        count = count - 1;
        if (count == -1) {
            timeout(str_mdec_in_sync);
            return -1;
        }
    }
    return 0;
}

int MDEC_out_sync(void)
{
    volatile int count;

    count = 0x100000;
    if (*D_8016FB18 & 0x01000000) {
        do {
            count = count - 1;
            if (count == -1) {
                timeout(str_mdec_out_sync);
                return -1;
            }
        } while (*D_8016FB18 & 0x01000000);
    }
    return 0;
}

int MDEC_status(void) {
    return *D_8016FB38;
}

int timeout(char *name)
{
    unsigned int s0;

    printf(fmt_mdec_timeout, (int)name);

    s0 = *D_8016FB38;
    printf(fmt_mdec_timeout_dma,
        (*D_8016FB0C >> 24) & 1,
        (*D_8016FB18 >> 24) & 1,
        *D_8016FB04,
        *D_8016FB10);

    printf(fmt_mdec_timeout_status,
        (~s0) >> 31,
        (s0 >> 30) & 1,
        (s0 >> 29) & 1,
        (s0 >> 28) & 1,
        (s0 >> 27) & 1,
        (s0 >> 25) & 1,
        (s0 >> 23) & 1);

    *D_8016FB38 = 0x80000000;
    *D_8016FB0C = 0;
    *D_8016FB18 = 0;
    (void)*D_8016FB18; /* FAKE(expr): discarded volatile read, as above */
    *D_8016FB38 = 0x60000000;

    return 0;
}

INCLUDE_ASM("asm/usa/dat01/nonmatchings/libc_printf", func_80165944); /* HASM: hand-written assembly */

INCLUDE_ASM("asm/usa/dat01/nonmatchings/libc_printf", DecDCTvlc); /* HASM: hand-written assembly */
