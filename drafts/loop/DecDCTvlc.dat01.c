/* deepseek/deepseek-v4.1-flash, round 3 of 6: size differs: retail 832, built 884 */
#include "common.h"
#include "psyq/libgpu.h"
#include "structs.h"
#include "psyq/kernel.h"
#include "dat01/structs.h"
#include "dat01/variables.h"
#include "dat01/functions.h"

extern unsigned char dec_dct_vlc_tbl13[];
extern unsigned char dec_dct_vlc_tbl9[];
extern int dec_dct_vlc_limit[];
extern int D_80165CB8[9];

int DecDCTvlc(unsigned char *src, short *dst)
{
    unsigned char *s;
    unsigned char *d;
    unsigned char *end;
    unsigned int bits;
    int cnt;
    unsigned int base;
    int mode;
    int a7, a8, a9;
    int len;
    unsigned int t0, t1, t3, u;
    int t2;
    int at;
    unsigned char *tp;
    int loopcnt;

    len = dec_dct_vlc_limit[0];

    if (src == 0) {
        s = (unsigned char *)D_80165CB8[0];
        d = (unsigned char *)D_80165CB8[1];
        bits = D_80165CB8[2];
        cnt  = D_80165CB8[3];
        base = D_80165CB8[4];
        mode = D_80165CB8[5];
        a7 = D_80165CB8[6];
        a8 = D_80165CB8[7];
        a9 = D_80165CB8[8];
        len += len;
        end = d + len;
        goto Lb48;  /* FAKE(goto): labels follow the retail branch targets of hand-written libpress code */
    }

    s = src;
    d = (unsigned char *)dst;
    mode = 0;
    a7 = 0;
    a8 = 0;
    a9 = 0;
    len += len;
    end = d + len;

    t0 = *(unsigned short *)(s + 0);
    t1 = *(unsigned short *)(s + 2);
    base = *(unsigned short *)(s + 4);
    t2 = *(unsigned short *)(s + 6);
    bits = *(unsigned short *)(s + 8);
    cnt  = *(unsigned short *)(s + 10);
    t2 -= 3;
    base <<= 10;
    if (t2 >= 0) {
        mode = 1;
    }
    s += 12;
    bits = (bits << 16) | (unsigned int)cnt;
    cnt = 0;
    *(short *)(d + 0) = (short)t0;
    *(short *)(d + 2) = (short)t1;
    d += 2;

La2c:
    t0 = bits >> 22;
    if (mode == 0) {
        goto Lb04;
    }
    d += 2;
    if (t0 == 0x3FF) {
        goto Lc50;
    }
    if (mode >= 3) {
        tp = (unsigned char *)dec_dct_vlc_tbl13 - 0x800;
    } else {
        tp = (unsigned char *)dec_dct_vlc_tbl13 - 0x400;
    }
    tp += (bits >> 24) << 2;
    t1 = *(unsigned short *)(tp + 0);
    t2 = *(unsigned short *)(tp + 2);
    t0 = 0;
    bits <<= t1;
    if (t2 != 0) {
        at = 32 - t2;
        t0 = bits >> at;
        if ((int)bits >= 0) {
            t3 = 0xFFFFFFFFu >> at;
            t0 = t0 - t3;
        }
        bits <<= t2;
        cnt += t2;
    }
    cnt += t1;
    if (cnt & 0x10) {
        cnt &= 0xF;
        u = *(unsigned short *)s;
        s += 2;
        bits |= u << cnt;
    }
    if (mode >= 3) {
        t1 = a9 + t0;
        a9 = a9 + t0;
    } else if (mode == 2) {
        t1 = a8 + t0;
        a8 = a8 + t0;
    } else {
        t1 = a7 + t0;
        a7 = a7 + t0;
    }
    t1 = (t1 << 2) & 0x3FF;
    t1 = base | t1;
    mode++;
    *(short *)d = (short)t1;
    if (mode == 7) {
        mode -= 6;
    }
    goto Lb3c;

Lb04:
    d += 2;
    if (t0 == 0x1FF) {
        goto Lc50;
    }
    bits <<= 10;
    cnt += 10;
    if (cnt & 0x10) {
        cnt &= 0xF;
        u = *(unsigned short *)s;
        s += 2;
        bits |= u << cnt;
    }
    t0 = base | t0;
    *(short *)d = (short)t0;

Lb3c:
    {
        int ge = ((int)(d - end) >= 0);
        d += 2;
        if (ge) {
            goto Lc84;
        }
    }
    goto Lb48;

Lb48:
    tp = (unsigned char *)dec_dct_vlc_tbl13 + (((bits >> 19) << 3));
    t1 = *(unsigned int *)tp;
    if (t1 != 0) {
        at = t1 & 0xFF;
        goto Lba4;
    }
    bits <<= 8;
    cnt += 8;
    if (cnt & 0x10) {
        cnt &= 0xF;
        u = *(unsigned short *)s;
        s += 2;
        bits |= u << cnt;
    }
    tp = (unsigned char *)dec_dct_vlc_tbl9 + ((bits >> 23) << 2);
    t1 = *(unsigned int *)tp;
    t3 = 0;
    at = t1 & 0xFF;
    goto Lba8;

Lba4:
    t3 = *(unsigned int *)(tp + 4);

Lba8:
    bits <<= at;
    cnt += at;
    if (cnt & 0x10) {
        cnt &= 0xF;
        u = *(unsigned short *)s;
        s += 2;
        bits |= u << cnt;
    }
    t1 >>= 16;
    if (t1 == 0x7C1F) {
        goto Lc2c;
    }
    if (t1 == 0xFE00) {
        goto La2c;
    }
    *(short *)d = (short)t1;
    d += 2;
    if (t3 == 0) {
        goto Lb48;
    }
    t2 = t3 & 0xFFFF;
    if (t2 == 0x7C1F) {
        goto Lc2c;
    }
    if (t2 == 0xFE00) {
        goto La2c;
    }
    *(short *)d = (short)t2;
    d += 2;
    t2 = t3 >> 16;
    if (t2 == 0) {
        goto Lb48;
    }
    if (t2 == 0x7C1F) {
        goto Lc2c;
    }
    if (t2 == 0xFE00) {
        goto La2c;
    }
    *(short *)d = (short)t2;
    d += 2;
    goto Lb48;

Lc2c:
    t0 = bits >> 16;
    *(short *)d = (short)t0;
    d += 2;
    u = *(unsigned short *)s;
    s += 2;
    bits <<= 16;
    u <<= cnt;
    bits |= u;
    goto Lb48;

Lc50:
    t0 = 0xFE00;
    loopcnt = 0x40;
    do {
        *(short *)d = (short)t0;
        d += 2;
    } while (--loopcnt);
    return 0;

Lc84:
    D_80165CB8[0] = (int)s;
    D_80165CB8[1] = (int)d;
    D_80165CB8[2] = bits;
    D_80165CB8[3] = cnt;
    D_80165CB8[4] = base;
    D_80165CB8[5] = mode;
    D_80165CB8[6] = a7;
    D_80165CB8[7] = a8;
    D_80165CB8[8] = a9;
    return 1;
}
