#include "common.h"
#include "structs.h"
#include "psyq/libgpu.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

#define FILLREC(r) \
        r->f1C = ((int *)r->src->d)[6]; \
        r->f20 = r->src->c; \
        r->glyph_set = ((int *)r->src->d)[5]; \
        r->alt_glyph_set = ((int *)r->src->e)[5]; \
        r->f28 = ((int *)r->src->d)[2]; \
        r->f3C = ((int *)r->src->e)[2]; \
        r->f2C = ((int *)r->src->d)[3]; \
        r->f30 = ((int *)r->src->d)[4]; \
        r->f34 = r->src->a; \
        r->f40 = ((int *)r->src->e)[3]; \
        r->f44 = ((int *)r->src->e)[4]; \
        r->f48 = r->src->b;
#define TOSCR(r) \
        *(Ent24 **)0x1F800014 = r->src; \
        *(int *)0x1F800018 = r->font_no; \
        *(int *)0x1F80001C = r->f1C; \
        *(int *)0x1F800024 = r->glyph_set; \
        *(int *)0x1F800028 = r->f28; \
        *(int *)0x1F800020 = r->f20; \
        *(int *)0x1F80002C = r->f2C; \
        *(int *)0x1F800030 = r->f30; \
        *(int *)0x1F800034 = r->f34; \
        *(int *)0x1F800038 = r->alt_glyph_set; \
        *(int *)0x1F80003C = r->f3C; \
        *(int *)0x1F800040 = r->f40; \
        *(int *)0x1F800044 = r->f44; \
        *(int *)0x1F800048 = r->f48;
#define ISDIGIT(x) ((x) >= '0' && (x) <= '9')
#define va_arg(ap, T) (ap += sizeof(T), *(T *)(ap - sizeof(T)))
#define FONTS (*(char **)(disp_buf * 4 + D_800B8008 + 0x180))

#define READ_AXES(tbl) \
    pad_scale_axes(buf, (tbl) + 0x22); \
    for (i = 0; i < 4; i++) { \
        if (((u8 *)(tbl))[0x40 + i] != 0xFF) { \
            u8 *q = (u8 *)(tbl) + i; \
            pad_axis_mask |= 1 << q[0x40]; \
            if (q[0x40] != 0 && (pad_opt_flags & 2)) { \
                pad_axes[q[0x40]] = pad_resp_quick(buf[i]); \
            } else if (q[0x40] != 0 && (pad_opt_flags & 4)) { \
                pad_axes[q[0x40]] = pad_resp_slow(buf[i]); \
            } else { \
                pad_axes[((u8 *)(tbl))[0x40 + i]] = buf[i]; \
            } \
        } \
    }

/* Starts vibration pattern a of pad_vib_patterns for b frames, unless a
   pattern with a lower number is already running (pad_read plays it on an
   's' pad while bit 3 of pad_opt_flags, VIBRATION OFF, is clear). */
void pad_vib_start(int a, int b) {
    if (pad_vib_pattern >= a || pad_vib_pattern == 0) {
        pad_vib_pattern = a;
        pad_vib_tick = 0;
        pad_vib_len = b;
    }
}

/* Sends the motor on/off bit to port 0 (0x140 or 0x40) when it changes.
   Europe sends 0x40 either way. */
void pad_vib_set_motor(int a) {
    int s = a & 1;
    if (s != pad_vib_motor) {
#ifdef REGION_EUROPE
        pad_set_act(0, 0x40);
#else
        pad_set_act(0, s ? 0x140 : 0x40);
#endif
        pad_vib_motor = s;
    }
}

/* Clears the pad type, buttons, axes, option flags and vibration state. */
void pad_reset(void) { int i = 3; int *p = pad_axis_yaw; pad_type = 0; pad_mode_flags = 0; pad_held = 0; pad_pressed = 0; pad_axis_mask = 0; for (; i >= 0; i--) *p-- = 0; pad_opt_flags = 0; pad_vib_on = 0; pad_vib_motor = 0; pad_vib_pattern = 0; pad_vib_len = 0; pad_vib_tick = 0; }

/* RESPONSE QUICK curve (bit 1 of pad_opt_flags): adds a sine of half the axis
   value a, scaled by 7/24, clamped to -0x1000..0xFFF. */
short pad_resp_quick(short a) {
    short r = a;
    r += rsin((a / 2) & 0xFFF) * 7 / 24;
    if (r < -0x1000) r = -0x1000;
    if (r >= 0x1000) r = 0xFFF;
    return r;
}

/* RESPONSE SLOW curve (bit 2 of pad_opt_flags): as pad_resp_quick with the
   sine of the negated half value. */
short pad_resp_slow(short a) {
    short r = a;
    r += rsin((-(a / 2)) & 0xFFF) * 7 / 24;
    if (r < -0x1000) r = -0x1000;
    if (r >= 0x1000) r = 0xFFF;
    return r;
}

/* Maps four raw axis values through their 4-byte records (min, centre, max,
   dead zone): clamped to min..max, then 0 inside the dead zone and scaled to
   about +-0x1000 outside it. */
void pad_scale_axes(short *buf, u16 *tbl) {
    int i;
    for (i = 0; i < 4; i++, buf++) {
        u8 *t = (u8 *)tbl + i * 4;
        short lo = t[0];
        short hi = t[2];
        int c, dz, x, r;
        if (*buf < lo)
            *buf = lo;
        if (*buf > hi)
            *buf = hi;
        c = t[1];
        dz = t[3];
        x = (short)(*buf - c);
        if (x > dz)
            r = ((x - dz) << 13) / ((hi - c - dz) * 2) - 1;
        else if (x < -dz)
            r = ((x + dz) << 13) / -((lo - c + dz) * 2);
        else
            r = 0;
        *buf = r;
    }
}

/* Reads the pad for this frame. The controller type in pad_ids[0]
 * ('A', '#', 'S', 's') selects the button table and how the four axes are
 * read; buttons end up as bits in pad_held/pad_held_prev (new presses in
 * pad_pressed) and the byte-swapped raw words in pad_raw (edges in
 * pad_raw_pressed, auto-repeat in pad_raw_repeat). The type bytes are the
 * controller IDs 0x41 digital pad, 0x23 NeGcon, 0x53 analog joystick and
 * 0x73 analog pad (pad_cfg_digital, _negcon, _joystick, _analog). Europe
 * takes bits 0x4000000 and 0x8000000 from other buttons. */
void pad_read(void)
{
    short buf[4];
    Blk5F508 unused; /* FAKE(pad): written once and never read; purpose unknown */
    int s0;
    unsigned short s3;
    u16 *s5;
    u8 *q;
    int i;
    int th;
    int k;

    unused = D_80018B40;
    s0 = 0;
    pad_decode_all();
    s3 = pad_buttons[0];
    pad_axis_mask = 0;
    buf[0] = pad_analog[0][0];
    buf[1] = pad_analog[0][1];
    buf[2] = pad_analog[0][2];
    buf[3] = pad_analog[0][3];
    switch ((unsigned char)pad_ids[0]) {
    case 'A':
        {
            int *d;
            k = 3;
            d = pad_axis_yaw;
            for (; k >= 0; k--) *d-- = 0;
        }
        s5 = pad_cfg_digital;
        pad_type = 1;
        pad_buttons[0] = s3;
        if (s3 & 0x10) s0 |= 0x200000;
        if (s3 & 0x40) s0 |= 0x400000;
        if (s3 & 0x80) s0 |= 0x800000;
        if (s3 & 0x20) s0 |= 0x1000000;
        if (s3 & 8) s0 |= 0x2000000;
        if (s3 & USA_EUR_JPN(0x4000, 0x2000)) s0 |= 0x4000000;
        if (s3 & USA_EUR_JPN(0x1000, 0xD000)) s0 |= 0x8000000;
        if (s3 & 0x500) s0 |= 0x10000000;
        if (s3 & 0xA00) s0 |= 0x20000000;
        if (s3 & 1) s0 |= 0x40000000;
        break;
    case '#':
        pad_type = 2;
        s5 = pad_cfg_negcon;
        READ_AXES(s5);
        if (buf[0] > 0x400) s3 |= 0x4000;
        if (buf[3] > 0x400) s3 |= 0x8000;
        if (buf[2] > 0x400) s3 |= 0x400;
        pad_buttons[0] = s3;
        if (s3 & 0x10) s0 |= 0x200000;
        if (s3 & 0x40) s0 |= 0x400000;
        if (s3 & 0x80) s0 |= 0x800000;
        if (s3 & 0x20) s0 |= 0x1000000;
        if (s3 & 8) s0 |= 0x2000000;
        if (s3 & 0x2000) s0 |= 0x4000000;
        if (s3 & USA_EUR_JPN(0x1000, 0xD000)) s0 |= 0x8000000;
        if (s3 & 0x500) s0 |= 0x10000000;
        if (s3 & 0xA00) s0 |= 0x20000000;
        break;
    case 'S':
        {
            u16 *t = pad_cfg_joystick;
            if (pad_mode_flags & 8) { pad_type = 5; s5 = t; } else { pad_type = 3; s5 = t; }
        }
        READ_AXES(s5);
        th = 0x400;
        if ((s3 & 0x10) || buf[0] < -th) s0 |= 0x200000;
        if ((s3 & 0x40) || buf[0] > th) s0 |= 0x400000;
        if ((s3 & 0x80) || buf[1] < -th) s0 |= 0x800000;
        if ((s3 & 0x20) || buf[1] > th) s0 |= 0x1000000;
        if (s3 & 8) s0 |= 0x2000000;
        if (s3 & USA_EUR_JPN(0xC000, 0xA000)) s0 |= 0x4000000;
        if (s3 & USA_EUR_JPN(0x1000, 0x5000)) s0 |= 0x8000000;
        if (s3 & 0x500) s0 |= 0x10000000;
        if (s3 & 0xA00) s0 |= 0x20000000;
        if (s3 & 1) s0 |= 0x40000000;
        break;
    case 's':
        pad_type = 4;
        s5 = pad_cfg_analog;
        READ_AXES(s5);
        th = 0xEAA;
        if ((s3 & 0x10) || buf[0] < -th || buf[2] < -th) s0 |= 0x200000;
        if ((s3 & 0x40) || buf[0] > th || buf[2] > th) s0 |= 0x400000;
        if ((s3 & 0x80) || buf[1] < -th || buf[3] < -th) s0 |= 0x800000;
        if ((s3 & 0x20) || buf[1] > th || buf[3] > th) s0 |= 0x1000000;
        if (s3 & 8) s0 |= 0x2000000;
        if (s3 & USA_EUR_JPN(0x4000, 0x2000)) s0 |= 0x4000000;
        if (s3 & USA_EUR_JPN(0x1000, 0xD000)) s0 |= 0x8000000;
        if (s3 & 0x500) s0 |= 0x10000000;
        if (s3 & 0xA00) s0 |= 0x20000000;
        if (s3 & 1) s0 |= 0x40000000;
        if (pad_opt_flags & 8) {
            pad_vib_on = 0;
            pad_vib_pattern = 0;
        } else if (pad_vib_pattern != 0 && D_800B84D4 == 0) {
            pad_vib_on = (pad_vib_patterns[pad_vib_pattern] & (1 << (pad_vib_tick & 0x1F))) != 0;
            pad_vib_tick++;
            if (pad_vib_len < pad_vib_tick) {
                pad_vib_pattern = 0;
            }
        } else {
            pad_vib_on = 0;
        }
        pad_vib_set_motor(pad_vib_on);
        break;
    default:
        {
            int *d;
            k = 3;
            d = pad_axis_yaw;
            pad_held_prev = 0;
            pad_type = 0;
            pad_held = 0;
            pad_pressed = 0;
            pad_axis_mask = 0;
            for (; k >= 0; k--) *d-- = 0;
        }
        return;
    }
    for (k = 0; k < 21; k++, s5++) {
        if (*s5 != 0 && (s3 & *s5)) {
            s0 |= 1 << k;
        }
    }
    {
        int old = pad_held_prev;
        pad_held = s0;
        pad_held_prev = s0;
        pad_pressed = ~old & s0;
    }
    if ((pad_mode_flags & 2) && (pad_axis_mask & 1)) {
        pad_axes[0] = -pad_axes[0];
    }
    if ((pad_mode_flags & 4) && (pad_axis_mask & 2) && pad_axes[1] != 0) {
        pad_axes[1] = ~pad_axes[1];
    }
    if (pad_opt_flags & 1) {
        if (pad_held & 0x100000) {
            pad_axis_yaw[0] = pad_axis_roll;
            pad_axis_roll = 0;
        } else {
            pad_axis_yaw[0] = 0;
        }
    }
    pad_raw_repeat = 0;
    {
        int old;
        k = ((u16 *)pad_buttons)[0];
        k = ((k << 8) & 0xFF00) | ((unsigned int)k >> 8);
        k |= ((((u16 *)pad_buttons)[4] << 8) | (((u16 *)pad_buttons)[4] >> 8)) << 16;
        old = pad_raw;
        pad_raw = k;
        pad_raw_pressed = (k ^ old) & k;
        if (pad_raw_pressed != 0) {
            pad_raw_repeat = pad_raw_pressed;
            pad_repeat_timer = 0;
        } else if (k != 0) {
            if ((unsigned)++pad_repeat_timer >= 10 && !((pad_repeat_timer - 10) & 3)) {
                pad_raw_repeat = k;
            }
        }
    }
}

/* Extracts three angles from the short rotation matrix a into the int triple at b. */
void mat_to_angles(short *a, int b)
{
    LBlk16 bufLow;
    LBlk16 bufHigh;
    int v2;
    int v8;
    int v5;

    bufHigh = *(LBlk16 *)mat_to_angles_ref_vec;
    ((Mat *)0x1F800098)->s[0] = 0x1000;
    ((Mat *)0x1F800098)->s[1] = 0;
    ((Mat *)0x1F800098)->s[2] = 0;
    ((Mat *)0x1F800098)->s[3] = 0;
    ((Mat *)0x1F800098)->s[4] = 0x1000;
    ((Mat *)0x1F800098)->s[5] = 0;
    ((Mat *)0x1F800098)->s[6] = 0;
    ((Mat *)0x1F800098)->s[7] = 0;
    ((Mat *)0x1F800098)->s[8] = 0x1000;
    v2 = ((Mat *)a)->s[2];
    v8 = ((Mat *)a)->s[8];
    v5 = ((Mat *)a)->s[5];
    RotMatrixY(((int *)b)[1] = ratan2(v2, v8), (Blk32 *)0x1F800098);
    ApplyMatrixLV((int *)0x1F800098, (int *)&bufHigh, (int *)&bufLow);
    TransposeMatrix((int *)a, (int *)0x1F800098);
    ApplyMatrixLV((int *)0x1F800098, (int *)&bufLow, (int *)&bufHigh);
    ((int *)b)[2] = -ratan2(bufHigh.w[1], bufHigh.w[0]);
    ((int *)b)[0] = -ratan2(v5, SquareRoot0(v8 * v8 + v2 * v2));
}

/* Builds the rotation matrix for the angles a (Z, then X, then Y) in m
   (0x4000 = 1.0) and its short form (0x1000 = 1.0) in o. */
void mat_from_angles(int *a, int *m, short *o) {
    m[0] = 0x4000;
    m[1] = 0;
    m[2] = 0;
    m[3] = 0;
    m[4] = 0x4000;
    m[5] = 0;
    m[6] = 0;
    m[7] = 0;
    m[8] = 0x4000;
    mat_rot_z(a[2], (int)m);
    mat_rot_x(a[0], (int)m);
    mat_rot_y(a[1], (int)m);
    mat_to_short(m, o);
}

/* Sets the int matrix a and the short matrix b to identity. */
void mat_identity(int *a, short *b) { a[0] = 0x4000; a[4] = 0x4000; a[8] = 0x4000; a[1] = 0; a[2] = 0; a[3] = 0; a[5] = 0; a[6] = 0; a[7] = 0; b[0] = 0x1000; b[1] = 0; b[2] = 0; b[3] = 0; b[4] = 0x1000; b[5] = 0; b[6] = 0; b[7] = 0; b[8] = 0x1000; }

/* Turns the matrix out by the rotation for the three angles in a
   (out = out * R(a), rebuilt by mat_orthonormalize), then stores its short
   form in o and its angles in c. */
void mat_rotate_local(int *a, int *out, short *o, int c) {
    int m[9];
    m[0] = 0x4000;
    m[1] = 0;
    m[2] = 0;
    m[3] = 0;
    m[4] = 0x4000;
    m[5] = 0;
    m[6] = 0;
    m[7] = 0;
    m[8] = 0x4000;
    mat_rot_z(a[2], (int)m);
    mat_rot_x(a[0], (int)m);
    mat_rot_y(a[1], (int)m);
    mat_mul(out, (int)m);
    mat_orthonormalize(a, m, out);
    mat_to_short(out, o);
    mat_to_angles(o, c);
}

/* Loads the rotation matrix a into the GTE with no translation, rotates
   (0, 0, r >> 5) into m and scales it by 64: the velocity for speed r along
   the matrix's Z axis (as obj_velocity_from_angles). */
void obj_velocity_from_matrix(int a, int *m, int r) {
    SetRotMatrix((void *)a);
    *(int *)0x1F8000B4 = 0;
    *(int *)0x1F8000B0 = 0;
    *(int *)0x1F8000AC = 0;
    SetTransMatrix((int *)0x1F800098);
    *(short *)0x1F800092 = 0;
    *(short *)0x1F800090 = 0;
    *(short *)0x1F800094 = r >> 5;
    RotTrans((short *)0x1F800090, m, (int *)0x1F8000D8);
    m[0] <<= 6;
    m[1] <<= 6;
    m[2] <<= 6;
}

/* Adds the body-axis turn rates q to the three angles p (x, y, z: the
   yaw and roll steps depend on the pitch p[0]), wrapping each to
   -0x800..0x800. */
int obj_turn(int *p, int *q)
{
    int a, b, c, d;
    int t1, t2, t;

    a = rsin(p[0]);
    b = rcos(p[0]);
    rcos(p[1]);
    c = rsin(p[2]);
    d = rcos(p[2]);

    if (b == 0) {
        if (p[0] >= 0)
            p[1] = p[1] + q[2];
        else
            p[1] = p[1] - q[2];

        p[0] = p[0] + (((q[0] * d) >> 12) - ((q[1] * c) >> 12));
        p[2] = p[2] + (((q[2] * b) >> 12) - ((q[1] * a) >> 12));
    } else {
        p[0] = p[0] + (((q[0] * d) >> 12) - ((q[1] * c) >> 12));

        t1 = (((q[0] * c) >> 12) << 12) / b;
        t2 = (((q[1] * d) >> 12) << 12) / b;
        t = (a << 12) / b;

        p[1] = p[1] + (t1 + t2);

        p[2] = p[2] + (q[2] + (((((q[0] * c) >> 12) * t) >> 12)) + (((((q[1] * d) >> 12) * t) >> 12)));
    }

    if (p[0] > 0x800)
        p[0] -= 0x1000;
    if (p[0] < -0x800)
        p[0] += 0x1000;
    if (p[1] > 0x800)
        p[1] -= 0x1000;
    if (p[1] < -0x800)
        p[1] += 0x1000;
    if (p[2] > 0x800)
        p[2] -= 0x1000;
    if (p[2] < -0x800)
        p[2] += 0x1000;
}

/* Loads the rotation from words 4..6 of a into the GTE with no translation,
   rotates (0, 0, word 12 >> 5) into words 13..15 and scales them by 64: the
   object's velocity from its angles and speed (obj_move adds it). */
void obj_velocity_from_angles(void *va) {
    int *a = va;
    short *sv = (short *)0x1F800090;
    sv[0] = a[4];
    sv[1] = a[5];
    sv[2] = a[6];
    RotMatrixYXZ((short *)0x1F800090, (int *)0x1F800098);
    SetRotMatrix((void *)0x1F800098);
    *(int *)0x1F8000B4 = 0;
    *(int *)0x1F8000B0 = 0;
    *(int *)0x1F8000AC = 0;
    SetTransMatrix((void *)0x1F800098);
    sv[1] = 0;
    sv[0] = 0;
    sv[2] = a[12] >> 5;
    RotTrans((short *)0x1F800090, a + 13, (int *)0x1F8000D8);
    a[13] <<= 6;
    a[14] <<= 6;
    a[15] <<= 6;
}

/* Adds the velocity in words 13..15 to the position in words 0..2. */
void obj_move(int *p) { p[1] += p[14]; p[0] += p[13]; p[2] += p[15]; }

/* Subtracts the velocity in words 13..15 from the position in words 0..2. */
void obj_move_back(int *p) { p[1] -= p[14]; p[0] -= p[13]; p[2] -= p[15]; }

/* Converts the 0x4000-scaled int matrix m to the 0x1000-scaled short matrix o. */
void mat_to_short(int *m, short *o) { int i, j; for (i = 0; i < 3; i++) { int *q; short *r; for (j = 0, r = o, q = m; j < 3; j++) { *r++ = (short)*q++ >> 2; } m += 3; o += 3; } }

/* Length of a vector of length about 0x4000 from its squared length a:
   0x3FE8 plus the index of the last of 48 table entries a reaches. */
int vec_len_near_unit(int a) {
    int i = 47;
    int *p = vec_len_sq_tbl_last;

    while (i >= 0) {
        if (a >= *p) {
            return i + 0x3FE8;
        }
        i--;
        p--;
    }
}

/* Scales a to length 0x4000 into b, in two passes of vec_len_near_unit. */
void vec_normalize(int *a, int *b)
{
    int v[3];
    int d;

    v[0] = (a[0] << 14) / (d = vec_len_near_unit(a[0] * a[0] + a[1] * a[1] + a[2] * a[2]));
    v[1] = (a[1] << 14) / d;
    v[2] = (a[2] << 14) / d;

    d = vec_len_near_unit(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
    b[0] = (v[0] << 14) / d;
    b[1] = (v[1] << 14) / d;
    b[2] = (v[2] << 14) / d;
}

/* Cross product of a and b (fixed point, >> 14) into out. */
void vec_cross(int *a, int *b, int *out) {
    out[0] = (a[1] * b[2] - a[2] * b[1]) >> 14;
    out[1] = (a[2] * b[0] - a[0] * b[2]) >> 14;
    out[2] = (a[0] * b[1] - a[1] * b[0]) >> 14;
}

/* Rebuilds the 3x3 matrix m (columns at stride 3) into out: the column picked
   by the last nonzero component of a is passed through vec_normalize, the other
   two are rebuilt from cross products (vec_cross). Does nothing when a is zero. */
void mat_orthonormalize(int *a, int *m, int *out)
{
    int v0[4], v1[4], v2[4], v3[4];
    int off, i;

    if (a[0] == 0 && a[1] == 0 && a[2] == 0)
        return;

    if (a[1] != 0)
        i = 1;
    if (a[0] != 0)
        i = 0;

    if (a[2] != 0)
        i = 2;
    off = i << 2;

    v0[0] = *(int *)(off + (int)m);
    v0[1] = *(int *)(off + (int)m + 0xC);
    v0[2] = *(int *)(off + (int)m + 0x18);
    vec_normalize(v0, v1);

    *(int *)(off + (int)out) = v1[0];
    *(int *)(off + (int)out + 0xC) = v1[1];
    *(int *)(off + (int)out + 0x18) = v1[2];

    i = i - 1;
    if (i < 0)
        i = 2;

    v0[0] = m[i];
    v0[1] = m[i + 3];
    v0[2] = m[i + 6];
    vec_cross(v0, v1, v2);
    i = i - 1;
    vec_normalize(v2, v0);
    if (i < 0)
        i = 2;

    out[i] = v0[0];
    out[i + 3] = v0[1];
    out[i + 6] = v0[2];

    vec_cross(v1, v0, v2);
    i = i + 1;
    vec_normalize(v2, v3);
    if (i == 3)
        i = 0;

    out[i] = v3[0];
    out[i + 3] = v3[1];
    out[i + 6] = v3[2];
}

/* Sine of a 4096-unit angle from a quarter-wave table (0x4000 = 1.0, the
   scale of the int matrices here). */
int mat_sin(int a) {
    a -= (a / 4096) * 4096;
    if (a < 0) a += 0x1000;
    if (a >= 0x800) {
        if (a >= 0xC00) return -mat_sin_tbl[0x1000 - a];
        return -D_800A9524[a];
    }
    if (a >= 0x400) return mat_sin_tbl[0x800 - a];
    return mat_sin_tbl[a];
}

/* Multiplies the matrix at b by a rotation of a about X, on the left. */
void mat_rot_x(int a, int b) {
    int m[9];
    int x;
    int y;
    x = mat_sin(0x400 - a);
    y = mat_sin(a);
    m[0] = 0x4000;
    m[1] = 0;
    m[2] = 0;
    m[3] = 0;
    m[4] = x;
    m[5] = -y;
    m[6] = 0;
    m[7] = y;
    m[8] = x;
    mat_mul(m, b);
}

/* Multiplies the matrix at b by a rotation of a about Y, on the left. */
void mat_rot_y(int a, int b) {
    int m[9];
    int x;
    int y;
    x = mat_sin(0x400 - a);
    y = mat_sin(a);
    m[0] = x;
    m[1] = 0;
    m[2] = y;
    m[3] = 0;
    m[4] = 0x4000;
    m[5] = 0;
    m[6] = -y;
    m[7] = 0;
    m[8] = x;
    mat_mul(m, b);
}

/* Multiplies the matrix at b by a rotation of a about Z, on the left. */
void mat_rot_z(int a, int b) {
    int m[9];
    int x;
    int y;
    x = mat_sin(0x400 - a);
    y = mat_sin(a);
    m[0] = x;
    m[1] = -y;
    m[2] = 0;
    m[3] = y;
    m[4] = x;
    m[5] = 0;
    m[6] = 0;
    m[7] = 0;
    m[8] = 0x4000;
    mat_mul(m, b);
}

/* Multiplies the 3x3 matrices a and b into the scratchpad at 0x1F8000E0 and stores the result, shifted down by 14, into b. */
void mat_mul(int *m, int bb) {
    int (*a)[3] = (int (*)[3])m;
    int (*b)[3] = (int (*)[3])bb;
    int (*t)[3] = (int (*)[3])0x1F8000E0;
    int i, j, k;
    for (i = 0; i < 3; i++) {
        for (j = 2; j >= 0; j--) {
            t[i][j] = 0;
        }
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            for (k = 0; k < 3; k++) {
                t[i][j] += a[i][k] * b[k][j];
            }
        }
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            b[i][j] = t[i][j] >> 14;
        }
    }
}

// The program's entry: initialises, then runs the state returned by each
// mode function until one returns 0 (sys_mode holds the current one,
// sys_prev_mode the one before). The call to __main at its start is the
// one GCC puts in every main.
int main(void)
{
    int state;

    sys_mode = 1;
    sys_init();
    pad_read();
    VSync(0);
    state = 2;
    for (;;) {
        sys_prev_mode = sys_mode;
        sys_mode = state;
        if (state == 0)
            return;
        switch (state) {
        case 2:
            state = title_run();
            break;
        case 3:
            state = menu_run();
            break;
        case 4:
            state = flt_run();
            break;
        case 5:
            state = demo_run();
            break;
        default:
            state = 0;
            break;
        }
    }
}

/* Formatted text output: %C sets the colour, %F the font, %d/%x/%X print
   numbers with optional width and zero fill, %s a string; two-byte
   character codes go to the wide-glyph routines. */
void font_printf(char *fmt, ...)
{
    char *ap;
    u8 *p;
    char *s7, *s6, *s5;
    int zero;
    char *buf;
    int width;
    u8 c;
    int i, k, n;

    s7 = 0;
    s6 = 0;
    zero = 0;
    buf = (char *)0x1F800180;
    {
        Ent24 *src = ((Rec4C *)scratch_save_buf)->src;
        char *base = FONTS;
        s5 = base + *(int *)0x1F800024 * 0x1C;
        if (src->e != 0)
            s7 = base + *(int *)0x1F800038 * 0x1C;
        if (src->f != 0)
            s6 = base + ((int *)src->f)[2] * 0x1C;
    }
    p = (u8 *)fmt;
    ap = (char *)&fmt + sizeof(fmt);
    while ((c = *p) != 0) {
        if (c != '%') {
            if ((u8)(c + 0x80) < 0x20) {
                i = (c << 8) | p[1];
                if (s7 != 0 && (u32)(i - 0x829F) < 0xF8) {
                    font_put_kana(i, s7);
                } else if (s6 != 0) {
                    font_put_kanji(i, s6);
                }
                p++;
            } else {
                font_put_char(c, s5);
            }
            p++;
            continue;
        }
        p++;
        if (*p >= '0' && *p <= '9') {
            width = *p - '0';
            p++;
            if (width == 0)
                zero = 1;
            if (ISDIGIT(*p)) {
                width *= 10;
                width += *p - '0';
                p++;
            }
        } else {
            width = 0;
            zero = 0;
        }
        if ((u32)width > 0x20)
            width = 0x20;
        switch (*p) {
        case 'C':
            p++;
            if (ISDIGIT(*p)) {
                int k = *p - '0';
                if (ISDIGIT(p[1])) {
                    p++;
                    k *= 10;
                    k += *p - '0';
                }
                if (k < 0x10) {
                    *(int *)0x1F800010 = k;
                }
            }
            break;
        case 'F':
            p++;
            if (ISDIGIT(*p)) {
                int n = *p - '0';
                if (n < 4) {
#define R ((Rec4C *)scratch_save_buf)
                    char *base;
                    R->src = font_table + n;
                    R->font_no = n;
                    FILLREC(R)
                    TOSCR(R)
                    base = FONTS;
                    s5 = base + *(int *)0x1F800024 * 0x1C;
                    if (R->src->e != 0)
                        s7 = base + *(int *)0x1F800038 * 0x1C;
                    else
                        s7 = 0;
                    s6 = 0;
                    if (R->src->f != 0)
                        s6 = FONTS + ((int *)R->src->f)[2] * 0x1C;
#undef R
                }
            }
            break;
        case 'd': {
            int v = va_arg(ap, int);
            int neg;
            i = 0x1F;
            if (width != 0)
                i = width - 1;
            if (v == 0) {
                if (width >= 2) {
                    if (zero) {
                        for (i = 0; i < width - 1; i++)
                            font_put_char('0', s5);
                    } else {
                        { int *sc = (int *)0x1F800000; sc[0] = sc[0] + (width - 1) * sc[0x34 / 4]; }
                    }
                }
                font_put_char('0', s5);
                break;
            }
            neg = 0;
            if (v < 0) {
                v = -v;
                neg = 1;
            }
            while (v != 0 && i >= 0) {
                buf[i--] = v % 10 + '0';
                v /= 10;
            }
            if (neg == 1)
                buf[i--] = '-';
            if (width != 0 && i >= 0) {
                if (zero) {
                    for (k = 0; k < i + 1; k++)
                        font_put_char('0', s5);
                } else {
                    { int *sc = (int *)0x1F800000; sc[0] = sc[0] + (i + 1) * sc[0x34 / 4]; }
                }
            }
            if (width == 0)
                width = 0x20;
            for (i++; i < width; i++)
                font_put_char(buf[i], s5);
            break;
        }
        case 'X':
        case 'x': {
            u32 v = va_arg(ap, u32);
            i = 0x1F;
            if (width != 0)
                i = width - 1;
            if (v == 0) {
                for (n = 0; n < width; n++)
                    font_put_char('0', s5);
                break;
            }
            do {
                int d, ch;
                if (i < 0)
                    break;
                d = v & 0xF;
                if ((u32)d < 10)
                    ch = d + '0';
                else if (*p == 'x')
                    ch = d + 'a' - 10;
                else
                    ch = d + 'A' - 10;
                /* FAKE(block): the nested blocks weight this store for the allocator */
                do { do { buf[i--] = ch; } while (0); } while (0);
                v >>= 4;
            } while (v != 0);
            while (i >= 0)
                buf[i--] = '0';
            if (width == 0)
                width = 0x20;
            for (i++; i < width; i++)
                font_put_char(buf[i], s5);
            break;
        }
        case 's': {
            u8 *q = va_arg(ap, u8 *);
            u8 d;
            while ((d = *q) != 0) {
                if ((u8)(d + 0x80) < 0x20) {
                    i = (d << 8) | q[1];
                    if (s7 != 0 && (u32)(i - 0x829F) < 0xF8) {
                        font_put_kana(i, s7);
                    } else if (s6 != 0) {
                        font_put_kanji(i, s6);
                    }
                    q++;
                } else {
                    font_put_char(d, s5);
                }
                q++;
            }
            break;
        }
        default:
            font_put_char(*p, s5);
            break;
        }
        p++;
    }
}
