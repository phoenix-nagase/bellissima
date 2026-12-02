#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "variables.h"

extern int write(int fd, void *buf, int n);
extern int get_tmd_addr(int a, int b, int *p, int *q, int *r);
extern void callback(void);
extern unsigned char D_801CAC58[];
extern int prnt(int fd, char *fmt0, int *argp);
extern unsigned int get_ofs(short x, short y);
extern int _addque2(int (*func)(), unsigned long *param, int size, int cbdata);
extern void CD_vol(void);
extern int CD_getsector(void);
extern int strncmp(int a, int b, int c);
extern void SysDeqIntRP(int arg, void *p);
extern void _SpuInit(int arg);
extern unsigned char D_801E3940[];
extern void memcpy(int arg, void *src, int size);
extern unsigned char D_801DCE18[];
extern int filetab_entry(int, int);
extern void cdld_request_count(int *record);
extern char *D_801DCFE4[];
extern char *D_801DD064[];
extern char D_801CB094[];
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

/* A conversion's flags, sign character, field width and precision. */
typedef struct {
    unsigned int minus : 1;
    unsigned int plus : 1;
    unsigned int alt : 1;
    unsigned int zero : 1;
    unsigned int hasprec : 1;
    unsigned int h : 1;
    unsigned int l : 1;
    unsigned int L : 1;
    char sign;
    int width;
    int prec;
} FmtSpec;

#define va_arg(ap, T) (ap += sizeof(T), *(T *)(ap - sizeof(T)))

extern FmtSpec D_801DCD9C;
extern unsigned char *memchr(unsigned char *s, int c, int n);
extern int strlen(char *s);
extern unsigned char *memmove(unsigned char *d, unsigned char *s, int n);

/* sprintf: formats into buf and returns the length. Handles flags, width,
   precision, h/l/L and %d %i %u %o %p %X %x %c %s %n; with '#', %s takes a
   length-prefixed string. */
int sprintf(char *buf, char *fmt, ...) {
    char tmp[512];
    FmtSpec spec;
    char *ap;
    char *p;
    int len;
    int n;
    unsigned int c;
    unsigned int val;
    char *digits;

    (void)&ap; /* FAKE(expr): the argument pointer is kept on the stack */
    ap = (char *)&fmt + sizeof(fmt);
    n = 0;
    for (c = *(unsigned char *)fmt; c != 0; c = *(unsigned char *)++fmt) {
        if (c != '%') {
            buf[n++] = c;
            continue;
        }
        spec = D_801DCD9C;
        for (;;) {
            c = *(unsigned char *)++fmt;
            if (c == '-') {
                spec.minus = 1;
            } else if (c == '+') {
                spec.plus = 1;
            } else if (c == ' ') {
                spec.sign = c;
            } else if (c == '#') {
                spec.alt = 1;
            } else if (c == '0') {
                spec.zero = 1;
            } else {
                break;
            }
        }
        if (c == '*') {
            spec.width = va_arg(ap, int);
            if (spec.width < 0) {
                spec.width = -spec.width;
                spec.minus = 1;
            }
            c = *(unsigned char *)++fmt;
        } else {
            while (c - '0' < 10U) {
                spec.width = spec.width * 10 + (c - '0');
                c = *(unsigned char *)++fmt;
            }
        }
        if (c == '.') {
            c = *(unsigned char *)++fmt;
            if (c == '*') {
                spec.prec = va_arg(ap, int);
                c = *(unsigned char *)++fmt;
            } else {
                while (c - '0' < 10U) {
                    spec.prec = spec.prec * 10 + (c - '0');
                    c = *(unsigned char *)++fmt;
                }
            }
            if (spec.prec >= 0) {
                spec.hasprec = 1;
            }
        }
        p = tmp + 512;
        if (spec.minus) {
            spec.zero = 0;
        }
    again:
        switch (c) {
        case 'h':
            spec.h = 1;
            c = *(unsigned char *)++fmt;
            goto again; /* FAKE(goto): goto shapes the control flow; kept from the matched draft */
        case 'l':
            spec.l = 1;
            c = *(unsigned char *)++fmt;
            goto again;
        case 'L':
            spec.L = 1;
            c = *(unsigned char *)++fmt;
            goto again;
        case 'd':
        case 'i':
            if (spec.l) {
                val = va_arg(ap, long);
            } else {
                val = va_arg(ap, int);
            }
            if (spec.h) {
                val = (short)val;
            }
            if ((int)val < 0) {
                val = -val;
                spec.sign = '-';
            } else if (spec.plus) {
                spec.sign = '+';
            }
            goto decimal;
        case 'u':
            if (spec.l) {
                val = va_arg(ap, long);
            } else {
                val = va_arg(ap, int);
            }
            if (spec.h) {
                val = (unsigned short)val;
            }
            spec.sign = 0;
        decimal:
            if (!spec.hasprec) {
                if (spec.zero) {
                    spec.prec = spec.width;
                    if (spec.sign) {
                        spec.prec = spec.width - 1;
                    }
                }
                if (spec.prec <= 0) {
                    spec.prec = 1;
                }
            }
            for (len = 0; val != 0; len++) {
                *--p = val % 10 + '0';
                val /= 10;
            }
            for (; len < spec.prec; len++) {
                *--p = '0';
            }
            if (spec.sign) {
                *--p = spec.sign;
                len++;
            }
            break;
        case 'o':
            if (spec.l) {
                val = va_arg(ap, long);
            } else {
                val = va_arg(ap, int);
            }
            if (spec.h) {
                val = (unsigned short)val;
            }
            if (!spec.hasprec) {
                if (spec.zero) {
                    spec.prec = spec.width;
                }
                if (spec.prec <= 0) {
                    spec.prec = 1;
                }
            }
            for (len = 0; val != 0; len++) {
                *--p = (val & 7) + '0';
                val >>= 3;
            }
            if (spec.alt && len != 0 && *p != '0') {
                *--p = '0';
                len++;
            }
            for (; len < spec.prec; len++) {
                *--p = '0';
            }
            break;
        case 'p':
            spec.l = 1;
            spec.hasprec = 1;
            spec.prec = 8;
        case 'X':
            digits = "0123456789ABCDEF";
            goto hex;
        case 'x':
            digits = "0123456789abcdef";
        hex:
            if (spec.l) {
                val = va_arg(ap, long);
            } else {
                val = va_arg(ap, int);
            }
            if (spec.h) {
                val = (unsigned short)val;
            }
            if (!spec.hasprec) {
                if (spec.zero) {
                    spec.prec = spec.width;
                    if (spec.alt) {
                        spec.prec = spec.width - 2;
                    }
                }
                if (spec.prec <= 0) {
                    spec.prec = 1;
                }
            }
            for (len = 0; val != 0; len++) {
                *--p = digits[val & 15];
                val >>= 4;
            }
            for (; len < spec.prec; len++) {
                *--p = '0';
            }
            if (spec.alt) {
                *--p = c;
                *--p = '0';
                len += 2;
            }
            break;
        case 'c':
            *--p = va_arg(ap, int);
            len = 1;
            break;
        case 's':
            p = va_arg(ap, char *);
            if (spec.alt) {
                len = *(unsigned char *)p++;
                if (spec.hasprec && spec.prec < len) {
                    len = spec.prec;
                }
            } else if (!spec.hasprec) {
                len = strlen(p);
            } else {
                char *q = (char *)memchr((unsigned char *)p, 0, spec.prec);
                if (q != 0) {
                    len = q - p;
                } else {
                    len = spec.prec;
                }
            }
            break;
        case 'n':
            p = va_arg(ap, char *);
            if (spec.h) {
                *(short *)p = n;
            } else if (spec.l) {
                *(long *)p = n;
            } else {
                *(int *)p = n;
            }
            continue;
        default:
            if (c != '%') {
                goto end;
            }
            buf[n++] = c;
            continue;
        }
        if (len < spec.width && !spec.minus) {
            do {
                buf[n++] = ' ';
                spec.width--;
            } while (len < spec.width);
        }
        memmove((unsigned char *)buf + n, (unsigned char *)p, len);
        n += len;
        for (; len < spec.width; len++) {
            buf[n++] = ' ';
        }
    }
end:
    buf[n] = 0;
    return n;
}
