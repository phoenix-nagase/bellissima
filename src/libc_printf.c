#include "common.h"
#include "variables.h"
#include "psyq/libgpu.h"
#include "structs.h"

extern int write(int fd, void *buf, int n);

extern int get_tmd_addr(int a, int b, int *p, int *q, int *r);
extern void callback(void);
extern unsigned char fmt_gpu_dump_clut[];
extern int prnt(int fd, char *fmt0, int *argp);
extern unsigned char *memchr(unsigned char *s, int c, int n);
extern void putchar(unsigned char c);
extern int strlen(char *s);
extern unsigned int get_ofs(short x, short y);
extern int _addque2(int (*func)(), unsigned long *param, int size, int cbdata);
extern void CD_vol(void);
extern int CD_getsector(void);
extern int strncmp(int a, int b, int c);
extern void SysDeqIntRP(int arg, void *p);
extern void _SpuInit(int arg);
extern unsigned char D_801E3940[];
extern void memcpy(int arg, void *src, int size);
extern int filetab_entry(int, int);
extern void cdld_request_count(int *record);
extern char *CD_comstr[];
extern char *CD_intstr[];
extern char str_cd_none[];
extern void StartCARD2(void);
extern void _card_write(int, int, int);
extern void _new_card(void);
extern int VSync(int arg);
extern void EnablePAD(void);
extern void StartPAD2(void);
extern void DrawOTag(void *table);
extern void PAD_dr(void);
extern void InitPAD2(int, int, int, int);
extern void SetPatchPad(void);
extern void _patch_pad(void);
extern void ChangeClearPAD(int);
extern void ExitCriticalSection(void);
extern void EnterCriticalSection(void);
extern void PAD_init2(int, int, int, int);
extern void StopCARD2(void);
extern void _patch_card2(void);
extern void _ExitCard(void);
extern void DeliverEvent(unsigned int, int);
extern void StopPAD2(void);
extern void DesablePAD(void);
extern void CD_flush(void);
extern int CD_sync(int mode, unsigned char *result);
extern int CD_ready(int mode, unsigned char *result);
extern int CD_datasync(int mode);
extern void StopPAD(void);

/* libc_printf's .data, 0x801DCD18-0x801DCD9C. */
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
   CR first, and the output column is tracked in D_801E13A8. */
void putchar(unsigned char c) {
    switch (c) {
    case 10:
        putchar(13);
        D_801E13A8 = 0;
        break;
    case 9:
        do {
            putchar(0x20);
        } while (D_801E13A8 & 7);
        return;
    default:
        if ((ctype_tbl + 1)[c] & 0x97) {
            D_801E13A8 = D_801E13A8 + 1;
        }
        break;
    }
    write(1, &c, 1);
}

#if defined(REGION_EUROPE) || defined(REGION_JAPAN)
/* The BIOS stub write: this release links it after putchar, the first
   function to call it, instead of among the stubs in save_card.c. */
INCLUDE_REGION_ASM("asm/eur/main/nonmatchings/libc_printf", write); /* HASM: hand-written assembly */
#endif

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

