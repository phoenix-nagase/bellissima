#include "common.h"
#include "psyq/libgpu.h"
#include "structs.h"
#include "psyq/kernel.h"
#include "dat00/structs.h"
#include "dat00/variables.h"
#include "dat00/functions.h"

void func_8007FCF0(void) { func_80082984(D_800B8084); }

void func_8007FD14(void) { int i; for (i = 0; i < 0x30; i += 4) { D_800AEC74[i] = 0; D_800AEC76[i] = 0; } }

void func_8007FD48(void)
{
    int i;
    int j;
    int one;
    int a0;
    int a1;
    int a2;
    int a3;
    unsigned char *p;
    unsigned char *q;
    unsigned char *r;
    int s;

    if (D_800B7D68 > 0) {
        i = 0;
        one = 1;
        j = 0;
        for (; i < 12; i++, j += 4) {
            if (D_800B7D68 & (one << i)) {
                func_80062984(i, 0x54, 0x54);
                D_800AEC74[j] = D_800AEC75[j];
                D_800AEC76[j] = D_800AEC77[j];
            }
        }
        D_800B7D68 = 0;
    }

    i = 0;
    p = D_800AEC74;
    r = p + 2;
    q = p;
    s = 0;
    for (; i < 12; p += 4, r += 4, q += 4, i++, s += 4) {
        if (*p != 0) {
            *q = *p - 1;
        } else {
            a3 = *r;
            if ((a3 & 0xFF) != 0) {
                a0 = D_800AEC77[s];
                a2 = 0x40 >> (a0 - (a3 & 0xFF));
                a1 = a2;
                if (a0 != 1) {
                    if (a3 & 1)
                        a1 = a2 >> 2;
                    else
                        a2 = a2 >> 2;
                }
                if (a1 == 0)
                    a1 = 1;
                if (a2 == 0)
                    a2 = 1;
                func_80062984(i + 12, a1, a2);
                q[2] = *r - 1;
                *p = D_800AEC75[s];
            }
        }
    }
}

void func_8007FEE4(void) {
    int i;
    int j;
    u32 *prim;

    for (i = 0; i < 2; i++) {
        D_800B7EF0[i] = func_8006452C(0x1900);
        D_800B7E98[i] = (int)func_8006452C(0x18);
    }

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 0x140; j++) {
            prim = (u32 *)(D_800B7EF0[i] + j * 0x14);
            prim[0] = 0x04000000;
            prim[1] = 0x64808080;
            SetSemiTrans(prim, 0);
        }
        SetDrawMode((DR_MODE *)D_800B7E98[i], 0, 0, 7, 0);
        SetDrawMode((DR_MODE *)D_800B7E98[i] + 1, 0, 1, 7, 0);
    }
}

void func_80080000(void) {
    int i;
    int j;
    u32 *p;

    for (i = 0; i < 2; i++) {
        D_800B7EF0[i] = D_800BEBC8 + i * 0x500;
        D_800B7E98[i] = (int)(D_800BEB80 + i * 0x18);
    }

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 0x40; j++) {
            p = (u32 *)(D_800B7EF0[i] + j * 0x14);
            p[0] = 0x04000000;
            p[1] = 0x64808080;
            SetSemiTrans(p, 0);
        }

        SetDrawMode((DR_MODE *)D_800B7E98[i], 0, 0, 0x15, 0);
        SetDrawMode((DR_MODE *)(D_800B7E98[i] + 0xC), 0, 1, 0x15, 0);
    }
}

void func_80080124(int type) {
    int idx;
    int i;
    int *p;

    idx = D_800B7E14;

    D_800B8158 = 0;
    D_800B83AC = 0;
    D_800B83A8 = 1;
    D_800B85A0 = 0;
    D_800B8548 = 0;
    D_800B80CC = 1;

    CatPrim((int *)D_800B7E98[idx], (int)D_800B7EF0[idx]);

    if (type == 1) {
        p = D_800B7E98;
        i = 0;
        do {
            SetDrawMode((DR_MODE *)p[0], 0, 0, 0x15, 0);
            SetDrawMode((DR_MODE *)(p[0] + 12), 0, 1, 0x15, 0);
            p++;
            i++;
        } while (i < 2);
        D_800B80CC = 0;
        D_800B83A8 = 5;
    } else {
        p = D_800B7E98;
        i = 0;
        do {
            SetDrawMode((DR_MODE *)p[0], 0, 0, 7, 0);
            SetDrawMode((DR_MODE *)(p[0] + 12), 0, 1, 7, 0);
            p++;
            i++;
        } while (i < 2);
    }
}

void func_80080258(void) {
    int i;
    D_800B8158 = 0;
    D_800B83AC = -0x27C;
    D_800B85A0 = 0;
    D_800B8548 = 0;
    D_800B80CC = 0;
    D_800B83A8 = 5;
    CatPrim((int *)D_800B7E98[D_800B7E14], (int)D_800B7EF0[D_800B7E14]);
    for (i = 0; i < 2; i++) {
        SetDrawMode((DR_MODE *)D_800B7E98[i], 0, 0, 0x15, 0);
        SetDrawMode((DR_MODE *)(D_800B7E98[i] + 0xC), 0, 1, 0x15, 0);
    }
}

void func_80080318(void) {
    if (D_800B8158 != 0) {
        CatPrim((int *)(D_800B7EF0[D_800B7E14] + (D_800B8158 * 20 - 0x14)), D_800B7E98[D_800B7E14] + 0xC);
        AddPrims((P_TAG *)*(int *)(D_800B7E14 * 4 + D_800B8008 + 0x178), (P_TAG *)D_800B7E98[D_800B7E14], (P_TAG *)(D_800B7E98[D_800B7E14] + 0xC));
    }
}

void func_8008039C(int a) {
    if (D_800B8158 != 0) {
        CatPrim((int *)(D_800B7EF0[D_800B7E14] + (D_800B8158 * 20 - 0x14)), D_800B7E98[D_800B7E14] + 0xC);
        AddPrims((P_TAG *)a, (P_TAG *)D_800B7E98[D_800B7E14], (P_TAG *)(D_800B7E98[D_800B7E14] + 0xC));
    }
}
