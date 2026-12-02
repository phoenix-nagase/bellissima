#include "common.h"
#include "psyq/libgpu.h"
#include "structs.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

#define W ((Work71A8 *)D_800B71A8)
#define W8670 ((Work71A8 *)D_800B8670)

void func_800708E8(void)
{
    func_80080124(0);
    D_800B8170 = 0;
    D_800B81FC = 0;
    D_800B83EC = 0;
    switch (D_800B8518) {
    case 0:
        ((Work71A8 *)D_800B71A8)->w[0x4C / 4] &= ~0x400;
        ((Work71A8 *)D_800B8670)->w[0x20C / 4] &= ~0x400;
        D_800B8084 = -1;
        goto dflt; /* FAKE(goto): goto shapes the control flow; kept from the matched draft */
    case 1:
        func_80098258(0);
        if (D_800B7D74 & 1)
            ((Work71A8 *)D_800B71A8)->w[0x60 / 4] = 1;
        else
            ((Work71A8 *)D_800B71A8)->w[0x60 / 4] = 0;
        if (func_80070C38() != 1) {
            func_8007EE14();
            D_800B84BC = 1;
            D_800B7F8C = 3;
        }
        break;
    case 2:
        if (!func_80087CEC(D_800B8280)) {
            D_800B8280 = 0;
            func_800817BC();
            if (D_800B8304 == 3) {
                D_800B8280 = 1;
                D_800B8518 = D_800B8364;
            }
        } else {
            func_800817BC();
            D_800B83A8 = 1;
        }
        break;
    case 3:
        func_80073D60();
        func_80098258(0);
        break;
    case 4:
        func_80062F54();
        func_80063A70();
        break;
    case 5:
        func_80072E50();
        func_80098258(0);
        break;
    case 6:
        func_80071E00();
        func_80098258(0);
        break;
    case 7:
        func_800716DC();
        func_80098258(0);
        break;
    default:
    dflt:
        func_8007276C();
        break;
    }
    func_80070B10();
    if (D_800B8304 == 3)
        D_800B8304 = 1;
    if (D_800B8304 == 1)
        func_80072D20();
    else if (D_800B8304 == 2)
        func_80072BF4();
    func_80080318();
}

void func_80070AFC(void) { D_800B8364 = 0; D_800B8304 = 2; }

void func_80070B10(void) { func_80082984(D_800B8084); }

/* Sets the menu defaults from the pad state and starts the screen. */
void func_80070B34(void) {
    D_800B7D6C[2] = 0;
    D_800B7D6C[1] = 0;
    D_800B7D6C[0] = 0;
    if (D_800B863C[0x1BC / 4] > 0) {
        D_800B7D6C[1] = 1;
        D_800B7D6C[0] = 1;
    }
    if (((unsigned char *)D_800B8670)[0x201] & 2) {
        D_800B7D6C[2] = 1;
        D_800B7D6C[1] = 1;
    }
    if (D_800B7D6C[1] == 0) {
        D_800B8018 = 2;
    } else {
        D_800B8018 = 0;
    }
    if (D_800B7D6C[0] == 1) {
        D_800B8210 = 0;
    } else {
        D_800B8210 = 1;
    }
    if (((Work71A8 *)D_800B71A8)->w[0x4C / 4] & 0x400) {
        D_800B8018 = 1;
        D_800B8210 = 2;
    }
    D_800B8274 = 1;
    D_800B8628 = 0;
    func_80068DD4(2, 0, 0);
}

/* Menu state machine stepped once a frame: D_800B8018 selects the screen,
   whose text is drawn through func_80080428; the pad bits in D_800B7D78 move
   the cursor (0x400000, 0x200000), confirm (0x6000000) or cancel (0x8000000).
   Returns 0 from state 4, 1 otherwise. */
int func_80070C38(void)
{
    char num[16];
    char buf[64];
    int i, j;
    char *d; /* FAKE(pad): unused local; purpose unknown */
    char *str; /* FAKE(pad): unused local; purpose unknown */
    int k;
    int b, a;
    int snd;
    int n;

    if (D_800B8280 == 1) {
        D_800B8280 = 0;
        func_80070B34();
        D_800B846C = 1;
        return 1;
    }
    if (D_800B846C == 2) {
        D_800B846C = 0;
    } else if (D_800B846C == 1) {
        D_800B846C = 2;
        return 1;
    }

    switch (D_800B8018) {
    case 0:
        D_800B8084 = 0x12;
        D_800B83A8 = 1;
        D_800B83AC = 0;
        W->w[0x4C / 4] &= ~0x400;
        W8670->w[0x20C / 4] &= ~0x400;
        func_80080428((int)D_800B7224, 0x20, 0x20);
        for (i = 0, j = 0; i < 3; i++, j++) {
            if (D_800B7D6C[i] == 0) {
                j--;
            } else {
                if (i == D_800B8210)
                    D_800B83AC = 0;
                else
                    D_800B83AC = 7;
                func_80080428((int)D_800AD5E0[i], 0x30, j * 32 + 0x40);
            }
        }
        if (D_800B7D78 & 0x400000) {
            if (D_800B7D6C[D_800B8210 + 1] != 0 && D_800B8210 < 2) {
                D_800B8210 = D_800B8210 + 1;
                func_80062984(0, 0x54, 0x54);
            }
        } else if ((D_800B7D78 & 0x200000) && D_800B7D6C[D_800B8210 - 1] != 0 && D_800B8210 > 0) {
            D_800B8210 = D_800B8210 - 1;
            func_80062984(0, 0x54, 0x54);
        }
        if (D_800B8304 == 0 && (D_800B7D78 & 0x6000000)) {
            if (D_800B8210 == 1)
                D_800B8018 = 2;
            else if (D_800B8210 == 0)
                D_800B8018 = 4;
            else if (D_800B8210 == 2)
                D_800B8018 = 1;
            func_80062984(1, 0x54, 0x54);
        } else if (D_800B7D78 & 0x8000000) {
            D_800B8304 = 2;
            func_80062984(2, 0x54, 0x54);
        }
        goto tail; /* FAKE(goto): goto shapes the control flow; kept from the matched draft */

    case 1:
        D_800B8084 = 0x19;
        D_800B83AC = 0;
        D_800B83A8 = 1;
        func_80080428((int)D_800191EC, 0x20, 0x20);
        D_800B80CC = 1;
        if (D_800B84F0 == 0)
            D_800B83AC = 7;
        else
            D_800B83AC = 0;
        func_80080428((int)D_800B722C, 0x20, 0x168);
        if (D_800B84F0 == 0) {
            func_8007321C();
            D_800B83AC = 0;
        } else {
            D_800B83AC = 7;
        }
        func_80073458(W->w[0x30 / 4]);
        func_80080428(((int *)D_800B8404)[W->w[0x30 / 4]], 0x20, 0x60);
        D_800B83A8 = 1;
        k = 0;
        n = 0;
        do {
            buf[n] = ((char **)D_800B8288)[W->w[0x30 / 4]][k];
            if (buf[n] == '\n')
                buf[n] = ' ';
            if (buf[n] == '-')
                n--;
            if (buf[n++] == 0)
                break;
            k++;
        } while (n < 0x40);
        func_80080428((int)buf, D_800AD600[W->w[0x30 / 4]], 0x94);
        D_800B83A8 = 1;
        for (i = 0; i < 3; i++) {
            {
                char *r = (char *)(i * 0x84 + (int)D_800B8670);
                func_80082E0C(((int *)(r + (W->w[0x30 / 4] << 2)))[9], num);
            }
            D_800B80CC = 1;
            D_800B83A8 = 0;
            func_80080428((int)D_800AD5EC[i], 0xA8, i * 32 + 0xDB);
            D_800B80CC = 0;
            D_800B83A8 = 1;
            func_80080428((int)num, 0xE0, i * 32 + 0xD7);
        }
        D_800B80CC = 1;
        if (D_800B7D78 & 0x400000) {
            if (D_800B84F0 != 1) {
                D_800B84F0 = 1;
                func_80062984(0, 0x54, 0x54);
            }
        } else if ((D_800B7D78 & 0x200000) && D_800B84F0 != 0) {
            D_800B84F0 = 0;
            func_80062984(0, 0x54, 0x54);
        }
        if (D_800B7D78 & 0x6000000) {
            snd = 1;
            if (D_800B84F0 == 0) {
                D_800B8018 = 2;
                goto snd1;
            }
            D_800B8018 = 5;
            func_80062984(1, 0x54, 0x54);
            D_800B7E5C = -1;
            goto ret;
            return 1;
        }
        if (D_800B7D78 & 0x8000000) {
            W->w[0x4C / 4] &= ~0x400;
            W8670->w[0x20C / 4] &= ~0x400;
            func_80070B34();
            snd = 2;
        snd1:
            func_80062984(snd, 0x54, 0x54);
            return 1;
        }
        return 1;

    case 5:
        D_800B8084 = 0x19;
        D_800B83AC = 0;
        D_800B83A8 = 1;
        func_80080428((int)D_800191EC, 0x20, 0x20);
        func_80071980(1);
        if (D_800B7D78 & 0x8000000) {
            D_800B8018 = 1;
            D_800B84F0 = 0;
            func_80062984(2, 0x54, 0x54);
            return 1;
        }
        return 1;

    case 2:
        D_800B8084 = 0x16;
        D_800B83A8 = 1;
        D_800B83AC = 0;
        func_80080428((int)D_800191FC, 0x20, 0x20);
        for (i = 0, j = 0; i < 3; i++, j++) {
            if (i == D_800B8274)
                D_800B83AC = 0;
            else
                D_800B83AC = 7;
            func_80080428((int)D_800AD5EC[i], 0x30, j * 32 + 0x40);
        }
        if ((D_800B7D78 & 0x400000) && D_800B8274 < 2) {
            D_800B8274 = D_800B8274 + 1;
            func_80062984(0, 0x54, 0x54);
        } else if ((D_800B7D78 & 0x200000) && D_800B8274 > 0) {
            D_800B8274 = D_800B8274 - 1;
            func_80062984(0, 0x54, 0x54);
        }
        if (D_800B7D78 & 0x6000000) {
            func_80062984(1, 0x54, 0x54);
            W->w[0x20 / 4] = D_800B8274;
            if (((unsigned char *)D_800B8670)[0x201] & 1) {
                D_800B8018 = 3;
            } else if (D_800B8210 == 1) {
                D_800B8018 = 4;
                W->w[0x24 / 4] = D_800B8628;
                func_80071EA0(0);
            } else if (D_800B8210 == 2) {
                D_800B8018 = 4;
            }
        } else if (D_800B7D78 & 0x8000000) {
            func_80062984(2, 0x54, 0x54);
            if (D_800B8210 == 2)
                D_800B8018 = 1;
            else if (D_800B7D6C[1] == 1)
                D_800B8018 = 0;
            else
                D_800B8304 = 2;
        }
    tail:
        if (D_800B8304 == 3) {
            D_800B8518 = 0;
            D_800B8280 = 1;
        }
        return 1;

    case 3:
        D_800B8084 = 0x1A;
        D_800B83A8 = 1;
        D_800B83AC = 0;
        func_80080428((int)D_80019208, 0x20, 0x20);
        for (i = 0; i < 2; i++) {
            if (i == D_800B8628)
                D_800B83AC = 0;
            else
                D_800B83AC = 7;
            func_80080428((int)D_800AD5F8[i], 0x30, i * 32 + 0x40);
        }
        if (D_800B7D78 & 0x400000) {
            if (D_800B8628 != 1) {
                D_800B8628 = 1;
                func_80062984(0, 0x54, 0x54);
            }
        } else if ((D_800B7D78 & 0x200000) && D_800B8628 != 0) {
            D_800B8628 = 0;
            func_80062984(0, 0x54, 0x54);
        }
        if (D_800B7D78 & 0x6000000) {
            func_80062984(1, 0x54, 0x54);
            D_800B8018 = 4;
            W->w[0x24 / 4] = D_800B8628;
            if (D_800B8210 == 1)
                func_80071EA0(0);
            return 1;
        }
        if (D_800B7D78 & 0x8000000) {
            func_80062984(2, 0x54, 0x54);
            D_800B8018 = 2;
            return 1;
        }
        return 1;

    case 4:
        D_800B8084 = -1;
        if (D_800B8210 == 1) {
            W->w[0x4C / 4] &= ~0x400;
            W8670->w[0x20C / 4] &= ~0x400;
            if (func_80071F10(0) == 0) {
                func_8007F1CC((char *)D_800B863C);
                func_8007F328();
                return 0;
            }
            return 1;
        }
        if (D_800B8210 == 2) {
            D_800B863C = (int *)D_800BCEE8;
            W->w[0x4C / 4] |= 0x400;
            a = D_800BCF38[0];
            b = D_800BCF40[0];
            func_8007F1CC(D_800BCEE8);
            ((short *)D_800B863C)[0x50 / 2] = a & 0xF;
            ((short *)D_800B863C)[0x58 / 2] = b & 1;
            func_8007F3D8();
            return 0;
        }
        W->w[0x4C / 4] &= ~0x400;
        W8670->w[0x20C / 4] &= ~0x400;
        return 0;

    }
ret:
    return 1;
}

void func_800716C0(void) { D_800B7DC8 = 0; D_800B8530 = 0; D_800B8658 = 0; D_800B7E5C = -1; }

/* Frame update driven by D_800B7DC8 and the pad bits: draws the counter
   D_800B8530 and its labels, and in state 3 either sets flag 0x1000 (0x3000)
   in the record at D_800B71A8 or clears both and resets the state. */
void func_800716DC(void)
{
    if (D_800B8280 == 1) {
        func_800716C0();
        D_800B8280 = 0;
        D_800B8084 = -1;
    }

    if (D_800B7DC8 == 0) {
        D_800B83AC = 0;
        D_800B83A8 = 1;
        D_800B80CC = 1;
        func_80080428((int)D_800B7234, 0x20, 0x20);

        if ((D_800B7FA8 & 7) == 0) {
            if (D_800B8530 < *(int *)(D_800B71A8 + 0x8B0)) {
                func_80062984(0, 0x54, 0x54);
                D_800B8530 = D_800B8530 + 1;
            }
        }

        func_8009CAEC(0xA0, 0xF0, D_800B8530, 0x3E8);

        func_80080428(((int *)D_800B7D34)[D_800B8530], 0x40, 0x40);
        D_800B83A8 = 2;

        if (D_800B7FA8 & 0x20)
            func_80080428((int)D_80019214, 0xC8, 0x1A4);

        if (D_800B8078 & 0x8F0) {
            func_80062984(1, 0x54, 0x54);
            if (D_800B8530 < *(int *)(D_800B71A8 + 0x8B0))
                D_800B8530 = *(int *)(D_800B71A8 + 0x8B0);
            else
                D_800B7DC8 = 1;
        }
    } else {
        func_80071980(0);
        if (D_800B7D78 & 0x8000000) {
            func_80062984(2, 0x54, 0x54);
            if ((unsigned)(D_800B7E5C + 1) < 2) {
                D_800B8364 = 1;
                D_800B8304 = 2;
            } else if (D_800B7E5C > 0) {
                D_800B7E5C = -1;
            }
        }
    }

    if (D_800B8304 == 3) {
        unsigned char *q = (unsigned char *)D_800B863C;

        if (*q != 0) {
            char *p = D_800B71A8;
            int f = *(int *)(p + 0x4C);

            if (!(f & 0x400) && *(int *)(p + 0x8A4) == D_800B8304) {
                *(int *)(p + 0x4C) = f | 0x1000;
                if (*q == 2 && *(int *)(p + 0x8B0) == 0x14)
                    *(int *)(p + 0x4C) = f | 0x3000;
                D_800B84BC = 1;
                D_800B7F8C = 5;
                return;
            }
        }

        {
            char *p2 = D_800B71A8;
            char *q2 = (char *)D_800B863C;
            *(int *)(p2 + 0x8A4) = 0;
            *(int *)(p2 + 0x4C) &= ~0x1000;
            *(int *)(p2 + 0x4C) &= ~0x2000;
            func_8007F1CC(q2);
            D_800B8518 = 0;
            D_800B8280 = 1;
        }
    }
}

void func_80071980(int a0)
{
    int old;
    int state;

    old = D_800B7E5C;
    func_80080428((int)D_800B722C, 0x20, 0x168);
    state = D_800B7E5C;

    switch (state) {
    case -5:
        func_80071DB4();
        func_8007B75C(2);
        D_800B83A8 = 0;
        func_80080428((int)D_80019214, 0x60, 0x110);
        break;

    case -4:
        func_80071DB4();
        D_800B83A8 = 1;
        func_80080428((int)D_80019338, 0x40, 0xA0);
        D_800B83A8 = 0;
        func_80080428((int)D_80019350, 0x60, 0xE0);
        func_80080428((int)D_800B723C, 0x60, 0x100);
        func_800809E0(D_800B83D8 == 2 ? 9 : 5, 1, 0x88, 0xFC);
        func_80080428((int)D_800B7244, 0xA8, 0x100);
        break;

    case -3:
        if (++D_800B8658 == 4) {
            D_800B7E5C = func_8007B218();
            if (D_800B7E5C == 0)
                D_800B7E5C = func_80089044(a0);
        } else {
            func_80080428(D_800AD624[0], 0x40, 0xA0);
            func_80080428(D_800AD640[0], 0x40, 0xE0);
        }
        break;

    case -2:
        if (++D_800B8658 == 4) {
            D_800B7E5C = func_80089044(a0);
        } else {
            func_80080428(D_800AD624[0], 0x40, 0xA0);
            func_80080428(D_800AD640[0], 0x40, 0xE0);
        }
        if (D_800B7E5C == 2) {
            D_800B7E5C = -5;
            D_800B8658 = 0;
        }
        break;

    case -1:
        if (a0 == 1)
            func_80080428(D_800AD628[0], 0x40, 0xA0);
        else
            func_80080428(D_800AD62C[0], 0x40, 0xA0);
        D_800B83A8 = 0;
        func_80080428((int)D_80019350, 0x60, 0xE0);
        func_80080428((int)D_800B723C, 0x60, 0x100);
        func_800809E0(D_800B83D8 == 2 ? 9 : 5, 1, 0x88, 0xFC);
        func_80080428((int)D_800B7244, 0xA8, 0x100);
        break;

    case 0:
        func_80080428((int)D_80019364, 0x40, 0xA0);
        break;

    case 1:
        if (++D_800B8658 >= 4) {
            if (func_8007AF88() != state)
                D_800B7E5C = -1;
        }
        func_80080428((int)D_80019370, 0x40, 0xA0);
        func_80080428(D_800AD630[0], 0x40, 0xC0);
        break;

    case 0x63:
        break;

    default:
        func_80071DB4();
        func_8007B75C(D_800B7E5C);
        break;
    }

    if (D_800B7E5C >= 0) {
        if (D_800B8078 & 0x8F0)
            D_800B7D78 |= 0x8000000;
        D_800B83A8 = 0;
        func_80080428((int)D_80019214, 0x60, 0x110);
    }

    if (D_800B7E5C == -1) {
        if (D_800B7D78 & 0x2000000) {
            func_80062984(1, 0x54, 0x54);
            D_800B7E5C = -2;
        }
    }

    if (D_800B7E5C == -4) {
        if (D_800B7D78 & 0x2000000) {
            func_80062984(1, 0x54, 0x54);
            D_800B7E5C = -3;
        }
        if (D_800B7D78 & 0x8000000)
            D_800B7E5C = 0x63;
    }

    if (D_800B7E5C == -5) {
        if (D_800B8078 & 0x8F0) {
            func_80062984(1, 0x54, 0x54);
            D_800B7E5C = -4;
            D_800B7D78 &= 0xF7FFFFFF;
        }
    }

    if (D_800B7E5C != old)
        D_800B8658 = 0;
}

void func_80071DB4(void) { int r; if (++D_800B8658 >= 4) { r = func_8007AF88(); if (r == 1) D_800B7E5C = r; } }

/* Steps the state in D_800B85C8, starting it when D_800B8280 is 1.
   Returns nothing but is not void: with void the last branch's delay slot
   is filled. */
int func_80071E00(void) {
    if (D_800B8280 == 1) {
        func_80071EA0(1);
        D_800B8280 = 0;
        D_800B85C8 = 1;
        D_800B8084 = -1;
    }
    if (D_800B85C8 == 1) {
        D_800B85C8 = func_80071F10(1);
    } else if (D_800B85C8 == 0) {
        D_800B85C8 = -1;
        D_800B8364 = 1;
        D_800B8304 = 2;
    }
    if (D_800B8304 == 3) {
        D_800B8518 = 0;
        D_800B8280 = 1;
    }
}

void func_80071EA0(int a) {
    func_80071F44(a);
    func_80072380(a);
    func_80068DD4(0, 0xB40, 0x100);
    if (a == 0) {
        func_80068DD4(1, 0, 1);
    } else if (a == 1) {
        func_80068DD4(1, 0, 2);
    }
}

int func_80071F10(int a) { return func_8007203C(a, func_800724D8(a)); }

/* Loads one of two sets of menu data and initialises two buffers. */
void func_80071F44(int a) {
    int i = 0;
    D_800B7AB8 = 0;
    D_800B7AB4 = 0;
    D_800B7AB0 = 0;
    D_800B7AAC = 0;
    if (a == 0) {
        D_800B7ABC = 0x1B;
        D_800B7AA8 = D_800AD660;
        do {
            D_800B9768[i] = D_800AD644[i];
            i++;
        } while (i < 5);
    } else {
        D_800B7ABC = 0xB;
        D_800B7AA8 = D_800AD668;
        do {
            D_800B9768[i] = D_800AD658[i];
            i++;
        } while (i < 2);
    }
    SetDrawMode((DR_MODE *)((int)D_800BD220), 0, 1, 0x40, 0);
    SetDrawMode((DR_MODE *)((int)(D_800BD220 + 0xC)), 0, 1, 0x40, 0);
}

/* Fade tile and text step: links a full-screen or panel TILE and the draw
 * mode into the ordering table, then steps the scrolling message string;
 * returns 0 once the message has finished and the state was advanced. */
int func_8007203C(int a0, int a1)
{
    int t1;
    int s1;
    int addr;
    TILE *t;
    u32 *tp;
    u32 *ot2;
    int v;
    int c;

    t1 = a1;

    if (a0 == 0)
        s1 = 4500 / D_800B7ABC;
    else
        s1 = 1000 / D_800B7ABC;

    addr = *(int *)(D_800B7E14 * 4 + D_800B8008 + 0x178);
    tp = (u32 *)(addr + 0xC);

    if (a0 == 1 || t1 >= 4) {
        t = (TILE *)(D_800B8680[D_800B7E14] + D_800B83EC);
        t->tag.code |= 2;

        if (a0 == 0) {
            t->x0 = 0x10;
            t->y0 = 0x20;
            t->w = 0x120;
            t->h = 0x138;
            t->tag.r0 = 0x30;
            t->tag.g0 = 0x40;
            t->tag.b0 = 0x30;
        } else {
            t->w = 0x140;
            t->x0 = 0;
            t->y0 = 0;
            t->h = 0x1E0;

            v = (D_800B7FA8 & 0x1F) << 3;
            if (v > 0x80)
                v = 0x100 - v;

            t->tag.r0 = 0;
            t->tag.b0 = v + 0x20;
            t->tag.g0 = v + 0x20;
        }

        setaddr(t, getaddr(tp));
        /* FAKE(expr): the second half of addPrim through a plain word, not P_TAG */
        *tp = (*tp & 0xFF000000) | ((u32)t & 0xFFFFFF);
        D_800B83EC = D_800B83EC + 1;
        v = (int)D_800BD220;
        ot2 = (u32 *)(D_800B7E14 * 12 + v);
        addPrim(tp, ot2);

        if (t1 >= 4) {
            D_800B83A8 = 1;
            D_800B80CC = 1;
            D_800B83AC = 0;

            if (D_800B7AAC == 5) {
                func_80080428(D_800B9778[0], 0x14, 0x30);
            } else {
                if (func_8008085C(D_800B9768[D_800B7AAC], 0x14, 0x30,
                                  D_800B7AB0) == 0) {
                    if ((D_800B7FA8 & 1) == 0) {
                        D_800B7AB0 = D_800B7AB0 + 1;
                        if (*(u8 *)(D_800B9768[D_800B7AAC] + D_800B7AB0)
                            != 0x20)
                            func_80062984(6, 0x54, 0x54);
                    }
                }
            }

            c = *((u8 *)D_800B7AA8 + D_800B7AAC);

            if (D_800B7AB4 == c) {
                if (D_800B7AB8 == 0) {
                    D_800B7AAC = D_800B7AAC + 1;
                    D_800B7AB0 = 0;
                }
            }

            D_800B7AB8 = D_800B7AB8 + 1;

            if (D_800B7AB8 == s1) {
                D_800B7AB8 = 0;
                D_800B7AB4 = D_800B7AB4 + 1;
            }

            if (D_800B7AB4 >= D_800B7ABC)
                goto call; /* FAKE(goto): goto shapes the control flow; kept from the matched draft */
        }
    }

    if (D_800B7FB0 & 0x08000000) {
        if (!(D_800B7D78 & 0x06000000))
            return 1;
call:
        if (func_8006903C() != -1)
            func_80068DD4(2, 0, 0);
        return 0;
    }
    return 1;
}

void func_80072380(int a)
{
    D_800B7AC0 = 0;
    D_800B7AC4 = 0;

    if (a == 0) {
        D_800B7AD0 = D_800AD690;
        D_800B7AD4 = D_800AD66C;
        D_800B7AC8 = D_800AD6B4;
        D_800B7ACC = D_800AD744;
    } else {
        D_800B7AD0 = D_800AD690;
        D_800B7AD4 = D_800AD66C;
        D_800B7AC8 = D_800AD81C;
        D_800B7ACC = D_800AD8AC;
    }

    D_800BC5A8 = *(V16 *)D_800B7AC8;
    D_800BC5CC = *(V16 *)D_800B7ACC;

    D_800B7AD8 = D_800B7AD4[0];

    *(V16 *)D_800BC5B8 = *(V16 *)(D_800B7AC8 + 4);
    *(V16 *)D_800BC5DC = *(V16 *)(D_800B7ACC + 4);

    D_800B7ADC = D_800B7AD4[1];
}

int func_800724D8(int unused)
{
    VecI tmp0;
    VecI tmp1;
    int n;
    int i;

    n = D_800B7AD0[D_800B7AC4];
    tmp0 = func_800943D0((VecI *)&D_800BC5A8, (VecI *)((char *)&D_800BC5A8 + 0x10), D_800B7AC0, n);
    *(VecI *)D_800BD1F8 = tmp0;
    tmp1 = func_800943D0((VecI *)((char *)&D_800BC5A8 + 0x24), (VecI *)((char *)&D_800BC5A8 + 0x34), D_800B7AC0, n);
    *(VecI *)D_800BD208 = tmp1;

    D_800BD218[0] = (D_800B7ADC - D_800B7AD8) * D_800B7AC0 / n + D_800B7AD8;
    if (++D_800B7AC0 == n) {
        D_800B7AC0 = 0;
        if (++D_800B7AC4 == 8)
            D_800B7AC4 = 4;
        *(V16 *)((char *)&D_800BC5A8 + 0x00) = ((V16 *)D_800B7AC8)[D_800B7AC4];
        *(V16 *)((char *)&D_800BC5A8 + 0x24) = ((V16 *)D_800B7ACC)[D_800B7AC4];
        *(V16 *)((char *)&D_800BC5A8 + 0x10) = ((V16 *)D_800B7AC8)[D_800B7AC4 + 1];
        *(V16 *)((char *)&D_800BC5A8 + 0x34) = ((V16 *)D_800B7ACC)[D_800B7AC4 + 1];
        D_800B7AD8 = D_800B7AD4[D_800B7AC4];
        D_800B7ADC = D_800B7AD4[D_800B7AC4 + 1];
    }

    SetGeomOffset(0xA0, 0xF0);
    func_800A3DD4(0xA0);
    func_80093F08((S32 *)&D_800BD1D8, (int)((char *)&D_800BD1D8 + 0x20));
    for (i = 0; i < 11; i++)
        func_800915A0(D_800B81A4[i]);
    func_800A3DD4(0x180);
    return D_800B7AC4;
}

void func_8007273C(void) {
    if (D_800B8364 == 0) {
        D_800B8364 = 1;
    }
    D_800B8178 = 0x50;
    D_800B8180 = 0x160;
}

/* Menu frame: idle timer (0x4B0 frames), three option panels with the
   selected one bright, and a pulsing highlight box over the selection. */
int func_8007276C(void)
{
    int i;
    unsigned char *p;
    int c;
    int x0;
    int x1;
    int y1;

    if (D_800B8280 == 1) {
        func_8007273C();
        D_800B8280 = 0;
        return;
    }
    if (D_800B7D78 != 0)
        D_800B85E4 = 0;
    if (++D_800B85E4 == 0x4B0) {
        char *base = D_800B71A8;
        int v = *(int *)(base + 0x8A8);
        if (!(*(int *)(base + 0x8A8) & 1)) {
            *(int *)(base + 0x8A8) = v + 1;
            D_800B85E4 = 0;
            D_800B84BC = 1;
            D_800B7F8C = 5;
        } else {
            v++;
            *(int *)(base + 0x8A8) = v;
            if (v == 0x10)
                *(int *)(base + 0x8A8) = 0;
            if (func_8006903C() != -1)
                func_80068DD4(2, 0, 0);
            *(int *)(D_800B71A8 + 0x8A4) = 0;
            func_80063A70();
        }
    }
    if (func_8006F990() > 0) {
        for (i = 0; i < 3; i++) {
            p = (unsigned char *)D_800B85C0[D_800B7E14] + i * 0x28;
            if (D_800B8364 == i + 1) {
                p[4] = 0x80;
                p[5] = 0x80;
                p[6] = 0x80;
            } else {
                p[4] = 0x40;
                p[5] = 0x40;
                p[6] = 0x40;
            }
            addPrim(*(u32 **)(D_800B7E14 * 4 + D_800B8008 + 0x178) + 1, p);
        }
        p = (unsigned char *)D_800B85C0[D_800B7E14] + 0x78;
        {
            int t = (D_800B7FA8 * 2) & 0xFF;
            c = t + 0x10;
        }
        if (c > 0x80 && c < 0xA0)
            c = 0x80;
        else if (c >= 0xA0)
            c = 0x11F - c;
        p[4] = c;
        p[5] = c;
        p[6] = c;
        if (D_800B8364 == 1) {
            y1 = 0x18;
            x1 = 0x4F;
            p[0xD] = y1;
            p[0x15] = y1;
            y1 = 0x2F;
            x0 = 0x78;
            p[0x1D] = y1;
            p[0x25] = y1;
            y1 = 0x140;
            p[0x14] = x1;
            p[0x24] = x1;
            x1 = 0xC8;
            *(short *)(p + 0xA) = y1;
            *(short *)(p + 0x12) = y1;
            y1 = 0x158;
            p[0xC] = 0;
            p[0x1C] = 0;
        } else if (D_800B8364 == 2) {
            x0 = 0x50;
            y1 = 0x18;
            x1 = 0x9F;
            p[0xD] = y1;
            p[0x15] = y1;
            y1 = 0x2F;
            p[0xC] = x0;
            p[0x1C] = x0;
            x0 = 0x78;
            p[0x1D] = y1;
            p[0x25] = y1;
            y1 = 0x158;
            p[0x14] = x1;
            p[0x24] = x1;
            x1 = 0xC8;
            *(short *)(p + 0xA) = y1;
            *(short *)(p + 0x12) = y1;
            y1 = 0x170;
        } else if (D_800B8364 == 3) {
            x0 = 0xA0;
            y1 = 0x18;
            x1 = 0xEF;
            p[0xD] = y1;
            p[0x15] = y1;
            y1 = 0x2F;
            p[0xC] = x0;
            p[0x1C] = x0;
            x0 = 0x78;
            p[0x1D] = y1;
            p[0x25] = y1;
            y1 = 0x16F;
            p[0x14] = x1;
            p[0x24] = x1;
            x1 = 0xC8;
            *(short *)(p + 0xA) = y1;
            *(short *)(p + 0x12) = y1;
            y1 = 0x187;
        } else {
            x0 = 0x140;
            y1 = 1;
            p[0x14] = y1;
            p[0x1D] = y1;
            p[0x24] = y1;
            p[0x25] = y1;
            y1 = 0x1E0;
            x1 = 0x141;
            *(short *)(p + 0xA) = y1;
            *(short *)(p + 0x12) = y1;
            y1 = 0x1E1;
            p[0xC] = 0;
            p[0xD] = 0;
            p[0x15] = 0;
            p[0x1C] = 0;
        }
        *(short *)(p + 0x08) = x0;
        *(short *)(p + 0x10) = x1;
        *(short *)(p + 0x18) = x0;
        *(short *)(p + 0x1A) = y1;
        *(short *)(p + 0x20) = x1;
        do { /* FAKE(block): kept from the matched draft; purpose unknown */
        } while (0);
        *(short *)(p + 0x22) = y1;
        addPrim(*(u32 **)(D_800B7E14 * 4 + D_800B8008 + 0x178) + 1, p);
    }
    D_800B83A8 = 1;
    D_800B83AC = 6;
    D_800B80CC = 1;
    if (D_800B8304 == 0) {
        if (D_800B7D78 & 0x400000) {
            func_80062984(0, 0x54, 0x54);
            if (++D_800B8364 >= 4)
                D_800B8364 = 1;
        } else if (D_800B7D78 & 0x200000) {
            D_800B8364--;
            func_80062984(0, 0x54, 0x54);
            if (D_800B8364 == 0)
                D_800B8364 = 3;
        }
    }
    if (D_800B7D78 & 0x6000000) {
        D_800B8304 = 2;
        func_80062984(1, 0x54, 0x54);
    }
    if (D_800B8304 == 3) {
        D_800B8280 = 1;
        D_800B8518 = D_800B8364;
    }
}

int func_80072BF4(void)
{
    u32 *ot;
    u8 c;

    if (D_800B8390.x < 0xA0)
        D_800B8390.x += 0x10;
    if (D_800B8390.y < 0xF0)
        D_800B8390.y += 0x18;
    if (D_800B8390.w > 0)
        D_800B8390.w -= 0x20;
    if (D_800B8390.h > 0)
        D_800B8390.h -= 0x30;

    ot = (u32 *)D_800BCE98;
    SetDrawArea((DR_AREA *)ot, &D_800B8390);

    addPrim(*(u32 **)(D_800B7E14 * 4 + D_800B8008 + 0x178) + 2, (DR_AREA *)ot);

    c = *(u8 *)&D_800B8610 - 1;
    *(u8 *)&D_800B8610 = c;
    if (c == 0) {
        D_800B8304 = 3;
        *(u8 *)&D_800B8610 = 10;
        return 0;
    }
    return c;
}

int func_80072D20(void)
{
    u32 *p;
    u32 otword; /* FAKE(pad): unused local; purpose unknown */
    unsigned char c;

    if (D_800B8390.x > 0)
        D_800B8390.x -= 0x10;
    if (D_800B8390.y > 0)
        D_800B8390.y -= 0x18;
    if (D_800B8390.w < 0x140)
        D_800B8390.w += 0x20;
    if (D_800B8390.h < 0x1E0)
        D_800B8390.h += 0x30;

    p = (u32 *)D_800BCE98;
    SetDrawArea((DR_AREA *)p, &D_800B8390);

    addPrim(*(u32 **)(D_800B7E14 * 4 + D_800B8008 + 0x178) + 2, (DR_AREA *)p);

    c = D_800B8610 - 1;
    D_800B8610 = c;
    if (c == 0) {
        D_800B8304 = 0;
        D_800B8610 = 10;
        return 0;
    }
    return c;
}

void func_80072E48(void) {
}

void func_80072E50(void)
{
    unsigned char state;

    if (D_800B8280 == 1) {
        D_800B8280 = 0;
        func_80072E48();
    }

    state = D_800B8304;
    D_800B8084 = -1;
    if (state == 0) {
        if (D_800B7D78 != 0) {
            D_800B8364 = 1;
            func_80062984(2, 0x54, 0x54);
            D_800B8304 = 2;
        }
    }

    if (D_800B8304 == 3) {
        func_80072F00();
    } else {
        func_80080428((int)D_80019214, 0xB4, 0x140);
        D_800B84BC = 1;
        D_800B7F8C = 5;
    }
}
