#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

#define CAT_(a, b) a##b
#define CTC2_3(r, g, b) CAT_(__as, m__) volatile ("ctc2 %0,$13\n\tctc2 %1,$14\n\tctc2 %2,$15" : : "r"(r), "r"(g), "r"(b))
#define _CAT(a, b) a##b
#define _EMIT(x) _CAT(__a,sm__) volatile (x)
#define CLAMP(x, lo, hi) ((x) < (lo) ? (lo) : ((x) > (hi) ? (hi) : (x)))
/* Binary to BCD, as in src/libgpu.c. */
#define itob(v) ((v) / 10 * 16 + (v) % 10)

int SpuRGetAllKeysStatus(int a0, int a1, char *a2)
{
    int one, three, two, i;
    unsigned short v;

    if (a0 < 0)
        a0 = 0;
    if (a0 >= 0x18)
        return -3;
    if (a1 >= 0x18)
        a1 = 0x17;
    if (a1 < 0)
        return -3;
    if (a1 < a0)
        return -3;

    i = a0;
    a1++;
    if (i < a1) {
        one = 1;
        three = 3;
        two = 2;
        do {
            v = _spu_RXX[i * 8 + 6];
            if (_spu_keystat & (one << i)) {
                if (v != 0) {
                    a2[i] = one;
                } else {
                    a2[i] = three;
                }
            } else {
                if (v != 0) {
                    a2[i] = two;
                } else {
                    a2[i] = 0;
                }
            }
            i++;
        } while (i < a1);
    }
    return 0;
}

void SpuGetAllKeysStatus(u8 *out)
{
    int n = 0x18;
    int i = 0;
    int one = 1;
    int three = 3;
    int two = 2;
    u8 *p = out;
    u8 *q;
    int test;
    int h;

    for (; i < n; i++, p++) {
        q = (u8 *)((i << 4) + (u32)_spu_RXX);
        test = _spu_keystat & (one << i);
        h = *(unsigned short *)(q + 0xC);

        if (test) {
            if (h)
                *p = one;
            else
                *p = three;
        } else {
            if (h)
                *p = two;
            else
                *p = 0;
        }
    }
}

int SpuSetVoiceAttr(void *arg)
{
    return _SpuSetVoiceAttr(arg, 0, 0x17, 0);
}

/* Sets voice attributes (the SDK's setter over a range of voices): for each
   voice from..to selected in attr->voice, writes the pitch, volumes, sample
   addresses and envelope fields that attr->mask selects (all of them when the
   mask is zero) to that voice's SPU registers. Returns -3 for a bad range;
   unless flag is set, ends with a short delay. */
int _SpuSetVoiceAttr(SpuVoiceAttr *attr, int from, int to, int flag) {
    volatile int i;
    volatile int n;
    int voice;
    int ofs;
    short volL;
    short volR;
    int mode;
    unsigned int mask;
    int all;
    int m;
    unsigned short t;
    unsigned short cnt;

    volL = 0;
    volR = 0;
    mask = attr->mask;
    all = mask == 0;
    if (from < 0) {
        from = 0;
    }
    if (from >= 24) {
        return -3;
    }
    if (to >= 24) {
        to = 23;
    }
    if (to < 0 || to < from) {
        return -3;
    }
    to++;
    for (voice = from; voice < to; voice++) {
        if (attr->voice & (1 << voice)) {
            ofs = voice << 3;
            if (all || (mask & 0x10)) {
                _spu_RXX[voice * 8 + 2] = attr->pitch;
            }
            if (all || (mask & 0x40)) {
                _spu_voice_centerNote[voice] = attr->sample_note;
            }
            if (all || (mask & 0x20)) {
                _spu_RXX[ofs + 2] = _spu_note2pitch(_spu_voice_centerNote[voice] >> 8, _spu_voice_centerNote[voice] & 0xFF,
                                                    attr->note >> 8, attr->note & 0xFF);
            }
            if (all || (mask & 0x20000)) {
                _spu_RXX[ofs + 4] = attr->adsr1;
            }
            if (all || (mask & 0x40000)) {
                _spu_RXX[ofs + 5] = attr->adsr2;
            }
            if (all || (mask & 1)) {
                if (all || (mask & 4)) {
                    switch (attr->volmode.left) {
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
                        volL = attr->volume.left;
                        mode = 0;
                        break;
                    default:
                        volL = attr->volume.left;
                        mode = 0;
                        break;
                    }
                } else {
                    volL = attr->volume.left;
                    mode = 0;
                }
                if (mode != 0) {
                    if (attr->volume.left > 0x7F) {
                        volL = 0x7F;
                    } else if (attr->volume.left < 0) {
                        volL = 0;
                    } else {
                        volL = attr->volume.left;
                    }
                }
                cnt = volL & 0x7FFF;
                _spu_RXX[ofs + 0] = cnt | mode;
            }
            if (all || (mask & 2)) {
                if (all || (mask & 8)) {
                    switch (attr->volmode.right) {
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
                        volR = attr->volume.right;
                        mode = 0;
                        break;
                    default:
                        volR = attr->volume.right;
                        mode = 0;
                        break;
                    }
                } else {
                    volR = attr->volume.right;
                    mode = 0;
                }
                if (mode != 0) {
                    if (attr->volume.right > 0x7F) {
                        volR = 0x7F;
                    } else if (attr->volume.right < 0) {
                        volR = 0;
                    } else {
                        volR = attr->volume.right;
                    }
                }
                cnt = volR & 0x7FFF;
                _spu_RXX[ofs + 1] = cnt | mode;
            }
            if (all || (mask & 0x10000)) {
                _spu_FsetRXXa(ofs | 7, attr->loop_addr);
            }
            if (all || (mask & 0x80)) {
                _spu_FsetRXXa(ofs | 3, attr->addr);
            }
            if (all || (mask & 0x800)) {
                if (all || (mask & 0x100)) {
                    switch (attr->a_mode) {
                    case 1:
                        m = 0;
                        break;
                    case 5:
                        m = 0x80;
                        break;
                    default:
                        m = 0;
                        break;
                    }
                } else {
                    m = 0;
                }
                if (attr->ar > 0x7F) {
                    t = 0x7F;
                } else {
                    t = attr->ar;
                }
                cnt = _spu_RXX[ofs + 4];
                cnt &= 0xFF;
                cnt |= (t | m) << 8;
                _spu_RXX[ofs + 4] = cnt;
            }
            if (all || (mask & 0x1000)) {
                if (attr->dr > 0xF) {
                    t = 0xF;
                } else {
                    t = attr->dr;
                }
                cnt = _spu_RXX[ofs + 4];
                cnt &= 0xFF0F;
                cnt |= t << 4;
                _spu_RXX[ofs + 4] = cnt;
            }
            if (all || (mask & 0x8000)) {
                if (attr->sl > 0xF) {
                    t = 0xF;
                } else {
                    t = attr->sl;
                }
                cnt = _spu_RXX[ofs + 4];
                cnt &= 0xFFF0;
                cnt |= t;
                _spu_RXX[ofs + 4] = cnt;
            }
            if (all || (mask & 0x2000)) {
                if (all || (mask & 0x200)) {
                    switch (attr->s_mode) {
                    case 1:
                        m = 0;
                        break;
                    case 3:
                        m = 0x100;
                        break;
                    case 5:
                        m = 0x200;
                        break;
                    case 7:
                        m = 0x300;
                        break;
                    default:
                        m = 0x100;
                        break;
                    }
                } else {
                    m = 0;
                }
                if (attr->sr > 0x7F) {
                    t = 0x7F;
                } else {
                    t = attr->sr;
                }
                cnt = _spu_RXX[ofs + 5];
                cnt &= 0x3F;
                cnt |= (t | m) << 6;
                _spu_RXX[ofs + 5] = cnt;
            }
            if (all || (mask & 0x4000)) {
                if (all || (mask & 0x400)) {
                    switch (attr->r_mode) {
                    case 3:
                        m = 0;
                        break;
                    case 7:
                        m = 0x20;
                        break;
                    default:
                        m = 0;
                        break;
                    }
                } else {
                    m = 0;
                }
                if (attr->rr > 0x1F) {
                    t = 0x1F;
                } else {
                    t = attr->rr;
                }
                cnt = _spu_RXX[ofs + 5];
                cnt &= 0xFFC0;
                cnt |= t | m;
                _spu_RXX[ofs + 5] = cnt;
            }
        }
    }
    if (flag == 0) {
        n = 1;
        for (i = 0; i < 2; i++) {
            n = n * 13;
        }
    }
    return 0;
}

/* libspu: the pitch register value for a note and fine tune relative to the
   sample's centre note and fine tune, from a table of one octave in 16ths
   of a semitone. */
unsigned short _spu_note2pitch(unsigned short cen, unsigned short cfine,
                               unsigned short note, unsigned short fine)
{
    int v;
    short s_f;
    short s_n;
    short s_q;
    short s_o;
    unsigned short ret;

    v = (fine + cfine) / 8;
    s_n = 0;
    s_f = v;
    while (s_f >= 16) {
        s_f -= 16;
        s_n++;
    }
    if (s_f < 0)
        s_f = 0;
    s_q = note + 0x3C - cen + s_n;
    s_o = s_q / 12;
    ret = _spu_pitch[((s_q % 12) << 4) + s_f];
    s_o -= 5;
    if (s_o > 0)
        ret <<= s_o;
    else if (s_o < 0)
        ret >>= -s_o;
    return ret;
}

/* Psy-Q _spu_pitch2note: converts an SPU pitch to (note << 8) | fine,
   relative to the base note and fine given; -1 when out of range. */
int _spu_pitch2note(unsigned short note, unsigned short fine, unsigned short pitch)
{
    int i;
    int bit;
    int lo;
    int range;
    int off;
    int semi;
    int f;
    int r;
    int n;

    bit = 0;
    for (i = 0; i < 16; i++) {
        if ((pitch >> i) & 1)
            bit = i;
    }
    range = 1 << (bit + 1);
    lo = 1 << bit;
    range -= lo;
    off = pitch - lo;
    semi = off * 12 / range;
    off -= range * semi / 12;
    f = fine + off * 1536 / range;
    n = note + (bit - 12) * 12 + semi;
    r = f % 128;
    n += f >= 128;
    if (n < 0)
        return -1;
    if (n >= 128)
        return -1;
    return (n << 8) | r;
}
